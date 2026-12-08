#include "gta6/GamePlayer.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <vector>

namespace vicex::gta6 {

namespace {

// The player's object, its component and its physics body (build 1.0.2.1).
constexpr std::uintptr_t kPlayerComponent = 0x38;    // player -> component
constexpr std::uintptr_t kComponentPlayer = 0x48;    // component -> player, back
constexpr std::uintptr_t kComponentBody = 0x20;      // component -> physics body
constexpr std::uintptr_t kBodyComponent = 0x08;      // physics body -> component, back
constexpr std::uintptr_t kPlayerForward = 0x50;      // the matrix's forward row
constexpr std::uintptr_t kPlayerPosition = 0x70;
constexpr std::uintptr_t kComponentPosition = 0x80;
constexpr std::uintptr_t kBodyPosition = 0xC0;

// Cells as far out as a map could reach: 2,000 cells is 64 km.
constexpr int kMaxCell = 2000;

// mov rsi,[rip+rel32] / test rsi,rsi / je rel8 / vmovaps xmm0,[rsi+70h] /
// mov rbx,rcx / lea rcx,[rsp+0F0h]
constexpr std::uint8_t kCopyPosition[] = {
    0x48, 0x8B, 0x35, 0, 0, 0, 0,                    // mov rsi,[player]
    0x48, 0x85, 0xF6,                                // test rsi,rsi
    0x74, 0,                                         // je ...
    0xC5, 0xF8, 0x28, 0x46, 0x70,                    // vmovaps xmm0,[rsi+70h]
    0x48, 0x89, 0xCB,                                // mov rbx,rcx
    0x48, 0x8D, 0x8C, 0x24, 0xF0, 0x00, 0x00, 0x00,  // lea rcx,[rsp+0F0h]
};
// Bytes that may be anything: the pointer's offset and the jump's.
bool Wild(std::size_t i) { return (i >= 3 && i < 7) || i == 11; }

bool Matches(const std::uint8_t* at) {
    for (std::size_t i = 0; i < sizeof(kCopyPosition); ++i) {
        if (!Wild(i) && at[i] != kCopyPosition[i]) return false;
    }
    return true;
}

template <typename T>
bool ReadValue(std::uintptr_t address, T& out) {
    return ReadMemory(address, &out, sizeof(T)) == sizeof(T);
}

bool ReadPointer(std::uintptr_t address, std::uintptr_t& out) {
    std::uint64_t value = 0;
    if (!ReadValue(address, value)) return false;
    out = static_cast<std::uintptr_t>(value);
    return out != 0;
}

bool Sane(const CellPosition& p) {
    return std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z) && std::fabs(p.x) < 1000.0f &&
           std::fabs(p.y) < 1000.0f && std::fabs(p.z) < 100000.0f && std::abs(p.cellX) <= kMaxCell &&
           std::abs(p.cellY) <= kMaxCell;
}

// The position at address, moved by (dx, dy, dz) and put in its nearest cell.
bool Moved(std::uintptr_t address, float dx, float dy, float dz, CellPosition& out) {
    CellPosition now;
    if (!ReadValue(address, now) || !Sane(now)) return false;
    float x = 0.0f, y = 0.0f, z = 0.0f;
    ToWorld(now, x, y, z);
    out = FromWorld(x + dx, y + dy, z + dz);
    return Sane(out);
}

}  // namespace

void ToWorld(const CellPosition& at, float& x, float& y, float& z) {
    x = at.x + kCellMeters * static_cast<float>(at.cellX);
    y = at.y + kCellMeters * static_cast<float>(at.cellY);
    z = at.z;
}

CellPosition FromWorld(float x, float y, float z) {
    CellPosition at;
    const auto cell = [](float v) {
        const long n = std::lround(v / kCellMeters);
        return static_cast<std::int16_t>(std::clamp<long>(n, -32768, 32767));
    };
    at.cellX = cell(x);
    at.cellY = cell(y);
    at.x = x - kCellMeters * static_cast<float>(at.cellX);
    at.y = y - kCellMeters * static_cast<float>(at.cellY);
    at.z = z;
    return at;
}

