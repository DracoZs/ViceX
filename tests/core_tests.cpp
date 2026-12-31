// Tests for the game-independent core, using a fake game that records calls.
// Build and run with CMake: `ctest --test-dir build -C Release`.
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "core/Version.h"
#include "core/AutoTest.h"
#include "core/Brand.h"
#include "core/IGame.h"
#include "core/Lang.h"
#include "core/LangData.h"
#include "core/PadInput.h"
#include "core/Settings.h"
#include "core/Trainer.h"
#include "gta6/OverlayFrame.h"
#include "gta6/CrashReport.h"
#include "gta6/FpsCost.h"
#include "gta6/SafeStart.h"
#include "gta6/SaveGuard.h"
#include "gta6/Relationship.h"
#include "gta6/Temperament.h"

using namespace vicex;

namespace {

int g_failures = 0;
int g_tests = 0;

#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            std::printf("FAILED %s:%d: %s\n", __FILE__, __LINE__, #condition); \
            ++g_failures;                                                       \
        }                                                                       \
    } while (false)

bool g_manyCars = false;  // FakeGame's catalog: 45 cars instead of two
bool g_kinds = false;     // FakeGame's catalog: kinds with subkinds ("Cars/Sedans")

class FakeGame final : public IGame {
public:
    explicit FakeGame(std::string savedSettings = {}, std::vector<GameOption> own = {}, std::vector<GamePage> pages = {})
        : storage(std::move(savedSettings)), ownOptions(std::move(own)), ownPages(std::move(pages)) {}

    int sounds = 0;  // the menu's sounds that were played
    void UiSound(vicex::UiSound) override { ++sounds; }
    bool HasUiSounds() const override { return true; }
    std::map<std::string, std::string> defaultKeys;  // what the host starts a key setting with
    std::string DefaultKey(const std::string& setting) override {
        const auto it = defaultKeys.find(setting);
        return it == defaultKeys.end() ? std::string() : it->second;
    }
    std::vector<std::string> labels;  // every label drawn since the last Clear()
    std::map<std::string, int> calls;  // how many times each function ran
    std::map<std::string, bool> flags;  // last on/off value each setter received
    int wantedLevel = 0;
    std::vector<std::string> spawned;
    bool inVehicle = false;
    bool lastVehicle = false;       // a vehicle the player left and can get back in
    float speed = 0.0f;
    brand::Rgba paint{};
    std::string plate;
    int lastHour = -1;
    std::string lastWeather;
    float timeScale = 1.0f;
    int gravity = 0;
    bool waypoint = false;
    Vec3 position{1.0f, 2.0f, 3.0f};
    std::string storage;
    int saves = 0;
    bool hasWallet = true;          // false: a character without story cash
    long long cash = 0;
    long long bank = 0;
    std::string partner;            // look id of the current partner, empty for none
    std::vector<std::string> animals;
    std::string scene;
    std::map<Icon, int> icons;  // icons drawn since the last Clear()
    std::vector<std::pair<float, float>> glowAt;  // centers of the neon's dots since the last Clear()
    std::array<float, 4> markAt{};  // where the header's logo mark was drawn: x, y, width, height
    bool answerText = true;     // false: the player cancels the text prompt
    std::string typedText;      // what the player "types" into it
    std::vector<std::string> announced;  // messages for screen readers
    std::vector<std::string> unsupported;  // option keys this "game" can't do yet
    bool imagesMissing = false;            // as if the ViceX image folder were missing
    std::vector<GameOption> ownOptions;    // options only this "game" offers
    std::vector<std::pair<std::string, int>> used;  // game options used, with their value

    std::vector<GamePage> ownPages;        // pages only this "game" has
    std::vector<GamePage> GamePages() override { return ownPages; }
    std::vector<GameOption> GameOptions() override { return ownOptions; }
    std::vector<Found> lists;  // what FindInLists looks through
    std::vector<std::uint64_t> usedFound;
    void PrepareSearch() override { ++calls["PrepareSearch"]; }
    std::vector<Found> FindInLists(const std::function<bool(const std::string&)>& matches, std::size_t most) override {
        std::vector<Found> found;
        for (const auto& thing : lists) {
            if (found.size() < most && matches(thing.label)) found.push_back(thing);
        }
        return found;
    }
    std::string UseFound(const Found& found) override {
        usedFound.push_back(found.id);
        return "Used it";
    }
    void SetGameOption(const std::string& key, bool on) override { Set("Game:" + key, on); }
    std::string UseGameOption(const std::string& key, int value) override {
        used.emplace_back(key, value);
        return key == "World/Rain" ? "Rain: " + std::to_string(value) : std::string();
    }

    bool Supports(const std::string& key) override {
        // With kinds, the spawner's rows stay only as the game keeps them.
        if (g_kinds) {
            for (const char* page : {"Cars/", "Sedans/", "SUVs/", "Boats/"}) {
                if (key.rfind(page, 0) == 0 && !OnSpawnerPage(VehicleCatalog(), key)) return false;
            }
        }
        return std::find(unsupported.begin(), unsupported.end(), key) == unsupported.end();
    }
    // Labels a choice gets once the game has read them.
    std::vector<std::pair<std::string, std::vector<std::string>>> newChoices;
    bool ChangedChoices(std::string& key, std::vector<std::string>& choices) override {
        if (newChoices.empty()) return false;
        key = newChoices.front().first;
        choices = newChoices.front().second;
        newChoices.erase(newChoices.begin());
        return true;
    }

    void Clear() {
        labels.clear();
        frameCalls.clear();
        drawn.clear();
        icons.clear();
        glowAt.clear();
        dim = 0.0f;
    }
    bool Drew(const std::string& text) const {
        for (const auto& label : labels) {
            if (label == text) return true;
        }
        return false;
    }
    int Count(const std::string& text) const {
        int count = 0;
        for (const auto& label : labels) count += label == text ? 1 : 0;
        return count;
    }
    bool DrewStartingWith(const std::string& prefix) const {
        for (const auto& label : labels) {
            if (label.rfind(prefix, 0) == 0) return true;
        }
        return false;
    }
    int Calls(const std::string& name) const {
        const auto it = calls.find(name);
        return it == calls.end() ? 0 : it->second;
    }
    bool Flag(const std::string& name) const {
        const auto it = flags.find(name);
        return it != flags.end() && it->second;
    }

    // Every drawing call since the last Clear(), with its arguments.
    std::string frameCalls;
    void Record(const char* what, float x, float y, float w, float h, brand::Rgba c, const std::string& text = {}) {
        char line[160];
        std::snprintf(line, sizeof line, "%s %.5f %.5f %.5f %.5f %d %d %d %d ", what, x, y, w, h, c.r, c.g, c.b, c.a);
        frameCalls += line + text + "\n";
    }
    void DrawBox(float x, float y, float w, float h, brand::Rgba c) override { Record("box", x, y, w, h, c); }
    void DimGame(float amount) override { dim = amount; }
    bool InFront() override { return inFront; }
    bool inFront = true;
    float dim = 0.0f;  // this frame's
    void DrawLabel(const std::string& text, float x, float y, float scale, brand::Rgba c, TextAlign align,
                   float rightEdge) override {
        Record("label", x, y, scale, rightEdge, c, text);
        labels.push_back(text);
        // Where it starts and where it may end (left-aligned text is cut at its right edge).
        const float width = MeasureLabel(text, scale);
        const float left = align == TextAlign::Right ? rightEdge - width : align == TextAlign::Center ? x - width / 2 : x;
        const float right = align == TextAlign::Left && rightEdge > x ? std::min(x + width, rightEdge) : left + width;
        spans[text] = {left, right};
        drawn.push_back({text, {left, right}});
    }
    float AspectRatio() override { return aspect; }
    float aspect = 16.0f / 9.0f;
    std::map<std::string, std::pair<float, float>> spans;  // each label's left and right, as last drawn
    std::vector<std::pair<std::string, std::pair<float, float>>> drawn;  // every label's, since the last Clear()
    float MeasureLabel(const std::string& text, float scale) override {
        return static_cast<float>(text.size()) * 0.006f * scale / 0.35f;
    }
    void DrawIcon(Icon icon, float x, float y, float w, float h, brand::Rgba c) override {
        Record("icon", x, y, w, h, c, std::to_string(static_cast<int>(icon)));
        ++icons[icon];
        if (icon == Icon::Glow) glowAt.emplace_back(x + w / 2.0f, y + h / 2.0f);
        if (icon == Icon::Mark) markAt = {x, y, w, h};
    }
    bool RequestText(const std::string&, std::string& text) override {
        ++calls["RequestText"];
        if (!answerText) return false;
        text = typedText;
        return true;
    }
    bool DrawHeaderImage(Header, float, float, float, float, brand::Rgba) override { return false; }
    bool HasIcon(Icon) override { return !imagesMissing; }
    void Announce(const std::string& text) override { announced.push_back(text); }
    bool AnnouncedContaining(const std::string& part) const {
        for (const auto& text : announced) {
            if (text.find(part) != std::string::npos) return true;
        }
        return false;
    }
    void BlockGameInputThisFrame() override {}
    void HideHudThisFrame() override { ++calls["HideHud"]; }

    void SetPlayerInvincible(bool on) override { Set("Invincible", on); }
    bool inPlay = true;  // false: a save is loading
    bool InPlay() override { return inPlay; }
    Moment moment;
    Moment Now() override {
        ++calls["Now"];
        return moment;
    }
    // For the self-test: the game's updates go on unless it's frozen.
    double updates = 0.0;
    bool frozen = false;
    std::vector<std::string> trouble;
    std::vector<std::pair<const char*, double>> Readings() override {
        if (!frozen) ++updates;
        return {{"updates", updates}, {"health", 1.0}, {"wanted", wantedLevel}, {"vehicle", inVehicle ? 1.0 : 0.0},
                {"x", position.x}, {"y", position.y}, {"z", position.z}, {"dead", moment.dead ? 1.0 : 0.0}, {"fps", 60.0}};
    }
    std::vector<std::string> TakeTrouble() override { return std::exchange(trouble, {}); }
    std::vector<std::pair<std::string, std::string>> addOnFiles;
    std::string clipboard;
    std::vector<std::string> traces;
    void Trace(const std::string& what) override { traces.push_back(what); }
    std::vector<std::pair<std::string, std::string>> ReadAddOns() override { return addOnFiles; }
    bool WriteAddOnFile(const std::string& name, const std::string& text) override {
        addOnFiles.emplace_back(name, text);
        return true;
    }
    bool hasClipboard = true;
    bool CopyText(const std::string& text) override {
        if (!hasClipboard) return false;
        clipboard = text;
        return true;
    }
    bool PasteText(std::string& text) override {
        text = clipboard;
        return !text.empty();
    }
    bool KeepsInSave(const std::string& key) override { return key == "Player/Add cash"; }
    std::vector<std::string> pictures, picturesDrawn;
    bool HasPicture(const std::string& name) override { return std::find(pictures.begin(), pictures.end(), name) != pictures.end(); }
    bool DrawPicture(const std::string& name, float, float, float, float, float) override {
        picturesDrawn.push_back(name);
        return true;
    }
    bool inScene = false;  // true: a cutscene
    bool InScene() override { return inScene; }
    int WantedLevel() override { return wantedLevel; }
    void SetWantedLevel(int level) override { wantedLevel = level; }
    void ClearWantedLevel() override { wantedLevel = 0; }
    void SuperJumpThisFrame() override { ++calls["SuperJump"]; }
    void SetFastRun(bool on) override { Set("FastRun", on); }
    void SetFastSwim(bool on) override { Set("FastSwim", on); }
    void RestoreStaminaThisFrame() override { ++calls["Stamina"]; }
    void SetNeverRagdoll(bool on) override { Set("NeverRagdoll", on); }
    void SetInvisible(bool on) override { Set("Invisible", on); }
    void ExplosiveMeleeThisFrame() override { ++calls["ExplosiveMelee"]; }
    void HealPlayer() override { ++calls["Heal"]; }
    void CleanPlayer() override { ++calls["CleanPlayer"]; }
    void SetUnlimitedBreath(bool on) override { Set("Breath", on); }
    void FlyThisFrame() override { ++calls["Fly"]; }
    void StopFlying() override { ++calls["StopFlying"]; }
    bool AddCash(int amount) override {
        if (!hasWallet) return false;
        cash += amount;
        return true;
    }
    bool AddBankMoney(int amount) override {
        bank += amount;
        return true;
    }

    std::vector<Choice> PartnerLooks() override { return {{"look_a", "Look A"}, {"look_b", "Look B"}}; }
    bool SpawnPartner(const std::string& lookId) override {
        partner = lookId;
        ++calls["SpawnPartner"];
        return true;
    }
    bool HasPartner() override { return !partner.empty(); }
    void SetPartnerInvincible(bool on) override { Set("PartnerInvincible", on); }
    void DismissPartner() override { partner.clear(); }

    std::vector<Choice> Animals() override { return {{"deer", "Deer"}, {"gull", "Seagull"}}; }
    bool SpawnAnimal(const std::string& modelId) override {
        animals.push_back(modelId);
        return true;
    }
    std::vector<Choice> WeatherScenes() override {
        return {{"storm", "Tropical storm"}, {"heat", "Heat wave"}};
    }
    void ApplyWeatherScene(const std::string& sceneId) override { scene = sceneId; }

    std::vector<VehicleCategory> VehicleCatalog() override {
        if (g_kinds) {
            return {{"Cars/Sedans", {{"sedan_a", "Sedan A"}}},
                    {"Cars/SUVs", {{"suv_a", "SUV A"}, {"suv_b", "SUV B"}}},
                    {"Boats", {{"boat_a", "Boat A"}}}};
        }
        if (g_manyCars) {
            // 45 cars, A to Z by name: more than a page holds.
            VehicleCategory cars{"Cars", {}};
            for (int i = 0; i < 45; ++i) {
                char id[16], label[32];
                std::snprintf(id, sizeof(id), "car_%02d", i);
                std::snprintf(label, sizeof(label), "%c car %02d", 'A' + i * 26 / 45, i);
                cars.models.push_back({id, label});
            }
            return {cars, {"Bikes", {{"bike_a", "Bike A"}}}};
        }
        return {{"Cars", {{"car_a", "Car A"}, {"car_b", "Car B"}}}, {"Bikes", {{"bike_a", "Bike A"}}}};
    }
    void SetSpawnInside(bool on) override { spawnInside = on; }
    bool spawnInside = false;
    bool SpawnVehicle(const std::string& modelId) override {
        spawned.push_back(modelId);
        inVehicle = true;
        return true;
    }
    bool RepairVehicle() override { return InVehicle("Repair"); }
    bool FlipVehicle() override { return InVehicle("Flip"); }
    bool UpgradeVehicle() override { return InVehicle("Upgrade"); }
    bool PaintVehicle(brand::Rgba color) override {
        if (inVehicle) paint = color;
        return InVehicle("Paint");
    }
    bool SetNeon(bool on, brand::Rgba) override {
        flags["Neon"] = on;
        return InVehicle("Neon");
    }
    bool SetPlate(const std::string& text) override {
        if (inVehicle) plate = text;
        return InVehicle("Plate");
    }
    bool CleanVehicle() override { return InVehicle("Wash"); }
    bool BoostVehicle() override { return InVehicle("Boost"); }
    bool DeleteVehicle() override {
        const bool had = InVehicle("Delete");
        inVehicle = false;
        return had;
    }
    float VehicleSpeed() override { return inVehicle ? speed : -1.0f; }
    void SetVehicleInvincible(bool on) override { Set("VehicleInvincible", on); }
    void SetBulletproofTires(bool on) override { Set("BulletproofTires", on); }
    void SetSeatbelt(bool on) override { Set("Seatbelt", on); }
    void SetStayOnBike(bool on) override { Set("StayOnBike", on); }
    void HornBoostThisFrame() override { ++calls["HornBoost"]; }
    void SetDriftMode(bool on) override { Set("Drift", on); }
    void RainbowPaintThisFrame(brand::Rgba color) override {
        if (inVehicle) paint = color;
    }
    bool EnterLastVehicle() override {
        if (!lastVehicle) return false;
        inVehicle = true;
        return true;
    }

    void GiveAllWeapons() override { ++calls["GiveWeapons"]; }
    void RemoveAllWeapons() override { ++calls["RemoveWeapons"]; }
    void SetInfiniteAmmo(bool on) override { Set("InfiniteAmmo", on); }
    void ExplosiveAmmoThisFrame() override { ++calls["ExplosiveAmmo"]; }
    void FireAmmoThisFrame() override { ++calls["FireAmmo"]; }
    void SetOneHitKill(bool on) override { Set("OneHitKill", on); }
    void TeleportGunThisFrame() override { ++calls["TeleportGun"]; }

    void SetTime(int hour, int) override { lastHour = hour; }
    std::vector<Choice> WeatherTypes() override { return {{"SUN", "Sunny"}, {"RAIN", "Rain"}}; }
    void SetWeather(const std::string& id) override { lastWeather = id; }
    void FreezeTime(bool on) override { Set("FreezeTime", on); }
    void SetTimeScale(float scale) override {
        timeScale = scale;
        ++calls["TimeScale"];
    }
    void SetGravity(int level) override {
        gravity = level;
        ++calls["Gravity"];
    }
    void SetBlackout(bool on) override { Set("Blackout", on); }
    void TrafficOffThisFrame() override { ++calls["TrafficOff"]; }
    void PedestriansOffThisFrame() override { ++calls["PedestriansOff"]; }
    void ClearArea() override { ++calls["ClearArea"]; }
    void SetRiotMode(bool on) override { Set("Riot", on); }

    bool TeleportToWaypoint() override { return waypoint; }
    std::vector<Place> Landmarks() override {
        return {{"Hill", {10.0f, 20.0f, 30.0f}}, {"Beach", {-5.0f, -6.0f, 1.0f}}};
    }
    bool TeleportForward(float meters) override {
        position.y += meters;
        return true;
    }
    bool PlayerPosition(Vec3& out) override {
        out = position;
        return true;
    }
    bool TeleportTo(const Vec3& target) override {
        position = target;
        return true;
    }

    std::string LoadSettings() override { return storage; }
    void SaveSettings(const std::string& text) override {
        storage = text;
        ++saves;
    }
    std::map<std::string, std::string> profileFiles;  // vicex\profiles, by file name
    bool ReadProfileFile(const std::string& name, std::string& text) override {
        const auto it = profileFiles.find(name);
        if (it == profileFiles.end()) return false;
        text = it->second;
        return true;
    }
    bool WriteProfileFile(const std::string& name, const std::string& text) override {
        profileFiles[name] = text;
        return true;
    }

private:
    void Set(const std::string& name, bool on) {
        flags[name] = on;
        ++calls[name];
    }
    bool InVehicle(const std::string& name) {
        if (inVehicle) ++calls[name];
        return inVehicle;
    }
};

// Main menu rows and page ids, in the order Trainer::BuildMenu adds them.
enum MainRow {
    kEssentialsRow, kFavoritesRow, kRecentRow, kActiveRow, kPlayerRow, kVehiclesRow, kWeaponsRow, kWorldRow, kTeleportRow, kPartnerRow,
    kDisplayRow, kSettingsRow, kSearchRow
};
constexpr int kMain = 0, kPlayer = 1, kVehicles = 2, kWorld = 4, kTeleport = 5, kSpawner = 8, kSearch = 9,
              kHologram = 10, kFavorites = 12, kRecent = 13, kActive = 14, kProfiles = 15;
// Rows of Settings.
enum SettingsRow {
    kLanguageRow, kOpenKeyRow, kPadOpenRow, kMenuStyleRow, kMenuSizeRow, kMenuPositionRow, kAccentModeRow, kFixedColorRow, kChaseRow, kAnimatedLogoRow,
    kReduceMotionRow, kMenuSoundsRow, kWelcomeRow, kFavoriteKeysRow, kShortcutKeysRow, kKeysRow, kProfilesRow, kHologramRow,
    kResetRow, kDiscordRow, kStarRow, kAboutRow
};

struct Fixture {
    // The default: a player who has the welcome screen off (WelcomeScreen
    // starts from nothing).
    // Most groups check Obsidian's drawing, so it is picked here; SidebarIsTheDefault checks the default.
    explicit Fixture(std::string savedSettings = "menu.welcome=2\nmenu.style=0\nmenu.style_sidebar=1\n", std::vector<GameOption> own = {},
                     std::vector<GamePage> pages = {})
        : game(std::move(savedSettings), std::move(own), std::move(pages)), trainer(game) {}

    FakeGame game;
    Trainer trainer;
    double now = 1000.0;

    void Press(Action action, int times = 1) {
        for (int i = 0; i < times; ++i) {
            now += 16.0;
            trainer.OnAction(action, now);
        }
    }
    void Frame(double ms = 16.0) {
        now += ms;
        game.Clear();
        trainer.Tick(now);
    }
    // Opens the menu, enters a page from the main menu and moves to a row.
    void Go(int mainRow, int row = 0) {
        if (!menu().IsOpen()) Press(Action::ToggleMenu);
        while (menu().CurrentPageId() != kMain) Press(Action::Back);
        while (menu().SelectedIndex() != mainRow) Press(Action::Down);
        Press(Action::Select);
        Press(Action::Down, row);
    }
    // Opens the menu and walks to the row named `key` ("Player/Add cash"), as a
    // player would: from the main menu, through the submenus that lead to it.
    // Options can sit in a group's sub-page, so tests find them by key.
    void GoKey(const std::string& key) {
        const Menu& m = menu();
        const auto dynamic = [&](int p) {
            return m.IsDynamicPage(p);
        };
        int page = -1, index = -1;
        for (int p = 0; p < m.PageCount() && page < 0; ++p) {
            if (dynamic(p)) continue;
            const auto& items = m.GetPage(p).items;
            for (int i = 0; i < static_cast<int>(items.size()); ++i) {
                if (items[static_cast<std::size_t>(i)].key == key) {
                    page = p;
                    index = i;
                    break;
                }
            }
        }
        CHECK(page >= 0);
        if (page < 0) return;
        std::vector<std::pair<int, int>> path;  // (page, row) of each submenu row on the way
        for (int target = page; target != kMain;) {
            int from = -1, row = -1;
            for (int p = 0; p < m.PageCount() && from < 0; ++p) {
                if (dynamic(p)) continue;
                const auto& items = m.GetPage(p).items;
                for (int i = 0; i < static_cast<int>(items.size()); ++i) {
                    const MenuItem& item = items[static_cast<std::size_t>(i)];
                    if (item.type == ItemType::Submenu && item.target == target) {
                        from = p;
                        row = i;
                        break;
                    }
                }
            }
            CHECK(from >= 0);
            if (from < 0) return;
            path.insert(path.begin(), {from, row});
            target = from;
        }
        if (!m.IsOpen()) Press(Action::ToggleMenu);
        while (m.CurrentPageId() != kMain) Press(Action::Back);
        const auto moveTo = [&](int row) {
            for (int guard = 0; guard < 200 && m.SelectedIndex() != row; ++guard) Press(Action::Down);
        };
        for (const auto& step : path) {
            moveTo(step.second);
            Press(Action::Select);
        }
        moveTo(index);
        CHECK(m.SelectedItem() != nullptr && m.SelectedItem()->key == key);
    }
    const Menu& menu() const { return trainer.GetMenu(); }
};

// ---------- Menu basics ----------

void OpensAndCloses() {
    Fixture f;
    f.Frame();
    CHECK(!f.menu().IsOpen());
    CHECK(f.game.labels.empty());

    f.Press(Action::ToggleMenu);
    f.Frame(500);
    CHECK(f.menu().IsOpen());
    CHECK(f.game.Drew("Main menu"));  // the page's name, as the heading
    CHECK(f.game.Drew("Display"));
    CHECK(f.game.Drew("1 / 13"));
    CHECK(f.game.icons[Icon::Chevron] == 12);  // one per submenu
    CHECK(!f.game.Drew("Search"));  // the last row: one down the list, and wrapping reaches it
    f.Press(Action::Up);
    f.Frame(500);
    CHECK(f.game.Drew("Search"));
    CHECK(f.game.icons[Icon::Search] == 1);
    CHECK(f.game.icons[Icon::Mark] == 1);       // Obsidian: the mark in the header, no tile
    CHECK(f.game.icons[Icon::Scanlines] == 0);  // no hologram effects

    f.Press(Action::Back);  // Back on the main menu closes it
    f.Frame(500);
    CHECK(!f.menu().IsOpen());
    CHECK(!f.menu().IsVisible());
}

void NavigatesAndWraps() {
    Fixture f;
    f.Press(Action::ToggleMenu);
    f.Press(Action::Down);
    CHECK(f.menu().SelectedIndex() == 1);
    f.Press(Action::Up, 2);  // wraps to the last row
    CHECK(f.menu().SelectedIndex() == kSearchRow);
    f.Press(Action::Down);  // and back to the first
    CHECK(f.menu().SelectedIndex() == 0);
}

