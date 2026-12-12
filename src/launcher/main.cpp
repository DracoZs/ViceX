// ViceX.exe, the unified launcher. One window for every ViceX edition (one
// per game host: darner and larp): it shows what's installed, checks GTA Hub
// for new releases when asked (and when it opens, if the setting is on),
// installs or updates an edition only when the player clicks Install or
// Update, updates itself the same way, and loads ViceX into GTA VI when the
// player clicks Launch.
//
// The work is in LauncherApp (no window), the drawing in ui/LauncherUi on
// Direct2D. This file is the window: frameless with its own title bar
// buttons, resizable, per-monitor DPI, and drawn only when something
// changes or moves, so it uses no CPU while it sits there.
//
// Modes for checking it without a person clicking:
//   --render-screens <folder>  draws every page and dialog into PNG files
//   --smoke-test <file.json>   (test builds) runs for real, then writes what it saw
//   --after-update <pid> <event>  started by the previous launcher after a self-update
//
// It runs with the player's normal rights, loads ViceX only into the game's
// own process, and talks to GTA Hub (git.gtahub.st) over HTTPS; with the
// "compare darner and larp" setting on, it also reads larp's public release
// list on GitHub (api.github.com), to say when a newer larp is out.
//
// It works the same portable (ViceX.exe anywhere) and installed by
// ViceX-Setup.exe (InstallLayout.h); installed, it keeps the version shown
// in Windows' Apps list current after it updates itself.
#include <windows.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <windowsx.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <memory>
#include <optional>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include "launcher/InstallLayout.h"
#include "launcher/LauncherApp.h"
#include "launcher/LauncherVersion.h"
#include "launcher/SelfUpdate.h"
#include "launcher/WinHttp.h"
#include "launcher/WinSystem.h"
#include "launcher/resource.h"
#include "launcher/ui/Gfx.h"
#include "launcher/ui/LauncherUi.h"
#include "launcher/ui/Screens.h"

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "user32.lib")

namespace fs = std::filesystem;
using namespace vicex;

namespace {

constexpr UINT kViewChanged = WM_APP + 1;
constexpr UINT kQuitForUpdate = WM_APP + 2;
constexpr UINT_PTR kToastTimer = 1;
constexpr UINT_PTR kClockTimer = 2;
constexpr UINT_PTR kSmokeTimer = 3;
constexpr UINT_PTR kFrameTimer = 4;  // steady loops and the ambient light
constexpr int kDefaultWidth = 1200;
constexpr int kDefaultHeight = 760;
constexpr int kMinWidth = 960;
constexpr int kMinHeight = 620;

struct Window {
    HWND hwnd = nullptr;
    UINT dpi = 96;
    std::unique_ptr<ui::Gfx> gfx;
    std::unique_ptr<ui::LauncherUi> ui;
    launcher::LauncherApp* app = nullptr;
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    bool tracking = false;
    bool toastTimer = false;
    UINT frameEvery = 0;     // kFrameTimer's interval in ms, 0 while it's off
    double lastInput = 0;    // it stops a while after the last mouse or key
    HANDLE single = nullptr;
    launcher::AfterUpdate after;
    bool confirmed = false;
    std::atomic<HWND> target{nullptr};
    // --smoke-test
    fs::path smokeOut;
    std::string smokeAction;  // "", "install:<key>", "restore:<key>", "update-launcher"
    bool smokeActed = false;
    double smokeActedAt = 0;
    double smokeStarted = 0;
    int smokeSeconds = 60;
    fs::path smokePng;
};
Window g;

double Seconds() {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - g.start).count();
}

std::int64_t UnixNow() { return static_cast<std::int64_t>(std::time(nullptr)); }

float Scale() { return static_cast<float>(g.dpi) / 96.0f; }

fs::path KnownFolder(REFKNOWNFOLDERID id) {
    PWSTR path = nullptr;
    fs::path out;
    if (SUCCEEDED(SHGetKnownFolderPath(id, KF_FLAG_DEFAULT, nullptr, &path))) out = path;
    CoTaskMemFree(path);
    return out;
}

[[maybe_unused]] std::wstring Env(const wchar_t* name) {
    wchar_t buffer[2048] = {};
    const DWORD n = GetEnvironmentVariableW(name, buffer, 2048);
    return n > 0 && n < 2048 ? std::wstring(buffer, n) : std::wstring();
}

