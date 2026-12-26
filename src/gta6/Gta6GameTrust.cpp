// The menu's side of the safety net: copies of the saves (SaveGuard), what
// each option costs in frames per second, and what happened when the last
// game crashed (CrashReport). None of it touches the game: it times ViceX's
// own work, reads the saves and writes ViceX's own files.
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <iterator>

#include "core/Lang.h"
#include "core/Version.h"
#include "gta6/FpsCost.h"
#include "gta6/Gta6Game.h"
#include "gta6/Log.h"

namespace vicex::gta6 {
namespace {

constexpr const char* kCopies = "Save copies";
constexpr const char* kAutomatic = "Save copies/Automatic copies";

// The options known to stay in the save once the game saves. Not a promise
// about the others: weapons and clothes you're given may be saved too.
constexpr const char* kStays[] = {
    "Player/Add cash",         "Player/Add bank money",         "Player/Set cash",
    "Player/Set bank money",   "Player/Lock cash",              "Player/Lock bank money",
    "Criminal profile/Level",  "Criminal profile/Keep level",   "Criminal profile/Clear criminal record",
    "Criminal profile/Freeze criminal record",                  "Criminal profile/Undo changes",
    "Items/Item",              "Vehicles/Make it mine",         "Partner/Relationship",
    "Partner/Keep relationship", "Missions/Skip stage",         "Missions/Skip mission",
    "Body and clothes/Swap character",
};

bool StaysInSave(const std::string& key) {
    if (key.rfind("Training/", 0) == 0) return key != "Training/Read the levels";
    return std::any_of(std::begin(kStays), std::end(kStays), [&](const char* stays) { return key == stays; });
}

// Which options a part of GameActions::Work belongs to (its order there).
// Several share one: its time is then the most any of them can cost.
struct PartOption {
    int part;
    const char* key;
    bool core = false;  // one of the trainer's own: whether it's on is told by its time
};
constexpr PartOption kPartOptions[] = {
    {4, "Player/Super jump", true},
    {4, "Player/Jump height"},
    {5, "Player/Explosive landing"},
    {8, "Player/Lock cash"},
    {8, "Player/Lock bank money"},
    {9, "Player/Fast health regeneration"},
    {10, "Player/Fast run", true},
    {10, "Player/Run speed"},
    {11, "Player/Fly mode", true},
    {12, "ESP/People"},
    {12, "ESP/Vehicles"},
    {13, "NPCs/Forcefield"},
    {14, "Weapons/Explosive ammo", true},
    {14, "Weapons/Fire ammo"},
    {14, "Weapons/Teleport gun"},
    {15, "Player/Keep vitals full"},
    {15, "Camera and HUD/Player monitor"},
    {16, "Vehicles/Horn boost", true},
    {17, "Vehicles/Grip"},
    {17, "Vehicles/Cruise control"},
    {17, "Vehicles/Speed limiter"},
    {18, "Camera and HUD/First person"},
    {18, "Camera and HUD/First person in vehicles"},
    {19, "Vehicles/Police siren"},
    {21, "Weapons/No spread"},
    {21, "Weapons/No recoil"},
    {24, "Police/Never busted"},
    {25, "Player/Air jump"},
    {28, "Weapons/Infinite ammo"},
    {28, "Weapons/No reload"},
    {28, "Vehicles/Infinite fuel"},
    {28, "Vehicles/Drift mode"},
    {30, "NPCs/Bodyguard"},
    {30, "NPCs/Bodyguard squad"},
    {31, "Criminal profile/Show profile"},
    {31, "Criminal profile/Freeze criminal record"},
    {32, "Body and clothes/Physique"},
    {36, "Camera and HUD/Free camera"},
    {37, "Player/God mode"},
    {37, "Player/Never wanted"},
};
constexpr int kSandboxPart = 35;

constexpr float kMostMicros = 1000.0f;  // 1 ms of the game's thread each frame: more than that is told
constexpr int kOverForSeconds = 10;

std::string Fps(float fps) {
    char text[24];
    std::snprintf(text, sizeof(text), "%.1f", fps);
    return text;
}

}  // namespace

bool Gta6Game::KeepsInSave(const std::string& key) { return StaysInSave(key); }

// ---------- The menu's rows ----------

void Gta6Game::AddTrustPages(std::vector<GamePage>& pages) {
    pages.push_back({kCopies, brand::kFavorites, Icon::SectionSettings, "Tools"});
}

void Gta6Game::AddTrustOptions(std::vector<GameOption>& options) {
    using K = GameOption::Kind;
    options.push_back({kCopies, "Automatic copies",
                       "Your saves are copied when the game starts and before an option that changes them", K::Choice, {"On", "Off"}, true});
    options.push_back({kCopies, "Copy my saves now", "A copy ViceX never deletes, of your saves as they are now", K::Action, {}});
    options.push_back({kCopies, "Copies so far", "How many copies there are and when the last one was made", K::Action, {}});
    options.push_back({kCopies, "How to go back", "Putting a copy back is done with the game closed", K::Action, {}});
    options.push_back({"Tools", "FPS cost", "What ViceX costs right now in frames per second, and which options cost the most", K::Action, {}});
    options.push_back({"Tools", "Last crash", "What is known about the last time the game crashed", K::Action, {}});
    options.push_back({"Tools", "Copy crash report", "Puts the report of the last crash on the clipboard, to paste where you ask for help", K::Action, {}});
}

bool Gta6Game::SupportsTrust(const std::string& key, bool& known) {
    known = true;
    if (key.rfind("Save copies/", 0) == 0 || key == "Tools/Last crash" || key == "Tools/Copy crash report") return true;
    if (key == "Tools/FPS cost") return actions_.Hooked();
    if (key == "Player/Fix everything") return Supports("Player/Heal and armor");
    known = false;
    return false;
}

bool Gta6Game::UseTrust(const std::string& key, int value, std::string& notice) {
    if (key == kAutomatic) {
        guard_.SetAutomatic(value == 0);
        return true;
    }
    if (key == "Save copies/Copy my saves now") {
        guard_.CopyNow();
        return true;
    }
    if (key == "Save copies/Copies so far") {
        notice = guard_.Summary();
        return true;
    }
    if (key == "Save copies/How to go back") {
        notice = "Close the game, then open restore-save.bat: it's in ViceX's zip and in mods\\vicex";
        return true;
    }
    if (key == "Tools/FPS cost") {
        notice = CostSummary();
        return true;
    }
    if (key == "Tools/Last crash") {
        notice = crashNotice_.empty() ? "No crash is known: nothing to tell" : crashNotice_;
        return true;
    }
    if (key == "Tools/Copy crash report") {
        notice = CopyCrashReport();
        return true;
    }
    return false;
}

// ---------- What each option costs ----------

// Option on: whether it's being asked for now, or its choice isn't the first.
bool Gta6Game::InUse(const std::string& key) const {
    if (Asked(key)) return true;
    const auto pick = picks_.find(key);
    return pick != picks_.end() && pick->second > 0;
}

float Gta6Game::CostOf(const std::string& key) const {
    float micros = 0.0f;
    bool known = false;
    // Kept native calls: whoever asked for each is written down as it asks (Hold).
    for (std::size_t id = 1; id < held_.size(); ++id) {
        if (!held_[id].on || held_[id].by != key) continue;
        micros += actions_.HeldMicros(static_cast<int>(id));
        known = true;
    }
    if (key.rfind("Sandbox/", 0) == 0) {
        micros += actions_.PartMicros(kSandboxPart);
        known = true;
    }
    for (const PartOption& each : kPartOptions) {
        if (key != each.key) continue;
        micros += actions_.PartMicros(each.part);
        known = true;
    }
    return known ? micros : -1.0f;
}

float Gta6Game::FpsLost(float micros) {
    const float perSecond = actions_.UpdatesPerSecond();
    const float fps = GameFps();
    return gta6::FpsLost(fps >= 1.0f ? fps : perSecond, micros, perSecond);  // a host whose window doesn't show it
}

std::string Gta6Game::OptionNote(const std::string& key, bool on) {
    std::string note;
    if (StaysInSave(key)) note = lang::Tr("Stays in your save");
    if (on && actions_.Hooked()) {
        if (const float micros = CostOf(key); micros >= 0.0f) {
            const float lost = FpsLost(micros);
            const std::string cost = lang::Tr(lost < 0.1f ? "Costs under 0.1 FPS" : "Costs up to " + Fps(lost) + " FPS");
            note += note.empty() ? cost : ", " + cost;
        }
    }
    return note;
}

std::vector<std::pair<std::string, float>> Gta6Game::Dearest() const {
    std::vector<std::pair<std::string, float>> costs;
    std::vector<bool> counted(64, false);  // a part several options share is told once
    const auto add = [&](const std::string& key, float micros) {
        const auto same = std::find_if(costs.begin(), costs.end(), [&](const auto& c) { return c.first == key; });
        if (same != costs.end()) same->second += micros;
        else costs.emplace_back(key, micros);
    };
    for (std::size_t id = 1; id < held_.size(); ++id) {
        if (held_[id].on && !held_[id].by.empty()) add(held_[id].by, actions_.HeldMicros(static_cast<int>(id)));
    }
    for (const PartOption& each : kPartOptions) {
        if (counted[static_cast<std::size_t>(each.part)] || !(InUse(each.key) || (each.core && actions_.PartMicros(each.part) > 1.0f))) continue;
        counted[static_cast<std::size_t>(each.part)] = true;
        add(each.key, actions_.PartMicros(each.part));
    }
    for (const auto& [key, at] : askedAt_) {
        if (key.rfind("Sandbox/", 0) == 0 && Asked(key)) {
            add(key, actions_.PartMicros(kSandboxPart));
            break;
        }
    }
    std::sort(costs.begin(), costs.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
    return costs;
}

std::string Gta6Game::CostSummary() {
    const float micros = actions_.WorkMicros();
    if (micros < 0.0f) return "Still measuring: try again while you play";
    const float lost = FpsLost(micros);
    std::string text = lost < 0.1f ? "ViceX costs under 0.1 FPS now" : "ViceX costs up to " + Fps(lost) + " FPS now";
    const auto costs = Dearest();
    if (costs.empty()) return text;
    text = lang::Tr(text) + ". " + lang::Tr("Most of it") + ": ";
    for (std::size_t i = 0; i < costs.size() && i < 3; ++i) {
        const std::string& key = costs[i].first;
        text += (i == 0 ? "" : ", ") + lang::Tr(key.substr(key.find('/') + 1));
    }
    return text;
}

// ---------- The last crash ----------

void Gta6Game::BeginTrust(bool endedEarly) {
    std::wstring exe(32768, L'\0');
    exe.resize(GetModuleFileNameW(nullptr, exe.data(), static_cast<DWORD>(exe.size())));
    const auto env = [](const wchar_t* name) {
        std::wstring value(32768, L'\0');
        value.resize(GetEnvironmentVariableW(name, value.data(), static_cast<DWORD>(value.size())));
        return value;
    };
    try {
        const auto saves = saves::FindSaves(exe, env);
        crash::Session now;
        now.process = GetCurrentProcessId();
        now.started = static_cast<long long>(std::time(nullptr));
        now.vicex = kVersion;
        now.host = saves::HostOf(exe) + (DarnerNative() != nullptr ? crash::kNativeMark : "");
        crash::Report last;
        if (keeper_.Begin(dataFolder_, saves.empty() ? std::filesystem::path() : saves.parent_path() / "crashes.log", now, endedEarly, last)) {
            log::Write("Last game: " + std::string(last.recorded ? last.record.what : "ended early, with no record from the host") +
                       (last.session.used.empty() ? "" : "; last option used: " + last.session.used.back()) + " (vicex\\last-crash.txt)");
            crashNotice_ = CrashDetail(last);
            crashReport_ = last.Text();
            crashTell_ = last.Notice();  // told once you play: nobody reads it while the game loads
        }
    } catch (const std::exception&) {
        log::Write("Last game: its record couldn't be read");
    }
}

std::string Gta6Game::CrashDetail(const crash::Report& last) const {
    using W = crash::Where;
    std::string text;
    if (!last.recorded) {
        text = lang::Tr("The last game ended early and left no record");
    } else {
        const char* where = "The last game crashed, and where isn't known";
        switch (last.verdict.where) {
            case W::ViceX: where = "The last game crashed in ViceX"; break;
            case W::OtherMod: where = "The last game crashed in another mod"; break;
            case W::Graphics: where = "The last game crashed in the graphics driver"; break;
            case W::Host: where = "The last game crashed in the program that runs it"; break;
            case W::Game: where = last.verdict.viceXUnder ? "The last game crashed while doing something for ViceX" : "The last game crashed in its own code"; break;
            case W::Windows:
            case W::Unknown: break;
        }
        text = lang::Tr(where);
        if (last.verdict.where == W::OtherMod) text += " (" + last.verdict.module + ")";
    }
    if (!last.session.used.empty()) {
        const std::string& used = last.session.used.back();
        const auto slash = used.find('/');
        text += ". " + lang::Tr("Last option used") + ": " + (slash == std::string::npos ? used : used.substr(slash + 1));
    }
    return text;
}

std::string Gta6Game::CopyCrashReport() {
    if (crashReport_.empty()) return "No crash is known: nothing to tell";
    return CopyText(crashReport_) ? "The report is on the clipboard" : "The clipboard is busy: try again";
}

// ---------- Every frame ----------

void Gta6Game::TraceTrust(const std::string& what) {
    // "Menu: Player/Add cash = $100": the option, before it runs.
    static const std::string kMenu = "Menu: ";
    if (what.rfind(kMenu, 0) != 0) return;
    const std::string option = what.substr(kMenu.size());
    keeper_.Used(option);
    std::string key = option.substr(0, option.find(" = "));
    for (const char* state : {" on", " off"}) {
        const std::size_t length = std::strlen(state);
        if (key.size() > length && StaysInSave(key.substr(0, key.size() - length)) && key.compare(key.size() - length, length, state) == 0) {
            key.resize(key.size() - length);
        }
    }
    if (StaysInSave(key)) guard_.BeforeChange();
}

void Gta6Game::StepTrust() {
    std::vector<std::string> lines;
    guard_.Take(lines, notices_);
    for (const auto& line : lines) log::Write(line);
    const unsigned long long now = GetTickCount64();
    if (now - trustAt_ < 1000) return;
    trustAt_ = now;
    // The settings are read by now, so the player's own choice counts; the saves are still as the last game left them.
    if (!guardOn_) {
        guardOn_ = true;
        guard_.Start(Pick(kAutomatic) == 0);
    }
    // Every mod is in by now, even one that loads its own part a little later.
    if (++openSeconds_ == 10) keeper_.Mods(crash::LoadedMods(dataFolder_.parent_path()));
    if (!inPlay_ || actions_.PlayerPed() == 0) return;
    ++playedSeconds_;
    if (playedSeconds_ == 5 && !crashTell_.empty()) notices_.push_back(std::move(crashTell_));
    if (playedSeconds_ % 60 == 0) keeper_.Playing(playedSeconds_);
    // An option that costs too much is told, once each.
    overFor_ = actions_.WorkMicros() > kMostMicros ? overFor_ + 1 : 0;
    if (overFor_ >= kOverForSeconds) {
        overFor_ = 0;
        const auto costs = Dearest();
        if (!costs.empty() && costs.front().second > kMostMicros * 0.4f && toldDear_.insert(costs.front().first).second) {
            const std::string& key = costs.front().first;
            const std::string label = key.substr(key.find('/') + 1);
            log::Write("FPS: " + key + " takes " + std::to_string(static_cast<int>(costs.front().second)) + " microseconds a frame");
            notices_.push_back(label + " is costing you up to " + Fps(FpsLost(costs.front().second)) + " FPS");
        }
    }
}

}  // namespace vicex::gta6
