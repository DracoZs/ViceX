// What ViceX asks of GTA VI's own code, run on the game's own thread.
//
// The game has a cheat system of its own. Once a frame, a step of its update
// calls the function that reads typed cheats, and a typed cheat is handed to
// the game's deferred call, which runs it where the game can safely change
// its world. ViceX turns that one call into a call of its own: it calls the
// cheat function as before, then, when the menu has asked for something,
// hands the same deferred call a function of ViceX's. That function calls the
// game's own functions (wanted level, weather, its health cheat, its vehicle
// spawn) and its script commands ("natives"), always on the game's thread.
//
// Every place is found by a short pattern of the game's code bytes, never by
// an address, and each must be in the code exactly once. The natives are found
// by the shape of their handlers: each checks its argument count first and,
// on a bad one, stores its own 64-bit hash.
//
// The places, the call context of a native and the form of a model's key were
// first documented by the mandy project (Leonida, GPL-3.0), after
// kylepelham/El1xr's findings; the native hashes are those of
// modpapi/scripthook-vi's native database (CC BY 4.0). docs/PORTING.md has
// the details. ViceX's code here is its own.
#pragma once

#include <windows.h>

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "gta6/GameDirect.h"
#include "gta6/GameMemory.h"
#include "gta6/ViceHookBridge.h"

