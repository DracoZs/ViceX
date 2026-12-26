// Brakes, aim assist, the story's other character, objects attached and
// listed, animations for others, the free camera's places, the spawn limit
// and the names the search reads, on the game's thread. What each does and
// with which of the game's natives comes from Kerosene's documented methods
// (docs/v2/12-kerosene-audit.md); the code is ViceX's own. Nothing here runs
// unless its option is on or was just asked.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>

#include "gta6/Challenges.h"
#include "gta6/GameActions.h"
#include "gta6/GameHelpers.h"
#include "gta6/Upright.h"

namespace vicex::gta6 {
using namespace help;
namespace {

constexpr std::uint64_t kSpeedVector = 0x95BE623A0D24F67E;       // GET_ENTITY_SPEED_VECTOR(entity, relative)
constexpr std::uint64_t kInWater = 0x53BB98DC221A3EDA;           // IS_ENTITY_IN_WATER(entity)
constexpr std::uint64_t kDriver = 0x8F49AC9944BF22DD;            // GET_PED_IN_VEHICLE_SEAT(vehicle, seat)
constexpr std::uint64_t kOneBullet = 0x389F90D37989AB34;         // SHOOT_SINGLE_BULLET_BETWEEN_COORDS(from, to, damage, true, weapon, owner, true, 300f, false)
constexpr std::uint64_t kSeesTarget = 0x9EF2F8DE152BD21C;        // CAN_PED_IN_COMBAT_SEE_TARGET(ped, target)
constexpr std::uint64_t kExists = 0xD1F0E9882BD42914;            // DOES_ENTITY_EXIST(entity)
constexpr std::uint64_t kDropTasks = 0x834CDF67555CB075;         // CLEAR_PED_TASKS_IMMEDIATELY(ped, 0, 0)
constexpr std::uint64_t kScenario = 0xEDD6EAB0ADB4ABC9;          // TASK_START_SCENARIO_IN_PLACE_HASH(ped, name, -1, enter, 0, -1f, 0)
constexpr std::uint64_t kCollision = 0xF6BAC47309907DF6;         // SET_ENTITY_COLLISION(entity, on, physics, 0)
constexpr std::uint64_t kPlaceExactly = 0x53E25C7ADC65CCAE;      // SET_ENTITY_COORDS_NO_OFFSET(entity, place, 0, 0, 0, -1f)
constexpr std::uint64_t kAttach = 0x54F86920946442C7;            // ATTACH_ENTITY_TO_ENTITY(entity, to, 0, offset, turn, 4 flags, 2)
constexpr std::uint64_t kDetach = 0x4071352C9B321629;            // DETACH_ENTITY(entity, 0, 0)
constexpr std::uint64_t kAttached = 0x40A63F48119529C5;          // IS_ENTITY_ATTACHED(entity)
constexpr std::uint64_t kTurnOf = 0x3CD34B701F635079;            // GET_ENTITY_ROTATION(entity, order)
constexpr std::uint64_t kCharacterOfPed = 0xE14D40F7F7B2B95D;    // (ped) -> the story character it is, 0 none
constexpr std::uint64_t kStoryCharacter = 0xCFF4391AEED220A9;    // VI_GET_PERSISTENT_CHARACTER(hash) -> its record
constexpr std::uint64_t kStoryCharacterOk = 0x6ECCAA0C7FF20C03;  // _IS_PERSISTENT_CHARACTER_VALID(record)
constexpr std::uint64_t kStoryCharacterPed = 0x9351E011CE38F58E; // _GET_PERSCHAR_PED_INDEX(record) -> ped
constexpr std::uint64_t kBringStoryCharacter = 0x88668B8DF3523C56;  // _FORCE_SPAWN_PERSCHAR(record)
constexpr std::uint64_t kReadyForSwitch = 0x317FC19343F91A7B;    // (ped) -> bool
constexpr std::uint64_t kSwitching = 0xAD6886E212DF34E0;         // IS_PLAYER_SWITCH_IN_PROGRESS()
constexpr std::uint64_t kFadedOut = 0x20D007B80AB8D37F;          // IS_SCREEN_FADED_OUT()

float HeadingOf(const std::uint64_t out[4]) {
    float h = FloatOf(out[0]);
    return std::isfinite(h) ? std::remainder(h, 360.0f) : 0.0f;
}

}  // namespace

// ---------- Flip upright ----------

namespace {
constexpr int kUprightTries = 3;
constexpr unsigned long long kUprightLook = 45;  // frames for it to settle
}  // namespace

void GameActions::DoPutUpright() {
    Refs refs;
    if (!CarRef(refs)) return Note("Flip upright: get in a vehicle first");
    const auto call = [this](std::uint64_t hash, std::initializer_list<std::uint64_t> args, std::uint64_t* out) {
        return Native(hash, args.begin(), static_cast<int>(args.size()), out);
    };
    const bool again = righting_.next != 0 && righting_.car[0] == refs.car[0] && righting_.car[1] == refs.car[1];
    const int tries = again ? righting_.tries : 0;
    righting_ = {};
    // Higher each time: something may have been in its way.
    switch (upright::PutUpright(refs.car[0], refs.car[1], 0.6f + 0.6f * static_cast<float>(tries), call)) {
        case upright::Result::Unknown: return Note("Flip upright: only set on the ground, the rest isn't there in this game version");
        case upright::Result::OnWheels: return Note("Flip upright: it was on its wheels");
        case upright::Result::InTheAir: return Note("Flip upright: turned level in the air");
        case upright::Result::Turned: break;
    }
    righting_.car[0] = refs.car[0];
    righting_.car[1] = refs.car[1];
    righting_.next = frames_.load() + kUprightLook;
    righting_.tries = tries + 1;
    Note("Flip upright: turned, try", righting_.tries);
}

void GameActions::StepPutUpright(unsigned long long frame) {
    if (righting_.next == 0 || frame < righting_.next) return;
    Refs refs;
    // Another vehicle, or none: leave the last one as it is.
    if (!PlayerRef(refs) || !CarRef(refs) || refs.car[0] != righting_.car[0] || refs.car[1] != righting_.car[1]) {
        righting_ = {};
        return;
    }
    const auto call = [this](std::uint64_t hash, std::initializer_list<std::uint64_t> args, std::uint64_t* out) {
        return Native(hash, args.begin(), static_cast<int>(args.size()), out);
    };
    if (upright::IsUpright(refs.car[0], refs.car[1], call)) {
        righting_ = {};
        return;
    }
    if (righting_.tries < kUprightTries) return DoPutUpright();
    righting_ = {};
    uprightFailed_ = true;
    Note("Flip upright: it didn't stay on its wheels");
}

// ---------- The autopilot ----------

void GameActions::TellDrive(autodrive::Event event) {
    using autodrive::Event;
    switch (event) {
        case Event::None: return;
        case Event::Going: return Note("Autopilot: driving to the waypoint");
        case Event::GoingAround: return Note("Cruising around: Stop autopilot or a driving key takes the wheel back");
        case Event::NoSeat: return Note("Autopilot: get in the driver's seat first");
        case Event::NotACar: return Note("Autopilot: only cars and motorcycles can drive themselves");
        case Event::NoWaypoint: return Note("Autopilot: set a waypoint on the map first");
        case Event::AlreadyThere: return Note("Autopilot: you're already there");
        case Event::Arrived: return Note("Autopilot: you've arrived");
        case Event::YouDrive: return Note("Autopilot: off, you're driving");
        case Event::LeftSeat: return Note("Autopilot: off, you left the driver's seat");
        case Event::WaypointGone: return Note("Autopilot: off, the waypoint is gone");
        case Event::Stuck: return Note("Autopilot: off, the vehicle can't get through");
        // For the log only: what's on screen begins with "Autopilot: ".
        case Event::OtherWay:
            return Note(driver_.By() == autodrive::Way::Road    ? "Autopilot tries the road by the waypoint; metres left"
                        : driver_.By() == autodrive::Way::Route ? "Autopilot tries the map's route; metres left"
                                                                : "Autopilot was standing still: asked again",
                        static_cast<long long>(driver_.Left()));
    }
}

std::uint64_t GameActions::VehicleOrder() {
    std::uint32_t id = 0;
    const std::uintptr_t car = PlayerVehicle();
    if (car == 0 || !direct_.Has(direct::Fn::VehicleMind) || !Get(car + direct::kEntityId, id) || (id & 0x1FFFF) == 0x1FFFF) return 0;
    const std::uintptr_t mind = direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::VehicleMind)(id);
    // Each list: the slot of the one it follows at +0x10 (-1 none), the orders from +0x20.
    for (std::uint32_t list : {0x90u, 0x78u}) {
        std::uintptr_t orders = 0, order = 0, kind = 0;
        std::int32_t slot = -1;
        if (!Heap(mind) || !Get(mind + list, orders) || !Heap(orders) || !Get(orders + 0x10, slot) || slot < 0 || slot > 7) continue;
        if (!Get(orders + 0x20 + static_cast<std::uint32_t>(slot) * 8, order) || !Heap(order) || !Get(order, kind)) continue;
        if (kind > image_.base && kind < image_.base + image_.size) return kind - image_.base;
    }
    return 0;
}

