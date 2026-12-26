// vicex_core.dll: ViceX for GTA VI, run on PC by darner. The loader
// (vicex.dll, see darner/ModFormat.h) calls ws_start with darner's mods
// folder; ViceX then runs on a thread of its own, about 60 times a second:
// it reads the keyboard and the gamepad, runs the trainer and draws the menu
// over the game. ws_stop ends that thread before the loader unloads the DLL.
#include <windows.h>
#include <objidl.h>
#include <xinput.h>

#include <algorithm>
namespace Gdiplus {
using std::max;
using std::min;
}  // namespace Gdiplus
#include <gdiplus.h>

#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <memory>
#include <mutex>
#include <string>
#include <thread>

#include "core/PadInput.h"
#include "core/Lang.h"
#include "core/Trainer.h"
#include "core/Version.h"
#include "darner/ModFormat.h"
#include "gta6/GameMemory.h"
#include "gta6/Gta6Game.h"
#include "gta6/Log.h"
#include "gta6/Probe.h"
#include "gta6/SafeStart.h"
#include "gta6/Watch.h"

namespace {

namespace log = vicex::log;

constexpr auto kFrame = std::chrono::microseconds(16667);  // 60 frames a second
constexpr auto kWaitForGame = std::chrono::minutes(2);

std::mutex g_lifecycle;  // ws_start and ws_stop, one at a time
// Never destroyed by the C runtime: when the game closes, Windows ends the
// thread first, and destroying a std::thread that wasn't joined aborts.
std::thread* g_thread = nullptr;
std::atomic<bool> g_stop{false};

// ---------- Input ----------

bool KeyDown(int key) { return (GetAsyncKeyState(key) & 0x8000) != 0; }

DWORD VirtualKeyFor(const std::string& name) {
    if (name == "Insert") return VK_INSERT;
    if (name == "Home") return VK_HOME;
    if (name.size() >= 2 && name[0] == 'F') {
        const int number = std::atoi(name.c_str() + 1);
        if (number >= 1 && number <= 12) return static_cast<DWORD>(VK_F1 + number - 1);
    }
    return VK_F4;
}

// The keyboard, as held buttons: PadInput then turns them into presses and
// repeats, as it does for a gamepad. darner also passes the arrows, Enter
// and Backspace to the game (as the D-pad, A and B); the number pad keys do
// the same in the menu and reach nothing in the game.
vicex::PadState ReadKeyboard(DWORD openKey) {
    vicex::PadState keys;
    keys.up = KeyDown(VK_UP) || KeyDown(VK_NUMPAD8);
    keys.down = KeyDown(VK_DOWN) || KeyDown(VK_NUMPAD2);
    keys.left = KeyDown(VK_LEFT) || KeyDown(VK_NUMPAD4);
    keys.right = KeyDown(VK_RIGHT) || KeyDown(VK_NUMPAD6);
    keys.select = KeyDown(VK_RETURN) || KeyDown(VK_NUMPAD5);
    keys.back = KeyDown(VK_BACK) || KeyDown(VK_NUMPAD0);
    keys.favorite = KeyDown('F');
    keys.shortcut = KeyDown('K');
    keys.open = KeyDown(static_cast<int>(openKey));
    return keys;
}

// Which of the quick wheel's eight places a direction points at, 0 at the top
// and on clockwise; -1 when it isn't pushed far enough.
int WheelPlace(float x, float y) {
    constexpr float kFar = 16000.0f;
    if (x * x + y * y < kFar * kFar) return -1;
    const float turn = std::atan2(x, y) / (3.14159265f / 4.0f);
    return (static_cast<int>(std::lround(turn)) + 8) % 8;
}

// The arrows, the number pad's edges or 1 to 8.
int KeyboardWheelPick() {
    for (int i = 0; i < 8; ++i) {
        if (KeyDown('1' + i)) return i;
    }
    static constexpr int kEdges[] = {VK_NUMPAD8, VK_NUMPAD9, VK_NUMPAD6, VK_NUMPAD3, VK_NUMPAD2, VK_NUMPAD1, VK_NUMPAD4, VK_NUMPAD7};
    for (int i = 0; i < 8; ++i) {
        if (KeyDown(kEdges[i])) return i;
    }
    const float x = static_cast<float>(KeyDown(VK_RIGHT)) - static_cast<float>(KeyDown(VK_LEFT));
    const float y = static_cast<float>(KeyDown(VK_UP)) - static_cast<float>(KeyDown(VK_DOWN));
    return WheelPlace(x * 32000.0f, y * 32000.0f);
}

// XInput, loaded when first needed so a PC without it still runs ViceX.
class Gamepad {
public:
    ~Gamepad() {
        if (library_ != nullptr) FreeLibrary(library_);
    }

