#include "launcher/ui/Gfx.h"

#include <d2d1_1.h>
#include <d2d1_1helper.h>
#include <d2d1effects.h>
#include <d2d1helper.h>
#include <dwrite_1.h>
#include <wincodec.h>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iterator>

#include "launcher/resource.h"

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "dxguid.lib")

namespace vicex::ui {

namespace {

template <typename T>
void SafeRelease(T*& p) {
    if (p != nullptr) {
        p->Release();
        p = nullptr;
    }
}

D2D1_COLOR_F ToD2D(const Color& c) { return D2D1::ColorF(c.r, c.g, c.b, c.a); }
D2D1_RECT_F ToD2D(const Rect& r) { return D2D1::RectF(r.x, r.y, r.x + r.w, r.y + r.h); }
D2D1_ROUNDED_RECT Round(const Rect& r, float radius) {
    const float rr = std::max(0.0f, std::min(radius, std::min(r.w, r.h) / 2.0f));
    return D2D1::RoundedRect(ToD2D(r), rr, rr);
}

constexpr float kPi = 3.14159265358979f;

// The ViceX mark, from the brand's launcher-mark.png (512 x 399).
constexpr float kMarkW = 512.0f;
constexpr float kMarkH = 399.0f;
const float kOuterV[] = {0, 0, 95, 0, 225, 297, 287, 297, 417, 0, 512, 0, 335, 399, 177, 399};
const float kInnerV[] = {137, 0, 218, 0, 256, 85, 294, 0, 373, 0, 260, 257, 252, 257};

std::uint64_t Fnv(std::uint64_t h, const void* data, std::size_t n) {
    const auto* p = static_cast<const unsigned char*>(data);
    for (std::size_t i = 0; i < n; ++i) {
        h ^= p[i];
        h *= 1099511628211ull;
    }
    return h;
}

}  // namespace

Color Hex(std::uint32_t rgb, float alpha) {
    return {static_cast<float>((rgb >> 16) & 0xFF) / 255.0f, static_cast<float>((rgb >> 8) & 0xFF) / 255.0f,
            static_cast<float>(rgb & 0xFF) / 255.0f, alpha};
}

Color Mix(const Color& a, const Color& b, float t) {
    t = std::clamp(t, 0.0f, 1.0f);
    return {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t, a.a + (b.a - a.a) * t};
}

Gfx::~Gfx() {
    Release();
    for (auto& [k, f] : formats_) SafeRelease(f);
    SafeRelease(wic_);
    SafeRelease(dwrite_);
    SafeRelease(d2d_);
}

void Gfx::Release() {
    for (auto& [k, b] : bitmaps_) SafeRelease(b);
    bitmaps_.clear();
    for (auto& [k, g] : gradients_) SafeRelease(g);
    gradients_.clear();
    SafeRelease(brush_);
    SafeRelease(grain_);
    SafeRelease(dots_);
    dotsKey_ = 0;
    SafeRelease(blur_);
    SafeRelease(context_);
    SafeRelease(backdrop_);
    backdropReady_ = false;
    hwndTarget_ = nullptr;
    target_ = nullptr;
    SafeRelease(main_);
    SafeRelease(wicBitmap_);
}

bool Gfx::Init() {
    if (FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &d2d_))) return false;
    if (FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory),
                                   reinterpret_cast<IUnknown**>(&dwrite_)))) {
        return false;
    }
    if (FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&wic_)))) {
        return false;
    }
    // Segoe UI Variable (Windows 11) for headings and text, Bahnschrift for
    // numbers and the small letter-spaced labels (technical, like the
    // brand's Space Grotesk), Cascadia Mono for paths. Windows 10 falls back
    // to Segoe UI and Consolas.
    IDWriteFontCollection* fonts = nullptr;
    if (SUCCEEDED(dwrite_->GetSystemFontCollection(&fonts))) {
        auto has = [&](const wchar_t* name) {
            UINT32 index = 0;
            BOOL exists = FALSE;
            fonts->FindFamilyName(name, &index, &exists);
            return exists != FALSE;
        };
        if (has(L"Segoe UI Variable Display")) displayFace_ = L"Segoe UI Variable Display";
        if (has(L"Segoe UI Variable Text")) textFace_ = L"Segoe UI Variable Text";
        numberFace_ = has(L"Bahnschrift") ? L"Bahnschrift" : displayFace_;
        if (has(L"Cascadia Mono")) monoFace_ = L"Cascadia Mono";
        fonts->Release();
    }
    return true;
}

bool Gfx::BindWindow(HWND window, UINT dpi) {
    Release();
    lost_ = false;
    window_ = window;
    RECT client{};
    GetClientRect(window, &client);
    const D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_IGNORE),
        static_cast<float>(dpi), static_cast<float>(dpi));
    const D2D1_HWND_RENDER_TARGET_PROPERTIES hwndProps =
        D2D1::HwndRenderTargetProperties(window, D2D1::SizeU(static_cast<UINT32>(std::max<LONG>(1, client.right)),
                                                             static_cast<UINT32>(std::max<LONG>(1, client.bottom))));
    if (FAILED(d2d_->CreateHwndRenderTarget(props, hwndProps, &hwndTarget_))) return false;
    main_ = hwndTarget_;
    target_ = main_;
    dpiScale_ = static_cast<float>(dpi) / 96.0f;
    width_ = static_cast<float>(client.right) / dpiScale_;
    height_ = static_cast<float>(client.bottom) / dpiScale_;
    return CreateTargetResources();
}

void Gfx::Resize(UINT width, UINT height, UINT dpi) {
    if (hwndTarget_ == nullptr) return;
    hwndTarget_->SetDpi(static_cast<float>(dpi), static_cast<float>(dpi));
    hwndTarget_->Resize(D2D1::SizeU(std::max(1u, width), std::max(1u, height)));
    dpiScale_ = static_cast<float>(dpi) / 96.0f;
    width_ = static_cast<float>(width) / dpiScale_;
    height_ = static_cast<float>(height) / dpiScale_;
    SafeRelease(backdrop_);  // made again at the new size
    backdropReady_ = false;
}

bool Gfx::BindImage(UINT width, UINT height, float scale) {
    Release();
    const UINT pw = static_cast<UINT>(std::lround(static_cast<float>(width) * scale));
    const UINT ph = static_cast<UINT>(std::lround(static_cast<float>(height) * scale));
    if (FAILED(wic_->CreateBitmap(pw, ph, GUID_WICPixelFormat32bppPBGRA, WICBitmapCacheOnLoad, &wicBitmap_))) return false;
    const D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
        D2D1_RENDER_TARGET_TYPE_DEFAULT, D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED),
        96.0f * scale, 96.0f * scale);
    if (FAILED(d2d_->CreateWicBitmapRenderTarget(wicBitmap_, props, &main_))) return false;
    target_ = main_;
    dpiScale_ = scale;
    width_ = static_cast<float>(width);
    height_ = static_cast<float>(height);
    return CreateTargetResources();
}

