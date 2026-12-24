// The game's own things ViceX lists or names: weather, weapon sets, groups of
// people. Nothing here depends on Windows: src/pengvin uses it too.
#pragma once

#include <cstdint>
#include <cstdlib>
#include <string>
#include <utility>
#include <vector>

#include "core/IGame.h"
#include "gta6/GameNames.h"

namespace vicex::gta6 {

// Relationship groups (joaat of their names; the unnamed ones are as the
// game's scripts pass them, from scripthook-vi's trainer data).
inline constexpr std::uint32_t kPlayerGroup = 0x6F0783F5;    // PLAYER
inline constexpr std::uint32_t kCriminalGroup = 0xB94FC338;  // CRIMINAL
inline constexpr std::uint32_t kMilitaryGroup = 0xAD7B8C13;  // military
inline constexpr std::uint32_t kOtherGroups[] = {0xA448EF1C, 0x4BAD542C, 0x7D0B139E, 0x7BA5D029, 0xCC7D7358, 0x471C5F65};
// SET_RELATIONSHIP_BETWEEN_GROUPS: 1 respect, 3 neutral, 5 hate.
inline constexpr int kRelations[] = {1, 3, 5};
// fists_or_knife: the weapon collection that leaves only fists (or a knife).
inline constexpr std::uint32_t kFistsCollection = 0x9D5558E1;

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
inline constexpr Loadout kLoadouts[] = {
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
inline constexpr const char* kLoadoutType = "LoadOut";
// Ammunition types, by name (SET_PED_AMMO_BY_TYPE raises one, up to what the
// player can carry; it never lowers it).
inline constexpr const char* kAmmoTypes[] = {"AMMO_PISTOL", "AMMO_REVOLVER", "AMMO_SMG",  "AMMO_RIFLE",
                                      "AMMO_SHOTGUN", "AMMO_SNIPER", "AMMO_MG", "AMMO_MOLOTOV"};

// CLEAR_AREA's flags that clear people and vehicles (0 clears nothing).
inline constexpr std::uint64_t kClearAreaFlags = 0x0B5C0583;

// Player/<proof>: the bit SET_ENTITY_PROOFS takes for it (as in RDR2's natives).
inline constexpr std::pair<const char*, std::uint32_t> kProofs[] = {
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
inline constexpr const char* kRainModules[] = {nullptr, "w_mod_precip_0", "w_mod_precip_40_rain", "w_mod_precip_100_heavyrain"};
// World/Wind, by the index picked; a negative value gives it back to the weather.
inline constexpr float kWindSpeeds[] = {-1.0f, 0.0f, 5.0f, 12.0f};

// World/Atmosphere: weather, rain, wind and lightning together.
struct Atmosphere {
    const char* id;
    const char* label;
    const char* weather;
    float rain;
    float wind;
    bool lightning;
};
inline constexpr Atmosphere kScenes[] = {
    {"storm", "Tropical storm", "AM_Tropical_Storm", 1.0f, 12.0f, true},
    {"hurricane", "Hurricane", "AM_Hurricane", 1.0f, 30.0f, true},
    {"heat", "Heat wave", "AM_HighPressure", 0.0f, 0.0f, false},
    {"fog", "Foggy calm", "AM_VeryFoggy", 0.0f, 0.5f, false},
    {"drizzle", "Grey drizzle", "AM_Drizzle", 0.25f, 3.0f, false},
};

// The weather types ViceX offers: Leonida's own (the game's weather.xml,
// "americas" set, build 1.0.2.1, as rage.tools lists it). Each name's joaat is
// the hash the game's scripts pass (AM_Clear is 0xCF3A0F21, AM_Hurricane
// 0x03653F47...). A weather the game lacks does nothing and says so in the log.
inline const std::vector<Choice> kWeathers{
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
inline std::uint32_t WeatherHash(const std::string& id) {
    if (id.rfind("0x", 0) == 0) return static_cast<std::uint32_t>(std::strtoul(id.c_str(), nullptr, 16));
    return Joaat(id);
}

}  // namespace vicex::gta6
