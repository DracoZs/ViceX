#pragma once
// The vehicles and loadouts kept in the vicex folder (saved-vehicles.txt,
// loadouts.txt): a line per place, "place|model|part,part,...", numbers in
// hexadecimal. A loadout's model is 0 and its parts are weapons. Also
// loadout-parts.txt (weapon, slot, part in turn), my-outfits.txt (pieces of
// clothing) and camera-places.txt (model 1, then x, y, z as float bits).
// names.txt has the names the player gave them: "vehicle.3=Race car".
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <vector>

#include "core/Names.h"

namespace vicex::gta6 {

struct SavedSet {
    std::uint64_t model = 0;
    std::vector<std::uint32_t> parts;
    bool Empty() const { return model == 0 && parts.empty(); }
};

inline std::string WriteSavedSets(const std::vector<SavedSet>& sets) {
    std::string text;
    char number[24];
    for (std::size_t i = 0; i < sets.size(); ++i) {
        if (sets[i].Empty()) continue;
        std::snprintf(number, sizeof(number), "%016llX", static_cast<unsigned long long>(sets[i].model));
        text += std::to_string(i + 1) + "|" + number + "|";
        for (std::size_t k = 0; k < sets[i].parts.size(); ++k) {
            std::snprintf(number, sizeof(number), k == 0 ? "%08X" : ",%08X", sets[i].parts[k]);
            text += number;
        }
        text += "\n";
    }
    return text;
}

// What's kept in `text`, in `places` places; a line that isn't one is left out.
inline std::vector<SavedSet> ReadSavedSets(const std::string& text, std::size_t places) {
    constexpr std::size_t kMostParts = 1024;
    std::vector<SavedSet> sets(places);
    for (std::size_t from = 0; from < text.size();) {
        std::size_t end = text.find('\n', from);
        if (end == std::string::npos) end = text.size();
        const std::string line = text.substr(from, end - from);
        from = end + 1;
        const std::size_t a = line.find('|'), b = a == std::string::npos ? a : line.find('|', a + 1);
        if (b == std::string::npos) continue;
        const unsigned long place = std::strtoul(line.c_str(), nullptr, 10);
        if (place < 1 || place > places) continue;
        SavedSet set;
        set.model = std::strtoull(line.c_str() + a + 1, nullptr, 16);
        for (const char* at = line.c_str() + b + 1; *at != '\0' && set.parts.size() < kMostParts;) {
            char* next = nullptr;
            const auto part = static_cast<std::uint32_t>(std::strtoul(at, &next, 16));
            if (next == at) break;
            if (part != 0) set.parts.push_back(part);
            at = *next == ',' ? next + 1 : next;
        }
        sets[place - 1] = std::move(set);
    }
    return sets;
}

using PlaceNames = std::map<std::string, std::string>;

inline std::string WriteNames(const PlaceNames& names) {
    std::string text;
    for (const auto& [place, name] : names) text += place + "=" + name + "\n";
    return text;
}

// A line without a place or a name is left out.
inline PlaceNames ReadNames(const std::string& text) {
    PlaceNames names;
    for (std::size_t from = 0; from < text.size() && names.size() < 256;) {
        std::size_t end = text.find('\n', from);
        if (end == std::string::npos) end = text.size();
        const std::string line = text.substr(from, end - from);
        from = end + 1;
        const std::size_t equals = line.find('=');
        if (equals == std::string::npos || equals == 0) continue;
        std::string name = CleanName(line.substr(equals + 1));
        if (!name.empty()) names[line.substr(0, equals)] = std::move(name);
    }
    return names;
}

}  // namespace vicex::gta6
