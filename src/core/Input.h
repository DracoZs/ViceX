#pragma once

namespace vicex {

// What the player asked the menu to do. Each adapter maps its own keys and
// buttons to these.
enum class Action {
    ToggleMenu,
    Up,
    Down,
    Left,
    Right,
    Select,
    Back,
    Favorite,  // pin or unpin the selected option
};

}  // namespace vicex
