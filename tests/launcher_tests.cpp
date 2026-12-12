// Tests for the launcher's flow (src/launcher/Flow.*) against a fake system:
// waiting for the game, the settle time, refusing with anti-cheat on, loading
// the script loader and ViceX in that order, starting over when the game
// closes, and setting the script loader up from its zip. Also the zip reader
// (Zip.*) against data from Node's zlib, and the DLL check (PeFile.*).
// Runs anywhere; tests/inject_test.cpp covers the Windows side.
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "core/Version.h"
#include "launcher/Flow.h"
#include "launcher/Games.h"
#include "launcher/PeFile.h"
#include "launcher/Zip.h"
#include "test_zip.h"
#include "zip_fixtures.h"

using namespace vicex::launcher;
using namespace vicex::launcher::testing;

namespace {

int g_failures = 0;
int g_tests = 0;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #condition); \
            ++g_failures;                                                    \
        }                                                                    \
    } while (false)

class FakeSystem final : public System {
public:
    std::set<std::string> files;  // generic paths that exist
    bool gameRunning = false;
    bool gameWindow = false;
    std::string antiCheat;
    std::set<std::string> modules;  // file names loaded in the game
    std::map<std::string, LoadResult> loadResults;  // file name -> result, Loaded when absent
    std::vector<std::string> loads;  // file names, in the order they were loaded
    unsigned long gameId = 4242;

    // Files with contents, for the loader's setup: generic path -> bytes, creation time.
    std::map<std::string, std::pair<Bytes, std::int64_t>> stored;
    std::string downloads = "C:/Users/Player/Downloads";
    std::string userFolder = "C:/Users/Player";
    Bytes payload;  // the zip the launcher carries, empty when it has none
    bool saveWorks = true;
    int reads = 0;
    std::vector<std::string> marked;  // files given the download mark

    bool FileExists(const std::filesystem::path& file) override { return files.count(file.generic_string()) > 0; }
    std::optional<GameProcess> FindProcess(const std::vector<std::string>& exeNames,
                                           const std::vector<std::string>&) override {
        if (!gameRunning || exeNames.empty()) return std::nullopt;
        return GameProcess{gameId, std::filesystem::path("C:/Games/GTAV") / exeNames.front()};
    }
    bool IsRunning(unsigned long id) override { return gameRunning && id == gameId; }
    bool HasWindow(unsigned long) override { return gameWindow; }
    std::string RunningAntiCheat(const GameProfile&) override { return antiCheat; }
    bool HasModule(unsigned long, const std::string& name) override { return modules.count(name) > 0; }
    bool HasModulePrefix(unsigned long, const std::vector<std::string>& prefixes) override {
        for (const std::string& prefix : prefixes) {
            for (const std::string& name : modules) {
                if (name.size() < prefix.size()) continue;
                bool match = true;
                for (std::size_t i = 0; i < prefix.size(); ++i) {
                    if (std::tolower(static_cast<unsigned char>(name[i])) !=
                        std::tolower(static_cast<unsigned char>(prefix[i]))) {
                        match = false;
                        break;
                    }
                }
                if (match) return true;
            }
        }
        return false;
    }
    LoadResult LoadModule(unsigned long, const std::filesystem::path& file) override {
        const std::string name = file.filename().generic_string();
        loads.push_back(file.generic_string());
        const auto result = loadResults.count(name) ? loadResults[name] : LoadResult::Loaded;
        if (result == LoadResult::Loaded) modules.insert(name);
        return result;
    }

    std::filesystem::path DownloadsFolder() override { return downloads; }
    std::filesystem::path UserFolder() override { return userFolder; }
    bool LoadPayload(Bytes& zip) override {
        if (payload.empty()) return false;
        zip = payload;
        return true;
    }
    std::vector<FileEntry> ListFiles(const std::filesystem::path& folder) override {
        std::vector<FileEntry> list;
        for (const auto& [path, file] : stored) {
            if (std::filesystem::path(path).parent_path().generic_string() != folder.generic_string()) continue;
            list.push_back({path, file.first.size(), file.second});
        }
        return list;
    }
    bool LoadBytes(const std::filesystem::path& file, Bytes& bytes) override {
        ++reads;
        const auto found = stored.find(file.generic_string());
        if (found == stored.end()) return false;
        bytes = found->second.first;
        return true;
    }
    bool SaveBytes(const std::filesystem::path& file, const Bytes& bytes) override {
        if (!saveWorks) return false;
        stored[file.generic_string()] = {bytes, 0};
        files.insert(file.generic_string());
        return true;
    }
    void CopyDownloadMark(const std::filesystem::path&, const std::filesystem::path& to) override {
        marked.push_back(to.generic_string());
    }

    void AddFile(const std::string& path, Bytes bytes, std::int64_t createdMs) {
        stored[path] = {std::move(bytes), createdMs};
    }