bool Gfx::SavePng(const std::wstring& file) {
    if (wicBitmap_ == nullptr) return false;
    IWICStream* stream = nullptr;
    IWICBitmapEncoder* encoder = nullptr;
    IWICBitmapFrameEncode* frame = nullptr;
    bool ok = SUCCEEDED(wic_->CreateStream(&stream)) &&
              SUCCEEDED(stream->InitializeFromFilename(file.c_str(), GENERIC_WRITE)) &&
              SUCCEEDED(wic_->CreateEncoder(GUID_ContainerFormatPng, nullptr, &encoder)) &&
              SUCCEEDED(encoder->Initialize(stream, WICBitmapEncoderNoCache)) &&
              SUCCEEDED(encoder->CreateNewFrame(&frame, nullptr)) && SUCCEEDED(frame->Initialize(nullptr));
    if (ok) {
        UINT w = 0, h = 0;
        wicBitmap_->GetSize(&w, &h);
        WICPixelFormatGUID format = GUID_WICPixelFormat32bppPBGRA;
        ok = SUCCEEDED(frame->SetSize(w, h)) && SUCCEEDED(frame->SetPixelFormat(&format)) &&
             SUCCEEDED(frame->WriteSource(wicBitmap_, nullptr)) && SUCCEEDED(frame->Commit()) &&
             SUCCEEDED(encoder->Commit());
    }
    SafeRelease(frame);
    SafeRelease(encoder);
    SafeRelease(stream);
    return ok;
}

bool Gfx::CreateTargetResources() {
    if (FAILED(target_->CreateSolidColorBrush(D2D1::ColorF(1, 1, 1, 1), &brush_))) return false;
    target_->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    const HMODULE module = GetModuleHandleW(nullptr);
    const std::pair<Image, int> images[] = {{Image::Tile, IDR_TILE}, {Image::Mark, IDR_MARK}, {Image::Wordmark, IDR_WORDMARK}};
    for (const auto& [image, id] : images) {
        const HRSRC res = FindResourceW(module, MAKEINTRESOURCEW(id), MAKEINTRESOURCEW(10));
        if (res == nullptr) continue;
        const auto* bytes = static_cast<const BYTE*>(LockResource(LoadResource(module, res)));
        const DWORD size = SizeofResource(module, res);
        IWICStream* stream = nullptr;
        IWICBitmapDecoder* decoder = nullptr;
        IWICBitmapFrameDecode* frame = nullptr;
        IWICFormatConverter* converter = nullptr;
        if (bytes != nullptr && SUCCEEDED(wic_->CreateStream(&stream)) &&
            SUCCEEDED(stream->InitializeFromMemory(const_cast<BYTE*>(bytes), size)) &&
            SUCCEEDED(wic_->CreateDecoderFromStream(stream, nullptr, WICDecodeMetadataCacheOnDemand, &decoder)) &&
            SUCCEEDED(decoder->GetFrame(0, &frame)) && SUCCEEDED(wic_->CreateFormatConverter(&converter)) &&
            SUCCEEDED(converter->Initialize(frame, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, nullptr, 0.0,
                                            WICBitmapPaletteTypeCustom))) {
            ID2D1Bitmap* bitmap = nullptr;
            if (SUCCEEDED(target_->CreateBitmapFromWicBitmap(converter, nullptr, &bitmap))) {
                bitmaps_[static_cast<int>(image)] = bitmap;
            }
        }
        SafeRelease(converter);
        SafeRelease(frame);
        SafeRelease(decoder);
        SafeRelease(stream);
    }

    // Film grain: 128 x 128 pixels of faint light and dark specks, tiled.
    {
        constexpr UINT kSize = 128;
        std::vector<std::uint32_t> pixels(kSize * kSize);
        std::uint32_t seed = 0x9E3779B9u;
        for (std::uint32_t& px : pixels) {
            seed ^= seed << 13;
            seed ^= seed >> 17;
            seed ^= seed << 5;
            const std::uint32_t a = (seed >> 8) % 26;  // up to ~10% before the brush's own opacity
            const std::uint32_t v = (seed & 1u) ? a : 0;  // premultiplied: white specks or black ones
            px = (a << 24) | (v << 16) | (v << 8) | v;
        }
        ID2D1Bitmap* noise = nullptr;
        const D2D1_BITMAP_PROPERTIES bp = D2D1::BitmapProperties(
            D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM, D2D1_ALPHA_MODE_PREMULTIPLIED), 96.0f * dpiScale_, 96.0f * dpiScale_);
        if (SUCCEEDED(target_->CreateBitmap(D2D1::SizeU(kSize, kSize), pixels.data(), kSize * 4, bp, &noise))) {
            target_->CreateBitmapBrush(noise, D2D1::BitmapBrushProperties(D2D1_EXTEND_MODE_WRAP, D2D1_EXTEND_MODE_WRAP), &grain_);
            noise->Release();
        }
    }

    // The blur for frosted glass needs Direct2D 1.1 (Windows 8 and later).
    if (SUCCEEDED(target_->QueryInterface(__uuidof(ID2D1DeviceContext), reinterpret_cast<void**>(&context_)))) {
        if (FAILED(context_->CreateEffect(CLSID_D2D1GaussianBlur, &blur_))) {
            SafeRelease(context_);
        } else {
            blur_->SetValue(D2D1_GAUSSIANBLUR_PROP_BORDER_MODE, D2D1_BORDER_MODE_HARD);
            blur_->SetValue(D2D1_GAUSSIANBLUR_PROP_OPTIMIZATION, D2D1_GAUSSIANBLUR_OPTIMIZATION_BALANCED);
        }
    }
    return true;
}

void Gfx::Begin() {
    target_ = main_;
    target_->BeginDraw();
    target_->SetTransform(D2D1::Matrix3x2F::Identity());
    layerDepth_.clear();
    saved_.clear();
    backdropReady_ = false;
}

bool Gfx::End() {
    if (target_ != main_) EndBackdrop();
    while (!layerDepth_.empty()) {
        if (layerDepth_.back() == 1) {
            PopLayer();
        } else {
            PopClip();
        }
    }
    const HRESULT hr = target_->EndDraw();
    lost_ = hr == D2DERR_RECREATE_TARGET;
    // Too many gradients means something draws a new one each frame (an
    // animated color): start over rather than grow.
    if (gradients_.size() > 512) {
        for (auto& [k, g] : gradients_) SafeRelease(g);
        gradients_.clear();
    }
    return !lost_;
}

ID2D1SolidColorBrush* Gfx::Brush(Color c) {
    brush_->SetColor(ToD2D(c));
    return brush_;
}

