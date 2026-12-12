#include "setup/SetupOps.h"

#include <windows.h>
#include <shlobj.h>
#include <shobjidl.h>

#include <chrono>
#include <ctime>
#include <fstream>
#include <thread>
#include <vector>

#include "launcher/PeFile.h"
#include "launcher/Sha256.h"
#include "setup/resource.h"

#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "user32.lib")

namespace fs = std::filesystem;

namespace vicex::setup {

namespace {


std::string ThreePart(const std::string& fileVersion) {
    // "2.1.0.0" -> "2.1.0"
    std::size_t dots = 0;
    for (std::size_t i = 0; i < fileVersion.size(); ++i) {
        if (fileVersion[i] == '.' && ++dots == 3) return fileVersion.substr(0, i);
    }
    return fileVersion;
}

launcher::Bytes ReadAll(const fs::path& file) {
    std::ifstream in(file, std::ios::binary);
    return launcher::Bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
}

std::string Sha(const void* data, std::size_t size) {
    launcher::Sha256 h;
    h.Add(data, size);
    return launcher::Sha256::ToHex(h.Finish());
}

fs::path With(const fs::path& p, const wchar_t* suffix) {
    fs::path out = p;
    out += suffix;
    return out;
}

// Moves, retrying for a moment: an antivirus scanning the new file, or a
// launcher that has just exited, can hold it briefly.
bool MoveRetry(const fs::path& from, const fs::path& to) {
    for (int i = 0; i < 25; ++i) {
        if (MoveFileExW(from.c_str(), to.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    return false;
}

bool DeleteRetry(const fs::path& file) {
    std::error_code ec;
    for (int i = 0; i < 10; ++i) {
        if (!fs::exists(file, ec) || DeleteFileW(file.c_str())) return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(150));
    }
    return false;
}

std::wstring Win32Message(DWORD code) {
    wchar_t* text = nullptr;
    FormatMessageW(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, code, 0,
                   reinterpret_cast<wchar_t*>(&text), 0, nullptr);
    std::wstring out = text != nullptr ? text : L"";
    LocalFree(text);
    while (!out.empty() && (out.back() == L'\n' || out.back() == L'\r' || out.back() == L' ' || out.back() == L'.')) out.pop_back();
    return out.empty() ? L"error " + std::to_wstring(code) : out;
}

bool WriteFileChecked(const fs::path& file, const Payload& payload) {
    const HANDLE h = CreateFileW(file.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    std::size_t done = 0;
    bool ok = true;
    while (ok && done < payload.size) {
        const DWORD chunk = static_cast<DWORD>(std::min<std::size_t>(payload.size - done, 1u << 20));
        DWORD wrote = 0;
        ok = WriteFile(h, payload.data + done, chunk, &wrote, nullptr) && wrote == chunk;
        done += wrote;
    }
    ok = ok && FlushFileBuffers(h);
    CloseHandle(h);
    return ok;
}

// The target of a .lnk, or "" when it isn't one.
fs::path LinkTarget(const fs::path& link) {
    IShellLinkW* sl = nullptr;
    fs::path out;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&sl)))) return out;
    IPersistFile* pf = nullptr;
    if (SUCCEEDED(sl->QueryInterface(IID_PPV_ARGS(&pf)))) {
        if (SUCCEEDED(pf->Load(link.c_str(), STGM_READ))) {
            wchar_t path[MAX_PATH] = {};
            if (SUCCEEDED(sl->GetPath(path, MAX_PATH, nullptr, SLGP_RAWPATH))) out = path;
        }
        pf->Release();
    }
    sl->Release();
    return out;
}

bool SameFile(const fs::path& a, const fs::path& b) {
    std::error_code ec;
    return _wcsicmp(fs::weakly_canonical(a, ec).wstring().c_str(), fs::weakly_canonical(b, ec).wstring().c_str()) == 0;
}

bool CreateLink(const fs::path& link, const fs::path& target) {
    std::error_code ec;
    fs::create_directories(link.parent_path(), ec);
    IShellLinkW* sl = nullptr;
    if (FAILED(CoCreateInstance(CLSID_ShellLink, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&sl)))) return false;
    sl->SetPath(target.c_str());
    sl->SetWorkingDirectory(target.parent_path().c_str());
    sl->SetDescription(L"ViceX launcher: install, update and launch ViceX for darner, larp and Vodka");
    sl->SetIconLocation(target.c_str(), 0);
    IPersistFile* pf = nullptr;
    bool ok = false;
    if (SUCCEEDED(sl->QueryInterface(IID_PPV_ARGS(&pf)))) {
        ok = SUCCEEDED(pf->Save(link.c_str(), TRUE));
        pf->Release();
    }
    sl->Release();
    return ok;
}