void EntersAndLeavesSubmenus() {
    Fixture f;
    f.Go(kVehiclesRow);
    CHECK(f.menu().CurrentPageId() == kVehicles);
    f.Frame(500);
    CHECK(f.game.Drew("Vehicles"));  // the page's name
    CHECK(!f.game.Drew("Main menu"));
    CHECK(f.game.Drew("Spawn vehicle"));

    f.Press(Action::Select);  // into the spawner, two levels deep
    CHECK(f.menu().CurrentPageId() == kSpawner);
    f.Frame(500);
    CHECK(f.game.Drew("Spawner"));
    CHECK(f.game.Drew("Cars"));

    f.Press(Action::Back);
    CHECK(f.menu().CurrentPageId() == kVehicles);
    f.Press(Action::Back);
    CHECK(f.menu().CurrentPageId() == kMain);
    CHECK(f.menu().SelectedIndex() == kVehiclesRow);  // remembers where you were
}

void NotificationsFadeOut() {
    Fixture f;
    f.Go(kPlayerRow);
    f.Press(Action::Select);  // God mode on
    f.Frame();
    CHECK(f.game.Drew("God mode: on"));
    f.Frame(brand::kToastMs + 100);
    CHECK(!f.game.Drew("God mode: on"));
}

void AccentFollowsCategoryAndChase() {
    Fixture f;
    f.Press(Action::ToggleMenu);
    CHECK(f.menu().TargetAccent(f.now) == brand::kAccent);  // Essentials
    f.Press(Action::Down);
    CHECK(f.menu().TargetAccent(f.now) == brand::kFavorites);
    f.Press(Action::Down);
    CHECK(f.menu().TargetAccent(f.now) == brand::kRecent);
    f.Press(Action::Down, 2);  // On now, then Player
    CHECK(f.menu().TargetAccent(f.now) == brand::kPlayer);
    f.Press(Action::Down);
    CHECK(f.menu().TargetAccent(f.now) == brand::kVehicles);
    f.Press(Action::Down, 4);
    CHECK(f.menu().TargetAccent(f.now) == brand::kPartner);
    f.Press(Action::Down);
    CHECK(f.menu().TargetAccent(f.now) == brand::kDisplay);

    f.game.wantedLevel = 2;
    f.Frame();
    const brand::Rgba chase = f.menu().TargetAccent(f.now);
    CHECK(chase == brand::kChaseRed || chase == brand::kChaseBlue);
    CHECK(f.menu().TargetAccent(f.now + brand::kChaseFlashMs) != chase);

    f.game.wantedLevel = 0;
    f.Frame();
    CHECK(f.menu().TargetAccent(f.now) == brand::kDisplay);
}

void CleanControls() {
    Fixture f;
    f.Go(kPlayerRow);  // God mode is selected
    f.Frame(500);
    CHECK(f.game.icons[Icon::ToggleFill] == 2);  // one rounded switch per toggle (God mode, Never wanted)
    CHECK(f.game.icons[Icon::ToggleKnob] == 2);
    CHECK(f.game.Drew("0"));  // wanted level value, shown quietly while not selected
    CHECK(f.game.icons[Icon::ArrowLeft] == 0);

    f.Press(Action::Down, 2);  // Wanted level selected: arrows appear
    f.Frame(500);
    CHECK(f.game.icons[Icon::ArrowLeft] == 1);

    CHECK(f.game.Count("Wanted level") == 1);  // Obsidian draws labels once, no color split
}

// The hologram style, chosen in Settings > Menu style.
constexpr const char* kHologramLook = "menu.style=1\n";

void MaterializesWhenOpening() {
    Fixture f(kHologramLook);
    f.Press(Action::ToggleMenu);
    f.Frame(16);   // partway open: still drawing, menu visible
    CHECK(f.menu().IsVisible());
    CHECK(f.game.icons[Icon::Scanlines] == 1);
    f.Frame(500);  // settled
    CHECK(f.game.Drew("Main menu"));
}

void HologramLookDrawsGlass() {
    Fixture f(kHologramLook);
    f.Go(kPlayerRow, 2);  // Wanted level
    f.Frame(500);
    CHECK(f.game.Drew("Player"));               // the tab keeps its case
    CHECK(f.game.icons[Icon::Scanlines] == 1);  // scanlines over the glass
    CHECK(f.game.icons[Icon::ToggleTrack] == 2);
    CHECK(f.game.icons[Icon::Mark] == 0);       // the logo comes in the header image
    CHECK(f.game.Count("Wanted level") == 3);   // two faint color-split copies and the label
}

void ObsidianHeaderAndNeon() {
    Fixture f;
    f.Press(Action::ToggleMenu);
    f.Frame(500);
    CHECK(f.game.icons[Icon::WordVice] == 1);
    CHECK(f.game.icons[Icon::WordXUnder] == 1);
    CHECK(f.game.icons[Icon::WordXOver] == 1);
    CHECK(f.game.icons[Icon::CornerTopLeft] >= 1);  // the selection pill is rounded
    CHECK(f.game.icons[Icon::CornerBottomLeft] >= 2);  // and so are the panel and the pill

    // Each time the menu opens, the light traces the X's whole outline once,
    // from its top-left corner, then stays off: a menu left open draws the
    // same frame again, which the overlay skips (no cost to the game's FPS).
    f.Press(Action::ToggleMenu);
    f.Frame(800);
    f.Press(Action::ToggleMenu);
    f.Frame(40);
    CHECK(!f.game.glowAt.empty());
    const std::pair<float, float> start = f.game.glowAt.empty() ? std::pair<float, float>{} : f.game.glowAt.front();
    float minX = 1.0f, maxX = 0.0f, minY = 1.0f, maxY = 0.0f;
    bool rested = false, relit = false;
    for (int t = 0; t < 9000; t += 40) {
        const int glows = f.game.icons[Icon::Glow];
        CHECK(glows <= 32);  // two per dot, well within a game's usual limit of 64 per image
        if (glows == 0) rested = true;
        if (glows > 0 && rested) relit = true;
        for (const auto& [gx, gy] : f.game.glowAt) {
            minX = std::min(minX, gx);
            maxX = std::max(maxX, gx);
            minY = std::min(minY, gy);
            maxY = std::max(maxY, gy);
        }
        f.Frame(40);
    }
    CHECK(rested && !relit);
    const float size = f.menu().scale;  // Settings > Menu size
    CHECK(maxX - minX > 0.03f * size && maxY - minY > 0.04f * size);  // all the way round the X
    CHECK(start.first < minX + (maxX - minX) * 0.3f);  // top left
    CHECK(start.second < minY + (maxY - minY) * 0.2f);

    // Settings > Animated logo turns it off.
    f.Go(kSettingsRow, kAnimatedLogoRow);
    f.Press(Action::Select);
    int glows = 0;
    for (int t = 0; t < 4000; t += 50) {
        f.Frame(50);
        glows += f.game.icons[Icon::Glow];
    }
    CHECK(glows == 0);
    f.Frame(1500);
    CHECK(f.game.storage.find("menu.animated_logo=false") != std::string::npos);
}

void MenuSizeIsASetting() {
    Fixture f;
    f.Press(Action::ToggleMenu);
    f.Frame(500);
    CHECK(f.menu().scale == 0.6f);  // Medium by default
    const auto medium = f.game.markAt;

    f.Go(kSettingsRow, kMenuSizeRow);
    f.Press(Action::Right);  // Large
    f.Frame(500);
    CHECK(f.menu().scale == 0.75f);
    const auto large = f.game.markAt;
    CHECK(large[2] > medium[2] * 1.2f && large[3] > medium[3] * 1.2f);  // everything grows, the logo too
    f.Frame(1500);
    CHECK(f.game.storage.find("menu.size=2") != std::string::npos);

    // On the right, the menu keeps to the right edge at every size.
    f.Go(kSettingsRow, kMenuPositionRow);
    f.Press(Action::Right);
    f.Frame(500);
    const float rightGap = 1.0f - (f.game.markAt[0] + f.game.markAt[2]);
    f.Go(kSettingsRow, kMenuSizeRow);
    f.Press(Action::Left);  // back to Medium
    f.Frame(500);
    CHECK(f.game.markAt[0] > 0.5f);
    CHECK(1.0f - (f.game.markAt[0] + f.game.markAt[2]) < rightGap);  // smaller, so nearer the edge it hangs from

    Fixture restarted(f.game.storage);
    restarted.Frame();
    CHECK(restarted.menu().scale == 0.6f);
}

void MenuStyleIsASetting() {
    Fixture f;
    CHECK(f.menu().look == MenuLook::Obsidian);
    f.Go(kSettingsRow, kMenuStyleRow);
    f.Press(Action::Right);  // Hologram
    f.Frame(500);
    CHECK(f.menu().look == MenuLook::Hologram);
    CHECK(f.game.icons[Icon::Scanlines] == 1);
    f.Frame(1500);
    CHECK(f.game.storage.find("menu.style=1") != std::string::npos);

    Fixture restarted(f.game.storage);
    restarted.Frame();
    CHECK(restarted.menu().look == MenuLook::Hologram);
}

// V2: Aurora is the default look, and Obsidian saved as the old default moves to it once.
void SidebarIsTheDefault() {
    Fixture fresh("");
    fresh.Frame();
    CHECK(fresh.menu().look == MenuLook::Sidebar);

    // The old defaults move to Sidebar once: Obsidian from before V2, Aurora from V2 in the making.
    Fixture old("menu.welcome=2\nmenu.open_key=0\nmenu.style=0\n");
    old.Frame();
    CHECK(old.menu().look == MenuLook::Sidebar);
    old.Go(kSettingsRow, kMenuStyleRow);
    old.Press(Action::Left, 3);  // back to Obsidian, on purpose: a choice row still changes
    old.Frame(1500);
    CHECK(old.menu().look == MenuLook::Obsidian);
    CHECK(old.game.storage.find("menu.style_sidebar=") != std::string::npos);
    Fixture again(old.game.storage);
    again.Frame();
    CHECK(again.menu().look == MenuLook::Obsidian);  // a choice now, so it stays

    Fixture auroraDefault("menu.welcome=2\nmenu.style=2\nmenu.style_aurora=1\n");
    auroraDefault.Frame();
    CHECK(auroraDefault.menu().look == MenuLook::Sidebar);
    Fixture auroraChosen("menu.welcome=2\nmenu.style=2\nmenu.style_aurora=1\nmenu.style_sidebar=1\n");
    auroraChosen.Frame();
    CHECK(auroraChosen.menu().look == MenuLook::Aurora);
    Fixture obsidianChosen("menu.welcome=2\nmenu.style=0\nmenu.style_aurora=1\n");
    obsidianChosen.Frame();
    CHECK(obsidianChosen.menu().look == MenuLook::Obsidian);
    Fixture hologram("menu.welcome=2\nmenu.style=1\n");
    hologram.Frame();
    CHECK(hologram.menu().look == MenuLook::Hologram);

    // On the main menu the sidebar has the focus: its headings, the selected
    // section's options beside it, and a card about the section.
    Fixture f("");
    f.Press(Action::ToggleMenu);
    while (f.menu().SelectedIndex() != kPlayerRow) f.Press(Action::Down);
    f.Frame(600);
    CHECK(f.game.Drew("Quick access") && f.game.Drew("You") && f.game.Drew("World") && f.game.Drew("ViceX"));
    CHECK(f.game.Drew("Settings"));  // every section, at once
    const Page& player = f.menu().GetPage(kPlayer);
    CHECK(f.game.Drew(player.items[0].label));  // a preview of Player's options
    CHECK(f.game.Drew(std::to_string(player.items.size()) + " options"));
    CHECK(f.game.Drew("Enter") && f.game.Drew("Back"));

    // Right opens a section and Left goes back to the sidebar.
    f.Press(Action::Right);
    CHECK(f.menu().CurrentPageId() == kPlayer);
    f.Frame(600);
    CHECK(f.game.Drew("1 / " + std::to_string(player.items.size())));
    const MenuItem* selected = f.menu().SelectedItem();
    CHECK(selected != nullptr && f.game.DrewStartingWith(selected->help.substr(0, 12)));
    f.Press(Action::Left);
    CHECK(f.menu().CurrentPageId() == kMain);
    CHECK(f.menu().SelectedIndex() == kPlayerRow);
    f.Press(Action::Left);  // nowhere further back: the menu stays open
    CHECK(f.menu().IsOpen() && f.menu().CurrentPageId() == kMain);

    // Long pages scroll in the list, and the last row comes into view.
    f.Go(kSettingsRow);
    f.Press(Action::Up);  // wraps to the last row
    f.Frame(600);
    CHECK(f.game.Drew("About ViceX"));
}

void MissingImagesFallBack() {
    Fixture f;
    f.game.imagesMissing = true;
    f.Press(Action::ToggleMenu);
    f.Frame(500);
    CHECK(f.game.Drew("ViceX"));  // the name as text instead of the logo
    CHECK(f.game.icons[Icon::WordVice] == 0);
    CHECK(f.game.icons[Icon::Glow] == 0);
}

void LongPagesScroll() {
    Fixture f;
    f.Go(kSettingsRow);  // 24 rows, more than fit
    f.Frame(500);
    CHECK(f.game.Drew("Language"));
    CHECK(!f.game.Drew("About ViceX"));  // below the fold
    f.Press(Action::Up);  // wraps to the last row, which scrolls into view
    f.Frame(500);
    CHECK(f.game.Drew("About ViceX"));
    CHECK(!f.game.Drew("Language"));
    CHECK(f.game.Drew("24 / 24"));
}

// The link is copied only when the row is selected; without a clipboard (PengVIn) it's on the screen.
void StarCopiesTheLink() {
    Fixture f;
    f.Go(kSettingsRow);
    f.Frame(600);
    CHECK(f.game.clipboard.empty());
    f.GoKey("Settings/Star ViceX on GitHub");
    f.Press(Action::Select);
    f.Frame(300);
    CHECK(f.game.clipboard == kRepository);
    CHECK(f.game.DrewStartingWith("Thank you! The link"));
    f.game.clipboard.clear();
    f.game.hasClipboard = false;
    f.Press(Action::Select);
    f.Frame(300);
    CHECK(f.game.clipboard.empty());
    CHECK(f.game.DrewStartingWith("Thank you! It's at"));
    CHECK(f.game.DrewStartingWith("https://github.com/"));  // on the second line, whole
}

// ---------- Search ----------

void SearchFindsAndRunsOptions() {
    Fixture f;
    f.game.typedText = "  GOD ";
    f.Go(kSearchRow);  // Search is an action: Select opens the prompt
    CHECK(f.game.Calls("RequestText") == 1);
    CHECK(f.menu().CurrentPageId() == kSearch);
    f.Frame(500);
    CHECK(f.game.Drew("Search: GOD"));  // the heading shows the words as typed
    CHECK(f.game.Drew("God mode"));
    CHECK(f.game.Drew("1 match"));

    f.Press(Action::Select);  // the result works like the original toggle
    f.Frame();
    CHECK(f.game.Flag("Invincible"));
    f.Press(Action::Back);
    CHECK(f.menu().CurrentPageId() == kMain);
}

void SearchMatchesOptionsInsideChoices() {
    // A choice's option: "Seagull" is found inside World > Spawn animal.
    Fixture f;
    f.game.typedText = "seagull";
    f.Go(kSearchRow);
    f.Frame(500);
    CHECK(f.game.Drew("Spawn animal: Seagull"));  // a row of its own
    CHECK(f.game.icons[Icon::ArrowLeft] == 0);    // nothing to pick: Select does it
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Drew("Seagull spawned"));

    // A model of the spawner is a row of its own: found by its name.
    Fixture g;
    g.game.typedText = "car b";
    g.Go(kSearchRow);
    g.Frame(500);
    CHECK(g.game.Drew("Car B"));
    g.Press(Action::Select);
    CHECK(!g.game.spawned.empty() && g.game.spawned.back() == "car_b");
}

void SearchShowsEveryPickAndTheGamesLists() {
    // Each pick that matches is a row, whatever else is picked in its list.
    Menu menu;
    const int main = menu.AddPage("Main menu", brand::kAccent);
    const int results = menu.AddPage("Search", brand::kAccent);
    menu.EnableSearch(results);
    int pick = 2, speed = 0;
    std::vector<int> ran;
    menu.AddChoice(main, "Weather", {"Light rain", "Clear", "Heavy rain"}, &pick, {}, [&] { ran.push_back(pick); });
    menu.AddChoice(main, "Wipers", {"Off", "In the rain"}, &speed, [&](int) { ran.push_back(-1); });  // works as it moves
    CHECK(menu.ShowSearchResults("RAIN", 0.0) == 3);
    const auto& rows = menu.GetPage(results).items;
    CHECK(rows.size() == 3 && rows[0].label == "Weather: Light rain" && rows[1].label == "Weather: Heavy rain");
    CHECK(rows[2].label == "Wipers" && speed == 0 && ran.empty());  // shown as it is, nothing moved
    rows[0].onSelect();
    CHECK(pick == 0 && ran == std::vector<int>{0});
    // Every word, in any order; and the list may have changed since.
    CHECK(menu.ShowSearchResults("rain weather heavy", 0.0) == 1);
    const auto late = menu.GetPage(results).items[0].onSelect;
    menu.SetChoices("Main menu/Weather", {"Snow"});
    late();
    CHECK(ran.size() == 1);
    CHECK(!Menu::Matcher("  ")("anything"));

    // What only the game knows comes after the menu's own rows.
    Fixture f;
    f.game.lists = {{"Place: Old pier", "Select takes you there", 1, 7}, {"Item: Pier ticket", "Select gives you one", 2, 9}};
    f.game.typedText = "pier";
    f.Go(kSearchRow);
    f.Frame(500);
    CHECK(f.game.Calls("PrepareSearch") == 1);
    CHECK(f.game.Drew("Place: Old pier") && f.game.Drew("Item: Pier ticket"));
    f.Press(Action::Down);
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.usedFound == std::vector<std::uint64_t>{9});
    CHECK(f.game.Drew("Used it"));
    f.Press(Action::Favorite);  // it isn't an option of the menu's
    CHECK(f.menu().Favorites().empty());
}

void SearchWithoutMatchesOrCancelled() {
    Fixture f;
    f.game.typedText = "zzz";
    f.Go(kSearchRow);
    f.Frame(500);
    CHECK(f.game.Drew("No matches"));
    CHECK(f.game.Drew("No matches for \"zzz\""));
    f.Press(Action::Select);  // the placeholder does nothing
    CHECK(f.menu().CurrentPageId() == kSearch);

    Fixture cancelled;
    cancelled.game.answerText = false;
    cancelled.Go(kSearchRow);
    CHECK(cancelled.menu().CurrentPageId() == kMain);
}

// ---------- Unfinished adapters (a first GTA VI release) ----------

constexpr int kAnyPage = -1;
bool HasItem(const Menu& menu, int page, const std::string& key) {
    for (int p = 0; p < menu.PageCount(); ++p) {
        if (page != kAnyPage && p != page) continue;
        for (const auto& item : menu.GetPage(p).items) {
            if (item.key == key) return true;
        }
    }
    return false;
}

void HidesWhatTheGameCantDo() {
    FakeGame game("menu.favorites=Partner/Call partner|Player/God mode|Player/Super jump\n"
                  "menu.recent=Player/Super jump|Player/Heal and armor\n");
    game.unsupported = {"Partner/Call partner", "Partner/Partner invincible", "Partner/Dismiss partner",
                        "Player/Super jump"};
    Trainer trainer(game);
    const Menu& menu = trainer.GetMenu();

    CHECK(!HasItem(menu, kAnyPage, "Player/Super jump"));
    CHECK(HasItem(menu, kPlayer, "Player/God mode"));
    // Every Partner option is gone, so its row on the main menu is too.
    CHECK(!HasItem(menu, kMain, "Main menu/Partner"));
    CHECK(HasItem(menu, kMain, "Main menu/Player"));
    CHECK(HasItem(menu, kMain, "Main menu/Favorites"));  // fills itself when opened, so it stays
    CHECK(HasItem(menu, kMain, "Main menu/Search"));
    CHECK(menu.Favorites() == std::vector<std::string>{"Player/God mode"});
    CHECK(menu.Recent() == std::vector<std::string>{"Player/Heal and armor"});

    // Search doesn't find hidden options either.
    double now = 1000.0;
    game.typedText = "jump";
    trainer.OnAction(Action::ToggleMenu, now += 16);
    while (menu.SelectedIndex() != static_cast<int>(menu.GetPage(kMain).items.size()) - 1) {
        trainer.OnAction(Action::Down, now += 16);
    }
    trainer.OnAction(Action::Select, now += 16);
    CHECK(menu.CurrentPageId() == kSearch);
    CHECK(!HasItem(menu, kSearch, "Player/Super jump"));

    // Settings > Not available here says what's missing and why (REQ-UX-002).
    const MenuItem* why = nullptr;
    int whyPage = -1;
    for (int p = 0; p < menu.PageCount(); ++p) {
        if (menu.GetPage(p).title != "Not available here") continue;
        whyPage = p;
        for (const auto& item : menu.GetPage(p).items) {
            if (item.label == "Super jump") why = &item;
        }
    }
    CHECK(why != nullptr && why->help == "The game code it needs wasn't found in this game build");
    CHECK(why != nullptr && !why->searchable);  // not a favorite or a search result
    CHECK(whyPage >= 0 && menu.GetPage(whyPage).items.size() == 4);  // the three Partner options and Super jump
    CHECK(HasItem(menu, kAnyPage, "Settings/Not available here"));

    // A finished adapter keeps everything, and has no such page.
    Fixture full;
    CHECK(HasItem(full.menu(), kMain, "Main menu/Partner"));
    CHECK(HasItem(full.menu(), kAnyPage, "Player/Super jump"));
    CHECK(!HasItem(full.menu(), kAnyPage, "Settings/Not available here"));
}

// REQ-UX-001: every option says what it does, in the help line under the menu.
void EveryOptionHasHelp() {
    Fixture f;
    std::vector<std::string> missing;
    for (int p = 0; p < f.menu().PageCount(); ++p) {
        if (f.menu().IsDynamicPage(p)) continue;
        for (const auto& item : f.menu().GetPage(p).items) {
            if (item.help.empty()) missing.push_back(item.key);
        }
    }
    for (const auto& key : missing) std::printf("  no help line: %s\n", key.c_str());
    CHECK(missing.empty());
}

// ---------- GTA VI themed features ----------

void PartnerFlow() {
    Fixture f;
    f.Go(kPartnerRow, 2);  // Dismiss, but there's no partner yet
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Drew("You don't have a partner right now"));

    f.Press(Action::Up, 2);  // Call partner
    f.Press(Action::Right);  // Look B
    f.Press(Action::Select);
    CHECK(f.game.partner == "look_b");
    f.Frame();
    CHECK(f.game.Drew("Partner on your side: Look B"));

    f.Press(Action::Down);    // Partner invincible
    f.Press(Action::Select);
    f.Frame();
    f.Frame();
    CHECK(f.game.Flag("PartnerInvincible"));
    CHECK(f.game.Calls("PartnerInvincible") >= 2);  // kept applied every frame

    f.Press(Action::Down);    // Dismiss
    f.Press(Action::Select);
    CHECK(!f.game.HasPartner());
}

void AtmosphereAndWildlife() {
    Fixture f;
    f.GoKey("World/Atmosphere");
    f.Press(Action::Select);  // Tropical storm
    CHECK(f.game.scene == "storm");
    f.Frame();
    CHECK(f.game.Drew("Atmosphere: Tropical storm"));
    f.Press(Action::Right);  // Heat wave: nothing changes until Select
    CHECK(f.game.scene == "storm");
    f.Press(Action::Select);
    CHECK(f.game.scene == "heat");

    f.GoKey("World/Spawn animal");
    f.Press(Action::Right);  // Seagull
    f.Press(Action::Select);
    CHECK(f.game.animals.size() == 1 && f.game.animals[0] == "gull");
    f.Frame();
    CHECK(f.game.Drew("Seagull spawned"));
}

void CashAndBreath() {
    Fixture f;
    f.GoKey("Player/Add cash");
    f.Press(Action::Right);  // $5,000 (the game holds $20,000 at most)
    f.Press(Action::Select);
    CHECK(f.game.cash == 5000);
    f.Frame();
    CHECK(f.game.Drew("Added $5,000"));
    f.game.hasWallet = false;
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Drew("This character has no story wallet"));

    f.GoKey("Player/Add bank money");
    f.Press(Action::Right);  // $100,000
    f.Press(Action::Select);
    CHECK(f.game.bank == 100000);
    f.Frame();
    CHECK(f.game.Drew("Added $100,000 to the bank"));

    f.GoKey("Player/Unlimited breath");
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Flag("Breath"));
    f.Press(Action::Select);  // off again
    CHECK(!f.game.Flag("Breath"));
    f.Press(Action::Select);  // and on, so it gets saved
    f.Frame(1500);
    CHECK(f.game.storage.find("player.unlimited_breath=true") != std::string::npos);
}

