// Tests for the unified launcher's update system, without a network:
// versions (SemVer), JSON, SHA-256 and SHA256SUMS.txt, GTA Hub's release
// lists (Releases), and installing editions into real folders in a
// temporary directory (Installs): staging, keeping the player's files,
// refusing damaged packages, rolling back, adopting older folders.
// tests/update_integration_test.cpp covers downloads over HTTP.
#define _CRT_SECURE_NO_WARNINGS  // getenv, for an optional input
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <string>
#include <vector>

#include "launcher/HostReleases.h"
#include "launcher/Hosts.h"
#include "launcher/Installs.h"
#include "launcher/LauncherState.h"
#include "launcher/Json.h"
#include "launcher/PeFile.h"
#include "launcher/Products.h"
#include "launcher/Releases.h"
#include "launcher/SemVer.h"
#include "launcher/Sha256.h"
#include "launcher/Updater.h"
#include "test_zip.h"

using namespace vicex::launcher;
using namespace vicex::launcher::testing;
namespace fs = std::filesystem;

namespace {

int g_failures = 0;
int g_tests = 0;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #condition); \
            ++g_failures;                                                    \
        }                                                                    \
    } while (false)

Bytes B(const std::string& s) { return Bytes(s.begin(), s.end()); }

std::string Read(const fs::path& file) {
    std::ifstream in(file, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
}

void Write(const fs::path& file, const std::string& text) {
    fs::create_directories(file.parent_path());
    std::ofstream(file, std::ios::binary) << text;
}

fs::path Scratch(const std::string& name) {
    const fs::path dir = fs::temp_directory_path() / ("vicex-update-tests-" + name);
    std::error_code ec;
    fs::remove_all(dir, ec);
    fs::create_directories(dir);
    return dir;
}

// A payload as tools/make-launcher-payload.mjs packs it.
Bytes MakePayload(const std::string& coreText, const std::string& extraName = "", const std::string& extra = "",
                  bool listAll = true, const std::string& buildJson = "") {
    std::vector<std::pair<std::string, Bytes>> files = {
        {"vicex.dll", B("loader " + coreText)},
        {"vicex/vicex_core.dll", B("core " + coreText)},
        {"vicex/lang/es.txt", B("Spanish " + coreText)},
    };
    if (!extraName.empty()) files.push_back({extraName, B(extra)});
    if (!buildJson.empty()) files.push_back({"vicex/build.json", B(buildJson)});
    std::string sums;
    for (const auto& [name, data] : files) {
        if (!listAll && name == "vicex/lang/es.txt") continue;
        std::string windowsName = name;
        for (char& c : windowsName) c = c == '/' ? '\\' : c;
        sums += Sha256::Hex(data) + "  " + windowsName + "\r\n";
    }
    files.push_back({"vicex/SHA256SUMS.txt", B(sums)});
    return StoredZip(files);
}

void ComparesVersions() {
    ++g_tests;
    const auto v = [](const char* s) { return *SemVer::Parse(s); };
    CHECK(SemVer::Parse("1.1.0"));
    CHECK(SemVer::Parse("v1.0.3"));
    CHECK(SemVer::Parse("1.0.3-beta.4"));
    CHECK(SemVer::Parse("2.0.0+build.7"));
    CHECK(!SemVer::Parse("1.2"));
    CHECK(!SemVer::Parse("01.2.3"));
    CHECK(!SemVer::Parse("1.2.3 "));
    CHECK(!SemVer::Parse("1.2.3-"));
    CHECK(!SemVer::Parse("1.2.3-beta..1"));
    CHECK(!SemVer::Parse(""));
    CHECK(v("1.0.3-beta.4") < v("1.0.3"));
    CHECK(v("1.0.3-beta.2") < v("1.0.3-beta.10"));
    CHECK(v("1.0.3-alpha") < v("1.0.3-beta"));
    CHECK(v("1.0.3-beta") < v("1.0.3-beta.1"));
    CHECK(v("1.0.3") < v("1.1.0"));
    CHECK(v("1.9.9") < v("1.10.0"));
    CHECK(v("1.0.0") == v("v1.0.0+meta"));
    CHECK(v("1.0.3-beta.4").ToString() == "1.0.3-beta.4");
    CHECK(VersionFromTag("launcher-v2.0.0", "launcher-v")->ToString() == "2.0.0");
    CHECK(!VersionFromTag("launcher-v2.0.0", "v"));
    CHECK(VersionFromTag("v1.1.0", "v")->ToString() == "1.1.0");
    CHECK(!VersionFromTag("vv1.1.0", "v"));
    CHECK(!VersionFromTag("release-1", "v"));
}

void ReadsAndWritesJson() {
    ++g_tests;
    const auto j = ParseJson(R"({"a":[1,2.5,-3e2,true,false,null],"s":"é😀\n\"x\"","o":{}})");
    CHECK(j.has_value());
    CHECK(j->Get("a").Items().size() == 6);
    CHECK(j->Get("a").Items()[1].AsNumber() == 2.5);
    CHECK(j->Get("a").Items()[2].AsNumber() == -300.0);
    CHECK(j->Get("s").AsString() == "\xC3\xA9\xF0\x9F\x98\x80\n\"x\"");
    CHECK(j->Get("missing").IsNull());
    CHECK(j->Get("o").IsObject());
    // Round trip.
    const auto again = ParseJson(j->Dump());
    CHECK(again && again->Get("s").AsString() == j->Get("s").AsString());
    // Refused: broken, trailing text, too deep, control characters, bad numbers.
    for (const char* bad : {"{", "[1,]", "{\"a\":1}x", "\"a\nb\"", "01", "1.", "-", "[1 2]", "{'a':1}", "nul"}) {
        CHECK(!ParseJson(bad));
    }
    std::string deep(200, '[');
    deep += std::string(200, ']');
    CHECK(!ParseJson(deep));
    CHECK(ParseJson("\xEF\xBB\xBF[]"));  // a byte order mark is fine
}

