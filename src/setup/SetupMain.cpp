// ViceX-Setup.exe: installs the ViceX launcher for the current Windows user
// in one click, updates or repairs an earlier install, and uninstalls it
// (as "Uninstall ViceX.exe", from Windows' Apps list). SetupOps does the
// work; this file is its window, drawn with the launcher's own Direct2D
// drawing (launcher/ui/Gfx) so it looks like the launcher.
//
//   ViceX-Setup.exe                     the window
//   ViceX-Setup.exe --quiet             installs without a window (exit code 0 = done)
//      [--no-desktop] [--no-launch]
//   "Uninstall ViceX.exe" --uninstall   the uninstall window
//      [--quiet] [--remove-data]
//   ViceX-Setup.exe --render-screens <folder>   draws each state into PNGs
//
// It never asks for administrator rights (setup.manifest) and needs no
// internet: the launcher it installs is inside it.
#include <windows.h>
#include <objbase.h>
#include <dwmapi.h>
#include <shellapi.h>
#include <windowsx.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <thread>
#include <vector>

#include "launcher/InstallLayout.h"
#include "launcher/ui/Gfx.h"
#include "setup/SetupOps.h"
#include "setup/resource.h"

#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "ole32.lib")

namespace fs = std::filesystem;
using namespace vicex;
using ui::Align;
using ui::Color;
using ui::Font;
using ui::Hex;
using ui::Icon;
using ui::Mix;
using ui::Rect;

namespace {

constexpr wchar_t kWindowClass[] = L"ViceX.Setup";
constexpr UINT kStep = WM_APP + 1;
constexpr UINT kFinished = WM_APP + 2;
constexpr UINT_PTR kAmbientTimer = 1;
constexpr float kW = 680;
constexpr float kH = 500;

namespace C {
const Color bg0 = Hex(0x05060E);
const Color bg1 = Hex(0x0B0E24);
const Color violet = Hex(0x7F77DD);
const Color violetHi = Hex(0x9F97FF);
const Color lilac = Hex(0xC9C4FF);
const Color orchid = Hex(0xC15CE0);
const Color gold = Hex(0xF4C452);
const Color green = Hex(0x3DDC97);
const Color red = Hex(0xFF5A67);
const Color text = Hex(0xECEBFA);
const Color text2 = Hex(0xBDBBD8);
const Color muted = Hex(0x8C8AAE);
const Color faint = Hex(0x5E5C80);
const Color white = Hex(0xFFFFFF);
const Color black = Hex(0x000000);
}  // namespace C

const wchar_t* const kSteps[] = {L"Closing ViceX if it's open", L"Copying and checking ViceX.exe", L"Putting it in place",
                                 L"Creating shortcuts", L"Adding ViceX to Windows' Apps list"};

enum class Phase { Ready, Working, Done, Failed };

float Clamp01(float v) { return std::clamp(v, 0.0f, 1.0f); }
float EaseOut(float t) {
    t = Clamp01(t);
    return 1.0f - std::pow(1.0f - t, 4.0f);
}

std::wstring Widen(const std::string& s) { return std::wstring(s.begin(), s.end()); }  // versions: ASCII

// What the window shows. The window, and --render-screens, fill it in.
struct State {
    bool uninstall = false;
    Phase phase = Phase::Ready;
    std::string newVersion;        // the launcher in this setup
    std::string installedVersion;  // "" when not installed
    bool desktop = true;
    bool launchAfter = true;
    bool removeData = false;
    int step = 0;
    std::wstring error;
    std::wstring folderText = L"%LOCALAPPDATA%\\Programs\\ViceX";
};

class SetupUi {
public:
    SetupUi(ui::Gfx& g, State& s) : g_(g), s_(s) {}

    std::function<void()> onPrimary, onCancel, onMinimize, onClose, onSource;
    bool reduced = false;

    // True while a transition still moves (draw again at once).
    bool Draw(double t) {
        t_ = t;
        moving_ = false;
        hits_.clear();
        if (s_.phase != lastPhase_) {
            lastPhase_ = s_.phase;
            phaseAt_ = t;
        }
        g_.Begin();
        DrawBackground();
        DrawControls();
        DrawHeading();
        DrawBody();
        DrawFooter();
        g_.End();
        return moving_;
    }

    void Move(float x, float y) {
        mx_ = x;
        my_ = y;
        hover_.clear();
        for (auto it = hits_.rbegin(); it != hits_.rend(); ++it) {
            if (it->r.Contains(x, y)) {
                hover_ = it->id;
                break;
            }
        }
    }
    void Leave() {
        mx_ = my_ = -1;
        hover_.clear();
        pressed_.clear();
    }
    void Down(float x, float y) {
        Move(x, y);
        pressed_ = hover_;
    }
    void Up(float x, float y) {
        Move(x, y);
        std::function<void()> action;
        for (auto it = hits_.rbegin(); it != hits_.rend(); ++it) {
            if (it->r.Contains(x, y)) {
                if (it->id == pressed_) action = it->action;
                break;
            }
        }
        pressed_.clear();
        if (action) action();
    }
    bool OverButton() const { return !hover_.empty(); }
    bool IsCaption(float x, float y) const {
        for (const Hit& h : hits_) {
            if (h.r.Contains(x, y)) return false;
        }
        return y < kH;
    }

private:
    struct Hit {
        std::string id;
        Rect r;
        std::function<void()> action;
    };

