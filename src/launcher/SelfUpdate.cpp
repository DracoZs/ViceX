#include "launcher/SelfUpdate.h"

#include <windows.h>

#include <fstream>
#include <sstream>

#include "launcher/Sha256.h"

namespace vicex::launcher {

namespace fs = std::filesystem;

namespace {

fs::path With(const fs::path& exe, const wchar_t* suffix) {
    fs::path p = exe;
    p += suffix;
    return p;
}

std::string FileSha(const fs::path& file) {
    std::ifstream in(file, std::ios::binary);
    if (!in) return {};
    Sha256 sha;
    char buffer[65536];
    while (in) {
        in.read(buffer, sizeof(buffer));
        const std::streamsize got = in.gcount();
        if (got > 0) sha.Add(buffer, static_cast<std::size_t>(got));
    }
    return Sha256::ToHex(sha.Finish());
}

bool Move(const fs::path& from, const fs::path& to) {
    return MoveFileExW(from.c_str(), to.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != FALSE;
}

}  // namespace

SelfUpdateResult ApplySelfUpdate(const fs::path& exe, const fs::path& newExe, const std::string& expectedSha256,
                                 const std::wstring& extraArgs, unsigned long handshakeMs) {
    SelfUpdateResult out;
    const fs::path incoming = With(exe, L".new");
    const fs::path old = With(exe, L".old");
    std::error_code ec;

    // 1. Beside the running exe, checked again where it'll run from.
    fs::remove(incoming, ec);
    if (!CopyFileW(newExe.c_str(), incoming.c_str(), FALSE)) {
        out.error = "The new launcher couldn't be written next to this one (" + exe.parent_path().u8string() +
                    "). Move ViceX.exe to a folder you can write to, like Downloads or Desktop.";
        return out;
    }
    if (FileSha(incoming) != expectedSha256) {
        fs::remove(incoming, ec);
        out.error = "The new launcher didn't read back as downloaded, so it wasn't used.";
        return out;
    }

    // 2. The swap.
    fs::remove(old, ec);
    if (!Move(exe, old)) {
        fs::remove(incoming, ec);
        out.error = "This launcher couldn't step aside for the new one; nothing was changed.";
        return out;
    }
    if (!Move(incoming, exe)) {
        Move(old, exe);
        fs::remove(incoming, ec);
        out.error = "The new launcher couldn't be put in place; this one was kept.";
        return out;
    }

    // 3. Start it and wait for its word.
    std::wstringstream name;
    name << L"Local\\ViceX.Launcher.Updated." << GetCurrentProcessId() << L"." << GetTickCount64();
    const std::wstring eventName = name.str();
    const HANDLE ready = CreateEventW(nullptr, TRUE, FALSE, eventName.c_str());
    std::wstring command = L"\"" + exe.wstring() + L"\" --after-update " + std::to_wstring(GetCurrentProcessId()) +
                           L" " + eventName;
    if (!extraArgs.empty()) command += L" " + extraArgs;
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    const BOOL started = CreateProcessW(exe.c_str(), command.data(), nullptr, nullptr, FALSE, 0, nullptr,
                                        exe.parent_path().c_str(), &startup, &process);
    bool healthy = false;
    if (started && ready != nullptr) {
        const HANDLE waits[2] = {ready, process.hProcess};
        const DWORD which = WaitForMultipleObjects(2, waits, FALSE, handshakeMs);
        healthy = which == WAIT_OBJECT_0;
    }
    if (ready != nullptr) CloseHandle(ready);

    if (healthy) {
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
        out.ok = true;
        return out;
    }

    // 4. It didn't come up: stop it and put this launcher back.
    if (started) {
        TerminateProcess(process.hProcess, 1);
        WaitForSingleObject(process.hProcess, 5000);
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
    }
    const fs::path failed = With(exe, L".failed");
    fs::remove(failed, ec);
    if (Move(exe, failed) && Move(old, exe)) {
        out.rolledBack = true;
        out.error = started ? "The new launcher didn't start properly, so this version was put back."
                            : "The new launcher couldn't be started, so this version was put back.";
    } else {
        out.error = "The new launcher didn't start, and the old one couldn't be put back automatically: rename " +
                    old.filename().u8string() + " to " + exe.filename().u8string() + " in " +
                    exe.parent_path().u8string() + ".";
    }
    return out;
}

AfterUpdate ParseAfterUpdate(const std::wstring& commandLine) {
    AfterUpdate after;
    const std::wstring flag = L"--after-update ";
    const std::size_t at = commandLine.find(flag);
    if (at == std::wstring::npos) return after;
    std::wistringstream in(commandLine.substr(at + flag.size()));
    unsigned long pid = 0;
    std::wstring name;
    if (!(in >> pid >> name)) return after;
    if (name.rfind(L"Local\\ViceX.Launcher.Updated.", 0) != 0) return after;
    after.active = true;
    after.oldProcess = pid;
    after.eventName = name;
    return after;
}

void ConfirmUpdated(const AfterUpdate& after) {
    if (!after.active) return;
    const HANDLE ready = OpenEventW(EVENT_MODIFY_STATE, FALSE, after.eventName.c_str());
    if (ready != nullptr) {
        SetEvent(ready);
        CloseHandle(ready);
    }
}

void CleanUpSelfUpdate(const fs::path& exe) {
    // The old launcher may still be closing: give it a moment.
    for (const wchar_t* suffix : {L".old", L".new", L".failed"}) {
        const fs::path leftover = With(exe, suffix);
        for (int attempt = 0; attempt < 20; ++attempt) {
            std::error_code ec;
            if (!fs::exists(leftover, ec)) break;
            if (fs::remove(leftover, ec)) break;
            Sleep(250);
        }
    }
}

}  // namespace vicex::launcher
