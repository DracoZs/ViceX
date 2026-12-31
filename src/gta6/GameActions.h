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

#include <algorithm>
#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "gta6/AutoDrive.h"
#include "gta6/GameDirect.h"
#include "gta6/GameMemory.h"
#include "gta6/GameNames.h"
#include "gta6/JumpFlight.h"
#include "gta6/JumpLanding.h"
#include "gta6/WalletItem.h"
#include "gta6/NativeHashes.h"
#include "gta6/SceneFile.h"
#include "gta6/ShotClock.h"
#include "gta6/TrackerWork.h"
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
    ViewSwitch,     // the camera's view switch, once a camera frame: (camera component)
    ViewCall,       // the `call` of the view switch, in the camera's update
    SnowLevel,      // float: the snow level's override, used when 0 or more (the game keeps -0.01)
    ItemCatalog,    // global: the item catalog; items at +0x58 (0x68 bytes each), u16 count at +0x60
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
// (counted in `missed`; SET_ENTITY_AS_MISSION_ENTITY isn't). Any other
// fault turns it off.
bool StillUsableAfterFault(std::vector<std::pair<std::uint64_t, int>>& missed, std::uint64_t hash,
                           std::uintptr_t faultAddress);


// Natives the command console and actions.txt never call: each closed the
// game when called plainly. VI_CREATE_PED_ASYNC needs the calling program's
// token and its task held until done (2026-12-11, larp 1.3.1, and the same
// fault on darner 2026-12-05); only DoPerson calls it, that way. The object one
// takes the same token and task.
inline bool NeverCalled(std::uint64_t hash) {
    return hash == native::kCreatePedAsync || hash == native::kCreateObjectAsync;
}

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
    // Script work runs: ViceX's own script stub, or ViceHook's (VODKA ships it).
    bool CanRunScripts() const { return scriptStub_ != nullptr || viceHook_.On(); }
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
    // A cutscene, or another view the game's scripts took: neither the camera
    // you play with nor the cinematic one is on screen, and it isn't ViceX's
    // free camera. Looked at every half second.
    bool InScene() const { return scene_.load(); }
    // The game's vehicle spawn; the new vehicle is then made the player's
    // (not stolen) once found, and the player put in it when `inside`.
    void Spawn(std::uint64_t modelKey, bool inside = false);
    // The vehicle the player is in, or 0 (read here, any thread).
    std::uintptr_t PlayerVehicle() const;
    // Super jump, asked each frame while it's on: each jump the player starts
    // is pushed up to the height asked for (JumpFlight.h).
    void SuperJump() { superJumpAt_ = GetTickCount64(); }
    // How Super jump throws: this many metres up (JumpFlight.h), and with
    // `forward` as fast ahead as up at the take-off, 45 degrees, the
    // way you were heading (Kerosene's Jump Height and Jump Forward).
    void SetJump(float metres, bool forward) {
        jumpMetres_ = metres;
        jumpForward_ = forward;
    }
    // Grip: the vehicle the player is in pressed onto the road, (times - 1) g
    // at full speed and less below it (1: off). Kerosene's downforce method.
    void SetGrip(float times) { grip_ = times; }
    // The game's own first-person view (Kerosene's First Person, its method:
    // the camera component's requested view, docs/v2/12 §3). `vehicles`:
    // in a vehicle too.
    void SetFirstPerson(bool on, bool vehicles) {
        firstPerson_ = on;
        firstPersonCars_ = vehicles;
    }
    bool CanFirstPerson() const { return Hooked() && viewOk_; }
    // Explosive landing: a super jump's touchdown from 1.5 m or more sets off a
    // blast at your feet, bigger the higher the jump, with a ring of smaller
    // ones from 8 m (Kerosene 0.12.1's method). You're still unhurt then.
    void SetExplosiveLanding(bool on) { explosiveLanding_ = on; }
    // Lock cash: what the wallet held when it was turned on is paid back
    // whenever it drops (every two seconds), the way Add cash adds (Kerosene's
    // Lock Cash method: pay back what you spend). Off: forgets the amount.
    void SetCashLock(bool on) { cashLock_ = on; }
    // Fly mode, asked each frame while it's on: the player (or the vehicle
    // they're in) is held in the air and moved where the camera looks;
    // forward, right and up from -1 to 1. Off when no longer asked.
    void Fly(float forward, float right, float up, bool fast);
    void SetFlyInput(float forward, float right, float up, bool fast);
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
    bool ReadView(direct::Camera& camera) const { return direct::ReadCamera(image_.base, camera); }  // the game's camera now
    // Done once to the people (or the vehicles) within `radius` metres; the
    // player, the vehicle they're in and the story's other character are spared.
    enum class NearbyOp : int { Freeze, Unfreeze, Invincible, Mortal, Kill, Explode, Launch, Unlock, Lock, BadAim, Disarm, Clear };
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
    // The vehicle you drive hops this many metres straight up, keeping its speed.
    void VehicleJump(float meters);
    // Every vital the game keeps (health, armour, ...) back to its most.
    void RestoreVitals();
    // Kept full, asked each frame while on.
    void KeepVitals() { vitalsAt_ = GetTickCount64(); }
    // Fast health regeneration: ViceX tops the health up itself (the game's
    // recharge multiplier does nothing in GTA VI, as Kerosene found in game).
    void SetRegeneration(bool on) { regen_ = on; }
    // Run faster on foot: how many times the normal speed (1: off). GTA VI moves
    // a ped by its animation, and the move rate's handler drops anything above
    // 1.15, so the rest is a push every frame (StepRunBoost).
    void SetRunBoost(float times) { runBoost_ = times; }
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
    // Cash in hand raised to `amount` (the game's own payment, the difference
    // read from its cash getter; never lowered, $20,000 the most).
    // The cash in hand made exactly this much, up or down.
    void SetCashTo(std::int64_t amount) { cashTarget_ = amount; }
    // What the player has, read on the game's thread twice a second while the
    // menu is open (WatchMoney, every frame of it). -1: not read yet.
    void WatchMoney() { moneyWatched_ = GetTickCount64(); }
    std::int64_t CashNow() const { return cashNow_; }
    std::int64_t BankNow() const { return bankNow_; }
    // The police's records of a heat (the red stars after the wanted ones,
    // and the identification icons under them), found on a thread of
    // ViceX's own at low priority, never on the game's: what 1 Clear heat
    // (the tier to 0: "Heat cleared") or 2 Clear identification (what they
    // saw you wear and drive) asks.
    void ClearPoliceRecords(int what);
    // A police siren, lights and sound, run with the horn, on the vehicle the
    // player is in (1), or taken off (2): the four mod parts every police
    // preset shares (Kerosene's research/vehicles notes), fitted with the
    // game's own mod item native.
    void Siren(bool on) { sirenAsk_ = on ? 1 : 2; }
    // The snow level the game works out every frame (GET_SNOW_LEVEL: the
    // ground's snow, its particles and sound), from 0 to 1; below 0 the
    // game's own again. False when its place wasn't found.
    bool SetSnowLevel(float level);
    float snowBefore_ = -1.0f;
    bool snowSet_ = false;
    bool CanSiren() const { return Hooked() && CanPlayerVehicle(); }
    std::atomic<int> sirenAsk_{0};
    unsigned long long sirenCheckAt_ = 0;
    bool sirenOn_ = false;
    void StepSiren(unsigned long long frame);
    void StepSpawned(unsigned long long frame);
    bool CanClearPoliceRecords() const { return Hooked(); }
    std::atomic<std::int64_t> cashTarget_{-1};
    // Paints the vehicle the player is in (primary and secondary), each from 0 to 1.
    // `quiet`: nothing in the log (rainbow paint).
    void Paint(float red, float green, float blue, bool quiet = false);
    // Takes the trackers off the vehicle the player is in; TakeTrackerResult says how it went.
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
    // Bodyguard orders (Kerosene's Hold Position and Bring Guards to Me):
    // holding, they stay where they are and only fight; brought, they're put
    // beside the player at the next look (within one second).
    void HoldGuards(bool on) { guardsHold_ = on; }
    void BringGuards() { guardsBring_ = true; }
    // The person you aim at (nearest the middle of the screen, as the
    // teleport gun finds it): made one of your bodyguards, or the one your
    // bodyguards fight until they die (Kerosene's Recruit Aimed Ped and
    // Attack Aimed Target).
    void RecruitAimed() { recruitAsk_ = true; }
    void GuardsAttackAimed() { attackAsk_ = true; }
    // The waypoint on the screen, asked each frame while Waypoint marker is on;
    // read about 20 times a second on the game's thread (one projection).
    void WatchWaypoint() { markAt_ = GetTickCount64(); }
    // The way the player faces, in degrees (0 north, growing to the left),
    // read every 10 frames while asked; -1 when unknown.
    void WatchHeading() { headingAt_ = GetTickCount64(); }
    float Heading() const { return heading_.load(); }
    std::atomic<unsigned long long> headingAt_{0};
    std::atomic<float> heading_{-1.0f};
    // Every vehicle ViceX spawned is kept (32 at most): Delete all spawned
    // takes them all away (not the one you're in); with Despawn previous a
    // new spawn takes the one before away (Kerosene's Spawner options).
    void DeleteAllSpawned() { deleteSpawnedAsk_ = true; }
    void SetDespawnPrevious(bool on) { despawnPrevious_ = on; }
    std::atomic<bool> deleteSpawnedAsk_{false}, despawnPrevious_{false};
    std::vector<std::array<std::uint64_t, 2>> spawnedAll_;
    bool DeleteVehicleRef(const std::uint64_t* ref);
    // Takes one thing out of the world, in a script thread of the game when
    // ViceX has a way there (a moment later), else now. False: it couldn't.
    enum AwayWhat : int { kAwayVehicle, kAwayPerson, kAwayEntity, kKeepHere };
    bool Away(const std::uint64_t* ref, int what);
    bool TakeAway(const std::uint64_t* ref, int what);
    // Asks the game not to clear them away by itself (a mission's entity). Only in a script thread of the game, a
    // moment later: anywhere else that native faults, which ends ViceX's turn there. Nothing where there's no way in.
    void KeepHere(const std::uint64_t* ref);
    bool LeaveToScript(const std::uint64_t* ref, int what);  // false: no way there, or too many waiting
    void TakeLeaving();  // in a script thread: what Away and KeepHere left to it
    struct Leaving {
        std::array<std::uint64_t, 2> ref{};
        int what = kAwayVehicle;
    };
    std::vector<Leaving> leaving_;  // under lock_
    std::atomic<int> leavingCount_{0};
    // The vehicle you're in, or the last one spawned; done on the game's next update.
    void DeleteMine() { deleteMineAsk_ = true; }
    void DeleteLastSpawned() { deleteLastAsk_ = true; }
    std::atomic<bool> deleteMineAsk_{false}, deleteLastAsk_{false};
    // The bank balance held where it was (as Lock cash): money paid in as a
    // deposit when it drops (Kerosene's Lock BuckMe).
    void SetBankLock(bool on) { bankLock_ = on; }
    // No spread and No recoil for the weapon in your hands (Kerosene's,
    // Gamen0ut's research): the weapon type's stats and recoil patterns, kept
    // and put back when off and when ViceX goes. Per weapon type: anyone
    // with the same kind of weapon shares it while it's on.
    void SetGunplay(bool noSpread, bool noRecoil) {
        noSpread_ = noSpread;
        noRecoil_ = noRecoil;
    }
    bool CanGunplay() const { return Hooked() && direct_.HasAll({direct::Fn::WeaponManager, direct::Fn::CurrentWeapon}); }
    std::atomic<bool> noSpread_{false}, noRecoil_{false};
    std::vector<std::pair<std::uintptr_t, std::array<float, 4>>> spreadKept_;
    std::vector<std::pair<std::uintptr_t, std::array<float, 8>>> recoilKept_;
    void StepGunplay(unsigned long long frame);
    void GunplayBack(bool spread, bool recoil);
    // The wardrobe (GameActionsDirect.cpp): any piece of the game's own
    // clothing catalog on your character, by the method Kerosene's wardrobe
    // research documents (the game's key for the piece and your body, loaded,
    // then put on by the game's script command). The catalog is read from the
    // game's memory (the item database the item natives use), never from its
    // files; names come from the game's own text lookup, in its language.
    struct WardrobeKind {
        const char* label;
        std::uint32_t types[2];  // the catalog's piece types it gathers
    };
    static const WardrobeKind kWardrobeKinds[];
    static const int kWardrobeKindCount;
    bool CanWardrobe() const;
    void WardrobeList(int kind) { Do(DirectOp::WardrobeList, 0.0f, 0.0f, 0.0f, static_cast<std::uint64_t>(kind)); }
    void WardrobeWear(std::uint32_t item) { Do(DirectOp::WardrobeWear, 0.0f, 0.0f, 0.0f, item); }
    void WardrobeTakeOff(std::uint32_t item) { Do(DirectOp::WardrobeTakeOff, 0.0f, 0.0f, 0.0f, item); }
    void WardrobeWorn() { Do(DirectOp::WardrobeWorn); }
    // The answers, once each: the pieces of a kind that fit your body, and
    // what you wear now that's in the catalog (item, kind or -1).
    struct NamedPiece {
        std::uint32_t item = 0;
        int kind = -1;
        std::string name;  // empty when the game has none for it
    };
    bool TakeWardrobeList(int& kind, std::vector<NamedPiece>& items);
    bool TakeWardrobeWorn(std::vector<NamedPiece>& worn);
    enum : int { kNamedWeapon = 0, kNamedItem = 100, kNamedClothes = 1000 };  // Names' kinds
    struct CatalogPiece {
        std::uint32_t item;
        std::int16_t kind;
    };
    std::vector<CatalogPiece> catalog_;  // sorted by item; read once
    bool catalogRead_ = false;
    bool ReadCatalog();
    // The game's text for a label, and a catalog item's name with its colour
    // or style; empty when none. On the game's thread.
    std::string GameText(std::uint32_t label);
    std::string ItemName(std::uint32_t item, bool clothing = true);

    // ---------- Sandbox, one person, objects, items, parts (GameActionsExtras.cpp) ----------
    // What stays on while asked each frame. Nothing runs when none is on.
    enum class Toy : int {
        Telekinesis, FreezeGun, GravityGun, KnockoutGun, VehicleGun, SuperPunch, Ignition, FireTrail,
        ChainExplosions, Meteors, Tornado, BlackHole, Earthquake, AntiGravity, Zombies, CarRain, FreeCamera, Riot, Count
    };
    static constexpr int kToyCount = static_cast<int>(Toy::Count);
    void KeepToy(Toy toy) {
        const unsigned long long now = GetTickCount64();
        toyAt_[static_cast<std::size_t>(toy)] = now;
        toysAt_ = now;
    }
    void StopToys() {
        for (auto& at : toyAt_) at = 0;
    }
    // Riot: people on foot fight each other, and you too when asked.
    void KeepRiot(bool onYou) {
        riotOnYou_ = onYou;
        KeepToy(Toy::Riot);
    }
    // What Free camera moves by: as Fly's, but nobody is moved (metres a second).
    void FreeCamera(float forward, float right, float up, bool fast, float speed);
    enum class ExtraOp : int {
        Shockwave, GroundSlam, EjectorSeat,
        PutUpright,   // your vehicle, back on its wheels
        DriveToWaypoint,  // your vehicle drives itself there (SetDriving's speed and style)
        DriveAround,      // or around, with no end
        DriveStop,        // you take the wheel again
        Animation,    // word: the scenario's hash, 0 stops it
        PickPerson,   // the person you aim at, for PersonDo
        PersonDo,     // word: a PersonAct, on the picked person (or the one you aim at)
        BackToYou,    // from Play as, to your own character
        PickObject,   // what you aim at, for ObjectDo
        ObjectDo,     // word: an ObjectAct
        ItemList,     // word: the kind
        ItemGive,     // word: the item
        WeaponList,
        WeaponGive,   // word: the weapon
        PartsRead,    // the vehicle's slots, their parts and what's fitted
        PartFit,      // word: the part, a (as bits): its slot
        PartOff,      // word: the slot
        CarRead,      // the vehicle's model and parts, to keep
        LoadoutRead,  // the weapons you carry, to keep
        LoadoutGive,  // loadoutWant_: yours go, these come
        LookRead,       // the catalog pieces whoever the wardrobe dresses has on, to keep
        LookWear,       // lookWant_, on whoever the wardrobe dresses
        LookCopy,       // the clothes of the picked (or aimed) person, on you
        CameraRead,     // where the free camera is, to keep
        CameraGo,       // the free camera to cameraWant_
        Swap,           // control to the story's other character
        TrainingRead,   // Jason's and Lucia's strength, cardio and focus
        TrainingSet,    // word: who << 16 | skill << 8 | level
        ObjectsNear,    // the objects around you, nearest first
        ObjectPickNear, // word: its place in that list
        ObjectRead,     // the picked object's model, to keep
        SceneRead,      // the objects ViceX put, to keep
        SceneLoad,      // sceneWant_, one after another
        SceneClear,     // the objects ViceX put, away
        Names,          // every item's, weapon's and piece of clothing's name, for the search
    };
    enum class PersonAct : int {
        Heal, Kill, Freeze, LetMove, HandsUp, Wander, FightYou, Flee, Bring, GoTo, Guard, Throw, KnockOut, Burn,
        Unhurtable, Copy, PlayAs, Delete, Count
    };
    enum class ObjectAct : int {
        Bring, Up, Down, Away, Closer, ToLeft, ToRight, Left, Right, Freeze, LetMove, Throw, Copy, AttachToCar, AttachToLast, Detach, Delete, Count
    };
    // Who an Animation is for (its second word).
    enum : std::uint32_t { kAnimateYou = 0, kAnimatePicked, kAnimateEveryone };
    void Extra(ExtraOp op, std::uint64_t word = 0, std::uint32_t second = 0);
    struct ItemKind {
        const char* label;
        std::uint32_t itemClass, type;  // the catalog's; type 0: any
    };
    static const ItemKind kItemKinds[];
    static const int kItemKindCount;
    // What an ItemList, WeaponList, PartsRead, CarRead or LoadoutRead found, once each.
    struct Answer {
        ExtraOp what = ExtraOp::ItemList;
        bool ok = false;
        std::uint64_t model = 0;          // CarRead
        std::vector<NamedPiece> list;     // kind: the slot's place in `slots` (parts), or the kind asked
        std::vector<std::uint32_t> slots, fitted;  // PartsRead: each slot, and the part in it (0: none)
                                                   // LoadoutRead: slots has each weapon part as weapon, slot, part
        float at[3] = {};                          // CameraRead
        Scene scene;                               // SceneRead
    };
    bool TakeAnswer(Answer& out);
    // A vehicle of `model` with these parts (Saved vehicles).
    void BuildCar(std::uint64_t model, const std::vector<std::uint32_t>& parts, bool inside);
    // `parts`: each weapon's parts as weapon, slot, part (Saved weapons).
    void GiveLoadout(const std::vector<std::uint32_t>& weapons, const std::vector<std::uint32_t>& parts = {});

    // ---------- GameActionsScenes.cpp ----------
    // What's going on around the player, looked at four times a second while
    // it's asked for.
    struct Surroundings {
        bool known = false, inVehicle = false, onRoof = false, dead = false;
        float health = -1.0f;  // 0 to 1
    };
    void WatchMoment() { momentAt_ = GetTickCount64(); }
    Surroundings LastMoment();
    bool CanScenes() const;
    void LoadScene(const Scene& scene);
    // Metres and degrees one press moves or turns the picked object.
    void SetObjectSteps(float metres, float degrees) {
        objectStep_ = metres;
        objectTurn_ = degrees;
    }
    int SpawnsFound() const { return spawnsFound_.load(); }  // vehicles spawned that came, so far

    // ---------- GameActionsMore.cpp, GameWeaponParts.cpp, GameTraining.cpp ----------
    // How the last Remove tracker the player asked for ended, once (Working: nothing new).
    TrackerWork::Result TakeTrackerResult() { return static_cast<TrackerWork::Result>(trackerSaid_.exchange(0)); }
    // True once after a vehicle that Extra(PutUpright) turned didn't stay on its wheels.
    bool TakeUprightFailed() { return uprightFailed_.exchange(false); }
    // The brakes of the vehicle you drive: `times` as strong (0: the game's,
    // below 0: it stops dead), while `held` (the brake is pressed).
    void SetBrakes(float times, bool held) {
        brakeTimes_ = times;
        brakeHeld_ = held;
    }
    // Cruise control and the speed limiter (m/s, 0: none), of the vehicle you
    // drive, and whether its accelerator or its brake is held.
    void SetCruise(bool on, float limit, bool gas, bool brake) {
        cruiseOn_ = on;
        speedLimit_ = limit;
        gasHeld_ = gas;
        cruiseBrake_ = brake;
    }
    // The autopilot: how it drives, as set in the menu, and whether you hold a
    // driving key or the controller's stick or triggers (you take the wheel).
    void SetDriving(const autodrive::Style& style) {
        AcquireSRWLockExclusive(&lock_);
        driveStyle_ = style;
        ReleaseSRWLockExclusive(&lock_);
    }
    void SetWheelHeld(bool held) { wheelHeld_ = held; }
    bool Driving() const { return driving_.load(); }
    // Whether you're alive, looked at a few times a second while asked.
    enum : int { kLifeUnknown = 0, kAlive, kDead };
    void WatchLife() { lifeAt_ = GetTickCount64(); }
    int Life() const { return Recent(lifeAt_) ? life_.load() : kLifeUnknown; }
    // Back to where you fell, asked each frame while on.
    void KeepReturn() { returnAt_ = GetTickCount64(); }
    // Whether you, or the vehicle you're in, are off the ground; asked while it matters.
    void WatchAir() { airAt_ = GetTickCount64(); }
    bool InAir() const { return Recent(airAt_) && inAir_.load(); }
    bool CanLife() const { return Hooked() && HasNative(native::kIsPedDeadOrDying); }
    bool CanAir() const { return Hooked() && HasNative(native::kIsEntityInAir); }
    // How the weapon in your hands spreads, in percent of its own: each
    // bullet, the most the crosshair opens, how much a shot opens it and how
    // fast it closes. All 100: the game's.
    void SetAccuracy(int spread, int bloom, int perShot, int recover) {
        accuracy_[0] = spread;
        accuracy_[1] = bloom;
        accuracy_[2] = perShot;
        accuracy_[3] = recover;
    }
    // Aim assist, asked each frame while on: your shot also hits the person
    // nearest the crosshair inside a circle (degrees), in the head or the chest.
    void KeepAimAssist(bool head, float degrees) {
        aimHead_ = head;
        aimDegrees_ = degrees;
        aimAt_ = GetTickCount64();
    }
    bool CanAimAssist() const;
    bool CanBrakes() const;
    bool CanSwap() const;
    bool CanTraining() const { return Hooked() && HasNative(native::kPlayerPedId); }
    bool CanAttach() const;
    // At most this many vehicles ViceX spawned at once, the oldest go first (0: no limit).
    void SetSpawnLimit(int most) { spawnLimit_ = most; }
    // Whether the wardrobe dresses the person you picked instead of you.
    void SetDressOther(bool on) { dressOther_ = on; }
    void WearLook(const std::vector<std::uint32_t>& pieces);
    void CameraTo(const float at[3]);
    // Someone of `model` in front of you, the same but played as, or an object.
    void SpawnModel(std::uint64_t model) { AskScript(kMakeModel, model); }
    void PlayAsModel(std::uint64_t model) { AskScript(kMakePlay, model); }
    void SpawnObject(std::uint64_t model) { AskScript(kMakeObject, model); }
    bool CanPlayAs() const;
    bool CanToy(Toy toy) const;        // the game has what it's done with
    bool CanExtra(ExtraOp op) const;
    bool CanSpawnObjects() const { return CanSpawnPeople() && HasNative(native::kCreateObjectAsync); }
    bool CanItems() const;
    bool CanParts() const {
        return CanPaint() && direct_.HasAll({direct::Fn::ModSlots, direct::Fn::ModSlotItems, direct::Fn::GameFree});
    }
    bool PlayingAs() const { return playingAs_.load(); }
    int KindOf(std::uint32_t item) const;
    bool PieceKey(std::uintptr_t ped, std::uint32_t item, std::uint8_t key[16]);
    void SendWorn(std::uintptr_t ped);
    void StepWardrobe(unsigned long long frame);
    void WardrobeOp(int op, std::uint32_t word, std::uintptr_t ped);  // a DirectOp::Wardrobe*, inside DoDirect
    struct Wearing {
        std::uint32_t item = 0;
        std::uint8_t key[16] = {};  // copied to a 16-aligned buffer for the game's calls
        std::uintptr_t ped = 0;
        unsigned long long until = 0, nextAsk = 0, tidyAt = 0;
        int asks = 0;
        bool on = false;  // put on; its kind's other pieces still to take off at tidyAt
        bool other = false;         // someone else's: `ref`
        std::uint64_t ref[2] = {};
    } wearing_;
    // A whole look being put on, a piece at a time.
    struct Dressing {
        bool on = false, other = false;
        std::uintptr_t ped = 0;
        std::uint64_t ref[2] = {};
        std::vector<std::uint32_t> pieces;
        std::size_t at = 0;
        int worn = 0;
    } dressing_;
    struct WornPiece {
        std::uint32_t item = 0, category = 0;
    };
    std::vector<WornPiece> WornPieces(std::uintptr_t ped);
    std::vector<std::uint32_t> CatalogPieces(std::uintptr_t ped);
    bool TakeOffPiece(std::uintptr_t ped, std::uint32_t item);  // false: the game's code faulted
    bool BeginPiece(std::uint32_t item, std::uintptr_t ped, const std::uint64_t* other);
    void StepDressing();
    void StartLook(std::vector<std::uint32_t> pieces, std::uintptr_t ped, const std::uint64_t* other);
    void DoLook(ExtraOp op);
    std::uintptr_t DressedPed(std::uint64_t ref[2]);  // the person you picked, when the wardrobe dresses them
    bool wardrobeOff_ = false;  // a fault in the game's clothing code: off for the session
    std::vector<NamedPiece> wardrobeAnswer_;
    int wardrobeAnswerKind_ = -1;
    bool wardrobeAnswered_ = false;
    std::vector<NamedPiece> wornAnswer_;
    bool wornAnswered_ = false;
    std::atomic<unsigned long long> moneyWatched_{0};
    std::atomic<std::int64_t> cashNow_{-1}, bankNow_{-1};
    unsigned long long moneyAt_ = 0;  // the frame of the next look
    std::atomic<bool> bankLock_{false};
    std::int64_t bankLocked_ = -1;
    unsigned long long bankLockAt_ = 0;
    struct Mark {
        bool set = false;      // a waypoint is on the map
        bool shown = false;    // and in front of the camera, at x, y (0 to 1)
        float x = 0.0f, y = 0.0f;
        float distance = 0.0f;  // metres, along the ground
    };
    Mark LastMark() const {
        Mark m;
        m.set = markSet_.load();
        m.shown = markShown_.load();
        m.x = markX_.load();
        m.y = markY_.load();
        m.distance = markDistance_.load();
        return m;
    }
    // The player's build without the gym: how much fatter and more muscular
    // than the character's own body (0 as it is), on the game's body controls;
    // held while on, and set again on a new character. Off: the character's own
    // values go back and ViceX leaves the body to the game.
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
    unsigned long long Updates() const { return updatesDone_.load(std::memory_order_relaxed); }  // of the game, since ViceX is in it
    // What ViceX's work costs on the game's thread, in microseconds per update
    // over the last second: all of it (-1: not known yet), a part of Work by
    // its order there, and the calls kept under an id.
    float UpdatesPerSecond() const { return updateRate_.load(std::memory_order_relaxed); }
    float WorkMicros() const { return workMicros_.load(std::memory_order_relaxed); }
    float PartMicros(int part) const {
        return part >= 0 && part < kWorkParts ? partMicros_[part].load(std::memory_order_relaxed) : 0.0f;
    }
    float HeldMicros(int id) const {
        return id >= 0 && id < kHeldIds ? heldMicros_[id].load(std::memory_order_relaxed) : 0.0f;
    }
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
        RemoveAmmo,        // every weapon carried: an empty magazine and no rounds
        ClearBounty,       // the bounty and the heat, and the wanted level to 0
        SixStars,          // the wanted level to 6 (the game's most is raised to 6)
        Refuel,            // the vehicle the player is in: every tank full
        NeonOn, NeonOff,   // the vehicle's neon lights
        NeonColor,         // a, b, c: red, green and blue, 0 to 255
        CleanPlayer,       // blood and dirt off the player
        GiveLoadout,       // word: the loadout's hash (joaat of its name)
        Relationship,      // a: Jason and Lucia's relationship (gta6/Relationship.h's levels)
        Mission,           // word: 0 skip the stage, 1 restart it, 2 restart the mission, 3 quit it, 4 skip to its end
        Dirt,              // a: the vehicle's dirt, 0 clean to 1 filthy
        NearestVehicle,    // the player into the nearest vehicle's driver's seat
        Stance,            // word: kStanceStand, Crouch, Low, Prone or Cower
        Flood,             // a: metres the sea goes up (0: back to normal, below 0 down)
        Outfit,            // word: the outfit's hash (0: a random one of the character's)
        Livery,            // word: the livery (paint design) of the vehicle the player is in, from 0
        Extra,             // word: the vehicle's extra (1 to 13) switched; kExtrasOn or kExtrasOff: all of them
        DismissGuards,     // the bodyguards ViceX made go away
        BankCash,          // word: dollars added to the bank account (not the wallet)
        WardrobeList,      // word: the wardrobe kind whose pieces to list for the player's body
        WardrobeWear,      // word: the catalog piece to put on the player
        WardrobeTakeOff,   // word: the piece to take off the player
        WardrobeWorn,      // what the player wears now, from the catalog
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
        Extra, Body,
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
    void DoVehicleJump(Refs& refs, float meters);
    void ClearSweep(bool vehicles, float radius);
    void DoVitals(bool fill, bool read);
    void DoSecond(bool bring);
    void DoBringLast();
    void DoCash(std::uint64_t amount);
    void StepRegen();
    void StepRunBoost();
    std::atomic<float> runBoost_{1.0f};
    std::atomic<float> jumpMetres_{11.5f};  // Super jump's height
    std::atomic<bool> jumpForward_{false};
    std::atomic<float> grip_{1.0f};
    std::atomic<bool> firstPerson_{false}, firstPersonCars_{false};
    bool viewOk_ = false;            // both places found, and the call goes to the switch
    std::uintptr_t viewCall_ = 0;    // the call's address
    std::int32_t viewRel_ = 0;       // its displacement, to the switch
    std::uint8_t* viewStub_ = nullptr;  // catches the component the call passes; never freed
    bool viewCatching_ = false;
    unsigned long long viewCatchFrame_ = 0, viewCaughtFrame_ = 0, viewOffFrame_ = 0;
    std::uintptr_t view_ = 0, viewTable_ = 0;  // the component and its vtable
    int viewState_ = 0;              // 0 nothing asked, 1 first person asked, 2 going back
    void FindView();
    bool ViewCatch(bool on);
    bool ViewAlive() const;
    void StepView(unsigned long long frame);
    std::atomic<bool> explosiveLanding_{false};
    struct Landing {
        bool watching = false;
        int frames = 0;      // updates since the take-off
        unsigned long long since = 0;  // the take-off, GetTickCount64
        float topZ = 0.0f;   // the highest the player got
    } landing_;
    void StepLanding();
    JumpLanding onFeet_;  // a super jump's landing, standing
    JumpFlight climb_;  // and its way up
    long long flightAt_ = 0;  // the last update's performance counter
    void StepOnFeet(unsigned long long frame);
    void StartFlight(const std::uint64_t* me, const float at[3], float metres, float vx, float vy);
    void StepFlight(const std::uint64_t* me, const float at[3]);
    std::atomic<bool> cashLock_{false};
    std::int64_t cashLocked_ = -1;      // the amount held, -1: none yet
    unsigned long long cashLockAt_ = 0;  // the next look, in frames
    unsigned long long gripAt_ = 0;  // GetTickCount64 of the last Grip push, 0: none
    struct {
        float integral = 0.0f, ramp = 0.0f, groundSpeed = 0.0f, sincePush = 99.0f;
        unsigned long long lastAt = 0;
    } boost_;
    std::atomic<bool> regen_{false};
    unsigned long long regenNext_ = 0, regenHitAt_ = 0;
    long long regenLast_ = -1;
    void StepCash();
    struct {
        std::uint64_t amount = 0;  // 0: nothing to try again
        unsigned long long at = 0;
    } cashRetry_;
    int cashTries_ = 0;
    wallet::Payment cashPaid_, bankPaid_;
    struct {
        std::int64_t amount = -1;  // -1: nothing to set
        int payments = 0, lowered = 0;
    } cashSet_;
    void StepCashSet();
    bool LowerCash(std::int64_t from, std::int64_t to);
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
    // The vehicles whose trackers are coming off (TrackerWork.h).
    struct Untracking {
        std::uint64_t car[2] = {};
        bool asked = false;  // by the player: the result is said on screen
        TrackerWork work;
    };
    std::vector<Untracking> untracking_;
    unsigned long long untrackAt_ = 0;
    std::atomic<int> trackerSaid_{0};
    void Untrack(const std::uint64_t* car, bool asked);
    void UntrackNow(const std::uint64_t* car, std::uintptr_t vehicle);
    void StepUntrack(unsigned long long frame);
    TrackerWork::Look LookForTrackers(std::uintptr_t vehicle, std::uintptr_t& items, std::vector<std::uint32_t>& handles);
    void TakeTrackersOff(const std::uint64_t* car);
    void TakeTrackersOffOldWay(std::uintptr_t vehicle, std::uintptr_t items, const std::vector<std::uint32_t>& handles);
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
    // What a script thread makes: a person like you, like the nearest, a bodyguard, someone to
    // play as, someone of a model, an object of a model.
    enum Make : int { kMakeLikeYou = 0, kMakeLikeNearest, kMakeGuard, kMakePlay, kMakeModel, kMakeObject, kMakeScene };
    void AskScript(int what, std::uint64_t model, std::uint32_t weapon = 0);
    // False when this script thread's program has no task type for it: ask again in another.
    bool DoPerson(int what, std::uint64_t model, std::uint32_t weapon);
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
    std::uintptr_t BodyStore(std::uintptr_t ped);  // the person's body controls, 0 when unknown
    // The pause menu's mission event `which` (0 skip the stage...): 1 sent, 0 not
    // taken, -1 no mission running. On the game's thread, inside Safely.
    int MissionEvent(int which);
    bool MissionRunning();
    void StepMissionSkip();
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
    void StepGrip();
    void StepArrest(unsigned long long frame);
    // The direct calls (GameActions.cpp, "Direct").
    void DoDirect(DirectOp op, const float value[3], std::uint64_t word);
    void StepDirect(unsigned long long frame);
    void ApplyHold(Hold hold, bool on, float value);
    std::uint32_t PlayerId() const;  // the player's entity id, 0 when none
    std::uintptr_t PlayerInventory() const;
    std::vector<std::uintptr_t> CarriedWeapons();
    // A weapon's ammo record, or 0 when it isn't what ViceX expects.
    std::uintptr_t AmmoRecord(std::uintptr_t weapon);
    std::vector<std::pair<std::uintptr_t, std::int32_t>> emptied_;  // records Remove all ammo emptied, and their totals
    std::uint64_t WeaponsSignature();
    void SetPedFlag(std::uintptr_t ped, int flag, bool on);
    bool HandleOf(std::uintptr_t entity, std::uint64_t ref[2]);
    void DoScanStats(bool all);
    // A stats scan, a slice each update (about 1 ms of the game's thread):
    // walking the map, then reading the values of what it kept. Read all at
    // once it held the game 2.2 s (VODKA log 2026-12-16), every 15 s while
    // the profile was shown.
    struct StatScan {
        bool on = false, all = false;
        int phase = 0;  // 0 walk the map, 1 read the values, 2 done
        std::uintptr_t table = 0;
        std::uint32_t groups = 0, nextGroup = 0;
        std::uint32_t scopes[5] = {};
        std::size_t most = 0, nextValue = 0;
        int restarts = 0, updates = 0;
        long long micros = 0;  // the game's thread's time, all slices together
        std::vector<direct::StatEntry> entries, good;
        std::vector<Stat> found;
    } scan_;
    // The profile's entries from the last walk, while the map stays the same:
    // later reads skip the walk and only read those values.
    std::vector<direct::StatEntry> statIndex_;
    std::uintptr_t statIndexTable_ = 0;
    std::uint32_t statIndexGroups_ = 0;
    void StepStats();
    // What ViceX's work on the game's thread costs each update, by part,
    // logged once a minute (the developer's rule: the menu must not cost frames).
    static constexpr int kWorkParts = 40;
    static constexpr int kHeldIds = 64;
    // The same over the last second, for the menu: written by the game's thread, read by ViceX's.
    long long partSecond_[kWorkParts] = {}, heldSecond_[kHeldIds] = {}, workSecond_ = 0, secondUpdates_ = 0;
    unsigned long long secondAt_ = 0;
    std::atomic<float> partMicros_[kWorkParts] = {}, heldMicros_[kHeldIds] = {};
    std::atomic<float> workMicros_{-1.0f}, updateRate_{0.0f};
    std::atomic<unsigned long long> updatesDone_{0};
    void PublishWork(unsigned long long nowMs);
    long long partTotal_[kWorkParts] = {}, partWorst_[kWorkParts] = {};
    long long workTotal_ = 0, workWorst_ = 0, workUpdates_ = 0;
    unsigned long long workMinuteAt_ = 0;
    void ReportWork();
    void StepScene();
    void StatsSlice(long long start, long long budget);
    bool ReadStat(const direct::StatEntry& entry, Stat& out);
    void FinishStats(bool ok);
    bool StatsMap(std::uintptr_t& table, std::uint32_t& groups, std::uint32_t* scopes);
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
    void FinishSpawned(unsigned long long frame);
    void LoadThenSpawn(std::uint64_t model, bool inside);
    void StepLoading();
    void ModelWork();  // in a script thread
    void CallSpawn(std::uint64_t model, bool inside);
    bool ChooseSpot(const std::uint64_t* car, Refs& refs);
    void SettleSpawned(const std::uint64_t* car, bool inFront);
    // Shots: whether the weapon in hand just fired (the time of its last shot moved),
    // where the camera looks at a person or vehicle, and an explosion of the
    // game's own code (ADD_EXPLOSION's when that's missing).
    bool ShotByTiming();
    // Whether what's in hand is thrown (a grenade): letting go of it isn't a shot.
    bool ThrowsIt(const std::uint64_t* me);
    void Ghost(const std::uint64_t* entity, bool through);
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
    bool weaponsPicked_ = true;   // false: Give all weapons still has to pick what fits
    int weaponsCarried_ = 0;      // what you already carried when it picked
    void PickWeapons();
    void StepWeapons();
    ShotClock shotClock_;                       // the game's thread: the weapon in hand and its last shot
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
    std::atomic<bool> scene_{false};
    bool playCameraSeen_ = false;  // the game's own camera was seen at work, so its absence means something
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
        bool inside = false, wasIn = false;
        int settle = 0;  // found and theirs: the tries left to put it in place (FinishSpawned)
        unsigned long long next = 0, until = 0;
        std::uint64_t were[2] = {};  // the vehicle you were in when it was asked: not the new one
        bool placed = false;         // where it goes is chosen (ChooseSpot)
        float at[3] = {};
        std::uint64_t heading = 0;
    } spawning_;
    struct Loading {
        std::uint64_t model = 0;  // 0: nothing
        bool inside = false, called = false;  // called: only letting the model go is left
        unsigned long long until = 0;
    } loading_;  // only while working_ is held
    enum ModelJob : int { kModelIdle, kModelAsk, kModelLetGo };
    std::atomic<int> modelJob_{kModelIdle};  // what ModelWork has to do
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
        unsigned long long nextGhost = 0;  // the update it's told again to go through things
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
    bool scriptChained_ = false;  // the host's jump was there first (HostJump.h)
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
        int what = 0;  // a Make
        std::uint32_t weapon = 0;
        // The task, held until it's done, and the script thread that holds it.
        alignas(16) std::uint64_t holder[4] = {};
        std::uint32_t thread = 0;
        bool guard = false;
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
    std::atomic<bool> guardsHold_{false}, guardsBring_{false};
    std::atomic<bool> recruitAsk_{false}, attackAsk_{false};
    std::uintptr_t ordered_ = 0;  // who the bodyguards were told to fight, 0: none
    std::uintptr_t AimedPed();
    void StepOrders();
    std::atomic<unsigned long long> markAt_{0};
    std::atomic<bool> markSet_{false}, markShown_{false};
    std::atomic<float> markX_{0.0f}, markY_{0.0f}, markDistance_{0.0f};
    unsigned long long nextMark_ = 0;
    void StepMark(unsigned long long frame);
    unsigned long long nextGuards_ = 0;
    // The build asked for (any thread) and the character it was last set on (the game's thread).
    std::atomic<bool> physiqueOn_{false};
    std::atomic<float> physiqueFat_{0.0f}, physiqueMuscle_{0.0f};
    std::atomic<int> physiqueAsked_{0};  // raised on each change
    int physiqueDone_ = 0;
    std::uintptr_t physiquePed_ = 0;
    std::map<std::uint32_t, float> physiqueBase_;     // the character's own values
    std::map<std::uint32_t, float> physiqueWritten_;  // what ViceX wrote, held
    std::map<std::uint32_t, std::pair<int, unsigned long long>> physiqueFights_;  // put back: times, since frame
    std::set<std::uint32_t> physiqueLetGo_;           // left to the game's animation
    std::atomic<bool> physiqueHeld_{false};           // something written to hold
    struct PhysiqueStore {
        std::uintptr_t store = 0, list = 0, values = 0;
        std::uint32_t count = 0;
        std::vector<std::pair<std::uint32_t, std::uint32_t>> slots;  // our controls: id, slot
        std::uint32_t lowest = 0xFFFFFFFF, highest = 0;
        unsigned long long until = 0;  // looked up again from this frame
    } physiqueStore_;
    // Missions/Skip mission: one stage skip every kMissionSkipEveryMs until the
    // mission is over, at most kMostMissionSkips.
    static constexpr unsigned long long kMissionSkipEveryMs = 3000;
    static constexpr int kMostMissionSkips = 40;
    static constexpr int kMissionSkipRefusals = 10;
    struct MissionSkip {
        int skips = 0;
        int refused = 0;
        unsigned long long nextAt = 0;
    } missionSkip_;
    std::atomic<bool> missionSkipping_{false};
    unsigned long long nextPhysique_ = 0;
    std::atomic<bool> personWatch_{false};
    Owning own_;                         // the game's thread only
    std::atomic<bool> owning_{false};    // own_ has steps left
    std::vector<std::pair<std::uint32_t, std::string>> vehicleNames_;  // by name hash, sorted; under lock_
    std::atomic<bool> stopping_{false};
    HANDLE heatThread_ = nullptr;
    std::atomic<int> heatAsk_{0};
    static DWORD WINAPI HeatThread(void* self);
    void RunPoliceRecords(int what);  // the type search ends early (Remove)

    // ---------- GameActionsExtras.cpp (the game's thread) ----------
    std::array<std::atomic<unsigned long long>, kToyCount> toyAt_{};
    std::atomic<unsigned long long> toysAt_{0};
    std::array<bool, kToyCount> toyOn_{};
    bool toysOn_ = false;  // one was on last update: ended properly before ViceX rests
    bool ToyAsked(Toy toy) const { return Recent(toyAt_[static_cast<std::size_t>(toy)]); }
    bool EachFrame(unsigned long long frame) const;  // a step that needs every update has something to do
    struct Thing {
        std::uint64_t ref[2] = {};
        unsigned long long due = 0;
    };
    std::vector<Thing> frozen_, floating_, zombies_, blasts_;  // blasts_: vehicles to blow up at `due`
    struct Rioter {
        std::uint64_t ref[2] = {}, target[2] = {};
        unsigned long long due = 0;  // not told again before
    };
    std::vector<Rioter> rioters_;
    std::atomic<bool> riotOnYou_{false};
    std::vector<std::uint64_t> burned_, wrecks_;               // by the reference's id
    struct Held {
        bool on = false, vehicle = false;
        std::uint64_t ref[2] = {};
        unsigned long long until = 0;  // not picked again before
    } held_;
    struct Meteor {
        float at[3] = {}, ground = 0.0f;
        int smoke = 0;
    };
    std::vector<Meteor> meteors_;
    struct Swirl {
        bool placed = false;
        float at[3] = {}, heading = 0.0f, time = 0.0f;
        std::vector<int> smoke;
    } tornado_, hole_;
    unsigned long long toyTick_ = 0;
    float lastFire_[3] = {};
    struct Camera {
        bool on = false, failed = false, checked = false, held = false;
        std::int32_t id = -1;
        float at[3] = {};
        std::uint64_t me[2] = {};
        std::uint32_t thread = 0;  // the game's script it belongs to
        unsigned long long tick = 0, frame = 0, asked = 0;
    } cam_;  // only while working_ is held
    enum CameraJob : int { kCameraIdle, kCameraStart, kCameraFocus, kCameraEnd };
    std::atomic<int> cameraJob_{kCameraIdle};  // what CameraWork has to do
    std::atomic<float> cameraSpeed_{15.0f};
    struct Slam {
        int step = 0;  // 1 rising, 2 coming down
        unsigned long long until = 0;
        float lastZ = 0.0f;
    } slam_;
    std::uint64_t picked_[2] = {}, object_[2] = {};  // One person's and Objects'
    std::vector<std::pair<std::uint32_t, std::int16_t>> things_;  // the catalog's items by kind, read once
    std::vector<Answer> answers_;              // under lock_
    std::vector<std::uint32_t> loadoutWant_;   // under lock_
    unsigned long long loadoutAt_ = 0;         // given at this update, once the old ones went
    struct Build {
        std::uint64_t model = 0;
        std::vector<std::uint32_t> parts;
    } carWant_;  // under lock_
    struct Fitting {
        std::uint64_t car[2] = {};
        std::vector<std::uint32_t> parts;
        std::size_t at = 0;
        unsigned long long next = 0;
    } fitting_;
    enum : int { kBodyYours = 0, kBodyGoing, kBodyAway, kBodyReturning, kBodyLooking, kBodyReadying };
    struct Body {
        int step = kBodyYours;
        std::uint64_t yours[2] = {}, now[2] = {}, to[2] = {};
        bool nowMade = false, toMade = false;  // ViceX made them (else they were in the world)
        std::uint32_t theirGroup = 0;
        unsigned long long until = 0, next = 0;
        int tries = 0;
        bool swap = false;            // to the story's other character: nobody is hidden, and it's over once it's done
        std::uint32_t wanted = 0;     // who that is
        float at[3] = {}, heading = 0.0f;
    } body_;
    std::atomic<bool> playingAs_{false};
    void DoExtra(ExtraOp op, std::uint64_t word, std::uint32_t second);
    void StepExtras(unsigned long long frame);
    void StepToys(unsigned long long frame);
    void EndToy(Toy toy);
    void StepCamera(unsigned long long frame, bool on);
    void CameraWork();  // in a script thread
    void ToyTelekinesis(Refs& refs, unsigned long long frame);
    void ToySuperPunch(Refs& refs, const float me[3], bool first);
    void ToyIgnition(Refs& refs);
    void ToyFireTrail(Refs& refs, const float me[3], bool first);
    void ToyChain(Refs& refs, unsigned long long frame, bool first);
    void ToyMeteors(const float me[3], unsigned long long frame, float dt);
    bool PlaceSwirl(Refs& refs, const float me[3], Swirl& s, float forward, float up);
    void ToyTornado(Refs& refs, const float me[3], unsigned long long frame, float dt);
    void ToyBlackHole(Refs& refs, const float me[3], unsigned long long frame, float dt);
    void ToyEarthquake(Refs& refs, const float me[3]);
    void ToyAntiGravity(Refs& refs, const float me[3]);
    void ToyZombies(Refs& refs, const float me[3], unsigned long long frame);
    void ToyCarRain(Refs& refs, const float me[3]);
    void ToyRiot(Refs& refs, const float me[3], unsigned long long frame);
    void StepSlam(unsigned long long frame);
    void StepBody(unsigned long long frame);
    void StepFitting(unsigned long long frame);
    void GunShot(Refs& refs, unsigned long long frame);
    void DoShockwave(float radius, float strength);
    void DoPersonAct(PersonAct act);
    void DoObjectAct(ObjectAct act);
    void PickObjectAimed();
    void AskBody(const std::uint64_t to[2], bool made);
    void AskControl();
    void DoBody();  // in a script thread
    void KnockOut(const std::uint64_t ref[2]);
    void HideBody(const std::uint64_t ref[2], bool hide);
    void LeaveBody(const std::uint64_t ref[2], bool made);
    bool Exists(const std::uint64_t ref[2]);
    // Whether the game has what a person's fighting is built on. Told to fight
    // without it, the game leaves them half made and crashes a moment later.
    bool CanFight(std::uintptr_t ped);
    bool Yes(std::uint64_t hash, const std::uint64_t* args, int count);  // a native that answers yes or no
    int Near(const float center[3], bool vehicles, float radius, Around* out, int most);
    bool AimedThing(bool people, bool vehicles, float reach, Around& out, bool& vehicle);
    bool Spared(Refs& refs, const Around& a);  // the other character, bodyguards, your own hidden body
    bool StoryOwned(const std::uint64_t ref[2]);
    void Push(const Around& a, bool vehicle, float vx, float vy, float vz);
    float GroundUnder(float x, float y, float z);
    struct Puff {
        bool used = false, over = false;  // over: to be taken away
        int handle = 0;  // the game's; 0 not started yet, -1 it couldn't
        float at[3] = {}, scale = 1.0f;
    };
    std::array<Puff, 32> smokes_{};  // 4 meteors, 16 of the tornado, 10 of the black hole; only while working_ is held
    std::atomic<int> smokesAsked_{0};
    int Smoke(const float at[3], float scale);  // 0: no room, or no way to a script thread
    void SmokeWork();  // in a script thread
    void MoveSmoke(int smoke, const float at[3]);
    void EndSmoke(std::vector<int>& smoke);
    void SafeLanding();  // unhurt for about ten seconds, then as God mode says
    bool ReadThings();
    bool ReadWeapons();
    bool GiveItem(std::uint32_t item);
    void QueueWeapons(const std::vector<std::uint32_t>& want, bool pick);
    struct CarParts {
        std::vector<std::uint32_t> slots, fitted;
        std::vector<std::pair<std::uint32_t, int>> parts;  // the part, its slot's place in `slots`
    };
    bool ReadParts(CarParts& out, bool parts);
    // `amount` of an item into the inventory through the game's own transaction
    // (def: the slot's definition, 0 for any); inside Safely. What went in, or -1.
    // `into`: only a place of this kind, of one of these owners (a weapon's part).
    struct Into {
        std::uint32_t slot = 0;
        std::vector<std::array<std::uint64_t, 2>> owners;
        bool full = false;                       // a place was there, with something in it
        std::array<std::uint64_t, 2> owner{};    // whose place it was
    };
    std::int64_t PayIn(std::uintptr_t wallet, std::uint32_t item, std::int64_t amount, std::uintptr_t def, std::uint32_t& parts,
                       Into* into = nullptr);
    void Tell(Answer&& answer);

    // ---------- GameActionsMore.cpp ----------
    std::atomic<float> brakeTimes_{0.0f};
    std::atomic<bool> brakeHeld_{false};
    unsigned long long brakeAt_ = 0;
    void StepBrakes();
    // The vehicle you drive, rolling on its wheels: how it moves, which way it
    // faces and how fast it goes that way. False: not at the wheel, in the air or in water.
    struct Rolling {
        float v[3] = {}, f[3] = {}, speed = 0.0f;
    };
    bool ReadRolling(Refs& refs, Rolling& out);
    std::atomic<bool> cruiseOn_{false}, gasHeld_{false}, cruiseBrake_{false};
    std::atomic<float> speedLimit_{0.0f};
    bool CruiseAsked() const { return cruiseOn_.load() || speedLimit_.load() > 0.0f; }
    float cruiseSpeed_ = 0.0f;  // held once the accelerator is let go, 0: nothing to hold
    std::uint64_t cruiseCar_ = 0;
    unsigned long long cruiseAt_ = 0;
    void StepCruise();
    std::atomic<unsigned long long> lifeAt_{0}, returnAt_{0}, airAt_{0};
    std::atomic<int> life_{kLifeUnknown};
    std::atomic<bool> inAir_{false};
    unsigned long long nextLife_ = 0;
    struct Fall {
        bool waiting = false;               // you fell at `at`, and go back once you're up again
        float at[3] = {};
        unsigned long long when = 0, upSince = 0;
    } fall_;
    bool dead_ = false;
    bool LifeDue(unsigned long long frame) const {
        return Recent(airAt_) || ((Recent(lifeAt_) || Recent(returnAt_)) && frame >= nextLife_);
    }
    void StepLife(unsigned long long frame);
    std::array<std::atomic<int>, 4> accuracy_{100, 100, 100, 100};
    bool AccuracyChanged() const {
        return std::any_of(accuracy_.begin(), accuracy_.end(), [](const auto& a) { return a.load() != 100; });
    }
    std::atomic<unsigned long long> aimAt_{0};
    std::atomic<bool> aimHead_{true};
    std::atomic<float> aimDegrees_{6.0f};
    unsigned long long nextAim_ = 0;
    void AimAssist(Refs& refs);
    std::uint32_t WeaponInHand();
    std::atomic<int> spawnLimit_{0};
    void TrimSpawned(const std::uint64_t* driven, const std::uint64_t* newest);
    std::atomic<bool> dressOther_{false};
    std::vector<std::uint32_t> lookWant_;  // under lock_
    std::array<std::atomic<float>, 3> cameraWant_{};
    std::uint64_t lastObject_[2] = {};     // the one picked before
    std::vector<std::array<std::uint64_t, 2>> nearObjects_;
    void DoAttach(bool toCar);
    void DoDetach();
    void PickObject(const std::uint64_t ref[2]);
    void ListObjects(Answer& answer);
    void Animate(std::uint32_t scenario, std::uint32_t who);
    void DoSwap();
    void StepSwap(unsigned long long frame);
    // A vehicle being put upright, looked at again a moment later.
    struct Righting {
        std::uint64_t car[2] = {};
        unsigned long long next = 0;  // the frame to look at it, 0 none
        int tries = 0;
    };
    void DoPutUpright();
    void StepPutUpright(unsigned long long frame);
    Righting righting_;
    // The autopilot (AutoDrive.h).
    void DoDrive(ExtraOp op);
    void StepDrive();
    void TellDrive(autodrive::Event event);
    autodrive::Driver driver_;
    autodrive::Style driveStyle_;  // under lock_
    std::atomic<bool> driving_{false}, wheelHeld_{false};
    unsigned long long driveStoppedAt_ = 0, driveLookAt_ = 0, driveOrderAt_ = 0;  // GetTickCount64; a line for the log
    // The wheel given back: whether the vehicle's own order really went, looked
    // at again a moment later. Each order by where its class is in the image.
    struct HandBack {
        std::uint64_t before = 0, driving = 0;  // the order it had with you, and with the autopilot
        std::uint64_t car[2] = {};
        unsigned long long due = 0;             // GetTickCount64; 0 nothing to look at
        int tries = 0;
    };
    HandBack handBack_;
    std::uint64_t VehicleOrder();               // your vehicle's own order now, 0 none
    void StepHandBack(unsigned long long now);
    std::atomic<bool> uprightFailed_{false};
    bool SwitchingNow();  // the game's own switch, or its screen faded out
    bool StoryPed(std::uint32_t character, bool bring, std::uint64_t out[2]);
    std::uint32_t CharacterOf(const std::uint64_t ref[2]);  // kJason, kLucia or 0
    static constexpr std::uint32_t kJason = 0x072B3FF4, kLucia = 0xD058819F;
    // The names for the search, read a little on each update.
    struct Naming {
        bool on = false, done = false;
        std::size_t at = 0;
        std::vector<NamedPiece> list;  // kind: kNamedWeapon, kNamedItem + its kind, kNamedClothes + its kind
    } naming_;
    void StartNames();
    void StepNames();

    // ---------- GameActionsScenes.cpp ----------
    std::atomic<unsigned long long> momentAt_{0};
    unsigned long long nextMoment_ = 0;
    Surroundings moment_;  // under lock_
    std::atomic<int> spawnsFound_{0};
    std::atomic<float> objectStep_{0.5f}, objectTurn_{15.0f};
    struct PutObject {
        std::uint64_t ref[2] = {};
        bool still = false;
    };
    std::vector<PutObject> put_;  // the objects ViceX made, oldest first
    std::vector<SceneObject> sceneWant_;  // under lock_
    std::atomic<bool> sceneOn_{false};
    struct SceneWork {
        std::vector<SceneObject> want;
        std::size_t at = 0, made = 0;
        bool asked = false;
        unsigned long long askedAt = 0;
    } sceneWork_;
    void StepMoment(unsigned long long frame);
    void RememberObject(const std::uint64_t ref[2], bool still);
    void ForgetObject(const std::uint64_t ref[2]);
    PutObject* ObjectPut(const std::uint64_t ref[2]);  // nullptr: not one of ViceX's
    void PlaceObject(const std::uint64_t ref[2], const float at[3]);
    void NudgeObject(ObjectAct act);
    bool DeleteObject(const std::uint64_t ref[2]);
    void DoSceneRead();
    void DoSceneClear();
    void DoSceneLoad();
    void StepScenes();
    void SceneObjectMade(const std::uint64_t ref[2]);
    bool ScenePlace(float at[3]) const;  // where the object being made goes

    // ---------- GameWeaponParts.cpp ----------
    struct ItemRecord {
        alignas(16) std::uint8_t bytes[128] = {};
        std::uint32_t U32(int at) const {
            std::uint32_t v = 0;
            std::memcpy(&v, bytes + at, 4);
            return v;
        }
        std::uint32_t Item() const { return U32(0x10); }
        std::uint32_t Slot() const { return U32(0x24); }
        bool Fitted() const { return bytes[0x28] != 0; }
        std::uint32_t Children() const { return std::min<std::uint32_t>(U32(0x38), 8192); }
        std::array<std::uint64_t, 2> Id() const {
            std::array<std::uint64_t, 2> id{};
            std::memcpy(id.data(), bytes, 16);
            return id;
        }
    };
    using ItemId = std::array<std::uint64_t, 2>;
    struct GunPart {
        std::uint32_t item = 0, slot = 0;
        bool fitted = false;
        ItemId id{}, parent{};
    };
    int InventoryId();
    bool ItemAt(int inventory, const ItemId& id, ItemRecord& out);
    bool ChildAt(int inventory, const ItemId& id, std::uint32_t child, ItemRecord& out);
    bool CharacterItem(int inventory, ItemId& out);
    bool FindGun(int inventory, std::uint32_t weapon, ItemId& gun);
    void PartsOf(int inventory, const ItemId& gun, std::vector<GunPart>& parts);
    void EquipItem(int inventory, const ItemId& id, bool on, std::uint32_t slot);
    enum class Booked { Yes, Full, NoPlace, Failed };
    Booked BookPart(std::uint32_t part, std::uint32_t slot, const ItemId& gun, const std::vector<GunPart>& parts, ItemId& owner);
    bool AddBeside(int inventory, std::uint32_t part, std::uint32_t slot, const ItemId& owner);
    void ReadLoadoutParts(const std::vector<std::uint32_t>& weapons, std::vector<std::uint32_t>& out);
    bool CanGunParts() const;
    std::vector<std::uint32_t> gunPartsWant_;  // under lock_
    std::array<std::uint32_t, 2> characterSlot_{};  // Jason's and Lucia's place in the inventory
    struct GunWork {
        std::vector<std::uint32_t> want;  // weapon, slot, part
        std::size_t at = 0;
        unsigned long long next = 0;
        int step = 0, tries = 0, fitted = 0, missed = 0;
        std::uint32_t weapon = 0, redraw = 0;
        ItemId gun{}, owner{};
    } gunWork_;
    void StepGunParts(unsigned long long frame);

    // ---------- GameTraining.cpp ----------
    struct TrainingPlace {
        std::uintptr_t map = 0;
        std::uint32_t entry = 0;
    };
    struct TrainingSearch {
        bool on = false;
        std::uintptr_t base = 0, size = 0, at = 0;
        std::array<TrainingPlace, 2> found{}, bound{};
        std::array<bool, 2> doubtful{};
        std::uint32_t set = 0;   // the change waiting for the search
        bool wantSet = false;
    } training_;
    bool StoryArena(std::uintptr_t& base, std::uintptr_t& size) const;
    std::uintptr_t TrainingRecord(const TrainingPlace& place, int who) const;  // 0: not there
    void StepTraining();
    void DoTraining(bool set, std::uint32_t what);
    void TellTraining();
    bool WriteTraining(int who, int skill, int level);
    void SyncTraining(int who, int skill, int from, int to);
};

}  // namespace vicex::gta6
