// What the launcher does, step by step, without any Windows code: wait for
// the game, check it's safe to load, load the script loader and ViceX, and
// start over when the game closes. When the script loader is missing, it
// offers to set it up from the zip the player downloads from its author's
// page. The Windows side is behind System, so the whole flow is tested with a
// fake one (tests/launcher_tests.cpp).
#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "launcher/Games.h"
#include "launcher/Zip.h"

namespace vicex::launcher {

enum class LoadResult {
    Loaded,
    AccessDenied,  // the game runs with more rights than the launcher
    Failed,        // Windows couldn't load it, or it unloaded itself
};

struct GameProcess {
    unsigned long id = 0;
    std::filesystem::path exe;  // full path of the game's .exe
};

struct FileEntry {
    std::filesystem::path path;
    std::uint64_t size = 0;
    std::int64_t createdMs = 0;  // when the file was created, in milliseconds since 1970 (UTC)
};

// What the flow needs from the operating system.
class System {
public:
    virtual ~System() = default;
    virtual bool FileExists(const std::filesystem::path& file) = 0;
    // The game's process. When `modulePrefixes` isn't empty, a process whose
    // name matches but which doesn't map a module starting with one of them
    // is still returned (so the flow can say the game is starting), but only
    // as a fallback: a process that does map one is preferred.
    virtual std::optional<GameProcess> FindProcess(const std::vector<std::string>& exeNames,
                                                    const std::vector<std::string>& modulePrefixes = {}) = 0;
    virtual bool IsRunning(unsigned long processId) = 0;
    virtual bool HasWindow(unsigned long processId) = 0;
    // The anti-cheat component that is running, or an empty string.
    virtual std::string RunningAntiCheat(const GameProfile& game) = 0;
    virtual bool HasModule(unsigned long processId, const std::string& fileName) = 0;
    // Whether the process maps a module whose file name starts with one of
    // `prefixes`.
    virtual bool HasModulePrefix(unsigned long processId, const std::vector<std::string>& prefixes) = 0;
    // Loads a DLL into the process with the standard Windows loader, so it
    // shows up in the process's module list like any other.
    virtual LoadResult LoadModule(unsigned long processId, const std::filesystem::path& file) = 0;

    // For setting up the script loader from its zip.
    virtual std::filesystem::path DownloadsFolder() = 0;
    // The player's own folder (%USERPROFILE%), where a bundled payload is
    // unpacked: the player sees and can reach it without admin rights.
    virtual std::filesystem::path UserFolder() = 0;
    // The trainer files bundled inside the launcher, as a zip. False when
    // this build carries none.
    virtual bool LoadPayload(Bytes& zip) = 0;
    // The files directly in `folder`, not in its subfolders.
    virtual std::vector<FileEntry> ListFiles(const std::filesystem::path& folder) = 0;
    virtual bool LoadBytes(const std::filesystem::path& file, Bytes& bytes) = 0;
    // Writes `file` in one step, so a half-written file is never there.
    virtual bool SaveBytes(const std::filesystem::path& file, const Bytes& bytes) = 0;
    // Gives `to` the "downloaded from the internet" mark `from` has, if any,
    // as Windows does for files unpacked from a downloaded zip.
    virtual void CopyDownloadMark(const std::filesystem::path& from, const std::filesystem::path& to) = 0;
};

enum class Stage {
    MissingFiles,     // ViceX.asi isn't next to ViceX.exe
    PayloadFailed,    // the bundled trainer couldn't be unpacked
    WaitingForGame,   // the player has to open the game
    GameStarting,     // the game's process is up, its window isn't yet
    AntiCheatOn,      // refused: the anti-cheat is running
    NoLoader,         // the script loader isn't next to ViceX.exe or in the game's folder
    LoaderDownload,   // waiting for the loader's zip, to set it up for the player
    LoaderByHand,     // waiting for the player to put the loader next to ViceX.exe
    LoaderInstalled,  // the loader arrived while the game ran: restart the game
    Failed,           // loading didn't work
    Ready,            // ViceX loaded
    AlreadyLoaded,    // ViceX was already in the game (installed in its folder)
};

// How the player chose to get the script loader, when it's missing.
enum class LoaderSetup {
    None,
    ForMe,   // the player downloads its zip; the launcher unpacks and checks it
    ByHand,  // the player puts the file next to ViceX.exe
};

// The three steps the window shows, and how each is going.
enum class StepState { Waiting, Active, Done, Problem };
struct Step {
    StepState state = StepState::Waiting;
    std::string label;  // Files, Game, ViceX
    std::string text;   // short status next to it
};

struct Status {
    Stage stage = Stage::WaitingForGame;
    std::string title;
    std::string detail;
    std::array<Step, 3> steps;
};

class Flow {
public:
    Flow(System& system, GameProfile game, std::filesystem::path folder);

    // Looks at where things stand and takes the next step. Call it about
    // twice a second with the current time in milliseconds.
    Status Update(double nowMs);

    // The player's answer when the loader is missing. For ForMe, `sinceMs`
    // is the time of the choice on FileEntry::createdMs's clock: only zips
    // downloaded after it are used, so an old one lying in Downloads isn't.
    void SetUpLoader(LoaderSetup how, std::int64_t sinceMs = 0);
    // A zip the player picked themselves: tried on the next Update.
    void UseLoaderZip(const std::filesystem::path& zip);
    // Unpacks the bundled trainer again after PayloadFailed.
    void RetryPayload();

    // How long the game's window has to be up before loading. The game
    // starts its own systems right after it opens its window.
    static constexpr double kSettleMs = 3000.0;
    // A download counts if it was created this long before the choice too,
    // for clocks that disagree a little.
    static constexpr std::int64_t kClockSlackMs = 10000;
    // Zips bigger than this aren't Script Hook V and aren't opened.
    static constexpr std::uint64_t kMaxZipSize = 64u * 1024u * 1024u;

private:
    Status Report(Stage stage, const std::string& detail = {}) const;
    bool Finished() const;
    // Where the trainer file lives: the payload folder for bundled games,
    // the launcher's own folder otherwise.
    std::filesystem::path TrainerHome() const;
    // Unpacks the bundled payload into TrainerHome. Empty if it worked.
    std::string InstallPayload();
    // Files the payload mustn't overwrite: the player's own settings and log.
    static bool KeepInstalledFile(const std::string& path);
    bool IsLoaderZip(const std::filesystem::path& file) const;
    void LookForLoaderZip();
    // Unpacks, checks and saves the loader. Empty if it worked, or why not.
    std::string InstallLoader(const std::filesystem::path& zip);

    System& system_;
    GameProfile game_;
    std::filesystem::path folder_;
    std::optional<GameProcess> process_;
    double windowSinceMs_ = -1.0;
    bool gameClosed_ = false;   // the game we were watching closed
    bool loaderMissed_ = false;  // this game ran without the loader
    Stage stage_ = Stage::WaitingForGame;
    std::string problem_;        // why Failed, AntiCheatOn

    LoaderSetup setup_ = LoaderSetup::None;
    std::int64_t setupSinceMs_ = 0;
    std::filesystem::path pickedZip_;
    std::set<std::string> triedZips_;  // path and size of zips already tried
    std::string setupProblem_;         // why the last zip didn't work

    bool payloadDone_ = false;     // the bundled payload was tried once
    bool payloadSkipped_ = false;  // the trainer is already inside the game
    std::string payloadError_;     // why InstallPayload failed
};

}  // namespace vicex::launcher
