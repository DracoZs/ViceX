#include "gta6/TextPrompt.h"

// GDI+ needs these before it.
#include <objidl.h>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <memory>
#include <vector>
namespace Gdiplus {
using std::max;
using std::min;
}  // namespace Gdiplus
#include <gdiplus.h>

#include "core/Brand.h"
#include "core/Lang.h"
#include "gta6/Amount.h"
#include "gta6/Overlay.h"

namespace vicex::gta6 {

namespace {

namespace gp = Gdiplus;

constexpr const wchar_t* kCardClass = L"ViceXPrompt";
constexpr const wchar_t* kFieldClass = L"ViceXPromptField";
constexpr int kMaxLength = 64;
constexpr DWORD kComeMs = 160;

// The welcome screen's colors.
constexpr brand::Rgba kCard{13, 13, 20, 250}, kEdge{46, 47, 66, 255}, kField{23, 24, 36, 255}, kCap{36, 37, 54, 255};
constexpr brand::Rgba kWrong{255, 176, 92, 255};

COLORREF Rgb(brand::Rgba color) { return RGB(color.r, color.g, color.b); }
gp::Color Tone(brand::Rgba color) { return gp::Color(color.a, color.r, color.g, color.b); }

// Where everything goes, in pixels of the card's window: laid out for a game
// 1080 pixels high, and scaled with it.
struct Layout {
    float scale = 1.0f;
    float shadow = 0, width = 0, height = 0;  // the card, `shadow` in from the window's edges
    float pad = 0, titleY = 0, detailY = 0, fieldY = 0, fieldHeight = 0, hintY = 0, keysY = 0;
    int WindowWidth() const { return static_cast<int>(std::ceil(width + shadow * 2)); }
    int WindowHeight() const { return static_cast<int>(std::ceil(height + shadow * 2)); }
};

Layout Arrange(const TextBox& box, int gameHeight) {
    Layout at;
    const float s = at.scale = std::clamp(static_cast<float>(gameHeight) / 1080.0f, 0.75f, 3.0f);
    at.shadow = 28 * s;
    at.width = 520 * s;
    at.pad = 28 * s;
    float y = 24 * s;
    at.titleY = y;
    y += 32 * s;
    at.detailY = y;
    if (!box.detail.empty()) y += 24 * s;
    y += 12 * s;
    at.fieldY = y;
    at.fieldHeight = 52 * s;
    y += at.fieldHeight + 9 * s;
    at.hintY = y;
    if (!box.hint.empty() || box.problem) y += 24 * s;
    y += 11 * s;
    at.keysY = y;
    at.height = y + 28 * s + 20 * s;
    return at;
}

void Round(gp::GraphicsPath& path, float x, float y, float width, float height, float radius) {
    const float d = std::min({radius * 2, width, height});
    path.AddArc(x, y, d, d, 180, 90);
    path.AddArc(x + width - d, y, d, d, 270, 90);
    path.AddArc(x + width - d, y + height - d, d, d, 0, 90);
    path.AddArc(x, y + height - d, d, d, 90, 90);
    path.CloseFigure();
}

// The room the "$" takes in front of the amount.
float PrefixWidth(const TextBox& box, const Layout& at) { return box.amount ? 24 * at.scale : 0.0f; }

// The card with everything but what's typed. `typed` draws that too, for a picture.
void DrawCard(gp::Graphics& graphics, const TextBox& box, const Layout& at, const std::wstring& problem, const std::wstring* typed) {
    const float s = at.scale, left = at.shadow, top = at.shadow;
    graphics.SetSmoothingMode(gp::SmoothingModeAntiAlias);
    // The shadow: a few soft outlines, fainter outwards.
    const int rings = std::max(4, static_cast<int>(at.shadow / 2));
    for (int i = rings; i > 0; --i) {
        const float out = at.shadow * static_cast<float>(i) / static_cast<float>(rings);
        gp::GraphicsPath ring;
        Round(ring, left - out, top - out + 5 * s, at.width + out * 2, at.height + out * 2 - 5 * s, 24 * s + out);
        gp::SolidBrush faint(gp::Color(static_cast<BYTE>(std::max(2.0f, 90.0f / static_cast<float>(rings))), 0, 0, 0));
        graphics.FillPath(&faint, &ring);
    }
    gp::GraphicsPath card;
    Round(card, left, top, at.width, at.height, 24 * s);
    gp::SolidBrush fill(Tone(kCard));
    graphics.FillPath(&fill, &card);
    gp::Pen edge(Tone(kEdge), std::max(1.0f, s));
    graphics.DrawPath(&edge, &card);

    gp::FontFamily strong(L"Segoe UI Semibold"), plain(L"Segoe UI");
    const auto write = [&](const std::wstring& text, float x, float y, float size, brand::Rgba color, bool bold, float width) {
        gp::Font font(bold && strong.IsAvailable() ? &strong : &plain, size * s, gp::FontStyleRegular, gp::UnitPixel);
        gp::StringFormat format(gp::StringFormat::GenericTypographic());
        format.SetFormatFlags(format.GetFormatFlags() | gp::StringFormatFlagsNoWrap);
        format.SetTrimming(gp::StringTrimmingEllipsisCharacter);
        gp::SolidBrush brush(Tone(color));
        // Chinese, Japanese and Korean fonts turn to jagged dots when fitted to the grid at these sizes.
        const bool cjk = std::any_of(text.begin(), text.end(), [](wchar_t c) { return c >= 0x1100; });
        graphics.SetTextRenderingHint(cjk ? gp::TextRenderingHintAntiAlias : gp::TextRenderingHintAntiAliasGridFit);
        graphics.DrawString(text.c_str(), -1, &font, gp::RectF(x, y, width, size * s * 1.6f), &format, &brush);
        gp::RectF room;
        graphics.MeasureString(text.c_str(), -1, &font, gp::PointF(0, 0), &format, &room);
        return room.Width;
    };
    const float x = left + at.pad, inside = at.width - at.pad * 2;
    write(box.title, x, top + at.titleY, 21, brand::kText, true, inside);
    if (!box.detail.empty()) write(box.detail, x, top + at.detailY, 15, brand::kObsidianLabel, false, inside);

    gp::GraphicsPath field;
    Round(field, x, top + at.fieldY, inside, at.fieldHeight, 13 * s);
    gp::SolidBrush well(Tone(kField));
    graphics.FillPath(&well, &field);
    gp::Pen line(Tone(problem.empty() ? brand::kAccent : kWrong), 1.6f * s);
    graphics.DrawPath(&line, &field);
    const float textY = top + at.fieldY + (at.fieldHeight - 24 * s * 1.33f) / 2;
    if (box.amount) write(L"$", x + 18 * s, textY, 24, brand::kAccent, true, 24 * s);
    if (typed != nullptr) write(*typed, x + 18 * s + PrefixWidth(box, at), textY, 24, brand::kText, false, inside);

    if (!problem.empty()) {
        write(problem, x, top + at.hintY, 14, kWrong, false, inside);
    } else if (!box.hint.empty()) {
        write(box.hint, x, top + at.hintY, 14, brand::kObsidianValue, false, inside);
    }

    // The keys, as on the welcome screen.
    float next = x;
    const auto key = [&](const wchar_t* name, const std::wstring& does) {
        gp::Font font(&plain, 13 * s, gp::FontStyleRegular, gp::UnitPixel);
        gp::StringFormat format(gp::StringFormat::GenericTypographic());
        gp::RectF room;
        graphics.MeasureString(name, -1, &font, gp::PointF(0, 0), &format, &room);
        gp::GraphicsPath cap;
        Round(cap, next, top + at.keysY, room.Width + 20 * s, 28 * s, 7 * s);
        gp::SolidBrush back(Tone(kCap));
        graphics.FillPath(&back, &cap);
        write(name, next + 10 * s, top + at.keysY + 5 * s, 13, brand::kText, false, room.Width + 8 * s);
        next += room.Width + 30 * s;
        next += write(does, next, top + at.keysY + 4.5f * s, 14, brand::kObsidianLabel, false, inside) + 24 * s;
    };
    key(L"Enter", Widen(lang::Tr("Confirm")));
    key(L"Esc", Widen(lang::Tr("Cancel")));
}

struct Prompt {
    const TextBox* box = nullptr;
    Layout at;
    HWND card = nullptr, host = nullptr, edit = nullptr;
    HFONT font = nullptr;
    HBRUSH well = nullptr;
    HDC dc = nullptr;
    HBITMAP bitmap = nullptr;
    HGDIOBJ before = nullptr;
    void* bits = nullptr;
    int x = 0, y = 0;
    std::wstring problem;
    bool grouping = false;  // its own change to the text, not the player's

