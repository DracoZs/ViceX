// GTA Hub's releases, as its Gitea API lists them
// (GET /api/v1/repos/{owner}/{repo}/releases): parsed, checked and narrowed
// to what a product can install. Nothing here trusts the server: every
// field is checked, URLs must point back at GTA Hub, and a release without
// a SHA256SUMS.txt listing its asset is never offered. No Windows code.
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "launcher/Products.h"
#include "launcher/SemVer.h"

namespace vicex::launcher {

struct ReleaseAsset {
    std::string name;
    std::uint64_t size = 0;
    std::string url;  // browser_download_url
};

struct Release {
    std::string tag;
    std::string name;
    std::string body;  // release notes, Markdown
    bool prerelease = false;
    std::string publishedAt;  // ISO 8601, as GTA Hub gives it
    std::string pageUrl;      // the release's page on GTA Hub
    std::vector<ReleaseAsset> assets;
};

// The biggest assets the launcher downloads.
constexpr std::uint64_t kMaxPayloadDownload = 96ull * 1024ull * 1024ull;
constexpr std::uint64_t kMaxLauncherDownload = 48ull * 1024ull * 1024ull;
constexpr std::uint64_t kMaxSumsDownload = 64ull * 1024ull;

// Parses a release list. Releases with a bad field are skipped (and counted
// in `skipped`); a list that isn't a JSON array gives nothing.
std::optional<std::vector<Release>> ParseReleases(const std::string& json, int* skipped = nullptr);

// What a product can install from GTA Hub: the newest release with its tag
// prefix, the first asset that matches its patterns, and the release's
// SHA256SUMS.txt.
struct Offer {
    Release release;
    SemVer version;
    ReleaseAsset asset;  // the one to install
    ReleaseAsset sums;   // SHA256SUMS.txt
    bool legacyExe = false;  // asset is an older launcher exe with the payload inside
};

// The newest installable release for `product`. Pre-releases count only
// when `includePre` is on, but a pre-release is always offered over nothing
// when `installed` is itself a pre-release (testers stay on their channel).
std::optional<Offer> PickOffer(const Product& product, const std::vector<Release>& releases, bool includePre,
                               const std::optional<SemVer>& installed = std::nullopt);

// Release notes for the launcher's window: Markdown turned into plain lines
// (headings, bullets and emphasis kept readable), at most `maxChars` long.
std::string NotesToText(const std::string& markdown, std::size_t maxChars = 4000);

}  // namespace vicex::launcher