void HashesWithSha256() {
    ++g_tests;
    CHECK(Sha256::Hex(B("")) == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    CHECK(Sha256::Hex(B("abc")) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    CHECK(Sha256::Hex(B("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq")) ==
          "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
    // A million a's, fed in odd pieces.
    Sha256 sha;
    const std::string chunk(997, 'a');
    std::size_t left = 1000000;
    while (left > 0) {
        const std::size_t n = left < chunk.size() ? left : chunk.size();
        sha.Add(chunk.data(), n);
        left -= n;
    }
    CHECK(Sha256::ToHex(sha.Finish()) == "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0");

    const auto sums = ParseSha256Sums(
        "BA7816BF8F01CFEA414140DE5DAE2223B00361A396177A9CB410FF61F20015AD  ViceX-1.1.0.exe\r\n"
        "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855 *vicex\\empty.txt\n"
        "nonsense line\n");
    CHECK(sums.size() == 2);
    CHECK(sums.at("ViceX-1.1.0.exe") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    CHECK(sums.count("vicex\\empty.txt") == 1);
    // The same name with two sums: the list can't be trusted.
    CHECK(ParseSha256Sums("ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad  a\n"
                          "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855  a\n")
              .empty());
}

std::string ReleaseJson(const std::string& tag, bool pre, const std::vector<std::string>& assets,
                        const std::string& host = "https://git.gtahub.st", bool draft = false) {
    std::string json = "{\"tag_name\":\"" + tag + "\",\"name\":\"ViceX " + tag + "\",\"body\":\"## New\\n- **Bold** thing\"," +
                       "\"prerelease\":" + (pre ? "true" : "false") + ",\"draft\":" + (draft ? "true" : "false") +
                       ",\"published_at\":\"2026-12-08T10:00:00Z\",\"html_url\":\"" + host +
                       "/Draco/ViceX-Larp/releases/tag/" + tag + "\",\"assets\":[";
    for (std::size_t i = 0; i < assets.size(); ++i) {
        if (i > 0) json += ",";
        json += "{\"name\":\"" + assets[i] + "\",\"size\":1000,\"browser_download_url\":\"" + host +
                "/Draco/ViceX-Larp/releases/download/" + tag + "/" + assets[i] + "\"}";
    }
    return json + "]}";
}

void PicksReleases() {
    ++g_tests;
    const std::string list = "[" +
                             ReleaseJson("v1.0.3-beta.2", true, {"ViceX-1.0.3-beta.2.exe", "SHA256SUMS.txt"}) + "," +
                             ReleaseJson("v1.1.0", false, {"ViceX-payload-1.1.0.zip", "ViceX-1.1.0.exe", "SHA256SUMS.txt"}) +
                             "," + ReleaseJson("v1.2.0-beta.1", true, {"ViceX-payload-1.2.0-beta.1.zip", "SHA256SUMS.txt"}) +
                             "," + ReleaseJson("launcher-v2.0.0", false, {"ViceX-Launcher-2.0.0.exe", "SHA256SUMS.txt"}) +
                             "," + ReleaseJson("v9.0.0", false, {"ViceX-payload-9.0.0.zip"}) +  // no sums: never
                             "," + ReleaseJson("v8.0.0", false, {"ViceX-payload-8.0.0.zip", "SHA256SUMS.txt"},
                                               "https://evil.example") +  // assets elsewhere: never
                             "," + ReleaseJson("v7.0.0", false, {"ViceX-payload-7.0.0.zip", "SHA256SUMS.txt"},
                                               "https://git.gtahub.st", true) +  // a draft: never
                             "]";
    int skipped = 0;
    const auto releases = ParseReleases(list, &skipped);
    CHECK(releases.has_value());
    CHECK(skipped == 1);  // the draft
    const Product& larp = ProductById(ProductId::Larp);
    const auto stable = PickOffer(larp, *releases, false);
    CHECK(stable && stable->version.ToString() == "1.1.0");
    CHECK(stable && stable->asset.name == "ViceX-payload-1.1.0.zip" && !stable->legacyExe);
    CHECK(stable && stable->sums.name == "SHA256SUMS.txt");
    const auto beta = PickOffer(larp, *releases, true);
    CHECK(beta && beta->version.ToString() == "1.2.0-beta.1");
    // On a beta already: betas are offered even with the option off.
    const auto tester = PickOffer(larp, *releases, false, SemVer::Parse("1.0.3-beta.4"));
    CHECK(tester && tester->version.ToString() == "1.2.0-beta.1");
    const auto launcher = PickOffer(ProductById(ProductId::Launcher), *releases, false);
    CHECK(launcher && launcher->version.ToString() == "2.0.0" && launcher->asset.name == "ViceX-Launcher-2.0.0.exe");
    // An older release with only the launcher exe is still installable.
    const auto old = ParseReleases("[" + ReleaseJson("v1.0.3", false, {"ViceX-1.0.3.exe", "SHA256SUMS.txt"}) + "]");
    const auto legacy = PickOffer(ProductById(ProductId::Darner), *old, false);
    CHECK(legacy && legacy->legacyExe && legacy->asset.name == "ViceX-1.0.3.exe");
    // Not a list, or not JSON: nothing.
    CHECK(!ParseReleases("{\"message\":\"Not found\"}"));
    CHECK(!ParseReleases("<html>maintenance</html>"));
    CHECK(ParseReleases("[]")->empty());
    // Notes as plain text.
    const std::string notes = NotesToText("# Title\n\n**Beta** with [a link](https://x)\n- one\n- `two`\n---\n> quote");
    CHECK(notes == "Title\n\nBeta with a link\n\xE2\x80\xA2 one\n\xE2\x80\xA2 two\n\nquote");
    CHECK(IsTrustedReleaseUrl("https://git.gtahub.st/Draco/ViceX-Larp/releases/download/v1/a.zip"));
    CHECK(!IsTrustedReleaseUrl("https://git.gtahub.st.evil.com/x"));
    CHECK(!IsTrustedReleaseUrl("http://git.gtahub.st/x"));
    CHECK(!IsTrustedReleaseUrl("https://git.gtahub.st/../x"));
    CHECK(!IsTrustedReleaseUrl("https://git.gtahub.st/a@b/x"));
}

void ChecksPayloads() {
    ++g_tests;
    Payload p;
    CHECK(OpenPayload(MakePayload("1.1.0", "", "", true, R"({"product":"larp","version":"1.1.0"})"), p).empty());
    CHECK(p.productKey == "larp" && p.version == "1.1.0");
    CHECK(p.files.size() == 5);
    CHECK(!OpenPayload(B("not a zip"), p).empty());
    // A file that doesn't match its sum.
    Bytes good = MakePayload("1.1.0");
    Bytes tampered = good;
    for (std::size_t i = 0; i + 4 < tampered.size(); ++i) {
        if (std::memcmp(&tampered[i], "core 1.1.0", 10) == 0) {
            tampered[i] = 'C';  // the CRC catches this first: damaged
            break;
        }
    }
    CHECK(!OpenPayload(tampered, p).empty());
    // A sum that doesn't match its file (CRC fine, list wrong).
    Bytes wrongSum = StoredZip({{"vicex.dll", B("a")},
                                {"vicex/vicex_core.dll", B("b")},
                                {"vicex/SHA256SUMS.txt", B(Sha256::Hex(B("x")) + "  vicex.dll\n" + Sha256::Hex(B("b")) +
                                                           "  vicex\\vicex_core.dll\n")}});
    CHECK(OpenPayload(wrongSum, p).find("doesn't match") != std::string::npos);
    // No trainer, no list, a manifest smuggled in, unsafe names.
    CHECK(!OpenPayload(StoredZip({{"vicex.dll", B("a")}}), p).empty());
    CHECK(!OpenPayload(StoredZip({{"vicex.dll", B("a")}, {"vicex/vicex_core.dll", B("b")}}), p).empty());
    CHECK(!OpenPayload(StoredZip({{"vicex.dll", B("a")}, {"vicex/vicex_core.dll", B("b")}, {"vicex-install.json", B("{}")}}),
                       p)
               .empty());
    CHECK(!OpenPayload(StoredZip({{"../evil.dll", B("a")}}), p).empty());
}

void InstallsKeepingThePlayersFiles() {
    ++g_tests;
    const fs::path root = Scratch("install");
    const fs::path home = root / "vicex-larp";
    Payload first;
    CHECK(OpenPayload(MakePayload("1.0"), first).empty());
    InstallResult r = InstallPayload(home, first, {"larp", "1.0.0", "v1.0.0"});
    CHECK(r.ok);
    CHECK(Read(home / "vicex" / "vicex_core.dll") == "core 1.0");
    InstallInfo info = InspectInstall(home);
    CHECK(info.present && info.hasManifest && info.productKey == "larp" && info.versionText == "1.0.0");
    CHECK(!fs::exists(home.string() + ".new"));

    // The player plays: settings, a log, a recording, an edited translation.
    Write(home / "vicex" / "settings.ini", "menu.open_key=3\n");
    Write(home / "vicex" / "vicex.log", "2026-12-08 03:17:45  ViceX 1.0.0 started (GTA VI)\n");
    Write(home / "vicex" / "probe" / "clock-1.bin", "recording");
    Write(home / "vicex" / "lang" / "es.txt", "my own fixes");

    Payload second;
    CHECK(OpenPayload(MakePayload("1.1"), second).empty());
    r = InstallPayload(home, second, {"larp", "1.1.0", "v1.1.0"});
    CHECK(r.ok);
    CHECK(r.keptUserFiles == 3);  // settings, log, recording
    CHECK(Read(home / "vicex" / "vicex_core.dll") == "core 1.1");
    CHECK(Read(home / "vicex" / "settings.ini") == "menu.open_key=3\n");
    CHECK(Read(home / "vicex" / "probe" / "clock-1.bin") == "recording");
    CHECK(Read(home / "vicex" / "lang" / "es.txt") == "Spanish 1.1");  // a payload file: replaced
    CHECK(InspectInstall(home).versionText == "1.1.0");
    CHECK(InspectInstall(home).hasBackup);
    CHECK(Read(home.string() + ".previous/vicex/vicex_core.dll") == "core 1.0");

    // Back to 1.0, with the newest settings.
    Write(home / "vicex" / "settings.ini", "menu.open_key=5\n");
    CHECK(RestorePrevious(home).empty());
    CHECK(Read(home / "vicex" / "vicex_core.dll") == "core 1.0");
    CHECK(Read(home / "vicex" / "settings.ini") == "menu.open_key=5\n");
    CHECK(!RestorePrevious(home).empty());  // nothing left to go back to
}

void LeavesTheFolderAloneWhenItFails() {
    ++g_tests;
    const fs::path root = Scratch("fail");
    const fs::path home = root / "vicex";
    Payload first;
    CHECK(OpenPayload(MakePayload("1.0"), first).empty());
    CHECK(InstallPayload(home, first, {"darner", "1.0.0", "v1.0.0"}).ok);

    // Something sits where the staging folder goes and isn't ours.
    Write(root / "vicex.new" / "someone-elses.txt", "keep me");
    Payload second;
    CHECK(OpenPayload(MakePayload("2.0"), second).empty());
    InstallResult r = InstallPayload(home, second, {"darner", "2.0.0", "v2.0.0"});
    CHECK(!r.ok && !r.error.empty());
    CHECK(Read(root / "vicex.new" / "someone-elses.txt") == "keep me");
    CHECK(Read(home / "vicex" / "vicex_core.dll") == "core 1.0");
    fs::remove_all(root / "vicex.new");

    // An interrupted install left its staging folder: cleaned up, then installed.
    Write(root / "vicex.new" / ".vicex-staging", "");
    Write(root / "vicex.new" / "vicex.dll", "half");
    r = InstallPayload(home, second, {"darner", "2.0.0", "v2.0.0"});
    CHECK(r.ok);
    CHECK(Read(home / "vicex" / "vicex_core.dll") == "core 2.0");

#ifdef _WIN32
    // A file of the folder held open without delete sharing, as a running
    // game holds the vicex.dll it loaded: the swap is refused, nothing changes.
    {
        std::ifstream held(home / "vicex.dll", std::ios::binary);  // MSVC opens without FILE_SHARE_DELETE
        Payload third;
        CHECK(OpenPayload(MakePayload("3.0"), third).empty());
        r = InstallPayload(home, third, {"darner", "3.0.0", "v3.0.0"});
        CHECK(!r.ok && r.inUse);
        CHECK(Read(home / "vicex" / "vicex_core.dll") == "core 2.0");
        CHECK(!fs::exists(root / "vicex.new"));
    }
#endif
}

void AdoptsOlderFolders() {
    ++g_tests;
    const fs::path root = Scratch("legacy");
    // A folder an older ViceX.exe unpacked: no manifest.
    const fs::path home = root / "vicex";
    Write(home / "vicex.dll", "loader");
    std::string core("....ViceX\0\0\0\0\0\0\0\0\0\0\0", 20);
    core += std::string("1.0.3-beta.4\0", 13);
    Write(home / "vicex" / "vicex_core.dll", core);
    Write(home / "vicex" / "SHA256SUMS.txt", Sha256::Hex(B("loader")) + "  vicex.dll\n");
    Write(home / "vicex" / "settings.ini", "x=1\n");
    InstallInfo info = InspectInstall(home);
    CHECK(info.present && !info.hasManifest);
    CHECK(info.versionText == "1.0.3-beta.4" && info.howKnown == "core");
    CHECK(info.productKey == "larp");  // a 1.0.3 beta
    CHECK(info.hasSettings);

    // Its log names the host it last ran in: that decides.
    Write(home / "vicex" / "vicex.log",
          "2026-12-08 00:27:58  loader: ViceX 1.0.3 loader in darner.exe (process 5524)\n"
          "2026-12-08 00:27:58  ViceX 1.0.3 started (GTA VI)\n");
    info = InspectInstall(home);
    CHECK(info.versionText == "1.0.3" && info.howKnown == "log");
    CHECK(info.productKey == "darner");
    std::string why;
    CHECK(GuessEdition(home, why) == "darner" && !why.empty());

    // Updating it keeps its settings and log; its old files are replaced.
    Payload payload;
    CHECK(OpenPayload(MakePayload("1.0.4"), payload).empty());
    const InstallResult r = InstallPayload(home, payload, {"darner", "1.0.4", "v1.0.4"});
    CHECK(r.ok);
    CHECK(Read(home / "vicex" / "settings.ini") == "x=1\n");
    CHECK(Read(home / "vicex" / "vicex.log").find("loader in darner.exe") != std::string::npos);
    CHECK(InspectInstall(home).hasManifest);

    // A fresh edition takes the other's settings once, never over its own.
    const fs::path other = root / "vicex-larp";
    CHECK(CopySettings(home, other));
    CHECK(Read(other / "vicex" / "settings.ini") == "x=1\n");
    CHECK(!CopySettings(home, other));
    CHECK(!InspectInstall(root / "nothing-here").present);
}

void ReadsPeResources() {
    ++g_tests;
    // The launcher built by this repository carries a payload (RCDATA 202)
    // and a version resource: read both from the file, without running it.
    const char* exe = std::getenv("VICEX_TEST_LAUNCHER_EXE");
    if (exe == nullptr) {
        std::printf("skip  PE resources: VICEX_TEST_LAUNCHER_EXE isn't set\n");
        return;
    }
    std::ifstream in(exe, std::ios::binary);
    const Bytes file((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    CHECK(ReadExeInfo(file).exe64);
    CHECK(!ReadExeInfo(file).fileVersion.empty());
    Bytes zip;
    CHECK(PayloadFromLegacyExe(file, zip).empty());
    Payload p;
    CHECK(OpenPayload(zip, p).empty());
    CHECK(!PayloadFromLegacyExe(B("MZ nope"), zip).empty());
}

// GTA Hub, faked: URLs answer what a test puts in.
class FakeHub final : public Http {
public:
    std::map<std::string, std::string> pages;      // GET url -> body (200)
    std::map<std::string, int> statuses;           // GET url -> status instead
    std::map<std::string, Bytes> files;            // download url -> bytes
    bool offline = false;
    int failDownloads = 0;                          // the next N downloads break halfway
    int gets = 0;
    int downloads = 0;

    HttpResponse Get(const std::string& url, std::uint64_t limit) override {
        ++gets;
        HttpResponse r;
        if (offline) {
            r.offline = true;
            r.error = "offline";
            return r;
        }
        if (statuses.count(url)) {
            r.status = statuses[url];
            return r;
        }
        const auto page = pages.find(url);
        if (page == pages.end()) {
            r.status = 404;
            return r;
        }
        if (page->second.size() > limit) return r;
        r.status = 200;
        r.body = page->second;
        return r;
    }

    DownloadResult Download(const std::string& url, const fs::path& file, std::uint64_t limit,
                            const Progress& progress) override {
        ++downloads;
        DownloadResult r;
        if (offline) {
            r.offline = true;
            return r;
        }
        const auto found = files.find(url);
        if (found == files.end()) {
            r.status = 404;
            return r;
        }
        if (found->second.size() > limit) return r;
        fs::path part = file;
        part += ".part";
        if (failDownloads > 0) {
            --failDownloads;
            Write(part, std::string(found->second.begin(), found->second.begin() + found->second.size() / 2));
            r.error = "connection reset";
            return r;
        }
        if (progress && !progress(found->second.size() / 2, found->second.size())) {
            r.cancelled = true;
            return r;
        }
        Write(file, std::string(found->second.begin(), found->second.end()));
        r.ok = true;
        r.status = 200;
        return r;
    }
};

const std::string kHub = "https://git.gtahub.st";

std::string Url(const std::string& repo, const std::string& tag, const std::string& name) {
    return kHub + "/Draco/" + repo + "/releases/download/" + tag + "/" + name;
}

std::string ReleaseEntry(const std::string& repo, const std::string& tag, bool pre,
                         const std::vector<std::pair<std::string, std::size_t>>& assets) {
    std::string json = "{\"tag_name\":\"" + tag + "\",\"name\":\"" + tag + "\",\"body\":\"notes\",\"prerelease\":" +
                       (pre ? "true" : "false") + ",\"draft\":false,\"published_at\":\"2026-12-08T10:00:00Z\"," +
                       "\"html_url\":\"" + kHub + "/Draco/" + repo + "/releases/tag/" + tag + "\",\"assets\":[";
    for (std::size_t i = 0; i < assets.size(); ++i) {
        if (i > 0) json += ",";
        json += "{\"name\":\"" + assets[i].first + "\",\"size\":" + std::to_string(assets[i].second) +
                ",\"browser_download_url\":\"" + Url(repo, tag, assets[i].first) + "\"}";
    }
    return json + "]}";
}

// Publishes a payload release of `repo` on the fake hub.
void Publish(FakeHub& hub, std::vector<std::string>& list, const std::string& repo, const std::string& version,
             const Bytes& payload, bool pre = false) {
    const std::string tag = "v" + version;
    const std::string name = "ViceX-payload-" + version + ".zip";
    const std::string sums = Sha256::Hex(payload) + "  " + name + "\n";
    hub.files[Url(repo, tag, name)] = payload;
    hub.pages[Url(repo, tag, "SHA256SUMS.txt")] = sums;
    list.push_back(ReleaseEntry(repo, tag, pre, {{name, payload.size()}, {"SHA256SUMS.txt", sums.size()}}));
}

std::string Joined(const std::vector<std::string>& list) {
    std::string out = "[";
    for (std::size_t i = 0; i < list.size(); ++i) out += (i ? "," : "") + list[i];
    return out + "]";
}

std::string ListUrl(const std::string& repo) { return kHub + "/api/v1/repos/Draco/" + repo + "/releases?limit=50"; }

void UpdatesThroughGtaHub() {
    ++g_tests;
    const fs::path root = Scratch("updater");
    LauncherState state;
    FakeHub hub;
    Updater updater(hub, {root / "user", root / "downloads"}, state);
    updater.sleep = [](int) {};

    std::vector<std::string> larp, darner;
    Publish(hub, larp, "ViceX-Larp", "1.1.0", MakePayload("larp 1.1.0", "", "", true, R"({"product":"larp","version":"1.1.0"})"));
    Publish(hub, darner, "ViceX-darner", "1.0.4", MakePayload("darner 1.0.4"));
    hub.pages[ListUrl("ViceX-Larp")] = Joined(larp);
    hub.pages[ListUrl("ViceX-darner")] = Joined(darner);

    // Nothing installed: both offered.
    CheckOutcome check = updater.Check(true, 1000);
    CHECK(check.ok && !check.fromCache);
    CHECK(check.offers[ProductId::Larp] && check.offers[ProductId::Larp]->version.ToString() == "1.1.0");
    CHECK(check.offers[ProductId::Darner] && check.offers[ProductId::Darner]->version.ToString() == "1.0.4");
    CHECK(!check.offers[ProductId::Launcher]);  // no launcher release yet
    CHECK(hub.gets == 2);  // one list per repository, not per product
    CHECK(check.newReleases.empty());  // the first check only records

    // Installed; darner's settings would be copied to a fresh larp.
    Write(root / "user" / "vicex-darner" / "vicex" / "settings.ini", "menu.language=es\n");
    Write(root / "user" / "vicex-darner" / "vicex.dll", "x");
    Write(root / "user" / "vicex-darner" / "vicex" / "vicex_core.dll", "x");
    EditionResult r = updater.InstallEdition(ProductId::Larp, *check.offers[ProductId::Larp], {}, 1001);
    CHECK(r.ok);
    CHECK(Read(root / "user" / "vicex-larp" / "vicex" / "vicex_core.dll") == "core larp 1.1.0");
    CHECK(Read(root / "user" / "vicex-larp" / "vicex" / "settings.ini") == "menu.language=es\n");
    CHECK(updater.Inspect(ProductId::Larp).versionText == "1.1.0");
    CHECK(!fs::exists(root / "downloads" / "v1.1.0"));  // the download is cleaned up
    CHECK(!state.activity.empty() && state.activity.front().kind == "installed");

    // A second check within ten minutes uses the cache; a forced one doesn't.
    hub.gets = 0;
    updater.Check(false, 1200);
    CHECK(hub.gets == 0);
    updater.Check(true, 1200);
    CHECK(hub.gets == 2);

    // A new larp release: announced once, offered over 1.1.0.
    Publish(hub, larp, "ViceX-Larp", "1.2.0", MakePayload("larp 1.2.0"));
    hub.pages[ListUrl("ViceX-Larp")] = Joined(larp);
    check = updater.Check(true, 2000);
    // One announcement for larp's and VODKA's editions, which follow the same releases.
    CHECK(check.newReleases.size() == 1);
    CHECK(!check.newReleases.empty() && check.newReleases[0] == "ViceX for larp and Vodka 1.2.0 is out on GTA Hub");
    CHECK(check.offers[ProductId::Vodka] && check.offers[ProductId::Vodka]->version.ToString() == "1.2.0");
    CHECK(check.offers[ProductId::Larp]->version.ToString() == "1.2.0");
    CHECK(updater.Check(true, 2001).newReleases.empty());

    // A download that breaks twice is retried and resumed; a third break gives up.
    hub.failDownloads = 2;
    hub.downloads = 0;
    r = updater.InstallEdition(ProductId::Larp, *check.offers[ProductId::Larp], {}, 2002);
    CHECK(r.ok && hub.downloads == 3);
    CHECK(Read(root / "user" / "vicex-larp" / "vicex" / "vicex_core.dll") == "core larp 1.2.0");

    // Tampered on the server: the checksum catches it, nothing changes.
    Publish(hub, larp, "ViceX-Larp", "1.3.0", MakePayload("larp 1.3.0"));
    hub.pages[ListUrl("ViceX-Larp")] = Joined(larp);
    hub.files[Url("ViceX-Larp", "v1.3.0", "ViceX-payload-1.3.0.zip")] = MakePayload("evil 1.3.0");
    check = updater.Check(true, 3000);
    r = updater.InstallEdition(ProductId::Larp, *check.offers[ProductId::Larp], {}, 3001);
    CHECK(!r.ok && r.error.find("checksum") != std::string::npos);
    CHECK(Read(root / "user" / "vicex-larp" / "vicex" / "vicex_core.dll") == "core larp 1.2.0");
    CHECK(!fs::exists(root / "downloads" / "v1.3.0" / "ViceX-payload-1.3.0.zip"));

    // The sums don't list the asset: refused before downloading anything.
    hub.pages[Url("ViceX-Larp", "v1.3.0", "SHA256SUMS.txt")] = Sha256::Hex(B("x")) + "  other.zip\n";
    hub.downloads = 0;
    r = updater.InstallEdition(ProductId::Larp, *check.offers[ProductId::Larp], {}, 3002);
    CHECK(!r.ok && hub.downloads == 0);

    // Cancelled from the window: nothing changes.
    hub.files[Url("ViceX-Larp", "v1.3.0", "ViceX-payload-1.3.0.zip")] = MakePayload("larp 1.3.0");
    hub.pages[Url("ViceX-Larp", "v1.3.0", "SHA256SUMS.txt")] =
        Sha256::Hex(MakePayload("larp 1.3.0")) + "  ViceX-payload-1.3.0.zip\n";
    r = updater.InstallEdition(ProductId::Larp, *check.offers[ProductId::Larp],
                               [](InstallStep, std::uint64_t, std::uint64_t) { return false; }, 3003);
    CHECK(!r.ok && r.cancelled);
    CHECK(Read(root / "user" / "vicex-larp" / "vicex" / "vicex_core.dll") == "core larp 1.2.0");

    // A larp package offered as darner's: refused.
    std::vector<std::string> wrong;
    Publish(hub, wrong, "ViceX-darner", "2.0.0", MakePayload("larp 2", "", "", true, R"({"product":"larp","version":"2.0.0"})"));
    hub.pages[ListUrl("ViceX-darner")] = Joined(wrong);
    check = updater.Check(true, 4000);
    r = updater.InstallEdition(ProductId::Darner, *check.offers[ProductId::Darner], {}, 4001);
    CHECK(!r.ok && r.error.find("not for darner") != std::string::npos);

    // GTA Hub down, or no internet: the last lists still show, and it says so.
    hub.statuses[ListUrl("ViceX-Larp")] = 503;
    check = updater.Check(true, 5000);
    CHECK(!check.ok && check.fromCache && check.error.find("503") != std::string::npos);
    CHECK(check.offers[ProductId::Larp].has_value());
    hub.offline = true;
    check = updater.Check(true, 5001);
    CHECK(!check.ok && check.offline && check.fromCache);
    // Offline in the middle of an update: an error that says so.
    r = updater.InstallEdition(ProductId::Larp, *check.offers[ProductId::Larp], {}, 5002);
    CHECK(!r.ok && r.offline);
    hub.offline = false;

    // A list GTA Hub garbled: not trusted, the cache is kept.
    hub.statuses.erase(ListUrl("ViceX-Larp"));
    hub.pages[ListUrl("ViceX-Larp")] = "<html>Bad gateway</html>";
    check = updater.Check(true, 6000);
    CHECK(!check.ok && check.fromCache);
}

void MigratesOlderFolders() {
    ++g_tests;
    const fs::path root = Scratch("migrate");
    LauncherState state;
    FakeHub hub;
    Updater updater(hub, {root, root / "downloads"}, state);
    // Nothing to adopt.
    CHECK(updater.MigrateOlderInstalls(10).empty());
    CHECK(state.migrated);

    LauncherState state2;
    Updater updater2(hub, {root, root / "downloads"}, state2);
    Write(root / "vicex" / "vicex.dll", "loader");
    Write(root / "vicex" / "vicex" / "vicex_core.dll", "core");
    Write(root / "vicex" / "vicex" / "settings.ini", "x=1\n");
    Write(root / "vicex" / "vicex" / "vicex.log", "2026-12-08 03:17:44  loader: ViceX 1.0.3-beta.4 loader in larp.exe (process 1)\n"
                                                  "2026-12-08 03:17:45  ViceX 1.0.3-beta.4 started (GTA VI)\n");
    const std::string said = updater2.MigrateOlderInstalls(20);
    CHECK(said.find("ViceX for larp") != std::string::npos);
    CHECK(updater2.HomeFor(ProductId::Larp) == root / "vicex");
    CHECK(updater2.Inspect(ProductId::Larp).versionText == "1.0.3-beta.4");
    CHECK(Read(root / "vicex" / "vicex" / "settings.ini") == "x=1\n");  // untouched
    CHECK(!state2.activity.empty() && state2.activity.front().kind == "migrated");
    // Only once.
    CHECK(updater2.MigrateOlderInstalls(30).empty());
}

void RemembersState() {
    ++g_tests;
    const fs::path root = Scratch("state");
    LauncherState st;
    st.settings.includeBetas = true;
    st.settings.larpScript = "series-s.cmd";
    st.installs["larp"] = "C:/Users/Player/vicex";
    st.cache["Draco/ViceX-Larp"] = CachedList{42, "[]"};
    for (int i = 0; i < 60; ++i) st.AddActivity(i, "release", "larp", "news " + std::to_string(i));
    st.AddActivity(99, "release", "larp", "news 59");  // the same news again: once
    CHECK(st.activity.size() == kMaxActivity);
    CHECK(st.activity.front().text == "news 59" && st.activity.front().at == 99);
    CHECK(SaveState(root / "launcher.json", st));
    const LauncherState back = LoadState(root / "launcher.json");
    CHECK(back.settings.includeBetas && back.settings.larpScript == "series-s.cmd");
    CHECK(back.installs.at("larp") == "C:/Users/Player/vicex");
    CHECK(back.cache.at("Draco/ViceX-Larp").fetchedAt == 42);
    CHECK(back.activity.size() == kMaxActivity);
    // A damaged file: defaults, and the damaged one kept aside.
    Write(root / "launcher.json", "{broken");
    const LauncherState fresh = LoadState(root / "launcher.json");
    CHECK(fresh.settings.checkOnStart && fresh.installs.empty());
    CHECK(fs::exists(root / "launcher.json.damaged"));
}

void FindsHosts() {
    ++g_tests;
    const fs::path root = Scratch("hosts");
    const HostInfo& larp = ProductById(ProductId::Larp).host;
    const HostInfo& darner = ProductById(ProductId::Darner).host;
    // larp as its zip unpacks: Larp\bin\larp.exe, the scripts, BUILD.txt.
    const fs::path larpFolder = root / "Games" / "GTA VI" / "Larp";
    Write(larpFolder / "bin" / "larp.exe", "exe");
    Write(larpFolder / "series-x.cmd", "@echo off");
    Write(larpFolder / "series-s.cmd", "@echo off");
    Write(larpFolder / "BUILD.txt", "LarpCity v1.2.5-rc.1 - Windows NVIDIA (UPDATE) - PRE-RELEASE\r\nOfficial...\r\n");
    // darner from its repository: Play-Darner.cmd at the top.
    const fs::path darnerFolder = root / "Games" / "GTA VI" / "darner";
    Write(darnerFolder / "Play-Darner.cmd", "@echo off");
    // darner from its FULL zip (December 2026 on): larp's layout.
    const fs::path darnerFull = root / "Other" / "Darner";
    Write(darnerFull / "series-x.cmd", "@echo off");
    Write(darnerFull / "series-s.cmd", "@echo off");
    Write(darnerFull / "bin" / "darner.exe", "exe");
    // darner as its releases go: darner.exe beside the game's own exe, no script.
    const fs::path dump = root / "Dump" / "GTA VI" / "gta";  // deeper than darnerFull
    Write(dump / "game_scarlett_master.exe", "game");
    Write(dump / "darner.exe", "exe");
    // Look-alikes that aren't hosts.
    Write(root / "Games" / "notlarp" / "series-x.cmd", "no exe");
    Write(root / "Dump" / "nodarner" / "game_scarlett_master.exe", "game, no darner");
    Write(root / "Dump" / "nogame" / "darner.exe", "darner, no game");

    CHECK(IsHostFolder(larp, larpFolder));
    CHECK(!IsHostFolder(larp, root / "Games" / "notlarp"));
    CHECK(HostFolderFromExe(larp, larpFolder / "bin" / "larp.exe") == larpFolder);
    const HostInstall found = SearchHost(larp, {root});
    CHECK(found.found && found.folder == larpFolder);
    CHECK(found.version == "LarpCity v1.2.5-rc.1" && found.build.empty());
    // A build named only in BUILD.txt's words (larp's stable releases).
    Write(larpFolder / "BUILD.txt", "LarpCity v1.3.0 - Windows AMD (FULL)\r\n");
    const HostInstall amd = DescribeHost(larp, larpFolder);
    CHECK(amd.version == "LarpCity v1.3.0" && amd.build == "amd");
    Write(larpFolder / "BUILD.txt", "LarpCity v1.3.1-arc-rc.4 - Windows Intel Arc [Test] (UPDATE)\r\n");
    CHECK(DescribeHost(larp, larpFolder).build == "arc");
    CHECK(found.startScript.filename() == "series-x.cmd");
    CHECK(DescribeHost(larp, larpFolder, "series-s.cmd").startScript.filename() == "series-s.cmd");
    const HostInstall d = SearchHost(darner, {root / "Games"});
    CHECK(d.found && d.folder == darnerFolder && d.version.empty());
    CHECK(SearchHost(darner, {root}).folder == darnerFull);  // the shallower one
    CHECK(DescribeHost(darner, darnerFolder).startScript.filename() == "Play-Darner.cmd");
    CHECK(IsHostFolder(darner, darnerFull));
    CHECK(DescribeHost(darner, darnerFull).startScript.filename() == "series-x.cmd");
    CHECK(HostFolderFromExe(darner, darnerFull / "bin" / "darner.exe") == darnerFull);
    // The release's darner.exe starts the game itself, with DARNER_TRAINER
    // so the controller page for ViceX's menu is there.
    CHECK(IsHostFolder(darner, dump));
    const HostInstall bare = SearchHost(darner, {root / "Dump"});
    CHECK(bare.found && bare.folder == dump && bare.startScript == dump / "darner.exe");
    CHECK(HostFolderFromExe(darner, dump / "darner.exe") == dump);
    CHECK(!IsHostFolder(darner, root / "Dump" / "nodarner"));
    CHECK(!IsHostFolder(darner, root / "Dump" / "nogame"));
    CHECK(!IsHostFolder(larp, dump));
    bool trainer = false;
    for (const auto& [name, value] : darner.startEnv) trainer = trainer || (name == "DARNER_TRAINER" && value == "1");
    CHECK(trainer);
    // Each host's scripts in the other's folder don't make it theirs.
    CHECK(!IsHostFolder(darner, larpFolder));
    CHECK(!IsHostFolder(larp, darnerFull));
    CHECK(!IsHostFolder(darner, root / "Games" / "notlarp"));
    CHECK(!SearchHost(larp, {root / "Games" / "notlarp"}).found);
    CHECK(!SearchHost(larp, {root}, 1).found);  // deeper than allowed
}

// The hosts' own releases: what larp's GitHub list says is newest, and
// whether the larp on this PC is behind. The list is shaped like GitHub's
// (the newest larp at the time: 1.2.6-rc.1, with a Linux build beside it).
void ReadsHostReleases() {
    ++g_tests;
    const HostInfo& larp = ProductById(ProductId::Larp).host;
    CHECK(HostVersionFromText("LarpCity v1.2.6-rc.1").has_value());
    CHECK(HostVersionFromText("LarpCity v1.2.6-rc.1")->ToString() == "1.2.6-rc.1");
    CHECK(HostVersionFromText("LarpCity 1.2.4")->ToString() == "1.2.4");
    CHECK(!HostVersionFromText("LarpCity").has_value());
    CHECK(!HostVersionFromText("").has_value());

    auto rel = [](const std::string& tag, bool pre, const std::string& url, bool draft = false) {
        return "{\"tag_name\":\"" + tag + "\",\"name\":\"" + tag + "\",\"draft\":" + (draft ? "true" : "false") +
               ",\"prerelease\":" + (pre ? "true" : "false") + ",\"published_at\":\"2026-12-08T05:44:22Z\",\"html_url\":\"" +
               url + "\"}";
    };
    const std::string page = "https://github.com/larpcity/larp/releases/tag/";
    const std::string list = "[" + rel("v1.2.6-linux-rc.1", true, page + "v1.2.6-linux-rc.1") + "," +
                             rel("v1.2.6-rc.1", true, page + "v1.2.6-rc.1") + "," + rel("v1.2.5", true, page + "v1.2.5") +
                             "," + rel("v1.2.4", false, page + "v1.2.4") + "," + rel("v9.9.9", false, page + "v9.9.9", true) +
                             "]";
    const auto installed = HostVersionFromText("LarpCity v1.2.6-rc.1");
    // The installed release candidate is the newest: not behind.
    const auto newest = NewestHostRelease(larp, list, false, installed);
    CHECK(newest && newest->tag == "v1.2.6-rc.1" && newest->pageUrl == page + "v1.2.6-rc.1");
    CHECK(newest && !(*installed < newest->version));
    // An older rc on the PC is behind it.
    const auto older = HostVersionFromText("LarpCity v1.2.5-rc.1");
    CHECK(newest && *older < newest->version);
    // A stable larp without betas only sees stable releases (drafts never).
    const auto stable = NewestHostRelease(larp, list, false, HostVersionFromText("LarpCity v1.2.4"));
    CHECK(stable && stable->tag == "v1.2.4");
    CHECK(NewestHostRelease(larp, list, true, HostVersionFromText("LarpCity v1.2.4"))->tag == "v1.2.6-rc.1");
    // A future release is picked up without anything hard-coded.
    const std::string later = "[" + rel("v1.2.7", false, page + "v1.2.7") + "," + rel("v1.2.6-rc.1", true, page + "v1.2.6-rc.1") + "]";
    const auto next = NewestHostRelease(larp, later, false, installed);
    CHECK(next && next->tag == "v1.2.7" && *installed < next->version);
    // Links off the release pages aren't kept; junk gives nothing.
    const auto odd = NewestHostRelease(larp, "[" + rel("v1.3.0", false, "https://example.com/larp") + "]", false);
    CHECK(odd && odd->pageUrl.empty());
    CHECK(!NewestHostRelease(larp, "{}", true).has_value());
    CHECK(!NewestHostRelease(larp, "not json", true).has_value());
    CHECK(!NewestHostRelease(larp, "[" + rel("nightly", false, page + "nightly") + "]", true).has_value());
    // One release list holds a build for each kind of graphics card: an
    // Intel Arc larp only sees Arc builds, NVIDIA's (no name in the tag)
    // only its own, and test builds never count.
    CHECK(HostVersionFromText("LarpCity v1.3.1-arc-rc.4 - Windows Intel Arc [Test]")->ToString() == "1.3.1-rc.4");
    CHECK(HostBuildFromText("LarpCity v1.3.1-arc-rc.4") == "arc");
    CHECK(HostBuildFromText("LarpCity v1.3.1-rc.4").empty());
    CHECK(HostBuildFromText("LarpCity v1.2.4-amd") == "amd");
    CHECK(HostVersionFromText("LarpCity v1.2.4-amd")->ToString() == "1.2.4");
    CHECK(HostBuildFromText("LarpCity").empty());
    const std::string builds =
        "[" + rel("v1.3.1-rc.4", true, page + "v1.3.1-rc.4") + "," + rel("v1.3.1-linux-rc.4", true, page + "v1.3.1-linux-rc.4") +
        "," + rel("v1.3.1-arc-rc.4", true, page + "v1.3.1-arc-rc.4") + "," + rel("v1.3.1-amd-rc.4", true, page + "v1.3.1-amd-rc.4") +
        "," + rel("v1.3.1-rc.3-test1", true, page + "v1.3.1-rc.3-test1") + "," + rel("v1.3.1-arc-rc.3", true, page + "v1.3.1-arc-rc.3") +
        "," + rel("v1.3.0", false, page + "v1.3.0") + "," + rel("v1.2.4-amd", false, page + "v1.2.4-amd") + "]";
    const std::string arcText = "LarpCity v1.3.1-arc-rc.3 - Windows Intel Arc [Test] (UPDATE)";
    const auto arc = NewestHostRelease(larp, builds, false, HostVersionFromText(arcText), HostBuildFromText(arcText));
    CHECK(arc && arc->tag == "v1.3.1-arc-rc.4" && *HostVersionFromText(arcText) < arc->version);
    const auto arcNow = HostVersionFromText("LarpCity v1.3.1-arc-rc.4");
    CHECK(arc && !(*arcNow < arc->version));  // the newest Arc build isn't behind NVIDIA's
    const auto nvidia = NewestHostRelease(larp, builds, false, HostVersionFromText("LarpCity v1.3.1-rc.3"));
    CHECK(nvidia && nvidia->tag == "v1.3.1-rc.4");
    const auto stableNvidia = NewestHostRelease(larp, builds, false, HostVersionFromText("LarpCity v1.3.0"));
    CHECK(stableNvidia && stableNvidia->tag == "v1.3.0");
    const auto amdStable = NewestHostRelease(larp, builds, false, HostVersionFromText("LarpCity v1.2.4-amd"), "amd");
    CHECK(amdStable && amdStable->tag == "v1.2.4-amd");  // its rc only with betas on
    CHECK(NewestHostRelease(larp, builds, true, HostVersionFromText("LarpCity v1.2.4-amd"), "amd")->tag == "v1.3.1-amd-rc.4");
    CHECK(!NewestHostRelease(larp, "[" + rel("v1.3.1-rc.3-test1", true, page + "v1.3.1-rc.3-test1") + "]", true).has_value());
    // larp's stable v1.3.0 holds every build's zips under one tag: an AMD
    // larp on an rc is behind it, and Linux's is, but not Arc's.
    CHECK(HostBuildFromText("LarpCity v1.3.0 - Windows AMD (FULL)") == "amd");
    CHECK(HostBuildFromText("LarpCity v1.3.0 - Windows NVIDIA (FULL)").empty());
    CHECK(HostBuildFromText("LarpCity v1.3.0 - Linux / Proton (UPDATE)") == "linux");
    CHECK(HostBuildFromText("LarpCity v1.3.1-arc-rc.4 - Windows Intel Arc [Test] (UPDATE)") == "arc");
    auto withZips = [&](const std::string& tag, bool pre, const std::vector<std::string>& zips) {
        std::string r = rel(tag, pre, page + tag);
        std::string assets = ",\"assets\":[";
        for (std::size_t i = 0; i < zips.size(); ++i) assets += (i ? "," : "") + std::string("{\"name\":\"") + zips[i] + "\"}";
        return r.substr(0, r.size() - 1) + assets + "]}";
    };
    const std::string stableAll =
        "[" + withZips("v1.3.0", false, {"larp-v1.3.0-amd-windows-amd-FULL.zip", "larp-v1.3.0-linux-linux-UPDATE.zip",
                                          "larp-v1.3.0-windows-FULL.zip", "SHA256SUMS.txt"}) +
        "," + withZips("v1.3.0-amd-rc.2", true, {"larp-v1.3.0-amd-rc.2-windows-amd-FULL.zip"}) +
        "," + withZips("v1.3.0-arc-rc.1", true, {"larp-v1.3.0-arc-rc.1-windows-arc-FULL.zip"}) + "]";
    const auto amdRc = HostVersionFromText("LarpCity v1.3.0-amd-rc.2");
    const auto amdBehind = NewestHostRelease(larp, stableAll, false, amdRc, "amd");
    CHECK(amdBehind && amdBehind->tag == "v1.3.0" && *amdRc < amdBehind->version);
    CHECK(NewestHostRelease(larp, stableAll, false, HostVersionFromText("LarpCity v1.2.9"), "linux")->tag == "v1.3.0");
    CHECK(NewestHostRelease(larp, stableAll, false, HostVersionFromText("LarpCity v1.2.9"))->tag == "v1.3.0");
    const auto arcOnly = NewestHostRelease(larp, stableAll, true, HostVersionFromText("LarpCity v1.3.0-arc-rc.1"), "arc");
    CHECK(arcOnly && arcOnly->tag == "v1.3.0-arc-rc.1");  // v1.3.0 has no Arc zip
    // darner has no list the launcher reads.
    CHECK(HostReleasesUrl(ProductById(ProductId::Darner).host).empty());
    CHECK(HostReleasesUrl(larp).rfind("https://api.github.com/repos/larpcity/larp/releases", 0) == 0);
}

}  // namespace

void ReadsHostCrashLogs() {
    ++g_tests;
    const fs::path root = Scratch("crashlogs");
    const HostInfo& larp = ProductById(ProductId::Larp).host;
    const HostInfo& darner = ProductById(ProductId::Darner).host;
    // A crashes.log as larp writes it, not in time order: the first report is the newest.
    const std::string log =
        "unix time 1796908591, process 1900\r\n"
        "larp: host GPU failure: host GPU device removed\r\n"
        "\r\n"
        "unix time 1796651532, process 29244\r\n"
        "larp: unhandled exception 0xc0000005 at larp-image-b99f876b74d4a77f.dll+0x558f1ea (read 0x30008)\r\n"
        "  rax 0x0 rbx 0x283df0000\r\n"
        "  #0  larp-image-b99f876b74d4a77f.dll+0x558f1ea\r\n"
        "\r\n";
    const std::string newest = LastCrashReport(log);
    CHECK(newest.rfind("unix time 1796908591", 0) == 0);
    CHECK(newest.find("GPU device removed") != std::string::npos);
    CHECK(newest.find("29244") == std::string::npos);  // stops at the next report
    // In order, the last one; the game's upload lines are left out.
    const std::string inOrder =
        "unix time 100, process 1\n"
        "darner: unhandled exception 0xc0000005 at a.dll+0x10\n"
        "\n"
        "unix time 200, process 2\n"
        "darner: unhandled exception 0xc0000005 at b.dll+0x20\n"
        "title said: crash upload queued\n"
        "  #0  b.dll+0x20\n";
    const std::string last = LastCrashReport(inOrder);
    CHECK(last.rfind("unix time 200, process 2\r\n", 0) == 0);
    CHECK(last.find("b.dll+0x20") != std::string::npos);
    CHECK(last.find("title said") == std::string::npos);
    CHECK(last.find("a.dll") == std::string::npos);
    CHECK(LastCrashReport(inOrder, 2).find("#0") == std::string::npos);  // at most two lines
    CHECK(LastCrashReport("").empty());
    CHECK(LastCrashReport("no reports here\nnor unix time 5 mid-line\n").empty());

    // Where they are: the host's folder, or %LOCALAPPDATA%\<host> (darner's).
    const fs::path larpFolder = root / "Larp";
    const fs::path local = root / "Local";
    CHECK(HostCrashLogs(larp, larpFolder, local).empty());
    Write(larpFolder / "data" / "7952987A" / "crashes.log", log);
    const auto larpLogs = HostCrashLogs(larp, larpFolder, local);
    CHECK(larpLogs.size() == 1 && larpLogs[0] == larpFolder / "data" / "7952987A" / "crashes.log");
    Write(local / "darner" / "data" / "7952987A" / "crashes.log", inOrder);
    const auto darnerLogs = HostCrashLogs(darner, root / "Dump", local);
    CHECK(darnerLogs.size() == 1 && darnerLogs[0] == local / "darner" / "data" / "7952987A" / "crashes.log");
    CHECK(HostCrashLogs(darner, root / "Dump", fs::path()).empty());
}

// VODKA (skuza-oss/vodka), larp's fork, as an edition of its own: its folder
// (vodka.exe beside vodka-launcher.exe), its version (the launcher's version
// resource), its data folders (launcher-config.json), its release list, and
// the larp payload it runs.
void TreatsVodkaAsAThirdHost() {
    ++g_tests;
    const fs::path root = Scratch("vodka");
    const Product& vodkaProduct = ProductById(ProductId::Vodka);
    const HostInfo& vodka = vodkaProduct.host;
    const HostInfo& larp = ProductById(ProductId::Larp).host;
    const HostInfo& darner = ProductById(ProductId::Darner).host;

    // Three editions, VODKA last, with a key and a folder of its own.
    const auto editions = Editions();
    CHECK(editions.size() == 3);
    CHECK(editions.size() == 3 && editions[2]->id == ProductId::Vodka);
    CHECK(ProductByKey("vodka") == &vodkaProduct);
    CHECK(vodka.exeNames == std::vector<std::string>{"vodka.exe"});
    CHECK(vodka.modulePrefixes == std::vector<std::string>{"larp-image-"});  // vodka.exe maps the game as larp does
    // It installs larp's payload, and one made for it; nothing else. larp's
    // and darner's editions still take only their own.
    CHECK(AcceptsPayload(vodkaProduct, "vodka"));
    CHECK(AcceptsPayload(vodkaProduct, "larp"));
    CHECK(!AcceptsPayload(vodkaProduct, "darner"));
    CHECK(AcceptsPayload(ProductById(ProductId::Larp), "larp"));
    CHECK(!AcceptsPayload(ProductById(ProductId::Larp), "vodka"));
    CHECK(!AcceptsPayload(ProductById(ProductId::Darner), "larp"));

    // The portable zip (or the installer): vodka.exe beside vodka-launcher.exe.
    const fs::path folder = root / "Games" / "vodka";
    Write(folder / "vodka.exe", "exe");
    Write(folder / "vodka-launcher.exe", "launcher, no version resource");
    Write(folder / "shader-replace" / "x.dxil", "shader");
    CHECK(IsHostFolder(vodka, folder));
    CHECK(!IsHostFolder(larp, folder));
    CHECK(!IsHostFolder(darner, folder));
    HostInstall h = DescribeHost(vodka, folder);
    CHECK(h.found);
    CHECK(h.startScript == folder / "vodka-launcher.exe");  // the player presses Play there
    CHECK(h.version.empty());                                 // no version resource in this stand-in
    // vodka.exe alone, or the launcher alone, isn't a VODKA folder.
    Write(root / "Other" / "exeonly" / "vodka.exe", "exe");
    Write(root / "Other" / "launcheronly" / "vodka-launcher.exe", "launcher");
    CHECK(!IsHostFolder(vodka, root / "Other" / "exeonly"));
    CHECK(!IsHostFolder(vodka, root / "Other" / "launcheronly"));
    // A larp folder isn't VODKA's either.
    const fs::path larpFolder = root / "Games" / "Larp";
    Write(larpFolder / "bin" / "larp.exe", "exe");
    Write(larpFolder / "series-x.cmd", "@echo off");
    CHECK(IsHostFolder(larp, larpFolder));
    CHECK(!IsHostFolder(vodka, larpFolder));
    const HostInstall found = SearchHost(vodka, {root});
    CHECK(found.found && found.folder == folder);
    CHECK(HostFolderFromExe(vodka, folder / "vodka.exe") == folder);

    // The version, from vodka-launcher.exe's version resource ("0.6.0.0" ->
    // "VODKA v0.6.0"): this repository's launcher stands in for it.
    if (const char* exe = std::getenv("VICEX_TEST_LAUNCHER_EXE")) {
        std::error_code ec;
        fs::copy_file(exe, folder / "vodka-launcher.exe", fs::copy_options::overwrite_existing, ec);
        CHECK(!ec);
        std::ifstream in(exe, std::ios::binary);
        const Bytes file((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        std::string want = ReadExeInfo(file).fileVersion;
        if (want.size() > 2 && want.compare(want.size() - 2, 2, ".0") == 0) want.resize(want.size() - 2);
        h = DescribeHost(vodka, folder);
        CHECK(h.version == "Vodka v" + want);
        CHECK(HostVersionFromText(h.version).has_value());
    } else {
        std::printf("skip  VODKA version resource: VICEX_TEST_LAUNCHER_EXE isn't set\n");
    }
    CHECK(HostVersionFromText("VODKA v0.6.0") == SemVer::Parse("0.6.0"));
    CHECK(HostBuildFromText("VODKA v0.6.0").empty());  // one build, NVIDIA's

    // Its data: where launcher-config.json says (the game folder's data, as
    // VODKA's launcher picks it), then its own folder, %LOCALAPPDATA%\larp
    // (vodka.exe run by hand) and %APPDATA%\app.skuza.vodka.
    const fs::path local = root / "Local";
    const fs::path roaming = root / "Roaming";
    const fs::path game = root / "Games" / "GTA VI";
    auto dirs = HostDataDirs(vodka, folder, local, roaming);
    CHECK(dirs.size() == 3);
    CHECK(dirs.size() == 3 && dirs[0] == folder / "data" && dirs[1] == local / "larp" / "data" &&
          dirs[2] == roaming / "app.skuza.vodka" / "data");
    std::string gameJson = game.u8string();
    for (std::size_t at = 0; (at = gameJson.find('\\', at)) != std::string::npos; at += 2) gameJson.insert(at, "\\");
    Write(roaming / "app.skuza.vodka" / "launcher-config.json",
          "{\"paths\":{\"gameDir\":\"" + gameJson + "\",\"larpExe\":\"\",\"dataDir\":\"\"}}");
    dirs = HostDataDirs(vodka, folder, local, roaming);
    CHECK(!dirs.empty() && dirs[0] == game / "data");
    CHECK(HostCrashLogs(vodka, folder, local, roaming).empty());
    Write(game / "data" / "7952987A" / "crashes.log", "unix time 5, process 9\nlarp: unhandled exception\n");
    const auto logs = HostCrashLogs(vodka, folder, local, roaming);
    CHECK(logs.size() == 1 && logs[0] == game / "data" / "7952987A" / "crashes.log");
    // A portable launcher-config.json beside the launcher wins, and its dataDir first.
    const fs::path chosen = root / "VodkaData";
    std::string chosenJson = chosen.u8string();
    for (std::size_t at = 0; (at = chosenJson.find('\\', at)) != std::string::npos; at += 2) chosenJson.insert(at, "\\");
    Write(folder / "launcher-config.json", "{\"paths\":{\"dataDir\":\"" + chosenJson + "\"}}");
    dirs = HostDataDirs(vodka, folder, local, roaming);
    CHECK(!dirs.empty() && dirs[0] == chosen);
    CHECK(std::find(dirs.begin(), dirs.end(), game / "data") == dirs.end());  // the %APPDATA% config isn't read then
    Write(folder / "launcher-config.json", "not json");
    CHECK(!HostDataDirs(vodka, folder, local, roaming).empty());  // a broken config is skipped
    // larp's and darner's data folders are as before.
    const auto larpDirs = HostDataDirs(larp, larpFolder, local, roaming);
    CHECK(larpDirs.size() == 2 && larpDirs[0] == larpFolder / "data" && larpDirs[1] == local / "larp" / "data");

    // Its releases: GitHub's list for skuza-oss/vodka, plain tags.
    CHECK(HostReleasesUrl(vodka) == "https://api.github.com/repos/skuza-oss/vodka/releases?per_page=20");
    const std::string list =
        "[{\"tag_name\":\"v0.6.0\",\"name\":\"VODKA v0.6.0\",\"draft\":false,\"prerelease\":false,"
        "\"published_at\":\"2026-12-11T23:18:26Z\",\"html_url\":\"https://github.com/skuza-oss/vodka/releases/tag/v0.6.0\","
        "\"assets\":[{\"name\":\"vodka-win64.zip\"},{\"name\":\"VODKA-Setup.exe\"}]},"
        "{\"tag_name\":\"v0.5.5\",\"name\":\"VODKA v0.5.5\",\"draft\":false,\"prerelease\":false,"
        "\"published_at\":\"2026-12-11T05:06:46Z\",\"html_url\":\"https://github.com/skuza-oss/vodka/releases/tag/v0.5.5\","
        "\"assets\":[{\"name\":\"vodka-win64.zip\"}]},"
        "{\"tag_name\":\"v0.7.0\",\"name\":\"draft\",\"draft\":true,\"prerelease\":false,"
        "\"published_at\":\"\",\"html_url\":\"https://github.com/skuza-oss/vodka/releases/tag/v0.7.0\",\"assets\":[]}]";
    const auto newest = NewestHostRelease(vodka, list, false, HostVersionFromText("VODKA v0.5.5"), "");
    CHECK(newest && newest->tag == "v0.6.0");
    CHECK(newest && newest->pageUrl == "https://github.com/skuza-oss/vodka/releases/tag/v0.6.0");

    // An older single-folder ViceX that last ran in VODKA is VODKA's.
    const fs::path old = root / "oldvicex";
    Write(old / "vicex" / "vicex.log",
          "12:00:00.000  ViceX 1.1.0 loader in larp.exe (process 1)\n12:10:00.000  ViceX 1.1.0 loader in vodka.exe (process 2)\n");
    std::string why;
    CHECK(GuessEdition(old, why) == "vodka");
    CHECK(why == "ViceX last ran in Vodka");
    Write(old / "vicex" / "vicex.log", "12:10:00.000  ViceX 1.1.0 loader in vodka.exe (process 2)\n12:20:00.000  ViceX 1.1.0 loader in larp.exe (process 3)\n");
    CHECK(GuessEdition(old, why) == "larp");
}

int main() {
    ComparesVersions();
    ReadsAndWritesJson();
    HashesWithSha256();
    PicksReleases();
    ChecksPayloads();
    InstallsKeepingThePlayersFiles();
    LeavesTheFolderAloneWhenItFails();
    AdoptsOlderFolders();
    ReadsPeResources();
    UpdatesThroughGtaHub();
    MigratesOlderFolders();
    RemembersState();
    FindsHosts();
    ReadsHostReleases();
    ReadsHostCrashLogs();
    TreatsVodkaAsAThirdHost();
    if (g_failures > 0) {
        std::printf("%d check(s) failed\n", g_failures);
        return 1;
    }
    std::printf("All update tests passed (%d groups)\n", g_tests);
    return 0;
}
