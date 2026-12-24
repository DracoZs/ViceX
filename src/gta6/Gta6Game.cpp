#include "gta6/Gta6Game.h"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <set>
#include <sstream>
#include <algorithm>

#include <xinput.h>
#include <psapi.h>

#include "core/Lang.h"
#include "core/Version.h"
#include "gta6/DarnerTitle.h"
#include "gta6/Relationship.h"
#include "gta6/Temperament.h"
#include "gta6/TextPrompt.h"
#include "gta6/Log.h"

namespace vicex::gta6 {

namespace {

// Options that need nothing from the game: the menu's own pages and settings.
bool MenuOnly(const std::string& key) {
    static const std::set<std::string> kKeys{
        "Main menu/Favorites", "Main menu/Recent",  "Main menu/Search", "Main menu/Settings",
        "Main menu/Display",   "Display/Help line", "Display/FPS counter", "Display/Prompts",
    };
    if (kKeys.count(key) != 0) return true;
    // Chase colors follow the wanted level, which isn't read from GTA VI yet.
    if (key == "Settings/Chase colors when wanted") return false;
    return key.rfind("Settings/", 0) == 0 || key.rfind("Hologram/", 0) == 0 || key.rfind("Profiles/", 0) == 0 ||
           key.rfind("Rules/", 0) == 0 || key.rfind("Add-ons/", 0) == 0;
}

// Game options that work in GTA VI, by "Page/Label" key (docs/PORTING.md).
// Add one only after trying it in the game; its main menu row
// ("Main menu/Player"...) too, when it's the first on its page.
const std::set<std::string> kPorted{};

// Options that need the clock, shown once it's found in the game's code.
const std::set<std::string> kClock{"Main menu/World", "World/Time", "World/Freeze time", "World/Time of day",
                                   "World/Clock speed"};

// Options that need the player, shown once the pointer to the player is
// found in the game's code.
// The game's gravity: a float in the image's data that its code reads
// (build 1.0.2.1: +0x6DD5298), found from the code that reads it at
// +0x14DC7F4 (vbroadcastss xmm0,[gravity] / vbroadcastss xmm1,[...]) and
// used once it holds the game's -9.8 (0 until the game has started).
constexpr std::uint32_t kGravityReadRva = 0x14DC7F4;
constexpr float kGravity = -9.8f;
const std::set<std::string> kGravityOptions{"World/Gravity"};

const std::set<std::string> kPlayer{"Main menu/Teleport", "Teleport/Forward", "Teleport/Save location",
                                    "Teleport/Go to location", "Display/Coordinates"};

// Options done by the game's own code on its thread (GameActions), by what each needs.
const std::set<std::string> kWantedOptions{"Main menu/Player", "Player/Never wanted", "Player/Wanted level",
                                           "Settings/Chase colors when wanted", "Police/Freeze wanted level",
                                           "Police/Clear wanted level"};
const std::set<std::string> kHealOptions{"Main menu/Player", "Player/Heal and armor"};
const std::set<std::string> kGodOptions{"Main menu/Player", "Player/God mode"};
const std::set<std::string> kWeatherOptions{"Main menu/World", "World/Weather"};
const std::set<std::string> kSpawnOptions{"Main menu/Vehicles", "Vehicles/Spawn vehicle"};
// The health cheat repairs the vehicle the player is in too.
const std::set<std::string> kRepairOptions{"Main menu/Vehicles", "Vehicles/Repair"};

// Script natives behind the options below (modpapi/scripthook-vi's database).
namespace nat {
constexpr std::uint64_t kSetVehicleDirtLevel = 0x116EA2F58A73CB9F;
constexpr std::uint64_t kSetVehicleOnGroundProperly = 0xFE1F80AD8D9CCCDA;
constexpr std::uint64_t kSetVehicleForwardSpeed = 0x60ED09180606D50B;
constexpr std::uint64_t kSetVehicleTyresCanBurst = 0xCAEF901A142F5B16;
constexpr std::uint64_t kSetEntityCanBeDamaged = 0x46F179E0F2F92ADD;
constexpr std::uint64_t kSetVehicleCheatPowerIncrease = 0xAD41E5E73182066B;
constexpr std::uint64_t kSetEntityAsMissionEntity = 0xF7D1A79123E63D77;
constexpr std::uint64_t kDeleteEntity = 0x42E65B68B32C7387;
constexpr std::uint64_t kSetPedCanBeKnockedOffVehicle = 0xE4B883B7859ACA96;
constexpr std::uint64_t kSetPedCanRagdoll = 0xA95AB1D54ED7C88F;
constexpr std::uint64_t kSetPedCanRagdollFromPlayerImpact = 0x16F545DA2066C11A;
constexpr std::uint64_t kSetRagdollBlockingFlags = 0x988D727BD996A138;
constexpr std::uint64_t kClearRagdollBlockingFlags = 0x302FF5B42792EFE0;
// GTA V's eRagdollBlockingFlags, every cause but "allow block dead ped" (1 << 12).
constexpr std::uint64_t kRagdollBlockAll = 0x3FFFF & ~(1u << 12);
constexpr std::uint64_t kSetEntityVisible = 0x37B27ED0E86B4B03;
constexpr std::uint64_t kClearPedBloodDamage = 0x5A5BA7E8701DD98A;
constexpr std::uint64_t kClearPedWetness = 0x255BC181638DF889;
constexpr std::uint64_t kClearPedEnvDirt = 0x597BAD5A9A7A26AA;
constexpr std::uint64_t kSetPedInfiniteAmmoClip = 0x494358BE0455E1F9;
constexpr std::uint64_t kSetTimeScale = 0xAF7AB7A9697D509F;
constexpr std::uint64_t kVehicleDensityThisFrame = 0x03D84ECC9F9C8B14;
constexpr std::uint64_t kRandomVehicleDensityThisFrame = 0x6F1E15F3E06E2BBB;
constexpr std::uint64_t kParkedVehicleDensityThisFrame = 0xC729E2B501205689;
constexpr std::uint64_t kPedDensityThisFrame = 0x20E10293D13ADD21;
constexpr std::uint64_t kScenarioPedDensityThisFrame = 0x5E3FC76785AA9EBC;
constexpr std::uint64_t kClearArea = 0x15882A4EC477D569;
constexpr std::uint64_t kSetPedMoveRateOverride = 0x5AF5C62EF7A407F0;
constexpr std::uint64_t kSetPedMaxTimeUnderwater = 0xD7261ADD945BD73A;
constexpr std::uint64_t kSetPoliceIgnorePlayer = 0x3CDC5451252F7504;
constexpr std::uint64_t kSetEveryoneIgnorePlayer = 0x76DA47ADCB9CF589;
constexpr std::uint64_t kSetEntityProofs = 0x9076F4470511F663;
constexpr std::uint64_t kSetMaxWantedLevel = 0x11DC91E6D75B42D3;
// The wanted score's cap, one point under the 6-star line (17011) by default:
// a script sets it to 20000 when the game gives the 6th star itself (Kerosene
// traced it in game, its #58). Without it a raise to 6 stops at 5.
constexpr std::uint64_t kSetMaxWantedScore = 0xEA51341D15921F32;
constexpr std::uint64_t kSetVehicleDoorsLocked = 0xF8A2AA2669087595;
// No key needed: lock state 1 and the two immobilizer bits of the car's
// powertrain cleared, as Kerosene (MIT, after oakboat/gta6master and VISE)
// does it; checked by them in game on 1.0.2.1.
constexpr std::uint64_t kClearImmobilizerA = 0xE0EF4FFB6A7C23C7;  // (vehicle, FALSE): bit 13
constexpr std::uint64_t kClearImmobilizerB = 0xEF7185CF3B34C7C6;  // (vehicle, FALSE): bit 12
// _SET_NITROUS_LEVEL (vehicle, 0..1), from VISE by way of Kerosene.
constexpr std::uint64_t kSetNitrousLevel = 0xF8608BD96BB7A1E7;
constexpr std::uint64_t kSetCreateRandomCops = 0xFDB2AC92EFD1974D;
constexpr std::uint64_t kSetRain = 0xD97CF029E6C203FA;
constexpr std::uint64_t kSetWindSpeed = 0x23FB56602FF3D27D;
constexpr std::uint64_t kForceLightningFlash = 0xAEF05F7FC9624A4D;
constexpr std::uint64_t kGiveWeaponCollectionToPed = 0x338DA2FB7665FB50;
constexpr std::uint64_t kSetPedAmmoByType = 0xEE189281A02E1E0F;
constexpr std::uint64_t kRemoveAllPedAmmo = 0x14344DEBE47C3F21;
constexpr std::uint64_t kSetVehicleStrong = 0x36077FC254CEAAEA;
constexpr std::uint64_t kSetVehicleCanBeVisiblyDamaged = 0x17EEABE3B407ECE5;
constexpr std::uint64_t kSetVehicleHasUnbreakableLights = 0xFD75FA0D36FC7AA1;
constexpr std::uint64_t kSetDisableVehicleEngineFires = 0xD4F946A12EB911A0;
constexpr std::uint64_t kSetDisableVehiclePetrolTankFires = 0xE64FB50048F67954;
constexpr std::uint64_t kSetVehicleEngineHealth = 0x74B9AB107423A466;
constexpr std::uint64_t kSetVehicleBodyHealth = 0x0D73985FAA33551B;
constexpr std::uint64_t kSetVehiclePetrolTankHealth = 0x1C4136B3954D6E71;
constexpr std::uint64_t kSetVehicleEngineOn = 0x3465D18749B305EB;
constexpr std::uint64_t kSetVehicleLights = 0x6AD351829D60F5F1;
constexpr std::uint64_t kSetVehicleDoorOpen = 0x5B98DBEDAAF31C6D;
constexpr std::uint64_t kSetVehicleDoorsShut = 0xA4EE0DA55B00329B;
constexpr std::uint64_t kSetVehicleIndicatorLights = 0x1561A233A564614A;
constexpr std::uint64_t kSetVehicleKeepEngineOn = 0x17C5DC7CEAB64580;  // ..._WHEN_ABANDONED
constexpr std::uint64_t kSetVehicleGravity = 0x588ADBCC60B33179;
// Kerosene's Vehicle > Performance and Protection (its vehicles.cpp, MIT; methods only).
constexpr std::uint64_t kModifyVehicleTopSpeed = 0x8B353295CA526C73;  // (vehicle, percent added)
constexpr std::uint64_t kSetVehicleTyreFixed = 0xE96DF8FD94B93678;    // (vehicle, tyre 0-7)
// MAKE_PED_DROP_WEAPON(ped, true, 0, false, false): Kerosene's Drop Current Weapon.
constexpr std::uint64_t kMakePedDropWeapon = 0x1AFD2C98310B39A2;
// Kerosene's Auto Drive > Cruise Around (its autodrive.cpp, MIT; method only):
// the game's own driver, given GTA V's arguments, which this build takes.
constexpr std::uint64_t kTaskVehicleDriveWander = 0x62CC82FFB7FEBD6A;  // (ped, vehicle, speed, style, false)
constexpr std::uint64_t kSetDriveTaskCruiseSpeed = 0x82CE26F7A3647B42;  // (ped, speed)
constexpr std::uint64_t kSetRandomTrains = 0x817D5675EEA93911;
constexpr std::uint64_t kSetRandomBoats = 0xB1C924780BB2BB92;
constexpr std::uint64_t kStopFireInRange = 0x42BDE8F724C70DB8;
constexpr std::uint64_t kSetAllRandomPedsFlee = 0xD0E214F52A3E6759;  // ..._THIS_FRAME
constexpr std::uint64_t kStopGameplayCamShaking = 0x6F049A061F21BC2D;
constexpr std::uint64_t kAnimpostfxStopAll = 0xB39B02DE99A9F5F2;
constexpr std::uint64_t kClearTimecycleModifier = 0x29CB6E04F1C0B50D;
constexpr std::uint64_t kSetTimecycleModifierStrength = 0x3AB3C0C80248B363;
constexpr std::uint64_t kSetTransitionTimecycleModifier = 0x0B7E27F3006D85F6;  // (name hash, seconds)
constexpr std::uint64_t kSetRelationshipBetweenGroups = 0xC8A5C85240DA1476;
constexpr std::uint64_t kChargeSpecialAbility = 0x8C63A2329E25363C;  // VI_CHARGE_SPECIAL_ABILITY
constexpr std::uint64_t kActivateSpecialAbility = 0xD4EA5753445EBFF9;  // _SPECIAL_ABILITY_SET_ACTIVATE
constexpr std::uint64_t kSetEntityCollision = 0xF6BAC47309907DF6;
constexpr std::uint64_t kSetPedGravity = 0x495269F5600BB849;
constexpr std::uint64_t kSetEntityAlpha = 0xE2618458F20896D4;
constexpr std::uint64_t kResetEntityAlpha = 0xB88626548BB4610B;
constexpr std::uint64_t kRefillAmmo = 0x543FAA0BF5D54848;  // _REFILL_AMMO_IN_CURRENT_PED_WEAPON
constexpr std::uint64_t kDisableFarLights = 0x953D811632D7B1D0;  // _DISABLE_FAR_ARTIFICIAL_LIGHTS
constexpr std::uint64_t kSetPedConfigFlag = 0x40BE3B9CE6EC01B3;
constexpr std::uint64_t kSetWantedDifficulty = 0x6A7ECA88BD1256CE;
constexpr std::uint64_t kResetWantedDifficulty = 0x7174F351F9D2EB0E;
// rage.tools' natives for build 1.0.2.1 (corroborated or verified there).
constexpr std::uint64_t kSetPlayerHealthRecharge = 0x14308F2177663DBB;  // SET_PLAYER_HEALTH_RECHARGE_MULTIPLIER(Player, float)
constexpr std::uint64_t kChangePedStamina = 0x3F1794613C2B48AB;         // CHANGE_PED_STAMINA(Ped, float)
constexpr std::uint64_t kSetDispatchCopsForPlayer = 0x7042B9CCAD69C9EC;  // SET_DISPATCH_COPS_FOR_PLAYER(Player, BOOL)
constexpr std::uint64_t kSetPedIsDrunk = 0xFB20B8A5825E7177;             // SET_PED_IS_DRUNK(Ped, BOOL)
constexpr std::uint64_t kOverrideOceanBeaufort = 0x077EC09603F21411;     // _OVERRIDE_OCEAN_BEAUFORT_SCALE(int, BOOL)
// V2 stage 6 (docs/v2/11-stage6-research.md): map, radar and radio.
constexpr std::uint64_t kSetMinimapHideFow = 0x1B95E258670B3C14;  // SET_MINIMAP_HIDE_FOW(BOOL)
constexpr std::uint64_t kSetRadarZoom = 0x43ACC5F135472E82;       // SET_RADAR_ZOOM(int), 0 = the game's
constexpr std::uint64_t kSetRadarZoomToDistance = 0xF55FE44ED5868091;  // SET_RADAR_ZOOM_TO_DISTANCE(float metres)
constexpr std::uint64_t kSkipRadioForward = 0x71D163DA92244226;   // SKIP_RADIO_FORWARD()
constexpr std::uint64_t kTurnPlayerRadioOn = 0x5F757FE3CEA9DC72;  // _TURN_PLAYER_RADIO_ON(BOOL)
constexpr std::uint64_t kTurnPlayerRadioOff = 0xCCF4C8D984F88D22;  // _TURN_PLAYER_RADIO_OFF(BOOL)
}  // namespace nat

// Relationship groups (joaat of their names; the unnamed ones are as the
// game's scripts pass them, from scripthook-vi's trainer data).
constexpr std::uint32_t kPlayerGroup = 0x6F0783F5;    // PLAYER
constexpr std::uint32_t kCriminalGroup = 0xB94FC338;  // CRIMINAL
constexpr std::uint32_t kMilitaryGroup = 0xAD7B8C13;  // military
constexpr std::uint32_t kOtherGroups[] = {0xA448EF1C, 0x4BAD542C, 0x7D0B139E, 0x7BA5D029, 0xCC7D7358, 0x471C5F65};
// SET_RELATIONSHIP_BETWEEN_GROUPS: 1 respect, 3 neutral, 5 hate.
constexpr int kRelations[] = {1, 3, 5};
// fists_or_knife: the weapon collection that leaves only fists (or a knife).
constexpr std::uint32_t kFistsCollection = 0x9D5558E1;

// Needs that aren't one script native, listed with the natives' hashes below
// (no native's hash is this small): the game's own functions (GameDirect.h,
// each checked by its first bytes) and its entity pools. Gta6Game::Have says
// which this game has.
namespace need {
constexpr std::uint64_t kPools = 1;        // the people and vehicles around, from the entity pools
constexpr std::uint64_t kShots = 2;        // a shot told, and where it hit
constexpr std::uint64_t kExplosion = 3;    // an explosion where asked
constexpr std::uint64_t kGiveAll = 4;      // every weapon, into the player's inventory
constexpr std::uint64_t kRemoveWeapons = 5;
constexpr std::uint64_t kRefill = 6;       // the weapons carried, full
constexpr std::uint64_t kInfiniteAmmo = 7;
constexpr std::uint64_t kNoReload = 8;
constexpr std::uint64_t kDamage = 9;       // the player's damage multiplier
constexpr std::uint64_t kLoadout = 10;     // one of the game's loadouts
constexpr std::uint64_t kBounty = 11;      // bounty, heat and stars cleared
constexpr std::uint64_t kSixStars = 12;
constexpr std::uint64_t kWitnesses = 13;   // people around can't report crimes
constexpr std::uint64_t kRefuel = 14;
constexpr std::uint64_t kFuelHold = 15;    // the vehicle uses no fuel
constexpr std::uint64_t kNeon = 16;
constexpr std::uint64_t kDrift = 17;
constexpr std::uint64_t kNightVision = 18;
constexpr std::uint64_t kThermal = 19;
constexpr std::uint64_t kStats = 20;       // the criminal profile
constexpr std::uint64_t kClean = 21;       // blood and dirt off the player
constexpr std::uint64_t kRelationship = 22;  // Jason and Lucia's relationship
constexpr std::uint64_t kMission = 23;     // the pause menu's mission events
constexpr std::uint64_t kDirt = 24;        // the vehicle's dirt
constexpr std::uint64_t kBoard = 25;       // the player into a vehicle
constexpr std::uint64_t kAutopilot = 26;   // the player drives to a place by itself
constexpr std::uint64_t kStance = 27;
constexpr std::uint64_t kCower = 28;
constexpr std::uint64_t kMemory = 29;      // the game's memory, written directly (size, sea level)
constexpr std::uint64_t kPhysique = 30;    // the body's shapes
constexpr std::uint64_t kOutfit = 31;      // the game's outfits
constexpr std::uint64_t kLivery = 32;      // the vehicle's livery
constexpr std::uint64_t kExtras = 33;      // the vehicle's extras
constexpr std::uint64_t kGuards = 34;      // armed people who follow the player
constexpr std::uint64_t kSize = 35;        // the player's size: off, see kSizeWorks
constexpr std::uint64_t kLast = 64;
}  // namespace need

// Size scales the matrix of the player's entity (menyoo-dx12's finding): in
// Vodka 2026-12-12 the scale held (0.4, 0.7 read back) but the character
// looked the same, and while it wasn't 1 it couldn't walk, jump or fall
// (stuck 4.5 m up after a launch). Hidden, and a size kept in the settings
// isn't applied, until it's found how the game draws a ped's size.
constexpr bool kSizeWorks = false;

// What the ESP, the shots and the nearby options need: the people and
// vehicles around come from the entity pools (the game's nearby natives fault).
#define VX_NEAR_PEDS need::kPools
#define VX_NEAR_CARS need::kPools
#define VX_SHOTS need::kShots

// Weapons: the game's loadouts (named sets of weapons), given as its scripts
// give them, _GIVE_WEAPON_COLLECTION_TO_PED(ped, joaat(loadout),
// joaat("LoadOut")) (modpapi/scripthook-vi, checked in game). A loadout
// replaces what the player carries; its weapons arrive a few seconds later.
// The names are from scripthook-vi's names table (CC BY 4.0): the four
// cheat sets match values the game uses, the rest are loadouts its scripts give.
struct Loadout {
    const char* name;
    const char* label;
};
constexpr Loadout kLoadouts[] = {
    {"LOADOUT_CHEAT_HEAVY_WEAPONS", "Heavy weapons (the game's cheat)"},
    {"LOADOUT_CHEAT_GUNSLINGER_WEAPONS", "Gunslinger (the game's cheat)"},
    {"LOADOUT_CHEAT_BASIC_WEAPONS", "Basic weapons (the game's cheat)"},
    {"LOADOUT_CHEAT_STEALTH_WEAPONS", "Stealth (the game's cheat)"},
    {"LO_SWAT", "SWAT"},
    {"LO_POLICE_OFFICER", "Police officer"},
    {"LO_MISSION_DEFAULT_ASSAULT", "Assault rifle"},
    {"LO_MISSION_DEFAULT_CARBINE", "Carbine"},
    {"LO_MISSION_DEFAULT_SHOTGUN_PUMP", "Pump shotgun"},
    {"LO_MISSION_DEFAULT_SMG_TACTICAL", "Tactical SMG"},
    {"LO_MISSION_DEFAULT_PISTOL", "Pistol"},
    {"LO_MELEE_BAT_EQUIPPED", "Baseball bat"},
};
constexpr const char* kLoadoutType = "LoadOut";
// Ammunition types, by name (SET_PED_AMMO_BY_TYPE raises one, up to what the
// player can carry; it never lowers it).
constexpr const char* kAmmoTypes[] = {"AMMO_PISTOL", "AMMO_REVOLVER", "AMMO_SMG",  "AMMO_RIFLE",
                                      "AMMO_SHOTGUN", "AMMO_SNIPER", "AMMO_MG", "AMMO_MOLOTOV"};

// Body and clothes/Physique: how much fatter and more muscular each build is
// than the character's own body (the game's body controls go from -0.5 to 1.5,
// so 1.5 is as far as a muscle goes).
struct Build {
    const char* label;
    float fat, muscle;
};
constexpr Build kBuilds[] = {
    {"Game's own", 0.0f, 0.0f},   {"Skinny", -1.0f, -0.5f},     {"Slim", -0.5f, 0.0f},
    {"Average", 0.0f, 0.0f},      {"Athletic", -0.3f, 0.6f},    {"Toned", -0.6f, 0.9f},
    {"Muscular", 0.0f, 1.1f},     {"Bodybuilder", 0.1f, 1.5f},  {"Out of shape", 0.6f, -0.3f},
    {"Heavyset", 1.1f, 0.0f},     {"Strongman", 0.8f, 1.2f},    {"Max muscle", -0.5f, 1.5f},
};
// NPCs/Bodyguard: who comes (their model keys, from the game's people) and
// what they carry (weapon hashes, from menyoo-dx12's names, MIT).
struct GuardKind {
    const char* label;
    std::uint64_t model;
};
constexpr GuardKind kGuardKinds[] = {
    {"Security guard", 0x0F020235CF8C75C3},
    {"Tactical team", 0xBE4BEFBBA7BE8A4D},
    {"Gang member", 0x3A978560BD62CDE3},
    {"Dirty cop", 0x38F72C4759165F35},
};
// What a bodyguard carries: one of the game's loadouts, given as a weapon
// collection from the script thread that made them (as Kerosene arms its
// bodyguards). A single weapon's hash handed to the loadout function armed
// nobody (2026-12-12, larp 1.3.1).
struct GuardWeapon {
    const char* label;
    const char* loadout;
};
constexpr GuardWeapon kGuardWeapons[] = {
    {"Assault rifle", "LO_MISSION_DEFAULT_ASSAULT"},
    {"Pistol", "LO_MISSION_DEFAULT_PISTOL"},
    {"Shotgun", "LO_MISSION_DEFAULT_SHOTGUN_PUMP"},
    {"Machine gun", "LO_MISSION_DEFAULT_SMG_TACTICAL"},
};
constexpr const char* kOutfitKeys[] = {"Body and clothes/Jason's outfits", "Body and clothes/Lucia's outfits",
                                       "Body and clothes/Other outfits"};

// CLEAR_AREA's flags that clear people and vehicles (0 clears nothing).
constexpr std::uint64_t kClearAreaFlags = 0x0B5C0583;

// Options done with natives: each is shown when the game has all its natives
// (and, for `vehicle`, ViceX can tell whether the player is in a vehicle).
// All of them show, tried or not: a native called with arguments it doesn't
// take can stop the game, so testers say which work. `tried`:
// seen working in GTA VI, by ViceX or by modpapi/scripthook-vi's database
// (its confirmed_in_game natives).
struct NativeOption {
    const char* key;
    std::initializer_list<std::uint64_t> natives;
    bool vehicle;
    bool tried = false;
};
const NativeOption kNativeOptions[] = {
    {"Main menu/Player", {nat::kSetPedCanRagdoll}, false},
    {"Player/Never ragdoll", {nat::kSetPedCanRagdoll}, false},
    {"Player/Invisible", {nat::kSetEntityVisible}, false, true},
    {"Player/Super jump",
     {native::kPlayerPedId, native::kIsPedJumping, native::kGetEntityForwardVector, native::kSetEntityVelocity}, false},
    {"Player/Fly mode",
     {native::kGetEntityCoords, native::kFreezeEntityPosition, native::kSetEntityCoords, native::kGetGameplayCamRot},
     false},
    {"Player/Unlimited stamina", {nat::kChangePedStamina}, false},
    {"Player/Fast run", {nat::kSetPedMoveRateOverride}, false},
    {"Player/Clean up", {nat::kClearPedBloodDamage, nat::kClearPedWetness, nat::kClearPedEnvDirt}, false},
    {"Player/Unlimited breath", {nat::kSetPedMaxTimeUnderwater}, false},
    {"Main menu/Vehicles", {nat::kSetVehicleForwardSpeed}, true, true},
    {"Vehicles/Flip upright", {nat::kSetVehicleOnGroundProperly}, true},
    {"Vehicles/No key needed", {nat::kSetVehicleDoorsLocked, nat::kClearImmobilizerA, nat::kClearImmobilizerB}, true},
    {"Vehicles/Unlimited nitrous", {nat::kSetNitrousLevel}, true},
    {"Vehicles/Wash", {nat::kSetVehicleDirtLevel}, true},
    {"Vehicles/Speed boost", {nat::kSetVehicleForwardSpeed}, true, true},
    {"Vehicles/Delete vehicle", {nat::kSetEntityAsMissionEntity, nat::kDeleteEntity}, true},
    {"Vehicles/Invincible vehicle", {native::kSetEntityInvincible, nat::kSetEntityCanBeDamaged}, true},
    {"Vehicles/Bulletproof tires", {nat::kSetVehicleTyresCanBurst}, true},
    {"Vehicles/Stay on bike", {nat::kSetPedCanBeKnockedOffVehicle}, true},
    {"Main menu/Weapons", {nat::kSetPedInfiniteAmmoClip}, false, true},
    {"Weapons/Infinite ammo", {nat::kSetPedInfiniteAmmoClip}, false, true},
    {"Weapons/Give all weapons", {nat::kGiveWeaponCollectionToPed}, false},
    {"Main menu/World", {nat::kSetTimeScale}, false},
    {"World/Game speed", {nat::kSetTimeScale}, false},
    {"World/Slow while the menu is open", {nat::kSetTimeScale}, false},
    {"World/No traffic",
     {nat::kVehicleDensityThisFrame, nat::kRandomVehicleDensityThisFrame, nat::kParkedVehicleDensityThisFrame}, false},
    {"World/No pedestrians", {nat::kPedDensityThisFrame, nat::kScenarioPedDensityThisFrame}, false},
    {"World/Clear area", {nat::kClearArea}, false, true},
    {"Teleport/To waypoint",
     {native::kIsWaypointActive, native::kGetWaypointCoords, native::kGetGroundZAndNormal,
      native::kFreezeEntityPosition, native::kSetEntityCoords},
     false},
    {"Teleport/Last vehicle", {native::kGetPlayersLastVehicle, native::kSetPedIntoVehicle}, false},
    {"Vehicles/Max performance", {nat::kSetVehicleCheatPowerIncrease}, true},
    // GTA VI's own options (GameOptions).
    {"Police/Police ignore you", {nat::kSetPoliceIgnorePlayer}, false},
    {"NPCs/Everyone ignores you", {nat::kSetEveryoneIgnorePlayer}, false},
    {"Player/Bulletproof", {nat::kSetEntityProofs}, false},
    {"Player/Fireproof", {nat::kSetEntityProofs}, false},
    {"Player/Explosion-proof", {nat::kSetEntityProofs}, false},
    {"Player/No fall or crash damage", {nat::kSetEntityProofs}, false},
    {"Player/Melee-proof", {nat::kSetEntityProofs}, false},
    {"Player/Fast health regeneration",
     {native::kGetEntityHealth, native::kGetEntityMaxHealth, native::kSetEntityHealth, native::kIsPedDeadOrDying}, false},
    {"Police/Max wanted level", {nat::kSetMaxWantedLevel}, false, true},
    {"Vehicles/Make it mine",
     {native::kSetVehicleIsStolen, native::kSetVehicleHasBeenOwnedByPlayer, native::kSetVehicleInfluencesWantedLevel,
      native::kCancelAllPoliceReports},
     true},
    {"Vehicles/Doors of your last vehicle", {nat::kSetVehicleDoorsLocked, native::kGetPlayersLastVehicle}, false},
    {"Spawner/Spawn inside", {native::kGetClosestVehicle, native::kSetPedIntoVehicle}, false},
    {"Police/No random police", {nat::kSetCreateRandomCops}, false},
    {"Police/No police dispatched", {nat::kSetDispatchCopsForPlayer, native::kGetPlayerIndex}, false},
    {"Camera and HUD/Drunk effect", {nat::kSetPedIsDrunk}, false},
    {"World/Waves", {nat::kOverrideOceanBeaufort}, false},
    {"World/Rain", {nat::kSetTransitionTimecycleModifier, nat::kClearTimecycleModifier}, false},
    {"World/Wind", {nat::kSetWindSpeed}, false},
    {"World/Lightning", {nat::kForceLightningFlash}, false},
    {"Weapons/Full ammo", {nat::kSetPedAmmoByType}, false, true},
    // The community's list (docs/PORTING.md): none tried in the game yet.
    {"Player/Max health", {native::kSetPedMaxHealth, native::kSetEntityHealth}, false},
    {"Player/Restore all vitals",
     {native::kGetPedVitalMax, native::kSetPedVital, native::kGetEntityMaxHealth, native::kSetEntityHealth}, false},
    {"Player/Keep vitals full",
     {native::kGetPedVitalMax, native::kSetPedVital, native::kGetEntityMaxHealth, native::kSetEntityHealth}, false},
    {"Player/Unlimited special ability", {nat::kChargeSpecialAbility}, false},
    {"Player/Use special ability", {nat::kActivateSpecialAbility}, false},
    {"Player/Freeze yourself", {native::kFreezeEntityPosition}, false},
    {"Player/No gravity", {nat::kSetPedGravity}, false},
    {"Player/No collision", {nat::kSetEntityCollision}, false},
    {"Player/Air jump",
     {native::kIsControlPressed, native::kIsEntityInAir, native::kGetEntityForwardVector, native::kSetEntityVelocity},
     false},
    {"Player/Run speed", {nat::kSetPedMoveRateOverride}, false},
    {"Player/Opacity", {nat::kSetEntityAlpha, nat::kResetEntityAlpha}, false},
    {"Player/Launch into the air", {native::kGetEntityForwardVector, native::kSetEntityVelocity}, false},
    {"Vehicles/Vehicle jump", {native::kSetEntityVelocity}, true},
    {"Vehicles/Engine power", {nat::kSetVehicleCheatPowerIncrease}, false},
    {"Vehicles/Top speed boost", {nat::kModifyVehicleTopSpeed}, false},
    {"Vehicles/Grip", {native::kGetEntitySpeed, native::kIsEntityInAir}, false},
    {"Vehicles/Fix tires", {nat::kSetVehicleTyreFixed}, true},
    {"Vehicles/Refill nitrous", {nat::kSetNitrousLevel}, true},
    {"Vehicles/Delete last spawned", {nat::kSetEntityAsMissionEntity, nat::kDeleteEntity}, false},
    {"Player/Jump height", {native::kPlayerPedId, native::kIsPedJumping, native::kSetEntityVelocity}, false},
    {"Player/Jump forward", {native::kPlayerPedId, native::kIsPedJumping, native::kSetEntityVelocity}, false},
    {"Player/Refill focus", {nat::kChargeSpecialAbility}, false},
    {"Weapons/Drop current weapon", {nat::kMakePedDropWeapon}, false},
    {"World/Keep area clear", {nat::kClearArea}, false},
    {"Missions/Fail mission", {native::kSetEntityHealth}, false},
    {"NPCs/Bring bodyguards", {need::kGuards}, false},
    {"NPCs/Recruit aimed person", {need::kGuards, need::kPools}, false},
    {"NPCs/Bodyguards attack aimed", {need::kGuards, need::kPools}, false},
    {"ESP/Only hostile", {need::kPools}, false},
    {"ESP/Hide the dead", {need::kPools}, false},
    {"ESP/Most shown", {need::kPools}, false},
    {"NPCs/Bodyguards hold position", {need::kGuards}, false},
    {"Display/Waypoint marker", {native::kIsWaypointActive, native::kGetWaypointCoords, native::kGetScreenCoordFromWorldCoord}, false},
    {"Player/Explosive landing", {native::kPlayerPedId, native::kIsPedJumping, native::kIsEntityInAir}, false},
    {"World/Snow", {nat::kSetTransitionTimecycleModifier, nat::kClearTimecycleModifier}, false},
    {"Vehicles/Cruise around", {nat::kTaskVehicleDriveWander, nat::kSetDriveTaskCruiseSpeed}, true},
    {"Vehicles/Autopilot speed", {nat::kTaskVehicleDriveWander}, false},
    {"Vehicles/Driving style", {nat::kTaskVehicleDriveWander}, false},
    {"Vehicles/Explode last vehicle", {native::kExplodeVehicle, native::kGetPlayersLastVehicle}, false},
    {"Vehicles/Engine", {nat::kSetVehicleEngineOn}, true},
    {"Vehicles/Stop dead", {nat::kSetVehicleForwardSpeed}, true, true},
    {"Vehicles/No vehicle damage",
     {nat::kSetVehicleStrong, nat::kSetVehicleCanBeVisiblyDamaged, nat::kSetVehicleHasUnbreakableLights,
      nat::kSetDisableVehicleEngineFires, nat::kSetDisableVehiclePetrolTankFires},
     true},
    {"Vehicles/Auto repair", {nat::kSetVehicleEngineHealth, nat::kSetVehicleBodyHealth, nat::kSetVehiclePetrolTankHealth},
     true},
    {"Vehicles/Lights", {nat::kSetVehicleLights}, true},
    {"Vehicles/Doors", {nat::kSetVehicleDoorOpen, nat::kSetVehicleDoorsShut}, true},
    {"Vehicles/Indicators", {nat::kSetVehicleIndicatorLights}, true},
    {"Vehicles/Bring last vehicle",
     {native::kGetPlayersLastVehicle, native::kGetOffsetInWorldCoords, native::kSetEntityCoords}, false},
    {"Vehicles/Keep engine running", {nat::kSetVehicleKeepEngineOn, native::kGetPlayersLastVehicle}, false},
    {"Vehicles/No vehicle gravity", {nat::kSetVehicleGravity, native::kGetPlayersLastVehicle}, false},
    {"Vehicles/Horn boost", {native::kIsControlPressed, native::kGetEntitySpeed, native::kSetVehicleForwardSpeed}, true},
    {"Vehicles/Seatbelt", {nat::kSetPedConfigFlag}, false},
    {"Weapons/Refill current weapon", {nat::kRefillAmmo}, false},
    {"Weapons/Remove all weapons", {nat::kGiveWeaponCollectionToPed, nat::kRemoveAllPedAmmo}, false},
    {"Weapons/Explosive ammo", {VX_SHOTS, need::kExplosion}, false},
    {"Weapons/Fire ammo", {VX_SHOTS, need::kExplosion}, false},
    {"Weapons/Teleport gun", {VX_SHOTS, native::kSetEntityCoords}, false},
    {"Weapons/Explosive ammo type", {VX_SHOTS, need::kExplosion}, false},
    {"Weapons/Fire ammo type", {VX_SHOTS, need::kExplosion}, false},
    {"World/No trains", {nat::kSetRandomTrains}, false},
    {"World/No boats", {nat::kSetRandomBoats}, false},
    {"World/Put out fires", {nat::kStopFireInRange}, false},
    {"World/Traffic density",
     {nat::kVehicleDensityThisFrame, nat::kRandomVehicleDensityThisFrame, nat::kParkedVehicleDensityThisFrame}, false},
    {"World/Pedestrian density", {nat::kPedDensityThisFrame, nat::kScenarioPedDensityThisFrame}, false},
    {"World/Ghost town",
     {nat::kVehicleDensityThisFrame, nat::kRandomVehicleDensityThisFrame, nat::kParkedVehicleDensityThisFrame,
      nat::kPedDensityThisFrame, nat::kScenarioPedDensityThisFrame, nat::kClearArea},
     false},
    {"World/Blackout", {nat::kDisableFarLights}, false},
    {"World/Riot mode", {nat::kSetRelationshipBetweenGroups}, false},
    {"Teleport/To coordinates", {native::kSetEntityCoords}, false, true},
    {"Teleport/To the other character", {native::kSecondPlayerPed, native::kGetEntityCoords, native::kSetEntityCoords},
     false},
    {"Partner/Bring the other character",
     {native::kSecondPlayerPed, native::kGetOffsetInWorldCoords, native::kSetEntityCoords}, false},
    {"Partner/Other character invincible", {native::kSecondPlayerPed, native::kSetEntityInvincible}, false},
    {"NPCs/Everyone flees", {nat::kSetAllRandomPedsFlee}, false},
    {"NPCs/Nearby range", {VX_NEAR_PEDS}, false},
    {"NPCs/Freeze people nearby", {VX_NEAR_PEDS, native::kFreezeEntityPosition}, false},
    {"NPCs/People nearby invincible", {VX_NEAR_PEDS, native::kSetEntityInvincible}, false},
    {"NPCs/People nearby can't aim", {VX_NEAR_PEDS, native::kSetPedAccuracy}, false},
    {"NPCs/Kill people nearby", {VX_NEAR_PEDS, native::kSetEntityHealth}, false},
    {"NPCs/Launch people nearby", {VX_NEAR_PEDS, native::kSetEntityVelocity}, false},
    {"NPCs/Disarm people nearby", {VX_NEAR_PEDS, native::kRemoveAllPedAmmo}, false},
    {"NPCs/Freeze vehicles nearby", {VX_NEAR_CARS, native::kFreezeEntityPosition}, false},
    {"NPCs/Explode vehicles nearby", {VX_NEAR_CARS, native::kExplodeVehicle}, false},
    {"NPCs/Launch vehicles nearby", {VX_NEAR_CARS, native::kSetEntityVelocity}, false},
    {"NPCs/Doors of vehicles nearby", {VX_NEAR_CARS, native::kSetVehicleDoorsLocked}, false},
    {"NPCs/Forcefield", {VX_NEAR_PEDS, native::kSetEntityVelocity}, false},
    {"NPCs/Forcefield strength", {VX_NEAR_PEDS, native::kSetEntityVelocity}, false},
    {"NPCs/Forcefield radius", {VX_NEAR_PEDS, native::kSetEntityVelocity}, false},
    {"NPCs/Attitude of everyone", {nat::kSetRelationshipBetweenGroups}, false},
    {"Police/Never busted",
     {native::kIsPedBeingArrested, native::kResetPlayerArrestState, native::kClearPedTasks,
      native::kClearPlayerWantedLevel},
     false},
    {"Police/Police attitude", {nat::kSetRelationshipBetweenGroups}, false},
    {"Police/Gang attitude", {nat::kSetRelationshipBetweenGroups}, false},
    {"Police/Military attitude", {nat::kSetRelationshipBetweenGroups}, false},
    {"Police/Wanted difficulty", {nat::kSetWantedDifficulty, nat::kResetWantedDifficulty}, false},
    // The ESP: from the entity pools, put on the screen with the game's
    // camera (read from its memory) or, without it, its screen native.
    {"ESP/People", {need::kPools}, false},
    {"ESP/Vehicles", {need::kPools}, false},
    {"ESP/Health bars", {need::kPools, native::kGetEntityHealth}, false},
    {"ESP/Names and distance", {need::kPools}, false},
    {"ESP/Lines", {need::kPools}, false},
    {"ESP/Range", {need::kPools}, false},
    {"ESP/Box style", {need::kPools}, false},
    {"Camera and HUD/No camera shake", {nat::kStopGameplayCamShaking}, false},
    {"Camera and HUD/Screen filter strength", {nat::kSetTimecycleModifierStrength}, false},
    {"Camera and HUD/Clear screen effects", {nat::kAnimpostfxStopAll, nat::kClearTimecycleModifier}, false},
    {"Camera and HUD/Reveal the map", {nat::kSetMinimapHideFow}, false},
    {"Camera and HUD/Minimap zoom", {nat::kSetRadarZoomToDistance, nat::kSetRadarZoom}, false},
    {"Radio/Next song", {nat::kSkipRadioForward}, false},
    {"Radio/Turn the radio off", {nat::kTurnPlayerRadioOff}, false},
    {"Radio/Turn the radio on", {nat::kTurnPlayerRadioOn}, false},
    {"Tools/Log your state", {native::kPlayerPedId}, false, true},
    // The game's own functions (GameDirect.h, from menyoo-dx12's findings):
    // the weapon natives above do nothing in this build, so these come first.
    {"Main menu/Weapons", {need::kGiveAll}, false},
    {"Weapons/Give all weapons", {need::kGiveAll}, false},
    {"Weapons/Infinite ammo", {need::kInfiniteAmmo}, false},
    {"Weapons/No reload", {need::kNoReload}, false},
    {"Weapons/Full ammo", {need::kRefill}, false},
    {"Weapons/Refill current weapon", {need::kRefill}, false},
    {"Weapons/Remove all ammo", {need::kRefill}, false},
    {"Weapons/Remove all weapons", {need::kRemoveWeapons}, false},
    {"Weapons/Damage multiplier", {need::kDamage}, false},
    {"Weapons/One-hit kill", {need::kDamage}, false},
    {"Player/Clean up", {need::kClean}, false},
    {"Police/Clear bounty and heat", {need::kBounty}, false},
    {"Police/Six-star wanted level", {need::kSixStars}, false},
    {"Police/No witnesses", {need::kWitnesses}, false},
    {"Vehicles/Refuel", {need::kRefuel}, true},
    {"Vehicles/Infinite fuel", {need::kFuelHold}, true},
    {"Vehicles/Neon lights", {need::kNeon}, true},
    {"Vehicles/Drift mode", {need::kDrift}, true},
    {"Camera and HUD/Night vision", {need::kNightVision}, false},
    {"Camera and HUD/Thermal vision", {need::kThermal}, false},
    {"Criminal profile/Level",
     {temper::kGetValue, temper::kSetValue, temper::kGetLevel, temper::kGetCondition, temper::kSetCondition,
      native::kGetPlayerIndex, native::kPlayerCharacterHash},
     false},
    {"Criminal profile/Keep level",
     {temper::kGetValue, temper::kSetValue, temper::kGetLevel, temper::kGetCondition, temper::kSetCondition,
      native::kGetPlayerIndex, native::kPlayerCharacterHash},
     false},
    {"Criminal profile/Show profile", {need::kStats}, false},
    {"Criminal profile/Clear criminal record", {need::kStats}, false},
    {"Criminal profile/Freeze criminal record", {need::kStats}, false},
    {"Criminal profile/Undo changes", {need::kStats}, false},
    {"Tools/Save the game's stats", {need::kStats}, false},
    {"Partner/Relationship", {need::kRelationship}, false},
    {"Partner/Keep relationship", {need::kRelationship}, false},
    {"Missions/Skip stage", {need::kMission}, false},
    {"Missions/Skip mission", {need::kMission}, false},
    {"Missions/Restart stage", {need::kMission}, false},
    {"Missions/Restart mission", {need::kMission}, false},
    {"Missions/Quit mission", {need::kMission}, false},
    {"Vehicles/Always clean", {need::kDirt}, true},
    {"Vehicles/Make it filthy", {need::kDirt}, true},
    {"Vehicles/Autopilot to waypoint", {need::kAutopilot}, true},
    {"Vehicles/Stop autopilot", {need::kAutopilot}, false},
    {"Teleport/Into the nearest vehicle", {need::kBoard}, false},
    {"Player/Size", {need::kSize}, false},
    {"Player/Stance", {need::kStance}, false},
    {"World/Sea level", {need::kMemory}, false},
    {"Body and clothes/Physique", {need::kPhysique}, false},
    {"Body and clothes/Random outfit", {need::kOutfit}, false},
    {"Body and clothes/Jason's outfits", {need::kOutfit}, false},
    {"Body and clothes/Lucia's outfits", {need::kOutfit}, false},
    {"Body and clothes/Other outfits", {need::kOutfit}, false},
    {"Vehicles/Livery", {need::kLivery}, true},
    {"Vehicles/Extras", {need::kExtras}, true},
    {"NPCs/Bodyguard", {need::kGuards}, false},
    {"NPCs/Bodyguard squad", {need::kGuards}, false},
    {"Spawner/Delete all spawned", {nat::kSetEntityAsMissionEntity, nat::kDeleteEntity}, false},
    {"Spawner/Despawn previous", {nat::kSetEntityAsMissionEntity, nat::kDeleteEntity}, false},
    {"NPCs/Bodyguard weapon", {need::kGuards}, false},
    {"NPCs/Dismiss bodyguards", {need::kGuards}, false},
};

// Drawn by ViceX over the game: nothing asked of the game.
const std::set<std::string> kDrawnOptions{
    "Camera and HUD/Crosshair",          "Camera and HUD/Crosshair color", "Camera and HUD/Crosshair size",
    "Camera and HUD/Cinematic bars",     "Camera and HUD/Player monitor",  "Camera and HUD/Performance monitor",
    "Tools/Game info",                   "Tools/Export settings",
};

// Player/<proof>: the bit SET_ENTITY_PROOFS takes for it (as in RDR2's natives).
const std::pair<const char*, std::uint32_t> kProofs[] = {
    {"Player/Bulletproof", 1},
    {"Player/Fireproof", 2},
    {"Player/Explosion-proof", 4},
    {"Player/No fall or crash damage", 8},
    {"Player/Melee-proof", 16},
};

// World/Rain, by the index picked: falling rain in GTA VI comes only from the
// timecycle (each weather's W_MOD_precip_* module); SET_RAIN stores a value
// nothing draws (Kerosene's weather research, MIT, and tried in Vodka
// 2026-12-12: SET_RAIN 1.0 rained nothing). So Rain sets that module as the
// script's timecycle modifier, and Weather's own clears it.
constexpr const char* kRainModules[] = {nullptr, "w_mod_precip_0", "w_mod_precip_40_rain", "w_mod_precip_100_heavyrain"};
// World/Wind, by the index picked; a negative value gives it back to the weather.
constexpr float kWindSpeeds[] = {-1.0f, 0.0f, 5.0f, 12.0f};

// World/Atmosphere: weather, rain, wind and lightning together.
struct Scene {
    const char* id;
    const char* label;
    const char* weather;
    float rain;
    float wind;
    bool lightning;
};
constexpr Scene kScenes[] = {
    {"storm", "Tropical storm", "AM_Tropical_Storm", 1.0f, 12.0f, true},
    {"hurricane", "Hurricane", "AM_Hurricane", 1.0f, 30.0f, true},
    {"heat", "Heat wave", "AM_HighPressure", 0.0f, 0.0f, false},
    {"fog", "Foggy calm", "AM_VeryFoggy", 0.0f, 0.5f, false},
    {"drizzle", "Grey drizzle", "AM_Drizzle", 0.25f, 3.0f, false},
};

// The settings kept up on the game's thread, by their Hold id (1 and up).
enum HeldId : int {
    kHeldRagdoll = 1, kHeldInvisible, kHeldStamina, kHeldFastRun, kHeldBreath, kHeldCarGod, kHeldCarDamage,
    kHeldTires, kHeldBike, kHeldAmmo, kHeldTimeScale, kHeldTraffic, kHeldRandomTraffic, kHeldParked, kHeldPeds,
    kHeldScenarioPeds, kHeldPoliceIgnore, kHeldEveryoneIgnores, kHeldProofs, kHeldRegeneration, kHeldNoCops,
    kHeldTrafficDensity, kHeldRandomDensity, kHeldParkedDensity, kHeldPedDensity, kHeldScenarioDensity, kHeldSpecial0,
    kHeldSpecial1, kHeldFreeze, kHeldNoGravity, kHeldNoCollision, kHeldRunSpeed, kHeldOpacity, kHeldCarStrong,
    kHeldCarVisible, kHeldCarLights, kHeldCarEngineFire, kHeldCarTankFire, kHeldRepairEngine, kHeldRepairBody,
    kHeldRepairTank, kHeldKeepEngine, kHeldCarGravity, kHeldNoTrains, kHeldNoBoats, kHeldFlee, kHeldPartnerGod,
    kHeldNoShake, kHeldFilter, kHeldBlackout, kHeldSeatbelt, kHeldNoDispatch, kHeldDrunk, kHeldNitrous,
    kHeldRevealMap, kHeldRadarZoom, kHeldPoliceIgnoreIndex, kHeldEveryoneIgnoresIndex,
    kHeldRagdollImpact, kHeldRagdollBlock, kHeldEnginePower, kHeldTopSpeed, kHeldRunIndoors,
};

// The option each of those is for, to tell what it costs (Gta6GameTrust.cpp).
const char* OptionOf(int held) {
    switch (held) {
        case kHeldRagdoll: case kHeldRagdollImpact: case kHeldRagdollBlock: return "Player/Never ragdoll";
        case kHeldInvisible: return "Player/Invisible";
        case kHeldStamina: return "Player/Unlimited stamina";
        case kHeldFastRun: return "Player/Fast run";
        case kHeldBreath: return "Player/Unlimited breath";
        case kHeldCarGod: case kHeldCarDamage: return "Vehicles/Invincible vehicle";
        case kHeldTires: return "Vehicles/Bulletproof tires";
        case kHeldBike: return "Vehicles/Stay on bike";
        case kHeldAmmo: return "Weapons/Infinite ammo";
        case kHeldTimeScale: return "World/Game speed";
        case kHeldTraffic: case kHeldRandomTraffic: case kHeldParked: return "World/No traffic";
        case kHeldPeds: case kHeldScenarioPeds: return "World/No pedestrians";
        case kHeldPoliceIgnore: case kHeldPoliceIgnoreIndex: return "Police/Police ignore you";
        case kHeldEveryoneIgnores: case kHeldEveryoneIgnoresIndex: return "NPCs/Everyone ignores you";
        case kHeldNoCops: return "Police/No random police";
        case kHeldTrafficDensity: case kHeldRandomDensity: case kHeldParkedDensity: return "World/Traffic density";
        case kHeldPedDensity: case kHeldScenarioDensity: return "World/Pedestrian density";
        case kHeldSpecial0: case kHeldSpecial1: return "Player/Unlimited special ability";
        case kHeldFreeze: return "Player/Freeze yourself";
        case kHeldNoGravity: return "Player/No gravity";
        case kHeldNoCollision: return "Player/No collision";
        case kHeldRunSpeed: return "Player/Run speed";
        case kHeldOpacity: return "Player/Opacity";
        case kHeldCarStrong: case kHeldCarVisible: case kHeldCarLights: case kHeldCarEngineFire: case kHeldCarTankFire:
            return "Vehicles/No vehicle damage";
        case kHeldRepairEngine: case kHeldRepairBody: case kHeldRepairTank: return "Vehicles/Auto repair";
        case kHeldKeepEngine: return "Vehicles/Keep engine running";
        case kHeldCarGravity: return "Vehicles/No vehicle gravity";
        case kHeldNoTrains: return "World/No trains";
        case kHeldNoBoats: return "World/No boats";
        case kHeldFlee: return "NPCs/Everyone flees";
        case kHeldPartnerGod: return "Partner/Other character invincible";
        case kHeldNoShake: return "Camera and HUD/No camera shake";
        case kHeldFilter: return "Camera and HUD/Screen filter strength";
        case kHeldBlackout: return "World/Blackout";
        case kHeldSeatbelt: return "Vehicles/Seatbelt";
        case kHeldNoDispatch: return "Police/No police dispatched";
        case kHeldDrunk: return "Camera and HUD/Drunk effect";
        case kHeldNitrous: return "Vehicles/Unlimited nitrous";
        case kHeldRevealMap: return "Camera and HUD/Reveal the map";
        case kHeldRadarZoom: return "Camera and HUD/Minimap zoom";
        case kHeldEnginePower: return "Vehicles/Engine power";
        case kHeldTopSpeed: return "Vehicles/Top speed boost";
        case kHeldRunIndoors: return "Player/Run indoors";
        default: return "";  // the proofs are five options in one call
    }
}

using A = GameActions;

// The weather types ViceX offers: Leonida's own (the game's weather.xml,
// "americas" set, build 1.0.2.1, as rage.tools lists it). Each name's joaat is
// the hash the game's scripts pass (AM_Clear is 0xCF3A0F21, AM_Hurricane
// 0x03653F47...). A weather the game lacks does nothing and says so in the log.
const std::vector<Choice> kWeathers{
    {"AM_Clear", "Clear sky"},
    {"AM_Sunny", "Sunny"},
    {"AM_HighPressure", "Hot and dry"},
    {"AM_Scattered_Clouds", "Scattered clouds"},
    {"AM_Clouds", "Cloudy"},
    {"AM_Mixed", "Mixed"},
    {"AM_Mixed_Heavy", "Heavy clouds"},
    {"AM_OVERCAST_LIGHT", "Light overcast"},
    {"AM_Overcast", "Overcast"},
    {"AM_Haze", "Haze"},
    {"AM_VeryHaze", "Thick haze"},
    {"AM_Misty", "Misty"},
    {"AM_PatchyMist", "Patchy mist"},
    {"AM_Fog", "Fog"},
    {"AM_VeryFoggy", "Thick fog"},
    {"AM_Seafog", "Sea fog"},
    {"AM_Drizzle", "Drizzle"},
    {"AM_Shower", "Showers"},
    {"AM_Rain", "Rain"},
    {"AM_HeavyRain", "Heavy rain"},
    {"AM_Thunder", "Thunder"},
    {"AM_Thunder_Storm", "Thunderstorm"},
    {"AM_Tropical_Storm", "Tropical storm"},
    {"AM_Hurricane", "Hurricane"},
};

// A weather's hash: its name's, or the hash itself ("0x...").
std::uint32_t WeatherHash(const std::string& id) {
    if (id.rfind("0x", 0) == 0) return static_cast<std::uint32_t>(std::strtoul(id.c_str(), nullptr, 16));
    return Joaat(id);
}

// Explosion types for the shots: the game's explosion tags with a known name,
// by their index in explosion.meta (build 1.0.2.1, as rage.tools lists them).
struct ExplosionType {
    int index;
    const char* label;
};
constexpr ExplosionType kExplosiveShots[] = {
    {0, "Grenade"},          {1, "Sticky bomb"},     {25, "Dynamite"},       {26, "Dynamite stack"},
    {38, "Rocket"},          {5, "Car explosion"},   {6, "Plane explosion"}, {39, "Tanker explosion"},
    {7, "Petrol pump"},      {15, "Gas canister"},   {21, "Firework"},       {33, "Lightning strike"},
    {12, "Bullet impact"},   {13, "Smoke grenade"},  {14, "Tear gas"},       {37, "Flare"},
    {8, "Steam jet"},        {10, "Water jet"},      {52, "Air blast"},      {20, "Bird droppings"},
};
constexpr ExplosionType kFireShots[] = {
    {2, "Molotov"}, {3, "Volatile molotov"}, {4, "High-octane fire"}, {9, "Flame jet"},
    {30, "Fire arrow"}, {32, "Phosphorus round"},
};
template <std::size_t N>
std::vector<std::string> ExplosionLabels(const ExplosionType (&types)[N]) {
    std::vector<std::string> labels;
    for (const auto& type : types) labels.emplace_back(type.label);
    return labels;
}
template <std::size_t N>
int ExplosionAt(const ExplosionType (&types)[N], int pick) {
    return types[static_cast<std::size_t>(std::clamp(pick, 0, static_cast<int>(N) - 1))].index;
}

// The game is far bigger than the title's own DLLs, which darner names the same way.
constexpr std::uint32_t kMinImageBytes = 64u << 20;

std::string Hex(std::uint64_t value) {
    char text[24];
    std::snprintf(text, sizeof(text), "0x%llx", static_cast<unsigned long long>(value));
    return text;
}

}  // namespace

Gta6Game::Gta6Game(const std::filesystem::path& dataFolder, const std::atomic<bool>& stop)
    : dataFolder_(dataFolder), stop_(stop) {
    log::Write(std::string("Host: ") + HostName(host_));
    icons_.fill(-1);
    auto load = [this](const char* name) {
        const int image = overlay_.LoadImageFile(dataFolder_ / name);
        if (image < 0) log::Write(std::string("Missing image vicex/") + name + ", drawing a plain fallback");
        return image;
    };
    headers_[static_cast<std::size_t>(Header::Hologram)] = load("menu-header.png");
    headers_[static_cast<std::size_t>(Header::Obsidian)] = load("menu-header-obsidian.png");

    // Indexed by the Icon enum.
    constexpr std::array<const char*, kIconCount> kIconFiles{
        nullptr, "ui-search.png", "ui-chevron.png", "ui-arrow-left.png", "ui-toggle-track.png",
        "ui-toggle-fill.png", "ui-toggle-knob.png", "ui-scanlines.png", "ui-star.png",
        "ui-mark.png",
        "ui-corner-top-left.png", "ui-corner-top-right.png", "ui-corner-bottom-left.png", "ui-corner-bottom-right.png",
        "ui-word-vice.png", "ui-word-x-under.png", "ui-word-x-over.png", "ui-glow.png",
        "ui-sec-favorites.png", "ui-sec-recent.png", "ui-sec-player.png", "ui-sec-vehicles.png",
        "ui-sec-weapons.png", "ui-sec-world.png", "ui-sec-teleport.png", "ui-sec-partner.png",
        "ui-sec-display.png", "ui-sec-settings.png", "ui-sec-active.png",
    };
    for (std::size_t i = 0; i < kIconFiles.size(); ++i) {
        if (kIconFiles[i] != nullptr) icons_[i] = load(kIconFiles[i]);
    }
    MakeLights();
    LoadProfile();
    ReadGameData();
}

namespace {
// How light falls off, 0 where it's brightest to 1 where it's gone: eased,
// so a glow has no visible edge.
float Falloff(float t) {
    if (t >= 1.0f) return 0.0f;
    const float u = 1.0f - std::max(0.0f, t);
    const float smooth = u * u * (3.0f - 2.0f * u);
    return smooth * smooth;  // flat where it's brightest and where it ends, like a soft light
}
float Corner(float du, float dv) { return Falloff(std::sqrt(du * du + dv * dv)); }
}  // namespace

void Gta6Game::MakeLights() {
    struct Made {
        Icon icon;
        int width, height;
        float (*alpha)(float, float);
    };
    // Sized for the largest they're drawn at, so they're only scaled down.
    static constexpr Made kLights[] = {
        {Icon::FadeUp, 8, 96, [](float, float v) { return Falloff(1.0f - v); }},
        {Icon::FadeDown, 8, 96, [](float, float v) { return Falloff(v); }},
        {Icon::FadeLeft, 96, 8, [](float u, float) { return Falloff(1.0f - u); }},
        {Icon::FadeRight, 96, 8, [](float u, float) { return Falloff(u); }},
        {Icon::SoftTopLeft, 96, 96, [](float u, float v) { return Corner(1.0f - u, 1.0f - v); }},
        {Icon::SoftTopRight, 96, 96, [](float u, float v) { return Corner(u, 1.0f - v); }},
        {Icon::SoftBottomLeft, 96, 96, [](float u, float v) { return Corner(1.0f - u, v); }},
        {Icon::SoftBottomRight, 96, 96, [](float u, float v) { return Corner(u, v); }},
        {Icon::Disc, 128, 128, [](float u, float v) { return Corner(2.0f * u - 1.0f, 2.0f * v - 1.0f); }},
        {Icon::Line, 256, 4, [](float u, float) { return Falloff(std::fabs(2.0f * u - 1.0f)); }},
        {Icon::LineUp, 4, 256, [](float, float v) { return Falloff(std::fabs(2.0f * v - 1.0f)); }},
    };
    for (const Made& light : kLights) {
        icons_[static_cast<std::size_t>(light.icon)] = overlay_.MakeLight(light.width, light.height, light.alpha);
    }
}

Gta6Game::~Gta6Game() {
    // Don't leave the clock stopped when ViceX stops.
    if (frozen_) clock_.SetPaused(pausedBefore_);
    // Nor gravity changed.
    if (gravityChanged_) WriteMemory(gravity_, &kGravity, sizeof(kGravity));
    // Nor the clock's speed.
    if (minuteChanged_ && normalMinute_ > 0) clock_.SetMinuteLength(normalMinute_);
    // Nor the player invincible: the game's next update takes it off.
    if (actions_.Hooked()) {
        EndExtras();
        actions_.SetGod(false);
        actions_.KeepWantedAt(-1);
        Sleep(200);
    }
}

bool Gta6Game::ConnectToGame() {
    if (image_.base != 0) return true;
    if (!FindGameImage(kMinImageBytes, image_)) return false;
    log::Write("Found the game's image at " + Hex(image_.base) + " (" + std::to_string(image_.size >> 20) + " MB)");
    if (clock_.Locate(image_)) {
        const ClockLayout& at = clock_.Layout();
        log::Write("Clock found: time at +" + Hex(at.time) + ", pause at +" + Hex(at.pause) + ", minute length at +" +
                   Hex(at.msPerMinute));
    } else {
        log::Write("The clock's code isn't where ViceX looks: Time and Freeze time stay hidden");
    }
    FindGravity();
    if (player_.Locate(image_)) {
        log::Write("Player found: the pointer to the player's object is at +" + Hex(player_.Global() - image_.base));
    } else {
        log::Write("The player's code isn't where ViceX looks: Teleport and Coordinates stay hidden");
    }
    std::vector<std::string> lines;
    actions_.Start(image_, lines);
    for (const auto& line : lines) log::Write(line);
    catalog_ = ReadVehicleList();
    std::vector<std::string> names;
    for (const auto& category : catalog_) {
        for (const auto& model : category.models) {
            modelNames_[ModelKey(model.id)] = model.label;
            names.push_back(model.id);
        }
    }
    actions_.SetVehicleNames(names);
    if (actions_.CanSpawn()) {
        std::size_t models = 0;
        for (const auto& category : catalog_) models += category.models.size();
        log::Write(models == 0 ? "Vehicles: no vehicles.txt in vicex or the mods folder, so Spawn vehicle stays hidden"
                               : "Vehicles: " + std::to_string(models) + " models from vehicles.txt");
    }
    return true;
}

bool Gta6Game::Supports(const std::string& optionKey) {
    if (listEverything_) return true;
    // A page's row on the main menu or inside its parent category: kept when anything on its page is.
    static const std::set<std::string> kSubmenuRows{
        "Player/Body and clothes", "Player/Criminal profile", "Body and clothes/Wardrobe",
        "World/NPCs",              "World/Police",
        "Display/Camera and HUD",  "Display/ESP",
        "World/Sandbox",           "World/One person",      "World/Objects",
        "Player/Animations",       "Player/Training",       "Player/Items",          "Vehicles/Parts",
        "Vehicles/Saved vehicles", "Teleport/Places",       "World/Challenges",
        "Tools/Save copies",       "Tools/Pictures",        "World/Scenes",          "Tools/Rules",
        "Tools/Add-ons",
    };
    if (optionKey.rfind("Main menu/", 0) == 0 || kSubmenuRows.count(optionKey) != 0) return true;
    if (kDrawnOptions.count(optionKey) != 0) return true;
    if (optionKey == "Tools/Command console") return actions_.Hooked();
    if (optionKey.rfind("Wardrobe/", 0) == 0) return actions_.CanWardrobe();
    bool extra = false;
    if (const bool can = SupportsTrust(optionKey, extra); extra) return can;
    if (const bool can = SupportsKits(optionKey, extra); extra) return can;
    if (const bool can = SupportsExtra(optionKey, extra); extra) return can;
    if (optionKey == "Teleport/To coordinates" && player_.Located()) return true;
    if (optionKey == "Teleport/Undo last teleport") return actions_.CanTeleport() || player_.Located();
    // Set down on the ground there by the game's teleport, which finds it.
    if (optionKey == "Teleport/Landmarks") return landmarkCount_ > 0 && actions_.CanTeleport();
    // The game's own wallet and paint code, as worldsmith calls it.
    if (optionKey == "Player/Add cash") return actions_.CanCash();
    if (optionKey == "Camera and HUD/First person" || optionKey == "Camera and HUD/First person in vehicles") {
        return actions_.CanFirstPerson();
    }
    if (optionKey == "Weapons/No spread" || optionKey == "Weapons/No recoil") return actions_.CanGunplay();
    if (optionKey == "Player/Lock bank money") return actions_.CanDirect({direct::Fn::BankBalance, direct::Fn::MoneySplit, direct::Fn::TxRequestInit});
    if (optionKey == "Vehicles/Police siren") return actions_.CanSiren();
    if (optionKey == "Police/Clear heat" || optionKey == "Police/Clear identification") return actions_.CanClearPoliceRecords();
    if (optionKey == "Player/Set cash") return actions_.CanCash() && actions_.CanDirect({direct::Fn::CashBalance});
    if (optionKey == "Player/Set bank money") {
        return actions_.CanDirect({direct::Fn::PedInventory, direct::Fn::MoneySplit, direct::Fn::TxRequestInit, direct::Fn::BankBalance});
    }
    if (optionKey == "Player/Lock cash") return actions_.CanCash() && actions_.CanDirect({direct::Fn::CashBalance});
    if (optionKey == "Player/Add bank money") return actions_.CanDirect({direct::Fn::PedInventory, direct::Fn::MoneySplit, direct::Fn::TxRequestInit, direct::Fn::BankBalance});
    if (optionKey == "Vehicles/Paint" || optionKey == "Vehicles/Rainbow paint") return actions_.CanPaint();
    if (optionKey == "Vehicles/Remove tracker") return actions_.CanRemoveTracker();
    if (optionKey == "NPCs/Spawn person") return actions_.CanSpawnPeople();
    // Options made from the game data: not without it.
    for (std::size_t i = 0; i < std::size(kOutfitKeys); ++i) {
        if (optionKey == kOutfitKeys[i] && outfits_[i].empty()) return false;
    }
    if (optionKey == "World/Atmosphere") {
        return actions_.CanWeather() && actions_.HasNative(nat::kSetRain) && actions_.HasNative(nat::kSetWindSpeed);
    }
    for (const auto& option : kNativeOptions) {
        if (optionKey != option.key || (option.vehicle && !actions_.CanPlayerVehicle())) {
            continue;
        }
        bool all = true;
        for (std::uint64_t hash : option.natives) all = all && Have(hash);
        if (all) return true;
    }
    return MenuOnly(optionKey) || kPorted.count(optionKey) != 0 || (clock_.Located() && kClock.count(optionKey) != 0) ||
           (player_.Located() && kPlayer.count(optionKey) != 0) ||
           (gravity_ != 0 && kGravityOptions.count(optionKey) != 0) ||
           (actions_.CanWanted() && kWantedOptions.count(optionKey) != 0) ||
           (actions_.CanHeal() && kHealOptions.count(optionKey) != 0) ||
           (actions_.CanHeal() && actions_.CanPlayerVehicle() && kRepairOptions.count(optionKey) != 0) ||
           (actions_.CanGod() && kGodOptions.count(optionKey) != 0) ||
           (actions_.CanWeather() && kWeatherOptions.count(optionKey) != 0) ||
           (actions_.CanPlayerVehicle() && player_.Located() && optionKey == "Display/Speedometer") ||
           (actions_.CanPlayerVehicle() && player_.Located() && optionKey == "Display/Speed units") ||
           (actions_.CanSpawn() && !catalog_.empty() &&
            (kSpawnOptions.count(optionKey) != 0 || OnSpawnPage(optionKey) ||
             (optionKey.rfind("Spawner/", 0) == 0 && optionKey != "Spawner/Spawn with max performance" &&
              optionKey != "Spawner/Spawn inside")));
}

std::string Gta6Game::WhyNot(const std::string& optionKey) {
    // The data files the payload carries.
    for (std::size_t i = 0; i < std::size(kOutfitKeys); ++i) {
        if (optionKey == kOutfitKeys[i] && outfits_[i].empty()) return "Needs vicex\\outfits.txt: reinstall ViceX";
    }
    if ((optionKey == "Teleport/Landmarks" || optionKey.rfind("Places/", 0) == 0) && landmarkCount_ == 0) return "Needs vicex\\locations.txt: reinstall ViceX";
    if (catalog_.empty() && (optionKey.rfind("Spawner/", 0) == 0 || kSpawnOptions.count(optionKey) != 0)) {
        return "Needs vicex\\vehicles.txt: reinstall ViceX";
    }
    if ((optionKey == "NPCs/Spawn person" || optionKey == "NPCs/Spawn person by name" || optionKey == "Objects/Spawn object by name" ||
         optionKey == "Objects/Spawn an object" ||
         optionKey.rfind("Body and clothes/Play as", 0) == 0 || optionKey == "Body and clothes/Back to your character") &&
        !actions_.CanRunScripts()) {
        return "Needs ViceHook, which comes with VODKA";
    }
    if (!actions_.Hooked()) return "ViceX couldn't reach the game's code: see vicex\\vicex.log";
    return "The game code it needs wasn't found in this game build";
}

bool Gta6Game::Have(std::uint64_t hash) const {
    if (hash >= need::kLast) return actions_.HasNative(hash);
    using F = direct::Fn;
    const auto can = [this](std::initializer_list<F> fns) { return actions_.CanDirect(fns); };
    switch (hash) {
        case need::kPools:
            return actions_.CanPools();
        case need::kShots: {
            const bool told = actions_.HasNative(native::kIsPedShooting) || can({F::WeaponManager, F::CurrentWeapon});
            const bool aimed = (actions_.HasNative(native::kGetGameplayCamCoord) &&
                                actions_.HasNative(native::kGetGameplayCamRot) &&
                                actions_.HasNative(native::kStartShapeTestNow) &&
                                actions_.HasNative(native::kGetShapeTestResult)) ||
                               actions_.CanPools();
            return told && aimed;
        }
        case need::kExplosion:
            return can({F::AddExplosion, F::ExplosionPart}) || actions_.HasNative(native::kAddExplosion);
        case need::kGiveAll:
            return can({F::PedInventory, F::AddWeapon, F::AddWeaponAmmo});
        case need::kRemoveWeapons:
            return can({F::RemoveAllWeapons}) || can({F::PedInventory, F::RemoveCategory});
        case need::kRefill:
            return can({F::WeaponManager, F::SetAmmoInClip}) || can({F::WeaponManager, F::PedInventory, F::AddWeaponAmmo});
        case need::kInfiniteAmmo:
            return can({F::PedInventory, F::SetPedInfiniteAmmo}) ||
                   can({F::WeaponManager, F::CurrentWeapon, F::SetWeaponInfinite});
        case need::kNoReload:
            return can({F::PedInventory, F::SetPedInfiniteClip}) || can({F::PedAmmo});
        case need::kDamage:
            return can({F::PedDamage});
        case need::kLoadout:
            return can({F::GiveLoadout});
        case need::kBounty:
            return can({F::ClearBounty}) || can({F::SetWantedLevel});
        case need::kSixStars:
            return can({F::SetWantedLevel});
        case need::kWitnesses:
            return can({F::PedConfigFlags}) && actions_.CanPools();
        case need::kRefuel:
            return can({F::VehicleFuel, F::FillFuelTanks});
        case need::kFuelHold:
            return can({F::VehicleFuel, F::FillFuelTanks}) || can({F::ScriptHandle, F::FuelRate});
        case need::kNeon:
            return can({F::VehicleEngine, F::VehicleNeonFlags});
        case need::kDrift:
            return can({F::ScriptHandle, F::ReduceGrip});
        case need::kNightVision:
            return can({F::NightVision});
        case need::kThermal:
            return can({F::Thermal});
        case need::kStats:
            return actions_.CanStats();
        case need::kClean:
            return can({F::PedCleanDamage});
        case need::kRelationship:
            return can({F::RelSetTier, F::RelSetScore});
        case need::kMission:
            return can({F::UiEvent});
        case need::kDirt:
            return can({F::VehicleDirt, F::SetDirt});
        case need::kBoard:
            return can({F::PedIntoVehicle, F::VehicleSeats}) && actions_.CanPools();
        case need::kAutopilot:
            return can({F::DriveTo, F::ScriptHandle, F::ClearTasks}) && actions_.HasNative(native::kIsWaypointActive) &&
                   actions_.HasNative(native::kGetWaypointCoords);
        case need::kStance:
            return can({F::PedStance});
        case need::kCower:
            return can({F::Cower, F::ScriptHandle});
        case need::kMemory:
            return actions_.CanPools();
        case need::kPhysique:
            return can({F::EntityFromId, F::SetBodyControl});
        case need::kOutfit:
            return can({F::OutfitLookup, F::OutfitRandom, F::OutfitApply});
        case need::kLivery:
            return can({F::ScriptHandle, F::Variation, F::ApplyVariation, F::SetLivery, F::GetLivery});
        case need::kExtras:
            return can({F::ScriptHandle, F::Variation, F::ApplyVariation, F::ExtraComp, F::ExtraOn, F::ExtraOff});
        case need::kSize:
            return kSizeWorks;
        case need::kGuards:
            return actions_.CanSpawnPeople() && actions_.CanPools() &&
                   can({F::ScriptHandle, F::PedConfigFlags, F::GiveLoadout, F::EquipWeapon, F::ProofComp, F::ProofFlag,
                        F::RelGroup, F::AddToGroup, F::FollowOffset, F::CombatPed, F::DestroyEntity});
        default:
            return false;
    }
}

bool Gta6Game::OnSpawnPage(const std::string& optionKey) const {
    return OnSpawnerPage(catalog_, optionKey);
}

void Gta6Game::FindGravity() {
    std::uint8_t code[9] = {};
    if (kGravityReadRva + sizeof(code) > image_.size ||
        ReadMemory(image_.base + kGravityReadRva, code, sizeof(code)) != sizeof(code)) {
        return;
    }
    // vbroadcastss xmm0,[rip+rel32]
    if (code[0] != 0xC4 || code[1] != 0xE2 || code[2] != 0x79 || code[3] != 0x18 || code[4] != 0x05) {
        log::Write("The gravity's code isn't where ViceX looks: Gravity stays hidden");
        return;
    }
    std::int32_t rel = 0;
    std::memcpy(&rel, code + 5, sizeof(rel));
    const std::int64_t rva = static_cast<std::int64_t>(kGravityReadRva) + 9 + rel;
    float value = 0.0f;
    if (rva <= 0 || rva + 4 > image_.size ||
        ReadMemory(image_.base + static_cast<std::uintptr_t>(rva), &value, sizeof(value)) != sizeof(value) ||
        (value != 0.0f && std::fabs(value - kGravity) > 0.01f)) {
        log::Write("The gravity isn't -9.8 where ViceX looks: Gravity stays hidden");
        return;
    }
    gravity_ = image_.base + static_cast<std::uintptr_t>(rva);
    gravityChecked_ = value != 0.0f;
    log::Write("Gravity found at +" + Hex(static_cast<std::uint64_t>(rva)) +
               (gravityChecked_ ? "" : " (the game sets it when it starts)"));
}

void Gta6Game::SetGravity(int level) {
    if (gravity_ == 0) return;
    if (!gravityChecked_) {
        // Only once the game has put its -9.8 there.
        float now = 0.0f;
        if (!ReadMemory(gravity_, &now, sizeof(now)) || std::fabs(now - kGravity) > 0.01f) {
            log::Write("Gravity: the game hasn't set its gravity yet; load the story first");
            return;
        }
        gravityChecked_ = true;
    }
    static constexpr float kScale[] = {1.0f, 0.5f, 0.2f, 0.0f};  // normal, low, very low, none
    const float value = kGravity * kScale[level < 0 || level > 3 ? 0 : level];
    if (WriteMemory(gravity_, &value, sizeof(value))) gravityChanged_ = level != 0;
}

float Gta6Game::GameFps() {
    HWND window = overlay_.GameWindow();
    if (window == nullptr) return -1.0f;
    const unsigned long long now = GetTickCount64();
    if (now - fpsReadAt_ >= 500) {
        fpsReadAt_ = now;
        // Without a message to the window's thread, which may be busy.
        wchar_t title[512] = {};
        const int length = InternalGetWindowText(window, title, static_cast<int>(std::size(title)));
        const float fps = FpsFromDarnerTitle(std::wstring(title, length > 0 ? static_cast<std::size_t>(length) : 0));
        if (fps >= 0.0f) gameFps_ = fps;
    }
    return gameFps_;
}

bool Gta6Game::PlayerPosition(Vec3& position) {
    return player_.Position(position.x, position.y, position.z);
}

// Where you were before the last teleport, for Teleport > Undo last teleport.
void Gta6Game::RememberSpot() {
    Vec3 now;
    if (!PlayerPosition(now)) return;
    undoSpot_ = now;
    haveUndo_ = true;
}

bool Gta6Game::TeleportTo(const Vec3& position) {
    RememberSpot();
    // The game's own teleport when its natives were found: the physics and
    // the ground streamed in follow, as when the game moves the player.
    if (actions_.CanTeleport()) {
        actions_.Teleport(position.x, position.y, position.z);
        return true;
    }
    Vec3 now;
    if (!PlayerPosition(now)) return false;
    const bool moved = player_.MoveBy(position.x - now.x, position.y - now.y, position.z - now.z);
    if (!moved) log::Write("Teleport: the player's object, component or physics body didn't check out; nothing moved");
    return moved;
}

bool Gta6Game::TeleportForward(float meters) {
    float x = 0.0f, y = 0.0f;
    Vec3 now;
    if (!player_.Facing(x, y) || !PlayerPosition(now)) return false;
    return TeleportTo(Vec3{now.x + x * meters, now.y + y * meters, now.z});
}

int Gta6Game::WantedLevel() { return std::max(0, actions_.WantedLevel()); }

void Gta6Game::ClearWantedLevel() {
    // The trainer asks every frame while Never wanted is on; BeginFrame lets
    // go a second after it stops asking.
    actions_.KeepWantedAt(0);
    clearAskedAt_ = GetTickCount64();
}

std::vector<Choice> Gta6Game::WeatherTypes() { return kWeathers; }

void Gta6Game::SetWeather(const std::string& weatherId) { actions_.ForceWeather(WeatherHash(weatherId)); }

// Teleport > Landmarks, from vicex\locations.txt: "GTA VI Landmarks Data"
// (CC BY 4.0) by gtadb.org and contributors (tools/make-landmarks.mjs). A line
// per place, "id|x|y|z|region|district|category|flags|name|area"; z 0 means
// "set down on the ground there". Places flagged closed, demolished, under
// construction or maybe not there are left out. The positions are placed by
// the community and approximate.
std::vector<Place> Gta6Game::Landmarks() {
    std::vector<Place> places;
    spots_.clear();
    std::ifstream file(dataFolder_ / "locations.txt");
    std::string line;
    while (std::getline(file, line) && places.size() < 2000) {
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
        spots_.push_back({place, cells[4], cells[6]});
        places.push_back(std::move(place));
    }
    landmarkCount_ = places.size();
    if (!places.empty()) log::Write("Teleport: " + std::to_string(places.size()) + " landmarks from locations.txt");
    return places;
}

// The vehicles to offer, from vicex\vehicles.txt or worldsmith's
// vehicles.txt in the mods folder. Names come from the game's data, so
// they're not part of ViceX: the file ships in the zip, not the source.
// A line per model, "key name size", and, after it,
// "| Category/Kind | Name shown" (the game's class and name, from the game's
// vehicles.meta as rage.tools lists it). Lines without them go in one list
// until the game says what each model is (ClassifyVehicles).
std::vector<VehicleCategory> Gta6Game::ReadVehicleList() const {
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
    for (const auto& path : {dataFolder_ / "vehicles.txt", dataFolder_.parent_path() / "vehicles.txt"}) {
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

void Gta6Game::ClassifyVehicles() {
    // Already sorted by vehicles.txt's kinds: nothing to ask the game.
    if (catalog_.size() != 1 || catalog_[0].name != "All vehicles") {
        log::Write("Vehicles: " + std::to_string(catalog_.size()) + " kinds from vehicles.txt");
        return;
    }
    std::vector<Choice> models;
    for (const auto& category : catalog_) models.insert(models.end(), category.models.begin(), category.models.end());
    if (models.empty() || !actions_.Hooked()) return;
    // The game fills its model table while it loads: tried every second, up
    // to 90 s, until it knows most of the list.
    std::vector<int> types(models.size(), -1);
    std::size_t known = 0;
    const ULONGLONG giveUp = GetTickCount64() + 90000;
    while (!stop_.load()) {
        if (actions_.LoadModels()) {
            known = 0;
            for (std::size_t i = 0; i < models.size(); ++i) {
                types[i] = actions_.VehicleType(ModelKey(models[i].id));
                if (types[i] >= 0) ++known;
            }
            if (known * 2 >= models.size()) break;
        }
        if (GetTickCount64() > giveUp) break;
        Sleep(1000);
    }
    if (known * 2 < models.size()) {
        log::Write("Vehicles: the game's model table knows " + std::to_string(known) + " of " + std::to_string(models.size()) +
                   " models, so they stay in one list");
        return;
    }
    using direct::VehicleKind;
    std::vector<VehicleCategory> kinds;
    for (int k = 0; k < static_cast<int>(VehicleKind::Count); ++k) {
        VehicleCategory category;
        category.name = direct::VehicleKindName(static_cast<VehicleKind>(k));
        for (std::size_t i = 0; i < models.size(); ++i) {
            if (direct::KindOfVehicleType(types[i]) == static_cast<VehicleKind>(k)) category.models.push_back(models[i]);
        }
        if (!category.models.empty()) kinds.push_back(std::move(category));
    }
    catalog_ = std::move(kinds);
    std::string counts;
    for (const auto& category : catalog_) {
        counts += (counts.empty() ? "" : ", ") + category.name + " " + std::to_string(category.models.size());
    }
    log::Write("Vehicles: sorted by the game's model table (" + std::to_string(known) + " of " +
               std::to_string(models.size()) + " known): " + counts);
}

std::vector<VehicleCategory> Gta6Game::VehicleCatalog() { return catalog_; }

bool Gta6Game::SpawnVehicle(const std::string& modelId) {
    if (!actions_.CanSpawn()) return false;
    actions_.Spawn(ModelKey(modelId), spawnInside_);
    VehicleAsked(modelId);
    return true;
}

// ---------- Options done with natives ----------

void Gta6Game::Hold(int id, std::uint64_t hash, Args args, int every, std::uint64_t offHash, Args off) {
    if (id <= 0 || id >= static_cast<int>(held_.size())) return;
    Held& held = held_[static_cast<std::size_t>(id)];
    held.askedAt = GetTickCount64();
    const std::vector<GameActions::Arg> wanted(args);
    const bool same = held.on && wanted.size() == held.args.size() &&
                      std::equal(wanted.begin(), wanted.end(), held.args.begin(),
                                 [](const GameActions::Arg& a, const GameActions::Arg& b) {
                                     return a.kind == b.kind && a.value == b.value;
                                 });
    if (same) return;
    actions_.Keep(id, hash, wanted, every);
    held.on = true;
    held.by = OptionOf(id);
    held.args = wanted;
    held.offHash = offHash;
    held.off = std::vector<GameActions::Arg>(off);
}

void Gta6Game::Release(int id) {
    if (id <= 0 || id >= static_cast<int>(held_.size())) return;
    Held& held = held_[static_cast<std::size_t>(id)];
    if (!held.on) return;
    actions_.Stop(id);
    if (held.offHash != 0) actions_.Call(held.offHash, held.off, false);
    held.on = false;
}

void Gta6Game::ReleaseLapsed() {
    // The trainer asks every frame while an option is on; one it stopped
    // asking for (turned off, or the menu reset) is undone.
    const unsigned long long now = GetTickCount64();
    for (std::size_t id = 1; id < held_.size(); ++id) {
        if (held_[id].on && now - held_[id].askedAt > 750) Release(static_cast<int>(id));
    }
}

// SET_PED_CAN_RAGDOLL alone, kept every half second, didn't keep you on
// your feet (explosions at six stars still knocked the player down): it's
// kept every frame, with bumps and every ragdoll cause blocked too. The
// method Kerosene 0.10 found in game (lemonteaau's #16).
void Gta6Game::SetNeverRagdoll(bool on) {
    if (!on) {
        Release(kHeldRagdollImpact);
        Release(kHeldRagdollBlock);
        return Release(kHeldRagdoll);
    }
    Hold(kHeldRagdoll, nat::kSetPedCanRagdoll, {A::Me(), A::Num(0)}, 1, nat::kSetPedCanRagdoll, {A::Me(), A::Num(1)});
    if (actions_.HasNative(nat::kSetPedCanRagdollFromPlayerImpact)) {
        Hold(kHeldRagdollImpact, nat::kSetPedCanRagdollFromPlayerImpact, {A::Me(), A::Num(0)}, 1,
             nat::kSetPedCanRagdollFromPlayerImpact, {A::Me(), A::Num(1)});
    }
    if (actions_.HasNative(nat::kSetRagdollBlockingFlags) && actions_.HasNative(nat::kClearRagdollBlockingFlags)) {
        Hold(kHeldRagdollBlock, nat::kSetRagdollBlockingFlags, {A::Me(), A::Num(nat::kRagdollBlockAll)}, 1,
             nat::kClearRagdollBlockingFlags, {A::Me(), A::Num(nat::kRagdollBlockAll)});
    }
}

void Gta6Game::SetInvisible(bool on) {
    if (!on) return Release(kHeldInvisible);
    Hold(kHeldInvisible, nat::kSetEntityVisible, {A::Me(), A::Num(0)}, 30, nat::kSetEntityVisible, {A::Me(), A::Num(1)});
}

void Gta6Game::RestoreStaminaThisFrame() {
    Hold(kHeldStamina, nat::kChangePedStamina, {A::Me(), A::Float(100.0f)}, 20);
}

// The move rate's handler drops anything above 1.15 (Kerosene, measured in
// game), so it plays the legs at most that much faster; the rest of the
// speed is GameActions' push (SetRunBoost).
void Gta6Game::SetFastRun(bool on) {
    fastRunTimes_ = on ? 1.45f : 1.0f;
    actions_.SetRunBoost(std::max(fastRunTimes_, runSpeedTimes_));
    if (!on) return Release(kHeldFastRun);
    Hold(kHeldFastRun, nat::kSetPedMoveRateOverride, {A::Me(), A::Float(1.15f)}, 1, nat::kSetPedMoveRateOverride,
         {A::Me(), A::Float(1.0f)});
}

void Gta6Game::SetUnlimitedBreath(bool on) {
    if (!on) return Release(kHeldBreath);
    Hold(kHeldBreath, nat::kSetPedMaxTimeUnderwater, {A::Me(), A::Float(100000.0f)}, 60, nat::kSetPedMaxTimeUnderwater,
         {A::Me(), A::Float(10.0f)});
}

void Gta6Game::SuperJumpThisFrame() { actions_.SuperJump(); }

namespace {
// The first gamepad, through XInput loaded when first needed.
bool ReadPad(XINPUT_GAMEPAD& pad) {
    using GetState = DWORD(WINAPI*)(DWORD, XINPUT_STATE*);
    static const GetState getState = [] {
        HMODULE library = LoadLibraryW(L"xinput1_4.dll");
        return library != nullptr ? reinterpret_cast<GetState>(GetProcAddress(library, "XInputGetState")) : nullptr;
    }();
    XINPUT_STATE state{};
    if (getState == nullptr || getState(0, &state) != ERROR_SUCCESS) return false;
    pad = state.Gamepad;
    return true;
}

bool GameInFront() {
    DWORD process = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &process);
    return process == GetCurrentProcessId();
}

float Stick(SHORT value) {
    constexpr float kDeadZone = 7849.0f;  // XINPUT_GAMEPAD_LEFT_THUMB_DEADZONE
    const float v = static_cast<float>(value);
    if (std::fabs(v) < kDeadZone) return 0.0f;
    return std::clamp((v - std::copysign(kDeadZone, v)) / (32767.0f - kDeadZone), -1.0f, 1.0f);
}
}  // namespace

void Gta6Game::ReadFlyKeys(float& forward, float& right, float& up, bool& fast) {
    // Keyboard: W/S forward and back, A/D sideways, Space up, Ctrl down,
    // Shift faster. Gamepad: the left stick, X up, B down, A faster.
    if (!GameInFront()) return;
    const auto down = [](int key) { return (GetAsyncKeyState(key) & 0x8000) != 0; };
    forward = (down('W') ? 1.0f : 0.0f) - (down('S') ? 1.0f : 0.0f);
    right = (down('D') ? 1.0f : 0.0f) - (down('A') ? 1.0f : 0.0f);
    up = (down(VK_SPACE) ? 1.0f : 0.0f) - (down(VK_CONTROL) ? 1.0f : 0.0f);
    fast = down(VK_SHIFT);
    XINPUT_GAMEPAD pad{};
    if (!ReadPad(pad)) return;
    forward = std::clamp(forward + Stick(pad.sThumbLY), -1.0f, 1.0f);
    right = std::clamp(right + Stick(pad.sThumbLX), -1.0f, 1.0f);
    up = std::clamp(up + ((pad.wButtons & XINPUT_GAMEPAD_X) != 0 ? 1.0f : 0.0f) -
                        ((pad.wButtons & XINPUT_GAMEPAD_B) != 0 ? 1.0f : 0.0f),
                    -1.0f, 1.0f);
    fast = fast || (pad.wButtons & XINPUT_GAMEPAD_A) != 0;
}

void Gta6Game::FlyThisFrame() {
    float forward = 0.0f, right = 0.0f, up = 0.0f;
    bool fast = false;
    ReadFlyKeys(forward, right, up, fast);
    actions_.Fly(forward, right, up, fast);
}

const char* Gta6Game::PersonLabel(int pick) {
    return pick >= 0 && pick < static_cast<int>(std::size(kGuardKinds)) ? kGuardKinds[pick].label : nullptr;
}

std::uint64_t Gta6Game::PersonModel(int pick) {
    return kGuardKinds[static_cast<std::size_t>(std::clamp(pick, 0, static_cast<int>(std::size(kGuardKinds)) - 1))].model;
}

void Gta6Game::StopFlying() { actions_.StopFlying(); }

void Gta6Game::CleanPlayer() {
    if (Have(need::kClean)) actions_.Do(A::DirectOp::CleanPlayer);
    actions_.Call(nat::kClearPedBloodDamage, {A::Me()});
    actions_.Call(nat::kClearPedWetness, {A::Me()});
    actions_.Call(nat::kClearPedEnvDirt, {A::Me()});
}

bool Gta6Game::AddCash(int amount) {
    if (!actions_.CanCash() || amount <= 0) return false;
    actions_.AddCash(static_cast<std::uint64_t>(amount));
    return true;
}

bool Gta6Game::AddBankMoney(int amount) {
    if (!actions_.CanDirect({direct::Fn::PedInventory, direct::Fn::MoneySplit, direct::Fn::TxRequestInit, direct::Fn::BankBalance}) || amount <= 0) return false;
    actions_.Do(A::DirectOp::BankCash, 0.0f, 0.0f, 0.0f, static_cast<std::uint64_t>(amount));
    return true;
}

bool Gta6Game::PaintVehicle(brand::Rgba color) {
    if (!actions_.CanPaint() || actions_.PlayerVehicle() == 0) return false;
    actions_.Paint(color.r / 255.0f, color.g / 255.0f, color.b / 255.0f);
    return true;
}

void Gta6Game::RainbowPaintThisFrame(brand::Rgba color) {
    // Ten times a second is smooth enough.
    const unsigned long long now = GetTickCount64();
    if (now - rainbowAt_ < 100 || !actions_.CanPaint() || actions_.PlayerVehicle() == 0) return;
    rainbowAt_ = now;
    actions_.Paint(color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, true);
}

bool Gta6Game::RepairVehicle() {
    if (!InVehicle() || !actions_.CanHeal()) return false;
    // The game's health cheat: it also repairs the vehicle the player is in
    // (SET_VEHICLE_FIXED faulted inside the game).
    actions_.Heal();
    return true;
}

bool Gta6Game::FlipVehicle() {
    if (!InVehicle()) return false;
    actions_.Call(nat::kSetVehicleOnGroundProperly, {A::Car(), A::Num(0), A::Num(0), A::Num(0)});
    return true;
}

bool Gta6Game::UpgradeVehicle() {
    if (!InVehicle() || !actions_.HasNative(nat::kSetVehicleCheatPowerIncrease)) return false;
    actions_.Call(nat::kSetVehicleCheatPowerIncrease, {A::Car(), A::Float(1.8f)});
    return true;
}

bool Gta6Game::CleanVehicle() {
    if (!InVehicle()) return false;
    actions_.Call(nat::kSetVehicleDirtLevel, {A::Car(), A::Float(0.0f)});
    return true;
}

bool Gta6Game::BoostVehicle() {
    if (!InVehicle()) return false;
    actions_.Call(nat::kSetVehicleForwardSpeed, {A::Car(), A::Float(std::max(speed_, 0.0f) + 20.0f), A::Num(0)});
    return true;
}

bool Gta6Game::DeleteVehicle() {
    if (!InVehicle()) return false;
    // Only a mission's own entity can be deleted; the native clears the reference.
    actions_.Call(nat::kSetEntityAsMissionEntity, {A::Car(), A::Num(1), A::Num(1)});
    actions_.Call(nat::kDeleteEntity, {A::CarAddress()});
    return true;
}

void Gta6Game::SetVehicleInvincible(bool on) {
    if (!on) {
        Release(kHeldCarGod);
        return Release(kHeldCarDamage);
    }
    Hold(kHeldCarGod, native::kSetEntityInvincible, {A::Car(), A::Num(1)}, 30, native::kSetEntityInvincible,
         {A::Car(), A::Num(0)});
    Hold(kHeldCarDamage, nat::kSetEntityCanBeDamaged, {A::Car(), A::Num(0)}, 30, nat::kSetEntityCanBeDamaged,
         {A::Car(), A::Num(1)});
}

void Gta6Game::SetBulletproofTires(bool on) {
    if (!on) return Release(kHeldTires);
    Hold(kHeldTires, nat::kSetVehicleTyresCanBurst, {A::Car(), A::Num(0)}, 60, nat::kSetVehicleTyresCanBurst,
         {A::Car(), A::Num(1)});
}

void Gta6Game::SetStayOnBike(bool on) {
    if (!on) return Release(kHeldBike);
    // 1: never knocked off; 0: the game's default. Getting on a bike or a
    // mission can set it back, and a crash in between throws you off: kept
    // every few frames (Kerosene holds it every frame while you ride).
    Hold(kHeldBike, nat::kSetPedCanBeKnockedOffVehicle, {A::Me(), A::Num(1)}, 5, nat::kSetPedCanBeKnockedOffVehicle,
         {A::Me(), A::Num(0)});
}

bool Gta6Game::EnterLastVehicle() {
    if (!actions_.HasNative(native::kSetPedIntoVehicle)) return false;
    // The driver's seat (-1).
    actions_.Call(native::kSetPedIntoVehicle, {A::Me(), A::LastCar(), A::Num(~0ull)});
    return true;
}

void Gta6Game::GiveLoadout(const char* name) {
    if (Have(need::kLoadout)) return actions_.Do(A::DirectOp::GiveLoadout, 0.0f, 0.0f, 0.0f, Joaat(name));
    actions_.Call(nat::kGiveWeaponCollectionToPed, {A::Me(), A::Num(Joaat(name)), A::Num(Joaat(kLoadoutType))});
}

void Gta6Game::GiveAllWeapons() {
    if (Have(need::kGiveAll)) return actions_.Do(A::DirectOp::GiveAllWeapons);
    GiveLoadout(kLoadouts[0].name);
    FillAmmo();
}

void Gta6Game::FillAmmo() {
    if (Have(need::kRefill)) return actions_.Do(A::DirectOp::RefillAmmo);
    for (const char* type : kAmmoTypes) {
        actions_.Call(nat::kSetPedAmmoByType, {A::Me(), A::Num(Joaat(type)), A::Num(9999), A::Num(0)});
    }
}

void Gta6Game::SetInfiniteAmmo(bool on) {
    if (Have(need::kInfiniteAmmo)) {
        // Kept while asked each frame; undone once it no longer is.
        if (on) actions_.KeepDirect(A::kHoldInfiniteAmmo);
        return;
    }
    if (!on) return Release(kHeldAmmo);
    Hold(kHeldAmmo, nat::kSetPedInfiniteAmmoClip, {A::Me(), A::Num(1)}, 60, nat::kSetPedInfiniteAmmoClip,
         {A::Me(), A::Num(0)});
}

void Gta6Game::SetTimeScale(float scale) {
    // Yours, from the menu: Chaos mode's slow motion leaves it alone.
    if (std::fabs(scale - 1.0f) >= 0.01f) timeScaleAt_ = GetTickCount64();
    HoldTimeScale(scale);
}

void Gta6Game::HoldTimeScale(float scale) {
    if (std::fabs(scale - 1.0f) < 0.01f) return Release(kHeldTimeScale);
    Hold(kHeldTimeScale, nat::kSetTimeScale, {A::Float(scale)}, 30, nat::kSetTimeScale, {A::Float(1.0f)});
}

void Gta6Game::TrafficOffThisFrame() {
    Hold(kHeldTraffic, nat::kVehicleDensityThisFrame, {A::Float(0.0f)}, 1);
    Hold(kHeldRandomTraffic, nat::kRandomVehicleDensityThisFrame, {A::Float(0.0f)}, 1);
    Hold(kHeldParked, nat::kParkedVehicleDensityThisFrame, {A::Float(0.0f)}, 1);
}

void Gta6Game::PedestriansOffThisFrame() {
    Hold(kHeldPeds, nat::kPedDensityThisFrame, {A::Float(0.0f)}, 1);
    Hold(kHeldScenarioPeds, nat::kScenarioPedDensityThisFrame, {A::Float(0.0f)}, 1);
}

void Gta6Game::ClearArea() {
    // People and vehicles within 80 m of the player: the game's own clear,
    // then what it left, one by one (vehicles first, so their riders go with
    // them), sparing you and yours and a story mission's own.
    actions_.Call(nat::kClearArea, {A::Pos(), A::Float(80.0f), A::Num(kClearAreaFlags)});
    if (actions_.CanPools()) {
        actions_.Nearby(GameActions::NearbyOp::Clear, true, 80.0f);
        actions_.Nearby(GameActions::NearbyOp::Clear, false, 80.0f);
    }
}

// ---------- GTA VI's own options ----------

std::vector<GamePage> Gta6Game::GamePages() {
    std::vector<GamePage> pages{
        {"Body and clothes", brand::kPlayer, Icon::SectionPlayer, "Player"},
        {"Wardrobe", brand::kPlayer, Icon::SectionPlayer, "Body and clothes"},
        {"Criminal profile", brand::kPlayer, Icon::SectionPlayer, "Player"},
        {"NPCs", brand::kWorld, Icon::SectionWorld, "World"},
        {"Police", brand::kWorld, Icon::SectionWorld, "World"},
        {"Missions", brand::kTeleport, Icon::SectionTeleport},
        {"Camera and HUD", brand::kDisplay, Icon::SectionDisplay, "Display"},
        {"Radio", brand::kVehicles, Icon::SectionVehicles, "Vehicles"},
        {"ESP", brand::kDisplay, Icon::SectionDisplay, "Display"},
        {"Tools", brand::kFavorites, Icon::SectionSettings, "", "ViceX"},
    };
    AddExtraPages(pages);
    AddTrustPages(pages);
    AddKitPages(pages);
    return pages;
}

std::vector<GameOption> Gta6Game::GameOptions() {
    using K = GameOption::Kind;
    using Labels = std::vector<std::string>;
    const auto toggle = [](const char* page, const char* label, const char* help) {
        return GameOption{page, label, help, K::Toggle, {}};
    };
    const auto action = [](const char* page, const char* label, const char* help) {
        return GameOption{page, label, help, K::Action, {}};
    };
    // live: used as soon as the pick changes, and kept with the settings.
    const auto choice = [](const char* page, const char* label, const char* help, Labels choices, bool live = false) {
        return GameOption{page, label, help, K::Choice, std::move(choices), live};
    };
    const Labels attitudes{"Friendly", "Neutral", "Hostile"};
    Labels builds, guards, guardWeapons, liveries;
    for (const Build& b : kBuilds) builds.emplace_back(b.label);
    for (const GuardKind& g : kGuardKinds) guards.emplace_back(g.label);
    for (const GuardWeapon& w : kGuardWeapons) guardWeapons.emplace_back(w.label);
    for (int i = 1; i <= 10; ++i) liveries.push_back(std::to_string(i));
    Labels extras{"All on", "All off"};
    for (int i = 1; i <= 13; ++i) extras.push_back(std::to_string(i));
    Labels wardrobeKinds;
    for (int i = 0; i < GameActions::kWardrobeKindCount; ++i) wardrobeKinds.emplace_back(GameActions::kWardrobeKinds[i].label);
    std::array<Labels, 3> outfitNames;
    for (std::size_t i = 0; i < outfits_.size(); ++i) {
        for (const Outfit& o : outfits_[i]) outfitNames[i].push_back(o.name);
    }
    std::vector<GameOption> options{
        // Body and clothes
        choice("Body and clothes", "Physique",
               "Your character's build, without the gym; kept with your settings (Game's own: ViceX stops changing it)",
               builds, true),
        action("Body and clothes", "Random outfit", "A random outfit of the game's for the character you play"),
        choice("Body and clothes", "Jason's outfits", "Puts on one of Jason's outfits; Select applies it",
               outfitNames[0]),
        choice("Body and clothes", "Lucia's outfits", "Puts on one of Lucia's outfits; Select applies it",
               outfitNames[1]),
        choice("Body and clothes", "Other outfits",
               "Outfits made for anyone; Select applies it (not all of them fit the character you play)",
               outfitNames[2]),
        // Wardrobe
        choice("Wardrobe", "Clothes type", "Which kind of piece Pieces lists, from the game's own clothing catalog", wardrobeKinds,
               true),
        choice("Wardrobe", "Pieces",
               "Every piece of that type that fits your character, by its name in the game; Select puts one on",
               {"Select to list them"}),
        choice("Wardrobe", "Wearing now", "The catalog pieces you have on; Select takes one off", {"Select to read them"}),
        // Player
        toggle("Player", "Bulletproof", "Bullets don't hurt you"),
        toggle("Player", "Fireproof", "Fire doesn't hurt you"),
        toggle("Player", "Explosion-proof", "Explosions don't hurt you"),
        toggle("Player", "No fall or crash damage", "Falls and crashes don't hurt you"),
        toggle("Player", "Melee-proof", "Punches and melee weapons don't hurt you"),
        toggle("Player", "Fast health regeneration", "Your health refills by itself a moment after you're hurt"),
        choice("Player", "Max health", "The most health you can have, and you healed to it; Select applies it",
               {"200 (the game's own)", "500", "1,000", "2,500", "5,000"}),
        action("Player", "Restore all vitals", "Every vital the game keeps (health, armour and the rest) back to full"),
        toggle("Player", "Keep vitals full", "Your vitals are topped up twice a second"),
        toggle("Player", "Unlimited special ability", "Your special ability stays charged"),
        action("Player", "Use special ability", "Starts your special ability now"),
        action("Player", "Refill focus", "Fills the Focus meter (slow motion while you aim) now"),
        choice("Player", "Jump height", "How high Super jump throws you",
               {"11 m", "5 m", "20 m", "35 m", "50 m"}, true),
        toggle("Player", "Jump forward", "Super jump throws you as far ahead as up, the way you face"),
        action("Player", "Set cash", "Type an amount: your cash in hand goes up to it (the game holds $20,000 at most)"),
        toggle("Player", "Lock bank money", "Your bank balance is held: what's spent is paid back in as a deposit"),
        action("Player", "Set bank money", "Type an amount: your bank account goes up to it, paid in as a deposit"),
        toggle("Player", "Explosive landing", "A super jump's landing sets off a blast at your feet, bigger the higher the jump"),
        toggle("Player", "Lock cash", "The cash in your wallet stays as it is now: what you spend comes back"),
        toggle("Player", "Freeze yourself", "You can't move from where you stand"),
        toggle("Player", "No gravity", "You don't fall"),
        toggle("Player", "No collision", "You pass through walls, vehicles and the ground: use it with Fly mode"),
        toggle("Player", "Air jump", "Press jump again in the air to jump higher"),
        choice("Player", "Size", "How big you are, from tiny to giant", {"Normal", "Tiny", "Small", "Big", "Giant"}, true),
        choice("Player", "Stance", "How you stand; Select takes it",
               {"Stand up", "Crouch", "Low crouch", "Prone", "Cower"}),
        choice("Player", "Run speed", "How fast you move on foot", {"Normal", "Quick", "Fast", "Very fast"}, true),
        choice("Player", "Opacity", "How see-through you are", {"Normal", "75%", "50%", "25%"}, true),
        action("Player", "Launch into the air", "Throws you high up and forward"),
        // Vehicles
        action("Vehicles", "Make it mine",
               "The vehicle you're in becomes your car, kept in the save; your current car goes to a free garage "
               "spot, so it needs one (back up your save first)"),
        action("Vehicles", "Remove tracker",
               "Takes the advanced trackers off the vehicle you're in (the first time takes a few seconds)"),
        choice("Vehicles", "Doors of your last vehicle",
               "Locks or unlocks your vehicle from wherever you are; Select applies it", {"Unlock", "Lock"}),
        action("Vehicles", "Bring last vehicle", "Your last vehicle, in front of you"),
        action("Vehicles", "Refuel", "Fills every fuel tank of the vehicle you're in"),
        action("Vehicles", "No key needed",
               "Unlocks the vehicle you're in and turns off its immobilizer, so it starts without cloning its key"),
        toggle("Vehicles", "Unlimited nitrous", "The vehicle you're in keeps its nitrous full (cars fitted with nitrous)"),
        action("Vehicles", "Refill nitrous", "Fills the nitrous of the vehicle you're in (cars fitted with nitrous)"),
        choice("Vehicles", "Engine power", "How much stronger the engine of every vehicle you drive is",
               {"Normal", "2x", "3x", "5x", "10x"}, true),
        choice("Vehicles", "Top speed boost", "How much faster every vehicle you drive can go",
               {"Normal", "+20%", "+40%", "+60%", "+100%"}, true),
        choice("Vehicles", "Grip", "Presses the vehicle you drive onto the road, more as it goes faster (not boats or aircraft)",
               {"Normal", "2x", "3x", "4x", "5x"}, true),
        choice("Vehicles", "Police siren", "A police siren, lights and sound, on the vehicle you're in: the horn runs it",
               {"Fit", "Take off"}, false),
        action("Vehicles", "Fix tires", "Repairs every tire of the vehicle you're in"),
        action("Vehicles", "Delete last spawned", "Removes the last vehicle you spawned, wherever it is"),
        toggle("Vehicles", "Infinite fuel", "The vehicle you're in never runs out of fuel"),
        toggle("Vehicles", "Always clean", "The vehicle you're in stays clean"),
        action("Vehicles", "Make it filthy", "Covers the vehicle you're in with dirt"),
        action("Vehicles", "Autopilot to waypoint", "The vehicle you're in drives itself to the map's waypoint"),
        action("Vehicles", "Stop autopilot", "You take the wheel again"),
        action("Vehicles", "Cruise around", "The vehicle you're in drives itself around the city, with no end; Stop autopilot ends it"),
        choice("Vehicles", "Autopilot speed", "How fast Autopilot and Cruise around drive",
               {"100 km/h", "50 km/h", "70 km/h", "130 km/h", "180 km/h"}, true),
        choice("Vehicles", "Driving style", "How Autopilot and Cruise around drive",
               {"Calm", "Fast", "Aggressive", "Off-road"}, true),
        action("Vehicles", "Explode last vehicle", "Blows up your last vehicle (with you in it, if you are)"),
        choice("Vehicles", "Engine", "Starts or stops the engine; Select applies it", {"On", "Off"}),
        action("Vehicles", "Stop dead", "Your vehicle stops at once"),
        choice("Vehicles", "Vehicle jump", "The vehicle you drive hops this high, keeping its speed; Select jumps",
               {"2 m", "3 m", "5 m", "8 m"}),
        toggle("Vehicles", "No vehicle damage",
               "Your vehicle doesn't dent, its lights don't break and it doesn't catch fire"),
        toggle("Vehicles", "Auto repair", "Your vehicle's engine, body and fuel tank are kept whole"),
        choice("Vehicles", "Lights", "Your vehicle's lights; Select applies it", {"Normal", "Off", "On", "Full beam"}),
        choice("Vehicles", "Doors", "Opens or closes your vehicle's doors; Select applies it",
               {"Open all", "Close all", "Driver's", "Front passenger's", "Hood", "Trunk"}),
        choice("Vehicles", "Indicators", "Your vehicle's turn signals; Select applies it",
               {"Off", "Left", "Right", "Hazards"}),
        toggle("Vehicles", "Keep engine running", "Your vehicle's engine keeps running when you get out"),
        toggle("Vehicles", "No vehicle gravity", "Your vehicle doesn't fall"),
        choice("Vehicles", "Livery", "The paint design of the vehicle you're in, when it has some; Select applies it",
               liveries),
        choice("Vehicles", "Extras",
               "The extras of the vehicle you're in (roof, bars, spoiler...); Select switches one, or all of them",
               extras),
        // Spawner
        // Weapons
        action("Weapons", "Full ammo", "As much ammunition of every type as you can carry"),
        action("Weapons", "Refill current weapon", "Fills the weapon in your hands"),
        toggle("Weapons", "No spread", "Your weapon's bullets go where you aim, and the circle doesn't grow while firing"),
        toggle("Weapons", "No recoil", "Your weapon doesn't climb while firing"),
        action("Weapons", "Remove all ammo", "Every weapon you carry: an empty magazine and no rounds (Refill gives them back)"),
        action("Weapons", "Drop current weapon", "Drops the weapon in your hands"),
        toggle("Weapons", "No reload", "Your clip never runs out, so you never reload"),
        choice("Weapons", "Damage multiplier", "How much more damage you do (One-hit kill goes past it)",
               {"Game's own", "x2", "x5", "x10", "x25"}, true),
        choice("Weapons", "Explosive ammo type", "The explosion Explosive ammo makes", ExplosionLabels(kExplosiveShots),
               true),
        choice("Weapons", "Fire ammo type", "The fire Fire ammo starts", ExplosionLabels(kFireShots), true),
        // World
        choice("World", "Time of day", "Sets the clock; Select applies it",
               {"Dawn (6:00)", "Morning (9:00)", "Noon (12:00)", "Afternoon (16:00)", "Dusk (19:30)", "Midnight (0:00)"}),
        choice("World", "Clock speed", "How fast the game's clock runs",
               {"Normal", "Half speed", "Quarter speed", "Double speed", "Four times"}, true),
        choice("World", "Rain", "How hard it rains; Select applies it", {"Weather's own", "None", "Light", "Heavy"}),
        choice("World", "Snow", "White flakes (the game's hail) on a rainy sky, and the snow level for the ground; Off gives the weather back. Select applies it",
               {"Off", "Flurries", "Light", "Medium", "Heavy", "Blizzard"}),
        choice("World", "Wind", "How hard the wind blows; Select applies it",
               {"Weather's own", "Calm", "Breezy", "Storm"}),
        action("World", "Lightning", "A bolt of lightning, now"),
        choice("World", "Waves", "How rough the sea is; Select applies it",
               {"Weather's own", "Flat calm", "Choppy", "Rough", "Hurricane swell"}),
        choice("World", "Traffic density", "How many cars drive around", {"Game's own", "None", "Low", "Half"}, true),
        choice("World", "Pedestrian density", "How many people walk around", {"Game's own", "None", "Low", "Half"},
               true),
        toggle("World", "Ghost town", "No traffic and no people, and the area around you cleared every few seconds"),
        toggle("World", "Keep area clear", "People and cars around you cleared every few seconds (not you and yours)"),
        toggle("World", "No trains", "No trains run"),
        toggle("World", "No boats", "No boats sail"),
        action("World", "Put out fires", "Every fire within 150 m goes out"),
        choice("World", "Sea level", "Floods the city or drains the sea; Select applies it",
               {"Normal", "Ankle deep (+3 m)", "Street flood (+8 m)", "Rooftops (+25 m)", "Atlantis (+60 m)",
                "Drained (-50 m)"}),
        // Missions (the pause menu's own events)
        action("Missions", "Skip stage", "Skips the stage of the mission you're on, as the game's own skip does"),
        action("Missions", "Skip mission",
               "Skips every stage left, one every few seconds, until the mission is over"),
        action("Missions", "Restart stage", "Starts the stage you're on again from its checkpoint"),
        action("Missions", "Restart mission", "Starts the mission you're on again"),
        action("Missions", "Quit mission", "Leaves the mission you're on"),
        action("Missions", "Fail mission", "Fails the mission you're on the game's way: you're wasted. Press twice"),
        // Teleport
        action("Teleport", "To coordinates", "Type x y z (as Coordinates shows them) and go there"),
        action("Teleport", "To the other character", "Takes you to the story's other character"),
        action("Teleport", "Undo last teleport", "Back to where you were before your last teleport"),
        action("Teleport", "Into the nearest vehicle", "Puts you in the driver's seat of the nearest vehicle"),
        // Partner
        action("Partner", "Bring the other character", "The story's other character, next to you"),
        toggle("Partner", "Other character invincible", "The story's other character can't be hurt"),
        choice("Partner", "Relationship", "Jason and Lucia's relationship; Select sets it (back up your save first)",
               {"Inseparable", "Close", "Steady", "Strained", "Broken off"}),
        toggle("Partner", "Keep relationship", "The relationship stays at the level picked above, whatever the story does"),
        // NPCs
        toggle("NPCs", "Everyone ignores you", "Nobody reacts to you: police, gangs or people in the street"),
        toggle("NPCs", "Everyone flees", "People in the street run from you"),
        choice("NPCs", "Bodyguard",
               "An armed bodyguard in front of you: they can't be hurt, follow you and fight for you; Select calls one "
               "(up to six)",
               guards),
        choice("NPCs", "Bodyguard weapon", "What the next bodyguards carry", guardWeapons, true),
        action("NPCs", "Dismiss bodyguards", "Your bodyguards go away"),
        action("NPCs", "Bring bodyguards", "Your bodyguards, beside you now"),
        action("NPCs", "Bodyguard squad", "Three more bodyguards at once, of the kind and weapon picked (six at most)"),
        action("NPCs", "Recruit aimed person", "The person you aim at becomes one of your bodyguards"),
        action("NPCs", "Bodyguards attack aimed", "Your bodyguards fight the person you aim at, until they're down"),
        toggle("ESP", "Only hostile", "People: only those fighting you"),
        toggle("ESP", "Hide the dead", "No box around the dead"),
        choice("ESP", "Most shown", "How many the ESP draws at most, nearest first (fewer costs less)",
               {"All", "10", "25", "50"}, true),
        toggle("NPCs", "Bodyguards hold position", "Your bodyguards stay where they are and only fight; off: they follow you again"),
        toggle("Display", "Waypoint marker", "The map's waypoint on the screen, with how far it is"),
        action("Spawner", "Delete all spawned", "Every vehicle ViceX spawned this session goes (not the one you're in)"),
        toggle("Spawner", "Despawn previous", "A new spawn takes the one spawned before it away (unless you're in it)"),
        action("Spawner", "Spawn by name", "Type a vehicle's model name (as vehicles.txt lists them), or its key as 0x..., to spawn it"),
        choice("NPCs", "Spawn person",
               "Someone in front of you, like you or like the nearest person; Select makes them",
               {"Like you", "Like the nearest person"}),
        choice("NPCs", "Nearby range", "How far the options below reach", {"25 m", "50 m", "100 m"}, true),
        toggle("NPCs", "Freeze people nearby", "People around you can't move"),
        toggle("NPCs", "People nearby invincible", "People around you can't be hurt"),
        toggle("NPCs", "People nearby can't aim", "People around you miss every shot"),
        action("NPCs", "Kill people nearby", "Everyone around you dies (not the other character; a mission may fail)"),
        action("NPCs", "Launch people nearby", "Throws everyone around you into the air"),
        action("NPCs", "Disarm people nearby", "Empties the weapons of everyone around you"),
        toggle("NPCs", "Freeze vehicles nearby", "Vehicles around you stop where they are"),
        action("NPCs", "Explode vehicles nearby", "Blows up every vehicle around you, except yours"),
        action("NPCs", "Launch vehicles nearby", "Throws every vehicle around you into the air"),
        choice("NPCs", "Doors of vehicles nearby", "Locks or unlocks every vehicle around you; Select applies it",
               {"Unlock", "Lock"}),
        toggle("NPCs", "Forcefield", "Pushes people and vehicles away from you"),
        choice("NPCs", "Forcefield strength", "How hard the forcefield pushes", {"Gentle", "Strong", "Extreme"}, true),
        choice("NPCs", "Forcefield radius", "How far the forcefield reaches", {"5 m", "10 m", "20 m"}, true),
        choice("NPCs", "Attitude of everyone",
               "How every group feels about you; Select applies it (Neutral is the closest to the game's own)",
               attitudes),
        // Police
        toggle("Police", "Police ignore you", "The police don't react to what you do"),
        choice("Police", "Max wanted level", "The most stars the police can give you; Select applies it",
               {"5 stars (normal)", "4 stars", "3 stars", "2 stars", "1 star", "No stars"}),
        toggle("Police", "Freeze wanted level", "Your stars stay as they are now"),
        action("Police", "Clear wanted level", "Your stars go, once"),
        action("Police", "Clear heat", "The red stars the police keep after the wanted ones: \"Heat cleared\" at once"),
        action("Police", "Clear identification", "The icons under the heat: what the police saw you wear and drive is forgotten"),
        action("Police", "Clear bounty and heat", "Your stars, your bounty and the police's interest in you go"),
        action("Police", "Six-star wanted level", "Six stars, past the game's usual five"),
        toggle("Police", "No witnesses", "People around you don't report your crimes"),
        toggle("Police", "Never busted", "An arrest is undone as it starts"),
        toggle("Police", "No random police", "No police patrols appear around you"),
        toggle("Police", "No police dispatched", "No police are sent after you when you're wanted"),
        choice("Police", "Police attitude", "How the police feel about you; Select applies it", attitudes),
        choice("Police", "Gang attitude", "How criminals feel about you; Select applies it", attitudes),
        choice("Police", "Military attitude", "How the military feels about you; Select applies it", attitudes),
        choice("Police", "Wanted difficulty", "How hard the police hunt you; Select applies it",
               {"Game's own", "Easy", "Hard"}),
        // Criminal profile (the game's stats about crime)
        choice("Criminal profile", "Level",
               "Your character's level, as the game's profile shows it; Select sets it (back up your save first)",
               {"Professional", "Hardened", "Violent", "Psychopath", "Irredeemable"}),
        toggle("Criminal profile", "Keep level", "Your level stays as it is, or as you pick it, whatever you do"),
        toggle("Criminal profile", "Show profile", "Your level and crime stats on screen, read from the game"),
        action("Criminal profile", "Clear criminal record", "Every crime stat back to 0 (back up your save first)"),
        toggle("Criminal profile", "Freeze criminal record", "Your crime stats stay as they are now, whatever you do"),
        action("Criminal profile", "Undo changes",
               "Your level and every crime stat back to what ViceX first read, and none frozen"),
        // ESP
        toggle("ESP", "People",
               "A box around each person near you: white, blue for police, red when fighting you, green for the other "
               "character"),
        toggle("ESP", "Vehicles", "A yellow box around each vehicle near you"),
        toggle("ESP", "Health bars", "Each one's health beside its box"),
        toggle("ESP", "Names and distance", "What each one is and how far"),
        toggle("ESP", "Lines", "A line from the bottom of the screen to each one"),
        choice("ESP", "Range", "How far the ESP looks", {"50 m", "100 m", "200 m", "400 m"}, true),
        choice("ESP", "Box style", "How the boxes look", {"Corners", "Full box", "No box"}, true),
        // Camera and HUD
        choice("Camera and HUD", "Crosshair", "A crosshair of ViceX's in the middle of the screen",
               {"Off", "Dot", "Cross", "Circle", "Cross and dot"}, true),
        choice("Camera and HUD", "Crosshair color", "The crosshair's color",
               {"White", "Red", "Green", "Cyan", "Yellow", "Pink"}, true),
        choice("Camera and HUD", "Crosshair size", "The crosshair's size", {"Small", "Medium", "Large"}, true),
        toggle("Camera and HUD", "First person", "The game's own first-person view, on foot"),
        toggle("Camera and HUD", "First person in vehicles", "With First person on: in vehicles too"),
        toggle("Camera and HUD", "Cinematic bars", "Black bars at the top and bottom of the screen"),
        toggle("Camera and HUD", "No camera shake", "The camera doesn't shake"),
        toggle("Camera and HUD", "Drunk effect", "You walk and see as if drunk"),
        toggle("Camera and HUD", "Night vision", "The game's night vision"),
        toggle("Camera and HUD", "Thermal vision", "The game's thermal vision"),
        choice("Camera and HUD", "Screen filter strength", "How strong the game's screen filters are",
               {"Game's own", "None", "Half", "Double"}, true),
        action("Camera and HUD", "Clear screen effects", "Ends the screen effects showing now"),
        toggle("Camera and HUD", "Reveal the map", "Clears the fog from the map and minimap while on; what you discovered stays as it was"),
        choice("Camera and HUD", "Minimap zoom", "How much of the city the minimap shows",
               {"Game's own", "Near", "Far", "Very far"}, true),
        // Radio
        action("Radio", "Next song", "Skips to the next song on the radio you're listening to"),
        action("Radio", "Turn the radio off", "Turns your radio off"),
        action("Radio", "Turn the radio on", "Turns your radio back on"),
        toggle("Camera and HUD", "Player monitor", "Your health, vitals, stars, position and speed on screen"),
        toggle("Camera and HUD", "Performance monitor", "Frames per second and the game's memory on screen"),
        // Tools
        action("Tools", "Game info", "ViceX's version and what it found in the game"),
        action("Tools", "Export settings", "Copies your settings to vicex\\settings-export.ini"),
        action("Tools", "Log your state", "Writes your character's and vehicles' references to vicex.log"),
        action("Tools", "Save the game's stats", "Writes every stat the game keeps to a file in the vicex folder"),
        action("Tools", "Command console", "Runs one command of actions.txt's; results go to vicex.log"),
    };
    AddExtraOptions(options);
    AddTrustOptions(options);
    AddKitOptions(options);
    return options;
}

float Gta6Game::AutopilotSpeed() const {
    static constexpr float kSpeeds[] = {28.0f, 14.0f, 19.5f, 36.0f, 50.0f};  // m/s
    return kSpeeds[std::clamp(Pick("Vehicles/Autopilot speed"), 0, 4)];
}

// GTA V's driving-style flags, as Kerosene's Auto Drive uses them (unverified in GTA VI).
std::uint64_t Gta6Game::DrivingStyle() const {
    static constexpr std::uint64_t kStyles[] = {786603, 786468, 1074528293u | 256 | 512 | 2097152,
                                                786468 | 256 | 512 | 2097152 | 4194304};
    return kStyles[std::clamp(Pick("Vehicles/Driving style"), 0, 3)];
}

float Gta6Game::JumpMetres() const {
    static constexpr float kMetres[] = {11.5f, 5.0f, 20.0f, 35.0f, 50.0f};
    return kMetres[std::clamp(Pick("Player/Jump height"), 0, 4)];
}

// Kerosene's methods (its vehicles.cpp, MIT): the power multiplier every frame,
// as the game drops it; the top speed's percent kept, for each vehicle you get
// into; Grip a push on the game's thread (GameActions::StepGrip).
void Gta6Game::KeepTuning() {
    static constexpr float kPowers[] = {1.0f, 2.0f, 3.0f, 5.0f, 10.0f};
    static constexpr float kPercents[] = {0.0f, 20.0f, 40.0f, 60.0f, 100.0f};
    static constexpr float kGrips[] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
    const int power = std::clamp(Pick("Vehicles/Engine power"), 0, 4);
    if (power == 0) {
        Release(kHeldEnginePower);
    } else {
        Hold(kHeldEnginePower, nat::kSetVehicleCheatPowerIncrease, {A::Car(), A::Float(kPowers[power])}, 1,
             nat::kSetVehicleCheatPowerIncrease, {A::Car(), A::Float(1.0f)});
    }
    const int top = std::clamp(Pick("Vehicles/Top speed boost"), 0, 4);
    if (top == 0) {
        Release(kHeldTopSpeed);
    } else {
        Hold(kHeldTopSpeed, nat::kModifyVehicleTopSpeed, {A::Car(), A::Float(kPercents[top])}, 30,
             nat::kModifyVehicleTopSpeed, {A::Car(), A::Float(0.0f)});
    }
    actions_.SetGrip(kGrips[std::clamp(Pick("Vehicles/Grip"), 0, 4)]);
    actions_.SetGunplay(Asked("Weapons/No spread"), Asked("Weapons/No recoil"));
    actions_.SetFirstPerson(Asked("Camera and HUD/First person"), Asked("Camera and HUD/First person in vehicles"));
    actions_.SetJump(JumpMetres(), Asked("Player/Jump forward"));
    KeepMore();
}

// The brake, held: S, or a pad's left trigger. Asked only while Brake power is on.
bool Gta6Game::BrakeHeld() {
    if (!GameInFront()) return false;
    if ((GetAsyncKeyState('S') & 0x8000) != 0) return true;
    XINPUT_GAMEPAD pad{};
    return ReadPad(pad) && pad.bLeftTrigger > 64;
}

void Gta6Game::PedalsHeld(bool& gas, bool& brake) {
    gas = brake = false;
    if (!GameInFront()) return;
    const auto down = [](int key) { return (GetAsyncKeyState(key) & 0x8000) != 0; };
    gas = down('W');
    brake = down('S') || down(VK_SPACE);
    XINPUT_GAMEPAD pad{};
    if (!ReadPad(pad)) return;
    gas = gas || pad.bRightTrigger > 40;
    brake = brake || pad.bLeftTrigger > 40;
}

bool Gta6Game::Asked(const std::string& key) const {
    const auto it = askedAt_.find(key);
    return it != askedAt_.end() && it->second != 0 && GetTickCount64() - it->second < 750;
}

int Gta6Game::Pick(const std::string& key) const {
    const auto it = picks_.find(key);
    return it == picks_.end() ? 0 : it->second;
}

float Gta6Game::NearbyRange() const {
    static constexpr float kRanges[] = {25.0f, 50.0f, 100.0f};
    return kRanges[std::clamp(Pick("NPCs/Nearby range"), 0, 2)];
}

void Gta6Game::SetAttitude(std::initializer_list<std::uint32_t> groups, int relation) {
    const auto rel = static_cast<std::uint32_t>(relation);
    for (std::uint32_t group : groups) {
        relations_.push_back({rel, group, kPlayerGroup});
        relations_.push_back({rel, kPlayerGroup, group});
    }
}

void Gta6Game::SetGameOption(const std::string& key, bool on) {
    askedAt_[key] = on ? GetTickCount64() : 0;
    if (SetExtra(key, on)) return;
    if (key == "Criminal profile/Freeze criminal record") return FreezeRecord(on);
    for (std::size_t i = 0; i < std::size(kProofs); ++i) {
        if (key == kProofs[i].first) {
            proofAskedAt_[i] = on ? GetTickCount64() : 0;
            return KeepProofs();
        }
    }
    if (key == "Police/Police ignore you") {
        // A PLAYER native: GTA V's takes the player's index, the NativeDB lists a
        // ped. Both are sent; the wrong one names nobody and does nothing (Kerosene
        // 0.12.1, its issue #207: people still spotted you).
        if (!on) {
            Release(kHeldPoliceIgnoreIndex);
            return Release(kHeldPoliceIgnore);
        }
        Hold(kHeldPoliceIgnore, nat::kSetPoliceIgnorePlayer, {A::Me(), A::Num(1)}, 60, nat::kSetPoliceIgnorePlayer,
             {A::Me(), A::Num(0)});
        Hold(kHeldPoliceIgnoreIndex, nat::kSetPoliceIgnorePlayer, {A::MyIndex(), A::Num(1)}, 60, nat::kSetPoliceIgnorePlayer,
             {A::MyIndex(), A::Num(0)});
    } else if (key == "NPCs/Everyone ignores you") {
        if (!on) {
            Release(kHeldEveryoneIgnoresIndex);
            return Release(kHeldEveryoneIgnores);
        }
        Hold(kHeldEveryoneIgnores, nat::kSetEveryoneIgnorePlayer, {A::Me(), A::Num(1)}, 60,
             nat::kSetEveryoneIgnorePlayer, {A::Me(), A::Num(0)});
        Hold(kHeldEveryoneIgnoresIndex, nat::kSetEveryoneIgnorePlayer, {A::MyIndex(), A::Num(1)}, 60,
             nat::kSetEveryoneIgnorePlayer, {A::MyIndex(), A::Num(0)});
    } else if (key == "Player/Fast health regeneration") {
        actions_.SetRegeneration(on);
    } else if (key == "Police/No random police") {
        if (!on) return Release(kHeldNoCops);
        Hold(kHeldNoCops, nat::kSetCreateRandomCops, {A::Num(0)}, 60, nat::kSetCreateRandomCops, {A::Num(1)});
    } else if (key == "Police/No police dispatched") {
        if (!on) return Release(kHeldNoDispatch);
        Hold(kHeldNoDispatch, nat::kSetDispatchCopsForPlayer, {A::MyIndex(), A::Num(0)}, 60,
             nat::kSetDispatchCopsForPlayer, {A::MyIndex(), A::Num(1)});
    } else if (key == "Camera and HUD/Drunk effect") {
        if (!on) return Release(kHeldDrunk);
        Hold(kHeldDrunk, nat::kSetPedIsDrunk, {A::Me(), A::Num(1)}, 60, nat::kSetPedIsDrunk, {A::Me(), A::Num(0)});
    } else if (key == "Player/Keep vitals full") {
        if (on) actions_.KeepVitals();
    } else if (key == "Player/Unlimited special ability") {
        if (!on) {
            Release(kHeldSpecial0);
            return Release(kHeldSpecial1);
        }
        // Focus is slot 0. Kerosene's way (0.10.1, checked in game on 1.0.2.1: full
        // through 45 s of Focus): a charge of 100, which the game caps, four
        // times a second; a charge of 1 every half second fell behind.
        Hold(kHeldSpecial0, nat::kChargeSpecialAbility, {A::Me(), A::Num(0), A::Float(100.0f), A::Num(1), A::Num(0)}, 15);
        Hold(kHeldSpecial1, nat::kChargeSpecialAbility, {A::Me(), A::Num(1), A::Float(1.0f), A::Num(0), A::Num(0)}, 30);
    } else if (key == "Player/Freeze yourself") {
        if (!on) return Release(kHeldFreeze);
        Hold(kHeldFreeze, native::kFreezeEntityPosition, {A::Me(), A::Num(1)}, 30, native::kFreezeEntityPosition,
             {A::Me(), A::Num(0)});
    } else if (key == "Player/No gravity") {
        if (!on) return Release(kHeldNoGravity);
        Hold(kHeldNoGravity, nat::kSetPedGravity, {A::Me(), A::Num(0)}, 30, nat::kSetPedGravity, {A::Me(), A::Num(1)});
    } else if (key == "Player/No collision") {
        if (!on) return Release(kHeldNoCollision);
        Hold(kHeldNoCollision, nat::kSetEntityCollision, {A::Me(), A::Num(0), A::Num(0), A::Num(0)}, 30,
             nat::kSetEntityCollision, {A::Me(), A::Num(1), A::Num(0), A::Num(0)});
    } else if (key == "Player/Air jump") {
        if (on) actions_.AirJump();
    } else if (key == "Vehicles/No vehicle damage") {
        if (!on) {
            for (int id : {kHeldCarStrong, kHeldCarVisible, kHeldCarLights, kHeldCarEngineFire, kHeldCarTankFire}) {
                Release(id);
            }
            return;
        }
        Hold(kHeldCarStrong, nat::kSetVehicleStrong, {A::Car(), A::Num(1)}, 30, nat::kSetVehicleStrong,
             {A::LastCar(), A::Num(0)});
        Hold(kHeldCarVisible, nat::kSetVehicleCanBeVisiblyDamaged, {A::Car(), A::Num(0)}, 30,
             nat::kSetVehicleCanBeVisiblyDamaged, {A::LastCar(), A::Num(1)});
        Hold(kHeldCarLights, nat::kSetVehicleHasUnbreakableLights, {A::Car(), A::Num(1)}, 30,
             nat::kSetVehicleHasUnbreakableLights, {A::LastCar(), A::Num(0)});
        Hold(kHeldCarEngineFire, nat::kSetDisableVehicleEngineFires, {A::Car(), A::Num(1)}, 30,
             nat::kSetDisableVehicleEngineFires, {A::LastCar(), A::Num(0)});
        Hold(kHeldCarTankFire, nat::kSetDisableVehiclePetrolTankFires, {A::Car(), A::Num(1)}, 30,
             nat::kSetDisableVehiclePetrolTankFires, {A::LastCar(), A::Num(0)});
    } else if (key == "Vehicles/Auto repair") {
        if (!on) {
            for (int id : {kHeldRepairEngine, kHeldRepairBody, kHeldRepairTank}) Release(id);
            return;
        }
        // Vehicle healths run to 1,000, as in GTA V: Kerosene's players read 975
        // on a car scraping a kerb (its issue #186) and its repair sets 1,000.
        // ViceX set 1.0 before, which left the engine all but dead.
        Hold(kHeldRepairEngine, nat::kSetVehicleEngineHealth, {A::Car(), A::Float(1000.0f)}, 30);
        Hold(kHeldRepairBody, nat::kSetVehicleBodyHealth, {A::Car(), A::Float(1000.0f)}, 30);
        Hold(kHeldRepairTank, nat::kSetVehiclePetrolTankHealth, {A::Car(), A::Float(1000.0f)}, 30);
    } else if (key == "Vehicles/Keep engine running") {
        if (!on) return Release(kHeldKeepEngine);
        Hold(kHeldKeepEngine, nat::kSetVehicleKeepEngineOn, {A::LastCar(), A::Num(1)}, 60, nat::kSetVehicleKeepEngineOn,
             {A::LastCar(), A::Num(0)});
    } else if (key == "Vehicles/No vehicle gravity") {
        if (!on) return Release(kHeldCarGravity);
        Hold(kHeldCarGravity, nat::kSetVehicleGravity, {A::LastCar(), A::Num(0)}, 30, nat::kSetVehicleGravity,
             {A::LastCar(), A::Num(1)});
    } else if (key == "World/Ghost town") {
        if (!on) return;
        TrafficOffThisFrame();
        PedestriansOffThisFrame();
        const unsigned long long now = GetTickCount64();
        if (now - ghostClearedAt_ > 5000) {
            ghostClearedAt_ = now;
            ClearArea();
        }
    } else if (key == "World/Keep area clear") {
        if (!on) return;
        const unsigned long long now = GetTickCount64();
        if (now - ghostClearedAt_ > 5000) {
            ghostClearedAt_ = now;
            ClearArea();
        }
    } else if (key == "NPCs/Bodyguards hold position") {
        actions_.HoldGuards(on);
    } else if (key == "Display/Waypoint marker") {
        if (on) actions_.WatchWaypoint();
    } else if (key == "Player/Explosive landing") {
        actions_.SetExplosiveLanding(on);
    } else if (key == "Player/Lock bank money") {
        actions_.SetBankLock(on);
    } else if (key == "Spawner/Despawn previous") {
        actions_.SetDespawnPrevious(on);
    } else if (key == "Player/Lock cash") {
        actions_.SetCashLock(on);
    } else if (key == "Player/Jump forward") {
        actions_.SetJump(JumpMetres(), on);
    } else if (key == "World/No trains") {
        if (!on) return Release(kHeldNoTrains);
        Hold(kHeldNoTrains, nat::kSetRandomTrains, {A::Num(0)}, 60, nat::kSetRandomTrains, {A::Num(1)});
    } else if (key == "World/No boats") {
        if (!on) return Release(kHeldNoBoats);
        Hold(kHeldNoBoats, nat::kSetRandomBoats, {A::Num(0)}, 60, nat::kSetRandomBoats, {A::Num(1)});
    } else if (key == "Partner/Other character invincible") {
        if (!on) return Release(kHeldPartnerGod);
        Hold(kHeldPartnerGod, native::kSetEntityInvincible, {A::Other(), A::Num(1)}, 60, native::kSetEntityInvincible,
             {A::Other(), A::Num(0)});
    } else if (key == "NPCs/Everyone flees") {
        if (!on) return Release(kHeldFlee);
        Hold(kHeldFlee, nat::kSetAllRandomPedsFlee, {A::Me()}, 1);
    } else if (key == "NPCs/Forcefield") {
        if (!on) return;
        static constexpr float kStrengths[] = {8.0f, 18.0f, 40.0f};
        static constexpr float kRadii[] = {5.0f, 10.0f, 20.0f};
        actions_.Forcefield(kRadii[std::clamp(Pick("NPCs/Forcefield radius"), 0, 2)],
                            kStrengths[std::clamp(Pick("NPCs/Forcefield strength"), 0, 2)]);
    } else if (key == "Police/Freeze wanted level") {
        if (!on) {
            if (frozenWanted_ >= 0) actions_.KeepWantedAt(-1);
            frozenWanted_ = -1;
            return;
        }
        if (frozenWanted_ < 0) {
            frozenWanted_ = actions_.WantedLevel();  // -1 until it's been read: tried again next frame
            if (frozenWanted_ >= 0) actions_.KeepWantedAt(frozenWanted_);
        }
    } else if (key == "Police/Never busted") {
        if (on) actions_.NeverBusted();
    } else if (key == "Weapons/No reload") {
        if (on) actions_.KeepDirect(A::kHoldNoReload);
    } else if (key == "Vehicles/Infinite fuel") {
        if (on) actions_.KeepDirect(A::kHoldInfiniteFuel);
    } else if (key == "Partner/Keep relationship") {
        if (on) {
            const int level = relationLevel_ >= 0 ? relationLevel_ : static_cast<int>(relation::kInseparable) - Pick("Partner/Relationship");
            actions_.KeepDirect(A::kHoldRelationship, static_cast<float>(level));
        }
    } else if (key == "Vehicles/Always clean") {
        if (on) actions_.KeepDirect(A::kHoldClean);
    } else if (key == "Vehicles/Unlimited nitrous") {
        if (!on) return Release(kHeldNitrous);
        Hold(kHeldNitrous, nat::kSetNitrousLevel, {A::Car(), A::Float(1.0f)}, 10);
    } else if (key == "Police/No witnesses") {
        if (on) actions_.KeepDirect(A::kHoldNoWitnesses);
    } else if (key == "Camera and HUD/Night vision") {
        if (on) actions_.KeepDirect(A::kHoldNightVision);
    } else if (key == "Camera and HUD/Thermal vision") {
        if (on) actions_.KeepDirect(A::kHoldThermal);
    } else if (key == "Camera and HUD/No camera shake") {
        if (!on) return Release(kHeldNoShake);
        Hold(kHeldNoShake, nat::kStopGameplayCamShaking, {A::Num(1)}, 1);
    } else if (key == "Camera and HUD/Reveal the map") {
        // Hides the fog while on, without touching what the save has discovered.
        if (!on) return Release(kHeldRevealMap);
        Hold(kHeldRevealMap, nat::kSetMinimapHideFow, {A::Num(1)}, 30, nat::kSetMinimapHideFow, {A::Num(0)});
    }
}

std::string Gta6Game::UseGameOption(const std::string& key, int value) {
    picks_[key] = value;
    if (std::string notice; UseTrust(key, value, notice)) return notice;
    if (std::string notice; UseKits(key, value, notice)) return notice;
    if (std::string notice; UseExtra(key, value, notice)) return notice;
    if (key == "Police/Max wanted level") {
        const int stars = 5 - std::clamp(value, 0, 5);
        actions_.Call(nat::kSetMaxWantedLevel, {A::Num(static_cast<std::uint64_t>(stars))});
        return stars == 0 ? "The police won't give you stars" : "Wanted level capped at " + std::to_string(stars);
    }
    if (key == "Vehicles/Make it mine") {
        if (!InVehicle()) return "Get in a vehicle first";
        // worldsmith's way: your character's active
        // car in the save (the old one to a garage). Otherwise only marked yours.
        if (actions_.CanOwn()) {
            actions_.Own();
            return "Making it your active car: the result is in the log";
        }
        actions_.Call(native::kSetVehicleIsStolen, {A::Car(), A::Num(0)});
        actions_.Call(native::kSetVehicleHasBeenOwnedByPlayer, {A::Car(), A::Num(1)});
        actions_.Call(native::kSetVehicleInfluencesWantedLevel, {A::Car(), A::Num(0)});
        actions_.Call(native::kCancelAllPoliceReports, std::vector<GameActions::Arg>{}, false);
        return "This vehicle is yours now";
    }
    if (key == "NPCs/Spawn person") {
        actions_.SpawnPerson(value == 1);
        return value == 1 ? "Making someone like the nearest person: the result is in the log"
                          : "Making someone like you: the result is in the log";
    }
    if (key == "Vehicles/Remove tracker") {
        if (!InVehicle()) return "Get in a vehicle first";
        actions_.RemoveTracker();
        return "Looking for trackers on this vehicle";
    }
    if (key == "Vehicles/Doors of your last vehicle") {
        // 1: unlocked, 2: locked.
        actions_.Call(nat::kSetVehicleDoorsLocked, {A::LastCar(), A::Num(value == 1 ? 2 : 1)});
        return value == 1 ? "Your vehicle is locked" : "Your vehicle is unlocked";
    }
    if (key == "World/Rain") {
        SetRainModule(kRainModules[std::clamp(value, 0, 3)]);
        return {};
    }
    if (key == "World/Wind") {
        actions_.Call(nat::kSetWindSpeed, {A::Float(kWindSpeeds[std::clamp(value, 0, 3)])});
        return {};
    }
    if (key == "World/Waves") {
        // The sea's Beaufort scale (0 calm to 12 hurricane); off gives it back to the weather.
        static constexpr int kBeaufort[] = {0, 1, 4, 7, 12};
        const int pick = std::clamp(value, 0, 4);
        actions_.Call(nat::kOverrideOceanBeaufort, {A::Num(static_cast<std::uint64_t>(kBeaufort[pick])), A::Num(pick == 0 ? 0 : 1)});
        return {};
    }
    if (key == "Weapons/Full ammo") {
        FillAmmo();
        return "Ammunition full";
    }
    if (key == "Partner/Relationship") {
        relationLevel_ = std::clamp(static_cast<int>(relation::kInseparable) - value, 0, static_cast<int>(relation::kInseparable));
        actions_.Do(A::DirectOp::Relationship, static_cast<float>(relationLevel_));
        return std::string("Relationship: ") + relation::kNames[relationLevel_];
    }
    if (key == "Missions/Skip mission") {
        actions_.Do(A::DirectOp::Mission, 0.0f, 0.0f, 0.0f, 4);
        return "Skipping to the end of the mission...";
    }
    if (key.rfind("Missions/", 0) == 0) {
        static const char* const kMissionKeys[] = {"Missions/Skip stage", "Missions/Restart stage",
                                                   "Missions/Restart mission", "Missions/Quit mission"};
        for (int i = 0; i < 4; ++i) {
            if (key == kMissionKeys[i]) actions_.Do(A::DirectOp::Mission, 0.0f, 0.0f, 0.0f, static_cast<std::uint64_t>(i));
        }
        return {};
    }
    if (key == "Vehicles/Make it filthy") {
        if (!InVehicle()) return "Get in a vehicle first";
        actions_.Do(A::DirectOp::Dirt, 1.0f);
        return {};
    }
    if (key == "Vehicles/Autopilot to waypoint") {
        if (!InVehicle()) return "Get in a vehicle first";
        actions_.Do(A::DirectOp::Autopilot, AutopilotSpeed(), 0.0f, 0.0f, DrivingStyle());
        return {};
    }
    if (key == "Vehicles/Cruise around") {
        if (!InVehicle()) return "Get in a vehicle first";
        actions_.Call(nat::kTaskVehicleDriveWander,
                      {A::Me(), A::Car(), A::Float(AutopilotSpeed()), A::Num(DrivingStyle()), A::Num(0)}, true);
        actions_.Call(nat::kSetDriveTaskCruiseSpeed, {A::Me(), A::Float(AutopilotSpeed())});
        return "Cruising around: Stop autopilot or a driving key takes the wheel back";
    }
    if (key == "Vehicles/Autopilot speed" || key == "Vehicles/Driving style") return {};
    if (key == "World/Snow") {
        // Kerosene's Snow (0.12.1, MIT; method only): GTA VI has no falling snow,
        // so its hail module (white flakes) on a weather that precipitates, and wind
        // for a blizzard. The snow on the ground it found only in a build of its own.
        // The snow level (Kerosene's research/weather notes): the snow on the
        // ground, its particles and its sound, through the level's override.
        struct Snow { const char* weather; float hail; float wind; float level; };
        static constexpr Snow kSnow[] = {{nullptr, 0.0f, -1.0f, -1.0f},         {"AM_Drizzle", 0.6f, -1.0f, 0.3f},
                                         {"AM_Drizzle", 1.0f, -1.0f, 0.5f},    {"AM_Rain", 1.0f, -1.0f, 0.7f},
                                         {"AM_HeavyRain", 1.0f, -1.0f, 0.9f}, {"AM_HeavyRain", 1.0f, 12.0f, 1.0f}};
        const Snow& snow = kSnow[std::clamp(value, 0, 5)];
        actions_.SetSnowLevel(snow.level);
        if (snow.weather == nullptr) {
            SetRainModule(nullptr);
            actions_.Call(nat::kSetWindSpeed, {A::Float(-1.0f)});
            actions_.FreeWeather();
            return "Snow off: the weather is the game's again";
        }
        actions_.ForceWeather(WeatherHash(snow.weather));
        actions_.Call(nat::kSetRain, {A::Float(-1.0f)});
        actions_.Call(nat::kSetTransitionTimecycleModifier, {A::Num(Joaat("w_mod_misc_hail")), A::Float(1.0f)});
        actions_.Call(nat::kSetTimecycleModifierStrength, {A::Float(snow.hail)});
        actions_.Call(nat::kSetWindSpeed, {A::Float(snow.wind)});
        return {};
    }
    if (key == "Vehicles/Stop autopilot") {
        actions_.Do(A::DirectOp::StopDriving);
        return {};
    }
    if (key == "Teleport/Into the nearest vehicle") {
        actions_.Do(A::DirectOp::NearestVehicle);
        return {};
    }
    if (key == "Player/Size") return {};  // kept in KeepDirectOptions
    if (key == "Body and clothes/Physique") return {};  // kept in KeepPhysique
    if (key.rfind("Wardrobe/", 0) == 0) return UseWardrobe(key, value);
    if (key == "Body and clothes/Random outfit") {
        actions_.Do(A::DirectOp::Outfit);
        return {};
    }
    for (std::size_t i = 0; i < std::size(kOutfitKeys); ++i) {
        if (key != kOutfitKeys[i]) continue;
        if (value < 0 || static_cast<std::size_t>(value) >= outfits_[i].size()) return {};
        actions_.Do(A::DirectOp::Outfit, 0.0f, 0.0f, 0.0f, outfits_[i][static_cast<std::size_t>(value)].hash);
        return {};
    }
    if (key == "Vehicles/Livery") {
        if (!InVehicle()) return "Get in a vehicle first";
        actions_.Do(A::DirectOp::Livery, 0.0f, 0.0f, 0.0f, static_cast<std::uint64_t>(std::clamp(value, 0, 9)));
        return {};
    }
    if (key == "Vehicles/Extras") {
        if (!InVehicle()) return "Get in a vehicle first";
        const int pick = std::clamp(value, 0, 14);
        const std::uint64_t word = pick == 0 ? A::kExtrasOn : pick == 1 ? A::kExtrasOff : static_cast<std::uint64_t>(pick - 1);
        actions_.Do(A::DirectOp::Extra, 0.0f, 0.0f, 0.0f, word);
        return {};
    }
    if (key == "NPCs/Bodyguard") {
        if (actions_.GuardCount() >= A::kMostGuards) return "You have six bodyguards already";
        const auto& kind = kGuardKinds[static_cast<std::size_t>(std::clamp(value, 0, static_cast<int>(std::size(kGuardKinds)) - 1))];
        const auto& weapon =
            kGuardWeapons[static_cast<std::size_t>(std::clamp(Pick("NPCs/Bodyguard weapon"), 0, static_cast<int>(std::size(kGuardWeapons)) - 1))];
        actions_.SpawnGuard(kind.model, Joaat(weapon.loadout));
        return "Bodyguard on the way";
    }
    if (key == "NPCs/Bodyguard weapon") return {};
    if (key == "NPCs/Bodyguard squad") {
        // Kerosene's Squad Size: three more at once, of the kind and weapon picked above.
        const int room = std::min(3, A::kMostGuards - actions_.GuardCount());
        if (room <= 0) return "You have six bodyguards already";
        const auto& kind = kGuardKinds[static_cast<std::size_t>(
            std::clamp(Pick("NPCs/Bodyguard"), 0, static_cast<int>(std::size(kGuardKinds)) - 1))];
        const auto& weapon = kGuardWeapons[static_cast<std::size_t>(
            std::clamp(Pick("NPCs/Bodyguard weapon"), 0, static_cast<int>(std::size(kGuardWeapons)) - 1))];
        for (int i = 0; i < room; ++i) actions_.SpawnGuard(kind.model, Joaat(weapon.loadout));
        return "Bodyguards on the way";
    }
    if (key == "Spawner/Delete all spawned") {
        actions_.DeleteAllSpawned();
        return {};
    }
    if (key == "Vehicles/Police siren") {
        if (!InVehicle()) return "Get in a vehicle first";
        actions_.Siren(value == 0);
        return {};
    }
    if (key == "Police/Clear heat" || key == "Police/Clear identification") {
        actions_.ClearPoliceRecords(key == "Police/Clear heat" ? 1 : 2);
        return "Looking for the police's records...";
    }
    if (key == "Player/Set cash" || key == "Player/Set bank money") {
        const bool bank = key == "Player/Set bank money";
        std::string text;
        if (!RequestText(bank ? "Bank money: amount in dollars" : "Cash: amount in dollars (20000 at most)", text)) return {};
        std::string digits;
        for (char c : text) {
            if (c >= '0' && c <= '9') digits += c;
        }
        if (digits.empty() || digits.size() > 10) return "Type an amount in dollars";
        const long long amount = std::stoll(digits);
        if (bank) {
            if (amount < 1 || amount > 999999999) return "Bank money: from $1 to $999,999,999";
            actions_.Do(A::DirectOp::BankCash, 1.0f, 0.0f, 0.0f, static_cast<std::uint64_t>(amount));
        } else {
            if (amount < 1 || amount > 20000) return "Cash: from $1 to $20,000 (the game's most in hand)";
            actions_.SetCashTo(amount);
        }
        return {};
    }
    if (key == "NPCs/Recruit aimed person") {
        actions_.RecruitAimed();
        return {};
    }
    if (key == "NPCs/Bodyguards attack aimed") {
        actions_.GuardsAttackAimed();
        return {};
    }
    if (key == "ESP/Most shown") return {};
    if (key == "NPCs/Bring bodyguards") {
        if (actions_.GuardCount() == 0) return "No bodyguards: call one first";
        actions_.BringGuards();
        return "Bodyguards brought to you";
    }
    if (key == "Spawner/Spawn by name") {
        std::string name;
        if (!RequestText("Vehicle model name", name)) return {};
        name.erase(0, name.find_first_not_of(" \t"));
        name.erase(name.find_last_not_of(" \t") + 1);
        if (name.empty()) return {};
        // A model's 64-bit key as 0x... (the log and vehicles.txt's tools show it), or its name.
        const std::uint64_t key64 = name.rfind("0x", 0) == 0 || name.rfind("0X", 0) == 0
                                        ? std::strtoull(name.c_str() + 2, nullptr, 16)
                                        : ModelKey(name);
        if (actions_.ModelKeys() > 0 && actions_.VehicleType(key64) < 0) return "No vehicle model is named " + name;
        actions_.Spawn(key64, spawnInside_);
        return "Spawning " + name;
    }
    if (key == "NPCs/Dismiss bodyguards") {
        actions_.Do(A::DirectOp::DismissGuards);
        return {};
    }
    if (key == "Player/Stance") {
        static constexpr int kStances[] = {A::kStanceStand, A::kStanceCrouch, A::kStanceLow, A::kStanceProne,
                                           A::kStanceCower};
        actions_.Do(A::DirectOp::Stance, 0.0f, 0.0f, 0.0f, static_cast<std::uint64_t>(kStances[std::clamp(value, 0, 4)]));
        return {};
    }
    if (key == "World/Sea level") {
        static constexpr float kLevels[] = {0.0f, 3.0f, 8.0f, 25.0f, 60.0f, -50.0f};
        actions_.Do(A::DirectOp::Flood, kLevels[std::clamp(value, 0, 5)]);
        return {};
    }
    if (key == "Criminal profile/Level") {
        const int level = std::clamp(value, 0, temper::kLevels - 1);
        pickedLevel_ = level;
        if (keepLevel_ >= 0) keepLevel_ = level;
        temperChanged_ = true;
        actions_.Temperament(GameActions::TemperOp::Set, level);
        return std::string("Criminal profile: ") + temper::kNames[level];
    }
    if (key == "Criminal profile/Undo changes" && temperChanged_) {
        keepLevel_ = -1;
        pickedLevel_ = -1;
        temperChanged_ = false;
        actions_.Temperament(GameActions::TemperOp::Undo);
    }
    if (key.rfind("Criminal profile/", 0) == 0) return UseProfileOption(key);
    if (key == "Weapons/Damage multiplier") return {};
    if (key == "Vehicles/No key needed") {
        if (!InVehicle()) return "Get in a vehicle first";
        actions_.Call(nat::kSetVehicleDoorsLocked, {A::Car(), A::Num(1)});
        actions_.Call(nat::kClearImmobilizerA, {A::Car(), A::Num(0)});
        actions_.Call(nat::kClearImmobilizerB, {A::Car(), A::Num(0)});
        return "It starts without its key now";
    }
    if (key == "Vehicles/Refuel") {
        if (!InVehicle()) return "Get in a vehicle first";
        actions_.Do(A::DirectOp::Refuel);
        return "Tanks full";
    }
    if (key == "Police/Clear bounty and heat") {
        if (Have(need::kBounty)) {
            actions_.Do(A::DirectOp::ClearBounty);
        } else {
            actions_.SetWanted(0);
        }
        return "Bounty and heat cleared";
    }
    if (key == "Police/Six-star wanted level") {
        actions_.Call(nat::kSetMaxWantedLevel, {A::Num(6)});
        if (actions_.HasNative(nat::kSetMaxWantedScore)) actions_.Call(nat::kSetMaxWantedScore, {A::Num(20000)});
        actions_.Do(A::DirectOp::SixStars);
        return "Six stars";
    }
    if (key == "World/Lightning") {
        actions_.Call(nat::kForceLightningFlash, std::vector<GameActions::Arg>{}, false);
        return {};
    }
    // ---------- Player ----------
    if (key == "Player/Max health") {
        static constexpr int kHealths[] = {200, 500, 1000, 2500, 5000};
        const auto health = static_cast<std::uint64_t>(kHealths[std::clamp(value, 0, 4)]);
        actions_.Call(native::kSetPedMaxHealth, {A::Me(), A::Num(health)});
        // Healed to it, hurt by no one.
        actions_.Call(native::kSetEntityHealth, {A::Me(), A::Num(health), A::Num(0), A::Num(0), A::Num(0), A::Num(0)});
        return "Max health: " + std::to_string(health);
    }
    if (key == "Player/Restore all vitals") {
        actions_.RestoreVitals();
        return "Vitals restored";
    }
    if (key == "Player/Refill focus") {
        // Each charge is capped by the game (about 7 at Focus level 1, where 13 is
        // full), so a few of them: one that adds nothing costs nothing.
        for (int i = 0; i < 4; ++i) {
            actions_.Call(nat::kChargeSpecialAbility, {A::Me(), A::Num(0), A::Float(100.0f), A::Num(1), A::Num(0)});
        }
        return "Focus refilled";
    }
    if (key == "Player/Jump height") {
        actions_.SetJump(JumpMetres(), Asked("Player/Jump forward"));
        return {};
    }
    if (key == "Vehicles/Engine power" || key == "Vehicles/Top speed boost" || key == "Vehicles/Grip") {
        KeepTuning();
        return {};
    }
    if (key == "Vehicles/Fix tires") {
        if (!InVehicle()) return "Get in a vehicle first";
        for (int tyre = 0; tyre < 8; ++tyre) actions_.Call(nat::kSetVehicleTyreFixed, {A::Car(), A::Num(tyre)});
        return "Tires fixed";
    }
    if (key == "Vehicles/Refill nitrous") {
        if (!InVehicle()) return "Get in a vehicle first";
        actions_.Call(nat::kSetNitrousLevel, {A::Car(), A::Float(1.0f)});
        return "Nitrous refilled";
    }
    if (key == "Vehicles/Delete last spawned") {
        // As Delete vehicle: made a mission's entity first, the only kind the native deletes.
        actions_.Call(nat::kSetEntityAsMissionEntity, {A::SpawnedCar(), A::Num(1), A::Num(1)});
        actions_.Call(nat::kDeleteEntity, {A::SpawnedAddress()});
        return "Last spawned vehicle deleted (if it was still there)";
    }
    if (key == "Weapons/Drop current weapon") {
        actions_.Call(nat::kMakePedDropWeapon, {A::Me(), A::Num(1), A::Num(0), A::Num(0), A::Num(0)});
        return {};
    }
    if (key == "Missions/Fail mission") {
        // Kerosene's Force Mission Fail: you're wasted, so the game fails the
        // mission its own way (retry or skip). Twice within 3 s, as it can't be undone.
        const unsigned long long now = GetTickCount64();
        if (now - failArmedAt_ > 3000) {
            failArmedAt_ = now;
            return "Press Fail mission again within 3 s to confirm (turn God mode off first)";
        }
        failArmedAt_ = 0;
        actions_.Call(native::kSetEntityHealth, {A::Me(), A::Num(0), A::Num(0), A::Num(0), A::Num(0), A::Num(0)});
        return {};
    }
    if (key == "Player/Use special ability") {
        actions_.Call(nat::kActivateSpecialAbility, {A::Me(), A::Num(0)});
        return {};
    }
    if (key == "Player/Run speed") {
        static constexpr float kRates[] = {1.0f, 1.2f, 1.45f, 1.8f};
        runSpeedTimes_ = kRates[std::clamp(value, 0, 3)];
        actions_.SetRunBoost(std::max(fastRunTimes_, runSpeedTimes_));
        if (value <= 0) {
            Release(kHeldRunSpeed);
            return {};
        }
        Hold(kHeldRunSpeed, nat::kSetPedMoveRateOverride, {A::Me(), A::Float(std::min(runSpeedTimes_, 1.15f))}, 1,
             nat::kSetPedMoveRateOverride, {A::Me(), A::Float(1.0f)});
        return {};
    }
    if (key == "Player/Opacity") {
        static constexpr int kAlphas[] = {255, 191, 128, 64};
        if (value <= 0) {
            Release(kHeldOpacity);
            return {};
        }
        const auto alpha = static_cast<std::uint64_t>(kAlphas[std::clamp(value, 0, 3)]);
        Hold(kHeldOpacity, nat::kSetEntityAlpha, {A::Me(), A::Num(alpha), A::Num(0)}, 30, nat::kResetEntityAlpha,
             {A::Me()});
        return {};
    }
    if (key == "Player/Launch into the air") {
        if (InVehicle()) return "Get out of the vehicle first";
        actions_.Launch(25.0f, 4.0f);
        return {};
    }
    // ---------- Vehicles ----------
    if (key == "Vehicles/Vehicle jump") {
        static constexpr float kHeights[] = {2.0f, 3.0f, 5.0f, 8.0f};
        actions_.VehicleJump(kHeights[std::clamp(value, 0, 3)]);
        return {};
    }
    if (key == "Vehicles/Bring last vehicle") {
        actions_.BringLastVehicle();
        return {};
    }
    if (key == "Vehicles/Explode last vehicle") {
        actions_.Call(native::kExplodeVehicle, {A::LastCar(), A::Num(1), A::Num(0), A::Num(0), A::Num(0)});
        return {};
    }
    if (key == "Vehicles/Engine") {
        if (!InVehicle()) return "Get in a vehicle first";
        const bool on = value == 0;
        // On or off at once; off stays off (it doesn't start again by itself).
        actions_.Call(nat::kSetVehicleEngineOn, {A::Car(), A::Num(on ? 1 : 0), A::Num(1), A::Num(on ? 0 : 1)});
        return on ? "Engine on" : "Engine off";
    }
    if (key == "Vehicles/Stop dead") {
        if (!InVehicle()) return "Get in a vehicle first";
        actions_.Call(nat::kSetVehicleForwardSpeed, {A::Car(), A::Float(0.0f), A::Num(0)});
        return {};
    }
    if (key == "Vehicles/Lights") {
        if (!InVehicle()) return "Get in a vehicle first";
        actions_.Call(nat::kSetVehicleLights, {A::Car(), A::Num(static_cast<std::uint64_t>(std::clamp(value, 0, 3)))});
        return {};
    }
    if (key == "Vehicles/Doors") {
        if (!InVehicle()) return "Get in a vehicle first";
        if (value == 1) {
            actions_.Call(nat::kSetVehicleDoorsShut, {A::Car(), A::Num(1)});
            return {};
        }
        // Doors 0 and 1 are the front ones, 4 the hood, 5 the trunk.
        static constexpr int kDoors[] = {-1, -1, 0, 1, 4, 5};
        const int door = kDoors[std::clamp(value, 0, 5)];
        for (int d = 0; d < 6; ++d) {
            if (door < 0 || d == door) {
                actions_.Call(nat::kSetVehicleDoorOpen,
                              {A::Car(), A::Num(static_cast<std::uint64_t>(d)), A::Num(0), A::Num(1)});
            }
        }
        return {};
    }
    if (key == "Vehicles/Indicators") {
        if (!InVehicle()) return "Get in a vehicle first";
        // Signal 1 is the left one, 0 the right.
        const bool left = value == 1 || value == 3, right = value == 2 || value == 3;
        actions_.Call(nat::kSetVehicleIndicatorLights, {A::Car(), A::Num(1), A::Num(left ? 1 : 0)});
        actions_.Call(nat::kSetVehicleIndicatorLights, {A::Car(), A::Num(0), A::Num(right ? 1 : 0)});
        return {};
    }
    // ---------- Weapons ----------
    if (key == "Weapons/Remove all ammo") {
        actions_.Do(A::DirectOp::RemoveAmmo);
        return {};
    }
    if (key == "Weapons/Refill current weapon") {
        if (Have(need::kRefill)) {
            actions_.Do(A::DirectOp::RefillAmmo);
            return "Weapons refilled";
        }
        actions_.Call(nat::kRefillAmmo, {A::Me()});
        return {};
    }
    if (key == "Weapons/Explosive ammo type" || key == "Weapons/Fire ammo type") {
        actions_.SetShotKinds(ExplosionAt(kExplosiveShots, Pick("Weapons/Explosive ammo type")),
                              ExplosionAt(kFireShots, Pick("Weapons/Fire ammo type")));
        return {};
    }
    // ---------- World ----------
    if (key == "World/Time of day") {
        static constexpr int kTimes[][2] = {{6, 0}, {9, 0}, {12, 0}, {16, 0}, {19, 30}, {0, 0}};
        const auto& t = kTimes[std::clamp(value, 0, 5)];
        if (!clock_.Running()) return "The clock starts with the story: load the story first";
        SetTime(t[0], t[1]);
        return {};
    }
    if (key == "World/Clock speed" || key == "World/Traffic density" || key == "World/Pedestrian density" ||
        key == "Camera and HUD/Screen filter strength" || key == "Camera and HUD/Minimap zoom") {
        minuteCheckedAt_ = 0;
        KeepWorld();
        return {};
    }
    if (key == "World/Put out fires") {
        actions_.Call(nat::kStopFireInRange, {A::Pos(), A::Float(150.0f)});
        return "Fires out";
    }
    // ---------- Teleport and the other character ----------
    if (key == "Teleport/To coordinates") {
        std::string text;
        Vec3 now{};
        const bool known = PlayerPosition(now);
        if (known) {
            char at[64];
            std::snprintf(at, sizeof(at), "%.1f %.1f %.1f", now.x, now.y, now.z);
            text = at;
        }
        if (!RequestText("Teleport to x y z", text)) return {};
        for (char& c : text) {
            if (c == ',' || c == ';') c = ' ';
        }
        Vec3 to{};
        std::istringstream words(text);
        if (!(words >> to.x >> to.y)) return "Type the place as: x y z";
        if (!(words >> to.z)) to.z = known ? now.z : 100.0f;
        return TeleportTo(to) ? "On your way" : "Couldn't teleport";
    }
    if (key == "Teleport/To the other character") {
        actions_.SecondCharacter(false);
        return {};
    }
    if (key == "Teleport/Undo last teleport") {
        // Back where you were; again, and you're back where you went.
        if (!haveUndo_) return "No teleport to undo yet";
        const Vec3 back = undoSpot_;
        return TeleportTo(back) ? "Back where you were" : "Couldn't teleport";
    }
    if (key == "Partner/Bring the other character") {
        actions_.SecondCharacter(true);
        return {};
    }
    // ---------- NPCs ----------
    using Op = GameActions::NearbyOp;
    if (key == "NPCs/Kill people nearby") {
        actions_.Nearby(Op::Kill, false, NearbyRange());
        return {};
    }
    if (key == "NPCs/Launch people nearby") {
        actions_.Nearby(Op::Launch, false, NearbyRange());
        return {};
    }
    if (key == "NPCs/Disarm people nearby") {
        actions_.Nearby(Op::Disarm, false, NearbyRange());
        return {};
    }
    if (key == "NPCs/Explode vehicles nearby") {
        actions_.Nearby(Op::Explode, true, NearbyRange());
        return {};
    }
    if (key == "NPCs/Launch vehicles nearby") {
        actions_.Nearby(Op::Launch, true, NearbyRange());
        return {};
    }
    if (key == "NPCs/Doors of vehicles nearby") {
        actions_.Nearby(value == 1 ? Op::Lock : Op::Unlock, true, NearbyRange());
        return value == 1 ? "Vehicles nearby locked" : "Vehicles nearby unlocked";
    }
    if (key == "NPCs/Attitude of everyone") {
        const int relation = kRelations[std::clamp(value, 0, 2)];
        SetAttitude({kCopGroup, kCriminalGroup, kMilitaryGroup}, relation);
        for (std::uint32_t group : kOtherGroups) SetAttitude({group}, relation);
        return {};
    }
    // ---------- Police ----------
    if (key == "Police/Clear wanted level") {
        // Set once, a chase can put the stars straight back (Kerosene found a
        // lone clear stopped at 5 mid-chase, its #85): held at 0 for a second,
        // the heat under the stars cleared with it, as Never wanted does.
        actions_.SetWanted(0);
        ClearWantedLevel();
        return {};
    }
    if (key == "Police/Police attitude") {
        SetAttitude({kCopGroup}, kRelations[std::clamp(value, 0, 2)]);
        return {};
    }
    if (key == "Police/Gang attitude") {
        SetAttitude({kCriminalGroup}, kRelations[std::clamp(value, 0, 2)]);
        return {};
    }
    if (key == "Police/Military attitude") {
        SetAttitude({kMilitaryGroup}, kRelations[std::clamp(value, 0, 2)]);
        return {};
    }
    if (key == "Police/Wanted difficulty") {
        if (value <= 0) {
            actions_.Call(nat::kResetWantedDifficulty, {A::Me()});
        } else {
            actions_.Call(nat::kSetWantedDifficulty, {A::Me(), A::Float(value == 1 ? 0.0f : 1.0f)});
        }
        return {};
    }
    // ---------- Camera and HUD ----------
    if (key == "Radio/Next song") {
        actions_.Call(nat::kSkipRadioForward, std::vector<GameActions::Arg>{}, true);
        return {};
    }
    if (key == "Radio/Turn the radio off" || key == "Radio/Turn the radio on") {
        const bool off = key == "Radio/Turn the radio off";
        const std::uint64_t hash = off ? nat::kTurnPlayerRadioOff : nat::kTurnPlayerRadioOn;
        actions_.Call(hash, {A::Num(1)}, true);
        return {};
    }
    if (key == "Camera and HUD/Clear screen effects") {
        actions_.Call(nat::kAnimpostfxStopAll, std::vector<GameActions::Arg>{}, false);
        actions_.Call(nat::kClearTimecycleModifier, std::vector<GameActions::Arg>{}, false);
        return {};
    }
    // ---------- Tools ----------
    if (key == "Tools/Game info") {
        return std::string(kName) + " " + kVersion + " - natives found: " + std::to_string(actions_.NativeCount()) +
               (actions_.Hooked() ? ", working in the game" : ", not hooked into the game");
    }
    if (key == "Tools/Export settings") {
        std::error_code error;
        std::filesystem::copy_file(dataFolder_ / "settings.ini", dataFolder_ / "settings-export.ini",
                                   std::filesystem::copy_options::overwrite_existing, error);
        return error ? "Couldn't copy settings.ini" : "Saved vicex\\settings-export.ini";
    }
    if (key == "Tools/Save the game's stats") {
        actions_.ScanStats(true);
        return "Reading the game's stats...";
    }
    if (key == "Tools/Log your state") {
        actions_.Info();
        return "Written to vicex.log";
    }
    if (key == "Tools/Command console") {
        std::string line;
        if (!RequestText("Command (as in actions.txt)", line) || line.empty()) return {};
        log::Write("console: " + line);
        RunCommand(line);
        return "Sent; results in vicex.log";
    }
    return {};
}

void Gta6Game::KeepNearby() {
    using Op = GameActions::NearbyOp;
    if (nearbyHolds_.empty()) {
        nearbyHolds_ = {
            {"NPCs/Freeze people nearby", Op::Freeze, Op::Unfreeze, false, true},
            {"NPCs/People nearby invincible", Op::Invincible, Op::Mortal, false, true},
            {"NPCs/People nearby can't aim", Op::BadAim, Op::BadAim, false, false},
            {"NPCs/Freeze vehicles nearby", Op::Freeze, Op::Unfreeze, true, true},
        };
    }
    const unsigned long long now = GetTickCount64();
    for (auto& hold : nearbyHolds_) {
        if (Asked(hold.key)) {
            hold.active = true;
            if (now >= hold.next) {
                hold.next = now + 1000;
                actions_.Nearby(hold.on, hold.vehicles, NearbyRange());
            }
        } else if (hold.active) {
            hold.active = false;
            hold.next = 0;
            // A little further, for those that moved off while it was on.
            if (hold.undo) actions_.Nearby(hold.off, hold.vehicles, NearbyRange() * 2.0f);
        }
    }
}

void Gta6Game::KeepWorld() {
    // Densities: held each frame while picked.
    static constexpr float kDensities[] = {1.0f, 0.0f, 0.25f, 0.5f};
    const int traffic = std::clamp(Pick("World/Traffic density"), 0, 3);
    if (traffic == 0) {
        for (int id : {kHeldTrafficDensity, kHeldRandomDensity, kHeldParkedDensity}) Release(id);
    } else {
        Hold(kHeldTrafficDensity, nat::kVehicleDensityThisFrame, {A::Float(kDensities[traffic])}, 1);
        Hold(kHeldRandomDensity, nat::kRandomVehicleDensityThisFrame, {A::Float(kDensities[traffic])}, 1);
        Hold(kHeldParkedDensity, nat::kParkedVehicleDensityThisFrame, {A::Float(kDensities[traffic])}, 1);
    }
    const int people = std::clamp(Pick("World/Pedestrian density"), 0, 3);
    if (people == 0) {
        for (int id : {kHeldPedDensity, kHeldScenarioDensity}) Release(id);
    } else {
        Hold(kHeldPedDensity, nat::kPedDensityThisFrame, {A::Float(kDensities[people])}, 1);
        Hold(kHeldScenarioDensity, nat::kScenarioPedDensityThisFrame, {A::Float(kDensities[people])}, 1);
    }
    // Minimap zoom: kept every frame, as the game sets its own each frame; back to the game's own after.
    static constexpr float kRadarMetres[] = {0.0f, 150.0f, 600.0f, 1200.0f};
    const int zoom = std::clamp(Pick("Camera and HUD/Minimap zoom"), 0, 3);
    if (zoom == 0) {
        Release(kHeldRadarZoom);
    } else {
        Hold(kHeldRadarZoom, nat::kSetRadarZoomToDistance, {A::Float(kRadarMetres[zoom])}, 1, nat::kSetRadarZoom,
             {A::Num(0)});
    }
    static constexpr float kFilters[] = {1.0f, 0.0f, 0.5f, 2.0f};
    const int filter = std::clamp(Pick("Camera and HUD/Screen filter strength"), 0, 3);
    if (filter == 0) {
        Release(kHeldFilter);
    } else {
        Hold(kHeldFilter, nat::kSetTimecycleModifierStrength, {A::Float(kFilters[filter])}, 1,
             nat::kSetTimecycleModifierStrength, {A::Float(1.0f)});
    }
    // Clock speed: the length of a game minute, looked at once a second.
    const unsigned long long now = GetTickCount64();
    if (!clock_.Located() || now - minuteCheckedAt_ < 1000) return;
    minuteCheckedAt_ = now;
    static constexpr float kSpeeds[] = {1.0f, 0.5f, 0.25f, 2.0f, 4.0f};
    const int speed = std::clamp(Pick("World/Clock speed"), 0, 4);
    const int length = clock_.MinuteLength();
    if (length < 0) return;  // no story yet
    if (speed == 0) {
        if (minuteChanged_ && normalMinute_ > 0) clock_.SetMinuteLength(normalMinute_);
        minuteChanged_ = false;
        return;
    }
    if (!minuteChanged_) normalMinute_ = length;
    minuteChanged_ = true;
    const int wanted = std::max(1, static_cast<int>(static_cast<float>(normalMinute_) / kSpeeds[speed]));
    if (length != wanted) clock_.SetMinuteLength(wanted);
}

void Gta6Game::KeepProofs() {
    // The proofs asked for in the last moment, together.
    const unsigned long long now = GetTickCount64();
    std::uint32_t bits = 0;
    for (std::size_t i = 0; i < std::size(kProofs); ++i) {
        if (proofAskedAt_[i] != 0 && now - proofAskedAt_[i] < 750) bits |= kProofs[i].second;
    }
    if (bits == 0) return Release(kHeldProofs);
    Hold(kHeldProofs, nat::kSetEntityProofs, {A::Me(), A::Num(bits), A::Num(0)}, 30, nat::kSetEntityProofs,
         {A::Me(), A::Num(0), A::Num(0)});
}

std::vector<Choice> Gta6Game::WeatherScenes() {
    std::vector<Choice> scenes;
    for (const auto& scene : kScenes) scenes.push_back({scene.id, scene.label});
    return scenes;
}

// The script's timecycle modifier for the rain (one at a time: it replaces a
// screen filter), or none: the weather's own rain again.
void Gta6Game::SetRainModule(const char* module) {
    actions_.Call(nat::kSetRain, {A::Float(-1.0f)});
    if (module == nullptr) {
        actions_.Call(nat::kClearTimecycleModifier, std::vector<GameActions::Arg>{}, false);
        return;
    }
    actions_.Call(nat::kSetTransitionTimecycleModifier, {A::Num(Joaat(module)), A::Float(1.0f)});
    actions_.Call(nat::kSetTimecycleModifierStrength, {A::Float(1.0f)});
}

void Gta6Game::ApplyWeatherScene(const std::string& sceneId) {
    for (const auto& scene : kScenes) {
        if (sceneId != scene.id) continue;
        actions_.ForceWeather(WeatherHash(scene.weather));
        SetRainModule(scene.rain >= 0.5f ? "w_mod_precip_100_heavyrain" : scene.rain > 0.0f ? "w_mod_precip_100_drizzle" : nullptr);
        actions_.Call(nat::kSetWindSpeed, {A::Float(scene.wind)});
        if (scene.lightning) actions_.Call(nat::kForceLightningFlash, std::vector<GameActions::Arg>{}, false);
    }
}

bool Gta6Game::TeleportToWaypoint() {
    if (!actions_.WaypointSet()) return false;
    RememberSpot();
    actions_.TeleportToWaypoint();
    return true;
}

float Gta6Game::VehicleSpeed() {
    return actions_.PlayerVehicle() != 0 ? speed_ : -1.0f;
}

// For porting: each time vicex\actions.txt
// is saved, its lines run on the game's next update, one command a line:
//   info                         the player's ped and references, the vehicles' models
//   native <hash> [args...]      a native by its hash; me / car / last / spawned:
//                                a reference (the player, their vehicle, their last
//                                one, ViceX's last spawned one); pos: the player's
//                                position; caraddr: the vehicle reference's address;
//                                out: 32 zeroed bytes the native may write (logged);
//                                f:1.5 a float; anything else a number
//   spawn <model>  wanted <n>  heal  weather <NAME>
// Results go to vicex.log.
void Gta6Game::RunCommandFile() {
    const unsigned long long now = GetTickCount64();
    if (now - commandsCheckedAt_ < 1000 || !actions_.Hooked()) return;
    commandsCheckedAt_ = now;
    std::error_code error;
    const auto path = dataFolder_ / "actions.txt";
    const auto written = std::filesystem::last_write_time(path, error);
    if (error || written == commandsWritten_) return;
    const bool first = commandsWritten_ == std::filesystem::file_time_type{};
    commandsWritten_ = written;
    if (first) return;  // what was there before ViceX started isn't asked again
    std::ifstream file(path);
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream head(line);
        std::string command;
        if (!(head >> command) || command[0] == '#') continue;
        log::Write("actions.txt: " + line);
        RunCommand(line);
    }
}

void Gta6Game::RunCommand(const std::string& line) {
    std::istringstream words(line);
    std::string command;
    if (!(words >> command) || command[0] == '#') return;
    if (command == "info") {
        actions_.Info();
    } else if (command == "spawn") {
        std::string model;
        words >> model;
        actions_.Spawn(ModelKey(model));
    } else if (command == "wanted") {
        int level = 0;
        words >> level;
        actions_.SetWanted(level);
    } else if (command == "heal") {
        actions_.Heal();
    } else if (command == "weather") {
        std::string name;
        words >> name;
        actions_.ForceWeather(Joaat(name));
    } else if (command == "native") {
        std::string hashText, word;
        words >> hashText;
        const std::uint64_t hash = std::strtoull(hashText.c_str(), nullptr, 0);
        std::vector<GameActions::Arg> args;
        while (words >> word) {
            if (word == "me") {
                args.push_back(GameActions::Me());
            } else if (word == "car") {
                args.push_back(GameActions::Car());
            } else if (word == "last") {
                args.push_back(GameActions::LastCar());
            } else if (word == "spawned") {
                args.push_back(GameActions::SpawnedCar());
            } else if (word == "pos") {
                args.push_back(GameActions::Pos());
            } else if (word == "caraddr") {
                args.push_back(GameActions::CarAddress());
            } else if (word == "out") {
                args.push_back(GameActions::Out());
            } else if (word.rfind("f:", 0) == 0) {
                args.push_back(GameActions::Float(std::strtof(word.c_str() + 2, nullptr)));
            } else {
                args.push_back(GameActions::Num(std::strtoull(word.c_str(), nullptr, 0)));
            }
        }
        if (!actions_.HasNative(hash)) log::Write("actions.txt: no native with that hash");
        actions_.Call(hash, args, true);
    }
}

void Gta6Game::TrackSpeed() {
    const unsigned long long now = GetTickCount64();
    if (now - lastPositionAt_ < 200) return;
    Vec3 p;
    if (!PlayerPosition(p)) return;
    if (lastPositionAt_ != 0) {
        const float dx = p.x - lastPosition_.x, dy = p.y - lastPosition_.y, dz = p.z - lastPosition_.z;
        const float measured = std::sqrt(dx * dx + dy * dy + dz * dz) * 1000.0f / static_cast<float>(now - lastPositionAt_);
        // Teleports aren't speed.
        if (measured < 300.0f) speed_ = speed_ * 0.5f + measured * 0.5f;
    }
    lastPosition_ = p;
    lastPositionAt_ = now;
}

bool Gta6Game::ConsumeTextInput() {
    const bool used = textInputUsed_;
    textInputUsed_ = false;
    return used;
}

// ---------- Drawn over the game ----------

namespace {
brand::Rgba Alpha(brand::Rgba color, std::uint8_t a) {
    color.a = a;
    return color;
}
}  // namespace

void Gta6Game::DrawEsp() {
    const bool people = Asked("ESP/People"), vehicles = Asked("ESP/Vehicles");
    if (!people && !vehicles) return;
    static constexpr float kRanges[] = {50.0f, 100.0f, 200.0f, 400.0f};
    actions_.Watch(kRanges[std::clamp(Pick("ESP/Range"), 0, 3)], people, vehicles);
    actions_.TakeSeen(seen_, std::max(0.5f, overlay_.AspectRatio()));
    const int style = Pick("ESP/Box style");  // corners, full box, no box
    const bool bars = Asked("ESP/Health bars"), names = Asked("ESP/Names and distance"), lines = Asked("ESP/Lines");
    const bool onlyHostile = Asked("ESP/Only hostile"), hideDead = Asked("ESP/Hide the dead");
    static constexpr std::size_t kMost[] = {0, 10, 25, 50};
    const std::size_t most = kMost[std::clamp(Pick("ESP/Most shown"), 0, 3)];
    const float aspect = std::max(0.5f, overlay_.AspectRatio());
    // Kerosene's ESP filters and Max Drawn: the nearest first when there's a cap.
    if (most != 0 && seen_.size() > most) {
        std::stable_sort(seen_.begin(), seen_.end(), [](const auto& a, const auto& b) { return a.distance < b.distance; });
    }
    std::size_t drawn = 0;
    for (const auto& s : seen_) {
        if (!s.onScreen || (s.vehicle ? !vehicles : !people)) continue;
        if (hideDead && s.dead) continue;
        if (onlyHostile && !s.vehicle && !s.hostile) continue;
        if (most != 0 && ++drawn > most) break;
        brand::Rgba color = s.vehicle ? brand::Rgba{0xFF, 0xD2, 0x4A, 230} : brand::Rgba{0xF2, 0xF2, 0xF2, 230};
        if (s.police) color = {0x4F, 0x9B, 0xFF, 240};
        if (s.hostile) color = {0xFF, 0x4A, 0x4A, 240};
        if (s.partner) color = {0x4C, 0xE0, 0x7A, 240};
        if (s.dead) color = {0x8A, 0x8A, 0x8A, 170};
        // Sized from its top and bottom on the screen: a person is about
        // 0.45 as wide as tall, a vehicle about twice.
        const float y = std::min(s.head[1], s.foot[1]);
        const float h = std::max(std::fabs(s.foot[1] - s.head[1]), 0.006f);
        const float cx = (s.head[0] + s.foot[0]) * 0.5f;
        const float w = h * (s.vehicle ? 1.8f : 0.45f) / aspect;
        const float x = cx - w * 0.5f;
        if (style == 1) {
            overlay_.Frame(x, y, w, h, 1.5f, color);
        } else if (style == 0) {
            const float lx = w * 0.25f, ly = h * 0.25f;
            for (int corner = 0; corner < 4; ++corner) {
                const float px = corner % 2 == 0 ? x : x + w, py = corner < 2 ? y : y + h;
                const float dx = corner % 2 == 0 ? lx : -lx, dy = corner < 2 ? ly : -ly;
                overlay_.Line(px, py, px + dx, py, 1.5f, color);
                overlay_.Line(px, py, px, py + dy, 1.5f, color);
            }
        }
        if (bars && s.health >= 0.0f) {
            const float bw = 0.0035f / aspect, bx = x - bw - 0.003f / aspect;
            overlay_.Box(bx, y, bw, h, {0, 0, 0, 150});
            const float fill = h * s.health;
            const auto red = static_cast<std::uint8_t>(255.0f * (1.0f - s.health));
            const auto green = static_cast<std::uint8_t>(220.0f * s.health);
            overlay_.Box(bx, y + h - fill, bw, fill, {red, green, 0x40, 230});
        }
        if (names) {
            std::string what = s.vehicle ? "Vehicle" : "Person";
            if (s.vehicle) {
                const auto it = modelNames_.find(s.model);
                if (it != modelNames_.end()) what = it->second;
            }
            if (s.police) what = "Police";
            if (s.hostile) what = "Hostile";
            if (s.partner) what = "Other character";
            if (s.dead) what += " (dead)";
            char distance[32];
            std::snprintf(distance, sizeof(distance), "  %.0f m", s.distance);
            overlay_.Label(lang::Tr(what) + distance, cx, y + h + 0.004f, 0.24f, color, TextAlign::Center, 1.0f);
        }
        if (lines) overlay_.Line(0.5f, 1.0f, cx, y + h, 1.0f, Alpha(color, 140));
    }
}

// Kerosene's Waypoint marker (Visuals): a diamond over the waypoint with its
// distance, or, when it's behind you or off the screen, the distance at the top.
void Gta6Game::DrawWaypointMark() {
    if (!Asked("Display/Waypoint marker")) return;
    const GameActions::Mark mark = actions_.LastMark();
    if (!mark.set) return;
    char text[48];
    if (mark.distance >= 1000.0f) {
        std::snprintf(text, sizeof(text), "%.1f km", mark.distance / 1000.0f);
    } else {
        std::snprintf(text, sizeof(text), "%.0f m", mark.distance);
    }
    const brand::Rgba color{0xFF, 0xD2, 0x4A, 235};
    if (!mark.shown) {
        overlay_.Label(lang::Tr("Waypoint") + "  " + text, 0.5f, 0.02f, 0.26f, color, TextAlign::Center, 1.0f);
        return;
    }
    const float s = 0.009f, w = s / std::max(0.5f, overlay_.AspectRatio());
    overlay_.Line(mark.x, mark.y - s * 1.6f, mark.x + w, mark.y, 2.0f, color);
    overlay_.Line(mark.x + w, mark.y, mark.x, mark.y + s * 1.6f, 2.0f, color);
    overlay_.Line(mark.x, mark.y + s * 1.6f, mark.x - w, mark.y, 2.0f, color);
    overlay_.Line(mark.x - w, mark.y, mark.x, mark.y - s * 1.6f, 2.0f, color);
    overlay_.Label(text, mark.x, mark.y + s * 2.0f, 0.24f, color, TextAlign::Center, 1.0f);
}

void Gta6Game::DrawCrosshair() {
    const int kind = Pick("Camera and HUD/Crosshair");  // off, dot, cross, circle, cross and dot
    if (kind <= 0) return;
    static constexpr brand::Rgba kColors[] = {{255, 255, 255, 235}, {255, 70, 70, 235},  {80, 230, 110, 235},
                                              {80, 225, 255, 235},  {255, 215, 70, 235}, {255, 110, 200, 235}};
    static constexpr float kSizes[] = {0.008f, 0.013f, 0.02f};
    const brand::Rgba color = kColors[std::clamp(Pick("Camera and HUD/Crosshair color"), 0, 5)];
    const float s = kSizes[std::clamp(Pick("Camera and HUD/Crosshair size"), 0, 2)];
    const float aspect = std::max(0.5f, overlay_.AspectRatio());
    const float sx = s / aspect;
    if (kind == 1 || kind == 3 || kind == 4) {
        const float d = kind == 1 ? 0.0045f : 0.003f;
        overlay_.Box(0.5f - d / aspect * 0.5f, 0.5f - d * 0.5f, d / aspect, d, color);
    }
    if (kind == 2 || kind == 4) {
        const float gap = kind == 4 ? s * 0.4f : 0.0f, gapX = gap / aspect;
        overlay_.Line(0.5f - sx, 0.5f, 0.5f - gapX, 0.5f, 2.0f, color);
        overlay_.Line(0.5f + gapX, 0.5f, 0.5f + sx, 0.5f, 2.0f, color);
        overlay_.Line(0.5f, 0.5f - s, 0.5f, 0.5f - gap, 2.0f, color);
        overlay_.Line(0.5f, 0.5f + gap, 0.5f, 0.5f + s, 2.0f, color);
    }
    if (kind == 3) overlay_.Frame(0.5f - sx, 0.5f - s, 2.0f * sx, 2.0f * s, 1.5f, color, true);
}

void Gta6Game::DrawMonitors() {
    // Laid out for 16:9 and kept that wide against the screen's height (text is sized by it).
    const float wide = std::clamp((16.0f / 9.0f) / std::max(0.5f, overlay_.AspectRatio()), 0.3f, 2.5f);
    const auto panel = [this, wide](float y, const std::vector<std::string>& lines) {
        constexpr float kX = 0.012f, kLine = 0.026f;
        const float kWidth = std::min(0.27f * wide, 0.95f);
        overlay_.Box(kX - 0.006f, y - 0.006f, kWidth, static_cast<float>(lines.size()) * kLine + 0.012f, brand::kBackground);
        for (std::size_t i = 0; i < lines.size(); ++i) {
            overlay_.Label(lines[i], kX, y + static_cast<float>(i) * kLine, 0.26f, brand::kText, TextAlign::Left,
                           kX + kWidth - 0.012f);
        }
    };
    char text[200];
    if (Asked("Camera and HUD/Performance monitor")) {
        std::vector<std::string> lines;
        const float fps = GameFps();
        std::snprintf(text, sizeof(text), lang::Tr(fps >= 0.0f ? "Game: %.0f FPS" : "Game: FPS not known").c_str(), fps);
        lines.emplace_back(text);
        PROCESS_MEMORY_COUNTERS_EX memory{};
        memory.cb = sizeof(memory);
        if (K32GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&memory),
                                    sizeof(memory))) {
            std::snprintf(text, sizeof(text), lang::Tr("Memory in use: %.2f GB").c_str(), static_cast<double>(memory.WorkingSetSize) / 1073741824.0);
            lines.emplace_back(text);
            std::snprintf(text, sizeof(text), lang::Tr("Memory committed: %.2f GB").c_str(), static_cast<double>(memory.PrivateUsage) / 1073741824.0);
            lines.emplace_back(text);
        }
        if (const float micros = actions_.WorkMicros(); micros >= 0.0f) {
            std::snprintf(text, sizeof(text), lang::Tr("ViceX in the game: %.2f ms a frame (%.1f FPS)").c_str(), micros / 1000.0f, FpsLost(micros));
            lines.emplace_back(text);
        }
        std::snprintf(text, sizeof(text), lang::Tr("ViceX on its own thread: %.1f ms").c_str(), ownFrameMs_);
        lines.emplace_back(text);
        panel(0.16f, lines);
    }
    if (Asked("Camera and HUD/Player monitor")) {
        actions_.WatchVitals();
        const GameActions::Vitals v = actions_.LastVitals();
        std::vector<std::string> lines;
        if (v.health >= 0.0f) {
            std::snprintf(text, sizeof(text), lang::Tr("Health: %.0f / %.0f").c_str(), v.health, v.maxHealth);
            lines.emplace_back(text);
        } else {
            lines.emplace_back(lang::Tr("Health: reading..."));
        }
        if (v.known) {
            for (int row = 0; row < 2; ++row) {
                std::snprintf(text, sizeof(text), lang::Tr("Vitals %d-%d: %.0f/%.0f  %.0f/%.0f  %.0f/%.0f").c_str(), row * 3, row * 3 + 2,
                              v.value[row * 3], v.most[row * 3], v.value[row * 3 + 1], v.most[row * 3 + 1],
                              v.value[row * 3 + 2], v.most[row * 3 + 2]);
                lines.emplace_back(text);
            }
        }
        std::snprintf(text, sizeof(text), lang::Tr("Wanted level: %d").c_str(), WantedLevel());
        lines.emplace_back(text);
        Vec3 at{};
        if (PlayerPosition(at)) {
            std::snprintf(text, sizeof(text), lang::Tr("Position: %.1f, %.1f, %.1f").c_str(), at.x, at.y, at.z);
            lines.emplace_back(text);
        }
        std::snprintf(text, sizeof(text), lang::Tr("Speed: %.0f km/h").c_str(), speed_ * 3.6f);
        lines.emplace_back(text);
        // Kerosene's Info Panel heading: the game counts degrees from north, to the left.
        actions_.WatchHeading();
        if (const float heading = actions_.Heading(); heading >= 0.0f) {
            static const char* kPoints[] = {"N", "NW", "W", "SW", "S", "SE", "E", "NE"};
            const int point = static_cast<int>((heading + 22.5f) / 45.0f) % 8;
            std::snprintf(text, sizeof(text), lang::Tr("Heading: %.0f (%s)").c_str(), heading, kPoints[point]);
            lines.emplace_back(text);
        }
        int hour = 0, minute = 0;
        if (clock_.Located() && clock_.Read(hour, minute)) {
            std::snprintf(text, sizeof(text), lang::Tr("Game time: %02d:%02d").c_str(), hour, minute);
            lines.emplace_back(text);
        }
        panel(0.30f, lines);
    }
}

