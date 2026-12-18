// ViceX's developer injection (tools/dev/GameProcess.*, which tools/dev/vicex-inject.exe uses) against a real
// process. Starts a stand-in game (inject_target.exe) and checks that it finds it and its window, loads a DLL
// into it with the standard Windows loader and sees it in the module list. Windows only; the files must sit
// next to this test.
#include <windows.h>

#include <chrono>
#include <cstdio>
#include <string>
#include <thread>

#include "GameProcess.h"

using namespace vicex::dev;

namespace {

int g_failures = 0;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #condition); \
            ++g_failures;                                                    \
        }                                                                    \
    } while (false)

const char* kTarget = "inject_target.exe";

struct Child {
    PROCESS_INFORMATION info{};
    explicit Child(const std::filesystem::path& exe) {
        STARTUPINFOW startup{};
        startup.cb = sizeof(startup);
        std::wstring command = L"\"" + exe.wstring() + L"\"";
        if (!CreateProcessW(exe.c_str(), command.data(), nullptr, nullptr, FALSE, 0, nullptr, nullptr, &startup,
                            &info)) {
            info = {};
        }
    }
    ~Child() {
        if (info.hProcess == nullptr) return;
        TerminateProcess(info.hProcess, 0);
        WaitForSingleObject(info.hProcess, 5000);
        CloseHandle(info.hThread);
        CloseHandle(info.hProcess);
    }
    unsigned long Id() const { return info.dwProcessId; }
};

double NowMs() {
    using namespace std::chrono;
    return duration<double, std::milli>(steady_clock::now().time_since_epoch()).count();
}

template <typename Done>
bool WaitFor(Done done, double timeoutMs) {
    const double end = NowMs() + timeoutMs;
    while (NowMs() < end) {
        if (done()) return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    return done();
}

void SystemCalls(const std::filesystem::path& folder) {
    Child game(folder / kTarget);
    CHECK(game.Id() != 0);

    std::optional<GameProcess> found;
    CHECK(WaitFor([&] { return (found = FindProcess({"no_such_game.exe", "INJECT_TARGET.EXE"})).has_value(); },
                  10000));
    if (!found) return;
    CHECK(found->id == game.Id());
    CHECK(found->exe.filename() == kTarget);
    CHECK(IsRunning(found->id));
    CHECK(WaitFor([&] { return HasWindow(found->id); }, 10000));
    CHECK(HasModule(found->id, "kernel32.dll"));

    CHECK(!HasModule(found->id, "inject_payload.dll"));
    CHECK(LoadModule(found->id, folder / "inject_payload.dll") == LoadResult::Loaded);
    CHECK(HasModule(found->id, "inject_payload.dll"));
    CHECK(LoadModule(found->id, folder / "no_such_file.dll") == LoadResult::Failed);

    CHECK(HasModulePrefix(found->id, {"no_such_prefix", "INJECT_PAY"}));
    CHECK(!HasModulePrefix(found->id, {"no_such_prefix"}));
    CHECK(FindProcess({kTarget}, {"inject_payload"})->id == game.Id());

    TerminateProcess(game.info.hProcess, 0);
    WaitForSingleObject(game.info.hProcess, 5000);
    CHECK(!IsRunning(found->id));
    CHECK(!FindProcess({kTarget}).has_value());
}

void Builds() {
    CHECK(BuildByKey("vodka") != nullptr && BuildByKey("vodka")->exeNames.front() == "vodka.exe");
    CHECK(BuildByKey("larp") != nullptr && BuildByKey("darner") != nullptr);
    CHECK(BuildByKey("gta5") == nullptr);
}

}  // namespace

int main() {
    const std::filesystem::path folder = ExecutableFolder();
    SystemCalls(folder);
    Builds();
    if (g_failures == 0) {
        std::printf("All injection tests passed\n");
        return 0;
    }
    std::printf("%d check(s) failed\n", g_failures);
    return 1;
}
