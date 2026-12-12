#include "launcher/Updater.h"

#include <algorithm>
#include <fstream>
#include <set>
#include <thread>

#include "launcher/PeFile.h"
#include "launcher/Sha256.h"

namespace vicex::launcher {

namespace fs = std::filesystem;

namespace {

std::string RepoKey(const Product& p) { return p.repoOwner + "/" + p.repoName; }

std::string FileSha(const fs::path& file) {
    std::ifstream in(file, std::ios::binary);
    if (!in) return {};
    Sha256 sha;
    char buffer[65536];
    while (in) {
        in.read(buffer, sizeof(buffer));
        const std::streamsize got = in.gcount();
        if (got > 0) sha.Add(buffer, static_cast<std::size_t>(got));
    }
    return Sha256::ToHex(sha.Finish());
}

bool ReadAll(const fs::path& file, Bytes& out, std::uint64_t limit) {
    std::error_code ec;
    const auto size = fs::file_size(file, ec);
    if (ec || size > limit) return false;
    std::ifstream in(file, std::ios::binary);
    out.resize(static_cast<std::size_t>(size));
    in.read(reinterpret_cast<char*>(out.data()), static_cast<std::streamsize>(size));
    return static_cast<std::uint64_t>(in.gcount()) == size;
}

}  // namespace

Updater::Updater(Http& http, UpdaterPaths paths, LauncherState& state)
    : http_(http), paths_(std::move(paths)), state_(state) {
    sleep = [](int ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); };
}

fs::path Updater::HomeFor(ProductId id) const {
    const Product& p = ProductById(id);
    const auto found = state_.installs.find(p.key);
    if (found != state_.installs.end() && !found->second.empty()) return fs::u8path(found->second);
    return paths_.userFolder / ("vicex-" + p.key);
}

InstallInfo Updater::Inspect(ProductId id) const { return InspectInstall(HomeFor(id)); }

std::string Updater::MigrateOlderInstalls(std::int64_t now) {
    if (state_.migrated) return {};
    state_.migrated = true;
    const fs::path legacy = paths_.userFolder / "vicex";
    const InstallInfo info = InspectInstall(legacy);
    if (!info.present) return {};
    std::string why;
    const std::string key = info.hasManifest ? info.productKey : GuessEdition(legacy, why);
    const Product* product = ProductByKey(key);
    if (product == nullptr || product->id == ProductId::Launcher) return {};
    // Only if that edition has no folder of its own yet.
    if (InspectInstall(HomeFor(product->id)).present) return {};
    state_.installs[product->key] = legacy.u8string();
    std::string text = "Found ViceX " + (info.versionText.empty() ? std::string("(version unknown)") : info.versionText) +
                       " in " + legacy.u8string() + " and kept it as " + product->name;
    if (!why.empty()) text += " (" + why + ")";
    text += info.hasSettings ? ", with your settings." : ".";
    state_.AddActivity(now, "migrated", product->key, text);
    return text;
}

