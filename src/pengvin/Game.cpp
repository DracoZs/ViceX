#include "pengvin/Game.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <initializer_list>
#include <iterator>
#include <locale>
#include <set>
#include <sstream>
#include <system_error>
#include <utility>

#include "core/Lang.h"
#include "core/Version.h"
#include "gta6/GameLists.h"
#include "gta6/NativeHashes.h"
#include "gta6/Upright.h"

namespace vicex::pengvin {

namespace native = vicex::gta6::native;
namespace nat = vicex::gta6::nat;
using gta6::Joaat;

namespace {

// From PengVIn's own cheat menu (mods/cheat-menu, title build 1.0.2.1).
constexpr std::uint64_t kSetClockTime = 0x04D21127C5AD3A60;   // (hour, minute, 0, 0)
constexpr std::uint64_t kSetWeatherType = 0x01F6A4A5A6E8B0E5;  // (name hash, 1, 1, 0, 0, 0, 0)
constexpr std::uint64_t kSetVehicleFixed = 0x562E51A9867EED7D;
constexpr std::uint64_t kClockHours = 0x3D4E6E6637D30DF7, kGetWanted = 0xF6740262543ACD06;

constexpr const char* kInVehicle = "Get in a vehicle first";
constexpr double kLapseMs = 750.0;

// What the options below keep up: a command on you, your vehicle, your last
// vehicle or the world, with a fixed value (…Is) or the option's (…Float).
template <std::uint64_t H, std::uint64_t V> void MeIs(Script& s, float) { s.OnMe(H, V); }
template <std::uint64_t H, std::uint64_t V> void CarIs(Script& s, float) { s.OnCar(H, V); }
template <std::uint64_t H, std::uint64_t V> void LastIs(Script& s, float) { s.OnLastCar(H, V); }
template <std::uint64_t H, std::uint64_t V> void WorldIs(Script& s, float) { s.Call(H, {V}); }
template <std::uint64_t H, std::uint64_t V> void IndexIs(Script& s, float) { s.Call(H, {s.MyIndex(), V}); }
template <std::uint64_t H> void MeFloat(Script& s, float v) { s.OnMe(H, Bits(v)); }
template <std::uint64_t H> void CarFloat(Script& s, float v) { s.OnCar(H, Bits(v)); }
template <std::uint64_t H> void WorldFloat(Script& s, float v) { s.Call(H, {Bits(v)}); }
template <std::uint64_t H> void WorldNormal(Script& s, float) { s.Call(H, {Bits(1.0f)}); }
template <std::uint64_t H> void MeNormal(Script& s, float) { s.OnMe(H, Bits(1.0f)); }
template <std::uint64_t H> void CarNormal(Script& s, float) { s.OnCar(H, Bits(1.0f)); }

bool PlainName(const std::string& name, const char* ending) {
    const std::string end = ending;
    if (name.size() <= end.size() || name.size() > 64 || name.compare(name.size() - end.size(), end.size(), end) != 0) return false;
    return std::all_of(name.begin(), name.end() - static_cast<std::ptrdiff_t>(end.size()), [](char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_';
    });
}

// A temporary file first, so a crash mid-save can't leave a broken one.
bool WriteWhole(const std::filesystem::path& target, const std::string& text) {
    std::error_code error;
    std::filesystem::create_directories(target.parent_path(), error);
    auto temporary = target;
    temporary += ".tmp";
    {
        std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
        file << text;
        file.close();
        if (!file) return false;
    }
    std::filesystem::rename(temporary, target, error);
    return !error;
}

bool ReadWhole(const std::filesystem::path& path, std::uintmax_t most, std::string& text) {
    std::error_code error;
    const auto size = std::filesystem::file_size(path, error);
    if (error || size > most) return false;
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    text.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    return true;
}

std::string Trim(std::string text) {
    text.erase(0, std::min(text.size(), text.find_first_not_of(" \t")));
    text.erase(text.find_last_not_of(" \t") + 1);
    return text;
}

void AppendUtf8(std::string& to, std::uint32_t c) {
    if (c < 0x80) {
        to += static_cast<char>(c);
    } else if (c < 0x800) {
        to += static_cast<char>(0xC0 | c >> 6);
        to += static_cast<char>(0x80 | (c & 0x3F));
    } else if (c < 0x10000) {
        to += static_cast<char>(0xE0 | c >> 12);
        to += static_cast<char>(0x80 | (c >> 6 & 0x3F));
        to += static_cast<char>(0x80 | (c & 0x3F));
    } else {
        to += static_cast<char>(0xF0 | c >> 18);
        to += static_cast<char>(0x80 | (c >> 12 & 0x3F));
        to += static_cast<char>(0x80 | (c >> 6 & 0x3F));
        to += static_cast<char>(0x80 | (c & 0x3F));
    }
}

// The core's own options that need the game, and the commands each needs. An
// option isn't shown when PengVIn's game doesn't have all of them. Weapon
// options whose commands do nothing in this game build aren't listed.
struct Need {
    const char* key;
    std::initializer_list<std::uint64_t> commands;
};
const Need kCoreNeeds[] = {
    {"Player/God mode", {native::kSetEntityInvincible}},
    {"Player/Never wanted", {native::kClearPlayerWantedLevel, kGetWanted}},
    {"Player/Never ragdoll", {nat::kSetPedCanRagdoll}},
    {"Player/Unlimited stamina", {nat::kChangePedStamina}},
    {"Player/Super jump", {native::kIsPedJumping, native::kGetEntityForwardVector, native::kSetEntityVelocity}},
    {"Player/Fast run", {nat::kSetPedMoveRateOverride}},
    {"Player/Invisible", {nat::kSetEntityVisible}},
    {"Player/Heal and armor", {native::kGetEntityMaxHealth, native::kSetEntityHealth}},
    {"Player/Fix everything", {native::kGetEntityMaxHealth, native::kSetEntityHealth, native::kClearPlayerWantedLevel,
                               nat::kSetVehicleOnGroundProperly, kSetVehicleFixed}},
    {"Player/Clean up", {nat::kClearPedBloodDamage, nat::kClearPedWetness, nat::kClearPedEnvDirt}},
    {"Player/Unlimited breath", {nat::kSetPedMaxTimeUnderwater}},
    {"Player/Fly mode", {native::kGetEntityCoords, native::kFreezeEntityPosition, native::kSetEntityCoords, native::kGetGameplayCamRot}},
    {"Vehicles/Spawn vehicle", {native::kGetEntityCoords, native::kGetEntityForwardVector}},
    {"Spawner/Spawn inside", {native::kGetClosestVehicle, native::kSetPedIntoVehicle, native::kGetEntityModel}},
    {"Vehicles/Repair", {kSetVehicleFixed}},
    {"Vehicles/Flip upright", {nat::kSetVehicleOnGroundProperly}},
    {"Vehicles/Wash", {nat::kSetVehicleDirtLevel}},
    {"Vehicles/Max performance", {nat::kSetVehicleCheatPowerIncrease}},
    {"Vehicles/Speed boost", {nat::kSetVehicleForwardSpeed}},
    {"Vehicles/Delete vehicle", {nat::kSetEntityAsMissionEntity, nat::kDeleteEntity}},
    {"Vehicles/Invincible vehicle", {native::kSetEntityInvincible, nat::kSetEntityCanBeDamaged}},
    {"Vehicles/Bulletproof tires", {nat::kSetVehicleTyresCanBurst}},
    {"Vehicles/Seatbelt", {nat::kSetPedConfigFlag}},
    {"Vehicles/Stay on bike", {nat::kSetPedCanBeKnockedOffVehicle}},
    {"Vehicles/Horn boost", {native::kIsControlPressed, native::kGetEntitySpeed, native::kSetVehicleForwardSpeed}},
    {"Weapons/Give all weapons", {nat::kGiveWeaponCollectionToPed}},
    {"Weapons/Remove all weapons", {nat::kGiveWeaponCollectionToPed, nat::kRemoveAllPedAmmo}},
    {"World/Time", {kSetClockTime}},
    {"World/Freeze time", {kSetClockTime, kClockHours}},
    {"World/Weather", {kSetWeatherType}},
    {"World/Atmosphere", {kSetWeatherType, nat::kSetWindSpeed}},
    {"World/Game speed", {nat::kSetTimeScale}},
    {"World/Slow while the menu is open", {nat::kSetTimeScale}},
    {"World/Blackout", {nat::kDisableFarLights}},
    {"World/No traffic", {nat::kVehicleDensityThisFrame, nat::kRandomVehicleDensityThisFrame, nat::kParkedVehicleDensityThisFrame}},
    {"World/No pedestrians", {nat::kPedDensityThisFrame, nat::kScenarioPedDensityThisFrame}},
    {"World/Riot mode", {nat::kSetRelationshipBetweenGroups}},
    {"World/Clear area", {nat::kClearArea}},
    {"Teleport/To waypoint", {native::kIsWaypointActive, native::kGetWaypointCoords, native::kGetGroundZAndNormal,
                              native::kFreezeEntityPosition, native::kSetEntityCoords}},
    {"Teleport/Landmarks", {native::kGetGroundZAndNormal, native::kFreezeEntityPosition, native::kSetEntityCoords}},
    {"Teleport/Forward", {native::kGetEntityCoords, native::kGetEntityForwardVector, native::kSetEntityCoords}},
    {"Teleport/Save location", {native::kGetEntityCoords}},
    {"Teleport/Name location", {native::kGetEntityCoords}},
    {"Teleport/Go to location", {native::kFreezeEntityPosition, native::kSetEntityCoords}},
    {"Teleport/Last vehicle", {native::kGetPlayersLastVehicle, native::kSetPedIntoVehicle}},
    {"Display/Speedometer", {native::kGetEntitySpeed}},
    {"Display/Speed units", {native::kGetEntitySpeed}},
    {"Display/Coordinates", {native::kGetEntityCoords}},
    {"Settings/Chase colors when wanted", {kGetWanted}},
};

const Need* CoreNeed(const std::string& key) {
    for (const Need& need : kCoreNeeds) {
        if (key == need.key) return &need;
    }
    return nullptr;
}

}  // namespace

// ---------- ViceX's own rows for GTA VI ----------
// The same names, help and picks as on Windows (Gta6Game::GameOptions), so
// settings, profiles, add-ons and translations carry over.

struct Game::Option {
    const char* page;
    const char* label;
    const char* help;
    GameOption::Kind kind;
    std::vector<std::string> choices;
    bool live;
    std::vector<std::uint64_t> commands;
    void (*set)(Game&, bool);                 // a toggle
    std::string (*use)(Game&, int);           // an action or a choice
    std::string key;
};

const std::vector<Game::Option>& Game::Options() {
    using K = GameOption::Kind;
    using Labels = std::vector<std::string>;
    using Commands = std::vector<std::uint64_t>;
    const auto toggle = [](const char* page, const char* label, const char* help, Commands commands, void (*set)(Game&, bool)) {
        return Option{page, label, help, K::Toggle, {}, false, std::move(commands), set, nullptr, std::string(page) + "/" + label};
    };
    const auto action = [](const char* page, const char* label, const char* help, Commands commands, std::string (*use)(Game&, int)) {
        return Option{page, label, help, K::Action, {}, false, std::move(commands), nullptr, use, std::string(page) + "/" + label};
    };
    const auto choice = [](const char* page, const char* label, const char* help, Labels choices, bool live, Commands commands,
                           std::string (*use)(Game&, int)) {
        return Option{page, label, help, K::Choice, std::move(choices), live, std::move(commands), nullptr, use,
                      std::string(page) + "/" + label};
    };
    const auto proof = [](Game& g, bool) { g.KeepProofs(); };
    const auto nothing = [](Game&, int) { return std::string(); };           // KeepPicks and the drawings look at it
    const auto drawn = [](Game&, bool) {};
    const Labels attitudes{"Friendly", "Neutral", "Hostile"};
    static const std::vector<Option> options{
        // ----- Player -----
        toggle("Player", "Bulletproof", "Bullets don't hurt you", {nat::kSetEntityProofs}, proof),
        toggle("Player", "Fireproof", "Fire doesn't hurt you", {nat::kSetEntityProofs}, proof),
        toggle("Player", "Explosion-proof", "Explosions don't hurt you", {nat::kSetEntityProofs}, proof),
        toggle("Player", "No fall or crash damage", "Falls and crashes don't hurt you", {nat::kSetEntityProofs}, proof),
        toggle("Player", "Melee-proof", "Punches and melee weapons don't hurt you", {nat::kSetEntityProofs}, proof),
        toggle("Player", "Fast health regeneration", "Your health refills by itself a moment after you're hurt",
               {native::kGetEntityHealth, native::kGetEntityMaxHealth, native::kSetEntityHealth, native::kIsPedDeadOrDying},
               [](Game& g, bool on) { if (on) g.script_.Regenerate(); }),
        choice("Player", "Max health", "The most health you can have, and you healed to it; Select applies it",
               {"200 (the game's own)", "500", "1,000", "2,500", "5,000"}, false, {native::kSetPedMaxHealth, native::kSetEntityHealth},
               [](Game& g, int pick) {
                   static constexpr std::uint64_t kHealths[] = {200, 500, 1000, 2500, 5000};
                   const std::uint64_t health = kHealths[std::clamp(pick, 0, 4)];
                   g.script_.Do([health](Script& s) {
                       const Ref me = s.Me();
                       s.Call(native::kSetPedMaxHealth, {me.a, me.b, health});
                       s.Call(native::kSetEntityHealth, {me.a, me.b, health, 0, 0, 0, 0});
                   });
                   return "Max health: " + std::to_string(health);
               }),
        action("Player", "Restore all vitals", "Every vital the game keeps (health, armour and the rest) back to full",
               {native::kGetPedVitalMax, native::kSetPedVital, native::kGetEntityMaxHealth, native::kSetEntityHealth},
               [](Game& g, int) {
                   g.script_.Do([](Script& s) { s.FillVitals(); });
                   return std::string("Vitals restored");
               }),
        toggle("Player", "Keep vitals full", "Your vitals are topped up twice a second",
               {native::kGetPedVitalMax, native::kSetPedVital, native::kGetEntityMaxHealth, native::kSetEntityHealth},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::Vitals);
                   g.script_.Hold(HoldId::Vitals, 30, 0.0f, [](Script& s, float) { s.FillVitals(); });
               }),
        toggle("Player", "Unlimited special ability", "Your special ability stays charged", {nat::kChargeSpecialAbility},
               [](Game& g, bool on) {
                   if (!on) {
                       g.script_.Release(HoldId::Focus0);
                       return g.script_.Release(HoldId::Focus1);
                   }
                   g.script_.Hold(HoldId::Focus0, 15, 0.0f, [](Script& s, float) {
                       const Ref me = s.Me();
                       s.Call(nat::kChargeSpecialAbility, {me.a, me.b, 0, Bits(100.0f), 1, 0});
                   });
                   g.script_.Hold(HoldId::Focus1, 30, 0.0f, [](Script& s, float) {
                       const Ref me = s.Me();
                       s.Call(nat::kChargeSpecialAbility, {me.a, me.b, 1, Bits(1.0f), 0, 0});
                   });
               }),
        action("Player", "Use special ability", "Starts your special ability now", {nat::kActivateSpecialAbility},
               [](Game& g, int) {
                   g.script_.Do([](Script& s) { s.OnMe(nat::kActivateSpecialAbility, 0); });
                   return std::string();
               }),
        action("Player", "Refill focus", "Fills the Focus meter (slow motion while you aim) now", {nat::kChargeSpecialAbility},
               [](Game& g, int) {
                   g.script_.Do([](Script& s) {
                       const Ref me = s.Me();
                       for (int i = 0; i < 4; ++i) s.Call(nat::kChargeSpecialAbility, {me.a, me.b, 0, Bits(100.0f), 1, 0});
                   });
                   return std::string("Focus refilled");
               }),
        choice("Player", "Jump height", "How high Super jump throws you", {"11 m", "5 m", "20 m", "35 m", "50 m"}, true,
               {native::kIsPedJumping, native::kSetEntityVelocity}, nothing),
        toggle("Player", "Jump forward", "Super jump throws you as far ahead as up, the way you face",
               {native::kIsPedJumping, native::kSetEntityVelocity}, drawn),
        toggle("Player", "Freeze yourself", "You can't move from where you stand", {native::kFreezeEntityPosition},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::Freeze);
                   g.script_.Hold(HoldId::Freeze, 30, 0.0f, MeIs<native::kFreezeEntityPosition, 1>, MeIs<native::kFreezeEntityPosition, 0>);
               }),
        toggle("Player", "No gravity", "You don't fall", {nat::kSetPedGravity},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::NoGravity);
                   g.script_.Hold(HoldId::NoGravity, 30, 0.0f, MeIs<nat::kSetPedGravity, 0>, MeIs<nat::kSetPedGravity, 1>);
               }),
        toggle("Player", "No collision", "You pass through walls, vehicles and the ground: use it with Fly mode",
               {nat::kSetEntityCollision},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::NoCollision);
                   g.script_.Hold(HoldId::NoCollision, 30, 0.0f,
                                  [](Script& s, float) { const Ref me = s.Me(); s.Call(nat::kSetEntityCollision, {me.a, me.b, 0, 0, 0}); },
                                  [](Script& s, float) { const Ref me = s.Me(); s.Call(nat::kSetEntityCollision, {me.a, me.b, 1, 0, 0}); });
               }),
        toggle("Player", "Air jump", "Press jump again in the air to jump higher",
               {native::kIsControlPressed, native::kIsEntityInAir, native::kGetEntityForwardVector, native::kSetEntityVelocity},
               [](Game& g, bool on) { if (on) g.script_.AirJump(); }),
        choice("Player", "Run speed", "How fast you move on foot", {"Normal", "Quick", "Fast", "Very fast"}, true,
               {nat::kSetPedMoveRateOverride}, nothing),
        choice("Player", "Opacity", "How see-through you are", {"Normal", "75%", "50%", "25%"}, true,
               {nat::kSetEntityAlpha, nat::kResetEntityAlpha}, nothing),
        action("Player", "Launch into the air", "Throws you high up and forward",
               {native::kGetEntityForwardVector, native::kSetEntityVelocity},
               [](Game& g, int) {
                   if (g.now_.inVehicle) return std::string("Get out of the vehicle first");
                   g.script_.Launch(25.0f, 4.0f);
                   return std::string();
               }),
        // ----- Vehicles -----
        choice("Vehicles", "Doors of your last vehicle", "Locks or unlocks your vehicle from wherever you are; Select applies it",
               {"Unlock", "Lock"}, false, {nat::kSetVehicleDoorsLocked, native::kGetPlayersLastVehicle},
               [](Game& g, int pick) {
                   g.script_.Do([pick](Script& s) { s.OnLastCar(nat::kSetVehicleDoorsLocked, pick == 1 ? 2 : 1); });
                   return std::string(pick == 1 ? "Your vehicle is locked" : "Your vehicle is unlocked");
               }),
        action("Vehicles", "Bring last vehicle", "Your last vehicle, in front of you",
               {native::kGetPlayersLastVehicle, native::kGetOffsetInWorldCoords, native::kSetEntityCoords},
               [](Game& g, int) {
                   g.script_.BringLastVehicle();
                   return std::string();
               }),
        action("Vehicles", "No key needed", "Unlocks the vehicle you're in and turns off its immobilizer, so it starts without cloning its key",
               {nat::kSetVehicleDoorsLocked, nat::kClearImmobilizerA, nat::kClearImmobilizerB},
               [](Game& g, int) {
                   if (!g.now_.inVehicle) return std::string(kInVehicle);
                   g.script_.Do([](Script& s) {
                       s.OnCar(nat::kSetVehicleDoorsLocked, 1);
                       s.OnCar(nat::kClearImmobilizerA, 0);
                       s.OnCar(nat::kClearImmobilizerB, 0);
                   });
                   return std::string();
               }),
        toggle("Vehicles", "Unlimited nitrous", "The vehicle you're in keeps its nitrous full (cars fitted with nitrous)",
               {nat::kSetNitrousLevel},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::Nitrous);
                   g.script_.Hold(HoldId::Nitrous, 10, 1.0f, CarFloat<nat::kSetNitrousLevel>);
               }),
        action("Vehicles", "Refill nitrous", "Fills the nitrous of the vehicle you're in (cars fitted with nitrous)",
               {nat::kSetNitrousLevel},
               [](Game& g, int) {
                   if (!g.now_.inVehicle) return std::string(kInVehicle);
                   g.script_.Do([](Script& s) { s.OnCar(nat::kSetNitrousLevel, Bits(1.0f)); });
                   return std::string("Nitrous refilled");
               }),
        choice("Vehicles", "Engine power", "How much stronger the engine of every vehicle you drive is",
               {"Normal", "2x", "3x", "5x", "10x"}, true, {nat::kSetVehicleCheatPowerIncrease}, nothing),
        choice("Vehicles", "Top speed boost", "How much faster every vehicle you drive can go",
               {"Normal", "+20%", "+40%", "+60%", "+100%"}, true, {nat::kModifyVehicleTopSpeed}, nothing),
        choice("Vehicles", "Grip", "Presses the vehicle you drive onto the road, more as it goes faster (not boats or aircraft)",
               {"Normal", "2x", "3x", "4x", "5x"}, true, {native::kGetEntitySpeed, native::kIsEntityInAir}, nothing),
        action("Vehicles", "Fix tires", "Repairs every tire of the vehicle you're in", {nat::kSetVehicleTyreFixed},
               [](Game& g, int) {
                   if (!g.now_.inVehicle) return std::string(kInVehicle);
                   g.script_.Do([](Script& s) { for (std::uint64_t t = 0; t < 8; ++t) s.OnCar(nat::kSetVehicleTyreFixed, t); });
                   return std::string("Tires fixed");
               }),
        action("Vehicles", "Delete last spawned", "Removes the last vehicle you spawned, wherever it is",
               {nat::kSetEntityAsMissionEntity, nat::kDeleteEntity, native::kGetEntityModel},
               [](Game& g, int) {
                   g.script_.DeleteSpawned(false);
                   return std::string();
               }),
        action("Vehicles", "Explode last vehicle", "Blows up your last vehicle (with you in it, if you are)",
               {native::kExplodeVehicle, native::kGetPlayersLastVehicle},
               [](Game& g, int) {
                   g.script_.Do([](Script& s) {
                       if (const Ref car = s.LastCar()) s.Call(native::kExplodeVehicle, {car.a, car.b, 1, 0, 0, 0});
                   });
                   return std::string();
               }),
        choice("Vehicles", "Engine", "Starts or stops the engine; Select applies it", {"On", "Off"}, false,
               {nat::kSetVehicleEngineOn},
               [](Game& g, int pick) {
                   if (!g.now_.inVehicle) return std::string(kInVehicle);
                   const std::uint64_t on = pick == 0 ? 1 : 0;
                   g.script_.Do([on](Script& s) {
                       if (const Ref car = s.Car()) s.Call(nat::kSetVehicleEngineOn, {car.a, car.b, on, 1, 1 - on});
                   });
                   return std::string(on != 0 ? "Engine on" : "Engine off");
               }),
        action("Vehicles", "Stop dead", "Your vehicle stops at once", {nat::kSetVehicleForwardSpeed},
               [](Game& g, int) {
                   if (!g.now_.inVehicle) return std::string(kInVehicle);
                   g.script_.Do([](Script& s) {
                       if (const Ref car = s.Car()) s.Call(nat::kSetVehicleForwardSpeed, {car.a, car.b, Bits(0.0f), 0});
                   });
                   return std::string();
               }),
        choice("Vehicles", "Vehicle jump", "The vehicle you drive hops this high, keeping its speed; Select jumps",
               {"2 m", "3 m", "5 m", "8 m"}, false, {native::kSetEntityVelocity},
               [](Game& g, int pick) {
                   static constexpr float kHeights[] = {2.0f, 3.0f, 5.0f, 8.0f};
                   g.script_.VehicleJump(kHeights[std::clamp(pick, 0, 3)]);
                   return std::string();
               }),
        toggle("Vehicles", "No vehicle damage", "Your vehicle doesn't dent, its lights don't break and it doesn't catch fire",
               {nat::kSetVehicleStrong, nat::kSetVehicleCanBeVisiblyDamaged, nat::kSetVehicleHasUnbreakableLights,
                nat::kSetDisableVehicleEngineFires, nat::kSetDisableVehiclePetrolTankFires},
               [](Game& g, bool on) {
                   Script& s = g.script_;
                   if (!on) {
                       for (HoldId id : {HoldId::CarStrong, HoldId::CarVisible, HoldId::CarLights, HoldId::CarEngineFire, HoldId::CarTankFire}) s.Release(id);
                       return;
                   }
                   s.Hold(HoldId::CarStrong, 30, 0, CarIs<nat::kSetVehicleStrong, 1>, LastIs<nat::kSetVehicleStrong, 0>);
                   s.Hold(HoldId::CarVisible, 30, 0, CarIs<nat::kSetVehicleCanBeVisiblyDamaged, 0>, LastIs<nat::kSetVehicleCanBeVisiblyDamaged, 1>);
                   s.Hold(HoldId::CarLights, 30, 0, CarIs<nat::kSetVehicleHasUnbreakableLights, 1>, LastIs<nat::kSetVehicleHasUnbreakableLights, 0>);
                   s.Hold(HoldId::CarEngineFire, 30, 0, CarIs<nat::kSetDisableVehicleEngineFires, 1>, LastIs<nat::kSetDisableVehicleEngineFires, 0>);
                   s.Hold(HoldId::CarTankFire, 30, 0, CarIs<nat::kSetDisableVehiclePetrolTankFires, 1>, LastIs<nat::kSetDisableVehiclePetrolTankFires, 0>);
               }),
        toggle("Vehicles", "Auto repair", "Your vehicle's engine, body and fuel tank are kept whole",
               {nat::kSetVehicleEngineHealth, nat::kSetVehicleBodyHealth, nat::kSetVehiclePetrolTankHealth},
               [](Game& g, bool on) {
                   Script& s = g.script_;
                   if (!on) {
                       for (HoldId id : {HoldId::RepairEngine, HoldId::RepairBody, HoldId::RepairTank}) s.Release(id);
                       return;
                   }
                   s.Hold(HoldId::RepairEngine, 30, 1000.0f, CarFloat<nat::kSetVehicleEngineHealth>);
                   s.Hold(HoldId::RepairBody, 30, 1000.0f, CarFloat<nat::kSetVehicleBodyHealth>);
                   s.Hold(HoldId::RepairTank, 30, 1000.0f, CarFloat<nat::kSetVehiclePetrolTankHealth>);
               }),
        choice("Vehicles", "Lights", "Your vehicle's lights; Select applies it", {"Normal", "Off", "On", "Full beam"}, false,
               {nat::kSetVehicleLights},
               [](Game& g, int pick) {
                   if (!g.now_.inVehicle) return std::string(kInVehicle);
                   g.script_.Do([pick](Script& s) { s.OnCar(nat::kSetVehicleLights, static_cast<std::uint64_t>(std::clamp(pick, 0, 3))); });
                   return std::string();
               }),
        choice("Vehicles", "Doors", "Opens or closes your vehicle's doors; Select applies it",
               {"Open all", "Close all", "Driver's", "Front passenger's", "Hood", "Trunk"}, false,
               {nat::kSetVehicleDoorOpen, nat::kSetVehicleDoorsShut},
               [](Game& g, int pick) {
                   if (!g.now_.inVehicle) return std::string(kInVehicle);
                   g.script_.Do([pick](Script& s) {
                       const Ref car = s.Car();
                       if (!car) return;
                       if (pick == 1) {
                           s.Call(nat::kSetVehicleDoorsShut, {car.a, car.b, 1});
                           return;
                       }
                       static constexpr int kDoors[] = {-1, -1, 0, 1, 4, 5};
                       const int door = kDoors[std::clamp(pick, 0, 5)];
                       for (int d = 0; d < 6; ++d) {
                           if (door < 0 || d == door) s.Call(nat::kSetVehicleDoorOpen, {car.a, car.b, static_cast<std::uint64_t>(d), 0, 1});
                       }
                   });
                   return std::string();
               }),
        choice("Vehicles", "Indicators", "Your vehicle's turn signals; Select applies it", {"Off", "Left", "Right", "Hazards"}, false,
               {nat::kSetVehicleIndicatorLights},
               [](Game& g, int pick) {
                   if (!g.now_.inVehicle) return std::string(kInVehicle);
                   g.script_.Do([pick](Script& s) {
                       const Ref car = s.Car();
                       if (!car) return;
                       s.Call(nat::kSetVehicleIndicatorLights, {car.a, car.b, 1, pick == 1 || pick == 3 ? 1u : 0u});
                       s.Call(nat::kSetVehicleIndicatorLights, {car.a, car.b, 0, pick == 2 || pick == 3 ? 1u : 0u});
                   });
                   return std::string();
               }),
        toggle("Vehicles", "Keep engine running", "Your vehicle's engine keeps running when you get out",
               {nat::kSetVehicleKeepEngineOn, native::kGetPlayersLastVehicle},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::KeepEngine);
                   g.script_.Hold(HoldId::KeepEngine, 60, 0, LastIs<nat::kSetVehicleKeepEngineOn, 1>, LastIs<nat::kSetVehicleKeepEngineOn, 0>);
               }),
        toggle("Vehicles", "No vehicle gravity", "Your vehicle doesn't fall", {nat::kSetVehicleGravity, native::kGetPlayersLastVehicle},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::CarGravity);
                   g.script_.Hold(HoldId::CarGravity, 30, 0, LastIs<nat::kSetVehicleGravity, 0>, LastIs<nat::kSetVehicleGravity, 1>);
               }),
        // ----- Spawner -----
        action("Spawner", "Delete all spawned", "Every vehicle ViceX spawned this session goes (not the one you're in)",
               {nat::kSetEntityAsMissionEntity, nat::kDeleteEntity, native::kGetEntityModel},
               [](Game& g, int) {
                   g.script_.DeleteSpawned(true);
                   return std::string();
               }),
        toggle("Spawner", "Despawn previous", "A new spawn takes the one spawned before it away (unless you're in it)",
               {nat::kSetEntityAsMissionEntity, nat::kDeleteEntity}, [](Game& g, bool on) { if (on) g.script_.DespawnPrevious(); }),
        action("Spawner", "Spawn by name", "Type a vehicle's model name (as vehicles.txt lists them), or its key as 0x..., to spawn it",
               {native::kGetEntityCoords, native::kGetEntityForwardVector},
               [](Game& g, int) {
                   std::string name;
                   if (!g.RequestText("Vehicle model name", name)) return std::string();
                   name = Trim(name);
                   if (name.empty()) return std::string();
                   const bool key = name.rfind("0x", 0) == 0 || name.rfind("0X", 0) == 0;
                   return g.Spawn(key ? std::strtoull(name.c_str() + 2, nullptr, 16) : gta6::ModelKey(name), name, 0);
               }),
        // ----- Weapons -----
        action("Weapons", "Drop current weapon", "Drops the weapon in your hands", {nat::kMakePedDropWeapon},
               [](Game& g, int) {
                   g.script_.Do([](Script& s) { const Ref me = s.Me(); s.Call(nat::kMakePedDropWeapon, {me.a, me.b, 1, 0, 0, 0}); });
                   return std::string();
               }),
        // ----- World -----
        choice("World", "Time of day", "Sets the clock; Select applies it",
               {"Dawn (6:00)", "Morning (9:00)", "Noon (12:00)", "Afternoon (16:00)", "Dusk (19:30)", "Midnight (0:00)"}, false,
               {kSetClockTime},
               [](Game& g, int pick) {
                   static constexpr int kTimes[][2] = {{6, 0}, {9, 0}, {12, 0}, {16, 0}, {19, 30}, {0, 0}};
                   const auto& t = kTimes[std::clamp(pick, 0, 5)];
                   g.SetTime(t[0], t[1]);
                   return std::string();
               }),
        choice("World", "Rain", "How hard it rains; Select applies it", {"Weather's own", "None", "Light", "Heavy"}, false,
               {nat::kSetTransitionTimecycleModifier, nat::kClearTimecycleModifier, nat::kSetTimecycleModifierStrength},
               [](Game& g, int pick) {
                   g.SetRainModule(gta6::kRainModules[std::clamp(pick, 0, 3)]);
                   return std::string();
               }),
        choice("World", "Wind", "How hard the wind blows; Select applies it", {"Weather's own", "Calm", "Breezy", "Storm"}, false,
               {nat::kSetWindSpeed},
               [](Game& g, int pick) {
                   const float speed = gta6::kWindSpeeds[std::clamp(pick, 0, 3)];
                   g.script_.Do([speed](Script& s) { s.Call(nat::kSetWindSpeed, {Bits(speed)}); });
                   return std::string();
               }),
        action("World", "Lightning", "A bolt of lightning, now", {nat::kForceLightningFlash},
               [](Game& g, int) {
                   g.script_.Do([](Script& s) { s.Call(nat::kForceLightningFlash, {}); });
                   return std::string();
               }),
        choice("World", "Waves", "How rough the sea is; Select applies it",
               {"Weather's own", "Flat calm", "Choppy", "Rough", "Hurricane swell"}, false, {nat::kOverrideOceanBeaufort},
               [](Game& g, int pick) {
                   static constexpr std::uint64_t kBeaufort[] = {0, 1, 4, 7, 12};
                   const std::uint64_t force = kBeaufort[std::clamp(pick, 0, 4)];
                   g.script_.Do([force](Script& s) { s.Call(nat::kOverrideOceanBeaufort, {force, force == 0 ? 0u : 1u}); });
                   return std::string();
               }),
        choice("World", "Traffic density", "How many cars drive around", {"Game's own", "None", "Low", "Half"}, true,
               {nat::kVehicleDensityThisFrame, nat::kRandomVehicleDensityThisFrame, nat::kParkedVehicleDensityThisFrame}, nothing),
        choice("World", "Pedestrian density", "How many people walk around", {"Game's own", "None", "Low", "Half"}, true,
               {nat::kPedDensityThisFrame, nat::kScenarioPedDensityThisFrame}, nothing),
        toggle("World", "Ghost town", "No traffic and no people, and the area around you cleared every few seconds",
               {nat::kVehicleDensityThisFrame, nat::kRandomVehicleDensityThisFrame, nat::kParkedVehicleDensityThisFrame,
                nat::kPedDensityThisFrame, nat::kScenarioPedDensityThisFrame, nat::kClearArea},
               [](Game& g, bool on) {
                   if (!on) return;
                   g.TrafficOffThisFrame();
                   g.PedestriansOffThisFrame();
                   g.ClearEveryFewSeconds();
               }),
        toggle("World", "Keep area clear", "People and cars around you cleared every few seconds (not you and yours)",
               {nat::kClearArea}, [](Game& g, bool on) { if (on) g.ClearEveryFewSeconds(); }),
        toggle("World", "No trains", "No trains run", {nat::kSetRandomTrains},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::NoTrains);
                   g.script_.Hold(HoldId::NoTrains, 60, 0, WorldIs<nat::kSetRandomTrains, 0>, WorldIs<nat::kSetRandomTrains, 1>);
               }),
        toggle("World", "No boats", "No boats sail", {nat::kSetRandomBoats},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::NoBoats);
                   g.script_.Hold(HoldId::NoBoats, 60, 0, WorldIs<nat::kSetRandomBoats, 0>, WorldIs<nat::kSetRandomBoats, 1>);
               }),
        action("World", "Put out fires", "Every fire within 150 m goes out", {nat::kStopFireInRange},
               [](Game& g, int) {
                   g.script_.Do([](Script& s) {
                       Vec3 at;
                       if (s.Position(at)) s.Call(nat::kStopFireInRange, {Bits(at.x, at.y), Bits(at.z), Bits(150.0f)});
                   });
                   return std::string("Fires out");
               }),
        // ----- Teleport and partner -----
        action("Teleport", "To coordinates", "Type x y z (as Coordinates shows them) and go there",
               {native::kSetEntityCoords, native::kFreezeEntityPosition},
               [](Game& g, int) {
                   char at[64] = "";
                   if (g.now_.positionKnown) {
                       std::snprintf(at, sizeof(at), "%.1f %.1f %.1f", g.now_.position.x, g.now_.position.y, g.now_.position.z);
                   }
                   std::string text = at;
                   if (!g.RequestText("Teleport to x y z", text)) return std::string();
                   std::replace_if(text.begin(), text.end(), [](char c) { return c == ',' || c == ';'; }, ' ');
                   std::istringstream words(text);
                   words.imbue(std::locale::classic());
                   Vec3 to{};
                   if (!(words >> to.x >> to.y)) return std::string("Type the place as: x y z");
                   if (!(words >> to.z)) to.z = g.now_.positionKnown ? g.now_.position.z : 100.0f;
                   return std::string(g.TeleportTo(to) ? "On your way" : "Couldn't teleport");
               }),
        action("Teleport", "To the other character", "Takes you to the story's other character",
               {native::kSecondPlayerPed, native::kGetEntityCoords, native::kSetEntityCoords},
               [](Game& g, int) {
                   g.RememberSpot();
                   g.script_.Partner(false);
                   return std::string();
               }),
        action("Teleport", "Undo last teleport", "Back to where you were before your last teleport",
               {native::kSetEntityCoords, native::kFreezeEntityPosition},
               [](Game& g, int) {
                   if (!g.haveUndo_) return std::string("No teleport to undo yet");
                   const Vec3 back = g.undo_;
                   return std::string(g.TeleportTo(back) ? "Back where you were" : "Couldn't teleport");
               }),
        action("Partner", "Bring the other character", "The story's other character, next to you",
               {native::kSecondPlayerPed, native::kGetOffsetInWorldCoords, native::kSetEntityCoords},
               [](Game& g, int) {
                   g.script_.Partner(true);
                   return std::string();
               }),
        toggle("Partner", "Other character invincible", "The story's other character can't be hurt",
               {native::kSecondPlayerPed, native::kSetEntityInvincible},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::PartnerGod);
                   g.script_.Hold(HoldId::PartnerGod, 60, 0,
                                  [](Script& s, float) { if (const Ref o = s.Other()) s.Call(native::kSetEntityInvincible, {o.a, o.b, 1}); },
                                  [](Script& s, float) { if (const Ref o = s.Other()) s.Call(native::kSetEntityInvincible, {o.a, o.b, 0}); });
               }),
        // ----- NPCs -----
        toggle("NPCs", "Everyone ignores you", "Nobody reacts to you: police, gangs or people in the street",
               {nat::kSetEveryoneIgnorePlayer, native::kGetPlayerIndex},
               [](Game& g, bool on) {
                   if (!on) {
                       g.script_.Release(HoldId::EveryoneIgnoresIndex);
                       return g.script_.Release(HoldId::EveryoneIgnoresPed);
                   }
                   // Lists differ on whether it takes you or your number; the wrong one names nobody.
                   g.script_.Hold(HoldId::EveryoneIgnoresPed, 60, 0, MeIs<nat::kSetEveryoneIgnorePlayer, 1>, MeIs<nat::kSetEveryoneIgnorePlayer, 0>);
                   g.script_.Hold(HoldId::EveryoneIgnoresIndex, 60, 0, IndexIs<nat::kSetEveryoneIgnorePlayer, 1>, IndexIs<nat::kSetEveryoneIgnorePlayer, 0>);
               }),
        toggle("NPCs", "Everyone flees", "People in the street run from you", {nat::kSetAllRandomPedsFlee},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::Flee);
                   g.script_.Hold(HoldId::Flee, 1, 0, [](Script& s, float) { const Ref me = s.Me(); s.Call(nat::kSetAllRandomPedsFlee, {me.a, me.b}); });
               }),
        choice("NPCs", "Attitude of everyone",
               "How every group feels about you; Select applies it (Neutral is the closest to the game's own)", attitudes, false,
               {nat::kSetRelationshipBetweenGroups},
               [](Game& g, int pick) {
                   g.SetAttitude({gta6::kCopGroup, gta6::kCriminalGroup, gta6::kMilitaryGroup}, pick);
                   for (std::uint32_t group : gta6::kOtherGroups) g.SetAttitude({group}, pick);
                   return std::string();
               }),
        // ----- Police -----
        toggle("Police", "Police ignore you", "The police don't react to what you do", {nat::kSetPoliceIgnorePlayer, native::kGetPlayerIndex},
               [](Game& g, bool on) {
                   if (!on) {
                       g.script_.Release(HoldId::PoliceIgnoreIndex);
                       return g.script_.Release(HoldId::PoliceIgnorePed);
                   }
                   g.script_.Hold(HoldId::PoliceIgnorePed, 60, 0, MeIs<nat::kSetPoliceIgnorePlayer, 1>, MeIs<nat::kSetPoliceIgnorePlayer, 0>);
                   g.script_.Hold(HoldId::PoliceIgnoreIndex, 60, 0, IndexIs<nat::kSetPoliceIgnorePlayer, 1>, IndexIs<nat::kSetPoliceIgnorePlayer, 0>);
               }),
        choice("Police", "Max wanted level", "The most stars the police can give you; Select applies it",
               {"5 stars (normal)", "4 stars", "3 stars", "2 stars", "1 star", "No stars"}, false, {nat::kSetMaxWantedLevel},
               [](Game& g, int pick) {
                   const int stars = 5 - std::clamp(pick, 0, 5);
                   g.script_.Do([stars](Script& s) { s.Call(nat::kSetMaxWantedLevel, {static_cast<std::uint64_t>(stars)}); });
                   return stars == 0 ? std::string("The police won't give you stars") : "Wanted level capped at " + std::to_string(stars);
               }),
        action("Police", "Clear wanted level", "Your stars go, once", {native::kClearPlayerWantedLevel},
               [](Game& g, int) {
                   g.script_.Do([](Script& s) { const Ref me = s.Me(); s.Call(native::kClearPlayerWantedLevel, {me.a, me.b}); });
                   return std::string();
               }),
        toggle("Police", "Never busted", "An arrest is undone as it starts",
               {native::kIsPedBeingArrested, native::kResetPlayerArrestState, native::kClearPedTasks, native::kClearPlayerWantedLevel},
               [](Game& g, bool on) { if (on) g.script_.NeverBusted(); }),
        toggle("Police", "No random police", "No police patrols appear around you", {nat::kSetCreateRandomCops},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::NoCops);
                   g.script_.Hold(HoldId::NoCops, 60, 0, WorldIs<nat::kSetCreateRandomCops, 0>, WorldIs<nat::kSetCreateRandomCops, 1>);
               }),
        toggle("Police", "No police dispatched", "No police are sent after you when you're wanted",
               {nat::kSetDispatchCopsForPlayer, native::kGetPlayerIndex},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::NoDispatch);
                   g.script_.Hold(HoldId::NoDispatch, 60, 0, IndexIs<nat::kSetDispatchCopsForPlayer, 0>, IndexIs<nat::kSetDispatchCopsForPlayer, 1>);
               }),
        choice("Police", "Police attitude", "How the police feel about you; Select applies it", attitudes, false,
               {nat::kSetRelationshipBetweenGroups}, [](Game& g, int pick) { g.SetAttitude({gta6::kCopGroup}, pick); return std::string(); }),
        choice("Police", "Gang attitude", "How criminals feel about you; Select applies it", attitudes, false,
               {nat::kSetRelationshipBetweenGroups}, [](Game& g, int pick) { g.SetAttitude({gta6::kCriminalGroup}, pick); return std::string(); }),
        choice("Police", "Military attitude", "How the military feels about you; Select applies it", attitudes, false,
               {nat::kSetRelationshipBetweenGroups}, [](Game& g, int pick) { g.SetAttitude({gta6::kMilitaryGroup}, pick); return std::string(); }),
        choice("Police", "Wanted difficulty", "How hard the police hunt you; Select applies it", {"Game's own", "Easy", "Hard"}, false,
               {nat::kSetWantedDifficulty, nat::kResetWantedDifficulty},
               [](Game& g, int pick) {
                   g.script_.Do([pick](Script& s) {
                       const Ref me = s.Me();
                       if (pick <= 0) s.Call(nat::kResetWantedDifficulty, {me.a, me.b});
                       else s.Call(nat::kSetWantedDifficulty, {me.a, me.b, Bits(pick == 1 ? 0.0f : 1.0f)});
                   });
                   return std::string();
               }),
        // ----- Display -----
        toggle("Display", "Waypoint marker", "The map's waypoint on the screen, with how far it is",
               {native::kIsWaypointActive, native::kGetWaypointCoords, native::kGetScreenCoordFromWorldCoord},
               [](Game& g, bool on) { if (on) g.script_.WatchMark(); }),
        choice("Camera and HUD", "Crosshair", "A crosshair of ViceX's in the middle of the screen",
               {"Off", "Dot", "Cross", "Circle", "Cross and dot"}, true, {}, nothing),
        choice("Camera and HUD", "Crosshair color", "The crosshair's color", {"White", "Red", "Green", "Cyan", "Yellow", "Pink"}, true,
               {}, nothing),
        choice("Camera and HUD", "Crosshair size", "The crosshair's size", {"Small", "Medium", "Large"}, true, {}, nothing),
        toggle("Camera and HUD", "Cinematic bars", "Black bars at the top and bottom of the screen", {}, drawn),
        toggle("Camera and HUD", "No camera shake", "The camera doesn't shake", {nat::kStopGameplayCamShaking},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::NoShake);
                   g.script_.Hold(HoldId::NoShake, 1, 0, WorldIs<nat::kStopGameplayCamShaking, 1>);
               }),
        toggle("Camera and HUD", "Drunk effect", "You walk and see as if drunk", {nat::kSetPedIsDrunk},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::Drunk);
                   g.script_.Hold(HoldId::Drunk, 60, 0, MeIs<nat::kSetPedIsDrunk, 1>, MeIs<nat::kSetPedIsDrunk, 0>);
               }),
        choice("Camera and HUD", "Screen filter strength", "How strong the game's screen filters are",
               {"Game's own", "None", "Half", "Double"}, true, {nat::kSetTimecycleModifierStrength}, nothing),
        action("Camera and HUD", "Clear screen effects", "Ends the screen effects showing now",
               {nat::kAnimpostfxStopAll, nat::kClearTimecycleModifier},
               [](Game& g, int) {
                   g.script_.Do([](Script& s) {
                       s.Call(nat::kAnimpostfxStopAll, {});
                       s.Call(nat::kClearTimecycleModifier, {});
                   });
                   return std::string();
               }),
        toggle("Camera and HUD", "Reveal the map", "Clears the fog from the map and minimap while on; what you discovered stays as it was",
               {nat::kSetMinimapHideFow},
               [](Game& g, bool on) {
                   if (!on) return g.script_.Release(HoldId::RevealMap);
                   g.script_.Hold(HoldId::RevealMap, 30, 0, WorldIs<nat::kSetMinimapHideFow, 1>, WorldIs<nat::kSetMinimapHideFow, 0>);
               }),
        choice("Camera and HUD", "Minimap zoom", "How much of the city the minimap shows", {"Game's own", "Near", "Far", "Very far"}, true,
               {nat::kSetRadarZoomToDistance, nat::kSetRadarZoom}, nothing),
        toggle("Camera and HUD", "Player monitor", "Your health, vitals, stars, position and speed on screen", {native::kGetEntityHealth}, drawn),
        toggle("Camera and HUD", "Performance monitor", "Frames per second and the game's memory on screen", {}, drawn),
        // ----- Radio -----
        action("Radio", "Next song", "Skips to the next song on the radio you're listening to", {nat::kSkipRadioForward},
               [](Game& g, int) {
                   g.script_.Do([](Script& s) { s.Call(nat::kSkipRadioForward, {}); });
                   return std::string();
               }),
        action("Radio", "Turn the radio off", "Turns your radio off", {nat::kTurnPlayerRadioOff},
               [](Game& g, int) {
                   g.script_.Do([](Script& s) { s.Call(nat::kTurnPlayerRadioOff, {1}); });
                   return std::string();
               }),
        action("Radio", "Turn the radio on", "Turns your radio back on", {nat::kTurnPlayerRadioOn},
               [](Game& g, int) {
                   g.script_.Do([](Script& s) { s.Call(nat::kTurnPlayerRadioOn, {1}); });
                   return std::string();
               }),
        // ----- Tools -----
        action("Tools", "Game info", "ViceX's version and what it found in the game", {},
               [](Game& g, int) {
                   return std::string(kName) + " " + kVersion + " - natives found: " + std::to_string(g.script_.Found()) +
                          ", working in the game";
               }),
        action("Tools", "Export settings", "Copies your settings to vicex\\settings-export.ini", {},
               [](Game& g, int) {
                   std::error_code error;
                   std::filesystem::copy_file(g.data_ / "settings.ini", g.data_ / "settings-export.ini",
                                              std::filesystem::copy_options::overwrite_existing, error);
                   return std::string(error ? "Couldn't copy settings.ini" : "Saved vicex\\settings-export.ini");
               }),
    };
    return options;
}

