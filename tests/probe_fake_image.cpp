// A stand-in for GTA VI's image, for probe_test: a clock that runs fast (a
// game minute every 200 ms) in its writable data, next to numbers that change
// at random, a frame counter and a lot of data that never changes.
#include <windows.h>

#include <atomic>
#include <cstdint>

namespace {

struct Clock {
    int hour;
    int minute;
    int second;
};

volatile Clock g_clock = {13, 58, 0};
volatile int g_noise[64] = {1};
volatile std::uint32_t g_frames = 1;
volatile float g_secondsOfDay = 1.0f;
char g_quiet[4 << 20];  // a big block of zeros, like the game's
std::atomic<bool> g_run{false};
HANDLE g_thread = nullptr;

DWORD WINAPI Tick(void*) {
    const ULONGLONG start = GetTickCount64();
    const double startSeconds = 13 * 3600.0 + 58 * 60.0;
    unsigned seed = 1;
    while (g_run.load()) {
        const double gameSeconds = startSeconds + static_cast<double>(GetTickCount64() - start) * 0.3;
        const long long total = static_cast<long long>(gameSeconds) % 86400;
        g_clock.hour = static_cast<int>(total / 3600);
        g_clock.minute = static_cast<int>(total / 60 % 60);
        g_clock.second = static_cast<int>(total % 60);
        g_secondsOfDay = static_cast<float>(total);
        for (auto& noise : g_noise) {
            seed = seed * 1103515245u + 12345u;
            noise = static_cast<int>((seed >> 16) % 60);
        }
        g_frames = g_frames + 1;
        Sleep(5);
    }
    return 0;
}

}  // namespace

extern "C" __declspec(dllexport) void fake_start() {
    static_cast<volatile char*>(g_quiet)[0] = 0;  // keep the block
    g_run = true;
    g_thread = CreateThread(nullptr, 0, Tick, nullptr, 0, nullptr);
}

extern "C" __declspec(dllexport) void fake_stop() {
    g_run = false;
    if (g_thread != nullptr) {
        WaitForSingleObject(g_thread, INFINITE);
        CloseHandle(g_thread);
        g_thread = nullptr;
    }
}

// Where the minutes are, from the start of this image.
extern "C" __declspec(dllexport) std::uint32_t fake_minute_rva() {
    HMODULE self = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&fake_minute_rva), &self);
    return static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&g_clock.minute) -
                                      reinterpret_cast<std::uintptr_t>(self));
}