    float Tween(const std::string& id, float target, float dur) {
        auto& [value, at] = tweens_[id];
        if (reduced || dur <= 0) {
            value = target;
            return value;
        }
        const float step = static_cast<float>(t_ - at) / dur;
        at = t_;
        if (std::abs(value - target) > 0.001f) {
            value += (target - value) * Clamp01(step * 4.0f);
            if (std::abs(value - target) < 0.004f) value = target;
            moving_ = true;
        }
        return value;
    }

    float Hover(const std::string& id) { return Tween("h:" + id, hover_ == id ? 1.0f : 0.0f, 0.16f); }

    float Enter(int i) {
        if (reduced) return 1.0f;
        const float e = EaseOut(static_cast<float>((t_ - phaseAt_ - 0.06 * i) / 0.45));
        if (e < 1.0f) moving_ = true;
        return e;
    }

    void DrawBackground() {
        const float t = reduced ? 0.0f : static_cast<float>(t_);
        g_.Clear(C::bg0);
        g_.FillRoundLinear({0, 0, kW, kH}, 0, 0, 0, 0, kH, {{0.0f, C::bg1}, {1.0f, C::bg0}});
        g_.Glow(140 + 30 * std::sin(t * 0.21f), 60 + 18 * std::cos(t * 0.17f), 420, 300, C::violet.WithAlpha(0.20f));
        g_.Glow(kW - 90 + 24 * std::cos(t * 0.15f), kH - 40, 380, 260, C::orchid.WithAlpha(0.13f));
        g_.Glow(kW * 0.5f, 92, 220, 150, C::violet.WithAlpha(0.18f));
        g_.DotGrid({0, 0, kW, kH}, 22, kW * 0.5f, 120, 420, C::lilac.WithAlpha(0.06f));
        g_.Grain({0, 0, kW, kH}, 0.55f);
        g_.StrokeRound({0.5f, 0.5f, kW - 1, kH - 1}, 0, C::white.WithAlpha(0.06f));
    }

    void DrawControls() {
        auto control = [&](const std::string& id, float x, Icon icon, const std::function<void()>& action, bool danger) {
            const Rect r{x, 0, 46, 34};
            const float h = Hover(id);
            if (h > 0.01f) g_.FillRect(r, (danger ? Hex(0xE81123) : C::white).WithAlpha((danger ? 0.9f : 0.08f) * h));
            g_.DrawIcon(icon, r.Cx(), r.Cy(), 11, Mix(C::text2, C::white, h), 0, 1.2f);
            hits_.push_back({id, r, action});
        };
        if (s_.phase != Phase::Working) control("close", kW - 46, Icon::Close, onClose, true);
        control("min", kW - 92, Icon::Minimize, onMinimize, false);
    }

    void DrawHeading() {
        const float t = reduced ? 0.0f : static_cast<float>(t_);
        const float cx = kW / 2;
        const float cy = 94;
        Color accent = C::violet;
        if (s_.phase == Phase::Done) accent = C::green;
        if (s_.phase == Phase::Failed) accent = C::red;
        const Color glow = Mix(C::violet, accent, Tween("accent", 1.0f, 0.5f));
        g_.Glow(cx, cy, 130, 100, glow.WithAlpha(0.32f + 0.05f * std::sin(t * 1.3f)));
        for (int i = 0; i < 3; ++i) {
            const float rad = 42.0f + 16.0f * static_cast<float>(i) + 2.5f * std::sin(t * 0.9f + static_cast<float>(i));
            g_.StrokeEllipse(cx, cy, rad, rad, Mix(C::violetHi, accent, 0.5f).WithAlpha(0.16f - 0.04f * static_cast<float>(i)), 1.2f);
        }
        if (s_.phase == Phase::Working && !reduced) {
            // A light running around the mark while it works.
            const float a = static_cast<float>(std::fmod(t_ * 140.0, 360.0));
            g_.Arc(cx, cy, 42, a, a + 70, C::lilac.WithAlpha(0.7f), 2.0f);
            moving_ = true;
        }
        g_.Mark(cx, cy, 50, Hex(0xD2CEFF), C::violet, C::white);

        std::wstring title;
        std::wstring sub;
        const std::wstring v = Widen(s_.newVersion);
        const std::wstring iv = Widen(s_.installedVersion);
        if (s_.uninstall) {
            title = s_.phase == Phase::Done ? L"ViceX was removed" : s_.phase == Phase::Failed ? L"ViceX couldn't be removed"
                                                                                               : L"Uninstall ViceX";
            sub = iv.empty() ? L"The ViceX launcher" : L"ViceX Launcher " + iv;
        } else {
            const bool update = !iv.empty();
            if (s_.phase == Phase::Done) title = update ? L"ViceX is up to date" : L"ViceX is installed";
            else if (s_.phase == Phase::Failed) title = L"Something went wrong";
            else if (s_.phase == Phase::Working) title = update ? L"Updating ViceX…" : L"Installing ViceX…";
            else title = !update ? L"Install ViceX" : iv == v ? L"Repair ViceX" : L"Update ViceX";
            sub = update && iv != v ? L"Launcher " + iv + L"  →  " + v : L"Launcher " + v + L" · for darner, larp and Vodka";
        }
        const float e = Enter(0);
        g_.PushLayer(e, 0, (1 - e) * 8.0f);
        g_.TextLinear(title, {40, 140, kW - 80, 42}, Font::PageTitle, 0, 140, 0, 182, {{0.0f, C::white}, {1.0f, C::lilac}},
                      Align::Center);
        g_.Text(sub, {40, 182, kW - 80, 22}, Font::Body, C::text2, Align::Center);
        g_.PopLayer();
    }