void Gta6Game::FlushRelations() {
    // A few a frame: the game's thread takes 32 requests at a time.
    for (int i = 0; i < 12 && !relations_.empty(); ++i) {
        const auto r = relations_.front();
        relations_.erase(relations_.begin());
        actions_.Call(nat::kSetRelationshipBetweenGroups, {A::Num(r[0]), A::Num(r[1]), A::Num(r[2])});
    }
}

void Gta6Game::SetRiotMode(bool on) {
    if (on == riot_) return;
    riot_ = on;
    // Every group against every other (5: hate), or back to neutral (3).
    std::vector<std::uint32_t> groups{kCopGroup, kCriminalGroup, kMilitaryGroup};
    groups.insert(groups.end(), std::begin(kOtherGroups), std::end(kOtherGroups));
    for (std::uint32_t a : groups) {
        for (std::uint32_t b : groups) {
            if (a != b) relations_.push_back({on ? 5u : 3u, a, b});
        }
    }
}

// Riot mode's groups against you too, while both are on; neutral again after.
void Gta6Game::KeepRiotOnYou() {
    const bool on = riot_ && Asked("World/Riot includes you");
    // What makes them fight; the groups only decide who joins in.
    if (riot_) actions_.KeepRiot(on);
    if (on == riotOnYou_) return;
    riotOnYou_ = on;
    std::vector<std::uint32_t> groups{kCopGroup, kCriminalGroup, kMilitaryGroup};
    groups.insert(groups.end(), std::begin(kOtherGroups), std::end(kOtherGroups));
    for (std::uint32_t group : groups) {
        relations_.push_back({on ? 5u : 3u, group, kPlayerGroup});
        relations_.push_back({on ? 5u : 3u, kPlayerGroup, group});
    }
}

