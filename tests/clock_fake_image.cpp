// A stand-in for GTA VI's image, for clock_test: the three small functions
// GameClock looks for (src/gta6/GameClock.h), in code of their own, pointing
// at a clock in this DLL's data, and a thread that runs that clock fast (a
// game minute every 20 ms) once the "story" has started, unless it's paused.
#include <windows.h>

#include <atomic>
#include <cstdint>
#include <cstring>

namespace {

struct TimeOfDay {
    volatile std::int32_t hour, minute, second, millisecond;
};

// A date, then the time of day, as in the game.
struct Clock {
    volatile std::int32_t date[4];
    TimeOfDay time;
};

Clock g_clock = {{1, 0, 1970, 0}, {6, 0, 0, 0}};
TimeOfDay& g_time = g_clock.time;
volatile std::uint8_t g_pause = 0;
volatile std::uint8_t g_otherPause = 0;
volatile std::uint8_t g_fixedRate = 0;
volatile std::int32_t g_msPerMinute = 0;  // 0 until fake_begin_story, as in the game
volatile float g_scale = 1.0f;
char g_padding[2 << 20];  // the image has to look big enough
std::atomic<bool> g_run{false};
HANDLE g_thread = nullptr;

// The functions, with their rip-relative operands filled in by fake_start.
// (A code section can't be made writable here: fake_start unprotects it.)
#pragma section(".vxclk", read, execute)
__declspec(allocate(".vxclk")) std::uint8_t g_code[] = {
    0xCC, 0xCC,
    // 2: minutes of the day
    0x6B, 0x05, 0, 0, 0, 0, 0x3C,  // imul eax,[hour],60
    0x03, 0x05, 0, 0, 0, 0,        // add eax,[minute]
    0xC3, 0xCC, 0xCC,
    // 18: is the clock paused, and the function after it
    0x8A, 0x05, 0, 0, 0, 0,  // mov al,[pause]
    0x0A, 0x05, 0, 0, 0, 0,  // or al,[other pause]
    0x24, 0x01, 0xC3, 0xCC,
    0x48, 0x83, 0xEC, 0x28,        // sub rsp,28h
    0x48, 0x8D, 0x0D, 0, 0, 0, 0,  // lea rcx,[clock]
    0xCC, 0xCC, 0xCC,
    // 48: a game minute's milliseconds
    0x80, 0x3D, 0, 0, 0, 0, 0x00,  // cmp byte [fixed],0
    0x8B, 0x05, 0, 0, 0, 0,        // mov eax,[ms per minute]
    0x75, 0x08,                    // jne
    0xC5, 0xFA, 0x10, 0x05, 0, 0, 0, 0,  // vmovss xmm0,[scale]
    0xC3,
};

// Points the rel32 at g_code[at], of an instruction that ends at g_code[end], at target.
void Point(std::size_t at, std::size_t end, const volatile void* target) {
    const auto rel = static_cast<std::int32_t>(reinterpret_cast<std::intptr_t>(target) -
                                               reinterpret_cast<std::intptr_t>(g_code + end));
    std::memcpy(g_code + at, &rel, 4);
}

DWORD WINAPI Tick(void*) {
    while (g_run.load()) {
        if (g_msPerMinute > 0 && (g_pause | g_otherPause) == 0) {
            // Like the game: read the hour and minute, move on, write them back.
            std::int32_t hour = g_time.hour;
            std::int32_t minute = g_time.minute + 1;
            if (minute >= 60) {
                minute = 0;
                hour = (hour + 1) % 24;
            }
            g_time.hour = hour;
            g_time.minute = minute;
            g_time.second = 0;
        }
        Sleep(20);
    }
    return 0;
}

}  // namespace

extern "C" __declspec(dllexport) void fake_start() {
    static_cast<volatile char*>(g_padding)[0] = 0;  // keep the block
    DWORD was = 0;
    VirtualProtect(g_code, sizeof(g_code), PAGE_EXECUTE_READWRITE, &was);
    Point(4, 9, &g_time.hour);
    Point(11, 15, &g_time.minute);
    Point(20, 24, &g_pause);
    Point(26, 30, &g_otherPause);
    Point(41, 45, &g_clock);
    Point(50, 55, &g_fixedRate);
    Point(57, 61, &g_msPerMinute);
    Point(67, 71, &g_scale);
    VirtualProtect(g_code, sizeof(g_code), was, &was);
    FlushInstructionCache(GetCurrentProcess(), g_code, sizeof(g_code));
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

extern "C" __declspec(dllexport) void fake_begin_story() { g_msPerMinute = 5000; }

// Where the clock's pieces are, as addresses, for the test to compare.
extern "C" __declspec(dllexport) void fake_addresses(const void** time, const void** pause, const void** msPerMinute) {
    *time = const_cast<const std::int32_t*>(&g_time.hour);
    *pause = const_cast<const std::uint8_t*>(&g_pause);
    *msPerMinute = const_cast<const std::int32_t*>(&g_msPerMinute);
}