fs::path ThisExe() {
    std::wstring path(32768, L'\0');
    const DWORD n = GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size()));
    path.resize(n);
    return path;
}

std::wstring UserName() {
    wchar_t name[256] = {};
    DWORD size = 256;
    if (!GetUserNameW(name, &size)) return L"";
    std::wstring out = name;
    // Account names like "alex" read better with a capital.
    if (!out.empty()) out[0] = static_cast<wchar_t>(towupper(out[0]));
    return out;
}

void RequestFrame() {
    if (g.hwnd != nullptr) InvalidateRect(g.hwnd, nullptr, FALSE);
}

// ---------- What the interface asks of Windows ----------

std::optional<fs::path> PickFolder(const std::wstring& title) {
    IFileOpenDialog* dialog = nullptr;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog)))) {
        return std::nullopt;
    }
    std::optional<fs::path> out;
    DWORD options = 0;
    dialog->GetOptions(&options);
    dialog->SetOptions(options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST);
    dialog->SetTitle(title.c_str());
    if (SUCCEEDED(dialog->Show(g.hwnd))) {
        IShellItem* item = nullptr;
        if (SUCCEEDED(dialog->GetResult(&item))) {
            PWSTR path = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path))) out = fs::path(path);
            CoTaskMemFree(path);
            item->Release();
        }
    }
    dialog->Release();
    return out;
}