namespace vicex::gta6 {

// What the game's code gives ViceX, each an offset in the image (or a number).
enum class Site : std::size_t {
    HookCall,       // the `call` of the cheat input function, in the update step
    CheatsUpdate,   // the cheat input function, once a frame
    Defer,          // the deferred call: (queue, closure)
    CheatDispatch,  // runs cheat *index
    CheatTable,     // sixteen cheat handlers
    PlayerPed,      // the global holding the player's ped
    WantedSet,      // (ped, level, bool, bool, bool); level 0 clears
    WantedGet,      // (entity id) -> wanted state or null
    WantedLevelAt,  // number: where the level is in the wanted state
    WeatherForce,   // (type index, flags)
    WeatherClear,   // ()
    Weather,        // the weather state; first u32 is the number of types
    WeatherTypes,   // global pointing at the types, 0x38 bytes each, name hash first
    PlayerVehicle,  // global holding the vehicle the player is in, null on foot
    NativeUnlock,   // releases the natives' lock once: (lock)
    Count,
};
constexpr std::size_t kSiteCount = static_cast<std::size_t>(Site::Count);

// Finds the sites in the game's code, piece by piece.
class SiteSearch {
public:
    SiteSearch();
    // The longest pattern: pieces must overlap by this much.
    std::size_t Overlap() const { return longest_; }
    // Looks for patterns starting in code[0, starts); code may run on past it.
    void Scan(const std::uint8_t* code, std::size_t size, std::size_t starts, std::uint32_t codeRva);
    // Works out each site from the places found exactly once.
    void Finish(std::uint32_t imageSize);
    std::uint32_t Get(Site site) const { return found_[static_cast<std::size_t>(site)]; }
    bool Has(std::initializer_list<Site> sites) const;
    const std::vector<std::string>& Missing() const { return missing_; }

private:
    struct Hit {
        int count = 0;
        std::uint32_t rva = 0;
        std::vector<std::uint8_t> bytes;
    };
    std::vector<std::vector<int>> patterns_;  // -1: any byte
    std::vector<Hit> hits_;
    std::array<std::uint32_t, kSiteCount> found_{};
    std::vector<std::string> missing_;
    std::size_t longest_ = 0;
};

// The script natives, by the hash each handler stores.
class NativeScan {
public:
    // functions: (begin, end) RVAs of the image's unwind table, sorted.
    explicit NativeScan(std::vector<std::pair<std::uint32_t, std::uint32_t>> functions);
    // Like SiteSearch::Scan; `read16` reads 16 bytes at an RVA, for an error
    // block outside this piece.
    template <typename Read16>
    void Scan(const std::uint8_t* code, std::size_t size, std::size_t starts, std::uint32_t codeRva, Read16 read16);
    void Finish();
    // The handler's RVA, or 0.
    std::uint32_t Find(std::uint64_t hash) const;
    std::size_t Size() const { return list_.size(); }
    const std::vector<std::pair<std::uint64_t, std::uint32_t>>& List() const { return list_; }

private:
    void Add(std::uint64_t hash, std::uint32_t checkRva);
    std::vector<std::pair<std::uint32_t, std::uint32_t>> functions_;
    std::vector<std::pair<std::uint64_t, std::uint32_t>> list_;
};

// The hash an error block stores: mov rax,[r]; mov r2,imm64; mov [rax],r2.
bool ErrorBlockHash(const std::uint8_t* block, std::uint64_t& hash);
// Where the js in the 10 bytes after a count check at code[at] goes, or -1.
std::int64_t ErrorBlockTarget(const std::uint8_t* code, std::size_t size, std::size_t at);

template <typename Read16>
void NativeScan::Scan(const std::uint8_t* code, std::size_t size, std::size_t starts, std::uint32_t codeRva,
                      Read16 read16) {
    for (std::size_t at = 0; at < starts && at + 4 <= size; ++at) {
        // cmp dword [rcx+10h], 0
        if (code[at] != 0x83 || code[at + 1] != 0x79 || code[at + 2] != 0x10 || code[at + 3] != 0x00) continue;
        const std::int64_t target = ErrorBlockTarget(code, size, at);
        if (target == INT64_MIN) continue;
        std::uint8_t block[16];
        if (target >= 0 && static_cast<std::size_t>(target) + 16 <= size) {
            for (int i = 0; i < 16; ++i) block[i] = code[target + i];
        } else if (!read16(static_cast<std::uint32_t>(codeRva + target), block)) {
            continue;
        }
        std::uint64_t hash = 0;
        if (ErrorBlockHash(block, hash)) Add(hash, codeRva + static_cast<std::uint32_t>(at));
    }
}

// The lock a native's handler takes first: the address of a `lea r,[rip+x]`
// in its first 64 bytes that a `call` follows within 12 bytes, or 0.
std::uintptr_t HandlerLock(const std::uint8_t* code, std::size_t size, std::uintptr_t address);

// Whether a native that just faulted touching `faultAddress` may be called
// again. A read or write near address 0 is the native given an object
// that's gone (a vehicle deleted, a person despawned): the call was wrong,
// not the native, so it stays usable, unless that happens a third time
// (counted in `missed`). Any other fault turns it off.
bool StillUsableAfterFault(std::vector<std::pair<std::uint64_t, int>>& missed, std::uint64_t hash,
                           std::uintptr_t faultAddress);

// A model's key: the low 64 bits of MurmurHash3_x64_128 (seed 0) of its
// lower-cased name.
std::uint64_t ModelKey(const std::string& name);
// The game's 32-bit name hash (Jenkins one-at-a-time, lower-cased).
std::uint32_t Joaat(const std::string& name);

// Native hashes (modpapi/scripthook-vi's database, build 1.0.2.1).
namespace native {
constexpr std::uint64_t kPlayerPedId = 0x6471F11FF69D8A77;
constexpr std::uint64_t kSetEntityInvincible = 0x3BD903475A3C78C9;
constexpr std::uint64_t kSetEntityCoords = 0xF9F5FD94F97BC258;
constexpr std::uint64_t kClearPlayerWantedLevel = 0x6D738559B1B46693;
constexpr std::uint64_t kGetEntityCoords = 0x6C660BB25792A0F9;
constexpr std::uint64_t kGetVehiclePedIsUsing = 0xE5D157829F6B52FE;
constexpr std::uint64_t kIsPedInAnyVehicle = 0xE2DA35F466854298;
constexpr std::uint64_t kGetClosestVehicle = 0xC9BAE7E4AD0BA2FC;
constexpr std::uint64_t kGetEntityModel = 0x6DEF2C9A2589560C;
constexpr std::uint64_t kGetPlayersLastVehicle = 0xF4F4E615D069188D;
constexpr std::uint64_t kSetPedIntoVehicle = 0x61E3F9C208A4F29D;
constexpr std::uint64_t kSetVehicleIsStolen = 0x200DA36593CD037E;
constexpr std::uint64_t kSetVehicleHasBeenOwnedByPlayer = 0x12C6863A44A5C057;
constexpr std::uint64_t kSetVehicleInfluencesWantedLevel = 0x02AFE25D3E7BD0BF;
constexpr std::uint64_t kCancelAllPoliceReports = 0x898F4E904B06F050;
constexpr std::uint64_t kIsWaypointActive = 0x3954A11BDFD4E440;
constexpr std::uint64_t kGetWaypointCoords = 0x3C0878C4D64CF2F8;
constexpr std::uint64_t kGetGroundZAndNormal = 0x9CE61954D5D63565;
constexpr std::uint64_t kFreezeEntityPosition = 0x294E68AB82610485;
constexpr std::uint64_t kIsPedJumping = 0xFF5F4068312543A6;
constexpr std::uint64_t kGetEntityForwardVector = 0xA44F6468DBED263F;
constexpr std::uint64_t kSetEntityVelocity = 0x91692E90E3664484;
constexpr std::uint64_t kGetGameplayCamRot = 0xA7D6A859FDAD2D4A;
constexpr std::uint64_t kGetEntityHeading = 0x91D0AAF83DCF226A;
constexpr std::uint64_t kGetPedNearbyPeds = 0x8173B594DC070A03;
constexpr std::uint64_t kGetPedNearbyVehicles = 0x05DEF27D30079634;
constexpr std::uint64_t kGetScreenCoordFromWorldCoord = 0x3374F13934AF2850;
constexpr std::uint64_t kGetEntityHealth = 0x158C3F087DC97878;
constexpr std::uint64_t kGetEntityMaxHealth = 0x92E8F3C3EA28A89F;
constexpr std::uint64_t kSetEntityHealth = 0x742054EA53D89812;
constexpr std::uint64_t kGetPedRelationshipGroupHash = 0x9D26A0FB82422FB7;
constexpr std::uint64_t kIsPedInCombat = 0x9959D871B7A60E03;
constexpr std::uint64_t kIsPedDeadOrDying = 0x7736AFC7CCE82124;
constexpr std::uint64_t kIsEntityDead = 0x18AFB44582A4E077;
constexpr std::uint64_t kExplodeVehicle = 0x13A896288A231261;
constexpr std::uint64_t kSetVehicleDoorsLocked = 0xF8A2AA2669087595;
constexpr std::uint64_t kAddExplosion = 0x6256DACF8290A709;
constexpr std::uint64_t kIsPedShooting = 0x32F80E5ECB9E97D7;
constexpr std::uint64_t kGetGameplayCamCoord = 0xF467A691A6ACDFDF;
constexpr std::uint64_t kStartShapeTestNow = 0x5CE1AA79C886F927;  // START_EXPENSIVE_SYNCHRONOUS_SHAPE_TEST_LOS_PROBE
constexpr std::uint64_t kGetShapeTestResult = 0xAEF704E212175383;
constexpr std::uint64_t kGetPedVital = 0x8A0D044446E8FB87;
constexpr std::uint64_t kGetPedVitalMax = 0x9B2B5774602469A3;
constexpr std::uint64_t kSetPedVital = 0xC3357AF4A6E5DEC9;
constexpr std::uint64_t kSecondPlayerPed = 0xDA47D31E9BE29968;
constexpr std::uint64_t kIsControlPressed = 0x6A8DA5B50C5DE432;
constexpr std::uint64_t kGetEntitySpeed = 0x5ACC207E04945AEF;
constexpr std::uint64_t kSetVehicleForwardSpeed = 0x60ED09180606D50B;
constexpr std::uint64_t kIsPedBeingArrested = 0xBA0129776F5F60C5;
constexpr std::uint64_t kResetPlayerArrestState = 0x3CE0E8AFED6E86CE;
constexpr std::uint64_t kClearPedTasks = 0xE9500D321E10C3ED;
constexpr std::uint64_t kGetOffsetInWorldCoords = 0x4F1ED7B7E7660CD7;  // GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS
constexpr std::uint64_t kSetEntityHeading = 0xBA3B9AE430D463F9;
constexpr std::uint64_t kSetVehicleOnGroundProperly = 0xFE1F80AD8D9CCCDA;
constexpr std::uint64_t kIsEntityInAir = 0xB68DFF497791C813;
constexpr std::uint64_t kIsPedFalling = 0x0E3B205C046D5EFD;
constexpr std::uint64_t kSetPedAccuracy = 0xE2B62149851047A3;
constexpr std::uint64_t kRemoveAllPedAmmo = 0x14344DEBE47C3F21;
constexpr std::uint64_t kSetPedMaxHealth = 0xB0CBE62C0A09C873;
constexpr std::uint64_t kGetPlayerIndex = 0x26A8372BB81C7A4F;
constexpr std::uint64_t kPlayerCharacterHash = 0x6BB683FC651CCE47;  // VI_GET_PLAYER_CHARACTER_HASH
constexpr std::uint64_t kDecorExistOn = 0xCB9B2320262E3240;
constexpr std::uint64_t kDecorGetInt = 0x889D0264BB249D8D;
constexpr std::uint64_t kDecorSetInt = 0xAD59F6F01770B280;
constexpr std::uint64_t kDecorSetBool = 0x64E3C88D01D91B9F;
constexpr std::uint64_t kSetEntityAsMissionEntity = 0xF7D1A79123E63D77;
constexpr std::uint64_t kSetEntityVisible = 0x37B27ED0E86B4B03;          // (entity, visible)
constexpr std::uint64_t kGiveWeaponCollectionToPed = 0x338DA2FB7665FB50;  // (ped, collection, "LoadOut")
constexpr std::uint64_t kDeleteVehicle = 0x73B58F071DF56F62;
// Unnamed in the database; what worldsmith's Make it mine calls:
constexpr std::uint64_t kVehicleRecord = 0xB06B500DCD937238;          // (vehicle, true) -> the game's record of it
constexpr std::uint64_t kCharacterVehicle = 0x65F45909812A5248;       // (character id, vehicle)
constexpr std::uint64_t kCharacterVehicleState = 0xC663AE0D5D968A80;  // (character id, 7, 8 or 9)
constexpr std::uint64_t kCharacterVehicleOn = 0x480014E54CD33903;     // (character id, true)
constexpr std::uint64_t kCreatePedAsync = 0x84FAC91ED5FE7B56;         // VI_CREATE_PED_ASYNC
constexpr std::uint64_t kGetIdOfThisThread = 0x9410969FAAADA3CB;
}  // namespace native

// Natives the command console and actions.txt never call: each closed the
// game when called plainly. VI_CREATE_PED_ASYNC needs the calling program's
// token and its task held until done (2026-12-11, larp 1.3.1, and the same
// fault on darner 2026-12-05); only Spawn person calls it, that way (DoPerson).
inline bool NeverCalled(std::uint64_t hash) { return hash == native::kCreatePedAsync; }

// Reads the game's memory; false when it can't (GameActionsDirect.cpp).
bool ReadGame(std::uintptr_t at, void* out, std::size_t size);

// After a fault inside a native: whether ViceX may release the natives' lock
// its `holder` (a thread id) has. Its own thread's, yes. Another live thread
// of the game's, never: that thread took it, and releasing it would break the
// game's lock. An id that's no thread of the game's (a host that doesn't
// give the game Windows' ids): yes, as before, or the game would freeze.
inline bool MayReleaseNativeLock(std::uint32_t holder, std::uint32_t self, bool holderIsAnotherThreadHere) {
    return holder == self || !holderIsAnotherThreadHere;
}

// The relationship group the game's police are in (joaat "cop").
constexpr std::uint32_t kCopGroup = 0xA49E591C;
// The controls the game's horn and jump are on (joaat "INPUT_VEH_HORN", "INPUT_JUMP").
constexpr std::uint32_t kHornControl = 0x63A0D258;
constexpr std::uint32_t kJumpControl = 0xD9D0E1C0;

// The script array a native like GET_PED_NEARBY_PEDS hands back: its count at
// +8, the size of one element at +0x10, the elements from +0x28 (the game's
// array append, build 1.0.2.1). Each element here is a 16-byte reference.
struct ScriptArrayLayout {
    static constexpr std::size_t kCount = 0x8;
    static constexpr std::size_t kStride = 0x10;
    static constexpr std::size_t kFirst = 0x28;
};

// Where a line from `from` along `dir` (a unit vector) meets a point the game
// wrote as three floats, packed (`floats`[0..2]) or a float a slot apart
// (`floats`[0], [2], [4]): the one that lies on the line, no further than
// `reach`, or false.
bool PointOnRay(const float from[3], const float dir[3], float reach, const float* floats, float out[3]);
// The way a camera looks: pitch and heading in degrees, as GET_GAMEPLAY_CAM_ROT gives them.
void CameraDirection(float pitchDegrees, float headingDegrees, float dir[3]);

class GameActions {
public:
    GameActions() = default;
    ~GameActions() { Remove(); }
    GameActions(const GameActions&) = delete;
    GameActions& operator=(const GameActions&) = delete;

