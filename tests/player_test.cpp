// The player (src/gta6/GamePlayer.cpp).
//
//   player_test
//
// Checks positions in 32 m cells, the search for the code that reads the
// pointer to the player, then the player against a stand-in in this
// process: this exe stands in for the game's image, with the code in a
// section of its own, and the player's object, component and physics body
// are structures here.
#include <windows.h>

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "gta6/GameMemory.h"
#include "gta6/GamePlayer.h"

namespace {

int g_failures = 0;

void Check(bool ok, const char* what) {
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++g_failures;
}

bool Near(float a, float b, float tolerance = 0.002f) { return std::fabs(a - b) <= tolerance; }

using vicex::gta6::CellPosition;
using vicex::gta6::FromWorld;
using vicex::gta6::GamePlayer;
using vicex::gta6::PlayerSearch;
using vicex::gta6::ToWorld;

// The code that copies the player's position, as the game has it, with its
// pointer's offset filled in by Point.
constexpr std::uint8_t kCode[] = {
    0x48, 0x8B, 0x35, 0, 0, 0, 0,                    // mov rsi,[player]
    0x48, 0x85, 0xF6,                                // test rsi,rsi
    0x74, 0x72,                                      // je ...
    0xC5, 0xF8, 0x28, 0x46, 0x70,                    // vmovaps xmm0,[rsi+70h]
    0x48, 0x89, 0xCB,                                // mov rbx,rcx
    0x48, 0x8D, 0x8C, 0x24, 0xF0, 0x00, 0x00, 0x00,  // lea rcx,[rsp+0F0h]
};

#pragma section(".vxply", read, execute)
__declspec(allocate(".vxply")) std::uint8_t g_code[64] = {0xCC};

alignas(8) volatile std::uint64_t g_playerPointer = 0;

// Copies kCode to `out` at `at`, pointing it at codeRva + at + 7 + rel.
void Place(std::uint8_t* out, std::size_t at, std::int32_t rel) {
    std::memcpy(out + at, kCode, sizeof(kCode));
    std::memcpy(out + at + 3, &rel, sizeof(rel));
}

void Cells() {
    const CellPosition a = FromWorld(-6568.525f, 3615.03f, 4.727f);
    Check(a.cellX == -205 && a.cellY == 113, "the nearest cell");
    Check(std::fabs(a.x) <= 16.0f && std::fabs(a.y) <= 16.0f, "what's left is within half a cell");
    float x = 0, y = 0, z = 0;
    ToWorld(a, x, y, z);
    Check(Near(x, -6568.525f) && Near(y, 3615.03f) && Near(z, 4.727f), "back to the world position");
    // As the game had it: local -19.535 in cell -203 is the same place as 12.465 in cell -204.
    CellPosition game;
    game.x = -19.535f;
    game.y = 15.983f;
    game.z = 4.88f;
    game.cellX = -203;
    game.cellY = 112;
    ToWorld(game, x, y, z);
    Check(Near(x, -6515.535f) && Near(y, 3599.983f), "a position the game kept outside half a cell");
}

void Search() {
    std::uint8_t code[200] = {};
    PlayerSearch found;
    Place(code, 40, 0x1000);
    found.Scan(code, sizeof(code), 0x2000);
    Check(found.Found() && found.global == 0x2000 + 40 + 7 + 0x1000, "found, and the pointer's place worked out");

    PlayerSearch twice;
    Place(code, 120, 0x1000 - 80);  // 80 bytes on, the same pointer
    twice.Scan(code, sizeof(code), 0x2000);
    Check(twice.Found() && twice.global == 0x2000 + 40 + 7 + 0x1000, "twice, pointing at the same place");

    PlayerSearch conflict;
    Place(code, 120, 0x2000);
    conflict.Scan(code, sizeof(code), 0x2000);
    Check(!conflict.Found() && conflict.conflict, "twice, pointing at different places, isn't found");

    std::uint8_t lookalike[64] = {};
    Place(lookalike, 8, 0x100);
    lookalike[8 + 16] = 0x60;  // vmovaps xmm0,[rsi+60h]
    PlayerSearch none;
    none.Scan(lookalike, sizeof(lookalike), 0x2000);
    Check(!none.Found(), "a look-alike reading another field isn't");

    std::uint8_t cut[sizeof(kCode) - 1];
    std::memcpy(cut, kCode, sizeof(cut));
    PlayerSearch shortScan;
    shortScan.Scan(cut, sizeof(cut), 0x2000);
    Check(!shortScan.Found(), "code cut off isn't");
}

// The player's object, its component and its physics body, laid out as in the game.
struct alignas(16) Fake {
    std::uint8_t player[0x100] = {};
    std::uint8_t component[0x100] = {};
    std::uint8_t body[0x200] = {};
};

template <typename T>
void Put(std::uint8_t* object, std::size_t offset, const T& value) {
    std::memcpy(object + offset, &value, sizeof(T));
}

template <typename T>
T Get(const std::uint8_t* object, std::size_t offset) {
    T value{};
    std::memcpy(&value, object + offset, sizeof(T));
    return value;
}

void Wire(Fake& f) {
    Put<std::uint64_t>(f.player, 0x38, reinterpret_cast<std::uintptr_t>(f.component));
    Put<std::uint64_t>(f.component, 0x48, reinterpret_cast<std::uintptr_t>(f.player));
    Put<std::uint64_t>(f.component, 0x20, reinterpret_cast<std::uintptr_t>(f.body));
    Put<std::uint64_t>(f.body, 0x08, reinterpret_cast<std::uintptr_t>(f.component));
    // Facing north-east, the forward row at +0x50.
    const float forward[4] = {0.7071068f, 0.7071068f, 0.0f, -0.058f};
    Put(f.player, 0x50, forward);
    // The same place three ways: the object at hip height, the body at the
    // feet, in different cells.
    CellPosition player;
    player.x = -8.525f;
    player.y = 31.032f;
    player.z = 4.727f;
    player.cellX = -205;
    player.cellY = 112;
    Put(f.player, 0x70, player);
    Put(f.component, 0x80, player);
    CellPosition body = FromWorld(-6568.525f, 3615.032f, 3.785f);
    body.cellX = static_cast<std::int16_t>(body.cellX + 1);  // the game's cells lag behind
    body.x -= 32.0f;
    Put(f.body, 0xC0, body);
}

void World(const std::uint8_t* object, std::size_t offset, float& x, float& y, float& z) {
    ToWorld(Get<CellPosition>(object, offset), x, y, z);
}

void Player() {
    static Fake f;
    Wire(f);
    GamePlayer player;
    float x = 0, y = 0, z = 0;
    Check(!player.Position(x, y, z), "no position before it's located");

    g_playerPointer = 0;
    player.UseGlobal(reinterpret_cast<std::uintptr_t>(&g_playerPointer));
    Check(!player.Position(x, y, z), "no position while there's no player (before a story)");
    Check(!player.MoveBy(1, 1, 1), "no move while there's no player");

    g_playerPointer = reinterpret_cast<std::uintptr_t>(f.player);
    Check(player.Position(x, y, z) && Near(x, -6568.525f) && Near(y, 3615.032f) && Near(z, 4.727f),
          "the position, in the world");
    float fx = 0, fy = 0;
    Check(player.Facing(fx, fy) && Near(fx, 0.7071f) && Near(fy, 0.7071f), "which way the player faces");

    Check(player.MoveBy(100.0f, -50.0f, 2.0f), "moved");
    World(f.player, 0x70, x, y, z);
    Check(Near(x, -6468.525f, 0.01f) && Near(y, 3565.032f, 0.01f) && Near(z, 6.727f), "the object moved");
    World(f.component, 0x80, x, y, z);
    Check(Near(x, -6468.525f, 0.01f) && Near(y, 3565.032f, 0.01f) && Near(z, 6.727f), "the component moved");
    World(f.body, 0xC0, x, y, z);
    Check(Near(x, -6468.525f, 0.01f) && Near(y, 3565.032f, 0.01f) && Near(z, 5.785f),
          "the physics body moved, keeping its own height");
    const auto cell = Get<CellPosition>(f.player, 0x70);
    Check(std::fabs(cell.x) <= 16.0f && std::fabs(cell.y) <= 16.0f, "each one put in its nearest cell");
    Check(Get<float>(f.player, 0x5C) == -0.058f, "the matrix's other rows left alone");

    // A body that doesn't point back: nothing moves.
    Put<std::uint64_t>(f.body, 0x08, 0x1234);
    const auto before = Get<CellPosition>(f.player, 0x70);
    Check(!player.MoveBy(10, 0, 0), "a physics body that doesn't point back: no move");
    const auto after = Get<CellPosition>(f.player, 0x70);
    Check(std::memcmp(&before, &after, sizeof(before)) == 0, "and nothing written");
    Wire(f);

    // A component that belongs to someone else.
    Put<std::uint64_t>(f.component, 0x48, 0x5678);
    Check(!player.MoveBy(10, 0, 0), "a component that doesn't point back: no move");
    Wire(f);

    // Garbage where the position should be.
    CellPosition bad;
    bad.x = NAN;
    Put(f.component, 0x80, bad);
    Check(!player.MoveBy(10, 0, 0), "a position that isn't a number: no move");
    Check(!player.MoveBy(NAN, 0, 0), "a move by something that isn't a number: no move");
}

void Locate() {
    // This exe stands in for the game's image: the code is in .vxply,
    // pointing at g_playerPointer.
    const auto base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    vicex::gta6::GameImage image;
    image.base = base;
    image.size = nt->OptionalHeader.SizeOfImage;

    DWORD old = 0;
    VirtualProtect(g_code, sizeof(g_code), PAGE_EXECUTE_READWRITE, &old);
    const std::size_t at = 8;
    const auto end = reinterpret_cast<std::intptr_t>(g_code + at + 7);
    const auto rel = static_cast<std::int32_t>(reinterpret_cast<std::intptr_t>(&g_playerPointer) - end);
    Place(g_code, at, rel);
    VirtualProtect(g_code, sizeof(g_code), old, &old);

    GamePlayer player;
    Check(player.Locate(image), "located in the image's code");
    Check(player.Global() == reinterpret_cast<std::uintptr_t>(&g_playerPointer), "at the pointer to the player");

    vicex::gta6::GameImage none;
    GamePlayer missing;
    Check(!missing.Locate(none) && !missing.Located(), "no image, no player");
}

// Reads of the game's memory (GameMemory.cpp): a region found readable is
// remembered and read straight, and memory freed after that fails the read
// instead of faulting, and is read through the slow path again after.
void Reads() {
    void* page = VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    Check(page != nullptr, "a page to read");
    if (page == nullptr) return;
    auto* bytes = static_cast<std::uint32_t*>(page);
    bytes[0] = 0x11223344;
    bytes[1] = 0x55667788;
    const auto at = reinterpret_cast<std::uintptr_t>(page);
    std::uint32_t got[2] = {};
    Check(vicex::gta6::ReadMemory(at, got, 8) == 8 && got[0] == 0x11223344 && got[1] == 0x55667788, "the first read");
    bytes[1] = 0x99AABBCC;
    std::uint32_t again = 0;
    Check(vicex::gta6::ReadMemory(at + 4, &again, 4) == 4 && again == 0x99AABBCC, "a read from the remembered region");
    VirtualFree(page, 0, MEM_RELEASE);
    std::uint32_t gone = 0xFFFFFFFF;
    Check(vicex::gta6::ReadMemory(at, &gone, 4) == 0 && gone == 0, "freed memory: nothing read, no fault");
    Check(vicex::gta6::ReadMemory(at, &gone, 4) == 0, "and still nothing the next time");

    // A guarded page is left alone, guard and all: the host guards some memory to see the game's writes.
    constexpr std::size_t kBig = std::size_t{512} << 20;
    auto* big = static_cast<std::uint8_t*>(VirtualAlloc(nullptr, kBig, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    Check(big != nullptr, "512 MB, as big as one of the game's heaps");
    if (big != nullptr) {
        for (std::size_t i = 0; i < kBig; i += 4096) big[i] = static_cast<std::uint8_t>(i >> 12);
        const auto bigAt = reinterpret_cast<std::uintptr_t>(big);
        DWORD was = 0;
        VirtualProtect(big + 0x5000, 0x1000, PAGE_READWRITE | PAGE_GUARD, &was);
        std::uint8_t two[0x2000] = {};
        Check(vicex::gta6::ReadMemory(bigAt + 0x4000, two, sizeof(two)) == 0x1000 && two[0] == 4 && two[0x1000] == 0,
              "a read across a guarded page gets only the page before");
        Check(!vicex::gta6::WriteMemory(bigAt + 0x5000, two, 4), "a guarded page isn't written");
        MEMORY_BASIC_INFORMATION guarded{};
        VirtualQuery(big + 0x5000, &guarded, sizeof(guarded));
        Check((guarded.Protect & PAGE_GUARD) != 0, "and its guard is still there");
        VirtualProtect(big + 0x9000, 0x1000, PAGE_READONLY, &was);
        Check(vicex::gta6::ReadMemory(bigAt + 0x9000, two, 1) == 1 && two[0] == 9, "a read-only page is read");
        Check(!vicex::gta6::WriteMemory(bigAt + 0x8FFE, two, 4), "a write that runs into it isn't done");
        Check(big[0x8FFE] == 0 && big[0x8FFF] == 0, "not even its first half");
        const std::uint32_t value = 0xA1B2C3D4;
        std::uint32_t back = 0;
        Check(vicex::gta6::WriteMemory(bigAt + 0x20FFE, &value, 4) && vicex::gta6::ReadMemory(bigAt + 0x20FFE, &back, 4) == 4 && back == value,
              "a write across two pages, and back");
        // Each in a block of its own, so nothing is remembered: what a frame paid for a first read.
        // VirtualQuery alone takes about 1 ms each here (5 ms in 2 GB); 200 of them were 200 ms.
        LARGE_INTEGER rate{}, from{}, to{};
        QueryPerformanceFrequency(&rate);
        QueryPerformanceCounter(&from);
        int good = 0;
        for (int i = 1; i <= 200; ++i) good += vicex::gta6::ReadMemory(bigAt + i * 0x200000ull, two, 1) == 1;
        QueryPerformanceCounter(&to);
        const double ms = static_cast<double>(to.QuadPart - from.QuadPart) * 1000.0 / static_cast<double>(rate.QuadPart);
        std::printf("      200 first reads in 512 MB: %.2f ms\n", ms);
        Check(good == 200 && ms < 20.0, "first reads in a big region don't stall");
        VirtualFree(big, 0, MEM_RELEASE);
    }
    std::uint32_t none = 1;
    Check(vicex::gta6::ReadMemory(0x10, &none, 4) == 0, "an address nothing is at");
}

}  // namespace

int main() {
    Cells();
    Search();
    Player();
    Locate();
    Reads();
    std::printf(g_failures == 0 ? "all passed\n" : "%d failed\n", g_failures);
    return g_failures == 0 ? 0 : 1;
}
