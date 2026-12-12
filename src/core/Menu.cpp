#include "core/Menu.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <utility>

#include "core/Holo.h"
#include "core/Lang.h"
#include "core/LogoGeometry.h"
#include "core/ScaledCanvas.h"

namespace vicex {

namespace {

// Layout, as fractions of the screen. Tune these in game if something looks off.
constexpr float kX = 0.02f;                           // distance from the screen edge
constexpr float kY = 0.05f;                           // top edge of the header
constexpr float kWidth = 0.25f;
constexpr float kHeaderImageRatio = 128.0f / 512.0f;  // header image height / width
constexpr float kTabBarHeight = 0.034f;
constexpr float kRowHeight = 0.036f;
constexpr float kPadX = 0.009f;
constexpr float kTextScale = 0.36f;
constexpr float kTabTextScale = 0.32f;
constexpr float kTextOffsetY = 0.006f;  // from the top of a row to the top of its text
constexpr float kIconSize = 0.014f;     // icon height
constexpr float kToggleHeight = 0.016f;
constexpr float kScrollbarWidth = 0.0016f;
constexpr int kMaxVisibleRows = 12;
constexpr int kMaxSearchResults = 40;
constexpr float kOpenSlide = 0.03f;      // how far the menu slides in when opening
constexpr float kSubmenuSlide = 0.02f;   // how far a submenu list slides in
constexpr float kSelectedIndent = 0.004f;
constexpr float kHelpScale = 0.29f;      // help text under the options
constexpr float kHelpLineHeight = 0.021f;
constexpr int kHelpLines = 2;
constexpr float kHelpPadY = 0.007f;
constexpr float kStarSize = 0.011f;
constexpr float kTextHeightPerScale = 0.0675f;  // a label's height per unit of text scale, in screen heights
constexpr float kLayoutAspect = 16.0f / 9.0f;  // the screen the layout is for (see Menu::Draw)
constexpr float kValueShare = 0.55f;  // a choice's value takes at most this much of its row
constexpr float kLabelGap = 0.008f;   // between an option's name and what's on its right

using brand::Fade;
using brand::Rgba;

std::string Lower(std::string text) {
    for (char& c : text) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return text;
}

std::string Trim(const std::string& text) {
    std::size_t begin = 0;
    std::size_t end = text.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(text[begin]))) ++begin;
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1]))) --end;
    return text.substr(begin, end - begin);
}

// How many bytes the UTF-8 character starting with this byte takes.
std::size_t CharLength(unsigned char lead) {
    if (lead >= 0xF0) return 4;
    if (lead >= 0xE0) return 3;
    if (lead >= 0xC0) return 2;
    return 1;
}

// Chinese, Japanese and Korean characters, and their full-width punctuation:
// those scripts don't put spaces between words, so a line can break after any of them.
bool IsWideChar(unsigned char lead) { return lead >= 0xE3 && lead <= 0xEF; }

// The pieces a line can break between: words split at spaces, and each wide
// character on its own. spaceBefore says whether a space joins it to the last.
struct WrapWord {
    std::string text;
    bool spaceBefore = false;
};

std::vector<WrapWord> SplitWords(const std::string& text) {
    std::vector<WrapWord> words;
    WrapWord current;
    bool space = false;
    const auto flush = [&] {
        if (!current.text.empty()) words.push_back(std::move(current));
        current = {};
    };
    for (std::size_t i = 0; i < text.size();) {
        const auto lead = static_cast<unsigned char>(text[i]);
        const std::size_t length = std::min(CharLength(lead), text.size() - i);
        if (lead == ' ') {
            flush();
            space = true;
        } else if (IsWideChar(lead)) {
            flush();
            words.push_back({text.substr(i, length), space});
            space = false;
        } else {
            if (current.text.empty()) {
                current.spaceBefore = space;
                space = false;
            }
            current.text += text.substr(i, length);
        }
        i += length;
    }
    flush();
    return words;
}

// The line without its last word, or its last character when it has no space.
void DropLastPiece(std::string& line) {
    const std::size_t space = line.find_last_of(' ');
    if (space != std::string::npos) {
        line.resize(space);
        return;
    }
    std::size_t end = line.size();
    while (end > 0 && (static_cast<unsigned char>(line[end - 1]) & 0xC0) == 0x80) --end;
    line.resize(end > 0 ? end - 1 : 0);
}

// Splits text into lines no wider than width. Past maxLines, the last line
// ends with "...".
std::vector<std::string> WrapText(Canvas& game, const std::string& text, float scale, float width,
                                  int maxLines) {
    std::vector<std::string> lines;
    std::string line;
    bool cut = false;
    for (const WrapWord& word : SplitWords(text)) {
        const std::string candidate = line.empty() ? word.text : line + (word.spaceBefore ? " " : "") + word.text;
        if (line.empty() || game.MeasureLabel(candidate, scale) <= width) {
            line = candidate;
            continue;
        }
        lines.push_back(line);
        line = word.text;
        if (static_cast<int>(lines.size()) == maxLines) {
            cut = true;
            break;
        }
    }
    if (!cut) {
        if (!line.empty()) lines.push_back(line);
    } else {
        // More text than fits: shorten the last line and mark it.
        std::string& last = lines.back();
        while (!last.empty() && game.MeasureLabel(last + "...", scale) > width) DropLastPiece(last);
        last += "...";
    }
    return lines;
}

// The text, shortened with "..." to fit `width` (whole characters, found by
// halving, so a long value costs a few measurements, not one per letter).
std::string FitText(Canvas& game, const std::string& text, float scale, float width) {
    if (width <= 0.0f || text.empty()) return {};
    if (game.MeasureLabel(text, scale) <= width) return text;
    std::vector<std::size_t> ends;  // where each character ends (UTF-8)
    for (std::size_t i = 1; i <= text.size(); ++i) {
        if (i == text.size() || (static_cast<unsigned char>(text[i]) & 0xC0) != 0x80) ends.push_back(i);
    }
    std::size_t low = 0, high = ends.size();  // fits with `low` characters; not with `high`
    while (high - low > 1) {
        const std::size_t mid = (low + high) / 2;
        std::string candidate = text.substr(0, ends[mid - 1]);
        while (!candidate.empty() && candidate.back() == ' ') candidate.pop_back();
        if (game.MeasureLabel(candidate + "...", scale) <= width) {
            low = mid;
        } else {
            high = mid;
        }
    }
    if (low == 0) return game.MeasureLabel("...", scale) <= width ? "..." : std::string{};
    std::string fitted = text.substr(0, ends[low - 1]);
    while (!fitted.empty() && fitted.back() == ' ') fitted.pop_back();
    return fitted + "...";
}

// What the help line says when an option has no help of its own: how to use it.
std::string DefaultHelp(const MenuItem& item) {
    switch (item.type) {
        case ItemType::Submenu: return "Select to open";
        case ItemType::Toggle: return "Select to turn on or off";
        case ItemType::Choice:
            return item.onSelect ? "Left and right to pick, Select to apply" : "Left and right to change";
        case ItemType::Action: return {};
    }
    return {};
}

// A rounded switch made of three images: an outline, a fill that glows in the
// accent as it turns on, and a knob that slides across.
void DrawToggle(Canvas& game, float right, float rowY, float knob, Rgba accent, float alpha,
                float aspect) {
    const float height = kToggleHeight;
    const float width = 2.0f * height / aspect;
    const float x = right - width;
    const float y = rowY + (kRowHeight - height) / 2.0f;

    game.DrawIcon(Icon::ToggleFill, x, y, width, height, Fade(accent, alpha * knob * 0.55f));
    game.DrawIcon(Icon::ToggleTrack, x, y, width, height,
                  Fade(brand::Lerp(brand::kTextMuted, accent, knob), alpha));

    const float knobHeight = height * 0.62f;
    const float knobWidth = knobHeight / aspect;  // round on screen
    const float padX = (height - knobHeight) / 2.0f / aspect;
    const float knobX = x + padX + knob * (width - 2.0f * padX - knobWidth);
    game.DrawIcon(Icon::ToggleKnob, knobX, y + (height - knobHeight) / 2.0f, knobWidth, knobHeight,
                  Fade(brand::Lerp(brand::kTextIdle, brand::kText, knob), alpha));
}

void DrawRowIcon(Canvas& game, Icon icon, float right, float rowY, Rgba color, float aspect,
                 float rowHeight = kRowHeight) {
    const float height = kIconSize;
    const float width = height / aspect;  // square on screen
    game.DrawIcon(icon, right - width, rowY + (rowHeight - height) / 2.0f, width, height, color);
}

// ---------- Obsidian ----------