    // Finds the sites and natives (ViceX's thread), then hooks the update.
    // Lines for the log go to `log`.
    bool Start(const GameImage& image, std::vector<std::string>& log);
    // Gives the update back to the game and waits for ViceX's work there to end.
    void Remove();
    bool Hooked() const { return stub_ != nullptr; }
    // Lines the game's thread left for the log (ViceX's thread).
    void TakeLog(std::vector<std::string>& out);

    bool CanWanted() const;
    bool CanHeal() const;
    bool CanWeather() const;
    bool CanSpawn() const;
    bool CanGod() const;
    bool CanTeleport() const;
    bool CanPlayerVehicle() const;
    // The game's own wallet and paint code, found where worldsmith calls it
    // (build 1.0.2.1; each place checked by its code bytes).
    bool CanCash() const { return Hooked() && cashOk_; }
    bool CanPaint() const { return Hooked() && paintOk_ && CanPlayerVehicle(); }
    bool CanRemoveTracker() const { return Hooked() && trackerOk_ && CanPlayerVehicle(); }
    // worldsmith's Make it mine: the save's record of a car, made with the
    // game's own inventory code.
    bool CanOwn() const { return Hooked() && ownOk_ && CanPlayerVehicle(); }
    // People, made by the game's own VI_CREATE_PED_ASYNC run inside one of
    // its script threads: ViceX hooks the start of PLAYER_PED_ID's handler,
    // which the game's scripts call all the time, as worldsmith does to run
    // its natives there.
    // The native hands back a task the game fills in later. ViceX passes
    // the calling program's token for the task's type, holds the task with
    // the game's own strong handle, and lets it go only once it's done
    // (ViceHook's findings, GameDirect.h). Before that (2026-12-11, larp 1.3.1)
    // ViceX passed no token and didn't hold the task, and the game closed.
    // Bodyguards come the same way.
    static constexpr bool kPeopleSpawnWorks = true;
    bool CanSpawnPeople() const {
        return kPeopleSpawnWorks && Hooked() && (scriptStub_ != nullptr || viceHook_.On()) &&
               direct_.HasAll({direct::Fn::TaskPin, direct::Fn::TaskUnpin});
    }

    // Asked from any thread; done on the game's next update.
    void SetWanted(int level);
    void KeepWantedAt(int level);  // -1: off; 0: never wanted; more: held at that level
    int WantedLevel();             // the last level read (-1 unknown); keeps it read
    void Heal();
    void SetGod(bool on);
    void ForceWeather(std::uint32_t nameHash);
    void FreeWeather();
    // Moves the player, or the vehicle they're in.
    void Teleport(float x, float y, float z);
    // Moves the player to the map's waypoint, on the ground once it has loaded.
    void TeleportToWaypoint();
    // Whether the map has a waypoint (read every half second).
    bool WaypointSet() const { return waypoint_.load(); }
    // The game's vehicle spawn; the new vehicle is then made the player's
    // (not stolen) once found, and the player put in it when `inside`.
    void Spawn(std::uint64_t modelKey, bool inside = false);
    // The vehicle the player is in, or 0 (read here, any thread).
    std::uintptr_t PlayerVehicle() const;
    // Super jump, asked each frame while it's on: each jump the player starts
    // is thrown high and a little forward.
    void SuperJump() { superJumpAt_ = GetTickCount64(); }
    // Fly mode, asked each frame while it's on: the player (or the vehicle
    // they're in) is held in the air and moved where the camera looks;
    // forward, right and up from -1 to 1. Off when no longer asked.
    void Fly(float forward, float right, float up, bool fast);
    void StopFlying() { flyAt_ = 0; }

