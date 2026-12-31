// vicex-menu-shots: pictures of the in-game menu without the game, drawn by
// the game's own renderer (gta6::Overlay, GDI+) at a fixed size.
//
//   vicex-menu-shots.exe <data folder> <out folder> [width height] [backdrop.png]
//   vicex-menu-shots.exe <data folder> --bench [width height]
//   vicex-menu-shots.exe <data folder> --welcome <out folder> [width height]
//   vicex-menu-shots.exe <data folder> --textbox <out folder> [width height]
//     (the text box: an amount, one that won't do, and a name)
//   (--welcome: the welcome screen coming in, then going as the menu opens, a picture every 32 ms)
//
// The data folder is a payload's vicex\ folder; its settings.ini picks the
// style, size and language, like in the game. Each shot opens the menu,
// walks to a page by its rows' labels, lets the animations settle and saves
// <out>\<name>.png over the backdrop (a picture of the game, or a dusk
// gradient when none is given). For reviewing the menu's look; nothing here
// runs in the game.
#include <windows.h>

#include <objidl.h>  // GDI+ needs it, and WIN32_LEAN_AND_MEAN leaves it out

#include <gdiplus.h>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <filesystem>
#include <string>
#include <vector>

#include "core/Input.h"
#include "core/Lang.h"
#include "core/Menu.h"
#include "core/Trainer.h"
#include "gta6/Gta6Game.h"

namespace {

namespace fs = std::filesystem;

struct Step {
    enum class Kind { Press, Walk, Wait } kind;
    vicex::Action action = vicex::Action::Select;
    std::string label;  // Walk: a row of the current page, by its English label
    double ms = 0;      // Wait
};

struct Shot {
    const char* name;
    std::vector<Step> steps;
};

Step Press(vicex::Action action) { return {Step::Kind::Press, action, {}, 0}; }
Step Walk(const char* label) { return {Step::Kind::Walk, vicex::Action::Select, label, 0}; }
Step Wait(double ms) { return {Step::Kind::Wait, vicex::Action::Select, {}, ms}; }

class Runner {
public:
    Runner(vicex::gta6::Gta6Game& game, vicex::Trainer& trainer) : game_(game), trainer_(trainer) {}

