// What ViceX does inside the game on PengVIn (Linux). PengVIn lets a mod run
// the game's script commands ("natives") only from its tick, on the game's
// script thread, while the menu lives on the HUD thread. So the menu leaves
// what it wants here (Do, Hold, the Set... switches) and Tick does it.
//
// Nothing here is Linux's own: the tests build it on any system.
#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdint>
#include <deque>
#include <functional>
#include <initializer_list>
#include <mutex>
#include <set>
#include <string>
#include <vector>

#include "core/IGame.h"
#include "gta6/JumpFlight.h"
#include "gta6/JumpLanding.h"
#include "pengvin_mod.h"

namespace vicex::pengvin {

// Milliseconds since some fixed moment. A test may put its own clock here.
extern double (*NowMs)();

// A reference to something in the game: two cells, as its commands take it.
struct Ref {
    std::uint64_t a = 0, b = 0;
    explicit operator bool() const { return a != 0; }
    bool operator==(const Ref& o) const { return a == o.a && b == o.b; }
    bool operator!=(const Ref& o) const { return !(*this == o); }
};

using Cells = std::array<std::uint64_t, 16>;

std::uint64_t Bits(float value);
std::uint64_t Bits(float low, float high);  // two floats in one cell, as positions take x and y
float AsFloat(std::uint64_t cell, int half = 0);

// The settings kept up while their option is on. The same place in the list
// is never held for two reasons at once.
enum class HoldId {
    God, Ragdoll, RagdollImpact, RagdollBlock, Invisible, Stamina, FastRun, Breath, Seatbelt, Bike,
    CarGod, CarDamage, Tires, TimeScale, Traffic, RandomTraffic, ParkedTraffic, Peds, ScenarioPeds, Blackout,
    PoliceIgnorePed, PoliceIgnoreIndex, EveryoneIgnoresPed, EveryoneIgnoresIndex, Proofs, NoCops, NoDispatch, Drunk,
    Focus0, Focus1, Freeze, NoGravity, NoCollision, CarStrong, CarVisible, CarLights, CarEngineFire, CarTankFire,
    RepairEngine, RepairBody, RepairTank, KeepEngine, CarGravity, NoTrains, NoBoats, PartnerGod, Flee, Nitrous,
    NoShake, RevealMap, RunSpeed, Opacity, EnginePower, TopSpeed, TrafficDensity, RandomDensity, ParkedDensity,
    PedDensity, ScenarioDensity, RadarZoom, Filter, FreezeTime, NeverWanted, Vitals, Count
};

// What the menu knows about the game, copied out a few times a second.
struct Snapshot {
    bool ready = false;      // playing, not loading
    bool scene = false;      // the camera is a scene's
    bool inVehicle = false;
    bool dead = false;
    float speed = 0.0f;      // m/s, yours or your vehicle's
    Vec3 position{};
    bool positionKnown = false;
    float forwardX = 0.0f, forwardY = 1.0f;
    int wanted = 0;
    float health = -1.0f, maxHealth = -1.0f;
    int hour = -1, minute = 0;
    bool waypoint = false;
    // Display/Waypoint marker, only while it's asked for.
    bool markSet = false, markShown = false;
    float markX = 0.0f, markY = 0.0f, markDistance = 0.0f;
};

class Script {
public:
    explicit Script(const pengvin_host_api_t& host) : host_(host) {}
    Script(const Script&) = delete;
    Script& operator=(const Script&) = delete;

    // ---------- From any thread ----------
    using Job = std::function<void(Script&)>;
    void Do(Job job);  // once, on the game's next tick
    // Kept while it's asked for: `on` runs every `every` ticks with `value`,
    // and `off` once it's no longer asked for (or Release says so).
    using Step = void (*)(Script&, float);
    void Hold(HoldId id, int every, float value, Step on, Step off = nullptr);
    void Release(HoldId id);
    Snapshot Look() const;
    bool TakeNotice(std::string& text);
    void Notice(std::string text);

    // The commands ViceX needs, looked up on the first tick: what Has says
    // from then on. False until then.
    void Want(std::initializer_list<std::uint64_t> hashes);
    bool Checked() const { return checked_.load(std::memory_order_acquire); }
    bool Has(std::uint64_t hash) const { return Checked() && have_.count(hash) != 0; }
    std::size_t Found() const { return Checked() ? have_.size() : 0; }

    // Asked again and again while on, like the rest of the menu's options.
    void SuperJump(float metres, bool forward);
    void Fly(float forward, float right, float up, bool fast);
    void StopFlying();
    void AirJump();
    void HornBoost();
    void NeverBusted();
    void Regenerate();
    void WatchMark();
    void SetRunBoost(float times) { runBoost_ = times; }
    void SetGrip(float times) { grip_ = times; }
    void SetSpawnInside(bool on) { spawnInside_ = on; }
    void DespawnPrevious();

    // One at a time.
    void Launch(float up, float forward);
    void VehicleJump(float metres);
    void GoToWaypoint();
    void GoTo(const Vec3& at, bool toTheGround);
    void GoForward(float metres);
    void Spawn(std::uint64_t key, int size);  // 0 a car, 1 a boat, 2 an aircraft
    void SpawnAnswer(const std::string& answer);  // the host's, from its event
    void DeleteSpawned(bool all);
    void BringLastVehicle();
    void Partner(bool bring);
    void SetRelation(std::uint32_t relation, std::uint32_t a, std::uint32_t b);

    // ---------- From the game's script thread ----------
    void Tick(bool playerReady);

