// Where a vehicle just made goes: in front of the player as before, or beside
// or behind them when a wall, another vehicle or someone is there. Straight
// lines are looked along at the height of a door: from the player to the
// place, and across it from corner to corner and end to end. Nothing here
// depends on the game.
#pragma once

#include <algorithm>
#include <cmath>

namespace vicex::gta6::spot {

struct Size {
    float width = 2.0f, length = 4.8f;  // metres; an ordinary car's when the game doesn't say
};
struct Place {
    float right = 0.0f, ahead = 0.0f;  // of the player, facing the player's way
};

constexpr float kAhead = 5.8f;  // where a car has always gone
constexpr float kGap = 1.2f;    // between the player and the nearest side of it
constexpr int kPlaces = 8;

inline Size Sane(float width, float length) {
    Size s;
    if (std::isfinite(width) && width > 0.3f && width < 100.0f) s.width = width;
    if (std::isfinite(length) && length > 0.5f && length < 100.0f) s.length = length;
    return s;
}

// The places tried, the one liked most first.
inline Place Candidate(int i, const Size& size) {
    const float ahead = std::max(kAhead, size.length * 0.5f + kGap + 1.0f), side = size.width * 0.5f + kGap;
    switch (i) {
        case 0: return {0.0f, ahead};
        case 1: return {side + size.width * 0.5f, ahead};
        case 2: return {-side - size.width * 0.5f, ahead};
        case 3: return {side, 0.0f};
        case 4: return {-side, 0.0f};
        case 5: return {0.0f, -ahead};
        case 6: return {side + size.width * 0.5f, -ahead};
        default: return {-side - size.width * 0.5f, -ahead};
    }
}

// Blocked: something is on the way there, a wall for one, so a vehicle would
// end up behind it. Tight: only the place itself has something in it.
enum class Room { Blocked, Tight, Free };

// `clear(from, to)`: nothing between two places at that height. The way there
// is asked first.
template <class Clear>
Room Look(int i, const Size& size, Clear&& clear) {
    const Place p = Candidate(i, size);
    const float w = size.width * 0.5f + 0.15f, l = size.length * 0.5f + 0.2f;
    // From half a metre off the player's middle: not from inside them.
    const float away = std::max(0.01f, std::sqrt(p.right * p.right + p.ahead * p.ahead));
    if (!clear(Place{p.right / away * 0.5f, p.ahead / away * 0.5f}, p)) return Room::Blocked;
    return clear(Place{p.right - w, p.ahead - l}, Place{p.right + w, p.ahead + l}) &&
                   clear(Place{p.right + w, p.ahead - l}, Place{p.right - w, p.ahead + l}) &&
                   clear(Place{p.right, p.ahead - l}, Place{p.right, p.ahead + l})
               ? Room::Free
               : Room::Tight;
}

}  // namespace vicex::gta6::spot