const Game::Option* Game::Find(const std::string& key) {
    static const std::unordered_map<std::string, const Option*> byKey = [] {
        std::unordered_map<std::string, const Option*> map;
        for (const Option& option : Options()) map.emplace(option.key, &option);
        return map;
    }();
    const auto it = byKey.find(key);
    return it == byKey.end() ? nullptr : it->second;
}

Game::Game(Script& script, Input& input, const std::filesystem::path& mod, const std::filesystem::path& data)
    : script_(script), input_(input), mod_(mod), data_(data), screen_(mod) {
    for (const Need& need : kCoreNeeds) script_.Want(need.commands);
    for (const Option& option : Options()) {
        for (const std::uint64_t hash : option.commands) script_.Want({hash});
    }
    catalog_ = gta6::ReadVehicles({mod_ / "vehicles.txt"});
    spots_ = gta6::ReadSpots(mod_ / "locations.txt");
}

// ---------- What's here ----------

bool Game::Supports(const std::string& key) {
    // Rows that only lead to a page: the menu drops them when it's empty.
    static const std::set<std::string> kAlways{"World/NPCs", "World/Police", "Display/Camera and HUD", "Vehicles/Radio", "Tools/Rules",
                                               "Tools/Add-ons", "Display/Help line", "Display/FPS counter", "Display/Prompts",
                                               "Display/Turn all visuals off", "On now/Turn everything off"};
    // PengVIn gives mods no clipboard.
    static const std::set<std::string> kClipboard{"Rules/Copy my rules as text", "Add-ons/Add from the clipboard",
                                                  "Add-ons/Copy one as text"};
    if (kClipboard.count(key) != 0) return false;
    const auto all = [this](const auto& commands) {
        return std::all_of(commands.begin(), commands.end(), [this](std::uint64_t hash) { return script_.Has(hash); });
    };
    if (const Need* need = CoreNeed(key)) {
        if (key == "Vehicles/Spawn vehicle" && catalog_.empty()) return false;
        if (key == "Teleport/Landmarks" && spots_.empty()) return false;
        return all(need->commands);
    }
    if (const Option* option = Find(key)) return all(option->commands);
    if (kAlways.count(key) != 0 || key.rfind("Main menu/", 0) == 0) return true;
    if (key == "Spawner/Spawn with max performance") return false;
    if (key.rfind("Spawner/", 0) == 0 || OnSpawnerPage(catalog_, key)) return !catalog_.empty() && Supports("Vehicles/Spawn vehicle");
    for (const char* page : {"Settings/", "Hologram/", "Profiles/", "Rules/", "Add-ons/"}) {
        if (key.rfind(page, 0) == 0) return true;
    }
    return false;
}

