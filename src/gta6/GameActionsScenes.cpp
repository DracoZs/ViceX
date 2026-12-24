// The objects ViceX put in the world: which they are, moving them step by
// step, and scenes (keeping them all and putting them back). And what's going
// on around the player, for the rules and the prompts. On the game's thread;
// nothing here runs unless it was just asked.
#include <algorithm>
#include <array>
#include <cmath>

#include "gta6/GameActions.h"
#include "gta6/GameHelpers.h"

namespace vicex::gta6 {
using namespace help;
namespace {

constexpr std::uint64_t kPlaceExactly = 0x53E25C7ADC65CCAE;  // SET_ENTITY_COORDS_NO_OFFSET(entity, place, 0, 0, 0, -1f)
constexpr std::uint64_t kDeleteEntity = 0x42E65B68B32C7387;  // DELETE_ENTITY(Entity*)
constexpr std::uint64_t kUpright = 0xAE9F3C41A9C67419;       // GET_ENTITY_UPRIGHT_VALUE(entity) -> 1 upright, -1 on its roof
constexpr unsigned long long kMomentEvery = 15;              // updates: about four times a second
constexpr unsigned long long kSceneWaitMs = 20000;           // for one object

}  // namespace

// ---------- What's going on ----------

GameActions::Surroundings GameActions::LastMoment() {
    AcquireSRWLockShared(&lock_);
    const Surroundings m = moment_;
    ReleaseSRWLockShared(&lock_);
    return m;
}

void GameActions::StepMoment(unsigned long long frame) {
    if (!Recent(momentAt_) || frame < nextMoment_) return;
    nextMoment_ = frame + kMomentEvery;
    Surroundings m;
    Refs refs;
    if (PlayerRef(refs)) {
        m.known = true;
        const std::uint64_t dying[3] = {refs.me[0], refs.me[1], 1}, most[3] = {refs.me[0], refs.me[1], 0};
        m.dead = Yes(native::kIsPedDeadOrDying, dying, 3);
        std::uint64_t health[4] = {}, maxHealth[4] = {}, value[4] = {};
        if (Native(native::kGetEntityHealth, refs.me, 2, health) && Native(native::kGetEntityMaxHealth, most, 3, maxHealth)) {
            const float h = NumberOf(health[0]), top = NumberOf(maxHealth[0]);
            if (std::isfinite(h) && std::isfinite(top) && top > 0.0f && h >= 0.0f) m.health = std::min(1.0f, h / top);
        }
        m.inVehicle = CarRef(refs);
        // Lying there, not turning in the air: slower than a walk.
        if (m.inVehicle && HasNative(kUpright) && Native(kUpright, refs.car, 2, value)) {
            const float upright = FloatOf(value[0]);
            std::uint64_t speed[4] = {};
            if (std::isfinite(upright) && upright < 0.3f && Native(native::kGetEntitySpeed, refs.car, 2, speed)) {
                const float s = FloatOf(speed[0]);
                m.onRoof = std::isfinite(s) && s < 3.0f;
            }
        }
    }
    AcquireSRWLockExclusive(&lock_);
    moment_ = m;
    ReleaseSRWLockExclusive(&lock_);
}

// ---------- The objects ViceX put ----------

bool GameActions::CanScenes() const { return CanExtra(ExtraOp::ObjectDo) && CanSpawnObjects() && HasNative(kDeleteEntity); }

void GameActions::RememberObject(const std::uint64_t ref[2], bool still) {
    PutObject* known = ObjectPut(ref);
    if (known == nullptr) {
        if (put_.size() >= kMostSceneObjects) put_.erase(put_.begin());  // it stays in the world, only not in the next scene
        put_.push_back({});
        known = &put_.back();
        known->ref[0] = ref[0];
        known->ref[1] = ref[1];
    }
    known->still = still;
}

GameActions::PutObject* GameActions::ObjectPut(const std::uint64_t ref[2]) {
    for (PutObject& o : put_) {
        if (o.ref[0] == ref[0] && o.ref[1] == ref[1]) return &o;
    }
    return nullptr;
}

void GameActions::ForgetObject(const std::uint64_t ref[2]) {
    put_.erase(std::remove_if(put_.begin(), put_.end(), [&](const PutObject& o) { return o.ref[0] == ref[0] && o.ref[1] == ref[1]; }),
               put_.end());
}

void GameActions::PlaceObject(const std::uint64_t ref[2], const float at[3]) {
    const std::uint64_t args[8] = {ref[0], ref[1], PackXy(at[0], at[1]), Bits(at[2]), 0, 0, 0, Bits(-1.0f)};
    Native(kPlaceExactly, args, 8, nullptr);
}

// One step along the ground, away from the camera or to its side, and frozen
// so it stays where it was put.
void GameActions::NudgeObject(ObjectAct act) {
    float at[3] = {};
    direct::Camera camera;
    if (!CoordsOf(object_, at) || !direct::ReadCamera(image_.base, camera)) return;
    float x = camera.forward[0], y = camera.forward[1];
    const float length = std::hypot(x, y);
    if (length < 0.05f) {  // looking straight down: the top of the screen is away
        x = camera.up[0];
        y = camera.up[1];
    }
    const float scale = objectStep_.load() / std::max(0.05f, std::hypot(x, y));
    x *= scale;
    y *= scale;
    switch (act) {
        case ObjectAct::Away: at[0] += x, at[1] += y; break;
        case ObjectAct::Closer: at[0] -= x, at[1] -= y; break;
        case ObjectAct::ToLeft: at[0] -= y, at[1] += x; break;
        case ObjectAct::ToRight: at[0] += y, at[1] -= x; break;
        default: return;
    }
    const std::uint64_t still[3] = {object_[0], object_[1], 1};
    Native(native::kFreezeEntityPosition, still, 3, nullptr);
    if (PutObject* mine = ObjectPut(object_)) mine->still = true;
    PlaceObject(object_, at);
}

bool GameActions::DeleteObject(const std::uint64_t ref[2]) {
    if (!Exists(ref)) return false;
    alignas(16) std::uint64_t gone[2] = {ref[0], ref[1]};
    const std::uint64_t arg[1] = {reinterpret_cast<std::uint64_t>(gone)};
    return Native(kDeleteEntity, arg, 1, nullptr);
}

// ---------- Scenes ----------

void GameActions::DoSceneRead() {
    Answer answer;
    answer.what = ExtraOp::SceneRead;
    Refs refs;
    if (!PlayerRef(refs) || !CoordsOf(refs.me, answer.scene.at)) return Tell(std::move(answer));
    put_.erase(std::remove_if(put_.begin(), put_.end(), [this](const PutObject& o) { return !Exists(o.ref); }), put_.end());
    for (const PutObject& o : put_) {
        SceneObject s;
        s.model = ModelOf(o.ref);
        s.still = o.still;
        std::uint64_t heading[4] = {};
        if (s.model == 0 || !CoordsOf(o.ref, s.at) || !Native(native::kGetEntityHeading, o.ref, 2, heading)) continue;
        s.heading = std::isfinite(FloatOf(heading[0])) ? FloatOf(heading[0]) : 0.0f;
        answer.scene.objects.push_back(s);
    }
    answer.ok = !answer.scene.objects.empty();
    Tell(std::move(answer));
}

void GameActions::DoSceneClear() {
    sceneWork_ = {};
    sceneOn_ = false;
    int gone = 0;
    for (const PutObject& o : put_) gone += DeleteObject(o.ref) ? 1 : 0;
    put_.clear();
    if (!Exists(object_)) object_[0] = object_[1] = 0;
    Note(gone == 0 ? "Object: you haven't put any" : "Object: all those you put are gone");
}

void GameActions::LoadScene(const Scene& scene) {
    AcquireSRWLockExclusive(&lock_);
    sceneWant_ = scene.objects;
    ReleaseSRWLockExclusive(&lock_);
    Extra(ExtraOp::SceneLoad);
}

void GameActions::DoSceneLoad() {
    if (sceneOn_.load()) return Note("Object: still putting the last scene");
    sceneWork_ = {};
    AcquireSRWLockExclusive(&lock_);
    sceneWork_.want.swap(sceneWant_);
    ReleaseSRWLockExclusive(&lock_);
    sceneOn_ = !sceneWork_.want.empty();
}

// One object at a time, each once the game has finished the one before.
void GameActions::StepScenes() {
    if (!sceneOn_.load()) return;
    SceneWork& work = sceneWork_;
    const unsigned long long now = GetTickCount64();
    if (work.asked) {
        const bool busy = personWatch_.load() || scriptAsked_.load() != 0;
        if (busy && now - work.askedAt < kSceneWaitMs) return;
        work.asked = false;
        ++work.at;
        if (busy) work.at = work.want.size();  // the game stopped answering: not another one on top
    }
    if (work.at >= work.want.size()) {
        Note(work.made == 0                 ? "Object: the game couldn't make the scene's objects here"
             : work.made < work.want.size() ? "Object: the scene is back, but the game didn't make all of it"
                                            : "Object: the scene is back");
        sceneWork_ = {};
        sceneOn_ = false;
        return;
    }
    if (personWatch_.load() || scriptAsked_.load() != 0) return;  // someone else's turn
    work.asked = true;
    work.askedAt = now;
    AskScript(kMakeScene, work.want[work.at].model);
}

// The object the scene was waiting for.
void GameActions::SceneObjectMade(const std::uint64_t ref[2]) {
    SceneWork& work = sceneWork_;
    if (!work.asked || work.at >= work.want.size()) return;
    const SceneObject& o = work.want[work.at];
    const std::uint64_t still[3] = {ref[0], ref[1], o.still ? 1u : 0u}, turn[3] = {ref[0], ref[1], Bits(o.heading)};
    Native(native::kFreezeEntityPosition, still, 3, nullptr);
    PlaceObject(ref, o.at);
    Native(native::kSetEntityHeading, turn, 3, nullptr);
    RememberObject(ref, o.still);
    ++work.made;
}

bool GameActions::ScenePlace(float at[3]) const {
    if (!sceneWork_.asked || sceneWork_.at >= sceneWork_.want.size()) return false;
    for (int i = 0; i < 3; ++i) at[i] = sceneWork_.want[sceneWork_.at].at[i];
    return true;
}

}  // namespace vicex::gta6
