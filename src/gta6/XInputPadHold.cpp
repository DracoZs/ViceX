#include "gta6/XInputPadHold.h"

#include "gta6/Log.h"

#include <windows.h>
#include <xinput.h>

#include <cstring>
#include <string>

namespace vicex::gta6 {

namespace {

using XInputGetStateFn = DWORD(WINAPI*)(DWORD, XINPUT_STATE*);

XInputGetStateFn g_original = nullptr;

// The host's import slots pointed at the hook, put back on unload (see
// MenuKeyBlock.cpp: a slot left pointing into an unloaded vicex_core.dll
// would crash the host on its next read).
constexpr int kMostSlots = 8;
void** g_slots[kMostSlots] = {};
int g_slotCount = 0;

// Per pad: the menu's buttons still down since the menu let the pad go.
std::atomic<std::uint16_t> g_sticky[XUSER_MAX_COUNT] = {};

// As MenuKeyBlock: a frame or two of jitter, and a stopped ViceX frees the
// pad almost at once.
constexpr unsigned long long kHoldMs = 300;

// After the slots are given back, before the DLL may go.
constexpr DWORD kLeaveHookMs = 50;

bool PointSlot(void** slot, void* to) {
    DWORD protection = 0;
    if (!VirtualProtect(slot, sizeof(*slot), PAGE_READWRITE, &protection)) return false;
    InterlockedExchangePointer(slot, to);
    DWORD ignored = 0;
    VirtualProtect(slot, sizeof(*slot), protection, &ignored);
    return true;
}

// xinput1_4 and xinput1_3 (xinput9_1_0 numbers its exports differently).
bool IsXInputDll(const char* name) {
    return _stricmp(name, "xinput1_4.dll") == 0 || _stricmp(name, "xinput1_3.dll") == 0;
}

// vodka.exe imports XInputGetState by name; the Windows SDK's xinput.lib
// imports it as ordinal 2. Ordinal 100 is XInputGetStateEx, which VODKA
// doesn't import, and it's left alone.
constexpr ULONGLONG kXInputGetStateOrdinal = 2;

bool IsXInputGetState(const char* base, const IMAGE_THUNK_DATA& entry) {
    if (IMAGE_SNAP_BY_ORDINAL(entry.u1.Ordinal)) return IMAGE_ORDINAL(entry.u1.Ordinal) == kXInputGetStateOrdinal;
    const auto* imported = reinterpret_cast<const IMAGE_IMPORT_BY_NAME*>(base + entry.u1.AddressOfData);
    return std::strcmp(reinterpret_cast<const char*>(imported->Name), "XInputGetState") == 0;
}

}  // namespace

std::atomic<unsigned long long> XInputPadHold::asked_{0};

XInputPadHold::XInputPadHold(bool install) {
    if (install) Install();
}

XInputPadHold::~XInputPadHold() {
    asked_.store(0, std::memory_order_release);
    if (g_original == nullptr) return;
    for (int i = 0; i < g_slotCount; ++i) PointSlot(g_slots[i], reinterpret_cast<void*>(g_original));
    if (g_slotCount > 0) {
        log::Write("Controller: the host's XInputGetState given back");
        Sleep(kLeaveHookMs);  // as MenuKeyBlock: a game thread may still be in the hook
    }
    g_slotCount = 0;
}

void XInputPadHold::MenuOpenThisFrame() {
    if (g_slotCount > 0) asked_.store(GetTickCount64(), std::memory_order_release);
}

bool XInputPadHold::Installed() const { return g_slotCount > 0; }

unsigned long __stdcall XInputPadHold::HookedXInputGetState(unsigned long user, void* state) {
    if (g_original == nullptr) return ERROR_DEVICE_NOT_CONNECTED;
    auto* const pad = static_cast<XINPUT_STATE*>(state);
    const DWORD result = g_original(user, pad);
    if (result != ERROR_SUCCESS || pad == nullptr || user >= XUSER_MAX_COUNT) return result;
    const unsigned long long asked = asked_.load(std::memory_order_acquire);
    const bool holding = asked != 0 && GetTickCount64() - asked < kHoldMs;
    std::uint16_t sticky = g_sticky[user].load(std::memory_order_relaxed);
    pad->Gamepad.wButtons = PadButtonsForGame(pad->Gamepad.wButtons, holding, sticky);
    g_sticky[user].store(sticky, std::memory_order_relaxed);
    return result;
}

void XInputPadHold::Install() {
    if (g_slotCount > 0) return;  // already in place

    const HMODULE exe = GetModuleHandleW(nullptr);
    if (exe == nullptr) {
        log::Write("Controller: no host exe found");
        return;
    }
    char* const base = reinterpret_cast<char*>(exe);
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return;
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS*>(base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return;
    const auto& directory = nt->OptionalHeader.DataDirectory[IMAGE_DIRECTORY_ENTRY_IMPORT];
    if (directory.VirtualAddress == 0) {
        log::Write("Controller: the host exe has no import table");
        return;
    }
    const auto* descriptor = reinterpret_cast<const IMAGE_IMPORT_DESCRIPTOR*>(base + directory.VirtualAddress);
    int patched = 0;
    for (; descriptor->Name != 0; ++descriptor) {
        if (!IsXInputDll(base + descriptor->Name)) continue;
        auto* thunk = reinterpret_cast<IMAGE_THUNK_DATA*>(base + descriptor->FirstThunk);
        const auto* names = reinterpret_cast<const IMAGE_THUNK_DATA*>(
            base + (descriptor->OriginalFirstThunk != 0 ? descriptor->OriginalFirstThunk : descriptor->FirstThunk));
        for (std::size_t i = 0; names[i].u1.AddressOfData != 0; ++i) {
            if (!IsXInputGetState(base, names[i])) continue;
            void** slot = reinterpret_cast<void**>(&thunk[i].u1.Function);
            if (*slot == reinterpret_cast<void*>(&HookedXInputGetState) || g_slotCount >= kMostSlots) continue;
            if (g_original == nullptr) g_original = reinterpret_cast<XInputGetStateFn>(*slot);
            if (PointSlot(slot, reinterpret_cast<void*>(&HookedXInputGetState))) {
                g_slots[g_slotCount++] = slot;
                ++patched;
            }
        }
    }
    log::Write(patched > 0 ? "Controller: " + std::to_string(patched) +
                                 " XInputGetState slot(s) of the host hooked; the menu's buttons stay away from the game while it's open"
                           : "Controller: the host's XInputGetState import wasn't found; the game also sees the menu's buttons");
}

}  // namespace vicex::gta6