std::string Game::WhyNot(const std::string& key) {
    if (catalog_.empty() && (key.rfind("Spawner/", 0) == 0 || key == "Vehicles/Spawn vehicle")) {
        return "Needs vicex\\vehicles.txt: reinstall ViceX";
    }
    if (spots_.empty() && key == "Teleport/Landmarks") return "Needs vicex\\locations.txt: reinstall ViceX";
    if (CoreNeed(key) != nullptr || Find(key) != nullptr) return "The game code it needs wasn't found in this game build";
    return "Not in ViceX for PengVIn yet";
}

std::vector<GamePage> Game::GamePages() {
    return {
        {"NPCs", brand::kWorld, Icon::SectionWorld, "World"},
        {"Police", brand::kWorld, Icon::SectionWorld, "World"},
        {"Camera and HUD", brand::kDisplay, Icon::SectionDisplay, "Display"},
        {"Radio", brand::kVehicles, Icon::SectionVehicles, "Vehicles"},
        {"Tools", brand::kFavorites, Icon::SectionTools, "", "ViceX"},
    };
}

std::vector<GameOption> Game::GameOptions() {
    std::vector<GameOption> rows;
    for (const Option& o : Options()) rows.push_back({o.page, o.label, o.help, o.kind, o.choices, o.live});
    return rows;
}