void OpenFolder(const fs::path& folder) {
    fs::path target = folder;
    std::error_code ec;
    while (!target.empty() && !fs::is_directory(target, ec) && target.has_parent_path() && target.parent_path() != target) {
        target = target.parent_path();
    }
    if (!target.empty()) ShellExecuteW(g.hwnd, L"open", target.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

void OpenUrl(const std::string& url) {
    // Only web pages; never a file or another kind of link.
    if (url.rfind("https://", 0) != 0 && url.rfind(launcher::ReleasesSiteBase() + "/", 0) != 0) return;
    ShellExecuteW(g.hwnd, L"open", ui::Widen(url).c_str(), nullptr, nullptr, SW_SHOWNORMAL);
}

bool CopyText(const std::wstring& text) {
    if (!OpenClipboard(g.hwnd)) return false;
    EmptyClipboard();
    const std::size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes);
    bool ok = false;
    if (memory != nullptr) {
        void* p = GlobalLock(memory);
        if (p != nullptr) {
            std::memcpy(p, text.c_str(), bytes);
            GlobalUnlock(memory);
            ok = SetClipboardData(CF_UNICODETEXT, memory) != nullptr;
        }
        if (!ok) GlobalFree(memory);
    }
    CloseClipboard();
    return ok;
}

// ---------- --smoke-test ----------

std::string JsonEscape(const std::string& s) {
    std::string out;
    for (char c : s) {
        if (c == '"' || c == '\\') {
            out += '\\';
            out += c;
        } else if (c == '\n') {
            out += "\\n";
        } else if (c == '\r') {
        } else if (static_cast<unsigned char>(c) < 0x20) {
            out += ' ';
        } else {
            out += c;
        }
    }
    return out;
}

const char* CardName(launcher::CardState s) {
    switch (s) {
        case launcher::CardState::Loading: return "loading";
        case launcher::CardState::Installed: return "installed";
        case launcher::CardState::UpToDate: return "up-to-date";
        case launcher::CardState::UpdateAvailable: return "update-available";
        case launcher::CardState::NotInstalled: return "not-installed";
        case launcher::CardState::NotPublished: return "not-published";
        case launcher::CardState::Downloading: return "downloading";
        case launcher::CardState::Verifying: return "verifying";
        case launcher::CardState::Installing: return "installing";
        case launcher::CardState::Error: return "error";
    }
    return "?";
}

void WriteSmoke(const launcher::LauncherView& v, const char* outcome) {
    std::ofstream out(g.smokeOut, std::ios::binary | std::ios::trunc);
    out << "{\n  \"outcome\": \"" << outcome << "\",\n  \"launcher\": \"" << launcher::kLauncherVersion << "\",\n";
    out << "  \"afterUpdate\": " << (g.after.active ? "true" : "false") << ",\n";
    out << "  \"checkedOnce\": " << (v.checkedOnce ? "true" : "false") << ",\n  \"offline\": " << (v.offline ? "true" : "false")
        << ",\n  \"fromCache\": " << (v.fromCache ? "true" : "false") << ",\n  \"checkError\": \"" << JsonEscape(v.checkError)
        << "\",\n";
    out << "  \"launcherOffer\": \"" << (v.launcherOffer ? v.launcherOffer->version.ToString() : "") << "\",\n";
    out << "  \"launcherError\": \"" << JsonEscape(v.launcherError) << "\",\n  \"editions\": [\n";
    for (std::size_t i = 0; i < v.editions.size(); ++i) {
        const auto& e = v.editions[i];
        out << "    {\"key\": \"" << e.product->key << "\", \"state\": \"" << CardName(e.state) << "\", \"installed\": \""
            << JsonEscape(e.install.versionText) << "\", \"present\": " << (e.install.present ? "true" : "false")
            << ", \"how\": \"" << e.install.howKnown << "\", \"backup\": " << (e.install.hasBackup ? "true" : "false")
            << ", \"settings\": " << (e.install.hasSettings ? "true" : "false") << ", \"offer\": \""
            << (e.offer ? e.offer->version.ToString() : "") << "\", \"error\": \"" << JsonEscape(e.error)
            << "\", \"host\": " << (e.host.found ? "true" : "false") << "}" << (i + 1 < v.editions.size() ? "," : "") << "\n";
    }
    out << "  ],\n  \"notices\": [\n";
    for (std::size_t i = 0; i < v.notices.size(); ++i) {
        out << "    \"" << JsonEscape(v.notices[i].title + ": " + v.notices[i].text) << "\"" << (i + 1 < v.notices.size() ? "," : "")
            << "\n";
    }
    out << "  ],\n  \"diagnostics\": \"" << JsonEscape(g.ui ? ui::Narrow(g.ui->Diagnostics(v)) : std::string()) << "\"\n}\n";
}

void SmokeTick() {
    const launcher::LauncherView v = g.app->View();
    const double elapsed = Seconds() - g.smokeStarted;
    const bool settled = v.ready && !v.checking && (v.checkedOnce || !v.checkError.empty() || v.offline);
    bool busy = v.launcherState == launcher::LauncherUpdateState::Downloading ||
                v.launcherState == launcher::LauncherUpdateState::Restarting;
    for (const auto& e : v.editions) {
        if (e.state == launcher::CardState::Downloading || e.state == launcher::CardState::Verifying ||
            e.state == launcher::CardState::Installing) {
            busy = true;
        }
    }
    if (settled && !busy && !g.smokeActed && !g.smokeAction.empty()) {
        g.smokeActed = true;
        g.smokeActedAt = Seconds();
        if (g.smokeAction == "update-launcher") {
            g.app->UpdateLauncher();
        } else if (g.smokeAction.rfind("install:", 0) == 0) {
            if (const launcher::Product* p = launcher::ProductByKey(g.smokeAction.substr(8))) g.app->Install(p->id);
        } else if (g.smokeAction.rfind("restore:", 0) == 0) {
            if (const launcher::Product* p = launcher::ProductByKey(g.smokeAction.substr(8))) g.app->RestorePrevious(p->id);
        }
        return;
    }
    // A restore runs on the worker without a busy state: give it a moment.
    const bool done = settled && !busy && (g.smokeAction.empty() || (g.smokeActed && Seconds() - g.smokeActedAt > 1.5));
    if (done || elapsed > g.smokeSeconds) {
        // One more frame, to prove the window draws this state.
        RedrawWindow(g.hwnd, nullptr, nullptr, RDW_INVALIDATE | RDW_UPDATENOW);
        WriteSmoke(v, done ? "settled" : "timeout");
        if (!g.smokePng.empty()) ui::RenderView(v, g.smokePng, 1200, 760, 1.0f, ui::Page::Home);
        KillTimer(g.hwnd, kSmokeTimer);
        DestroyWindow(g.hwnd);
    }
}

// ---------- The window ----------

void Paint() {
    if (!g.gfx || !g.ui) return;
    const launcher::LauncherView view = g.app->View();
    const auto toasts = g.app->TakeToasts();
    const double t = Seconds();
    if (!toasts.empty()) g.ui->AddToasts(toasts, t);
    const bool moving = g.ui->Draw(view, t, UnixNow());
    if (g.gfx->Lost()) {
        g.gfx->BindWindow(g.hwnd, g.dpi);
        InvalidateRect(g.hwnd, nullptr, FALSE);
        return;
    }
    if (moving) InvalidateRect(g.hwnd, nullptr, FALSE);
    // Transitions draw at the display's rate (above). Without one, a steady
    // loop while work goes on (spinner, progress, the check's sweep) draws
    // about 30 frames a second; failing that, the background's slow light
    // draws 20 a second, only while the window is in front, not minimized,
    // used in the last minute, and Reduce motion is off (AmbientWanted).
    const bool shown = g.smokeOut.empty() && !IsIconic(g.hwnd);
    const bool busy = !moving && shown && g.ui->Looping();
    const bool ambient = !moving && !busy && shown && g.ui->AmbientWanted() && GetForegroundWindow() == g.hwnd &&
                         t - g.lastInput < 60.0;
    const UINT every = busy ? 33 : ambient ? 50 : 0;
    if (every != g.frameEvery) {
        g.frameEvery = every;
        if (every != 0) {
            SetTimer(g.hwnd, kFrameTimer, every, nullptr);
        } else {
            KillTimer(g.hwnd, kFrameTimer);
        }
    }
    if (g.ui->HasToasts() != g.toastTimer) {
        g.toastTimer = g.ui->HasToasts();
        if (g.toastTimer) {
            SetTimer(g.hwnd, kToastTimer, 250, nullptr);
        } else {
            KillTimer(g.hwnd, kToastTimer);
        }
    }
    // The new launcher's window works: tell the old one it can go.
    if (g.after.active && !g.confirmed) {
        g.confirmed = true;
        launcher::ConfirmUpdated(g.after);
    }
}

LRESULT HitTest(HWND hwnd, LPARAM lParam) {
    POINT p{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
    ScreenToClient(hwnd, &p);
    RECT client{};
    GetClientRect(hwnd, &client);
    if (!IsZoomed(hwnd)) {
        const int edge = static_cast<int>(6 * Scale());
        const bool left = p.x < edge;
        const bool right = p.x >= client.right - edge;
        const bool top = p.y < edge;
        const bool bottom = p.y >= client.bottom - edge;
        if (top && left) return HTTOPLEFT;
        if (top && right) return HTTOPRIGHT;
        if (bottom && left) return HTBOTTOMLEFT;
        if (bottom && right) return HTBOTTOMRIGHT;
        if (left) return HTLEFT;
        if (right) return HTRIGHT;
        if (top) return HTTOP;
        if (bottom) return HTBOTTOM;
    }
    if (g.ui && g.ui->IsCaption(static_cast<float>(p.x) / Scale(), static_cast<float>(p.y) / Scale())) return HTCAPTION;
    return HTCLIENT;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_NCCALCSIZE:
            if (wParam == TRUE) {
                // The whole window is client area; maximized, keep it on the screen.
                if (IsZoomed(hwnd)) {
                    auto* params = reinterpret_cast<NCCALCSIZE_PARAMS*>(lParam);
                    const int fx = GetSystemMetricsForDpi(SM_CXFRAME, g.dpi) + GetSystemMetricsForDpi(SM_CXPADDEDBORDER, g.dpi);
                    const int fy = GetSystemMetricsForDpi(SM_CYFRAME, g.dpi) + GetSystemMetricsForDpi(SM_CXPADDEDBORDER, g.dpi);
                    params->rgrc[0].left += fx;
                    params->rgrc[0].right -= fx;
                    params->rgrc[0].top += fy;
                    params->rgrc[0].bottom -= fy;
                }
                return 0;
            }
            break;
        case WM_NCHITTEST: return HitTest(hwnd, lParam);
        case WM_GETMINMAXINFO: {
            auto* info = reinterpret_cast<MINMAXINFO*>(lParam);
            info->ptMinTrackSize.x = MulDiv(kMinWidth, static_cast<int>(g.dpi), 96);
            info->ptMinTrackSize.y = MulDiv(kMinHeight, static_cast<int>(g.dpi), 96);
            return 0;
        }
        case WM_SIZE:
            if (g.gfx) g.gfx->Resize(LOWORD(lParam), HIWORD(lParam), g.dpi);
            RequestFrame();
            return 0;
        case WM_DPICHANGED: {
            g.dpi = HIWORD(wParam);
            const auto* suggested = reinterpret_cast<const RECT*>(lParam);
            SetWindowPos(hwnd, nullptr, suggested->left, suggested->top, suggested->right - suggested->left,
                         suggested->bottom - suggested->top, SWP_NOZORDER | SWP_NOACTIVATE);
            RECT client{};
            GetClientRect(hwnd, &client);
            if (g.gfx) g.gfx->Resize(static_cast<UINT>(client.right), static_cast<UINT>(client.bottom), g.dpi);
            RequestFrame();
            return 0;
        }
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            EndPaint(hwnd, &ps);
            Paint();
            return 0;
        }
        case WM_ERASEBKGND: return 1;
        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT && g.ui) {
                SetCursor(LoadCursorW(nullptr, g.ui->OverButton() ? IDC_HAND : IDC_ARROW));
                return TRUE;
            }
            break;
        case WM_MOUSEMOVE:
            if (!g.tracking) {
                TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&track);
                g.tracking = true;
            }
            g.lastInput = Seconds();
            if (g.ui) g.ui->MouseMove(GET_X_LPARAM(lParam) / Scale(), GET_Y_LPARAM(lParam) / Scale());
            return 0;
        case WM_MOUSELEAVE:
            g.tracking = false;
            if (g.ui) g.ui->MouseLeave();
            return 0;
        case WM_LBUTTONDOWN:
            SetCapture(hwnd);
            if (g.ui) g.ui->MouseDown(GET_X_LPARAM(lParam) / Scale(), GET_Y_LPARAM(lParam) / Scale());
            return 0;
        case WM_LBUTTONUP:
            ReleaseCapture();
            if (g.ui) g.ui->MouseUp(GET_X_LPARAM(lParam) / Scale(), GET_Y_LPARAM(lParam) / Scale());
            return 0;
        case WM_MOUSEWHEEL: {
            POINT p{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hwnd, &p);
            if (g.ui) {
                g.ui->Wheel(static_cast<float>(p.x) / Scale(), static_cast<float>(p.y) / Scale(),
                            static_cast<float>(GET_WHEEL_DELTA_WPARAM(wParam)) / WHEEL_DELTA);
            }
            return 0;
        }
        case WM_ACTIVATE:
            g.lastInput = Seconds();
            RequestFrame();
            break;
        case WM_KEYDOWN:
            g.lastInput = Seconds();
            if (g.ui) g.ui->Key(static_cast<unsigned>(wParam), (GetKeyState(VK_CONTROL) & 0x8000) != 0);
            return 0;
        case WM_TIMER:
            if (wParam == kSmokeTimer) {
                SmokeTick();
            } else {
                RequestFrame();
            }
            return 0;
        case kViewChanged: RequestFrame(); return 0;
        case kQuitForUpdate:
            if (!g.smokeOut.empty()) WriteSmoke(g.app->View(), "updated");
            DestroyWindow(hwnd);
            return 0;
        case WM_SETTINGCHANGE: {
            BOOL animations = TRUE;
            if (g.ui && SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0)) {
                g.ui->SetSystemReduceMotion(animations == FALSE);
            }
            RequestFrame();
            break;
        }
        case WM_CLOSE:
            if (g.ui && g.app && !g.ui->RequestClose(g.app->View())) {
                RequestFrame();
                return 0;
            }
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            g.target = nullptr;
            KillTimer(hwnd, kToastTimer);
            KillTimer(hwnd, kClockTimer);
            KillTimer(hwnd, kSmokeTimer);
            KillTimer(hwnd, kFrameTimer);
            PostQuitMessage(0);
            return 0;
        default: break;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