void Gta6Game::SetBlackout(bool on) {
    if (!on) return Release(kHeldBlackout);
    Hold(kHeldBlackout, nat::kDisableFarLights, {A::Num(1)}, 60, nat::kDisableFarLights, {A::Num(0)});
}

void Gta6Game::SetSeatbelt(bool on) {
    if (!on) return Release(kHeldSeatbelt);
    // Config flag 32: the ped can go through the windscreen in a crash.
    Hold(kHeldSeatbelt, nat::kSetPedConfigFlag, {A::Me(), A::Num(32), A::Num(0)}, 60, nat::kSetPedConfigFlag,
         {A::Me(), A::Num(32), A::Num(1)});
}

void Gta6Game::KeepRunIndoors(bool on) {
    if (!on) return Release(kHeldRunIndoors);
    // Config flag 535: the ped moves as it does outside, whatever the room says.
    Hold(kHeldRunIndoors, nat::kSetPedConfigFlag, {A::Me(), A::Num(535), A::Num(1)}, 60, nat::kSetPedConfigFlag,
         {A::Me(), A::Num(535), A::Num(0)});
}

void Gta6Game::RemoveAllWeapons() {
    if (Have(need::kRemoveWeapons)) return actions_.Do(A::DirectOp::RemoveAllWeapons);
    // Only fists (or a knife) left, and no ammunition.
    actions_.Call(nat::kGiveWeaponCollectionToPed, {A::Me(), A::Num(kFistsCollection), A::Num(Joaat(kLoadoutType))});
    actions_.Call(nat::kRemoveAllPedAmmo, {A::Me()});
}

