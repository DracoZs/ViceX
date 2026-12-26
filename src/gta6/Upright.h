// Puts a vehicle back on its wheels. The game's own command for it
// (SET_VEHICLE_ON_GROUND_PROPERLY) keeps the way the vehicle leans, so one on
// its side only landed on the other side: it's turned level first. Nothing
// here depends on Windows: src/pengvin uses it too.
#pragma once

#include <cmath>
#include <cstdint>
#include <cstring>
#include <initializer_list>

#include "gta6/NativeHashes.h"

namespace vicex::gta6::upright {

constexpr std::uint64_t kUprightValue = 0xAE9F3C41A9C67419;    // GET_ENTITY_UPRIGHT_VALUE(entity) -> 1 upright, -1 on its roof
constexpr std::uint64_t kSetEntityRotation = 0x0121BBE16337CEB2;  // SET_ENTITY_ROTATION(entity, degrees, order, true)
constexpr float kLevel = 0.8f;       // a steep street still counts as upright
constexpr float kHighUp = 6.0f;      // metres over the ground: flying, not lying there

enum class Result {
    Unknown,   // the game has no way to tell or to turn it: only set down, as before
    OnWheels,  // it already was
    Turned,    // turned and set down: look again in a moment
    InTheAir,  // turned level where it is
};

inline std::uint64_t Slot(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}
inline float FromSlot(std::uint64_t slot, int half = 0) {
    const auto bits = static_cast<std::uint32_t>(slot >> (half * 32));
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

// The way the vehicle's nose points, in degrees as the game counts them (0
// north, 90 west). Upside down, the game's own heading may give the mirror of
// it, so it's taken from the nose, unless that points up or down.
inline float NoseHeading(float x, float y, float otherwise) {
    if (!std::isfinite(x) || !std::isfinite(y) || x * x + y * y < 0.04f) return std::isfinite(otherwise) ? otherwise : 0.0f;
    const float degrees = std::atan2(-x, y) * 180.0f / 3.14159265f;
    return degrees < 0.0f ? degrees + 360.0f : degrees;
}

// `call(hash, {arguments}, out)` runs a command, with its result in out[4];
// false when the game doesn't have it. `raise`: metres it's lifted first, so
// that it doesn't turn into the ground.
template <typename Call>
Result PutUpright(std::uint64_t a, std::uint64_t b, float raise, Call&& call) {
    std::uint64_t out[4] = {};
    const auto setDown = [&] { call(native::kSetVehicleOnGroundProperly, {a, b, 0, 0, 0}, out); };
    const bool inAir = call(native::kIsEntityInAir, {a, b}, out) && (out[0] & 0xFF) != 0;
    if (!call(kUprightValue, {a, b}, out) || !std::isfinite(FromSlot(out[0]))) {
        setDown();
        return Result::Unknown;
    }
    if (FromSlot(out[0]) >= kLevel) {
        if (!inAir) setDown();  // not a plane that's flying
        return Result::OnWheels;
    }
    if (!call(native::kGetEntityCoords, {a, b, 0}, out) || !std::isfinite(FromSlot(out[0])) || !std::isfinite(FromSlot(out[0], 1)) ||
        !std::isfinite(FromSlot(out[1]))) {
        setDown();
        return Result::Unknown;
    }
    const std::uint64_t xy = out[0];
    const float z = FromSlot(out[1]);

    float heading = 0.0f;
    if (call(native::kGetEntityHeading, {a, b}, out)) heading = FromSlot(out[0]);
    if (call(native::kGetEntityForwardVector, {a, b}, out)) heading = NoseHeading(FromSlot(out[0]), FromSlot(out[0], 1), heading);

    bool high = false;
    if (inAir) {  // one on its roof counts as in the air too: how far down is the ground?
        alignas(16) std::uint64_t ground[2] = {}, normal[4] = {};
        if (call(native::kGetGroundZAndNormal,
                 {xy, Slot(z + 1.0f), reinterpret_cast<std::uint64_t>(ground), reinterpret_cast<std::uint64_t>(normal)}, out) &&
            (out[0] & 0xFF) != 0) {
            high = z - FromSlot(ground[0]) > kHighUp;
        }
    }
    // Level first (that's the same in any unit), then the way it was facing.
    if (!call(kSetEntityRotation, {a, b, 0, 0, 2, 1}, out)) {
        setDown();
        return Result::Unknown;
    }
    call(native::kSetEntityHeading, {a, b, Slot(heading)}, out);
    if (high) return Result::InTheAir;
    call(native::kSetEntityCoords, {a, b, xy, Slot(z + raise), 0, 0, 0, 0, 0}, out);
    call(native::kSetEntityVelocity, {a, b, 0, 0}, out);  // or it goes on rolling
    setDown();
    return Result::Turned;
}

// After a moment: whether it stayed on its wheels. True when it can't be told.
template <typename Call>
bool IsUpright(std::uint64_t a, std::uint64_t b, Call&& call) {
    std::uint64_t out[4] = {};
    if (!call(kUprightValue, {a, b}, out)) return true;
    const float value = FromSlot(out[0]);
    return !std::isfinite(value) || value >= 0.6f;
}

}  // namespace vicex::gta6::upright