// Our shortcut only: one named ViceX.lnk that points at something else is
// the player's own and stays.
void RemoveLinkTo(const fs::path& link, const fs::path& target) {
    std::error_code ec;
    if (fs::exists(link, ec) && SameFile(LinkTarget(link), target)) DeleteFileW(link.c_str());
}

bool SetString(HKEY key, const wchar_t* name, const std::wstring& value) {
    return RegSetValueExW(key, name, 0, REG_SZ, reinterpret_cast<const BYTE*>(value.c_str()),
                          static_cast<DWORD>((value.size() + 1) * sizeof(wchar_t))) == ERROR_SUCCESS;
}

bool SetDword(HKEY key, const wchar_t* name, DWORD value) {
    return RegSetValueExW(key, name, 0, REG_DWORD, reinterpret_cast<const BYTE*>(&value), sizeof(value)) == ERROR_SUCCESS;
}

bool Register(const launcher::InstallLayout& l, const std::string& version) {
    HKEY key = nullptr;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, l.uninstallKey.c_str(), 0, nullptr, 0, KEY_SET_VALUE, nullptr, &key, nullptr) !=
        ERROR_SUCCESS) {
        return false;
    }
    std::error_code ec;
    const auto size = (fs::file_size(l.exe, ec) + fs::file_size(l.uninstaller, ec)) / 1024;
    wchar_t date[16] = {};
    const std::time_t now = std::time(nullptr);
    std::tm tm{};
    localtime_s(&tm, &now);
    wcsftime(date, 16, L"%Y%m%d", &tm);
    const std::wstring uninstall = L"\"" + l.uninstaller.wstring() + L"\" --uninstall";
    bool ok = SetString(key, L"DisplayName", L"ViceX") && SetString(key, L"DisplayVersion", std::wstring(version.begin(), version.end())) &&
              SetString(key, L"Publisher", L"ViceX (GTA Hub)") && SetString(key, L"DisplayIcon", l.exe.wstring() + L",0") &&
              SetString(key, L"InstallLocation", l.folder.wstring()) && SetString(key, L"UninstallString", uninstall) &&
              SetString(key, L"QuietUninstallString", uninstall + L" --quiet") &&
              SetString(key, L"URLInfoAbout", L"https://git.gtahub.st/Draco/ViceX-Larp") &&
              SetString(key, L"HelpLink", L"https://fluxer.gg/h3nLqh5s") && SetString(key, L"InstallDate", date) &&
              SetDword(key, L"NoModify", 1) && SetDword(key, L"NoRepair", 1) &&
              SetDword(key, L"EstimatedSize", static_cast<DWORD>(size));
    RegCloseKey(key);
    return ok;
}

}  // namespace

std::optional<Payload> LoadPayload() {
    const HMODULE module = GetModuleHandleW(nullptr);
    const HRSRC res = FindResourceW(module, MAKEINTRESOURCEW(IDR_SETUP_PAYLOAD), MAKEINTRESOURCEW(10));
    if (res == nullptr) return std::nullopt;
    Payload p;
    p.data = static_cast<const std::uint8_t*>(LockResource(LoadResource(module, res)));
    p.size = SizeofResource(module, res);
    if (p.data == nullptr || p.size < 1024) return std::nullopt;
    const launcher::ExeInfo info = launcher::ReadExeInfo(launcher::Bytes(p.data, p.data + p.size));
    if (!info.exe64 || info.fileVersion.empty()) return std::nullopt;
    p.version = ThreePart(info.fileVersion);
    p.sha256 = Sha(p.data, p.size);
    return p;
}

