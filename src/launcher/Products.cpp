#include "launcher/Products.h"

#include <cstdlib>

namespace vicex::launcher {

const std::vector<Product>& Products() {
    static const std::vector<Product> products = [] {
        std::vector<Product> list;

        Product launcher;
        launcher.id = ProductId::Launcher;
        launcher.key = "launcher";
        launcher.name = "ViceX Launcher";
        launcher.shortName = "Launcher";
        launcher.accentHex = "#7F77DD";
        launcher.repoOwner = "Draco";
        launcher.repoName = "ViceX-Larp";
        launcher.tagPrefix = "launcher-v";
        launcher.assetPatterns = {"ViceX-Launcher-{v}.exe"};
        list.push_back(launcher);

        Product darner;
        darner.id = ProductId::Darner;
        darner.key = "darner";
        darner.name = "ViceX for darner";
        darner.shortName = "Darner";
        darner.accentHex = "#378ADD";  // the brand's Teleport blue
        darner.repoOwner = "Draco";
        darner.repoName = "ViceX-darner";
        darner.tagPrefix = "v";
        // The payload zip of the unified launcher's releases; before it,
        // releases shipped a launcher exe with the payload inside.
        darner.assetPatterns = {"ViceX-payload-{v}.zip", "ViceX-{v}.exe"};
        darner.host.name = "darner";
        darner.host.exeNames = {"darner.exe"};
        darner.host.modulePrefixes = {"darner-image-"};
        // darner's releases: one darner.exe beside game_scarlett_master.exe,
        // started by itself. Its FULL zip: Darner\series-x.cmd, series-s.cmd
        // and bin\darner.exe, as larp's; built from source: Play-Darner.cmd.
        darner.host.startScripts = {"series-x.cmd", "series-s.cmd", "Play-Darner.cmd"};
        darner.host.sourceScript = "Play-Darner.cmd";
        darner.host.gameExe = "game_scarlett_master.exe";
        darner.host.startEnv = {{"DARNER_TRAINER", "1"}};
        darner.host.versionFile = "";
        darner.host.homePage = "https://git.gtahub.st/TrustNo1/Darner/releases";
        list.push_back(darner);

        Product larp;
        larp.id = ProductId::Larp;
        larp.key = "larp";
        larp.name = "ViceX for larp";
        larp.shortName = "LarpCity";
        larp.accentHex = "#C15CE0";  // the brand's Partner orchid
        larp.repoOwner = "Draco";
        larp.repoName = "ViceX-Larp";
        larp.tagPrefix = "v";
        larp.assetPatterns = {"ViceX-payload-{v}.zip", "ViceX-{v}.exe"};
        larp.host.name = "larp";
        larp.host.exeNames = {"larp.exe"};
        larp.host.modulePrefixes = {"larp-image-"};
        larp.host.startScripts = {"series-x.cmd", "series-s.cmd"};
        larp.host.versionFile = "BUILD.txt";
        larp.host.homePage = "https://github.com/larpcity/larp/releases";
        larp.host.releasesApi = "https://api.github.com/repos/larpcity/larp/releases?per_page=20";
        larp.host.skipTags = {"linux", "macos", "mac-"};
        list.push_back(larp);

        // VODKA (github.com/skuza-oss/vodka): skuza's fork of larp, a build of
        // its own. Its release is vodka.exe and vodka-launcher.exe in one
        // folder (the portable zip, or the installer's %LOCALAPPDATA%\VODKA),
        // no start scripts and no BUILD.txt: the player presses Play in
        // vodka-launcher.exe, which sets the game's settings and runs
        // "vodka.exe run <game> --execute". vodka.exe maps the game as
        // larp-image-<hash>.dll like larp, so the same ViceX payload runs in
        // it; its own folder keeps its settings apart from larp's. It has no
        // controller page for trainers (no LARP_TRAINER): the core holds the
        // pad through vodka.exe's XInputGetState instead (gta6/XInputPadHold.h).
        Product vodka;
        vodka.id = ProductId::Vodka;
        vodka.key = "vodka";
        vodka.name = "ViceX for Vodka";
        vodka.shortName = "Vodka";
        vodka.accentHex = "#1D9E75";  // the brand's Vehicles teal
        vodka.repoOwner = "Draco";
        vodka.repoName = "ViceX-Larp";
        vodka.tagPrefix = "v";
        vodka.assetPatterns = {"ViceX-payload-{v}.zip", "ViceX-{v}.exe"};
        vodka.payloadKeys = {"vodka", "larp"};
        vodka.host.name = "Vodka";
        vodka.host.exeNames = {"vodka.exe"};
        vodka.host.modulePrefixes = {"larp-image-"};
        vodka.host.launcherExe = "vodka-launcher.exe";
        vodka.host.versionExe = "vodka-launcher.exe";
        vodka.host.versionName = "Vodka";
        // Run by itself, vodka.exe keeps larp's %LOCALAPPDATA%\larp\data; its
        // launcher uses <game folder>\data when there is one, else
        // %APPDATA%\app.skuza.vodka\data (launcher-config.json says which).
        vodka.host.localDataDir = "larp";
        vodka.host.roamingDataDir = "app.skuza.vodka";
        vodka.host.configFile = "launcher-config.json";
        vodka.host.installDirs = {"VODKA"};
        vodka.host.installRegistryKey = "Software\\VODKA";  // its installer's InstallDir
        vodka.host.homePage = "https://github.com/skuza-oss/vodka/releases";
        vodka.host.releasesApi = "https://api.github.com/repos/skuza-oss/vodka/releases?per_page=20";
        list.push_back(vodka);
        return list;
    }();
    return products;
}

const Product& ProductById(ProductId id) {
    for (const Product& p : Products()) {
        if (p.id == id) return p;
    }
    return Products().front();
}

const Product* ProductByKey(const std::string& key) {
    for (const Product& p : Products()) {
        if (p.key == key) return &p;
    }
    return nullptr;
}

std::vector<const Product*> Editions() {
    std::vector<const Product*> list;
    for (const Product& p : Products()) {
        if (p.id != ProductId::Launcher) list.push_back(&p);
    }
    return list;
}

namespace {

std::string TestBase() {
#ifdef VICEX_TEST_ENDPOINTS
    // Test builds only: a local stand-in for GTA Hub, e.g. http://127.0.0.1:8765
#ifdef _MSC_VER
    char* base = nullptr;
    std::size_t length = 0;
    std::string out;
    if (_dupenv_s(&base, &length, "VICEX_TEST_GTAHUB") == 0 && base != nullptr) out = base;
    std::free(base);
    if (!out.empty()) return out;
#else
    const char* base = std::getenv("VICEX_TEST_GTAHUB");
    if (base != nullptr && *base != '\0') return base;
#endif
#endif
    return {};
}

}  // namespace

std::string ReleasesSiteBase() {
    const std::string test = TestBase();
    return test.empty() ? "https://git.gtahub.st" : test;
}

std::string ReleasesApiBase() { return ReleasesSiteBase() + "/api/v1"; }

bool IsTrustedReleaseUrl(const std::string& url) {
    const std::string base = ReleasesSiteBase() + "/";
    if (url.size() <= base.size() || url.compare(0, base.size(), base) != 0) return false;
    // No tricks after the host: no credentials, no backslashes, no spaces.
    for (char c : url) {
        if (c == '\\' || c == ' ' || c == '@' || static_cast<unsigned char>(c) < 0x21) return false;
    }
    return url.find("/../") == std::string::npos;
}

bool AcceptsPayload(const Product& product, const std::string& payloadKey) {
    if (payloadKey == product.key) return true;
    for (const std::string& key : product.payloadKeys) {
        if (key == payloadKey) return true;
    }
    return false;
}

std::string AssetName(const std::string& pattern, const std::string& version) {
    std::string name = pattern;
    const std::size_t at = name.find("{v}");
    if (at != std::string::npos) name.replace(at, 3, version);
    return name;
}

}  // namespace vicex::launcher
