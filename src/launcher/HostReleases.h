// The game hosts' own releases: which darner or larp version is the newest
// one out, read from where the host's makers publish it (larp: GitHub's
// release list for larpcity/larp). ViceX never downloads or installs a host:
// this only lets the launcher say "you have the newest larp" or "larp 1.2.7
// is out" and open the host's own release page. Nothing here trusts the
// server: drafts, tags for other systems (larp's Linux builds) and links
// that leave the host's release pages are skipped. No Windows code.
#pragma once

#include <optional>
#include <string>
#include <vector>

#include "launcher/Products.h"
#include "launcher/SemVer.h"

namespace vicex::launcher {

struct HostRelease {
    std::string tag;          // "v1.2.6-rc.1"
    std::string name;         // the release's title
    SemVer version;
    bool prerelease = false;
    std::string publishedAt;  // ISO 8601
    std::string pageUrl;      // under the host's release page
};

// The biggest host release list the launcher reads.
constexpr std::uint64_t kMaxHostListDownload = 2ull * 1024ull * 1024ull;

// The installed host's version from what DescribeHost read
// ("LarpCity v1.2.6-rc.1" -> 1.2.6-rc.1). Nothing when there's no version in it.
// larp's build for a kind of graphics card is left out of it
// ("LarpCity v1.3.1-arc-rc.4" -> 1.3.1-rc.4): HostBuildFromText gives it.
std::optional<SemVer> HostVersionFromText(const std::string& text);

// The installed host's build: "amd", "arc" (Intel Arc), "linux"; "" for the
// NVIDIA build, which has no name in its tag, or when there's no version.
// From the version's tag, else from the words after it in larp's BUILD.txt
// ("LarpCity v1.3.0 - Windows AMD (FULL)" -> "amd").
std::string HostBuildFromText(const std::string& text);

// The newest release in a GitHub-style release list (a JSON array of
// {tag_name, name, draft, prerelease, published_at, html_url}) for `host`.
// Pre-releases count when `includePre` is on, and always when the
// installed host is itself a pre-release (larp's builds are release
// candidates). Only releases of `build` (HostBuildFromText) count: the
// build in the tag, or, for a tag without one, in the names of its zips
// (larp's v1.3.0 has NVIDIA's, AMD's and Linux's). Never test builds
// ("-test" in the tag); `version` is without the build.
// Nothing when the list can't be read or has no usable release.
std::optional<HostRelease> NewestHostRelease(const HostInfo& host, const std::string& json, bool includePre,
                                             const std::optional<SemVer>& installed = std::nullopt,
                                             const std::string& build = {});

// Where the launcher reads `host`'s releases; empty when it has no list.
// Builds for players use the host's real list over HTTPS; a test build
// (VICEX_TEST_ENDPOINTS) may point at a local stand-in with VICEX_TEST_HOSTS.
std::string HostReleasesUrl(const HostInfo& host);

}  // namespace vicex::launcher
