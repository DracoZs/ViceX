// The menu's side of World > Challenges (Chaos mode, Survive the police,
// your records), the drive timers, cruise control and the speed limiter, Run
// indoors, Back to where you fell, and the names of what you keep. The rules
// are in Challenges.h. With none of it on, nothing here runs but a few checks.
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <random>

#include "core/Lang.h"
#include "core/Names.h"
#include "gta6/Gta6Game.h"
#include "gta6/Log.h"

namespace vicex::gta6 {
namespace {

using A = GameActions;
using Toy = A::Toy;
using Op = A::ExtraOp;
using Labels = std::vector<std::string>;

constexpr const char* kPage = "Challenges";
constexpr const char* kChaos = "Challenges/Chaos mode";
constexpr const char* kHowOften = "Challenges/How often";
constexpr const char* kHowWild = "Challenges/How wild";
constexpr double kEvery[] = {30.0, 15.0, 60.0, 120.0};
constexpr double kLongest = 25.0;  // seconds a surprise lasts at most

// Speed limiter's picks, in km/h.
constexpr int kLimits[] = {0, 50, 80, 100, 130, 160, 200};

// How each surprise is done: with an option or a toy ViceX already has.
enum class How { Toy, Toggle, Riot, SlowMotion, Weather, Hour, Vehicle, Stars, Dance, Heal, SuperJump, Invisible, Blackout, Extra, Use };
struct Surprise {
    const char* label;
    How how;
    const char* key;  // the option it needs (and, for Toggle and Use, the one it uses)
    bool harmless;    // can't hurt you
    bool lasts;       // on for a while; false: done at once
    int toy = 0;      // Toy's or ExtraOp's
};
constexpr Surprise kSurprises[] = {
    {"Earthquake", How::Toy, "Sandbox/Earthquake", true, true, static_cast<int>(Toy::Earthquake)},
    {"Anti-gravity", How::Toy, "Sandbox/Anti-gravity", true, true, static_cast<int>(Toy::AntiGravity)},
    {"Super punch", How::Toy, "Sandbox/Super punch", true, true, static_cast<int>(Toy::SuperPunch)},
    {"Vehicle gun", How::Toy, "Sandbox/Vehicle gun", true, true, static_cast<int>(Toy::VehicleGun)},
    {"Gravity gun", How::Toy, "Sandbox/Gravity gun", true, true, static_cast<int>(Toy::GravityGun)},
    {"Freeze gun", How::Toy, "Sandbox/Freeze gun", true, true, static_cast<int>(Toy::FreezeGun)},
    {"Zombies", How::Toy, "Sandbox/Zombies", false, true, static_cast<int>(Toy::Zombies)},
    {"Car rain", How::Toy, "Sandbox/Car rain", false, true, static_cast<int>(Toy::CarRain)},
    {"Tornado", How::Toy, "Sandbox/Tornado", false, true, static_cast<int>(Toy::Tornado)},
    {"Black hole", How::Toy, "Sandbox/Black hole", false, true, static_cast<int>(Toy::BlackHole)},
    {"Meteor shower", How::Toy, "Sandbox/Meteor shower", false, true, static_cast<int>(Toy::Meteors)},
    {"Chain explosions", How::Toy, "Sandbox/Chain explosions", false, true, static_cast<int>(Toy::ChainExplosions)},
    {"Fire trail", How::Toy, "Sandbox/Fire trail", false, true, static_cast<int>(Toy::FireTrail)},
    {"Riot", How::Riot, "World/Riot mode", false, true},
    {"Slow motion", How::SlowMotion, "World/Game speed", true, true},
    {"Drunk effect", How::Toggle, "Camera and HUD/Drunk effect", true, true},
    {"Night vision", How::Toggle, "Camera and HUD/Night vision", true, true},
    {"Thermal vision", How::Toggle, "Camera and HUD/Thermal vision", true, true},
    {"Everyone flees", How::Toggle, "NPCs/Everyone flees", true, true},
    {"Super jump", How::SuperJump, "Player/Super jump", true, true},
    {"Invisible", How::Invisible, "Player/Invisible", true, true},
    {"Blackout", How::Blackout, "World/Blackout", true, true},
    {"Everyone dances", How::Dance, "Animations/Standing", true, true},
    {"New weather", How::Weather, "World/Weather", true, false},
    {"Another hour", How::Hour, "World/Time", true, false},
    {"A vehicle for you", How::Vehicle, "Vehicles/Spawn vehicle", true, false},
    {"Fully healed", How::Heal, "Player/Heal and armor", true, false},
    {"Shockwave", How::Extra, "Sandbox/Shockwave", true, false, static_cast<int>(Op::Shockwave)},
    {"Ejector seat", How::Extra, "Sandbox/Ejector seat", false, false, static_cast<int>(Op::EjectorSeat)},
    {"Two more stars", How::Stars, "Player/Wanted level", false, false},
    {"Vehicles nearby explode", How::Use, "NPCs/Explode vehicles nearby", false, false},
};

double Seconds() {
    static const double rate = [] {
        LARGE_INTEGER f{};
        QueryPerformanceFrequency(&f);
        return static_cast<double>(f.QuadPart);
    }();
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    return static_cast<double>(now.QuadPart) / rate;
}

unsigned Dice() {
    static std::mt19937 random(std::random_device{}());
    return static_cast<unsigned>(random());
}

std::string Number(const char* format, double value) {
    char text[48];
    std::snprintf(text, sizeof(text), format, value);
    return text;
}

}  // namespace

void Gta6Game::AddFunPages(std::vector<GamePage>& pages) {
    pages.push_back({kPage, brand::kWorld, Icon::SectionWorld, "World"});
}

void Gta6Game::AddFunOptions(std::vector<GameOption>& options) {
    using K = GameOption::Kind;
    const auto toggle = [&](const char* page, const char* label, const char* help) {
        options.push_back(GameOption{page, label, help, K::Toggle, {}});
    };
    const auto action = [&](const char* page, const char* label, const char* help) {
        options.push_back(GameOption{page, label, help, K::Action, {}});
    };
    const auto choice = [&](const char* page, const char* label, const char* help, Labels choices) {
        options.push_back(GameOption{page, label, help, K::Choice, std::move(choices), true});
    };
    toggle(kPage, "Chaos mode", "A surprise every so often, with a countdown on screen. Not saved");
    options.back().saved = false;
    choice(kPage, "How often", "The time between two surprises", {"Every 30 seconds", "Every 15 seconds", "Every minute", "Every 2 minutes"});
    choice(kPage, "How wild", "Which surprises can come: all of them, or only those that can't hurt you", {"Everything", "Only harmless ones"});
    action(kPage, "A surprise now", "One of Chaos mode's surprises right away, with Chaos mode on or off");
    action(kPage, "Survive the police",
           "Five stars, and a clock until you lose them or die. Select again to stop");
    action(kPage, "Your records", "Your best times and jumps, on screen for ten seconds");
    action(kPage, "Forget your records", "Clears every record; Select twice within 3 s");

    toggle("Vehicles", "Drag timer", "On screen: 0-100, 0-200, 400 m, top speed and your braking from 100, from each standing start");
    toggle("Vehicles", "Jump meter", "Each jump's air time, length and height, when you land");
    toggle("Vehicles", "Cruise control", "Let go of the accelerator and the vehicle keeps that speed, until you brake");
    Labels limits;
    for (int limit : kLimits) limits.push_back(limit == 0 ? "Off" : std::to_string(limit) + " km/h");
    choice("Vehicles", "Speed limiter", "The vehicle you drive never goes faster than this", std::move(limits));

    toggle("Player", "Run indoors", "Your character runs inside buildings where the game makes you walk");
    toggle("Player", "Back to where you fell", "After you die outside a mission, you're taken back to the place once you're up again");

    action("Saved vehicles", "Name this vehicle", "Gives the vehicle kept in the place picked above a name of yours; empty takes it away");
    action("Wardrobe", "Name this outfit", "Gives the outfit kept in the place picked above a name of yours; empty takes it away");
    action("Weapons", "Name this loadout", "Gives the weapons kept in the place picked above a name of yours; empty takes it away");
}

bool Gta6Game::SupportsFun(const std::string& key, bool& known) {
    known = true;
    if (key == "Challenges/Survive the police") return actions_.CanWanted() && actions_.CanLife();
    if (key.rfind(kPage, 0) == 0) return actions_.Hooked();
    if (key == "Vehicles/Drag timer") return actions_.CanPlayerVehicle() && player_.Located();
    if (key == "Vehicles/Jump meter") return actions_.CanPlayerVehicle() && player_.Located() && actions_.CanAir();
    if (key == "Vehicles/Cruise control" || key == "Vehicles/Speed limiter") return actions_.CanBrakes();
    if (key == "Player/Run indoors") return Supports("Vehicles/Seatbelt");  // the same native
    if (key == "Player/Back to where you fell") return actions_.CanLife() && actions_.CanTeleport();
    if (key == "Weapons/Name this loadout") return Supports("Weapons/Save loadout");
    known = false;
    return false;
}

bool Gta6Game::SetFun(const std::string& key, bool on) {
    if (key == kChaos) {
        if (!on) EndSurprise();
        return true;
    }
    if (key == "Player/Run indoors") {
        KeepRunIndoors(on);
        return true;
    }
    if (key == "Player/Back to where you fell") {
        if (on) actions_.KeepReturn();
        return true;
    }
    // Read each frame where they're used (StepFun).
    return key == "Vehicles/Drag timer" || key == "Vehicles/Jump meter" || key == "Vehicles/Cruise control";
}

bool Gta6Game::UseFun(const std::string& key, int, std::string& notice) {
    if (key == kHowOften || key == kHowWild || key == "Vehicles/Speed limiter") return true;
    if (key == "Challenges/A surprise now") {
        if (!StartSurprise()) notice = "No surprise can come right now";
    } else if (key == "Challenges/Survive the police") {
        if (survival_.On()) {
            survival_.Stop();
            notice = "Survive the police: stopped";
        } else {
            survival_.Start();
            actions_.SetWanted(5);
            notice = "Survive the police: here they come";
        }
    } else if (key == "Challenges/Your records") {
        ReadMyRecords();
        recordsUntil_ = records_.empty() ? 0.0 : Seconds() + 10.0;
        if (records_.empty()) notice = "No records yet";
    } else if (key == "Challenges/Forget your records") {
        const double now = Seconds();
        if (now - forgetArmedAt_ > 3.0) {
            forgetArmedAt_ = now;
            notice = "Select it again within 3 s to clear every record";
        } else {
            forgetArmedAt_ = -10.0;
            records_.clear();
            recordsRead_ = true;
            WriteText("records.txt", {});
            notice = "Records cleared";
        }
    } else if (key == "Saved vehicles/Name this vehicle") {
        notice = NamePlace("vehicle", Pick("Saved vehicles/Garage place"), garage_);
    } else if (key == "Wardrobe/Name this outfit") {
        notice = NamePlace("outfit", Pick("Wardrobe/Outfit place"), looks_);
    } else if (key == "Weapons/Name this loadout") {
        notice = NamePlace("loadout", Pick("Weapons/Loadout place"), loadouts_);
    } else {
        return false;
    }
    return true;
}

// ---------- Names of what you keep ----------

std::string Gta6Game::PlaceName(const char* what, std::size_t place) const {
    const auto it = placeNames_.find(std::string(what) + "." + std::to_string(place + 1));
    return it == placeNames_.end() ? std::string() : it->second;
}

void Gta6Game::SetPlaceName(const char* what, std::size_t place, const std::string& name) {
    const std::string key = std::string(what) + "." + std::to_string(place + 1);
    if (PlaceName(what, place) == name) return;
    if (name.empty()) {
        placeNames_.erase(key);
    } else {
        placeNames_[key] = name;
    }
    WriteText("names.txt", WriteNames(placeNames_));
}

std::string Gta6Game::NamePlace(const char* what, int pick, const std::vector<SavedSet>& sets) {
    const auto place = static_cast<std::size_t>(std::max(0, pick));
    if (place >= sets.size() || sets[place].Empty()) return "That place is empty";
    std::string name = PlaceName(what, place);
    if (!RequestText("Name", name)) return {};
    name = CleanName(name);
    SetPlaceName(what, place, name);
    ShowSaved();
    return name.empty() ? "Name taken away" : "Named: " + name;
}

bool Gta6Game::WriteText(const char* name, const std::string& text) {
    // A temporary file first, so a crash mid-save can't leave half of it.
    const auto target = dataFolder_ / name, temporary = dataFolder_ / (std::string(name) + ".tmp");
    std::error_code error;
    {
        std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
        out << text;
        if (!out) {
            log::Write(std::string("Couldn't write ") + name);
            return false;
        }
    }
    std::filesystem::rename(temporary, target, error);
    if (error) log::Write(std::string("Couldn't replace ") + name + ": " + error.message());
    return !error;
}

// ---------- Records ----------

void Gta6Game::ReadMyRecords() {
    if (recordsRead_) return;
    recordsRead_ = true;
    records_ = ReadRecords(ReadTextFile("records.txt"));
}

bool Gta6Game::Record(const char* name, double value, bool lowerWins) {
    ReadMyRecords();
    if (!KeepBest(records_, name, value, lowerWins)) return false;
    WriteText("records.txt", WriteRecords(records_));
    return true;
}

double Gta6Game::Best(const char* name) {
    ReadMyRecords();
    const auto it = records_.find(name);
    return it == records_.end() ? 0.0 : it->second;
}

// ---------- Chaos mode ----------

bool Gta6Game::StartSurprise() {
    if (!inPlay_ || actions_.InScene()) return false;
    EndSurprise();
    const bool gentle = Pick(kHowWild) == 1;
    std::vector<bool> can;
    for (const Surprise& s : kSurprises) {
        bool now = true;
        if (s.how == How::Vehicle) now = !catalog_.empty();
        if (s.how == How::SlowMotion) now = !TimeScaleYours();
        if (s.how == How::Extra && s.toy == static_cast<int>(Op::EjectorSeat)) now = InVehicle();
        can.push_back(now && (s.harmless || !gentle) && Supports(s.key));
    }
    const int pick = PickSurprise(can, lastSurprise_, Dice());
    if (pick < 0) return false;
    lastSurprise_ = pick;
    const Surprise& s = kSurprises[static_cast<std::size_t>(pick)];
    surpriseLeft_ = s.lasts ? std::min(kLongest, Asked(kChaos) ? kEvery[std::clamp(Pick(kHowOften), 0, 3)] * 0.9 : kLongest) : 3.0;
    surprise_ = pick;
    log::Write(std::string("Chaos mode: ") + s.label);
    switch (s.how) {
        case How::Weather: SetWeather(WeatherTypes()[Dice() % WeatherTypes().size()].id); break;
        case How::Hour: SetTime(static_cast<int>(Dice() % 24), 0); break;
        case How::Vehicle: {
            const VehicleCategory& kind = catalog_[Dice() % catalog_.size()];
            // In front of you, whatever Spawn inside says: you may be driving.
            if (!kind.models.empty()) actions_.Spawn(ModelKey(kind.models[Dice() % kind.models.size()].id), false);
            break;
        }
        case How::Stars: actions_.SetWanted(std::min(5, WantedLevel() + 2)); break;
        case How::Heal: HealPlayer(); break;
        case How::Dance: actions_.Extra(Op::Animation, Joaat("STAND_DANCE_TWERK"), A::kAnimateEveryone); break;
        case How::Extra: actions_.Extra(static_cast<Op>(s.toy)); break;
        case How::Use: UseGameOption(s.key, 0); break;
        default: break;  // kept up each frame (KeepSurprise)
    }
    return true;
}

// What lasts is asked for each frame, as an option left on would be; it ends
// by itself once it isn't, and one you have on yourself stays on.
void Gta6Game::KeepSurprise() {
    if (surprise_ < 0) return;
    const Surprise& s = kSurprises[static_cast<std::size_t>(surprise_)];
    switch (s.how) {
        case How::Toy: actions_.KeepToy(static_cast<Toy>(s.toy)); break;
        case How::Toggle: SetGameOption(s.key, true); break;
        case How::Riot: actions_.KeepRiot(false); break;
        case How::SlowMotion:
            if (!TimeScaleYours()) HoldTimeScale(0.4f);
            break;
        case How::SuperJump: SuperJumpThisFrame(); break;
        case How::Invisible: SetInvisible(true); break;
        case How::Blackout: SetBlackout(true); break;
        default: break;
    }
}

void Gta6Game::EndSurprise() {
    if (surprise_ >= 0 && kSurprises[static_cast<std::size_t>(surprise_)].how == How::Dance) {
        actions_.Extra(Op::Animation, 0, A::kAnimateEveryone);
    }
    surprise_ = -1;
    surpriseLeft_ = 0.0;
}

// ---------- Every frame ----------

void Gta6Game::StepFun() {
    const double now = Seconds(), dt = std::clamp(now - funAt_, 0.0, 1.0);
    funAt_ = now;
    const bool waits = !inPlay_ || actions_.InScene();

    if (Asked(kChaos)) {
        if (chaos_.Step(dt, waits, kEvery[std::clamp(Pick(kHowOften), 0, 3)])) StartSurprise();
    } else {
        chaos_.Reset();
    }
    if (surprise_ >= 0 && !waits) {
        surpriseLeft_ -= dt;
        if (surpriseLeft_ <= 0.0) {
            EndSurprise();
        } else {
            KeepSurprise();
        }
    }

    if (survival_.On()) {
        actions_.WatchLife();
        if (!inPlay_) {
            survival_.Stop();
        } else if (!actions_.InScene()) {
            const Survival::End end = survival_.Step(dt, WantedLevel(), actions_.Life() == A::kDead);
            const std::string time = ClockText(survival_.Seconds());
            if (end == Survival::End::NoStars) {
                notices_.push_back("The stars didn't come: turn Never wanted off, or go out on the street");
            } else if (end != Survival::End::None) {
                const bool best = Record("survive", survival_.Seconds(), false);
                notices_.push_back((end == Survival::End::Escaped ? "You lost the police after " : "The police got you after ") + time);
                if (best) notices_.push_back("New record: " + time);
            }
        }
    }

    const bool drag = Asked("Vehicles/Drag timer"), jumps = Asked("Vehicles/Jump meter");
    const bool driving = (drag || jumps) && inPlay_ && InVehicle();
    if (jumps && driving) actions_.WatchAir();
    Vec3 at;
    if (driving && PlayerPosition(at)) {
        const Spot3 p{at.x, at.y, at.z};
        if (drag) {
            const unsigned done = drag_.Step(now, p);
            const DragTimer::Run& run = drag_.Now();
            const auto keep = [&](unsigned what, const char* name, double value, bool lowerWins) {
                if ((done & what) != 0 && Record(name, value, lowerWins)) dragBest_ = now + 5.0;
            };
            keep(DragTimer::kTo100, "to100", run.to100, true);
            keep(DragTimer::kTo200, "to200", run.to200, true);
            keep(DragTimer::kTo400m, "to400m", run.to400m, true);
            keep(DragTimer::kBraked, "brake", run.brake, true);
        }
        if (jumps && jump_.Step(now, p, actions_.InAir(), true)) {
            jumpShown_ = now + 7.0;
            const bool longest = Record("jump_metres", jump_.Last().metres, false);
            const bool highest = Record("jump_height", jump_.Last().height, false);
            const bool airtime = Record("jump_seconds", jump_.Last().seconds, false);
            jumpBest_ = longest || highest || airtime;
        }
    } else if (drag || jumps) {
        drag_.Reset();
        jump_.Step(now, {}, false, false);
    }

    const bool cruise = Asked("Vehicles/Cruise control");
    const int limit = kLimits[std::clamp(Pick("Vehicles/Speed limiter"), 0, static_cast<int>(std::size(kLimits)) - 1)];
    if ((cruise || limit != 0) && inPlay_ && InVehicle()) {
        bool gas = false, brake = false;
        PedalsHeld(gas, brake);
        actions_.SetCruise(cruise, static_cast<float>(limit) / 3.6f, gas, brake);
    } else {
        actions_.SetCruise(false, 0.0f, false, false);
    }
}

// ---------- On screen ----------

void Gta6Game::DrawFun() {
    const bool chaos = Asked(kChaos);
    const double now = Seconds();
    const bool drag = Asked("Vehicles/Drag timer") && InVehicle(), jump = now < jumpShown_;
    if (!chaos && surprise_ < 0 && !survival_.On() && !drag && !jump && now >= recordsUntil_) return;

    // Laid out for 16:9 and kept that wide against the screen's height (text is sized by it).
    const float wide = std::clamp((16.0f / 9.0f) / std::max(0.5f, overlay_.AspectRatio()), 0.3f, 2.5f);
    constexpr float kLine = 0.024f;
    const auto panel = [&](float left, float top, float width, const Labels& lines, bool center, brand::Rgba first) {
        overlay_.Box(left, top, width, static_cast<float>(lines.size()) * kLine + 0.012f, brand::kBackground);
        for (std::size_t i = 0; i < lines.size(); ++i) {
            const float y = top + 0.005f + static_cast<float>(i) * kLine;
            overlay_.Label(lines[i], center ? left + width * 0.5f : left + 0.008f, y, 0.24f, i == 0 ? first : brand::kText,
                           center ? TextAlign::Center : TextAlign::Left, left + width - 0.006f);
        }
    };

    float top = 0.055f;
    if (chaos || surprise_ >= 0) {
        Labels lines;
        if (surprise_ >= 0) lines.push_back(lang::Tr(kSurprises[static_cast<std::size_t>(surprise_)].label));
        if (chaos) {
            // Whole seconds: the screen is only drawn again when they change.
            lines.push_back(lang::Tr("Next surprise in") + " " + std::to_string(static_cast<int>(std::ceil(chaos_.Left()))) + " s");
        }
        const float width = std::min(0.18f * wide, 0.9f);
        panel(0.5f - width * 0.5f, top, width, lines, true, surprise_ >= 0 ? brand::kAccent : brand::kText);
        top += static_cast<float>(lines.size()) * kLine + 0.02f;
    }
    if (survival_.On()) {
        Labels lines{lang::Tr("Survive the police") + "  " + ClockText(survival_.Seconds())};
        if (const double best = Best("survive"); best > 0.0) lines.push_back(lang::Tr("Best") + "  " + ClockText(best));
        const float width = std::min(0.18f * wide, 0.9f);
        panel(0.5f - width * 0.5f, top, width, lines, true, brand::kAccent);
    }
    const float width = std::min(0.18f * wide, 0.9f), left = 1.0f - 0.02f - width;
    float bottom = 0.80f;  // over the speedometer
    if (drag) {
        const DragTimer::Run& run = drag_.Now();
        const auto row = [&](const char* what, double value, const char* format, const char* record) {
            std::string line = lang::Tr(what) + "  " + (value > 0.0 ? Number(format, value) : std::string("-"));
            if (const double best = Best(record); best > 0.0) line += "   (" + Number(format, best) + ")";
            return line;
        };
        Labels lines{lang::Tr(now < dragBest_ ? "New record!" : drag_.Running() ? "Timing" : drag_.Ready() ? "Ready: go" : "Stop to start")};
        if (drag_.Running()) lines[0] += "  " + Number("%.1f s", drag_.Elapsed(now));
        lines.push_back(row("0-100 km/h", run.to100, "%.2f s", "to100"));
        lines.push_back(row("0-200 km/h", run.to200, "%.2f s", "to200"));
        lines.push_back(row("400 m", run.to400m, "%.2f s", "to400m"));
        lines.push_back(lang::Tr("Top speed") + "  " + Number("%.0f km/h", run.top * 3.6));
        lines.push_back(row("Braking from 100", run.brake, "%.1f m", "brake"));
        const float height = static_cast<float>(lines.size()) * kLine + 0.012f;
        panel(left, bottom - height, width, lines, false, brand::kAccent);
        bottom -= height + 0.01f;
    }
    if (jump) {
        const JumpMeter::Jump& j = jump_.Last();
        const Labels lines{lang::Tr(jumpBest_ ? "Jump: new record!" : "Jump"), lang::Tr("Air time") + "  " + Number("%.1f s", j.seconds),
                           lang::Tr("Length") + "  " + Number("%.0f m", j.metres), lang::Tr("Height") + "  " + Number("%.1f m", j.height)};
        const float height = static_cast<float>(lines.size()) * kLine + 0.012f;
        panel(left, bottom - height, width, lines, false, brand::kAccent);
    }
    if (now < recordsUntil_) {
        struct Line {
            const char* name;
            const char* label;
            const char* format;  // nullptr: a clock
        };
        static constexpr Line kLines[] = {
            {"survive", "Survive the police", nullptr}, {"to100", "0-100 km/h", "%.2f s"},     {"to200", "0-200 km/h", "%.2f s"},
            {"to400m", "400 m", "%.2f s"},              {"brake", "Braking from 100", "%.1f m"}, {"jump_seconds", "Air time", "%.1f s"},
            {"jump_metres", "Length", "%.0f m"},        {"jump_height", "Height", "%.1f m"},
        };
        Labels lines{lang::Tr("Your records")};
        for (const Line& line : kLines) {
            const double best = Best(line.name);
            if (best > 0.0) lines.push_back(lang::Tr(line.label) + "  " + (line.format == nullptr ? ClockText(best) : Number(line.format, best)));
        }
        const float w = std::min(0.24f * wide, 0.9f);
        panel(0.5f - w * 0.5f, 0.3f, w, lines, true, brand::kAccent);
    }
}

}  // namespace vicex::gta6
