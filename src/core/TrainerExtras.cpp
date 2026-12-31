// The trainer's add-ons, rules, prompts, quick wheel and option keys. All of
// it runs on ViceX's own thread and changes the game only through options the
// menu already has.
#include <algorithm>
#include <cmath>
#include <iterator>

#include "core/Lang.h"
#include "core/Names.h"
#include "core/Shapes.h"
#include "core/Trainer.h"
#include "core/LogoGeometry.h"
#include "core/Version.h"

namespace vicex {
namespace {

using brand::Rgba;

constexpr double kMomentMs = 500.0;        // how often what's going on is looked at
constexpr double kRuleRestMs = 3000.0;     // a rule doesn't start again sooner
constexpr double kPromptMs = 6000.0;       // a prompt stays on screen this long
constexpr double kWelcomeWaitMs = 2500.0;  // in play this long first: the save has faded in
constexpr double kWelcomeMs = 10000.0;     // on screen this long, or until the menu opens
constexpr double kWelcomeOutMs = 300.0;     // going away by itself
constexpr double kWelcomeMenuMs = 160.0;   // or because the menu opened: out of its way
constexpr float kWelcomeDim = 0.42f;       // how much darker the game gets behind it
constexpr double kAddOnStepMs = 60.0;      // between two lines of an add-on
constexpr double kAskAgainMs = 6000.0;
constexpr std::size_t kKeyRows = 3;        // the Keys page's own rows, before the list
constexpr int kAddOnRows = 5;              // the page's own rows, before the add-ons
constexpr std::size_t kMostAddOns = 60;
constexpr std::size_t kWheelSlots = 8;

const std::vector<std::string> kWheelKeys{"F3", "F1", "F2", "F7", "F8", "F9", "F11", "Off"};
const std::vector<std::string> kPromptKeys{"F2", "F1", "F3", "F7", "F8", "F9", "F11", "Off"};
const std::vector<std::string> kWheelPads{"Off", "LB + left", "RB + left", "LS + RS"};

template <typename T>
const T& Pick(const std::vector<T>& items, int index) {
    return items[static_cast<std::size_t>(std::clamp(index, 0, static_cast<int>(items.size()) - 1))];
}

Rgba Faded(Rgba color, float alpha) {
    color.a = static_cast<std::uint8_t>(std::clamp(static_cast<float>(color.a) * alpha, 0.0f, 255.0f));
    return color;
}

std::string FileNameFor(const std::string& name) {
    std::string file;
    for (char c : name) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
        const bool plain = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
        if (plain) file += c;
        else if (!file.empty() && file.back() != '-') file += '-';
    }
    while (!file.empty() && file.back() == '-') file.pop_back();
    return file.empty() ? "add-on" : file.substr(0, 40);
}

}  // namespace

// ---------- Keys for options ----------

const std::vector<std::string>& Trainer::PadShortcutNames() {
    static const std::vector<std::string> names = [] {
        std::vector<std::string> all;
        for (const char* held : {"Pad LB+", "Pad RB+"}) {
            for (const char* button : {"A", "B", "X", "Y", "up", "down", "left", "right", "LS", "RS"}) {
                all.push_back(std::string(held) + button);
            }
        }
        return all;
    }();
    return names;
}

bool Trainer::IsShortcutName(const std::string& name) {
    const auto& pads = PadShortcutNames();
    if (std::find(pads.begin(), pads.end(), name) != pads.end()) return true;
    std::string key = name;
    for (const char* held : {"Ctrl+", "Alt+", "Shift+"}) {
        if (key.rfind(held, 0) == 0) {
            key = key.substr(std::string(held).size());
            break;  // one of them at a time
        }
    }
    const auto& keys = ShortcutKeyNames();
    return std::find(keys.begin(), keys.end(), key) != keys.end();
}

// A key you gave to an option is that option's first.
std::string Trainer::FreeKey(const std::string& name) const {
    if (name == "Off" || name == OpenKeyName()) return "Off";
    const bool taken = std::any_of(shortcuts_.begin(), shortcuts_.end(), [&](const ShortcutKey& s) { return s.key == name; });
    return taken ? "Off" : name;
}

const char* Trainer::KeyInUse(const std::string& name) const {
    if (name.empty()) return nullptr;
    const std::string open = OpenKeyName();
    const auto plus = name.find('+');
    if (name == open || (name.rfind("Pad ", 0) != 0 && plus != std::string::npos && name.substr(plus + 1) == open)) {
        return "That key opens the menu: pick another";
    }
    const PadOpen pad = PadOpenCombo();
    if (pad == PadOpen::RbRight && name == "Pad RB+right") return "Those buttons open the menu: pick others";
    const PadWheel wheel = PadWheelCombo();
    if ((wheel == PadWheel::LbLeft && name == "Pad LB+left") || (wheel == PadWheel::RbLeft && name == "Pad RB+left")) {
        return "Those buttons open the quick wheel: pick others";
    }
    return nullptr;
}

std::string Trainer::WheelKeyName() const { return FreeKey(Pick(kWheelKeys, wheelKeyIndex_)); }
std::string Trainer::PromptKeyName() const {
    const std::string key = FreeKey(Pick(kPromptKeys, promptKeyIndex_));
    return key == WheelKeyName() ? "Off" : key;
}
Trainer::PadWheel Trainer::PadWheelCombo() const {
    const auto combo = static_cast<PadWheel>(std::clamp(wheelPadIndex_, 0, static_cast<int>(kWheelPads.size()) - 1));
    return combo == PadWheel::LsRs && PadOpenCombo() == PadOpen::LsRs ? PadWheel::Off : combo;
}

