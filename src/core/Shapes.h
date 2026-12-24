// Shapes the menu, the quick wheel and the prompts are drawn with.
#pragma once

#include "core/Brand.h"
#include "core/IGame.h"

namespace vicex {

// A rounded box: three rectangles and four quarter discs that never overlap,
// so it stays even when see-through. r is in screen heights.
inline void DrawRoundedBox(Canvas& game, float x, float y, float w, float h, float r, brand::Rgba color, float aspect,
                    bool roundTop = true, bool roundBottom = true) {
    const float rx = r / aspect;
    const float top = roundTop ? r : 0.0f;
    const float bottom = roundBottom ? r : 0.0f;
    game.DrawBox(x + rx, y, w - 2.0f * rx, h, color);
    game.DrawBox(x, y + top, rx, h - top - bottom, color);
    game.DrawBox(x + w - rx, y + top, rx, h - top - bottom, color);
    if (roundTop) {
        game.DrawIcon(Icon::CornerTopLeft, x, y, rx, r, color);
        game.DrawIcon(Icon::CornerTopRight, x + w - rx, y, rx, r, color);
    }
    if (roundBottom) {
        game.DrawIcon(Icon::CornerBottomLeft, x, y + h - r, rx, r, color);
        game.DrawIcon(Icon::CornerBottomRight, x + w - rx, y + h - r, rx, r, color);
    }
}

}  // namespace vicex