// Some of the driver's work ends an update later, and could leave its order in
// the vehicle again. Only an order that's still the autopilot's is taken away
// twice: yours has to stay.
void GameActions::StepHandBack(unsigned long long now) {
    if (handBack_.due == 0 || now < handBack_.due) return;
    Refs refs;
    const std::uint64_t order = PlayerRef(refs) && CarRef(refs) && refs.car[1] == handBack_.car[1] ? VehicleOrder() : 0;
    if (order != 0 && order == handBack_.driving && order != handBack_.before && handBack_.tries < 3) {
        ++handBack_.tries;
        handBack_.due = now + 300;
        return autodrive::Driver::LetGo(refs.car, [this](std::uint64_t hash, std::initializer_list<std::uint64_t> args, std::uint64_t* out) {
            return Native(hash, args.begin(), static_cast<int>(args.size()), out);
        });
    }
    NoteHex("Autopilot: the vehicle's own order before, with it and after, times taken away again", handBack_.before, handBack_.driving, order,
            static_cast<std::uint64_t>(handBack_.tries));
    handBack_ = {};
}

void GameActions::DoDrive(ExtraOp op) {
    Refs refs;
    if (!PlayerRef(refs)) return;
    const auto call = [this](std::uint64_t hash, std::initializer_list<std::uint64_t> args, std::uint64_t* out) {
        return Native(hash, args.begin(), static_cast<int>(args.size()), out);
    };
    const unsigned long long now = GetTickCount64();
    if (op == ExtraOp::DriveStop) {
        // Whether it's on or not: the order may come from another mod, or from
        // a ViceX that was reloaded.
        CarRef(refs);
        if (driver_.On()) handBack_.driving = VehicleOrder();
        driver_.End(refs.me, refs.car, call);
        driving_ = false;
        handBack_.car[0] = refs.car[0], handBack_.car[1] = refs.car[1];
        handBack_.due = now + 300;
        // Asked again soon after: it didn't end. The game's inner function too then.
        if (driveStoppedAt_ != 0 && now - driveStoppedAt_ < 10000 && direct_.Has(direct::Fn::ClearTasks)) {
            struct Job {
                GameActions* self;
                std::uintptr_t ped;
            } job{this, Ped()};
            if (job.ped != 0) {
                Safely(
                    [](void* context) {
                        auto* j = static_cast<Job*>(context);
                        j->self->direct_.As<void (*)(std::uintptr_t)>(direct::Fn::ClearTasks)(j->ped);
                    },
                    &job);
            }
        }
        driveStoppedAt_ = now;
        return Note("Autopilot: stopped");
    }
    CarRef(refs);
    const std::uint64_t before = driver_.On() || handBack_.due != 0 ? handBack_.before : VehicleOrder();
    handBack_ = {};
    handBack_.before = before;
    AcquireSRWLockShared(&lock_);
    const autodrive::Style style = driveStyle_;
    ReleaseSRWLockShared(&lock_);
    TellDrive(driver_.Start(op == ExtraOp::DriveAround ? autodrive::Goal::Around : autodrive::Goal::Waypoint, style, refs.me, refs.car, now, call));
    driving_ = driver_.On();
    driveLookAt_ = driver_.On() ? now + 5000 : 0;
}

