#include "gta6/Probe.h"

#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstring>
#include <ctime>
#include <fstream>
#include <sstream>
#include <unordered_map>

#include "gta6/GameMemory.h"
#include "gta6/Log.h"

namespace vicex::gta6 {

namespace {

constexpr std::size_t kMaxPerKind = 40000;         // candidates of one kind worth recording
constexpr std::uint64_t kMaxFileBytes = 256u << 20;  // stop recording past this
constexpr std::size_t kChunkWords = 256 * 1024;     // the third look is read 1 MB at a time
constexpr std::uint32_t kSmallMargin = 64;          // bytes kept around a small number (its hour, its seconds)
constexpr std::uint32_t kRisingMargin = 16;         // and around a rising value
constexpr std::uint32_t kMergeGap = 256;            // windows closer than this are recorded as one
constexpr std::uint32_t kBlock = 64 * 1024;         // what one read covers while recording

bool GameHasKeyboard() {
    DWORD process = 0;
    GetWindowThreadProcessId(GetForegroundWindow(), &process);
    return process == GetCurrentProcessId();
}

bool Steady(double first, double second) {
    return first > 0 && second > 0 && std::min(first, second) >= 0.75 * std::max(first, second);
}

std::string Hex(std::uint64_t value) {
    std::ostringstream text;
    text << "0x" << std::hex << value;
    return text.str();
}

std::string LocalStamp() {
    const std::time_t now = std::time(nullptr);
    std::tm local{};
    localtime_s(&local, &now);
    char text[32];
    std::strftime(text, sizeof(text), "%Y%m%d-%H%M%S", &local);
    return text;
}

std::string Countdown(std::uint64_t ms) {
    const auto seconds = static_cast<unsigned>((ms + 999) / 1000);
    std::ostringstream text;
    text << seconds / 60 << ":" << (seconds % 60 < 10 ? "0" : "") << seconds % 60;
    return text.str();
}

class Writer {
public:
    explicit Writer(const std::filesystem::path& file) : out_(file, std::ios::binary | std::ios::trunc) {}
    bool Ok() const { return static_cast<bool>(out_); }
    void U8(std::uint8_t value) { Bytes(&value, 1); }
    void U32(std::uint32_t value) { Bytes(&value, 4); }
    void U64(std::uint64_t value) { Bytes(&value, 8); }
    void Bytes(const void* data, std::size_t size) {
        out_.write(static_cast<const char*>(data), static_cast<std::streamsize>(size));
        written_ += size;
    }
    std::uint64_t Written() const { return written_; }

private:
    std::ofstream out_;
    std::uint64_t written_ = 0;
};

}  // namespace

struct Probe::Image {
    struct Section {
        char name[9] = {};
        std::uint32_t rva = 0;
        std::uint32_t size = 0;  // bytes, whole words
    };
    std::uintptr_t base = 0;
    std::uint32_t size = 0;
    std::vector<Section> writable;
};

// ---------- Pieces with no Windows code ----------

bool Probe::StepsByOne(std::uint32_t from, std::uint32_t to, std::uint32_t wrap) {
    return (from < wrap && to == from + 1) || (from == wrap && to == 0);
}

void Probe::Select(const std::uint32_t* a, const std::uint32_t* b, const std::uint32_t* c, std::size_t words,
                   std::uint32_t rva, std::vector<Candidate>& out) {
    for (std::size_t i = 0; i < words; ++i) {
        const std::uint32_t x = a[i], y = b[i], z = c[i];
        if (x == y && y == z) continue;
        const auto at = static_cast<std::uint32_t>(rva + i * 4);
        // A double, from this word and the next (8-byte aligned only).
        if (at % 8 == 0 && i + 1 < words) {
            double dx, dy, dz;
            const std::uint32_t lx[2] = {x, a[i + 1]}, ly[2] = {y, b[i + 1]}, lz[2] = {z, c[i + 1]};
            std::memcpy(&dx, lx, 8);
            std::memcpy(&dy, ly, 8);
            std::memcpy(&dz, lz, 8);
            const bool normal = (dx == 0.0 || std::fpclassify(dx) == FP_NORMAL) && std::fpclassify(dz) == FP_NORMAL;
            if (normal && dx >= 0 && dx < dy && dy < dz && dz <= 1e9 && Steady(dy - dx, dz - dy)) {
                out.push_back({at, kRisingDouble});
                continue;
            }
        }
        if (x <= 59 && y <= 59 && z <= 59) {
            out.push_back({at, kSmallInt});
            continue;
        }
        // A rising float also rises read as a whole number, so a word can be
        // both; tiny (denormal) floats are whole numbers seen as floats.
        if (x < y && y < z && z < 0x80000000u && z - x >= 2 && Steady(y - x, z - y)) {
            out.push_back({at, kRisingInt});
        }
        float fx, fy, fz;
        std::memcpy(&fx, &x, 4);
        std::memcpy(&fy, &y, 4);
        std::memcpy(&fz, &z, 4);
        const bool normal = (fx == 0.0f || std::fpclassify(fx) == FP_NORMAL) && std::fpclassify(fz) == FP_NORMAL;
        if (normal && fx >= 0 && fx < fy && fy < fz && fz <= 1e7f &&
            Steady(static_cast<double>(fy) - fx, static_cast<double>(fz) - fy)) {
            out.push_back({at, kRisingFloat});
        }
    }
}

// ---------- The probe's thread ----------

Probe::Probe(std::filesystem::path dataFolder, ProbeTiming timing)
    : dataFolder_(std::move(dataFolder)), timing_(timing) {
    thread_ = std::thread([this] { Run(); });
}

Probe::~Probe() {
    stop_ = true;
    if (thread_.joinable()) thread_.join();
}

std::string Probe::Status() const {
    std::lock_guard<std::mutex> lock(statusMutex_);
    if (statusUntil_ != 0 && GetTickCount64() > statusUntil_) return {};
    return status_;
}

void Probe::SetStatus(const std::string& text, int forMs) {
    std::lock_guard<std::mutex> lock(statusMutex_);
    status_ = text;
    statusUntil_ = forMs > 0 ? GetTickCount64() + static_cast<unsigned long long>(forMs) : 0;
}

bool Probe::Sleep(int ms) {
    const auto until = GetTickCount64() + static_cast<unsigned long long>(std::max(ms, 0));
    while (!stop_.load()) {
        const auto now = GetTickCount64();
        if (now >= until) return true;
        ::Sleep(static_cast<DWORD>(std::min<unsigned long long>(until - now, 50)));
    }
    return false;
}

void Probe::Run() {
    try {
        log::Write("probe: waiting for the game's image");
        GameImage game;
        while (!FindGameImage(timing_.minImageBytes, game)) {
            if (!Sleep(1000)) return;
        }
        Image image;
        image.base = game.base;
        image.size = game.size;
        const std::vector<ImageSection> sections = ReadSections(game);
        if (sections.empty()) {
            log::Write("probe: the game's image has no readable PE header, stopping");
            finished_ = true;
            return;
        }
        std::ostringstream found;
        found << "probe: game image at " << Hex(image.base) << ", " << (image.size >> 20) << " MB; writable:";
        for (const auto& header : sections) {
            if (!header.writable) continue;
            Image::Section section;
            std::memcpy(section.name, header.name, 8);
            section.rva = header.rva;
            section.size = header.size & ~3u;
            if (section.size == 0) continue;
            image.writable.push_back(section);
            found << " " << section.name << " (" << Hex(section.rva) << ", " << section.size / 1024 << " KB)";
        }
        log::Write(found.str());
        if (image.writable.empty()) {
            log::Write("probe: no writable sections, stopping");
            finished_ = true;
            return;
        }

        for (;;) {
            if (timing_.waitForKey) {
                log::Write("probe: press F10 in the game to start the clock test");
                SetStatus("ViceX clock test: while you play (not paused), press F10", 0);
                bool wasDown = true;  // a fresh press only
                for (;;) {
                    if (!Sleep(50)) return;
                    const bool down = (GetAsyncKeyState(VK_F10) & 0x8000) != 0 && GameHasKeyboard();
                    if (down && !wasDown) break;
                    wasDown = down;
                }
            }
            Record(image);
            finished_ = true;
            if (!timing_.waitForKey || stop_.load()) return;
        }
    } catch (const std::exception& error) {
        log::Write(std::string("probe: stopped by an error: ") + error.what());
        SetStatus("ViceX clock test stopped: see vicex.log", 20000);
        finished_ = true;
    }
}

void Probe::Record(const Image& image) {
    log::Write("probe: clock test started");
    SetStatus("ViceX clock test: getting ready, keep playing", 0);

    // Three looks, a gap apart. The third is compared as it's read.
    std::vector<std::vector<std::uint32_t>> first(image.writable.size()), second(image.writable.size());
    for (std::size_t s = 0; s < image.writable.size(); ++s) {
        first[s].resize(image.writable[s].size / 4);
        ReadMemory(image.base + image.writable[s].rva, first[s].data(), image.writable[s].size);
    }
    if (!Sleep(timing_.selectGapMs)) return;
    for (std::size_t s = 0; s < image.writable.size(); ++s) {
        second[s].resize(image.writable[s].size / 4);
        ReadMemory(image.base + image.writable[s].rva, second[s].data(), image.writable[s].size);
    }
    if (!Sleep(timing_.selectGapMs)) return;
    std::vector<Candidate> candidates;
    std::vector<std::uint32_t> chunk(kChunkWords);
    for (std::size_t s = 0; s < image.writable.size(); ++s) {
        const auto& section = image.writable[s];
        const std::size_t words = section.size / 4;
        for (std::size_t at = 0; at < words; at += kChunkWords) {
            const std::size_t count = std::min(kChunkWords, words - at);
            ReadMemory(image.base + section.rva + at * 4, chunk.data(), count * 4);
            Select(first[s].data() + at, second[s].data() + at, chunk.data(), count,
                   static_cast<std::uint32_t>(section.rva + at * 4), candidates);
        }
    }
    first.clear();
    first.shrink_to_fit();
    second.clear();
    second.shrink_to_fit();

    std::size_t perKind[5] = {};
    std::size_t kept[5] = {};
    candidates.erase(std::remove_if(candidates.begin(), candidates.end(),
                                    [&](const Candidate& candidate) {
                                        ++perKind[candidate.kind];
                                        return ++kept[candidate.kind] > kMaxPerKind;
                                    }),
                     candidates.end());
    {
        std::ostringstream text;
        text << "probe: places that changed like a clock could: " << perKind[kSmallInt] << " small numbers, "
             << perKind[kRisingInt] << " rising whole numbers, " << perKind[kRisingFloat] << " rising floats, "
             << perKind[kRisingDouble] << " rising doubles (at most " << kMaxPerKind << " of each kept)";
        log::Write(text.str());
    }
    if (candidates.empty()) {
        log::Write("probe: nothing changed like a clock; was the game paused?");
        SetStatus("ViceX clock test: nothing found, see vicex.log", 20000);
        return;
    }

    // What to record: each candidate with a margin around it, in its section.
    struct Range {
        std::uint32_t rva, bytes;
        std::size_t firstWord;
    };
    std::vector<std::pair<std::uint32_t, std::uint32_t>> windows;  // [start, end)
    windows.reserve(candidates.size());
    for (const auto& candidate : candidates) {
        const auto section = std::find_if(image.writable.begin(), image.writable.end(), [&](const Image::Section& s) {
            return candidate.rva >= s.rva && candidate.rva < s.rva + s.size;
        });
        if (section == image.writable.end()) continue;
        const std::uint32_t margin = candidate.kind == kSmallInt ? kSmallMargin : kRisingMargin;
        const std::uint32_t width = candidate.kind == kRisingDouble ? 8 : 4;
        const std::uint32_t lo = candidate.rva - std::min(margin, candidate.rva - section->rva);
        const std::uint32_t hi = std::min(candidate.rva + width + margin, section->rva + section->size);
        windows.emplace_back(lo, hi);
    }
    std::sort(windows.begin(), windows.end());
    std::vector<Range> ranges;
    for (const auto& [lo, hi] : windows) {
        if (!ranges.empty() && lo <= ranges.back().rva + ranges.back().bytes + kMergeGap) {
            const std::uint32_t end = std::max(ranges.back().rva + ranges.back().bytes, hi);
            ranges.back().bytes = end - ranges.back().rva;
        } else {
            ranges.push_back({lo, hi - lo, 0});
        }
    }
    std::size_t totalWords = 0;
    for (auto& range : ranges) {
        range.firstWord = totalWords;
        totalWords += range.bytes / 4;
    }
    // Each look reads the 64 KB blocks the ranges touch, a call each, rather
    // than tens of thousands of small reads. A range's blocks are next to
    // each other in the list, so its bytes are one piece of blockData.
    std::vector<std::uint32_t> blocks;
    for (const auto& range : ranges) {
        for (std::uint32_t b = range.rva / kBlock; b <= (range.rva + range.bytes - 1) / kBlock; ++b) {
            if (blocks.empty() || blocks.back() < b) blocks.push_back(b);
        }
    }
    std::vector<std::uint8_t> blockData(blocks.size() * static_cast<std::size_t>(kBlock));
    auto readAll = [&](std::vector<std::uint32_t>& into) {
        for (std::size_t i = 0; i < blocks.size(); ++i) {
            const std::uint64_t at = static_cast<std::uint64_t>(blocks[i]) * kBlock;
            const auto bytes = static_cast<std::size_t>(std::min<std::uint64_t>(kBlock, image.size - at));
            ReadMemory(image.base + static_cast<std::uintptr_t>(at), blockData.data() + i * kBlock, bytes);
        }
        for (const auto& range : ranges) {
            const auto first = std::lower_bound(blocks.begin(), blocks.end(), range.rva / kBlock) - blocks.begin();
            std::memcpy(into.data() + range.firstWord,
                        blockData.data() + static_cast<std::size_t>(first) * kBlock + range.rva % kBlock, range.bytes);
        }
    };
    // The word at an RVA, for the summary; nullptr if it isn't recorded.
    auto wordAt = [&](const std::vector<std::uint32_t>& values, std::uint32_t rva) -> const std::uint32_t* {
        const auto range = std::upper_bound(ranges.begin(), ranges.end(), rva,
                                            [](std::uint32_t at, const Range& r) { return at < r.rva; });
        if (range == ranges.begin()) return nullptr;
        const auto& r = *(range - 1);
        if (rva >= r.rva + r.bytes) return nullptr;
        return &values[r.firstWord + (rva - r.rva) / 4];
    };

    // The file: see tools/probe-clock.mjs for the layout.
    std::error_code error;
    std::filesystem::create_directories(dataFolder_ / "probe", error);
    const auto fileName = "clock-" + LocalStamp() + ".bin";
    Writer out(dataFolder_ / "probe" / fileName);
    if (!out.Ok()) {
        log::Write("probe: can't write vicex\\probe\\" + fileName);
        SetStatus("ViceX clock test: can't save, see vicex.log", 20000);
        return;
    }
    out.Bytes("VXPROBE1", 8);
    out.U32(1);  // layout version
    out.U64(image.base);
    out.U32(image.size);
    out.U32(static_cast<std::uint32_t>(timing_.sampleMs));
    out.U32(static_cast<std::uint32_t>(timing_.selectGapMs));
    out.U32(static_cast<std::uint32_t>(image.writable.size()));
    for (const auto& section : image.writable) {
        out.Bytes(section.name, 8);
        out.U32(section.rva);
        out.U32(section.size);
    }
    out.U32(static_cast<std::uint32_t>(candidates.size()));
    for (const auto& candidate : candidates) {
        out.U32(candidate.rva);
        out.U8(candidate.kind);
    }
    out.U32(static_cast<std::uint32_t>(ranges.size()));
    for (const auto& range : ranges) {
        out.U32(range.rva);
        out.U32(range.bytes);
    }
    std::vector<std::uint32_t> last(totalWords), now(totalWords);
    readAll(last);
    out.Bytes(last.data(), last.size() * 4);

    // The small numbers' steps, for the summary in the log.
    struct Steps {
        std::uint32_t rva = 0;
        int byOne = 0;
        int other = 0;
        std::vector<std::uint32_t> atMs;
    };
    std::vector<Steps> steps;
    std::unordered_map<std::uint32_t, std::size_t> stepIndex;
    for (const auto& candidate : candidates) {
        if (candidate.kind != kSmallInt) continue;
        stepIndex.emplace(candidate.rva, steps.size());
        steps.push_back({candidate.rva, 0, 0, {}});
    }

    const auto start = GetTickCount64();
    auto next = start;
    std::uint32_t samples = 0;
    std::vector<std::uint32_t> changes;
    bool tooBig = false;
    while (!stop_.load()) {
        const auto elapsed = GetTickCount64() - start;
        if (elapsed >= static_cast<unsigned long long>(timing_.recordMs)) break;
        SetStatus("ViceX clock test: recording, keep playing and don't pause (" +
                      Countdown(timing_.recordMs - elapsed) + " left)",
                  0);
        next += static_cast<unsigned long long>(timing_.sampleMs);
        const auto now64 = GetTickCount64();
        if (next > now64 && !Sleep(static_cast<int>(next - now64))) break;
        if (next < GetTickCount64()) next = GetTickCount64();  // fell behind: don't rush

        readAll(now);
        changes.clear();
        const auto atMs = static_cast<std::uint32_t>(GetTickCount64() - start);
        for (const auto& range : ranges) {
            for (std::uint32_t k = 0; k < range.bytes / 4; ++k) {
                const std::size_t w = range.firstWord + k;
                if (now[w] == last[w]) continue;
                const std::uint32_t rva = range.rva + k * 4;
                changes.push_back(rva);
                changes.push_back(now[w]);
                const auto found = stepIndex.find(rva);
                if (found != stepIndex.end()) {
                    auto& step = steps[found->second];
                    if (StepsByOne(last[w], now[w], 59)) {
                        ++step.byOne;
                        step.atMs.push_back(atMs);
                    } else {
                        ++step.other;
                    }
                }
            }
        }
        out.U32(atMs);
        out.U32(static_cast<std::uint32_t>(changes.size() / 2));
        out.Bytes(changes.data(), changes.size() * 4);
        last.swap(now);
        ++samples;
        if (out.Written() > kMaxFileBytes) {
            tooBig = true;
            break;
        }
    }
    out.U32(0xFFFFFFFFu);
    out.U32(samples);

    std::ostringstream done;
    done << "probe: recorded " << samples << " looks at " << ranges.size() << " places (" << totalWords * 4 / 1024
         << " KB, read as " << blocks.size() << " blocks) into vicex\\probe\\" << fileName << " ("
         << out.Written() / 1024 << " KB)";
    if (tooBig) done << "; stopped early, the file was getting too big";
    log::Write(done.str());

    // Best guesses for minutes: small numbers that only ever went up by one.
    std::vector<const Steps*> ranked;
    for (const auto& step : steps) {
        if (step.byOne >= 5 && step.other == 0) ranked.push_back(&step);
    }
    std::sort(ranked.begin(), ranked.end(), [](const Steps* x, const Steps* y) {
        return x->byOne != y->byOne ? x->byOne > y->byOne : x->rva < y->rva;
    });
    log::Write("probe: " + std::to_string(ranked.size()) + " small numbers only ever went up by one" +
               (ranked.empty() ? "" : "; the most regular:"));
    for (std::size_t i = 0; i < ranked.size() && i < 12; ++i) {
        const auto& step = *ranked[i];
        std::vector<std::uint32_t> gaps;
        for (std::size_t k = 1; k < step.atMs.size(); ++k) gaps.push_back(step.atMs[k] - step.atMs[k - 1]);
        std::sort(gaps.begin(), gaps.end());
        const double median = gaps.empty() ? 0.0 : gaps[gaps.size() / 2] / 1000.0;
        std::ostringstream line;
        line.precision(2);
        line << std::fixed << "probe:   " << Hex(step.rva) << " went up " << step.byOne << " times, every "
             << median << " s; now";
        for (int offset = -8; offset <= 8; offset += 4) {
            const auto* value = wordAt(last, static_cast<std::uint32_t>(static_cast<std::int64_t>(step.rva) + offset));
            line << (offset == 0 ? " [" : " ") << (value != nullptr ? std::to_string(*value) : "?")
                 << (offset == 0 ? "]" : "");
        }
        log::Write(line.str());
    }
    SetStatus(stop_.load() ? "" : "ViceX clock test done, thanks! Results are in vicex\\probe", 30000);
}

}  // namespace vicex::gta6