CheckOutcome Updater::Check(bool force, std::int64_t now) {
    CheckOutcome out;
    out.ok = true;
    std::map<std::string, std::vector<Release>> lists;
    std::set<std::string> repos;
    for (const Product& p : Products()) repos.insert(RepoKey(p));
    for (const std::string& repo : repos) {
        const auto cached = state_.cache.find(repo);
        const bool fresh = cached != state_.cache.end() && now - cached->second.fetchedAt < kCacheSeconds &&
                           now >= cached->second.fetchedAt;
        std::string body;
        if (!force && fresh) {
            body = cached->second.body;
        } else {
            const std::string url = ReleasesApiBase() + "/repos/" + repo + "/releases?limit=50";
            HttpResponse r = http_.Get(url, 4u * 1024u * 1024u);
            if (r.status == 200 && ParseReleases(r.body)) {
                body = r.body;
                state_.cache[repo] = CachedList{now, body};
            } else {
                out.ok = false;
                if (r.offline) out.offline = true;
                if (out.error.empty()) {
                    if (r.offline) {
                        out.error = "No connection to GTA Hub. Check your internet connection and try again.";
                    } else if (r.status == 200) {
                        out.error = "GTA Hub sent a release list the launcher couldn't read.";
                    } else if (r.status != 0) {
                        out.error = "GTA Hub answered " + std::to_string(r.status) + ". It may be down for maintenance; try again later.";
                    } else {
                        out.error = "Couldn't reach GTA Hub: " + r.error + ".";
                    }
                }
                if (cached != state_.cache.end()) {
                    body = cached->second.body;
                    out.fromCache = true;
                }
            }
        }
        if (!body.empty()) {
            if (auto parsed = ParseReleases(body)) lists[repo] = std::move(*parsed);
        }
    }
    // New releases, one announcement per repository and version: larp's and
    // VODKA's editions follow the same releases.
    struct Fresh {
        std::string repo;
        std::string version;
        std::vector<std::string> names;
    };
    std::vector<Fresh> fresh;
    for (const Product& p : Products()) {
        const auto list = lists.find(RepoKey(p));
        if (list == lists.end()) {
            out.offers[p.id] = std::nullopt;
            continue;
        }
        std::optional<SemVer> installed;
        if (p.id != ProductId::Launcher) installed = Inspect(p.id).version;
        out.offers[p.id] = PickOffer(p, list->second, state_.settings.includeBetas, installed);
        // A release not announced before goes to the activity list once.
        if (const auto& offer = out.offers[p.id]) {
            const std::string version = offer->version.ToString();
            const auto seen = state_.seenVersions.find(p.key);
            const auto seenVersion = seen == state_.seenVersions.end() ? std::nullopt : SemVer::Parse(seen->second);
            if (!seenVersion || *seenVersion < offer->version) {
                state_.seenVersions[p.key] = version;
                if (seenVersion) {  // the first check only records where things stand
                    const std::string text = p.name + " " + version + " is out on GTA Hub";
                    state_.AddActivity(now, "release", p.key, text);
                    auto same = std::find_if(fresh.begin(), fresh.end(), [&](const Fresh& f) {
                        return f.repo == RepoKey(p) && f.version == version;
                    });
                    if (same == fresh.end()) {
                        fresh.push_back({RepoKey(p), version, {p.name}});
                    } else {
                        same->names.push_back(p.name);
                    }
                }
            }
        }
    }
    for (const Fresh& f : fresh) {
        // "ViceX for larp and Vodka 1.2.0 is out on GTA Hub".
        const std::string prefix = "ViceX for ";
        std::string names = f.names.front();
        for (std::size_t i = 1; i < f.names.size(); ++i) {
            const std::string& name = f.names[i];
            const bool shared = name.compare(0, prefix.size(), prefix) == 0 && names.compare(0, prefix.size(), prefix) == 0;
            names += (i + 1 == f.names.size() ? " and " : ", ") + (shared ? name.substr(prefix.size()) : name);
        }
        out.newReleases.push_back(names + " " + f.version + " is out on GTA Hub");
    }
    if (out.ok) state_.lastCheck = now;
    return out;
}

std::string Updater::Fetch(const Offer& offer, std::uint64_t limit, const StepProgress& progress, fs::path& file,
                           bool& cancelled, bool& offline) {
    cancelled = false;
    offline = false;
    const fs::path folder = paths_.downloads / (offer.release.tag);
    std::error_code ec;
    fs::create_directories(folder, ec);
    file = folder / fs::u8path(offer.asset.name);

    // The sums first: small, and nothing is worth downloading without them.
    HttpResponse sums;
    for (int attempt = 0; attempt < kAttempts; ++attempt) {
        if (attempt > 0) sleep(1000 * attempt);
        sums = http_.Get(offer.sums.url, kMaxSumsDownload);
        if (sums.status == 200) break;
    }
    if (sums.status != 200) {
        offline = sums.offline;
        return sums.offline ? "No connection to GTA Hub. Check your internet connection and try again."
                            : "Couldn't get the release's checksums from GTA Hub.";
    }
    const auto list = ParseSha256Sums(sums.body);
    const auto expected = list.find(offer.asset.name);
    if (expected == list.end()) return "The release's SHA256SUMS.txt doesn't list " + offer.asset.name + ", so it wasn't installed.";

    // A file already downloaded and whole is used as it is.
    if (fs::exists(file, ec) && FileSha(file) == expected->second) return {};
    fs::remove(file, ec);

    DownloadResult got;
    for (int attempt = 0; attempt < kAttempts; ++attempt) {
        if (attempt > 0) sleep(1500 * attempt);
        got = http_.Download(offer.asset.url, file, limit, [&](std::uint64_t done, std::uint64_t total) {
            return !progress || progress(InstallStep::Downloading, done, total != 0 ? total : offer.asset.size);
        });
        if (got.ok || got.cancelled) break;
    }
    if (got.cancelled) {
        cancelled = true;
        return "Download cancelled.";
    }
    if (!got.ok) {
        offline = got.offline;
        return got.offline ? "The download stopped: no connection to GTA Hub. Try again to pick up where it left off."
                           : "The download didn't finish (" + got.error + "). Try again.";
    }
    if (progress && !progress(InstallStep::Verifying, 0, 0)) {
        cancelled = true;
        return "Cancelled.";
    }
    const auto size = fs::file_size(file, ec);
    if (ec || (offer.asset.size != 0 && size != offer.asset.size)) {
        fs::remove(file, ec);
        return "The download's size doesn't match the release. It was deleted; try again.";
    }
    if (FileSha(file) != expected->second) {
        fs::remove(file, ec);
        return "The download didn't match its checksum, so it was deleted and nothing was installed. Try again; "
               "if it happens again, tell us on Fluxer.";
    }
    return {};
}

