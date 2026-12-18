// The parts on your weapons, read and put back with a saved loadout, on the
// game's thread. How the inventory keeps them (a tree of items: a gun in the
// weapon locker, its base part in the gun's own place, the parts under that)
// and which natives read and fit them come from Kerosene's documented notes
// (docs/v2/12-kerosene-audit.md); the code is ViceX's own.
#include <algorithm>
#include <array>
#include <vector>

#include "gta6/GameActions.h"
#include "gta6/GameHelpers.h"

namespace vicex::gta6 {
using namespace help;
namespace {

constexpr std::uint64_t kInventoryOf = 0x5C09919CEC2DCB5D;   // _INVENTORY_GET_INVENTORY_ID_FROM_PED(ped) -> id
constexpr std::uint64_t kIdFromItem = 0xE7A37576779202C1;    // INVENTORY_GET_GUID_FROM_ITEMID(id, parent*, item, slot, out*)
constexpr std::uint64_t kItem = 0x3B546F7668FF1710;          // INVENTORY_GET_INVENTORY_ITEM(id, guid*, out*, 0)
constexpr std::uint64_t kChild = 0xD4C7C4BB3265B7A0;         // (id, guid*, index, out*)
constexpr std::uint64_t kEquipItem = 0x7AD89F2F8CBCEE1D;     // _INVENTORY_EQUIP_ITEM_WITH_GUID(id, guid*, on, slot)
constexpr std::uint64_t kHoldWeapon = 0xAB6883F352096D4D;    // SET_CURRENT_PED_WEAPON(ped, weapon, 1, 0, 0, 0, 0)
constexpr std::uint32_t kWardrobe = 0x350BCC77, kWardrobeSlot = 0x3DABBFA7;
constexpr std::uint32_t kCharacter = 0x4F31C2D3;             // an item for each of Jason and Lucia, their things under it
constexpr std::uint32_t kMansBody = 0x28B9713F, kWomansBody = 0xF31883A7;  // what each one's wardrobe holds
constexpr std::uint32_t kLocker[] = {0x7A78C04D, 0xB0D77466, 0x1D2757A5};  // the places of the weapons you carry
constexpr std::uint32_t kUnarmed = 0x5595784F;

// What the game's add request is filled from.
struct AddFields {
    std::uint32_t reason = 0xE4DF46D5;  // its "default"
    std::uint32_t spare[6] = {};
    std::uint32_t item = 0;
    std::int32_t count = 1;
    std::uint32_t parent[4] = {};
    std::uint32_t slot = 0, flags = 0, options = 0;
    std::uintptr_t more = 0;
};
static_assert(offsetof(AddFields, parent) == 0x24 && offsetof(AddFields, slot) == 0x34 && offsetof(AddFields, more) == 0x40);

bool IsLocker(std::uint32_t slot) { return std::find(std::begin(kLocker), std::end(kLocker), slot) != std::end(kLocker); }

}  // namespace

bool GameActions::CanGunParts() const {
    return Hooked() && HasNative(kInventoryOf) && HasNative(kIdFromItem) && HasNative(kItem) && HasNative(kChild) &&
           HasNative(kEquipItem) && HasNative(kHoldWeapon);
}

int GameActions::InventoryId() {
    Refs refs;
    std::uint64_t out[4] = {};
    if (!PlayerRef(refs) || !Native(kInventoryOf, refs.me, 2, out)) return 0;
    const auto id = static_cast<std::int32_t>(out[0]);
    return id == -1 ? 0 : id;
}

bool GameActions::ItemAt(int inventory, const ItemId& id, ItemRecord& out) {
    alignas(16) std::uint64_t guid[2] = {id[0], id[1]};
    out = {};
    const std::uint64_t args[4] = {static_cast<std::uint32_t>(inventory), reinterpret_cast<std::uint64_t>(guid),
                                   reinterpret_cast<std::uint64_t>(out.bytes), 0};
    return Yes(kItem, args, 4);
}

bool GameActions::ChildAt(int inventory, const ItemId& id, std::uint32_t child, ItemRecord& out) {
    alignas(16) std::uint64_t guid[2] = {id[0], id[1]};
    out = {};
    const std::uint64_t args[4] = {static_cast<std::uint32_t>(inventory), reinterpret_cast<std::uint64_t>(guid), child,
                                   reinterpret_cast<std::uint64_t>(out.bytes)};
    return Yes(kChild, args, 4);
}

// The item everything of the character you play hangs from: up from the
// wardrobe to the top, then the character whose wardrobe holds their body.
bool GameActions::CharacterItem(int inventory, ItemId& out) {
    alignas(16) std::uint64_t none[2] = {}, guid[4] = {};
    const std::uint64_t ask[5] = {static_cast<std::uint32_t>(inventory), reinterpret_cast<std::uint64_t>(none), kWardrobe, kWardrobeSlot,
                                  reinterpret_cast<std::uint64_t>(guid)};
    if (!Yes(kIdFromItem, ask, 5)) return false;
    ItemId top{guid[0], guid[1]};
    ItemRecord record;
    for (int i = 0; i < 8 && ItemAt(inventory, top, record); ++i) {
        ItemId parent{};
        std::memcpy(parent.data(), record.bytes + 0x14, 16);
        if (parent[0] == 0 && parent[1] == 0) break;
        top = parent;
    }
    Refs refs;
    if (!PlayerRef(refs) || !ItemAt(inventory, top, record)) return false;
    const std::size_t who = CharacterOf(refs.me) == kLucia ? 1 : 0;
    const std::uint32_t body = who == 1 ? kWomansBody : kMansBody;
    for (std::uint32_t i = 0; i < std::min<std::uint32_t>(record.Children(), 64); ++i) {
        ItemRecord character, wardrobe, piece;
        if (!ChildAt(inventory, top, i, character) || character.Item() != kCharacter) continue;
        if (characterSlot_[who] != 0) {
            if (character.Slot() != characterSlot_[who]) continue;
            out = character.Id();
            return true;
        }
        for (std::uint32_t w = 0; w < std::min<std::uint32_t>(character.Children(), 256); ++w) {
            if (!ChildAt(inventory, character.Id(), w, wardrobe) || wardrobe.Item() != kWardrobe) continue;
            for (std::uint32_t p = 0; p < wardrobe.Children(); ++p) {
                if (!ChildAt(inventory, wardrobe.Id(), p, piece) || piece.Item() != body) continue;
                characterSlot_[who] = character.Slot();
                out = character.Id();
                return true;
            }
        }
    }
    return false;
}

// The copy of the weapon you carry (there can be others put away): the one in use first.
bool GameActions::FindGun(int inventory, std::uint32_t weapon, ItemId& gun) {
    ItemId from{};
    if (!CharacterItem(inventory, from)) return false;
    struct Node {
        ItemId id;
        int depth;
    };
    std::vector<Node> todo{{from, 0}};
    int best = 0, looked = 0;
    while (!todo.empty() && looked < 12000) {
        const Node node = todo.back();
        todo.pop_back();
        ItemRecord record, child;
        if (!ItemAt(inventory, node.id, record)) continue;
        for (std::uint32_t i = 0; i < std::min<std::uint32_t>(record.Children(), 512); ++i) {
            if (!ChildAt(inventory, node.id, i, child)) continue;
            ++looked;
            if (child.Item() == weapon) {
                const int good = IsLocker(child.Slot()) ? (child.Fitted() ? 3 : 2) : 1;
                if (good > best) {
                    best = good;
                    gun = child.Id();
                }
                if (best == 3) return true;
                continue;
            }
            // The clothes are thousands and hold no weapons.
            if (child.Item() != kWardrobe && child.Children() != 0 && node.depth < 6) todo.push_back({child.Id(), node.depth + 1});
        }
    }
    return best > 0;
}

// The gun's parts and those under them, the ones nearer the gun first.
void GameActions::PartsOf(int inventory, const ItemId& gun, std::vector<GunPart>& parts) {
    parts.clear();
    std::vector<std::pair<ItemId, int>> level{{gun, 0}};
    for (std::size_t at = 0; at < level.size() && parts.size() < 256; ++at) {
        const auto [id, depth] = level[at];
        ItemRecord record, child;
        if (!ItemAt(inventory, id, record)) continue;
        for (std::uint32_t i = 0; i < std::min<std::uint32_t>(record.Children(), 128); ++i) {
            if (!ChildAt(inventory, id, i, child)) continue;
            parts.push_back({child.Item(), child.Slot(), child.Fitted(), child.Id(), id});
            if (depth < 2 && child.Children() != 0) level.emplace_back(child.Id(), depth + 1);
        }
    }
}

void GameActions::EquipItem(int inventory, const ItemId& id, bool on, std::uint32_t slot) {
    alignas(32) std::uint64_t guid[4] = {id[0], id[1], 0, 0};
    const std::uint64_t args[4] = {static_cast<std::uint32_t>(inventory), reinterpret_cast<std::uint64_t>(guid), on ? 1u : 0u, on ? slot : 0u};
    Native(kEquipItem, args, 4, nullptr);
}

// Each weapon's fitted parts as weapon, slot, part.
void GameActions::ReadLoadoutParts(const std::vector<std::uint32_t>& weapons, std::vector<std::uint32_t>& out) {
    out.clear();
    const int inventory = CanGunParts() ? InventoryId() : 0;
    if (inventory == 0) return;
    std::vector<GunPart> parts;
    for (std::uint32_t weapon : weapons) {
        ItemId gun{};
        if (!FindGun(inventory, weapon, gun)) continue;
        PartsOf(inventory, gun, parts);
        for (const GunPart& part : parts) {
            if (!part.fitted || part.item == 0 || part.slot == 0 || out.size() >= 720) continue;
            out.insert(out.end(), {weapon, part.slot, part.item});
        }
    }
    Note("Saved weapons: parts read", static_cast<long long>(out.size() / 3));
}

// The part bought into a place on this gun, as the game books a purchase.
GameActions::Booked GameActions::BookPart(std::uint32_t part, std::uint32_t slot, const ItemId& gun, const std::vector<GunPart>& parts,
                                          ItemId& owner) {
    if (!CanItems()) return Booked::Failed;
    struct Job {
        GameActions* self;
        std::uint32_t part;
        Into into;
        std::int64_t given = -1;
    } job{this, part, {}, -1};
    job.into.slot = slot;
    job.into.owners.push_back(gun);
    for (const GunPart& p : parts) job.into.owners.push_back(p.id);
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            const std::uintptr_t owner = g.PlayerInventory();
            std::uint32_t id = 0, count = 0;
            std::uintptr_t inner = 0, wallet = 0;
            if (owner == 0 || !Get(owner + 0xC, id) || !Get(owner + 0x10, inner) || !Get(owner + 0x198, wallet) || !Heap(wallet)) return;
            if (g.direct_.As<std::uint32_t (*)(std::uint32_t, std::uintptr_t)>(direct::Fn::InventoryReady)(id, inner) == 0) return;
            j->given = g.PayIn(wallet, j->part, 1, 0, count, &j->into);
        },
        &job);
    owner = job.into.owner;
    if (!ok) {
        Note("Saved weapons: the game's inventory code faulted");
        return Booked::Failed;
    }
    if (job.given > 0) return Booked::Yes;
    if (owner[0] == 0 && owner[1] == 0) return Booked::NoPlace;
    return job.into.full ? Booked::Full : Booked::Failed;
}

