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
    keys.open = KeyDown(static_cast<int>(openKey));
    return keys;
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
        if (getState_(0, &state) != ERROR_SUCCESS) return pad;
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
            case vicex::PadOpen::Off: pad.open = false; break;
        }
        return pad;
    }

private:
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

vicex::PadState Either(const vicex::PadState& a, const vicex::PadState& b) {
    vicex::PadState both;
    both.up = a.up || b.up;
    both.down = a.down || b.down;
    both.left = a.left || b.left;
    both.right = a.right || b.right;
    both.select = a.select || b.select;
    both.back = a.back || b.back;
    both.favorite = a.favorite || b.favorite;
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
            if (std::chrono::steady_clock::now() > giveUp) {
                log::Write("Didn't find the game's image: options that change the game stay hidden");
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(250));
        }
        if (!g_stop.load()) game.ClassifyVehicles();
        // Translation files (vicex\lang\*.txt) before the menu: they can add languages.
        for (const auto& note : vicex::lang::LoadFolder(dataFolder / "lang")) log::Write(note);
        vicex::Trainer trainer(game);
        log::Write("menu built; entering the frame loop");
        vicex::PadInput input;
        Gamepad gamepad;
        FavoriteShortcutKeys shortcuts;
        bool announced = false;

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
            for (const auto action : input.Update(held, now)) {
                trainer.OnAction(action, now);
                if (game.ConsumeTextInput()) {
                    // Enter or Esc may still be held from the text box: count
                    // what's held now as already pressed, and drop the rest.
                    input.Update(Either(ReadKeyboard(VirtualKeyFor(trainer.OpenKeyName())), gamepad.Read(trainer.PadOpenCombo())), NowMs());
                    break;
                }
            }

            if (inFront) {
                if (const int favorite = shortcuts.Pressed(trainer.FavoriteShortcuts()); favorite != 0) {
                    trainer.UseFavorite(favorite, NowMs());
                }
            }

            trainer.Tick(NowMs());
            if (probe) DrawProbeStatus(game.Screen(), probe->Status());
            game.Screen().Present(inFront);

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
