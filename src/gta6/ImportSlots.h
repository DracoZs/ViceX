// A module's import slots for one function: the cells its calls to another
// DLL go through. MenuKeyBlock and XInputPadHold swap them in the host's own
// modules to keep the menu's keys and buttons away from the game.
//
// The host's own modules are its exe and, in a native engine, the library that
// does the exe's work there (HostModules).
#pragma once

#include <windows.h>

#include <cstddef>
#include <cstdint>
#include <vector>

namespace vicex::gta6 {

// The native engines: the game is the process's own program there, and one of
// these libraries stands for the host. Darner Native's, Mandy's,
// LarpMoreBetter's from 0.9 on, Tequila's, Suspect's from 3.0 on and vodka-continued's, in that order.
constexpr const wchar_t* kNativeLibraries[] = {L"darner_native.dll", L"leonida_native.dll", L"larp_runtime.dll", L"tequila_native.dll",
                                               L"suspect_native.dll", L"hustler_game.dll"};
// LarpMoreBetter's native game calls this one, which hands the call over to the library above.
constexpr const wchar_t* kNativeBridge = L"larp_hal.dll";

// The one loaded in this process, or null where the game is an image of its own.
inline HMODULE NativeHost() {
    for (const wchar_t* const name : kNativeLibraries) {
        if (const HMODULE library = GetModuleHandleW(name)) return library;
    }
    return nullptr;
}

// The exe, and the native engine's library when it's loaded.
std::vector<HMODULE> HostModules();
// Whether `address` is in the host's own code: in a native engine its library or its bridge, never the exe.
bool InHostModule(std::uintptr_t address);

struct ImportSlot {
    void** at = nullptr;
    // A delayed import: until the module's first call the slot leads to the
    // linker's helper, which writes the function found into the slot itself.
    bool delayed = false;
    const char* dll = nullptr;  // as the module names it
};

// The slots of `module` for `function`, imported by name or, when `ordinal`
// isn't 0, by that number, from a DLL `isDll` accepts.
std::vector<ImportSlot> FindImportSlots(HMODULE module, bool (*isDll)(const char*), const char* function, unsigned ordinal = 0);

// The cells in the module's own writable data that hold exactly `value`: a
// function's address the module looked up and kept, instead of importing it.
std::vector<void**> FindKeptPointers(HMODULE module, const void* value, std::size_t most);

// Swaps what's in a slot, whatever its page's protection.
bool PointSlot(void** slot, void* to);

}  // namespace vicex::gta6
