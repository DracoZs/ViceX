#include "core/Holo.h"

#include <algorithm>
#include <cmath>

namespace vicex::holo {

namespace {

constexpr float kSplit = 0.0007f;        // color split offset, in screen widths
constexpr float kSweepBand = 0.06f;      // height of the passing band of light

using brand::Fade;
using brand::Rgba;

}  // namespace

void DrawFrame(Canvas& game, const Style& style, float x, float y, float width, float height,
               float alpha, float aspect) {
    const float lineX = kLine / aspect;  // vertical lines, same thickness on screen
    auto edge = [&](float inset, float strength) {
        const Rgba c = Fade(style.tint, std::min(1.0f, alpha * strength * style.glow));
        const float ix = inset / aspect;
        game.DrawBox(x - ix, y - inset, width + 2.0f * ix, kLine, c);                    // top
        game.DrawBox(x - ix, y + height + inset - kLine, width + 2.0f * ix, kLine, c);    // bottom
        game.DrawBox(x - ix, y - inset, lineX, height + 2.0f * inset, c);                 // left
        game.DrawBox(x + width + ix - lineX, y - inset, lineX, height + 2.0f * inset, c);  // right
    };
    edge(kLine, 0.18f);  // glow
    edge(0.0f, 0.55f);   // edge
}

void DrawBrackets(Canvas& game, const Style& style, float x, float y, float width, float height,
                  Rgba color, float alpha, float aspect, float size) {
    if (!style.brackets) return;
    const Rgba c = Fade(color, alpha);
    const float thick = kLine * 1.8f;
    const float thickX = thick / aspect;
    const float armX = size / aspect;  // horizontal arm, same length on screen
    const float right = x + width;
    const float bottom = y + height;
    // Top left, top right, bottom left, bottom right.
    game.DrawBox(x, y, armX, thick, c);
    game.DrawBox(x, y, thickX, size, c);
    game.DrawBox(right - armX, y, armX, thick, c);
    game.DrawBox(right - thickX, y, thickX, size, c);
    game.DrawBox(x, bottom - thick, armX, thick, c);
    game.DrawBox(x, bottom - size, thickX, size, c);
    game.DrawBox(right - armX, bottom - thick, armX, thick, c);
    game.DrawBox(right - thickX, bottom - size, thickX, size, c);
}

void DrawLabel(Canvas& game, const Style& style, const std::string& text, float x, float y,
               float scale, Rgba color, TextAlign align, float rightEdge) {
    if (style.colorSplit) {
        const float a = static_cast<float>(color.a) / 255.0f;
        game.DrawLabel(text, x + kSplit, y, scale, Fade(brand::kChromaCyan, a * 0.35f), align,
                       rightEdge + kSplit);
        game.DrawLabel(text, x - kSplit, y, scale, Fade(brand::kChromaPink, a * 0.35f), align,
                       rightEdge - kSplit);
    }
    game.DrawLabel(text, x, y, scale, color, align, rightEdge);
}

void DrawScan(Canvas& game, const Style& style, float x, float y, float width, float height,
              float alpha, double nowMs) {
    if (style.scanlines) {
        game.DrawIcon(Icon::Scanlines, x, y, width, height, Fade(style.tint, alpha * 0.07f));
    }
    if (!style.sweep) return;

    // The band enters above the area, crosses it, and leaves below.
    const float t = static_cast<float>(std::fmod(nowMs, static_cast<double>(brand::kHoloSweepMs)) /
                                       brand::kHoloSweepMs);
    const float bandTop = y - kSweepBand + t * (height + kSweepBand);
    const float top = std::max(y, bandTop);
    const float bottom = std::min(y + height, bandTop + kSweepBand);
    if (bottom > top) game.DrawBox(x, top, width, bottom - top, Fade(style.tint, alpha * 0.05f * style.glow));
}

float Flicker(const Style& style, double nowMs, float progress) {
    if (!style.flicker || progress >= 0.999f) return 1.0f;
    // A cheap repeatable "random" value per flicker step.
    const double step = std::floor(nowMs / brand::kHoloFlickerMs);
    const double noise = std::sin(step * 12.9898) * 43758.5453;
    const double fraction = noise - std::floor(noise);
    return fraction > 0.35 ? 1.0f : 0.45f;
}

}  // namespace vicex::holo