int Trainer::DefaultKeyIn(const std::vector<std::string>& choices, const char* setting) const {
    const auto at = std::find(choices.begin(), choices.end(), game_.DefaultKey(setting));
    return at == choices.end() ? 0 : static_cast<int>(at - choices.begin());
}

void Trainer::RegisterExtraSettings() {
    boolSettings_.push_back({"display.prompts", &promptsOn_, true});
    boolSettings_.push_back({"rules.on", &rulesOn_, true});
    intSettings_.push_back({"menu.welcome", &welcomeIndex_, 0, 3});
    intSettings_.push_back({"menu.wheel_key", &wheelKeyIndex_, DefaultKeyIn(kWheelKeys, "menu.wheel_key"), static_cast<int>(kWheelKeys.size())});
    intSettings_.push_back({"menu.wheel_pad", &wheelPadIndex_, 0, static_cast<int>(kWheelPads.size())});
    intSettings_.push_back({"menu.prompt_key", &promptKeyIndex_, 0, static_cast<int>(kPromptKeys.size())});
}


void Trainer::BuildKeys(int page) {
    keysPage_ = page;
    menu_.AddChoice(page, "Quick wheel key", kWheelKeys, &wheelKeyIndex_, [this](int) {
        const std::string key = WheelKeyName();
        Notify(key == "Off" ? std::string("No key opens the quick wheel") : "Hold " + key + " for the quick wheel");
    });
    menu_.AddChoice(page, "Quick wheel on a gamepad", kWheelPads, &wheelPadIndex_);
    menu_.AddChoice(page, "Prompt key", kPromptKeys, &promptKeyIndex_, [this](int) {
        const std::string key = PromptKeyName();
        Notify(key == "Off" ? std::string("No key does what a prompt says") : key + " now does what a prompt says");
    });
}


void Trainer::ListKeys() {
    struct Row {
        std::string label;
        const char* help;
        std::string option;  // a key of the player's: Select takes it away
    };
    const auto named = [](const std::string& keys, const char* what) { return keys + ": " + lang::Tr(what); };
    std::vector<Row> rows;
    static constexpr const char* kPads[] = {"RB + right", "LB + RB", "LS + RS", ""};
    std::string open = OpenKeyName();
    if (const char* pad = kPads[static_cast<int>(PadOpenCombo())]; *pad != '\0') open += ", " + std::string(pad);
    rows.push_back({named(open, "opens the menu"), "Change it in Settings, Open menu key and Gamepad open", {}});
    std::string wheel = WheelKeyName() == "Off" ? std::string() : WheelKeyName();
    if (PadWheelCombo() != PadWheel::Off) wheel += (wheel.empty() ? "" : ", ") + Pick(kWheelPads, static_cast<int>(PadWheelCombo()));
    if (!wheel.empty()) rows.push_back({named(wheel, "quick wheel, while you hold it"), "Your first eight favorites, in the order they're listed", {}});
    if (PromptKeyName() != "Off") rows.push_back({named(PromptKeyName(), "does what a prompt says"), "Only while a prompt is on the screen", {}});
    if (FavoriteShortcuts() != FavoriteKeys::Off) {
        rows.push_back({named(FavoriteShortcuts() == FavoriteKeys::Ctrl ? "Ctrl + 1-9" : "Alt + 1-9", "your first nine favorites"),
                        "Change it in Settings, Favorite shortcuts", {}});
    }
    for (const ShortcutKey& s : shortcuts_) {
        const std::string label = menu_.LabelOf(s.option);
        rows.push_back({s.key + ": " + (label.empty() ? s.option : lang::Tr(label)), "Select takes this key away from its option", s.option});
    }
    std::string shown;
    for (const Row& row : rows) shown += row.label + "\n";
    if (shown == keysShown_) return;
    keysShown_ = shown;
    menu_.TrimPage(keysPage_, kKeyRows);
    for (const Row& row : rows) {
        MenuItem& item = menu_.AddAction(keysPage_, row.label, [this, option = row.option] {
            if (option.empty()) return Notify("That one is changed in Settings");
            const auto at = std::find_if(shortcuts_.begin(), shortcuts_.end(), [&](const ShortcutKey& s) { return s.option == option; });
            if (at == shortcuts_.end()) return;
            Notify(at->key + ": " + lang::Tr("no longer used"));
            shortcuts_.erase(at);
            RefreshShortcuts();
        });
        item.help = row.help;
        item.searchable = false;
    }
}

// ---------- The quick wheel ----------

void Trainer::Wheel(bool held, int pick, double nowMs) {
    nowMs_ = nowMs;
    if (held && !wheelOpen_) {
        if (menu_.IsOpen()) return;
        wheelOpen_ = true;
        wheelPick_ = -1;
    }
    if (!wheelOpen_) return;
    const auto& favorites = menu_.Favorites();
    if (held) {
        if (pick >= 0 && pick < static_cast<int>(std::min(favorites.size(), kWheelSlots)) && pick != wheelPick_) {
            wheelPick_ = pick;
            game_.UiSound(UiSound::Navigate);
        }
        return;
    }
    wheelOpen_ = false;
    if (wheelPick_ < 0 || wheelPick_ >= static_cast<int>(favorites.size())) return;
    const std::string key = favorites[static_cast<std::size_t>(wheelPick_)];
    if (!menu_.UseFavorite(static_cast<std::size_t>(wheelPick_), nowMs)) {
        Notify(lang::Tr(menu_.LabelOf(key)) + ": " + lang::Tr("only from the menu"));
    }
}

