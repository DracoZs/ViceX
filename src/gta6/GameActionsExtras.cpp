// The sandbox, one person, objects, items, parts, saved vehicles, loadouts
// and the free camera, on the game's thread. What each does and which of the
// game's script natives does it comes from Kerosene's documented methods
// (docs/v2/12-kerosene-audit.md); the code is ViceX's own. Nothing here runs
// unless its option is on or was just asked.
#include <windows.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstring>
#include <random>

#include "gta6/GameActions.h"

namespace vicex::gta6 {
namespace {

// Natives only this file calls (modpapi/scripthook-vi's database and, unnamed
// there, the ones Kerosene's notes identify; build 1.0.2.1).
constexpr std::uint64_t kEntityExists = 0xD1F0E9882BD42914;       // DOES_ENTITY_EXIST(entity)
constexpr std::uint64_t kHasGravity = 0x5EF7C058F31248D7;         // SET_ENTITY_HAS_GRAVITY(entity, on)
constexpr std::uint64_t kEntityFire = 0x5BB297DD3B238BE7;         // START_ENTITY_FIRE(entity, 0f, 0, 0)
constexpr std::uint64_t kPlaceFire = 0xFBAFC777947C9E81;          // START_SCRIPT_FIRE(place, 25f, 0, 1f, 0)
constexpr std::uint64_t kKnockedOut = 0xF5B6A5D706FBD80F;         // TASK_KNOCKED_OUT(ped, 0, false)
constexpr std::uint64_t kDamagedBy = 0xEEBC537984918413;          // HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY(entity, by, 1, 0)
constexpr std::uint64_t kForgetDamage = 0xB23102F044E65382;       // CLEAR_ENTITY_LAST_DAMAGE_ENTITY(entity)
constexpr std::uint64_t kShakeCamera = 0xAFADFAD6264CE4B9;        // SHAKE_GAMEPLAY_CAM(name, how much)
constexpr std::uint64_t kPlaceExactly = 0x53E25C7ADC65CCAE;       // SET_ENTITY_COORDS_NO_OFFSET(entity, place, 0, 0, 0, -1f)
constexpr std::uint64_t kUseEffects = 0x3DCB22ED5EF24F80;         // USE_PARTICLE_FX_ASSET(asset)
constexpr std::uint64_t kEffectsLoaded = 0x6EC70A299A448D0D;      // HAS_NAMED_PTFX_ASSET_LOADED(asset)
constexpr std::uint64_t kEffectAt = 0x98DF1D7AC33CD18C;           // (effect, place, turn, size, 4 x false, 0) -> handle
constexpr std::uint64_t kMoveEffect = 0x36B017C42C5B56A0;         // SET_PARTICLE_FX_LOOPED_OFFSETS(handle, place, turn)
constexpr std::uint64_t kEndEffect = 0x863676D6BA6A670A;          // REMOVE_PARTICLE_FX(handle, false)
constexpr std::uint64_t kFreeAiming = 0xB41E31626C906982;         // IS_PLAYER_FREE_AIMING(player)
constexpr std::uint64_t kFight = 0xF8453B7B0E991B7B;              // TASK_COMBAT_PED(ped, target, 0, 0, 0, 0)
constexpr std::uint64_t kHoldEvents = 0x9268240B607556B2;         // SET_BLOCKING_OF_NON_TEMPORARY_EVENTS(ped, on)
constexpr std::uint64_t kCombatAttribute = 0xF86A1FE660886B8C;    // SET_PED_COMBAT_ATTRIBUTES(ped, which, on)
constexpr std::uint64_t kWander = 0xD8B095E444631F88;             // TASK_WANDER_STANDARD(ped, 10f, 10)
constexpr std::uint64_t kHandsUp = 0x865806EF0D154CE6;            // TASK_HANDS_UP(ped, ms, facing, -1, 0)
constexpr std::uint64_t kFleeFrom = 0x9202831602BAE8A5;           // TASK_FLEE_PED(ped, from, 0, 0)
constexpr std::uint64_t kDropTasks = 0x834CDF67555CB075;          // CLEAR_PED_TASKS_IMMEDIATELY(ped, 0, 0)
constexpr std::uint64_t kScenario = 0xEDD6EAB0ADB4ABC9;           // TASK_START_SCENARIO_IN_PLACE_HASH(ped, name, -1, enter, 0, -1f, 0)
constexpr std::uint64_t kCollision = 0xF6BAC47309907DF6;          // SET_ENTITY_COLLISION(entity, on, physics, 0)
constexpr std::uint64_t kNoLongerNeeded = 0xE9D4698BB68E2D07;     // SET_ENTITY_AS_NO_LONGER_NEEDED(Entity*)
constexpr std::uint64_t kDeleteEntity = 0x42E65B68B32C7387;       // DELETE_ENTITY(Entity*)
constexpr std::uint64_t kDeletePed = 0x066C9A3A33F10EBF;          // DELETE_PED(Ped*)
constexpr std::uint64_t kPopulationType = 0x492847A4521D779D;     // GET_ENTITY_POPULATION_TYPE(entity); 7: a mission's
constexpr std::uint64_t kSetRelationshipGroup = 0x7D62226D37F58B53;  // SET_PED_RELATIONSHIP_GROUP_HASH(ped, group)
constexpr std::uint64_t kChangePlayerPed = 0x0AB768C90340657C;    // (player, ped, made for it, false, false)
constexpr std::uint64_t kCreateCamera = 0x15B993B9A8320786;       // CREATE_CAMERA(type, false) -> camera
constexpr std::uint64_t kCameraActive = 0x9EC7FF3778D6A435;       // (camera, on)
constexpr std::uint64_t kCameraPlace = 0x611B6219061182BE;        // (camera, place, false)
constexpr std::uint64_t kCameraTurn = 0xF52878E69C20597E;         // (camera, turn, 2, false)
constexpr std::uint64_t kShowCameras = 0x1B6BD1B0CCD7EE98;        // RENDER_SCRIPT_CAMS(on, 0, 0, 1, 0, 0)
constexpr std::uint64_t kCameraShown = 0x3AC92C60BBEA0759;        // IS_CAM_RENDERING(camera)
constexpr std::uint64_t kDestroyCamera = 0x2802AEBAB1981F49;      // (camera, false)
constexpr std::uint64_t kFocusAt = 0x99BABF1DDA091077;            // SET_FOCUS_POS_AND_VEL(place, speed)
constexpr std::uint64_t kFocusBack = 0x1B6C104179335083;          // CLEAR_FOCUS()
constexpr std::uint64_t kSlotOfPart = 0xAC7E989CA0303B7A;         // (part) -> its slot
constexpr std::uint64_t kPartInSlot = 0x5F92584040AFFA8B;         // (vehicle, slot) -> part, the slot itself when none
constexpr std::uint64_t kRemovePart = 0xBAF45734DD937C4E;         // (vehicle, part)
constexpr std::uint32_t kEffects = 0xC27BFEA1;                    // joaat("core"), always loaded by the game
constexpr std::uint32_t kLootClass = 0xFE403402;

std::uint64_t Bits(float f) {
    std::uint32_t u = 0;
    std::memcpy(&u, &f, sizeof(u));
    return u;
}
std::uint64_t PackXy(float x, float y) { return Bits(x) | Bits(y) << 32; }
float FloatOf(std::uint64_t slot, int half = 0) {
    const auto u = static_cast<std::uint32_t>(slot >> (half * 32));
    float f = 0.0f;
    std::memcpy(&f, &u, sizeof(f));
    return f;
}
bool Heap(std::uintptr_t p) { return p >= 0x10000 && p < 0x7FFFFFFF0000ull && (p & 3) == 0; }
template <typename T>
bool Get(std::uintptr_t at, T& out) {
    return at >= 0x10000 && ReadMemory(at, &out, sizeof(T)) == sizeof(T);
}
bool Finite(const float at[3]) { return std::isfinite(at[0]) && std::isfinite(at[1]) && std::isfinite(at[2]); }

float Random(float low, float high) {
    static std::minstd_rand engine{std::random_device{}()};
    return std::uniform_real_distribution<float>(low, high)(engine);
}

// Runs `fn(context)`; false when it faulted. No C++ objects here, for __try.
bool Safely(void (*fn)(void*), void* context) {
    __try {
        fn(context);
        return true;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return false;
    }
}

}  // namespace

const GameActions::ItemKind GameActions::kItemKinds[] = {
    {"Food and drinks", 0x7C503D13, 0x64A6B900},
    {"Boosts", 0x7C503D13, 0x79AE5982},
    {"Tools", 0xF5E1198B, 0},
    {"Jewelry", kLootClass, 0xAFE0B0D0},
    {"Drugs", kLootClass, 0xF7F74450},
    {"Loot", kLootClass, 0x64A8F3D0},
    {"Things you carry", kLootClass, 0x6960DBE2},
    {"Valuables", 0xAF36F79A, 0},
    {"Collectibles", 0xA6D43A68, 0},
    {"Documents", 0x6E4706C4, 0},
    {"Films", 0x06031D29, 0},
    {"Vouchers", 0x547CE092, 0},
    {"Mission items", 0x8BC157A3, 0},
};
const int GameActions::kItemKindCount = static_cast<int>(std::size(GameActions::kItemKinds));

// ---------- Asked from any thread ----------

void GameActions::Extra(ExtraOp op, std::uint64_t word, std::uint32_t second) {
    Request r;
    r.kind = Kind::Extra;
    r.number = static_cast<int>(op);
    r.value = word;
    std::memcpy(&r.place[0], &second, sizeof(second));
    Ask(r);
}

void GameActions::FreeCamera(float forward, float right, float up, bool fast, float speed) {
    SetFlyInput(forward, right, up, fast);
    cameraSpeed_ = speed;
    KeepToy(Toy::FreeCamera);
}

bool GameActions::TakeAnswer(Answer& out) {
    AcquireSRWLockExclusive(&lock_);
    const bool any = !answers_.empty();
    if (any) {
        out = std::move(answers_.front());
        answers_.erase(answers_.begin());
    }
    ReleaseSRWLockExclusive(&lock_);
    return any;
}

void GameActions::Tell(Answer&& answer) {
    AcquireSRWLockExclusive(&lock_);
    if (answers_.size() < 16) answers_.push_back(std::move(answer));
    ReleaseSRWLockExclusive(&lock_);
}

void GameActions::BuildCar(std::uint64_t model, const std::vector<std::uint32_t>& parts, bool inside) {
    AcquireSRWLockExclusive(&lock_);
    carWant_.model = model;
    carWant_.parts = parts;
    ReleaseSRWLockExclusive(&lock_);
    Spawn(model, inside);
}

void GameActions::GiveLoadout(const std::vector<std::uint32_t>& weapons, const std::vector<std::uint32_t>& parts) {
    AcquireSRWLockExclusive(&lock_);
    loadoutWant_ = weapons;
    gunPartsWant_ = parts;
    ReleaseSRWLockExclusive(&lock_);
    Extra(ExtraOp::LoadoutGive);
}

bool GameActions::CanPlayAs() const {
    return CanRunScripts() && HasNative(kChangePlayerPed) && HasNative(kEntityExists) && HasNative(native::kSetEntityVisible) &&
           HasNative(kCollision);
}

bool GameActions::CanToy(Toy toy) const {
    const auto all = [this](std::initializer_list<std::uint64_t> natives) {
        return std::all_of(natives.begin(), natives.end(), [this](std::uint64_t hash) { return HasNative(hash); });
    };
    if (!Hooked() || !all({kEntityExists, native::kSetEntityVelocity})) return false;
    switch (toy) {
        case Toy::FreeCamera:
            return CanRunScripts() && all({kCreateCamera, kCameraActive, kCameraPlace, kCameraTurn, kShowCameras, kDestroyCamera, kFocusAt, kFocusBack,
                        native::kGetGameplayCamRot, native::kGetGameplayCamCoord});
        case Toy::FireTrail: return HasNative(kPlaceFire);
        case Toy::Meteors: return HasNative(native::kGetGroundZAndNormal);
        default: break;
    }
    if (!CanPools()) return false;
    switch (toy) {
        case Toy::Telekinesis: return all({kFreeAiming, kPlaceExactly});
        case Toy::FreezeGun: return HasNative(native::kFreezeEntityPosition);
        case Toy::GravityGun:
        case Toy::AntiGravity: return all({kHasGravity, kPlaceExactly});
        case Toy::KnockoutGun: return HasNative(kKnockedOut);
        case Toy::VehicleGun:
        case Toy::CarRain: return all({kPlaceExactly, kPopulationType});
        case Toy::SuperPunch: return all({kDamagedBy, kForgetDamage});
        case Toy::Ignition: return HasNative(kEntityFire);
        case Toy::ChainExplosions: return all({native::kExplodeVehicle, native::kIsEntityDead});
        case Toy::Zombies: return direct_.Has(direct::Fn::PedCombatBase) && all({kFight, kPopulationType});
        case Toy::Riot:
            return direct_.Has(direct::Fn::PedCombatBase) &&
                   all({kFight, kPopulationType, kHoldEvents, native::kIsPedInCombat, native::kIsPedDeadOrDying});
        default: return true;
    }
}

bool GameActions::CanExtra(ExtraOp op) const {
    if (!Hooked() || !HasNative(kEntityExists)) return false;
    switch (op) {
        case ExtraOp::Shockwave:
        case ExtraOp::GroundSlam: return CanPools() && HasNative(native::kSetEntityVelocity);
        case ExtraOp::EjectorSeat: return HasNative(kDropTasks) && HasNative(native::kSetEntityVelocity);
        case ExtraOp::Animation: return HasNative(kScenario) && HasNative(native::kClearPedTasks);
        case ExtraOp::PersonDo: return CanPools();
        case ExtraOp::ObjectDo: return CanPools() && HasNative(kPlaceExactly) && HasNative(native::kStartShapeTestNow);
        case ExtraOp::LookRead:
        case ExtraOp::LookWear: return CanWardrobe();
        case ExtraOp::LookCopy: return CanWardrobe() && CanPools();
        case ExtraOp::CameraRead:
        case ExtraOp::CameraGo: return CanToy(Toy::FreeCamera);
        case ExtraOp::Swap: return CanSwap();
        case ExtraOp::TrainingRead:
        case ExtraOp::TrainingSet: return CanTraining();
        case ExtraOp::ObjectsNear:
        case ExtraOp::ObjectPickNear:
        case ExtraOp::ObjectRead: return CanExtra(ExtraOp::ObjectDo);
        case ExtraOp::SceneRead:
        case ExtraOp::SceneLoad:
        case ExtraOp::SceneClear: return CanScenes();
        case ExtraOp::WeaponGive:
            return direct_.HasAll({direct::Fn::PedInventory, direct::Fn::AddWeapon, direct::Fn::AddWeaponAmmo});
        default: return true;
    }
}

// ---------- What each piece needs (the game's thread) ----------

// Whether a step that must run on every update has something to do. The rest
// are content with a look every few updates (OnUpdate).
bool GameActions::EachFrame(unsigned long long frame) const {
    if (Recent(toysAt_) || toysOn_ || slam_.step != 0 || body_.step != kBodyYours) return true;
    if (fitting_.at < fitting_.parts.size() || (loadoutAt_ != 0 && frame >= loadoutAt_) || weaponAt_ < weaponQueue_.size()) return true;
    return grip_.load() > 1.0f || runBoost_.load() > 1.0f || firstPerson_.load() || viewState_ != 0 || landing_.watching ||
           regen_.load() || noSpread_.load() || noRecoil_.load() || !spreadKept_.empty() || !recoilKept_.empty() ||
           Recent(markAt_) || wearing_.item != 0 || scan_.on || brakeTimes_.load() != 0.0f || CruiseAsked() || LifeDue(frame) || AccuracyChanged() || dressing_.on ||
           gunWork_.at < gunWork_.want.size() || gunWork_.redraw != 0 || naming_.on || training_.on;
}

bool GameActions::Yes(std::uint64_t hash, const std::uint64_t* args, int count) {
    std::uint64_t out[4] = {};
    return Native(hash, args, count, out) && (out[0] & 0xFF) != 0;
}

bool GameActions::Exists(const std::uint64_t ref[2]) { return ref[0] != 0 && Yes(kEntityExists, ref, 2); }

bool GameActions::CanFight(std::uintptr_t ped) {
    std::uint32_t id = 0;
    if (!direct_.Has(direct::Fn::PedCombatBase) || !Heap(ped) || !Get(ped + direct::kEntityId, id) || (id & 0x1FFFF) == 0x1FFFF) return false;
    return Heap(direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::PedCombatBase)(id));
}

