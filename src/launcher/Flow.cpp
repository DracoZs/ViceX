#include "launcher/Flow.h"

#include <cctype>
#include <utility>

#include "launcher/PeFile.h"

namespace vicex::launcher {

namespace {

std::string Lower(std::string text) {
    for (char& c : text) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return text;
}

// A function's name as its SDK declares it, from the name it's exported
// under: ?createTexture@@YAHPEBD@Z is createTexture.
std::string Readable(const std::string& exported) {
    if (exported.empty() || exported[0] != '?') return exported;
    return exported.substr(1, exported.find('@') - 1);
}

// A folder inside the payload dir, as players see it in Windows.
std::string DisplayPath(const std::string& path) {
    std::string shown = path;
    for (char& c : shown) {
        if (c == '/') c = '\\';
    }
    return shown;
}

}  // namespace

Flow::Flow(System& system, GameProfile game, std::filesystem::path folder)
    : system_(system), game_(std::move(game)), folder_(std::move(folder)) {}

bool Flow::Finished() const {
    switch (stage_) {
        case Stage::AntiCheatOn:
        case Stage::LoaderInstalled:
        case Stage::Failed:
        case Stage::Ready:
        case Stage::AlreadyLoaded:
            return true;
        default:
            // NoLoader and the setup stages aren't: the loader may turn up.
            return false;
    }
}

void Flow::SetUpLoader(LoaderSetup how, std::int64_t sinceMs) {
    setup_ = how;
    setupSinceMs_ = sinceMs;
    setupProblem_.clear();
}

void Flow::UseLoaderZip(const std::filesystem::path& zip) {
    setup_ = LoaderSetup::ForMe;
    pickedZip_ = zip;
}

void Flow::RetryPayload() {
    payloadDone_ = false;
    payloadSkipped_ = false;
    payloadError_.clear();
}

std::filesystem::path Flow::TrainerHome() const {
    if (!game_.bundledPayload) return folder_;
    return system_.UserFolder() / game_.payloadDir;
}

bool Flow::KeepInstalledFile(const std::string& path) {
    // The player's own files inside the payload folder survive every unpack:
    // settings.ini holds their setup, vicex.log their log, *.tmp half-saves.
    const std::size_t slash = path.find_last_of('/');
    std::string name = slash == std::string::npos ? path : path.substr(slash + 1);
    for (char& c : name) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return name == "settings.ini" || name == "vicex.log" ||
           (name.size() > 4 && name.compare(name.size() - 4, 4, ".tmp") == 0);
}

std::string Flow::InstallPayload() {
    Bytes zip;
    if (!system_.LoadPayload(zip)) {
        return "This ViceX.exe doesn't carry the " + game_.name + " files. Get a newer one.";
    }
    std::vector<ZipEntry> files;
    switch (ExtractZipAll(zip, files)) {
        case ZipAllResult::Ok: break;
        case ZipAllResult::NotAZip:
            return "The " + game_.name + " files inside this ViceX.exe are damaged. Get a newer one.";
        case ZipAllResult::BadPath:
            return "The " + game_.name + " files inside this ViceX.exe have unsafe names. Get a newer one.";
        case ZipAllResult::TooBig:
        case ZipAllResult::TooMany:
            return "The " + game_.name + " files inside this ViceX.exe are too big. Get a newer one.";
        case ZipAllResult::Damaged:
            return "The " + game_.name + " files inside this ViceX.exe didn't pass their checks. "
                   "Something may have damaged ViceX.exe: download it again.";
    }

    const std::filesystem::path home = TrainerHome();
    for (const ZipEntry& file : files) {
        if (KeepInstalledFile(file.path)) continue;
        if (!system_.SaveBytes(home / std::filesystem::path(file.path), file.data)) {
            return "ViceX couldn't write " + file.path + " into " + home.u8string() +
                   ". Check that the folder isn't read-only or blocked by antivirus software.";
        }
    }
    return {};
}

bool Flow::IsLoaderZip(const std::filesystem::path& file) const {
    const std::string name = Lower(file.filename().u8string());
    const std::string prefix = Lower(game_.loaderZipPrefix);
    const std::string zip = ".zip";
    return name.size() > prefix.size() + zip.size() && name.compare(0, prefix.size(), prefix) == 0 &&
           name.compare(name.size() - zip.size(), zip.size(), zip) == 0 &&
           name.find("sdk") == std::string::npos;  // the SDK's zip has no DLL in it
}

void Flow::LookForLoaderZip() {
    std::filesystem::path zip = pickedZip_;
    pickedZip_.clear();
    if (zip.empty()) {
        // A new download in Downloads, or any zip the player put next to ViceX.exe.
        const std::filesystem::path downloads = system_.DownloadsFolder();
        std::vector<std::filesystem::path> folders{downloads};
        if (folder_ != downloads) folders.push_back(folder_);
        const FileEntry* newest = nullptr;
        std::vector<FileEntry> candidates;
        for (const auto& folder : folders) {
            if (folder.empty()) continue;
            for (auto& entry : system_.ListFiles(folder)) {
                if (!IsLoaderZip(entry.path) || entry.size == 0 || entry.size > kMaxZipSize) continue;
                if (folder == downloads && entry.createdMs < setupSinceMs_ - kClockSlackMs) continue;
                if (triedZips_.count(entry.path.u8string() + '|' + std::to_string(entry.size)) > 0) continue;
                candidates.push_back(std::move(entry));
            }
        }
        for (const auto& entry : candidates) {
            if (newest == nullptr || entry.createdMs > newest->createdMs) newest = &entry;
        }
        if (newest == nullptr) return;
        triedZips_.insert(newest->path.u8string() + '|' + std::to_string(newest->size));
        zip = newest->path;
    }

    setupProblem_ = InstallLoader(zip);
    if (setupProblem_.empty()) setup_ = LoaderSetup::None;
}

std::string Flow::InstallLoader(const std::filesystem::path& zip) {
    const std::string name = zip.filename().u8string();
    const std::string& dll = game_.loaderFile;
    Bytes bytes;
    if (!system_.LoadBytes(zip, bytes)) return "ViceX couldn't open " + name + ".";

    Bytes file;
    switch (ExtractFromZip(bytes, dll, file)) {
        case ZipResult::Found: break;
        case ZipResult::NotInZip: return name + " has no " + dll + " in it.";
        case ZipResult::Unsupported:
            return name + " is packed in a way ViceX can't open. Unzip it yourself and put " + dll +
                   " next to ViceX.exe.";
        case ZipResult::NotAZip:
        case ZipResult::Damaged:
        case ZipResult::TooBig: return name + " isn't a complete zip file.";
    }

    std::string missing;
    switch (CheckDll64(file, game_.loaderExports, missing)) {
        case DllCheck::Ok: break;
        case DllCheck::NotDll64: return "The " + dll + " in " + name + " isn't a 64-bit Windows DLL.";
        case DllCheck::Missing:
            return "The " + dll + " in " + name + " lacks " + Readable(missing) + ", which ViceX needs.";
    }

    const std::filesystem::path target = folder_ / dll;
    if (!system_.SaveBytes(target, file)) {
        return "ViceX couldn't save " + dll + " next to ViceX.exe. Move the ViceX folder somewhere you can "
               "save files, such as Documents.";
    }
    system_.CopyDownloadMark(zip, target);
    return {};
}

Status Flow::Update(double nowMs) {
    // The game we were watching closed: start over, for the next time it opens.
    if (process_ && !system_.IsRunning(process_->id)) {
        process_.reset();
        windowSinceMs_ = -1.0;
        gameClosed_ = true;
        loaderMissed_ = false;
        stage_ = Stage::WaitingForGame;
    }
    // Setting up the loader for the player: look for its zip, whether or not
    // the game is still open.
    if (setup_ == LoaderSetup::ForMe) LookForLoaderZip();

    // Once a game is done with (loaded, refused or failed), nothing more is
    // tried until it closes, so a problem is never retried in a loop.
    if (process_ && Finished()) return Report(stage_, problem_);
    problem_.clear();

    // A bundled game carries its trainer inside the launcher: unpack it into
    // the mods folder once. If the trainer is already inside a running game
    // (loaded by darner itself, or by an earlier run), there's nothing to do —
    // and the files on disk may even be locked, so they aren't touched.
    if (game_.bundledPayload && !payloadDone_) {
        payloadDone_ = true;
        payloadSkipped_ = false;
        payloadError_.clear();
        if (const auto running = system_.FindProcess(game_.exeNames, game_.modulePrefixes);
            running && system_.HasModulePrefix(running->id, game_.modulePrefixes) &&
            system_.HasModule(running->id, game_.trainerFile)) {
            payloadSkipped_ = true;
        } else {
            payloadError_ = InstallPayload();
        }
    }
    if (!payloadError_.empty()) return Report(stage_ = Stage::PayloadFailed, payloadError_);

    const std::filesystem::path home = TrainerHome();
    if (!payloadSkipped_ && !system_.FileExists(home / game_.trainerFile)) {
        return Report(stage_ = Stage::MissingFiles);
    }

    if (!process_) {
        process_ = system_.FindProcess(game_.exeNames, game_.modulePrefixes);
        if (!process_) return Report(stage_ = Stage::WaitingForGame);
        gameClosed_ = false;
    }

    // The process is up but the game isn't in it yet: darner's own window,
    // say, before the title starts. Look again on the next pass.
    if (!game_.modulePrefixes.empty() && !system_.HasModulePrefix(process_->id, game_.modulePrefixes)) {
        process_.reset();
        windowSinceMs_ = -1.0;
        return Report(stage_ = Stage::GameStarting);
    }

    if (!system_.HasWindow(process_->id)) {
        windowSinceMs_ = -1.0;
        return Report(stage_ = Stage::GameStarting);
    }
    if (windowSinceMs_ < 0.0) windowSinceMs_ = nowMs;
    if (nowMs - windowSinceMs_ < kSettleMs) return Report(stage_ = Stage::GameStarting);

    const std::string antiCheat = system_.RunningAntiCheat(game_);
    if (!antiCheat.empty()) {
        problem_ = antiCheat;
        return Report(stage_ = Stage::AntiCheatOn, problem_);
    }

    const unsigned long id = process_->id;
    if (system_.HasModule(id, game_.trainerFile)) return Report(stage_ = Stage::AlreadyLoaded);

    auto explain = [this](LoadResult result, const std::string& what) -> std::string {
        if (result == LoadResult::AccessDenied) {
            return "Windows didn't let ViceX.exe into the game. If the game runs as administrator, "
                   "open ViceX.exe as administrator too.";
        }
        if (game_.bundledPayload) {
            return what + " didn't load into " + game_.loaderName +
                   ". Close the game and open ViceX.exe again. The log is " +
                   DisplayPath(game_.payloadDir) + "\\vicex\\vicex.log in your user folder.";
        }
        return what + " didn't load. Check that " + game_.loaderName +
               " matches your game version, or install ViceX in the game's folder instead.";
    };

    if (!game_.loaderFile.empty() && !system_.HasModule(id, game_.loaderFile)) {
        // Next to ViceX.exe first, then in the game's own folder.
        std::filesystem::path loader = folder_ / game_.loaderFile;
        if (!system_.FileExists(loader)) loader = process_->exe.parent_path() / game_.loaderFile;
        if (!system_.FileExists(loader)) {
            loaderMissed_ = true;
            switch (setup_) {
                case LoaderSetup::ForMe: return Report(stage_ = Stage::LoaderDownload, setupProblem_);
                case LoaderSetup::ByHand: return Report(stage_ = Stage::LoaderByHand);
                case LoaderSetup::None: return Report(stage_ = Stage::NoLoader);
            }
        }
        // It arrived while this game was already running. Loading happens
        // as the game starts, so it waits for the next start.
        if (loaderMissed_) {
            setup_ = LoaderSetup::None;
            return Report(stage_ = Stage::LoaderInstalled);
        }
        const LoadResult result = system_.LoadModule(id, loader);
        if (result != LoadResult::Loaded) {
            problem_ = explain(result, game_.loaderName);
            return Report(stage_ = Stage::Failed, problem_);
        }
    }

    const LoadResult result = system_.LoadModule(id, home / game_.trainerFile);
    if (result != LoadResult::Loaded) {
        problem_ = explain(result, "ViceX");
        return Report(stage_ = Stage::Failed, problem_);
    }
    return Report(stage_ = Stage::Ready);
}

Status Flow::Report(Stage stage, const std::string& detail) const {
    Status status;
    status.stage = stage;
    const std::string& game = game_.shortName;
    const std::string& loader = game_.loaderName;
    const std::string& dll = game_.loaderFile;
    auto& [files, gameStep, vicex] = status.steps;
    files = {StepState::Done, "Files", "Ready"};
    gameStep = {StepState::Waiting, "Game", "Not open yet"};
    vicex = {StepState::Waiting, "ViceX", "Not loaded yet"};

    switch (stage) {
        case Stage::MissingFiles:
            status.title = "Files missing";
            if (game_.bundledPayload) {
                status.detail = game_.trainerFile + " should be in " + DisplayPath(game_.payloadDir) +
                                " in your user folder — ViceX puts it there itself. Run ViceX.exe "
                                "again to try once more.";
            } else {
                status.detail = game_.trainerFile + " has to be in the same folder as ViceX.exe. "
                                "Unzip the whole download and open ViceX.exe from there.";
            }
            files = {StepState::Problem, "Files", game_.trainerFile + " missing"};
            break;
        case Stage::PayloadFailed:
            status.title = "ViceX couldn't set itself up";
            status.detail = detail + " Close this window and open ViceX.exe again to retry.";
            files = {StepState::Problem, "Files", "Setup failed"};
            break;
        case Stage::WaitingForGame:
            status.title = "Open " + game;
            status.detail = std::string(gameClosed_ ? "The game closed. " : "") + game_.startHint +
                            " ViceX loads by itself when the game opens. Story mode only.";
            gameStep = {StepState::Active, "Game", "Waiting for " + game};
            break;
        case Stage::GameStarting:
            status.title = game + " is starting";
            status.detail = "ViceX loads a few seconds after the game's window opens.";
            gameStep = {StepState::Active, "Game", "Starting"};
            break;
        case Stage::AntiCheatOn:
            status.title = game_.antiCheatName + " is on";
            status.detail = "ViceX only works in story mode with " + game_.antiCheatName +
                            " off, and it won't try to get around it. " + game_.antiCheatOff +
                            " (Found: " + detail + ".)";
            gameStep = {StepState::Problem, "Game", game_.antiCheatName + " is on"};
            break;
        case Stage::NoLoader:
            status.title = loader + " is missing";
            status.detail = "ViceX runs on " + loader + ", free from its author's page. With \"Set it up for "
                            "me\", you only click Download on that page and ViceX does the rest. Or put " +
                            dll + " next to ViceX.exe yourself.";
            gameStep = {StepState::Done, "Game", "Running"};
            vicex = {StepState::Problem, "ViceX", loader + " missing"};
            break;
        case Stage::LoaderDownload:
            status.title = "Waiting for " + loader;
            status.detail = detail.empty()
                                ? "On " + loader + "'s page, click Download. ViceX finds the zip in your "
                                  "Downloads folder, checks it and sets it up. Saved it somewhere else? "
                                  "Click \"Choose zip\"."
                                : detail + " Download it again from " + loader + "'s page, or choose another zip.";
            gameStep = {StepState::Done, "Game", "Running"};
            vicex = {detail.empty() ? StepState::Active : StepState::Problem, "ViceX",
                     detail.empty() ? "Waiting for the download" : "That zip didn't work"};
            break;
        case Stage::LoaderByHand:
            status.title = "Set up " + loader;
            status.detail = "Download it from its author's page, unzip it, and put " + dll +
                            " next to ViceX.exe. ViceX carries on by itself once it's there.";
            gameStep = {StepState::Done, "Game", "Running"};
            vicex = {StepState::Active, "ViceX", "Waiting for " + dll};
            break;
        case Stage::LoaderInstalled:
            status.title = loader + " is set up";
            status.detail = "Close the game and open it again: ViceX loads " + loader +
                            " and itself as the game starts. Keep this window open.";
            gameStep = {StepState::Done, "Game", "Running"};
            vicex = {StepState::Active, "ViceX", "Restart the game"};
            break;
        case Stage::Failed:
            status.title = "ViceX couldn't load";
            status.detail = detail + " Close the game to try again.";
            gameStep = {StepState::Done, "Game", "Running"};
            vicex = {StepState::Problem, "ViceX", "Didn't load"};
            break;
        case Stage::Ready:
            status.title = "ViceX is ready";
            status.detail = game_.bundledPayload
                                ? "Press F4 in story mode to open the menu (or the key set in its Settings). If it doesn't open, the log "
                                  "is " +
                                      DisplayPath(game_.payloadDir) + "\\vicex\\vicex.log in your user folder. "
                                      "You can close this window."
                                : "Press F4 in story mode to open the menu (or the key set in its Settings). If it doesn't open, the log in the "
                                  "ViceX folder next to ViceX.exe (vicex.log) says why. You can close this window.";
            gameStep = {StepState::Done, "Game", "Running"};
            vicex = {StepState::Done, "ViceX", "Loaded"};
            break;
        case Stage::AlreadyLoaded:
            status.title = "ViceX is already in the game";
            status.detail = "It's installed in the game's folder, so there's nothing to load. "
                            "Press F4 in story mode. You can close this window.";
            gameStep = {StepState::Done, "Game", "Running"};
            vicex = {StepState::Done, "ViceX", "Already loaded"};
            break;
    }
    return status;
}

}  // namespace vicex::launcher