    // Quits the game: it loses its window and everything loaded into it.
    void CloseGame() {
        gameRunning = gameWindow = false;
        modules.clear();
    }
};

const std::filesystem::path kFolder = "D:/Mods/ViceX";

// --- Test data: the text and bytes tools/zip-fixtures.mjs compressed. ---

Bytes ToBytes(const std::string& text) { return Bytes(text.begin(), text.end()); }

Bytes FixtureText() {
    std::string text;
    for (int i = 0; i < 300; ++i) {
        text += "row " + std::to_string(i) + ": value " + std::to_string((i * i) % 97) + " ViceX\n";
    }
    return ToBytes(text);
}

Bytes FixtureNoise(std::size_t count) {
    Bytes bytes(count);
    std::uint32_t x = 1;
    for (auto& byte : bytes) {
        x = x * 1103515245u + 12345u;
        byte = static_cast<std::uint8_t>((x >> 16) & 0xFFu);
    }
    return bytes;
}

template <std::size_t N>
Bytes FromArray(const std::uint8_t (&data)[N]) {
    return Bytes(data, data + N);
}

// The smallest 64-bit Windows DLL file the check accepts: headers, and one
// section holding an export directory with `exports`.
Bytes FakeDll(const std::vector<std::string>& exports, std::uint32_t machine = 0x8664, std::uint32_t flags = 0x2022) {
    constexpr std::uint32_t kSectionRva = 0x1000;
    constexpr std::size_t kSectionFile = 0x200;
    std::size_t sectionSize = 40 + 4 * exports.size();
    for (const auto& name : exports) sectionSize += name.size() + 1;
    Bytes dll(kSectionFile + sectionSize);
    dll[0] = 'M';
    dll[1] = 'Z';
    Put32(dll, 0x3C, 0x40);
    Put32(dll, 0x40, 0x00004550u);           // PE
    Put16(dll, 0x44, machine);
    Put16(dll, 0x46, 1);                     // one section
    Put16(dll, 0x54, 240);                   // PE32+ optional header size
    Put16(dll, 0x56, flags);
    Put16(dll, 0x58, 0x20B);                 // PE32+
    Put32(dll, 0x58 + 108, 16);              // data directories
    Put32(dll, 0x58 + 112, kSectionRva);     // exports
    Put32(dll, 0x58 + 116, static_cast<std::uint32_t>(sectionSize));
    const std::size_t section = 0x58 + 240;
    std::memcpy(&dll[section], ".edata", 6);
    Put32(dll, section + 8, static_cast<std::uint32_t>(sectionSize));
    Put32(dll, section + 12, kSectionRva);
    Put32(dll, section + 16, static_cast<std::uint32_t>(sectionSize));
    Put32(dll, section + 20, static_cast<std::uint32_t>(kSectionFile));
    // Export directory: the name count and where the list of names is.
    Put32(dll, kSectionFile + 24, static_cast<std::uint32_t>(exports.size()));
    Put32(dll, kSectionFile + 32, kSectionRva + 40);
    std::size_t text = 40 + 4 * exports.size();
    for (std::size_t i = 0; i < exports.size(); ++i) {
        Put32(dll, kSectionFile + 40 + 4 * i, static_cast<std::uint32_t>(kSectionRva + text));
        std::memcpy(&dll[kSectionFile + text], exports[i].data(), exports[i].size());
        text += exports[i].size() + 1;
    }
    return dll;
}

// A Script Hook V zip like its author's: the DLL in a bin folder, with a readme.
Bytes LoaderZip(const Bytes& dll) {
    return StoredZip({{"bin/ScriptHookV.dll", dll}, {"readme.txt", ToBytes("Script Hook V")}});
}

struct Fixture {
    FakeSystem system;
    Flow flow{system, GtaV(), kFolder};
    double now = 0.0;

    Fixture() {
        system.files = {"D:/Mods/ViceX/ViceX.asi", "D:/Mods/ViceX/ScriptHookV.dll"};
    }
    Status Tick(double ms = 500.0) {
        now += ms;
        return flow.Update(now);
    }
    // Opens the game and lets it settle past the wait before loading.
    Status OpenGame() {
        system.gameRunning = true;
        system.gameWindow = true;
        Tick();
        return Tick(Flow::kSettleMs);
    }
};

void WaitsForTheGame() {
    Fixture f;
    const Status status = f.Tick();
    CHECK(status.stage == Stage::WaitingForGame);
    CHECK(status.title == "Open GTA V");
    CHECK(status.steps[0].state == StepState::Done);
    CHECK(status.steps[1].state == StepState::Active);
    CHECK(status.steps[2].state == StepState::Waiting);
    CHECK(f.system.loads.empty());
}

