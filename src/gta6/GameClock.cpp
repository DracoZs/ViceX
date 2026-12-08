#include "gta6/GameClock.h"

#include <algorithm>
#include <cstring>
#include <vector>

namespace vicex::gta6 {

namespace {

constexpr int kAny = -1;

// Byte patterns; kAny matches any byte.
constexpr int kMinutesOfDay[] = {0x6B, 0x05, kAny, kAny, kAny, kAny, 0x3C,             // imul eax,[rip+hour],60
                                 0x03, 0x05, kAny, kAny, kAny, kAny,                   // add eax,[rip+minute]
                                 0xC3};                                                // ret
// Other code has the same shape, so the function after it, which starts by
// taking the clock's address, comes into the pattern too.
constexpr int kIsPaused[] = {0x8A, 0x05, kAny, kAny, kAny, kAny,                       // mov al,[rip+pause]
                             0x0A, 0x05, kAny, kAny, kAny, kAny,                       // or al,[rip+other]
                             0x24, 0x01, 0xC3, 0xCC,                                   // and al,1 / ret
                             0x48, 0x83, 0xEC, 0x28,                                   // sub rsp,28h
                             0x48, 0x8D, 0x0D, kAny, kAny, kAny, kAny};                // lea rcx,[rip+clock]
constexpr int kMsPerMinute[] = {0x80, 0x3D, kAny, kAny, kAny, kAny, 0x00,              // cmp byte [rip+fixed],0
                                0x8B, 0x05, kAny, kAny, kAny, kAny,                    // mov eax,[rip+ms]
                                0x75, kAny,                                            // jne
                                0xC5, 0xFA, 0x10, 0x05};                               // vmovss xmm0,[rip+..]

template <std::size_t N>
bool Matches(const std::uint8_t* at, const int (&pattern)[N]) {
    for (std::size_t i = 0; i < N; ++i) {
        if (pattern[i] != kAny && at[i] != pattern[i]) return false;
    }
    return true;
}

// The offset a rip-relative operand points at: its rel32 sits at code[at],
// and the instruction ends at code[end].
std::uint32_t Target(const std::uint8_t* code, std::size_t at, std::size_t end, std::uint32_t codeRva) {
    std::int32_t rel;
    std::memcpy(&rel, code + at, 4);
    return static_cast<std::uint32_t>(static_cast<std::int64_t>(codeRva) + static_cast<std::int64_t>(end) + rel);
}

void Keep(std::uint32_t& field, std::uint32_t value, bool& conflict) {
    if (field == 0) {
        field = value;
    } else if (field != value) {
        conflict = true;
    }
}

struct TimeOfDay {
    std::int32_t hour, minute, second, millisecond;
};

}  // namespace

void ClockSearch::Scan(const std::uint8_t* code, std::size_t size, std::uint32_t codeRva) {
    constexpr std::size_t kLongest = sizeof(kMsPerMinute) / sizeof(int);
    for (std::size_t i = 0; i < size; ++i) {
        const std::uint8_t first = code[i];
        if (first != 0x6B && first != 0x8A && first != 0x80) continue;
        const std::size_t left = size - i;
        const std::uint8_t* at = code + i;
        if (first == 0x6B && left >= std::size(kMinutesOfDay) && Matches(at, kMinutesOfDay)) {
            const std::uint32_t hour = Target(code, i + 2, i + 7, codeRva);
            const std::uint32_t minute = Target(code, i + 9, i + 13, codeRva);
            if (minute == hour + 4) Keep(layout.time, hour, conflict);
        } else if (first == 0x8A && left >= std::size(kIsPaused) && Matches(at, kIsPaused)) {
            Keep(layout.pause, Target(code, i + 2, i + 6, codeRva), conflict);
            Keep(clock, Target(code, i + 23, i + 27, codeRva), conflict);
        } else if (first == 0x80 && left >= kLongest && Matches(at, kMsPerMinute)) {
            Keep(layout.msPerMinute, Target(code, i + 9, i + 13, codeRva), conflict);
        }
    }
}

bool GameClock::Locate(const GameImage& image) {
    base_ = 0;
    if (image.base == 0) return false;
    ClockSearch search;
    // Where build 1.0.2.1 has the functions: a few bytes each.
    for (const std::uint32_t rva : {kMinutesOfDayRva, kIsPausedRva, kMsPerMinuteRva}) {
        std::uint8_t bytes[32];
        if (rva + sizeof(bytes) > image.size) continue;
        if (ReadMemory(image.base + rva, bytes, sizeof(bytes)) == sizeof(bytes)) search.Scan(bytes, sizeof(bytes), rva);
    }
    if (!search.Complete()) {
        // Another build: all of its code, a few MB at a time, each piece
        // reaching a little into the next so no function is cut in two.
        search = ClockSearch();
        constexpr std::size_t kPiece = 4u << 20;
        constexpr std::size_t kOverlap = 64;
        std::vector<std::uint8_t> piece(kPiece + kOverlap);
        for (const auto& section : ReadSections(image)) {
            if (!section.executable) continue;
            for (std::uint32_t at = 0; at < section.size; at += kPiece) {
                const std::size_t bytes = std::min<std::size_t>(kPiece + kOverlap, section.size - at);
                ReadMemory(image.base + section.rva + at, piece.data(), bytes);
                search.Scan(piece.data(), bytes, section.rva + at);
            }
        }
    }
    if (!search.Complete()) return false;
    const ClockLayout& found = search.layout;
    if (found.time + sizeof(TimeOfDay) > image.size || found.pause >= image.size || found.msPerMinute + 4 > image.size) {
        return false;
    }
    layout_ = found;
    base_ = image.base;
    return true;
}

bool GameClock::Running() const {
    if (base_ == 0) return false;
    std::int32_t msPerMinute = 0;
    TimeOfDay time{};
    if (ReadMemory(base_ + layout_.msPerMinute, &msPerMinute, 4) != 4) return false;
    if (ReadMemory(base_ + layout_.time, &time, sizeof(time)) != sizeof(time)) return false;
    return msPerMinute > 0 && msPerMinute <= 3600000 && time.hour >= 0 && time.hour < 24 && time.minute >= 0 &&
           time.minute < 60 && time.second >= 0 && time.second < 60 && time.millisecond >= 0 &&
           time.millisecond < 1000;
}

bool GameClock::Read(int& hour, int& minute) const {
    if (base_ == 0) return false;
    std::int32_t pair[2] = {};
    if (ReadMemory(base_ + layout_.time, pair, sizeof(pair)) != sizeof(pair)) return false;
    hour = pair[0];
    minute = pair[1];
    return hour >= 0 && hour < 24 && minute >= 0 && minute < 60;
}

bool GameClock::Set(int hour, int minute) {
    if (base_ == 0 || hour < 0 || hour > 23 || minute < 0 || minute > 59) return false;
    const std::int32_t pair[2] = {hour, minute};
    return WriteMemory(base_ + layout_.time, pair, sizeof(pair));
}

bool GameClock::Paused() const {
    std::uint8_t paused = 0;
    return base_ != 0 && ReadMemory(base_ + layout_.pause, &paused, 1) == 1 && paused != 0;
}

int GameClock::MinuteLength() const {
    std::int32_t ms = 0;
    if (base_ == 0 || ReadMemory(base_ + layout_.msPerMinute, &ms, 4) != 4 || ms <= 0 || ms > 3600000) return -1;
    return ms;
}

bool GameClock::SetMinuteLength(int milliseconds) {
    if (base_ == 0 || milliseconds <= 0 || milliseconds > 3600000 || MinuteLength() < 0) return false;
    const std::int32_t ms = milliseconds;
    return WriteMemory(base_ + layout_.msPerMinute, &ms, 4);
}

bool GameClock::SetPaused(bool paused) {
    if (base_ == 0) return false;
    const std::uint8_t value = paused ? 1 : 0;
    return WriteMemory(base_ + layout_.pause, &value, 1);
}

}  // namespace vicex::gta6
