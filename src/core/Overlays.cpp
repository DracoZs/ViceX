#include "core/Overlays.h"

#include <cmath>
#include <cstdio>
#include <string>

#include "core/Holo.h"
#include "core/Lang.h"

namespace vicex {

namespace {

constexpr double kFpsWindowMs = 500.0;
constexpr float kMetersPerSecondToKmh = 3.6f;
constexpr float kMetersPerSecondToMph = 2.23694f;

// Speedometer, bottom right.
constexpr float kSpeedWidth = 0.11f;
constexpr float kSpeedHeight = 0.075f;
constexpr float kSpeedX = 1.0f - 0.02f - kSpeedWidth;
constexpr float kSpeedY = 0.82f;

using brand::Rgba;

// A small hologram panel: glass, glowing edge, corner marks.
void DrawPanel(IGame& game, const holo::Style& style, float x, float y, float width, float height,
               Rgba accent, double /*nowMs*/,
               float aspect) {
    game.DrawBox(x, y, width, height, style.Glass());
    holo::DrawScan(game, style, x, y, width, height, 1.0f, -1.0);  // HUD panels stay still
    holo::DrawFrame(game, style, x, y, width, height, 0.8f, aspect);
    holo::DrawBrackets(game, style, x, y, width, height, accent, 1.0f, aspect, 0.008f);
}

}  // namespace

// Counts frames finished since the window started, so the frame that opens a
// window isn't counted twice.
void Overlays::CountFrame(double nowMs) {
    if (windowStartMs_ < 0.0) {
        windowStartMs_ = nowMs;
        return;
    }
    ++framesInWindow_;
    const double elapsed = nowMs - windowStartMs_;
    if (elapsed >= kFpsWindowMs) {
        fps_ = static_cast<float>(framesInWindow_ * 1000.0 / elapsed);
        framesInWindow_ = 0;
        windowStartMs_ = nowMs;
    }
}

void Overlays::Draw(IGame& game, double nowMs, brand::Rgba accent) {
    CountFrame(nowMs);
    const float aspect = game.AspectRatio();

    if (speedometer) {
        const float speed = game.VehicleSpeed();
        if (speed >= 0.0f) {
            const float value = speed * (useMph ? kMetersPerSecondToMph : kMetersPerSecondToKmh);
            const int shown = static_cast<int>(std::lround(value));
            const float right = kSpeedX + kSpeedWidth - 0.009f;
            DrawPanel(game, style, kSpeedX, kSpeedY, kSpeedWidth, kSpeedHeight, accent, nowMs, aspect);
            holo::DrawLabel(game, style, std::to_string(shown), right, kSpeedY + 0.004f, 0.75f, brand::kText,
                            TextAlign::Right, right);
            game.DrawLabel(useMph ? "mph" : "km/h", kSpeedX + 0.012f, kSpeedY + 0.045f, 0.3f,
                           brand::kTextMuted, TextAlign::Left, right);
            game.DrawBox(kSpeedX + 0.012f, kSpeedY + 0.040f, 0.022f, 0.0018f, accent);
        }
    }

    if (coordinates) {
        Vec3 p;
        if (game.PlayerPosition(p)) {
            char text[96];
            std::snprintf(text, sizeof(text), "X %.1f    Y %.1f    Z %.1f", p.x, p.y, p.z);
            DrawPanel(game, style, 0.5f - 0.11f, 0.01f, 0.22f, 0.032f, accent, nowMs, aspect);
            game.DrawLabel(text, 0.5f, 0.015f, 0.3f, brand::kText, TextAlign::Center, 1.0f);
        }
    }

    if (fps) {
        char text[32];
        const float gameFps = game.GameFps();
        std::snprintf(text, sizeof(text), lang::Tr("%d FPS").c_str(), static_cast<int>(std::lround(gameFps >= 0.0f ? gameFps : fps_)));
        DrawPanel(game, style, 0.02f, 0.01f, 0.06f, 0.032f, accent, nowMs, aspect);
        game.DrawLabel(text, 0.05f, 0.015f, 0.3f, brand::kText, TextAlign::Center, 0.08f);
    }
}

}  // namespace vicex
