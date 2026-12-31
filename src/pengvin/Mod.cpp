// ViceX as a PengVIn mod: the one function PengVIn calls, and the callbacks
// it gives back. PengVIn runs GTA VI on Linux from the player's own copy and
// has a public interface for mods (third_party/pengvin/pengvin_mod.h, MIT);
// ViceX uses that and nothing else. It holds no game files.
//
// Which thread calls what is PengVIn's rule: Tick is the game's script
// thread, Overlay the HUD's, Key and Pad the input's. No exception may leave
// a callback, or it would end the game: ViceX stops instead, and says why in
// its log.
#include <algorithm>
#include <atomic>
#include <cstddef>
#include <exception>
#include <filesystem>
#include <functional>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "core/Lang.h"
#include "core/PadInput.h"
#include "core/Trainer.h"
#include "core/Version.h"
#include "gta6/SafeStart.h"
#include "pengvin/Game.h"
#include "pengvin/Input.h"
#include "pengvin/Script.h"
#include "pengvin_mod.h"

#if defined(_WIN32)
#define VICEX_EXPORT extern "C" __declspec(dllexport)  // the tests' build
#else
#define VICEX_EXPORT extern "C" __attribute__((visibility("default")))
#endif

namespace {

using namespace vicex;
namespace pv = vicex::pengvin;

constexpr double kFrameMs = 1000.0 / 60.0;
constexpr int kMostWait = 600;  // of the menu's frames: ten seconds

std::filesystem::path PathOf(pengvin_utf8_t text) {
    if (text.data == nullptr || text.len == 0) return {};
    return std::filesystem::u8path(std::string(reinterpret_cast<const char*>(text.data), text.len));
}

class Mod {
public:
    explicit Mod(const pengvin_host_api_t& host)
        : host_(host), data_(PathOf(host.data_dir)), script_(host), game_(script_, input_, PathOf(host.mod_dir), data_) {
        for (const auto& note : lang::LoadFolder(PathOf(host.mod_dir) / "lang")) script_.Log(note);
        game_.Drawing().LoadFonts();
        script_.Log(std::string(kName) + " " + kVersion + " for PengVIn");
    }

    // Runs `what`, and stops ViceX if it throws.
    template <typename F> void Guard(const char* where, F&& what) {
        if (stopped_.load(std::memory_order_relaxed)) return;
        try {
            what();
        } catch (const std::exception& e) {
            Stop(std::string(where) + ": " + e.what());
        } catch (...) {
            Stop(std::string(where) + ": unknown error");
        }
    }

    void Tick(bool playerReady) { script_.Tick(playerReady); }
    bool Key(std::uint8_t vk, bool down) { return input_.Key(vk, down); }
    std::uint32_t Pad(std::uint32_t slot, bool connected, const pengvin_pad_t& pad) { return input_.Pad(slot, connected, pad); }
    void SpawnAnswer(const std::string& text) { script_.SpawnAnswer(text); }

    void Overlay(const pengvin_overlay_t& surface) {
        if (!script_.Checked() || surface.width <= 0.0f || surface.height <= 0.0f) return;
        CountFrame();
        game_.Drawing().Begin(&surface);
        // The menu thinks 60 times a second at most; the frames in between
        // draw what it drew last.
        const double now = pv::NowMs();
        if (now >= nextFrame_) {
            nextFrame_ = std::max(nextFrame_ + kFrameMs, now - kFrameMs);
            Frame(now);
        }
        game_.Drawing().Replay();
        game_.Drawing().End();
    }

    void Shutdown() {
        // A normal end, so the next start isn't a safe one.
        stopped_ = true;
        gta6::safe::Stable(data_);
    }

private:
    void Stop(const std::string& why) {
        if (!stopped_.exchange(true)) script_.Log("ViceX stopped, " + why, PENGVIN_LOG_ERROR);
    }

    void CountFrame() {
        const double now = pv::NowMs();
        ++frames_;
        if (now - countedAt_ < 500.0) return;
        if (countedAt_ > 0.0) game_.SetFps(static_cast<float>(frames_ * 1000.0 / (now - countedAt_)));
        countedAt_ = now;
        frames_ = 0;
    }

