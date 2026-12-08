// Small readouts drawn on top of the game: speedometer, coordinates and
// frame rate. Like the menu, they only draw through IGame.
#pragma once

#include "core/Brand.h"
#include "core/Holo.h"
#include "core/IGame.h"

namespace vicex {

class Overlays {
public:
    void Draw(IGame& game, double nowMs, brand::Rgba accent);
    float Fps() const { return fps_; }

    bool speedometer = false;
    bool useMph = false;
    bool coordinates = false;
    bool fps = false;
    holo::Style style;  // matches the menu

private:
    void CountFrame(double nowMs);

    float fps_ = 0.0f;
    double windowStartMs_ = -1.0;
    int framesInWindow_ = 0;
};

}  // namespace vicex