    // ---------- People and vehicles around the player ----------
    // What the last look around found, for the ESP. Asked each frame while
    // wanted (Watch); looked at every few updates on the game's thread.
    struct Seen {
        float world[3] = {};
        float head[2] = {}, foot[2] = {};  // its top and bottom on the screen, fractions, when onScreen
        bool onScreen = false;
        bool vehicle = false;
        bool police = false;   // in the police's relationship group
        bool hostile = false;  // fighting the player
        bool partner = false;  // the story's other character
        bool dead = false;
        float health = -1.0f;  // fraction of the most it can have; -1 unknown
        float distance = 0.0f;
        std::uint64_t model = 0;  // a vehicle's model key
        std::uintptr_t entity = 0;  // the game's object, to read where it is now
    };
    void Watch(float range, bool people, bool vehicles);
    // What was seen; with the camera readable, each is put on the screen again
    // from where it is now (`aspect`: the screen's width over its height).
    void TakeSeen(std::vector<Seen>& out, float aspect = 0.0f);
    // Done once to the people (or the vehicles) within `radius` metres; the
    // player, the vehicle they're in and the story's other character are spared.
    enum class NearbyOp : int { Freeze, Unfreeze, Invincible, Mortal, Kill, Explode, Launch, Unlock, Lock, BadAim, Disarm };
    void Nearby(NearbyOp op, bool vehicles, float radius);
    // Pushes people and vehicles away from the player, asked each frame while on.
    void Forcefield(float radius, float strength) {
        forceRadius_ = radius;
        forceStrength_ = strength;
        forceAt_ = GetTickCount64();
    }
    // What the player's shots do, asked each frame while on: an explosion
    // where they hit, a fire, or the player taken there.
    enum Shot : int { kShotExplode = 0, kShotFire = 1, kShotTeleport = 2 };
    void ShotEffect(Shot shot) { shotAt_[shot] = GetTickCount64(); }
    // The kinds of explosion (ADD_EXPLOSION's type) the shots make.
    void SetShotKinds(int explosion, int fire) {
        explosionType_ = explosion;
        fireType_ = fire;
    }
    // Thrown up (and a little forward) from where the player stands; on foot only.
    void Launch(float up, float forward);
    // Every vital the game keeps (health, armour, ...) back to its most.
    void RestoreVitals();
    // Kept full, asked each frame while on.
    void KeepVitals() { vitalsAt_ = GetTickCount64(); }
    // The player's vitals as last read (every half second while asked).
    struct Vitals {
        bool known = false;
        float value[6] = {}, most[6] = {};
        float health = -1.0f, maxHealth = -1.0f;
    };
    void WatchVitals() { vitalsWatchAt_ = GetTickCount64(); }
    Vitals LastVitals();
    // A jump pressed in the air throws the player up again, asked each frame while on.
    void AirJump() { airJumpAt_ = GetTickCount64(); }
    // The story's other character: brought next to the player, or the player taken to them.
    void SecondCharacter(bool bring);
    // The player's last vehicle, brought in front of them.
    void BringLastVehicle();
    // Adds to the story wallet of the character being played (result in the log).
    void AddCash(std::uint64_t amount);
    // Paints the vehicle the player is in (primary and secondary), each from 0 to 1.
    // `quiet`: nothing in the log (rainbow paint).
    void Paint(float red, float green, float blue, bool quiet = false);
    // Takes the advanced trackers off the vehicle the player is in. The first
    // time, the game's item types are looked for first (a few seconds, on a
    // thread of ViceX's); the result is in the log.
    void RemoveTracker();
    // The vehicle the player is in becomes the character's active car in the
    // save, as worldsmith does it: the old active car is parked at a free
    // garage spot and its copy in the street is taken away. Over a second or
    // two; the result is in the log.
    void Own();
    // A person in front of the player: of the player's own model, or of the
    // nearest person's. Whether one appears is in the log within 15 s.
    void SpawnPerson(bool likeNearest);
    // A bodyguard of `model` (a 64-bit model key) in front of the player:
    // armed with `weapon` (a loadout's hash), can't be hurt, follows the player and fights who
    // fights them. At most kMostGuards.
    static constexpr int kMostGuards = 6;
    void SpawnGuard(std::uint64_t model, std::uint32_t weapon);
    int GuardCount() const { return guardCount_.load(); }
    // The player's build without the gym: how fat and how muscular (0 the
    // average), set on the body's shapes; set again on a new character. Off:
    // ViceX leaves the body as it is.
    struct BodyAxis {
        std::uint32_t hash = 0;  // the shape's hash (body.txt)
        float lowest = -1.0f, highest = 1.5f;
        bool muscle = false;     // else it's how fat that part is
    };
    void SetBodyAxes(std::vector<BodyAxis> axes);
    void SetPhysique(bool on, float fat, float muscle);
    // The hook's: a script thread of the game is calling PLAYER_PED_ID.
    void OnScript();
    // The model names Own can recognise (vehicles.txt), set once at start.
    void SetVehicleNames(const std::vector<std::string>& names);
    // The vehicle speeds up while the horn is held, asked each frame while on.
    void HornBoost() { hornAt_ = GetTickCount64(); }
    // An arrest is undone as it starts, asked each frame while on.
    void NeverBusted() { arrestAt_ = GetTickCount64(); }

    // A native's argument: a number; a reference (two slots) to the player,
    // the vehicle they're in, the last one they used or the last one ViceX
    // spawned; the player's position (two slots: x and y, then z); the
    // address of the vehicle's reference (natives that clear it); or the
    // address of 32 zeroed bytes the native may write (logged when asked).
    struct Arg {
        enum class Kind : std::uint8_t {
            Value, Player, Vehicle, LastVehicle, Spawned, Position, VehicleAddress, Out, Partner, PlayerIndex
        };
        Kind kind = Kind::Value;
        std::uint64_t value = 0;
    };
    static Arg Num(std::uint64_t v) { return {Arg::Kind::Value, v}; }
    static Arg Float(float f);
    static Arg Me() { return {Arg::Kind::Player, 0}; }
    static Arg Car() { return {Arg::Kind::Vehicle, 0}; }
    static Arg LastCar() { return {Arg::Kind::LastVehicle, 0}; }
    static Arg SpawnedCar() { return {Arg::Kind::Spawned, 0}; }
    static Arg Pos() { return {Arg::Kind::Position, 0}; }
    static Arg CarAddress() { return {Arg::Kind::VehicleAddress, 0}; }
    static Arg Out() { return {Arg::Kind::Out, 0}; }
    // The story's other character (VI_GET_SECONDARY_PLAYER_PED).
    static Arg Other() { return {Arg::Kind::Partner, 0}; }
    // The player's index (one slot, GET_PLAYER_INDEX), for the natives that take a Player, not a Ped.
    static Arg MyIndex() { return {Arg::Kind::PlayerIndex, 0}; }
    bool HasNative(std::uint64_t hash) const;
    std::size_t NativeCount() const { return natives_.size(); }
    // Calls a native once, on the game's next update (skipped when it needs a
    // vehicle and the player isn't in one); `log` writes its results to the log.
    void Call(std::uint64_t hash, std::initializer_list<Arg> args, bool log = false);
    // True (and noted in vicex.log) for a native ViceX never calls.
    bool Refused(std::uint64_t hash);
    void Call(std::uint64_t hash, const std::vector<Arg>& args, bool log);
    // Calls a native every `every` updates (1: each one) until Stop(id).
    void Keep(int id, std::uint64_t hash, std::initializer_list<Arg> args, int every);
    void Keep(int id, std::uint64_t hash, const std::vector<Arg>& args, int every);
    void Stop(int id);
    bool Kept(int id);
    // Logs the player's ped, its reference and the vehicle's (porting).
    void Info();


