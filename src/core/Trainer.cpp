#include "core/Trainer.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iterator>
#include <random>
#include <set>

#include "core/Brand.h"
#include "core/Holo.h"
#include "core/Lang.h"
#include "core/Names.h"
#include "core/Version.h"

namespace vicex {

namespace {

constexpr double kSettingsCheckMs = 1000.0;  // how often to look for settings to save
constexpr float kTeleportForwardMeters = 8.0f;

struct NamedColor {
    const char* name;
    brand::Rgba color;
};

const std::array<NamedColor, 5> kAccentColors{{
    {"Violet", brand::kAccent},
    {"Green", brand::kVehicles},
    {"Coral", brand::kWeapons},
    {"Amber", brand::kWorld},
    {"Pink", brand::kPink},
}};

const std::array<NamedColor, 10> kPaints{{
    {"Violet", brand::kAccent},
    {"Black", {18, 18, 20, 255}},
    {"White", {235, 235, 240, 255}},
    {"Silver", {160, 165, 172, 255}},
    {"Red", {200, 30, 35, 255}},
    {"Orange", {235, 120, 30, 255}},
    {"Yellow", {240, 200, 40, 255}},
    {"Green", {29, 158, 117, 255}},
    {"Blue", {40, 90, 200, 255}},
    {"Pink", {212, 83, 126, 255}},
}};

// The first entry turns the neon off.
const std::array<NamedColor, 8> kNeons{{
    {"Off", {0, 0, 0, 0}},
    {"Violet", brand::kAccent},
    {"White", {255, 255, 255, 255}},
    {"Red", {255, 20, 30, 255}},
    {"Blue", {20, 90, 255, 255}},
    {"Green", {20, 255, 120, 255}},
    {"Pink", {255, 60, 170, 255}},
    {"Amber", {255, 170, 20, 255}},
}};

// Settings > Menu size: how big the menu is, against the size it's laid out at.
const std::vector<std::string> kMenuSizeNames{"Small", "Medium", "Large", "Extra large"};
constexpr float kMenuSizes[] = {0.5f, 0.6f, 0.75f, 1.0f};

const std::vector<std::string> kPlates{"VICEX", "TRAINER", "STORY", "LEGEND", "FAST", "BOSS"};

struct TimeScale {
    const char* name;
    float scale;
};

const std::array<TimeScale, 3> kTimeScales{{
    {"Normal", 1.0f},
    {"Slow", 0.6f},
    {"Very slow", 0.3f},
}};

// World > Slow while the menu is open.
constexpr float kMenuTimeScale = 0.1f;

const std::vector<std::string> kGravityNames{"Normal", "Low", "Very low", "None"};

// Keys the menu can open with. F4 is the default: darner and larp took F5
// for their on-foot keys (December 2026), and VODKA, larp's fork, has it
// too, with F6, F8, F9 and F10. The others help when another mod already
// uses it.
const std::vector<std::string> kOpenKeys{"F4", "F5", "F6", "F7", "F8", "F9", "F10", "F11", "Insert", "Home"};
constexpr const char* kOpenKeySetting = "menu.open_key";
// Written once the open key moved from F5 to F4: a later F5 is the player's
// own choice and stays.
constexpr const char* kOpenKeyMovedSetting = "menu.open_key_f4";
constexpr int kOldOpenKey = 1;  // F5 in kOpenKeys
// The gamepad's open combo. RB + right is also darner's and larp's character
// switch, so it can move to LB + RB or LS + RS (both sticks pressed in), or be
// turned off.
const std::vector<std::string> kPadOpenNames{"RB + right", "LB + RB", "LS + RS", "Off"};
constexpr const char* kPadOpenSetting = "menu.pad_open";
// Written once LS + RS took Off's place: a 2 saved before that meant Off.
constexpr const char* kPadOpenSticksSetting = "menu.pad_open_sticks";
constexpr const char* kWelcomeSeenSetting = "menu.welcome_seen";  // the version last welcomed to
// Written once Sidebar became the default look (V2): a later Obsidian or
// Aurora is the player's choice, not an old default. Builds of V2 in the
// making wrote the Aurora mark when Aurora was their default.
constexpr const char* kMenuStyleSetting = "menu.style";
constexpr const char* kAuroraDefaultSetting = "menu.style_aurora";
constexpr const char* kLanguageCodeSetting = "menu.language_code";
constexpr const char* kSidebarDefaultSetting = "menu.style_sidebar";
constexpr int kObsidianStyle = 0;  // in Menu style's choices
constexpr int kAuroraStyle = 2;
constexpr int kSidebarStyle = 3;
constexpr int kOldPadOff = 2;
const std::vector<std::string> kFavoriteKeyNames{"Off", "Ctrl + 1-9", "Alt + 1-9"};
constexpr const char* kFavoriteKeysSetting = "menu.favorite_keys";
constexpr double kWaitForKeyMs = 8000.0;
constexpr std::size_t kMostShortcuts = 24;
constexpr std::size_t kMostFound = 60;  // what a search shows of the game's own lists
// Settings that belong to the player's keyboard and gamepad, not to a profile.
bool IsDeviceSetting(const std::string& key) {
    return key == kOpenKeySetting || key == kPadOpenSetting || key == kFavoriteKeysSetting ||
           key == "menu.wheel_key" || key == "menu.wheel_pad" || key == "menu.prompt_key" || key == "menu.welcome";
}

// Favorites and recent options are saved as one line, separated by this.
constexpr char kListSeparator = '|';

std::string JoinList(const std::vector<std::string>& items) {
    std::string text;
    for (const auto& item : items) {
        if (!text.empty()) text += kListSeparator;
        text += item;
    }
    return text;
}

std::vector<std::string> SplitList(const std::string& text) {
    std::vector<std::string> items;
    std::size_t start = 0;
    while (start < text.size()) {
        std::size_t end = text.find(kListSeparator, start);
        if (end == std::string::npos) end = text.size();
        if (end > start) items.push_back(text.substr(start, end - start));
        start = end + 1;
    }
    return items;
}

std::string ProfileKey(int slot, const std::string& key) {
    return "profile." + std::to_string(slot + 1) + "." + key;
}

std::vector<std::string> ProfileSlots() {
    std::vector<std::string> slots;
    for (int i = 1; i <= kProfileSlots; ++i) slots.push_back("Profile " + std::to_string(i));
    return slots;
}

std::string ProfileFile(int slot) { return "profile-" + std::to_string(slot + 1) + ".ini"; }

// Hologram look (Settings > Hologram).
struct GlassLevel {
    const char* name;
    std::uint8_t alpha;
};
const std::array<GlassLevel, 5> kGlassLevels{{
    {"Clear", 70}, {"Light", 120}, {"Medium", 170}, {"Dark", 215}, {"Solid", 250},
}};

struct HoloTint {
    const char* name;
    brand::Rgba tint;    // edges, scanlines
    brand::Rgba header;  // multiplies the header image
};
const std::array<HoloTint, 6> kHoloTints{{
    {"Ice", brand::kHolo, {255, 255, 255, 255}},
    {"Violet", {0xB4, 0xA8, 0xFF, 255}, {0xE6, 0xDE, 0xFF, 255}},
    {"Cyan", {0x7F, 0xE8, 0xFF, 255}, {0xD6, 0xF7, 0xFF, 255}},
    {"Mint", {0x8C, 0xF5, 0xC8, 255}, {0xD8, 0xFF, 0xEC, 255}},
    {"Rose", {0xFF, 0xA0, 0xC8, 255}, {0xFF, 0xD8, 0xE8, 255}},
    {"Gold", {0xFF, 0xD2, 0x8A, 255}, {0xFF, 0xEE, 0xD0, 255}},
}};

struct GlowLevel {
    const char* name;
    float strength;
};
const std::array<GlowLevel, 3> kGlowLevels{{{"Soft", 0.6f}, {"Normal", 1.0f}, {"Strong", 1.6f}}};

template <typename T, std::size_t N>
std::vector<std::string> NamesOf(const std::array<T, N>& items) {
    std::vector<std::string> names;
    for (const auto& item : items) names.emplace_back(item.name);
    return names;
}

template <std::size_t N>
std::vector<std::string> Names(const std::array<NamedColor, N>& colors) {
    std::vector<std::string> names;
    for (const auto& color : colors) names.emplace_back(color.name);
    return names;
}

std::vector<std::string> Labels(const std::vector<Choice>& choices) {
    std::vector<std::string> labels;
    labels.reserve(choices.size());
    for (const auto& choice : choices) labels.push_back(choice.label);
    return labels;
}

std::vector<std::string> Hours() {
    std::vector<std::string> hours;
    for (int h = 0; h < 24; ++h) {
        char text[8];
        std::snprintf(text, sizeof(text), "%02d:00", h);
        hours.emplace_back(text);
    }
    return hours;
}

std::vector<std::string> Slots() {
    std::vector<std::string> slots;
    for (int i = 1; i <= kLocationSlots; ++i) slots.push_back("Slot " + std::to_string(i));
    return slots;
}

std::string OnOff(const std::string& name, bool on) { return name + (on ? ": on" : ": off"); }

std::string FormatPosition(const Vec3& p) {
    char text[64];
    std::snprintf(text, sizeof(text), "%.2f,%.2f,%.2f", p.x, p.y, p.z);
    return text;
}

// Saved spots come from settings.ini, which players may share, so anything
// that isn't a real place in the world is ignored rather than teleported to.
constexpr float kMaxWorldCoordinate = 20000.0f;

std::optional<Vec3> ParsePosition(const std::string& text) {
    Vec3 p;
    // "x,y,z", as sscanf's "%f,%f,%f" read it.
    const char* at = text.c_str();
    float* parts[3] = {&p.x, &p.y, &p.z};
    for (int i = 0; i < 3; ++i) {
        char* end = nullptr;
        *parts[i] = std::strtof(at, &end);
        if (end == at || (i < 2 && *end != ',')) return std::nullopt;
        at = end + (i < 2 ? 1 : 0);
    }
    for (const float value : {p.x, p.y, p.z}) {
        if (!std::isfinite(value) || std::fabs(value) > kMaxWorldCoordinate) return std::nullopt;
    }
    return p;
}

int Clamp(int value, std::size_t count) {
    if (count == 0) return 0;
    return std::clamp(value, 0, static_cast<int>(count) - 1);
}

template <typename T>
const T& At(const std::vector<T>& items, int index) {
    return items[static_cast<std::size_t>(index)];
}

template <typename T, std::size_t N>
const T& At(const std::array<T, N>& items, int index) {
    return items[static_cast<std::size_t>(index)];
}

constexpr const char* kNotInVehicle = "Get in a vehicle first";

// Rainbow paint: a full turn of the color wheel every few seconds, in vivid
// colors (full saturation and brightness).
constexpr double kRainbowPeriodMs = 6000.0;

brand::Rgba RainbowColor(double nowMs) {
    const double turn = std::fmod(nowMs, kRainbowPeriodMs) / kRainbowPeriodMs;
    const double h = (turn < 0.0 ? turn + 1.0 : turn) * 6.0;  // which sixth of the wheel
    const double x = 1.0 - std::fabs(std::fmod(h, 2.0) - 1.0);
    double r = 0.0, g = 0.0, b = 0.0;
    switch (static_cast<int>(h) % 6) {
        case 0: r = 1.0; g = x; break;
        case 1: r = x; g = 1.0; break;
        case 2: g = 1.0; b = x; break;
        case 3: g = x; b = 1.0; break;
        case 4: r = x; b = 1.0; break;
        default: r = 1.0; b = x; break;
    }
    auto channel = [](double v) { return static_cast<std::uint8_t>(std::lround(v * 255.0)); };
    return {channel(r), channel(g), channel(b), 255};
}

}  // namespace

Trainer::Trainer(IGame& game) : game_(game) {
    menu_.sound = [this](UiSound sound) {
        if (menuSounds_) game_.UiSound(sound);
    };
    menu_.trace = [this](const std::string& what) { game_.Trace("Menu: " + what); };
    menu_.note = [this](const std::string& key, bool on) { return game_.OptionNote(key, on); };
    catalog_ = game_.VehicleCatalog();
    weather_ = game_.WeatherTypes();
    landmarks_ = game_.Landmarks();
    partnerLooks_ = game_.PartnerLooks();
    animals_ = game_.Animals();
    scenes_ = game_.WeatherScenes();
    gameOptions_ = game_.GameOptions();
    gamePages_ = game_.GamePages();
    gameToggles_.assign(gameOptions_.size(), false);
    gamePicks_.assign(gameOptions_.size(), 0);
    RegisterSettings();
    LoadSettings();
    BuildMenu();
    ApplyAccent();
    game_.SetSpawnInside(spawnInside_);
}

std::string Trainer::GameKey(std::size_t option) const {
    return gameOptions_[option].page + "/" + gameOptions_[option].label;
}

const std::vector<std::string>& Trainer::OpenKeyNames() { return kOpenKeys; }

const std::string& Trainer::OpenKeyName() const { return At(kOpenKeys, Clamp(openKeyIndex_, kOpenKeys.size())); }

PadOpen Trainer::PadOpenCombo() const {
    return static_cast<PadOpen>(Clamp(padOpenIndex_, kPadOpenNames.size()));
}

Trainer::FavoriteKeys Trainer::FavoriteShortcuts() const {
    return static_cast<FavoriteKeys>(Clamp(favoriteKeysIndex_, kFavoriteKeyNames.size()));
}

void Trainer::UseFavorite(int n, double nowMs) {
    nowMs_ = nowMs;
    if (n < 1 || !menu_.UseFavorite(static_cast<std::size_t>(n - 1), nowMs)) {
        Notify("No favorite " + std::to_string(n) + " to run");
    }
}

const std::vector<std::string>& Trainer::ShortcutKeyNames() {
    static const std::vector<std::string> names = [] {
        std::vector<std::string> all;
        for (int i = 1; i <= 12; ++i) all.push_back("F" + std::to_string(i));
        for (char c = '0'; c <= '9'; ++c) all.push_back(std::string(1, c));
        for (char c = '0'; c <= '9'; ++c) all.push_back(std::string("Num ") + c);
        // Not the keys you walk with.
        for (char c = 'A'; c <= 'Z'; ++c) {
            if (c != 'W' && c != 'A' && c != 'S' && c != 'D') all.push_back(std::string(1, c));
        }
        return all;
    }();
    return names;
}

void Trainer::AskForKey() {
    const MenuItem* item = menu_.IsOpen() ? menu_.SelectedItem() : nullptr;
    if (item == nullptr) return;
    if (!menu_.CanUseOption(item->key)) return Notify("This option can't have a key");
    waitingFor_ = item->key;
    waitingUntilMs_ = nowMs_ + kWaitForKeyMs;
    menu_.Notify(lang::Tr("Press the key for it (Backspace: none)") + ": " + lang::Tr(item->label), nowMs_, kWaitForKeyMs);
}

void Trainer::PickKey(const std::string& name, double nowMs) {
    nowMs_ = nowMs;
    if (waitingFor_.empty()) return;
    if (const char* use = KeyInUse(name); use != nullptr) return Notify(use);
    const std::string option = std::move(waitingFor_);
    waitingFor_.clear();
    // One key for each option, and one option for each key.
    shortcuts_.erase(std::remove_if(shortcuts_.begin(), shortcuts_.end(),
                                    [&](const ShortcutKey& s) { return s.option == option || s.key == name; }),
                     shortcuts_.end());
    const std::string label = lang::Tr(menu_.LabelOf(option));
    if (name.empty()) {
        Notify(label + ": " + lang::Tr("no key"));
    } else if (shortcuts_.size() >= kMostShortcuts) {
        Notify("No room for more keys: remove one in Settings");
    } else {
        shortcuts_.push_back({name, option});
        Notify(name + ": " + label);
    }
    RefreshShortcuts();
}

void Trainer::UseShortcut(const std::string& name, double nowMs) {
    nowMs_ = nowMs;
    if (menu_.IsOpen() || name == OpenKeyName()) return;
    // "Ctrl+F6" is its own, else it's F6's: you may be running (Shift) or crouching (Ctrl).
    const auto plus = name.find('+');
    for (const std::string& key : {name, plus == std::string::npos || name.rfind("Pad ", 0) == 0 ? name : name.substr(plus + 1)}) {
        for (const ShortcutKey& shortcut : shortcuts_) {
            if (shortcut.key != key) continue;
            if (!menu_.UseOption(shortcut.option, nowMs)) Notify("That key's option isn't here now");
            return;
        }
    }
}

void Trainer::RefreshShortcuts() {
    std::vector<std::string> labels;
    for (const ShortcutKey& shortcut : shortcuts_) {
        const std::string label = menu_.LabelOf(shortcut.option);
        labels.push_back(shortcut.key + ": " + (label.empty() ? shortcut.option : lang::Tr(label)));
    }
    if (labels.empty()) labels.emplace_back("None yet");
    menu_.SetChoices("Settings/Shortcut keys", std::move(labels));
    shortcutsLanguage_ = languageIndex_;
}

void Trainer::Notify(const std::string& text) { menu_.Notify(text, nowMs_); }

void Trainer::OnAction(Action action, double nowMs) {
    nowMs_ = nowMs;
    if (action == Action::Shortcut) return AskForKey();
    menu_.HandleAction(action, nowMs);
}

void Trainer::Tick(double nowMs) {
    nowMs_ = nowMs;
    lang::Set(game_.MenuLanguage(languageIndex_));  // also after a profile or the settings load
    if (shortcutsLanguage_ != languageIndex_) RefreshShortcuts();
    if (!waitingFor_.empty() && (nowMs > waitingUntilMs_ || !menu_.IsOpen())) waitingFor_.clear();
    game_.BeginFrame();
    ApplyPerFrameFeatures();
    std::string changedKey;
    std::vector<std::string> changedChoices;
    for (int i = 0; i < 8 && game_.ChangedChoices(changedKey, changedChoices); ++i) {
        menu_.SetChoices(changedKey, std::move(changedChoices));
        changedChoices.clear();
    }
    if (!startNotice_.empty()) {
        Notify(startNotice_);
        startNotice_.clear();
        welcomePending_ = false;  // one thing at a time: the welcome waits for the next start
    }
    game_.ReduceMotion(reduceMotion_);
    StepWelcome();
    for (std::string notice; game_.TakeNotice(notice);) Notify(notice);

    menu_.chase = chaseWhenWanted_ && game_.WantedLevel() > 0;
    menu_.rightSide = menuSideIndex_ == 1;
    menu_.scale = kMenuSizes[std::clamp(menuSizeIndex_, 0, static_cast<int>(std::size(kMenuSizes)) - 1)];
    menu_.look = menuStyleIndex_ == 1               ? MenuLook::Hologram
                 : menuStyleIndex_ == kAuroraStyle  ? MenuLook::Aurora
                 : menuStyleIndex_ == kSidebarStyle ? MenuLook::Sidebar
                                                    : MenuLook::Obsidian;
    menu_.neon = animatedLogo_ && !reduceMotion_;
    menu_.reduceMotion = reduceMotion_;
    menu_.showHelp = showHelp_;
    overlays_.useMph = speedUnitsIndex_ == 1;
    ApplyHoloStyle();

    StepExtras();
    menu_.Draw(game_, nowMs);
    DrawPrompt();
    DrawWheel();
    DrawWelcome();
    overlays_.Draw(game_, nowMs, menu_.CurrentAccent());
    SaveSettingsIfChanged(nowMs);
}

// Some game settings only last a frame, and others reset when the player
// changes character or vehicle, so features are applied every frame while on.
void Trainer::ApplyPerFrameFeatures() {
    // Not while a save loads: changing the player then has frozen the game.
    if (!game_.InPlay()) {
        playing_ = false;
        return;
    }
    if (!playing_) {
        // Playing (at start, or after a load): live choices saved with
        // something other than their first pick, the game gets them back.
        playing_ = true;
        for (std::size_t i = 0; i < gameOptions_.size(); ++i) {
            if (gameOptions_[i].live && gamePicks_[i] != 0) game_.UseGameOption(GameKey(i), gamePicks_[i]);
        }
    }
    if (godMode_) game_.SetPlayerInvincible(true);
    if (neverWanted_) game_.ClearWantedLevel();
    if (neverRagdoll_) game_.SetNeverRagdoll(true);
    if (unlimitedStamina_) game_.RestoreStaminaThisFrame();
    if (superJump_) game_.SuperJumpThisFrame();
    if (fastRun_) game_.SetFastRun(true);
    if (fastSwim_) game_.SetFastSwim(true);
    if (explosiveMelee_) game_.ExplosiveMeleeThisFrame();
    if (invisible_) game_.SetInvisible(true);
    if (unlimitedBreath_) game_.SetUnlimitedBreath(true);
    if (flying_) game_.FlyThisFrame();
    if (partnerInvincible_ && game_.HasPartner()) game_.SetPartnerInvincible(true);

    if (vehicleInvincible_) game_.SetVehicleInvincible(true);
    if (bulletproofTires_) game_.SetBulletproofTires(true);
    if (seatbelt_) game_.SetSeatbelt(true);
    if (stayOnBike_) game_.SetStayOnBike(true);
    if (hornBoost_) game_.HornBoostThisFrame();
    if (driftMode_) game_.SetDriftMode(true);
    if (rainbowPaint_) game_.RainbowPaintThisFrame(RainbowColor(nowMs_));

    if (infiniteAmmo_) game_.SetInfiniteAmmo(true);
    if (explosiveAmmo_) game_.ExplosiveAmmoThisFrame();
    if (fireAmmo_) game_.FireAmmoThisFrame();
    if (oneHitKill_) game_.SetOneHitKill(true);
    if (teleportGun_) game_.TeleportGunThisFrame();

    const bool slow = slowMenu_ && menu_.IsOpen() && !game_.InScene();
    if (slow) {
        game_.SetTimeScale(kMenuTimeScale);
    } else if (timeScaleIndex_ != 0) {
        game_.SetTimeScale(At(kTimeScales, timeScaleIndex_).scale);
    } else if (slowedMenu_) {
        game_.SetTimeScale(1.0f);
    }
    slowedMenu_ = slow;
    if (gravityIndex_ != 0) game_.SetGravity(gravityIndex_);
    if (blackout_) game_.SetBlackout(true);
    if (noTraffic_) game_.TrafficOffThisFrame();
    if (noPedestrians_) game_.PedestriansOffThisFrame();
    if (riotMode_) game_.SetRiotMode(true);

    if (hideHud_) game_.HideHudThisFrame();

    for (std::size_t i = 0; i < gameOptions_.size(); ++i) {
        if (gameOptions_[i].kind == GameOption::Kind::Toggle && gameToggles_[i]) {
            game_.SetGameOption(gameOptions_[i].page + "/" + gameOptions_[i].label, true);
        }
    }
}

void Trainer::TurnEverythingOff() {
    // Undo every feature that changes the game until turned off.
    if (godMode_) game_.SetPlayerInvincible(false);
    if (neverRagdoll_) game_.SetNeverRagdoll(false);
    if (fastRun_) game_.SetFastRun(false);
    if (fastSwim_) game_.SetFastSwim(false);
    if (invisible_) game_.SetInvisible(false);
    if (unlimitedBreath_) game_.SetUnlimitedBreath(false);
    if (flying_) game_.StopFlying();
    if (partnerInvincible_ && game_.HasPartner()) game_.SetPartnerInvincible(false);
    if (vehicleInvincible_) game_.SetVehicleInvincible(false);
    if (bulletproofTires_) game_.SetBulletproofTires(false);
    if (seatbelt_) game_.SetSeatbelt(false);
    if (stayOnBike_) game_.SetStayOnBike(false);
    if (driftMode_) game_.SetDriftMode(false);
    if (infiniteAmmo_) game_.SetInfiniteAmmo(false);
    if (oneHitKill_) game_.SetOneHitKill(false);
    if (timeScaleIndex_ != 0 || slowedMenu_) game_.SetTimeScale(1.0f);
    slowedMenu_ = false;
    if (gravityIndex_ != 0) game_.SetGravity(0);
    if (blackout_) game_.SetBlackout(false);
    if (riotMode_) game_.SetRiotMode(false);
    if (freezeTime_) game_.FreezeTime(false);
    for (std::size_t i = 0; i < gameOptions_.size(); ++i) {
        if (gameOptions_[i].kind == GameOption::Kind::Toggle && gameToggles_[i]) {
            game_.SetGameOption(GameKey(i), false);
        }
        if (gameOptions_[i].live && gamePicks_[i] != 0) game_.UseGameOption(GameKey(i), 0);
    }

    // The keys, the gamepad combo and the language stay: a reset shouldn't
    // leave the menu unreachable or unreadable.
    const int language = languageIndex_;
    for (const auto& setting : boolSettings_) *setting.value = setting.fallback;
    for (const auto& setting : intSettings_) {
        if (!IsDeviceSetting(setting.key)) *setting.value = setting.fallback;
    }
    languageIndex_ = language;
    freezeTime_ = false;
    timeScaleIndex_ = 0;
    gravityIndex_ = 0;
    blackout_ = false;
    riotMode_ = false;
    flying_ = false;
    ApplyAccent();
}

// Actions that change the game wait for it: while a save or a mission loads
// (no character for 3 s), they're refused with a notice instead (REQ-REL-004).
// Toggles and choices left on already wait and apply once it's playing.
// The same in a cutscene, where an action can crash the game (D-004); what's
// left on stays on there.
bool Trainer::InGameOrSay() {
    if (!game_.InPlay()) {
        Notify("Not while the game is loading: try again once you're playing");
        return false;
    }
    if (game_.InScene()) {
        Notify("Not during a cutscene: try again once you're playing");
        return false;
    }
    return true;
}

void Trainer::StartSafe(const std::string& notice) {
    TurnEverythingOff();
    rulesOn_ = false;  // a rule could turn on what ended the last game
    // What's saved is what the file has: nothing is written until the player
    // changes something.
    savedSettings_ = CurrentSettings().Serialize();
    startNotice_ = notice;
}

void Trainer::StartAutoTest(const std::string& orders, const std::string& earlierLog, std::function<void(const std::string&)> write) {
    StartSafe({});
    promptsOn_ = false;
    welcomePending_ = false;
    game_.SetUnattended(true);
    autoTest_ = std::make_unique<autotest::AutoTest>(menu_, game_, autotest::ReadOrders(orders), earlierLog, std::move(write));
    menu_.heard = [this](const std::string& notice) { autoTest_->Heard(notice); };
}

void Trainer::ApplyHoloStyle() {
    const HoloTint& tint = At(kHoloTints, Clamp(holoTintIndex_, kHoloTints.size()));
    holo::Style style;
    style.tint = tint.tint;
    style.headerTint = tint.header;
    style.glassAlpha = At(kGlassLevels, Clamp(holoGlassIndex_, kGlassLevels.size())).alpha;
    style.glow = At(kGlowLevels, Clamp(holoGlowIndex_, kGlowLevels.size())).strength;
    style.scanlines = holoScanlines_;
    // Reduce motion stills the hologram too; its own settings stay as they are.
    style.sweep = holoSweep_ && !reduceMotion_;
    style.colorSplit = holoColorSplit_;
    style.flicker = holoFlicker_ && !reduceMotion_;
    style.brackets = holoBrackets_;
    menu_.style = style;
    overlays_.style = style;
}

void Trainer::RestoreHoloDefaults() {
    holoGlassIndex_ = 2;
    holoTintIndex_ = 0;
    holoGlowIndex_ = 1;
    holoScanlines_ = holoSweep_ = holoColorSplit_ = holoFlicker_ = holoBrackets_ = true;
}

void Trainer::ApplyAccent() {
    menu_.accentMode = accentModeIndex_ == 0 ? AccentMode::Reactive : AccentMode::Fixed;
    menu_.fixedAccent = At(kAccentColors, Clamp(fixedColorIndex_, kAccentColors.size())).color;
}

// ---------- Settings ----------

void Trainer::RegisterSettings() {
    boolSettings_ = {
        {"player.god_mode", &godMode_, false},
        {"player.never_wanted", &neverWanted_, false},
        {"player.never_ragdoll", &neverRagdoll_, false},
        {"player.unlimited_stamina", &unlimitedStamina_, false},
        {"player.super_jump", &superJump_, false},
        {"player.fast_run", &fastRun_, false},
        {"player.fast_swim", &fastSwim_, false},
        {"player.explosive_melee", &explosiveMelee_, false},
        {"player.invisible", &invisible_, false},
        {"player.unlimited_breath", &unlimitedBreath_, false},
        {"partner.invincible", &partnerInvincible_, false},
        {"vehicles.spawn_upgraded", &spawnUpgraded_, false},
        {"vehicles.spawn_inside", &spawnInside_, true},
        {"vehicles.invincible", &vehicleInvincible_, false},
        {"vehicles.bulletproof_tires", &bulletproofTires_, false},
        {"vehicles.seatbelt", &seatbelt_, false},
        {"vehicles.stay_on_bike", &stayOnBike_, false},
        {"vehicles.horn_boost", &hornBoost_, false},
        {"vehicles.drift_mode", &driftMode_, false},
        {"vehicles.rainbow_paint", &rainbowPaint_, false},
        {"weapons.infinite_ammo", &infiniteAmmo_, false},
        {"weapons.explosive_ammo", &explosiveAmmo_, false},
        {"weapons.fire_ammo", &fireAmmo_, false},
        {"weapons.one_hit_kill", &oneHitKill_, false},
        {"weapons.teleport_gun", &teleportGun_, false},
        {"world.no_traffic", &noTraffic_, false},
        {"world.no_pedestrians", &noPedestrians_, false},
        {"world.slow_menu", &slowMenu_, false},
        {"display.speedometer", &overlays_.speedometer, false},
        {"display.coordinates", &overlays_.coordinates, false},
        {"display.fps", &overlays_.fps, false},
        {"display.hide_hud", &hideHud_, false},
        {"display.help_line", &showHelp_, true},
        {"menu.chase_colors", &chaseWhenWanted_, true},
        {"menu.animated_logo", &animatedLogo_, true},
        {"menu.reduce_motion", &reduceMotion_, false},
        {"menu.sounds", &menuSounds_, true},
        {"hologram.scanlines", &holoScanlines_, true},
        {"hologram.light_sweep", &holoSweep_, true},
        {"hologram.color_split", &holoColorSplit_, true},
        {"hologram.flicker", &holoFlicker_, true},
        {"hologram.corner_marks", &holoBrackets_, true},
    };
    intSettings_ = {
        {"partner.look", &partnerLookIndex_, 0, static_cast<int>(partnerLooks_.size())},
        {"vehicles.paint", &paintIndex_, 0, static_cast<int>(kPaints.size())},
        {"vehicles.neon", &neonIndex_, 0, static_cast<int>(kNeons.size())},
        {"vehicles.plate", &plateIndex_, 0, static_cast<int>(kPlates.size())},
        {"display.speed_units", &speedUnitsIndex_, 0, 2},
        {"menu.accent_mode", &accentModeIndex_, 0, 2},
        {"menu.fixed_color", &fixedColorIndex_, 0, static_cast<int>(kAccentColors.size())},
        {"menu.position", &menuSideIndex_, 0, 2},
        {"menu.size", &menuSizeIndex_, 1, static_cast<int>(kMenuSizeNames.size())},
        {kMenuStyleSetting, &menuStyleIndex_, kSidebarStyle, 4},
        {kOpenKeySetting, &openKeyIndex_, DefaultKeyIn(kOpenKeys, kOpenKeySetting), static_cast<int>(kOpenKeys.size())},
        {kPadOpenSetting, &padOpenIndex_, 0, static_cast<int>(kPadOpenNames.size())},
        {kFavoriteKeysSetting, &favoriteKeysIndex_, 0, static_cast<int>(kFavoriteKeyNames.size())},
        {"menu.language", &languageIndex_, 0, lang::Count()},
        {"hologram.glass", &holoGlassIndex_, 2, static_cast<int>(kGlassLevels.size())},
        {"hologram.tint", &holoTintIndex_, 0, static_cast<int>(kHoloTints.size())},
        {"hologram.glow", &holoGlowIndex_, 1, static_cast<int>(kGlowLevels.size())},
    };
    RegisterExtraSettings();
    // The game's own toggles are saved under game.<page>.<label>.
    for (std::size_t i = 0; i < gameOptions_.size(); ++i) {
        if (gameOptions_[i].kind != GameOption::Kind::Toggle || !gameOptions_[i].saved) continue;
        std::string key = "game." + gameOptions_[i].page + "." + gameOptions_[i].label;
        for (char& c : key) {
            if (c == ' ') c = '_';
            if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        }
        boolSettings_.push_back({key, &gameToggles_[i], false});
    }
    // And their live choices, by the same name.
    for (std::size_t i = 0; i < gameOptions_.size(); ++i) {
        if (gameOptions_[i].kind != GameOption::Kind::Choice || !gameOptions_[i].live || !gameOptions_[i].saved) continue;
        std::string key = "game." + gameOptions_[i].page + "." + gameOptions_[i].label;
        for (char& c : key) {
            if (c == ' ') c = '_';
            if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        }
        intSettings_.push_back({key, &gamePicks_[i], 0, static_cast<int>(std::max<std::size_t>(1, gameOptions_[i].choices.size()))});
    }
}

namespace {
// The language is kept by its code too: a number after the built-in ones
// depends on which files are in vicex\lang. Saved without a code, only a
// built-in language's number is sure.
int LanguageIn(const Settings& s) {
    const int number = s.GetInt("menu.language", 0);
    if (number >= 0 && number < lang::kLanguageCount) return number;
    return std::max(0, lang::Find(s.GetString(kLanguageCodeSetting, "")));
}
}  // namespace

void Trainer::LoadSettings() {
    const Settings s = Settings::Parse(game_.LoadSettings());
    for (const auto& setting : boolSettings_) *setting.value = s.GetBool(setting.key, setting.fallback);
    for (const auto& setting : intSettings_) {
        *setting.value = Clamp(s.GetInt(setting.key, setting.fallback), static_cast<std::size_t>(setting.count));
    }
    languageIndex_ = LanguageIn(s);
    for (int i = 0; i < kLocationSlots; ++i) {
        locations_[static_cast<std::size_t>(i)] =
            ParsePosition(s.GetString("teleport.slot" + std::to_string(i + 1), ""));
        locationNames_[static_cast<std::size_t>(i)] =
            CleanName(s.GetString("teleport.slot" + std::to_string(i + 1) + ".name", ""));
    }
    RefreshLocationChoices();
    menu_.SetFavorites(SplitList(s.GetString("menu.favorites", "")));
    menu_.SetRecent(SplitList(s.GetString("menu.recent", "")));
    // "F7=Player/God mode", as many as there are.
    shortcuts_.clear();
    for (const std::string& entry : SplitList(s.GetString("menu.shortcuts", ""))) {
        const auto equals = entry.find('=');
        if (equals == std::string::npos || shortcuts_.size() >= kMostShortcuts) continue;
        const std::string name = entry.substr(0, equals), option = entry.substr(equals + 1);
        const bool taken = std::any_of(shortcuts_.begin(), shortcuts_.end(),
                                       [&](const ShortcutKey& k) { return k.key == name || k.option == option; });
        if (option.empty() || taken || !IsShortcutName(name)) continue;
        shortcuts_.push_back({name, option});
    }
    RefreshShortcuts();
    LoadRules(s);
    // F5 saved before the open key moved was the old default, not a choice:
    // it now opens darner's and larp's on-foot keys too, so it moves to F4.
    const bool moveOpenKey = !s.GetBool(kOpenKeyMovedSetting, false) && s.Has(kOpenKeySetting) &&
                             openKeyIndex_ == kOldOpenKey;
    if (moveOpenKey) {
        openKeyIndex_ = 0;
        startNotice_ = "The menu now opens with " + OpenKeyName() + ": darner, larp and VODKA use F5";
    }
    // An old default moves to Sidebar once (Settings > Menu style brings it back):
    // Obsidian saved before V2, or Aurora saved while it was the default.
    // Hologram was always a choice and stays.
    if (!s.GetBool(kSidebarDefaultSetting, false) && s.Has(kMenuStyleSetting)) {
        const bool auroraWasDefault = s.GetBool(kAuroraDefaultSetting, false);
        if ((menuStyleIndex_ == kObsidianStyle && !auroraWasDefault) || (menuStyleIndex_ == kAuroraStyle && auroraWasDefault)) {
            menuStyleIndex_ = kSidebarStyle;
        }
    }
    const bool movePadOff = !s.GetBool(kPadOpenSticksSetting, false) && s.Has(kPadOpenSetting) &&
                            padOpenIndex_ == kOldPadOff;
    if (movePadOff) padOpenIndex_ = static_cast<int>(PadOpen::Off);
    welcomeSeen_ = s.GetString(kWelcomeSeenSetting, "");
    const auto welcome = static_cast<Welcome>(welcomeIndex_);
    welcomePending_ = welcome == Welcome::EveryStart || (welcome == Welcome::NewVersions && welcomeSeen_ != kVersion);

    // A profile slot exists if the file has any of its values.
    for (int slot = 0; slot < kProfileSlots; ++slot) {
        Settings profile;
        bool found = false;
        auto copy = [&](const std::string& key) {
            if (IsDeviceSetting(key) || !s.Has(ProfileKey(slot, key))) return;
            profile.SetString(key, s.GetString(ProfileKey(slot, key), ""));
            found = true;
        };
        for (const auto& setting : boolSettings_) copy(setting.key);
        for (const auto& setting : intSettings_) copy(setting.key);
        copy(kLanguageCodeSetting);
        if (found) profiles_[static_cast<std::size_t>(slot)] = profile;
        profileNames_[static_cast<std::size_t>(slot)] = CleanName(s.GetString(ProfileKey(slot, "name"), ""));
    }
    RefreshProfileChoices();
    // Saved at the next check when the key moved, so it moves once.
    savedSettings_ = moveOpenKey || movePadOff ? std::string() : CurrentSettings().Serialize();
}

Settings Trainer::CurrentSettings() const {
    Settings s;
    for (const auto& setting : boolSettings_) s.SetBool(setting.key, *setting.value);
    for (const auto& setting : intSettings_) s.SetInt(setting.key, *setting.value);
    s.SetString(kLanguageCodeSetting, lang::Code(languageIndex_));
    s.SetBool(kOpenKeyMovedSetting, true);
    s.SetBool(kPadOpenSticksSetting, true);
    if (!welcomeSeen_.empty()) s.SetString(kWelcomeSeenSetting, welcomeSeen_);
    s.SetBool(kSidebarDefaultSetting, true);
    for (int i = 0; i < kLocationSlots; ++i) {
        const auto& location = locations_[static_cast<std::size_t>(i)];
        if (location) s.SetString("teleport.slot" + std::to_string(i + 1), FormatPosition(*location));
        const std::string& name = locationNames_[static_cast<std::size_t>(i)];
        if (!name.empty()) s.SetString("teleport.slot" + std::to_string(i + 1) + ".name", name);
    }
    if (!menu_.Favorites().empty()) s.SetString("menu.favorites", JoinList(menu_.Favorites()));
    if (!menu_.Recent().empty()) s.SetString("menu.recent", JoinList(menu_.Recent()));
    if (!shortcuts_.empty()) {
        std::vector<std::string> entries;
        for (const ShortcutKey& shortcut : shortcuts_) entries.push_back(shortcut.key + "=" + shortcut.option);
        s.SetString("menu.shortcuts", JoinList(entries));
    }
    SaveRules(s);
    for (int slot = 0; slot < kProfileSlots; ++slot) {
        const auto& profile = profiles_[static_cast<std::size_t>(slot)];
        const std::string& name = profileNames_[static_cast<std::size_t>(slot)];
        if (!name.empty()) s.SetString(ProfileKey(slot, "name"), name);
        if (!profile) continue;
        auto copy = [&](const std::string& key) {
            if (profile->Has(key)) s.SetString(ProfileKey(slot, key), profile->GetString(key, ""));
        };
        for (const auto& setting : boolSettings_) copy(setting.key);
        for (const auto& setting : intSettings_) copy(setting.key);
        copy(kLanguageCodeSetting);
    }
    return s;
}

// A profile holds every option except the open key and combo, which belong to the keyboard and gamepad.
void Trainer::SaveProfile(int slot) {
    Settings profile;
    for (const auto& setting : boolSettings_) profile.SetBool(setting.key, *setting.value);
    for (const auto& setting : intSettings_) {
        if (!IsDeviceSetting(setting.key)) profile.SetInt(setting.key, *setting.value);
    }
    profile.SetString(kLanguageCodeSetting, lang::Code(languageIndex_));
    profiles_[static_cast<std::size_t>(slot)] = profile;
}

bool Trainer::LoadProfile(int slot) {
    const auto& profile = profiles_[static_cast<std::size_t>(slot)];
    if (!profile) return false;
    // Undo what is on now, so options the profile turns off really turn off.
    TurnEverythingOff();
    for (const auto& setting : boolSettings_) *setting.value = profile->GetBool(setting.key, setting.fallback);
    for (const auto& setting : intSettings_) {
        if (IsDeviceSetting(setting.key)) continue;
        *setting.value = Clamp(profile->GetInt(setting.key, setting.fallback), static_cast<std::size_t>(setting.count));
    }
    languageIndex_ = LanguageIn(*profile);
    ApplyAccent();
    return true;
}

void Trainer::SaveSettingsIfChanged(double nowMs) {
    if (autoTest_ || nowMs - lastSettingsCheckMs_ < kSettingsCheckMs) return;
    lastSettingsCheckMs_ = nowMs;
    const std::string current = CurrentSettings().Serialize();
    if (current == savedSettings_) return;
    game_.SaveSettings(current);
    savedSettings_ = current;
}

// ---------- Menu ----------

namespace {
// The menu's sub-pages: each top page's options grouped under a row of its
// own, so no page is a long flat list. "labels" are the game's own options
// (IGame::GameOptions) routed into the sub-page; the trainer's own items are
// placed there by the Build* calls. A label left out stays on the top page.
struct OptionGroup {
    const char* name;
    std::vector<const char*> labels;  // not an initializer_list: its array would die after the map is built
};
const std::map<std::string, std::vector<OptionGroup>>& MenuGroups() {
    static const std::map<std::string, std::vector<OptionGroup>> groups = {
        {"Player",
         {
             {"Movement",
              {"Air jump", "Jump height", "Jump forward", "Explosive landing", "Run speed", "Size", "Stance", "No gravity",
               "No collision", "Launch into the air", "Run indoors"}},
             {"Defenses",
              {"Bulletproof", "Fireproof", "Explosion-proof", "No fall or crash damage",
               "Melee-proof", "Fast health regeneration", "Max health", "Restore all vitals",
               "Keep vitals full", "Freeze yourself", "Opacity", "Unlimited special ability",
               "Use special ability", "Refill focus", "Back to where you fell"}},
             {"Money", {"Set cash", "Set bank money", "Lock cash", "Lock bank money"}},
         }},
        {"Vehicles",
         {
             {"Performance",
              {"Auto repair", "Vehicle jump", "Engine power", "Top speed boost", "Grip", "Brake power", "Refill nitrous",
               "Drag timer", "Jump meter"}},
             {"Fuel & engine", {"Refuel", "Infinite fuel", "Engine", "Keep engine running", "Stop dead"}},
             {"Customize",
              {"Always clean", "Make it filthy", "Lights", "Doors", "Indicators", "Livery", "Extras", "Police siren"}},
             {"Safety & assists",
              {"No vehicle damage", "Fix tires", "No vehicle gravity", "Autopilot to waypoint", "Cruise around",
               "Stop autopilot", "Autopilot speed", "Driving style", "Cruise control", "Speed limiter"}},
             {"Ownership",
              {"Make it mine", "Remove tracker", "Bring last vehicle", "Doors of your last vehicle",
               "Explode last vehicle", "Delete last spawned"}},
         }},
        {"Weapons",
         {
             {"Ammo",
              {"Full ammo", "No reload", "Refill current weapon", "Remove all ammo", "No spread", "No recoil", "Explosive ammo type",
               "Fire ammo type"}},
             {"Aiming",
              {"Aim assist", "Aim assist: where", "Aim assist: circle", "Bullet spread", "Crosshair bloom", "Bloom per shot",
               "Crosshair recovery"}},
             {"Damage", {"Damage multiplier"}},
         }},
        {"World",
         {
             {"Weather & sky", {"Rain", "Snow", "Wind", "Waves", "Lightning"}},
             {"Traffic & population",
              {"Riot includes you", "No trains", "No boats", "Traffic density", "Pedestrian density", "Ghost town",
               "Keep area clear", "Put out fires"}},
             {"Time & physics", {"Clock speed", "Time of day", "Sea level"}},
         }},
        {"Teleport", {{"Saved & custom", {"To coordinates", "Undo last teleport", "Into the nearest vehicle", "To the other character"}}}},
        {"NPCs",
         {
             {"People",
              {"Everyone ignores you", "Everyone flees", "Attitude of everyone", "Freeze people nearby",
               "People nearby invincible", "People nearby can't aim", "Kill people nearby",
               "Launch people nearby", "Disarm people nearby"}},
             {"Vehicles nearby",
              {"Freeze vehicles nearby", "Explode vehicles nearby", "Launch vehicles nearby",
               "Doors of vehicles nearby"}},
             {"Bodyguards",
              {"Bodyguard", "Bodyguard weapon", "Bodyguard squad", "Recruit aimed person", "Bodyguards attack aimed", "Bring bodyguards",
               "Bodyguards hold position", "Dismiss bodyguards"}},
             {"Forcefield", {"Forcefield", "Forcefield strength", "Forcefield radius"}},
         }},
        {"Police",
         {
             {"Wanted",
              {"Max wanted level", "Wanted difficulty", "Six-star wanted level", "Clear wanted level",
               "Freeze wanted level", "Never busted", "Clear heat", "Clear identification"}},
             {"Behavior",
              {"Police ignore you", "Police attitude", "Gang attitude", "Military attitude",
               "No random police", "No police dispatched", "No witnesses"}},
         }},
        {"Camera and HUD",
         {
             {"Camera",
              {"First person", "First person in vehicles", "No camera shake", "Cinematic bars", "Clear screen effects", "Screen filter strength",
               "Drunk effect"}},
             {"Camera places",
              {"Free camera", "Free camera speed", "Go where the camera is", "Camera place", "Camera to the saved place",
               "Save the camera's place"}},
             {"Crosshair & monitors",
              {"Crosshair", "Crosshair color", "Crosshair size", "Performance monitor",
               "Player monitor"}},
         }},
    };
    return groups;
}
}  // namespace

namespace {
// What the Essentials page has, by key: the menu opens on it. As many rows as
// the Sidebar look shows without scrolling.
const std::vector<std::string> kEssentials{
    "Vehicles/Spawn vehicle", "Player/God mode",       "Player/Never wanted",      "Weapons/Infinite ammo",
    "Player/Super jump",      "World/Time",            "World/Weather",            "Player/Fix everything",
    "Vehicles/Repair",        "Weapons/Give all weapons", "Teleport/To waypoint"};

// The order of a section's rows (Menu::ArrangePage): what's used most at the
// top, the options before the pages, and the pages for a few players last.
// A name missing here, or one a game doesn't have, only moves that row.
const std::map<std::string, std::vector<std::string>>& PageOrders() {
    static const std::map<std::string, std::vector<std::string>> orders = {
        {"Player",
         {"*", "Movement", "Defenses", "Money", "Body and clothes", "Animations", "Items", "Training", "Criminal profile"}},
        {"Vehicles",
         {"Spawn vehicle", "Saved vehicles", "*", "Customize", "Performance", "Safety & assists", "Ownership", "Fuel & engine",
          "Parts", "Radio"}},
        {"Weapons",
         {"Give all weapons", "Weapon by name", "Loadout place", "Give loadout", "Save loadout", "Name this loadout", "*",
          "Drop current weapon", "Remove all weapons", "Ammo", "Damage", "Aiming"}},
        {"World",
         {"Time", "Weather", "Freeze time", "*", "Weather & sky", "Time & physics", "Traffic & population", "Police", "NPCs",
          "Sandbox", "One person", "Objects", "Scenes", "Challenges"}},
        {"Teleport", {"*", "Places", "Saved & custom"}},
        {"Spawner",
         {"Spawn with max performance", "Spawn inside", "Random vehicle", "Spawn by name", "Most spawned vehicles", ">", "Despawn previous",
          "*"}},
        // The groups' pages: what goes together, together.
        {"Player/Defenses",
         {"Invisible", "Bulletproof", "Fireproof", "Explosion-proof", "No fall or crash damage", "Melee-proof",
          "Fast health regeneration", "Keep vitals full", "Max health", "Unlimited special ability", "Back to where you fell",
          "Explosive melee", "Opacity", "Freeze yourself", "*"}},
        {"Player/Money", {"Add cash", "Add bank money", "Set cash", "Set bank money", "Lock cash", "Lock bank money"}},
        {"Vehicles/Fuel & engine", {"Refuel", "Stop dead", "Infinite fuel", "Keep engine running", "Engine"}},
        {"Weapons/Ammo",
         {"Infinite ammo", "No reload", "Explosive ammo", "Explosive ammo type", "Fire ammo", "Fire ammo type", "No spread",
          "No recoil", "*", "Full ammo", "Refill current weapon", "Remove all ammo"}},
        {"World/Traffic & population",
         {"No traffic", "No pedestrians", "Ghost town", "Traffic density", "Pedestrian density", "No trains", "No boats", "Riot mode",
          "Riot includes you", "Keep area clear", "*"}},
        {"Display", {"*", "Turn all visuals off", "Camera and HUD", "ESP"}},
        {"Tools", {"Save copies", "Rules", "Add-ons", "Pictures", "*"}},
        {"Settings",
         {"Language", "Open menu key", "Gamepad open", "Menu style", "Menu size", "Menu position", "*", "Keys", "Profiles", "Hologram",
          "Reset to defaults", "Join our Discord", "Star ViceX on GitHub", "About ViceX"}},
    };
    return orders;
}
}  // namespace

void Trainer::BuildOptionGroups(const std::vector<std::pair<std::string, int>>& pages) {
    std::map<std::string, brand::Rgba> colors;
    colors["Player"] = brand::kPlayer;
    colors["Vehicles"] = brand::kVehicles;
    colors["Weapons"] = brand::kWeapons;
    colors["World"] = brand::kWorld;
    colors["Teleport"] = brand::kTeleport;
    for (const GamePage& page : gamePages_) colors[page.name] = page.color;
    for (const auto& [pageName, groups] : MenuGroups()) {
        int parent = -1;
        for (const auto& [name, id] : pages) {
            if (name == pageName) parent = id;
        }
        if (parent < 0) continue;
        for (const OptionGroup& group : groups) {
            const int sub = menu_.AddPage(group.name, colors.count(pageName) ? colors[pageName] : brand::kAccent);
            menu_.SetKeyPrefix(sub, pageName);
            groupPages_[pageName + "/" + group.name] = sub;
            for (const char* label : group.labels) optionRoutes_[pageName + "/" + label] = sub;
            groupRows_.push_back({parent, pageName, group.name, sub});
        }
    }
}

int Trainer::GroupPage(const std::string& page, const std::string& group) const {
    const auto it = groupPages_.find(page + "/" + group);
    return it == groupPages_.end() ? -1 : it->second;
}

void Trainer::AddFeatureToggle(int page, const std::string& label, bool* value,
                               std::function<void(bool)> onChange) {
    menu_.AddToggle(page, label, value, [this, label, onChange](bool on) {
        if (onChange) onChange(on);
        Notify(OnOff(label, on));
    });
}

void Trainer::BuildMenu() {
    const int main = menu_.AddPage("Main menu", brand::kAccent);
    const int player = menu_.AddPage("Player", brand::kPlayer);
    const int vehicles = menu_.AddPage("Vehicles", brand::kVehicles);
    const int weapons = menu_.AddPage("Weapons", brand::kWeapons);
    const int world = menu_.AddPage("World", brand::kWorld);
    const int teleport = menu_.AddPage("Teleport", brand::kTeleport);
    const int display = menu_.AddPage("Display", brand::kDisplay);
    const int settings = menu_.AddPage("Settings", brand::kSettings);
    const int spawner = menu_.AddPage("Spawner", brand::kVehicles);
    const int search = menu_.AddPage("Search", brand::kAccent);
    menu_.EnableSearch(search);
    const int hologram = menu_.AddPage("Hologram", brand::kSettings);
    const int partner = menu_.AddPage("Partner", brand::kPartner);
    const int favorites = menu_.AddPage("Favorites", brand::kFavorites);
    const int recent = menu_.AddPage("Recent", brand::kRecent);
    menu_.EnableQuickAccess(favorites, recent);
    const int active = menu_.AddPage("On now", brand::kAccent);
    const int profiles = menu_.AddPage("Profiles", brand::kSettings);
    std::vector<std::pair<std::string, int>> gamePages;
    for (const auto& page : gamePages_) gamePages.emplace_back(page.name, menu_.AddPage(page.name, page.color));
    const int keys = menu_.AddPage("Keys", brand::kSettings);
    menu_.SetKeyPrefix(keys, "Settings");
    const int rules = menu_.AddPage("Rules", brand::kFavorites);
    const int addOns = menu_.AddPage("Add-ons", brand::kFavorites);
    const int essentials = menu_.AddPage("Essentials", brand::kAccent);
    menu_.EnableEssentials(essentials, kEssentials);

    // Quick access first: what most players look for, so the menu opens on
    // something useful from the first day, then what this player uses most.
    MenuItem& essentialsRow = menu_.AddSubmenu(main, "Essentials", essentials);
    essentialsRow.searchable = false;
    essentialsRow.lead = Icon::SectionEssentials;
    essentialsRow.group = "Quick access";
    MenuItem& favoritesRow = menu_.AddSubmenu(main, "Favorites", favorites);
    favoritesRow.searchable = false;
    favoritesRow.lead = Icon::SectionFavorites;
    favoritesRow.group = "Quick access";
    MenuItem& recentRow = menu_.AddSubmenu(main, "Recent", recent);
    recentRow.searchable = false;
    recentRow.lead = Icon::SectionRecent;
    recentRow.group = "Quick access";
    MenuItem& activeRow = menu_.AddSubmenu(main, "On now", active);
    activeRow.searchable = false;
    activeRow.lead = Icon::SectionActive;
    activeRow.group = "Quick access";
    menu_.AddAction(active, "Turn everything off", [this] {
        const int count = menu_.TurnAllOff();
        Notify(count == 0 ? "Nothing is on" : "Everything is off");
    });
    // The main menu's sections, under the headings the Sidebar look shows.
    const auto section = [&](const std::string& name, int page, Icon icon, const char* group) {
        MenuItem& row = menu_.AddSubmenu(main, name, page);
        row.lead = icon;
        row.group = group;
    };
    section("Player", player, Icon::SectionPlayer, "You");
    section("Vehicles", vehicles, Icon::SectionVehicles, "You");
    section("Weapons", weapons, Icon::SectionWeapons, "You");
    section("World", world, Icon::SectionWorld, "World");
    section("Teleport", teleport, Icon::SectionTeleport, "World");
    section("Partner", partner, Icon::SectionPartner, "World");
    // The game's own sections: under "World" unless they name their heading.
    for (std::size_t i = 0; i < gamePages_.size(); ++i) {
        if (!gamePages_[i].parent.empty()) continue;
        const std::string group = gamePages_[i].group.empty() ? "World" : gamePages_[i].group;
        section(gamePages_[i].name, gamePages[i].second, gamePages_[i].icon, group.c_str());
    }
    section("Display", display, Icon::SectionDisplay, "ViceX");
    section("Settings", settings, Icon::SectionSettings, "ViceX");
    MenuItem& searchRow = menu_.AddAction(main, "Search", [this] { RunSearch(); });
    searchRow.group = "ViceX";
    searchRow.icon = Icon::Search;  // on the right in the hologram style, before the name in Obsidian
    searchRow.lead = Icon::Search;
    searchRow.searchable = false;

    std::vector<std::pair<std::string, int>> optionPages{{"Player", player},   {"Vehicles", vehicles},
                                                         {"Spawner", spawner}, {"Weapons", weapons},
                                                         {"World", world},     {"Teleport", teleport},
                                                         {"Partner", partner}, {"Display", display},
                                                         {"Settings", settings}};
    optionPages.insert(optionPages.end(), gamePages.begin(), gamePages.end());
    BuildOptionGroups(optionPages);
    for (std::size_t i = 0; i < gamePages_.size(); ++i) {
        if (gamePages_[i].parent.empty()) continue;
        for (const auto& [name, id] : optionPages) {
            if (name == gamePages_[i].parent) {
                menu_.AddSubmenu(id, gamePages_[i].name, gamePages[i].second);
                break;
            }
        }
    }

    BuildPlayer(player);
    BuildVehicles(vehicles, spawner);
    BuildWeapons(weapons);
    BuildWorld(world);
    BuildTeleport(teleport);
    BuildPartner(partner);
    BuildDisplay(display);
    BuildSettings(settings, hologram, profiles);
    menu_.AddSubmenu(settings, "Keys", keys);
    BuildKeys(keys);
    // On Tools when the game has that page.
    int tools = settings;
    for (const auto& [name, id] : gamePages) {
        if (name == "Tools") tools = id;
    }
    const auto addExtras = [&] {
        menu_.AddSubmenu(tools, "Rules", rules);
        menu_.AddSubmenu(tools, "Add-ons", addOns);
    };
    if (tools == settings) addExtras();
    // Only when they're selected: no browser opens over the game.
    menu_.AddAction(settings, "Join our Discord", [this] {
        Notify(game_.CopyText(kDiscord) ? "The invite link is on the clipboard: open it in your browser"
                                        : std::string("Join us at ") + kDiscord);
    });
    menu_.AddAction(settings, "Star ViceX on GitHub", [this] {
        Notify(game_.CopyText(kRepository) ? "Thank you! The link is on the clipboard: open it and press Star"
                                           : std::string("Thank you! It's at ") + kRepository);
    });
    menu_.AddAction(settings, "About ViceX", [this] {
        Notify(std::string(kName) + " " + kVersion + ". Credits: WorldSmith (research and development) and Cavs");
    });
    BuildRules(rules);
    BuildAddOns(addOns);
    BuildHologram(hologram);
    BuildProfiles(profiles);
    BuildGameOptions(optionPages);
    if (tools != settings) addExtras();
    // The groups' rows go last on each page: the quick actions first, then
    // the submenus (keys and Supports() are untouched — see Menu::Page).
    // Their own keys: a group can share its name with an option inside it
    // ("NPCs/Forcefield"), and favorites, help and search find items by key.
    for (const GroupRow& row : groupRows_) {
        MenuItem& item = menu_.AddSubmenu(row.parent, row.name, row.sub);
        item.key = row.page + "/" + row.name + " (group)";
        item.help = "Select to open";
    }
    for (const auto& [name, id] : optionPages) {
        if (const auto order = PageOrders().find(name); order != PageOrders().end()) menu_.ArrangePage(id, order->second);
    }
    for (const auto& [name, id] : groupPages_) {
        if (const auto order = PageOrders().find(name); order != PageOrders().end()) menu_.ArrangePage(id, order->second);
    }
    AddHelp();
    // What this game can't do, noted with why before it leaves the menu
    // (REQ-UX-002: "where is X?" gets an answer in the menu itself).
    std::vector<std::pair<std::string, std::string>> unavailable;  // label, why
    std::set<std::string> seen;
    for (int p = 0; p < menu_.PageCount(); ++p) {
        if (menu_.IsDynamicPage(p)) continue;
        for (const MenuItem& item : menu_.GetPage(p).items) {
            if (item.type == ItemType::Submenu || !item.searchable || game_.Supports(item.key)) continue;
            if (!seen.insert(item.key).second) continue;
            unavailable.emplace_back(item.label, game_.WhyNot(item.key));
        }
    }
    // Last, so every option already has its key and help line.
    menu_.RemoveUnsupported([this](const std::string& key) { return game_.Supports(key); });
    // Not what only sets how ViceX looks or how another option works.
    menu_.EnableActivePage(active, [](const std::string& key) {
        for (const char* page : {"Settings/", "Display/", "Hologram/", "Profiles/", "Tools/", "Save copies/", "Rules/", "Add-ons/"}) {
            if (key.rfind(page, 0) == 0) return true;
        }
        return key == "Spawner/Spawn inside" || key == "Vehicles/Spawn inside";
    });
    ReadAddOns();
    ShowRule();
    if (!unavailable.empty()) {
        const int page = menu_.AddPage("Not available here", brand::kSettings);
        MenuItem& row = menu_.AddSubmenu(settings, "Not available here", page);
        row.help = "Options this game build or host doesn't have, and why";
        for (const auto& [label, why] : unavailable) {
            MenuItem& item = menu_.AddAction(page, label, [this, why = why] { Notify(why); });
            item.help = why;
            item.searchable = false;  // not a favorite, not a search result: it does nothing
        }
    }
}

void Trainer::RunSearch() {
    std::string query;
    game_.PrepareSearch();  // its lists are read while the player types
    if (!game_.RequestText("Search ViceX", query)) return;
    // The game's own lists (places, items, clothes...), each a row to select.
    std::vector<MenuItem> more;
    const auto has = Menu::Matcher(query);
    for (const IGame::Found& thing : game_.FindInLists([&has](const std::string& name) { return has(name); }, kMostFound)) {
        MenuItem row;
        row.label = thing.label;
        row.help = thing.help;
        row.onSelect = [this, thing] {
            if (!InGameOrSay()) return;
            const std::string notice = game_.UseFound(thing);
            if (!notice.empty()) Notify(notice);
        };
        more.push_back(std::move(row));
    }
    const int found = menu_.ShowSearchResults(query, nowMs_, std::move(more));
    if (found == 0) {
        Notify("No matches for \"" + query + "\"");
    } else {
        Notify(std::to_string(found) + (found == 1 ? " match" : " matches"));
    }
}

void Trainer::BuildPlayer(int page) {
    const int movement = GroupPage("Player", "Movement");
    const int defenses = GroupPage("Player", "Defenses");
    const int money = GroupPage("Player", "Money");
    const int mv = movement >= 0 ? movement : page;
    const int df = defenses >= 0 ? defenses : page;
    const int mn = money >= 0 ? money : page;
    AddFeatureToggle(page, "God mode", &godMode_, [this](bool on) {
        if (!on) game_.SetPlayerInvincible(false);
    });
    AddFeatureToggle(page, "Never wanted", &neverWanted_);
    menu_.AddChoice(page, "Wanted level", {"0", "1", "2", "3", "4", "5"}, &wantedChoice_,
                    [this](int level) { game_.SetWantedLevel(level); });
    menu_.AddAction(page, "Heal and armor", [this] {
        if (!InGameOrSay()) return;
        game_.HealPlayer();
        Notify("Health and armor restored");
    });
    menu_.AddAction(page, "Clean up", [this] {
        if (!InGameOrSay()) return;
        game_.CleanPlayer();
        Notify("Blood, dirt and water cleaned off");
    });
    // One thing for a key of its own (K on it): whatever went wrong, at once.
    menu_.AddAction(page, "Fix everything", [this] {
        if (!InGameOrSay()) return;
        game_.HealPlayer();
        const bool wanted = game_.WantedLevel() > 0;
        if (wanted) game_.ClearWantedLevel();
        const bool upright = game_.FlipVehicle();
        const bool vehicle = game_.RepairVehicle() || upright;
        Notify(vehicle ? (wanted ? "You, your vehicle and your stars: all fixed" : "You and your vehicle are fixed")
                       : (wanted ? "Healed, and your stars are gone" : "Health and armor restored"));
    });
    AddFeatureToggle(mv, "Never ragdoll", &neverRagdoll_, [this](bool on) {
        if (!on) game_.SetNeverRagdoll(false);
    });
    AddFeatureToggle(mv, "Unlimited stamina", &unlimitedStamina_);
    AddFeatureToggle(mv, "Super jump", &superJump_);
    AddFeatureToggle(mv, "Fast run", &fastRun_, [this](bool on) {
        if (!on) game_.SetFastRun(false);
    });
    AddFeatureToggle(mv, "Fast swim", &fastSwim_, [this](bool on) {
        if (!on) game_.SetFastSwim(false);
    });
    AddFeatureToggle(mv, "Unlimited breath", &unlimitedBreath_, [this](bool on) {
        if (!on) game_.SetUnlimitedBreath(false);
    });
    AddFeatureToggle(mv, "Fly mode", &flying_, [this](bool on) {
        if (!on) game_.StopFlying();
    });
    AddFeatureToggle(df, "Invisible", &invisible_, [this](bool on) {
        if (!on) game_.SetInvisible(false);
    });
    AddFeatureToggle(df, "Explosive melee", &explosiveMelee_);
    // The game holds cash in hand to $20,000 a character: more goes to the bank.
    menu_.AddChoice(mn, "Add cash", {"$1,000", "$5,000", "$10,000", "$20,000"}, &cashIndex_, {}, [this] {
        if (!InGameOrSay()) return;
        static constexpr int kAmounts[] = {1000, 5000, 10000, 20000};
        static const char* kLabels[] = {"$1,000", "$5,000", "$10,000", "$20,000"};
        const int i = Clamp(cashIndex_, 4);
        Notify(game_.AddCash(kAmounts[i]) ? std::string("Added ") + kLabels[i]
                                          : "This character has no story wallet");
    });
    menu_.AddChoice(mn, "Add bank money", {"$10,000", "$100,000", "$1,000,000"}, &bankIndex_, {}, [this] {
        static constexpr int kAmounts[] = {10000, 100000, 1000000};
        static const char* kLabels[] = {"$10,000", "$100,000", "$1,000,000"};
        const int i = Clamp(bankIndex_, 3);
        Notify(game_.AddBankMoney(kAmounts[i]) ? std::string("Added ") + kLabels[i] + " to the bank"
                                               : "The bank account wasn't found");
    });
}

void Trainer::BuildPartner(int page) {
    std::vector<std::string> looks;
    for (const auto& look : partnerLooks_) looks.push_back(look.label);
    menu_.AddChoice(page, "Call partner", looks, &partnerLookIndex_, {}, [this] {
        if (partnerLooks_.empty()) return;
        const Choice& look = At(partnerLooks_, Clamp(partnerLookIndex_, partnerLooks_.size()));
        if (!game_.SpawnPartner(look.id)) {
            Notify("Couldn't call a partner here");
            return;
        }
        if (partnerInvincible_) game_.SetPartnerInvincible(true);
        Notify("Partner on your side: " + look.label);
    });
    AddFeatureToggle(page, "Partner invincible", &partnerInvincible_, [this](bool on) {
        if (!on && game_.HasPartner()) game_.SetPartnerInvincible(false);
    });
    menu_.AddAction(page, "Dismiss partner", [this] {
        if (!InGameOrSay()) return;
        if (!game_.HasPartner()) {
            Notify("You don't have a partner right now");
            return;
        }
        game_.DismissPartner();
        Notify("Partner dismissed");
    });
}

void Trainer::BuildVehicles(int page, int spawner) {
    const int perf = GroupPage("Vehicles", "Performance");
    const int custom = GroupPage("Vehicles", "Customize");
    const int safety = GroupPage("Vehicles", "Safety & assists");
    const int own = GroupPage("Vehicles", "Ownership");
    const int pf = perf >= 0 ? perf : page;
    const int cu = custom >= 0 ? custom : page;
    const int sf = safety >= 0 ? safety : page;
    const int ow = own >= 0 ? own : page;
    menu_.AddSubmenu(page, "Spawn vehicle", spawner);
    menu_.AddAction(page, "Repair", [this] {
        if (!InGameOrSay()) return;
        Notify(game_.RepairVehicle() ? "Vehicle repaired" : kNotInVehicle);
    });
    menu_.AddAction(page, "Flip upright", [this] {
        if (!InGameOrSay()) return;
        Notify(game_.FlipVehicle() ? "Vehicle flipped upright" : kNotInVehicle);
    });
    menu_.AddAction(page, "Wash", [this] {
        if (!InGameOrSay()) return;
        Notify(game_.CleanVehicle() ? "Vehicle washed" : kNotInVehicle);
    });
    menu_.AddAction(ow, "Delete vehicle", [this] {
        if (!InGameOrSay()) return;
        Notify(game_.DeleteVehicle() ? "Vehicle deleted" : kNotInVehicle);
    });
    AddFeatureToggle(sf, "Invincible vehicle", &vehicleInvincible_, [this](bool on) {
        if (!on) game_.SetVehicleInvincible(false);
    });
    AddFeatureToggle(sf, "Bulletproof tires", &bulletproofTires_, [this](bool on) {
        if (!on) game_.SetBulletproofTires(false);
    });
    AddFeatureToggle(sf, "Seatbelt", &seatbelt_, [this](bool on) {
        if (!on) game_.SetSeatbelt(false);
    });
    AddFeatureToggle(sf, "Stay on bike", &stayOnBike_, [this](bool on) {
        if (!on) game_.SetStayOnBike(false);
    });
    AddFeatureToggle(pf, "Drift mode", &driftMode_, [this](bool on) {
        if (!on) game_.SetDriftMode(false);
    });
    AddFeatureToggle(pf, "Horn boost", &hornBoost_);
    menu_.AddAction(pf, "Max performance", [this] {
        if (!InGameOrSay()) return;
        Notify(game_.UpgradeVehicle() ? "Performance upgrades installed" : kNotInVehicle);
    });
    menu_.AddAction(pf, "Speed boost", [this] {
        if (!InGameOrSay()) return;
        if (!game_.BoostVehicle()) Notify(kNotInVehicle);
    });
    // Left and right apply right away; Select applies the current option.
    auto paint = [this] {
        const NamedColor& color = At(kPaints, paintIndex_);
        Notify(game_.PaintVehicle(color.color) ? std::string("Painted ") + color.name : kNotInVehicle);
    };
    menu_.AddChoice(cu, "Paint", Names(kPaints), &paintIndex_, [paint](int) { paint(); }, paint);

    auto neon = [this] {
        const NamedColor& color = At(kNeons, neonIndex_);
        const bool on = neonIndex_ != 0;
        Notify(game_.SetNeon(on, color.color) ? (on ? std::string(color.name) + " neon on" : "Neon off")
                                              : kNotInVehicle);
    };
    menu_.AddChoice(cu, "Neon lights", Names(kNeons), &neonIndex_, [neon](int) { neon(); }, neon);

    auto plate = [this] {
        const std::string& text = At(kPlates, plateIndex_);
        Notify(game_.SetPlate(text) ? "Plate set to " + text : kNotInVehicle);
    };
    menu_.AddChoice(cu, "License plate", kPlates, &plateIndex_, [plate](int) { plate(); }, plate);

    AddFeatureToggle(cu, "Rainbow paint", &rainbowPaint_);

    // Spawner: the two settings, then a row per kind of vehicle. A kind
    // named "Cars/Sedans" is a Sedans row on the Cars page; a kind without
    // "/" (Boats, Trains) lists its models straight away.
    AddFeatureToggle(spawner, "Spawn with max performance", &spawnUpgraded_);
    AddFeatureToggle(spawner, "Spawn inside", &spawnInside_, [this](bool on) { game_.SetSpawnInside(on); });
    menu_.AddAction(spawner, "Random vehicle", [this] {
        if (!InGameOrSay()) return;
        std::size_t count = 0;
        for (const VehicleCategory& category : catalog_) count += category.models.size();
        if (count == 0) return;
        static std::mt19937 random(std::random_device{}());
        std::size_t pick = random() % count;
        for (const VehicleCategory& category : catalog_) {
            if (pick < category.models.size()) return SpawnModel(category.models[pick]);
            pick -= category.models.size();
        }
    });
    const auto models = [](std::size_t count) {
        return std::to_string(count) + (count == 1 ? " model" : " models");
    };
    const auto topOf = [](const std::string& name) { return name.substr(0, name.find('/')); };
    std::vector<std::pair<std::string, int>> tops;  // top-level kind, its page
    for (const VehicleCategory& category : catalog_) {
        if (category.models.empty()) continue;
        const auto slash = category.name.find('/');
        if (slash == std::string::npos) {
            AddModelPages(spawner, category.name, category.models).help = models(category.models.size());
            continue;
        }
        const std::string top = topOf(category.name);
        std::size_t t = 0;
        while (t < tops.size() && tops[t].first != top) ++t;
        if (t == tops.size()) {
            std::size_t count = 0;
            for (const VehicleCategory& other : catalog_) {
                if (other.name.find('/') != std::string::npos && topOf(other.name) == top) count += other.models.size();
            }
            tops.emplace_back(top, menu_.AddPage(top, brand::kVehicles));
            menu_.AddSubmenu(spawner, top, tops[t].second).help = models(count);
        }
        AddModelPages(tops[t].second, category.name.substr(slash + 1), category.models).help =
            models(category.models.size());
    }
}

// A row on `parent` leading to a page of models; with more than
// kModelsPerPage, that page has rows of them by name instead. Returns the
// row, valid until the next one is added to `parent`.
MenuItem& Trainer::AddModelPages(int parent, const std::string& name, const std::vector<Choice>& models) {
    const int kind = menu_.AddPage(name, brand::kVehicles);
    MenuItem& row = menu_.AddSubmenu(parent, name, kind);
    if (models.size() <= kModelsPerPage) {
        AddSpawnRows(kind, models, 0, models.size());
        return row;
    }
    const auto initial = [](const std::string& label) {
        return label.empty() ? std::string("?") : std::string(1, static_cast<char>(std::toupper(static_cast<unsigned char>(label[0]))));
    };
    for (std::size_t first = 0; first < models.size(); first += kModelsPerPage) {
        const std::size_t last = std::min(first + kModelsPerPage, models.size());
        const std::string range = initial(models[first].label) + " to " + initial(models[last - 1].label);
        const int part = menu_.AddPage(name + " " + range, brand::kVehicles);
        menu_.AddSubmenu(kind, range, part).help = std::to_string(last - first) + " models";
        AddSpawnRows(part, models, first, last);
    }
    return row;
}

void Trainer::SpawnModel(const Choice& model) {
    if (!game_.SpawnVehicle(model.id)) {
        Notify("Couldn't spawn " + model.label);
        return;
    }
    if (spawnUpgraded_) game_.UpgradeVehicle();
    Notify(model.label + " spawned");
}

void Trainer::AddSpawnRows(int page, const std::vector<Choice>& models, std::size_t first, std::size_t last) {
    for (std::size_t m = first; m < last; ++m) {
        const Choice model = models[m];
        MenuItem& row = menu_.AddAction(page, model.label, [this, model] {
            if (InGameOrSay()) SpawnModel(model);
        });
        row.help = "Spawns it in front of you (with Spawn inside, you in the driver's seat)";
        row.picture = "vehicle-" + model.id;
    }
}

void Trainer::BuildWeapons(int page) {
    const int ammo = GroupPage("Weapons", "Ammo");
    const int damage = GroupPage("Weapons", "Damage");
    const int am = ammo >= 0 ? ammo : page;
    const int dg = damage >= 0 ? damage : page;
    menu_.AddAction(page, "Give all weapons", [this] {
        if (!InGameOrSay()) return;
        game_.GiveAllWeapons();
        Notify("All weapons added");
    });
    menu_.AddAction(page, "Remove all weapons", [this] {
        if (!InGameOrSay()) return;
        game_.RemoveAllWeapons();
        Notify("All weapons removed");
    });
    AddFeatureToggle(am, "Infinite ammo", &infiniteAmmo_, [this](bool on) {
        if (!on) game_.SetInfiniteAmmo(false);
    });
    AddFeatureToggle(am, "Explosive ammo", &explosiveAmmo_);
    AddFeatureToggle(am, "Fire ammo", &fireAmmo_);
    AddFeatureToggle(dg, "One-hit kill", &oneHitKill_, [this](bool on) {
        if (!on) game_.SetOneHitKill(false);
    });
    AddFeatureToggle(dg, "Teleport gun", &teleportGun_);
}

void Trainer::BuildWorld(int page) {
    const int sky = GroupPage("World", "Weather & sky");
    const int traffic = GroupPage("World", "Traffic & population");
    const int physics = GroupPage("World", "Time & physics");
    const int sk = sky >= 0 ? sky : page;
    const int tr = traffic >= 0 ? traffic : page;
    const int ph = physics >= 0 ? physics : page;
    menu_.AddChoice(page, "Time", Hours(), &hour_, [this](int hour) { game_.SetTime(hour, 0); });
    menu_.AddChoice(page, "Weather", Labels(weather_), &weatherIndex_, [this](int i) {
        if (i >= 0 && i < static_cast<int>(weather_.size())) game_.SetWeather(At(weather_, i).id);
    });
    AddFeatureToggle(page, "Freeze time", &freezeTime_, [this](bool on) { game_.FreezeTime(on); });
    menu_.AddChoice(page, "Spawn animal", Labels(animals_), &animalIndex_, {}, [this] {
        if (animals_.empty()) return;
        const Choice& animal = At(animals_, Clamp(animalIndex_, animals_.size()));
        Notify(game_.SpawnAnimal(animal.id) ? animal.label + " spawned" : "Couldn't spawn " + animal.label);
    });

    std::vector<std::string> speeds;
    for (const auto& speed : kTimeScales) speeds.emplace_back(speed.name);
    menu_.AddChoice(ph, "Game speed", speeds, &timeScaleIndex_, [this](int i) {
        const TimeScale& speed = At(kTimeScales, i);
        game_.SetTimeScale(speed.scale);
        Notify(std::string("Game speed: ") + speed.name);
    });
    AddFeatureToggle(ph, "Slow while the menu is open", &slowMenu_);
    menu_.AddChoice(ph, "Gravity", kGravityNames, &gravityIndex_, [this](int i) {
        game_.SetGravity(i);
        Notify("Gravity: " + At(kGravityNames, i));
    });
    AddFeatureToggle(sk, "Blackout", &blackout_, [this](bool on) {
        if (!on) game_.SetBlackout(false);
    });
    AddFeatureToggle(tr, "No traffic", &noTraffic_);
    AddFeatureToggle(tr, "No pedestrians", &noPedestrians_);
    AddFeatureToggle(tr, "Riot mode", &riotMode_, [this](bool on) {
        if (!on) game_.SetRiotMode(false);
    });
    menu_.AddAction(tr, "Clear area", [this] {
        if (!InGameOrSay()) return;
        game_.ClearArea();
        Notify("Cleared people and cars around you");
    });
    menu_.AddChoice(sk, "Atmosphere", Labels(scenes_), &sceneIndex_, {}, [this] {
        if (scenes_.empty()) return;
        const Choice& scene = At(scenes_, Clamp(sceneIndex_, scenes_.size()));
        game_.ApplyWeatherScene(scene.id);
        Notify("Atmosphere: " + scene.label);
    });
}

void Trainer::BuildTeleport(int page) {
    const int saved = GroupPage("Teleport", "Saved & custom");
    const int sv = saved >= 0 ? saved : page;
    menu_.AddAction(page, "To waypoint", [this] {
        if (!InGameOrSay()) return;
        Notify(game_.TeleportToWaypoint() ? "Teleported to waypoint" : "Set a waypoint on the map first");
    });

    std::vector<std::string> places;
    for (const auto& place : landmarks_) places.push_back(place.label);
    menu_.AddChoice(page, "Landmarks", places, &landmarkIndex_, {}, [this] {
        if (!InGameOrSay()) return;
        if (landmarks_.empty()) return;
        const Place& place = At(landmarks_, landmarkIndex_);
        Notify(game_.TeleportTo(place.position) ? "Teleported to " + place.label : "Couldn't teleport");
    });
    menu_.AddAction(page, "Forward", [this] {
        if (!InGameOrSay()) return;
        if (!game_.TeleportForward(kTeleportForwardMeters)) Notify("Couldn't teleport");
    });
    menu_.AddChoice(sv, "Save location", LocationChoices(), &saveSlot_, {}, [this] {
        Vec3 position;
        if (!game_.PlayerPosition(position)) {
            Notify("Couldn't read your position");
            return;
        }
        locations_[static_cast<std::size_t>(saveSlot_)] = position;
        Notify("Location saved to slot " + std::to_string(saveSlot_ + 1));
    });
    menu_.AddChoice(sv, "Go to location", LocationChoices(), &loadSlot_, {}, [this] {
        if (!InGameOrSay()) return;
        const auto& location = locations_[static_cast<std::size_t>(loadSlot_)];
        const std::string slot = "slot " + std::to_string(loadSlot_ + 1);
        if (!location) {
            Notify("Nothing saved in " + slot + " yet");
            return;
        }
        Notify(game_.TeleportTo(*location) ? "Teleported to " + slot : "Couldn't teleport");
    });
    menu_.AddChoice(sv, "Name location", LocationChoices(), &nameSlot_, {}, [this] {
        const auto slot = static_cast<std::size_t>(nameSlot_);
        const std::string number = std::to_string(nameSlot_ + 1);
        if (!locations_[slot]) {
            Notify("Nothing saved in slot " + number + " yet");
            return;
        }
        std::string text = locationNames_[slot];
        if (!game_.RequestText("Location name", text)) return;
        locationNames_[slot] = CleanName(text);
        RefreshLocationChoices();
        Notify("Slot " + number + (locationNames_[slot].empty() ? " has no name now" : " is now " + locationNames_[slot]));
    });
    menu_.AddAction(page, "Last vehicle", [this] {
        if (!InGameOrSay()) return;
        Notify(game_.EnterLastVehicle() ? "Back in your last vehicle" : "No vehicle to go back to");
    });
}

void Trainer::BuildGameOptions(const std::vector<std::pair<std::string, int>>& pages) {
    for (std::size_t i = 0; i < gameOptions_.size(); ++i) {
        const GameOption& option = gameOptions_[i];
        int page = -1;
        // Options grouped into a sub-page keep their "Page/Label" key: the
        // sub-page's key prefix makes item.key the same as before.
        const auto routed = optionRoutes_.find(option.page + "/" + option.label);
        if (routed != optionRoutes_.end()) {
            page = routed->second;
        } else {
            for (const auto& [name, id] : pages) {
                if (name == option.page) page = id;
            }
        }
        if (page < 0) continue;
        const std::string key = option.page + "/" + option.label;
        switch (option.kind) {
            case GameOption::Kind::Toggle:
                AddFeatureToggle(page, option.label, &gameToggles_[i], [this, key](bool on) {
                    if (!on) game_.SetGameOption(key, false);
                });
                break;
            case GameOption::Kind::Action:
                menu_.AddAction(page, option.label, [this, key] {
                    if (!InGameOrSay()) return;
                    const std::string notice = game_.UseGameOption(key, 0);
                    if (!notice.empty()) Notify(notice);
                });
                break;
            case GameOption::Kind::Choice: {
                int* pick = &gamePicks_[i];
                std::function<void(int)> onChange;
                if (option.live) onChange = [this, key](int value) { game_.UseGameOption(key, value); };
                menu_.AddChoice(page, option.label, option.choices, pick, onChange, [this, key, pick, live = option.live] {
                    // A live choice only sets what its row already shows; the others act when selected.
                    if (!live && !InGameOrSay()) return;
                    const std::string notice = game_.UseGameOption(key, *pick);
                    if (!notice.empty()) Notify(notice);
                });
                break;
            }
        }
        if (!option.help.empty()) menu_.SetHelp(key, option.help);
        if (!option.picture.empty()) menu_.SetPicture(key, option.picture);
    }
}

void Trainer::BuildDisplay(int page) {
    AddFeatureToggle(page, "Speedometer", &overlays_.speedometer);
    menu_.AddChoice(page, "Speed units", {"km/h", "mph"}, &speedUnitsIndex_);
    AddFeatureToggle(page, "Coordinates", &overlays_.coordinates);
    AddFeatureToggle(page, "FPS counter", &overlays_.fps);
    AddFeatureToggle(page, "Hide game HUD", &hideHud_);
    AddFeatureToggle(page, "Help line", &showHelp_);
    AddFeatureToggle(page, "Prompts", &promptsOn_);
    // Kerosene's Turn All Visuals Off: every extra ViceX draws over the game, at
    // once (the menu, the help line and the game's own HUD stay as they are).
    menu_.AddAction(page, "Turn all visuals off", [this] {
        overlays_.speedometer = overlays_.coordinates = overlays_.fps = false;
        static const std::set<std::string> kDrawn{"Camera and HUD/Player monitor", "Camera and HUD/Performance monitor",
                                                   "Vehicles/Drag timer", "Vehicles/Jump meter",
                                                   "Camera and HUD/Cinematic bars", "Display/Waypoint marker"};
        for (std::size_t i = 0; i < gameOptions_.size(); ++i) {
            const GameOption& option = gameOptions_[i];
            const std::string key = option.page + "/" + option.label;
            if (option.kind == GameOption::Kind::Toggle && (option.page == "ESP" || kDrawn.count(key) != 0)) {
                gameToggles_[i] = false;
            } else if (option.kind == GameOption::Kind::Choice && key == "Camera and HUD/Crosshair" && gamePicks_[i] != 0) {
                gamePicks_[i] = 0;
                game_.UseGameOption(key, 0);
            }
        }
        Notify("Every on-screen extra is off");
    });
}

void Trainer::BuildSettings(int page, int hologram, int profiles) {
    menu_.AddChoice(page, "Language", lang::Names(), &languageIndex_, [this](int i) {
        lang::Set(game_.MenuLanguage(i));
        Notify("Menu language: " + lang::Names()[static_cast<std::size_t>(lang::Current())]);
    });
    menu_.AddChoice(page, "Accent colors", {"Reactive", "Fixed"}, &accentModeIndex_,
                    [this](int) { ApplyAccent(); });
    menu_.AddChoice(page, "Fixed color", Names(kAccentColors), &fixedColorIndex_,
                    [this](int) { ApplyAccent(); });
    menu_.AddToggle(page, "Chase colors when wanted", &chaseWhenWanted_);
    menu_.AddChoice(page, "Menu position", {"Left", "Right"}, &menuSideIndex_);
    menu_.AddChoice(page, "Menu size", kMenuSizeNames, &menuSizeIndex_);
    menu_.AddChoice(page, "Menu style", {"Obsidian", "Hologram", "Aurora", "Sidebar"}, &menuStyleIndex_);
    menu_.AddToggle(page, "Animated logo", &animatedLogo_);
    menu_.AddToggle(page, "Reduce motion", &reduceMotion_);
    if (game_.HasUiSounds()) menu_.AddToggle(page, "Menu sounds", &menuSounds_);
    menu_.AddChoice(page, "Welcome screen", {"Every start", "New versions", "Off"}, &welcomeIndex_);
    menu_.AddChoice(page, "Open menu key", kOpenKeys, &openKeyIndex_,
                    [this](int) { Notify("The menu now opens with " + OpenKeyName()); });
    menu_.AddChoice(page, "Gamepad open", kPadOpenNames, &padOpenIndex_, [this](int) {
        Notify(PadOpenCombo() == PadOpen::Off ? std::string("The gamepad no longer opens the menu")
                                              : "On a gamepad the menu now opens with " + At(kPadOpenNames, Clamp(padOpenIndex_, kPadOpenNames.size())));
    });
    menu_.AddChoice(page, "Favorite shortcuts", kFavoriteKeyNames, &favoriteKeysIndex_, [this](int) {
        Notify(FavoriteShortcuts() == FavoriteKeys::Off
                   ? std::string("Favorite shortcuts off")
                   : "Favorites 1 to 9 now run with " + At(kFavoriteKeyNames, Clamp(favoriteKeysIndex_, kFavoriteKeyNames.size())));
    });
    menu_.AddChoice(page, "Shortcut keys", {"None yet"}, &shortcutPick_, {}, [this] {
        if (shortcuts_.empty()) return Notify("Press K on any option to give it a key");
        const std::size_t at = Clamp(shortcutPick_, shortcuts_.size());
        Notify(shortcuts_[at].key + ": " + lang::Tr("no longer used"));
        shortcuts_.erase(shortcuts_.begin() + static_cast<std::ptrdiff_t>(at));
        RefreshShortcuts();
    });
    menu_.AddSubmenu(page, "Hologram", hologram);
    menu_.AddSubmenu(page, "Profiles", profiles);
    menu_.AddAction(page, "Reset to defaults", [this] {
        TurnEverythingOff();
        Notify("Options reset. Locations, profiles and favorites kept");
    });
}

// Every change shows on the menu right away, so the player sees what they pick.
void Trainer::BuildHologram(int page) {
    menu_.AddChoice(page, "Glass", NamesOf(kGlassLevels), &holoGlassIndex_);
    menu_.AddChoice(page, "Tint", NamesOf(kHoloTints), &holoTintIndex_);
    menu_.AddChoice(page, "Glow", NamesOf(kGlowLevels), &holoGlowIndex_);
    AddFeatureToggle(page, "Scanlines", &holoScanlines_);
    AddFeatureToggle(page, "Light sweep", &holoSweep_);
    AddFeatureToggle(page, "Color split", &holoColorSplit_);
    AddFeatureToggle(page, "Materialize flicker", &holoFlicker_);
    AddFeatureToggle(page, "Corner marks", &holoBrackets_);
    menu_.AddAction(page, "Restore hologram defaults", [this] {
        RestoreHoloDefaults();
        Notify("Hologram style restored");
    });
}

std::vector<std::string> Trainer::LocationChoices() const {
    std::vector<std::string> choices = Slots();
    for (std::size_t i = 0; i < choices.size(); ++i) {
        if (!locationNames_[i].empty()) choices[i] += ": " + locationNames_[i];
    }
    return choices;
}

void Trainer::RefreshLocationChoices() {
    for (const char* key : {"Teleport/Save location", "Teleport/Go to location", "Teleport/Name location"}) {
        menu_.SetChoices(key, LocationChoices());
    }
}

std::vector<std::string> Trainer::ProfileChoices() const {
    std::vector<std::string> choices = ProfileSlots();
    for (int i = 0; i < kProfileSlots; ++i) {
        const std::string& name = profileNames_[static_cast<std::size_t>(i)];
        if (!name.empty()) choices[static_cast<std::size_t>(i)] += ": " + name;
    }
    return choices;
}

void Trainer::RefreshProfileChoices() {
    for (const char* key : {"Profiles/Save to", "Profiles/Load", "Profiles/Clear", "Profiles/Rename", "Profiles/Export",
                            "Profiles/Import"}) {
        menu_.SetChoices(key, ProfileChoices());
    }
}


void Trainer::RenameProfile(int slot) {
    std::string& name = profileNames_[static_cast<std::size_t>(slot)];
    std::string text = name;
    if (!game_.RequestText("Profile name", text)) return;
    name = CleanName(text);
    RefreshProfileChoices();
    Notify("Profile " + std::to_string(slot + 1) + (name.empty() ? " has no name now" : " is now " + name));
}

void Trainer::ExportProfile(int slot) {
    const auto& profile = profiles_[static_cast<std::size_t>(slot)];
    const std::string number = std::to_string(slot + 1);
    if (!profile) {
        Notify("Profile " + number + " is empty");
        return;
    }
    Settings file = *profile;
    file.SetString("profile.name", profileNames_[static_cast<std::size_t>(slot)]);
    Notify(game_.WriteProfileFile(ProfileFile(slot), file.Serialize())
               ? "Saved vicex\\profiles\\profile-" + number + ".ini"
               : "Couldn't save vicex\\profiles\\profile-" + number + ".ini");
}

void Trainer::ImportProfile(int slot) {
    const std::string number = std::to_string(slot + 1);
    std::string text;
    if (!game_.ReadProfileFile(ProfileFile(slot), text)) {
        Notify("Put profile-" + number + ".ini in vicex\\profiles first");
        return;
    }
    const Settings file = Settings::Parse(text);
    // Only ViceX's own options, never the open key or gamepad combo.
    Settings profile;
    bool any = false;
    auto copy = [&](const std::string& key) {
        if (IsDeviceSetting(key) || !file.Has(key)) return;
        profile.SetString(key, file.GetString(key, ""));
        any = true;
    };
    for (const auto& setting : boolSettings_) copy(setting.key);
    for (const auto& setting : intSettings_) copy(setting.key);
    copy(kLanguageCodeSetting);
    if (!any) {
        Notify("vicex\\profiles\\profile-" + number + ".ini has no ViceX options");
        return;
    }
    profiles_[static_cast<std::size_t>(slot)] = profile;
    profileNames_[static_cast<std::size_t>(slot)] = CleanName(file.GetString("profile.name", ""));
    RefreshProfileChoices();
    Notify("Profile " + number + " imported: Load uses it");
}

void Trainer::BuildProfiles(int page) {
    menu_.AddChoice(page, "Save to", ProfileChoices(), &profileSaveSlot_, {}, [this] {
        SaveProfile(profileSaveSlot_);
        Notify("Options saved to profile " + std::to_string(profileSaveSlot_ + 1));
    });
    menu_.AddChoice(page, "Load", ProfileChoices(), &profileLoadSlot_, {}, [this] {
        const std::string name = "Profile " + std::to_string(profileLoadSlot_ + 1);
        Notify(LoadProfile(profileLoadSlot_) ? name + " loaded" : name + " is empty");
    });
    menu_.AddChoice(page, "Clear", ProfileChoices(), &profileClearSlot_, {}, [this] {
        auto& profile = profiles_[static_cast<std::size_t>(profileClearSlot_)];
        const std::string name = "Profile " + std::to_string(profileClearSlot_ + 1);
        if (!profile) {
            Notify(name + " is already empty");
            return;
        }
        profile.reset();
        profileNames_[static_cast<std::size_t>(profileClearSlot_)].clear();
        RefreshProfileChoices();
        Notify(name + " cleared");
    });
    menu_.AddChoice(page, "Rename", ProfileChoices(), &profileRenameSlot_, {}, [this] { RenameProfile(profileRenameSlot_); });
    menu_.AddChoice(page, "Export", ProfileChoices(), &profileExportSlot_, {}, [this] { ExportProfile(profileExportSlot_); });
    menu_.AddChoice(page, "Import", ProfileChoices(), &profileImportSlot_, {}, [this] { ImportProfile(profileImportSlot_); });
}

// One line under the menu for each option. Keys are "Page/Label".
void Trainer::AddHelp() {
    static const std::pair<const char*, const char*> kHelp[] = {
        {"Main menu/Essentials", "What you'll reach for most, in one place"},
        {"Main menu/Favorites", "Options you pinned with F (X on a gamepad)"},
        {"Main menu/On now", "Every option that's on, what it costs, and one row to turn them all off"},
        {"Main menu/Recent", "The last options you used, newest first"},
        {"Main menu/Player", "Health, wanted level, movement and cash"},
        {"Main menu/Vehicles", "Spawn, repair, paint and protect vehicles"},
        {"Main menu/Weapons", "Weapons, ammo and damage"},
        {"Main menu/World", "Time, weather, traffic, atmosphere and animals"},
        {"Main menu/Teleport", "Waypoint, landmarks and your saved spots"},
        {"Main menu/Partner", "Call a partner who follows you and fights with you"},
        {"Main menu/Display", "Speedometer, coordinates, FPS and the game HUD"},
        {"Main menu/Settings", "Colors, position, open key, hologram and profiles"},
        {"Main menu/Search", "Type part of a name to find any option"},

        {"Player/God mode", "You can't be hurt or killed"},
        {"Player/Never wanted", "Clears your wanted level as soon as you get one"},
        {"Player/Wanted level", "Left and right set your wanted stars right away"},
        {"Player/Never ragdoll", "You stay on your feet when hit or knocked over"},
        {"Player/Unlimited stamina", "Sprint, swim and ride without getting tired"},
        {"Player/Super jump", "Jump many times higher"},
        {"Player/Fast run", "Run faster on foot"},
        {"Player/Fast swim", "Swim faster"},
        {"Player/Explosive melee", "Punches and kicks explode on hit"},
        {"Player/Invisible", "Your character can't be seen"},
        {"Player/Heal and armor", "Restores full health and armor"},
        {"Player/Fix everything", "Heals you, clears your stars, and flips and repairs your vehicle; press K to give it a key"},
        {"On now/Turn everything off", "Turns off every option that's on, all at once"},
        {"Player/Clean up", "Removes blood, dirt and water from your character"},
        {"Player/Unlimited breath", "Stay underwater as long as you like"},
        {"Player/Fly mode", "Fly where the camera looks, through walls. Space or X rises, Ctrl or B sinks, Shift or A is faster"},
        {"Player/Add cash", "Pick an amount, then Select to add it to the story wallet"},
        {"Player/Add bank money", "Pick an amount, then Select to add it to the bank account"},

        {"Vehicles/Spawn vehicle", "Pick a model by category and spawn it next to you"},
        {"Vehicles/Repair", "Fixes the body and engine of your vehicle"},
        {"Vehicles/Flip upright", "Puts your vehicle back on its wheels"},
        {"Vehicles/Wash", "Removes dirt from your vehicle"},
        {"Vehicles/Max performance", "Installs the best engine, brakes, gearbox and turbo"},
        {"Vehicles/Speed boost", "A quick push forward"},
        {"Vehicles/Paint", "Left and right repaint your vehicle right away"},
        {"Vehicles/Neon lights", "Left and right change the underglow right away"},
        {"Vehicles/License plate", "Left and right change the plate text right away"},
        {"Vehicles/Delete vehicle", "Removes the vehicle you are in"},
        {"Vehicles/Invincible vehicle", "Your vehicle takes no damage"},
        {"Vehicles/Bulletproof tires", "Your tires can't be popped"},
        {"Vehicles/Seatbelt", "You don't fly through the windshield in a crash"},
        {"Vehicles/Stay on bike", "You don't fall off bikes in a crash"},
        {"Vehicles/Drift mode", "Tires lose grip, so the car slides through corners"},
        {"Vehicles/Horn boost", "Hold the horn to speed up"},
        {"Vehicles/Rainbow paint", "Your vehicle fades through every color"},
        {"Spawner/Spawn with max performance", "New vehicles come with the best upgrades installed"},
        {"Spawner/Spawn inside", "Puts you in the driver's seat of each vehicle you spawn (off: it's left in front of you)"},

        {"Spawner/Random vehicle", "Any model of the lists below"},

        {"Weapons/Give all weapons", "Fills every free place on your body (2 long guns, 2 handguns, a melee weapon, a throwable) with plenty of ammo"},
        {"Weapons/Remove all weapons", "Takes away every weapon you carry"},
        {"Weapons/Infinite ammo", "Your clip never runs out, so you never reload"},
        {"Weapons/Explosive ammo", "Bullets explode where they hit"},
        {"Weapons/Fire ammo", "Bullets set what they hit on fire"},
        {"Weapons/One-hit kill", "Your weapons and fists do far more damage"},
        {"Weapons/Teleport gun", "Shoot somewhere to travel there"},

        {"World/Time", "Left and right change the hour right away"},
        {"World/Weather", "Left and right change the weather right away"},
        {"World/Freeze time", "Stops the clock at the current hour"},
        {"World/Game speed", "Slow motion for the whole game"},
        {"World/Slow while the menu is open", "The game goes ten times slower while you use the menu"},
        {"World/Gravity", "Lower gravity for you and everything around you"},
        {"World/Blackout", "Turns off the lights in the distance"},
        {"World/No traffic", "Keeps cars off the roads around you"},
        {"World/No pedestrians", "Keeps people off the streets around you"},
        {"World/Riot mode", "People on the streets fight each other, some of them armed"},
        {"World/Clear area", "Removes nearby people and cars once (not you and yours, nor a story mission's)"},
        {"World/Atmosphere", "Weather and time of day for a mood. Select to apply"},
        {"World/Spawn animal", "Pick an animal, then Select to spawn it nearby"},

        {"Teleport/To waypoint", "Travel to the waypoint set on the map"},
        {"Teleport/Landmarks", "Pick a place, then Select to travel there"},
        {"Teleport/Forward", "Jump a few meters ahead"},
        {"Teleport/Save location", "Pick a slot, then Select to save where you stand"},
        {"Teleport/Name location", "Pick a slot, then Select to give it a name; empty takes it away"},
        {"Teleport/Go to location", "Pick a slot, then Select to travel to it"},
        {"Teleport/Last vehicle", "Puts you back in the last vehicle you used"},

        {"Partner/Call partner", "Pick a look, then Select. They follow you and fight with you"},
        {"Partner/Partner invincible", "Your partner can't be hurt"},
        {"Partner/Dismiss partner", "Sends your partner away"},

        {"Display/Speedometer", "Shows your speed while you drive"},
        {"Display/Speed units", "km/h or mph for the speedometer"},
        {"Display/Coordinates", "Shows your position in the world"},
        {"Display/FPS counter", "Shows frames per second"},
        {"Display/Hide game HUD", "Hides the radar and the game's HUD"},
        {"Display/Help line", "Shows this line under the menu"},
        {"Display/Turn all visuals off", "Turns off everything ViceX draws over the game: ESP, crosshair, monitors, speedometer, coordinates, FPS, waypoint marker"},

        {"Settings/Language", "The menu's language"},
        {"Settings/Accent colors", "Reactive follows the section you are in. Fixed uses one color"},
        {"Settings/Fixed color", "The color used when accent colors are Fixed"},
        {"Settings/Chase colors when wanted", "The menu flashes red and blue while police chase you"},
        {"Settings/Menu position", "Left or right edge of the screen"},
        {"Settings/Menu size", "How big the menu is on screen. Medium suits most screens"},
        {"Settings/Menu style", "Sidebar lists the sections beside their options. Aurora and Obsidian are one list, Hologram is glass"},
        {"Settings/Animated logo", "A light traces the X in the menu's header once each time the menu opens"},
        {"Settings/Reduce motion", "Nothing on the menu moves by itself: no slides, sweep, flicker or flashing police colors"},
        {"Settings/Menu sounds", "The little sounds of moving, choosing and going back in the menu. The game's own sound stays as it is"},
        {"Settings/Open menu key", "Keyboard key that opens ViceX"},
        {"Settings/Gamepad open", "Gamepad buttons that open ViceX. On PlayStation: R1 + right, L1 + R1 or L3 + R3 (both sticks pressed in). Off leaves the gamepad to the game"},
        {"Settings/Favorite shortcuts", "Run your first nine favorites without the menu, in the order they're listed"},
        {"Settings/Hologram", "Glass, tint, glow and effects of the Hologram menu style"},
        {"Settings/Profiles", "Save and load up to 3 sets of options"},
        {"Settings/Shortcut keys", "The keys you gave to options: K on any option gives it one. Select takes away the one shown"},
        {"Settings/Keys", "The quick wheel's key and gamepad buttons, the prompts' key, and every key in use"},
        {"Settings/Quick wheel key", "Hold it for your first eight favorites in a circle; arrows or 1 to 8 pick, letting go uses it"},
        {"Settings/Quick wheel on a gamepad", "Hold both buttons and point with a stick; letting go uses the one picked"},
        {"Settings/Prompt key", "Does what the prompt on screen says: puts your vehicle upright, heals you or loses the police"},
        {"Display/Prompts", "A line at the bottom when one key can help: your vehicle on its roof, low health, the police after you"},
        {"Tools/Rules", "When this happens, do that: made here, without code"},
        {"Tools/Add-ons", "Sets of options kept as text files, to use, make and share"},
        {"Settings/Rules", "When this happens, do that: made here, without code"},
        {"Settings/Add-ons", "Sets of options kept as text files, to use, make and share"},
        {"Rules/Use my rules", "Off: no rule does anything, and they all stay as you made them"},
        {"Rules/Rule", "The eight places for a rule: the rows below are the one picked"},
        {"Rules/When", "What has to happen for the rule to do its thing"},
        {"Rules/Do this", "One of your favorites: press F on any option to have it here"},
        {"Rules/Set it to", "What the option is set to when the rule starts"},
        {"Rules/When it ends", "Whether the option goes back to how it was once it stops happening"},
        {"Rules/Clear this rule", "Empties the place picked above"},
        {"Rules/Copy my rules as text", "All your rules as an add-on, to paste where you share it"},
        {"Add-ons/Read the folder again", "Looks for add-ons in mods\\vicex\\addons once more"},
        {"Add-ons/Make one from what's on now", "Keeps every option that's on now, with its value, under a name you give"},
        {"Add-ons/Add from the clipboard", "Copy an add-on's text first: it's kept with the others, and you use it when you like"},
        {"Add-ons/Copy one as text", "Select puts it on the clipboard, to paste where you share it"},
        {"Add-ons/Undo the last one", "Puts back the options the last add-on changed, as they were"},
        {"Settings/Reset to defaults", "Turns every option off. Locations, profiles and favorites stay"},
        {"Settings/Welcome screen", "The welcome when your game starts: once for each new version, every time or never"},
        {"Settings/Join our Discord", "Copies the invite link: help, news and new versions"},
        {"Settings/Star ViceX on GitHub", "Copies the link. A star helps others find ViceX"},
        {"Settings/About ViceX", "Shows the version you are running and the credits"},

        {"Hologram/Glass", "How see-through the menu is. Clearer glass is harder to read on bright scenes"},
        {"Hologram/Tint", "Color of the edges, scanlines and header"},
        {"Hologram/Glow", "Strength of the selection glow"},
        {"Hologram/Scanlines", "Fine horizontal lines over the menu"},
        {"Hologram/Light sweep", "A band of light that passes over the menu"},
        {"Hologram/Color split", "A slight color offset on highlighted text"},
        {"Hologram/Materialize flicker", "The menu flickers in when it opens"},
        {"Hologram/Corner marks", "Bracket marks on the corners of the menu"},
        {"Hologram/Restore hologram defaults", "Back to the default look"},

        {"Profiles/Save to", "Pick a slot, then Select to save every option there"},
        {"Profiles/Load", "Pick a slot, then Select to switch to its options"},
        {"Profiles/Clear", "Pick a slot, then Select to empty it"},
        {"Profiles/Rename", "Pick a slot, then Select to give it a name"},
        {"Profiles/Export", "Pick a slot, then Select to write it to vicex\\profiles\\profile-1.ini (2, 3), to share it"},
        {"Profiles/Import", "Pick a slot, then Select to read vicex\\profiles\\profile-1.ini (2, 3) into it"},
    };
    for (const auto& [key, help] : kHelp) menu_.SetHelp(key, help);
}

}  // namespace vicex
