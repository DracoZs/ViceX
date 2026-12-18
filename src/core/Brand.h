// ViceX brand: colors and animation timings.
// Game-independent: there are no natives here. Each game adapter turns
// these values into its own draw calls.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace vicex::brand {

struct Rgba {
    std::uint8_t r = 0, g = 0, b = 0, a = 255;
};

constexpr bool operator==(const Rgba& x, const Rgba& y) {
    return x.r == y.r && x.g == y.g && x.b == y.b && x.a == y.a;
}
constexpr bool operator!=(const Rgba& x, const Rgba& y) { return !(x == y); }

// Base
inline constexpr Rgba kBackground {0x1F, 0x1F, 0x1E, 235};  // overlays, slightly see-through
inline constexpr Rgba kPanel      {0x2C, 0x2C, 0x2A, 245};
inline constexpr Rgba kText       {0xEE, 0xF4, 0xFF, 255};  // selected option, titles
inline constexpr Rgba kTextIdle   {0xB9, 0xC7, 0xE2, 255};  // options that are not selected
inline constexpr Rgba kTextMuted  {0x7E, 0x8E, 0xAE, 255};  // hints, counter

// Hologram: everything is glass and light. The game shows through the panels.
inline constexpr Rgba kGlass      {0x0A, 0x10, 0x26, 170};  // panel tint
inline constexpr Rgba kHolo       {0xA8, 0xC8, 0xFF, 255};  // edges, separators, scanlines
inline constexpr Rgba kHoloBright {0xC9, 0xDC, 0xFF, 255};  // materialize beam, scrollbar thumb
inline constexpr Rgba kChromaCyan {0x4F, 0xE3, 0xFF, 255};  // color split behind bright text
inline constexpr Rgba kChromaPink {0xB0, 0x6B, 0xFF, 255};
inline constexpr Rgba kLilac      {0xAF, 0xA9, 0xEC, 255};  // outer V of the logo
inline constexpr Rgba kAccent     {0x7F, 0x77, 0xDD, 255};  // brand violet

// One accent per category (reactive mode)
inline constexpr Rgba kPlayer     {0x7F, 0x77, 0xDD, 255};
inline constexpr Rgba kVehicles   {0x1D, 0x9E, 0x75, 255};
inline constexpr Rgba kWeapons    {0xD8, 0x5A, 0x30, 255};
inline constexpr Rgba kWorld      {0xEF, 0x9F, 0x27, 255};
inline constexpr Rgba kTeleport   {0x37, 0x8A, 0xDD, 255};
inline constexpr Rgba kFavorites  {0xF4, 0xC4, 0x52, 255};  // also the favorite star
inline constexpr Rgba kRecent     {0x6F, 0xC3, 0xDF, 255};
inline constexpr Rgba kPartner    {0xC1, 0x5C, 0xE0, 255};
inline constexpr Rgba kDisplay    {0xD4, 0x53, 0x7E, 255};
inline constexpr Rgba kSettings   {0xAF, 0xA9, 0xEC, 255};
inline constexpr Rgba kPink       {0xD4, 0x53, 0x7E, 255};  // extra choice for the fixed accent

// Obsidian's panel and the text steps over it (Menu.cpp draws with them;
// core_tests ThemesStayReadable checks their contrast, REQ-UX-007).
inline constexpr Rgba kObsidianPanel {15, 18, 40, 236};    // a touch see-through
inline constexpr Rgba kObsidianLabel {172, 180, 213, 255}; // options that aren't selected
inline constexpr Rgba kObsidianValue {146, 154, 192, 255}; // values on rows that aren't selected
inline constexpr Rgba kObsidianArrow {90, 98, 142, 255};   // arrows on rows that aren't selected (3:1 at least)
inline constexpr Rgba kObsidianHelp  {146, 157, 190, 255};

// Chase mode: alternates while the player is wanted
inline constexpr Rgba kChaseRed   {0xE2, 0x4B, 0x4A, 255};
inline constexpr Rgba kChaseBlue  {0x37, 0x8A, 0xDD, 255};

// Timings in milliseconds
inline constexpr int kOpenMs           = 250;   // menu slides and fades in
inline constexpr int kHighlightSlideMs = 280;   // selection highlight glides to the new row
inline constexpr int kColorFadeMs      = 350;   // accent blends to a new color
inline constexpr int kChaseFadeMs      = 120;   // faster blend while chasing
inline constexpr int kSubmenuSlideMs   = 250;   // submenu list slides in
inline constexpr int kToggleMs         = 250;   // switch knob
inline constexpr int kChaseFlashMs     = 350;   // red/blue swap while wanted
inline constexpr int kToastMs          = 2400;  // notification lifetime
inline constexpr int kHoloSweepMs      = 4200;  // a band of light passes over the menu
inline constexpr int kHoloFlickerMs    = 45;    // flicker step while the menu materializes

// Smooth ease-out, close to cubic-bezier(.2,.8,.2,1). t goes from 0 to 1.
// WCAG's contrast ratio of two opaque colors, 1 to 21: text wants 4.5,
// marks and icons 3.
inline double ContrastRatio(Rgba a, Rgba b) {
    auto channel = [](std::uint8_t v) {
        const double c = v / 255.0;
        return c <= 0.03928 ? c / 12.92 : std::pow((c + 0.055) / 1.055, 2.4);
    };
    auto luminance = [&](Rgba c) { return 0.2126 * channel(c.r) + 0.7152 * channel(c.g) + 0.0722 * channel(c.b); };
    const double la = luminance(a), lb = luminance(b);
    return (std::max(la, lb) + 0.05) / (std::min(la, lb) + 0.05);
}

inline float EaseOut(float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    const float u = 1.0f - t;
    return 1.0f - u * u * u;
}

inline float Lerp(float a, float b, float t) {
    return a + (b - a) * std::clamp(t, 0.0f, 1.0f);
}

inline Rgba Lerp(const Rgba& a, const Rgba& b, float t) {
    auto mix = [t](std::uint8_t x, std::uint8_t y) {
        return static_cast<std::uint8_t>(Lerp(static_cast<float>(x), static_cast<float>(y), t) + 0.5f);
    };
    return {mix(a.r, b.r), mix(a.g, b.g), mix(a.b, b.b), mix(a.a, b.a)};
}

// Multiplies a color's alpha, for fading whole elements in and out.
inline Rgba Fade(Rgba color, float alpha) {
    color.a = static_cast<std::uint8_t>(std::clamp(color.a * alpha, 0.0f, 255.0f));
    return color;
}

}  // namespace vicex::brand