// Costs nothing while it's off; on, a look four times a second.
void GameActions::StepDrive() {
    if (!driver_.On()) return StepHandBack(GetTickCount64());
    if (scene_.load()) return;
    Refs refs;
    if (!PlayerRef(refs)) return;
    CarRef(refs);
    const auto call = [this](std::uint64_t hash, std::initializer_list<std::uint64_t> args, std::uint64_t* out) {
        return Native(hash, args.begin(), static_cast<int>(args.size()), out);
    };
    AcquireSRWLockShared(&lock_);
    const autodrive::Style style = driveStyle_;
    ReleaseSRWLockShared(&lock_);
    const unsigned long long now = GetTickCount64();
    if (now >= driveOrderAt_) {
        driveOrderAt_ = now + 250;
        if (const std::uint64_t order = VehicleOrder()) handBack_.driving = order;
    }
    const autodrive::Event event = driver_.Step(style, refs.me, refs.car, wheelHeld_.load(), now, call);
    // One line for reports: whether it really drives.
    if (driveLookAt_ != 0 && now >= driveLookAt_ && driver_.On()) {
        driveLookAt_ = 0;
        Note("Autopilot after 5 s: km/h, metres left", static_cast<long long>(driver_.Speed() * 3.6f),
             driver_.Now() == autodrive::Goal::Around ? -1 : static_cast<long long>(driver_.Left()));
    }
    TellDrive(event);
    driving_ = driver_.On();
    if (!driver_.On()) {
        handBack_.car[0] = refs.car[0], handBack_.car[1] = refs.car[1];
        handBack_.due = now + 300;
    }
}

// ---------- Brakes ----------

bool GameActions::CanBrakes() const {
    return Hooked() && HasNative(kSpeedVector) && HasNative(native::kGetEntityForwardVector) && HasNative(native::kSetEntityVelocity);
}

bool GameActions::ReadRolling(Refs& refs, Rolling& out) {
    if (!PlayerRef(refs) || !CarRef(refs)) return false;
    const std::uint64_t seat[3] = {refs.car[0], refs.car[1], 0xFFFFFFFFu}, world[3] = {refs.car[0], refs.car[1], 0};
    std::uint64_t driver[4] = {}, speed[4] = {}, ahead[4] = {};
    if (HasNative(kDriver) && Native(kDriver, seat, 3, driver) && driver[1] != refs.me[1]) return false;
    if (Yes(native::kIsEntityInAir, refs.car, 2) || Yes(kInWater, refs.car, 2)) return false;
    if (!Native(kSpeedVector, world, 3, speed) || !Native(native::kGetEntityForwardVector, refs.car, 2, ahead)) return false;
    for (int k = 0; k < 3; ++k) {
        out.v[k] = FloatOf(speed[k / 2], k % 2);
        out.f[k] = FloatOf(ahead[k / 2], k % 2);
    }
    if (!Finite(out.v) || !Finite(out.f)) return false;
    out.speed = out.v[0] * out.f[0] + out.v[1] * out.f[1] + out.v[2] * out.f[2];
    return true;
}