namespace ob {

// Layout, as fractions of the screen (sizes at 1280 x 720 in the comments).
constexpr float kWidth = 0.258f;                    // 330 px
constexpr float kHeaderRatio = 184.0f / 660.0f;     // header image height / width
constexpr float kHeadingHeight = 0.0556f;           // the page's name, 40 px
constexpr float kRowHeight = 0.0444f;               // 32 px
constexpr float kPadX = 0.0156f;                    // text inset, 20 px
constexpr float kPillInsetX = 0.0047f;              // the notice's bar, 6 px from its edge
constexpr float kPillRadius = 0.0097f;              // the notice's corners, 7 px, in screen heights
constexpr float kPanelRadius = 0.0167f;             // 12 px
constexpr float kAccentLine = 0.0014f;              // under the header, 1 px
constexpr float kTextScale = 0.36f;
constexpr float kTextOffsetY = 0.0101f;             // (32 px - the text) / 2
constexpr float kHeadingScale = 0.43f;
constexpr float kCountScale = 0.25f;
constexpr float kChipHeight = 0.025f;               // the counter's capsule, 18 px
constexpr float kChipPadX = 0.0055f;                // 7 px
constexpr float kLeadSize = 0.0236f;                // a section's icon, 17 px
constexpr float kLeadGap = 0.0109f;                 // from the icon to the name, 14 px
constexpr float kEdgeBar = 0.0023f;                 // the selection's bar on the panel's edge, 3 px
constexpr int kBandLayers = 16;                     // the selection's gradient, in steps
constexpr float kBandStep = 0.03f;                   // each step's opacity
constexpr float kHelpScale = 0.285f;
constexpr float kHelpLineHeight = 0.021f;
constexpr float kFooterPad = 0.0104f;               // 7.5 px
constexpr float kKeyHeight = 0.0222f;               // a key cap, 16 px
constexpr float kKeyPadX = 0.0039f;                 // 5 px
constexpr float kKeyRadius = 0.0042f;               // 3 px
constexpr float kKeyGap = 0.0035f;                  // from a key cap to what it does, 4.5 px
constexpr float kHintGap = 0.0117f;                 // between two keys, 15 px
constexpr float kKeyScale = 0.235f;
constexpr float kHintScale = 0.26f;
constexpr float kLogoCap = 0.4f;                    // the logo's capitals, as a share of the header height
constexpr float kLogoGap = 0.29f;                   // between the mark and the word, as a share of the capitals

// One quiet indigo for the panel, steps of white and lavender over it for
// the text. The section's color marks where you are: the line under the
// header, and the selection's gradient and edge.
constexpr Rgba kPanel{15, 18, 40, 236};  // a touch see-through, so the game shows faintly behind
constexpr Rgba kHeaderFallback{24, 28, 62, 255};
constexpr Rgba kSeparator{38, 42, 78, 255};
constexpr Rgba kLabel{172, 180, 213, 255};          // options that aren't selected, so the selected one leads
constexpr Rgba kHeading{238, 242, 255, 255};        // the page's name
constexpr Rgba kChip{255, 255, 255, 15};            // the counter's capsule
constexpr Rgba kLead{116, 124, 170, 255};           // section icons on rows that aren't selected
constexpr Rgba kValue{146, 154, 192, 255};          // values on rows that aren't selected
constexpr Rgba kArrow{82, 90, 132, 255};            // arrows on rows that aren't selected
constexpr Rgba kSwitchOn{143, 134, 255, 255};       // brand violet, whatever the section
constexpr Rgba kScrollThumb{91, 95, 168, 255};
constexpr Rgba kCount{132, 140, 180, 255};
constexpr Rgba kHelp{146, 157, 190, 255};
constexpr Rgba kKeyCap{255, 255, 255, 16};
constexpr Rgba kKeyText{188, 196, 226, 255};
constexpr Rgba kHint{100, 110, 148, 255};
constexpr Rgba kWhite{255, 255, 255, 255};
constexpr Rgba kHalo{184, 176, 255, 255};

// The keys in the footer: the key, then what it does. Moving needs no hint.
struct KeyHint {
    const char* key;
    const char* action;
};
constexpr KeyHint kKeyHints[] = {{"Enter", "Select"}, {"Backspace", "Back"}, {"F", "Favorite"}};

// The neon traces the X's outline once, clockwise from its top-left corner,
// lighting up ahead and fading out behind; then a pause.
constexpr double kNeonRunMs = 2200.0;
constexpr double kNeonRestMs = 2000.0;
constexpr int kNeonDots = 16;
constexpr float kNeonTrail = 0.2f;  // the trail's length, as a share of the outline

}  // namespace ob

// A rounded box: three rectangles and four quarter discs that never overlap,
// so it stays even when see-through. r is in screen heights.
void DrawRoundedBox(Canvas& game, float x, float y, float w, float h, float r, Rgba color, float aspect,
                    bool roundTop = true, bool roundBottom = true) {
    const float rx = r / aspect;
    const float top = roundTop ? r : 0.0f;
    const float bottom = roundBottom ? r : 0.0f;
    game.DrawBox(x + rx, y, w - 2.0f * rx, h, color);
    game.DrawBox(x, y + top, rx, h - top - bottom, color);
    game.DrawBox(x + w - rx, y + top, rx, h - top - bottom, color);
    if (roundTop) {
        game.DrawIcon(Icon::CornerTopLeft, x, y, rx, r, color);
        game.DrawIcon(Icon::CornerTopRight, x + w - rx, y, rx, r, color);
    }
    if (roundBottom) {
        game.DrawIcon(Icon::CornerBottomLeft, x, y + h - r, rx, r, color);
        game.DrawIcon(Icon::CornerBottomRight, x + w - rx, y + h - r, rx, r, color);
    }
}

// A hairline that is brightest in the middle and fades out towards both ends:
// a few centered layers, each one shorter, so it has no seams when see-through.
void DrawFadedLine(Canvas& game, float x, float y, float w, float h, Rgba color, float alpha) {
    constexpr int kLayers = 6;
    for (int i = 0; i < kLayers; ++i) {
        const float share = 1.0f - static_cast<float>(i) / static_cast<float>(kLayers);
        game.DrawBox(x + w * (1.0f - share) / 2.0f, y, w * share, h, Fade(color, alpha * 0.24f));
    }
}

// A switch: a filled track, brand violet when on, and a white knob.
void DrawObsidianToggle(Canvas& game, float right, float rowY, float knob, float alpha, float aspect) {
    const float height = kToggleHeight;
    const float width = 2.0f * height / aspect;
    const float x = right - width;
    const float y = rowY + (ob::kRowHeight - height) / 2.0f;
    const Rgba track = brand::Lerp(Fade(ob::kWhite, 0.16f), ob::kSwitchOn, knob);
    game.DrawIcon(Icon::ToggleFill, x, y, width, height, Fade(track, alpha));
    const float knobHeight = height * 0.62f;
    const float knobWidth = knobHeight / aspect;
    const float padX = (height - knobHeight) / 2.0f / aspect;
    const float knobX = x + padX + knob * (width - 2.0f * padX - knobWidth);
    game.DrawIcon(Icon::ToggleKnob, knobX, y + (height - knobHeight) / 2.0f, knobWidth, knobHeight,
                  Fade(ob::kWhite, alpha * (0.72f + 0.28f * knob)));
}

// The neon: dots of light that trace the X's outline, brightest at the head.
// The wordmark image sits at sx, sy with size sw, sh. Lengths are measured in
// screen heights, so the light moves at the same speed on every edge.
void DrawNeon(Canvas& game, float sx, float sy, float sw, float sh, double nowMs, float alpha, float aspect) {
    constexpr int n = logo::kOutlineCorners;
    float px[n];
    float py[n];
    float edge[n];
    float perimeter = 0.0f;
    for (int i = 0; i < n; ++i) {
        px[i] = sx + logo::kOutlineX[i] * sw;
        py[i] = sy + logo::kOutlineY[i] * sh;
    }
    for (int i = 0; i < n; ++i) {
        const int j = (i + 1) % n;
        edge[i] = std::hypot((px[j] - px[i]) * aspect, py[j] - py[i]);
        perimeter += edge[i];
    }
    const float trail = perimeter * ob::kNeonTrail;
    const double cycle = std::fmod(nowMs, ob::kNeonRunMs + ob::kNeonRestMs);
    // The head goes once around (0 to the perimeter), then on until its tail has left too.
    const float head = static_cast<float>(cycle / ob::kNeonRunMs) * (perimeter + trail);
    const float stroke = logo::kStroke * sh;
    for (int dot = 0; dot < ob::kNeonDots; ++dot) {
        float s = head - trail * static_cast<float>(dot) / static_cast<float>(ob::kNeonDots);
        if (s < 0.0f || s > perimeter) continue;
        int i = 0;
        while (i < n - 1 && s > edge[i]) s -= edge[i++];
        const int j = (i + 1) % n;
        const float t = edge[i] > 0.0f ? s / edge[i] : 0.0f;
        const float cx = brand::Lerp(px[i], px[j], t);
        const float cy = brand::Lerp(py[i], py[j], t);
        const float fade = std::pow(1.0f - static_cast<float>(dot) / static_cast<float>(ob::kNeonDots), 1.4f) * alpha;
        const float halo = stroke * 1.6f;
        game.DrawIcon(Icon::Glow, cx - halo / aspect / 2.0f, cy - halo / 2.0f, halo / aspect, halo, Fade(ob::kHalo, fade * 0.8f));
        const float core = stroke * (dot == 0 ? 0.6f : 0.42f);
        game.DrawIcon(Icon::Glow, cx - core / aspect / 2.0f, cy - core / 2.0f, core / aspect, core, Fade(ob::kWhite, fade));
    }
}

}  // namespace