    void Frames(double ms) {
        for (double t = 0; t < ms; t += 16.0) {
            now_ += 16.0;
            trainer_.Tick(now_);
        }
    }
    void Do(vicex::Action action) {
        now_ += 16.0;
        trainer_.OnAction(action, now_);
        Frames(48);
    }
    // Moves the selection to the row labelled `label` on the open page.
    bool WalkTo(const std::string& label) {
        const vicex::Menu& menu = trainer_.GetMenu();
        const auto& items = menu.GetPage(menu.CurrentPageId()).items;
        for (std::size_t guard = 0; guard <= items.size() + 1; ++guard) {
            const auto* item = menu.SelectedItem();
            if (item != nullptr && item->label == label) return true;
            Do(vicex::Action::Down);
        }
        std::printf("  no row \"%s\" on this page\n", label.c_str());
        return false;
    }
    // --bench: `frames` frames at 60 a second, pressing Down every `pressEvery`
    // frames (0: never). Prints the time ViceX's thread spends per frame: the
    // menu's drawing calls (Tick) and GDI+ drawing them (Draw), only for the
    // frames that changed, as Present skips the rest.
    void Bench(const char* what, int frames, int pressEvery) {
        auto& screen = game_.Screen();
        using clock = std::chrono::steady_clock;
        double tick = 0, draw = 0, drawMax = 0;
        int changed = 0;
        long long pixels = 0;
        std::size_t commands = 0;
        for (int i = 0; i < frames; ++i) {
            now_ += 1000.0 / 60.0;
            if (pressEvery > 0 && i % pressEvery == 0) trainer_.OnAction(vicex::Action::Down, now_);
            const auto t0 = clock::now();
            trainer_.Tick(now_);
            const auto t1 = clock::now();
            tick += std::chrono::duration<double, std::milli>(t1 - t0).count();
            commands = std::max(commands, screen.CommandCount());
            if (!screen.ChangedForBench()) continue;
            if (pressEvery == 0 && changed < 4) std::printf("    changed: %s\n", screen.DiffForBench().c_str());
            ++changed;
            const auto t2 = clock::now();
            pixels = screen.DrawForBench();
            const double ms = std::chrono::duration<double, std::milli>(clock::now() - t2).count();
            draw += ms;
            drawMax = std::max(drawMax, ms);
        }
        std::printf("  %-8s tick %.2f ms/frame, %3d of %d frames changed, draw %.2f ms each (max %.2f), %zu commands, %lld px\n",
                    what, tick / frames, changed, frames, changed ? draw / changed : 0.0, drawMax, commands, pixels);
    }
    double Now() const { return now_; }
    void Home() {
        const vicex::Menu& menu = trainer_.GetMenu();
        if (!menu.IsOpen()) Do(vicex::Action::ToggleMenu);
        for (int i = 0; i < 12 && menu.CurrentPageId() != 0; ++i) Do(vicex::Action::Back);
        Frames(600);
    }

private:
    vicex::gta6::Gta6Game& game_;
    vicex::Trainer& trainer_;
    double now_ = 1000.0;
};

// Dusk over the sea, darker at the bottom: stands in for the game behind the menu.
bool WriteGradient(const fs::path& file, int width, int height) {
    namespace gp = Gdiplus;
    gp::Bitmap image(width, height, PixelFormat32bppARGB);
    {
        gp::Graphics g(&image);
        gp::LinearGradientBrush sky(gp::Point(0, 0), gp::Point(0, height), gp::Color(255, 52, 40, 92),
                                    gp::Color(255, 18, 22, 38));
        const gp::Color colors[] = {gp::Color(255, 46, 36, 88), gp::Color(255, 196, 98, 120), gp::Color(255, 240, 160, 110),
                                    gp::Color(255, 40, 60, 92), gp::Color(255, 14, 20, 34)};
        const gp::REAL stops[] = {0.0f, 0.38f, 0.52f, 0.56f, 1.0f};
        sky.SetInterpolationColors(colors, stops, 5);
        g.FillRectangle(&sky, 0, 0, width, height);
        // A few buildings on the skyline.
        gp::SolidBrush city(gp::Color(255, 22, 24, 40));
        const int base = height * 56 / 100;
        int x = 0, seed = 7;
        while (x < width) {
            seed = seed * 1103515245 + 12345;
            const int w = width / 40 + ((seed >> 16) & 0x3F);
            const int h = height / 30 + ((seed >> 8) & 0xFF) * height / 900;
            g.FillRectangle(&city, x, base - h, w, h + 2);
            x += w + width / 200;
        }
    }
    CLSID png{};
    UINT count = 0, size = 0;
    gp::GetImageEncodersSize(&count, &size);
    std::vector<BYTE> buffer(size);
    auto* codecs = reinterpret_cast<gp::ImageCodecInfo*>(buffer.data());
    gp::GetImageEncoders(count, size, codecs);
    for (UINT i = 0; i < count; ++i) {
        if (std::wstring(codecs[i].MimeType) == L"image/png") png = codecs[i].Clsid;
    }
    return image.Save(file.wstring().c_str(), &png, nullptr) == gp::Ok;
}

// The data folder's settings.ini with menu.style set to `look`.
void SetLook(const fs::path& data, int look) {
    std::ifstream in(data / "settings.ini");
    std::stringstream kept;
    std::string line;
    while (std::getline(in, line)) {
        if (line.rfind("menu.style=", 0) == 0 || line.rfind("menu.style_", 0) == 0) continue;
        kept << line << "\n";
    }
    in.close();
    std::ofstream(data / "settings.ini", std::ios::trunc) << kept.str() << "menu.style=" << look
                                                          << "\nmenu.style_aurora=1\nmenu.style_sidebar=1\n";
}

// Whether the next start on this data folder shows the welcome screen.
void SetWelcome(const fs::path& data, bool on) {
    std::ifstream in(data / "settings.ini");
    std::stringstream kept;
    std::string line;
    while (std::getline(in, line)) {
        if (line.rfind("menu.welcome", 0) != 0) kept << line << "\n";
    }
    in.close();
    std::ofstream(data / "settings.ini", std::ios::trunc) << kept.str() << "menu.welcome=" << (on ? 0 : 2) << "\n";
}

void BenchWelcome(const fs::path& data, int width, int height) {
    SetWelcome(data, true);
    const std::atomic<bool> stop{false};
    struct Playing final : vicex::gta6::Gta6Game {
        using Gta6Game::Gta6Game;
        bool InPlay() override { return true; }
    } game(data, stop);
    game.Screen().UseFixedSize(width, height);
    vicex::Trainer trainer(game);
    Runner run(game, trainer);
    std::printf("Welcome screen\n");
    run.Frames(2400);
    run.Bench("coming in", 90, 0);
    run.Bench("still", 300, 0);
    SetWelcome(data, false);
}

// The text box, in the menu's language, as Set bank money, Set cash and Search ask for it.
void ShootTextBox(const fs::path& data, const fs::path& out, int width, int height) {
    std::error_code error;
    fs::create_directories(out, error);
    fs::path backdrop = out / "backdrop.png";
    if (!WriteGradient(backdrop, width, height)) backdrop.clear();
    const std::atomic<bool> stop{false};
    vicex::gta6::Gta6Game game(data, stop);
    game.Screen().UseFixedSize(width, height);
    vicex::Trainer trainer(game);
    Runner(game, trainer).Frames(100);  // the settings, and with them the language
    const auto tr = [](const char* text) { return vicex::gta6::Widen(vicex::lang::Tr(text)); };
    vicex::gta6::TextBox bank;
    bank.amount = true;
    bank.title = tr("Set bank money");
    bank.detail = tr("In the bank now") + L": $1,250,000";
    bank.hint = tr("The game only lets the bank go up");
    vicex::gta6::SaveTextBoxPng(bank, L"2500000", width, height, backdrop, out / "textbox-bank.png");
    bank.problem = [&](const std::wstring&) { return tr("The game only lets the bank go up: type more than you have"); };
    vicex::gta6::SaveTextBoxPng(bank, L"50000", width, height, backdrop, out / "textbox-bank-low.png");
    vicex::gta6::TextBox cash;
    cash.amount = true;
    cash.title = tr("Set cash");
    cash.detail = tr("In hand now") + L": $2,000";
    cash.hint = tr("Cash: from $1 to $20,000 (the game's most in hand)");
    vicex::gta6::SaveTextBoxPng(cash, L"500", width, height, backdrop, out / "textbox-cash.png");
    vicex::gta6::TextBox search;
    search.title = tr("Search ViceX");
    vicex::gta6::SaveTextBoxPng(search, L"god mode", width, height, backdrop, out / "textbox-search.png");
}

void FilmWelcome(const fs::path& data, const fs::path& out, int width, int height) {
    std::error_code error;
    fs::create_directories(out, error);
    fs::path backdrop = out / "backdrop.png";
    if (!WriteGradient(backdrop, width, height)) backdrop.clear();
    SetWelcome(data, true);
    const std::atomic<bool> stop{false};
    struct Playing final : vicex::gta6::Gta6Game {
        using Gta6Game::Gta6Game;
        bool InPlay() override { return true; }
    } game(data, stop);
    game.Screen().UseFixedSize(width, height);
    vicex::Trainer trainer(game);
    Runner run(game, trainer);
    run.Frames(2400);
    for (int i = 0; i < 80; ++i) {
        run.Frames(32);
        if (i == 60) trainer.OnAction(vicex::Action::ToggleMenu, run.Now());
        char name[32];
        std::snprintf(name, sizeof name, "f%03d.png", i);
        game.Screen().SavePng(out / name, {18, 22, 38, 255}, backdrop);
    }
    SetWelcome(data, false);
}

void BenchLooks(const fs::path& data, int width, int height) {
    const char* looks[] = {"Obsidian", "Hologram", "Aurora", "Sidebar"};
    std::printf("menu benchmark at %d x %d (ViceX's own thread, not the game's)\n", width, height);
    for (int look = 0; look < 4; ++look) {
        SetLook(data, look);
        const std::atomic<bool> stop{false};
        vicex::gta6::Gta6Game game(data, stop);
        game.ListEverything();
        game.ListVehicles();
        game.Screen().UseFixedSize(width, height);
        vicex::Trainer trainer(game);
        Runner run(game, trainer);
        run.Home();
        run.WalkTo("Player");
        run.Do(vicex::Action::Select);
        run.Frames(900);
        std::printf("%s\n", looks[look]);
        game.Screen().benchKinds_ = true;
        game.Screen().ChangedForBench();
        trainer.Tick(1e7);
        game.Screen().DrawForBench();
        game.Screen().KindsForBench();
        trainer.Tick(1e7 + 16);
        game.Screen().DrawForBench();
        std::printf("    one frame: %s\n", game.Screen().KindsForBench().c_str());
        game.Screen().benchKinds_ = false;
        run.Bench("still", 300, 0);
        run.Bench("moving", 300, 12);
        // A page with a picture for each row: every press reads and shrinks one.
        run.Home();
        for (const char* row : {"Vehicles", "Spawn vehicle", "Cars", "Sedans"}) {
            run.WalkTo(row);
            run.Do(vicex::Action::Select);
        }
        run.Frames(900);
        run.Bench("pictures", 300, 10);
    }
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    if (argc < 3) {
        std::printf("usage: vicex-menu-shots.exe <data folder> <out folder> [width height] [backdrop.png]\n");
        return 2;
    }
    const fs::path data = argv[1], out = argv[2];
    for (const auto& note : vicex::lang::LoadFolder(data / "lang")) std::printf("%s\n", note.c_str());
    const int width = argc >= 5 ? _wtoi(argv[3]) : 1920;
    const int height = argc >= 5 ? _wtoi(argv[4]) : 1080;
    std::error_code error;
    if (out.wstring().rfind(L"--", 0) != 0) fs::create_directories(out, error);

    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR gdiplus = 0;
    Gdiplus::GdiplusStartup(&gdiplus, &input, nullptr);
    if (out == "--welcome" && argc >= 4) {
        FilmWelcome(data, argv[3], argc >= 6 ? _wtoi(argv[4]) : 1280, argc >= 6 ? _wtoi(argv[5]) : 720);
        Gdiplus::GdiplusShutdown(gdiplus);
        return 0;
    }
    if (out == "--textbox" && argc >= 4) {
        ShootTextBox(data, argv[3], argc >= 6 ? _wtoi(argv[4]) : 1280, argc >= 6 ? _wtoi(argv[5]) : 720);
        Gdiplus::GdiplusShutdown(gdiplus);
        return 0;
    }
    if (out == "--bench") {
        const int w = argc >= 5 ? _wtoi(argv[3]) : 1920;
        const int h = argc >= 5 ? _wtoi(argv[4]) : 1080;
        BenchWelcome(data, w, h);
        BenchLooks(data, w, h);
        Gdiplus::GdiplusShutdown(gdiplus);
        return 0;
    }
    fs::path backdrop = argc >= 6 ? fs::path(argv[5]) : out / "backdrop.png";
    if (argc < 6 && !WriteGradient(backdrop, width, height)) backdrop.clear();

    using vicex::Action;
    const std::vector<Shot> shots{
        {"1-main", {}},
        {"2-player", {Walk("Player"), Press(Action::Select)}},
        {"3-vehicles", {Walk("Vehicles"), Press(Action::Select)}},
        {"4-world", {Walk("World"), Press(Action::Select), Press(Action::Down), Press(Action::Down)}},
        {"5-settings", {Walk("Settings"), Press(Action::Select), Press(Action::Down), Press(Action::Down),
                        Press(Action::Down)}},
        {"6-teleport", {Walk("Teleport"), Press(Action::Select)}},
        {"7-choice", {Walk("Settings"), Press(Action::Select)}},
        {"8-movement", {Walk("Player"), Press(Action::Select), Walk("Movement"), Press(Action::Select),
                        Press(Action::Down), Press(Action::Select)}},
        {"9-stays-in-save", {Walk("Player"), Press(Action::Select), Walk("Money"), Press(Action::Select), Walk("Add cash")}},
        {"10-save-copies", {Walk("Tools"), Press(Action::Select), Walk("Save copies"), Press(Action::Select), Walk("Copy my saves now")}},
        {"12-on-now", {Walk("Player"), Press(Action::Select), Walk("God mode"), Press(Action::Select), Press(Action::Back),
                       Walk("On now"), Press(Action::Select), Press(Action::Down)}},
        {"11-tools", {Walk("Tools"), Press(Action::Select), Walk("Last crash")}},
        {"13-rules", {Walk("Tools"), Press(Action::Select), Walk("Rules"), Press(Action::Select), Walk("When"), Press(Action::Right)}},
        {"14-add-ons", {Walk("Tools"), Press(Action::Select), Walk("Add-ons"), Press(Action::Select), Walk("Safety net")}},
        {"15-keys", {Walk("Settings"), Press(Action::Select), Walk("Keys"), Press(Action::Select), Press(Action::Down)}},
        {"16-picture", {Walk("Vehicles"), Press(Action::Select), Walk("Saved vehicles"), Press(Action::Select), Walk("Garage place")}},
        {"17-vehicle", {Walk("Vehicles"), Press(Action::Select), Walk("Spawn vehicle"), Press(Action::Select), Walk("Cars"), Press(Action::Select),
                        Walk("Supercars"), Press(Action::Select), Walk("Truffade Thrax")}},
    };

    int result = 0;
    {
        const std::atomic<bool> stop{false};
        // Your vehicle on its roof, for the prompt's picture.
        struct Rolled final : vicex::gta6::Gta6Game {
            using Gta6Game::Gta6Game;
            bool rolled = false, playing = false;
            bool InPlay() override { return playing || rolled || Gta6Game::InPlay(); }
            vicex::Moment Now() override {
                vicex::Moment now;
                now.known = now.inVehicle = now.onRoof = rolled;
                return now;
            }
        } game(data, stop);
        game.ListEverything();
        game.ListVehicles();
        game.Screen().UseFixedSize(width, height);
        vicex::Trainer trainer(game);
        Runner run(game, trainer);
        for (const Shot& shot : shots) {
            run.Home();
            for (const Step& step : shot.steps) {
                if (step.kind == Step::Kind::Press) run.Do(step.action);
                if (step.kind == Step::Kind::Walk) run.WalkTo(step.label);
                if (step.kind == Step::Kind::Wait) run.Frames(step.ms);
            }
            run.Frames(900);  // slides, fades and the highlight settle
            const fs::path file = out / (std::string(shot.name) + ".png");
            if (game.Screen().SavePng(file, {18, 22, 38, 255}, backdrop)) {
                std::printf("%s\n", file.string().c_str());
            } else {
                std::printf("couldn't write %s\n", file.string().c_str());
                result = 1;
            }
        }
        {
            // The welcome screen, on a start of its own.
            SetWelcome(data, true);
            vicex::Trainer fresh(game);
            Runner first(game, fresh);
            game.playing = true;
            first.Frames(5000);
            game.Screen().SavePng(out / "19-welcome.png", {18, 22, 38, 255}, backdrop);
            game.playing = false;
            SetWelcome(data, false);
        }
        // Over the game, with the menu closed.
        run.Home();
        run.Do(Action::ToggleMenu);
        run.Frames(4000);
        trainer.Wheel(true, 1, run.Now());
        run.Frames(300);
        game.Screen().SavePng(out / "17-wheel.png", {18, 22, 38, 255}, backdrop);
        trainer.Wheel(true, -1, run.Now());
        trainer.Wheel(false, -1, run.Now());
        run.Frames(4000);
        game.rolled = true;
        run.Frames(1500);
        game.Screen().SavePng(out / "18-prompt.png", {18, 22, 38, 255}, backdrop);
    }
    Gdiplus::GdiplusShutdown(gdiplus);
    return result;
}
