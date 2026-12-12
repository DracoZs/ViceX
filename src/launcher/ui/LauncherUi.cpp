#include "launcher/ui/LauncherUi.h"

#include <windows.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <fstream>

#include "launcher/Hosts.h"
#include "launcher/Releases.h"

namespace vicex::ui {

using launcher::CardState;
using launcher::EditionView;
using launcher::LauncherUpdateState;
using launcher::Notice;
using launcher::ProductId;
using launcher::RunState;

namespace {

// The brand's dark palette (ViceX Branding, 07 Guia/BRAND.md), deepened for
// the launcher's night look: near-black blues, violet light, each edition's
// color as its accent.
namespace C {
const Color bg0 = Hex(0x05060E);
const Color bg = Hex(0x090B19);
const Color glassTop = Hex(0x171C40);
const Color glassBottom = Hex(0x0E1229);
const Color raised = Hex(0x20274C);
const Color raisedHover = Hex(0x2A3262);
const Color border = Hex(0x262D57);
const Color text = Hex(0xF1F4FF);
const Color text2 = Hex(0xC6CDE6);
const Color muted = Hex(0x8F99BD);
const Color faint = Hex(0x626D93);
const Color link = Hex(0xB9B3F7);
const Color violet = Hex(0x7F77DD);
const Color violetHi = Hex(0x9F97FF);
const Color lilac = Hex(0xB9B3F5);
const Color deep = Hex(0x3F36A8);
const Color gold = Hex(0xF4C452);
const Color goldHi = Hex(0xFFE18E);
const Color green = Hex(0x3DDC97);
const Color red = Hex(0xFF5A67);
const Color cyan = Hex(0x5CC8FF);
const Color orchid = Hex(0xC15CE0);
const Color white = Hex(0xFFFFFF);
const Color black = Hex(0x000000);
}  // namespace C

constexpr float kSidebar = 248.0f;
constexpr float kHeader = 92.0f;
constexpr float kPad = 28.0f;
constexpr float kPi = 3.14159265f;

float Clamp01(float v) { return std::clamp(v, 0.0f, 1.0f); }
float EaseOut(float p) { return 1.0f - std::pow(1.0f - Clamp01(p), 3.0f); }
float EaseOutQuint(float p) { return 1.0f - std::pow(1.0f - Clamp01(p), 5.0f); }
float EaseOutBack(float p) {
    p = Clamp01(p);
    const float c1 = 1.3f, c3 = c1 + 1.0f;
    return 1.0f + c3 * std::pow(p - 1.0f, 3.0f) + c1 * std::pow(p - 1.0f, 2.0f);
}

// A stable pseudo-random number in [0, 1) for particle i, channel k.
float Hash(int i, int k) {
    std::uint32_t x = static_cast<std::uint32_t>(i) * 374761393u + static_cast<std::uint32_t>(k) * 668265263u;
    x = (x ^ (x >> 13)) * 1274126177u;
    return static_cast<float>((x ^ (x >> 16)) & 0xFFFF) / 65536.0f;
}

Color AccentOf(const launcher::Product& p) {
    return Hex(static_cast<std::uint32_t>(std::stoul(p.accentHex.substr(p.accentHex[0] == '#' ? 1 : 0), nullptr, 16)));
}

std::wstring Mb(std::uint64_t bytes) {
    wchar_t buffer[32];
    std::swprintf(buffer, 32, L"%.1f MB", static_cast<double>(bytes) / (1024.0 * 1024.0));
    return buffer;
}

// The last lines of a log (read from its last 8 KB), with Windows line ends;
// empty when there's no log.
std::string LogTail(const std::filesystem::path& file, std::size_t lines) {
    std::ifstream in(file, std::ios::binary);
    if (!in) return {};
    in.seekg(0, std::ios::end);
    const std::streamoff size = in.tellg();
    const std::streamoff from = size > 8192 ? size - 8192 : 0;
    in.seekg(from);
    std::string text(static_cast<std::size_t>(size - from), '\0');
    in.read(text.data(), static_cast<std::streamsize>(text.size()));
    text.resize(static_cast<std::size_t>(in.gcount()));
    std::vector<std::string> all;
    std::size_t start = 0;
    while (start < text.size()) {
        std::size_t end = text.find('\n', start);
        if (end == std::string::npos) end = text.size();
        std::string line = text.substr(start, end - start);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        all.push_back(std::move(line));
        start = end + 1;
    }
    if (from > 0 && !all.empty()) all.erase(all.begin());  // cut in the middle
    while (!all.empty() && all.back().empty()) all.pop_back();
    std::string out;
    for (std::size_t i = all.size() > lines ? all.size() - lines : 0; i < all.size(); ++i) out += all[i] + "\r\n";
    return out;
}

std::wstring VersionOf(const EditionView& e) {
    if (!e.install.present) return L"Not installed";
    if (!e.install.versionText.empty()) return Widen(e.install.versionText);
    return L"Unknown";
}

Icon PageIcon(Page p) {
    switch (p) {
        case Page::Home: return Icon::Home;
        case Page::Darner:
        case Page::Larp:
        case Page::Vodka: return Icon::Gamepad;
        case Page::Settings: return Icon::Sliders;
        case Page::Support: return Icon::Support;
    }
    return Icon::Home;
}

Page PageOf(ProductId id) {
    switch (id) {
        case ProductId::Larp: return Page::Larp;
        case ProductId::Vodka: return Page::Vodka;
        default: return Page::Darner;
    }
}

// The edition an edition page shows; Launcher for the other pages.
ProductId EditionOf(Page page) {
    switch (page) {
        case Page::Darner: return ProductId::Darner;
        case Page::Larp: return ProductId::Larp;
        case Page::Vodka: return ProductId::Vodka;
        default: return ProductId::Launcher;
    }
}

bool Busy(CardState s) { return s == CardState::Downloading || s == CardState::Verifying || s == CardState::Installing; }

}  // namespace

std::wstring Widen(const std::string& text) {
    if (text.empty()) return {};
    const int n = MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0);
    std::wstring out(static_cast<std::size_t>(n), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), out.data(), n);
    return out;
}

std::string Narrow(const std::wstring& text) {
    if (text.empty()) return {};
    const int n = WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
    std::string out(static_cast<std::size_t>(n), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), out.data(), n, nullptr, nullptr);
    return out;
}

float LauncherUi::Tween::Value(double t) const {
    if (start < 0 || duration <= 0.0f) return to;
    const float p = static_cast<float>((t - start) / duration);
    return from + (to - from) * EaseOut(p);
}

LauncherUi::LauncherUi(Gfx& gfx, UiHost host, UiCommands commands, std::wstring userName, std::string launcherVersion)
    : g_(gfx),
      host_(std::move(host)),
      cmd_(std::move(commands)),
      userName_(std::move(userName)),
      launcherVersion_(std::move(launcherVersion)) {}

// ---------- Animation ----------

bool LauncherUi::Reduced() const {
    return skipAnimations_ || systemReduceMotion_ || (view_ != nullptr && view_->settings.reduceMotion);
}

float LauncherUi::Motion(float duration) const { return Reduced() ? 0.0f : duration; }

bool LauncherUi::AmbientWanted() const { return !Reduced(); }

float LauncherUi::Animate(const std::string& id, float target, float duration) {
    Tween& tw = tweens_[id];
    if (!tw.set || skipAnimations_) {
        tw.set = true;
        tw.from = tw.to = target;
        tw.start = -1;
        return target;
    }
    if (tw.to != target) {
        tw.from = tw.Value(t_);
        tw.to = target;
        tw.start = t_;
        tw.duration = Motion(duration);
    }
    if (tw.Active(t_)) animating_ = true;
    return tw.Value(t_);
}

float LauncherUi::HoverOf(const std::string& id, float duration) {
    return Animate("h:" + id, hovered_ == id ? 1.0f : 0.0f, duration);
}

float LauncherUi::Enter(int index) const {
    if (Reduced()) return 1.0f;
    const double start = std::max(pageChangedAt_, firstFrame_ + 0.12);
    const float p = static_cast<float>((t_ - start - 0.055 * index) / 0.5);
    return EaseOutQuint(p);
}

void LauncherUi::PushEnter(int index) {
    const float p = Enter(index);
    if (p < 1.0f) animating_ = true;
    g_.PushLayer(p, 0, (1.0f - p) * 18.0f, 0.985f + 0.015f * p, g_.Width() / 2, g_.Height() / 2);
}

// ---------- Building blocks ----------

void LauncherUi::AddHit(const std::string& id, Rect r, std::function<void()> action, bool backdrop) {
    if (inBase_ && baseLocked_) return;
    hits_.push_back({id, r, std::move(action), backdrop});
}

void LauncherUi::Button(const std::string& id, Rect r, const std::wstring& label, Icon icon, Style style,
                        std::function<void()> action, bool enabled, bool spinning, Color accent) {
    const bool over = enabled && hovered_ == id;
    const float h = enabled ? HoverOf(id, 0.18f) : 0.0f;
    const float p = Animate("p:" + id, over && pressed_ == id ? 1.0f : 0.0f, 0.09f);
    // A light sweeps across a filled button once when the pointer arrives.
    float shine = 0.0f;
    if (over && !Reduced()) {
        shine = Animate("sh:" + id, 1.0f, 0.8f);
    } else {
        tweens_.erase("sh:" + id);
    }
    const float radius = std::min(12.0f, r.h / 2);
    g_.PushLayer(enabled ? 1.0f : 0.42f, 0, -1.5f * h * (1.0f - p), 1.0f - 0.03f * p, r.Cx(), r.Cy());
    Color fg = C::text;
    const Color base = accent.a > 0 ? accent : C::violet;
    bool filled = false;
    switch (style) {
        case Style::Primary: {
            if (enabled) g_.Shadow(r, radius, 16, base.WithAlpha(0.30f + 0.26f * h), 6);
            g_.FillRoundLinear(r, radius, r.x, r.y, r.Right(), r.Bottom(),
                               {{0.0f, Mix(base, C::white, 0.20f + 0.10f * h)}, {1.0f, Mix(base, C::deep, 0.30f - 0.15f * h)}});
            fg = C::white;
            filled = true;
            break;
        }
        case Style::Gold:
            if (enabled) g_.Shadow(r, radius, 16, C::gold.WithAlpha(0.26f + 0.24f * h), 6);
            g_.FillRoundLinear(r, radius, r.x, r.y, r.Right(), r.Bottom(),
                               {{0.0f, Mix(C::goldHi, C::white, 0.15f * h)}, {1.0f, Mix(Hex(0xE8A52B), C::gold, h * 0.4f)}});
            fg = Hex(0x231A04);
            filled = true;
            break;
        case Style::Danger:
            if (enabled) g_.Shadow(r, radius, 14, C::red.WithAlpha(0.25f + 0.2f * h), 6);
            g_.FillRoundLinear(r, radius, r.x, r.y, r.Right(), r.Bottom(),
                               {{0.0f, Mix(Hex(0xFF7A85), C::white, 0.1f * h)}, {1.0f, Hex(0xD63A48)}});
            fg = C::white;
            filled = true;
            break;
        case Style::Secondary:
            g_.FillRoundLinear(r, radius, r.x, r.y, r.x, r.Bottom(),
                               {{0.0f, Hex(0x262D60, 0.78f + 0.16f * h)}, {1.0f, Hex(0x181D45, 0.78f + 0.16f * h)}});
            g_.StrokeRoundLinear(r, radius, r.x, r.y, r.x, r.Bottom(),
                                 {{0.0f, C::white.WithAlpha(0.15f + 0.08f * h)}, {1.0f, C::white.WithAlpha(0.04f)}});
            if (h > 0.01f) g_.StrokeRound(r, radius, base.WithAlpha(0.45f * h));
            break;
        case Style::Ghost:
            g_.FillRound(r, radius, C::white.WithAlpha(0.06f * h));
            fg = Mix(C::text2, C::text, h);
            break;
    }
    if (filled) {
        g_.LineGradient(r.x + radius, r.y + 0.8f, r.Right() - radius, r.y + 0.8f,
                        {{0.0f, C::white.WithAlpha(0.0f)}, {0.5f, C::white.WithAlpha(0.42f)}, {1.0f, C::white.WithAlpha(0.0f)}});
        g_.StrokeRound(r, radius, C::white.WithAlpha(0.08f + 0.10f * h));
        if (shine > 0.01f && shine < 0.99f) {
            g_.PushRoundClip(r, radius);
            const float sx = r.x - 50 + (r.w + 100) * shine;
            g_.FillRoundLinear({sx - 34, r.y, 68, r.h}, 0, sx - 34, r.y, sx + 34, r.y,
                               {{0.0f, C::white.WithAlpha(0.0f)}, {0.5f, C::white.WithAlpha(0.30f)}, {1.0f, C::white.WithAlpha(0.0f)}});
            g_.PopLayer();
        }
    }
    const float iconSize = 17.0f;
    const float textW = label.empty() ? 0.0f : g_.TextWidth(label, Font::Button);
    const float total = textW + (label.empty() ? iconSize : iconSize + 9.0f);
    float x = r.x + (r.w - total) / 2.0f;
    if (spinning) {
        Spinner(x + iconSize / 2, r.y + r.h / 2, 7.0f, fg);
    } else {
        // The icon leans toward where the button goes.
        const float nudge = (icon == Icon::Play || icon == Icon::Chevron) ? 2.0f * h : 0.0f;
        const float lift = icon == Icon::Download ? 1.5f * h : 0.0f;
        g_.DrawIcon(icon, x + iconSize / 2 + nudge, r.y + r.h / 2 + lift, iconSize, fg, 0.0f, 1.9f);
    }
    x += iconSize + 9.0f;
    if (!label.empty()) g_.Text(label, {x, r.y, textW + 4, r.h}, Font::Button, fg);
    g_.PopLayer();
    if (enabled && action) AddHit(id, r, std::move(action));
}

void LauncherUi::IconButton(const std::string& id, Rect r, Icon icon, std::function<void()> action, const std::wstring& tip,
                            bool enabled, Color tint) {
    const float h = enabled ? HoverOf(id, 0.16f) : 0.0f;
    const float p = Animate("p:" + id, enabled && pressed_ == id && hovered_ == id ? 1.0f : 0.0f, 0.08f);
    const float radius = std::min(12.0f, r.h / 2);
    g_.PushLayer(1.0f, 0, 0, 1.0f - 0.05f * p, r.Cx(), r.Cy());
    if (h > 0.01f) g_.Shadow(r, radius, 12, C::violet.WithAlpha(0.28f * h), 3);
    g_.FillRoundLinear(r, radius, r.x, r.y, r.x, r.Bottom(),
                       {{0.0f, Hex(0x252C5E, 0.62f + 0.3f * h)}, {1.0f, Hex(0x171C42, 0.62f + 0.3f * h)}});
    g_.StrokeRoundLinear(r, radius, r.x, r.y, r.x, r.Bottom(),
                         {{0.0f, Mix(C::white.WithAlpha(0.14f), C::violetHi.WithAlpha(0.65f), h)},
                          {1.0f, C::white.WithAlpha(0.04f + 0.1f * h)}});
    const Color c = tint.a > 0 ? tint : Mix(C::text2, C::white, h);
    g_.DrawIcon(icon, r.Cx(), r.Cy(), 18, enabled ? c : c.WithAlpha(0.4f), 0.0f, 1.8f);
    g_.PopLayer();
    if (enabled && action) AddHit(id, r, std::move(action));
    if (!tip.empty() && hovered_ == id && h > 0.95f) {
        tip_ = tip;
        tipX_ = r.Cx();
        tipY_ = r.Bottom() + 8;
    }
}

void LauncherUi::Toggle(const std::string& id, float x, float y, bool on, std::function<void()> action) {
    const float v = Animate("tg:" + id, on ? 1.0f : 0.0f, 0.3f);
    const float h = HoverOf(id);
    const Rect track{x, y, 46, 26};
    if (v > 0.01f) g_.Shadow(track, 13, 12, C::violet.WithAlpha(0.35f * v), 2);
    g_.FillRound(track, 13, Mix(Hex(0x1C2250, 0.9f), Hex(0x262E66), h * 0.6f));
    if (v > 0.01f) {
        g_.FillRoundLinear(track, 13, track.x, track.y, track.Right(), track.y,
                           {{0.0f, C::violet.WithAlpha(v)}, {1.0f, C::violetHi.WithAlpha(v)}});
    }
    g_.StrokeRound(track, 13, Mix(C::white.WithAlpha(0.10f), C::white.WithAlpha(0.22f), v));
    // The knob overshoots a little as it lands.
    const float travel = Reduced() ? v : EaseOutBack(v);
    const float kx = x + 13 + 20 * travel;
    g_.Shadow({kx - 9.5f, y + 3.5f, 19, 19}, 9.5f, 5, C::black.WithAlpha(0.45f), 1.5f);
    g_.FillEllipse(kx, y + 13, 9.5f, 9.5f, Mix(Hex(0xA5AECD), C::white, v));
    AddHit(id, track.Inset(-4), std::move(action));
}

void LauncherUi::Segmented(const std::string& id, Rect r, const std::vector<std::wstring>& options, int selected,
                           std::function<void(int)> action) {
    g_.FillRound(r, 12, Hex(0x0B0E22, 0.75f));
    g_.StrokeRoundLinear(r, 12, r.x, r.y, r.x, r.Bottom(), {{0.0f, C::black.WithAlpha(0.3f)}, {1.0f, C::white.WithAlpha(0.08f)}});
    const float w = r.w / static_cast<float>(options.size());
    const float at = Animate("seg:" + id, static_cast<float>(std::max(0, selected)), 0.3f);
    if (selected >= 0) {
        const Rect pill{r.x + 3 + at * w, r.y + 3, w - 6, r.h - 6};
        g_.Shadow(pill, 9, 10, C::violet.WithAlpha(0.35f), 2);
        g_.FillRoundLinear(pill, 9, pill.x, pill.y, pill.x, pill.Bottom(), {{0.0f, Hex(0x3B3590)}, {1.0f, Hex(0x2B2672)}});
        g_.StrokeRound(pill, 9, C::white.WithAlpha(0.14f));
    }
    for (std::size_t i = 0; i < options.size(); ++i) {
        const Rect cell{r.x + w * static_cast<float>(i), r.y, w, r.h};
        const std::string cid = id + ":" + std::to_string(i);
        const float h = HoverOf(cid);
        const bool sel = static_cast<int>(i) == selected;
        g_.Text(options[i], cell, sel ? Font::SmallStrong : Font::Small, sel ? C::white : Mix(C::muted, C::text2, h), Align::Center);
        const int index = static_cast<int>(i);
        AddHit(cid, cell, [action, index] { action(index); });
    }
}

float LauncherUi::Badge(float right, float y, const std::wstring& text, Color color) {
    const float w = g_.TextWidth(text, Font::SmallStrong) + 36.0f;
    const Rect r{right - w, y, w, 28};
    g_.FillRoundLinear(r, 14, r.x, r.y, r.x, r.Bottom(), {{0.0f, color.WithAlpha(0.20f)}, {1.0f, color.WithAlpha(0.10f)}});
    g_.StrokeRound(r, 14, color.WithAlpha(0.38f));
    g_.Glow(r.x + 14, r.y + 14, 9, 9, color.WithAlpha(0.6f));
    g_.FillEllipse(r.x + 14, r.y + 14, 3.5f, 3.5f, Mix(color, C::white, 0.3f));
    g_.Text(text, {r.x + 24, r.y, w - 28, r.h}, Font::SmallStrong, Mix(color, C::white, 0.45f));
    return w;
}

