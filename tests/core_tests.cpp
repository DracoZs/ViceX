// Tests for the game-independent core, using a fake game that records calls.
// Build and run with CMake: `ctest --test-dir build -C Release`.
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "core/Brand.h"
#include "core/IGame.h"
#include "core/Lang.h"
#include "core/LangData.h"
#include "core/PadInput.h"
#include "core/Settings.h"
#include "core/Trainer.h"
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
        icons.clear();
        glowAt.clear();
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

    void DrawBox(float, float, float, float, brand::Rgba) override {}
    void DrawLabel(const std::string& text, float x, float, float scale, brand::Rgba, TextAlign align,
                   float rightEdge) override {
        labels.push_back(text);
        // Where it starts and where it may end (left-aligned text is cut at its right edge).
        const float width = MeasureLabel(text, scale);
        const float left = align == TextAlign::Right ? rightEdge - width : align == TextAlign::Center ? x - width / 2 : x;
        const float right = align == TextAlign::Left && rightEdge > x ? std::min(x + width, rightEdge) : left + width;
        spans[text] = {left, right};
    }
    float AspectRatio() override { return aspect; }
    float aspect = 16.0f / 9.0f;
    std::map<std::string, std::pair<float, float>> spans;  // each label's left and right, as last drawn
    float MeasureLabel(const std::string& text, float scale) override {
        return static_cast<float>(text.size()) * 0.006f * scale / 0.35f;
    }
    void DrawIcon(Icon icon, float x, float y, float w, float h, brand::Rgba) override {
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
    kFavoritesRow, kRecentRow, kPlayerRow, kVehiclesRow, kWeaponsRow, kWorldRow, kTeleportRow, kPartnerRow,
    kDisplayRow, kSettingsRow, kSearchRow
};
constexpr int kMain = 0, kPlayer = 1, kVehicles = 2, kWorld = 4, kTeleport = 5, kSpawner = 8, kSearch = 9,
              kHologram = 10, kFavorites = 12, kRecent = 13, kProfiles = 14;
// Rows of Settings.
enum SettingsRow {
    kLanguageRow, kAccentModeRow, kFixedColorRow, kChaseRow, kMenuPositionRow, kMenuSizeRow, kMenuStyleRow, kAnimatedLogoRow, kOpenKeyRow,
    kPadOpenRow, kFavoriteKeysRow, kHologramRow, kProfilesRow,
    kResetRow, kAboutRow
};

struct Fixture {
    explicit Fixture(std::string savedSettings = {}, std::vector<GameOption> own = {}, std::vector<GamePage> pages = {})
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
            return p == kFavorites || p == kRecent || p == kSearch;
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
    CHECK(f.game.Drew("Search"));
    CHECK(f.game.Drew("1 / 11"));
    CHECK(f.game.icons[Icon::Chevron] == 10);  // one per submenu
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
    CHECK(f.menu().TargetAccent(f.now) == brand::kFavorites);
    f.Press(Action::Down);
    CHECK(f.menu().TargetAccent(f.now) == brand::kRecent);
    f.Press(Action::Down);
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

    // The light traces the X's whole outline, starting at its top-left
    // corner each time, then rests.
    float minX = 1.0f, maxX = 0.0f, minY = 1.0f, maxY = 0.0f;
    std::vector<std::pair<float, float>> starts;  // the head, when the light comes back on
    bool wasLit = true;
    bool rested = false;
    for (int t = 0; t < 9000; t += 40) {
        f.Frame(40);
        const int glows = f.game.icons[Icon::Glow];
        CHECK(glows <= 32);  // two per dot, well within a game's usual limit of 64 per image
        if (glows == 0) {
            rested = true;
            wasLit = false;
            continue;
        }
        if (!wasLit) starts.push_back(f.game.glowAt.front());
        wasLit = true;
        for (const auto& [gx, gy] : f.game.glowAt) {
            minX = std::min(minX, gx);
            maxX = std::max(maxX, gx);
            minY = std::min(minY, gy);
            maxY = std::max(maxY, gy);
        }
    }
    CHECK(rested);
    CHECK(!starts.empty());
    const float size = f.menu().scale;  // Settings > Menu size
    CHECK(maxX - minX > 0.03f * size && maxY - minY > 0.04f * size);  // all the way round the X
    for (const auto& [sx, sy] : starts) {
        CHECK(sx < minX + (maxX - minX) * 0.3f);  // top left
        CHECK(sy < minY + (maxY - minY) * 0.2f);
    }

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
    f.Go(kSettingsRow);  // 15 rows, more than fit
    f.Frame(500);
    CHECK(f.game.Drew("Language"));
    CHECK(!f.game.Drew("About ViceX"));  // below the fold
    f.Press(Action::Up);  // wraps to the last row, which scrolls into view
    f.Frame(500);
    CHECK(f.game.Drew("About ViceX"));
    CHECK(!f.game.Drew("Language"));
    CHECK(f.game.Drew("15 / 15"));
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
    CHECK(f.game.Drew("Spawn animal"));
    CHECK(f.game.Drew("Seagull"));  // the matching option is already picked
    CHECK(f.game.icons[Icon::ArrowLeft] == 1);  // arrows only on the selected choice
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

