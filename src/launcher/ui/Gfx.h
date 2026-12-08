// The launcher's drawing: Direct2D shapes, DirectWrite text and the brand's
// images, in device-independent pixels. The same calls draw into the
// window or into an image file (DrawToPng), which is how the launcher's
// screens are checked without a person clicking through them
// (ViceX.exe --render-screens). Windows only; all of it is part of Windows.
//
// Besides plain shapes it has what the interface's look is built from:
// gradients with several stops (linear and radial), soft shadows, light
// along a border, a film grain over large surfaces, the ViceX mark as
// vector shapes (so it can be lit in each edition's color), letter-spaced
// labels, and a blurred copy of what's behind a dialog (frosted glass).
// Gradient stops are cached, so a frame creates no more than its brushes.
#pragma once

#include <windows.h>

#include <cstdint>
#include <initializer_list>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

struct ID2D1Factory;
struct ID2D1RenderTarget;
struct ID2D1HwndRenderTarget;
struct ID2D1BitmapRenderTarget;
struct ID2D1Bitmap;
struct ID2D1BitmapBrush;
struct ID2D1SolidColorBrush;
struct ID2D1GradientStopCollection;
struct ID2D1DeviceContext;
struct ID2D1Effect;
struct IDWriteFactory;
struct IDWriteTextFormat;
struct IWICImagingFactory;
struct IWICBitmap;

namespace vicex::ui {

struct Color {
    float r = 0, g = 0, b = 0, a = 1;
    Color WithAlpha(float alpha) const { return {r, g, b, a * alpha}; }
};
Color Hex(std::uint32_t rgb, float alpha = 1.0f);
Color Mix(const Color& a, const Color& b, float t);

struct Rect {
    float x = 0, y = 0, w = 0, h = 0;
    float Right() const { return x + w; }
    float Bottom() const { return y + h; }
    float Cx() const { return x + w / 2; }
    float Cy() const { return y + h / 2; }
    bool Contains(float px, float py) const { return px >= x && px < x + w && py >= y && py < y + h; }
    Rect Inset(float d) const { return {x + d, y + d, w - 2 * d, h - 2 * d}; }
    Rect Inset(float dx, float dy) const { return {x + dx, y + dy, w - 2 * dx, h - 2 * dy}; }
    Rect Offset(float dx, float dy) const { return {x + dx, y + dy, w, h}; }
};

// A gradient stop: where (0 to 1) and which color.
struct Stop {
    float at;
    Color c;
};
using Stops = std::initializer_list<Stop>;

enum class Font {
    Hero,         // the welcome line
    HeroStrong,   // the player's name under it
    PageTitle,
    CardTitle,
    Title,        // a panel's or dialog's heading
    Section,      // small capitals over a group, letter-spaced
    Body,
    BodyStrong,
    Small,
    SmallStrong,
    Tiny,         // badges and hints
    Button,
    Stat,         // versions in the cards
    StatSmall,
    Mono,         // paths
};

enum class Align { Left, Center, Right };

enum class Icon {
    Home, Settings, Support, Refresh, Bell, Minimize, Maximize, Restore, Close, Download, External, Check,
    Alert, Info, Play, Folder, Chevron, Cloud, Notes, Undo, Spark, Clock, Gamepad, Wrench, Copy, Power, X,
    Shield, Layers, Bolt, Sliders, Pulse, Box, Link,
};

enum class Image { Tile, Mark, Wordmark };

class Gfx {
public:
    Gfx() = default;
    ~Gfx();
    Gfx(const Gfx&) = delete;
    Gfx& operator=(const Gfx&) = delete;

    bool Init();  // factories, text formats, images
    // Draws into `window`; `dpi` is its scaling. Resize when the window does.
    bool BindWindow(HWND window, UINT dpi);
    void Resize(UINT width, UINT height, UINT dpi);
    // Draws into an image of `width` x `height` DIPs at `scale`; SavePng writes it.
    bool BindImage(UINT width, UINT height, float scale);
    bool SavePng(const std::wstring& file);

    void Begin();
    // False when the window's device was lost: draw again after BindWindow.
    bool End();

    bool Lost() const { return lost_; }  // the last End lost the device
    float Width() const { return width_; }
    float Height() const { return height_; }

