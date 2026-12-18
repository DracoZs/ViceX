#include "core/PadInput.h"

namespace vicex {

namespace {
constexpr double kFirstRepeatMs = 400.0;  // hold this long before repeating
constexpr double kRepeatMs = 110.0;       // then repeat this often
}  // namespace

void PadInput::Step(bool held, Direction& direction, Action action, double nowMs,
                    std::vector<Action>& actions) {
    if (held && !direction.held) {
        if (!direction.blocked) actions.push_back(action);
        direction.nextRepeatMs = nowMs + kFirstRepeatMs;
    } else if (held && !direction.blocked && nowMs >= direction.nextRepeatMs) {
        actions.push_back(action);
        direction.nextRepeatMs = nowMs + kRepeatMs;
    }
    if (!held) direction.blocked = false;
    direction.held = held;
}

std::vector<Action> PadInput::Update(const PadState& held, double nowMs) {
    std::vector<Action> actions;

    if (held.open && !openHeld_) actions.push_back(Action::ToggleMenu);
    openHeld_ = held.open;

    if (held.open) {
        // The combo includes a direction. Don't also move, and don't repeat
        // that direction until it's released.
        for (auto* direction : {&up_, &down_, &left_, &right_}) direction->blocked = true;
        up_.held = held.up;
        down_.held = held.down;
        left_.held = held.left;
        right_.held = held.right;
    } else {
        Step(held.up, up_, Action::Up, nowMs, actions);
        Step(held.down, down_, Action::Down, nowMs, actions);
        Step(held.left, left_, Action::Left, nowMs, actions);
        Step(held.right, right_, Action::Right, nowMs, actions);
        if (held.select && !selectHeld_) actions.push_back(Action::Select);
        if (held.back && !backHeld_) actions.push_back(Action::Back);
        if (held.favorite && !favoriteHeld_) actions.push_back(Action::Favorite);
        if (held.shortcut && !shortcutHeld_) actions.push_back(Action::Shortcut);
    }

    selectHeld_ = held.select;
    backHeld_ = held.back;
    favoriteHeld_ = held.favorite;
    shortcutHeld_ = held.shortcut;
    return actions;
}

}  // namespace vicex