int GameActions::Near(const float center[3], bool vehicles, float radius, Around* out, int most) {
    const std::uintptr_t me = Ped();
    if (!CanPools() || me == 0 || !Finite(center)) return 0;
    std::vector<std::uintptr_t> skip{me};
    if (const std::uintptr_t car = PlayerVehicle()) skip.push_back(car);
    int n = 0;
    for (const auto& e : direct::NearbyInPool(image_.base, vehicles ? direct::kVehiclePool : direct::kPedPool, center, radius,
                                              skip, static_cast<std::size_t>(most))) {
        Around a;
        if (!HandleOf(e.entity, a.ref)) continue;
        if (!vehicles) {
            // Whoever rides goes with their vehicle: moved alone, they'd be taken out of it.
            const std::uint64_t riding[5] = {a.ref[0], a.ref[1], 0, 0, 0};
            if (Yes(native::kIsPedInAnyVehicle, riding, 5)) continue;
        }
        std::memcpy(a.at, e.at, sizeof(a.at));
        a.distance = e.distance;
        a.entity = e.entity;
        out[n++] = a;
        if (n >= most) break;
    }
    return n;
}

bool GameActions::Spared(Refs& refs, const Around& a) {
    PartnerRef(refs);
    if (refs.partner[0] != 0 && a.ref[1] == refs.partner[1]) return true;
    if (body_.step != kBodyYours && (a.ref[1] == body_.yours[1] || a.ref[1] == body_.now[1])) return true;
    return std::any_of(guards_.begin(), guards_.end(), [&](const Guard& g) { return g.ped != 0 && g.ped == a.entity; });
}

bool GameActions::StoryOwned(const std::uint64_t ref[2]) {
    std::uint64_t out[4] = {};
    return Native(kPopulationType, ref, 2, out) && static_cast<std::uint32_t>(out[0]) == 7;
}

// The person, or vehicle, nearest the camera among those near the middle of the screen.
bool GameActions::AimedThing(bool people, bool vehicles, float reach, Around& out, bool& vehicle) {
    direct::Camera camera;
    const std::uintptr_t me = Ped();
    if (me == 0 || !CanPools() || !direct::ReadCamera(image_.base, camera)) return false;
    float best = 1e9f;
    bool found = false;
    for (int kind = 0; kind < 2; ++kind) {
        if (!(kind == 1 ? vehicles : people)) continue;
        const float wide = kind == 1 ? 2.2f : 1.2f;
        std::array<Around, 64> nearby{};
        const int n = Near(camera.at, kind == 1, reach, nearby.data(), static_cast<int>(nearby.size()));
        for (int i = 0; i < n; ++i) {
            const Around& a = nearby[static_cast<std::size_t>(i)];
            float d[3], along = 0.0f, off = 0.0f;
            for (int k = 0; k < 3; ++k) {
                d[k] = a.at[k] - camera.at[k];
                along += d[k] * camera.forward[k];
            }
            if (along < 1.0f || along >= best) continue;
            for (int k = 0; k < 3; ++k) {
                const float o = d[k] - along * camera.forward[k];
                off += o * o;
            }
            if (off > wide * wide) continue;
            best = along;
            out = a;
            out.distance = along;
            vehicle = kind == 1;
            found = true;
        }
    }
    return found;
}

// A speed given to someone or something. A person on their feet is moved by
// their animation, so they're lifted off the ground first.
void GameActions::Push(const Around& a, bool vehicle, float vx, float vy, float vz) {
    if (!vehicle && !Yes(native::kIsEntityInAir, a.ref, 2)) {
        const std::uint64_t lift[8] = {a.ref[0], a.ref[1], PackXy(a.at[0], a.at[1]), Bits(a.at[2] + 0.45f), 0, 0, 0, Bits(-1.0f)};
        Native(kPlaceExactly, lift, 8, nullptr);
    }
    const std::uint64_t args[4] = {a.ref[0], a.ref[1], PackXy(vx, vy), Bits(vz)};
    Native(native::kSetEntityVelocity, args, 4, nullptr);
}

float GameActions::GroundUnder(float x, float y, float z) {
    alignas(16) std::uint64_t ground[2] = {}, normal[4] = {};
    const std::uint64_t probe[4] = {PackXy(x, y), Bits(z), reinterpret_cast<std::uint64_t>(ground),
                                    reinterpret_cast<std::uint64_t>(normal)};
    if (!Yes(native::kGetGroundZAndNormal, probe, 4)) return z;
    const float g = FloatOf(ground[0]);
    return std::isfinite(g) ? g : z;
}

// USE_PARTICLE_FX_ASSET leaves its choice with the script that calls, and faults where there's none (D-014): a puff
// is asked for here, and started and taken away by SmokeWork in one of the game's script threads (REMOVE_PARTICLE_FX
// faults elsewhere too). Its place in smokes_, from 1.
int GameActions::Smoke(const float at[3], float scale) {
    if (!CanRunScripts()) return 0;
    for (std::size_t i = 0; i < smokes_.size(); ++i) {
        Puff& p = smokes_[i];
        if (p.used) continue;
        p = {true, false, 0, {at[0], at[1], at[2]}, scale};
        ++smokesAsked_;
        return static_cast<int>(i) + 1;
    }
    return 0;
}

void GameActions::SmokeWork() {
    static const std::uint32_t kSmoke = Joaat("veh_engine_smoke_plane");
    smokesAsked_ = 0;  // first: a fault below must not bring this back at every call
    for (Puff& p : smokes_) {
        if (!p.over) continue;
        const std::uint64_t gone[2] = {static_cast<std::uint64_t>(p.handle), 0};
        p = {};
        Native(kEndEffect, gone, 2, nullptr);
    }
    const std::uint64_t asset[1] = {kEffects};
    if (!Yes(kEffectsLoaded, asset, 1)) return;
    for (Puff& p : smokes_) {
        if (!p.used || p.handle != 0) continue;
        p.handle = -1;  // not tried twice
        if (!Native(kUseEffects, asset, 1, nullptr)) return;
        const std::uint64_t args[11] = {kSmoke, PackXy(p.at[0], p.at[1]), Bits(p.at[2]), 0, 0, Bits(p.scale), 0, 0, 0, 0, 0};
        std::uint64_t out[4] = {};
        if (!Native(kEffectAt, args, 11, out)) return;
        const int handle = static_cast<int>(static_cast<std::int32_t>(out[0]));
        if (handle > 0) p.handle = handle;
    }
}

void GameActions::MoveSmoke(int smoke, const float at[3]) {
    if (smoke <= 0) return;
    Puff& p = smokes_[static_cast<std::size_t>(smoke) - 1];
    std::copy(at, at + 3, p.at);
    if (p.handle <= 0) return;
    const std::uint64_t args[5] = {static_cast<std::uint64_t>(p.handle), PackXy(at[0], at[1]), Bits(at[2]), 0, 0};
    Native(kMoveEffect, args, 5, nullptr);
}

void GameActions::EndSmoke(std::vector<int>& smoke) {
    for (int s : smoke) {
        if (s <= 0) continue;
        Puff& p = smokes_[static_cast<std::size_t>(s) - 1];
        if (p.handle <= 0) {
            p = {};
            continue;
        }
        p.over = true;
        ++smokesAsked_;
    }
    smoke.clear();
}

