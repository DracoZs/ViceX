#include "gta6/Overlay.h"

#include <objidl.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>

namespace Gdiplus {
using std::max;
using std::min;
}  // namespace Gdiplus
#include <gdiplus.h>

namespace vicex::gta6 {

namespace gp = Gdiplus;

namespace {

constexpr const wchar_t* kWindowClass = L"ViceXOverlay";
constexpr const wchar_t* kFontName = L"Segoe UI";  // close to the game's interface font
// The menu's text scale to pixels, as a fraction of the screen's height:
// the size the menu's layout was made for.
constexpr float kTextPixelsPerScale = 0.0675f;
constexpr DWORD kSearchEveryMs = 500;
constexpr int kSurfaceStep = 256;  // the surface grows in steps, so it isn't remade every frame

LRESULT CALLBACK OverlayProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_NCHITTEST) return HTTRANSPARENT;  // clicks go to the game
    if (message == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    return DefWindowProcW(window, message, wParam, lParam);
}

struct Search {
    HWND skip;
    HWND best = nullptr;
    long bestArea = 0;
};

BOOL CALLBACK ConsiderWindow(HWND window, LPARAM data) {
    auto& search = *reinterpret_cast<Search*>(data);
    DWORD process = 0;
    GetWindowThreadProcessId(window, &process);
    if (process != GetCurrentProcessId() || window == search.skip || !IsWindowVisible(window)) return TRUE;
    // darner's black backdrop behind a full-screen game is a disabled tool
    // window as big as the screen; its shader preload window is a separate
    // dialog shown before the game starts: never the game.
    if (!IsWindowEnabled(window) || (GetWindowLongW(window, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) != 0) return TRUE;
    wchar_t name[64] = {};
    GetClassNameW(window, name, 64);
    // A console's window reports the program it belongs to as its own process.
    if (std::wcscmp(name, L"ConsoleWindowClass") == 0 || std::wcscmp(name, L"DarnerBackdrop") == 0 ||
        std::wcscmp(name, L"darner-backdrop") == 0 || std::wcscmp(name, L"DarnerPreload") == 0 ||
        std::wcsncmp(name, L"ViceX", 5) == 0) {
        return TRUE;
    }
    RECT client{};
    GetClientRect(window, &client);
    const long area = (client.right - client.left) * (client.bottom - client.top);
    if (area > search.bestArea) {
        search.best = window;
        search.bestArea = area;
    }
    return TRUE;
}

gp::Color ToColor(brand::Rgba color) { return gp::Color(color.a, color.r, color.g, color.b); }

}  // namespace

HINSTANCE ThisModule() {
    HMODULE module = nullptr;
    GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                       reinterpret_cast<LPCWSTR>(&ThisModule), &module);
    return module;
}

std::wstring Widen(const std::string& text) {
    if (text.empty()) return {};
    const int length = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
    std::wstring wide(static_cast<std::size_t>(std::max(length, 0)), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), wide.data(), length);
    return wide;
}

std::string Narrow(const std::wstring& text) {
    if (text.empty()) return {};
    const int length = WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0,
                                           nullptr, nullptr);
    std::string narrow(static_cast<std::size_t>(std::max(length, 0)), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), narrow.data(), length, nullptr,
                        nullptr);
    return narrow;
}

Overlay::Overlay() {
    family_ = std::make_unique<gp::FontFamily>(kFontName);
    if (family_->GetLastStatus() != gp::Ok) family_.reset(gp::FontFamily::GenericSansSerif()->Clone());

    format_.reset(gp::StringFormat::GenericTypographic()->Clone());
    format_->SetFormatFlags(format_->GetFormatFlags() | gp::StringFormatFlagsNoWrap |
                            gp::StringFormatFlagsMeasureTrailingSpaces | gp::StringFormatFlagsNoClip);
    format_->SetTrimming(gp::StringTrimmingEllipsisCharacter);

    // The menu places text by the top of its letters' em box, as a browser's
    // "top" baseline does. GDI+ places it by the top of the line, which also
    // holds the font's extra space above capitals: move up by the difference.
    const float em = family_->GetEmHeight(gp::FontStyleRegular);
    const float ascent = family_->GetCellAscent(gp::FontStyleRegular);
    const float descent = family_->GetCellDescent(gp::FontStyleRegular);
    if (em > 0 && ascent + descent > 0) baselineShift_ = ascent / em - ascent / (ascent + descent);

    measureSurface_ = std::make_unique<gp::Bitmap>(8, 8, PixelFormat32bppPARGB);
    measure_ = std::make_unique<gp::Graphics>(measureSurface_.get());
    measure_->SetTextRenderingHint(gp::TextRenderingHintAntiAlias);
}

