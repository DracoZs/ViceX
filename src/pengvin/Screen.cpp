#include "pengvin/Screen.h"

#include <algorithm>
#include <cmath>
#include <system_error>
#include <utility>

#include "core/Lang.h"

namespace vicex::pengvin {

namespace {

pengvin_utf8_t Utf8(const std::string& text) {
    return {reinterpret_cast<const std::uint8_t*>(text.data()), text.size()};
}

struct Color {
    float r, g, b, a;
    explicit Color(brand::Rgba c) : r(c.r / 255.0f), g(c.g / 255.0f), b(c.b / 255.0f), a(c.a / 255.0f) {}
};

}  // namespace

Screen::Screen(const std::filesystem::path& images) {
    const auto add = [&](const char* name) {
        std::error_code error;
        const auto path = images / name;
        if (!std::filesystem::is_regular_file(path, error)) return -1;
        files_.push_back(path.u8string());
        return static_cast<int>(files_.size()) - 1;
    };
    icons_.fill(-1);
    for (std::size_t i = 0; i < gta6::kIconFiles.size(); ++i) {
        if (gta6::kIconFiles[i] != nullptr) icons_[i] = add(gta6::kIconFiles[i]);
    }
    headers_[static_cast<std::size_t>(Header::Hologram)] = add("menu-header.png");
    headers_[static_cast<std::size_t>(Header::Obsidian)] = add("menu-header-obsidian.png");
}

void Screen::Begin(const pengvin_overlay_t* surface) {
    surface_ = surface;
    if (surface->width != width_ || surface->height != height_) {
        scales_.clear();
        widths_.clear();
    }
    width_ = surface->width;
    height_ = surface->height;
    letters_.Begin();
}

// ---------- Letters PengVIn's font lacks ----------

void Screen::LoadFonts() {
    std::vector<std::string> codes;
    for (int i = 0; i < lang::Count(); ++i) codes.push_back(lang::Code(i));
    letters_.Load(std::move(codes));
}

int Screen::MenuLanguage(int wanted, std::string& why) {
    if (wanted == wanted_ || surface_ == nullptr) return wanted == wanted_ ? shown_ : wanted;
    if (wanted == 0 && letters_.Loading()) return 0;  // English doesn't wait for the fonts
    wanted_ = shown_ = wanted;
    own_ = false;
    widths_.clear();
    letters_.Language(lang::Code(wanted));
    if (wanted == 0) return 0;  // PengVIn's font, but for the other languages' names
    lang::Set(wanted);
    std::string sample;
    for (const char* text : {"Settings", "Language", "Vehicles", "Search", "Weather", "Weapons", "Menu language: {}", "Closes the menu",
                             "Every section and every option", "Waypoint"}) {
        sample += lang::Tr(text);
    }
    if (Letters::Works(*surface_) && letters_.Can(sample)) own_ = true;
    else if (!Letters::HostCan(sample)) {
        shown_ = 0;
        letters_.Language(lang::Code(0));
        why = "The menu stays in English instead of \"" + std::string(lang::Code(wanted)) + "\": ";
        if (!Letters::Works(*surface_)) why += "this PengVIn can't draw pieces of a picture";
        else if (letters_.Loading()) why += "the fonts are still being looked for";
        else if (!letters_.Trouble().empty()) why += letters_.Trouble();
        else why += "no font here has all its letters (for Chinese, Japanese and Korean, install Noto Sans CJK)";
    }
    return shown_;
}

// All of the menu in one font, or only what PengVIn's can't write: a name typed
// by the player, the languages' own names.
bool Screen::Own(const std::string& text) {
    return own_ || (!Letters::HostCan(text) && surface_ != nullptr && Letters::Works(*surface_) && letters_.Can(text));
}

// The menu's glows: pictures made once, in memory, white and see-through.
void Screen::MakeLights() {
    lightsMade_ = true;
    std::vector<std::uint8_t> rgba;
    for (const gta6::Light& light : gta6::kLights) {
        rgba.assign(static_cast<std::size_t>(light.width) * static_cast<std::size_t>(light.height) * 4, 255);
        for (int y = 0; y < light.height; ++y) {
            for (int x = 0; x < light.width; ++x) {
                const float a = light.alpha((static_cast<float>(x) + 0.5f) / static_cast<float>(light.width),
                                            (static_cast<float>(y) + 0.5f) / static_cast<float>(light.height));
                rgba[static_cast<std::size_t>(y * light.width + x) * 4 + 3] =
                    static_cast<std::uint8_t>(std::lround(std::clamp(a, 0.0f, 1.0f) * 255.0f));
            }
        }
        const auto w = static_cast<std::uint32_t>(light.width), h = static_cast<std::uint32_t>(light.height);
        const std::uint32_t id = surface_->canvas_create(surface_->ctx, w, h);
        if (id != 0 && surface_->canvas_update(surface_->ctx, id, rgba.data(), rgba.size(), w * 4) != 0) {
            lights_[static_cast<std::size_t>(light.icon)] = id;
        }
    }
}

// ---------- What the menu draws ----------

void Screen::Box(float x, float y, float w, float h, brand::Rgba color) {
    if (color.a == 0) return;
    // On whole pixels, so boxes that touch have no seam.
    const float x0 = std::round(x * width_), y0 = std::round(y * height_);
    const float x1 = std::round((x + w) * width_), y1 = std::round((y + h) * height_);
    if (x1 > x0 && y1 > y0) commands_.push_back({Command::Kind::Box, x0, y0, x1 - x0, y1 - y0, color});
}

void Screen::Line(float x1, float y1, float x2, float y2, float pixels, brand::Rgba color) {
    if (color.a != 0) {
        commands_.push_back({Command::Kind::Line, x1 * width_, y1 * height_, x2 * width_, y2 * height_, color, pixels});
    }
}

void Screen::Ring(float x, float y, float radius, float pixels, brand::Rgba color) {
    if (color.a != 0) {
        commands_.push_back({Command::Kind::Ring, x * width_, y * height_, radius * height_, 0.0f, color, pixels});
    }
}

// PengVIn sizes text by a scale of its own font: found once for each size, by
// measuring, as its own mods do.
float Screen::HostScale(float pixels) {
    const int key = static_cast<int>(std::lround(pixels * 10.0f));
    if (const auto it = scales_.find(key); it != scales_.end()) return it->second;
    static const std::string kSample = "The quick brown fox jumps over the lazy dog";
    constexpr float kSampleEm = 20.764f;  // its width, in heights of the text
    const float want = kSampleEm * pixels;
    float scale = std::clamp(pixels / 16.0f, 0.25f, 16.0f), best = scale, miss = INFINITY;
    for (int i = 0; i < 4; ++i) {
        const float width = Width(kSample, scale);
        if (!(width > 0.0f)) break;
        if (std::fabs(width - want) < miss) {
            miss = std::fabs(width - want);
            best = scale;
        }
        scale = std::clamp(scale * want / width, 0.25f, 16.0f);
    }
    return scales_[key] = best;
}

float Screen::Width(const std::string& text, float hostScale) {
    float w = 0.0f, h = 0.0f;
    surface_->measure(surface_->ctx, Utf8(text), hostScale, &w, &h);
    return std::isfinite(w) ? w : 0.0f;
}

float Screen::Measure(const std::string& text, float scale) {
    if (text.empty() || width_ <= 0.0f) return 0.0f;
    const float pixels = Pixels(scale);
    // Outside PengVIn's overlay callback there's nothing to measure with.
    if (surface_ == nullptr) return static_cast<float>(text.size()) * pixels * 0.5f / width_;
    const std::string key = std::to_string(static_cast<int>(std::lround(pixels * 10.0f))) + ":" + text;
    if (const auto it = widths_.find(key); it != widths_.end()) return it->second / width_;
    if (widths_.size() > 4000) widths_.clear();
    const float width = Own(text) ? letters_.Width(text, pixels) : Width(text, HostScale(pixels));
    widths_.emplace(key, width);
    return width / width_;
}

void Screen::Label(const std::string& text, float x, float y, float scale, brand::Rgba color, TextAlign align,
                   float rightEdge) {
    if (color.a == 0 || text.empty() || surface_ == nullptr) return;
    std::string shown = text;
    float width = Measure(text, scale);
    if (align == TextAlign::Left && rightEdge > x && width > rightEdge - x) {
        // Text that doesn't fit before the right edge ends in "...". Cut
        // between characters, never inside one.
        std::vector<std::size_t> ends;
        for (std::size_t i = 1; i <= text.size(); ++i) {
            if (i == text.size() || (static_cast<unsigned char>(text[i]) & 0xC0) != 0x80) ends.push_back(i);
        }
        std::size_t low = 0, high = ends.size();  // how many characters fit
        while (low < high) {
            const std::size_t middle = (low + high + 1) / 2;
            if (Measure(text.substr(0, ends[middle - 1]) + "...", scale) <= rightEdge - x) low = middle;
            else high = middle - 1;
        }
        shown = (low == 0 ? std::string() : text.substr(0, ends[low - 1])) + "...";
        width = Measure(shown, scale);
    }
    const float left = align == TextAlign::Left ? x : align == TextAlign::Center ? x - width / 2.0f : rightEdge - width;
    const bool own = Own(shown);
    commands_.push_back({Command::Kind::Text, left * width_, y * height_, 0.0f, 0.0f, color, own ? 0.0f : HostScale(Pixels(scale)), 0,
                         std::move(shown), own ? Pixels(scale) : 0.0f});
}

bool Screen::Has(Icon icon) const {
    const auto i = static_cast<std::size_t>(icon);
    if (i >= icons_.size()) return false;
    return icons_[i] >= 0 || icon >= Icon::FadeUp;
}

void Screen::Draw(Icon icon, float x, float y, float w, float h, brand::Rgba color) {
    const auto i = static_cast<std::size_t>(icon);
    if (color.a == 0 || !Has(icon)) return;
    float x0 = x * width_, y0 = y * height_, x1 = (x + w) * width_, y1 = (y + h) * height_;
    if (icon >= Icon::CornerTopLeft && icon <= Icon::CornerBottomRight) {
        // They meet boxes, so they line up with whole pixels too.
        x0 = std::round(x0);
        y0 = std::round(y0);
        x1 = std::round(x1);
        y1 = std::round(y1);
    }
    const bool light = icons_[i] < 0;
    commands_.push_back({light ? Command::Kind::Light : Command::Kind::Image, x0, y0, x1 - x0, y1 - y0, color, 0.0f,
                         static_cast<std::uint32_t>(light ? static_cast<int>(i) : icons_[i])});
}

bool Screen::DrawHeader(Header header, float x, float y, float w, float h, brand::Rgba tint) {
    const int file = headers_[static_cast<std::size_t>(header)];
    if (file < 0) return false;
    commands_.push_back({Command::Kind::Image, x * width_, y * height_, w * width_, h * height_, tint, 0.0f,
                         static_cast<std::uint32_t>(file)});
    return true;
}

void Screen::Replay() {
    if (surface_ == nullptr || commands_.empty()) return;
    if (!lightsMade_) MakeLights();
    const pengvin_overlay_t& s = *surface_;
    for (const Command& c : commands_) {
        const Color k(c.color);
        if (c.pixels > 0.0f) {
            letters_.Draw(s, c.text, c.x, c.y, c.pixels, c.color);
            continue;
        }
        letters_.Flush(s);  // in the menu's order: what comes next goes over it
        switch (c.kind) {
            case Command::Kind::Box: s.rect(s.ctx, c.x, c.y, c.w, c.h, k.r, k.g, k.b, k.a, 0.0f); break;
            case Command::Kind::Line: s.line(s.ctx, c.x, c.y, c.w, c.h, k.r, k.g, k.b, k.a, c.size); break;
            case Command::Kind::Ring: s.circle(s.ctx, c.x, c.y, c.w, k.r, k.g, k.b, k.a, c.size); break;
            case Command::Kind::Text: s.text(s.ctx, c.x, c.y, Utf8(c.text), c.size, k.r, k.g, k.b, k.a, 0); break;
            case Command::Kind::Image:
                s.image(s.ctx, Utf8(files_[c.image]), c.x, c.y, c.w, c.h, k.r, k.g, k.b, k.a);
                break;
            case Command::Kind::Light:
                if (lights_[c.image] != 0) s.canvas_draw(s.ctx, lights_[c.image], c.x, c.y, c.w, c.h, k.r, k.g, k.b, k.a);
                break;
        }
    }
    letters_.Flush(s);
}

}  // namespace vicex::pengvin
