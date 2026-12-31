// A text box over the game: the menu's search, names, coordinates and amounts.
// The game's own on-screen keyboard isn't reachable without a script loader, so
// ViceX shows its own window, takes the keyboard while it's open and gives it
// back after.
//
// Two windows, one over the other: the card, drawn here with soft corners and a
// shadow, and on it one of Windows' own edit fields, which brings the clipboard,
// the selection and the input methods of Chinese, Japanese and Korean.
#pragma once

#include <windows.h>

#include <atomic>
#include <filesystem>
#include <functional>
#include <string>

namespace vicex::gta6 {

struct TextBox {
    std::wstring title;
    std::wstring detail;  // under the title; may be empty
    std::wstring hint;    // under the field while there's nothing wrong; may be empty
    bool amount = false;  // dollars: digits only, grouped by three, after a "$"
    bool motion = true;   // comes in with a short fade
    // What's wrong with the text, in the menu's language; empty when it will
    // do. Asked as it's typed, and Enter only takes a text that will do.
    std::function<std::wstring(const std::wstring&)> problem;
};

// Blocks until the player presses Enter (true) or Esc (false), or until stop
// is set (false), as when the core is being unloaded.
bool AskForText(HWND game, const TextBox& box, std::wstring& text, const std::atomic<bool>& stop);

// For tests and pictures: the box as it looks with `text` typed in it, over
// `backdrop` (a picture) made darker, `width` x `height`. Shows no window.
bool SaveTextBoxPng(const TextBox& box, const std::wstring& text, int width, int height, const std::filesystem::path& backdrop,
                    const std::filesystem::path& file);

// How much darker the game gets behind it.
constexpr float kTextBoxDim = 0.42f;

}  // namespace vicex::gta6
