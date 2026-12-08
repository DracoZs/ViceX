// Hardware watchpoints, for porting (docs/PORTING.md#watchpoints). With
// vicex\watch.txt in darner's mods folder, ViceX asks the processor to stop a
// game thread for a moment whenever it touches an address, and writes which
// code did it, with its registers and the top of its stack, to
// vicex\watch.log. That finds the code that keeps a value up to date, and
// from that code, where the game keeps what the value is made from.
//
// It uses the processor's four debug registers on every thread of the
// process, and never writes to the game's memory. It's for porting, not for
// players: nothing in the menu turns it on.
//
// watch.txt, read again whenever it changes ('#' starts a comment):
//   rva 0x74DD820 write 8      an address in the game's image
//   abs 0x9383C9CD0 access 4   any address; access means reads and writes
//   hits 20                    hits logged per watch before it's turned off
//                              (1 to 50, default 10)
// Up to four watches. The length is 1, 2, 4 or 8, and the address must be a
// multiple of it.
#pragma once

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>

#include "gta6/GameMemory.h"

namespace vicex::gta6 {

struct WatchSpec {
    bool inImage = true;  // rva: the address is from the start of the game's image
    std::uint64_t address = 0;
    bool reads = false;  // access: reads too (the processor can't watch reads alone)
    std::uint8_t length = 8;
};

struct WatchFile {
    std::vector<WatchSpec> watches;
    int hits = 10;
    std::vector<std::string> errors;  // "line 3: ...", for watch.log
};

// The pieces with no Windows code, public for the tests.
WatchFile ParseWatchFile(const std::string& text);
// Debug register 7 for watches[i] in slot i, for the slots in `enabled`.
std::uint64_t Dr7For(const std::vector<WatchSpec>& watches, unsigned enabled);

class Watcher {
public:
    // dataFolder: vicex\ (watch.txt, watch.log). image: the game's image, for
    // rva watches and to show code addresses as rvas. Starts its thread.
    Watcher(std::filesystem::path dataFolder, GameImage image, int pollMs = 1000);
    // Turns the watches off on every thread, then stops.
    ~Watcher();
    Watcher(const Watcher&) = delete;
    Watcher& operator=(const Watcher&) = delete;

    // Hits written to watch.log so far (tests).
    int Hits() const { return logged_.load(); }

private:
    void Run();

    std::filesystem::path dataFolder_;
    GameImage image_;
    int pollMs_;
    std::atomic<bool> stop_{false};
    std::atomic<int> logged_{0};
    void* handler_ = nullptr;  // the vectored exception handler
    std::thread thread_;
};

}  // namespace vicex::gta6
