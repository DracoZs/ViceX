#include "gta6/GameActions.h"
#include "gta6/Angles.h"
#include "gta6/HostJump.h"
#include "gta6/ImportSlots.h"
#include "gta6/ScriptStub.h"
#include "gta6/Temperament.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>

namespace vicex::gta6 {

namespace {

// How a place's site is read from where its pattern was found.
enum class Take : std::uint8_t {
    At,      // the address `a` bytes into the pattern
    Back,    // `a` bytes before the pattern: its function's start (a multiple of 16)
    Rel,     // where the 32-bit displacement at `a` points, counted from `b`
    Number,  // the 32-bit number at `a`
};

struct Taken {
    Site site;
    Take take;
    int a;
    int b;
};

struct Place {
    const char* what;
    const char* pattern;
    std::vector<Taken> takes;
};

// The places, as the mandy project documented them for build 1.0.2.1 (`??`:
// any byte, what another build may change).
const std::vector<Place>& Places() {
    static const std::vector<Place> kPlaces{
        {"the update step that reads typed cheats",
         // sub rsp,28h; call +7; mov al,1; add rsp,28h; ret; push rsi; push rdi; push rbx; sub rsp,30h; mov esi,[..
         "48 83 EC 28 E8 07 00 00 00 B0 01 48 83 C4 28 C3 56 57 53 48 83 EC 30 8B 35",
         {{Site::HookCall, Take::At, 4, 0}, {Site::CheatsUpdate, Take::At, 16, 0}}},
        {"the deferred call of a typed cheat",
         // mov ecx,4; lea r9,[copy]; mov byte [x],1; mov [rdx],rax; mov [rdx+8],r8; lea r8,[..]; mov [rdx+10h],r9;
         // mov dword [rax],0; mov [rdx+18h],r8; call defer
         "B9 04 00 00 00 4C 8D 0D ?? ?? ?? ?? C6 05 ?? ?? ?? ?? 01 48 89 02 4C 89 42 08 4C 8D 05 ?? ?? ?? ?? "
         "4C 89 4A 10 C7 00 00 00 00 00 4C 89 42 18 E8 ?? ?? ?? ??",
         {{Site::Defer, Take::Rel, 48, 52}}},
        {"the cheat dispatcher",
         // mov eax,[rcx]; lea rcx,[rax-10h]; cmp rcx,3; jae; lea rcx,[toggles]; xor byte [rax+rcx],1; ret;
         // lea rcx,[table]; jmp [rcx+rax*8]
         "8B 01 48 8D 48 F0 48 83 F9 03 73 0C 48 8D 0D ?? ?? ?? ?? 80 34 08 01 C3 48 8D 0D ?? ?? ?? ?? 48 FF 24 C1",
         {{Site::CheatDispatch, Take::At, 0, 0}, {Site::CheatTable, Take::Rel, 27, 31}}},
        {"the function that gives the player's position",
         // sub rsp,38h; mov rax,[player]; mov rdx,rcx; test rax,rax; je; vmovaps xmm0,[rax+70h]
         "48 83 EC 38 48 8B 05 ?? ?? ?? ?? 48 89 CA 48 85 C0 74 1B C5 F8 28 40 70",
         {{Site::PlayerPed, Take::Rel, 7, 11}}},
        {"the function that sets a ped's wanted level",
         // 39 bytes in: mov ebx,[rsi+9Ch]; ...; call (wanted state); test rax,rax; je; mov r12d,[rax+level]
         "8B 9E 9C 00 00 00 40 8A AC 24 ?? ?? ?? ?? 89 D7 45 89 C7 45 89 CD 89 D9 E8 ?? ?? ?? ?? 48 85 C0 "
         "0F 84 ?? ?? ?? ?? 44 8B A0 ?? ?? 00 00",
         {{Site::WantedSet, Take::Back, 39, 0},
          {Site::WantedGet, Take::Rel, 25, 29},
          {Site::WantedLevelAt, Take::Number, 41, 0}}},
        {"the function that forces a weather type",
         "56 57 48 83 EC 28 39 0D ?? ?? ?? ?? 76 ?? 89 D6 89 CF E8 ?? ?? ?? ?? 89 F2 89 F9 C7 05 ?? ?? ?? ?? "
         "00 00 00 00 83 E2 02 D1 EA E8 ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? "
         "89 3D ?? ?? ?? ?? 89 3D ?? ?? ?? ?? 89 3D ?? ?? ?? ??",
         {{Site::WeatherForce, Take::At, 0, 0}, {Site::Weather, Take::Rel, 8, 12}}},
        {"the function that lets the weather run again",
         "48 83 EC 28 C5 F0 57 C9 B9 FF FF FF FF 41 B0 01 C7 05 ?? ?? ?? ?? FF FF FF FF E8",
         {{Site::WeatherClear, Take::At, 0, 0}}},
        {"a read of the current weather type's name",
         "48 8B 0D ?? ?? ?? ?? 48 8D 54 24 ?? 66 41 B8 00 80 C5 F8 2E 05 ?? ?? ?? ?? 0F 97 C0 48 81 C6 ?? ?? ?? ?? "
         "8B 84 87 ?? ?? 00 00 48 6B C0 38 8B 04 01",
         {{Site::WeatherTypes, Take::Rel, 3, 7}}},
        {"the function that records the vehicle the player is in",
         "56 57 48 83 EC 38 48 89 CE 48 8D 0D ?? ?? ?? ?? 48 89 F2 E8 ?? ?? ?? ?? 48 85 F6 0F 84 ?? ?? ?? ?? "
         "48 89 F1 E8 ?? ?? ?? ?? 84 C0 0F 85",
         {{Site::PlayerVehicle, Take::Rel, 12, 16}}},
        {"the camera's view switch",
         // push rsi; push rdi; push rbx; sub rsp,20h; mov rsi,rcx; mov ecx,[rcx+0A4h]; mov ebx,[rsi+0A8h];
         // mov edx,ebx; call ..; mov rcx,rsi; mov edx,1; mov edi,eax; call ..; test al,al; jne ..;
         // cmp byte [rsi+0D6h],1; je ..; cmp dword [rsi+98h],2 (Kerosene's research/camera notes)
         "56 57 53 48 83 EC 20 48 89 CE 8B 89 A4 00 00 00 8B 9E A8 00 00 00 89 DA E8 ?? ?? ?? ?? 48 89 F1 "
         "BA 01 00 00 00 89 C7 E8 ?? ?? ?? ?? 84 C0 0F 85 ?? ?? ?? ?? 80 BE D6 00 00 00 01 0F 84 ?? ?? ?? ?? "
         "83 BE 98 00 00 00 02",
         {{Site::ViewSwitch, Take::At, 0, 0}}},
        {"the call of the camera's view switch",
         // mov rcx,rsi; call ..; cmp byte [..],0; jne ..; call ..; test al,al; jne ..; cmp byte [..],0; jne ..;
         // mov rcx,rsi; call <the view switch>
         "48 89 F1 E8 ?? ?? ?? ?? 80 3D ?? ?? ?? ?? 00 75 ?? E8 ?? ?? ?? ?? 84 C0 75 ?? 80 3D ?? ?? ?? ?? 00 75 ?? "
         "48 89 F1 E8",
         {{Site::ViewCall, Take::At, 38, 0}}},
        {"the snow level's update",
         // sub rsp,28h; vmovss xmm0,[override]; vxorps xmm1,xmm1,xmm1; vucomiss xmm0,xmm1; jae ..; mov ecx,[..];
         // mov rax,[..]; mov edx,-1; imul rcx,rcx,38h; mov rcx,[rax+rcx+28h]; vmovss xmm1,[rcx+1Ch] (type data's Snow)
         "48 83 EC 28 C5 FA 10 05 ?? ?? ?? ?? C5 F0 57 C9 C5 F8 2E C1 73 ?? 8B 0D ?? ?? ?? ?? 48 8B 05 ?? ?? ?? ?? "
         "BA FF FF FF FF 48 6B C9 38 48 8B 4C 08 28 C5 FA 10 49 1C",
         {{Site::SnowLevel, Take::Rel, 8, 12}}},
        {"the item catalog's lookup (item has tag)",
         // mov edx,ecx; mov rcx,[catalog]; call <find item>; test rax,rax; je ..; movzx ecx,word [rax+38h];
         // test rcx,rcx; je ..; mov rdx,[rax+30h] (the item's tags)
         "89 CA 48 8B 0D ?? ?? ?? ?? E8 ?? ?? ?? ?? 48 85 C0 74 ?? 0F B7 48 38 48 85 C9 74 ?? 48 8B 50 30",
         {{Site::ItemCatalog, Take::Rel, 5, 9}}},
        {"the function that releases the natives' lock",
         // mov rax,[rcx]; dec dword [rcx+10h]; jne; mov r8,0FFFFFFFF00000000h; lea r9d,[rax-1]; mov rdx,rax;
         // or r9,r8; lock cmpxchg [rcx],r9
         "48 8B 01 FF 49 10 75 ?? 49 B8 00 00 00 00 FF FF FF FF 44 8D 48 FF 48 89 C2 4D 09 C1 F0 4C 0F B1",
         {{Site::NativeUnlock, Take::At, 0, 0}}},
    };
    return kPlaces;
}

std::vector<int> Parse(const char* text) {
    std::vector<int> bytes;
    for (const char* p = text; *p != '\0';) {
        if (*p == ' ') {
            ++p;
            continue;
        }
        if (p[0] == '?' && p[1] == '?') {
            bytes.push_back(-1);
        } else {
            char hex[3] = {p[0], p[1], '\0'};
            bytes.push_back(static_cast<int>(std::strtoul(hex, nullptr, 16)));
        }
        p += 2;
    }
    return bytes;
}

std::uint32_t U32(const std::uint8_t* p) {
    std::uint32_t v = 0;
    std::memcpy(&v, p, sizeof(v));
    return v;
}

// The game's thread: the hook and the deferred call, through the stub.
std::atomic<GameActions*> g_actions{nullptr};
std::atomic<std::uintptr_t> g_original{0};

using UpdateFn = void (*)(void*, void*, void*, void*);
using DeferFn = void (*)(std::uint32_t, const void*);

extern "C" void ViceXUpdateHook(void* a, void* b, void* c, void* d) {
    GameActions* self = g_actions.load();
    if (self != nullptr) {
        self->OnUpdate(a, b, c, d);
    } else if (const auto original = g_original.load()) {
        reinterpret_cast<UpdateFn>(original)(a, b, c, d);
    }
}

extern "C" void ViceXDeferred(void*) {
    if (GameActions* self = g_actions.load()) self->OnDeferred();
}

// Called from the start of PLAYER_PED_ID's handler, in whichever of the
// game's script threads called it.
extern "C" void ViceXScript() {
    if (GameActions* self = g_actions.load()) self->OnScript();
}

// ViceHook's script of ViceX's (ViceHookBridge), the same work.
void ViceXViceHookScript() {
    if (GameActions* self = g_actions.load()) self->OnScript();
}

// The stub, near the game's code (a call reaches 2 GB): the hook's entry,
// the deferred call's function and a function that does nothing, each
// through a pointer ViceX clears when it stops, so a call that comes late
// does nothing of ViceX's (and the update still runs).
constexpr std::size_t kStubSize = 0x1000;
constexpr std::size_t kEntryAt = 0x00;
constexpr std::size_t kDeferredAt = 0x20;
constexpr std::size_t kNothingAt = 0x40;
constexpr std::size_t kHookSlot = 0x80;
constexpr std::size_t kOriginalSlot = 0x88;
constexpr std::size_t kDeferredSlot = 0x90;

void WriteStub(std::uint8_t* s) {
    std::memset(s, 0xCC, 0x80);
    // mov rax,[hook]; test rax,rax; jnz +7; mov rax,[original]; jmp rax
    const std::uint8_t entry[] = {0x48, 0x8B, 0x05, 0, 0, 0, 0, 0x48, 0x85, 0xC0, 0x75, 0x07,
                                  0x48, 0x8B, 0x05, 0, 0, 0, 0, 0xFF, 0xE0};
    std::memcpy(s + kEntryAt, entry, sizeof(entry));
    PutRel(s, kEntryAt + 3, kEntryAt + 7, kHookSlot);
    PutRel(s, kEntryAt + 15, kEntryAt + 19, kOriginalSlot);
    // mov rax,[deferred]; test rax,rax; jz +2; jmp rax; ret
    const std::uint8_t deferred[] = {0x48, 0x8B, 0x05, 0, 0, 0, 0, 0x48, 0x85, 0xC0, 0x74, 0x02, 0xFF, 0xE0, 0xC3};
    std::memcpy(s + kDeferredAt, deferred, sizeof(deferred));
    PutRel(s, kDeferredAt + 3, kDeferredAt + 7, kDeferredSlot);
    s[kNothingAt] = 0xC3;
}

void SetSlot(std::uint8_t* stub, std::size_t slot, std::uintptr_t value) {
    reinterpret_cast<std::atomic<std::uintptr_t>*>(stub + slot)->store(value);
}

// Free memory within reach of `site` (±2 GB less a margin), for the stub.
std::uint8_t* AllocateNear(std::uintptr_t site) {
    SYSTEM_INFO info{};
    GetSystemInfo(&info);
    const std::uintptr_t granularity = info.dwAllocationGranularity;
    const std::uintptr_t reach = 0x7FF00000;
    const std::uintptr_t low = site > reach ? site - reach : granularity;
    const std::uintptr_t high = site + reach;
    MEMORY_BASIC_INFORMATION m{};
    for (std::uintptr_t at = low; at < high;) {
        if (VirtualQuery(reinterpret_cast<void*>(at), &m, sizeof(m)) == 0) break;
        const auto start = reinterpret_cast<std::uintptr_t>(m.BaseAddress);
        const std::uintptr_t end = start + m.RegionSize;
        if (m.State == MEM_FREE) {
            const std::uintptr_t aligned = (std::max(start, low) + granularity - 1) & ~(granularity - 1);
            if (aligned + kStubSize <= end && aligned + kStubSize < high) {
                if (void* p = VirtualAlloc(reinterpret_cast<void*>(aligned), kStubSize, MEM_RESERVE | MEM_COMMIT,
                                           PAGE_EXECUTE_READWRITE)) {
                    return static_cast<std::uint8_t*>(p);
                }
            }
        }
        if (end <= at) break;
        at = end;
    }
    return nullptr;
}

// Writes the 4 bytes of a call's displacement at `at` in one store, when
// they sit in one aligned 8 or 16 bytes; expects `before` there.
bool SwapRel32(std::uintptr_t at, std::int32_t before, std::int32_t after) {
    DWORD old = 0;
    if (!VirtualProtect(reinterpret_cast<void*>(at & ~std::uintptr_t{0xF}), 32, PAGE_EXECUTE_READWRITE, &old)) return false;
    bool done = false;
    const std::uintptr_t q8 = at & ~std::uintptr_t{7};
    const std::uintptr_t q16 = at & ~std::uintptr_t{15};
    if (at + 4 <= q8 + 8) {
        auto* p = reinterpret_cast<volatile LONG64*>(q8);
        const LONG64 now = *p;
        std::int32_t current = 0;
        std::memcpy(&current, reinterpret_cast<const std::uint8_t*>(&now) + (at - q8), 4);
        if (current == before) {
            LONG64 next = now;
            std::memcpy(reinterpret_cast<std::uint8_t*>(&next) + (at - q8), &after, 4);
            done = InterlockedCompareExchange64(p, next, now) == now;
        }
    } else if (at + 4 <= q16 + 16) {
        alignas(16) LONG64 now[2];
        std::memcpy(now, reinterpret_cast<const void*>(q16), 16);
        std::int32_t current = 0;
        std::memcpy(&current, reinterpret_cast<const std::uint8_t*>(now) + (at - q16), 4);
        if (current == before) {
            alignas(16) LONG64 next[2] = {now[0], now[1]};
            std::memcpy(reinterpret_cast<std::uint8_t*>(next) + (at - q16), &after, 4);
            done = InterlockedCompareExchange128(reinterpret_cast<volatile LONG64*>(q16), next[1], next[0], now) != 0;
        }
    }
    VirtualProtect(reinterpret_cast<void*>(at & ~std::uintptr_t{0xF}), 32, old, &old);
    FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(at), 4);
    return done;
}

struct Closure {
    const void* data;
    const void* call;
    const void* copy;
    const void* drop;
};

// A native's call context, as its handler reads it.
struct alignas(16) Slots {
    std::uint64_t v[32];
};
struct CallContext {
    std::uint64_t* args;
    std::uint64_t* ret;
    std::int32_t count;
    std::uint32_t rest[23];
};
using NativeFn = void (*)(CallContext*);

std::uint32_t g_ticket = 0;

// Keeps up god mode this many updates apart, and looks at the wanted level
// this often (the update runs about 30 times a second).
constexpr unsigned long long kGodEvery = 60;
constexpr unsigned long long kWantedEvery = 15;
constexpr unsigned long long kWaypointEvery = 30;

std::uint64_t FloatBits(float f) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &f, sizeof(bits));
    return bits;
}

// A float a native returned or took: the low (half 0) or high half of a slot.
float AsFloat(std::uint64_t slot, int half = 0) {
    const auto bits = static_cast<std::uint32_t>(half == 0 ? slot : slot >> 32);
    float f = 0.0f;
    std::memcpy(&f, &bits, sizeof(f));
    return f;
}

// A number a native returned, as an int or as a float's bits (health is
// either, depending on the native); -1 when it's neither.
float AsNumber(std::uint64_t slot) {
    const auto i = static_cast<std::int32_t>(slot);
    if (i >= 0 && i <= 1000000) return static_cast<float>(i);
    const float f = AsFloat(slot);
    return std::isfinite(f) && f >= 0.0f && f <= 1000000.0f ? f : -1.0f;
}

// A place as natives take it: x and y in one slot, z in the next.
std::uint64_t PackXy(float x, float y) { return FloatBits(x) | FloatBits(y) << 32; }

bool Sane(const float at[3]) {
    for (int i = 0; i < 3; ++i) {
        if (!std::isfinite(at[i]) || std::fabs(at[i]) > 100000.0f) return false;
    }
    return true;
}

// The game's wallet and paint code, where worldsmith (by its author's leave)
// calls it; build 1.0.2.1. Each place is checked by its code bytes first.
//
// Cash: a character's inventory owner comes from its ped's id; the wallet is
// at +0x198 of it. The add takes (wallet, &transaction, kind, amount, reason,
// &flag): an amount of 0 or less only writes the "no transaction" id, and a
// different id back means the game took the money.
// The game's own remove-part native, as its scripts take trackers off (Pay
// 'n' Spray), with each tracker item. The method Kerosene 0.9.2 documents
// (MIT; ViceX's code is its own). Where it doesn't: worldsmith's way, below.
constexpr std::uint64_t kRemoveVehiclePart = 0xBAF45734DD937C4Eull;  // (vehicle, u32 item)
// basic, integrated, advanced and military trackers, and a fifth (VISE's list)
constexpr std::uint32_t kTrackerItems[] = {0x8BC8BE8Du, 0x3A402C7Eu, 0xBCD8A25Fu, 0x6CFDDD3Eu, 0x2147F71Cu};

constexpr std::uint32_t kAddCashRva = 0x11FC930;
constexpr std::uint32_t kInventoryOwnerRva = 0x50AB0D0;
constexpr std::uint32_t kNoTransactionRva = 0xAB3CD80;
constexpr std::uint32_t kWalletAt = 0x198;
constexpr std::uint32_t kCashKind = 0x7C407083;
constexpr std::uint32_t kCashReason = 0xBC9403C8;
// "test r9,r9; jg <add>; mov eax,[rip -> kNoTransactionRva]; mov [rdx],eax; ret"
constexpr const char* kAddCashCode = "4D 85 C9 0F 8F ?? ?? ?? ?? 8B 05 41 04 94 09 89 02 C3";
// "sub rsp,28h; call <lookup>; test rax,rax; je; mov rax,[rax+18h]; add rsp,28h; ret"
constexpr const char* kInventoryOwnerCode = "48 83 EC 28 E8 ?? ?? ?? ?? 48 85 C0 74 09 48 8B 40 18 48 83 C4 28 C3";
// Paint: the body of a vehicle is at +0x28 of it; its paint is the body's
// extension 0x15, which keeps the primary colour as three floats (0 to 1) at
// +0x124 and the secondary at +0x134.
constexpr std::uint32_t kPaintRva = 0x4F56F90;
constexpr std::uint32_t kBodyAt = 0x28;
constexpr std::uint32_t kPrimaryAt = 0x124;
constexpr std::uint32_t kSecondaryAt = 0x134;
// "add rcx,18h; mov edx,15h; jmp <extension>"
constexpr const char* kPaintCode = "48 83 C1 18 BA 15 00 00 00 E9";

// Trackers: a vehicle's item container comes from its id; it lists its items
// (count at +0x304, pointers at +0x308). An item's key is at +0x20 and its
// handle at +0xC of the object at +0x10. The removal takes (container,
// handle); worldsmith then tells the game with (container+0x10, vehicle, 0xB,
// container+0x60).
constexpr std::uint32_t kVehicleItemsRva = 0x4E68150;
constexpr std::uint32_t kRemoveItemRva = 0x4691A0;
constexpr std::uint32_t kItemsChangedRva = 0x82C970;
constexpr std::uint32_t kItemCountAt = 0x304, kItemsAt = 0x308;
// "mov eax,ecx; and eax,3E0000h; cmp eax,40000h; jne"
constexpr const char* kVehicleItemsCode = "89 C8 25 00 00 3E 00 3D 00 00 04 00 75";
// "push r15 ... sub rsp,68h; mov r12d,[rcx+304h]"
constexpr const char* kRemoveItemCode = "41 57 41 56 41 55 41 54 56 57 55 53 48 83 EC 68 44 8B A1 04 03 00 00";
// "push rbp; push r15 ... mov eax,1038h; call"
constexpr const char* kItemsChangedCode = "55 41 57 41 56 41 55 41 54 56 57 53 B8 38 10 00 00 E8";

// Make it mine, as worldsmith does it. A character's inventory keeps its items
// in a table at [inventory+0x10]: groups of 16 at +0x68 (how many at +0x60),
// 0x190 bytes each: 16 control bytes (high bit: empty), then 16 entries of
// 0x18 bytes, the item's pointer 0x10 into each. An item's key is the 16 bytes
// at +0x20, its parent item at +0x30, its type at +8 of the object at +0x38,
// its slot at +0x40, and a car record's data the 0x38 bytes at +0x50 (whose
// character at +8 of them, the car's id at +0xC), active or parked at +0x44.
// An item is made or dropped in a transaction of the inventory:
// begin(inventory, reason, 0, 0); then request(...) and add(transaction,
// request, 0), and the request's end; or drop(transaction, op, 0); then
// commit(inventory, &0, &transaction). The item shows up a little later.
constexpr std::uint32_t kStoreAt = 0x10, kGroupsAt = 0x60, kTableAt = 0x68, kGroupSize = 0x190;
constexpr std::uint32_t kKeyAt = 0x20, kParentAt = 0x30, kTypeAt = 0x38, kSlotAt = 0x40, kActiveAt = 0x44, kDataAt = 0x50;
constexpr std::uint32_t kBeginRva = 0x2EC2410, kRequestRva = 0x2EBA520, kAddRequestRva = 0x15A4F20;
constexpr std::uint32_t kEndRequestRva = 0xBFE920, kCommitRva = 0xDAABA0, kDropRva = 0x1D82990;
constexpr std::uint32_t kMakeReason = 0xBC9403C8, kDropReason = 0x3B8F078A;
// "sub rsp,28h; mov eax,edx; lea rdx,[rsp+27h]; mov [rdx],r8b; mov r8d,eax; call"
constexpr const char* kBeginCode = "48 83 EC 28 89 D0 48 8D 54 24 27 44 88 02 41 89 C0 E8";
// "push r15 ... sub rsp,148h; mov r10d,[rsp+1B0h]; mov rsi,rcx; mov rcx,[rsp+1B8h]"
constexpr const char* kRequestCode = "41 57 41 56 56 57 55 53 48 81 EC 48 01 00 00 44 8B 94 24 B0 01 00 00 48 89 CE 48 8B 8C 24 B8 01 00 00";
// "push r14 ... sub rsp,218h; lea rbx,[rsp+30h]; mov rsi,rcx; lea rdi,[rsp+2Fh]"
constexpr const char* kAddRequestCode = "41 56 56 57 53 48 81 EC 18 02 00 00 48 8D 5C 24 30 48 89 CE 48 8D 7C 24 2F";
// "push r15 ... sub rsp,20h; lea rax,[vtable]; mov rsi,rcx; mov [rcx],rax; xor eax,eax"
constexpr const char* kEndRequestCode = "41 57 41 56 56 57 53 48 83 EC 20 48 8D 05 ?? ?? ?? ?? 48 89 CE 48 89 01 31 C0 89 41 08";
// "push rsi ... sub rsp,20h; mov rsi,rdx; mov rdx,[r8]; lea rbx,[...]; test rdx,rdx; je; cmp dword [rdx+16Ch],0"
constexpr const char* kCommitCode = "56 57 53 48 83 EC 20 48 89 D6 49 8B 10 48 8D 1D ?? ?? ?? ?? 48 85 D2 74 1F 83 BA 6C 01 00 00 00";
// "push r14 ... sub rsp,68h; lea rax,[rsp+2Fh]; mov rsi,rcx; mov [rax],r8b; lea r8,[rsp+30h]; mov rcx,[rdx+8]"
constexpr const char* kDropCode = "41 56 56 57 53 48 83 EC 68 48 8D 44 24 2F 48 89 CE 44 88 00 4C 8D 44 24 30 48 8B 4A 08";
// The type of the character's personal storage; the story's two characters;
// the ids worldsmith hands the character natives; the decorators on a car
// (its record id, and that it is the player's); the data's last word.
constexpr std::uint32_t kPersonalStorage = 0x9D966C16;
constexpr std::uint32_t kJason = 0x072B3FF4, kLucia = 0xD058819F;
constexpr std::uint32_t kJasonCars = 0x0D37D8C8, kLuciaCars = 0xD283E361;
constexpr std::uint32_t kRecordDecor = 0x45EEBD7D, kPlayersDecor = 0x05C88851;
constexpr std::uint32_t kRecordEnd = 0xA9A65866;
constexpr int kVehicleSlots = 40;  // "slotid_vehicle_0" to 39

// A heap pointer as the game keeps them (the check worldsmith makes).
bool Plausible(std::uintptr_t p) { return p >= 0x10000 && ((p - 0x10000) >> 16) < 0x7FFFFFFF && (p & 3) == 0; }

// Whether the code at `rva` is `pattern` (?? is any byte).
bool CodeAt(const GameImage& image, std::uint32_t rva, const char* pattern) {
    const std::vector<int> want = Parse(pattern);
    if (rva + want.size() > image.size) return false;
    std::vector<std::uint8_t> got(want.size());
    if (ReadMemory(image.base + rva, got.data(), got.size()) != got.size()) return false;
    for (std::size_t i = 0; i < want.size(); ++i) {
        if (want[i] >= 0 && got[i] != want[i]) return false;
    }
    return true;
}

}  // namespace

bool PointOnRay(const float from[3], const float dir[3], float reach, const float* floats, float out[3]) {
    const float candidates[2][3] = {{floats[0], floats[1], floats[2]}, {floats[0], floats[2], floats[4]}};
    for (const auto& c : candidates) {
        if (!std::isfinite(c[0]) || !std::isfinite(c[1]) || !std::isfinite(c[2])) continue;
        const float v[3] = {c[0] - from[0], c[1] - from[1], c[2] - from[2]};
        const float t = v[0] * dir[0] + v[1] * dir[1] + v[2] * dir[2];
        if (t < 0.3f || t > reach + 1.0f) continue;
        const float off[3] = {v[0] - t * dir[0], v[1] - t * dir[1], v[2] - t * dir[2]};
        const float miss = std::sqrt(off[0] * off[0] + off[1] * off[1] + off[2] * off[2]);
        if (miss > std::max(0.75f, t * 0.02f)) continue;
        out[0] = c[0];
        out[1] = c[1];
        out[2] = c[2];
        return true;
    }
    return false;
}

// ---------- Finding the places ----------

SiteSearch::SiteSearch() {
    for (const auto& place : Places()) {
        patterns_.push_back(Parse(place.pattern));
        longest_ = std::max(longest_, patterns_.back().size());
    }
    hits_.resize(patterns_.size());
}

void SiteSearch::Scan(const std::uint8_t* code, std::size_t size, std::size_t starts, std::uint32_t codeRva) {
    for (std::size_t p = 0; p < patterns_.size(); ++p) {
        const auto& pattern = patterns_[p];
        const int first = pattern[0];
        for (std::size_t at = 0; at < starts && at + pattern.size() <= size; ++at) {
            if (code[at] != first) continue;
            bool same = true;
            for (std::size_t i = 1; i < pattern.size() && same; ++i) same = pattern[i] < 0 || code[at + i] == pattern[i];
            if (!same) continue;
            Hit& hit = hits_[p];
            if (++hit.count == 1) {
                hit.rva = codeRva + static_cast<std::uint32_t>(at);
                hit.bytes.assign(code + at, code + at + pattern.size());
            }
        }
    }
}

