// GTA VI's own functions and tables, used directly where its script natives
// don't work (the nearby lists fault; the weapon natives do nothing).
//
// The addresses are those of build 1.0.2.1 that menyoo-dx12 documented (its
// RVA table). ViceX doesn't trust them blindly: each function is checked by its
// first code bytes (`Check`), and a group of options only shows when all of
// its functions check out. What each function takes is written next to it;
// the code that calls them is ViceX's own (GameActions.cpp).
//
// The pure parts (positions in 32 m cells, the camera's projection, the pool
// slots, the vehicle kinds) take plain values so the tests can check them.
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

#include "gta6/GameMemory.h"

namespace vicex::gta6::direct {

// ---------- Where things are (offsets in the image) ----------

// Globals: pointers to the entity pools, the player, the camera.
constexpr std::uint32_t kPedPool = 0xABB6918;
constexpr std::uint32_t kVehiclePool = 0xABBE8C8;
constexpr std::uint32_t kObjectPool = 0xABBE2E8;
constexpr std::uint32_t kLocalPlayerPed = 0xAB56E38;
constexpr std::uint32_t kCurrentVehicle = 0xAB760C8;
constexpr std::uint32_t kCamera = 0xA02CF40;     // right, forward, up (float[4] each), position packed at +0x30
constexpr std::uint32_t kCameraFov = 0xA02CF90;  // vertical field of view, degrees
constexpr std::uint32_t kMaxWantedLevel = 0xA0206CC;
constexpr std::uint32_t kStatsInterface = 0xA922F98;
constexpr std::uint32_t kWeaponInfoTable = 0xAAE38B8;
constexpr std::uint32_t kItemInfoBase = 0xAB83EC0;
constexpr std::uint32_t kItemInfoTable = 0xA922FC0;  // the item table: laid out as the weapon table
constexpr std::uint32_t kNightVisionFlag = 0x7659800;
constexpr std::uint32_t kThermalFlag = 0x8528160;
constexpr std::uint32_t kRelationship = 0xA94B7A8;  // Jason and Lucia's relationship manager (pointer)
constexpr std::uint32_t kUiEvents = 0x74FC240;      // the UI's script event manager (pointer)
constexpr std::uint32_t kInventories = 0xA922BD8;   // the inventories' manager (pointer)
constexpr std::uint32_t kInventoryLock = 0xAAD44E0;
constexpr std::uint32_t kNoTransaction = 0xAB3CD80; // u32: the id of no transaction
constexpr std::uint32_t kStoryArena = 0xABCE178;    // the story scripts' memory: where (pointer)...
constexpr std::uint32_t kStoryArenaSize = 0xABCE1B0;  // ... and how much (u64)
constexpr std::uint32_t kStoryMapType = 0xABC4750;  // what a map in it starts with (an address in the image)
constexpr std::uint32_t kWaterManager = 0x92DB3B0;  // the water (pointer): quads at +0, count (u16) at +8
constexpr std::uint32_t kWaterOffset = 0xA91D744;   // a height added to all water (f32), kept at 0
// The model table: a bitset of the models that exist, an array of pointers to
// their infos (`stride` apart) and a hash map from a model's 64-bit key to its index.
constexpr std::uint32_t kModelArray = 0x76D5C98;
constexpr std::uint32_t kModelStride = 0x76D5CA0;
constexpr std::uint32_t kModelBitset = 0x76D5CC0;
constexpr std::uint32_t kModelBuckets = 0x76D5CD0;
constexpr std::uint32_t kModelBucketCount = 0x76D5CD4;

// An entity: its model info at +0x20, physics at +0x38, its axes at
// +0x40/+0x50/+0x60, its position packed at +0x70 (four words) and its id at +0x9C.
constexpr std::uint32_t kEntityModel = 0x20;
constexpr std::uint32_t kEntityPhysics = 0x38;
constexpr std::uint32_t kEntityRight = 0x40;
constexpr std::uint32_t kEntityForward = 0x50;
constexpr std::uint32_t kEntityPosition = 0x70;
constexpr std::uint32_t kEntityId = 0x9C;

// Names the game hands its inventory and wanted code (hashes).
constexpr std::uint32_t kGiveLoadoutReason = 0x066532DD;
constexpr std::uint32_t kWeaponAddReason = 0xE5191663;
constexpr std::uint32_t kAddItemReason = 0xBC9403C8;
constexpr std::uint32_t kRemoveWeaponReason = 0x8F86DE4F;
constexpr std::uint32_t kWeaponCategory = 0x26A8A803;
constexpr std::uint32_t kWeaponCategory2 = 0x4DD307D3;
constexpr std::uint32_t kDefaultSlot = 0xA1212100;
constexpr std::uint32_t kExpressionPrefix = 0x833288FB;  // the body's shapes' keys: this << 32 | the shape
// A person's body controls (fat and muscle per body part): the entity of its
// ECS id -> component slots picked by three type indices (u8 globals at these
// RVAs) -> a parameter store. Its controls: +0x20 a list of 12-byte entries
// {id, type, .., u16 slot at +0xA}, +0x50 their count, +0x68 the values by slot.
// From the research of KLVS and Z-ROX, through the Modmee Character Editor.
constexpr std::uint32_t kBodyTypeEntity = 0xABC3B18;
constexpr std::uint32_t kBodyTypeObject = 0x99A9FE8;
constexpr std::uint32_t kBodyTypeStore = 0xA95DF30;
constexpr std::uint32_t kBodyControlType = 0x2DEEFADD;
constexpr std::uint32_t kGroupCompanion = 0x880E50D5;    // the relationship group of the player's companions

// ---------- The functions, each with its first bytes ----------

enum class Fn : int {
    ScriptHandle,       // (CEntity*, u64 out[2], 2): the entity's reference for natives
    EntityFromHandle,   // (u32 handle) -> CEntity*
    PedInventory,       // (u32 entity id) -> the ped's inventory; weapons at +0x190
    AddWeapon,          // (inventory+0x190, u32* transaction, desc[0x90], zeroes[0x110])
    AddWeaponAmmo,      // (inventory+0x190, u32* transaction, u32 weapon, i64 amount, u32 reason)
    RemoveAllWeapons,   // (CPed*)
    RemoveCategory,     // (inventory, u32* transaction, u32 category, u32 reason)
    SetPedInfiniteAmmo, // (inventory+0x190, u8)
    SetPedInfiniteClip, // (inventory+0x190, u8)
    SetWeaponInfinite,  // (CWeapon*, u8)
    WeaponManager,      // (u32 entity id) -> the ped's weapon manager
    CurrentWeapon,      // (manager+0x1410, 0) -> CWeapon*
    WeaponFromSlot,     // (slot entry) -> CWeapon*
    SetAmmoInClip,      // (CWeapon*, i32 count, -1)
    PedAmmo,            // (u32 entity id) -> the ped's ammo component; no reload: bit 11 at +0x15D4
    PedDamage,          // (CPed*) -> the ped's damage component; multipliers at +0xCB8 and +0xCB4
    AddExplosion,       // (args[0x160], 0, 0)
    ExplosionPart,      // constructor of the part at args+0x90
    SetWantedLevel,     // (CPed*, i32 level, 1, 1, 1)
    ClearBounty,        // ()
    PedConfigFlags,     // (u32 entity id) -> the ped's flags component
    PedNetPlayer,       // (u32 entity id, 0, 0) -> the player's network object; wanted floor at +0xB224
    WantedComponent,    // (u32 entity id) -> the wanted component; level at +0x5F2C
    StatIsValid,        // (StatId*) -> u8
    StatGetInt,         // (StatId*) -> i32
    StatGetFloat,       // (StatId*) -> f32
    StatSetInt,         // (StatId*, i32, 1) -> u8
    StatSetFloat,       // (StatId*, f32, 1) -> u8
    VehicleFuel,        // (u32 entity id) -> the fuel component; tanks: count +0xC4, array +0xC8 (0x14 each)
    FillFuelTanks,      // (u32 count, tanks*, f32 fraction)
    FuelRate,           // (u64 ref[2], f32 rate)
    VehicleNeonColor,   // (u64 ref[2], u32 r, u32 g, u32 b)
    VehicleEngine,      // (u32 entity id) -> the engine component (neon at +0x278)
    VehicleNeonFlags,   // (engine component, u8 state[48])
    ReduceGrip,         // (u64 ref[2], u8)
    NightVision,        // (u8)
    Thermal,            // (u8)
    Unfreeze,           // (CEntity*)
    SetVelocity,        // (physics, u32 entity id, float[4]*, 1)
    PedCleanDamage,     // (CPed*)
    GiveLoadout,        // (u32* transaction, CPed*, u32 loadout, u32 reason, 0, u64 zeroes[8], u64 zeroes[8])
    RelSetTier,         // (i32 tier 0-3): Jason and Lucia's relationship
    RelSetScore,        // (i32 score 0-100, 0)
    RelFreeze,          // (): held where it is (byte +0x191 of the manager)
    RelFrosty,          // (): broken off (byte +0x190)
    RelMaxCap,          // (i32)
    RelMinFloor,        // (i32)
    RelThreshold,       // (u32 tuning hash) -> i32
    RelGetTier,         // () -> i32
    RelGetScore,        // () -> f32
    UiEvent,            // (manager, u32 channel, payload[24]) -> u8
    ActiveMission,      // () -> u32: the mission running, 0 none
    VehicleDirt,        // (u32 entity id) -> the dirt component
    SetDirt,            // (dirt component, f32 0-1, 2, 0, 1, 0)
    PedIntoVehicle,     // (CPed*, CVehicle*, 0, i32 seat)
    VehicleLock,        // (u64 ref[2], u32 0 unlocked)
    VehicleSeats,       // (u32 entity id) -> seats; the driver's seat (i8) at +0x40
    EngineOn,           // (u64 ref[2], u8)
    ClearTasks,         // (CPed*)
    SeaState,           // (i32 0-12, -1 the weather's)
    PedStance,          // (CPed*, u32 0 standing 1 crouch 2 low 4 prone, u8 now)
    Cower,              // (ped ref, i32 ms, null ref, 0)
    ClearAllTasks,      // (CPed*, 1, 1): primary and secondary tasks
    SetExpression,      // (CPed*, u64 key, f32): one of the body's shapes (kExpressionPrefix << 32 | its hash)
    ApplyExpressions,   // (CPed*): the shapes set again on the body
    OutfitLookup,       // (handle[12]*, u32 model id, u32 outfit) -> handle*; the handle's first word 0: none
    OutfitRandom,       // (handle[12]*, u32 model id, null) -> handle*
    OutfitApply,        // (u32 token[4]*, CPed*, 2, handle*, 0, zeroes[32]*)
    SetLivery,          // (u64 ref[2], u32 livery)
    GetLivery,          // (u64 ref[2]) -> u8
    Variation,          // (CVehicle*) -> the variation component; set when +0x700 is
    ApplyVariation,     // (variation component, 1)
    ExtraComp,          // (u32 entity id) -> the extras component; extras on in the u32 at +4
    ExtraOn,            // (u64 ref[2], u32 extra)
    ExtraOff,           // (u64 ref[2], u32 extra)
    RelGroup,           // (u64 ref[2], u32 group)
    RelGroupDefault,    // (u64 ref[2], u32 group)
    AddToGroup,         // (player CPed*, CPed*, 1, 0)
    FollowOffset,       // (ped ref, leader ref, f32 xyzw*, f32 2.5, -1, f32 2.2, 1, 0)
    CombatPed,          // (ped ref, target ref, 0, 16, i32 ms, 0)
    EquipWeapon,        // (CPed*, u32 weapon, 1, 0, 1, 1, 0)
    ProofComp,          // (CEntity*) -> the damage proofs component (made when missing)
    ProofFlag,          // (component, u32 flag, u8)
    DestroyEntity,      // (CEntity*, 0)
    MetaPedComp,        // (u32 entity id) -> the person's body and clothes component, 0 when none (animals)
    InvCreateBatch,     // (inventory, u32 reason, 0, 0) -> a batch of inventory transactions
    LoadoutAddToTx,     // (loadout weapon[0x30]*, CPed*, 0, u8 entry[0x20]*, batch, 1, u32 reason)
    InvSubmitBatch,     // (inventory, u32* transaction, batch*)
    TaskPin,            // (u64 holder[4]*, task): a strong handle to a script task, its id in holder's first word
    TaskUnpin,          // (u64 holder[4]*, null): lets it go; only once the task is done
    EntityFromId,       // (u32 ECS id) -> the entity behind a ped's id (+0x9C)
    SetBodyControl,     // (store, u32 control, f32): one of the body's controls (kBodyTypeEntity)
    // Money paid in the game's own way, as a deposit (the method Kerosene 0.12
    // documents; its #98 and #125): the bank takes money only from a transaction.
    InventoryReady,     // (u32 owner id [owner+0xC], [owner+0x10]) -> nonzero once the inventory can take items
    SlotDef,            // (u32 slot hash) -> the slot's definition
    MoneySplit,         // (wallet, u32 currency, i64 amount, parts*, slot definition, 0) -> u8: the amount over the account's stacks
    TxRequestInit,      // (request[0x200], u32 currency, i64 amount, part*, u32 count, 0, u32 reason, data[16]*, 0, 1)
    TxAddRequest,       // (batch, request*, 0)
    TxRequestFree,      // (request*)
    GameFree,           // (memory): the game's own free, for a parts list it grew
    BankBalance,        // () -> i64: the played character's bank balance
    CashBalance,        // () -> i64: the played character's cash in hand
    // The wardrobe (Kerosene's wardrobe research, 1.0.2.1): a catalog piece's key for a body, loaded, then put on.
    ItemKey,            // (u8 key[16], u32 item, u32 gender, u32 pack 0): item +0, pack +4; zeroed when no version for that body
    AssetResident,      // (const key*) -> u8: the piece is loaded
    AssetRequest,       // (key* out, const key*, 0, const float pos[4] (16-aligned), delegate[32]*, delegate[32]*)
    RemoveMetaItem,     // (u32 ECS id (+0x9C), u32 item, u32 0): takes a piece off
    GameText,           // (u32 label hash, u8 0) -> const char*: the label's text in the game's language, null when none
    ModSlots,           // (u32 vehicle entity id, List*): the slots of its mod parts (u32 hashes)
    ModSlotItems,       // (u32 vehicle entity id, u32 slot, List*): the parts that fit it
                        // List: {u32 room, u32 count, u32* at}; `at` freed with GameFree
    // An item added beside another in the same place (Kerosene's notes, after Maxello1's request; a weapon's parts).
    InvFind,            // (manager, i32 inventory id) -> the inventory, under kInventoryLock
    AddRequestInit,     // (request[0x200]*)
    AddRequestFill,     // (fields*, request*): see AddFields in GameWeaponParts.cpp
    AddReasonOk,        // (u32 reason) -> u8
    AddRequestSubmit,   // (inventory, u32* transaction, request*, u8 0); freed with TxRequestFree
    VehicleMind,        // (u32 vehicle entity id) -> what drives it: its two lists of orders at +0x78 and +0x90, 0 when none
    PedCombatBase,      // (u32 ped entity id) -> what the game builds a person's fighting on, 0 when they have none (yet)
    LockEnter,          // (lock*)
    LockLeave,          // (lock*)
    Count,
};
constexpr int kFnCount = static_cast<int>(Fn::Count);

struct FnSpec {
    Fn fn;
    std::uint32_t rva;
    const char* code;  // its first bytes; ?? is any byte
};
const FnSpec* Specs();  // kFnCount of them, in Fn's order

// Which functions are what ViceX expects in this game's image.
class Functions {
public:
    // Reads each function's first bytes (any thread). Returns how many check out.
    int Check(const GameImage& image);
    bool Has(Fn fn) const { return address_[static_cast<int>(fn)] != 0; }
    bool HasAll(std::initializer_list<Fn> fns) const {
        for (Fn fn : fns) {
            if (!Has(fn)) return false;
        }
        return true;
    }
    std::uintptr_t At(Fn fn) const { return address_[static_cast<int>(fn)]; }
    // After a fault inside it: not called again until the game restarts.
    void Disable(Fn fn) { address_[static_cast<int>(fn)] = 0; }
    template <typename F>
    F As(Fn fn) const {
        return reinterpret_cast<F>(At(fn));
    }
    // The ones that didn't check out, for the log.
    std::string Missing() const;

private:
    std::uintptr_t address_[kFnCount] = {};
};

// ---------- Pure helpers ----------

// A position as entities and the camera keep it: three floats and a word of
// two 16-bit cell numbers, each cell 32 m.
void UnpackPosition(const std::uint32_t raw[4], float out[3]);

// The camera: its axes and where it is, and its vertical field of view.
struct Camera {
    float right[3] = {}, forward[3] = {}, up[3] = {};
    float at[3] = {};
    float fovDegrees = 0.0f;
};
// Whether what was read looks like a camera (unit axes, a sane place and field of view).
bool CameraSane(const Camera& camera);
// Where a point of the world is on the screen, fractions of its width and
// height from the top-left; false when it's behind the camera or far off screen.
bool ProjectPoint(const Camera& camera, float aspect, const float world[3], float out[2]);

// A pool's slot is used when its flag word has all of the mask's bits (or,
// with no mask, isn't zero).
inline bool SlotUsed(std::uint32_t flag, std::uint32_t mask) { return mask != 0 ? (flag & mask) == mask : flag != 0; }

// The kinds of vehicle the spawner groups models by.
enum class VehicleKind : int { Car = 0, Motorcycle, Boat, Aircraft, Other, Count };
// From the model info's vehicle type: 0 car; 1 plane; 2 quad, 7 motorbike,
// 8 bicycle; 5 helicopter, 6 blimp; 9 to 11 boats; 12 to 14 trains; 3 and 4 others.
VehicleKind KindOfVehicleType(int type);
const char* VehicleKindName(VehicleKind kind);

// ---------- Reading the game's memory (any thread; a bad read only fails) ----------

struct PoolEntity {
    std::uintptr_t entity = 0;
    float at[3] = {};
    float distance = 0.0f;
};
// Entities of a pool (kPedPool, kVehiclePool, kObjectPool) within `radius` of
// `center`, nearest first, at most `most`; `skip` are left out.
std::vector<PoolEntity> NearbyInPool(std::uintptr_t base, std::uint32_t poolRva, const float center[3], float radius,
                                     const std::vector<std::uintptr_t>& skip, std::size_t most);
// Whether `entity` is a used slot of that pool.
bool InPool(std::uintptr_t base, std::uint32_t poolRva, std::uintptr_t entity);
bool EntityPosition(std::uintptr_t entity, float out[3]);
bool ReadCamera(std::uintptr_t base, Camera& out);

// The game's model table: every model key it knows and the model's index.
// Read once the game has loaded (it doesn't change after that).
class ModelTable {
public:
    // Reads every key; false when the table isn't there (yet).
    bool Load(std::uintptr_t base);
    std::size_t Keys() const { return keys_.size(); }
    // A model's vehicle type (see KindOfVehicleType) by its 64-bit key
    // (ViceX's ModelKey); -1 when it isn't a vehicle the table knows.
    int VehicleType(std::uintptr_t base, std::uint64_t modelKey) const;

private:
    std::vector<std::pair<std::uint64_t, std::uint32_t>> keys_;  // sorted
};

// ---------- Script tasks ----------
// GTA VI makes people through VI_CREATE_PED_ASYNC, which hands back a task
// that the game fills in later. From ViceHook (MIT, by Ethan Aldrich;
// github.com/0x000NULL/vicehook, docs/SPAWNING.md), build 1.0.2.1:
// - The last cell is the calling script program's token for the task's type.
//   Tokens differ between programs; the type itself is the hash at +0x10 of
//   its 136-byte record. The program lists its types in ranges of 24 bytes
//   {module, ?, first token, end} at +0x148 (how many at +0x144), a module's
//   records at [module + 0x30].
// - The task is weakly held: TaskPin keeps it, and the game moves it, so
//   where it is now is in the strong slot: [heap context + 0x1610] + slot *
//   [+0x161C], each slot `object | 1 << 56`, the slot (handle >> 4) & 0xFFFFFF.
// - Status byte at +0x12: 3 running, 5 done; +0x20 not 0: the game refused
//   it; +0x28 the 16-byte reference of who was made. Letting a task go before
//   it's done corrupted the game's heap.
constexpr std::uint64_t kPedTaskType = 0x50C400F33D4A0D55;
constexpr std::uint64_t kObjectTaskType = 0x5A67CA801EB43EC7;
constexpr std::uint32_t kTaskRecordSize = 136;

// Reads the game's memory; false when it can't.
using ReadFn = bool (*)(std::uintptr_t at, void* out, std::size_t size);

// The program's token for a task type; 0 when the program has none.
std::uint32_t TaskToken(std::uintptr_t program, std::uint64_t typeHash, ReadFn read);
// Where the task a strong handle holds is now; 0 when it can't be read.
std::uintptr_t StrongObject(std::uintptr_t heapContext, std::uint32_t handle, ReadFn read);
struct TaskState {
    bool done = false;    // status 5
    bool failed = false;  // done, and the game refused it
    std::uint64_t ref[2] = {};
};
bool ReadTask(std::uintptr_t task, TaskState& out, ReadFn read);

// The game's stats map (kStatsInterface + 8): `groups` groups of 0x190 bytes
// at `table`, each 16 control bytes (bit 7 set: an empty slot) then 16
// entries of 0x18 (base, permutation and prefix hashes, the stat at +0x10).
struct StatEntry {
    std::uint32_t base = 0, perm = 0, prefix = 0;
    std::uintptr_t stat = 0;
};
constexpr std::size_t kStatGroupSize = 0x190;
constexpr std::uint32_t kStatGroupsPerRead = 32;
// Walks every occupied entry, reading 32 groups at a time (one read for
// 12.5 KB, not one per group: the map holds tens of thousands of stats).
// A chunk that can't be read whole is read group by group, up to the first
// group that can't be read. `keep` (when given) passes over an entry from its
// ids alone, before anything else is read; `visit` returns false to stop.
// Returns how many reads it made.
using StatKeepFn = bool (*)(std::uint32_t base, std::uint32_t perm);
using StatVisitFn = bool (*)(const StatEntry& entry, void* context);
std::size_t WalkStatMap(std::uintptr_t table, std::uint32_t groups, ReadFn read, StatKeepFn keep, StatVisitFn visit,
                        void* context);
// VI_CREATE_PED_ASYNC's fourteen cells as the game's own calls pass them:
// model, place (x and y, then z), heading, true, false, true, (unread),
// 0 for the per-call word, -15793149, true, 0, 0, the type token.
void PedTaskCells(std::uint64_t model, std::uint64_t xy, std::uint32_t zBits, float heading, std::uint32_t token,
                  std::uint64_t out[14]);

}  // namespace vicex::gta6::direct