// Eight places around the middle, the first at the top and on clockwise.
void Trainer::DrawWheel() {
    if (!wheelOpen_) return;
    game_.BlockGameInputThisFrame();
    const auto& favorites = menu_.Favorites();
    const float aspect = std::max(0.5f, game_.AspectRatio());
    constexpr float kWidth = 0.13f, kHeight = 0.058f, kRadius = 0.012f, kScale = 0.33f;
    constexpr Rgba kPanel{13, 14, 22, 235};
    const Rgba accent = menu_.CurrentAccent();
    const auto box = [&](float cx, float cy, float w, float h, Rgba color) {
        DrawRoundedBox(game_, cx - w / 2.0f, cy - h / 2.0f, w, h, kRadius, color, aspect);
    };
    const std::size_t count = std::min(favorites.size(), kWheelSlots);
    for (std::size_t i = 0; i < count; ++i) {
        const float turn = static_cast<float>(i) * 3.14159265f / 4.0f;
        const float cx = 0.5f + std::sin(turn) * 0.3f / aspect * 1.05f, cy = 0.5f - std::cos(turn) * 0.24f;
        const bool picked = static_cast<int>(i) == wheelPick_;
        box(cx, cy, kWidth, kHeight, picked ? Rgba{accent.r, accent.g, accent.b, 240} : kPanel);
        const std::string label = lang::Tr(menu_.LabelOf(favorites[i])), value = menu_.ValueOf(favorites[i]);
        const std::string shown = value == "on" ? "On" : value == "off" ? "Off" : value;
        const float top = cy - (shown.empty() ? 0.0115f : 0.021f);
        const float room = kWidth - 0.012f;
        const float size = std::min(kScale, kScale * room / std::max(room, game_.MeasureLabel(label, kScale)));
        game_.DrawLabel(label.empty() ? "-" : label, cx, top, std::max(size, 0.2f), brand::kText, TextAlign::Center, cx + room / 2.0f);
        if (!shown.empty()) {
            game_.DrawLabel(lang::Tr(shown), cx, top + 0.022f, 0.25f, picked ? brand::kText : brand::kTextMuted, TextAlign::Center, cx + room / 2.0f);
        }
    }
    const std::string middle = lang::Tr(count == 0        ? "Press F on an option in the menu to put it here"
                                        : wheelPick_ < 0 ? "Arrows or the stick pick; let go to use it"
                                                         : "Let go to use it");
    const float width = game_.MeasureLabel(middle, 0.29f) + 0.02f;
    box(0.5f, 0.5f, width, 0.04f, kPanel);
    game_.DrawLabel(middle, 0.5f, 0.5f - 0.0098f, 0.29f, brand::kText, TextAlign::Center, 0.5f + width / 2.0f);
}

// ---------- What's going on: prompts and rules ----------

void Trainer::StepMoment() {
    if (nowMs_ < nextMomentMs_) return;
    nextMomentMs_ = nowMs_ + kMomentMs;
    const bool rules = rulesOn_ && std::any_of(rules_.begin(), rules_.end(), [](const Rule& r) { return !r.Empty(); });
    if (!rules && !promptsOn_) {
        promptFor_ = When::Never;
        return;
    }
    Moment now;
    if (game_.InPlay()) now = game_.Now();
    else for (auto& state : ruleStates_) state.seen = false;  // looked at afresh once you play again
    StepPrompt(now);
    if (rules && now.known && !game_.InScene()) StepRules(now);
}

void Trainer::StepPrompt(const Moment& now) {
    When found = When::Never;
    if (promptsOn_ && now.known && !now.dead && !game_.InScene()) {
        if (Happens(When::OnRoof, now) && menu_.CanUseOption("Vehicles/Flip upright")) found = When::OnRoof;
        else if (Happens(When::LowHealth, now) && menu_.CanUseOption("Player/Heal and armor")) found = When::LowHealth;
        else if (now.wanted > 0 && menu_.CanUseOption(ClearWantedKey())) found = When::Wanted;
    }
    // Twice in a row, so a car that rolls over once doesn't show one; and a
    // chase that gets worse shows its prompt again.
    if (found != promptSeen_) {
        promptSeen_ = found;
        return;
    }
    const bool worse = found == When::Wanted && now.wanted > promptStars_;
    promptStars_ = found == When::Wanted ? now.wanted : 0;
    if (found == promptFor_ && !worse) return;
    promptFor_ = found;
    promptSinceMs_ = nowMs_;
}

std::string Trainer::ClearWantedKey() const {
    return menu_.CanUseOption("Police/Clear wanted level") ? "Police/Clear wanted level" : "Player/Fix everything";
}

void Trainer::UsePrompt(double nowMs) {
    nowMs_ = nowMs;
    if (menu_.IsOpen()) return;
    std::string key;
    switch (promptFor_) {
        case When::OnRoof: key = "Vehicles/Flip upright"; break;
        case When::LowHealth: key = "Player/Heal and armor"; break;
        case When::Wanted: key = ClearWantedKey(); break;
        default: return;
    }
    promptFor_ = promptSeen_ = When::Never;  // shown again if it's still so
    menu_.UseOption(key, nowMs);
}