void HologramStyleIsAdjustable() {
    Fixture f(kHologramLook);
    f.Go(kSettingsRow, kHologramRow);
    f.Press(Action::Select);
    CHECK(f.menu().CurrentPageId() == kHologram);
    f.Frame(500);
    CHECK(f.game.icons[Icon::Scanlines] == 1);
    CHECK(f.menu().style.glassAlpha == 170);  // Medium by default

    f.Press(Action::Right);  // Glass: Dark
    f.Frame();
    CHECK(f.menu().style.glassAlpha == 215);
    f.Press(Action::Down);   // Tint
    f.Press(Action::Right);  // Violet
    f.Frame();
    CHECK(f.menu().style.tint != brand::kHolo);
    CHECK(f.menu().style.headerTint != (brand::Rgba{255, 255, 255, 255}));  // header follows the tint

    f.Press(Action::Down, 2);  // Scanlines
    f.Press(Action::Select);   // off
    f.Frame(500);
    CHECK(f.game.icons[Icon::Scanlines] == 0);

    f.Press(Action::Down, 2);  // Color split
    f.Press(Action::Select);   // off
    f.Frame(500);
    CHECK(f.game.Count("Color split") == 1);  // the selected label without its split copies

    f.Frame(1500);
    CHECK(f.game.storage.find("hologram.scanlines=false") != std::string::npos);
    CHECK(f.game.storage.find("hologram.glass=3") != std::string::npos);

    f.Press(Action::Down, 3);  // Restore hologram defaults
    f.Press(Action::Select);
    f.Frame(500);
    CHECK(f.menu().style.glassAlpha == 170);
    CHECK(f.menu().style.scanlines && f.menu().style.colorSplit);
    CHECK(f.menu().style.tint == brand::kHolo);
}

void MenuMovesToTheRight() {
    Fixture f;
    f.Frame();
    CHECK(!f.menu().rightSide);
    f.Go(kSettingsRow, kMenuPositionRow);
    f.Press(Action::Right);
    f.Frame();
    CHECK(f.menu().rightSide);
}

// ---------- Player ----------

void TogglesApplyEveryFrame() {
    Fixture f;
    f.Go(kPlayerRow);
    CHECK(f.menu().CurrentPageId() == kPlayer);
    f.Press(Action::Select);  // God mode on
    f.Frame();
    f.Frame();
    CHECK(f.game.Flag("Invincible"));
    CHECK(f.game.Calls("Invincible") == 2);
    f.Press(Action::Select);  // God mode off
    f.Frame();
    CHECK(!f.game.Flag("Invincible"));
    CHECK(f.game.Calls("Invincible") == 3);  // one call to undo it, none after
}

void TogglesWaitWhileLoading() {
    Fixture f;
    f.Go(kPlayerRow);
    f.Press(Action::Select);  // God mode on
    f.Frame();
    const int before = f.game.Calls("Invincible");
    f.game.inPlay = false;    // a save loads
    f.Frame();
    f.Frame();
    CHECK(f.game.Calls("Invincible") == before);
    f.game.inPlay = true;     // playing again
    f.Frame();
    CHECK(f.game.Calls("Invincible") == before + 1);
}

// REQ-REL-004: an action that changes the game is refused while it loads.
void ActionsWaitWhileLoading() {
    Fixture f;
    f.game.inPlay = false;  // a save loads
    f.GoKey("Player/Heal and armor");
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Calls("Heal") == 0);
    CHECK(f.game.AnnouncedContaining("Not while the game is loading"));
    f.game.inPlay = true;
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Calls("Heal") == 1);
}

// D-004: an action is refused in a cutscene; what's left on stays on.
void ActionsWaitInCutscenes() {
    Fixture f;
    f.Go(kPlayerRow);
    f.Press(Action::Select);  // God mode on
    f.Frame();
    f.game.inScene = true;
    const int before = f.game.Calls("Invincible");
    f.Frame();
    CHECK(f.game.Calls("Invincible") == before + 1);
    f.GoKey("Player/Heal and armor");
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Calls("Heal") == 0);
    CHECK(f.game.AnnouncedContaining("Not during a cutscene"));
    f.game.inScene = false;
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Calls("Heal") == 1);
}

void PlayerFeatures() {
    Fixture f;
    f.Go(kPlayerRow, 2);  // Wanted level
    f.Press(Action::Right, 3);
    CHECK(f.game.wantedLevel == 3);

    for (const char* key : {"Player/Never ragdoll", "Player/Unlimited stamina", "Player/Super jump", "Player/Fast run",
                            "Player/Fast swim", "Player/Explosive melee", "Player/Invisible"}) {
        f.GoKey(key);
        f.Press(Action::Select);
    }
    f.Frame();
    f.Frame();
    CHECK(f.game.Flag("NeverRagdoll"));
    CHECK(f.game.Calls("Stamina") == 2);
    CHECK(f.game.Calls("SuperJump") == 2);
    CHECK(f.game.Flag("FastRun"));
    CHECK(f.game.Flag("FastSwim"));
    CHECK(f.game.Calls("ExplosiveMelee") == 2);
    CHECK(f.game.Flag("Invisible"));

    f.GoKey("Player/Fast run");  // off
    f.Press(Action::Select);
    CHECK(!f.game.Flag("FastRun"));

    f.GoKey("Player/Clean up");
    f.Press(Action::Select);
    CHECK(f.game.Calls("CleanPlayer") == 1);
}

// ---------- Vehicles ----------

void SpawnerSpawnsFromCategories() {
    Fixture f;
    f.Go(kVehiclesRow);
    f.Press(Action::Select);   // Spawner: Spawn with max performance, Spawn inside, Random vehicle, then a row per kind
    f.Press(Action::Down, 3);  // Cars
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Drew("Car A") && f.game.Drew("Car B"));
    f.Press(Action::Down);     // Car B
    f.Press(Action::Select);
    CHECK(f.game.spawned.size() == 1 && f.game.spawned[0] == "car_b");
    CHECK(f.game.Calls("Upgrade") == 0);
    f.Frame();
    CHECK(f.game.Drew("Car B spawned"));

    f.Press(Action::Back);     // the Spawner
    f.Press(Action::Up, 3);    // Spawn with max performance
    f.Press(Action::Select);
    f.Press(Action::Down, 4);  // Bikes
    f.Press(Action::Select);
    f.Press(Action::Select);   // Bike A
    CHECK(f.game.spawned.back() == "bike_a");
    CHECK(f.game.Calls("Upgrade") == 1);

    // Spawn inside: on by default, given to the game at start and when it changes.
    CHECK(f.game.spawnInside);
    f.Press(Action::Back);
    f.Press(Action::Up, 3);    // Spawn inside
    f.Press(Action::Select);
    CHECK(!f.game.spawnInside);
}

void RandomVehicleIsOneOfTheLists() {
    Fixture f;
    f.GoKey("Spawner/Random vehicle");
    std::set<std::string> came;
    for (int i = 0; i < 60; ++i) {
        f.Press(Action::Select);
        came.insert(f.game.spawned.back());
    }
    CHECK(came == (std::set<std::string>{"car_a", "car_b", "bike_a"}));
    f.game.inPlay = false;
    f.Press(Action::Select);
    CHECK(f.game.spawned.size() == 60);  // not while loading
}

void SpawnerSplitsBigKindsByName() {
    g_manyCars = true;
    Fixture big;
    g_manyCars = false;
    big.Go(kVehiclesRow);
    big.Press(Action::Select);
    big.Press(Action::Down, 3);  // Cars: 45 models, in two rows by name
    big.Press(Action::Select);
    big.Frame();
    CHECK(big.game.Drew("A to Q") && big.game.Drew("R to Z"));
    big.Press(Action::Down);     // the second row
    big.Press(Action::Select);
    big.Press(Action::Select);   // its first model
    CHECK(!big.game.spawned.empty() && big.game.spawned.back() == "car_30");
}

void SpawnerGroupsKindsUnderTheirTop() {
    g_kinds = true;
    Fixture f;
    g_kinds = false;
    f.Go(kVehiclesRow);
    f.Press(Action::Select);
    f.Press(Action::Down, 3);  // Cars: its two kinds, 3 models
    f.Frame();
    CHECK(f.game.Drew("3 models"));
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Drew("Sedans") && f.game.Drew("SUVs"));
    f.Press(Action::Down);     // SUVs
    f.Press(Action::Select);
    f.Press(Action::Down);     // SUV B
    f.Press(Action::Select);
    CHECK(!f.game.spawned.empty() && f.game.spawned.back() == "suv_b");
    f.Press(Action::Back);     // Cars
    f.Press(Action::Back);     // the Spawner
    f.Press(Action::Down);     // Boats: no kinds, its models straight away
    f.Press(Action::Select);
    f.Press(Action::Select);   // Boat A
    CHECK(f.game.spawned.back() == "boat_a");
}

void VehicleActionsNeedAVehicle() {
    Fixture f;
    f.GoKey("Vehicles/Paint");
    f.Press(Action::Right);  // Black, but not in a vehicle
    f.Frame();
    CHECK(f.game.Drew("Get in a vehicle first"));

    f.game.inVehicle = true;
    f.Press(Action::Right);  // White
    CHECK(f.game.paint == (brand::Rgba{235, 235, 240, 255}));
    f.Press(Action::Down);   // Neon lights
    f.Press(Action::Right);  // Violet
    CHECK(f.game.Flag("Neon"));
    f.Press(Action::Left);   // Off
    CHECK(!f.game.Flag("Neon"));
    f.Press(Action::Down);   // License plate
    f.Press(Action::Select);
    CHECK(f.game.plate == "VICEX");

    for (const char* key : {"Vehicles/Repair", "Vehicles/Flip upright", "Vehicles/Wash", "Vehicles/Max performance",
                            "Vehicles/Speed boost"}) {
        f.GoKey(key);
        f.Press(Action::Select);
    }
    CHECK(f.game.Calls("Repair") == 1 && f.game.Calls("Flip") == 1 && f.game.Calls("Wash") == 1);
    CHECK(f.game.Calls("Upgrade") == 1 && f.game.Calls("Boost") == 1);

    f.GoKey("Vehicles/Delete vehicle");
    f.Press(Action::Select);
    CHECK(!f.game.inVehicle);
}

void VehicleTogglesApplyEveryFrame() {
    Fixture f;
    for (const char* key : {"Vehicles/Invincible vehicle", "Vehicles/Bulletproof tires", "Vehicles/Seatbelt",
                            "Vehicles/Stay on bike"}) {
        f.GoKey(key);
        f.Press(Action::Select);
    }
    f.Frame();
    CHECK(f.game.Flag("VehicleInvincible") && f.game.Flag("BulletproofTires"));
    CHECK(f.game.Flag("Seatbelt") && f.game.Flag("StayOnBike"));
    f.GoKey("Vehicles/Seatbelt");
    f.Press(Action::Select);  // seatbelt off
    CHECK(!f.game.Flag("Seatbelt"));
}

// ---------- Weapons and world ----------

void WeaponFeatures() {
    Fixture f;
    for (const char* key : {"Weapons/Give all weapons", "Weapons/Remove all weapons", "Weapons/Infinite ammo",
                            "Weapons/Explosive ammo", "Weapons/Fire ammo", "Weapons/One-hit kill"}) {
        f.GoKey(key);
        f.Press(Action::Select);
    }
    f.Frame();
    f.Frame();
    CHECK(f.game.Calls("GiveWeapons") == 1 && f.game.Calls("RemoveWeapons") == 1);
    CHECK(f.game.Flag("InfiniteAmmo") && f.game.Flag("OneHitKill"));
    CHECK(f.game.Calls("ExplosiveAmmo") == 2 && f.game.Calls("FireAmmo") == 2);
}

void WorldFeatures() {
    Fixture f;
    f.Go(kWorldRow);
    CHECK(f.menu().CurrentPageId() == kWorld);
    f.Press(Action::Right);  // Time 12:00 -> 13:00
    CHECK(f.game.lastHour == 13);
    f.Press(Action::Down);
    f.Press(Action::Right);  // Weather -> Rain
    CHECK(f.game.lastWeather == "RAIN");

    f.GoKey("World/Gravity");
    f.Press(Action::Right);
    CHECK(f.game.gravity == 1);
    f.Frame();
    const int gravityCalls = f.game.Calls("Gravity");
    f.Frame();
    CHECK(f.game.Calls("Gravity") == gravityCalls + 1);  // kept applied
    f.Press(Action::Left);
    CHECK(f.game.gravity == 0);

    for (const char* key : {"World/Blackout", "World/No traffic", "World/No pedestrians", "World/Riot mode",
                            "World/Clear area"}) {
        f.GoKey(key);
        f.Press(Action::Select);
    }
    f.Frame();
    f.Frame();
    CHECK(f.game.Flag("Blackout") && f.game.Flag("Riot"));
    CHECK(f.game.Calls("TrafficOff") == 2 && f.game.Calls("PedestriansOff") == 2);
    CHECK(f.game.Calls("ClearArea") == 1);
}

void GameSpeedAppliesEveryFrame() {
    Fixture f;
    f.GoKey("World/Game speed");
    f.Press(Action::Right);  // Slow
    CHECK(f.game.timeScale == 0.6f);
    const int calls = f.game.Calls("TimeScale");
    f.Frame();
    f.Frame();
    CHECK(f.game.Calls("TimeScale") == calls + 2);
    f.Press(Action::Left);  // back to normal
    CHECK(f.game.timeScale == 1.0f);
    const int normalCalls = f.game.Calls("TimeScale");
    f.Frame();
    CHECK(f.game.Calls("TimeScale") == normalCalls);  // normal speed isn't re-applied every frame
}

void SlowWhileTheMenuIsOpen() {
    Fixture f;
    f.GoKey("World/Slow while the menu is open");
    CHECK(f.game.Calls("TimeScale") == 0);
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.timeScale == 0.1f);
    f.Press(Action::ToggleMenu);  // closed: back to normal, once
    f.Frame();
    CHECK(f.game.timeScale == 1.0f);
    const int calls = f.game.Calls("TimeScale");
    f.Frame();
    CHECK(f.game.Calls("TimeScale") == calls);
    // Over the game speed you picked, and back to it.
    f.GoKey("World/Game speed");
    f.Press(Action::Right);  // Slow
    f.Frame();
    CHECK(f.game.timeScale == 0.1f);
    f.Press(Action::ToggleMenu);
    f.Frame();
    CHECK(f.game.timeScale == 0.6f);
    // Not in a cutscene.
    f.Press(Action::ToggleMenu);
    f.game.inScene = true;
    f.Frame();
    CHECK(f.game.timeScale == 0.6f);
    CHECK(f.game.storage.empty() || f.game.storage.find("world.slow_menu=true") != std::string::npos);
}

// Added in 0.9.0: fly mode, vehicle extras, teleport gun, riot mode, last vehicle.
void FlyAndFunExtras() {
    Fixture f;
    f.GoKey("Player/Fly mode");
    f.Press(Action::Select);
    f.Frame();
    f.Frame();
    CHECK(f.game.Calls("Fly") == 2);
    f.Press(Action::Select);  // land
    CHECK(f.game.Calls("StopFlying") == 1);
    f.Frame();
    CHECK(f.game.Calls("Fly") == 2);

    f.game.inVehicle = true;
    for (const char* key : {"Vehicles/Drift mode", "Vehicles/Horn boost", "Vehicles/Rainbow paint"}) {
        f.GoKey(key);
        f.Press(Action::Select);
    }
    f.Frame();
    CHECK(f.game.Flag("Drift") && f.game.Calls("HornBoost") == 1);
    const brand::Rgba before = f.game.paint;
    f.Frame(1000.0);
    CHECK(!(f.game.paint == before));  // the rainbow moves on
    f.GoKey("Vehicles/Drift mode");
    f.Press(Action::Select);  // drift off
    CHECK(!f.game.Flag("Drift"));

    f.GoKey("Weapons/Teleport gun");
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Calls("TeleportGun") == 1);

    f.game.inVehicle = false;
    f.GoKey("Teleport/Last vehicle");  // but there is none
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Drew("No vehicle to go back to"));
    f.game.lastVehicle = true;
    f.Press(Action::Select);
    CHECK(f.game.inVehicle);

    f.GoKey("World/Riot mode");
    f.Press(Action::Select);
    f.GoKey("Player/Fly mode");  // and fly again
    f.Press(Action::Select);
    f.Frame(1500.0);
    // Vehicle and weapon extras are saved; flying and the riot aren't.
    CHECK(f.game.storage.find("vehicles.horn_boost=true") != std::string::npos);
    CHECK(f.game.storage.find("vehicles.rainbow_paint=true") != std::string::npos);
    CHECK(f.game.storage.find("weapons.teleport_gun=true") != std::string::npos);
    CHECK(f.game.storage.find("riot") == std::string::npos);
    CHECK(f.game.storage.find("fly") == std::string::npos);

    const int stops = f.game.Calls("StopFlying");
    f.Go(kSettingsRow, kResetRow);
    f.Press(Action::Select);
    CHECK(!f.game.Flag("Riot"));
    CHECK(f.game.Calls("StopFlying") == stops + 1);
    const int flights = f.game.Calls("Fly");
    f.Frame();
    CHECK(f.game.Calls("Fly") == flights);
}

// ---------- Teleport ----------

void TeleportFeatures() {
    Fixture f;
    f.Go(kTeleportRow);
    CHECK(f.menu().CurrentPageId() == kTeleport);
    f.Press(Action::Select);  // To waypoint, but none is set
    f.Frame();
    CHECK(f.game.Drew("Set a waypoint on the map first"));

    f.Press(Action::Down);   // Landmarks
    f.Press(Action::Right);  // Beach
    f.Press(Action::Select);
    CHECK(f.game.position.x == -5.0f && f.game.position.y == -6.0f);
    f.Frame();
    CHECK(f.game.Drew("Teleported to Beach"));

    f.Press(Action::Down);    // Forward
    f.Press(Action::Select);
    CHECK(f.game.position.y > -6.0f);
}

void SavesAndLoadsLocations() {
    Fixture f;
    f.GoKey("Teleport/Go to location");  // slot 1 is empty
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Drew("Nothing saved in slot 1 yet"));

    f.Press(Action::Up);     // Save location
    f.Press(Action::Right);  // slot 2
    f.Press(Action::Select);
    f.game.position = {50.0f, 60.0f, 70.0f};  // walk somewhere else
    f.Press(Action::Down);   // Go to location
    f.Press(Action::Right);  // slot 2
    f.Press(Action::Select);
    CHECK(f.game.position.x == 1.0f && f.game.position.y == 2.0f && f.game.position.z == 3.0f);
}

void LocationsHaveNames() {
    Fixture f;
    f.GoKey("Teleport/Name location");
    f.game.typedText = " Home = beach ";
    f.Press(Action::Select);  // nothing saved there: nothing to name
    f.Frame();
    CHECK(f.game.Drew("Nothing saved in slot 1 yet") && f.game.Calls("RequestText") == 0);
    f.GoKey("Teleport/Save location");
    f.Press(Action::Left);    // the last of the ten
    f.Press(Action::Select);
    f.GoKey("Teleport/Name location");
    f.Press(Action::Left);
    f.Press(Action::Select);
    f.Frame(100);
    CHECK(f.game.Drew("Slot 10 is now Home beach"));
    f.Frame(1100);
    CHECK(f.game.storage.find("teleport.slot10.name=Home beach") != std::string::npos);

    Fixture again(f.game.storage);
    again.GoKey("Teleport/Go to location");
    CHECK(again.menu().SelectedItem()->options.size() == 10);
    CHECK(again.menu().SelectedItem()->options.at(9) == "Slot 10: Home beach");
    CHECK(again.menu().SelectedItem()->options.at(0) == "Slot 1");
    again.game.typedText = "";
    again.GoKey("Teleport/Name location");
    again.Press(Action::Left);
    again.Press(Action::Select);
    CHECK(again.menu().SelectedItem()->options.at(9) == "Slot 10");
}

// ---------- Display ----------

void OverlaysDraw() {
    Fixture f;
    f.Go(kDisplayRow);
    f.Press(Action::Select);  // Speedometer on
    f.Frame();
    // "km/h" is also the Speed units value in the menu, so count copies:
    // one is the menu row, a second one would be the speedometer.
    CHECK(f.game.Count("km/h") == 1);  // on foot: no speedometer

    f.game.inVehicle = true;
    f.game.speed = 10.0f;  // meters per second
    f.Frame();
    CHECK(f.game.Drew("36") && f.game.Count("km/h") == 2);
    f.Press(Action::Down);   // Speed units
    f.Press(Action::Right);  // mph
    f.Frame();
    CHECK(f.game.Drew("22") && f.game.Count("mph") >= 2);

    f.Press(Action::Down);    // Coordinates
    f.Press(Action::Select);
    f.Press(Action::Down);    // FPS counter
    f.Press(Action::Select);
    // Enough steady 16 ms frames for a whole measuring window (62.5 FPS).
    for (int i = 0; i < 100; ++i) f.Frame(16.0);
    CHECK(f.game.DrewStartingWith("X 1.0"));
    CHECK(f.game.Drew("63 FPS") || f.game.Drew("62 FPS"));

    f.Press(Action::Down);    // Hide game HUD
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Calls("HideHud") == 1);
}


void SavedSpotsRejectImpossiblePlaces() {
    // A shared settings.ini can't send the player to nowhere.
    Fixture f("menu.welcome=2\nteleport.slot1=nan,1,2\nteleport.slot2=1e30,0,0\nteleport.slot3=inf,-inf,0\n"
              "teleport.slot4=10.5,-20.25,30\nteleport.slot5=1,2\n");
    for (int slot = 0; slot < 5; ++slot) {
        f.GoKey("Teleport/Go to location");  // the slot picked last time stays picked
        f.Press(Action::Right, slot == 0 ? 0 : 1);
        f.Press(Action::Select);
    }
    CHECK(f.game.position.x == 10.5f && f.game.position.y == -20.25f && f.game.position.z == 30.0f);
    f.Frame(100);
    CHECK(f.game.Drew("Nothing saved in slot 5 yet"));
}

// ---------- Favorites, recent options, profiles, help ----------

void OpensOnTheEssentials() {
    // The menu's first section has something to use from the first day.
    const std::string sidebar = "menu.welcome=2\nmenu.style=3\nmenu.style_sidebar=1\n";
    Fixture f(sidebar);
    f.Press(Action::ToggleMenu);
    f.Frame(500);
    CHECK(f.menu().SelectedItem()->key == "Main menu/Essentials");
    CHECK(f.game.Drew("God mode"));  // Sidebar shows the section's options beside it
    CHECK(!f.game.Drew("No favorites yet"));
    CHECK(f.game.Drew("11 options"));
    f.Press(Action::Select);
    const int page = f.menu().CurrentPageId();
    CHECK(f.menu().IsDynamicPage(page));
    const auto& items = f.menu().GetPage(page).items;
    CHECK(items.size() >= 8);
    // Each is the option that lives in its own section: the same key and value.
    for (const MenuItem& item : items) {
        const MenuItem* own = f.menu().FindItem(item.key);
        CHECK(own != nullptr && own->value == item.value && own->index == item.index && own->target == item.target);
        CHECK(!item.help.empty());
    }
    for (int guard = 0; guard < 20 && f.menu().SelectedItem()->key != "Player/God mode"; ++guard) f.Press(Action::Down);
    f.Press(Action::Select);
    f.Frame(1500);
    CHECK(f.game.Drew("God mode: on") && *f.menu().FindItem("Player/God mode")->value);
    f.Press(Action::Favorite);
    CHECK(f.menu().IsFavorite("Player/God mode"));

    // What the game doesn't have isn't there, nor counted.
    FakeGame less{sidebar};
    less.unsupported = {"Player/God mode"};
    Trainer trainer(less);
    trainer.OnAction(Action::ToggleMenu, 1000.0);
    trainer.OnAction(Action::Select, 1016.0);
    CHECK(trainer.GetMenu().GetPage(trainer.GetMenu().CurrentPageId()).items.size() == items.size() - 1);
}

void PagesHaveTheMostUsedFirst() {
    Fixture f;
    // No section makes the player cross its pages to reach its options.
    for (const int page : {kPlayer, kVehicles, kWorld, kTeleport}) {
        const auto& items = f.menu().GetPage(page).items;
        bool pages = false;
        for (std::size_t i = 0; i < items.size(); ++i) {
            const bool submenu = items[i].type == ItemType::Submenu;
            if (page == kVehicles && items[i].label == "Spawn vehicle") {
                CHECK(i == 0);
                continue;
            }
            CHECK(submenu || !pages);
            pages = pages || submenu;
        }
    }
    Menu menu;
    const int main = menu.AddPage("Main menu", brand::kAccent), a = menu.AddPage("A", brand::kAccent), b = menu.AddPage("B", brand::kAccent);
    menu.AddSubmenu(main, "Page one", a);
    menu.AddAction(main, "Plain one", {});
    menu.AddSubmenu(main, "Page two", b);
    menu.AddAction(main, "Last", {});
    menu.AddAction(main, "Plain two", {});
    menu.AddAction(main, "First", {});
    menu.ArrangePage(main, {"First", "Not there", "*", "Page two", "Last"});
    std::string order;
    for (const MenuItem& item : menu.GetPage(main).items) order += item.label + ",";
    CHECK(order == "First,Plain one,Plain two,Page two,Last,Page one,");
    menu.ArrangePage(main, {"Last", ">", "Plain two"});
    order.clear();
    for (const MenuItem& item : menu.GetPage(main).items) order += item.label + ",";
    CHECK(order == "Last,Page two,Page one,Plain two,First,Plain one,");
    menu.ArrangePage(99, {"*"});  // no such page: nothing happens
}