void GameActions::SafeLanding() {
    Refs refs;
    if (trip_.on || !PlayerRef(refs)) return;
    const std::uint64_t safe[3] = {refs.me[0], refs.me[1], 1};
    Native(native::kSetEntityInvincible, safe, 3, nullptr);
    trip_.safeUntil = frames_.load() + 600;
}

// Knocked out; the task takes their health down to nothing much, so it's given back.
void GameActions::KnockOut(const std::uint64_t ref[2]) {
    std::uint64_t health[4] = {};
    const bool read = Native(native::kGetEntityHealth, ref, 2, health) && static_cast<std::int32_t>(health[0]) > 0;
    const std::uint64_t args[4] = {ref[0], ref[1], 0, 0};
    Native(kKnockedOut, args, 4, nullptr);
    const std::uint64_t back[7] = {ref[0], ref[1], health[0] & 0xFFFFFFFFu, 0, 0, 0, 0};
    if (read) Native(native::kSetEntityHealth, back, 7, nullptr);
}

// ---------- The sandbox ----------

void GameActions::DoShockwave(float radius, float strength) {
    Refs refs;
    if (!PlayerRef(refs) || !PositionOf(refs)) return;
    const float me[3] = {FloatOf(refs.pos[0]), FloatOf(refs.pos[0], 1), FloatOf(refs.pos[1])};
    int thrown = 0;
    for (int kind = 0; kind < 2; ++kind) {
        std::array<Around, 32> nearby{};
        const int n = Near(me, kind == 1, radius, nearby.data(), static_cast<int>(nearby.size()));
        for (int i = 0; i < n; ++i) {
            const Around& a = nearby[static_cast<std::size_t>(i)];
            if (Spared(refs, a)) continue;
            const float dx = a.at[0] - me[0], dy = a.at[1] - me[1];
            const float d = std::max(0.5f, std::hypot(dx, dy));
            const float force = strength * (1.0f - 0.6f * std::min(1.0f, d / radius));
            StartLaunch(a.ref, a.at, dx / d * force, dy / d * force, force * 0.6f);
            ++thrown;
        }
    }
    static const std::uint32_t kJolt = Joaat("JOLT_SHAKE");
    const std::uint64_t shake[2] = {kJolt, Bits(1.2f)};
    Native(kShakeCamera, shake, 2, nullptr);
    Note("Shockwave: thrown", thrown);
}

// Up, then straight down hard; the landing is a shockwave.
void GameActions::StepSlam(unsigned long long frame) {
    if (slam_.step == 0) return;
    Refs refs;
    float at[3] = {};
    if (!PlayerRef(refs) || !CoordsOf(refs.me, at) || frame > slam_.until) {
        slam_.step = 0;
        return;
    }
    const float fell = slam_.lastZ - at[2];
    slam_.lastZ = at[2];
    if (slam_.step == 1) {
        if (fell < 0.01f || launchFrames_ > 0) return;
        slam_.step = 2;
        slam_.until = frame + 300;
    } else if (fell < 0.02f && !Yes(native::kIsEntityInAir, refs.me, 2)) {
        slam_.step = 0;
        return DoShockwave(18.0f, 20.0f);
    }
    const std::uint64_t down[4] = {refs.me[0], refs.me[1], PackXy(0.0f, 0.0f), Bits(-35.0f)};
    Native(native::kSetEntityVelocity, down, 4, nullptr);
}

// A shot of yours, with one of the gun toys on.
void GameActions::GunShot(Refs& refs, unsigned long long frame) {
    direct::Camera camera;
    if (!direct::ReadCamera(image_.base, camera)) return;
    const float* way = camera.forward;
    if (ToyAsked(Toy::Telekinesis) && held_.on) {
        Around a;
        a.ref[0] = held_.ref[0];
        a.ref[1] = held_.ref[1];
        if (Exists(held_.ref) && CoordsOf(held_.ref, a.at)) {
            Push(a, held_.vehicle, way[0] * 45.0f, way[1] * 45.0f, way[2] * 45.0f + 4.0f);
        }
        held_.on = false;
        held_.until = frame + 60;
    }
    if (ToyAsked(Toy::VehicleGun)) {
        // The nearest vehicle of the traffic, thrown where you aim.
        std::array<Around, 32> nearby{};
        const int n = LookAround(refs, true, 150.0f, nearby.data(), static_cast<int>(nearby.size()));
        for (int i = 0; i < n; ++i) {
            Around& a = nearby[static_cast<std::size_t>(i)];
            if (a.distance < 12.0f || StoryOwned(a.ref)) continue;
            const std::uint64_t put[8] = {a.ref[0], a.ref[1], PackXy(camera.at[0] + way[0] * 9.0f, camera.at[1] + way[1] * 9.0f),
                                          Bits(camera.at[2] + way[2] * 9.0f + 0.8f), 0, 0, 0, Bits(-1.0f)};
            Native(kPlaceExactly, put, 8, nullptr);
            Push(a, true, way[0] * 55.0f, way[1] * 55.0f, way[2] * 55.0f + 3.0f);
            break;
        }
    }
    const bool freeze = ToyAsked(Toy::FreezeGun), lift = ToyAsked(Toy::GravityGun), knock = ToyAsked(Toy::KnockoutGun);
    if (!freeze && !lift && !knock) return;
    Around a;
    bool vehicle = false;
    if (!AimedThing(true, freeze || lift, 150.0f, a, vehicle) || Spared(refs, a)) return;
    const auto listed = [&](const std::vector<Thing>& list) {
        return std::any_of(list.begin(), list.end(), [&](const Thing& t) { return t.ref[1] == a.ref[1]; });
    };
    if (freeze && !listed(frozen_) && frozen_.size() < 128) {
        const std::uint64_t args[3] = {a.ref[0], a.ref[1], 1};
        Native(native::kFreezeEntityPosition, args, 3, nullptr);
        frozen_.push_back({{a.ref[0], a.ref[1]}, 0});
    }
    if (lift && !listed(floating_) && floating_.size() < 64) {
        const std::uint64_t args[3] = {a.ref[0], a.ref[1], 0};
        Push(a, vehicle, 0.0f, 0.0f, 2.5f);
        Native(kHasGravity, args, 3, nullptr);
        floating_.push_back({{a.ref[0], a.ref[1]}, 0});
    }
    if (knock && !vehicle) KnockOut(a.ref);
}

void GameActions::EndToy(Toy toy) {
    const auto each = [&](std::vector<Thing>& list, std::uint64_t hash, std::uint64_t value) {
        for (const Thing& t : list) {
            const std::uint64_t args[4] = {t.ref[0], t.ref[1], value, 0};
            if (Exists(t.ref)) Native(hash, args, hash == native::kClearPedTasks ? 4 : 3, nullptr);
        }
        list.clear();
    };
    switch (toy) {
        case Toy::Telekinesis: held_ = {}; break;
        case Toy::FreezeGun: each(frozen_, native::kFreezeEntityPosition, 0); break;
        case Toy::GravityGun:
        case Toy::AntiGravity:
            if (!ToyAsked(Toy::GravityGun) && !ToyAsked(Toy::AntiGravity)) each(floating_, kHasGravity, 1);
            break;
        case Toy::Ignition: burned_.clear(); break;
        case Toy::ChainExplosions:
            wrecks_.clear();
            blasts_.clear();
            break;
        case Toy::Meteors:
            for (const Meteor& m : meteors_) {
                std::vector<int> one{m.smoke};
                EndSmoke(one);
            }
            meteors_.clear();
            break;
        case Toy::Tornado:
            EndSmoke(tornado_.smoke);
            tornado_ = {};
            break;
        case Toy::BlackHole:
            EndSmoke(hole_.smoke);
            hole_ = {};
            break;
        case Toy::Zombies: each(zombies_, native::kClearPedTasks, 1); break;
        case Toy::Riot:
            for (const Rioter& r : rioters_) {
                if (!Exists(r.ref)) continue;
                const std::uint64_t calm[3] = {r.ref[0], r.ref[1], 0}, stop[4] = {r.ref[0], r.ref[1], 1, 0};
                Native(kHoldEvents, calm, 3, nullptr);
                Native(native::kClearPedTasks, stop, 4, nullptr);
            }
            rioters_.clear();
            break;
        default: break;
    }
}

void GameActions::StepToys(unsigned long long frame) {
    StepSlam(frame);
    if (!Recent(toysAt_) && !toysOn_) return;
    toysOn_ = false;
    std::array<bool, kToyCount> started{};
    for (int i = 0; i < kToyCount; ++i) {
        const auto at = static_cast<std::size_t>(i);
        const bool asked = ToyAsked(static_cast<Toy>(i));
        started[at] = asked && !toyOn_[at];
        if (toyOn_[at] && !asked) EndToy(static_cast<Toy>(i));
        toyOn_[at] = asked;
        toysOn_ = toysOn_ || asked;
    }
    const auto on = [&](Toy toy) { return toyOn_[static_cast<std::size_t>(toy)]; };
    const auto first = [&](Toy toy) { return started[static_cast<std::size_t>(toy)]; };
    StepCamera(frame, on(Toy::FreeCamera));
    const unsigned long long now = GetTickCount64();
    const float dt = toyTick_ == 0 ? 0.016f : std::clamp(static_cast<float>(now - toyTick_) / 1000.0f, 0.0f, 0.1f);
    toyTick_ = now;
    Refs refs;
    if (!toysOn_ || !PlayerRef(refs) || !PositionOf(refs)) return;
    const float me[3] = {FloatOf(refs.pos[0]), FloatOf(refs.pos[0], 1), FloatOf(refs.pos[1])};
    if (!Finite(me)) return;

    if (on(Toy::Telekinesis)) ToyTelekinesis(refs, frame);
    if (on(Toy::SuperPunch) && frame % 3 == 0) ToySuperPunch(refs, me, first(Toy::SuperPunch));
    if (on(Toy::Ignition) && frame % 6 == 0) ToyIgnition(refs);
    if (on(Toy::FireTrail)) ToyFireTrail(refs, me, first(Toy::FireTrail));
    if (on(Toy::ChainExplosions)) ToyChain(refs, frame, first(Toy::ChainExplosions));
    if (on(Toy::Meteors)) ToyMeteors(me, frame, dt);
    if (on(Toy::Tornado)) ToyTornado(refs, me, frame, dt);
    if (on(Toy::BlackHole)) ToyBlackHole(refs, me, frame, dt);
    if (on(Toy::Earthquake) && frame % 10 == 0) ToyEarthquake(refs, me);
    if (on(Toy::AntiGravity) && frame % 10 == 0) ToyAntiGravity(refs, me);
    if (on(Toy::Zombies) && frame % 30 == 0) ToyZombies(refs, me, frame);
    if (on(Toy::CarRain) && frame % 45 == 0) ToyCarRain(refs, me);
    if (on(Toy::Riot) && frame % 60 == 0) ToyRiot(refs, me, frame);
}

void GameActions::ToyTelekinesis(Refs& refs, unsigned long long frame) {
    std::uint64_t index[4] = {};
    const bool aiming = Native(native::kGetPlayerIndex, nullptr, 0, index) && Yes(kFreeAiming, index, 1);
    direct::Camera camera;
    if (!aiming || !direct::ReadCamera(image_.base, camera)) {
        held_.on = false;
        return;
    }
    Around a;
    if (!held_.on) {
        bool vehicle = false;
        if (frame < held_.until || frame % 6 != 0 || !AimedThing(true, true, 60.0f, a, vehicle) || Spared(refs, a)) return;
        held_.on = true;
        held_.vehicle = vehicle;
        held_.ref[0] = a.ref[0];
        held_.ref[1] = a.ref[1];
        return;
    }
    a.ref[0] = held_.ref[0];
    a.ref[1] = held_.ref[1];
    if (!Exists(held_.ref) || !CoordsOf(held_.ref, a.at)) {
        held_.on = false;
        return;
    }
    const float ahead = held_.vehicle ? 12.0f : 8.0f;
    float v[3];
    for (int k = 0; k < 3; ++k) {
        v[k] = std::clamp((camera.at[k] + camera.forward[k] * ahead - a.at[k]) * 6.0f, -30.0f, 30.0f);
    }
    Push(a, held_.vehicle, v[0], v[1], v[2] + 0.2f);
}