    vicex::PadState Read(vicex::PadOpen combo) {
        vicex::PadState pad;
        if (getState_ == nullptr && !tried_) {
            tried_ = true;
            library_ = LoadLibraryW(L"xinput1_4.dll");
            if (library_ != nullptr) {
                getState_ = reinterpret_cast<GetState>(GetProcAddress(library_, "XInputGetState"));
            }
        }
        if (getState_ == nullptr) return pad;
        XINPUT_STATE state{};
        now_ = {};
        if (getState_(0, &state) != ERROR_SUCCESS) return pad;
        now_ = state.Gamepad;
        const WORD buttons = state.Gamepad.wButtons;
        pad.up = (buttons & XINPUT_GAMEPAD_DPAD_UP) != 0;
        pad.down = (buttons & XINPUT_GAMEPAD_DPAD_DOWN) != 0;
        pad.left = (buttons & XINPUT_GAMEPAD_DPAD_LEFT) != 0;
        pad.right = (buttons & XINPUT_GAMEPAD_DPAD_RIGHT) != 0;
        pad.select = (buttons & XINPUT_GAMEPAD_A) != 0;
        pad.back = (buttons & XINPUT_GAMEPAD_B) != 0;
        pad.favorite = (buttons & XINPUT_GAMEPAD_X) != 0;
        const bool rb = (buttons & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0;
        const bool lb = (buttons & XINPUT_GAMEPAD_LEFT_SHOULDER) != 0;
        switch (combo) {
            case vicex::PadOpen::RbRight: pad.open = rb && pad.right; break;
            case vicex::PadOpen::LbRb: pad.open = rb && lb; break;
            case vicex::PadOpen::LsRs:
                pad.open = (buttons & XINPUT_GAMEPAD_LEFT_THUMB) != 0 && (buttons & XINPUT_GAMEPAD_RIGHT_THUMB) != 0;
                break;
            case vicex::PadOpen::Off: pad.open = false; break;
        }
        return pad;
    }

    // What the last Read saw, for the quick wheel and the option buttons.
    void Rest() { now_ = {}; shortcutHeld_.clear(); }
    bool WheelHeld(vicex::Trainer::PadWheel combo) const {
        using Wheel = vicex::Trainer::PadWheel;
        const auto both = [this](WORD a, WORD b) { return (now_.wButtons & a) != 0 && (now_.wButtons & b) != 0; };
        switch (combo) {
            case Wheel::LbLeft: return both(XINPUT_GAMEPAD_LEFT_SHOULDER, XINPUT_GAMEPAD_DPAD_LEFT);
            case Wheel::RbLeft: return both(XINPUT_GAMEPAD_RIGHT_SHOULDER, XINPUT_GAMEPAD_DPAD_LEFT);
            case Wheel::LsRs: return both(XINPUT_GAMEPAD_LEFT_THUMB, XINPUT_GAMEPAD_RIGHT_THUMB);
            case Wheel::Off: break;
        }
        return false;
    }
    int WheelPick() const {
        const int right = WheelPlace(now_.sThumbRX, now_.sThumbRY);
        return right >= 0 ? right : WheelPlace(now_.sThumbLX, now_.sThumbLY);
    }
    // "Pad LB+A" once per press, empty when nothing new.
    std::string ShortcutPressed() {
        std::string held;
        const bool lb = (now_.wButtons & XINPUT_GAMEPAD_LEFT_SHOULDER) != 0, rb = (now_.wButtons & XINPUT_GAMEPAD_RIGHT_SHOULDER) != 0;
        if (lb != rb) {
            static constexpr std::pair<WORD, const char*> kButtons[] = {
                {XINPUT_GAMEPAD_A, "A"},           {XINPUT_GAMEPAD_B, "B"},
                {XINPUT_GAMEPAD_X, "X"},           {XINPUT_GAMEPAD_Y, "Y"},
                {XINPUT_GAMEPAD_DPAD_UP, "up"},    {XINPUT_GAMEPAD_DPAD_DOWN, "down"},
                {XINPUT_GAMEPAD_DPAD_LEFT, "left"}, {XINPUT_GAMEPAD_DPAD_RIGHT, "right"},
                {XINPUT_GAMEPAD_LEFT_THUMB, "LS"}, {XINPUT_GAMEPAD_RIGHT_THUMB, "RS"}};
            for (const auto& [button, name] : kButtons) {
                if ((now_.wButtons & button) == 0) continue;
                held = std::string(lb ? "Pad LB+" : "Pad RB+") + name;
                break;
            }
        }
        const bool pressed = !held.empty() && held != shortcutHeld_;
        shortcutHeld_ = held;
        return pressed ? held : std::string();
    }

private:
    XINPUT_GAMEPAD now_{};
    std::string shortcutHeld_;
    using GetState = DWORD(WINAPI*)(DWORD, XINPUT_STATE*);
    HMODULE library_ = nullptr;
    GetState getState_ = nullptr;
    bool tried_ = false;
};

// Favorite shortcuts (Settings > Favorite shortcuts): Ctrl or Alt with 1-9
// on the main row runs that favorite. One run per press.
class FavoriteShortcutKeys {
public:
    int Pressed(vicex::Trainer::FavoriteKeys mode) {
        using Keys = vicex::Trainer::FavoriteKeys;
        const bool modifier = (mode == Keys::Ctrl && KeyDown(VK_CONTROL)) || (mode == Keys::Alt && KeyDown(VK_MENU));
        int pressed = 0;
        for (int i = 0; i < 9; ++i) {
            const bool down = modifier && KeyDown('1' + i);
            if (down && !held_[i]) pressed = i + 1;
            held_[i] = down;
        }
        return pressed;
    }

private:
    bool held_[9] = {};
};

// The keys options can have (Trainer::ShortcutKeyNames), each reported once
// per press. Read only while one is asked for or given.
class OptionKeys {
public:
    OptionKeys() {
        for (const std::string& name : vicex::Trainer::ShortcutKeyNames()) {
            int key = static_cast<int>(name.back());  // 0 to 9 and A to Z are their own codes
            if (name.rfind("Num ", 0) == 0) key = VK_NUMPAD0 + (name.back() - '0');
            if (name.size() > 1 && name[0] == 'F') key = VK_F1 + std::atoi(name.c_str() + 1) - 1;
            keys_.push_back({name, key, false});
        }
    }
    std::vector<std::string> Pressed() {
        std::vector<std::string> pressed;
        const char* with = KeyDown(VK_CONTROL) ? "Ctrl+" : KeyDown(VK_MENU) ? "Alt+" : KeyDown(VK_SHIFT) ? "Shift+" : "";
        for (Key& key : keys_) {
            const bool down = KeyDown(key.code);
            // What's already held when it starts looking isn't a press.
            if (down && !key.held && looking_) pressed.push_back(with + key.name);
            key.held = down;
        }
        looking_ = true;
        return pressed;
    }
    void Rest() { looking_ = false; }

private:
    struct Key {
        std::string name;
        int code;
        bool held;
    };
    std::vector<Key> keys_;
    bool looking_ = false;
};

vicex::PadState Either(const vicex::PadState& a, const vicex::PadState& b) {
    vicex::PadState both;
    both.up = a.up || b.up;
    both.down = a.down || b.down;
    both.left = a.left || b.left;
    both.right = a.right || b.right;
    both.select = a.select || b.select;
    both.back = a.back || b.back;
    both.favorite = a.favorite || b.favorite;
    both.shortcut = a.shortcut || b.shortcut;
    both.open = a.open || b.open;
    return both;
}

// The probe's line, at the top middle of the game, over the menu if it's open.
void DrawProbeStatus(vicex::gta6::Overlay& screen, const std::string& text) {
    if (text.empty()) return;
    constexpr float kScale = 0.32f;
    const float width = screen.Measure(text, kScale) + 0.02f;
    const float x = 0.5f - width / 2;
    screen.Box(x, 0.012f, width, 0.034f, {10, 10, 16, 210});
    screen.Label(text, x + 0.01f, 0.016f, kScale, {255, 255, 255, 255}, vicex::TextAlign::Left, x + width);
}

double NowMs() {
    using namespace std::chrono;
    return duration<double, std::milli>(steady_clock::now().time_since_epoch()).count();
}

// For "the menu doesn't open" reports: when the menu opened and closed, and when
// the game stopped being the window in front (no key counts then). The first
// ones of a session are enough.
class OpenLog {
public:
    void Note(bool found, bool inFront, bool open) {
        if (found && inFront != inFront_) Say(inFront ? "The game's window is in front" : "Another window is in front: keys don't count for ViceX until the game's is");
        if (found) inFront_ = inFront;
        if (open != open_) Say(open ? "The menu opened" : "The menu closed");
        open_ = open;
    }

private:
    void Say(const char* what) {
        if (left_ == 0) return;
        log::Write(what);
        if (--left_ == 0) log::Write("(no more lines about the menu opening this session)");
    }
    bool inFront_ = false, open_ = false;
    int left_ = 200;
};

// ---------- The ViceX thread ----------

void Run(std::filesystem::path dataFolder) {
    // Physical pixels, whatever DPI the game's window was made for.
    SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    Gdiplus::GdiplusStartupInput gdiplusInput;
    ULONG_PTR gdiplus = 0;
    if (Gdiplus::GdiplusStartup(&gdiplus, &gdiplusInput, nullptr) != Gdiplus::Ok) {
        log::Write("GDI+ didn't start, so the menu can't be drawn");
        return;
    }
    // An exception that left this thread would end the game with it: ViceX
    // stops instead, and says why in vicex.log.
    try {
        vicex::gta6::Gta6Game game(dataFolder, g_stop);
        // darner loads the mods before it maps the game, and the menu shows
        // only what's found in the game: wait for the game's image first.
        const auto giveUp = std::chrono::steady_clock::now() + kWaitForGame;
        while (!g_stop.load() && !game.ConnectToGame()) {
            // (Once the game is there it's waited for: Darner Native can prepare for minutes before it starts.)
            if (!game.GameIsThere() && std::chrono::steady_clock::now() > giveUp) {
                log::Write("Didn't find the game's image: options that change the game stay hidden");
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(250));
        }
        if (!g_stop.load()) game.ClassifyVehicles();
        // Translation files (vicex\lang\*.txt) before the menu: they can add languages.
        for (const auto& note : vicex::lang::LoadFolder(dataFolder / "lang")) log::Write(note);
        vicex::Trainer trainer(game);
        // Safe start: the last game ended early (a saved option may have
        // crashed it as it loaded), or the player asked with vicex\safe-mode.
        const auto start = vicex::gta6::safe::Begin(dataFolder);
        game.BeginTrust(start == vicex::gta6::safe::Why::EndedEarly);
        switch (start) {
            case vicex::gta6::safe::Why::EndedEarly:
                log::Write("Safe start: the last game ended within 2 minutes of play, so every option is off this time; "
                           "settings.ini keeps yours until you change one");
                trainer.StartSafe("Safe start: every option is off this time (the last game ended early)");
                break;
            case vicex::gta6::safe::Why::AskedFor:
                log::Write("Safe start: vicex\\safe-mode found (now removed), so every option is off this time");
                trainer.StartSafe("Safe start: every option is off this time (vicex\\safe-mode)");
                break;
            case vicex::gta6::safe::Why::None:
                break;
        }
        double playSince = -1.0;
        bool stable = false;
        log::Write("menu built; entering the frame loop");
        vicex::PadInput input;
        Gamepad gamepad;
        FavoriteShortcutKeys shortcuts;
        OptionKeys optionKeys;
        bool promptHeld = false;
        bool announced = false;
        OpenLog openLog;

        // For porting (docs/PORTING.md): vicex\probe.on turns the probe on.
        std::unique_ptr<vicex::gta6::Probe> probe;
        std::error_code error;
        if (std::filesystem::exists(dataFolder / "probe.on", error)) {
            log::Write("probe.on found: the clock test is on; F10 in the game starts it");
            probe = std::make_unique<vicex::gta6::Probe>(dataFolder);
        }
        // For porting (docs/PORTING.md#watchpoints): vicex\watch.txt turns the
        // watchpoints on, looked for once a second.
        std::unique_ptr<vicex::gta6::Watcher> watcher;
        int framesToWatchCheck = 0;

        auto next = std::chrono::steady_clock::now();
        while (!g_stop.load()) {
            if (!watcher && --framesToWatchCheck <= 0) {
                framesToWatchCheck = 60;
                if (std::filesystem::exists(dataFolder / "watch.txt", error)) {
                    vicex::gta6::GameImage image;
                    vicex::gta6::FindGameImage(64u << 20, image);
                    log::Write("watch.txt found: watchpoints on, hits go to vicex\\watch.log");
                    watcher = std::make_unique<vicex::gta6::Watcher>(dataFolder, image);
                }
            }
            const double frameStart = NowMs();
            vicex::gta6::Overlay::PumpMessages();
            const bool found = game.Screen().Track();
            if (found && !announced) {
                log::Write("Found the game's window; press " + trainer.OpenKeyName() + " to open the menu");
                announced = true;
            }

            // Keys and buttons count only while the game is in front.
            const bool inFront = found && game.Screen().GameInFront();
            const double now = NowMs();
            vicex::PadState held;
            if (inFront) held = Either(ReadKeyboard(VirtualKeyFor(trainer.OpenKeyName())), gamepad.Read(trainer.PadOpenCombo()));
            else gamepad.Rest();
            const bool askingKey = trainer.WaitingForKey();
            const std::string padShortcut = inFront ? gamepad.ShortcutPressed() : std::string();
            if (askingKey && !padShortcut.empty()) {
                // LB + B is a button for the option, not a way out.
                trainer.PickKey(padShortcut, now);
                input.Update(held, now);
            }
            // The quick wheel: nothing else listens while it's up.
            const std::string wheelKey = trainer.WheelKeyName();
            const bool wheel = inFront && !askingKey &&
                               ((wheelKey != "Off" && KeyDown(static_cast<int>(VirtualKeyFor(wheelKey)))) ||
                                gamepad.WheelHeld(trainer.PadWheelCombo()));
            if (wheel || trainer.WheelOpen()) {
                const int fromPad = gamepad.WheelPick();
                trainer.Wheel(wheel, fromPad >= 0 ? fromPad : KeyboardWheelPick(), now);
            }
            const bool wheelUp = trainer.WheelOpen();
            if (wheelUp) held = {};
            const std::string promptKey = trainer.PromptKeyName();
            const bool prompt = inFront && !askingKey && promptKey != "Off" && KeyDown(static_cast<int>(VirtualKeyFor(promptKey)));
            if (prompt && !promptHeld && !wheelUp) trainer.UsePrompt(now);
            promptHeld = prompt;
            for (const auto action : input.Update(held, now)) {
                if (askingKey) {
                    // The next key is for an option, not for the menu.
                    if (action == vicex::Action::Back) trainer.PickKey({}, now);
                    continue;
                }
                trainer.OnAction(action, now);
                if (game.ConsumeTextInput()) {
                    // Enter or Esc may still be held from the text box: count
                    // what's held now as already pressed, and drop the rest.
                    input.Update(Either(ReadKeyboard(VirtualKeyFor(trainer.OpenKeyName())), gamepad.Read(trainer.PadOpenCombo())), NowMs());
                    break;
                }
            }

            if (inFront && !wheelUp) {
                if (const int favorite = shortcuts.Pressed(trainer.FavoriteShortcuts()); favorite != 0) {
                    trainer.UseFavorite(favorite, NowMs());
                }
            }
            if (!padShortcut.empty() && !askingKey && !wheelUp) trainer.UseShortcut(padShortcut, NowMs());
            if (!inFront || wheelUp || (!trainer.WaitingForKey() && trainer.Shortcuts().empty())) {
                optionKeys.Rest();
            } else {
                for (const std::string& key : optionKeys.Pressed()) {
                    if (askingKey) {
                        trainer.PickKey(key, NowMs());
                    } else if (!trainer.WaitingForKey()) {
                        trainer.UseShortcut(key, NowMs());
                    }
                }
            }

            openLog.Note(found, inFront, trainer.GetMenu().IsOpen());
            trainer.Tick(NowMs());
            // In play long enough: the saved options didn't crash this game.
            if (!stable) {
                const bool playing = game.InPlay();
                if (!playing) {
                    playSince = -1.0;
                } else if (playSince < 0.0) {
                    playSince = now;
                } else if (now - playSince >= vicex::gta6::safe::kStableMs) {
                    vicex::gta6::safe::Stable(dataFolder);
                    stable = true;
                }
            }
            if (probe) DrawProbeStatus(game.Screen(), probe->Status());
            game.Screen().Present(inFront);
            game.NoteOwnFrame(static_cast<float>(NowMs() - frameStart));

            next += kFrame;
            const auto now2 = std::chrono::steady_clock::now();
            if (next < now2) next = now2;  // fell behind (the text box, a slow frame): don't rush to catch up
            std::this_thread::sleep_until(next);
        }
    } catch (const std::exception& error) {
        log::Write(std::string("ViceX stopped after an error, the game goes on without it: ") + error.what());
    } catch (...) {
        log::Write("ViceX stopped after an unknown error, the game goes on without it");
    }
    Gdiplus::GdiplusShutdown(gdiplus);
    // Stopped on purpose (the loader's ws_stop): not an early end.
    vicex::gta6::safe::Stable(dataFolder);
    log::Write("ViceX stopped");
}

}  // namespace

// darner's mods folder, from the loader. Non-zero: ViceX is running.
extern "C" __declspec(dllexport) int ws_start(const wchar_t* modsFolder) {
    std::lock_guard<std::mutex> lock(g_lifecycle);
    if (g_thread != nullptr) return 1;
    if (modsFolder == nullptr || *modsFolder == L'\0') return 0;
    const auto dataFolder = std::filesystem::path(modsFolder) / vicex::darner::kFolder;
    log::Open(dataFolder);
    log::Write(std::string(vicex::kName) + " " + vicex::kVersion + " started (GTA VI)");
    g_stop = false;
    try {
        g_thread = new std::thread(Run, dataFolder);
    } catch (const std::exception& error) {
        log::Write(std::string("Couldn't start ViceX's thread: ") + error.what());
        return 0;
    }
    return 1;
}

// Returns once ViceX's thread has ended, so the DLL can be unloaded. A stuck
// thread is detached instead of hanging the host's unload forever.
extern "C" __declspec(dllexport) void ws_stop() {
    std::lock_guard<std::mutex> lock(g_lifecycle);
    if (g_thread == nullptr) return;
    g_stop = true;
    bool ended = false;
    if (const HANDLE handle = static_cast<HANDLE>(g_thread->native_handle()); handle != nullptr) {
        ended = WaitForSingleObject(handle, 5000) == WAIT_OBJECT_0;
    }
    if (!ended) {
        // Its code must stay mapped while it still runs: pin this DLL so the
        // loader's FreeLibrary can't unmap it under the thread.
        HMODULE self = nullptr;
        GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                           reinterpret_cast<LPCWSTR>(&ws_stop), &self);
        log::Write("ViceX thread didn't stop in time; left loaded");
        g_thread->detach();
    } else {
        g_thread->join();
    }
    delete g_thread;
    g_thread = nullptr;
}
