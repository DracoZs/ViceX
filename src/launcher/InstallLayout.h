// Where ViceX-Setup.exe installs the launcher for one Windows user, and how
// the launcher tells that it's the installed copy. Shared by the installer
// (src/setup) and the launcher (Settings > About, and the version Windows
// shows in Apps, which the launcher keeps current after it updates itself).
//
// Everything is per user, so nothing needs administrator rights:
//   %LOCALAPPDATA%\Programs\ViceX\ViceX.exe   the launcher
//   %LOCALAPPDATA%\Programs\ViceX\Uninstall ViceX.exe
//   Start menu and (if chosen) desktop shortcuts, both "ViceX.lnk"
//   HKCU\Software\Microsoft\Windows\CurrentVersion\Uninstall\ViceX  (Apps)
// The launcher's settings stay in %LOCALAPPDATA%\ViceX and the editions in
// the user's folder, as with the portable ViceX.exe, so moving from one to
// the other keeps everything.
//
// Test builds (VICEX_TEST_ENDPOINTS) with VICEX_TEST_HOME set put all of it
// under that folder and use HKCU\Software\ViceX-Test\... instead, so the
// installer's tests never touch the real profile.
#pragma once

#include <filesystem>
#include <optional>
#include <string>

namespace vicex::launcher {

struct InstallLayout {
    std::filesystem::path folder;       // the install folder
    std::filesystem::path exe;          // folder\ViceX.exe
    std::filesystem::path uninstaller;  // folder\Uninstall ViceX.exe
    std::filesystem::path startMenuLink;
    std::filesystem::path desktopLink;
    std::filesystem::path dataFolder;   // %LOCALAPPDATA%\ViceX: settings and downloads
    std::wstring uninstallKey;          // under HKEY_CURRENT_USER
};

InstallLayout DefaultInstallLayout();

// What the Apps entry says, if there is one.
struct Registration {
    std::filesystem::path folder;  // InstallLocation
    std::string version;           // DisplayVersion
};
std::optional<Registration> ReadRegistration(const InstallLayout& layout);

// True when `exe` is the launcher the Apps entry points at.
bool IsInstalledCopy(const InstallLayout& layout, const std::filesystem::path& exe);

// The launcher window's class and its single-instance mutex: how the
// installer finds a running launcher to close. Test builds with
// VICEX_TEST_HOME set use their own names, so tests never close (or wait
// on) the player's real launcher.
const wchar_t* LauncherWindowClass();
const wchar_t* LauncherMutexName();

// After a self-update the installed launcher writes its new version into
// the Apps entry. Does nothing for a portable copy.
void RefreshRegisteredVersion(const InstallLayout& layout, const std::filesystem::path& exe, const std::string& version);

}  // namespace vicex::launcher