void SiteSearch::Finish(std::uint32_t imageSize) {
    found_.fill(0);
    missing_.clear();
    const auto& places = Places();
    for (std::size_t p = 0; p < places.size(); ++p) {
        const Hit& hit = hits_[p];
        if (hit.count != 1) {
            missing_.push_back(std::string(places[p].what) + (hit.count == 0 ? ": not found" : ": found more than once"));
            continue;
        }
        std::array<std::uint32_t, kSiteCount> taken{};
        bool good = true;
        for (const Taken& t : places[p].takes) {
            std::uint32_t value = 0;
            switch (t.take) {
                case Take::At:
                    value = hit.rva + static_cast<std::uint32_t>(t.a);
                    break;
                case Take::Back:
                    value = hit.rva - static_cast<std::uint32_t>(t.a);
                    good = good && hit.rva > static_cast<std::uint32_t>(t.a) && value % 16 == 0;
                    break;
                case Take::Rel: {
                    const std::int64_t target = static_cast<std::int64_t>(hit.rva) + t.b +
                                                static_cast<std::int32_t>(U32(hit.bytes.data() + t.a));
                    good = good && target > 0 && target < imageSize;
                    value = static_cast<std::uint32_t>(target);
                    break;
                }
                case Take::Number:
                    value = U32(hit.bytes.data() + t.a);
                    good = good && value != 0;
                    break;
            }
            taken[static_cast<std::size_t>(t.site)] = value;
        }
        if (!good) {
            missing_.push_back(std::string(places[p].what) + ": doesn't lead where it should");
            continue;
        }
        for (const Taken& t : places[p].takes) found_[static_cast<std::size_t>(t.site)] = taken[static_cast<std::size_t>(t.site)];
    }
}

bool SiteSearch::Has(std::initializer_list<Site> sites) const {
    return std::all_of(sites.begin(), sites.end(), [this](Site s) { return Get(s) != 0; });
}

// ---------- Natives ----------

std::int64_t ErrorBlockTarget(const std::uint8_t* code, std::size_t size, std::size_t at) {
    for (std::size_t k = at + 4; k < at + 14 && k + 1 < size; ++k) {
        if (code[k] == 0x78) return static_cast<std::int64_t>(k + 2) + static_cast<std::int8_t>(code[k + 1]);
        if (code[k] == 0x0F && code[k + 1] == 0x88) {
            if (k + 6 > size) return INT64_MIN;
            return static_cast<std::int64_t>(k + 6) + static_cast<std::int32_t>(U32(code + k + 2));
        }
    }
    return INT64_MIN;
}

std::uintptr_t HandlerLock(const std::uint8_t* code, std::size_t size, std::uintptr_t address) {
    for (std::size_t at = 0; at + 7 <= size; ++at) {
        // lea r64,[rip+disp32]: REX.W (48 or 4C), 8D, a ModRM of mod 00 and r/m 101.
        if ((code[at] != 0x48 && code[at] != 0x4C) || code[at + 1] != 0x8D || (code[at + 2] & 0xC7) != 0x05) continue;
        std::int32_t disp = 0;
        std::memcpy(&disp, code + at + 3, sizeof(disp));
        for (std::size_t next = at + 7; next < at + 7 + 12 && next < size; ++next) {
            if (code[next] == 0xE8) return address + at + 7 + static_cast<std::intptr_t>(disp);
        }
    }
    return 0;
}

bool ErrorBlockHash(const std::uint8_t* b, std::uint64_t& hash) {
    // mov rax,[r] (no displacement, not rsp or rbp)
    const bool load = b[0] == 0x48 && b[1] == 0x8B && (b[2] & 0xF8) == 0 && b[2] != 4 && b[2] != 5;
    // mov r2,imm64
    const bool movabs = b[3] == 0x48 && b[4] >= 0xB8 && b[4] <= 0xBF;
    // mov [rax],r2
    const bool store = b[13] == 0x48 && b[14] == 0x89 && (b[15] & 0xC7) == 0 && (b[15] >> 3) == b[4] - 0xB8;
    if (!load || !movabs || !store) return false;
    std::memcpy(&hash, b + 5, sizeof(hash));
    return true;
}

NativeScan::NativeScan(std::vector<std::pair<std::uint32_t, std::uint32_t>> functions) : functions_(std::move(functions)) {
    std::sort(functions_.begin(), functions_.end());
}

void NativeScan::Add(std::uint64_t hash, std::uint32_t checkRva) {
    // The function holding the check, which must start at most 0x20 bytes before it.
    auto it = std::upper_bound(functions_.begin(), functions_.end(), std::make_pair(checkRva, UINT32_MAX));
    if (it == functions_.begin()) return;
    --it;
    if (checkRva >= it->second || checkRva - it->first > 0x20) return;
    list_.emplace_back(hash, it->first);
}

void NativeScan::Finish() {
    std::sort(list_.begin(), list_.end());
    list_.erase(std::unique(list_.begin(), list_.end()), list_.end());
    // A hash at two handlers names neither.
    std::vector<std::pair<std::uint64_t, std::uint32_t>> once;
    for (std::size_t i = 0; i < list_.size();) {
        std::size_t j = i + 1;
        while (j < list_.size() && list_[j].first == list_[i].first) ++j;
        if (j == i + 1) once.push_back(list_[i]);
        i = j;
    }
    list_.swap(once);
}

std::uint32_t NativeScan::Find(std::uint64_t hash) const {
    auto it = std::lower_bound(list_.begin(), list_.end(), std::make_pair(hash, std::uint32_t{0}));
    return it != list_.end() && it->first == hash ? it->second : 0;
}

// ---------- Starting and stopping ----------

bool GameActions::Start(const GameImage& image, std::vector<std::string>& log) {
    image_ = image;
    const auto sections = ReadSections(image);
    // The unwind table: where functions start, for the natives.
    std::vector<std::pair<std::uint32_t, std::uint32_t>> functions;
    for (const auto& s : sections) {
        if (std::strcmp(s.name, ".pdata") != 0) continue;
        std::vector<std::uint8_t> pdata(s.size);
        const std::size_t got = ReadMemory(image.base + s.rva, pdata.data(), pdata.size());
        for (std::size_t i = 0; i + 12 <= got; i += 12) {
            const std::uint32_t begin = U32(&pdata[i]), end = U32(&pdata[i + 4]);
            if (begin < end) functions.emplace_back(begin, end);
        }
    }
    NativeScan natives(std::move(functions));
    const std::size_t overlap = std::max<std::size_t>(sites_.Overlap(), 32);
    constexpr std::size_t kPiece = 4u << 20;
    std::vector<std::uint8_t> buffer(kPiece + overlap);
    for (const auto& s : sections) {
        if (!s.executable) continue;
        for (std::size_t off = 0; off < s.size; off += kPiece) {
            const std::size_t want = std::min(kPiece + overlap, static_cast<std::size_t>(s.size) - off);
            const std::size_t got = ReadMemory(image.base + s.rva + off, buffer.data(), want);
            const std::size_t starts = std::min(kPiece, got);
            const std::uint32_t rva = s.rva + static_cast<std::uint32_t>(off);
            sites_.Scan(buffer.data(), got, starts, rva);
            natives.Scan(buffer.data(), got, starts, rva, [&](std::uint32_t at, std::uint8_t* out) {
                return at < image.size && ReadMemory(image.base + at, out, 16) == 16;
            });
        }
    }
    sites_.Finish(image.size);
    natives.Finish();
    natives_ = natives.List();
    int used = 0;
    for (std::uint64_t hash : {native::kPlayerPedId, native::kSetEntityInvincible, native::kSetEntityCoords,
                               native::kClearPlayerWantedLevel, native::kGetEntityCoords}) {
        used += natives.Find(hash) != 0 ? 1 : 0;
    }
    log.push_back("Game actions: " + std::to_string(natives.Size()) + " natives found (" + std::to_string(used) +
                  " of the first 5 ViceX checks)");
    // The lock most handlers take first: the one to release if a native faults.
    std::vector<std::uintptr_t> locks;
    for (const auto& n : natives_) {
        std::uint8_t head[64];
        if (ReadMemory(image.base + n.second, head, sizeof(head)) != sizeof(head)) continue;
        if (const std::uintptr_t lock = HandlerLock(head, sizeof(head), image.base + n.second)) locks.push_back(lock);
    }
    std::sort(locks.begin(), locks.end());
    std::size_t most = 0;
    for (std::size_t i = 0; i < locks.size();) {
        std::size_t j = i;
        while (j < locks.size() && locks[j] == locks[i]) ++j;
        if (j - i > most) {
            most = j - i;
            nativeLock_ = locks[i];
        }
        i = j;
    }
    if (most * 2 < natives_.size() || nativeLock_ < image.base || nativeLock_ + 0x18 > image.base + image.size ||
        At(Site::NativeUnlock) == 0) {
        nativeLock_ = 0;
        log.push_back("Game actions: the natives' lock wasn't found; a native that faults would stop the game");
    } else {
        char at[24];
        std::snprintf(at, sizeof(at), "+0x%llx", static_cast<unsigned long long>(nativeLock_ - image.base));
        log.push_back(std::string("Game actions: the natives' lock is at ") + at + " (taken by " + std::to_string(most) +
                      " handlers)");
    }
    for (const auto& line : sites_.Missing()) log.push_back("Game actions: " + line);
    cashOk_ = CodeAt(image, kAddCashRva, kAddCashCode) && CodeAt(image, kInventoryOwnerRva, kInventoryOwnerCode);
    paintOk_ = CodeAt(image, kPaintRva, kPaintCode);
    trackerOk_ = CodeAt(image, kVehicleItemsRva, kVehicleItemsCode) && CodeAt(image, kRemoveItemRva, kRemoveItemCode) &&
                 CodeAt(image, kItemsChangedRva, kItemsChangedCode);
    ownOk_ = CodeAt(image, kInventoryOwnerRva, kInventoryOwnerCode) && CodeAt(image, kBeginRva, kBeginCode) &&
             CodeAt(image, kRequestRva, kRequestCode) && CodeAt(image, kAddRequestRva, kAddRequestCode) &&
             CodeAt(image, kEndRequestRva, kEndRequestCode) && CodeAt(image, kCommitRva, kCommitCode) &&
             CodeAt(image, kDropRva, kDropCode);
    for (std::uint64_t hash : {native::kGetPlayerIndex, native::kPlayerCharacterHash, native::kDecorExistOn,
                               native::kDecorGetInt, native::kDecorSetInt, native::kDecorSetBool, native::kVehicleRecord,
                               native::kCharacterVehicle, native::kCharacterVehicleState, native::kCharacterVehicleOn}) {
        ownOk_ = ownOk_ && natives.Find(hash) != 0;
    }
    if (!ownOk_) {
        log.push_back("Game actions: the inventory code or natives aren't what ViceX expects (build 1.0.2.1); "
                      "Make it mine only marks the vehicle as yours");
    }
    if (!cashOk_) log.push_back("Game actions: the wallet's code isn't where ViceX looks (build 1.0.2.1); Add cash stays off");
    if (!paintOk_) log.push_back("Game actions: the paint's code isn't where ViceX looks (build 1.0.2.1); Paint stays off");
    if (!trackerOk_) {
        log.push_back("Game actions: the item code isn't where ViceX looks (build 1.0.2.1); Remove tracker stays off");
    }
    {
        const int good = direct_.Check(image, &InHostModule);
        log.push_back("Game actions: " + std::to_string(good) + " of " + std::to_string(direct::kFnCount) +
                      " of the game's own functions are what ViceX expects (menyoo-dx12's findings, build 1.0.2.1)");
        if (good < direct::kFnCount) log.push_back("Game actions: not as expected, their options stay off: " + direct_.Missing());
        if (const std::string hosts = direct_.Hosts(); !hosts.empty()) {
            log.push_back("Game actions: the host has its own code in place of: " + hosts);
        }
    }
    if (!sites_.Has({Site::HookCall, Site::CheatsUpdate, Site::Defer})) {
        log.push_back("Game actions: the game's update or its deferred call wasn't found; they stay off");
        return false;
    }
    if (!Install()) {
        log.push_back("Game actions: couldn't hook the game's update; they stay off");
        return false;
    }
    log.push_back("Game actions: on (the game's cheat update goes through ViceX)");
    const char* spawn = CanSpawnPeople() ? "Spawn person can be asked"
                                         : "Spawn person stays off (the game's task functions aren't what ViceX expects)";
    if (scriptStub_ != nullptr) {
        log.push_back(std::string("Game actions: the script hook is on (PLAYER_PED_ID's handler") +
                      (scriptChained_ ? ", before the host's own); " : "); ") + spawn);
    } else if (viceHook_.On()) {
        const std::uint32_t v = viceHook_.Version();
        log.push_back("Game actions: ViceHook " + std::to_string(v >> 16) + "." + std::to_string((v >> 8) & 0xFF) + "." +
                      std::to_string(v & 0xFF) + " owns PLAYER_PED_ID's handler; ViceX's script work runs as a ViceHook script; " +
                      spawn);
    } else {
        log.push_back("Game actions: PLAYER_PED_ID's handler isn't what ViceX expects; no script hook, no Spawn person");
    }
    return true;
}

bool GameActions::Install() {
    callSite_ = At(Site::HookCall);
    std::uint8_t call[5] = {};
    if (ReadMemory(callSite_, call, sizeof(call)) != sizeof(call) || call[0] != 0xE8 || U32(call + 1) != 7) return false;
    std::uint8_t* stub = AllocateNear(callSite_);
    if (stub == nullptr) return false;
    WriteStub(stub);
    SetSlot(stub, kOriginalSlot, At(Site::CheatsUpdate));
    SetSlot(stub, kHookSlot, reinterpret_cast<std::uintptr_t>(&ViceXUpdateHook));
    SetSlot(stub, kDeferredSlot, reinterpret_cast<std::uintptr_t>(&ViceXDeferred));
    FlushInstructionCache(GetCurrentProcess(), stub, kStubSize);
    g_original = At(Site::CheatsUpdate);
    g_actions = this;
    const auto distance = static_cast<std::int32_t>(reinterpret_cast<std::intptr_t>(stub + kEntryAt) -
                                                    static_cast<std::intptr_t>(callSite_ + 5));
    if (!SwapRel32(callSite_ + 1, 7, distance)) {
        g_actions = nullptr;
        VirtualFree(stub, 0, MEM_RELEASE);
        return false;
    }
    stub_ = stub;
    if (!InstallScriptHook()) UseViceHook();
    FindView();
    return true;
}

// ---------- Snow level ----------
// Kerosene's method (its research/weather notes, 1.0.2.1): no weather type
// snows and no native sets the level; the game works it out every frame as
// `override >= 0 ? override : the weather's Snow`, and nothing else writes the
// override. ViceX finds it through that function's read of it.
bool GameActions::SetSnowLevel(float level) {
    const std::uintptr_t at = At(Site::SnowLevel);
    if (at == 0) return false;
    if (level < 0.0f) {
        if (!snowSet_) return true;
        snowSet_ = false;
        return WriteMemory(at, &snowBefore_, sizeof(snowBefore_));
    }
    if (!snowSet_) {
        float before = -0.01f;
        if (ReadMemory(at, &before, sizeof(before)) == sizeof(before) && before < 0.0f) snowBefore_ = before;
        snowSet_ = true;
    }
    level = std::min(level, 1.0f);
    return WriteMemory(at, &level, sizeof(level));
}

// ---------- First person ----------
// The camera component has no global; its update passes it to the view
// switch once a camera frame. For one frame the call goes through a stub that
// keeps it, then straight back. Fields: +0x98 the view (0 third person,
// 2 first person), +0xA8 the requested view (-1 none). A request of -1 never
// switches back, so going back asks for 0 first.

namespace {
constexpr std::size_t kViewCaughtAt = 32;  // in the view stub: the component
constexpr std::uintptr_t kViewNow = 0x98, kViewAsked = 0xA8;
}  // namespace

void GameActions::FindView() {
    const std::uintptr_t call = At(Site::ViewCall), target = At(Site::ViewSwitch);
    std::uint8_t bytes[5] = {};
    if (call == 0 || target == 0 || ReadMemory(call, bytes, sizeof(bytes)) != sizeof(bytes) || bytes[0] != 0xE8) return;
    const auto rel = static_cast<std::int32_t>(U32(bytes + 1));
    if (call + 5 + static_cast<std::intptr_t>(rel) != target) return;  // patched by someone else: left alone
    viewCall_ = call;
    viewRel_ = rel;
    viewOk_ = true;
}

bool GameActions::ViewCatch(bool on) {
    if (on && viewStub_ == nullptr) {
        std::uint8_t* stub = AllocateNear(viewCall_);
        if (stub == nullptr) return false;
        if (reinterpret_cast<std::intptr_t>(stub) - static_cast<std::intptr_t>(viewCall_ + 5) !=
            static_cast<std::int32_t>(reinterpret_cast<std::intptr_t>(stub) - static_cast<std::intptr_t>(viewCall_ + 5))) {
            VirtualFree(stub, 0, MEM_RELEASE);
            return false;
        }
        // mov [rip+19h],rcx; jmp [rip]; dq <the view switch>; ... dq <caught> at 32
        static constexpr std::uint8_t kCode[] = {0x48, 0x89, 0x0D, 0x19, 0x00, 0x00, 0x00, 0xFF, 0x25, 0x00, 0x00, 0x00, 0x00};
        std::memcpy(stub, kCode, sizeof(kCode));
        const std::uintptr_t target = viewCall_ + 5 + static_cast<std::intptr_t>(viewRel_);
        std::memcpy(stub + sizeof(kCode), &target, sizeof(target));
        FlushInstructionCache(GetCurrentProcess(), stub, kStubSize);
        viewStub_ = stub;
    }
    if (viewStub_ == nullptr) return false;
    const auto toStub = static_cast<std::int32_t>(reinterpret_cast<std::intptr_t>(viewStub_) - static_cast<std::intptr_t>(viewCall_ + 5));
    if (on) {
        *reinterpret_cast<volatile std::uintptr_t*>(viewStub_ + kViewCaughtAt) = 0;
        return SwapRel32(viewCall_ + 1, viewRel_, toStub);
    }
    return SwapRel32(viewCall_ + 1, toStub, viewRel_);
}

bool GameActions::ViewAlive() const {
    std::uintptr_t table = 0;
    return view_ != 0 && ReadMemory(view_, &table, sizeof(table)) == sizeof(table) && table == viewTable_;
}

void GameActions::StepView(unsigned long long frame) {
    if (!viewOk_) return;
    if (viewCatching_) {
        const std::uintptr_t got = *reinterpret_cast<volatile std::uintptr_t*>(viewStub_ + kViewCaughtAt);
        if (got == 0 && frame - viewCatchFrame_ < 60) return;
        ViewCatch(false);
        viewCatching_ = false;
        viewCaughtFrame_ = frame;
        std::uintptr_t table = 0;
        std::int32_t now = -9, asked = -9;
        if (got != 0 && ReadMemory(got, &table, sizeof(table)) == sizeof(table) && table >= image_.base &&
            table < image_.base + image_.size && ReadMemory(got + kViewNow, &now, sizeof(now)) == sizeof(now) &&
            ReadMemory(got + kViewAsked, &asked, sizeof(asked)) == sizeof(asked) && now >= 0 && now <= 3 && asked >= -1 &&
            asked <= 3) {
            if (got != view_) Note("First person: found the camera");
            view_ = got;
            viewTable_ = table;
        } else if (view_ == 0) {
            Note(got == 0 ? "First person: the camera didn't run" : "First person: the camera isn't what ViceX expects");
        }
        return;
    }
    const bool want = firstPerson_ && (firstPersonCars_ || PlayerVehicle() == 0);
    if (!want && viewState_ == 0) return;  // nothing asked: nothing done
    // Caught again every 3 s while it's on: a new character, a death or a
    // loaded save may make a new camera.
    if (want && (view_ == 0 || frame - viewCaughtFrame_ > 180)) {
        if (ViewCatch(true)) {
            viewCatching_ = true;
            viewCatchFrame_ = frame;
        } else if (view_ == 0) {
            viewOk_ = false;
            Note("First person: the camera's call couldn't be changed");
        }
        return;
    }
    if (!ViewAlive()) {
        view_ = 0;
        viewState_ = 0;
        return;
    }
    std::int32_t now = 0, asked = 0;
    ReadMemory(view_ + kViewNow, &now, sizeof(now));
    ReadMemory(view_ + kViewAsked, &asked, sizeof(asked));
    if (want) {
        const std::int32_t first = 2;
        if (asked != first) WriteMemory(view_ + kViewAsked, &first, sizeof(first));
        viewState_ = 1;
    } else if (viewState_ == 1) {
        const std::int32_t third = 0;
        WriteMemory(view_ + kViewAsked, &third, sizeof(third));
        viewState_ = 2;
        viewOffFrame_ = frame;
    } else if (viewState_ == 2 && (now != 2 || frame - viewOffFrame_ > 120)) {
        const std::int32_t none = -1;
        WriteMemory(view_ + kViewAsked, &none, sizeof(none));
        viewState_ = 0;
    }
}

void GameActions::UseViceHook() {
    const auto it = std::lower_bound(natives_.begin(), natives_.end(), std::make_pair(native::kPlayerPedId, std::uint32_t{0}));
    if (it == natives_.end() || it->first != native::kPlayerPedId) return;
    std::uint8_t first = 0;
    if (ReadMemory(image_.base + it->second, &first, sizeof(first)) != sizeof(first)) return;
    const bool there = viceHook_.Find();
    if (ChooseScriptPath(false, first, there) == ScriptPath::ViceHook) viceHook_.Start(&ViceXViceHookScript);
}

bool GameActions::InstallScriptHook() {
    const auto it = std::lower_bound(natives_.begin(), natives_.end(), std::make_pair(native::kPlayerPedId, std::uint32_t{0}));
    if (it == natives_.end() || it->first != native::kPlayerPedId) return false;
    const std::uintptr_t site = image_.base + it->second;
    std::uint64_t before = 0;
    if ((site & 7) != 0 || ReadMemory(site, &before, sizeof(before)) != sizeof(before)) return false;
    // The game's own start, or the host's jump over it: ViceX goes before the host's code and leaves it as it is.
    HostJump jump;
    if (std::memcmp(&before, kPlayerPedStart, sizeof(kPlayerPedStart)) != 0) {
        jump = ReadJump(site);
        if (jump.first == 0 || !InHostModule(jump.code)) return false;
    }
    std::uint8_t* stub = AllocateNear(site);
    if (stub == nullptr) return false;
    const std::int64_t rel = reinterpret_cast<std::intptr_t>(stub) - static_cast<std::intptr_t>(site + 5);
    if (rel != static_cast<std::int32_t>(rel)) {
        VirtualFree(stub, 0, MEM_RELEASE);
        return false;
    }
    WriteScriptStub(stub, jump.first != 0);
    SetSlot(stub, kScriptCallSlot, reinterpret_cast<std::uintptr_t>(&ViceXScript));
    SetSlot(stub, kScriptBackSlot, jump.first != 0 ? jump.first : site + sizeof(kPlayerPedStart));
    FlushInstructionCache(GetCurrentProcess(), stub, kStubSize);
    // jmp rel32 over the first five bytes, written as one aligned store.
    std::uint64_t after = before;
    auto* bytes = reinterpret_cast<std::uint8_t*>(&after);
    bytes[0] = 0xE9;
    const auto rel32 = static_cast<std::int32_t>(rel);
    std::memcpy(bytes + 1, &rel32, sizeof(rel32));
    DWORD old = 0;
    if (!VirtualProtect(reinterpret_cast<void*>(site), 8, PAGE_EXECUTE_READWRITE, &old)) {
        VirtualFree(stub, 0, MEM_RELEASE);
        return false;
    }
    const bool done = InterlockedCompareExchange64(reinterpret_cast<volatile LONG64*>(site), static_cast<LONG64>(after),
                                                   static_cast<LONG64>(before)) == static_cast<LONG64>(before);
    VirtualProtect(reinterpret_cast<void*>(site), 8, old, &old);
    FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(site), 8);
    if (!done) {
        VirtualFree(stub, 0, MEM_RELEASE);
        return false;
    }
    scriptStub_ = stub;
    scriptSite_ = site;
    scriptBefore_ = before;
    scriptAfter_ = after;
    scriptChained_ = jump.first != 0;
    return true;
}

void GameActions::Remove() {
    if (heatThread_ != nullptr) {
        stopping_ = true;
        WaitForSingleObject(heatThread_, INFINITE);
        CloseHandle(heatThread_);
        heatThread_ = nullptr;
    }
    // ViceHook drops ViceX's script before ViceX's code can go.
    viceHook_.Stop(2000);
    if (scriptStub_ != nullptr) {
        // The handler's own bytes back; a call already in the stub finds the slot empty.
        DWORD old = 0;
        if (VirtualProtect(reinterpret_cast<void*>(scriptSite_), 8, PAGE_EXECUTE_READWRITE, &old)) {
            InterlockedCompareExchange64(reinterpret_cast<volatile LONG64*>(scriptSite_), static_cast<LONG64>(scriptBefore_),
                                         static_cast<LONG64>(scriptAfter_));
            VirtualProtect(reinterpret_cast<void*>(scriptSite_), 8, old, &old);
            FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(scriptSite_), 8);
        }
        SetSlot(scriptStub_, kScriptCallSlot, 0);
        scriptStub_ = nullptr;
    }
    if (viewCatching_) ViewCatch(false);
    if (viewState_ != 0 && ViewAlive()) {
        const std::int32_t none = viewState_ == 1 ? 0 : -1;  // back to third person
        WriteMemory(view_ + kViewAsked, &none, sizeof(none));
    }
    if (stub_ == nullptr) return;
    const auto distance = static_cast<std::int32_t>(reinterpret_cast<std::intptr_t>(stub_ + kEntryAt) -
                                                    static_cast<std::intptr_t>(callSite_ + 5));
    SwapRel32(callSite_ + 1, distance, 7);
    // A call already on its way through the stub, or a deferred call still
    // queued, now does nothing of ViceX's. The stub stays: it's never freed.
    SetSlot(stub_, kHookSlot, 0);
    SetSlot(stub_, kDeferredSlot, 0);
    Sleep(50);
    for (int i = 0; i < 100 && inside_.load() != 0; ++i) Sleep(20);
    g_actions = nullptr;
    Sleep(20);
    stub_ = nullptr;
    // The game's own spread and recoil back, now that its thread no longer comes into ViceX.
    GunplayBack(true, true);
}

// ---------- Asking (any thread) ----------

bool GameActions::CanWanted() const {
    return Hooked() && sites_.Has({Site::WantedSet, Site::WantedGet, Site::WantedLevelAt, Site::PlayerPed});
}
bool GameActions::CanHeal() const { return Hooked() && sites_.Has({Site::CheatDispatch, Site::CheatTable, Site::PlayerPed}); }
bool GameActions::CanWeather() const {
    return Hooked() && sites_.Has({Site::WeatherForce, Site::WeatherClear, Site::Weather, Site::WeatherTypes});
}
bool GameActions::CanSpawn() const { return CanHeal(); }
bool GameActions::CanGod() const {
    auto has = [this](std::uint64_t h) {
        return std::binary_search(natives_.begin(), natives_.end(), std::make_pair(h, std::uint32_t{0}),
                                  [](const auto& a, const auto& b) { return a.first < b.first; });
    };
    return Hooked() && has(native::kPlayerPedId) && has(native::kSetEntityInvincible);
}
bool GameActions::CanTeleport() const {
    auto has = [this](std::uint64_t h) {
        return std::binary_search(natives_.begin(), natives_.end(), std::make_pair(h, std::uint32_t{0}),
                                  [](const auto& a, const auto& b) { return a.first < b.first; });
    };
    return Hooked() && has(native::kPlayerPedId) && has(native::kSetEntityCoords);
}
bool GameActions::CanPlayerVehicle() const { return sites_.Get(Site::PlayerVehicle) != 0; }

bool GameActions::HasNative(std::uint64_t hash) const {
    auto it = std::lower_bound(natives_.begin(), natives_.end(), std::make_pair(hash, std::uint32_t{0}));
    return Hooked() && it != natives_.end() && it->first == hash;
}

GameActions::Arg GameActions::Float(float f) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &f, sizeof(bits));
    return {Arg::Kind::Value, bits};
}

void GameActions::Call(std::uint64_t hash, std::initializer_list<Arg> args, bool log) {
    Call(hash, std::vector<Arg>(args), log);
}

bool GameActions::Refused(std::uint64_t hash) {
    if (!NeverCalled(hash)) return false;
    NoteHex("Natives: refused, it closes the game (hash)", hash, 0, 0, 0);
    return true;
}

void GameActions::Call(std::uint64_t hash, const std::vector<Arg>& args, bool log) {
    if (!HasNative(hash) || args.size() > static_cast<std::size_t>(kMostArgs) || Refused(hash)) return;
    Request r;
    r.kind = Kind::Native;
    r.call.hash = hash;
    r.call.count = static_cast<int>(args.size());
    std::copy(args.begin(), args.end(), r.call.args.begin());
    r.call.log = log;
    Ask(r);
}

void GameActions::Keep(int id, std::uint64_t hash, std::initializer_list<Arg> args, int every) {
    Keep(id, hash, std::vector<Arg>(args), every);
}

void GameActions::Keep(int id, std::uint64_t hash, const std::vector<Arg>& args, int every) {
    if (!HasNative(hash) || args.size() > static_cast<std::size_t>(kMostArgs) || id == 0 || Refused(hash)) return;
    AcquireSRWLockExclusive(&lock_);
    KeptCall* slot = nullptr;
    for (auto& k : kept_) {
        if (k.id == id) slot = &k;
    }
    for (auto& k : kept_) {
        if (slot == nullptr && k.id == 0) slot = &k;
    }
    if (slot != nullptr) {
        const bool fresh = slot->id != id;
        slot->id = id;
        slot->call.hash = hash;
        slot->call.count = static_cast<int>(args.size());
        std::copy(args.begin(), args.end(), slot->call.args.begin());
        slot->every = std::max(1, every);
        if (fresh) slot->last = 0;
    }
    int count = 0;
    for (const auto& k : kept_) count += k.id != 0 ? 1 : 0;
    keptCount_ = count;
    ReleaseSRWLockExclusive(&lock_);
}

void GameActions::Stop(int id) {
    AcquireSRWLockExclusive(&lock_);
    int count = 0;
    for (auto& k : kept_) {
        if (k.id == id) k.id = 0;
        count += k.id != 0 ? 1 : 0;
    }
    keptCount_ = count;
    ReleaseSRWLockExclusive(&lock_);
}

bool GameActions::Kept(int id) {
    AcquireSRWLockShared(&lock_);
    bool found = false;
    for (const auto& k : kept_) found = found || k.id == id;
    ReleaseSRWLockShared(&lock_);
    return found;
}

void GameActions::Info() {
    Request r;
    r.kind = Kind::Info;
    Ask(r);
}