bool Gta6Game::SetNeon(bool on, brand::Rgba color) {
    if (!InVehicle() || !Have(need::kNeon)) return false;
    // The color first, so the lights come on in it.
    if (on && actions_.CanDirect({direct::Fn::ScriptHandle, direct::Fn::VehicleNeonColor})) {
        actions_.Do(A::DirectOp::NeonColor, color.r, color.g, color.b);
    }
    actions_.Do(on ? A::DirectOp::NeonOn : A::DirectOp::NeonOff);
    return true;
}

void Gta6Game::SetDriftMode(bool on) {
    // Asked every frame while on; the game's thread gives the grip back once it isn't.
    if (on) actions_.KeepDirect(A::kHoldDrift);
}

void Gta6Game::SetOneHitKill(bool on) {
    if (on) oneHitAt_ = GetTickCount64();
}

void Gta6Game::ReadGameData() {
    std::string line;
    // outfits.txt: "hash | Jason, Lucia or Anyone | Name".
    std::ifstream outfits(dataFolder_ / "outfits.txt");
    static const char* const kWho[] = {"Jason", "Lucia", "Anyone"};
    while (std::getline(outfits, line)) {
        if (line.empty() || line[0] == '#') continue;
        const auto bar = line.find('|'), bar2 = line.find('|', bar == std::string::npos ? 0 : bar + 1);
        if (bar == std::string::npos || bar2 == std::string::npos) continue;
        const auto trim = [](std::string text) {
            const auto first = text.find_first_not_of(" \t\r");
            if (first == std::string::npos) return std::string();
            return text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
        };
        const std::string hash = trim(line.substr(0, bar)), who = trim(line.substr(bar + 1, bar2 - bar - 1));
        Outfit o;
        o.name = trim(line.substr(bar2 + 1));
        if (hash.empty() || hash.size() > 8 || hash.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos ||
            o.name.empty() || o.name.size() > 80) {
            continue;
        }
        o.hash = static_cast<std::uint32_t>(std::stoul(hash, nullptr, 16));
        for (std::size_t i = 0; i < std::size(kWho); ++i) {
            if (who == kWho[i]) outfits_[i].push_back(std::move(o));
        }
    }
    log::Write("Game data: " + std::to_string(outfits_[0].size()) + " + " +
               std::to_string(outfits_[1].size()) + " + " + std::to_string(outfits_[2].size()) + " outfits");
}

