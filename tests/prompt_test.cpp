// The text box (src/gta6/TextPrompt.cpp), typed in for real: on a desktop of
// its own, which nobody sees, so it takes neither the screen nor the keyboard
// of whoever runs the tests.
//   prompt_test.exe [folder]   also saves how the windows look in there

#include "gta6/Amount.h"
#include "gta6/TextPrompt.h"

#include <windows.h>

#include <objidl.h>

#include <algorithm>
namespace Gdiplus {
using std::max;
using std::min;
}  // namespace Gdiplus
#include <gdiplus.h>

#include <atomic>
#include <cstdio>
#include <functional>
#include <string>
#include <thread>

namespace {

int g_failed = 0;
HDESK g_desktop = nullptr;
std::wstring g_folder;

void Check(bool ok, const char* what) {
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what);
    if (!ok) ++g_failed;
}

struct Player {
    HWND field = nullptr, edit = nullptr;

    bool Find() {
        // Until it has the keyboard: on a desktop nobody sees, Windows can take two seconds over that.
        for (int i = 0; i < 600; ++i, Sleep(10)) {
            field = FindWindowW(L"ViceXPromptField", nullptr);
            edit = field != nullptr ? FindWindowExW(field, nullptr, L"EDIT", nullptr) : nullptr;
            GUITHREADINFO thread{};
            thread.cbSize = sizeof thread;
            if (edit != nullptr && GetGUIThreadInfo(GetWindowThreadProcessId(edit, nullptr), &thread) && thread.hwndFocus == edit) {
                Sleep(250);  // it has come in
                return true;
            }
        }
        return false;
    }
    void Type(const wchar_t* text) const {
        for (; *text != 0; ++text) PostMessageW(edit, WM_CHAR, *text, 0);
        Sleep(80);
    }
    void Key(WPARAM key) const {
        PostMessageW(edit, WM_KEYDOWN, key, 0);
        Sleep(80);
    }
    void Caret(int at) const { SendMessageW(edit, EM_SETSEL, static_cast<WPARAM>(at), at); }
    std::wstring Text() const {
        wchar_t text[80]{};
        SendMessageW(edit, WM_GETTEXT, 80, reinterpret_cast<LPARAM>(text));
        return text;
    }
    bool Open() const { return IsWindow(field) != 0; }
    void Save(const wchar_t* name) const {
        if (g_folder.empty()) return;
        RECT area{};
        GetWindowRect(field, &area);
        const HDC screen = GetDC(nullptr), dc = CreateCompatibleDC(screen);
        const HBITMAP bitmap = CreateCompatibleBitmap(screen, area.right - area.left, area.bottom - area.top);
        const HGDIOBJ before = SelectObject(dc, bitmap);
        PrintWindow(field, dc, 2);  // PW_RENDERFULLCONTENT
        SelectObject(dc, before);
        CLSID png{};
        CLSIDFromString(L"{557CF406-1A04-11D3-9A73-0000F81EF32E}", &png);
        Gdiplus::Bitmap(bitmap, nullptr).Save((g_folder + L"\\" + name).c_str(), &png, nullptr);
        DeleteObject(bitmap);
        DeleteDC(dc);
        ReleaseDC(nullptr, screen);
    }
};

struct Result {
    bool accepted = false;
    std::wstring text;
};

