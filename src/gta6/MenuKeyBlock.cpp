#include "gta6/MenuKeyBlock.h"

#include "gta6/Log.h"

#include <windows.h>

#include <cstring>
#include <string>

namespace vicex::gta6 {

namespace {

using GetAsyncKeyStateFn = SHORT(WINAPI*)(int);

GetAsyncKeyStateFn g_original = nullptr;

// The host's import slots pointed at the hook, so they can be put back: the
// hook lives in vicex_core.dll, and a slot left pointing at it after the DLL
// unloads (a development reload, see darner/Loader.cpp) crashes the host on
// its next key read.
constexpr int kMostSlots = 8;
void** g_slots[kMostSlots] = {};
int g_slotCount = 0;

bool PointSlot(void** slot, void* to) {
    DWORD protection = 0;
    if (!VirtualProtect(slot, sizeof(*slot), PAGE_READWRITE, &protection)) return false;
    InterlockedExchangePointer(slot, to);
    DWORD ignored = 0;
    VirtualProtect(slot, sizeof(*slot), protection, &ignored);
    return true;
}

// The keys the menu reads that the game would also act on: the arrows move
// its rows, Enter picks, Backspace goes back.
bool IsMenuKey(int virtualKey) {
    switch (virtualKey) {
        case VK_UP:
        case VK_DOWN:
        case VK_LEFT:
        case VK_RIGHT:
        case VK_RETURN:
        case VK_BACK:
        case VK_NUMPAD8:
        case VK_NUMPAD2:
        case VK_NUMPAD4:
        case VK_NUMPAD6:
        case VK_NUMPAD5:
        case VK_NUMPAD0:
        case 'F':  // favorite
        case 'K':  // a key for the option
            return true;
        default:
            return false;
    }
}

// How long after the menu's last ask the keys stay held back: long enough
// for a frame or two of jitter, short enough that a stopped ViceX frees
// them almost at once.
constexpr unsigned long long kHoldMs = 300;

// After the slots are given back, before the DLL may go.
constexpr DWORD kLeaveHookMs = 50;

}  // namespace

std::atomic<unsigned long long> MenuKeyBlock::asked_{0};

MenuKeyBlock::MenuKeyBlock() { Install(); }

MenuKeyBlock::~MenuKeyBlock() {
    asked_.store(0, std::memory_order_release);
    if (g_original == nullptr) return;
    for (int i = 0; i < g_slotCount; ++i) PointSlot(g_slots[i], reinterpret_cast<void*>(g_original));
    if (g_slotCount > 0) {
        log::Write("Menu keys: the host's GetAsyncKeyState given back");
        // A game thread that read the slot just before may still be in the
        // hook: give it time to leave before the DLL can be unloaded (a
        // development reload, vicex.dev).
        Sleep(kLeaveHookMs);
    }
    g_slotCount = 0;
}

void MenuKeyBlock::MenuOpenThisFrame() {
    asked_.store(GetTickCount64(), std::memory_order_release);
}

short MenuKeyBlock::HookedGetAsyncKeyState(int virtualKey) {
    const unsigned long long asked = asked_.load(std::memory_order_acquire);
    if (asked != 0 && GetTickCount64() - asked < kHoldMs && IsMenuKey(virtualKey)) return 0;
    return g_original != nullptr ? g_original(virtualKey) : 0;
}

void MenuKeyBlock::Install() {
    if (g_slotCount > 0) return;  // already in place

    // The host exe's import table: darner.exe or larp.exe, whichever runs us.
    const HMODULE exe = GetModuleHandleW(nullptr);
    if (exe == nullptr) {
        log::Write("Menu keys: no host exe found");
        return;
    }
    char* const base = reinterpret_cast<char*>(exe);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) {
        log::Write("Menu keys: the host exe has no DOS header");
        return;
    }
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) {
        log::Write("Menu keys: the host exe has no NT header");
        return;
    }
    const auto& directory = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (directory.VirtualAddress == 0) {
        log::Write("Menu keys: the host exe has no import table");
        return;
    }
    const auto* descriptor = reinterpret_cast<const IMAGE_IMPORT_DESCRIPTOR*>(base + directory.VirtualAddress);
    int patched = 0;

    for (; descriptor->Name != 0; ++descriptor) {
        const char* dllName = base + descriptor->Name;
        // Only user32's table: the function lives there.
        if (_stricmp(dllName, "user32.dll") != 0) continue;
        auto* thunk = reinterpret_cast<IMAGE_THUNK_DATA*>(base + descriptor->FirstThunk);
        const auto* names = reinterpret_cast<const IMAGE_THUNK_DATA*>(
            base + (descriptor->OriginalFirstThunk != 0 ? descriptor->OriginalFirstThunk : descriptor->FirstThunk));
        for (std::size_t i = 0; names[i].u1.AddressOfData != 0; ++i) {
            if (names[i].u1.Ordinal & IMAGE_ORDINAL_FLAG) continue;
            const auto* imported =
                reinterpret_cast<const IMAGE_IMPORT_BY_NAME*>(base + names[i].u1.AddressOfData);
            if (std::strcmp(reinterpret_cast<const char*>(imported->Name), "GetAsyncKeyState") != 0) continue;
            // The thunk holds the function's real address until we swap it.
            void** slot = reinterpret_cast<void**>(&thunk[i].u1.Function);
            if (*slot == reinterpret_cast<void*>(&HookedGetAsyncKeyState) || g_slotCount >= kMostSlots) continue;
            if (g_original == nullptr) g_original = reinterpret_cast<GetAsyncKeyStateFn>(*slot);
            if (PointSlot(slot, reinterpret_cast<void*>(&HookedGetAsyncKeyState))) {
                g_slots[g_slotCount++] = slot;
                ++patched;
            }
        }
    }
    log::Write(patched > 0 ? "Menu keys: " + std::to_string(patched) +
                                 " GetAsyncKeyState slot(s) of the host hooked"
                           : "Menu keys: the host's GetAsyncKeyState import wasn't found");
}

}  // namespace vicex::gta6