Menu::Menu() { stack_.push_back(Level{}); }

// ---------- Building ----------

int Menu::AddPage(const std::string& title, brand::Rgba accent) {
    pages_.push_back(Page{title, accent, {}});
    return static_cast<int>(pages_.size()) - 1;
}

MenuItem& Menu::AddItem(int page, MenuItem item) {
    Page& target = pages_.at(static_cast<std::size_t>(page));
    // A stable name for favorites, recents and help: "Page/Label" — or the
    // page's key prefix when it has one (sub-pages keep the top page's keys).
    if (item.key.empty()) {
        item.key = (target.keyPrefix.empty() ? target.title : target.keyPrefix) + "/" + item.label;
    }
    target.items.push_back(std::move(item));
    return target.items.back();
}

MenuItem& Menu::AddSubmenu(int page, const std::string& label, int target) {
    MenuItem item;
    item.type = ItemType::Submenu;
    item.label = label;
    item.target = target;
    item.icon = Icon::Chevron;
    return AddItem(page, std::move(item));
}

MenuItem& Menu::AddAction(int page, const std::string& label, std::function<void()> onSelect) {
    MenuItem item;
    item.type = ItemType::Action;
    item.label = label;
    item.onSelect = std::move(onSelect);
    return AddItem(page, std::move(item));
}

MenuItem& Menu::AddToggle(int page, const std::string& label, bool* value,
                          std::function<void(bool)> onToggle) {
    MenuItem item;
    item.type = ItemType::Toggle;
    item.label = label;
    item.value = value;
    item.onToggle = std::move(onToggle);
    item.knob.Snap(value != nullptr && *value ? 1.0f : 0.0f);
    return AddItem(page, std::move(item));
}

MenuItem& Menu::AddChoice(int page, const std::string& label, std::vector<std::string> options,
                          int* index, std::function<void(int)> onChange,
                          std::function<void()> onSelect) {
    MenuItem item;
    item.type = ItemType::Choice;
    item.label = label;
    item.options = std::move(options);
    item.index = index;
    item.onChange = std::move(onChange);
    item.onSelect = std::move(onSelect);
    return AddItem(page, std::move(item));
}

bool Menu::SetHelp(const std::string& key, const std::string& help) {
    for (auto& page : pages_) {
        for (auto& item : page.items) {
            if (item.key == key) {
                item.help = help;
                return true;
            }
        }
    }
    return false;
}

bool Menu::SetChoices(const std::string& key, std::vector<std::string> options) {
    if (options.empty()) options.emplace_back("-");
    bool found = false;
    // Every copy of it: its page and the favorites, recent and search pages.
    for (auto& page : pages_) {
        for (auto& item : page.items) {
            if (item.key != key || item.type != ItemType::Choice) continue;
            item.options = options;
            if (item.index != nullptr && (*item.index < 0 || *item.index >= static_cast<int>(options.size()))) {
                *item.index = 0;
            }
            found = true;
        }
    }
    return found;
}

int Menu::RemoveUnsupported(const std::function<bool(const std::string& key)>& supported) {
    int removed = 0;
    for (std::size_t p = 0; p < pages_.size(); ++p) {
        if (IsDynamicPage(static_cast<int>(p))) continue;
        auto& items = pages_[p].items;
        // Submenu rows stay: the second pass drops the ones whose page ends
        // up empty anyway, and a row with any supported option inside is fine.
        const auto end = std::remove_if(items.begin(), items.end(), [&](const MenuItem& item) {
            return item.type != ItemType::Submenu && !supported(item.key);
        });
        removed += static_cast<int>(items.end() - end);
        items.erase(end, items.end());
    }
    // A submenu whose page is empty would open onto nothing. Removing one can
    // empty its parent page too, so repeat until nothing changes. Search,
    // Favorites and Recent fill themselves when opened, so they stay.
    for (bool changed = true; changed;) {
        changed = false;
        for (auto& page : pages_) {
            const auto end = std::remove_if(page.items.begin(), page.items.end(), [&](const MenuItem& item) {
                return item.type == ItemType::Submenu && !IsDynamicPage(item.target) &&
                       pages_[static_cast<std::size_t>(item.target)].items.empty();
            });
            if (end == page.items.end()) continue;
            removed += static_cast<int>(page.items.end() - end);
            page.items.erase(end, page.items.end());
            changed = true;
        }
    }
    const auto missing = [this](const std::string& key) { return FindItem(key) == nullptr; };
    favorites_.erase(std::remove_if(favorites_.begin(), favorites_.end(), missing), favorites_.end());
    recent_.erase(std::remove_if(recent_.begin(), recent_.end(), missing), recent_.end());
    // Removed items can leave a level's selection past the page's end.
    for (Level& level : stack_) {
        const int count = static_cast<int>(pages_[static_cast<std::size_t>(level.page)].items.size());
        level.selected = std::clamp(level.selected, 0, std::max(0, count - 1));
    }
    return removed;
}

bool Menu::IsDynamicPage(int page) const {
    return page == searchPage_ || page == favoritesPage_ || page == recentPage_;
}

const MenuItem* Menu::FindItem(const std::string& key) const {
    for (std::size_t p = 0; p < pages_.size(); ++p) {
        if (IsDynamicPage(static_cast<int>(p))) continue;
        for (const auto& item : pages_[p].items) {
            if (item.key == key) return &item;
        }
    }
    return nullptr;
}

const MenuItem* Menu::SelectedItem() const {
    if (pages_.empty()) return nullptr;
    const Level& level = stack_.back();
    const auto& items = pages_[static_cast<std::size_t>(level.page)].items;
    if (items.empty()) return nullptr;
    const int index = std::clamp(level.selected, 0, static_cast<int>(items.size()) - 1);
    return &items[static_cast<std::size_t>(index)];
}

// ---------- Search ----------

int Menu::ShowSearchResults(const std::string& query, double nowMs) {
    if (searchPage_ < 0 || searchPage_ >= static_cast<int>(pages_.size())) return 0;
    const std::string shown = Trim(query);
    const std::string needle = Lower(shown);
    Page& results = pages_[static_cast<std::size_t>(searchPage_)];
    results.items.clear();
    results.title = "Search: " + (shown.size() > 16 ? shown.substr(0, 16) + "..." : shown);

    int found = 0;
    for (std::size_t p = 0; p < pages_.size() && !needle.empty() && found < kMaxSearchResults; ++p) {
        if (IsDynamicPage(static_cast<int>(p))) continue;
        for (const MenuItem& item : pages_[p].items) {
            if (!item.searchable) continue;
            // The English name or the one shown in the menu's language.
            bool match = Lower(item.label).find(needle) != std::string::npos ||
                         Lower(lang::Tr(item.label)).find(needle) != std::string::npos;
            int matchingOption = -1;
            if (!match && item.type == ItemType::Choice) {
                for (std::size_t o = 0; o < item.options.size(); ++o) {
                    if (Lower(item.options[o]).find(needle) != std::string::npos ||
                        Lower(lang::Tr(item.options[o])).find(needle) != std::string::npos) {
                        matchingOption = static_cast<int>(o);
                        break;
                    }
                }
            }
            if (!match && matchingOption < 0) continue;

            // Pre-pick the option that matched, like "Adder" in the Super row. Only
            // for choices that don't change the game when moved, so nothing happens
            // until the player presses Select.
            if (matchingOption >= 0 && item.index != nullptr && !item.onChange) {
                *item.index = matchingOption;
            }
            // A copy shares the original's callbacks and values, so it behaves the same.
            results.items.push_back(item);
            if (++found >= kMaxSearchResults) break;
        }
    }

    if (found == 0) {
        MenuItem none;
        none.label = "No matches";
        none.help = "Try a shorter word, like \"car\" or \"time\"";
        none.searchable = false;
        results.items.push_back(std::move(none));
    }
    OpenPage(searchPage_, nowMs);
    return found;
}

// ---------- Favorites and recent options ----------

void Menu::EnableQuickAccess(int favoritesPage, int recentPage) {
    favoritesPage_ = favoritesPage;
    recentPage_ = recentPage;
}