void GameActions::ToySuperPunch(Refs& refs, const float me[3], bool first) {
    std::array<Around, 32> nearby{};
    const int n = LookAround(refs, false, first ? 30.0f : 4.0f, nearby.data(), static_cast<int>(nearby.size()));
    for (int i = 0; i < n; ++i) {
        const Around& a = nearby[static_cast<std::size_t>(i)];
        const std::uint64_t ask[6] = {a.ref[0], a.ref[1], refs.me[0], refs.me[1], 1, 0};
        if (!Yes(kDamagedBy, ask, 6)) continue;
        Native(kForgetDamage, a.ref, 2, nullptr);
        if (first || Spared(refs, a)) continue;  // hurt before it was on: not now
        const float dx = a.at[0] - me[0], dy = a.at[1] - me[1], d = std::max(0.2f, std::hypot(dx, dy));
        StartLaunch(a.ref, a.at, dx / d * 18.0f, dy / d * 18.0f, 9.0f);
    }
}

void GameActions::ToyIgnition(Refs& refs) {
    std::array<Around, 16> nearby{};
    const int n = LookAround(refs, false, 1.9f, nearby.data(), static_cast<int>(nearby.size()));
    for (int i = 0; i < n; ++i) {
        const Around& a = nearby[static_cast<std::size_t>(i)];
        if (Spared(refs, a) || std::find(burned_.begin(), burned_.end(), a.ref[1]) != burned_.end()) continue;
        const std::uint64_t args[5] = {a.ref[0], a.ref[1], Bits(0.0f), 0, 0};
        Native(kEntityFire, args, 5, nullptr);
        burned_.push_back(a.ref[1]);
        if (burned_.size() > 64) burned_.erase(burned_.begin());
    }
}

void GameActions::ToyFireTrail(Refs& refs, const float me[3], bool first) {
    const float gone = std::hypot(me[0] - lastFire_[0], me[1] - lastFire_[1]);
    if (!first && gone <= 2.5f) return;
    if (!first && gone < 30.0f && !Yes(native::kIsEntityInAir, refs.me, 2)) {
        // Where you were, so you're past it when it burns.
        const std::uint64_t args[6] = {PackXy(lastFire_[0], lastFire_[1]), Bits(lastFire_[2] - 0.9f), Bits(25.0f), 0, Bits(1.0f), 0};
        Native(kPlaceFire, args, 6, nullptr);
    }
    std::memcpy(lastFire_, me, sizeof(lastFire_));
}

void GameActions::ToyChain(Refs& refs, unsigned long long frame, bool first) {
    const auto wreck = [&](const std::uint64_t* ref) { return std::find(wrecks_.begin(), wrecks_.end(), ref[1]) != wrecks_.end(); };
    if (first || frame % 12 == 0) {
        std::array<Around, 48> nearby{};
        const int n = LookAround(refs, true, 120.0f, nearby.data(), static_cast<int>(nearby.size()));
        for (int i = 0; i < n; ++i) {
            const Around& a = nearby[static_cast<std::size_t>(i)];
            const std::uint64_t ask[3] = {a.ref[0], a.ref[1], 0};
            if (wreck(a.ref) || !Yes(native::kIsEntityDead, ask, 3)) continue;
            wrecks_.push_back(a.ref[1]);
            if (wrecks_.size() > 256) wrecks_.erase(wrecks_.begin());
            if (first) continue;  // wrecks from before don't count
            for (int k = 0, lit = 0; k < n && lit < 3 && blasts_.size() < 24; ++k) {
                const Around& b = nearby[static_cast<std::size_t>(k)];
                if (k == i || std::hypot(b.at[0] - a.at[0], b.at[1] - a.at[1]) > 13.0f || wreck(b.ref) || StoryOwned(b.ref)) continue;
                blasts_.push_back({{b.ref[0], b.ref[1]}, frame + 18});
                ++lit;
            }
        }
    }
    for (std::size_t i = 0; i < blasts_.size();) {
        if (frame < blasts_[i].due) {
            ++i;
            continue;
        }
        const std::uint64_t args[6] = {blasts_[i].ref[0], blasts_[i].ref[1], 1, 0, 0, 0};
        if (Exists(blasts_[i].ref)) Native(native::kExplodeVehicle, args, 6, nullptr);
        blasts_.erase(blasts_.begin() + static_cast<std::ptrdiff_t>(i));
    }
}

void GameActions::ToyMeteors(const float me[3], unsigned long long frame, float dt) {
    if (frame % 28 == 0 && meteors_.size() < 4) {
        const float turn = Random(0.0f, 6.28f), away = Random(14.0f, 55.0f);
        Meteor m;
        m.at[0] = me[0] + std::cos(turn) * away;
        m.at[1] = me[1] + std::sin(turn) * away;
        m.ground = GroundUnder(m.at[0], m.at[1], me[2] + 40.0f);
        if (m.ground > me[2] + 39.0f) m.ground = me[2];  // no ground found there
        m.at[2] = m.ground + 75.0f;
        m.smoke = Smoke(m.at, 2.0f);
        meteors_.push_back(m);
    }
    for (std::size_t i = 0; i < meteors_.size();) {
        Meteor& m = meteors_[i];
        m.at[2] -= 55.0f * dt;
        if (m.at[2] > m.ground) {
            MoveSmoke(m.smoke, m.at);
            ++i;
            continue;
        }
        m.at[2] = m.ground + 0.3f;
        Explode(m.at, explosionType_.load());
        std::vector<int> one{m.smoke};
        EndSmoke(one);
        meteors_.erase(meteors_.begin() + static_cast<std::ptrdiff_t>(i));
    }
}

// Where a tornado or a black hole starts: in front of you, above the ground.
bool GameActions::PlaceSwirl(Refs& refs, const float me[3], Swirl& s, float forward, float up) {
    std::uint64_t to[4] = {};
    const std::uint64_t args[4] = {refs.me[0], refs.me[1], PackXy(0.0f, forward), Bits(0.0f)};
    if (!Native(native::kGetOffsetInWorldCoords, args, 4, to)) return false;
    s.at[0] = FloatOf(to[0]);
    s.at[1] = FloatOf(to[0], 1);
    s.at[2] = GroundUnder(s.at[0], s.at[1], me[2] + 20.0f);
    if (s.at[2] > me[2] + 19.0f) s.at[2] = me[2] - 1.0f;
    s.at[2] += up;
    s.heading = Random(0.0f, 6.28f);
    s.placed = Finite(s.at);
    return s.placed;
}

void GameActions::ToyTornado(Refs& refs, const float me[3], unsigned long long frame, float dt) {
    Swirl& t = tornado_;
    if (!t.placed && !PlaceSwirl(refs, me, t, 35.0f, 0.0f)) return;
    t.time += dt;
    t.heading += Random(-2.4f, 2.4f) * dt;
    // It wanders, and comes back when it's 90 m away.
    if (std::hypot(t.at[0] - me[0], t.at[1] - me[1]) > 90.0f) t.heading = std::atan2(me[1] - t.at[1], me[0] - t.at[0]);
    t.at[0] += std::cos(t.heading) * 5.0f * dt;
    t.at[1] += std::sin(t.heading) * 5.0f * dt;
    if (frame % 30 == 0) {
        const float g = GroundUnder(t.at[0], t.at[1], t.at[2] + 15.0f);
        if (std::fabs(g - t.at[2]) < 14.0f) t.at[2] = g;
    }
    constexpr int kPuffs = 16;
    const auto puff = [&](std::size_t i, float at[3]) {
        const float up = static_cast<float>(i) / kPuffs, r = 1.5f + up * up * 11.0f;
        const float a = t.time * (5.0f - up * 2.0f) + static_cast<float>(i) * 2.4f;
        at[0] = t.at[0] + std::cos(a) * r;
        at[1] = t.at[1] + std::sin(a) * r;
        at[2] = t.at[2] + 0.5f + up * 30.0f;
    };
    if (frame % 2 == 0) {
        float at[3];
        if (t.smoke.size() < kPuffs) {
            puff(t.smoke.size(), at);
            t.smoke.push_back(Smoke(at, 3.0f));
        }
        for (std::size_t i = 0; i < t.smoke.size(); ++i) {
            puff(i, at);
            MoveSmoke(t.smoke[i], at);
        }
        return;
    }
    for (int kind = 0; kind < 2; ++kind) {
        std::array<Around, 24> nearby{};
        const int n = Near(t.at, kind == 1, 24.0f, nearby.data(), static_cast<int>(nearby.size()));
        for (int i = 0; i < n; ++i) {
            const Around& a = nearby[static_cast<std::size_t>(i)];
            if (Spared(refs, a)) continue;
            const float dx = a.at[0] - t.at[0], dy = a.at[1] - t.at[1], d = std::max(0.5f, std::hypot(dx, dy));
            const float in = d > 5.0f ? 8.0f : -3.0f;
            Push(a, kind == 1, (-dy * 15.0f - dx * in) / d, (dx * 15.0f - dy * in) / d, a.at[2] - t.at[2] < 24.0f ? 7.0f : -2.0f);
        }
    }
}

// Pulls people and vehicles in and keeps them turning around it; deletes nobody.
void GameActions::ToyBlackHole(Refs& refs, const float me[3], unsigned long long frame, float dt) {
    Swirl& h = hole_;
    if (!h.placed && !PlaceSwirl(refs, me, h, 28.0f, 12.0f)) return;
    h.time += dt;
    constexpr int kPuffs = 10;
    const auto puff = [&](std::size_t i, float at[3]) {
        const float a = h.time * 4.0f + static_cast<float>(i) * 0.628f, tilt = static_cast<float>(i) * 0.9f;
        at[0] = h.at[0] + std::cos(a) * 1.6f;
        at[1] = h.at[1] + std::sin(a) * std::cos(tilt) * 1.6f;
        at[2] = h.at[2] + std::sin(a) * std::sin(tilt) * 1.6f;
    };
    if (frame % 2 == 0) {
        float at[3];
        if (h.smoke.size() < kPuffs) {
            puff(h.smoke.size(), at);
            h.smoke.push_back(Smoke(at, 2.5f));
        }
        for (std::size_t i = 0; i < h.smoke.size(); ++i) {
            puff(i, at);
            MoveSmoke(h.smoke[i], at);
        }
        return;
    }
    for (int kind = 0; kind < 2; ++kind) {
        std::array<Around, 24> nearby{};
        const int n = Near(h.at, kind == 1, 45.0f, nearby.data(), static_cast<int>(nearby.size()));
        for (int i = 0; i < n; ++i) {
            const Around& a = nearby[static_cast<std::size_t>(i)];
            if (Spared(refs, a)) continue;
            const float d[3] = {h.at[0] - a.at[0], h.at[1] - a.at[1], h.at[2] - a.at[2]};
            const float away = std::max(0.5f, std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]));
            const float pull = 6.0f + (45.0f - std::min(45.0f, away)) * 0.45f;
            if (away > 4.0f) {
                Push(a, kind == 1, d[0] / away * pull, d[1] / away * pull, d[2] / away * pull + 1.0f);
            } else {
                Push(a, kind == 1, -d[1] * 5.0f + d[0] * 2.0f, d[0] * 5.0f + d[1] * 2.0f, d[2] * 3.0f + 0.4f);
            }
        }
    }
}