void Game::SetGameOption(const std::string& key, bool on) {
    const Option* option = Find(key);
    if (option == nullptr || option->set == nullptr) return;
    askedAt_[key] = on ? NowMs() : -1e9;
    option->set(*this, on);
}

std::string Game::UseGameOption(const std::string& key, int value) {
    const Option* option = Find(key);
    if (option == nullptr || option->use == nullptr) return {};
    if (option->kind == GameOption::Kind::Choice) picks_[key] = value;
    return option->use(*this, value);
}

bool Game::Asked(const char* key) const {
    const auto it = askedAt_.find(key);
    return it != askedAt_.end() && NowMs() - it->second < kLapseMs;
}

int Game::Pick(const char* key) const {
    const auto it = picks_.find(key);
    return it == picks_.end() ? 0 : std::max(0, it->second);
}

void Game::KeepPicks() {
    const auto at = [this](const char* key, std::initializer_list<float> values) {
        const auto i = std::min(static_cast<std::size_t>(Pick(key)), values.size() - 1);
        return *(values.begin() + static_cast<std::ptrdiff_t>(i));
    };
    // A choice's first pick is the game's own: nothing is kept for it.
    const auto keep = [this](const char* key, HoldId id, int every, float value, Script::Step on, Script::Step off) {
        if (Pick(key) != 0) script_.Hold(id, every, value, on, off);
        else script_.Release(id);
    };
    const float power = at("Vehicles/Engine power", {1, 2, 3, 5, 10}), top = at("Vehicles/Top speed boost", {0, 20, 40, 60, 100});
    keep("Vehicles/Engine power", HoldId::EnginePower, 1, power, CarFloat<nat::kSetVehicleCheatPowerIncrease>,
         CarNormal<nat::kSetVehicleCheatPowerIncrease>);
    keep("Vehicles/Top speed boost", HoldId::TopSpeed, 30, top, CarFloat<nat::kModifyVehicleTopSpeed>, CarIs<nat::kModifyVehicleTopSpeed, 0>);
    script_.SetGrip(at("Vehicles/Grip", {1, 2, 3, 4, 5}));
    const float traffic = at("World/Traffic density", {1.0f, 0.0f, 0.25f, 0.5f}), people = at("World/Pedestrian density", {1.0f, 0.0f, 0.25f, 0.5f});
    keep("World/Traffic density", HoldId::TrafficDensity, 1, traffic, WorldFloat<nat::kVehicleDensityThisFrame>, nullptr);
    keep("World/Traffic density", HoldId::RandomDensity, 1, traffic, WorldFloat<nat::kRandomVehicleDensityThisFrame>, nullptr);
    keep("World/Traffic density", HoldId::ParkedDensity, 1, traffic, WorldFloat<nat::kParkedVehicleDensityThisFrame>, nullptr);
    keep("World/Pedestrian density", HoldId::PedDensity, 1, people, WorldFloat<nat::kPedDensityThisFrame>, nullptr);
    keep("World/Pedestrian density", HoldId::ScenarioDensity, 1, people, WorldFloat<nat::kScenarioPedDensityThisFrame>, nullptr);
    keep("Camera and HUD/Minimap zoom", HoldId::RadarZoom, 1, at("Camera and HUD/Minimap zoom", {0, 150, 600, 1200}),
         WorldFloat<nat::kSetRadarZoomToDistance>, WorldIs<nat::kSetRadarZoom, 0>);
    keep("Camera and HUD/Screen filter strength", HoldId::Filter, 1, at("Camera and HUD/Screen filter strength", {1.0f, 0.0f, 0.5f, 2.0f}),
         WorldFloat<nat::kSetTimecycleModifierStrength>, WorldNormal<nat::kSetTimecycleModifierStrength>);
    keep("Player/Opacity", HoldId::Opacity, 30, at("Player/Opacity", {255, 191, 128, 64}),
         [](Script& s, float alpha) { const Ref me = s.Me(); s.Call(nat::kSetEntityAlpha, {me.a, me.b, static_cast<std::uint64_t>(alpha), 0}); },
         [](Script& s, float) { const Ref me = s.Me(); s.Call(nat::kResetEntityAlpha, {me.a, me.b}); });
    // Run speed: the legs up to 1.15 times, the rest a push (Script::StepRunBoost).
    const float fast = Asked("Player/Fast run") ? 1.45f : 1.0f, run = std::max(fast, at("Player/Run speed", {1.0f, 1.2f, 1.45f, 1.8f}));
    script_.SetRunBoost(run);
    if (run > 1.0f) {
        script_.Hold(HoldId::RunSpeed, 1, std::min(run, 1.15f), MeFloat<nat::kSetPedMoveRateOverride>, MeNormal<nat::kSetPedMoveRateOverride>);
    } else {
        script_.Release(HoldId::RunSpeed);
    }
}