    // ---------- The game's own functions, called directly (GameDirect.h) ----------
    // Whether every one of `fns` checked out in this game (and the hook is in).
    bool CanDirect(std::initializer_list<direct::Fn> fns) const { return Hooked() && direct_.HasAll(fns); }
    // The people and vehicles around the player come from the game's entity
    // pools (its nearby natives fault in this build).
    bool CanPools() const { return Hooked() && direct_.Has(direct::Fn::ScriptHandle); }
    enum class DirectOp : int {
        GiveAllWeapons,    // every firearm the game's weapon table has, with ammo
        RemoveAllWeapons,
        RefillAmmo,        // every weapon carried: a full clip and 999 rounds more
        ClearBounty,       // the bounty and the heat, and the wanted level to 0
        SixStars,          // the wanted level to 6 (the game's most is raised to 6)
        Refuel,            // the vehicle the player is in: every tank full
        NeonOn, NeonOff,   // the vehicle's neon lights
        NeonColor,         // a, b, c: red, green and blue, 0 to 255
        CleanPlayer,       // blood and dirt off the player
        GiveLoadout,       // word: the loadout's hash (joaat of its name)
        Relationship,      // a: Jason and Lucia's relationship (gta6/Relationship.h's levels)
        Mission,           // word: 0 skip the stage, 1 restart it, 2 restart the mission, 3 quit it
        Dirt,              // a: the vehicle's dirt, 0 clean to 1 filthy
        NearestVehicle,    // the player into the nearest vehicle's driver's seat
        Autopilot,         // a: speed (m/s); the vehicle drives itself to the waypoint
        StopDriving,       // the player's tasks cleared (the autopilot stops)
        Stance,            // word: kStanceStand, Crouch, Low, Prone or Cower
        Flood,             // a: metres the sea goes up (0: back to normal, below 0 down)
        Outfit,            // word: the outfit's hash (0: a random one of the character's)
        Livery,            // word: the livery (paint design) of the vehicle the player is in, from 0
        Extra,             // word: the vehicle's extra (1 to 13) switched; kExtrasOn or kExtrasOff: all of them
        DismissGuards,     // the bodyguards ViceX made go away
        BankCash,          // word: dollars added to the bank account (not the wallet)
    };
    enum : std::uint64_t { kExtrasOn = 100, kExtrasOff = 101 };
    enum Stance : int { kStanceStand = 0, kStanceCrouch = 1, kStanceLow = 2, kStanceProne = 4, kStanceCower = 8 };
    void Do(DirectOp op, float a = 0.0f, float b = 0.0f, float c = 0.0f, std::uint64_t word = 0);
    // Held while asked each frame; undone once when no longer asked.
    enum Hold : int {
        kHoldInfiniteAmmo = 0,
        kHoldNoReload,
        kHoldDamage,        // value: the multiplier of the player's damage
        kHoldInfiniteFuel,
        kHoldNightVision,
        kHoldThermal,
        kHoldDrift,
        kHoldNoWitnesses,   // people around the player can't report crimes
        kHoldRelationship,  // value: the relationship's level, held there
        kHoldClean,         // the vehicle the player is in stays clean
        kHoldScale,         // value: the player's size (1 normal), set every frame
        kHoldCount,
    };
    void KeepDirect(Hold hold, float value = 0.0f) {
        holdValue_[hold] = value;
        holdAt_[hold] = GetTickCount64();
    }
    // The criminal profile: the game's stats about crime, read from its stats
    // table (names from the stats themselves). Scanned on the game's thread.
    struct Stat {
        std::uint32_t base = 0, perm = 0, prefix = 0;  // the game's id of the stat
        std::string name;
        bool isFloat = false;
        float value = 0.0f;
        int type = 1;    // the game's kind of value: 2 decimal, 4 yes/no, others whole numbers
        int scope = -1;  // which of the game's active characters it belongs to (0-4), -1 none
    };
    bool CanStats() const {
        return CanDirect({direct::Fn::StatIsValid, direct::Fn::StatGetInt, direct::Fn::StatGetFloat, direct::Fn::StatSetInt,
                          direct::Fn::StatSetFloat});
    }
    // Whether the player's character can be found at all (else it's taken
    // as always there), and the character now (0 while none, as on loading).
    bool SeesPlayer() const { return At(Site::PlayerPed) != 0; }
    std::uintptr_t PlayerPed() const { return Ped(); }
    // Whether ViceX knows the stat with these ids is about crime.
    static bool IsCrimeStat(std::uint32_t base, std::uint32_t perm);
    // all: every stat the game keeps (for Tools/Save the game's stats), not just crime.
    void ScanStats(bool all = false);
    // The last scan's stats, when one finished since the last call.
    bool TakeStats(std::vector<Stat>& out);
    // The last scan of every stat; faulted when it stopped partway.
    bool TakeAllStats(std::vector<Stat>& out, bool& faulted);
    // Sets stats (on the game's thread); each value is read back and kept.
    void SetStats(const std::vector<Stat>& stats);
    // The criminal profile's level: the story character's temperament
    // (gta6/Temperament.h). Read, set to a level, kept at one (set again
    // only when it moved off it), or put back as first read this session.
    struct Temper {
        bool read = false;   // a story character's was read
        bool lucia = false;  // whose: Jason's or Lucia's
        float value = 0.0f;
        int level = 6;       // the game's (2, 4, 5, 7; 6 no record)
        int condition = 0;   // 0 none, 1-2 cracked, 3 Irredeemable
    };
    enum class TemperOp : std::uint8_t { Read, Set, Keep, Undo };
    bool CanTemper() const;
    void Temperament(TemperOp op, int level = 0);
    // The last read, when one came since the last call.
    bool TakeTemper(Temper& out);
    // Whether the model table has loaded, and a model's vehicle type (-1 unknown).
    bool LoadModels();
    int VehicleType(std::uint64_t modelKey) const { return models_.VehicleType(image_.base, modelKey); }
    std::size_t ModelKeys() const { return models_.Keys(); }

