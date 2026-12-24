// Reads the lists that come with ViceX: vehicles.txt and locations.txt.
// Nothing here depends on Windows: src/pengvin uses it too.
#pragma once

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <iterator>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "core/IGame.h"

namespace vicex::gta6 {

// A line of locations.txt.
struct Spot {
    Place place;
    std::string region, category;
};

// Teleport > Landmarks, from vicex\locations.txt: "GTA VI Landmarks Data"
// (CC BY 4.0) by gtadb.org and contributors (tools/make-landmarks.mjs). A line
// per place, "id|x|y|z|region|district|category|flags|name|area"; z 0 means
// "set down on the ground there". Places flagged closed, demolished, under
// construction or maybe not there are left out. The positions are placed by
// the community and approximate.
inline std::vector<Spot> ReadSpots(const std::filesystem::path& path) {
    std::vector<Spot> spots;
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line) && spots.size() < 2000) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        std::vector<std::string> cells;
        std::size_t from = 0;
        for (std::size_t bar; (bar = line.find('|', from)) != std::string::npos; from = bar + 1) {
            cells.push_back(line.substr(from, bar - from));
        }
        cells.push_back(line.substr(from));
        if (cells.size() < 9) continue;
        const std::string& flags = cells[7];
        if (flags.find("closed") != std::string::npos || flags.find("demolished") != std::string::npos ||
            flags.find("under-construction") != std::string::npos || flags.find("may-not-exist") != std::string::npos) {
            continue;
        }
        Place place;
        try {
            place.position = Vec3{std::stof(cells[1]), std::stof(cells[2]), std::stof(cells[3])};
        } catch (...) {
            continue;
        }
        if (!std::isfinite(place.position.x) || !std::isfinite(place.position.y) || !std::isfinite(place.position.z)) continue;
        std::string name = cells[8];
        if (name.size() >= 2 && name.front() == '"' && name.back() == '"') name = name.substr(1, name.size() - 2);
        if (name.empty() || name.size() > 60) continue;
        std::string district = cells[5];
        if (district.find("(unspecified)") != std::string::npos) district.clear();
        place.label = district.empty() || district == name ? name : name + " (" + district + ")";
        spots.push_back({std::move(place), cells[4], cells[6]});
    }
    return spots;
}

// The vehicles to offer, from vicex\vehicles.txt or worldsmith's
// vehicles.txt in the mods folder. Names come from the game's data, so
// they're not part of ViceX: the file ships in the zip, not the source.
// A line per model, "key name size", and, after it,
// "| Category/Kind | Name shown" (the game's class and name, from the game's
// vehicles.meta as rage.tools lists it). Lines without them go in one list
// until the game says what each model is (ClassifyVehicles).
// The first of `paths` with any vehicle in it is the one read.
inline std::vector<VehicleCategory> ReadVehicles(std::initializer_list<std::filesystem::path> paths) {
    struct Model {
        std::string name, category, label;
    };
    std::vector<Model> models;
    const auto trim = [](std::string text) {
        const auto first = text.find_first_not_of(" \t\r");
        if (first == std::string::npos) return std::string();
        const auto last = text.find_last_not_of(" \t\r");
        return text.substr(first, last - first + 1);
    };
    for (const auto& path : paths) {
        std::ifstream file(path);
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;
            const auto bar = line.find('|');
            std::istringstream words(line.substr(0, bar));
            std::string first, second;
            words >> first >> second;
            const bool keyed = first.size() == 16 && !second.empty() &&
                               first.find_first_not_of("0123456789abcdefABCDEF") == std::string::npos;
            Model m;
            m.name = keyed ? second : first;
            if (m.name.empty() || m.name.size() >= 64) continue;
            if (bar != std::string::npos) {
                const std::string rest = line.substr(bar + 1);
                const auto bar2 = rest.find('|');
                m.category = trim(rest.substr(0, bar2));
                if (bar2 != std::string::npos) m.label = trim(rest.substr(bar2 + 1));
            }
            if (m.label.empty() || m.label.size() >= 64) m.label = m.name;
            models.push_back(std::move(m));
        }
        if (!models.empty()) break;
    }
    std::sort(models.begin(), models.end(), [](const Model& a, const Model& b) { return a.name < b.name; });
    models.erase(std::unique(models.begin(), models.end(), [](const Model& a, const Model& b) { return a.name == b.name; }),
                 models.end());
    if (models.empty()) return {};
    const bool sorted = std::all_of(models.begin(), models.end(), [](const Model& m) { return !m.category.empty(); });
    if (!sorted) {
        VehicleCategory all;
        all.name = "All vehicles";
        for (const auto& m : models) all.models.push_back({m.name, m.label});
        return {all};
    }
    // The menu's order of the kinds; a kind not listed goes after them.
    static const char* const kOrder[] = {"Cars", "Motorcycles and bikes", "Boats", "Aircraft",
                                         "Emergency and military", "Work vehicles", "Trains"};
    const auto rank = [](const std::string& category) {
        const std::string top = category.substr(0, category.find('/'));
        for (std::size_t i = 0; i < std::size(kOrder); ++i) {
            if (top == kOrder[i]) return static_cast<int>(i);
        }
        return static_cast<int>(std::size(kOrder));
    };
    std::vector<VehicleCategory> categories;
    for (const auto& m : models) {
        auto it = std::find_if(categories.begin(), categories.end(),
                               [&](const VehicleCategory& c) { return c.name == m.category; });
        if (it == categories.end()) {
            categories.push_back({m.category, {}});
            it = categories.end() - 1;
        }
        it->models.push_back({m.name, m.label});
    }
    for (auto& c : categories) {
        std::sort(c.models.begin(), c.models.end(), [](const Choice& a, const Choice& b) { return a.label < b.label; });
    }
    std::stable_sort(categories.begin(), categories.end(), [&](const VehicleCategory& a, const VehicleCategory& b) {
        const int ra = rank(a.name), rb = rank(b.name);
        return ra != rb ? ra < rb : a.name < b.name;
    });
    return categories;
}

}  // namespace vicex::gta6
