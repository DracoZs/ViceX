// Builds the ViceX menu, runs the features that need to be applied every
// frame, and saves the player's settings. Works with any game that implements IGame.
#pragma once

#include <array>
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include "core/AddOns.h"
#include "core/AutoTest.h"
#include "core/IGame.h"
#include "core/Input.h"
#include "core/Menu.h"
#include "core/PadInput.h"
#include "core/Overlays.h"
#include "core/Settings.h"

namespace vicex {

inline constexpr int kLocationSlots = 10;
inline constexpr int kProfileSlots = 3;
inline constexpr std::size_t kRulePlaces = 8;

class Trainer {
public:
    explicit Trainer(IGame& game);

    void OnAction(Action action, double nowMs);
    // Call once per frame.
    void Tick(double nowMs);
    // Safe start (gta6/SafeStart.h): every option off for this run, with
    // `notice` on the first frame. settings.ini keeps the player's options
    // until they change one, so a start after this one has them back.
    void StartSafe(const std::string& notice);

    // The self-test (core/AutoTest.h): every option off, then each one tried in
    // turn. The settings aren't written while it's on.
    void StartAutoTest(const std::string& orders, const std::string& earlierLog, std::function<void(const std::string&)> write);
    std::string AutoTestStatus() const { return autoTest_ ? autoTest_->Status() : std::string(); }

    const Menu& GetMenu() const { return menu_; }

    // The keyboard key that opens the menu, by name ("F5", "Insert"...). The
    // player picks it in Settings; adapters map the name to their own key codes.
    static const std::vector<std::string>& OpenKeyNames();
    const std::string& OpenKeyName() const;
    // The gamepad's open combo, picked in Settings.
    PadOpen PadOpenCombo() const;
    // Favorite shortcuts (Settings > Favorite shortcuts): a modifier and 1-9
    // run that favorite without opening the menu. Off by default.
    enum class FavoriteKeys { Off, Ctrl, Alt };
    FavoriteKeys FavoriteShortcuts() const;
    // Runs favorite number n (from 1), as its shortcut does.
    void UseFavorite(int n, double nowMs);

    // Keys of their own for any option, picked with Action::Shortcut on its
    // row. The adapter maps these names to its key codes, and reports them
    // while WaitingForKey() (the next one pressed is the option's) and, with
    // the menu closed, when one in Shortcuts() is pressed.
    // A name can also hold a modifier ("Ctrl+F6") or be a gamepad's ("Pad LB+A").
    static const std::vector<std::string>& ShortcutKeyNames();
    static const std::vector<std::string>& PadShortcutNames();
    static bool IsShortcutName(const std::string& name);
    struct ShortcutKey {
        std::string key;     // one of ShortcutKeyNames()
        std::string option;  // "Page/Label"
    };
    const std::vector<ShortcutKey>& Shortcuts() const { return shortcuts_; }
    bool WaitingForKey() const { return !waitingFor_.empty(); }
    void PickKey(const std::string& name, double nowMs);  // empty: no key for it
    void UseShortcut(const std::string& name, double nowMs);

    // The quick wheel: the first eight favorites around the middle of the
    // screen while its key is held; letting go uses the one picked. `pick`
    // is the place pointed at, 0 at the top and on clockwise, -1 for none.
    std::string WheelKeyName() const;   // "Off" for none
    enum class PadWheel { Off, LbLeft, RbLeft, LsRs };
    PadWheel PadWheelCombo() const;
    void Wheel(bool held, int pick, double nowMs);
    bool WheelOpen() const { return wheelOpen_; }
    // The key that does what a prompt on screen says ("Put your vehicle upright").
    std::string PromptKeyName() const;
    void UsePrompt(double nowMs);

private:
    struct BoolSetting {
        std::string key;
        bool* value;
        bool fallback;
    };
    struct IntSetting {
        std::string key;
        int* value;
        int fallback;
        int count;  // valid values are 0 to count - 1
    };