std::string InstalledVersion(const launcher::InstallLayout& layout) {
    std::error_code ec;
    if (!fs::is_regular_file(layout.exe, ec)) return {};
    const launcher::ExeInfo info = launcher::ReadExeInfo(ReadAll(layout.exe));
    return info.exe64 ? ThreePart(info.fileVersion) : std::string();
}

CloseResult CloseRunningLauncher(int timeoutMs) {
    HWND window = FindWindowW(launcher::LauncherWindowClass(), nullptr);
    if (window == nullptr) {
        // Starting, or closing: give it a moment to show its window or go.
        const HANDLE m = OpenMutexW(SYNCHRONIZE, FALSE, launcher::LauncherMutexName());
        if (m == nullptr) return CloseResult::NotRunning;
        CloseHandle(m);
        for (int i = 0; i < 20 && window == nullptr; ++i) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            window = FindWindowW(launcher::LauncherWindowClass(), nullptr);
        }
        if (window == nullptr) return CloseResult::NotRunning;
    }
    DWORD pid = 0;
    GetWindowThreadProcessId(window, &pid);
    const HANDLE process = OpenProcess(SYNCHRONIZE, FALSE, pid);
    PostMessageW(window, WM_CLOSE, 0, 0);
    if (process == nullptr) {
        std::this_thread::sleep_for(std::chrono::milliseconds(timeoutMs));
        return FindWindowW(launcher::LauncherWindowClass(), nullptr) == nullptr ? CloseResult::Closed : CloseResult::Refused;
    }
    const DWORD wait = WaitForSingleObject(process, static_cast<DWORD>(timeoutMs));
    CloseHandle(process);
    return wait == WAIT_OBJECT_0 ? CloseResult::Closed : CloseResult::Refused;
}

Outcome Install(const launcher::InstallLayout& l, const Payload& payload, const fs::path& setupExe, const InstallOptions& options,
                const std::function<void(int)>& progress) {
    Outcome out;
    auto step = [&](int i) {
        if (progress) progress(i);
    };
    std::error_code ec;

    // 0: a running launcher closes first (its exe can't be replaced while it runs).
    step(0);
    if (CloseRunningLauncher(8000) == CloseResult::Refused) {
        out.error = L"ViceX is open and busy (a download may be running). Finish or cancel it, close ViceX, then try again.";
        return out;
    }

    // 1: the new launcher, written beside the old one and checked.
    step(1);
    fs::create_directories(l.folder, ec);
    if (!fs::is_directory(l.folder, ec)) {
        out.error = L"Couldn't create " + l.folder.wstring() + L".";
        return out;
    }
    const fs::path incoming = With(l.exe, L".new");
    const fs::path old = With(l.exe, L".old");
    if (!WriteFileChecked(incoming, payload)) {
        out.error = L"Couldn't write " + incoming.wstring() + L": " + Win32Message(GetLastError()) + L".";
        DeleteFileW(incoming.c_str());
        return out;
    }
    const launcher::Bytes written = ReadAll(incoming);
    const launcher::ExeInfo info = launcher::ReadExeInfo(written);
    if (written.size() != payload.size || Sha(written.data(), written.size()) != payload.sha256 || !info.exe64 ||
        ThreePart(info.fileVersion) != payload.version) {
        DeleteFileW(incoming.c_str());
        out.error = L"The copied launcher didn't match the one in this setup (an antivirus may have changed or blocked it). "
                    L"Nothing was changed.";
        return out;
    }

    // 2: swapped in; the old one comes back if that fails.
    step(2);
    const bool hadOld = fs::exists(l.exe, ec);
    if (hadOld && !MoveRetry(l.exe, old)) {
        DeleteFileW(incoming.c_str());
        out.error = L"The installed ViceX.exe is in use. Close ViceX and try again.";
        return out;
    }
    if (!MoveRetry(incoming, l.exe)) {
        const DWORD code = GetLastError();
        if (hadOld) MoveRetry(old, l.exe);
        DeleteFileW(incoming.c_str());
        out.error = L"Couldn't put the new ViceX.exe in place: " + Win32Message(code) + L". The installed launcher was kept.";
        return out;
    }
    if (hadOld) DeleteRetry(old);
    // This setup stays as the uninstaller (unless it's the one running from there).
    if (!SameFile(setupExe, l.uninstaller)) {
        const fs::path tmp = With(l.uninstaller, L".new");
        if (!CopyFileW(setupExe.c_str(), tmp.c_str(), FALSE) || !MoveRetry(tmp, l.uninstaller)) {
            DeleteFileW(tmp.c_str());
            out.error = L"Couldn't copy the uninstaller into " + l.folder.wstring() + L".";
            return out;
        }
    }

    // 3: shortcuts.
    step(3);
    if (!CreateLink(l.startMenuLink, l.exe)) {
        out.error = L"ViceX is installed, but its Start menu shortcut couldn't be created.";
        return out;
    }
    if (options.desktopShortcut) {
        CreateLink(l.desktopLink, l.exe);
    } else {
        RemoveLinkTo(l.desktopLink, l.exe);
    }

    // 4: the Apps entry, so Windows can uninstall it.
    step(4);
    if (!Register(l, payload.version)) {
        out.error = L"ViceX is installed, but Windows' Apps list couldn't be updated.";
        return out;
    }
    SHChangeNotify(SHCNE_UPDATEDIR, SHCNF_PATHW, l.startMenuLink.parent_path().c_str(), nullptr);
    out.ok = true;
    return out;
}

