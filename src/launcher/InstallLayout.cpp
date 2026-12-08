#include "launcher/InstallLayout.h"

#include <windows.h>
#include <shlobj.h>

#include <system_error>

#pragma comment(lib, "advapi32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "ole32.lib")

namespace fs = std::filesystem;

namespace vicex::launcher {

namespace {

fs::path KnownFolder(REFKNOWNFOLDERID id) {
    PWSTR path = nullptr;
    fs::path out;
    if (SUCCEEDED(SHGetKnownFolderPath(id, KF_FLAG_DEFAULT, nullptr, &path))) out = path;
    CoTaskMemFree(path);
    return out;
}

std::wstring ReadString(HKEY key, const wchar_t* name) {
    DWORD type = 0;
    DWORD bytes = 0;
    if (RegQueryValueExW(key, name, nullptr, &type, nullptr, &bytes) != ERROR_SUCCESS || type != REG_SZ || bytes == 0 ||
        bytes > 64 * 1024) {
        return {};
    }
    std::wstring value(bytes / sizeof(wchar_t), L'\0');
    if (RegQueryValueExW(key, name, nullptr, &type, reinterpret_cast<BYTE*>(value.data()), &bytes) != ERROR_SUCCESS) return {};
    while (!value.empty() && value.back() == L'\0') value.pop_back();
    return value;
}

std::string Narrow(const std::wstring& w) {
    if (w.empty()) return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), nullptr, 0, nullptr, nullptr);
    std::string out(static_cast<std::size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), out.data(), n, nullptr, nullptr);
    return out;
}

bool SamePath(const fs::path& a, const fs::path& b) {
    std::error_code ec;
    const fs::path ca = fs::weakly_canonical(a, ec);
    const fs::path cb = fs::weakly_canonical(b, ec);
    return _wcsicmp(ca.wstring().c_str(), cb.wstring().c_str()) == 0;
}

}  // namespace

InstallLayout DefaultInstallLayout() {
    fs::path local = KnownFolder(FOLDERID_LocalAppData);
    fs::path programs = KnownFolder(FOLDERID_Programs);  // the Start menu's, for this user
    fs::path desktop = KnownFolder(FOLDERID_Desktop);
    std::wstring key = L"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\ViceX";
#ifdef VICEX_TEST_ENDPOINTS
    wchar_t home[MAX_PATH] = {};
    if (GetEnvironmentVariableW(L"VICEX_TEST_HOME", home, MAX_PATH) > 0) {
        local = fs::path(home) / L"LocalAppData";
        programs = fs::path(home) / L"StartMenu" / L"Programs";
        desktop = fs::path(home) / L"Desktop";
        key = L"Software\\ViceX-Test\\Uninstall\\ViceX";
    }
#endif
    InstallLayout l;
    l.folder = local / L"Programs" / L"ViceX";
    l.exe = l.folder / L"ViceX.exe";
    l.uninstaller = l.folder / L"Uninstall ViceX.exe";
    l.startMenuLink = programs / L"ViceX.lnk";
    l.desktopLink = desktop / L"ViceX.lnk";
    l.dataFolder = local / L"ViceX";
    l.uninstallKey = key;
    return l;
}

std::optional<Registration> ReadRegistration(const InstallLayout& layout) {
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, layout.uninstallKey.c_str(), 0, KEY_READ, &key) != ERROR_SUCCESS) return std::nullopt;
    Registration r;
    r.folder = ReadString(key, L"InstallLocation");
    r.version = Narrow(ReadString(key, L"DisplayVersion"));
    RegCloseKey(key);
    if (r.folder.empty()) return std::nullopt;
    return r;
}

namespace {
bool TestHome() {
#ifdef VICEX_TEST_ENDPOINTS
    return GetEnvironmentVariableW(L"VICEX_TEST_HOME", nullptr, 0) > 0;
#else
    return false;
#endif
}
}  // namespace

const wchar_t* LauncherWindowClass() { return TestHome() ? L"ViceX.Launcher.Test" : L"ViceX.Launcher"; }
const wchar_t* LauncherMutexName() { return TestHome() ? L"Local\\ViceX.Launcher.Test" : L"Local\\ViceX.Launcher"; }

bool IsInstalledCopy(const InstallLayout& layout, const fs::path& exe) {
    const auto reg = ReadRegistration(layout);
    return reg && SamePath(reg->folder, exe.parent_path());
}

void RefreshRegisteredVersion(const InstallLayout& layout, const fs::path& exe, const std::string& version) {
    const auto reg = ReadRegistration(layout);
    if (!reg || !SamePath(reg->folder, exe.parent_path()) || reg->version == version) return;
    HKEY key = nullptr;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, layout.uninstallKey.c_str(), 0, KEY_SET_VALUE, &key) != ERROR_SUCCESS) return;
    const std::wstring wide(version.begin(), version.end());  // digits and dots only
    RegSetValueExW(key, L"DisplayVersion", 0, REG_SZ, reinterpret_cast<const BYTE*>(wide.c_str()),
                   static_cast<DWORD>((wide.size() + 1) * sizeof(wchar_t)));
    RegCloseKey(key);
}

}  // namespace vicex::launcher
