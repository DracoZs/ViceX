// The game's own functions, called directly on its thread (GameDirect.h):
// weapons, the wanted level's extras, the vehicle's fuel and neon, the night
// and thermal vision, the stats of the criminal profile, and setting a
// spawned vehicle down. What each function takes comes from menyoo-dx12's
// findings for build 1.0.2.1; every one was checked by its first bytes at
// start, and a fault inside one turns that one off and is logged.
#include <windows.h>
#include <intrin.h>

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>

#include "gta6/GameActions.h"
#include "gta6/Relationship.h"

namespace vicex::gta6 {
namespace {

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
template <typename T>
bool Put(std::uintptr_t at, const T& value) {
    return at >= 0x10000 && WriteMemory(at, &value, sizeof(T));
}

// Runs `fn(context)`; false (and where) when it faulted. No C++ objects here, for __try.
bool Safely(void (*fn)(void*), void* context, std::uintptr_t* faultAt) {
    __try {
        fn(context);
        return true;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        *faultAt = 0;
        return false;
    }
}

// The game's script program for a script context: the function at +0x20 of
// its table, called as the game's task builder does. 0 when it faulted.
std::uintptr_t ProgramOf(std::uintptr_t function, std::uintptr_t context) {
    __try {
        return reinterpret_cast<std::uintptr_t (*)(std::uintptr_t)>(function)(context);
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return 0;
    }
}

// The game's task holder functions, called once; false when they faulted.
bool HolderCall(std::uintptr_t function, std::uint64_t* holder, std::uintptr_t object) {
    __try {
        reinterpret_cast<void (*)(std::uint64_t*, std::uintptr_t)>(function)(holder, object);
        return true;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return false;
    }
}

// A stat's id as the game's stat functions take it.
struct StatId {
    std::uint32_t base, perm, prefix;
};

// Stats of the criminal profile ViceX knows by name (the game's hash of the
// name is the stat's base or its permutation), and words that mark one.
constexpr const char* kCrimeStats[] = {
    "Criminal",          "CrimeCountLifetime", "HeatCleared",     "TimeInWantedLevel", "EvadedWantedLevel",
    "ReachedWantedLevel", "Busted",            "Kills",           "Stolen",            "RobbedTills",
    "RobbedSafes",       "Holdups",            "HonorCurrent",
};
}  // namespace

bool GameActions::IsCrimeStat(std::uint32_t base, std::uint32_t perm) {
    // "Criminal" alone isn't enough: the game keeps some 1,700 stats under it
    // (story progress among them), and 1.0.3's betas wrote 0 to all of them
    // on Clear criminal record. Only a permutation ViceX knows by name counts.
    const std::uint32_t criminal = Joaat("Criminal");
    for (const char* name : kCrimeStats) {
        const std::uint32_t hash = Joaat(name);
        if (perm == hash || (base == hash && hash != criminal)) return true;
    }
    return false;
}

// ---------- Asked from any thread ----------

void GameActions::Do(DirectOp op, float a, float b, float c, std::uint64_t word) {
    Request r;
    r.value = word;
    r.kind = Kind::Direct;
    r.number = static_cast<int>(op);
    r.place[0] = a;
    r.place[1] = b;
    r.place[2] = c;
    Ask(r);
}

void GameActions::ScanStats(bool all) {
    Request r;
    r.kind = Kind::Stats;
    r.number = all ? 1 : 0;
    Ask(r);
}

bool GameActions::TakeStats(std::vector<Stat>& out) {
    AcquireSRWLockExclusive(&lock_);
    const bool fresh = statsNew_;
    if (fresh) out = stats_;
    statsNew_ = false;
    ReleaseSRWLockExclusive(&lock_);
    return fresh;
}

bool GameActions::TakeAllStats(std::vector<Stat>& out, bool& faulted) {
    AcquireSRWLockExclusive(&lock_);
    const bool fresh = allStatsNew_;
    if (fresh) {
        out = std::move(allStats_);
        faulted = allStatsFaulted_;
    }
    allStats_.clear();
    allStatsNew_ = false;
    ReleaseSRWLockExclusive(&lock_);
    return fresh;
}

void GameActions::SetStats(const std::vector<Stat>& stats) {
    for (const Stat& stat : stats) {
        Request r;
        r.kind = Kind::SetStat;
        r.number = stat.isFloat ? 1 : 0;
        r.value = static_cast<std::uint64_t>(stat.base) | static_cast<std::uint64_t>(stat.perm) << 32;
        r.place[0] = stat.value;
        std::memcpy(&r.place[1], &stat.prefix, sizeof(stat.prefix));
        Ask(r);
    }
}

bool GameActions::LoadModels() { return image_.base != 0 && models_.Load(image_.base); }

// ---------- The game's thread ----------

std::uint32_t GameActions::PlayerId() const {
    const std::uintptr_t ped = Ped();
    std::uint32_t id = 0;
    if (ped == 0 || !Get(ped + direct::kEntityId, id) || (id & 0x1FFFF) == 0x1FFFF) return 0;
    return id;
}

std::uintptr_t GameActions::PlayerInventory() const {
    const std::uint32_t id = PlayerId();
    if (id == 0 || !direct_.Has(direct::Fn::PedInventory)) return 0;
    const std::uintptr_t inventory = direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::PedInventory)(id);
    return Heap(inventory) ? inventory : 0;
}

bool ReadGame(std::uintptr_t at, void* out, std::size_t size) {
    return at >= 0x10000 && ReadMemory(at, out, size) == size;
}

// ---------- Script tasks (a script thread, inside ScriptWork) ----------

std::uint32_t GameActions::ThisScriptThread() {
    std::uint64_t id[4] = {};
    return Native(native::kGetIdOfThisThread, nullptr, 0, id) ? static_cast<std::uint32_t>(id[0]) : 0;
}

// Through TLS slot `slot`: the program a task made here would belong to,
// 0 if the slot isn't the game's. A host may give the game a TLS slot of its
// own (ViceHook found 16 and 33 under VIctory), so the slot is the one whose
// block has a script context at +0x1478 whose table and function +0x20 are in
// the game's image, and that function gives a program with type ranges.
std::uintptr_t GameActions::ScriptProgramVia(int slot) {
    const std::uintptr_t tls = static_cast<std::uintptr_t>(__readgsqword(0x58));
    std::uintptr_t block = 0, context = 0, table = 0, function = 0;
    const auto inImage = [this](std::uintptr_t p) { return p >= image_.base && p < image_.base + image_.size; };
    if (!ReadGame(tls + static_cast<std::uintptr_t>(slot) * 8, &block, sizeof(block)) || !Heap(block) ||
        !ReadGame(block + 0x1478, &context, sizeof(context)) || !Heap(context) ||
        !ReadGame(context, &table, sizeof(table)) || !inImage(table) ||
        !ReadGame(table + 0x20, &function, sizeof(function)) || !inImage(function)) {
        return 0;
    }
    const std::uintptr_t program = ProgramOf(function, context);
    std::uint32_t count = 0;
    std::uintptr_t ranges = 0;
    if (!Heap(program) || !ReadGame(program + 0x144, &count, sizeof(count)) || count == 0 || count > 64 ||
        !ReadGame(program + 0x148, &ranges, sizeof(ranges)) || !Heap(ranges)) {
        return 0;
    }
    return program;
}

std::uintptr_t GameActions::ScriptProgram() {
    if (tlsSlot_ >= 0) {
        if (const std::uintptr_t program = ScriptProgramVia(tlsSlot_)) return program;
    }
    for (int slot = 0; slot < 128; ++slot) {
        if (const std::uintptr_t program = ScriptProgramVia(slot)) {
            if (slot != tlsSlot_) Note("Script tasks: the game's TLS slot", slot);
            tlsSlot_ = slot;
            return program;
        }
    }
    return 0;
}

std::uintptr_t GameActions::GameTlsBlock() {
    if (tlsSlot_ < 0 && ScriptProgram() == 0) return 0;
    std::uintptr_t block = 0;
    const std::uintptr_t tls = static_cast<std::uintptr_t>(__readgsqword(0x58));
    return ReadGame(tls + static_cast<std::uintptr_t>(tlsSlot_) * 8, &block, sizeof(block)) && Heap(block) ? block : 0;
}

bool GameActions::PinTask(std::uint64_t holder[4], std::uintptr_t task) {
    if (!direct_.Has(direct::Fn::TaskPin)) return false;
    for (int i = 0; i < 4; ++i) holder[i] = 0;
    if (!HolderCall(direct_.At(direct::Fn::TaskPin), holder, task)) {
        direct_.Disable(direct::Fn::TaskPin);
        Note("Script tasks: holding a task faulted; Spawn person stays off until the game restarts");
        return false;
    }
    return static_cast<std::uint32_t>(holder[0]) != 0;
}

void GameActions::UnpinTask(std::uint64_t holder[4]) {
    if (!direct_.Has(direct::Fn::TaskUnpin)) return;
    if (!HolderCall(direct_.At(direct::Fn::TaskUnpin), holder, 0)) {
        direct_.Disable(direct::Fn::TaskUnpin);
        Note("Script tasks: letting a task go faulted; Spawn person stays off until the game restarts");
    }
}

// The held task, each time its script thread comes by: once the game is done
// with it, who it made goes to StepPerson and the task is let go.
void GameActions::StepTask() {
    if (!person_.held) {
        taskHeld_ = false;
        return;
    }
    if (ThisScriptThread() != person_.thread) return;
    const std::uintptr_t block = GameTlsBlock();
    std::uintptr_t context = 0;
    if (block == 0 || !ReadGame(block + 0x1470, &context, sizeof(context))) return;
    const std::uintptr_t task = direct::StrongObject(context, static_cast<std::uint32_t>(person_.holder[0]), ReadGame);
    direct::TaskState state;
    if (task == 0 || !direct::ReadTask(task, state, ReadGame) || !state.done) return;
    UnpinTask(person_.holder);
    person_.held = false;
    taskHeld_ = false;
    if (state.failed) {
        NoteHex(person_.guard ? "Bodyguard: the game refused it (model, task)" : "Spawn person: the game refused it (model, task)",
                person_.key, person_.task);
        if (person_.guard) Note("Bodyguard: nobody came, try again somewhere else");
        personWatch_ = false;
        return;
    }
    person_.ref[0] = state.ref[0];
    person_.ref[1] = state.ref[1];
    // Still in the script thread that made them: the game's async create
    // leaves a new person invisible until a script shows them (as Kerosene
    // found), and a mission entity is its script's to keep.
    const std::uint64_t mission[4] = {state.ref[0], state.ref[1], 1, 1};
    const std::uint64_t visible[3] = {state.ref[0], state.ref[1], 1};
    if (!Native(native::kSetEntityVisible, visible, 3, nullptr)) {
        Note(person_.guard ? "Bodyguard: couldn't make them visible" : "Spawn person: couldn't make them visible");
    }
    Native(native::kSetEntityAsMissionEntity, mission, 4, nullptr);
    if (person_.guard && person_.weapon != 0) {
        // The loadout as a weapon collection, as the game's own cheat gives one.
        static const std::uint32_t kLoadOut = Joaat("LoadOut");
        const std::uint64_t arm[4] = {state.ref[0], state.ref[1], person_.weapon, kLoadOut};
        Note(Native(native::kGiveWeaponCollectionToPed, arm, 4, nullptr) ? "Bodyguard: armed"
                                                                          : "Bodyguard: the game's weapon native isn't there");
    }
    person_.made = true;
    person_.next = 0;
    NoteHex(person_.guard ? "Bodyguard: the game made them (model, reference)" : "Spawn person: the game made them (model, reference)",
            person_.key, state.ref[1]);
}

bool GameActions::HandleOf(std::uintptr_t entity, std::uint64_t ref[2]) {
    if (!Heap(entity) || !direct_.Has(direct::Fn::ScriptHandle)) return false;
    alignas(16) std::uint64_t handle[2] = {};
    direct_.As<void (*)(std::uintptr_t, std::uint64_t*, std::uint32_t)>(direct::Fn::ScriptHandle)(entity, handle, 2);
    ref[0] = handle[0];
    ref[1] = handle[1];
    return handle[0] != 0 || handle[1] != 0;
}