void GameActions::ToyEarthquake(Refs& refs, const float me[3]) {
    static const std::uint32_t kJolt = Joaat("JOLT_SHAKE");
    const std::uint64_t shake[2] = {kJolt, Bits(Random(0.25f, 0.6f))};
    Native(kShakeCamera, shake, 2, nullptr);
    for (int kind = 0; kind < 2; ++kind) {
        std::array<Around, 32> nearby{};
        const int n = Near(me, kind == 1, 40.0f, nearby.data(), static_cast<int>(nearby.size()));
        for (int i = 0; i < n; ++i) {
            const Around& a = nearby[static_cast<std::size_t>(i)];
            if (Random(0.0f, 1.0f) > (kind == 1 ? 0.35f : 0.12f) || Spared(refs, a)) continue;
            Push(a, kind == 1, Random(-2.0f, 2.0f), Random(-2.0f, 2.0f), Random(1.0f, 3.0f));
        }
    }
}

void GameActions::ToyAntiGravity(Refs& refs, const float me[3]) {
    for (int kind = 0; kind < 2; ++kind) {
        std::array<Around, 32> nearby{};
        const int n = Near(me, kind == 1, 40.0f, nearby.data(), static_cast<int>(nearby.size()));
        for (int i = 0; i < n; ++i) {
            const Around& a = nearby[static_cast<std::size_t>(i)];
            if (Spared(refs, a)) continue;
            if (std::any_of(floating_.begin(), floating_.end(), [&](const Thing& t) { return t.ref[1] == a.ref[1]; })) {
                if (a.at[2] - me[2] > 20.0f) Push(a, true, 0.0f, 0.0f, 0.0f);  // they stop some 20 m up
                continue;
            }
            if (floating_.size() >= 64) break;
            const std::uint64_t args[3] = {a.ref[0], a.ref[1], 0};
            Push(a, kind == 1, Random(-0.6f, 0.6f), Random(-0.6f, 0.6f), Random(1.5f, 3.0f));
            Native(kHasGravity, args, 3, nullptr);
            floating_.push_back({{a.ref[0], a.ref[1]}, 0});
        }
    }
}

void GameActions::ToyZombies(Refs& refs, const float me[3], unsigned long long frame) {
    zombies_.erase(std::remove_if(zombies_.begin(), zombies_.end(), [&](const Thing& z) { return !Exists(z.ref); }), zombies_.end());
    std::array<Around, 48> nearby{};
    const int n = Near(me, false, 50.0f, nearby.data(), static_cast<int>(nearby.size()));
    for (int i = 0; i < n; ++i) {
        const Around& a = nearby[static_cast<std::size_t>(i)];
        const std::uint64_t dying[3] = {a.ref[0], a.ref[1], 1};
        if (!CanFight(a.entity) || Spared(refs, a) || StoryOwned(a.ref) || Yes(native::kIsPedDeadOrDying, dying, 3)) continue;
        auto known = std::find_if(zombies_.begin(), zombies_.end(), [&](const Thing& z) { return z.ref[1] == a.ref[1]; });
        if (known == zombies_.end()) {
            if (zombies_.size() >= 16) continue;
            Native(native::kRemoveAllPedAmmo, a.ref, 2, nullptr);  // hands and teeth only
            zombies_.push_back({{a.ref[0], a.ref[1]}, 0});
            known = zombies_.end() - 1;
        }
        if (frame < known->due) continue;
        known->due = frame + 600;
        const std::uint64_t fight[8] = {a.ref[0], a.ref[1], refs.me[0], refs.me[1], 0, 0, 0, 0};
        Native(kFight, fight, 8, nullptr);
    }
}

void GameActions::ToyCarRain(Refs& refs, const float me[3]) {
    std::array<Around, 48> nearby{};
    const int n = LookAround(refs, true, 200.0f, nearby.data(), static_cast<int>(nearby.size()));
    for (int i = n - 1; i >= 0; --i) {  // the farthest first: not the ones you see being taken
        const Around& a = nearby[static_cast<std::size_t>(i)];
        if (a.distance < 40.0f || StoryOwned(a.ref)) continue;
        const float turn = Random(0.0f, 6.28f), away = Random(8.0f, 35.0f);
        const std::uint64_t put[8] = {a.ref[0], a.ref[1], PackXy(me[0] + std::cos(turn) * away, me[1] + std::sin(turn) * away),
                                      Bits(me[2] + 40.0f), 0, 0, 0, Bits(-1.0f)};
        Native(kPlaceExactly, put, 8, nullptr);
        return Push(a, true, 0.0f, 0.0f, -12.0f);
    }
}

// The groups' feelings alone start no fight (2.0.0's Riot mode did only
// that, and people walked on): each person on foot is told who to fight, and
// told again when they stop. Their own reactions wait meanwhile, or they'd
// drop it and run.
void GameActions::ToyRiot(Refs& refs, const float me[3], unsigned long long frame) {
    constexpr std::size_t kMost = 24;
    if (scene_.load()) return;
    rioters_.erase(std::remove_if(rioters_.begin(), rioters_.end(), [&](const Rioter& r) { return !Exists(r.ref); }), rioters_.end());
    std::array<Around, 48> nearby{};
    const int n = Near(me, false, 60.0f, nearby.data(), static_cast<int>(nearby.size()));
    std::vector<const Around*> crowd;
    for (int i = 0; i < n && crowd.size() < kMost; ++i) {
        const Around& a = nearby[static_cast<std::size_t>(i)];
        const std::uint64_t dying[3] = {a.ref[0], a.ref[1], 1};
        if (CanFight(a.entity) && !Spared(refs, a) && !StoryOwned(a.ref) && !Yes(native::kIsPedDeadOrDying, dying, 3)) crowd.push_back(&a);
    }
    const bool onYou = riotOnYou_.load();
    if (crowd.empty() || (crowd.size() == 1 && !onYou)) return;
    // Whoever walked away keeps on until the end; the list only grows so far.
    if (rioters_.size() > 96) {
        for (std::size_t i = 0; i < 32; ++i) {
            const std::uint64_t calm[3] = {rioters_[i].ref[0], rioters_[i].ref[1], 0};
            Native(kHoldEvents, calm, 3, nullptr);
        }
        rioters_.erase(rioters_.begin(), rioters_.begin() + 32);
    }
    for (std::size_t i = 0; i < crowd.size(); ++i) {
        const Around& a = *crowd[i];
        auto known = std::find_if(rioters_.begin(), rioters_.end(), [&](const Rioter& r) { return r.ref[1] == a.ref[1]; });
        if (known == rioters_.end()) {
            const std::uint64_t hold[3] = {a.ref[0], a.ref[1], 1};
            Native(kHoldEvents, hold, 3, nullptr);
            for (std::uint64_t which : {46ull, 5ull}) {  // fights whatever the odds, and whoever is armed
                const std::uint64_t brave[4] = {a.ref[0], a.ref[1], which, 1};
                Native(kCombatAttribute, brave, 4, nullptr);
            }
            if (Random(0.0f, 1.0f) < 0.3f) {
                static const std::uint32_t kPistol = Joaat("LO_MISSION_DEFAULT_PISTOL"), kLoadOut = Joaat("LoadOut");
                const std::uint64_t arm[4] = {a.ref[0], a.ref[1], kPistol, kLoadOut};
                Native(native::kGiveWeaponCollectionToPed, arm, 4, nullptr);
            }
            rioters_.push_back({{a.ref[0], a.ref[1]}, {}, 0});
            known = rioters_.end() - 1;
        }
        if (frame < known->due) continue;
        known->due = frame + 180;
        const std::uint64_t theirs[4] = {a.ref[0], a.ref[1], known->target[0], known->target[1]};
        const std::uint64_t down[3] = {known->target[0], known->target[1], 1};
        if (Exists(known->target) && !Yes(native::kIsPedDeadOrDying, down, 3) && Yes(native::kIsPedInCombat, theirs, 4)) continue;
        const std::uint64_t* target = refs.me;
        if (crowd.size() > 1 && !(onYou && Random(0.0f, 1.0f) < 0.25f)) {
            // Someone else of the crowd, never themselves.
            const auto step = 1 + static_cast<std::size_t>(Random(0.0f, static_cast<float>(crowd.size() - 1) - 0.01f));
            target = crowd[(i + step) % crowd.size()]->ref;
        }
        known->target[0] = target[0];
        known->target[1] = target[1];
        const std::uint64_t fight[8] = {a.ref[0], a.ref[1], target[0], target[1], 0, 0, 0, 0};
        Native(kFight, fight, 8, nullptr);
    }
}

// ---------- The free camera ----------

// The game gives a camera to the script that asks, and faults where there's none (D-016): it's made, shown, given
// the city around it and taken away by CameraWork, in one of the game's script threads. Moving it needs none.
void GameActions::CameraWork() {
    const int job = cameraJob_.load();
    const unsigned long long frame = frames_.load();
    const std::uint32_t thread = ThisScriptThread();
    // The script it belongs to, while that one still comes by.
    if (job != kCameraStart && thread != cam_.thread && frame < cam_.asked + 30) return;
    cameraJob_ = kCameraIdle;  // first: a fault below must not bring this back at every call
    const auto cell = [&] { return static_cast<std::uint64_t>(static_cast<std::uint32_t>(cam_.id)); };
    const auto place = [&] {
        const std::uint64_t at[4] = {cell(), PackXy(cam_.at[0], cam_.at[1]), Bits(cam_.at[2]), 0};
        Native(kCameraPlace, at, 4, nullptr);
    };
    const auto focus = [&] {
        const std::uint64_t at[4] = {PackXy(cam_.at[0], cam_.at[1]), Bits(cam_.at[2]), 0, 0};
        Native(kFocusAt, at, 4, nullptr);
    };
    const auto show = [&](bool shown) {
        const std::uint64_t active[2] = {cell(), shown ? 1u : 0u}, args[6] = {shown ? 1u : 0u, 0, 0, 1, 0, 0};
        if (shown) Native(kCameraActive, active, 2, nullptr);
        Native(kShowCameras, args, 6, nullptr);
        if (!shown) Native(kCameraActive, active, 2, nullptr);
    };
    if (job == kCameraFocus) return focus();
    if (job == kCameraEnd) {
        show(false);
        const std::uint64_t gone[2] = {cell(), 0};
        Native(kDestroyCamera, gone, 2, nullptr);
        Native(kFocusBack, nullptr, 0, nullptr);
        cam_.id = -1;
        return;
    }
    for (const char* type : {"DEFAULT_SCRIPTED_CAMERA", "DEFAULT_SCRIPTED_FLY_CAMERA"}) {
        std::uint64_t made[4] = {};
        const std::uint64_t args[2] = {Joaat(type), 0};
        if (!Native(kCreateCamera, args, 2, made)) break;
        cam_.id = static_cast<std::int32_t>(made[0]);
        if (cam_.id >= 0) break;
    }
    if (cam_.id < 0) {
        cam_.failed = true;
        return Note("Free camera: the game gave no camera");
    }
    cam_.thread = thread;
    cam_.on = true;
    cam_.checked = cam_.held = false;
    cam_.tick = GetTickCount64();
    cam_.frame = frame;
    place();
    show(true);
    focus();
}