void GameActions::Ask(const Request& request) {
    AcquireSRWLockExclusive(&lock_);
    if (queued_ < queue_.size()) queue_[queued_++] = request;
    ReleaseSRWLockExclusive(&lock_);
}

void GameActions::SetWanted(int level) {
    Request r;
    r.kind = Kind::Wanted;
    r.number = std::clamp(level, 0, 5);
    Ask(r);
}

void GameActions::KeepWantedAt(int level) { keepWanted_ = level < 0 ? -1 : std::min(level, 5); }

void GameActions::Watch(float range, bool people, bool vehicles) {
    if (!Recent(watchAt_)) {
        // What was seen before the last pause isn't shown again.
        AcquireSRWLockExclusive(&lock_);
        seen_.clear();
        ReleaseSRWLockExclusive(&lock_);
    }
    watchRange_ = range;
    watchWhat_ = (people ? 1 : 0) | (vehicles ? 2 : 0);
    watchAt_ = GetTickCount64();
}

void GameActions::TakeSeen(std::vector<Seen>& out, float aspect) {
    AcquireSRWLockShared(&lock_);
    out = seen_;
    ReleaseSRWLockShared(&lock_);
    // Each put on the screen again from where it is now and where the camera
    // is now, so the boxes keep up with the game between looks.
    direct::Camera camera;
    if (aspect <= 0.0f || out.empty() || !direct::ReadCamera(image_.base, camera)) return;
    for (Seen& s : out) {
        float at[3];
        if (s.entity == 0 || !direct::EntityPosition(s.entity, at)) continue;
        // A person's position is their hips; a vehicle's its middle.
        const float top[3] = {at[0], at[1], at[2] + (s.vehicle ? 1.3f : 0.85f)};
        const float bottom[3] = {at[0], at[1], at[2] - (s.vehicle ? 0.7f : 1.0f)};
        s.onScreen = direct::ProjectPoint(camera, aspect, top, s.head) && direct::ProjectPoint(camera, aspect, bottom, s.foot);
        for (int i = 0; i < 3; ++i) s.world[i] = at[i];
    }
}

GameActions::Vitals GameActions::LastVitals() {
    AcquireSRWLockShared(&lock_);
    const Vitals v = vitals_;
    ReleaseSRWLockShared(&lock_);
    return v;
}

void GameActions::Nearby(NearbyOp op, bool vehicles, float radius) {
    Request r;
    r.kind = Kind::Nearby;
    r.number = static_cast<int>(op);
    r.value = vehicles ? 1 : 0;
    r.place[0] = radius;
    Ask(r);
}

void GameActions::Launch(float up, float forward) {
    Request r;
    r.kind = Kind::Launch;
    r.place[0] = up;
    r.place[1] = forward;
    Ask(r);
}

void GameActions::VehicleJump(float meters) {
    Request r;
    r.kind = Kind::Launch;
    r.place[0] = meters;
    r.place[2] = 1.0f;  // the vehicle, not you
    Ask(r);
}

void GameActions::RestoreVitals() {
    Request r;
    r.kind = Kind::Vitals;
    Ask(r);
}

void GameActions::SecondCharacter(bool bring) {
    Request r;
    r.kind = Kind::Second;
    r.number = bring ? 1 : 0;
    Ask(r);
}

void GameActions::BringLastVehicle() {
    Request r;
    r.kind = Kind::BringLast;
    Ask(r);
}

void GameActions::AddCash(std::uint64_t amount) {
    Request r;
    r.kind = Kind::Cash;
    r.value = amount;
    Ask(r);
}

void GameActions::RemoveTracker() {
    if (!CanRemoveTracker()) return;
    Request r;
    r.kind = Kind::Tracker;
    Ask(r);
}

void GameActions::Paint(float red, float green, float blue, bool quiet) {
    Request r;
    r.kind = Kind::Paint;
    r.place[0] = red;
    r.place[1] = green;
    r.place[2] = blue;
    r.number = quiet ? 1 : 0;
    Ask(r);
}

void GameActions::Own() {
    if (!CanOwn()) return;
    Request r;
    r.kind = Kind::Own;
    Ask(r);
}

void GameActions::SetVehicleNames(const std::vector<std::string>& names) {
    std::vector<std::pair<std::uint32_t, std::string>> byHash;
    for (const auto& name : names) {
        std::string lower = name;
        for (char& c : lower) c = c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
        byHash.emplace_back(Joaat(lower), lower);
    }
    std::sort(byHash.begin(), byHash.end());
    AcquireSRWLockExclusive(&lock_);
    vehicleNames_ = std::move(byHash);
    ReleaseSRWLockExclusive(&lock_);
}

int GameActions::WantedLevel() {
    if (frames_.load() >= wantedAskedAt_.load() + kWantedEvery) {
        wantedAskedAt_ = frames_.load();
        wantedSample_ = true;
    }
    return wanted_.load();
}

void GameActions::Heal() {
    Request r;
    r.kind = Kind::Heal;
    Ask(r);
}

void GameActions::SetGod(bool on) {
    if (on) {
        if (!god_.exchange(true)) godAt_ = 0;
    } else if (god_.exchange(false)) {
        godOffAsked_ = true;
    }
}

void GameActions::ForceWeather(std::uint32_t nameHash) {
    Request r;
    r.kind = Kind::Weather;
    r.value = nameHash;
    Ask(r);
}

void GameActions::FreeWeather() {
    Request r;
    r.kind = Kind::WeatherFree;
    Ask(r);
}

void GameActions::Teleport(float x, float y, float z) {
    Request r;
    r.kind = Kind::Teleport;
    r.place[0] = x;
    r.place[1] = y;
    r.place[2] = z;
    Ask(r);
}

void GameActions::TeleportToWaypoint() {
    Request r;
    r.kind = Kind::Waypoint;
    Ask(r);
}

void GameActions::Spawn(std::uint64_t modelKey, bool inside) {
    Request r;
    r.kind = Kind::Spawn;
    r.value = modelKey;
    r.number = inside ? 1 : 0;
    Ask(r);
}

std::uintptr_t GameActions::PlayerVehicle() const {
    std::uint64_t vehicle = 0;
    if (!CanPlayerVehicle() || ReadMemory(At(Site::PlayerVehicle), &vehicle, sizeof(vehicle)) != sizeof(vehicle)) return 0;
    return vehicle > 0x10000 ? static_cast<std::uintptr_t>(vehicle) : 0;
}

void GameActions::TakeLog(std::vector<std::string>& out) {
    AcquireSRWLockExclusive(&lock_);
    for (auto& line : notes_) out.push_back(std::move(line));
    notes_.clear();
    ReleaseSRWLockExclusive(&lock_);
}

// ---------- The game's thread ----------

void GameActions::OnUpdate(void* a, void* b, void* c, void* d) {
    ++inside_;
    reinterpret_cast<UpdateFn>(At(Site::CheatsUpdate))(a, b, c, d);
    const unsigned long long frame = ++frames_;
    bool waits = false;
    if (!broken_.load()) {
        AcquireSRWLockShared(&lock_);
        waits = queued_ != 0;
        ReleaseSRWLockShared(&lock_);
        const unsigned long long now = GetTickCount64();
        waits = waits || owning_.load() || personWatch_.load() || wantedSample_.load() || godOffAsked_.load() || spawning_.key != 0 || (loading_.model != 0 && !loading_.called) || trip_.on ||
                flying_.on || now - flyAt_.load() < 750 || now - superJumpAt_.load() < 750 || onFeet_.On() || jumpFrames_ != 0 || launchFrames_ != 0 || paintCheck_.frames != 0 ||
                ((physiqueOn_.load() || physiqueHeld_.load()) && frame >= nextPhysique_) ||
                (missionSkipping_.load() && now >= missionSkip_.nextAt) ||
                (trip_.safeUntil != 0 && frame >= trip_.safeUntil) ||
                frame >= waypointAt_ + kWaypointEvery ||
                (keepWanted_.load() >= 0 && frame % kWantedEvery == 0) ||
                (god_.load() && frame >= godAt_.load() + kGodEvery) || Recent(watchAt_) || Recent(forceAt_) ||
                Recent(shotAt_[0]) || Recent(shotAt_[1]) || Recent(shotAt_[2]) || Recent(vitalsAt_) ||
                Recent(vitalsWatchAt_) || Recent(hornAt_) || Recent(arrestAt_) || Recent(airJumpAt_) || (Recent(momentAt_) && frame >= nextMoment_) ||
                sceneOn_.load() || EachFrame(frame);
        for (int h = 0; h < kHoldCount && !waits; ++h) waits = holdOn_[h] || Recent(holdAt_[h]);
        if (!waits && keptCount_.load() > 0) {
            AcquireSRWLockShared(&lock_);
            for (const auto& k : kept_) waits = waits || (k.id != 0 && frame >= k.last + static_cast<unsigned>(k.every));
            ReleaseSRWLockShared(&lock_);
        }
    }
    if (waits) {
        // As the game's cheat input does for a typed cheat: queue 4, a closure
        // of four words, copied before the call returns.
        const Closure closure{&g_ticket, stub_ + kDeferredAt, stub_ + kNothingAt, stub_ + kNothingAt};
        reinterpret_cast<DeferFn>(At(Site::Defer))(4, &closure);
    }
    --inside_;
}

namespace {
// Where an access violation happened and the address it touched.
int Caught(EXCEPTION_POINTERS* info, std::uintptr_t* at, std::uintptr_t* address) {
    const EXCEPTION_RECORD* record = info->ExceptionRecord;
    if (record->ExceptionCode != EXCEPTION_ACCESS_VIOLATION) return EXCEPTION_CONTINUE_SEARCH;
    *at = reinterpret_cast<std::uintptr_t>(record->ExceptionAddress);
    *address = record->NumberParameters >= 2 ? static_cast<std::uintptr_t>(record->ExceptionInformation[1]) : 0;
    return EXCEPTION_EXECUTE_HANDLER;
}

// Runs ViceX's work; false if it faulted (no C++ objects here, for __try).
bool Guarded(GameActions* self, void (*work)(GameActions*), std::uintptr_t* at, std::uintptr_t* address) {
    __try {
        work(self);
        return true;
    } __except (Caught(GetExceptionInformation(), at, address)) {
        return false;
    }
}

// The game's unlock of the natives' lock, once; false if it faulted.
bool Unlock(std::uintptr_t unlock, std::uintptr_t lock) {
    __try {
        reinterpret_cast<void (*)(std::uintptr_t)>(unlock)(lock);
        return true;
    } __except (GetExceptionCode() == EXCEPTION_ACCESS_VIOLATION ? EXCEPTION_EXECUTE_HANDLER : EXCEPTION_CONTINUE_SEARCH) {
        return false;
    }
}
}  // namespace

void GameActions::OnDeferred() {
    ++inside_;
    // One piece of ViceX's work at a time: a script thread may be in it
    // (then this update's turn is skipped; the next one comes a frame later).
    bool idle = false;
    if (working_.compare_exchange_strong(idle, true)) {
        std::uintptr_t at = 0, address = 0;
        if (!broken_.load() && !Guarded(this, [](GameActions* self) { self->Work(); }, &at, &address) &&
            !Recover(at, address)) {
            broken_ = true;
            NoteHex("Game actions: ViceX's work in the game faulted; game actions stop until the game restarts (at, address)",
                    at >= image_.base && at < image_.base + image_.size ? at - image_.base : at, address);
        }
        working_ = false;
    }
    --inside_;
}

void GameActions::OnScript() {
    // Called all the time: nothing but this check when nothing is asked.
    if ((scriptAsked_.load(std::memory_order_relaxed) == 0 && leavingCount_.load(std::memory_order_relaxed) == 0 &&
         smokesAsked_.load(std::memory_order_relaxed) == 0 && cameraJob_.load(std::memory_order_relaxed) == kCameraIdle &&
         modelJob_.load(std::memory_order_relaxed) == kModelIdle &&
         !taskHeld_.load(std::memory_order_relaxed)) ||
        broken_.load()) {
        return;
    }
    ++inside_;
    bool idle = false;
    if (working_.compare_exchange_strong(idle, true)) {
        std::uintptr_t at = 0, address = 0;
        if (!Guarded(this, [](GameActions* self) { self->ScriptWork(); }, &at, &address) && !Recover(at, address)) {
            broken_ = true;
            NoteHex("Game actions: ViceX's work in a script thread faulted; game actions stop until the game restarts "
                    "(at, address)",
                    at >= image_.base && at < image_.base + image_.size ? at - image_.base : at, address);
        }
        working_ = false;
    }
    --inside_;
}

bool StillUsableAfterFault(std::vector<std::pair<std::uint64_t, int>>& missed, std::uint64_t hash,
                           std::uintptr_t faultAddress) {
    constexpr std::uintptr_t kNearZero = 0x10000;  // the first page Windows never maps
    constexpr int kMostMissed = 3;
    if (faultAddress >= kNearZero) return false;
    // This one faults on every vehicle ViceX spawned, and the vehicle can still be deleted after it, which it can't
    // without (LarpMoreBetter 0.8.1, 2026-12-25; docs/v2/09-defects.md, D-011): never counted.
    if (hash == native::kSetEntityAsMissionEntity) return true;
    auto it = std::find_if(missed.begin(), missed.end(), [&](const auto& m) { return m.first == hash; });
    if (it == missed.end()) it = missed.insert(missed.end(), {hash, 0});
    return ++it->second < kMostMissed;
}

bool GameActions::Recover(std::uintptr_t faultAt, std::uintptr_t faultAddress) {
    const Flight flight = flight_;
    flight_.on = false;
    if (!flight.on) return false;
    const bool stillUsable = StillUsableAfterFault(missed_, flight.hash, faultAddress);
    if (!stillUsable) faulted_.push_back(flight.hash);
    // The lock: the owner's thread id in the high half of its first word
    // (all ones when free) and how many times the owner holds it at +0x10.
    // Release what the native took: all of it if the lock wasn't this
    // thread's before the call, back to the count it had if it was. Never a
    // lock another game thread holds (the native may have faulted before
    // taking it): that would break the game's lock for that thread.
    int released = 0;
    const std::uintptr_t unlock = At(Site::NativeUnlock);
    if (flight.lock != 0 && unlock != 0) {
        const auto owner = [](std::uint64_t word) { return static_cast<std::uint32_t>(word >> 32); };
        const volatile std::uint64_t* word = reinterpret_cast<const volatile std::uint64_t*>(flight.lock);
        const volatile std::int32_t* count = reinterpret_cast<const volatile std::int32_t*>(flight.lock + 0x10);
        const std::uint32_t holder = owner(*word);
        const std::uint32_t self = GetCurrentThreadId();
        bool another = false;  // the holder is another thread of this process
        if (holder != 0xFFFFFFFFu && holder != self) {
            if (const HANDLE thread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, holder)) {
                another = GetProcessIdOfThread(thread) == GetCurrentProcessId();
                CloseHandle(thread);
            }
        }
        if (holder != 0xFFFFFFFFu && !MayReleaseNativeLock(holder, self, another)) {
            NoteHex("Game actions: the natives' lock is another game thread's; left to it (thread)", holder, 0, 0, 0);
        } else if (holder != 0xFFFFFFFFu) {
            const std::int32_t keep = holder == owner(flight.word) ? flight.count : 0;
            while (released < 8 && *count > keep && owner(*word) == holder && Unlock(unlock, flight.lock)) ++released;
        }
    }
    const std::uintptr_t inImage = faultAt >= image_.base && faultAt < image_.base + image_.size ? faultAt - image_.base : faultAt;
    NoteHex(stillUsable ? "Game actions: a native faulted on an object that's gone; skipped this time (hash, at, address, locks "
                   "released)"
                 : "Game actions: a native faulted and won't be called again (hash, at, address, locks released)",
            flight.hash, inImage, faultAddress, static_cast<std::uint64_t>(released));
    return true;
}

void GameActions::Note(const char* text, long long a, long long b) {
    std::string line(text);
    if (a != 0 || b != 0) line += " (" + std::to_string(a) + ", " + std::to_string(b) + ")";
    AcquireSRWLockExclusive(&lock_);
    if (notes_.size() < 64) notes_.push_back(std::move(line));
    ReleaseSRWLockExclusive(&lock_);
}

void GameActions::NoteHex(const char* text, std::uint64_t a, std::uint64_t b, std::uint64_t c, std::uint64_t d) {
    std::string line(text);
    for (std::uint64_t v : {a, b, c, d}) {
        char hex[20];
        int n = 0;
        do {
            hex[n++] = "0123456789abcdef"[v & 15];
            v >>= 4;
        } while (v != 0);
        line += " 0x";
        while (n > 0) line += hex[--n];
    }
    AcquireSRWLockExclusive(&lock_);
    if (notes_.size() < 64) notes_.push_back(std::move(line));
    ReleaseSRWLockExclusive(&lock_);
}

bool GameActions::PlayerRef(Refs& refs) {
    if (!refs.looked) {
        refs.looked = true;
        std::uint64_t out[4] = {};
        if (Native(native::kPlayerPedId, nullptr, 0, out)) {
            refs.me[0] = out[0];
            refs.me[1] = out[1];
        }
    }
    return refs.me[0] != 0;
}

bool GameActions::CarRef(Refs& refs) {
    if (!refs.carLooked) {
        refs.carLooked = true;
        if (PlayerRef(refs)) {
            std::uint64_t in[4] = {};
            const std::uint64_t args[5] = {refs.me[0], refs.me[1], 0, 0, 0};
            if (Native(native::kIsPedInAnyVehicle, args, 5, in) && (in[0] & 0xFF) != 0) {
                std::uint64_t out[4] = {};
                const std::uint64_t using_[3] = {refs.me[0], refs.me[1], 0};
                if (Native(native::kGetVehiclePedIsUsing, using_, 3, out)) {
                    refs.car[0] = out[0];
                    refs.car[1] = out[1];
                }
            }
        }
    }
    return refs.car[0] != 0;
}

bool GameActions::RunCall(const NativeCall& call, Refs& refs) {
    std::uint64_t args[32] = {};
    int n = 0;
    bool wrote = false;
    for (int i = 0; i < call.count && n < 30; ++i) {
        const Arg& a = call.args[i];
        const std::uint64_t* two = nullptr;
        switch (a.kind) {
            case Arg::Kind::Value:
                args[n++] = a.value;
                continue;
            case Arg::Kind::Player:
                if (!PlayerRef(refs)) return false;
                two = refs.me;
                break;
            case Arg::Kind::Vehicle:
                if (!CarRef(refs)) return false;
                two = refs.car;
                break;
            case Arg::Kind::LastVehicle:
                if (!LastCarRef(refs)) return false;
                two = refs.last;
                break;
            case Arg::Kind::Spawned:
                if (spawned_[0] == 0) return false;
                two = spawned_;
                break;
            case Arg::Kind::Position:
                if (!PositionOf(refs)) return false;
                two = refs.pos;
                break;
            case Arg::Kind::VehicleAddress:
                if (!CarRef(refs)) return false;
                args[n++] = reinterpret_cast<std::uint64_t>(refs.car);
                continue;
            case Arg::Kind::Out:
                std::memset(refs.out, 0, sizeof(refs.out));
                args[n++] = reinterpret_cast<std::uint64_t>(refs.out);
                wrote = true;
                continue;
            case Arg::Kind::Partner:
                if (!PartnerRef(refs)) return false;
                two = refs.partner;
                break;
            case Arg::Kind::PlayerIndex: {
                std::uint64_t id[4] = {};
                if (!Native(native::kGetPlayerIndex, nullptr, 0, id)) return false;
                args[n++] = id[0] & 0xFFFFFFFFull;
                continue;
            }
        }
        if (two == nullptr) return false;  // a kind this switch doesn't know yet
        args[n++] = two[0];
        args[n++] = two[1];
    }
    std::uint64_t out[4] = {};
    if (!Native(call.hash, args, n, out)) return false;
    if (call.log) NoteHex("native", call.hash, out[0], out[1], out[2]);
    if (call.log && wrote) NoteHex("native wrote", refs.out[0], refs.out[1], refs.out[2], refs.out[3]);
    return true;
}

bool GameActions::LastCarRef(Refs& refs) {
    if (!refs.lastLooked) {
        refs.lastLooked = true;
        std::uint64_t out[4] = {};
        if (Native(native::kGetPlayersLastVehicle, nullptr, 0, out)) {
            refs.last[0] = out[0];
            refs.last[1] = out[1];
        }
    }
    return refs.last[0] != 0;
}

bool GameActions::PositionOf(Refs& refs) {
    if (!refs.posLooked) {
        refs.posLooked = true;
        std::uint64_t out[4] = {};
        if (!PlayerRef(refs)) return false;
        const std::uint64_t args[3] = {refs.me[0], refs.me[1], 0};
        if (Native(native::kGetEntityCoords, args, 3, out)) {
            refs.pos[0] = out[0];
            refs.pos[1] = out[1];
        }
    }
    return refs.pos[0] != 0 || refs.pos[1] != 0;
}

bool GameActions::PartnerRef(Refs& refs) {
    if (!refs.partnerLooked) {
        refs.partnerLooked = true;
        std::uint64_t out[4] = {};
        if (Native(native::kSecondPlayerPed, nullptr, 0, out)) {
            refs.partner[0] = out[0];
            refs.partner[1] = out[1];
        }
    }
    return refs.partner[0] != 0 && refs.partner[1] != 0;
}

std::uint64_t GameActions::ModelOf(const std::uint64_t* ref) {
    std::uint64_t out[4] = {};
    return Native(native::kGetEntityModel, ref, 2, out) ? out[0] : 0;
}

void GameActions::MakeMine(const std::uint64_t* car) {
    // As a car the player bought: not stolen, theirs, and nothing done with it
    // reported to the police; and any report already on its way called off.
    const std::uint64_t no[3] = {car[0], car[1], 0}, yes[3] = {car[0], car[1], 1};
    Native(native::kSetVehicleIsStolen, no, 3, nullptr);
    Native(native::kSetVehicleHasBeenOwnedByPlayer, yes, 3, nullptr);
    Native(native::kSetVehicleInfluencesWantedLevel, no, 3, nullptr);
    Native(native::kCancelAllPoliceReports, nullptr, 0, nullptr);
    // Many of the game's presets come with a tracker (every police one, most
    // expensive cars): a car ViceX made shouldn't lead the police to you. Not
    // now: the game may still be putting its parts on (TrackerWork.h).
    Untrack(car, false);
}

// The game's vehicle cheat loads a model it doesn't have yet while everything waits, over 0.1 s for some (measured in
// LarpMoreBetter, D-018): it's asked for first, in a script thread, and the cheat is called once it's there. Without
// a way to do that, or if it takes too long, at once as before.
namespace {
constexpr std::uint64_t kRequestModel = 0x9DB903CF05D701C5;       // REQUEST_MODEL(model, soon)
constexpr std::uint64_t kModelLoaded = 0x622A2E49ED7C4747;        // HAS_MODEL_LOADED(model)
constexpr std::uint64_t kModelNotNeeded = 0xD742B065B5269106;     // SET_MODEL_AS_NO_LONGER_NEEDED(model)
constexpr unsigned long long kMostLoadMs = 2000;
}  // namespace

void GameActions::LoadThenSpawn(std::uint64_t model, bool inside) {
    // Asked again before the one before was there: that one now.
    if (loading_.model != 0 && !loading_.called) {
        const Loading before = loading_;
        loading_.called = true;
        modelJob_ = kModelLetGo;
        CallSpawn(before.model, before.inside);
    }
    if (!CanRunScripts() || !HasNative(kRequestModel) || !HasNative(kModelLoaded) || !HasNative(kModelNotNeeded) ||
        loading_.model != 0 || Yes(kModelLoaded, &model, 1)) {
        return CallSpawn(model, inside);
    }
    loading_ = {model, inside, false, GetTickCount64() + kMostLoadMs};
    modelJob_ = kModelAsk;
}

void GameActions::StepLoading() {
    if (loading_.model == 0 || loading_.called) return;
    if (!Yes(kModelLoaded, &loading_.model, 1) && GetTickCount64() < loading_.until) return;
    loading_.called = true;
    modelJob_ = kModelLetGo;  // first: the call may fault
    CallSpawn(loading_.model, loading_.inside);
}

void GameActions::ModelWork() {
    const int job = modelJob_.exchange(kModelIdle);
    if (loading_.model == 0) return;
    if (job == kModelAsk) {
        const std::uint64_t args[2] = {loading_.model, 1};
        Native(kRequestModel, args, 2, nullptr);
    } else if (job == kModelLetGo) {
        const std::uint64_t args[1] = {loading_.model};
        loading_ = {};
        Native(kModelNotNeeded, args, 1, nullptr);
    }
}

void GameActions::CallSpawn(std::uint64_t model, bool inside) {
    // The function the game's vehicle cheats call with their model's key:
    // sub rsp,28h; mov rcx,imm64; call rel32. Two or more must agree.
    const std::uintptr_t table = At(Site::CheatTable);
    std::uintptr_t target = 0;
    int seen = 0;
    for (int i = 0; i < 16; ++i) {
        const std::uintptr_t h = *reinterpret_cast<const std::uintptr_t*>(table + i * 8);
        if (h < image_.base || h + 19 > image_.base + image_.size) continue;
        const auto* code = reinterpret_cast<const std::uint8_t*>(h);
        const std::uint8_t start[] = {0x48, 0x83, 0xEC, 0x28, 0x48, 0xB9};
        if (std::memcmp(code, start, sizeof(start)) != 0 || code[14] != 0xE8) continue;
        const std::uintptr_t to = h + 19 + static_cast<std::int32_t>(U32(code + 15));
        if (target != 0 && to != target) return Note("Spawn: the game's vehicle cheats call different functions");
        target = to;
        ++seen;
    }
    if (seen < 2 || target < image_.base || target >= image_.base + image_.size) {
        return Note("Spawn: the game's vehicle spawn wasn't found");
    }
    LARGE_INTEGER from{}, to{}, second{};
    QueryPerformanceCounter(&from);
    reinterpret_cast<void (*)(std::uint64_t)>(target)(model);
    QueryPerformanceCounter(&to);
    QueryPerformanceFrequency(&second);
    if (const long long ms = (to.QuadPart - from.QuadPart) * 1000 / second.QuadPart; ms >= 10) {
        Note("Spawn: the game's own part of it took (ms)", ms);
    }
    // Found over the next seconds, once the game has made it.
    spawning_.key = model;
    spawning_.settle = 0;
    spawning_.placed = false;
    spawning_.inside = inside;
    spawning_.next = frames_.load() + 5;
    spawning_.until = frames_.load() + 600;
    Refs refs;
    CarRef(refs);
    spawning_.were[0] = refs.car[0];
    spawning_.were[1] = refs.car[1];
}

void GameActions::LookForSpawned(unsigned long long frame) {
    if (spawning_.key == 0 || frame < spawning_.next) return;
    spawning_.next = frame + 10;
    if (spawning_.settle > 0) return FinishSpawned(frame);
    Refs refs;
    std::uint64_t found[2] = {};
    if (CarRef(refs) && !(refs.car[0] == spawning_.were[0] && refs.car[1] == spawning_.were[1]) &&
        ModelOf(refs.car) == spawning_.key) {
        found[0] = refs.car[0];
        found[1] = refs.car[1];
    } else if (!CanPools() && PositionOf(refs)) {
        // Without the pools only: vehicles of any model within 30 m (flags 70,
        // as scripts pass), the nearest. GET_CLOSEST_VEHICLE walks vehicles
        // the game is still making, and faulted on one (VODKA, 2026-12-16):
        // ViceX's own read of the pool below only reads.
        const std::uint64_t args[5] = {refs.pos[0], refs.pos[1], FloatBits(30.0f), 0, 70};
        std::uint64_t out[4] = {};
        if (Native(native::kGetClosestVehicle, args, 5, out) && out[0] != 0 && ModelOf(out) == spawning_.key) {
            found[0] = out[0];
            found[1] = out[1];
        }
    }
    if (found[0] == 0 && CanPools()) {
        // The game's pool, boats, helicopters and planes too (GET_CLOSEST_VEHICLE
        // leaves them out, and they then stayed up where the cheat made them).
        Around around[32];
        const int n = LookAround(refs, true, 40.0f, around, 32);
        // The nearest of the model that isn't the one ViceX spawned before.
        float nearest = 1e9f;
        for (int i = 0; i < n; ++i) {
            const bool before = around[i].ref[0] == spawned_[0] && around[i].ref[1] == spawned_[1];
            if (!before && around[i].distance < nearest && ModelOf(around[i].ref) == spawning_.key) {
                nearest = around[i].distance;
                found[0] = around[i].ref[0];
                found[1] = around[i].ref[1];
            }
        }
    }
    // The vehicle ViceX spawned last, when the player isn't in it, is never the
    // new one, even of the same model: moving it again could hit one the game
    // is taking away (larp's log showed SET_ENTITY_COORDS faulting on a third
    // quick spawn), so keep looking for the new one instead.
    if (found[0] != 0 && found[0] == spawned_[0] && found[1] == spawned_[1] &&
        !(refs.car[0] == found[0] && refs.car[1] == found[1])) {
        found[0] = found[1] = 0;
    }
    if (found[0] == 0) {
        if (frame >= spawning_.until) {
            spawning_.key = 0;
            AcquireSRWLockExclusive(&lock_);
            carWant_ = {};  // a saved vehicle that never came
            ReleaseSRWLockExclusive(&lock_);
            Note("Spawn: the new vehicle wasn't found near the player, so it wasn't made theirs");
        }
        return;
    }
    // Moving one the game hasn't given its physics yet is the likely cause of D-017.
    constexpr std::uint64_t kHavePhysics = 0x4D5F4AE35AED4C0E;  // DOES_ENTITY_HAVE_PHYSICS(entity)
    if (HasNative(kHavePhysics) && frame < spawning_.until && !Yes(kHavePhysics, found, 2)) return;
    MakeMine(found);
    // Despawn previous: the one spawned before goes, unless you're in it.
    if (despawnPrevious_.load() && spawned_[0] != 0 && !(spawned_[0] == found[0] && spawned_[1] == found[1]) &&
        !(refs.car[0] == spawned_[0] && refs.car[1] == spawned_[1])) {
        const std::uint64_t before[2] = {spawned_[0], spawned_[1]};
        if (DeleteVehicleRef(before)) Note("Spawn: the previous vehicle was taken away");
        spawnedAll_.erase(std::remove_if(spawnedAll_.begin(), spawnedAll_.end(),
                                         [&](const auto& r) { return r[0] == before[0] && r[1] == before[1]; }),
                          spawnedAll_.end());
    }
    spawned_[0] = found[0];
    spawned_[1] = found[1];
    ++spawnsFound_;
    if (std::none_of(spawnedAll_.begin(), spawnedAll_.end(), [&](const auto& r) { return r[0] == found[0] && r[1] == found[1]; })) {
        spawnedAll_.push_back({found[0], found[1]});
        if (spawnedAll_.size() > 32) spawnedAll_.erase(spawnedAll_.begin());
        TrimSpawned(refs.car, found);
    }
    const bool wasIn = refs.car[0] != 0 && refs.car[1] == found[1];
    spawning_.wasIn = wasIn;
    spawning_.settle = 3;
    FinishSpawned(frame);
}

