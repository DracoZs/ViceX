// The menu's images: which file each comes from, and the lights ViceX makes in
// memory. Nothing here depends on Windows: src/pengvin uses it too.
#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

#include "core/IGame.h"

namespace vicex::gta6 {

inline constexpr std::size_t kIconCount = static_cast<std::size_t>(Icon::LineUp) + 1;

// Indexed by the Icon enum.
inline constexpr std::array<const char*, kIconCount> kIconFiles{
    nullptr, "ui-search.png", "ui-chevron.png", "ui-arrow-left.png", "ui-toggle-track.png",
    "ui-toggle-fill.png", "ui-toggle-knob.png", "ui-scanlines.png", "ui-star.png",
    "ui-mark.png",
    "ui-corner-top-left.png", "ui-corner-top-right.png", "ui-corner-bottom-left.png", "ui-corner-bottom-right.png",
    "ui-word-vice.png", "ui-word-x-under.png", "ui-word-x-over.png", "ui-glow.png",
    "ui-sec-favorites.png", "ui-sec-recent.png", "ui-sec-player.png", "ui-sec-vehicles.png",
    "ui-sec-weapons.png", "ui-sec-world.png", "ui-sec-teleport.png", "ui-sec-partner.png",
    "ui-sec-display.png", "ui-sec-settings.png", "ui-sec-active.png",
    "ui-sec-essentials.png", "ui-sec-missions.png", "ui-sec-tools.png",
    "ui-discord.png", "ui-github.png",
};

// How light falls off, 0 where it's brightest to 1 where it's gone: eased,
// so a glow has no visible edge.
inline float Falloff(float t) {
    if (t >= 1.0f) return 0.0f;
    const float u = 1.0f - std::max(0.0f, t);
    const float smooth = u * u * (3.0f - 2.0f * u);
    return smooth * smooth;  // flat where it's brightest and where it ends, like a soft light
}
inline float Corner(float du, float dv) { return Falloff(std::sqrt(du * du + dv * dv)); }

struct Light {
    Icon icon;
    int width, height;
    float (*alpha)(float, float);
};
// Sized for the largest they're drawn at, so they're only scaled down.
inline constexpr Light kLights[] = {
    {Icon::FadeUp, 8, 96, [](float, float v) { return Falloff(1.0f - v); }},
    {Icon::FadeDown, 8, 96, [](float, float v) { return Falloff(v); }},
    {Icon::FadeLeft, 96, 8, [](float u, float) { return Falloff(1.0f - u); }},
    {Icon::FadeRight, 96, 8, [](float u, float) { return Falloff(u); }},
    {Icon::SoftTopLeft, 96, 96, [](float u, float v) { return Corner(1.0f - u, 1.0f - v); }},
    {Icon::SoftTopRight, 96, 96, [](float u, float v) { return Corner(u, 1.0f - v); }},
    {Icon::SoftBottomLeft, 96, 96, [](float u, float v) { return Corner(1.0f - u, v); }},
    {Icon::SoftBottomRight, 96, 96, [](float u, float v) { return Corner(u, v); }},
    {Icon::Disc, 128, 128, [](float u, float v) { return Corner(2.0f * u - 1.0f, 2.0f * v - 1.0f); }},
    {Icon::Line, 256, 4, [](float u, float) { return Falloff(std::fabs(2.0f * u - 1.0f)); }},
    {Icon::LineUp, 4, 256, [](float, float v) { return Falloff(std::fabs(2.0f * v - 1.0f)); }},
};

}  // namespace vicex::gta6