ID2D1GradientStopCollection* Gfx::Gradient(Stops stops) {
    // Colors are rounded to 1/1024 so a slowly animated one reuses its stops.
    std::uint64_t key = 1469598103934665603ull;
    std::vector<D2D1_GRADIENT_STOP> list;
    list.reserve(stops.size());
    for (const Stop& s : stops) {
        const int q[5] = {static_cast<int>(s.at * 1024), static_cast<int>(s.c.r * 1024), static_cast<int>(s.c.g * 1024),
                          static_cast<int>(s.c.b * 1024), static_cast<int>(s.c.a * 1024)};
        key = Fnv(key, q, sizeof q);
        list.push_back({std::clamp(s.at, 0.0f, 1.0f), ToD2D(s.c)});
    }
    const auto found = gradients_.find(key);
    if (found != gradients_.end()) return found->second;
    ID2D1GradientStopCollection* collection = nullptr;
    if (FAILED(target_->CreateGradientStopCollection(list.data(), static_cast<UINT32>(list.size()), &collection))) return nullptr;
    gradients_[key] = collection;
    return collection;
}

void Gfx::Clear(Color c) { target_->Clear(ToD2D(c)); }
void Gfx::FillRect(Rect r, Color c) { target_->FillRectangle(ToD2D(r), Brush(c)); }
void Gfx::FillRound(Rect r, float radius, Color c) { target_->FillRoundedRectangle(Round(r, radius), Brush(c)); }

void Gfx::StrokeRound(Rect r, float radius, Color c, float width) {
    const Rect inner = r.Inset(width / 2.0f);
    target_->DrawRoundedRectangle(Round(inner, std::max(0.0f, radius - width / 2.0f)), Brush(c), width);
}

void Gfx::FillRoundGradient(Rect r, float radius, Color from, Color to, bool horizontal) {
    FillRoundLinear(r, radius, r.x, r.y, horizontal ? r.Right() : r.x, horizontal ? r.y : r.Bottom(), {{0.0f, from}, {1.0f, to}});
}

void Gfx::FillRoundLinear(Rect r, float radius, float x0, float y0, float x1, float y1, Stops stops) {
    if (r.w <= 0 || r.h <= 0) return;
    ID2D1GradientStopCollection* collection = Gradient(stops);
    if (collection == nullptr) return;
    ID2D1LinearGradientBrush* brush = nullptr;
    if (SUCCEEDED(target_->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties(D2D1::Point2F(x0, y0), D2D1::Point2F(x1, y1)), collection, &brush))) {
        if (radius <= 0) {
            target_->FillRectangle(ToD2D(r), brush);
        } else {
            target_->FillRoundedRectangle(Round(r, radius), brush);
        }
        brush->Release();
    }
}

void Gfx::StrokeRoundLinear(Rect r, float radius, float x0, float y0, float x1, float y1, Stops stops, float width) {
    ID2D1GradientStopCollection* collection = Gradient(stops);
    if (collection == nullptr) return;
    ID2D1LinearGradientBrush* brush = nullptr;
    if (SUCCEEDED(target_->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties(D2D1::Point2F(x0, y0), D2D1::Point2F(x1, y1)), collection, &brush))) {
        const Rect inner = r.Inset(width / 2.0f);
        target_->DrawRoundedRectangle(Round(inner, std::max(0.0f, radius - width / 2.0f)), brush, width);
        brush->Release();
    }
}

void Gfx::FillRoundRadial(Rect r, float radius, float cx, float cy, float rx, float ry, Stops stops) {
    if (r.w <= 0 || r.h <= 0 || rx <= 0 || ry <= 0) return;
    ID2D1GradientStopCollection* collection = Gradient(stops);
    if (collection == nullptr) return;
    ID2D1RadialGradientBrush* brush = nullptr;
    if (SUCCEEDED(target_->CreateRadialGradientBrush(
            D2D1::RadialGradientBrushProperties(D2D1::Point2F(cx, cy), D2D1::Point2F(0, 0), rx, ry), collection, &brush))) {
        if (radius <= 0) {
            target_->FillRectangle(ToD2D(r), brush);
        } else {
            target_->FillRoundedRectangle(Round(r, radius), brush);
        }
        brush->Release();
    }
}

void Gfx::FillEllipse(float cx, float cy, float rx, float ry, Color c) {
    target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), rx, ry), Brush(c));
}

void Gfx::StrokeEllipse(float cx, float cy, float rx, float ry, Color c, float width) {
    target_->DrawEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), rx, ry), Brush(c), width);
}

void Gfx::Glow(float cx, float cy, float rx, float ry, Color c) {
    if (c.a <= 0.002f || rx <= 0 || ry <= 0) return;
    // The stops use the color at full strength and the brush's opacity
    // carries its alpha, so a glow that fades or twinkles reuses one cached
    // gradient instead of making a new one every frame.
    const Color full{c.r, c.g, c.b, 1.0f};
    ID2D1GradientStopCollection* collection =
        Gradient({{0.0f, full}, {0.45f, full.WithAlpha(0.42f)}, {0.75f, full.WithAlpha(0.12f)}, {1.0f, full.WithAlpha(0.0f)}});
    if (collection == nullptr) return;
    ID2D1RadialGradientBrush* brush = nullptr;
    if (SUCCEEDED(target_->CreateRadialGradientBrush(
            D2D1::RadialGradientBrushProperties(D2D1::Point2F(cx, cy), D2D1::Point2F(0, 0), rx, ry),
            D2D1::BrushProperties(std::min(c.a, 1.0f)), collection, &brush))) {
        target_->FillEllipse(D2D1::Ellipse(D2D1::Point2F(cx, cy), rx, ry), brush);
        brush->Release();
    }
}

void Gfx::Shadow(Rect r, float radius, float blur, Color c, float dy) {
    if (c.a <= 0.002f || blur <= 0) return;
    // Rings from wide and faint to tight: their alphas add up to c.a under
    // the shape and fade out over `blur`.
    constexpr int kSteps = 7;
    const float each = 1.0f - std::pow(1.0f - std::min(c.a, 0.95f), 1.0f / static_cast<float>(kSteps));
    for (int i = 0; i < kSteps; ++i) {
        const float k = 1.0f - static_cast<float>(i) / static_cast<float>(kSteps);
        const float grow = blur * k * 0.85f;
        FillRound({r.x - grow, r.y - grow + dy, r.w + 2 * grow, r.h + 2 * grow}, radius + grow, c.WithAlpha(each / std::max(c.a, 0.001f)));
    }
}

