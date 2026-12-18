// Hologram drawing helpers: glass panels with glowing edges, HUD corner
// brackets, scanlines, a passing band of light, and text with a faint color
// split, like a projected image. Everything goes through IGame, and every
// effect follows a Style the player can change in Settings > Hologram.
#pragma once

#include <cstdint>
#include <string>

#include "core/Brand.h"
#include "core/IGame.h"

namespace vicex::holo {

// Line thickness, in fractions of the screen height (about 1.3 px at 1080p).
inline constexpr float kLine = 0.0012f;

struct Style {
    brand::Rgba tint = brand::kHolo;          // edges, separators, scanlines
    brand::Rgba headerTint{255, 255, 255, 255};  // multiplies the header image
    std::uint8_t glassAlpha = brand::kGlass.a;   // 0 clear to 255 solid
    float glow = 1.0f;                        // edge and selection strength
    bool scanlines = true;
    bool sweep = true;                        // band of light passing over
    bool colorSplit = true;                   // cyan/violet copies behind bright text
    bool flicker = true;                      // when materializing
    bool brackets = true;                     // HUD corner marks

    brand::Rgba Glass() const { return {brand::kGlass.r, brand::kGlass.g, brand::kGlass.b, glassAlpha}; }
};

// A crisp edge with a soft glow outside it.
void DrawFrame(Canvas& game, const Style& style, float x, float y, float width, float height,
               float alpha, float aspect);

// L-shaped marks on the four corners. size is the arm length, in screen heights.
void DrawBrackets(Canvas& game, const Style& style, float x, float y, float width, float height,
                  brand::Rgba color, float alpha, float aspect, float size = 0.014f);

// A label with cyan and violet copies slightly offset behind it.
void DrawLabel(Canvas& game, const Style& style, const std::string& text, float x, float y,
               float scale, brand::Rgba color, TextAlign align, float rightEdge);

// Scanlines over an area plus a soft band of light that travels down it once,
// `sinceMs` after the area appeared (negative: no band). Nothing loops, so a
// still panel draws the same frame and costs nothing (see Overlay's PresentGate).
void DrawScan(Canvas& game, const Style& style, float x, float y, float width, float height,
              float alpha, double sinceMs);

// 1 once a panel has settled; while it materializes (progress below 1) it
// flickers between dim and full, like a projector warming up.
float Flicker(const Style& style, double nowMs, float progress);

}  // namespace vicex::holo