// The weapons the player carries: the one in hand first, then the manager's list.
std::vector<std::uintptr_t> GameActions::CarriedWeapons() {
    std::vector<std::uintptr_t> out;
    const std::uint32_t id = PlayerId();
    if (id == 0 || !direct_.HasAll({direct::Fn::WeaponManager, direct::Fn::CurrentWeapon})) return out;
    const std::uintptr_t manager = direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::WeaponManager)(id);
    if (!Heap(manager)) return out;
    const std::uintptr_t current =
        direct_.As<std::uintptr_t (*)(std::uintptr_t, std::uint32_t)>(direct::Fn::CurrentWeapon)(manager + 0x1410, 0);
    if (Heap(current)) out.push_back(current);
    std::uintptr_t array = 0;
    std::uint16_t count = 0;
    if (!direct_.Has(direct::Fn::WeaponFromSlot) || !Get(manager + 0x1488, array) || !Get(manager + 0x1490, count) ||
        !Heap(array)) {
        return out;
    }
    const auto fromSlot = direct_.As<std::uintptr_t (*)(std::uintptr_t)>(direct::Fn::WeaponFromSlot);
    for (std::uint16_t i = 0; i < std::min<std::uint16_t>(count, 32); ++i) {
        std::uintptr_t slot = 0;
        if (!Get(array + i * 8u, slot) || !Heap(slot)) continue;
        const std::uintptr_t weapon = fromSlot(slot);
        if (Heap(weapon) && std::find(out.begin(), out.end(), weapon) == out.end()) out.push_back(weapon);
    }
    return out;
}

std::uint64_t GameActions::WeaponsSignature() {
    // The player, their inventory and the weapons they carry, mixed into one number.
    struct Job {
        GameActions* self;
        std::uint64_t mix;
    } job{this, 0};
    std::uintptr_t at = 0;
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            std::uint64_t mix = 1469598103934665603ull;
            const auto add = [&mix](std::uint64_t v) { mix = (mix ^ v) * 1099511628211ull; };
            add(g.Ped());
            add(g.PlayerInventory());
            for (std::uintptr_t weapon : g.CarriedWeapons()) add(weapon);
            j->mix = mix;
        },
        &job, &at);
    return ok ? job.mix : 0;
}

void GameActions::SetPedFlag(std::uintptr_t ped, int flag, bool on) {
    std::uint32_t id = 0;
    if (!direct_.Has(direct::Fn::PedConfigFlags) || !Get(ped + direct::kEntityId, id) || (id & 0x1FFFF) == 0x1FFFF) return;
    const std::uintptr_t flags = direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::PedConfigFlags)(id);
    if (!Heap(flags)) return;
    // The flags are kept twice, in two bit tables.
    for (std::uint32_t table : {0x10u, 0x9Cu}) {
        const std::uintptr_t word = flags + table + static_cast<std::uint32_t>(flag >> 5) * 4;
        std::uint32_t bits = 0;
        if (!Get(word, bits)) continue;
        const std::uint32_t bit = 1u << (flag & 31);
        Put(word, on ? bits | bit : bits & ~bit);
    }
}