    void Start() {
        trainer_ = std::make_unique<Trainer>(game_);
        std::error_code error;
        std::filesystem::create_directories(data_, error);
        switch (gta6::safe::Begin(data_)) {
            case gta6::safe::Why::EndedEarly:
                trainer_->StartSafe("Safe start: every option is off this time (the last game ended early)");
                break;
            case gta6::safe::Why::AskedFor:
                trainer_->StartSafe("Safe start: every option is off this time (vicex\\safe-mode)");
                break;
            case gta6::safe::Why::None: break;
        }
        script_.Log("Menu ready; press " + trainer_->OpenKeyName() + " to open it");
    }

    // Does something that may open the text box, and remembers how to do it
    // again once the player has typed.
    void Run(std::function<void()> what) {
        const bool typing = game_.Typing();
        what();
        if (game_.Typing() && !typing) asked_ = std::move(what);
    }

    void Frame(double now) {
        game_.Refresh();
        if (!trainer_) {
            // The fonts are being looked for, a moment as a rule: the menu's language needs them.
            if (game_.Drawing().FontsLoading() && ++waited_ < kMostWait) return;
            Start();
        }
        Trainer& t = *trainer_;
        input_.Read(host_.input.window_focused());
        const int openKey = pv::KeyCode(t.OpenKeyName());
        if (game_.Typing()) Type(now);
        else Listen(t, now);
        // What the next keys are for.
        const bool typing = game_.Typing();
        input_.Mode(t.GetMenu().IsOpen(), typing, t.WheelOpen(), t.WaitingForKey(), openKey, t.PadOpenCombo());
        if (typing != wantText_) {
            wantText_ = typing;
            host_.input_ext.set_want_text(host_.input_ext.ctx, typing);
        }
        game_.Drawing().Clear();
        game_.DrawExtras();
        t.Tick(now);
        game_.DrawTextBox();
        KeepStable(now);
    }

    void Type(double now) {
        std::vector<std::uint32_t> letters(64);
        letters.resize(std::min(letters.size(), host_.input_ext.drain_typed(host_.input_ext.ctx, letters.data(), letters.size())));
        game_.Type(letters, input_.TakeEdits());
        if (game_.Typing()) return;
        // Enter or Esc may still be held: not a press for the menu.
        pressed_.Update(input_.Menu(), now);
        if (const auto again = std::exchange(asked_, nullptr); game_.TakeAnswered() && again) {
            Run(again);
            if (!game_.Typing()) game_.ForgetAnswers();
        }
    }

    // As ViceX's Windows loop does (gta6/CoreMain.cpp), with PengVIn's keys.
    void Listen(Trainer& t, double now) {
        PadState held = input_.Menu();
        const bool askingKey = t.WaitingForKey();
        const std::string padShortcut = input_.PadShortcutPressed();
        if (askingKey && !padShortcut.empty()) {
            t.PickKey(padShortcut, now);  // LB + B is a button for the option, not a way out
            pressed_.Update(held, now);
        }
        const bool wheel = !askingKey && (input_.Down(pv::KeyCode(t.WheelKeyName() == "Off" ? "" : t.WheelKeyName())) ||
                                          input_.WheelHeld(t.PadWheelCombo()));
        if (wheel || t.WheelOpen()) Run([this, wheel, pick = input_.WheelPick(), now] { trainer_->Wheel(wheel, pick, now); });
        const bool wheelUp = t.WheelOpen();
        if (wheelUp) held = {};
        const std::string promptKey = t.PromptKeyName();
        const bool prompt = !askingKey && promptKey != "Off" && input_.Down(pv::KeyCode(promptKey));
        if (prompt && !promptHeld_ && !wheelUp) t.UsePrompt(now);
        promptHeld_ = prompt;
        for (const Action action : pressed_.Update(held, now)) {
            if (askingKey) {
                if (action == Action::Back) t.PickKey({}, now);  // the next key is for an option, not for the menu
                continue;
            }
            Run([this, action, now] { trainer_->OnAction(action, now); });
            if (game_.Typing()) return;
        }
        if (wheelUp) return input_.RestOptionKeys();
        if (const int favorite = input_.FavoritePressed(t.FavoriteShortcuts()); favorite != 0) {
            Run([this, favorite, now] { trainer_->UseFavorite(favorite, now); });
        }
        if (!padShortcut.empty() && !askingKey) Run([this, padShortcut, now] { trainer_->UseShortcut(padShortcut, now); });
        if (!t.WaitingForKey() && t.Shortcuts().empty()) return input_.RestOptionKeys();
        for (const std::string& key : input_.OptionKeysPressed()) {
            if (askingKey) t.PickKey(key, now);
            else if (!t.WaitingForKey()) Run([this, key, now] { trainer_->UseShortcut(key, now); });
        }
    }