    void Toggle(const std::string& id, Rect row, Icon icon, const std::wstring& title, const std::wstring& text, bool on,
                const std::function<void()>& flip) {
        const float h = Hover(id);
        g_.FillRound(row, 12, C::white.WithAlpha(0.03f + 0.03f * h));
        g_.DrawIcon(icon, row.x + 22, row.Cy(), 16, Mix(C::muted, C::lilac, h));
        g_.Text(title, {row.x + 44, row.y + 6, row.w - 120, 20}, Font::BodyStrong, C::text);
        g_.Text(text, {row.x + 44, row.y + 26, row.w - 120, 18}, Font::Small, C::muted);
        const float k = Tween("t:" + id, on ? 1.0f : 0.0f, 0.22f);
        const Rect track{row.Right() - 62, row.Cy() - 12, 44, 24};
        g_.FillRound(track, 12, Mix(Hex(0x262A55), C::violet, k));
        if (k > 0.01f) g_.Shadow(track, 12, 10, C::violet.WithAlpha(0.35f * k), 0);
        g_.StrokeRound(track, 12, C::white.WithAlpha(0.12f));
        const float kx = track.x + 12 + 20 * k;
        g_.FillEllipse(kx, track.Cy(), 8.5f, 8.5f, Mix(C::muted, C::white, k));
        hits_.push_back({id, row, flip});
    }

    void InfoRow(Rect row, Icon icon, Color c, const std::wstring& title, const std::wstring& text) {
        g_.FillRoundLinear(row, 12, row.x, row.y, row.Right(), row.y, {{0.0f, c.WithAlpha(0.09f)}, {1.0f, C::white.WithAlpha(0.02f)}});
        g_.FillEllipse(row.x + 22, row.Cy(), 14, 14, c.WithAlpha(0.16f));
        g_.DrawIcon(icon, row.x + 22, row.Cy(), 14, Mix(c, C::white, 0.3f));
        g_.Text(title, {row.x + 46, row.y + 6, row.w - 56, 20}, Font::BodyStrong, C::text);
        g_.Text(text, {row.x + 46, row.y + 26, row.w - 56, 18}, Font::Small, C::muted);
    }