void Gta6Game::KeepPhysique() {
    // Set once a change is picked, and again for a new character; never while a save loads.
    const int pick = std::clamp(Pick("Body and clothes/Physique"), 0, static_cast<int>(std::size(kBuilds)) - 1);
    actions_.SetPhysique(inPlay_ && pick > 0, kBuilds[pick].fat, kBuilds[pick].muscle);
}

void Gta6Game::KeepDirectOptions() {
    // The player's damage: One-hit kill, or the multiplier picked.
    static constexpr float kMultipliers[] = {1.0f, 2.0f, 5.0f, 10.0f, 25.0f};
    const bool oneHit = oneHitAt_ != 0 && GetTickCount64() - oneHitAt_ < 750;
    const int pick = std::clamp(Pick("Weapons/Damage multiplier"), 0, 4);
    if (oneHit) {
        actions_.KeepDirect(A::kHoldDamage, 100.0f);
    } else if (pick > 0) {
        actions_.KeepDirect(A::kHoldDamage, kMultipliers[pick]);
    }
    // The player's size, set every frame while it isn't normal.
    static constexpr float kSizes[] = {1.0f, 0.4f, 0.7f, 1.5f, 2.5f};
    const int size = std::clamp(Pick("Player/Size"), 0, 4);
    if (kSizeWorks && size > 0) actions_.KeepDirect(A::kHoldScale, kSizes[size]);
}