void LauncherUi::Panel(Rect r, float radius, Color tint) {
    g_.Shadow(r, radius, 22, C::black.WithAlpha(0.38f), 10);
    g_.FillRoundLinear(r, radius, r.x, r.y, r.x, r.Bottom(), {{0.0f, C::glassTop.WithAlpha(0.86f)}, {1.0f, C::glassBottom.WithAlpha(0.88f)}});
    if (tint.a > 0) {
        g_.FillRoundRadial(r, radius, r.x + r.w * 0.12f, r.y, r.w * 0.75f, r.h * 0.9f,
                           {{0.0f, tint.WithAlpha(0.11f)}, {1.0f, tint.WithAlpha(0.0f)}});
    }
    g_.LineGradient(r.x + radius, r.y + 0.75f, r.Right() - radius, r.y + 0.75f,
                    {{0.0f, C::white.WithAlpha(0.0f)}, {0.35f, C::white.WithAlpha(0.16f)}, {1.0f, C::white.WithAlpha(0.0f)}});
    g_.StrokeRoundLinear(r, radius, r.x, r.y, r.x + r.w * 0.4f, r.Bottom(),
                         {{0.0f, C::white.WithAlpha(0.13f)}, {1.0f, C::white.WithAlpha(0.035f)}});
}

void LauncherUi::IconChip(float cx, float cy, float size, Icon icon, Color color, bool round) {
    const Rect r{cx - size / 2, cy - size / 2, size, size};
    const float radius = round ? size / 2 : size * 0.3f;
    g_.FillRoundLinear(r, radius, r.x, r.y, r.Right(), r.Bottom(), {{0.0f, color.WithAlpha(0.26f)}, {1.0f, color.WithAlpha(0.08f)}});
    g_.StrokeRound(r, radius, color.WithAlpha(0.30f));
    g_.DrawIcon(icon, cx, cy, size * 0.54f, Mix(color, C::white, 0.3f), 0.0f, 1.8f);
}

void LauncherUi::PanelHeader(Rect r, Icon icon, Color color, const std::wstring& title) {
    IconChip(r.x + 38, r.y + 34, 34, icon, color);
    g_.Text(title, {r.x + 66, r.y + 20, r.w - 90, 28}, Font::Title, C::text);
}

void LauncherUi::Emblem(Rect r, Color accent, float glow) {
    const float radius = r.w * 0.28f;
    g_.Glow(r.Cx(), r.Cy(), r.w * 1.15f, r.h * 1.15f, accent.WithAlpha(0.14f + 0.22f * glow));
    g_.Shadow(r, radius, 12, C::black.WithAlpha(0.45f), 6);
    g_.FillRoundLinear(r, radius, r.x, r.y, r.Right(), r.Bottom(), {{0.0f, Mix(accent, Hex(0x1B1F48), 0.5f)}, {1.0f, Hex(0x0E1130)}});
    g_.FillRoundRadial(r, radius, r.x + r.w * 0.3f, r.y, r.w, r.h * 0.9f, {{0.0f, C::white.WithAlpha(0.20f)}, {1.0f, C::white.WithAlpha(0.0f)}});
    g_.StrokeRoundLinear(r, radius, r.x, r.y, r.x, r.Bottom(), {{0.0f, C::white.WithAlpha(0.34f)}, {1.0f, accent.WithAlpha(0.30f)}});
    g_.Mark(r.Cx(), r.Cy() + 1, r.h * 0.44f, Mix(accent, C::white, 0.72f), Mix(accent, C::white, 0.25f), C::white.WithAlpha(0.96f));
}

// Each edition's own picture, behind its card: darner's chevrons stream
// past like a road, larp's rings pulse out like a city's lights, VODKA's
// bubbles rise through the glass.
void LauncherUi::Motif(const launcher::Product& p, Rect r, Color accent, float energy) {
    const float t = Reduced() ? 0.0f : static_cast<float>(t_);
    const float a = 0.05f + 0.07f * energy;
    if (p.id == ProductId::Darner) {
        const float cy = r.y + r.h * 0.40f;
        for (int i = 0; i < 7; ++i) {
            const float span = 7 * 46.0f;
            const float x = r.Right() - 300 + std::fmod(static_cast<float>(i) * 46.0f + t * 12.0f, span);
            const float fade = std::sin(Clamp01((x - (r.Right() - 300)) / span) * kPi);
            const Color c = accent.WithAlpha(a * fade * 1.4f);
            g_.Line(x, cy - 72, x + 46, cy, c, 9.0f);
            g_.Line(x + 46, cy, x, cy + 72, c, 9.0f);
        }
    } else if (p.id == ProductId::Vodka) {
        const float span = r.h + 40.0f;
        for (int i = 0; i < 14; ++i) {
            const float lane = Hash(i, 1);
            const float rad = 3.0f + 9.0f * Hash(i, 2);
            const float speed = 10.0f + 16.0f * Hash(i, 3);
            const float x = r.Right() - 26 - lane * 240.0f + 6.0f * std::sin(t * 0.8f + static_cast<float>(i));
            const float rise = std::fmod(Hash(i, 4) * span + t * speed, span);
            const float y = r.Bottom() + 20 - rise;
            const float fade = std::sin(Clamp01(rise / span) * kPi);
            g_.StrokeEllipse(x, y, rad, rad, accent.WithAlpha(a * fade * 2.2f), 1.3f);
            g_.FillEllipse(x - rad * 0.35f, y - rad * 0.35f, rad * 0.22f, rad * 0.22f,
                           Mix(accent, C::white, 0.6f).WithAlpha(a * fade * 2.0f));
        }
    } else {
        const float cx = r.Right() - 64;
        const float cy = r.y + 42;
        for (int i = 0; i < 6; ++i) {
            const float rad = 64.0f + static_cast<float>(i) * 46.0f + std::fmod(t * 6.0f, 46.0f);
            const float fade = 1.0f - Clamp01((rad - 64.0f) / 280.0f);
            g_.StrokeEllipse(cx, cy, rad, rad, accent.WithAlpha(a * fade * 1.6f), 1.4f);
        }
        for (int i = 0; i < 2; ++i) {
            const float rad = 110.0f + 92.0f * static_cast<float>(i);
            const float ang = t * (0.32f - 0.12f * static_cast<float>(i)) + static_cast<float>(i) * 2.2f + 2.4f;
            const float ox = cx + rad * std::cos(ang);
            const float oy = cy + rad * std::sin(ang);
            g_.Glow(ox, oy, 12, 12, accent.WithAlpha(0.45f * (0.4f + 0.6f * energy)));
            g_.FillEllipse(ox, oy, 2.2f, 2.2f, Mix(accent, C::white, 0.6f).WithAlpha(0.8f));
        }
    }
}

void LauncherUi::StatTile(Rect r, const std::wstring& label, const std::wstring& value, Color valueColor, const std::wstring& tag,
                          Color tagColor) {
    g_.FillRoundLinear(r, 14, r.x, r.y, r.x, r.Bottom(), {{0.0f, C::white.WithAlpha(0.05f)}, {1.0f, C::white.WithAlpha(0.02f)}});
    g_.StrokeRound(r, 14, C::white.WithAlpha(0.07f));
    g_.Text(label, {r.x + 15, r.y + 10, r.w - 30, 16}, Font::Section, C::faint);
    // Long versions ("1.0.3-beta.4") in a narrow tile: a smaller figure, and
    // the tag only if it still fits.
    const float tagW = tag.empty() ? 0.0f : g_.TextWidth(tag, Font::Tiny) + 22;
    Font font = Font::Stat;
    float vw = g_.TextWidth(value, font);
    if (vw + tagW > r.w - 30) {
        font = Font::StatSmall;
        vw = g_.TextWidth(value, font);
    }
    const bool showTag = !tag.empty() && vw + tagW <= r.w - 30;
    g_.Text(value, {r.x + 15, r.y + 26, r.w - 30, 32}, font, valueColor);
    if (showTag) {
        const float tw = g_.TextWidth(tag, Font::Tiny) + 14;
        const float tx = std::min(r.x + 15 + vw + 8, r.Right() - tw - 10);
        const Rect chip{tx, r.y + 33, tw, 19};
        g_.FillRound(chip, 6, tagColor.WithAlpha(0.16f));
        g_.StrokeRound(chip, 6, tagColor.WithAlpha(0.35f));
        g_.Text(tag, chip, Font::Tiny, Mix(tagColor, C::white, 0.3f), Align::Center);
    }
}

void LauncherUi::Progress(Rect r, float fraction, Color color, bool indeterminate) {
    g_.FillRound(r, r.h / 2, C::black.WithAlpha(0.35f));
    g_.FillRound(r, r.h / 2, C::white.WithAlpha(0.05f));
    busy_ = true;
    if (indeterminate) {
        // A comet runs along the track.
        const float phase = static_cast<float>(std::fmod(t_ * 0.85, 1.5)) - 0.5f;
        const float x0 = r.x + r.w * std::max(0.0f, phase);
        const float x1 = r.x + r.w * std::min(1.0f, phase + 0.5f);
        if (x1 > x0) {
            g_.FillRoundLinear({x0, r.y, x1 - x0, r.h}, r.h / 2, x0, r.y, x1, r.y,
                               {{0.0f, color.WithAlpha(0.0f)}, {0.8f, color}, {1.0f, Mix(color, C::white, 0.5f)}});
            g_.Glow(x1, r.Cy(), 16, r.h * 2.6f, color.WithAlpha(0.5f));
        }
        return;
    }
    const float w = std::max(r.h, r.w * Clamp01(fraction));
    g_.Glow(r.x + w, r.Cy(), 18, r.h * 2.8f, color.WithAlpha(0.45f));
    g_.FillRoundLinear({r.x, r.y, w, r.h}, r.h / 2, r.x, r.y, r.x + w, r.y,
                       {{0.0f, Mix(color, C::deep, 0.3f)}, {1.0f, Mix(color, C::white, 0.3f)}});
    // Light passing along the bar while it fills.
    const float sweep = static_cast<float>(std::fmod(t_ * 0.6, 1.0));
    const float sx = r.x + w * sweep;
    g_.PushClip({r.x, r.y, w, r.h});
    g_.FillRoundLinear({sx - 46, r.y, 46, r.h}, 0, sx - 46, r.y, sx, r.y,
                       {{0.0f, C::white.WithAlpha(0.0f)}, {1.0f, C::white.WithAlpha(0.35f)}});
    g_.PopClip();
    g_.LineGradient(r.x + r.h / 2, r.y + 0.6f, r.x + w - r.h / 2, r.y + 0.6f,
                    {{0.0f, C::white.WithAlpha(0.0f)}, {0.5f, C::white.WithAlpha(0.35f)}, {1.0f, C::white.WithAlpha(0.0f)}}, 0.8f);
}

void LauncherUi::Spinner(float cx, float cy, float r, Color c) {
    busy_ = true;
    const float a = static_cast<float>(std::fmod(t_ * 400.0, 360.0));
    g_.StrokeEllipse(cx, cy, r, r, c.WithAlpha(0.16f), 2.0f);
    g_.Arc(cx, cy, r, a, a + 40.0f, c.WithAlpha(0.35f), 2.0f);
    g_.Arc(cx, cy, r, a + 40.0f, a + 80.0f, c.WithAlpha(0.7f), 2.0f);
    g_.Arc(cx, cy, r, a + 80.0f, a + 120.0f, c, 2.0f);
}

void LauncherUi::Link(const std::string& id, float x, float y, const std::wstring& text, std::function<void()> action, Font font) {
    const float w = g_.TextWidth(text, font);
    const float h = HoverOf(id);
    const Color c = Mix(C::link, C::white, h * 0.6f);
    g_.Text(text, {x, y, w + 4, 20}, font, c);
    if (h > 0.02f) g_.LineGradient(x, y + 18.5f, x + w * h, y + 18.5f, {{0.0f, c.WithAlpha(0.2f)}, {1.0f, c}}, 1.0f);
    AddHit(id, {x - 2, y - 2, w + 6, 24}, std::move(action));
}

float LauncherUi::ScrollText(const std::string& id, Rect r, const std::wstring& text, Font font, Color c) {
    const float contentH = g_.TextHeight(text, font, r.w - 14);
    const float max = std::max(0.0f, contentH - r.h + 8);
    float& s = scroll_[id];
    s = std::clamp(s, 0.0f, max);
    const float shown = Animate("sc:" + id, s, 0.16f);
    wheels_.push_back({r, id, max});
    g_.PushClip(r);
    g_.Text(text, {r.x, r.y - shown, r.w - 14, contentH + 20}, font, c, Align::Left, true, false);
    g_.PopClip();
    if (max > 0) {
        const float trackH = r.h;
        const float thumbH = std::max(28.0f, trackH * r.h / contentH);
        const float thumbY = r.y + (trackH - thumbH) * (shown / max);
        g_.FillRound({r.Right() - 4, r.y, 3, trackH}, 1.5f, C::white.WithAlpha(0.06f));
        g_.FillRoundLinear({r.Right() - 4, thumbY, 3, thumbH}, 1.5f, 0, thumbY, 0, thumbY + thumbH,
                           {{0.0f, C::violetHi}, {1.0f, C::violet.WithAlpha(0.6f)}});
    }
    return contentH;
}

// ---------- Frame ----------

int LauncherUi::UpdateCount() const {
    int updates = view_->launcherOffer ? 1 : 0;
    for (const EditionView& e : view_->editions) {
        if (e.state == CardState::UpdateAvailable) ++updates;
    }
    return updates;
}

bool LauncherUi::Draw(const launcher::LauncherView& view, double t, std::int64_t unixNow) {
    if (&view != &viewCopy_) viewCopy_ = view;
    view_ = &viewCopy_;
    t_ = t;
    now_ = unixNow;
    animating_ = false;
    busy_ = false;
    hits_.clear();
    wheels_.clear();
    tip_.clear();
    if (firstFrame_ < 0) firstFrame_ = t;

    // A check that just ended shows its result on its button for a moment.
    if (wasChecking_ && !view.checking) {
        checkEndedAt_ = t;
        checkResult_ = (view.offline || !view.checkError.empty()) ? 3 : UpdateCount() > 0 ? 2 : 1;
    }
    wasChecking_ = view.checking;
    // The first-run welcome, once the PC has been looked at.
    if (view.ready && !view.welcomed && !welcomeShown_ && modal_.kind == ModalKind::None) {
        welcomeShown_ = true;
        OpenModal(ModalKind::Welcome, ProductId::Darner);
    }
    baseLocked_ = modal_.kind != ModalKind::None || notificationsOpen_;

    // Overlays show the window behind them through frosted glass.
    const float dm = Motion(0.3f);
    const bool modalShown = modal_.kind != ModalKind::None || (dm > 0 && t - modalAt_ < dm);
    const float dn = Motion(0.24f);
    const bool panelShown = notificationsOpen_ || (dn > 0 && t - notificationsAt_ < dn);
    const bool frosted = modalShown || panelShown;

    g_.Begin();
    if (frosted) g_.BeginBackdrop();
    g_.Clear(C::bg0);
    DrawBackground();

    inBase_ = true;
    // The window opens with the sidebar sliding in and the header settling.
    const float open = Reduced() ? 1.0f : EaseOutQuint(static_cast<float>((t - firstFrame_) / 0.7));
    if (open < 1.0f) animating_ = true;
    g_.PushLayer(open, -16.0f * (1.0f - open), 0);
    DrawSidebar();
    g_.PopLayer();
    // The page fades in as it changes; its blocks rise one after another.
    const float d = Motion(0.22f);
    const float p = d <= 0.0f ? 1.0f : EaseOut(static_cast<float>((t - pageChangedAt_) / d));
    if (p < 1.0f) animating_ = true;
    g_.PushClip({kSidebar, kHeader - 4, g_.Width() - kSidebar, g_.Height() - kHeader + 4});
    g_.PushLayer(p);
    DrawPage(page_);
    g_.PopLayer();
    g_.PopClip();
    g_.PushLayer(open, 0, -8.0f * (1.0f - open));
    DrawHeader();
    g_.PopLayer();
    inBase_ = false;
    if (frosted) g_.EndBackdrop();

    DrawNotifications();
    DrawModal();
    DrawToasts();
    DrawWindowControls();

    if (!tip_.empty()) {
        const float w = g_.TextWidth(tip_, Font::Small) + 22;
        const Rect r{std::min(tipX_ - w / 2, g_.Width() - w - 8), tipY_, w, 30};
        g_.Shadow(r, 9, 10, C::black.WithAlpha(0.5f), 4);
        g_.FillRound(r, 9, Hex(0x0A0D20, 0.97f));
        g_.StrokeRound(r, 9, C::white.WithAlpha(0.10f));
        g_.Text(tip_, r, Font::Small, C::text2, Align::Center);
    }
    if (!g_.End()) animating_ = true;

    // What's under a still pointer can change when the layout does.
    if (mouseX_ >= 0) {
        std::string top;
        for (auto it = hits_.rbegin(); it != hits_.rend(); ++it) {
            if (it->rect.Contains(mouseX_, mouseY_)) {
                if (!it->backdrop) top = it->id;
                break;
            }
        }
        if (top != hovered_) {
            hovered_ = top;
            animating_ = true;
        }
    }
    return animating_;
}

void LauncherUi::DrawBackground() {
    const float w = g_.Width();
    const float h = g_.Height();
    const float t = Reduced() ? 0.0f : static_cast<float>(t_);
    // The lights lean a little away from the pointer (parallax).
    const float mx = mouseX_ >= 0 && !Reduced() ? mouseX_ / std::max(1.0f, w) - 0.5f : 0.0f;
    const float my = mouseY_ >= 0 && !Reduced() ? mouseY_ / std::max(1.0f, h) - 0.5f : 0.0f;
    const float px = Animate("bg:px", mx, 0.9f) * -22.0f;
    const float py = Animate("bg:py", my, 0.9f) * -14.0f;

    g_.FillRoundLinear({0, 0, w, h}, 0, 0, 0, 0, h, {{0.0f, Hex(0x0A0C1D)}, {1.0f, C::bg0}});
    // Slowly drifting lights: violet from the top right, orchid from the
    // bottom left, a cool blue between them.
    g_.Glow(w * 0.80f + 50 * std::sin(t * 0.07f) + px, -70 + 34 * std::cos(t * 0.05f) + py, w * 0.62f, 440,
            C::violet.WithAlpha(0.30f));
    g_.Glow(w * 0.58f + 70 * std::cos(t * 0.045f) + px * 0.5f, h * 0.30f + 40 * std::sin(t * 0.06f) + py * 0.5f, 520, 300,
            Hex(0x4B6BFF, 0.07f));
    g_.Glow(kSidebar + 120 + 60 * std::sin(t * 0.05f + 1.3f) + px * 0.7f, h + 40 + 20 * std::cos(t * 0.07f), 620, 340,
            C::orchid.WithAlpha(0.13f));
    g_.Glow(w + 40, h * 0.85f + py, 420, 300, C::cyan.WithAlpha(0.05f));
    // A faint grid of dots under the light, fixed to the window.
    g_.DotGrid({kSidebar, 0, std::max(1.0f, w - kSidebar), h}, 26.0f, w * 0.74f, 110.0f, 640.0f, C::lilac.WithAlpha(0.11f));
    // A few motes of light rising through it.
    for (int i = 0; i < 16; ++i) {
        const float speed = 6.0f + 10.0f * Hash(i, 2);
        const float x = kSidebar + (w - kSidebar) * Hash(i, 1) + 14.0f * std::sin(t * 0.3f + static_cast<float>(i)) + px * 0.3f;
        const float y = h + 20 - std::fmod(Hash(i, 3) * (h + 40) + t * speed, h + 40);
        const float twinkle = 0.5f + 0.5f * std::sin(t * (0.8f + Hash(i, 4)) + static_cast<float>(i) * 1.7f);
        const float size = 0.8f + 1.3f * Hash(i, 5);
        const Color c = (i % 3 == 0 ? C::orchid : i % 3 == 1 ? C::lilac : C::cyan).WithAlpha(0.10f + 0.22f * twinkle);
        g_.Glow(x, y, size * 6, size * 6, c.WithAlpha(0.35f));
        g_.FillEllipse(x, y, size, size, c);
    }
    // Darker edges keep the eye in the middle, and grain keeps the
    // gradients from banding.
    g_.FillRoundRadial({0, 0, w, h}, 0, w * 0.55f, h * 0.45f, w * 0.78f, h * 0.95f,
                       {{0.55f, C::black.WithAlpha(0.0f)}, {1.0f, C::black.WithAlpha(0.38f)}});
    g_.Grain({0, 0, w, h}, 0.55f);
}

