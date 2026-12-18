#include "GameProcess.h"

#include <windows.h>
#include <shlobj.h>
#include <tlhelp32.h>
#include <wchar.h>

#include <memory>
#include <system_error>

namespace vicex::dev {
namespace {

struct HandleCloser {
    void operator()(HANDLE handle) const {
        if (handle != nullptr && handle != INVALID_HANDLE_VALUE) CloseHandle(handle);
    }
};
using Handle = std::unique_ptr<void, HandleCloser>;

std::wstring Wide(const std::string& text) {
    if (text.empty()) return {};
    const int length = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
    std::wstring wide(static_cast<std::size_t>(length), L' ');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), wide.data(), length);
    return wide;
}

bool SameName(const wchar_t* a, const std::wstring& b) {
    return CompareStringOrdinal(a, -1, b.c_str(), static_cast<int>(b.size()), TRUE) == CSTR_EQUAL;
}

std::filesystem::path ProcessPath(DWORD processId) {
    const Handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId));
    if (!process) return {};
    std::wstring path(32768, L' ');
    DWORD size = static_cast<DWORD>(path.size());
    if (!QueryFullProcessImageNameW(process.get(), 0, path.data(), &size)) return {};
    path.resize(size);
    return path;
}

// Calls visit(entry) for every running process until it returns true.
template <typename Visit>
void ForEachProcess(Visit visit) {
    const Handle snapshot(CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0));
    if (snapshot.get() == INVALID_HANDLE_VALUE) return;
    PROCESSENTRY32W entry{};
    entry.dwSize = sizeof(entry);
    for (BOOL more = Process32FirstW(snapshot.get(), &entry); more; more = Process32NextW(snapshot.get(), &entry)) {
        if (visit(entry)) return;
    }
}

// Whether the process maps a module whose file name starts with `prefix`
// (ASCII case-insensitive). A module snapshot can fail for a moment while
// the process loads modules, so it retries like HasModule does.
bool ModuleHasPrefix(DWORD processId, const std::wstring& prefix) {
    for (int attempt = 0; attempt < 5; ++attempt) {
        const Handle snapshot(CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, processId));
        if (snapshot.get() == INVALID_HANDLE_VALUE) {
            if (GetLastError() != ERROR_BAD_LENGTH) return false;
            Sleep(20);
            continue;
        }
        MODULEENTRY32W entry{};
        entry.dwSize = sizeof(entry);
        for (BOOL more = Module32FirstW(snapshot.get(), &entry); more; more = Module32NextW(snapshot.get(), &entry)) {
            if (wcslen(entry.szModule) >= prefix.size() &&
                _wcsnicmp(entry.szModule, prefix.c_str(), prefix.size()) == 0) {
                return true;
            }
        }
        return false;
    }
    return false;
}

struct WindowSearch {
    DWORD processId;
    bool found;
};

BOOL CALLBACK FindVisibleWindow(HWND window, LPARAM data) {
    auto* search = reinterpret_cast<WindowSearch*>(data);
    DWORD owner = 0;
    GetWindowThreadProcessId(window, &owner);
    if (owner == search->processId && IsWindowVisible(window) && GetWindow(window, GW_OWNER) == nullptr) {
        search->found = true;
        return FALSE;
    }
    return TRUE;
}

constexpr DWORD kLoadTimeoutMs = 30000;

}  // namespace

const Build* BuildByKey(const std::string& key) {
    // VODKA's process is vodka.exe; it maps larp's game module, being a fork of larp.
    static const Build kBuilds[] = {
        {"darner", {"darner.exe"}, {"darner-image-"}},
        {"larp", {"larp.exe"}, {"larp-image-"}},
        {"vodka", {"vodka.exe"}, {"larp-image-"}},
    };
    for (const auto& build : kBuilds) {
        if (key == build.key) return &build;
    }
    return nullptr;
}

std::optional<GameProcess> FindProcess(const std::vector<std::string>& exeNames,
                                       const std::vector<std::string>& modulePrefixes) {
    std::vector<std::wstring> names;
    for (const auto& name : exeNames) names.push_back(Wide(name));
    std::vector<std::wstring> prefixes;
    for (const auto& prefix : modulePrefixes) prefixes.push_back(Wide(prefix));
    std::optional<GameProcess> first;
    std::optional<GameProcess> withModule;
    ForEachProcess([&](const PROCESSENTRY32W& entry) {
        bool nameMatches = false;
        for (const auto& name : names) {
            if (SameName(entry.szExeFile, name)) {
                nameMatches = true;
                break;
            }
        }
        if (!nameMatches) return false;
        GameProcess process{entry.th32ProcessID, ProcessPath(entry.th32ProcessID)};
        if (!first) first = process;
        // A process that already maps the game's module wins over one that
        // doesn't (the host's own window before the title starts, say).
        if (!prefixes.empty() && !withModule) {
            for (const auto& prefix : prefixes) {
                if (ModuleHasPrefix(entry.th32ProcessID, prefix)) {
                    withModule = process;
                    break;
                }
            }
        }
        return false;  // every match is a candidate: keep looking
    });
    if (!prefixes.empty() && withModule) return withModule;
    return first;
}

