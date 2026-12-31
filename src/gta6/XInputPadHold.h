// Keeps the controller's menu buttons away from the game while ViceX's menu
// is open, in a host with no controller page for trainers: VODKA, Tequila,
// DarlingLucia, victory-bogdy (both editions), CoroQ, Kelvaroq, and larp, Suspect and
// Mandy when they weren't told to share theirs (Host.h's HoldsPadOnImport;
// DarnerPadHold finds nothing there).
//
// They read Xbox pads with XInputGetState through the exe's own import table
// (from xinput1_4.dll), or its table of delayed imports (LarpMoreBetter).
// This swaps that entry for a function that calls the real one and clears the menu's buttons (the D-pad, A, B, X, LB
// and RB) in what the game gets while the menu asks for them. ViceX's own
// reads go through GetProcAddress, which isn't touched, so the menu still
// sees the buttons.
//
// CoroQ, Kelvaroq and victory-bogdy for NVIDIA ask XInputGetStateEx instead when the player opens their
// own menu with the guide button, which only that one tells of: each looks the
// function up by its number and keeps the address in its own data. There
// (`keptToo`) the address is searched for each time the menu opens, until it's
// found.
//
// A button down when the menu closes stays hidden until
// it's let go, so the B that closed the menu doesn't reach the game.
//
// The ask is a timestamp, not a flag: if ViceX's thread stops, the hold ends
// within a third of a second by itself. Controllers the host reads another way
// are held there: through SDL in SdlPadHold, PlayStation ones it reads from
// the device in HidPadHold.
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
    // `keptToo`: and the XInputGetStateEx it keeps, as CoroQ does.
    explicit XInputPadHold(bool install, bool keptToo = false);
    ~XInputPadHold();
    XInputPadHold(const XInputPadHold&) = delete;
    XInputPadHold& operator=(const XInputPadHold&) = delete;

    // While the menu is open, every frame.
    void MenuOpenThisFrame();
    bool Installed() const;

private:
    static unsigned long __stdcall HookedXInputGetState(unsigned long user, void* state);
    static unsigned long __stdcall HookedXInputGetStateEx(unsigned long user, void* state);
    // What the game gets of a state the real function filled in.
    static void TakeButtons(unsigned long user, void* state);
    static bool Holding();
    static void Install();
    static bool InstallKept();
    static bool Hook(void** slot, void* hook);

    static std::atomic<unsigned long long> asked_;  // GetTickCount64 of the last ask

    bool lookForKept_ = false;  // it hasn't been found yet
};

}  // namespace vicex::gta6
