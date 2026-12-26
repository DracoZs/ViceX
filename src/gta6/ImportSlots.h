// A module's import slots for one function: the cells its calls to another
// DLL go through. MenuKeyBlock and XInputPadHold swap them in the host's own
// modules to keep the menu's keys and buttons away from the game.
//
// The host's own modules are its exe and, in Darner Native, the library that
// does the exe's work there (HostModules).
#pragma once

#include <windows.h>

#include <cstddef>
#include <vector>

namespace vicex::gta6 {

// Darner Native: the game is the process's own program there, and this
// library beside it stands for the host.
constexpr const wchar_t* kDarnerNativeLibrary = L"darner_native.dll";

inline HMODULE DarnerNative() { return GetModuleHandleW(kDarnerNativeLibrary); }

// The exe, and Darner Native's library when it's loaded.
std::vector<HMODULE> HostModules();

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