void FavoritesPinAndPersist() {
    Fixture f;
    f.Go(kFavoritesRow);
    CHECK(f.menu().CurrentPageId() == kFavorites);
    f.Frame(500);
    CHECK(f.game.Drew("No favorites yet"));  // empty state explains itself
    // Long help wraps onto a second line.
    CHECK(f.game.DrewStartingWith("Press F (X on a gamepad) on any option"));
    CHECK(f.game.DrewStartingWith("here") || f.game.DrewStartingWith("it here") ||
          f.game.DrewStartingWith("pin it here"));

    f.Go(kPlayerRow);  // God mode
    f.Press(Action::Favorite);
    CHECK(f.menu().IsFavorite("Player/God mode"));
    f.Frame(100);
    CHECK(f.game.Drew("God mode added to favorites"));
    CHECK(f.game.icons[Icon::Star] == 1);  // a star after the label

    f.Go(kFavoritesRow);
    f.Frame(500);
    CHECK(f.game.Drew("God mode"));
    f.Press(Action::Select);  // works from the favorites page
    f.Frame();
    CHECK(f.game.Flag("Invincible"));

    f.Frame(1100);  // saved with the settings
    CHECK(f.game.storage.find("menu.favorites=Player/God mode") != std::string::npos);
    Fixture restarted(f.game.storage);
    CHECK(restarted.menu().IsFavorite("Player/God mode"));

    f.Press(Action::Favorite);  // unpin from the favorites page itself
    CHECK(!f.menu().IsFavorite("Player/God mode"));
    f.Frame(500);
    CHECK(f.game.Drew("No favorites yet"));
}

void OnlyRealOptionsCanBeFavorites() {
    Fixture f;
    f.Press(Action::ToggleMenu);
    f.Press(Action::Up);  // wraps to Search, the last row
    CHECK(f.menu().SelectedIndex() == kSearchRow);
    f.Press(Action::Favorite);  // Search is a tool, not an option
    CHECK(f.menu().Favorites().empty());
    f.Frame(100);
    CHECK(f.game.Drew("This option can't be a favorite"));

    // Saved favorites that no longer exist are forgotten.
    Fixture old("menu.favorites=Player/Removed option|Player/God mode\n");
    old.Go(kFavoritesRow);
    CHECK(old.menu().Favorites().size() == 1);
    old.Frame(500);
    CHECK(old.game.Drew("God mode"));
}

void FavoritesHaveALimit() {
    std::string many = "menu.favorites=";
    for (int i = 0; i < Menu::kMaxFavorites + 5; ++i) many += "Player/God mode|";
    Fixture f(many);
    CHECK(f.menu().Favorites().size() == 1);  // duplicates dropped

    Fixture g;
    g.Go(kSettingsRow, kHologramRow);
    for (int row = 0; row < 9; ++row) {  // every Hologram row
        g.Press(Action::Favorite);
        g.Press(Action::Down);
    }
    g.Go(kVehiclesRow);
    g.Press(Action::Select);  // the spawner: 3 rows
    for (int row = 0; row < 3; ++row) {
        g.Press(Action::Favorite);
        g.Press(Action::Down);
    }
    g.Go(kPlayerRow);
    for (int row = 0; row < 8; ++row) {  // 8 more fit
        g.Press(Action::Favorite);
        g.Press(Action::Down);
    }
    g.GoKey("Player/Never ragdoll");
    g.Press(Action::Favorite);  // then it's full
    CHECK(static_cast<int>(g.menu().Favorites().size()) == Menu::kMaxFavorites);
    g.Frame(100);
    CHECK(g.game.Drew("Favorites are full. Remove one first"));
}

void RecentRemembersUsedOptions() {
    Fixture f;
    f.Go(kRecentRow);
    f.Frame(500);
    CHECK(f.game.Drew("Nothing used yet"));

    f.Go(kPlayerRow, 3);  // Heal and armor
    f.Press(Action::Select);
    f.Go(kPlayerRow, 4);  // Clean up
    f.Press(Action::Select);
    f.Go(kPlayerRow, 3);  // Heal again: moves back to the top
    f.Press(Action::Select);
    CHECK(f.menu().Recent().size() == 2);
    CHECK(f.menu().Recent()[0] == "Player/Heal and armor");
    CHECK(f.menu().Recent()[1] == "Player/Clean up");

    f.Go(kVehiclesRow);
    f.Press(Action::Select);  // opening a submenu doesn't count
    CHECK(f.menu().Recent().size() == 2);

    f.Go(kRecentRow, 1);  // Clean up, from the recent page
    f.Press(Action::Select);
    CHECK(f.game.Calls("CleanPlayer") == 2);

    f.Frame(1100);
    Fixture restarted(f.game.storage);
    CHECK(restarted.menu().Recent().size() == 2);

    for (int i = 0; i < Menu::kMaxRecent + 4; ++i) {  // capped
        f.Go(kTeleportRow, 2);  // Forward
        f.Press(Action::Select);
        f.Go(kPlayerRow, i % 2 == 0 ? 10 : 11);
        f.Press(Action::Select);
    }
    CHECK(static_cast<int>(f.menu().Recent().size()) <= Menu::kMaxRecent);
}

void ProfilesSaveAndLoad() {
    Fixture f;
    f.Go(kPlayerRow);
    f.Press(Action::Select);  // God mode on
    f.Go(kSettingsRow, kMenuPositionRow);
    f.Press(Action::Right);   // menu on the right
    f.Go(kSettingsRow, kProfilesRow);
    f.Press(Action::Select);
    CHECK(f.menu().CurrentPageId() == kProfiles);
    f.Press(Action::Select);  // Save to profile 1
    f.Frame(100);
    CHECK(f.game.Drew("Options saved to profile 1"));

    f.Go(kPlayerRow);
    f.Press(Action::Select);  // God mode off
    f.Go(kSettingsRow, kMenuPositionRow);
    f.Press(Action::Left);    // menu back on the left
    f.Frame();
    CHECK(!f.game.Flag("Invincible") && !f.menu().rightSide);

    f.Go(kSettingsRow, kProfilesRow);
    f.Press(Action::Select);
    f.Press(Action::Down);    // Load
    f.Press(Action::Select);  // profile 1
    f.Frame(100);
    CHECK(f.game.Drew("Profile 1 loaded"));
    CHECK(f.game.Flag("Invincible") && f.menu().rightSide);

    f.Press(Action::Right);   // profile 2 is empty
    f.Press(Action::Select);
    f.Frame(100);
    CHECK(f.game.Drew("Profile 2 is empty"));

    f.Frame(1100);
    CHECK(f.game.storage.find("profile.1.player.god_mode=true") != std::string::npos);
    Fixture restarted(f.game.storage);
    restarted.Go(kSettingsRow, kProfilesRow);
    restarted.Press(Action::Select);
    restarted.Press(Action::Down, 2);  // Clear profile 1
    restarted.Press(Action::Select);
    restarted.Frame(100);
    CHECK(restarted.game.Drew("Profile 1 cleared"));
    restarted.Press(Action::Select);
    restarted.Frame(100);
    CHECK(restarted.game.Drew("Profile 1 is already empty"));
    restarted.Frame(1100);
    CHECK(restarted.game.storage.find("profile.1.") == std::string::npos);
}

// REQ-UX-004: profiles get names and travel as files.
void ProfilesHaveNamesAndFiles() {
    enum { kSaveTo, kLoad, kClear, kRename, kExport, kImport };
    Fixture f;
    f.Go(kPlayerRow);
    f.Press(Action::Select);  // God mode on
    f.Go(kSettingsRow, kProfilesRow);
    f.Press(Action::Select);
    f.Press(Action::Select);  // Save to profile 1
    f.Press(Action::Down, kRename - kSaveTo);
    f.game.answerText = true;
    f.game.typedText = "  Driving = fast\n";
    f.Press(Action::Select);
    f.Frame(100);
    CHECK(f.game.Drew("Profile 1 is now Driving fast"));
    f.Press(Action::Down);    // Export profile 1
    f.Press(Action::Select);
    f.Frame(100);
    CHECK(f.game.Drew("Saved vicex\\profiles\\profile-1.ini"));
    const std::string file = f.game.profileFiles["profile-1.ini"];
    CHECK(file.find("player.god_mode=true") != std::string::npos);
    CHECK(file.find("profile.name=Driving fast") != std::string::npos);
    CHECK(file.find("menu.open_key") == std::string::npos);  // the keyboard and pad aren't part of it
    f.Press(Action::Right);   // profile 2 is empty: nothing to export
    f.Press(Action::Select);
    f.Frame(100);
    CHECK(f.game.Drew("Profile 2 is empty"));
    f.Frame(1100);
    CHECK(f.game.storage.find("profile.1.name=Driving fast") != std::string::npos);

    // Another player's ViceX: import into profile 1, then load it.
    Fixture g;
    g.game.profileFiles["profile-1.ini"] = file + "menu.open_key=3\n";
    g.Go(kSettingsRow, kProfilesRow);
    g.Press(Action::Select);
    g.Press(Action::Down, kImport - kSaveTo);
    g.Press(Action::Select);
    g.Frame(100);
    CHECK(g.game.Drew("Profile 1 imported: Load uses it"));
    CHECK(g.menu().SelectedItem() != nullptr && g.menu().SelectedItem()->options.at(0) == "Profile 1: Driving fast");
    g.Press(Action::Up, kImport - kLoad);
    g.Press(Action::Select);  // Load profile 1
    g.Frame(100);
    CHECK(g.game.Flag("Invincible"));
    CHECK(g.trainer.OpenKeyName() == "F4");  // not taken from the file
    g.Press(Action::Down, kImport - kLoad);
    g.Press(Action::Right);   // profile 2: no file
    g.Press(Action::Select);
    g.Frame(100);
    CHECK(g.game.DrewStartingWith("Put profile-2.ini in vicex\\profiles"));  // on two lines
    Fixture restarted(f.game.storage);
    restarted.Go(kSettingsRow, kProfilesRow);
    restarted.Press(Action::Select);
    CHECK(restarted.menu().SelectedItem() != nullptr &&
          restarted.menu().SelectedItem()->options.at(0) == "Profile 1: Driving fast");
}

void OpenKeyIsConfigurable() {
    Fixture f;
    CHECK(f.trainer.OpenKeyName() == "F4");  // darner and larp use F5
    f.Go(kSettingsRow, kOpenKeyRow);
    f.Press(Action::Right);
    CHECK(f.trainer.OpenKeyName() == "F5");
    f.Frame(100);
    CHECK(f.game.Drew("The menu now opens with F5"));

    f.Go(kSettingsRow, kResetRow);  // reset keeps the key
    f.Press(Action::Select);
    CHECK(f.trainer.OpenKeyName() == "F5");

    // F5 chosen after the move is the player's: it stays.
    f.Frame(1100);
    Fixture restarted(f.game.storage);
    CHECK(restarted.trainer.OpenKeyName() == "F5");
    restarted.Frame(100);
    CHECK(!restarted.game.DrewStartingWith("The menu now opens with F4"));
    CHECK(Trainer::OpenKeyNames().size() == 10);
}

// REQ-UX-005: the welcome screen, once each time the game starts, over the game
// and never in its way.
void WelcomeScreen() {
    const auto shown = [](Fixture& f) { return f.game.Drew("Welcome to ViceX"); };
    const auto wait = [](Fixture& f, double ms) {
        for (double t = 0; t < ms; t += 100.0) f.Frame(100);
    };
    Fixture fresh("");
    fresh.game.inPlay = false;  // still loading: not yet
    wait(fresh, 5000);
    CHECK(!shown(fresh));
    fresh.game.inPlay = true;
    wait(fresh, 1000);
    CHECK(!shown(fresh));  // the save fades in first
    fresh.game.inScene = true;
    wait(fresh, 6000);
    CHECK(!shown(fresh));  // not over a cutscene
    fresh.game.inScene = false;
    wait(fresh, 4000);
    CHECK(shown(fresh));
    CHECK(fresh.game.Drew("Join our Discord"));
    CHECK(fresh.game.Drew("discord.gg/DhajENR5vJ"));
    CHECK(fresh.game.Drew("Leave a star on GitHub"));
    CHECK(fresh.game.Drew("github.com/DracoZs/ViceX"));
    CHECK(fresh.game.icons[Icon::Discord] == 1 && fresh.game.icons[Icon::GitHub] == 1);
    CHECK(fresh.game.Drew("F4"));
    CHECK(!fresh.trainer.GetMenu().IsOpen());
    wait(fresh, 11000);  // it goes by itself, and is saved as seen
    CHECK(!shown(fresh));
    CHECK(fresh.game.storage.find(std::string("menu.welcome_seen=") + kVersion) != std::string::npos);
    wait(fresh, 30000);  // not again in the same game
    CHECK(!shown(fresh) && fresh.game.dim == 0.0f);
    Fixture again(fresh.game.storage);  // the next one: again
    wait(again, 4000);
    CHECK(shown(again));
    CHECK(again.game.dim > 0.3f && again.game.dim < 0.6f);  // the game is darker behind it
    // The menu puts it away at once, and it stays away.
    again.Press(Action::ToggleMenu);
    again.Frame(16);
    wait(again, 200);
    CHECK(!shown(again) && again.game.dim == 0.0f);
    again.Press(Action::ToggleMenu);
    for (int i = 0; i < 300; ++i) {
        again.Frame(100);
        CHECK(!shown(again));
    }
    // The menu opened and closed while the save still loads doesn't use it up.
    Fixture early("");
    early.game.inPlay = false;
    wait(early, 1000);
    early.Press(Action::ToggleMenu);
    wait(early, 1000);
    early.Press(Action::ToggleMenu);
    wait(early, 1000);
    CHECK(!shown(early));
    early.game.inPlay = true;
    wait(early, 4000);
    CHECK(shown(early));
    // With another window in front it waits, and its ten seconds stop.
    Fixture away("");
    away.game.inFront = false;
    wait(away, 20000);
    CHECK(!shown(away));
    away.game.inFront = true;
    wait(away, 4000);
    CHECK(shown(away));
    away.game.inFront = false;
    wait(away, 30000);
    away.game.inFront = true;
    wait(away, 500);
    CHECK(shown(away));
    wait(away, 12000);
    CHECK(!shown(away));
    // Loading another save takes it away too, with nothing left dark.
    Fixture loading("");
    wait(loading, 4000);
    CHECK(shown(loading));
    loading.game.inPlay = false;
    loading.Frame(16);
    loading.Frame(16);
    CHECK(!shown(loading) && loading.game.dim == 0.0f);
    // Someone already in the menu isn't interrupted later.
    Fixture busy("");
    busy.Press(Action::ToggleMenu);
    wait(busy, 1000);
    busy.Press(Action::ToggleMenu);
    wait(busy, 8000);
    CHECK(!shown(busy));
    // Settings > Welcome screen: only new versions, and off.
    Fixture seen(std::string("menu.welcome=1\nmenu.welcome_seen=") + kVersion + "\n");
    wait(seen, 8000);
    CHECK(!shown(seen));
    Fixture updated("menu.welcome=1\nmenu.welcome_seen=1.0.0\n");
    wait(updated, 4000);
    CHECK(shown(updated));
    Fixture off("menu.welcome=2\n");
    wait(off, 8000);
    CHECK(!shown(off));
    // After a crash the notice about it comes alone.
    Fixture safe("");
    safe.trainer.StartSafe("Started safely");
    wait(safe, 8000);
    CHECK(!shown(safe));
}

// Reduce motion shows it in one step. With motion it comes in, and then it's
// the same drawing every frame: the overlay draws nothing while it stays.
void WelcomeWithoutMotion() {
    const auto start = [](Fixture& f) {
        while (f.now < 9000.0 && f.game.dim == 0.0f) f.Frame(16);
        CHECK(f.game.dim > 0.0f);
    };
    Fixture f("menu.reduce_motion=1\n");
    start(f);
    const float dim = f.game.dim;
    const std::string first = f.game.frameCalls;
    f.Frame(16);
    CHECK(f.game.frameCalls == first && f.game.dim == dim);
    Fixture moving("");
    start(moving);
    const float faint = moving.game.dim;
    moving.Frame(1300);
    CHECK(moving.game.dim > faint);
    const std::string settled = moving.game.frameCalls;
    const float dark = moving.game.dim;
    for (int i = 0; i < 400; ++i) {
        moving.Frame(16);
        CHECK(!settled.empty() && moving.game.frameCalls == settled && moving.game.dim == dark);
    }
}

void DiscordCopiesTheLink() {
    Fixture f;
    f.GoKey("Settings/Join our Discord");
    f.Press(Action::Select);
    f.Frame(300);
    CHECK(f.game.clipboard == kDiscord);
    CHECK(f.game.DrewStartingWith("The invite link is on"));
    f.game.hasClipboard = false;
    f.Press(Action::Select);
    f.Frame(300);
    CHECK(f.game.DrewStartingWith("Join us at"));
}

// REQ-UX-006: Reduce motion stills the menu without changing the player's own choices.
// The menu mustn't cost the game frames while nobody touches it: once open
// and settled, every look draws exactly the same frame again, which the
// overlay then doesn't draw at all (Overlay's PresentGate). A light or band
// that loops forever would redraw the menu every frame.
void MenuIsStillWhenLeftOpen() {
    for (int look = 0; look < 4; ++look) {
        Fixture f("menu.welcome=2\nmenu.style=" + std::to_string(look) + "\nmenu.style_aurora=1\nmenu.style_sidebar=1\n");
        f.Press(Action::ToggleMenu);
        for (int i = 0; i < 400; ++i) f.Frame(16);  // about 6 s at the game's pace: every opening effect is over
        const std::string first = f.game.frameCalls;
        CHECK(!first.empty());
        bool same = true;
        for (int i = 0; i < 240 && same; ++i) {
            f.Frame(16);
            same = f.game.frameCalls == first;
        }
        CHECK(same);
        if (!same) {
            // The first call that differs, to say what keeps moving.
            const std::string now = f.game.frameCalls;
            std::size_t at = 0;
            while (at < now.size() && at < first.size() && now[at] == first[at]) ++at;
            const std::size_t line = first.rfind('\n', at) == std::string::npos ? 0 : first.rfind('\n', at) + 1;
            std::printf("    look %d keeps changing: %s\n    now: %s\n", look, first.substr(line, first.find('\n', line) - line).c_str(),
                        now.substr(line, now.find('\n', line) - line).c_str());
        }
    }
}

// Settings > Menu sounds: off is off for all of them, the switch's own too, and it stays off.
void MenuSoundsCanBeOff() {
    Fixture f;
    f.GoKey("Settings/Menu sounds");
    f.game.sounds = 0;
    f.Press(Action::Down);
    f.Press(Action::Up);
    CHECK(f.game.sounds == 2);
    f.Press(Action::Select);
    f.Press(Action::Down);
    f.Press(Action::Up);
    f.Press(Action::Back);
    CHECK(f.game.sounds == 2);
    f.GoKey("Settings/Menu sounds");
    f.Press(Action::Select);
    CHECK(f.game.sounds == 3);  // on again: the switch is heard
    Fixture kept("menu.welcome=2\nmenu.sounds=0\n");
    kept.GoKey("Settings/Menu sounds");
    kept.Press(Action::Back);
    CHECK(kept.game.sounds == 0);
}

void ReduceMotionStillsTheMenu() {
    Fixture f("menu.welcome=2\nmenu.reduce_motion=1\n");
    f.Frame();
    CHECK(f.menu().reduceMotion && !f.menu().neon);
    CHECK(!f.menu().style.sweep && !f.menu().style.flicker);
    Fixture moving;
    moving.Frame();
    CHECK(!moving.menu().reduceMotion && moving.menu().neon && moving.menu().style.sweep);
    Menu menu;
    menu.chase = true;
    menu.reduceMotion = true;
    const brand::Rgba a = menu.TargetAccent(0), b = menu.TargetAccent(brand::kChaseFlashMs + 1.0);
    CHECK(a.r == b.r && a.g == b.g && a.b == b.b);  // steady, not flashing
    menu.reduceMotion = false;
    const brand::Rgba c = menu.TargetAccent(brand::kChaseFlashMs + 1.0);
    CHECK(a.r != c.r || a.b != c.b);
}

// REQ-UX-007: every palette the player can pick stays readable over the
// panel: text 4.5:1, accents, tints and marks 3:1 at least (WCAG).
void ThemesStayReadable() {
    using brand::ContrastRatio;
    const brand::Rgba panel = brand::kObsidianPanel;
    CHECK(ContrastRatio(brand::kText, panel) >= 4.5);
    CHECK(ContrastRatio(brand::kObsidianLabel, panel) >= 4.5);
    CHECK(ContrastRatio(brand::kObsidianValue, panel) >= 4.5);
    CHECK(ContrastRatio(brand::kObsidianHelp, panel) >= 4.5);
    CHECK(ContrastRatio(brand::kObsidianArrow, panel) >= 3.0);
    // Reactive accents: one per section, and police chase.
    for (const brand::Rgba c : {brand::kPlayer, brand::kVehicles, brand::kWeapons, brand::kWorld, brand::kTeleport,
                                brand::kFavorites, brand::kRecent, brand::kPartner, brand::kDisplay, brand::kSettings,
                                brand::kChaseRed, brand::kChaseBlue}) {
        CHECK(ContrastRatio(c, panel) >= 3.0);
    }
    // Every Fixed color and hologram tint, as the menu gets them from Settings.
    Fixture f;
    f.Go(kSettingsRow, kFixedColorRow);
    for (int i = 0; i < 5; ++i) {
        f.Frame();
        CHECK(ContrastRatio(f.menu().fixedAccent, panel) >= 3.0);
        f.Press(Action::Right);
    }
    f.Go(kSettingsRow, kHologramRow);
    f.Press(Action::Select);
    f.Press(Action::Down);  // Tint
    for (int i = 0; i < 6; ++i) {
        f.Frame();
        CHECK(ContrastRatio(f.menu().style.tint, brand::Rgba{brand::kGlass.r, brand::kGlass.g, brand::kGlass.b, 255}) >= 3.0);
        f.Press(Action::Right);
    }
    CHECK(brand::ContrastRatio({0, 0, 0, 255}, {255, 255, 255, 255}) > 20.9);
}

void AHostCanStartWithOtherKeys() {
    const auto keys = [](const std::string& saved, std::map<std::string, std::string> defaults) {
        FakeGame game(saved);
        game.defaultKeys = std::move(defaults);
        Trainer trainer(game);
        return trainer.OpenKeyName() + " " + trainer.WheelKeyName();
    };
    const std::map<std::string, std::string> mandy{{"menu.open_key", "F9"}, {"menu.wheel_key", "F11"}};
    CHECK(keys("", {}) == "F4 F3");
    CHECK(keys("", mandy) == "F9 F11");
    CHECK(keys("menu.open_key=0\nmenu.wheel_key=0\n", mandy) == "F4 F3");  // the player's own choice stays
    CHECK(keys("menu.open_key=nonsense\n", mandy) == "F9 F11");
    CHECK(keys("", {{"menu.open_key", "F99"}}) == "F4 F3");  // a key the menu can't have
}

void OldF5MovesToF4Once() {
    // Saved by a ViceX from before the move: F5 there was the old default.
    Fixture old("menu.open_key=1\nmenu.language=0\n");
    CHECK(old.trainer.OpenKeyName() == "F4");
    old.Frame(100);
    CHECK(old.game.DrewStartingWith("The menu now opens with F4"));
    old.Frame(1100);  // saved with the mark
    CHECK(old.game.storage.find("menu.open_key=0") != std::string::npos);
    CHECK(old.game.storage.find("menu.open_key_f4=") != std::string::npos);
    Fixture again(old.game.storage);
    CHECK(again.trainer.OpenKeyName() == "F4");
    again.Frame(100);
    CHECK(!again.game.DrewStartingWith("The menu now opens with F4"));

    // Another key chosen before the move stays as it was.
    Fixture f8("menu.open_key=5\n");
    CHECK(f8.trainer.OpenKeyName() == "F9");
    f8.Frame(100);
    CHECK(!f8.game.DrewStartingWith("The menu now opens with F4"));
}