void Trainer::DrawPrompt() {
    if (promptFor_ == When::Never || menu_.IsVisible() || wheelOpen_ || welcomeSinceMs_ >= 0.0 || nowMs_ - promptSinceMs_ > kPromptMs) return;
    const std::string key = PromptKeyName();
    if (key == "Off") return;
    const char* what = promptFor_ == When::OnRoof      ? "Put your vehicle upright"
                       : promptFor_ == When::LowHealth ? "Heal yourself"
                                                       : "Lose the police";
    const std::string text = lang::Tr(what);
    constexpr float kScale = 0.33f, kKeyScale = 0.27f, kHeight = 0.046f, kY = 0.86f;
    const float aspect = std::max(0.5f, game_.AspectRatio());
    const float keyWidth = game_.MeasureLabel(key, kKeyScale) + 0.012f;
    const float width = keyWidth + game_.MeasureLabel(text, kScale) + 0.03f, x = 0.5f - width / 2.0f;
    const double age = nowMs_ - promptSinceMs_;
    // It goes in a few steps, not with a new drawing every frame.
    const float alpha = age > kPromptMs - 300.0 && !reduceMotion_ ? (age > kPromptMs - 150.0 ? 0.35f : 0.7f) : 1.0f;
    DrawRoundedBox(game_, x, kY, width, kHeight, 0.012f, Faded({13, 14, 22, 225}, alpha), aspect);
    DrawRoundedBox(game_, x + 0.008f, kY + 0.0095f, keyWidth, 0.027f, 0.006f, Faded({255, 255, 255, 34}, alpha), aspect);
    game_.DrawLabel(key, x + 0.008f + keyWidth / 2.0f, kY + 0.0138f, kKeyScale, Faded(brand::kText, alpha), TextAlign::Center,
                    x + 0.008f + keyWidth);
    game_.DrawLabel(text, x + keyWidth + 0.017f, kY + 0.0118f, kScale, Faded(brand::kText, alpha), TextAlign::Left, x + width);
}

// ---------- The welcome screen ----------

void Trainer::StepWelcome() {
    const double passed = nowMs_ - welcomeStepMs_;
    welcomeStepMs_ = nowMs_;
    if (welcomeSinceMs_ >= 0.0) {
        // Its ten seconds are the player's: they don't run while another window is in front.
        if (welcomeLeftMs_ < 0.0 && !game_.InFront()) {
            welcomeSinceMs_ += passed;
            return;
        }
        // It never holds a key or the game: opening the menu is what it asks
        // for, and puts it away.
        // It doesn't come back until the game starts again.
        if (welcomeLeftMs_ < 0.0) {
            const bool asked = menu_.IsVisible() || wheelOpen_;
            if (!asked && nowMs_ - welcomeSinceMs_ <= kWelcomeMs && game_.InPlay()) return;
            welcomeLeftMs_ = nowMs_;
            welcomeOutMs_ = reduceMotion_ || !game_.InPlay() ? 0.0 : asked ? kWelcomeMenuMs : kWelcomeOutMs;
        }
        if (nowMs_ - welcomeLeftMs_ >= welcomeOutMs_) welcomeSinceMs_ = -1.0;
        return;
    }
    if (!welcomePending_ || nowMs_ < nextWelcomeMs_) return;
    nextWelcomeMs_ = nowMs_ + kMomentMs;
    if (!game_.InPlay() || game_.InScene() || wheelOpen_ || !game_.InFront()) {
        welcomeAtMs_ = -1.0;
        return;
    }
    // The menu is already open: the player knows the way, so it doesn't come up
    // in the middle of their game later. The next start can show it. Before
    // that, while the save loads, opening it doesn't count: many press the key
    // then, to see whether ViceX is there.
    if (menu_.IsVisible()) {
        welcomePending_ = false;
        return;
    }
    if (welcomeAtMs_ < 0.0) welcomeAtMs_ = nowMs_ + kWelcomeWaitMs;
    if (nowMs_ < welcomeAtMs_) return;
    welcomePending_ = false;
    welcomeSeen_ = kVersion;  // saved at the next settings check
    welcomeSinceMs_ = nowMs_;
    game_.Announce(lang::Tr("Welcome to ViceX") + ". " + OpenKeyName() + ": " + lang::Tr("Open the menu") + ". " +
                   lang::Tr("Join our Discord") + ": " + kDiscord + ". " + lang::Tr("Leave a star on GitHub") + ": " + kRepository);
}