// On the ground and you in it. The game can still fault on a vehicle this new, which ends ViceX's turn: it's put in
// place at most twice, a few updates apart, and the third time only what's left is done.
void GameActions::FinishSpawned(unsigned long long frame) {
    const int tries = spawning_.settle--;
    if (!Exists(spawned_)) {
        spawning_.settle = 0;
        spawning_.key = 0;
        return Note("Spawn: the new vehicle went away");
    }
    if (tries > 1) SettleSpawned(spawned_, !spawning_.wasIn);
    if (tries == 2) {
        // It works, only not that early: teleports use the same native, and mustn't lose it for this.
        for (auto& m : missed_) {
            if (m.first == native::kSetEntityCoords) m.second = 0;
        }
    }
    Refs refs;
    if (spawning_.inside && !spawning_.wasIn && PlayerRef(refs)) {
        // The driver's seat.
        const std::uint64_t args[5] = {refs.me[0], refs.me[1], spawned_[0], spawned_[1], ~0ull};
        Native(native::kSetPedIntoVehicle, args, 5, nullptr);
    }
    AcquireSRWLockExclusive(&lock_);
    if (carWant_.model == spawning_.key) {
        fitting_ = {{spawned_[0], spawned_[1]}, std::move(carWant_.parts), 0, frame + 20};
        carWant_ = {};
    }
    ReleaseSRWLockExclusive(&lock_);
    spawning_.settle = 0;
    spawning_.key = 0;
    Note("Spawn: the new vehicle is the player's (not stolen)");
}

void GameActions::Place(const std::uint64_t* entity, std::uint64_t xy, std::uint64_t z, bool clearArea) {
    // The entity, the place, three axis flags off, the area cleared or not, 0.
    const std::uint64_t args[9] = {entity[0], entity[1], xy, z, 0, 0, 0, clearArea ? 1u : 0u, 0};
    Native(native::kSetEntityCoords, args, 9, nullptr);
}

void GameActions::EndTrip(unsigned long long frame, unsigned long long safeFor) {
    const std::uint64_t unfreeze[3] = {trip_.entity[0], trip_.entity[1], 0};
    Native(native::kFreezeEntityPosition, unfreeze, 3, nullptr);
    trip_.on = false;
    // Still unhurt a moment after landing, in case the ground was a little lower.
    trip_.safeUntil = frame + safeFor;
}

void GameActions::SetFlyInput(float forward, float right, float up, bool fast) {
    const auto pack = [](float v) {
        return static_cast<std::uint32_t>(static_cast<std::uint8_t>(static_cast<std::int8_t>(std::clamp(v, -1.0f, 1.0f) * 100.0f)));
    };
    flyInput_ = pack(forward) | pack(right) << 8 | pack(up) << 16 | (fast ? 1u << 24 : 0u);
}

void GameActions::Fly(float forward, float right, float up, bool fast) {
    SetFlyInput(forward, right, up, fast);
    flyAt_ = GetTickCount64();
}

void GameActions::StepSuperJump() {
    if (GetTickCount64() - superJumpAt_.load() >= 750) {
        jumpFrames_ = 0;
        return;
    }
    std::uint64_t me[4] = {};
    if (!Native(native::kPlayerPedId, nullptr, 0, me) || me[0] == 0) return;
    std::uint64_t jumping[4] = {};
    if (!Native(native::kIsPedJumping, me, 2, jumping) || (jumping[0] & 0xFF) == 0) {
        jumpFrames_ = 0;
        return;
    }
    // Once a jump: a speed set on a ped is ignored a moment into the air
    // (seen in VODKA 2026-12-12; Kerosene's Super Jump research), so the jump
    // is pushed all the way up to its height (JumpFlight.h). Unhurt until a
    // second after the landing (StepOnFeet).
    if (++jumpFrames_ != 1 || climb_.On()) return;
    Refs refs;
    if (!PlayerRef(refs) || CarRef(refs) || !PositionOf(refs)) return;
    std::uint64_t ahead[4] = {};
    float x = 0.0f, y = 0.0f;
    if (Native(native::kGetEntityForwardVector, refs.me, 2, ahead)) {
        x = AsFloat(ahead[0]);
        y = AsFloat(ahead[0], 1);
        if (!std::isfinite(x) || !std::isfinite(y) || std::fabs(x) > 1.5f || std::fabs(y) > 1.5f) x = y = 0.0f;
    }
    // Jump forward: as fast ahead as up at the take-off (45 degrees), the way
    // you face. Otherwise the speed you ran at, or straight up.
    const float metres = std::clamp(jumpMetres_.load(), 2.0f, 50.0f), up = JumpFlight::TakeOff(metres);
    float vx = x * up, vy = y * up;
    if (!jumpForward_.load()) {
        const std::uint64_t ask[3] = {refs.me[0], refs.me[1], 0};
        std::uint64_t speed[4] = {};
        vx = vy = 0.0f;
        if (Native(0x95BE623A0D24F67E, ask, 3, speed)) {  // GET_ENTITY_SPEED_VECTOR
            const float rx = AsFloat(speed[0]), ry = AsFloat(speed[0], 1);
            if (std::isfinite(rx) && std::isfinite(ry) && rx * rx + ry * ry > 1.0f) vx = rx, vy = ry;
        }
    }
    const std::uint64_t safe[3] = {refs.me[0], refs.me[1], 1};
    Native(native::kSetEntityInvincible, safe, 3, nullptr);
    if (!trip_.on) trip_.safeUntil = frames_.load() + 300;
    const float at[3] = {AsFloat(refs.pos[0]), AsFloat(refs.pos[0], 1), AsFloat(refs.pos[1])};
    StartFlight(refs.me, at, metres, vx, vy);
    landing_ = Landing{true, 0, GetTickCount64(), at[2]};
    onFeet_.Start(refs.me[0], refs.me[1], at[2], GetTickCount64(),
                  [this](std::uint64_t hash, std::initializer_list<std::uint64_t> args, std::uint64_t* out) {
                      return Native(hash, args.begin(), static_cast<int>(args.size()), out);
                  });
}

// Super jump's landing on your feet (JumpLanding.h). It also keeps you unhurt
// until then: a number of updates alone ran out in the air in a high jump at a
// high frame rate.
void GameActions::StepOnFeet(unsigned long long frame) {
    if (!onFeet_.On()) return;
    const auto call = [this](std::uint64_t hash, std::initializer_list<std::uint64_t> args, std::uint64_t* out) {
        return Native(hash, args.begin(), static_cast<int>(args.size()), out);
    };
    Refs refs;
    if (trip_.on || flying_.on || !PlayerRef(refs) || !onFeet_.Is(refs.me[0], refs.me[1]) || CarRef(refs) || !PositionOf(refs)) {
        onFeet_.End(call);
        climb_.End();
        return;
    }
    const float at[3] = {AsFloat(refs.pos[0]), AsFloat(refs.pos[0], 1), AsFloat(refs.pos[1])};
    StepFlight(refs.me, at);
    trip_.safeUntil = std::max(trip_.safeUntil, frame + 30);
    if (onFeet_.Step(at[2], GetTickCount64(), call)) {
        Note("Super jump: landed standing, fell and was asked for (m x10)", static_cast<long long>(onFeet_.Fell() * 10.0f),
             static_cast<long long>(climb_.Asked() * 10.0f));
    }
}

// Explosive landing (Kerosene 0.12.1's way, MIT; method only): the first
// update on the ground after a super jump that came down 1.5 m or more sets off
// a blast at the feet (the ped's origin is about a metre above them), sized
// by the jump's height; from 8 m a ring of 3 to 8 smaller ones around it.
void GameActions::StepLanding() {
    if (!landing_.watching) return;
    if (!explosiveLanding_.load() || GetTickCount64() - landing_.since > 30000) {
        landing_.watching = false;
        return;
    }
    Refs refs;
    if (!PlayerRef(refs) || CarRef(refs) || !PositionOf(refs)) {
        landing_.watching = false;
        return;
    }
    const float at[3] = {AsFloat(refs.pos[0]), AsFloat(refs.pos[0], 1), AsFloat(refs.pos[1])};
    if (!std::isfinite(at[2])) return;
    landing_.topZ = std::max(landing_.topZ, at[2]);
    if (++landing_.frames < 10) return;  // still taking off
    std::uint64_t air[4] = {};
    if (!Native(native::kIsEntityInAir, refs.me, 2, air) || (air[0] & 0xFF) != 0) return;
    landing_.watching = false;
    const float fell = landing_.topZ - at[2];
    if (fell < 1.5f) return;
    const float height = std::clamp(jumpMetres_.load(), 2.0f, 50.0f);
    const float feet[3] = {at[0], at[1], at[2] - 1.0f};
    Explode(feet, 0);
    const int ring = height >= 8.0f ? std::min(8, 3 + static_cast<int>(height / 10.0f)) : 0;
    const float radius = 1.5f + height * 0.12f;
    for (int i = 0; i < ring; ++i) {
        const float a = 6.2831853f * static_cast<float>(i) / static_cast<float>(ring);
        const float spot[3] = {at[0] + radius * std::cos(a), at[1] + radius * std::sin(a), feet[2]};
        Explode(spot, 0);
    }
    Note("Explosive landing: blasts", 1 + ring);
}

// Through people, vehicles and walls, or solid again.
void GameActions::Ghost(const std::uint64_t* entity, bool through) {
    if (!HasNative(nat::kSetEntityCollision)) return;
    const std::uint64_t args[5] = {entity[0], entity[1], through ? 0u : 1u, 0, 0};
    Native(nat::kSetEntityCollision, args, 5, nullptr);
}

void GameActions::StepFly(unsigned long long frame) {
    const unsigned long long now = GetTickCount64();
    if (now - flyAt_.load() >= 750) {
        if (!flying_.on) return;
        // Let go: falls from there, unhurt for ten seconds.
        flying_.on = false;
        const std::uint64_t unfreeze[3] = {flying_.entity[0], flying_.entity[1], 0};
        Native(native::kFreezeEntityPosition, unfreeze, 3, nullptr);
        Ghost(flying_.entity, false);
        if (!trip_.on) trip_.safeUntil = frame + 300;
        return;
    }
    if (!flying_.on) {
        // Held where the player is: the vehicle they're in, or them.
        Refs refs;
        if (!PlayerRef(refs)) return;
        const std::uint64_t* who = CarRef(refs) ? refs.car : refs.me;
        const std::uint64_t args[3] = {who[0], who[1], 0};
        std::uint64_t at[4] = {};
        if (!Native(native::kGetEntityCoords, args, 3, at)) return;
        const std::uint32_t xb = static_cast<std::uint32_t>(at[0]), yb = static_cast<std::uint32_t>(at[0] >> 32),
                            zb = static_cast<std::uint32_t>(at[1]);
        std::memcpy(&flying_.at[0], &xb, 4);
        std::memcpy(&flying_.at[1], &yb, 4);
        std::memcpy(&flying_.at[2], &zb, 4);
        if (!std::isfinite(flying_.at[0]) || !std::isfinite(flying_.at[1]) || !std::isfinite(flying_.at[2])) return;
        flying_.entity[0] = who[0];
        flying_.entity[1] = who[1];
        const std::uint64_t freeze[3] = {who[0], who[1], 1};
        Native(native::kFreezeEntityPosition, freeze, 3, nullptr);
        const std::uint64_t safe[3] = {refs.me[0], refs.me[1], 1};
        Native(native::kSetEntityInvincible, safe, 3, nullptr);
        trip_.safeUntil = ~0ull;
        flying_.on = true;
        flying_.tick = now;
        flying_.nextGhost = frame;
        return;
    }
    const float dt = std::min(static_cast<float>(now - flying_.tick) / 1000.0f, 0.1f);
    flying_.tick = now;
    if (frame >= flying_.nextGhost) {
        // Again now and then: turning No collision off, or a scene, sets it back.
        flying_.nextGhost = frame + 30;
        Ghost(flying_.entity, true);
    }
    if (cam_.on) return;  // the keys move Free camera
    const std::uint32_t input = flyInput_.load();
    const auto unpack = [input](int shift) { return static_cast<std::int8_t>((input >> shift) & 0xFF) / 100.0f; };
    const float forward = unpack(0), right = unpack(8), up = unpack(16);
    if (forward == 0.0f && right == 0.0f && up == 0.0f) return;
    // Where the camera looks, else where the player faces.
    float pitch = 0.0f, heading = 0.0f;
    std::uint64_t rot[4] = {};
    const std::uint64_t order[1] = {2};
    if (Native(native::kGetGameplayCamRot, order, 1, rot)) {
        pitch = AsFloat(rot[0]);
        heading = AsFloat(rot[1]);
    } else if (Native(native::kGetEntityHeading, flying_.entity, 2, rot)) {
        heading = AsFloat(rot[0]);
    }
    const float speed = ((input >> 24) & 1) != 0 ? 45.0f : 12.0f;
    angle::Move(flying_.at, pitch, heading, forward, right, up, speed * dt);
    Place(flying_.entity, FloatBits(flying_.at[0]) | FloatBits(flying_.at[1]) << 32, FloatBits(flying_.at[2]), false);
}

void GameActions::StepWaypoint(unsigned long long frame) {
    if (!trip_.on) {
        if (trip_.safeUntil != 0 && frame >= trip_.safeUntil) {
            // Back to what God mode says.
            trip_.safeUntil = 0;
            std::uint64_t me[4] = {};
            if (Native(native::kPlayerPedId, nullptr, 0, me) && me[0] != 0) {
                const std::uint64_t args[3] = {me[0], me[1], god_.load() ? 1u : 0u};
                Native(native::kSetEntityInvincible, args, 3, nullptr);
            }
        }
        return;
    }
    if (frame < trip_.next) return;
    trip_.next = frame + 10;
    if (trip_.tries == 0) {
        // Unhurt, held still, and at the waypoint's own height when the map
        // gives it (the ground only loads near the player), else up high.
        std::uint64_t me[4] = {};
        if (Native(native::kPlayerPedId, nullptr, 0, me) && me[0] != 0) {
            const std::uint64_t safe[3] = {me[0], me[1], 1};
            Native(native::kSetEntityInvincible, safe, 3, nullptr);
        }
        trip_.safeUntil = ~0ull;
        const std::uint64_t freeze[3] = {trip_.entity[0], trip_.entity[1], 1};
        Native(native::kFreezeEntityPosition, freeze, 3, nullptr);
        Place(trip_.entity, trip_.xy, FloatBits(trip_.knownZ ? trip_.z + 2.0f : 300.0f));
        ++trip_.tries;
        return;
    }
    // The ground there, looked for from just above the waypoint (or from high
    // up), so a roof or bridge over it isn't taken for it.
    alignas(16) std::uint64_t ground[4] = {}, normal[4] = {};
    const std::uint64_t probe[4] = {trip_.xy, FloatBits(trip_.knownZ ? trip_.z + 10.0f : 1000.0f),
                                    reinterpret_cast<std::uint64_t>(ground), reinterpret_cast<std::uint64_t>(normal)};
    std::uint64_t found[4] = {};
    if (Native(native::kGetGroundZAndNormal, probe, 4, found) && (found[0] & 0xFF) != 0) {
        float z = 0.0f;
        std::memcpy(&z, ground, sizeof(z));
        if (z > -200.0f && z < 2000.0f) {
            Place(trip_.entity, trip_.xy, FloatBits(z + 1.0f));
            EndTrip(frame, 120);
            return;
        }
    }
    if (++trip_.tries > 60) {
        // Not loaded in time: set down at the waypoint's height when there is
        // one, still unhurt for a while.
        if (trip_.knownZ) Place(trip_.entity, trip_.xy, FloatBits(trip_.z + 1.0f));
        EndTrip(frame, 600);
        Note("Waypoint: the ground there didn't load in time");
    }
}

// ---------- People and vehicles around the player ----------

bool GameActions::CoordsOf(const std::uint64_t* ref, float at[3]) {
    const std::uint64_t args[3] = {ref[0], ref[1], 0};
    std::uint64_t out[4] = {};
    if (!Native(native::kGetEntityCoords, args, 3, out)) return false;
    at[0] = AsFloat(out[0]);
    at[1] = AsFloat(out[0], 1);
    at[2] = AsFloat(out[1]);
    return Sane(at) && (at[0] != 0.0f || at[1] != 0.0f);
}

int GameActions::LookAround(Refs& refs, bool vehicles, float radius, Around* out, int most) {
    // GET_PED_NEARBY_PEDS and GET_PED_NEARBY_VEHICLES fault in this build
    // (always at the same place), so the people and vehicles come from the
    // game's entity pools, each with the reference natives take.
    PlayerRef(refs);
    const std::uintptr_t me = Ped();
    float center[3];
    if (!CanPools() || me == 0 || !direct::EntityPosition(me, center)) return 0;
    if (!refs.posLooked) {
        refs.posLooked = true;
        refs.pos[0] = PackXy(center[0], center[1]);
        refs.pos[1] = FloatBits(center[2]);
    }
    std::vector<std::uintptr_t> skip{me};
    if (const std::uintptr_t car = PlayerVehicle()) skip.push_back(car);
    const auto found = direct::NearbyInPool(image_.base, vehicles ? direct::kVehiclePool : direct::kPedPool, center, radius,
                                            skip, static_cast<std::size_t>(most));
    if (!toldArray_) {
        toldArray_ = true;
        Note(vehicles ? "Nearby: vehicles found in the game's pool" : "Nearby: people found in the game's pool",
             static_cast<long long>(found.size()));
    }
    int n = 0;
    for (const auto& e : found) {
        Around a;
        if (!HandleOf(e.entity, a.ref) || (refs.me[0] != 0 && a.ref[1] == refs.me[1])) continue;
        std::memcpy(a.at, e.at, sizeof(a.at));
        a.distance = e.distance;
        a.entity = e.entity;
        out[n++] = a;
        if (n >= most) break;
    }
    return n;
}

bool GameActions::Project(float x, float y, float z, float out[2]) {
    alignas(16) std::uint64_t sx[2] = {}, sy[2] = {};
    const std::uint64_t args[4] = {PackXy(x, y), FloatBits(z), reinterpret_cast<std::uint64_t>(sx),
                                   reinterpret_cast<std::uint64_t>(sy)};
    std::uint64_t ok[4] = {};
    if (!Native(native::kGetScreenCoordFromWorldCoord, args, 4, ok) || (ok[0] & 0xFF) == 0) return false;
    out[0] = AsFloat(sx[0]);
    out[1] = AsFloat(sy[0]);
    return std::isfinite(out[0]) && std::isfinite(out[1]) && out[0] > -0.5f && out[0] < 1.5f && out[1] > -0.5f &&
           out[1] < 1.5f;
}

// Clear area, the way Kerosene does it (0.11, its world.cpp notes): the
// game's CLEAR_AREA (already sent) may clear nothing, so the people and
// vehicles around are deleted one by one. Kept: you, your partner, your
// bodyguards, any player, anyone in a kept vehicle; your vehicle, your last
// one, a car made yours; and a story mission's own people and vehicles, by
// their population type (7 = mission: GTA VI's ambient people are all
// "mission entities", so that flag can't tell). A vehicle's driver and
// passengers go with it, so nobody is left standing in the road.
void GameActions::ClearSweep(bool vehicles, float radius) {
    constexpr std::uint64_t kPopulationType = 0x492847A4521D779D;  // GET_ENTITY_POPULATION_TYPE(entity)
    constexpr std::uint64_t kIsPedAPlayer = 0x73934974EDACB3CB;    // IS_PED_A_PLAYER(ped)
    constexpr std::uint64_t kPedInSeat = 0x8F49AC9944BF22DD;       // GET_PED_IN_VEHICLE_SEAT(vehicle, seat)
    constexpr std::uint64_t kDeletePed = 0x066C9A3A33F10EBF;       // DELETE_PED(Ped*)
    constexpr std::uint32_t kMission = 7;
    if (!HasNative(kPopulationType) || !HasNative(kIsPedAPlayer) || !HasNative(kDeletePed) ||
        !HasNative(native::kSetEntityAsMissionEntity)) {
        return Note("Clear area: the game's own clear only (a native ViceX needs is missing)");
    }
    Refs refs;
    std::array<Around, 64> found{};
    const int n = LookAround(refs, vehicles, radius, found.data(), static_cast<int>(found.size()));
    CarRef(refs);
    LastCarRef(refs);
    PartnerRef(refs);
    const auto same = [](const std::uint64_t* a, const std::uint64_t* b) { return a[0] != 0 && a[0] == b[0] && a[1] == b[1]; };
    const auto yes = [&](std::uint64_t hash, const std::uint64_t* e) {
        std::uint64_t out[4] = {};
        return Native(hash, e, 2, out) && static_cast<std::uint8_t>(out[0]) != 0;
    };
    const auto mission = [&](const std::uint64_t* e) {
        std::uint64_t out[4] = {};
        return Native(kPopulationType, e, 2, out) && static_cast<std::uint32_t>(out[0]) == kMission;
    };
    const auto keptPed = [&](const Around& a) {
        if (same(a.ref, refs.me) || same(a.ref, refs.partner) || yes(kIsPedAPlayer, a.ref) || mission(a.ref)) return true;
        return std::any_of(guards_.begin(), guards_.end(), [&](const Guard& g) { return g.ped != 0 && g.ped == a.entity; });
    };
    const auto remove = [&](const std::uint64_t* e, bool ped) { return Away(e, ped ? kAwayPerson : kAwayVehicle); };
    int removed = 0, kept = 0;
    for (int i = 0; i < n; ++i) {
        const Around& a = found[static_cast<std::size_t>(i)];
        if (!vehicles) {
            if (keptPed(a)) {
                ++kept;
                continue;
            }
            // In a vehicle the sweep kept (the vehicles go first): left with it.
            std::uint64_t in[4] = {};
            const std::uint64_t args[5] = {a.ref[0], a.ref[1], 0, 0, 0};
            if (Native(native::kIsPedInAnyVehicle, args, 5, in) && (in[0] & 0xFF) != 0) {
                ++kept;
                continue;
            }
            if (remove(a.ref, true)) ++removed;
            continue;
        }
        bool keep = same(a.ref, refs.car) || same(a.ref, refs.last) || mission(a.ref);
        if (!keep) {
            const std::uint64_t ask[3] = {a.ref[0], a.ref[1], kRecordDecor};
            std::uint64_t out[4] = {};
            keep = Native(native::kDecorExistOn, ask, 3, out) && (out[0] & 0xFF) != 0;  // a car made yours
        }
        Around riders[4];
        int seated = 0;
        for (int seat = -1; seat < 3 && !keep && HasNative(kPedInSeat); ++seat) {
            std::uint64_t out[4] = {};
            const std::uint64_t ask[3] = {a.ref[0], a.ref[1], static_cast<std::uint64_t>(static_cast<std::int64_t>(seat))};
            if (!Native(kPedInSeat, ask, 3, out) || out[0] == 0) continue;
            Around rider;
            rider.ref[0] = out[0];
            rider.ref[1] = out[1];
            if (keptPed(rider)) keep = true;
            else riders[seated++] = rider;
        }
        if (keep) {
            ++kept;
            continue;
        }
        for (int r = 0; r < seated; ++r) remove(riders[r].ref, true);
        if (remove(a.ref, false)) ++removed;
    }
    Note(vehicles ? "Clear area: vehicles removed (removed, kept)" : "Clear area: people removed (removed, kept)", removed, kept);
}

void GameActions::DoNearby(NearbyOp op, bool vehicles, float radius) {
    if (op == NearbyOp::Clear) return ClearSweep(vehicles, radius);
    Refs refs;
    Around found[64];
    const int n = LookAround(refs, vehicles, radius, found, 64);
    CarRef(refs);
    PartnerRef(refs);
    int done = 0;
    for (int i = 0; i < n; ++i) {
        const std::uint64_t* e = found[i].ref;
        if (refs.car[0] != 0 && e[1] == refs.car[1]) continue;
        if (refs.partner[0] != 0 && e[1] == refs.partner[1]) continue;
        switch (op) {
            case NearbyOp::Freeze:
            case NearbyOp::Unfreeze: {
                const std::uint64_t args[3] = {e[0], e[1], op == NearbyOp::Freeze ? 1u : 0u};
                Native(native::kFreezeEntityPosition, args, 3, nullptr);
                break;
            }
            case NearbyOp::Invincible:
            case NearbyOp::Mortal: {
                const std::uint64_t args[3] = {e[0], e[1], op == NearbyOp::Invincible ? 1u : 0u};
                Native(native::kSetEntityInvincible, args, 3, nullptr);
                break;
            }
            case NearbyOp::Kill: {
                // Health 0, killed by no one.
                const std::uint64_t args[7] = {e[0], e[1], 0, 0, 0, 0, 0};
                Native(native::kSetEntityHealth, args, 7, nullptr);
                break;
            }
            case NearbyOp::Explode: {
                const std::uint64_t args[6] = {e[0], e[1], 1, 0, 0, 0};
                Native(native::kExplodeVehicle, args, 6, nullptr);
                break;
            }
            case NearbyOp::Launch: {
                // Up, and away from the player.
                const float me[3] = {AsFloat(refs.pos[0]), AsFloat(refs.pos[0], 1), AsFloat(refs.pos[1])};
                float dx = found[i].at[0] - me[0], dy = found[i].at[1] - me[1];
                const float d = std::sqrt(dx * dx + dy * dy);
                dx = d > 0.1f ? dx / d : 0.0f;
                dy = d > 0.1f ? dy / d : 0.0f;
                StartLaunch(e, found[i].at, dx * 6.0f, dy * 6.0f, 22.0f);
                break;
            }
            case NearbyOp::Unlock:
            case NearbyOp::Lock: {
                const std::uint64_t args[3] = {e[0], e[1], op == NearbyOp::Lock ? 2u : 1u};
                Native(native::kSetVehicleDoorsLocked, args, 3, nullptr);
                break;
            }
            case NearbyOp::BadAim: {
                const std::uint64_t args[3] = {e[0], e[1], 0};
                Native(native::kSetPedAccuracy, args, 3, nullptr);
                break;
            }
            case NearbyOp::Disarm:
                Native(native::kRemoveAllPedAmmo, e, 2, nullptr);
                break;
        }
        ++done;
    }
    // The ones turned on with a toggle come back every second: only the others are logged.
    const bool quiet = op == NearbyOp::Freeze || op == NearbyOp::Unfreeze || op == NearbyOp::Invincible ||
                       op == NearbyOp::Mortal || op == NearbyOp::BadAim;
    if (!quiet) Note(vehicles ? "Nearby vehicles: done to (count, of)" : "Nearby people: done to (count, of)", done, n);
}

// Vehicle jump, Kerosene's method (its 0.11 #72): a kick of sqrt(2 g h) m/s
// straight up in the world, the speed along the ground kept. A vehicle, unlike
// a ped, takes a speed set on it, so the kick is the speed it's given.
void GameActions::DoVehicleJump(Refs& refs, float meters) {
    if (!PlayerRef(refs) || !CarRef(refs)) return Note("Vehicle jump: you're not in a vehicle");
    constexpr std::uint64_t kSpeedVector = 0x95BE623A0D24F67E;  // GET_ENTITY_SPEED_VECTOR(entity, relative)
    const std::uint64_t ask[3] = {refs.car[0], refs.car[1], 0};
    std::uint64_t speed[4] = {};
    if (!Native(kSpeedVector, ask, 3, speed)) return;
    const float vx = AsFloat(speed[0]), vy = AsFloat(speed[0], 1), vz = AsFloat(speed[1]);
    if (!std::isfinite(vx) || !std::isfinite(vy) || !std::isfinite(vz)) return;
    if (vz > 2.0f || vz < -6.0f) return Note("Vehicle jump: not while it's in the air");
    const float kick = std::sqrt(2.0f * 9.81f * std::clamp(meters, 1.0f, 20.0f));
    const std::uint64_t set[4] = {refs.car[0], refs.car[1], PackXy(vx, vy), FloatBits(std::max(vz, 0.0f) + kick)};
    Native(native::kSetEntityVelocity, set, 4, nullptr);
}

void GameActions::DoLaunch(Refs& refs, float up, float forward) {
    if (!PlayerRef(refs) || CarRef(refs) || !PositionOf(refs)) return;
    std::uint64_t ahead[4] = {};
    float x = 0.0f, y = 0.0f;
    if (Native(native::kGetEntityForwardVector, refs.me, 2, ahead)) {
        x = AsFloat(ahead[0]);
        y = AsFloat(ahead[0], 1);
        if (!std::isfinite(x) || !std::isfinite(y) || std::fabs(x) > 1.5f || std::fabs(y) > 1.5f) x = y = 0.0f;
    }
    const float at[3] = {AsFloat(refs.pos[0]), AsFloat(refs.pos[0], 1), AsFloat(refs.pos[1])};
    StartLaunch(refs.me, at, x * forward, y * forward, up);
}