    // The game's thread (from the hook).
    void OnUpdate(void* a, void* b, void* c, void* d);
    void OnDeferred();

private:
    enum class Kind : std::uint8_t {
        None, Wanted, Heal, Weather, WeatherFree, Teleport, Waypoint, Spawn, Native, Info,
        Nearby, Launch, Vitals, Second, BringLast, Cash, Paint, Tracker, Own, Person, Direct, Stats, SetStat, Temper,
    };
    static constexpr int kMostArgs = 14;
    struct NativeCall {
        std::uint64_t hash = 0;
        std::array<Arg, kMostArgs> args{};
        int count = 0;
        bool log = false;
    };
    struct Request {
        Kind kind = Kind::None;
        int number = 0;
        std::uint64_t value = 0;
        float place[3] = {};
        NativeCall call;
        int tries = 0;  // script threads that couldn't do it (Spawn person)
    };
    struct KeptCall {
        int id = 0;  // 0: free
        NativeCall call;
        int every = 1;
        unsigned long long last = 0;
    };
    // The references a cycle of work uses, looked up once. (Padded to 16 for
    // `out`, which natives write as vectors: that padding is wanted.)
#pragma warning(push)
#pragma warning(disable : 4324)
    struct Refs {
        bool looked = false;
        std::uint64_t me[2] = {};
        bool carLooked = false;
        std::uint64_t car[2] = {};
        bool lastLooked = false;
        std::uint64_t last[2] = {};
        bool posLooked = false;
        std::uint64_t pos[2] = {};
        bool partnerLooked = false;
        std::uint64_t partner[2] = {};
        alignas(16) std::uint64_t out[4] = {};
    };
#pragma warning(pop)
    bool RunCall(const NativeCall& call, Refs& refs);
    bool PlayerRef(Refs& refs);
    bool CarRef(Refs& refs);
    bool LastCarRef(Refs& refs);
    bool PositionOf(Refs& refs);
    bool PartnerRef(Refs& refs);
    std::uint64_t ModelOf(const std::uint64_t* ref);
    void MakeMine(const std::uint64_t* car);
    void LookForSpawned(unsigned long long frame);
    void StepWaypoint(unsigned long long frame);
    void Place(const std::uint64_t* entity, std::uint64_t xy, std::uint64_t z, bool clearArea = true);
    void StepSuperJump();
    void StartLaunch(const std::uint64_t* entity, const float at[3], float vx, float vy, float vz);
    void StepLaunch();
    void StepFly(unsigned long long frame);
    // People and vehicles around the player: up to `most` references, each
    // with where it is; false when the game gave none.
    struct Around {
        std::uint64_t ref[2] = {};
        float at[3] = {};
        float distance = 0.0f;
        std::uintptr_t entity = 0;
    };
    int LookAround(Refs& refs, bool vehicles, float radius, Around* out, int most);
    bool CoordsOf(const std::uint64_t* ref, float at[3]);
    bool Project(float x, float y, float z, float out[2]);
    bool AimPoint(Refs& refs, float hit[3]);
    void DoNearby(NearbyOp op, bool vehicles, float radius);
    void DoLaunch(Refs& refs, float up, float forward);
    void DoVitals(bool fill, bool read);
    void DoSecond(bool bring);
    void DoBringLast();
    void DoCash(std::uint64_t amount);
    void DoPaint(const float rgb[3], bool quiet);
    // The game's paints, read once from its mod-item catalog: each paint item,
    // the slot it goes in and its colour.
    struct PaintItem {
        std::uint32_t item = 0, slot = 0;
        std::uint8_t r = 0, g = 0, b = 0;
    };
    bool ReadPaints();
    const PaintItem* NearestPaint(std::uint32_t slot, int r, int g, int b) const;
    bool FitPaint(const std::uint64_t* car, std::uint32_t slot, std::uint32_t item);
    std::uint32_t PaintIn(const std::uint64_t* car, std::uint32_t slot);
    void PaintOldWay(const float color[3], bool quiet);
    void StepPaintCheck();
    void DoTracker();
    void FindTrackerTypes();
    // Make it mine: an item of the character's inventory (its pointer, its
    // parent's, its type and its slot, both name hashes).
    struct StoreItem {
        std::uintptr_t item = 0, parent = 0;
        std::uint32_t kind = 0, slot = 0;
    };
    // A car record to make: where, of what type, its parts and its data.
    struct CarRecord {
        std::uintptr_t parent = 0;
        std::uint32_t kind = 0, slot = 0;
        std::vector<std::pair<std::uint32_t, std::uint32_t>> parts;  // (slot, type)
        std::uint8_t data[0x38] = {};
        std::uint8_t active = 0;
    };
    enum : int { kOwnOff = 0, kOwnMake, kOwnWait, kOwnSettle };
    struct Owning {
        int step = kOwnOff;
        ULONGLONG next = 0;
        int tries = 0;
        std::uint64_t car[2] = {};
        std::uint32_t character = 0, id = 0, oldId = 0, record = 0;
        std::string model, parked;
        std::vector<CarRecord> make;
        std::size_t at = 0;
        std::vector<std::uintptr_t> before;  // the items before the one being made, sorted
        std::uintptr_t made = 0;
    };
    static const StoreItem* FindItem(const std::vector<StoreItem>& store, std::uintptr_t item);
    static void Descendants(const std::vector<StoreItem>& store, std::uintptr_t root, std::vector<const StoreItem*>& out,
                            int depth);
    std::uintptr_t Inventory();
    bool ReadStore(std::uintptr_t inventory, std::vector<StoreItem>& out);
    bool MakeItem(std::uintptr_t inventory, std::uint32_t kind, std::uintptr_t parent, std::uint32_t slot, std::string& why);
    bool DropItem(std::uintptr_t inventory, std::uintptr_t item, std::uint32_t kind, std::string& why);
    void DoOwn();
    bool InstallScriptHook();
    // When ViceX's own script hook can't go in: ViceHook's script, if ViceHook is there.
    void UseViceHook();
    void ScriptWork();
    // False when this script thread's program has no person task type: ask again in another.
    bool DoPerson(bool likeNearest, std::uint64_t model, bool guard, std::uint32_t weapon);
    void StepPerson(unsigned long long frame);
    // The held task, in the script thread that asked for it (GameActionsDirect.cpp).
    void StepTask();
    std::uintptr_t GameTlsBlock();        // the game's TLS block for this thread, 0 if not found
    std::uintptr_t ScriptProgram();       // the script program running on this thread
    std::uintptr_t ScriptProgramVia(int slot);
    bool PinTask(std::uint64_t holder[4], std::uintptr_t task);
    void UnpinTask(std::uint64_t holder[4]);
    std::uint32_t ThisScriptThread();
    std::vector<std::uintptr_t> PeopleOf(std::uint64_t key);  // people of that model within 15 m of the player
    // The game's thread, inside a guarded call (GameActionsDirect.cpp).
    void MakeGuard(std::uintptr_t ped, std::uint32_t weapon);
    void StepGuards(unsigned long long frame);
    void StepPhysique(unsigned long long frame);
    bool ApplyPhysique(std::uintptr_t ped, float fat, float muscle);
    bool HasMetaPed(std::uintptr_t ped);
    void StepOwn();
    void FinishOwn();
    void StopOwn(const std::string& why);
    void StepAirJump();
    void StepWatch(unsigned long long frame);
    void StepForcefield(unsigned long long frame);
    void StepShots(unsigned long long frame);
    void StepVitals(unsigned long long frame, bool always);
    void StepHorn();
    void StepArrest(unsigned long long frame);
    // The direct calls (GameActions.cpp, "Direct").
    void DoDirect(DirectOp op, const float value[3], std::uint64_t word);
    void StepDirect(unsigned long long frame);
    void ApplyHold(Hold hold, bool on, float value);
    std::uint32_t PlayerId() const;  // the player's entity id, 0 when none
    std::uintptr_t PlayerInventory() const;
    std::vector<std::uintptr_t> CarriedWeapons();
    std::uint64_t WeaponsSignature();
    void SetPedFlag(std::uintptr_t ped, int flag, bool on);
    bool HandleOf(std::uintptr_t entity, std::uint64_t ref[2]);
    void DoScanStats(bool all);
    void DoTemper(TemperOp op, int level);
    // The game's thread, inside a guarded call (GameActionsDirect.cpp).
    void SetRelationship(int level, bool keep, bool on = true);
    bool SetDirt(float dirt);
    bool Board(std::uintptr_t vehicle);
    void ScalePlayer(float scale);
    void ClearHeat(std::uintptr_t ped);  // stars, bounty and the HUD's level, all to 0
    int HeatLevel();                     // the level the HUD's stars show, -1 unknown
    void SetSeaLevel(float offset);
    void DoSetStat(std::uint32_t base, std::uint32_t perm, std::uint32_t prefix, bool isFloat, float value);
    void SettleSpawned(const std::uint64_t* car, bool inFront);
    // Shots: whether the weapon in hand just fired (its next-shot time moved),
    // where the camera looks at a person or vehicle, and an explosion of the
    // game's own code (ADD_EXPLOSION's when that's missing).
    bool ShotByTiming();
    bool AimedAtEntity(float hit[3]);
    bool Explode(const float at[3], int type);
    bool Recent(const std::atomic<unsigned long long>& at) const { return GetTickCount64() - at.load() < 750; }
    void NoteHex(const char* text, std::uint64_t a, std::uint64_t b = 0, std::uint64_t c = 0, std::uint64_t d = 0);
    bool Install();
    void Ask(const Request& request);
    std::uintptr_t At(Site site) const { return sites_.Get(site) ? image_.base + sites_.Get(site) : 0; }
    std::uintptr_t Ped() const;
    bool Native(std::uint64_t hash, const std::uint64_t* args, int count, std::uint64_t* out4);
    int ReadWanted(std::uintptr_t ped);
    void Perform(const Request& request);
    void Work();
    void Note(const char* text, long long a = 0, long long b = 0);
    // After a fault inside a native: releases the lock its handler held, so
    // the game's other threads don't wait for it forever, and never calls
    // that native again. False when the fault wasn't inside a native.
    bool Recover(std::uintptr_t faultAt, std::uintptr_t faultAddress);