// It comes in piece by piece in about a second. Then it's the same drawing
// every frame, which Overlay skips: nothing on it moves for as long as it stays.
void Trainer::DrawWelcome() {
    if (welcomeSinceMs_ < 0.0) return;
    const double age = nowMs_ - welcomeSinceMs_;
    // How far a piece that starts at `from` has come in, 0 to 1.
    const auto come = [&](double from, double takes) {
        return reduceMotion_ ? 1.0f : brand::EaseOut(static_cast<float>((age - from) / takes));
    };
    const float stays = welcomeLeftMs_ < 0.0 ? 1.0f : 1.0f - static_cast<float>(std::min(1.0, (nowMs_ - welcomeLeftMs_) / std::max(1.0, welcomeOutMs_)));
    const float cardIn = come(0.0, 420.0);
    game_.DimGame(kWelcomeDim * cardIn * stays);
    // The piece being drawn: how see-through, and how far below its place.
    float alpha = cardIn * stays;
    const float cardShift = 0.026f * (1.0f - cardIn) + 0.012f * (1.0f - stays);
    float lift = 0.0f;
    const auto piece = [&](double from) {
        const float in = come(from, 340.0);
        alpha = in * stays;
        lift = 0.012f * (1.0f - in);
    };
    const float aspect = std::max(0.5f, game_.AspectRatio());
    const auto across = [&](float heights) { return heights / aspect; };  // a width given in screen heights
    const Rgba accent = menu_.CurrentAccent();
    const float width = std::min(0.94f, across(0.74f)), height = 0.356f;
    const float x = 0.5f - width / 2.0f, y = 0.5f - height / 2.0f + cardShift, room = width - across(0.08f);
    constexpr Rgba kCard{13, 13, 20, 246}, kEdge{46, 47, 66, 255};
    const Rgba soft = brand::kObsidianLabel;
    // Twice, half a pixel apart, where it's strong: the font has one weight.
    const auto text = [&](const std::string& words, float at, float top, float scale, Rgba color, TextAlign align, bool strong = false) {
        for (int i = 0; i < (strong ? 2 : 1); ++i) {
            game_.DrawLabel(words, at + across(0.0006f) * static_cast<float>(i), top + lift, scale, Faded(color, alpha), align, x + width);
        }
    };
    // On the card's middle, smaller where it doesn't fit.
    const auto middle = [&](const std::string& words, float top, float scale, Rgba color, bool strong = false) {
        const float size = std::max(0.2f, std::min(scale, scale * room / std::max(room, game_.MeasureLabel(words, scale))));
        text(words, 0.5f, top + (scale - size) * 0.035f, size, color, TextAlign::Center, strong);
    };

    const float line = 0.0012f;
    DrawRoundedBox(game_, x, y, width, height, 0.028f, Faded(kEdge, alpha), aspect);
    DrawRoundedBox(game_, x + across(line), y + line, width - 2.0f * across(line), height - 2.0f * line, 0.028f - line, Faded(kCard, alpha), aspect);

    piece(90.0);
    if (game_.HasIcon(Icon::Mark)) {
        constexpr float kMark = 0.044f, kMarkTop = 0.034f, kGlow = 0.112f;
        game_.DrawIcon(Icon::Disc, 0.5f - across(kGlow), y + kMarkTop + kMark / 2.0f - kGlow / 2.0f, across(2.0f * kGlow), kGlow,
                       Faded(accent, alpha * 0.24f));
        const float w = across(kMark * logo::kMarkAspect);
        game_.DrawIcon(Icon::Mark, 0.5f - w / 2.0f, y + kMarkTop + lift, w, kMark, Faded({255, 255, 255, 255}, alpha));
    }
    piece(170.0);
    middle(lang::Tr("Welcome to ViceX"), y + 0.096f, 0.58f, brand::kText, true);

    // The key, and the gamepad's buttons, before what they do.
    std::vector<std::string> caps{OpenKeyName()};
    if (PadOpenCombo() != PadOpen::Off) {
        static constexpr const char* kPads[] = {"RB + right", "LB + RB", "LS + RS"};
        caps.push_back(lang::Tr(kPads[static_cast<std::size_t>(PadOpenCombo())]));
    }
    constexpr float kCapTop = 0.154f, kCapHeight = 0.030f, kCapScale = 0.28f, kOpenScale = 0.31f;
    const std::string opens = lang::Tr("Open the menu");
    const float gap = across(0.008f), pad = across(0.011f);
    float total = game_.MeasureLabel(opens, kOpenScale) + across(0.004f);
    for (const std::string& cap : caps) total += game_.MeasureLabel(cap, kCapScale) + 2.0f * pad + gap;
    float at = 0.5f - total / 2.0f;
    piece(250.0);
    for (const std::string& cap : caps) {
        const float w = game_.MeasureLabel(cap, kCapScale) + 2.0f * pad;
        DrawRoundedBox(game_, at, y + kCapTop + lift, w, kCapHeight, 0.008f, Faded({40, 41, 58, 255}, alpha), aspect);
        text(cap, at + w / 2.0f, y + kCapTop + 0.0052f, kCapScale, brand::kText, TextAlign::Center);
        at += w + gap;
    }
    text(opens, at + across(0.004f), y + kCapTop + 0.0036f, kOpenScale, soft, TextAlign::Left);

    // The line opens from the middle.
    const float open = come(330.0, 420.0);
    if (open > 0.0f) game_.DrawIcon(Icon::Line, 0.5f - room * open / 2.0f, y + 0.212f, room * open, 0.0012f, Faded({255, 255, 255, 70}, open * stays));

    // The two links, each beside its own logo, short enough to copy by eye.
    struct Place {
        Icon icon;
        Rgba logo;
        std::string title, link;
        float width = 0.0f;
    };
    Place places[] = {{Icon::Discord, {88, 101, 242, 255}, lang::Tr("Join our Discord"), std::string(kDiscord).substr(8)},
                      {Icon::GitHub, {255, 255, 255, 255}, lang::Tr("Leave a star on GitHub"), std::string(kRepository).substr(8)}};
    constexpr float kLogo = 0.036f, kTitleScale = 0.32f, kLinkScale = 0.28f, kStar = 0.017f;
    const float beside = across(kLogo + 0.013f), starRoom = across(kStar + 0.006f), between = across(0.044f);
    // Each as wide as its text; smaller where the two don't fit side by side.
    const float limit = (room - between) / 2.0f - beside;
    total = between;
    for (Place& place : places) {
        const float star = place.icon == Icon::GitHub ? starRoom : 0.0f;
        place.width = beside + std::min(limit, std::max(game_.MeasureLabel(place.title, kTitleScale) + star, game_.MeasureLabel(place.link, kLinkScale)));
        total += place.width;
    }
    at = 0.5f - total / 2.0f;
    for (const Place& place : places) {
        piece(place.icon == Icon::GitHub ? 490.0 : 410.0);
        const float top = y + 0.236f, from = at + beside;
        const float star = place.icon == Icon::GitHub ? starRoom : 0.0f;
        const auto fit = [&](const std::string& words, float scale, float space) {
            return std::max(0.2f, std::min(scale, scale * space / std::max(space, game_.MeasureLabel(words, scale))));
        };
        if (game_.HasIcon(place.icon)) game_.DrawIcon(place.icon, at, top + 0.0045f + lift, across(kLogo), kLogo, Faded(place.logo, alpha));
        const float size = fit(place.title, kTitleScale, limit - star);
        text(place.title, from, top + (kTitleScale - size) * 0.035f, size, brand::kText, TextAlign::Left, true);
        if (star > 0.0f && game_.HasIcon(Icon::Star)) {
            // Last of all, the star pops: a little too big, then its size.
            const float t = reduceMotion_ ? 1.0f : static_cast<float>(std::clamp((age - 780.0) / 320.0, 0.0, 1.0));
            const float side = kStar * (t < 0.6f ? 1.45f * brand::EaseOut(t / 0.6f) : 1.45f - 0.45f * brand::EaseOut((t - 0.6f) / 0.4f));
            const float starX = from + game_.MeasureLabel(place.title, size) + across(0.006f + kStar / 2.0f);
            if (t > 0.0f) {
                game_.DrawIcon(Icon::Star, starX - across(side / 2.0f), top + 0.0032f + (kStar - side) / 2.0f, across(side), side,
                               Faded(brand::kFavorites, stays));
            }
        }
        text(place.link, from, top + 0.0245f, fit(place.link, kLinkScale, limit), soft, TextAlign::Left);
        at += place.width + between;
    }

    piece(570.0);
    middle(lang::Tr("Both are in the menu too: Settings, at the end"), y + 0.309f, 0.26f, brand::kObsidianValue);
}

