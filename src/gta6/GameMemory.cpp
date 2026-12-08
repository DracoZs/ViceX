#include "gta6/GameMemory.h"

#include <windows.h>
#include <tlhelp32.h>

#include <algorithm>
#include <cstddef>
#include <cstring>

namespace vicex::gta6 {

namespace {

constexpr DWORD kReadable = PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ |
                            PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
constexpr DWORD kWritable = PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;

bool Usable(const MEMORY_BASIC_INFORMATION& info, DWORD wanted) {
    return info.State == MEM_COMMIT && (info.Protect & (PAGE_GUARD | PAGE_NOACCESS)) == 0 &&
           (info.Protect & wanted) != 0;
}

}  // namespace

bool FindGameImage(std::uint32_t minBytes, GameImage& image) {
    image = {};
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
    if (snapshot == INVALID_HANDLE_VALUE) return false;
    MODULEENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    for (BOOL more = Module32FirstW(snapshot, &entry); more; more = Module32NextW(snapshot, &entry)) {
        // darner maps the title as darner-image-<hash>.dll, larp as
        // larp-image-<hash>.dll; the title's own DLLs get other names.
        if (_wcsnicmp(entry.szModule, L"darner-image-", 13) != 0 &&
            _wcsnicmp(entry.szModule, L"larp-image-", 11) != 0) {
            continue;
        }
        if (entry.modBaseSize >= minBytes && entry.modBaseSize > image.size) {
            image.base = reinterpret_cast<std::uintptr_t>(entry.modBaseAddr);
            image.size = entry.modBaseSize;
        }
    }
    CloseHandle(snapshot);
    return image.base != 0;
}

std::vector<ImageSection> ReadSections(const GameImage& image) {
    std::vector<ImageSection> out;
    IMAGE_DOS_HEADER dos{};
    IMAGE_NT_HEADERS64 nt{};
    if (ReadMemory(image.base, &dos, sizeof(dos)) != sizeof(dos) || dos.e_magic != IMAGE_DOS_SIGNATURE ||
        ReadMemory(image.base + static_cast<std::uint32_t>(dos.e_lfanew), &nt, sizeof(nt)) != sizeof(nt) ||
        nt.Signature != IMAGE_NT_SIGNATURE) {
        return out;
    }
    std::vector<IMAGE_SECTION_HEADER> headers(nt.FileHeader.NumberOfSections);
    const std::uintptr_t table = image.base + static_cast<std::uint32_t>(dos.e_lfanew) +
                                 offsetof(IMAGE_NT_HEADERS64, OptionalHeader) + nt.FileHeader.SizeOfOptionalHeader;
    const std::size_t tableBytes = headers.size() * sizeof(IMAGE_SECTION_HEADER);
    if (ReadMemory(table, headers.data(), tableBytes) != tableBytes) return out;
    for (const auto& header : headers) {
        ImageSection section;
        std::memcpy(section.name, header.Name, 8);
        section.rva = header.VirtualAddress;
        section.size = header.Misc.VirtualSize;
        section.executable = (header.Characteristics & IMAGE_SCN_MEM_EXECUTE) != 0;
        section.writable = (header.Characteristics & IMAGE_SCN_MEM_WRITE) != 0;
        if (section.size == 0 || section.rva + static_cast<std::uint64_t>(section.size) > image.size) continue;
        out.push_back(section);
    }
    return out;
}

std::size_t ReadMemory(std::uintptr_t address, void* out, std::size_t size) {
    auto* dest = static_cast<std::uint8_t*>(out);
    std::memset(dest, 0, size);
    std::size_t copied = 0;
    std::uintptr_t at = address;
    const std::uintptr_t end = address + size;
    while (at < end) {
        MEMORY_BASIC_INFORMATION info{};
        if (VirtualQuery(reinterpret_cast<const void*>(at), &info, sizeof(info)) == 0) break;
        const std::uintptr_t regionEnd = reinterpret_cast<std::uintptr_t>(info.BaseAddress) + info.RegionSize;
        const std::uintptr_t stop = std::min(regionEnd, end);
        if (Usable(info, kReadable)) {
            SIZE_T got = 0;
            if (ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(at), dest + (at - address),
                                  stop - at, &got) != 0) {
                copied += got;
            }
        }
        at = stop;
    }
    return copied;
}

bool WriteMemory(std::uintptr_t address, const void* data, std::size_t size) {
    for (std::uintptr_t at = address; at < address + size;) {
        MEMORY_BASIC_INFORMATION info{};
        if (VirtualQuery(reinterpret_cast<const void*>(at), &info, sizeof(info)) == 0) return false;
        if (!Usable(info, kWritable)) return false;
        at = reinterpret_cast<std::uintptr_t>(info.BaseAddress) + info.RegionSize;
    }
    SIZE_T written = 0;
    return WriteProcessMemory(GetCurrentProcess(), reinterpret_cast<void*>(address), data, size, &written) != 0 &&
           written == size;
}

}  // namespace vicex::gta6
