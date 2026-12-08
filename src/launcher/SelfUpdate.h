// How the launcher replaces itself. Windows won't overwrite a running exe,
// but it lets one be renamed, so:
//
//   1. the checked new launcher is copied next to this one as ViceX.exe.new
//      and read back against its checksum;
//   2. ViceX.exe is renamed to ViceX.exe.old and ViceX.exe.new to ViceX.exe;
//   3. the new ViceX.exe starts with --after-update <this process> <event>,
//      and once its window is up it signals the event;
//   4. no signal within kHandshakeMs, or the new one exits first: it's
//      stopped, ViceX.exe.old goes back to ViceX.exe, and this launcher
//      carries on as before and says why.
//
// The next start removes ViceX.exe.old (and a .new an interrupted update
// left). Settings live in %LOCALAPPDATA%\ViceX and the editions' folders, so
// nothing the player set is touched.
#pragma once

#include <filesystem>
#include <string>

namespace vicex::launcher {

constexpr unsigned long kHandshakeMs = 45000;

struct SelfUpdateResult {
    bool ok = false;           // the new launcher runs: this one should close now
    bool rolledBack = false;   // it didn't, and the old one is back in place
    std::string error;
};

// Steps 1 to 4 for the running exe `exe`. `extraArgs` go to the new
// process (after the handshake arguments).
SelfUpdateResult ApplySelfUpdate(const std::filesystem::path& exe, const std::filesystem::path& newExe,
                                 const std::string& expectedSha256, const std::wstring& extraArgs = L"",
                                 unsigned long handshakeMs = kHandshakeMs);

// In the new launcher: what --after-update asked for. Call ConfirmUpdated
// once the window works.
struct AfterUpdate {
    bool active = false;
    unsigned long oldProcess = 0;
    std::wstring eventName;
};
AfterUpdate ParseAfterUpdate(const std::wstring& commandLine);
void ConfirmUpdated(const AfterUpdate& after);

// At start: clears what earlier updates left beside `exe` (.old, .new,
// .failed). Never touches `exe` itself.
void CleanUpSelfUpdate(const std::filesystem::path& exe);

}  // namespace vicex::launcher