// The part put beside the one already in that place: the game's add request,
// with the owner and the place named, under the inventories' lock.
bool GameActions::AddBeside(int inventory, std::uint32_t part, std::uint32_t slot, const ItemId& owner) {
    using direct::Fn;
    if (!direct_.HasAll({Fn::InvFind, Fn::AddRequestInit, Fn::AddRequestFill, Fn::AddReasonOk, Fn::AddRequestSubmit, Fn::TxRequestFree,
                         Fn::LockEnter, Fn::LockLeave})) {
        return false;
    }
    struct Job {
        GameActions* self;
        int inventory;
        AddFields fields;
        bool locked, done;
    } job{this, inventory, {}, false, false};
    job.fields.item = part;
    job.fields.slot = slot;
    std::memcpy(job.fields.parent, owner.data(), 16);
    const bool ok = Safely(
        [](void* context) {
            auto* j = static_cast<Job*>(context);
            GameActions& g = *j->self;
            const std::uintptr_t base = g.image_.base;
            g.direct_.As<void (*)(std::uintptr_t)>(Fn::LockEnter)(base + direct::kInventoryLock);
            j->locked = true;
            std::uintptr_t manager = 0;
            std::uint32_t none = 0;
            if (!Get(base + direct::kInventories, manager) || !Heap(manager) || !Get(base + direct::kNoTransaction, none)) return;
            const std::uintptr_t found = g.direct_.As<std::uintptr_t (*)(std::uintptr_t, int)>(Fn::InvFind)(manager, j->inventory);
            if (!Heap(found) || !g.direct_.As<bool (*)(std::uint32_t)>(Fn::AddReasonOk)(j->fields.reason)) return;
            alignas(16) std::uint8_t request[0x200] = {};
            g.direct_.As<void (*)(void*)>(Fn::AddRequestInit)(request);
            g.direct_.As<void (*)(const AddFields*, void*)>(Fn::AddRequestFill)(&j->fields, request);
            std::uint32_t id = none;
            g.direct_.As<void (*)(std::uintptr_t, std::uint32_t*, const void*, bool)>(Fn::AddRequestSubmit)(found, &id, request, false);
            g.direct_.As<void (*)(void*)>(Fn::TxRequestFree)(request);
            j->done = id != none;
        },
        &job);
    if (job.locked) {
        Safely(
            [](void* context) {
                GameActions& g = *static_cast<Job*>(context)->self;
                g.direct_.As<void (*)(std::uintptr_t)>(Fn::LockLeave)(g.image_.base + direct::kInventoryLock);
            },
            &job);
    }
    if (!ok) {
        direct_.Disable(Fn::AddRequestSubmit);
        Note("Saved weapons: the game's add code faulted; it isn't used again until the game restarts");
    }
    return ok && job.done;
}