void Menu::SetFavorites(std::vector<std::string> keys) {
    favorites_.clear();
    for (auto& key : keys) {
        if (!key.empty() && !IsFavorite(key) && static_cast<int>(favorites_.size()) < kMaxFavorites) {
            favorites_.push_back(std::move(key));
        }
    }
}

void Menu::SetRecent(std::vector<std::string> keys) {
    recent_.clear();
    for (auto& key : keys) {
        if (key.empty() || std::find(recent_.begin(), recent_.end(), key) != recent_.end()) continue;
        if (static_cast<int>(recent_.size()) >= kMaxRecent) break;
        recent_.push_back(std::move(key));
    }
}

bool Menu::IsFavorite(const std::string& key) const {
    return !key.empty() && std::find(favorites_.begin(), favorites_.end(), key) != favorites_.end();
}

void Menu::RebuildQuickPage(int page) {
    if (page < 0 || page >= static_cast<int>(pages_.size()) ||
        (page != favoritesPage_ && page != recentPage_)) return;
    Page& target = pages_[static_cast<std::size_t>(page)];
    target.items.clear();
    const bool favorites = page == favoritesPage_;
    auto& keys = favorites ? favorites_ : recent_;
    // Options can disappear between versions; forget the ones that did.
    keys.erase(std::remove_if(keys.begin(), keys.end(),
                              [this](const std::string& key) { return FindItem(key) == nullptr; }),
               keys.end());
    for (const auto& key : keys) target.items.push_back(*FindItem(key));
    if (target.items.empty()) {
        // Empty state: say what the page is for and how to fill it.
        MenuItem empty;
        empty.label = favorites ? "No favorites yet" : "Nothing used yet";
        empty.help = favorites ? "Press F (X on a gamepad) on any option to pin it here"
                               : "Options you use will show up here";
        empty.searchable = false;
        target.items.push_back(std::move(empty));
    }
}

void Menu::Remember(const std::string& key) {
    if (key.empty()) return;
    recent_.erase(std::remove(recent_.begin(), recent_.end(), key), recent_.end());
    recent_.insert(recent_.begin(), key);
    if (static_cast<int>(recent_.size()) > kMaxRecent) recent_.resize(static_cast<std::size_t>(kMaxRecent));
}

bool Menu::UseFavorite(std::size_t n, double nowMs) {
    if (n >= favorites_.size()) return false;
    const MenuItem* found = FindItem(favorites_[n]);
    if (found == nullptr) return false;
    // A copy: a callback may rebuild the page the item lives on.
    const MenuItem item = *found;
    switch (item.type) {
        case ItemType::Action:
        case ItemType::Choice:
            if (!item.onSelect) return false;
            item.onSelect();
            if (sound) sound(UiSound::Select);
            return true;
        case ItemType::Toggle: {
            if (item.value == nullptr) return false;
            *item.value = !*item.value;
            const bool on = *item.value;
            if (sound) sound(on ? UiSound::ToggleOn : UiSound::ToggleOff);
            if (item.onToggle) {
                item.onToggle(on);
            } else {
                Notify(item.label + (on ? ": on" : ": off"), nowMs);
            }
            return true;
        }
        case ItemType::Submenu:
            return false;
    }
    return false;
}

void Menu::ToggleFavorite(double nowMs) {
    const MenuItem* item = SelectedItem();
    if (item == nullptr || item->key.empty() || !item->searchable) {
        Notify("This option can't be a favorite", nowMs);
        return;
    }
    const std::string key = item->key;
    const std::string label = item->label;
    favorites_.erase(std::remove_if(favorites_.begin(), favorites_.end(),
                                    [this](const std::string& k) { return FindItem(k) == nullptr; }),
                     favorites_.end());
    const auto it = std::find(favorites_.begin(), favorites_.end(), key);
    if (it != favorites_.end()) {
        favorites_.erase(it);
        Notify(label + " removed from favorites", nowMs);
    } else if (static_cast<int>(favorites_.size()) >= kMaxFavorites) {
        Notify("Favorites are full. Remove one first", nowMs);
        return;
    } else {
        favorites_.push_back(key);
        Notify(label + " added to favorites", nowMs);
        if (sound) sound(UiSound::Select);
    }

    // On the favorites page itself, the list changes under the cursor.
    if (stack_.back().page == favoritesPage_) {
        RebuildQuickPage(favoritesPage_);
        Level& level = stack_.back();
        const int count = static_cast<int>(CurrentPage().items.size());
        level.selected = std::clamp(level.selected, 0, std::max(0, count - 1));
        highlight_.Snap(static_cast<float>(level.selected));
    }
}

// ---------- Navigation ----------

bool Menu::IsVisible() const { return open_ || openAnim_.Value() > 0.001f; }

void Menu::HandleAction(Action action, double nowMs) {
    if (action == Action::ToggleMenu) {
        SetOpen(!open_, nowMs);
        return;
    }
    if (!open_ || pages_.empty()) return;

    switch (action) {
        case Action::Up: Move(-1, nowMs); break;
        case Action::Down: Move(1, nowMs); break;
        case Action::Left: Change(-1); break;
        case Action::Right: Change(1); break;
        case Action::Select: Select(nowMs); break;
        case Action::Back: Back(nowMs); break;
        case Action::Favorite: ToggleFavorite(nowMs); break;
        case Action::ToggleMenu: break;
    }
}

void Menu::Notify(const std::string& text, double nowMs) {
    toast_ = text;
    toastStartMs_ = nowMs;
    announcements_.push_back(text);
}

void Menu::AnnounceSelection(const std::string& prefix) {
    const MenuItem* item = SelectedItem();
    if (item == nullptr) return;
    std::string text = prefix + item->label;
    switch (item->type) {
        case ItemType::Toggle:
            text += item->value != nullptr && *item->value ? ", on" : ", off";
            break;
        case ItemType::Choice:
            if (item->index != nullptr && !item->options.empty()) {
                const int option = std::clamp(*item->index, 0, static_cast<int>(item->options.size()) - 1);
                text += ", " + item->options[static_cast<std::size_t>(option)];
            }
            break;
        case ItemType::Submenu:
            text += ", submenu";
            break;
        case ItemType::Action:
            break;
    }
    if (IsFavorite(item->key)) text += ", favorite";
    const int count = static_cast<int>(pages_[static_cast<std::size_t>(stack_.back().page)].items.size());
    text += ", " + std::to_string(stack_.back().selected + 1) + " of " + std::to_string(count);
    if (!item->help.empty()) text += ". " + item->help;
    announcements_.push_back(text);
}

void Menu::SetOpen(bool open, double nowMs) {
    open_ = open;
    openAnim_.SetTarget(open ? 1.0f : 0.0f, nowMs, brand::kOpenMs);
    if (sound) sound(open ? UiSound::Select : UiSound::Back);
    if (open) {
        AnnounceSelection("ViceX menu, " + CurrentPage().title + ". ");
    } else {
        announcements_.push_back("Menu closed");
    }
}

void Menu::OpenPage(int page, double nowMs) {
    if (page < 0 || page >= static_cast<int>(pages_.size())) return;
    RebuildQuickPage(page);
    if (stack_.back().page == page) {
        stack_.back().selected = 0;  // already there: start from the top again
    } else {
        stack_.push_back(Level{page, 0});
    }
    highlight_.Snap(0.0f);
    scrollTop_ = 0;
    StartSlide(1, nowMs);
    AnnounceSelection(CurrentPage().title + ". ");
}

void Menu::Move(int delta, double nowMs) {
    const auto& items = CurrentPage().items;
    if (items.empty()) return;
    const int count = static_cast<int>(items.size());
    Level& level = stack_.back();
    level.selected = (level.selected + delta + count) % count;
    if (sound) sound(UiSound::Navigate);

    // Wrapping from the last row to the first jumps instead of sliding past every row.
    const bool wrapped = std::fabs(highlight_.Target() - static_cast<float>(level.selected)) > 1.5f;
    if (wrapped) {
        highlight_.Snap(static_cast<float>(level.selected));
    } else {
        highlight_.SetTarget(static_cast<float>(level.selected), nowMs, brand::kHighlightSlideMs);
    }
    AnnounceSelection();
}

void Menu::Change(int delta) {
    auto& items = CurrentPage().items;
    if (items.empty()) return;
    MenuItem& item = items[static_cast<std::size_t>(stack_.back().selected)];
    if (item.type != ItemType::Choice || item.index == nullptr || item.options.empty()) return;

    const int count = static_cast<int>(item.options.size());
    *item.index = std::clamp(*item.index, 0, count - 1);
    *item.index = (*item.index + delta + count) % count;
    if (sound) sound(UiSound::Navigate);
    const std::string key = item.key;
    // Choices that act as soon as they change (time, weather, paint) count as used.
    if (item.onChange) {
        if (trace) trace(key + " = " + item.options[static_cast<std::size_t>(*item.index)]);
        const auto onChange = item.onChange;
        onChange(*item.index);
        Remember(key);
    }
    AnnounceSelection();
}

