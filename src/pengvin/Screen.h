// Draws ViceX on PengVIn's overlay. PengVIn asks for a picture every frame of
// the game, which can be more often than the menu needs to think: the menu's
// drawing is kept as a list, and the frames in between only replay it.
#pragma once

#include <array>
#include <cstdint>
#include <filesystem>
#include <string>
#include <unordered_map>
#include <vector>

#include "core/IGame.h"
#include "gta6/MenuImages.h"
#include "pengvin/Letters.h"
#include "pengvin_mod.h"

namespace vicex::pengvin {

class Screen {
public:
    explicit Screen(const std::filesystem::path& images);

    void LoadFonts();                        // once the languages are known
    bool FontsLoading() const { return letters_.Loading(); }
    // The language to show for the one the player has: itself, or English when
    // its letters can't be drawn; `why` then says it, once, for the log.
    int MenuLanguage(int wanted, std::string& why);

    void Begin(const pengvin_overlay_t* surface);  // PengVIn's overlay callback starts
    void Clear() { commands_.clear(); }            // a new menu frame
    void Replay();
    void End() { surface_ = nullptr; }
    bool Empty() const { return commands_.empty(); }

    float AspectRatio() const { return height_ > 0.0f ? width_ / height_ : 16.0f / 9.0f; }
    void Box(float x, float y, float w, float h, brand::Rgba color);
    void Line(float x1, float y1, float x2, float y2, float pixels, brand::Rgba color);
    void Ring(float x, float y, float radius, float pixels, brand::Rgba color);  // radius: of the screen's height
    void Label(const std::string& text, float x, float y, float scale, brand::Rgba color, TextAlign align, float rightEdge);
    float Measure(const std::string& text, float scale);
    void Draw(Icon icon, float x, float y, float w, float h, brand::Rgba color);
    bool DrawHeader(Header header, float x, float y, float w, float h, brand::Rgba tint);
    bool Has(Icon icon) const;

private:
    struct Command {
        enum class Kind { Box, Line, Ring, Text, Image, Light } kind;
        float x, y, w, h;
        brand::Rgba color;
        float size = 0.0f;       // a line's pixels, a text's scale
        std::uint32_t image = 0; // which file or light
        std::string text;
        float pixels = 0.0f;     // a text in the player's own fonts: its height
    };

    float Pixels(float scale) const { return scale * 0.0675f * height_; }
    float HostScale(float pixels);
    float Width(const std::string& text, float hostScale);
    void MakeLights();
    bool Own(const std::string& text);  // written with the player's own fonts

    const pengvin_overlay_t* surface_ = nullptr;
    float width_ = 0.0f, height_ = 0.0f;
    std::vector<Command> commands_;
    std::vector<std::string> files_;                          // full paths, as PengVIn takes them
    std::array<int, gta6::kIconCount> icons_{};               // into files_, or -1
    std::array<int, 2> headers_{-1, -1};
    std::array<std::uint32_t, gta6::kIconCount> lights_{};    // PengVIn's canvases
    bool lightsMade_ = false;
    Letters letters_;
    int wanted_ = -1, shown_ = 0;                             // languages: the player's, and the one drawn
    bool own_ = false;                                        // all of it in the player's own fonts
    std::unordered_map<int, float> scales_;                   // by a text's pixels, times ten
    std::unordered_map<std::string, float> widths_;
};

}  // namespace vicex::pengvin
