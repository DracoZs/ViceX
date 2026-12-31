// Draws ViceX over GTA VI's window in darner. The game draws itself through
// darner's Direct3D 12 and there is no script loader to draw with, so ViceX
// gets its own see-through window on top of the game: click-through, never
// focused, and only as big as what was drawn this frame. Everything is drawn
// with GDI+, which comes with Windows.
//
// Positions and sizes are fractions of the game's client area, as in Canvas.
#pragma once

#include <windows.h>

#include <cstdio>
#include <filesystem>
#include <cstdint>
#include <map>
#include <memory>
#include <tuple>
#include <string>
#include <vector>

#include "core/Brand.h"
#include "core/IGame.h"
#include "gta6/OverlayFrame.h"

namespace Gdiplus {
class Bitmap;
class Font;
class FontFamily;
class Graphics;
class StringFormat;
}  // namespace Gdiplus

namespace vicex::gta6 {

std::string Narrow(const std::wstring& text);  // below

class Overlay {
public:
    Overlay();
    ~Overlay();
    Overlay(const Overlay&) = delete;
    Overlay& operator=(const Overlay&) = delete;

    // Finds the game's window (the largest visible window of this process)
    // and follows it. False while there is none yet, as when darner is still
    // starting the game.
    bool Track();
    HWND GameWindow() const { return game_; }
    // Whether the game has its window yet, whoever asks.
    static bool GameHasWindow();
    // Whether the player is looking at the game: its window, or a ViceX window
    // in front of it, has the keyboard.
    bool GameInFront() const;
    float AspectRatio() const;

    // An image file (PNG), loaded once. Returns its handle, or -1 if it can't be read.
    int LoadImageFile(const std::filesystem::path& file);
    int LoadImageBytes(const std::vector<std::uint8_t>& bytes);  // the same, of a file already in memory

    // Another file in the place of one already loaded. False when it can't be read: the old one stays.
    bool ReloadImageFile(int handle, const std::filesystem::path& file);
    bool ReloadImageBytes(int handle, const std::vector<std::uint8_t>& bytes);
    // The middle of the game's window as it is on the screen now, small, to a
    // JPEG file. ViceX must be off the screen (nothing presented) by then.
    enum class Picture { Taken, Dark, Failed };
    Picture TakePicture(const std::filesystem::path& file);

    // A frame: Begin, then any of the drawing calls, then Present.
    void Begin();
    void Box(float x, float y, float width, float height, brand::Rgba color);
    void Label(const std::string& text, float x, float y, float scale, brand::Rgba color, TextAlign align,
               float rightEdge);
    float Measure(const std::string& text, float scale);
    // A light made here rather than read from a file: white, with the alpha
    // `alpha(u, v)` gives (u, v from 0 to 1 across it). Drawn in any color at
    // no extra cost: the color is applied as it is blended, so a light that
    // follows an animated accent isn't scaled again for every color.
    int MakeLight(int width, int height, float (*alpha)(float u, float v));
    // snap: line the edges up with whole pixels, for images that meet boxes.
    void Image(int handle, float x, float y, float width, float height, brand::Rgba tint, bool snap);
    // A line from (x0, y0) to (x1, y1), `thickness` pixels wide.
    void Line(float x0, float y0, float x1, float y1, float thickness, brand::Rgba color);
    // A rectangle's outline (or, round, the ellipse in it), `thickness` pixels wide.
    void Frame(float x, float y, float width, float height, float thickness, brand::Rgba color, bool round = false);
    // The game behind this frame's drawing, darker by `amount` (0 to 1). It's a
    // plain black window of its own under ViceX's, blended by Windows: a fade
    // changes one number, and no pixel of the screen is drawn or copied here.
    void Dim(float amount) { dim_ = amount < 0.0f ? 0.0f : amount > 1.0f ? 1.0f : amount; }
    // Shows what was drawn since Begin, or hides the window when nothing was.
    void Present(bool visible);
    // At most this many new frames a second, 0 for no limit. The last one is always shown.
    void MostDraws(int perSecond) { drawEveryMs_ = perSecond > 0 ? 1000.0 / perSecond : 0.0; }

    // Handles the overlay window's messages. Call every frame.
    static void PumpMessages();

