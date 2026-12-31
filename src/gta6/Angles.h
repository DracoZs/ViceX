// The game's natives count every angle in RADIANS, unlike GTA V's: headings
// (GET and SET_ENTITY_HEADING), rotations (GET_GAMEPLAY_CAM_ROT, SET_ENTITY_
// ROTATION) and a new ped's facing. Measured in the game on 2026-12-31 against
// GET_ENTITY_FORWARD_VECTOR; a heading like 90 is ignored. 0 is north (+y) and
// it grows to the left. Nothing here depends on Windows: src/pengvin uses it too.
#pragma once

#include <cmath>

namespace vicex::gta6::angle {

constexpr float kHalfTurn = 3.14159265f, kTurn = 2.0f * kHalfTurn;

inline float ToDegrees(float radians) { return radians * 180.0f / kHalfTurn; }
inline float ToRadians(float degrees) { return degrees * kHalfTurn / 180.0f; }

// The same way, from 0 up to a whole turn: what the game itself gives.
inline float Heading(float radians) {
    if (!std::isfinite(radians)) return 0.0f;
    const float h = std::fmod(radians, kTurn);
    return h < 0.0f ? h + kTurn : h;
}

// The way something looks, as a vector one long.
inline void Direction(float pitch, float heading, float dir[3]) {
    dir[0] = -std::sin(heading) * std::cos(pitch);
    dir[1] = std::cos(heading) * std::cos(pitch);
    dir[2] = std::sin(pitch);
}

// Moves a place by the keys of Fly mode and Free camera (-1 to 1 each):
// forward is where the camera looks, right is level, up is straight up.
inline void Move(float at[3], float pitch, float heading, float forward, float right, float up, float metres) {
    if (!std::isfinite(pitch) || !std::isfinite(heading)) pitch = heading = 0.0f;
    float dir[3];
    Direction(pitch, heading, dir);
    at[0] += (dir[0] * forward + std::cos(heading) * right) * metres;
    at[1] += (dir[1] * forward + std::sin(heading) * right) * metres;
    at[2] += (dir[2] * forward + up) * metres;
}

}  // namespace vicex::gta6::angle