    void DrawBody() {
        const Rect panel{56, 222, kW - 112, 186};
        const float e = Enter(1);
        g_.PushLayer(e, 0, (1 - e) * 12.0f);
        g_.Shadow(panel, 18, 24, C::black.WithAlpha(0.45f), 10);
        g_.FillRoundLinear(panel, 18, panel.x, panel.y, panel.x, panel.Bottom(), {{0.0f, Hex(0x1A1F48, 0.80f)}, {1.0f, Hex(0x0F1230, 0.86f)}});
        g_.StrokeRoundLinear(panel, 18, panel.x, panel.y, panel.x, panel.Bottom(),
                             {{0.0f, C::white.WithAlpha(0.16f)}, {1.0f, C::white.WithAlpha(0.04f)}});
        const Rect in = panel.Inset(14, 14);
        const float rowH = 48;

        if (s_.phase == Phase::Working) {
            const float rowStep = (in.h - 22) / 5.0f;
            for (int i = 0; i < 5; ++i) {
                const float y = in.y + rowStep * static_cast<float>(i);
                const bool done = i < s_.step;
                const bool now = i == s_.step;
                const float cx = in.x + 16;
                const float cy = y + rowStep / 2;
                if (done) {
                    g_.FillEllipse(cx, cy, 9, 9, C::green.WithAlpha(0.18f));
                    g_.DrawIcon(Icon::Check, cx, cy, 12, C::green);
                } else if (now) {
                    const float a = reduced ? 0.0f : static_cast<float>(std::fmod(t_ * 300.0, 360.0));
                    g_.StrokeEllipse(cx, cy, 8, 8, C::lilac.WithAlpha(0.2f), 2.0f);
                    g_.Arc(cx, cy, 8, a, a + 100, C::lilac, 2.0f);
                    moving_ = true;
                } else {
                    g_.FillEllipse(cx, cy, 3, 3, C::faint);
                }
                g_.Text(kSteps[i], {in.x + 36, y, in.w - 40, rowStep}, now ? Font::BodyStrong : Font::Body,
                        done ? C::text2 : now ? C::text : C::faint);
            }
            const float f = Tween("progress", static_cast<float>(s_.step + 1) / 5.0f, 0.5f);
            const Rect bar{in.x, in.Bottom() - 6, in.w, 6};
            g_.FillRound(bar, 3, C::white.WithAlpha(0.06f));
            const Rect fill{bar.x, bar.y, bar.w * f, bar.h};
            g_.FillRoundLinear(fill, 3, fill.x, 0, fill.Right(), 0, {{0.0f, C::violet}, {1.0f, C::lilac}});
            g_.Glow(fill.Right(), bar.Cy(), 14, 10, C::lilac.WithAlpha(0.6f));
        } else if (s_.phase == Phase::Done) {
            const float pop = reduced ? 1.0f : EaseOut(static_cast<float>((t_ - phaseAt_) / 0.5));
            const float cx = in.x + 40;
            const float cy = in.y + 44;
            g_.Glow(cx, cy, 50 * pop, 50 * pop, C::green.WithAlpha(0.35f));
            g_.FillEllipse(cx, cy, 24 * pop, 24 * pop, C::green.WithAlpha(0.2f));
            g_.StrokeEllipse(cx, cy, 24 * pop, 24 * pop, C::green.WithAlpha(0.6f), 1.5f);
            g_.DrawIcon(Icon::Check, cx, cy, 22 * pop, C::green, 0, 2.2f);
            if (s_.uninstall) {
                g_.Text(L"The launcher, its shortcuts and its Apps entry are gone.", {in.x + 84, in.y + 22, in.w - 90, 22},
                        Font::BodyStrong, C::text);
                g_.Text(s_.removeData ? L"Its settings and download cache were removed too. Your ViceX editions, darner, larp "
                                        L"and Vodka weren't touched."
                                      : L"Your settings, ViceX editions, darner, larp and Vodka weren't touched, so installing again "
                                        L"later picks up where you left off.",
                        {in.x + 84, in.y + 46, in.w - 90, 60}, Font::Small, C::muted, Align::Left, true, false);
            } else {
                g_.Text(s_.desktop ? L"Find ViceX in the Start menu and on your desktop." : L"Find ViceX in the Start menu.",
                        {in.x + 84, in.y + 22, in.w - 90, 22}, Font::BodyStrong, C::text);
                g_.Text(L"It updates itself from GTA Hub when there's a new version, and can be removed from Windows' "
                        L"Apps list like any other app. Your settings and editions were kept.",
                        {in.x + 84, in.y + 46, in.w - 90, 60}, Font::Small, C::muted, Align::Left, true, false);
            }
            InfoRow({in.x, in.Bottom() - rowH, in.w, rowH}, Icon::Folder, C::violetHi, L"Installed in", s_.folderText);
        } else if (s_.phase == Phase::Failed) {
            const float cx = in.x + 40;
            const float cy = in.y + 44;
            g_.Glow(cx, cy, 46, 46, C::red.WithAlpha(0.3f));
            g_.FillEllipse(cx, cy, 24, 24, C::red.WithAlpha(0.18f));
            g_.DrawIcon(Icon::Alert, cx, cy, 22, C::red, 0, 2.0f);
            g_.Text(s_.uninstall ? L"Nothing more was removed." : L"Nothing was broken: the launcher you had still works.",
                    {in.x + 84, in.y + 18, in.w - 90, 22}, Font::BodyStrong, C::text);
            g_.Text(s_.error, {in.x + 84, in.y + 44, in.w - 90, in.h - 50}, Font::Small, Mix(C::red, C::white, 0.55f), Align::Left,
                    true, false);
        } else if (s_.uninstall) {
            g_.Text(L"Removes the ViceX launcher, its shortcuts and its entry in Windows' Apps list. Your installed ViceX editions "
                    L"(vicex-darner, vicex-larp, vicex-vodka), darner, larp and Vodka aren't touched.",
                    {in.x + 6, in.y + 2, in.w - 12, 64}, Font::Small, C::text2, Align::Left, true, false);
            Toggle("data", {in.x, in.Bottom() - rowH - 6, in.w, rowH}, Icon::Layers, L"Also remove the launcher's settings",
                   L"Its settings, history and download cache in %LOCALAPPDATA%\\ViceX", s_.removeData,
                   [this] { s_.removeData = !s_.removeData; });
            InfoRow({in.x, in.y + 50, in.w, 46}, Icon::Folder, C::violetHi, L"Installed in", s_.folderText);
        } else {
            const bool update = !s_.installedVersion.empty();
            InfoRow({in.x, in.y, in.w, rowH}, update ? Icon::Refresh : Icon::Shield, update ? C::gold : C::green,
                    update ? L"Your settings and editions stay as they are" : L"For you only, no administrator rights",
                    update ? L"Only ViceX.exe is replaced, after the new one is checked." : s_.folderText);
            Toggle("desktop", {in.x, in.y + rowH + 8, in.w, rowH}, Icon::Home, L"Desktop shortcut",
                   L"The Start menu gets one either way", s_.desktop, [this] { s_.desktop = !s_.desktop; });
            Toggle("launch", {in.x, in.y + 2 * (rowH + 8), in.w, rowH}, Icon::Play, L"Open ViceX when it's done",
                   L"You can also start it from the Start menu", s_.launchAfter, [this] { s_.launchAfter = !s_.launchAfter; });
        }
        g_.PopLayer();
    }