// What the brakes take besides their own: (times - 1) x 8 m/s each second,
// only rolling forward, with the wheels on the ground, at the wheel.
void GameActions::StepBrakes() {
    const float times = brakeTimes_.load();
    const unsigned long long now = GetTickCount64(), last = brakeAt_;
    brakeAt_ = 0;
    if (times == 0.0f || !brakeHeld_.load()) return;
    Refs refs;
    Rolling car;
    if (!ReadRolling(refs, car)) return;
    const float* v = car.v;
    if (car.speed < 1.0f) return;  // stopped, or in reverse: the pedal is the throttle there
    brakeAt_ = now;
    float keep = 0.0f;  // of the speed along the ground
    if (times > 0.0f) {
        if (last == 0 || now - last > 250) return;  // the first update: no step to scale by
        const float dt = std::min(0.1f, static_cast<float>(now - last) / 1000.0f);
        const float flat = std::max(0.5f, std::hypot(v[0], v[1]));
        keep = std::max(0.0f, 1.0f - (times - 1.0f) * 8.0f * dt / flat);
    }
    const std::uint64_t set[4] = {refs.car[0], refs.car[1], PackXy(v[0] * keep, v[1] * keep), Bits(v[2])};
    Native(native::kSetEntityVelocity, set, 4, nullptr);
}

// ---------- Cruise control and the speed limiter ----------

// The speed you had when you let go of the accelerator is kept up; the brake,
// a crash or leaving the vehicle ends it. The limiter takes what goes over it.
void GameActions::StepCruise() {
    const unsigned long long now = GetTickCount64(), last = cruiseAt_;
    cruiseAt_ = 0;
    if (!CruiseAsked()) {
        cruiseSpeed_ = 0.0f;
        return;
    }
    Refs refs;
    Rolling car;
    if (cruiseBrake_.load() || !cruiseOn_.load() || driver_.On()) cruiseSpeed_ = 0.0f;  // the autopilot keeps its own speed
    if (PlayerVehicle() == 0) {
        cruiseSpeed_ = 0.0f;
        return;
    }
    if (!ReadRolling(refs, car)) return;  // in the air it only waits
    if (refs.car[1] != cruiseCar_) {
        cruiseCar_ = refs.car[1];
        cruiseSpeed_ = 0.0f;
    }
    cruiseAt_ = now;
    if (last == 0 || now - last > 250) return;  // the first update: no step to scale by
    const float change = CruiseChange(cruiseSpeed_, car.speed, cruiseOn_.load(), gasHeld_.load(), cruiseBrake_.load(), speedLimit_.load(),
                                      std::min(0.1f, static_cast<float>(now - last) / 1000.0f));
    if (change == 0.0f) return;
    const std::uint64_t set[4] = {refs.car[0], refs.car[1], PackXy(car.v[0] + car.f[0] * change, car.v[1] + car.f[1] * change),
                                  Bits(car.v[2] + car.f[2] * change)};
    Native(native::kSetEntityVelocity, set, 4, nullptr);
}

// ---------- Alive or not, off the ground or not ----------

void GameActions::StepLife(unsigned long long frame) {
    if (!LifeDue(frame)) return;
    Refs refs;
    if (!PlayerRef(refs)) return;
    if (Recent(airAt_)) inAir_ = Yes(native::kIsEntityInAir, PlayerVehicle() != 0 && CarRef(refs) ? refs.car : refs.me, 2);
    if (frame < nextLife_ || (!Recent(lifeAt_) && !Recent(returnAt_))) return;
    nextLife_ = frame + 10;
    const std::uint64_t dying[3] = {refs.me[0], refs.me[1], 1};
    const bool dead = Yes(native::kIsPedDeadOrDying, dying, 3), fell = dead && !dead_;
    dead_ = dead;
    life_ = dead ? kDead : kAlive;
    if (!Recent(returnAt_)) {
        fall_ = {};
        return;
    }
    const auto mission = [this] {
        struct Job {
            GameActions* self;
            bool running;
        } job{this, true};
        Safely(
            [](void* context) {
                auto* j = static_cast<Job*>(context);
                j->running = j->self->MissionRunning();
            },
            &job);
        return job.running;
    };
    const unsigned long long now = GetTickCount64();
    if (fell) {
        // A story mission puts you back where it wants.
        fall_ = {};
        fall_.waiting = !mission() && PositionOf(refs);
        fall_.at[0] = FloatOf(refs.pos[0]);
        fall_.at[1] = FloatOf(refs.pos[0], 1);
        fall_.at[2] = FloatOf(refs.pos[1]);
        fall_.when = now;
        fall_.waiting = fall_.waiting && Finite(fall_.at);
        return;
    }
    if (!fall_.waiting) return;
    if (now - fall_.when > 120000) {  // whatever came after, it wasn't the hospital
        fall_ = {};
        return;
    }
    if (dead || scene_.load() || Yes(kFadedOut, nullptr, 0)) {
        fall_.upSince = 0;
        return;
    }
    if (fall_.upSince == 0) fall_.upSince = now;
    if (now - fall_.upSince < 2500) return;
    const Fall back = fall_;
    fall_ = {};
    if (mission() || !PositionOf(refs)) return;
    const float dx = FloatOf(refs.pos[0]) - back.at[0], dy = FloatOf(refs.pos[0], 1) - back.at[1];
    if (std::hypot(dx, dy) < 15.0f) return;  // never left
    Teleport(back.at[0], back.at[1], back.at[2] + 0.5f);
    Note("Back where you fell");
}