Overlay::~Overlay() {
    images_.clear();
    fonts_.clear();
    if (memoryDc_ != nullptr) {
        SelectObject(memoryDc_, oldBitmap_);
        DeleteDC(memoryDc_);
    }
    if (dib_ != nullptr) DeleteObject(dib_);
    if (window_ != nullptr) DestroyWindow(window_);
    UnregisterClassW(kWindowClass, ThisModule());
}

void Overlay::PumpMessages() {
    MSG message;
    while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
}

void Overlay::CreateWindowIfNeeded() {
    if (window_ != nullptr) return;
    WNDCLASSW type{};
    type.lpfnWndProc = OverlayProc;
    type.hInstance = ThisModule();
    type.lpszClassName = kWindowClass;
    RegisterClassW(&type);  // fails harmlessly when it's already registered
    window_ = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                              kWindowClass, L"ViceX", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, type.hInstance,
                              nullptr);
}

void Overlay::UseFixedSize(int width, int height) {
    fixedSize_ = true;
    client_ = {0, 0, width, height};
}

bool Overlay::Track() {
    if (fixedSize_) return true;
    if (game_ != nullptr && !IsWindow(game_)) game_ = nullptr;
    if (game_ == nullptr) {
        const DWORD now = GetTickCount();
        if (now - lastSearchMs_ < kSearchEveryMs && lastSearchMs_ != 0) return false;
        lastSearchMs_ = now;
        Search search{window_};
        EnumWindows(ConsiderWindow, reinterpret_cast<LPARAM>(&search));
        game_ = search.best;
        if (game_ == nullptr) return false;
    }
    RECT client{};
    if (!GetClientRect(game_, &client) || client.right <= 0 || client.bottom <= 0) return false;
    POINT origin{0, 0};
    ClientToScreen(game_, &origin);
    client_ = {origin.x, origin.y, origin.x + client.right, origin.y + client.bottom};
    return true;
}

bool Overlay::GameInFront() const {
    const HWND front = GetForegroundWindow();
    if (front == nullptr || game_ == nullptr || IsIconic(game_)) return false;
    DWORD process = 0;
    GetWindowThreadProcessId(front, &process);
    return process == GetCurrentProcessId();
}

float Overlay::AspectRatio() const {
    const long width = client_.right - client_.left;
    const long height = client_.bottom - client_.top;
    if (width > 0 && height > 0) return static_cast<float>(width) / static_cast<float>(height);
    return 16.0f / 9.0f;
}

int Overlay::LoadImageFile(const std::filesystem::path& file) {
    gp::Bitmap source(file.wstring().c_str());
    if (source.GetLastStatus() != gp::Ok || source.GetWidth() == 0) return -1;
    // Premultiplied, the surface's own format, so drawing it needs no conversion.
    auto image = std::make_unique<gp::Bitmap>(static_cast<INT>(source.GetWidth()),
                                              static_cast<INT>(source.GetHeight()), PixelFormat32bppPARGB);
    {
        gp::Graphics graphics(image.get());
        graphics.SetCompositingMode(gp::CompositingModeSourceCopy);
        graphics.DrawImage(&source, 0, 0, static_cast<INT>(source.GetWidth()), static_cast<INT>(source.GetHeight()));
    }
    images_.push_back(std::move(image));
    return static_cast<int>(images_.size()) - 1;
}

float Overlay::TextPixels(float scale) const {
    return scale * kTextPixelsPerScale * static_cast<float>(client_.bottom - client_.top);
}

gp::Font* Overlay::FontFor(float pixels) {
    const int key = std::max(1, static_cast<int>(std::lround(pixels * 10.0f)));
    auto& font = fonts_[key];
    if (!font) font = std::make_unique<gp::Font>(family_.get(), key / 10.0f, gp::FontStyleRegular, gp::UnitPixel);
    return font.get();
}

void Overlay::Begin() {
    commands_.clear();
    minX_ = minY_ = 1e9f;
    maxX_ = maxY_ = -1e9f;
}

void Overlay::Grow(float x0, float y0, float x1, float y1) {
    minX_ = std::min(minX_, x0);
    minY_ = std::min(minY_, y0);
    maxX_ = std::max(maxX_, x1);
    maxY_ = std::max(maxY_, y1);
}

