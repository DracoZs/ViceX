#include "launcher/WinSystem.h"

#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <tlhelp32.h>
#include <wchar.h>

#include <algorithm>
#include <memory>
#include <optional>
#include <system_error>
#include <type_traits>

namespace vicex::launcher {
namespace {

struct HandleCloser {
    void operator()(HANDLE handle) const {
        if (handle != nullptr && handle != INVALID_HANDLE_VALUE) CloseHandle(handle);
    }
};
using Handle = std::unique_ptr<void, HandleCloser>;

struct ServiceCloser {
    void operator()(SC_HANDLE handle) const {
        if (handle != nullptr) CloseServiceHandle(handle);
    }
};
using ServiceHandle = std::unique_ptr<std::remove_pointer_t<SC_HANDLE>, ServiceCloser>;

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

bool ServiceRunning(SC_HANDLE manager, const std::string& name) {
    const ServiceHandle service(OpenServiceW(manager, Wide(name).c_str(), SERVICE_QUERY_STATUS));
    if (!service) return false;  // not installed
    SERVICE_STATUS status{};
    if (!QueryServiceStatus(service.get(), &status)) return false;
    return status.dwCurrentState != SERVICE_STOPPED;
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

// A file time (100 ns steps since 1601) in milliseconds since 1970.
std::int64_t UnixMs(const FILETIME& time) {
    ULARGE_INTEGER value;
    value.LowPart = time.dwLowDateTime;
    value.HighPart = time.dwHighDateTime;
    constexpr std::uint64_t kUnixEpoch = 116444736000000000ull;
    if (value.QuadPart < kUnixEpoch) return 0;
    return static_cast<std::int64_t>((value.QuadPart - kUnixEpoch) / 10000u);
}

// Writes all of `bytes` to an open file.
bool WriteAll(HANDLE file, const Bytes& bytes) {
    std::size_t done = 0;
    while (done < bytes.size()) {
        const DWORD chunk = static_cast<DWORD>((std::min)(bytes.size() - done, static_cast<std::size_t>(1) << 20));
        DWORD written = 0;
        if (!::WriteFile(file, bytes.data() + done, chunk, &written, nullptr) || written != chunk) return false;
        done += written;
    }
    return true;
}

}  // namespace

std::int64_t UnixNowMs() {
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    return UnixMs(now);
}

std::filesystem::path WinSystem::DownloadsFolder() {
    // FOLDERID_Downloads, written out so no GUID library has to be linked.
    static const GUID kDownloads = {0x374DE290, 0x123F, 0x4565, {0x91, 0x64, 0x39, 0xC4, 0x92, 0x5E, 0x46, 0x7B}};
    PWSTR path = nullptr;
    std::filesystem::path folder;
    if (SUCCEEDED(SHGetKnownFolderPath(kDownloads, 0, nullptr, &path)) && path != nullptr) folder = path;
    CoTaskMemFree(path);
    return folder;
}

std::filesystem::path WinSystem::UserFolder() {
    // FOLDERID_Profile: the player's own folder, writable without admin.
    static const GUID kProfile = {0x5E6C858F, 0x0E22, 0x4760, {0x9A, 0xFE, 0xEA, 0x33, 0x17, 0xB6, 0x71, 0x73}};
    PWSTR path = nullptr;
    std::filesystem::path folder;
    if (SUCCEEDED(SHGetKnownFolderPath(kProfile, 0, nullptr, &path)) && path != nullptr) folder = path;
    CoTaskMemFree(path);
    return folder;
}

bool WinSystem::LoadPayload(Bytes& bytes) {
    bytes.clear();
    const HMODULE module = GetModuleHandleW(nullptr);
    const HRSRC resource = FindResourceW(module, MAKEINTRESOURCEW(IDR_PAYLOAD), MAKEINTRESOURCEW(10));  // RT_RCDATA
    if (resource == nullptr) return false;
    const HGLOBAL loaded = LoadResource(module, resource);
    if (loaded == nullptr) return false;
    const auto* data = static_cast<const BYTE*>(LockResource(loaded));
    const DWORD size = SizeofResource(module, resource);
    if (data == nullptr || size == 0) return false;
    bytes.assign(data, data + size);
    return true;
}

std::vector<FileEntry> WinSystem::ListFiles(const std::filesystem::path& folder) {
    std::vector<FileEntry> files;
    WIN32_FIND_DATAW data{};
    const std::wstring pattern = (folder / L"*").wstring();
    const HANDLE find = FindFirstFileExW(pattern.c_str(), FindExInfoBasic, &data, FindExSearchNameMatch, nullptr,
                                         FIND_FIRST_EX_LARGE_FETCH);
    if (find == INVALID_HANDLE_VALUE) return files;
    do {
        if ((data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0) continue;
        FileEntry entry;
        entry.path = folder / data.cFileName;
        entry.size = (static_cast<std::uint64_t>(data.nFileSizeHigh) << 32) | data.nFileSizeLow;
        entry.createdMs = UnixMs(data.ftCreationTime);
        files.push_back(std::move(entry));
    } while (FindNextFileW(find, &data));
    FindClose(find);
    return files;
}

bool WinSystem::LoadBytes(const std::filesystem::path& file, Bytes& bytes) {
    bytes.clear();
    // Shared, so a file the browser still has open can be read.
    const Handle handle(CreateFileW(file.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                    nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr));
    if (handle.get() == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER size{};
    if (!GetFileSizeEx(handle.get(), &size) || size.QuadPart < 0 ||
        static_cast<std::uint64_t>(size.QuadPart) > Flow::kMaxZipSize) {
        return false;
    }
    bytes.resize(static_cast<std::size_t>(size.QuadPart));
    std::size_t done = 0;
    while (done < bytes.size()) {
        const DWORD chunk = static_cast<DWORD>((std::min)(bytes.size() - done, static_cast<std::size_t>(1) << 20));
        DWORD read = 0;
        if (!::ReadFile(handle.get(), bytes.data() + done, chunk, &read, nullptr) || read == 0) return false;
        done += read;
    }
    return true;
}

bool WinSystem::SaveBytes(const std::filesystem::path& file, const Bytes& bytes) {
    // The payload's folders may not exist yet: create them first.
    const std::filesystem::path parent = file.parent_path();
    if (!parent.empty()) SHCreateDirectoryExW(nullptr, parent.c_str(), nullptr);
    // Written next to it under another name, then renamed over it.
    std::filesystem::path partial = file;
    partial += L".part";
    bool written = false;
    {
        const Handle handle(CreateFileW(partial.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                                        FILE_ATTRIBUTE_NORMAL, nullptr));
        if (handle.get() == INVALID_HANDLE_VALUE) return false;
        written = WriteAll(handle.get(), bytes) && FlushFileBuffers(handle.get());
    }
    if (!written ||
        !MoveFileExW(partial.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        DeleteFileW(partial.c_str());
        return false;
    }
    return true;
}

void WinSystem::CopyDownloadMark(const std::filesystem::path& from, const std::filesystem::path& to) {
    // The mark is the Zone.Identifier stream browsers add to downloads.
    Bytes mark;
    if (!LoadBytes(from.wstring() + L":Zone.Identifier", mark) || mark.empty()) return;
    const Handle handle(CreateFileW((to.wstring() + L":Zone.Identifier").c_str(), GENERIC_WRITE, 0, nullptr,
                                    CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr));
    if (handle.get() != INVALID_HANDLE_VALUE) WriteAll(handle.get(), mark);
}

bool StartScript(const std::filesystem::path& script, const std::filesystem::path& folder,
                 const std::vector<std::pair<std::string, std::string>>& vars) {
    // What ShellExecute starts copies this process's environment when it's
    // made, so the variables are set just for that and put back after.
    std::vector<std::pair<std::wstring, std::optional<std::wstring>>> before;
    for (const auto& [name, value] : vars) {
        const std::wstring wname = Wide(name);
        std::optional<std::wstring> old;
        const DWORD size = GetEnvironmentVariableW(wname.c_str(), nullptr, 0);
        if (size > 0) {
            std::wstring text(size, L'\0');
            const DWORD got = GetEnvironmentVariableW(wname.c_str(), text.data(), size);
            text.resize(got < size ? got : 0);
            old = text;
        } else if (GetLastError() != ERROR_ENVVAR_NOT_FOUND) {
            old = std::wstring();  // set, but empty
        }
        before.emplace_back(wname, old);
        SetEnvironmentVariableW(wname.c_str(), Wide(value).c_str());
    }
    const auto result = reinterpret_cast<INT_PTR>(
        ShellExecuteW(nullptr, L"open", script.c_str(), nullptr, folder.c_str(), SW_SHOWNORMAL));
    for (const auto& [name, old] : before) SetEnvironmentVariableW(name.c_str(), old ? old->c_str() : nullptr);
    return result > 32;
}

std::filesystem::path ExecutableFolder() {
    std::wstring path(32768, L' ');
    const DWORD length = GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size()));
    if (length == 0 || length >= path.size()) return {};
    path.resize(length);
    return std::filesystem::path(path).parent_path();
}

bool WinSystem::FileExists(const std::filesystem::path& file) {
    std::error_code error;
    return std::filesystem::is_regular_file(file, error);
}

std::optional<GameProcess> WinSystem::FindProcess(const std::vector<std::string>& exeNames,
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

bool WinSystem::IsRunning(unsigned long processId) {
    const Handle process(OpenProcess(SYNCHRONIZE, FALSE, processId));
    return process && WaitForSingleObject(process.get(), 0) == WAIT_TIMEOUT;
}

bool WinSystem::HasWindow(unsigned long processId) {
    WindowSearch search{processId, false};
    EnumWindows(FindVisibleWindow, reinterpret_cast<LPARAM>(&search));
    return search.found;
}

std::string WinSystem::RunningAntiCheat(const GameProfile& game) {
    std::string found;
    std::vector<std::wstring> names;
    for (const auto& name : game.antiCheatProcesses) names.push_back(Wide(name));
    ForEachProcess([&](const PROCESSENTRY32W& entry) {
        for (std::size_t i = 0; i < names.size(); ++i) {
            if (!SameName(entry.szExeFile, names[i])) continue;
            found = game.antiCheatProcesses[i];
            return true;
        }
        return false;
    });
    if (!found.empty()) return found;

    const ServiceHandle manager(OpenSCManagerW(nullptr, nullptr, SC_MANAGER_CONNECT));
    if (!manager) return {};
    for (const auto& service : game.antiCheatServices) {
        if (ServiceRunning(manager.get(), service)) return service + " service";
    }
    return {};
}

bool WinSystem::HasModulePrefix(unsigned long processId, const std::vector<std::string>& prefixes) {
    for (const auto& prefix : prefixes) {
        if (ModuleHasPrefix(processId, Wide(prefix))) return true;
    }
    return false;
}

bool WinSystem::HasModule(unsigned long processId, const std::string& fileName) {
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

LoadResult WinSystem::LoadModule(unsigned long processId, const std::filesystem::path& file) {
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

}  // namespace vicex::launcher