struct Args {
    fs::path renderScreens;
    fs::path smokeTest;
    std::string smokeAction;
    fs::path smokePng;
    int smokeSeconds = 60;
};

Args ParseArgs() {
    Args a;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    for (int i = 1; argv != nullptr && i < argc; ++i) {
        const std::wstring arg = argv[i];
        const bool more = i + 1 < argc;
        if (arg == L"--render-screens" && more) {
            a.renderScreens = argv[++i];
        }
#ifdef VICEX_TEST_ENDPOINTS
        else if (arg == L"--smoke-test" && more) {
            a.smokeTest = argv[++i];
        } else if (arg == L"--smoke-action" && more) {
            a.smokeAction = ui::Narrow(argv[++i]);
        } else if (arg == L"--smoke-png" && more) {
            a.smokePng = argv[++i];
        } else if (arg == L"--smoke-seconds" && more) {
            a.smokeSeconds = _wtoi(argv[++i]);
        }
#endif
    }
    LocalFree(argv);
    return a;
}

}  // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    // DLLs loaded by name come from System32 only, so a stray DLL in the
    // download folder can't be picked up instead.
    SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return 1;

    const Args args = ParseArgs();
    if (!args.renderScreens.empty()) {
        const int code = ui::RenderScreens(args.renderScreens);
        CoUninitialize();
        return code;
    }

    g.after = launcher::ParseAfterUpdate(GetCommandLineW());
