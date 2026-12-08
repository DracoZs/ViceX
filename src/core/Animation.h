// Values that glide to a new target over time. The menu updates them once
// per frame and draws whatever they hold.
#pragma once

#include "core/Brand.h"

namespace vicex {

class AnimatedFloat {
public:
    explicit AnimatedFloat(float value = 0.0f) : from_(value), to_(value), value_(value) {}

    void SetTarget(float target, double nowMs, int durationMs) {
        if (target == to_) return;
        from_ = value_;
        to_ = target;
        startMs_ = nowMs;
        durationMs_ = durationMs;
    }

    // Jumps straight to a value with no animation.
    void Snap(float value) {
        from_ = to_ = value_ = value;
        durationMs_ = 0;
    }

    void Update(double nowMs) {
        if (durationMs_ <= 0) {
            value_ = to_;
            return;
        }
        const float t = static_cast<float>((nowMs - startMs_) / durationMs_);
        value_ = brand::Lerp(from_, to_, brand::EaseOut(t));
    }

    float Value() const { return value_; }
    float Target() const { return to_; }

private:
    float from_;
    float to_;
    float value_;
    double startMs_ = 0.0;
    int durationMs_ = 0;
};

class AnimatedColor {
public:
    explicit AnimatedColor(brand::Rgba value = {}) : from_(value), to_(value), value_(value) {}

    void SetTarget(brand::Rgba target, double nowMs, int durationMs) {
        if (target == to_) return;
        from_ = value_;
        to_ = target;
        startMs_ = nowMs;
        durationMs_ = durationMs;
    }

    void Update(double nowMs) {
        if (durationMs_ <= 0) {
            value_ = to_;
            return;
        }
        const float t = static_cast<float>((nowMs - startMs_) / durationMs_);
        value_ = brand::Lerp(from_, to_, brand::EaseOut(t));
    }

    brand::Rgba Value() const { return value_; }

private:
    brand::Rgba from_;
    brand::Rgba to_;
    brand::Rgba value_;
    double startMs_ = 0.0;
    int durationMs_ = 0;
};

}  // namespace vicex