void NeedsViceXNextToIt() {
    Fixture f;
    f.system.files.erase("D:/Mods/ViceX/ViceX.asi");
    f.system.gameRunning = f.system.gameWindow = true;
    Status status = f.Tick();
    CHECK(status.stage == Stage::MissingFiles);
    CHECK(status.steps[0].state == StepState::Problem);
    status = f.Tick(Flow::kSettleMs);
    CHECK(status.stage == Stage::MissingFiles);
    CHECK(f.system.loads.empty());

    f.system.files.insert("D:/Mods/ViceX/ViceX.asi");  // the player fixes it
    f.Tick();
    status = f.Tick(Flow::kSettleMs);
    CHECK(status.stage == Stage::Ready);
}

void WaitsForTheWindowToSettle() {
    Fixture f;
    f.system.gameRunning = true;
    CHECK(f.Tick().stage == Stage::GameStarting);  // process, no window yet
    f.system.gameWindow = true;
    CHECK(f.Tick().stage == Stage::GameStarting);  // window just opened
    CHECK(f.Tick(Flow::kSettleMs - 400.0).stage == Stage::GameStarting);  // 2.6 s in
    CHECK(f.system.loads.empty());
    CHECK(f.Tick().stage == Stage::Ready);
}

void LoadsTheLoaderThenViceX() {
    Fixture f;
    const Status status = f.OpenGame();
    CHECK(status.stage == Stage::Ready);
    CHECK(status.title == "ViceX is ready");
    CHECK(status.steps[2].state == StepState::Done);
    CHECK(f.system.loads.size() == 2);
    CHECK(f.system.loads[0] == "D:/Mods/ViceX/ScriptHookV.dll");
    CHECK(f.system.loads[1] == "D:/Mods/ViceX/ViceX.asi");

    // Nothing more happens while the game runs.
    f.Tick();
    f.Tick();
    CHECK(f.system.loads.size() == 2);
}

void UsesTheGamesOwnLoader() {
    // Script Hook V already loaded from the game's folder: only ViceX is loaded.
    Fixture f;
    f.system.modules.insert("ScriptHookV.dll");
    CHECK(f.OpenGame().stage == Stage::Ready);
    CHECK(f.system.loads.size() == 1 && f.system.loads[0] == "D:/Mods/ViceX/ViceX.asi");

    // In the game's folder but not loaded (no ASI loader there): loaded from there.
    Fixture g;
    g.system.files = {"D:/Mods/ViceX/ViceX.asi", "C:/Games/GTAV/ScriptHookV.dll"};
    CHECK(g.OpenGame().stage == Stage::Ready);
    CHECK(g.system.loads.size() == 2 && g.system.loads[0] == "C:/Games/GTAV/ScriptHookV.dll");
}

void ExplainsAMissingLoader() {
    Fixture f;
    f.system.files = {"D:/Mods/ViceX/ViceX.asi"};
    Status status = f.OpenGame();
    CHECK(status.stage == Stage::NoLoader);
    CHECK(status.title == "Script Hook V is missing");
    CHECK(status.detail.find("Set it up for me") != std::string::npos);
    CHECK(status.steps[2].state == StepState::Problem);
    status = f.Tick();
    CHECK(status.stage == Stage::NoLoader);
    CHECK(f.system.loads.empty());
    CHECK(f.system.reads == 0);  // nothing looked at until the player chooses
}

// The player puts ScriptHookV.dll next to ViceX.exe while the game runs: the
// launcher notices, and loads everything on the game's next start.
void TakesTheLoaderByHand() {
    Fixture f;
    f.system.files = {"D:/Mods/ViceX/ViceX.asi"};
    CHECK(f.OpenGame().stage == Stage::NoLoader);
    f.flow.SetUpLoader(LoaderSetup::ByHand);
    Status status = f.Tick();
    CHECK(status.stage == Stage::LoaderByHand);
    CHECK(status.steps[2].state == StepState::Active);

    f.system.files.insert("D:/Mods/ViceX/ScriptHookV.dll");
    status = f.Tick();
    CHECK(status.stage == Stage::LoaderInstalled);
    CHECK(status.detail.find("Close the game and open it again") == 0);
    f.Tick();
    CHECK(f.system.loads.empty());  // not into the game that's already running

    f.system.CloseGame();
    CHECK(f.Tick().stage == Stage::WaitingForGame);
    CHECK(f.OpenGame().stage == Stage::Ready);
    CHECK(f.system.loads.size() == 2 && f.system.loads[0] == "D:/Mods/ViceX/ScriptHookV.dll");
}