// ---------- Player ----------

void Game::SetPlayerInvincible(bool on) {
    if (!on) return script_.Release(HoldId::God);
    script_.Hold(HoldId::God, 30, 0, MeIs<native::kSetEntityInvincible, 1>, MeIs<native::kSetEntityInvincible, 0>);
}

void Game::ClearWantedLevel() {
    // Every half second, and only when there are stars.
    script_.Hold(HoldId::NeverWanted, 30, 0, [](Script& s, float) {
        const Ref me = s.Me();
        Cells stars;
        if (s.Call(kGetWanted, {me.a, me.b}, &stars) && static_cast<std::uint32_t>(stars[0]) != 0) {
            s.Call(native::kClearPlayerWantedLevel, {me.a, me.b});
        }
    });
}

void Game::SuperJumpThisFrame() {
    static constexpr float kMetres[] = {11.5f, 5.0f, 20.0f, 35.0f, 50.0f};
    script_.SuperJump(kMetres[std::min(Pick("Player/Jump height"), 4)], Asked("Player/Jump forward"));
}

void Game::SetFastRun(bool on) { askedAt_["Player/Fast run"] = on ? NowMs() : -1e9; }

void Game::RestoreStaminaThisFrame() { script_.Hold(HoldId::Stamina, 20, 100.0f, MeFloat<nat::kChangePedStamina>); }