bool IsRunning(unsigned long processId) {
    const Handle process(OpenProcess(SYNCHRONIZE, FALSE, processId));
    return process && WaitForSingleObject(process.get(), 0) == WAIT_TIMEOUT;
}

bool HasWindow(unsigned long processId) {
    WindowSearch search{processId, false};
    EnumWindows(FindVisibleWindow, reinterpret_cast<LPARAM>(&search));
    return search.found;
}

bool HasModule(unsigned long processId, const std::string& fileName) {
    const std::wstring name = Wide(fileName);
    // A module snapshot can fail for a moment while the process loads modules.
    for (int attempt = 0; attempt < 5; ++attempt) {
        const Handle snapshot(CreateToolhelp32Snapshot(TH32CS_SNAPMODULE, processId));
        if (snapshot.get() == INVALID_HANDLE_VALUE) {
            if (GetLastError() != ERROR_BAD_LENGTH) return false;
            Sleep(20);
            continue;
        }
        MODULEENTRY32W entry{};
        entry.dwSize = sizeof(entry);
        for (BOOL more = Module32FirstW(snapshot.get(), &entry); more; more = Module32NextW(snapshot.get(), &entry)) {
            if (SameName(entry.szModule, name)) return true;
        }
        return false;
    }
    return false;
}

bool HasModulePrefix(unsigned long processId, const std::vector<std::string>& prefixes) {
    for (const auto& prefix : prefixes) {
        if (ModuleHasPrefix(processId, Wide(prefix))) return true;
    }
    return false;
}

LoadResult LoadModule(unsigned long processId, const std::filesystem::path& file) {
    const Handle process(OpenProcess(PROCESS_CREATE_THREAD | PROCESS_QUERY_INFORMATION | PROCESS_VM_OPERATION |
                                         PROCESS_VM_WRITE | PROCESS_VM_READ | SYNCHRONIZE,
                                     FALSE, processId));
    if (!process) return GetLastError() == ERROR_ACCESS_DENIED ? LoadResult::AccessDenied : LoadResult::Failed;

    // ViceX and the loaders it uses are 64-bit, like the games.
    BOOL wow64 = FALSE;
    if (!IsWow64Process(process.get(), &wow64) || wow64) return LoadResult::Failed;

    std::error_code error;
    const std::wstring path = std::filesystem::absolute(file, error).wstring();
    if (error) return LoadResult::Failed;
    const SIZE_T bytes = (path.size() + 1) * sizeof(wchar_t);

    void* remotePath = VirtualAllocEx(process.get(), nullptr, bytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (remotePath == nullptr) return LoadResult::Failed;
    if (!WriteProcessMemory(process.get(), remotePath, path.c_str(), bytes, nullptr)) {
        VirtualFreeEx(process.get(), remotePath, 0, MEM_RELEASE);
        return LoadResult::Failed;
    }

    // kernel32.dll is at the same address in every process, so LoadLibraryW
    // here is LoadLibraryW there.
    const HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll");
    const FARPROC loadLibrary = kernel32 != nullptr ? GetProcAddress(kernel32, "LoadLibraryW") : nullptr;
    if (loadLibrary == nullptr) {
        VirtualFreeEx(process.get(), remotePath, 0, MEM_RELEASE);
        return LoadResult::Failed;
    }
    auto* start = reinterpret_cast<LPTHREAD_START_ROUTINE>(reinterpret_cast<void (*)()>(loadLibrary));
    const Handle thread(CreateRemoteThread(process.get(), nullptr, 0, start, remotePath, 0, nullptr));
    if (!thread) {
        const DWORD reason = GetLastError();
        VirtualFreeEx(process.get(), remotePath, 0, MEM_RELEASE);
        return reason == ERROR_ACCESS_DENIED ? LoadResult::AccessDenied : LoadResult::Failed;
    }
    const DWORD waited = WaitForSingleObject(thread.get(), kLoadTimeoutMs);
    // Only free the path once LoadLibraryW is done reading it.
    if (waited == WAIT_OBJECT_0) VirtualFreeEx(process.get(), remotePath, 0, MEM_RELEASE);

    // The thread's exit code holds only half of the module's address, which
    // can be zero for a loaded module, so ask for the module list instead.
    return HasModule(processId, file.filename().u8string()) ? LoadResult::Loaded : LoadResult::Failed;
}

std::filesystem::path UserFolder() {
    // FOLDERID_Profile: the player's own folder, writable without admin.
    static const GUID kProfile = {0x5E6C858F, 0x0E22, 0x4760, {0x9A, 0xFE, 0xEA, 0x33, 0x17, 0xB6, 0x71, 0x73}};
    PWSTR path = nullptr;
    std::filesystem::path folder;
    if (SUCCEEDED(SHGetKnownFolderPath(kProfile, 0, nullptr, &path)) && path != nullptr) folder = path;
    CoTaskMemFree(path);
    return folder;
}

std::filesystem::path ExecutableFolder() {
    std::wstring path(32768, L' ');
    const DWORD length = GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size()));
    if (length == 0 || length >= path.size()) return {};
    path.resize(length);
    return std::filesystem::path(path).parent_path();
}

}  // namespace vicex::dev