void GameActions::DoDirect(DirectOp op, const float value[3], std::uint64_t word) {
    struct Job {
        GameActions* self;
        DirectOp op;
        float value[3];
        std::uint64_t word;
    } job{this, op, {value[0], value[1], value[2]}, word};
    std::uintptr_t at = 0;
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            const std::uintptr_t base = g.image_.base;
            const std::uintptr_t ped = g.Ped();
            switch (j->op) {
                case DirectOp::GiveAllWeapons: {
                    const std::uintptr_t inventory = g.PlayerInventory();
                    if (inventory == 0 || !g.direct_.HasAll({direct::Fn::AddWeapon, direct::Fn::AddWeaponAmmo})) {
                        return g.Note("Give all weapons: the player has no inventory yet");
                    }
                    // The weapons of the game's weapon and item tables, read once:
                    // an item (its hash at +0x20, its weapon info at +0x28) whose
                    // weapon takes ammo (types at +0x110, how many at +0x118),
                    // or does damage of a kind (melee and thrown weapons: their
                    // damage info at +0x10, its kind at +0x28), as menyoo-dx12's
                    // catalog takes them. Not animals' attacks, vehicles' guns
                    // or bare hands (hashes from menyoo-dx12's names, MIT).
                    static constexpr std::uint32_t kNotCarried[] = {
                        0x7CE5574E, 0x49D27B05, 0xE7A06CE9, 0xED1CDFF9, 0xF0C8AEDA, 0x117C38E9, 0xCA18897A,
                        0x05671924, 0xE55C5763, 0xD09C7B82, 0xAA9A07A0, 0x51F46B13, 0x36570765,  // animals
                        0xB6579B91, 0x750A50D2, 0x4E585B87, 0x153CA05F, 0xCEA17E4B, 0x163B0DF6, 0x33B3A657,
                        0x8CC22E4A,                                                              // vehicles
                        0x5595784F, 0x7834603F,                                                  // unarmed, thrown item
                    };
                    std::uintptr_t items = 0;
                    if (g.weaponCatalog_.empty() && Get(base + direct::kItemInfoBase, items) && Heap(items)) {
                        for (std::uint32_t tableAt : {direct::kWeaponInfoTable, direct::kItemInfoTable}) {
                            std::uintptr_t table = 0, offsets = 0;
                            std::uint32_t count = 0;
                            if (!Get(base + tableAt, table) || !Heap(table) || !Get(table + 0x14, count) ||
                                !Get(table + 0x18, offsets) || !Heap(offsets) || count == 0 || count >= 32768) {
                                continue;
                            }
                            for (std::uint32_t i = 0; i < count && g.weaponCatalog_.size() < 320; ++i) {
                                std::uint32_t offset = 0, hash = 0, damage = 0;
                                std::uintptr_t weapon = 0, ammoTypes = 0, first = 0, ammo = 0, info = 0;
                                std::uint16_t types = 0;
                                if (!Get(offsets + i * 4u, offset) || offset == 0) continue;
                                const std::uintptr_t item = items + offset;
                                if (!Get(item + 0x20, hash) || hash == 0 || !Get(item + 0x28, weapon) || !Heap(weapon) ||
                                    std::find(std::begin(kNotCarried), std::end(kNotCarried), hash) != std::end(kNotCarried)) {
                                    continue;
                                }
                                const bool takesAmmo = Get(weapon + 0x118, types) && types > 0 && types <= 32 &&
                                                       Get(weapon + 0x110, ammoTypes) && Heap(ammoTypes) &&
                                                       Get(ammoTypes, first) && Heap(first) && Get(first + 0x30, ammo) &&
                                                       Heap(ammo);
                                const bool hurts = Get(weapon + 0x10, info) && Heap(info) && Get(info + 0x28, damage) &&
                                                   damage >= 1 && damage <= 64;
                                if (!takesAmmo && !hurts) continue;
                                const bool known = std::any_of(g.weaponCatalog_.begin(), g.weaponCatalog_.end(),
                                                               [hash](const auto& w) { return w.first == hash; });
                                if (!known) g.weaponCatalog_.emplace_back(hash, takesAmmo);
                            }
                        }
                    }
                    if (g.weaponCatalog_.empty()) return g.Note("Give all weapons: the game's weapon table wasn't found");
                    // Given a few each update (StepWeapons), as menyoo-dx12 does:
                    // the game takes them as inventory transactions.
                    g.weaponQueue_ = g.weaponCatalog_;
                    g.weaponAt_ = 0;
                    g.weaponsGiven_ = g.weaponsMelee_ = g.weaponsBatched_ = 0;
                    g.weaponToHold_ = 0;
                    g.Note("Give all weapons: giving the weapons found in the game's tables",
                           static_cast<long long>(g.weaponQueue_.size()));
                    return;
                }
                case DirectOp::RemoveAllWeapons: {
                    if (ped == 0) return;
                    if (g.direct_.Has(direct::Fn::RemoveAllWeapons)) {
                        g.direct_.As<void (*)(std::uintptr_t)>(direct::Fn::RemoveAllWeapons)(ped);
                    }
                    const std::uintptr_t inventory = g.PlayerInventory();
                    if (inventory != 0 && g.direct_.Has(direct::Fn::RemoveCategory)) {
                        const auto remove = g.direct_.As<void (*)(std::uintptr_t, std::uint32_t*, std::uint32_t, std::uint32_t)>(
                            direct::Fn::RemoveCategory);
                        std::uint32_t done = 0;
                        remove(inventory, &done, direct::kWeaponCategory2, direct::kRemoveWeaponReason);
                        if (done == 0) remove(inventory, &done, direct::kWeaponCategory, direct::kRemoveWeaponReason);
                    }
                    return g.Note("Remove all weapons: done");
                }
                case DirectOp::RefillAmmo: {
                    const std::uintptr_t inventory = g.PlayerInventory();
                    const auto weapons = g.CarriedWeapons();
                    int filled = 0;
                    for (std::uintptr_t weapon : weapons) {
                        std::int32_t most = 0;
                        if (g.direct_.Has(direct::Fn::SetAmmoInClip) && Get(weapon + 0x11A0, most) && most > 0 && most <= 2000) {
                            g.direct_.As<void (*)(std::uintptr_t, std::int32_t, std::int32_t)>(direct::Fn::SetAmmoInClip)(
                                weapon, most, -1);
                            ++filled;
                        }
                        std::uintptr_t item = 0;
                        std::uint32_t hash = 0;
                        if (inventory != 0 && g.direct_.Has(direct::Fn::AddWeaponAmmo) && Get(weapon + 0x28, item) &&
                            Heap(item) && Get(item + 0x20, hash) && hash != 0) {
                            std::uint32_t done = 0;
                            for (std::uint32_t reason : {direct::kGiveLoadoutReason, direct::kAddItemReason, direct::kWeaponAddReason}) {
                                g.direct_.As<void (*)(std::uintptr_t, std::uint32_t*, std::uint32_t, std::int64_t, std::uint32_t)>(
                                    direct::Fn::AddWeaponAmmo)(inventory + 0x190, &done, hash, 999, reason);
                                if (done != 0) break;
                            }
                        }
                    }
                    return g.Note("Refill ammo: weapons refilled", filled);
                }
                case DirectOp::ClearBounty:
                    g.ClearHeat(ped);
                    return g.Note("Clear bounty and heat: done");
                case DirectOp::SixStars: {
                    if (ped == 0 || !g.direct_.Has(direct::Fn::SetWantedLevel)) return;
                    Put<std::uint32_t>(base + direct::kMaxWantedLevel, 6);
                    g.direct_.As<void (*)(std::uintptr_t, std::int32_t, std::uint8_t, std::uint8_t, std::uint8_t)>(
                        direct::Fn::SetWantedLevel)(ped, 6, 1, 1, 1);
                    const std::uint32_t id = g.PlayerId();
                    if (id != 0 && g.direct_.Has(direct::Fn::WantedComponent)) {
                        const std::uintptr_t wanted = g.direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::WantedComponent)(id);
                        if (Heap(wanted)) Put<std::int32_t>(wanted + 0x5F2C, 6);
                    }
                    return g.Note("Six stars: wanted level 6");
                }
                case DirectOp::Refuel: {
                    const std::uintptr_t car = g.PlayerVehicle();
                    std::uint32_t id = 0;
                    if (car == 0 || !Get(car + direct::kEntityId, id) ||
                        !g.direct_.HasAll({direct::Fn::VehicleFuel, direct::Fn::FillFuelTanks})) {
                        return g.Note("Refuel: you're not in a vehicle");
                    }
                    const std::uintptr_t fuel = g.direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::VehicleFuel)(id);
                    std::uint32_t tanks = 0;
                    std::uintptr_t array = 0;
                    if (!Heap(fuel) || !Get(fuel + 0xC4, tanks) || !Get(fuel + 0xC8, array) || tanks == 0 || tanks > 16 ||
                        !Heap(array)) {
                        return g.Note("Refuel: this vehicle has no fuel tank");
                    }
                    g.direct_.As<void (*)(std::uint32_t, std::uintptr_t, float)>(direct::Fn::FillFuelTanks)(tanks, array, 1.0f);
                    return g.Note("Refuel: full");
                }
                case DirectOp::NeonOn:
                case DirectOp::NeonOff: {
                    const std::uintptr_t car = g.PlayerVehicle();
                    std::uint32_t id = 0;
                    if (car == 0 || !Get(car + direct::kEntityId, id) ||
                        !g.direct_.HasAll({direct::Fn::VehicleEngine, direct::Fn::VehicleNeonFlags})) {
                        return g.Note("Neon: you're not in a vehicle");
                    }
                    // Road vehicles only: cars, quads and motorbikes.
                    std::uintptr_t info = 0;
                    std::uint8_t type = 0xFF;
                    if (Get(car + direct::kEntityModel, info) && Heap(info)) Get(info + 0x1DC, type);
                    if (type != 0 && type != 2 && type != 7) return g.Note("Neon: only cars and motorbikes have neon");
                    const std::uintptr_t engine = g.direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::VehicleEngine)(id);
                    if (!Heap(engine)) return;
                    alignas(16) std::uint8_t state[48] = {};
                    if (ReadMemory(engine + 0x278, state, 32) != 32 || ReadMemory(engine + 0x298, state + 32, 4) != 4) return;
                    const std::uint8_t on = j->op == DirectOp::NeonOn ? 1 : 0;
                    for (int i = 8; i < 12; ++i) state[i] = on;
                    g.direct_.As<void (*)(std::uintptr_t, std::uint8_t*)>(direct::Fn::VehicleNeonFlags)(engine, state);
                    return g.Note(on ? "Neon: on" : "Neon: off");
                }
                case DirectOp::NeonColor: {
                    std::uint64_t ref[2] = {};
                    if (!g.direct_.Has(direct::Fn::VehicleNeonColor) || !g.HandleOf(g.PlayerVehicle(), ref)) {
                        return g.Note("Neon color: you're not in a vehicle");
                    }
                    alignas(16) std::uint64_t handle[2] = {ref[0], ref[1]};
                    const auto channel = [](float v) { return static_cast<std::uint32_t>(std::clamp(v, 0.0f, 255.0f)); };
                    g.direct_.As<void (*)(const std::uint64_t*, std::uint32_t, std::uint32_t, std::uint32_t)>(
                        direct::Fn::VehicleNeonColor)(handle, channel(j->value[0]), channel(j->value[1]), channel(j->value[2]));
                    return;
                }
                case DirectOp::GiveLoadout: {
                    if (ped == 0 || !g.direct_.Has(direct::Fn::GiveLoadout)) return;
                    alignas(16) std::uint64_t first[8] = {}, second[8] = {};
                    std::uint32_t done = 0;
                    g.direct_.As<void (*)(std::uint32_t*, std::uintptr_t, std::uint32_t, std::uint32_t, std::uint8_t,
                                          std::uint64_t*, std::uint64_t*)>(direct::Fn::GiveLoadout)(
                        &done, ped, static_cast<std::uint32_t>(j->word), direct::kGiveLoadoutReason, 0, first, second);
                    return g.Note(done != 0 ? "Weapon set: the game took it" : "Weapon set: the game refused it");
                }
                case DirectOp::Relationship:
                    g.SetRelationship(static_cast<int>(j->value[0]), false);
                    return;
                case DirectOp::Mission: {
                    // The pause menu's own mission events, on its channel.
                    static constexpr std::uint32_t kEvents[] = {0xB0D1F534, 0x1BA4EF77, 0x686063B4, 0xC9738CD6};
                    static const char* const kDone[] = {"Mission: stage skipped", "Mission: stage restarted",
                                                        "Mission: restarted", "Mission: quit"};
                    const int which = static_cast<int>(j->word & 3);
                    std::uintptr_t manager = 0;
                    if (!g.direct_.Has(direct::Fn::UiEvent) || !Get(base + direct::kUiEvents, manager) || !Heap(manager)) return;
                    if (g.direct_.Has(direct::Fn::ActiveMission) && g.direct_.As<std::uint32_t (*)()>(direct::Fn::ActiveMission)() == 0) {
                        return g.Note("Mission: no mission is running");
                    }
                    alignas(16) std::uint32_t payload[6] = {0xB841988C, 0, kEvents[which], 0, 0, 0};
                    const std::uint8_t sent = g.direct_.As<std::uint8_t (*)(std::uintptr_t, std::uint32_t, const std::uint32_t*)>(
                        direct::Fn::UiEvent)(manager, 0x01C46AD2, payload);
                    return g.Note(sent != 0 ? kDone[which] : "Mission: the game didn't take it");
                }
                case DirectOp::Dirt:
                    if (!g.SetDirt(j->value[0])) g.Note("Dirt: you're not in a vehicle");
                    return;
                case DirectOp::NearestVehicle: {
                    float at[3];
                    if (ped == 0 || !direct::EntityPosition(ped, at) ||
                        !g.direct_.HasAll({direct::Fn::PedIntoVehicle, direct::Fn::VehicleSeats})) {
                        return;
                    }
                    const std::uintptr_t current = g.PlayerVehicle();
                    if (g.direct_.Has(direct::Fn::ClearTasks)) g.direct_.As<void (*)(std::uintptr_t)>(direct::Fn::ClearTasks)(ped);
                    for (const auto& e : direct::NearbyInPool(base, direct::kVehiclePool, at, 220.0f, {current}, 8)) {
                        if (g.Board(e.entity) && g.PlayerVehicle() == e.entity) {
                            return g.Note("Into the nearest vehicle: in (m)", static_cast<long long>(e.distance));
                        }
                    }
                    return g.Note("Into the nearest vehicle: none would take you");
                }
                case DirectOp::Autopilot: {
                    const std::uintptr_t car = g.PlayerVehicle();
                    std::uint64_t me[2] = {}, ride[2] = {};
                    if (car == 0 || !g.direct_.Has(direct::Fn::DriveTo) || !g.HandleOf(ped, me) || !g.HandleOf(car, ride)) {
                        return g.Note("Autopilot: you're not in a vehicle");
                    }
                    std::uint64_t active[4] = {}, spot[4] = {};
                    if (!g.Native(native::kIsWaypointActive, nullptr, 0, active) || (active[0] & 0xFF) == 0 ||
                        !g.Native(native::kGetWaypointCoords, nullptr, 0, spot)) {
                        return g.Note("Autopilot: set a waypoint on the map first");
                    }
                    alignas(16) float to[4] = {};
                    std::memcpy(to, &spot[0], 8);
                    std::memcpy(&to[2], &spot[1], 4);
                    float here[3] = {};
                    if (!std::isfinite(to[2]) || std::fabs(to[2]) < 0.01f || to[2] < -100.0f || to[2] > 2000.0f) {
                        to[2] = direct::EntityPosition(car, here) ? here[2] : 0.0f;
                    }
                    alignas(16) std::uint64_t driver[2] = {me[0], me[1]}, vehicle[2] = {ride[0], ride[1]};
                    g.direct_.As<void (*)(const std::uint64_t*, const std::uint64_t*, const float*, std::int32_t, float,
                                          std::int32_t, float, float, std::uint8_t)>(direct::Fn::DriveTo)(
                        driver, vehicle, to, 1, std::clamp(j->value[0], 8.0f, 85.0f), 786603, 6.0f, 12.0f, 0);
                    return g.Note("Autopilot: driving to the waypoint");
                }
                case DirectOp::Stance: {
                    if (ped == 0) return;
                    const int kind = static_cast<int>(j->word);
                    if (kind == kStanceCower) {
                        std::uint64_t me[2] = {};
                        if (!g.direct_.Has(direct::Fn::Cower) || !g.HandleOf(ped, me)) return;
                        alignas(16) std::uint64_t handle[2] = {me[0], me[1]}, none[2] = {};
                        g.direct_.As<void (*)(const std::uint64_t*, std::int32_t, const std::uint64_t*, std::uint32_t)>(
                            direct::Fn::Cower)(handle, 10000, none, 0);
                        return;
                    }
                    if (g.direct_.Has(direct::Fn::PedStance)) {
                        g.direct_.As<void (*)(std::uintptr_t, std::uint32_t, std::uint8_t)>(direct::Fn::PedStance)(
                            ped, static_cast<std::uint32_t>(std::clamp(kind, 0, 4)), 1);
                    }
                    if (kind == kStanceStand && g.direct_.Has(direct::Fn::ClearAllTasks)) {
                        g.direct_.As<void (*)(std::uintptr_t, std::uint8_t, std::uint8_t)>(direct::Fn::ClearAllTasks)(ped, 1, 1);
                    }
                    return;
                }
                case DirectOp::StopDriving:
                    if (ped != 0 && g.direct_.Has(direct::Fn::ClearTasks)) {
                        g.direct_.As<void (*)(std::uintptr_t)>(direct::Fn::ClearTasks)(ped);
                        g.Note("Autopilot: stopped");
                    }
                    return;
                case DirectOp::Flood:
                    g.SetSeaLevel(j->value[0]);
                    return;
                case DirectOp::Outfit: {
                    // The character's model id; its outfit looked up by hash, or a random one.
                    std::uintptr_t info = 0;
                    std::uint32_t modelId = 0;
                    if (ped == 0 || !g.HasMetaPed(ped) || !Get(ped + direct::kEntityModel, info) || !Heap(info) ||
                        !Get(info + 0x5C, modelId) || !g.direct_.HasAll({direct::Fn::OutfitRandom, direct::Fn::OutfitApply})) {
                        return g.Note("Outfit: your character can't change clothes now");
                    }
                    struct alignas(16) Handle {
                        std::uint32_t outfit, key, flags, pad;
                    } handle{};
                    const auto outfitHash = static_cast<std::uint32_t>(j->word);
                    if (outfitHash != 0 && g.direct_.Has(direct::Fn::OutfitLookup)) {
                        g.direct_.As<void* (*)(Handle*, std::uint32_t, std::uint32_t)>(direct::Fn::OutfitLookup)(&handle, modelId,
                                                                                                             outfitHash);
                        if (handle.outfit == 0) return g.Note("Outfit: that outfit isn't for the character you play");
                    } else {
                        g.direct_.As<void* (*)(Handle*, std::uint32_t, const void*)>(direct::Fn::OutfitRandom)(&handle, modelId,
                                                                                                           nullptr);
                        if (handle.outfit == 0) return g.Note("Outfit: the game has none for your character");
                    }
                    alignas(16) std::uint32_t token[4] = {};
                    alignas(32) static std::uint8_t none[32] = {};
                    g.direct_.As<void (*)(std::uint32_t*, std::uintptr_t, std::uint8_t, const Handle*, std::uint8_t,
                                          const std::uint8_t*)>(direct::Fn::OutfitApply)(token, ped, 2, &handle, 0, none);
                    // New clothes can take the build with them: set it again once they're on.
                    g.physiquePed_ = 0;
                    g.nextPhysique_ = g.frames_.load() + 150;
                    g.NoteHex("Outfit: put on", handle.outfit);
                    return;
                }
                case DirectOp::Livery:
                case DirectOp::Extra: {
                    const bool livery = j->op == DirectOp::Livery;
                    const std::uintptr_t car = g.PlayerVehicle();
                    std::uint64_t ref[2] = {};
                    if (car == 0 || !g.direct_.HasAll({direct::Fn::Variation, direct::Fn::ApplyVariation}) || !g.HandleOf(car, ref)) {
                        return g.Note(livery ? "Livery: you're not in a vehicle" : "Extras: you're not in a vehicle");
                    }
                    const std::uintptr_t variation = g.direct_.As<std::uintptr_t (*)(std::uintptr_t)>(direct::Fn::Variation)(car);
                    std::uintptr_t parts = 0;
                    if (!Heap(variation) || !Get(variation + 0x700, parts) || !Heap(parts)) {
                        return g.Note(livery ? "Livery: this vehicle has none" : "Extras: this vehicle has none");
                    }
                    alignas(16) std::uint64_t handle[2] = {ref[0], ref[1]};
                    const auto apply = [&] {
                        g.direct_.As<void (*)(std::uintptr_t, std::uint8_t)>(direct::Fn::ApplyVariation)(variation, 1);
                    };
                    if (livery) {
                        if (!g.direct_.HasAll({direct::Fn::SetLivery, direct::Fn::GetLivery})) return;
                        const auto want = static_cast<std::uint32_t>(std::min<std::uint64_t>(j->word, 30));
                        g.direct_.As<void (*)(const std::uint64_t*, std::uint32_t)>(direct::Fn::SetLivery)(handle, want);
                        apply();
                        const std::uint8_t now = g.direct_.As<std::uint8_t (*)(const std::uint64_t*)>(direct::Fn::GetLivery)(handle);
                        return g.Note(now == want ? "Livery: set" : "Livery: this vehicle doesn't have that one");
                    }
                    std::uint32_t id = 0;
                    if (!g.direct_.HasAll({direct::Fn::ExtraComp, direct::Fn::ExtraOn, direct::Fn::ExtraOff}) ||
                        !Get(car + direct::kEntityId, id)) {
                        return;
                    }
                    const std::uintptr_t extras = g.direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::ExtraComp)(id);
                    std::uint32_t bits = 0;
                    if (!Heap(extras) || !Get(extras + 4, bits)) return g.Note("Extras: this vehicle has none");
                    const auto set = [&](std::uint32_t extra, bool on) {
                        g.direct_.As<void (*)(const std::uint64_t*, std::uint32_t)>(on ? direct::Fn::ExtraOn : direct::Fn::ExtraOff)(
                            handle, extra);
                    };
                    if (j->word == kExtrasOn || j->word == kExtrasOff) {
                        for (std::uint32_t extra = 1; extra <= 13; ++extra) set(extra, j->word == kExtrasOn);
                    } else {
                        const auto extra = static_cast<std::uint32_t>(std::clamp<std::uint64_t>(j->word, 1, 13));
                        set(extra, (bits & 1u << extra) == 0);
                    }
                    apply();
                    std::uint32_t after = 0;
                    Get(extras + 4, after);
                    g.NoteHex("Extras: the vehicle's extras now (bits)", after);
                    return;
                }
                case DirectOp::DismissGuards: {
                    int gone = 0;
                    for (const Guard& guard : g.guards_) {
                        if (direct::InPool(base, direct::kPedPool, guard.ped) && g.direct_.Has(direct::Fn::DestroyEntity)) {
                            g.direct_.As<void (*)(std::uintptr_t, std::uint8_t)>(direct::Fn::DestroyEntity)(guard.ped, 0);
                            ++gone;
                        }
                    }
                    g.guards_.clear();
                    g.guardCount_ = 0;
                    g.Note("Bodyguards: dismissed");
                    return g.Note("Bodyguards: gone from the game", gone);
                }
                case DirectOp::BankCash: {
                    // The bank account is a currency item in the inventory's
                    // own table ([inv+0x10]: groups and table at +0x60/+0x68,
                    // groups of 0x190 as the stats map's), written the way
                    // menyoo-dx12 writes it: the item's meta names the
                    // currency (meta+8 = 0x7C407083), its slot hash is at
                    // +0x40 and the balance in whole dollars at +0x18.
                    constexpr std::uint32_t kCashMeta = 0x7C407083;
                    constexpr std::uint32_t kBankSlot = 0x3CC9BCDC, kSafeSlot = 0xA1768710;
                    const std::uintptr_t inventory = g.PlayerInventory();
                    if (inventory == 0) return g.Note("Bank money: the player has no inventory yet");
                    std::uintptr_t inner = 0, table = 0;
                    std::uint32_t groups = 0;
                    if (!Get(inventory + 0x10, inner) || !Heap(inner) || !Get(inner + 0x60, groups) ||
                        !Get(inner + 0x68, table) || groups == 0 || groups > 4096 || !Heap(table)) {
                        return g.Note("Bank money: the inventory's money list wasn't found");
                    }
                    struct CashItem {
                        std::uintptr_t item;
                        std::uint32_t slot;
                        std::int64_t balance;
                    };
                    CashItem found[8];
                    int count = 0;
                    for (std::uint32_t group = 0; group < groups && count < 8; ++group) {
                        std::uint8_t raw[0x190];
                        if (ReadMemory(table + static_cast<std::uintptr_t>(group) * 0x190, raw, sizeof(raw)) != sizeof(raw)) break;
                        for (int slot = 0; slot < 16 && count < 8; ++slot) {
                            if ((raw[slot] & 0x80) != 0) continue;
                            std::uintptr_t item = 0, meta = 0;
                            std::uint32_t metaHash = 0, slotHash = 0;
                            std::int64_t balance = 0;
                            std::memcpy(&item, raw + 0x10 + slot * 0x18 + 0x10, sizeof(item));
                            if (!Heap(item) || !Get(item + 0x38, meta) || !Heap(meta) ||
                                !Get(meta + 8, metaHash) || metaHash != kCashMeta ||
                                !Get(item + 0x40, slotHash) || !Get(item + 0x18, balance)) continue;
                            found[count++] = {item, slotHash, balance};
                        }
                    }
                    if (count == 0) return g.Note("Bank money: no money item in the inventory");
                    // The bank, else the safe (the bank total includes it).
                    // Never another currency slot: the wallet has Add cash,
                    // and an unknown slot may not be money the player sees.
                    const CashItem* pick = nullptr;
                    for (int i = 0; i < count && pick == nullptr; ++i) {
                        if (found[i].slot == kBankSlot) pick = &found[i];
                    }
                    for (int i = 0; i < count && pick == nullptr; ++i) {
                        if (found[i].slot == kSafeSlot) pick = &found[i];
                    }
                    if (pick == nullptr) return g.Note("Bank money: no bank account in the inventory yet");
                    const std::int64_t amount = static_cast<std::int64_t>(
                        std::clamp<std::uint64_t>(j->word, 1, 1000000000));
                    if (pick->balance > std::numeric_limits<std::int64_t>::max() - amount) {
                        return g.Note("Bank money: the balance is too large");
                    }
                    const std::int64_t next = pick->balance + amount;
                    if (!Put(pick->item + 0x18, next)) return g.Note("Bank money: couldn't write the balance");
                    g.Note("Bank money: added, balance now", static_cast<long long>(amount), static_cast<long long>(next));
                    return;
                }
                case DirectOp::CleanPlayer:
                    if (ped != 0 && g.direct_.Has(direct::Fn::PedCleanDamage)) {
                        g.direct_.As<void (*)(std::uintptr_t)>(direct::Fn::PedCleanDamage)(ped);
                        g.Note("Clean player: done");
                    }
                    return;
            }
        },
        &job, &at);
    if (!ok) Note("Game actions: a direct call faulted and was skipped (op)", static_cast<long long>(op));
}