    enum class Style { Primary, Secondary, Danger };
    void Button(const std::string& id, Rect r, const std::wstring& label, Icon icon, Style style, const std::function<void()>& action) {
        const float h = Hover(id);
        const float p = pressed_ == id && hover_ == id ? 1.0f : 0.0f;
        g_.PushLayer(1.0f, 0, -1.5f * h * (1 - p), 1.0f - 0.03f * p, r.Cx(), r.Cy());
        Color fg = C::white;
        if (style == Style::Primary) {
            g_.Shadow(r, 12, 16, C::violet.WithAlpha(0.32f + 0.25f * h), 6);
            g_.FillRoundLinear(r, 12, r.x, r.y, r.Right(), r.Bottom(),
                               {{0.0f, Mix(C::violetHi, C::white, 0.15f + 0.1f * h)}, {1.0f, Mix(C::violet, Hex(0x2A2470), 0.25f - 0.15f * h)}});
            g_.LineGradient(r.x + 10, r.y + 0.8f, r.Right() - 10, r.y + 0.8f,
                            {{0.0f, C::white.WithAlpha(0.0f)}, {0.5f, C::white.WithAlpha(0.55f)}, {1.0f, C::white.WithAlpha(0.0f)}});
        } else if (style == Style::Danger) {
            g_.Shadow(r, 12, 14, C::red.WithAlpha(0.25f + 0.2f * h), 6);
            g_.FillRoundLinear(r, 12, r.x, r.y, r.Right(), r.Bottom(), {{0.0f, Mix(Hex(0xFF7A85), C::white, 0.1f * h)}, {1.0f, Hex(0xD63A48)}});
        } else {
            g_.FillRound(r, 12, Mix(Hex(0x1C2150), Hex(0x2A3070), h).WithAlpha(0.9f));
            g_.StrokeRound(r, 12, C::white.WithAlpha(0.10f + 0.10f * h));
            fg = C::text;
        }
        const float tw = g_.TextWidth(label, Font::Button);
        const float x = r.Cx() - (tw + 24) / 2;
        g_.DrawIcon(icon, x + 8, r.Cy(), 15, fg);
        g_.Text(label, {x + 24, r.y, tw + 4, r.h}, Font::Button, fg);
        g_.PopLayer();
        hits_.push_back({id, r, action});
    }

    void DrawFooter() {
        const float y = kH - 72;
        const float e = Enter(2);
        g_.PushLayer(e, 0, (1 - e) * 10.0f);
        if (s_.phase != Phase::Working) {
            // Where to check what this is.
            const std::wstring source = L"Source and checksums on GTA Hub";
            const float h = Hover("source");
            g_.DrawIcon(Icon::Shield, 70, y + 22, 14, C::green.WithAlpha(0.8f));
            g_.Text(source, {84, y + 12, 250, 20}, Font::SmallStrong, Mix(C::muted, C::lilac, h));
            g_.Text(L"Not code-signed: SmartScreen may ask", {84, y + 30, 230, 18}, Font::Tiny, C::faint);
            hits_.push_back({"source", {84, y + 12, g_.TextWidth(source, Font::SmallStrong) + 4, 20}, onSource});
        }
        const Rect primary{kW - 56 - 170, y + 2, 170, 44};
        const Rect secondary{primary.x - 12 - 120, y + 2, 120, 44};
        const std::wstring v = Widen(s_.newVersion);
        switch (s_.phase) {
            case Phase::Ready:
                if (s_.uninstall) {
                    Button("go", primary, L"Uninstall", Icon::X, Style::Danger, onPrimary);
                } else {
                    const bool update = !s_.installedVersion.empty();
                    Button("go", primary, !update ? L"Install" : s_.installedVersion == s_.newVersion ? L"Repair" : L"Update",
                           update ? Icon::Refresh : Icon::Download, Style::Primary, onPrimary);
                }
                Button("cancel", secondary, L"Cancel", Icon::X, Style::Secondary, onCancel);
                break;
            case Phase::Working: break;
            case Phase::Done:
                if (!s_.uninstall) {
                    Button("go", primary, L"Open ViceX", Icon::Play, Style::Primary, onPrimary);
                    Button("cancel", secondary, L"Close", Icon::Check, Style::Secondary, onCancel);
                } else {
                    Button("cancel", primary, L"Close", Icon::Check, Style::Primary, onCancel);
                }
                break;
            case Phase::Failed:
                Button("go", primary, L"Try again", Icon::Refresh, Style::Primary, onPrimary);
                Button("cancel", secondary, L"Close", Icon::X, Style::Secondary, onCancel);
                break;
        }
        g_.PopLayer();
    }

