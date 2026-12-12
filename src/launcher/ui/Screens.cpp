#include "launcher/ui/Screens.h"

#include <ctime>
#include <functional>
#include <string>
#include <vector>

#include "launcher/HostReleases.h"
#include "launcher/LauncherVersion.h"

namespace vicex::ui {

namespace fs = std::filesystem;
using launcher::CardState;
using launcher::EditionView;
using launcher::LauncherView;
using launcher::Notice;
using launcher::ProductId;

namespace {

// Example data for the screens. Made up: nothing here comes from a PC or
// from GTA Hub.
const char* kSampleNotes =
    "## Sample release notes\n"
    "These notes are example text for checking the launcher's screens.\n\n"
    "### Added\n"
    "- An example feature with a longer line that wraps onto a second line in the dialog.\n"
    "- Another example feature.\n\n"
    "### Fixed\n"
    "- An example fix.\n"
    "- Another example fix, also with enough words to wrap in a narrow window.\n\n"
    "### Checksums\n"
    "SHA256SUMS.txt lists the checksum of every file in this release.\n";

launcher::Offer MakeOffer(const launcher::Product& p, const std::string& version, bool pre) {
    launcher::Offer o;
    o.version = *launcher::SemVer::Parse(version);
    o.release.tag = p.tagPrefix + version;
    o.release.name = "ViceX " + version;
    o.release.body = kSampleNotes;
    o.release.prerelease = pre;
    o.release.publishedAt = "2026-12-08T12:00:00Z";
    o.release.pageUrl = launcher::ReleasesSiteBase() + "/" + p.repoOwner + "/" + p.repoName + "/releases/tag/" + o.release.tag;
    o.asset.name = p.id == ProductId::Launcher ? "ViceX-Launcher-" + version + ".exe" : "ViceX-payload-" + version + ".zip";
    o.asset.size = p.id == ProductId::Launcher ? 1400u * 1024u : 7900u * 1024u;
    o.asset.url = o.release.pageUrl;
    o.sums.name = "SHA256SUMS.txt";
    return o;
}

void Install(EditionView& e, const std::string& version, const std::string& how) {
    e.install.present = true;
    e.install.versionText = version;
    e.install.version = launcher::SemVer::Parse(version);
    e.install.howKnown = how;
    e.install.hasSettings = true;
    e.install.hasBackup = how == "manifest";
}

void Host(EditionView& e, const std::string& version, const std::string& script) {
    e.host.found = true;
    e.host.folder = fs::path("C:\\Games") / e.product->host.name;
    e.host.version = version;
    e.host.startScript = script.empty() ? fs::path() : e.host.folder / script;
    e.host.how = "found";
}

launcher::HostRelease SampleHostRelease(const std::string& tag, bool vodka = false) {
    launcher::HostRelease r;
    r.tag = tag;
    r.name = (vodka ? "Vodka " : "LarpCity ") + tag;
    r.version = *launcher::HostVersionFromText(tag);
    r.prerelease = tag.find('-') != std::string::npos;
    r.publishedAt = "2026-12-01T12:00:00Z";
    r.pageUrl = (vodka ? "https://github.com/skuza-oss/vodka/releases/tag/" : "https://github.com/larpcity/larp/releases/tag/") + tag;
    return r;
}

LauncherView BaseView(std::int64_t now) {
    LauncherView v;
    v.ready = true;
    v.checkedOnce = true;
    v.lastCheck = now - 180;
    for (const launcher::Product* p : launcher::Editions()) {
        EditionView e;
        e.id = p->id;
        e.product = p;
        e.install.home = fs::path("C:\\Users\\Player") / ("vicex-" + p->key);
        v.editions.push_back(e);
    }
    EditionView& darner = v.editions[0];
    EditionView& larp = v.editions[1];
    Install(darner, "1.1.0", "manifest");
    darner.offer = MakeOffer(*darner.product, "1.1.0", false);
    darner.state = CardState::UpToDate;
    Host(darner, "", "Play-Darner.cmd");
    Install(larp, "1.0.3-beta.4", "log");
    larp.offer = MakeOffer(*larp.product, "1.1.0", false);
    larp.state = CardState::UpdateAvailable;
    Host(larp, "LarpCity v1.2.6-rc.1", "series-x.cmd");
    larp.hostLatest = SampleHostRelease("v1.2.6-rc.1");
    EditionView& vodka = v.editions[2];
    Install(vodka, "1.1.0", "manifest");
    vodka.offer = MakeOffer(*vodka.product, "1.1.0", false);
    vodka.state = CardState::UpToDate;
    Host(vodka, "Vodka v0.6.0", "vodka-launcher.exe");
    vodka.hostLatest = SampleHostRelease("v0.6.0", true);
    v.launcherOffer = MakeOffer(launcher::ProductById(ProductId::Launcher), "9.9.0", false);
    v.launcherState = launcher::LauncherUpdateState::Available;
    v.settings.larpScript = "series-x.cmd";
    v.activity = {
        {now - 180, "release", "larp", "ViceX for larp 1.1.0 is out on GTA Hub"},
        {now - 3600, "loaded", "darner", "ViceX loaded into GTA VI (darner)"},
        {now - 3700, "launched", "darner", "Started darner (Play-Darner.cmd)"},
        {now - 90000, "updated", "darner", "ViceX for darner updated to 1.1.0"},
        {now - 200000, "migrated", "larp", "Found ViceX 1.0.3-beta.4 from an older launcher in vicex"},
    };
    v.notices = {
        {3, now - 180, Notice::Kind::Info, "2 updates available", "ViceX for larp 1.1.0, ViceX Launcher 9.9.0."},
        {2, now - 3600, Notice::Kind::Success, "ViceX is loaded", "ViceX for darner: Press F4 in story mode to open the menu (or the key set in its Settings)."},
        {1, now - 90000, Notice::Kind::Success, "Update installed", "ViceX for darner 1.1.0 is installed and checked. Your settings and files were kept."},
    };
    v.unread = 2;
    return v;
}

struct Shot {
    std::string name;
    Page page = Page::Home;
    std::function<void(LauncherView&)> edit;
    std::function<void(LauncherUi&)> setup;
};

}  // namespace

bool RenderView(const LauncherView& view, const fs::path& png, unsigned width, unsigned height, float scale, Page page) {
    Gfx gfx;
    if (!gfx.Init() || !gfx.BindImage(width, height, scale)) return false;
    LauncherUi ui(gfx, {}, {}, L"Player", launcher::kLauncherVersion);
    ui.SkipAnimations();
    ui.ShowPage(page);
    ui.Draw(view, 1000.0, static_cast<std::int64_t>(std::time(nullptr)));
    return gfx.SavePng(png.wstring());
}

int RenderScreens(const fs::path& folder) {
    std::error_code ec;
    fs::create_directories(folder, ec);
    const std::int64_t now = static_cast<std::int64_t>(std::time(nullptr));
    const std::vector<Shot> shots = {
        {"home", Page::Home, nullptr, nullptr},
        {"home-loading", Page::Home, [](LauncherView& v) {
             v.ready = false;
             v.checkedOnce = false;
             v.launcherOffer.reset();
             v.activity.clear();
         }, nullptr},
        {"home-checking", Page::Home, [](LauncherView& v) { v.checking = true; }, nullptr},
        {"home-busy", Page::Home, [now](LauncherView& v) {
             EditionView& larp = v.editions[1];
             larp.state = CardState::Downloading;
             larp.done = 3400u * 1024u;
             larp.total = 7900u * 1024u;
             EditionView& darner = v.editions[0];
             darner.run = launcher::RunState::Loaded;
             darner.runTitle = "ViceX is loaded";
             darner.runDetail = "Press F4 in story mode to open the menu (or the key set in its Settings).";
             v.launcherState = launcher::LauncherUpdateState::Downloading;
             v.launcherDone = 600u * 1024u;
             v.launcherTotal = 1400u * 1024u;
             (void)now;
         }, nullptr},
        {"home-offline", Page::Home, [](LauncherView& v) {
             v.offline = true;
             v.checkedOnce = false;
             v.checkError = "No connection to GTA Hub. Check your internet connection and try again.";
             for (EditionView& e : v.editions) e.offer.reset();
             v.editions[0].state = CardState::Installed;
             v.editions[1].install = {};
             v.editions[1].install.home = "C:\\Users\\Player\\vicex-larp";
             v.editions[1].state = CardState::NotInstalled;
             v.editions[1].host = {};
             v.launcherOffer.reset();
             v.launcherState = launcher::LauncherUpdateState::None;
         }, nullptr},
        {"home-error", Page::Home, [](LauncherView& v) {
             v.editions[1].state = CardState::Error;
             v.editions[1].error = "The download didn't match the release's SHA-256 sum, so nothing was installed.";
             v.editions[0].run = launcher::RunState::Waiting;
             v.editions[0].runTitle = "Waiting for the game";
             v.editions[0].runDetail = "Started darner (Play-Darner.cmd). ViceX loads by itself when the game opens.";
         }, nullptr},
        {"home-fresh", Page::Home, [](LauncherView& v) {
             for (EditionView& e : v.editions) {
                 const auto home = e.install.home;
                 e.install = {};
                 e.install.home = home;
                 e.state = CardState::NotInstalled;
                 e.host = {};
             }
             v.editions[1].offer.reset();
             v.editions[1].state = CardState::NotPublished;
             v.activity.clear();
             v.notices.clear();
             v.unread = 0;
             v.launcherOffer.reset();
             v.launcherState = launcher::LauncherUpdateState::None;
         }, nullptr},
        {"darner", Page::Darner, nullptr, nullptr},
        {"larp", Page::Larp, nullptr, nullptr},
        {"larp-nohost", Page::Larp, [](LauncherView& v) { v.editions[1].host = {}; }, nullptr},
        {"vodka", Page::Vodka, nullptr, nullptr},
        {"vodka-nohost", Page::Vodka, [](LauncherView& v) {
             v.editions[2].host = {};
             v.editions[2].install = {};
             v.editions[2].install.home = "C:\\Users\\Player\\vicex-vodka";
             v.editions[2].state = CardState::NotInstalled;
         }, nullptr},
        {"vodka-waiting", Page::Vodka, [](LauncherView& v) {
             v.editions[2].run = launcher::RunState::Waiting;
             v.editions[2].runTitle = "Waiting for the game";
             v.editions[2].runDetail = "Opened Vodka's launcher: press Play there. ViceX loads by itself when the game opens.";
         }, nullptr},
        {"larp-host-newer", Page::Larp, [](LauncherView& v) {
             v.editions[1].hostLatest = SampleHostRelease("v1.2.7");
             v.editions[1].hostNewer = true;
         }, nullptr},
        {"home-host-newer", Page::Home, [](LauncherView& v) {
             v.editions[1].hostLatest = SampleHostRelease("v1.2.7");
             v.editions[1].hostNewer = true;
         }, nullptr},
        {"settings", Page::Settings, nullptr, nullptr},
        {"support", Page::Support, nullptr, nullptr},
        {"dialog-install", Page::Home, nullptr, [](LauncherUi& ui) { ui.ShowInstallDialog(ProductId::Larp); }},
        {"dialog-notes", Page::Darner, nullptr, [](LauncherUi& ui) { ui.ShowNotesDialog(ProductId::Darner); }},
        {"dialog-launcher", Page::Home, nullptr, [](LauncherUi& ui) { ui.ShowLauncherDialog(); }},
        {"welcome", Page::Home, [](LauncherView& v) { v.welcomed = false; }, nullptr},
        {"welcome-fresh", Page::Home, [](LauncherView& v) {
             v.welcomed = false;
             for (EditionView& e : v.editions) {
                 const auto home = e.install.home;
                 e.install = {};
                 e.install.home = home;
                 e.state = CardState::NotInstalled;
             }
             v.editions[0].host = {};
         }, nullptr},
        {"check-result", Page::Home, nullptr, [](LauncherUi& ui) { ui.ShowCheckResult(); }},
        {"check-uptodate", Page::Home, [](LauncherView& v) {
             v.editions[1].install.versionText = "1.1.0";
             v.editions[1].install.version = launcher::SemVer::Parse("1.1.0");
             v.editions[1].state = CardState::UpToDate;
             v.launcherOffer.reset();
             v.launcherState = launcher::LauncherUpdateState::None;
         }, [](LauncherUi& ui) { ui.ShowCheckResult(); }},
        {"notifications", Page::Home, nullptr, [](LauncherUi& ui) { ui.ShowNotifications(true); }},
        {"toasts", Page::Home, nullptr, [now](LauncherUi& ui) {
             ui.AddToasts({{10, now, Notice::Kind::Success, "Update installed",
                            "ViceX for larp 1.1.0 is installed and checked. Your settings and files were kept."},
                           {11, now, Notice::Kind::Warning, "You're offline",
                            "No connection to GTA Hub. The releases shown are from the last check."}},
                          999.0);
         }},
    };
    struct Size {
        unsigned w, h;
        float scale;
        const char* tag;
    };
    const Size sizes[] = {{1200, 760, 1.0f, "1200x760"}, {960, 620, 1.0f, "960x620"}, {1600, 900, 1.5f, "1600x900@150"}};
    int written = 0;
    for (const Size& size : sizes) {
        for (const Shot& shot : shots) {
            // The big sizes only for the main pages.
            if (size.w != 1200 && shot.name != "home" && shot.name != "larp" && shot.name != "vodka" && shot.name != "settings" &&
                shot.name != "support" && shot.name != "dialog-install" && shot.name != "welcome") {
                continue;
            }
            LauncherView view = BaseView(now);
            if (shot.edit) shot.edit(view);
            Gfx gfx;
            if (!gfx.Init() || !gfx.BindImage(size.w, size.h, size.scale)) return 2;
            LauncherUi ui(gfx, {}, {}, L"Player", launcher::kLauncherVersion);
            ui.SkipAnimations();
            ui.SetInstallInfo(L"Installed for this user (Start menu, Apps)");
            ui.ShowPage(shot.page);
            ui.Draw(view, 998.0, now);  // lays out the page so dialogs know where things are
            if (shot.setup) shot.setup(ui);
            ui.Draw(view, 1000.0, now);
            const fs::path file = folder / (shot.name + "-" + size.tag + ".png");
            if (!gfx.SavePng(file.wstring())) return 3;
            ++written;
        }
    }
    return written > 0 ? 0 : 4;
}

}  // namespace vicex::ui
