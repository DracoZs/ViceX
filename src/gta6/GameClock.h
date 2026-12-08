// GTA VI's clock, the time of day the world is lit by.
//
// Found by reverse engineering build 1.0.2.1 (docs/PORTING.md). The clock
// keeps the time of day as four 32-bit numbers: hour, minute, second and
// millisecond. Every frame the game adds a minute for each stretch of real
// time a game minute lasts (5000 ms), then works out the seconds; it skips
// all that while a pause byte its scripts use is set.
//
// Nothing here is a fixed address: the addresses are read out of three small
// functions of the game's code, found by their bytes, first where build
// 1.0.2.1 has them and then anywhere in the game's code. A build without
// them has no clock here, and its options stay hidden.
#pragma once

#include <cstddef>
#include <cstdint>

#include "gta6/GameMemory.h"

namespace vicex::gta6 {

// Where the clock is, as offsets in the game's image.
struct ClockLayout {
    std::uint32_t time = 0;         // hour, minute, second, millisecond (int32 each)
    std::uint32_t pause = 0;        // byte: not 0 stops the clock
    std::uint32_t msPerMinute = 0;  // int32: real milliseconds a game minute lasts, 0 before a story starts
};

// Looks for the clock's functions in the game's code.
//   minutes of the day:  imul eax,[hour],60 / add eax,[minute] / ret
//   is the clock paused: mov al,[pause] / or al,[other pause] / and al,1 / ret,
//                        then a function that starts with lea rcx,[clock]
//   a game minute's ms:  cmp byte [fixed],0 / mov eax,[ms per minute] / jne / vmovss ...
// The clock is a date followed by the time of day, 16 bytes in.
struct ClockSearch {
    ClockLayout layout;
    std::uint32_t clock = 0;  // the whole clock, from the function after the pause check
    bool conflict = false;    // a function found twice, pointing at different places

    // code: bytes of the game's code that start at offset codeRva in the image.
    void Scan(const std::uint8_t* code, std::size_t size, std::uint32_t codeRva);
    bool Complete() const {
        return !conflict && layout.time != 0 && layout.pause != 0 && layout.msPerMinute != 0 &&
               clock + 16 == layout.time;
    }
};

class GameClock {
public:
    // Where build 1.0.2.1 has the three functions.
    static constexpr std::uint32_t kMinutesOfDayRva = 0x4D7EA0;
    static constexpr std::uint32_t kIsPausedRva = 0x3013890;
    static constexpr std::uint32_t kMsPerMinuteRva = 0x10344A0;

    // Finds the clock in the game's image. False when its code isn't there.
    bool Locate(const GameImage& image);
    bool Located() const { return base_ != 0; }
    const ClockLayout& Layout() const { return layout_; }

    // Whether a story is running: the clock has been set up and reads as a
    // time of day. Before that, writes would be undone when the story starts.
    bool Running() const;
    bool Read(int& hour, int& minute) const;
    // Sets the hour and minute; the clock carries on from there.
    bool Set(int hour, int minute);
    bool Paused() const;
    bool SetPaused(bool paused);
    // How many real milliseconds a game minute lasts (the game's own is
    // 5000), or -1 before a story starts.
    int MinuteLength() const;
    bool SetMinuteLength(int milliseconds);

private:
    std::uintptr_t base_ = 0;
    ClockLayout layout_;
};

}  // namespace vicex::gta6