    // Runs a command. `out` gets its results, zeroed first.
    bool Call(std::uint64_t hash, std::initializer_list<std::uint64_t> args, Cells* out = nullptr);
    bool Yes(std::uint64_t hash, std::initializer_list<std::uint64_t> args);  // its answer is true
    // The same, for the headers src/gta6 shares: results in out[4].
    auto Caller() {
        return [this](std::uint64_t hash, std::initializer_list<std::uint64_t> args, std::uint64_t* out) {
            Cells cells;
            const bool ran = Call(hash, args, &cells);
            std::copy_n(cells.begin(), 4, out);
            return ran;
        };
    }
    // Looked up once a tick each.
    Ref Me();
    Ref Car();
    Ref LastCar();
    Ref Other();  // the story's other character
    std::uint64_t MyIndex();
    bool Position(Vec3& at);
    // On yourself or your vehicle, with the rest of the arguments after it.
    void OnMe(std::uint64_t hash, std::uint64_t value);
    void OnCar(std::uint64_t hash, std::uint64_t value);
    void OnLastCar(std::uint64_t hash, std::uint64_t value);
    void Place(Ref who, const Vec3& at, bool clearArea = false);
    void FillVitals();
    bool Delete(Ref car);  // a vehicle, out of the world
    void Log(const std::string& line, pengvin_log_level_t level = PENGVIN_LOG_INFO);

private:
    struct Held {
        double askedAt = 0.0;
        bool wanted = false;
        float value = 0.0f;
        int every = 1;
        Step on = nullptr, off = nullptr;
        // The script thread's own.
        bool active = false;
        float applied = 0.0f;
        std::uint64_t next = 0;
    };
    struct Trip {
        bool on = false, ground = false, knownZ = false;
        Ref who;
        Vec3 to;
        int tries = 0;
        std::uint64_t next = 0;
    };
    struct Push {
        Ref who;
        float speed[3];
    };

    bool Asked(const std::atomic<double>& at) const;
    void CheckCommands();
    void ForgetRefs();
    void RunHolds();
    void Publish();
    void StepTrip();
    void StepSafe();
    void StepSuperJump();
    void StepOnFeet();
    void StepFly();
    void StepAirJump();
    void StepLaunch();
    void StepHorn();
    void StepGrip();
    void StepRunBoost();
    void StepRegen();
    void StepArrest();
    void StepSpawn();
    void StepMark();
    void StepRelations();
    bool Forward(float& x, float& y);
    void StartLaunch(Ref who, const Vec3& at, float vx, float vy, float vz);
    void DoLaunch(float up, float forward);
    void KeepSafe(double forMs);
    void StartTrip(const Vec3& to, bool ground, bool knownZ);
    bool Speed(Ref who, float out[3]);

    const pengvin_host_api_t& host_;

    // Shared, under lock_.
    mutable std::mutex lock_;
    std::vector<Job> jobs_;
    std::array<Held, static_cast<std::size_t>(HoldId::Count)> held_{};
    Snapshot shown_;
    std::deque<std::string> notices_;
    std::vector<std::string> answers_;

    // Written before checked_ is set, and never again.
    std::set<std::uint64_t> wantedCommands_, have_;
    std::atomic<bool> checked_{false};

    std::atomic<double> superJumpAt_{-1e9}, flyAt_{-1e9}, airJumpAt_{-1e9}, hornAt_{-1e9}, arrestAt_{-1e9},
        regenAt_{-1e9}, markAt_{-1e9}, despawnAt_{-1e9};
    std::atomic<float> jumpMetres_{11.5f}, runBoost_{1.0f}, grip_{1.0f};
    std::atomic<float> flyForward_{0.0f}, flyRight_{0.0f}, flyUp_{0.0f};
    std::atomic<bool> jumpForward_{false}, flyFast_{false}, spawnInside_{true};

    // The script thread's own.
    std::uint64_t tick_ = 0;
    int readyTicks_ = 0;
    double now_ = 0.0;
    Snapshot state_;
    Ref me_, car_, last_, other_;
    std::uint64_t index_ = 0;
    Vec3 position_{};
    bool meLooked_ = false, carLooked_ = false, lastLooked_ = false, otherLooked_ = false, indexLooked_ = false,
         positionLooked_ = false, positionKnown_ = false;
    bool playCameraSeen_ = false;
    Trip trip_;
    double safeUntil_ = 0.0;  // 0: not kept safe
    bool jumping_ = false, jumpHeld_ = false;
    gta6::JumpFlight climb_;    // a super jump's way up
    gta6::JumpLanding onFeet_;  // and its landing on your feet
    double climbAt_ = 0.0;
    struct Flying {
        bool on = false;
        Ref who;
        Vec3 at;
        double last = 0.0;
        double nextGhost = 0.0;
    } fly_;
    std::vector<Push> pushes_;
    int pushTicks_ = 0;
    double gripAt_ = 0.0;
    struct Boost {
        float integral = 0.0f, ramp = 0.0f, sincePush = 1.0f, groundSpeed = 0.0f;
        double lastAt = 0.0;
    } boost_;
    struct Regen {
        double next = 0.0, hitAt = 0.0;
        long long last = -1;
    } regen_;
    struct Spawning {
        std::uint64_t key = 0;  // 0: none
        double asked = 0.0;
        bool answered = false;
        Ref were;  // the vehicle you were in
    } spawning_;
    std::vector<Ref> spawned_;
    std::deque<std::array<std::uint32_t, 3>> relations_;
};

}  // namespace vicex::pengvin