void LauncherUi::DrawSidebar() {
    const float h = g_.Height();
    g_.FillRect({0, 0, kSidebar, h}, Hex(0x060814, 0.58f));
    g_.FillRoundLinear({0, 0, kSidebar, 260}, 0, 0, 0, 0, 260, {{0.0f, C::violet.WithAlpha(0.10f)}, {1.0f, C::violet.WithAlpha(0.0f)}});
    g_.LineGradient(kSidebar - 0.5f, 0, kSidebar - 0.5f, h,
                    {{0.0f, C::violetHi.WithAlpha(0.35f)}, {0.35f, C::white.WithAlpha(0.07f)}, {1.0f, C::white.WithAlpha(0.02f)}});

    g_.Glow(86, 50, 150, 70, C::violet.WithAlpha(0.22f));
    g_.DrawImage(Image::Wordmark, {28, 30, 126, 35});
    g_.Text(L"LAUNCHER", {30, 72, 120, 16}, Font::Section, C::muted);
    const std::wstring ver = L"v" + Widen(launcherVersion_);
    const float vw = g_.TextWidth(ver, Font::Tiny) + 14;
    const Rect chip{30 + g_.TextWidth(L"LAUNCHER", Font::Section) + 10, 71, vw, 18};
    g_.FillRound(chip, 6, C::violet.WithAlpha(0.18f));
    g_.StrokeRound(chip, 6, C::violet.WithAlpha(0.35f));
    g_.Text(ver, chip, Font::Tiny, C::lilac, Align::Center);

    struct Item {
        Page page;
        std::wstring label;
        float y;
    };
    const float y0 = 120;
    // Three editions take more room than the shortest window has above the
    // profile and a waiting launcher update: there, the rows close up.
    const bool updateCard = view_->launcherOffer && view_->launcherState != LauncherUpdateState::None;
    const float clear = h - 18 - 64 - (updateCard ? 92.0f : 0.0f) - 10;
    const bool tight = y0 + 326 + 44 > clear;
    const float step = tight ? 42.0f : 50.0f;     // between rows of a group
    const float section = tight ? 70.0f : 88.0f;  // from a group's last row to the next group's first
    const float label = tight ? 50.0f : 60.0f;    // from a row to the next group's heading
    const float itemH = tight ? 40.0f : 44.0f;
    const float darnerY = y0 + section;
    const float vodkaY = darnerY + 2 * step;
    const float settingsY = vodkaY + section;
    const std::vector<Item> items = {{Page::Home, L"Home", y0},
                                     {Page::Darner, L"Darner", darnerY},
                                     {Page::Larp, L"LarpCity", darnerY + step},
                                     {Page::Vodka, L"Vodka", vodkaY},
                                     {Page::Settings, L"Settings", settingsY},
                                     {Page::Support, L"Support", settingsY + step}};
    g_.Text(L"EDITIONS", {32, y0 + label, 160, 16}, Font::Section, C::faint);
    g_.Text(L"GENERAL", {32, vodkaY + label, 160, 16}, Font::Section, C::faint);

    float selY = y0;
    for (const Item& it : items) {
        if (it.page == page_) selY = it.y;
    }
    const float at = Animate("nav:y", selY, 0.38f);
    const Rect sel{14, at, kSidebar - 28, itemH};
    g_.FillRoundLinear(sel, 13, sel.x, sel.y, sel.Right(), sel.y,
                       {{0.0f, C::violet.WithAlpha(0.32f)}, {0.65f, C::violet.WithAlpha(0.10f)}, {1.0f, C::violet.WithAlpha(0.03f)}});
    g_.StrokeRoundLinear(sel, 13, sel.x, sel.y, sel.Right(), sel.y, {{0.0f, C::white.WithAlpha(0.16f)}, {1.0f, C::white.WithAlpha(0.0f)}});
    g_.Glow(sel.x + 2, sel.Cy(), 22, 26, C::violetHi.WithAlpha(0.6f));
    g_.FillRound({sel.x, sel.y + itemH / 2 - 10, 3, 20}, 1.5f, C::violetHi);

    for (const Item& it : items) {
        const std::string id = "nav:" + std::to_string(static_cast<int>(it.page));
        const Rect r{14, it.y, kSidebar - 28, itemH};
        const bool selected = it.page == page_;
        const float hv = HoverOf(id, 0.2f);
        if (!selected) g_.FillRound(r, 13, C::white.WithAlpha(0.045f * hv));
        const float shift = 3.0f * hv * (selected ? 0.0f : 1.0f);
        const float cx = r.x + 25 + shift;
        if (EditionOf(it.page) != ProductId::Launcher) {
            const ProductId pid = EditionOf(it.page);
            const Color accent = AccentOf(launcher::ProductById(pid));
            if (selected) g_.Glow(cx, r.Cy(), 16, 16, accent.WithAlpha(0.5f));
            g_.Mark(cx, r.Cy(), 13, Mix(accent, C::white, 0.55f), accent, C::white.WithAlpha(0.92f));
            if (const EditionView* e = Edition(pid)) {
                const float dx = r.Right() - 18;
                const float dy = r.Cy();
                if (Busy(e->state)) {
                    Spinner(dx, dy, 5, C::lilac);
                } else if (e->state == CardState::UpdateAvailable || e->hostNewer) {
                    const float ph = Reduced() ? 0.0f : static_cast<float>(std::fmod(t_ * 0.8, 1.0));
                    g_.StrokeEllipse(dx, dy, 4 + 7 * ph, 4 + 7 * ph, C::gold.WithAlpha(0.6f * (1 - ph)), 1.2f);
                    g_.FillEllipse(dx, dy, 4, 4, C::gold);
                } else if (e->state == CardState::Error) {
                    g_.FillEllipse(dx, dy, 4, 4, C::red);
                } else if (e->run == RunState::Loaded) {
                    g_.Glow(dx, dy, 9, 9, C::green.WithAlpha(0.6f));
                    g_.FillEllipse(dx, dy, 3.5f, 3.5f, C::green);
                }
            }
        } else {
            const Color iconColor = selected ? C::violetHi : Mix(C::muted, C::text2, hv);
            g_.DrawIcon(PageIcon(it.page), cx, r.Cy(), 19, iconColor, 0.0f, 1.8f);
        }
        g_.Text(it.label, {r.x + 48 + shift, r.y, r.w - 74, r.h}, selected ? Font::BodyStrong : Font::Body,
                selected ? C::white : Mix(C::text2, C::text, hv));
        const Page page = it.page;
        AddHit(id, r, [this, page] { GoTo(page); });
    }

    // A new launcher waits for the player's go.
    const float bottom = h - 18;
    const Rect profile{14, bottom - 64, kSidebar - 28, 64};
    if (view_->launcherOffer && view_->launcherState != LauncherUpdateState::None) {
        const Rect card{14, profile.y - 92, kSidebar - 28, 80};
        const float hv = HoverOf("sb:launcher", 0.2f);
        g_.Shadow(card, 16, 16, C::gold.WithAlpha(0.10f + 0.12f * hv), 4);
        g_.FillRoundLinear(card, 16, card.x, card.y, card.Right(), card.Bottom(),
                           {{0.0f, Hex(0x2A2340, 0.92f)}, {1.0f, Hex(0x15142C, 0.92f)}});
        g_.FillRoundRadial(card, 16, card.x + 20, card.y, card.w * 0.8f, card.h * 1.2f,
                           {{0.0f, C::gold.WithAlpha(0.16f + 0.08f * hv)}, {1.0f, C::gold.WithAlpha(0.0f)}});
        g_.StrokeRoundLinear(card, 16, card.x, card.y, card.Right(), card.Bottom(),
                             {{0.0f, C::gold.WithAlpha(0.55f + 0.3f * hv)}, {1.0f, C::gold.WithAlpha(0.12f)}});
        if (!Reduced()) g_.BorderLight(card, 16, static_cast<float>(std::fmod(t_ * 45.0, 360.0)), C::goldHi.WithAlpha(0.7f), 1.4f, 0.3f);
        IconChip(card.x + 28, card.y + 28, 30, Icon::Spark, C::gold);
        const std::wstring v = Widen(view_->launcherOffer->version.ToString());
        g_.Text(L"Launcher " + v, {card.x + 52, card.y + 13, card.w - 60, 22}, Font::SmallStrong, C::text);
        std::wstring sub = L"Ready to install";
        if (view_->launcherState == LauncherUpdateState::Downloading) sub = L"Downloading…";
        if (view_->launcherState == LauncherUpdateState::Restarting) sub = L"Restarting…";
        if (view_->launcherState == LauncherUpdateState::Failed) sub = L"Didn't finish: details";
        g_.Text(sub, {card.x + 52, card.y + 33, card.w - 60, 20}, Font::Small, C::muted);
        if (view_->launcherState == LauncherUpdateState::Downloading) {
            const float f = view_->launcherTotal ? static_cast<float>(view_->launcherDone) / static_cast<float>(view_->launcherTotal) : 0.0f;
            Progress({card.x + 16, card.y + 62, card.w - 32, 5}, Animate("sb:lprog", f, 0.2f), C::gold, false);
        }
        AddHit("sb:launcher", card, [this] { ShowLauncherDialog(); });
    }

    const float hv = HoverOf("sb:profile", 0.2f);
    g_.FillRoundLinear(profile, 16, profile.x, profile.y, profile.x, profile.Bottom(),
                       {{0.0f, C::white.WithAlpha(0.05f + 0.04f * hv)}, {1.0f, C::white.WithAlpha(0.02f + 0.03f * hv)}});
    g_.StrokeRound(profile, 16, C::white.WithAlpha(0.06f + 0.06f * hv));
    const float ax = profile.x + 33, ay = profile.y + 32;
    g_.Glow(ax, ay, 26, 26, C::violet.WithAlpha(0.35f));
    g_.FillRoundLinear({ax - 21, ay - 21, 42, 42}, 21, ax - 21, ay - 21, ax + 21, ay + 21, {{0.0f, C::violetHi}, {1.0f, C::cyan}});
    g_.FillRoundLinear({ax - 19, ay - 19, 38, 38}, 19, ax, ay - 19, ax, ay + 19, {{0.0f, Hex(0x3A3394)}, {1.0f, Hex(0x221E5E)}});
    std::wstring initial = userName_.empty() ? L"V" : userName_.substr(0, 1);
    for (auto& ch : initial) ch = static_cast<wchar_t>(towupper(ch));
    g_.Text(initial, {ax - 19, ay - 19, 38, 38}, Font::BodyStrong, C::white, Align::Center);
    g_.Text(userName_.empty() ? L"Player" : userName_, {profile.x + 64, profile.y + 12, profile.w - 92, 22}, Font::BodyStrong, C::text);
    g_.Text(L"Settings and profile", {profile.x + 64, profile.y + 33, profile.w - 92, 18}, Font::Small, C::muted);
    g_.DrawIcon(Icon::Chevron, profile.Right() - 18 + 2 * hv, ay, 13, Mix(C::faint, C::text, hv));
    AddHit("sb:profile", profile, [this] { GoTo(Page::Settings); });
}

std::wstring LauncherUi::StatusLine() const {
    if (!view_->ready) return L"Looking at your PC…";
    if (view_->checking) return L"Checking GTA Hub for updates…";
    const int updates = UpdateCount();
    bool busy = false;
    bool anyInstalled = false;
    for (const EditionView& e : view_->editions) {
        if (e.install.present) anyInstalled = true;
        if (Busy(e.state)) busy = true;
    }
    if (busy) return L"Downloading and installing…";
    if (view_->offline) return L"Offline · showing what's installed";
    if (!view_->checkError.empty()) return L"GTA Hub couldn't be reached";
    if (updates > 0) return std::to_wstring(updates) + (updates == 1 ? L" update available" : L" updates available");
    if (view_->checkedOnce && !anyInstalled) return L"Nothing installed yet · checked " + Ago(view_->lastCheck);
    if (view_->checkedOnce) return L"Everything is up to date · checked " + Ago(view_->lastCheck);
    return L"Not checked for updates yet";
}

void LauncherUi::DrawHeader() {
    const float w = g_.Width();
    const float x = kSidebar + kPad;
    std::wstring title;
    std::wstring subtitle;
    switch (page_) {
        case Page::Home: {
            std::wstring first = userName_;
            const std::size_t space = first.find(L' ');
            if (space != std::wstring::npos) first = first.substr(0, space);
            const std::wstring hello = first.empty() ? L"Welcome back" : L"Welcome back, ";
            g_.Text(hello, {x, 16, 600, 44}, Font::Hero, C::text2);
            if (!first.empty()) {
                const float hw = g_.TextWidth(hello, Font::Hero);
                const float nw = g_.TextWidth(first, Font::HeroStrong);
                g_.TextLinear(first, {x + hw, 16, nw + 8, 44}, Font::HeroStrong, x + hw, 0, x + hw + nw, 0,
                              {{0.0f, C::white}, {1.0f, C::lilac}});
            }
            break;
        }
        case Page::Darner: title = L"Darner"; subtitle = L"ViceX for GTA VI running in darner"; break;
        case Page::Larp: title = L"LarpCity"; subtitle = L"ViceX for GTA VI running in larp"; break;
        case Page::Vodka: title = L"Vodka"; subtitle = L"ViceX for GTA VI running in Vodka"; break;
        case Page::Settings: title = L"Settings"; subtitle = L"How the launcher checks, installs and starts things"; break;
        case Page::Support: title = L"Support"; subtitle = L"Help, logs and where to talk to the community"; break;
    }
    if (!title.empty()) g_.Text(title, {x, 16, 500, 42}, Font::PageTitle, C::text);

    if (page_ == Page::Home || subtitle.empty()) {
        // The status, as a chip under the welcome line.
        Color dot = C::green;
        if (!view_->ready || view_->checking) dot = C::lilac;
        else if (view_->offline || !view_->checkError.empty()) dot = C::red;
        else if (UpdateCount() > 0) dot = C::gold;
        else if (!view_->checkedOnce) dot = C::muted;
        const std::wstring status = StatusLine();
        const float sw = g_.TextWidth(status, Font::Small) + 40;
        const Rect chip{x, 60, sw, 26};
        g_.FillRound(chip, 13, C::white.WithAlpha(0.05f));
        g_.StrokeRound(chip, 13, dot.WithAlpha(0.28f));
        if (!view_->ready || view_->checking) {
            Spinner(chip.x + 15, chip.Cy(), 5, dot);
        } else {
            g_.Glow(chip.x + 15, chip.Cy(), 10, 10, dot.WithAlpha(0.55f));
            g_.FillEllipse(chip.x + 15, chip.Cy(), 3.5f, 3.5f, Mix(dot, C::white, 0.2f));
        }
        g_.Text(status, {chip.x + 27, chip.y, sw - 30, chip.h}, Font::Small, C::text2);
    } else {
        g_.Text(subtitle, {x, 58, 600, 22}, Font::Small, C::muted);
    }

    // Bell and Check for updates, left of the window buttons.
    bell_ = {w - 3 * 46 - 16 - 44, 26, 44, 44};
    IconButton("hdr:bell", bell_, Icon::Bell, [this] { ShowNotifications(!notificationsOpen_); }, L"Notifications");
    if (view_->unread > 0) {
        const std::wstring n = view_->unread > 9 ? L"9+" : std::to_wstring(view_->unread);
        const float bw = std::max(19.0f, g_.TextWidth(n, Font::Tiny) + 10);
        const Rect b{bell_.Right() - bw + 6, bell_.y - 5, bw, 19};
        g_.Glow(b.Cx(), b.Cy(), 16, 14, C::red.WithAlpha(0.5f));
        g_.FillRoundLinear(b, 9.5f, b.x, b.y, b.x, b.Bottom(), {{0.0f, Hex(0xFF7680)}, {1.0f, Hex(0xE23B4B)}});
        g_.StrokeRound(b, 9.5f, C::bg0, 2.0f);
        g_.Text(n, b, Font::Tiny, C::white, Align::Center);
    }
    if (w >= 1080) {
        DrawCheckButton({bell_.x - 12 - 212, 26, 212, 44});
    } else {
        // Narrow windows keep the welcome line whole: the button shows its icon only.
        const Rect r{bell_.x - 12 - 44, 26, 44, 44};
        if (view_->checking) {
            g_.FillRound(r, 12, Hex(0x1C2250, 0.8f));
            g_.StrokeRound(r, 12, C::violetHi.WithAlpha(0.5f));
            Spinner(r.Cx(), r.Cy(), 8, C::lilac);
        } else {
            IconButton("hdr:check", r, Icon::Refresh, [this] {
                if (cmd_.checkForUpdates) cmd_.checkForUpdates();
            }, L"Check for updates", view_->ready);
        }
    }
}

