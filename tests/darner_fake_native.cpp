// Stands in for Darner Native's library in native_test: like it, it asks
// Windows for the keys through its own import table, and also through an
// address it looks up on its first use and keeps.
#include <windows.h>
#include <xinput.h>

extern "C" void* __imp_GetAsyncKeyState;
extern "C" void* __imp_XInputGetState;

namespace {
void* volatile g_kept = nullptr;
}

extern "C" __declspec(dllexport) void fake_look_up() {
    g_kept = reinterpret_cast<void*>(GetProcAddress(GetModuleHandleW(L"user32.dll"), "GetAsyncKeyState"));
}

extern "C" __declspec(dllexport) void fake_cells(void** import, void** kept, void** pad) {
    *import = *static_cast<void* volatile*>(&__imp_GetAsyncKeyState);
    *kept = g_kept;
    *pad = *static_cast<void* volatile*>(&__imp_XInputGetState);
}

// Only so that the imports are there.
extern "C" __declspec(dllexport) int fake_read(int key) {
    XINPUT_STATE state{};
    return GetAsyncKeyState(key) + static_cast<int>(XInputGetState(0, &state));
}
