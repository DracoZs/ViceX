#pragma once

#include <cstdint>

namespace vicex::gta6 {

// Tells when the player fires, from the time the weapon in hand keeps of its
// last shot (CWeapon+0x310, the game's milliseconds; 0 before the first).
// Measured in the game: at each shot it becomes the time of that moment
// (+0x30C) and stays there, so it is never later than now.
//
// IS_PED_SHOOTING can stay on for longer than one shot takes, so once this
// weapon's time has moved, only the time counts: one shot, one effect.
class ShotClock {
public:
    // Once an update. The same weapon as last time, with a later last shot: it fired.
    bool Fired(std::uintptr_t weapon, std::uint32_t lastShot) {
        const bool same = weapon == weapon_, fired = same && lastShot > last_;
        moved_ = (same && moved_) || fired;
        weapon_ = weapon;
        last_ = lastShot;
        return fired;
    }
    // Nothing in hand, or it couldn't be read.
    void Forget() {
        weapon_ = 0;
        moved_ = false;
    }
    // Whether this weapon's time tells its shots, so that IS_PED_SHOOTING isn't needed.
    bool Tells() const { return moved_; }

private:
    std::uintptr_t weapon_ = 0;
    std::uint32_t last_ = 0;
    bool moved_ = false;
};

}  // namespace vicex::gta6