    // The direct calls: which functions checked out, the holds and their
    // values (asked from any thread), and whether each was on last update.
    direct::Functions direct_;
    direct::ModelTable models_;
    std::array<std::atomic<unsigned long long>, kHoldCount> holdAt_{};
    std::array<std::atomic<float>, kHoldCount> holdValue_{};
    std::array<bool, kHoldCount> holdOn_{};  // the game's thread
    std::array<std::uint64_t, kHoldCount> holdSig_{};  // the game's thread: the weapons a hold was set for
    unsigned long long nextHold_ = 0;
    std::vector<Stat> stats_;          // under lock_
    bool statsNew_ = false;            // under lock_
    std::vector<Stat> allStats_;       // under lock_
    bool allStatsNew_ = false;         // under lock_
    bool allStatsFaulted_ = false;     // under lock_
    Temper temper_;                    // under lock_
    bool temperNew_ = false;           // under lock_
    std::array<Temper, 2> temperFirst_{};  // the game's thread: Jason's and Lucia's as first read
    // The sea's heights as first read (the game's thread), to move and put back.
    struct WaterCell {
        std::uintptr_t at;
        float low, high;
    };
    std::uintptr_t waterQuads_ = 0;
    std::size_t waterCount_ = 0;
    std::vector<std::pair<std::uintptr_t, float>> waterZ_;
    std::vector<WaterCell> waterCells_;
    // The game's thread: the weapons found in the weapon and item tables, and
    // whether each takes ammunition.
    std::vector<std::pair<std::uint32_t, bool>> weaponCatalog_;
    // Give all weapons: the weapons still to give, a few each update, and what the game took.
    std::vector<std::pair<std::uint32_t, bool>> weaponQueue_;
    std::size_t weaponAt_ = 0;
    int weaponsGiven_ = 0, weaponsMelee_ = 0, weaponsBatched_ = 0;
    std::uint32_t weaponToHold_ = 0;
    void StepWeapons();
    std::uintptr_t shotWeapon_ = 0;             // the game's thread: the weapon in hand last update
    std::uint32_t shotNext_ = 0;                // and its next-shot time
    GameImage image_;
    SiteSearch sites_;
    std::vector<std::pair<std::uint64_t, std::uint32_t>> natives_;
    std::uint8_t* stub_ = nullptr;
    std::uintptr_t callSite_ = 0;

    SRWLOCK lock_ = SRWLOCK_INIT;  // the requests and the notes
    std::array<Request, 32> queue_{};
    std::size_t queued_ = 0;
    std::array<KeptCall, 64> kept_{};
    std::atomic<int> keptCount_{0};
    std::vector<std::string> notes_;

