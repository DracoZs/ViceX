// What the unified launcher remembers between runs, in
// %LOCALAPPDATA%\ViceX\launcher.json: its settings, where each edition and
// host is, the last release lists it read (so it can show something
// offline), and the recent activity. Nothing about the player but folder
// paths, and it never leaves the PC. No Windows code.
#pragma once

#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

#include "launcher/Json.h"

namespace vicex::launcher {

struct LauncherSettings {
    bool checkOnStart = true;     // look for updates when the launcher opens
    bool includeBetas = false;    // offer pre-releases
    bool reduceMotion = false;    // fewer animations (also when Windows asks for it)
    bool startHost = true;        // Launch also starts darner or larp when ViceX knows where it is
    std::string larpScript;       // which of larp's start scripts to use ("" = the first found)
    bool checkHosts = true;       // with each check, also read darner's and larp's own release lists
};

struct Activity {
    std::int64_t at = 0;    // seconds since 1970 (UTC)
    std::string kind;       // "release", "installed", "updated", "migrated", "error", "launcher"
    std::string product;    // product key, or ""
    std::string text;
};

struct CachedList {
    std::int64_t fetchedAt = 0;
    std::string body;  // the release list as GTA Hub sent it
};

struct LauncherState {
    LauncherSettings settings;
    std::map<std::string, std::string> installs;      // product key -> edition folder (UTF-8)
    std::map<std::string, std::string> hostFolders;   // product key -> darner's or larp's folder
    std::map<std::string, std::string> seenVersions;  // product key -> newest release already announced
    std::map<std::string, CachedList> cache;          // "owner/repo" -> last release list
    std::vector<Activity> activity;                   // newest first
    bool migrated = false;                            // older folders were looked for once
    bool welcomed = false;                            // the first-run welcome was closed
    std::int64_t lastCheck = 0;                       // last successful check, seconds since 1970

    void AddActivity(std::int64_t at, const std::string& kind, const std::string& product, const std::string& text);
    Json ToJson() const;
    static LauncherState FromJson(const Json& json);
};

constexpr std::size_t kMaxActivity = 40;

// Reads the state file. A missing or damaged file gives the defaults (the
// damaged one is kept beside it as launcher.json.damaged).
LauncherState LoadState(const std::filesystem::path& file);
// Writes it in one step (a temporary file, then a rename). False on failure.
bool SaveState(const std::filesystem::path& file, const LauncherState& state);

}  // namespace vicex::launcher