    void Clear(Color c);
    void FillRect(Rect r, Color c);
    void FillRound(Rect r, float radius, Color c);
    void StrokeRound(Rect r, float radius, Color c, float width = 1.0f);
    // Top to bottom, or left to right when `horizontal`.
    void FillRoundGradient(Rect r, float radius, Color from, Color to, bool horizontal = false);
    // A gradient from (x0, y0) to (x1, y1), in window coordinates.
    void FillRoundLinear(Rect r, float radius, float x0, float y0, float x1, float y1, Stops stops);
    void StrokeRoundLinear(Rect r, float radius, float x0, float y0, float x1, float y1, Stops stops, float width = 1.0f);
    // A radial gradient centered on (cx, cy), radii rx and ry, inside a rounded rectangle.
    void FillRoundRadial(Rect r, float radius, float cx, float cy, float rx, float ry, Stops stops);
    void FillEllipse(float cx, float cy, float rx, float ry, Color c);
    void StrokeEllipse(float cx, float cy, float rx, float ry, Color c, float width = 1.0f);
    // A soft round light: `c` in the middle, gone at the edge.
    void Glow(float cx, float cy, float rx, float ry, Color c);
    // A soft shadow (or colored light) under a rounded rectangle, `blur` DIPs wide.
    void Shadow(Rect r, float radius, float blur, Color c, float dy = 0.0f);
    // A light running along a rounded rectangle's border: a bright arc of
    // the border at `angleDeg` (clockwise from 12 o'clock), fading both ways.
    void BorderLight(Rect r, float radius, float angleDeg, Color c, float width = 1.5f, float spread = 0.22f);
    // Film grain over `r`, to keep large gradients from banding.
    void Grain(Rect r, float opacity);
    // A grid of small dots, strongest around (cx, cy) and gone at `reach`.
    void DotGrid(Rect r, float step, float cx, float cy, float reach, Color c);
    void Line(float x0, float y0, float x1, float y1, Color c, float width = 1.0f);
    void LineGradient(float x0, float y0, float x1, float y1, Stops stops, float width = 1.0f);
    // An arc of a circle, angles in degrees clockwise from 12 o'clock.
    void Arc(float cx, float cy, float r, float fromDeg, float toDeg, Color c, float width);
    // A closed shape through `points` (x, y pairs).
    void FillPolygon(const std::vector<float>& points, Color c);
    void StrokePolygon(const std::vector<float>& points, Color c, float width = 1.0f);
    // The ViceX mark (two nested V's), `h` DIPs tall, centered on (cx, cy):
    // the outer V lit from `outerTop` to `outerBottom`, the inner one `inner`.
    void Mark(float cx, float cy, float h, Color outerTop, Color outerBottom, Color inner);

    void Text(const std::wstring& text, Rect box, Font font, Color c, Align align = Align::Left,
              bool wrap = false, bool vcenter = true);
    // Text painted with a gradient from (x0, y0) to (x1, y1).
    void TextLinear(const std::wstring& text, Rect box, Font font, float x0, float y0, float x1, float y1, Stops stops,
                    Align align = Align::Left);
    float TextWidth(const std::wstring& text, Font font);
    float TextHeight(const std::wstring& text, Font font, float width);

    void DrawImage(Image image, Rect box, float opacity = 1.0f);
    // A line icon drawn from simple shapes, `size` DIPs square, centered.
    void DrawIcon(Icon icon, float cx, float cy, float size, Color c, float rotateDeg = 0.0f, float stroke = 1.7f);

    void PushClip(Rect r);
    void PopClip();
    // Clips to a rounded rectangle (a layer with a geometric mask).
    void PushRoundClip(Rect r, float radius);
    // Everything until PopLayer is drawn at `opacity`, moved by dx, dy and
    // scaled by `scale` around (cx, cy).
    void PushLayer(float opacity, float dx = 0, float dy = 0, float scale = 1.0f, float cx = 0, float cy = 0);
    void PopLayer();

    // Frosted glass. Between BeginBackdrop and EndBackdrop the drawing goes
    // into an image that EndBackdrop then puts on screen as it is;
    // FrostedGlass draws a blurred copy of it inside a rounded rectangle
    // (where Windows can't blur, a dimmed copy). Use them once per frame.
    void BeginBackdrop();
    void EndBackdrop();
    void FrostedGlass(Rect r, float radius, float blur, float opacity = 1.0f);
    bool HasBackdrop() const { return backdropReady_; }

private:
    void Release();
    bool CreateTargetResources();
    ID2D1SolidColorBrush* Brush(Color c);
    ID2D1GradientStopCollection* Gradient(Stops stops);
    IDWriteTextFormat* Format(Font font, Align align, bool wrap, bool vcenter);
    float Tracking(Font font) const;

    ID2D1Factory* d2d_ = nullptr;
    IDWriteFactory* dwrite_ = nullptr;
    IWICImagingFactory* wic_ = nullptr;
    ID2D1RenderTarget* target_ = nullptr;      // where drawing goes now
    ID2D1RenderTarget* main_ = nullptr;        // the window's or the image's
    ID2D1HwndRenderTarget* hwndTarget_ = nullptr;
    ID2D1BitmapRenderTarget* backdrop_ = nullptr;
    ID2D1DeviceContext* context_ = nullptr;    // for the blur; null where Windows has none
    ID2D1Effect* blur_ = nullptr;
    bool backdropReady_ = false;
    IWICBitmap* wicBitmap_ = nullptr;
    ID2D1SolidColorBrush* brush_ = nullptr;
    ID2D1BitmapBrush* grain_ = nullptr;
    ID2D1Bitmap* dots_ = nullptr;  // the last DotGrid, drawn once and reused
    std::uint64_t dotsKey_ = 0;
    std::map<int, ID2D1Bitmap*> bitmaps_;
    std::map<int, IDWriteTextFormat*> formats_;
    std::unordered_map<std::uint64_t, ID2D1GradientStopCollection*> gradients_;
    std::vector<int> layerDepth_;  // 1 per layer, 0 per clip
    std::wstring displayFace_ = L"Segoe UI";
    std::wstring textFace_ = L"Segoe UI";
    std::wstring numberFace_ = L"Segoe UI";
    std::wstring monoFace_ = L"Consolas";
    struct Matrix {
        float m[6];
    };
    std::vector<Matrix> saved_;  // the transform under each layer
    float width_ = 0;
    float height_ = 0;
    float dpiScale_ = 1.0f;
    HWND window_ = nullptr;
    bool lost_ = false;
};

}  // namespace vicex::ui
