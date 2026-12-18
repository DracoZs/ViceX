// Jason's and Lucia's training (strength, cardio and focus, as the phone's
// fitness app shows them), read and set on the game's thread. Where the story
// keeps it and what goes with a level (the body's muscle, ten more health or
// stamina) come from Kerosene's documented notes
// (docs/v2/12-kerosene-audit.md); the code is ViceX's own. The story scripts'
// memory is only searched when asked, a megabyte each update, and a value is
// only written over the bytes that were just read there.
#include <algorithm>
#include <array>
#include <vector>

#include "gta6/GameActions.h"
#include "gta6/GameHelpers.h"

namespace vicex::gta6 {
using namespace help;
namespace {

constexpr std::uint64_t kStatValid = 0xE368BC003B701E68;     // STAT_ID_IS_VALID(id*)
constexpr std::uint64_t kStatGet = 0x37FD10C1898043D5;       // STAT_ID_GET_INT(id*, out*)
constexpr std::uint64_t kStatSet = 0x6A19A1115B220A20;       // STAT_ID_SET_INT(id*, value)
constexpr std::uint64_t kCharacterId = 0x0CDE8ACB5D22736D;   // (character hash) -> its id
constexpr std::uint64_t kAttributeGet = 0x5BEA2E0B99571F5A;  // (id, attribute) -> rank
constexpr std::uint64_t kAttributeSet = 0xC9441974E6FA0BD7;  // (id, attribute, rank)
constexpr std::uint64_t kPedRank = 0xD6FBF21F5B371DC1;       // GET_ATTRIBUTE_RANK(ped, attribute)
constexpr std::uint64_t kPedRankSet = 0xA2B82B1AA25ED1FD;    // SET_ATTRIBUTE_BASE_RANK(ped, attribute, rank)
constexpr std::uint32_t kMuscle = 29, kMostHealth = 30, kMostStamina = 31;
constexpr std::uint32_t kScope[2] = {0x25350E5C, 0xB3634B85};  // Jason's and Lucia's
constexpr std::uint32_t kSkillStat[3] = {0xBA36579A, 0x151FA137, 0xE391E9E5};

// A map of the story's scripts: who it belongs to, then entries of a key and its owner.
struct MapHead {
    std::uint64_t type;
    std::uint32_t count, room;
    std::uint64_t stride, flags, kind;
};
struct MapEntry {
    std::uint64_t bucket, key, owner;
};
struct Training {
    std::uint32_t character;
    std::int32_t body, weight, weightPoints;
    float weightChange;
    std::int32_t strength[3], cardio[3];  // level, points, workouts
    std::int32_t focus[2];                // level, points
};
static_assert(sizeof(MapHead) == 40 && sizeof(MapEntry) == 24 && sizeof(Training) == 52);

constexpr int kSkillAt[3] = {20, 32, 44};  // each one's level inside Training

int Highest(int who, int skill) { return who == 1 && skill == 0 ? 4 : 3; }

}  // namespace

bool GameActions::StoryArena(std::uintptr_t& base, std::uintptr_t& size) const {
    base = size = 0;
    if (!Get(image_.base + direct::kStoryArena, base) || !Get(image_.base + direct::kStoryArenaSize, size) || base < 0x10000 ||
        size < 4096 || size > 64u * 1024 * 1024 || base > ~size) {
        return false;
    }
    // All of it the game's own data, readable and writable.
    for (std::uintptr_t at = base; at < base + size;) {
        MEMORY_BASIC_INFORMATION region{};
        if (VirtualQuery(reinterpret_cast<const void*>(at), &region, sizeof(region)) == 0 || region.State != MEM_COMMIT ||
            region.Type == MEM_IMAGE || (region.Protect != PAGE_READWRITE && region.Protect != PAGE_WRITECOPY)) {
            return false;
        }
        at = reinterpret_cast<std::uintptr_t>(region.BaseAddress) + region.RegionSize;
    }
    return true;
}

// The address of that character's training, when everything on the way to it is as it should be.
std::uintptr_t GameActions::TrainingRecord(const TrainingPlace& place, int who) const {
    const std::uintptr_t base = training_.base, size = training_.size;
    const auto inside = [&](std::uintptr_t at, std::size_t n) { return at >= base && n <= size && at - base <= size - n; };
    const std::uint32_t character = who == 1 ? kLucia : kJason;
    MapHead head{};
    MapEntry entry{};
    if (place.map == 0 || !inside(place.map, sizeof(head)) || !Get(place.map, head) ||
        head.type != image_.base + direct::kStoryMapType || head.stride != sizeof(MapEntry) || head.count == 0 ||
        head.count > head.room || head.room > 256 || place.entry >= head.room ||
        !inside(place.map + sizeof(head), head.room * sizeof(MapEntry)) ||
        !Get(place.map + sizeof(head) + place.entry * sizeof(entry), entry) || entry.key != character || !inside(entry.owner, 0x58)) {
        return 0;
    }
    std::uint32_t is = 0, index = 0, scope = 0;
    std::uintptr_t physique = 0;
    Training t{};
    if (!Get(entry.owner + 0x0C, is) || !Get(entry.owner + 0x10, index) || !Get(entry.owner + 0x14, scope) ||
        !Get(entry.owner + 0x50, physique) || is != character || index != static_cast<std::uint32_t>(who) || scope != kScope[who] ||
        !inside(physique, 8 + sizeof(t)) || !Get(physique + 8, t) || t.character != character) {
        return 0;
    }
    const auto good = [&](const std::int32_t* v, int skill) {
        return v[0] >= 0 && v[0] <= Highest(who, skill) && v[1] >= 0 && (skill == 2 || (v[2] >= 0 && v[2] <= 3));
    };
    const bool sane = good(t.strength, 0) && good(t.cardio, 1) && good(t.focus, 2) && t.weight >= 0 && t.weight <= 3 && t.body >= 0 &&
                      t.body <= 4 * Highest(who, 0) + 3;
    return sane ? physique + 8 : 0;
}

void GameActions::DoTraining(bool set, std::uint32_t what) {
    if (training_.on) return;
    if (SwitchingNow()) return Note("Training: wait for the game to finish loading");
    std::uintptr_t base = 0, size = 0;
    if (!StoryArena(base, size)) return Note("Training: the story isn't loaded yet");
    if (base != training_.base || size != training_.size) {
        training_ = {};
        training_.base = base;
        training_.size = size;
    }
    training_.set = what;
    training_.wantSet = set;
    if (TrainingRecord(training_.bound[0], 0) != 0 || TrainingRecord(training_.bound[1], 1) != 0) return TellTraining();
    training_.found = {};
    training_.doubtful = {};
    training_.at = 0;
    training_.on = true;
}

void GameActions::StepTraining() {
    if (!training_.on) return;
    static std::vector<std::uint64_t> piece;
    constexpr std::size_t kPiece = 64 * 1024;
    piece.resize(kPiece / 8);
    const std::uint64_t type = image_.base + direct::kStoryMapType;
    for (int i = 0; i < 16 && training_.at < training_.size; ++i) {
        const std::size_t n = static_cast<std::size_t>(std::min<std::uintptr_t>(kPiece, training_.size - training_.at));
        const std::uintptr_t from = training_.base + training_.at;
        if (ReadMemory(from, piece.data(), n) != n) {
            training_ = {};
            return Note("Training: the story's memory moved; try again");
        }
        for (std::size_t w = 0; w < n / 8; ++w) {
            if (piece[w] != type) continue;
            TrainingPlace place{from + w * 8, 0};
            for (; place.entry < 256; ++place.entry) {
                for (int who = 0; who < 2; ++who) {
                    const std::uintptr_t record = TrainingRecord(place, who);
                    if (record == 0) continue;
                    auto& found = training_.found[static_cast<std::size_t>(who)];
                    if (found.map != 0 && TrainingRecord(found, who) != record) training_.doubtful[static_cast<std::size_t>(who)] = true;
                    found = place;
                }
                MapHead head{};
                if (!Get(place.map, head) || place.entry + 1 >= head.room) break;
            }
        }
        training_.at += n;
    }
    if (training_.at < training_.size) return;
    training_.on = false;
    for (std::size_t who = 0; who < 2; ++who) training_.bound[who] = training_.doubtful[who] ? TrainingPlace{} : training_.found[who];
    TellTraining();
}

// The change waiting, if there's one, then every level to the menu.
void GameActions::TellTraining() {
    Answer answer;
    answer.what = ExtraOp::TrainingRead;
    if (training_.wantSet) {
        training_.wantSet = false;
        const int who = static_cast<int>(training_.set >> 16), skill = static_cast<int>(training_.set >> 8 & 0xFF),
                  level = static_cast<int>(training_.set & 0xFF);
        const bool ok = who < 2 && skill < 3 && level <= Highest(who, skill) && WriteTraining(who, skill, level);
        Note(ok ? "Training: set. Your body changes after you save and load" : "Training: the game doesn't have that one now");
    }
    for (int who = 0; who < 2; ++who) {
        const std::uintptr_t record = TrainingRecord(training_.bound[static_cast<std::size_t>(who)], who);
        for (int at : kSkillAt) {
            std::uint32_t level = ~0u;
            if (record != 0) {
                Get(record + static_cast<std::uintptr_t>(at), level);
                answer.ok = true;
            }
            answer.fitted.push_back(level);
        }
    }
    if (!answer.ok) Note("Training: not found in this story yet");
    Tell(std::move(answer));
}

bool GameActions::WriteTraining(int who, int skill, int level) {
    const std::uintptr_t record = TrainingRecord(training_.bound[static_cast<std::size_t>(who)], who);
    Training t{};
    if (record == 0 || !Get(record, t)) return false;
    const std::uintptr_t at = record + static_cast<std::uintptr_t>(kSkillAt[skill]);
    const std::int32_t old = skill == 0 ? t.strength[0] : skill == 1 ? t.cardio[0] : t.focus[0];
    if (old == level) return true;
    // The level, its points and workouts from the start.
    const std::int32_t fresh[3] = {level, 0, 0};
    if (!WriteMemory(at, fresh, skill == 2 ? 8 : 12)) return false;
    if (skill == 0) {
        // Four bodies for each strength, by weight; Lucia's fifth is one of its own.
        const std::int32_t body = std::min(16, 4 * level + t.weight);
        if (!WriteMemory(record + 4, &body, sizeof(body))) {
            WriteMemory(at, t.strength, 12);
            return false;
        }
    }
    SyncTraining(who, skill, old, level);
    Note("Training: level set (from, to)", old + 1, level + 1);
    return true;
}

// What the game sets along with a level: its stat, and the body's own numbers
// (muscle for strength; ten more health or stamina for each regular level).
void GameActions::SyncTraining(int who, int skill, int from, int to) {
    alignas(16) std::uint32_t id[4] = {0x29BF0DEE, kSkillStat[skill], kScope[who], ~0u};
    alignas(16) std::int64_t was[2] = {-1, 0};
    const std::uint64_t at = reinterpret_cast<std::uint64_t>(id);
    const std::uint64_t get[2] = {at, reinterpret_cast<std::uint64_t>(was)}, set[2] = {at, static_cast<std::uint32_t>(to)};
    if (HasNative(kStatValid) && HasNative(kStatSet) && Yes(kStatValid, &at, 1) && Yes(kStatGet, get, 2)) Native(kStatSet, set, 2, nullptr);
    if (skill == 2 || !HasNative(kCharacterId) || !HasNative(kAttributeGet) || !HasNative(kAttributeSet)) return;
    const std::uint32_t character = who == 1 ? kLucia : kJason;
    const std::uint64_t ask[1] = {character};
    std::uint64_t out[4] = {};
    if (!Native(kCharacterId, ask, 1, out) || static_cast<std::int32_t>(out[0]) < 0) return;
    const std::uint64_t its = out[0] & 0xFFFFFFFFu;
    Refs refs;
    const bool you = PlayerRef(refs) && CharacterOf(refs.me) == character;
    const auto rank = [&](std::uint32_t which) {
        const std::uint64_t args[2] = {its, which};
        std::uint64_t value[4] = {};
        return Native(kAttributeGet, args, 2, value) ? static_cast<std::int32_t>(value[0]) : -1;
    };
    const auto put = [&](std::uint32_t which, int value) {
        const std::uint64_t args[3] = {its, which, static_cast<std::uint32_t>(value)};
        Native(kAttributeSet, args, 3, nullptr);
        const std::uint64_t mine[4] = {refs.me[0], refs.me[1], which, static_cast<std::uint32_t>(value)};
        if (you && HasNative(kPedRank) && HasNative(kPedRankSet)) Native(kPedRankSet, mine, 4, nullptr);
    };
    if (skill == 0) {
        static constexpr int kLook[2][5] = {{40, 60, 80, 100, 100}, {40, 60, 80, 90, 100}};
        const int now = rank(kMuscle);
        if (now >= 0 && now <= 100) put(kMuscle, kLook[who][to]);
    }
    const int steps = std::min(to, 3) - std::min(from, 3);
    const std::uint32_t which = skill == 0 ? kMostHealth : kMostStamina;
    const int now = steps != 0 ? rank(which) : 0;
    if (now >= 1 && now <= 1000) put(which, std::clamp(now + steps * 10, 1, 1000));
}

}  // namespace vicex::gta6