// ---------- Aim assist ----------

bool GameActions::CanAimAssist() const {
    return Hooked() && CanPools() && HasNative(kOneBullet) && HasNative(kSeesTarget) && HasNative(native::kIsPedDeadOrDying) &&
           direct_.HasAll({direct::Fn::WeaponManager, direct::Fn::CurrentWeapon});
}

std::uint32_t GameActions::WeaponInHand() {
    struct Job {
        GameActions* self;
        std::uint32_t hash;
    } job{this, 0};
    Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            const std::vector<std::uintptr_t> carried = j->self->CarriedWeapons();
            std::uintptr_t def = 0;
            if (!carried.empty() && Get(carried.front() + 0x28, def) && Heap(def)) Get(def + 0x20, j->hash);
        },
        &job);
    return job.hash;
}

// You fired: the person you can see nearest the crosshair, inside the circle,
// gets a bullet of the same weapon, as if you had aimed right. People of the
// game only; never your partner or your bodyguards.
void GameActions::AimAssist(Refs& refs) {
    direct::Camera camera;
    if (!direct::ReadCamera(image_.base, camera)) return;
    const bool head = aimHead_.load();
    const float widest = std::cos(std::clamp(aimDegrees_.load(), 1.0f, 45.0f) * 3.14159265f / 180.0f);
    struct Target {
        const Around* who = nullptr;
        float at[3] = {}, way[3] = {};
        float close = 0.0f;  // the cosine of its angle to the crosshair
        bool on = false;     // your own shot lands already
    };
    std::array<Around, 64> nearby{};
    const int n = Near(camera.at, false, 120.0f, nearby.data(), static_cast<int>(nearby.size()));
    std::vector<Target> targets;
    for (int i = 0; i < n; ++i) {
        Target t;
        t.who = &nearby[static_cast<std::size_t>(i)];
        float length = 0.0f, off = 0.0f;
        for (int k = 0; k < 3; ++k) {
            t.at[k] = t.who->at[k] + (k == 2 ? (head ? 0.62f : 0.22f) : 0.0f);
            t.way[k] = t.at[k] - camera.at[k];
            length += t.way[k] * t.way[k];
        }
        length = std::sqrt(length);
        if (length < 1.5f) continue;
        for (int k = 0; k < 3; ++k) {
            t.way[k] /= length;
            t.close += t.way[k] * camera.forward[k];
        }
        if (t.close < widest) continue;
        off = length * std::sqrt(std::max(0.0f, 1.0f - t.close * t.close));
        t.on = off < 0.12f;
        targets.push_back(t);
    }
    std::sort(targets.begin(), targets.end(), [](const Target& a, const Target& b) { return a.close > b.close; });
    int looked = 0;
    for (const Target& t : targets) {
        const std::uint64_t dead[3] = {t.who->ref[0], t.who->ref[1], 1};
        if (Spared(refs, *t.who) || Yes(native::kIsPedDeadOrDying, dead, 3)) continue;
        if (++looked > 3) return;
        const std::uint64_t sees[4] = {refs.me[0], refs.me[1], t.who->ref[0], t.who->ref[1]};
        if (!Yes(kSeesTarget, sees, 4)) continue;
        if (t.on) return;
        const std::uint32_t weapon = WeaponInHand();
        if (weapon == 0) return;
        const std::uint64_t shot[12] = {
            PackXy(t.at[0] - t.way[0] * 0.6f, t.at[1] - t.way[1] * 0.6f), Bits(t.at[2] - t.way[2] * 0.6f),
            PackXy(t.at[0] + t.way[0] * 1.2f, t.at[1] + t.way[1] * 1.2f), Bits(t.at[2] + t.way[2] * 1.2f),
            head ? 120u : 60u, 1, weapon, refs.me[0], refs.me[1], 1, Bits(300.0f), 0};
        Native(kOneBullet, shot, 12, nullptr);
        return;
    }
}

// ---------- Spawned vehicles ----------

void GameActions::TrimSpawned(const std::uint64_t* driven, const std::uint64_t* newest) {
    const int most = spawnLimit_.load();
    if (most <= 0) return;
    int gone = 0;
    for (std::size_t i = 0; i < spawnedAll_.size() && spawnedAll_.size() > static_cast<std::size_t>(most);) {
        const auto ref = spawnedAll_[i];
        if (ref[1] == driven[1] || ref[1] == newest[1]) {
            ++i;
            continue;
        }
        if (Exists(ref.data()) && DeleteVehicleRef(ref.data())) ++gone;
        spawnedAll_.erase(spawnedAll_.begin() + static_cast<std::ptrdiff_t>(i));
    }
    if (gone > 0) Note("Spawn limit: the oldest vehicles taken away", gone);
}

