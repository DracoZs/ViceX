// Safe start (docs/v2, REQ-REL-006): when a saved option makes the game
// crash as it loads, the next start must not apply it again, or the player
// can never reach the menu to turn it off.
//
// vicex\running is written when ViceX starts and removed once the game has
// been in play for a while, or when ViceX stops normally (the loader's
// ws_stop). Found when ViceX starts, it means the last game ended early,
// which is almost always a crash: this start has every option off. A
// player can also ask for one by creating vicex\safe-mode (used once).
// Only files in ViceX's own folder; nothing else is touched. Header-only so
// core_tests can check it.
#pragma once

#include <filesystem>
#include <fstream>
#include <system_error>

namespace vicex::gta6::safe {

enum class Why {
    None,       // a normal start
    AskedFor,   // vicex\safe-mode was there
    EndedEarly  // vicex\running was left by the last game
};

constexpr const char* kRunningFile = "running";
constexpr const char* kAskFile = "safe-mode";
// In play this long: the saved options didn't crash the game as it loaded.
constexpr double kStableMs = 120000.0;

// At start: whether this start is a safe one, then marks this one as running.
inline Why Begin(const std::filesystem::path& folder) {
    std::error_code error;
    Why why = Why::None;
    if (std::filesystem::exists(folder / kAskFile, error)) {
        why = Why::AskedFor;
        std::filesystem::remove(folder / kAskFile, error);
    } else if (std::filesystem::exists(folder / kRunningFile, error)) {
        why = Why::EndedEarly;
    }
    std::ofstream(folder / kRunningFile, std::ios::trunc) << "ViceX is running in a game, or the last game ended early\n";
    return why;
}

// The game got past the point where a saved option could crash it, or ViceX
// stopped normally.
inline void Stable(const std::filesystem::path& folder) {
    std::error_code error;
    std::filesystem::remove(folder / kRunningFile, error);
}

}  // namespace vicex::gta6::safe
