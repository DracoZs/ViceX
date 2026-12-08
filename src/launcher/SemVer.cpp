#include "launcher/SemVer.h"

#include <cctype>

namespace vicex::launcher {

namespace {

bool AllDigits(const std::string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

bool ParseNumber(const std::string& s, std::uint32_t& out) {
    if (!AllDigits(s) || s.size() > 9) return false;
    if (s.size() > 1 && s[0] == '0') return false;  // no leading zeros
    out = static_cast<std::uint32_t>(std::stoul(s));
    return true;
}

std::vector<std::string> Split(const std::string& s, char by) {
    std::vector<std::string> parts;
    std::string part;
    for (char c : s) {
        if (c == by) {
            parts.push_back(part);
            part.clear();
        } else {
            part += c;
        }
    }
    parts.push_back(part);
    return parts;
}

bool IdentifierOk(const std::string& s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!std::isalnum(static_cast<unsigned char>(c)) && c != '-') return false;
    }
    return !(AllDigits(s) && s.size() > 1 && s[0] == '0');
}

}  // namespace

std::string SemVer::ToString() const {
    std::string text = std::to_string(major) + "." + std::to_string(minor) + "." + std::to_string(patch);
    for (std::size_t i = 0; i < pre.size(); ++i) text += (i == 0 ? "-" : ".") + pre[i];
    return text;
}

std::optional<SemVer> SemVer::Parse(const std::string& input) {
    std::string text = input;
    if (!text.empty() && (text[0] == 'v' || text[0] == 'V')) text.erase(0, 1);
    if (text.empty() || text.size() > 128) return std::nullopt;
    const std::size_t plus = text.find('+');
    if (plus != std::string::npos) {
        const std::string build = text.substr(plus + 1);
        for (const std::string& id : Split(build, '.')) {
            if (id.empty()) return std::nullopt;
            for (char c : id) {
                if (!std::isalnum(static_cast<unsigned char>(c)) && c != '-') return std::nullopt;
            }
        }
        text.resize(plus);
    }
    SemVer v;
    const std::size_t dash = text.find('-');
    const std::string core = dash == std::string::npos ? text : text.substr(0, dash);
    const std::vector<std::string> numbers = Split(core, '.');
    if (numbers.size() != 3) return std::nullopt;
    if (!ParseNumber(numbers[0], v.major) || !ParseNumber(numbers[1], v.minor) || !ParseNumber(numbers[2], v.patch)) {
        return std::nullopt;
    }
    if (dash != std::string::npos) {
        v.pre = Split(text.substr(dash + 1), '.');
        for (const std::string& id : v.pre) {
            if (!IdentifierOk(id)) return std::nullopt;
        }
    }
    return v;
}

int Compare(const SemVer& a, const SemVer& b) {
    if (a.major != b.major) return a.major < b.major ? -1 : 1;
    if (a.minor != b.minor) return a.minor < b.minor ? -1 : 1;
    if (a.patch != b.patch) return a.patch < b.patch ? -1 : 1;
    // A release is newer than any of its pre-releases.
    if (a.pre.empty() != b.pre.empty()) return a.pre.empty() ? 1 : -1;
    const std::size_t n = a.pre.size() < b.pre.size() ? a.pre.size() : b.pre.size();
    for (std::size_t i = 0; i < n; ++i) {
        const std::string& x = a.pre[i];
        const std::string& y = b.pre[i];
        const bool xn = AllDigits(x);
        const bool yn = AllDigits(y);
        if (xn && yn) {
            if (x.size() != y.size()) return x.size() < y.size() ? -1 : 1;
            if (x != y) return x < y ? -1 : 1;
        } else if (xn != yn) {
            return xn ? -1 : 1;  // numbers sort before words
        } else if (x != y) {
            return x < y ? -1 : 1;
        }
    }
    if (a.pre.size() != b.pre.size()) return a.pre.size() < b.pre.size() ? -1 : 1;
    return 0;
}

std::optional<SemVer> VersionFromTag(const std::string& tag, const std::string& prefix) {
    if (tag.size() <= prefix.size() || tag.compare(0, prefix.size(), prefix) != 0) return std::nullopt;
    std::string rest = tag.substr(prefix.size());
    // "v" itself is the prefix for plain tags; don't let Parse eat a second one.
    if (!prefix.empty() && (prefix.back() == 'v' || prefix.back() == 'V') && !rest.empty() &&
        (rest[0] == 'v' || rest[0] == 'V')) {
        return std::nullopt;
    }
    return SemVer::Parse(rest);
}

}  // namespace vicex::launcher
