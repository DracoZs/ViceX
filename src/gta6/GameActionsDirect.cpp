// The game's own functions, called directly on its thread (GameDirect.h):
// weapons, the wanted level's extras, the vehicle's fuel and neon, the night
// and thermal vision, the stats of the criminal profile, and setting a
// spawned vehicle down. What each function takes comes from menyoo-dx12's
// findings for build 1.0.2.1; every one was checked by its first bytes at
// start, and a fault inside one turns that one off and is logged.
#include <windows.h>
#include <intrin.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>

#include "gta6/GameActions.h"

#include "gta6/ClearSpot.h"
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
    // Hashed once: the stats scan asks this for every stat the game keeps.
    static const auto hashes = [] {
        std::array<std::uint32_t, sizeof(kCrimeStats) / sizeof(kCrimeStats[0])> out{};
        for (std::size_t i = 0; i < out.size(); ++i) out[i] = Joaat(kCrimeStats[i]);
        return out;
    }();
    static const std::uint32_t criminal = Joaat("Criminal");
    for (const std::uint32_t hash : hashes) {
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
        if (person_.what == kMakeObject) Note("Object: the game couldn't make one now");
        if (person_.what == kMakePlay || person_.what == kMakeModel) Note("Person: nobody came, try again somewhere else");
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

// The weapon's ammo record (the method of Kerosene's research/ammo notes for
// 1.0.2.1, with ViceX's own way to the weapons): [weapon+0x11A8]+0x10 holds
// the total (magazine and spare: the HUD's two numbers added), -4 the
// magazine and -0xC the magazine's size, the same as the weapon's +0x11A0.
// The natives can't empty a weapon (SET_AMMO_IN_CLIP faults; the others are
// ignored), so Remove all ammo writes the record.
std::uintptr_t GameActions::AmmoRecord(std::uintptr_t weapon) {
    std::uintptr_t p = 0;
    std::int32_t size = 0, recordSize = 0, magazine = 0, total = 0;
    if (!Get(weapon + 0x11A8, p) || !Heap(p)) return 0;
    const std::uintptr_t record = p + 0x10;
    if (!Get(weapon + 0x11A0, size) || size <= 0 || size > 2000 || !Get(record - 0xC, recordSize) || recordSize != size ||
        !Get(record - 4, magazine) || !Get(record, total) || magazine < 0 || magazine > size || total < magazine ||
        total > 100000) {
        return 0;
    }
    return record;
}

// ---------- The police's records of a heat ----------
// The method of Kerosene 0.11 (Gamen0ut's research, its research/heat notes,
// 1.0.2.1); ViceX's code is its own. No native ends a heat; the game keeps it
// in police records with no fixed address, 16-byte aligned, below 8 GB:
//   +0x00 1 and a small count (either order)   +0x10..+0x3B appearance and clothing seen
//   +0x70 the vehicle model seen, a hash after it   +0xC0 a count, then a second one up to it
//   +0xD0 the heat tier (one of six hashes), 0x6B1418B5 after it
// Tier 0 in every record: "Heat cleared". A part of the description at 0: its icon goes.
namespace {
constexpr std::uint32_t kHeatTiers[6] = {0xDCE6E966, 0xB846A9F9, 0x79899614, 0x622EEB4E, 0x5D81EFFB, 0x9326A70C};
constexpr std::uint32_t kHeatTag = 0x6B1418B5;

bool SwapDword(std::uintptr_t at, std::uint32_t before, std::uint32_t after) {
    __try {
        return InterlockedCompareExchange(reinterpret_cast<volatile LONG*>(at), static_cast<LONG>(after),
                                          static_cast<LONG>(before)) == static_cast<LONG>(before);
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

bool PoliceRecord(std::uintptr_t r) {
    std::uint32_t head[2] = {}, pair[2] = {}, tier[2] = {};
    if (ReadMemory(r, head, 8) != 8 || ReadMemory(r + 0xC0, pair, 8) != 8 || ReadMemory(r + 0xD0, tier, 8) != 8) return false;
    const auto small = [](std::uint32_t v) { return v >= 1 && v <= 255; };
    const bool headOk = (head[0] == 1 && small(head[1])) || (head[1] == 1 && small(head[0]));
    const bool pairOk = small(pair[0]) && pair[1] >= 1 && pair[1] <= pair[0];
    return headOk && pairOk && tier[1] == kHeatTag &&
           std::find(std::begin(kHeatTiers), std::end(kHeatTiers), tier[0]) != std::end(kHeatTiers);
}
}  // namespace

void GameActions::ClearPoliceRecords(int what) {
    if (heatThread_ != nullptr) {
        if (WaitForSingleObject(heatThread_, 0) != WAIT_OBJECT_0) return Note("Police records: already looking");
        CloseHandle(heatThread_);
        heatThread_ = nullptr;
    }
    heatAsk_ = what;
    heatThread_ = CreateThread(nullptr, 0, &GameActions::HeatThread, this, 0, nullptr);
}

DWORD WINAPI GameActions::HeatThread(void* self) {
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_LOWEST);
    auto* g = static_cast<GameActions*>(self);
    g->RunPoliceRecords(g->heatAsk_.load());
    return 0;
}

void GameActions::RunPoliceRecords(int what) {
    const char* name = what == 1 ? "Clear heat: " : "Clear identification: ";
    std::vector<std::uintptr_t> records;
    std::vector<std::uint8_t> chunk(0x10000);
    const ULONGLONG started = GetTickCount64();
    std::size_t sinceRest = 0;
    for (std::uintptr_t at = 0x10000; at < 0x200000000ull && records.size() < 32 && !stopping_.load();) {
        MEMORY_BASIC_INFORMATION m{};
        if (VirtualQuery(reinterpret_cast<const void*>(at), &m, sizeof(m)) == 0) break;
        const auto start = reinterpret_cast<std::uintptr_t>(m.BaseAddress);
        const std::uintptr_t end = std::min<std::uintptr_t>(start + m.RegionSize, 0x200000000ull);
        if (end <= at) break;
        if (m.State == MEM_COMMIT && m.Type == MEM_PRIVATE && m.Protect == PAGE_READWRITE) {
            for (std::uintptr_t p = at; p < end && records.size() < 32 && !stopping_.load(); p += chunk.size()) {
                const std::size_t want = static_cast<std::size_t>(std::min<std::uintptr_t>(chunk.size(), end - p));
                SIZE_T got = 0;
                if (!ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(p), chunk.data(), want, &got)) continue;
                // The tier is 16-byte aligned too (the record is, and 0xD0 is a multiple of 16).
                for (std::size_t i = (16 - (p & 15)) & 15; i + 8 <= got; i += 16) {
                    std::uint32_t tag = 0;
                    std::memcpy(&tag, chunk.data() + i + 4, 4);
                    if (tag != kHeatTag) continue;
                    const std::uintptr_t record = p + i - 0xD0;
                    if (PoliceRecord(record) && std::find(records.begin(), records.end(), record) == records.end()) {
                        records.push_back(record);
                    }
                }
                // A rest every 16 MB: the game's threads come first.
                if ((sinceRest += got) >= 0x1000000) {
                    sinceRest = 0;
                    Sleep(1);
                }
            }
        }
        at = end;
    }
    if (stopping_.load()) return;
    int changed = 0;
    for (std::uintptr_t record : records) {
        // Checked again before each write, and each write is a swap of the
        // value read: memory the game has since reused is never written.
        if (!PoliceRecord(record)) continue;
        if (what == 1) {
            std::uint32_t tier = 0;
            if (ReadMemory(record + 0xD0, &tier, 4) == 4 && SwapDword(record + 0xD0, tier, 0)) ++changed;
            continue;
        }
        bool any = false;
        for (const auto& [from, to] : {std::pair<std::uintptr_t, std::uintptr_t>{0x10, 0x3C}, {0x70, 0x78}}) {
            for (std::uintptr_t off = from; off < to; off += 4) {
                std::uint32_t v = 0;
                if (ReadMemory(record + off, &v, 4) == 4 && v != 0 && PoliceRecord(record) && SwapDword(record + off, v, 0)) any = true;
            }
        }
        if (any) ++changed;
    }
    Note((std::string(name) + "police records searched (ms)").c_str(), static_cast<long long>(GetTickCount64() - started));
    if (records.empty()) return Note(what == 1 ? "Clear heat: no heat found" : "Clear identification: no heat found");
    Note((std::string(name) + "records changed").c_str(), changed);
    Note(what == 1 ? "Clear heat: done" : "Clear identification: done");
}

// ---------- No spread, No recoil ----------
// The method of Kerosene 0.13 (Gamen0ut's research, its research/weapons
// notes, 1.0.2.1); ViceX's own code. The weapon in your hands (the game's
// current-weapon function, as the camera finds it): its definition at +0x28,
// the stats block [[def+0x28]+0x68]: +0x24 how far each bullet strays,
// +0x50 how wide the circle grows while firing; both to 0. Its recoil:
// [weapon+0xBB0] holds the recoil states (pointers from +0x10, how many at
// +0x28); a state's [+0] is its pattern: entries at [+0x30] (how many,
// word [+0x38]), 0x18 bytes each, a list of range boxes at [+8] (how many,
// word [+0x10]); a box's ranges at +0x10..+0x2F go to 0. Kerosene checks
// a box by its class's address in 1.0.2.1; ViceX takes a box only when its
// class is the pattern's clamp box's ([pattern+8]) and lies in the game's
// image, and checks each float is a sane range first.
namespace {
// A weapon's stats: each bullet's spread, the most the crosshair opens, what a
// shot opens it, how fast it closes (Kerosene's notes). +0x68 stays as it is.
constexpr std::uint32_t kAccuracyAt[4] = {0x24, 0x50, 0x5C, 0x58};
}  // namespace

void GameActions::StepGunplay(unsigned long long frame) {
    const bool spread = noSpread_.load() || AccuracyChanged(), recoil = noRecoil_.load();
    if (!spread && !spreadKept_.empty()) GunplayBack(true, false);
    if (!recoil && !recoilKept_.empty()) GunplayBack(false, true);
    if ((!spread && !recoil) || frame % 15 != 0 || !CanGunplay()) return;
    const std::uint32_t id = PlayerId();
    if (id == 0) return;
    const std::uintptr_t manager = direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::WeaponManager)(id);
    if (!Heap(manager)) return;
    const std::uintptr_t weapon = direct_.As<std::uintptr_t (*)(std::uintptr_t, std::uint32_t)>(direct::Fn::CurrentWeapon)(manager + 0x1410, 0);
    if (!Heap(weapon)) return;
    const auto sane = [](float v, float most) { return std::isfinite(v) && v >= 0.0f && v <= most; };
    if (spread) {
        std::uintptr_t def = 0, data = 0, stats = 0;
        std::uint32_t hash = 0;
        std::array<float, 4> was{};  // each bullet's, the most the crosshair opens, what a shot opens it, how fast it closes
        bool known = Get(weapon + 0x28, def) && Heap(def) && Get(def + 0x20, hash) && hash != 0 && Get(def + 0x28, data) &&
                     Heap(data) && Get(data + 0x68, stats) && Heap(stats);
        for (std::size_t i = 0; i < was.size() && known; ++i) known = Get(stats + kAccuracyAt[i], was[i]);
        if (known) {
            auto kept = std::find_if(spreadKept_.begin(), spreadKept_.end(), [&](const auto& k) { return k.first == stats; });
            if (kept == spreadKept_.end() && sane(was[0], 50.0f) && sane(was[1], 20.0f) && sane(was[2], 1000.0f) &&
                sane(was[3], 1000.0f) && spreadKept_.size() < 64) {
                spreadKept_.push_back({stats, was});
                kept = spreadKept_.end() - 1;
                Note("Spread: a weapon's own kept (the game's spread x100)", static_cast<long long>(was[0] * 100.0f));
            }
            for (std::size_t i = 0; i < was.size() && kept != spreadKept_.end(); ++i) {
                const bool none = noSpread_.load() && i < 2;
                const float to = none ? 0.0f : kept->second[i] * static_cast<float>(accuracy_[i].load()) / 100.0f;
                if (was[i] != to) Put<float>(stats + kAccuracyAt[i], to);
            }
        }
    }
    if (recoil) {
        std::uintptr_t holder = 0;
        std::uint32_t count = 0;
        if (!Get(weapon + 0xBB0, holder) || !Heap(holder) || !Get(holder + 0x28, count)) return;
        const auto inImage = [&](std::uintptr_t p) { return p >= image_.base && p < image_.base + image_.size; };
        int boxes = 0;
        for (std::uint32_t k = 0; k < count && k < 8; ++k) {
            std::uintptr_t state = 0, pattern = 0, clamp = 0, kind = 0, entries = 0;
            std::uint16_t n = 0;
            if (!Get(holder + 0x10 + k * 8, state) || !Heap(state) || !Get(state, pattern) || !Heap(pattern) ||
                !Get(pattern + 8, clamp) || !Heap(clamp) || !Get(clamp, kind) || !inImage(kind) || !Get(pattern + 0x30, entries) ||
                !Heap(entries) || !Get(pattern + 0x38, n)) {
                continue;
            }
            for (std::uint16_t i = 0; i < n && i < 16; ++i) {
                std::uintptr_t list = 0;
                std::uint16_t m = 0;
                if (!Get(entries + i * 0x18 + 8, list) || !Heap(list) || !Get(entries + i * 0x18 + 0x10, m)) continue;
                for (std::uint16_t j = 0; j < m && j < 16; ++j) {
                    std::uintptr_t box = 0, boxKind = 0;
                    if (!Get(list + j * 8, box) || !Heap(box) || box == clamp || !Get(box, boxKind) || boxKind != kind) continue;
                    if (std::any_of(recoilKept_.begin(), recoilKept_.end(), [&](const auto& r) { return r.first == box; })) continue;
                    std::array<float, 8> range{};
                    if (ReadMemory(box + 0x10, range.data(), sizeof(range)) != sizeof(range)) continue;
                    if (!std::all_of(range.begin(), range.end(), [](float v) { return std::isfinite(v) && std::fabs(v) <= 1000.0f; })) continue;
                    const std::array<float, 8> zero{};
                    if (recoilKept_.size() < 256 && WriteMemory(box + 0x10, zero.data(), sizeof(zero))) {
                        recoilKept_.push_back({box, range});
                        ++boxes;
                    }
                }
            }
        }
        if (boxes > 0) Note("No recoil: a weapon's recoil boxes off", boxes);
    }
}