    void RegisterSettings();
    void BuildMenu();
    void RunSearch();
    void AskForKey();
    void RefreshShortcuts();  // Settings > Shortcut keys
    // ---- TrainerExtras.cpp: keys, the quick wheel, prompts, rules and add-ons ----
    void RegisterExtraSettings();
    std::string FreeKey(const std::string& name) const;
    // Where the game's default for a key setting is in its choices; 0, the menu's own, without one.
    int DefaultKeyIn(const std::vector<std::string>& choices, const char* setting) const;
    const char* KeyInUse(const std::string& name) const;  // what to say when ViceX itself uses it
    void BuildKeys(int page);
    void ListKeys();  // every key, under that page's own rows
    void BuildRules(int page);
    void BuildAddOns(int page);
    void StepExtras();
    void DrawWheel();
    void StepMoment();
    void StepPrompt(const Moment& now);
    void DrawPrompt();
    void StepWelcome();
    void DrawWelcome();
    std::string ClearWantedKey() const;
    void StepRules(const Moment& now);
    bool Undoable(const std::string& key) const;
    std::size_t RulePlace() const;
    void ShowRule();
    void ShowRuleValues();
    void TakeRule();
    bool AddRule(const Rule& rule);
    void LoadRules(const Settings& s);
    void SaveRules(Settings& s) const;
    void ReadAddOns();
    bool KeepAddOn(AddOn& addOn);
    void MakeAddOn();
    void StartAddOn(const std::string& name);
    void StepAddOn();
    void BuildPlayer(int page);
    void BuildVehicles(int page, int spawner);
    // The spawner's rows for models[first, last) on a page: Select spawns one.
    MenuItem& AddModelPages(int parent, const std::string& name, const std::vector<Choice>& models);
    void SpawnModel(const Choice& model);
    void AddSpawnRows(int page, const std::vector<Choice>& models, std::size_t first, std::size_t last);
    static constexpr std::size_t kModelsPerPage = 30;
    void BuildWeapons(int page);
    void BuildWorld(int page);
    void BuildTeleport(int page);
    void BuildPartner(int page);
    void BuildDisplay(int page);
    void BuildSettings(int page, int hologram, int profiles);
    void BuildHologram(int page);
    void BuildProfiles(int page);
    std::vector<std::string> ProfileChoices() const;  // "Profile 1", or "Profile 1: Driving"
    void RefreshProfileChoices();
    void RenameProfile(int slot);
    std::vector<std::string> LocationChoices() const;  // "Slot 1", or "Slot 1: Home"
    void RefreshLocationChoices();
    void ExportProfile(int slot);
    void ImportProfile(int slot);
    void BuildGameOptions(const std::vector<std::pair<std::string, int>>& pages);
    // The sub-pages that group each top page's options ("Player/Movement"...),
    // created before the Build* calls so items can go straight into them.
    void BuildOptionGroups(const std::vector<std::pair<std::string, int>>& pages);
    int GroupPage(const std::string& page, const std::string& group) const;
    void AddHelp();
    void SaveProfile(int slot);
    bool LoadProfile(int slot);
    void ApplyHoloStyle();
    void RestoreHoloDefaults();

    // A toggle that announces itself, and runs onChange first (often to undo the feature).
    void AddFeatureToggle(int page, const std::string& label, bool* value,
                          std::function<void(bool)> onChange = {});
    void ApplyPerFrameFeatures();
    void TurnEverythingOff();
    // False, with a notice, while the game is loading.
    bool InGameOrSay();

    void LoadSettings();
    Settings CurrentSettings() const;
    void SaveSettingsIfChanged(double nowMs);
    void ApplyAccent();
    void Notify(const std::string& text);

    IGame& game_;
    Menu menu_;
    Overlays overlays_;
    std::unique_ptr<autotest::AutoTest> autoTest_;
    double nowMs_ = 0.0;
    std::string savedSettings_;
    double lastSettingsCheckMs_ = 0.0;
    std::vector<BoolSetting> boolSettings_;
    std::vector<IntSetting> intSettings_;

