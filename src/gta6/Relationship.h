#pragma once
// Jason and Lucia's relationship: a tier (0-3) and a score (0-100), kept in the
// game's relationship manager, or broken off. Its levels as ViceX offers them
// (menyoo-dx12's findings, GTA VI build 1.0.2.1).
namespace vicex::gta6::relation {

// 0 broken off, then the four tiers from the lowest.
enum Level : int { kBroken = 0, kStrained, kSteady, kClose, kInseparable, kLevels };
inline constexpr const char* kNames[kLevels] = {"Broken off", "Strained", "Steady", "Close", "Inseparable"};

// The game's tuning hashes of the scores where tiers 1, 2 and 3 start.
constexpr unsigned kThreshold1 = 0x8D39A637, kThreshold2 = 0x7B63028A, kThreshold3 = 0xF1ACEF1C;

constexpr int Clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
constexpr int Most(int a, int b) { return a > b ? a : b; }

// The score set with a tier: the middle of its range (the thresholds kept
// sane), and 100 for the highest.
constexpr int Score(int tier, int t1, int t2, int t3) {
    const int c1 = Clamp(t1, 15, 45), c2 = Clamp(t2, 40, 75), c3 = Clamp(t3, 70, 99);
    switch (tier) {
        case 0: return Most(c1 / 2, 5);
        case 1: return Most((c1 + c2) / 2, 25);
        case 2: return Most((c2 + c3) / 2, 55);
        default: return 100;
    }
}

}  // namespace vicex::gta6::relation