// The sky moves on by itself: what the menu's row said isn't what it was.
bool Trainer::Undoable(const std::string& key) const { return key != "World/Weather" && menu_.PutsBack(key); }

void Trainer::StepRules(const Moment& now) {
    for (std::size_t i = 0; i < rules_.size(); ++i) {
        const Rule& rule = rules_[i];
        RuleState& state = ruleStates_[i];
        if (rule.Empty()) continue;
        const bool happens = Happens(rule.when, now);
        if (!state.seen) {
            // The first look: already so counts as just begun, except coming
            // back alive, which needs a death first.
            state.seen = true;
            state.on = rule.when == When::BackAlive && happens;
        }
        if (happens == state.on) continue;
        if (happens && nowMs_ - state.lastMs < kRuleRestMs) continue;
        state.on = happens;
        if (happens) {
            state.lastMs = nowMs_;
            state.before = Undoable(rule.key) ? menu_.ValueOf(rule.key) : std::string();
            const auto result = menu_.SetOption(rule.key, rule.value, nowMs_);
            state.set = result == Menu::SetTo::Done;
            if (!state.set) Notify("Rule " + std::to_string(i + 1) + " couldn't: its option isn't here now");
        } else if (state.set && rule.undo && !IsInstant(rule.when) && !state.before.empty() &&
                   menu_.ValueOf(rule.key) == rule.value) {  // else you changed it since: yours stays
            menu_.SetOption(rule.key, state.before, nowMs_);
        }
    }
}

// ---------- The rules page ----------

void Trainer::BuildRules(int page) {
    rulesPage_ = page;
    menu_.AddToggle(page, "Use my rules", &rulesOn_);
    menu_.AddChoice(page, "Rule", {"1"}, &rulePlace_, [this](int) { ShowRule(); });
    std::vector<std::string> whens;
    for (int i = 0; i < kWhenCount; ++i) whens.emplace_back(WhenLabel(static_cast<When>(i)));
    menu_.AddChoice(page, "When", std::move(whens), &ruleWhen_, [this](int) { TakeRule(); });
    menu_.AddChoice(page, "Do this", {"-"}, &ruleDo_, [this](int) {
        ruleTo_ = 0;
        ShowRuleValues();
        TakeRule();
    });
    menu_.AddChoice(page, "Set it to", {"-"}, &ruleTo_, [this](int) { TakeRule(); });
    menu_.AddChoice(page, "When it ends", {"Back to how it was", "Leave it"}, &ruleEnd_, [this](int) { TakeRule(); });
    menu_.AddAction(page, "Clear this rule", [this] {
        rules_[RulePlace()] = Rule{};
        ruleStates_[RulePlace()] = RuleState{};
        ShowRule();
        Notify("Rule cleared");
    });
    menu_.AddAction(page, "Copy my rules as text", [this] {
        AddOn all;
        all.name = "My rules";
        for (const Rule& rule : rules_) {
            if (rule.Empty()) continue;
            AddOnStep step;
            step.kind = AddOnStep::Kind::Rule;
            step.rule = rule;
            all.steps.push_back(std::move(step));
        }
        if (all.steps.empty()) return Notify("No rules yet");
        Notify(game_.CopyText(WriteAddOn(all)) ? "Your rules are on the clipboard, as an add-on" : "The clipboard is busy: try again");
    });
}

std::size_t Trainer::RulePlace() const {
    return static_cast<std::size_t>(std::clamp(rulePlace_, 0, static_cast<int>(rules_.size()) - 1));
}