// On the ground a ped's animation sets its speed again every update, and in
// the air the game soon ignores a speed set on a ped too; a push
// (APPLY_FORCE_TO_ENTITY) still moves it (Kerosene's player research, MIT; seen
// in Vodka 2026-12-12: a speed set, even for 8 updates in the air, moved no
// one). Lifted half a metre, then pushed for a few updates by what's missing
// from the speed asked: a push of 1 is about 0.2 m/s (Kerosene, measured).
namespace {
constexpr std::uint64_t kApplyForceToEntity = 0xCCC0F63B0EA170A2;  // (entity, type, force, offset, bone, 5 flags)
constexpr std::uint64_t kGetEntitySpeedVector = 0x95BE623A0D24F67E;  // (entity, relative) -> world speed
constexpr int kLaunchFrames = 12;
constexpr float kLaunchGain = 2.5f, kLaunchMaxPush = 30.0f;
}  // namespace

void GameActions::StartLaunch(const std::uint64_t* entity, const float at[3], float vx, float vy, float vz) {
    if (!std::isfinite(at[0]) || !std::isfinite(at[1]) || !std::isfinite(at[2]) || launches_.size() >= 64) return;
    Place(entity, PackXy(at[0], at[1]), FloatBits(at[2] + 0.5f), false);
    LaunchJob job;
    job.entity[0] = entity[0];
    job.entity[1] = entity[1];
    job.velocity[0] = vx;
    job.velocity[1] = vy;
    job.velocity[2] = vz;
    const std::uint64_t push[4] = {entity[0], entity[1], PackXy(vx, vy), FloatBits(vz)};
    Native(native::kSetEntityVelocity, push, 4, nullptr);
    launches_.push_back(job);
    launchFrames_ = kLaunchFrames;
    launchTopZ_ = 0.0f;
    StepLaunch();
}

void GameActions::StepLaunch() {
    if (launchFrames_ <= 0) return;
    const bool canRead = HasNative(kGetEntitySpeedVector);
    for (const auto& job : launches_) {
        float push[3];
        bool read = false;
        if (canRead) {
            const std::uint64_t args[3] = {job.entity[0], job.entity[1], 0};
            std::uint64_t speed[4] = {};
            if (Native(kGetEntitySpeedVector, args, 3, speed)) {
                const float now[3] = {AsFloat(speed[0]), AsFloat(speed[0], 1), AsFloat(speed[1])};
                read = std::isfinite(now[0]) && std::isfinite(now[1]) && std::isfinite(now[2]);
                if (read) {
                    for (int i = 0; i < 3; ++i) {
                        float missing = job.velocity[i] - now[i];
                        if (i == 2 && missing < 0.0f) missing = 0.0f;  // never pushed down
                        push[i] = std::clamp(missing * kLaunchGain, -kLaunchMaxPush, kLaunchMaxPush);
                    }
                    if (&job == &launches_.front()) launchTopZ_ = std::max(launchTopZ_, now[2]);
                }
            }
        }
        // No reading: the whole speed spread over the updates (about 0.2 m/s a push).
        if (!read) {
            for (int i = 0; i < 3; ++i) push[i] = job.velocity[i] * 5.0f / static_cast<float>(kLaunchFrames);
        }
        const std::uint64_t force[13] = {job.entity[0], job.entity[1], 1, PackXy(push[0], push[1]), FloatBits(push[2]),
                                         0, 0, 0, 0, 1, 1, 0, 1};
        Native(kApplyForceToEntity, force, 13, nullptr);
    }
    if (--launchFrames_ <= 0) {
        Note("Launch: the fastest climb of the first one (m/s x10)", static_cast<long long>(launchTopZ_ * 10.0f));
        launches_.clear();
    }
}

// Super jump's take-off and its way up (JumpFlight.h). In a game that can't say
// how fast you go, the short push of a launch.
void GameActions::StartFlight(const std::uint64_t* me, const float at[3], float metres, float vx, float vy) {
    const float up = JumpFlight::TakeOff(metres);
    climb_.Start(at[2], metres, vx, vy);
    if (!HasNative(kGetEntitySpeedVector) || !HasNative(kApplyForceToEntity)) {
        StartLaunch(me, at, vx, vy, up);
        climb_.End();
        return;
    }
    if (!std::isfinite(at[0]) || !std::isfinite(at[1]) || !std::isfinite(at[2])) return climb_.End();
    Place(me, PackXy(at[0], at[1]), FloatBits(at[2] + 0.5f), false);
    const std::uint64_t speed[4] = {me[0], me[1], PackXy(vx, vy), FloatBits(up)};
    Native(native::kSetEntityVelocity, speed, 4, nullptr);
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    flightAt_ = now.QuadPart;
}

void GameActions::StepFlight(const std::uint64_t* me, const float at[3]) {
    if (!climb_.On()) return;
    LARGE_INTEGER now{}, rate{};
    QueryPerformanceCounter(&now);
    QueryPerformanceFrequency(&rate);
    const float dt = static_cast<float>(static_cast<double>(now.QuadPart - flightAt_) / static_cast<double>(rate.QuadPart));
    flightAt_ = now.QuadPart;
    const JumpFlight::Push push = climb_.Step(dt, at[0], at[1], at[2]);
    if (push.x == 0.0f && push.y == 0.0f && push.z == 0.0f) return;
    const std::uint64_t force[13] = {me[0], me[1], 1, PackXy(push.x, push.y), FloatBits(push.z), 0, 0, 0, 0, 1, 1, 0, 1};
    Native(kApplyForceToEntity, force, 13, nullptr);
}

void GameActions::DoVitals(bool fill, bool read) {
    Refs refs;
    if (!PlayerRef(refs)) return;
    Vitals v;
    v.known = true;
    for (int i = 0; i < 6; ++i) {
        const std::uint64_t args[3] = {refs.me[0], refs.me[1], static_cast<std::uint64_t>(i)};
        std::uint64_t most[4] = {};
        if (!Native(native::kGetPedVitalMax, args, 3, most)) {
            v.known = false;
            break;
        }
        const float m = AsFloat(most[0]);
        v.most[i] = m;
        if (fill && std::isfinite(m) && m > 0.0f && m < 1.0e6f) {
            const std::uint64_t set[4] = {refs.me[0], refs.me[1], FloatBits(m), static_cast<std::uint64_t>(i)};
            Native(native::kSetPedVital, set, 4, nullptr);
        }
        std::uint64_t now[4] = {};
        if (read && Native(native::kGetPedVital, args, 3, now)) v.value[i] = AsFloat(now[0]);
    }
    // A build that answers -1 to all of them keeps none: nothing to show.
    v.known = v.known && std::any_of(std::begin(v.most), std::end(v.most), [](float m) { return m > 0.0f; });
    std::uint64_t health[4] = {}, maxHealth[4] = {};
    const std::uint64_t maxArgs[3] = {refs.me[0], refs.me[1], 0};
    if (Native(native::kGetEntityMaxHealth, maxArgs, 3, maxHealth)) v.maxHealth = AsNumber(maxHealth[0]);
    if (fill && v.maxHealth > 0.0f) {
        // Health itself, to the most it can be, hurt by no one.
        const std::uint64_t set[7] = {refs.me[0], refs.me[1], maxHealth[0] & 0xFFFFFFFFu, 0, 0, 0, 0};
        Native(native::kSetEntityHealth, set, 7, nullptr);
    }
    if (!read) return;
    if (Native(native::kGetEntityHealth, refs.me, 2, health)) v.health = AsNumber(health[0]);
    AcquireSRWLockExclusive(&lock_);
    vitals_ = v;
    ReleaseSRWLockExclusive(&lock_);
}

void GameActions::DoSecond(bool bring) {
    Refs refs;
    if (!PlayerRef(refs) || !PartnerRef(refs)) return Note("Other character: the game has none now");
    if (refs.partner[1] == refs.me[1]) return Note("Other character: the game names you as the other character");
    float at[3] = {};
    if (!CoordsOf(refs.partner, at)) return Note("Other character: their position didn't read");
    // The story keeps a character it isn't using far above the map.
    if (at[2] > 2000.0f) return Note("Other character: they're not in the world right now");
    if (bring) {
        // A metre and a half to the player's right.
        const std::uint64_t args[4] = {refs.me[0], refs.me[1], PackXy(1.5f, 0.0f), FloatBits(0.0f)};
        std::uint64_t to[4] = {};
        if (!Native(native::kGetOffsetInWorldCoords, args, 4, to)) return;
        Place(refs.partner, to[0], to[1], false);
        Note("Other character: brought to you");
    } else {
        const std::uint64_t* who = CarRef(refs) ? refs.car : refs.me;
        Place(who, PackXy(at[0] + 1.5f, at[1]), FloatBits(at[2]), false);
        Note("Other character: you went to them");
    }
}

void GameActions::DoBringLast() {
    Refs refs;
    if (!PlayerRef(refs) || !LastCarRef(refs)) return Note("Bring vehicle: you have no last vehicle");
    if (CarRef(refs) && refs.car[1] == refs.last[1]) return Note("Bring vehicle: you're in it");
    // Five metres in front of the player, facing the way they face.
    const std::uint64_t args[4] = {refs.me[0], refs.me[1], PackXy(0.0f, 5.0f), FloatBits(0.0f)};
    std::uint64_t to[4] = {};
    if (!Native(native::kGetOffsetInWorldCoords, args, 4, to)) return;
    Place(refs.last, to[0], to[1], false);
    std::uint64_t heading[4] = {};
    if (Native(native::kGetEntityHeading, refs.me, 2, heading)) {
        const std::uint64_t turn[3] = {refs.last[0], refs.last[1], heading[0] & 0xFFFFFFFFu};
        Native(native::kSetEntityHeading, turn, 3, nullptr);
    }
    const std::uint64_t ground[5] = {refs.last[0], refs.last[1], 0, 0, 0};
    Native(native::kSetVehicleOnGroundProperly, ground, 5, nullptr);
    Note("Bring vehicle: your last vehicle is in front of you");
}

bool GameActions::CanTemper() const {
    for (std::uint64_t hash : {temper::kGetValue, temper::kSetValue, temper::kGetLevel, temper::kGetCondition,
                               temper::kSetCondition, native::kGetPlayerIndex, native::kPlayerCharacterHash}) {
        if (!HasNative(hash)) return false;
    }
    return true;
}

void GameActions::Temperament(TemperOp op, int level) {
    Request r;
    r.kind = Kind::Temper;
    r.number = static_cast<int>(op);
    r.value = static_cast<std::uint64_t>(level);
    Ask(r);
}

bool GameActions::TakeTemper(Temper& out) {
    AcquireSRWLockExclusive(&lock_);
    const bool fresh = temperNew_;
    if (fresh) out = temper_;
    temperNew_ = false;
    ReleaseSRWLockExclusive(&lock_);
    return fresh;
}

void GameActions::DoTemper(TemperOp op, int level) {
    if (!CanTemper()) return;
    // The character being played: Jason or Lucia (anyone else has no profile).
    std::uint64_t out[4] = {};
    if (!Native(native::kGetPlayerIndex, nullptr, 0, out)) return;
    const std::uint64_t player[1] = {out[0] & 0xFFFFFFFFu};
    std::memset(out, 0, sizeof(out));
    if (!Native(native::kPlayerCharacterHash, player, 1, out)) return;
    const auto played = static_cast<std::uint32_t>(out[0]);
    Temper now;
    if (played == kJason || played == kLucia) {
        now.lucia = played == kLucia;
        const std::uint64_t who[1] = {now.lucia ? temper::kLucia : temper::kJason};
        const auto read = [&](Temper& t) {
            std::uint64_t got[4] = {};
            if (!Native(temper::kGetValue, who, 1, got)) return false;
            std::uint32_t bits = static_cast<std::uint32_t>(got[0]);
            std::memcpy(&t.value, &bits, sizeof(t.value));
            if (!std::isfinite(t.value)) t.value = 0.0f;
            std::memset(got, 0, sizeof(got));
            if (!Native(temper::kGetLevel, who, 1, got)) return false;
            t.level = static_cast<std::int32_t>(got[0]);
            std::memset(got, 0, sizeof(got));
            if (!Native(temper::kGetCondition, who, 1, got)) return false;
            t.condition = static_cast<std::int32_t>(got[0]);
            t.read = true;
            return true;
        };
        if (!read(now)) return Note("Criminal profile: the level couldn't be read");
        Temper& first = temperFirst_[now.lucia ? 1 : 0];
        if (!first.read) first = now;
        bool write = false;
        temper::Target target{};
        if (op == TemperOp::Set || (op == TemperOp::Keep && !temper::At(level, now.value, now.condition))) {
            write = level >= 0 && level < temper::kLevels;
            target = temper::For(level);
        } else if (op == TemperOp::Undo) {
            write = true;
            target = {first.value, first.condition};
        }
        if (write) {
            const auto setValue = [&] {
                std::uint32_t bits = 0;
                std::memcpy(&bits, &target.value, sizeof(bits));
                const std::uint64_t args[2] = {who[0], bits};
                Native(temper::kSetValue, args, 2, out);
            };
            const std::uint64_t condition[2] = {who[0], static_cast<std::uint32_t>(target.condition)};
            // A plain level: the condition cleared first, then the value; a
            // condition kept (Irredeemable): the value first.
            if (target.condition == 0) {
                Native(temper::kSetCondition, condition, 2, out);
                setValue();
            } else {
                setValue();
                Native(temper::kSetCondition, condition, 2, out);
            }
            if (!read(now)) return;
            if (op != TemperOp::Keep) {
                Note("Criminal profile: level written (value, condition)", static_cast<long long>(now.value),
                     now.condition);
            }
        }
    }
    AcquireSRWLockExclusive(&lock_);
    temper_ = now;
    temperNew_ = true;
    ReleaseSRWLockExclusive(&lock_);
}

// The story wallet's own credit, as when the story pays you. The game takes
// one money transaction at a time: a second press while the first is still
// going through is refused, so ViceX tries it again a moment later
// (StepCash) instead of losing it.
void GameActions::DoCash(std::uint64_t amount) {
    if (!CanCash()) return;
    cashRetry_.amount = 0;
    const std::uintptr_t ped = Ped();
    if (ped == 0) return Note("Add cash: no player");
    const std::uint32_t id = *reinterpret_cast<const std::uint32_t*>(ped + 0x9C);
    if ((id & 0x1FFFF) == 0x1FFFF) return Note("Add cash: the player has no id yet");
    using OwnerFn = std::uintptr_t (*)(std::uint32_t);
    const std::uintptr_t owner = reinterpret_cast<OwnerFn>(image_.base + kInventoryOwnerRva)(id);
    if (!Plausible(owner)) return Note("Add cash: this character has no inventory");
    const std::uintptr_t wallet = *reinterpret_cast<const std::uintptr_t*>(owner + kWalletAt);
    if (!Plausible(wallet)) return Note("Add cash: this character has no story wallet");
    const auto later = [&](const char* why) {
        if (cashTries_ >= 8) {
            cashTries_ = 0;
            return Note(why);
        }
        ++cashTries_;
        cashRetry_.amount = amount;
        cashRetry_.at = frames_.load() + 15;
    };
    if (direct_.Has(direct::Fn::InventoryReady) &&
        direct_.As<std::uint32_t (*)(std::uint32_t, std::uintptr_t)>(direct::Fn::InventoryReady)(
            *reinterpret_cast<const std::uint32_t*>(owner + 0xC), *reinterpret_cast<const std::uintptr_t*>(owner + 0x10)) == 0) {
        return later("Add cash: the inventory isn't ready");
    }
    // The game holds cash in hand to $20,000 a character (shops refuse
    // purchases above it), and refuses a payment that would pass it.
    constexpr std::int64_t kWalletMost = 20000;
    std::int64_t before = -1;
    if (direct_.Has(direct::Fn::CashBalance)) {
        before = direct_.As<std::int64_t (*)()>(direct::Fn::CashBalance)();
        if (before >= kWalletMost) {
            cashTries_ = 0;
            return Note("Add cash: the wallet is full ($20,000 is the game's most); Add bank money has no such limit");
        }
        if (before >= 0 && static_cast<std::int64_t>(amount) > kWalletMost - before) {
            amount = static_cast<std::uint64_t>(kWalletMost - before);
            Note("Add cash: the wallet holds $20,000 at most, so it takes (dollars)", static_cast<long long>(amount));
        }
    }
    const std::uint32_t none = *reinterpret_cast<const std::uint32_t*>(image_.base + kNoTransactionRva);
    std::uint32_t done = none;
    std::uint8_t flag = 0;
    using AddFn = void (*)(std::uintptr_t, std::uint32_t*, std::uint32_t, std::uint64_t, std::uint32_t, std::uint8_t*);
    reinterpret_cast<AddFn>(image_.base + kAddCashRva)(wallet, &done, kCashKind, amount, kCashReason, &flag);
    if (done == none) return later("Add cash: the wallet refused");
    cashTries_ = 0;
    cashPaid_ = {before, GetTickCount64() + 3000};
    Note("Add cash: added", static_cast<long long>(amount));
}

// 1.5 s after the last hit, as the game's own regeneration waits, then 4% of
// the max health every half second: empty to full in about 13 s, never while
// dead or dying. The method Kerosene 0.11 documents (SixEyedVixen's #68).
void GameActions::StepRegen() {
    if (!regen_.load()) {
        regenLast_ = -1;
        return;
    }
    const unsigned long long now = GetTickCount64();
    if (now < regenNext_) return;
    regenNext_ = now + 500;
    Refs refs;
    if (!PlayerRef(refs)) return;
    const std::uint64_t dying[3] = {refs.me[0], refs.me[1], 1};
    std::uint64_t out[4] = {};
    if (!Native(native::kIsPedDeadOrDying, dying, 3, out) || static_cast<std::uint8_t>(out[0]) != 0) {
        regenLast_ = -1;
        return;
    }
    std::memset(out, 0, sizeof(out));
    if (!Native(native::kGetEntityHealth, refs.me, 2, out)) return;
    long long health = static_cast<std::int32_t>(out[0]);
    std::memset(out, 0, sizeof(out));
    if (!Native(native::kGetEntityMaxHealth, refs.me, 2, out)) return;
    const long long most = static_cast<std::int32_t>(out[0]);
    if (health <= 0 || most <= 0 || most > 100000) {
        regenLast_ = -1;
        return;
    }
    if (regenLast_ >= 0 && health < regenLast_) regenHitAt_ = now;
    if (health < most && now - regenHitAt_ >= 1500) {
        health = std::min(most, health + std::max(1LL, most * 4 / 100));
        const std::uint64_t set[7] = {refs.me[0], refs.me[1], static_cast<std::uint64_t>(health), 0, 0, 0, 0};
        Native(native::kSetEntityHealth, set, 7, nullptr);
    }
    regenLast_ = health;
}

// Run speed, the way Kerosene 0.10 measured it in game: a relative force of
// type 1 every frame moves a ped on the ground (about 0.8 m/s more per unit,
// the animation resetting the speed each frame so it doesn't build up). A
// controller holds the asked speed: feed-forward from that measure, plus an
// integral term for slopes and the frame rate, ramped in over 0.3 s. Only on
// foot, on the ground, at half the normal speed or more (never squeezed into
// a wall); in the air no push, and for 0.6 s after one any speed above what
// you had on the ground is taken off, so a jump never flings you.
void GameActions::StepRunBoost() {
    constexpr std::uint64_t kIsPedOnFoot = 0x4C80A64DFE011982ull, kIsPedSprinting = 0xD3F03E97A81BA832ull,
                            kIsPedRunning = 0xE890D75D3AD79003ull, kIsPedWalking = 0xD464F8E521B3E7B4ull,
                            kIsPedRagdoll = 0xA7E3A4AAB81B1688ull;
    constexpr float kPerUnit = 0.8f, kMaxForce = 70.0f, kIntegral = 2.5f, kRampTime = 0.3f;
    const float times = runBoost_.load();
    auto& b = boost_;
    const unsigned long long now = GetTickCount64();
    const float dt = b.lastAt == 0 ? 0.0f : std::clamp(static_cast<float>(now - b.lastAt) / 1000.0f, 0.0f, 0.1f);
    b.lastAt = now;
    if (times <= 1.001f || !HasNative(kApplyForceToEntity) || !HasNative(kIsPedOnFoot)) {
        b.integral = b.ramp = 0.0f;
        return;
    }
    b.sincePush += dt;
    Refs refs;
    if (!PlayerRef(refs)) return;
    const auto yes = [&](std::uint64_t hash) {
        std::uint64_t out[4] = {};
        return Native(hash, refs.me, 2, out) && static_cast<std::uint8_t>(out[0]) != 0;
    };
    const std::uint64_t speedArgs[3] = {refs.me[0], refs.me[1], 0};
    std::uint64_t speed[4] = {};
    if (!Native(kGetEntitySpeedVector, speedArgs, 3, speed)) return;
    const float vx = AsFloat(speed[0]), vy = AsFloat(speed[0], 1), vz = AsFloat(speed[1]);
    if (!std::isfinite(vx) || !std::isfinite(vy) || !std::isfinite(vz)) return;
    const float hs = std::sqrt(vx * vx + vy * vy);
    const bool air = yes(native::kIsEntityInAir) || yes(native::kIsPedFalling) || yes(native::kIsPedJumping);
    if (air || !yes(kIsPedOnFoot) || yes(kIsPedRagdoll) || yes(native::kIsPedSwimming) || yes(native::kIsPedClimbing)) {
        b.integral = b.ramp = 0.0f;
        if (air && b.sincePush < 0.6f && hs > b.groundSpeed + 0.5f && hs > 0.1f) {
            const float k = b.groundSpeed / hs;
            const std::uint64_t set[4] = {refs.me[0], refs.me[1], PackXy(vx * k, vy * k), FloatBits(vz)};
            Native(native::kSetEntityVelocity, set, 4, nullptr);
        }
        return;
    }
    b.groundSpeed = hs;
    const float base = yes(kIsPedSprinting) ? 7.0f : yes(kIsPedRunning) ? 4.5f : yes(kIsPedWalking) ? 1.6f : 0.0f;
    if (base <= 0.0f || hs < 0.5f * base) {
        b.integral = b.ramp = 0.0f;
        return;
    }
    const float target = base * times;
    b.groundSpeed = std::min(hs, target);
    const float forward = (target - base) / kPerUnit;
    b.integral = std::clamp(b.integral + kIntegral * (target - hs) * dt / kPerUnit, -forward, kMaxForce);
    b.ramp = std::min(1.0f, b.ramp + dt / kRampTime);
    const float force = std::clamp((forward + b.integral) * b.ramp, 0.0f, kMaxForce);
    if (force <= 0.0f) return;
    // The way you're moving, in your own frame (x right, y ahead): the force is relative.
    std::uint64_t ahead[4] = {};
    if (!Native(native::kGetEntityForwardVector, refs.me, 2, ahead)) return;
    const float fx = AsFloat(ahead[0]), fy = AsFloat(ahead[0], 1);
    if (!std::isfinite(fx) || !std::isfinite(fy)) return;
    const float lx = (vx * fy - vy * fx) / hs, ly = (vx * fx + vy * fy) / hs;
    const std::uint64_t push[13] = {refs.me[0], refs.me[1], 1, PackXy(lx * force, ly * force), FloatBits(0.0f),
                                    0, 0, 0, 1, 1, 1, 0, 1};
    Native(kApplyForceToEntity, push, 13, nullptr);
    b.sincePush = 0.0f;
}

// Set cash: the cash in hand made exactly the amount asked. Up, through the
// game's own payment; down, on the wallet itself (WalletItem.h) and with a
// dollar of the game's own, so the figure on screen follows. It looks at the
// balance again until the game has booked it, so asking twice in a row
// can't pay twice.
void GameActions::StepCashSet() {
    if (const std::int64_t asked = cashTarget_.exchange(-1); asked >= 1) cashSet_ = {asked, 0, 0};
    if (cashSet_.amount < 0 || cashRetry_.amount != 0) return;
    if (!CanCash() || !direct_.Has(direct::Fn::CashBalance)) {
        cashSet_.amount = -1;
        return;
    }
    const std::int64_t now = direct_.As<std::int64_t (*)()>(direct::Fn::CashBalance)(), target = cashSet_.amount;
    const auto step = wallet::NextSetStep(now, target, cashSet_.payments, cashSet_.lowered, cashPaid_, GetTickCount64());
    if (step == wallet::SetStep::Wait) return;
    if (step == wallet::SetStep::Pay || step == wallet::SetStep::Lower) {
        Note("Cash: to set, and in hand before (dollars)", static_cast<long long>(target), static_cast<long long>(now));
    }
    if (step == wallet::SetStep::Pay) {
        ++cashSet_.payments;
        cashTries_ = 0;
        return DoCash(static_cast<std::uint64_t>(target - now));
    }
    if (step == wallet::SetStep::Lower) {
        ++cashSet_.lowered;
        if (!LowerCash(now, wallet::LowerTo(target))) {
            cashSet_.amount = -1;
            return Note("Set cash: the wallet wasn't found, so nothing changed");
        }
        if (cashLocked_ >= 0) cashLocked_ = target;  // Lock cash holds the new amount, whatever comes next
        return;                                      // the last dollar, and the check, on the next frame
    }
    cashSet_.amount = -1;
    if (step == wallet::SetStep::Unread) return Note("Set cash: the balance couldn't be read");
    if (step == wallet::SetStep::Refused) return Note("Set cash: the game didn't take the payment; try again in a moment");
    if (cashLocked_ >= 0) cashLocked_ = target;  // Lock cash holds the new amount
    Note("Set cash: done");
}

void GameActions::StepCash() {
    if (GetTickCount64() - moneyWatched_.load() < 500 && frames_.load() >= moneyAt_) {
        moneyAt_ = frames_.load() + 30;
        if (CanCash() && direct_.Has(direct::Fn::CashBalance)) cashNow_ = direct_.As<std::int64_t (*)()>(direct::Fn::CashBalance)();
        if (direct_.Has(direct::Fn::BankBalance)) bankNow_ = direct_.As<std::int64_t (*)()>(direct::Fn::BankBalance)();
    }
    if (!bankLock_.load()) {
        bankLocked_ = -1;
    } else if (frames_.load() >= bankLockAt_ && direct_.Has(direct::Fn::BankBalance)) {
        bankLockAt_ = frames_.load() + 120;
        const std::int64_t now = direct_.As<std::int64_t (*)()>(direct::Fn::BankBalance)();
        if (now >= 0) {
            if (bankLocked_ < 0) {
                bankLocked_ = now;
                Note("Lock bank money: held at (dollars)", static_cast<long long>(now));
            } else if (now < bankLocked_ && !bankPaid_.Waits(now, GetTickCount64())) {
                Do(DirectOp::BankCash, 0.0f, 0.0f, 0.0f, static_cast<std::uint64_t>(bankLocked_ - now));
                bankLockAt_ = frames_.load() + 300;  // the deposit shows a moment later
            }
        }
    }
    StepCashSet();
    if (!cashLock_.load()) {
        cashLocked_ = -1;
    } else if (frames_.load() >= cashLockAt_ && cashRetry_.amount == 0 && cashSet_.amount < 0 && CanCash() &&
               direct_.Has(direct::Fn::CashBalance)) {
        cashLockAt_ = frames_.load() + 120;
        const std::int64_t now = direct_.As<std::int64_t (*)()>(direct::Fn::CashBalance)();
        if (now >= 0) {
            if (cashLocked_ < 0) {
                cashLocked_ = now;
                Note("Lock cash: held at (dollars)", static_cast<long long>(now));
            } else if (now < cashLocked_ && !cashPaid_.Waits(now, GetTickCount64())) {
                DoCash(static_cast<std::uint64_t>(cashLocked_ - now));
            }
        }
    }
    if (cashRetry_.amount == 0 || frames_.load() < cashRetry_.at) return;
    const std::uint64_t amount = cashRetry_.amount;
    DoCash(amount);
}

// Paint, the way the game's mod shop does it (Kerosene 0.10.2, MIT, after
// letilav0/VISE's research, MIT): a car's colours are mod items in named
// slots, so ViceX fits the game's paint nearest the colour asked. Writing the
// colour into the paint's memory (below, the old way) shows nothing in GTA VI
// (tried in Vodka 2026-12-12); it stays as the fallback when the catalog can't
// be read.
namespace {
constexpr std::uint32_t kModItemCatalogRva = 0x0AB83EB8;  // +0x14 count, +0x18 u32 offsets into the item database
constexpr std::uint32_t kItemDatabaseRva = 0x0AB83EC0;
constexpr std::uint64_t kModItemSlot = 0xAC7E989CA0303B7A;  // (item) -> slot hash
constexpr std::uint64_t kPaintRgb = 0xCC9674C536710C5C;     // (item, int* r, int* g, int* b) -> bool
constexpr std::uint64_t kGetModSlot = 0x5F92584040AFFA8B;   // (vehicle, slot) -> item, the slot itself when unknown
constexpr std::uint64_t kFitModItem = 0xF8D9720AB9633C40;   // (vehicle, item, false)
constexpr std::uint64_t kRemoveModItem = 0xBAF45734DD937C4E;  // (vehicle, item)
constexpr std::uint32_t kSlotPrimary = 0xFDB508CB, kSlotSecondary = 0x96853611, kSlotThird = 0x5A3D8325,
                        kSlotSecondaryAlt = 0x32A87BF6;
constexpr std::uint32_t kTraitPaint = 0x03;
bool PaintSlot(std::uint32_t s) { return s == kSlotPrimary || s == kSlotSecondary || s == kSlotThird || s == kSlotSecondaryAlt; }
bool PointerLike(std::uint64_t p) { return p >= 0x10000 && (p >> 47) == 0; }
}  // namespace

// The siren's four parts: no names known; together they make the horn run a
// police siren, lights and sound, without changing the vehicle's look.
constexpr std::uint32_t kSirenParts[] = {0x4FD248B1, 0xE98F6CA0, 0xECEABCD5, 0x8B99F1D5};