Outcome Uninstall(const launcher::InstallLayout& l, bool removeData, const fs::path& self) {
    Outcome out;
    if (CloseRunningLauncher(8000) == CloseResult::Refused) {
        out.error = L"ViceX is open and busy (a download may be running). Finish or cancel it, close ViceX, then try again.";
        return out;
    }
    std::error_code ec;
    RemoveLinkTo(l.startMenuLink, l.exe);
    RemoveLinkTo(l.desktopLink, l.exe);
    RegDeleteTreeW(HKEY_CURRENT_USER, l.uninstallKey.c_str());
    RegDeleteKeyW(HKEY_CURRENT_USER, l.uninstallKey.c_str());

    // The launcher's files, and what its self-update may have left.
    for (const wchar_t* suffix : {L"", L".old", L".new", L".failed"}) {
        if (!DeleteRetry(With(l.exe, suffix))) {
            out.error = L"Couldn't delete " + With(l.exe, suffix).wstring() + L". Close ViceX and try again.";
            return out;
        }
    }
    if (!SameFile(self.parent_path(), l.folder)) {
        DeleteRetry(l.uninstaller);
        RemoveDirectoryW(l.folder.c_str());  // only if empty: files the player put there stay
    } else {
        out.selfDeleteOnExit = true;  // DeleteSelfAfterExit, as the process ends
    }

    // The launcher's settings and download cache, only when asked. Its own
    // folder only (named ViceX, beside the install folder's Programs).
    if (removeData && l.dataFolder.filename() == L"ViceX" && SameFile(l.dataFolder.parent_path(), l.folder.parent_path().parent_path())) {
        fs::remove_all(l.dataFolder, ec);
    }
    out.ok = true;
    return out;
}

void DeleteSelfAfterExit(const launcher::InstallLayout& l, const fs::path& self) {
    // This exe can't delete itself while it runs: a hidden command waits a
    // moment for it to exit, deletes it (twice, a moment apart, in case it
    // was still closing), then removes the folder if nothing else is in it.
    wchar_t system[MAX_PATH] = {};
    GetSystemDirectoryW(system, MAX_PATH);
    const std::wstring cmd = std::wstring(system) + L"\\cmd.exe";
    const std::wstring file = L"\"" + self.wstring() + L"\"";
    const std::wstring wait = L"ping -n 3 127.0.0.1 >nul";
    const std::wstring del = L"del /f /q " + file + L" 2>nul";
    std::wstring line = L"\"" + cmd + L"\" /d /c " + wait + L" & " + del + L" & " + wait + L" & " + del + L" & rmdir \"" +
                        l.folder.wstring() + L"\" 2>nul";
    wchar_t temp[MAX_PATH] = {};
    GetTempPathW(MAX_PATH, temp);
    STARTUPINFOW si{};
    si.cb = sizeof(si);
    PROCESS_INFORMATION pi{};
    if (CreateProcessW(cmd.c_str(), line.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW | DETACHED_PROCESS, nullptr, temp, &si, &pi)) {
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
    }
}

}  // namespace vicex::setup