void GameActions::ApplyHold(Hold hold, bool on, float value) {
    struct Job {
        GameActions* self;
        Hold hold;
        bool on;
        float value;
    } job{this, hold, on, value};
    std::uintptr_t at = 0;
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            const std::uintptr_t ped = g.Ped();
            const std::uint8_t flag = j->on ? 1 : 0;
            switch (j->hold) {
                case kHoldInfiniteAmmo: {
                    const std::uintptr_t inventory = g.PlayerInventory();
                    if (inventory != 0 && g.direct_.Has(direct::Fn::SetPedInfiniteAmmo)) {
                        g.direct_.As<void (*)(std::uintptr_t, std::uint8_t)>(direct::Fn::SetPedInfiniteAmmo)(inventory + 0x190, flag);
                    }
                    if (g.direct_.Has(direct::Fn::SetWeaponInfinite)) {
                        for (std::uintptr_t weapon : g.CarriedWeapons()) {
                            g.direct_.As<void (*)(std::uintptr_t, std::uint8_t)>(direct::Fn::SetWeaponInfinite)(weapon, flag);
                        }
                    }
                    return;
                }
                case kHoldNoReload: {
                    const std::uintptr_t inventory = g.PlayerInventory();
                    if (inventory != 0 && g.direct_.Has(direct::Fn::SetPedInfiniteClip)) {
                        g.direct_.As<void (*)(std::uintptr_t, std::uint8_t)>(direct::Fn::SetPedInfiniteClip)(inventory + 0x190, flag);
                    }
                    const std::uint32_t id = g.PlayerId();
                    if (id != 0 && g.direct_.Has(direct::Fn::PedAmmo)) {
                        const std::uintptr_t ammo = g.direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::PedAmmo)(id);
                        std::uint32_t bits = 0;
                        if (Heap(ammo) && Get(ammo + 0x15D4, bits)) {
                            Put<std::uint32_t>(ammo + 0x15D4, j->on ? bits | (1u << 11) : bits & ~(1u << 11));
                        }
                    }
                    if (j->on && g.direct_.Has(direct::Fn::SetAmmoInClip)) {
                        const auto weapons = g.CarriedWeapons();
                        std::int32_t most = 0;
                        if (!weapons.empty() && Get(weapons[0] + 0x11A0, most) && most > 0 && most <= 2000) {
                            g.direct_.As<void (*)(std::uintptr_t, std::int32_t, std::int32_t)>(direct::Fn::SetAmmoInClip)(
                                weapons[0], most, -1);
                        }
                    }
                    return;
                }
                case kHoldDamage: {
                    if (ped == 0 || !g.direct_.Has(direct::Fn::PedDamage)) return;
                    const std::uintptr_t damage = g.direct_.As<std::uintptr_t (*)(std::uintptr_t)>(direct::Fn::PedDamage)(ped);
                    if (!Heap(damage)) return;
                    const float mult = j->on ? std::clamp(j->value, 0.1f, 100.0f) : 1.0f;
                    Put(damage + 0xCB8, mult);  // on people
                    Put(damage + 0xCB4, mult);  // on vehicles
                    return;
                }
                case kHoldInfiniteFuel: {
                    const std::uintptr_t car = g.PlayerVehicle();
                    std::uint64_t ref[2] = {};
                    if (car == 0) return;
                    if (g.direct_.Has(direct::Fn::FuelRate) && g.HandleOf(car, ref)) {
                        alignas(16) std::uint64_t handle[2] = {ref[0], ref[1]};
                        g.direct_.As<void (*)(const std::uint64_t*, float)>(direct::Fn::FuelRate)(handle, j->on ? 0.0f : 1.0f);
                    }
                    std::uint32_t id = 0;
                    if (j->on && Get(car + direct::kEntityId, id) && g.direct_.HasAll({direct::Fn::VehicleFuel, direct::Fn::FillFuelTanks})) {
                        const std::uintptr_t fuel = g.direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::VehicleFuel)(id);
                        std::uint32_t tanks = 0;
                        std::uintptr_t array = 0;
                        if (Heap(fuel) && Get(fuel + 0xC4, tanks) && Get(fuel + 0xC8, array) && tanks > 0 && tanks <= 16 && Heap(array)) {
                            g.direct_.As<void (*)(std::uint32_t, std::uintptr_t, float)>(direct::Fn::FillFuelTanks)(tanks, array, 1.0f);
                        }
                    }
                    return;
                }
                case kHoldNightVision:
                    if (g.direct_.Has(direct::Fn::NightVision)) g.direct_.As<void (*)(std::uint8_t)>(direct::Fn::NightVision)(flag);
                    return;
                case kHoldThermal:
                    if (g.direct_.Has(direct::Fn::Thermal)) g.direct_.As<void (*)(std::uint8_t)>(direct::Fn::Thermal)(flag);
                    return;
                case kHoldDrift: {
                    std::uint64_t ref[2] = {};
                    if (!g.direct_.Has(direct::Fn::ReduceGrip) || !g.HandleOf(g.PlayerVehicle(), ref)) return;
                    alignas(16) std::uint64_t handle[2] = {ref[0], ref[1]};
                    g.direct_.As<void (*)(const std::uint64_t*, std::uint8_t)>(direct::Fn::ReduceGrip)(handle, flag);
                    return;
                }
                case kHoldRelationship:
                    g.SetRelationship(static_cast<int>(j->value), true, j->on);
                    return;
                case kHoldClean:
                    if (j->on) g.SetDirt(0.0f);
                    return;
                case kHoldScale:
                    g.ScalePlayer(j->on ? j->value : 1.0f);
                    return;
                case kHoldNoWitnesses: {
                    if (ped == 0) return;
                    g.SetPedFlag(ped, 380, j->on);  // the player isn't reported
                    float center[3];
                    if (!j->on || !direct::EntityPosition(ped, center)) return;
                    for (const auto& e : direct::NearbyInPool(g.image_.base, direct::kPedPool, center, 85.0f, {ped}, 48)) {
                        g.SetPedFlag(e.entity, 113, true);  // can't witness crimes
                    }
                    return;
                }
                case kHoldCount:
                    return;
            }
        },
        &job, &at);
    if (!ok) Note("Game actions: a held direct call faulted and was skipped (hold)", static_cast<long long>(hold));
}