void SetsUpTheLoaderFromDownloads() {
    Fixture f;
    f.system.files = {"D:/Mods/ViceX/ViceX.asi"};
    const Bytes dll = FakeDll(GtaV().loaderExports);
    // Already in Downloads before the choice: an old version, and the SDK.
    f.system.AddFile("C:/Users/Player/Downloads/ScriptHookV_1.0.3337.0.zip", LoaderZip(dll), 1000);
    f.system.AddFile("C:/Users/Player/Downloads/ScriptHookV_SDK_1.0.617.1a.zip", LoaderZip(dll), 90000);
    f.system.AddFile("C:/Users/Player/Downloads/holiday.zip", LoaderZip(dll), 90000);
    CHECK(f.OpenGame().stage == Stage::NoLoader);

    f.flow.SetUpLoader(LoaderSetup::ForMe, 50000);
    Status status = f.Tick();
    CHECK(status.stage == Stage::LoaderDownload);
    CHECK(status.title == "Waiting for Script Hook V");
    CHECK(status.steps[2].state == StepState::Active);
    CHECK(f.system.reads == 0);  // none of those three is opened

    // The player clicks Download; the browser saves the zip.
    f.system.AddFile("C:/Users/Player/Downloads/ScriptHookV_3889.0_1158.13.zip", LoaderZip(dll), 60000);
    status = f.Tick();
    CHECK(status.stage == Stage::LoaderInstalled);
    CHECK(status.title == "Script Hook V is set up");
    CHECK(f.system.stored.count("D:/Mods/ViceX/ScriptHookV.dll") == 1);
    CHECK(f.system.stored["D:/Mods/ViceX/ScriptHookV.dll"].first == dll);
    CHECK(f.system.marked.size() == 1 && f.system.marked[0] == "D:/Mods/ViceX/ScriptHookV.dll");
    CHECK(f.system.loads.empty());

    f.system.CloseGame();
    f.Tick();
    CHECK(f.OpenGame().stage == Stage::Ready);
    CHECK(f.system.loads.size() == 2);
}

void ExplainsZipsThatDontWork() {
    Fixture f;
    f.system.files = {"D:/Mods/ViceX/ViceX.asi"};
    f.OpenGame();
    f.flow.SetUpLoader(LoaderSetup::ForMe, 50000);

    f.system.AddFile("C:/Users/Player/Downloads/ScriptHookV_a.zip", StoredZip({{"readme.txt", ToBytes("hi")}}), 60000);
    Status status = f.Tick();
    CHECK(status.stage == Stage::LoaderDownload);
    CHECK(status.detail.find("ScriptHookV_a.zip has no ScriptHookV.dll in it.") == 0);
    CHECK(status.steps[2].state == StepState::Problem);
    const int reads = f.system.reads;
    f.Tick();
    f.Tick();
    CHECK(f.system.reads == reads);  // a zip that didn't work isn't read again

    std::vector<std::string> fewer = GtaV().loaderExports;
    fewer.pop_back();  // no nativeCall
    f.system.AddFile("C:/Users/Player/Downloads/ScriptHookV_b.zip", LoaderZip(FakeDll(fewer)), 61000);
    status = f.Tick();
    CHECK(status.detail.find("lacks nativeCall, which ViceX needs") != std::string::npos);

    f.system.AddFile("C:/Users/Player/Downloads/ScriptHookV_c.zip", LoaderZip(FakeDll({"a"}, 0x14C)), 62000);
    status = f.Tick();
    CHECK(status.detail.find("isn't a 64-bit Windows DLL") != std::string::npos);

    f.system.AddFile("C:/Users/Player/Downloads/ScriptHookV_d.zip", ToBytes("<html>not a zip</html>"), 63000);
    status = f.Tick();
    CHECK(status.detail.find("ScriptHookV_d.zip isn't a complete zip file.") == 0);
    CHECK(f.system.stored.count("D:/Mods/ViceX/ScriptHookV.dll") == 0);

    f.system.AddFile("C:/Users/Player/Downloads/ScriptHookV_e.zip", LoaderZip(FakeDll(GtaV().loaderExports)), 64000);
    CHECK(f.Tick().stage == Stage::LoaderInstalled);
}

void UsesAZipThePlayerPicks() {
    // An old zip, which the launcher wouldn't use by itself, picked by the player.
    Fixture f;
    f.system.files = {"D:/Mods/ViceX/ViceX.asi"};
    f.system.AddFile("E:/Saved/ScriptHookV_old.zip", LoaderZip(FakeDll(GtaV().loaderExports)), 1000);
    f.OpenGame();
    f.flow.SetUpLoader(LoaderSetup::ForMe, 50000);
    f.flow.UseLoaderZip("E:/Saved/ScriptHookV_old.zip");
    CHECK(f.Tick().stage == Stage::LoaderInstalled);

    // A zip next to ViceX.exe counts whenever it was made.
    Fixture g;
    g.system.files = {"D:/Mods/ViceX/ViceX.asi"};
    g.system.AddFile("D:/Mods/ViceX/ScriptHookV_3889.0_1158.13.zip", LoaderZip(FakeDll(GtaV().loaderExports)), 5);
    g.OpenGame();
    g.flow.SetUpLoader(LoaderSetup::ForMe, 50000);
    CHECK(g.Tick().stage == Stage::LoaderInstalled);
}

