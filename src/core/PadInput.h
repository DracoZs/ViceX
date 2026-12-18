// Turns gamepad buttons into menu actions. Adapters only report which buttons
// are held each frame; this decides when that counts as a press.
#pragma once

#include <vector>

#include "core/Input.h"

namespace vicex {

// The gamepad buttons that open the menu (Settings > Gamepad open).
enum class PadOpen { RbRight, LbRb, LsRs, Off };

struct PadState {
    bool up = false;
    bool down = false;
    bool left = false;
    bool right = false;
    bool select = false;  // usually A / Cross
    bool back = false;    // usually B / Circle
    bool favorite = false;  // usually X / Square
    bool shortcut = false;  // keyboards only
    bool open = false;    // the open-menu combo (PadOpen)
};

class PadInput {
public:
    // One action per press, and repeated actions while a direction stays held.
    std::vector<Action> Update(const PadState& held, double nowMs);

private:
    struct Direction {
        bool held = false;
        bool blocked = false;  // used by the open combo, ignored until released
        double nextRepeatMs = 0.0;
    };

    void Step(bool held, Direction& direction, Action action, double nowMs,
              std::vector<Action>& actions);

    Direction up_, down_, left_, right_;
    bool selectHeld_ = false;
    bool backHeld_ = false;
    bool favoriteHeld_ = false;
    bool shortcutHeld_ = false;
    bool openHeld_ = false;
};

}  // namespace vicex