void GameActions::StepDirect(unsigned long long frame) {
    // Each hold: on while asked (again every half second, since the game
    // undoes some of them, such as on a new weapon); off once when no longer asked.
    const bool due = frame >= nextHold_;
    if (due) nextHold_ = frame + 30;
    for (int h = 0; h < kHoldCount; ++h) {
        const bool asked = Recent(holdAt_[h]);
        if (asked && (due || !holdOn_[h] || h == kHoldScale)) {
            // Set again while firing, these restart the weapon's shooting (a few
            // shots, then a wait): again only once the player or weapons change.
            if (h == kHoldInfiniteAmmo || h == kHoldNoReload) {
                const std::uint64_t now = WeaponsSignature();
                const bool same = holdOn_[h] && now == holdSig_[h];
                holdSig_[h] = now;
                if (same) continue;
            }
            ApplyHold(static_cast<Hold>(h), true, holdValue_[h].load());
        } else if (!asked && holdOn_[h]) {
            ApplyHold(static_cast<Hold>(h), false, 1.0f);
        }
        holdOn_[h] = asked;
    }
}

// ---------- Give all weapons, a few each update ----------

void GameActions::StepWeapons() {
    if (weaponAt_ >= weaponQueue_.size()) return;
    struct Job {
        GameActions* self;
        std::size_t from, to;
    } job{this, weaponAt_, std::min(weaponAt_ + 6, weaponQueue_.size())};
    weaponAt_ = job.to;
    std::uintptr_t faultAt = 0;
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            const std::uintptr_t base = g.image_.base;
            const std::uintptr_t inventory = g.PlayerInventory();
            if (inventory == 0 || !g.direct_.HasAll({direct::Fn::AddWeapon, direct::Fn::AddWeaponAmmo})) return;
            // The inventory's own id, from its second virtual function.
            std::uintptr_t vtable = 0, idFn = 0;
            std::uint32_t inventoryId = 0;
            if (Get(inventory, vtable) && Heap(vtable) && Get(vtable + 8, idFn) && idFn > base) {
                inventoryId = reinterpret_cast<std::uint32_t (*)(std::uintptr_t)>(idFn)(inventory);
            }
            const auto add = g.direct_.As<void (*)(std::uintptr_t, std::uint32_t*, const void*, const void*)>(
                direct::Fn::AddWeapon);
            const auto addAmmo = g.direct_.As<void (*)(std::uintptr_t, std::uint32_t*, std::uint32_t, std::int64_t,
                                                       std::uint32_t)>(direct::Fn::AddWeaponAmmo);
            struct Refused {
                std::uint32_t hash;
                bool takesAmmo;
            };
            Refused refused[6] = {};
            int refusedCount = 0;
            for (std::size_t i = j->from; i < j->to; ++i) {
                const auto [hash, takesAmmo] = g.weaponQueue_[i];
                // As the game's own callers fill the description: one of it,
                // into the weapon wheel or a free slot, then past the carry
                // limit; the weapon's hash where the item table's goes, or
                // the weapon table's.
                struct Try {
                    std::uint32_t hashAt, target;
                    std::uint8_t bypass;
                };
                const Try tries[] = {{0x64, inventoryId, 0}, {0x64, 0, 0}, {0x64, inventoryId, 1}, {0x64, 0, 1},
                                     {0x60, inventoryId, 0}};
                alignas(16) std::uint8_t callback[0x110] = {};  // a fresh one for each weapon
                std::uint32_t done = 0;
                for (const Try& t : tries) {
                    alignas(16) std::uint8_t desc[0x90] = {};
                    const std::uint32_t one = 1, two = 2, reason = direct::kWeaponAddReason, slot = direct::kDefaultSlot;
                    std::memcpy(desc + 0x28, &one, 4);
                    std::memcpy(desc + 0x2C, &one, 4);
                    std::memcpy(desc + t.hashAt, &hash, 4);
                    std::memcpy(desc + 0x6C, &t.target, 4);
                    std::memcpy(desc + 0x70, &reason, 4);
                    std::memcpy(desc + 0x78, &slot, 4);
                    std::memcpy(desc + 0x7C, &two, 4);
                    desc[0x81] = t.bypass;
                    add(inventory + 0x190, &done, desc, callback);
                    if (done != 0) break;
                }
                if (done == 0) {
                    if (refusedCount < 6) refused[refusedCount++] = {hash, takesAmmo};
                    continue;
                }
                ++g.weaponsGiven_;
                if (!takesAmmo) ++g.weaponsMelee_;
                if (takesAmmo && g.weaponToHold_ == 0) g.weaponToHold_ = hash;
                if (takesAmmo) {
                    std::uint32_t ammoDone = 0;
                    addAmmo(inventory + 0x190, &ammoDone, hash, 999, direct::kGiveLoadoutReason);
                }
            }
            // Those the inventory refused: as a loadout's weapons, in one batch
            // (CreateBatchTx, AddToTx for each, SubmitBatchTx).
            const std::uintptr_t ped = g.Ped();
            if (refusedCount == 0) return;
            if (ped == 0 ||
                !g.direct_.HasAll({direct::Fn::InvCreateBatch, direct::Fn::LoadoutAddToTx, direct::Fn::InvSubmitBatch})) {
                g.Note("Give all weapons: some weapons were refused and can't be added", refusedCount);
                return;
            }
            std::uintptr_t batch = g.direct_.As<std::uintptr_t (*)(std::uintptr_t, std::uint32_t, std::uint8_t, std::uint8_t)>(
                direct::Fn::InvCreateBatch)(inventory, direct::kGiveLoadoutReason, 0, 0);
            if (!Heap(batch)) {
                g.Note("Give all weapons: the loadout batch couldn't be made", refusedCount);
                return;
            }
            for (int i = 0; i < refusedCount; ++i) {
                struct alignas(8) LoadOutWeapon {
                    std::uint64_t vtable, pad08, condition;
                    std::uint32_t pad18, weapon, alt, ammo, flags, pad2c;
                } weapon{0, 0, 0, 0, refused[i].hash, 0, 0, 0, 0};
                alignas(16) std::uint8_t entry[0x20] = {};
                g.direct_.As<void (*)(const LoadOutWeapon*, std::uintptr_t, std::uint64_t, std::uint8_t*, std::uintptr_t,
                                      std::uint8_t, std::uint32_t)>(direct::Fn::LoadoutAddToTx)(
                    &weapon, ped, 0, entry, batch, 1, direct::kGiveLoadoutReason);
            }
            std::uint32_t items = 0;
            Get(batch + 0x16C, items);
            std::uint32_t done = 0;
            g.direct_.As<void (*)(std::uintptr_t, std::uint32_t*, std::uintptr_t*)>(direct::Fn::InvSubmitBatch)(inventory, &done,
                                                                                                           &batch);
            if (done != 0) {
                g.weaponsBatched_ += static_cast<int>(items);
                // A batch gives the weapon only: its ammo goes in after, as
                // for the ones the inventory took directly.
                for (int i = 0; i < refusedCount; ++i) {
                    if (!refused[i].takesAmmo) continue;
                    std::uint32_t ammoDone = 0;
                    addAmmo(inventory + 0x190, &ammoDone, refused[i].hash, 999, direct::kGiveLoadoutReason);
                }
            } else {
                g.Note("Give all weapons: the loadout batch was refused", refusedCount);
            }
        },
        &job, &faultAt);
    if (!ok) {
        Note("Give all weapons: a call faulted, so the rest were skipped");
        weaponAt_ = weaponQueue_.size();
    }
    if (weaponAt_ < weaponQueue_.size()) return;
    // All asked: one in the player's hands, and what the game took.
    if (weaponToHold_ != 0 && direct_.Has(direct::Fn::EquipWeapon)) {
        struct Hold {
            GameActions* self;
            std::uint32_t weapon;
        } hold{this, weaponToHold_};
        Safely(
            [](void* context) {
                auto* h = static_cast<Hold*>(context);
                if (const std::uintptr_t ped = h->self->Ped()) {
                    h->self->direct_.As<void (*)(std::uintptr_t, std::uint32_t, std::uint8_t, std::int32_t, std::uint8_t,
                                                 std::uint8_t, std::uint32_t)>(direct::Fn::EquipWeapon)(ped, h->weapon, 1, 0,
                                                                                                    1, 1, 0);
                }
            },
            &hold, &faultAt);
    }
    Note("Give all weapons: weapons the game took (of them melee or thrown)", weaponsGiven_, weaponsMelee_);
    Note("Give all weapons: more the game took as a loadout's", weaponsBatched_);
    Note(weaponsGiven_ + weaponsBatched_ > 0 ? "Give all weapons: done" : "Give all weapons: the game took none");
    weaponQueue_.clear();
    weaponAt_ = 0;
}

// ---------- The player's build ----------

void GameActions::SetBodyAxes(std::vector<BodyAxis> axes) {
    AcquireSRWLockExclusive(&lock_);
    bodyAxes_ = std::move(axes);
    ReleaseSRWLockExclusive(&lock_);
    ++physiqueAsked_;
}

void GameActions::SetPhysique(bool on, float fat, float muscle) {
    if (on == physiqueOn_.load() && fat == physiqueFat_.load() && muscle == physiqueMuscle_.load()) return;
    physiqueFat_ = fat;
    physiqueMuscle_ = muscle;
    physiqueOn_ = on;
    ++physiqueAsked_;
}

bool GameActions::HasMetaPed(std::uintptr_t ped) {
    std::uint32_t id = 0;
    if (!Heap(ped) || !Get(ped + direct::kEntityId, id) || (id & 0x1FFFF) == 0x1FFFF) return false;
    // Animals have no body and clothes component (the player can be one).
    if (!direct_.Has(direct::Fn::MetaPedComp)) return true;
    return Heap(direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::MetaPedComp)(id));
}

void GameActions::StepPhysique(unsigned long long frame) {
    if (!physiqueOn_.load() || frame < nextPhysique_) return;
    nextPhysique_ = frame + 30;
    const std::uintptr_t ped = Ped();
    const int asked = physiqueAsked_.load();
    if (ped == 0 || (ped == physiquePed_ && asked == physiqueDone_)) return;
    AcquireSRWLockExclusive(&lock_);
    std::vector<BodyAxis> axes = bodyAxes_;
    ReleaseSRWLockExclusive(&lock_);
    struct Job {
        GameActions* self;
        std::uintptr_t ped;
        const std::vector<BodyAxis>* axes;
        float fat, muscle;
        bool done;
    } job{this, ped, &axes, physiqueFat_.load(), physiqueMuscle_.load(), false};
    std::uintptr_t at = 0;
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            if (j->axes->empty() || !g.HasMetaPed(j->ped) ||
                !g.direct_.HasAll({direct::Fn::SetExpression, direct::Fn::ApplyExpressions})) {
                return;
            }
            const auto set = g.direct_.As<void (*)(std::uintptr_t, std::uint64_t, float)>(direct::Fn::SetExpression);
            // Set, the shapes put on the body again, and set once more: the
            // body's own values come back with the shapes, and are written over.
            const auto setAll = [&] {
                for (const BodyAxis& axis : *j->axes) {
                    const float value = std::clamp(axis.muscle ? j->muscle : j->fat, axis.lowest, axis.highest);
                    set(j->ped, static_cast<std::uint64_t>(direct::kExpressionPrefix) << 32 | axis.hash, value);
                }
            };
            setAll();
            g.direct_.As<void (*)(std::uintptr_t)>(direct::Fn::ApplyExpressions)(j->ped);
            setAll();
            j->done = true;
        },
        &job, &at);
    physiquePed_ = ped;
    physiqueDone_ = asked;
    if (!ok) {
        Note("Physique: the game's call faulted, so it's off until ViceX restarts");
        physiqueOn_ = false;
        direct_.Disable(direct::Fn::ApplyExpressions);
    } else if (job.done) {
        Note("Physique: set on your character (shapes)", static_cast<long long>(axes.size()));
    }
}