// ---------- Objects ----------

bool GameActions::CanAttach() const {
    return Hooked() && HasNative(kAttach) && HasNative(kDetach) && HasNative(kTurnOf) && HasNative(native::kGetEntityHeading);
}

void GameActions::ListObjects(Answer& answer) {
    Refs refs;
    nearObjects_.clear();
    if (!CanPools() || !PlayerRef(refs) || !PositionOf(refs)) return;
    const float me[3] = {FloatOf(refs.pos[0]), FloatOf(refs.pos[0], 1), FloatOf(refs.pos[1])};
    for (const auto& e : direct::NearbyInPool(image_.base, direct::kObjectPool, me, 30.0f, {}, 40)) {
        std::array<std::uint64_t, 2> ref{};
        if (!HandleOf(e.entity, ref.data())) continue;
        const std::uint64_t model = ModelOf(ref.data());
        if (model == 0) continue;
        char hex[24];
        std::snprintf(hex, sizeof(hex), "%016llX", static_cast<unsigned long long>(model));
        answer.list.push_back({static_cast<std::uint32_t>(nearObjects_.size()), static_cast<int>(e.distance * 10.0f), hex});
        nearObjects_.push_back(ref);
    }
    answer.ok = !nearObjects_.empty();
}

// The picked object held to a vehicle or to the object picked before it, just as it is now.
void GameActions::DoAttach(bool toCar) {
    Refs refs;
    if (!CanAttach() || !Exists(object_)) return Note("Object: pick one first");
    std::uint64_t to[2] = {lastObject_[0], lastObject_[1]};
    if (toCar) {
        const bool in = CarRef(refs);
        if (!in && !LastCarRef(refs)) return Note("Object: no vehicle of yours to attach it to");
        to[0] = in ? refs.car[0] : refs.last[0];
        to[1] = in ? refs.car[1] : refs.last[1];
    }
    if (to[1] == object_[1] || !Exists(to)) return Note("Object: pick the other one first, then this one");
    float at[3] = {}, base[3] = {};
    std::uint64_t mine[4] = {}, theirs[4] = {}, turn[4] = {};
    const std::uint64_t ask[3] = {object_[0], object_[1], 2};
    if (!CoordsOf(object_, at) || !CoordsOf(to, base) || !Native(native::kGetEntityHeading, object_, 2, mine) ||
        !Native(native::kGetEntityHeading, to, 2, theirs)) {
        return;
    }
    const float dx = at[0] - base[0], dy = at[1] - base[1], dz = at[2] - base[2];
    if (std::sqrt(dx * dx + dy * dy + dz * dz) > 15.0f) return Note("Object: too far from it to attach");
    const float heading = HeadingOf(theirs), rad = heading * 3.14159265f / 180.0f;
    const float x = dx * std::cos(rad) + dy * std::sin(rad), y = -dx * std::sin(rad) + dy * std::cos(rad);
    // Whether this build turns entities in radians: its own turn of the object against its heading.
    float relative = std::remainder(HeadingOf(mine) - heading, 360.0f);
    if (Native(kTurnOf, ask, 3, turn)) {
        const float z = FloatOf(turn[1]), h = HeadingOf(mine);
        if (std::fabs(z - h) > 1.0f && std::fabs(z - h * 3.14159265f / 180.0f) < 0.05f) relative *= 3.14159265f / 180.0f;
    }
    const std::uint64_t loose[3] = {object_[0], object_[1], 0};
    Native(native::kFreezeEntityPosition, loose, 3, nullptr);
    const std::uint64_t args[14] = {object_[0], object_[1], to[0], to[1], 0, PackXy(x, y), Bits(dz), 0, Bits(relative),
                                    0, 0, toCar ? 0u : 1u, 0, 2};
    Native(kAttach, args, 14, nullptr);
    Note(!HasNative(kAttached) || Yes(kAttached, object_, 2) ? "Object: attached" : "Object: the game didn't attach it");
}

void GameActions::DoDetach() {
    if (!Exists(object_)) return Note("Object: pick one first");
    if (HasNative(kAttached) && !Yes(kAttached, object_, 2)) return Note("Object: it isn't attached to anything");
    const std::uint64_t args[4] = {object_[0], object_[1], 0, 0};
    Native(kDetach, args, 4, nullptr);
    Note("Object: let go");
}

// ---------- Animations ----------