void Gfx::BorderLight(Rect r, float radius, float angleDeg, Color c, float width, float spread) {
    if (c.a <= 0.002f) return;
    const float a = angleDeg * kPi / 180.0f;
    // Where the angle meets the border (on the rectangle, not an ellipse).
    const float dx = std::sin(a);
    const float dy = -std::cos(a);
    const float hx = r.w / 2, hy = r.h / 2;
    const float t = std::min(std::abs(dx) > 1e-4f ? hx / std::abs(dx) : 1e9f, std::abs(dy) > 1e-4f ? hy / std::abs(dy) : 1e9f);
    const float px = r.Cx() + dx * t;
    const float py = r.Cy() + dy * t;
    const float reach = std::max(r.w, r.h) * spread + radius;
    // Full-strength stops and the alpha as brush opacity, as in Glow.
    const Color full{c.r, c.g, c.b, 1.0f};
    ID2D1GradientStopCollection* collection =
        Gradient({{0.0f, full}, {0.35f, full.WithAlpha(0.55f)}, {1.0f, full.WithAlpha(0.0f)}});
    if (collection == nullptr) return;
    ID2D1RadialGradientBrush* brush = nullptr;
    if (SUCCEEDED(target_->CreateRadialGradientBrush(
            D2D1::RadialGradientBrushProperties(D2D1::Point2F(px, py), D2D1::Point2F(0, 0), reach, reach),
            D2D1::BrushProperties(std::min(c.a, 1.0f)), collection, &brush))) {
        const Rect inner = r.Inset(width / 2.0f);
        target_->DrawRoundedRectangle(Round(inner, std::max(0.0f, radius - width / 2.0f)), brush, width);
        brush->Release();
    }
}

void Gfx::Grain(Rect r, float opacity) {
    if (grain_ == nullptr || opacity <= 0) return;
    grain_->SetOpacity(std::clamp(opacity, 0.0f, 1.0f));
    target_->FillRectangle(ToD2D(r), grain_);
}

void Gfx::DotGrid(Rect r, float step, float cx, float cy, float reach, Color c) {
    if (c.a <= 0.002f || step < 4 || r.w < 1 || r.h < 1) return;
    // The grid is drawn once into an image and reused while nothing about it changes.
    const float key[9] = {r.w, r.h, step, cx - r.x, cy - r.y, reach, c.r, c.g, c.b};
    std::uint64_t k = Fnv(1469598103934665603ull, key, sizeof key);
    k = Fnv(k, &c.a, sizeof c.a);
    if (dots_ == nullptr || dotsKey_ != k) {
        SafeRelease(dots_);
        ID2D1BitmapRenderTarget* rt = nullptr;
        if (FAILED(target_->CreateCompatibleRenderTarget(D2D1::SizeF(r.w, r.h), &rt))) return;
        rt->BeginDraw();
        rt->Clear(D2D1::ColorF(0, 0, 0, 0));
        ID2D1SolidColorBrush* dot = nullptr;
        rt->CreateSolidColorBrush(ToD2D(c), &dot);
        const float lx = cx - r.x, ly = cy - r.y;
        for (float y = step / 2; y < r.h; y += step) {
            for (float x = step / 2; x < r.w; x += step) {
                const float d = std::sqrt((x - lx) * (x - lx) + (y - ly) * (y - ly)) / reach;
                if (d >= 1.0f || dot == nullptr) continue;
                const float f = (1.0f - d) * (1.0f - d);
                dot->SetColor(ToD2D(c.WithAlpha(f)));
                rt->FillEllipse(D2D1::Ellipse(D2D1::Point2F(x, y), 0.85f, 0.85f), dot);
            }
        }
        SafeRelease(dot);
        rt->EndDraw();
        rt->GetBitmap(&dots_);
        rt->Release();
        dotsKey_ = k;
    }
    if (dots_ != nullptr) target_->DrawBitmap(dots_, ToD2D(r), 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
}

void Gfx::Line(float x0, float y0, float x1, float y1, Color c, float width) {
    ID2D1StrokeStyle* style = nullptr;
    d2d_->CreateStrokeStyle(D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND,
                                                        D2D1_LINE_JOIN_ROUND),
                            nullptr, 0, &style);
    target_->DrawLine(D2D1::Point2F(x0, y0), D2D1::Point2F(x1, y1), Brush(c), width, style);
    SafeRelease(style);
}

void Gfx::LineGradient(float x0, float y0, float x1, float y1, Stops stops, float width) {
    ID2D1GradientStopCollection* collection = Gradient(stops);
    if (collection == nullptr) return;
    ID2D1LinearGradientBrush* brush = nullptr;
    if (SUCCEEDED(target_->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties(D2D1::Point2F(x0, y0), D2D1::Point2F(x1, y1)), collection, &brush))) {
        target_->DrawLine(D2D1::Point2F(x0, y0), D2D1::Point2F(x1, y1), brush, width);
        brush->Release();
    }
}

void Gfx::Arc(float cx, float cy, float r, float fromDeg, float toDeg, Color c, float width) {
    if (toDeg - fromDeg >= 359.9f) {
        StrokeEllipse(cx, cy, r, r, c, width);
        return;
    }
    auto point = [&](float deg) {
        const float rad = (deg - 90.0f) * kPi / 180.0f;
        return D2D1::Point2F(cx + r * std::cos(rad), cy + r * std::sin(rad));
    };
    ID2D1PathGeometry* path = nullptr;
    if (FAILED(d2d_->CreatePathGeometry(&path))) return;
    ID2D1GeometrySink* sink = nullptr;
    if (SUCCEEDED(path->Open(&sink))) {
        sink->BeginFigure(point(fromDeg), D2D1_FIGURE_BEGIN_HOLLOW);
        sink->AddArc(D2D1::ArcSegment(point(toDeg), D2D1::SizeF(r, r), 0.0f, D2D1_SWEEP_DIRECTION_CLOCKWISE,
                                      toDeg - fromDeg > 180.0f ? D2D1_ARC_SIZE_LARGE : D2D1_ARC_SIZE_SMALL));
        sink->EndFigure(D2D1_FIGURE_END_OPEN);
        sink->Close();
        sink->Release();
        ID2D1StrokeStyle* style = nullptr;
        d2d_->CreateStrokeStyle(D2D1::StrokeStyleProperties(D2D1_CAP_STYLE_ROUND, D2D1_CAP_STYLE_ROUND), nullptr, 0, &style);
        target_->DrawGeometry(path, Brush(c), width, style);
        SafeRelease(style);
    }
    path->Release();
}

namespace {

ID2D1PathGeometry* Polygon(ID2D1Factory* d2d, const float* pts, std::size_t count, float ox, float oy, float k) {
    if (count < 6) return nullptr;
    ID2D1PathGeometry* path = nullptr;
    if (FAILED(d2d->CreatePathGeometry(&path))) return nullptr;
    ID2D1GeometrySink* sink = nullptr;
    if (SUCCEEDED(path->Open(&sink))) {
        sink->BeginFigure(D2D1::Point2F(ox + pts[0] * k, oy + pts[1] * k), D2D1_FIGURE_BEGIN_FILLED);
        for (std::size_t i = 2; i + 1 < count; i += 2) sink->AddLine(D2D1::Point2F(ox + pts[i] * k, oy + pts[i + 1] * k));
        sink->EndFigure(D2D1_FIGURE_END_CLOSED);
        sink->Close();
        sink->Release();
    }
    return path;
}

}  // namespace