#ifdef VICEX_TEST_ENDPOINTS
    // The self-update test's broken new launcher: exits before its window works.
    if (g.after.active && !Env(L"VICEX_TEST_FAIL_AFTER_UPDATE").empty()) ExitProcess(3);
#endif
    g.smokeOut = args.smokeTest;
    g.smokeAction = args.smokeAction;
    g.smokePng = args.smokePng;
    g.smokeSeconds = args.smokeSeconds > 0 ? args.smokeSeconds : 60;

    // One launcher at a time: a second one brings the first to the front.
    // After a self-update the old launcher has already let go of it.
    g.single = CreateMutexW(nullptr, FALSE, launcher::LauncherMutexName());
    if (g.single != nullptr && GetLastError() == ERROR_ALREADY_EXISTS && !g.after.active && g.smokeOut.empty()) {
        if (const HWND other = FindWindowW(launcher::LauncherWindowClass(), nullptr)) {
            ShowWindow(other, IsIconic(other) ? SW_RESTORE : SW_SHOW);
            SetForegroundWindow(other);
        }
        CloseHandle(g.single);
        CoUninitialize();
        return 0;
    }

    const fs::path exe = ThisExe();
    // What an earlier self-update left beside this exe; it may still be closing.
    std::thread([exe] { launcher::CleanUpSelfUpdate(exe); }).detach();

    // Where things go. Test builds can point all of it at a scratch folder.
    fs::path userFolder = KnownFolder(FOLDERID_Profile);
    fs::path dataFolder = KnownFolder(FOLDERID_LocalAppData) / L"ViceX";
    // America's Launcher puts larp in %LOCALAPPDATA%\CNF-Larp, a folder the
    // search below skips (it leaves AppData alone).
    std::vector<fs::path> roots = {KnownFolder(FOLDERID_Documents), KnownFolder(FOLDERID_Desktop),
                                   KnownFolder(FOLDERID_Downloads), userFolder,
                                   KnownFolder(FOLDERID_LocalAppData) / L"CNF-Larp"};
    // Where the hosts' own installers put them (VODKA-Setup.exe: the folder
    // its HKCU key names, %LOCALAPPDATA%\\VODKA by default), searched first.
    {
        std::vector<fs::path> installed;
        for (const launcher::Product* p : launcher::Editions()) {
            if (!p->host.installRegistryKey.empty()) {
                const std::wstring key = ui::Widen(p->host.installRegistryKey);
                wchar_t value[MAX_PATH] = {};
                DWORD size = sizeof(value);
                if (RegGetValueW(HKEY_CURRENT_USER, key.c_str(), L"InstallDir", RRF_RT_REG_SZ, nullptr, value, &size) ==
                    ERROR_SUCCESS) {
                    installed.emplace_back(value);
                }
            }
            for (const std::string& dir : p->host.installDirs) {
                installed.push_back(KnownFolder(FOLDERID_LocalAppData) / fs::u8path(dir));
            }
        }
        roots.insert(roots.begin(), installed.begin(), installed.end());
    }
    for (wchar_t drive = L'C'; drive <= L'Z'; ++drive) {
        const std::wstring root = std::wstring(1, drive) + L":\\";
        if (GetDriveTypeW(root.c_str()) == DRIVE_FIXED) {
            roots.push_back(root + L"Games");
            roots.push_back(root);
        }
    }
