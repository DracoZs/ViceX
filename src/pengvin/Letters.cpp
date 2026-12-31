#include "pengvin/Letters.h"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <exception>
#include <utility>

namespace vicex::pengvin {

namespace {

// Drawing a letter for the first time takes a moment. A page full of new ones
// is spread over a few pictures, so the game never waits for it.
constexpr double kNewLettersMs = 1.0;

double NowMsReal() {
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();
}

// The character at `i`, which moves past it; a broken one gives U+FFFD.
char32_t Next(const std::string& s, std::size_t& i) {
    const auto byte = [&](std::size_t at) { return static_cast<unsigned char>(s[at]); };
    const unsigned char first = byte(i++);
    if (first < 0x80) return first;
    const int more = first >= 0xF0 && first < 0xF8 ? 3 : first >= 0xE0 ? 2 : first >= 0xC2 ? 1 : 0;
    if (more == 0 || first >= 0xF8) return 0xFFFD;
    char32_t c = first & (0x3Fu >> more);
    for (int k = 0; k < more; ++k) {
        if (i >= s.size() || (byte(i) & 0xC0) != 0x80) return 0xFFFD;
        c = (c << 6) | (byte(i++) & 0x3Fu);
    }
    return c < 0x110000 && !(c >= 0xD800 && c < 0xE000) ? c : 0xFFFD;
}

}  // namespace

Letters::~Letters() {
    if (finder_.joinable()) finder_.join();
}

void Letters::Load(std::vector<std::string> languages) {
    const auto find = [this, languages = std::move(languages)] {
        try {
            if (fonts_.Open(g_fontSource.freetype, why_)) lists_ = g_fontSource.find(languages, why_);
        } catch (const std::exception& e) {
            lists_.clear();
            why_ = e.what();
        }
        loaded_.store(true, std::memory_order_release);
    };
#ifdef _WIN32
    find();  // the tests: nothing to wait for
#else
    finder_ = std::thread(find);
#endif
}

void Letters::Language(const std::string& code) {
    if (Loading()) return;
    const auto it = lists_.find(code);
    fonts_.Use(it != lists_.end() ? it->second : lists_.empty() ? std::vector<FontFile>{} : lists_.begin()->second);
}

bool Letters::Can(const std::string& text) {
    if (Loading() || lists_.empty()) return false;
    for (std::size_t i = 0; i < text.size();) {
        if (fonts_.Find(Next(text, i)).face < 0) return false;
    }
    return true;
}

bool Letters::HostCan(const std::string& text) {
    for (std::size_t i = 0; i < text.size();) {
        const char32_t c = Next(text, i);
        if (c >= 0x7F && c != 0xB0 && c != 0xB5 && c != 0xB7 && c != 0xD7 && c != 0x2013) return false;  // ° µ · × –
    }
    return true;
}

bool Letters::Works(const pengvin_overlay_t& surface) {
    return surface.size >= offsetof(pengvin_overlay_t, draw_mesh) + sizeof(surface.draw_mesh) && surface.draw_mesh != nullptr &&
           surface.canvas_create != nullptr && surface.canvas_update_rect != nullptr;
}

void Letters::Begin() { spentMs_ = 0.0; }

float Letters::Width(const std::string& text, float pixels) {
    float width = 0.0f;
    for (std::size_t i = 0; i < text.size();) width += fonts_.Find(Next(text, i)).advance * pixels;
    return width;
}

bool Letters::Room(const pengvin_overlay_t& surface, int width, int height, Placed& at) {
    if (width > kSheet || height > kSheet) return false;
    for (;;) {
        Sheet& sheet = sheets_[static_cast<std::size_t>(current_)];
        if (sheet.canvas == 0) {
            sheet.canvas = surface.canvas_create(surface.ctx, kSheet, kSheet);
            if (sheet.canvas == 0) return false;
        }
        if (sheet.x + width > kSheet) {
            sheet.x = 0;
            sheet.y += sheet.row;
            sheet.row = 0;
        }
        if (sheet.y + height <= kSheet) {
            at.sheet = current_;
            at.x = sheet.x;
            at.y = sheet.y;
            sheet.x += width;
            sheet.row = std::max(sheet.row, height);
            return true;
        }
        if (current_ + 1 == kSheets) {
            // All full, after many languages or sizes: from the start again.
            // What's gathered goes out first, with the letters it was made of.
            Flush(surface);
            placed_.clear();
            for (Sheet& each : sheets_) each.x = each.y = each.row = 0;
            current_ = 0;
        } else {
            ++current_;
        }
    }
}

// Null when the letter has to wait for the next picture, or can't be drawn.
const Letters::Placed* Letters::Place(const pengvin_overlay_t& surface, const Letter& letter, int size) {
    if (letter.face < 0) return nullptr;
    const std::uint64_t key = static_cast<std::uint64_t>(letter.glyph) | static_cast<std::uint64_t>(letter.face) << 32 |
                              static_cast<std::uint64_t>(size) << 48;
    if (const auto it = placed_.find(key); it != placed_.end()) return &it->second;
    if (spentMs_ >= kNewLettersMs) return nullptr;
    const double began = NowMsReal();
    Placed at;
    Bitmap bitmap;
    if (fonts_.Render(letter, static_cast<float>(size) / 4.0f, bitmap) && bitmap.width > 0) {
        // With an empty edge, so a neighbour never shows.
        const int width = bitmap.width + 2, height = bitmap.height + 2;
        if (!Room(surface, width, height, at)) return nullptr;
        pixels_.assign(static_cast<std::size_t>(width) * static_cast<std::size_t>(height) * 4, 255);
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                const bool inside = x > 0 && y > 0 && x <= bitmap.width && y <= bitmap.height;
                pixels_[static_cast<std::size_t>(y * width + x) * 4 + 3] =
                    inside ? bitmap.coverage[static_cast<std::size_t>((y - 1) * bitmap.width + x - 1)] : std::uint8_t{0};
            }
        }
        surface.canvas_update_rect(surface.ctx, sheets_[static_cast<std::size_t>(at.sheet)].canvas, static_cast<std::uint32_t>(at.x),
                                   static_cast<std::uint32_t>(at.y), static_cast<std::uint32_t>(width), static_cast<std::uint32_t>(height),
                                   pixels_.data(), pixels_.size(), static_cast<std::uint32_t>(width) * 4);
        at.width = width;
        at.height = height;
        at.left = bitmap.left - 1;
        at.top = bitmap.top + 1;
    }
    spentMs_ += NowMsReal() - began;
    return &(placed_[key] = at);
}

