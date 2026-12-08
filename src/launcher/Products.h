// What the unified launcher manages: the launcher itself and one ViceX
// edition per game host (darner, larp). Everything product-specific lives
// here, so adding a host is one more entry in Products(). No Windows code.
//
// Releases come from GTA Hub (git.gtahub.st, a Gitea server): each product
// names the repository whose releases it follows, the tag prefix that marks
// its releases there, and the assets it can install from.
#pragma once

#include <string>
#include <vector>

namespace vicex::launcher {

enum class ProductId { Launcher, Darner, Larp };

struct HostInfo {
    std::string name;                         // "darner", for texts
    std::vector<std::string> exeNames;        // the host's process
    std::vector<std::string> modulePrefixes;  // the game image it maps once the game runs
    // Scripts the host's own instructions start the game with, tried in order,
    // relative to the host's folder ("series-x.cmd").
    std::vector<std::string> startScripts;
    // A file that marks the host's folder and where its version is written
    // (larp's BUILD.txt); empty when the version can't be read.
    std::string versionFile;
    std::string homePage;  // where players get the host; the launcher never downloads it
    // The host's own release list (GitHub's API for larp), read to tell
    // whether a newer host is out; empty when it has none the launcher reads.
    // Release pages must start with homePage. Tags with one of skipTags in
    // them are builds for other systems ("linux").
    std::string releasesApi;
    std::vector<std::string> skipTags;
};

struct Product {
    ProductId id;
    std::string key;          // "darner": state file keys and folder names
    std::string name;         // "ViceX for darner"
    std::string shortName;    // "Darner"
    std::string accentHex;    // the card's color, from the brand's section colors
    std::string repoOwner;    // GTA Hub repository the releases come from
    std::string repoName;
    std::string tagPrefix;    // "v" for "v1.1.0", "launcher-v" for "launcher-v2.0.0"
    // Asset names: "{v}" stands for the version without its "v".
    std::vector<std::string> assetPatterns;  // tried in order
    HostInfo host;            // empty for the launcher
};

const std::vector<Product>& Products();
const Product& ProductById(ProductId id);
const Product* ProductByKey(const std::string& key);

// The ViceX editions only (not the launcher), in display order.
std::vector<const Product*> Editions();

// Where release metadata comes from. Builds for players always use GTA Hub
// over HTTPS; a test build (VICEX_TEST_ENDPOINTS) may point at a local
// stand-in server instead.
std::string ReleasesApiBase();  // "https://git.gtahub.st/api/v1"
std::string ReleasesSiteBase();  // "https://git.gtahub.st"
// Whether `url` may be downloaded from: GTA Hub itself (or the test server).
bool IsTrustedReleaseUrl(const std::string& url);

// The asset name a pattern gives for a version.
std::string AssetName(const std::string& pattern, const std::string& version);

}  // namespace vicex::launcher
