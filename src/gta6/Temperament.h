#pragma once
// The criminal profile's level: the story character's temperament, one
// decimal number per character, read and written with the game's script
// natives (worldsmith's findings, GTA VI build 1.0.2.1; the bands were
// measured in the game, not taken from its tuning files).
#include <cstdint>

namespace vicex::gta6::temper {

constexpr std::uint64_t kGetValue = 0xDBC5FD94E329B1B7;      // (character) -> decimal
constexpr std::uint64_t kSetValue = 0x4FA3A918D3A62600;      // (character, decimal)
constexpr std::uint64_t kGetLevel = 0x6FD083FFCF8D1155;      // (character) -> 2, 4, 5, 7 (6: no record)
constexpr std::uint64_t kGetCondition = 0x8E7E5529D775CC9F;  // (character) -> 0 none, 1-2 cracked, 3 Irredeemable
constexpr std::uint64_t kSetCondition = 0xB99BA0E3611EFFBB;  // (character, condition)
// The character: the joaat hash of the name, not a Player.
constexpr std::uint32_t kJason = 0x257E5BAC;  // joaat("jason")
constexpr std::uint32_t kLucia = 0x2FE5AF54;  // joaat("lucia")

enum Level : int { kNoRecord = -1, kProfessional, kHardened, kViolent, kPsychopath, kIrredeemable, kLevels };
inline constexpr const char* kNames[kLevels] = {"Professional", "Hardened", "Violent", "Psychopath", "Irredeemable"};

// The level the profile shows: the condition wins over the game's level.
constexpr int Shown(int gameLevel, int condition) {
    if (condition == 3) return kIrredeemable;
    if (condition == 1 || condition == 2) return kPsychopath;
    switch (gameLevel) {
        case 7: return kProfessional;
        case 5: return kHardened;
        case 4: return kViolent;
        case 2: return kPsychopath;
        default: return kNoRecord;
    }
}

// The band a value is in (the value isn't clamped).
constexpr int OfValue(float value) {
    if (value <= -71.0f) return kPsychopath;
    if (value <= -41.0f) return kViolent;
    if (value <= -11.0f) return kHardened;
    return kProfessional;
}

// What to write for a level: the band's center, and the condition. The
// value stays above -90, where the story cracks the character (Irredeemable).
struct Target {
    float value;
    int condition;
};
constexpr Target For(int level) {
    switch (level) {
        case kProfessional: return {4.0f, 0};
        case kHardened: return {-26.0f, 0};
        case kViolent: return {-56.0f, 0};
        case kPsychopath: return {-86.0f, 0};
        default: return {-86.0f, 3};
    }
}

// Whether a value and condition are at a level (read straight back, before
// the game recomputes its own level).
constexpr bool At(int level, float value, int condition) {
    if (level == kIrredeemable) return condition == 3;
    return condition == 0 && OfValue(value) == level;
}

}  // namespace vicex::gta6::temper