void GameActions::StepSiren(unsigned long long frame) {
    const int ask = sirenAsk_.exchange(0);
    if (ask == 0 && (sirenCheckAt_ == 0 || frame < sirenCheckAt_)) return;
    for (std::uint64_t hash : {kModItemSlot, kGetModSlot, kFitModItem, kRemoveModItem}) {
        if (!HasNative(hash)) {
            sirenCheckAt_ = 0;
            return Note("Police siren: the game's mod item natives aren't there");
        }
    }
    Refs refs;
    if (!CarRef(refs) || (refs.car[0] == 0 && refs.car[1] == 0)) {
        sirenCheckAt_ = 0;
        if (ask != 0) Note("Police siren: get in a vehicle first");
        return;
    }
    const auto fitted = [&] {
        int n = 0;
        for (std::uint32_t part : kSirenParts) {
            const std::uint64_t slotArgs[1] = {part};
            std::uint64_t slot[4] = {};
            if (!Native(kModItemSlot, slotArgs, 1, slot)) continue;
            const std::uint64_t readArgs[3] = {refs.car[0], refs.car[1], static_cast<std::uint32_t>(slot[0])};
            std::uint64_t now[4] = {};
            if (Native(kGetModSlot, readArgs, 3, now) && static_cast<std::uint32_t>(now[0]) == part) ++n;
        }
        return n;
    };
    if (ask != 0) {
        sirenOn_ = ask == 1;
        for (std::uint32_t part : kSirenParts) {
            if (sirenOn_) {
                const std::uint64_t fitArgs[4] = {refs.car[0], refs.car[1], part, 0};
                Native(kFitModItem, fitArgs, 4, nullptr);
            } else {
                const std::uint64_t removeArgs[3] = {refs.car[0], refs.car[1], part};
                Native(kRemoveModItem, removeArgs, 3, nullptr);
            }
        }
        sirenCheckAt_ = frame + 25;  // a fit shows a moment later (as paint's)
        return;
    }
    sirenCheckAt_ = 0;
    const int n = fitted();
    Note("Police siren: parts on the vehicle (of 4)", n);
    if (sirenOn_) {
        Note(n == 4 ? "Police siren: on: use the horn" : n == 0 ? "Police siren: this vehicle refused it" : "Police siren: only some parts went on");
    } else {
        Note(n == 0 ? "Police siren: off" : "Police siren: some parts stayed on");
    }
}

bool GameActions::ReadPaints() {
    if (!paints_.empty()) return true;
    if (paintReads_ >= 3) return false;
    ++paintReads_;
    for (std::uint64_t hash : {kModItemSlot, kPaintRgb, kGetModSlot, kFitModItem, kRemoveModItem}) {
        if (!HasNative(hash)) {
            paintReads_ = 3;
            Note("Paint: the game's mod item natives aren't there");
            return false;
        }
    }
    const std::uint64_t catalog = *reinterpret_cast<const std::uint64_t*>(image_.base + kModItemCatalogRva);
    const std::uint64_t database = *reinterpret_cast<const std::uint64_t*>(image_.base + kItemDatabaseRva);
    if (!PointerLike(catalog) || !PointerLike(database)) return false;
    const std::uint32_t count = *reinterpret_cast<const std::uint32_t*>(catalog + 0x14);
    const std::uint64_t offsetsAt = *reinterpret_cast<const std::uint64_t*>(catalog + 0x18);
    if (count == 0 || count > 262144 || !PointerLike(offsetsAt)) return false;
    const auto* offsets = reinterpret_cast<const std::uint32_t*>(offsetsAt);
    std::vector<std::uint32_t> candidates;
    for (std::uint32_t i = 0; i < count && candidates.size() < 65536; ++i) {
        const std::uint32_t offset = offsets[i];
        if (offset == 0) continue;
        const auto* e = reinterpret_cast<const std::uint8_t*>(database + offset);
        if (e[0x19] != 1) continue;  // not a mod item
        const std::uint32_t hash = *reinterpret_cast<const std::uint32_t*>(e + 0x20);
        if (hash == 0) continue;
        bool paint = false;
        const std::uint64_t meta = *reinterpret_cast<const std::uint64_t*>(e + 0x10);
        if (PointerLike(meta)) paint = PaintSlot(*reinterpret_cast<const std::uint32_t*>(meta + 0x0C));
        if (!paint) {
            const std::uint32_t all = *reinterpret_cast<const std::uint32_t*>(e + 0x2C);
            const std::uint32_t first = e[0x70];
            const std::uint64_t traits = *reinterpret_cast<const std::uint64_t*>(e + 0x50);
            if (PointerLike(traits) && all > first && all - first <= 64) {
                const auto* ids = reinterpret_cast<const std::uint32_t*>(traits + static_cast<std::uint32_t>(e[0x71]) * 4u);
                for (std::uint32_t j = 0; j < all - first && !paint; ++j) paint = ids[j] == kTraitPaint;
            }
        }
        if (paint) candidates.push_back(hash);
    }
    paints_.reserve(candidates.size());
    for (std::uint32_t hash : candidates) {
        alignas(16) std::uint64_t r[2] = {}, g[2] = {}, b[2] = {};
        const std::uint64_t rgbArgs[4] = {hash, reinterpret_cast<std::uint64_t>(r), reinterpret_cast<std::uint64_t>(g),
                                          reinterpret_cast<std::uint64_t>(b)};
        std::uint64_t ok[4] = {};
        if (!Native(kPaintRgb, rgbArgs, 4, ok) || (ok[0] & 0xFF) == 0) continue;  // no colour: not a paint you can buy
        const std::uint64_t slotArgs[1] = {hash};
        std::uint64_t slot[4] = {};
        if (!Native(kModItemSlot, slotArgs, 1, slot) || !PaintSlot(static_cast<std::uint32_t>(slot[0]))) continue;
        const auto byte = [](std::uint64_t v) {
            const auto i = static_cast<std::int32_t>(static_cast<std::uint32_t>(v));
            return static_cast<std::uint8_t>(std::clamp(i, 0, 255));
        };
        paints_.push_back({hash, static_cast<std::uint32_t>(slot[0]), byte(r[0]), byte(g[0]), byte(b[0])});
    }
    Note("Paint: the game's catalog (entries, paints with a colour)", count, static_cast<long long>(paints_.size()));
    return !paints_.empty();
}

const GameActions::PaintItem* GameActions::NearestPaint(std::uint32_t slot, int r, int g, int b) const {
    const PaintItem* best = nullptr;
    long long bestDistance = -1;
    for (const auto& p : paints_) {
        if (p.slot != slot) continue;
        const long long dr = p.r - r, dg = p.g - g, db = p.b - b;
        const long long d = dr * dr + dg * dg + db * db;
        if (best == nullptr || d < bestDistance) {
            best = &p;
            bestDistance = d;
            if (d == 0) break;
        }
    }
    return best;
}

// The item in a slot; 0 when empty or unknown (the reader's result keeps the
// slot itself when it can't answer: Kerosene's research, MIT).
std::uint32_t GameActions::PaintIn(const std::uint64_t* car, std::uint32_t slot) {
    const std::uint64_t readArgs[3] = {car[0], car[1], slot};
    std::uint64_t now[4] = {};
    if (!Native(kGetModSlot, readArgs, 3, now)) return 0;
    const auto item = static_cast<std::uint32_t>(now[0]);
    return item == slot ? 0 : item;
}

// What's in the slot off first, then the new item on, as the shop does. The
// slot shows the new item only a moment later (Kerosene checks it 0.4 s on;
// read at once, it said "didn't take" on a car it then painted, Vodka
// 2026-12-12): true when the fit was asked.
bool GameActions::FitPaint(const std::uint64_t* car, std::uint32_t slot, std::uint32_t item) {
    const std::uint32_t current = PaintIn(car, slot);
    if (current == item) return true;
    if (current != 0) {
        const std::uint64_t removeArgs[3] = {car[0], car[1], current};
        Native(kRemoveModItem, removeArgs, 3, nullptr);
    }
    const std::uint64_t fitArgs[4] = {car[0], car[1], item, 0};
    return Native(kFitModItem, fitArgs, 4, nullptr);
}

void GameActions::DoPaint(const float rgb[3], bool quiet) {
    if (!CanPaint()) return;
    if (PlayerVehicle() == 0) {
        if (!quiet) Note("Paint: you're not in a vehicle");
        return;
    }
    float color[3];
    for (int i = 0; i < 3; ++i) color[i] = std::clamp(std::isfinite(rgb[i]) ? rgb[i] : 0.0f, 0.0f, 1.0f);
    Refs refs;
    if (ReadPaints() && CarRef(refs)) {
        const int r = static_cast<int>(color[0] * 255.0f + 0.5f), g = static_cast<int>(color[1] * 255.0f + 0.5f),
                  b = static_cast<int>(color[2] * 255.0f + 0.5f);
        const PaintItem* primary = NearestPaint(kSlotPrimary, r, g, b);
        const PaintItem* secondary = NearestPaint(kSlotSecondary, r, g, b);
        if (secondary == nullptr) secondary = NearestPaint(kSlotSecondaryAlt, r, g, b);
        const bool a = primary != nullptr && FitPaint(refs.car, primary->slot, primary->item);
        const bool c = secondary != nullptr && FitPaint(refs.car, secondary->slot, secondary->item);
        if (!quiet) {
            NoteHex("Paint: fitted the game's paints (primary, secondary, asked)", primary ? primary->item : 0,
                    secondary ? secondary->item : 0, a ? 1 : 0, c ? 1 : 0);
        }
        if (a) {
            // Checked about 0.4 s on (24 updates at 60 a second).
            paintCheck_.frames = 24;
            paintCheck_.car[0] = refs.car[0];
            paintCheck_.car[1] = refs.car[1];
            paintCheck_.slot = primary->slot;
            paintCheck_.item = primary->item;
            std::memcpy(paintCheck_.color, color, sizeof(color));
            paintCheck_.quiet = quiet;
            return;
        }
    }
    PaintOldWay(color, quiet);
}

void GameActions::StepPaintCheck() {
    if (paintCheck_.frames <= 0 || --paintCheck_.frames > 0) return;
    const std::uint32_t now = PaintIn(paintCheck_.car, paintCheck_.slot);
    if (now == paintCheck_.item) {
        if (!paintCheck_.quiet) Note("Paint: done");
        return;
    }
    if (!paintCheck_.quiet) {
        NoteHex("Paint: the slot a moment later (asked, has)", paintCheck_.item, now);
        Note("Paint: the game didn't take the paint on this vehicle");
    }
    if (PlayerVehicle() != 0) PaintOldWay(paintCheck_.color, paintCheck_.quiet);
}

// Into the paint's memory: what ViceX did before the mod items. Kept for when
// the catalog can't be read or a fit doesn't take.
void GameActions::PaintOldWay(const float color[3], bool quiet) {
    const std::uintptr_t vehicle = PlayerVehicle();
    if (vehicle == 0) return;
    const std::uintptr_t body = *reinterpret_cast<const std::uintptr_t*>(vehicle + kBodyAt);
    if (!Plausible(body)) {
        if (!quiet) Note("Paint: this vehicle has no body to paint");
        return;
    }
    using PaintFn = std::uintptr_t (*)(std::uintptr_t);
    const std::uintptr_t paint = reinterpret_cast<PaintFn>(image_.base + kPaintRva)(body);
    if (!Plausible(paint)) {
        if (!quiet) Note("Paint: this vehicle can't be painted");
        return;
    }
    std::memcpy(reinterpret_cast<void*>(paint + kPrimaryAt), color, 3 * sizeof(float));
    std::memcpy(reinterpret_cast<void*>(paint + kSecondaryAt), color, 3 * sizeof(float));
    if (!quiet) Note("Paint: done (the old way)");
}

namespace {
template <class T>
bool ReadAt(std::uintptr_t at, T& out) {
    return ReadMemory(at, &out, sizeof(T)) == sizeof(T);
}
}  // namespace

// How many parts the vehicle has and which are trackers; no list yet: 0.
TrackerWork::Look GameActions::LookForTrackers(std::uintptr_t vehicle, std::uintptr_t& items,
                                               std::vector<std::uint32_t>& handles) {
    TrackerWork::Look look;
    handles.clear();
    items = 0;
    std::uint32_t id = 0, count = 0;
    std::uintptr_t list = 0;
    if (!trackerOk_ || vehicle == 0 || !ReadAt(vehicle + 0x9C, id)) return look;
    items = reinterpret_cast<std::uintptr_t (*)(std::uint32_t)>(image_.base + kVehicleItemsRva)(id);
    if (!Plausible(items) || !ReadAt(items + kItemCountAt, count) || count == 0 || !ReadAt(items + kItemsAt, list) || !Plausible(list)) {
        return look;
    }
    std::vector<std::uintptr_t> all(std::min<std::uint32_t>(count, 0x200));
    if (ReadMemory(list, all.data(), all.size() * sizeof(std::uintptr_t)) != all.size() * sizeof(std::uintptr_t)) return look;
    for (const std::uintptr_t item : all) {
        std::uint32_t key = 0, handle = 0;
        std::uintptr_t inner = 0;
        if (!Plausible(item) || !ReadAt(item + 0x20, key)) continue;
        ++look.items;
        if (std::find(std::begin(kTrackerItems), std::end(kTrackerItems), key) == std::end(kTrackerItems)) continue;
        ++look.trackers;
        if (ReadAt(item + 0x10, inner) && Plausible(inner) && ReadAt(inner + 0xC, handle)) handles.push_back(handle);
    }
    return look;
}

void GameActions::TakeTrackersOff(const std::uint64_t* car) {
    for (std::uint32_t item : kTrackerItems) {
        const std::uint64_t args[3] = {car[0], car[1], item};
        if (!Native(kRemoveVehiclePart, args, 3, nullptr)) return;
    }
}

void GameActions::TakeTrackersOffOldWay(std::uintptr_t vehicle, std::uintptr_t items, const std::vector<std::uint32_t>& handles) {
    if (handles.empty()) return;
    for (std::uint32_t handle : handles) {
        reinterpret_cast<void (*)(std::uintptr_t, std::uint32_t)>(image_.base + kRemoveItemRva)(items, handle);
    }
    reinterpret_cast<void (*)(std::uintptr_t, std::uintptr_t, std::uint32_t, std::uintptr_t)>(image_.base + kItemsChangedRva)(
        items + 0x10, vehicle, 0xB, items + 0x60);
}

// Now, both ways: for a vehicle that's been driven, before Make it mine has
// the game write it down.
void GameActions::UntrackNow(const std::uint64_t* car, std::uintptr_t vehicle) {
    std::uintptr_t items = 0;
    std::vector<std::uint32_t> handles;
    if (LookForTrackers(vehicle, items, handles).trackers == 0) return;
    TakeTrackersOff(car);
    if (LookForTrackers(vehicle, items, handles).trackers != 0) TakeTrackersOffOldWay(vehicle, items, handles);
}

void GameActions::Untrack(const std::uint64_t* car, bool asked) {
    if (!trackerOk_) return;
    constexpr std::size_t kMost = 8;
    for (Untracking& u : untracking_) {
        if (u.car[0] != car[0] || u.car[1] != car[1]) continue;
        u.asked = u.asked || asked;
        return;
    }
    if (untracking_.size() >= kMost) untracking_.erase(untracking_.begin());
    Untracking u;
    u.car[0] = car[0];
    u.car[1] = car[1];
    u.asked = asked;
    untracking_.push_back(u);
}

void GameActions::DoTracker() {
    Refs refs;
    if (PlayerVehicle() == 0 || !CarRef(refs)) return Note("Remove tracker: you're not in a vehicle");
    Untrack(refs.car, true);
}

// Every 10 updates while a vehicle waits for it; otherwise nothing.
void GameActions::StepUntrack(unsigned long long frame) {
    if (untracking_.empty() || frame < untrackAt_) return;
    untrackAt_ = frame + 10;
    Refs refs;
    CarRef(refs);
    std::vector<Around> around;
    std::uintptr_t items = 0;
    std::vector<std::uint32_t> handles;
    for (std::size_t i = 0; i < untracking_.size();) {
        Untracking& u = untracking_[i];
        std::uintptr_t vehicle = 0;
        if (refs.car[0] == u.car[0] && refs.car[1] == u.car[1]) {
            vehicle = PlayerVehicle();
        } else {
            if (around.empty()) {
                around.resize(64);
                around.resize(static_cast<std::size_t>(LookAround(refs, true, 120.0f, around.data(), 64)));
            }
            for (const Around& a : around) {
                if (a.ref[0] == u.car[0] && a.ref[1] == u.car[1]) vehicle = a.entity;
            }
        }
        const TrackerWork::Look look = LookForTrackers(vehicle, items, handles);
        // Counted before the game's code runs: a fault there ends this update's work, and the next look goes on from here.
        const TrackerWork::Do next = u.work.Next(look);
        if (next == TrackerWork::Do::TakeOff) {
            TakeTrackersOff(u.car);
        } else if (next == TrackerWork::Do::TakeOffOld) {
            TakeTrackersOffOldWay(vehicle, items, handles);
        } else if (next == TrackerWork::Do::End) {
            const TrackerWork::Result result = u.work.Ended();
            Note(result == TrackerWork::Result::Removed     ? "Remove tracker: gone from the vehicle's parts (trackers, parts left)"
                 : result == TrackerWork::Result::NoTracker ? "Remove tracker: this vehicle has none (trackers, parts looked at)"
                 : result == TrackerWork::Result::Stuck     ? "Remove tracker: still there after trying both ways (trackers, parts)"
                                                            : "Remove tracker: the vehicle's parts couldn't be read (it's gone, or too far)",
                 u.work.Found(), look.items);
            if (u.asked) trackerSaid_ = static_cast<int>(result);
            untracking_.erase(untracking_.begin() + static_cast<std::ptrdiff_t>(i));
            continue;
        }
        ++i;
    }
}

// ---------- Make it mine (worldsmith's) ----------

namespace {

// joaat("slotid_vehicle_<n>"), n from 0 to 39.
std::uint32_t VehicleSlot(int n) {
    static const std::array<std::uint32_t, kVehicleSlots> slots = [] {
        std::array<std::uint32_t, kVehicleSlots> s{};
        for (int i = 0; i < kVehicleSlots; ++i) s[i] = Joaat("slotid_vehicle_" + std::to_string(i));
        return s;
    }();
    return slots[n];
}

int SlotNumber(std::uint32_t slot) {
    for (int n = 0; n < kVehicleSlots; ++n) {
        if (VehicleSlot(n) == slot) return n;
    }
    return -1;
}

}  // namespace

const GameActions::StoreItem* GameActions::FindItem(const std::vector<StoreItem>& store, std::uintptr_t item) {
    for (const auto& s : store) {
        if (s.item == item) return &s;
    }
    return nullptr;
}

// An item and everything under it, the deepest first (as worldsmith drops them).
void GameActions::Descendants(const std::vector<StoreItem>& store, std::uintptr_t root, std::vector<const StoreItem*>& out,
                              int depth) {
    if (depth > 8) return;
    for (const auto& s : store) {
        if (s.parent == root && s.item != root) Descendants(store, s.item, out, depth + 1);
    }
    if (const auto* self = FindItem(store, root)) out.push_back(self);
}

std::uintptr_t GameActions::Inventory() {
    const std::uintptr_t ped = Ped();
    std::uint32_t id = 0;
    if (ped == 0 || !ReadAt(ped + 0x9C, id) || (id & 0x1FFFF) == 0x1FFFF) return 0;
    using OwnerFn = std::uintptr_t (*)(std::uint32_t);
    const std::uintptr_t owner = reinterpret_cast<OwnerFn>(image_.base + kInventoryOwnerRva)(id);
    return Plausible(owner) ? owner : 0;
}

bool GameActions::ReadStore(std::uintptr_t inventory, std::vector<StoreItem>& out) {
    out.clear();
    std::uintptr_t store = 0, table = 0;
    std::uint32_t groups = 0;
    if (!ReadAt(inventory + kStoreAt, store) || !Plausible(store) || !ReadAt(store + kGroupsAt, groups) ||
        !ReadAt(store + kTableAt, table) || !Plausible(table)) {
        return false;
    }
    std::uint8_t group[kGroupSize];
    for (std::uint32_t g = 0; g < std::min<std::uint32_t>(groups, 0x1000); ++g) {
        if (ReadMemory(table + static_cast<std::uintptr_t>(g) * kGroupSize, group, sizeof(group)) != sizeof(group)) continue;
        for (int j = 0; j < 16; ++j) {
            if ((group[j] & 0x80) != 0) continue;
            StoreItem s;
            std::memcpy(&s.item, group + 0x20 + j * 0x18, sizeof(s.item));
            std::uintptr_t type = 0;
            if (!Plausible(s.item) || !ReadAt(s.item + kParentAt, s.parent) || !ReadAt(s.item + kTypeAt, type) ||
                !ReadAt(s.item + kSlotAt, s.slot)) {
                continue;
            }
            if (Plausible(type)) ReadAt(type + 8, s.kind);
            out.push_back(s);
        }
    }
    return true;
}

bool GameActions::MakeItem(std::uintptr_t inventory, std::uint32_t kind, std::uintptr_t parent, std::uint32_t slot,
                           std::string& why) {
    alignas(16) std::uint8_t key[16] = {};
    if (ReadMemory(parent + kKeyAt, key, sizeof(key)) != sizeof(key)) {
        why = "the item to put it in couldn't be read";
        return false;
    }
    using BeginFn = std::uintptr_t (*)(std::uintptr_t, std::uint32_t, std::uint32_t, std::uint32_t);
    std::uintptr_t transaction = reinterpret_cast<BeginFn>(image_.base + kBeginRva)(inventory, kMakeReason, 0, 0);
    if (transaction == 0) {
        why = "the inventory refused to begin";
        return false;
    }
    alignas(16) std::uint8_t request[0x240] = {};
    alignas(16) std::uint8_t made[16] = {};
    using RequestFn = void (*)(void*, std::uint32_t, std::uint32_t, const void*, std::uint32_t, std::uint32_t,
                               std::uint32_t, void*, std::uint64_t, std::uint32_t);
    reinterpret_cast<RequestFn>(image_.base + kRequestRva)(request, kind, 1, key, slot, 0, kMakeReason, made, 0, 1);
    using AddFn = bool (*)(std::uintptr_t, void*, std::uint32_t);
    const bool added = reinterpret_cast<AddFn>(image_.base + kAddRequestRva)(transaction, request, 0);
    reinterpret_cast<void (*)(void*)>(image_.base + kEndRequestRva)(request);
    std::uint32_t none = 0;
    using CommitFn = void (*)(std::uintptr_t, std::uint32_t*, std::uintptr_t*);
    reinterpret_cast<CommitFn>(image_.base + kCommitRva)(inventory, &none, &transaction);
    if (!added) why = "the inventory refused the new item";
    return added;
}

bool GameActions::DropItem(std::uintptr_t inventory, std::uintptr_t item, std::uint32_t kind, std::string& why) {
    alignas(16) std::uint8_t op[0x40] = {};
    std::uint64_t owner = 0;
    if (ReadMemory(item + kKeyAt, op + 0x18, 16) != 16 || !ReadAt(item + 0x18, owner)) {
        why = "an item couldn't be read";
        return false;
    }
    const std::uint32_t reason = kDropReason;
    std::memcpy(op + 0x10, &reason, sizeof(reason));
    std::memcpy(op + 0x28, &owner, sizeof(owner));
    std::memcpy(op + 0x30, &kind, sizeof(kind));
    using BeginFn = std::uintptr_t (*)(std::uintptr_t, std::uint32_t, std::uint32_t, std::uint32_t);
    std::uintptr_t transaction = reinterpret_cast<BeginFn>(image_.base + kBeginRva)(inventory, kDropReason, 0, 0);
    if (transaction == 0) {
        why = "the inventory refused to begin";
        return false;
    }
    using DropFn = bool (*)(std::uintptr_t, void*, std::uint32_t);
    const bool dropped = reinterpret_cast<DropFn>(image_.base + kDropRva)(transaction, op, 0);
    std::uint32_t none = 0;
    using CommitFn = void (*)(std::uintptr_t, std::uint32_t*, std::uintptr_t*);
    reinterpret_cast<CommitFn>(image_.base + kCommitRva)(inventory, &none, &transaction);
    if (!dropped) why = "the inventory refused to drop an item";
    return dropped;
}

void GameActions::DoOwn() {
    if (!CanOwn()) return;
    if (own_.step != kOwnOff) return Note("Make it mine: still busy with the last vehicle");
    Refs refs;
    const std::uintptr_t vehicle = PlayerVehicle();
    if (vehicle == 0 || !CarRef(refs)) return Note("Make it mine: you're not in a vehicle");
    // The model: the hash of its name at +0x68 of its model info (+0x20),
    // named by vehicles.txt.
    std::uintptr_t info = 0;
    std::uint32_t modelHash = 0;
    if (!ReadAt(vehicle + 0x20, info) || !Plausible(info) || !ReadAt(info + 0x68, modelHash)) {
        return Note("Make it mine: this vehicle's model couldn't be read");
    }
    std::string model;
    AcquireSRWLockShared(&lock_);
    const auto named = std::lower_bound(vehicleNames_.begin(), vehicleNames_.end(), std::make_pair(modelHash, std::string()));
    if (named != vehicleNames_.end() && named->first == modelHash) model = named->second;
    ReleaseSRWLockShared(&lock_);
    if (model.empty()) return NoteHex("Make it mine: this vehicle's model isn't in vehicles.txt (its hash)", modelHash);

    // The character being played.
    std::uint64_t out[4] = {};
    if (!Native(native::kGetPlayerIndex, nullptr, 0, out)) return Note("Make it mine: no player");
    const std::uint64_t player[1] = {out[0] & 0xFFFFFFFFu};
    std::memset(out, 0, sizeof(out));
    if (!Native(native::kPlayerCharacterHash, player, 1, out)) return Note("Make it mine: no player character");
    const auto character = static_cast<std::uint32_t>(out[0]);
    if (character != kJason && character != kLucia) return Note("Make it mine: you're not playing Jason or Lucia");

    // Their inventory: the personal storage, the cars in it, the active one.
    const std::uintptr_t inventory = Inventory();
    std::vector<StoreItem> store;
    if (inventory == 0 || !ReadStore(inventory, store)) return Note("Make it mine: the character's inventory couldn't be read");
    std::uintptr_t storage = 0;
    for (const auto& s : store) {
        if (s.kind == kPersonalStorage) {
            storage = s.item;
            break;
        }
    }
    if (storage == 0) return Note("Make it mine: no personal storage");
    const StoreItem* active = nullptr;
    bool taken[kVehicleSlots] = {};
    for (const auto& s : store) {
        if (s.parent != storage || s.kind == 0) continue;
        const int n = SlotNumber(s.slot);
        if (n < 0) continue;
        taken[n] = true;
        std::uint32_t whose = 0;
        if (active == nullptr && ReadAt(s.item + kDataAt + 8, whose) && whose == character) active = &s;
    }

    // The car's record id: the decorator worldsmith keeps on it, or a new one.
    const std::uint64_t ask[3] = {refs.car[0], refs.car[1], kRecordDecor};
    std::uint32_t id = 0;
    std::memset(out, 0, sizeof(out));
    if (Native(native::kDecorExistOn, ask, 3, out) && (out[0] & 0xFF) != 0) {
        std::memset(out, 0, sizeof(out));
        if (Native(native::kDecorGetInt, ask, 3, out)) id = static_cast<std::uint32_t>(out[0]);
    }
    if (id == 0) {
        FILETIME now{};
        GetSystemTimeAsFileTime(&now);
        const std::uint64_t ticks = (static_cast<std::uint64_t>(now.dwHighDateTime) << 32) | now.dwLowDateTime;
        id = static_cast<std::uint32_t>(ticks / 10000000ull - 11644473600ull) | 1u;
        const std::uint64_t set[4] = {refs.car[0], refs.car[1], kRecordDecor, id};
        Native(native::kDecorSetInt, set, 4, nullptr);
    }

    Owning job;
    job.car[0] = refs.car[0];
    job.car[1] = refs.car[1];
    job.character = character;
    job.id = id;
    job.model = model;
    CarRecord mine;
    mine.parent = storage;
    mine.kind = Joaat("vehiclespec_" + model + "_base_spec_item");
    mine.active = 1;
    CarRecord parked;
    std::vector<const StoreItem*> drop;
    if (active != nullptr) {
        // The old active car goes to a free garage spot, with its parts and data.
        parked.kind = active->kind;
        if (ReadMemory(active->item + kDataAt, parked.data, sizeof(parked.data)) != sizeof(parked.data)) {
            return Note("Make it mine: the active car's record couldn't be read");
        }
        std::memcpy(&job.oldId, parked.data + 0xC, sizeof(job.oldId));
        if (job.oldId == id) {
            MakeMine(refs.car);
            return Note(("Make it mine: " + model + " is already your active car").c_str());
        }
        for (const auto& s : store) {
            if (s.parent == active->item) parked.parts.emplace_back(s.slot, s.kind);
        }
        // Garages: items of type "garage_<n>" (n from 1 to 9, how many cars
        // it takes); the property is the type of the garage's grandparent.
        // Their spots: 0 in a garage for one, 1 to n-1 in the others.
        struct Garage {
            std::uint32_t property = 0;
            int size = 0;
            std::uintptr_t item = 0;
        };
        std::vector<Garage> garages;
        for (const auto& s : store) {
            for (int n = 1; n <= 9; ++n) {
                if (s.kind != Joaat("garage_" + std::to_string(n))) continue;
                Garage g;
                g.item = s.item;
                g.size = n;
                const StoreItem* up = FindItem(store, s.parent);
                const StoreItem* top = up != nullptr ? FindItem(store, up->parent) : nullptr;
                g.property = top != nullptr ? top->kind : 0;
                garages.push_back(g);
            }
        }
        std::sort(garages.begin(), garages.end(), [](const Garage& a, const Garage& b) {
            return a.property != b.property ? a.property < b.property : a.size != b.size ? a.size < b.size : a.item < b.item;
        });
        const Garage* home = nullptr;
        int spot = -1;
        for (const auto& g : garages) {
            for (int at = g.size == 1 ? 0 : 1; at < g.size && home == nullptr; ++at) {
                bool used = false;
                for (const auto& s : store) used = used || (s.parent == g.item && SlotNumber(s.slot) == at);
                if (!used) {
                    home = &g;
                    spot = at;
                }
            }
            if (home != nullptr) break;
        }
        if (home == nullptr) return Note("Make it mine: your garage is full; free a spot for your current car first, then try again");
        parked.parent = home->item;
        parked.slot = VehicleSlot(spot);
        parked.data[0x1C] = 0x30;
        parked.data[0x1D] &= static_cast<std::uint8_t>(~8u);
        std::memcpy(parked.data + 0x20, &home->property, sizeof(home->property));
        parked.active = 0;
        mine.slot = active->slot;
        char where[96];
        std::snprintf(where, sizeof(where), "; the old one is parked at spot %d of garage 0x%x", spot, home->property);
        job.parked = where;
        Descendants(store, active->item, drop, 0);
    } else {
        int n = character == kJason ? 1 : 2;
        if (taken[n]) {
            n = -1;
            for (int i = 0; i < kVehicleSlots && n < 0; ++i) n = taken[i] ? -1 : i;
        }
        if (n < 0) return Note("Make it mine: the personal storage is full");
        mine.slot = VehicleSlot(n);
    }

    // Its trackers off, and the game's record of it (before anything changes).
    UntrackNow(refs.car, vehicle);
    const std::uint64_t make[3] = {refs.car[0], refs.car[1], 1};
    std::memset(out, 0, sizeof(out));
    if (!Native(native::kVehicleRecord, make, 3, out) || static_cast<std::uint32_t>(out[0]) == 0) {
        return Note("Make it mine: the game made no record of this car (50 in use?)");
    }
    job.record = static_cast<std::uint32_t>(out[0]);
    const std::uint32_t end = kRecordEnd;
    std::memcpy(mine.data + 0x8, &character, 4);
    std::memcpy(mine.data + 0xC, &id, 4);
    std::memcpy(mine.data + 0x18, &job.record, 4);
    mine.data[0x1C] = 0x30;
    mine.data[0x1D] = 8;
    std::memcpy(mine.data + 0x2C, &end, 4);
    mine.data[0x30] = 1;

    // The old record goes (its parts first); then the parked one and the new
    // one are made, over the next frames.
    for (const StoreItem* item : drop) {
        std::string why;
        if (!DropItem(inventory, item->item, item->kind, why)) return Note(("Make it mine: the old record: " + why).c_str());
    }
    if (active != nullptr) job.make.push_back(parked);
    job.make.push_back(mine);
    job.step = kOwnMake;
    job.next = GetTickCount64();
    own_ = std::move(job);
    owning_ = true;
}

