#include "launcher/Releases.h"

#include <cctype>

#include "launcher/Json.h"

namespace vicex::launcher {

namespace {

bool SafeName(const std::string& name) {
    if (name.empty() || name.size() > 200 || name == "." || name == "..") return false;
    for (char c : name) {
        const auto u = static_cast<unsigned char>(c);
        if (u < 0x20 || c == '/' || c == '\\' || c == ':' || c == '*' || c == '?' || c == '"' || c == '<' ||
            c == '>' || c == '|') {
            return false;
        }
    }
    return true;
}

bool ParseOne(const Json& item, Release& out) {
    if (!item.IsObject()) return false;
    if (item.Get("draft").AsBool(false)) return false;  // not public yet
    out.tag = item.Get("tag_name").AsString();
    if (out.tag.empty() || out.tag.size() > 100) return false;
    out.name = item.Get("name").AsString();
    out.body = item.Get("body").AsString();
    if (out.body.size() > 200000) out.body.resize(200000);
    out.prerelease = item.Get("prerelease").AsBool(false);
    out.publishedAt = item.Get("published_at").AsString();
    out.pageUrl = item.Get("html_url").AsString();
    if (!out.pageUrl.empty() && !IsTrustedReleaseUrl(out.pageUrl)) out.pageUrl.clear();
    const Json& assets = item.Get("assets");
    if (!assets.IsArray()) return false;
    for (const Json& a : assets.Items()) {
        ReleaseAsset asset;
        asset.name = a.Get("name").AsString();
        const double size = a.Get("size").AsNumber(-1.0);
        asset.url = a.Get("browser_download_url").AsString();
        // An asset that fails a check is left out; the release may still be
        // usable through another one.
        if (!SafeName(asset.name) || size < 0 || size > 1e10 || !IsTrustedReleaseUrl(asset.url)) continue;
        asset.size = static_cast<std::uint64_t>(size);
        out.assets.push_back(asset);
    }
    return true;
}

const ReleaseAsset* FindAsset(const Release& r, const std::string& name) {
    for (const ReleaseAsset& a : r.assets) {
        if (a.name == name) return &a;
    }
    return nullptr;
}

}  // namespace

std::optional<std::vector<Release>> ParseReleases(const std::string& json, int* skipped) {
    const std::optional<Json> parsed = ParseJson(json);
    if (!parsed || !parsed->IsArray()) return std::nullopt;
    std::vector<Release> list;
    int bad = 0;
    for (const Json& item : parsed->Items()) {
        Release r;
        if (ParseOne(item, r)) {
            list.push_back(std::move(r));
        } else {
            ++bad;
        }
    }
    if (skipped != nullptr) *skipped = bad;
    return list;
}

std::optional<Offer> PickOffer(const Product& product, const std::vector<Release>& releases, bool includePre,
                               const std::optional<SemVer>& installed) {
    const bool onPre = installed && installed->IsPreRelease();
    std::optional<Offer> best;
    for (const Release& r : releases) {
        const std::optional<SemVer> v = VersionFromTag(r.tag, product.tagPrefix);
        if (!v) continue;
        // A "-beta" tag published as a release is still a pre-release.
        const bool pre = r.prerelease || v->IsPreRelease();
        if (pre && !includePre && !onPre) continue;
        const ReleaseAsset* sums = FindAsset(r, "SHA256SUMS.txt");
        if (sums == nullptr || sums->size == 0 || sums->size > kMaxSumsDownload) continue;
        const std::string version = v->ToString();
        const ReleaseAsset* asset = nullptr;
        bool legacy = false;
        for (const std::string& pattern : product.assetPatterns) {
            asset = FindAsset(r, AssetName(pattern, version));
            if (asset != nullptr) {
                legacy = pattern.size() > 4 && pattern.compare(pattern.size() - 4, 4, ".exe") == 0 &&
                         product.id != ProductId::Launcher;
                break;
            }
        }
        if (asset == nullptr) continue;
        const std::uint64_t limit = product.id == ProductId::Launcher ? kMaxLauncherDownload : kMaxPayloadDownload;
        if (asset->size == 0 || asset->size > limit) continue;
        if (best && !(best->version < *v)) continue;
        Offer offer;
        offer.release = r;
        offer.version = *v;
        offer.asset = *asset;
        offer.sums = *sums;
        offer.legacyExe = legacy;
        best = offer;
    }
    return best;
}

std::string NotesToText(const std::string& markdown, std::size_t maxChars) {
    std::string out;
    std::size_t start = 0;
    bool lastBlank = true;
    while (start <= markdown.size()) {
        std::size_t end = markdown.find('\n', start);
        if (end == std::string::npos) end = markdown.size();
        std::string line = markdown.substr(start, end - start);
        start = end + 1;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        std::size_t i = 0;
        while (i < line.size() && line[i] == ' ') ++i;
        line.erase(0, i);
        if (line == "---" || line == "***") {
            line.clear();
        } else if (!line.empty() && line[0] == '#') {
            std::size_t h = 0;
            while (h < line.size() && line[h] == '#') ++h;
            while (h < line.size() && line[h] == ' ') ++h;
            line = line.substr(h);
        } else if (line.size() > 1 && (line[0] == '-' || line[0] == '*') && line[1] == ' ') {
            line = "\xE2\x80\xA2 " + line.substr(2);  // a bullet
        } else if (!line.empty() && line[0] == '>') {
            line = line.substr(line.size() > 1 && line[1] == ' ' ? 2 : 1);
        }
        // Emphasis and code marks go; link text stays, its target goes.
        std::string clean;
        for (std::size_t k = 0; k < line.size(); ++k) {
            const char c = line[k];
            if (c == '*' || c == '`' || (c == '_' && k + 1 < line.size() && line[k + 1] == '_')) {
                if (c == '_') ++k;
                continue;
            }
            if (c == ']' && k + 1 < line.size() && line[k + 1] == '(') {
                const std::size_t close = line.find(')', k + 2);
                if (close != std::string::npos) {
                    k = close;
                    continue;
                }
            }
            if (c == '[') continue;
            clean += c;
        }
        if (clean.empty()) {
            if (!lastBlank) out += "\n";
            lastBlank = true;
        } else {
            out += clean + "\n";
            lastBlank = false;
        }
        if (out.size() > maxChars) {
            out.resize(maxChars);
            // Don't cut a UTF-8 sequence in half.
            while (!out.empty() && (static_cast<unsigned char>(out.back()) & 0xC0) == 0x80) out.pop_back();
            if (!out.empty() && static_cast<unsigned char>(out.back()) >= 0xC0) out.pop_back();
            out += "\xE2\x80\xA6";  // an ellipsis
            break;
        }
        if (end == markdown.size()) break;
    }
    while (!out.empty() && (out.back() == '\n' || out.back() == ' ')) out.pop_back();
    return out;
}

}  // namespace vicex::launcher
