// Keeps the controller's menu buttons away from the game while ViceX's menu
// is open, through a page darner shares with mod menus when DARNER_TRAINER=1
// is set (off by default; darner's README). darner maps it at a fixed
// address: a magic number and a version, the pads' buttons, then two words
// the menu writes, 1 while it is open and a heartbeat that changes while it
// runs. While both say so, darner holds back the D-pad, A, B, LB and RB.
// A heartbeat that stops ends the hold within a second, so a ViceX that
// stops or crashes can't leave the controller held.
//
// Without the setting there is no page and this does nothing. Keys typed on
// the keyboard aren't held: the number pad keys reach nothing in the game.
#pragma once

#include <cstdint>

namespace vicex::gta6 {

class DarnerPadHold {
public:
    static constexpr std::uintptr_t kAddress = 0x5A524F580000;  // "ZROX"
    static constexpr std::uint32_t kMagic = 0x5A524F58;

    explicit DarnerPadHold(std::uintptr_t address = kAddress) : address_(address) {}
    ~DarnerPadHold();
    DarnerPadHold(const DarnerPadHold&) = delete;
    DarnerPadHold& operator=(const DarnerPadHold&) = delete;

    // At the start of every frame: lets the buttons go if the menu didn't
    // ask for them last frame.
    void BeginFrame();
    void MenuOpenThisFrame();
    bool Attached() const { return page_ != nullptr; }

private:
    bool Attach();
    void SetOpen(bool open);

    std::uintptr_t address_;
    volatile long* page_ = nullptr;
    unsigned long long nextTry_ = 0;  // GetTickCount64 time of the next look for the page
    bool open_ = false;
    bool askedThisFrame_ = false;
};

}  // namespace vicex::gta6