void Menu::Select(double nowMs) {
    auto& items = CurrentPage().items;
    if (items.empty()) return;
    MenuItem& item = items[static_cast<std::size_t>(stack_.back().selected)];
    // Copy what's needed first: callbacks may rebuild this page (search does).
    const std::string key = item.key;

    switch (item.type) {
        case ItemType::Submenu:
            if (item.target >= 0 && item.target < static_cast<int>(pages_.size())) {
                OpenPage(item.target, nowMs);
                if (sound) sound(UiSound::Select);
            }
            break;
        case ItemType::Action:
            if (item.onSelect) {
                if (trace) trace(key);
                const auto action = item.onSelect;
                action();
                if (sound) sound(UiSound::Select);
                if (item.searchable) Remember(key);
            }
            break;
        case ItemType::Toggle:
            if (item.value != nullptr) {
                *item.value = !*item.value;
                const bool on = *item.value;
                if (sound) sound(on ? UiSound::ToggleOn : UiSound::ToggleOff);
                const std::string spoken = item.label + (on ? ", on" : ", off");
                const std::size_t before = announcements_.size();
                if (trace) trace(key + (on ? " on" : " off"));
                if (item.onToggle) {
                    const auto onToggle = item.onToggle;
                    onToggle(on);
                }
                // Most toggles show a notification, which is also read out.
                // Announce the new state only for the ones that don't.
                if (announcements_.size() == before) announcements_.push_back(spoken);
                Remember(key);
            }
            break;
        case ItemType::Choice:
            if (item.onSelect) {
                if (trace) trace(key + " = " + (item.index != nullptr && *item.index >= 0 &&
                                                        *item.index < static_cast<int>(item.options.size())
                                                    ? item.options[static_cast<std::size_t>(*item.index)]
                                                    : std::string("?")));
                const auto onSelect = item.onSelect;
                onSelect();
                if (sound) sound(UiSound::Select);
                Remember(key);
            } else {
                Change(1);
            }
            break;
    }
}

void Menu::Back(double nowMs) {
    if (sound) sound(UiSound::Back);
    if (stack_.size() > 1) {
        stack_.pop_back();
        highlight_.Snap(static_cast<float>(stack_.back().selected));
        StartSlide(-1, nowMs);
        AnnounceSelection(CurrentPage().title + ". ");
    } else {
        SetOpen(false, nowMs);
    }
}

void Menu::StartSlide(int direction, double nowMs) {
    slideDirection_ = direction;
    slide_.Snap(1.0f);
    slide_.SetTarget(0.0f, nowMs, brand::kSubmenuSlideMs);
}

brand::Rgba Menu::TargetAccent(double nowMs) const {
    if (chase) {
        const bool red = static_cast<long long>(nowMs / brand::kChaseFlashMs) % 2 == 0;
        return red ? brand::kChaseRed : brand::kChaseBlue;
    }
    if (accentMode == AccentMode::Fixed) return fixedAccent;
    if (pages_.empty()) return brand::kAccent;

    // Reactive: on the main menu the accent previews the highlighted category.
    const Level& level = stack_.back();
    const Page& page = pages_[static_cast<std::size_t>(level.page)];
    if (level.page == 0 && !page.items.empty()) {
        const int selected = std::clamp(level.selected, 0, static_cast<int>(page.items.size()) - 1);
        const MenuItem& item = page.items[static_cast<std::size_t>(selected)];
        if (item.type == ItemType::Submenu && item.target >= 0 &&
            item.target < static_cast<int>(pages_.size())) {
            return pages_[static_cast<std::size_t>(item.target)].accent;
        }
    }
    return page.accent;
}

// ---------- Drawing ----------

// The strip under the header: the page title, glowing, with a short accent
// underline, and the position counter on the right.
void Menu::DrawTabBar(Canvas& game, float x, float y, const Page& page, int selected, int count,
                      brand::Rgba accent, float alpha) {
    game.DrawBox(x, y, kWidth, kTabBarHeight, Fade(Rgba{0, 0, 0, 255}, alpha * 0.22f));

    const float textY = y + 0.0075f;
    const std::string title = lang::Tr(page.title);
    holo::DrawLabel(game, style, title, x + kPadX, textY, kTabTextScale, Fade(brand::kText, alpha),
                    TextAlign::Left, x + kWidth * 0.75f);
    const float underline = std::min(kWidth * 0.7f, game.MeasureLabel(title, kTabTextScale));
    game.DrawBox(x + kPadX, y + kTabBarHeight - 0.0045f, underline, 0.0018f, Fade(accent, alpha));

    if (count > 0) {
        const float right = x + kWidth - kPadX;
        game.DrawLabel(std::to_string(selected + 1) + " / " + std::to_string(count), right, textY,
                       kTabTextScale, Fade(brand::kTextMuted, alpha), TextAlign::Right, right);
    }
}

void Menu::Draw(IGame& game, double nowMs) {
    openAnim_.Update(nowMs);
    highlight_.Update(nowMs);
    slide_.Update(nowMs);
    accent_.SetTarget(TargetAccent(nowMs), nowMs, chase ? brand::kChaseFadeMs : brand::kColorFadeMs);
    accent_.Update(nowMs);

    // Laid out at full size on a 16:9 screen, then scaled around the menu's
    // top corner on the screen's edge (so every size starts in the same
    // place) and stretched to the real screen's shape: its text is sized by
    // the screen's height, so the rows keep the room it needs.
    const float screenAspect = game.AspectRatio();
    float xScale = screenAspect > 0.1f ? kLayoutAspect / screenAspect : 1.0f;
    const float widest = std::max(ob::kWidth, kWidth) * std::max(scale, 0.1f);
    xScale = std::clamp(xScale, 0.2f, (1.0f - 2.0f * kX) / widest);  // never wider than the screen
    ScaledCanvas canvas(game, rightSide ? 1.0f - kX : kX, kY, scale, xScale);
    const float aspect = canvas.AspectRatio();
    float bottom = kY;  // where the notification goes
    if (IsVisible() && !pages_.empty()) {
        if (open_) game.BlockGameInputThisFrame();
        bottom = look == MenuLook::Obsidian ? DrawObsidian(canvas, nowMs, aspect) : DrawHologram(canvas, nowMs, aspect);
    }
    DrawToast(canvas, nowMs, bottom, aspect);

    // Screen readers: everything that changed this frame, in one message.
    if (!announcements_.empty()) {
        std::string text;
        for (const auto& line : announcements_) {
            if (!text.empty()) text += ". ";
            text += line;
        }
        announcements_.clear();
        game.Announce(text);
    }
}

int Menu::PrepareRows(double nowMs) {
    Page& page = CurrentPage();
    for (auto& item : page.items) {
        if (item.type == ItemType::Toggle && item.value != nullptr) {
            item.knob.SetTarget(*item.value ? 1.0f : 0.0f, nowMs, brand::kToggleMs);
            item.knob.Update(nowMs);
        }
    }
    const int count = static_cast<int>(page.items.size());
    const int selected = stack_.back().selected;
    const int visible = std::min(count, kMaxVisibleRows);
    if (selected < scrollTop_) scrollTop_ = selected;
    if (selected >= scrollTop_ + visible) scrollTop_ = selected - visible + 1;
    scrollTop_ = std::clamp(scrollTop_, 0, std::max(0, count - visible));
    return visible;
}