    // For tests and previews: a client area of this size instead of a game
    // window. Track() then keeps it, and nothing is shown on screen.
    void UseFixedSize(int width, int height);
    // Draws this frame's drawing over a plain background, or over `backdrop`
    // (a picture, stretched) when given, and saves it as PNG.
    bool SavePng(const std::filesystem::path& file, brand::Rgba background, const std::filesystem::path& backdrop = {});
    // For the menu benchmark (vicex-menu-shots --bench): draws this frame as
    // Present would, without a window. Returns the pixels drawn (width x height).
    long long DrawForBench();
    std::size_t CommandCount() const { return commands_.size(); }
    // Whether this frame differs from the last one asked about (Present would draw it).
    bool ChangedForBench() {
        const bool changed = commands_ != benchLast_;
        benchDiff_.clear();
        if (changed) {
            std::size_t i = 0;
            while (i < commands_.size() && i < benchLast_.size() && commands_[i] == benchLast_[i]) ++i;
            if (i < commands_.size()) {
                const Command& c = commands_[i];
                benchDiff_ = "#" + std::to_string(i) + " kind " + std::to_string(static_cast<int>(c.kind)) + " at " +
                             std::to_string(static_cast<int>(c.x)) + "," + std::to_string(static_cast<int>(c.y)) + " " +
                             std::to_string(static_cast<int>(c.width)) + "x" + std::to_string(static_cast<int>(c.height)) +
                             " alpha " + std::to_string(c.color.a) + " " + Narrow(c.text);
                if (i < benchLast_.size()) {
                    const Command& o = benchLast_[i];
                    benchDiff_ += " (was at " + std::to_string(static_cast<int>(o.x)) + "," + std::to_string(static_cast<int>(o.y)) +
                                  " alpha " + std::to_string(o.color.a) + ")";
                }
            }
        }
        benchLast_ = commands_;
        return changed;
    }
    const std::string& DiffForBench() const { return benchDiff_; }
    // Milliseconds spent per kind of command (Box, Text, Image, Line, Frame, Ellipse) and how many, since the last call.
    std::string KindsForBench() {
        std::string out;
        const char* names[] = {"box", "text", "image", "line", "frame", "ellipse"};
        for (int i = 0; i < 6; ++i) {
            if (benchCount_[i] == 0) continue;
            char line[64];
            std::snprintf(line, sizeof line, "%s %d: %.2f ms  ", names[i], benchCount_[i], benchMs_[i]);
            out += line;
            benchCount_[i] = 0;
            benchMs_[i] = 0;
        }
        return out;
    }
    bool benchKinds_ = false;

private:
    struct Command {
        enum class Kind { Box, Text, Image, Line, Frame, Ellipse } kind = Kind::Box;
        float x = 0, y = 0, width = 0, height = 0;  // pixels in the game's client area
        brand::Rgba color;
        std::wstring text;
        float pixels = 0;  // text size
        int image = -1;
        float thickness = 1.0f;  // Line, Frame, Ellipse
        bool operator==(const Command& other) const {
            return kind == other.kind && x == other.x && y == other.y && width == other.width &&
                   height == other.height && color == other.color && text == other.text &&
                   pixels == other.pixels && image == other.image && thickness == other.thickness;
        }
    };

    void CreateWindowIfNeeded();
    void Hide();
    void HideDrawing();
    void ShowDim(float amount);
    void StayAbove();
    bool EnsureSurface(int width, int height);
    void DrawSurface(int left, int top, int width, int height);  // the frame's commands, onto the surface

    // Boxes and images skip GDI+: an image is scaled and tinted once into a
    // sprite (cached by image, size and color), and sprites and boxes are
    // blended straight onto the surface. GDI+ scaling and tinting every image
    // every frame was most of the menu's cost (vicex-menu-shots --bench).
    struct Sprite {
        int width = 0, height = 0;
        std::vector<std::uint32_t> pixels;  // premultiplied BGRA, the surface's format
    };
    const Sprite* SpriteFor(int image, int width, int height, brand::Rgba tint);
    void FillBox(const Command& command);
    void BlitImage(const Command& command);
    std::map<std::tuple<int, int, int, std::uint32_t>, Sprite> sprites_;
    // Where DrawSurface draws: the surface, and the client area's part it holds.
    std::uint8_t* targetBits_ = nullptr;
    int targetStride_ = 0;
    int targetLeft_ = 0, targetTop_ = 0, targetWidth_ = 0, targetHeight_ = 0;
    Gdiplus::Font* FontFor(float pixels);
    float TextPixels(float scale) const;
    void Grow(float x0, float y0, float x1, float y1);
    void Render(Gdiplus::Graphics& graphics, const Command& command);

    HWND window_ = nullptr;
    HWND dimWindow_ = nullptr;  // made the first time something asks for it
    float dim_ = 0.0f;          // this frame's
    int dimShown_ = 0;          // on screen now, 0 to 255
    RECT dimPlace_{};
    HWND game_ = nullptr;
    DWORD lastSearchMs_ = 0;
    RECT client_{};       // the game's client area, in screen pixels
    bool shown_ = false;
    DWORD checkedAboveMs_ = 0;
    bool toldAbove_ = false;
    bool fixedSize_ = false;

    // This frame
    std::vector<Command> commands_;
    std::vector<Command> benchLast_;
    std::string benchDiff_;
    double benchMs_[6] = {};
    int benchCount_[6] = {};
    // The frame on screen, so an identical one isn't drawn again; and the
    // counts vicex.log reports once a minute.
    PresentGate<Command> gate_;
    double drawEveryMs_ = 0.0, drawnAtMs_ = 0.0;
    DWORD reportedAtMs_ = 0;
    std::uint64_t reportedPresented_ = 0, reportedSkipped_ = 0;
    void ReportFrames();
    float minX_ = 0, minY_ = 0, maxX_ = 0, maxY_ = 0;

    // The surface the frame is drawn on, then handed to Windows.
    HDC memoryDc_ = nullptr;
    HBITMAP dib_ = nullptr;
    HGDIOBJ oldBitmap_ = nullptr;
    void* bits_ = nullptr;
    int surfaceWidth_ = 0;
    int surfaceHeight_ = 0;

    int Keep(std::unique_ptr<Gdiplus::Bitmap> image);
    bool Swap(int handle, std::unique_ptr<Gdiplus::Bitmap> image);
    std::vector<std::unique_ptr<Gdiplus::Bitmap>> images_;
    std::vector<bool> lights_;  // by image: made by MakeLight, colored as blended
    std::unique_ptr<Gdiplus::FontFamily> family_;
    std::map<int, std::unique_ptr<Gdiplus::Font>> fonts_;  // by tenths of a pixel
    std::unique_ptr<Gdiplus::StringFormat> format_;
    std::unique_ptr<Gdiplus::Bitmap> measureSurface_;
    std::unique_ptr<Gdiplus::Graphics> measure_;
    float baselineShift_ = 0.0f;  // per pixel of text size, see the constructor
};

// This DLL, which owns ViceX's window classes, so none outlives it.
HINSTANCE ThisModule();

// UTF-8, as the core keeps text, to the UTF-16 Windows draws.
std::wstring Widen(const std::string& text);
std::string Narrow(const std::wstring& text);

}  // namespace vicex::gta6