// ---------- Bodyguards ----------

void GameActions::MakeGuard(std::uintptr_t ped, std::uint32_t weapon) {
    struct Job {
        GameActions* self;
        std::uintptr_t ped;
        std::uint32_t weapon;
        std::size_t index;
        bool armed;
    } job{this, ped, weapon, guards_.size(), false};
    std::uintptr_t at = 0;
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            const std::uintptr_t me = g.Ped();
            std::uint32_t id = 0;
            if (me == 0 || !Get(j->ped + direct::kEntityId, id)) return;
            // Ready to fight, and on the player's side (as menyoo-dx12's defenders).
            static constexpr std::pair<int, bool> kFlags[] = {{150, false}, {280, true}, {347, true}, {19, false},
                                                              {222, true},  {443, true}, {224, true}, {193, true},
                                                              {464, false}, {183, false}, {232, true}};
            for (const auto& [flag, on] : kFlags) g.SetPedFlag(j->ped, flag, on);
            // Armed in the script thread that made them (StepTask).
            if (g.direct_.HasAll({direct::Fn::ProofComp, direct::Fn::ProofFlag})) {
                const std::uintptr_t proofs = g.direct_.As<std::uintptr_t (*)(std::uintptr_t)>(direct::Fn::ProofComp)(j->ped);
                if (Heap(proofs)) {
                    for (std::uint32_t flag : {0u, 1u, 2u, 3u, 4u, 6u}) {
                        g.direct_.As<void (*)(std::uintptr_t, std::uint32_t, std::uint8_t)>(direct::Fn::ProofFlag)(proofs, flag, 1);
                    }
                }
            }
            std::uint64_t ref[2] = {}, leader[2] = {};
            if (g.HandleOf(j->ped, ref)) {
                alignas(16) std::uint64_t handle[2] = {ref[0], ref[1]};
                for (direct::Fn fn : {direct::Fn::RelGroup, direct::Fn::RelGroupDefault}) {
                    if (g.direct_.Has(fn)) {
                        g.direct_.As<void (*)(const std::uint64_t*, std::uint32_t)>(fn)(handle, direct::kGroupCompanion);
                    }
                }
            }
            if (g.direct_.Has(direct::Fn::AddToGroup)) {
                g.direct_.As<void (*)(std::uintptr_t, std::uintptr_t, std::uint8_t, std::uint8_t)>(direct::Fn::AddToGroup)(
                    me, j->ped, 1, 0);
            }
            if (g.direct_.Has(direct::Fn::FollowOffset) && g.HandleOf(j->ped, ref) && g.HandleOf(me, leader)) {
                alignas(16) std::uint64_t handle[2] = {ref[0], ref[1]}, lead[2] = {leader[0], leader[1]};
                const float side = (j->index % 2 == 0 ? 1.6f : -1.6f) * (1.0f + static_cast<float>(j->index / 2) * 0.5f);
                alignas(16) float offset[4] = {side, -2.2f, 0.0f, 0.0f};
                g.direct_.As<void (*)(const std::uint64_t*, const std::uint64_t*, const float*, float, std::int32_t, float,
                                      std::uint8_t, std::uint8_t)>(direct::Fn::FollowOffset)(handle, lead, offset, 2.5f, -1, 2.2f,
                                                                                            1, 0);
            }
        },
        &job, &at);
    guards_.push_back({ped, 0});
    guardCount_ = static_cast<int>(guards_.size());
    if (!ok) return Note("Bodyguard: a call faulted while making them one");
    Note("Bodyguard: ready");
    Note("Bodyguards: how many now", static_cast<long long>(guards_.size()));
}

void GameActions::StepGuards(unsigned long long frame) {
    if (guards_.empty() || frame < nextGuards_) return;
    nextGuards_ = frame + 45;
    const std::uintptr_t base = image_.base;
    // Gone or dead: let go.
    guards_.erase(std::remove_if(guards_.begin(), guards_.end(),
                                 [&](const Guard& guard) {
                                     std::uint64_t ref[2] = {}, answer[4] = {};
                                     if (!direct::InPool(base, direct::kPedPool, guard.ped) || !HandleOf(guard.ped, ref)) return true;
                                     const std::uint64_t dying[3] = {ref[0], ref[1], 1};
                                     return Native(native::kIsPedDeadOrDying, dying, 3, answer) && (answer[0] & 0xFF) != 0;
                                 }),
                  guards_.end());
    if (static_cast<int>(guards_.size()) != guardCount_) {
        Note("Bodyguards: gone or dead, how many left", static_cast<long long>(guards_.size()));
    }
    guardCount_ = static_cast<int>(guards_.size());
    const std::uintptr_t me = Ped();
    float here[3] = {};
    if (guards_.empty() || me == 0 || !direct::EntityPosition(me, here)) return;
    // Who's fighting the player, nearest first.
    Refs refs;
    if (!PlayerRef(refs)) return;
    std::array<Around, 32> around{};
    const int n = LookAround(refs, false, 60.0f, around.data(), static_cast<int>(around.size()));
    std::uintptr_t threat = 0;
    std::uint64_t threatRef[2] = {};
    for (int i = 0; i < n && threat == 0; ++i) {
        const Around& a = around[i];
        if (std::any_of(guards_.begin(), guards_.end(), [&](const Guard& guard) { return guard.ped == a.entity; })) continue;
        std::uint64_t answer[4] = {};
        const std::uint64_t fight[4] = {a.ref[0], a.ref[1], refs.me[0], refs.me[1]};
        const std::uint64_t dying[3] = {a.ref[0], a.ref[1], 1};
        if (Native(native::kIsPedInCombat, fight, 4, answer) && (answer[0] & 0xFF) != 0 &&
            !(Native(native::kIsPedDeadOrDying, dying, 3, answer) && (answer[0] & 0xFF) != 0)) {
            threat = a.entity;
            threatRef[0] = a.ref[0];
            threatRef[1] = a.ref[1];
        }
    }
    float forward[4] = {}, right[4] = {};
    Get(me + direct::kEntityForward, forward);
    Get(me + direct::kEntityRight, right);
    const bool driving = PlayerVehicle() != 0;
    for (std::size_t i = 0; i < guards_.size(); ++i) {
        Guard& guard = guards_[i];
        float at[3] = {};
        std::uint64_t ref[2] = {};
        if (!direct::EntityPosition(guard.ped, at) || !HandleOf(guard.ped, ref)) continue;
        const float away = std::hypot(at[0] - here[0], at[1] - here[1]);
        const float side = (i % 2 == 0 ? 1.8f : -1.8f) * (1.0f + static_cast<float>(i / 2) * 0.6f);
        if (away > 35.0f && !driving) {
            // Left far behind: back beside the player.
            const float x = here[0] - forward[0] * 2.5f + right[0] * side, y = here[1] - forward[1] * 2.5f + right[1] * side;
            Place(ref, PackXy(x, y), Bits(here[2] + 0.15f), false);
            guard.target = 0;
            continue;
        }
        struct Job {
            GameActions* self;
            const std::uint64_t* ref;
            const std::uint64_t* other;
            float side;
            bool fight;
        } job{this, ref, threat != 0 ? threatRef : refs.me, side, threat != 0};
        if (threat != 0 && guard.target == threat) continue;
        if (threat == 0 && (away <= 6.5f || driving)) {
            guard.target = 0;
            continue;
        }
        std::uintptr_t faultAt = 0;
        Safely(
            [](void* context) {
                auto* j = static_cast<Job*>(context);
                GameActions& g = *j->self;
                alignas(16) std::uint64_t handle[2] = {j->ref[0], j->ref[1]}, other[2] = {j->other[0], j->other[1]};
                if (j->fight) {
                    if (!g.direct_.Has(direct::Fn::CombatPed)) return;
                    g.direct_.As<void (*)(const std::uint64_t*, const std::uint64_t*, std::uint32_t, std::uint32_t, std::int32_t,
                                          std::uint32_t)>(direct::Fn::CombatPed)(handle, other, 0, 16, 120000, 0);
                    return;
                }
                if (!g.direct_.Has(direct::Fn::FollowOffset)) return;
                alignas(16) float offset[4] = {j->side, -2.2f, 0.0f, 0.0f};
                g.direct_.As<void (*)(const std::uint64_t*, const std::uint64_t*, const float*, float, std::int32_t, float,
                                      std::uint8_t, std::uint8_t)>(direct::Fn::FollowOffset)(handle, other, offset, 2.5f, -1, 2.2f, 1,
                                                                                            0);
            },
            &job, &faultAt);
        guard.target = threat;
    }
}