void LauncherUi::DrawCheckButton(Rect r) {
    const bool checking = view_->checking;
    const bool enabled = view_->ready && !checking;
    const std::string id = "hdr:check";
    const float h = enabled ? HoverOf(id, 0.2f) : 0.0f;
    const float p = Animate("p:" + id, enabled && pressed_ == id && hovered_ == id ? 1.0f : 0.0f, 0.09f);
    // After a check, the button says how it went for a moment, then goes back.
    const float since = static_cast<float>(t_ - checkEndedAt_);
    float res = 0.0f;
    if (!checking && checkResult_ != 0 && since >= 0 && since < 2.6f) {
        res = since < 0.25f ? since / 0.25f : since > 2.2f ? 1.0f - (since - 2.2f) / 0.4f : 1.0f;
        animating_ = true;
        if (Reduced()) res = since < 2.6f ? 1.0f : 0.0f;
    }
    const Color tone = checkResult_ == 1 ? C::green : checkResult_ == 2 ? C::gold : C::red;
    const float radius = r.h / 2;

    g_.PushLayer(1.0f, 0, -1.5f * h * (1.0f - p), 1.0f - 0.03f * p, r.Cx(), r.Cy());
    g_.Shadow(r, radius, 18, Mix(C::violet, tone, res).WithAlpha(0.16f + 0.24f * h + 0.22f * res + (checking ? 0.16f : 0.0f)), 4);
    g_.FillRoundLinear(r, radius, r.x, r.y, r.x, r.Bottom(), {{0.0f, Hex(0x272E66, 0.86f)}, {1.0f, Hex(0x171C44, 0.86f)}});
    if (res > 0.0f) {
        g_.FillRoundLinear(r, radius, r.x, r.y, r.Right(), r.y, {{0.0f, tone.WithAlpha(0.24f * res)}, {1.0f, tone.WithAlpha(0.06f * res)}});
    }
    if (checking && !Reduced()) {
        // A light sweeps through the glass while GTA Hub is read.
        busy_ = true;
        const float s = static_cast<float>(std::fmod(t_ * 0.9, 1.4)) - 0.2f;
        const float sx = r.x + r.w * s;
        g_.PushRoundClip(r, radius);
        g_.FillRoundLinear({sx - 60, r.y, 120, r.h}, 0, sx - 60, r.y, sx + 60, r.y,
                           {{0.0f, C::violetHi.WithAlpha(0.0f)}, {0.5f, C::violetHi.WithAlpha(0.20f)}, {1.0f, C::violetHi.WithAlpha(0.0f)}});
        g_.PopLayer();
    }
    g_.StrokeRoundLinear(r, radius, r.x, r.y, r.Right(), r.Bottom(),
                         {{0.0f, Mix(C::violetHi, tone, res).WithAlpha(0.55f + 0.3f * h)},
                          {0.55f, Mix(C::cyan, tone, res).WithAlpha(0.28f + 0.2f * h)},
                          {1.0f, C::white.WithAlpha(0.06f)}});
    if (checking && !Reduced()) {
        const float a = static_cast<float>(std::fmod(t_ * 210.0, 360.0));
        g_.BorderLight(r, radius, a, C::violetHi.WithAlpha(0.95f), 1.8f, 0.22f);
        g_.BorderLight(r, radius, a + 180.0f, C::cyan.WithAlpha(0.7f), 1.5f, 0.16f);
    }
    g_.LineGradient(r.x + radius, r.y + 0.8f, r.Right() - radius, r.y + 0.8f,
                    {{0.0f, C::white.WithAlpha(0.0f)}, {0.5f, C::white.WithAlpha(0.25f)}, {1.0f, C::white.WithAlpha(0.0f)}});

    std::wstring label = L"Check for updates";
    Icon icon = Icon::Refresh;
    Color fg = C::text;
    if (checking) {
        label = L"Checking GTA Hub…";
    } else if (res > 0.5f) {
        const int n = UpdateCount();
        if (checkResult_ == 1) {
            label = L"Up to date";
            icon = Icon::Check;
        } else if (checkResult_ == 2) {
            label = n == 1 ? L"1 update found" : std::to_wstring(n) + L" updates found";
            icon = Icon::Spark;
        } else {
            label = L"Couldn't connect";
            icon = Icon::Alert;
        }
        fg = Mix(tone, C::white, 0.35f);
    }
    // The label fades through the change.
    const float fade = res > 0.0f ? std::abs(res - 0.5f) * 2.0f : 1.0f;
    const float tw = g_.TextWidth(label, Font::Button);
    const float total = tw + 26;
    const float x = r.x + (r.w - total) / 2;
    g_.PushLayer(std::max(0.25f, fade));
    if (checking) {
        Spinner(x + 8, r.Cy(), 7.5f, C::lilac);
    } else {
        g_.DrawIcon(icon, x + 8, r.Cy(), 17, icon == Icon::Refresh ? Mix(C::lilac, C::white, h) : fg,
                    icon == Icon::Refresh ? -50.0f * h : 0.0f, 1.9f);
    }
    g_.Text(label, {x + 26, r.y, tw + 4, r.h}, Font::Button, fg);
    g_.PopLayer();
    g_.PopLayer();
    if (enabled) {
        AddHit(id, r, [this] {
            if (cmd_.checkForUpdates) cmd_.checkForUpdates();
        });
    }
}

void LauncherUi::DrawWindowControls() {
    const float w = g_.Width();
    struct Ctl {
        std::string id;
        Icon icon;
        std::function<void()> action;
    };
    const bool maximized = host_.isMaximized && host_.isMaximized();
    const Ctl ctls[3] = {{"win:min", Icon::Minimize, host_.minimize},
                         {"win:max", maximized ? Icon::Restore : Icon::Maximize, host_.toggleMaximize},
                         {"win:close", Icon::Close, [this] {
                              if (view_ != nullptr && !RequestClose(*view_)) return;
                              if (host_.close) host_.close();
                          }}};
    for (int i = 0; i < 3; ++i) {
        const Rect r{w - 46.0f * static_cast<float>(3 - i), 0, 46, 34};
        const float h = HoverOf(ctls[i].id, 0.12f);
        const bool close = i == 2;
        g_.FillRect(r, close ? Hex(0xD7313F, h) : C::white.WithAlpha(0.08f * h));
        g_.DrawIcon(ctls[i].icon, r.x + 23, r.y + 17, close ? 14.0f : 15.0f, close ? Mix(C::text2, C::white, h) : Mix(C::muted, C::text, h),
                    0.0f, 1.3f);
        AddHit(ctls[i].id, r, ctls[i].action);
    }
}

void LauncherUi::DrawPage(Page page) {
    const Rect area{kSidebar + kPad, kHeader + 8, g_.Width() - kSidebar - 2 * kPad, g_.Height() - kHeader - 8 - 26};
    switch (page) {
        case Page::Home: DrawHome(area); break;
        case Page::Darner: DrawEditionPage(ProductId::Darner, area); break;
        case Page::Larp: DrawEditionPage(ProductId::Larp, area); break;
        case Page::Vodka: DrawEditionPage(ProductId::Vodka, area); break;
        case Page::Settings: DrawSettings(area); break;
        case Page::Support: DrawSupport(area); break;
    }
}

// ---------- Home ----------

void LauncherUi::DrawSkeleton(Rect r) {
    Panel(r, 22);
    busy_ = true;
    const float a = 0.06f;
    g_.FillRound({r.x + 24, r.y + 24, 60, 60}, 17, C::white.WithAlpha(a));
    g_.FillRound({r.x + 100, r.y + 32, r.w * 0.32f, 18}, 9, C::white.WithAlpha(a));
    g_.FillRound({r.x + 100, r.y + 60, r.w * 0.48f, 12}, 6, C::white.WithAlpha(a * 0.8f));
    g_.FillRound({r.x + 24, r.y + 104, (r.w - 60) / 2, 62}, 14, C::white.WithAlpha(a * 0.7f));
    g_.FillRound({r.x + 36 + (r.w - 60) / 2, r.y + 104, (r.w - 60) / 2, 62}, 14, C::white.WithAlpha(a * 0.7f));
    g_.FillRound({r.x + 24, r.Bottom() - 68, 140, 44}, 12, C::white.WithAlpha(a));
    // A sheen slides over the placeholders.
    const float s = Reduced() ? 0.5f : static_cast<float>(std::fmod(t_ * 0.7, 1.6)) - 0.3f;
    const float sx = r.x + r.w * s;
    g_.PushRoundClip(r, 22);
    g_.FillRoundLinear({sx - 120, r.y, 240, r.h}, 0, sx - 120, r.y, sx + 120, r.y + 40,
                       {{0.0f, C::white.WithAlpha(0.0f)}, {0.5f, C::white.WithAlpha(0.06f)}, {1.0f, C::white.WithAlpha(0.0f)}});
    g_.PopLayer();
}

void LauncherUi::DrawHome(Rect area) {
    const float gap = 20;
    const float cardH = std::clamp(area.h * 0.5f, 262.0f, 312.0f);
    // One card per edition, side by side (darner, larp, VODKA).
    const std::size_t cards = std::min<std::size_t>(view_->editions.size(), 3);
    const float n = static_cast<float>(std::max<std::size_t>(cards, 1));
    const float cardW = (area.w - gap * (n - 1)) / n;
    for (std::size_t i = 0; i < cards; ++i) {
        const Rect r{area.x + static_cast<float>(i) * (cardW + gap), area.y, cardW, cardH};
        PushEnter(static_cast<int>(i));
        if (!view_->ready) {
            DrawSkeleton(r);
        } else {
            DrawEditionCard(view_->editions[i], r, false);
        }
        g_.PopLayer();
    }
    const float y = area.y + cardH + gap;
    const float h = area.Bottom() - y;
    if (h < 120) return;
    const float hubW = std::floor((area.w - gap) * 0.54f);
    PushEnter(static_cast<int>(cards));
    DrawGtaHub({area.x, y, hubW, h});
    g_.PopLayer();
    PushEnter(static_cast<int>(cards) + 1);
    DrawActivity({area.x + hubW + gap, y, area.w - hubW - gap, h});
    g_.PopLayer();
}

void LauncherUi::DrawEditionCard(const EditionView& e, Rect r, bool large) {
    const launcher::Product& product = *e.product;
    const Color accent = AccentOf(product);
    const std::string key = product.key;
    const bool inside = !baseLocked_ && r.Contains(mouseX_, mouseY_);
    const float lift = large ? 0.0f : Animate("lift:" + key, inside ? 1.0f : 0.0f, 0.3f);
    const bool busy = Busy(e.state);
    const bool update = e.state == CardState::UpdateAvailable;
    const float energy = Clamp01((update || busy ? 0.75f : 0.3f) + 0.7f * lift + (large ? 0.25f : 0.0f));
    const float radius = 22.0f;

    g_.PushLayer(1.0f, 0, -4.0f * lift);
    if (!large) AddHit("card:" + key, r, [this, id = e.id] { GoTo(PageOf(id)); });

    // Depth: a dark shadow and the edition's own light under the card.
    g_.Shadow(r, radius, 26, C::black.WithAlpha(0.5f), 12);
    g_.Shadow(r, radius, 34, accent.WithAlpha(0.08f + 0.16f * lift + (update ? 0.05f : 0.0f)), 8);
    g_.FillRoundLinear(r, radius, r.x, r.y, r.x, r.Bottom(), {{0.0f, Hex(0x181D45, 0.95f)}, {1.0f, Hex(0x0B0E25, 0.97f)}});
    g_.PushRoundClip(r, radius);
    g_.FillRoundRadial(r, 0, r.Right() - r.w * 0.1f, r.y - r.h * 0.12f, r.w * 0.9f, r.h * 1.2f,
                       {{0.0f, accent.WithAlpha(0.30f + 0.08f * lift)}, {0.45f, accent.WithAlpha(0.08f)}, {1.0f, accent.WithAlpha(0.0f)}});
    g_.FillRoundRadial(r, 0, r.x, r.Bottom(), r.w * 0.6f, r.h * 0.7f, {{0.0f, C::violet.WithAlpha(0.10f)}, {1.0f, C::violet.WithAlpha(0.0f)}});
    Motif(product, r, accent, energy);
    g_.Grain(r, 0.5f);
    g_.PopLayer();
    g_.LineGradient(r.x + radius, r.y + 0.8f, r.Right() - radius, r.y + 0.8f,
                    {{0.0f, C::white.WithAlpha(0.0f)}, {0.5f, Mix(accent, C::white, 0.6f).WithAlpha(0.5f)}, {1.0f, C::white.WithAlpha(0.0f)}});
    g_.StrokeRoundLinear(r, radius, r.x, r.y, r.Right(), r.Bottom(),
                         {{0.0f, C::white.WithAlpha(0.16f)}, {0.5f, accent.WithAlpha(0.28f + 0.25f * lift)}, {1.0f, C::white.WithAlpha(0.04f)}});
    // A light travels around the border of a card that wants attention.
    if (!Reduced() && (lift > 0.01f || update || busy || large)) {
        const float seed = product.id == ProductId::Larp ? 140.0f : product.id == ProductId::Vodka ? 260.0f : 0.0f;
        g_.BorderLight(r, radius, static_cast<float>(std::fmod(t_ * 38.0 + seed, 360.0)), Mix(accent, C::white, 0.35f).WithAlpha(0.6f * energy),
                       1.6f, 0.2f);
    }

    // Emblem, name and state. A narrow card (three across a small window)
    // is "mini": versions as two lines, the main buttons only; the edition's
    // page has the rest.
    const bool mini = !large && r.w < 260;
    const bool compact = (r.h < 286 && !large) || mini;
    const float pad = large ? 28.0f : mini ? 18.0f : 24.0f;
    const float tile = large ? 68.0f : mini ? 46.0f : compact ? 56.0f : 60.0f;
    Emblem({r.x + pad, r.y + pad, tile, tile}, accent, energy);
    const float tx = r.x + pad + tile + (mini ? 12.0f : 18.0f);
    const Font nameFont = mini ? Font::Title : Font::CardTitle;
    // The state badge sits beside the name; in a narrow card, where the name
    // wouldn't fit beside it, it takes the line under the name instead.
    const std::wstring name = Widen(product.shortName);
    std::wstring stateText = StateText(e.state);
    if (mini && e.state == CardState::UpdateAvailable) stateText = L"Update";  // beside the emblem, not over it
    const float nameW = g_.TextWidth(name, nameFont);
    const float stateW = g_.TextWidth(stateText, Font::SmallStrong) + 40;
    const bool badgeBelow = tx + nameW + 12 + stateW > r.Right() - pad;
    const float badgeY = badgeBelow ? r.y + pad + (mini ? 24.0f : 34.0f) : r.y + pad + 2;
    const float badgeW = Badge(r.Right() - pad, badgeY, stateText, StateColor(e.state));
    if (update && !Reduced()) {
        const float ph = static_cast<float>(std::fmod(t_ * 0.8, 1.0));
        const float bx = r.Right() - pad - badgeW + 14;
        g_.StrokeEllipse(bx, badgeY + 14, 4 + 8 * ph, 4 + 8 * ph, C::gold.WithAlpha(0.55f * (1 - ph)), 1.2f);
    }
    g_.Text(name, {tx, r.y + pad - 3, r.Right() - pad - (badgeBelow ? 0 : badgeW + 8) - tx, mini ? 28.0f : 36.0f}, nameFont, C::white);
    if (!badgeBelow) {
        g_.Text(L"ViceX edition · GTA VI through " + Widen(product.host.name), {tx, r.y + pad + 32, r.w - (tx - r.x) - pad, 20},
                Font::Small, C::muted);
    }

    // Installed and latest, as two tiles.
    float y = r.y + pad + tile + (compact ? 14.0f : 18.0f);
    const float tileH = compact ? 60.0f : 66.0f;
    const float colGap = 12;
    const float colW = (r.w - 2 * pad - colGap) / 2;
    std::wstring latest = L"Not checked";
    Color latestColor = C::muted;
    std::wstring latestTag;
    Color tagColor = C::gold;
    if (e.offer) {
        latest = Widen(e.offer->version.ToString());
        latestColor = update ? C::goldHi : C::text;
        if (update) latestTag = L"NEW";
        else if (e.offer->release.prerelease) latestTag = L"BETA";
    } else if (view_->checking) {
        latest = L"Checking…";
    } else if (view_->checkedOnce) {
        latest = L"None yet";
    }
    std::wstring installedTag;
    Color installedTagColor = C::green;
    if (e.state == CardState::UpToDate) installedTag = L"LATEST";
    float statsH = tileH;
    if (mini) {
        // Two lines: what's installed, what's on GTA Hub.
        const float rowH = 24;
        auto line = [&](float ly, const std::wstring& what, const std::wstring& value, Color valueColor, const std::wstring& tag,
                        Color chipColor) {
            g_.Text(what, {r.x + pad, ly, 70, rowH}, Font::Small, C::muted);
            float right = r.Right() - pad;
            if (!tag.empty()) {
                const float tw = g_.TextWidth(tag, Font::Tiny) + 12;
                const Rect chip{right - tw, ly + 3, tw, 18};
                g_.FillRound(chip, 6, chipColor.WithAlpha(0.16f));
                g_.Text(tag, chip, Font::Tiny, Mix(chipColor, C::white, 0.35f), Align::Center);
                right -= tw + 6;
            }
            g_.Text(value, {r.x + pad + 62, ly, right - (r.x + pad + 62), rowH}, Font::SmallStrong, valueColor, Align::Right);
        };
        g_.FillRound({r.x + pad, y + rowH - 0.5f, r.w - 2 * pad, 1}, 0.5f, C::white.WithAlpha(0.06f));
        line(y, L"Installed", VersionOf(e), e.install.present ? C::text : C::muted, installedTag, installedTagColor);
        line(y + rowH, L"GTA Hub", latest, latestColor, latestTag, tagColor);
        statsH = 2 * rowH;
    } else {
        StatTile({r.x + pad, y, colW, tileH}, L"INSTALLED", VersionOf(e), e.install.present ? C::text : C::muted, installedTag,
                 installedTagColor);
        StatTile({r.x + pad + colW + colGap, y, colW, tileH}, L"ON GTA HUB", latest, latestColor, latestTag, tagColor);
    }

    // Progress, the launch, an error or the host.
    y += statsH + (compact ? 12.0f : 16.0f);
    const float lineW = r.w - 2 * pad;
    if (busy) {
        std::wstring what = L"Installing…";
        if (e.queued) what = L"Waiting for the other task…";
        else if (e.state == CardState::Downloading) {
            what = e.total ? L"Downloading " + Mb(e.done) + L" of " + Mb(e.total) : L"Downloading…";
        } else if (e.state == CardState::Verifying) {
            what = L"Checking the download (SHA-256)…";
        }
        const float f = e.total ? static_cast<float>(e.done) / static_cast<float>(e.total) : 0.0f;
        g_.Text(what, {r.x + pad, y - 2, lineW - 60, 20}, Font::Small, C::text2);
        if (e.state == CardState::Downloading && e.total && !e.queued) {
            g_.Text(std::to_wstring(static_cast<int>(f * 100.0f + 0.5f)) + L"%", {r.Right() - pad - 60, y - 2, 60, 20}, Font::StatSmall,
                    Mix(accent, C::white, 0.5f), Align::Right);
        }
        Progress({r.x + pad, y + 22, lineW, 7}, Animate("prog:" + key, f, 0.25f), Mix(accent, C::violetHi, 0.3f),
                 e.state != CardState::Downloading || e.queued);
    } else if (e.run != RunState::Idle) {
        const Color c = e.run == RunState::Loaded ? C::green : e.run == RunState::Problem ? C::red : C::lilac;
        if (e.run == RunState::Waiting || e.run == RunState::GameStarting) {
            busy_ = true;
            const float pulse = static_cast<float>(std::fmod(t_ * 0.9, 1.0));
            g_.StrokeEllipse(r.x + pad + 6, y + 9, 5 + 9 * pulse, 5 + 9 * pulse, c.WithAlpha(0.5f * (1 - pulse)), 1.3f);
        }
        g_.Glow(r.x + pad + 6, y + 9, 12, 12, c.WithAlpha(0.5f));
        g_.FillEllipse(r.x + pad + 6, y + 9, 4.5f, 4.5f, c);
        // The title, and the detail under it where that clears the buttons
        // (in two lines where there's room for them); else on the same line.
        const std::wstring title = Widen(e.runTitle);
        const float room = r.Bottom() - pad - 44 - 6 - (y + 18);
        if (room >= 18.0f) {
            g_.Text(title, {r.x + pad + 20, y - 1, lineW - 20, 20}, Font::SmallStrong, C::text);
            const bool twoLines = large && room >= 38.0f;
            g_.Text(Widen(e.runDetail), {r.x + pad + 20, y + 18, lineW - 20, twoLines ? 40.0f : 20.0f}, Font::Small, C::muted,
                    Align::Left, twoLines, false);
        } else {
            const float tw = std::min(g_.TextWidth(title, Font::SmallStrong), lineW - 20);
            g_.Text(title, {r.x + pad + 20, y - 1, tw + 2, 20}, Font::SmallStrong, C::text);
            g_.Text(L"· " + Widen(e.runDetail), {r.x + pad + 28 + tw, y - 1, lineW - 28 - tw, 20}, Font::Small, C::muted);
        }
    } else if (e.state == CardState::Error) {
        g_.DrawIcon(Icon::Alert, r.x + pad + 8, y + 9, 16, C::red);
        g_.Text(Widen(e.error), {r.x + pad + 24, y - 1, lineW - 24, 40}, Font::Small, Mix(C::red, C::white, 0.5f), Align::Left, true,
                false);
    } else {
        const launcher::HostInstall& host = e.host;
        g_.DrawIcon(Icon::Gamepad, r.x + pad + 8, y + 9, 17, host.found ? Mix(accent, C::white, 0.3f) : C::faint);
        if (host.found) {
            std::wstring text = Widen(product.host.name) + L" found" +
                                (host.version.empty() || mini ? L"" : L" · " + Widen(host.version));
            const float tw = std::min(g_.TextWidth(text, Font::Small), lineW - (mini ? 90.0f : 130.0f));
            g_.Text(text, {r.x + pad + 26, y - 1, tw + 4, 20}, Font::Small, C::text2);
            // What the host's makers have out, when the launcher read it.
            if (e.hostLatest) {
                const std::wstring chip = e.hostNewer ? Widen(e.hostLatest->tag) + L" is out" : L"newest";
                const Color cc = e.hostNewer ? C::gold : C::green;
                const float cw = g_.TextWidth(chip, Font::Tiny) + 16;
                const Rect cr{r.x + pad + 26 + tw + 10, y - 0.5f, cw, 19};
                g_.FillRound(cr, 6, cc.WithAlpha(0.14f));
                g_.StrokeRound(cr, 6, cc.WithAlpha(0.32f));
                g_.Text(chip, cr, Font::Tiny, Mix(cc, C::white, 0.35f), Align::Center);
            }
        } else if (view_->ready) {
            const std::wstring text = Widen(product.host.name) + (mini ? L" not found · " : L" not found on this PC · ");
            g_.Text(text, {r.x + pad + 26, y - 1, lineW - 26, 20}, Font::Small, C::muted);
            const float tw = g_.TextWidth(text, Font::Small);
            const ProductId id = e.id;
            Link("locate:" + key, r.x + pad + 26 + tw, y - 1, L"Locate…", [this, id] {
                if (!host_.pickFolder) return;
                const auto folder = host_.pickFolder(L"Choose " + Widen(launcher::ProductById(id).host.name) + L"'s folder");
                if (folder && cmd_.setHostFolder) cmd_.setHostFolder(id, *folder);
            }, Font::Small);
        }
        // Under it, when there's room: the last thing that happened to this edition.
        const float buttonsTop = r.Bottom() - pad - 44;
        if (!mini && y + 30 + 20 <= buttonsTop - 8) {
            for (const launcher::Activity& a : view_->activity) {
                if (a.product != key) continue;
                g_.DrawIcon(Icon::Clock, r.x + pad + 8, y + 39, 15, C::faint);
                const std::wstring when = Ago(a.at);
                const float ww = g_.TextWidth(when, Font::Small);
                g_.Text(Widen(a.text), {r.x + pad + 26, y + 29, lineW - 26 - ww - 14, 20}, Font::Small, C::muted);
                g_.Text(when, {r.Right() - pad - ww - 2, y + 29, ww + 2, 20}, Font::Small, C::faint, Align::Right);
                break;
            }
        }
    }

    DrawCardButtons(e, {r.x + pad, r.Bottom() - pad - 44, r.w - 2 * pad, 44}, large, mini);
    g_.PopLayer();
}