float Menu::DrawHologram(Canvas& game, double nowMs, float aspect) {
    const float open = openAnim_.Value();
    // Materializes with a flicker when opening; fades smoothly when closing.
    const float alpha = open * holo::Flicker(style, nowMs, open_ ? open : 1.0f);
    // Slides in from the nearest screen edge.
    const float baseX = rightSide ? 1.0f - kX - kWidth : kX;
    const float x = baseX + (rightSide ? 1.0f : -1.0f) * (1.0f - open) * kOpenSlide;
    const Rgba accent = accent_.Value();
    float y = kY;

    // Header: the image carries its own glass, glow and corner marks.
    const float headerHeight = kWidth * kHeaderImageRatio * aspect;
    if (!game.DrawHeaderImage(Header::Hologram, x, y, kWidth, headerHeight, Fade(style.headerTint, alpha))) {
        game.DrawBox(x, y, kWidth, headerHeight, Fade(style.Glass(), alpha));
        holo::DrawLabel(game, style, "ViceX", x + kWidth / 2.0f, y + headerHeight * 0.22f, 0.9f,
                        Fade(brand::kText, alpha), TextAlign::Center, x + kWidth);
    }
    y += headerHeight;

    Page& page = CurrentPage();
    const int count = static_cast<int>(page.items.size());
    const int selected = stack_.back().selected;
    const int visible = PrepareRows(nowMs);
    const bool scrolls = count > visible;
    const float listHeight = static_cast<float>(visible) * kRowHeight;
    // The help footer keeps its size while moving between options, so the
    // menu does not jump.
    const float helpHeight = showHelp ? kHelpPadY * 2.0f + kHelpLineHeight * kHelpLines : 0.0f;
    const float panelTop = y;
    const float panelHeight = kTabBarHeight + listHeight + helpHeight;

    // Glass panel behind the tab bar and the rows, with a glowing seam
    // under the header in the accent color.
    game.DrawBox(x, panelTop, kWidth, panelHeight, Fade(style.Glass(), alpha));
    game.DrawBox(x, panelTop, kWidth, holo::kLine * 1.5f, Fade(accent, alpha));
    game.DrawBox(x, panelTop + holo::kLine * 1.5f, kWidth, holo::kLine * 2.0f, Fade(accent, alpha * 0.25f));

    DrawTabBar(game, x, y, page, selected, count, accent, alpha);
    y += kTabBarHeight;

    // Selection: a soft accent glow with a bright bar on the left edge.
    if (visible > 0) {
        const float row = std::clamp(highlight_.Value() - static_cast<float>(scrollTop_), 0.0f,
                                     static_cast<float>(visible - 1));
        const float rowY = y + row * kRowHeight;
        game.DrawBox(x, rowY, kWidth, kRowHeight, Fade(accent, alpha * 0.26f * style.glow));
        game.DrawBox(x, rowY, kWidth, holo::kLine, Fade(accent, alpha * 0.6f * style.glow));
        game.DrawBox(x, rowY + kRowHeight - holo::kLine, kWidth, holo::kLine, Fade(accent, alpha * 0.6f * style.glow));
        game.DrawBox(x, rowY, 0.0028f, kRowHeight, Fade(accent, alpha));
    }

    const float slide = slide_.Value();
    const float listAlpha = alpha * (1.0f - slide);
    const float listX = x + slide * kSubmenuSlide * static_cast<float>(slideDirection_);
    const float right = listX + kWidth - kPadX - (scrolls ? 0.004f : 0.0f);

    for (int row = 0; row < visible; ++row) {
        const int i = scrollTop_ + row;
        const MenuItem& item = page.items[static_cast<std::size_t>(i)];
        const std::string label = lang::Tr(item.label);
        const float rowY = y + static_cast<float>(row) * kRowHeight;
        // 1 on the highlighted row, fading to 0 one row away, so the label
        // color and indent follow the highlight as it slides.
        const float nearness =
            std::max(0.0f, 1.0f - std::fabs(highlight_.Value() - static_cast<float>(i)));
        const bool isSelected = i == selected;
        const Rgba textColor = Fade(brand::Lerp(brand::kTextIdle, brand::kText, nearness), listAlpha);
        const float textY = rowY + kTextOffsetY;
        const float labelX = listX + kPadX + 0.002f + nearness * kSelectedIndent;

        // Faint line between rows.
        if (row + 1 < visible) {
            game.DrawBox(listX + kPadX, rowY + kRowHeight - holo::kLine * 0.5f, kWidth - 2.0f * kPadX,
                         holo::kLine * 0.6f, Fade(style.tint, listAlpha * 0.08f));
        }

        // What the row shows on its right comes first: its name ends before it.
        const float arrowWidth = kIconSize / aspect;
        const float gap = 0.003f;
        std::string value;
        float rightWidth = 0.0f;
        switch (item.type) {
            case ItemType::Submenu:
            case ItemType::Action:
                if (item.icon != Icon::None) rightWidth = kIconSize / aspect;
                break;
            case ItemType::Choice:
                if (item.index != nullptr && !item.options.empty()) {
                    const int option = std::clamp(*item.index, 0, static_cast<int>(item.options.size()) - 1);
                    const float arrows = isSelected ? 2.0f * (arrowWidth + gap) : 0.0f;
                    value = FitText(game, lang::Tr(item.options[static_cast<std::size_t>(option)]), kTextScale,
                                    (right - labelX) * kValueShare - arrows);
                    rightWidth = game.MeasureLabel(value, kTextScale) + arrows;
                }
                break;
            case ItemType::Toggle:
                rightWidth = 2.0f * kToggleHeight / aspect;
                break;
        }
        const bool favorite = IsFavorite(item.key);
        const float starRoom = favorite ? kStarSize / aspect + 0.004f : 0.0f;
        const float labelRight =
            std::max(labelX, right - rightWidth - (rightWidth > 0.0f ? kLabelGap : 0.0f) - starRoom);

        if (isSelected) {
            holo::DrawLabel(game, style, label, labelX, textY, kTextScale, textColor, TextAlign::Left, labelRight);
        } else {
            game.DrawLabel(label, labelX, textY, kTextScale, textColor, TextAlign::Left, labelRight);
        }

        // A small gold star after the label marks a favorite.
        if (favorite) {
            const float starX = std::min(labelX + game.MeasureLabel(label, kTextScale), labelRight) + 0.004f;
            game.DrawIcon(Icon::Star, starX, rowY + (kRowHeight - kStarSize) / 2.0f, kStarSize / aspect,
                          kStarSize, Fade(brand::kFavorites, listAlpha * (0.75f + 0.25f * nearness)));
        }

        switch (item.type) {
            case ItemType::Submenu:
            case ItemType::Action:
                if (item.icon != Icon::None) DrawRowIcon(game, item.icon, right, rowY, textColor, aspect);
                break;
            case ItemType::Choice: {
                if (value.empty()) break;
                if (!isSelected) {
                    // Quiet value only; arrows appear when the row is selected.
                    game.DrawLabel(value, right, textY, kTextScale,
                                   Fade(brand::kTextMuted, listAlpha), TextAlign::Right, right);
                    break;
                }
                const float valueRight = right - arrowWidth - gap;
                const float valueWidth = game.MeasureLabel(value, kTextScale);
                game.DrawLabel(value, valueRight, textY, kTextScale, textColor, TextAlign::Right, valueRight);
                DrawRowIcon(game, Icon::ArrowLeft, valueRight - valueWidth - gap, rowY, Fade(accent, listAlpha), aspect);
                DrawRowIcon(game, Icon::Chevron, right, rowY, Fade(accent, listAlpha), aspect);
                break;
            }
            case ItemType::Toggle:
                DrawToggle(game, right, rowY, item.knob.Value(), accent, listAlpha, aspect);
                break;
        }
    }

    // Scrollbar: a thin line of light, when there are more options than fit.
    if (scrolls) {
        const float trackX = x + kWidth - kScrollbarWidth - 0.0025f;
        game.DrawBox(trackX, y, kScrollbarWidth, listHeight, Fade(style.tint, alpha * 0.15f));
        const float thumbHeight = listHeight * static_cast<float>(visible) / static_cast<float>(count);
        const float thumbY = y + listHeight * static_cast<float>(scrollTop_) / static_cast<float>(count);
        game.DrawBox(trackX, thumbY, kScrollbarWidth, thumbHeight, Fade(brand::kHoloBright, alpha * 0.9f));
    }

    // Help footer: what the selected option does, in quiet text.
    if (showHelp) {
        const float helpTop = y + listHeight;
        game.DrawBox(x + kPadX, helpTop, kWidth - 2.0f * kPadX, holo::kLine,
                     Fade(style.tint, alpha * 0.18f));
        if (const MenuItem* item = SelectedItem()) {
            const std::string help = lang::Tr(item->help.empty() ? DefaultHelp(*item) : item->help);
            const float textWidth = kWidth - 2.0f * kPadX - 0.004f;
            const auto lines = WrapText(game, help, kHelpScale, textWidth, kHelpLines);
            for (std::size_t l = 0; l < lines.size(); ++l) {
                game.DrawLabel(lines[l], x + kPadX + 0.002f,
                               helpTop + kHelpPadY + static_cast<float>(l) * kHelpLineHeight, kHelpScale,
                               Fade(brand::kTextMuted, listAlpha), TextAlign::Left, x + kWidth - kPadX);
            }
        }
    }

    // Scanlines and a passing band of light over the panel, then the
    // glowing edge and the corner marks around the whole menu.
    holo::DrawScan(game, style, x, panelTop, kWidth, panelHeight, alpha, nowMs);
    const float menuHeight = (y + listHeight + helpHeight) - kY;
    holo::DrawFrame(game, style, x, kY, kWidth, menuHeight, alpha, aspect);
    holo::DrawBrackets(game, style, x, kY, kWidth, menuHeight, accent, alpha, aspect);

    // While opening, a line of light sweeps down as the menu materializes.
    if (open_ && open < 0.999f) {
        const float beamY = kY + menuHeight * open;
        game.DrawBox(x, beamY, kWidth, 0.0022f, Fade(brand::kHoloBright, (1.0f - open) * 0.9f));
        game.DrawBox(x, beamY - 0.006f, kWidth, 0.006f, Fade(style.tint, (1.0f - open) * 0.25f));
    }

    y += listHeight + helpHeight;
    return y;
}

