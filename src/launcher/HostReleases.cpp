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

}  // namespace

std::optional<SemVer> HostVersionFromText(const std::string& text) {
    // The first word that reads as a version: "LarpCity v1.2.6-rc.1" -> v1.2.6-rc.1.
    std::size_t i = 0;
    while (i < text.size()) {
        while (i < text.size() && text[i] == ' ') ++i;
        std::size_t end = text.find(' ', i);
        if (end == std::string::npos) end = text.size();
        const std::string word = text.substr(i, end - i);
        if (!word.empty() && (std::isdigit(static_cast<unsigned char>(word[0])) || word[0] == 'v' || word[0] == 'V')) {
            if (auto v = SemVer::Parse(word)) return v;
        }
        i = end;
    }
    return std::nullopt;
}

std::optional<HostRelease> NewestHostRelease(const HostInfo& host, const std::string& json, bool includePre,
                                             const std::optional<SemVer>& installed) {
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
        if (other) continue;
        const auto v = SemVer::Parse(r.tag);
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