void Overlay::Box(float x, float y, float width, float height, brand::Rgba color) {
    if (color.a == 0) return;
    const float w = static_cast<float>(client_.right - client_.left);
    const float h = static_cast<float>(client_.bottom - client_.top);
    // Whole pixels, so boxes that meet don't leave a seam.
    const float x0 = std::round(x * w), y0 = std::round(y * h);
    const float x1 = std::round((x + width) * w), y1 = std::round((y + height) * h);
    if (x1 <= x0 || y1 <= y0) return;
    Command command;
    command.kind = Command::Kind::Box;
    command.x = x0;
    command.y = y0;
    command.width = x1 - x0;
    command.height = y1 - y0;
    command.color = color;
    commands_.push_back(command);
    Grow(x0, y0, x1, y1);
}

float Overlay::Measure(const std::string& text, float scale) {
    const float w = static_cast<float>(client_.right - client_.left);
    if (text.empty() || w <= 0) return 0.0f;
    const std::wstring wide = Widen(text);
    gp::RectF bounds;
    measure_->MeasureString(wide.c_str(), static_cast<INT>(wide.size()), FontFor(TextPixels(scale)),
                            gp::PointF(0, 0), format_.get(), &bounds);
    return bounds.Width / w;
}

void Overlay::Label(const std::string& text, float x, float y, float scale, brand::Rgba color, TextAlign align,
                    float rightEdge) {
    if (color.a == 0 || text.empty()) return;
    const float w = static_cast<float>(client_.right - client_.left);
    const float h = static_cast<float>(client_.bottom - client_.top);
    const float pixels = TextPixels(scale);
    const float width = Measure(text, scale) * w;
    Command command;
    command.kind = Command::Kind::Text;
    command.text = Widen(text);
    command.pixels = pixels;
    command.color = color;
    command.y = y * h - pixels * baselineShift_;
    command.height = pixels * 1.5f;
    switch (align) {
        case TextAlign::Left:
            command.x = x * w;
            // Text that doesn't fit before the right edge ends in "...".
            command.width = rightEdge > x ? std::min(width, (rightEdge - x) * w) : width;
            break;
        case TextAlign::Center:
            command.x = x * w - width / 2.0f;
            command.width = width;
            break;
        case TextAlign::Right:
            command.x = rightEdge * w - width;
            command.width = width;
            break;
    }
    commands_.push_back(command);
    Grow(command.x, command.y, command.x + command.width + 1.0f, command.y + command.height);
}

void Overlay::Image(int handle, float x, float y, float width, float height, brand::Rgba tint, bool snap) {
    if (handle < 0 || handle >= static_cast<int>(images_.size()) || tint.a == 0) return;
    const float w = static_cast<float>(client_.right - client_.left);
    const float h = static_cast<float>(client_.bottom - client_.top);
    float x0 = x * w, y0 = y * h, x1 = (x + width) * w, y1 = (y + height) * h;
    if (snap) {
        x0 = std::round(x0);
        y0 = std::round(y0);
        x1 = std::round(x1);
        y1 = std::round(y1);
    }
    if (x1 <= x0 || y1 <= y0) return;
    Command command;
    command.kind = Command::Kind::Image;
    command.image = handle;
    command.x = x0;
    command.y = y0;
    command.width = x1 - x0;
    command.height = y1 - y0;
    command.color = tint;
    commands_.push_back(command);
    Grow(x0, y0, x1, y1);
}

bool Overlay::EnsureSurface(int width, int height) {
    if (width <= surfaceWidth_ && height <= surfaceHeight_ && dib_ != nullptr) return true;
    const int newWidth = std::max(surfaceWidth_, (width + kSurfaceStep - 1) / kSurfaceStep * kSurfaceStep);
    const int newHeight = std::max(surfaceHeight_, (height + kSurfaceStep - 1) / kSurfaceStep * kSurfaceStep);
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = newWidth;
    info.bmiHeader.biHeight = -newHeight;  // top-down rows
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    const HBITMAP dib = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    if (dib == nullptr) return false;
    if (memoryDc_ == nullptr) {
        memoryDc_ = CreateCompatibleDC(nullptr);
        oldBitmap_ = SelectObject(memoryDc_, dib);
    } else {
        SelectObject(memoryDc_, dib);
    }
    if (dib_ != nullptr) DeleteObject(dib_);
    dib_ = dib;
    bits_ = bits;
    surfaceWidth_ = newWidth;
    surfaceHeight_ = newHeight;
    return true;
}

