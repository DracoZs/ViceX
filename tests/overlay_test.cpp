// ViceX's window over the game's: a stand-in game window that puts itself
// above the others, as VODKA's does when it gets the focus back. Small
// windows, never activated, for about a second.
#include "gta6/Overlay.h"

#include <windows.h>

#include <objidl.h>

#include <algorithm>
using std::max;
using std::min;
#include <gdiplus.h>

#include <cstdio>

namespace {

int g_failures = 0;

void Check(bool ok, const char* what) {
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++g_failures;
}

HWND FindOverlay() {
    HWND window = nullptr;
    while ((window = FindWindowExW(nullptr, window, L"ViceXOverlay", nullptr)) != nullptr) {
        DWORD process = 0;
        GetWindowThreadProcessId(window, &process);
        if (process == GetCurrentProcessId()) return window;
    }
    return nullptr;
}

bool Above(HWND a, HWND b) {
    for (HWND w = GetWindow(b, GW_HWNDPREV); w != nullptr; w = GetWindow(w, GW_HWNDPREV)) {
        if (w == a) return true;
    }
    return false;
}

// The frames ViceX draws in `ms`, all with the same line on screen (the FPS counter).
void Frames(vicex::gta6::Overlay& overlay, DWORD ms, bool visible = true) {
    const DWORD until = GetTickCount() + ms;
    while (static_cast<int>(until - GetTickCount()) > 0) {
        vicex::gta6::Overlay::PumpMessages();
        overlay.Track();
        overlay.Begin();
        overlay.Box(0.1f, 0.1f, 0.3f, 0.2f, {255, 255, 255, 255});
        overlay.Present(visible);
        Sleep(16);
    }
}

// The game topmost with ViceX's window right under it. Said as an order between
// the two: Windows doesn't let a program in the background go over them all.
void ToTop(HWND game, HWND under) {
    constexpr UINT kKeep = SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE;
    SetWindowPos(game, HWND_TOPMOST, 0, 0, 0, 0, kKeep);
    SetWindowPos(under, game, 0, 0, 0, 0, kKeep);
}

}  // namespace

int main() {
    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR gdiplus = 0;
    if (Gdiplus::GdiplusStartup(&gdiplus, &input, nullptr) != Gdiplus::Ok) return 2;

    WNDCLASSW type{};
    type.lpfnWndProc = DefWindowProcW;
    type.hInstance = GetModuleHandleW(nullptr);
    type.lpszClassName = L"StandInGame";
    RegisterClassW(&type);
    const HWND game = CreateWindowExW(WS_EX_NOACTIVATE, L"StandInGame", L"game", WS_POPUP, 40, 40, 320, 180, nullptr, nullptr,
                                      type.hInstance, nullptr);
    ShowWindow(game, SW_SHOWNOACTIVATE);
    {
        vicex::gta6::Overlay overlay;
        Frames(overlay, 100);
        const HWND window = FindOverlay();
        Check(window != nullptr && IsWindowVisible(window), "ViceX's window is shown");
        Check(Above(window, game), "it starts above the game");

        ToTop(game, window);
        Check(Above(game, window), "the game puts itself above it");
        Frames(overlay, 400);
        Check(Above(window, game), "ViceX comes back above the game while it stays on screen");

        ToTop(game, window);
        Frames(overlay, 50, false);
        Check(!IsWindowVisible(window), "hidden while the game isn't in front");
        Frames(overlay, 50);
        Check(IsWindowVisible(window) && Above(window, game), "above again when shown again");
    }
    DestroyWindow(game);
    Gdiplus::GdiplusShutdown(gdiplus);
    std::printf(g_failures == 0 ? "overlay: all checks passed\n" : "overlay: %d failed\n", g_failures);
    return g_failures == 0 ? 0 : 1;
}