    ui::Gfx& g_;
    State& s_;
    double t_ = 0;
    bool moving_ = false;
    Phase lastPhase_ = Phase::Ready;
    double phaseAt_ = 0;
    std::vector<Hit> hits_;
    std::string hover_, pressed_;
    float mx_ = -1, my_ = -1;
    std::map<std::string, std::pair<float, double>> tweens_;
};

// ---------- The window ----------

struct App {
    HWND hwnd = nullptr;
    UINT dpi = 96;
    std::unique_ptr<ui::Gfx> gfx;
    std::unique_ptr<SetupUi> ui;
    State state;
    launcher::InstallLayout layout;
    setup::Payload payload;
    fs::path self;
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    std::thread worker;
    std::atomic<bool> working{false};
    setup::Outcome outcome;
    bool ambient = false;
    bool tracking = false;
};
App app;

double Seconds() { return std::chrono::duration<double>(std::chrono::steady_clock::now() - app.start).count(); }
float Scale() { return static_cast<float>(app.dpi) / 96.0f; }

void LaunchInstalled() {
    ShellExecuteW(nullptr, L"open", app.layout.exe.c_str(), nullptr, app.layout.folder.c_str(), SW_SHOWNORMAL);
}

void StartWork() {
    if (app.working.exchange(true)) return;
    if (app.worker.joinable()) app.worker.join();
    app.state.phase = Phase::Working;
    app.state.step = 0;
    app.state.error.clear();
    const HWND hwnd = app.hwnd;
    const State s = app.state;
    app.worker = std::thread([hwnd, s] {
        const bool com = SUCCEEDED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED));
        const auto started = std::chrono::steady_clock::now();
        setup::Outcome out;
        if (s.uninstall) {
            PostMessageW(hwnd, kStep, 0, 0);
            out = setup::Uninstall(app.layout, s.removeData, app.self);
        } else {
            setup::InstallOptions options;
            options.desktopShortcut = s.desktop;
            out = setup::Install(app.layout, app.payload, app.self, options, [hwnd](int step) {
                PostMessageW(hwnd, kStep, static_cast<WPARAM>(step), 0);
                // Each step is quick; a short pause lets the player see it happen.
                std::this_thread::sleep_for(std::chrono::milliseconds(140));
            });
        }
        // Never less than a moment, so the result doesn't flash by.
        const auto elapsed = std::chrono::steady_clock::now() - started;
        if (elapsed < std::chrono::milliseconds(700)) std::this_thread::sleep_for(std::chrono::milliseconds(700) - elapsed);
        app.outcome = out;
        if (com) CoUninitialize();
        PostMessageW(hwnd, kFinished, 0, 0);
    });
}

