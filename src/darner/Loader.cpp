// vicex.dll: the file that goes at the top of the host's mods folder (installer\install.bat puts it there), or
// is injected into the host by a developer's tool or the old ViceX launcher. The host loads it with
// LoadLibraryW before the game starts; it then loads the trainer
// itself, vicex\vicex_core.dll, from a copy in %TEMP% and starts it. See
// darner/ModFormat.h for the layout and the two exports.
//
// Nothing here touches the game. All of it runs on a thread of its own,
// because DllMain must not load libraries. (No DisableThreadLibraryCalls:
// the C runtime is linked in statically and wants to hear about threads.)
#include <windows.h>

#include <tlhelp32.h>

#include <ctime>
#include <string>

#include "core/Version.h"
#include "darner/ModFormat.h"

namespace {

using namespace vicex::darner;

constexpr DWORD kWatchEveryMs = 500;
constexpr DWORD kOnlineWatchMs = 180000;  // how long VI:MP's client may still arrive after ViceX
constexpr DWORD kSessionWatchMs = 2000;   // how often to look for a co-op session, which can start at any time

std::wstring g_modsFolder;  // the folder vicex.dll is in, with no trailing slash
std::wstring g_logPath;

std::wstring ModulePath(HMODULE module) {
    std::wstring path(MAX_PATH, L'\0');
    for (;;) {
        const DWORD length = GetModuleFileNameW(module, path.data(), static_cast<DWORD>(path.size()));
        if (length == 0) return {};
        if (length < path.size()) {
            path.resize(length);
            return path;
        }
        if (path.size() >= 32768) return {};
        path.resize(path.size() * 2);
    }
}

std::wstring Parent(const std::wstring& path) {
    const auto slash = path.find_last_of(L"\\/");
    return slash == std::wstring::npos ? std::wstring() : path.substr(0, slash);
}

bool Exists(const std::wstring& path) { return GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES; }

// One line in vicex\vicex.log, in the core's format, marked as the loader's.
// Opened for each line, so the core can write to the same file.
void Log(const std::string& line) {
    if (g_logPath.empty()) return;
    const std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_s(&local, &now);
    char stamp[32];
    std::strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", &local);
    const std::string text = std::string(stamp) + "  loader: " + line + "\r\n";
    const HANDLE file = CreateFileW(g_logPath.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                                    OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return;
    DWORD written = 0;
    WriteFile(file, text.data(), static_cast<DWORD>(text.size()), &written, nullptr);
    CloseHandle(file);
}

std::string ErrorText(DWORD code) { return "Windows error " + std::to_string(code); }

std::string ExeName() {
    wchar_t path[MAX_PATH + 1]{};
    const DWORD length = GetModuleFileNameW(nullptr, path, MAX_PATH);
    const std::wstring wide(path, length);
    const auto slash = wide.find_last_of(L"\\/");
    const std::wstring name = slash == std::wstring::npos ? wide : wide.substr(slash + 1);
    char out[MAX_PATH * 2]{};
    const int used = WideCharToMultiByte(CP_UTF8, 0, name.c_str(), -1, out, sizeof(out), nullptr, nullptr);
    return used > 0 ? std::string(out, static_cast<std::size_t>(used - 1)) : "?";
}

struct Stamp {
    FILETIME written{};
    ULONGLONG size = 0;
    bool operator==(const Stamp& other) const {
        return CompareFileTime(&written, &other.written) == 0 && size == other.size;
    }
};

bool ReadStamp(const std::wstring& path, Stamp& stamp) {
    WIN32_FILE_ATTRIBUTE_DATA data{};
    if (!GetFileAttributesExW(path.c_str(), GetFileExInfoStandard, &data)) return false;
    stamp.written = data.ftLastWriteTime;
    stamp.size = (static_cast<ULONGLONG>(data.nFileSizeHigh) << 32) | data.nFileSizeLow;
    return true;
}

// The core as loaded: the copy in %TEMP%, and its two exports.
struct LoadedCore {
    HMODULE module = nullptr;
    StopFn stop = nullptr;
    std::wstring copy;
};

std::wstring LiveFolder() {
    wchar_t temp[MAX_PATH + 1];
    const DWORD length = GetTempPathW(MAX_PATH + 1, temp);
    if (length == 0 || length > MAX_PATH) return {};
    return std::wstring(temp, length) + kLiveFolder;
}

// Copies left by earlier runs. Ones another running game still has loaded
// can't be deleted, and stay.
void RemoveOldCopies(const std::wstring& live) {
    WIN32_FIND_DATAW found{};
    const HANDLE search = FindFirstFileW((live + L"\\core-*.dll").c_str(), &found);
    if (search == INVALID_HANDLE_VALUE) return;
    do {
        DeleteFileW((live + L"\\" + found.cFileName).c_str());
    } while (FindNextFileW(search, &found));
    FindClose(search);
}

bool Start(const std::wstring& core, int generation, LoadedCore& loaded) {
    const std::wstring live = LiveFolder();
    if (live.empty()) {
        Log("no temporary folder to copy the core to");
        return false;
    }
    CreateDirectoryW(live.c_str(), nullptr);
    if (generation == 1) RemoveOldCopies(live);
    const std::wstring copy = live + L"\\core-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
                              std::to_wstring(generation) + L".dll";
    if (!CopyFileW(core.c_str(), copy.c_str(), FALSE)) {
        Log("copy of vicex_core.dll failed (" + ErrorText(GetLastError()) + ")");
        return false;
    }
    const HMODULE module = LoadLibraryW(copy.c_str());
    if (module == nullptr) {
        Log("LoadLibrary failed (" + ErrorText(GetLastError()) + ")");
        DeleteFileW(copy.c_str());
        return false;
    }
    const auto start = reinterpret_cast<StartFn>(GetProcAddress(module, kStartExport));
    const auto stop = reinterpret_cast<StopFn>(GetProcAddress(module, kStopExport));
    if (start == nullptr || stop == nullptr) {
        Log("core lacks ws_start/ws_stop");
        FreeLibrary(module);
        DeleteFileW(copy.c_str());
        return false;
    }
    if (start(g_modsFolder.c_str()) == 0) {
        Log("core #" + std::to_string(generation) + " not started: ws_start refused (see the core's lines above)");
        FreeLibrary(module);
        DeleteFileW(copy.c_str());
        return false;
    }
    Log("core #" + std::to_string(generation) + " started");
    loaded = {module, stop, copy};
    return true;
}

// The core's stop runs its own thread's teardown; a fault there shouldn't
// keep the DLL (and its file) loaded forever. Kept free of C++ objects so
// plain __try is legal; the flag is reported by the caller.
bool g_coreStopFaulted = false;

void CallCoreStop(StopFn stop) {
    g_coreStopFaulted = false;
    __try {
        stop();
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        g_coreStopFaulted = true;
    }
}

void Stop(LoadedCore& loaded) {
    if (loaded.module == nullptr) return;
    CallCoreStop(loaded.stop);
    if (g_coreStopFaulted) Log("core stop faulted; unloading anyway");
    FreeLibrary(loaded.module);
    DeleteFileW(loaded.copy.c_str());
    loaded = {};
    Log("core stopped and unloaded");
}

// Whether this VI:MP client (vimp.asi) knows how to stay offline. Since 0.3.5 it
// stays in mods after a VI:MP game, so a story game opened from the host's own
// launcher loads it too: with no VIMP_SERVER it opens no connection, and joining
// a server restarts the game with VIMP_SERVER set (its client/lobby.h). Older
// clients read a server from vimp.ini, so they may be online without it. The
// line that offline mode writes to its log is what tells the two apart; a
// client without it counts as online.
bool HasOfflineMode(const std::wstring& client) {
    constexpr char kMark[] = "lobby: no server given";
    const HANDLE file = CreateFileW(client.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_DELETE, nullptr,
                                    OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    std::string window, block(1 << 16, '\0');
    bool found = false;
    for (DWORD got = 0; !found && ReadFile(file, block.data(), static_cast<DWORD>(block.size()), &got, nullptr) && got > 0;) {
        // The end of the last block stays, so a mark across two blocks is seen.
        if (window.size() > sizeof(kMark)) window.erase(0, window.size() - sizeof(kMark));
        window.append(block, 0, got);
        found = window.find(kMark) != std::string::npos;
    }
    CloseHandle(file);
    return found;
}

// ViceX is for story mode. VI:MP (vimp.app), a multiplayer for GTA VI, puts its
// client in the same mods folder, so the host loads both: ViceX stays idle in
// its games. Its launcher sets VIMP_* variables for the game it starts, and the
// client is vimp.asi. Nothing is hidden from VI:MP: vicex.dll stays loaded and
// named, so a server that refuses other mods can see it.
std::string VimpGame() {
    for (const wchar_t* name : {L"VIMP_SERVER", L"VIMP_FREEROAM"}) {
        if (GetEnvironmentVariableW(name, nullptr, 0) > 1) return "VI:MP started this game";
    }
    const HMODULE client = GetModuleHandleW(L"vimp.asi");
    if (client == nullptr) return {};
    static const bool offline = [client] {  // read once: a loaded client can't be replaced
        const bool can = HasOfflineMode(ModulePath(client));
        if (can) Log("VI:MP's client (vimp.asi) is loaded, offline: this is a story game, so ViceX runs");
        return can;
    }();
    return offline ? "" : "an old VI:MP client (vimp.asi, before 0.3.5) is loaded in this game";
}

// A co-op session inside the game itself: darner's and Mandy's F1 > Online, which host and join with Menyoo DX12's
// co-op, and that co-op in a Menyoo of the player's own. They are found by what they show: darner writes each session to
// this process's log, beside the mods folder; Mandy's and one with a room code keep threads with names of their own.
class SessionWatch {
public:
    std::string Look() {
        if (InDarnersLog()) return "darner's multiplayer (F1 > Online) is on";
        return InThreads();
    }

private:
    // Darner Native runs the game in a second process, and tells it with DARNER_LOG_FILE which file to write to.
    // Suspect Native is the same program with switches of its own name.
    static std::wstring ToldLog() {
        const bool suspect = GetModuleHandleW(L"suspect_native.dll") != nullptr;
        std::wstring path(32768, L'\0');
        path.resize(GetEnvironmentVariableW(suspect ? L"SUSPECT_NATIVE_LOG_FILE" : L"DARNER_LOG_FILE", path.data(),
                                            static_cast<DWORD>(path.size())));
        return GetFileAttributesW(path.c_str()) == INVALID_FILE_ATTRIBUTES ? std::wstring() : path;
    }

    // That file, or <darner's folder>\logs\darner-play-<date>-<time>-<process id>.log, read from where the last look
    // ended.
    bool InDarnersLog() {
        constexpr const char* kMarks[] = {"multiplayer attached", "[COOP] Direct P2P", "[COOP] Connected to"};
        constexpr std::size_t kKeep = 64;  // more than the longest mark, so one cut in two is seen
        if (log_.empty()) log_ = ToldLog();
        if (log_.empty()) {
            const std::wstring logs = Parent(g_modsFolder) + L"\\logs\\";
            WIN32_FIND_DATAW found{};
            const HANDLE search = FindFirstFileW(
                (logs + L"darner-play-*-" + std::to_wstring(GetCurrentProcessId()) + L".log").c_str(), &found);
            if (search == INVALID_HANDLE_VALUE) return false;
            FindClose(search);
            log_ = logs + found.cFileName;
        }
        const HANDLE file = CreateFileW(log_.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                        nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
        if (file == INVALID_HANDLE_VALUE) return false;
        bool on = false;
        LARGE_INTEGER at{};
        at.QuadPart = read_;
        if (SetFilePointerEx(file, at, nullptr, FILE_BEGIN)) {
            std::string block(1 << 16, '\0');
            for (DWORD got = 0; !on && ReadFile(file, block.data(), static_cast<DWORD>(block.size()), &got, nullptr) && got > 0;) {
                read_ += got;
                tail_.append(block, 0, got);
                for (const char* mark : kMarks) on = on || tail_.find(mark) != std::string::npos;
                if (tail_.size() > kKeep) tail_.erase(0, tail_.size() - kKeep);
            }
        }
        CloseHandle(file);
        return on;
    }

    static std::string InThreads() {
        struct Sign {
            const wchar_t* thread;
            const char* says;
        };
        // Mandy: the first while it connects, the second for as long as the session lasts, the third reads its packets.
        constexpr const char* kMandy = "Mandy's multiplayer (F1 > Online) is on";
        static constexpr Sign kSigns[] = {{L"leonida-online", kMandy},
                                          {L"leonida-online-hud", kMandy},
                                          {L"online receive", "a co-op session is on in this game"},
                                          {L"menyoo-coop-keepalive", "a co-op session (Menyoo) is on in this game"}};
        // Windows 10 1607 and later; looked up, so an older one still loads ViceX.
        using GetName = HRESULT(WINAPI*)(HANDLE, PWSTR*);
        static const auto getName =
            reinterpret_cast<GetName>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "GetThreadDescription"));
        if (getName == nullptr) return {};
        const HANDLE all = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
        if (all == INVALID_HANDLE_VALUE) return {};
        const char* found = nullptr;
        THREADENTRY32 entry{};
        entry.dwSize = sizeof(entry);
        for (BOOL more = Thread32First(all, &entry); more && found == nullptr; more = Thread32Next(all, &entry)) {
            if (entry.th32OwnerProcessID != GetCurrentProcessId()) continue;
            const HANDLE thread = OpenThread(THREAD_QUERY_LIMITED_INFORMATION, FALSE, entry.th32ThreadID);
            if (thread == nullptr) continue;
            PWSTR text = nullptr;
            if (SUCCEEDED(getName(thread, &text)) && text != nullptr) {
                for (const Sign& sign : kSigns) {
                    if (std::wcscmp(text, sign.thread) == 0) found = sign.says;
                }
                LocalFree(text);
            }
            CloseHandle(thread);
        }
        CloseHandle(all);
        return found != nullptr ? std::string(found) : std::string();
    }

    std::wstring log_;
    long long read_ = 0;
    std::string tail_;
};

// vodka-continued's Play online button (1.1.4), the only start of its that loads FasterMP, another multiplayer.
bool StartedOnline() {
    wchar_t value[4] = {};
    return GetEnvironmentVariableW(L"VODKA_PLAY_ONLINE", value, 4) == 1 && value[0] == L'1';
}

constexpr const char* kOnlineIdle = "vodka-continued started this game with Play online (FasterMP): ViceX is for story mode "
                                    "only and stays idle here. Press Play to use it";
constexpr const char* kIdle = ": ViceX is for story mode only and stays idle here. Run install.bat /remove before you "
                              "play VI:MP if its servers refuse other mods";
constexpr const char* kSessionIdle = ": ViceX is for story mode only, so it turned everything off and stays idle until "
                                     "you close the game and start it again";

DWORD WINAPI LoaderMain(LPVOID) {
    const std::wstring folder = g_modsFolder + L"\\" + kFolder;
    const std::wstring core = folder + L"\\" + kCoreFile;
    Log(std::string("ViceX ") + vicex::kVersion + " loader in " + ExeName() + " (process " +
        std::to_string(GetCurrentProcessId()) + ")");
    // One ViceX per game. A second vicex.dll can arrive from another of the
    // host's mods folders, or by injection after the host loaded one
    // from mods\: two cores would read the same keys and write the same
    // game memory. The first one to get here runs; the others stay idle.
    // The mutex lives as long as the process (never closed on purpose).
    const std::wstring once = L"Local\\ViceX-loader-" + std::to_wstring(GetCurrentProcessId());
    const HANDLE mutex = CreateMutexW(nullptr, FALSE, once.c_str());
    if (mutex != nullptr && GetLastError() == ERROR_ALREADY_EXISTS) {
        CloseHandle(mutex);
        Log("another ViceX is already running in this game; this copy does nothing. Keep only one vicex.dll "
            "(in one mods folder), and close the old ViceX launcher if it is open");
        return 0;
    }
    if (!Exists(core)) {
        Log("vicex\\vicex_core.dll is missing: run ViceX.exe again to set itself up");
        return 0;
    }

    if (const std::string vimp = VimpGame(); !vimp.empty()) {
        Log(vimp + kIdle);
        return 0;
    }

    if (StartedOnline()) {
        Log(kOnlineIdle);
        return 0;
    }

    SessionWatch sessions;
    if (const std::string session = sessions.Look(); !session.empty()) {
        Log(session + kSessionIdle);
        return 0;
    }

    int generation = 1;
    LoadedCore loaded;
    Stamp running;
    ReadStamp(core, running);
    Start(core, generation, loaded);

    // Development: reload the core whenever a new build replaces it.
    const bool dev = Exists(folder + L"\\" + kDevMarker);
    if (dev) Log("vicex.dev: watching vicex_core.dll for new builds");
    Stamp seen = running;
    DWORD sinceLook = 0;
    for (ULONGLONG waited = 0;;) {
        const DWORD step = dev || waited < kOnlineWatchMs ? kWatchEveryMs : kSessionWatchMs;
        Sleep(step);
        waited += step;
        if (const std::string vimp = VimpGame(); !vimp.empty()) {
            Log(vimp + kIdle);
            Stop(loaded);
            return 0;
        }
        if ((sinceLook += step) >= kSessionWatchMs) {
            sinceLook = 0;
            if (const std::string session = sessions.Look(); !session.empty()) {
                Log(session + kSessionIdle);
                Stop(loaded);
                return 0;
            }
        }
        if (!dev) continue;
        Stamp now;
        if (!ReadStamp(core, now) || now == running) continue;
        // Wait one more round with no change, so a build still being written isn't loaded.
        if (!(now == seen)) {
            seen = now;
            continue;
        }
        Stop(loaded);
        ++generation;
        running = now;
        Start(core, generation, loaded);
    }
}

}  // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID /*reserved*/) {
    if (reason != DLL_PROCESS_ATTACH) return TRUE;
    g_modsFolder = Parent(ModulePath(module));
    if (g_modsFolder.empty()) return TRUE;
    const std::wstring folder = g_modsFolder + L"\\" + kFolder;
    CreateDirectoryW(folder.c_str(), nullptr);
    g_logPath = folder + L"\\" + kLogFile;
    const HANDLE thread = CreateThread(nullptr, 0, LoaderMain, nullptr, 0, nullptr);
    if (thread != nullptr) {
        CloseHandle(thread);
    } else {
        Log("CreateThread failed (" + std::to_string(GetLastError()) + "); ViceX won't start");
    }
    return TRUE;
}