void GameActions::StepOwn() {
    if (own_.step == kOwnOff) return;
    const ULONGLONG now = GetTickCount64();
    if (now < own_.next) return;
    const std::uintptr_t inventory = Inventory();
    std::vector<StoreItem> store;
    if (inventory == 0 || !ReadStore(inventory, store)) return StopOwn("the character's inventory went away");
    const CarRecord& r = own_.make[own_.at];
    const bool parking = own_.at + 1 < own_.make.size();
    std::string why;
    switch (own_.step) {
        case kOwnMake:
            own_.before.clear();
            for (const auto& s : store) own_.before.push_back(s.item);
            std::sort(own_.before.begin(), own_.before.end());
            if (!MakeItem(inventory, r.kind, r.parent, r.slot, why)) {
                return StopOwn(parking ? why + " (the old car's record is gone)" : why);
            }
            own_.step = kOwnWait;
            own_.tries = 0;
            own_.next = now + 100;
            return;
        case kOwnWait:
            for (const auto& s : store) {
                if (s.parent == r.parent && s.slot == r.slot &&
                    !std::binary_search(own_.before.begin(), own_.before.end(), s.item)) {
                    own_.made = s.item;
                    own_.step = kOwnSettle;
                    own_.next = now + 500;
                    return;
                }
            }
            if (++own_.tries >= 30) {
                return StopOwn(parking ? "the parked car's item did not appear (the old car's record is gone)"
                                       : "the car's item did not appear");
            }
            own_.next = now + 100;
            return;
        case kOwnSettle: {
            const StoreItem* made = FindItem(store, own_.made);
            if (made == nullptr || made->parent != r.parent) return StopOwn("the car's item went away");
            for (const auto& part : r.parts) {
                bool has = false;
                for (const auto& s : store) has = has || (s.parent == own_.made && s.slot == part.first);
                if (!has) MakeItem(inventory, part.second, own_.made, part.first, why);
            }
            std::memcpy(reinterpret_cast<void*>(own_.made + kDataAt), r.data, sizeof(r.data));
            *reinterpret_cast<volatile std::uint8_t*>(own_.made + kActiveAt) = r.active;
            own_.made = 0;
            if (++own_.at < own_.make.size()) {
                own_.step = kOwnMake;
                own_.next = now;
                return;
            }
            return FinishOwn();
        }
        default:
            return StopOwn("lost its place");
    }
}

void GameActions::FinishOwn() {
    const std::uint64_t car[2] = {own_.car[0], own_.car[1]};
    const std::uint64_t mark[4] = {car[0], car[1], kPlayersDecor, 1};
    Native(native::kDecorSetBool, mark, 4, nullptr);
    const std::uint64_t who = own_.character == kJason ? kJasonCars : kLuciaCars;
    const std::uint64_t give[3] = {who, car[0], car[1]};
    Native(native::kCharacterVehicle, give, 3, nullptr);
    for (std::uint64_t state : {9u, 7u, 8u}) {
        const std::uint64_t args[2] = {who, state};
        Native(native::kCharacterVehicleState, args, 2, nullptr);
    }
    const std::uint64_t on[2] = {who, 1};
    Native(native::kCharacterVehicleOn, on, 2, nullptr);
    MakeMine(car);
    // The old car's copy in the street goes: the garage has it now.
    int sent = 0;
    if (own_.oldId != 0) {
        Refs refs;
        std::array<Around, 64> around{};
        const int n = LookAround(refs, true, 1000.0f, around.data(), static_cast<int>(around.size()));
        for (int i = 0; i < n; ++i) {
            const std::uint64_t* ref = around[i].ref;
            if (ref[0] == car[0] && ref[1] == car[1]) continue;
            std::uint64_t out[4] = {};
            const std::uint64_t ask[3] = {ref[0], ref[1], kRecordDecor};
            if (!Native(native::kDecorExistOn, ask, 3, out) || (out[0] & 0xFF) == 0) continue;
            std::memset(out, 0, sizeof(out));
            if (!Native(native::kDecorGetInt, ask, 3, out) || static_cast<std::uint32_t>(out[0]) != own_.oldId) continue;
            if (DeleteVehicleRef(ref)) ++sent;
        }
    }
    char line[320];
    std::snprintf(line, sizeof(line), "Make it mine: %s is your active car (record 0x%x, %d old car(s) sent away)%s",
                  own_.model.c_str(), own_.record, sent, own_.parked.c_str());
    Note(line);
    own_ = Owning{};
    owning_ = false;
}

void GameActions::StopOwn(const std::string& why) {
    Note(("Make it mine: " + why).c_str());
    own_ = Owning{};
    owning_ = false;
}

// ---------- People (run in a script thread) ----------

void GameActions::AskScript(int what, std::uint64_t model, std::uint32_t weapon) {
    if (!CanSpawnPeople()) return;
    Request r;
    r.kind = Kind::Person;
    r.number = what;
    r.value = model;
    std::memcpy(&r.place[0], &weapon, sizeof(weapon));
    AcquireSRWLockExclusive(&lock_);
    if (scriptQueue_.size() < 8) scriptQueue_.push_back(r);
    scriptAsked_ = static_cast<int>(scriptQueue_.size());
    ReleaseSRWLockExclusive(&lock_);
}

void GameActions::SpawnPerson(bool likeNearest) { AskScript(likeNearest ? kMakeLikeNearest : kMakeLikeYou, 0); }

void GameActions::SpawnGuard(std::uint64_t model, std::uint32_t weapon) {
    if (model == 0) return;
    if (guardCount_.load() >= kMostGuards) {
        Note("Bodyguards: you have the most there can be", kMostGuards);
        return;
    }
    AskScript(kMakeGuard, model, weapon);
}

void GameActions::ScriptWork() {
    if (taskHeld_.load()) StepTask();
    if (leavingCount_.load() != 0) TakeLeaving();
    if (smokesAsked_.load() != 0) SmokeWork();
    if (cameraJob_.load() != kCameraIdle) CameraWork();
    if (modelJob_.load() != kModelIdle) ModelWork();
    if (scriptAsked_.load() == 0) return;
    std::vector<Request> asked;
    AcquireSRWLockExclusive(&lock_);
    asked.swap(scriptQueue_);
    scriptAsked_ = 0;
    ReleaseSRWLockExclusive(&lock_);
    if (!toldScript_) {
        toldScript_ = true;
        std::uint64_t id[4] = {};
        Native(native::kGetIdOfThisThread, nullptr, 0, id);
        Note("Script hook: ViceX's work ran inside the game's script thread", static_cast<long long>(id[0] & 0xFFFFFFFFu));
    }
    std::vector<Request> again;
    for (const auto& r : asked) {
        if (r.kind == Kind::Body) {
            DoBody();
            continue;
        }
        if (r.kind != Kind::Person) continue;
        std::uint32_t weapon = 0;
        std::memcpy(&weapon, &r.place[0], sizeof(weapon));
        if (DoPerson(r.number, r.value, weapon)) continue;
        // This thread's program has no task type for it: another script thread may.
        Request next = r;
        if (++next.tries < 16) {
            again.push_back(next);
        } else {
            Note(r.number == kMakeGuard    ? "Bodyguard: no script thread of the game could make people"
                 : r.number == kMakeObject || r.number == kMakeScene ? "Object: the game couldn't make one now"
                 : r.number == kMakePlay || r.number == kMakeModel ? "Person: nobody came, try again somewhere else"
                                           : "Spawn person: no script thread of the game could make people");
        }
    }
    if (!again.empty()) {
        AcquireSRWLockExclusive(&lock_);
        for (const auto& r : again) {
            if (scriptQueue_.size() < 8) scriptQueue_.push_back(r);
        }
        scriptAsked_ = static_cast<int>(scriptQueue_.size());
        ReleaseSRWLockExclusive(&lock_);
    }
}

std::vector<std::uintptr_t> GameActions::PeopleOf(std::uint64_t key) {
    Refs refs;
    std::array<Around, 64> around{};
    const int n = LookAround(refs, false, 15.0f, around.data(), static_cast<int>(around.size()));
    std::vector<std::uintptr_t> out;
    for (int i = 0; i < n; ++i) {
        if (ModelOf(around[i].ref) == key) out.push_back(around[i].entity);
    }
    return out;
}

bool GameActions::DoPerson(int what, std::uint64_t model, std::uint32_t weapon) {
    if (!CanSpawnPeople()) return true;
    const bool likeNearest = what == kMakeLikeNearest, guard = what == kMakeGuard, object = what == kMakeObject || what == kMakeScene;
    if (what >= kMakePlay) {
        // A model asked by name: only one the game has (IS_MODEL_VALID, IS_MODEL_A_PED).
        constexpr std::uint64_t kModelValid = 0xF848F103C6D37271, kModelIsPerson = 0x292E82253C0F6216;
        const std::uint64_t ask[1] = {model};
        std::uint64_t out[4] = {1};
        const auto no = [&](std::uint64_t hash) { return Native(hash, ask, 1, out) && (out[0] & 0xFF) == 0; };
        if (model == 0 || no(kModelValid) || (!object && no(kModelIsPerson))) {
            return Note(object ? "Object: the game has none by that name" : "Person: the game has nobody by that name"), true;
        }
    }
    Refs refs;
    if (!PlayerRef(refs)) return Note(guard ? "Bodyguard: no player" : "Spawn person: no player"), true;
    if (personWatch_.load()) {
        return Note(guard ? "Bodyguard: wait for the last one to appear" : "Spawn person: wait for the last one to appear"), true;
    }
    std::uint64_t key = model;
    if (key == 0 && likeNearest) {
        std::array<Around, 32> around{};
        const int n = LookAround(refs, false, 80.0f, around.data(), static_cast<int>(around.size()));
        float best = 1e9f;
        for (int i = 0; i < n; ++i) {
            if (around[i].distance >= best) continue;
            if (const std::uint64_t found = ModelOf(around[i].ref)) {
                best = around[i].distance;
                key = found;
            }
        }
        if (key == 0) return Note("Spawn person: nobody near you to copy"), true;
    } else if (key == 0 && (key = ModelOf(refs.me)) == 0) {
        return Note("Spawn person: your model couldn't be read"), true;
    }
    // Three metres in front of the player, facing them.
    const std::uint64_t ahead[4] = {refs.me[0], refs.me[1], PackXy(0.0f, 3.0f), FloatBits(0.0f)};
    std::uint64_t at[4] = {};
    if (!Native(native::kGetOffsetInWorldCoords, ahead, 4, at)) return Note("Spawn person: no place in front of you"), true;
    if (float to[3] = {}; what == kMakeScene) {
        if (!ScenePlace(to)) return true;
        at[0] = PackXy(to[0], to[1]);
        at[1] = FloatBits(to[2]);
    }
    std::uint64_t heading[4] = {};
    float facing = angle::kHalfTurn;
    if (Native(native::kGetEntityHeading, refs.me, 2, heading)) facing = angle::Heading(AsFloat(heading[0]) + angle::kHalfTurn);
    std::vector<std::uintptr_t> before = PeopleOf(key);
    // The calling program's token for the person task's type (GameDirect.h).
    const std::uintptr_t program = ScriptProgram();
    const std::uint32_t token =
        program != 0 ? direct::TaskToken(program, object ? direct::kObjectTaskType : direct::kPedTaskType, ReadGame) : 0;
    if (token == 0) return false;
    std::uint64_t args[14] = {};
    std::uint64_t task[4] = {};
    if (object) {
        // Model, place (two slots), 0, true, five zeroes, the token (the cells ViceHook documents).
        const std::uint64_t cells[11] = {key, at[0], at[1] & 0xFFFFFFFFu, 0, 1, 0, 0, 0, 0, 0, token};
        if (!Native(native::kCreateObjectAsync, cells, 11, task)) return Note("Object: the game couldn't make one now"), true;
    } else {
        direct::PedTaskCells(key, at[0], static_cast<std::uint32_t>(at[1]), facing, token, args);
        if (!Native(native::kCreatePedAsync, args, 14, task)) return Note("Spawn person: the game's ped native isn't there"), true;
    }
    // By name: in a list, a field added in the middle once made every bodyguard a passer-by (D-019).
    PersonWatch watch;
    watch.key = key;
    watch.task = task[0];
    watch.before = std::move(before);
    watch.next = frames_.load() + 30;
    watch.until = GetTickCount64() + 15000;
    watch.what = what;
    watch.guard = guard;
    watch.weapon = weapon;
    // Held at once: a task nobody holds is reclaimed within a frame.
    if (task[0] < 0x10000 || !PinTask(watch.holder, static_cast<std::uintptr_t>(task[0]))) {
        NoteHex(guard ? "Bodyguard: the game gave no task ViceX could hold (model, task)"
                      : "Spawn person: the game gave no task ViceX could hold (model, task)",
                key, task[0]);
        return true;
    }
    watch.thread = ThisScriptThread();
    watch.held = true;
    person_ = std::move(watch);
    personWatch_ = true;
    taskHeld_ = true;
    NoteHex(guard ? "Bodyguard: asked the game (model, task, token, thread)" : "Spawn person: asked the game (model, task, token, thread)",
            key, task[0], token, person_.thread);
    return true;
}

void GameActions::StepPerson(unsigned long long frame) {
    if (!personWatch_.load() || frame < person_.next) return;
    person_.next = frame + 30;
    if (person_.held) {
        // Still the script thread's (StepTask). If that thread stopped coming
        // by, the task stays held for good: letting a running task go breaks
        // the game's heap. Only the watch ends.
        if (GetTickCount64() > person_.until + 10000) {
            NoteHex(person_.guard ? "Bodyguard: the game's task never finished; it stays held (model, task)"
                                  : "Spawn person: the game's task never finished; it stays held (model, task)",
                    person_.key, person_.task);
            taskHeld_ = false;
            personWatch_ = false;
        }
        return;
    }
    if (person_.made && person_.what == kMakeScene) {
        personWatch_ = false;
        return SceneObjectMade(person_.ref);
    }
    if (person_.made && (person_.what == kMakeObject || person_.what == kMakePlay)) {
        // Known by the task's reference: an object to move, or someone to play as.
        personWatch_ = false;
        if (person_.what == kMakeObject) {
            object_[0] = person_.ref[0];
            object_[1] = person_.ref[1];
            RememberObject(object_, false);
            return Note("Object: made, and picked to move");
        }
        return AskBody(person_.ref, true);
    }
    std::uintptr_t fresh = 0;
    if (person_.made) {
        // Who the task made, by its reference.
        Refs refs;
        std::array<Around, 64> around{};
        const int n = LookAround(refs, false, 30.0f, around.data(), static_cast<int>(around.size()));
        for (int i = 0; i < n && fresh == 0; ++i) {
            if (around[i].ref[0] == person_.ref[0] && around[i].ref[1] == person_.ref[1]) {
                fresh = around[i].entity;
                Note(person_.guard ? "Bodyguard: found by the task's reference, metres away"
                                   : "Spawn person: found by the task's reference, metres away",
                     static_cast<long long>(around[i].distance));
            }
        }
    }
    if (fresh == 0) {
        for (std::uintptr_t ped : PeopleOf(person_.key)) {
            if (std::find(person_.before.begin(), person_.before.end(), ped) == person_.before.end()) {
                fresh = ped;  // nearest first
                float at[3] = {}, here[3] = {};
                const std::uintptr_t me = Ped();
                if (me != 0 && direct::EntityPosition(ped, at) && direct::EntityPosition(me, here)) {
                    Note(person_.guard ? "Bodyguard: found by model, metres away" : "Spawn person: found by model, metres away",
                         static_cast<long long>(std::hypot(at[0] - here[0], at[1] - here[1])),
                         static_cast<long long>(at[2] - here[2]));
                }
                break;
            }
        }
    }
    if (fresh != 0) {
        personWatch_ = false;
        if (person_.guard) {
            MakeGuard(fresh, person_.weapon);
        } else {
            Note("Spawn person: someone of that model appeared in front of you", 1);
        }
    } else if (GetTickCount64() > person_.until) {
        NoteHex(person_.guard ? "Bodyguard: nobody appeared within 15 s (model, task)"
                              : "Spawn person: nobody appeared within 15 s (model, task)",
                person_.key, person_.task);
        if (person_.guard) Note("Bodyguard: nobody came, try again somewhere else");
        personWatch_ = false;
    }
}

void GameActions::StepWatch(unsigned long long frame) {
    if (!Recent(watchAt_) || frame < nextWatch_) return;
    nextWatch_ = frame + 2;
    Refs refs;
    std::vector<Seen> seen;
    const float range = watchRange_.load();
    const int what = watchWhat_.load();
    PartnerRef(refs);
    Around found[48];
    for (int kind = 0; kind < 2; ++kind) {
        const bool vehicles = kind == 1;
        if ((what & (vehicles ? 2 : 1)) == 0) continue;
        const int n = LookAround(refs, vehicles, range, found, 48);
        for (int i = 0; i < n; ++i) {
            const Around& a = found[i];
            Seen s;
            s.vehicle = vehicles;
            s.entity = a.entity;
            std::memcpy(s.world, a.at, sizeof(s.world));
            s.distance = a.distance;
            // A person's position is their hips; a vehicle's its middle. The
            // screen place is worked out again from the camera when the ESP
            // takes it (TakeSeen); the game's own projection is the fallback.
            const float top = vehicles ? 1.3f : 0.85f, bottom = vehicles ? 0.7f : 1.0f;
            s.onScreen = Project(a.at[0], a.at[1], a.at[2] + top, s.head) && Project(a.at[0], a.at[1], a.at[2] - bottom, s.foot);
            std::uint64_t health[4] = {}, most[4] = {};
            const std::uint64_t mostArgs[3] = {a.ref[0], a.ref[1], 0};
            if (Native(native::kGetEntityHealth, a.ref, 2, health) && Native(native::kGetEntityMaxHealth, mostArgs, 3, most)) {
                const float h = AsNumber(health[0]), m = AsNumber(most[0]);
                if (h >= 0.0f && m > 0.0f) s.health = std::clamp(h / m, 0.0f, 1.0f);
            }
            std::uint64_t answer[4] = {};
            if (vehicles) {
                s.model = ModelOf(a.ref);
                s.dead = Native(native::kIsEntityDead, a.ref, 2, answer) && (answer[0] & 0xFF) != 0;
            } else {
                s.partner = refs.partner[0] != 0 && a.ref[1] == refs.partner[1];
                if (Native(native::kGetPedRelationshipGroupHash, a.ref, 2, answer)) {
                    s.police = static_cast<std::uint32_t>(answer[0]) == kCopGroup;
                }
                const std::uint64_t fight[4] = {a.ref[0], a.ref[1], refs.me[0], refs.me[1]};
                s.hostile = Native(native::kIsPedInCombat, fight, 4, answer) && (answer[0] & 0xFF) != 0;
                const std::uint64_t dying[3] = {a.ref[0], a.ref[1], 1};
                s.dead = Native(native::kIsPedDeadOrDying, dying, 3, answer) && (answer[0] & 0xFF) != 0;
            }
            seen.push_back(s);
        }
    }
    AcquireSRWLockExclusive(&lock_);
    seen_.swap(seen);
    ReleaseSRWLockExclusive(&lock_);
}

void GameActions::StepForcefield(unsigned long long frame) {
    if (!Recent(forceAt_) || frame < nextForce_) return;
    nextForce_ = frame + 3;
    Refs refs;
    const float radius = forceRadius_.load(), strength = forceStrength_.load();
    Around found[48];
    for (int kind = 0; kind < 2; ++kind) {
        const int n = LookAround(refs, kind == 1, radius, found, 48);
        if (kind == 0) {
            CarRef(refs);
            PartnerRef(refs);
        }
        const float me[3] = {AsFloat(refs.pos[0]), AsFloat(refs.pos[0], 1), AsFloat(refs.pos[1])};
        for (int i = 0; i < n; ++i) {
            const std::uint64_t* e = found[i].ref;
            if ((refs.car[0] != 0 && e[1] == refs.car[1]) || (refs.partner[0] != 0 && e[1] == refs.partner[1])) continue;
            float dx = found[i].at[0] - me[0], dy = found[i].at[1] - me[1];
            const float d = std::sqrt(dx * dx + dy * dy);
            dx = d > 0.1f ? dx / d : 1.0f;
            dy = d > 0.1f ? dy / d : 0.0f;
            const std::uint64_t args[4] = {e[0], e[1], PackXy(dx * strength, dy * strength), FloatBits(strength * 0.3f)};
            Native(native::kSetEntityVelocity, args, 4, nullptr);
        }
    }
}

bool GameActions::AimPoint(Refs& refs, float hit[3]) {
    // From the camera, the way it looks, to whatever is there first.
    std::uint64_t cam[4] = {}, rot[4] = {};
    const std::uint64_t order[1] = {2};
    if (!Native(native::kGetGameplayCamCoord, nullptr, 0, cam) || !Native(native::kGetGameplayCamRot, order, 1, rot)) {
        return false;
    }
    const float from[3] = {AsFloat(cam[0]), AsFloat(cam[0], 1), AsFloat(cam[1])};
    if (!Sane(from)) return false;
    float dir[3];
    angle::Direction(AsFloat(rot[0]), AsFloat(rot[1]), dir);
    constexpr float kReach = 1000.0f;
    const float to[3] = {from[0] + dir[0] * kReach, from[1] + dir[1] * kReach, from[2] + dir[2] * kReach};
    // Everything (-1), the player left out, 7 as the game's scripts pass.
    const std::uint64_t probe[8] = {PackXy(from[0], from[1]), FloatBits(from[2]), PackXy(to[0], to[1]), FloatBits(to[2]),
                                    0xFFFFFFFFu, refs.me[0], refs.me[1], 7};
    std::uint64_t handle[4] = {};
    if (!Native(native::kStartShapeTestNow, probe, 8, handle)) return false;
    alignas(16) std::uint64_t hitFlag[4] = {}, end[4] = {}, normal[4] = {}, entity[4] = {};
    const std::uint64_t ask[6] = {handle[0], reinterpret_cast<std::uint64_t>(hitFlag), reinterpret_cast<std::uint64_t>(end),
                                  reinterpret_cast<std::uint64_t>(normal), reinterpret_cast<std::uint64_t>(entity), 0};
    std::uint64_t status[4] = {};
    if (!Native(native::kGetShapeTestResult, ask, 6, status)) return false;
    if ((hitFlag[0] & 0xFF) == 0) return false;
    float floats[8] = {};
    std::memcpy(floats, end, sizeof(floats));
    if (PointOnRay(from, dir, kReach, floats, hit)) return true;
    if (!toldShot_) {
        toldShot_ = true;
        NoteHex("Shots: where the shot hit didn't check out (end, status)", end[0], end[1], end[2], status[0]);
    }
    return false;
}

bool GameActions::ThrowsIt(const std::uint64_t* me) {
    if (!HasNative(native::kGetCurrentPedWeapon) || !HasNative(native::kGetWeaponGroup)) return false;
    static const std::uint32_t kThrown = Joaat("GROUP_THROWN");
    alignas(16) std::uint64_t weapon[2] = {};
    const std::uint64_t ask[5] = {me[0], me[1], reinterpret_cast<std::uint64_t>(weapon), 0, 1};
    if (!Native(native::kGetCurrentPedWeapon, ask, 5, nullptr) || weapon[0] == 0) return false;
    std::uint64_t group[4] = {};
    return Native(native::kGetWeaponGroup, weapon, 1, group) && static_cast<std::uint32_t>(group[0]) == kThrown;
}

void GameActions::StepShots(unsigned long long frame) {
    const bool explode = Recent(shotAt_[kShotExplode]), fire = Recent(shotAt_[kShotFire]),
               teleport = Recent(shotAt_[kShotTeleport]);
    const bool toys = ToyAsked(Toy::Telekinesis) || ToyAsked(Toy::FreezeGun) || ToyAsked(Toy::GravityGun) ||
                      ToyAsked(Toy::KnockoutGun) || ToyAsked(Toy::VehicleGun);
    const bool aim = Recent(aimAt_);
    if ((!explode && !fire && !teleport && !toys && !aim) || (frame < nextShot_ && (!aim || frame < nextAim_))) return;
    Refs refs;
    if (!PlayerRef(refs)) return;
    // A shot: IS_PED_SHOOTING, or the time of the weapon in hand's last shot moving.
    std::uint64_t shooting[4] = {};
    const bool byNative = Native(native::kIsPedShooting, refs.me, 2, shooting) && (shooting[0] & 0xFF) != 0;
    const bool byTiming = ShotByTiming();
    if (!byTiming && (!byNative || shotClock_.Tells())) return;
    if (ThrowsIt(refs.me)) return;
    if (aim && frame >= nextAim_) {
        nextAim_ = frame + 3;
        AimAssist(refs);
    }
    if (frame < nextShot_ || (!explode && !fire && !teleport && !toys)) return;
    // One effect every few updates, however fast the weapon fires.
    nextShot_ = frame + 4;
    if (toys) GunShot(refs, frame);
    if (!explode && !fire && !teleport) return;
    float hit[3] = {};
    if (!AimPoint(refs, hit) && !AimedAtEntity(hit)) return;
    if (explode) Explode(hit, explosionType_.load());
    if (fire) Explode(hit, fireType_.load());
    if (teleport) Place(CarRef(refs) ? refs.car : refs.me, PackXy(hit[0], hit[1]), FloatBits(hit[2] + 0.5f), false);
}

void GameActions::StepVitals(unsigned long long frame, bool always) {
    const bool fill = Recent(vitalsAt_) && frame >= nextVitals_;
    const bool read = (always || Recent(vitalsWatchAt_)) && frame >= nextVitalsRead_;
    if (!fill && !read) return;
    if (fill) nextVitals_ = frame + 15;
    if (read) nextVitalsRead_ = frame + 15;
    DoVitals(fill, read);
}

void GameActions::StepHorn() {
    if (!Recent(hornAt_)) return;
    Refs refs;
    if (!CarRef(refs)) return;
    const std::uint64_t ask[2] = {0, kHornControl};
    std::uint64_t pressed[4] = {};
    if (!Native(native::kIsControlPressed, ask, 2, pressed) || (pressed[0] & 0xFF) == 0) return;
    std::uint64_t speed[4] = {};
    if (!Native(native::kGetEntitySpeed, refs.car, 2, speed)) return;
    const float now = AsFloat(speed[0]);
    if (!std::isfinite(now) || now < 0.0f) return;
    // About 18 m/s more each second the horn is held, up to 90 m/s.
    const std::uint64_t set[4] = {refs.car[0], refs.car[1], FloatBits(std::min(now + 0.6f, 90.0f)), 0};
    Native(native::kSetVehicleForwardSpeed, set, 4, nullptr);
}

