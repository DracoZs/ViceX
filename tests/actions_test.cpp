// The game actions (src/gta6/GameActions.cpp): finding the game's places by
// their patterns, the natives by their handlers, and the names' hashes; and
// GameDirect's pure parts: positions in 32 m cells, the camera's projection,
// the kinds of vehicle, and an entity pool walked in this test's own memory.
//
//   actions_test
#include <windows.h>

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

#include "gta6/AutoDrive.h"
#include "gta6/Challenges.h"
#include "gta6/SavedLists.h"
#include "gta6/SceneFile.h"
#include "gta6/GameActions.h"
#include "gta6/HostJump.h"
#include "gta6/ImportSlots.h"
#include "gta6/PicturePack.h"
#include "gta6/ScriptStub.h"
#include "gta6/TrackerWork.h"
#include "gta6/Upright.h"

namespace {

int g_failures = 0;

void Check(bool ok, const char* what) {
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++g_failures;
}

using vicex::gta6::PicturePack;
using vicex::gta6::TrackerWork;
using vicex::gta6::ErrorBlockHash;
using vicex::gta6::HandlerLock;
using vicex::gta6::StillUsableAfterFault;
using vicex::gta6::Joaat;
using vicex::gta6::NeverCalled;
using vicex::gta6::MayReleaseNativeLock;
namespace native = vicex::gta6::native;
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

void Refusals() {
    // VI_CREATE_PED_ASYNC closed the game on larp and darner: refused on
    // every path (options, the command console, actions.txt).
    Check(NeverCalled(native::kCreatePedAsync), "the async ped native is refused");
    Check(NeverCalled(0x84FAC91ED5FE7B56), "by its hash, as the console gives it");
    Check(!NeverCalled(native::kSetEntityCoords), "other natives aren't");
    Check(!NeverCalled(0), "nor nothing");
}

void LockRelease() {
    // After a fault inside a native, the natives' lock is released only when
    // it's this thread's, or its holder isn't a thread of the game's at all.
    Check(MayReleaseNativeLock(1200, 1200, false), "this thread's lock is released");
    Check(!MayReleaseNativeLock(1300, 1200, true), "another live game thread's is left to it");
    Check(MayReleaseNativeLock(77, 1200, false), "an id that's no thread here: as before");
}

void Faults() {
    // SET_ENTITY_COORDS on a vehicle that was deleted: it read +0x60 of nothing.
    std::vector<std::pair<std::uint64_t, int>> missed;
    const std::uint64_t setCoords = 0xF9F5FD94F97BC258, closest = 0xC9BAE7E4AD0BA2FC;
    Check(StillUsableAfterFault(missed, setCoords, 0x60), "a stale handle's first fault keeps the native");
    bool kept = true;
    for (int i = 0; i < 10; ++i) kept = StillUsableAfterFault(missed, vicex::gta6::native::kSetEntityAsMissionEntity, 0x0) && kept;
    Check(kept, "the one that readies a vehicle to be deleted is never turned off by that");
    Check(!StillUsableAfterFault(missed, vicex::gta6::native::kSetEntityAsMissionEntity, 0x12345678), "but by any other fault it is");
    Check(StillUsableAfterFault(missed, closest, 0x650), "another native counts on its own");
    Check(StillUsableAfterFault(missed, setCoords, 0x8), "a second one keeps it too");
    Check(!StillUsableAfterFault(missed, setCoords, 0x60), "the third turns it off");
    Check(!StillUsableAfterFault(missed, 0x1234, 0x7FF612340000), "a fault far from 0 turns it off at once");
    Check(!StillUsableAfterFault(missed, 0x1235, 0x10000), "from the first mapped page on, too");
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
    CameraDirection(0.0f, 1.5707963f, dir);
    Check(std::fabs(dir[0] + 1.0f) < 1e-5f && std::fabs(dir[1]) < 1e-5f, "heading 90 looks along -x");
    CameraDirection(1.5707963f, 0.0f, dir);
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

// Fake game memory for the script-task helpers: blocks at made-up addresses.
std::vector<std::pair<std::uintptr_t, std::vector<std::uint8_t>>> g_fake;
std::vector<std::uint8_t>& FakeAt(std::uintptr_t at, std::size_t size) {
    g_fake.push_back({at, std::vector<std::uint8_t>(size)});
    return g_fake.back().second;
}
bool FakeRead(std::uintptr_t at, void* out, std::size_t size) {
    for (const auto& b : g_fake) {
        if (at >= b.first && at + size <= b.first + b.second.size()) {
            std::memcpy(out, b.second.data() + (at - b.first), size);
            return true;
        }
    }
    return false;
}
template <typename T>
void Set(std::vector<std::uint8_t>& b, std::size_t at, T v) {
    std::memcpy(b.data() + at, &v, sizeof(v));
}

void ScriptTasks() {
    g_fake.clear();
    // A program with two type ranges; the person task's type is the 3rd record of the second.
    constexpr std::uintptr_t kProgram = 0x100000, kRanges = 0x200000, kModA = 0x300000, kModB = 0x310000,
                             kRecA = 0x400000, kRecB = 0x500000;
    auto& program = FakeAt(kProgram, 0x200);
    Set<std::uint32_t>(program, 0x144, 2);
    Set<std::uint64_t>(program, 0x148, kRanges);
    auto& ranges = FakeAt(kRanges, 48);
    Set<std::uint64_t>(ranges, 0, kModA);
    Set<std::uint32_t>(ranges, 16, 0);
    Set<std::uint32_t>(ranges, 20, 4);
    Set<std::uint64_t>(ranges, 24, kModB);
    Set<std::uint32_t>(ranges, 40, 6957);
    Set<std::uint32_t>(ranges, 44, 6957 + 300);
    Set<std::uint64_t>(FakeAt(kModA, 0x40), 0x30, kRecA);
    Set<std::uint64_t>(FakeAt(kModB, 0x40), 0x30, kRecB);
    auto& recA = FakeAt(kRecA, 4 * direct::kTaskRecordSize);
    Set<std::uint64_t>(recA, 1 * direct::kTaskRecordSize + 0x10, 0x5A67CA801EB43EC7ull);  // the object task
    auto& recB = FakeAt(kRecB, 300 * direct::kTaskRecordSize);
    Set<std::uint64_t>(recB, 2 * direct::kTaskRecordSize + 0x10, direct::kPedTaskType);
    Set<std::uint64_t>(recB, 290 * direct::kTaskRecordSize + 0x10, 0xB160382E3F59FF92ull);  // past the first chunk
    Check(direct::TaskToken(kProgram, direct::kPedTaskType, FakeRead) == 6957 + 2, "the person task's token is its range's base plus its index");
    Check(direct::TaskToken(kProgram, 0x5A67CA801EB43EC7ull, FakeRead) == 1, "a type in the first range");
    Check(direct::TaskToken(kProgram, 0xB160382E3F59FF92ull, FakeRead) == 6957 + 290, "a type past the first chunk of records");
    Check(direct::TaskToken(kProgram, 0x1234, FakeRead) == 0, "a type the program doesn't have: no token");
    Check(direct::TaskToken(0, direct::kPedTaskType, FakeRead) == 0, "no program: no token");

    // The strong slot: [context + 0x1610] + slot * [context + 0x161C], the object in the low 56 bits.
    constexpr std::uintptr_t kContext = 0x600000, kSlots = 0x700000, kTask = 0x123450;
    auto& context = FakeAt(kContext, 0x1700);
    Set<std::uint64_t>(context, 0x1610, kSlots);
    Set<std::uint32_t>(context, 0x161C, 8);
    auto& slots = FakeAt(kSlots, 64 * 8);
    Set<std::uint64_t>(slots, 5 * 8, kTask | 1ull << 56);
    Check(direct::StrongObject(kContext, 0x80000000u | 5u << 4 | 2u, FakeRead) == kTask, "the strong slot gives where the task is now");
    Check(direct::StrongObject(kContext, 0x80000000u | 6u << 4, FakeRead) == 0, "an empty slot gives nothing");

    // The task: status at +0x12, error at +0x20, who it made at +0x28.
    auto& task = FakeAt(kTask, 0x40);
    direct::TaskState state;
    task[0x12] = 3;
    Check(direct::ReadTask(kTask, state, FakeRead) && !state.done, "status 3: still running");
    task[0x12] = 5;
    Set<std::uint64_t>(task, 0x28, 0x1111);
    Set<std::uint64_t>(task, 0x30, 0x2222);
    Check(direct::ReadTask(kTask, state, FakeRead) && state.done && !state.failed && state.ref[0] == 0x1111 &&
              state.ref[1] == 0x2222,
          "status 5: done, with who it made");
    Set<std::uint64_t>(task, 0x20, 0x99);
    Check(direct::ReadTask(kTask, state, FakeRead) && state.done && state.failed, "an error object: refused");
    Check(!direct::ReadTask(0x10, state, FakeRead), "an address that can't be read");

    // The ped native's cells, as the game's own calls pass them.
    std::uint64_t cells[14];
    direct::PedTaskCells(0xABCDEF, 0x4000000040000000ull, 0x41200000u, 90.0f, 6959, cells);
    float heading = 0.0f;
    std::memcpy(&heading, &cells[3], sizeof(heading));
    Check(cells[0] == 0xABCDEF && cells[1] == 0x4000000040000000ull && cells[2] == 0x41200000u && heading == 90.0f,
          "model, place and heading first");
    Check(cells[4] == 1 && cells[5] == 0 && cells[6] == 1 && cells[7] == 0 && cells[8] == 0 && cells[10] == 1 &&
              cells[11] == 0 && cells[12] == 0,
          "the flags and zero cells of the game's calls");
    Check(cells[9] == 0xFF0F0403u && cells[13] == 6959, "the game's -15793149 and the type token last");
}

// The criminal profile's scan (D-003): the stats map is walked 32 groups per
// read, an entry not about crime is passed over from its ids, and a map that
// can't be read whole is read group by group up to the first bad group.
struct Seen {
    std::vector<direct::StatEntry> entries;
    std::size_t stopAfter = 0;
};
bool SeeStat(const direct::StatEntry& e, void* context) {
    auto* seen = static_cast<Seen*>(context);
    seen->entries.push_back(e);
    return seen->stopAfter == 0 || seen->entries.size() < seen->stopAfter;
}
bool KeepEven(std::uint32_t base, std::uint32_t) { return base % 2 == 0; }

void StatMapWalk() {
    constexpr std::uintptr_t kTable = 0x5400000;
    constexpr std::uint32_t kGroups = 70;  // three reads: 32, 32 and 6 groups
    auto& table = FakeAt(kTable, kGroups * direct::kStatGroupSize);
    for (std::uint32_t g = 0; g < kGroups; ++g) {
        std::uint8_t* raw = table.data() + g * direct::kStatGroupSize;
        for (int slot = 0; slot < 16; ++slot) {
            // Slots 0-9 hold a stat, 10-15 are empty (bit 7 of the control byte).
            raw[slot] = slot < 10 ? static_cast<std::uint8_t>(slot) : 0x80;
            const std::uint32_t base = g * 16 + static_cast<std::uint32_t>(slot);
            std::memcpy(raw + 0x10 + slot * 0x18, &base, 4);
            const std::uint32_t perm = 0x1000 + base, prefix = 7;
            std::memcpy(raw + 0x14 + slot * 0x18, &perm, 4);
            std::memcpy(raw + 0x18 + slot * 0x18, &prefix, 4);
            const std::uint64_t stat = 0x7000000 + base * 0x40;
            std::memcpy(raw + 0x20 + slot * 0x18, &stat, 8);
        }
    }
    Seen all;
    const std::size_t reads = direct::WalkStatMap(kTable, kGroups, FakeRead, nullptr, SeeStat, &all);
    Check(all.entries.size() == kGroups * 10, "every occupied entry, none of the empty ones");
    Check(reads == 3, "70 groups in three reads, not seventy");
    Check(!all.entries.empty() && all.entries[13].base == 1 * 16 + 3 && all.entries[13].perm == 0x1000 + 19 &&
              all.entries[13].prefix == 7 && all.entries[13].stat == 0x7000000 + 19 * 0x40,
          "each entry's ids and stat, across a group boundary");
    Check(all.entries.back().base == 69 * 16 + 9, "the last group of a short last read");

    // The profile reads the map a slice at a time (one update each): walked
    // from a group on, a read at a time, it sees exactly what one walk sees.
    Seen sliced;
    for (std::uint32_t first = 0; first < kGroups; first += direct::kStatGroupsPerRead) {
        const std::uint32_t count = std::min(direct::kStatGroupsPerRead, kGroups - first);
        direct::WalkStatMap(kTable + first * direct::kStatGroupSize, count, FakeRead, nullptr, SeeStat, &sliced);
    }
    bool sameEntries = sliced.entries.size() == all.entries.size();
    for (std::size_t i = 0; sameEntries && i < all.entries.size(); ++i) {
        sameEntries = sliced.entries[i].base == all.entries[i].base && sliced.entries[i].stat == all.entries[i].stat;
    }
    Check(sameEntries, "a walk in slices sees the same entries in the same order");

    Seen even;
    direct::WalkStatMap(kTable, kGroups, FakeRead, KeepEven, SeeStat, &even);
    Check(even.entries.size() == kGroups * 5, "the filter passes over entries from their ids");

    Seen few;
    few.stopAfter = 25;
    direct::WalkStatMap(kTable, kGroups, FakeRead, nullptr, SeeStat, &few);
    Check(few.entries.size() == 25, "the visit stops the walk");

    // The map says 80 groups but only 70 can be read: the last read fails
    // whole, its groups are read one by one, and the walk ends at the first bad one.
    Seen past;
    const std::size_t pastReads = direct::WalkStatMap(kTable, 80, FakeRead, nullptr, SeeStat, &past);
    Check(past.entries.size() == kGroups * 10, "everything readable is still walked");
    Check(pastReads == 3 + 7, "group by group in the chunk that failed, up to the bad group");
}

void ScriptPaths() {
    using vicex::gta6::ChooseScriptPath;
    using vicex::gta6::ScriptPath;
    Check(ChooseScriptPath(true, 0xE9, true) == ScriptPath::Own, "ViceX's own hook went in: it's used, ViceHook or not");
    Check(ChooseScriptPath(false, 0xE9, true) == ScriptPath::ViceHook, "a detoured handler and ViceHook's calls: ViceHook's script");
    Check(ChooseScriptPath(false, 0xE9, false) == ScriptPath::None, "a detoured handler without ViceHook: neither");
    Check(ChooseScriptPath(false, 0x48, true) == ScriptPath::None, "a handler that's just different: neither, even with ViceHook");
}

// What LarpMoreBetter does to two of the game's functions (HostJump.h), on code written here and run.
bool g_hostIsHere = true;
int g_viceX = 0, g_host = 0;
bool FakeHost(std::uintptr_t) { return g_hostIsHere; }
void FakeViceX() { ++g_viceX; }
void Absolute(std::uint8_t* at, std::uintptr_t to) {
    const std::uint8_t jump[] = {0xFF, 0x25, 0, 0, 0, 0};
    std::memcpy(at, jump, sizeof(jump));
    std::memcpy(at + sizeof(jump), &to, sizeof(to));
}
void Relative(std::uint8_t* at, const std::uint8_t* to) {
    const auto rel = static_cast<std::int32_t>(to - (at + 5));
    at[0] = 0xE9;
    std::memcpy(at + 1, &rel, sizeof(rel));
}
using HandlerFn = int (*)(int*);
HandlerFn g_gameHandler = nullptr;
int HostHandler(int* argument) {
    ++g_host;
    return g_gameHandler(argument);
}

void HostJumps() {
    using namespace vicex::gta6;
    auto* const m = static_cast<std::uint8_t*>(VirtualAlloc(nullptr, 0x4000, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (m == nullptr) return Check(false, "memory for the test");
    // The game's handler: its start, mov eax,[rcx]; add eax,100; add rsp,30h; pop rbx; pop rdi; pop rsi; ret
    const std::uint8_t rest[] = {0x8B, 0x01, 0x83, 0xC0, 0x64, 0x48, 0x83, 0xC4, 0x30, 0x5B, 0x5F, 0x5E, 0xC3};
    std::uint8_t* const site = m + 0x100;
    std::memcpy(site, kPlayerPedStart, sizeof(kPlayerPedStart));
    std::memcpy(site + sizeof(kPlayerPedStart), rest, sizeof(rest));
    const auto call = [&](std::uint8_t* at) {
        int argument = 7;
        return reinterpret_cast<HandlerFn>(at)(&argument);
    };
    Check(call(site) == 107, "the game's handler as it is");
    Check(ReadJump(reinterpret_cast<std::uintptr_t>(site)).first == 0, "no jump on it");

    // ViceX's stub in front of the game's own.
    std::uint8_t* const stub = m + 0x1000;
    const auto slot = [&](std::size_t at, std::uintptr_t value) { std::memcpy(stub + at, &value, sizeof(value)); };
    WriteScriptStub(stub, false);
    slot(kScriptCallSlot, reinterpret_cast<std::uintptr_t>(&FakeViceX));
    slot(kScriptBackSlot, reinterpret_cast<std::uintptr_t>(site) + sizeof(kPlayerPedStart));
    std::uint8_t mine[8];
    std::memcpy(mine, site, sizeof(mine));
    Relative(site, stub);
    Check(call(site) == 107 && g_viceX == 1, "ViceX's work, then the game's handler");
    std::memcpy(site, mine, sizeof(mine));

    // The host's detour, as its source writes it: a relay with its address, and a copy of what the jump covers.
    std::uint8_t* const relay = m + 0x2000;
    std::uint8_t* const copy = m + 0x2100;
    Absolute(relay, reinterpret_cast<std::uintptr_t>(&HostHandler));
    std::memcpy(copy, kPlayerPedStart, sizeof(kPlayerPedStart));
    Absolute(copy + sizeof(kPlayerPedStart), reinterpret_cast<std::uintptr_t>(site) + sizeof(kPlayerPedStart));
    g_gameHandler = reinterpret_cast<HandlerFn>(copy);
    Relative(site, relay);
    site[5] = site[6] = 0xCC;
    Check(call(site) == 107 && g_host == 1, "the host's code, then the game's handler");
    const HostJump jump = ReadJump(reinterpret_cast<std::uintptr_t>(site));
    Check(jump.first == reinterpret_cast<std::uintptr_t>(relay), "the jump leads to the relay");
    Check(jump.code == reinterpret_cast<std::uintptr_t>(&HostHandler), "and through it to the host's code");
    Check(InHostModule(jump.code), "which is in the process's program");
    Check(!InHostModule(reinterpret_cast<std::uintptr_t>(&GetTickCount64)), "a system library isn't the host");
    Check(!InHostModule(reinterpret_cast<std::uintptr_t>(relay)), "nor memory no module owns");

    // LarpMoreBetter's native engine keeps that address in a table of its own, before or behind the relay.
    for (const std::ptrdiff_t cell : {0x800, -0x800}) {
        const auto host = reinterpret_cast<std::uintptr_t>(&HostHandler);
        const auto rel = static_cast<std::int32_t>(cell - 6);
        std::uint8_t* const tableRelay = m + 0x3000;
        tableRelay[0] = 0xFF;
        tableRelay[1] = 0x25;
        std::memcpy(tableRelay + 2, &rel, sizeof(rel));
        std::memcpy(tableRelay + cell, &host, sizeof(host));
        std::uint8_t kept[5];
        std::memcpy(kept, site, sizeof(kept));
        Relative(site, tableRelay);
        const HostJump tabled = ReadJump(reinterpret_cast<std::uintptr_t>(site));
        Check(tabled.first == reinterpret_cast<std::uintptr_t>(tableRelay) && tabled.code == host, "a relay through a table leads to the host's code too");
        const int hosts = g_host;
        Check(call(site) == 107 && g_host == hosts + 1, "and it runs");
        g_host = hosts;
        std::memcpy(site, kept, sizeof(kept));
    }

    // ViceX in front of the host.
    std::memset(stub, 0, 0x100);
    WriteScriptStub(stub, true);
    slot(kScriptCallSlot, reinterpret_cast<std::uintptr_t>(&FakeViceX));
    slot(kScriptBackSlot, jump.first);
    std::memcpy(mine, site, sizeof(mine));
    Relative(site, stub);
    Check(call(site) == 107 && g_viceX == 2 && g_host == 2, "ViceX's work, the host's code, the game's handler, once each");
    slot(kScriptCallSlot, 0);
    Check(call(site) == 107 && g_viceX == 2 && g_host == 3, "with ViceX stopped, the host's and the game's");
    std::memcpy(site, mine, sizeof(mine));
    Check(call(site) == 107 && g_host == 4, "and the host's jump is back as it was");
    VirtualFree(m, 0, MEM_RELEASE);
}

// The functions ViceX calls: the game's own bytes, or the host's jump and the rest of them.
void HostFunctions() {
    using namespace vicex::gta6;
    const direct::FnSpec* spec = nullptr;
    for (int i = 0; i < direct::kFnCount; ++i) {
        if (direct::Specs()[i].fn == direct::Fn::LockEnter) spec = &direct::Specs()[i];
    }
    if (spec == nullptr) return Check(false, "the lock is in the list");
    std::vector<std::uint8_t> image(spec->rva + 0x1000, 0);
    std::uint8_t* const at = image.data() + spec->rva;
    std::size_t n = 0;
    for (const char* c = spec->code; *c != '\0'; c += c[2] == ' ' ? 3 : 2) at[n++] = static_cast<std::uint8_t>(std::strtoul(std::string(c, 2).c_str(), nullptr, 16));
    const GameImage game{reinterpret_cast<std::uintptr_t>(image.data()), static_cast<std::uint32_t>(image.size()), false};
    direct::Functions f;
    Check(f.Check(game, &FakeHost) == 1 && f.Has(direct::Fn::LockEnter) && f.Hosts().empty(), "the game's own lock");
    Relative(at, image.data());
    std::memset(at + 5, 0xCC, 7);
    Check(f.Check(game) == 0, "with a jump on it, not without asking whose");
    Check(f.Check(game, &FakeHost) == 1 && f.Has(direct::Fn::LockEnter) && f.Hosts() == "LockEnter", "the host's: used, and said");
    g_hostIsHere = false;
    Check(f.Check(game, &FakeHost) == 0 && f.Missing().find("LockEnter") != std::string::npos, "another mod's: left alone");
    g_hostIsHere = true;
    at[12] ^= 1;
    Check(f.Check(game, &FakeHost) == 0, "a jump before other code: left alone");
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

// Explosive ammo: which weapons fire shots, and when one just did.
void ShotGroups() {
    using vicex::gta6::GroupFiresShots;
    using vicex::gta6::Joaat;
    for (const char* gun : {"GROUP_PISTOL", "GROUP_REVOLVER", "GROUP_SMG", "GROUP_RIFLE", "GROUP_REPEATER", "GROUP_MG",
                            "GROUP_SHOTGUN", "GROUP_SNIPER", "GROUP_HEAVY"}) {
        Check(GroupFiresShots(Joaat(gun)), "a gun's shot counts");
    }
    Check(!GroupFiresShots(Joaat("GROUP_THROWN")), "a grenade thrown isn't a shot");
    Check(!GroupFiresShots(Joaat("GROUP_MELEE")) && !GroupFiresShots(Joaat("GROUP_UNARMED")), "nor a blow");
    Check(GroupFiresShots(0), "a group not known counts as before");

    using vicex::gta6::ShotTimeMoved;
    // The times a pistol and a rifle had in LarpCity 1.4.2 (AMD), read a few milliseconds after the shot.
    const auto moved = [](std::uint32_t was, std::uint32_t at, std::uint32_t now) {
        bool slow = false;
        return ShotTimeMoved(was, at, now, slow);
    };
    Check(moved(0x1eb5d, 0x1f0e7, 0x1f0f7) && moved(0x14a87, 0x15595, 0x155a5), "a shot just fired");
    Check(moved(0, 0x1eb5d, 0x1eb5d), "the weapon's first shot");
    Check(!moved(0x1eb5d, 0x1eb5d, 0x1ede3), "no shot since");
    Check(!moved(0x14a87, 0, 0x16062), "a weapon with no shot time (thrown, melee)");
    Check(!moved(0x1eb5d, 0x1f0e7, 0x232e7), "one of long ago");
    bool slow = false;
    Check(ShotTimeMoved(5000, 11600, 10000, slow) && slow, "a sniper rifle's shot, its next one 1.6 s away");
    Check(!ShotTimeMoved(11600, 11610, 11610, slow), "ready again is no shot");
    Check(ShotTimeMoved(11610, 13800, 12200, slow), "its next shot");
    slow = false;
    Check(ShotTimeMoved(5000, 5810, 5500, slow) && ShotTimeMoved(5810, 6120, 5825, slow), "310 ms between shots, one read late");
}

// The wardrobe's kinds: names once each, every type once, and the two catch-alls.
void WardrobeKinds() {
    using vicex::gta6::GameActions;
    bool unique = true, typesOnce = true, others = false, looks = false;
    std::vector<std::uint32_t> types;
    for (int i = 0; i < GameActions::kWardrobeKindCount; ++i) {
        const auto& k = GameActions::kWardrobeKinds[i];
        for (int j = 0; j < i; ++j) unique = unique && std::strcmp(k.label, GameActions::kWardrobeKinds[j].label) != 0;
        for (std::uint32_t t : k.types) {
            if (t == 0) continue;
            for (std::uint32_t seen : types) typesOnce = typesOnce && seen != t;
            types.push_back(t);
        }
        others = others || std::strcmp(k.label, "Other clothes") == 0;
        looks = looks || std::strcmp(k.label, "Other looks") == 0;
    }
    Check(GameActions::kWardrobeKindCount == 43, "the wardrobe has 43 kinds");
    Check(unique, "each wardrobe kind's name once");
    Check(typesOnce, "each catalog type in one wardrobe kind");
    Check(others && looks, "the wardrobe's catch-alls are there");
}

// The item kinds: names once each, and every class and type pair once.
void ItemKinds() {
    using vicex::gta6::GameActions;
    bool names = true, pairs = true;
    for (int i = 0; i < GameActions::kItemKindCount; ++i) {
        const auto& a = GameActions::kItemKinds[i];
        for (int j = 0; j < i; ++j) {
            const auto& b = GameActions::kItemKinds[j];
            names = names && std::strcmp(a.label, b.label) != 0;
            // One of a class' types, or the whole class, never both.
            pairs = pairs && !(a.itemClass == b.itemClass && (a.type == b.type || a.type == 0 || b.type == 0));
        }
    }
    Check(GameActions::kItemKindCount == 13, "there are 13 kinds of item");
    Check(names, "each item kind's name once");
    Check(pairs, "no item falls in two kinds");
}

// The vehicles and loadouts kept in the vicex folder.
void SavedLists() {
    using namespace vicex::gta6;
    std::vector<SavedSet> sets(10);
    sets[0] = {0x0F020235CF8C75C3ull, {0xA1B2C3D4u, 0x12u}};
    sets[9] = {0, {0xFFFFFFFFu}};
    sets[4] = {0xBE4BEFBBA7BE8A4Dull, {}};
    const std::vector<SavedSet> back = ReadSavedSets(WriteSavedSets(sets), 10);
    bool same = back.size() == 10;
    for (std::size_t i = 0; same && i < 10; ++i) same = back[i].model == sets[i].model && back[i].parts == sets[i].parts;
    Check(same, "saved vehicles and loadouts read back as they were written");
    const auto odd = ReadSavedSets("\r\nnothing\n0|1|2\n11|1|2\n-1|5|6\n3|AB|1,zz,2\r\n2|CD|\n4|12", 10);
    int kept = 0;
    for (const auto& set : odd) kept += set.Empty() ? 0 : 1;
    Check(kept == 2 && odd[2].model == 0xAB && odd[2].parts == std::vector<std::uint32_t>{1} && odd[1].model == 0xCD,
          "a saved list with broken lines keeps only the good ones");
    Check(ReadSavedSets("", 5).size() == 5, "no file yet: every place is there, empty");
    // loadout-parts.txt: three words for each part, far more than a vehicle has.
    std::vector<SavedSet> parts(5);
    for (std::uint32_t i = 1; i <= 900; ++i) parts[2].parts.push_back(i * 2654435761u);
    Check(ReadSavedSets(WriteSavedSets(parts), 5)[2].parts == parts[2].parts, "a loadout's 300 weapon parts read back whole");
}

// names.txt and records.txt.
void NamesAndRecords() {
    using namespace vicex::gta6;
    const PlaceNames names{{"outfit.10", "Beach"}, {"vehicle.3", "Race car"}};
    Check(ReadNames(WriteNames(names)) == names, "names read back as they were written");
    const PlaceNames odd = ReadNames("\r\nnothing\n=lost\nvehicle.1=\nvehicle.2=  A   b=c \r\nloadout.1=0123456789012345678901234567\n");
    Check(odd.size() == 2 && odd.at("vehicle.2") == "A b c" && odd.at("loadout.1").size() == 24, "names from a file are cleaned and cut");
    const std::string snow(9, 'a');
    Check(vicex::CleanName(snow + "\xE4\xBD\xA0\xE4\xBD\xA0\xE4\xBD\xA0\xE4\xBD\xA0\xE4\xBD\xA0\xE4\xBD\xA0").size() == 24, "a name is cut between characters");

    Records records;
    Check(KeepBest(records, "to100", 4.5, true) && !KeepBest(records, "to100", 4.6, true) && KeepBest(records, "to100", 4.2, true),
          "a time is a record when it's shorter");
    Check(KeepBest(records, "survive", 60, false) && !KeepBest(records, "survive", 59, false) && KeepBest(records, "survive", 61, false),
          "surviving longer is a record");
    Check(!KeepBest(records, "to200", 0, true) && !KeepBest(records, "to200", NAN, true), "nothing measured is no record");
    const Records back = ReadRecords(WriteRecords(records) + "x\n=3\nbad=-1\nworse=abc\n");
    Check(back.size() == 2 && std::fabs(back.at("to100") - 4.2) < 0.001 && back.at("survive") == 61, "records read back, broken lines left out");
    Check(ClockText(5) == "0:05" && ClockText(125.9) == "2:05" && ClockText(3725) == "1:02:05", "the clock's text");
}

void Chaos() {
    using namespace vicex::gta6;
    ChaosClock clock;
    int came = 0;
    for (int i = 0; i < 100 * 60; ++i) came += clock.Step(1.0 / 60, false, 30) ? 1 : 0;
    Check(came == 3, "every 30 seconds: three surprises in 100 seconds, none at once");
    const double left = clock.Left();
    for (int i = 0; i < 600; ++i) came += clock.Step(0.1, true, 30) ? 1 : 0;
    Check(came == 3 && clock.Left() == left, "a cutscene or a load doesn't count");
    clock.Step(0, false, 15);
    Check(clock.Left() <= 15, "a shorter time picked takes effect now");
    clock.Reset();
    Check(!clock.Step(500, false, 30) && clock.Left() > 28, "started again after a stall: from the beginning");

    Check(PickSurprise({false, false}, -1, 7) == -1, "nothing can come");
    Check(PickSurprise({false, true}, 1, 7) == 1, "the only one can come twice");
    bool never = true, all[4] = {};
    for (unsigned i = 0; i < 40; ++i) {
        const int pick = PickSurprise({true, true, false, true}, 1, i);
        never = never && pick != 1 && pick != 2;
        all[pick] = true;
    }
    Check(never && all[0] && all[3], "never the last one again, nor one that can't");

    Survival run;
    Check(run.Step(1, 5, false) == Survival::End::None && run.Seconds() == 0, "not started: no clock");
    run.Start();
    for (int i = 0; i < 20; ++i) run.Step(0.1, 0, false);
    Check(run.On() && !run.Chased() && run.Seconds() == 0, "the clock waits for the stars");
    run.Step(0.1, 5, false);
    for (int i = 0; i < 100; ++i) run.Step(0.1, i < 50 ? 5 : 3, false);
    Check(std::fabs(run.Seconds() - 10) < 0.01, "it runs while there are stars");
    Check(run.Step(0.1, 3, true) == Survival::End::Died && !run.On(), "dying ends it");
    run.Start();
    run.Step(0.1, 5, false);
    Check(run.Seconds() == 0 && run.Step(0.1, 0, false) == Survival::End::Escaped, "so does losing them");
    run.Start();
    Survival::End end = Survival::End::None;
    for (int i = 0; i < 80 && end == Survival::End::None; ++i) end = run.Step(0.1, 0, false);
    Check(end == Survival::End::NoStars, "the stars never come: said, not waited for");
}

// A car simulated at the menu's 60 looks a second, its place changing only
// with the game's own frames (45 a second), as in the game.
void Drag() {
    using namespace vicex::gta6;
    DragTimer timer;
    double x = 0, v = 0, t = 0, seenX = 0;
    unsigned done = 0;
    int game = 0;
    const auto play = [&](double seconds, double a, double most) {
        for (const double until = t + seconds; t < until;) {
            t += 1.0 / 60;
            const double from = v;
            v = std::max(0.0, std::min(most, v + a / 60));
            x += (from + v) / 2 / 60;
            if (static_cast<int>(t * 45) != game) {
                game = static_cast<int>(t * 45);
                seenX = x;
            }
            done |= timer.Step(t, {static_cast<float>(seenX), 0, 0});
        }
    };
    play(1, 0, 0);
    Check(timer.Ready() && !timer.Running(), "standing still: ready");
    play(12, 6, 70);  // 6 m/s2: 100 km/h at 4.63 s, 200 at 9.26 s, 400 m at 11.55 s
    const DragTimer::Run run = timer.Now();
    std::printf("      0-100 %.2f, 0-200 %.2f, 400 m %.2f at %.1f m/s\n", run.to100, run.to200, run.to400m, run.at400m);
    Check(std::fabs(run.to100 - 4.63) < 0.2, "0-100 within two tenths");
    Check(std::fabs(run.to200 - 9.26) < 0.2, "0-200 within two tenths");
    Check(std::fabs(run.to400m - 11.55) < 0.3, "400 m within three tenths");
    Check(done == (DragTimer::kTo100 | DragTimer::kTo200 | DragTimer::kTo400m), "each told once it's reached");
    done = 0;
    play(12, -9, 70);  // from 100 km/h: 42.9 m
    std::printf("      braking %.1f m, top %.1f m/s\n", timer.Now().brake, timer.Now().top);
    Check((done & DragTimer::kBraked) != 0 && std::fabs(timer.Now().brake - 42.9f) < 6.0f, "the stop from 100 is measured");
    Check(timer.Now().to100 == run.to100 && timer.Ready(), "the run stays on screen, ready for the next");

    // A teleport isn't a run.
    play(2, 6, 70);
    Check(timer.Running(), "off again");
    x += 5000;
    seenX = x;
    done = timer.Step(t += 1.0 / 60, {static_cast<float>(x), 0, 0});
    Check(done == 0 && !timer.Running() && timer.Now().to400m == 0.0, "a teleport ends the run without a time");
}

void Jumps() {
    using namespace vicex::gta6;
    JumpMeter meter;
    double t = 0;
    float x = 0;
    int landed = 0;
    const auto fly = [&](double seconds, float speed, float up, bool driving = true) {
        const double from = t;
        for (; t < from + seconds; t += 1.0 / 60) {
            const auto s = static_cast<float>(t - from);
            landed += meter.Step(t, {x + speed * s, 0, up * s - 4.9f * s * s}, true, driving) ? 1 : 0;
        }
        x += speed * static_cast<float>(seconds);
        landed += meter.Step(t, {x, 0, 0}, false, driving) ? 1 : 0;
    };
    fly(0.3, 30, 1);
    Check(landed == 0, "a bump isn't a jump");
    fly(2.0, 30, 9.8f);
    Check(landed == 1 && std::fabs(meter.Last().seconds - 2) < 0.05f && std::fabs(meter.Last().metres - 60) < 1.5f &&
              std::fabs(meter.Last().height - 4.9f) < 0.1f,
          "air time, length and height of a jump");
    fly(2.0, 30, 9.8f, false);
    fly(40, 50, 0);
    fly(2.0, 900, 0);
    Check(landed == 1, "on foot, in a plane or by teleport: not a jump");
}

void Cruise() {
    using namespace vicex::gta6;
    float held = 0, speed = 25;
    const float dt = 1.0f / 60;
    Check(CruiseChange(held, speed, true, true, false, 0, dt) == 0 && held == 25, "while you accelerate, it follows your speed");
    speed = 24;
    for (int i = 0; i < 60; ++i) speed += CruiseChange(held, speed, true, false, false, 0, dt);
    Check(std::fabs(speed - 25) < 0.001f, "let go: the speed is kept");
    Check(CruiseChange(held, 24, true, false, true, 0, dt) == 0 && held == 0, "the brake ends it");
    held = 25;
    Check(CruiseChange(held, 5, true, false, false, 0, dt) == 0 && held == 0, "so does a crash");
    held = 25;
    Check(CruiseChange(held, 20, false, false, false, 0, dt) == 0 && held == 0, "turned off, nothing is held");
    speed = 27.9f;
    speed += CruiseChange(held, speed, false, true, false, kKmh100, dt);
    Check(std::fabs(speed - kKmh100) < 0.001f, "the limiter stops at the limit");
    speed = 60;
    int looks = 0;
    for (; speed > kKmh100 + 0.001f && looks < 600; ++looks) speed += CruiseChange(held, speed, false, false, false, kKmh100, dt);
    Check(looks > 10 && looks < 200, "well over it, it slows down first");
    held = 50;
    CruiseChange(held, 27, true, false, false, kKmh100, dt);
    Check(held == kKmh100, "cruise control keeps to the limit");
}

void Scenes() {
    using namespace vicex::gta6;
    Scene scene;
    scene.at[0] = -123.4f, scene.at[1] = 567.8f, scene.at[2] = 12.3f;
    scene.objects.push_back({0x0F020235CF8C75C3ull, {-120.125f, 560.25f, 12.5f}, 90.0f, true});
    scene.objects.push_back({0x12ull, {1.0f, -2.0f, 3.0f}, -45.5f, false});
    const Scene back = ReadScene(WriteScene(scene));
    Check(back.objects.size() == 2 && back.objects[0].model == 0x0F020235CF8C75C3ull && back.objects[0].still &&
          std::fabs(back.objects[0].at[0] + 120.125f) < 0.001f && back.objects[1].model == 0x12 && !back.objects[1].still &&
          std::fabs(back.objects[1].heading + 45.5f) < 0.01f && std::fabs(back.at[1] - 567.8f) < 0.01f, "a scene reads back as it was");
    const Scene bad = ReadScene("object 0 1 2 3 4\nobject 12 1 2\nobject 12 nan 2 3 4\nobject 12 1e9 2 3 4\nobject zz 1 2 3 4\nat 1 2\nhello\nobject 12 1 2 3 400\r\n");
    Check(bad.objects.size() == 1 && std::fabs(bad.objects[0].heading - 40.0f) < 0.01f && bad.at[0] == 0.0f, "lines that aren't objects are left out");
    std::string many;
    for (int i = 0; i < 500; ++i) many += "object 12 1 2 3 4\n";
    Check(ReadScene(many).objects.size() == kMostSceneObjects && ReadScene("").objects.empty(), "a scene has a most");
}

// A vehicle that leans, behind the commands Flip upright uses. The game's own
// "on the ground" keeps the lean, as players saw.
struct LeaningCar {
    float upright = 1.0f, heading = 0.0f, noseX = 0.0f, noseY = 1.0f, z = 30.0f, ground = 29.4f;
    bool inAir = false;
    std::vector<std::uint64_t> missing;
    std::vector<std::uint64_t> order;

    bool operator()(std::uint64_t hash, std::initializer_list<std::uint64_t> args, std::uint64_t* out) {
        namespace up = vicex::gta6::upright;
        for (std::uint64_t m : missing) {
            if (m == hash) return false;
        }
        const std::uint64_t* a = args.begin();
        for (int i = 0; i < 4; ++i) out[i] = 0;
        Check(a[0] == 7 && a[1] == 8 ? true : hash == native::kGetGroundZAndNormal, "Flip upright: asked about your vehicle");
        if (hash == native::kIsEntityInAir) out[0] = inAir;
        else if (hash == up::kUprightValue) out[0] = up::Slot(upright);
        else if (hash == native::kGetEntityCoords) out[0] = up::Slot(100.0f) | up::Slot(200.0f) << 32, out[1] = up::Slot(z);
        else if (hash == native::kGetEntityHeading) out[0] = up::Slot(heading);
        else if (hash == native::kGetEntityForwardVector) out[0] = up::Slot(noseX) | up::Slot(noseY) << 32;
        else if (hash == native::kGetGroundZAndNormal) *reinterpret_cast<float*>(a[2]) = ground, out[0] = 1;
        else order.push_back(hash);
        if (hash == up::kSetEntityRotation) {
            Check(args.size() == 6 && a[2] == 0 && a[3] == 0, "Flip upright: turned level");
            upright = 1.0f;
            heading = 0.0f;
        }
        if (hash == native::kSetEntityHeading) heading = up::FromSlot(a[2]);
        if (hash == native::kSetEntityCoords) z = up::FromSlot(a[3]);
        if (hash == native::kSetVehicleOnGroundProperly) z = ground + 0.6f;
        return true;
    }
};

void FlipUpright() {
    namespace up = vicex::gta6::upright;
    using up::Result;
    const auto flip = [](LeaningCar& car) { return up::PutUpright(7, 8, 0.6f, car); };
    const std::vector<std::uint64_t> whole{up::kSetEntityRotation, native::kSetEntityHeading, native::kSetEntityCoords,
                                           native::kSetEntityVelocity, native::kSetVehicleOnGroundProperly};
    LeaningCar side;
    side.upright = 0.02f;
    side.noseX = -1.0f, side.noseY = 0.0f;
    side.heading = 270.0f;
    Check(flip(side) == Result::Turned && side.order == whole && side.upright == 1.0f, "on its side: turned level, lifted, stopped and set down");
    Check(std::fabs(side.heading - 90.0f) < 0.01f, "it keeps the way its nose pointed");
    LeaningCar roof;
    roof.upright = -1.0f;
    roof.inAir = true;  // no wheel touches the ground
    Check(flip(roof) == Result::Turned && roof.order == whole, "on its roof, though the game says it's in the air");
    LeaningCar plane;
    plane.upright = -1.0f, plane.inAir = true, plane.z = 300.0f;
    Check(flip(plane) == Result::InTheAir && plane.order == std::vector<std::uint64_t>{up::kSetEntityRotation, native::kSetEntityHeading} && plane.z == 300.0f,
          "a plane upside down is turned where it is, and not brought down");
    LeaningCar flying;
    flying.inAir = true, flying.z = 300.0f;
    Check(flip(flying) == Result::OnWheels && flying.order.empty(), "one flying level is left alone (Fix everything asks too)");
    LeaningCar fine;
    Check(flip(fine) == Result::OnWheels && fine.order == std::vector<std::uint64_t>{native::kSetVehicleOnGroundProperly}, "on its wheels: only set down, as before");
    LeaningCar nose;
    nose.upright = 0.0f, nose.noseX = 0.05f, nose.noseY = 0.05f, nose.heading = 120.0f;
    Check(flip(nose) == Result::Turned && nose.heading == 120.0f, "standing on its nose: the game's heading");
    LeaningCar old;
    old.upright = -1.0f;
    old.missing = {up::kSetEntityRotation};
    Check(flip(old) == Result::Unknown && old.order == std::vector<std::uint64_t>{native::kSetVehicleOnGroundProperly}, "without the turning command: as before");
    old.missing = {up::kUprightValue};
    Check(flip(old) == Result::Unknown && up::IsUpright(7, 8, old), "and without the leaning one");
    LeaningCar still;
    still.upright = 0.1f;
    Check(!up::IsUpright(7, 8, still) && up::IsUpright(7, 8, fine), "whether it stayed up");
}

// A vehicle behind the commands the autopilot uses, driven by the last order
// it was given until CLEAR_PED_TASKS takes it away. A simulation: what the
// real game does with each order can only be seen in the game.
struct DrivenCar {
    using Place = vicex::gta6::autodrive::Place;
    enum class Order { None, Route, Around, Place };
    Place at{0.0f, 0.0f, 10.0f}, waypoint{1000.0f, 0.0f, 0.0f}, road{980.0f, 0.0f, 12.0f}, to;
    bool hasWaypoint = true, seated = true, dead = false, boat = false;
    bool routeWorks = true, blocked = false;
    Order order = Order::None;
    bool pedals = true;  // yours: no order of the vehicle's own holds the accelerator and the brake
    int first = 0;
    float pace = 0.0f, speed = 0.0f;
    std::uint32_t flags = 0;
    int orders = 0, clears = 0;

    bool operator()(std::uint64_t hash, std::initializer_list<std::uint64_t> args, std::uint64_t* out) {
        namespace ad = vicex::gta6::autodrive;
        const std::uint64_t* a = args.begin();
        for (int i = 0; i < 4; ++i) out[i] = 0;
        if (hash == ad::kInSeat) out[0] = 1, out[1] = seated ? 2 : 0;
        else if (hash == ad::kModelIsBoat) out[0] = boat;
        else if (hash == native::kIsPedDeadOrDying) out[0] = dead;
        else if (hash == native::kGetEntitySpeed) out[0] = ad::Slot(speed);
        else if (hash == native::kGetEntityCoords) out[0] = at.Xy(), out[1] = ad::Slot(at.z);
        else if (hash == native::kIsWaypointActive) out[0] = hasWaypoint;
        else if (hash == native::kGetWaypointCoords) out[0] = waypoint.Xy(), out[1] = ad::Slot(waypoint.z);
        else if (hash == ad::kRoadNear) std::memcpy(reinterpret_cast<void*>(a[2]), &road, sizeof(road)), out[0] = 1;
        else if (hash == ad::kWander) {
            Check(args.size() == 7 && a[0] == 1 && a[1] == 2 && a[2] == 3 && a[3] == 4, "the autopilot drives you, in your vehicle");
            flags = static_cast<std::uint32_t>(a[5]);
            order = (flags & ad::kFollowRoute) != 0 ? Order::Route : Order::Around, pedals = false, first = 0;
            pace = ad::FromSlot(a[4]), ++orders;
        } else if (hash == ad::kDriveToCoord) {
            Check(args.size() == 12 && a[2] == 3 && a[3] == 4, "to a place, in your vehicle");
            to = {ad::FromSlot(a[4]), ad::FromSlot(a[4], 1), ad::FromSlot(a[5])};
            flags = static_cast<std::uint32_t>(a[9]);
            order = Order::Place, pedals = false, first = 0, pace = ad::FromSlot(a[6]), ++orders;
        } else if (hash == ad::kCruiseSpeed) pace = ad::FromSlot(a[2]);
        else if (hash == native::kClearPedTasks) order = Order::None, ++clears;
        else if (hash == ad::kClearVehicleOrders) Check(a[0] == 3 && a[1] == 4, "the orders taken away are your vehicle's"), ++first;
        else if (hash == ad::kClearVehicleControls) Check(a[0] == 3 && a[1] == 4 && first > 0, "the vehicle's first list of orders goes first"), pedals = true;
        else if (hash == native::kSetVehicleForwardSpeed) speed = ad::FromSlot(a[2]);
        return true;
    }
    void Move(float seconds) {
        if (order == Order::None) return;
        const bool goes = !blocked && (order != Order::Route || routeWorks);
        speed = goes ? pace : 0.0f;
        const Place end = order == Order::Place ? to : road;
        const float left = vicex::gta6::autodrive::Flat(at, end), step = speed * seconds;
        if (order == Order::Around || left < 0.01f) {
            at.y += step;
        } else {
            at.x += (end.x - at.x) / left * std::min(step, left);
            at.y += (end.y - at.y) / left * std::min(step, left);
        }
    }
};

void Autopilot() {
    namespace ad = vicex::gta6::autodrive;
    using ad::Event;
    using ad::Goal;
    const std::uint64_t me[2] = {1, 2}, car[2] = {3, 4}, other[2] = {5, 6}, none[2] = {};
    struct Trip {
        ad::Driver driver;
        ad::Style style;
        unsigned long long now = 1000;
        bool yours = false;
        std::vector<Event> told;
        Event Run(DrivenCar& c, const std::uint64_t* me, const std::uint64_t* car, float seconds) {
            for (float t = 0.0f; t < seconds && driver.On(); t += 0.05f) {
                c.Move(0.05f);
                now += 50;
                const Event e = driver.Step(style, me, car, yours, now, c);
                if (e != Event::None) told.push_back(e);
            }
            return told.empty() ? Event::None : told.back();
        }
    };
    {
        DrivenCar c;
        Trip t;
        Check(t.driver.Start(Goal::Waypoint, t.style, me, car, t.now, c) == Event::Going && c.order == DrivenCar::Order::Route && c.orders == 1,
              "Autopilot: along the map's route first");
        Check(t.Run(c, me, car, 20.0f) == Event::None && c.at.x > 400.0f && c.orders == 1, "one order is enough while it gets closer");
        t.style.speed = 50.0f;
        t.Run(c, me, car, 1.0f);
        Check(c.pace == 50.0f && c.orders == 1, "another speed doesn't start it over");
        Check(t.Run(c, me, car, 60.0f) == Event::Arrived && !t.driver.On() && c.speed == 0.0f && c.clears == 1 && c.pedals && c.at.x > 960.0f && c.at.x < 985.0f,
              "it slows down, stops there and says so");
    }
    {
        DrivenCar c;
        c.routeWorks = false;  // what the player saw: the order is taken and nothing moves, in the calm style
        Trip t;
        t.driver.Start(Goal::Waypoint, t.style, me, car, t.now, c);
        Check(t.Run(c, me, car, 6.0f) == Event::OtherWay && c.order == DrivenCar::Order::Place && c.to.x == 980.0f,
              "standing still: the road by the waypoint instead");
        Check(t.Run(c, me, car, 90.0f) == Event::Arrived, "and it gets there");
    }
    {
        DrivenCar c;
        c.blocked = true;
        Trip t;
        t.style.patient = false;
        t.driver.Start(Goal::Waypoint, t.style, me, car, t.now, c);
        Check(t.Run(c, me, car, 120.0f) == Event::Stuck && !t.driver.On() && c.order == DrivenCar::Order::None && t.told.size() <= 4,
              "nothing gets it through: it says so and lets go");
    }
    {
        DrivenCar c;
        Trip t;
        t.driver.Start(Goal::Waypoint, t.style, me, car, t.now, c);
        t.Run(c, me, car, 5.0f);
        c.blocked = true;
        Check(t.Run(c, me, car, 20.0f) == Event::None && c.orders == 1, "calm: a red light isn't being stuck");
        Check(t.Run(c, me, car, 10.0f) == Event::OtherWay && c.orders == 2, "for ever, it is");
    }
    {
        DrivenCar c;
        c.road = {980.0f, 0.0f, 12.0f};
        Trip t;
        t.driver.Start(Goal::Around, t.style, me, car, t.now, c);
        Check(c.order == DrivenCar::Order::Around && (c.flags & ad::kFollowRoute) == 0, "Cruise around: no route");
        Check(t.Run(c, me, car, 300.0f) == Event::None && t.driver.On() && c.orders == 1, "with no end");
        t.yours = true;
        Check(t.Run(c, me, car, 0.1f) == Event::YouDrive && !t.driver.On() && c.order == DrivenCar::Order::None && c.pedals, "a driving key ends it at once, with its pedals");
    }
    {
        DrivenCar c;
        Trip t;
        t.yours = true;  // W still held from driving
        t.driver.Start(Goal::Around, t.style, me, car, t.now, c);
        Check(t.Run(c, me, car, 2.0f) == Event::None, "a key held from before doesn't end it at once");
        t.yours = false;
        t.Run(c, me, car, 0.1f);
        t.yours = true;
        Check(t.Run(c, me, car, 0.1f) == Event::YouDrive, "pressed again, it does");
        Trip held;
        held.yours = true;
        held.driver.Start(Goal::Around, held.style, me, car, held.now, c);
        Check(held.Run(c, me, car, 4.0f) == Event::YouDrive, "nor for ever");
    }
    {
        DrivenCar c;
        Trip t;
        t.driver.Start(Goal::Around, t.style, me, car, t.now, c);
        t.driver.End(me, none, c);
        Check(!t.driver.On() && c.order == DrivenCar::Order::None && c.pedals, "Stop autopilot ends it, and gives the pedals back");
        c.pedals = false, c.first = 0;
        t.driver.End(me, car, c);
        Check(c.pedals, "also when it's off: the order may be another mod's");
        t.driver.End(me, none, c);
        t.driver.Start(Goal::Around, t.style, me, car, t.now, c);
        c.seated = false;
        Check(t.Run(c, me, car, 1.0f) == Event::LeftSeat && c.order == DrivenCar::Order::None, "leaving the seat too");
        c.seated = true;
        t.told.clear();
        t.driver.Start(Goal::Around, t.style, me, car, t.now, c);
        Check(t.Run(c, me, none, 1.0f) == Event::LeftSeat && c.order == DrivenCar::Order::None && c.pedals, "and leaving the vehicle, which doesn't drive on alone");
        t.told.clear();
        t.driver.Start(Goal::Around, t.style, me, car, t.now, c);
        Check(t.Run(c, me, other, 1.0f) == Event::LeftSeat, "and another vehicle");
        t.told.clear();
        t.driver.Start(Goal::Around, t.style, me, car, t.now, c);
        c.dead = true;
        Check(t.Run(c, me, car, 1.0f) == Event::None && !t.driver.On() && c.pedals, "and dying, without a word");
    }
    {
        DrivenCar c;
        Trip t;
        t.driver.Start(Goal::Waypoint, t.style, me, car, t.now, c);
        t.Run(c, me, car, 5.0f);
        c.waypoint = {0.0f, 800.0f, 0.0f}, c.road = {0.0f, 790.0f, 10.0f};
        t.Run(c, me, car, 1.0f);
        Check(c.orders == 2 && t.driver.On(), "a waypoint that moves is followed");
        c.hasWaypoint = false;
        Check(t.Run(c, me, car, 1.0f) == Event::WaypointGone && c.order == DrivenCar::Order::None, "one taken away far off ends it");
    }
    {
        DrivenCar c;
        Trip t;
        t.driver.Start(Goal::Waypoint, t.style, me, car, t.now, c);
        while (t.driver.On() && c.at.x < 930.0f) t.Run(c, me, car, 0.1f);
        c.hasWaypoint = false;
        Check(t.Run(c, me, car, 10.0f) == Event::Arrived, "one the game takes away on the last stretch is an arrival");
    }
    {
        DrivenCar c;
        Trip t;
        t.style = {28.0f, 786468u | 4194304u, true, false};
        t.driver.Start(Goal::Waypoint, t.style, me, car, t.now, c);
        Check(c.order == DrivenCar::Order::Place && c.to.x == 1000.0f, "Off-road: straight at the waypoint");
        t.Run(c, me, car, 2.0f);
        t.style = {28.0f, 786603u, false, true};
        t.Run(c, me, car, 0.2f);
        Check(c.orders == 1, "another style waits for the menu to stop on it");
        t.Run(c, me, car, 1.0f);
        Check(c.orders == 2 && c.order == DrivenCar::Order::Route && c.flags == (786603u | ad::kFollowRoute), "then it's asked for once, by road");
    }
    {
        DrivenCar c;
        ad::Driver d;
        Check(d.Start(Goal::Waypoint, {}, me, none, 1, c) == Event::NoSeat, "on foot it doesn't start");
        c.seated = false;
        Check(d.Start(Goal::Around, {}, me, car, 1, c) == Event::NoSeat, "nor as a passenger");
        c.seated = true, c.boat = true;
        Check(d.Start(Goal::Around, {}, me, car, 1, c) == Event::NotACar, "nor in a boat");
        c.boat = false, c.hasWaypoint = false;
        Check(d.Start(Goal::Waypoint, {}, me, car, 1, c) == Event::NoWaypoint, "nor without a waypoint");
        c.hasWaypoint = true, c.waypoint = {5.0f, 5.0f, 0.0f};
        Check(d.Start(Goal::Waypoint, {}, me, car, 1, c) == Event::AlreadyThere && !d.On() && c.orders == 0, "nor when you're there");
    }
}

// Remove tracker: waits for the vehicle's parts, and never says it's gone without looking.
void Trackers() {
    using W = TrackerWork;
    using R = W::Result;
    // A vehicle just made: no list, then one that grows, then still.
    W fresh;
    Check(fresh.Next({0, 0}) == W::Do::Wait && fresh.Next({0, 0}) == W::Do::Wait, "no parts yet: waits");
    Check(fresh.Next({12, 0}) == W::Do::Wait && fresh.Next({31, 1}) == W::Do::Wait, "its parts still coming: waits");
    Check(fresh.Next({31, 1}) == W::Do::TakeOff, "then the game's own removal");
    Check(fresh.Next({30, 0}) == W::Do::Wait, "a part less: looks once more");
    Check(fresh.Next({30, 0}) == W::Do::End && fresh.Ended() == R::Removed && fresh.Found() == 1, "gone, seen gone");
    Check(fresh.Next({30, 1}) == W::Do::End && fresh.Ended() == R::Removed, "ended is ended");
    // The game's removal did nothing (it faulted before, or won't be called).
    W old;
    old.Next({30, 2});
    Check(old.Next({30, 2}) == W::Do::TakeOff && old.Next({30, 2}) == W::Do::TakeOffOld, "still there: the other way");
    old.Next({28, 0});
    Check(old.Next({28, 0}) == W::Do::End && old.Ended() == R::Removed && old.Found() == 2, "both off");
    W stuck;
    int looks = 0;
    while (stuck.Next({30, 1}) != W::Do::End && looks < 1000) ++looks;
    Check(stuck.Ended() == R::Stuck && looks < 20, "won't come off: says so, soon");
    W none;
    none.Next({30, 0});
    Check(none.Next({30, 0}) == W::Do::End && none.Ended() == R::NoTracker, "none on it: says so");
    W gone;
    looks = 0;
    while (gone.Next({-1, 0}) != W::Do::End && looks < 1000) ++looks;
    Check(gone.Ended() == R::NoList && looks == W::kMostBlind - 1, "the vehicle went away: gives up");
    W restless;  // a list that never settles doesn't hold it forever
    looks = 0;
    while (restless.Next({10 + looks % 2, 1}) == W::Do::Wait && looks < 1000) ++looks;
    Check(looks <= W::kMostMoving, "a list that keeps changing isn't waited for forever");
}

// vicex\vehicle-pictures.bin, whole and broken.
void Pictures() {
    const auto file = std::filesystem::temp_directory_path() / "vicex-actions-test-pictures.bin";
    const auto write = [&](std::uint32_t count, std::vector<std::array<std::uint64_t, 3>> entries, const std::string& body, const char* magic = "VXPICS01") {
        std::ofstream out(file, std::ios::binary);
        const std::uint32_t none = 0;
        out.write(magic, 8);
        out.write(reinterpret_cast<const char*>(&count), 4);
        out.write(reinterpret_cast<const char*>(&none), 4);
        for (const auto& e : entries) {
            const std::uint32_t at = static_cast<std::uint32_t>(e[1]), size = static_cast<std::uint32_t>(e[2]);
            out.write(reinterpret_cast<const char*>(&e[0]), 8);
            out.write(reinterpret_cast<const char*>(&at), 4);
            out.write(reinterpret_cast<const char*>(&size), 4);
        }
        out << body;
    };
    PicturePack pack;
    write(2, {{5, 48, 3}, {0xFF00000000000001ull, 51, 2}}, "abcde");
    const auto text = [&](std::uint64_t key) { const auto b = pack.Read(key); return std::string(b.begin(), b.end()); };
    Check(pack.Open(file) && pack.Count() == 2 && pack.Has(5) && !pack.Has(6), "the pack's list");
    Check(text(5) == "abc" && text(0xFF00000000000001ull) == "de" && text(6).empty(), "each picture's own bytes");
    write(2, {{5, 48, 3}, {6, 51, 3}}, "abcde");
    Check(!pack.Open(file) && pack.Count() == 0 && !pack.Has(5), "one that ends past the file: none used");
    write(2, {{6, 48, 3}, {5, 51, 2}}, "abcde");
    Check(!pack.Open(file), "out of order: none used");
    write(900000, {{5, 48, 3}}, "abcde");
    Check(!pack.Open(file), "a count the file can't hold");
    write(1, {{5, 32, 3}}, "abcde", "JUNKJUNK");
    Check(!pack.Open(file), "another kind of file");
    std::filesystem::remove(file);
    Check(!pack.Open(file) && pack.Read(5).empty(), "no file");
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
    Faults();
    Refusals();
    ScriptTasks();
    ScriptPaths();
    HostJumps();
    HostFunctions();
    LockRelease();
    Names();
    CrimeStats();
    StatMapWalk();
    Aim();
    ShotGroups();
    WardrobeKinds();
    ItemKinds();
    SavedLists();
    Scenes();
    NamesAndRecords();
    Chaos();
    Drag();
    Jumps();
    Cruise();
    FlipUpright();
    Trackers();
    Pictures();
    Autopilot();
    std::printf(g_failures == 0 ? "all passed\n" : "%d failed\n", g_failures);
    return g_failures == 0 ? 0 : 1;
}
