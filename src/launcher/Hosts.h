// darner and larp on the player's PC: where they are, which version, and
// the script their own instructions start the game with. ViceX never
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
    std::filesystem::path startScript;  // empty: start the game by hand
    std::string version;                // "LarpCity v1.2.5-rc.1"; empty when unknown
    std::string how;                    // "remembered", "running", "found in Documents"...
};

// Whether `folder` is the host's folder: it has one of its start scripts
// (and, for larp, bin\larp.exe).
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

}  // namespace vicex::launcher
