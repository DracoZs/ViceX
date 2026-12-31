#pragma once
// A scene: objects ViceX put in the world, kept in vicex\scene-N.txt so they
// can be put back or shared. A line each:
//   at -123.40 567.80 12.30
//   object 0123456789ABCDEF -120.1 560.2 12.3 90.0 still
// Coordinates in metres, the turn in degrees, and "still" when it's frozen.
// Files from before 2.2.2 have no "turns in degrees" line: theirs are in
// radians, as the game gives them, unless one is more than a whole turn.
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#include "gta6/Angles.h"

namespace vicex::gta6 {

struct SceneObject {
    std::uint64_t model = 0;
    float at[3] = {};
    float heading = 0.0f;  // radians, as the game counts it (Angles.h)
    bool still = false;
};
struct Scene {
    float at[3] = {};  // where you stood when it was kept
    std::vector<SceneObject> objects;
};
inline constexpr std::size_t kMostSceneObjects = 60;

inline std::string WriteScene(const Scene& scene) {
    char line[160];
    std::string text = "# A ViceX scene: objects and where they go. Share it as vicex\\scene-1.txt to scene-10.txt.\nturns in degrees\n";
    std::snprintf(line, sizeof(line), "at %.2f %.2f %.2f\n", scene.at[0], scene.at[1], scene.at[2]);
    text += line;
    for (const SceneObject& o : scene.objects) {
        std::snprintf(line, sizeof(line), "object %016llX %.3f %.3f %.3f %.1f%s\n", static_cast<unsigned long long>(o.model), o.at[0], o.at[1],
                      o.at[2], angle::ToDegrees(o.heading), o.still ? " still" : "");
        text += line;
    }
    return text;
}

// Lines that aren't what they should be are left out: the file may be anyone's.
inline Scene ReadScene(const std::string& text) {
    Scene scene;
    bool degrees = false;
    const auto numbers = [](const char* from, float* out, int count) -> const char* {
        for (int i = 0; i < count; ++i) {
            char* next = nullptr;
            out[i] = std::strtof(from, &next);
            if (next == from || !std::isfinite(out[i]) || std::fabs(out[i]) > 50000.0f) return nullptr;
            from = next;
        }
        return from;
    };
    for (std::size_t from = 0; from < text.size() && scene.objects.size() < kMostSceneObjects;) {
        std::size_t end = text.find('\n', from);
        if (end == std::string::npos) end = text.size();
        const std::string line = text.substr(from, end - from);
        from = end + 1;
        if (line.rfind("turns in degrees", 0) == 0) {
            degrees = true;
        } else if (line.rfind("at ", 0) == 0) {
            float at[3] = {};
            if (numbers(line.c_str() + 3, at, 3) != nullptr) {
                for (int i = 0; i < 3; ++i) scene.at[i] = at[i];
            }
        } else if (line.rfind("object ", 0) == 0) {
            SceneObject o;
            char* next = nullptr;
            o.model = std::strtoull(line.c_str() + 7, &next, 16);
            float n[4] = {};
            const char* rest = o.model == 0 || next == line.c_str() + 7 ? nullptr : numbers(next, n, 4);
            if (rest == nullptr) continue;
            for (int i = 0; i < 3; ++i) o.at[i] = n[i];
            o.heading = n[3];
            degrees = degrees || std::fabs(n[3]) > angle::kTurn;
            o.still = std::string(rest).find("still") != std::string::npos;
            scene.objects.push_back(o);
        }
    }
    for (SceneObject& o : scene.objects) o.heading = angle::Heading(degrees ? angle::ToRadians(o.heading) : o.heading);
    return scene;
}

}  // namespace vicex::gta6