void GamepadComboIsConfigurable() {
    Fixture f;
    CHECK(f.trainer.PadOpenCombo() == PadOpen::RbRight);
    f.Go(kSettingsRow, kPadOpenRow);
    f.Press(Action::Right);
    CHECK(f.trainer.PadOpenCombo() == PadOpen::LbRb);
    f.Frame(100);
    CHECK(f.game.DrewStartingWith("On a gamepad the menu now opens"));
    f.Press(Action::Right);
    CHECK(f.trainer.PadOpenCombo() == PadOpen::LsRs);
    f.Press(Action::Right);
    CHECK(f.trainer.PadOpenCombo() == PadOpen::Off);

    // Off saved before LS + RS took its place stays Off, once; a 2 saved
    // after that is LS + RS.
    Fixture oldOff("menu.pad_open=2\n");
    CHECK(oldOff.trainer.PadOpenCombo() == PadOpen::Off);
    oldOff.Frame(1100);
    Fixture oldOffAgain(oldOff.game.storage);
    CHECK(oldOffAgain.trainer.PadOpenCombo() == PadOpen::Off);
    Fixture sticks("menu.pad_open=2\nmenu.pad_open_sticks=true\n");
    CHECK(sticks.trainer.PadOpenCombo() == PadOpen::LsRs);

    // Kept by Reset and a restart, and not part of a profile.
    f.Go(kSettingsRow, kResetRow);
    f.Press(Action::Select);
    CHECK(f.trainer.PadOpenCombo() == PadOpen::Off);
    f.Frame(1100);
    Fixture restarted(f.game.storage);
    CHECK(restarted.trainer.PadOpenCombo() == PadOpen::Off);
    Fixture profiled("menu.welcome=2\nmenu.pad_open=1\nprofile.1.menu.pad_open=2\nprofile.1.player.god_mode=true\n");
    profiled.Go(kSettingsRow, kProfilesRow);
    profiled.Press(Action::Select);
    profiled.Press(Action::Down);    // Load
    profiled.Press(Action::Select);  // profile 1
    profiled.Frame(100);
    CHECK(profiled.game.Drew("Profile 1 loaded"));
    CHECK(profiled.trainer.PadOpenCombo() == PadOpen::LbRb);

    // The open combo opens and closes the menu, without moving in it.
    PadInput pad;
    PadState held;
    held.open = true;
    held.right = true;
    const auto actions = pad.Update(held, 0.0);
    CHECK(actions.size() == 1 && actions[0] == Action::ToggleMenu);
}

void FavoriteShortcutsRunFavorites() {
    Fixture f;
    CHECK(f.trainer.FavoriteShortcuts() == Trainer::FavoriteKeys::Off);  // off unless asked for
    f.GoKey("Player/Fast run");
    f.Press(Action::Favorite);
    f.Go(kPlayerRow);  // God mode
    f.Press(Action::Favorite);
    f.Press(Action::ToggleMenu);  // closed: shortcuts work without the menu
    CHECK(!f.menu().IsOpen());

    f.trainer.UseFavorite(2, 0.0);  // God mode, the second favorite
    f.Frame();
    CHECK(f.game.Flag("Invincible"));
    f.trainer.UseFavorite(1, 0.0);  // Fast run
    f.Frame();
    CHECK(f.game.Flag("FastRun"));
    f.trainer.UseFavorite(1, 0.0);  // and off again
    f.Frame();
    CHECK(!f.game.Flag("FastRun"));
    CHECK(!f.menu().IsOpen());

    f.trainer.UseFavorite(3, 0.0);
    f.Frame(100);
    CHECK(f.game.Drew("No favorite 3 to run"));

    f.Go(kSettingsRow, kFavoriteKeysRow);
    f.Press(Action::Right);
    CHECK(f.trainer.FavoriteShortcuts() == Trainer::FavoriteKeys::Ctrl);
    f.Frame(1100);
    CHECK(f.game.storage.find("menu.favorite_keys=1") != std::string::npos);
}

void AnyOptionCanHaveAKey() {
    Fixture f("menu.welcome=2\nmenu.style=0\nmenu.style_sidebar=1\nmenu.shortcuts=F9=Player/Fast run|XX=Player/God mode|F9=Player/God mode\n");
    CHECK(f.trainer.Shortcuts().size() == 1);  // no such key, and one already taken, are left out
    f.Go(kPlayerRow);  // God mode
    CHECK(!f.trainer.WaitingForKey());
    f.Press(Action::Shortcut);
    CHECK(f.trainer.WaitingForKey());
    f.trainer.PickKey(f.trainer.OpenKeyName(), 10.0);  // opens the menu: still waiting
    CHECK(f.trainer.WaitingForKey());
    f.trainer.PickKey("F7", 20.0);
    CHECK(!f.trainer.WaitingForKey() && f.trainer.Shortcuts().size() == 2);
    f.trainer.UseShortcut("F7", 30.0);  // not while the menu is open
    f.Frame();
    CHECK(!f.game.Flag("Invincible"));
    f.Press(Action::ToggleMenu);
    f.trainer.UseShortcut("F7", 40.0);
    f.Frame();
    CHECK(f.game.Flag("Invincible"));
    f.trainer.UseShortcut("F8", 50.0);  // nobody's
    f.Frame(1100);
    CHECK(f.game.storage.find("menu.shortcuts=F9=Player/Fast run|F7=Player/God mode") != std::string::npos);

    // The same key for another option moves it there; Backspace takes it away.
    f.GoKey("Player/Super jump");
    f.Press(Action::Shortcut);
    f.trainer.PickKey("F7", 60.0);
    CHECK(f.trainer.Shortcuts().size() == 2 && f.trainer.Shortcuts().back().option == "Player/Super jump");
    f.Press(Action::Shortcut);
    f.trainer.PickKey("", 70.0);
    CHECK(f.trainer.Shortcuts().size() == 1);
    f.trainer.PickKey("F6", 80.0);  // nobody is waiting
    CHECK(f.trainer.Shortcuts().size() == 1);

    // Settings lists them, and Select removes the one shown.
    f.Go(kSettingsRow, kShortcutKeysRow);
    f.Frame(500);
    CHECK(f.game.Drew("F9: Fast run"));
    f.Press(Action::Shortcut);  // any option that Select runs can have one
    CHECK(f.trainer.WaitingForKey());
    f.trainer.PickKey("", 90.0);
    f.Press(Action::Select);
    CHECK(f.trainer.Shortcuts().empty());
    f.Frame(1100);
    CHECK(f.game.Drew("None yet"));
    CHECK(f.game.storage.find("menu.shortcuts") == std::string::npos);

    // A submenu can't have one, and waiting ends by itself.
    f.Go(kSettingsRow, kHologramRow);
    Fixture g;
    g.Press(Action::ToggleMenu);
    g.Press(Action::Shortcut);  // on a section of the main menu, or on nothing
    CHECK(!g.trainer.WaitingForKey());
    g.Go(kPlayerRow);
    g.Press(Action::Shortcut);
    CHECK(g.trainer.WaitingForKey());
    g.Press(Action::ToggleMenu);
    g.Frame();
    CHECK(!g.trainer.WaitingForKey());
    CHECK(Trainer::ShortcutKeyNames().size() == 54);
}

void SomeGameOptionsAreNotSaved() {
    GameOption clean{"World", "Clean screen", "", GameOption::Kind::Toggle, {}};
    clean.saved = false;
    Fixture f("menu.welcome=2\nmenu.style=0\nmenu.style_sidebar=1\ngame.world.clean_screen=true\n",
              {clean, GameOption{"World", "No trains", "", GameOption::Kind::Toggle, {}}});
    f.Frame();
    CHECK(!f.game.Flag("Game:World/Clean screen"));  // on in an old file: still off
    f.GoKey("World/Clean screen");
    f.Press(Action::Select);
    f.GoKey("World/No trains");
    f.Press(Action::Select);
    f.Frame(1100);
    CHECK(f.game.Flag("Game:World/Clean screen") && f.game.Flag("Game:World/No trains"));
    CHECK(f.game.storage.find("game.world.no_trains=true") != std::string::npos);
    CHECK(f.game.storage.find("clean_screen") == std::string::npos);
}

void HelpLineDescribesTheSelection() {
    Fixture f;
    f.Go(kPlayerRow);  // God mode
    f.Frame(500);
    CHECK(f.game.Drew("You can't be hurt or killed"));
    f.Press(Action::Down);
    f.Frame();
    CHECK(f.game.DrewStartingWith("Clears your wanted level as soon as you get"));

    // Every option on a fixed page has a help line (a typo in a help key would
    // leave one without).
    const Menu& menu = f.menu();
    for (int page = 0; page < menu.PageCount(); ++page) {
        if (page == kSearch || page == kFavorites || page == kRecent) continue;
        for (const auto& item : menu.GetPage(page).items) {
            if (item.help.empty()) std::printf("  no help: %s\n", item.key.c_str());
            CHECK(!item.help.empty());
        }
    }

    // Display > Help line turns it off.
    f.Go(kDisplayRow, 5);
    f.Press(Action::Select);
    f.Go(kPlayerRow);
    f.Frame(500);
    CHECK(!f.game.Drew("You can't be hurt or killed"));
}

void AnnouncesForScreenReaders() {
    Fixture f;
    f.Press(Action::ToggleMenu);
    f.Frame();
    CHECK(f.game.AnnouncedContaining("ViceX menu, Main menu. Essentials, submenu, 1 of 13"));
    f.Press(Action::Down, kPlayerRow);
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.AnnouncedContaining("Player. God mode, off, 1 of 9. You can't be hurt or killed"));
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.AnnouncedContaining("God mode: on"));  // its notification, read once
    CHECK(!f.game.AnnouncedContaining("God mode, on"));
    f.Press(Action::Down, 2);  // Wanted level
    f.Press(Action::Right);
    f.Frame();
    CHECK(f.game.AnnouncedContaining("Wanted level, 1"));
    // A toggle without a notification still says its new state.
    f.Go(kSettingsRow, kChaseRow);
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.AnnouncedContaining("Chase colors when wanted, off"));
    f.Press(Action::Back);
    f.Press(Action::Back);
    f.Frame();
    CHECK(f.game.AnnouncedContaining("Menu closed"));
}

// ---------- Settings ----------

// ---------- The game's own options ----------

void GameOptionsJoinTheirPages() {
    using K = GameOption::Kind;
    const std::vector<GameOption> own{
        {"Player", "Police ignore you", "The police leave you alone", K::Toggle, {}},
        {"World", "Lightning", "A bolt of lightning", K::Action, {}},
        {"World", "Rain", "How hard it rains", K::Choice, {"None", "Heavy"}},
        {"Nowhere", "Lost", "", K::Action, {}},
    };
    Fixture f({}, own);
    f.GoKey("Player/Police ignore you");
    f.Frame(500);
    CHECK(f.game.Drew("Police ignore you"));
    CHECK(f.game.Drew("The police leave you alone"));  // its help line
    f.Press(Action::Select);
    f.Frame();
    f.Frame();
    CHECK(f.game.Flag("Game:Player/Police ignore you"));
    CHECK(f.game.Calls("Game:Player/Police ignore you") == 2);
    f.Press(Action::Select);
    f.Frame();
    f.Frame();
    CHECK(!f.game.Flag("Game:Player/Police ignore you"));
    CHECK(f.game.Calls("Game:Player/Police ignore you") == 3);  // one call to undo it, none after

    f.GoKey("World/Rain");  // in World's Weather & sky group
    f.Press(Action::Right);
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.Drew("Rain: 1"));  // the notice the game gave back
    f.GoKey("World/Lightning");
    f.Press(Action::Select);
    CHECK(f.game.used.size() == 2 && f.game.used[0] == std::make_pair(std::string("World/Rain"), 1) &&
          f.game.used[1] == std::make_pair(std::string("World/Lightning"), 0));
    for (const auto& [key, value] : f.game.used) CHECK(key != "Nowhere/Lost");  // no such page
}

void GameTogglesAreSaved() {
    const std::vector<GameOption> own{{"Player", "Police ignore you", "", GameOption::Kind::Toggle, {}}};
    std::string saved;
    {
        Fixture f({}, own);
        f.GoKey("Player/Police ignore you");
        f.Press(Action::Select);
        f.Frame(1500);
        saved = f.game.storage;
        CHECK(saved.find("game.player.police_ignore_you=") != std::string::npos);
    }
    Fixture again(saved, own);
    again.Frame();
    CHECK(again.game.Flag("Game:Player/Police ignore you"));  // on again after a restart

    again.Go(kSettingsRow, kResetRow);
    again.Press(Action::Select);
    again.Frame();
    CHECK(!again.game.Flag("Game:Player/Police ignore you"));  // Reset turns it off
}

void ResetTurnsEverythingOff() {
    Fixture f;
    f.Go(kPlayerRow);
    f.Press(Action::Select);  // God mode on
    f.GoKey("Player/Fast run");
    f.Press(Action::Select);  // Fast run on
    f.Go(kSettingsRow, kMenuPositionRow);
    f.Press(Action::Right);   // menu on the right
    f.Frame();
    CHECK(f.game.Flag("Invincible") && f.game.Flag("FastRun") && f.menu().rightSide);

    f.Go(kSettingsRow, kResetRow);
    f.Press(Action::Select);
    f.Frame();
    CHECK(!f.game.Flag("Invincible") && !f.game.Flag("FastRun"));
    CHECK(!f.menu().rightSide);
    const int calls = f.game.Calls("Invincible");
    f.Frame();
    CHECK(f.game.Calls("Invincible") == calls);  // no longer applied every frame
}

void SettingsParseAndSerialize() {
    const Settings s = Settings::Parse(
        "# comment\r\n player.god_mode = yes \nbroken line\nmenu.fixed_color=3\nnumber=12x\n");
    CHECK(s.GetBool("player.god_mode", false));
    CHECK(s.GetInt("menu.fixed_color", 0) == 3);
    CHECK(s.GetInt("number", 7) == 7);  // not a number: fallback
    CHECK(s.GetBool("missing", true));  // missing: fallback
    CHECK(s.GetString("broken line", "-") == "-");

    Settings out;
    out.SetBool("a", true);
    out.SetInt("b", -4);
    out.SetString("c", "1.00,2.00,3.00");
    const Settings back = Settings::Parse(out.Serialize());
    CHECK(back.GetBool("a", false));
    CHECK(back.GetInt("b", 0) == -4);
    CHECK(back.GetString("c", "") == "1.00,2.00,3.00");
}

void SettingsSurviveARestart() {
    std::string saved;
    {
        Fixture f;
        f.Go(kPlayerRow);
        f.Press(Action::Select);  // God mode on
        f.Go(kDisplayRow);
        f.Press(Action::Select);  // Speedometer on
        f.Go(kSettingsRow, kMenuPositionRow);
        f.Press(Action::Right);   // menu on the right
        f.GoKey("Teleport/Save location");  // to slot 1
        f.Press(Action::Select);
        f.Frame(1500);
        CHECK(f.game.saves == 1);
        f.Frame(1500);
        CHECK(f.game.saves == 1);  // nothing changed, nothing saved
        saved = f.game.storage;
    }
    CHECK(saved.find("player.god_mode=true") != std::string::npos);
    CHECK(saved.find("display.speedometer=true") != std::string::npos);
    CHECK(saved.find("menu.position=1") != std::string::npos);
    CHECK(saved.find("teleport.slot1=1.00,2.00,3.00") != std::string::npos);

    Fixture restarted(saved);
    restarted.game.inVehicle = true;
    restarted.Frame();
    CHECK(restarted.game.Flag("Invincible"));  // god mode is back without touching the menu
    CHECK(restarted.menu().rightSide);
    CHECK(restarted.game.Drew("km/h"));
    restarted.game.position = {9.0f, 9.0f, 9.0f};
    restarted.GoKey("Teleport/Go to location");  // slot 1
    restarted.Press(Action::Select);
    CHECK(restarted.game.position.x == 1.0f);
}

// ---------- Gamepad and animation ----------

void PadPressesAndRepeats() {
    PadInput pad;
    PadState up;
    up.up = true;
    CHECK(pad.Update(up, 0.0).size() == 1);
    CHECK(pad.Update(up, 100.0).empty());  // held, not repeating yet
    auto repeated = pad.Update(up, 450.0);
    CHECK(repeated.size() == 1 && repeated[0] == Action::Up);
    CHECK(pad.Update(up, 500.0).empty());
    CHECK(pad.Update(up, 565.0).size() == 1);
    CHECK(pad.Update(PadState{}, 600.0).empty());

    PadState select;
    select.select = true;
    CHECK(pad.Update(select, 700.0).size() == 1);
    CHECK(pad.Update(select, 2000.0).empty());  // Select never repeats
}

void PadOpenComboOnlyOpens() {
    PadInput pad;
    PadState combo;
    combo.open = true;
    combo.right = true;
    const auto actions = pad.Update(combo, 0.0);
    CHECK(actions.size() == 1 && actions[0] == Action::ToggleMenu);

    PadState stillRight;  // RB released, D-pad right still held
    stillRight.right = true;
    CHECK(pad.Update(stillRight, 50.0).empty());
    CHECK(pad.Update(stillRight, 2000.0).empty());  // no surprise repeats
    CHECK(pad.Update(PadState{}, 2100.0).empty());
    const auto again = pad.Update(stillRight, 2200.0);
    CHECK(again.size() == 1 && again[0] == Action::Right);
}

void GamePagesAndLiveChoices() {
    using K = GameOption::Kind;
    const std::vector<GameOption> own{
        {"Tools", "Crosshair", "", K::Choice, {"Off", "Dot", "Cross"}, true},
        {"Tools", "Game info", "", K::Action, {}},
    };
    const std::vector<GamePage> pages{{"Tools", brand::kAccent, Icon::None}};
    const auto used = [](const FakeGame& game, const std::string& key, int value) {
        return std::find(game.used.begin(), game.used.end(), std::make_pair(key, value)) != game.used.end();
    };
    std::string saved;
    {
        Fixture f({}, own, pages);
        f.Frame();
        f.Go(kPartnerRow + 1);  // the game's page comes after Partner on the main menu
        f.GoKey("Tools/Crosshair");  // under the pages Tools has first
        f.Frame();
        CHECK(f.game.Drew("Crosshair"));
        CHECK(f.game.Drew("Game info"));
        f.Press(Action::Right);  // a live choice is used as soon as it changes
        CHECK(used(f.game, "Tools/Crosshair", 1));
        f.Frame(1500);
        saved = f.game.storage;
        CHECK(saved.find("game.tools.crosshair=1") != std::string::npos);
    }
    Fixture again(saved, own, pages);
    again.Frame();
    CHECK(used(again.game, "Tools/Crosshair", 1));  // used again when ViceX starts
    again.Go(kSettingsRow + 1, kResetRow);  // Settings moved down a row by the game's page
    again.Press(Action::Select);
    again.Frame();
    CHECK(used(again.game, "Tools/Crosshair", 0));  // Reset puts it back
}

void NestedGamePagesJoinTheirParents() {
    using K = GameOption::Kind;
    const std::vector<GameOption> own{
        {"Body and clothes", "Random outfit", "", K::Action, {}},
        {"Missions", "Skip stage", "", K::Action, {}},
        {"NPCs", "Everyone flees", "", K::Toggle, {}},
        {"ESP", "People", "", K::Toggle, {}},
    };
    const std::vector<GamePage> pages{
        {"Body and clothes", brand::kPlayer, Icon::SectionPlayer, "Player"},
        {"NPCs", brand::kWorld, Icon::SectionWorld, "World"},
        {"Missions", brand::kTeleport, Icon::SectionTeleport},
        {"ESP", brand::kDisplay, Icon::SectionDisplay, "Display"},
    };
    {
        Fixture f({}, own, pages);
        f.Press(Action::ToggleMenu);
        f.Frame(500);
        // Only top-level game pages join Main menu; nested ones live inside their parent pages.
        CHECK(f.game.Drew("Missions"));
        CHECK(!f.game.Drew("Body and clothes"));
        CHECK(!f.game.Drew("NPCs"));
        CHECK(!f.game.Drew("ESP"));

        f.Go(kPlayerRow);
        f.Frame(500);
        CHECK(f.game.Drew("Body and clothes"));
        f.GoKey("Player/Body and clothes");  // the options come first
        CHECK(f.menu().SelectedItem()->lead == Icon::None);
        f.Press(Action::Select);
        f.Frame(500);
        CHECK(f.menu().TargetAccent(f.now) == brand::kPlayer);
        CHECK(f.game.Drew("Random outfit"));
        f.Press(Action::Select);
        CHECK(f.game.used.size() == 1 && f.game.used[0].first == "Body and clothes/Random outfit");

        f.Go(kWorldRow);
        f.Frame(500);
        CHECK(f.game.Drew("NPCs"));
        f.GoKey("World/NPCs");
        f.Press(Action::Select);
        f.Frame(500);
        CHECK(f.menu().TargetAccent(f.now) == brand::kWorld);
        CHECK(f.game.Drew("People"));  // NPCs' options are grouped
        f.Press(Action::Select);
        f.Frame(500);
        CHECK(f.game.Drew("Everyone flees"));

        f.Go(kDisplayRow + 1);  // shifted by Missions on Main menu
        f.Frame(500);
        CHECK(f.game.Drew("ESP"));
        f.GoKey("Display/ESP");
        f.Press(Action::Select);
        f.Frame(500);
        CHECK(f.menu().TargetAccent(f.now) == brand::kDisplay);
        CHECK(f.game.Drew("People"));
    }
    // An empty nested page is pruned from its parent page by RemoveUnsupported.
    FakeGame prunedGame({}, own, pages);
    prunedGame.unsupported = {"ESP/People"};
    Trainer pruned(prunedGame);
    bool hasEspRow = false;
    for (int p = 0; p < pruned.GetMenu().PageCount(); ++p) {
        for (const auto& item : pruned.GetMenu().GetPage(p).items) {
            if (item.key == "Display/ESP") hasEspRow = true;
        }
    }
    CHECK(!hasEspRow);
}

void ChoicesTheGameReadsLater() {
    using K = GameOption::Kind;
    const std::vector<GameOption> own{
        {"Tools", "Parameter", "", K::Choice, {"Nothing read yet"}, true},
    };
    const std::vector<GamePage> pages{{"Tools", brand::kAccent, Icon::None}};
    Fixture f({}, own, pages);
    f.GoKey("Tools/Parameter");
    f.Frame();
    CHECK(f.game.Drew("Nothing read yet"));
    f.game.newChoices.push_back({"Tools/Parameter", {"Bounty: 0", "Heat: 2"}});
    f.Frame();
    CHECK(f.game.Drew("Bounty: 0"));
    f.Press(Action::Right);
    f.Frame();
    CHECK(f.game.Drew("Heat: 2"));
    // Fewer labels than the pick: back to the first.
    f.game.newChoices.push_back({"Tools/Parameter", {"Bounty: 5"}});
    f.Frame();
    CHECK(f.game.Drew("Bounty: 5"));
    f.game.newChoices.push_back({"Tools/Nothing like it", {"x"}});
    f.Frame();  // a key the menu doesn't have changes nothing
    CHECK(f.game.Drew("Bounty: 5"));
}

void RowsDontOverlap() {
    // A long name next to a long value, on a 16:9 and a 4:3 screen: the
    // value is shortened to its share of the row and the name ends before it.
    using K = GameOption::Kind;
    const std::vector<GameOption> own{
        {"Tools", "A rather long option name here", "", K::Choice,
         {"A value far too long to fit beside the option's name"}, true},
    };
    const std::vector<GamePage> pages{{"Tools", brand::kAccent, Icon::None}};
    for (float aspect : {16.0f / 9.0f, 4.0f / 3.0f, 21.0f / 9.0f}) {
        Fixture f({}, own, pages);
        f.game.aspect = aspect;
        f.Go(kPartnerRow + 1);
        f.Frame();
        // Sidebar also shows the selected option in a card under the list: the
        // row's name starts furthest left, and its value (on the right) starts furthest right.
        std::pair<float, float> name{1.0f, 0.0f}, value{0.0f, 0.0f};
        bool cut = false;
        for (const auto& [text, span] : f.game.drawn) {
            if (text == "A rather long option name here" && span.first < name.first) name = span;
            if (text.rfind("A val", 0) == 0 && span.first > value.first) {  // a narrow row keeps little of it
                value = span;
                cut = text.size() > 3 && text.compare(text.size() - 3, 3, "...") == 0;
            }
        }
        CHECK(cut);
        CHECK(name.second > name.first && value.second > value.first);
        CHECK(name.second <= value.first);
    }
}

// ---------- Languages ----------

int Holes(const char* text, const char* hole) {
    int count = 0;
    for (const char* at = std::strstr(text, hole); at != nullptr; at = std::strstr(at + std::strlen(hole), hole)) ++count;
    return count;
}

