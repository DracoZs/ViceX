// ViceX's window over the game's: a stand-in game window that puts itself
// above the others, as VODKA's does when it gets the focus back. Small
// windows, never activated, for about a second.
#include "gta6/Amount.h"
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

float g_dim = 0.0f;  // how dark the game is asked to be, in every frame

// The frames ViceX draws in `ms`, all with the same line on screen (the FPS counter).
void Frames(vicex::gta6::Overlay& overlay, DWORD ms, bool visible = true) {
    const DWORD until = GetTickCount() + ms;
    while (static_cast<int>(until - GetTickCount()) > 0) {
        vicex::gta6::Overlay::PumpMessages();
        overlay.Track();
        overlay.Begin();
        overlay.Box(0.1f, 0.1f, 0.3f, 0.2f, {255, 255, 255, 255});
        overlay.Dim(g_dim);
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

// Amounts of money, as they're typed.
void Amounts() {
    using namespace vicex::gta6::amount;
    Check(Digits(L"$01,250 a") == L"1250" && Digits(L"000").empty(), "only the digits, without zeros in front");
    Check(Grouped(L"1") == L"1" && Grouped(L"123") == L"123" && Grouped(L"1234") == L"1,234" && Grouped(L"999999999") == L"999,999,999", "a comma every three");
    Check(Value(L"1,250,000") == 1250000 && Value(L"") == -1 && Value(L"abc") == -1 && Value(L"99999999999999999999") == -1, "the amount typed, or none");
    Check(Dollars(0) == L"$0" && Dollars(20000) == L"$20,000", "an amount to show");
    // "1,234" with a 9 typed after the 1: the caret stays after the 9.
    Check(Grouped(Digits(L"19,234")) == L"19,234" && Caret(L"19,234", 2, L"19,234") == 2, "typing in the middle stays there");
    Check(Caret(L"1234", 4, L"1,234") == 5 && Caret(L"1234", 1, L"1,234") == 1 && Caret(L"1234", 0, L"1,234") == 0, "and at the ends");
}

int main() {
    Amounts();
    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR gdiplus = 0;
    if (Gdiplus::GdiplusStartup(&gdiplus, &input, nullptr) != Gdiplus::Ok) return 2;

    WNDCLASSW type{};
    type.lpfnWndProc = DefWindowProcW;
    type.hInstance = GetModuleHandleW(nullptr);
    type.lpszClassName = L"StandInGame";
    RegisterClassW(&type);
    // What the native engines show while they prepare isn't the game: ViceX would start on it too soon.
    for (const wchar_t* name : {L"darner-waiting", L"leonida-native-waiting", L"tequila-waiting", L"suspect-waiting", L"SuspectNativePreload",
                                L"SuspectNativeProfiles"}) {
        WNDCLASSW waiting = type;
        waiting.lpszClassName = name;
        RegisterClassW(&waiting);
        const HWND window = CreateWindowExW(WS_EX_NOACTIVATE, name, L"Grand Theft Auto VI", WS_POPUP, 40, 40, 320, 180, nullptr, nullptr,
                                            type.hInstance, nullptr);
        ShowWindow(window, SW_SHOWNOACTIVATE);
        Check(window != nullptr && IsWindowVisible(window) && !vicex::gta6::Overlay::GameHasWindow(), "an engine's preparing window isn't the game's");
        DestroyWindow(window);
    }
    const HWND game = CreateWindowExW(WS_EX_NOACTIVATE, L"StandInGame", L"game", WS_POPUP, 40, 40, 320, 180, nullptr, nullptr,
                                      type.hInstance, nullptr);
    ShowWindow(game, SW_SHOWNOACTIVATE);
    Check(vicex::gta6::Overlay::GameHasWindow(), "the game's own window is found");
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

        // The game darker behind the welcome screen: a window of its own between the two.
        g_dim = 0.4f;
        Frames(overlay, 100);
        const HWND dim = FindWindowExW(nullptr, nullptr, L"ViceXDim", nullptr);
        BYTE alpha = 0;
        RECT dark{}, whole{};
        Check(dim != nullptr && IsWindowVisible(dim) && Above(window, dim) && Above(dim, game), "the dark window is over the game and under ViceX's");
        Check(GetLayeredWindowAttributes(dim, nullptr, &alpha, nullptr) && alpha == 102, "as dark as asked");
        Check(GetWindowRect(dim, &dark) && GetWindowRect(game, &whole) && EqualRect(&dark, &whole), "it covers the game's window, no more");
        Check((GetWindowLongW(dim, GWL_EXSTYLE) & (WS_EX_TRANSPARENT | WS_EX_NOACTIVATE)) == (WS_EX_TRANSPARENT | WS_EX_NOACTIVATE), "clicks go through it");
        ToTop(game, window);
        SetWindowPos(dim, game, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        Frames(overlay, 400);
        Check(Above(window, dim) && Above(dim, game), "it comes back above the game with ViceX's");
        Frames(overlay, 50, false);
        Check(!IsWindowVisible(dim), "gone while the game isn't in front");
        Frames(overlay, 50);
        Check(IsWindowVisible(dim) != FALSE, "and back with it");
        overlay.Begin();
        overlay.Dim(0.4f);
        overlay.Present(true);
        Check(IsWindowVisible(dim) && !IsWindowVisible(window) && Above(dim, game), "the game can be dark with nothing drawn over it (the text box)");
        g_dim = 0.0f;
        Frames(overlay, 50);
        Check(!IsWindowVisible(dim) && IsWindowVisible(window), "gone when nothing asks for it");
    }
    DestroyWindow(game);
    Gdiplus::GdiplusShutdown(gdiplus);
    std::printf(g_failures == 0 ? "overlay: all checks passed\n" : "overlay: %d failed\n", g_failures);
    return g_failures == 0 ? 0 : 1;
}
