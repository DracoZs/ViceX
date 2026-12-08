// Version numbers as GTA Hub's release tags carry them: 1.1.0, v1.0.3,
// 1.0.3-beta.2, launcher-v2.0.0. Compared the way Semantic Versioning 2.0
// says: numbers first, a pre-release (-beta.2) before the release itself,
// its dot-separated parts compared as numbers when they're digits. Build
// metadata (+...) is ignored. No Windows code: tested anywhere.
#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace vicex::launcher {

struct SemVer {
    std::uint32_t major = 0;
    std::uint32_t minor = 0;
    std::uint32_t patch = 0;
    std::vector<std::string> pre;  // "beta.2" -> {"beta", "2"}; empty for a release

    bool IsPreRelease() const { return !pre.empty(); }
    std::string ToString() const;

    // "1.2.3", "1.2.3-rc.1", "1.2.3+build". A leading "v" or "V" is allowed.
    // Nothing else around it: "1.2", "01.2.3" and "1.2.3 " are refused.
    static std::optional<SemVer> Parse(const std::string& text);
};

// <0, 0 or >0, as strcmp.
int Compare(const SemVer& a, const SemVer& b);
inline bool operator<(const SemVer& a, const SemVer& b) { return Compare(a, b) < 0; }
inline bool operator==(const SemVer& a, const SemVer& b) { return Compare(a, b) == 0; }
inline bool operator!=(const SemVer& a, const SemVer& b) { return Compare(a, b) != 0; }

// The version in a tag that starts with `prefix` ("v", "launcher-v"):
// "launcher-v2.0.0" with "launcher-v" is 2.0.0. Nothing when the tag doesn't
// start with the prefix or the rest isn't a version.
std::optional<SemVer> VersionFromTag(const std::string& tag, const std::string& prefix);

}  // namespace vicex::launcher