void ExplainsAFolderItCantSaveIn() {
    Fixture f;
    f.system.files = {"D:/Mods/ViceX/ViceX.asi"};
    f.system.saveWorks = false;
    f.OpenGame();
    f.flow.SetUpLoader(LoaderSetup::ForMe, 50000);
    f.system.AddFile("C:/Users/Player/Downloads/ScriptHookV_x.zip", LoaderZip(FakeDll(GtaV().loaderExports)), 60000);
    const Status status = f.Tick();
    CHECK(status.stage == Stage::LoaderDownload);
    CHECK(status.detail.find("couldn't save ScriptHookV.dll next to ViceX.exe") != std::string::npos);
}

void SetsUpWhileTheGameIsClosed() {
    // The player closes the game before the download finishes: the zip is
    // still set up, and the next start loads everything straight away.
    Fixture f;
    f.system.files = {"D:/Mods/ViceX/ViceX.asi"};
    f.OpenGame();
    f.flow.SetUpLoader(LoaderSetup::ForMe, 50000);
    f.Tick();
    f.system.CloseGame();
    CHECK(f.Tick().stage == Stage::WaitingForGame);
    f.system.AddFile("C:/Users/Player/Downloads/ScriptHookV_x.zip", LoaderZip(FakeDll(GtaV().loaderExports)), 60000);
    CHECK(f.Tick().stage == Stage::WaitingForGame);
    CHECK(f.system.stored.count("D:/Mods/ViceX/ScriptHookV.dll") == 1);
    CHECK(f.OpenGame().stage == Stage::Ready);
}

void InflatesEveryBlockType() {
    Bytes out;
    const std::string hello = "hello hello hello ViceX";
    CHECK(Inflate(kFixedDeflate, sizeof(kFixedDeflate), hello.size(), out) && out == ToBytes(hello));
    CHECK(Inflate(kDynamicDeflate, sizeof(kDynamicDeflate), FixtureText().size(), out) && out == FixtureText());
    CHECK(Inflate(kStoredDeflate, sizeof(kStoredDeflate), 300, out) && out == FixtureNoise(300));

    // Wrong size, cut short, or damaged: refused.
    CHECK(!Inflate(kDynamicDeflate, sizeof(kDynamicDeflate), FixtureText().size() - 1, out));
    CHECK(!Inflate(kDynamicDeflate, sizeof(kDynamicDeflate) / 2, FixtureText().size(), out));
    Bytes damaged = FromArray(kStoredDeflate);
    damaged[2] ^= 0xFF;  // the stored length no longer matches its check
    CHECK(!Inflate(damaged.data(), damaged.size(), 300, out));
    CHECK(!Inflate(nullptr, 0, 0, out));
}

void ReadsZips() {
    const Bytes zip = FromArray(kFixtureZip);
    Bytes out;
    CHECK(ExtractFromZip(zip, "ScriptHookV.dll", out) == ZipResult::Found);  // any case, in a folder
    CHECK(out == FixtureText());
    CHECK(ExtractFromZip(zip, "readme.txt", out) == ZipResult::Found && out == ToBytes("hello hello hello ViceX"));
    CHECK(ExtractFromZip(zip, "dinput8.dll", out) == ZipResult::NotInZip);
    CHECK(ExtractFromZip(ToBytes("<html></html>"), "ScriptHookV.dll", out) == ZipResult::NotAZip);
    CHECK(ExtractFromZip({}, "ScriptHookV.dll", out) == ZipResult::NotAZip);

    // A byte changed in the packed DLL: the CRC-32 or the deflate data catches it.
    Bytes damaged = zip;
    damaged[30 + 10 + 23 + 30 + 24 + 100] ^= 0x10;
    CHECK(ExtractFromZip(damaged, "ScriptHookV.dll", out) == ZipResult::Damaged);

    // Cut short: the directory at the end is gone.
    const Bytes cut(zip.begin(), zip.begin() + static_cast<std::ptrdiff_t>(zip.size() / 2));
    CHECK(ExtractFromZip(cut, "ScriptHookV.dll", out) == ZipResult::NotAZip);

    const Bytes stored = StoredZip({{"x/ScriptHookV.dll", FixtureNoise(64)}});
    CHECK(ExtractFromZip(stored, "scripthookv.dll", out) == ZipResult::Found && out == FixtureNoise(64));
    const Bytes locked = StoredZip({{"ScriptHookV.dll", FixtureNoise(64)}}, 1);  // encrypted
    CHECK(ExtractFromZip(locked, "ScriptHookV.dll", out) == ZipResult::Unsupported);
}