void LauncherUi::DrawCardButtons(const EditionView& e, Rect row, bool large, bool mini) {
    const ProductId id = e.id;
    const std::string key = e.product->key;
    const Color accent = Mix(C::violet, AccentOf(*e.product), 0.45f);
    // A mini card: one button takes the row, two share it, no icon buttons.
    const float half = std::floor((row.w - 10) / 2);
    const float bw = mini ? row.w : large ? std::clamp(row.w * 0.4f, 124.0f, 168.0f) : std::clamp(row.w * 0.38f, 116.0f, 154.0f);
    float x = row.x;
    auto next = [&](float w) {
        const Rect r{x, row.y, w, row.h};
        x += w + 10;
        return r;
    };
    auto launch = [this, id] {
        if (cmd_.launch) cmd_.launch(id);
    };
    if (Busy(e.state)) {
        Button("btn:cancel:" + key, next(bw), L"Cancel", Icon::X, Style::Secondary, [this, id] {
            if (cmd_.cancel) cmd_.cancel(id);
        }, e.state == CardState::Downloading);
    } else if (e.run == RunState::Waiting || e.run == RunState::GameStarting) {
        Button("btn:stop:" + key, next(bw), L"Stop", Icon::X, Style::Secondary, [this, id] {
            if (cmd_.stopLaunch) cmd_.stopLaunch(id);
        });
    } else if (e.run == RunState::Loaded) {
        Button("btn:running:" + key, next(bw), L"Running", Icon::Check, Style::Secondary, nullptr, false);
    } else if (e.run == RunState::Problem) {
        Button("btn:retry:" + key, next(bw), L"Try again", Icon::Refresh, Style::Primary, launch, true, false, accent);
    } else {
        switch (e.state) {
            case CardState::UpdateAvailable:
                Button("btn:update:" + key, next(mini ? half : bw), L"Update", Icon::Download, Style::Gold,
                       [this, id] { OpenModal(ModalKind::Install, id); });
                Button("btn:launch:" + key, next(mini ? half : std::min(large ? 132.0f : 116.0f, row.Right() - x)), L"Launch", Icon::Play,
                       Style::Secondary, launch, true, false, accent);
                break;
            case CardState::NotInstalled:
                if (e.offer) {
                    Button("btn:install:" + key, next(bw), L"Install", Icon::Download, Style::Primary,
                           [this, id] { OpenModal(ModalKind::Install, id); }, true, false, accent);
                } else {
                    Button("btn:check:" + key, next(bw + 30), L"Check GTA Hub", Icon::Refresh, Style::Secondary, [this] {
                        if (cmd_.checkForUpdates) cmd_.checkForUpdates();
                    }, !view_->checking);
                }
                break;
            case CardState::NotPublished:
                Button("btn:none:" + key, next(bw + 30), L"No release yet", Icon::Clock, Style::Secondary, nullptr, false);
                break;
            case CardState::Error:
                if (e.install.present) {
                    Button("btn:launch:" + key, next(mini && e.offer ? half : bw), L"Launch", Icon::Play, Style::Primary, launch, true,
                           false, accent);
                }
                if (e.offer) {
                    Button("btn:retryinstall:" + key, next(e.install.present ? (mini ? half : 108.0f) : bw), L"Retry", Icon::Refresh,
                           e.install.present ? Style::Secondary : Style::Primary, [this, id] { OpenModal(ModalKind::Install, id); },
                           true, false, accent);
                }
                break;
            case CardState::Loading:
                Button("btn:loading:" + key, next(bw), L"Launch", Icon::Play, Style::Primary, nullptr, false, false, accent);
                break;
            default:
                Button("btn:launch:" + key, next(bw), L"Launch", Icon::Play, Style::Primary, launch, true, false, accent);
                break;
        }
    }
    // Notes and folder on the right.
    if (mini) return;
    float rx = row.Right() - 44;
    if (e.install.present && rx >= x) {
        const auto home = e.install.home;
        IconButton("btn:folder:" + key, {rx, row.y, 44, 44}, Icon::Folder, [this, home] {
            if (host_.openFolder) host_.openFolder(home);
        }, L"Open the install folder");
        rx -= 54;
    }
    if (e.offer && rx >= x) {
        IconButton("btn:notes:" + key, {rx, row.y, 44, 44}, Icon::Notes, [this, id] { OpenModal(ModalKind::Notes, id); },
                   L"Release notes");
    }
}

void LauncherUi::DrawGtaHub(Rect r) {
    Panel(r, 20, C::violet);
    const float pad = 20;
    PanelHeader(r, Icon::Cloud, C::lilac, L"GTA Hub");
    const std::wstring open = L"Open GTA Hub";
    const float ow = g_.TextWidth(open, Font::SmallStrong);
    Link("hub:open", r.Right() - pad - ow - 18, r.y + 25, open, [this] {
        if (host_.openUrl) host_.openUrl(launcher::ReleasesSiteBase() + "/Draco");
    });
    g_.DrawIcon(Icon::External, r.Right() - pad - 7, r.y + 34, 13, C::link);

    // Connection.
    float y = r.y + 62;
    Color dot = C::muted;
    std::wstring state = L"Not checked yet";
    if (view_->checking) {
        dot = C::lilac;
        state = L"Checking now…";
    } else if (view_->offline) {
        dot = C::red;
        state = L"Offline";
    } else if (!view_->checkError.empty()) {
        dot = C::gold;
        state = L"Couldn't reach GTA Hub";
    } else if (view_->checkedOnce) {
        dot = C::green;
        state = L"Connected";
    }
    if (view_->checking) {
        Spinner(r.x + pad + 6, y + 10, 5, dot);
    } else {
        if (view_->checkedOnce && view_->checkError.empty() && !Reduced()) {
            const float ph = static_cast<float>(std::fmod(t_ * 0.6, 1.0));
            g_.StrokeEllipse(r.x + pad + 6, y + 10, 4 + 8 * ph, 4 + 8 * ph, dot.WithAlpha(0.5f * (1 - ph)), 1.2f);
        }
        g_.Glow(r.x + pad + 6, y + 10, 10, 10, dot.WithAlpha(0.5f));
        g_.FillEllipse(r.x + pad + 6, y + 10, 4, 4, dot);
    }
    if (view_->lastCheck > 0) state += L" · last check " + Ago(view_->lastCheck);
    if (view_->fromCache) state += L" · saved list";
    g_.Text(state, {r.x + pad + 20, y, r.w - 2 * pad - 20, 20}, Font::Small, C::text2);

    // The newest release of each product.
    y += 32;
    struct Row {
        std::wstring name;
        Color accent;
        std::optional<launcher::Offer> offer;
        bool current;
        int edition;  // -1 for the launcher
    };
    std::vector<Row> rows;
    rows.push_back({L"Launcher", C::violet, view_->launcherOffer, !view_->launcherOffer && view_->checkedOnce, -1});
    for (std::size_t i = 0; i < view_->editions.size(); ++i) {
        const EditionView& e = view_->editions[i];
        rows.push_back({Widen(e.product->name), AccentOf(*e.product), e.offer, false, static_cast<int>(i)});
    }
    for (const Row& row : rows) {
        if (y + 42 > r.Bottom() - 8) break;
        const Rect rr{r.x + 12, y, r.w - 24, 42};
        const std::string id = "hub:row:" + std::to_string(row.edition);
        const bool clickable = row.offer.has_value();
        const float hv = clickable ? HoverOf(id, 0.18f) : 0.0f;
        g_.FillRoundLinear(rr, 12, rr.x, rr.y, rr.Right(), rr.y,
                           {{0.0f, row.accent.WithAlpha(0.06f + 0.10f * hv)}, {1.0f, C::white.WithAlpha(0.02f + 0.03f * hv)}});
        if (hv > 0.01f) g_.StrokeRound(rr, 12, row.accent.WithAlpha(0.35f * hv));
        g_.Mark(rr.x + 22, rr.Cy(), 12, Mix(row.accent, C::white, 0.5f), row.accent, C::white.WithAlpha(0.9f));
        g_.Text(row.name, {rr.x + 42, rr.y, rr.w * 0.5f, rr.h}, Font::Body, C::text);
        std::wstring right;
        Color rc = C::text2;
        if (row.offer) {
            right = Widen(row.offer->version.ToString());
            if (row.offer->release.prerelease) right += L" beta";
            if (row.offer->release.publishedAt.size() >= 10) right += L"  ·  " + Widen(row.offer->release.publishedAt.substr(0, 10));
        } else if (row.current) {
            right = Widen(launcherVersion_) + L"  ·  this one";
            rc = C::muted;
        } else {
            right = view_->checkedOnce ? L"No release yet" : L"—";
            rc = C::muted;
        }
        g_.Text(right, {rr.x + rr.w * 0.42f, rr.y, rr.w * 0.58f - (clickable ? 32.0f : 14.0f), rr.h}, Font::Small, rc, Align::Right);
        if (clickable) {
            g_.DrawIcon(Icon::Chevron, rr.Right() - 17 + 2 * hv, rr.Cy(), 14, Mix(C::muted, C::text, hv));
            if (row.edition < 0) {
                AddHit(id, rr, [this] { ShowLauncherDialog(); });
            } else {
                const ProductId pid = view_->editions[static_cast<std::size_t>(row.edition)].id;
                AddHit(id, rr, [this, pid] { OpenModal(ModalKind::Notes, pid); });
            }
        }
        y += 48;
    }
    if (y + 44 < r.Bottom()) {
        g_.DrawIcon(Icon::Shield, r.x + pad + 8, r.Bottom() - 36, 16, C::green.WithAlpha(0.8f));
        g_.Text(L"Downloads come from git.gtahub.st and are checked against each release's SHA-256 sums before anything is installed.",
                {r.x + pad + 26, r.Bottom() - 50, r.w - 2 * pad - 26, 40}, Font::Small, C::faint, Align::Left, true, false);
    }
}

void LauncherUi::DrawActivity(Rect r) {
    Panel(r, 20, C::cyan);
    const float pad = 20;
    PanelHeader(r, Icon::Pulse, C::cyan, L"Recent activity");
    float y = r.y + 66;
    if (view_->activity.empty()) {
        g_.Text(L"Nothing yet. Installs, updates, new releases and launches show up here.", {r.x + pad, y, r.w - 2 * pad, 60},
                Font::Small, C::muted, Align::Left, true, false);
        return;
    }
    struct Entry {
        Icon icon;
        Color c;
        const launcher::Activity* a;
    };
    std::vector<Entry> shown;
    for (const launcher::Activity& a : view_->activity) {
        if (y + 46 > r.Bottom() - 8) break;
        Icon icon = Icon::Info;
        Color c = C::lilac;
        if (a.kind == "release") { icon = Icon::Spark; c = C::gold; }
        else if (a.kind == "installed" || a.kind == "updated") { icon = Icon::Download; c = C::green; }
        else if (a.kind == "migrated") { icon = Icon::Folder; c = C::lilac; }
        else if (a.kind == "error") { icon = Icon::Alert; c = C::red; }
        else if (a.kind == "launcher") { icon = Icon::Refresh; c = C::violet; }
        else if (a.kind == "restored") { icon = Icon::Undo; c = C::cyan; }
        else if (a.kind == "launched") { icon = Icon::Play; c = C::cyan; }
        else if (a.kind == "loaded") { icon = Icon::Check; c = C::green; }
        else if (a.kind == "closed") { icon = Icon::Power; c = C::muted; }
        else if (a.kind == "host") { icon = Icon::Gamepad; c = C::orchid; }
        shown.push_back({icon, c, &a});
        y += 48;
    }
    // A timeline: one line through every event.
    const float lx = r.x + pad + 15;
    if (shown.size() > 1) {
        g_.LineGradient(lx, r.y + 66 + 18, lx, r.y + 66 + 18 + 48.0f * static_cast<float>(shown.size() - 1),
                        {{0.0f, C::white.WithAlpha(0.16f)}, {1.0f, C::white.WithAlpha(0.03f)}}, 1.5f);
    }
    y = r.y + 66;
    for (const Entry& en : shown) {
        g_.FillEllipse(lx, y + 18, 15, 15, Hex(0x0F1330));
        IconChip(lx, y + 18, 30, en.icon, en.c, true);
        g_.Text(Widen(en.a->text), {r.x + pad + 42, y + 1, r.w - 2 * pad - 42, 20}, Font::Small, C::text2);
        g_.Text(Ago(en.a->at), {r.x + pad + 42, y + 19, r.w - 2 * pad - 42, 18}, Font::Small, C::faint);
        y += 48;
    }
}

// ---------- Edition pages ----------

void LauncherUi::DrawEditionPage(ProductId id, Rect area) {
    const EditionView* e = Edition(id);
    if (e == nullptr) return;
    const float gap = 20;
    const float leftW = std::floor(std::max(390.0f, (area.w - gap) * 0.58f));
    const float rightW = area.w - leftW - gap;
    const float heroH = std::clamp(area.h * 0.47f, 286.0f, 318.0f);
    PushEnter(0);
    if (!view_->ready) {
        DrawSkeleton({area.x, area.y, leftW, heroH});
    } else {
        DrawEditionCard(*e, {area.x, area.y, leftW, heroH}, true);
    }
    g_.PopLayer();
    PushEnter(2);
    DrawNotesPanel(*e, {area.x, area.y + heroH + gap, leftW, area.h - heroH - gap});
    g_.PopLayer();
    const float hostH = std::min(300.0f, (area.h - gap) * 0.56f);
    PushEnter(1);
    DrawHostPanel(*e, {area.x + leftW + gap, area.y, rightW, hostH});
    g_.PopLayer();
    PushEnter(3);
    DrawInstallPanel(*e, {area.x + leftW + gap, area.y + hostH + gap, rightW, area.h - hostH - gap});
    g_.PopLayer();
}