void GameActions::GunplayBack(bool spread, bool recoil) {
    if (spread) {
        for (const auto& [stats, was] : spreadKept_) {
            for (std::size_t i = 0; i < was.size(); ++i) Put<float>(stats + kAccuracyAt[i], was[i]);
        }
        spreadKept_.clear();
    }
    if (recoil) {
        for (const auto& [box, was] : recoilKept_) WriteMemory(box + 0x10, was.data(), sizeof(was));
        recoilKept_.clear();
    }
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

// Set cash's way down: the wallet's own item, and only when the game then
// counts what was asked for.
bool GameActions::LowerCash(std::int64_t from, std::int64_t to) {
    if (to < 1 || to >= from) return false;
    const auto read = [](std::uintptr_t at, void* out, std::size_t size) { return at >= 0x10000 && ReadMemory(at, out, size) == size; };
    const std::uintptr_t item = wallet::FindCash(read, PlayerInventory(), from);
    if (item == 0 || (item & 7) != 0) return false;
    struct Job {
        std::int64_t* at;
        std::int64_t from, to;
        std::int64_t (*balance)();
        bool done;
    } job{reinterpret_cast<std::int64_t*>(item + wallet::kBalanceAt), from, to,
          direct_.As<std::int64_t (*)()>(direct::Fn::CashBalance), false};
    std::uintptr_t fault = 0;
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            *j->at = j->to;
            j->done = j->balance() == j->to;
            if (!j->done) *j->at = j->from;  // not the one the game counts: as it was
        },
        &job, &fault);
    return ok && job.done;
}

std::int64_t GameActions::PayIn(std::uintptr_t wallet, std::uint32_t item, std::int64_t amount, std::uintptr_t def,
                               std::uint32_t& count, Into* into) {
    using direct::Fn;
    constexpr std::uint32_t kReason = 0xBC9403C8;
    count = 0;
    std::uint32_t none = 0;
    if (!Get(image_.base + direct::kNoTransaction, none)) return -1;
    std::uintptr_t batch = direct_.As<std::uintptr_t (*)(std::uintptr_t, std::uint32_t, std::uint8_t, std::uint8_t)>(
        Fn::InvCreateBatch)(wallet, kReason, 0, 0);
    if (!Heap(batch)) return -2;
    // The parts: {u32 room, u32 count, entries of 0x38}; four fit here, more
    // and the game moves them to its own memory.
    struct alignas(16) Parts {
        std::uint32_t room = 4, count = 0;
        std::uint8_t* at = nullptr;
        alignas(16) std::uint8_t inline_[4 * 0x38 + 0x10] = {};
    } parts;
    parts.at = parts.inline_;
    const bool split = direct_.As<std::uint8_t (*)(std::uintptr_t, std::uint32_t, std::int64_t, Parts*, std::uintptr_t,
                                                   std::uint64_t)>(Fn::MoneySplit)(wallet, item, amount, &parts, def, 0) != 0;
    count = split ? parts.count : 0;
    std::int64_t paid = 0;
    for (std::uint32_t i = 0; split && parts.at != nullptr && i < parts.count && i < 64; ++i) {
        std::uint8_t* part = parts.at + static_cast<std::size_t>(i) * 0x38;
        std::uint64_t a = 0, b = 0;
        std::int64_t share = 0;
        std::uint32_t pieces = 0;
        std::memcpy(&a, part, 8);
        std::memcpy(&b, part + 8, 8);
        std::memcpy(&share, part + 0x20, 8);
        std::memcpy(&pieces, part + 0x30, 4);
        if (def == 0) share = amount;  // an item: all of it in the first slot that takes it
        if (into != nullptr) {
            // The owner's id, the words of each half the other way round.
            const std::array<std::uint64_t, 2> owner{a >> 32 | a << 32, b >> 32 | b << 32};
            if (pieces != into->slot || std::find(into->owners.begin(), into->owners.end(), owner) == into->owners.end()) continue;
            std::int64_t room = 0;
            std::memcpy(&room, part + 0x20, 8);
            if (into->owner[0] == 0 || room > 0) into->owner = owner;
            into->full = room <= 0;
            if (room <= 0) continue;
        }
        if (pieces == 0 || a == 0 || b == 0 || share <= 0) continue;
        alignas(16) std::uint8_t request[0x200] = {};
        alignas(16) std::uint8_t data[16] = {};
        ReadMemory(image_.base + 0xABB6900, data, sizeof(data));
        direct_.As<void (*)(std::uint8_t*, std::uint32_t, std::int64_t, std::uint8_t*, std::uint32_t, std::uint8_t, std::uint32_t,
                            std::uint8_t*, std::uint64_t, std::uint8_t)>(Fn::TxRequestInit)(request, item, share, part, pieces, 0,
                                                                                         kReason, data, 0, 1);
        direct_.As<void (*)(std::uintptr_t, std::uint8_t*, std::uint64_t)>(Fn::TxAddRequest)(batch, request, 0);
        direct_.As<void (*)(std::uint8_t*)>(Fn::TxRequestFree)(request);
        paid += share;
        if (def == 0) break;
    }
    std::uint32_t items = 0, done = none;
    Get(batch + 0x16C, items);
    if (items != 0) {
        direct_.As<void (*)(std::uintptr_t, std::uint32_t*, std::uintptr_t*)>(Fn::InvSubmitBatch)(wallet, &done, &batch);
    } else {
        // Nothing in it: the batch closed the game's way (its own destructor).
        std::uintptr_t vtable = 0, destroy = 0;
        if (Get(batch, vtable) && Heap(vtable) && Get(vtable + 0x18, destroy) && destroy > image_.base) {
            reinterpret_cast<void (*)(std::uintptr_t, std::uint32_t)>(destroy)(batch, 1);
        }
    }
    if (parts.at != nullptr && parts.at != parts.inline_) direct_.As<void (*)(void*)>(Fn::GameFree)(parts.at);
    if (done != none) return paid;
    return paid == 0 ? 0 : -1;
}

