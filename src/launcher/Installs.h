// A ViceX edition's folder on the player's PC: finding it, telling what's
// in it, and replacing it with a new release without ever leaving it half
// written. No Windows code (std::filesystem only), so it's tested on real
// folders in a temporary directory.
//
// The folder holds the payload (vicex.dll and vicex\...) and the player's
// own files (vicex\settings.ini, vicex\vicex.log, recordings...). Since the
// unified launcher, it also holds vicex-install.json: which product and
// version it is and which files came with it. Folders from older launchers
// don't have one; they're recognized from their files and adopted as they
// are.
#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "launcher/Products.h"
#include "launcher/SemVer.h"
#include "launcher/Zip.h"

namespace vicex::launcher {

constexpr const char* kInstallManifest = "vicex-install.json";

struct InstallInfo {
    bool present = false;       // vicex.dll and vicex\vicex_core.dll are there
    std::filesystem::path home;
    std::optional<SemVer> version;
    std::string versionText;    // as found, even when it isn't a clean version
    bool hasManifest = false;   // written by the unified launcher
    std::string productKey;     // from the manifest, or guessed for older folders
    std::string howKnown;       // "manifest", "log", "core", "unknown": where the version came from
    bool hasSettings = false;   // the player's settings.ini is there
    bool hasBackup = false;     // a previous version is kept beside it (<home>.previous)
};

// What's in `home`. Never changes anything.
InstallInfo InspectInstall(const std::filesystem::path& home);

// For a folder from an older launcher: which edition it most likely is,
// and why. The last host ViceX ran in (vicex.log's "loader in larp.exe",
// darner.exe or vodka.exe) decides; otherwise a 1.0.3 beta is larp's (those betas were larp's only),
// and anything else darner's, the first edition.
std::string GuessEdition(const std::filesystem::path& home, std::string& why);

// A release's payload, unpacked in memory and checked.
struct Payload {
    std::vector<ZipEntry> files;
    std::string productKey;  // from vicex/build.json, when the payload carries one
    std::string version;
};

// Checks a payload zip: safe names, vicex.dll and vicex\vicex_core.dll
// present, every file its SHA256SUMS.txt lists there and matching. Empty if
// it's good, otherwise why not.
std::string OpenPayload(const Bytes& zip, Payload& out);

// Older releases ship ViceX-<version>.exe with the payload inside as a
// resource. Takes it out without running the exe. Empty if it worked.
std::string PayloadFromLegacyExe(const Bytes& exe, Bytes& zip);

struct InstallRequest {
    std::string productKey;
    std::string version;
    std::string releaseTag;
};

struct InstallResult {
    bool ok = false;
    std::string error;          // for the player
    bool inUse = false;         // the folder couldn't be swapped: the game has ViceX loaded
    int keptUserFiles = 0;      // the player's files carried into the new version
};

// Installs `payload` into `home`:
//   1. writes it to <home>.new, next to it;
//   2. copies the player's files over from the current folder (everything
//      that didn't come with the current version, and settings.ini and
//      vicex.log always);
//   3. writes vicex-install.json and reads every file back against its sum;
//   4. renames <home> to <home>.previous and <home>.new to <home>.
// If any step fails, <home> is as it was. The previous version stays in
// <home>.previous until the next update, for RestorePrevious.
InstallResult InstallPayload(const std::filesystem::path& home, const Payload& payload, const InstallRequest& request);

// Puts <home>.previous back in place of <home> (whose files go to
// <home>.rolledback). Empty if it worked.
std::string RestorePrevious(const std::filesystem::path& home);

// Removes what an interrupted install left: <home>.new. Never touches
// <home> or <home>.previous.
void CleanUpInterrupted(const std::filesystem::path& home);

// Copies the player's settings (vicex\settings.ini) from another edition's
// folder into a fresh one that has none. True if it copied.
bool CopySettings(const std::filesystem::path& from, const std::filesystem::path& to);

// The last "ViceX <version> started" in <home>\vicex\vicex.log, if any.
std::optional<std::string> VersionFromLog(const std::filesystem::path& home);

}  // namespace vicex::launcher
