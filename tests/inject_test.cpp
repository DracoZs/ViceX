// The launcher's Windows side (src/launcher/WinSystem.*) against a real
// process. Starts a stand-in game (inject_target.exe) and checks that the
// launcher finds it and its window, loads a DLL into it with the standard
// Windows loader, sees it in the module list, and recognizes an anti-cheat
// process by name. Then runs the whole Flow on a fresh stand-in, the way
// ViceX.exe does with GTA V. Windows only; the files must sit next to this test.
#include <windows.h>

#include <chrono>
#include <cstdio>
#include <string>
#include <thread>

#include "launcher/Flow.h"
#include "launcher/WinSystem.h"

using namespace vicex::launcher;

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
    WinSystem system;
    Child game(folder / kTarget);
    CHECK(game.Id() != 0);

    std::optional<GameProcess> found;
    CHECK(WaitFor([&] { return (found = system.FindProcess({"no_such_game.exe", "INJECT_TARGET.EXE"})).has_value(); },
                  10000));
    if (!found) return;
    CHECK(found->id == game.Id());
    CHECK(found->exe.filename() == kTarget);
    CHECK(system.IsRunning(found->id));
    CHECK(WaitFor([&] { return system.HasWindow(found->id); }, 10000));
    CHECK(system.HasModule(found->id, "kernel32.dll"));

    CHECK(!system.HasModule(found->id, "inject_payload.dll"));
    CHECK(system.LoadModule(found->id, folder / "inject_payload.dll") == LoadResult::Loaded);
    CHECK(system.HasModule(found->id, "inject_payload.dll"));
    CHECK(system.LoadModule(found->id, folder / "no_such_file.dll") == LoadResult::Failed);

    GameProfile watched;
    watched.antiCheatProcesses = {"no_such_anticheat.exe", kTarget};
    CHECK(system.RunningAntiCheat(watched) == kTarget);
    GameProfile clean;
    clean.antiCheatProcesses = {"no_such_anticheat.exe"};
    clean.antiCheatServices = {"ViceXNoSuchService"};
    CHECK(system.RunningAntiCheat(clean).empty());

    TerminateProcess(game.info.hProcess, 0);
    WaitForSingleObject(game.info.hProcess, 5000);
    CHECK(!system.IsRunning(found->id));
    CHECK(!system.FindProcess({kTarget}).has_value());
}

void WholeFlow(const std::filesystem::path& folder) {
    WinSystem system;
    GameProfile game;
    game.name = game.shortName = "Test game";
    game.exeNames = {kTarget};
    game.antiCheatName = "Test anti-cheat";
    game.antiCheatProcesses = {"no_such_anticheat.exe"};
    game.loaderName = "Test loader";
    game.loaderFile = "inject_loader.dll";
    game.trainerFile = "inject_payload.dll";
    Flow flow(system, game, folder);

    CHECK(flow.Update(NowMs()).stage == Stage::WaitingForGame);
    Child running(folder / kTarget);
    Status status;
    CHECK(WaitFor([&] { return (status = flow.Update(NowMs())).stage == Stage::Ready; }, 20000));
    std::printf("Flow ended at: %s\n", status.title.c_str());
    CHECK(system.HasModule(running.Id(), "inject_loader.dll"));
    CHECK(system.HasModule(running.Id(), "inject_payload.dll"));

    // With the "anti-cheat" running (here, the game itself), nothing is loaded.
    game.antiCheatProcesses = {kTarget};
    Flow refusing(system, game, folder);
    Child second(folder / kTarget);
    // Two stand-ins run now; the flow picks one of them. Either way it must refuse.
    CHECK(WaitFor([&] { return (status = refusing.Update(NowMs())).stage == Stage::AntiCheatOn; }, 20000));
}

}  // namespace

int main() {
    const std::filesystem::path folder = ExecutableFolder();
    SystemCalls(folder);
    WholeFlow(folder);
    if (g_failures == 0) {
        std::printf("All injection tests passed\n");
        return 0;
    }
    std::printf("%d check(s) failed\n", g_failures);
    return 1;
}