    void KeepStable(double now) {
        // In play long enough: the saved options didn't crash this game.
        if (stable_) return;
        if (!game_.InPlay()) playSince_ = -1.0;
        else if (playSince_ < 0.0) playSince_ = now;
        else if (now - playSince_ >= gta6::safe::kStableMs) {
            gta6::safe::Stable(data_);
            stable_ = true;
        }
    }

    const pengvin_host_api_t& host_;
    std::filesystem::path data_;
    pv::Script script_;
    pv::Input input_;
    pv::Game game_;
    std::atomic<bool> stopped_{false};

    // The HUD thread's own.
    std::unique_ptr<Trainer> trainer_;
    PadInput pressed_;
    std::function<void()> asked_;
    double nextFrame_ = 0.0, countedAt_ = 0.0, playSince_ = -1.0;
    int frames_ = 0, waited_ = 0;
    bool promptHeld_ = false, wantText_ = false, stable_ = false;
};

Mod* From(std::uintptr_t user) { return reinterpret_cast<Mod*>(user); }

void OnTick(std::uintptr_t user, std::uint32_t, double, bool playerReady) {
    From(user)->Guard("tick", [&] { From(user)->Tick(playerReady); });
}
void OnOverlay(std::uintptr_t user, const pengvin_overlay_t* surface) {
    if (surface != nullptr) From(user)->Guard("overlay", [&] { From(user)->Overlay(*surface); });
}
bool OnKey(std::uintptr_t user, std::uint8_t vk, bool down, std::uint16_t, std::uint8_t) {
    bool mine = false;
    From(user)->Guard("key", [&] { mine = From(user)->Key(vk, down); });
    return mine;
}
std::uint32_t OnPad(std::uintptr_t user, std::uint32_t slot, bool connected, pengvin_pad_t* pad) {
    std::uint32_t mine = 0;
    if (pad != nullptr) From(user)->Guard("pad", [&] { mine = From(user)->Pad(slot, connected, *pad); });
    return mine;
}
void OnShutdown(std::uintptr_t user) {
    From(user)->Guard("shutdown", [&] { From(user)->Shutdown(); });
}
void OnSpawnResult(std::uintptr_t user, pengvin_utf8_t, pengvin_utf8_t payload) {
    From(user)->Guard("spawn", [&] {
        From(user)->SpawnAnswer(payload.data == nullptr ? std::string() : std::string(reinterpret_cast<const char*>(payload.data), payload.len));
    });
}

}  // namespace

VICEX_EXPORT bool pengvin_mod_entry(const pengvin_host_api_t* host, pengvin_mod_callbacks_t* callbacks) {
    // What ViceX uses came with interface 1.2; anything after it is untouched.
    if (host == nullptr || callbacks == nullptr || host->abi_version != PENGVIN_MOD_ABI_VERSION ||
        host->size < offsetof(pengvin_host_api_t, texture_layers) || callbacks->size < sizeof(pengvin_mod_callbacks_t)) {
        return false;
    }
    try {
        // Never freed: PengVIn keeps mods loaded until the game's process ends.
        auto* mod = new Mod(*host);
        const auto user = reinterpret_cast<std::uintptr_t>(mod);
        static constexpr char kResult[] = "pengvin:spawn_vehicle_result";
        host->events.subscribe(host->events.ctx, {reinterpret_cast<const std::uint8_t*>(kResult), sizeof(kResult) - 1}, OnSpawnResult, user);
        callbacks->user = user;
        callbacks->tick = OnTick;
        callbacks->overlay = OnOverlay;
        callbacks->on_key = OnKey;
        callbacks->on_gamepad = OnPad;
        callbacks->shutdown = OnShutdown;
        return true;
    } catch (...) {
        return false;
    }
}
