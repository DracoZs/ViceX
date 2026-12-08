// The watchpoints (src/gta6/Watch.cpp).
//
//   watch_test
//
// Checks how watch.txt is read and debug register 7's bits, then a whole run
// on this process: a watch on a variable another thread keeps writing,
// watch.txt changed while it runs, and the writer still writing, unwatched,
// once the watcher is gone.
#include <windows.h>

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "gta6/Watch.h"

namespace {

int g_failures = 0;

void Check(bool ok, const char* what) {
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++g_failures;
}

using vicex::gta6::Dr7For;
using vicex::gta6::ParseWatchFile;
using vicex::gta6::WatchSpec;

alignas(8) volatile std::uint64_t g_target = 0;
alignas(8) volatile std::uint32_t g_other = 0;
std::atomic<bool> g_writing{true};

void Writer() {
    std::uint64_t i = 0;
    while (g_writing.load()) {
        ++i;
        g_target = i;
        g_other = static_cast<std::uint32_t>(i);
        std::this_thread::sleep_for(std::chrono::milliseconds(2));
    }
}

bool WaitFor(const std::function<bool()>& done, int ms) {
    for (int waited = 0; waited < ms; waited += 10) {
        if (done()) return true;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    return done();
}

std::string ReadAll(const std::filesystem::path& file) {
    std::ifstream in(file);
    std::stringstream text;
    text << in.rdbuf();
    return text.str();
}

void WriteText(const std::filesystem::path& file, const std::string& text) {
    std::ofstream out(file, std::ios::trunc);
    out << text;
}

std::string Hex(const volatile void* at) {
    char text[32];
    std::snprintf(text, sizeof(text), "0x%llx", static_cast<unsigned long long>(reinterpret_cast<std::uintptr_t>(at)));
    return text;
}

void Parsing() {
    {
        const auto f = ParseWatchFile("rva 0x74DD820 write 8\n# a comment\nABS 0x1000 Access 4  # reads too\nhits 3\n\n");
        Check(f.errors.empty(), "a good watch.txt has no errors");
        Check(f.watches.size() == 2, "two watches");
        Check(f.hits == 3, "hits 3");
        Check(f.watches.size() == 2 && f.watches[0].inImage && f.watches[0].address == 0x74DD820 && !f.watches[0].reads &&
                  f.watches[0].length == 8,
              "the rva watch");
        Check(f.watches.size() == 2 && !f.watches[1].inImage && f.watches[1].address == 0x1000 && f.watches[1].reads &&
                  f.watches[1].length == 4,
              "the abs watch, reads and writes");
    }
    {
        const auto f = ParseWatchFile(
            "rva 0x74DD821 write 8\nrva 0x10 write 3\nrva zz write 4\nrva 0x10 read 4\nfoo\nhits 99\nrva 0x10 write 4 extra\n");
        Check(f.watches.empty(), "bad lines give no watches");
        Check(f.errors.size() == 7, "one error for each bad line");
        Check(!f.errors.empty() && f.errors[0].rfind("line 1:", 0) == 0, "an error says its line");
        Check(f.hits == 10, "hits stays 10 when the hits line is bad");
    }
    {
        const auto f = ParseWatchFile("abs 0 write 1\nabs 8 write 1\nabs 16 write 1\nabs 24 write 1\nabs 32 write 1\n");
        Check(f.watches.size() == 4 && f.errors.size() == 1, "four watches at most");
    }
    std::vector<WatchSpec> w(2);
    w[0] = {false, 0x1000, false, 8};
    w[1] = {false, 0x2000, true, 4};
    Check(Dr7For(w, 1) == 0x90001, "DR7: slot 1 watches writes of 8 bytes");
    Check(Dr7For(w, 2) == 0xF00004, "DR7: slot 2 watches reads and writes of 4 bytes");
    Check(Dr7For(w, 3) == (0x90001 | 0xF00004), "DR7: both slots");
    Check(Dr7For(w, 0) == 0, "DR7: no slots, no bits");
}

void Run() {
    const auto folder = std::filesystem::temp_directory_path() / ("vicex-watch-test-" + std::to_string(GetCurrentProcessId()));
    std::error_code error;
    std::filesystem::remove_all(folder, error);
    std::filesystem::create_directories(folder);

    // This test's own exe stands in for the game's image.
    vicex::gta6::GameImage image;
    const auto base = reinterpret_cast<const std::uint8_t*>(GetModuleHandleW(nullptr));
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(base);
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(base + dos->e_lfanew);
    image.base = reinterpret_cast<std::uintptr_t>(base);
    image.size = nt->OptionalHeader.SizeOfImage;

    WriteText(folder / "watch.txt", "abs " + Hex(&g_target) + " write 8\nhits 3\n");
    std::thread writer(Writer);
    {
        vicex::gta6::Watcher watcher(folder, image, 20);
        Check(WaitFor([&] { return watcher.Hits() >= 3; }, 5000), "three hits logged");
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        Check(watcher.Hits() == 3, "then the watch turns off");
        const auto log = ReadAll(folder / "watch.log");
        Check(log.find("watching 1: " + Hex(&g_target)) != std::string::npos, "watch.log says what it watches");
        Check(log.find("watch 1 hit 3/3") != std::string::npos, "watch.log has the third hit");
        Check(log.find("stopped after") != std::string::npos && log.find("=rva ") != std::string::npos,
              "a hit shows the code that wrote, as an rva in the image");
        Check(log.find("3 hits, turned off") != std::string::npos, "watch.log says when a watch is done");

        // watch.txt changes: reads and writes of the other variable.
        WriteText(folder / "watch.txt", "abs " + Hex(&g_other) + " access 4\nhits 2\n");
        Check(WaitFor([&] { return watcher.Hits() >= 5; }, 5000), "a changed watch.txt is read again");
    }
    // The watcher is gone; the writer keeps writing with no watch on it.
    std::this_thread::sleep_for(std::chrono::milliseconds(300));
    g_writing = false;
    writer.join();
    Check(true, "writes after the watcher stopped are fine");
    std::filesystem::remove_all(folder, error);
}

}  // namespace

int main() {
    Parsing();
    Run();
    std::printf(g_failures == 0 ? "all passed\n" : "%d failed\n", g_failures);
    return g_failures == 0 ? 0 : 1;
}