// Opens the box on the hidden desktop while `play` uses it.
Result Ask(const vicex::gta6::TextBox& box, std::wstring text, const std::function<void(Player&, std::atomic<bool>&)>& play) {
    Result result;
    std::atomic<bool> stop{false};
    std::thread window([&] {
        SetThreadDesktop(g_desktop);
        result.accepted = vicex::gta6::AskForText(nullptr, box, text, stop);
        result.text = text;
    });
    std::thread player([&] {
        SetThreadDesktop(g_desktop);
        Player hands;
        if (hands.Find()) {
            play(hands, stop);
        } else {
            Check(false, "the box opens");
        }
        Sleep(100);
        stop = true;  // whatever happened, the test ends
    });
    player.join();
    window.join();
    return result;
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    if (argc > 1) g_folder = argv[1];
    ULONG_PTR gdiplus = 0;
    Gdiplus::GdiplusStartupInput input;
    Gdiplus::GdiplusStartup(&gdiplus, &input, nullptr);
    g_desktop = CreateDesktopW(L"ViceXPromptTest", nullptr, nullptr, 0, GENERIC_ALL, nullptr);
    if (g_desktop == nullptr) {
        std::printf("skipped: Windows gave no desktop of its own (error %lu)\n", GetLastError());
        return 0;
    }

    vicex::gta6::TextBox money;
    money.title = L"Set bank money";
    money.detail = L"In the bank now: $1,000";
    money.hint = L"The game only lets the bank go up";
    money.amount = true;
    money.problem = [](const std::wstring& text) {
        return vicex::gta6::amount::Value(text) > 1000 ? std::wstring() : std::wstring(L"More than you have");
    };
    Result result = Ask(money, L"", [](Player& hands, std::atomic<bool>&) {
        Check(true, "the box opens");
        hands.Type(L"a5b0-0");
        Check(hands.Text() == L"500", "an amount takes digits only");
        hands.Key(VK_RETURN);
        Check(hands.Open(), "Enter doesn't take an amount that won't do");
        hands.Type(L"0000");
        Check(hands.Text() == L"5,000,000", "commas as it's typed");
        hands.Save(L"amount.png");
        hands.Caret(2);  // 5,|000,000
        hands.Type(L"\b");
        Check(hands.Text() == L"5,000,000", "Backspace after a comma changes no figure");
        hands.Type(L"\b");
        Check(hands.Text().empty(), "and the next one takes the digit: only zeros were left");
        hands.Type(L"1234567");
        hands.Caret(1);  // 1|,234,567
        hands.Key(VK_DELETE);
        Check(hands.Text() == L"134,567", "Delete before a comma takes the digit after it");
        hands.Type(L"99999999999999");
        Check(hands.Text().size() <= 13, "no longer than an amount can be");
        SendMessageW(hands.edit, EM_SETSEL, 0, -1);
        hands.Type(L"2500000");
        Check(hands.Text() == L"2,500,000", "typing over what's selected");
        hands.Key(VK_RETURN);
        Check(!hands.Open(), "Enter takes one that will do");
    });
    Check(result.accepted && result.text == L"2,500,000", "and that's the amount given back");

    result = Ask(money, L"", [](Player& hands, std::atomic<bool>&) {
        hands.Type(L"9000");
        hands.Key(VK_ESCAPE);
        Check(!hands.Open(), "Esc closes it");
    });
    Check(!result.accepted && result.text.empty(), "and gives nothing back");

    vicex::gta6::TextBox name;
    name.title = L"Name";
    name.motion = false;
    result = Ask(name, L"Old name", [](Player& hands, std::atomic<bool>&) {
        Check(hands.Text() == L"Old name", "the text it had is there");
        hands.Type(L"Ni\u00F1o 1,5");
        Check(hands.Text() == L"Ni\u00F1o 1,5", "typing replaces it, and a name takes any letter");
        hands.Save(L"name.png");
        hands.Key(VK_RETURN);
    });
    Check(result.accepted && result.text == L"Ni\u00F1o 1,5", "a name given back as typed");

    result = Ask(name, L"", [](Player& hands, std::atomic<bool>& stop) {
        hands.Type(L"x");
        stop = true;
        Sleep(200);
        Check(!hands.Open(), "it closes by itself when ViceX is being unloaded");
    });
    Check(!result.accepted, "with nothing given back");

    CloseDesktop(g_desktop);
    std::printf(g_failed == 0 ? "prompt: all passed\n" : "prompt: %d failed\n", g_failed);
    return g_failed == 0 ? 0 : 1;
}
