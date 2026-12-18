// vicex-inject: loads an edition's installed ViceX into the running game,
// for ViceX Dev (tools/dev/ViceX-Dev.ps1): a developer's way to try a build without installing it.
//
//   vicex-inject.exe [edition] [--wait <seconds>]
//
// edition is darner, larp or vodka (default vodka). It loads
// %USERPROFILE%\vicex-<edition>\vicex.dll into the host's process once the
// game is inside it (the host's game module is loaded and its window has
// been up a few seconds), with tools/dev/GameProcess.
// Without --wait it only looks once.
//
// Exit codes: 0 loaded, 3 ViceX was already in the game, 4 no game running
// (or not loaded yet), 5 no install of that edition, 6 Windows refused
// (access denied: the game runs as administrator), 7 the load failed,
// 2 bad arguments.
#include <windows.h>

#include <cstdio>
#include <cstdlib>
#include <string>

#include "GameProcess.h"

using namespace vicex::dev;

namespace {

int Say(int code, const char* text) {
    std::printf("%s\n", text);
    return code;
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    std::string key = "vodka";
    int waitSeconds = 0;
    for (int i = 1; i < argc; ++i) {
        const std::wstring arg = argv[i];
        if (arg == L"--wait" && i + 1 < argc) {
            waitSeconds = _wtoi(argv[++i]);
        } else if (!arg.empty() && arg[0] != L'-') {
            key.clear();
            for (const wchar_t c : arg) key += static_cast<char>(c < 128 ? c : '?');  // edition keys are ASCII
        } else {
            return Say(2, "usage: vicex-inject.exe [darner|larp|vodka] [--wait <seconds>]");
        }
    }
    const Build* build = BuildByKey(key);
    if (build == nullptr) return Say(2, "unknown edition");

    const std::filesystem::path dll = UserFolder() / ("vicex-" + key) / "vicex.dll";
    std::error_code error;
    if (!std::filesystem::is_regular_file(dll, error)) return Say(5, "no-install: that edition isn't installed (no vicex.dll)");

    // The game is in: its module is mapped and its window has been up for the
    // settle time (the game starts its systems right after it).
    const ULONGLONG until = GetTickCount64() + static_cast<ULONGLONG>(waitSeconds) * 1000;
    ULONGLONG windowSince = 0;
    unsigned long processId = 0;
    for (;;) {
        const auto game = FindProcess(build->exeNames, build->modulePrefixes);
        const bool inGame = game && HasModulePrefix(game->id, build->modulePrefixes) && HasWindow(game->id);
        if (inGame) {
            if (game->id != processId) {
                processId = game->id;
                windowSince = GetTickCount64();
            }
            // Already running for a while when we first look: no need to wait.
            if (waitSeconds == 0 || GetTickCount64() - windowSince >= kSettleMs) break;
        } else {
            processId = 0;
        }
        if (GetTickCount64() >= until) return Say(4, "no-game: the game isn't running (or hasn't loaded yet)");
        Sleep(500);
    }

    if (HasModule(processId, "vicex.dll")) return Say(3, "already: ViceX is already in the game");
    switch (LoadModule(processId, dll)) {
        case LoadResult::Loaded:
            return Say(0, "loaded: ViceX is in the game");
        case LoadResult::AccessDenied:
            return Say(6, "denied: Windows refused (is the game running as administrator?)");
        case LoadResult::Failed:
        default:
            return Say(7, "failed: the load failed; see vicex\\vicex.log");
    }
}
