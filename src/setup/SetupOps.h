// What ViceX-Setup.exe does, apart from its window: install the ViceX.exe it
// carries for the current Windows user, update or repair an earlier install,
// and uninstall. No administrator rights: everything goes under the user's
// own folders and HKEY_CURRENT_USER (launcher/InstallLayout.h says where).
//
// Install never leaves a broken launcher behind: the new ViceX.exe is written
// beside the old one as ViceX.exe.new, read back and checked (SHA-256, a 64-bit
// exe with the expected version) and only then swapped in; if the swap fails,
// the old one is put back. Uninstall removes the launcher, its shortcuts and
// its Apps entry; the launcher's settings and download cache only when asked,
// and never the installed ViceX editions, darner or larp.
#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <functional>
#include <optional>
#include <string>

#include "launcher/InstallLayout.h"

namespace vicex::setup {

// The ViceX.exe inside this setup (an RCDATA resource).
struct Payload {
    const std::uint8_t* data = nullptr;
    std::size_t size = 0;
    std::string version;  // its file version, "2.1.0"
    std::string sha256;
};
std::optional<Payload> LoadPayload();

// The version of the ViceX.exe in the install folder, or "" when there's none.
std::string InstalledVersion(const launcher::InstallLayout& layout);

// A running launcher (installed or portable) is asked to close, as if its
// close button had been clicked. Refused: it's busy (a download is running)
// or didn't close in time.
enum class CloseResult { NotRunning, Closed, Refused };
CloseResult CloseRunningLauncher(int timeoutMs);

struct InstallOptions {
    bool desktopShortcut = true;
};

struct Outcome {
    bool ok = false;
    std::wstring error;  // for the player, when !ok
    bool selfDeleteOnExit = false;  // Uninstall ran from the install folder: call DeleteSelfAfterExit last
};

// `progress` gets the step (0 to 4) as it starts.
Outcome Install(const launcher::InstallLayout& layout, const Payload& payload, const std::filesystem::path& setupExe,
                const InstallOptions& options, const std::function<void(int)>& progress);

// `self` is the running uninstaller. When it's inside the install folder it
// can't delete itself: the Outcome says so, and the program calls
// DeleteSelfAfterExit just before it ends (after its window has closed).
Outcome Uninstall(const launcher::InstallLayout& layout, bool removeData, const std::filesystem::path& self);

// Starts a short-lived hidden command that deletes `self` once this process
// has exited, then the install folder if it's empty.
void DeleteSelfAfterExit(const launcher::InstallLayout& layout, const std::filesystem::path& self);

}  // namespace vicex::setup