void Gfx::FillPolygon(const std::vector<float>& points, Color c) {
    ID2D1PathGeometry* path = Polygon(d2d_, points.data(), points.size(), 0, 0, 1);
    if (path == nullptr) return;
    target_->FillGeometry(path, Brush(c));
    path->Release();
}

void Gfx::StrokePolygon(const std::vector<float>& points, Color c, float width) {
    ID2D1PathGeometry* path = Polygon(d2d_, points.data(), points.size(), 0, 0, 1);
    if (path == nullptr) return;
    target_->DrawGeometry(path, Brush(c), width);
    path->Release();
}

void Gfx::Mark(float cx, float cy, float h, Color outerTop, Color outerBottom, Color inner) {
    const float k = h / kMarkH;
    const float ox = cx - kMarkW * k / 2;
    const float oy = cy - h / 2;
    if (ID2D1PathGeometry* outer = Polygon(d2d_, kOuterV, std::size(kOuterV), ox, oy, k)) {
        ID2D1GradientStopCollection* collection = Gradient({{0.0f, outerTop}, {1.0f, outerBottom}});
        ID2D1LinearGradientBrush* brush = nullptr;
        if (collection != nullptr &&
            SUCCEEDED(target_->CreateLinearGradientBrush(
                D2D1::LinearGradientBrushProperties(D2D1::Point2F(cx, oy), D2D1::Point2F(cx, oy + h)), collection, &brush))) {
            target_->FillGeometry(outer, brush);
            brush->Release();
        }
        outer->Release();
    }
    if (ID2D1PathGeometry* in = Polygon(d2d_, kInnerV, std::size(kInnerV), ox, oy, k)) {
        target_->FillGeometry(in, Brush(inner));
        in->Release();
    }
}

IDWriteTextFormat* Gfx::Format(Font font, Align align, bool wrap, bool vcenter) {
    const int key = static_cast<int>(font) * 100 + static_cast<int>(align) * 10 + (wrap ? 2 : 0) + (vcenter ? 1 : 0);
    const auto found = formats_.find(key);
    if (found != formats_.end()) return found->second;
    enum Face { Display, Text, Number, MonoFace };
    struct Spec {
        Face face;
        float size;
        DWRITE_FONT_WEIGHT weight;
    };
    Spec s{Text, 14.0f, DWRITE_FONT_WEIGHT_NORMAL};
    switch (font) {
        case Font::Hero: s = {Display, 32.0f, DWRITE_FONT_WEIGHT_LIGHT}; break;
        case Font::HeroStrong: s = {Display, 32.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD}; break;
        case Font::PageTitle: s = {Display, 30.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD}; break;
        case Font::CardTitle: s = {Display, 25.0f, DWRITE_FONT_WEIGHT_BOLD}; break;
        case Font::Title: s = {Display, 16.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD}; break;
        case Font::Section: s = {Number, 10.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD}; break;
        case Font::Body: s = {Text, 14.0f, DWRITE_FONT_WEIGHT_NORMAL}; break;
        case Font::BodyStrong: s = {Text, 14.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD}; break;
        case Font::Small: s = {Text, 12.5f, DWRITE_FONT_WEIGHT_NORMAL}; break;
        case Font::SmallStrong: s = {Text, 12.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD}; break;
        case Font::Tiny: s = {Text, 11.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD}; break;
        case Font::Button: s = {Text, 13.5f, DWRITE_FONT_WEIGHT_SEMI_BOLD}; break;
        case Font::Stat: s = {Number, 23.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD}; break;
        case Font::StatSmall: s = {Number, 15.0f, DWRITE_FONT_WEIGHT_SEMI_BOLD}; break;
        case Font::Mono: s = {MonoFace, 12.0f, DWRITE_FONT_WEIGHT_NORMAL}; break;
    }
    const wchar_t* face = s.face == Display  ? displayFace_.c_str()
                          : s.face == Number ? numberFace_.c_str()
                          : s.face == MonoFace ? monoFace_.c_str()
                                               : textFace_.c_str();
    IDWriteTextFormat* format = nullptr;
    if (FAILED(dwrite_->CreateTextFormat(face, nullptr, s.weight, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                         s.size, L"en-us", &format))) {
        dwrite_->CreateTextFormat(L"Segoe UI", nullptr, s.weight, DWRITE_FONT_STYLE_NORMAL, DWRITE_FONT_STRETCH_NORMAL,
                                  s.size, L"en-us", &format);
    }
    if (format == nullptr) return nullptr;
    format->SetTextAlignment(align == Align::Left     ? DWRITE_TEXT_ALIGNMENT_LEADING
                             : align == Align::Center ? DWRITE_TEXT_ALIGNMENT_CENTER
                                                      : DWRITE_TEXT_ALIGNMENT_TRAILING);
    format->SetParagraphAlignment(vcenter ? DWRITE_PARAGRAPH_ALIGNMENT_CENTER : DWRITE_PARAGRAPH_ALIGNMENT_NEAR);
    format->SetWordWrapping(wrap ? DWRITE_WORD_WRAPPING_WRAP : DWRITE_WORD_WRAPPING_NO_WRAP);
    if (wrap) {
        // A little more air between wrapped lines.
        format->SetLineSpacing(DWRITE_LINE_SPACING_METHOD_UNIFORM, s.size * 1.42f, s.size * 1.12f);
    } else {
        IDWriteInlineObject* ellipsis = nullptr;
        if (SUCCEEDED(dwrite_->CreateEllipsisTrimmingSign(format, &ellipsis))) {
            const DWRITE_TRIMMING trimming{DWRITE_TRIMMING_GRANULARITY_CHARACTER, 0, 0};
            format->SetTrimming(&trimming, ellipsis);
            ellipsis->Release();
        }
    }
    formats_[key] = format;
    return format;
}

float Gfx::Tracking(Font font) const {
    switch (font) {
        case Font::Section: return 1.3f;
        case Font::Tiny: return 0.2f;
        case Font::Stat:
        case Font::StatSmall: return 0.3f;
        default: return 0.0f;
    }
}

namespace {

// A layout with letter spacing (DirectWrite 1.1); null where there's none.
IDWriteTextLayout* TrackedLayout(IDWriteFactory* dw, IDWriteTextFormat* format, const std::wstring& text, float w, float h,
                                 float tracking) {
    IDWriteTextLayout* layout = nullptr;
    if (FAILED(dw->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()), format, std::max(1.0f, w),
                                    std::max(1.0f, h), &layout))) {
        return nullptr;
    }
    IDWriteTextLayout1* l1 = nullptr;
    if (tracking != 0.0f && SUCCEEDED(layout->QueryInterface(__uuidof(IDWriteTextLayout1), reinterpret_cast<void**>(&l1)))) {
        l1->SetCharacterSpacing(0.0f, tracking, 0.0f, DWRITE_TEXT_RANGE{0, static_cast<UINT32>(text.size())});
        l1->Release();
    }
    return layout;
}

}  // namespace