#ifdef VICEX_TEST_ENDPOINTS
    const std::wstring testHome = Env(L"VICEX_TEST_HOME");
    if (!testHome.empty()) {
        userFolder = testHome;
        dataFolder = fs::path(testHome) / L"LocalAppData" / L"ViceX";
        roots = {fs::path(testHome)};
    }
#endif
    std::error_code ec;
    fs::create_directories(dataFolder, ec);

    launcher::WinHttp http(std::string("ViceX-Launcher/") + launcher::kLauncherVersion);
    launcher::WinSystem system;
    launcher::AppEnvironment env;
    env.exe = exe;
    env.stateFile = dataFolder / L"launcher.json";
    env.paths.userFolder = userFolder;
    env.paths.downloads = dataFolder / L"downloads";
    env.searchRoots = roots;
    env.launcherVersion = launcher::kLauncherVersion;
    env.startScript = launcher::StartScript;
    env.applySelfUpdate = [exe](const fs::path& newExe, const std::string& sha) {
        // The new launcher takes the single-instance name over.
        if (g.single != nullptr) {
            CloseHandle(g.single);
            g.single = nullptr;
        }
        std::wstring extra;
        if (!g.smokeOut.empty()) {
            fs::path next = g.smokeOut;
            next.replace_filename(next.stem().wstring() + L"-after" + next.extension().wstring());
            extra = L"--smoke-test \"" + next.wstring() + L"\" --smoke-seconds 20";
        }
        launcher::SelfUpdateResult result = launcher::ApplySelfUpdate(exe, newExe, sha, extra);
        if (!result.ok) g.single = CreateMutexW(nullptr, FALSE, launcher::LauncherMutexName());
        return result;
    };
    env.now = UnixNow;
    env.nowMs = [] { return static_cast<double>(GetTickCount64()); };
    env.changed = [] {
        if (const HWND hwnd = g.target.load()) PostMessageW(hwnd, kViewChanged, 0, 0);
    };
    env.quit = [] {
        if (const HWND hwnd = g.target.load()) PostMessageW(hwnd, kQuitForUpdate, 0, 0);
    };
    auto* app = new launcher::LauncherApp(http, system, env);
    g.app = app;

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(IDI_VICEX));
    wc.hIconSm = static_cast<HICON>(LoadImageW(instance, MAKEINTRESOURCEW(IDI_VICEX), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON),
                                               GetSystemMetrics(SM_CYSMICON), 0));
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = launcher::LauncherWindowClass();
    RegisterClassExW(&wc);

    // Centered on the screen with the pointer, at that screen's scaling.
    POINT cursor{};
    GetCursorPos(&cursor);
    const HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(monitor, &mi);
    UINT dpiX = 96, dpiY = 96;
    using GetDpiForMonitorFn = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    if (HMODULE shcore = LoadLibraryW(L"shcore.dll")) {
        if (auto fn = reinterpret_cast<GetDpiForMonitorFn>(GetProcAddress(shcore, "GetDpiForMonitor"))) fn(monitor, 0, &dpiX, &dpiY);
    }
    g.dpi = dpiX;
    const RECT work = mi.rcWork;
    int w = MulDiv(kDefaultWidth, static_cast<int>(g.dpi), 96);
    int h = MulDiv(kDefaultHeight, static_cast<int>(g.dpi), 96);
    w = std::min<int>(w, work.right - work.left);
    h = std::min<int>(h, work.bottom - work.top);
    const int x = work.left + (work.right - work.left - w) / 2;
    const int y = work.top + (work.bottom - work.top - h) / 2;

    const HWND hwnd = CreateWindowExW(WS_EX_APPWINDOW, launcher::LauncherWindowClass(), L"ViceX Launcher",
                                      WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, x,
                                      y, w, h, nullptr, nullptr, instance, nullptr);
    if (hwnd == nullptr) return 1;
    g.hwnd = hwnd;
    g.dpi = GetDpiForWindow(hwnd);

    // Windows 11's shadow, rounded corners and dark frame, without its title bar.
    const MARGINS margins{1, 1, 1, 1};
    DwmExtendFrameIntoClientArea(hwnd, &margins);
    const BOOL dark = TRUE;
    DwmSetWindowAttribute(hwnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */, &dark, sizeof(dark));
    const int round = 2 /* DWMWCP_ROUND */;
    DwmSetWindowAttribute(hwnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &round, sizeof(round));
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);

    g.gfx = std::make_unique<ui::Gfx>();
    if (!g.gfx->Init() || !g.gfx->BindWindow(hwnd, g.dpi)) {
        MessageBoxW(nullptr, L"The launcher couldn't start its graphics (Direct2D).", L"ViceX", MB_ICONERROR);
        return 1;
    }
    ui::UiHost host;
    host.minimize = [] { ShowWindow(g.hwnd, SW_MINIMIZE); };
    host.toggleMaximize = [] { ShowWindow(g.hwnd, IsZoomed(g.hwnd) ? SW_RESTORE : SW_MAXIMIZE); };
    host.close = [] { DestroyWindow(g.hwnd); };
    host.isMaximized = [] { return IsZoomed(g.hwnd) != FALSE; };
    host.pickFolder = PickFolder;
    host.openFolder = OpenFolder;
    host.openUrl = OpenUrl;
    host.copyText = CopyText;
    host.requestFrame = RequestFrame;
    ui::UiCommands cmd;
    cmd.checkForUpdates = [app] { return app->CheckForUpdates(); };
    cmd.install = [app](launcher::ProductId id) { app->Install(id); };
    cmd.cancel = [app](launcher::ProductId id) { app->Cancel(id); };
    cmd.restore = [app](launcher::ProductId id) { app->RestorePrevious(id); };
    cmd.launch = [app](launcher::ProductId id) { app->Launch(id); };
    cmd.stopLaunch = [app](launcher::ProductId id) { app->StopLaunch(id); };
    cmd.setHostFolder = [app](launcher::ProductId id, const fs::path& folder) { app->SetHostFolder(id, folder); };
    cmd.updateLauncher = [app] { app->UpdateLauncher(); };
    cmd.changeSettings = [app](const launcher::LauncherSettings& s) { app->ChangeSettings(s); };
    cmd.markNoticesRead = [app] { app->MarkNoticesRead(); };
    cmd.closeWelcome = [app] { app->CloseWelcome(); };
    g.ui = std::make_unique<ui::LauncherUi>(*g.gfx, host, cmd, UserName(), launcher::kLauncherVersion);
    // Installed by ViceX-Setup.exe, or a portable copy? Installed, keep the
    // version in Windows' Apps list in step (it changes when it updates itself).
    const launcher::InstallLayout layout = launcher::DefaultInstallLayout();
    if (launcher::IsInstalledCopy(layout, exe)) {
        launcher::RefreshRegisteredVersion(layout, exe, launcher::kLauncherVersion);
        g.ui->SetInstallInfo(L"Installed for this user (Start menu, Apps)");
    } else {
        g.ui->SetInstallInfo(L"Portable copy, in " + exe.parent_path().wstring());
    }
    BOOL animations = TRUE;
    if (SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0)) g.ui->SetSystemReduceMotion(animations == FALSE);

    g.target = hwnd;
    app->Start();
    if (g.after.active) {
        app->Log(launcher::Notice::Kind::Success, "Launcher updated",
                 std::string("This is ViceX Launcher ") + launcher::kLauncherVersion + ".");
    }
    ShowWindow(hwnd, g.smokeOut.empty() ? show : SW_SHOWNOACTIVATE);
    UpdateWindow(hwnd);
    SetTimer(hwnd, kClockTimer, 30000, nullptr);
    if (!g.smokeOut.empty()) {
        g.smokeStarted = Seconds();
        SetTimer(hwnd, kSmokeTimer, 200, nullptr);
    }

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    const bool stopped = app->Stop(1500);
    g.ui.reset();
    g.gfx.reset();
    if (g.single != nullptr) CloseHandle(g.single);
    if (stopped) {
        delete app;
        CoUninitialize();
        return 0;
    }
    // The worker is stuck in a network call: leave without waiting for it.
    ExitProcess(0);
}