void GameActions::StepCamera(unsigned long long frame, bool on) {
    const auto cell = [&] { return static_cast<std::uint64_t>(static_cast<std::uint32_t>(cam_.id)); };
    const auto end = [&] {
        const std::uint64_t unfreeze[3] = {cam_.me[0], cam_.me[1], 0};
        if (Exists(cam_.me)) Native(native::kFreezeEntityPosition, unfreeze, 3, nullptr);
        cam_.on = false;
        cam_.asked = frame;
        cameraJob_ = kCameraEnd;
    };
    if (!on) {
        if (cam_.on) end();
        if (cameraJob_.load() == kCameraStart) cameraJob_ = kCameraIdle;
        cam_.failed = false;
        return;
    }
    if (cam_.failed || cameraJob_.load() == kCameraEnd) return;
    const unsigned long long now = GetTickCount64();
    if (!cam_.on) {
        if (cameraJob_.load() == kCameraStart) {
            if (frame < cam_.asked + 300) return;
            cameraJob_ = kCameraIdle;
            cam_.failed = true;
            return Note("Free camera: no script of the game came by to make it");
        }
        Refs refs;
        std::uint64_t from[4] = {};
        if (!PlayerRef(refs) || !Native(native::kGetGameplayCamCoord, nullptr, 0, from)) return;
        cam_.at[0] = FloatOf(from[0]);
        cam_.at[1] = FloatOf(from[0], 1);
        cam_.at[2] = FloatOf(from[1]);
        if (!Finite(cam_.at)) return;
        cam_.me[0] = refs.me[0];
        cam_.me[1] = refs.me[1];
        cam_.asked = frame;
        cameraJob_ = kCameraStart;
        return;
    }
    std::uint64_t rot[4] = {};
    const std::uint64_t order[1] = {2};
    if (!Native(native::kGetGameplayCamRot, order, 1, rot)) return;
    const float dt = std::min(static_cast<float>(now - cam_.tick) / 1000.0f, 0.1f);
    cam_.tick = now;
    const std::uint32_t input = flyInput_.load();
    const auto unpack = [input](int shift) { return static_cast<std::int8_t>((input >> shift) & 0xFF) / 100.0f; };
    float dir[3];
    CameraDirection(FloatOf(rot[0]), FloatOf(rot[1]), dir);
    const float heading = FloatOf(rot[1]);  // radians
    const float step = cameraSpeed_.load() * (((input >> 24) & 1) != 0 ? 4.0f : 1.0f) * dt;
    cam_.at[0] += (dir[0] * unpack(0) + std::cos(heading) * unpack(8)) * step;
    cam_.at[1] += (dir[1] * unpack(0) + std::sin(heading) * unpack(8)) * step;
    cam_.at[2] += (dir[2] * unpack(0) + unpack(16)) * step;
    if (!Finite(cam_.at)) return end();
    const std::uint64_t place[4] = {cell(), PackXy(cam_.at[0], cam_.at[1]), Bits(cam_.at[2]), 0};
    Native(kCameraPlace, place, 4, nullptr);
    const std::uint64_t turn[5] = {cell(), rot[0], rot[1], 2, 0};
    Native(kCameraTurn, turn, 5, nullptr);
    if (frame % 30 == 0 || !cam_.held) {
        cam_.held = true;
        // The player stays put, and the city loads around the camera.
        const std::uint64_t freeze[3] = {cam_.me[0], cam_.me[1], 1};
        if (Exists(cam_.me)) Native(native::kFreezeEntityPosition, freeze, 3, nullptr);
        if (cameraJob_.load() == kCameraIdle) {
            cam_.asked = frame;
            cameraJob_ = kCameraFocus;
        }
    }
    const std::uint64_t ask[1] = {cell()};
    if (!cam_.checked && frame >= cam_.frame + 40) {
        cam_.checked = true;
        if (HasNative(kCameraShown) && !Yes(kCameraShown, ask, 1)) {
            end();
            cam_.failed = true;
            Note("Free camera: the game doesn't show it here");
        }
    }
}

// ---------- One person, and objects ----------

void GameActions::DoPersonAct(PersonAct act) {
    Refs refs;
    if (!PlayerRef(refs) || !PositionOf(refs)) return;
    Around a;
    if (Exists(picked_)) {
        a.ref[0] = picked_[0];
        a.ref[1] = picked_[1];
    } else {
        const std::uintptr_t ped = CanPools() ? AimedPed() : 0;
        if (ped == 0 || !HandleOf(ped, a.ref)) return Note("Person: aim at someone first");
    }
    if (!CoordsOf(a.ref, a.at)) return Note("Person: they're gone");
    const auto on3 = [&](std::uint64_t hash, std::uint64_t value) {
        const std::uint64_t args[3] = {a.ref[0], a.ref[1], value};
        Native(hash, args, 3, nullptr);
    };
    const auto health = [&](std::uint64_t value) {
        const std::uint64_t args[7] = {a.ref[0], a.ref[1], value, 0, 0, 0, 0};
        Native(native::kSetEntityHealth, args, 7, nullptr);
    };
    const float dx = a.at[0] - FloatOf(refs.pos[0]), dy = a.at[1] - FloatOf(refs.pos[0], 1), d = std::max(0.3f, std::hypot(dx, dy));
    switch (act) {
        case PersonAct::Heal: {
            const std::uint64_t ask[3] = {a.ref[0], a.ref[1], 0};
            std::uint64_t full[4] = {};
            if (Native(native::kGetEntityMaxHealth, ask, 3, full)) health(full[0] & 0xFFFFFFFFu);
            return;
        }
        case PersonAct::Kill:
            on3(native::kSetEntityInvincible, 0);
            return health(0);
        case PersonAct::Freeze: return on3(native::kFreezeEntityPosition, 1);
        case PersonAct::LetMove: {
            on3(native::kFreezeEntityPosition, 0);
            on3(native::kSetEntityInvincible, 0);
            const std::uint64_t tasks[4] = {a.ref[0], a.ref[1], 1, 0};
            Native(native::kClearPedTasks, tasks, 4, nullptr);
            return;
        }
        case PersonAct::HandsUp: {
            const std::uint64_t args[7] = {a.ref[0], a.ref[1], 30000, refs.me[0], refs.me[1], 0xFFFFFFFFu, 0};
            Native(kHandsUp, args, 7, nullptr);
            return;
        }
        case PersonAct::Wander: {
            const std::uint64_t args[4] = {a.ref[0], a.ref[1], Bits(10.0f), 10};
            Native(kWander, args, 4, nullptr);
            return;
        }
        case PersonAct::FightYou:
        case PersonAct::Flee: {
            if (act == PersonAct::FightYou) {
                const auto around = direct::NearbyInPool(image_.base, direct::kPedPool, a.at, 3.0f, {Ped()}, 32);
                const bool can = std::any_of(around.begin(), around.end(), [&](const direct::PoolEntity& e) {
                    std::uint64_t ref[2] = {};
                    return HandleOf(e.entity, ref) && ref[1] == a.ref[1] && CanFight(e.entity);
                });
                if (!can) return Note("Person: this one can't fight");
            }
            const std::uint64_t args[8] = {a.ref[0], a.ref[1], refs.me[0], refs.me[1], 0, 0, 0, 0};
            Native(act == PersonAct::Flee ? kFleeFrom : kFight, args, act == PersonAct::Flee ? 6 : 8, nullptr);
            return;
        }
        case PersonAct::Bring: {
            const std::uint64_t args[4] = {refs.me[0], refs.me[1], PackXy(0.0f, 2.5f), Bits(0.0f)};
            std::uint64_t to[4] = {};
            if (Native(native::kGetOffsetInWorldCoords, args, 4, to)) Place(a.ref, to[0], to[1] & 0xFFFFFFFFu, false);
            return;
        }
        case PersonAct::GoTo:
            SafeLanding();
            return Place(CarRef(refs) ? refs.car : refs.me, PackXy(a.at[0] + 1.5f, a.at[1]), Bits(a.at[2] + 0.2f), false);
        case PersonAct::Guard: {
            // Their object, for what the game's own code takes.
            std::uintptr_t entity = 0;
            std::array<Around, 8> there{};
            const int n = Near(a.at, false, 3.0f, there.data(), static_cast<int>(there.size()));
            for (int i = 0; i < n; ++i) {
                if (there[static_cast<std::size_t>(i)].ref[1] == a.ref[1]) entity = there[static_cast<std::size_t>(i)].entity;
            }
            if (entity == 0) return Note("Person: they're gone");
            if (std::any_of(guards_.begin(), guards_.end(), [&](const Guard& g) { return g.ped == entity; })) {
                return Note("Recruit: already one of your bodyguards");
            }
            if (guards_.size() >= static_cast<std::size_t>(kMostGuards)) return Note("Recruit: you have the most bodyguards there can be");
            return MakeGuard(entity, 0);
        }
        case PersonAct::Throw: return StartLaunch(a.ref, a.at, dx / d * 14.0f, dy / d * 14.0f, 14.0f);
        case PersonAct::KnockOut: return KnockOut(a.ref);
        case PersonAct::Burn: {
            const std::uint64_t args[5] = {a.ref[0], a.ref[1], Bits(0.0f), 0, 0};
            Native(kEntityFire, args, 5, nullptr);
            return;
        }
        case PersonAct::Unhurtable: return on3(native::kSetEntityInvincible, 1);
        case PersonAct::Copy:
            if (const std::uint64_t model = ModelOf(a.ref)) AskScript(kMakeModel, model);
            return;
        case PersonAct::PlayAs:
            KeepHere(a.ref);
            return AskBody(a.ref, false);
        case PersonAct::Delete: {
            PartnerRef(refs);
            if (StoryOwned(a.ref) || (refs.partner[0] != 0 && a.ref[1] == refs.partner[1]) ||
                (body_.step != kBodyYours && a.ref[1] == body_.yours[1])) {
                return Note("Person: the story needs them, so they stay");
            }
            Away(a.ref, kAwayPerson);
            picked_[0] = picked_[1] = 0;
            return;
        }
        case PersonAct::Count: return;
    }
}

// The object nearest what the camera looks at, else the vehicle there.
void GameActions::PickObjectAimed() {
    Refs refs;
    float hit[3] = {};
    if (!CanPools() || !PlayerRef(refs) || !AimPoint(refs, hit)) return Note("Object: aim at one first");
    std::uint64_t found[2] = {};
    for (std::uint32_t pool : {direct::kObjectPool, direct::kVehiclePool}) {
        float best = 3.5f;
        for (const auto& e : direct::NearbyInPool(image_.base, pool, hit, best, {}, 16)) {
            std::uint64_t ref[2] = {};
            if (e.distance >= best || !HandleOf(e.entity, ref)) continue;
            best = e.distance;
            found[0] = ref[0];
            found[1] = ref[1];
        }
        if (found[0] != 0) break;
    }
    if (found[0] == 0) return Note("Object: nothing there the game can move");
    PickObject(found);
}

void GameActions::PickObject(const std::uint64_t ref[2]) {
    if (object_[1] != ref[1]) {
        lastObject_[0] = object_[0];
        lastObject_[1] = object_[1];
    }
    object_[0] = ref[0];
    object_[1] = ref[1];
    KeepHere(ref);
    Note("Object: picked");
}

void GameActions::DoObjectAct(ObjectAct act) {
    Refs refs;
    if (!Exists(object_)) return Note("Object: pick one first");
    float at[3] = {};
    if (!PlayerRef(refs) || !CoordsOf(object_, at)) return;
    const auto put = [&](float x, float y, float z) {
        const std::uint64_t args[8] = {object_[0], object_[1], PackXy(x, y), Bits(z), 0, 0, 0, Bits(-1.0f)};
        Native(kPlaceExactly, args, 8, nullptr);
    };
    const auto freeze = [&](bool on) {
        const std::uint64_t args[3] = {object_[0], object_[1], on ? 1u : 0u};
        Native(native::kFreezeEntityPosition, args, 3, nullptr);
        if (PutObject* mine = ObjectPut(object_)) mine->still = on;
    };
    switch (act) {
        case ObjectAct::Bring: {
            const std::uint64_t args[4] = {refs.me[0], refs.me[1], PackXy(0.0f, 3.5f), Bits(0.0f)};
            std::uint64_t to[4] = {};
            if (Native(native::kGetOffsetInWorldCoords, args, 4, to)) put(FloatOf(to[0]), FloatOf(to[0], 1), FloatOf(to[1]));
            return;
        }
        case ObjectAct::Up:
        case ObjectAct::Down:
            freeze(true);  // else it falls back
            return put(at[0], at[1], at[2] + (act == ObjectAct::Up ? objectStep_.load() : -objectStep_.load()));
        case ObjectAct::Away:
        case ObjectAct::Closer:
        case ObjectAct::ToLeft:
        case ObjectAct::ToRight: return NudgeObject(act);
        case ObjectAct::Left:
        case ObjectAct::Right: {
            std::uint64_t heading[4] = {};
            if (!Native(native::kGetEntityHeading, object_, 2, heading)) return;
            float to = FloatOf(heading[0]) + (act == ObjectAct::Left ? objectTurn_.load() : -objectTurn_.load());
            if (to >= 360.0f) to -= 360.0f;
            if (to < 0.0f) to += 360.0f;
            const std::uint64_t args[3] = {object_[0], object_[1], Bits(to)};
            Native(native::kSetEntityHeading, args, 3, nullptr);
            return;
        }
        case ObjectAct::Freeze: return freeze(true);
        case ObjectAct::LetMove: return freeze(false);
        case ObjectAct::Throw: {
            freeze(false);
            direct::Camera camera;
            if (!direct::ReadCamera(image_.base, camera)) return;
            const std::uint64_t args[4] = {object_[0], object_[1], PackXy(camera.forward[0] * 25.0f, camera.forward[1] * 25.0f),
                                           Bits(camera.forward[2] * 25.0f + 6.0f)};
            Native(native::kSetEntityVelocity, args, 4, nullptr);
            return;
        }
        case ObjectAct::Copy:
            if (const std::uint64_t model = ModelOf(object_)) AskScript(kMakeObject, model);
            return;
        case ObjectAct::AttachToCar:
        case ObjectAct::AttachToLast: return DoAttach(act == ObjectAct::AttachToCar);
        case ObjectAct::Detach: return DoDetach();
        case ObjectAct::Delete: {
            if ((LastCarRef(refs) && refs.last[1] == object_[1]) || (CarRef(refs) && refs.car[1] == object_[1])) {
                return Note("Object: that's your vehicle, so it stays");
            }
            ForgetObject(object_);
            DeleteObject(object_);
            object_[0] = object_[1] = 0;
            return;
        }
        case ObjectAct::Count: return;
    }
}