void ChecksDlls() {
    const std::vector<std::string> needed = GtaV().loaderExports;
    CHECK(needed.size() == 10);
    std::string missing;
    std::vector<std::string> more = needed;
    more.emplace_back("?extra@@YAXXZ");
    CHECK(CheckDll64(FakeDll(more), needed, missing) == DllCheck::Ok && missing.empty());

    std::vector<std::string> fewer = needed;
    fewer.erase(fewer.begin() + 4);
    CHECK(CheckDll64(FakeDll(fewer), needed, missing) == DllCheck::Missing);
    CHECK(missing == needed[4]);
    CHECK(CheckDll64(FakeDll({}), needed, missing) == DllCheck::Missing);

    CHECK(CheckDll64(FakeDll(needed, 0x14C), needed, missing) == DllCheck::NotDll64);  // 32-bit
    CHECK(CheckDll64(FakeDll(needed, 0x8664, 0x0022), needed, missing) == DllCheck::NotDll64);  // a program
    Bytes cut = FakeDll(needed);
    cut.resize(0x150);
    CHECK(CheckDll64(cut, needed, missing) == DllCheck::NotDll64);
    CHECK(CheckDll64(ToBytes("MZ"), needed, missing) == DllCheck::NotDll64);
    CHECK(CheckDll64(FixtureText(), needed, missing) == DllCheck::NotDll64);
}

void RefusesWithAntiCheatOn() {
    Fixture f;
    f.system.antiCheat = "BEService service";
    Status status = f.OpenGame();
    CHECK(status.stage == Stage::AntiCheatOn);
    CHECK(status.title == "BattlEye is on");
    CHECK(status.detail.find("BEService service") != std::string::npos);
    CHECK(status.detail.find("won't try to get around it") != std::string::npos);
    CHECK(status.steps[1].state == StepState::Problem);
    CHECK(f.system.loads.empty());

    // It doesn't keep trying while that game runs, even if the anti-cheat goes away.
    f.system.antiCheat.clear();
    status = f.Tick();
    CHECK(status.stage == Stage::AntiCheatOn);
    CHECK(f.system.loads.empty());

    // Restarted with the anti-cheat off: it loads.
    f.system.CloseGame();
    status = f.Tick();
    CHECK(status.stage == Stage::WaitingForGame);
    CHECK(status.detail.find("The game closed.") == 0);
    CHECK(f.OpenGame().stage == Stage::Ready);
}

void DoesntLoadViceXTwice() {
    Fixture f;
    f.system.modules = {"ScriptHookV.dll", "ViceX.asi"};  // installed in the game's folder
    const Status status = f.OpenGame();
    CHECK(status.stage == Stage::AlreadyLoaded);
    CHECK(f.system.loads.empty());
}

void ReportsFailuresOnce() {
    Fixture f;
    f.system.loadResults["ViceX.asi"] = LoadResult::Failed;
    Status status = f.OpenGame();
    CHECK(status.stage == Stage::Failed);
    CHECK(status.detail.find("ViceX didn't load") != std::string::npos);
    const std::size_t attempts = f.system.loads.size();
    f.Tick();
    f.Tick();
    CHECK(f.system.loads.size() == attempts);  // no retry loop

    Fixture g;
    g.system.loadResults["ScriptHookV.dll"] = LoadResult::AccessDenied;
    status = g.OpenGame();
    CHECK(status.stage == Stage::Failed);
    CHECK(status.detail.find("as administrator") != std::string::npos);
    CHECK(g.system.loads.size() == 1);  // ViceX isn't tried without its loader
}

void StartsOverWhenTheGameCloses() {
    Fixture f;
    CHECK(f.OpenGame().stage == Stage::Ready);
    f.system.CloseGame();
    CHECK(f.Tick().stage == Stage::WaitingForGame);
    CHECK(f.OpenGame().stage == Stage::Ready);
    CHECK(f.system.loads.size() == 4);  // loaded again into the new game
}

// --- GTA VI through darner ---

// The mod the launcher carries: the loader, the trainer, a menu image, the
// terms — plus the player's own files it must never overwrite.
Bytes LauncherPayload() {
    return StoredZip({
        {"vicex.dll", ToBytes("the loader")},
        {"vicex/vicex_core.dll", ToBytes("the trainer")},
        {"vicex/menu-header.png", ToBytes("png")},
        {"vicex/TERMS.txt", ToBytes("terms")},
        {"vicex/settings.ini", ToBytes("defaults")},
        {"vicex/vicex.log", ToBytes("old log")},
    });
}

constexpr const char* kMods = "C:/Users/Player/vicex";

struct DarnerFixture {
    FakeSystem system;
    Flow flow{system, GtaVI(), kFolder};
    double now = 0.0;

