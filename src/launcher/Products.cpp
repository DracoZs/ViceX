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
        darner.host.startScripts = {"Play-Darner.cmd"};
        darner.host.versionFile = "";
        darner.host.homePage = "https://codefloe.com/TrustNo1/Darner";
        list.push_back(darner);

        Product larp;
        larp.id = ProductId::Larp;
        larp.key = "larp";
        larp.name = "ViceX for larp";
        larp.shortName = "LARP";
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

std::string AssetName(const std::string& pattern, const std::string& version) {
    std::string name = pattern;
    const std::size_t at = name.find("{v}");
    if (at != std::string::npos) name.replace(at, 3, version);
    return name;
}

}  // namespace vicex::launcher
