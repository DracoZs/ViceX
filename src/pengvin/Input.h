// The keyboard and gamepads as PengVIn reports them: its input thread calls
// Key and Pad, and the HUD thread reads what's held once per menu frame.
// While the menu is open its own keys are kept from the game; the rest (WASD,
// the sticks) still reach it, as on ViceX's other hosts.
#pragma once

#include <array>
#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

#include "core/PadInput.h"
#include "core/Trainer.h"
#include "pengvin_mod.h"

namespace vicex::pengvin {

int KeyCode(const std::string& name);  // "F5", "Insert", "K", "Num 7"...; 0 when it isn't one

class Input {
public:
    // ---------- PengVIn's input thread ----------
    bool Key(std::uint8_t vk, bool down);  // true: ViceX's, not the game's
    std::uint32_t Pad(std::uint32_t slot, bool connected, const pengvin_pad_t& pad);  // the buttons kept from the game

    // ---------- The HUD thread ----------
    // Reads what's held; a tap shorter than a frame counts as held for one.
    void Read(bool windowInFront);
    // What the menu is doing, so the next keys go to the right place.
    void Mode(bool menuOpen, bool typing, bool wheel, bool askingKey, int openKey, PadOpen combo);

    bool Down(int vk) const { return vk > 0 && vk < 256 && now_[static_cast<std::size_t>(vk)]; }
    PadState Menu() const;  // keyboard and gamepad together
    bool WheelHeld(Trainer::PadWheel combo) const;
    int WheelPick() const;
    std::string PadShortcutPressed();  // "Pad LB+A" once per press
    int FavoritePressed(Trainer::FavoriteKeys mode);
    std::vector<std::string> OptionKeysPressed();
    void RestOptionKeys() { looking_ = false; }
    void FlyKeys(float& forward, float& right, float& up, bool& fast) const;
    // How many times Backspace, Enter and Esc were pressed (or repeated) while typing.
    struct Edits {
        int erase = 0;
        bool done = false, cancel = false;
    };
    Edits TakeEdits();

private:
    bool Has(std::uint32_t button) const { return (padNow_.buttons & button) != 0; }

    struct Watched {
        std::string name;
        int code;
        bool held;
    };

    std::mutex lock_;
    std::array<bool, 256> held_{}, tapped_{}, taken_{};
    pengvin_pad_t pad_{};
    std::uint32_t padTapped_ = 0, padTaken_ = 0;
    std::uint32_t padSlot_ = 0;
    Edits edits_;
    bool menuOpen_ = false, typing_ = false, wheel_ = false, askingKey_ = false;
    int openKey_ = 0;
    PadOpen combo_ = PadOpen::RbRight;

    // The HUD thread's own.
    std::array<bool, 256> now_{};
    pengvin_pad_t padNow_{};
    std::string padShortcut_;
    std::array<bool, 9> favorites_{};
    std::vector<Watched> optionKeys_;
    bool looking_ = false;
};

}  // namespace vicex::pengvin