void Game::SetNeverRagdoll(bool on) {
    if (!on) {
        for (HoldId id : {HoldId::Ragdoll, HoldId::RagdollImpact, HoldId::RagdollBlock}) script_.Release(id);
        return;
    }
    script_.Hold(HoldId::Ragdoll, 1, 0, MeIs<nat::kSetPedCanRagdoll, 0>, MeIs<nat::kSetPedCanRagdoll, 1>);
    script_.Hold(HoldId::RagdollImpact, 1, 0, MeIs<nat::kSetPedCanRagdollFromPlayerImpact, 0>, MeIs<nat::kSetPedCanRagdollFromPlayerImpact, 1>);
    if (script_.Has(nat::kClearRagdollBlockingFlags)) {
        script_.Hold(HoldId::RagdollBlock, 1, 0, MeIs<nat::kSetRagdollBlockingFlags, nat::kRagdollBlockAll>,
                     MeIs<nat::kClearRagdollBlockingFlags, nat::kRagdollBlockAll>);
    }
}

void Game::SetInvisible(bool on) {
    if (!on) return script_.Release(HoldId::Invisible);
    script_.Hold(HoldId::Invisible, 30, 0, MeIs<nat::kSetEntityVisible, 0>, MeIs<nat::kSetEntityVisible, 1>);
}

void Game::HealPlayer() { script_.Do([](Script& s) { s.FillVitals(); }); }

void Game::CleanPlayer() {
    script_.Do([](Script& s) {
        const Ref me = s.Me();
        for (std::uint64_t hash : {nat::kClearPedBloodDamage, nat::kClearPedWetness, nat::kClearPedEnvDirt}) s.Call(hash, {me.a, me.b});
    });
}

void Game::SetUnlimitedBreath(bool on) {
    if (!on) return script_.Release(HoldId::Breath);
    script_.Hold(HoldId::Breath, 60, 100000.0f, MeFloat<nat::kSetPedMaxTimeUnderwater>,
                 [](Script& s, float) { s.OnMe(nat::kSetPedMaxTimeUnderwater, Bits(10.0f)); });
}

void Game::FlyThisFrame() {
    float forward = 0.0f, right = 0.0f, up = 0.0f;
    bool fast = false;
    if (!typing_) input_.FlyKeys(forward, right, up, fast);
    script_.Fly(forward, right, up, fast);
}

void Game::KeepProofs() {
    std::uint32_t bits = 0;
    for (const auto& [key, bit] : gta6::kProofs) {
        if (Asked(key)) bits |= bit;
    }
    if (bits == 0) return script_.Release(HoldId::Proofs);
    script_.Hold(HoldId::Proofs, 30, static_cast<float>(bits),
                 [](Script& s, float v) { const Ref me = s.Me(); s.Call(nat::kSetEntityProofs, {me.a, me.b, static_cast<std::uint64_t>(v), 0}); },
                 [](Script& s, float) { const Ref me = s.Me(); s.Call(nat::kSetEntityProofs, {me.a, me.b, 0, 0}); });
}

// ---------- Vehicles ----------

std::string Game::Spawn(std::uint64_t key, const std::string& name, int size) {
    script_.Spawn(key, size);
    return "Spawning " + name;
}

bool Game::SpawnVehicle(const std::string& modelId) {
    int size = 0;
    for (const VehicleCategory& category : catalog_) {
        if (std::none_of(category.models.begin(), category.models.end(), [&](const Choice& c) { return c.id == modelId; })) continue;
        if (category.name.rfind("Boats", 0) == 0) size = 1;
        if (category.name.rfind("Aircraft", 0) == 0) size = 2;
    }
    if (!now_.ready) return false;
    Spawn(gta6::ModelKey(modelId), modelId, size);
    return true;
}

bool Game::RepairVehicle() {
    if (!now_.inVehicle) return false;
    script_.Do([](Script& s) { if (const Ref car = s.Car()) s.Call(kSetVehicleFixed, {car.a, car.b}); });
    return true;
}

bool Game::FlipVehicle() {
    if (!now_.inVehicle) return false;
    script_.Do([](Script& s) {
        const Ref car = s.Car();
        if (!car) return;
        gta6::upright::PutUpright(car.a, car.b, 0.6f,
                                  [&s](std::uint64_t hash, std::initializer_list<std::uint64_t> args, std::uint64_t* out) {
                                      Cells cells;
                                      const bool ran = s.Call(hash, args, &cells);
                                      std::copy_n(cells.begin(), 4, out);
                                      return ran;
                                  });
    });
    return true;
}

bool Game::UpgradeVehicle() {
    if (!now_.inVehicle) return false;
    script_.Do([](Script& s) { s.OnCar(nat::kSetVehicleCheatPowerIncrease, Bits(1.8f)); });
    return true;
}

