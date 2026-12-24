// What a piece of work costs in frames per second. Pure, for tests/core_tests.cpp.
#pragma once

namespace vicex::gta6 {

// The frames per second the game would gain without work that takes `micros`
// microseconds of its thread, `perSecond` times a second, at `fps` now. The
// most it can be: when the graphics card is what holds the game back, the
// gain is less.
inline float FpsLost(float fps, float micros, float perSecond) {
    if (fps <= 0.0f || micros <= 0.0f || perSecond <= 0.0f) return 0.0f;
    float share = micros * perSecond / 1000000.0f;  // of each second
    if (share > 0.9f) share = 0.9f;
    return fps * share / (1.0f - share);
}

}  // namespace vicex::gta6