void PlayerSearch::Scan(const std::uint8_t* code, std::size_t size, std::uint32_t codeRva) {
    if (size < sizeof(kCopyPosition)) return;
    for (std::size_t i = 0; i + sizeof(kCopyPosition) <= size; ++i) {
        if (code[i] != 0x48 || !Matches(code + i)) continue;
        std::int32_t offset = 0;
        std::memcpy(&offset, code + i + 3, sizeof(offset));
        const std::int64_t target = static_cast<std::int64_t>(codeRva) + static_cast<std::int64_t>(i) + 7 + offset;
        if (target <= 0 || target > 0xFFFFFFFFll) continue;
        const auto rva = static_cast<std::uint32_t>(target);
        if (global != 0 && global != rva) conflict = true;
        global = rva;
    }
}

bool GamePlayer::Locate(const GameImage& image) {
    global_ = 0;
    if (image.base == 0) return false;
    PlayerSearch search;
    // Where build 1.0.2.1 has the code.
    if (kCopyPositionRva + sizeof(kCopyPosition) <= image.size) {
        std::uint8_t bytes[sizeof(kCopyPosition)];
        if (ReadMemory(image.base + kCopyPositionRva, bytes, sizeof(bytes)) == sizeof(bytes)) {
            search.Scan(bytes, sizeof(bytes), kCopyPositionRva);
        }
    }
    if (!search.Found()) {
        // Another build: all of its code, a few MB at a time, each piece
        // reaching a little into the next so the code isn't cut in two.
        search = PlayerSearch();
        constexpr std::size_t kPiece = 4u << 20;
        constexpr std::size_t kOverlap = 64;
        std::vector<std::uint8_t> piece(kPiece + kOverlap);
        for (const auto& section : ReadSections(image)) {
            if (!section.executable) continue;
            for (std::uint32_t at = 0; at < section.size; at += kPiece) {
                const std::size_t bytes = std::min<std::size_t>(kPiece + kOverlap, section.size - at);
                ReadMemory(image.base + section.rva + at, piece.data(), bytes);
                search.Scan(piece.data(), bytes, section.rva + at);
            }
        }
    }
    if (!search.Found() || search.global + 8 > image.size) return false;
    global_ = image.base + search.global;
    return true;
}

bool GamePlayer::ReadChain(Chain& chain) const {
    if (global_ == 0) return false;
    std::uintptr_t back = 0;
    return ReadPointer(global_, chain.player) && ReadPointer(chain.player + kPlayerComponent, chain.component) &&
           ReadPointer(chain.component + kComponentPlayer, back) && back == chain.player &&
           ReadPointer(chain.component + kComponentBody, chain.body) &&
           ReadPointer(chain.body + kBodyComponent, back) && back == chain.component;
}

bool GamePlayer::Position(float& x, float& y, float& z) const {
    std::uintptr_t player = 0;
    CellPosition at;
    if (global_ == 0 || !ReadPointer(global_, player) || !ReadValue(player + kPlayerPosition, at) || !Sane(at)) {
        return false;
    }
    ToWorld(at, x, y, z);
    return true;
}

bool GamePlayer::Facing(float& x, float& y) const {
    std::uintptr_t player = 0;
    float row[4] = {};
    if (global_ == 0 || !ReadPointer(global_, player) || !ReadValue(player + kPlayerForward, row)) return false;
    const float length = std::hypot(row[0], row[1]);
    if (!std::isfinite(length) || length < 0.1f) return false;
    x = row[0] / length;
    y = row[1] / length;
    return true;
}

bool GamePlayer::MoveBy(float dx, float dy, float dz) {
    if (!std::isfinite(dx) || !std::isfinite(dy) || !std::isfinite(dz)) return false;
    Chain chain;
    if (!ReadChain(chain)) return false;
    CellPosition body, component, player;
    if (!Moved(chain.body + kBodyPosition, dx, dy, dz, body) ||
        !Moved(chain.component + kComponentPosition, dx, dy, dz, component) ||
        !Moved(chain.player + kPlayerPosition, dx, dy, dz, player)) {
        return false;
    }
    // The physics body first: the game copies it into the other two each frame.
    return WriteMemory(chain.body + kBodyPosition, &body, sizeof(body)) &&
           WriteMemory(chain.component + kComponentPosition, &component, sizeof(component)) &&
           WriteMemory(chain.player + kPlayerPosition, &player, sizeof(player));
}

}  // namespace vicex::gta6
