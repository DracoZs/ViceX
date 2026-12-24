// Add-ons: text files that set options ViceX already has, one a line, with no
// code in them. And rules: "when this happens, do that", which an add-on can
// bring too. docs/ADDONS.md has the format.
#pragma once

#include <string>
#include <vector>

#include "core/IGame.h"

namespace vicex {

// What a rule waits for. The names are what files and settings.ini keep.
enum class When {
    Never, InVehicle, OnFoot, Wanted, NotWanted, Night, Day, LowHealth, OnRoof, Playing, BackAlive, Count
};
inline constexpr int kWhenCount = static_cast<int>(When::Count);
const char* WhenLabel(When when);        // "You're in a vehicle"
const char* WhenName(When when);         // "in a vehicle", as files have it
When WhenFromName(const std::string& name);  // Never when it's none of them
bool Happens(When when, const Moment& now);
// Playing and BackAlive happen and are over: nothing to undo when they end.
bool IsInstant(When when);

struct Rule {
    When when = When::Never;
    std::string key;    // "Page/Label"
    std::string value;  // "on", "off", a choice's name in English, or empty for an action
    bool undo = true;   // back to how it was when it ends
    bool Empty() const { return when == When::Never || key.empty(); }
    bool operator==(const Rule& other) const {
        return when == other.when && key == other.key && value == other.value && undo == other.undo;
    }
};

struct AddOnStep {
    enum class Kind { Set, Wait, Rule } kind = Kind::Set;
    std::string key, value;  // Set
    double waitMs = 0.0;     // Wait
    Rule rule;               // Rule
};

struct AddOn {
    std::string name, about, by;
    std::vector<AddOnStep> steps;
    std::vector<std::string> problems;  // the lines it didn't understand, for the log
};

inline constexpr std::size_t kMostAddOnSteps = 64;
inline constexpr std::size_t kMostAddOnBytes = 16 * 1024;

// `fallbackName` is the file's, for one that doesn't say its name.
AddOn ParseAddOn(const std::string& text, const std::string& fallbackName);
std::string WriteAddOn(const AddOn& addOn);
// "in a vehicle > Player/God mode = on", with " > keep" when it isn't undone.
std::string WriteRule(const Rule& rule);
bool ReadRule(const std::string& text, Rule& rule);
// Not the menu's own settings, profiles or copies of the saves, and nothing
// that asks the player to type.
bool AddOnMayUse(const std::string& key);

}  // namespace vicex