    std::atomic<long> inside_{0};  // the game's thread inside ViceX's code
    std::atomic<unsigned long long> frames_{0};
    std::atomic<bool> broken_{false};
    std::atomic<bool> god_{false};
    std::atomic<unsigned long long> godAt_{0};
    std::atomic<bool> godOffAsked_{false};
    std::atomic<int> keepWanted_{-1};
    std::atomic<int> wanted_{-1};
    std::atomic<unsigned long long> wantedAskedAt_{0};
    std::atomic<bool> wantedSample_{false};
    std::atomic<bool> told_{false};
    std::atomic<bool> waypoint_{false};
    std::atomic<unsigned long long> superJumpAt_{0};  // GetTickCount64 of the last ask
    std::atomic<unsigned long long> flyAt_{0};
    std::atomic<std::uint32_t> flyInput_{0};  // forward, right, up (int8, -100 to 100), fast
    std::atomic<unsigned long long> watchAt_{0};
    std::atomic<float> watchRange_{150.0f};
    std::atomic<int> watchWhat_{3};  // 1: people, 2: vehicles
    std::vector<Seen> seen_;  // under lock_
    std::atomic<unsigned long long> forceAt_{0};
    std::atomic<float> forceRadius_{10.0f};
    std::atomic<float> forceStrength_{15.0f};
    std::array<std::atomic<unsigned long long>, 3> shotAt_{};
    std::atomic<unsigned long long> vitalsAt_{0};
    std::atomic<unsigned long long> hornAt_{0};
    std::atomic<unsigned long long> arrestAt_{0};
    std::atomic<unsigned long long> vitalsWatchAt_{0};
    std::atomic<unsigned long long> airJumpAt_{0};
    std::atomic<int> explosionType_{0};
    std::atomic<int> fireType_{3};
    Vitals vitals_;  // under lock_
    bool jumpHeld_ = false;            // the game's thread: the jump control was down last update
    bool toldArray_ = false, toldShot_ = false;
    unsigned long long nextShot_ = 0;  // the game's thread: the first update another shot may count
    unsigned long long nextWatch_ = 0, nextForce_ = 0, nextVitals_ = 0, nextArrest_ = 0, nextVitalsRead_ = 0;

    // The game's thread only.
    struct Spawned {
        std::uint64_t key = 0;  // the model looked for; 0: nothing
        bool inside = false;
        unsigned long long next = 0, until = 0;
    } spawning_;
    std::uint64_t spawned_[2] = {};  // the last vehicle ViceX spawned, once found
    struct WaypointTrip {
        bool on = false;
        std::uint64_t xy = 0;
        float z = 0.0f;       // the waypoint's own height, when the map gives one
        bool knownZ = false;
        int tries = 0;
        unsigned long long next = 0;
        std::uint64_t entity[2] = {};
        unsigned long long safeUntil = 0;  // the player stays unhurt until then (0: not held)
    } trip_;
    void EndTrip(unsigned long long frame, unsigned long long safeFor);
    unsigned long long waypointAt_ = 0;
    int jumpFrames_ = 0;  // updates since the player's jump started (0: not jumping)
    // Launches under way: each entity, lifted off the ground, gets its speed again for a few updates.
    struct LaunchJob {
        std::uint64_t entity[2] = {};
        float velocity[3] = {};
    };
    std::vector<LaunchJob> launches_;
    int launchFrames_ = 0;
    float launchTopZ_ = 0.0f;  // the first one's fastest climb read (the log's check)
    // A paint fitted shows in its slot a moment later: checked then, the old
    // way in its place if it didn't take.
    struct PaintCheck {
        int frames = 0;
        std::uint64_t car[2] = {};
        std::uint32_t slot = 0, item = 0;
        float color[3] = {};
        bool quiet = false;
    } paintCheck_;
    struct Flying {
        bool on = false;
        std::uint64_t entity[2] = {};
        float at[3] = {};
        unsigned long long tick = 0;
    } flying_;
    // The native running now, and its lock as it was before the call.
    struct Flight {
        bool on = false;
        std::uint64_t hash = 0;
        std::uintptr_t lock = 0;
        std::uint64_t word = 0;  // owner's thread id (high half) and state
        std::int32_t count = 0;  // times its owner holds it
    } flight_;
    std::vector<std::uint64_t> faulted_;  // natives that faulted: not called again
    // Natives that faulted on a missing object (an address near 0: a handle
    // that went stale), with how many times: off only after kMostMissed.
    std::vector<std::pair<std::uint64_t, int>> missed_;
    std::uintptr_t nativeLock_ = 0;       // the lock most natives' handlers take
    bool cashOk_ = false, paintOk_ = false, trackerOk_ = false;  // their code is what ViceX expects (Start)
    std::vector<PaintItem> paints_;
    int paintReads_ = 0;  // tries at reading the catalog (at most 3)
    bool ownOk_ = false;
    // The script hook: the stub near PLAYER_PED_ID's handler, the handler's
    // first eight bytes before and after, the work asked of a script thread.
    std::uint8_t* scriptStub_ = nullptr;
    std::uintptr_t scriptSite_ = 0;
    std::uint64_t scriptBefore_ = 0, scriptAfter_ = 0;
    // Or ViceHook's script, when ViceHook already owns that handler.
    ViceHookBridge viceHook_;
    std::atomic<bool> working_{false};  // ViceX's work is running (the update's or a script thread's)
    std::atomic<int> scriptAsked_{0};
    std::vector<Request> scriptQueue_;  // under lock_
    bool toldScript_ = false;
    // A person asked for, watched for over 15 s (under working_).
    struct PersonWatch {
        std::uint64_t key = 0, task = 0;
        std::vector<std::uintptr_t> before;  // the people of that model there already
        unsigned long long next = 0;
        ULONGLONG until = 0;
        bool guard = false;
        std::uint32_t weapon = 0;
        // The task, held until it's done, and the script thread that holds it.
        alignas(16) std::uint64_t holder[4] = {};
        std::uint32_t thread = 0;
        bool held = false;
        bool made = false;  // the task is done: `ref` is who it made
        std::uint64_t ref[2] = {};
    } person_;
    std::atomic<bool> taskHeld_{false};  // a script thread looks at the held task each time it comes by
    int tlsSlot_ = -1;                   // the game's TLS slot (a host may give the game its own)
    // The bodyguards (the game's thread), each with the threat it was last sent at.
    struct Guard {
        std::uintptr_t ped = 0;
        std::uintptr_t target = 0;
    };
    std::vector<Guard> guards_;
    std::atomic<int> guardCount_{0};
    unsigned long long nextGuards_ = 0;
    // The build asked for (any thread) and the character it was last set on (the game's thread).
    std::vector<BodyAxis> bodyAxes_;  // under lock_
    std::atomic<bool> physiqueOn_{false};
    std::atomic<float> physiqueFat_{0.0f}, physiqueMuscle_{0.0f};
    std::atomic<int> physiqueAsked_{0};  // raised on each change
    int physiqueDone_ = 0;
    std::uintptr_t physiquePed_ = 0;
    unsigned long long nextPhysique_ = 0;
    std::atomic<bool> personWatch_{false};
    Owning own_;                         // the game's thread only
    std::atomic<bool> owning_{false};    // own_ has steps left
    std::vector<std::pair<std::uint32_t, std::string>> vehicleNames_;  // by name hash, sorted; under lock_
    // The item keys whose type is the advanced tracker, once looked for.
    enum : int { kTypesUnknown = 0, kTypesLooking = 1, kTypesKnown = 2 };
    std::atomic<int> trackerTypes_{kTypesUnknown};
    std::vector<std::uint32_t> trackerKeys_;  // under lock_
    HANDLE typeThread_ = nullptr;
    std::atomic<bool> stopping_{false};  // the type search ends early (Remove)
};

}  // namespace vicex::gta6
