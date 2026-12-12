// The unified launcher without its window: one worker thread does the slow
// work (reading GTA Hub, downloads, installs, finding the hosts) one task
// at a time, and a second one watches the game while an edition is being
// launched. The window only reads View() and calls the commands, which
// return at once; Changed() tells it to draw again. Nothing is downloaded
// or installed unless the player asked for it with a command.
#pragma once

#include <atomic>
#include <condition_variable>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <optional>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "launcher/Flow.h"
#include "launcher/HostReleases.h"
#include "launcher/Hosts.h"
#include "launcher/SelfUpdate.h"
#include "launcher/Updater.h"

namespace vicex::launcher {

// An edition card's badge.
enum class CardState {
    Loading,          // the first look at the PC isn't done yet
    Installed,        // installed; no release list read yet
    UpToDate,
    UpdateAvailable,
    NotInstalled,     // GTA Hub has a release to install
    NotPublished,     // nothing installed and nothing installable on GTA Hub
    Downloading,
    Verifying,
    Installing,
    Error,            // the last install, check or restore failed (the install is as it was)
};

// Where a launch stands.
enum class RunState { Idle, Waiting, GameStarting, Loaded, Problem };

struct EditionView {
    ProductId id = ProductId::Darner;
    const Product* product = nullptr;
    InstallInfo install;
    std::optional<Offer> offer;  // the newest release it can install
    CardState state = CardState::Loading;
    std::string error;           // with Error
    std::uint64_t done = 0, total = 0;  // bytes, while Downloading
    bool queued = false;         // waiting behind another task
    HostInstall host;
    // The host's own newest release (larp's GitHub list), when it was read;
    // hostNewer: it's newer than the host on this PC (whose version is known).
    std::optional<HostRelease> hostLatest;
    bool hostNewer = false;
    bool hostListFailed = false;  // the last try to read the host's list failed
    RunState run = RunState::Idle;
    std::string runTitle, runDetail;
};

enum class LauncherUpdateState { None, Available, Downloading, Restarting, Failed };

struct Notice {
    enum class Kind { Info, Success, Warning, Error };
    std::uint64_t id = 0;
    std::int64_t at = 0;
    Kind kind = Kind::Info;
    std::string title;
    std::string text;
};

struct LauncherView {
    std::uint64_t revision = 0;
    bool ready = false;  // installs and hosts looked at
    std::vector<EditionView> editions;  // in Editions() order

    bool checking = false;
    bool checkedOnce = false;  // a check finished in this run
    std::int64_t lastCheck = 0;
    bool offline = false;
    bool fromCache = false;
    std::string checkError;

    std::optional<Offer> launcherOffer;  // only when newer than this launcher
    LauncherUpdateState launcherState = LauncherUpdateState::None;
    std::uint64_t launcherDone = 0, launcherTotal = 0;
    std::string launcherError;

    std::vector<Activity> activity;
    LauncherSettings settings;
    std::vector<Notice> notices;  // the bell's list, newest first
    int unread = 0;
    bool welcomed = true;  // false until the first-run welcome is closed
};

struct AppEnvironment {
    std::filesystem::path exe;        // this launcher
    std::filesystem::path stateFile;  // %LOCALAPPDATA%\ViceX\launcher.json
    UpdaterPaths paths;
    std::vector<std::filesystem::path> searchRoots;  // where darner and larp are looked for
    std::string launcherVersion;
    // Starts a host's start script in its folder. False when Windows refused.
    // `script` may be the host's exe itself (darner's releases); `vars` go into
    // the environment of what it starts, and of nothing else.
    std::function<bool(const std::filesystem::path& script, const std::filesystem::path& folder,
                       const std::vector<std::pair<std::string, std::string>>& vars)>
        startScript;
    // Puts a checked new launcher in place and starts it (SelfUpdate).
    std::function<SelfUpdateResult(const std::filesystem::path& newExe, const std::string& sha256)> applySelfUpdate;
    std::function<std::int64_t()> now;  // seconds since 1970
    std::function<double()> nowMs;      // a millisecond clock for the game watch
    std::function<void()> changed;      // the view changed; called from any thread
    std::function<void()> quit;         // the new launcher took over
    int gameTickMs = 400;
};

class LauncherApp {
public:
    LauncherApp(Http& http, System& system, AppEnvironment env);
    ~LauncherApp();
    LauncherApp(const LauncherApp&) = delete;
    LauncherApp& operator=(const LauncherApp&) = delete;