bool Game::CleanVehicle() {
    if (!now_.inVehicle) return false;
    script_.Do([](Script& s) { s.OnCar(nat::kSetVehicleDirtLevel, Bits(0.0f)); });
    return true;
}

bool Game::BoostVehicle() {
    if (!now_.inVehicle) return false;
    const float speed = std::max(now_.speed, 0.0f) + 20.0f;
    script_.Do([speed](Script& s) { if (const Ref car = s.Car()) s.Call(nat::kSetVehicleForwardSpeed, {car.a, car.b, Bits(speed), 0}); });
    return true;
}

bool Game::DeleteVehicle() {
    if (!now_.inVehicle) return false;
    script_.Do([](Script& s) { s.Delete(s.Car()); });
    return true;
}

void Game::SetVehicleInvincible(bool on) {
    if (!on) {
        script_.Release(HoldId::CarGod);
        return script_.Release(HoldId::CarDamage);
    }
    script_.Hold(HoldId::CarGod, 30, 0, CarIs<native::kSetEntityInvincible, 1>, LastIs<native::kSetEntityInvincible, 0>);
    script_.Hold(HoldId::CarDamage, 30, 0, CarIs<nat::kSetEntityCanBeDamaged, 0>, LastIs<nat::kSetEntityCanBeDamaged, 1>);
}

void Game::SetBulletproofTires(bool on) {
    if (!on) return script_.Release(HoldId::Tires);
    script_.Hold(HoldId::Tires, 60, 0, CarIs<nat::kSetVehicleTyresCanBurst, 0>, LastIs<nat::kSetVehicleTyresCanBurst, 1>);
}

void Game::SetSeatbelt(bool on) {
    if (!on) return script_.Release(HoldId::Seatbelt);
    // Config flag 32: you can go through the windscreen in a crash.
    script_.Hold(HoldId::Seatbelt, 60, 0,
                 [](Script& s, float) { const Ref me = s.Me(); s.Call(nat::kSetPedConfigFlag, {me.a, me.b, 32, 0}); },
                 [](Script& s, float) { const Ref me = s.Me(); s.Call(nat::kSetPedConfigFlag, {me.a, me.b, 32, 1}); });
}

void Game::SetStayOnBike(bool on) {
    if (!on) return script_.Release(HoldId::Bike);
    script_.Hold(HoldId::Bike, 5, 0, MeIs<nat::kSetPedCanBeKnockedOffVehicle, 1>, MeIs<nat::kSetPedCanBeKnockedOffVehicle, 0>);
}

bool Game::EnterLastVehicle() {
    script_.Do([](Script& s) {
        const Ref me = s.Me(), car = s.LastCar();
        if (!car) return s.Notice("You have no last vehicle");
        s.Call(native::kSetPedIntoVehicle, {me.a, me.b, car.a, car.b, ~0ull});  // the driver's seat
    });
    return true;
}

// ---------- Weapons ----------

void Game::GiveAllWeapons() {
    script_.Do([](Script& s) {
        const Ref me = s.Me();
        s.Call(nat::kGiveWeaponCollectionToPed, {me.a, me.b, Joaat(gta6::kLoadouts[0].name), Joaat(gta6::kLoadoutType)});
    });
}

void Game::RemoveAllWeapons() {
    // Only fists (or a knife) left, and no ammunition.
    script_.Do([](Script& s) {
        const Ref me = s.Me();
        s.Call(nat::kGiveWeaponCollectionToPed, {me.a, me.b, gta6::kFistsCollection, Joaat(gta6::kLoadoutType)});
        s.Call(nat::kRemoveAllPedAmmo, {me.a, me.b});
    });
}

// ---------- World ----------

void Game::SetTime(int hour, int minute) {
    const int at = std::clamp(hour, 0, 23) * 60 + std::clamp(minute, 0, 59);
    freezeAt_ = static_cast<float>(at);
    script_.Do([at](Script& s) { s.Call(kSetClockTime, {static_cast<std::uint64_t>(at / 60), static_cast<std::uint64_t>(at % 60), 0, 0}); });
}

void Game::FreezeTime(bool on) {
    // Called when it's switched; DrawExtras' frame keeps it up.
    if (on && !frozen_ && now_.hour >= 0) freezeAt_ = static_cast<float>(now_.hour * 60 + now_.minute);
    frozen_ = on;
    if (!on) script_.Release(HoldId::FreezeTime);
}

std::vector<Choice> Game::WeatherTypes() { return gta6::kWeathers; }

void Game::SetWeather(const std::string& weatherId) {
    const std::uint32_t hash = gta6::WeatherHash(weatherId);
    script_.Do([hash](Script& s) { s.Call(kSetWeatherType, {hash, 1, 1, 0, 0, 0, 0}); });
}

void Game::SetTimeScale(float scale) {
    if (std::fabs(scale - 1.0f) < 0.01f) return script_.Release(HoldId::TimeScale);
    script_.Hold(HoldId::TimeScale, 30, scale, WorldFloat<nat::kSetTimeScale>, WorldNormal<nat::kSetTimeScale>);
}

void Game::SetBlackout(bool on) {
    if (!on) return script_.Release(HoldId::Blackout);
    script_.Hold(HoldId::Blackout, 60, 0, WorldIs<nat::kDisableFarLights, 1>, WorldIs<nat::kDisableFarLights, 0>);
}

void Game::TrafficOffThisFrame() {
    script_.Hold(HoldId::Traffic, 1, 0.0f, WorldFloat<nat::kVehicleDensityThisFrame>);
    script_.Hold(HoldId::RandomTraffic, 1, 0.0f, WorldFloat<nat::kRandomVehicleDensityThisFrame>);
    script_.Hold(HoldId::ParkedTraffic, 1, 0.0f, WorldFloat<nat::kParkedVehicleDensityThisFrame>);
}

void Game::PedestriansOffThisFrame() {
    script_.Hold(HoldId::Peds, 1, 0.0f, WorldFloat<nat::kPedDensityThisFrame>);
    script_.Hold(HoldId::ScenarioPeds, 1, 0.0f, WorldFloat<nat::kScenarioPedDensityThisFrame>);
}

void Game::ClearArea() {
    script_.Do([](Script& s) {
        Vec3 at;
        if (s.Position(at)) s.Call(nat::kClearArea, {Bits(at.x, at.y), Bits(at.z), Bits(80.0f), gta6::kClearAreaFlags});
    });
}

void Game::ClearEveryFewSeconds() {
    const double now = NowMs();
    if (now - clearedAt_ < 5000.0) return;
    clearedAt_ = now;
    ClearArea();
}

void Game::SetRiotMode(bool on) {
    if (on == riot_) return;
    riot_ = on;
    // Every group against every other (5: hate), or back to neutral (3).
    std::vector<std::uint32_t> groups{gta6::kCopGroup, gta6::kCriminalGroup, gta6::kMilitaryGroup};
    groups.insert(groups.end(), std::begin(gta6::kOtherGroups), std::end(gta6::kOtherGroups));
    for (std::uint32_t a : groups) {
        for (std::uint32_t b : groups) {
            if (a != b) script_.SetRelation(on ? 5 : 3, a, b);
        }
    }
}

void Game::SetAttitude(std::initializer_list<std::uint32_t> groups, int pick) {
    const auto relation = static_cast<std::uint32_t>(gta6::kRelations[std::clamp(pick, 0, 2)]);
    for (std::uint32_t group : groups) {
        script_.SetRelation(relation, group, gta6::kPlayerGroup);
        script_.SetRelation(relation, gta6::kPlayerGroup, group);
    }
}

void Game::SetRainModule(const char* module) {
    const std::uint32_t hash = module == nullptr ? 0 : Joaat(module);
    script_.Do([hash](Script& s) {
        if (hash == 0) {
            s.Call(nat::kClearTimecycleModifier, {});
            return;
        }
        s.Call(nat::kSetTransitionTimecycleModifier, {hash, Bits(1.0f)});
        s.Call(nat::kSetTimecycleModifierStrength, {Bits(1.0f)});
    });
}

std::vector<Choice> Game::WeatherScenes() {
    std::vector<Choice> scenes;
    for (const auto& scene : gta6::kScenes) scenes.push_back({scene.id, scene.label});
    return scenes;
}

void Game::ApplyWeatherScene(const std::string& sceneId) {
    for (const auto& scene : gta6::kScenes) {
        if (sceneId != scene.id) continue;
        SetWeather(scene.weather);
        SetRainModule(scene.rain >= 0.5f ? "w_mod_precip_100_heavyrain" : scene.rain > 0.0f ? "w_mod_precip_100_drizzle" : nullptr);
        const float wind = scene.wind;
        const bool lightning = scene.lightning;
        script_.Do([wind, lightning](Script& s) {
            s.Call(nat::kSetWindSpeed, {Bits(wind)});
            if (lightning) s.Call(nat::kForceLightningFlash, {});
        });
    }
}

// ---------- Teleport ----------

void Game::RememberSpot() {
    if (!now_.positionKnown) return;
    undo_ = now_.position;
    haveUndo_ = true;
}

bool Game::TeleportToWaypoint() {
    if (!now_.waypoint) return false;
    RememberSpot();
    script_.GoToWaypoint();
    return true;
}

std::vector<Place> Game::Landmarks() {
    std::vector<Place> places;
    for (const auto& spot : spots_) places.push_back(spot.place);
    return places;
}

bool Game::TeleportForward(float metres) {
    if (!now_.ready) return false;
    RememberSpot();
    script_.GoForward(metres);
    return true;
}

bool Game::PlayerPosition(Vec3& position) {
    position = now_.position;
    return now_.positionKnown;
}

bool Game::TeleportTo(const Vec3& position) {
    if (!now_.ready || !std::isfinite(position.x) || !std::isfinite(position.y) || !std::isfinite(position.z)) return false;
    RememberSpot();
    // The landmarks' z of 0 means "on the ground there".
    script_.GoTo(position, position.z == 0.0f);
    return true;
}

Moment Game::Now() {
    Moment m;
    m.known = now_.ready;
    m.inVehicle = now_.inVehicle;
    m.dead = now_.dead;
    m.wanted = now_.wanted;
    m.hour = now_.hour;
    if (now_.health >= 0.0f && now_.maxHealth > 0.0f) m.health = std::clamp(now_.health / now_.maxHealth, 0.0f, 1.0f);
    return m;
}

// ---------- Files ----------

std::vector<std::pair<std::string, std::string>> Game::ReadAddOns() {
    // The ones that come with ViceX, then the player's, which win by name.
    std::map<std::string, std::string> files;
    for (const auto& folder : {mod_ / "addons", data_ / "addons"}) {
        std::error_code error;
        for (std::filesystem::directory_iterator it(folder, error), end; !error && it != end; it.increment(error)) {
            std::string text;
            if (it->path().extension() == ".txt" && files.size() < 200 && ReadWhole(it->path(), 64 * 1024, text)) {
                files[it->path().stem().u8string()] = std::move(text);
            }
        }
    }
    return {files.begin(), files.end()};
}

