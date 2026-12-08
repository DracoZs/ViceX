// Draws on another canvas at a different size. The menu is laid out at its
// full size; this scales everything it draws (boxes, text, images and
// measurements) around one point, the menu's corner on the screen's edge,
// so a smaller menu stays where a bigger one was. Settings > Menu size.
//
// `xScale` stretches it sideways: the menu is laid out for a 16:9 screen,
// where its text (sized by the screen's height) fits its rows, and drawn on
// any other at the same size against the screen's height, so its text fits
// on 4:3, 16:10 and ultrawide screens too. AspectRatio is then the layout's
// (16:9), which keeps icons square.
#pragma once

#include <string>

#include "core/IGame.h"

namespace vicex {

class ScaledCanvas final : public Canvas {
public:
    ScaledCanvas(Canvas& target, float originX, float originY, float scale, float xScale = 1.0f)
        : target_(target),
          originX_(originX),
          originY_(originY),
          scale_(scale > 0.0f ? scale : 1.0f),
          xScale_(xScale > 0.0f ? xScale : 1.0f) {}

    float AspectRatio() override { return target_.AspectRatio() * xScale_; }
    void DrawBox(float x, float y, float width, float height, brand::Rgba color) override {
        target_.DrawBox(X(x), Y(y), width * scale_ * xScale_, height * scale_, color);
    }
    void DrawLabel(const std::string& text, float x, float y, float scale, brand::Rgba color, TextAlign align,
                   float rightEdge) override {
        target_.DrawLabel(text, X(x), Y(y), scale * scale_, color, align, X(rightEdge));
    }
    // In the menu's own, unscaled units, like every position it passes in.
    float MeasureLabel(const std::string& text, float scale) override {
        return target_.MeasureLabel(text, scale * scale_) / (scale_ * xScale_);
    }
    void DrawIcon(Icon icon, float x, float y, float width, float height, brand::Rgba color) override {
        target_.DrawIcon(icon, X(x), Y(y), width * scale_ * xScale_, height * scale_, color);
    }
    bool DrawHeaderImage(Header header, float x, float y, float width, float height, brand::Rgba tint) override {
        return target_.DrawHeaderImage(header, X(x), Y(y), width * scale_ * xScale_, height * scale_, tint);
    }
    bool HasIcon(Icon icon) override { return target_.HasIcon(icon); }

private:
    float X(float x) const { return originX_ + (x - originX_) * scale_ * xScale_; }
    float Y(float y) const { return originY_ + (y - originY_) * scale_; }

    Canvas& target_;
    float originX_;
    float originY_;
    float scale_;
    float xScale_;
};

}  // namespace vicex