// Grip, Kerosene's way (its Vehicle > Performance > Grip, MIT; method only): no
// native sets a car's grip in this build, so the car is pushed down onto the
// road, (grip - 1) g at 25 m/s and up, growing as the square of the speed
// below it, from 3 m/s. Not in the air or in water, nor on its side. Four
// natives a frame, only while Grip is on and the player is in a vehicle.
void GameActions::StepGrip() {
    const float grip = std::clamp(grip_.load(), 1.0f, 5.0f);
    const unsigned long long now = GetTickCount64();
    const unsigned long long last = gripAt_;
    gripAt_ = 0;
    if (grip <= 1.01f) return;
    Refs refs;
    if (!CarRef(refs)) return;
    std::uint64_t value[4] = {};
    if (!Native(native::kGetEntitySpeed, refs.car, 2, value)) return;
    const float speed = AsFloat(value[0]);
    if (!std::isfinite(speed) || speed < 3.0f) return;
    if (Native(native::kIsEntityInAir, refs.car, 2, value) && (value[0] & 0xFF) != 0) return;
    constexpr std::uint64_t kUpright = 0xAE9F3C41A9C67419;  // GET_ENTITY_UPRIGHT_VALUE(entity) -> 1 upright
    if (Native(kUpright, refs.car, 2, value)) {
        const float upright = AsFloat(value[0]);
        if (std::isfinite(upright) && upright < 0.6f) return;
    }
    gripAt_ = now;
    if (last == 0 || now - last > 250) return;  // the first frame, or after a pause: no step to scale by
    const float k = std::min(1.0f, speed / 25.0f);
    const float dt = std::min(0.1f, static_cast<float>(now - last) / 1000.0f);
    const float push = (grip - 1.0f) * 9.81f * k * k * dt;
    // APPLY_FORCE_TO_ENTITY_CENTER_OF_MASS(entity, type, force, 4 flags): the flags as Kerosene passes them.
    constexpr std::uint64_t kForceCentre = 0xACCB24C8CE258313;
    const std::uint64_t args[9] = {refs.car[0], refs.car[1], 1, PackXy(0.0f, 0.0f), FloatBits(-push), 0, 1, 1, 0};
    Native(kForceCentre, args, 9, nullptr);
}

// The waypoint where the camera sees it: its place on the map (at the
// player's height when the map gives none), how far along the ground, and
// the game's own world-to-screen. Every third update, only while asked.
// Something away: made a mission's entity first (the only kind the natives
// delete), DELETE_VEHICLE or DELETE_PED, then DELETE_ENTITY if that one isn't
// there. The first of them gives it to the script that calls, and faults
// where there's none (D-011), so it's done in one of the game's script
// threads when ViceX has a way there.
bool GameActions::TakeAway(const std::uint64_t* ref, int what) {
    constexpr std::uint64_t kDeleteEntity = 0x42E65B68B32C7387;  // DELETE_ENTITY(Entity*)
    constexpr std::uint64_t kDeletePed = 0x066C9A3A33F10EBF;     // DELETE_PED(Ped*)
    const std::uint64_t own[4] = {ref[0], ref[1], 1, 1};
    Native(native::kSetEntityAsMissionEntity, own, 4, nullptr);
    alignas(16) std::uint64_t gone[2] = {ref[0], ref[1]};
    const std::uint64_t at[1] = {reinterpret_cast<std::uint64_t>(gone)};
    const std::uint64_t first = what == kAwayPerson ? kDeletePed : what == kAwayVehicle ? native::kDeleteVehicle : kDeleteEntity;
    if (HasNative(first) && Native(first, at, 1, nullptr)) return true;
    if (first == kDeleteEntity) return false;
    gone[0] = ref[0];
    gone[1] = ref[1];
    return HasNative(kDeleteEntity) && Native(kDeleteEntity, at, 1, nullptr);
}

bool GameActions::LeaveToScript(const std::uint64_t* ref, int what) {
    if (!CanRunScripts()) return false;
    constexpr std::size_t kMostWaiting = 256;  // more than one sweep's
    AcquireSRWLockExclusive(&lock_);
    const bool room = leaving_.size() < kMostWaiting;
    if (room) leaving_.push_back({{ref[0], ref[1]}, what});
    leavingCount_ = static_cast<int>(leaving_.size());
    ReleaseSRWLockExclusive(&lock_);
    return room;
}

bool GameActions::Away(const std::uint64_t* ref, int what) {
    if (ref[0] == 0 && ref[1] == 0) return false;
    return LeaveToScript(ref, what) || TakeAway(ref, what);
}

void GameActions::KeepHere(const std::uint64_t* ref) {
    if (ref[0] != 0 || ref[1] != 0) LeaveToScript(ref, kKeepHere);
}

// One at a time out of the list first: a fault ends this turn, and the next one goes on with the rest.
void GameActions::TakeLeaving() {
    int kept = 0;
    for (;;) {
        Leaving next;
        AcquireSRWLockExclusive(&lock_);
        const bool any = !leaving_.empty();
        if (any) {
            next = leaving_.front();
            leaving_.erase(leaving_.begin());
        }
        leavingCount_ = static_cast<int>(leaving_.size());
        ReleaseSRWLockExclusive(&lock_);
        if (!any) break;
        if (!Exists(next.ref.data())) continue;
        if (next.what == kKeepHere) {
            const std::uint64_t own[4] = {next.ref[0], next.ref[1], 1, 1};
            Native(native::kSetEntityAsMissionEntity, own, 4, nullptr);
            continue;
        }
        if (!TakeAway(next.ref.data(), next.what)) ++kept;
    }
    if (kept > 0) Note("Delete: the game didn't take these away", kept);
}

bool GameActions::DeleteVehicleRef(const std::uint64_t* ref) { return Away(ref, kAwayVehicle); }

void GameActions::StepSpawned(unsigned long long frame) {
    if (Recent(headingAt_) && frame % 10 == 0) {
        Refs refs;
        std::uint64_t out[4] = {};
        if (PlayerRef(refs)) {
            const std::uint64_t args[2] = {refs.me[0], refs.me[1]};
            if (Native(native::kGetEntityHeading, args, 2, out)) {
                const float h = AsFloat(out[0]);
                heading_ = std::isfinite(h) ? angle::ToDegrees(angle::Heading(h)) : -1.0f;
            }
        }
    }
    const auto forget = [&](const std::uint64_t* ref) {
        const std::array<std::uint64_t, 2> gone{ref[0], ref[1]};
        spawnedAll_.erase(std::remove(spawnedAll_.begin(), spawnedAll_.end(), gone), spawnedAll_.end());
        if (spawned_[0] == gone[0] && spawned_[1] == gone[1]) spawned_[0] = spawned_[1] = 0;
    };
    if (deleteMineAsk_.exchange(false)) {
        Refs refs;
        if (CarRef(refs) && Away(refs.car, kAwayEntity)) forget(refs.car);
    }
    if (deleteLastAsk_.exchange(false) && spawned_[0] != 0) {
        const std::uint64_t last[2] = {spawned_[0], spawned_[1]};
        if (Away(last, kAwayEntity)) forget(last);
    }
    if (!deleteSpawnedAsk_.exchange(false)) return;
    Refs refs;
    CarRef(refs);
    int gone = 0;
    std::vector<std::array<std::uint64_t, 2>> kept;
    for (const auto& r : spawnedAll_) {
        if (refs.car[0] == r[0] && refs.car[1] == r[1]) {
            kept.push_back(r);
            continue;
        }
        if (DeleteVehicleRef(r.data())) ++gone;
    }
    spawnedAll_ = kept;
    if (std::none_of(kept.begin(), kept.end(), [&](const auto& r) { return r[0] == spawned_[0] && r[1] == spawned_[1]; })) {
        spawned_[0] = spawned_[1] = 0;
    }
    Note("Delete all spawned: vehicles taken away", gone);
    Note(gone > 0 ? "Delete all spawned: done" : "Delete all spawned: none left");
}

void GameActions::StepMark(unsigned long long frame) {
    if (!Recent(markAt_)) {
        markSet_ = false;
        return;
    }
    if (frame < nextMark_) return;
    nextMark_ = frame + 3;
    std::uint64_t active[4] = {}, spot[4] = {};
    if (!Native(native::kIsWaypointActive, nullptr, 0, active) || (active[0] & 0xFF) == 0 ||
        !Native(native::kGetWaypointCoords, nullptr, 0, spot)) {
        markSet_ = false;
        return;
    }
    Refs refs;
    if (!PlayerRef(refs) || !PositionOf(refs)) return;
    const float px = AsFloat(refs.pos[0]), py = AsFloat(refs.pos[0], 1), pz = AsFloat(refs.pos[1]);
    const float wx = AsFloat(spot[0]), wy = AsFloat(spot[0], 1);
    float wz = AsFloat(spot[1]);
    if (!std::isfinite(wx) || !std::isfinite(wy) || !std::isfinite(px) || !std::isfinite(py)) return;
    if (!std::isfinite(wz) || std::fabs(wz) < 0.01f || wz < -100.0f || wz > 2000.0f) wz = pz;
    markDistance_ = std::hypot(wx - px, wy - py);
    float screen[2] = {};
    const bool shown = Project(wx, wy, wz + 2.0f, screen) && screen[0] >= 0.0f && screen[0] <= 1.0f &&
                       screen[1] >= 0.0f && screen[1] <= 1.0f;
    markShown_ = shown;
    if (shown) {
        markX_ = screen[0];
        markY_ = screen[1];
    }
    markSet_ = true;
}

void GameActions::StepArrest(unsigned long long frame) {
    if (!Recent(arrestAt_) || frame < nextArrest_) return;
    nextArrest_ = frame + 5;
    Refs refs;
    if (!PlayerRef(refs)) return;
    std::uint64_t arrested[4] = {};
    if (!Native(native::kIsPedBeingArrested, refs.me, 2, arrested) || static_cast<std::uint32_t>(arrested[0]) == 0) return;
    Native(native::kResetPlayerArrestState, refs.me, 2, nullptr);
    const std::uint64_t clear[4] = {refs.me[0], refs.me[1], 0, 0};
    Native(native::kClearPedTasks, clear, 4, nullptr);
    Native(native::kClearPlayerWantedLevel, refs.me, 2, nullptr);
    Note("Never busted: an arrest was stopped");
}

void GameActions::StepAirJump() {
    if (!Recent(airJumpAt_)) {
        jumpHeld_ = false;
        return;
    }
    const std::uint64_t ask[2] = {0, kJumpControl};
    std::uint64_t pressed[4] = {};
    const bool down = Native(native::kIsControlPressed, ask, 2, pressed) && (pressed[0] & 0xFF) != 0;
    const bool pushed = down && !jumpHeld_;
    jumpHeld_ = down;
    if (!pushed) return;
    Refs refs;
    if (!PlayerRef(refs) || CarRef(refs)) return;
    // In the air only: the first jump is the game's own.
    std::uint64_t answer[4] = {};
    const bool inAir = (Native(native::kIsEntityInAir, refs.me, 2, answer) && (answer[0] & 0xFF) != 0) ||
                       (Native(native::kIsPedFalling, refs.me, 2, answer) && (answer[0] & 0xFF) != 0) ||
                       (Native(native::kIsPedJumping, refs.me, 2, answer) && (answer[0] & 0xFF) != 0);
    if (inAir) DoLaunch(refs, 9.0f, 3.0f);
}

std::uintptr_t GameActions::Ped() const {
    const std::uintptr_t global = At(Site::PlayerPed);
    if (global == 0) return 0;
    const std::uintptr_t ped = *reinterpret_cast<const std::uintptr_t*>(global);
    return ped > 0x10000 ? ped : 0;
}

bool GameActions::Native(std::uint64_t hash, const std::uint64_t* args, int count, std::uint64_t* out4) {
    auto it = std::lower_bound(natives_.begin(), natives_.end(), std::make_pair(hash, std::uint32_t{0}));
    if (it == natives_.end() || it->first != hash || count > 32) return false;
    if (std::find(faulted_.begin(), faulted_.end(), hash) != faulted_.end()) return false;
    Slots in{}, ret{};
    for (int i = 0; i < count; ++i) in.v[i] = args[i];
    CallContext context{in.v, ret.v, count, {}};
    const std::uintptr_t handler = image_.base + it->second;
    // The lock the handler takes, as it was, in case the native faults.
    std::uintptr_t lock = HandlerLock(reinterpret_cast<const std::uint8_t*>(handler), 64, handler);
    if (lock != nativeLock_) lock = 0;
    flight_.hash = hash;
    flight_.lock = lock;
    flight_.word = lock != 0 ? *reinterpret_cast<const volatile std::uint64_t*>(lock) : 0;
    flight_.count = lock != 0 ? *reinterpret_cast<const volatile std::int32_t*>(lock + 0x10) : 0;
    flight_.on = true;
    reinterpret_cast<NativeFn>(handler)(&context);
    flight_.on = false;
    if (out4 != nullptr) {
        for (int i = 0; i < 4; ++i) out4[i] = ret.v[i];
    }
    return true;
}

int GameActions::ReadWanted(std::uintptr_t ped) {
    using GetFn = std::uintptr_t (*)(std::uint32_t);
    const std::uint32_t id = *reinterpret_cast<const std::uint32_t*>(ped + 0x9C);
    const std::uintptr_t state = reinterpret_cast<GetFn>(At(Site::WantedGet))(id);
    if (state < 0x10000) return -1;
    return static_cast<int>(*reinterpret_cast<const std::uint32_t*>(state + sites_.Get(Site::WantedLevelAt)));
}

void GameActions::Perform(const Request& r) {
    switch (r.kind) {
        case Kind::Wanted: {
            if (!CanWanted()) return;
            const std::uintptr_t ped = Ped();
            if (ped == 0) return Note("Wanted level: no player");
            const int now = ReadWanted(ped);
            if (now < 0) return Note("Wanted level: the player has no wanted state");
            if (now != r.number) {
                using SetFn = void (*)(std::uintptr_t, int, std::uint32_t, std::uint32_t, std::uint32_t);
                // The flags the game's own two wanted cheats pass: (0,1,1) to raise, (1,1,1) to lower.
                reinterpret_cast<SetFn>(At(Site::WantedSet))(ped, r.number, r.number < now ? 1u : 0u, 1u, 1u);
            }
            if (r.number == 0) {
                // The HUD can keep its stars after the game's clear: reset the ped's wanted state too.
                std::uint64_t me[4] = {};
                if (Native(native::kPlayerPedId, nullptr, 0, me) && me[0] != 0) {
                    Native(native::kClearPlayerWantedLevel, me, 2, nullptr);
                }
                // And the level the stars show, which neither of those clears (seen in Vodka, 2026-12-12).
                ClearHeat(ped);
            }
            wanted_ = ReadWanted(ped);
            return;
        }
        case Kind::Heal: {
            if (!CanHeal() || Ped() == 0) return;
            // Cheat 2 of the game's table: health (it also repairs the player's vehicle).
            const std::uintptr_t handler = *reinterpret_cast<const std::uintptr_t*>(At(Site::CheatTable) + 2 * 8);
            if (handler < image_.base || handler >= image_.base + image_.size) return Note("Heal: the cheat table isn't what it should be");
            static const std::uint32_t kHealth = 2;
            reinterpret_cast<void (*)(const std::uint32_t*)>(At(Site::CheatDispatch))(&kHealth);
            return;
        }
        case Kind::Weather: {
            if (!CanWeather()) return;
            const std::uint32_t count = *reinterpret_cast<const std::uint32_t*>(At(Site::Weather));
            const std::uintptr_t types = *reinterpret_cast<const std::uintptr_t*>(At(Site::WeatherTypes));
            if (count == 0 || count > 256 || types < 0x10000) return Note("Weather: the game's weather types aren't loaded yet");
            for (std::uint32_t i = 0; i < count; ++i) {
                if (*reinterpret_cast<const std::uint32_t*>(types + i * 0x38) == static_cast<std::uint32_t>(r.value)) {
                    reinterpret_cast<void (*)(std::uint32_t, std::uint32_t)>(At(Site::WeatherForce))(i, 0);
                    return;
                }
            }
            return Note("Weather: the game has no weather of that name");
        }
        case Kind::WeatherFree:
            if (CanWeather()) reinterpret_cast<void (*)()>(At(Site::WeatherClear))();
            return;
        case Kind::Teleport: {
            Refs refs;
            if (!CanTeleport() || !PlayerRef(refs)) return Note("Teleport: no player");
            // A place is two slots: x and y, then z.
            const std::uint64_t xy = FloatBits(r.place[0]) | (FloatBits(r.place[1]) << 32);
            const std::uint64_t* who = CarRef(refs) ? refs.car : refs.me;
            if (r.place[2] == 0.0f) {
                // No height (Teleport > Landmarks): set down on the ground there, as
                // at a waypoint, once it has loaded.
                if (trip_.on) EndTrip(frames_.load(), 0);
                trip_ = WaypointTrip{};
                trip_.on = true;
                trip_.xy = xy;
                trip_.entity[0] = who[0];
                trip_.entity[1] = who[1];
                trip_.next = frames_.load();
                return;
            }
            Place(who, xy, FloatBits(r.place[2]));
            return;
        }
        case Kind::Waypoint: {
            Refs refs;
            std::uint64_t active[4] = {}, at[4] = {};
            if (!CanTeleport() || !PlayerRef(refs)) return Note("Waypoint: no player");
            if (!Native(native::kIsWaypointActive, nullptr, 0, active) || (active[0] & 0xFF) == 0) {
                return Note("Waypoint: none set on the map");
            }
            if (!Native(native::kGetWaypointCoords, nullptr, 0, at)) return;
            const std::uint64_t* who = CarRef(refs) ? refs.car : refs.me;
            // A trip still under way lets its entity go first: it may not be
            // this one (on foot then, in a car now), and would stay frozen.
            if (trip_.on) EndTrip(frames_.load(), 0);
            trip_ = WaypointTrip{};
            trip_.on = true;
            trip_.xy = at[0];
            // The height is the low half of the second slot.
            std::memcpy(&trip_.z, &at[1], sizeof(trip_.z));
            trip_.knownZ = std::isfinite(trip_.z) && std::fabs(trip_.z) > 0.01f && trip_.z > -100.0f && trip_.z < 2000.0f;
            trip_.entity[0] = who[0];
            trip_.entity[1] = who[1];
            trip_.next = frames_.load();
            return;
        }
        case Kind::Spawn:
            if (!CanSpawn() || Ped() == 0) return Note("Spawn: no player");
            return LoadThenSpawn(r.value, r.number != 0);
        case Kind::Native: {
            Refs refs;
            if (!RunCall(r.call, refs) && r.call.log) NoteHex("native not called (no player or vehicle)", r.call.hash);
            return;
        }
        case Kind::Info: {
            Refs refs;
            PlayerRef(refs);
            CarRef(refs);
            NoteHex("info: ped, player ref", Ped(), refs.me[0], refs.me[1]);
            NoteHex("info: vehicle ref, player's vehicle global", refs.car[0], refs.car[1], PlayerVehicle());
            LastCarRef(refs);
            PositionOf(refs);
            NoteHex("info: last vehicle ref, position", refs.last[0], refs.last[1], refs.pos[0], refs.pos[1]);
            NoteHex("info: models (vehicle, last, spawned)", refs.car[0] ? ModelOf(refs.car) : 0,
                    refs.last[0] ? ModelOf(refs.last) : 0, spawned_[0] ? ModelOf(spawned_) : 0);
            return;
        }
        case Kind::Nearby:
            DoNearby(static_cast<NearbyOp>(r.number), r.value != 0, r.place[0]);
            return;
        case Kind::Launch: {
            Refs refs;
            if (r.place[2] != 0.0f) return DoVehicleJump(refs, r.place[0]);
            DoLaunch(refs, r.place[0], r.place[1]);
            return;
        }
        case Kind::Vitals:
            DoVitals(true, false);
            return;
        case Kind::Second:
            DoSecond(r.number != 0);
            return;
        case Kind::BringLast:
            DoBringLast();
            return;
        case Kind::Cash:
            // A press while an earlier one waits to be tried again: one payment for both.
            cashTries_ = 0;
            DoCash(r.value + cashRetry_.amount);
            return;
        case Kind::Paint:
            DoPaint(r.place, r.number != 0);
            return;
        case Kind::Tracker:
            DoTracker();
            return;
        case Kind::Own:
            DoOwn();
            return;
        case Kind::Person:  // done in a script thread (ScriptWork)
        case Kind::Body:
            return;
        case Kind::Extra: {
            std::uint32_t second = 0;
            std::memcpy(&second, &r.place[0], sizeof(second));
            DoExtra(static_cast<ExtraOp>(r.number), r.value, second);
            return;
        }
        case Kind::Direct:
            DoDirect(static_cast<DirectOp>(r.number), r.place, r.value);
            return;
        case Kind::Stats:
            DoScanStats(r.number != 0);
            return;
        case Kind::Temper:
            DoTemper(static_cast<TemperOp>(r.number), static_cast<int>(r.value));
            return;
        case Kind::SetStat: {
            std::uint32_t prefix = 0;
            std::memcpy(&prefix, &r.place[1], sizeof(prefix));
            DoSetStat(static_cast<std::uint32_t>(r.value), static_cast<std::uint32_t>(r.value >> 32), prefix,
                      r.number != 0, r.place[0]);
            return;
        }
        case Kind::None:
            return;
    }
}

namespace {
constexpr const char* kWorkPartNames[] = {
    "requests",     "held options", "spawn search", "waypoint",     "super jump",   "landing",   "launch",
    "paint check",  "cash",         "regeneration", "run speed",    "fly",          "watch",     "forcefield",
    "shots",        "vitals",       "horn boost",   "grip",         "first person", "siren",     "spawned",
    "no spread",    "wardrobe",     "marker",       "never busted", "air jump",     "make mine", "spawn person",
    "direct",       "orders",       "bodyguards",   "stats",        "physique",     "mission",   "weapons",
    "sandbox",      "extras",       "wanted and god",
};
long long Ticks() {
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    return now.QuadPart;
}
}  // namespace

void GameActions::ReportWork() {
    LARGE_INTEGER rate{};
    QueryPerformanceFrequency(&rate);
    const auto micros = [&](long long ticks) { return rate.QuadPart != 0 ? ticks * 1000000 / rate.QuadPart : 0; };
    if (workUpdates_ > 0) {
        Note("Game thread: ViceX's work per update, average and worst (microseconds)", micros(workTotal_) / workUpdates_,
             micros(workWorst_));
        // The three parts that took the most, over the minute.
        int order[kWorkParts];
        for (int i = 0; i < kWorkParts; ++i) order[i] = i;
        std::partial_sort(order, order + 3, order + kWorkParts, [&](int a, int b) { return partTotal_[a] > partTotal_[b]; });
        for (int k = 0; k < 3; ++k) {
            const int i = order[k];
            if (partTotal_[i] <= 0 || i >= static_cast<int>(std::size(kWorkPartNames))) continue;
            const std::string line = std::string("Game thread: ") + kWorkPartNames[i] +
                                     ", average per update and worst (microseconds)";
            Note(line.c_str(), micros(partTotal_[i]) / workUpdates_, micros(partWorst_[i]));
        }
    }
    std::fill(std::begin(partTotal_), std::end(partTotal_), 0);
    std::fill(std::begin(partWorst_), std::end(partWorst_), 0);
    workTotal_ = workWorst_ = workUpdates_ = 0;
}

void GameActions::PublishWork(unsigned long long nowMs) {
    if (secondAt_ == 0) secondAt_ = nowMs;
    if (nowMs - secondAt_ < 1000 || secondUpdates_ == 0) return;
    updateRate_.store(static_cast<float>(secondUpdates_) * 1000.0f / static_cast<float>(nowMs - secondAt_), std::memory_order_relaxed);
    secondAt_ = nowMs;
    LARGE_INTEGER rate{};
    QueryPerformanceFrequency(&rate);
    const auto each = [&](long long ticks) {
        return static_cast<float>(static_cast<double>(ticks) * 1e6 / static_cast<double>(rate.QuadPart) / static_cast<double>(secondUpdates_));
    };
    for (int i = 0; i < kWorkParts; ++i) partMicros_[i].store(each(partSecond_[i]), std::memory_order_relaxed);
    for (int i = 0; i < kHeldIds; ++i) heldMicros_[i].store(each(heldSecond_[i]), std::memory_order_relaxed);
    workMicros_.store(each(workSecond_), std::memory_order_relaxed);
    std::fill(std::begin(partSecond_), std::end(partSecond_), 0);
    std::fill(std::begin(heldSecond_), std::end(heldSecond_), 0);
    workSecond_ = secondUpdates_ = 0;
}

// Whether a scene has the camera (D-004). The game has no "cutscene playing"
// native that anyone has found, but IS_GAMEPLAY_CAM_RENDERING compares the view
// on screen with the one you play with (read in 1.0.2.1's code: two pointers),
// and a cutscene shows another. So do the cinematic view you can drive with and
// ViceX's free camera, which don't count; shops and other views held by the
// game's scripts do. Until the playing camera has been seen once, its absence
// says nothing, so a build where this doesn't work refuses no option.
void GameActions::StepScene() {
    if (!HasNative(native::kIsGameplayCamRendering) || !HasNative(native::kIsCinematicCamRendering)) return;
    bool scene = false;
    if (Yes(native::kIsGameplayCamRendering, nullptr, 0)) {
        playCameraSeen_ = true;
    } else {
        scene = playCameraSeen_ && !cam_.on && !Yes(native::kIsCinematicCamRendering, nullptr, 0);
    }
    if (scene != scene_.exchange(scene)) {
        Note(scene ? "Scene: the game's camera is on a scene; options that act at once wait"
                   : "Scene: over, the camera you play with is back");
    }
}

void GameActions::Work() {
    const long long workStart = Ticks();
    long long mark = workStart;
    int part = 0;
    // Each part's time since the last mark.
    const auto lap = [&] {
        const long long now = Ticks();
        if (part < kWorkParts) {
            partTotal_[part] += now - mark;
            partSecond_[part] += now - mark;
            partWorst_[part] = std::max(partWorst_[part], now - mark);
        }
        ++part;
        mark = now;
    };
    std::array<Request, 32> asked{};
    std::size_t count = 0;
    AcquireSRWLockExclusive(&lock_);
    count = queued_;
    for (std::size_t i = 0; i < count; ++i) asked[i] = queue_[i];
    queued_ = 0;
    ReleaseSRWLockExclusive(&lock_);
    for (std::size_t i = 0; i < count; ++i) Perform(asked[i]);
    lap();

    const unsigned long long frame = frames_.load();
    if (keptCount_.load() > 0) {
        std::array<NativeCall, 64> due{};
        std::array<int, 64> dueIds{};
        int dueCount = 0;
        AcquireSRWLockExclusive(&lock_);
        for (auto& k : kept_) {
            if (k.id != 0 && frame >= k.last + static_cast<unsigned>(k.every)) {
                k.last = frame;
                dueIds[dueCount] = k.id;
                due[dueCount++] = k.call;
            }
        }
        ReleaseSRWLockExclusive(&lock_);
        Refs refs;
        long long from = dueCount > 0 ? Ticks() : 0;
        for (int i = 0; i < dueCount; ++i) {
            RunCall(due[i], refs);
            const long long now = Ticks();
            if (dueIds[i] > 0 && dueIds[i] < kHeldIds) heldSecond_[dueIds[i]] += now - from;
            from = now;
        }
    }
    lap();
    if (!told_.exchange(true)) Note("Game actions: ViceX's first work ran on the game's thread");
    StepLoading();
    LookForSpawned(frame);
    StepUntrack(frame);
    lap();
    StepWaypoint(frame);
    lap();
    StepSuperJump();
    lap();
    StepLanding();
    StepOnFeet(frame);
    lap();
    StepLaunch();
    lap();
    StepPaintCheck();
    lap();
    StepCash();
    lap();
    StepRegen();
    lap();
    StepRunBoost();
    lap();
    StepFly(frame);
    lap();
    StepWatch(frame);
    lap();
    StepForcefield(frame);
    lap();
    StepShots(frame);
    lap();
    StepVitals(frame, false);
    lap();
    StepHorn();
    lap();
    StepGrip();
    StepBrakes();
    StepCruise();
    StepLife(frame);
    lap();
    StepView(frame);
    lap();
    StepSiren(frame);
    lap();
    StepSpawned(frame);
    lap();
    StepGunplay(frame);
    lap();
    StepWardrobe(frame);
    StepDressing();
    lap();
    StepMark(frame);
    lap();
    StepArrest(frame);
    lap();
    StepAirJump();
    lap();
    StepOwn();
    lap();
    StepPerson(frame);
    lap();
    StepDirect(frame);
    lap();
    StepOrders();
    lap();
    StepGuards(frame);
    lap();
    StepStats();
    lap();
    StepPhysique(frame);
    lap();
    StepMissionSkip();
    lap();
    StepWeapons();
    lap();
    StepToys(frame);
    lap();
    StepExtras(frame);
    StepScenes();
    StepMoment(frame);
    lap();
    if (frame >= waypointAt_ + kWaypointEvery) {
        waypointAt_ = frame;
        std::uint64_t active[4] = {};
        waypoint_ = Native(native::kIsWaypointActive, nullptr, 0, active) && (active[0] & 0xFF) != 0;
        StepScene();
    }
    if (godOffAsked_.exchange(false) || (god_.load() && frame >= godAt_.load() + kGodEvery)) {
        std::uint64_t me[4] = {};
        if (CanGod() && Native(native::kPlayerPedId, nullptr, 0, me) && me[0] != 0) {
            const std::uint64_t args[3] = {me[0], me[1], god_.load() ? 1u : 0u};
            Native(native::kSetEntityInvincible, args, 3, nullptr);
        }
        godAt_ = frame;
    }
    if (CanWanted() && (wantedSample_.exchange(false) || keepWanted_.load() >= 0)) {
        if (const std::uintptr_t ped = Ped()) {
            const int level = ReadWanted(ped);
            wanted_ = level;
            const int keep = keepWanted_.load();
            if (keep >= 0 && level >= 0 && level != keep) {
                Request hold;
                hold.kind = Kind::Wanted;
                hold.number = keep;
                Perform(hold);
            } else if (keep == 0 && HeatLevel() > 0) {
                // Stars on screen with no wanted level under them: Never wanted clears those too.
                ClearHeat(ped);
            }
        }
    }
    lap();
    const long long took = Ticks() - workStart;
    workTotal_ += took;
    workWorst_ = std::max(workWorst_, took);
    ++workUpdates_;
    workSecond_ += took;
    ++secondUpdates_;
    updatesDone_.fetch_add(1, std::memory_order_relaxed);
    const unsigned long long nowMs = GetTickCount64();
    PublishWork(nowMs);
    if (workMinuteAt_ == 0) workMinuteAt_ = nowMs;
    if (nowMs - workMinuteAt_ >= 60000) {
        workMinuteAt_ = nowMs;
        ReportWork();
    }
}

}  // namespace vicex::gta6