void Overlay::Line(float x0, float y0, float x1, float y1, float thickness, brand::Rgba color) {
    if (color.a == 0) return;
    const float w = static_cast<float>(client_.right - client_.left);
    const float h = static_cast<float>(client_.bottom - client_.top);
    Command command;
    command.kind = Command::Kind::Line;
    command.x = x0 * w;
    command.y = y0 * h;
    command.width = x1 * w;  // the end, for a line
    command.height = y1 * h;
    command.color = color;
    command.thickness = thickness;
    const float pad = thickness + 1.0f;
    Grow(std::min(command.x, command.width) - pad, std::min(command.y, command.height) - pad,
         std::max(command.x, command.width) + pad, std::max(command.y, command.height) + pad);
    commands_.push_back(std::move(command));
}

void Overlay::Frame(float x, float y, float width, float height, float thickness, brand::Rgba color, bool round) {
    if (color.a == 0) return;
    const float w = static_cast<float>(client_.right - client_.left);
    const float h = static_cast<float>(client_.bottom - client_.top);
    Command command;
    command.kind = round ? Command::Kind::Ellipse : Command::Kind::Frame;
    command.x = std::round(x * w);
    command.y = std::round(y * h);
    command.width = std::max(1.0f, std::round(width * w));
    command.height = std::max(1.0f, std::round(height * h));
    command.color = color;
    command.thickness = thickness;
    const float pad = thickness + 1.0f;
    Grow(command.x - pad, command.y - pad, command.x + command.width + pad, command.y + command.height + pad);
    commands_.push_back(std::move(command));
}

void Overlay::Render(gp::Graphics& graphics, const Command& command) {
    switch (command.kind) {
        case Command::Kind::Box: {
            gp::SolidBrush brush(ToColor(command.color));
            graphics.SetSmoothingMode(gp::SmoothingModeNone);
            graphics.FillRectangle(&brush, command.x, command.y, command.width, command.height);
            break;
        }
        case Command::Kind::Line: {
            gp::Pen pen(ToColor(command.color), command.thickness);
            graphics.SetSmoothingMode(gp::SmoothingModeAntiAlias);
            graphics.DrawLine(&pen, command.x, command.y, command.width, command.height);
            break;
        }
        case Command::Kind::Frame: {
            gp::Pen pen(ToColor(command.color), command.thickness);
            graphics.SetSmoothingMode(gp::SmoothingModeNone);
            graphics.DrawRectangle(&pen, command.x, command.y, command.width, command.height);
            break;
        }
        case Command::Kind::Ellipse: {
            gp::Pen pen(ToColor(command.color), command.thickness);
            graphics.SetSmoothingMode(gp::SmoothingModeAntiAlias);
            graphics.DrawEllipse(&pen, command.x, command.y, command.width, command.height);
            break;
        }
        case Command::Kind::Text: {
            gp::SolidBrush brush(ToColor(command.color));
            const gp::RectF area(command.x, command.y, command.width + 1.0f, command.height);
            graphics.DrawString(command.text.c_str(), static_cast<INT>(command.text.size()),
                                FontFor(command.pixels), area, format_.get(), &brush);
            break;
        }
        case Command::Kind::Image: {
            gp::Bitmap* image = images_[static_cast<std::size_t>(command.image)].get();
            // The game's tint: each channel of the image multiplied by the tint's.
            const auto& c = command.color;
            gp::ColorMatrix matrix = {{
                {c.r / 255.0f, 0, 0, 0, 0},
                {0, c.g / 255.0f, 0, 0, 0},
                {0, 0, c.b / 255.0f, 0, 0},
                {0, 0, 0, c.a / 255.0f, 0},
                {0, 0, 0, 0, 1},
            }};
            gp::ImageAttributes attributes;
            attributes.SetColorMatrix(&matrix);
            attributes.SetWrapMode(gp::WrapModeTileFlipXY);  // no dark fringe where an image is stretched
            const gp::RectF area(command.x, command.y, command.width, command.height);
            graphics.DrawImage(image, area, 0, 0, static_cast<gp::REAL>(image->GetWidth()),
                               static_cast<gp::REAL>(image->GetHeight()), gp::UnitPixel, &attributes);
            break;
        }
    }
}

