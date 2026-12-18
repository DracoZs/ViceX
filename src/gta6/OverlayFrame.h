// Whether a frame of the overlay needs to reach the screen at all.
//
// Drawing the overlay is the expensive part of ViceX's frame: GDI+ rasterizes
// every command on the CPU, then UpdateLayeredWindow hands the pixels to the
// compositor. When the menu sits still, or only the FPS counter shows and
// its number didn't change, the frame is the same as the one already on
// screen, and none of that work is needed (docs/v2, REQ-REL-001).
//
// A frame is the same when its commands are equal, one by one, to the last
// presented frame's, and it goes to the same place on the screen. Equal
// means equal: the same inputs give the same floats, so nothing is rounded
// and nothing different is ever skipped. Kept free of Windows and GDI+ so
// core_tests can check it.
#pragma once

#include <cstdint>
#include <vector>

namespace vicex::gta6 {

// Where a presented frame went: the top-left of the drawn part on the
// screen, and its size in pixels.
struct FramePlace {
    long left = 0, top = 0;
    int width = 0, height = 0;
    bool operator==(const FramePlace& other) const {
        return left == other.left && top == other.top && width == other.width && height == other.height;
    }
};

template <typename Command>
class PresentGate {
public:
    // True when this frame must be drawn and presented. A false answer
    // counts the frame as skipped.
    bool ShouldPresent(const std::vector<Command>& commands, const FramePlace& place) {
        if (valid_ && place == place_ && commands == commands_) {
            ++skipped_;
            return false;
        }
        return true;
    }

    // The frame was drawn and is on the screen now.
    void Presented(const std::vector<Command>& commands, const FramePlace& place) {
        commands_ = commands;
        place_ = place;
        valid_ = true;
        ++presented_;
    }

    // What's on screen is no longer known: hidden, a new surface, a new window.
    void Invalidate() { valid_ = false; }

    std::uint64_t Presented() const { return presented_; }
    std::uint64_t Skipped() const { return skipped_; }

private:
    std::vector<Command> commands_;
    FramePlace place_;
    bool valid_ = false;
    std::uint64_t presented_ = 0;
    std::uint64_t skipped_ = 0;
};

}  // namespace vicex::gta6
