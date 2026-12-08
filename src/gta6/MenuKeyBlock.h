// Keeps the menu's keys away from the game while the menu is open.
//
// darner and larp read the keyboard by polling GetAsyncKeyState for every
// key (their gameinput modules), so messages and hooks can't hold a key
// back — but the poll goes through the host exe's own import table. This
// swaps that one entry for a function that reports the menu's keys (the
// arrows, Enter and Backspace) as up while the menu asks for them, and
// calls the real GetAsyncKeyState for everything else. ViceX's own reads go
// through vicex_core.dll's import table, which isn't touched, so the menu
// keeps seeing the keys.
//
// The ask is a timestamp, not a flag: if ViceX's thread stops, the hold
// ends within a third of a second by itself.
#pragma once

#include <atomic>

namespace vicex::gta6 {

class MenuKeyBlock {
public:
    MenuKeyBlock();
    ~MenuKeyBlock();
    MenuKeyBlock(const MenuKeyBlock&) = delete;
    MenuKeyBlock& operator=(const MenuKeyBlock&) = delete;

    // While the menu is open, every frame.
    void MenuOpenThisFrame();

private:
    static short HookedGetAsyncKeyState(int virtualKey);
    // Finds the host exe's GetAsyncKeyState imports and points them here.
    static void Install();

    static std::atomic<unsigned long long> asked_;  // GetTickCount64 of the last ask
};

}  // namespace vicex::gta6