    // The game's own options (IGame::GameOptions); toggles and picks by option,
    // in deques so the menu can keep pointers to them.
    std::vector<GameOption> gameOptions_;
    std::vector<GamePage> gamePages_;
    std::string GameKey(std::size_t option) const;
    std::deque<bool> gameToggles_;
    std::deque<int> gamePicks_;
    // "Page/Group" -> sub-page id, and "Page/Label" -> sub-page id for the
    // game's own options that live inside a group. GroupRows are the submenu
    // rows added once every option is on its page.
    std::map<std::string, int> groupPages_;
    std::map<std::string, int> optionRoutes_;
    struct GroupRow {
        int parent;
        std::string page;
        std::string name;
        int sub;
    };
    std::vector<GroupRow> groupRows_;

    std::vector<ShortcutKey> shortcuts_;
    std::string waitingFor_;        // the option the next key is for
    double waitingUntilMs_ = 0.0;
    int shortcutPick_ = 0, shortcutsLanguage_ = -1;

    int keysPage_ = -1;
    std::string keysShown_;  // what ListKeys listed
    int wheelKeyIndex_ = 0, wheelPadIndex_ = 0, promptKeyIndex_ = 0;
    bool wheelOpen_ = false;
    int wheelPick_ = -1;
    bool promptsOn_ = true;
    When promptFor_ = When::Never, promptSeen_ = When::Never;  // on screen, and as last looked
    int promptStars_ = 0;
    double promptSinceMs_ = 0.0, nextMomentMs_ = 0.0;
    struct RuleState {
        bool seen = false;  // looked at since it was made
        bool on = false;    // what it waits for is happening
        bool set = false;   // and it did its thing
        std::string before;
        double lastMs = -1e12;
    };
    std::array<Rule, kRulePlaces> rules_{};
    std::array<RuleState, kRulePlaces> ruleStates_{};
    bool rulesOn_ = true;
    int rulesPage_ = -1, rulePlace_ = 0, ruleWhen_ = 0, ruleDo_ = 0, ruleTo_ = 0, ruleEnd_ = 0, rulesLanguage_ = -1;
    std::vector<std::string> ruleKeys_{std::string()};  // what "Do this" lists
    std::vector<std::string> rulesShownFor_;            // the favorites it was listed from
    std::vector<AddOn> addOns_;
    int addOnsPage_ = -1, addOnCopy_ = 0;
    AddOn running_;
    std::size_t runningAt_ = 0;
    int runningMissing_ = 0;
    double runningNextMs_ = 0.0, askedAddOnMs_ = -1e12;
    std::string askedAddOn_;
    std::vector<std::pair<std::string, std::string>> undo_;  // what the last add-on changed, as it was

    // Player
    bool godMode_ = false;
    bool playing_ = false;  // the game was in play last frame (live choices given back when it starts)
    bool neverWanted_ = false;
    int wantedChoice_ = 0;
    bool neverRagdoll_ = false;
    bool unlimitedStamina_ = false;
    bool superJump_ = false;
    bool fastRun_ = false;
    bool fastSwim_ = false;
    bool explosiveMelee_ = false;
    bool invisible_ = false;
    bool unlimitedBreath_ = false;
    bool flying_ = false;  // not saved: starting a game in mid-air would surprise
    int cashIndex_ = 0;
    int bankIndex_ = 0;

    // Partner
    std::vector<Choice> partnerLooks_;
    int partnerLookIndex_ = 0;
    bool partnerInvincible_ = false;

    // Vehicles
    std::vector<VehicleCategory> catalog_;
    bool spawnUpgraded_ = false;
    bool spawnInside_ = true;  // the player goes in the driver's seat of what they spawn
    int paintIndex_ = 0;
    int neonIndex_ = 0;
    int plateIndex_ = 0;
    bool vehicleInvincible_ = false;
    bool bulletproofTires_ = false;
    bool seatbelt_ = false;
    bool stayOnBike_ = false;
    bool hornBoost_ = false;
    bool driftMode_ = false;
    bool rainbowPaint_ = false;

