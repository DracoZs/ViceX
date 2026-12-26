// Keeps the menu's keys away from the game while the menu is open.
//
// The hosts read the keyboard by polling GetAsyncKeyState for every key, and
// the poll goes through their own import table. This swaps that entry for a
// function that reports the menu's keys (the arrows, Enter and Backspace) as
// up while the menu asks for them, and calls the real GetAsyncKeyState for
// everything else. ViceX's own reads go through vicex_core.dll's import
// table, which isn't touched, so the menu keeps seeing the keys.
//
// Darner Native hears of keys in two more ways, held back only there:
// - its window's messages: a press is kept for the next frame even if the
//   poll never sees it. A hook on that window's thread empties the menu's
//   key-down messages, and goes away when the menu closes.
// - TrueKeys, its keyboard controls, looks GetAsyncKeyState up by itself and
//   keeps the address in the library's data. It looks it up on its first key
//   in play, so the address is searched for each time the menu opens until
//   it's found.
//
// The ask is a timestamp, not a flag: if ViceX's thread stops, the hold
// ends within a third of a second by itself.
#pragma once

#include <windows.h>

#include <atomic>

namespace vicex::gta6 {

class MenuKeyBlock {
public:
    MenuKeyBlock();
    ~MenuKeyBlock();
    MenuKeyBlock(const MenuKeyBlock&) = delete;
    MenuKeyBlock& operator=(const MenuKeyBlock&) = delete;

    // While the menu is open, every frame, on ViceX's thread. `game`: the
    // game's window, null while there's none.
    void MenuOpenThisFrame(HWND game);
    // Every frame: lets go of the window's messages once the menu closed.
    void BeginFrame();

    // Whether the window's messages are being watched (tests).
    bool WatchingMessages() const { return messages_ != nullptr; }

private:
    static SHORT WINAPI HookedGetAsyncKeyState(int virtualKey);
    static LRESULT CALLBACK Message(int code, WPARAM removed, LPARAM message);
    static bool Holding();
    // Points the host's GetAsyncKeyState imports here.
    static void Install();
    // The same for the address TrueKeys keeps.
    static void InstallKept();
    static bool Hook(void** slot);

    static std::atomic<unsigned long long> asked_;  // GetTickCount64 of the last ask
    HHOOK messages_ = nullptr;
    HWND watched_ = nullptr;
};

}  // namespace vicex::gta6
