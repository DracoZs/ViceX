#include "gta6/MenuKeyBlock.h"

#include "gta6/ImportSlots.h"
#include "gta6/Log.h"

#include <cstring>
#include <string>

namespace vicex::gta6 {

namespace {

using GetAsyncKeyStateFn = SHORT(WINAPI*)(int);

GetAsyncKeyStateFn g_original = nullptr;

// The host's slots pointed at the hook, so they can be put back: the hook
// lives in vicex_core.dll, and a slot left pointing at it after the DLL
// unloads (a development reload, see darner/Loader.cpp) crashes the host on
// its next key read.
constexpr int kMostSlots = 8;
struct Slot {
    void** at = nullptr;
    void* before = nullptr;
};
Slot g_slots[kMostSlots] = {};
int g_slotCount = 0;
bool g_keptFound = false;  // TrueKeys' own address is among them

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
    const bool watched = messages_ != nullptr;
    if (watched) UnhookWindowsHookEx(messages_);
    for (int i = 0; i < g_slotCount; ++i) PointSlot(g_slots[i].at, g_slots[i].before);
    if (g_slotCount > 0) log::Write("Menu keys: the host's GetAsyncKeyState given back");
    // A game thread that read the slot just before may still be in the hook:
    // give it time to leave before the DLL can be unloaded (a development
    // reload, vicex.dev).
    if (g_slotCount > 0 || watched) Sleep(kLeaveHookMs);
    g_slotCount = 0;
    g_keptFound = false;
}

bool MenuKeyBlock::Holding() {
    const unsigned long long asked = asked_.load(std::memory_order_acquire);
    return asked != 0 && GetTickCount64() - asked < kHoldMs;
}

void MenuKeyBlock::MenuOpenThisFrame(HWND game) {
    const bool opening = !Holding();
    asked_.store(GetTickCount64(), std::memory_order_release);
    if (DarnerNative() == nullptr) return;
    if (opening && !g_keptFound) InstallKept();
    if (game == nullptr || watched_ == game) return;  // watched already, or it couldn't be
    if (messages_ != nullptr) UnhookWindowsHookEx(messages_);
    watched_ = game;
    // Of this process and this thread alone: Windows calls it on the window's own thread.
    messages_ = SetWindowsHookExW(WH_GETMESSAGE, &MenuKeyBlock::Message, nullptr, GetWindowThreadProcessId(game, nullptr));
    static bool told = false;
    if (messages_ == nullptr && !told) {
        told = true;
        log::Write("Menu keys: the game window's messages can't be watched (Windows error " + std::to_string(GetLastError()) +
                   "); a short press of a menu key may reach the game");
    }
}

void MenuKeyBlock::BeginFrame() {
    if (watched_ == nullptr || Holding()) return;
    if (messages_ != nullptr) UnhookWindowsHookEx(messages_);
    messages_ = nullptr;
    watched_ = nullptr;
}

LRESULT CALLBACK MenuKeyBlock::Message(int code, WPARAM removed, LPARAM message) {
    if (code == HC_ACTION && removed == PM_REMOVE) {
        auto* const msg = reinterpret_cast<MSG*>(message);
        if ((msg->message == WM_KEYDOWN || msg->message == WM_SYSKEYDOWN) && Holding() && IsMenuKey(static_cast<int>(msg->wParam))) {
            msg->message = WM_NULL;
        }
    }
    return CallNextHookEx(nullptr, code, removed, message);
}

SHORT WINAPI MenuKeyBlock::HookedGetAsyncKeyState(int virtualKey) {
    if (Holding() && IsMenuKey(virtualKey)) return 0;
    return g_original != nullptr ? g_original(virtualKey) : 0;
}

bool MenuKeyBlock::Hook(void** slot) {
    void* const hook = reinterpret_cast<void*>(&HookedGetAsyncKeyState);
    if (*slot == hook || g_slotCount >= kMostSlots) return false;
    g_slots[g_slotCount] = {slot, *slot};
    if (!PointSlot(slot, hook)) return false;
    ++g_slotCount;
    return true;
}

void MenuKeyBlock::Install() {
    if (g_slotCount > 0) return;  // already in place
    // The hook calls Windows' own function, whatever a slot held.
    if (g_original == nullptr) {
        g_original = reinterpret_cast<GetAsyncKeyStateFn>(GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetAsyncKeyState"));
    }
    int patched = 0;
    for (const HMODULE module : HostModules()) {
        for (const ImportSlot& slot : FindImportSlots(module, [](const char* dll) { return _stricmp(dll, "user32.dll") == 0; }, "GetAsyncKeyState")) {
            if (Hook(slot.at)) ++patched;
        }
    }
    log::Write(patched > 0 ? "Menu keys: " + std::to_string(patched) + " GetAsyncKeyState slot(s) of the host hooked"
                           : "Menu keys: the host's GetAsyncKeyState import wasn't found");
}

void MenuKeyBlock::InstallKept() {
    int patched = 0;
    for (void** cell : FindKeptPointers(DarnerNative(), reinterpret_cast<void*>(g_original), kMostSlots)) {
        if (Hook(cell)) ++patched;
    }
    if (patched == 0) return;
    g_keptFound = true;
    log::Write("Menu keys: TrueKeys' GetAsyncKeyState hooked too");
}

}  // namespace vicex::gta6