void TranslationTablesAreWhole() {
    std::set<std::string> english;
    for (std::size_t i = 0; i < lang::data::kRowCount; ++i) {
        const auto& row = lang::data::kRows[i];
        for (const char* text : row.text) CHECK(text != nullptr && *text != '\0');
        if (row.text[0] == nullptr) continue;
        CHECK(english.insert(row.text[0]).second);  // each English text once
        for (int l = 1; l < lang::kLanguageCount; ++l) {
            if (row.text[l] == nullptr) continue;
            // The same parts to fill in, and the same printf fields, in every language.
            const bool same = Holes(row.text[l], "{}") == Holes(row.text[0], "{}") &&
                              Holes(row.text[l], "%") == Holes(row.text[0], "%");
            if (!same) std::printf("  row \"%s\", language %d\n", row.text[0], l);
            CHECK(same);
        }
    }
    for (int l = 1; l < lang::kLanguageCount; ++l) CHECK(lang::EntryCount(l) == lang::data::kRowCount);
    CHECK(lang::Names().size() == static_cast<std::size_t>(lang::kLanguageCount));
    CHECK(lang::Names().front() == "English");
}

void ReadsCriminalProfileLevels() {
    namespace t = vicex::gta6::temper;
    // The game's level, overridden by the condition.
    CHECK(t::Shown(7, 0) == t::kProfessional && t::Shown(5, 0) == t::kHardened);
    CHECK(t::Shown(4, 0) == t::kViolent && t::Shown(2, 0) == t::kPsychopath);
    CHECK(t::Shown(6, 0) == t::kNoRecord);
    CHECK(t::Shown(7, 3) == t::kIrredeemable && t::Shown(7, 1) == t::kPsychopath && t::Shown(5, 2) == t::kPsychopath);
    // The bands, measured in the game.
    CHECK(t::OfValue(20.0f) == t::kProfessional && t::OfValue(-10.0f) == t::kProfessional);
    CHECK(t::OfValue(-11.0f) == t::kHardened && t::OfValue(-40.0f) == t::kHardened);
    CHECK(t::OfValue(-41.0f) == t::kViolent && t::OfValue(-70.0f) == t::kViolent);
    CHECK(t::OfValue(-71.0f) == t::kPsychopath && t::OfValue(-200.0f) == t::kPsychopath);
    // Each level's target is in its band, above -90, and reads back as it.
    for (int level = 0; level < t::kLevels; ++level) {
        const t::Target target = t::For(level);
        CHECK(target.value > -90.0f);
        CHECK(t::At(level, target.value, target.condition));
        if (level != t::kIrredeemable) CHECK(target.condition == 0 && t::OfValue(target.value) == level);
    }
    CHECK(t::For(t::kIrredeemable).condition == 3);
    // Off its level: moved by a crime, or cracked.
    CHECK(!t::At(t::kHardened, -45.0f, 0) && !t::At(t::kHardened, -26.0f, 3) && !t::At(t::kIrredeemable, -86.0f, 0));
    static_assert(t::kJason == 0x257E5BAC && t::kLucia == 0x2FE5AF54, "joaat of jason and lucia");
}

void SetsRelationshipLevels() {
    namespace r = vicex::gta6::relation;
    // Each tier in the middle of its range; the game's usual thresholds.
    CHECK(r::Score(0, 25, 50, 75) == 12 && r::Score(1, 25, 50, 75) == 37);
    CHECK(r::Score(2, 25, 50, 75) == 62 && r::Score(3, 25, 50, 75) == 100);
    // Thresholds out of reason are kept sane; each tier stays above the one below.
    CHECK(r::Score(0, 0, 0, 0) == 7 && r::Score(1, 0, 0, 0) == 27 && r::Score(2, 0, 0, 0) == 55);
    CHECK(r::Score(0, 999, 999, 999) == 22 && r::Score(1, 999, 999, 999) == 60 && r::Score(2, 999, 999, 999) == 87);
    for (int t1 : {10, 30, 60}) {
        for (int t2 : {35, 55, 90}) {
            CHECK(r::Score(0, t1, t2, 80) < r::Score(1, t1, t2, 80));
            CHECK(r::Score(1, t1, t2, 80) < r::Score(2, t1, t2, 80));
            CHECK(r::Score(2, t1, t2, 80) < r::Score(3, t1, t2, 80));
        }
    }
    CHECK(std::string(r::kNames[r::kInseparable]) == "Inseparable" && std::string(r::kNames[r::kBroken]) == "Broken off");
}

void LoadsTranslationFiles() {
    // A file for a built-in language fixes it; another code adds a language.
    auto notes = lang::LoadFile("es", "\xEF\xBB\xBF# fixes\r\nGod mode = Modo DIOS\r\n");
    CHECK(notes.size() == 1 && notes[0] == "Language Español (lang\\es.txt): 1 texts");
    CHECK(lang::Count() == lang::kLanguageCount);
    notes = lang::LoadFile("IT", "language: Italiano\n"
                                 "God mode = Modalità dio\n"
                                 "{} spawned = {} generato\n"
                                 "Settings = \n"
                                 "Teleported to {} = Teletrasportato\n"
                                 "no separator here\n");
    CHECK(notes.size() == 3);  // two lines skipped, then the language
    CHECK(lang::Count() == lang::kLanguageCount + 1);
    CHECK(lang::Names().back() == "Italiano");
    lang::Set(static_cast<int>(lang::Language::Spanish));
    CHECK(lang::Tr("God mode") == "Modo DIOS");  // the file wins
    CHECK(lang::Tr("Settings") == "Ajustes");    // the rest stays built in
    lang::Set(lang::kLanguageCount);
    CHECK(lang::Tr("God mode") == "Modalità dio");
    CHECK(lang::Tr("Car A spawned") == "Car A generato");
    CHECK(lang::Tr("Settings") == "Settings");  // not translated: English
    CHECK(lang::Tr("Teleported to waypoint") == "Teleported to waypoint");
    lang::ClearLoaded();
    CHECK(lang::Count() == lang::kLanguageCount && lang::Current() == 0);
    lang::Set(static_cast<int>(lang::Language::Spanish));
    CHECK(lang::Tr("God mode") != "Modo DIOS");
    lang::Set(0);
}

// The languages that come as files (lang/*.txt): each whole, with the menu's
// texts as they are now, and none longer than its line can hold in two.
void ShippedLanguageFilesAreWhole() {
    const std::filesystem::path folder = std::filesystem::exists("../lang") ? "../lang" : "lang";
    const auto notes = lang::LoadFolder(folder);
    CHECK(notes.size() == 6);  // one line a language, and none about a line skipped
    CHECK(lang::Count() == lang::kLanguageCount + 6);
    for (const char* code : {"it", "ja", "ko", "pl", "pt", "tr"}) {
        const int language = lang::Find(code);
        CHECK(language >= lang::kLanguageCount);
        CHECK(std::string(lang::Code(language)) == code);
        CHECK(lang::EntryCount(language) == lang::EntryCount(static_cast<int>(lang::Language::German)));
    }
    CHECK(lang::Find("xx") == -1);

    // The choice is kept by its code: another file added moves the numbers.
    Fixture f("menu.language=99\nmenu.language_code=ko\n");
    f.Frame();
    CHECK(lang::Current() == lang::Find("ko"));
    CHECK(lang::Tr("God mode") == "무적 모드");
    f.Press(Action::ToggleMenu);
    f.Frame(1500);
    CHECK(f.game.storage.find("menu.language_code=ko") != std::string::npos);
    const std::string saved = f.game.storage;
    lang::ClearLoaded();
    lang::LoadFile("aa", "language: Aa\nGod mode = Aa\n");
    lang::LoadFile("ko", "language: Korean\nGod mode = K\n");
    Fixture moved(saved);
    moved.Frame();
    CHECK(lang::Tr("God mode") == "K");
    lang::ClearLoaded();
    Fixture gone(saved);  // its file is gone: English
    gone.Frame();
    CHECK(lang::Current() == 0);

    // Korean breaks at its spaces, and no Japanese line starts with a full stop.
    lang::LoadFolder(folder);
    for (const char* code : {"ja", "ko"}) {
        Fixture g(std::string("menu.language=99\nmenu.language_code=") + code + "\n");
        g.GoKey("Player/Fly mode");
        g.Frame(500);
        const std::string fly = lang::Tr("Fly where the camera looks, through walls. Space or X rises, Ctrl or B sinks, Shift or A is faster");
        std::size_t pieces = 0;
        for (std::string label : g.game.labels) {
            if (label.size() > 3 && label.compare(label.size() - 3, 3, "...") == 0) label.resize(label.size() - 3);  // cut
            const auto at = fly.find(label);
            if (label.size() < 7 || at == std::string::npos) continue;
            ++pieces;
            CHECK(label.compare(0, 3, "。") != 0 && label.compare(0, 3, "、") != 0);
            if (code == std::string("ko") && at > 0) CHECK(fly[at - 1] == ' ');
        }
        CHECK(pieces >= 2);
    }
    lang::ClearLoaded();
    lang::Set(0);
}

void TranslatesText() {
    lang::Set(static_cast<int>(lang::Language::French));
    CHECK(lang::Tr("God mode") == "Mode dieu");
    CHECK(lang::Tr("God mode: on") == "Mode dieu : activé");               // a pattern, its part translated too
    CHECK(lang::Tr("Teleported to waypoint") == "Téléporté au point de passage");  // a whole match beats a pattern
    CHECK(lang::Tr("Seagull spawned") == "Seagull est apparu");             // a name with no translation stays
    CHECK(lang::Tr("Freeze time set to 12") == "Figer l'heure réglé sur 12");  // two parts
    CHECK(lang::Tr("ViceX 1.0.0. Credits: WorldSmith (research and development) and Cavs") ==
          "ViceX 1.0.0. Crédits : WorldSmith (recherche et développement) et Cavs");
    CHECK(lang::Tr("Saved 23808 stats to vicex\\stats-dump-1.txt") == "23808 stats enregistrées dans vicex\\stats-dump-1.txt");
    CHECK(lang::Tr("Criminal profile: Hardened") == "Profil criminel : Endurci");
    CHECK(lang::Tr("Relationship: Inseparable") == "Relation : Inséparables");
    CHECK(lang::Tr("Mission: no mission is running") == "Mission : aucune mission en cours");
    CHECK(lang::Tr("Criminal profile: 256 values read from the game's stats") ==
          "Profil criminel : 256 valeurs lues dans les statistiques du jeu");  // the longer pattern wins
    CHECK(lang::Tr("Nothing like this") == "Nothing like this");
    CHECK(lang::Tr("") == "");
    lang::Set(static_cast<int>(lang::Language::Chinese));
    CHECK(lang::Tr("Settings") == "设置");
    lang::Set(static_cast<int>(lang::Language::German));
    CHECK(lang::Tr("Weapons") == "Waffen");
    lang::Set(99);  // out of range: English
    CHECK(lang::Current() == 0);
    CHECK(lang::Tr("God mode") == "God mode");

    // Search finds an option by its name in the menu's language too.
    Menu menu;
    const int main = menu.AddPage("Main menu", brand::kAccent);
    const int results = menu.AddPage("Search", brand::kAccent);
    bool god = false;
    menu.AddToggle(main, "God mode", &god);
    menu.EnableSearch(results);
    CHECK(menu.ShowSearchResults("dieu", 0.0) == 0);
    lang::Set(static_cast<int>(lang::Language::French));
    CHECK(menu.ShowSearchResults("dieu", 0.0) == 1);
    CHECK(menu.ShowSearchResults("god", 0.0) == 1);  // English still works
    lang::Set(0);
}

void TracesWhatIsUsedFirst() {
    // The log line naming a row comes before its action: if the action brings
    // the game down, it is the last line in vicex.log.
    Menu menu;
    const int main = menu.AddPage("Main menu", brand::kAccent);
    std::vector<std::string> events;
    menu.trace = [&](const std::string& what) { events.push_back("trace " + what); };
    menu.AddAction(main, "Spawn", [&] { events.push_back("ran Spawn"); });
    bool god = false;
    menu.AddToggle(main, "God mode", &god, [&](bool on) { events.push_back(on ? "god on" : "god off"); });
    int hour = 0;
    menu.AddChoice(main, "Hour", {"6:00", "12:00"}, &hour, [&](int) { events.push_back("hour set"); });
    int look = 0;
    menu.AddChoice(main, "Look", {"A", "B"}, &look, {}, [&] { events.push_back("look applied"); });
    menu.HandleAction(Action::ToggleMenu, 0.0);
    menu.HandleAction(Action::Select, 0.0);
    menu.HandleAction(Action::Down, 0.0);
    menu.HandleAction(Action::Select, 0.0);
    menu.HandleAction(Action::Down, 0.0);
    menu.HandleAction(Action::Right, 0.0);
    menu.HandleAction(Action::Down, 0.0);
    menu.HandleAction(Action::Select, 0.0);
    const std::vector<std::string> want{"trace Main menu/Spawn",   "ran Spawn",
                                        "trace Main menu/God mode on", "god on",
                                        "trace Main menu/Hour = 12:00", "hour set",
                                        "trace Main menu/Look = A",    "look applied"};
    CHECK(events == want);
    if (events != want) {
        for (const auto& e : events) std::printf("  got: %s\n", e.c_str());
    }
}

void LanguageSetting() {
    Fixture f;
    f.Go(kSettingsRow, kLanguageRow);
    CHECK(f.menu().SelectedItem()->label == "Language");
    f.Press(Action::Right);  // Français
    f.Frame(500);
    CHECK(lang::Current() == static_cast<int>(lang::Language::French));
    CHECK(f.game.Drew("Paramètres"));  // the page's name
    CHECK(f.game.Drew("Langue"));
    CHECK(f.game.Drew("Français"));    // language names stay in their own language
    CHECK(f.game.DrewStartingWith("Langue du menu"));  // the notice
    f.Frame(1500.0);
    CHECK(f.game.storage.find("menu.language=1") != std::string::npos);

    // Reset to defaults keeps the language, like the open key.
    f.Go(kSettingsRow, kResetRow);
    f.Press(Action::Select);
    f.Frame();
    CHECK(lang::Current() == static_cast<int>(lang::Language::French));

    // It comes back with the settings.
    Fixture g(f.game.storage);
    g.Frame();
    CHECK(lang::Current() == static_cast<int>(lang::Language::French));
    g.Press(Action::ToggleMenu);
    g.Frame(500);
    CHECK(g.game.Drew("Menu principal"));
    CHECK(g.game.Drew("Joueur"));

    // Chinese help wraps between characters, as it has no spaces.
    Fixture c("menu.language=4\n");
    c.GoKey("Player/Fly mode");  // the longest help line
    c.Frame(500);
    const std::string fly = lang::Tr("Fly where the camera looks, through walls. Space or X rises, Ctrl or B sinks, Shift or A is faster");
    bool wrapped = false;
    for (const auto& label : c.game.labels) {
        if (label.size() < fly.size() && fly.rfind(label, 0) == 0 && label.size() > 6) wrapped = true;
    }
    CHECK(wrapped);
    lang::Set(0);
}

void AnimationsSettle() {
    AnimatedFloat value(0.0f);
    value.SetTarget(10.0f, 0.0, 100);
    value.Update(0.0);
    CHECK(value.Value() == 0.0f);
    value.Update(50.0);
    CHECK(value.Value() > 5.0f && value.Value() < 10.0f);  // ease-out is past halfway at half time
    value.Update(100.0);
    CHECK(value.Value() == 10.0f);

    CHECK(brand::Lerp(brand::Rgba{0, 0, 0, 0}, brand::Rgba{255, 255, 255, 255}, 1.0f) ==
          (brand::Rgba{255, 255, 255, 255}));
    CHECK(brand::Fade(brand::Rgba{10, 20, 30, 200}, 0.5f).a == 100);
}

void Run(void (*test)()) {
    ++g_tests;
    test();
}

}  // namespace

// The overlay draws a frame only when it differs from the one on screen
// (REQ-REL-001): the same commands in the same place are skipped, any change
// at all is drawn, and after the overlay was hidden the next frame is drawn.
struct FakeCommand {
    int kind = 0;
    float x = 0, y = 0;
    std::string text;
    bool operator==(const FakeCommand& other) const {
        return kind == other.kind && x == other.x && y == other.y && text == other.text;
    }
};

void OverlaySkipsUnchangedFrames() {
    gta6::PresentGate<FakeCommand> gate;
    const std::vector<FakeCommand> menu{{0, 10, 20, ""}, {1, 12, 22, "God mode"}};
    const gta6::FramePlace place{100, 50, 400, 300};

    CHECK(gate.ShouldPresent(menu, place));  // nothing on screen yet
    gate.Presented(menu, place);
    CHECK(!gate.ShouldPresent(menu, place));  // the same frame again
    CHECK(!gate.ShouldPresent(menu, place));
    CHECK(gate.Skipped() == 2 && gate.Presented() == 1);

    auto moved = menu;
    moved[1].y = 22.5f;  // half a pixel is a change
    CHECK(gate.ShouldPresent(moved, place));
    auto renamed = menu;
    renamed[1].text = "God mode ";
    CHECK(gate.ShouldPresent(renamed, place));
    auto longer = menu;
    longer.push_back({0, 0, 0, ""});
    CHECK(gate.ShouldPresent(longer, place));
    CHECK(gate.ShouldPresent(std::vector<FakeCommand>{}, place));

    // The game's window moved: same drawing, other place.
    CHECK(gate.ShouldPresent(menu, gta6::FramePlace{101, 50, 400, 300}));
    CHECK(gate.ShouldPresent(menu, gta6::FramePlace{100, 50, 401, 300}));

    gate.Invalidate();  // hidden: what's on screen is unknown
    CHECK(gate.ShouldPresent(menu, place));
    gate.Presented(menu, place);
    CHECK(!gate.ShouldPresent(menu, place));
    CHECK(gate.Skipped() == 3 && gate.Presented() == 2);
}

// Safe start (REQ-REL-006): after a game that ended early, every option is
// off for one run, and settings.ini keeps the player's options until they
// change one.
void SafeStartTurnsSavedOptionsOff() {
    std::string saved;
    {
        Fixture f;
        f.Go(kPlayerRow);
        f.Press(Action::Select);  // God mode on
        f.Frame(1500);
        saved = f.game.storage;
        CHECK(saved.find("player.god_mode=1") != std::string::npos ||
              saved.find("player.god_mode=true") != std::string::npos);
    }
    {
        Fixture normal(saved);
        normal.Frame();
        CHECK(normal.game.Flag("Invincible"));  // a normal start brings it back
    }
    Fixture f(saved);
    f.trainer.StartSafe("Safe start: every option is off this time (the last game ended early)");
    f.Frame();
    CHECK(!f.game.Flag("Invincible"));
    CHECK(f.game.AnnouncedContaining("Safe start"));
    f.Frame(1500);
    f.Frame(1500);
    CHECK(f.game.storage == saved);  // nothing written: the next start has God mode again

    f.GoKey("Player/Fast run");
    f.Press(Action::Select);  // the player changes something: that is saved, with God mode off
    f.Frame(1500);
    CHECK(f.game.storage != saved);
    CHECK(f.game.storage.find("player.fast_run=") != std::string::npos);
    CHECK(f.game.Flag("FastRun") && !f.game.Flag("Invincible"));
}

