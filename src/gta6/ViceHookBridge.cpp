#include "gta6/ViceHookBridge.h"

namespace vicex::gta6 {

namespace {

// The one script ViceX gives ViceHook: what it calls and whether to stop.
std::atomic<void (*)()> g_work{nullptr};
std::atomic<void (*)(DWORD)> g_wait{nullptr};
std::atomic<bool> g_stop{false};
// ViceX's code is running in the script (between ViceHook resuming it and
// it waiting again).
std::atomic<bool> g_running{false};

}  // namespace

bool ViceHookBridge::Find() {
    const HMODULE hook = GetModuleHandleW(L"ViceHook.dll");
    if (hook == nullptr) return false;
    register_ = reinterpret_cast<RegisterFn>(GetProcAddress(hook, "scriptRegister"));
    unregister_ = reinterpret_cast<UnregisterFn>(GetProcAddress(hook, "scriptUnregister"));
    wait_ = reinterpret_cast<WaitFn>(GetProcAddress(hook, "scriptWait"));
    const auto version = reinterpret_cast<VersionFn>(GetProcAddress(hook, "getHookVersion"));
    if (register_ == nullptr || unregister_ == nullptr || wait_ == nullptr || version == nullptr) {
        register_ = nullptr;
        return false;
    }
    version_ = version();
    return true;
}

void ViceHookBridge::Main() {
    // ViceHook's scripts loop for good and wait each time round; returning
    // ends the script, and ViceHook never comes back into it.
    for (;;) {
        g_running = true;
        if (g_stop.load()) break;
        if (const auto work = g_work.load()) work();
        g_running = false;
        const auto wait = g_wait.load();
        if (wait == nullptr) break;
        wait(0);
    }
    g_running = false;
}

bool ViceHookBridge::Start(void (*work)()) {
    if (on_ || register_ == nullptr) return false;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR>(&ViceHookBridge::Main), &self_)) {
        return false;
    }
    g_work = work;
    g_wait = wait_;
    g_stop = false;
    register_(self_, &ViceHookBridge::Main);
    on_ = true;
    return true;
}

void ViceHookBridge::Stop(unsigned waitMs) {
    if (!on_) return;
    on_ = false;
    g_stop = true;
    g_work = nullptr;
    // Marked dead, ViceHook never resumes the script again and drops it
    // where it waits.
    unregister_(self_);
    for (unsigned waited = 0; g_running.load() && waited < waitMs; waited += 10) Sleep(10);
    // The few instructions from clearing g_running to ViceHook's wait.
    Sleep(50);
}

}  // namespace vicex::gta6
