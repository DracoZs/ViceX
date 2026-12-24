#pragma once
// A name the player gives to something kept (a profile, a location, a saved
// vehicle), typed or read from a file someone shared: one short line, with
// nothing that breaks a "key=value" file.
#include <cstddef>
#include <string>

namespace vicex {

inline std::string CleanName(const std::string& text) {
    constexpr std::size_t kMost = 24;  // bytes, cut between characters (UTF-8)
    std::string name;
    for (char c : text) {
        if (c == '\r' || c == '\n' || c == '=' || c == '\t') c = ' ';
        if (c == ' ' && (name.empty() || name.back() == ' ')) continue;
        name.push_back(c);
    }
    if (name.size() > kMost) {
        std::size_t cut = kMost;
        while (cut > 0 && (static_cast<unsigned char>(name[cut]) & 0xC0) == 0x80) --cut;
        name.resize(cut);
    }
    while (!name.empty() && name.back() == ' ') name.pop_back();
    return name;
}

}  // namespace vicex
