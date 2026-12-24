// Keeps the controller's menu buttons away from the game while ViceX's menu
// is open, in a host with no controller page for trainers: VODKA, Tequila,
// DarlingLucia, victory-bogdy, and larp without LARP_TRAINER=1 (Host.h's
// HoldsPadOnImport; DarnerPadHold finds nothing there).
//
// They read Xbox pads with XInputGetState through the exe's own import table
// (from xinput1_4.dll), or its table of delayed imports (LarpMoreBetter).
// This swaps that entry for a function that calls the real one and clears the menu's buttons (the D-pad, A, B, X, LB
// and RB) in what the game gets while the menu asks for them. ViceX's own
// reads go through GetProcAddress, which isn't touched, so the menu still
// sees the buttons. A button down when the menu closes stays hidden until
// it's let go, so the B that closed the menu doesn't reach the game.
//
// The ask is a timestamp, not a flag: if ViceX's thread stops, the hold ends
// within a third of a second by itself. PlayStation pads the host reads
// through SDL or HID (VODKA's DualSense support) aren't held; ViceX's menu
// reads XInput only, so they don't drive it either.
#pragma once

#include <atomic>
#include <cstdint>

namespace vicex::gta6 {

// The buttons ViceX's menu reads (XINPUT_GAMEPAD_*): the D-pad, LB and RB
// (the open combos), A, B and X.
constexpr std::uint16_t kPadMenuButtons = 0x0001 | 0x0002 | 0x0004 | 0x0008  // D-pad up, down, left, right
                                          | 0x0100 | 0x0200                   // LB, RB
                                          | 0x1000 | 0x2000 | 0x4000;         // A, B, X

// What the game gets of `buttons`: while the menu holds the pad
// (`holding`), none of kPadMenuButtons; after, none of those still down
// since. `sticky` is carried from one call to the next, one per pad.
inline std::uint16_t PadButtonsForGame(std::uint16_t buttons, bool holding, std::uint16_t& sticky) {
    if (holding) {
        sticky = static_cast<std::uint16_t>(buttons & kPadMenuButtons);
        return static_cast<std::uint16_t>(buttons & ~kPadMenuButtons);
    }
    sticky = static_cast<std::uint16_t>(sticky & buttons);  // a button let go goes back to the game
    return static_cast<std::uint16_t>(buttons & ~sticky);
}

class XInputPadHold {
public:
    // `install`: hook the host's XInputGetState; otherwise this does nothing.
    explicit XInputPadHold(bool install);
    ~XInputPadHold();
    XInputPadHold(const XInputPadHold&) = delete;
    XInputPadHold& operator=(const XInputPadHold&) = delete;

    // While the menu is open, every frame.
    void MenuOpenThisFrame();
    bool Installed() const;

private:
    static unsigned long __stdcall HookedXInputGetState(unsigned long user, void* state);
    static void Install();
    static bool Hook(void** slot);

    static std::atomic<unsigned long long> asked_;  // GetTickCount64 of the last ask
};

}  // namespace vicex::gta6
