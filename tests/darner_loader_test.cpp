// The darner mod's loader (vicex.dll) against a stand-in core, loaded into
// this process the way darner loads mods: LoadLibraryW on the file at the
// top of a mods folder.
//
//   darner_loader_test <vicex.dll> <darner_fake_core.dll>
//
// Checks that the loader starts the core from vicex\vicex_core.dll through a
// copy in %TEMP%, passes the mods folder to ws_start, and, with vicex.dev,
// stops and restarts the core when a new build replaces it. And that ViceX
// stays idle in VI:MP's multiplayer: started by it (a copy of this test with
// VIMP_SERVER set), or joined by an old client of it after ViceX started; and
// that it runs in a story game where VI:MP's client is loaded but offline. And
// that it stops when a co-op session starts in the game: one darner writes to
// its log, or one with Menyoo's named thread.
#include <windows.h>

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

namespace {

int g_failures = 0;

void Check(bool ok, const char* what) {
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++g_failures;
}

std::wstring ReadWide(const std::wstring& path) {
    std::ifstream file(path, std::ios::binary);
    std::string bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
    return std::wstring(reinterpret_cast<const wchar_t*>(bytes.data()), bytes.size() / sizeof(wchar_t));
}

std::string ReadText(const std::wstring& path) {
    std::ifstream file(path, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
}

std::vector<std::wstring> Lines(const std::wstring& text) {
    std::vector<std::wstring> lines;
    std::wstringstream stream(text);
    for (std::wstring line; std::getline(stream, line);) {
        if (!line.empty()) lines.push_back(line);
    }
    return lines;
}

// Waits up to timeoutMs for calls.txt to have at least `count` lines.
std::vector<std::wstring> WaitForCalls(const std::wstring& calls, std::size_t count, DWORD timeoutMs) {
    const DWORD start = GetTickCount();
    for (;;) {
        auto lines = Lines(ReadWide(calls));
        if (lines.size() >= count || GetTickCount() - start > timeoutMs) return lines;
        Sleep(50);
    }
}

// Windows gives process numbers out again: the time keeps an old run's calls.txt out of this one.
std::wstring TempFolder() {
    wchar_t temp[MAX_PATH + 1];
    GetTempPathW(MAX_PATH + 1, temp);
    return std::wstring(temp) + L"vicex-loader-test-" + std::to_wstring(GetCurrentProcessId()) + L"-" +
           std::to_wstring(GetTickCount64());
}

// A game VI:MP started: this process has VIMP_SERVER set.
int InVimp(const std::wstring& vicex, const std::wstring& core) {
    const std::wstring mods = TempFolder(), folder = mods + L"\\vicex";
    CreateDirectoryW(mods.c_str(), nullptr);
    CreateDirectoryW(folder.c_str(), nullptr);
    CopyFileW(vicex.c_str(), (mods + L"\\vicex.dll").c_str(), FALSE);
    CopyFileW(core.c_str(), (folder + L"\\vicex_core.dll").c_str(), FALSE);
    Check(LoadLibraryW((mods + L"\\vicex.dll").c_str()) != nullptr, "in a game VI:MP started, vicex.dll loads");
    std::string log;
    for (int i = 0; i < 100 && log.find("stays idle") == std::string::npos; ++i) {
        Sleep(50);
        log = ReadText(folder + L"\\vicex.log");
    }
    Check(log.find("VI:MP started this game: ViceX is for story mode only") != std::string::npos, "vicex.log says why ViceX is idle");
    Sleep(800);
    Check(GetFileAttributesW((folder + L"\\calls.txt").c_str()) == INVALID_FILE_ATTRIBUTES, "and the core is never started");
    std::fflush(stdout);
    TerminateProcess(GetCurrentProcess(), g_failures == 0 ? 0 : 1);
    return 0;
}

// A story game with VI:MP installed: its client is in mods, offline. With `server`, the game VI:MP restarts to join one.
int WithOfflineClient(const std::wstring& vicex, const std::wstring& core, bool server) {
    const std::wstring mods = TempFolder(), folder = mods + L"\\vicex", client = mods + L"\\vimp.asi";
    CreateDirectoryW(mods.c_str(), nullptr);
    CreateDirectoryW(folder.c_str(), nullptr);
    CopyFileW(vicex.c_str(), (mods + L"\\vicex.dll").c_str(), FALSE);
    CopyFileW(core.c_str(), (folder + L"\\vicex_core.dll").c_str(), FALSE);
    CopyFileW(core.c_str(), client.c_str(), FALSE);
    {
        // The mark across the loader's 64 KB blocks, the hardest place to see it.
        std::ofstream file(client, std::ios::binary | std::ios::app);
        file.seekp(0, std::ios::end);
        const std::size_t size = static_cast<std::size_t>(file.tellp());
        file << std::string((1 << 16) - size % (1 << 16) + (1 << 16) - 7, 'x') << "lobby: no server given (test)";
    }
    Check(LoadLibraryW(client.c_str()) != nullptr, "a stand-in of VI:MP's client with offline mode loads first");
    Check(LoadLibraryW((mods + L"\\vicex.dll").c_str()) != nullptr, "then vicex.dll loads");
    const std::wstring calls = folder + L"\\calls.txt";
    if (server) {
        Sleep(1500);
        Check(GetFileAttributesW(calls.c_str()) == INVALID_FILE_ATTRIBUTES, "on a server the core is never started");
    } else {
        Check(WaitForCalls(calls, 1, 5000).size() == 1, "with VI:MP offline the core starts");
        Sleep(1500);
        Check(WaitForCalls(calls, 2, 300).size() == 1, "and keeps running");
        const std::string log = ReadText(folder + L"\\vicex.log");
        const auto said = log.find("is loaded, offline: this is a story game");
        Check(said != std::string::npos && log.find("is loaded, offline", said + 1) == std::string::npos, "vicex.log says so once");
    }
    std::fflush(stdout);
    TerminateProcess(GetCurrentProcess(), g_failures == 0 ? 0 : 1);
    return 0;
}

// A game vodka-continued starts with Play online: FasterMP comes after ViceX, once the title is there.
int InPlayOnline(const std::wstring& vicex, const std::wstring& core) {
    const std::wstring mods = TempFolder(), folder = mods + L"\\vicex";
    CreateDirectoryW(mods.c_str(), nullptr);
    CreateDirectoryW(folder.c_str(), nullptr);
    CopyFileW(vicex.c_str(), (mods + L"\\vicex.dll").c_str(), FALSE);
    CopyFileW(core.c_str(), (folder + L"\\vicex_core.dll").c_str(), FALSE);
    wchar_t value[4] = {};
    const bool online = GetEnvironmentVariableW(L"VODKA_PLAY_ONLINE", value, 4) == 1 && value[0] == L'1';
    Check(LoadLibraryW((mods + L"\\vicex.dll").c_str()) != nullptr, "in vodka-continued, vicex.dll loads");
    const std::wstring calls = folder + L"\\calls.txt";
    if (online) {
        Sleep(1500);
        Check(GetFileAttributesW(calls.c_str()) == INVALID_FILE_ATTRIBUTES, "in a game started with Play online the core is never started");
        Check(ReadText(folder + L"\\vicex.log").find("started this game with Play online (FasterMP)") != std::string::npos, "and vicex.log says why");
    } else {
        Check(WaitForCalls(calls, 1, 5000).size() == 1, "in one started with Play it is");
    }
    std::fflush(stdout);
    TerminateProcess(GetCurrentProcess(), g_failures == 0 ? 0 : 1);
    return 0;
}

// A story game where a co-op session starts later: darner writes it to this process's log, or a thread of the session's
// appears (`thread`: Menyoo's, or one of Mandy's).
// `native`: as Darner Native does, the log has another process's number and DARNER_LOG_FILE names it. `suspect`: as
// Suspect Native does, which is that program with its library and its switches under names of its own.
int WithSession(const std::wstring& vicex, const std::wstring& core, const wchar_t* threadName, bool native = false, bool suspect = false) {
    const bool byLog = threadName == nullptr;
    const std::wstring home = TempFolder(), mods = home + L"\\mods", folder = mods + L"\\vicex", logs = home + L"\\logs";
    for (const auto& each : {home, mods, folder, logs}) CreateDirectoryW(each.c_str(), nullptr);
    CopyFileW(vicex.c_str(), (mods + L"\\vicex.dll").c_str(), FALSE);
    CopyFileW(core.c_str(), (folder + L"\\vicex_core.dll").c_str(), FALSE);
    const std::wstring id = std::to_wstring(GetCurrentProcessId());
    // Another game's log, with a session on: none of ViceX's business.
    std::ofstream(logs + L"\\darner-play-20260101-000000-1" + id + L".log") << "INFO online: Menyoo DX12's multiplayer attached\n";
    const std::wstring own = logs + L"\\darner-play-20260101-000000-" + (native ? L"2" : L"") + id + L".log";
    std::ofstream log(own, std::ios::binary);
    if (native) SetEnvironmentVariableW(suspect ? L"SUSPECT_NATIVE_LOG_FILE" : L"DARNER_LOG_FILE", own.c_str());
    if (suspect) {
        // Any library will do: the loader only looks for its name.
        const std::wstring library = home + L"\\suspect_native.dll";
        CopyFileW(core.c_str(), library.c_str(), FALSE);
        Check(LoadLibraryExW(library.c_str(), nullptr, DONT_RESOLVE_DLL_REFERENCES) != nullptr, "suspect_native.dll's stand-in loads");
    }
    log << std::string(200000, 'x') << "\nINFO online: a story game\n" << std::flush;
    Check(LoadLibraryW((mods + L"\\vicex.dll").c_str()) != nullptr, "in darner, vicex.dll loads");
    const std::wstring calls = folder + L"\\calls.txt";
    Check(WaitForCalls(calls, 1, 5000).size() == 1, "the core starts in a story game");
    Check(WaitForCalls(calls, 2, 2600).size() == 1, "and keeps running with no session");
    if (byLog) {
        // The line cut in two by the loader's reads.
        log << "INFO online: Menyoo DX12's multip" << std::flush;
        Sleep(2300);
        log << "layer attached\n" << std::flush;
    } else {
        const HANDLE thread = CreateThread(nullptr, 0, [](LPVOID) -> DWORD { Sleep(INFINITE); return 0; }, nullptr, 0, nullptr);
        SetThreadDescription(thread, L"leonida-online-");  // only like one of them
        Check(WaitForCalls(calls, 2, 4500).size() == 1, "a thread with another name changes nothing");
        SetThreadDescription(thread, threadName);
    }
    const auto lines = WaitForCalls(calls, 2, 6000);
    Check(lines.size() == 2 && lines[1] == L"stop", byLog ? "the core stops when darner's log shows a session"
                                                           : "the core stops when a co-op session's thread appears");
    Sleep(300);
    const std::string said = ReadText(folder + L"\\vicex.log");
    const bool mandy = !byLog && std::wstring(threadName) != L"menyoo-coop-keepalive";
    Check(said.find(byLog ? "darner's multiplayer (F1 > Online) is on" : mandy ? "Mandy's multiplayer (F1 > Online) is on" : "a co-op session (Menyoo) is on") != std::string::npos,
          "vicex.log says why");
    std::fflush(stdout);
    TerminateProcess(GetCurrentProcess(), g_failures == 0 ? 0 : 1);
    return 0;
}

// Runs this test again in a process of its own, with `mode` as its last argument.
bool RunSelf(wchar_t** argv, const wchar_t* mode) {
    wchar_t self[MAX_PATH + 1] = {};
    GetModuleFileNameW(nullptr, self, MAX_PATH);
    std::wstring command = L"\"" + std::wstring(self) + L"\" \"" + argv[1] + L"\" \"" + argv[2] + L"\" " + mode;
    STARTUPINFOW start{};
    start.cb = sizeof(start);
    PROCESS_INFORMATION child{};
    std::fflush(stdout);
    DWORD code = 1;
    if (CreateProcessW(nullptr, command.data(), nullptr, nullptr, TRUE, 0, nullptr, nullptr, &start, &child)) {
        if (WaitForSingleObject(child.hProcess, 20000) == WAIT_OBJECT_0) GetExitCodeProcess(child.hProcess, &code);
        CloseHandle(child.hProcess);
        CloseHandle(child.hThread);
    }
    return code == 0;
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    if (argc < 3) {
        std::printf("usage: darner_loader_test <vicex.dll> <darner_fake_core.dll>\n");
        return 2;
    }
    if (argc > 3 && std::wstring(argv[3]) == L"--vimp") return InVimp(argv[1], argv[2]);
    if (argc > 3 && std::wstring(argv[3]) == L"--vimp-offline") return WithOfflineClient(argv[1], argv[2], false);
    if (argc > 3 && std::wstring(argv[3]) == L"--vimp-joined") return WithOfflineClient(argv[1], argv[2], true);
    if (argc > 3 && std::wstring(argv[3]) == L"--play-online") return InPlayOnline(argv[1], argv[2]);
    if (argc > 3 && std::wstring(argv[3]) == L"--session-log") return WithSession(argv[1], argv[2], nullptr);
    if (argc > 3 && std::wstring(argv[3]) == L"--session-thread") return WithSession(argv[1], argv[2], L"menyoo-coop-keepalive");
    if (argc > 3 && std::wstring(argv[3]) == L"--session-mandy") return WithSession(argv[1], argv[2], L"leonida-online-hud");
    if (argc > 3 && std::wstring(argv[3]) == L"--session-mandy-joining") return WithSession(argv[1], argv[2], L"leonida-online");
    if (argc > 3 && std::wstring(argv[3]) == L"--session-native") return WithSession(argv[1], argv[2], nullptr, true);
    if (argc > 3 && std::wstring(argv[3]) == L"--session-suspect") return WithSession(argv[1], argv[2], nullptr, true, true);
    const std::wstring mods = TempFolder();
    const std::wstring folder = mods + L"\\vicex";
    CreateDirectoryW(mods.c_str(), nullptr);
    CreateDirectoryW(folder.c_str(), nullptr);
    const std::wstring core = folder + L"\\vicex_core.dll";
    Check(CopyFileW(argv[1], (mods + L"\\vicex.dll").c_str(), FALSE) != 0, "vicex.dll copied into a mods folder");
    Check(CopyFileW(argv[2], core.c_str(), FALSE) != 0, "stand-in core copied to vicex\\vicex_core.dll");
    // Development mode: the loader keeps watching the core.
    std::ofstream(folder + L"\\vicex.dev").put('\n');

    const HMODULE loader = LoadLibraryW((mods + L"\\vicex.dll").c_str());
    Check(loader != nullptr, "darner's way of loading a mod (LoadLibraryW) loads vicex.dll");

    const std::wstring calls = folder + L"\\calls.txt";
    auto lines = WaitForCalls(calls, 1, 5000);
    Check(lines.size() == 1, "the loader called ws_start once");
    if (!lines.empty()) {
        const std::wstring& line = lines[0];
        Check(line.rfind(L"start|" + mods + L"|", 0) == 0, "ws_start got the mods folder");
        Check(line.find(L"\\vicex-live\\core-") != std::wstring::npos, "the core ran from its copy in %TEMP%");
    }

    // A new build replaces the core: the old one stops, the new one starts.
    Sleep(600);
    Check(CopyFileW(argv[2], core.c_str(), FALSE) != 0, "a new build of the core replaced the old one");
    FILETIME now;
    GetSystemTimeAsFileTime(&now);
    const HANDLE file = CreateFileW(core.c_str(), FILE_WRITE_ATTRIBUTES, FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0,
                                    nullptr);
    SetFileTime(file, nullptr, nullptr, &now);
    CloseHandle(file);
    lines = WaitForCalls(calls, 3, 8000);
    Check(lines.size() == 3, "the loader reloaded the core once");
    if (lines.size() == 3) {
        Check(lines[1] == L"stop", "ws_stop came before the new core started");
        Check(lines[2].find(L"\\core-" + std::to_wstring(GetCurrentProcessId()) + L"-2.dll") != std::wstring::npos,
              "the new core is a new copy");
    }

    // A second vicex.dll from another mods folder, in the same process (larp
    // searches several folders; an injection may follow a mods\ load):
    // it must start nothing.
    const std::wstring mods2 = mods + L"-second";
    const std::wstring folder2 = mods2 + L"\\vicex";
    CreateDirectoryW(mods2.c_str(), nullptr);
    CreateDirectoryW(folder2.c_str(), nullptr);
    Check(CopyFileW(argv[1], (mods2 + L"\\vicex.dll").c_str(), FALSE) != 0, "a second vicex.dll in another mods folder");
    Check(CopyFileW(argv[2], (folder2 + L"\\vicex_core.dll").c_str(), FALSE) != 0, "with a core of its own");
    Check(LoadLibraryW((mods2 + L"\\vicex.dll").c_str()) != nullptr, "the second vicex.dll loads as a module");
    std::string log2;
    for (int i = 0; i < 100 && log2.find("already running") == std::string::npos; ++i) {
        Sleep(50);
        log2 = ReadText(folder2 + L"\\vicex.log");
    }
    Check(log2.find("another ViceX is already running in this game") != std::string::npos,
          "the second copy says another ViceX already runs");
    Sleep(500);
    Check(GetFileAttributesW((folder2 + L"\\calls.txt").c_str()) == INVALID_FILE_ATTRIBUTES,
          "the second copy never called ws_start");
    Check(WaitForCalls(calls, 4, 300).size() == 3, "the first core wasn't stopped or started again");

    const std::string log = ReadText(folder + L"\\vicex.log");
    Check(log.find("loader: core #1 started") != std::string::npos, "vicex.log says core #1 started");
    Check(log.find("loader: core stopped and unloaded") != std::string::npos, "vicex.log says the core was unloaded");
    Check(log.find("loader: core #2 started") != std::string::npos, "vicex.log says core #2 started");

    // An old client of VI:MP arrives after ViceX (a stand-in: any module of that name): the core is stopped.
    const std::wstring client = mods + L"\\vimp.asi";
    Check(CopyFileW(argv[2], client.c_str(), FALSE) != 0 && LoadLibraryW(client.c_str()) != nullptr, "a stand-in vimp.asi loads");
    lines = WaitForCalls(calls, 4, 5000);
    Check(lines.size() == 4 && lines[3] == L"stop", "the core stops when an old VI:MP client is loaded");
    Check(ReadText(folder + L"\\vicex.log").find("an old VI:MP client (vimp.asi, before 0.3.5) is loaded in this game") != std::string::npos,
          "vicex.log says VI:MP's client is there");

    Check(RunSelf(argv, L"--session-log"), "ViceX stops when darner's multiplayer starts");
    Check(RunSelf(argv, L"--session-native"), "and in Darner Native, whose log has another process's number");
    Check(RunSelf(argv, L"--session-suspect"), "and in Suspect Native, which names that log in a variable of its own");
    Check(RunSelf(argv, L"--session-thread"), "ViceX stops when a Menyoo co-op session starts");
    Check(RunSelf(argv, L"--session-mandy"), "ViceX stops when Mandy's multiplayer is on");
    Check(RunSelf(argv, L"--session-mandy-joining"), "and as soon as it connects");

    // A story game with VI:MP installed, the same after joining a server, and a game VI:MP starts itself.
    Check(RunSelf(argv, L"--vimp-offline"), "ViceX runs in a story game where VI:MP is loaded offline");
    SetEnvironmentVariableW(L"VIMP_SERVER", L"127.0.0.1:7788");
    Check(RunSelf(argv, L"--vimp-joined"), "ViceX stays idle when that client joined a server");
    Check(RunSelf(argv, L"--vimp"), "ViceX stays idle in a game VI:MP started");

    SetEnvironmentVariableW(L"VIMP_SERVER", nullptr);
    SetEnvironmentVariableW(L"VODKA_PLAY_ONLINE", L"0");
    Check(RunSelf(argv, L"--play-online"), "ViceX runs in a game vodka-continued starts with Play");
    SetEnvironmentVariableW(L"VODKA_PLAY_ONLINE", L"1");
    Check(RunSelf(argv, L"--play-online"), "ViceX stays idle in one it starts with Play online");

    // Like darner, never unload the loader: its thread keeps watching until the process ends.
    std::printf("%s\n", g_failures == 0 ? "darner loader: all checks passed" : "darner loader: FAILED");
    std::fflush(stdout);
    TerminateProcess(GetCurrentProcess(), g_failures == 0 ? 0 : 1);
    return 0;
}
