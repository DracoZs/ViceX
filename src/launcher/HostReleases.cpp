#include "launcher/HostReleases.h"

#include <cctype>
#include <cstdlib>

#include "launcher/Json.h"

namespace vicex::launcher {

namespace {

std::string Lower(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

bool SafeText(const std::string& s, std::size_t max) {
    if (s.size() > max) return false;
    for (char c : s) {
        if (static_cast<unsigned char>(c) < 0x20) return false;
    }
    return true;
}

// A link the launcher may open: on the host's own release pages, no tricks.
bool OnReleasePage(const HostInfo& host, const std::string& url) {
    const std::string base = host.homePage + "/";
    if (host.homePage.empty() || url.size() <= base.size() || url.compare(0, base.size(), base) != 0) return false;
    for (char c : url) {
        if (c == '\\' || c == ' ' || c == '@' || c == '"' || static_cast<unsigned char>(c) < 0x21) return false;
    }
    return url.find("/../") == std::string::npos && url.size() < 400;
}

// larp builds for each kind of graphics card under its own tags: v1.3.1-rc.4
// (NVIDIA), v1.3.1-amd-rc.4, v1.3.1-arc-rc.4 (Intel Arc), v1.3.1-linux-rc.4;
// older ones v1.2.4-amd, v1.2.3-amd.2. The build's name comes right after
// the version. Returns it ("" for NVIDIA's, which has none) and puts the
// version without it in `plain`: "1.3.1-arc-rc.4" -> "arc", "1.3.1-rc.4".
std::string SplitBuild(std::string text, std::string& plain) {
    if (!text.empty() && (text[0] == 'v' || text[0] == 'V')) text.erase(0, 1);
    plain = text;
    const std::size_t dash = text.find('-');
    if (dash == std::string::npos || text.find('+') < dash) return {};
    const std::string pre = text.substr(dash + 1);
    const std::size_t cut = pre.find_first_of("-.");
    const std::string word = Lower(pre.substr(0, cut));
    static const char* const kBuilds[] = {"amd", "arc", "linux", "macos", "nvidia"};
    bool known = false;
    for (const char* build : kBuilds) known = known || word == build;
    if (!known) return {};
    const std::string core = text.substr(0, dash);
    if (cut == std::string::npos) {
        plain = core;
    } else if (pre[cut] == '-') {
        plain = core + "-" + pre.substr(cut + 1);
    } else {
        plain = core + "+" + pre.substr(cut + 1);  // amd.2: a rebuild, not a pre-release
    }
    return word == "nvidia" ? std::string() : word;
}

// The first word of `text` that reads as a version, and its build.
std::optional<SemVer> FirstVersion(const std::string& text, std::string* build) {
    std::size_t i = 0;
    while (i < text.size()) {
        while (i < text.size() && text[i] == ' ') ++i;
        std::size_t end = text.find(' ', i);
        if (end == std::string::npos) end = text.size();
        const std::string word = text.substr(i, end - i);
        if (!word.empty() && (std::isdigit(static_cast<unsigned char>(word[0])) || word[0] == 'v' || word[0] == 'V')) {
            std::string plain;
            const std::string kind = SplitBuild(word, plain);
            if (auto v = SemVer::Parse(plain)) {
                if (build != nullptr) *build = kind;
                return v;
            }
        }
        i = end;
    }
    return std::nullopt;
}

// The build a release's zip is for: larp-v1.3.0-amd-windows-amd-FULL.zip ->
// "amd", larp-v1.3.0-linux-linux-FULL.zip -> "linux", larp-v1.3.0-windows-FULL.zip
// -> "" (NVIDIA's). Nothing for a file that isn't a build's zip.
std::optional<std::string> ZipBuild(const std::string& fileName) {
    const std::string name = Lower(fileName);
    if (name.size() < 4 || name.compare(name.size() - 4, 4, ".zip") != 0) return std::nullopt;
    if (name.find("windows-amd") != std::string::npos) return std::string("amd");
    if (name.find("windows-arc") != std::string::npos) return std::string("arc");
    if (name.find("linux") != std::string::npos) return std::string("linux");
    if (name.find("macos") != std::string::npos) return std::string("macos");
    if (name.find("windows") != std::string::npos) return std::string();
    return std::nullopt;
}

// Whether a release is for `build`: its tag names that build, or its tag
// names none (NVIDIA's) and one of its zips is for it. larp's stable
// releases carry every build under one tag (v1.3.0: NVIDIA, AMD and Linux).
bool ForBuild(const Json& release, const std::string& tagBuild, const std::string& build) {
    if (tagBuild == build) return true;
    if (!tagBuild.empty()) return false;  // the tag names another build
    for (const Json& asset : release.Get("assets").Items()) {
        const auto zip = ZipBuild(asset.Get("name").AsString());
        if (zip && *zip == build) return true;
    }
    return false;
}

}  // namespace

std::optional<SemVer> HostVersionFromText(const std::string& text) {
    // "LarpCity v1.2.6-rc.1" -> 1.2.6-rc.1; "LarpCity v1.3.1-arc-rc.4" -> 1.3.1-rc.4.
    return FirstVersion(text, nullptr);
}

std::string HostBuildFromText(const std::string& text) {
    std::string build;
    if (!FirstVersion(text, &build)) return {};
    if (!build.empty()) return build;
    // A stable release's build is named only in words after the version:
    // "LarpCity v1.3.0 - Windows AMD (FULL)", "... - Windows Intel Arc".
    std::string word;
    for (std::size_t i = 0; i <= text.size(); ++i) {
        const char c = i < text.size() ? text[i] : ' ';
        if (std::isalnum(static_cast<unsigned char>(c))) {
            word += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            continue;
        }
        if (word == "amd" || word == "radeon") return "amd";
        if (word == "arc") return "arc";
        if (word == "linux" || word == "proton") return "linux";
        word.clear();
    }
    return {};
}

std::optional<HostRelease> NewestHostRelease(const HostInfo& host, const std::string& json, bool includePre,
                                             const std::optional<SemVer>& installed, const std::string& build) {
    const auto parsed = ParseJson(json);
    if (!parsed || !parsed->IsArray()) return std::nullopt;
    const bool pre = includePre || (installed && installed->IsPreRelease());
    std::optional<HostRelease> best;
    for (const Json& item : parsed->Items()) {
        if (!item.IsObject() || item.Get("draft").AsBool(false)) continue;
        HostRelease r;
        r.tag = item.Get("tag_name").AsString();
        r.name = item.Get("name").AsString();
        r.prerelease = item.Get("prerelease").AsBool(false);
        r.publishedAt = item.Get("published_at").AsString();
        r.pageUrl = item.Get("html_url").AsString();
        if (r.tag.empty() || !SafeText(r.tag, 80) || !SafeText(r.name, 200) || !SafeText(r.publishedAt, 40)) continue;
        const std::string tag = Lower(r.tag);
        bool other = false;
        for (const std::string& skip : host.skipTags) {
            if (tag.find(skip) != std::string::npos) other = true;
        }
        // Test builds (v1.3.1-rc.3-test1) are for whoever asked for them.
        if (other || tag.find("-test") != std::string::npos) continue;
        // Only the build this PC runs: an Intel Arc larp isn't behind NVIDIA's.
        std::string plain;
        if (!ForBuild(item, SplitBuild(r.tag, plain), build)) continue;
        const auto v = SemVer::Parse(plain);
        if (!v) continue;
        r.version = *v;
        if ((r.prerelease || v->IsPreRelease()) && !pre) continue;
        if (!OnReleasePage(host, r.pageUrl)) r.pageUrl.clear();
        if (!best || best->version < r.version) best = r;
    }
    return best;
}

std::string HostReleasesUrl(const HostInfo& host) {
    if (host.releasesApi.empty()) return {};
#ifdef VICEX_TEST_ENDPOINTS
    // Test builds only: a local stand-in, e.g. http://127.0.0.1:8765/hosts
#ifdef _MSC_VER
    char* base = nullptr;
    std::size_t length = 0;
    std::string out;
    if (_dupenv_s(&base, &length, "VICEX_TEST_HOSTS") == 0 && base != nullptr) out = base;
    std::free(base);
    if (!out.empty()) return out + "/" + host.name + ".json";
    // Pointed at a stand-in GTA Hub without a stand-in host list: no host
    // check, so a test never reaches the internet.
    char* hub = nullptr;
    const bool standIn = _dupenv_s(&hub, &length, "VICEX_TEST_GTAHUB") == 0 && hub != nullptr && *hub != '\0';
    std::free(hub);
    if (standIn) return {};
#endif
#endif
    return host.releasesApi;
}

}  // namespace vicex::launcher
