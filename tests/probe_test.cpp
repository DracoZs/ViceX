// The probe (src/gta6/Probe.cpp) against a stand-in for the game's image
// with a clock that runs fast (tests/probe_fake_image.cpp), loaded under the
// kind of name darner gives the game: darner-image-<hash>.dll.
//
//   probe_test <probe_fake_image.dll>
//
// Checks the pieces with no Windows code, then a whole run: the probe finds
// the image, records, saves its file, and names the minutes first in vicex.log.
#include <windows.h>

#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "gta6/Log.h"
#include "gta6/Probe.h"

namespace {

int g_failures = 0;

void Check(bool ok, const char* what) {
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++g_failures;
}

using vicex::gta6::Probe;

bool Has(const std::vector<Probe::Candidate>& found, std::uint32_t rva, Probe::Kind kind) {
    for (const auto& candidate : found) {
        if (candidate.rva == rva && candidate.kind == kind) return true;
    }
    return false;
}

std::uint32_t Bits(float value) {
    std::uint32_t bits;
    std::memcpy(&bits, &value, 4);
    return bits;
}

void SelectTests() {
    // Word by word: minutes, a still value, noise past 59, a steady counter,
    // a steady float, a falling float, an unsteady counter. Even words are
    // also read with the next one as a double.
    const std::uint32_t a[] = {58, 7, 400, 100, Bits(10.0f), Bits(5.0f), 100};
    const std::uint32_t b[] = {59, 7, 9000, 130, Bits(10.5f), Bits(4.0f), 101};
    const std::uint32_t c[] = {0, 7, 12, 160, Bits(11.0f), Bits(3.0f), 190};
    std::vector<Probe::Candidate> found;
    Probe::Select(a, b, c, 7, 0x1000, found);
    Check(Has(found, 0x1000, Probe::kSmallInt), "minutes going 58, 59, 0 are a small number");
    Check(!Has(found, 0x1004, Probe::kSmallInt), "a value that doesn't change isn't picked");
    Check(Has(found, 0x100c, Probe::kRisingInt), "a counter rising by 30 and 30 is picked");
    Check(Has(found, 0x1010, Probe::kRisingFloat), "a float rising by 0.5 and 0.5 is picked");
    Check(Has(found, 0x1010, Probe::kRisingInt), "and its bits rise steadily read as a whole number too");
    Check(found.size() == 4,
          "noise, falling values, uneven counters and tiny (denormal) doubles from whole numbers aren't picked");

    Check(Probe::StepsByOne(41, 42, 59), "41 to 42 is a step of one");
    Check(Probe::StepsByOne(59, 0, 59), "59 to 0 is a step of one (the hour turns)");
    Check(!Probe::StepsByOne(41, 43, 59) && !Probe::StepsByOne(23, 0, 59), "41 to 43 and 23 to 0 aren't");
}

std::string ReadText(const std::filesystem::path& file) {
    std::ifstream in(file, std::ios::binary);
    std::ostringstream text;
    text << in.rdbuf();
    return text.str();
}

std::string Hex(std::uint32_t value) {
    char text[16];
    std::snprintf(text, sizeof(text), "0x%x", value);
    return text;
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    if (argc < 2) {
        std::printf("usage: probe_test <probe_fake_image.dll>\n");
        return 2;
    }
    SelectTests();

    const auto folder = std::filesystem::temp_directory_path() /
                        ("vicex-probe-test-" + std::to_string(GetCurrentProcessId()));
    std::filesystem::create_directories(folder / "vicex");
    const auto image = folder / "darner-image-0123456789abcdef.dll";
    std::filesystem::copy_file(argv[1], image, std::filesystem::copy_options::overwrite_existing);
    HMODULE fake = LoadLibraryW(image.c_str());
    Check(fake != nullptr, "the stand-in image loads");
    if (fake == nullptr) return 1;
    using Fn = void (*)();
    using RvaFn = std::uint32_t (*)();
    const auto start = reinterpret_cast<Fn>(GetProcAddress(fake, "fake_start"));
    const auto stop = reinterpret_cast<Fn>(GetProcAddress(fake, "fake_stop"));
    const auto minuteRva = reinterpret_cast<RvaFn>(GetProcAddress(fake, "fake_minute_rva"));
    Check(start != nullptr && stop != nullptr && minuteRva != nullptr, "the stand-in exports its functions");
    if (start == nullptr || stop == nullptr || minuteRva == nullptr) return 1;
    start();

    vicex::log::Open(folder / "vicex");
    {
        vicex::gta6::ProbeTiming timing;
        timing.selectGapMs = 300;
        timing.sampleMs = 20;
        timing.recordMs = 5000;
        timing.waitForKey = false;
        timing.minImageBytes = 1u << 20;
        Probe probe(folder / "vicex", timing);
        const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(60);
        while (!probe.Finished() && std::chrono::steady_clock::now() < deadline) {
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        Check(probe.Finished(), "the probe finished within a minute");
        Check(probe.Status().find("done") != std::string::npos, "the screen says the test is done");
    }
    stop();

    const std::string log = ReadText(folder / "vicex" / "vicex.log");
    Check(log.find("probe: game image at") != std::string::npos, "the probe found the image by its name");
    Check(log.find("probe: recorded") != std::string::npos, "the probe recorded");

    std::filesystem::path recording;
    for (const auto& entry : std::filesystem::directory_iterator(folder / "vicex" / "probe")) recording = entry.path();
    const std::string data = recording.empty() ? std::string() : ReadText(recording);
    Check(data.rfind("VXPROBE1", 0) == 0 && data.size() > 1000, "the recording was saved");

    // The first guess must be the minutes, with the hour just before them.
    const auto first = log.find("probe:   0x");
    const std::string line = first == std::string::npos ? std::string() : log.substr(first, log.find('\n', first) - first);
    std::printf("      %s\n", line.c_str());
    Check(line.rfind("probe:   " + Hex(minuteRva()) + " ", 0) == 0, "the first guess is the stand-in's minutes");
    Check(line.find(" 13 [") != std::string::npos || line.find(" 14 [") != std::string::npos,
          "the word before the minutes is the hour");
    Check(line.find("every 0.2") != std::string::npos || line.find("every 0.1") != std::string::npos ||
              line.find("every 0.3") != std::string::npos,
          "the minutes went up about every 0.2 s");

    FreeLibrary(fake);
    std::error_code error;
    // VICEX_PROBE_KEEP=1 keeps the recording, to try tools/probe-clock.mjs on it.
    if (GetEnvironmentVariableW(L"VICEX_PROBE_KEEP", nullptr, 0) > 0) {
        std::printf("      kept %ls\n", recording.c_str());
    } else {
        std::filesystem::remove_all(folder, error);
    }
    std::printf(g_failures == 0 ? "probe: all checks passed\n" : "probe: %d checks failed\n", g_failures);
    return g_failures == 0 ? 0 : 1;
}