void SafeStartFiles() {
    namespace safe = gta6::safe;
    std::error_code error;
    const auto folder = std::filesystem::temp_directory_path() / ("vicex-safe-test-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::filesystem::remove_all(folder, error);
    std::filesystem::create_directories(folder);
    CHECK(safe::Begin(folder) == safe::Why::None);            // first start
    CHECK(std::filesystem::exists(folder / safe::kRunningFile));
    CHECK(safe::Begin(folder) == safe::Why::EndedEarly);      // the last one never got to Stable
    safe::Stable(folder);
    CHECK(!std::filesystem::exists(folder / safe::kRunningFile));
    CHECK(safe::Begin(folder) == safe::Why::None);            // a good run before it
    safe::Stable(folder);
    std::ofstream(folder / safe::kAskFile) << "\n";
    CHECK(safe::Begin(folder) == safe::Why::AskedFor);        // asked for, once
    CHECK(!std::filesystem::exists(folder / safe::kAskFile));
    safe::Stable(folder);
    CHECK(safe::Begin(folder) == safe::Why::None);
    std::filesystem::remove_all(folder, error);
}

// ---------- Copies of the saves (SaveGuard) ----------

std::filesystem::path ScratchFolder(const char* what) {
    const auto folder = std::filesystem::temp_directory_path() /
                        (std::string(what) + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::error_code error;
    std::filesystem::remove_all(folder, error);
    std::filesystem::create_directories(folder);
    return folder;
}

void PutFile(const std::filesystem::path& file, const std::string& text) {
    std::filesystem::create_directories(file.parent_path());
    std::ofstream(file, std::ios::binary | std::ios::trunc) << text;
}

std::string GetFile(const std::filesystem::path& file) {
    std::ifstream in(file, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in), {});
}

void FindsEachHostsSaves() {
    namespace s = gta6::saves;
    const auto root = ScratchFolder("vicex-saves-");
    std::map<std::wstring, std::wstring> set{{L"APPDATA", (root / "roaming").wstring()}, {L"LOCALAPPDATA", (root / "local").wstring()}};
    const s::Env env = [&](const wchar_t* name) { const auto it = set.find(name); return it == set.end() ? std::wstring() : it->second; };
    const auto make = [&](const std::filesystem::path& data) {
        const auto saves = data / "7952987A" / "saves";
        std::filesystem::create_directories(saves);
        return saves;
    };
    CHECK(s::HostOf("C:\\x\\VODKA.exe") == "vodka" && s::HostOf("larp.exe") == "larp" && s::HostOf("darner.exe") == "darner");
    CHECK(s::HostOf("vodka-continued.exe") == "vodka");
    CHECK(s::HostOf("vodka-native.exe") == "vodka");  // the same saves with either renderer
    CHECK(s::HostOf("larp-znver5.exe") == "larp" && s::HostOf("Tequila.exe") == "tequila" && s::HostOf("merlin.exe") == "tequila");
    CHECK(s::HostOf("victory.exe") == "darlinglucia" && s::HostOf("DarlingLucia.exe") == "darlinglucia");
    CHECK(s::HostOf("victory-amd.exe") == "bogdy" && s::HostOf("bogdy.exe") == "bogdy" && s::HostOf("bogdy-engine.exe") == "bogdy-nvidia");
    CHECK(s::HostOf("victory-suspect.exe") == "suspect" && s::HostOf("coroq-engine.exe") == "coroq" && s::HostOf("kelvaroq-engine.exe") == "kelvaroq");
    CHECK(s::HostOf("suspect-classic.exe") == "suspect" && s::HostOf("suspect-classic-znver5.exe") == "suspect" &&
          s::HostOf("Suspect-Native.exe") == "suspect-native");
    CHECK(s::HostOf("leonida.exe") == "mandy" && s::HostOf("leonida-native-game.exe") == "mandy");
    CHECK(s::HostOf("game.exe") == "other");
    CHECK(s::FindSaves(root / "v" / "vodka.exe", env).empty());  // none yet
    const auto vodka = make(root / "roaming" / "app.skuza.vodka" / "data");
    const auto darner = make(root / "local" / "darner" / "data");
    const auto larp = make(root / "larp" / "data");
    CHECK(s::FindSaves(root / "v" / "vodka.exe", env) == vodka);
    CHECK(s::FindSaves(root / "d" / "darner.exe", env) == darner);
    CHECK(s::FindSaves(root / "larp" / "bin" / "larp.exe", env) == larp);
    const auto tequila = make(root / "teq" / "runner" / "data");
    CHECK(s::FindSaves(root / "teq" / "runner" / "bin" / "tequila.exe", env) == tequila);
    CHECK(s::FindSaves(root / "teq" / "runner" / "bin" / "merlin.exe", env) == tequila);  // MERLIN, its new name
    // From 0.8 on tequila.exe is in its own folder, and its native renderer's game a folder below: the same saves.
    CHECK(s::FindSaves(root / "teq08" / "native" / "tequila.exe", env).empty());
    const auto tequilaLauncher = make(root / "roaming" / "app.tequila.launcher" / "data");
    CHECK(s::FindSaves(root / "teq08" / "native" / "tequila.exe", env) == tequilaLauncher);
    const auto tequila08 = make(root / "teq08" / "data");
    CHECK(s::FindSaves(root / "teq08" / "tequila.exe", env) == tequila08);
    CHECK(s::FindSaves(root / "teq08" / "native" / "tequila.exe", env) == tequila08);
    CHECK(s::FindSaves(root / "x" / "victory.exe", env).empty() && s::FindSaves(root / "x" / "victory-amd.exe", env).empty());
    const auto lucia = make(root / "local" / "DarlingLucia" / "data");
    const auto bogdy = make(root / "local" / "VIctoryBogdy" / "data");
    CHECK(s::FindSaves(root / "x" / "victory.exe", env) == lucia);
    CHECK(s::FindSaves(root / "x" / "victory-amd.exe", env) == bogdy);
    CHECK(s::FindSaves(root / "x" / "bogdy-engine.exe", env).empty());  // each edition has its own
    const auto bogdyNvidia = make(root / "local" / "Bogdy" / "data");
    CHECK(s::FindSaves(root / "x" / "bogdy-engine.exe", env) == bogdyNvidia);
    CHECK(s::FindSaves(root / "x" / "victory-amd.exe", env) == bogdy);
    CHECK(s::FindSaves(root / "x" / "victory-suspect.exe", env).empty() && s::FindSaves(root / "x" / "coroq-engine.exe", env).empty());
    const auto suspect = make(root / "local" / "VIctorySuspect" / "data");
    const auto coroq = make(root / "local" / "Coroq" / "data");
    CHECK(s::FindSaves(root / "x" / "victory-suspect.exe", env) == suspect);
    CHECK(s::FindSaves(root / "x" / "coroq-engine.exe", env) == coroq);
    // Suspect 3.0: its folder's new name comes first, and each engine has its own saves, never darner's.
    CHECK(s::FindSaves(root / "x" / "suspect-classic.exe", env) == suspect);
    const auto suspectNew = make(root / "local" / "Suspect" / "data");
    CHECK(s::FindSaves(root / "x" / "suspect-classic.exe", env) == suspectNew);
    CHECK(s::FindSaves(root / "local" / "Suspect" / "native" / "suspect-native.exe", env).empty());
    const auto suspectNative = make(root / "local" / "Suspect" / "native" / "home" / "data");
    CHECK(s::FindSaves(root / "x" / "suspect-native.exe", env) == suspectNative);
    CHECK(s::FindSaves(root / "local" / "Suspect" / "native" / "native" / "suspect-native.exe", env) == suspectNative);
    const auto suspectElsewhere = make(root / "Mi Suspect" / "native" / "home" / "data");
    CHECK(s::FindSaves(root / "Mi Suspect" / "native" / "suspect-native.exe", env) == suspectElsewhere);
    CHECK(s::FindSaves(root / "Mi Suspect" / "native" / "native" / "suspect-native.exe", env) == suspectElsewhere);
    CHECK(s::FindSaves(root / "x" / "kelvaroq-engine.exe", env).empty());
    const auto kelvaroq = make(root / "local" / "Kelvaroq" / "data");
    CHECK(s::FindSaves(root / "x" / "kelvaroq-engine.exe", env) == kelvaroq);
    CHECK(s::FindSaves(root / "x" / "leonida.exe", env).empty());
    const auto leonida = make(root / "local" / "leonida" / "data");
    CHECK(s::FindSaves(root / "x" / "leonida.exe", env) == leonida);
    const auto mandy = make(root / "roaming" / "app.mandy.launcher" / "data");
    set[L"LEONIDA_NATIVE_DATA_DIR"] = (root / "roaming" / "app.mandy.launcher" / "data").wstring();
    CHECK(s::FindSaves(root / "x" / "leonida-native-game.exe", env) == mandy);  // the folder it was told comes first
    const auto portable = make(root / "x" / "data");
    CHECK(s::FindSaves(root / "x" / "victory-amd.exe", env) == portable);  // its data beside it comes first
    // vodka-continued started without its launcher: larp's folder, or one of its own beside it.
    const auto continued = root / "c" / "vodka-continued.exe";
    CHECK(s::FindSaves(continued, env) == vodka);
    const auto shared = make(root / "local" / "larp" / "data");
    CHECK(s::FindSaves(continued, env) == shared);
    const auto beside = make(root / "c" / "data");
    CHECK(s::FindSaves(continued, env) == beside);
    // Its native renderer's game, in a folder of the cache: the same as without the launcher.
    const auto continuedNative = root / "cache" / "generation-1" / "vodka-native.exe";
    CHECK(s::FindSaves(continuedNative, env) == shared);
    // What the host was told wins: a data folder of the player's own.
    const auto own = make(root / "mine");
    set[L"LARP_DATA_DIR"] = (root / "mine").wstring();
    CHECK(s::FindSaves(root / "v" / "vodka.exe", env) == own);
    CHECK(s::FindSaves(continued, env) == own);
    CHECK(s::FindSaves(continuedNative, env) == own);  // what its launcher tells it
    CHECK(s::FindSaves(root / "teq08" / "native" / "tequila.exe", env) == own);  // Tequila passes larp's variable on
    CHECK(s::FindSaves(root / "x" / "victory.exe", env) == own);
    CHECK(s::FindSaves(root / "x" / "victory-amd.exe", env) == portable);  // not victory-bogdy's
    CHECK(s::FindSaves(root / "d" / "darner.exe", env) == darner);  // not darner's
    set[L"DARNER_HOME"] = (root / "home").wstring();
    CHECK(s::FindSaves(root / "d" / "darner.exe", env) == darner);  // that home has none
    const auto home = make(root / "home" / "data");
    CHECK(s::FindSaves(root / "d" / "darner.exe", env) == home);
    CHECK(s::CopiesFolder("vodka", env) == root / "local" / "ViceX" / "save-copies" / "vodka");
    const auto apart = [&](const wchar_t* name) { return std::wstring(name) == L"VICEX_INSTALLER_HOME" ? (root / "test").wstring() : env(name); };
    CHECK(s::CopiesFolder("vodka", apart) == root / "test" / "save-copies" / "vodka");
    std::error_code error;
    std::filesystem::remove_all(root, error);
}

void CopiesTheSaves() {
    namespace s = gta6::saves;
    const auto root = ScratchFolder("vicex-copies-");
    const auto saves = root / "saves", copies = root / "copies";
    const std::time_t noon = 1797000000;
    CHECK(s::Copy(saves, copies, s::Why::Start, noon).how == s::Made::How::NoSaves);
    const auto slot = saves / "0009" / "SARC0015~1";
    PutFile(slot / "v3" / "0", "autosave three");
    PutFile(slot / "v3" / "manifest", "m3");
    PutFile(slot / "v4.new" / "0", "half wri");  // the game is writing this one
    PutFile(saves / "0009" / "Player~2" / "v1" / "0", std::string(5000, 'p'));

    const auto first = s::Copy(saves, copies, s::Why::Start, noon);
    CHECK(first.how == s::Made::How::Copied && first.files == 3 && first.bytes == 14 + 2 + 5000);
    const auto kept = copies / first.name;
    CHECK(GetFile(kept / "saves" / "0009" / "SARC0015~1" / "v3" / "0") == "autosave three");
    CHECK(!std::filesystem::exists(kept / "saves" / "0009" / "SARC0015~1" / "v4.new"));
    const std::string note = GetFile(kept / s::kNoteFile);
    CHECK(note.find("from=" + saves.u8string()) != std::string::npos && note.find("why=start") != std::string::npos);
    CHECK(GetFile(slot / "v3" / "0") == "autosave three");  // the saves themselves are untouched

    // The same saves aren't copied again on their own, but are when you ask.
    CHECK(s::Copy(saves, copies, s::Why::BeforeChange, noon + 60).how == s::Made::How::Same);
    CHECK(s::Copy(saves, copies, s::Why::Asked, noon + 60).how == s::Made::How::Copied);
    // The game saved: a new copy.
    std::filesystem::remove_all(slot / "v3");
    PutFile(slot / "v4" / "0", "autosave four");
    const auto second = s::Copy(saves, copies, s::Why::BeforeChange, noon + 120);
    CHECK(second.how == s::Made::How::Copied);
    const auto all = s::Copies(copies);
    CHECK(all.size() == 3 && all.front() == second.name && all.back() == first.name);
    // Two in the same second don't share a folder.
    CHECK(s::Copy(saves, copies, s::Why::Asked, noon + 60).name != all[1]);
    // One cut short isn't a copy.
    std::filesystem::create_directories(copies / "2030-01-01_000000-start.part" / "saves");
    std::filesystem::create_directories(copies / "2030-01-01_000001-start" / "saves");
    CHECK(s::Copies(copies).size() == 4);
    std::error_code error;
    std::filesystem::remove_all(root, error);
}

void OldCopiesGo() {
    namespace s = gta6::saves;
    // Newest first: 8 of today, then one or two a day.
    std::vector<std::string> names;
    for (int hour = 18; hour > 10; --hour) names.push_back("2026-12-22_" + std::to_string(hour) + "0000-before-change");
    for (int day = 21; day > 11; --day) {
        names.push_back("2026-12-" + std::to_string(day) + "_200000-start");
        names.push_back("2026-12-" + std::to_string(day) + "_100000-start");
        names.push_back("2026-12-" + std::to_string(day) + "_090000-yours");
    }
    names.push_back("someone-elses-folder");
    const auto old = s::TooOld(names);
    const auto gone = [&](const std::string& name) { return std::find(old.begin(), old.end(), name) != old.end(); };
    CHECK(!gone("2026-12-22_130000-before-change"));  // the newest six
    CHECK(gone("2026-12-22_120000-before-change") && gone("2026-12-22_110000-before-change"));
    CHECK(!gone("2026-12-21_200000-start") && gone("2026-12-21_100000-start"));  // a day's newest
    CHECK(!gone("2026-12-16_200000-start") && gone("2026-12-15_200000-start"));  // seven days
    for (const auto& name : old) CHECK(name.find("-yours") == std::string::npos && name != "someone-elses-folder");
    CHECK(s::TooOld({names.begin(), names.begin() + 6}).empty());
}

// ---------- The last crash (CrashReport) ----------

const char* const kCrashesLog =
    "unix time 1000, process 77\r\n"
    "vodka: unhandled exception 0xc0000005 at nvwgf2umx.dll+0x1f5412 (read 0x207: nothing mapped there)\r\n"
    "  rax 0xff rbx 0x1\r\n  #0  nvwgf2umx.dll+0x1f5412\r\n  #1  vodka.exe+0x2d29be\r\n  #2  vodka-image-b99f.dll+0x28e9ae7\r\n\r\n"
    "unix time 2000, process 88, darner v2026.12.05.01\n"
    "darner: unhandled exception 0xc0000005 at darner-image-b99f.dll+0x10 (write 0x0: nothing mapped there)\n"
    "  #0  darner-image-b99f.dll+0x10\n  #1  core-88-1.dll+0x99\n  title said: something\n  #2  KERNEL32.DLL+0x2dda7\n\n";

void ReadsWhatTheHostRecorded() {
    namespace c = gta6::crash;
    c::Record record;
    CHECK(!c::FindRecord(kCrashesLog, 99, 0, record) && !c::FindRecord("", 77, 0, record) && !c::FindRecord(kCrashesLog, 0, 0, record));
    CHECK(!c::FindRecord(kCrashesLog, 77, 1500, record));  // an older game that had the same number
    CHECK(c::FindRecord(kCrashesLog, 77, 900, record));
    CHECK(record.at == 1000 && record.frames.size() == 3 && record.what.rfind("unhandled exception 0xc0000005 at nvwgf2umx.dll", 0) == 0);
    auto verdict = c::Judge(record, {});
    CHECK(verdict.where == c::Where::Graphics && verdict.module == "nvwgf2umx.dll" && !verdict.viceXUnder);
    CHECK(c::FindRecord(kCrashesLog, 88, 1990, record) && record.frames.size() == 3);
    verdict = c::Judge(record, {});
    CHECK(verdict.where == c::Where::Game && verdict.viceXUnder);

    const auto judge = [](std::vector<std::string> frames, std::vector<std::string> mods = {}) {
        c::Record r;
        r.what = "unhandled exception 0xc0000005 at " + frames.front() + " (read 0x0)";
        r.frames = std::move(frames);
        return c::Judge(r, mods);
    };
    CHECK(judge({"core-88-1.dll+0x1", "vodka-image-b.dll+0x1"}).where == c::Where::ViceX);
    CHECK(judge({"FightClub.asi+0x1", "core-88-1.dll+0x1"}, {"fightclub.asi"}).where == c::Where::OtherMod);
    // Windows's own code: whoever called it.
    CHECK(judge({"ntdll.dll+0x1", "KERNELBASE.dll+0x1", "ViceHook.dll+0x5", "vodka-image-b.dll+0x1"}, {"ViceHook.dll"}).module == "vicehook.dll");
    CHECK(judge({"ntdll.dll+0x1", "KERNEL32.DLL+0x1"}).where == c::Where::Windows);
    CHECK(judge({"larp.exe+0x1"}).where == c::Where::Host);
    CHECK(judge({"larp-znver5.exe+0x1"}).where == c::Where::Host && judge({"tequila.exe+0x1"}).where == c::Where::Host);
    CHECK(judge({"merlin.exe+0x1"}).where == c::Where::Host && judge({"xbox-image-b99f.dll+0x1"}).where == c::Where::Game);
    CHECK(judge({"victory.exe+0x1"}).where == c::Where::Host && judge({"victory-amd.exe+0x1"}).where == c::Where::Host);
    CHECK(judge({"victory-suspect.exe+0x1"}).where == c::Where::Host && judge({"coroq-engine.exe+0x1"}).where == c::Where::Host &&
          judge({"kelvaroq-engine.exe+0x1"}).where == c::Where::Host);
    CHECK(judge({"suspect-classic.exe+0x1"}).where == c::Where::Host && judge({"suspect-classic-znver5.exe+0x1"}).where == c::Where::Host);
    CHECK(judge({"leonida.exe+0x1"}).where == c::Where::Host && judge({"leonida-image-b99f.dll+0x1"}).where == c::Where::Game);
    CHECK(judge({"suspect-image-b99f.dll+0x1"}).where == c::Where::Game && judge({"coroq-image-b99f.dll+0x1"}).where == c::Where::Game);
    CHECK(judge({"tequila-image-b99f.dll+0x1"}).where == c::Where::Game && judge({"bogdy-image-b99f.dll+0x1"}).where == c::Where::Game);
    CHECK(judge({"something.dll+0x1"}).where == c::Where::Unknown);
    // Darner Native: the exe is the game, and its library the host.
    const auto judgeNative = [](const char* frame) {
        c::Record r;
        r.what = std::string("unhandled exception 0xc0000005 at ") + frame + " (read 0x0)";
        return c::Judge(r, {}, true).where;
    };
    CHECK(judgeNative("darner.exe+0x4d9dab0") == c::Where::Game && judgeNative("darner_native.dll+0x1") == c::Where::Host);
    CHECK(judgeNative("leonida-native-game.exe+0x4d9dab0") == c::Where::Game && judgeNative("leonida_native.dll+0x1") == c::Where::Host);
    CHECK(judgeNative("larp.exe+0x4d9dab0") == c::Where::Game && judgeNative("larp_runtime.dll+0x1") == c::Where::Host &&
          judgeNative("larp_hal.dll+0x1") == c::Where::Host);
    CHECK(judgeNative("tequila.exe+0x4d9dab0") == c::Where::Game && judgeNative("tequila_native.dll+0x1") == c::Where::Host);
    CHECK(judgeNative("suspect-native.exe+0x4d9dab0") == c::Where::Game && judgeNative("suspect_native.dll+0x1") == c::Where::Host);
    CHECK(judgeNative("hustler_game.dll+0x1") == c::Where::Host);  // vodka-continued's; its game is a larp.exe
    CHECK(judge({"darner.exe+0x1"}).where == c::Where::Host);
    CHECK(c::Judge({}, {}).where == c::Where::Unknown);
}

void TellsTheLastCrash() {
    namespace c = gta6::crash;
    const auto root = ScratchFolder("vicex-crash-");
    c::Session now;
    now.process = 88;
    now.started = 1990;
    now.vicex = "9.9.9";
    now.host = "darner";
    c::Report last;
    {
        c::Keeper keeper;
        CHECK(!keeper.Begin(root, root / "crashes.log", now, false, last));  // the first game
        keeper.Mods({"FightClub.asi"});
        for (int i = 0; i < 20; ++i) keeper.Used("Player/Option " + std::to_string(i));
        keeper.Used("Sandbox/Tornado on");
        keeper.Playing(180);
    }
    PutFile(root / "settings.ini", "# x\r\nplayer.god_mode=true\r\nplayer.fly_mode=false\r\nmenu.animated_logo=true\r\nhologram.flicker=true\r\n");
    PutFile(root / "crashes.log", kCrashesLog);
    now.process = 91;
    now.started = 3000;
    {
        c::Keeper keeper;
        CHECK(keeper.Begin(root, root / "crashes.log", now, false, last));
    }
    CHECK(last.recorded && last.session.vicex == "9.9.9" && last.session.playing == 180 && last.session.used.size() == 12);
    CHECK(last.session.used.back() == "Sandbox/Tornado on" && last.session.mods == std::vector<std::string>{"FightClub.asi"});
    CHECK(last.session.on == std::vector<std::string>{"player.god_mode"});
    CHECK(last.Notice().find("The last game crashed") == 0);
    const std::string report = GetFile(root / c::kReportFile);
    CHECK(report == last.Text() && report.find("Sandbox/Tornado on") != std::string::npos && report.find("3 min") != std::string::npos);
    CHECK(report.find("darner-image-b99f.dll+0x10") != std::string::npos && report.find(":\\") == std::string::npos);
    // That game left no record: a normal end says nothing, an early one says only that.
    now.process = 95;
    {
        c::Keeper keeper;
        CHECK(!keeper.Begin(root, root / "crashes.log", now, false, last));
    }
    now.process = 96;
    {
        c::Keeper keeper;
        CHECK(keeper.Begin(root, root / "crashes.log", now, true, last));
    }
    CHECK(!last.recorded && last.Notice().find("ended early") != std::string::npos && last.Notice().find("game crashed") == std::string::npos);
    std::error_code error;
    std::filesystem::remove_all(root, error);
}

void FixesEverythingAtOnce() {
    Fixture f;
    Menu& menu = const_cast<Menu&>(f.menu());
    f.game.wantedLevel = 3;
    f.game.inVehicle = true;
    CHECK(menu.UseOption("Player/Fix everything", 0.0));
    CHECK(f.game.wantedLevel == 0 && f.game.Calls("Repair") == 1 && f.game.Calls("Flip") == 1);
}

void ListsWhatIsOn() {
    Fixture f;
    Menu& menu = const_cast<Menu&>(f.menu());
    CHECK(menu.Active().empty());  // no preference is counted: some of those are on from the start
    CHECK(menu.UseOption("Player/God mode", 0.0) && menu.UseOption("Player/Super jump", 0.0));
    const auto on = menu.Active();
    CHECK(on.size() == 2 && on[0] == "Player/God mode" && on[1] == "Player/Super jump");
    const auto open = [&] {
        f.Press(Action::ToggleMenu);
        for (int guard = 0; guard < 40 && (menu.SelectedItem() == nullptr || menu.SelectedItem()->label != "On now"); ++guard) f.Press(Action::Down);
        f.Press(Action::Select);
    };
    const auto rows = [&] { return menu.GetPage(menu.CurrentPageId()).items; };
    open();
    CHECK(rows().size() == 3 && rows()[0].label == "Turn everything off" && rows()[1].label == "God mode");
    f.Press(Action::Select);
    CHECK(menu.Active().empty());
    f.Press(Action::Back);
    f.Press(Action::Select);
    CHECK(rows().size() == 2 && rows()[1].label == "Nothing is on");
}

void CountsFramesLost() {
    using gta6::FpsLost;
    const auto near = [](float a, float b) { return a > b - 0.01f && a < b + 0.01f; };
    CHECK(near(FpsLost(100, 1000, 100), 11.11f));  // 9 ms of game and 1 of ViceX: 111 FPS without it
    CHECK(near(FpsLost(60, 11, 60), 0.04f));
    CHECK(near(FpsLost(60, 100, 30), 0.18f));  // work done every other frame weighs half
    CHECK(FpsLost(-1, 100, 60) == 0 && FpsLost(60, -1, 60) == 0 && FpsLost(60, 100, 0) == 0);
    CHECK(FpsLost(60, 1e9f, 60) < 541);  // never endless
}

void NotesShowWithTheOption() {
    for (const MenuLook look : {MenuLook::Obsidian, MenuLook::Hologram, MenuLook::Aurora, MenuLook::Sidebar}) {
        FakeGame game;
        Menu menu;
        menu.look = look;
        const int main = menu.AddPage("Main menu", brand::kAccent);
        bool on = false;
        menu.AddToggle(main, "Tornado", &on).help = "A tornado";
        menu.note = [](const std::string& key, bool isOn) { return key == "Main menu/Tornado" && isOn ? std::string("Costs 1 FPS") : std::string(); };
        menu.HandleAction(Action::ToggleMenu, 0.0);
        const auto shows = [&](const char* text) {
            game.labels.clear();
            menu.Draw(game, 5000.0);
            return std::any_of(game.labels.begin(), game.labels.end(), [&](const std::string& l) { return l.find(text) != std::string::npos; });
        };
        CHECK(!shows("Costs 1 FPS"));
        on = true;
        CHECK(shows("Costs 1 FPS"));
        CHECK(shows("A tornado"));
    }
}

// ---------- Keys, the quick wheel, prompts, rules, add-ons and pictures ----------

constexpr const char* kSeen = "menu.welcome=2\nmenu.style=0\nmenu.style_sidebar=1\n";

void KeysWithModifiersAndButtons() {
    CHECK(Trainer::IsShortcutName("F6") && Trainer::IsShortcutName("Ctrl+F6") && Trainer::IsShortcutName("Shift+Num 3"));
    CHECK(Trainer::IsShortcutName("Pad LB+A") && !Trainer::IsShortcutName("Pad A") && !Trainer::IsShortcutName("Ctrl+Alt+F6"));
    CHECK(!Trainer::IsShortcutName("Ctrl+") && !Trainer::IsShortcutName("") && !Trainer::IsShortcutName("Pad LB+Pad"));
    Fixture f(std::string(kSeen) + "menu.shortcuts=F6=Player/Fast run|Ctrl+F6=Player/God mode|Pad LB+A=Player/Invisible\n");
    CHECK(f.trainer.Shortcuts().size() == 3);
    f.trainer.UseShortcut("Ctrl+F6", 10.0);
    f.Frame();
    CHECK(f.game.Flag("Invincible") && !f.game.Flag("FastRun"));
    f.trainer.UseShortcut("Shift+F6", 20.0);  // running: nobody has that one, so it's F6's
    f.Frame();
    CHECK(f.game.Flag("FastRun"));
    f.trainer.UseShortcut("Pad LB+A", 30.0);
    f.Frame();
    CHECK(f.game.Flag("Invisible"));
    f.trainer.UseShortcut("Pad RB+A", 40.0);
    f.Frame();
    CHECK(f.game.Flag("Invisible"));
    // The keys that open the menu stay the menu's.
    f.Go(kPlayerRow);
    f.Press(Action::Shortcut);
    f.trainer.PickKey("Ctrl+" + f.trainer.OpenKeyName(), 50.0);
    f.trainer.PickKey("Pad RB+right", 60.0);
    CHECK(f.trainer.WaitingForKey());
    f.trainer.PickKey("Alt+F8", 70.0);
    CHECK(!f.trainer.WaitingForKey() && f.trainer.Shortcuts().back().key == "Alt+F8");
}

void OnePageListsEveryKey() {
    Fixture f(std::string(kSeen) + "menu.shortcuts=F6=Player/Fast run|Pad LB+A=Player/God mode\n");
    f.GoKey("Settings/Prompt key");
    f.Frame(500);
    f.Frame(500);
    CHECK(f.game.Drew("F6: Fast run") && f.game.Drew("Pad LB+A: God mode"));
    CHECK(f.game.Drew("F3: quick wheel, while you hold it") && f.game.Drew("F2: does what a prompt says"));
    f.Press(Action::Down, 4);  // past the menu's, the wheel's and the prompt's
    f.Press(Action::Select);
    CHECK(f.trainer.Shortcuts().size() == 1 && f.trainer.Shortcuts()[0].key == "Pad LB+A");
    f.Frame();
    f.Frame(300);
    CHECK(!f.game.Drew("F6: Fast run") && f.game.Drew("Pad LB+A: God mode"));
}

void QuickWheelUsesFavorites() {
    Fixture f(std::string(kSeen) + "menu.favorites=Player/God mode|Player/Fast run\n");
    CHECK(f.trainer.WheelKeyName() == "F3" && f.trainer.PadWheelCombo() == Trainer::PadWheel::Off);
    f.trainer.Wheel(true, -1, 10.0);
    CHECK(f.trainer.WheelOpen());
    f.Frame();
    CHECK(f.game.Drew("God mode") && f.game.Drew("Fast run") && f.game.Drew("Arrows or the stick pick; let go to use it"));
    f.trainer.Wheel(true, 1, 20.0);
    f.trainer.Wheel(true, 5, 30.0);   // an empty place: the pick stays
    f.trainer.Wheel(true, -1, 40.0);  // the arrow is let go first
    CHECK(!f.game.Flag("FastRun"));
    f.trainer.Wheel(false, -1, 50.0);
    f.Frame();
    CHECK(!f.trainer.WheelOpen() && f.game.Flag("FastRun") && !f.game.Flag("Invincible"));
    f.trainer.Wheel(true, -1, 60.0);  // nothing picked, nothing used
    f.trainer.Wheel(false, -1, 70.0);
    f.Frame();
    CHECK(f.game.Flag("FastRun") && !f.game.Flag("Invincible"));
    f.Press(Action::ToggleMenu);
    f.trainer.Wheel(true, 0, 80.0);  // not over the menu
    CHECK(!f.trainer.WheelOpen());
    // A key given to an option is that option's.
    Fixture g(std::string(kSeen) + "menu.shortcuts=F3=Player/God mode\n");
    CHECK(g.trainer.WheelKeyName() == "Off" && g.trainer.PromptKeyName() == "F2");
}

void PromptsWhenOneKeyHelps() {
    Fixture f;
    f.game.moment.known = true;
    f.game.moment.inVehicle = f.game.moment.onRoof = true;
    f.game.inVehicle = true;
    f.Frame(600);
    CHECK(!f.game.Drew("Put your vehicle upright"));  // one look isn't enough
    f.Frame(600);
    CHECK(f.game.Drew("Put your vehicle upright") && f.game.Drew("F2"));
    f.trainer.UsePrompt(f.now);
    CHECK(f.game.Calls("Flip") == 1);
    f.game.moment.onRoof = false;
    f.Frame(600);
    f.Frame(600);
    CHECK(!f.game.Drew("Put your vehicle upright"));
    f.trainer.UsePrompt(f.now);  // nothing on screen, nothing done
    CHECK(f.game.Calls("Flip") == 1);
    // It goes away by itself, and comes back when the chase gets worse.
    f.game.moment.wanted = 1;
    f.Frame(600);
    f.Frame(600);
    CHECK(f.game.Drew("Lose the police"));
    for (int i = 0; i < 14; ++i) f.Frame(600);
    CHECK(!f.game.Drew("Lose the police"));
    f.game.moment.wanted = 3;
    f.Frame(600);
    CHECK(f.game.Drew("Lose the police"));
    // Low health comes before the police; the menu hides it.
    f.game.moment.health = 0.1f;
    f.Frame(600);
    f.Frame(600);
    CHECK(f.game.Drew("Heal yourself"));
    f.Press(Action::ToggleMenu);
    f.Frame(300);
    CHECK(!f.game.Drew("Heal yourself"));
    // Off, and with no rules: the game isn't even asked.
    Fixture off(std::string(kSeen) + "display.prompts=0\n");
    for (int i = 0; i < 5; ++i) off.Frame(600);
    CHECK(off.game.Calls("Now") == 0);
}

void RulesDoAndUndo() {
    Fixture f(std::string(kSeen) + "display.prompts=0\nrule.1=in a vehicle > Player/God mode = on\nrule.2=wanted > Player/Fast run = on > keep\n"
              "rule.3=back alive > Player/Heal and armor\nrule.4=nonsense > Player/God mode = on\nrule.5=night > Settings/Menu size = Large\n");
    f.Frame(600);
    CHECK(!f.game.Flag("Invincible"));  // nothing known yet
    f.game.moment.known = true;
    f.Frame(600);
    CHECK(!f.game.Flag("Invincible") && f.game.Calls("Heal") == 0);
    f.game.moment.inVehicle = true;
    f.game.moment.wanted = 2;
    f.Frame(600);
    f.Frame();
    CHECK(f.game.Flag("Invincible") && f.game.Flag("FastRun"));
    f.game.moment.inVehicle = false;
    f.game.moment.wanted = 0;
    f.Frame(600);
    f.Frame();
    CHECK(!f.game.Flag("Invincible") && f.game.Flag("FastRun"));  // the second one keeps it
    // In and out quickly: it rests first.
    f.game.moment.inVehicle = true;
    f.Frame(600);
    CHECK(!f.game.Flag("Invincible"));
    f.Frame(3000);
    f.Frame();
    CHECK(f.game.Flag("Invincible"));
    f.game.moment.dead = true;
    f.Frame(600);
    CHECK(f.game.Calls("Heal") == 0);
    f.game.moment.dead = false;
    f.Frame(600);
    CHECK(f.game.Calls("Heal") == 1);
    f.Frame(1100);
    CHECK(f.game.storage.find("rule.1=in a vehicle > Player/God mode = on") != std::string::npos);
    CHECK(f.game.storage.find("rule.2=wanted > Player/Fast run = on > keep") != std::string::npos);
    CHECK(f.game.storage.find("rule.4") == std::string::npos && f.game.storage.find("rule.5") == std::string::npos);
}

void RulesAreMadeInTheMenu() {
    Fixture f(std::string(kSeen) + "display.prompts=0\nmenu.favorites=Player/God mode|Player/Heal and armor\n");
    f.game.moment.known = true;
    f.GoKey("Rules/When");
    f.Press(Action::Right);  // "You're in a vehicle"
    f.Press(Action::Down);
    f.Press(Action::Right);  // the first favorite
    f.Frame();
    CHECK(f.game.Drew("God mode") && f.game.Drew("On"));
    f.game.moment.inVehicle = true;
    f.Frame(4000);
    f.Frame(600);
    CHECK(f.game.Flag("Invincible"));
    f.Frame(1100);
    CHECK(f.game.storage.find("rule.1=in a vehicle > Player/God mode = on\n") != std::string::npos);
    f.GoKey("Rules/Copy my rules as text");
    f.Press(Action::Select);
    CHECK(f.game.clipboard.find("when in a vehicle > Player/God mode = on\n") != std::string::npos);
    f.GoKey("Rules/Clear this rule");
    f.Press(Action::Select);
    f.Frame(1100);
    CHECK(f.game.storage.find("rule.1") == std::string::npos);
}

void ReadsAddOnFiles() {
    const AddOn a = ParseAddOn("\xEF\xBB\xBF# mine\r\nName: Calm drive\r\nabout: For a slow evening\r\nby: Someone\r\n"
                               "Player/God mode = on\r\nwait 1.5\r\nPlayer/Heal and armor\r\nwhen night > Player/Fast run = on\r\n"
                               "Settings/Menu size = Large\r\nrubbish\r\nwait x\r\nwhen never > Player/God mode = on\r\n", "file");
    CHECK(a.name == "Calm drive" && a.about == "For a slow evening" && a.by == "Someone");
    CHECK(a.steps.size() == 4 && a.problems.size() == 4);
    CHECK(a.steps[0].key == "Player/God mode" && a.steps[0].value == "on" && a.steps[1].waitMs == 1500.0);
    CHECK(a.steps[2].value.empty() && a.steps[3].rule.when == When::Night);
    // Written and read again: the same.
    const AddOn b = ParseAddOn(WriteAddOn(a), "x");
    CHECK(b.name == a.name && b.steps.size() == 4 && b.problems.empty() && b.steps[1].waitMs == 1500.0 && b.steps[3].rule == a.steps[3].rule);
    CHECK(ParseAddOn("", "The file").name == "The file" && ParseAddOn("", "").name == "Add-on");
    std::string many;
    for (int i = 0; i < 500; ++i) many += "Player/God mode = on\n";
    CHECK(ParseAddOn(many, "x").steps.size() == kMostAddOnSteps);
    CHECK(ParseAddOn(std::string(100000, 'x'), "x").steps.empty());
    CHECK(ParseAddOn("wait 1e9\n", "x").steps[0].waitMs == 60000.0 && ParseAddOn("wait nan\n", "x").steps.empty());
    for (int w = 0; w < kWhenCount; ++w) CHECK(WhenFromName(WhenName(static_cast<When>(w))) == static_cast<When>(w));
    CHECK(!AddOnMayUse("Save copies/Copy now") && !AddOnMayUse("Tools/Crosshair") && AddOnMayUse("World/Time"));
}

void AddOnsSetAndUndo() {
    Fixture f(std::string(kSeen) + "display.prompts=0\n");
    f.game.addOnFiles = {{"calm", "name: Calm\nPlayer/God mode = on\nPlayer/Nothing like it = on\nwhen wanted > Player/Fast run = on\n"},
                         {"rich", "name: Rich\nPlayer/Add cash = $1,000\n"},
                         {"empty", "name: Empty\n"}};
    f.GoKey("Add-ons/Read the folder again");
    f.Press(Action::Select);
    f.GoKey("Add-ons/Calm");
    f.Press(Action::Select);
    for (int i = 0; i < 8; ++i) f.Frame(100);
    CHECK(f.game.Flag("Invincible"));
    CHECK(f.game.DrewStartingWith("Calm: done, but 1"));
    f.Frame(1100);
    CHECK(f.game.storage.find("rule.1=wanted > Player/Fast run = on") != std::string::npos);
    f.GoKey("Add-ons/Undo the last one");
    f.Press(Action::Select);
    CHECK(!f.game.Flag("Invincible"));
    // One that changes the save asks first.
    f.GoKey("Add-ons/Rich");
    f.Press(Action::Select);
    for (int i = 0; i < 5; ++i) f.Frame(100);
    CHECK(f.game.cash == 0 && f.game.DrewStartingWith("This one changes your save"));
    f.Press(Action::Select);
    for (int i = 0; i < 5; ++i) f.Frame(100);
    CHECK(f.game.cash == 1000);
    // From what's on now, and from text someone shared.
    f.GoKey("Player/God mode");
    f.Press(Action::Select);
    f.game.typedText = "My set";
    f.GoKey("Add-ons/Make one from what's on now");
    f.Press(Action::Select);
    CHECK(f.game.addOnFiles.back().first == "my-set" && f.game.addOnFiles.back().second.find("Player/God mode = on\n") != std::string::npos);
    f.game.clipboard = "name: Shared\nPlayer/Fast run = on\nnot a line\n";
    f.GoKey("Add-ons/Add from the clipboard");
    f.Press(Action::Select);
    CHECK(f.game.addOnFiles.back().first == "shared" && f.game.addOnFiles.back().second.find("not a line") == std::string::npos);
    CHECK(!f.game.Flag("FastRun"));  // kept, not used
    f.GoKey("Add-ons/Shared");
    f.game.clipboard = "hello";
    f.GoKey("Add-ons/Add from the clipboard");
    const std::size_t files = f.game.addOnFiles.size();
    f.Press(Action::Select);
    CHECK(f.game.addOnFiles.size() == files);
}

// ---------- The self-test ----------

struct SelfTest {
    explicit SelfTest(const std::string& orders, std::string earlier = {}, std::vector<GameOption> own = {})
        : f(std::string(kSeen) + "display.prompts=0\n", std::move(own)), log(std::move(earlier)) {
        f.trainer.StartAutoTest(orders, log, [this](const std::string& line) {
            log += std::to_string(static_cast<long long>(f.now / 1000.0)) + "\t" + line + "\n";
        });
    }
    // Until the log has `text`, or for `seconds`.
    bool Until(const std::string& text, double seconds) {
        for (double at = 0.0; at < seconds; at += 0.1) {
            if (log.find(text) != std::string::npos) return true;
            f.Frame(100);
        }
        return log.find(text) != std::string::npos;
    }
    bool Has(const std::string& text) const { return log.find(text) != std::string::npos; }
    int Count(const std::string& text) const {
        int count = 0;
        for (std::size_t at = log.find(text); at != std::string::npos; at = log.find(text, at + 1)) ++count;
        return count;
    }

    Fixture f;
    std::string log;
};

void SelfTestPlans() {
    using namespace autotest;
    Fixture f;
    const Plan plan = MakePlan(f.menu(), f.game, {});
    const auto tries = [](const Plan& p, const std::string& key) {
        return std::count_if(p.cases.begin(), p.cases.end(), [&](const Case& test) { return test.key == key; });
    };
    const auto left = [&](const std::string& key) {
        return std::any_of(plan.left.begin(), plan.left.end(), [&](const Left& each) { return each.key == key; });
    };
    CHECK(tries(plan, "Player/God mode") == 1 && tries(plan, "Player/Wanted level") == 6);
    // What stays in the save, and the menu's own.
    CHECK(tries(plan, "Player/Add cash") == 0 && left("Player/Add cash"));
    for (const Case& test : plan.cases) CHECK(AddOnMayUse(test.key) && !f.game.KeepsInSave(test.key));
    Orders withSaves;
    withSaves.saves = true;
    CHECK(tries(MakePlan(f.menu(), f.game, withSaves), "Player/Add cash") > 0);
    const Orders some = ReadOrders("# a note\nonly = World/\r\nsaves = yes\nvehicles = all\nmenu = no\n");
    CHECK(some.only.size() == 1 && some.only[0] == "World/" && some.saves && some.everyVehicle && !some.menuCost);
    CHECK(ReadOrders("menu = long\n").menuCost && ReadOrders("menu = long\n").menuCostLong);
    for (const Case& test : MakePlan(f.menu(), f.game, some).cases) CHECK(test.key.rfind("World/", 0) == 0);
    // Some of a long list; the one it's at goes last.
    CHECK((SomeOf({"a", "b", "c"}) == std::vector<std::string>{"b", "c", "a"}));
    CHECK((SomeOf({"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"}) == std::vector<std::string>{"1", "5", "9", "0"}));
    CHECK(SomeOf({}).empty());
}

void SelfTestReadsItsLog() {
    using namespace autotest;
    const Earlier e = ReadLog("100\tstart\n"
                              "101\ttry\t1\tA/one\ton\n105\tend\t1\tA/one\ton\tran\t\n"
                              "130\ttry\t1\tA/two\t\n134\tend\t1\tA/two\t\tran\t\n"
                              "136\ttry\t1\tA/three\t\n");
    CHECK(e.ended.size() == 2 && e.crashed.size() == 1 && e.crashed[0].key == "A/three" && !e.froze);
    // The one it ended in and the one just before; not the first, long gone.
    CHECK(e.suspects.size() == 2 && e.suspects[0].key == "A/three" && e.suspects[1].key == "A/two" && e.suspects[1].round == 2);
    CHECK(ReadLog("1\ttry\t1\tA/one\ton\n50\tfrozen\n").froze);
    CHECK(ReadLog("1\ttry\t1\tA/one\ton\n9\tstopped\n20\tstart\n").crashed.empty());  // closed on purpose
    CHECK(ReadLog("").crashed.empty() && ReadLog("rubbish\n\n5\n6\ttry\n").crashed.empty());
}

void SelfTestTriesEveryOption() {
    // The menu's cost: each kind once a round, and not always in the same order.
    SelfTest longer("menu = long\nonly = Player/God mode\n");
    CHECK(longer.Until("\ttry\t", 400.0));
    CHECK(longer.Count("\tmenu\topen") == 14 && longer.Count("\tmenu\tmoving\t") == 14 && longer.Count("\tmenu\tmoving-half") == 14);
    CHECK(longer.log.find("\tmenu\topen") < longer.log.find("\tmenu\tmoving\t"));
    CHECK(longer.log.rfind("\tmenu\topen") > longer.log.rfind("\tmenu\tmoving\t"));
    SelfTest t("menu = no\n");
    const std::string settings = t.f.game.storage;
    CHECK(t.Until("\tdone\n", 6000));
    CHECK(t.Has("\tstart\n") && t.Has("end\t1\tPlayer/God mode\ton\tran"));
    CHECK(t.Has("end\t1\tPlayer/Wanted level\t3\tworked"));
    CHECK(t.Has("left\tPlayer/Add cash\t") && t.f.game.cash == 0);
    CHECK(t.Count("\ttry\t") == t.Count("\tend\t") - t.Count("not tried"));
    CHECK(!t.Has("\tcrashed\t") && !t.Has("frozen"));
    CHECK(t.f.game.storage == settings);  // the player's settings aren't touched
    CHECK(t.f.trainer.AutoTestStatus() == "ViceX self-test: done");
    // Nothing starts before the player is in the game.
    SelfTest waits("menu = no\n");
    waits.f.game.inPlay = false;
    waits.Until("\ttry\t", 60);
    CHECK(!waits.Has("\ttry\t"));
    // What the game's side says goes with the option it was said in.
    SelfTest troubled("only = Player/Super jump\nmenu = no\n");
    CHECK(troubled.Until("\ttry\t", 30));
    troubled.f.game.trouble = {"Super jump: a call faulted"};
    CHECK(troubled.Until("\tdone\n", 30) && troubled.Has("\ton\ttrouble\t") && troubled.Has("Super jump: a call faulted"));
    // A "No" in the option's own name isn't an answer (with the menu's No traffic and No pedestrians).
    SelfTest named("menu = no\nonly = World/No \n", {}, {{"World", "No gravity at all", "Test", GameOption::Kind::Toggle}});
    CHECK(named.Until("\tdone\n", 30) && named.Count("\ttry\t") == 3 && !named.Has("\trefused\t"));
    // A list that gets its choices once the game has read them.
    SelfTest late("menu = no\nonly = World/Late list\n", {}, {{"World", "Late list", "Test", GameOption::Kind::Choice, {"Loading"}}});
    late.f.game.newChoices = {{"World/Late list", {"One", "Two"}}};
    CHECK(late.Until("\tdone\n", 40) && late.Has("\tWorld/Late list\tTwo\t") && !late.Has("Loading"));
    // The menu's cost comes first, and leaves it closed.
    SelfTest cost("only = Player/Super jump\n");
    CHECK(cost.Until("\ttry\t", 200) && cost.Count("\tmenu\t") == 9 && !cost.f.menu().IsOpen());
}

void SelfTestGoesOnAfterACrash() {
    std::string log, at;
    {
        SelfTest t("only = Player/\nmenu = no\n");
        CHECK(t.Until("try\t1\tPlayer/Super jump\t", 2000));
        at = t.f.trainer.AutoTestStatus();
        log = t.log;  // the game ends here
    }
    SelfTest t("only = Player/\nmenu = no\n", log);
    CHECK(t.Has("end\t1\tPlayer/Super jump\ton\tcrashed") && t.Has("again\t2\tPlayer/Super jump\ton"));
    // The count on screen goes on from there, and doesn't start again at 1.
    const auto number = [](const std::string& status) { return std::atoi(status.c_str() + std::string("ViceX self-test ").size()); };
    for (int i = 0; i < 600 && number(t.f.trainer.AutoTestStatus()) == 0; ++i) t.f.Frame(100);
    CHECK(number(at) > 1 && number(t.f.trainer.AutoTestStatus()) > number(at));
    CHECK(t.Until("\tdone\n", 6000));
    CHECK(t.Count("try\t1\tPlayer/Super jump\t") == 1);  // not twice
    CHECK(t.Has("end\t2\tPlayer/Super jump\ton\tran"));     // but again, alone, at the end
    CHECK(t.log.find("try\t2\t") > t.log.rfind("try\t1\t"));
}

void SelfTestTellsAFrozenGame() {
    std::string log;
    {
        SelfTest t("only = Player/Super jump\nmenu = no\n");
        CHECK(t.Until("\ttry\t", 60));
        t.f.game.frozen = true;
        CHECK(t.Until("\tfrozen\n", 90) && !t.Has("\tdone\n"));
        log = t.log;
    }
    CHECK(log.find("\tfrozen\n") != std::string::npos);
    SelfTest t("only = Player/Super jump\nmenu = no\n", log);
    CHECK(t.Has("\tfroze\t"));
}

void PicturesShowWithTheOption() {
    Fixture f;
    f.game.pictures = {"vehicle-car_b"};
    f.GoKey("Cars/Car A");
    f.Frame();
    CHECK(f.game.picturesDrawn.empty());  // none taken yet
    f.GoKey("Cars/Car B");
    f.Frame();
    CHECK(f.game.picturesDrawn.size() == 1 && f.game.picturesDrawn[0] == "vehicle-car_b");
}

int main() {
    Run(KeysWithModifiersAndButtons);
    Run(OnePageListsEveryKey);
    Run(QuickWheelUsesFavorites);
    Run(PromptsWhenOneKeyHelps);
    Run(RulesDoAndUndo);
    Run(RulesAreMadeInTheMenu);
    Run(ReadsAddOnFiles);
    Run(AddOnsSetAndUndo);
    Run(SelfTestPlans);
    Run(SelfTestReadsItsLog);
    Run(SelfTestTriesEveryOption);
    Run(SelfTestGoesOnAfterACrash);
    Run(SelfTestTellsAFrozenGame);
    Run(PicturesShowWithTheOption);
    Run(FindsEachHostsSaves);
    Run(CopiesTheSaves);
    Run(OldCopiesGo);
    Run(ReadsWhatTheHostRecorded);
    Run(TellsTheLastCrash);
    Run(FixesEverythingAtOnce);
    Run(ListsWhatIsOn);
    Run(CountsFramesLost);
    Run(NotesShowWithTheOption);
    Run(SafeStartTurnsSavedOptionsOff);
    Run(SafeStartFiles);
    Run(ActionsWaitWhileLoading);
    Run(ActionsWaitInCutscenes);
    Run(EveryOptionHasHelp);
    Run(OverlaySkipsUnchangedFrames);
    Run(OpensAndCloses);
    Run(GameOptionsJoinTheirPages);
    Run(GameTogglesAreSaved);
    Run(GamePagesAndLiveChoices);
    Run(NestedGamePagesJoinTheirParents);
    Run(NavigatesAndWraps);
    Run(EntersAndLeavesSubmenus);
    Run(NotificationsFadeOut);
    Run(AccentFollowsCategoryAndChase);
    Run(CleanControls);
    Run(MaterializesWhenOpening);
    Run(HologramLookDrawsGlass);
    Run(ObsidianHeaderAndNeon);
    Run(MenuSizeIsASetting);
    Run(MenuStyleIsASetting);
    Run(MissingImagesFallBack);
    Run(LongPagesScroll);
    Run(StarCopiesTheLink);
    Run(SearchFindsAndRunsOptions);
    Run(SearchMatchesOptionsInsideChoices);
    Run(SearchShowsEveryPickAndTheGamesLists);
    Run(SearchWithoutMatchesOrCancelled);
    Run(HidesWhatTheGameCantDo);
    Run(HologramStyleIsAdjustable);
    Run(PartnerFlow);
    Run(AtmosphereAndWildlife);
    Run(CashAndBreath);
    Run(MenuMovesToTheRight);
    Run(TogglesApplyEveryFrame);
    Run(TogglesWaitWhileLoading);
    Run(PlayerFeatures);
    Run(SpawnerSpawnsFromCategories);
    Run(SpawnerSplitsBigKindsByName);
    Run(SpawnerGroupsKindsUnderTheirTop);
    Run(VehicleActionsNeedAVehicle);
    Run(VehicleTogglesApplyEveryFrame);
    Run(WeaponFeatures);
    Run(WorldFeatures);
    Run(GameSpeedAppliesEveryFrame);
    Run(SlowWhileTheMenuIsOpen);
    Run(RandomVehicleIsOneOfTheLists);
    Run(LocationsHaveNames);
    Run(FlyAndFunExtras);
    Run(TeleportFeatures);
    Run(SavesAndLoadsLocations);
    Run(OverlaysDraw);
    Run(SavedSpotsRejectImpossiblePlaces);
    Run(OpensOnTheEssentials);
    Run(PagesHaveTheMostUsedFirst);
    Run(FavoritesPinAndPersist);
    Run(OnlyRealOptionsCanBeFavorites);
    Run(FavoritesHaveALimit);
    Run(RecentRemembersUsedOptions);
    Run(ProfilesSaveAndLoad);
    Run(OpenKeyIsConfigurable);
    Run(AHostCanStartWithOtherKeys);
    Run(OldF5MovesToF4Once);
    Run(WelcomeScreen);
    Run(WelcomeWithoutMotion);
    Run(DiscordCopiesTheLink);
    Run(ProfilesHaveNamesAndFiles);
    Run(ThemesStayReadable);
    Run(SidebarIsTheDefault);
    Run(ReduceMotionStillsTheMenu);
    Run(MenuSoundsCanBeOff);
    Run(MenuIsStillWhenLeftOpen);
    Run(GamepadComboIsConfigurable);
    Run(FavoriteShortcutsRunFavorites);
    Run(AnyOptionCanHaveAKey);
    Run(SomeGameOptionsAreNotSaved);
    Run(HelpLineDescribesTheSelection);
    Run(AnnouncesForScreenReaders);
    Run(ResetTurnsEverythingOff);
    Run(SettingsParseAndSerialize);
    Run(SettingsSurviveARestart);
    Run(PadPressesAndRepeats);
    Run(PadOpenComboOnlyOpens);
    Run(ChoicesTheGameReadsLater);
    Run(RowsDontOverlap);
    Run(TranslationTablesAreWhole);
    Run(TranslatesText);
    Run(ReadsCriminalProfileLevels);
    Run(SetsRelationshipLevels);
    Run(LoadsTranslationFiles);
    Run(ShippedLanguageFilesAreWhole);
    Run(LanguageSetting);
    Run(TracesWhatIsUsedFirst);
    Run(AnimationsSettle);

    if (g_failures == 0) {
        std::printf("All core tests passed (%d groups)\n", g_tests);
        return 0;
    }
    std::printf("%d check(s) failed\n", g_failures);
    return 1;
}
