// Looks inside a DLL file, read into memory, without loading it: is it a
// 64-bit Windows DLL, and does it export the functions ViceX needs? The
// launcher checks a ScriptHookV.dll it unpacks this way before saving it.
// No Windows code, so it's tested anywhere (tests/launcher_tests.cpp).
#pragma once

#include <cstdint>
#include <string>
#include <vector>

#include "launcher/Zip.h"

namespace vicex::launcher {

enum class DllCheck {
    Ok,
    NotDll64,  // not a 64-bit Windows DLL, or cut short
    Missing,   // doesn't export one of the names
};

// `missing` gets the first of `exports` the DLL doesn't export.
DllCheck CheckDll64(const Bytes& file, const std::vector<std::string>& exports, std::string& missing);

// What a 64-bit Windows exe says about itself, read from the file without
// running it.
struct ExeInfo {
    bool exe64 = false;          // a 64-bit Windows program (not a DLL)
    std::string fileVersion;     // "2.0.0.0" from its version resource, if any
};
ExeInfo ReadExeInfo(const Bytes& file);

// The bytes of resource `type`/`id` (the first language) in a 64-bit PE
// file: how the unified launcher takes the payload out of an older release's
// ViceX-<version>.exe, which carries it as RCDATA, without running it.
// False when the file isn't one or has no such resource.
bool FindPeResource(const Bytes& file, std::uint32_t type, std::uint32_t id, Bytes& out);

}  // namespace vicex::launcher