void LauncherUi::DrawHostPanel(const EditionView& e, Rect r) {
    const launcher::Product& p = *e.product;
    const Color accent = AccentOf(p);
    Panel(r, 20, accent);
    const float pad = 20;
    PanelHeader(r, Icon::Gamepad, accent, L"Game host · " + Widen(p.host.name));
    const ProductId id = e.id;
    auto locate = [this, id] {
        if (!host_.pickFolder) return;
        const auto folder = host_.pickFolder(L"Choose " + Widen(launcher::ProductById(id).host.name) + L"'s folder");
        if (folder && cmd_.setHostFolder) cmd_.setHostFolder(id, *folder);
    };
    float y = r.y + 64;
    const float w = r.w - 2 * pad;
    if (e.host.found) {
        std::wstring how = L"Found on this PC";
        if (e.host.how == "remembered") how = L"Remembered from last time";
        if (e.host.how == "running") how = L"Found while it was running";
        if (e.host.how == "chosen") how = L"Chosen by you";
        g_.Text(e.host.version.empty() ? L"Version not shown by " + Widen(p.host.name) : Widen(e.host.version), {r.x + pad, y, w, 24},
                Font::StatSmall, C::text);
        g_.Text(Widen(e.host.folder.u8string()), {r.x + pad, y + 24, w, 20}, Font::Mono, C::muted);
        g_.Text(how, {r.x + pad, y + 44, w, 20}, Font::Small, C::faint);
        y += 72;
        // The host's newest release, from its own release list.
        if (y + 30 < r.Bottom() - 56) {
            Rect line{r.x + pad, y, w, 30};
            if (e.hostLatest) {
                const Color c = e.hostNewer ? C::gold : C::green;
                g_.FillRound(line, 10, c.WithAlpha(0.09f));
                g_.StrokeRound(line, 10, c.WithAlpha(0.25f));
                g_.DrawIcon(e.hostNewer ? Icon::Spark : Icon::Check, line.x + 16, line.Cy(), 15, c);
                std::wstring text = e.hostNewer ? Widen(p.host.name) + L" " + Widen(e.hostLatest->tag) + L" is out"
                                                : L"Newest " + Widen(p.host.name) + L" release (" + Widen(e.hostLatest->tag) + L")";
                if (!e.hostNewer && !e.host.version.empty() && !launcher::HostVersionFromText(e.host.version)) {
                    text = L"Newest " + Widen(p.host.name) + L": " + Widen(e.hostLatest->tag);
                }
                g_.Text(text, {line.x + 32, line.y, line.w - 110, line.h}, Font::SmallStrong, Mix(c, C::white, 0.45f));
                const std::string url = e.hostLatest->pageUrl.empty() ? p.host.homePage : e.hostLatest->pageUrl;
                const std::wstring linkText = e.hostNewer ? L"Get it" : L"Notes";
                const float lw = g_.TextWidth(linkText, Font::SmallStrong);
                Link("host:latest:" + p.key, line.Right() - 14 - lw, line.y + 5, linkText, [this, url] {
                    if (host_.openUrl) host_.openUrl(url);
                });
            } else if (e.hostListFailed) {
                g_.DrawIcon(Icon::Info, line.x + 8, line.Cy(), 15, C::faint);
                g_.Text(L"Couldn't read " + Widen(p.host.name) + L"'s release list this time.", {line.x + 24, line.y, line.w - 24, line.h},
                        Font::Small, C::faint);
            } else if (!p.host.releasesApi.empty()) {
                g_.DrawIcon(Icon::Info, line.x + 8, line.Cy(), 15, C::faint);
                g_.Text(view_->settings.checkHosts ? L"Check for updates to compare with " + Widen(p.host.name) + L"'s releases."
                                                   : L"Comparing with " + Widen(p.host.name) + L"'s releases is off in Settings.",
                        {line.x + 24, line.y, line.w - 24, line.h}, Font::Small, C::faint);
            }
            if (!p.host.releasesApi.empty()) y += 42;
        }
        // The choice is larp's setting (Settings › larp starts with); darner's
        // folder has one way in.
        if (p.id == ProductId::Larp && p.host.startScripts.size() > 1 && y + 36 < r.Bottom() - 56) {
            g_.Text(L"Start with", {r.x + pad, y, 90, 36}, Font::Small, C::muted);
            std::vector<std::wstring> options;
            int selected = 0;
            const std::string current = e.host.startScript.filename().u8string();
            for (std::size_t i = 0; i < p.host.startScripts.size(); ++i) {
                std::wstring label = Widen(p.host.startScripts[i]);
                if (p.host.startScripts[i] == "series-x.cmd") label = L"Series X";
                if (p.host.startScripts[i] == "series-s.cmd") label = L"Series S";
                options.push_back(label);
                if (p.host.startScripts[i] == current) selected = static_cast<int>(i);
            }
            Segmented("host:script:" + p.key, {r.x + pad + 84, y, std::min(240.0f, w - 84), 36}, options, selected,
                      [this, scripts = p.host.startScripts](int i) {
                          launcher::LauncherSettings s = view_->settings;
                          s.larpScript = scripts[static_cast<std::size_t>(i)];
                          if (cmd_.changeSettings) cmd_.changeSettings(s);
                      });
        } else if (!e.host.startScript.empty() && y + 24 < r.Bottom() - 56) {
            g_.Text(L"Starts with " + Widen(e.host.startScript.filename().u8string()), {r.x + pad, y, w, 20}, Font::Small, C::muted);
        }
        const float by = r.Bottom() - pad - 40;
        Button("host:change:" + p.key, {r.x + pad, by, 156, 40}, L"Change folder", Icon::Folder, Style::Secondary, locate);
        const auto folder = e.host.folder;
        IconButton("host:open:" + p.key, {r.x + pad + 166, by, 40, 40}, Icon::External, [this, folder] {
            if (host_.openFolder) host_.openFolder(folder);
        }, L"Open " + Widen(p.host.name) + L"'s folder");
    } else {
        g_.Text(Widen(p.host.name) + L" wasn't found on this PC. ViceX never downloads or changes it: get it from its own page, "
                                     L"then show the launcher where it is. You can also start the game yourself; Launch still works.",
                {r.x + pad, y, w, r.h - 130}, Font::Small, C::text2, Align::Left, true, false);
        const float by = r.Bottom() - pad - 40;
        Button("host:locate:" + p.key, {r.x + pad, by, 156, 40}, L"Locate folder", Icon::Folder, Style::Secondary, locate, view_->ready);
        const std::string page = p.host.homePage;
        Button("host:get:" + p.key, {r.x + pad + 166, by, 136, 40}, L"Get " + Widen(p.host.name), Icon::External, Style::Ghost,
               [this, page] {
                   if (host_.openUrl) host_.openUrl(page);
               });
    }
}

void LauncherUi::DrawInstallPanel(const EditionView& e, Rect r) {
    Panel(r, 20);
    const float pad = 20;
    const float w = r.w - 2 * pad;
    PanelHeader(r, Icon::Box, C::lilac, L"Installation");
    float y = r.y + 64;
    g_.Text(L"FOLDER", {r.x + pad, y, w, 16}, Font::Section, C::faint);
    const std::wstring path = Widen(e.install.home.u8string());
    const float ph = std::min(40.0f, g_.TextHeight(path, Font::Mono, w));
    g_.Text(path, {r.x + pad, y + 18, w, ph + 2}, Font::Mono, C::text2, Align::Left, true, false);
    y += 28 + ph;
    if (e.install.present && y + 40 < r.Bottom() - 58) {
        std::wstring how = L"Version read from the installed files";
        if (e.install.howKnown == "manifest") how = L"Installed and checked by this launcher";
        if (e.install.howKnown == "log") how = L"Set up by an older launcher (version from vicex.log)";
        g_.DrawIcon(Icon::Shield, r.x + pad + 7, y + 10, 14, C::green.WithAlpha(0.8f));
        g_.Text(how, {r.x + pad + 22, y, w - 22, 20}, Font::Small, C::muted);
        g_.DrawIcon(Icon::Sliders, r.x + pad + 7, y + 31, 14, C::lilac.WithAlpha(0.8f));
        g_.Text(e.install.hasSettings ? L"Your settings.ini is kept across updates" : L"Default settings so far",
                {r.x + pad + 22, y + 21, w - 22, 20}, Font::Small, C::muted);
        y += 48;
    } else if (!e.install.present) {
        g_.Text(L"Not installed yet. Installing puts ViceX in this folder; nothing else on your PC is changed.",
                {r.x + pad, y, w, 40}, Font::Small, C::muted, Align::Left, true, false);
    }
    const float by = r.Bottom() - pad - 40;
    if (by < y - 4) return;
    const ProductId id = e.id;
    if (e.install.present) {
        const auto home = e.install.home;
        Button("inst:open:" + e.product->key, {r.x + pad, by, 136, 40}, L"Open folder", Icon::Folder, Style::Secondary,
               [this, home] {
                   if (host_.openFolder) host_.openFolder(home);
               });
    }
    if (e.install.hasBackup) {
        Button("inst:restore:" + e.product->key, {r.x + pad + 146, by, 176, 40}, L"Restore previous", Icon::Undo, Style::Ghost,
               [this, id] { OpenModal(ModalKind::Restore, id); },
               e.run == RunState::Idle && e.state != CardState::Downloading && e.state != CardState::Installing);
    }
}

void LauncherUi::DrawNotesPanel(const EditionView& e, Rect r) {
    if (r.h < 90) return;
    Panel(r, 20);
    const float pad = 20;
    std::wstring title = L"Release notes";
    if (e.offer) title += L" · " + Widen(e.offer->version.ToString());
    PanelHeader(r, Icon::Notes, C::lilac, title);
    if (!e.offer) {
        g_.Text(view_->checkedOnce ? L"GTA Hub has no release for this edition yet." : L"Check for updates to see the latest release notes.",
                {r.x + pad, r.y + 66, r.w - 2 * pad, 40}, Font::Small, C::muted, Align::Left, true, false);
        return;
    }
    const std::string url = e.offer->release.pageUrl;
    if (!url.empty()) {
        const std::wstring label = L"View on GTA Hub";
        const float lw = g_.TextWidth(label, Font::SmallStrong);
        Link("notes:page:" + e.product->key, r.Right() - pad - lw, r.y + 25, label, [this, url] {
            if (host_.openUrl) host_.openUrl(url);
        });
    }
    const std::wstring notes = Widen(launcher::NotesToText(e.offer->release.body, 6000));
    ScrollText("notes:" + e.product->key, {r.x + pad, r.y + 62, r.w - 2 * pad + 6, r.h - 62 - 16},
               notes.empty() ? L"This release has no notes." : notes, Font::Small, C::text2);
}

// ---------- Settings and Support ----------

void LauncherUi::DrawSettings(Rect area) {
    const launcher::LauncherSettings s = view_->settings;
    auto change = [this](launcher::LauncherSettings next) {
        if (cmd_.changeSettings) cmd_.changeSettings(next);
    };
    const bool twoColumns = area.w >= 860;
    const float gap = 20;
    const float colW = twoColumns ? (area.w - gap) / 2 : std::min(area.w, 860.0f);
    constexpr float kRow = 74;

    // One column scrolls when it doesn't fit.
    const float contentH = twoColumns ? 0.0f : 64 + 3 * kRow + 12 + gap + 64 + kRow + 60 + gap + 64 + kRow + 12 + gap + 290;
    const float max = std::max(0.0f, contentH - area.h);
    float& sc = scroll_["settings"];
    sc = std::clamp(sc, 0.0f, max);
    const float shown = Animate("sc:settings", sc, 0.16f);
    if (max > 0) wheels_.push_back({area, "settings", max});
    const float top = area.y - shown;

    auto toggleRow = [&](const std::string& id, float py, Icon icon, const std::wstring& title, const std::wstring& text, bool on,
                         std::function<void()> flip, Rect panel) {
        const Rect row{panel.x + 10, py, panel.w - 20, kRow - 6};
        const float hv = HoverOf(id + ":row", 0.2f);
        g_.FillRound(row, 14, C::white.WithAlpha(0.045f * hv));
        g_.DrawIcon(icon, row.x + 22, row.y + 22, 17, Mix(C::muted, C::lilac, hv));
        g_.Text(title, {row.x + 44, row.y + 9, row.w - 120, 22}, Font::BodyStrong, C::text);
        g_.Text(text, {row.x + 44, row.y + 31, row.w - 120, 36}, Font::Small, C::muted, Align::Left, true, false);
        AddHit(id + ":row", row, flip);
        Toggle(id, row.Right() - 62, row.y + 21, on, flip);
    };
    auto section = [&](Rect r, Icon icon, Color color, const std::wstring& title) {
        Panel(r, 20);
        PanelHeader(r, icon, color, title);
    };

    // Updates.
    float lx = area.x, ly = top;
    const Rect updates{lx, ly, colW, 64 + 3 * kRow + 12};
    PushEnter(0);
    section(updates, Icon::Refresh, C::violetHi, L"Updates");
    toggleRow("set:check", updates.y + 62, Icon::Cloud, L"Check for updates when the launcher opens",
              L"Reads GTA Hub's release lists. Nothing is downloaded until you click Install or Update.", s.checkOnStart,
              [s, change] {
                  auto n = s;
                  n.checkOnStart = !n.checkOnStart;
                  change(n);
              },
              updates);
    toggleRow("set:betas", updates.y + 62 + kRow, Icon::Bolt, L"Include beta releases",
              L"Offer pre-releases too. If a beta is installed, newer betas are offered anyway.", s.includeBetas,
              [s, change] {
                  auto n = s;
                  n.includeBetas = !n.includeBetas;
                  change(n);
              },
              updates);
    toggleRow("set:hosts", updates.y + 62 + 2 * kRow, Icon::Gamepad, L"Compare the hosts with their releases",
              L"With each check, reads larp's and Vodka's release lists on GitHub to say when a newer one is out. Nothing is downloaded.",
              s.checkHosts,
              [s, change] {
                  auto n = s;
                  n.checkHosts = !n.checkHosts;
                  change(n);
              },
              updates);
    g_.PopLayer();
    ly += updates.h + gap;

    // Launching.
    const Rect launching{lx, ly, colW, 64 + kRow + 60};
    PushEnter(1);
    section(launching, Icon::Play, C::cyan, L"Launching");
    toggleRow("set:host", launching.y + 62, Icon::Gamepad, L"Start the host when I click Launch",
              L"Runs darner's or larp's start script (or darner.exe), or opens Vodka's launcher. Off: start the game yourself.", s.startHost,
              [s, change] {
                  auto n = s;
                  n.startHost = !n.startHost;
                  change(n);
              },
              launching);
    g_.Text(L"LarpCity start script", {launching.x + 54, launching.y + 62 + kRow, 220, 40}, Font::BodyStrong, C::text);
    const int sel = s.larpScript == "series-s.cmd" ? 1 : 0;
    Segmented("set:script", {launching.Right() - 22 - 230, launching.y + 62 + kRow + 2, 230, 38}, {L"Series X", L"Series S"}, sel,
              [s, change](int i) {
                  auto n = s;
                  n.larpScript = i == 1 ? "series-s.cmd" : "series-x.cmd";
                  change(n);
              });
    g_.PopLayer();
    ly += launching.h + gap;

    // Appearance and About: the second column, or further down.
    float rx = twoColumns ? area.x + colW + gap : area.x;
    float ry = twoColumns ? top : ly;
    const Rect look{rx, ry, colW, 64 + kRow + 12};
    PushEnter(2);
    section(look, Icon::Spark, C::orchid, L"Appearance");
    toggleRow("set:motion", look.y + 62, Icon::Layers, L"Reduce motion",
              L"Stills the background, page and card animations. Windows' own setting is followed too.", s.reduceMotion,
              [s, change] {
                  auto n = s;
                  n.reduceMotion = !n.reduceMotion;
                  change(n);
              },
              look);
    g_.PopLayer();
    ry += look.h + gap;

    const Rect about{rx, ry, colW, std::max(250.0f, twoColumns ? std::min(300.0f, area.Bottom() - ry) : 290.0f)};
    PushEnter(3);
    section(about, Icon::Info, C::lilac, L"About");
    float ay = about.y + 64;
    auto fact = [&](const std::wstring& label, const std::wstring& value) {
        g_.Text(label, {about.x + 22, ay, 120, 22}, Font::Small, C::muted);
        g_.Text(value, {about.x + 140, ay, about.w - 162, 22}, Font::SmallStrong, C::text2);
        ay += 26;
    };
    fact(L"Version", L"ViceX Launcher " + Widen(launcherVersion_));
    if (!installInfo_.empty()) fact(L"Installed as", installInfo_);
    fact(L"Settings", L"%LOCALAPPDATA%\\ViceX, on this PC only");
    fact(L"Editions in", L"%USERPROFILE%\\vicex-darner, -larp, -vodka");
    fact(L"Updates from", L"git.gtahub.st, checked with SHA-256");
    ay += 8;
    g_.Text(L"ViceX is a fan-made trainer for story mode. It isn't made by or affiliated with Rockstar Games, darner, larp or Vodka.",
            {about.x + 22, ay, about.w - 44, std::max(20.0f, about.Bottom() - ay - 14)}, Font::Small, C::faint, Align::Left, true,
            false);
    g_.PopLayer();
}

void LauncherUi::DrawSupport(Rect area) {
    const float gap = 20;
    const float w = (area.w - gap) / 2;
    const float h = std::clamp((area.h - gap - 116) / 2, 160.0f, 200.0f);
    struct Card {
        Icon icon;
        Color color;
        std::wstring title, text;
    };
    auto card = [&](Rect r, const Card& c) {
        Panel(r, 20, c.color);
        IconChip(r.x + 40, r.y + 40, 40, c.icon, c.color);
        g_.Text(c.title, {r.x + 72, r.y + 26, r.w - 92, 28}, Font::Title, C::text);
        g_.Text(c.text, {r.x + 24, r.y + 72, r.w - 48, r.h - 130}, Font::Small, C::text2, Align::Left, true, false);
    };
    const Rect a{area.x, area.y, w, h};
    const Rect b{area.x + w + gap, area.y, w, h};
    const Rect c{area.x, area.y + h + gap, w, h};
    const Rect d{area.x + w + gap, area.y + h + gap, w, h};
    PushEnter(0);
    card(a, {Icon::Support, C::orchid, L"Community on Fluxer", L"Ask questions, report bugs and suggest features in the ViceX community."});
    Button("sup:fluxer", {a.x + 24, a.Bottom() - 62, 156, 40}, L"Open Fluxer", Icon::External, Style::Primary, [this] {
        if (host_.openUrl) host_.openUrl("https://fluxer.gg/h3nLqh5s");
    }, true, false, Mix(C::violet, C::orchid, 0.5f));
    g_.PopLayer();
    PushEnter(1);
    card(b, {Icon::Cloud, C::lilac, L"GTA Hub", L"Every release, its notes, its checksums and the source code."});
    float bx = b.x + 24;
    for (const launcher::Product* p : launcher::Editions()) {
        const std::string url = launcher::ReleasesSiteBase() + "/" + p->repoOwner + "/" + p->repoName + "/releases";
        Button("sup:repo:" + p->key, {bx, b.Bottom() - 62, 148, 40}, Widen(p->shortName) + L" releases", Icon::External,
               Style::Secondary, [this, url] {
                   if (host_.openUrl) host_.openUrl(url);
               });
        bx += 158;
    }
    g_.PopLayer();
    PushEnter(2);
    card(c, {Icon::Notes, C::cyan, L"Logs", L"vicex.log, in each edition's folder, says what ViceX did in the game. Attach it to a bug report."});
    float cx = c.x + 24;
    for (const EditionView& e : view_->editions) {
        const auto folder = e.install.home / "vicex";
        Button("sup:log:" + e.product->key, {cx, c.Bottom() - 62, 132, 40}, Widen(e.product->shortName) + L" logs", Icon::Folder,
               Style::Secondary, [this, folder] {
                   if (host_.openFolder) host_.openFolder(folder);
               },
               e.install.present);
        cx += 142;
    }
    g_.PopLayer();
    PushEnter(3);
    card(d, {Icon::Copy, C::gold, L"Diagnostics", L"Copies versions, folders (your user folder hidden), hosts and the end of each vicex.log, to paste in a report."});
    Button("sup:diag", {d.x + 24, d.Bottom() - 62, 176, 40}, L"Copy diagnostics", Icon::Copy, Style::Secondary, [this] {
        if (host_.copyText && host_.copyText(Diagnostics(*view_))) {
            toasts_.push_back({{0, now_, Notice::Kind::Success, "Copied", "Diagnostics are on the clipboard."}, t_, 3.0, false, 0});
        }
    });
    g_.PopLayer();
    const float ny = area.y + 2 * h + 2 * gap;
    if (ny + 60 < area.Bottom() + 10) {
        PushEnter(4);
        const Rect note{area.x, ny, area.w, std::min(100.0f, area.Bottom() - ny)};
        g_.FillRoundLinear(note, 16, note.x, note.y, note.Right(), note.y, {{0.0f, C::green.WithAlpha(0.07f)}, {1.0f, C::white.WithAlpha(0.02f)}});
        g_.StrokeRound(note, 16, C::white.WithAlpha(0.07f));
        IconChip(note.x + 32, note.y + 32, 32, Icon::Shield, C::green);
        g_.Text(L"Some antivirus programs flag tools that load a DLL into a game. ViceX's source is public on GTA Hub and every "
                L"download is checked against its release's SHA-256 sums. ViceX is a fan-made trainer for story mode only; it isn't "
                L"made by or affiliated with Rockstar Games, darner, larp or Vodka.",
                {note.x + 62, note.y + 14, note.w - 82, note.h - 20}, Font::Small, C::text2, Align::Left, true, false);
        g_.PopLayer();
    }
}

