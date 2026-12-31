// Super jump's way up: to the height asked, whatever the game does meanwhile.
// While someone jumps, the game sets their speed again at every update, so a
// speed set at the take-off is gone after one and a push lasts one too.
// Measured in the game on 2026-12-31, with pushes of 10, 20, 40 and 80 (type
// 1): they rise at the push less some 10 m/s for each second in the air. So
// each update looks at how fast they really rose since the last one and gives
// the push that's missing to the speed that reaches the height from here,
// sqrt(2 g left). The way down is the game's own (JumpLanding.h). Nothing here
// depends on Windows: src/pengvin uses it too.
#pragma once

#include <algorithm>
#include <cmath>

namespace vicex::gta6 {

class JumpFlight {
public:
    static constexpr float kGravity = 9.81f;
    static constexpr float kGain = 0.6f;       // of what's missing, made up at each update
    static constexpr float kMost = 60.0f;      // the biggest push, each way (50 m takes some 40)
    static constexpr float kThere = 0.3f;      // metres: near enough
    static constexpr float kHeld = 0.25f;      // seconds without getting anywhere: a ceiling, or a wall ahead
    static constexpr float kExtraTime = 1.5f;  // seconds over the time it should take

    struct Push {
        float x = 0.0f, y = 0.0f, z = 0.0f;
    };

    static float TakeOff(float metres) { return std::sqrt(2.0f * kGravity * std::max(metres, 0.0f)); }

    bool On() const { return on_; }
    float Reached() const { return top_ - from_; }  // metres over the take-off
    float Asked() const { return asked_; }

    // From height z, `metres` up; vx, vy: the speed along the ground to keep
    // (0, 0: that's left to the game).
    void Start(float z, float metres, float vx, float vy) {
        *this = {};
        from_ = top_ = heldZ_ = z;
        asked_ = metres;
        vx_ = vx, vy_ = vy;
        ahead_ = vx * vx + vy * vy > 1.0f;
        push_ = {0.0f, 0.0f, std::min(TakeOff(metres), kMost)};
        on_ = std::isfinite(z) && metres > 0.0f;
    }
    void End() { on_ = false; }

    // Each update: `dt` seconds after the one before, and where they are. The
    // push to give now; none once it's over.
    Push Step(float dt, float x, float y, float z) {
        if (!on_ || !std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) return {};
        dt = std::clamp(dt, 0.0f, 0.1f);
        time_ += dt;
        top_ = std::max(top_, z);
        const float left = from_ + asked_ - z;
        if (z > heldZ_ + 0.1f) heldZ_ = z, heldFor_ = 0.0f;
        else heldFor_ += dt;
        if (left <= kThere || heldFor_ >= kHeld || time_ > TakeOff(asked_) / kGravity + kExtraTime) {
            on_ = false;
            return {};
        }
        // The first one only looks: ViceX has just set them half a metre up.
        if (seen_ && dt > 0.0005f) {
            const float mx = (x - lastX_) / dt, my = (y - lastY_) / dt, mz = (z - lastZ_) / dt;
            push_.z = std::clamp(push_.z + (TakeOff(left) - mz) * kGain, 0.0f, kMost);  // never pushed down
            if (ahead_) {
                // Against a wall it would only be squeezed into it.
                blockedFor_ = mx * vx_ + my * vy_ < (vx_ * vx_ + vy_ * vy_) / 3.0f ? blockedFor_ + dt : 0.0f;
                if (blockedFor_ >= kHeld) ahead_ = false;
                push_.x = ahead_ ? std::clamp(push_.x + (vx_ - mx) * kGain, -kMost, kMost) : 0.0f;
                push_.y = ahead_ ? std::clamp(push_.y + (vy_ - my) * kGain, -kMost, kMost) : 0.0f;
            }
        }
        lastX_ = x, lastY_ = y, lastZ_ = z;
        seen_ = true;
        return push_;
    }

private:
    Push push_;
    float from_ = 0.0f, asked_ = 0.0f, top_ = 0.0f, vx_ = 0.0f, vy_ = 0.0f;
    float time_ = 0.0f, heldZ_ = 0.0f, heldFor_ = 0.0f, blockedFor_ = 0.0f;
    float lastX_ = 0.0f, lastY_ = 0.0f, lastZ_ = 0.0f;
    bool on_ = false, ahead_ = false, seen_ = false;
};

}  // namespace vicex::gta6
