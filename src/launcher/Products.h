// What the unified launcher manages: the launcher itself and one ViceX
// edition per game host (darner, larp, VODKA). Everything product-specific lives
// here, so adding a host is one more entry in Products(). No Windows code.
//
// Releases come from GTA Hub (git.gtahub.st, a Gitea server): each product
// names the repository whose releases it follows, the tag prefix that marks
// its releases there, and the assets it can install from.
#pragma once

#include <string>
#include <utility>
#include <vector>

namespace vicex::launcher {

enum class ProductId { Launcher, Darner, Larp, Vodka };

struct HostInfo {
    std::string name;                         // "darner", for texts
    std::vector<std::string> exeNames;        // the host's process
    std::vector<std::string> modulePrefixes;  // the game image it maps once the game runs
    // Scripts the host's own instructions start the game with, tried in order,
    // relative to the host's folder ("series-x.cmd").
    std::vector<std::string> startScripts;
    // One of them that marks the host's folder even without the exe beside
    // it (darner built from source: Play-Darner.cmd); empty when the exe must
    // be there (larp's series-x.cmd alone could be any folder, even larp's for
    // darner).
    std::string sourceScript;
    // The game's own exe. A host exe right beside it marks the host's folder
    // and starts the game by itself, with no script: darner's releases are
    // one darner.exe put next to game_scarlett_master.exe. Empty: not so.
    std::string gameExe;
    // Variables set for a game the launcher starts, NAME and value: darner
    // maps the controller page ViceX's menu holds the pad with only when
    // DARNER_TRAINER=1 is in its environment (larp's launch.ps1 sets
    // LARP_TRAINER itself).
    std::vector<std::pair<std::string, std::string>> startEnv;
    // A file that marks the host's folder and where its version is written
    // (larp's BUILD.txt); empty when the version can't be read.
    std::string versionFile;
    // The host's own launcher, right beside its exe: what Launch opens (the
    // player presses Play there, as VODKA's launcher sets up the game's
    // settings and starts its exe), and with the exe, what marks the host's
    // folder. Empty: the host has none.
    std::string launcherExe;
    // A program whose version resource carries the host's version, when it
    // writes no version file (VODKA's launcher: 0.6.0), and the name shown
    // before it ("Vodka v0.6.0").
    std::string versionExe;
    std::string versionName;
    // Where the host keeps its data (crashes.log, saves) besides its folder:
    // folders under %LOCALAPPDATA% and %APPDATA%. Empty local: the host's name.
    std::string localDataDir;
    std::string roamingDataDir;
    // The host's launcher settings file (VODKA's launcher-config.json, beside
    // the launcher or under %APPDATA%\<roamingDataDir>), whose paths.dataDir
    // and paths.gameDir say where the game's data really is. Empty: none.
    std::string configFile;
    // Folders the host's installer uses, under %LOCALAPPDATA% ("VODKA"),
    // and the HKCU key whose InstallDir value it writes the chosen folder to
    // ("Software\\VODKA"), searched before the usual places.
    std::vector<std::string> installDirs;
    std::string installRegistryKey;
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
    // The product keys a payload's vicex/build.json may name for this
    // edition. Empty: only its own key. VODKA runs the same ViceX payload as
    // larp (both map the game as larp-image-*.dll), so it takes larp's too.
    std::vector<std::string> payloadKeys;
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

// Whether a payload whose build.json names `payloadKey` may be installed as
// `product`.
bool AcceptsPayload(const Product& product, const std::string& payloadKey);

// The asset name a pattern gives for a version.
std::string AssetName(const std::string& pattern, const std::string& version);

}  // namespace vicex::launcher