// The rows, from the rule in the place picked.
void Trainer::ShowRule() {
    const Rule& rule = rules_[RulePlace()];
    std::vector<std::string> places;
    for (std::size_t i = 0; i < rules_.size(); ++i) {
        std::string text = std::to_string(i + 1);
        if (!rules_[i].Empty()) text += ": " + lang::Tr(menu_.LabelOf(rules_[i].key));
        places.push_back(std::move(text));
    }
    menu_.SetChoices("Rules/Rule", std::move(places));
    // What it can do: your favorites, with the rule's own option first when it isn't one.
    ruleKeys_.assign(1, std::string());
    std::vector<std::string> labels{menu_.Favorites().empty() ? "Pin options with F first" : "Pick one of your favorites"};
    const auto add = [&](const std::string& key) {
        if (key.empty() || !AddOnMayUse(key) || std::find(ruleKeys_.begin(), ruleKeys_.end(), key) != ruleKeys_.end()) return;
        const MenuItem* item = menu_.FindItem(key);
        if (item == nullptr || item->type == ItemType::Submenu) return;
        ruleKeys_.push_back(key);
        labels.push_back(lang::Tr(item->label));
    };
    add(rule.key);
    for (const std::string& key : menu_.Favorites()) add(key);
    const auto at = std::find(ruleKeys_.begin(), ruleKeys_.end(), rule.key);
    ruleDo_ = at == ruleKeys_.end() ? 0 : static_cast<int>(at - ruleKeys_.begin());
    menu_.SetChoices("Rules/Do this", std::move(labels));
    ruleWhen_ = static_cast<int>(rule.when);
    ruleEnd_ = rule.undo ? 0 : 1;
    ShowRuleValues();
    const MenuItem* to = menu_.FindItem("Rules/Set it to");
    for (std::size_t i = 0; to != nullptr && i < to->options.size(); ++i) {
        if ((to->options[i] == "On" ? "on" : to->options[i] == "Off" ? "off" : to->options[i]) == rule.value ||
            to->options[i] == rule.value) {
            ruleTo_ = static_cast<int>(i);
            break;
        }
    }
    rulesShownFor_ = menu_.Favorites();
    rulesLanguage_ = languageIndex_;
}

void Trainer::ShowRuleValues() {
    const MenuItem* item = menu_.FindItem(Pick(ruleKeys_, ruleDo_));
    std::vector<std::string> values{"-"};
    if (item != nullptr && item->type == ItemType::Toggle) values = {"On", "Off"};
    if (item != nullptr && item->type == ItemType::Choice) values = item->options;
    menu_.SetChoices("Rules/Set it to", std::move(values));
}

// The rule in the place picked, from the rows.
void Trainer::TakeRule() {
    Rule rule;
    rule.when = static_cast<When>(std::clamp(ruleWhen_, 0, kWhenCount - 1));
    rule.key = Pick(ruleKeys_, ruleDo_);
    rule.undo = ruleEnd_ == 0;
    const MenuItem* item = menu_.FindItem(rule.key);
    if (item != nullptr && item->type == ItemType::Toggle) rule.value = ruleTo_ == 0 ? "on" : "off";
    if (item != nullptr && item->type == ItemType::Choice) rule.value = Pick(item->options, ruleTo_);
    if (rule == rules_[RulePlace()]) return;
    rules_[RulePlace()] = std::move(rule);
    ruleStates_[RulePlace()] = RuleState{};
    ShowRule();
}

bool Trainer::AddRule(const Rule& rule) {
    for (const Rule& mine : rules_) {
        if (mine == rule) return true;
    }
    for (std::size_t i = 0; i < rules_.size(); ++i) {
        if (!rules_[i].Empty()) continue;
        rules_[i] = rule;
        ruleStates_[i] = RuleState{};
        ShowRule();
        return true;
    }
    return false;
}

// ---------- Add-ons ----------

void Trainer::BuildAddOns(int page) {
    addOnsPage_ = page;
    menu_.AddAction(page, "Read the folder again", [this] {
        ReadAddOns();
        Notify(std::to_string(addOns_.size()) + (addOns_.size() == 1 ? " add-on" : " add-ons"));
    });
    menu_.AddAction(page, "Make one from what's on now", [this] { MakeAddOn(); });
    menu_.AddAction(page, "Add from the clipboard", [this] {
        std::string text;
        if (!game_.PasteText(text)) return Notify("The clipboard has no text");
        AddOn addOn = ParseAddOn(text, "Add-on");
        if (addOn.steps.empty()) return Notify("That text isn't an add-on");
        // Written again by ViceX, so only what it understood is kept.
        Notify(KeepAddOn(addOn) ? addOn.name + " is in your add-ons" : "Couldn't save it in vicex\\addons");
    });
    menu_.AddChoice(page, "Copy one as text", {"None yet"}, &addOnCopy_, {}, [this] {
        if (addOns_.empty()) return Notify("No add-ons yet");
        const AddOn& addOn = Pick(addOns_, addOnCopy_);
        Notify(game_.CopyText(WriteAddOn(addOn)) ? addOn.name + " is on the clipboard" : "The clipboard is busy: try again");
    });
    menu_.AddAction(page, "Undo the last one", [this] {
        running_.steps.clear();
        if (undo_.empty()) return Notify("Nothing to undo");
        for (auto it = undo_.rbegin(); it != undo_.rend(); ++it) menu_.SetOption(it->first, it->second, nowMs_);
        undo_.clear();
        Notify("Your options are as they were before it (not the weather or the clock)");
    });
}

void Trainer::ReadAddOns() {
    if (addOnsPage_ < 0) return;
    addOns_.clear();
    for (const auto& [file, text] : game_.ReadAddOns()) {
        AddOn addOn = ParseAddOn(text, file);
        for (const std::string& problem : addOn.problems) game_.Trace("Add-on " + file + ".txt, " + problem);
        if (addOn.steps.empty() || addOns_.size() >= kMostAddOns) continue;
        // Two by the same name: the second gets a number.
        const std::string name = addOn.name;
        for (int n = 2; std::any_of(addOns_.begin(), addOns_.end(), [&](const AddOn& a) { return a.name == addOn.name; }); ++n) {
            addOn.name = name + " " + std::to_string(n);
        }
        addOns_.push_back(std::move(addOn));
    }
    menu_.TrimPage(addOnsPage_, static_cast<std::size_t>(kAddOnRows));
    std::vector<std::string> names;
    for (const AddOn& addOn : addOns_) {
        MenuItem& row = menu_.AddAction(addOnsPage_, addOn.name, [this, name = addOn.name] { StartAddOn(name); });
        row.help = addOn.about.empty() ? "Select uses it: it sets options you already have" : addOn.about;
        if (!addOn.by.empty()) row.help += " (" + addOn.by + ")";
        names.push_back(addOn.name);
    }
    if (names.empty()) names.emplace_back("None yet");
    menu_.SetChoices("Add-ons/Copy one as text", std::move(names));
}