void GameActions::DoScanStats(bool all) {
    std::vector<Stat> found;
    std::vector<std::pair<std::uint32_t, const char*>> known;
    for (const char* name : kCrimeStats) known.emplace_back(Joaat(name), name);
    struct Job {
        GameActions* self;
        std::vector<Stat>* found;
        std::vector<std::pair<std::uint32_t, const char*>>* known;
        bool all;
        std::size_t most;
    } job{this, &found, &known, all, all ? std::size_t{65536} : std::size_t{2048}};
    std::uintptr_t at = 0;
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            const std::uintptr_t base = g.image_.base;
            std::uintptr_t stats = 0;
            if (!Get(base + direct::kStatsInterface, stats) || !Heap(stats)) return;
            // The stats map at +8: off when +0x7D isn't 0; its groups of 16
            // (0x190 bytes: 16 control bytes, then 16 entries of 0x18: base,
            // permutation and prefix hashes, the stat at +0x10).
            const std::uintptr_t map = stats + 8;
            std::uint8_t off = 1;
            std::uint32_t groups = 0;
            std::uintptr_t table = 0;
            if (!Get(map + 0x7D, off) || off != 0 || !Get(map + 0x10, groups) || !Get(map + 0x18, table) || groups == 0 ||
                groups > 0x10000 || !Heap(table)) {
                return;
            }
            const auto getInt = g.direct_.As<std::int32_t (*)(const StatId*)>(direct::Fn::StatGetInt);
            const auto getFloat = g.direct_.As<float (*)(const StatId*)>(direct::Fn::StatGetFloat);
            // The active characters' prefixes, at +0x64 (five of them).
            std::uint32_t scopes[5] = {};
            for (int i = 0; i < 5; ++i) Get(map + 0x64 + i * 4, scopes[i]);
            for (std::uint32_t group = 0; group < groups && j->found->size() < j->most; ++group) {
                std::uint8_t raw[0x190];
                if (ReadMemory(table + static_cast<std::uintptr_t>(group) * 0x190, raw, sizeof(raw)) != sizeof(raw)) break;
                for (int slot = 0; slot < 16; ++slot) {
                    if ((raw[slot] & 0x80) != 0) continue;
                    StatId id{};
                    std::uintptr_t stat = 0, vtable = 0;
                    std::memcpy(&id, raw + 0x10 + slot * 0x18, sizeof(id));
                    std::memcpy(&stat, raw + 0x10 + slot * 0x18 + 0x10, sizeof(stat));
                    if (!Heap(stat) || !Get(stat, vtable) || !Heap(vtable) || vtable < base ||
                        vtable >= base + g.image_.size) {
                        continue;
                    }
                    // Its name: the one ViceX knows, or (for the full dump only) the
                    // stat's own (virtual +0xA8), a call kept off the profile's
                    // regular reads, which run every few seconds.
                    std::string name;
                    std::uintptr_t nameFn = 0, typeFn = 0;
                    if (j->all && Get(vtable + 0xA8, nameFn) && nameFn > base) {
                        const std::uintptr_t text = reinterpret_cast<std::uintptr_t (*)(std::uintptr_t)>(nameFn)(stat);
                        char buffer[96] = {};
                        if (Heap(text) && ReadMemory(text, buffer, sizeof(buffer) - 1) > 0) {
                            for (char c : buffer) {
                                if (c == '\0') break;
                                if (c < 0x20 || c > 0x7E) {
                                    name.clear();
                                    break;
                                }
                                name += c;
                            }
                        }
                    }
                    const char* knownBase = nullptr;
                    const char* knownPerm = nullptr;
                    for (const auto& k : *j->known) {
                        if (k.first == id.base) knownBase = k.second;
                        if (k.first == id.perm) knownPerm = k.second;
                    }
                    // Only the ones ViceX knows are about crime: a name with "heat" or
                    // "police" in it can be story progress, and writing those may have broken saves.
                    if (!j->all && !IsCrimeStat(id.base, id.perm)) continue;
                    if (name.empty()) {
                        char baseHex[16];
                        std::snprintf(baseHex, sizeof(baseHex), "%08X", id.base);
                        name = knownBase != nullptr ? knownBase : (j->all ? baseHex : "Stat");
                        if (knownPerm != nullptr) {
                            name += std::string(": ") + knownPerm;
                        } else if (id.perm != 0) {
                            char hex[16];
                            std::snprintf(hex, sizeof(hex), ": %08X", id.perm);
                            name += hex;
                        }
                    }
                    Stat s;
                    s.base = id.base;
                    s.perm = id.perm;
                    s.prefix = id.prefix;
                    s.name = name;
                    // Its kind (virtual +0xD8): 2 is a decimal number.
                    std::uint8_t type = 1;
                    if (Get(vtable + 0xD8, typeFn) && typeFn > base) {
                        type = reinterpret_cast<std::uint8_t (*)(std::uintptr_t)>(typeFn)(stat);
                    }
                    s.type = type;
                    s.isFloat = type == 2;
                    for (int i = 0; i < 5; ++i) {
                        if (id.prefix != 0 && scopes[i] == id.prefix) s.scope = i;
                    }
                    // Yes/no ones (4) from the stat itself (virtual +0x80), the rest through the game's getters.
                    // The getters are only for stats the game calls valid: on some builds one bad entry
                    // takes the whole process down, and a single guard can't catch that.
                    s.value = 0.0f;
                    const bool valid = g.direct_.Has(direct::Fn::StatIsValid) &&
                                       g.direct_.As<std::uint8_t (*)(const StatId*)>(direct::Fn::StatIsValid)(&id) != 0;
                    std::uintptr_t boolFn = 0;
                    if (valid && type == 4 && Get(vtable + 0x80, boolFn) && boolFn > base) {
                        s.value = reinterpret_cast<std::uint8_t (*)(std::uintptr_t)>(boolFn)(stat) != 0 ? 1.0f : 0.0f;
                    } else if (valid) {
                        s.value = s.isFloat ? getFloat(&id) : static_cast<float>(getInt(&id));
                    }
                    if (!std::isfinite(s.value)) s.value = 0.0f;
                    j->found->push_back(s);
                    if (j->found->size() >= j->most) break;
                }
            }
        },
        &job, &at);
    if (all) {
        // Kept even when it stopped partway: what was read is still worth saving.
        std::sort(found.begin(), found.end(), [](const Stat& a, const Stat& b) { return a.name < b.name; });
        Note("Game's stats: read", static_cast<long long>(found.size()), ok ? 0 : 1);
        AcquireSRWLockExclusive(&lock_);
        allStats_ = std::move(found);
        allStatsFaulted_ = !ok;
        allStatsNew_ = true;
        ReleaseSRWLockExclusive(&lock_);
        return;
    }
    if (!ok) {
        direct_.Disable(direct::Fn::StatGetInt);
        Note("Criminal profile: reading the stats faulted; it stays off until the game restarts");
        return;
    }
    std::sort(found.begin(), found.end(), [](const Stat& a, const Stat& b) { return a.name < b.name; });
    Note("Criminal profile: crime stats found", static_cast<long long>(found.size()));
    AcquireSRWLockExclusive(&lock_);
    stats_ = std::move(found);
    statsNew_ = true;
    ReleaseSRWLockExclusive(&lock_);
}

void GameActions::DoSetStat(std::uint32_t base, std::uint32_t perm, std::uint32_t prefix, bool isFloat, float value) {
    if (!CanStats() || !std::isfinite(value)) return;
    struct Job {
        GameActions* self;
        StatId id;
        bool isFloat;
        float value;
        bool done;
    } job{this, {base, perm, prefix}, isFloat, value, false};
    std::uintptr_t at = 0;
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            if (g.direct_.As<std::uint8_t (*)(const StatId*)>(direct::Fn::StatIsValid)(&j->id) == 0) return;
            if (j->isFloat) {
                j->done = g.direct_.As<std::uint8_t (*)(const StatId*, float, std::uint64_t)>(direct::Fn::StatSetFloat)(
                              &j->id, j->value, 1) != 0;
            } else {
                j->done = g.direct_.As<std::uint8_t (*)(const StatId*, std::int32_t, std::uint64_t)>(direct::Fn::StatSetInt)(
                              &j->id, static_cast<std::int32_t>(std::lround(j->value)), 1) != 0;
            }
        },
        &job, &at);
    if (!ok) {
        direct_.Disable(direct::Fn::StatSetInt);
        direct_.Disable(direct::Fn::StatSetFloat);
        Note("Criminal profile: setting a stat faulted; changes stay off until the game restarts");
    } else if (!job.done) {
        Note("Criminal profile: the game refused the value");
    }
}

void GameActions::SettleSpawned(const std::uint64_t* car, bool inFront) {
    // The game's spawn cheat puts a vehicle 2 m up in the air and its physics
    // may stay asleep there. It goes 5.8 m in front of the player (unless
    // the player is already in it), on the ground below, facing the player's
    // way, woken up and nudged down so it lands at once.
    Refs refs;
    if (!PlayerRef(refs)) return;
    if (inFront) {
        const std::uint64_t args[4] = {refs.me[0], refs.me[1], PackXy(0.0f, 5.8f), Bits(0.0f)};
        std::uint64_t to[4] = {};
        if (Native(native::kGetOffsetInWorldCoords, args, 4, to)) {
            float z = FloatOf(to[1]);
            alignas(16) std::uint64_t ground[2] = {}, normal[4] = {};
            const std::uint64_t probe[4] = {to[0], Bits(z + 3.0f), reinterpret_cast<std::uint64_t>(ground),
                                            reinterpret_cast<std::uint64_t>(normal)};
            std::uint64_t hit[4] = {};
            if (Native(native::kGetGroundZAndNormal, probe, 4, hit) && (hit[0] & 0xFF) != 0) {
                const float g = FloatOf(ground[0]);
                if (std::isfinite(g) && std::fabs(g - z) < 25.0f) z = g;
            }
            Place(car, to[0], Bits(z + 0.6f), false);
            std::uint64_t heading[4] = {};
            if (Native(native::kGetEntityHeading, refs.me, 2, heading)) {
                const std::uint64_t turn[3] = {car[0], car[1], heading[0] & 0xFFFFFFFFu};
                Native(native::kSetEntityHeading, turn, 3, nullptr);
            }
        }
    }
    const std::uint64_t onGround[5] = {car[0], car[1], 0, 0, 0};
    Native(native::kSetVehicleOnGroundProperly, onGround, 5, nullptr);
    const std::uint64_t unfreeze[3] = {car[0], car[1], 0};
    Native(native::kFreezeEntityPosition, unfreeze, 3, nullptr);
    const std::uint64_t down[4] = {car[0], car[1], PackXy(0.0f, 0.0f), Bits(-1.5f)};
    Native(native::kSetEntityVelocity, down, 4, nullptr);
}

bool GameActions::ShotByTiming() {
    struct Job {
        GameActions* self;
        bool shot;
    } job{this, false};
    std::uintptr_t at = 0;
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            const std::uint32_t id = g.PlayerId();
            if (id == 0 || !g.direct_.HasAll({direct::Fn::WeaponManager, direct::Fn::CurrentWeapon})) return;
            const std::uintptr_t manager = g.direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::WeaponManager)(id);
            if (!Heap(manager)) return;
            const std::uintptr_t weapon =
                g.direct_.As<std::uintptr_t (*)(std::uintptr_t, std::uint32_t)>(direct::Fn::CurrentWeapon)(manager + 0x1410, 0);
            std::uint32_t now = 0, next = 0;
            if (!Heap(weapon) || !Get(weapon + 0x30C, now) || !Get(weapon + 0x310, next)) {
                g.shotWeapon_ = 0;
                return;
            }
            // The same weapon as last update, whose next shot moved later: it fired.
            j->shot = weapon == g.shotWeapon_ && next != g.shotNext_ && next > now;
            g.shotWeapon_ = weapon;
            g.shotNext_ = next;
        },
        &job, &at);
    if (!ok) {
        direct_.Disable(direct::Fn::CurrentWeapon);
        Note("Shots: reading the weapon in hand faulted; it stays off until the game restarts");
    }
    return job.shot;
}

bool GameActions::AimedAtEntity(float hit[3]) {
    // The person or vehicle nearest the middle of the screen, within 1.5 m of
    // the camera's line and 150 m of it.
    direct::Camera camera;
    const std::uintptr_t me = Ped();
    if (me == 0 || !direct::ReadCamera(image_.base, camera)) return false;
    std::vector<std::uintptr_t> skip{me};
    if (const std::uintptr_t car = PlayerVehicle()) skip.push_back(car);
    float best = 1e9f;
    bool found = false;
    for (std::uint32_t pool : {direct::kPedPool, direct::kVehiclePool}) {
        for (const auto& e : direct::NearbyInPool(image_.base, pool, camera.at, 150.0f, skip, 64)) {
            const float d[3] = {e.at[0] - camera.at[0], e.at[1] - camera.at[1], e.at[2] - camera.at[2]};
            const float along = d[0] * camera.forward[0] + d[1] * camera.forward[1] + d[2] * camera.forward[2];
            if (along < 1.0f) continue;
            float off2 = 0.0f;
            for (int k = 0; k < 3; ++k) {
                const float o = d[k] - along * camera.forward[k];
                off2 += o * o;
            }
            const float reach = pool == direct::kVehiclePool ? 2.5f : 1.5f;
            if (off2 > reach * reach || along >= best) continue;
            best = along;
            for (int k = 0; k < 3; ++k) hit[k] = e.at[k];
            found = true;
        }
    }
    return found;
}

bool GameActions::Explode(const float at[3], int type) {
    if (!direct_.HasAll({direct::Fn::AddExplosion, direct::Fn::ExplosionPart})) {
        // The place, the kind, damage x1, heard, seen, a little camera shake.
        const std::uint64_t args[7] = {PackXy(at[0], at[1]), Bits(at[2]), static_cast<std::uint64_t>(type), Bits(1.0f), 1, 0,
                                       Bits(0.5f)};
        return Native(native::kAddExplosion, args, 7, nullptr);
    }
    struct Job {
        GameActions* self;
        float at[3];
        int type;
    } job{this, {at[0], at[1], at[2]}, type};
    std::uintptr_t fault = 0;
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            // The game's explosion description, filled as its own callers do.
            alignas(16) std::uint8_t args[0x160] = {};
            const auto put32 = [&](std::size_t at, std::uint32_t v) { std::memcpy(args + at, &v, 4); };
            const auto putF = [&](std::size_t at, float v) { std::memcpy(args + at, &v, 4); };
            const auto put64 = [&](std::size_t at, std::uint64_t v) { std::memcpy(args + at, &v, 8); };
            put32(0x00, static_cast<std::uint32_t>(j->type));
            putF(0x10, j->at[0]);
            putF(0x14, j->at[1]);
            putF(0x18, j->at[2]);
            putF(0x3C, 1.0f);
            putF(0x40, 0.75f);
            put32(0x48, 0xFFFFFFFFu);
            put32(0x4C, 0xFFFFFFFFu);
            put64(0x50, 0x0000000100000000ull);
            putF(0x68, 1.0f);  // the normal: straight up
            put64(0x84, 0xFFFFFFFFull);
            g.direct_.As<void (*)(std::uint8_t*)>(direct::Fn::ExplosionPart)(args + 0x90);
            put32(0xA8, 0xFFFCFFFFu);
            put32(0xB0, 0);
            for (std::size_t at = 0xB4; at <= 0xC0; at += 4) put32(at, 0xFFFFFFFFu);
            put32(0xC4, 8);
            putF(0x10C, 1.0f);
            putF(0x110, 1.0f);
            putF(0x114, 1.0f);
            put64(0x120, 0);
            args[0x128] = 0xFF;
            put32(0x13C, 0xFFFFFFFFu);
            g.direct_.As<std::uint8_t (*)(std::uint8_t*, std::uintptr_t, std::uint8_t)>(direct::Fn::AddExplosion)(args, 0, 0);
        },
        &job, &fault);
    if (!ok) {
        direct_.Disable(direct::Fn::AddExplosion);
        Note("Shots: the game's explosion faulted; ADD_EXPLOSION is used instead");
    }
    return ok;
}


