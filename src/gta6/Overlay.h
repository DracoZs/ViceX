// Draws ViceX over GTA VI's window in darner. The game draws itself through
// darner's Direct3D 12 and there is no script loader to draw with, so ViceX
// gets its own see-through window on top of the game: click-through, never
// focused, and only as big as what was drawn this frame. Everything is drawn
// with GDI+, which comes with Windows.
//
// Positions and sizes are fractions of the game's client area, as in Canvas.
#pragma once

#include <windows.h>

#include <filesystem>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "core/Brand.h"
#include "core/IGame.h"

namespace Gdiplus {
class Bitmap;
class Font;
class FontFamily;
class Graphics;
class StringFormat;
}  // namespace Gdiplus

namespace vicex::gta6 {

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
    // Whether the player is looking at the game: its window, or a ViceX window
    // in front of it, has the keyboard.
    bool GameInFront() const;
    float AspectRatio() const;

    // An image file (PNG), loaded once. Returns its handle, or -1 if it can't be read.
    int LoadImageFile(const std::filesystem::path& file);

    // A frame: Begin, then any of the drawing calls, then Present.
    void Begin();
    void Box(float x, float y, float width, float height, brand::Rgba color);
    void Label(const std::string& text, float x, float y, float scale, brand::Rgba color, TextAlign align,
               float rightEdge);
    float Measure(const std::string& text, float scale);
    // snap: line the edges up with whole pixels, for images that meet boxes.
    void Image(int handle, float x, float y, float width, float height, brand::Rgba tint, bool snap);
    // A line from (x0, y0) to (x1, y1), `thickness` pixels wide.
    void Line(float x0, float y0, float x1, float y1, float thickness, brand::Rgba color);
    // A rectangle's outline (or, round, the ellipse in it), `thickness` pixels wide.
    void Frame(float x, float y, float width, float height, float thickness, brand::Rgba color, bool round = false);
    // Shows what was drawn since Begin, or hides the window when nothing was.
    void Present(bool visible);

    // Handles the overlay window's messages. Call every frame.
    static void PumpMessages();

    // For tests and previews: a client area of this size instead of a game
    // window. Track() then keeps it, and nothing is shown on screen.
    void UseFixedSize(int width, int height);
    // Draws this frame's drawing over a plain background and saves it as PNG.
    bool SavePng(const std::filesystem::path& file, brand::Rgba background);

private:
    struct Command {
        enum class Kind { Box, Text, Image, Line, Frame, Ellipse } kind = Kind::Box;
        float x = 0, y = 0, width = 0, height = 0;  // pixels in the game's client area
        brand::Rgba color;
        std::wstring text;
        float pixels = 0;  // text size
        int image = -1;
        float thickness = 1.0f;  // Line, Frame, Ellipse
    };

    void CreateWindowIfNeeded();
    void Hide();
    bool EnsureSurface(int width, int height);
    Gdiplus::Font* FontFor(float pixels);
    float TextPixels(float scale) const;
    void Grow(float x0, float y0, float x1, float y1);
    void Render(Gdiplus::Graphics& graphics, const Command& command);

    HWND window_ = nullptr;
    HWND game_ = nullptr;
    DWORD lastSearchMs_ = 0;
    RECT client_{};       // the game's client area, in screen pixels
    bool shown_ = false;
    bool fixedSize_ = false;

    // This frame
    std::vector<Command> commands_;
    float minX_ = 0, minY_ = 0, maxX_ = 0, maxY_ = 0;

    // The surface the frame is drawn on, then handed to Windows.
    HDC memoryDc_ = nullptr;
    HBITMAP dib_ = nullptr;
    HGDIOBJ oldBitmap_ = nullptr;
    void* bits_ = nullptr;
    int surfaceWidth_ = 0;
    int surfaceHeight_ = 0;

    std::vector<std::unique_ptr<Gdiplus::Bitmap>> images_;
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