// ---------- Overlays ----------

void LauncherUi::DrawNotifications() {
    const float d = Motion(0.24f);
    const float q = d <= 0.0f ? 1.0f : EaseOutQuint(static_cast<float>((t_ - notificationsAt_) / d));
    const float p = notificationsOpen_ ? q : 1.0f - q;
    if (d > 0 && t_ - notificationsAt_ < d) animating_ = true;
    if (p <= 0.001f) return;
    const float w = 392;
    const std::size_t n = view_->notices.size();
    const float h = std::min(g_.Height() - bell_.Bottom() - 30,
                             78.0f + std::max<float>(1.0f, static_cast<float>(std::min<std::size_t>(n, 6))) * 74.0f);
    const Rect r{bell_.Right() - w, bell_.Bottom() + 12, w, h};
    if (notificationsOpen_) AddHit("notif:backdrop", {0, 0, g_.Width(), g_.Height()}, [this] { ShowNotifications(false); }, true);
    g_.PushLayer(p, 0, (1 - p) * -10.0f, 0.97f + 0.03f * p, r.Right() - 20, r.y);
    g_.Shadow(r, 20, 30, C::black.WithAlpha(0.55f), 14);
    g_.FrostedGlass(r, 20, 22);
    g_.FillRoundLinear(r, 20, r.x, r.y, r.x, r.Bottom(), {{0.0f, Hex(0x1A1F48, 0.80f)}, {1.0f, Hex(0x0F1230, 0.88f)}});
    g_.FillRoundRadial(r, 20, r.Right(), r.y, r.w * 0.8f, r.h * 0.6f, {{0.0f, C::violet.WithAlpha(0.14f)}, {1.0f, C::violet.WithAlpha(0.0f)}});
    g_.StrokeRoundLinear(r, 20, r.x, r.y, r.x, r.Bottom(), {{0.0f, C::white.WithAlpha(0.18f)}, {1.0f, C::white.WithAlpha(0.05f)}});
    g_.Text(L"Notifications", {r.x + 22, r.y + 16, 220, 28}, Font::Title, C::text);
    if (n > 0) {
        const std::wstring count = std::to_wstring(n);
        const float cw = g_.TextWidth(count, Font::Tiny) + 14;
        const Rect chip{r.x + 22 + g_.TextWidth(L"Notifications", Font::Title) + 10, r.y + 21, cw, 19};
        g_.FillRound(chip, 6, C::violet.WithAlpha(0.25f));
        g_.Text(count, chip, Font::Tiny, C::lilac, Align::Center);
    }
    if (notificationsOpen_) AddHit("notif:panel", r, [] {});
    float y = r.y + 58;
    if (n == 0) {
        g_.Text(L"Nothing new. Updates and results show up here.", {r.x + 22, y, w - 44, 40}, Font::Small, C::muted);
    }
    g_.PushClip({r.x, r.y + 54, r.w, r.h - 58});
    int index = 0;
    for (const Notice& notice : view_->notices) {
        if (y > r.Bottom()) break;
        Icon icon = Icon::Info;
        Color c = C::lilac;
        if (notice.kind == Notice::Kind::Success) { icon = Icon::Check; c = C::green; }
        if (notice.kind == Notice::Kind::Warning) { icon = Icon::Alert; c = C::gold; }
        if (notice.kind == Notice::Kind::Error) { icon = Icon::Alert; c = C::red; }
        // Entries arrive one after another as the panel opens.
        const float e = Reduced() ? 1.0f : EaseOutQuint(static_cast<float>((t_ - notificationsAt_ - 0.04 * index) / 0.4));
        if (e < 1.0f && notificationsOpen_) animating_ = true;
        g_.PushLayer(notificationsOpen_ ? e : 1.0f, notificationsOpen_ ? (1 - e) * 14.0f : 0.0f, 0);
        const Rect row{r.x + 10, y - 4, r.w - 20, 68};
        g_.FillRound(row, 14, C::white.WithAlpha(0.03f));
        IconChip(r.x + 38, y + 18, 32, icon, c, true);
        g_.Text(Widen(notice.title), {r.x + 64, y + 2, w - 150, 20}, Font::SmallStrong, C::text);
        g_.Text(Ago(notice.at), {r.Right() - 104, y + 2, 84, 20}, Font::Small, C::faint, Align::Right);
        g_.Text(Widen(notice.text), {r.x + 64, y + 22, w - 86, 38}, Font::Small, C::text2, Align::Left, true, false);
        g_.PopLayer();
        y += 74;
        ++index;
    }
    g_.PopClip();
    g_.PopLayer();
}

constexpr const wchar_t* kWelcomeNote = L"Nothing is downloaded or changed until you click Install or Update.";

void LauncherUi::DrawWelcome(Rect r, float p) {
    const float pad = 34;
    // The mark, lit.
    const float mx = r.Cx();
    const float my = r.y + 78;
    const float t = Reduced() ? 0.0f : static_cast<float>(t_);
    g_.Glow(mx, my, 150, 110, C::violet.WithAlpha(0.35f + 0.05f * std::sin(t * 1.2f)));
    for (int i = 0; i < 3; ++i) {
        const float rad = 46.0f + 18.0f * static_cast<float>(i) + 3.0f * std::sin(t * 0.9f + static_cast<float>(i));
        g_.StrokeEllipse(mx, my, rad, rad, C::violetHi.WithAlpha(0.16f - 0.04f * static_cast<float>(i)), 1.2f);
    }
    g_.Mark(mx, my, 54, Hex(0xD2CEFF), C::violet, C::white);
    g_.Text(L"Welcome to ViceX", {r.x + pad, r.y + 128, r.w - 2 * pad, 40}, Font::PageTitle, C::white, Align::Center);
    g_.Text(L"One launcher for every ViceX edition. Here's what it found on this PC.", {r.x + pad, r.y + 168, r.w - 2 * pad, 22},
            Font::Body, C::text2, Align::Center);

    float y = r.y + 210;
    int i = 0;
    auto step = [&](Icon icon, Color c, const std::wstring& title, const std::wstring& text) {
        const float e = Reduced() ? 1.0f : EaseOutQuint(static_cast<float>((t_ - modalAt_ - 0.18 - 0.07 * i) / 0.5));
        if (e < 1.0f) animating_ = true;
        g_.PushLayer(e * p, 0, (1 - e) * 12.0f);
        const Rect row{r.x + pad, y, r.w - 2 * pad, 58};
        g_.FillRoundLinear(row, 14, row.x, row.y, row.Right(), row.y, {{0.0f, c.WithAlpha(0.09f)}, {1.0f, C::white.WithAlpha(0.02f)}});
        g_.StrokeRound(row, 14, C::white.WithAlpha(0.07f));
        IconChip(row.x + 30, row.Cy(), 34, icon, c, true);
        g_.Text(title, {row.x + 58, row.y + 9, row.w - 70, 20}, Font::BodyStrong, C::text);
        g_.Text(text, {row.x + 58, row.y + 29, row.w - 70, 20}, Font::Small, C::muted);
        g_.PopLayer();
        y += 66;
        ++i;
    };
    for (const EditionView& e : view_->editions) {
        const std::wstring host = Widen(e.product->host.name);
        if (e.host.found) {
            step(Icon::Check, C::green, host + L" found" + (e.host.version.empty() ? L"" : L" · " + Widen(e.host.version)),
                 Widen(e.host.folder.u8string()));
        } else {
            step(Icon::Info, C::faint, host + L" not found",
                 L"Fine if you don't play with " + host + L"; you can set its folder later.");
        }
    }
    int installed = 0;
    for (const EditionView& e : view_->editions) installed += e.install.present ? 1 : 0;
    step(Icon::Download, C::violetHi, installed > 0 ? L"Your ViceX is here" : L"Install ViceX from a card",
         installed > 0 ? L"Installed editions were found and kept, settings included."
                       : L"Each edition installs from GTA Hub with one click, checked with SHA-256.");
}

void LauncherUi::DrawModal() {
    static ModalKind lastKind = ModalKind::None;
    const bool open = modal_.kind != ModalKind::None;
    const float d = Motion(0.3f);
    const float raw = d <= 0.0f ? 1.0f : Clamp01(static_cast<float>((t_ - modalAt_) / d));
    const float q = EaseOutQuint(raw);
    const float p = open ? q : 1.0f - q;
    if (d > 0 && t_ - modalAt_ < d) animating_ = true;
    if (open) lastKind = modal_.kind;
    if (p <= 0.001f) return;
    const ModalKind kind = open ? modal_.kind : lastKind;

    g_.FillRect({0, 0, g_.Width(), g_.Height()}, Hex(0x02030A, 0.62f * p));
    if (open) {
        AddHit("modal:backdrop", {0, 0, g_.Width(), g_.Height()}, [this] {
            if (modal_.kind != ModalKind::Welcome) CloseModal();
        }, true);
    }

    const bool small = kind == ModalKind::Restore || kind == ModalKind::CloseWhileBusy;
    const bool welcome = kind == ModalKind::Welcome;
    const float w = std::min(welcome ? 560.0f : 620.0f, g_.Width() - 80);
    const float h = small ? 260.0f : welcome ? std::min(560.0f, g_.Height() - 60) : std::min(580.0f, g_.Height() - 80);
    const Rect r{(g_.Width() - w) / 2, (g_.Height() - h) / 2, w, h};
    const float scale = open ? (Reduced() ? 1.0f : 0.94f + 0.06f * EaseOutBack(raw)) : 0.97f + 0.03f * p;
    g_.PushLayer(p, 0, (1 - p) * 10.0f, scale, r.Cx(), r.Cy());
    g_.Shadow(r, 26, 40, C::black.WithAlpha(0.6f), 18);
    g_.Shadow(r, 26, 50, C::violet.WithAlpha(0.12f), 0);
    g_.FrostedGlass(r, 26, 26);
    g_.FillRoundLinear(r, 26, r.x, r.y, r.x, r.Bottom(), {{0.0f, Hex(0x1B2050, 0.80f)}, {1.0f, Hex(0x0E1131, 0.90f)}});
    g_.FillRoundRadial(r, 26, r.Cx(), r.y - 40, r.w * 0.75f, r.h * 0.55f, {{0.0f, C::violet.WithAlpha(0.22f)}, {1.0f, C::violet.WithAlpha(0.0f)}});
    g_.Grain(r, 0.4f);
    g_.LineGradient(r.x + 30, r.y + 0.8f, r.Right() - 30, r.y + 0.8f,
                    {{0.0f, C::white.WithAlpha(0.0f)}, {0.5f, C::lilac.WithAlpha(0.6f)}, {1.0f, C::white.WithAlpha(0.0f)}});
    g_.StrokeRoundLinear(r, 26, r.x, r.y, r.x, r.Bottom(), {{0.0f, C::white.WithAlpha(0.20f)}, {1.0f, C::white.WithAlpha(0.05f)}});
    if (open) AddHit("modal:panel", r, [] {});
    const float pad = 30;
    if (!welcome) IconButton("modal:x", {r.Right() - pad - 34, r.y + pad - 8, 34, 34}, Icon::X, [this] { CloseModal(); });

    const EditionView* e = Edition(modal_.product);
    const Rect footer{r.x + pad, r.Bottom() - pad - 44, r.w - 2 * pad, 44};
    auto metaLine = [&](const launcher::Offer& o, float y) {
        std::wstring meta = L"Version " + Widen(o.version.ToString());
        if (o.release.prerelease) meta += L" (beta)";
        meta += L"  ·  " + Mb(o.asset.size);
        if (o.release.publishedAt.size() >= 10) meta += L"  ·  " + Widen(o.release.publishedAt.substr(0, 10));
        meta += L"  ·  GTA Hub";
        g_.Text(meta, {r.x + pad, y, r.w - 2 * pad, 20}, Font::Small, C::muted);
    };
    auto infoBox = [&](Rect box, const std::wstring& text) {
        g_.FillRoundLinear(box, 14, box.x, box.y, box.Right(), box.y, {{0.0f, C::green.WithAlpha(0.08f)}, {1.0f, C::white.WithAlpha(0.03f)}});
        g_.StrokeRound(box, 14, C::white.WithAlpha(0.07f));
        g_.DrawIcon(Icon::Shield, box.x + 22, box.y + 24, 17, C::green);
        g_.Text(text, {box.x + 44, box.y + 10, box.w - 58, box.h - 14}, Font::Small, C::text2, Align::Left, true, false);
    };

    if (welcome) {
        DrawWelcome(r, p);
        g_.DrawIcon(Icon::Shield, r.Cx() - g_.TextWidth(kWelcomeNote, Font::Small) / 2 - 12, footer.y - 26, 14, C::green);
        g_.Text(kWelcomeNote, {r.x + pad + 12, footer.y - 38, r.w - 2 * pad, 24}, Font::Small, C::muted, Align::Center);
        Button("modal:welcome", {r.Cx() - 100, footer.y, 200, 44}, L"Get started", Icon::Chevron, Style::Primary, [this] { CloseModal(); },
               open);
    } else if ((kind == ModalKind::Install || kind == ModalKind::Notes) && e != nullptr && e->offer) {
        const launcher::Offer& o = *e->offer;
        const bool update = e->install.present;
        const std::wstring name = Widen(e->product->name);
        const Color accent = AccentOf(*e->product);
        Emblem({r.x + pad, r.y + pad - 2, 46, 46}, accent, 0.6f);
        const std::wstring title = kind == ModalKind::Notes ? name + L" " + Widen(o.version.ToString())
                                                            : (update ? L"Update " : L"Install ") + name + L"?";
        g_.Text(title, {r.x + pad + 62, r.y + pad - 6, r.w - 2 * pad - 110, 34}, Font::CardTitle, C::white);
        g_.PushLayer(1.0f, 62, 0);
        metaLine(o, r.y + pad + 26);
        g_.PopLayer();
        float notesBottom = footer.y - 16;
        if (kind == ModalKind::Install) {
            const Rect info{r.x + pad, footer.y - 16 - 80, r.w - 2 * pad, 72};
            infoBox(info, L"ViceX downloads " + Widen(o.asset.name) + L" from git.gtahub.st, checks it against the release's "
                          L"SHA-256 sums, then installs it next to the current files. Your settings stay, and the version you have "
                          L"now is kept so you can go back.");
            notesBottom = info.y - 14;
        }
        const Rect notes{r.x + pad, r.y + pad + 66, r.w - 2 * pad + 6, notesBottom - (r.y + pad + 66)};
        if (notes.h > 40) {
            const std::wstring text = Widen(launcher::NotesToText(o.release.body, 6000));
            ScrollText("modal:notes", notes, text.empty() ? L"This release has no notes." : text, Font::Small, C::text2);
        }
        const ProductId id = modal_.product;
        const bool can = e->state == CardState::UpdateAvailable || e->state == CardState::NotInstalled ||
                         (e->state == CardState::Error && e->offer);
        if (kind == ModalKind::Install || can) {
            const std::wstring go = update ? L"Update to " + Widen(o.version.ToString()) : L"Install " + Widen(o.version.ToString());
            Button("modal:go", {footer.Right() - 196, footer.y, 196, 44}, go, Icon::Download, update ? Style::Gold : Style::Primary,
                   [this, id] {
                       CloseModal();
                       if (cmd_.install) cmd_.install(id);
                   },
                   can && open, false, Mix(C::violet, accent, 0.45f));
            Button("modal:no", {footer.Right() - 196 - 12 - 124, footer.y, 124, 44}, L"Not now", Icon::X, Style::Secondary,
                   [this] { CloseModal(); });
        } else {
            Button("modal:close", {footer.Right() - 124, footer.y, 124, 44}, L"Close", Icon::Check, Style::Secondary,
                   [this] { CloseModal(); });
        }
        if (!o.release.pageUrl.empty()) {
            const std::string url = o.release.pageUrl;
            Link("modal:page", footer.x, footer.y + 12, L"View on GTA Hub", [this, url] {
                if (host_.openUrl) host_.openUrl(url);
            });
        }
    } else if (kind == ModalKind::LauncherUpdate && view_->launcherOffer) {
        const launcher::Offer& o = *view_->launcherOffer;
        Emblem({r.x + pad, r.y + pad - 2, 46, 46}, C::gold, 0.6f);
        g_.Text(L"Update the launcher to " + Widen(o.version.ToString()) + L"?", {r.x + pad + 62, r.y + pad - 6, r.w - 2 * pad - 110, 34},
                Font::CardTitle, C::white);
        g_.PushLayer(1.0f, 62, 0);
        metaLine(o, r.y + pad + 26);
        g_.PopLayer();
        const Rect info{r.x + pad, footer.y - 16 - 80, r.w - 2 * pad, 72};
        infoBox(info, L"The new launcher is downloaded, checked, and started in place of this one. If it doesn't start, this "
                      L"version is put back by itself. Your settings and installed editions aren't touched.");
        const Rect notes{r.x + pad, r.y + pad + 66, r.w - 2 * pad + 6, info.y - 14 - (r.y + pad + 66)};
        if (notes.h > 40) {
            const std::wstring text = Widen(launcher::NotesToText(o.release.body, 6000));
            ScrollText("modal:lnotes", notes, text.empty() ? L"This release has no notes." : text, Font::Small, C::text2);
        }
        const LauncherUpdateState s = view_->launcherState;
        if (s == LauncherUpdateState::Downloading) {
            const float f = view_->launcherTotal ? static_cast<float>(view_->launcherDone) / static_cast<float>(view_->launcherTotal) : 0;
            g_.Text(L"Downloading " + Mb(view_->launcherDone) + L" of " + Mb(view_->launcherTotal),
                    {footer.x, footer.y - 2, footer.w - 150, 20}, Font::Small, C::text2);
            Progress({footer.x, footer.y + 26, footer.w - 160, 7}, Animate("modal:lprog", f, 0.2f), C::gold, false);
            Button("modal:lcancel", {footer.Right() - 134, footer.y, 134, 44}, L"Cancel", Icon::X, Style::Secondary, [this] {
                if (cmd_.cancel) cmd_.cancel(ProductId::Launcher);
            });
        } else if (s == LauncherUpdateState::Restarting) {
            Spinner(footer.x + 10, footer.y + 22, 8, C::lilac);
            g_.Text(L"Starting the new launcher…", {footer.x + 30, footer.y, footer.w - 30, 44}, Font::Body, C::text2);
        } else {
            if (s == LauncherUpdateState::Failed && !view_->launcherError.empty()) {
                g_.Text(Widen(view_->launcherError), {footer.x, footer.y - 2, footer.w - 350, 48}, Font::Small,
                        Mix(C::red, C::white, 0.4f), Align::Left, true, false);
            }
            Button("modal:lgo", {footer.Right() - 206, footer.y, 206, 44}, L"Update and restart", Icon::Refresh, Style::Gold,
                   [this] {
                       if (cmd_.updateLauncher) cmd_.updateLauncher();
                   },
                   open);
            Button("modal:lno", {footer.Right() - 206 - 12 - 124, footer.y, 124, 44}, L"Not now", Icon::X, Style::Secondary,
                   [this] { CloseModal(); });
        }
    } else if (kind == ModalKind::Restore && e != nullptr) {
        IconChip(r.x + pad + 22, r.y + pad + 16, 44, Icon::Undo, C::cyan);
        g_.Text(L"Go back to the previous version?", {r.x + pad + 62, r.y + pad - 2, r.w - 2 * pad - 110, 34}, Font::CardTitle, C::white);
        g_.Text(Widen(e->product->name) + L" goes back to the version installed before the last update. The current files are "
                                          L"kept aside in a folder ending in .rolledback, and your latest settings are carried over.",
                {r.x + pad, r.y + pad + 54, r.w - 2 * pad, 90}, Font::Body, C::text2, Align::Left, true, false);
        const ProductId id = modal_.product;
        Button("modal:restore", {footer.Right() - 154, footer.y, 154, 44}, L"Restore", Icon::Undo, Style::Primary, [this, id] {
            CloseModal();
            if (cmd_.restore) cmd_.restore(id);
        });
        Button("modal:rno", {footer.Right() - 154 - 12 - 124, footer.y, 124, 44}, L"Cancel", Icon::X, Style::Secondary,
               [this] { CloseModal(); });
    } else if (kind == ModalKind::CloseWhileBusy) {
        IconChip(r.x + pad + 22, r.y + pad + 16, 44, Icon::Alert, C::gold);
        g_.Text(L"A download is running", {r.x + pad + 62, r.y + pad - 2, r.w - 2 * pad - 110, 34}, Font::CardTitle, C::white);
        g_.Text(L"Closing the launcher cancels it. What's installed now stays as it is.", {r.x + pad, r.y + pad + 54, r.w - 2 * pad, 60},
                Font::Body, C::text2, Align::Left, true, false);
        Button("modal:quit", {footer.Right() - 196, footer.y, 196, 44}, L"Cancel and close", Icon::Power, Style::Danger, [this] {
            CloseModal();
            if (cmd_.cancel) {
                for (const launcher::Product& p : launcher::Products()) cmd_.cancel(p.id);
            }
            if (host_.close) host_.close();
        });
        Button("modal:keep", {footer.Right() - 196 - 12 - 134, footer.y, 134, 44}, L"Keep open", Icon::Check, Style::Secondary,
               [this] { CloseModal(); });
    }
    g_.PopLayer();
}

