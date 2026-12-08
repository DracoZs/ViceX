// A small text box over the game, for the menu's search. The game's own
// on-screen keyboard isn't reachable without a script loader, so ViceX shows
// its own window, takes the keyboard while it's open and gives it back after.
#pragma once

#include <windows.h>

#include <atomic>
#include <string>

namespace vicex::gta6 {

// Blocks until the player presses Enter (true) or Esc (false), or until stop
// is set (false), as when the core is being unloaded.
bool AskForText(HWND game, const std::wstring& title, std::wstring& text, const std::atomic<bool>& stop);

}  // namespace vicex::gta6
