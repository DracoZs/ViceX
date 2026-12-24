// vicex-features: writes the list of ViceX's options, in every built-in
// language, from the menu itself (docs/v2, REQ-DOC-002).
//
//   vicex-features.exe <data folder> <out folder>
//   vicex-features.exe <data folder> --check-addons <folder>
//
// The second one checks that every line of the add-ons in a folder is an
// option of this menu with a value it has.
//
// The data folder is a payload's vicex\ folder (the menu images and data
// lists; missing ones only leave choices empty). It builds the real menu, the
// game's adapter included, without a game (Gta6Game::ListEverything), walks
// it from the main menu and writes <out>\FEATURES.md (English) and
// FEATURES.<fr|es|ru|zh|de>.md. What works on which host isn't here: that's
// docs/v2/08-compatibility.md.
#include <windows.h>

#include <objidl.h>  // GDI+ needs it, and WIN32_LEAN_AND_MEAN leaves it out

#include <gdiplus.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <set>
#include <string>

#include "core/AddOns.h"
#include "core/Lang.h"
#include "core/Menu.h"
#include "core/Trainer.h"
#include "core/Version.h"
#include "gta6/Gta6Game.h"

namespace {

struct Words {
    const char* code;  // file suffix; English has none
    const char* title;
    const char* intro;
    const char* toggle;
    const char* choice;
    const char* action;
};

// Columns in the order of lang::Language.
constexpr Words kWords[] = {
    {"", "ViceX features",
     "Every option in ViceX's menu, page by page, with its help line. Made from the menu itself by "
     "`tools/dev/vicex-features.cpp`: don't edit it by hand. Which options are verified on which host is in "
     "[docs/v2/08-compatibility.md](v2/08-compatibility.md).",
     "on/off", "choice", "action"},
    {"fr", "Fonctions de ViceX",
     "Toutes les options du menu de ViceX, page par page, avec leur ligne d'aide. Généré à partir du menu par "
     "`tools/dev/vicex-features.cpp` : ne pas modifier à la main. Les options vérifiées sur chaque hôte sont dans "
     "[docs/v2/08-compatibility.md](v2/08-compatibility.md).",
     "activable", "choix", "action"},
    {"es", "Funciones de ViceX",
     "Todas las opciones del menú de ViceX, página a página, con su línea de ayuda. Generado a partir del menú por "
     "`tools/dev/vicex-features.cpp`: no lo edites a mano. Qué opciones están verificadas en cada host está en "
     "[docs/v2/08-compatibility.md](v2/08-compatibility.md).",
     "activable", "selección", "acción"},
    {"ru", "Возможности ViceX",
     "Все опции меню ViceX по страницам, с их подсказкой. Создано из самого меню программой "
     "`tools/dev/vicex-features.cpp`: не редактируйте вручную. Какие опции проверены на каком хосте, смотрите в "
     "[docs/v2/08-compatibility.md](v2/08-compatibility.md).",
     "вкл/выкл", "выбор", "действие"},
    {"zh", "ViceX 功能",
     "ViceX 菜单中的所有选项，按页面列出，并附带帮助说明。由 `tools/dev/vicex-features.cpp` 根据菜单本身生成："
     "请勿手动编辑。各选项在哪些宿主上经过验证，请见 [docs/v2/08-compatibility.md](v2/08-compatibility.md)。",
     "开/关", "选择", "操作"},
    {"de", "ViceX-Funktionen",
     "Alle Optionen im Menü von ViceX, Seite für Seite, mit ihrer Hilfezeile. Aus dem Menü selbst erstellt von "
     "`tools/dev/vicex-features.cpp`: nicht von Hand bearbeiten. Welche Optionen auf welchem Host geprüft sind, steht in "
     "[docs/v2/08-compatibility.md](v2/08-compatibility.md).",
     "an/aus", "Auswahl", "Aktion"},
};

void WritePage(std::ofstream& out, const vicex::Menu& menu, int page, int depth, const Words& words,
               std::set<int>& seen, int& count) {
    const vicex::Page& p = menu.GetPage(page);
    const std::string hashes(static_cast<std::size_t>(std::min(depth + 1, 6)), '#');
    // Options first, then the page's submenus, each under its own heading.
    bool any = false;
    for (const auto& item : p.items) {
        if (item.type == vicex::ItemType::Submenu) continue;
        const char* kind = item.type == vicex::ItemType::Toggle   ? words.toggle
                           : item.type == vicex::ItemType::Choice ? words.choice
                                                                  : words.action;
        out << "- **" << vicex::lang::Tr(item.label) << "** (" << kind << ")";
        if (!item.help.empty()) out << ": " << vicex::lang::Tr(item.help);
        out << "\n";
        any = true;
        ++count;
    }
    if (any) out << "\n";
    for (const auto& item : p.items) {
        if (item.type != vicex::ItemType::Submenu || item.target < 0 || menu.IsDynamicPage(item.target)) continue;
        if (!seen.insert(item.target).second) continue;
        out << hashes << " " << vicex::lang::Tr(item.label) << "\n\n";
        WritePage(out, menu, item.target, depth + 1, words, seen, count);
    }
}

bool GoodStep(const vicex::Menu& menu, const std::string& key, const std::string& value) {
    const vicex::MenuItem* item = menu.FindItem(key);
    if (item == nullptr || item->type == vicex::ItemType::Submenu) {
        std::printf("  no such option: %s\n", key.c_str());
        return false;
    }
    if (item->type == vicex::ItemType::Action) return value.empty();
    if (item->type == vicex::ItemType::Toggle) return value == "on" || value == "off";
    if (std::find(item->options.begin(), item->options.end(), value) != item->options.end()) return true;
    std::printf("  %s has no \"%s\", only:", key.c_str(), value.c_str());
    for (const std::string& option : item->options) std::printf(" \"%s\"", option.c_str());
    std::printf("\n");
    return false;
}

int CheckAddOns(const vicex::Menu& menu, const std::filesystem::path& folder) {
    int bad = 0, files = 0;
    for (const auto& entry : std::filesystem::directory_iterator(folder)) {
        if (entry.path().extension() != L".txt") continue;
        std::ifstream in(entry.path(), std::ios::binary);
        const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        const vicex::AddOn addOn = vicex::ParseAddOn(text, "?");
        int wrong = static_cast<int>(addOn.problems.size()) + (addOn.steps.empty() ? 1 : 0);
        for (const std::string& problem : addOn.problems) std::printf("  %s\n", problem.c_str());
        for (const vicex::AddOnStep& step : addOn.steps) {
            using Kind = vicex::AddOnStep::Kind;
            if (step.kind == Kind::Set && !GoodStep(menu, step.key, step.value)) ++wrong;
            if (step.kind == Kind::Rule && !GoodStep(menu, step.rule.key, step.rule.value)) ++wrong;
        }
        std::printf("%s: %zu lines, %d wrong\n", addOn.name.c_str(), addOn.steps.size(), wrong);
        bad += wrong;
        ++files;
    }
    return bad == 0 && files > 0 ? 0 : 1;
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    if (argc < 3) {
        std::printf("usage: vicex-features.exe <data folder> <out folder> | --check-addons <folder>\n");
        return 2;
    }
    const std::filesystem::path data = argv[1], out = argv[2];
    std::error_code error;
    const bool check = out == L"--check-addons";
    if (check && argc < 4) return 2;
    if (!check) std::filesystem::create_directories(out, error);

    Gdiplus::GdiplusStartupInput input;
    ULONG_PTR gdiplus = 0;
    Gdiplus::GdiplusStartup(&gdiplus, &input, nullptr);
    int result = 0;
    {
        const std::atomic<bool> stop{false};
        vicex::gta6::Gta6Game game(data, stop);
        game.ListEverything();
        vicex::Trainer trainer(game);
        const vicex::Menu& menu = trainer.GetMenu();
        if (check) result = CheckAddOns(menu, argv[3]);
        for (int language = 0; !check && language < vicex::lang::kLanguageCount; ++language) {
            vicex::lang::Set(language);
            const Words& words = kWords[language];
            const std::string name = std::string("FEATURES") + (*words.code ? std::string(".") + words.code : "") + ".md";
            std::ofstream file(out / name, std::ios::binary | std::ios::trunc);
            file << "# " << words.title << " (" << vicex::kVersion << ")\n\n" << words.intro << "\n\n";
            std::set<int> seen{0};
            int count = 0;
            WritePage(file, menu, 0, 1, words, seen, count);
            if (!file) {
                std::printf("couldn't write %s\n", name.c_str());
                result = 1;
            } else {
                std::printf("%s: %d options\n", name.c_str(), count);
            }
        }
    }
    Gdiplus::GdiplusShutdown(gdiplus);
    return result;
}