    DarnerFixture() { system.payload = LauncherPayload(); }
    Status Tick(double ms = 500.0) {
        now += ms;
        return flow.Update(now);
    }
    // darner.exe is running the game: window up, image mapped.
    void OpenGame() {
        system.gameRunning = system.gameWindow = true;
        system.modules.insert("darner-image-test.dll");
    }
};

void GtaVIProfile() {
    const GameProfile game = GtaVI();
    CHECK(game.exeNames.size() == 3 && game.exeNames[0] == "darner.exe" && game.exeNames[1] == "larp.exe" &&
          game.exeNames[2] == "vodka.exe");
    CHECK(game.modulePrefixes.size() == 2 && game.modulePrefixes[0] == "darner-image-" &&
          game.modulePrefixes[1] == "larp-image-");
    CHECK(game.trainerFile == "vicex.dll");
    CHECK(game.bundledPayload);
    CHECK(game.payloadDir == "vicex");
    CHECK(game.loaderFile.empty());
    CHECK(game.antiCheatProcesses.empty() && game.antiCheatServices.empty());
}

void UnpacksTheBundledMod() {
    DarnerFixture f;
    // The player's own files are already in the mods folder.
    f.system.stored[std::string(kMods) + "/vicex/settings.ini"] = {ToBytes("mine"), 0};
    f.system.stored[std::string(kMods) + "/vicex/vicex.log"] = {ToBytes("my log"), 0};

    const Status status = f.Tick();
    CHECK(status.stage == Stage::WaitingForGame);
    CHECK(status.title == "Open GTA VI");
    CHECK(status.steps[0].state == StepState::Done);
    // Everything the launcher carries lands in darner's mods folder.
    CHECK(f.system.stored.count(std::string(kMods) + "/vicex.dll") == 1);
    CHECK(f.system.stored.count(std::string(kMods) + "/vicex/vicex_core.dll") == 1);
    CHECK(f.system.stored.count(std::string(kMods) + "/vicex/menu-header.png") == 1);
    CHECK(f.system.stored.count(std::string(kMods) + "/vicex/TERMS.txt") == 1);
    // ...but the player's settings and log were left alone.
    CHECK(f.system.stored[std::string(kMods) + "/vicex/settings.ini"].first == ToBytes("mine"));
    CHECK(f.system.stored[std::string(kMods) + "/vicex/vicex.log"].first == ToBytes("my log"));
}

void WaitsForTheGameInsideDarner() {
    DarnerFixture f;
    f.system.gameRunning = true;  // darner.exe is up, but the game isn't in it yet
    CHECK(f.Tick().stage == Stage::GameStarting);
    CHECK(f.system.loads.empty());
    f.system.gameWindow = true;
    f.Tick(Flow::kSettleMs);
    CHECK(f.system.loads.empty());  // still no darner-image module

    f.system.modules.insert("darner-image-test.dll");
    CHECK(f.Tick().stage == Stage::GameStarting);  // the settle starts now
    const Status status = f.Tick(Flow::kSettleMs);
    CHECK(status.stage == Stage::Ready);
    CHECK(status.title == "ViceX is ready");
    CHECK(status.detail.find("vicex\\vicex\\vicex.log") != std::string::npos);
    CHECK(f.system.loads.size() == 1);
    CHECK(f.system.loads[0] == std::string(kMods) + "/vicex.dll");
}

void WaitsForTheGameInsideLarp() {
    DarnerFixture f;
    f.system.gameRunning = f.system.gameWindow = true;
    CHECK(f.Tick().stage == Stage::GameStarting);
    f.system.modules.insert("larp-image-test.dll");
    CHECK(f.Tick().stage == Stage::GameStarting);  // the settle starts now
    const Status status = f.Tick(Flow::kSettleMs);
    CHECK(status.stage == Stage::Ready);
    CHECK(f.system.loads.size() == 1);
    CHECK(f.system.loads[0] == std::string(kMods) + "/vicex.dll");
}

void LoadsOnceWhenDarnerAlreadyHasIt() {
    DarnerFixture f;
    f.OpenGame();
    f.system.modules.insert("vicex.dll");  // darner or an earlier run loaded it
    f.system.payload = {};                  // even with nothing inside ViceX.exe
    CHECK(f.Tick().stage == Stage::GameStarting);
    const Status status = f.Tick(Flow::kSettleMs);
    CHECK(status.stage == Stage::AlreadyLoaded);
    CHECK(f.system.loads.empty());
}

void ReportsPayloadFailure() {
    DarnerFixture f;
    f.system.payload = ToBytes("this is not a zip");
    Status status = f.Tick();
    CHECK(status.stage == Stage::PayloadFailed);
    CHECK(status.title == "ViceX couldn't set itself up");
    CHECK(status.detail.find("damaged") != std::string::npos);
    CHECK(status.steps[0].state == StepState::Problem);
    // Trying again hits the same wall...
    f.flow.RetryPayload();
    status = f.Tick();
    CHECK(status.stage == Stage::PayloadFailed);
    // ...until the payload inside is good.
    f.system.payload = LauncherPayload();
    f.flow.RetryPayload();
    CHECK(f.Tick().stage == Stage::WaitingForGame);
}

