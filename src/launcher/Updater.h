// The unified launcher's update work, step by step and without any window:
// read GTA Hub's release lists (once per repository, cached), compare them
// with what's installed, and install an edition or fetch a new launcher:
// download, check against the release's SHA256SUMS.txt, check the package
// itself, then install through Installs (staged, with the previous version
// kept). Retries a broken download, resuming it. Used from one worker
// thread; tested with a fake Http (tests/update_tests.cpp).
#pragma once

#include <cstdint>
#include <filesystem>
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "launcher/Installs.h"
#include "launcher/LauncherState.h"
#include "launcher/Net.h"
#include "launcher/Products.h"
#include "launcher/Releases.h"

namespace vicex::launcher {

struct UpdaterPaths {
    std::filesystem::path userFolder;  // %USERPROFILE%: editions go in vicex-<key> there
    std::filesystem::path downloads;   // %LOCALAPPDATA%\ViceX\downloads: temporary
};

struct CheckOutcome {
    bool ok = false;         // every repository answered (or a fresh cache was used)
    bool offline = false;    // no connection at all
    bool fromCache = false;  // some lists came from the last check
    std::string error;       // for the player, when !ok
    std::map<ProductId, std::optional<Offer>> offers;
    std::vector<std::string> newReleases;  // "ViceX for larp 1.2.0", announced once
};

enum class InstallStep { Downloading, Verifying, Installing };
// Progress for the window: the step, and bytes for the download.
using StepProgress = std::function<bool(InstallStep step, std::uint64_t done, std::uint64_t total)>;

struct EditionResult {
    bool ok = false;
    bool cancelled = false;
    bool inUse = false;   // close the game first
    bool offline = false;
    std::string error;
    int keptUserFiles = 0;
};

struct LauncherDownload {
    bool ok = false;
    bool cancelled = false;
    std::string error;
    std::filesystem::path file;  // the new launcher, checked
    std::string sha256;          // its checksum, for SelfUpdate's read-back
};

class Updater {
public:
    Updater(Http& http, UpdaterPaths paths, LauncherState& state);

    // Where an edition lives: the folder the state remembers, or
    // %USERPROFILE%\vicex-<key> for a new one.
    std::filesystem::path HomeFor(ProductId id) const;
    InstallInfo Inspect(ProductId id) const;

    // First run only: finds the folder older launchers unpacked to
    // (%USERPROFILE%\vicex) and adopts it, as it is, for the edition it
    // belongs to. Never moves or changes a file. Returns what it did, for
    // the activity list ("" when there was nothing to adopt).
    std::string MigrateOlderInstalls(std::int64_t now);

    // Reads the release lists. Without `force`, a list fetched in the last
    // kCacheSeconds is reused; when GTA Hub can't be reached, the last list
    // is used and the outcome says so.
    CheckOutcome Check(bool force, std::int64_t now);
    static constexpr std::int64_t kCacheSeconds = 10 * 60;

    // Downloads, checks and installs `offer` for an edition. When a fresh
    // edition is installed and another edition has settings, they're copied
    // over once.
    EditionResult InstallEdition(ProductId id, const Offer& offer, const StepProgress& progress, std::int64_t now);
    // Downloads and checks a new launcher; SelfUpdate applies it.
    LauncherDownload DownloadLauncher(const Offer& offer, const StepProgress& progress);

    // How long to wait between download attempts (tests make it instant).
    std::function<void(int ms)> sleep;
    static constexpr int kAttempts = 3;

private:
    // Downloads `asset` into the downloads folder and checks it against the
    // sums file. Empty if it worked.
    std::string Fetch(const Offer& offer, std::uint64_t limit, const StepProgress& progress,
                      std::filesystem::path& file, bool& cancelled, bool& offline);
    Http& http_;
    UpdaterPaths paths_;
    LauncherState& state_;
};

}  // namespace vicex::launcher
