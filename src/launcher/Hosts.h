// darner, larp and VODKA on the player's PC: where they are, which version,
// and what their own instructions start the game with (a script, the host's
// exe or its launcher). ViceX never
// downloads or changes them; it only finds them so Launch can start the
// game the way the player would. No Windows code (std::filesystem only).
#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include "launcher/Products.h"

namespace vicex::launcher {

struct HostInstall {
    bool found = false;
    std::filesystem::path folder;
    std::filesystem::path startScript;  // what starts the game (a script or the host's exe); empty: by hand
    std::string version;                // "LarpCity v1.2.5-rc.1"; empty when unknown
    std::string build;                  // larp's build for a kind of card: "amd", "arc"; "" for NVIDIA's
    std::string how;                    // "remembered", "running", "found in Documents"...
};

// Whether `folder` is the host's folder: it has one of its start scripts
// (and, for larp, bin\larp.exe), or the host's exe right beside the game's
// own (darner's releases: darner.exe next to game_scarlett_master.exe), or
// the host's exe beside its own launcher (VODKA: vodka.exe and
// vodka-launcher.exe).
bool IsHostFolder(const HostInfo& host, const std::filesystem::path& folder);

// The host's folder from the path of its running exe (larp's is in bin\,
// darner's may be in target\release\): walks up a few levels.
std::filesystem::path HostFolderFromExe(const HostInfo& host, const std::filesystem::path& exe);

// Describes the host in `folder`: start script (the preferred one first)
// and version.
HostInstall DescribeHost(const HostInfo& host, const std::filesystem::path& folder, const std::string& preferredScript = "");

// Looks for the host under `roots`, a few folders deep, visiting at most
// `budget` folders in all. The first match wins.
HostInstall SearchHost(const HostInfo& host, const std::vector<std::filesystem::path>& roots, int depth = 3,
                       int budget = 6000);

// The host's data folders that may hold the game's data\7952987A (saves,
// settings.ini, crashes.log), most likely first, whether they exist or not:
// for VODKA, the folders its launcher-config.json names (paths.dataDir, then
// paths.gameDir\data); then <folder>\data; then %LOCALAPPDATA%\<local>\data
// and %APPDATA%\<roaming>\data. Either AppData path may be empty.
std::vector<std::filesystem::path> HostDataDirs(const HostInfo& host, const std::filesystem::path& folder,
                                                const std::filesystem::path& localAppData,
                                                const std::filesystem::path& roamingAppData = {});

// Where the host keeps the game's crash reports: darner, larp and VODKA all
// write data\7952987A\crashes.log (the fault, registers and stack of each
// crash) in one of HostDataDirs. The ones that exist, newest first.
std::vector<std::filesystem::path> HostCrashLogs(const HostInfo& host, const std::filesystem::path& folder,
                                                 const std::filesystem::path& localAppData,
                                                 const std::filesystem::path& roamingAppData = {});

// The newest report in a crashes.log's text: its first line ("unix time ...,
// process ..."), the fault, registers and stack, without the game's own
// crash-upload lines; at most `maxLines` lines. Empty when there is none.
std::string LastCrashReport(const std::string& text, std::size_t maxLines = 30);

}  // namespace vicex::launcher
