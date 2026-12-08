// The darner mod's loader (vicex.dll) against a stand-in core, loaded into
// this process the way darner loads mods: LoadLibraryW on the file at the
// top of a mods folder.
//
//   darner_loader_test <vicex.dll> <darner_fake_core.dll>
//
// Checks that the loader starts the core from vicex\vicex_core.dll through a
// copy in %TEMP%, passes the mods folder to ws_start, and, with vicex.dev,
// stops and restarts the core when a new build replaces it.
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

std::wstring TempFolder() {
    wchar_t temp[MAX_PATH + 1];
    GetTempPathW(MAX_PATH + 1, temp);
    return std::wstring(temp) + L"vicex-loader-test-" + std::to_wstring(GetCurrentProcessId());
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    if (argc < 3) {
        std::printf("usage: darner_loader_test <vicex.dll> <darner_fake_core.dll>\n");
        return 2;
    }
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

    const std::string log = ReadText(folder + L"\\vicex.log");
    Check(log.find("loader: core #1 started") != std::string::npos, "vicex.log says core #1 started");
    Check(log.find("loader: core stopped and unloaded") != std::string::npos, "vicex.log says the core was unloaded");
    Check(log.find("loader: core #2 started") != std::string::npos, "vicex.log says core #2 started");

    // Like darner, never unload the loader: its thread keeps watching until the process ends.
    std::printf("%s\n", g_failures == 0 ? "darner loader: all checks passed" : "darner loader: FAILED");
    std::fflush(stdout);
    TerminateProcess(GetCurrentProcess(), g_failures == 0 ? 0 : 1);
    return 0;
}