// ---------- Relationship, dirt, boarding, size and the sea (menyoo-dx12's findings) ----------

void GameActions::SetRelationship(int level, bool keep, bool on) {
    std::uintptr_t manager = 0;
    if (!Get(image_.base + direct::kRelationship, manager) || !Heap(manager)) return;
    if (keep && !on) {
        Put<std::uint8_t>(manager + 0x191, 0);  // no longer held
        return;
    }
    const auto call = [&](direct::Fn fn, auto... args) {
        if (direct_.Has(fn)) direct_.As<void (*)(decltype(args)...)>(fn)(args...);
    };
    level = std::clamp(level, 0, static_cast<int>(relation::kLevels) - 1);
    const int tier = level - 1;
    if (keep) {
        // Held: set again only when it moved off (or was broken off / made up).
        std::uint8_t broken = 0;
        Get(manager + 0x190, broken);
        const int now = direct_.Has(direct::Fn::RelGetTier) ? direct_.As<std::int32_t (*)()>(direct::Fn::RelGetTier)() : -2;
        const bool at = level == relation::kBroken ? broken != 0 : broken == 0 && now == tier;
        if (at) {
            Put<std::uint8_t>(manager + 0x191, 1);
            return;
        }
    }
    Put<std::uint8_t>(manager + 0x191, 0);
    if (level == relation::kBroken) {
        if (direct_.Has(direct::Fn::RelFrosty)) {
            call(direct::Fn::RelFrosty);
        } else {
            Put<std::uint8_t>(manager + 0x190, 1);
        }
    } else {
        Put<std::uint8_t>(manager + 0x190, 0);
        call(direct::Fn::RelMinFloor, std::int32_t{0});
        call(direct::Fn::RelMaxCap, std::int32_t{100});
        int t[3] = {25, 50, 75};
        if (direct_.Has(direct::Fn::RelThreshold)) {
            const auto threshold = direct_.As<std::int32_t (*)(std::uint32_t)>(direct::Fn::RelThreshold);
            t[0] = threshold(relation::kThreshold1);
            t[1] = threshold(relation::kThreshold2);
            t[2] = threshold(relation::kThreshold3);
        }
        const int score = relation::Score(tier, t[0], t[1], t[2]);
        call(direct::Fn::RelSetTier, std::int32_t{tier});
        call(direct::Fn::RelSetScore, std::int32_t{score}, std::uint32_t{0});
        if (!keep) Note("Relationship: tier and score set", tier, score);
    }
    if (keep) {
        if (direct_.Has(direct::Fn::RelFreeze)) {
            call(direct::Fn::RelFreeze);
        } else {
            Put<std::uint8_t>(manager + 0x191, 1);
        }
    }
}

bool GameActions::SetDirt(float dirt) {
    const std::uintptr_t car = PlayerVehicle();
    std::uint32_t id = 0;
    if (car == 0 || !Get(car + direct::kEntityId, id) || !direct_.HasAll({direct::Fn::VehicleDirt, direct::Fn::SetDirt})) {
        return false;
    }
    const std::uintptr_t dirtPart = direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::VehicleDirt)(id);
    if (!Heap(dirtPart)) return false;
    direct_.As<void (*)(std::uintptr_t, float, std::uint32_t, std::uint32_t, std::uint8_t, std::uint64_t)>(direct::Fn::SetDirt)(
        dirtPart, std::clamp(dirt, 0.0f, 1.0f), 2, 0, 1, 0);
    return true;
}

bool GameActions::Board(std::uintptr_t vehicle) {
    const std::uintptr_t ped = Ped();
    std::uint32_t id = 0;
    if (ped == 0 || !Heap(vehicle) || !Get(vehicle + direct::kEntityId, id)) return false;
    std::uint64_t ref[2] = {};
    const bool handle = HandleOf(vehicle, ref);
    alignas(16) std::uint64_t car[2] = {ref[0], ref[1]};
    // Unlocked first, so a locked car takes the player too.
    if (handle && direct_.Has(direct::Fn::VehicleLock)) {
        direct_.As<void (*)(const std::uint64_t*, std::uint32_t)>(direct::Fn::VehicleLock)(car, 0);
    }
    std::int32_t seat = 0;
    const std::uintptr_t seats = direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::VehicleSeats)(id);
    std::int8_t driver = 0;
    if (Heap(seats) && Get(seats + 0x40, driver) && driver >= 0 && driver <= 16) seat = driver;
    direct_.As<void (*)(std::uintptr_t, std::uintptr_t, std::uint8_t, std::int32_t)>(direct::Fn::PedIntoVehicle)(ped, vehicle, 0, seat);
    if (handle && direct_.Has(direct::Fn::EngineOn)) {
        direct_.As<void (*)(const std::uint64_t*, std::uint8_t)>(direct::Fn::EngineOn)(car, 1);
    }
    return true;
}

// The stars, the bounty and the police's interest, all gone: the game's own
// clear, the "has a bounty" flag, the wanted level, the lowest it may go and
// the level the HUD shows (the stars can stay on screen after the wanted
// level alone is set to 0).
void GameActions::ClearHeat(std::uintptr_t ped) {
    const std::uintptr_t base = image_.base;
    if (direct_.Has(direct::Fn::ClearBounty)) direct_.As<void (*)()>(direct::Fn::ClearBounty)();
    if (ped == 0) return;
    SetPedFlag(ped, 5, false);  // has a bounty
    if (direct_.Has(direct::Fn::SetWantedLevel)) {
        direct_.As<void (*)(std::uintptr_t, std::int32_t, std::uint8_t, std::uint8_t, std::uint8_t)>(direct::Fn::SetWantedLevel)(
            ped, 0, 1, 1, 1);
    }
    const std::uint32_t id = PlayerId();
    if (id != 0 && direct_.Has(direct::Fn::PedNetPlayer)) {
        const std::uintptr_t player =
            direct_.As<std::uintptr_t (*)(std::uint32_t, std::uint8_t, std::uint8_t)>(direct::Fn::PedNetPlayer)(id, 0, 0);
        if (Heap(player)) Put<std::uint32_t>(player + 0xB224, 0);  // the lowest the wanted level may go
    }
    if (id != 0 && direct_.Has(direct::Fn::WantedComponent)) {
        const std::uintptr_t wanted = direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::WantedComponent)(id);
        if (Heap(wanted)) Put<std::int32_t>(wanted + 0x5F2C, 0);
    }
    Put<std::uint32_t>(base + direct::kMaxWantedLevel, 5);
}

// The level the HUD's stars show (what Six stars writes), -1 when unknown.
int GameActions::HeatLevel() {
    const std::uint32_t id = PlayerId();
    if (id == 0 || !direct_.Has(direct::Fn::WantedComponent)) return -1;
    const std::uintptr_t wanted = direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::WantedComponent)(id);
    std::int32_t level = 0;
    if (!Heap(wanted) || !Get(wanted + 0x5F2C, level)) return -1;
    return level;
}

void GameActions::ScalePlayer(float scale) {
    // The player's axes, each scaled, set through its matrix setter (virtual +0x170).
    const std::uintptr_t ped = Ped();
    std::uintptr_t vtable = 0, setter = 0;
    if (ped == 0 || !Get(ped, vtable) || !Heap(vtable) || !Get(vtable + 0x170, setter) || setter <= image_.base) return;
    struct alignas(16) Matrix {
        float axes[3][4];
        std::uint32_t at[4];
    } matrix{};
    if (ReadMemory(ped + direct::kEntityRight, matrix.axes, sizeof(matrix.axes)) != sizeof(matrix.axes) ||
        ReadMemory(ped + direct::kEntityPosition, matrix.at, sizeof(matrix.at)) != sizeof(matrix.at)) {
        return;
    }
    scale = std::clamp(scale, 0.35f, 3.0f);
    for (auto& axis : matrix.axes) {
        const float length = std::sqrt(axis[0] * axis[0] + axis[1] * axis[1] + axis[2] * axis[2]);
        if (!(length > 0.001f) || !std::isfinite(length)) return;
        for (int i = 0; i < 3; ++i) axis[i] = axis[i] / length * scale;
        axis[3] = 0.0f;
    }
    reinterpret_cast<void (*)(std::uintptr_t, const void*, std::uint8_t, std::uint8_t, std::uint8_t)>(setter)(ped, &matrix, 1, 1, 1);
    // Once per size asked: what the ped's matrix holds after the setter (Size showed no change in Vodka, 2026-12-12).
    static float logged = 1.0f;
    if (scale != logged) {
        logged = scale;
        float right[3] = {};
        if (ReadMemory(ped + direct::kEntityRight, right, sizeof(right)) == sizeof(right)) {
            const float kept = std::sqrt(right[0] * right[0] + right[1] * right[1] + right[2] * right[2]);
            Note("Size: asked, then the matrix's scale (x100)", static_cast<long long>(scale * 100.0f),
                 static_cast<long long>(kept * 100.0f));
        }
    }
}

void GameActions::SetSeaLevel(float offset) {
    // The water's quads (0x2C bytes, their height at +0x18) and its culling
    // grid (60 x 68 cells of 12 bytes at +0x138: lowest, highest, quad count),
    // moved up or down from their heights as first read.
    const std::uintptr_t base = image_.base;
    std::uintptr_t manager = 0, quads = 0;
    std::uint16_t count = 0;
    std::uint8_t loaded = 0;
    if (!Get(base + direct::kWaterManager, manager) || !Heap(manager) || !Get(manager + 0x130, loaded) || loaded == 0 ||
        !Get(manager, quads) || !Heap(quads) || !Get(manager + 8, count) || count == 0 || count > 0x1C40) {
        return Note("Sea level: the water isn't loaded yet");
    }
    constexpr std::size_t kQuad = 0x2C, kCells = 60 * 68, kCell = 0x0C;
    if (quads != waterQuads_ || count != waterCount_) {
        std::vector<std::uint8_t> raw(static_cast<std::size_t>(count) * kQuad);
        std::vector<std::uint8_t> grid(kCells * kCell);
        if (ReadMemory(quads, raw.data(), raw.size()) != raw.size()) return;
        const bool gridOk = ReadMemory(manager + 0x138, grid.data(), grid.size()) == grid.size();
        waterZ_.clear();
        waterCells_.clear();
        for (std::size_t i = 0; i < count; ++i) {
            float z = 0.0f;
            std::memcpy(&z, raw.data() + i * kQuad + 0x18, sizeof(z));
            if (std::isfinite(z)) waterZ_.emplace_back(quads + i * kQuad + 0x18, z);
        }
        for (std::size_t c = 0; gridOk && c < kCells; ++c) {
            float low = 0.0f, high = 0.0f;
            std::int16_t inside = 0;
            std::memcpy(&low, grid.data() + c * kCell, 4);
            std::memcpy(&high, grid.data() + c * kCell + 4, 4);
            std::memcpy(&inside, grid.data() + c * kCell + 8, 2);
            if (inside > 0 && std::isfinite(low) && std::isfinite(high)) {
                waterCells_.push_back({manager + 0x138 + c * kCell, low, high});
            }
        }
        waterQuads_ = quads;
        waterCount_ = count;
    }
    offset = std::clamp(offset, -50.0f, 120.0f);
    for (const auto& z : waterZ_) *reinterpret_cast<float*>(z.first) = z.second + offset;
    for (const auto& cell : waterCells_) {
        reinterpret_cast<float*>(cell.at)[0] = cell.low + offset;
        reinterpret_cast<float*>(cell.at)[1] = cell.high + offset;
    }
    Put<std::uint8_t>(manager + 0xC150, 0);       // the quads sent to the screen again
    Put<float>(base + direct::kWaterOffset, 0.0f);  // no second offset on top
    Note("Sea level: moved (m)", static_cast<long long>(offset));
}

}  // namespace vicex::gta6