bool Game::WriteAddOnFile(const std::string& name, const std::string& text) {
    if (name.empty() || name.size() > 64 || name.find_first_of("/\\:.") != std::string::npos) return false;
    const auto path = data_ / "addons" / std::filesystem::u8path(name + ".txt");
    std::error_code error;
    return !std::filesystem::exists(path, error) && WriteWhole(path, text);
}

std::string Game::LoadSettings() {
    std::string text;
    if (ReadWhole(data_ / "settings.ini", 1 << 20, text)) {
        std::error_code error;  // as they were when ViceX started, in case a change goes wrong
        std::filesystem::copy_file(data_ / "settings.ini", data_ / "settings.ini.bak", std::filesystem::copy_options::overwrite_existing, error);
    }
    return text;
}

void Game::SaveSettings(const std::string& text) {
    if (!WriteWhole(data_ / "settings.ini", text)) script_.Log("Couldn't write settings.ini", PENGVIN_LOG_WARN);
}

bool Game::ReadProfileFile(const std::string& name, std::string& text) {
    return PlainName(name, ".ini") && ReadWhole(data_ / "profiles" / name, 256 * 1024, text);
}

bool Game::WriteProfileFile(const std::string& name, const std::string& text) {
    return PlainName(name, ".ini") && WriteWhole(data_ / "profiles" / name, text);
}

// ---------- The text box ----------

bool Game::RequestText(const std::string& title, std::string& text) {
    if (const auto it = answers_.find(title); it != answers_.end()) {
        text = it->second;
        return true;
    }
    if (!typing_) {
        typing_ = true;
        answered_ = false;
        typingTitle_ = title;
        typed_ = text;
    }
    return false;
}

void Game::Type(const std::vector<std::uint32_t>& letters, const Input::Edits& edits) {
    if (!typing_) return;
    for (int i = 0; i < edits.erase && !typed_.empty(); ++i) {
        // A whole character, not a byte of it.
        while (typed_.size() > 1 && (static_cast<unsigned char>(typed_.back()) & 0xC0) == 0x80) typed_.pop_back();
        typed_.pop_back();
    }
    for (const std::uint32_t c : letters) {
        if (c >= 32 && c != 127 && c < 0x110000 && !(c >= 0xD800 && c < 0xE000) && typed_.size() < 200) AppendUtf8(typed_, c);
    }
    if (edits.cancel) {
        typing_ = false;
        answers_.clear();
    } else if (edits.done) {
        typing_ = false;
        answered_ = true;
        answers_[typingTitle_] = typed_;
    }
}

int Game::MenuLanguage(int wanted) {
    std::string why;
    const int shown = screen_.MenuLanguage(wanted, why);
    if (!why.empty()) {
        script_.Log(why, PENGVIN_LOG_WARN);
        script_.Notice("That language's letters can't be drawn here: the menu stays in English");
    }
    return shown;
}

bool Game::TakeAnswered() { return std::exchange(answered_, false); }

void Game::DrawTextBox() {
    if (!typing_) return;
    const float wide = std::clamp((16.0f / 9.0f) / std::max(0.5f, AspectRatio()), 0.3f, 2.5f);
    const float w = std::min(0.36f * wide, 0.9f), x = 0.5f - w / 2.0f, y = 0.40f, inner = 0.012f * wide;
    screen_.Box(0.0f, 0.0f, 1.0f, 1.0f, {0, 0, 0, 110});
    screen_.Box(x, y, w, 0.15f, {14, 14, 22, 245});
    screen_.Box(x, y, w, 0.003f, brand::kPlayer);
    screen_.Label(lang::Tr(typingTitle_), x + inner, y + 0.014f, 0.36f, brand::kText, TextAlign::Left, x + w - inner);
    screen_.Box(x + inner, y + 0.058f, w - 2.0f * inner, 0.042f, {34, 34, 48, 255});
    // The end of a long text stays in sight, where the player is typing.
    std::string shown = typed_ + "_";
    while (shown.size() > 2 && screen_.Measure(shown, 0.34f) > w - 4.0f * inner) {
        do shown.erase(0, 1);
        while (!shown.empty() && (static_cast<unsigned char>(shown[0]) & 0xC0) == 0x80);
    }
    screen_.Label(shown, x + 2.0f * inner, y + 0.065f, 0.34f, brand::kText, TextAlign::Left, x + w);
    screen_.Label(lang::Tr("Enter to confirm \xC2\xB7 Esc to cancel"), x + inner, y + 0.113f, 0.26f, {190, 190, 205, 255}, TextAlign::Left,
                  x + w - inner);
}

// ---------- What ViceX draws over the game ----------

void Game::DrawExtras() {
    if (!now_.ready) return;
    KeepPicks();
    if (frozen_) {
        script_.Hold(HoldId::FreezeTime, 60, freezeAt_, [](Script& s, float v) {
            const auto at = static_cast<std::uint64_t>(v);
            s.Call(kSetClockTime, {at / 60, at % 60, 0, 0});
        });
    }
    if (Asked("Camera and HUD/Cinematic bars")) {
        screen_.Box(0.0f, 0.0f, 1.0f, 0.12f, {0, 0, 0, 255});
        screen_.Box(0.0f, 0.88f, 1.0f, 0.12f, {0, 0, 0, 255});
    }
    DrawCrosshair();
    DrawMark();
    DrawMonitors();
}

void Game::DrawCrosshair() {
    const int kind = Pick("Camera and HUD/Crosshair");  // off, dot, cross, circle, cross and dot
    if (kind <= 0) return;
    static constexpr brand::Rgba kColors[] = {{255, 255, 255, 235}, {255, 70, 70, 235},  {80, 230, 110, 235},
                                              {80, 225, 255, 235},  {255, 215, 70, 235}, {255, 110, 200, 235}};
    static constexpr float kSizes[] = {0.008f, 0.013f, 0.02f};
    const brand::Rgba color = kColors[std::min(Pick("Camera and HUD/Crosshair color"), 5)];
    const float s = kSizes[std::min(Pick("Camera and HUD/Crosshair size"), 2)], aspect = std::max(0.5f, AspectRatio()), sx = s / aspect;
    if (kind != 2) {
        const float d = kind == 1 ? 0.0045f : 0.003f;
        screen_.Box(0.5f - d / aspect * 0.5f, 0.5f - d * 0.5f, d / aspect, d, color);
    }
    if (kind == 2 || kind == 4) {
        const float gap = kind == 4 ? s * 0.4f : 0.0f, gapX = gap / aspect;
        screen_.Line(0.5f - sx, 0.5f, 0.5f - gapX, 0.5f, 2.0f, color);
        screen_.Line(0.5f + gapX, 0.5f, 0.5f + sx, 0.5f, 2.0f, color);
        screen_.Line(0.5f, 0.5f - s, 0.5f, 0.5f - gap, 2.0f, color);
        screen_.Line(0.5f, 0.5f + gap, 0.5f, 0.5f + s, 2.0f, color);
    }
    if (kind == 3) screen_.Ring(0.5f, 0.5f, s, 1.5f, color);
}

void Game::DrawMark() {
    if (!Asked("Display/Waypoint marker") || !now_.markSet) return;
    char text[48];
    std::snprintf(text, sizeof(text), now_.markDistance >= 1000.0f ? "%.1f km" : "%.0f m",
                  now_.markDistance >= 1000.0f ? now_.markDistance / 1000.0f : now_.markDistance);
    constexpr brand::Rgba color{0xFF, 0xD2, 0x4A, 235};
    if (!now_.markShown) {
        screen_.Label(lang::Tr("Waypoint") + "  " + text, 0.5f, 0.02f, 0.26f, color, TextAlign::Center, 1.0f);
        return;
    }
    const float x = now_.markX, y = now_.markY, s = 0.0144f, w = 0.009f / std::max(0.5f, AspectRatio());
    screen_.Line(x, y - s, x + w, y, 2.0f, color);
    screen_.Line(x + w, y, x, y + s, 2.0f, color);
    screen_.Line(x, y + s, x - w, y, 2.0f, color);
    screen_.Line(x - w, y, x, y - s, 2.0f, color);
    screen_.Label(text, x, y + 0.018f, 0.24f, color, TextAlign::Center, 1.0f);
}

void Game::DrawPanel(float y, const std::vector<std::string>& lines) {
    constexpr float kX = 0.012f, kLine = 0.026f;
    const float width = std::min(0.27f * std::clamp((16.0f / 9.0f) / std::max(0.5f, AspectRatio()), 0.3f, 2.5f), 0.95f);
    screen_.Box(kX - 0.006f, y - 0.006f, width, static_cast<float>(lines.size()) * kLine + 0.012f, brand::kBackground);
    for (std::size_t i = 0; i < lines.size(); ++i) {
        screen_.Label(lines[i], kX, y + static_cast<float>(i) * kLine, 0.26f, brand::kText, TextAlign::Left, kX + width - 0.012f);
    }
}

void Game::DrawMonitors() {
    char text[200];
    if (Asked("Camera and HUD/Performance monitor")) {
        std::snprintf(text, sizeof(text), lang::Tr(fps_ >= 0.0f ? "Game: %.0f FPS" : "Game: FPS not known").c_str(), fps_);
        DrawPanel(0.16f, {text});
    }
    if (!Asked("Camera and HUD/Player monitor")) return;
    std::vector<std::string> lines;
    if (now_.health >= 0.0f) {
        std::snprintf(text, sizeof(text), lang::Tr("Health: %.0f / %.0f").c_str(), now_.health, now_.maxHealth);
        lines.emplace_back(text);
    } else {
        lines.emplace_back(lang::Tr("Health: reading..."));
    }
    std::snprintf(text, sizeof(text), lang::Tr("Wanted level: %d").c_str(), now_.wanted);
    lines.emplace_back(text);
    if (now_.positionKnown) {
        std::snprintf(text, sizeof(text), lang::Tr("Position: %.1f, %.1f, %.1f").c_str(), now_.position.x, now_.position.y, now_.position.z);
        lines.emplace_back(text);
    }
    std::snprintf(text, sizeof(text), lang::Tr("Speed: %.0f km/h").c_str(), now_.speed * 3.6f);
    lines.emplace_back(text);
    if (now_.hour >= 0) {
        std::snprintf(text, sizeof(text), lang::Tr("Game time: %02d:%02d").c_str(), now_.hour, now_.minute);
        lines.emplace_back(text);
    }
    DrawPanel(0.30f, lines);
}

}  // namespace vicex::pengvin
