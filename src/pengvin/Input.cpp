#include "pengvin/Input.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <utility>

namespace vicex::pengvin {

namespace {

// PengVIn's key codes are the usual virtual-key ones.
enum : int {
    kBack = 0x08, kEnter = 0x0D, kShift = 0x10, kCtrl = 0x11, kAlt = 0x12, kEsc = 0x1B, kSpace = 0x20,
    kHome = 0x24, kLeft = 0x25, kUp = 0x26, kRight = 0x27, kDown = 0x28, kInsert = 0x2D, kNum0 = 0x60, kF1 = 0x70
};
constexpr std::uint32_t kMenuButtons = PENGVIN_PAD_A | PENGVIN_PAD_B | PENGVIN_PAD_X | PENGVIN_PAD_DPAD_UP |
                                       PENGVIN_PAD_DPAD_DOWN | PENGVIN_PAD_DPAD_LEFT | PENGVIN_PAD_DPAD_RIGHT;

bool MenuKey(int vk) {
    return (vk >= kLeft && vk <= kDown) || vk == kEnter || vk == kBack || (vk >= kNum0 && vk <= kNum0 + 9) || vk == 'F' ||
           vk == 'K';
}

bool ComboHeld(std::uint32_t buttons, PadOpen combo) {
    const auto both = [buttons](std::uint32_t a, std::uint32_t b) { return (buttons & a) != 0 && (buttons & b) != 0; };
    switch (combo) {
        case PadOpen::RbRight: return both(PENGVIN_PAD_RIGHT_SHOULDER, PENGVIN_PAD_DPAD_RIGHT);
        case PadOpen::LbRb: return both(PENGVIN_PAD_LEFT_SHOULDER, PENGVIN_PAD_RIGHT_SHOULDER);
        case PadOpen::LsRs: return both(PENGVIN_PAD_LEFT_THUMB, PENGVIN_PAD_RIGHT_THUMB);
        case PadOpen::Off: break;
    }
    return false;
}

// Which of the quick wheel's eight places a direction points at, 0 at the top
// and on clockwise; -1 when it isn't pushed far enough.
int WheelPlace(float x, float y) {
    if (x * x + y * y < 0.49f * 0.49f) return -1;
    const float turn = std::atan2(x, y) / (3.14159265f / 4.0f);
    return (static_cast<int>(std::lround(turn)) + 8) % 8;
}

float Stick(float value) {
    constexpr float kDeadZone = 0.24f;
    if (!(std::fabs(value) > kDeadZone)) return 0.0f;
    return std::clamp((value - std::copysign(kDeadZone, value)) / (1.0f - kDeadZone), -1.0f, 1.0f);
}

}  // namespace

int KeyCode(const std::string& name) {
    if (name == "Insert") return kInsert;
    if (name == "Home") return kHome;
    if (name.rfind("Num ", 0) == 0 && name.size() == 5) return kNum0 + (name.back() - '0');
    if (name.size() >= 2 && name[0] == 'F') {
        const int number = std::atoi(name.c_str() + 1);
        return number >= 1 && number <= 24 ? kF1 + number - 1 : 0;
    }
    return name.size() == 1 ? static_cast<unsigned char>(name[0]) : 0;
}

// ---------- PengVIn's input thread ----------

bool Input::Key(std::uint8_t vk, bool down) {
    std::lock_guard<std::mutex> hold(lock_);
    if (!down) {
        held_[vk] = false;
        // Whoever got the press gets the release: a key let go after the menu
        // closed must not stay down in the game, or half reach it.
        return std::exchange(taken_[vk], false);
    }
    const bool fresh = !held_[vk];
    held_[vk] = true;
    if (fresh) tapped_[vk] = true;
    if (typing_) {
        if (vk == kBack) ++edits_.erase;
        if (vk == kEnter && fresh) edits_.done = true;
        if (vk == kEsc && fresh) edits_.cancel = true;
    }
    if (!fresh) return taken_[vk];
    taken_[vk] = typing_ || askingKey_ || vk == openKey_ || (menuOpen_ && MenuKey(vk)) ||
                 (wheel_ && ((vk >= kLeft && vk <= kDown) || (vk >= '1' && vk <= '8') || (vk >= kNum0 && vk <= kNum0 + 9)));
    return taken_[vk];
}

std::uint32_t Input::Pad(std::uint32_t slot, bool connected, const pengvin_pad_t& pad) {
    std::lock_guard<std::mutex> hold(lock_);
    // The pad in use: the first one pressed takes over.
    if (slot != padSlot_ && (!connected || pad.buttons == 0)) return 0;
    padSlot_ = slot;
    const pengvin_pad_t next = connected ? pad : pengvin_pad_t{};
    const std::uint32_t fresh = next.buttons & ~pad_.buttons;
    padTapped_ |= fresh;
    pad_ = next;
    padTaken_ &= next.buttons;
    if (menuOpen_ || typing_ || wheel_) padTaken_ |= fresh & kMenuButtons;
    if (askingKey_) padTaken_ |= fresh;
    if (ComboHeld(next.buttons, combo_)) padTaken_ |= fresh;  // the press that completes it
    return padTaken_;
}

// ---------- The HUD thread ----------

void Input::Read(bool windowInFront) {
    std::lock_guard<std::mutex> hold(lock_);
    if (!windowInFront) {
        // Releases may never come while another window has the keyboard.
        held_ = tapped_ = taken_ = {};
        pad_ = {};
        padTapped_ = padTaken_ = 0;
    }
    for (std::size_t i = 0; i < now_.size(); ++i) now_[i] = held_[i] || tapped_[i];
    tapped_ = {};
    // Shift, Ctrl and Alt may come as their left and right ones.
    for (std::size_t i = 0; i < 3; ++i) {
        const std::size_t either = kShift + i, left = 0xA0 + i * 2;
        now_[either] = now_[either] || now_[left] || now_[left + 1];
    }
    padNow_ = pad_;
    padNow_.buttons |= std::exchange(padTapped_, 0u);
}

void Input::Mode(bool menuOpen, bool typing, bool wheel, bool askingKey, int openKey, PadOpen combo) {
    std::lock_guard<std::mutex> hold(lock_);
    if (typing && !typing_) edits_ = {};
    menuOpen_ = menuOpen;
    typing_ = typing;
    wheel_ = wheel;
    askingKey_ = askingKey;
    openKey_ = openKey;
    combo_ = combo;
}

PadState Input::Menu() const {
    PadState s;
    s.up = Down(kUp) || Down(kNum0 + 8) || Has(PENGVIN_PAD_DPAD_UP);
    s.down = Down(kDown) || Down(kNum0 + 2) || Has(PENGVIN_PAD_DPAD_DOWN);
    s.left = Down(kLeft) || Down(kNum0 + 4) || Has(PENGVIN_PAD_DPAD_LEFT);
    s.right = Down(kRight) || Down(kNum0 + 6) || Has(PENGVIN_PAD_DPAD_RIGHT);
    s.select = Down(kEnter) || Down(kNum0 + 5) || Has(PENGVIN_PAD_A);
    s.back = Down(kBack) || Down(kNum0) || Has(PENGVIN_PAD_B);
    s.favorite = Down('F') || Has(PENGVIN_PAD_X);
    s.shortcut = Down('K');
    s.open = Down(openKey_) || ComboHeld(padNow_.buttons, combo_);
    return s;
}

bool Input::WheelHeld(Trainer::PadWheel combo) const {
    using Wheel = Trainer::PadWheel;
    switch (combo) {
        case Wheel::LbLeft: return Has(PENGVIN_PAD_LEFT_SHOULDER) && Has(PENGVIN_PAD_DPAD_LEFT);
        case Wheel::RbLeft: return Has(PENGVIN_PAD_RIGHT_SHOULDER) && Has(PENGVIN_PAD_DPAD_LEFT);
        case Wheel::LsRs: return Has(PENGVIN_PAD_LEFT_THUMB) && Has(PENGVIN_PAD_RIGHT_THUMB);
        case Wheel::Off: break;
    }
    return false;
}

int Input::WheelPick() const {
    if (const int right = WheelPlace(padNow_.right_x, padNow_.right_y); right >= 0) return right;
    if (const int left = WheelPlace(padNow_.left_x, padNow_.left_y); left >= 0) return left;
    for (int i = 0; i < 8; ++i) {
        if (Down('1' + i)) return i;
    }
    static constexpr int kEdges[] = {8, 9, 6, 3, 2, 1, 4, 7};
    for (int i = 0; i < 8; ++i) {
        if (Down(kNum0 + kEdges[i])) return i;
    }
    return WheelPlace(static_cast<float>(Down(kRight)) - static_cast<float>(Down(kLeft)),
                      static_cast<float>(Down(kUp)) - static_cast<float>(Down(kDown)));
}

std::string Input::PadShortcutPressed() {
    std::string held;
    const bool lb = Has(PENGVIN_PAD_LEFT_SHOULDER), rb = Has(PENGVIN_PAD_RIGHT_SHOULDER);
    if (lb != rb) {
        static constexpr std::pair<std::uint32_t, const char*> kButtons[] = {
            {PENGVIN_PAD_A, "A"},           {PENGVIN_PAD_B, "B"},          {PENGVIN_PAD_X, "X"},
            {PENGVIN_PAD_Y, "Y"},           {PENGVIN_PAD_DPAD_UP, "up"},   {PENGVIN_PAD_DPAD_DOWN, "down"},
            {PENGVIN_PAD_DPAD_LEFT, "left"}, {PENGVIN_PAD_DPAD_RIGHT, "right"}, {PENGVIN_PAD_LEFT_THUMB, "LS"},
            {PENGVIN_PAD_RIGHT_THUMB, "RS"}};
        for (const auto& [button, name] : kButtons) {
            if (!Has(button)) continue;
            held = std::string(lb ? "Pad LB+" : "Pad RB+") + name;
            break;
        }
    }
    const bool pressed = !held.empty() && held != padShortcut_;
    padShortcut_ = held;
    return pressed ? held : std::string();
}

int Input::FavoritePressed(Trainer::FavoriteKeys mode) {
    using Keys = Trainer::FavoriteKeys;
    const bool modifier = (mode == Keys::Ctrl && Down(kCtrl)) || (mode == Keys::Alt && Down(kAlt));
    int pressed = 0;
    for (int i = 0; i < 9; ++i) {
        const bool down = modifier && Down('1' + i);
        if (down && !favorites_[static_cast<std::size_t>(i)]) pressed = i + 1;
        favorites_[static_cast<std::size_t>(i)] = down;
    }
    return pressed;
}

std::vector<std::string> Input::OptionKeysPressed() {
    if (optionKeys_.empty()) {
        for (const std::string& name : Trainer::ShortcutKeyNames()) optionKeys_.push_back({name, KeyCode(name), false});
    }
    std::vector<std::string> pressed;
    const char* with = Down(kCtrl) ? "Ctrl+" : Down(kAlt) ? "Alt+" : Down(kShift) ? "Shift+" : "";
    for (Watched& key : optionKeys_) {
        const bool down = Down(key.code);
        // What's already held when it starts looking isn't a press.
        if (down && !key.held && looking_) pressed.push_back(with + key.name);
        key.held = down;
    }
    looking_ = true;
    return pressed;
}

void Input::FlyKeys(float& forward, float& right, float& up, bool& fast) const {
    // Keyboard: W/S, A/D, Space up, Ctrl down, Shift faster. Gamepad: the
    // left stick, X up, B down, A faster.
    const auto axis = [this](int more, int less) { return static_cast<float>(Down(more)) - static_cast<float>(Down(less)); };
    forward = std::clamp(axis('W', 'S') + Stick(padNow_.left_y), -1.0f, 1.0f);
    right = std::clamp(axis('D', 'A') + Stick(padNow_.left_x), -1.0f, 1.0f);
    up = std::clamp(axis(kSpace, kCtrl) + static_cast<float>(Has(PENGVIN_PAD_X)) - static_cast<float>(Has(PENGVIN_PAD_B)),
                    -1.0f, 1.0f);
    fast = Down(kShift) || Has(PENGVIN_PAD_A);
}

Input::Edits Input::TakeEdits() {
    std::lock_guard<std::mutex> hold(lock_);
    return std::exchange(edits_, Edits{});
}

}  // namespace vicex::pengvin
