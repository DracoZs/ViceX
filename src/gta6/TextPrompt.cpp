#include "gta6/TextPrompt.h"

#include <algorithm>

#include "core/Brand.h"
#include "core/Lang.h"
#include "gta6/Overlay.h"

namespace vicex::gta6 {

namespace {

constexpr const wchar_t* kPromptClass = L"ViceXPrompt";
constexpr int kMaxLength = 64;
constexpr int kEditId = 1;

struct Prompt {
    HWND edit = nullptr;
    HFONT titleFont = nullptr;
    HFONT editFont = nullptr;
    HBRUSH panel = nullptr;
    HBRUSH field = nullptr;
    std::wstring title;
    std::wstring hint;  // the keys, under the box, in the menu's language
};

COLORREF Rgb(brand::Rgba color) { return RGB(color.r, color.g, color.b); }

LRESULT CALLBACK PromptProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* prompt = reinterpret_cast<Prompt*>(GetWindowLongPtrW(window, GWLP_USERDATA));
    switch (message) {
        case WM_NCCREATE: {
            const auto* create = reinterpret_cast<CREATESTRUCTW*>(lParam);
            SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(create->lpCreateParams));
            break;
        }
        case WM_ERASEBKGND: {
            RECT area;
            GetClientRect(window, &area);
            FillRect(reinterpret_cast<HDC>(wParam), &area, prompt->panel);
            // A line in the brand's accent along the top.
            RECT line{0, 0, area.right, 3};
            HBRUSH accent = CreateSolidBrush(Rgb(brand::kAccent));
            FillRect(reinterpret_cast<HDC>(wParam), &line, accent);
            DeleteObject(accent);
            return 1;
        }
        case WM_PAINT: {
            PAINTSTRUCT paint;
            const HDC dc = BeginPaint(window, &paint);
            SetBkMode(dc, TRANSPARENT);
            SetTextColor(dc, Rgb(brand::kText));
            const HGDIOBJ old = SelectObject(dc, prompt->titleFont);
            RECT area;
            GetClientRect(window, &area);
            RECT text{20, 14, area.right - 20, 44};
            DrawTextW(dc, prompt->title.c_str(), -1, &text, DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
            SetTextColor(dc, Rgb(brand::kTextMuted));
            RECT hint{20, area.bottom - 30, area.right - 20, area.bottom - 8};
            DrawTextW(dc, prompt->hint.c_str(), -1, &hint, DT_LEFT | DT_SINGLELINE | DT_VCENTER);
            SelectObject(dc, old);
            EndPaint(window, &paint);
            return 0;
        }
        case WM_CTLCOLOREDIT:
            SetTextColor(reinterpret_cast<HDC>(wParam), Rgb(brand::kText));
            SetBkColor(reinterpret_cast<HDC>(wParam), RGB(0x14, 0x14, 0x1C));
            return reinterpret_cast<LRESULT>(prompt->field);
        case WM_SETFOCUS:
            if (prompt != nullptr && prompt->edit != nullptr) SetFocus(prompt->edit);
            return 0;
        default:
            break;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}

}  // namespace

bool AskForText(HWND game, const std::wstring& title, std::wstring& text, const std::atomic<bool>& stop) {
    const HINSTANCE instance = ThisModule();
    WNDCLASSW type{};
    type.lpfnWndProc = PromptProc;
    type.hInstance = instance;
    type.hCursor = LoadCursorW(nullptr, IDC_IBEAM);
    type.lpszClassName = kPromptClass;
    RegisterClassW(&type);

    Prompt prompt;
    prompt.title = title;
    prompt.hint = Widen(lang::Tr("Enter to confirm · Esc to cancel"));
    prompt.titleFont = CreateFontW(-20, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                   CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    prompt.editFont = CreateFontW(-22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                                  CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    prompt.panel = CreateSolidBrush(Rgb(brand::kPanel));
    prompt.field = CreateSolidBrush(RGB(0x14, 0x14, 0x1C));

    // Centered over the game.
    RECT area{0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN)};
    if (game != nullptr) GetWindowRect(game, &area);
    const int width = 460;
    const int height = 150;
    const int x = area.left + std::max(0L, (area.right - area.left - width) / 2);
    const int y = area.top + std::max(0L, (area.bottom - area.top - height) / 3);

    const HWND window = CreateWindowExW(WS_EX_TOPMOST | WS_EX_TOOLWINDOW, kPromptClass, title.c_str(),
                                        WS_POPUP | WS_BORDER, x, y, width, height, nullptr, nullptr, instance, &prompt);
    bool accepted = false;
    if (window != nullptr) {
        prompt.edit = CreateWindowExW(0, L"EDIT", text.c_str(), WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL, 20, 52,
                                      width - 40, 32, window, reinterpret_cast<HMENU>(static_cast<INT_PTR>(kEditId)),
                                      instance, nullptr);
        SendMessageW(prompt.edit, WM_SETFONT, reinterpret_cast<WPARAM>(prompt.editFont), TRUE);
        SendMessageW(prompt.edit, EM_LIMITTEXT, kMaxLength, 0);
        SendMessageW(prompt.edit, EM_SETSEL, 0, -1);
        ShowWindow(window, SW_SHOW);
        SetForegroundWindow(window);
        SetFocus(prompt.edit);

        bool done = false;
        while (!done && !stop.load()) {
            MSG message;
            while (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE)) {
                if (message.message == WM_KEYDOWN && (message.wParam == VK_RETURN || message.wParam == VK_ESCAPE)) {
                    accepted = message.wParam == VK_RETURN;
                    done = true;
                    break;
                }
                TranslateMessage(&message);
                DispatchMessageW(&message);
            }
            if (!done) MsgWaitForMultipleObjects(0, nullptr, FALSE, 50, QS_ALLINPUT);
        }
        if (accepted) {
            const int length = GetWindowTextLengthW(prompt.edit);
            std::wstring typed(static_cast<std::size_t>(length) + 1, L'\0');
            GetWindowTextW(prompt.edit, typed.data(), length + 1);
            typed.resize(static_cast<std::size_t>(length));
            text = typed;
        }
        DestroyWindow(window);
    }
    DeleteObject(prompt.titleFont);
    DeleteObject(prompt.editFont);
    DeleteObject(prompt.panel);
    DeleteObject(prompt.field);
    UnregisterClassW(kPromptClass, instance);
    if (game != nullptr) SetForegroundWindow(game);
    return accepted && !stop.load();
}

}  // namespace vicex::gta6