    std::wstring Text() const {
        std::wstring typed(static_cast<std::size_t>(GetWindowTextLengthW(edit)) + 1, L'\0');
        typed.resize(static_cast<std::size_t>(GetWindowTextW(edit, typed.data(), static_cast<int>(typed.size()))));
        return typed;
    }

    bool MakeSurface() {
        BITMAPINFO info{};
        info.bmiHeader = {sizeof(BITMAPINFOHEADER), at.WindowWidth(), -at.WindowHeight(), 1, 32, BI_RGB, 0, 0, 0, 0, 0};
        dc = CreateCompatibleDC(nullptr);
        bitmap = dc != nullptr ? CreateDIBSection(dc, &info, DIB_RGB_COLORS, &bits, nullptr, 0) : nullptr;
        if (bitmap == nullptr) return false;
        before = SelectObject(dc, bitmap);
        return true;
    }

    void Draw() {
        const int width = at.WindowWidth(), height = at.WindowHeight();
        gp::Bitmap surface(width, height, width * 4, PixelFormat32bppPARGB, static_cast<BYTE*>(bits));
        gp::Graphics graphics(&surface);
        graphics.Clear(gp::Color(0, 0, 0, 0));
        DrawCard(graphics, *box, at, problem, nullptr);
    }

    // `in`: how far it has come, 0 to 1.
    void Show(float in) {
        const int lift = static_cast<int>(std::lround(12.0f * at.scale * (1.0f - in)));
        const auto alpha = static_cast<BYTE>(std::lround(255.0f * in));
        POINT to{x, y + lift}, from{0, 0};
        SIZE size{at.WindowWidth(), at.WindowHeight()};
        BLENDFUNCTION blend{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
        UpdateLayeredWindow(card, nullptr, &to, &size, dc, &from, 0, &blend, ULW_ALPHA);
        SetLayeredWindowAttributes(host, 0, alpha, LWA_ALPHA);
        const RECT room = FieldRoom();
        SetWindowPos(host, nullptr, room.left, room.top + lift, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }

    // Where the edit field goes, on the screen.
    RECT FieldRoom() const {
        const float s = at.scale;
        const float left = at.shadow + at.pad + 18 * s + PrefixWidth(*box, at), right = at.shadow + at.width - at.pad - 16 * s;
        const float tall = 34 * s, top = at.shadow + at.fieldY + (at.fieldHeight - tall) / 2;
        return {x + static_cast<LONG>(left), y + static_cast<LONG>(top), x + static_cast<LONG>(right), y + static_cast<LONG>(top + tall)};
    }

    void Changed() {
        if (grouping) return;
        if (box->amount) {
            const std::wstring typed = Text(), grouped = amount::Grouped(amount::Digits(typed));
            if (grouped != typed) {
                DWORD start = 0, end = 0;
                SendMessageW(edit, EM_GETSEL, reinterpret_cast<WPARAM>(&start), reinterpret_cast<LPARAM>(&end));
                const auto caret = static_cast<WPARAM>(amount::Caret(typed, end, grouped));
                grouping = true;
                SetWindowTextW(edit, grouped.c_str());
                SendMessageW(edit, EM_SETSEL, caret, static_cast<LPARAM>(caret));
                grouping = false;
            }
        }
        const std::wstring text = Text();
        Say(text.empty() || !box->problem ? std::wstring() : box->problem(text));
    }

    void PassComma() {
        DWORD start = 0, end = 0;
        SendMessageW(edit, EM_GETSEL, reinterpret_cast<WPARAM>(&start), reinterpret_cast<LPARAM>(&end));
        const std::wstring typed = Text();
        if (start == end && end < typed.size() && typed[end] == L',') SendMessageW(edit, EM_SETSEL, end + 1, static_cast<LPARAM>(end) + 1);
    }

    void Say(const std::wstring& wrong) {
        if (wrong == problem) return;
        problem = wrong;
        Draw();
        Show(1.0f);
    }

    // Enter: whether the text will do.
    bool Accept() {
        const std::wstring wrong = box->problem ? box->problem(Text()) : std::wstring();
        Say(wrong);
        return wrong.empty();
    }
};

LRESULT CALLBACK FieldProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_NCCREATE) {
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams));
        return DefWindowProcW(window, message, wParam, lParam);
    }
    auto* const prompt = reinterpret_cast<Prompt*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    if (prompt == nullptr) return DefWindowProcW(window, message, wParam, lParam);
    switch (message) {
        case WM_ERASEBKGND: {
            RECT area;
            GetClientRect(window, &area);
            FillRect(reinterpret_cast<HDC>(wParam), &area, prompt->well);
            return 1;
        }
        case WM_CTLCOLOREDIT:
            SetTextColor(reinterpret_cast<HDC>(wParam), Rgb(brand::kText));
            SetBkColor(reinterpret_cast<HDC>(wParam), Rgb(kField));
            return reinterpret_cast<LRESULT>(prompt->well);
        case WM_COMMAND:
            if (HIWORD(wParam) == EN_CHANGE && prompt->edit != nullptr) prompt->Changed();
            return 0;
        case WM_SETFOCUS:
            if (prompt->edit != nullptr) SetFocus(prompt->edit);
            return 0;
        default: return DefWindowProcW(window, message, wParam, lParam);
    }
}

