#include "launcher/Hosts.h"

#include <algorithm>
#include <cctype>
#include <deque>
#include <fstream>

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

std::string ReadVersion(const HostInfo& host, const fs::path& folder) {
    if (host.versionFile.empty()) return {};
    std::ifstream in(folder / host.versionFile);
    std::string line;
    if (!std::getline(in, line)) return {};
    if (!line.empty() && line.back() == '\r') line.pop_back();
    // "LarpCity v1.2.5-rc.1 - Windows NVIDIA (UPDATE) - PRE-RELEASE": the name and version.
    const std::size_t dash = line.find(" - ");
    if (dash != std::string::npos) line.resize(dash);
    if (line.size() > 60) line.resize(60);
    for (char c : line) {
        if (static_cast<unsigned char>(c) < 0x20) return {};
    }
    return line;
}

}  // namespace

bool IsHostFolder(const HostInfo& host, const fs::path& folder) {
    std::error_code ec;
    if (host.startScripts.empty() || !fs::is_directory(folder, ec)) return false;
    bool script = false;
    for (const std::string& name : host.startScripts) {
        if (fs::is_regular_file(folder / name, ec)) script = true;
    }
    if (!script) return false;
    // darner from source has no exe until it's built; its script is enough.
    return HasExe(host, folder) || host.versionFile.empty();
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
    h.version = ReadVersion(host, folder);
    return h;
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
