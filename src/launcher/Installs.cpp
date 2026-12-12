#include "launcher/Installs.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <fstream>
#include <map>
#include <set>
#include <sstream>

#include "launcher/Json.h"
#include "launcher/PeFile.h"
#include "launcher/Sha256.h"

namespace vicex::launcher {

namespace fs = std::filesystem;

namespace {

constexpr std::uint32_t kRcData = 10;
constexpr std::uint32_t kPayloadResource = 202;  // IDR_PAYLOAD in older launchers

std::string Lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::string Slashes(std::string s) {
    std::replace(s.begin(), s.end(), '\\', '/');
    return s;
}

bool ReadFile(const fs::path& file, std::string& out, std::uint64_t limit = 64ull * 1024ull * 1024ull) {
    std::error_code ec;
    const auto size = fs::file_size(file, ec);
    if (ec || size > limit) return false;
    std::ifstream in(file, std::ios::binary);
    if (!in) return false;
    out.assign(static_cast<std::size_t>(size), '\0');
    in.read(out.data(), static_cast<std::streamsize>(size));
    return static_cast<std::uint64_t>(in.gcount()) == size;
}

bool WriteFile(const fs::path& file, const void* data, std::size_t size) {
    std::error_code ec;
    fs::create_directories(file.parent_path(), ec);
    std::ofstream out(file, std::ios::binary | std::ios::trunc);
    if (!out) return false;
    out.write(static_cast<const char*>(data), static_cast<std::streamsize>(size));
    out.close();
    return !out.fail();
}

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

// Player files kept whatever the old version's list says.
bool AlwaysKeep(const std::string& relative) {
    const std::string name = Lower(fs::path(relative).filename().u8string());
    return name == "settings.ini" || name == "settings.ini.bak" || name == "vicex.log";
}

fs::path Sibling(const fs::path& home, const char* suffix) {
    fs::path p = home;
    p += suffix;
    return p;
}

// The payload files the current folder came with: the manifest's list, or
// for an older folder, its vicex\SHA256SUMS.txt.
std::set<std::string> OldPayloadFiles(const fs::path& home) {
    std::set<std::string> files;
    std::string text;
    if (ReadFile(home / kInstallManifest, text, 4u * 1024u * 1024u)) {
        if (const auto json = ParseJson(text)) {
            for (const Json& f : json->Get("files").Items()) files.insert(Lower(Slashes(f.AsString())));
        }
    }
    if (files.empty() && ReadFile(home / "vicex" / "SHA256SUMS.txt", text, 4u * 1024u * 1024u)) {
        for (const auto& [name, hex] : ParseSha256Sums(text)) files.insert(Lower(Slashes(name)));
    }
    files.insert("vicex/sha256sums.txt");
    files.insert(Lower(kInstallManifest));
    return files;
}

std::string CoreVersion(const fs::path& home) {
    // Older cores keep their name and version side by side: "ViceX", zero
    // padding, then "1.0.3-beta.4".
    std::string core;
    if (!ReadFile(home / "vicex" / "vicex_core.dll", core)) return {};
    const std::string key("ViceX\0", 6);
    std::size_t at = 0;
    while ((at = core.find(key, at)) != std::string::npos) {
        std::size_t i = at + key.size();
        while (i < core.size() && core[i] == '\0' && i < at + 32) ++i;
        std::string text;
        while (i < core.size() && core[i] != '\0' && text.size() < 40) text += core[i++];
        if (SemVer::Parse(text)) return text;
        at += key.size();
    }
    return {};
}

}  // namespace

std::optional<std::string> VersionFromLog(const fs::path& home) {
    std::string log;
    if (!ReadFile(home / "vicex" / "vicex.log", log, 32ull * 1024ull * 1024ull)) return std::nullopt;
    const std::string mark = "  ViceX ";
    const std::string tail = " started";
    std::optional<std::string> last;
    std::istringstream lines(log);
    std::string line;
    while (std::getline(lines, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const std::size_t at = line.find(mark);
        const std::size_t end = line.find(tail);
        if (at == std::string::npos || end == std::string::npos || end <= at + mark.size()) continue;
        const std::string version = line.substr(at + mark.size(), end - at - mark.size());
        if (SemVer::Parse(version)) last = version;
    }
    return last;
}

std::string GuessEdition(const fs::path& home, std::string& why) {
    std::string log;
    if (ReadFile(home / "vicex" / "vicex.log", log, 32ull * 1024ull * 1024ull)) {
        // The host whose "loader in <exe>" line comes last.
        struct Seen {
            const char* mark;
            const char* key;
            const char* why;
        };
        static const Seen kHosts[] = {{"loader in darner.exe", "darner", "ViceX last ran in darner"},
                                      {"loader in larp.exe", "larp", "ViceX last ran in larp"},
                                      {"loader in vodka.exe", "vodka", "ViceX last ran in Vodka"}};
        const Seen* last = nullptr;
        std::size_t lastAt = 0;
        for (const Seen& host : kHosts) {
            const std::size_t at = log.rfind(host.mark);
            if (at != std::string::npos && (last == nullptr || at > lastAt)) {
                last = &host;
                lastAt = at;
            }
        }
        if (last != nullptr) {
            why = last->why;
            return last->key;
        }
    }
    std::string version = VersionFromLog(home).value_or(CoreVersion(home));
    if (const auto v = SemVer::Parse(version)) {
        if (v->major == 1 && v->minor == 0 && v->patch == 3 && v->IsPreRelease()) {
            why = "1.0.3 betas were made for larp";
            return "larp";
        }
    }
    why = "an older ViceX for darner";
    return "darner";
}

InstallInfo InspectInstall(const fs::path& home) {
    InstallInfo info;
    info.home = home;
    std::error_code ec;
    info.present = fs::is_regular_file(home / "vicex.dll", ec) && fs::is_regular_file(home / "vicex" / "vicex_core.dll", ec);
    info.hasSettings = fs::is_regular_file(home / "vicex" / "settings.ini", ec);
    info.hasBackup = fs::is_regular_file(Sibling(home, ".previous") / "vicex.dll", ec);
    if (!info.present) return info;
    std::string text;
    if (ReadFile(home / kInstallManifest, text, 4u * 1024u * 1024u)) {
        if (const auto json = ParseJson(text)) {
            info.hasManifest = true;
            info.productKey = json->Get("product").AsString();
            info.versionText = json->Get("version").AsString();
            info.howKnown = "manifest";
        }
    }
    if (info.versionText.empty()) {
        if (const auto logged = VersionFromLog(home)) {
            info.versionText = *logged;
            info.howKnown = "log";
        } else {
            info.versionText = CoreVersion(home);
            info.howKnown = info.versionText.empty() ? "unknown" : "core";
        }
    }
    info.version = SemVer::Parse(info.versionText);
    if (info.productKey.empty()) {
        std::string why;
        info.productKey = GuessEdition(home, why);
    }
    return info;
}

std::string OpenPayload(const Bytes& zip, Payload& out) {
    out = Payload{};
    switch (ExtractZipAll(zip, out.files)) {
        case ZipAllResult::Ok: break;
        case ZipAllResult::NotAZip: return "The download isn't a ViceX package.";
        case ZipAllResult::Damaged: return "The download is damaged: its files don't pass their checks.";
        case ZipAllResult::BadPath: return "The package has unsafe file names, so it wasn't installed.";
        case ZipAllResult::TooBig:
        case ZipAllResult::TooMany: return "The package is bigger than any ViceX release, so it wasn't installed.";
    }
    std::map<std::string, const ZipEntry*> byPath;
    for (const ZipEntry& f : out.files) {
        const std::string key = Lower(Slashes(f.path));
        if (key == Lower(kInstallManifest)) return "The package carries a file the launcher writes itself.";
        byPath[key] = &f;
    }
    if (byPath.count("vicex.dll") == 0 || byPath.count("vicex/vicex_core.dll") == 0) {
        return "The package doesn't have ViceX's loader and trainer.";
    }
    const auto sumsFile = byPath.find("vicex/sha256sums.txt");
    if (sumsFile == byPath.end()) return "The package has no list of its files' checksums.";
    const std::string sumsText(sumsFile->second->data.begin(), sumsFile->second->data.end());
    const auto sums = ParseSha256Sums(sumsText);
    if (sums.empty()) return "The package's checksum list is empty or damaged.";
    bool listsLoader = false;
    bool listsCore = false;
    for (const auto& [name, hex] : sums) {
        const std::string key = Lower(Slashes(name));
        const auto found = byPath.find(key);
        if (found == byPath.end()) return "The package lacks " + name + ", which its own list names.";
        if (Sha256::Hex(found->second->data) != hex) return "The package's " + name + " doesn't match its checksum.";
        listsLoader = listsLoader || key == "vicex.dll";
        listsCore = listsCore || key == "vicex/vicex_core.dll";
    }
    if (!listsLoader || !listsCore) return "The package's checksum list leaves out the loader or the trainer.";
    const auto build = byPath.find("vicex/build.json");
    if (build != byPath.end()) {
        const std::string text(build->second->data.begin(), build->second->data.end());
        if (const auto json = ParseJson(text)) {
            out.productKey = json->Get("product").AsString();
            out.version = json->Get("version").AsString();
        }
    }
    return {};
}

std::string PayloadFromLegacyExe(const Bytes& exe, Bytes& zip) {
    if (!ReadExeInfo(exe).exe64) return "The download isn't a 64-bit Windows program.";
    if (!FindPeResource(exe, kRcData, kPayloadResource, zip)) return "The download doesn't carry ViceX's files.";
    return {};
}

void CleanUpInterrupted(const fs::path& home) {
    std::error_code ec;
    const fs::path staging = Sibling(home, ".new");
    // Only a folder this launcher made: it carries the marker file.
    if (fs::is_regular_file(staging / ".vicex-staging", ec)) fs::remove_all(staging, ec);
}

InstallResult InstallPayload(const fs::path& home, const Payload& payload, const InstallRequest& request) {
    InstallResult result;
    std::error_code ec;
    const fs::path staging = Sibling(home, ".new");
    const fs::path previous = Sibling(home, ".previous");
    CleanUpInterrupted(home);
    if (fs::exists(staging, ec)) {
        result.error = "There's a folder in the way: " + staging.u8string() + ". Move it elsewhere and try again.";
        return result;
    }
    auto fail = [&](const std::string& why) {
        fs::remove_all(staging, ec);
        result.error = why;
        return result;
    };

    // 1. The new version, beside the current one.
    if (!fs::create_directories(staging, ec) || !WriteFile(staging / ".vicex-staging", "", 0)) {
        return fail("ViceX couldn't create " + staging.u8string() + ". Check that your user folder isn't read-only.");
    }
    std::vector<std::string> written;
    for (const ZipEntry& f : payload.files) {
        if (!WriteFile(staging / fs::u8path(f.path), f.data.data(), f.data.size())) {
            return fail("ViceX couldn't write " + f.path + ". Check that antivirus software isn't blocking it.");
        }
        written.push_back(Slashes(f.path));
    }

    // 2. The player's own files.
    const bool hadHome = fs::is_directory(home, ec);
    if (hadHome) {
        const std::set<std::string> oldPayload = OldPayloadFiles(home);
        std::set<std::string> newPayload;
        for (const std::string& w : written) newPayload.insert(Lower(w));
        for (auto it = fs::recursive_directory_iterator(home, ec); !ec && it != fs::recursive_directory_iterator();
             it.increment(ec)) {
            if (!it->is_regular_file(ec)) continue;
            const std::string relative = Slashes(fs::relative(it->path(), home, ec).u8string());
            if (ec || relative.empty()) continue;
            const std::string key = Lower(relative);
            const bool userFile = oldPayload.count(key) == 0 && newPayload.count(key) == 0;
            if (!userFile && !AlwaysKeep(relative)) continue;
            if (key == Lower(kInstallManifest) || key == ".vicex-staging") continue;
            const fs::path target = staging / fs::u8path(relative);
            fs::create_directories(target.parent_path(), ec);
            if (!fs::copy_file(it->path(), target, fs::copy_options::overwrite_existing, ec)) {
                return fail("ViceX couldn't keep your file " + relative + ", so nothing was changed.");
            }
            ++result.keptUserFiles;
        }
        if (ec) return fail("ViceX couldn't read the current folder " + home.u8string() + ", so nothing was changed.");
    }

    // 3. The manifest, then every payload file read back from disk.
    Json manifest = Json::Object();
    manifest.Set("product", Json::String(request.productKey));
    manifest.Set("version", Json::String(request.version));
    manifest.Set("tag", Json::String(request.releaseTag));
    manifest.Set("installedAt", Json::Number(static_cast<double>(
                                    std::chrono::duration_cast<std::chrono::seconds>(
                                        std::chrono::system_clock::now().time_since_epoch())
                                        .count())));
    Json files = Json::Array();
    for (const std::string& w : written) files.Push(Json::String(w));
    manifest.Set("files", files);
    const std::string manifestText = manifest.Dump();
    if (!WriteFile(staging / kInstallManifest, manifestText.data(), manifestText.size())) {
        return fail("ViceX couldn't write its install record.");
    }
    for (const ZipEntry& f : payload.files) {
        if (FileSha(staging / fs::u8path(f.path)) != Sha256::Hex(f.data)) {
            return fail("A file didn't read back as written (" + f.path + "). Check your disk and antivirus.");
        }
    }
    fs::remove(staging / ".vicex-staging", ec);

    // 4. The swap. Renaming fails while the game has the folder's vicex.dll
    // loaded, which is the right answer: nothing changes until it's closed.
    if (hadHome) {
        if (fs::exists(previous, ec)) {
            fs::remove_all(previous, ec);
            if (ec) return fail("ViceX couldn't clear the old backup " + previous.u8string() + ".");
        }
        fs::rename(home, previous, ec);
        if (ec) {
            result.inUse = true;
            return fail("ViceX is in use: close the game (and anything using " + home.u8string() +
                        "), then update again.");
        }
    }
    fs::rename(staging, home, ec);
    if (ec) {
        std::error_code back;
        if (hadHome) fs::rename(previous, home, back);
        return fail("ViceX couldn't put the new version in place; the current one was kept.");
    }

    // The new folder, checked where it'll run from.
    if (FileSha(home / "vicex.dll").empty() || FileSha(home / "vicex" / "vicex_core.dll").empty()) {
        std::error_code back;
        fs::rename(home, Sibling(home, ".failed"), back);
        if (hadHome) fs::rename(previous, home, back);
        result.error = "The new version didn't check out in place, so the previous one was put back.";
        return result;
    }
    result.ok = true;
    return result;
}

std::string RestorePrevious(const fs::path& home) {
    std::error_code ec;
    const fs::path previous = Sibling(home, ".previous");
    const fs::path aside = Sibling(home, ".rolledback");
    if (!fs::is_regular_file(previous / "vicex.dll", ec)) return "There's no previous version to go back to.";
    fs::remove_all(aside, ec);
    if (fs::exists(home, ec)) {
        fs::rename(home, aside, ec);
        if (ec) return "ViceX is in use: close the game, then try again.";
    }
    fs::rename(previous, home, ec);
    if (ec) {
        std::error_code back;
        fs::rename(aside, home, back);
        return "ViceX couldn't put the previous version back; nothing was changed.";
    }
    // The player's newest settings and log come along.
    for (const char* name : {"settings.ini", "vicex.log"}) {
        const fs::path from = aside / "vicex" / name;
        if (fs::is_regular_file(from, ec)) {
            fs::copy_file(from, home / "vicex" / name, fs::copy_options::overwrite_existing, ec);
        }
    }
    return {};
}

bool CopySettings(const fs::path& from, const fs::path& to) {
    std::error_code ec;
    const fs::path source = from / "vicex" / "settings.ini";
    const fs::path target = to / "vicex" / "settings.ini";
    if (!fs::is_regular_file(source, ec) || fs::exists(target, ec)) return false;
    fs::create_directories(target.parent_path(), ec);
    return fs::copy_file(source, target, ec) && !ec;
}

}  // namespace vicex::launcher
