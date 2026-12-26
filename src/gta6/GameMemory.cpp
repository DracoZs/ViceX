#include "gta6/GameMemory.h"

#include "gta6/ImportSlots.h"

#include <windows.h>
#include <psapi.h>
#include <tlhelp32.h>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstring>
#include <cwchar>
#include <cwctype>
#include <iterator>

namespace vicex::gta6 {

namespace {

constexpr DWORD kReadable = PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ |
                            PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
constexpr DWORD kWritable = PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;

bool Usable(const MEMORY_BASIC_INFORMATION& info, DWORD wanted) {
    return info.State == MEM_COMMIT && (info.Protect & (PAGE_GUARD | PAGE_NOACCESS)) == 0 &&
           (info.Protect & wanted) != 0;
}

// ViceX reads the game's memory thousands of times a second, on the game's
// thread too, and has to know a page can be read first. VirtualQuery says so,
// but it walks the whole region the page is in: 2.5 us in a region of 1 MB,
// 1 ms in one of 512 MB and 5 ms in one of 2 GB (measured), and the game's
// heaps are that big. Asking again every 2 seconds showed in vicex.log as
// stalls of 5 to 9 ms on the game's thread. QueryWorkingSetEx asks about the
// pages themselves: half a microsecond whatever the region, and a page that's
// guarded, not committed or no access isn't "valid" there.
//
// So: 16 pages (64 KB) are asked about at once, and which can be read is
// remembered for about two seconds and read straight, the copy guarded, so
// memory freed meanwhile only fails the read. A page that isn't in the working
// set (never touched, paged out, guarded) takes the old way, VirtualQuery.
//
// One word for each block, read and written whole, so any thread can use it
// without a lock: the block (address / 64 KB, 31 bits), when it was asked
// (128 ms steps, 16 bits) and its readable pages (16 bits).
constexpr std::uintptr_t kPage = 0x1000, kBlock = 0x10000;
constexpr std::uintptr_t kHighest = 0x7FFFFFFF0000;
constexpr unsigned kTrustSteps = 16;  // of 128 ms
std::atomic<std::uint64_t> g_blocks[4096];

std::atomic<std::uint64_t>& BlockSlot(std::uint64_t block) {
    return g_blocks[(block ^ (block >> 12)) & (std::size(g_blocks) - 1)];
}

// Which of the pages from first on (up to 16) are in the working set with one of these protections.
std::uint32_t ValidPages(std::uintptr_t first, unsigned count, DWORD wanted) {
    PSAPI_WORKING_SET_EX_INFORMATION pages[kBlock / kPage] = {};
    for (unsigned i = 0; i < count; ++i) pages[i].VirtualAddress = reinterpret_cast<void*>(first + i * kPage);
    if (!K32QueryWorkingSetEx(GetCurrentProcess(), pages, count * static_cast<DWORD>(sizeof(pages[0])))) return 0;
    std::uint32_t mask = 0;
    for (unsigned i = 0; i < count; ++i) {
        const auto& a = pages[i].VirtualAttributes;
        if (a.Valid && (a.Win32Protection & (PAGE_GUARD | PAGE_NOACCESS)) == 0 && (a.Win32Protection & wanted) != 0) {
            mask |= 1u << i;
        }
    }
    return mask;
}

// Whether every page of [begin, end) can be read straight.
bool Readable(std::uintptr_t begin, std::uintptr_t end) {
    if (end > kHighest) return false;
    const auto step = static_cast<std::uint16_t>(GetTickCount64() >> 7);
    for (std::uintptr_t at = begin; at < end;) {
        const std::uint64_t block = at / kBlock;
        const std::uintptr_t start = at - at % kBlock, stop = std::min(end, start + kBlock);
        const unsigned from = static_cast<unsigned>((at - start) / kPage), to = static_cast<unsigned>((stop - 1 - start) / kPage);
        const std::uint32_t need = ((2u << to) - 1) & ~((1u << from) - 1);
        std::atomic<std::uint64_t>& slot = BlockSlot(block);
        const std::uint64_t known = slot.load(std::memory_order_relaxed);
        const auto age = static_cast<std::uint16_t>(step - static_cast<std::uint16_t>(known >> 16));
        if (known >> 32 != block || age >= kTrustSteps || (known & need) != need) {
            const std::uint32_t mask = ValidPages(start, kBlock / kPage, kReadable);
            slot.store(block << 32 | static_cast<std::uint64_t>(step) << 16 | mask, std::memory_order_relaxed);
            if ((mask & need) != need) return false;
        }
        at = stop;
    }
    return true;
}

void Forget(std::uintptr_t begin, std::uintptr_t end) {
    for (std::uint64_t block = begin / kBlock; block <= (end - 1) / kBlock; ++block) {
        std::atomic<std::uint64_t>& slot = BlockSlot(block);
        if (slot.load(std::memory_order_relaxed) >> 32 == block) slot.store(0, std::memory_order_relaxed);
    }
}

// No C++ objects here, for __try.
bool CopyGuarded(void* to, const void* from, std::size_t size) {
    __try {
        std::memcpy(to, from, size);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

}  // namespace

bool IsGameImageName(const wchar_t* module) {
    constexpr wchar_t kMark[] = L"-image-";
    const wchar_t* const mark = std::wcsstr(module, kMark);
    if (mark == nullptr || mark == module) return false;
    const wchar_t* at = mark + std::size(kMark) - 1;
    const wchar_t* const hash = at;
    while (std::iswxdigit(*at)) ++at;
    return at - hash >= 8 && _wcsicmp(at, L".dll") == 0;
}

namespace {

// The process's exe as the game. Its size is the one its header says: Darner
// Native puts the game's own there before it loads the mods, while Windows
// counts what stands behind the game too, which isn't the game's.
GameImage ProgramImage(std::uint32_t minBytes) {
    GameImage image;
    const auto base = reinterpret_cast<std::uintptr_t>(GetModuleHandleW(nullptr));
    IMAGE_DOS_HEADER dos{};
    IMAGE_NT_HEADERS64 nt{};
    if (ReadMemory(base, &dos, sizeof(dos)) != sizeof(dos) || dos.e_magic != IMAGE_DOS_SIGNATURE ||
        ReadMemory(base + static_cast<std::uint32_t>(dos.e_lfanew), &nt, sizeof(nt)) != sizeof(nt) ||
        nt.Signature != IMAGE_NT_SIGNATURE || nt.OptionalHeader.SizeOfImage < minBytes) {
        return image;
    }
    image.base = base;
    image.size = nt.OptionalHeader.SizeOfImage;
    image.program = true;
    return image;
}

}  // namespace

bool FindGameImage(std::uint32_t minBytes, GameImage& image) {
    image = {};
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, GetCurrentProcessId());
    if (snapshot == INVALID_HANDLE_VALUE) return false;
    MODULEENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    for (BOOL more = Module32FirstW(snapshot, &entry); more; more = Module32NextW(snapshot, &entry)) {
        if (!IsGameImageName(entry.szModule)) continue;
        if (entry.modBaseSize >= minBytes && entry.modBaseSize > image.size) {
            image.base = reinterpret_cast<std::uintptr_t>(entry.modBaseAddr);
            image.size = entry.modBaseSize;
        }
    }
    CloseHandle(snapshot);
    if (image.base == 0 && DarnerNative() != nullptr) image = ProgramImage(minBytes);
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
    if (size == 0 || address + size < address) return 0;
    if (Readable(address, address + size)) {
        if (CopyGuarded(dest, reinterpret_cast<const void*>(address), size)) return size;
        Forget(address, address + size);
    }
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
    // Small writes, nearly all of them: the pages asked about now, every time,
    // and written straight (the reason is the reads' above).
    const std::uintptr_t first = address & ~(kPage - 1), last = address + size;
    if (size != 0 && last > address && last <= kHighest && last - first <= kBlock) {
        const auto count = static_cast<unsigned>((last - first + kPage - 1) / kPage);
        const std::uint32_t all = (2u << (count - 1)) - 1;
        if (ValidPages(first, count, kWritable) == all && CopyGuarded(reinterpret_cast<void*>(address), data, size)) return true;
    }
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