    // A finished adapter keeps everything.
    Fixture full;
    CHECK(HasItem(full.menu(), kMain, "Main menu/Partner"));
    CHECK(HasItem(full.menu(), kAnyPage, "Player/Super jump"));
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
    f.Press(Action::Right);  // $100,000
    f.Press(Action::Select);
    CHECK(f.game.cash == 100000);
    f.Frame();
    CHECK(f.game.Drew("Added $100,000"));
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
    f.Press(Action::Select);   // Spawner: Spawn with max performance, Spawn inside, then a row per kind
    f.Press(Action::Down, 2);  // Cars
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
    f.Press(Action::Up, 2);    // Spawn with max performance
    f.Press(Action::Select);
    f.Press(Action::Down, 3);  // Bikes
    f.Press(Action::Select);
    f.Press(Action::Select);   // Bike A
    CHECK(f.game.spawned.back() == "bike_a");
    CHECK(f.game.Calls("Upgrade") == 1);

    // Spawn inside: on by default, given to the game at start and when it changes.
    CHECK(f.game.spawnInside);
    f.Press(Action::Back);
    f.Press(Action::Up, 2);    // Spawn inside
    f.Press(Action::Select);
    CHECK(!f.game.spawnInside);
}

void SpawnerSplitsBigKindsByName() {
    g_manyCars = true;
    Fixture big;
    g_manyCars = false;
    big.Go(kVehiclesRow);
    big.Press(Action::Select);
    big.Press(Action::Down, 2);  // Cars: 45 models, in two rows by name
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
    f.Press(Action::Down, 2);  // Cars: its two kinds, 3 models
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
    Fixture f("teleport.slot1=nan,1,2\nteleport.slot2=1e30,0,0\nteleport.slot3=inf,-inf,0\n"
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
    CHECK(f.trainer.PadOpenCombo() == PadOpen::Off);

    // Kept by Reset and a restart, and not part of a profile.
    f.Go(kSettingsRow, kResetRow);
    f.Press(Action::Select);
    CHECK(f.trainer.PadOpenCombo() == PadOpen::Off);
    f.Frame(1100);
    Fixture restarted(f.game.storage);
    CHECK(restarted.trainer.PadOpenCombo() == PadOpen::Off);
    Fixture profiled("menu.pad_open=1\nprofile.1.menu.pad_open=2\nprofile.1.player.god_mode=true\n");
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
    CHECK(f.game.AnnouncedContaining("ViceX menu, Main menu. Favorites, submenu, 1 of 11"));
    f.Press(Action::Down, 2);  // Player
    f.Press(Action::Select);
    f.Frame();
    CHECK(f.game.AnnouncedContaining("Player. God mode, off, 1 of 8. You can't be hurt or killed"));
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
        CHECK(f.menu().SelectedItem()->key == "Player/Body and clothes");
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
    f.Go(kPartnerRow + 1);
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
        std::pair<float, float> name{}, value{};
        bool cut = false;
        for (const auto& [text, span] : f.game.spans) {
            if (text == "A rather long option name here") name = span;
            if (text.rfind("A value", 0) == 0) {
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
    const std::string fly = lang::Tr("Fly where the camera looks, through walls. Jump rises, Duck sinks, Sprint is faster");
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

int main() {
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
    Run(SearchFindsAndRunsOptions);
    Run(SearchMatchesOptionsInsideChoices);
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
    Run(FlyAndFunExtras);
    Run(TeleportFeatures);
    Run(SavesAndLoadsLocations);
    Run(OverlaysDraw);
    Run(SavedSpotsRejectImpossiblePlaces);
    Run(FavoritesPinAndPersist);
    Run(OnlyRealOptionsCanBeFavorites);
    Run(FavoritesHaveALimit);
    Run(RecentRemembersUsedOptions);
    Run(ProfilesSaveAndLoad);
    Run(OpenKeyIsConfigurable);
    Run(OldF5MovesToF4Once);
    Run(GamepadComboIsConfigurable);
    Run(FavoriteShortcutsRunFavorites);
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