namespace {

bool PngEncoder(CLSID& clsid) {
    UINT count = 0;
    UINT bytes = 0;
    if (gp::GetImageEncodersSize(&count, &bytes) != gp::Ok || bytes == 0) return false;
    std::vector<BYTE> buffer(bytes);
    auto* encoders = reinterpret_cast<gp::ImageCodecInfo*>(buffer.data());
    if (gp::GetImageEncoders(count, bytes, encoders) != gp::Ok) return false;
    for (UINT i = 0; i < count; ++i) {
        if (std::wcscmp(encoders[i].MimeType, L"image/png") == 0) {
            clsid = encoders[i].Clsid;
            return true;
        }
    }
    return false;
}

}  // namespace

bool Overlay::SavePng(const std::filesystem::path& file, brand::Rgba background) {
    const int width = static_cast<int>(client_.right - client_.left);
    const int height = static_cast<int>(client_.bottom - client_.top);
    CLSID png{};
    if (width <= 0 || height <= 0 || !PngEncoder(png)) return false;
    gp::Bitmap image(width, height, PixelFormat32bppPARGB);
    {
        gp::Graphics graphics(&image);
        graphics.Clear(ToColor(background));
        graphics.SetPixelOffsetMode(gp::PixelOffsetModeHalf);
        graphics.SetInterpolationMode(gp::InterpolationModeHighQualityBilinear);
        graphics.SetTextRenderingHint(gp::TextRenderingHintAntiAlias);
        for (const auto& command : commands_) Render(graphics, command);
    }
    return image.Save(file.wstring().c_str(), &png, nullptr) == gp::Ok;
}

void Overlay::Hide() {
    if (shown_ && window_ != nullptr) ShowWindow(window_, SW_HIDE);
    shown_ = false;
}

void Overlay::Present(bool visible) {
    const long clientWidth = client_.right - client_.left;
    const long clientHeight = client_.bottom - client_.top;
    if (fixedSize_ || !visible || commands_.empty() || clientWidth <= 0 || clientHeight <= 0) {
        Hide();
        return;
    }
    CreateWindowIfNeeded();
    if (window_ == nullptr) return;

    // Only the part of the screen something was drawn on, inside the game's window.
    const int left = std::clamp(static_cast<int>(std::floor(minX_)) - 2, 0, static_cast<int>(clientWidth));
    const int top = std::clamp(static_cast<int>(std::floor(minY_)) - 2, 0, static_cast<int>(clientHeight));
    const int right = std::clamp(static_cast<int>(std::ceil(maxX_)) + 2, 0, static_cast<int>(clientWidth));
    const int bottom = std::clamp(static_cast<int>(std::ceil(maxY_)) + 2, 0, static_cast<int>(clientHeight));
    const int width = right - left;
    const int height = bottom - top;
    if (width <= 0 || height <= 0 || !EnsureSurface(width, height)) {
        Hide();
        return;
    }

    auto* rows = static_cast<std::uint8_t*>(bits_);
    for (int row = 0; row < height; ++row) {
        std::memset(rows + static_cast<std::size_t>(row) * surfaceWidth_ * 4, 0, static_cast<std::size_t>(width) * 4);
    }
    {
        gp::Bitmap surface(surfaceWidth_, surfaceHeight_, surfaceWidth_ * 4, PixelFormat32bppPARGB,
                           static_cast<BYTE*>(bits_));
        gp::Graphics graphics(&surface);
        graphics.SetClip(gp::Rect(0, 0, width, height));
        graphics.TranslateTransform(static_cast<gp::REAL>(-left), static_cast<gp::REAL>(-top));
        graphics.SetPixelOffsetMode(gp::PixelOffsetModeHalf);
        graphics.SetInterpolationMode(gp::InterpolationModeHighQualityBilinear);
        graphics.SetCompositingQuality(gp::CompositingQualityHighSpeed);
        graphics.SetTextRenderingHint(gp::TextRenderingHintAntiAlias);  // ClearType can't draw on a see-through surface
        for (const auto& command : commands_) Render(graphics, command);
        graphics.Flush(gp::FlushIntentionSync);
    }

    POINT destination{client_.left + left, client_.top + top};
    SIZE size{width, height};
    POINT source{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    UpdateLayeredWindow(window_, nullptr, &destination, &size, memoryDc_, &source, 0, &blend, ULW_ALPHA);
    if (!shown_) {
        SetWindowPos(window_, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        shown_ = true;
    }
}

}  // namespace vicex::gta6
