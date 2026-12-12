#include "launcher/LauncherApp.h"

#include <algorithm>
#include <chrono>
#include <exception>

#include "launcher/Games.h"

namespace vicex::launcher {

namespace fs = std::filesystem;

namespace {

constexpr std::size_t kMaxNotices = 30;

bool Busy(CardState s) { return s == CardState::Downloading || s == CardState::Verifying || s == CardState::Installing; }

std::string Plural(int n, const char* one, const char* many) { return std::to_string(n) + " " + (n == 1 ? one : many); }

// Whether the host's newest release is newer than the one on this PC. An
// unknown installed version never reads as out of date.
bool HostIsBehind(const EditionView& e) {
    if (!e.hostLatest || !e.host.found) return false;
    const auto mine = HostVersionFromText(e.host.version);
    return mine && *mine < e.hostLatest->version;
}

std::string HostCacheKey(const Product& p) { return "host:" + p.key; }

}  // namespace

GameProfile EditionProfile(const Product& product) {
    GameProfile game = GtaVI();
    game.exeNames = product.host.exeNames;
    game.modulePrefixes = product.host.modulePrefixes;
    game.loaderName = product.host.name;
    game.bundledPayload = false;  // ViceX comes from the edition's folder, installed by the launcher
    game.payloadDir.clear();
    game.startHint = "Start GTA VI with " + product.host.name + ", the way you always do.";
    return game;
}

LauncherApp::LauncherApp(Http& http, System& system, AppEnvironment env)
    : http_(http), system_(system), env_(std::move(env)) {
    for (const Product& p : Products()) cancel_[p.id] = std::make_shared<std::atomic<bool>>(false);
    for (const Product* p : Editions()) {
        EditionView e;
        e.id = p->id;
        e.product = p;
        view_.editions.push_back(e);
    }
}

LauncherApp::~LauncherApp() {
    if (worker_.joinable() || game_.joinable()) Stop(60000);
}

void LauncherApp::Start() {
    worker_ = std::thread([this] { WorkerLoop(); });
    game_ = std::thread([this] { GameLoop(); });
    Post([this] { Startup(); });
}

bool LauncherApp::Stop(int waitMs) {
    {
        std::lock_guard<std::mutex> lock(taskMutex_);
        stopping_ = true;
        tasks_.clear();
    }
    for (auto& [id, flag] : cancel_) flag->store(true);
    taskWake_.notify_all();
    {
        std::lock_guard<std::mutex> lock(gameMutex_);
        gameWake_.notify_all();
    }
    if (game_.joinable()) game_.join();
    const auto until = std::chrono::steady_clock::now() + std::chrono::milliseconds(waitMs);
    while (!workerDone_.load() && std::chrono::steady_clock::now() < until) {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }
    if (!worker_.joinable()) return true;
    if (workerDone_.load()) {
        worker_.join();
        return true;
    }
    worker_.detach();  // still in a network call; the process is about to end
    return false;
}

LauncherView LauncherApp::View() const {
    std::lock_guard<std::mutex> lock(viewMutex_);
    return view_;
}

std::vector<Notice> LauncherApp::TakeToasts() {
    std::lock_guard<std::mutex> lock(viewMutex_);
    std::vector<Notice> out;
    out.swap(toasts_);
    return out;
}

void LauncherApp::Post(std::function<void()> task) {
    {
        std::lock_guard<std::mutex> lock(taskMutex_);
        if (stopping_) return;
        tasks_.push_back(std::move(task));
    }
    taskWake_.notify_one();
}

void LauncherApp::WorkerLoop() {
    for (;;) {
        std::function<void()> task;
        {
            std::unique_lock<std::mutex> lock(taskMutex_);
            taskWake_.wait(lock, [this] { return stopping_ || !tasks_.empty(); });
            if (stopping_) break;
            task = std::move(tasks_.front());
            tasks_.pop_front();
        }
        busy_ = true;
        // A task that throws (a file name Windows can't convert, out of
        // memory) would end the launcher with it: it says what went wrong,
        // and the cards it was working on are free again.
        try {
            task();
        } catch (const std::exception& error) {
            RecoverFromTaskError(error.what());
        } catch (...) {
            RecoverFromTaskError("an unknown error");
        }
        busy_ = false;
    }
    workerDone_ = true;
}

void LauncherApp::RecoverFromTaskError(const std::string& what) {
    const std::string message = "Something went wrong (" + what + "). Try again; if it keeps happening, Support has Copy diagnostics.";
    Edit([&](LauncherView& v) {
        v.checking = false;
        for (EditionView& e : v.editions) {
            if (!Busy(e.state)) continue;
            e.state = CardState::Error;
            e.error = message;
        }
        if (v.launcherState == LauncherUpdateState::Downloading) v.launcherState = LauncherUpdateState::Failed;
    });
    Notify(Notice::Kind::Error, "Something went wrong", message);
}

template <typename F>
void LauncherApp::Edit(F&& f) {
    {
        std::lock_guard<std::mutex> lock(viewMutex_);
        f(view_);
        ++view_.revision;
    }
    if (env_.changed) env_.changed();
}

EditionView* LauncherApp::Find(LauncherView& view, ProductId id) {
    for (EditionView& e : view.editions) {
        if (e.id == id) return &e;
    }
    return nullptr;
}

void LauncherApp::Recompute(EditionView& e, bool checked) {
    if (Busy(e.state)) return;
    if (!e.error.empty()) {
        e.state = CardState::Error;
    } else if (!e.install.present) {
        e.state = e.offer || !checked ? CardState::NotInstalled : CardState::NotPublished;
    } else if (e.offer && (!e.install.version || *e.install.version < e.offer->version)) {
        e.state = CardState::UpdateAvailable;
    } else {
        e.state = checked ? CardState::UpToDate : CardState::Installed;
    }
}

void LauncherApp::Notify(Notice::Kind kind, const std::string& title, const std::string& text) {
    {
        std::lock_guard<std::mutex> lock(viewMutex_);
        Notice n;
        n.id = nextNotice_++;
        n.at = env_.now ? env_.now() : 0;
        n.kind = kind;
        n.title = title;
        n.text = text;
        view_.notices.insert(view_.notices.begin(), n);
        if (view_.notices.size() > kMaxNotices) view_.notices.resize(kMaxNotices);
        ++view_.unread;
        ++view_.revision;
        toasts_.push_back(n);
    }
    if (env_.changed) env_.changed();
}

void LauncherApp::Log(Notice::Kind kind, const std::string& title, const std::string& text) { Notify(kind, title, text); }

void LauncherApp::MarkNoticesRead() {
    Edit([](LauncherView& v) { v.unread = 0; });
}

void LauncherApp::Save() {
    if (!noMoreSaves_) SaveState(env_.stateFile, state_);
}

void LauncherApp::PublishState() {
    Edit([this](LauncherView& v) {
        v.activity = state_.activity;
        v.settings = state_.settings;
        v.lastCheck = state_.lastCheck;
        v.welcomed = state_.welcomed;
    });
}

// ---------- Worker thread ----------

void LauncherApp::Startup() {
    state_ = LoadState(env_.stateFile);
    updater_ = std::make_unique<Updater>(http_, env_.paths, state_);
    for (const Product* p : Editions()) CleanUpInterrupted(updater_->HomeFor(p->id));

    const std::string adopted = updater_->MigrateOlderInstalls(env_.now());
    if (!adopted.empty()) Notify(Notice::Kind::Info, "Your ViceX folder was found", adopted);

    RefreshInstalls();
    FindHosts();
    // What the hosts' lists said last time, until the next check reads them.
    for (const Product* p : Editions()) {
        const auto cached = state_.cache.find(HostCacheKey(*p));
        if (cached != state_.cache.end()) ApplyHostList(p->id, cached->second.body);
    }
    Save();
    PublishState();
    Edit([](LauncherView& v) {
        v.ready = true;
        for (EditionView& e : v.editions) Recompute(e, false);
    });
    if (state_.settings.checkOnStart) {
        checkPending_ = true;
        DoCheck(false, false);
    }
}

void LauncherApp::RefreshInstalls() {
    for (const Product* p : Editions()) {
        const InstallInfo info = updater_->Inspect(p->id);
        Edit([&](LauncherView& v) {
            if (EditionView* e = Find(v, p->id)) e->install = info;
        });
    }
}

void LauncherApp::FindHosts() {
    for (const Product* p : Editions()) {
        const std::string preferred = p->id == ProductId::Larp ? state_.settings.larpScript : "";
        HostInstall host;
        const auto remembered = state_.hostFolders.find(p->key);
        if (remembered != state_.hostFolders.end()) {
            const fs::path folder = fs::u8path(remembered->second);
            if (IsHostFolder(p->host, folder)) {
                host = DescribeHost(p->host, folder, preferred);
                host.how = "remembered";
            }
        }
        if (!host.found) {
            if (const auto running = system_.FindProcess(p->host.exeNames)) {
                const fs::path folder = HostFolderFromExe(p->host, running->exe);
                if (!folder.empty()) {
                    host = DescribeHost(p->host, folder, preferred);
                    host.how = "running";
                }
            }
        }
        if (!host.found) {
            host = SearchHost(p->host, env_.searchRoots);
            if (host.found) {
                host = DescribeHost(p->host, host.folder, preferred);
                host.how = "found";
            }
        }
        if (host.found) state_.hostFolders[p->key] = host.folder.u8string();
        Edit([&](LauncherView& v) {
            if (EditionView* e = Find(v, p->id)) {
                e->host = host;
                e->hostNewer = HostIsBehind(*e);
            }
        });
    }
}

void LauncherApp::ApplyHostList(ProductId id, const std::string& body) {
    const Product& p = ProductById(id);
    Edit([&](LauncherView& v) {
        EditionView* e = Find(v, id);
        if (e == nullptr) return;
        const auto installed = HostVersionFromText(e->host.version);
        e->hostLatest = NewestHostRelease(p.host, body, state_.settings.includeBetas, installed, e->host.build);
        e->hostNewer = HostIsBehind(*e);
    });
}

void LauncherApp::CheckHosts(bool manual) {
    for (const Product* p : Editions()) {
        const std::string url = HostReleasesUrl(p->host);
        if (url.empty()) continue;
        const HttpResponse r = http_.Get(url, kMaxHostListDownload);
        const bool ok = r.status == 200 && ParseJson(r.body).has_value();
        if (ok) {
            state_.cache[HostCacheKey(*p)] = {env_.now(), r.body};
            ApplyHostList(p->id, r.body);
        }
        std::optional<HostRelease> latest;
        bool newer = false;
        std::string have;
        Edit([&](LauncherView& v) {
            if (EditionView* e = Find(v, p->id)) {
                e->hostListFailed = !ok;
                latest = e->hostLatest;
                newer = e->hostNewer;
                have = e->host.version;
            }
        });
        // Each newer host is announced once; it's never downloaded.
        if (ok && newer && latest) {
            std::string& seen = state_.seenVersions[HostCacheKey(*p)];
            if (seen != latest->tag || manual) {
                if (seen != latest->tag) {
                    state_.AddActivity(env_.now(), "host", p->key, p->host.name + " " + latest->tag + " is out");
                }
                seen = latest->tag;
                Notify(Notice::Kind::Info, p->host.name + " " + latest->tag + " is out",
                       "You have " + (have.empty() ? std::string("an older version") : have) +
                           ". Get it from " + p->host.name + "'s own release page; ViceX doesn't download " + p->host.name +
                           ".");
            }
        }
    }
}

void LauncherApp::CloseWelcome() {
    Post([this] {
        state_.welcomed = true;
        Save();
        PublishState();
    });
}

bool LauncherApp::CheckForUpdates() {
    bool expected = false;
    if (!checkPending_.compare_exchange_strong(expected, true)) return false;
    Edit([](LauncherView& v) { v.checking = true; });
    Post([this] { DoCheck(true, true); });
    return true;
}

void LauncherApp::DoCheck(bool force, bool manual) {
    Edit([](LauncherView& v) { v.checking = true; });
    const CheckOutcome outcome = updater_->Check(force, env_.now());
    const auto mine = SemVer::Parse(env_.launcherVersion);
    int updates = 0;
    std::vector<std::string> available;
    Edit([&](LauncherView& v) {
        v.checking = false;
        v.offline = outcome.offline;
        v.fromCache = outcome.fromCache;
        v.checkError = outcome.error;
        const bool usable = outcome.ok || outcome.fromCache;
        if (usable) v.checkedOnce = true;
        for (EditionView& e : v.editions) {
            const auto found = outcome.offers.find(e.id);
            if (usable) e.offer = found == outcome.offers.end() ? std::nullopt : found->second;
            if (manual && !Busy(e.state)) e.error.clear();
            Recompute(e, v.checkedOnce);
            if (e.state == CardState::UpdateAvailable) {
                ++updates;
                available.push_back(e.product->name + " " + e.offer->version.ToString());
            }
        }
        const auto launcher = outcome.offers.find(ProductId::Launcher);
        if (usable && launcher != outcome.offers.end()) {
            const auto& offer = launcher->second;
            if (offer && mine && *mine < offer->version) {
                v.launcherOffer = offer;
                ++updates;
                available.push_back("ViceX Launcher " + offer->version.ToString());
                if (v.launcherState == LauncherUpdateState::None || v.launcherState == LauncherUpdateState::Failed) {
                    v.launcherState = LauncherUpdateState::Available;
                }
            } else if (v.launcherState == LauncherUpdateState::Available) {
                v.launcherOffer.reset();
                v.launcherState = LauncherUpdateState::None;
            }
        }
    });
    checkPending_ = false;

    for (const std::string& text : outcome.newReleases) Notify(Notice::Kind::Info, "New on GTA Hub", text + ".");
    if (!outcome.ok) {
        std::string text = outcome.error;
        if (outcome.fromCache) text += " The releases shown are from the last check.";
        Notify(Notice::Kind::Warning, outcome.offline ? "You're offline" : "GTA Hub couldn't be reached", text);
    } else if (manual) {
        if (updates == 0) {
            Notify(Notice::Kind::Success, "Everything is up to date", "Checked the launcher, Darner, LarpCity and Vodka on GTA Hub.");
        } else {
            std::string list;
            for (const std::string& a : available) list += (list.empty() ? "" : ", ") + a;
            Notify(Notice::Kind::Info, Plural(updates, "update available", "updates available"), list + ".");
        }
    } else if (updates > 0 && outcome.newReleases.empty()) {
        std::string list;
        for (const std::string& a : available) list += (list.empty() ? "" : ", ") + a;
        Notify(Notice::Kind::Info, Plural(updates, "update available", "updates available"), list + ".");
    }
    if (state_.settings.checkHosts && !outcome.offline) CheckHosts(manual);
    Save();
    PublishState();
}

void LauncherApp::Install(ProductId id) {
    cancel_[id]->store(false);
    Edit([&](LauncherView& v) {
        if (EditionView* e = Find(v, id)) {
            e->queued = busy_.load();
            e->error.clear();
            e->state = CardState::Downloading;
            e->done = 0;
            e->total = e->offer ? e->offer->asset.size : 0;
        }
    });
    Post([this, id] { DoInstall(id); });
}

void LauncherApp::Cancel(ProductId id) { cancel_[id]->store(true); }

void LauncherApp::DoInstall(ProductId id) {
    std::optional<Offer> offer;
    {
        std::lock_guard<std::mutex> lock(viewMutex_);
        if (EditionView* e = Find(view_, id)) offer = e->offer;
    }
    const Product& product = ProductById(id);
    if (cancel_[id]->load() || !offer) {
        Edit([&](LauncherView& v) {
            if (EditionView* e = Find(v, id)) {
                e->queued = false;
                e->state = CardState::Loading;
                Recompute(*e, v.checkedOnce);
            }
        });
        if (!offer) Notify(Notice::Kind::Warning, "Nothing to install", "Check for updates first.");
        return;
    }
    {
        // ViceX is about to change in that folder: stop watching for the game.
        std::lock_guard<std::mutex> lock(gameMutex_);
        watches_.erase(id);
    }
    Edit([&](LauncherView& v) {
        if (EditionView* e = Find(v, id)) {
            e->queued = false;
            e->run = RunState::Idle;
        }
    });

    auto lastPush = std::chrono::steady_clock::now() - std::chrono::seconds(1);
    InstallStep lastStep = InstallStep::Downloading;
    auto flag = cancel_[id];
    const StepProgress progress = [&](InstallStep step, std::uint64_t done, std::uint64_t total) {
        const auto now = std::chrono::steady_clock::now();
        if (step != lastStep || now - lastPush >= std::chrono::milliseconds(80) || done == total) {
            lastPush = now;
            lastStep = step;
            Edit([&](LauncherView& v) {
                if (EditionView* e = Find(v, id)) {
                    e->state = step == InstallStep::Downloading ? CardState::Downloading
                               : step == InstallStep::Verifying ? CardState::Verifying
                                                         : CardState::Installing;
                    e->done = done;
                    e->total = total;
                }
            });
        }
        return !flag->load();
    };
    const bool wasInstalled = updater_->Inspect(id).present;
    const EditionResult result = updater_->InstallEdition(id, *offer, progress, env_.now());
    const InstallInfo after = updater_->Inspect(id);

    std::string error;
    if (!result.ok && !result.cancelled) {
        error = result.inUse ? "Close the game first: ViceX is loaded in it, so its files are in use. "
                               "Your installed version wasn't changed."
                             : result.error;
    }
    Edit([&](LauncherView& v) {
        if (EditionView* e = Find(v, id)) {
            e->install = after;
            e->error = error;
            e->state = CardState::Loading;
            e->done = e->total = 0;
            Recompute(*e, v.checkedOnce);
        }
    });
    const std::string version = offer->version.ToString();
    if (result.ok) {
        std::string text = product.name + " " + version + " is installed and checked.";
        if (result.keptUserFiles > 0) text += " Your settings and files were kept.";
        Notify(Notice::Kind::Success, wasInstalled ? "Update installed" : "Installed", text);
    } else if (result.cancelled) {
        Notify(Notice::Kind::Info, "Download cancelled", product.name + " wasn't changed.");
    } else {
        Notify(result.inUse ? Notice::Kind::Warning : Notice::Kind::Error,
               wasInstalled ? "Update not installed" : "Install didn't finish", error);
    }
    Save();
    PublishState();
}

void LauncherApp::RestorePrevious(ProductId id) {
    Post([this, id] { DoRestore(id); });
}

void LauncherApp::DoRestore(ProductId id) {
    {
        std::lock_guard<std::mutex> lock(gameMutex_);
        watches_.erase(id);
    }
    const Product& product = ProductById(id);
    const InstallInfo before = updater_->Inspect(id);
    const std::string error = vicex::launcher::RestorePrevious(updater_->HomeFor(id));
    const InstallInfo after = updater_->Inspect(id);
    Edit([&](LauncherView& v) {
        if (EditionView* e = Find(v, id)) {
            e->install = after;
            e->run = RunState::Idle;
            e->state = CardState::Loading;
            e->error.clear();
            Recompute(*e, v.checkedOnce);
        }
    });
    if (error.empty()) {
        const std::string text = product.name + " is back to " + (after.versionText.empty() ? "its previous version" : after.versionText) +
                                 " (from " + (before.versionText.empty() ? "the newer one" : before.versionText) + ").";
        state_.AddActivity(env_.now(), "restored", product.key, text);
        Notify(Notice::Kind::Success, "Previous version restored", text);
    } else {
        Notify(Notice::Kind::Error, "Couldn't restore the previous version", error);
    }
    Save();
    PublishState();
}

void LauncherApp::SetHostFolder(ProductId id, const fs::path& folder) {
    Post([this, id, folder] {
        const Product& product = ProductById(id);
        if (!IsHostFolder(product.host, folder)) {
            std::string needs;
            if (!product.host.gameExe.empty() && !product.host.exeNames.empty()) {
                needs = product.host.exeNames.front() + " beside " + product.host.gameExe;
            }
            for (const std::string& s : product.host.startScripts) needs += (needs.empty() ? "" : " or ") + s;
            Notify(Notice::Kind::Warning, "That isn't " + product.host.name + "'s folder",
                   "Pick the folder that has " + needs + " in it.");
            return;
        }
        HostInstall host =
            DescribeHost(product.host, folder, id == ProductId::Larp ? state_.settings.larpScript : std::string());
        host.how = "chosen";
        state_.hostFolders[product.key] = host.folder.u8string();
        Edit([&](LauncherView& v) {
            if (EditionView* e = Find(v, id)) e->host = host;
        });
        Notify(Notice::Kind::Success, product.host.name + " found", host.folder.u8string());
        Save();
    });
}

void LauncherApp::ChangeSettings(const LauncherSettings& settings) {
    Post([this, settings] {
        const bool recheck = settings.includeBetas != state_.settings.includeBetas ||
                             (settings.checkHosts && !state_.settings.checkHosts);
        const bool script = settings.larpScript != state_.settings.larpScript;
        state_.settings = settings;
        Save();
        PublishState();
        if (script) FindHosts();
        if (recheck) DoCheck(false, false);
    });
}

void LauncherApp::UpdateLauncher() {
    cancel_[ProductId::Launcher]->store(false);
    Edit([](LauncherView& v) {
        if (v.launcherOffer) {
            v.launcherState = LauncherUpdateState::Downloading;
            v.launcherDone = 0;
            v.launcherTotal = v.launcherOffer->asset.size;
            v.launcherError.clear();
        }
    });
    Post([this] { DoUpdateLauncher(); });
}

void LauncherApp::DoUpdateLauncher() {
    std::optional<Offer> offer;
    {
        std::lock_guard<std::mutex> lock(viewMutex_);
        offer = view_.launcherOffer;
    }
    if (!offer) return;
    auto flag = cancel_[ProductId::Launcher];
    auto lastPush = std::chrono::steady_clock::now() - std::chrono::seconds(1);
    const StepProgress progress = [&](InstallStep, std::uint64_t done, std::uint64_t total) {
        const auto now = std::chrono::steady_clock::now();
        if (now - lastPush >= std::chrono::milliseconds(80) || done == total) {
            lastPush = now;
            Edit([&](LauncherView& v) {
                v.launcherDone = done;
                v.launcherTotal = total;
            });
        }
        return !flag->load();
    };
    const LauncherDownload download = updater_->DownloadLauncher(*offer, progress);
    if (!download.ok) {
        Edit([&](LauncherView& v) {
            v.launcherState = download.cancelled ? LauncherUpdateState::Available : LauncherUpdateState::Failed;
            v.launcherError = download.cancelled ? "" : download.error;
        });
        if (download.cancelled) {
            Notify(Notice::Kind::Info, "Download cancelled", "The launcher wasn't changed.");
        } else {
            Notify(Notice::Kind::Error, "Launcher update didn't finish", download.error);
        }
        return;
    }
    Edit([](LauncherView& v) { v.launcherState = LauncherUpdateState::Restarting; });
    const std::string version = offer->version.ToString();
    state_.AddActivity(env_.now(), "launcher", "launcher", "Launcher updated from " + env_.launcherVersion + " to " + version);
    Save();
    noMoreSaves_ = true;  // the new launcher owns the state file from here
    const SelfUpdateResult result = env_.applySelfUpdate(download.file, download.sha256);
    std::error_code ec;
    fs::remove_all(download.file.parent_path(), ec);
    if (result.ok) {
        if (env_.quit) env_.quit();
        return;
    }
    noMoreSaves_ = false;
    if (!state_.activity.empty() && state_.activity.front().kind == "launcher") {
        state_.activity.erase(state_.activity.begin());
    }
    state_.AddActivity(env_.now(), "error", "launcher", "Launcher update to " + version + " didn't finish: " + result.error);
    Edit([&](LauncherView& v) {
        v.launcherState = LauncherUpdateState::Failed;
        v.launcherError = result.error;
    });
    Notify(Notice::Kind::Error, result.rolledBack ? "Kept this launcher" : "Launcher update didn't finish", result.error);
    Save();
    PublishState();
}

// ---------- Launching: the host, then ViceX into the game ----------

void LauncherApp::Launch(ProductId id) {
    EditionView edition;
    LauncherSettings settings;
    {
        std::lock_guard<std::mutex> lock(viewMutex_);
        const EditionView* e = Find(view_, id);
        if (e == nullptr) return;
        edition = *e;
        settings = view_.settings;
    }
    const Product& product = *edition.product;
    if (!edition.install.present) {
        Notify(Notice::Kind::Warning, product.name + " isn't installed", "Install it from its card first.");
        return;
    }
    if (Busy(edition.state)) {
        Notify(Notice::Kind::Warning, "Wait for the install", product.name + " is being installed.");
        return;
    }

    std::string started;
    // VODKA starts from its own launcher: the player presses Play there.
    const bool viaLauncher = !product.host.launcherExe.empty() &&
                             edition.host.startScript.filename().u8string() == product.host.launcherExe;
    if (settings.startHost && edition.host.found && !edition.host.startScript.empty()) {
        if (system_.FindProcess(product.host.exeNames)) {
            started = product.host.name + " is already running.";
        } else if (viaLauncher && system_.FindProcess({product.host.launcherExe})) {
            started = product.host.name + "'s launcher is already open: press Play there.";
        } else if (env_.startScript && env_.startScript(edition.host.startScript, edition.host.folder, product.host.startEnv)) {
            started = viaLauncher ? "Opened " + product.host.name + "'s launcher: press Play there."
                                  : "Started " + product.host.name + " (" + edition.host.startScript.filename().u8string() + ").";
            const std::string text = started;
            Post([this, text, key = product.key] {
                state_.AddActivity(env_.now(), "launched", key, text);
                Save();
                PublishState();
            });
        } else {
            Notify(Notice::Kind::Error, "Couldn't start " + product.host.name,
                   "Windows didn't run " + edition.host.startScript.u8string() + ". Start the game by hand; "
                   "ViceX still loads when it opens.");
        }
    }

    {
        std::lock_guard<std::mutex> lock(gameMutex_);
        watches_.clear();  // one game at a time
        Watch watch;
        watch.flow = std::make_unique<Flow>(system_, EditionProfile(product), edition.install.home);
        watches_[id] = std::move(watch);
    }
    Edit([&](LauncherView& v) {
        for (EditionView& e : v.editions) {
            e.run = e.id == id ? RunState::Waiting : RunState::Idle;
            e.runTitle.clear();
            e.runDetail.clear();
        }
        if (EditionView* e = Find(v, id)) {
            e->runTitle = "Waiting for the game";
            e->runDetail = started.empty() ? "Start GTA VI with " + product.host.name + ". ViceX loads by itself when it opens."
                                           : started + " ViceX loads by itself when the game opens.";
        }
    });
    gameWake_.notify_all();
}

void LauncherApp::StopLaunch(ProductId id) {
    {
        std::lock_guard<std::mutex> lock(gameMutex_);
        watches_.erase(id);
    }
    Edit([&](LauncherView& v) {
        if (EditionView* e = Find(v, id)) {
            e->run = RunState::Idle;
            e->runTitle.clear();
            e->runDetail.clear();
        }
    });
}

void LauncherApp::GameLoop() {
    std::unique_lock<std::mutex> lock(gameMutex_);
    for (;;) {
        gameWake_.wait_for(lock, std::chrono::milliseconds(env_.gameTickMs));
        {
            std::lock_guard<std::mutex> stop(taskMutex_);
            if (stopping_) return;
        }
        std::vector<ProductId> finished;
        for (auto& [id, watch] : watches_) {
            const Product& product = ProductById(id);
            Status status;
            try {
                status = watch.flow->Update(env_.nowMs());
            } catch (const std::exception& error) {
                // As in the worker: a throw here would end the launcher.
                status.stage = Stage::Failed;
                status.title = "Loading ViceX stopped";
                status.detail = std::string("Something went wrong (") + error.what() + "). Press Launch to try again.";
            }
            RunState run = RunState::Waiting;
            std::string title = status.title;
            std::string detail = status.detail;
            switch (status.stage) {
                case Stage::WaitingForGame:
                    run = RunState::Waiting;
                    title = "Waiting for the game";
                    detail = "Start GTA VI with " + product.host.name + ". ViceX loads by itself when it opens. Story mode only.";
                    break;
                case Stage::GameStarting:
                    run = RunState::GameStarting;
                    title = "The game is starting";
                    detail = "ViceX loads a few seconds after the game's window opens.";
                    break;
                case Stage::Ready:
                case Stage::AlreadyLoaded:
                    run = RunState::Loaded;
                    title = status.stage == Stage::Ready ? "ViceX is loaded" : "ViceX is already in the game";
                    detail = "Press F4 in story mode to open the menu (or the key set in its Settings).";
                    break;
                case Stage::MissingFiles:
                case Stage::PayloadFailed:
                    run = RunState::Problem;
                    title = "ViceX's files are missing";
                    detail = "Install " + product.name + " again from its card.";
                    break;
                default:
                    run = RunState::Problem;
                    break;
            }
            const bool wasLoaded = watch.loaded;
            if (run == RunState::Loaded) watch.loaded = true;
            const bool closed = wasLoaded && run == RunState::Waiting;
            const bool changedStage = status.stage != watch.last;
            watch.last = status.stage;
            if (closed) {
                finished.push_back(id);
                Post([this, key = product.key, name = product.host.name] {
                    state_.AddActivity(env_.now(), "closed", key, "The game closed (" + name + ")");
                    Save();
                    PublishState();
                });
                continue;
            }
            if (!changedStage) continue;
            Edit([&, id = id](LauncherView& v) {
                if (EditionView* e = Find(v, id)) {
                    e->run = run;
                    e->runTitle = title;
                    e->runDetail = detail;
                }
            });
            if (run == RunState::Loaded && !wasLoaded) {
                Notify(Notice::Kind::Success, title, product.name + ": " + detail);
                Post([this, key = product.key, text = "ViceX loaded into GTA VI (" + product.host.name + ")"] {
                    state_.AddActivity(env_.now(), "loaded", key, text);
                    Save();
                    PublishState();
                });
            } else if (run == RunState::Problem) {
                Notify(Notice::Kind::Error, title, detail);
            }
        }
        for (ProductId id : finished) {
            watches_.erase(id);
            Edit([&](LauncherView& v) {
                if (EditionView* e = Find(v, id)) {
                    e->run = RunState::Idle;
                    e->runTitle.clear();
                    e->runDetail.clear();
                }
            });
        }
    }
}

}  // namespace vicex::launcher
