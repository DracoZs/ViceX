// A read-only probe that records how GTA VI's memory changes while the game
// runs, to find what the trainer's options need (docs/PORTING.md). It's for
// porting, not for players: it runs only when vicex\probe.on exists, starts
// when F10 is pressed with the game in front, and never writes to the game.
//
// The first probe looks for the clock. It takes three looks at the game's
// writable data a few seconds apart and keeps the places that changed like a
// clock could: small whole numbers (minutes, seconds) and values that rise at
// a steady rate. Then it records those places, and what's around them, for a
// few minutes, saves the recording in vicex\probe\ (tools/probe-clock.mjs
// reads it) and writes its best guesses to vicex.log.
#pragma once

#include <atomic>
#include <cstdint>
#include <filesystem>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace vicex::gta6 {

struct ProbeTiming {
    int selectGapMs = 6000;                       // between the three looks that pick what to record
    int sampleMs = 250;                           // how often the recording looks
    int recordMs = 180000;                        // how long it records
    bool waitForKey = true;                       // false: start once the game is found (tests)
    std::uint32_t minImageBytes = 64u << 20;      // the game's image is bigger than any other module
};

class Probe {
public:
    enum Kind : std::uint8_t { kSmallInt = 1, kRisingFloat = 2, kRisingInt = 3, kRisingDouble = 4 };
    struct Candidate {
        std::uint32_t rva;
        Kind kind;
    };

    // dataFolder: vicex\ in darner's mods folder. Starts the probe's thread.
    explicit Probe(std::filesystem::path dataFolder, ProbeTiming timing = {});
    ~Probe();  // stops the probe and waits for it
    Probe(const Probe&) = delete;
    Probe& operator=(const Probe&) = delete;

    // A line to show over the game while there's something to say, else empty.
    std::string Status() const;
    // True once a recording has been saved or the probe gave up (tests).
    bool Finished() const { return finished_.load(); }

    // The pieces with no Windows code, public for the tests.
    //
    // The same words in three looks a gap apart (a, b, c), starting at rva:
    // the places worth recording, appended to out.
    static void Select(const std::uint32_t* a, const std::uint32_t* b, const std::uint32_t* c, std::size_t words,
                       std::uint32_t rva, std::vector<Candidate>& out);
    // Whether a small number went up by one, wrapping at `wrap` (59 -> 0).
    static bool StepsByOne(std::uint32_t from, std::uint32_t to, std::uint32_t wrap);

private:
    struct Image;  // the game's image in memory (Probe.cpp)

    void Run();
    void Record(const Image& image);
    void SetStatus(const std::string& text, int forMs);
    bool Sleep(int ms);  // false when stopping

    std::filesystem::path dataFolder_;
    ProbeTiming timing_;
    std::atomic<bool> stop_{false};
    std::atomic<bool> finished_{false};
    mutable std::mutex statusMutex_;
    std::string status_;
    unsigned long long statusUntil_ = 0;  // GetTickCount64; 0: until replaced
    std::thread thread_;
};

}  // namespace vicex::gta6
