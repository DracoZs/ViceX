#include "pengvin/Script.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <utility>

#include "gta6/Angles.h"
#include "gta6/NativeHashes.h"
#include "gta6/Upright.h"

namespace vicex::pengvin {

namespace native = vicex::gta6::native;
namespace nat = vicex::gta6::nat;

namespace {

constexpr double kLapseMs = 750.0;       // an option not asked for this long is off
constexpr int kReadyTicks = 60;          // the player must be there this long first, as PengVIn's own menu waits
constexpr float kGravity = 9.81f;
constexpr int kPushTicks = 12;           // a throw is spread over these
constexpr std::size_t kMostJobs = 256;

// Commands only used here.
constexpr std::uint64_t kSpeedVector = 0x95BE623A0D24F67E;   // GET_ENTITY_SPEED_VECTOR(entity, relative)
constexpr std::uint64_t kApplyForce = 0xCCC0F63B0EA170A2;    // (entity, type, force, offset, bone, 5 flags)
constexpr std::uint64_t kForceCentre = 0xACCB24C8CE258313;   // ..._CENTER_OF_MASS(entity, type, force, 4 flags)
constexpr std::uint64_t kUpright = 0xAE9F3C41A9C67419;       // GET_ENTITY_UPRIGHT_VALUE
constexpr std::uint64_t kOnFoot = 0x4C80A64DFE011982, kSprinting = 0xD3F03E97A81BA832, kRunning = 0xE890D75D3AD79003,
                        kWalking = 0xD464F8E521B3E7B4, kRagdoll = 0xA7E3A4AAB81B1688, kSwimming = 0xED6A4B3D621CD89C,
                        kClimbing = 0xB74019DCAC1734B0;
// From PengVIn's own cheat menu (mods/cheat-menu, title build 1.0.2.1).
constexpr std::uint64_t kClockHours = 0x3D4E6E6637D30DF7, kClockMinutes = 0x47DC2440B1E9DDCE;
constexpr std::uint64_t kGetWanted = 0xF6740262543ACD06;
constexpr std::uint64_t kRequestCollision = 0x9D5FCC36F5C8DF0E, kCollisionLoaded = 0xAD4630A3414E9FF6;
constexpr std::uint64_t kWaterHeight = 0x5D9D3FC0230C96F5;

double SteadyMs() {
    using namespace std::chrono;
    return duration<double, std::milli>(steady_clock::now().time_since_epoch()).count();
}

bool Finite(float x, float y, float z = 0.0f) { return std::isfinite(x) && std::isfinite(y) && std::isfinite(z); }

}  // namespace

double (*NowMs)() = SteadyMs;

std::uint64_t Bits(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}
std::uint64_t Bits(float low, float high) { return Bits(low) | Bits(high) << 32; }

float AsFloat(std::uint64_t cell, int half) {
    const auto bits = static_cast<std::uint32_t>(cell >> (half == 0 ? 0 : 32));
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

// ---------- From any thread ----------

void Script::Do(Job job) {
    std::lock_guard<std::mutex> hold(lock_);
    if (jobs_.size() < kMostJobs) jobs_.push_back(std::move(job));
}

void Script::Hold(HoldId id, int every, float value, Step on, Step off) {
    std::lock_guard<std::mutex> hold(lock_);
    Held& h = held_[static_cast<std::size_t>(id)];
    h.askedAt = NowMs();
    h.wanted = true;
    h.value = value;
    h.every = std::max(1, every);
    h.on = on;
    h.off = off;
}

void Script::Release(HoldId id) {
    std::lock_guard<std::mutex> hold(lock_);
    held_[static_cast<std::size_t>(id)].wanted = false;
}

Snapshot Script::Look() const {
    std::lock_guard<std::mutex> hold(lock_);
    return shown_;
}

void Script::Notice(std::string text) {
    std::lock_guard<std::mutex> hold(lock_);
    if (notices_.size() < 8) notices_.push_back(std::move(text));
}

bool Script::TakeNotice(std::string& text) {
    std::lock_guard<std::mutex> hold(lock_);
    if (notices_.empty()) return false;
    text = std::move(notices_.front());
    notices_.pop_front();
    return true;
}

void Script::Want(std::initializer_list<std::uint64_t> hashes) {
    if (!Checked()) wantedCommands_.insert(hashes.begin(), hashes.end());
}

void Script::SuperJump(float metres, bool forward) {
    jumpMetres_ = metres;
    jumpForward_ = forward;
    superJumpAt_ = NowMs();
}
void Script::Fly(float forward, float right, float up, bool fast) {
    flyForward_ = forward;
    flyRight_ = right;
    flyUp_ = up;
    flyFast_ = fast;
    flyAt_ = NowMs();
}
void Script::StopFlying() { flyAt_ = -1e9; }
void Script::AirJump() { airJumpAt_ = NowMs(); }
void Script::HornBoost() { hornAt_ = NowMs(); }
void Script::NeverBusted() { arrestAt_ = NowMs(); }
void Script::Regenerate() { regenAt_ = NowMs(); }
void Script::WatchMark() { markAt_ = NowMs(); }
void Script::DespawnPrevious() { despawnAt_ = NowMs(); }

void Script::Launch(float up, float forward) {
    Do([up, forward](Script& s) { s.DoLaunch(up, forward); });
}

void Script::VehicleJump(float metres) {
    Do([metres](Script& s) {
        const Ref car = s.Car();
        if (!car) return s.Notice("Get in a vehicle first");
        float v[3];
        if (!s.Speed(car, v) || v[2] > 2.0f || v[2] < -6.0f) return;  // not while it's in the air
        const float kick = std::sqrt(2.0f * kGravity * std::clamp(metres, 1.0f, 20.0f));
        s.Call(native::kSetEntityVelocity, {car.a, car.b, Bits(v[0], v[1]), Bits(std::max(v[2], 0.0f) + kick)});
    });
}

void Script::GoToWaypoint() {
    Do([](Script& s) {
        Cells spot;
        if (!s.Yes(native::kIsWaypointActive, {}) || !s.Call(native::kGetWaypointCoords, {}, &spot)) return;
        Vec3 to{AsFloat(spot[0]), AsFloat(spot[0], 1), AsFloat(spot[1])};
        if (!Finite(to.x, to.y)) return;
        const bool known = std::isfinite(to.z) && std::fabs(to.z) > 0.01f && to.z > -100.0f && to.z < 2000.0f;
        s.StartTrip(to, true, known);
    });
}

void Script::GoTo(const Vec3& at, bool toTheGround) {
    Do([at, toTheGround](Script& s) { s.StartTrip(at, toTheGround, !toTheGround); });
}

void Script::GoForward(float metres) {
    Do([metres](Script& s) {
        Vec3 at;
        float x = 0.0f, y = 0.0f;
        if (!s.Position(at) || !s.Forward(x, y)) return;
        const Ref car = s.Car();
        s.Place(car ? car : s.Me(), {at.x + x * metres, at.y + y * metres, at.z});
    });
}

void Script::SetRelation(std::uint32_t relation, std::uint32_t a, std::uint32_t b) {
    Do([=](Script& s) { s.relations_.push_back({relation, a, b}); });
}

void Script::BringLastVehicle() {
    Do([](Script& s) {
        const Ref last = s.LastCar();
        if (!last || last == s.Car()) return s.Notice(last ? "You're in it" : "You have no last vehicle");
        const Ref me = s.Me();
        Cells to, heading;
        // Five metres in front of the player, facing the way they face.
        if (!s.Call(native::kGetOffsetInWorldCoords, {me.a, me.b, Bits(0.0f, 5.0f), Bits(0.0f)}, &to)) return;
        s.Place(last, {AsFloat(to[0]), AsFloat(to[0], 1), AsFloat(to[1])});
        if (s.Call(native::kGetEntityHeading, {me.a, me.b}, &heading)) {
            s.Call(native::kSetEntityHeading, {last.a, last.b, heading[0] & 0xFFFFFFFFu});
        }
        s.Call(native::kSetVehicleOnGroundProperly, {last.a, last.b, 0, 0, 0});
    });
}

void Script::Partner(bool bring) {
    Do([bring](Script& s) {
        const Ref me = s.Me(), other = s.Other();
        Cells at;
        // The story keeps a character it isn't using far above the map.
        if (!other || other.b == me.b || !s.Call(native::kGetEntityCoords, {other.a, other.b, 0}, &at) ||
            !Finite(AsFloat(at[0]), AsFloat(at[0], 1), AsFloat(at[1])) || AsFloat(at[1]) > 2000.0f) {
            return s.Notice("The other character isn't in the world right now");
        }
        if (bring) {
            Cells to;
            if (!s.Call(native::kGetOffsetInWorldCoords, {me.a, me.b, Bits(1.5f, 0.0f), Bits(0.0f)}, &to)) return;
            s.Place(other, {AsFloat(to[0]), AsFloat(to[0], 1), AsFloat(to[1])});
        } else {
            const Ref car = s.Car();
            s.Place(car ? car : me, {AsFloat(at[0]) + 1.5f, AsFloat(at[0], 1), AsFloat(at[1])});
        }
    });
}

// ---------- Spawning ----------
// The mod interface has no "make a vehicle" of its own: PengVIn makes it when
// a mod sends this event, and answers with another ("ok" or "err:...").

void Script::Spawn(std::uint64_t key, int size) {
    Do([key, size](Script& s) {
        if (s.spawning_.key != 0) return s.Notice("Still making the last one");
        Vec3 at;
        float x = 0.0f, y = 0.0f;
        if (!s.Position(at) || !s.Forward(x, y)) return s.Notice("Couldn't spawn it here");
        const float ahead = size == 2 ? 15.0f : size == 1 ? 8.0f : 6.0f;
        const float heading = std::atan2(-x, y);  // radians, as PengVIn's event takes it
        at.x += x * ahead;
        at.y += y * ahead;
        if (size == 1) {
            alignas(16) float water[4] = {NAN, 0, 0, 0};
            if (!s.Yes(kWaterHeight, {Bits(at.x, at.y), Bits(at.z + 2.0f), reinterpret_cast<std::uintptr_t>(water)}) ||
                !std::isfinite(water[0])) {
                return s.Notice("Face nearby water to spawn a boat");
            }
            at.z = water[0] + 0.3f;
        }
        char payload[160];
        std::snprintf(payload, sizeof(payload), "0x%llx %.4f %.4f %.4f %.4f", static_cast<unsigned long long>(key), at.x,
                      at.y, at.z, heading);
        {
            std::lock_guard<std::mutex> hold(s.lock_);
            s.answers_.clear();  // a late one of an older spawn
        }
        s.spawning_ = {key, s.now_, false, s.Car()};
        static constexpr char kEvent[] = "pengvin:spawn_vehicle";
        const pengvin_utf8_t event{reinterpret_cast<const std::uint8_t*>(kEvent), sizeof(kEvent) - 1};
        const pengvin_utf8_t text{reinterpret_cast<const std::uint8_t*>(payload), std::strlen(payload)};
        if (!s.host_.events.emit(s.host_.events.ctx, event, text, 0)) {
            s.spawning_.key = 0;
            s.Notice("This PengVIn doesn't make vehicles for mods");
        }
    });
}

void Script::SpawnAnswer(const std::string& answer) {
    std::lock_guard<std::mutex> hold(lock_);
    if (answers_.size() < 16) answers_.push_back(answer);
}

bool Script::Delete(Ref car) {
    if (!car) return false;
    // Only a mission's own entity can be deleted; the command clears the reference.
    Call(nat::kSetEntityAsMissionEntity, {car.a, car.b, 1, 1});
    alignas(16) std::uint64_t cell[2] = {car.a, car.b};
    return Call(nat::kDeleteEntity, {reinterpret_cast<std::uintptr_t>(cell)});
}

void Script::DeleteSpawned(bool all) {
    Do([all](Script& s) {
        const Ref mine = s.Car();
        int gone = 0;
        while (!s.spawned_.empty()) {
            const Ref car = s.spawned_.back();
            s.spawned_.pop_back();
            if (all && car == mine) continue;  // not the one you're in
            Cells model;
            if (s.Call(native::kGetEntityModel, {car.a, car.b}, &model) && model[0] != 0 && s.Delete(car)) ++gone;
            if (!all) break;
        }
        s.Notice(gone > 0 ? "Delete all spawned: done" : "Delete all spawned: none left");
    });
}

void Script::StepSpawn() {
    if (spawning_.key == 0) return;
    std::vector<std::string> answers;
    {
        std::lock_guard<std::mutex> hold(lock_);
        answers.swap(answers_);
    }
    for (const std::string& answer : answers) {
        if (answer.rfind("err", 0) == 0) {
            Log("Spawn: PengVIn answered " + answer, PENGVIN_LOG_WARN);
            Notice("The game couldn't make it");
            spawning_.key = 0;
            return;
        }
        spawning_.answered = true;
    }
    if (!spawning_.answered) {
        if (now_ - spawning_.asked > 15000.0) {
            spawning_.key = 0;
            Notice("The game couldn't make it");
        }
        return;
    }
    if (tick_ % 10 != 0) return;
    Vec3 at;
    Cells out, model;
    Ref found;
    if (Position(at) && Call(native::kGetClosestVehicle, {Bits(at.x, at.y), Bits(at.z), Bits(30.0f), 0, 70}, &out)) {
        const Ref near{out[0], out[1]};
        if (near && near != spawning_.were && std::find(spawned_.begin(), spawned_.end(), near) == spawned_.end() &&
            Call(native::kGetEntityModel, {near.a, near.b}, &model) && model[0] == spawning_.key) {
            found = near;
        }
    }
    if (!found) {
        // It's there (PengVIn said so) but not found: left as it is.
        if (now_ - spawning_.asked > 15000.0) spawning_.key = 0;
        return;
    }
    // Yours: not stolen, and not reported.
    Call(native::kSetVehicleIsStolen, {found.a, found.b, 0});
    Call(native::kSetVehicleHasBeenOwnedByPlayer, {found.a, found.b, 1});
    Call(native::kSetVehicleInfluencesWantedLevel, {found.a, found.b, 0});
    const Ref mine = Car(), me = Me();
    if (Asked(despawnAt_) && !spawned_.empty() && spawned_.back() != mine) {
        Delete(spawned_.back());
        spawned_.pop_back();
    }
    spawned_.push_back(found);
    if (spawned_.size() > 32) spawned_.erase(spawned_.begin());
    if (spawnInside_ && me) Call(native::kSetPedIntoVehicle, {me.a, me.b, found.a, found.b, ~0ull});
    spawning_.key = 0;
}

// ---------- Commands ----------

bool Script::Call(std::uint64_t hash, std::initializer_list<std::uint64_t> args, Cells* out) {
    Cells scratch;
    Cells& results = out != nullptr ? *out : scratch;
    results.fill(0);
    if (!Has(hash)) return false;
    return host_.natives.invoke(hash, args.size() == 0 ? nullptr : args.begin(), args.size(), results.data(),
                                results.size());
}

bool Script::Yes(std::uint64_t hash, std::initializer_list<std::uint64_t> args) {
    Cells out;
    return Call(hash, args, &out) && (out[0] & 0xFF) != 0;
}

void Script::ForgetRefs() {
    meLooked_ = carLooked_ = lastLooked_ = otherLooked_ = indexLooked_ = positionLooked_ = false;
}

Ref Script::Me() {
    if (!meLooked_) {
        Cells out;
        me_ = Call(native::kPlayerPedId, {}, &out) ? Ref{out[0], out[1]} : Ref{};
        meLooked_ = true;
    }
    return me_;
}

Ref Script::Car() {
    if (!carLooked_) {
        carLooked_ = true;
        car_ = {};
        Cells out;
        const Ref me = Me();
        if (me && Yes(native::kIsPedInAnyVehicle, {me.a, me.b, 0, 0, 0}) &&
            Call(native::kGetVehiclePedIsUsing, {me.a, me.b, 0}, &out)) {
            car_ = {out[0], out[1]};
        }
    }
    return car_;
}

Ref Script::LastCar() {
    if (!lastLooked_) {
        Cells out;
        last_ = Call(native::kGetPlayersLastVehicle, {}, &out) ? Ref{out[0], out[1]} : Ref{};
        lastLooked_ = true;
    }
    return last_;
}

Ref Script::Other() {
    if (!otherLooked_) {
        Cells out;
        other_ = Call(native::kSecondPlayerPed, {}, &out) && out[1] != 0 ? Ref{out[0], out[1]} : Ref{};
        otherLooked_ = true;
    }
    return other_;
}

std::uint64_t Script::MyIndex() {
    if (!indexLooked_) {
        Cells out;
        index_ = Call(native::kGetPlayerIndex, {}, &out) ? out[0] : 0;
        indexLooked_ = true;
    }
    return index_;
}

bool Script::Position(Vec3& at) {
    if (!positionLooked_) {
        positionLooked_ = true;
        positionKnown_ = false;
        Cells out;
        const Ref me = Me();
        if (me && Call(native::kGetEntityCoords, {me.a, me.b, 0}, &out)) {
            position_ = {AsFloat(out[0]), AsFloat(out[0], 1), AsFloat(out[1])};
            positionKnown_ = Finite(position_.x, position_.y, position_.z) && (out[0] != 0 || out[1] != 0);
        }
    }
    at = position_;
    return positionKnown_;
}

void Script::OnMe(std::uint64_t hash, std::uint64_t value) {
    if (const Ref me = Me()) Call(hash, {me.a, me.b, value});
}
void Script::OnCar(std::uint64_t hash, std::uint64_t value) {
    if (const Ref car = Car()) Call(hash, {car.a, car.b, value});
}
void Script::OnLastCar(std::uint64_t hash, std::uint64_t value) {
    if (const Ref car = LastCar()) Call(hash, {car.a, car.b, value});
}

void Script::Place(Ref who, const Vec3& at, bool clearArea) {
    if (!who || !Finite(at.x, at.y, at.z)) return;
    // The entity, the place, three axis flags off, the area cleared or not, 0.
    Call(native::kSetEntityCoords, {who.a, who.b, Bits(at.x, at.y), Bits(at.z), 0, 0, 0, clearArea ? 1u : 0u, 0});
    positionLooked_ = false;
}

bool Script::Speed(Ref who, float out[3]) {
    Cells cells;
    if (!who || !Call(kSpeedVector, {who.a, who.b, 0}, &cells)) return false;
    out[0] = AsFloat(cells[0]);
    out[1] = AsFloat(cells[0], 1);
    out[2] = AsFloat(cells[1]);
    return Finite(out[0], out[1], out[2]);
}

bool Script::Forward(float& x, float& y) {
    Cells out;
    const Ref me = Me();
    if (!me || !Call(native::kGetEntityForwardVector, {me.a, me.b}, &out)) return false;
    x = AsFloat(out[0]);
    y = AsFloat(out[0], 1);
    return Finite(x, y) && std::fabs(x) < 1.5f && std::fabs(y) < 1.5f;
}

void Script::Log(const std::string& line, pengvin_log_level_t level) {
    host_.log(host_.ctx, level, {reinterpret_cast<const std::uint8_t*>(line.data()), line.size()});
}

void Script::CheckCommands() {
    // The core's own, whatever the options ask for.
    Want({native::kPlayerPedId, native::kGetEntityCoords, native::kIsPedInAnyVehicle, native::kGetVehiclePedIsUsing,
          native::kGetEntityForwardVector, native::kGetEntitySpeed, native::kGetEntityHealth, native::kGetEntityMaxHealth,
          native::kIsPedDeadOrDying, native::kIsGameplayCamRendering, native::kIsCinematicCamRendering,
          native::kSetEntityInvincible, native::kIsWaypointActive, native::kGetWaypointCoords, native::kGetEntityHeading,
          native::kSetEntityHeading, native::kSetVehicleOnGroundProperly, native::kGetEntityModel, native::kIsPedFalling,
          native::kIsEntityInAir, native::kIsPedJumping, native::kSetVehicleIsStolen, native::kGetPlayerIndex,
          native::kSetVehicleHasBeenOwnedByPlayer, native::kSetVehicleInfluencesWantedLevel, native::kGetGameplayCamRot,
          native::kGetClosestVehicle, native::kSetPedIntoVehicle, native::kGetScreenCoordFromWorldCoord,
          nat::kSetPedCanRagdollFromPlayerImpact, nat::kSetRagdollBlockingFlags, nat::kClearRagdollBlockingFlags,
          nat::kSetPedCanRagdoll, native::kIsPedSwimming, native::kIsPedClimbing, native::kClearPedTasksImmediately,
          kSpeedVector, kApplyForce, kForceCentre, kUpright, gta6::upright::kSetEntityRotation, kOnFoot, kSprinting, kRunning, kWalking, kRagdoll, kSwimming,
          kClimbing, kClockHours, kClockMinutes, kGetWanted, kRequestCollision, kCollisionLoaded, kWaterHeight});
    std::set<std::uint64_t> have;
    for (const std::uint64_t hash : wantedCommands_) {
        if (host_.natives.exists(hash)) have.insert(hash);
    }
    // None at all: the game hasn't got its commands ready yet.
    if (have.empty()) return;
    have_ = std::move(have);
    Log("Game commands found: " + std::to_string(have_.size()) + " of " + std::to_string(wantedCommands_.size()));
    checked_.store(true, std::memory_order_release);
}

// ---------- Each tick ----------

bool Script::Asked(const std::atomic<double>& at) const { return now_ - at.load() < kLapseMs; }

void Script::Tick(bool playerReady) {
    ++tick_;
    now_ = NowMs();
    if (!Checked()) {
        if (tick_ % 30 == 1) CheckCommands();
        return;
    }
    ForgetRefs();
    readyTicks_ = playerReady ? std::min(readyTicks_ + 1, kReadyTicks) : 0;
    if (readyTicks_ < kReadyTicks || !Me()) {
        // Loading: nothing is touched, and what was kept up is given again
        // to the character the game comes back with.
        std::lock_guard<std::mutex> hold(lock_);
        for (Held& h : held_) h.active = false;
        jobs_.clear();
        answers_.clear();
        shown_ = state_ = {};
        trip_ = {};
        fly_ = {};
        pushes_.clear();
        spawned_.clear();
        spawning_.key = 0;
        safeUntil_ = 0.0;
        climb_ = {};
        onFeet_ = {};
        playCameraSeen_ = false;
        return;
    }
    std::vector<Job> jobs;
    {
        std::lock_guard<std::mutex> hold(lock_);
        jobs.swap(jobs_);
    }
    for (const Job& job : jobs) job(*this);
    RunHolds();
    StepTrip();
    StepSuperJump();
    StepOnFeet();
    StepFly();
    StepAirJump();
    StepLaunch();
    StepHorn();
    StepGrip();
    StepRunBoost();
    StepRegen();
    StepArrest();
    StepSpawn();
    StepRelations();
    StepSafe();
    StepMark();
    if (tick_ % 6 == 0) Publish();
}

void Script::RunHolds() {
    struct Run {
        Step step;
        float value;
    };
    std::array<Run, static_cast<std::size_t>(HoldId::Count)> runs;
    std::size_t count = 0;
    {
        // Only picked out under the lock: the menu never waits for the game.
        std::lock_guard<std::mutex> hold(lock_);
        for (Held& h : held_) {
            const bool wanted = h.wanted && now_ - h.askedAt < kLapseMs;
            if (!wanted) {
                h.wanted = false;
                if (h.active && h.off != nullptr) runs[count++] = {h.off, h.value};
                h.active = false;
            } else if (!h.active || h.applied != h.value || tick_ >= h.next) {
                h.active = true;
                h.applied = h.value;
                h.next = tick_ + static_cast<std::uint64_t>(h.every);
                runs[count++] = {h.on, h.value};
            }
        }
    }
    for (std::size_t i = 0; i < count; ++i) runs[i].step(*this, runs[i].value);
}

void Script::Publish() {
    Cells out;
    const Ref me = Me(), car = Car();
    state_.ready = true;
    state_.inVehicle = static_cast<bool>(car);
    const Ref who = car ? car : me;
    state_.speed = Call(native::kGetEntitySpeed, {who.a, who.b}, &out) && std::isfinite(AsFloat(out[0])) ? AsFloat(out[0]) : 0.0f;
    state_.positionKnown = Position(state_.position);
    float x = 0.0f, y = 0.0f;
    if (Forward(x, y)) {
        state_.forwardX = x;
        state_.forwardY = y;
    }
    if (tick_ % 30 == 0) {
        if (Call(kGetWanted, {me.a, me.b}, &out)) state_.wanted = std::clamp(static_cast<int>(static_cast<std::int32_t>(out[0])), 0, 6);
        if (Call(native::kGetEntityHealth, {me.a, me.b}, &out)) state_.health = static_cast<float>(static_cast<std::int32_t>(out[0]));
        if (Call(native::kGetEntityMaxHealth, {me.a, me.b}, &out)) state_.maxHealth = static_cast<float>(static_cast<std::int32_t>(out[0]));
        state_.dead = Yes(native::kIsPedDeadOrDying, {me.a, me.b, 1});
        if (Call(kClockHours, {}, &out) && out[0] < 24) state_.hour = static_cast<int>(out[0]);
        if (Call(kClockMinutes, {}, &out) && out[0] < 60) state_.minute = static_cast<int>(out[0]);
        state_.waypoint = Yes(native::kIsWaypointActive, {});
        // A scene: neither the camera you play with nor the cinematic one.
        if (Has(native::kIsGameplayCamRendering) && Has(native::kIsCinematicCamRendering)) {
            const bool play = Yes(native::kIsGameplayCamRendering, {});
            playCameraSeen_ = playCameraSeen_ || play;
            state_.scene = playCameraSeen_ && !play && !Yes(native::kIsCinematicCamRendering, {});
        }
    }
    std::lock_guard<std::mutex> hold(lock_);
    shown_ = state_;
}

// ---------- Teleports ----------

void Script::KeepSafe(double forMs) {
    if (!Has(native::kSetEntityInvincible)) return;
    OnMe(native::kSetEntityInvincible, 1);
    safeUntil_ = std::max(safeUntil_, now_ + forMs);
}

void Script::StepSafe() {
    if (safeUntil_ == 0.0 || now_ < safeUntil_ || trip_.on || fly_.on) return;
    safeUntil_ = 0.0;
    bool god = false;
    {
        std::lock_guard<std::mutex> hold(lock_);
        god = held_[static_cast<std::size_t>(HoldId::God)].active;
    }
    if (!god) OnMe(native::kSetEntityInvincible, 0);
}

void Script::StartTrip(const Vec3& to, bool ground, bool knownZ) {
    if (!Finite(to.x, to.y, to.z)) return;
    if (trip_.on && trip_.who) Call(native::kFreezeEntityPosition, {trip_.who.a, trip_.who.b, 0});
    const Ref car = Car();
    trip_ = {};
    trip_.on = true;
    trip_.who = car ? car : Me();
    trip_.to = to;
    trip_.ground = ground;
    trip_.knownZ = knownZ;
    trip_.next = tick_;
}

void Script::StepTrip() {
    if (!trip_.on || tick_ < trip_.next) return;
    trip_.next = tick_ + 10;
    const auto end = [this](double safeMs) {
        Call(native::kFreezeEntityPosition, {trip_.who.a, trip_.who.b, 0});
        trip_.on = false;
        safeUntil_ = 0.0;  // there now: no longer the whole trip's time
        KeepSafe(safeMs);
    };
    const Vec3& to = trip_.to;
    if (trip_.tries++ == 0) {
        // Unhurt and held still, at the place's own height when it's known,
        // else up high: the ground only loads near the player.
        KeepSafe(20000.0);
        Call(native::kFreezeEntityPosition, {trip_.who.a, trip_.who.b, 1});
        Place(trip_.who, {to.x, to.y, trip_.knownZ ? to.z + (trip_.ground ? 2.0f : 0.0f) : 300.0f});
        Call(kRequestCollision, {Bits(to.x, to.y), Bits(trip_.knownZ ? to.z : 0.0f)});
        return;
    }
    if (!trip_.ground) {
        // An exact place: let go once what's under it is there.
        const bool loaded = !Has(kCollisionLoaded) || Yes(kCollisionLoaded, {trip_.who.a, trip_.who.b});
        if (loaded || trip_.tries > 60) end(2000.0);
        return;
    }
    // Looked for from just above the place (or from high up), so a roof or a
    // bridge over it isn't taken for it.
    alignas(16) float ground[4] = {}, normal[4] = {};
    if (Yes(native::kGetGroundZAndNormal, {Bits(to.x, to.y), Bits(trip_.knownZ ? to.z + 10.0f : 1000.0f),
                                           reinterpret_cast<std::uintptr_t>(ground),
                                           reinterpret_cast<std::uintptr_t>(normal)}) &&
        ground[0] > -200.0f && ground[0] < 2000.0f) {
        Place(trip_.who, {to.x, to.y, ground[0] + 1.0f});
        end(2000.0);
    } else if (trip_.tries > 60) {
        if (trip_.knownZ) Place(trip_.who, {to.x, to.y, to.z + 1.0f});
        end(10000.0);
        Log("Teleport: the ground there didn't load in time", PENGVIN_LOG_WARN);
    }
}

// ---------- Moving ----------

void Script::StartLaunch(Ref who, const Vec3& at, float vx, float vy, float vz) {
    if (pushes_.size() >= 16) return;
    // Half a metre up, off the ground; then pushed towards the speed asked.
    Place(who, {at.x, at.y, at.z + 0.5f});
    Call(native::kSetEntityVelocity, {who.a, who.b, Bits(vx, vy), Bits(vz)});
    pushes_.push_back({who, {vx, vy, vz}});
    pushTicks_ = kPushTicks;
}

void Script::DoLaunch(float up, float forward) {
    Vec3 at;
    if (Car() || !Position(at)) return;
    float x = 0.0f, y = 0.0f;
    if (!Forward(x, y)) x = y = 0.0f;
    KeepSafe(5000.0);
    StartLaunch(Me(), at, x * forward, y * forward, up);
}

void Script::StepLaunch() {
    if (pushTicks_ <= 0) return;
    constexpr float kGain = 2.5f, kMost = 30.0f;
    for (const Push& p : pushes_) {
        float now[3], push[3];
        if (Speed(p.who, now)) {
            for (int i = 0; i < 3; ++i) {
                float missing = p.speed[i] - now[i];
                if (i == 2 && missing < 0.0f) missing = 0.0f;  // never pushed down
                push[i] = std::clamp(missing * kGain, -kMost, kMost);
            }
        } else {
            for (int i = 0; i < 3; ++i) push[i] = p.speed[i] * 5.0f / static_cast<float>(kPushTicks);
        }
        Call(kApplyForce, {p.who.a, p.who.b, 1, Bits(push[0], push[1]), Bits(push[2]), 0, 0, 0, 0, 1, 1, 0, 1});
    }
    if (--pushTicks_ == 0) pushes_.clear();
}

void Script::StepSuperJump() {
    if (!Asked(superJumpAt_)) {
        jumping_ = false;
        return;
    }
    const Ref me = Me();
    const bool now = Yes(native::kIsPedJumping, {me.a, me.b});
    const bool started = now && !jumping_;
    jumping_ = now;
    Vec3 at;
    if (!started || Car() || !Position(at)) return;
    float x = 0.0f, y = 0.0f;
    if (!Forward(x, y)) x = y = 0.0f;
    // As fast ahead as up when it's thrown forward; otherwise the speed of a
    // run, or straight up (GameActions::StepSuperJump, JumpFlight.h).
    const float metres = std::clamp(jumpMetres_.load(), 2.0f, 50.0f), up = gta6::JumpFlight::TakeOff(metres);
    const bool far = jumpForward_;
    float vx = far ? x * up : 0.0f, vy = far ? y * up : 0.0f, v[3];
    if (!far && Speed(me, v) && v[0] * v[0] + v[1] * v[1] > 1.0f) {
        vx = v[0];
        vy = v[1];
    }
    KeepSafe(5000.0);
    onFeet_.Start(me.a, me.b, at.z, static_cast<std::uint64_t>(now_), Caller());
    if (!Has(kApplyForce)) return StartLaunch(me, at, vx, vy, up);
    climb_.Start(at.z, metres, vx, vy);
    climbAt_ = now_;
    Place(me, {at.x, at.y, at.z + 0.5f});
    Call(native::kSetEntityVelocity, {me.a, me.b, Bits(vx, vy), Bits(up)});
}

// A super jump's way up, and its landing on your feet (JumpLanding.h). Unhurt
// until then.
void Script::StepOnFeet() {
    if (!onFeet_.On()) return;
    const Ref me = Me();
    Vec3 at;
    if (trip_.on || fly_.on || !onFeet_.Is(me.a, me.b) || Car() || !Position(at)) {
        onFeet_.End(Caller());
        climb_.End();
        return;
    }
    const float dt = static_cast<float>(now_ - climbAt_) / 1000.0f;
    climbAt_ = now_;
    const auto push = climb_.Step(dt, at.x, at.y, at.z);
    if (climb_.On()) {
        Call(kApplyForce, {me.a, me.b, 1, Bits(push.x, push.y), Bits(push.z), 0, 0, 0, 0, 1, 1, 0, 1});
    }
    KeepSafe(1000.0);
    onFeet_.Step(at.z, static_cast<std::uint64_t>(now_), Caller());
}

void Script::StepAirJump() {
    if (!Asked(airJumpAt_)) {
        jumpHeld_ = false;
        return;
    }
    const bool down = Yes(native::kIsControlPressed, {0, gta6::kJumpControl});
    const bool pushed = down && !jumpHeld_;
    jumpHeld_ = down;
    if (!pushed || Car()) return;
    const Ref me = Me();
    // In the air only: the first jump is the game's own.
    if (Yes(native::kIsEntityInAir, {me.a, me.b}) || Yes(native::kIsPedFalling, {me.a, me.b}) ||
        Yes(native::kIsPedJumping, {me.a, me.b})) {
        DoLaunch(9.0f, 3.0f);
    }
}

void Script::StepFly() {
    if (!Asked(flyAt_)) {
        if (!fly_.on) return;
        // Let go: falls from there, unhurt for a while.
        Call(native::kFreezeEntityPosition, {fly_.who.a, fly_.who.b, 0});
        Call(nat::kSetEntityCollision, {fly_.who.a, fly_.who.b, 1, 0, 0});
        fly_.on = false;
        KeepSafe(10000.0);
        return;
    }
    const Ref car = Car(), who = car ? car : Me();
    if (!fly_.on || who != fly_.who) {
        Cells at;
        if (!Call(native::kGetEntityCoords, {who.a, who.b, 0}, &at)) return;
        const Vec3 from{AsFloat(at[0]), AsFloat(at[0], 1), AsFloat(at[1])};
        if (!Finite(from.x, from.y, from.z)) return;
        if (fly_.on) {
            Call(native::kFreezeEntityPosition, {fly_.who.a, fly_.who.b, 0});
            Call(nat::kSetEntityCollision, {fly_.who.a, fly_.who.b, 1, 0, 0});
        }
        fly_ = {true, who, from, now_};
        Call(native::kFreezeEntityPosition, {who.a, who.b, 1});
        OnMe(native::kSetEntityInvincible, 1);
        return;
    }
    const float dt = std::clamp(static_cast<float>(now_ - fly_.last) / 1000.0f, 0.0f, 0.1f);
    fly_.last = now_;
    if (now_ >= fly_.nextGhost) {
        // Through people, vehicles and walls: again now and then, as No collision's end sets it back.
        fly_.nextGhost = now_ + 500.0;
        Call(nat::kSetEntityCollision, {who.a, who.b, 0, 0, 0});
    }
    const float forward = flyForward_, right = flyRight_, up = flyUp_;
    if (trip_.on || (forward == 0.0f && right == 0.0f && up == 0.0f)) return;
    Cells rot;
    float pitch = 0.0f, heading = 0.0f;
    if (Call(native::kGetGameplayCamRot, {2}, &rot)) {
        pitch = AsFloat(rot[0]);
        heading = AsFloat(rot[1]);
    }
    float to[3] = {fly_.at.x, fly_.at.y, fly_.at.z};
    gta6::angle::Move(to, pitch, heading, forward, right, up, (flyFast_ ? 45.0f : 12.0f) * dt);
    fly_.at = {to[0], to[1], to[2]};
    Place(who, fly_.at);
}

void Script::StepHorn() {
    if (!Asked(hornAt_)) return;
    const Ref car = Car();
    Cells out;
    if (!car || !Yes(native::kIsControlPressed, {0, gta6::kHornControl}) ||
        !Call(native::kGetEntitySpeed, {car.a, car.b}, &out)) {
        return;
    }
    const float now = AsFloat(out[0]);
    if (!std::isfinite(now) || now < 0.0f) return;
    // Faster each moment the horn is held, up to 90 m/s.
    Call(native::kSetVehicleForwardSpeed, {car.a, car.b, Bits(std::min(now + 0.6f, 90.0f)), 0});
}

void Script::StepGrip() {
    const float grip = std::clamp(grip_.load(), 1.0f, 5.0f);
    const double last = std::exchange(gripAt_, 0.0);
    if (grip <= 1.01f) return;
    const Ref car = Car();
    Cells out;
    if (!car || !Call(native::kGetEntitySpeed, {car.a, car.b}, &out)) return;
    const float speed = AsFloat(out[0]);
    if (!std::isfinite(speed) || speed < 3.0f || Yes(native::kIsEntityInAir, {car.a, car.b})) return;
    if (Call(kUpright, {car.a, car.b}, &out) && AsFloat(out[0]) < 0.6f) return;
    gripAt_ = now_;
    if (last == 0.0 || now_ - last > 250.0) return;  // the first one, or after a pause: no step to scale by
    const float k = std::min(1.0f, speed / 25.0f), dt = std::min(0.1f, static_cast<float>(now_ - last) / 1000.0f);
    const float push = (grip - 1.0f) * kGravity * k * k * dt;
    Call(kForceCentre, {car.a, car.b, 1, Bits(0.0f, 0.0f), Bits(-push), 0, 1, 1, 0});
}

// The game plays the legs at most 1.15 times faster; the rest of the speed is
// a push the way you're moving, just enough to keep the speed asked.
void Script::StepRunBoost() {
    constexpr float kPerUnit = 0.8f, kMostForce = 70.0f, kIntegral = 2.5f, kRampTime = 0.3f;
    const float times = runBoost_;
    auto& b = boost_;
    const float dt = b.lastAt == 0.0 ? 0.0f : std::clamp(static_cast<float>(now_ - b.lastAt) / 1000.0f, 0.0f, 0.1f);
    b.lastAt = now_;
    const Ref me = Me();
    float v[3];
    if (times <= 1.001f || !Has(kApplyForce) || !Has(kOnFoot) || !Speed(me, v)) {
        b.integral = b.ramp = 0.0f;
        return;
    }
    b.sincePush += dt;
    const auto yes = [&](std::uint64_t hash) { return Yes(hash, {me.a, me.b}); };
    const float hs = std::hypot(v[0], v[1]);
    const bool air = yes(native::kIsEntityInAir) || yes(native::kIsPedFalling) || yes(native::kIsPedJumping);
    if (air || !yes(kOnFoot) || yes(kRagdoll) || yes(kSwimming) || yes(kClimbing)) {
        b.integral = b.ramp = 0.0f;
        if (air && !Asked(superJumpAt_) && b.sincePush < 0.6f && hs > b.groundSpeed + 0.5f && hs > 0.1f) {
            const float k = b.groundSpeed / hs;  // a push isn't carried into a jump
            Call(native::kSetEntityVelocity, {me.a, me.b, Bits(v[0] * k, v[1] * k), Bits(v[2])});
        }
        return;
    }
    b.groundSpeed = hs;
    const float base = yes(kSprinting) ? 7.0f : yes(kRunning) ? 4.5f : yes(kWalking) ? 1.6f : 0.0f;
    float fx = 0.0f, fy = 0.0f;
    if (base <= 0.0f || hs < 0.5f * base || !Forward(fx, fy)) {
        b.integral = b.ramp = 0.0f;
        return;
    }
    const float target = base * times, forward = (target - base) / kPerUnit;
    b.groundSpeed = std::min(hs, target);
    b.integral = std::clamp(b.integral + kIntegral * (target - hs) * dt / kPerUnit, -forward, kMostForce);
    b.ramp = std::min(1.0f, b.ramp + dt / kRampTime);
    const float force = std::clamp((forward + b.integral) * b.ramp, 0.0f, kMostForce);
    if (force <= 0.0f) return;
    const float lx = (v[0] * fy - v[1] * fx) / hs, ly = (v[0] * fx + v[1] * fy) / hs;
    Call(kApplyForce, {me.a, me.b, 1, Bits(lx * force, ly * force), Bits(0.0f), 0, 0, 0, 1, 1, 1, 0, 1});
    b.sincePush = 0.0f;
}

// ---------- Health and police ----------

void Script::FillVitals() {
    const Ref me = Me();
    if (!me) return;
    Cells most;
    for (std::uint64_t i = 0; i < 6; ++i) {
        if (!Call(native::kGetPedVitalMax, {me.a, me.b, i}, &most)) break;
        const float m = AsFloat(most[0]);
        if (std::isfinite(m) && m > 0.0f && m < 1.0e6f) Call(native::kSetPedVital, {me.a, me.b, Bits(m), i});
    }
    if (Call(native::kGetEntityMaxHealth, {me.a, me.b, 0}, &most) && static_cast<std::int32_t>(most[0]) > 0) {
        Call(native::kSetEntityHealth, {me.a, me.b, most[0] & 0xFFFFFFFFu, 0, 0, 0, 0});
    }
}

void Script::StepRegen() {
    if (!Asked(regenAt_)) {
        regen_.last = -1;
        return;
    }
    if (now_ < regen_.next) return;
    regen_.next = now_ + 500.0;
    const Ref me = Me();
    Cells now, most;
    if (Yes(native::kIsPedDeadOrDying, {me.a, me.b, 1}) || !Call(native::kGetEntityHealth, {me.a, me.b}, &now) ||
        !Call(native::kGetEntityMaxHealth, {me.a, me.b}, &most)) {
        regen_.last = -1;
        return;
    }
    long long health = static_cast<std::int32_t>(now[0]);
    const long long full = static_cast<std::int32_t>(most[0]);
    if (health <= 0 || full <= 0 || full > 100000) {
        regen_.last = -1;
        return;
    }
    if (regen_.last >= 0 && health < regen_.last) regen_.hitAt = now_;
    if (health < full && now_ - regen_.hitAt >= 1500.0) {
        health = std::min(full, health + std::max(1LL, full * 4 / 100));
        Call(native::kSetEntityHealth, {me.a, me.b, static_cast<std::uint64_t>(health), 0, 0, 0, 0});
    }
    regen_.last = health;
}

void Script::StepArrest() {
    if (!Asked(arrestAt_) || tick_ % 5 != 0) return;
    const Ref me = Me();
    Cells out;
    if (!Call(native::kIsPedBeingArrested, {me.a, me.b}, &out) || static_cast<std::uint32_t>(out[0]) == 0) return;
    Call(native::kResetPlayerArrestState, {me.a, me.b});
    Call(native::kClearPedTasks, {me.a, me.b, 0, 0});
    Call(native::kClearPlayerWantedLevel, {me.a, me.b});
}

void Script::StepRelations() {
    // A few a tick: riot mode changes seventy at once.
    for (int i = 0; i < 12 && !relations_.empty(); ++i) {
        const auto r = relations_.front();
        relations_.pop_front();
        Call(nat::kSetRelationshipBetweenGroups, {r[0], r[1], r[2]});
    }
}

void Script::StepMark() {
    if (!Asked(markAt_)) {
        state_.markSet = false;
        return;
    }
    if (tick_ % 3 != 0) return;
    Vec3 at;
    Cells spot;
    state_.markSet = Position(at) && Yes(native::kIsWaypointActive, {}) && Call(native::kGetWaypointCoords, {}, &spot);
    if (state_.markSet) {
        const float x = AsFloat(spot[0]), y = AsFloat(spot[0], 1);
        float z = AsFloat(spot[1]);
        if (!std::isfinite(z) || std::fabs(z) < 0.01f || z < -100.0f || z > 2000.0f) z = at.z;
        state_.markSet = Finite(x, y);
        state_.markDistance = std::hypot(x - at.x, y - at.y);
        alignas(16) float sx[4] = {}, sy[4] = {};
        state_.markShown = Yes(native::kGetScreenCoordFromWorldCoord,
                               {Bits(x, y), Bits(z + 2.0f), reinterpret_cast<std::uintptr_t>(sx),
                                reinterpret_cast<std::uintptr_t>(sy)}) &&
                           sx[0] >= 0.0f && sx[0] <= 1.0f && sy[0] >= 0.0f && sy[0] <= 1.0f;
        if (state_.markShown) {
            state_.markX = sx[0];
            state_.markY = sy[0];
        }
    }
    std::lock_guard<std::mutex> hold(lock_);
    shown_.markSet = state_.markSet;
    shown_.markShown = state_.markShown;
    shown_.markX = state_.markX;
    shown_.markY = state_.markY;
    shown_.markDistance = state_.markDistance;
}

}  // namespace vicex::pengvin