void ReportsMissingPayload() {
    DarnerFixture f;
    f.system.payload = {};  // a build without the mod inside
    const Status status = f.Tick();
    CHECK(status.stage == Stage::PayloadFailed);
    CHECK(status.detail.find("doesn't carry") != std::string::npos);
}

void ReadsEveryFile() {
    const Bytes zip = StoredZip({
        {"vicex.dll", ToBytes("loader")},
        {"vicex/vicex_core.dll", ToBytes("core")},
        {"vicex/menu-header.png", ToBytes("png")},
        {"dir/", ToBytes("")},  // a folder entry: skipped
    });
    std::vector<ZipEntry> files;
    CHECK(ExtractZipAll(zip, files) == ZipAllResult::Ok);
    CHECK(files.size() == 3);
    CHECK(files[0].path == "vicex.dll" && files[0].data == ToBytes("loader"));
    CHECK(files[1].path == "vicex/vicex_core.dll" && files[1].data == ToBytes("core"));
    CHECK(files[2].path == "vicex/menu-header.png");

    // Unsafe names are refused, backslashes become '/'.
    CHECK(ExtractZipAll(StoredZip({{"../evil.dll", ToBytes("x")}}), files) == ZipAllResult::BadPath);
    CHECK(ExtractZipAll(StoredZip({{"/abs.dll", ToBytes("x")}}), files) == ZipAllResult::BadPath);
    CHECK(ExtractZipAll(StoredZip({{"C:/evil.dll", ToBytes("x")}}), files) == ZipAllResult::BadPath);
    CHECK(ExtractZipAll(StoredZip({{"a//b.dll", ToBytes("x")}}), files) == ZipAllResult::BadPath);
    CHECK(ExtractZipAll(StoredZip({{"a\\b.dll", ToBytes("x")}}), files) == ZipAllResult::Ok);
    CHECK(files.size() == 1 && files[0].path == "a/b.dll");

    CHECK(ExtractZipAll(ToBytes("not a zip"), files) == ZipAllResult::NotAZip);
}

void GtaVProfile() {
    const GameProfile game = GtaV();
    CHECK(game.exeNames.size() == 2);
    CHECK(game.loaderFile == "ScriptHookV.dll");
    CHECK(game.loaderPage.rfind("https://", 0) == 0);
    CHECK(game.loaderExports.size() == 10);
    CHECK(game.trainerFile == "ViceX.asi");
    CHECK(!game.antiCheatProcesses.empty() && !game.antiCheatServices.empty());
}

void VersionNumbersMatch() {
    const std::string numbers = std::to_string(VICEX_VERSION_MAJOR) + "." + std::to_string(VICEX_VERSION_MINOR) +
                                "." + std::to_string(VICEX_VERSION_PATCH) + VICEX_VERSION_LABEL;
    CHECK(numbers == vicex::kVersion);
}

void Run(void (*test)()) {
    ++g_tests;
    test();
}

}  // namespace

int main() {
    Run(WaitsForTheGame);
    Run(NeedsViceXNextToIt);
    Run(WaitsForTheWindowToSettle);
    Run(LoadsTheLoaderThenViceX);
    Run(UsesTheGamesOwnLoader);
    Run(ExplainsAMissingLoader);
    Run(TakesTheLoaderByHand);
    Run(SetsUpTheLoaderFromDownloads);
    Run(ExplainsZipsThatDontWork);
    Run(UsesAZipThePlayerPicks);
    Run(ExplainsAFolderItCantSaveIn);
    Run(SetsUpWhileTheGameIsClosed);
    Run(InflatesEveryBlockType);
    Run(ReadsZips);
    Run(ChecksDlls);
    Run(RefusesWithAntiCheatOn);
    Run(DoesntLoadViceXTwice);
    Run(ReportsFailuresOnce);
    Run(StartsOverWhenTheGameCloses);
    Run(GtaVProfile);
    Run(GtaVIProfile);
    Run(UnpacksTheBundledMod);
    Run(WaitsForTheGameInsideDarner);
    Run(WaitsForTheGameInsideLarp);
    Run(LoadsOnceWhenDarnerAlreadyHasIt);
    Run(ReportsPayloadFailure);
    Run(ReportsMissingPayload);
    Run(ReadsEveryFile);
    Run(VersionNumbersMatch);
    if (g_failures == 0) {
        std::printf("All launcher tests passed (%d groups)\n", g_tests);
        return 0;
    }
    std::printf("%d check(s) failed\n", g_failures);
    return 1;
}
