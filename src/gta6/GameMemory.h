// The game's image in memory, for ViceX's own thread: finding it, and reading
// and writing it without upsetting the host (Host.h names them).
//
// The host maps GTA VI as a DLL named <host>-image-<hash>.dll, after it has
// loaded the mods, so the image may not be there yet when ViceX starts.
// In Darner Native the game is the process's own program instead: the same
// code at the same places, there before the mods are.
// Reads and writes ask Windows about the pages first, skip guarded ones (the
// host guards some memory to see the game's writes) and fail instead of
// faulting. GameMemory.cpp says how that stays off the game's frames.
#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace vicex::gta6 {

struct GameImage {
    std::uintptr_t base = 0;
    std::uint32_t size = 0;
    bool program = false;  // the process's own exe (Darner Native)
};

struct ImageSection {
    char name[9] = {};
    std::uint32_t rva = 0;
    std::uint32_t size = 0;  // in memory
    bool executable = false;
    bool writable = false;
};

// Whether a module's name is one a host gives the game's files:
// <host>-image-<hash>.dll (darner-, larp-, tequila-, bogdy-image-...; the
// hosts made from larp keep its name or put theirs), the hash in hex.
bool IsGameImageName(const wchar_t* module);

// The biggest module of that name, of at least minBytes: the game is by far
// the biggest of them. Without one, the process's exe where Darner Native
// runs in it.
bool FindGameImage(std::uint32_t minBytes, GameImage& image);

// The image's sections, from its headers. Empty when they can't be read.
std::vector<ImageSection> ReadSections(const GameImage& image);

// Copies size bytes at address into out, leaving zeros where a page isn't
// committed, can't be read, or is guarded. Returns the bytes copied.
std::size_t ReadMemory(std::uintptr_t address, void* out, std::size_t size);

// Writes size bytes at address, only if every page they touch is committed,
// writable and not guarded. Never changes a page's protection.
bool WriteMemory(std::uintptr_t address, const void* data, std::size_t size);

}  // namespace vicex::gta6