void Paint() {
    if (!app.gfx || !app.ui) return;
    const bool moving = app.ui->Draw(Seconds());
    if (app.gfx->Lost()) {
        app.gfx->BindWindow(app.hwnd, app.dpi);
        InvalidateRect(app.hwnd, nullptr, FALSE);
        return;
    }
    if (moving) InvalidateRect(app.hwnd, nullptr, FALSE);
    const bool ambient = !moving && !app.ui->reduced && GetForegroundWindow() == app.hwnd && !IsIconic(app.hwnd);
    if (ambient != app.ambient) {
        app.ambient = ambient;
        if (ambient) {
            SetTimer(app.hwnd, kAmbientTimer, 33, nullptr);
        } else {
            KillTimer(app.hwnd, kAmbientTimer);
        }
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_NCCALCSIZE:
            if (wParam == TRUE) return 0;
            break;
        case WM_NCHITTEST: {
            POINT p{GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam)};
            ScreenToClient(hwnd, &p);
            if (app.ui && app.ui->IsCaption(static_cast<float>(p.x) / Scale(), static_cast<float>(p.y) / Scale())) return HTCAPTION;
            return HTCLIENT;
        }
        case WM_DPICHANGED: {
            app.dpi = HIWORD(wParam);
            const auto* r = reinterpret_cast<const RECT*>(lParam);
            SetWindowPos(hwnd, nullptr, r->left, r->top, r->right - r->left, r->bottom - r->top, SWP_NOZORDER | SWP_NOACTIVATE);
            return 0;
        }
        case WM_SIZE:
            if (app.gfx) app.gfx->Resize(LOWORD(lParam), HIWORD(lParam), app.dpi);
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            EndPaint(hwnd, &ps);
            Paint();
            return 0;
        }
        case WM_ERASEBKGND: return 1;
        case WM_SETCURSOR:
            if (LOWORD(lParam) == HTCLIENT && app.ui) {
                SetCursor(LoadCursorW(nullptr, app.ui->OverButton() ? IDC_HAND : IDC_ARROW));
                return TRUE;
            }
            break;
        case WM_MOUSEMOVE:
            if (!app.tracking) {
                TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
                TrackMouseEvent(&track);
                app.tracking = true;
            }
            if (app.ui) app.ui->Move(GET_X_LPARAM(lParam) / Scale(), GET_Y_LPARAM(lParam) / Scale());
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_MOUSELEAVE:
            app.tracking = false;
            if (app.ui) app.ui->Leave();
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_LBUTTONDOWN:
            SetCapture(hwnd);
            if (app.ui) app.ui->Down(GET_X_LPARAM(lParam) / Scale(), GET_Y_LPARAM(lParam) / Scale());
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_LBUTTONUP:
            ReleaseCapture();
            if (app.ui) app.ui->Up(GET_X_LPARAM(lParam) / Scale(), GET_Y_LPARAM(lParam) / Scale());
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_KEYDOWN:
            if (wParam == VK_RETURN && app.ui && app.ui->onPrimary && app.state.phase != Phase::Working) {
                if (app.state.phase == Phase::Done && app.state.uninstall) {
                    DestroyWindow(hwnd);
                } else {
                    app.ui->onPrimary();
                }
            } else if (wParam == VK_ESCAPE && app.state.phase != Phase::Working) {
                DestroyWindow(hwnd);
            }
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_ACTIVATE:
        case WM_TIMER: InvalidateRect(hwnd, nullptr, FALSE); break;
        case kStep:
            app.state.step = static_cast<int>(wParam);
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case kFinished:
            app.working = false;
            app.state.phase = app.outcome.ok ? Phase::Done : Phase::Failed;
            app.state.error = app.outcome.error;
            if (app.outcome.ok && !app.state.uninstall) app.state.installedVersion = app.state.newVersion;
            if (app.outcome.ok && !app.state.uninstall && app.state.launchAfter) {
                LaunchInstalled();
                DestroyWindow(hwnd);
                return 0;
            }
            InvalidateRect(hwnd, nullptr, FALSE);
            return 0;
        case WM_CLOSE:
            if (app.working) return 0;  // a step is running: it finishes first
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            KillTimer(hwnd, kAmbientTimer);
            PostQuitMessage(0);
            return 0;
        default: break;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

fs::path ThisExe() {
    std::wstring path(32768, L'\0');
    path.resize(GetModuleFileNameW(nullptr, path.data(), static_cast<DWORD>(path.size())));
    return path;
}