void Gfx::Text(const std::wstring& text, Rect box, Font font, Color c, Align align, bool wrap, bool vcenter) {
    if (text.empty() || box.w <= 0 || box.h <= 0) return;
    IDWriteTextFormat* format = Format(font, align, wrap, vcenter);
    if (format == nullptr) return;
    const float tracking = Tracking(font);
    if (tracking != 0.0f) {
        if (IDWriteTextLayout* layout = TrackedLayout(dwrite_, format, text, box.w, box.h, tracking)) {
            target_->PushAxisAlignedClip(ToD2D(box), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
            target_->DrawTextLayout(D2D1::Point2F(box.x, box.y), layout, Brush(c));
            target_->PopAxisAlignedClip();
            layout->Release();
            return;
        }
    }
    target_->DrawText(text.c_str(), static_cast<UINT32>(text.size()), format, ToD2D(box), Brush(c),
                      D2D1_DRAW_TEXT_OPTIONS_CLIP);
}

void Gfx::TextLinear(const std::wstring& text, Rect box, Font font, float x0, float y0, float x1, float y1, Stops stops,
                     Align align) {
    if (text.empty() || box.w <= 0 || box.h <= 0) return;
    IDWriteTextFormat* format = Format(font, align, false, true);
    ID2D1GradientStopCollection* collection = Gradient(stops);
    if (format == nullptr || collection == nullptr) return;
    ID2D1LinearGradientBrush* brush = nullptr;
    if (SUCCEEDED(target_->CreateLinearGradientBrush(
            D2D1::LinearGradientBrushProperties(D2D1::Point2F(x0, y0), D2D1::Point2F(x1, y1)), collection, &brush))) {
        target_->DrawText(text.c_str(), static_cast<UINT32>(text.size()), format, ToD2D(box), brush, D2D1_DRAW_TEXT_OPTIONS_CLIP);
        brush->Release();
    }
}

float Gfx::TextWidth(const std::wstring& text, Font font) {
    IDWriteTextFormat* format = Format(font, Align::Left, false, false);
    if (format == nullptr) return 0;
    IDWriteTextLayout* layout = TrackedLayout(dwrite_, format, text, 10000.0f, 1000.0f, Tracking(font));
    float width = 0;
    if (layout != nullptr) {
        DWRITE_TEXT_METRICS m{};
        layout->GetMetrics(&m);
        width = m.widthIncludingTrailingWhitespace;
        layout->Release();
    }
    return width;
}

float Gfx::TextHeight(const std::wstring& text, Font font, float width) {
    IDWriteTextFormat* format = Format(font, Align::Left, true, false);
    IDWriteTextLayout* layout = nullptr;
    float height = 0;
    if (format != nullptr && SUCCEEDED(dwrite_->CreateTextLayout(text.c_str(), static_cast<UINT32>(text.size()), format,
                                                                  std::max(1.0f, width), 100000.0f, &layout))) {
        DWRITE_TEXT_METRICS m{};
        layout->GetMetrics(&m);
        height = m.height;
        layout->Release();
    }
    return height;
}

void Gfx::DrawImage(Image image, Rect box, float opacity) {
    const auto found = bitmaps_.find(static_cast<int>(image));
    if (found == bitmaps_.end()) return;
    target_->DrawBitmap(found->second, ToD2D(box), opacity, D2D1_BITMAP_INTERPOLATION_MODE_LINEAR);
}

void Gfx::PushClip(Rect r) {
    target_->PushAxisAlignedClip(ToD2D(r), D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    layerDepth_.push_back(0);
}

void Gfx::PopClip() {
    if (layerDepth_.empty()) return;
    layerDepth_.pop_back();
    target_->PopAxisAlignedClip();
}

void Gfx::PushRoundClip(Rect r, float radius) {
    ID2D1RoundedRectangleGeometry* geometry = nullptr;
    d2d_->CreateRoundedRectangleGeometry(Round(r, radius), &geometry);
    D2D1_MATRIX_3X2_F current;
    target_->GetTransform(&current);
    D2D1_LAYER_PARAMETERS params = D2D1::LayerParameters(ToD2D(r), geometry, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE);
    target_->PushLayer(params, nullptr);
    SafeRelease(geometry);
    layerDepth_.push_back(1);
    Matrix saved{};
    std::memcpy(saved.m, &current, sizeof saved.m);
    saved_.push_back(saved);
}

void Gfx::PushLayer(float opacity, float dx, float dy, float scale, float cx, float cy) {
    D2D1_MATRIX_3X2_F current;
    target_->GetTransform(&current);
    const D2D1_MATRIX_3X2_F local =
        D2D1::Matrix3x2F::Scale(scale, scale, D2D1::Point2F(cx, cy)) * D2D1::Matrix3x2F::Translation(dx, dy);
    D2D1_LAYER_PARAMETERS params = D2D1::LayerParameters();
    params.opacity = std::clamp(opacity, 0.0f, 1.0f);
    target_->PushLayer(params, nullptr);
    target_->SetTransform(local * current);
    layerDepth_.push_back(1);
    static_assert(sizeof(D2D1_MATRIX_3X2_F) == sizeof(Matrix), "matrix");
    Matrix saved{};
    std::memcpy(saved.m, &current, sizeof saved.m);
    saved_.push_back(saved);
}

void Gfx::PopLayer() {
    if (layerDepth_.empty()) return;
    layerDepth_.pop_back();
    target_->PopLayer();
    if (!saved_.empty()) {
        D2D1_MATRIX_3X2_F restore;
        std::memcpy(&restore, saved_.back().m, sizeof restore);
        target_->SetTransform(restore);
        saved_.pop_back();
    }
}

void Gfx::BeginBackdrop() {
    if (target_ != main_) return;
    if (backdrop_ != nullptr) {
        const D2D1_SIZE_F size = backdrop_->GetSize();
        if (std::abs(size.width - width_) > 0.5f || std::abs(size.height - height_) > 0.5f) SafeRelease(backdrop_);
    }
    if (backdrop_ == nullptr && FAILED(main_->CreateCompatibleRenderTarget(D2D1::SizeF(width_, height_), &backdrop_))) {
        backdrop_ = nullptr;
        return;
    }
    backdrop_->BeginDraw();
    backdrop_->SetTransform(D2D1::Matrix3x2F::Identity());
    backdrop_->Clear(D2D1::ColorF(0, 0, 0, 1));
    backdrop_->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
    target_ = backdrop_;
}

void Gfx::EndBackdrop() {
    if (target_ != backdrop_ || backdrop_ == nullptr) return;
    // Layers opened inside the backdrop close with it.
    while (!layerDepth_.empty()) {
        if (layerDepth_.back() == 1) {
            PopLayer();
        } else {
            PopClip();
        }
    }
    backdrop_->EndDraw();
    target_ = main_;
    ID2D1Bitmap* bitmap = nullptr;
    if (SUCCEEDED(backdrop_->GetBitmap(&bitmap))) {
        main_->DrawBitmap(bitmap, D2D1::RectF(0, 0, width_, height_), 1.0f, D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR);
        bitmap->Release();
        backdropReady_ = true;
    }
}

void Gfx::FrostedGlass(Rect r, float radius, float blur, float opacity) {
    if (!backdropReady_ || backdrop_ == nullptr || context_ == nullptr || blur_ == nullptr) return;
    ID2D1Bitmap* bitmap = nullptr;
    if (FAILED(backdrop_->GetBitmap(&bitmap))) return;
    blur_->SetInput(0, bitmap);
    blur_->SetValue(D2D1_GAUSSIANBLUR_PROP_STANDARD_DEVIATION, std::max(0.0f, blur));
    PushRoundClip(r, radius);
    if (opacity < 0.999f) PushLayer(opacity);
    context_->DrawImage(blur_, D2D1_INTERPOLATION_MODE_LINEAR);
    if (opacity < 0.999f) PopLayer();
    PopLayer();
    blur_->SetInput(0, nullptr);
    bitmap->Release();
}

// ---------- Icons: 24-unit line drawings, scaled to `size` ----------

void Gfx::DrawIcon(Icon icon, float cx, float cy, float size, Color c, float rotateDeg, float stroke) {
    D2D1_MATRIX_3X2_F current;
    target_->GetTransform(&current);
    const float k = size / 24.0f;
    const D2D1_MATRIX_3X2_F local = D2D1::Matrix3x2F::Translation(-12.0f, -12.0f) * D2D1::Matrix3x2F::Scale(k, k) *
                                    D2D1::Matrix3x2F::Rotation(rotateDeg) * D2D1::Matrix3x2F::Translation(cx, cy);
    target_->SetTransform(local * current);
    const float w = stroke / k;
    auto L = [&](float x0, float y0, float x1, float y1) { Line(x0, y0, x1, y1, c, w); };
    auto R = [&](float x, float y, float rw, float rh, float rad) { StrokeRound({x, y, rw, rh}, rad, c, w); };
    auto C = [&](float x, float y, float r) { StrokeEllipse(x, y, r, r, c, w); };
    auto A = [&](float x, float y, float r, float a0, float a1) { Arc(x, y, r, a0, a1, c, w); };
    auto Dot = [&](float x, float y, float r) { FillEllipse(x, y, r, r, c); };
    switch (icon) {
        case Icon::Home:
            L(3.5f, 11.0f, 12.0f, 4.0f);
            L(12.0f, 4.0f, 20.5f, 11.0f);
            L(5.5f, 9.5f, 5.5f, 20.0f);
            L(18.5f, 9.5f, 18.5f, 20.0f);
            L(5.5f, 20.0f, 18.5f, 20.0f);
            R(10.0f, 14.0f, 4.0f, 6.0f, 1.0f);
            break;
        case Icon::Settings:
            C(12, 12, 3.2f);
            C(12, 12, 7.0f);
            for (int i = 0; i < 8; ++i) {
                const float a = static_cast<float>(i) * kPi / 4.0f;
                L(12 + 7.0f * std::cos(a), 12 + 7.0f * std::sin(a), 12 + 9.5f * std::cos(a), 12 + 9.5f * std::sin(a));
            }
            break;
        case Icon::Support:
            A(12, 13, 7.5f, -95, 95);
            R(3.5f, 12.0f, 3.5f, 6.0f, 1.5f);
            R(17.0f, 12.0f, 3.5f, 6.0f, 1.5f);
            L(18.75f, 18.0f, 18.75f, 19.0f);
            L(18.75f, 19.0f, 14.0f, 21.0f);
            Dot(13.0f, 21.0f, 1.3f);
            break;
        case Icon::Refresh:
            A(12, 12, 7.5f, 40, 320);
            L(17.0f, 5.0f, 18.2f, 7.9f);
            L(18.2f, 7.9f, 15.0f, 8.5f);
            break;
        case Icon::Bell:
            A(12, 11, 6.0f, -90, 90);
            L(6.0f, 11.0f, 6.0f, 16.0f);
            L(18.0f, 11.0f, 18.0f, 16.0f);
            L(4.5f, 17.0f, 19.5f, 17.0f);
            A(12, 19.0f, 2.0f, 90, 270);
            break;
        case Icon::Minimize: L(6.5f, 12.0f, 17.5f, 12.0f); break;
        case Icon::Maximize: R(6.5f, 6.5f, 11.0f, 11.0f, 1.5f); break;
        case Icon::Restore:
            R(6.0f, 9.0f, 9.0f, 9.0f, 1.5f);
            L(9.0f, 6.0f, 18.0f, 6.0f);
            L(18.0f, 6.0f, 18.0f, 15.0f);
            break;
        case Icon::Close:
        case Icon::X:
            L(7.0f, 7.0f, 17.0f, 17.0f);
            L(17.0f, 7.0f, 7.0f, 17.0f);
            break;
        case Icon::Download:
            L(12.0f, 4.0f, 12.0f, 15.0f);
            L(7.5f, 10.5f, 12.0f, 15.0f);
            L(16.5f, 10.5f, 12.0f, 15.0f);
            L(5.0f, 19.5f, 19.0f, 19.5f);
            break;
        case Icon::External:
            R(4.5f, 7.5f, 12.0f, 12.0f, 2.0f);
            L(11.0f, 13.0f, 19.5f, 4.5f);
            L(14.0f, 4.5f, 19.5f, 4.5f);
            L(19.5f, 4.5f, 19.5f, 10.0f);
            break;
        case Icon::Check:
            L(5.5f, 12.5f, 10.0f, 17.0f);
            L(10.0f, 17.0f, 18.5f, 7.5f);
            break;
        case Icon::Alert:
            L(12.0f, 4.0f, 21.0f, 19.5f);
            L(21.0f, 19.5f, 3.0f, 19.5f);
            L(3.0f, 19.5f, 12.0f, 4.0f);
            L(12.0f, 10.0f, 12.0f, 14.0f);
            Dot(12.0f, 16.8f, 1.1f);
            break;
        case Icon::Info:
            C(12, 12, 8.5f);
            L(12.0f, 11.0f, 12.0f, 16.5f);
            Dot(12.0f, 7.8f, 1.1f);
            break;
        case Icon::Play: {
            ID2D1PathGeometry* path = nullptr;
            if (SUCCEEDED(d2d_->CreatePathGeometry(&path))) {
                ID2D1GeometrySink* sink = nullptr;
                if (SUCCEEDED(path->Open(&sink))) {
                    sink->BeginFigure(D2D1::Point2F(7.5f, 5.0f), D2D1_FIGURE_BEGIN_FILLED);
                    sink->AddLine(D2D1::Point2F(19.0f, 12.0f));
                    sink->AddLine(D2D1::Point2F(7.5f, 19.0f));
                    sink->EndFigure(D2D1_FIGURE_END_CLOSED);
                    sink->Close();
                    sink->Release();
                    target_->FillGeometry(path, Brush(c));
                }
                path->Release();
            }
            break;
        }
        case Icon::Folder:
            L(3.5f, 7.0f, 3.5f, 18.5f);
            L(3.5f, 18.5f, 20.5f, 18.5f);
            L(20.5f, 18.5f, 20.5f, 9.0f);
            L(20.5f, 9.0f, 11.0f, 9.0f);
            L(11.0f, 9.0f, 9.0f, 6.0f);
            L(9.0f, 6.0f, 4.5f, 6.0f);
            L(4.5f, 6.0f, 3.5f, 7.0f);
            break;
        case Icon::Chevron:
            L(9.5f, 6.0f, 15.5f, 12.0f);
            L(15.5f, 12.0f, 9.5f, 18.0f);
            break;
        case Icon::Cloud:
            A(8.5f, 14.0f, 4.5f, 180, 360);
            A(13.5f, 10.5f, 5.5f, -80, 80);
            A(13.5f, 10.5f, 5.5f, 260, 360);
            A(17.0f, 14.5f, 4.0f, 0, 180);
            L(8.5f, 18.5f, 17.0f, 18.5f);
            L(12.0f, 11.0f, 12.0f, 17.0f);
            L(9.5f, 14.5f, 12.0f, 17.0f);
            L(14.5f, 14.5f, 12.0f, 17.0f);
            break;
        case Icon::Notes:
            R(5.0f, 3.5f, 14.0f, 17.0f, 2.0f);
            L(8.5f, 8.5f, 15.5f, 8.5f);
            L(8.5f, 12.0f, 15.5f, 12.0f);
            L(8.5f, 15.5f, 13.0f, 15.5f);
            break;
        case Icon::Undo:
            A(13.0f, 13.0f, 6.5f, -90, 180);
            L(13.0f, 6.5f, 7.0f, 6.5f);
            L(7.0f, 6.5f, 9.5f, 4.0f);
            L(7.0f, 6.5f, 9.5f, 9.0f);
            break;
        case Icon::Spark:
            L(12.0f, 3.5f, 12.0f, 20.5f);
            L(3.5f, 12.0f, 20.5f, 12.0f);
            L(7.0f, 7.0f, 17.0f, 17.0f);
            L(17.0f, 7.0f, 7.0f, 17.0f);
            break;
        case Icon::Clock:
            C(12, 12, 8.5f);
            L(12.0f, 7.5f, 12.0f, 12.0f);
            L(12.0f, 12.0f, 15.5f, 14.0f);
            break;
        case Icon::Gamepad:
            R(3.0f, 7.5f, 18.0f, 10.0f, 5.0f);
            L(7.0f, 12.5f, 10.0f, 12.5f);
            L(8.5f, 11.0f, 8.5f, 14.0f);
            Dot(15.0f, 11.5f, 1.1f);
            Dot(17.0f, 13.5f, 1.1f);
            break;
        case Icon::Wrench:
            A(15.5f, 8.5f, 4.5f, 160, 470);
            L(12.0f, 11.5f, 5.0f, 18.5f);
            L(5.0f, 18.5f, 6.5f, 20.0f);
            L(6.5f, 20.0f, 13.5f, 13.0f);
            break;
        case Icon::Copy:
            R(8.0f, 8.0f, 12.0f, 12.0f, 2.0f);
            L(5.0f, 15.5f, 5.0f, 6.0f);
            L(5.0f, 6.0f, 6.0f, 5.0f);
            L(6.0f, 5.0f, 15.5f, 5.0f);
            break;
        case Icon::Shield:
            L(12.0f, 3.5f, 19.0f, 6.5f);
            L(19.0f, 6.5f, 19.0f, 11.5f);
            A(12.0f, 11.5f, 7.0f, 90, 180);
            L(12.0f, 3.5f, 5.0f, 6.5f);
            L(5.0f, 6.5f, 5.0f, 11.5f);
            A(12.0f, 11.5f, 7.0f, 180, 270);
            L(9.0f, 12.0f, 11.2f, 14.2f);
            L(11.2f, 14.2f, 15.2f, 10.0f);
            break;
        case Icon::Layers:
            L(12.0f, 4.0f, 20.5f, 8.5f);
            L(20.5f, 8.5f, 12.0f, 13.0f);
            L(12.0f, 13.0f, 3.5f, 8.5f);
            L(3.5f, 8.5f, 12.0f, 4.0f);
            L(3.5f, 12.5f, 12.0f, 17.0f);
            L(12.0f, 17.0f, 20.5f, 12.5f);
            L(3.5f, 16.0f, 12.0f, 20.5f);
            L(12.0f, 20.5f, 20.5f, 16.0f);
            break;
        case Icon::Bolt:
            L(13.5f, 3.0f, 6.0f, 13.5f);
            L(6.0f, 13.5f, 11.5f, 13.5f);
            L(11.5f, 13.5f, 10.5f, 21.0f);
            L(10.5f, 21.0f, 18.0f, 10.5f);
            L(18.0f, 10.5f, 12.5f, 10.5f);
            L(12.5f, 10.5f, 13.5f, 3.0f);
            break;
        case Icon::Sliders:
            L(4.0f, 7.0f, 20.0f, 7.0f);
            L(4.0f, 12.0f, 20.0f, 12.0f);
            L(4.0f, 17.0f, 20.0f, 17.0f);
            Dot(9.0f, 7.0f, 2.2f);
            Dot(15.5f, 12.0f, 2.2f);
            Dot(7.5f, 17.0f, 2.2f);
            break;
        case Icon::Pulse:
            L(3.0f, 12.5f, 7.5f, 12.5f);
            L(7.5f, 12.5f, 10.0f, 6.0f);
            L(10.0f, 6.0f, 14.0f, 18.5f);
            L(14.0f, 18.5f, 16.5f, 12.5f);
            L(16.5f, 12.5f, 21.0f, 12.5f);
            break;
        case Icon::Box:
            L(12.0f, 3.5f, 20.0f, 7.5f);
            L(20.0f, 7.5f, 20.0f, 16.5f);
            L(20.0f, 16.5f, 12.0f, 20.5f);
            L(12.0f, 20.5f, 4.0f, 16.5f);
            L(4.0f, 16.5f, 4.0f, 7.5f);
            L(4.0f, 7.5f, 12.0f, 3.5f);
            L(4.0f, 7.5f, 12.0f, 11.5f);
            L(12.0f, 11.5f, 20.0f, 7.5f);
            L(12.0f, 11.5f, 12.0f, 20.5f);
            break;
        case Icon::Link:
            R(3.5f, 8.5f, 10.0f, 7.0f, 3.5f);
            R(10.5f, 8.5f, 10.0f, 7.0f, 3.5f);
            break;
        case Icon::Power:
            A(12, 13, 7.5f, 35, 325);
            L(12.0f, 3.5f, 12.0f, 11.5f);
            break;
    }
    target_->SetTransform(current);
}

}  // namespace vicex::ui
