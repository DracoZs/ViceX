#include "gta6/ImportSlots.h"

#include <delayimp.h>

#include <cstdint>
#include <cstring>

namespace vicex::gta6 {

namespace {

const IMAGE_NT_HEADERS* Headers(HMODULE module) {
    if (module == nullptr) return nullptr;
    const char* const base = reinterpret_cast<const char*>(module);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return nullptr;
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    return nt->Signature == IMAGE_NT_SIGNATURE ? nt : nullptr;
}

bool Names(const char* base, const IMAGE_THUNK_DATA& entry, const char* function, unsigned ordinal) {
    if (IMAGE_SNAP_BY_ORDINAL(entry.u1.Ordinal)) return ordinal != 0 && IMAGE_ORDINAL(entry.u1.Ordinal) == ordinal;
    const auto* imported = reinterpret_cast<const IMAGE_IMPORT_BY_NAME*>(base + entry.u1.AddressOfData);
    return std::strcmp(reinterpret_cast<const char*>(imported->Name), function) == 0;
}

// No C++ objects here, for __try: the data belongs to another module.
std::size_t ScanGuarded(void** from, std::size_t count, const void* value, void*** out, std::size_t most) {
    std::size_t found = 0;
    __try {
        for (std::size_t i = 0; i < count && found < most; ++i) {
            if (from[i] == value) out[found++] = &from[i];
        }
    } __except (EXCEPTION_EXECUTE_HANDLER) {
    }
    return found;
}

}  // namespace

std::vector<HMODULE> HostModules() {
    std::vector<HMODULE> modules;
    for (const HMODULE module : {GetModuleHandleW(nullptr), DarnerNative()}) {
        if (module != nullptr) modules.push_back(module);
    }
    return modules;
}

std::vector<ImportSlot> FindImportSlots(HMODULE module, bool (*isDll)(const char*), const char* function, unsigned ordinal) {
    std::vector<ImportSlot> slots;
    const IMAGE_NT_HEADERS* const nt = Headers(module);
    if (nt == nullptr) return slots;
    char* const base = reinterpret_cast<char*>(module);
    const auto table = [&](int entry) -> char* {
        const auto& directory = nt->OptionalHeader.DataDirectory[entry];
        return directory.VirtualAddress == 0 ? nullptr : base + directory.VirtualAddress;
    };
    const auto collect = [&](const char* dll, std::uint32_t addresses, std::uint32_t names, bool delayed) {
        auto* const thunk = reinterpret_cast<IMAGE_THUNK_DATA*>(base + addresses);
        const auto* const name = reinterpret_cast<const IMAGE_THUNK_DATA*>(base + names);
        for (std::size_t i = 0; name[i].u1.AddressOfData != 0; ++i) {
            if (Names(base, name[i], function, ordinal)) slots.push_back({reinterpret_cast<void**>(&thunk[i].u1.Function), delayed, dll});
        }
    };
    if (const auto* at = reinterpret_cast<const IMAGE_IMPORT_DESCRIPTOR*>(table(IMAGE_DIRECTORY_ENTRY_IMPORT))) {
        for (; at->Name != 0; ++at) {
            // Without the names apart, the slots are the addresses already.
            if (at->OriginalFirstThunk != 0 && isDll(base + at->Name)) collect(base + at->Name, at->FirstThunk, at->OriginalFirstThunk, false);
        }
    }
    if (const auto* at = reinterpret_cast<const IMAGE_DELAYLOAD_DESCRIPTOR*>(table(IMAGE_DIRECTORY_ENTRY_DELAY_IMPORT))) {
        for (; at->DllNameRVA != 0; ++at) {
            if (at->Attributes.RvaBased != 0 && isDll(base + at->DllNameRVA)) {
                collect(base + at->DllNameRVA, at->ImportAddressTableRVA, at->ImportNameTableRVA, true);
            }
        }
    }
    return slots;
}

std::vector<void**> FindKeptPointers(HMODULE module, const void* value, std::size_t most) {
    std::vector<void**> found;
    const IMAGE_NT_HEADERS* const nt = Headers(module);
    if (nt == nullptr || value == nullptr) return found;
    char* const base = reinterpret_cast<char*>(module);
    std::vector<void**> room(most);
    const IMAGE_SECTION_HEADER* const sections = IMAGE_FIRST_SECTION(nt);
    for (int i = 0; i < nt->FileHeader.NumberOfSections && found.size() < most; ++i) {
        if ((sections[i].Characteristics & IMAGE_SCN_MEM_WRITE) == 0) continue;
        const std::size_t n = ScanGuarded(reinterpret_cast<void**>(base + sections[i].VirtualAddress),
                                          sections[i].Misc.VirtualSize / sizeof(void*), value, room.data(), most - found.size());
        found.insert(found.end(), room.begin(), room.begin() + static_cast<std::ptrdiff_t>(n));
    }
    return found;
}

bool PointSlot(void** slot, void* to) {
    DWORD protection = 0;
    if (!VirtualProtect(slot, sizeof(*slot), PAGE_READWRITE, &protection)) return false;
    InterlockedExchangePointer(slot, to);
    DWORD ignored = 0;
    VirtualProtect(slot, sizeof(*slot), protection, &ignored);
    return true;
}

}  // namespace vicex::gta6
