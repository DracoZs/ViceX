// GTA VI's local player: where they stand, and moving them.
//
// Found by reverse engineering build 1.0.2.1 (docs/PORTING.md#the-player).
// A global the game's code reads in more than 1,600 places points to the
// local player's object. Its matrix is at +0x40: the right, forward and up
// rows, then the position. Positions keep x and y within a 32 m cell: the
// cell's numbers take the fourth float's place, as two 16-bit integers, and
// the world position is the local one plus 32 times the cell.
//
// The player's object isn't where the position comes from. Each frame the
// game copies the matrix into it from a component (the object's +0x38,
// matrix at +0x50), and into the component from the player's physics body
// (the component's +0x20, matrix at +0x90). Moving the player moves all
// three by the same distance, the physics body first.
//
// Nothing here is a fixed address: the global is read out of the game's
// code, found by its bytes, first where build 1.0.2.1 has it and then
// anywhere in the game's code. A build without it has no player here, and
// the options that need one stay hidden.
#pragma once

#include <cstddef>
#include <cstdint>

#include "gta6/GameMemory.h"

namespace vicex::gta6 {

// A position as the game keeps it: 16 bytes, local x, y and z, then the cell.
struct CellPosition {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    std::int16_t cellX = 0;
    std::int16_t cellY = 0;
};
static_assert(sizeof(CellPosition) == 16, "the game's position is 16 bytes");

constexpr float kCellMeters = 32.0f;

void ToWorld(const CellPosition& at, float& x, float& y, float& z);
// The nearest cell, and what's left as the local position.
CellPosition FromWorld(float x, float y, float z);

// Looks for the code that copies the player's position, about once a second:
//   mov rsi,[player] / test rsi,rsi / je ... / vmovaps xmm0,[rsi+70h] / mov rbx,rcx /
//   lea rcx,[rsp+0F0h]
struct PlayerSearch {
    std::uint32_t global = 0;  // offset in the image of the pointer to the player's object
    bool conflict = false;     // found twice, pointing at different places

    // code: bytes of the game's code that start at offset codeRva in the image.
    void Scan(const std::uint8_t* code, std::size_t size, std::uint32_t codeRva);
    bool Found() const { return !conflict && global != 0; }
};

class GamePlayer {
public:
    // Where build 1.0.2.1 has the code that reads the global.
    static constexpr std::uint32_t kCopyPositionRva = 0x1B62DBB;

    // Finds the global in the game's image. False when its code isn't there.
    bool Locate(const GameImage& image);
    // Uses the pointer at this address (tests, or a global found elsewhere).
    void UseGlobal(std::uintptr_t address) { global_ = address; }
    bool Located() const { return global_ != 0; }
    // The address of the pointer to the player's object.
    std::uintptr_t Global() const { return global_; }

    // Where the player stands, in metres, at hip height. False before a
    // story is loaded (no player yet) or when the object doesn't look right.
    bool Position(float& x, float& y, float& z) const;
    // The way the player faces, flat: x and y of the matrix's forward row.
    bool Facing(float& x, float& y) const;
    // Moves the player by the given metres. Writes nothing unless the
    // object, its component and its physics body all point back at each
    // other as they should.
    bool MoveBy(float dx, float dy, float dz);

private:
    struct Chain {
        std::uintptr_t player = 0;
        std::uintptr_t component = 0;
        std::uintptr_t body = 0;
    };
    bool ReadChain(Chain& chain) const;

    std::uintptr_t global_ = 0;
};

}  // namespace vicex::gta6
