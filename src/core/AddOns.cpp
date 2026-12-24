#include "core/AddOns.h"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <iterator>

#include "core/Names.h"

namespace vicex {
namespace {

struct WhenText {
    const char* name;
    const char* label;
};
constexpr WhenText kWhens[] = {
    {"never", "Never"},
    {"in a vehicle", "You're in a vehicle"},
    {"on foot", "You're on foot"},
    {"wanted", "The police want you"},
    {"not wanted", "Nobody is after you"},
    {"night", "It's night"},
    {"day", "It's day"},
    {"low health", "Your health is low"},
    {"on its roof", "Your vehicle is on its roof"},
    {"playing", "You start playing"},
    {"back alive", "You come back after dying"},
};
static_assert(std::size(kWhens) == static_cast<std::size_t>(kWhenCount));

constexpr double kMostWaitMs = 60000.0;
constexpr float kLowHealth = 0.3f;

std::string Trim(const std::string& text) {
    const auto first = text.find_first_not_of(" \t\r");
    if (first == std::string::npos) return {};
    return text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
}

std::string Lower(std::string text) {
    for (char& c : text) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return text;
}

// "Page/Label = value", or "Page/Label" alone for an action.
bool ReadSet(const std::string& line, std::string& key, std::string& value) {
    const auto equals = line.find(" = ");
    key = Trim(line.substr(0, equals));
    value = equals == std::string::npos ? std::string() : Trim(line.substr(equals + 3));
    const auto slash = key.find('/');
    return slash != std::string::npos && slash > 0 && slash + 1 < key.size() && key.size() <= 120 && value.size() <= 120;
}

}  // namespace

const char* WhenLabel(When when) { return kWhens[static_cast<int>(when)].label; }
const char* WhenName(When when) { return kWhens[static_cast<int>(when)].name; }

When WhenFromName(const std::string& name) {
    const std::string wanted = Lower(Trim(name));
    for (int i = 0; i < kWhenCount; ++i) {
        if (wanted == kWhens[i].name) return static_cast<When>(i);
    }
    return When::Never;
}

bool IsInstant(When when) { return when == When::Playing || when == When::BackAlive; }

bool Happens(When when, const Moment& now) {
    if (!now.known) return false;
    switch (when) {
        case When::InVehicle: return now.inVehicle;
        case When::OnFoot: return !now.inVehicle && !now.dead;
        case When::Wanted: return now.wanted > 0;
        case When::NotWanted: return now.wanted == 0;
        case When::Night: return now.hour >= 0 && (now.hour >= 20 || now.hour < 6);
        case When::Day: return now.hour >= 6 && now.hour < 20;
        case When::LowHealth: return !now.dead && now.health >= 0.0f && now.health < kLowHealth;
        case When::OnRoof: return now.inVehicle && now.onRoof;
        case When::Playing: return true;
        case When::BackAlive: return !now.dead;
        case When::Never:
        case When::Count: break;
    }
    return false;
}

bool AddOnMayUse(const std::string& key) {
    for (const char* page : {"Settings/", "Hologram/", "Profiles/", "Save copies/", "Tools/", "Add-ons/", "Rules/", "Main menu/"}) {
        if (key.rfind(page, 0) == 0) return false;
    }
    for (const char* typed : {" by name", "Rename", "/Name ", "Copy ", "Forget "}) {
        if (key.find(typed) != std::string::npos) return false;
    }
    return true;
}

std::string WriteRule(const Rule& rule) {
    return std::string(WhenName(rule.when)) + " > " + rule.key + (rule.value.empty() ? "" : " = " + rule.value) +
           (rule.undo ? "" : " > keep");
}

bool ReadRule(const std::string& text, Rule& rule) {
    const auto first = text.find(" > ");
    if (first == std::string::npos) return false;
    std::string rest = text.substr(first + 3);
    Rule read;
    read.when = WhenFromName(text.substr(0, first));
    if (const auto second = rest.find(" > "); second != std::string::npos) {
        if (Lower(Trim(rest.substr(second + 3))) != "keep") return false;
        read.undo = false;
        rest.resize(second);
    }
    if (!ReadSet(rest, read.key, read.value) || read.when == When::Never || !AddOnMayUse(read.key)) return false;
    rule = std::move(read);
    return true;
}

AddOn ParseAddOn(const std::string& text, const std::string& fallbackName) {
    AddOn addOn;
    std::size_t from = text.compare(0, 3, "\xEF\xBB\xBF") == 0 ? 3 : 0;
    const std::size_t size = std::min(text.size(), kMostAddOnBytes);
    for (int number = 1; from < size; ++number) {
        const std::size_t end = std::min(size, text.find('\n', from));
        const std::string line = Trim(text.substr(from, end - from));
        from = end + 1;
        if (line.empty() || line[0] == '#') continue;
        const auto after = [&](const char* word) -> std::string {
            const std::string head = word;
            return Lower(line.substr(0, head.size())) == head ? Trim(line.substr(head.size())) : std::string();
        };
        const auto wrong = [&](const char* why) { addOn.problems.push_back("line " + std::to_string(number) + ": " + why); };
        if (Lower(line.substr(0, 5)) == "name:") {
            addOn.name = CleanName(after("name:"));
            continue;
        }
        if (Lower(line.substr(0, 6)) == "about:") {
            addOn.about = after("about:").substr(0, 160);
            continue;
        }
        if (Lower(line.substr(0, 3)) == "by:") {
            addOn.by = CleanName(after("by:"));
            continue;
        }
        if (addOn.steps.size() >= kMostAddOnSteps) {
            wrong("too many lines, the rest is left out");
            break;
        }
        AddOnStep step;
        if (Lower(line.substr(0, 5)) == "wait ") {
            step.kind = AddOnStep::Kind::Wait;
            step.waitMs = std::strtod(line.c_str() + 5, nullptr) * 1000.0;
            if (!(step.waitMs > 0.0)) {
                wrong("wait needs a number of seconds");
                continue;
            }
            step.waitMs = std::min(step.waitMs, kMostWaitMs);
        } else if (Lower(line.substr(0, 5)) == "when ") {
            step.kind = AddOnStep::Kind::Rule;
            if (!ReadRule(line.substr(5), step.rule)) {
                wrong("not a rule ViceX can keep");
                continue;
            }
        } else if (!ReadSet(line, step.key, step.value)) {
            wrong("not \"Page/Option = value\"");
            continue;
        } else if (!AddOnMayUse(step.key)) {
            wrong("add-ons can't use that option");
            continue;
        }
        addOn.steps.push_back(std::move(step));
    }
    if (addOn.name.empty()) addOn.name = CleanName(fallbackName);
    if (addOn.name.empty()) addOn.name = "Add-on";
    return addOn;
}

std::string WriteAddOn(const AddOn& addOn) {
    std::string text = "# ViceX add-on: text only, no code. Put it in mods\\vicex\\addons, or copy it all and use\n"
                       "# Tools > Add-ons > Add from the clipboard.\n";
    text += "name: " + addOn.name + "\n";
    if (!addOn.about.empty()) text += "about: " + addOn.about + "\n";
    if (!addOn.by.empty()) text += "by: " + addOn.by + "\n";
    text += "\n";
    for (const AddOnStep& step : addOn.steps) {
        switch (step.kind) {
            case AddOnStep::Kind::Set: text += step.key + (step.value.empty() ? "" : " = " + step.value) + "\n"; break;
            case AddOnStep::Kind::Wait: {
                char line[32];
                std::snprintf(line, sizeof(line), "wait %g\n", step.waitMs / 1000.0);
                text += line;
                break;
            }
            case AddOnStep::Kind::Rule: text += "when " + WriteRule(step.rule) + "\n"; break;
        }
    }
    return text;
}

}  // namespace vicex