// ---------- Play as ----------
// Control moves to another body (Kerosene worked out the native); your own
// character is hidden near you, never deleted, and gets it back.

void GameActions::AskControl() {
    body_.until = GetTickCount64() + 3000;
    Request r;
    r.kind = Kind::Body;
    AcquireSRWLockExclusive(&lock_);
    scriptQueue_.push_back(r);
    scriptAsked_ = static_cast<int>(scriptQueue_.size());
    ReleaseSRWLockExclusive(&lock_);
}

void GameActions::AskBody(const std::uint64_t to[2], bool made) {
    if (!CanPlayAs()) return Note("Play as: the game can't do it here");
    if (body_.step == kBodyGoing || body_.step == kBodyReturning) return;
    if (!Exists(to)) return Note("Person: they're gone");
    Refs refs;
    if (!PlayerRef(refs) || refs.me[1] == to[1]) return;
    if (body_.step == kBodyYours) {
        body_ = {};
        body_.yours[0] = refs.me[0];
        body_.yours[1] = refs.me[1];
    }
    body_.to[0] = to[0];
    body_.to[1] = to[1];
    body_.toMade = made;
    body_.step = kBodyGoing;
    AskControl();
}

void GameActions::DoBody() {
    if (body_.step != kBodyGoing && body_.step != kBodyReturning) return;
    const bool back = body_.step == kBodyReturning;
    const std::uint64_t* to = back ? body_.yours : body_.to;
    std::uint64_t index[4] = {};
    if (!Exists(to) || !Native(native::kGetPlayerIndex, nullptr, 0, index)) return;
    // The first flag: a body made for it, or yours again after one.
    const bool fresh = back ? body_.nowMade : body_.toMade;
    const std::uint64_t args[6] = {index[0], to[0], to[1], fresh ? 1u : 0u, 0, 0};
    Native(kChangePlayerPed, args, 6, nullptr);
}

void GameActions::HideBody(const std::uint64_t ref[2], bool hide) {
    if (!Exists(ref)) return;
    const std::uint64_t off = hide ? 0u : 1u, on = hide ? 1u : 0u;
    const std::uint64_t shown[3] = {ref[0], ref[1], off}, solid[5] = {ref[0], ref[1], off, off, 0},
                        still[3] = {ref[0], ref[1], on};
    if (hide) KeepHere(ref);
    Native(native::kSetEntityVisible, shown, 3, nullptr);
    Native(kCollision, solid, 5, nullptr);
    Native(native::kFreezeEntityPosition, still, 3, nullptr);
    Native(native::kSetEntityInvincible, still, 3, nullptr);
}

// The body you leave: one ViceX made goes away, one of the street's goes back to its life.
void GameActions::LeaveBody(const std::uint64_t ref[2], bool made) {
    if (!Exists(ref)) return;
    const std::uint64_t mortal[3] = {ref[0], ref[1], 0}, group[3] = {ref[0], ref[1], body_.theirGroup};
    Native(native::kSetEntityInvincible, mortal, 3, nullptr);
    if (!made && body_.theirGroup != 0) Native(kSetRelationshipGroup, group, 3, nullptr);
    alignas(16) std::uint64_t gone[2] = {ref[0], ref[1]};
    const std::uint64_t at[1] = {reinterpret_cast<std::uint64_t>(gone)};
    Native(made ? kDeletePed : kNoLongerNeeded, at, 1, nullptr);
}

void GameActions::StepBody(unsigned long long frame) {
    if (body_.step == kBodyYours) return;
    if (body_.swap) return StepSwap(frame);
    Refs refs;
    if (!PlayerRef(refs)) return;
    const auto is = [&](const std::uint64_t* ref) { return refs.me[0] == ref[0] && refs.me[1] == ref[1]; };
    const auto done = [&] {
        body_ = {};
        playingAs_ = false;
    };
    const unsigned long long now = GetTickCount64();
    if (body_.step == kBodyGoing) {
        if (is(body_.to)) {
            if (body_.now[0] == 0) {
                HideBody(body_.yours, true);
            } else {
                LeaveBody(body_.now, body_.nowMade);
            }
            body_.now[0] = body_.to[0];
            body_.now[1] = body_.to[1];
            body_.nowMade = body_.toMade;
            // On your side of every quarrel while you're them.
            std::uint64_t mine[4] = {}, theirs[4] = {};
            if (Native(native::kGetPedRelationshipGroupHash, body_.yours, 2, mine) &&
                Native(native::kGetPedRelationshipGroupHash, body_.now, 2, theirs) && static_cast<std::uint32_t>(mine[0]) != 0) {
                body_.theirGroup = static_cast<std::uint32_t>(theirs[0]);
                const std::uint64_t group[3] = {body_.now[0], body_.now[1], mine[0] & 0xFFFFFFFFu};
                Native(kSetRelationshipGroup, group, 3, nullptr);
            }
            body_.step = kBodyAway;
            playingAs_ = true;
            return Note("Play as: you're them now. Go back to your character before you save");
        }
        if (now > body_.until) {
            if (body_.toMade) LeaveBody(body_.to, true);
            body_.step = body_.now[0] != 0 ? kBodyAway : kBodyYours;
            Note("Play as: the game didn't let you");
        }
        return;
    }
    if (body_.step == kBodyReturning) {
        if (is(body_.yours)) {
            float at[3] = {};
            const bool known = Exists(body_.now) && CoordsOf(body_.now, at) && Finite(at);
            HideBody(body_.yours, false);
            if (known) Place(body_.yours, PackXy(at[0], at[1]), Bits(at[2]), false);
            SafeLanding();
            LeaveBody(body_.now, body_.nowMade);
            done();
            return Note("Play as: you're yourself again");
        }
        if (now > body_.until) {
            if (body_.tries++ < 4) return AskControl();
            body_.step = kBodyAway;
            Note("Play as: the game didn't give your character back; try again");
        }
        return;
    }
    if (frame < body_.next) return;
    body_.next = frame + 30;
    if (is(body_.yours)) {  // the game switched by itself (a mission)
        HideBody(body_.yours, false);
        LeaveBody(body_.now, body_.nowMade);
        return done();
    }
    if (!is(body_.now)) return;
    if (!Exists(body_.yours)) {
        done();
        return Note("Play as: the game took your character away; load your save to get them back");
    }
    const std::uint64_t dying[3] = {body_.now[0], body_.now[1], 1};
    if (Yes(native::kIsPedDeadOrDying, dying, 3)) {
        body_.step = kBodyReturning;
        body_.tries = 0;
        return AskControl();
    }
    // Your own character near, so the game keeps them.
    float at[3] = {};
    if (CoordsOf(body_.now, at) && Finite(at)) {
        const std::uint64_t put[8] = {body_.yours[0], body_.yours[1], PackXy(at[0], at[1]), Bits(at[2] + 0.1f), 0, 0, 0, Bits(-1.0f)};
        Native(kPlaceExactly, put, 8, nullptr);
    }
}

// ---------- Items, weapons and parts by name ----------

bool GameActions::ReadThings() {
    if (!things_.empty()) return true;
    std::uintptr_t catalog = 0, items = 0;
    std::uint16_t count = 0;
    const std::uintptr_t at = At(Site::ItemCatalog);
    if (at == 0 || !Get(at, catalog) || !Heap(catalog) || !Get(catalog + 0x58, items) || !Heap(items) ||
        !Get(catalog + 0x60, count) || count == 0) {
        return false;
    }
    std::vector<std::uint8_t> raw(static_cast<std::size_t>(count) * 0x68);
    if (!ReadGame(items, raw.data(), raw.size())) return false;
    for (std::size_t i = 0; i < count; ++i) {
        std::uint32_t item = 0, type = 0, itemClass = 0;
        std::memcpy(&item, raw.data() + i * 0x68, 4);
        std::memcpy(&type, raw.data() + i * 0x68 + 0x14, 4);
        std::memcpy(&itemClass, raw.data() + i * 0x68 + 0x18, 4);
        for (int k = 0; item != 0 && k < kItemKindCount; ++k) {
            if (kItemKinds[k].itemClass != itemClass || (kItemKinds[k].type != 0 && kItemKinds[k].type != type)) continue;
            things_.emplace_back(item, static_cast<std::int16_t>(k));
            break;
        }
    }
    Note("Items in the game's catalog", static_cast<long long>(things_.size()));
    return !things_.empty();
}

bool GameActions::CanItems() const {
    using direct::Fn;
    return Hooked() && At(Site::ItemCatalog) != 0 &&
           direct_.HasAll({Fn::PedInventory, Fn::InventoryReady, Fn::MoneySplit, Fn::InvCreateBatch, Fn::TxRequestInit,
                           Fn::TxAddRequest, Fn::TxRequestFree, Fn::InvSubmitBatch, Fn::GameFree});
}

bool GameActions::GiveItem(std::uint32_t item) {
    if (!CanItems()) return false;
    struct Job {
        GameActions* self;
        std::uint32_t item;
        std::int64_t given;
    } job{this, item, -1};
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            const std::uintptr_t owner = g.PlayerInventory();
            std::uint32_t id = 0, parts = 0;
            std::uintptr_t inner = 0, wallet = 0;
            if (owner == 0 || !Get(owner + 0xC, id) || !Get(owner + 0x10, inner) || !Get(owner + 0x198, wallet) || !Heap(wallet)) return;
            if (g.direct_.As<std::uint32_t (*)(std::uint32_t, std::uintptr_t)>(direct::Fn::InventoryReady)(id, inner) == 0) return;
            j->given = g.PayIn(wallet, j->item, 1, 0, parts);
        },
        &job);
    if (!ok) Note("Giving an item: the game's inventory code faulted");
    return ok && job.given > 0;
}