void Letters::Draw(const pengvin_overlay_t& surface, const std::string& text, float x, float y, float pixels, brand::Rgba color) {
    const int size = std::clamp(static_cast<int>(std::lround(pixels * 4.0f)), 16, 1024);
    // PengVIn's text starts at the top of its capitals: this one's go on the same line.
    const float baseline = std::round(y) + std::round(pixels * 0.78f);
    const float r = color.r / 255.0f, g = color.g / 255.0f, b = color.b / 255.0f, a = color.a / 255.0f;
    float pen = std::round(x);
    for (std::size_t i = 0; i < text.size();) {
        const Letter& letter = fonts_.Find(Next(text, i));
        const Placed* const at = Place(surface, letter, size);
        if (at != nullptr && at->sheet >= 0) {
            Sheet& sheet = sheets_[static_cast<std::size_t>(at->sheet)];
            const float x0 = std::round(pen) + static_cast<float>(at->left), y0 = baseline - static_cast<float>(at->top);
            const float x1 = x0 + static_cast<float>(at->width), y1 = y0 + static_cast<float>(at->height);
            constexpr float kOne = 1.0f / kSheet;
            const float u0 = static_cast<float>(at->x) * kOne, v0 = static_cast<float>(at->y) * kOne;
            const float u1 = static_cast<float>(at->x + at->width) * kOne, v1 = static_cast<float>(at->y + at->height) * kOne;
            const auto first = static_cast<std::uint32_t>(sheet.corners.size());
            sheet.corners.push_back({x0, y0, u0, v0, r, g, b, a});
            sheet.corners.push_back({x1, y0, u1, v0, r, g, b, a});
            sheet.corners.push_back({x1, y1, u1, v1, r, g, b, a});
            sheet.corners.push_back({x0, y1, u0, v1, r, g, b, a});
            for (const std::uint32_t k : {0u, 1u, 2u, 0u, 2u, 3u}) sheet.order.push_back(first + k);
        }
        pen += letter.advance * pixels;
    }
}

void Letters::Flush(const pengvin_overlay_t& surface) {
    for (Sheet& sheet : sheets_) {
        if (sheet.order.empty()) continue;
        surface.draw_mesh(surface.ctx, sheet.canvas, sheet.corners.data(), sheet.corners.size(), sheet.order.data(), sheet.order.size());
        sheet.corners.clear();
        sheet.order.clear();
    }
}

}  // namespace vicex::pengvin