// ---------- Criminal profile ----------

namespace {
constexpr const char* kProfileFile = "criminal-profile.ini";
std::string StatValueText(const GameActions::Stat& stat, float value) {
    char text[48];
    if (stat.isFloat) {
        std::snprintf(text, sizeof(text), "%.2f", value);
    } else {
        std::snprintf(text, sizeof(text), "%.0f", value);
    }
    return text;
}
bool SameStat(const GameActions::Stat& a, const GameActions::Stat& b) {
    return a.base == b.base && a.perm == b.perm && a.prefix == b.prefix;
}
}  // namespace

void Gta6Game::LoadProfile() {
    // Lines of "freeze base perm prefix float value", hashes in hex.
    std::ifstream file(dataFolder_ / kProfileFile);
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream words(line);
        std::string word;
        ProfileStat p;
        int isFloat = 0;
        if (!(words >> word) || word != "freeze") continue;
        if (!(words >> std::hex >> p.stat.base >> p.stat.perm >> p.stat.prefix >> std::dec >> isFloat >> p.frozenValue)) continue;
        if (!std::isfinite(p.frozenValue)) continue;
        // 1.0.0 also froze stats it only guessed were about crime: dropped.
        if (!GameActions::IsCrimeStat(p.stat.base, p.stat.perm)) continue;
        p.stat.isFloat = isFloat != 0;
        p.frozen = true;
        p.known = false;
        profile_.push_back(p);
    }
}