    // Reads the state, adopts older folders, looks at the installs and
    // hosts, then checks GTA Hub if the settings say so.
    void Start();
    // Stops both threads, waiting at most `waitMs`. False when the worker
    // was still busy (a network call): the process should then just exit.
    bool Stop(int waitMs);

    LauncherView View() const;
    // Notices not shown as a toast yet, oldest first.
    std::vector<Notice> TakeToasts();

    // False (and nothing queued) when a check is already running or queued.
    bool CheckForUpdates();
    void Install(ProductId id);         // download, check and install the offered release
    void Cancel(ProductId id);          // the running download (Launcher: the launcher's)
    void RestorePrevious(ProductId id);
    void Launch(ProductId id);          // start the host (if set) and load ViceX when the game runs
    void StopLaunch(ProductId id);
    void SetHostFolder(ProductId id, const std::filesystem::path& folder);
    void UpdateLauncher();              // download, check and switch to the offered launcher
    void ChangeSettings(const LauncherSettings& settings);
    void MarkNoticesRead();
    void CloseWelcome();                // the first-run welcome was read
    void Log(Notice::Kind kind, const std::string& title, const std::string& text);  // a notice from the window

private:
    void Post(std::function<void()> task);
    void WorkerLoop();
    void RecoverFromTaskError(const std::string& what);  // after a task threw
    void GameLoop();

    // Worker-thread side.
    void Startup();
    void DoCheck(bool force, bool manual);
    void DoInstall(ProductId id);
    void DoRestore(ProductId id);
    void DoLaunch(ProductId id);
    void DoUpdateLauncher();
    void RefreshInstalls();
    void FindHosts();
    void CheckHosts(bool manual);       // the hosts' own release lists
    void ApplyHostList(ProductId id, const std::string& body);
    void Save();
    void PublishState();  // activity and settings into the view

    template <typename F>
    void Edit(F&& f);
    EditionView* Find(LauncherView& view, ProductId id);
    static void Recompute(EditionView& e, bool checked);
    void Notify(Notice::Kind kind, const std::string& title, const std::string& text);

    Http& http_;
    System& system_;
    AppEnvironment env_;
    LauncherState state_;  // the worker's alone
    std::unique_ptr<Updater> updater_;

    mutable std::mutex viewMutex_;
    LauncherView view_;
    std::vector<Notice> toasts_;
    std::uint64_t nextNotice_ = 1;

    std::mutex taskMutex_;
    std::condition_variable taskWake_;
    std::deque<std::function<void()>> tasks_;
    bool stopping_ = false;
    std::atomic<bool> busy_{false};
    std::atomic<bool> checkPending_{false};
    std::atomic<bool> noMoreSaves_{false};
    std::map<ProductId, std::shared_ptr<std::atomic<bool>>> cancel_;

    struct Watch {
        std::unique_ptr<Flow> flow;
        Stage last = Stage::WaitingForGame;
        bool loaded = false;
    };
    std::mutex gameMutex_;
    std::condition_variable gameWake_;
    std::map<ProductId, Watch> watches_;

    std::thread worker_;
    std::thread game_;
    std::atomic<bool> workerDone_{false};
};

// The GTA VI profile Flow uses for an edition: the host's own exe and game
// image, ViceX from the edition's folder.
GameProfile EditionProfile(const Product& product);

}  // namespace vicex::launcher