int RenderScreens(const fs::path& folder, const State& base) {
    std::error_code ec;
    fs::create_directories(folder, ec);
    struct Shot {
        const wchar_t* name;
        std::function<void(State&)> edit;
    };
    const Shot shots[] = {
        {L"install", [](State& s) { s.installedVersion.clear(); }},
        {L"update", [](State& s) { s.installedVersion = "2.0.0"; }},
        {L"working", [](State& s) {
             s.phase = Phase::Working;
             s.step = 2;
         }},
        {L"done", [](State& s) { s.phase = Phase::Done; }},
        {L"failed", [](State& s) {
             s.phase = Phase::Failed;
             s.error = L"ViceX is open and busy (a download may be running). Finish or cancel it, close ViceX, then try again.";
         }},
        {L"uninstall", [](State& s) {
             s.uninstall = true;
             s.installedVersion = "2.1.0";
         }},
        {L"uninstall-done", [](State& s) {
             s.uninstall = true;
             s.phase = Phase::Done;
         }},
    };
    for (const Shot& shot : shots) {
        for (const float scale : {1.0f, 1.5f}) {
            ui::Gfx gfx;
            if (!gfx.Init() || !gfx.BindImage(static_cast<UINT>(kW), static_cast<UINT>(kH), scale)) return 2;
            State s = base;
            shot.edit(s);
            SetupUi u(gfx, s);
            u.reduced = true;  // still frames
            u.Draw(100.0);
            u.Draw(101.0);
            const std::wstring name = std::wstring(shot.name) + (scale > 1.0f ? L"@150" : L"") + L".png";
            if (!gfx.SavePng((folder / name).wstring())) return 3;
        }
    }
    return 0;
}

}  // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int show) {
    SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return 1;

    bool uninstall = false, quiet = false, removeData = false, noDesktop = false, noLaunch = false;
    fs::path render;
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    for (int i = 1; argv != nullptr && i < argc; ++i) {
        const std::wstring a = argv[i];
        if (a == L"--uninstall") uninstall = true;
        else if (a == L"--quiet" || a == L"/S" || a == L"/quiet") quiet = true;
        else if (a == L"--remove-data") removeData = true;
        else if (a == L"--no-desktop") noDesktop = true;
        else if (a == L"--no-launch") noLaunch = true;
        else if (a == L"--render-screens" && i + 1 < argc) render = argv[++i];
    }
    LocalFree(argv);

    app.self = ThisExe();
    app.layout = launcher::DefaultInstallLayout();
    const auto payload = setup::LoadPayload();
    if (!payload && !uninstall) {
        if (!quiet) MessageBoxW(nullptr, L"This setup is damaged: the launcher inside it is missing.", L"ViceX Setup", MB_ICONERROR);
        return 1;
    }
    if (payload) app.payload = *payload;
    State& s = app.state;
    s.uninstall = uninstall;
    s.newVersion = payload ? payload->version : "";
    s.installedVersion = setup::InstalledVersion(app.layout);
    s.desktop = !noDesktop;
    s.launchAfter = !noLaunch;
    s.removeData = removeData;

    if (!render.empty()) {
        State base = s;
        base.installedVersion.clear();
        const int code = RenderScreens(render, base);
        CoUninitialize();
        return code;
    }

    if (quiet) {
        setup::Outcome out;
        if (uninstall) {
            out = setup::Uninstall(app.layout, removeData, app.self);
            if (out.selfDeleteOnExit) setup::DeleteSelfAfterExit(app.layout, app.self);
        } else {
            setup::InstallOptions options;
            options.desktopShortcut = !noDesktop;
            out = setup::Install(app.layout, app.payload, app.self, options, nullptr);
            if (out.ok && !noLaunch) LaunchInstalled();
        }
        CoUninitialize();
        return out.ok ? 0 : 2;
    }

    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.hIcon = LoadIconW(instance, MAKEINTRESOURCEW(IDI_VICEX));
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.lpszClassName = kWindowClass;
    RegisterClassExW(&wc);

    POINT cursor{};
    GetCursorPos(&cursor);
    const HMONITOR monitor = MonitorFromPoint(cursor, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi{};
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(monitor, &mi);
    UINT dpiX = 96, dpiY = 96;
    using GetDpiForMonitorFn = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
    if (HMODULE shcore = LoadLibraryW(L"shcore.dll")) {
        if (auto fn = reinterpret_cast<GetDpiForMonitorFn>(GetProcAddress(shcore, "GetDpiForMonitor"))) fn(monitor, 0, &dpiX, &dpiY);
    }
    app.dpi = dpiX;
    const int w = MulDiv(static_cast<int>(kW), static_cast<int>(app.dpi), 96);
    const int h = MulDiv(static_cast<int>(kH), static_cast<int>(app.dpi), 96);
    const RECT work = mi.rcWork;
    const HWND hwnd = CreateWindowExW(WS_EX_APPWINDOW, kWindowClass, uninstall ? L"Uninstall ViceX" : L"ViceX Setup",
                                      WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, work.left + (work.right - work.left - w) / 2,
                                      work.top + (work.bottom - work.top - h) / 2, w, h, nullptr, nullptr, instance, nullptr);
    if (hwnd == nullptr) return 1;
    app.hwnd = hwnd;
    app.dpi = GetDpiForWindow(hwnd);
    const MARGINS margins{1, 1, 1, 1};
    DwmExtendFrameIntoClientArea(hwnd, &margins);
    const BOOL dark = TRUE;
    DwmSetWindowAttribute(hwnd, 20 /* DWMWA_USE_IMMERSIVE_DARK_MODE */, &dark, sizeof(dark));
    const int round = 2 /* DWMWCP_ROUND */;
    DwmSetWindowAttribute(hwnd, 33 /* DWMWA_WINDOW_CORNER_PREFERENCE */, &round, sizeof(round));
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_FRAMECHANGED | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);

    app.gfx = std::make_unique<ui::Gfx>();
    if (!app.gfx->Init() || !app.gfx->BindWindow(hwnd, app.dpi)) {
        MessageBoxW(nullptr, L"ViceX Setup couldn't start its graphics (Direct2D).", L"ViceX Setup", MB_ICONERROR);
        return 1;
    }
    app.ui = std::make_unique<SetupUi>(*app.gfx, app.state);
    BOOL animations = TRUE;
    if (SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animations, 0)) app.ui->reduced = animations == FALSE;
    app.ui->onPrimary = [] {
        if (app.state.phase == Phase::Done && !app.state.uninstall) {
            LaunchInstalled();
            DestroyWindow(app.hwnd);
        } else if (app.state.phase == Phase::Ready || app.state.phase == Phase::Failed) {
            StartWork();
        }
    };
    app.ui->onCancel = [] { DestroyWindow(app.hwnd); };
    app.ui->onClose = [] { PostMessageW(app.hwnd, WM_CLOSE, 0, 0); };
    app.ui->onMinimize = [] { ShowWindow(app.hwnd, SW_MINIMIZE); };
    app.ui->onSource = [] {
        ShellExecuteW(nullptr, L"open", L"https://git.gtahub.st/Draco/ViceX-Larp/releases", nullptr, nullptr, SW_SHOWNORMAL);
    };

    ShowWindow(hwnd, show);
    UpdateWindow(hwnd);
    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    if (app.worker.joinable()) app.worker.join();
    app.ui.reset();
    app.gfx.reset();
    if (app.state.uninstall && app.outcome.selfDeleteOnExit) setup::DeleteSelfAfterExit(app.layout, app.self);
    CoUninitialize();
    return app.state.phase == Phase::Failed ? 2 : 0;
}