void Gta6Game::SaveProfile() const {
    std::ofstream file(dataFolder_ / kProfileFile, std::ios::trunc);
    file << "# ViceX: the criminal profile's frozen values (kept at these while ViceX runs)\n";
    char line[128];
    for (const auto& p : profile_) {
        if (!p.frozen) continue;
        std::snprintf(line, sizeof(line), "freeze %08x %08x %08x %d %.3f\n", p.stat.base, p.stat.perm, p.stat.prefix,
                      p.stat.isFloat ? 1 : 0, p.frozenValue);
        file << line;
    }
}

void Gta6Game::KeepProfile() {
    if (!Have(need::kStats)) return;
    const unsigned long long now = GetTickCount64();
    // Read again: when asked, while it's on screen (every 15 s: each read walks
    // the game's whole stats map on its own thread), and until the stats of a
    // frozen value are found (every 10 s).
    // A frozen stat this game doesn't have (another save's, say) is looked for
    // three times, not forever: each look walks the whole map.
    bool frozenUnknown = false;
    for (const auto& p : profile_) frozenUnknown = frozenUnknown || (p.frozen && !p.known);
    frozenUnknown = frozenUnknown && unknownScans_ < 3;
    const bool shown = Asked("Criminal profile/Show profile");
    if (profileAsked_ || (shown && now - profileReadAt_ > 15000) || (frozenUnknown && now - profileReadAt_ > 10000)) {
        if (frozenUnknown && !profileAsked_ && !shown) ++unknownScans_;
        profileAsked_ = false;
        profileReadAt_ = now;
        actions_.ScanStats();
    }
    std::vector<GameActions::Stat> read;
    if (actions_.TakeStats(read)) {
        for (const auto& stat : read) {
            auto it = std::find_if(profile_.begin(), profile_.end(),
                                   [&](const ProfileStat& p) { return SameStat(p.stat, stat); });
            if (it == profile_.end()) {
                ProfileStat p;
                p.stat = stat;
                p.first = stat.value;
                p.known = true;
                profile_.push_back(p);
            } else {
                if (!it->known) it->first = stat.value;
                const bool frozen = it->frozen;
                const float kept = it->frozenValue;
                it->stat = stat;
                it->known = true;
                it->frozen = frozen;
                it->frozenValue = kept;
            }
        }
        // The ones the game has, by name.
        std::stable_sort(profile_.begin(), profile_.end(), [](const ProfileStat& a, const ProfileStat& b) {
            if (a.known != b.known) return a.known;
            return a.stat.name < b.stat.name;
        });
        if (freezeRecord_) {
            for (auto& p : profile_) {
                if (!p.known || p.frozen) continue;
                p.frozen = true;
                p.frozenValue = p.stat.value;
            }
            SaveProfile();
        }
        if (!toldProfile_) {
            toldProfile_ = true;
            log::Write("Criminal profile: " + std::to_string(read.size()) + " values read from the game's stats");
        }
    }
    std::vector<GameActions::Stat> all;
    bool faulted = false;
    if (actions_.TakeAllStats(all, faulted)) notices_.push_back(SaveAllStats(all, faulted));
    // Frozen values written back 2 s after the last round was done. (Every 2 s
    // whatever was still waiting, as before, queued 1,696 stats every 2 s at
    // 12 a frame: the queue only grew. The game's thread now writes a stat only
    // when the game changed it.)
    if (pendingStats_.empty() && now - frozenWrittenAt_ > 2000) {
        frozenWrittenAt_ = now;
        for (const auto& p : profile_) {
            if (!p.frozen || !p.known) continue;
            GameActions::Stat stat = p.stat;
            stat.value = p.frozenValue;
            pendingStats_.push_back(stat);
        }
    }
    // A few a frame: the game's thread takes a limited number of requests at a time.
    if (!pendingStats_.empty()) {
        const std::size_t count = std::min<std::size_t>(pendingStats_.size(), 12);
        actions_.SetStats(std::vector<GameActions::Stat>(pendingStats_.begin(), pendingStats_.begin() + count));
        pendingStats_.erase(pendingStats_.begin(), pendingStats_.begin() + count);
        if (pendingStats_.empty()) frozenWrittenAt_ = now;
    }
}