float Menu::DrawObsidian(Canvas& game, double nowMs, float aspect) {
    const float open = openAnim_.Value();
    const float alpha = open;  // fades and slides in, no flicker
    const float baseX = rightSide ? 1.0f - kX - ob::kWidth : kX;
    const float x = baseX + (rightSide ? 1.0f : -1.0f) * (1.0f - open) * kOpenSlide;
    const Rgba accent = accent_.Value();
    float y = kY;

    Page& page = CurrentPage();
    const int count = static_cast<int>(page.items.size());
    const int selected = stack_.back().selected;
    const int visible = PrepareRows(nowMs);
    const bool scrolls = count > visible;
    const float headerHeight = ob::kWidth * ob::kHeaderRatio * aspect;
    const float listHeight = static_cast<float>(visible) * ob::kRowHeight;
    const float footerHeight =
        showHelp ? ob::kFooterPad * 3.0f + ob::kHelpLineHeight * kHelpLines + ob::kKeyHeight : ob::kFooterPad;
    const float bodyHeight = ob::kHeadingHeight + listHeight + footerHeight;

    // The panel under the header: rounded at the bottom only, because the
    // header image brings its own rounded top.
    DrawRoundedBox(game, x, y + headerHeight, ob::kWidth, bodyHeight, ob::kPanelRadius, Fade(ob::kPanel, alpha), aspect, false, true);

    // Header: the background image, then the logo on top of it: the mark and
    // the wordmark, both as tall as the capitals, centered together, and the
    // neon tracing the X.
    if (!game.DrawHeaderImage(Header::Obsidian, x, y, ob::kWidth, headerHeight, Fade(ob::kWhite, alpha))) {
        DrawRoundedBox(game, x, y, ob::kWidth, headerHeight, ob::kPanelRadius, Fade(ob::kHeaderFallback, alpha), aspect, true, false);
    }
    const float cap = headerHeight * ob::kLogoCap;
    const float capTop = y + (headerHeight - cap) / 2.0f;
    if (game.HasIcon(Icon::Mark) && game.HasIcon(Icon::WordVice)) {
        const float markW = cap * logo::kMarkAspect / aspect;
        const float wordH = cap / logo::kCapHeight;
        const float wordW = wordH * logo::kWordAspect / aspect;
        const float gap = cap * ob::kLogoGap / aspect;
        const float left = x + (ob::kWidth - (markW + gap + wordW)) / 2.0f;
        const float wordX = left + markW + gap;
        const float wordY = capTop - logo::kCapTop * wordH;
        game.DrawIcon(Icon::Mark, left, capTop, markW, cap, Fade(ob::kWhite, alpha));
        game.DrawIcon(Icon::WordVice, wordX, wordY, wordW, wordH, Fade(brand::kText, alpha));
        game.DrawIcon(Icon::WordXUnder, wordX, wordY, wordW, wordH, Fade(brand::kLilac, alpha));
        game.DrawIcon(Icon::WordXOver, wordX, wordY, wordW, wordH, Fade(brand::kAccent, alpha));
        if (neon) DrawNeon(game, wordX, wordY, wordW, wordH, nowMs, alpha, aspect);
    } else {
        game.DrawLabel("ViceX", x + ob::kWidth / 2.0f, capTop, 0.8f, Fade(brand::kText, alpha), TextAlign::Center, x + ob::kWidth);
    }
    y += headerHeight;
    // Just under the header, not on it: some games draw images over boxes. A
    // hairline in the section's color, fading out at both ends.
    DrawFadedLine(game, x, y, ob::kWidth, ob::kAccentLine, brand::Lerp(ob::kWhite, accent, 0.8f), alpha);

    // Heading: the page's name, large, and the position in a capsule.
    const float headingTextY = y + (ob::kHeadingHeight - ob::kHeadingScale * kTextHeightPerScale) / 2.0f;
    const std::string title = lang::Tr(page.title);
    if (count > 0) {
        const std::string position = std::to_string(selected + 1) + " / " + std::to_string(count);
        const float chipWidth = game.MeasureLabel(position, ob::kCountScale) + 2.0f * ob::kChipPadX;
        const float chipX = x + ob::kWidth - ob::kPadX - chipWidth;
        const float chipY = y + (ob::kHeadingHeight - ob::kChipHeight) / 2.0f;
        DrawRoundedBox(game, chipX, chipY, chipWidth, ob::kChipHeight, ob::kChipHeight / 2.0f, Fade(ob::kChip, alpha), aspect);
        game.DrawLabel(position, chipX + chipWidth / 2.0f,
                       chipY + (ob::kChipHeight - ob::kCountScale * kTextHeightPerScale) / 2.0f, ob::kCountScale,
                       Fade(ob::kCount, alpha), TextAlign::Center, chipX + chipWidth);
        game.DrawLabel(title, x + ob::kPadX, headingTextY, ob::kHeadingScale, Fade(ob::kHeading, alpha),
                       TextAlign::Left, chipX - 0.004f);
    } else {
        game.DrawLabel(title, x + ob::kPadX, headingTextY, ob::kHeadingScale, Fade(ob::kHeading, alpha),
                       TextAlign::Left, x + ob::kWidth - ob::kPadX);
    }
    y += ob::kHeadingHeight;

    // Selection: the whole row, lit from the panel's edge in the section's
    // color and fading out to the right, with a bar on the edge. It slides
    // with the highlight.
    if (visible > 0) {
        const float row = std::clamp(highlight_.Value() - static_cast<float>(scrollTop_), 0.0f,
                                     static_cast<float>(visible - 1));
        const float bandY = y + row * ob::kRowHeight;
        for (int layer = 0; layer < ob::kBandLayers; ++layer) {
            const float share = 1.0f - static_cast<float>(layer) / static_cast<float>(ob::kBandLayers);
            game.DrawBox(x, bandY, ob::kWidth * share, ob::kRowHeight, Fade(accent, alpha * ob::kBandStep));
        }
        game.DrawBox(x, bandY, ob::kEdgeBar, ob::kRowHeight, Fade(accent, alpha));
    }

    // Pages whose options have icons (the main menu) indent every name by one icon.
    bool pageHasIcons = false;
    for (const auto& item : page.items) pageHasIcons = pageHasIcons || (item.lead != Icon::None && game.HasIcon(item.lead));
    const float leadWidth = ob::kLeadSize / aspect;

    const float slide = slide_.Value();
    const float listAlpha = alpha * (1.0f - slide);
    const float listX = x + slide * kSubmenuSlide * static_cast<float>(slideDirection_);
    const float right = listX + ob::kWidth - ob::kPadX - (scrolls ? 0.003f : 0.0f);
    for (int row = 0; row < visible; ++row) {
        const int i = scrollTop_ + row;
        const MenuItem& item = page.items[static_cast<std::size_t>(i)];
        const std::string label = lang::Tr(item.label);
        const float rowY = y + static_cast<float>(row) * ob::kRowHeight;
        const float nearness = std::max(0.0f, 1.0f - std::fabs(highlight_.Value() - static_cast<float>(i)));
        const bool isSelected = i == selected;
        const Rgba textColor = Fade(brand::Lerp(ob::kLabel, ob::kWhite, nearness), listAlpha);
        const Rgba arrowColor = Fade(brand::Lerp(ob::kArrow, ob::kWhite, nearness * 0.85f), listAlpha);
        const float textY = rowY + ob::kTextOffsetY;
        const float labelX = listX + ob::kPadX + (pageHasIcons ? leadWidth + ob::kLeadGap : 0.0f);
        if (pageHasIcons && item.lead != Icon::None) {
            const Rgba leadColor = brand::Lerp(ob::kLead, brand::Lerp(accent, ob::kWhite, 0.55f), nearness);
            game.DrawIcon(item.lead, listX + ob::kPadX, rowY + (ob::kRowHeight - ob::kLeadSize) / 2.0f, leadWidth,
                          ob::kLeadSize, Fade(leadColor, listAlpha));
        }
        // What the row shows on its right comes first: its name ends before it.
        const bool rowIcon = item.icon != Icon::None && !(pageHasIcons && item.icon == item.lead);
        const float arrowWidth = kIconSize / aspect;
        const float gap = 0.003f;
        std::string value;
        float rightWidth = 0.0f;
        switch (item.type) {
            case ItemType::Submenu:
            case ItemType::Action:
                if (rowIcon) rightWidth = kIconSize / aspect;
                break;
            case ItemType::Choice:
                if (item.index != nullptr && !item.options.empty()) {
                    const int option = std::clamp(*item.index, 0, static_cast<int>(item.options.size()) - 1);
                    const float arrows = isSelected ? 2.0f * (arrowWidth + gap) : 0.0f;
                    value = FitText(game, lang::Tr(item.options[static_cast<std::size_t>(option)]), ob::kTextScale,
                                    (right - labelX) * kValueShare - arrows);
                    rightWidth = game.MeasureLabel(value, ob::kTextScale) + arrows;
                }
                break;
            case ItemType::Toggle:
                rightWidth = 2.0f * kToggleHeight / aspect;
                break;
        }
        const bool favorite = IsFavorite(item.key);
        const float starRoom = favorite ? kStarSize / aspect + 0.004f : 0.0f;
        const float labelRight =
            std::max(labelX, right - rightWidth - (rightWidth > 0.0f ? kLabelGap : 0.0f) - starRoom);
        game.DrawLabel(label, labelX, textY, ob::kTextScale, textColor, TextAlign::Left, labelRight);

        if (favorite) {
            const float starX = std::min(labelX + game.MeasureLabel(label, ob::kTextScale), labelRight) + 0.004f;
            game.DrawIcon(Icon::Star, starX, rowY + (ob::kRowHeight - kStarSize) / 2.0f, kStarSize / aspect, kStarSize,
                          Fade(brand::kFavorites, listAlpha));
        }

        switch (item.type) {
            case ItemType::Submenu:
            case ItemType::Action:
                // An icon already shown before the name isn't repeated on the right.
                if (rowIcon) DrawRowIcon(game, item.icon, right, rowY, arrowColor, aspect, ob::kRowHeight);
                break;
            case ItemType::Choice: {
                if (value.empty()) break;
                const Rgba valueColor = Fade(brand::Lerp(ob::kValue, ob::kWhite, nearness), listAlpha);
                if (!isSelected) {
                    game.DrawLabel(value, right, textY, ob::kTextScale, valueColor, TextAlign::Right, right);
                    break;
                }
                const float valueRight = right - arrowWidth - gap;
                const float valueWidth = game.MeasureLabel(value, ob::kTextScale);
                game.DrawLabel(value, valueRight, textY, ob::kTextScale, valueColor, TextAlign::Right, valueRight);
                DrawRowIcon(game, Icon::ArrowLeft, valueRight - valueWidth - gap, rowY, valueColor, aspect, ob::kRowHeight);
                DrawRowIcon(game, Icon::Chevron, right, rowY, valueColor, aspect, ob::kRowHeight);
                break;
            }
            case ItemType::Toggle:
                DrawObsidianToggle(game, right, rowY, item.knob.Value(), listAlpha, aspect);
                break;
        }
    }

    // Scrollbar: a thin line, when there are more options than fit.
    if (scrolls) {
        const float trackX = x + ob::kWidth - kScrollbarWidth - 0.0035f;
        game.DrawBox(trackX, y, kScrollbarWidth, listHeight, Fade(ob::kSeparator, alpha));
        const float thumbHeight = listHeight * static_cast<float>(visible) / static_cast<float>(count);
        const float thumbY = y + listHeight * static_cast<float>(scrollTop_) / static_cast<float>(count);
        game.DrawBox(trackX, thumbY, kScrollbarWidth, thumbHeight, Fade(ob::kScrollThumb, alpha));
    }
    y += listHeight;

    // Footer: what the selected option does, then the keys, as small key caps.
    if (showHelp) {
        const float textRight = x + ob::kWidth - ob::kPadX;
        game.DrawBox(x + ob::kPadX, y + ob::kFooterPad * 0.4f, ob::kWidth - 2.0f * ob::kPadX, holo::kLine,
                     Fade(ob::kSeparator, alpha));
        const float lineY = y + ob::kFooterPad * 1.2f;
        if (const MenuItem* item = SelectedItem()) {
            const std::string help = lang::Tr(item->help.empty() ? DefaultHelp(*item) : item->help);
            const auto lines = WrapText(game, help, ob::kHelpScale, ob::kWidth - 2.0f * ob::kPadX, kHelpLines);
            for (std::size_t l = 0; l < lines.size(); ++l) {
                game.DrawLabel(lines[l], x + ob::kPadX, lineY + static_cast<float>(l) * ob::kHelpLineHeight, ob::kHelpScale,
                               Fade(ob::kHelp, listAlpha), TextAlign::Left, textRight);
            }
        }
        const float keyY = lineY + ob::kHelpLineHeight * kHelpLines + ob::kFooterPad * 0.2f;
        const float keyTextY = keyY + (ob::kKeyHeight - ob::kKeyScale * kTextHeightPerScale) / 2.0f;
        const float hintTextY = keyY + (ob::kKeyHeight - ob::kHintScale * kTextHeightPerScale) / 2.0f;
        float keyX = x + ob::kPadX;
        for (const auto& hint : ob::kKeyHints) {
            const float capWidth = std::max(ob::kKeyHeight / aspect,
                                            game.MeasureLabel(hint.key, ob::kKeyScale) + 2.0f * ob::kKeyPadX);
            const std::string action = lang::Tr(hint.action);
            const float actionWidth = game.MeasureLabel(action, ob::kHintScale);
            if (keyX + capWidth + ob::kKeyGap + actionWidth > textRight) break;  // no room left: leave the rest out
            DrawRoundedBox(game, keyX, keyY, capWidth, ob::kKeyHeight, ob::kKeyRadius, Fade(ob::kKeyCap, alpha), aspect);
            game.DrawLabel(hint.key, keyX + capWidth / 2.0f, keyTextY, ob::kKeyScale, Fade(ob::kKeyText, alpha),
                           TextAlign::Center, keyX + capWidth);
            keyX += capWidth + ob::kKeyGap;
            game.DrawLabel(action, keyX, hintTextY, ob::kHintScale, Fade(ob::kHint, alpha), TextAlign::Left, textRight);
            keyX += actionWidth + ob::kHintGap;
        }
    }
    return kY + headerHeight + bodyHeight;
}

