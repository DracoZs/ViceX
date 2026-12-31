// Super jump's landing on your feet. The game ends any high fall by letting the
// body go limp, and getting up takes seconds, hurt or not. So from the take-off
// until a second after the landing the player can't go limp; and since the
// game's falling animation then has no end of its own (it would go on, arms
// flailing, on the ground), it's dropped at the touchdown. Both facts are from
// Kerosene's research in the game; the method only. Nothing here depends on
// Windows, as in Upright.h.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <initializer_list>

#include "gta6/NativeHashes.h"

namespace vicex::gta6 {

class JumpLanding {
public:
    static constexpr float kHighFall = 3.5f;  // metres: from here the game's high fall takes over
    static constexpr std::uint64_t kLeaving = 150, kStill = 250, kSettled = 1000, kLongest = 30000;  // milliseconds

    bool On() const { return on_; }
    bool Is(std::uint64_t a, std::uint64_t b) const { return a == a_ && b == b_; }  // whose landing it is
    float Fell() const { return fell_; }  // metres, of the last one it stood up

    // `call(hash, {arguments}, out)` runs a command, with its result in out[4];
    // false when the game doesn't have it. `now` in milliseconds.
    template <typename Call>
    void Start(std::uint64_t a, std::uint64_t b, float z, std::uint64_t now, Call&& call) {
        if (on_ && (a != a_ || b != b_)) End(call);
        a_ = a, b_ = b, on_ = true;
        startedAt_ = stillAt_ = now;
        landedAt_ = 0;
        top_ = stillZ_ = z;
        Limp(false, call);
    }

    // Each update while it's on, with the player's height. True when it put
    // the player on their feet.
    template <typename Call>
    bool Step(float z, std::uint64_t now, Call&& call) {
        if (!on_ || !std::isfinite(z)) return false;
        const auto yes = [&](std::uint64_t hash) {
            std::uint64_t out[4] = {};
            return call(hash, {a_, b_}, out) && (out[0] & 0xFF) != 0;
        };
        if (now - startedAt_ >= kLongest || yes(native::kIsPedSwimming)) {
            End(call);
            return false;
        }
        Limp(false, call);
        if (yes(native::kIsPedClimbing)) {  // caught a ledge: any fall starts again from here
            top_ = z;
            return false;
        }
        const bool air = yes(native::kIsEntityInAir);
        if (landedAt_ != 0) {
            if (air && std::fabs(z - landedZ_) > 1.0f) {  // off the edge of what it landed on, or it hadn't landed
                landedAt_ = 0;
                top_ = std::max(landedZ_, z);
            } else if (now - landedAt_ >= kSettled) {
                End(call);
            }
            return false;
        }
        top_ = std::max(top_, z);
        if (std::fabs(z - stillZ_) > 0.25f) stillZ_ = z, stillAt_ = now;
        if (now - startedAt_ < kLeaving) return false;
        // On a ledge or a prop the game may go on saying it's in the air.
        const bool high = top_ - z >= kHighFall;
        if (air && !(high && now - stillAt_ >= kStill)) return false;
        landedAt_ = now;
        landedZ_ = z;
        if (!high) return false;
        fell_ = top_ - z;
        std::uint64_t out[4] = {};
        call(native::kClearPedTasksImmediately, {a_, b_, 0, 0}, out);
        call(native::kSetEntityVelocity, {a_, b_, 0, 0}, out);
        return true;
    }

    // Lets the player go limp again. Never ragdoll, when it's on, says no
    // again by itself at the next update.
    template <typename Call>
    void End(Call&& call) {
        if (!on_) return;
        on_ = false;
        Limp(true, call);
    }

private:
    template <typename Call>
    void Limp(bool may, Call&& call) {
        std::uint64_t out[4] = {};
        call(nat::kSetPedCanRagdoll, {a_, b_, may ? 1ull : 0ull}, out);
        call(may ? nat::kClearRagdollBlockingFlags : nat::kSetRagdollBlockingFlags, {a_, b_, nat::kRagdollBlockAll}, out);
    }

    std::uint64_t a_ = 0, b_ = 0;
    std::uint64_t startedAt_ = 0, landedAt_ = 0, stillAt_ = 0;
    float top_ = 0.0f, stillZ_ = 0.0f, landedZ_ = 0.0f, fell_ = 0.0f;
    bool on_ = false;
};

}  // namespace vicex::gta6