std::string Gta6Game::SaveAllStats(const std::vector<GameActions::Stat>& stats, bool faulted) const {
    // A new file each time (stats-dump-1.txt, -2...), so two can be compared.
    std::error_code error;
    std::filesystem::path path;
    int number = 1;
    for (; number < 1000; ++number) {
        path = dataFolder_ / ("stats-dump-" + std::to_string(number) + ".txt");
        if (!std::filesystem::exists(path, error)) break;
    }
    std::ofstream file(path, std::ios::trunc);
    if (!file) return "Couldn't write the stats file";
    static const char* const kKinds[] = {"?", "whole", "decimal", "?", "yes/no", "whole", "whole", "whole"};
    const auto line = [&](const GameActions::Stat& stat) {
        char text[320];
        const char* kind = stat.type >= 0 && stat.type < 8 ? kKinds[stat.type] : "?";
        const std::string who = stat.scope >= 0 ? "P" + std::to_string(stat.scope) : "-";
        std::snprintf(text, sizeof(text), "%s\t%g\t%s (%d)\t%s\t%08X %08X %08X\n", stat.name.c_str(), stat.value, kind,
                      stat.type, who.c_str(), stat.base, stat.perm, stat.prefix);
        file << text;
    };
    file << "# ViceX " << kVersion << ": every stat the game keeps (" << stats.size() << ")"
         << (faulted ? ", stopped partway by an error" : "") << ".\n"
         << "# Each line: name, value, kind, character (P0-P4: the game's active ones), then the ids (base perm prefix).\n";
    // First the ones whose name hints at a level or a profile.
    file << "\n# ---- Names with profile, tier, level, rank, status, reputation or notoriety\n";
    for (const auto& stat : stats) {
        std::string lower = stat.name;
        for (char& c : lower) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        for (const char* word : {"profile", "tier", "level", "rank", "status", "reput", "notori", "archetype"}) {
            if (lower.find(word) != std::string::npos) {
                line(stat);
                break;
            }
        }
    }
    file << "\n# ---- All\n";
    for (const auto& stat : stats) line(stat);
    if (!file) return "Couldn't write the stats file";
    log::Write("Saved " + std::to_string(stats.size()) + " stats to " + path.filename().string());
    return "Saved " + std::to_string(stats.size()) + " stats to vicex\\" + path.filename().string();
}

void Gta6Game::KeepTemper() {
    if (!actions_.CanTemper()) return;
    GameActions::Temper read;
    if (actions_.TakeTemper(read)) temper_ = read;
    const unsigned long long now = GetTickCount64();
    const bool keep = Asked("Criminal profile/Keep level");
    // Kept: the level picked, or else the one it's at when Keep level goes on.
    if (!keep) {
        keepLevel_ = -1;
    } else if (keepLevel_ < 0) {
        if (pickedLevel_ >= 0) {
            keepLevel_ = pickedLevel_;
        } else if (temper_.read) {
            keepLevel_ = temper::Shown(temper_.level, temper_.condition);
            if (keepLevel_ < 0) keepLevel_ = temper::OfValue(temper_.value);
        }
        if (keepLevel_ >= 0) temperChanged_ = true;
    }
    // The game moves it on crimes and drifts it back: set again every 0.5 s
    // when it's off the level. Otherwise read while it's asked for.
    if (keepLevel_ >= 0) {
        if (now - temperAt_ < 500) return;
        temperAt_ = now;
        actions_.Temperament(GameActions::TemperOp::Keep, keepLevel_);
        return;
    }
    const bool shown = Asked("Criminal profile/Show profile");
    if ((keep || shown) && now - temperAt_ > (keep ? 500u : 2000u)) {
        temperAt_ = now;
        actions_.Temperament(GameActions::TemperOp::Read);
    }
}

void Gta6Game::WriteStat(ProfileStat& p, float value) {
    p.stat.value = value;
    if (p.frozen) p.frozenValue = value;
    pendingStats_.push_back(p.stat);
}

void Gta6Game::FreezeRecord(bool on) {
    if (on == freezeRecord_) return;
    freezeRecord_ = on;
    // On: each crime stat kept at what it is now (the ones not read yet as
    // they're read, in KeepProfile). Off: none kept.
    if (on) profileAsked_ = true;
    for (auto& p : profile_) {
        if (on && !p.known) continue;
        p.frozen = on;
        p.frozenValue = p.stat.value;
    }
    SaveProfile();
}

std::string Gta6Game::UseWardrobe(const std::string& key, int value) {
    if (key == "Wardrobe/Clothes type") {
        wardrobeKind_ = std::clamp(value, 0, GameActions::kWardrobeKindCount - 1);
        wardrobePieces_.clear();
        actions_.WardrobeList(wardrobeKind_);
        changedChoices_.push_back({"Wardrobe/Pieces", {lang::Tr("Listing...")}});
        return {};
    }
    if (key == "Wardrobe/Pieces") {
        if (value < 0 || static_cast<std::size_t>(value) >= wardrobePieces_.size()) {
            actions_.WardrobeList(wardrobeKind_);
            return "Wardrobe: listing the pieces, try again in a moment";
        }
        actions_.WardrobeWear(wardrobePieces_[static_cast<std::size_t>(value)].item);
        return "Wardrobe: loading the piece";
    }
    if (key == "Wardrobe/Wearing now") {
        if (value < 0 || static_cast<std::size_t>(value) >= wardrobeWorn_.size()) {
            actions_.WardrobeWorn();
            return "Wardrobe: reading what you wear, try again in a moment";
        }
        actions_.WardrobeTakeOff(wardrobeWorn_[static_cast<std::size_t>(value)].item);
        return "Wardrobe: piece taken off";
    }
    return {};
}

bool Gta6Game::ChangedChoices(std::string& key, std::vector<std::string>& choices) {
    TakeAnswers();
    int kind = 0;
    std::vector<GameActions::NamedPiece> items;
    if (actions_.TakeWardrobeList(kind, items) && (kind < 0 || kind == wardrobeKind_)) {
        std::vector<std::string> labels;
        wardrobePieces_.clear();
        if (kind < 0) {
            labels.push_back(lang::Tr("Load a game first"));
        } else if (items.empty()) {
            labels.push_back(lang::Tr("None for your character"));
        } else {
            for (std::size_t i = 0; i < items.size(); ++i) {
                labels.push_back(items[i].name.empty() ? PieceLabel(std::to_string(i + 1), items[i].item) : items[i].name);
            }
            wardrobePieces_ = std::move(items);
        }
        changedChoices_.push_back({"Wardrobe/Pieces", std::move(labels)});
    }
    std::vector<GameActions::NamedPiece> worn;
    if (actions_.TakeWardrobeWorn(worn)) {
        std::vector<std::string> labels;
        for (const auto& w : worn) {
            const bool known = w.kind >= 0 && w.kind < GameActions::kWardrobeKindCount;
            const std::string kindName = known ? lang::Tr(GameActions::kWardrobeKinds[w.kind].label) : std::string("?");
            labels.push_back(w.name.empty() ? PieceLabel(kindName, w.item) : kindName + ": " + w.name);
        }
        if (labels.empty()) labels.push_back(lang::Tr("Nothing from the catalog"));
        wardrobeWorn_ = std::move(worn);
        changedChoices_.push_back({"Wardrobe/Wearing now", std::move(labels)});
    }
    if (changedChoices_.empty()) return false;
    key = std::move(changedChoices_.front().first);
    choices = std::move(changedChoices_.front().second);
    changedChoices_.erase(changedChoices_.begin());
    return true;
}

bool Gta6Game::TakeNotice(std::string& text) {
    if (notices_.empty()) return false;
    text = notices_.front();
    notices_.erase(notices_.begin());
    return true;
}

std::string Gta6Game::UseProfileOption(const std::string& key) {
    int count = 0;
    for (auto& p : profile_) count += p.known ? 1 : 0;
    if (count == 0) {
        profileAsked_ = true;
        return "Reading your criminal profile, try again in a moment";
    }
    if (key == "Criminal profile/Clear criminal record") {
        // Counts of crimes only: not yes/no stats, nor honor (not a record).
        for (auto& p : profile_) {
            if (!p.known || p.stat.type == 4 || p.stat.name.find("Honor") != std::string::npos) continue;
            WriteStat(p, 0.0f);
        }
        SaveProfile();
        return "Criminal record cleared";
    }
    if (key == "Criminal profile/Undo changes") {
        for (auto& p : profile_) {
            if (!p.known) continue;
            p.frozen = false;
            WriteStat(p, p.first);
        }
        SaveProfile();
        return "Every crime stat back to what ViceX first read";
    }
    return {};
}

void Gta6Game::DrawProfile() {
    if (!Asked("Criminal profile/Show profile")) return;
    constexpr float kLine = 0.024f, kTop = 0.16f;
    // Laid out for 16:9 and kept that wide against the screen's height (text is sized by it).
    const float wide = std::clamp((16.0f / 9.0f) / std::max(0.5f, overlay_.AspectRatio()), 0.3f, 2.5f);
    const float kWidth = std::min(0.285f * wide, 0.95f);
    const float kX = 1.0f - 0.012f - kWidth;
    constexpr std::size_t kMost = 24;
    std::vector<std::pair<std::string, bool>> lines;
    lines.emplace_back(lang::Tr("Criminal profile"), false);
    if (temper_.read) {
        const int level = temper::Shown(temper_.level, temper_.condition);
        lines.emplace_back(lang::Tr("Level") + ": " + lang::Tr(level >= 0 ? temper::kNames[level] : "No record") +
                               (keepLevel_ >= 0 ? "  [" + lang::Tr("kept") + "]" : std::string()),
                           true);
    }
    std::size_t shown = 0, known = 0;
    for (const auto& p : profile_) {
        if (!p.known) continue;
        ++known;
        if (shown >= kMost) continue;
        ++shown;
        lines.emplace_back(p.stat.name + ": " + StatValueText(p.stat, p.frozen ? p.frozenValue : p.stat.value) +
                               (p.frozen ? "  [" + lang::Tr("frozen") + "]" : std::string()),
                           false);
    }
    if (known == 0) lines.emplace_back(lang::Tr(Have(need::kStats) ? "Reading..." : "Not available in this game"), false);
    if (known > shown) {
        lines.emplace_back(lang::Tr("+" + std::to_string(known - shown) + " more"), false);
    }
    overlay_.Box(kX - 0.006f, kTop - 0.006f, kWidth, static_cast<float>(lines.size()) * kLine + 0.012f,
                 brand::kBackground);
    for (std::size_t i = 0; i < lines.size(); ++i) {
        const brand::Rgba color = i == 0 ? brand::kAccent : lines[i].second ? brand::kFavorites : brand::kText;
        overlay_.Label(lines[i].first, kX, kTop + static_cast<float>(i) * kLine, 0.24f, color, TextAlign::Left,
                       kX + kWidth - 0.012f);
    }
}

// ---------- Screen ----------

void Gta6Game::Trace(const std::string& what) {
    log::Write(what);
    TraceTrust(what);
}

void Gta6Game::TrackPlay() {
    if (!actions_.SeesPlayer()) {
        inPlay_ = true;
        return;
    }
    const unsigned long long now = GetTickCount64();
    if (actions_.PlayerPed() != 0) {
        pedSeenAt_ = now;
        if (pedSince_ == 0) pedSince_ = now;
        if (!inPlay_ && now - pedSince_ >= 10000) {
            inPlay_ = true;
            log::Write("In play: the options left on apply again");
        }
    } else if (now - pedSeenAt_ > 3000) {
        if (inPlay_) log::Write("Loading: the options left on wait until the game is playing");
        pedSince_ = 0;
        inPlay_ = false;
    }
}

void Gta6Game::BeginFrame() {
    overlay_.Begin();
    padHold_.BeginFrame();
    TrackPlay();
    KeepPhysique();
    KeepClock();
    std::vector<std::string> lines;
    actions_.TakeLog(lines);
    for (const auto& line : lines) {
        log::Write(line);
        // What Make it mine ended with, on screen too: it's done on the game's thread, after the menu's notice.
        static const std::string kOwn = "Make it mine: ";
        if (line.rfind(kOwn, 0) == 0) notices_.push_back(line.substr(kOwn.size()));
        // And what the missions, the autopilot, boarding and the sea ended with.
        for (const char* told : {"Mission: ", "Autopilot: ", "Into the nearest vehicle: none", "Sea level: the water",
                                 "Outfit: that", "Outfit: the game", "Outfit: your", "Livery: ", "Extras: this",
                                 "Extras: you", "Delete all spawned: ", "Spawn: the previous", "Police siren: on", "Police siren: off", "Police siren: this",
                                 "Police siren: only", "Police siren: some", "Police siren: get", "Clear heat: done", "Clear heat: no", "Clear identification: done",
                                 "Clear identification: no", "Police records: already", "Set cash: ", "Set bank money: ", "Remove all ammo: done", "Remove all ammo: no", "Recruit: ", "Attack: ", "Bodyguard: ready", "Bodyguard: nobody came", "Bodyguard: wait",
                                 "Bodyguards: dismissed", "Give all weapons: the player", "Give all weapons: the game",
                                 "Give all weapons: a call", "Give all weapons: every", "Clear area: the", "Paint: the game didn't",
                                 // Add bank money's failures (its success is the menu's own notice).
                                 "Bank money: no", "Bank money: the", "Bank money: this", "Bank money: couldn't",
                                 "Add cash: the", "Add cash: this", "Add cash: no", "Wardrobe: ",
                                 "Person: they", "Person: aim", "Person: picked", "Person: the story", "Person: nobody came", "Person: the game",
                                 "Object: ", "Play as: ", "Items: ", "Parts: ", "Saved vehicle: ", "Free camera: ",
                                 "Ground slam: ", "Ejector seat: ", "Animation: ", "Swap character: ", "Training: wait",
                                 "Training: the", "Training: set", "Training: not", "Saved weapons: the", "Back where you fell"}) {
            if (line.rfind(told, 0) == 0) notices_.push_back(line);
        }
    }
    if (clearAskedAt_ != 0 && GetTickCount64() - clearAskedAt_ > 1000) {
        actions_.KeepWantedAt(-1);
        clearAskedAt_ = 0;
    }
    if (actions_.CanPlayerVehicle()) TrackSpeed();
    if (frozenWanted_ >= 0 && !Asked("Police/Freeze wanted level")) {
        actions_.KeepWantedAt(-1);
        frozenWanted_ = -1;
    }
    if (inPlay_) {
        KeepProofs();
        KeepNearby();
        KeepWorld();
        KeepTuning();
        KeepDirectOptions();
        KeepProfile();
        KeepTemper();
        KeepRiotOnYou();
        FlushRelations();
    }
    StepFun();
    StepTrust();
    StepPictures();
    ReleaseLapsed();
    RunCommandFile();
    // Under the menu, which is drawn after.
    if (Asked("Camera and HUD/Cinematic bars")) {
        overlay_.Box(0.0f, 0.0f, 1.0f, 0.1f, {0, 0, 0, 255});
        overlay_.Box(0.0f, 0.9f, 1.0f, 0.1f, {0, 0, 0, 255});
    }
    clean_ = Asked("Camera and HUD/Clean screen") && GetTickCount64() - menuOpenAt_ > 250;
    clean_ = clean_ || hidden_;  // while a picture is taken
    if (clean_) return;
    DrawEsp();
    DrawEspArrows();
    DrawCrosshair();
    DrawWaypointMark();
    DrawMonitors();
    DrawProfile();
    DrawFun();
}

float Gta6Game::AspectRatio() { return overlay_.AspectRatio(); }

void Gta6Game::DrawBox(float x, float y, float width, float height, brand::Rgba color) {
    if (clean_) return;
    overlay_.Box(x, y, width, height, color);
}

void Gta6Game::DrawLabel(const std::string& text, float x, float y, float scale, brand::Rgba color, TextAlign align,
                         float rightEdge) {
    if (clean_) return;
    overlay_.Label(text, x, y, scale, color, align, rightEdge);
}

float Gta6Game::MeasureLabel(const std::string& text, float scale) { return overlay_.Measure(text, scale); }

void Gta6Game::DrawIcon(Icon icon, float x, float y, float width, float height, brand::Rgba color) {
    const auto index = static_cast<std::size_t>(icon);
    if (clean_ || index >= icons_.size()) return;
    // Rounded-box corners meet boxes, so they line up with whole pixels too.
    const bool corner = icon >= Icon::CornerTopLeft && icon <= Icon::CornerBottomRight;
    overlay_.Image(icons_[index], x, y, width, height, color, corner);
}

bool Gta6Game::DrawHeaderImage(Header header, float x, float y, float width, float height, brand::Rgba tint) {
    const int image = headers_[static_cast<std::size_t>(header)];
    if (image < 0) return false;
    if (clean_) return true;
    overlay_.Image(image, x, y, width, height, tint, false);
    return true;
}

bool Gta6Game::HasIcon(Icon icon) {
    const auto index = static_cast<std::size_t>(icon);
    return index < icons_.size() && icons_[index] >= 0;
}

bool Gta6Game::RequestText(const std::string& title, std::string& text) {
    // The box belongs over the game: with no game window (tests, previews) there's nothing to ask over.
    if (overlay_.GameWindow() == nullptr) return false;
    // The menu is hidden while the box is open.
    overlay_.Begin();
    overlay_.Present(false);
    std::wstring typed = Widen(text);
    const bool accepted = AskForText(overlay_.GameWindow(), Widen(lang::Tr(title)), typed, stop_);
    textInputUsed_ = true;
    if (accepted) text = Narrow(typed);
    return accepted;
}

// ---------- World ----------

void Gta6Game::SetTime(int hour, int minute) {
    if (!clock_.Located()) return;
    if (!clock_.Running()) {
        if (!toldNotRunning_) log::Write("Time: the game's clock starts with the story; load the story first");
        toldNotRunning_ = true;
        return;
    }
    clock_.Set(hour, minute);
    wantedHour_ = hour;
    wantedMinute_ = minute;
    checksLeft_ = 30;  // half a second
}

void Gta6Game::FreezeTime(bool on) {
    if (!clock_.Located()) return;
    if (on) {
        if (!frozen_) pausedBefore_ = clock_.Paused();
        frozen_ = true;
        clock_.SetPaused(true);
    } else if (frozen_) {
        frozen_ = false;
        clock_.SetPaused(pausedBefore_);
    }
}

void Gta6Game::KeepClock() {
    if (!clock_.Located()) return;
    // A story starting (or a mission) clears the pause: put it back.
    if (frozen_ && !clock_.Paused()) clock_.SetPaused(true);
    // The game reads the hour and minute, works out the seconds and writes
    // all three back every frame; a time set between its read and its write
    // is lost, so look again for a few frames. A minute lasts seconds, so the
    // clock only moves on by one meanwhile.
    if (checksLeft_ > 0) {
        --checksLeft_;
        int hour = 0, minute = 0;
        if (clock_.Read(hour, minute) && (hour != wantedHour_ || minute < wantedMinute_ || minute > wantedMinute_ + 1)) {
            clock_.Set(wantedHour_, wantedMinute_);
        }
    }
}

// ---------- Settings ----------

namespace {
// "profile-1.ini" and the like: letters, digits, '-', '_' and one ".ini", so a
// name can't leave vicex\profiles.
bool PlainProfileName(const std::string& name) {
    if (name.size() < 5 || name.size() > 64 || name.compare(name.size() - 4, 4, ".ini") != 0) return false;
    for (std::size_t i = 0; i + 4 < name.size(); ++i) {
        const char c = name[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '-' || c == '_')) return false;
    }
    return true;
}
}  // namespace

bool Gta6Game::ReadProfileFile(const std::string& name, std::string& text) {
    if (dataFolder_.empty() || !PlainProfileName(name)) return false;
    const auto file = dataFolder_ / "profiles" / name;
    std::error_code error;
    const auto size = std::filesystem::file_size(file, error);
    if (error || size > 256 * 1024) return false;
    std::ifstream in(file, std::ios::binary);
    if (!in) return false;
    text.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    return true;
}

bool Gta6Game::WriteProfileFile(const std::string& name, const std::string& text) {
    if (dataFolder_.empty() || !PlainProfileName(name)) return false;
    std::error_code error;
    std::filesystem::create_directories(dataFolder_ / "profiles", error);
    std::ofstream out(dataFolder_ / "profiles" / name, std::ios::binary | std::ios::trunc);
    out << text;
    out.close();
    const bool ok = static_cast<bool>(out);
    log::Write(ok ? "Profile written: profiles\\" + name : "Couldn't write profiles\\" + name);
    return ok;
}

std::string Gta6Game::LoadSettings() {
    if (!backedUp_) {
        // The settings as they were when ViceX started, in case a change goes wrong.
        backedUp_ = true;
        std::error_code error;
        if (std::filesystem::exists(dataFolder_ / "settings.ini", error)) {
            std::filesystem::copy_file(dataFolder_ / "settings.ini", dataFolder_ / "settings.ini.bak",
                                       std::filesystem::copy_options::overwrite_existing, error);
        }
    }
    std::ifstream file(dataFolder_ / "settings.ini", std::ios::binary);
    if (!file) return {};
    return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}

void Gta6Game::SaveSettings(const std::string& text) {
    if (dataFolder_.empty()) return;
    std::error_code error;
    std::filesystem::create_directories(dataFolder_, error);
    // A temporary file first, so a crash mid-save can't leave a broken settings.ini.
    const auto target = dataFolder_ / "settings.ini";
    const auto temporary = dataFolder_ / "settings.ini.tmp";
    {
        std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
        file << text;
        if (!file) {
            log::Write("Couldn't write settings.ini.tmp");
            return;
        }
    }
    std::filesystem::rename(temporary, target, error);
    if (error) log::Write("Couldn't replace settings.ini: " + error.message());
}

}  // namespace vicex::gta6
