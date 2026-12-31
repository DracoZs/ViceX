#include "gta6/Overlay.h"
#include "gta6/Log.h"

#include <objidl.h>

#include <emmintrin.h>

#include <algorithm>
#include <chrono>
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
constexpr const wchar_t* kDimClass = L"ViceXDim";  // "ViceX...": never taken for the game (ConsiderWindow)
constexpr const wchar_t* kFontName = L"Segoe UI";  // close to the game's interface font
// The menu's text scale to pixels, as a fraction of the screen's height:
// the size the menu's layout was made for.
constexpr float kTextPixelsPerScale = 0.0675f;
constexpr DWORD kSearchEveryMs = 500;
constexpr DWORD kStayAboveEveryMs = 200;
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
    // dialog shown before the game starts, as are those of the native engines
    // (Darner's, Mandy's, Tequila's and Suspect's, which is Darner's with names
    // of its own) while they prepare: never the game.
    if (!IsWindowEnabled(window) || (GetWindowLongW(window, GWL_EXSTYLE) & WS_EX_TOOLWINDOW) != 0) return TRUE;
    wchar_t name[64] = {};
    GetClassNameW(window, name, 64);
    // A console's window reports the program it belongs to as its own process.
    if (std::wcsncmp(name, L"ViceX", 5) == 0) return TRUE;
    for (const wchar_t* other : {L"ConsoleWindowClass", L"DarnerBackdrop", L"darner-backdrop", L"DarnerPreload", L"DarnerProfiles",
                                 L"hustler-waiting", L"darner-waiting", L"leonida-native-waiting", L"tequila-waiting",
                                 L"SuspectBackdrop", L"suspect-backdrop", L"SuspectNativePreload", L"SuspectNativeProfiles",
                                 L"suspect-waiting"}) {
        if (std::wcscmp(name, other) == 0) return TRUE;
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
    if (dimWindow_ != nullptr) DestroyWindow(dimWindow_);
    UnregisterClassW(kWindowClass, ThisModule());
    UnregisterClassW(kDimClass, ThisModule());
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

bool Overlay::GameHasWindow() {
    Search search{nullptr};
    EnumWindows(ConsiderWindow, reinterpret_cast<LPARAM>(&search));
    return search.best != nullptr;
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

namespace {
// Premultiplied, the surface's own format, so drawing it needs no conversion.
std::unique_ptr<gp::Bitmap> CopyImage(gp::Bitmap& source) {
    constexpr UINT kMost = 4096;  // a player's file could be anything
    if (source.GetLastStatus() != gp::Ok || source.GetWidth() == 0 || source.GetWidth() > kMost || source.GetHeight() > kMost) return nullptr;
    auto image = std::make_unique<gp::Bitmap>(static_cast<INT>(source.GetWidth()),
                                              static_cast<INT>(source.GetHeight()), PixelFormat32bppPARGB);
    {
        gp::Graphics graphics(image.get());
        graphics.SetCompositingMode(gp::CompositingModeSourceCopy);
        graphics.DrawImage(&source, 0, 0, static_cast<INT>(source.GetWidth()), static_cast<INT>(source.GetHeight()));
    }
    return image;
}

std::unique_ptr<gp::Bitmap> ReadImage(const std::filesystem::path& file) {
    gp::Bitmap source(file.wstring().c_str());
    return CopyImage(source);
}

std::unique_ptr<gp::Bitmap> ReadImage(const std::vector<std::uint8_t>& bytes) {
    if (bytes.empty()) return nullptr;
    const HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes.size());
    if (memory == nullptr) return nullptr;
    if (void* to = GlobalLock(memory)) {
        std::memcpy(to, bytes.data(), bytes.size());
        GlobalUnlock(memory);
    }
    IStream* stream = nullptr;
    if (CreateStreamOnHGlobal(memory, TRUE, &stream) != S_OK) {  // the stream frees the memory
        GlobalFree(memory);
        return nullptr;
    }
    std::unique_ptr<gp::Bitmap> image;
    {
        gp::Bitmap source(stream);
        image = CopyImage(source);
    }
    stream->Release();
    return image;
}
}  // namespace

int Overlay::LoadImageFile(const std::filesystem::path& file) { return Keep(ReadImage(file)); }
int Overlay::LoadImageBytes(const std::vector<std::uint8_t>& bytes) { return Keep(ReadImage(bytes)); }

int Overlay::Keep(std::unique_ptr<gp::Bitmap> image) {
    if (image == nullptr) return -1;
    images_.push_back(std::move(image));
    lights_.push_back(false);
    return static_cast<int>(images_.size()) - 1;
}

bool Overlay::ReloadImageFile(int handle, const std::filesystem::path& file) { return Swap(handle, ReadImage(file)); }
bool Overlay::ReloadImageBytes(int handle, const std::vector<std::uint8_t>& bytes) { return Swap(handle, ReadImage(bytes)); }

bool Overlay::Swap(int handle, std::unique_ptr<gp::Bitmap> image) {
    if (handle < 0 || handle >= static_cast<int>(images_.size()) || image == nullptr) return false;
    images_[static_cast<std::size_t>(handle)] = std::move(image);
    for (auto it = sprites_.begin(); it != sprites_.end();) it = std::get<0>(it->first) == handle ? sprites_.erase(it) : std::next(it);
    gate_.Invalidate();  // the same commands, another picture
    return true;
}

Overlay::Picture Overlay::TakePicture(const std::filesystem::path& file) {
    // The middle 70%, 16:9: the game's own HUD is around it.
    constexpr int kWidth = 480, kHeight = 270;
    const int clientWidth = client_.right - client_.left, clientHeight = client_.bottom - client_.top;
    int height = clientHeight * 7 / 10, width = height * 16 / 9;
    if (width > clientWidth) {
        width = clientWidth;
        height = width * 9 / 16;
    }
    if (fixedSize_ || width < 32 || height < 18) return Picture::Failed;
    const HDC screen = GetDC(nullptr);
    if (screen == nullptr) return Picture::Failed;
    BITMAPINFO info{};
    info.bmiHeader.biSize = sizeof(info.bmiHeader);
    info.bmiHeader.biWidth = kWidth;
    info.bmiHeader.biHeight = -kHeight;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    void* bits = nullptr;
    const HDC memory = CreateCompatibleDC(screen);
    const HBITMAP shrunk = CreateDIBSection(nullptr, &info, DIB_RGB_COLORS, &bits, nullptr, 0);
    bool copied = false;
    if (memory != nullptr && shrunk != nullptr) {
        const HGDIOBJ before = SelectObject(memory, shrunk);
        SetStretchBltMode(memory, HALFTONE);
        SetBrushOrgEx(memory, 0, 0, nullptr);
        copied = StretchBlt(memory, 0, 0, kWidth, kHeight, screen, client_.left + (clientWidth - width) / 2,
                            client_.top + (clientHeight - height) / 2, width, height, SRCCOPY) != FALSE;
        GdiFlush();
        SelectObject(memory, before);
    }
    ReleaseDC(nullptr, screen);
    Picture result = Picture::Failed;
    if (copied) {
        auto* pixels = static_cast<std::uint32_t*>(bits);
        std::uint64_t light = 0;
        for (int i = 0; i < kWidth * kHeight; ++i) {
            light += (pixels[i] & 0xFF) + (pixels[i] >> 8 & 0xFF) + (pixels[i] >> 16 & 0xFF);
            pixels[i] |= 0xFF000000u;
        }
        // Black all over: full screen, or a loading screen. A night isn't as dark.
        if (light < static_cast<std::uint64_t>(kWidth) * kHeight * 3 * 2) {
            result = Picture::Dark;
        } else {
            constexpr CLSID kJpeg = {0x557CF401, 0x1A04, 0x11D3, {0x9A, 0x73, 0x00, 0x00, 0xF8, 0x1E, 0xF3, 0x2E}};
            gp::Bitmap bitmap(kWidth, kHeight, kWidth * 4, PixelFormat32bppRGB, static_cast<BYTE*>(bits));
            ULONG quality = 88;
            gp::EncoderParameters how{};
            how.Count = 1;
            how.Parameter[0].Guid = gp::EncoderQuality;
            how.Parameter[0].Type = gp::EncoderParameterValueTypeLong;
            how.Parameter[0].NumberOfValues = 1;
            how.Parameter[0].Value = &quality;
            if (bitmap.Save(file.wstring().c_str(), &kJpeg, &how) == gp::Ok) result = Picture::Taken;
        }
    }
    if (memory != nullptr) DeleteDC(memory);
    if (shrunk != nullptr) DeleteObject(shrunk);
    return result;
}

int Overlay::MakeLight(int width, int height, float (*alpha)(float u, float v)) {
    if (width <= 0 || height <= 0 || alpha == nullptr) return -1;
    auto image = std::make_unique<gp::Bitmap>(width, height, PixelFormat32bppPARGB);
    gp::BitmapData data{};
    gp::Rect all(0, 0, width, height);
    if (image->LockBits(&all, gp::ImageLockModeWrite, PixelFormat32bppPARGB, &data) != gp::Ok) return -1;
    for (int y = 0; y < height; ++y) {
        auto* row = reinterpret_cast<std::uint32_t*>(static_cast<std::uint8_t*>(data.Scan0) + static_cast<std::ptrdiff_t>(y) * data.Stride);
        for (int x = 0; x < width; ++x) {
            const float u = (static_cast<float>(x) + 0.5f) / static_cast<float>(width);
            const float v = (static_cast<float>(y) + 0.5f) / static_cast<float>(height);
            const auto a = static_cast<std::uint32_t>(std::lround(std::clamp(alpha(u, v), 0.0f, 1.0f) * 255.0f));
            row[x] = a * 0x01010101u;  // white, premultiplied
        }
    }
    image->UnlockBits(&data);
    images_.push_back(std::move(image));
    lights_.push_back(true);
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
    dim_ = 0.0f;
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

bool Overlay::SavePng(const std::filesystem::path& file, brand::Rgba background, const std::filesystem::path& backdrop) {
    const int width = static_cast<int>(client_.right - client_.left);
    const int height = static_cast<int>(client_.bottom - client_.top);
    CLSID png{};
    if (width <= 0 || height <= 0 || !PngEncoder(png)) return false;
    // The frame as the screen gets it (DrawSurface), then over the backdrop.
    if (!EnsureSurface(width, height)) return false;
    DrawSurface(0, 0, width, height);
    gp::Bitmap image(width, height, PixelFormat32bppPARGB);
    {
        gp::Graphics graphics(&image);
        graphics.Clear(ToColor(background));
        if (!backdrop.empty()) {
            gp::Bitmap picture(backdrop.wstring().c_str());
            if (picture.GetLastStatus() == gp::Ok) graphics.DrawImage(&picture, 0, 0, width, height);
        }
        if (dim_ > 0.0f) {
            gp::SolidBrush dark(gp::Color(static_cast<BYTE>(dim_ * 255.0f + 0.5f), 0, 0, 0));
            graphics.FillRectangle(&dark, 0, 0, width, height);
        }
        gp::Bitmap frame(surfaceWidth_, surfaceHeight_, surfaceWidth_ * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(bits_));
        graphics.DrawImage(&frame, gp::Rect(0, 0, width, height), 0, 0, width, height, gp::UnitPixel);
    }
    return image.Save(file.wstring().c_str(), &png, nullptr) == gp::Ok;
}

void Overlay::ShowDim(float amount) {
    const int alpha = static_cast<int>(amount * 255.0f + 0.5f);
    if (alpha == 0) {
        if (dimShown_ != 0) ShowWindow(dimWindow_, SW_HIDE);
        dimShown_ = 0;
        return;
    }
    if (dimWindow_ == nullptr) {
        WNDCLASSW type{};
        type.lpfnWndProc = OverlayProc;
        type.hInstance = ThisModule();
        type.lpszClassName = kDimClass;
        type.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
        RegisterClassW(&type);
        dimWindow_ = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOPMOST | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
                                     kDimClass, L"ViceX", WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, type.hInstance, nullptr);
        if (dimWindow_ == nullptr) return;
    }
    if (alpha != dimShown_) SetLayeredWindowAttributes(dimWindow_, 0, static_cast<BYTE>(alpha), LWA_ALPHA);
    if (dimShown_ == 0 || !EqualRect(&dimPlace_, &client_)) {
        // Right under ViceX's own window.
        SetWindowPos(dimWindow_, window_ != nullptr ? window_ : HWND_TOPMOST, client_.left, client_.top, client_.right - client_.left, client_.bottom - client_.top,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
        dimPlace_ = client_;
    }
    dimShown_ = alpha;
}

void Overlay::Hide() {
    ShowDim(0.0f);
    HideDrawing();
}

void Overlay::HideDrawing() {
    if (shown_ && window_ != nullptr) ShowWindow(window_, SW_HIDE);
    shown_ = false;
    gate_.Invalidate();
}

// Once a minute, while the overlay is in use: how many frames were drawn and
// how many were the same as the one on screen and skipped.
void Overlay::ReportFrames() {
    const DWORD now = GetTickCount();
    if (reportedAtMs_ == 0) reportedAtMs_ = now;
    if (now - reportedAtMs_ < 60000) return;
    reportedAtMs_ = now;
    const std::uint64_t presented = gate_.Presented() - reportedPresented_;
    const std::uint64_t skipped = gate_.Skipped() - reportedSkipped_;
    reportedPresented_ = gate_.Presented();
    reportedSkipped_ = gate_.Skipped();
    if (presented + skipped == 0) return;
    vicex::log::Write("Overlay: " + std::to_string(presented) + " frames drawn, " + std::to_string(skipped) +
                      " unchanged frames skipped in the last minute");
}

long long Overlay::DrawForBench() {
    const long clientWidth = client_.right - client_.left;
    const long clientHeight = client_.bottom - client_.top;
    if (commands_.empty() || clientWidth <= 0 || clientHeight <= 0) return 0;
    const int left = std::clamp(static_cast<int>(std::floor(minX_)) - 2, 0, static_cast<int>(clientWidth));
    const int top = std::clamp(static_cast<int>(std::floor(minY_)) - 2, 0, static_cast<int>(clientHeight));
    const int right = std::clamp(static_cast<int>(std::ceil(maxX_)) + 2, 0, static_cast<int>(clientWidth));
    const int bottom = std::clamp(static_cast<int>(std::ceil(maxY_)) + 2, 0, static_cast<int>(clientHeight));
    if (right <= left || bottom <= top || !EnsureSurface(right - left, bottom - top)) return 0;
    DrawSurface(left, top, right - left, bottom - top);
    return static_cast<long long>(right - left) * (bottom - top);
}

namespace {

// a * b / 255, rounded, for a and b up to 255.
inline std::uint32_t Mul255(std::uint32_t v) { return (v + 1 + (v >> 8)) >> 8; }

// A premultiplied pixel over another.
inline std::uint32_t Over(std::uint32_t src, std::uint32_t dst) {
    const std::uint32_t keep = 255 - (src >> 24);
    if (keep == 0) return src;
    const std::uint32_t rb = (dst & 0x00FF00FF) * keep;
    const std::uint32_t ag = ((dst >> 8) & 0x00FF00FF) * keep;
    const std::uint32_t rbOut = ((rb + 0x00010001 + ((rb >> 8) & 0x00FF00FF)) >> 8) & 0x00FF00FF;
    const std::uint32_t agOut = (ag + 0x00010001 + ((ag >> 8) & 0x00FF00FF)) & 0xFF00FF00;
    return src + (rbOut | agOut);
}

// A premultiplied pixel at `alpha` (0 to 255) of its strength.
inline std::uint32_t Fade(std::uint32_t p, std::uint32_t alpha) {
    const std::uint32_t rb = (p & 0x00FF00FF) * alpha;
    const std::uint32_t ag = ((p >> 8) & 0x00FF00FF) * alpha;
    return (((rb + 0x00010001 + ((rb >> 8) & 0x00FF00FF)) >> 8) & 0x00FF00FF) |
           ((ag + 0x00010001 + ((ag >> 8) & 0x00FF00FF)) & 0xFF00FF00);
}

}  // namespace

const Overlay::Sprite* Overlay::SpriteFor(int image, int width, int height, brand::Rgba tint) {
    const std::uint32_t rgb = (static_cast<std::uint32_t>(tint.r) << 16) | (static_cast<std::uint32_t>(tint.g) << 8) | tint.b;
    const auto key = std::make_tuple(image, width, height, rgb);
    if (auto found = sprites_.find(key); found != sprites_.end()) return &found->second;
    if (sprites_.size() >= 512) sprites_.clear();  // sizes that came and went in an animation
    gp::Bitmap* source = images_[static_cast<std::size_t>(image)].get();
    gp::Bitmap scaled(width, height, PixelFormat32bppPARGB);
    {
        gp::Graphics graphics(&scaled);
        graphics.SetPixelOffsetMode(gp::PixelOffsetModeHalf);
        graphics.SetInterpolationMode(gp::InterpolationModeHighQualityBilinear);
        // The game's tint: each channel of the image multiplied by the tint's
        // (its strength is applied when the sprite is drawn).
        gp::ColorMatrix matrix = {{
            {tint.r / 255.0f, 0, 0, 0, 0},
            {0, tint.g / 255.0f, 0, 0, 0},
            {0, 0, tint.b / 255.0f, 0, 0},
            {0, 0, 0, 1, 0},
            {0, 0, 0, 0, 1},
        }};
        gp::ImageAttributes attributes;
        attributes.SetColorMatrix(&matrix);
        attributes.SetWrapMode(gp::WrapModeTileFlipXY);  // no dark fringe where an image is stretched
        graphics.DrawImage(source, gp::RectF(0, 0, static_cast<gp::REAL>(width), static_cast<gp::REAL>(height)), 0, 0,
                           static_cast<gp::REAL>(source->GetWidth()), static_cast<gp::REAL>(source->GetHeight()), gp::UnitPixel,
                           &attributes);
    }
    Sprite sprite;
    sprite.width = width;
    sprite.height = height;
    sprite.pixels.assign(static_cast<std::size_t>(width) * height, 0);
    gp::BitmapData data{};
    gp::Rect all(0, 0, width, height);
    if (scaled.LockBits(&all, gp::ImageLockModeRead, PixelFormat32bppPARGB, &data) == gp::Ok) {
        for (int row = 0; row < height; ++row) {
            std::memcpy(sprite.pixels.data() + static_cast<std::size_t>(row) * width,
                        static_cast<const std::uint8_t*>(data.Scan0) + static_cast<std::ptrdiff_t>(row) * data.Stride,
                        static_cast<std::size_t>(width) * 4);
        }
        scaled.UnlockBits(&data);
    }
    return &sprites_.emplace(key, std::move(sprite)).first->second;
}

namespace {

// Four pixels at a time, with the same arithmetic as Over and Fade above, so
// the result is the same to the bit (the menu benchmark draws the same frames).
// v * k / 255, rounded as Mul255, in 16-bit lanes (v * k is at most 65025).
inline __m128i MulLanes(__m128i v, __m128i k) {
    const __m128i one = _mm_set1_epi16(1);
    const __m128i product = _mm_mullo_epi16(v, k);
    return _mm_srli_epi16(_mm_add_epi16(_mm_add_epi16(product, one), _mm_srli_epi16(product, 8)), 8);
}

// Each pixel's alpha in all four of its lanes.
inline __m128i AlphaLanes(__m128i lanes) {
    return _mm_shufflehi_epi16(_mm_shufflelo_epi16(lanes, _MM_SHUFFLE(3, 3, 3, 3)), _MM_SHUFFLE(3, 3, 3, 3));
}

// Premultiplied src over dst, two pixels in 16-bit lanes each.
inline __m128i OverLanes(__m128i src, __m128i dst) {
    const __m128i keep = _mm_sub_epi16(_mm_set1_epi16(255), AlphaLanes(src));
    return _mm_add_epi16(src, MulLanes(dst, keep));
}

// Blends four source pixels (already premultiplied and faded) over four of the row.
inline void OverFour(const __m128i src, std::uint32_t* row) {
    const __m128i zero = _mm_setzero_si128();
    const __m128i dst = _mm_loadu_si128(reinterpret_cast<const __m128i*>(row));
    const __m128i lo = OverLanes(_mm_unpacklo_epi8(src, zero), _mm_unpacklo_epi8(dst, zero));
    const __m128i hi = OverLanes(_mm_unpackhi_epi8(src, zero), _mm_unpackhi_epi8(dst, zero));
    _mm_storeu_si128(reinterpret_cast<__m128i*>(row), _mm_packus_epi16(lo, hi));
}

}  // namespace

void Overlay::FillBox(const Command& command) {
    const auto& c = command.color;
    const std::uint32_t pixel = (static_cast<std::uint32_t>(c.a) << 24) | (Mul255(c.r * c.a) << 16) | (Mul255(c.g * c.a) << 8) |
                                Mul255(c.b * c.a);
    const int x0 = std::max(0, static_cast<int>(command.x) - targetLeft_);
    const int y0 = std::max(0, static_cast<int>(command.y) - targetTop_);
    const int x1 = std::min(targetWidth_, static_cast<int>(command.x + command.width) - targetLeft_);
    const int y1 = std::min(targetHeight_, static_cast<int>(command.y + command.height) - targetTop_);
    if (c.a == 0) return;
    const __m128i four = _mm_set1_epi32(static_cast<int>(pixel));
    for (int y = y0; y < y1; ++y) {
        auto* row = reinterpret_cast<std::uint32_t*>(targetBits_ + static_cast<std::ptrdiff_t>(y) * targetStride_);
        if (c.a == 255) {
            std::fill(row + x0, row + std::max(x0, x1), pixel);
            continue;
        }
        int x = x0;
        for (; x + 4 <= x1; x += 4) OverFour(four, row + x);
        for (; x < x1; ++x) row[x] = Over(pixel, row[x]);
    }
}

void Overlay::BlitImage(const Command& command) {
    const int left = static_cast<int>(std::lround(command.x));
    const int top = static_cast<int>(std::lround(command.y));
    const int width = static_cast<int>(std::lround(command.x + command.width)) - left;
    const int height = static_cast<int>(std::lround(command.y + command.height)) - top;
    if (width <= 0 || height <= 0 || command.color.a == 0) return;
    const bool light = command.image >= 0 && static_cast<std::size_t>(command.image) < lights_.size() &&
                       lights_[static_cast<std::size_t>(command.image)];
    // A light is scaled once, white, and takes its color here.
    const Sprite* sprite = SpriteFor(command.image, width, height, light ? brand::Rgba{255, 255, 255, 255} : command.color);
    const auto& c = command.color;
    const std::uint32_t alpha = c.a;
    const std::uint32_t tint = (alpha << 24) | (Mul255(c.r * alpha) << 16) | (Mul255(c.g * alpha) << 8) | Mul255(c.b * alpha);
    const __m128i zero = _mm_setzero_si128();
    const __m128i alphaLanes = _mm_set1_epi16(static_cast<short>(alpha));
    const __m128i tintLanes = _mm_unpacklo_epi8(_mm_set1_epi32(static_cast<int>(tint)), zero);
    const int x0 = std::max(0, left - targetLeft_), y0 = std::max(0, top - targetTop_);
    const int x1 = std::min(targetWidth_, left + width - targetLeft_), y1 = std::min(targetHeight_, top + height - targetTop_);
    for (int y = y0; y < y1; ++y) {
        auto* row = reinterpret_cast<std::uint32_t*>(targetBits_ + static_cast<std::ptrdiff_t>(y) * targetStride_);
        const std::uint32_t* src = sprite->pixels.data() + static_cast<std::size_t>(y + targetTop_ - top) * width - (left - targetLeft_);
        int x = x0;
        for (; x + 4 <= x1; x += 4) {
            const __m128i p = _mm_loadu_si128(reinterpret_cast<const __m128i*>(src + x));
            if (_mm_movemask_epi8(_mm_cmpeq_epi32(p, zero)) == 0xFFFF) continue;  // nothing there
            __m128i lo = _mm_unpacklo_epi8(p, zero), hi = _mm_unpackhi_epi8(p, zero);
            if (light) {
                // White: each lane is the light's alpha, so the color times it.
                lo = MulLanes(tintLanes, lo);
                hi = MulLanes(tintLanes, hi);
            } else if (alpha != 255) {
                lo = MulLanes(lo, alphaLanes);
                hi = MulLanes(hi, alphaLanes);
            }
            OverFour(_mm_packus_epi16(lo, hi), row + x);
        }
        for (; x < x1; ++x) {
            std::uint32_t p = src[x];
            if (p == 0) continue;
            if (light) p = Fade(tint, p >> 24);
            else if (alpha != 255) p = Fade(p, alpha);
            row[x] = Over(p, row[x]);
        }
    }
}

void Overlay::DrawSurface(int left, int top, int width, int height) {
    auto* rows = static_cast<std::uint8_t*>(bits_);
    for (int row = 0; row < height; ++row) {
        std::memset(rows + static_cast<std::size_t>(row) * surfaceWidth_ * 4, 0, static_cast<std::size_t>(width) * 4);
    }
    targetBits_ = rows;
    targetStride_ = surfaceWidth_ * 4;
    targetLeft_ = left;
    targetTop_ = top;
    targetWidth_ = width;
    targetHeight_ = height;
    gp::Bitmap surface(surfaceWidth_, surfaceHeight_, surfaceWidth_ * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(bits_));
    gp::Graphics graphics(&surface);
    graphics.SetClip(gp::Rect(0, 0, width, height));
    graphics.TranslateTransform(static_cast<gp::REAL>(-left), static_cast<gp::REAL>(-top));
    graphics.SetPixelOffsetMode(gp::PixelOffsetModeHalf);
    graphics.SetInterpolationMode(gp::InterpolationModeHighQualityBilinear);
    graphics.SetCompositingQuality(gp::CompositingQualityHighSpeed);
    graphics.SetTextRenderingHint(gp::TextRenderingHintAntiAlias);  // ClearType can't draw on a see-through surface
    // GDI+ writes to the surface itself; what it has queued is flushed
    // before a box or a sprite is blended onto the same pixels.
    bool queued = false;
    for (const auto& command : commands_) {
        LARGE_INTEGER a{}, b{}, f{};
        if (benchKinds_) QueryPerformanceCounter(&a);
        if (command.kind == Command::Kind::Box || command.kind == Command::Kind::Image) {
            if (queued) graphics.Flush(gp::FlushIntentionSync);
            queued = false;
            if (command.kind == Command::Kind::Box) FillBox(command);
            else BlitImage(command);
        } else {
            Render(graphics, command);
            queued = true;
        }
        if (benchKinds_) {
            if (queued) graphics.Flush(gp::FlushIntentionSync);
            queued = false;
            QueryPerformanceCounter(&b);
            QueryPerformanceFrequency(&f);
            const int k = static_cast<int>(command.kind);
            benchMs_[k] += 1000.0 * static_cast<double>(b.QuadPart - a.QuadPart) / static_cast<double>(f.QuadPart);
            ++benchCount_[k];
        }
    }
    graphics.Flush(gp::FlushIntentionSync);
}

// The game's window can go over ViceX's while ViceX's stays on screen (VODKA's
// puts itself on top when it gets the focus back): then nothing here is seen,
// the menu included, until ViceX's window goes back over it.
void Overlay::StayAbove() {
    const DWORD now = GetTickCount();
    if (!shown_ || now - checkedAboveMs_ < kStayAboveEveryMs) return;
    checkedAboveMs_ = now;
    // The windows over ViceX's: a few, since it's a topmost one.
    int left = 200;
    for (HWND above = GetWindow(window_, GW_HWNDPREV); above != nullptr && left > 0; above = GetWindow(above, GW_HWNDPREV), --left) {
        if (above != game_) continue;
        SetWindowPos(window_, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        if (dimShown_ != 0) SetWindowPos(dimWindow_, window_, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
        if (!toldAbove_) vicex::log::Write("Overlay: the game's window was over ViceX's; ViceX's is back on top");
        toldAbove_ = true;
        return;
    }
}

void Overlay::Present(bool visible) {
    const long clientWidth = client_.right - client_.left;
    const long clientHeight = client_.bottom - client_.top;
    if (fixedSize_ || !visible || clientWidth <= 0 || clientHeight <= 0) {
        Hide();
        return;
    }
    if (commands_.empty()) {  // nothing over the game, but maybe the game darker (the text box)
        HideDrawing();
        ShowDim(dim_);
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
    ReportFrames();
    StayAbove();
    ShowDim(dim_);
    // The same drawing in the same place as the frame on screen: leave it there.
    const FramePlace place{client_.left + left, client_.top + top, width, height};
    if (shown_ && !gate_.ShouldPresent(commands_, place)) return;
    if (drawEveryMs_ > 0.0) {
        // Not yet: Present comes again next frame, and what's on screen is still told apart from this one.
        const double now = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();
        if (shown_ && now - drawnAtMs_ < drawEveryMs_ - 2.0) return;
        drawnAtMs_ = now;
    }

    DrawSurface(left, top, width, height);

    POINT destination{client_.left + left, client_.top + top};
    SIZE size{width, height};
    POINT source{0, 0};
    BLENDFUNCTION blend{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    if (!UpdateLayeredWindow(window_, nullptr, &destination, &size, memoryDc_, &source, 0, &blend, ULW_ALPHA)) {
        gate_.Invalidate();
        return;
    }
    gate_.Presented(commands_, place);
    if (!shown_) {
        SetWindowPos(window_, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
        shown_ = true;
    }
}

}  // namespace vicex::gta6