void LauncherUi::DrawToasts() {
    const float w = std::min(380.0f, g_.Width() - kSidebar - 40);
    float bottom = g_.Height() - 24;
    for (auto it = toasts_.begin(); it != toasts_.end();) {
        Toast& toast = *it;
        if (!toast.closing && t_ >= toast.shown + toast.life) {
            toast.closing = true;
            toast.closedAt = t_;
        }
        const float din = Motion(0.42f);
        const float dout = Motion(0.22f);
        const float pin = din <= 0 ? 1.0f : EaseOutBack(static_cast<float>((t_ - toast.shown) / din));
        const float fin = din <= 0 ? 1.0f : Clamp01(static_cast<float>((t_ - toast.shown) / (din * 0.6f)));
        const float pout = !toast.closing ? 0.0f : (dout <= 0 ? 1.0f : Clamp01(static_cast<float>((t_ - toast.closedAt) / dout)));
        if (toast.closing && pout >= 1.0f) {
            it = toasts_.erase(it);
            animating_ = true;
            continue;
        }
        if (fin < 1.0f || pin < 1.0f || toast.closing) animating_ = true;
        const std::wstring text = Widen(toast.notice.text);
        const float th = std::min(60.0f, g_.TextHeight(text, Font::Small, w - 86));
        const float h = 22 + 22 + th + 18;
        const Rect r{g_.Width() - 24 - w, bottom - h, w, h};
        Icon icon = Icon::Info;
        Color c = C::lilac;
        if (toast.notice.kind == Notice::Kind::Success) { icon = Icon::Check; c = C::green; }
        if (toast.notice.kind == Notice::Kind::Warning) { icon = Icon::Alert; c = C::gold; }
        if (toast.notice.kind == Notice::Kind::Error) { icon = Icon::Alert; c = C::red; }
        g_.PushLayer(fin * (1.0f - pout), (1.0f - pin) * 40.0f + pout * 30.0f, 0);
        g_.Shadow(r, 16, 24, C::black.WithAlpha(0.5f), 10);
        g_.Shadow(r, 16, 22, c.WithAlpha(0.12f), 0);
        g_.FillRoundLinear(r, 16, r.x, r.y, r.x, r.Bottom(), {{0.0f, Hex(0x1C2150, 0.96f)}, {1.0f, Hex(0x11143A, 0.97f)}});
        g_.FillRoundRadial(r, 16, r.x, r.Cy(), r.w * 0.5f, r.h, {{0.0f, c.WithAlpha(0.14f)}, {1.0f, c.WithAlpha(0.0f)}});
        g_.StrokeRoundLinear(r, 16, r.x, r.y, r.Right(), r.y, {{0.0f, c.WithAlpha(0.5f)}, {1.0f, C::white.WithAlpha(0.06f)}});
        IconChip(r.x + 32, r.y + 32, 32, icon, c, true);
        g_.Text(Widen(toast.notice.title), {r.x + 60, r.y + 16, w - 104, 22}, Font::SmallStrong, C::text);
        g_.Text(text, {r.x + 60, r.y + 38, w - 86, th + 4}, Font::Small, C::text2, Align::Left, true, false);
        // How long it stays, as a line that shrinks.
        if (!Reduced() && !toast.closing) {
            const float left = Clamp01(1.0f - static_cast<float>((t_ - toast.shown) / toast.life));
            g_.LineGradient(r.x + 16, r.Bottom() - 1.5f, r.x + 16 + (r.w - 32) * left, r.Bottom() - 1.5f,
                            {{0.0f, c.WithAlpha(0.15f)}, {1.0f, c.WithAlpha(0.7f)}}, 2.0f);
            busy_ = true;
        }
        const std::string id = "toast:" + std::to_string(toast.notice.id) + ":" + std::to_string(static_cast<long long>(toast.shown * 1000));
        const float hv = HoverOf(id);
        g_.DrawIcon(Icon::X, r.Right() - 24, r.y + 26, 13, Mix(C::faint, C::text, hv));
        g_.PopLayer();
        Toast* self = &toast;
        AddHit(id, {r.Right() - 40, r.y + 10, 32, 32}, [this, self] {
            for (Toast& tt : toasts_) {
                if (&tt == self && !tt.closing) {
                    tt.closing = true;
                    tt.closedAt = t_;
                }
            }
        });
        bottom = r.y - 12;
        ++it;
    }
}

// ---------- Input ----------

void LauncherUi::MouseMove(float x, float y) {
    mouseX_ = x;
    mouseY_ = y;
    std::string top;
    for (auto it = hits_.rbegin(); it != hits_.rend(); ++it) {
        if (it->rect.Contains(x, y)) {
            if (!it->backdrop) top = it->id;
            break;
        }
    }
    hovered_ = top;
    // Hover, and the cards' lift, follow the pointer: draw again.
    if (host_.requestFrame) host_.requestFrame();
}

void LauncherUi::MouseLeave() {
    mouseX_ = mouseY_ = -1;
    hovered_.clear();
    pressed_.clear();
    if (host_.requestFrame) host_.requestFrame();
}

void LauncherUi::MouseDown(float x, float y) {
    MouseMove(x, y);
    pressed_.clear();
    for (auto it = hits_.rbegin(); it != hits_.rend(); ++it) {
        if (it->rect.Contains(x, y)) {
            pressed_ = it->id;
            break;
        }
    }
    if (host_.requestFrame) host_.requestFrame();
}

void LauncherUi::MouseUp(float x, float y) {
    std::function<void()> action;
    for (auto it = hits_.rbegin(); it != hits_.rend(); ++it) {
        if (it->rect.Contains(x, y)) {
            if (it->id == pressed_) action = it->action;
            break;
        }
    }
    pressed_.clear();
    if (action) action();
    if (host_.requestFrame) host_.requestFrame();
}

void LauncherUi::Wheel(float x, float y, float delta) {
    for (auto it = wheels_.rbegin(); it != wheels_.rend(); ++it) {
        if (it->rect.Contains(x, y)) {
            float& s = scroll_[it->id];
            s = std::clamp(s - delta * 60.0f, 0.0f, it->max);
            if (host_.requestFrame) host_.requestFrame();
            return;
        }
    }
}

void LauncherUi::Key(unsigned vk, bool ctrl) {
    if (vk == VK_ESCAPE) {
        if (modal_.kind != ModalKind::None) CloseModal();
        else if (notificationsOpen_) ShowNotifications(false);
    } else if (vk == VK_RETURN && modal_.kind == ModalKind::Welcome) {
        CloseModal();
    } else if (vk == VK_F5 || (ctrl && vk == 'R')) {
        if (cmd_.checkForUpdates && modal_.kind == ModalKind::None) cmd_.checkForUpdates();
    } else if (ctrl && vk >= '1' && vk <= '6' && modal_.kind == ModalKind::None) {
        GoTo(static_cast<Page>(vk - '1'));  // in the sidebar's order: Home, Darner, LARP, VODKA, Settings, Support
    }
    if (host_.requestFrame) host_.requestFrame();
}

void LauncherUi::AddToasts(const std::vector<Notice>& toasts, double t) {
    for (const Notice& n : toasts) {
        Toast toast;
        toast.notice = n;
        toast.shown = t;
        toast.life = n.kind == Notice::Kind::Error ? 9.0 : n.kind == Notice::Kind::Warning ? 7.0 : 5.0;
        toasts_.push_back(toast);
    }
    while (toasts_.size() > 4) toasts_.erase(toasts_.begin());
    if (!toasts.empty() && host_.requestFrame) host_.requestFrame();
}

bool LauncherUi::RequestClose(const launcher::LauncherView& view) {
    bool busy = view.launcherState == LauncherUpdateState::Downloading;
    for (const EditionView& e : view.editions) {
        if (Busy(e.state)) busy = true;
    }
    if (!busy) return true;
    OpenModal(ModalKind::CloseWhileBusy, ProductId::Darner);
    return false;
}

bool LauncherUi::IsCaption(float x, float y) const {
    if (y >= kHeader - 6 && !(x < kSidebar && y < 104)) return false;
    for (auto it = hits_.rbegin(); it != hits_.rend(); ++it) {
        if (it->rect.Contains(x, y)) return it->backdrop;
    }
    return true;
}

// ---------- State ----------

void LauncherUi::GoTo(Page page) {
    if (page == page_) return;
    previousPage_ = page_;
    page_ = page;
    pageChangedAt_ = t_;
    notificationsOpen_ = false;
    if (host_.requestFrame) host_.requestFrame();
}

void LauncherUi::ShowPage(Page page) {
    page_ = page;
    pageChangedAt_ = -10;
}

void LauncherUi::ShowNotifications(bool open) {
    if (open == notificationsOpen_) return;
    notificationsOpen_ = open;
    notificationsAt_ = t_;
    if (open && cmd_.markNoticesRead) cmd_.markNoticesRead();
    if (host_.requestFrame) host_.requestFrame();
}

void LauncherUi::OpenModal(ModalKind kind, ProductId id) {
    modal_.kind = kind;
    modal_.product = id;
    modalAt_ = t_;
    notificationsOpen_ = false;
    scroll_["modal:notes"] = 0;
    scroll_["modal:lnotes"] = 0;
    if (host_.requestFrame) host_.requestFrame();
}

void LauncherUi::CloseModal() {
    if (modal_.kind == ModalKind::None) return;
    if (modal_.kind == ModalKind::Welcome && cmd_.closeWelcome) cmd_.closeWelcome();
    modal_.kind = ModalKind::None;
    modalAt_ = t_;
    if (host_.requestFrame) host_.requestFrame();
}

void LauncherUi::ShowInstallDialog(ProductId id) { OpenModal(ModalKind::Install, id); }
void LauncherUi::ShowLauncherDialog() { OpenModal(ModalKind::LauncherUpdate, ProductId::Launcher); }
void LauncherUi::ShowNotesDialog(ProductId id) { OpenModal(ModalKind::Notes, id); }
void LauncherUi::ShowWelcome() {
    welcomeShown_ = true;
    OpenModal(ModalKind::Welcome, ProductId::Darner);
}
void LauncherUi::ShowCheckResult() {
    checkResult_ = (view_ != nullptr && (view_->offline || !view_->checkError.empty())) ? 3 : (view_ != nullptr && UpdateCount() > 0) ? 2 : 1;
    // --render-screens draws the next frame 2 s later: there, the check ended 1 s ago.
    checkEndedAt_ = t_ + 1.0;
}

const EditionView* LauncherUi::Edition(ProductId id) const {
    if (view_ == nullptr) return nullptr;
    for (const EditionView& e : view_->editions) {
        if (e.id == id) return &e;
    }
    return nullptr;
}

std::wstring LauncherUi::StateText(CardState s) {
    switch (s) {
        case CardState::Loading: return L"Looking…";
        case CardState::Installed: return L"Installed";
        case CardState::UpToDate: return L"Up to date";
        case CardState::UpdateAvailable: return L"Update available";
        case CardState::NotInstalled: return L"Not installed";
        case CardState::NotPublished: return L"Not on GTA Hub yet";
        case CardState::Downloading: return L"Downloading";
        case CardState::Verifying: return L"Verifying";
        case CardState::Installing: return L"Installing";
        case CardState::Error: return L"Error";
    }
    return L"";
}

Color LauncherUi::StateColor(CardState s) const {
    switch (s) {
        case CardState::UpToDate: return C::green;
        case CardState::Installed: return C::cyan;
        case CardState::UpdateAvailable: return C::gold;
        case CardState::Downloading:
        case CardState::Verifying:
        case CardState::Installing: return C::lilac;
        case CardState::Error: return C::red;
        default: return C::muted;
    }
}

std::wstring LauncherUi::Ago(std::int64_t at) const {
    if (at <= 0) return L"never";
    const std::int64_t d = std::max<std::int64_t>(0, now_ - at);
    if (d < 60) return L"just now";
    if (d < 3600) return std::to_wstring(d / 60) + L" min ago";
    if (d < 86400) return std::to_wstring(d / 3600) + L" h ago";
    if (d < 172800) return L"yesterday";
    return std::to_wstring(d / 86400) + L" days ago";
}

std::wstring LauncherUi::Diagnostics(const launcher::LauncherView& view) const {
    wchar_t profile[MAX_PATH] = {};
    GetEnvironmentVariableW(L"USERPROFILE", profile, MAX_PATH);
    auto hide = [&](std::wstring s) {
        const std::wstring p = profile;
        if (!p.empty()) {
            for (std::size_t at = s.find(p); at != std::wstring::npos; at = s.find(p)) s.replace(at, p.size(), L"%USERPROFILE%");
        }
        return s;
    };
    std::wstring out = L"ViceX Launcher " + Widen(launcherVersion_) + L"\r\n";
    if (!installInfo_.empty()) out += L"Installed as: " + hide(installInfo_) + L"\r\n";
    out += L"GTA Hub: " + std::wstring(view.offline ? L"offline" : view.checkedOnce ? L"reached" : L"not checked") + L"\r\n";
    for (const EditionView& e : view.editions) {
        out += Widen(e.product->name) + L": " + VersionOf(e);
        if (e.install.present) out += L" (" + Widen(e.install.howKnown) + L")";
        out += L"\r\n  folder: " + hide(Widen(e.install.home.u8string())) + L"\r\n";
        out += L"  latest: " + (e.offer ? Widen(e.offer->version.ToString()) : std::wstring(L"-")) + L"\r\n";
        out += L"  host: " + (e.host.found ? Widen(e.host.version.empty() ? "found" : e.host.version) + L" in " +
                                                 hide(Widen(e.host.folder.u8string()))
                                           : std::wstring(L"not found")) +
               L"\r\n";
        if (e.hostLatest) {
            out += L"  host's newest release: " + Widen(e.hostLatest->tag) + (e.hostNewer ? L" (newer than this PC's)" : L"") + L"\r\n";
        }
        if (!e.error.empty()) out += L"  last error: " + Widen(e.error) + L"\r\n";
    }
    // What testers are asked for when the game crashes: the end of each
    // edition's vicex.log (it never holds paths or names; hidden anyway).
    for (const EditionView& e : view.editions) {
        const std::string tail = LogTail(e.install.home / "vicex" / "vicex.log", 40);
        if (tail.empty()) continue;
        out += L"\r\n--- " + Widen(e.product->name) + L": end of vicex.log ---\r\n" + hide(Widen(tail));
    }
    // And the game's last crash as the host recorded it (fault, registers,
    // stack): with vicex.log's last lines, enough to tell ViceX's crashes
    // from the game's and the host's.
    wchar_t local[MAX_PATH] = {};
    GetEnvironmentVariableW(L"LOCALAPPDATA", local, MAX_PATH);
    wchar_t roaming[MAX_PATH] = {};
    GetEnvironmentVariableW(L"APPDATA", roaming, MAX_PATH);
    std::vector<std::filesystem::path> reported;  // larp and VODKA may share %LOCALAPPDATA%\larp
    for (const EditionView& e : view.editions) {
        if (!e.host.found) continue;
        const auto logs = launcher::HostCrashLogs(e.product->host, e.host.folder, local, roaming);
        if (logs.empty()) continue;
        if (std::find(reported.begin(), reported.end(), logs.front()) != reported.end()) continue;
        reported.push_back(logs.front());
        std::ifstream in(logs.front(), std::ios::binary);
        if (!in) continue;
        in.seekg(0, std::ios::end);
        const std::streamoff size = in.tellg();
        const std::streamoff from = size > 65536 ? size - 65536 : 0;
        in.seekg(from);
        std::string text(static_cast<std::size_t>(size - from), '\0');
        in.read(text.data(), static_cast<std::streamsize>(text.size()));
        text.resize(static_cast<std::size_t>(in.gcount()));
        const std::string report = launcher::LastCrashReport(text);
        if (report.empty()) continue;
        std::error_code error;
        const auto written = std::filesystem::last_write_time(logs.front(), error);
        std::wstring when;
        if (!error) {
            const auto now = std::filesystem::file_time_type::clock::now();
            const auto minutes = std::chrono::duration_cast<std::chrono::minutes>(now - written).count();
            when = L" (written " + std::to_wstring(minutes) + L" min ago)";
        }
        out += L"\r\n--- " + Widen(e.product->host.name) + L": last crash in crashes.log" + when + L" ---\r\n" +
               hide(Widen(report));
    }
    return out;
}

}  // namespace vicex::ui
