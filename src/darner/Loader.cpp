// vicex.dll: the file that goes at the top of the host's mods folder — or is
// injected into the host by the launcher. The host loads it with
// LoadLibraryW before the game starts; it then loads the trainer
// itself, vicex\vicex_core.dll, from a copy in %TEMP% and starts it. See
// darner/ModFormat.h for the layout and the two exports.
//
// Nothing here touches the game. All of it runs on a thread of its own,
// because DllMain must not load libraries. (No DisableThreadLibraryCalls:
// the C runtime is linked in statically and wants to hear about threads.)
#include <windows.h>

#include <ctime>
#include <string>

#include "core/Version.h"
#include "darner/ModFormat.h"

namespace {

using namespace vicex::darner;

constexpr DWORD kWatchEveryMs = 500;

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

DWORD WINAPI LoaderMain(LPVOID) {
    const std::wstring folder = g_modsFolder + L"\\" + kFolder;
    const std::wstring core = folder + L"\\" + kCoreFile;
    Log(std::string("ViceX ") + vicex::kVersion + " loader in " + ExeName() + " (process " +
        std::to_string(GetCurrentProcessId()) + ")");
    if (!Exists(core)) {
        Log("vicex\\vicex_core.dll is missing: run ViceX.exe again to set itself up");
        return 0;
    }

    int generation = 1;
    LoadedCore loaded;
    Stamp running;
    ReadStamp(core, running);
    Start(core, generation, loaded);

    // Development: reload the core whenever a new build replaces it.
    if (!Exists(folder + L"\\" + kDevMarker)) return 0;
    Log("vicex.dev: watching vicex_core.dll for new builds");
    Stamp seen = running;
    for (;;) {
        Sleep(kWatchEveryMs);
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
