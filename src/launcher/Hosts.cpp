#include "launcher/Hosts.h"

#include <algorithm>
#include <cctype>
#include <deque>
#include <fstream>

#include "launcher/HostReleases.h"
#include "launcher/Json.h"
#include "launcher/PeFile.h"

namespace vicex::launcher {

namespace fs = std::filesystem;

namespace {

std::string Lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

bool HasExe(const HostInfo& host, const fs::path& folder) {
    std::error_code ec;
    for (const std::string& exe : host.exeNames) {
        for (const fs::path& place : {folder / exe, folder / "bin" / exe, folder / "target" / "release" / exe}) {
            if (fs::is_regular_file(place, ec)) return true;
        }
    }
    return false;
}

// The host exe right beside the game's own (darner's releases), which
// starts the game by itself; empty when the folder isn't laid out so.
fs::path ExeBesideGame(const HostInfo& host, const fs::path& folder) {
    std::error_code ec;
    if (host.gameExe.empty() || !fs::is_regular_file(folder / host.gameExe, ec)) return {};
    for (const std::string& exe : host.exeNames) {
        if (fs::is_regular_file(folder / exe, ec)) return folder / exe;
    }
    return {};
}

// The host's exe beside its own launcher (VODKA): empty when not so.
fs::path ExeBesideLauncher(const HostInfo& host, const fs::path& folder) {
    std::error_code ec;
    if (host.launcherExe.empty() || !fs::is_regular_file(folder / host.launcherExe, ec)) return {};
    for (const std::string& exe : host.exeNames) {
        if (fs::is_regular_file(folder / exe, ec)) return folder / exe;
    }
    return {};
}

bool ReadSmallFile(const fs::path& file, std::string& out, std::uintmax_t limit) {
    std::error_code ec;
    const auto size = fs::file_size(file, ec);
    if (ec || size > limit) return false;
    std::ifstream in(file, std::ios::binary);
    if (!in) return false;
    out.assign(static_cast<std::size_t>(size), '\0');
    in.read(out.data(), static_cast<std::streamsize>(size));
    return static_cast<std::uintmax_t>(in.gcount()) == size;
}

// "Vodka v0.6.0" from the version resource of the host's versionExe
// (0.6.0.0: a fourth part of 0 is left out). Empty when there is none.
std::string VersionFromExe(const HostInfo& host, const fs::path& folder) {
    if (host.versionExe.empty()) return {};
    std::string bytes;
    if (!ReadSmallFile(folder / host.versionExe, bytes, 256ull * 1024ull * 1024ull)) return {};
    const ExeInfo info = ReadExeInfo(Bytes(bytes.begin(), bytes.end()));
    std::string v = info.fileVersion;
    if (v.empty()) return {};
    if (v.size() > 2 && v.compare(v.size() - 2, 2, ".0") == 0 && std::count(v.begin(), v.end(), '.') == 3) {
        v.resize(v.size() - 2);
    }
    return (host.versionName.empty() ? host.name : host.versionName) + " v" + v;
}

// The first line of the host's version file, "LarpCity v1.2.5-rc.1 - Windows
// NVIDIA (UPDATE) - PRE-RELEASE": the name and version in `version`, the
// build ("amd", "arc", "linux"; "" for NVIDIA's) in `build`.
void ReadVersion(const HostInfo& host, const fs::path& folder, std::string& version, std::string& build) {
    version.clear();
    build.clear();
    if (host.versionFile.empty()) {
        version = VersionFromExe(host, folder);
        return;
    }
    std::ifstream in(folder / host.versionFile);
    std::string line;
    if (!std::getline(in, line)) return;
    if (!line.empty() && line.back() == '\r') line.pop_back();
    if (line.size() > 200) line.resize(200);
    for (char c : line) {
        if (static_cast<unsigned char>(c) < 0x20) return;
    }
    build = HostBuildFromText(line);
    const std::size_t dash = line.find(" - ");
    if (dash != std::string::npos) line.resize(dash);
    if (line.size() > 60) line.resize(60);
    version = line;
}

}  // namespace

bool IsHostFolder(const HostInfo& host, const fs::path& folder) {
    std::error_code ec;
    if (!fs::is_directory(folder, ec)) return false;
    if (!ExeBesideGame(host, folder).empty()) return true;
    if (!ExeBesideLauncher(host, folder).empty()) return true;
    if (host.startScripts.empty()) return false;
    bool script = false;
    for (const std::string& name : host.startScripts) {
        if (fs::is_regular_file(folder / name, ec)) script = true;
    }
    if (!script) return false;
    // darner from source has no exe until it's built; its script is enough.
    return HasExe(host, folder) ||
           (!host.sourceScript.empty() && fs::is_regular_file(folder / host.sourceScript, ec));
}

fs::path HostFolderFromExe(const HostInfo& host, const fs::path& exe) {
    fs::path folder = exe.parent_path();
    for (int up = 0; up < 4 && !folder.empty(); ++up) {
        if (IsHostFolder(host, folder)) return folder;
        const fs::path parent = folder.parent_path();
        if (parent == folder) break;
        folder = parent;
    }
    return {};
}

HostInstall DescribeHost(const HostInfo& host, const fs::path& folder, const std::string& preferredScript) {
    HostInstall h;
    if (!IsHostFolder(host, folder)) return h;
    h.found = true;
    h.folder = folder;
    std::error_code ec;
    std::vector<std::string> order = host.startScripts;
    if (!preferredScript.empty()) {
        const auto it = std::find(order.begin(), order.end(), preferredScript);
        if (it != order.end()) std::rotate(order.begin(), it, it + 1);
    }
    for (const std::string& name : order) {
        if (fs::is_regular_file(folder / name, ec)) {
            h.startScript = folder / name;
            break;
        }
    }
    // No script: the exe beside the game's starts it (darner's releases), or
    // the host's own launcher does (VODKA: the player presses Play there).
    if (h.startScript.empty()) h.startScript = ExeBesideGame(host, folder);
    if (h.startScript.empty() && !ExeBesideLauncher(host, folder).empty()) h.startScript = folder / host.launcherExe;
    ReadVersion(host, folder, h.version, h.build);
    return h;
}

std::vector<fs::path> HostDataDirs(const HostInfo& host, const fs::path& folder, const fs::path& localAppData,
                                   const fs::path& roamingAppData) {
    std::vector<fs::path> dirs;
    auto add = [&dirs](const fs::path& dir) {
        if (!dir.empty() && dir.is_absolute() && std::find(dirs.begin(), dirs.end(), dir) == dirs.end()) dirs.push_back(dir);
    };
    const fs::path roaming =
        host.roamingDataDir.empty() || roamingAppData.empty() ? fs::path() : roamingAppData / fs::u8path(host.roamingDataDir);
    if (!host.configFile.empty()) {
        // The launcher's settings beside it (a portable folder) win over the
        // ones under %APPDATA%, as VODKA's launcher reads them.
        for (const fs::path& base : {folder, roaming}) {
            if (base.empty()) continue;
            std::string text;
            if (!ReadSmallFile(base / fs::u8path(host.configFile), text, 4u * 1024u * 1024u)) continue;
            const auto json = ParseJson(text);
            if (!json) continue;
            const Json& paths = json->Get("paths");
            const std::string data = paths.Get("dataDir").AsString();
            const std::string game = paths.Get("gameDir").AsString();
            if (!data.empty()) add(fs::u8path(data));
            if (!game.empty()) add(fs::u8path(game) / "data");
            break;
        }
    }
    if (!folder.empty()) add(folder / "data");
    if (!localAppData.empty()) add(localAppData / fs::u8path(host.localDataDir.empty() ? Lower(host.name) : host.localDataDir) / "data");
    if (!roaming.empty()) add(roaming / "data");
    return dirs;
}

std::vector<fs::path> HostCrashLogs(const HostInfo& host, const fs::path& folder, const fs::path& localAppData,
                                    const fs::path& roamingAppData) {
    std::vector<std::pair<fs::file_time_type, fs::path>> found;
    for (const fs::path& dir : HostDataDirs(host, folder, localAppData, roamingAppData)) {
        std::error_code error;
        const fs::path file = dir / "7952987A" / "crashes.log";  // GTA VI's title id
        if (!fs::is_regular_file(file, error)) continue;
        const auto when = fs::last_write_time(file, error);
        if (!error) found.emplace_back(when, file);
    }
    std::sort(found.begin(), found.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::vector<fs::path> out;
    for (auto& f : found) {
        if (std::find(out.begin(), out.end(), f.second) == out.end()) out.push_back(std::move(f.second));
    }
    return out;
}

std::string LastCrashReport(const std::string& text, std::size_t maxLines) {
    // The file isn't always in order (a report can sit before older ones),
    // so the newest is the one with the largest unix time.
    const std::string mark = "unix time ";
    std::size_t at = std::string::npos;
    unsigned long long newest = 0;
    for (std::size_t from = 0;;) {
        const std::size_t next = text.find(mark, from);
        if (next == std::string::npos) break;
        from = next + mark.size();
        if (next != 0 && text[next - 1] != '\n') continue;
        unsigned long long when = 0;
        for (std::size_t i = from; i < text.size() && i < from + 19 && text[i] >= '0' && text[i] <= '9'; ++i) {
            when = when * 10 + static_cast<unsigned>(text[i] - '0');
        }
        if (at == std::string::npos || when >= newest) {
            at = next;
            newest = when;
        }
    }
    if (at == std::string::npos) return {};
    std::string out;
    std::size_t lines = 0;
    for (std::size_t start = at; start < text.size() && lines < maxLines;) {
        if (start != at && text.compare(start, mark.size(), mark) == 0) break;  // the next report
        std::size_t end = text.find('\n', start);
        if (end == std::string::npos) end = text.size();
        std::string line = text.substr(start, end - start);
        start = end + 1;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line.find("title said:") != std::string::npos) continue;  // the game's upload chatter
        if (line.size() > 300) line.resize(300);
        out += line + "\r\n";
        ++lines;
    }
    return out;
}

HostInstall SearchHost(const HostInfo& host, const std::vector<fs::path>& roots, int depth, int budget) {
    std::deque<std::pair<fs::path, int>> queue;
    for (const fs::path& root : roots) {
        std::error_code ec;
        if (!root.empty() && fs::is_directory(root, ec)) queue.emplace_back(root, 0);
    }
    const std::string want = Lower(host.name);
    int visited = 0;
    while (!queue.empty() && visited < budget) {
        auto [folder, level] = queue.front();
        queue.pop_front();
        ++visited;
        if (IsHostFolder(host, folder)) {
            HostInstall h = DescribeHost(host, folder);
            h.how = "found on this PC";
            return h;
        }
        if (level >= depth) continue;
        std::error_code ec;
        std::vector<fs::path> children;
        for (auto it = fs::directory_iterator(folder, fs::directory_options::skip_permission_denied, ec);
             !ec && it != fs::directory_iterator(); it.increment(ec)) {
            std::error_code e2;
            if (!it->is_directory(e2) || it->is_symlink(e2)) continue;
            const std::string name = Lower(it->path().filename().u8string());
            // Skip what can't hold a host and is slow to walk.
            if (name.empty() || name[0] == '.' || name == "node_modules" || name == "windows" ||
                name == "$recycle.bin" || name == "appdata" || name == "cache" || name == "target" ||
                name == "shader-cache" || name == "programdata") {
                continue;
            }
            children.push_back(it->path());
        }
        // Folders named like the host first.
        std::stable_sort(children.begin(), children.end(), [&](const fs::path& a, const fs::path& b) {
            const bool am = Lower(a.filename().u8string()).find(want) != std::string::npos;
            const bool bm = Lower(b.filename().u8string()).find(want) != std::string::npos;
            return am && !bm;
        });
        for (const fs::path& child : children) queue.emplace_back(child, level + 1);
    }
    return {};
}

}  // namespace vicex::launcher