void GameActions::Animate(std::uint32_t scenario, std::uint32_t who) {
    Refs refs;
    if (!PlayerRef(refs)) return;
    const auto act = [&](const std::uint64_t ref[2]) {
        const std::uint64_t stop[4] = {ref[0], ref[1], 1, 0};
        Native(native::kClearPedTasks, stop, 4, nullptr);
        const std::uint64_t args[8] = {ref[0], ref[1], scenario, 0xFFFFFFFFu, 1, 0, Bits(-1.0f), 0};
        if (scenario != 0) Native(kScenario, args, 8, nullptr);
    };
    if (who == kAnimateYou) return CarRef(refs) ? Note("Animation: on foot only") : act(refs.me);
    if (who == kAnimatePicked) {
        std::uint64_t ref[2] = {picked_[0], picked_[1]};
        if (!Exists(ref)) {
            const std::uintptr_t ped = CanPools() ? AimedPed() : 0;
            if (ped == 0 || !HandleOf(ped, ref)) return Note("Person: aim at someone first");
        }
        return act(ref);
    }
    float me[3] = {};
    if (!CoordsOf(refs.me, me)) return;
    std::array<Around, 24> nearby{};
    const int n = Near(me, false, 20.0f, nearby.data(), static_cast<int>(nearby.size()));
    int done = 0;
    for (int i = 0; i < n; ++i) {
        const Around& a = nearby[static_cast<std::size_t>(i)];
        const std::uint64_t dead[3] = {a.ref[0], a.ref[1], 1};
        if (Yes(native::kIsPedDeadOrDying, dead, 3) || StoryOwned(a.ref)) continue;
        act(a.ref);
        ++done;
    }
    if (done == 0) Note("Animation: nobody near on foot");
}

void GameActions::CameraTo(const float at[3]) {
    for (std::size_t i = 0; i < 3; ++i) cameraWant_[i] = at[i];
    Extra(ExtraOp::CameraGo);
}

// ---------- The story's other character ----------
// Control moves from Jason to Lucia or back (the method of Kerosene's lead
// switch): the other one is brought beside you, the game's own change of
// player does it, and then you're put where you stood.

bool GameActions::CanSwap() const {
    return CanPlayAs() && HasNative(kCharacterOfPed) && HasNative(kStoryCharacter) && HasNative(kStoryCharacterPed) &&
           HasNative(kBringStoryCharacter) && HasNative(kDropTasks);
}

std::uint32_t GameActions::CharacterOf(const std::uint64_t ref[2]) {
    std::uint64_t out[4] = {};
    if (ref[0] == 0 || !Native(kCharacterOfPed, ref, 2, out)) return 0;
    const auto who = static_cast<std::uint32_t>(out[0]);
    return who == kJason || who == kLucia ? who : 0;
}

bool GameActions::SwitchingNow() {
    return (HasNative(kSwitching) && Yes(kSwitching, nullptr, 0)) || (HasNative(kFadedOut) && Yes(kFadedOut, nullptr, 0));
}

bool GameActions::StoryPed(std::uint32_t character, bool bring, std::uint64_t out[2]) {
    Refs refs;
    if (PartnerRef(refs) && CharacterOf(refs.partner) == character && Exists(refs.partner)) {
        out[0] = refs.partner[0];
        out[1] = refs.partner[1];
        return true;
    }
    const std::uint64_t ask[1] = {character};
    std::uint64_t record[4] = {}, ped[4] = {};
    if (!Native(kStoryCharacter, ask, 1, record) || (record[0] == 0 && record[1] == 0)) return false;
    if (HasNative(kStoryCharacterOk) && !Yes(kStoryCharacterOk, record, 2)) return false;
    if (Native(kStoryCharacterPed, record, 2, ped) && Exists(ped)) {
        out[0] = ped[0];
        out[1] = ped[1];
        return true;
    }
    if (bring) Native(kBringStoryCharacter, record, 2, nullptr);
    return false;
}

void GameActions::DoSwap() {
    Refs refs;
    if (!CanSwap() || !PlayerRef(refs)) return Note("Swap character: the game can't do it here");
    if (body_.step != kBodyYours) return Note("Swap character: go back to your own character first");
    if (CarRef(refs)) return Note("Swap character: get out of the vehicle first");
    if (SwitchingNow()) return Note("Swap character: wait for the game to finish loading");
    const std::uint32_t mine = CharacterOf(refs.me);
    if (mine == 0) return Note("Swap character: only as Jason or Lucia");
    body_ = {};
    body_.swap = true;
    body_.yours[0] = refs.me[0];
    body_.yours[1] = refs.me[1];
    body_.wanted = mine == kJason ? kLucia : kJason;
    body_.step = kBodyLooking;
    body_.until = GetTickCount64() + 8000;
    std::uint64_t found[2] = {};
    StoryPed(body_.wanted, true, found);
}