LRESULT CALLBACK CardProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    // A click on the card leaves the keyboard with the field.
    if (message == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    return DefWindowProcW(window, message, wParam, lParam);
}

}  // namespace

bool AskForText(HWND game, const TextBox& box, std::wstring& text, const std::atomic<bool>& stop) {
    const HINSTANCE instance = ThisModule();
    WNDCLASSW type{};
    type.hInstance = instance;
    type.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    type.lpfnWndProc = CardProc;
    type.lpszClassName = kCardClass;
    RegisterClassW(&type);
    type.lpfnWndProc = FieldProc;
    type.lpszClassName = kFieldClass;
    RegisterClassW(&type);

    // Centered over the game, a little above the middle.
    RECT area{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    if (game != nullptr) {
        RECT client{};
        POINT origin{0, 0};
        if (GetClientRect(game, &client) && client.right > 0 && client.bottom > 0 && ClientToScreen(game, &origin)) {
            area = {origin.x, origin.y, origin.x + client.right, origin.y + client.bottom};
        }
    }
    Prompt prompt;
    prompt.box = &box;
    prompt.at = Arrange(box, static_cast<int>(area.bottom - area.top));
    prompt.x = area.left + (area.right - area.left - prompt.at.WindowWidth()) / 2;
    prompt.y = area.top + (area.bottom - area.top - prompt.at.WindowHeight()) * 44 / 100;
    prompt.font = CreateFontW(-static_cast<int>(std::lround(24 * prompt.at.scale)), 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                              OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    prompt.well = CreateSolidBrush(Rgb(kField));

    constexpr DWORD kStyle = WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW;
    bool accepted = false;
    if (prompt.MakeSurface()) {
        prompt.card = CreateWindowExW(kStyle | WS_EX_NOACTIVATE, kCardClass, box.title.c_str(), WS_POPUP, prompt.x, prompt.y,
                                      prompt.at.WindowWidth(), prompt.at.WindowHeight(), nullptr, nullptr, instance, nullptr);
    }
    if (prompt.card != nullptr) {
        const RECT room = prompt.FieldRoom();
        const int width = room.right - room.left, height = room.bottom - room.top;
        // Owned by the card, so it's always over it.
        prompt.host = CreateWindowExW(kStyle, kFieldClass, box.title.c_str(), WS_POPUP, room.left, room.top, width, height, prompt.card,
                                      nullptr, instance, &prompt);
        if (prompt.host != nullptr) {
            const std::wstring first = box.amount ? amount::Grouped(amount::Digits(text)) : text;
            const HWND edit = CreateWindowExW(0, L"EDIT", first.c_str(), WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 0, 0, width, height,
                                              prompt.host, nullptr, instance, nullptr);
            SendMessageW(edit, WM_SETFONT, reinterpret_cast<WPARAM>(prompt.font), FALSE);
            SendMessageW(edit, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, 0);
            SendMessageW(edit, EM_LIMITTEXT, box.amount ? 13 : kMaxLength, 0);  // "9,999,999,999"
            SendMessageW(edit, EM_SETSEL, 0, -1);
            prompt.edit = edit;
        }
    }
    if (prompt.edit != nullptr) {
        prompt.Draw();
        const DWORD began = GetTickCount();
        bool settled = !box.motion;
        prompt.Show(settled ? 1.0f : 0.0f);
        ShowWindow(prompt.card, SW_SHOWNOACTIVATE);
        ShowWindow(prompt.host, SW_SHOW);
        SetForegroundWindow(prompt.host);
        SetFocus(prompt.edit);

        bool done = false;
        while (!done && !stop.load()) {
            MSG message;
            while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                if (message.message == WM_KEYDOWN && (message.wParam == VK_RETURN || message.wParam == VK_ESCAPE)) {
                    accepted = message.wParam == VK_RETURN && prompt.Accept();
                    done = accepted || message.wParam == VK_ESCAPE;
                    if (done) break;
                    continue;
                }
                // Delete before a comma takes the digit after it: the comma would come straight back.
                if (box.amount && message.message == WM_KEYDOWN && message.wParam == VK_DELETE) prompt.PassComma();
                // Enter's and Esc's characters only make the field beep.
                if (message.message == WM_CHAR && (message.wParam == L'\r' || message.wParam == 27)) continue;
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
            if (done) break;
            if (!settled) {
                const float t = static_cast<float>(GetTickCount() - began) / static_cast<float>(kComeMs);
                settled = t >= 1.0f;
                prompt.Show(settled ? 1.0f : brand::EaseOut(t));
            }
            MsgWaitForMultipleObjects(0, nullptr, FALSE, settled ? 50 : 8, QS_ALLINPUT);
        }
        if (accepted) text = prompt.Text();
    }
    if (prompt.host != nullptr) DestroyWindow(prompt.host);
    if (prompt.card != nullptr) DestroyWindow(prompt.card);
    if (prompt.before != nullptr) SelectObject(prompt.dc, prompt.before);
    if (prompt.bitmap != nullptr) DeleteObject(prompt.bitmap);
    if (prompt.dc != nullptr) DeleteDC(prompt.dc);
    DeleteObject(prompt.font);
    DeleteObject(prompt.well);
    UnregisterClassW(kFieldClass, instance);
    UnregisterClassW(kCardClass, instance);
    if (game != nullptr) SetForegroundWindow(game);
    return accepted && !stop.load();
}

bool SaveTextBoxPng(const TextBox& box, const std::wstring& text, int width, int height, const std::filesystem::path& backdrop,
                    const std::filesystem::path& file) {
    const Layout at = Arrange(box, height);
    gp::Bitmap image(width, height, PixelFormat32bppPARGB);
    {
        gp::Graphics graphics(&image);
        graphics.Clear(gp::Color(255, 18, 22, 38));
        if (gp::Bitmap picture(backdrop.wstring().c_str()); !backdrop.empty() && picture.GetLastStatus() == gp::Ok) {
            graphics.DrawImage(&picture, 0, 0, width, height);
        }
        gp::SolidBrush dark(gp::Color(static_cast<BYTE>(kTextBoxDim * 255.0f), 0, 0, 0));
        graphics.FillRectangle(&dark, 0, 0, width, height);
        graphics.TranslateTransform(static_cast<float>((width - at.WindowWidth()) / 2), static_cast<float>((height - at.WindowHeight()) * 44 / 100));
        const std::wstring shown = box.amount ? amount::Grouped(amount::Digits(text)) : text;
        DrawCard(graphics, box, at, shown.empty() || !box.problem ? std::wstring() : box.problem(shown), &shown);
    }
    UINT count = 0, size = 0;
    gp::GetImageEncodersSize(&count, &size);
    std::vector<std::uint8_t> raw(size);
    auto* const all = reinterpret_cast<gp::ImageCodecInfo*>(raw.data());
    if (size == 0 || gp::GetImageEncoders(count, size, all) != gp::Ok) return false;
    for (UINT i = 0; i < count; ++i) {
        if (std::wstring(all[i].MimeType) == L"image/png") return image.Save(file.wstring().c_str(), &all[i].Clsid, nullptr) == gp::Ok;
    }
    return false;
}

}  // namespace vicex::gta6
