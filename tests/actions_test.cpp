// The game actions (src/gta6/GameActions.cpp): finding the game's places by
// their patterns, the natives by their handlers, and the names' hashes; and
// GameDirect's pure parts: positions in 32 m cells, the camera's projection,
// the kinds of vehicle, and an entity pool walked in this test's own memory.
//
//   actions_test
#include <windows.h>

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "gta6/GameActions.h"

namespace {

int g_failures = 0;

void Check(bool ok, const char* what) {
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++g_failures;
}

using vicex::gta6::ErrorBlockHash;
using vicex::gta6::HandlerLock;
using vicex::gta6::Joaat;
using vicex::gta6::ModelKey;
using vicex::gta6::NativeScan;
using vicex::gta6::Site;
using vicex::gta6::SiteSearch;

// A pattern's bytes, its `??` filled with `fill`.
std::vector<std::uint8_t> Bytes(const char* pattern, std::uint8_t fill = 0) {
    std::vector<std::uint8_t> out;
    for (const char* p = pattern; *p != '\0';) {
        if (*p == ' ') {
            ++p;
            continue;
        }
        if (p[0] == '?') {
            out.push_back(fill);
        } else {
            char hex[3] = {p[0], p[1], '\0'};
            out.push_back(static_cast<std::uint8_t>(std::strtoul(hex, nullptr, 16)));
        }
        p += 2;
    }
    return out;
}

void Put32(std::vector<std::uint8_t>& code, std::size_t at, std::int32_t v) { std::memcpy(&code[at], &v, 4); }

constexpr const char* kUpdate = "48 83 EC 28 E8 07 00 00 00 B0 01 48 83 C4 28 C3 56 57 53 48 83 EC 30 8B 35";
constexpr const char* kDispatch =
    "8B 01 48 8D 48 F0 48 83 F9 03 73 0C 48 8D 0D ?? ?? ?? ?? 80 34 08 01 C3 48 8D 0D ?? ?? ?? ?? 48 FF 24 C1";
constexpr const char* kWanted =
    "8B 9E 9C 00 00 00 40 8A AC 24 ?? ?? ?? ?? 89 D7 45 89 C7 45 89 CD 89 D9 E8 ?? ?? ?? ?? 48 85 C0 "
    "0F 84 ?? ?? ?? ?? 44 8B A0 ?? ?? 00 00";
constexpr const char* kUnlock =
    "48 8B 01 FF 49 10 75 ?? 49 B8 00 00 00 00 FF FF FF FF 44 8D 48 FF 48 89 C2 4D 09 C1 F0 4C 0F B1";

void Sites() {
    // The update step at 0x100, the dispatcher at 0x300, the wanted function at 0x500 (its pattern 39 bytes in).
    std::vector<std::uint8_t> code(0x1000, 0xCC);
    auto place = [&](std::size_t at, const char* pattern) {
        const auto bytes = Bytes(pattern);
        std::memcpy(&code[at], bytes.data(), bytes.size());
    };
    place(0x100, kUpdate);
    place(0x300, kDispatch);
    Put32(code, 0x300 + 27, 0x200);  // the table: 0x300 + 31 + 0x200
    place(0x500 + 39, kWanted);
    Put32(code, 0x500 + 39 + 25, 0x40);  // the wanted state lookup: 0x500 + 39 + 29 + 0x40
    code[0x500 + 39 + 41] = 0x48;        // the level at 0x48 in the state
    code[0x500 + 39 + 42] = 0x00;
    place(0x700, kUnlock);

    SiteSearch search;
    const std::uint32_t rva = 0x10000;
    // In two pieces that overlap by the longest pattern, cut inside the dispatcher's.
    const std::size_t cut = 0x310;
    search.Scan(code.data(), cut + search.Overlap(), cut, rva);
    search.Scan(code.data() + cut, code.size() - cut, code.size() - cut, rva + static_cast<std::uint32_t>(cut));
    search.Finish(0x100000);
    Check(search.Get(Site::HookCall) == rva + 0x104, "the update's call of the cheat input");
    Check(search.Get(Site::CheatsUpdate) == rva + 0x110, "the cheat input function");
    Check(search.Get(Site::CheatDispatch) == rva + 0x300, "the dispatcher, across two pieces");
    Check(search.Get(Site::CheatTable) == rva + 0x300 + 31 + 0x200, "the cheat table, from its displacement");
    Check(search.Get(Site::WantedSet) == rva + 0x500, "the wanted function's start, 39 bytes back");
    Check(search.Get(Site::WantedGet) == rva + 0x500 + 39 + 29 + 0x40, "the wanted state lookup");
    Check(search.Get(Site::WantedLevelAt) == 0x48, "where the level is in the state");
    Check(search.Get(Site::NativeUnlock) == rva + 0x700, "the natives' unlock");
    Check(search.Get(Site::Defer) == 0 && !search.Has({Site::HookCall, Site::Defer}), "a place not there is missing");

    // A pattern twice: neither.
    std::vector<std::uint8_t> twice(0x400, 0xCC);
    const auto update = Bytes(kUpdate);
    std::memcpy(&twice[0x10], update.data(), update.size());
    std::memcpy(&twice[0x210], update.data(), update.size());
    SiteSearch again;
    again.Scan(twice.data(), twice.size(), twice.size(), 0x1000);
    again.Finish(0x100000);
    Check(again.Get(Site::HookCall) == 0, "a pattern found twice gives nothing");

    // The wanted function's start must be a multiple of 16.
    std::vector<std::uint8_t> skewed(0x200, 0xCC);
    const auto wanted = Bytes(kWanted);
    std::memcpy(&skewed[0x48 + 39], wanted.data(), wanted.size());
    skewed[0x48 + 39 + 41] = 0x48;
    SiteSearch odd;
    odd.Scan(skewed.data(), skewed.size(), skewed.size(), 0x1000);
    odd.Finish(0x100000);
    Check(odd.Get(Site::WantedSet) == 0, "a function start that isn't aligned is refused");
}

// A handler as the game's: a prologue, the count check, the js to its error block.
std::vector<std::uint8_t> Handler(std::uint64_t hash, bool farJump) {
    std::vector<std::uint8_t> code{0x56, 0x57, 0x48, 0x83, 0xEC, 0x28, 0x83, 0x79, 0x10, 0x00, 0x48, 0x89, 0xCE};
    if (farJump) {
        code.insert(code.end(), {0x0F, 0x88, 1, 0, 0, 0});
    } else {
        code.insert(code.end(), {0x78, 0x01});
    }
    code.push_back(0xC3);
    code.insert(code.end(), {0x48, 0x8B, 0x06, 0x48, 0xB9});
    for (int i = 0; i < 8; ++i) code.push_back(static_cast<std::uint8_t>(hash >> (8 * i)));
    code.insert(code.end(), {0x48, 0x89, 0x08, 0xC3});
    return code;
}

void Natives() {
    std::vector<std::uint8_t> code(0x400, 0xCC);
    const std::uint64_t a = 0x6471F11FF69D8A77, b = 0x3BD903475A3C78C9, c = 0x1111222233334444;
    auto put = [&](std::size_t at, const std::vector<std::uint8_t>& h) { std::memcpy(&code[at], h.data(), h.size()); };
    put(0x40, Handler(a, false));
    put(0x80, Handler(b, true));
    put(0xC0, Handler(c, false));
    put(0x100, Handler(c, false));  // the same hash twice: neither
    put(0x140, Handler(0x5555, false));  // no function in the unwind table holds it
    const std::uint32_t rva = 0x2000;
    std::vector<std::pair<std::uint32_t, std::uint32_t>> functions{
        {rva + 0x40, rva + 0x70}, {rva + 0x80, rva + 0xB0}, {rva + 0xC0, rva + 0xF0}, {rva + 0x100, rva + 0x130}};
    NativeScan scan(functions);
    scan.Scan(code.data(), code.size(), code.size(), rva, [](std::uint32_t, std::uint8_t*) { return false; });
    scan.Finish();
    Check(scan.Find(a) == rva + 0x40, "a native by its handler's hash (short jump)");
    Check(scan.Find(b) == rva + 0x80, "a native by its handler's hash (near jump)");
    Check(scan.Find(c) == 0, "a hash at two handlers names neither");
    Check(scan.Find(0x5555) == 0, "a handler outside every function isn't kept");
    Check(scan.Size() == 2, "two natives");

    std::uint8_t notStore[16] = {0x48, 0x8B, 0x06, 0x48, 0xB9, 1, 2, 3, 4, 5, 6, 7, 8, 0x48, 0x89, 0x10};
    std::uint64_t hash = 0;
    Check(!ErrorBlockHash(notStore, hash), "a store of another register isn't an error block");
}

void Locks() {
    // push rsi; push rdi; sub rsp,28h; cmp dword [rcx+10h],0; js +20h; mov rsi,rcx;
    // lea rdi,[rip+1000h]; mov rcx,rdi; call (the lock)
    std::vector<std::uint8_t> code{0x56, 0x57, 0x48, 0x83, 0xEC, 0x28, 0x83, 0x79, 0x10, 0x00, 0x78, 0x20, 0x48, 0x89,
                                   0xCE, 0x48, 0x8D, 0x3D, 0x00, 0x10, 0x00, 0x00, 0x48, 0x89, 0xF9, 0xE8, 1, 2, 3, 4};
    code.resize(64, 0xCC);
    Check(HandlerLock(code.data(), code.size(), 0x10000) == 0x10000 + 22 + 0x1000, "the lock a handler takes first");

    // A lea no call follows isn't the lock; a later one with a call is (lea rcx,[rip-10h]; call).
    std::vector<std::uint8_t> later{0x48, 0x8D, 0x05, 0x40, 0x00, 0x00, 0x00};
    later.insert(later.end(), 12, 0x90);
    later.insert(later.end(), {0x48, 0x8D, 0x0D, 0xF0, 0xFF, 0xFF, 0xFF, 0xE8, 0, 0, 0, 0});
    later.resize(64, 0xCC);
    Check(HandlerLock(later.data(), later.size(), 0x20000) == 0x20000 + 26 - 0x10, "a lea with no call after it is passed over");

    std::vector<std::uint8_t> none(64, 0x90);
    Check(HandlerLock(none.data(), none.size(), 0x30000) == 0, "no lea: no lock");
}

void Names() {
    Check(ModelKey("hello") == 0xCBD8A7B341BD9B02ull, "MurmurHash3 x64 128, low half");
    Check(ModelKey("The quick brown fox jumps over the lazy dog") == ModelKey("the quick brown fox jumps over the lazy dog"),
          "a model's key ignores case");
    Check(ModelKey("airbus") == 0xEEBAE6AD3830E800ull, "a model's key, as the game's vehicle list has it");
    Check(Joaat("RAIN") == 0x54A69840u && Joaat("thunder") == 0xB677829Fu, "the game's name hash, lower-cased");
    Check(Joaat("LoadOut") == 0x066532DDu && Joaat("LOADOUT_DEFAULT") == 0xAFEF2A99u &&
              Joaat("LOADOUT_CHEAT_HEAVY_WEAPONS") == 0x487FAADFu && Joaat("LO_SWAT") == 0xF2B974F6u,
          "loadouts' hashes, as the game's scripts pass them");
    Check(Joaat("AMMO_PISTOL") == 0x743D4F54u && Joaat("AMMO_MOLOTOV") == 0x5633F9D5u, "ammunition types' hashes");
}

void CrimeStats() {
    using vicex::gta6::GameActions;
    const std::uint32_t criminal = Joaat("Criminal");
    Check(GameActions::IsCrimeStat(criminal, Joaat("Busted")), "a crime count ViceX knows, under Criminal");
    Check(GameActions::IsCrimeStat(Joaat("HeatCleared"), 0), "a crime stat by its own name");
    Check(!GameActions::IsCrimeStat(criminal, 0x12345678u) && !GameActions::IsCrimeStat(criminal, 0),
          "an unknown stat under Criminal isn't touched (story progress lives there too)");
    Check(!GameActions::IsCrimeStat(Joaat("MissionProgress"), Joaat("Chapter")), "a stat about something else");
}

void Aim() {
    using vicex::gta6::CameraDirection;
    using vicex::gta6::PointOnRay;
    float dir[3];
    CameraDirection(0.0f, 0.0f, dir);
    Check(std::fabs(dir[0]) < 1e-5f && std::fabs(dir[1] - 1.0f) < 1e-5f && std::fabs(dir[2]) < 1e-5f,
          "heading 0 looks along +y");
    CameraDirection(0.0f, 90.0f, dir);
    Check(std::fabs(dir[0] + 1.0f) < 1e-5f && std::fabs(dir[1]) < 1e-5f, "heading 90 looks along -x");
    CameraDirection(90.0f, 0.0f, dir);
    Check(std::fabs(dir[2] - 1.0f) < 1e-5f, "pitch 90 looks straight up");

    const float from[3] = {10.0f, 20.0f, 30.0f};
    CameraDirection(0.0f, 0.0f, dir);
    float out[3] = {};
    // Packed: x, y, z one after the other.
    const float packed[8] = {10.0f, 70.0f, 30.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    Check(PointOnRay(from, dir, 400.0f, packed, out) && out[1] == 70.0f, "a hit written as three floats");
    // A float a slot apart.
    const float spaced[8] = {10.0f, 0.0f, 120.0f, 0.0f, 30.0f, 0.0f, 0.0f, 0.0f};
    Check(PointOnRay(from, dir, 400.0f, spaced, out) && out[1] == 120.0f && out[2] == 30.0f,
          "a hit written a slot apart");
    const float off[8] = {60.0f, 70.0f, 30.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    Check(!PointOnRay(from, dir, 400.0f, off, out), "a point far off the line isn't a hit");
    const float behind[8] = {10.0f, -50.0f, 30.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    Check(!PointOnRay(from, dir, 400.0f, behind, out), "nor one behind the camera");
    const float beyond[8] = {10.0f, 900.0f, 30.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    Check(!PointOnRay(from, dir, 400.0f, beyond, out), "nor one past the reach");
}

}  // namespace

namespace direct = vicex::gta6::direct;

bool Near(float a, float b) { return std::fabs(a - b) < 0.001f; }

void Positions() {
    // Floats inside a cell, and the cells (x low, y high, 16 bits each, signed).
    std::uint32_t raw[4];
    const float f[3] = {1.5f, 2.5f, 3.5f};
    std::memcpy(raw, f, sizeof(f));
    raw[3] = 0xFFFEu | (3u << 16);
    float out[3];
    direct::UnpackPosition(raw, out);
    Check(Near(out[0], 1.5f - 64.0f) && Near(out[1], 2.5f + 96.0f) && Near(out[2], 3.5f), "position in cells");
}

void Projection() {
    direct::Camera camera;
    camera.right[0] = 1.0f;
    camera.forward[1] = 1.0f;
    camera.up[2] = 1.0f;
    camera.fovDegrees = 90.0f;  // tan(45°) = 1
    Check(direct::CameraSane(camera), "a camera with unit axes is sane");
    float at[2];
    const float ahead[3] = {0.0f, 10.0f, 0.0f};
    Check(direct::ProjectPoint(camera, 1.0f, ahead, at) && Near(at[0], 0.5f) && Near(at[1], 0.5f),
          "straight ahead is the middle of the screen");
    const float right[3] = {5.0f, 10.0f, 5.0f};
    Check(direct::ProjectPoint(camera, 1.0f, right, at) && Near(at[0], 0.75f) && Near(at[1], 0.25f),
          "right and up go right and up on screen");
    Check(direct::ProjectPoint(camera, 2.0f, right, at) && Near(at[0], 0.625f), "a wider screen squeezes x");
    const float behind[3] = {0.0f, -5.0f, 0.0f};
    Check(!direct::ProjectPoint(camera, 1.0f, behind, at), "behind the camera isn't on screen");
    const float aside[3] = {1000.0f, 1.0f, 0.0f};
    Check(!direct::ProjectPoint(camera, 1.0f, aside, at), "far off to the side isn't on screen");
    direct::Camera bad = camera;
    bad.fovDegrees = 0.0f;
    Check(!direct::CameraSane(bad), "no field of view isn't a camera");
    bad = camera;
    bad.forward[1] = 3.0f;
    Check(!direct::CameraSane(bad), "axes that aren't unit aren't a camera");
}

void VehicleKinds() {
    using K = direct::VehicleKind;
    Check(direct::KindOfVehicleType(0) == K::Car, "type 0 is a car");
    Check(direct::KindOfVehicleType(7) == K::Motorcycle && direct::KindOfVehicleType(8) == K::Motorcycle &&
              direct::KindOfVehicleType(2) == K::Motorcycle,
          "motorbikes, bicycles and quads go together");
    Check(direct::KindOfVehicleType(9) == K::Boat && direct::KindOfVehicleType(11) == K::Boat, "boats");
    Check(direct::KindOfVehicleType(1) == K::Aircraft && direct::KindOfVehicleType(5) == K::Aircraft &&
              direct::KindOfVehicleType(6) == K::Aircraft,
          "planes, helicopters and blimps are aircraft");
    Check(direct::KindOfVehicleType(13) == K::Other && direct::KindOfVehicleType(-1) == K::Other, "the rest");
    Check(std::strcmp(direct::VehicleKindName(K::Boat), "Boats") == 0, "kind names");
    Check(direct::SlotUsed(5, 0) && !direct::SlotUsed(0, 0) && direct::SlotUsed(0xC0, 0x80) && !direct::SlotUsed(0x40, 0x80),
          "pool slots by their flags");
}

void Pools() {
    // A stand-in image: only the page with the pool's pointer is committed
    // (the rest reserved), as the game's globals are far into its image.
    const std::size_t span = direct::kVehiclePool + 0x1000;  // the vehicle pool's pointer: reserved, never committed
    auto* image = static_cast<std::uint8_t*>(VirtualAlloc(nullptr, span, MEM_RESERVE, PAGE_NOACCESS));
    Check(image != nullptr, "reserve a stand-in image");
    if (image == nullptr) return;
    VirtualAlloc(image + (direct::kPedPool & ~0xFFFu), 0x2000, MEM_COMMIT, PAGE_READWRITE);
    constexpr std::uint32_t kSize = 0x100, kCount = 4;
    std::vector<std::uint8_t> storage(kSize * kCount);
    std::uint32_t flags[kCount] = {1, 0, 1, 1};  // slot 1 is free
    std::uint8_t head[0x34] = {};
    const std::uintptr_t storageAt = reinterpret_cast<std::uintptr_t>(storage.data());
    const std::uintptr_t flagsAt = reinterpret_cast<std::uintptr_t>(flags);
    std::memcpy(head + 0x00, &storageAt, 8);
    std::memcpy(head + 0x08, &kSize, 4);
    std::memcpy(head + 0x0C, &kCount, 4);
    std::memcpy(head + 0x28, &flagsAt, 8);
    const std::uintptr_t headAt = reinterpret_cast<std::uintptr_t>(head);
    std::memcpy(image + direct::kPedPool, &headAt, 8);
    const auto place = [&](std::uint32_t slot, float x, std::uint32_t cells) {
        std::uint8_t* e = storage.data() + slot * kSize;
        std::memcpy(e, &headAt, 8);  // something like a vtable
        const float f[3] = {x, 0.0f, 0.0f};
        std::memcpy(e + direct::kEntityPosition, f, sizeof(f));
        std::memcpy(e + direct::kEntityPosition + 12, &cells, 4);
    };
    place(0, 10.0f, 0);
    place(1, 1.0f, 0);   // free: never listed
    place(2, 1.0f, 1);   // 1 m into the next cell: 33 m
    place(3, 5.0f, 0);   // the player, skipped
    const auto base = reinterpret_cast<std::uintptr_t>(image);
    const float center[3] = {};
    const std::uintptr_t player = storageAt + 3 * kSize;
    auto found = direct::NearbyInPool(base, direct::kPedPool, center, 50.0f, {player}, 10);
    Check(found.size() == 2 && found[0].entity == storageAt && found[1].entity == storageAt + 2 * kSize,
          "the pool's used slots in range, nearest first, the player skipped");
    Check(found.size() == 2 && Near(found[0].distance, 10.0f) && Near(found[1].distance, 33.0f), "their distances");
    Check(direct::NearbyInPool(base, direct::kPedPool, center, 20.0f, {player}, 10).size() == 1, "only those in range");
    Check(direct::NearbyInPool(base, direct::kPedPool, center, 50.0f, {}, 1).size() == 1, "at most as many as asked");
    Check(direct::InPool(base, direct::kPedPool, storageAt + 2 * kSize), "a used slot is in the pool");
    Check(!direct::InPool(base, direct::kPedPool, storageAt + kSize), "a free slot isn't");
    Check(!direct::InPool(base, direct::kPedPool, storageAt + 8), "the middle of a slot isn't");
    Check(direct::NearbyInPool(base, direct::kVehiclePool, center, 50.0f, {}, 10).empty(),
          "a pool whose pointer can't be read is empty");
    VirtualFree(image, 0, MEM_RELEASE);
}

void FunctionTable() {
    // Each function's entry in Fn's order, at its own address, with 16 bytes to check.
    const direct::FnSpec* specs = direct::Specs();
    bool ordered = true, distinct = true, sixteen = true;
    for (int i = 0; i < direct::kFnCount; ++i) {
        ordered = ordered && static_cast<int>(specs[i].fn) == i && specs[i].rva != 0;
        for (int k = 0; k < i; ++k) distinct = distinct && specs[k].rva != specs[i].rva;
        int bytes = 0;
        for (const char* c = specs[i].code; *c != '\0'; ++c) bytes += *c == ' ' ? 1 : 0;
        sixteen = sixteen && (bytes + 1 == 16 || bytes + 1 == 32);
    }
    Check(ordered, "the functions are listed in Fn's order");
    Check(distinct, "no two functions share an address");
    Check(sixteen, "each function is checked by its first 16 or 32 bytes");
}

int main() {
    FunctionTable();
    Positions();
    Projection();
    VehicleKinds();
    Pools();
    Sites();
    Natives();
    Locks();
    Names();
    CrimeStats();
    Aim();
    std::printf(g_failures == 0 ? "all passed\n" : "%d failed\n", g_failures);
    return g_failures == 0 ? 0 : 1;
}