bool GameActions::ReadWeapons() {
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
    if (weaponCatalog_.empty() && Get(image_.base + direct::kItemInfoBase, items) && Heap(items)) {
        for (std::uint32_t tableAt : {direct::kWeaponInfoTable, direct::kItemInfoTable}) {
            std::uintptr_t table = 0, offsets = 0;
            std::uint32_t count = 0;
            if (!Get(image_.base + tableAt, table) || !Heap(table) || !Get(table + 0x14, count) ||
                !Get(table + 0x18, offsets) || !Heap(offsets) || count == 0 || count >= 32768) {
                continue;
            }
            for (std::uint32_t i = 0; i < count && weaponCatalog_.size() < 320; ++i) {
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
                const bool known = std::any_of(weaponCatalog_.begin(), weaponCatalog_.end(),
                                               [hash](const auto& w) { return w.first == hash; });
                if (!known) weaponCatalog_.emplace_back(hash, takesAmmo);
            }
        }
    }
    return !weaponCatalog_.empty();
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
                    if (!g.ReadWeapons()) return g.Note("Give all weapons: the game's weapon table wasn't found");
                    // Given a few each update (StepWeapons), as menyoo-dx12 does:
                    // the game takes them as inventory transactions.
                    g.weaponQueue_ = g.weaponCatalog_;
                    g.weaponAt_ = 0;
                    g.weaponsGiven_ = g.weaponsMelee_ = g.weaponsBatched_ = 0;
                    g.weaponToHold_ = 0;
                    g.weaponsPicked_ = false;
                    g.Note("Give all weapons: weapons found in the game's tables",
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
                    // A weapon Remove all ammo emptied: the natives and the inventory don't
                    // fill it again (Kerosene saw the same), so its record gets back what it held.
                    for (std::uintptr_t weapon : weapons) {
                        const std::uintptr_t record = g.AmmoRecord(weapon);
                        const auto it = std::find_if(g.emptied_.begin(), g.emptied_.end(),
                                                     [&](const auto& e) { return e.first == record; });
                        if (record == 0 || it == g.emptied_.end()) continue;
                        std::int32_t size = 0, magazine = 0, total = 0;
                        Get(weapon + 0x11A0, size);
                        Get(record - 4, magazine);
                        Get(record, total);
                        const std::int32_t back = std::max({total, it->second, size});
                        Put<std::int32_t>(record, back);
                        Put<std::int32_t>(record - 4, std::min(size, back));
                        g.emptied_.erase(it);
                        ++filled;
                    }
                    return g.Note("Refill ammo: weapons refilled", filled);
                }
                case DirectOp::RemoveAmmo: {
                    int emptied = 0;
                    for (std::uintptr_t weapon : g.CarriedWeapons()) {
                        const std::uintptr_t record = g.AmmoRecord(weapon);
                        std::int32_t total = 0;
                        if (record == 0 || !Get(record, total)) continue;
                        const auto it = std::find_if(g.emptied_.begin(), g.emptied_.end(),
                                                     [&](const auto& e) { return e.first == record; });
                        if (it == g.emptied_.end()) {
                            g.emptied_.push_back({record, total});
                        } else if (total > 0) {
                            it->second = total;
                        }
                        // Both: with only the magazine at 0 the spare reloads it.
                        Put<std::int32_t>(record - 4, 0);
                        Put<std::int32_t>(record, 0);
                        ++emptied;
                    }
                    if (g.emptied_.size() > 64) g.emptied_.erase(g.emptied_.begin(), g.emptied_.end() - 64);
                    g.Note("Remove all ammo: weapons emptied", emptied);
                    return g.Note(emptied > 0 ? "Remove all ammo: done" : "Remove all ammo: no weapon to empty");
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
                    static const char* const kDone[] = {"Mission: stage skipped", "Mission: stage restarted",
                                                        "Mission: restarted", "Mission: quit"};
                    const int which = static_cast<int>(j->word & 7);
                    const int sent = g.MissionEvent(which == 4 ? 0 : which);
                    if (sent < 0) return g.Note("Mission: no mission is running");
                    if (sent == 0) return g.Note("Mission: the game didn't take it");
                    if (which != 4) return g.Note(kDone[which]);
                    // Skip mission: the game's own stage skip again, once the next
                    // stage has had time to start, until the mission is over.
                    g.missionSkip_ = {1, 0, GetTickCount64() + kMissionSkipEveryMs};
                    g.missionSkipping_ = true;
                    return;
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
                case DirectOp::WardrobeList:
                case DirectOp::WardrobeWear:
                case DirectOp::WardrobeTakeOff:
                case DirectOp::WardrobeWorn:
                    return g.WardrobeOp(static_cast<int>(j->op), static_cast<std::uint32_t>(j->word), ped);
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
                    // Paid in as a deposit, through the game's own transaction
                    // (the method Kerosene 0.12 documents, its #98 and #125;
                    // ViceX's own code): the game spreads the amount over the
                    // account's stacks and takes each part as a request in one
                    // batch. A balance written by hand shows, but the bank then
                    // refuses purchases, the ATM and transfers until a reload.
                    using direct::Fn;
                    if (!g.direct_.HasAll({Fn::PedInventory, Fn::InventoryReady, Fn::SlotDef, Fn::MoneySplit,
                                           Fn::InvCreateBatch, Fn::TxRequestInit, Fn::TxAddRequest, Fn::TxRequestFree,
                                           Fn::InvSubmitBatch, Fn::GameFree, Fn::BankBalance})) {
                        return g.Note("Bank money: the game's bank code isn't what ViceX expects");
                    }
                    constexpr std::uint32_t kCash = 0x7C407083, kMoneySlot = 0x545AA73A;
                    constexpr std::int64_t kMost = 999999999;  // the game's own cap on the account
                    const std::uintptr_t owner = g.PlayerInventory();
                    std::uint32_t ownerId = 0;
                    std::uintptr_t inner = 0, wallet = 0;
                    if (owner == 0 || !Get(owner + 0xC, ownerId) || !Get(owner + 0x10, inner) || !Get(owner + 0x198, wallet) ||
                        !Heap(wallet)) {
                        return g.Note("Bank money: this character has no account");
                    }
                    if (g.direct_.As<std::uint32_t (*)(std::uint32_t, std::uintptr_t)>(Fn::InventoryReady)(ownerId, inner) == 0) {
                        return g.Note("Bank money: the inventory isn't ready yet; try again in a moment");
                    }
                    const std::int64_t before = g.direct_.As<std::int64_t (*)()>(Fn::BankBalance)();
                    if (before >= kMost) return g.Note("Bank money: the account is at the game's limit");
                    // Set, or pay back, by a balance the last deposit isn't in yet: it would go in twice.
                    if (j->value[0] > 0.5f && g.bankPaid_.Waits(before, GetTickCount64())) {
                        return g.Note("Set bank money: the last deposit is still going in; try again in a moment");
                    }
                    std::uint64_t asked = j->word;
                    if (j->value[0] > 0.5f) {  // Set bank money: up to the amount, never down
                        if (static_cast<std::int64_t>(asked) <= before) {
                            return g.Note("Set bank money: the account already holds that much or more");
                        }
                        asked -= static_cast<std::uint64_t>(before);
                    }
                    const std::int64_t amount =
                        std::min<std::int64_t>(static_cast<std::int64_t>(std::clamp<std::uint64_t>(asked, 1, kMost)), kMost - before);
                    const std::uintptr_t def = g.direct_.As<std::uintptr_t (*)(std::uint32_t)>(Fn::SlotDef)(kMoneySlot);
                    if (def == 0) return g.Note("Bank money: the game has no money slot");
                    std::uint32_t parts = 0;
                    const std::int64_t paid = g.PayIn(wallet, kCash, amount, def, parts);
                    if (paid == -2) return g.Note("Bank money: the game didn't open a transaction");
                    if (paid > 0) {
                        g.bankPaid_ = {before, GetTickCount64() + 5000};
                        g.Note("Bank money: paid in (dollars, balance before)", static_cast<long long>(paid),
                               static_cast<long long>(before));
                        return;
                    }
                    if (parts != 0 && paid == 0) {
                        return g.Note("Bank money: the account is full for now (its limit grows with the story)");
                    }
                    return g.Note("Bank money: the game refused the deposit (parts)", static_cast<long long>(parts));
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

// GTA VI carries 2 long guns, 2 handguns, 1 melee weapon and a throwable,
// each in a fixed place on the body; a give past that is refused, or swaps
// one out (Kerosene's weapon research, 0.8-0.13: "so there is no Give All").
// So Give all weapons fills only the places still free, one weapon of the
// right kind each (GET_WEAPONTYPE_GROUP), and never takes one away.
void GameActions::PickWeapons() {
    constexpr std::uint64_t kWeaponGroup = native::kGetWeaponGroup;
    constexpr std::uint64_t kIsCarrying = 0x2BD74AAD0D65E791;    // IS_PED_CARRYING_WEAPON(ped, weapon)
    weaponsPicked_ = true;
    weaponsCarried_ = 0;
    Refs refs;
    if (!HasNative(kWeaponGroup) || !HasNative(kIsCarrying) || !PlayerRef(refs)) return;  // as before: all of them
    static const std::uint32_t kLong[] = {Joaat("GROUP_SMG"), Joaat("GROUP_RIFLE"), Joaat("GROUP_REPEATER"), Joaat("GROUP_MG"),
                                          Joaat("GROUP_SHOTGUN"), Joaat("GROUP_SNIPER"), Joaat("GROUP_HEAVY")};
    static const std::uint32_t kHand[] = {Joaat("GROUP_PISTOL"), Joaat("GROUP_REVOLVER")};
    static const std::uint32_t kMelee = Joaat("GROUP_MELEE"), kThrown = Joaat("GROUP_THROWN");
    const auto kindOf = [&](std::uint32_t group) {
        if (std::find(std::begin(kLong), std::end(kLong), group) != std::end(kLong)) return 0;
        if (std::find(std::begin(kHand), std::end(kHand), group) != std::end(kHand)) return 1;
        return group == kMelee ? 2 : group == kThrown ? 3 : -1;
    };
    int room[4] = {2, 2, 1, 1};
    std::vector<std::pair<std::pair<std::uint32_t, bool>, int>> free;
    for (const auto& weapon : weaponQueue_) {
        const std::uint64_t ask[1] = {weapon.first};
        std::uint64_t out[4] = {};
        if (!Native(kWeaponGroup, ask, 1, out)) continue;
        const int kind = kindOf(static_cast<std::uint32_t>(out[0]));
        if (kind < 0) continue;  // tools, the phone, a camera
        const std::uint64_t carrying[3] = {refs.me[0], refs.me[1], weapon.first};
        std::memset(out, 0, sizeof(out));
        if (Native(kIsCarrying, carrying, 3, out) && static_cast<std::uint8_t>(out[0]) != 0) {
            --room[kind];
            ++weaponsCarried_;
            continue;
        }
        free.push_back({weapon, kind});
    }
    std::vector<std::pair<std::uint32_t, bool>> picked;
    for (const auto& [weapon, kind] : free) {
        if (room[kind] <= 0) continue;
        --room[kind];
        picked.push_back(weapon);
    }
    weaponQueue_ = std::move(picked);
    weaponAt_ = 0;
}

void GameActions::StepWeapons() {
    if (!weaponsPicked_) {
        PickWeapons();
        if (weaponQueue_.empty()) {
            Note("Give all weapons: every place on your body is taken (2 long guns, 2 handguns, a melee weapon and a "
                 "throwable): drop one to make room");
            return;
        }
    }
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
            // (CreateBatchTx, AddToTx for each, SubmitBatchTx). Only when it
            // couldn't pick by place: a refusal into a free place is the
            // game's, and a batch past the carry limit is refused too.
            const std::uintptr_t ped = g.Ped();
            if (refusedCount == 0) return;
            if (g.weaponsCarried_ > 0 || g.weaponQueue_.size() <= 6) {
                g.Note("Give all weapons: the game refused some for a free place", refusedCount);
                return;
            }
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

// ---------- Missions ----------

int GameActions::MissionEvent(int which) {
    // The pause menu's own mission events, on its channel: skip the stage,
    // restart it, restart the mission, quit it.
    static constexpr std::uint32_t kEvents[] = {0xB0D1F534, 0x1BA4EF77, 0x686063B4, 0xC9738CD6};
    std::uintptr_t manager = 0;
    if (!direct_.Has(direct::Fn::UiEvent) || !Get(image_.base + direct::kUiEvents, manager) || !Heap(manager)) return 0;
    if (!MissionRunning()) return -1;
    alignas(16) std::uint32_t payload[6] = {0xB841988C, 0, kEvents[which & 3], 0, 0, 0};
    return direct_.As<std::uint8_t (*)(std::uintptr_t, std::uint32_t, const std::uint32_t*)>(direct::Fn::UiEvent)(
               manager, 0x01C46AD2, payload) != 0
               ? 1
               : 0;
}

bool GameActions::MissionRunning() {
    return !direct_.Has(direct::Fn::ActiveMission) || direct_.As<std::uint32_t (*)()>(direct::Fn::ActiveMission)() != 0;
}

void GameActions::StepMissionSkip() {
    if (!missionSkipping_.load() || GetTickCount64() < missionSkip_.nextAt) return;
    struct Job {
        GameActions* self;
        int sent;
    } job{this, 0};
    std::uintptr_t at = 0;
    const bool ok = Safely(
        [](void* c) {
            auto* j = static_cast<Job*>(c);
            j->sent = j->self->MissionEvent(0);
        },
        &job, &at);
    if (!ok) {
        missionSkipping_ = false;
        direct_.Disable(direct::Fn::UiEvent);
        return Note("Mission: the game's call faulted, so it's off until ViceX restarts");
    }
    if (job.sent < 0) {
        missionSkipping_ = false;
        Note("Mission skip: stages skipped", missionSkip_.skips);
        return Note("Mission: skipped to the end");
    }
    if (job.sent == 0) {
        // Between stages the game may not take a skip yet: tried again a moment later.
        if (++missionSkip_.refused >= kMissionSkipRefusals) {
            missionSkipping_ = false;
            Note("Mission skip: stages skipped", missionSkip_.skips);
            return Note("Mission: the game stopped taking skips");
        }
    } else {
        missionSkip_.refused = 0;
        if (++missionSkip_.skips >= kMostMissionSkips) {
            missionSkipping_ = false;
            Note("Mission skip: stages skipped", missionSkip_.skips);
            return Note("Mission: still running after many skips");
        }
    }
    missionSkip_.nextAt = GetTickCount64() + kMissionSkipEveryMs;
}

// ---------- The player's build ----------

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

namespace {
// The body controls a build moves, by the game's own ids (the research of KLVS
// and Z-ROX, through the Modmee Character Editor). Each part's fat has one
// control that adds and one that takes away; a muscle has a single one.
struct FatControl {
    std::uint32_t add, take;
};
constexpr FatControl kFat[] = {
    {0x334633C1, 0xEFC4DBFF}, {0x722B3991, 0xE79422CF}, {0x6D8264CA, 0xFB039566},  // neck, back, shoulders
    {0xC8A41369, 0x5A7029E5}, {0x7E5F130B, 0x49C5AC98}, {0xFBC18785, 0x47164EB7},  // upper arms, forearms, chest
    {0xEFC858C0, 0x74A5940E}, {0xB0C81E7F, 0x9FFEC641}, {0x0978BF99, 0x596B89F1},  // belly, sides, hips
    {0xB65F7951, 0x1D70BFC2}, {0x525A6395, 0x7636CA63}, {0x4C92B04A, 0xB3925C52},  // behind, thighs, calves
};
constexpr std::uint32_t kMuscles[] = {
    0x97D111CF, 0x083E8443, 0xAB82DA7B, 0x37657A6B, 0xC0FD5915, 0xA981E727, 0x33C4E1EA,  // neck to forearms
    0xF8CA1901, 0x860A629A, 0x3F088CD7, 0xFC1AAED3, 0x2267FEEB, 0x9E37DC2E, 0x798AA11F,  // chest to calves
};
constexpr float kControlLowest = -0.5f, kControlHighest = 1.5f;
// Put back by the game this often in kFightFrames (checked every 30 frames):
// one its animation drives, left to the game.
constexpr int kMostFights = 4;
constexpr unsigned long long kFightFrames = 300;

bool IsOurControl(std::uint32_t id) {
    return std::find(std::begin(kMuscles), std::end(kMuscles), id) != std::end(kMuscles) ||
           std::any_of(std::begin(kFat), std::end(kFat), [id](const FatControl& f) { return f.add == id || f.take == id; });
}

// The pointer kept at an address, or 0 when it can't be read or isn't one.
std::uintptr_t PointerAt(std::uintptr_t address) {
    std::uintptr_t value = 0;
    return Get(address, value) && Heap(value) ? value : 0;
}

// One of an object's components. The object keeps, for each type, the few
// places its component can be in (the unused ones marked) and, further on,
// the table of components those places count into.
std::uintptr_t ComponentOfType(std::uintptr_t object, std::uint8_t type) {
    constexpr std::size_t kPlacesAt = 0x18, kTableAt = 0xA0;
    static constexpr std::uint8_t kUnused = 0x1E;
    std::array<std::uint8_t, 6> places{};
    if (object == 0 || ReadMemory(object + kPlacesAt + type * places.size(), places.data(), places.size()) != places.size()) return 0;
    const auto used = std::find_if(places.begin(), places.end(), [](std::uint8_t place) { return place != kUnused; });
    return used == places.end() ? 0 : PointerAt(object + kTableAt + *used * sizeof(std::uintptr_t));
}
}  // namespace

std::uintptr_t GameActions::BodyStore(std::uintptr_t ped) {
    std::uint32_t id = 0;
    if (!Heap(ped) || !Get(ped + direct::kEntityId, id) || id == 0 || !direct_.Has(direct::Fn::EntityFromId)) return 0;
    struct Job {
        GameActions* self;
        std::uint32_t id;
        std::uintptr_t entity;
    } job{this, id, 0};
    std::uintptr_t at = 0;
    if (!Safely([](void* c) {
            auto* j = static_cast<Job*>(c);
            j->entity = j->self->direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::EntityFromId)(j->id);
        }, &job, &at)) {
        direct_.Disable(direct::Fn::EntityFromId);
        Note("Physique: the game's call faulted, so it's off until ViceX restarts");
        return 0;
    }
    // The types' numbers are the game's, set when it starts.
    std::uint8_t holderType = 0, partsType = 0, storeType = 0;
    if (!Heap(job.entity) || !Get(image_.base + direct::kBodyTypeEntity, holderType) ||
        !Get(image_.base + direct::kBodyTypeObject, partsType) || !Get(image_.base + direct::kBodyTypeStore, storeType)) {
        return 0;
    }
    // Entity > its body's object > the object's parts > the parts' stores, one per type.
    const std::uintptr_t holder = ComponentOfType(job.entity, holderType);
    const std::uintptr_t body = holder != 0 ? PointerAt(holder + 8) : 0;
    const std::uintptr_t parts = ComponentOfType(body, partsType);
    const std::uintptr_t stores = parts != 0 ? PointerAt(parts + 0x18) : 0;
    std::uint8_t place = 0;
    if (stores == 0 || !Get(stores + 0xC0 + storeType, place) || place == 0xFF) return 0;
    return PointerAt(stores + 0x10 + place * sizeof(std::uintptr_t));
}

void GameActions::StepPhysique(unsigned long long frame) {
    const bool on = physiqueOn_.load();
    if ((!on && physiqueWritten_.empty()) || frame < nextPhysique_) return;
    nextPhysique_ = frame + 30;
    LARGE_INTEGER started{}, finished{}, rate{};
    QueryPerformanceCounter(&started);
    const std::uintptr_t ped = Ped();
    if (ped != physiquePed_) {
        // Another character (a switch, a load): its own body is read again.
        physiquePed_ = ped;
        physiqueBase_.clear();
        physiqueWritten_.clear();
        physiqueFights_.clear();
        physiqueLetGo_.clear();
        physiqueHeld_ = false;
        physiqueStore_ = {};
    }
    // Where the person's controls are, found once: every read of game memory
    // is two system calls, and the store's list has thousands of entries, so
    // walking it each time made the game stutter (1.2.1 before release). Found
    // again for another store (a new character, other clothes) or once in a while.
    std::uintptr_t header[14] = {};  // the store's first 0x70 bytes: list +0x20, count +0x50, values +0x68
    if (physiqueStore_.store == 0 || frame >= physiqueStore_.until ||
        ReadMemory(physiqueStore_.store, header, sizeof(header)) != sizeof(header) || header[4] != physiqueStore_.list ||
        static_cast<std::uint32_t>(header[10]) != physiqueStore_.count || header[13] != physiqueStore_.values) {
        const std::uintptr_t before = physiqueStore_.store;
        physiqueStore_ = {};
        const std::uintptr_t store = BodyStore(ped);
        if (store == 0 || ReadMemory(store, header, sizeof(header)) != sizeof(header)) return;
        const std::uintptr_t list = header[4], values = header[13];
        const auto count = static_cast<std::uint32_t>(header[10]);
        if (!Heap(list) || !Heap(values) || count == 0 || count > 50000) return;
        std::vector<std::uint8_t> entries(static_cast<std::size_t>(count) * 12);
        if (ReadMemory(list, entries.data(), entries.size()) != entries.size()) return;
        PhysiqueStore found;
        found.store = store;
        found.list = list;
        found.values = values;
        found.count = count;
        found.until = frame + 3600;
        for (std::uint32_t k = 0; k < count; ++k) {
            std::uint32_t id = 0, type = 0;
            std::uint16_t slot = 0;
            std::memcpy(&id, &entries[k * 12], 4);
            std::memcpy(&type, &entries[k * 12 + 4], 4);
            std::memcpy(&slot, &entries[k * 12 + 0xA], 2);
            if (type != direct::kBodyControlType || !IsOurControl(id)) continue;
            found.slots.emplace_back(id, slot);
            found.lowest = std::min<std::uint32_t>(found.lowest, slot);
            found.highest = std::max<std::uint32_t>(found.highest, slot);
        }
        if (found.slots.empty()) return;
        physiqueStore_ = std::move(found);
        if (store != before) Note("Physique: the body's controls found (entries, ours)", static_cast<long long>(count),
             static_cast<long long>(physiqueStore_.slots.size()));
    }
    const std::uintptr_t store = physiqueStore_.store;
    // Our controls' values, in one read of the slots between them.
    std::vector<float> block(physiqueStore_.highest - physiqueStore_.lowest + 1);
    if (ReadMemory(physiqueStore_.values + static_cast<std::size_t>(physiqueStore_.lowest) * 4, block.data(),
                   block.size() * sizeof(float)) != block.size() * sizeof(float)) {
        physiqueStore_ = {};
        return;
    }
    std::map<std::uint32_t, float> now;
    for (const auto& [id, slot] : physiqueStore_.slots) {
        const float value = block[slot - physiqueStore_.lowest];
        if (!std::isfinite(value)) continue;
        now[id] = value;
        // The character's own body, read once: the build goes on top of it.
        if (physiqueBase_.count(id) == 0) physiqueBase_[id] = std::clamp(value, kControlLowest, kControlHighest);
    }
    std::map<std::uint32_t, float> want;
    if (on) {
        const float fat = physiqueFat_.load(), muscle = physiqueMuscle_.load();
        const auto move = [&](std::uint32_t id, float by) {
            want[id] = std::clamp(physiqueBase_[id] + by, kControlLowest, kControlHighest);
        };
        if (muscle != 0.0f) {
            for (const std::uint32_t id : kMuscles) {
                if (now.count(id) != 0) move(id, muscle);
            }
        }
        if (fat != 0.0f) {
            for (const FatControl& part : kFat) {
                if (now.count(part.add) == 0) continue;
                const bool both = now.count(part.take) != 0;
                move(part.add, both ? std::max(fat, 0.0f) : fat);
                if (both) move(part.take, std::max(-fat, 0.0f));
            }
        }
    }
    // What to write: the build's values, and the character's own back where the
    // build no longer moves a control.
    std::vector<std::pair<std::uint32_t, float>> writes;
    for (auto it = physiqueWritten_.begin(); it != physiqueWritten_.end();) {
        if (want.count(it->first) != 0) {
            ++it;
            continue;
        }
        writes.emplace_back(it->first, physiqueBase_[it->first]);
        it = physiqueWritten_.erase(it);
    }
    for (const auto& [id, value] : want) {
        if (physiqueLetGo_.count(id) != 0) continue;
        const auto has = now.find(id);
        if (has != now.end() && std::fabs(has->second - value) <= 1e-4f) continue;
        // One the game puts back again and again is driven by its animation:
        // holding it would make the body twitch, so it's left to the game.
        auto& fight = physiqueFights_[id];
        if (frame - fight.second > kFightFrames) fight = {0, frame};
        if (physiqueWritten_.count(id) != 0 && ++fight.first > kMostFights) {
            physiqueLetGo_.insert(id);
            Note("Physique: the game keeps setting a control back, left to it (control)", static_cast<long long>(id));
            continue;
        }
        writes.emplace_back(id, value);
        physiqueWritten_[id] = value;
    }
    physiqueHeld_ = !physiqueWritten_.empty();
    if (writes.empty()) return;
    struct Job {
        GameActions* self;
        std::uintptr_t store;
        const std::pair<std::uint32_t, float>* writes;
        std::size_t count;
    } job{this, store, writes.data(), writes.size()};
    std::uintptr_t at = 0;
    const bool ok = Safely(
        [](void* c) {
            auto* j = static_cast<Job*>(c);
            const auto set = j->self->direct_.As<void (*)(std::uintptr_t, std::uint32_t, float)>(direct::Fn::SetBodyControl);
            for (std::size_t i = 0; i < j->count; ++i) set(j->store, j->writes[i].first, j->writes[i].second);
        },
        &job, &at);
    if (!ok) {
        Note("Physique: the game's call faulted, so it's off until ViceX restarts");
        direct_.Disable(direct::Fn::SetBodyControl);
        physiqueOn_ = false;
        physiqueWritten_.clear();
        physiqueHeld_ = false;
        return;
    }
    const int asked = physiqueAsked_.load();
    if (asked != physiqueDone_) {
        physiqueDone_ = asked;
        QueryPerformanceCounter(&finished);
        QueryPerformanceFrequency(&rate);
        Note("Physique: set on your character (controls, microseconds)", static_cast<long long>(writes.size()),
             rate.QuadPart != 0 ? static_cast<long long>((finished.QuadPart - started.QuadPart) * 1000000 / rate.QuadPart) : 0);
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
    // The one they were told to fight, until they're gone or dead.
    if (ordered_ != 0) {
        std::uint64_t answer[4] = {};
        if (direct::InPool(base, direct::kPedPool, ordered_) && HandleOf(ordered_, threatRef)) {
            const std::uint64_t dying[3] = {threatRef[0], threatRef[1], 1};
            if (Native(native::kIsPedDeadOrDying, dying, 3, answer) && (answer[0] & 0xFF) != 0) {
                ordered_ = 0;
            } else {
                threat = ordered_;
            }
        } else {
            ordered_ = 0;
        }
    }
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
    const bool bring = guardsBring_.exchange(false), hold = guardsHold_.load();
    for (std::size_t i = 0; i < guards_.size(); ++i) {
        Guard& guard = guards_[i];
        float at[3] = {};
        std::uint64_t ref[2] = {};
        if (!direct::EntityPosition(guard.ped, at) || !HandleOf(guard.ped, ref)) continue;
        const float away = std::hypot(at[0] - here[0], at[1] - here[1]);
        const float side = (i % 2 == 0 ? 1.8f : -1.8f) * (1.0f + static_cast<float>(i / 2) * 0.6f);
        if (bring || (away > 35.0f && !driving && !hold)) {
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
        if (threat == 0 && (away <= 6.5f || driving || hold)) {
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

// The stats map (kStatsInterface + 8): off when +0x7D isn't 0; `groups`
// groups of 0x190 bytes at `table`; the active characters' prefixes at +0x64.
bool GameActions::StatsMap(std::uintptr_t& table, std::uint32_t& groups, std::uint32_t* scopes) {
    std::uintptr_t stats = 0;
    if (!Get(image_.base + direct::kStatsInterface, stats) || !Heap(stats)) return false;
    const std::uintptr_t map = stats + 8;
    std::uint8_t off = 1;
    if (!Get(map + 0x7D, off) || off != 0 || !Get(map + 0x10, groups) || !Get(map + 0x18, table) || groups == 0 ||
        groups > 0x10000 || !Heap(table)) {
        return false;
    }
    for (int i = 0; i < 5 && scopes != nullptr; ++i) Get(map + 0x64 + i * 4, scopes[i]);
    return true;
}

void GameActions::DoScanStats(bool all) {
    // One at a time: a profile read asked while one runs is asked again in
    // 15 s; the full dump takes over a profile read.
    if (scan_.on && (scan_.all || !all)) return;
    StatScan scan;
    scan.on = true;
    scan.all = all;
    scan.most = all ? std::size_t{65536} : std::size_t{2048};
    if (!StatsMap(scan.table, scan.groups, scan.scopes)) {
        scan_ = std::move(scan);
        return FinishStats(true);  // nothing to read yet: an empty profile, as before
    }
    if (!all && !statIndex_.empty() && statIndexTable_ == scan.table && statIndexGroups_ == scan.groups) {
        scan.entries = statIndex_;
        scan.phase = 1;
    }
    scan_ = std::move(scan);  // read from the next update on, a slice at a time
}

void GameActions::StepStats() {
    if (!scan_.on) return;
    // The map moved (the game added stats): its entries may be gone, so the
    // walk starts over, three times at most.
    std::uintptr_t table = 0;
    std::uint32_t groups = 0;
    if (!StatsMap(table, groups, nullptr)) return FinishStats(true);
    if (table != scan_.table || groups != scan_.groups) {
        if (++scan_.restarts > 3) {
            Note("Criminal profile: the game's stats kept moving; read again later");
            scan_ = StatScan{};
            return;
        }
        scan_.table = table;
        scan_.groups = groups;
        scan_.phase = 0;
        scan_.nextGroup = 0;
        scan_.nextValue = 0;
        scan_.entries.clear();
        scan_.good.clear();
        scan_.found.clear();
    }
    LARGE_INTEGER started{}, finished{}, rate{};
    QueryPerformanceFrequency(&rate);
    QueryPerformanceCounter(&started);
    struct Job {
        GameActions* self;
        long long start, budget;
    } job{this, started.QuadPart, std::max<long long>(1, rate.QuadPart / 1000)};
    std::uintptr_t at = 0;
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            j->self->StatsSlice(j->start, j->budget);
        },
        &job, &at);
    QueryPerformanceCounter(&finished);
    if (rate.QuadPart != 0) scan_.micros += (finished.QuadPart - started.QuadPart) * 1000000 / rate.QuadPart;
    ++scan_.updates;
    if (!ok) return FinishStats(false);
    if (scan_.phase == 2) FinishStats(true);
}

// Inside Safely, on the game's thread: as much as fits in the budget.
void GameActions::StatsSlice(long long start, long long budget) {
    StatScan& s = scan_;
    const auto over = [&] {
        LARGE_INTEGER now{};
        QueryPerformanceCounter(&now);
        return now.QuadPart - start >= budget;
    };
    do {
        if (s.phase == 0) {
            if (s.nextGroup >= s.groups || s.entries.size() >= s.most) {
                s.phase = 1;
                continue;
            }
            const std::uint32_t count = std::min(direct::kStatGroupsPerRead, s.groups - s.nextGroup);
            // Passes over a stat that isn't about crime from its ids alone (the profile).
            direct::WalkStatMap(
                s.table + s.nextGroup * direct::kStatGroupSize, count, ReadGame, s.all ? nullptr : &GameActions::IsCrimeStat,
                [](const direct::StatEntry& e, void* context) -> bool {
                    auto* scan = static_cast<StatScan*>(context);
                    scan->entries.push_back(e);
                    return scan->entries.size() < scan->most;
                },
                &s);
            s.nextGroup += count;
            continue;
        }
        if (s.phase == 1) {
            if (s.nextValue >= s.entries.size()) {
                s.phase = 2;
                return;
            }
            Stat stat;
            const direct::StatEntry& e = s.entries[s.nextValue++];
            if (ReadStat(e, stat)) {
                s.found.push_back(std::move(stat));
                s.good.push_back(e);
            }
            continue;
        }
        return;
    } while (!over());
}

// One stat's name, kind and value. Inside Safely, on the game's thread.
bool GameActions::ReadStat(const direct::StatEntry& e, Stat& s) {
    static const std::vector<std::pair<std::uint32_t, const char*>> known = [] {
        std::vector<std::pair<std::uint32_t, const char*>> out;
        for (const char* name : kCrimeStats) out.emplace_back(Joaat(name), name);
        return out;
    }();
    const std::uintptr_t base = image_.base;
    const bool all = scan_.all;
    const StatId id{e.base, e.perm, e.prefix};
    const std::uintptr_t stat = e.stat;
    std::uintptr_t vtable = 0;
    if (!Heap(stat) || !Get(stat, vtable) || !Heap(vtable) || vtable < base || vtable >= base + image_.size) {
        return false;
    }
    // Its name: the one ViceX knows, or (for the full dump only) the stat's
    // own (virtual +0xA8), a call kept off the profile's regular reads.
    std::string name;
    std::uintptr_t nameFn = 0, typeFn = 0;
    if (all && Get(vtable + 0xA8, nameFn) && nameFn > base) {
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
    for (const auto& k : known) {
        if (k.first == id.base) knownBase = k.second;
        if (k.first == id.perm) knownPerm = k.second;
    }
    // (Only the ones ViceX knows are about crime, checked by the walk: a name
    // with "heat" or "police" in it can be story progress, and writing those
    // may have broken saves.)
    if (name.empty()) {
        char baseHex[16];
        std::snprintf(baseHex, sizeof(baseHex), "%08X", id.base);
        name = knownBase != nullptr ? knownBase : (all ? baseHex : "Stat");
        if (knownPerm != nullptr) {
            name += std::string(": ") + knownPerm;
        } else if (id.perm != 0) {
            char hex[16];
            std::snprintf(hex, sizeof(hex), ": %08X", id.perm);
            name += hex;
        }
    }
    s.base = id.base;
    s.perm = id.perm;
    s.prefix = id.prefix;
    s.name = name;
    // Its kind (virtual +0xD8): 2 is a decimal number.
    std::uint8_t type = 1;
    if (Get(vtable + 0xD8, typeFn) && typeFn > base) type = reinterpret_cast<std::uint8_t (*)(std::uintptr_t)>(typeFn)(stat);
    s.type = type;
    s.isFloat = type == 2;
    for (int i = 0; i < 5; ++i) {
        if (id.prefix != 0 && scan_.scopes[i] == id.prefix) s.scope = i;
    }
    // Yes/no ones (4) from the stat itself (virtual +0x80), the rest through the
    // game's getters, only for stats the game calls valid: on some builds one
    // bad entry takes the whole process down, and a single guard can't catch that.
    s.value = 0.0f;
    const bool valid = direct_.Has(direct::Fn::StatIsValid) &&
                       direct_.As<std::uint8_t (*)(const StatId*)>(direct::Fn::StatIsValid)(&id) != 0;
    std::uintptr_t boolFn = 0;
    if (valid && type == 4 && Get(vtable + 0x80, boolFn) && boolFn > base) {
        s.value = reinterpret_cast<std::uint8_t (*)(std::uintptr_t)>(boolFn)(stat) != 0 ? 1.0f : 0.0f;
    } else if (valid) {
        s.value = s.isFloat ? direct_.As<float (*)(const StatId*)>(direct::Fn::StatGetFloat)(&id)
                            : static_cast<float>(direct_.As<std::int32_t (*)(const StatId*)>(direct::Fn::StatGetInt)(&id));
    }
    if (!std::isfinite(s.value)) s.value = 0.0f;
    return true;
}

void GameActions::FinishStats(bool ok) {
    StatScan s = std::move(scan_);
    scan_ = StatScan{};
    std::vector<Stat> found = std::move(s.found);
    std::sort(found.begin(), found.end(), [](const Stat& a, const Stat& b) { return a.name < b.name; });
    if (s.all) {
        // Kept even when it stopped partway: what was read is still worth saving.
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
        statIndex_.clear();
        Note("Criminal profile: reading the stats faulted; it stays off until the game restarts");
        return;
    }
    if (s.table != 0) {
        statIndex_ = std::move(s.good);
        statIndexTable_ = s.table;
        statIndexGroups_ = s.groups;
    }
    Note("Criminal profile: crime stats found (count, microseconds on the game's thread)", static_cast<long long>(found.size()),
         s.micros);
    Note("Criminal profile: updates the read was spread over", s.updates);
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
            // Already that value (a frozen one the game didn't change): no write.
            // Writing tells the game the stat changed; reading doesn't.
            if (j->isFloat) {
                const float now = g.direct_.As<float (*)(const StatId*)>(direct::Fn::StatGetFloat)(&j->id);
                if (std::isfinite(now) && std::fabs(now - j->value) < 1e-4f) {
                    j->done = true;
                    return;
                }
            } else if (g.direct_.As<std::int32_t (*)(const StatId*)>(direct::Fn::StatGetInt)(&j->id) ==
                       static_cast<std::int32_t>(std::lround(j->value))) {
                j->done = true;
                return;
            }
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

// Where the new vehicle goes, and which way it faces: ClearSpot.h's first free
// place, or in front of the player when none is. A few straight lines, once
// for each vehicle.
bool GameActions::ChooseSpot(const std::uint64_t* car, Refs& refs) {
    const auto offset = [&](float x, float y, float out[3]) {
        const std::uint64_t args[4] = {refs.me[0], refs.me[1], PackXy(x, y), Bits(0.0f)};
        std::uint64_t to[4] = {};
        if (!Native(native::kGetOffsetInWorldCoords, args, 4, to)) return false;
        out[0] = FloatOf(to[0]);
        out[1] = FloatOf(to[0], 1);
        out[2] = FloatOf(to[1]);
        return std::all_of(out, out + 3, [](float v) { return std::isfinite(v) && std::fabs(v) <= 100000.0f; });
    };
    float me[3], ahead[3];
    std::uint64_t heading[4] = {};
    if (!offset(0.0f, 0.0f, me) || !offset(0.0f, 1.0f, ahead) || !Native(native::kGetEntityHeading, refs.me, 2, heading)) return false;
    float fx = ahead[0] - me[0], fy = ahead[1] - me[1];
    const float flat = std::sqrt(fx * fx + fy * fy);
    if (!(flat > 0.05f)) return false;
    fx /= flat;
    fy /= flat;
    // Vector3s the game writes: three floats together, or one every 8 bytes.
    alignas(16) float least[8] = {}, most[8] = {};
    const std::uint64_t ask[3] = {spawning_.key, reinterpret_cast<std::uint64_t>(least), reinterpret_cast<std::uint64_t>(most)};
    spot::Size size;
    if (HasNative(native::kGetModelDimensions) && Native(native::kGetModelDimensions, ask, 3, nullptr)) {
        const int y = least[1] != 0.0f || most[1] != 0.0f ? 1 : 2;
        size = spot::Sane(most[0] - least[0], most[y] - least[y]);
    }
    const auto world = [&](spot::Place p, float out[2]) {
        out[0] = me[0] + fx * p.ahead + fy * p.right;
        out[1] = me[1] + fy * p.ahead - fx * p.right;
    };
    // The ground there; the player's own height when the game doesn't say.
    const auto ground = [&](const float at[2], float& z) {
        alignas(16) std::uint64_t height[2] = {}, normal[4] = {};
        const std::uint64_t probe[4] = {PackXy(at[0], at[1]), Bits(me[2] + 3.0f), reinterpret_cast<std::uint64_t>(height),
                                        reinterpret_cast<std::uint64_t>(normal)};
        std::uint64_t hit[4] = {};
        if (!Native(native::kGetGroundZAndNormal, probe, 4, hit) || (hit[0] & 0xFF) == 0) return false;
        z = FloatOf(height[0]);
        return std::isfinite(z) && std::fabs(z - me[2]) < 25.0f;
    };
    // What stops a car: the map and buildings (1), vehicles (2), people (4, 8), objects (16) and glass (64). Bushes
    // and hedges (256) don't, nor does water. Each told apart in LarpMoreBetter 0.8.1.
    constexpr std::uint64_t kSolid = 1 | 2 | 4 | 8 | 16 | 64;
    constexpr float kFeet = 1.0f, kDoor = 0.95f;  // a person's middle over the ground, and the height looked at
    float from = 0.0f;
    // Whether the first solid thing along a line is none of `mine`.
    const auto stopped = [&](spot::Place a, float az, spot::Place b, float bz, const std::uint64_t* past,
                             std::initializer_list<const std::uint64_t*> mine) {
        float p[2], q[2];
        world(a, p);
        world(b, q);
        const std::uint64_t probe[8] = {PackXy(p[0], p[1]), Bits(az), PackXy(q[0], q[1]), Bits(bz), kSolid, past[0], past[1], 7};
        std::uint64_t handle[4] = {};
        if (!Native(native::kStartShapeTestNow, probe, 8, handle)) return false;
        alignas(16) std::uint64_t hitFlag[4] = {}, end[4] = {}, normal[4] = {}, entity[4] = {};
        const std::uint64_t result[6] = {handle[0], reinterpret_cast<std::uint64_t>(hitFlag), reinterpret_cast<std::uint64_t>(end),
                                         reinterpret_cast<std::uint64_t>(normal), reinterpret_cast<std::uint64_t>(entity), 0};
        if (!Native(native::kGetShapeTestResult, result, 6, nullptr) || (hitFlag[0] & 0xFF) == 0) return false;
        return entity[0] == 0 || std::none_of(mine.begin(), mine.end(), [&](const std::uint64_t* own) {
                   return entity[0] == own[0] && entity[1] == own[1];
               });
    };
    bool way = true;  // the next line is the way there
    const auto clear = [&](spot::Place a, spot::Place b) {
        if (!way) return !stopped(a, from + kDoor, b, from + kDoor, car, {});
        way = false;
        // The first half metre too: with your face to a wall, the rest of the line starts on its other side.
        const float mid = me[2] - kFeet + kDoor;
        return !stopped({}, mid, a, mid, refs.me, {car, refs.car}) && !stopped(a, mid, b, from + kDoor, car, {refs.me, refs.car});
    };
    CarRef(refs);
    int picked = -1, tight = -1;
    if (HasNative(native::kStartShapeTestNow) && HasNative(native::kGetShapeTestResult)) {
        for (int i = 0; i < spot::kPlaces && picked < 0; ++i) {
            float at[2], z = 0.0f;
            world(spot::Candidate(i, size), at);
            const bool found = ground(at, z);
            const float feet = me[2] - kFeet;
            // Never moved over an edge or up a wall to find room.
            const bool level = found && std::fabs(z - feet) < 2.5f;
            if (i > 0 && !level) continue;
            from = level ? z : feet;
            way = true;
            const spot::Room room = spot::Look(i, size, clear);
            if (room == spot::Room::Free) picked = i;
            if (room == spot::Room::Tight && tight < 0) tight = i;
        }
        // Rather against something than on the other side of a wall.
        if (picked < 0) Note("Spawn: no free place around the player, so it went to the best one", tight);
        else if (picked > 0) Note("Spawn: something is in the way in front, so it went to free place", picked);
        if (picked < 0) picked = tight;
    }
    float at[2], z = 0.0f;
    world(spot::Candidate(std::max(picked, 0), size), at);
    if (!ground(at, z)) z = me[2];
    spawning_.at[0] = at[0];
    spawning_.at[1] = at[1];
    spawning_.at[2] = z + 0.6f;
    spawning_.heading = heading[0] & 0xFFFFFFFFu;
    spawning_.placed = true;
    return true;
}

void GameActions::SettleSpawned(const std::uint64_t* car, bool inFront) {
    // The game's spawn cheat puts a vehicle 2 m up in the air and its physics
    // may stay asleep there. It goes in front of the player (unless the player
    // is already in it), on the ground below, facing the player's way, woken
    // up and nudged down so it lands at once. The place is chosen once: by the
    // second time the player may be sitting in it.
    Refs refs;
    if (!PlayerRef(refs)) return;
    if (inFront && (spawning_.placed || ChooseSpot(car, refs))) {
        Place(car, PackXy(spawning_.at[0], spawning_.at[1]), Bits(spawning_.at[2]), false);
        const std::uint64_t turn[3] = {car[0], car[1], spawning_.heading};
        Native(native::kSetEntityHeading, turn, 3, nullptr);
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
            std::uint32_t fired = 0;
            if (!Heap(weapon) || !Get(weapon + 0x310, fired)) {
                g.shotClock_.Forget();
                return;
            }
            j->shot = g.shotClock_.Fired(weapon, fired);
        },
        &job, &at);
    if (!ok) {
        direct_.Disable(direct::Fn::CurrentWeapon);
        Note("Shots: reading the weapon in hand faulted; it stays off until the game restarts");
    }
    return job.shot;
}

// The person nearest the middle of the screen, within 1.5 m of the camera's
// line and 150 m of it (as AimedAtEntity, people only), or 0.
std::uintptr_t GameActions::AimedPed() {
    direct::Camera camera;
    const std::uintptr_t me = Ped();
    if (me == 0 || !direct::ReadCamera(image_.base, camera)) return 0;
    std::vector<std::uintptr_t> skip{me};
    float best = 1e9f;
    std::uintptr_t found = 0;
    for (const auto& e : direct::NearbyInPool(image_.base, direct::kPedPool, camera.at, 150.0f, skip, 64)) {
        const float d[3] = {e.at[0] - camera.at[0], e.at[1] - camera.at[1], e.at[2] - camera.at[2]};
        const float along = d[0] * camera.forward[0] + d[1] * camera.forward[1] + d[2] * camera.forward[2];
        if (along < 1.0f) continue;
        float off2 = 0.0f;
        for (int k = 0; k < 3; ++k) {
            const float o = d[k] - along * camera.forward[k];
            off2 += o * o;
        }
        if (off2 > 1.5f * 1.5f || along >= best) continue;
        best = along;
        found = e.entity;
    }
    return found;
}

void GameActions::StepOrders() {
    const bool recruit = recruitAsk_.exchange(false), attack = attackAsk_.exchange(false);
    if (!recruit && !attack) return;
    const std::uintptr_t ped = CanPools() ? AimedPed() : 0;
    if (ped == 0) return Note(recruit ? "Recruit: aim at someone first" : "Attack: aim at someone first");
    const bool guard = std::any_of(guards_.begin(), guards_.end(), [&](const Guard& g) { return g.ped == ped; });
    if (recruit) {
        if (guard) return Note("Recruit: already one of your bodyguards");
        if (guards_.size() >= static_cast<std::size_t>(kMostGuards)) return Note("Recruit: you have the most bodyguards there can be");
        return MakeGuard(ped, 0);
    }
    if (guard) return Note("Attack: that's one of your bodyguards");
    if (guards_.empty()) return Note("Attack: no bodyguards: call one first");
    ordered_ = ped;
    for (Guard& g : guards_) g.target = 0;
    nextGuards_ = 0;  // at once, not at the next look
    Note("Attack: your bodyguards are on it");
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

// ---------- Wardrobe ----------
// Kerosene's method (its research/wardrobe notes, 1.0.2.1), not its code or
// its catalog: the game's item catalog is in memory once a game is loaded
// (the table the item natives search, found through one of them), pieces of
// the classes `clothing` and `cosmetic` (joaat). A piece goes on as the game's
// own StreamAndEquipItem does it: the key for the piece and the body (the key
// builder zeroes it when the piece has no version for that body), every LOD,
// loaded if it isn't (asked again every second, up to 6 s), then the script
// command that puts it on a ped and records it in the ped's look.

const GameActions::WardrobeKind GameActions::kWardrobeKinds[] = {
    {"T-shirts and tops", {0xE1452659, 0}},     {"Shirts", {0x290B0496, 0}},
    {"Sweatshirts", {0xDBA10E76, 0}},           {"Hoodies", {0x5E5F46BD, 0}},
    {"Jackets and coats", {0x6F58734F, 0}},     {"Vests", {0x74F87004, 0}},
    {"Bras and bikini tops", {0x341EAB3C, 0}},  {"Bodysuits and swimsuits", {0x918A2899, 0}},
    {"Dresses and jumpsuits", {0x983D1002, 0}}, {"Coveralls", {0xCBD6DCE3, 0}},
    {"Pants", {0x53215604, 0}},                 {"Shorts", {0x192CC69E, 0}},
    {"Skirts", {0x782A5093, 0}},                {"Bikini bottoms", {0xF49EA382, 0}},
    {"Leggings", {0xD6D02F82, 0}},              {"Shoes", {0xCE9D7306, 0}},
    {"Socks", {0xEB0A5F65, 0}},                 {"Hats and caps", {0x851EBBD3, 0}},
    {"Helmets", {0x47D7C9DA, 0}},               {"Masks", {0x04D4C7F4, 0}},
    {"Glasses", {0x3D13303B, 0}},               {"Headphones", {0x84C9A47F, 0}},
    {"Necklaces", {0xD6F7C02E, 0}},             {"Watches", {0x4A82D6BD, 0}},
    {"Bracelets", {0x2FC8935F, 0}},             {"Rings", {0x1385E609, 0}},
    {"Gloves", {0x9989398B, 0}},                {"Bags", {0x9D0E96C2, 0}},
    {"Body armor", {0x1D2C5001, 0}},            {"Outfits and uniforms", {0x857A36BB, 0}},
    {"Other clothes", {0xEF6BCA4D, 0x08FF18F5}},
    {"Hairstyles", {0xA8D87F11, 0}},            {"Hair color", {0xA666BB3D, 0}},
    {"Facial hair", {0x7C51462A, 0}},           {"Facial hair and brow color", {0x46495AE7, 0}},
    {"Eyebrows", {0x33F2E126, 0}},              {"Makeup", {0x4BDD4939, 0}},
    {"Nails", {0x2610E645, 0}},                 {"Tattoos", {0x81DA4472, 0}},
    {"Piercings and earrings", {0x0C1E65EE, 0}}, {"Grills", {0xAE8A68C5, 0}},
    {"Chest hair", {0x2282608F, 0}},            {"Other looks", {0xB1C1625E, 0x475D5F3F}},
};
const int GameActions::kWardrobeKindCount = static_cast<int>(std::size(GameActions::kWardrobeKinds));

namespace {
constexpr std::uint64_t kWearPiece = 0x33E80177B03DA5B6;  // (Ped, key bytes 0-7, key bytes 8-11, BOOL) -> BOOL
constexpr std::uint32_t kClothingClass = 0xC2286F01, kCosmeticClass = 0xB9B40A57;
constexpr std::uint32_t kOtherGender = 0xF6A70676;  // the model's gender field: this or 0 is body 0

// The game's clothing functions, each under a guard: -1 when it faulted.
int CallItemKey(std::uintptr_t fn, std::uint8_t* key, std::uint32_t item, std::uint32_t gender) {
    __try {
        reinterpret_cast<void (*)(std::uint8_t*, std::uint32_t, std::uint32_t, std::uint32_t)>(fn)(key, item, gender, 0);
        return 1;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return -1;
    }
}
int CallResident(std::uintptr_t fn, const std::uint8_t* key) {
    __try {
        return reinterpret_cast<std::uint8_t (*)(const std::uint8_t*)>(fn)(key) != 0 ? 1 : 0;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return -1;
    }
}
// 1 the game took the request (its key comes back), 0 it didn't.
int CallRequest(std::uintptr_t fn, const std::uint8_t* key) {
    alignas(16) std::uint8_t out[16] = {};
    alignas(16) float pos[4] = {};  // read with an aligned load
    alignas(16) std::uint8_t none[2][32] = {};
    __try {
        reinterpret_cast<void (*)(std::uint8_t*, const std::uint8_t*, std::uint32_t, const float*, void*, void*)>(fn)(
            out, key, 0, pos, none[0], none[1]);
        return std::memcmp(out, key, 12) == 0 ? 1 : 0;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return -1;
    }
}
const char* CallText(std::uintptr_t fn, std::uint32_t label) {
    __try {
        return reinterpret_cast<const char* (*)(std::uint32_t, std::uint8_t)>(fn)(label, 0);
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return nullptr;
    }
}
int CallRemoveItem(std::uintptr_t fn, std::uint32_t ecs, std::uint32_t item) {
    __try {
        reinterpret_cast<void (*)(std::uint32_t, std::uint32_t, std::uint32_t)>(fn)(ecs, item, 0);
        return 1;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return -1;
    }
}
}  // namespace

bool GameActions::CanWardrobe() const {
    return Hooked() && !wardrobeOff_ && At(Site::ItemCatalog) != 0 && HasNative(kWearPiece) &&
           direct_.HasAll({direct::Fn::ItemKey, direct::Fn::AssetResident, direct::Fn::AssetRequest, direct::Fn::RemoveMetaItem,
                           direct::Fn::MetaPedComp});
}

bool GameActions::TakeWardrobeList(int& kind, std::vector<NamedPiece>& items) {
    AcquireSRWLockExclusive(&lock_);
    const bool fresh = wardrobeAnswered_;
    if (fresh) {
        kind = wardrobeAnswerKind_;
        items.swap(wardrobeAnswer_);
        wardrobeAnswer_.clear();
    }
    wardrobeAnswered_ = false;
    ReleaseSRWLockExclusive(&lock_);
    return fresh;
}

bool GameActions::TakeWardrobeWorn(std::vector<NamedPiece>& worn) {
    AcquireSRWLockExclusive(&lock_);
    const bool fresh = wornAnswered_;
    if (fresh) {
        worn.swap(wornAnswer_);
        wornAnswer_.clear();
    }
    wornAnswered_ = false;
    ReleaseSRWLockExclusive(&lock_);
    return fresh;
}

// The catalog's clothing and cosmetic pieces, once: entries of 0x68 bytes,
// sorted by item (+0); the piece's type at +0x14, its class at +0x18.
bool GameActions::ReadCatalog() {
    if (catalogRead_) return !catalog_.empty();
    std::uintptr_t catalog = 0, items = 0;
    std::uint16_t count = 0;
    const std::uintptr_t at = At(Site::ItemCatalog);
    if (at == 0 || !Get(at, catalog) || !Heap(catalog) || !Get(catalog + 0x58, items) || !Heap(items) ||
        !Get(catalog + 0x60, count) || count == 0) {
        return false;  // no game loaded yet: read when asked again
    }
    std::vector<std::uint8_t> raw(static_cast<std::size_t>(count) * 0x68);
    if (!ReadGame(items, raw.data(), raw.size())) return false;
    catalogRead_ = true;
    // The catch-alls for types ViceX doesn't name.
    int otherClothes = 0, otherLooks = 0;
    for (int k = 0; k < kWardrobeKindCount; ++k) {
        if (std::strcmp(kWardrobeKinds[k].label, "Other clothes") == 0) otherClothes = k;
        if (std::strcmp(kWardrobeKinds[k].label, "Other looks") == 0) otherLooks = k;
    }
    int sameId = 0;
    for (std::size_t i = 0; i < count; ++i) {
        const std::uint8_t* e = raw.data() + i * 0x68;
        std::uint32_t item = 0, id = 0, type = 0, kindOfItem = 0;
        std::memcpy(&item, e, 4);
        std::memcpy(&id, e + 0x10, 4);
        std::memcpy(&type, e + 0x14, 4);
        std::memcpy(&kindOfItem, e + 0x18, 4);
        if (item == 0 || (kindOfItem != kClothingClass && kindOfItem != kCosmeticClass)) continue;
        sameId += id == item ? 1 : 0;
        int kind = kindOfItem == kClothingClass ? otherClothes : otherLooks;
        for (int k = 0; k < kWardrobeKindCount; ++k) {
            if (kWardrobeKinds[k].types[0] == type || (kWardrobeKinds[k].types[1] != 0 && kWardrobeKinds[k].types[1] == type)) {
                kind = k;
                break;
            }
        }
        catalog_.push_back({item, static_cast<std::int16_t>(kind)});
    }
    std::sort(catalog_.begin(), catalog_.end(), [](const CatalogPiece& a, const CatalogPiece& b) { return a.item < b.item; });
    Note("Wardrobe catalog read (items, clothing and cosmetic pieces)", count, static_cast<long long>(catalog_.size()));
    if (sameId != static_cast<int>(catalog_.size())) Note("Wardrobe catalog pieces whose id is their key", sameId);
    return !catalog_.empty();
}

// The game's own text lookup (the one its formatter uses for a label).
std::string GameActions::GameText(std::uint32_t label) {
    if (label == 0 || !direct_.Has(direct::Fn::GameText)) return {};
    const char* text = CallText(direct_.At(direct::Fn::GameText), label);
    if (text == nullptr) return {};
    std::string out;
    bool token = false;  // ~...~ are the game's colours and icons
    for (std::size_t i = 0; i < 96; ++i) {
        char c = 0;
        if (!Get(reinterpret_cast<std::uintptr_t>(text) + i, c) || c == 0) break;
        if (c == '~') {
            token = !token;
        } else if (!token) {
            out.push_back(c == '\n' || c == '\r' || c == '\t' ? ' ' : c);
        }
    }
    // Not half of a UTF-8 character at the cut.
    while (!out.empty() && (static_cast<std::uint8_t>(out.back()) & 0xC0) == 0x80 && out.size() >= 90) out.pop_back();
    if (out.size() >= 90 && static_cast<std::uint8_t>(out.back()) >= 0xC0) out.pop_back();
    return out;
}

// The catalog's labels: entries of 0x30 bytes at +0x110 (u16 count +0x118),
// sorted by item (+0); their labels at +0x10 (u16 count +0x18), 0x18 bytes
// each: the label's type (+0), its text keys (+8) and how many (+0x10).
std::string GameActions::ItemName(std::uint32_t item, bool clothing) {
    // Clothing: its name (the first type, else the second) and its colour or
    // style. Anything else: the short name, else the long one.
    constexpr std::uint32_t kName = 0x00DCA6E6, kDesign = 0x1E32A1BB, kVariant = 0x73186832;
    std::uintptr_t catalog = 0, entries = 0;
    std::uint16_t count = 0;
    const std::uintptr_t at = At(Site::ItemCatalog);
    if (at == 0 || !Get(at, catalog) || !Heap(catalog) || !Get(catalog + 0x110, entries) || !Heap(entries) ||
        !Get(catalog + 0x118, count)) {
        return {};
    }
    std::uint32_t low = 0, high = count;
    while (low < high) {
        const std::uint32_t mid = (low + high) / 2;
        std::uint32_t key = 0;
        if (!Get(entries + static_cast<std::uintptr_t>(mid) * 0x30, key)) return {};
        if (key < item) {
            low = mid + 1;
        } else {
            high = mid;
        }
    }
    const std::uintptr_t entry = entries + static_cast<std::uintptr_t>(low) * 0x30;
    std::uint32_t key = 0;
    std::uintptr_t labels = 0;
    std::uint16_t n = 0;
    if (low >= count || !Get(entry, key) || key != item || !Get(entry + 0x10, labels) || !Heap(labels) || !Get(entry + 0x18, n)) return {};
    std::uint32_t name = 0, design = 0, variant = 0;
    for (std::uint32_t i = 0; i < n && i < 32; ++i) {
        std::uint32_t type = 0, text = 0;
        std::uintptr_t keys = 0;
        std::uint16_t have = 0;
        if (!Get(labels + i * 0x18, type) || !Get(labels + i * 0x18 + 8, keys) || !Get(labels + i * 0x18 + 0x10, have) ||
            have == 0 || !Heap(keys) || !Get(keys, text)) {
            continue;
        }
        if (type == kName) name = text;
        if (type == kDesign) design = text;
        if (type == kVariant) variant = text;
    }
    std::string out = GameText(name);
    if (out.empty()) out = GameText(design);
    const std::string colour = GameText(variant);
    if (out.empty() || (!clothing && !colour.empty())) return colour.empty() ? out : colour;
    return colour.empty() || colour == out ? out : out + " - " + colour;
}

int GameActions::KindOf(std::uint32_t item) const {
    const auto it = std::lower_bound(catalog_.begin(), catalog_.end(), item,
                                     [](const CatalogPiece& p, std::uint32_t v) { return p.item < v; });
    return it != catalog_.end() && it->item == item ? it->kind : -1;
}

// The game's key for the piece on this body (the model's gender field at
// model info +0x264), every LOD; false when the piece has no version for it.
bool GameActions::PieceKey(std::uintptr_t ped, std::uint32_t item, std::uint8_t key[16]) {
    std::uintptr_t info = 0;
    std::uint32_t field = 0;
    if (ped == 0 || !Get(ped + direct::kEntityModel, info) || !Heap(info) || !Get(info + 0x264, field)) return false;
    const std::uint32_t gender = field != 0 && field != kOtherGender ? 1u : 0u;
    std::memset(key, 0, 16);
    const int r = CallItemKey(direct_.At(direct::Fn::ItemKey), key, item, gender);
    if (r < 0) {
        wardrobeOff_ = true;
        Note("Wardrobe: the game's clothing code faulted; the wardrobe is off until the game restarts");
        return false;
    }
    std::uint32_t got = 0;
    std::memcpy(&got, key, 4);
    if (got != item) return false;
    key[10] = 0x0F;
    return true;
}

// What a ped's look is made of: its components (MetaPed object +0x160 count,
// +0x168 blocks of three 0x28-byte entries), each entry's definition (+0) with
// the item at +0x50 and the look's category it went into at +0x54.
std::vector<GameActions::WornPiece> GameActions::WornPieces(std::uintptr_t ped) {
    std::vector<WornPiece> pieces;
    std::uint32_t id = 0, count = 0;
    if (ped == 0 || !Get(ped + direct::kEntityId, id) || (id & 0x1FFFF) == 0x1FFFF) return pieces;
    const std::uintptr_t meta = direct_.As<std::uintptr_t (*)(std::uint32_t)>(direct::Fn::MetaPedComp)(id);
    if (!Heap(meta) || !Get(meta + 0x160, count) || count > 512) return pieces;
    for (std::uint32_t i = 0; i < count; ++i) {
        std::uintptr_t block = 0, def = 0;
        WornPiece piece;
        if (Get(meta + 0x168 + (i / 3) * 8, block) && Heap(block) && Get(block + (i % 3) * 0x28, def) && Heap(def) &&
            Get(def + 0x50, piece.item) && Get(def + 0x54, piece.category)) {
            pieces.push_back(piece);
        }
    }
    return pieces;
}

// Those of them in the game's catalog, once each.
std::vector<std::uint32_t> GameActions::CatalogPieces(std::uintptr_t ped) {
    std::vector<std::uint32_t> items;
    for (const WornPiece& piece : WornPieces(ped)) {
        if (KindOf(piece.item) >= 0 && std::find(items.begin(), items.end(), piece.item) == items.end()) items.push_back(piece.item);
    }
    return items;
}

// What the ped wears that's in the catalog, sent to the menu.
void GameActions::SendWorn(std::uintptr_t ped) {
    std::vector<NamedPiece> worn;
    for (std::uint32_t item : CatalogPieces(ped)) worn.push_back({item, KindOf(item), ItemName(item)});
    std::sort(worn.begin(), worn.end(), [](const NamedPiece& a, const NamedPiece& b) {
        return a.kind != b.kind ? a.kind < b.kind : a.name != b.name ? a.name < b.name : a.item < b.item;
    });
    AcquireSRWLockExclusive(&lock_);
    wornAnswer_ = std::move(worn);
    wornAnswered_ = true;
    ReleaseSRWLockExclusive(&lock_);
}

bool GameActions::TakeOffPiece(std::uintptr_t ped, std::uint32_t item) {
    std::uint32_t id = 0;
    if (!Get(ped + direct::kEntityId, id)) return true;
    if (CallRemoveItem(direct_.At(direct::Fn::RemoveMetaItem), id, item) >= 0) return true;
    wardrobeOff_ = true;
    Note("Wardrobe: the game's clothing code faulted; the wardrobe is off until the game restarts");
    return false;
}

// A piece being put on: loaded (asked again every second, up to 6 s), put on,
// then the other catalog pieces of its kind taken off once it's on.
void GameActions::StepWardrobe(unsigned long long frame) {
    Wearing& w = wearing_;
    if (w.item == 0 || wardrobeOff_) return;
    const std::uintptr_t ped = w.ped;
    const bool there = w.other ? Exists(w.ref) && direct::InPool(image_.base, direct::kPedPool, ped) : Ped() == ped;
    if (!there) {
        w = Wearing{};
        dressing_ = Dressing{};
        return Note("Wardrobe: they changed or left; nothing was put on");
    }
    if (w.on) {
        if (frame < w.tidyAt) return;
        // Other catalog pieces in the look's categories the new one went into:
        // off, so they don't pile up (two hats, colours).
        const std::vector<WornPiece> parts = WornPieces(ped);
        std::vector<std::uint32_t> drop;
        for (const auto& [item, category] : parts) {
            if (item == w.item || KindOf(item) < 0 || std::find(drop.begin(), drop.end(), item) != drop.end()) continue;
            const bool shared = std::any_of(parts.begin(), parts.end(),
                                            [&](const auto& p) { return p.item == w.item && p.category == category; });
            if (shared) drop.push_back(item);
        }
        for (std::uint32_t item : drop) {
            if (!TakeOffPiece(ped, item)) {
                w = Wearing{};
                return;
            }
        }
        if (!drop.empty()) Note("Wardrobe pieces it replaced, taken off", static_cast<long long>(drop.size()));
        w = Wearing{};
        if (!dressing_.on) SendWorn(ped);
        return;
    }
    alignas(16) std::uint8_t key[16] = {};
    std::memcpy(key, w.key, sizeof(key));
    const int resident = CallResident(direct_.At(direct::Fn::AssetResident), key);
    if (resident < 0) {
        wardrobeOff_ = true;
        w = Wearing{};
        return Note("Wardrobe: the game's clothing code faulted; the wardrobe is off until the game restarts");
    }
    if (resident == 0) {
        if (frame >= w.until) {
            NoteHex("Wardrobe piece not loaded in 6 s (item, requests)", w.item, static_cast<std::uint64_t>(w.asks));
            if (!dressing_.on) Note("Wardrobe: the piece didn't load; try again");
            w = Wearing{};
            return;
        }
        if (frame >= w.nextAsk) {
            const int r = CallRequest(direct_.At(direct::Fn::AssetRequest), key);
            if (r < 0) {
                wardrobeOff_ = true;
                w = Wearing{};
                return Note("Wardrobe: the game's clothing code faulted; the wardrobe is off until the game restarts");
            }
            ++w.asks;
            w.nextAsk = frame + 60;
        }
        return;
    }
    Refs refs;
    std::uint64_t lo = 0, hi = 0;
    std::memcpy(&lo, w.key, 8);
    std::memcpy(&hi, w.key + 8, 4);
    std::uint64_t out[4] = {};
    if (!PlayerRef(refs)) {
        w = Wearing{};
        return Note("Wardrobe: your character can't change clothes now");
    }
    const std::uint64_t* who = w.other ? w.ref : refs.me;
    const std::uint64_t args[5] = {who[0], who[1], lo, hi, 1};
    if (!Native(kWearPiece, args, 5, out) || static_cast<std::uint8_t>(out[0]) == 0) {
        NoteHex("Wardrobe piece refused", w.item);
        if (!dressing_.on) Note("Wardrobe: the game refused that piece");
        w = Wearing{};
        return;
    }
    NoteHex("Wardrobe piece put on (item, requests)", w.item, static_cast<std::uint64_t>(w.asks));
    ++dressing_.worn;
    if (!dressing_.on) Note("Wardrobe: piece put on");
    w.on = true;
    w.tidyAt = frame + 45;
}

void GameActions::WardrobeOp(int op, std::uint32_t word, std::uintptr_t ped) {
    const auto kind = static_cast<DirectOp>(op);
    std::uint64_t other[2] = {};
    if (dressOther_.load()) ped = DressedPed(other);
    const bool can = CanWardrobe() && ped != 0 && HasMetaPed(ped);
    if (kind == DirectOp::WardrobeList) {
        // -2: no catalog yet (no game loaded); -1: nobody to dress.
        std::vector<NamedPiece> fit;
        int answer = static_cast<int>(word);
        if (!CanWardrobe() || !ReadCatalog()) {
            answer = -2;
        } else if (!can || answer < 0 || answer >= kWardrobeKindCount) {
            answer = -1;
        } else {
            alignas(16) std::uint8_t key[16] = {};
            for (const CatalogPiece& p : catalog_) {
                if (p.kind == answer && PieceKey(ped, p.item, key)) fit.push_back({p.item, p.kind, ItemName(p.item)});
                if (wardrobeOff_) break;
            }
            // By name; the ones the game gives no name last.
            std::sort(fit.begin(), fit.end(), [](const NamedPiece& a, const NamedPiece& b) {
                if (a.name.empty() != b.name.empty()) return b.name.empty();
                return a.name != b.name ? a.name < b.name : a.item < b.item;
            });
        }
        AcquireSRWLockExclusive(&lock_);
        wardrobeAnswer_ = std::move(fit);
        wardrobeAnswerKind_ = answer;
        wardrobeAnswered_ = true;
        ReleaseSRWLockExclusive(&lock_);
        return;
    }
    if (kind == DirectOp::WardrobeWorn) {
        if (CanWardrobe()) ReadCatalog();
        return SendWorn(can ? ped : 0);
    }
    if (!can) return Note("Wardrobe: your character can't change clothes now");
    if (!ReadCatalog()) return Note("Wardrobe: the game's clothing catalog isn't loaded yet");
    if (kind == DirectOp::WardrobeTakeOff) {
        if (!TakeOffPiece(ped, word)) return;
        NoteHex("Wardrobe piece taken off", word);
        return SendWorn(ped);
    }
    if (wearing_.item != 0 || dressing_.on) return Note("Wardrobe: still putting on the last piece");
    if (!BeginPiece(word, ped, other[0] != 0 ? other : nullptr) && !wardrobeOff_) {
        NoteHex("Wardrobe piece without a version for this body", word);
        Note("Wardrobe: that piece has no version for that body");
    }
}

bool GameActions::BeginPiece(std::uint32_t item, std::uintptr_t ped, const std::uint64_t* other) {
    alignas(16) std::uint8_t key[16] = {};
    if (!PieceKey(ped, item, key)) return false;
    Wearing w;
    const unsigned long long frame = frames_.load();
    std::memcpy(w.key, key, sizeof(key));
    w.item = item;
    w.ped = ped;
    w.until = frame + 360;
    w.nextAsk = frame;
    if (other != nullptr) {
        w.other = true;
        w.ref[0] = other[0];
        w.ref[1] = other[1];
    }
    wearing_ = w;
    return true;
}

// ---------- Whole looks: kept ones, and someone else's ----------

namespace {
// The kinds from this one on are hair, makeup and tattoos, not clothes.
int FirstOfTheFace() {
    int k = 0;
    while (k < GameActions::kWardrobeKindCount && std::strcmp(GameActions::kWardrobeKinds[k].label, "Hairstyles") != 0) ++k;
    return k;
}
}  // namespace

std::uintptr_t GameActions::DressedPed(std::uint64_t ref[2]) {
    float at[3] = {};
    if (!Exists(picked_) || !CoordsOf(picked_, at)) return 0;
    for (const auto& e : direct::NearbyInPool(image_.base, direct::kPedPool, at, 3.0f, {}, 16)) {
        std::uint64_t found[2] = {};
        if (!HandleOf(e.entity, found) || found[1] != picked_[1]) continue;
        ref[0] = picked_[0];
        ref[1] = picked_[1];
        return e.entity;
    }
    return 0;
}

void GameActions::WearLook(const std::vector<std::uint32_t>& pieces) {
    AcquireSRWLockExclusive(&lock_);
    lookWant_ = pieces;
    ReleaseSRWLockExclusive(&lock_);
    Extra(ExtraOp::LookWear);
}

void GameActions::StartLook(std::vector<std::uint32_t> pieces, std::uintptr_t ped, const std::uint64_t* other) {
    dressing_ = Dressing{};
    dressing_.on = true;
    dressing_.ped = ped;
    dressing_.pieces = std::move(pieces);
    if (other != nullptr) {
        dressing_.other = true;
        dressing_.ref[0] = other[0];
        dressing_.ref[1] = other[1];
    }
}

// On the game's thread, inside Safely.
void GameActions::DoLook(ExtraOp op) {
    if (!CanWardrobe() || !ReadCatalog()) return Note("Wardrobe: the game's clothing catalog isn't loaded yet");
    std::uint64_t other[2] = {};
    const std::uintptr_t me = Ped();
    if (op == ExtraOp::LookCopy) {
        // Their clothes, the ones with a version for your body. Their hair and
        // face stay theirs.
        std::uintptr_t them = DressedPed(other);
        if (them == 0) them = AimedPed();
        if (them == 0 || me == 0 || !HasMetaPed(them) || !HasMetaPed(me)) return Note("Person: aim at someone first");
        std::vector<std::uint32_t> fit;
        alignas(16) std::uint8_t key[16] = {};
        for (std::uint32_t item : CatalogPieces(them)) {
            if (KindOf(item) < FirstOfTheFace() && PieceKey(me, item, key)) fit.push_back(item);
            if (wardrobeOff_) return;
        }
        if (fit.empty()) return Note("Wardrobe: nothing they wear has a version for your body");
        if (wearing_.item != 0 || dressing_.on) return Note("Wardrobe: still putting on the last piece");
        return StartLook(std::move(fit), me, nullptr);
    }
    const bool theirs = dressOther_.load();
    const std::uintptr_t ped = theirs ? DressedPed(other) : me;
    if (ped == 0 || !HasMetaPed(ped)) return Note(theirs ? "Person: aim at someone first" : "Wardrobe: your character can't change clothes now");
    if (op == ExtraOp::LookRead) {
        Answer answer;
        answer.what = op;
        answer.fitted = CatalogPieces(ped);
        answer.ok = !answer.fitted.empty();
        return Tell(std::move(answer));
    }
    std::vector<std::uint32_t> want;
    AcquireSRWLockExclusive(&lock_);
    want.swap(lookWant_);
    ReleaseSRWLockExclusive(&lock_);
    if (want.empty()) return;
    if (wearing_.item != 0 || dressing_.on) return Note("Wardrobe: still putting on the last piece");
    StartLook(std::move(want), ped, theirs ? other : nullptr);
}

// The next piece of a look once the one before is on; at the end, the clothes
// that aren't part of it come off (never what's on the face or the hair).
void GameActions::StepDressing() {
    Dressing& d = dressing_;
    if (!d.on || wearing_.item != 0) return;
    const bool there = d.other ? Exists(d.ref) && direct::InPool(image_.base, direct::kPedPool, d.ped) : Ped() == d.ped;
    if (!there || wardrobeOff_) {
        d = Dressing{};
        return;
    }
    while (d.at < d.pieces.size()) {
        const std::uint32_t item = d.pieces[d.at++];
        const std::vector<std::uint32_t> worn = CatalogPieces(d.ped);
        if (std::find(worn.begin(), worn.end(), item) != worn.end()) {
            ++d.worn;
            continue;
        }
        if (BeginPiece(item, d.ped, d.other ? d.ref : nullptr)) return;
        if (wardrobeOff_) {
            d = Dressing{};
            return;
        }
    }
    const bool any = d.worn > 0;
    for (std::uint32_t item : any ? CatalogPieces(d.ped) : std::vector<std::uint32_t>{}) {
        if (KindOf(item) >= FirstOfTheFace() || std::find(d.pieces.begin(), d.pieces.end(), item) != d.pieces.end()) continue;
        if (!TakeOffPiece(d.ped, item)) break;
    }
    Note("Outfit pieces put on (of)", d.worn, static_cast<long long>(d.pieces.size()));
    Note(any ? "Wardrobe: the outfit is on" : "Wardrobe: the game refused that outfit");
    SendWorn(d.ped);
    d = Dressing{};
}

}  // namespace vicex::gta6