// A saved loadout's parts, one at a time once its weapons have come.
void GameActions::StepGunParts(unsigned long long frame) {
    GunWork& w = gunWork_;
    if (w.redraw != 0) {
        // Back from bare hands, so the game builds the weapon you see anew.
        if (frame < w.next) return;
        Refs refs;
        if (PlayerRef(refs)) {
            const std::uint64_t hold[8] = {refs.me[0], refs.me[1], w.redraw, 1, 0, 0, 0, 0};
            Native(kHoldWeapon, hold, 8, nullptr);
        }
        w = {};
        return;
    }
    if (w.at >= w.want.size() || frame < w.next || weaponAt_ < weaponQueue_.size() || loadoutAt_ != 0) return;
    const int inventory = CanGunParts() ? InventoryId() : 0;
    if (inventory == 0 || w.at + 3 > w.want.size()) {
        w = {};
        return;
    }
    const std::uint32_t weapon = w.want[w.at], slot = w.want[w.at + 1], item = w.want[w.at + 2];
    const auto next = [&](bool fitted) {
        ++(fitted ? w.fitted : w.missed);
        w.at += 3;
        w.step = w.tries = 0;
        w.next = frame + 2;
        if (w.at < w.want.size()) return;
        Note("Saved weapons: parts on, and not", w.fitted, w.missed);
        Note(w.missed == 0 ? "Saved weapons: their parts are on" : "Saved weapons: the game refused some of their parts");
        const std::uint32_t held = WeaponInHand();
        Refs refs;
        if (w.fitted > 0 && held != 0 && held != kUnarmed && std::find(w.want.begin(), w.want.end(), held) != w.want.end() &&
            PlayerRef(refs)) {
            const std::uint64_t hold[8] = {refs.me[0], refs.me[1], kUnarmed, 1, 0, 0, 0, 0};
            Native(kHoldWeapon, hold, 8, nullptr);
            w.redraw = held;
            w.next = frame + 4;
        } else {
            w = {};
        }
    };
    if (w.weapon != weapon) {
        if (!FindGun(inventory, weapon, w.gun)) {
            w.next = frame + 20;
            if (++w.tries < 10) return;
            // It never came: its parts are left out.
            while (w.at + 3 < w.want.size() && w.want[w.at + 3] == weapon) {
                w.at += 3;
                ++w.missed;
            }
            return next(false);
        }
        w.weapon = weapon;
        w.tries = 0;
    }
    std::vector<GunPart> parts;
    PartsOf(inventory, w.gun, parts);
    const GunPart* there = nullptr;
    for (const GunPart& p : parts) {
        if (p.item == item && p.slot == slot && (there == nullptr || (p.fitted && !there->fitted))) there = &p;
    }
    if (there != nullptr && there->fitted) {
        // One part to a place: the one it replaced comes off.
        for (const GunPart& p : parts) {
            if (p.fitted && p.slot == slot && p.id != there->id && p.parent == there->parent) EquipItem(inventory, p.id, false, 0);
        }
        return next(true);
    }
    if (there != nullptr) {
        if (w.step != 2) {
            w.step = 2;
            w.tries = 0;
            EquipItem(inventory, there->id, true, slot);
        }
        w.next = frame + 3;
        if (++w.tries > 12) return next(false);
        return;
    }
    if (w.step == 1) {  // booked: it comes a few updates later
        w.next = frame + 4;
        if (++w.tries > 25) return next(false);
        return;
    }
    ItemId owner{};
    const Booked booked = BookPart(item, slot, w.gun, parts, owner);
    if (booked != Booked::Yes && !(booked == Booked::Full && AddBeside(inventory, item, slot, owner))) return next(false);
    w.step = 1;
    w.tries = 0;
    w.next = frame + 2;
}

}  // namespace vicex::gta6