// A vehicle's slots, what's in each, and (parts) all that fit.
bool GameActions::ReadParts(CarParts& out, bool parts) {
    Refs refs;
    std::uint32_t id = 0;
    const std::uintptr_t car = PlayerVehicle();
    if (car == 0 || !CarRef(refs) || !Get(car + direct::kEntityId, id) ||
        !direct_.HasAll({direct::Fn::ModSlots, direct::Fn::ModSlotItems, direct::Fn::GameFree})) {
        return false;
    }
    struct Job {
        GameActions* self;
        CarParts* out;
        std::uint32_t id;
        bool parts;
    } job{this, &out, id, parts};
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            struct List {
                std::uint32_t room = 0, count = 0;
                std::uint32_t* at = nullptr;
                std::uint64_t spare[2] = {};
            };
            const auto take = [&](List& list, std::vector<std::uint32_t>& to) {
                for (std::uint32_t i = 0; list.at != nullptr && i < std::min<std::uint32_t>(list.count, 1024); ++i) {
                    std::uint32_t v = 0;
                    if (Get(reinterpret_cast<std::uintptr_t>(list.at + i), v) && v != 0) to.push_back(v);
                }
                if (list.at != nullptr) g.direct_.As<void (*)(void*)>(direct::Fn::GameFree)(list.at);
            };
            alignas(16) List slots;
            g.direct_.As<void (*)(std::uint32_t, List*)>(direct::Fn::ModSlots)(j->id, &slots);
            take(slots, j->out->slots);
            for (std::size_t s = 0; j->parts && s < j->out->slots.size(); ++s) {
                alignas(16) List fits;
                std::vector<std::uint32_t> items;
                g.direct_.As<void (*)(std::uint32_t, std::uint32_t, List*)>(direct::Fn::ModSlotItems)(j->id, j->out->slots[s], &fits);
                take(fits, items);
                for (std::uint32_t item : items) j->out->parts.emplace_back(item, static_cast<int>(s));
            }
        },
        &job);
    if (!ok) Note("Reading the vehicle's parts: the game's code faulted");
    for (std::uint32_t slot : out.slots) {
        const std::uint64_t args[3] = {refs.car[0], refs.car[1], slot};
        std::uint64_t now[4] = {};
        const std::uint32_t item = Native(kPartInSlot, args, 3, now) ? static_cast<std::uint32_t>(now[0]) : 0;
        out.fitted.push_back(item == slot ? 0 : item);
    }
    return ok && !out.slots.empty();
}

// A saved vehicle's parts, two at a time once it's there.
void GameActions::StepFitting(unsigned long long frame) {
    if (fitting_.at >= fitting_.parts.size() || frame < fitting_.next) return;
    fitting_.next = frame + 2;
    if (!Exists(fitting_.car)) {
        fitting_ = {};
        return;
    }
    for (int i = 0; i < 2 && fitting_.at < fitting_.parts.size(); ++i) {
        const std::uint32_t item = fitting_.parts[fitting_.at++];
        const std::uint64_t ask[1] = {item};
        std::uint64_t out[4] = {};
        const std::uint32_t slot = Native(kSlotOfPart, ask, 1, out) ? static_cast<std::uint32_t>(out[0]) : 0;
        if (slot != 0 && slot != item) FitPaint(fitting_.car, slot, item);
    }
    if (fitting_.at >= fitting_.parts.size()) {
        Note("Saved vehicle: its parts are on");
        fitting_ = {};
    }
}

// The weapons of `want` given, in one go (StepWeapons).
void GameActions::QueueWeapons(const std::vector<std::uint32_t>& want, bool pick) {
    weaponQueue_.clear();
    for (const auto& weapon : weaponCatalog_) {
        if (std::find(want.begin(), want.end(), weapon.first) != want.end()) weaponQueue_.push_back(weapon);
    }
    weaponAt_ = 0;
    weaponsGiven_ = weaponsMelee_ = weaponsBatched_ = weaponsCarried_ = 0;
    weaponToHold_ = 0;
    weaponsPicked_ = !pick;
}

void GameActions::StepExtras(unsigned long long frame) {
    StepBody(frame);
    StepFitting(frame);
    StepPutUpright(frame);
    StepDrive();
    StepGunParts(frame);
    StepTraining();
    StepNames();
    if (loadoutAt_ == 0 || frame < loadoutAt_) return;
    loadoutAt_ = 0;
    std::vector<std::uint32_t> want;
    AcquireSRWLockExclusive(&lock_);
    want.swap(loadoutWant_);
    gunWork_ = {};
    gunWork_.want.swap(gunPartsWant_);
    ReleaseSRWLockExclusive(&lock_);
    if (ReadWeapons()) QueueWeapons(want, false);  // these fitted together when they were saved
    gunWork_.next = frame + 60;
}

void GameActions::DoExtra(ExtraOp op, std::uint64_t word, std::uint32_t second) {
    Refs refs;
    if (!PlayerRef(refs)) return;
    const auto item = static_cast<std::uint32_t>(word);
    Answer answer;
    answer.what = op;
    const auto tell = [&] {
        std::stable_sort(answer.list.begin(), answer.list.end(), [](const NamedPiece& a, const NamedPiece& b) {
            if (a.name.empty() != b.name.empty()) return b.name.empty();
            return a.name < b.name;
        });
        Tell(std::move(answer));
    };
    switch (op) {
        case ExtraOp::Shockwave: return DoShockwave(30.0f, 22.0f);
        case ExtraOp::PutUpright: return DoPutUpright();
        case ExtraOp::DriveToWaypoint:
        case ExtraOp::DriveAround:
        case ExtraOp::DriveStop: return DoDrive(op);
        case ExtraOp::GroundSlam: {
            float at[3] = {};
            if (slam_.step != 0 || !CoordsOf(refs.me, at)) return;
            if (CarRef(refs)) return Note("Ground slam: on foot only");
            SafeLanding();
            StartLaunch(refs.me, at, 0.0f, 0.0f, 14.0f);
            slam_.step = 1;
            slam_.until = frames_.load() + 400;
            slam_.lastZ = at[2];
            return;
        }
        case ExtraOp::EjectorSeat: {
            float at[3] = {};
            if (!CarRef(refs) || !CoordsOf(refs.me, at)) return Note("Ejector seat: get in a vehicle first");
            SafeLanding();
            const std::uint64_t out[4] = {refs.me[0], refs.me[1], 0, 0};
            Native(kDropTasks, out, 4, nullptr);
            at[2] += 1.6f;
            return StartLaunch(refs.me, at, 0.0f, 0.0f, 24.0f);
        }
        case ExtraOp::Animation: return Animate(item, second);
        case ExtraOp::PickPerson: {
            const std::uintptr_t ped = CanPools() ? AimedPed() : 0;
            if (ped != 0 && HandleOf(ped, picked_)) return Note("Person: picked");
            picked_[0] = picked_[1] = 0;
            return Note("Person: aim at someone first");
        }
        case ExtraOp::PersonDo:
            if (word < static_cast<std::uint64_t>(PersonAct::Count)) DoPersonAct(static_cast<PersonAct>(word));
            return;
        case ExtraOp::BackToYou:
            if (body_.step != kBodyAway) return Note("Play as: you're already yourself");
            body_.step = kBodyReturning;
            body_.tries = 0;
            return AskControl();
        case ExtraOp::PickObject: return PickObjectAimed();
        case ExtraOp::ObjectDo:
            if (word < static_cast<std::uint64_t>(ObjectAct::Count)) DoObjectAct(static_cast<ObjectAct>(word));
            return;
        case ExtraOp::ItemList:
            answer.ok = ReadThings();
            answer.model = word;
            for (const auto& [thing, kind] : things_) {
                if (static_cast<std::uint64_t>(kind) == word) answer.list.push_back({thing, kind, ItemName(thing, false)});
            }
            return tell();
        case ExtraOp::ItemGive:
            return Note(GiveItem(item) ? "Items: it's yours" : "Items: the game wouldn't take it (full, or not for you)");
        case ExtraOp::WeaponList:
            answer.ok = ReadWeapons();
            for (const auto& [weapon, ammo] : weaponCatalog_) answer.list.push_back({weapon, ammo ? 1 : 0, ItemName(weapon, false)});
            return tell();
        case ExtraOp::WeaponGive:
            if (PlayerInventory() != 0 && ReadWeapons() && weaponAt_ >= weaponQueue_.size()) QueueWeapons({item}, true);
            return;
        case ExtraOp::PartsRead: {
            CarParts parts;
            answer.ok = ReadParts(parts, true);
            for (const auto& [part, slot] : parts.parts) answer.list.push_back({part, slot, ItemName(part, false)});
            answer.slots = std::move(parts.slots);
            answer.fitted = std::move(parts.fitted);
            return tell();
        }
        case ExtraOp::PartFit:
            if (CarRef(refs) && FitPaint(refs.car, second, item)) Note("Parts: fitted");
            return;
        case ExtraOp::PartOff: {
            if (!CarRef(refs)) return;
            const std::uint32_t now = PaintIn(refs.car, item);
            if (now == 0) return Note("Parts: nothing fitted there");
            const std::uint64_t args[3] = {refs.car[0], refs.car[1], now};
            Native(kRemovePart, args, 3, nullptr);
            return Note("Parts: taken off");
        }
        case ExtraOp::CarRead: {
            CarParts parts;
            if (CarRef(refs)) answer.model = ModelOf(refs.car);
            answer.ok = answer.model != 0;
            if (answer.ok) ReadParts(parts, false);
            for (std::uint32_t part : parts.fitted) {
                if (part != 0) answer.fitted.push_back(part);
            }
            return tell();
        }
        case ExtraOp::LoadoutRead: {
            struct Job {
                GameActions* self;
                Answer* answer;
            } job{this, &answer};
            answer.ok = Safely(
                [](void* context) {
                    auto* j = static_cast<Job*>(context);
                    for (std::uintptr_t weapon : j->self->CarriedWeapons()) {
                        std::uintptr_t def = 0;
                        std::uint32_t hash = 0;
                        if (Get(weapon + 0x28, def) && Heap(def) && Get(def + 0x20, hash) && hash != 0) j->answer->fitted.push_back(hash);
                    }
                },
                &job);
            if (answer.ok) ReadLoadoutParts(answer.fitted, answer.slots);
            return tell();
        }
        case ExtraOp::LoadoutGive: {
            const float none[3] = {};
            DoDirect(DirectOp::RemoveAllWeapons, none, 0);
            loadoutAt_ = frames_.load() + 45;  // the old ones go first
            return;
        }
        case ExtraOp::LookRead:
        case ExtraOp::LookWear:
        case ExtraOp::LookCopy: {
            struct Job {
                GameActions* self;
                ExtraOp op;
            } job{this, op};
            if (!Safely(
                    [](void* context) {
                        auto* j = static_cast<Job*>(context);
                        j->self->DoLook(j->op);
                    },
                    &job)) {
                Note("Wardrobe: the game's clothing code faulted; the wardrobe is off until the game restarts");
                wardrobeOff_ = true;
            }
            return;
        }
        case ExtraOp::CameraRead:
        case ExtraOp::CameraGo:
            if (!cam_.on) return Note("Free camera: turn it on first");
            if (op == ExtraOp::CameraRead) {
                answer.ok = true;
                std::memcpy(answer.at, cam_.at, sizeof(answer.at));
                return tell();
            }
            if (word == 1) {
                SafeLanding();
                return Place(refs.me, PackXy(cam_.at[0], cam_.at[1]), Bits(cam_.at[2]), false);
            }
            for (int i = 0; i < 3; ++i) cam_.at[i] = cameraWant_[static_cast<std::size_t>(i)].load();
            return;
        case ExtraOp::Swap: return DoSwap();
        case ExtraOp::TrainingRead: return DoTraining(false, 0);
        case ExtraOp::TrainingSet: return DoTraining(true, item);
        case ExtraOp::ObjectsNear:
            ListObjects(answer);
            return Tell(std::move(answer));
        case ExtraOp::ObjectPickNear:
            if (item >= nearObjects_.size() || !Exists(nearObjects_[item].data())) return Note("Object: it's gone; list them again");
            return PickObject(nearObjects_[item].data());
        case ExtraOp::ObjectRead:
            answer.ok = Exists(object_);
            if (!answer.ok) return Note("Object: pick one first");
            answer.model = ModelOf(object_);
            return tell();
        case ExtraOp::Names: return StartNames();
        case ExtraOp::SceneRead: return DoSceneRead();
        case ExtraOp::SceneLoad: return DoSceneLoad();
        case ExtraOp::SceneClear: return DoSceneClear();
    }
}

}  // namespace vicex::gta6