void GameActions::StepSwap(unsigned long long frame) {
    Refs refs;
    if (!PlayerRef(refs)) return;
    const unsigned long long now = GetTickCount64();
    const auto give = [&](const char* why) {
        body_ = {};
        Note(why);
    };
    const auto put = [&](const std::uint64_t ref[2], const float at[3]) {
        const std::uint64_t place[8] = {ref[0], ref[1], PackXy(at[0], at[1]), Bits(at[2]), 0, 0, 0, Bits(-1.0f)};
        const std::uint64_t turn[3] = {ref[0], ref[1], Bits(body_.heading)};
        Native(kPlaceExactly, place, 8, nullptr);
        Native(native::kSetEntityHeading, turn, 3, nullptr);
    };
    const auto beside = [&](const std::uint64_t ref[2], float aside) {
        const std::uint64_t ask[4] = {ref[0], ref[1], PackXy(aside, 0.0f), 0};
        std::uint64_t to[4] = {};
        if (!Native(native::kGetOffsetInWorldCoords, ask, 4, to)) return;
        const float at[3] = {FloatOf(to[0]), FloatOf(to[0], 1), FloatOf(to[1])};
        if (Finite(at)) put(ref == body_.yours && aside > 0.0f ? body_.to : ref, at);
    };
    switch (body_.step) {
        case kBodyLooking: {
            if (frame < body_.next) return;
            body_.next = frame + 6;
            std::uint64_t found[2] = {};
            if (!StoryPed(body_.wanted, false, found)) {
                if (now > body_.until) give("Swap character: the game wouldn't bring the other one here");
                return;
            }
            const std::uint64_t dead[3] = {found[0], found[1], 1};
            if (Yes(native::kIsPedDeadOrDying, dead, 3)) return give("Swap character: the other one is down");
            std::uint64_t heading[4] = {};
            if (!CoordsOf(refs.me, body_.at) || !Native(native::kGetEntityHeading, refs.me, 2, heading)) return;
            body_.heading = FloatOf(heading[0]);
            body_.to[0] = found[0];
            body_.to[1] = found[1];
            // Awake, out of whatever the game had them doing, beside you.
            const std::uint64_t own[4] = {found[0], found[1], 1, 1}, still[3] = {found[0], found[1], 0}, on[3] = {found[0], found[1], 1},
                                solid[5] = {found[0], found[1], 1, 1, 0}, tasks[4] = {found[0], found[1], 0, 0};
            Native(native::kSetEntityAsMissionEntity, own, 4, nullptr);
            Native(native::kFreezeEntityPosition, still, 3, nullptr);
            Native(kCollision, solid, 5, nullptr);
            Native(native::kSetEntityVisible, on, 3, nullptr);
            Native(kDropTasks, tasks, 4, nullptr);
            beside(body_.yours, 1.5f);
            body_.step = kBodyReadying;
            body_.next = frame + 20;  // never in the same update as the change
            body_.until = now + 2500;
            return;
        }
        case kBodyReadying:
            if (frame < body_.next) return;
            if (!Exists(body_.to)) return give("Swap character: the other one left");
            if (HasNative(kReadyForSwitch) && !Yes(kReadyForSwitch, body_.to, 2) && now < body_.until) return;
            body_.step = kBodyGoing;
            return AskControl();
        case kBodyGoing:
            if (refs.me[1] == body_.to[1] && refs.me[0] == body_.to[0]) {
                // Where you stood; the one you left, a step to the side.
                if (Exists(body_.yours)) beside(body_.yours, -3.0f);
                put(body_.to, body_.at);
                return give("Swap character: done. A save keeps you as them, so swap back before a mission or a save");
            }
            if (now <= body_.until) return;
            if (body_.tries++ == 0) {
                body_.toMade = true;  // once more, as for a new body
                return AskControl();
            }
            return give("Swap character: the game didn't switch");
        default: body_ = {}; return;
    }
}

// ---------- Names, for the search ----------

void GameActions::StartNames() {
    if (naming_.on || naming_.done) return;
    naming_ = {};
    const bool weapons = ReadWeapons(), things = ReadThings();
    const bool clothes = CanWardrobe() && ReadCatalog();
    naming_.on = weapons || things || clothes;
}

// About a third of a millisecond of names each update, until they're all read.
void GameActions::StepNames() {
    if (!naming_.on) return;
    struct Job {
        GameActions* self;
    } job{this};
    const bool ok = Safely(
        [](void* context) {
            GameActions& g = *static_cast<Job*>(context)->self;
            Naming& n = g.naming_;
            const std::size_t weapons = g.weaponCatalog_.size(), things = weapons + g.things_.size(),
                              all = things + (g.CanWardrobe() ? g.catalog_.size() : 0);
            LARGE_INTEGER rate, from, now;
            QueryPerformanceFrequency(&rate);
            QueryPerformanceCounter(&from);
            while (n.at < all) {
                const std::size_t i = n.at++;
                NamedPiece piece;
                if (i < weapons) {
                    piece = {g.weaponCatalog_[i].first, kNamedWeapon, g.ItemName(g.weaponCatalog_[i].first, false)};
                } else if (i < things) {
                    const auto& [item, kind] = g.things_[i - weapons];
                    piece = {item, kNamedItem + kind, g.ItemName(item, false)};
                } else {
                    const CatalogPiece& c = g.catalog_[i - things];
                    piece = {c.item, kNamedClothes + c.kind, g.ItemName(c.item)};
                }
                if (!piece.name.empty()) n.list.push_back(std::move(piece));
                if (i % 8 != 7) continue;
                QueryPerformanceCounter(&now);
                if ((now.QuadPart - from.QuadPart) * 3000 > rate.QuadPart) return;
            }
            n.done = true;
        },
        &job);
    if (!ok) Note("Search: reading the game's names faulted");
    if (ok && !naming_.done) return;
    naming_.on = false;
    naming_.done = true;
    Note("Search: names read", static_cast<long long>(naming_.list.size()));
    Answer answer;
    answer.what = ExtraOp::Names;
    answer.ok = !naming_.list.empty();
    answer.list = std::move(naming_.list);
    naming_.list.clear();
    Tell(std::move(answer));
}

}  // namespace vicex::gta6