EditionResult Updater::InstallEdition(ProductId id, const Offer& offer, const StepProgress& progress, std::int64_t now) {
    EditionResult out;
    const Product& product = ProductById(id);
    fs::path file;
    bool cancelled = false;
    bool offline = false;
    out.error = Fetch(offer, kMaxPayloadDownload, progress, file, cancelled, offline);
    out.cancelled = cancelled;
    out.offline = offline;
    if (!out.error.empty()) {
        if (!cancelled) state_.AddActivity(now, "error", product.key, product.name + ": " + out.error);
        return out;
    }
    Bytes bytes;
    if (!ReadAll(file, bytes, kMaxPayloadDownload)) {
        out.error = "Couldn't read the download back.";
        return out;
    }
    Bytes zip;
    if (offer.legacyExe) {
        out.error = PayloadFromLegacyExe(bytes, zip);
        if (!out.error.empty()) return out;
    } else {
        zip.swap(bytes);
    }
    Payload payload;
    out.error = OpenPayload(zip, payload);
    if (out.error.empty() && !payload.productKey.empty() && !AcceptsPayload(product, payload.productKey)) {
        out.error = "That package is ViceX for " + payload.productKey + ", not for " + product.host.name + ".";
    }
    if (!out.error.empty()) {
        std::error_code ec;
        fs::remove(file, ec);
        state_.AddActivity(now, "error", product.key, product.name + ": " + out.error);
        return out;
    }
    if (progress && !progress(InstallStep::Installing, 0, 0)) {
        out.cancelled = true;
        out.error = "Cancelled.";
        return out;
    }
    const fs::path home = HomeFor(id);
    const InstallInfo before = InspectInstall(home);
    const InstallResult installed = InstallPayload(home, payload, {product.key, offer.version.ToString(), offer.release.tag});
    out.inUse = installed.inUse;
    out.keptUserFiles = installed.keptUserFiles;
    if (!installed.ok) {
        out.error = installed.error;
        state_.AddActivity(now, "error", product.key, product.name + ": " + out.error);
        return out;
    }
    out.ok = true;
    state_.installs[product.key] = home.u8string();
    // A first install takes the other edition's settings, once.
    if (!before.present) {
        for (const Product* other : Editions()) {
            if (other->id == id) continue;
            const InstallInfo theirs = Inspect(other->id);
            if (theirs.present && theirs.hasSettings && CopySettings(theirs.home, home)) {
                state_.AddActivity(now, "migrated", product.key,
                                   product.name + " started with your settings from " + other->name + ".");
                break;
            }
        }
    }
    const std::string verb = before.present ? "Updated " : "Installed ";
    std::string text = verb + product.name + " " + offer.version.ToString();
    if (before.present && !before.versionText.empty()) text += " (was " + before.versionText + ")";
    state_.AddActivity(now, before.present ? "updated" : "installed", product.key, text);
    std::error_code ec;
    fs::remove_all(file.parent_path(), ec);  // the download isn't needed any more
    return out;
}

LauncherDownload Updater::DownloadLauncher(const Offer& offer, const StepProgress& progress) {
    LauncherDownload out;
    bool cancelled = false;
    bool offline = false;
    out.error = Fetch(offer, kMaxLauncherDownload, progress, out.file, cancelled, offline);
    out.cancelled = cancelled;
    if (!out.error.empty()) return out;
    Bytes bytes;
    if (!ReadAll(out.file, bytes, kMaxLauncherDownload)) {
        out.error = "Couldn't read the new launcher back.";
        return out;
    }
    const ExeInfo info = ReadExeInfo(bytes);
    const SemVer& v = offer.version;
    const std::string expected =
        std::to_string(v.major) + "." + std::to_string(v.minor) + "." + std::to_string(v.patch) + ".0";
    if (!info.exe64 || info.fileVersion != expected) {
        std::error_code ec;
        fs::remove(out.file, ec);
        out.error = "The new launcher isn't the version its release says (" + info.fileVersion + "), so it wasn't used.";
        return out;
    }
    Sha256 sha;
    sha.Add(bytes.data(), bytes.size());
    out.sha256 = Sha256::ToHex(sha.Finish());
    out.ok = true;
    return out;
}

}  // namespace vicex::launcher