void Menu::DrawToast(Canvas& game, double nowMs, float top, float aspect) {
    const double elapsed = nowMs - toastStartMs_;
    if (toast_.empty() || elapsed < 0.0 || elapsed >= brand::kToastMs) return;
    const float t = static_cast<float>(elapsed / brand::kToastMs);
    float alpha = 1.0f;
    if (t < 0.1f) alpha = t / 0.1f;
    else if (t > 0.8f) alpha = (1.0f - t) / 0.2f;
    const float lift = t < 0.1f ? (1.0f - t / 0.1f) * 0.008f : 0.0f;
    const float toastY = top + 0.012f + lift;
    const Rgba accent = accent_.Value();

    // A long notice takes two lines rather than being cut short.
    constexpr float kToastLine = 0.026f;
    const std::string toast = lang::Tr(toast_);
    if (look == MenuLook::Obsidian) {
        const float baseX = rightSide ? 1.0f - kX - ob::kWidth : kX;
        const auto lines = WrapText(game, toast, ob::kTextScale, ob::kWidth - 2.0f * ob::kPadX, 2);
        const float height = ob::kRowHeight + kToastLine * static_cast<float>(std::max<std::size_t>(1, lines.size()) - 1);
        DrawRoundedBox(game, baseX, toastY, ob::kWidth, height, ob::kPillRadius, Fade(ob::kPanel, alpha), aspect);
        game.DrawBox(baseX + ob::kPillInsetX, toastY + height * 0.25f, 0.0024f, height * 0.5f, Fade(accent, alpha));
        for (std::size_t l = 0; l < lines.size(); ++l) {
            game.DrawLabel(lines[l], baseX + ob::kPadX, toastY + ob::kTextOffsetY + kToastLine * static_cast<float>(l),
                           ob::kTextScale, Fade(brand::kText, alpha), TextAlign::Left, baseX + ob::kWidth - ob::kPadX);
        }
        return;
    }
    const float baseX = rightSide ? 1.0f - kX - kWidth : kX;
    const auto lines = WrapText(game, toast, kTextScale, kWidth - 2.0f * kPadX - 0.003f, 2);
    const float height = kRowHeight + kToastLine * static_cast<float>(std::max<std::size_t>(1, lines.size()) - 1);
    game.DrawBox(baseX, toastY, kWidth, height, Fade(style.Glass(), alpha));
    game.DrawBox(baseX, toastY, 0.0028f, height, Fade(accent, alpha));
    holo::DrawFrame(game, style, baseX, toastY, kWidth, height, alpha * 0.7f, aspect);
    holo::DrawBrackets(game, style, baseX, toastY, kWidth, height, accent, alpha, aspect, 0.008f);
    for (std::size_t l = 0; l < lines.size(); ++l) {
        holo::DrawLabel(game, style, lines[l], baseX + kPadX + 0.003f, toastY + kTextOffsetY + kToastLine * static_cast<float>(l),
                        kTextScale, Fade(brand::kText, alpha), TextAlign::Left, baseX + kWidth - kPadX);
    }
}

}  // namespace vicex