bool Trainer::KeepAddOn(AddOn& addOn) {
    const auto files = game_.ReadAddOns();
    const std::string name = FileNameFor(addOn.name);
    std::string file = name;
    for (int n = 2; std::any_of(files.begin(), files.end(), [&](const auto& f) { return f.first == file; }); ++n) {
        file = name + "-" + std::to_string(n);
    }
    if (!game_.WriteAddOnFile(file, WriteAddOn(addOn))) return false;
    ReadAddOns();
    return true;
}

void Trainer::MakeAddOn() {
    AddOn addOn;
    for (const std::string& key : menu_.Active()) {
        if (!AddOnMayUse(key) || game_.KeepsInSave(key) || addOn.steps.size() >= kMostAddOnSteps) continue;
        AddOnStep step;
        step.key = key;
        step.value = menu_.ValueOf(key);
        addOn.steps.push_back(std::move(step));
    }
    if (addOn.steps.empty()) return Notify("Nothing is on: turn on what it should set first");
    std::string name;
    if (!game_.RequestText("Add-on name", name)) return;
    addOn.name = CleanName(name);
    if (addOn.name.empty()) addOn.name = "Add-on";
    Notify(KeepAddOn(addOn) ? addOn.name + " is in your add-ons" : "Couldn't save it in vicex\\addons");
}

void Trainer::StartAddOn(const std::string& name) {
    const auto found = std::find_if(addOns_.begin(), addOns_.end(), [&](const AddOn& a) { return a.name == name; });
    if (found == addOns_.end() || !InGameOrSay()) return;
    const bool saves = std::any_of(found->steps.begin(), found->steps.end(), [this](const AddOnStep& step) {
        return game_.KeepsInSave(step.kind == AddOnStep::Kind::Rule ? step.rule.key : step.key);
    });
    if (saves && (askedAddOn_ != name || nowMs_ - askedAddOnMs_ > kAskAgainMs)) {
        askedAddOn_ = name;
        askedAddOnMs_ = nowMs_;
        return menu_.Notify("This one changes your save: select it again to use it", nowMs_, kAskAgainMs);
    }
    askedAddOn_.clear();
    undo_.clear();
    running_ = *found;
    runningAt_ = 0;
    runningMissing_ = 0;
    runningNextMs_ = nowMs_;
    Notify(name + ": on its way");
}

void Trainer::StepAddOn() {
    if (running_.steps.empty() || nowMs_ < runningNextMs_ || !game_.InPlay() || game_.InScene()) return;
    if (runningAt_ >= running_.steps.size()) {
        const std::string name = running_.name;
        running_.steps.clear();
        Notify(runningMissing_ == 0 ? name + ": done"
                                    : name + ": done, but " + std::to_string(runningMissing_) + " of its options aren't here");
        return;
    }
    const AddOnStep step = running_.steps[runningAt_++];  // a copy: the page can be read again meanwhile
    runningNextMs_ = nowMs_ + kAddOnStepMs;
    switch (step.kind) {
        case AddOnStep::Kind::Wait: runningNextMs_ = nowMs_ + step.waitMs; break;
        case AddOnStep::Kind::Rule:
            if (!menu_.CanUseOption(step.rule.key) && menu_.ValueOf(step.rule.key).empty()) ++runningMissing_;
            else if (!AddRule(step.rule)) Notify("No free place for a rule: clear one first");
            break;
        case AddOnStep::Kind::Set: {
            const std::string before = Undoable(step.key) ? menu_.ValueOf(step.key) : std::string();
            const bool known = std::any_of(undo_.begin(), undo_.end(), [&](const auto& u) { return u.first == step.key; });
            const auto result = menu_.SetOption(step.key, step.value, nowMs_);
            if (result != Menu::SetTo::Done) ++runningMissing_;
            else if (!before.empty() && !known) undo_.emplace_back(step.key, before);
            break;
        }
    }
}

// ---------- Every frame, and the settings ----------

void Trainer::StepExtras() {
    if (rulesPage_ >= 0 && menu_.IsOpen() && menu_.CurrentPageId() == rulesPage_ &&
        (rulesShownFor_ != menu_.Favorites() || rulesLanguage_ != languageIndex_)) {
        ShowRule();
    }
    if (keysPage_ >= 0 && menu_.IsOpen() && menu_.CurrentPageId() == keysPage_) ListKeys();
    StepMoment();
    StepAddOn();
    if (autoTest_) autoTest_->Step(nowMs_);
}

void Trainer::LoadRules(const Settings& s) {
    for (std::size_t i = 0; i < rules_.size(); ++i) {
        rules_[i] = Rule{};
        ruleStates_[i] = RuleState{};
        ReadRule(s.GetString("rule." + std::to_string(i + 1), ""), rules_[i]);
    }
}

void Trainer::SaveRules(Settings& s) const {
    for (std::size_t i = 0; i < rules_.size(); ++i) {
        if (!rules_[i].Empty()) s.SetString("rule." + std::to_string(i + 1), WriteRule(rules_[i]));
    }
}

}  // namespace vicex