    // Weapons
    bool infiniteAmmo_ = false;
    bool explosiveAmmo_ = false;
    bool fireAmmo_ = false;
    bool oneHitKill_ = false;
    bool teleportGun_ = false;

    // World
    int hour_ = 12;
    std::vector<Choice> weather_;
    int weatherIndex_ = 0;
    bool freezeTime_ = false;
    int timeScaleIndex_ = 0;
    bool slowMenu_ = false;    // the game slows down while the menu is open
    bool slowedMenu_ = false;  // and it's slowed now
    int gravityIndex_ = 0;
    bool blackout_ = false;
    bool noTraffic_ = false;
    bool noPedestrians_ = false;
    bool riotMode_ = false;  // not saved, like the rest of the world's state
    std::vector<Choice> scenes_;
    int sceneIndex_ = 0;
    std::vector<Choice> animals_;
    int animalIndex_ = 0;

    // Teleport
    std::vector<Place> landmarks_;
    int landmarkIndex_ = 0;
    int saveSlot_ = 0;
    int loadSlot_ = 0;
    std::array<std::optional<Vec3>, kLocationSlots> locations_{};
    std::array<std::string, kLocationSlots> locationNames_{};  // "" when unnamed
    int nameSlot_ = 0;

    // Display
    int speedUnitsIndex_ = 0;
    bool hideHud_ = false;
    bool showHelp_ = true;

    // Settings
    int accentModeIndex_ = 0;
    int fixedColorIndex_ = 0;
    bool chaseWhenWanted_ = true;
    int menuSideIndex_ = 0;
    int menuStyleIndex_ = 3;     // 0 Obsidian, 1 Hologram, 2 Aurora, 3 Sidebar (the default)
    int menuSizeIndex_ = 1;      // kMenuSizes: Medium
    bool animatedLogo_ = true;   // Obsidian: the neon on the header's X
    bool reduceMotion_ = false;  // REQ-UX-006: Settings > Reduce motion
    bool menuSounds_ = true;     // Settings > Menu sounds
    int openKeyIndex_ = 0;  // F4
    std::string startNotice_;  // shown on the first frame (the open key moved)
    // REQ-UX-005: the welcome screen, over the game once you're playing: how to
    // open the menu and where the community is. Once each time the game
    // starts, or only for a new version (each host's ViceX has its own settings).
    enum class Welcome { EveryStart, NewVersions, Off };
    int welcomeIndex_ = 0;               // Welcome::EveryStart
    std::string welcomeSeen_;            // the version last welcomed to
    bool welcomePending_ = false;        // to be shown in this run
    double welcomeAtMs_ = -1.0;          // when it shows; -1: not in play yet
    double welcomeSinceMs_ = -1.0;       // on screen since then; -1: it isn't
    double welcomeLeftMs_ = -1.0;        // going away since then; -1: it isn't
    double welcomeStepMs_ = 0.0;         // the last look at it
    double welcomeOutMs_ = 0.0;          // how long that takes
    double nextWelcomeMs_ = 0.0;
    int padOpenIndex_ = 0;  // PadOpen::RbRight
    int favoriteKeysIndex_ = 0;  // FavoriteKeys::Off
    int languageIndex_ = 0;  // lang::Language: English

    // Profiles: saved sets of options. Empty slots have no value.
    std::array<std::optional<Settings>, kProfileSlots> profiles_{};
    int profileSaveSlot_ = 0;
    int profileLoadSlot_ = 0;
    int profileClearSlot_ = 0;
    std::array<std::string, kProfileSlots> profileNames_{};  // "" when unnamed
    int profileRenameSlot_ = 0;
    int profileExportSlot_ = 0;
    int profileImportSlot_ = 0;

    // Hologram look
    int holoGlassIndex_ = 2;
    int holoTintIndex_ = 0;
    int holoGlowIndex_ = 1;
    bool holoScanlines_ = true;
    bool holoSweep_ = true;
    bool holoColorSplit_ = true;
    bool holoFlicker_ = true;
    bool holoBrackets_ = true;
};

}  // namespace vicex
