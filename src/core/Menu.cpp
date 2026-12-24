#include "core/Menu.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <iterator>
#include <set>
#include <utility>

#include "core/Holo.h"
#include "core/Lang.h"
#include "core/LogoGeometry.h"
#include "core/ScaledCanvas.h"
#include "core/Shapes.h"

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
constexpr int kMaxSearchResults = 40;  // rows, and again for the picks of lists
constexpr int kMaxPicksPerList = 12;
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

// Chinese and Japanese characters, and their full-width punctuation: those
// scripts don't put spaces between words, so a line can break after any of
// them. Korean (0xEA to 0xED here) has spaces, and breaks at them.
bool IsWideChar(unsigned char lead) { return lead >= 0xE3 && lead <= 0xEF && !(lead >= 0xEA && lead <= 0xED); }

// Marks that never start a line, and those that never end one.
bool StaysWithLast(const std::string& c) {
    static const std::string marks = "\u3001\u3002\u300D\u300F\u3011\uFF09\uFF0C\uFF01\uFF1F\uFF1A\uFF1B\u30FC\u3005\u30FB"
                                     "\u3041\u3043\u3045\u3047\u3049\u3063\u3083\u3085\u3087\u30A1\u30A3\u30A5\u30A7\u30A9\u30C3\u30E3\u30E5\u30E7";
    if (c.size() == 1) return std::string(").,:;!?%").find(c) != std::string::npos;
    return c.size() == 3 && marks.find(c) != std::string::npos;
}
bool StaysWithNext(const std::string& c) {
    return c == "(" || c == "\u300C" || c == "\u300E" || c == "\u3010" || c == "\uFF08";
}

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
    bool openMark = false;  // the last piece ends with an opening mark: the next joins it
    const auto add = [&](WrapWord word) {
        const std::string first = word.text.substr(0, CharLength(static_cast<unsigned char>(word.text[0])));
        const bool join = !words.empty() && !word.spaceBefore && (openMark || StaysWithLast(first));
        const std::size_t end = word.text.size();
        openMark = StaysWithNext(word.text.substr(end >= 3 && word.text[end - 1] != '(' ? end - 3 : end - 1));
        if (join) {
            words.back().text += word.text;
        } else {
            words.push_back(std::move(word));
        }
    };
    const auto flush = [&] {
        if (!current.text.empty()) add(std::move(current));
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
            add({text.substr(i, length), space});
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
constexpr float kHelpLineHeight = 0.0235f;          // two lines of help never touch the keys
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
constexpr Rgba kPanel = brand::kObsidianPanel;  // a touch see-through, so the game shows faintly behind
constexpr Rgba kHeaderFallback{24, 28, 62, 255};
constexpr Rgba kSeparator{38, 42, 78, 255};
constexpr Rgba kLabel = brand::kObsidianLabel;      // options that aren't selected, so the selected one leads
constexpr Rgba kHeading{238, 242, 255, 255};        // the page's name
constexpr Rgba kChip{255, 255, 255, 15};            // the counter's capsule
constexpr Rgba kLead{116, 124, 170, 255};           // section icons on rows that aren't selected
constexpr Rgba kValue = brand::kObsidianValue;      // values on rows that aren't selected
constexpr Rgba kArrow = brand::kObsidianArrow;      // arrows on rows that aren't selected
constexpr Rgba kSwitchOn{143, 134, 255, 255};       // brand violet, whatever the section
constexpr Rgba kScrollThumb{91, 95, 168, 255};
constexpr Rgba kCount{132, 140, 180, 255};
constexpr Rgba kHelp = brand::kObsidianHelp;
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
constexpr int kNeonDots = 16;
constexpr float kNeonTrail = 0.2f;  // the trail's length, as a share of the outline

}  // namespace ob

// ---------- Aurora ----------

namespace au {

// Layout, as fractions of the screen (sizes at 1280 x 720 in the comments).
constexpr float kWidth = 0.27f;                     // 346 px
constexpr float kRadius = 0.0194f;                  // the panel's corners, 14 px
constexpr float kPadX = 0.0141f;                    // text inset, 18 px
constexpr float kInsetX = 0.0047f;                  // the selection pill, 6 px from the panel's sides
constexpr float kHeaderHeight = 0.075f;             // 54 px
constexpr float kLogoCap = 0.025f;                  // the logo's capitals, 18 px
constexpr float kAuroraHeight = 0.0035f;            // the sunset line, 2.5 px
constexpr int kAuroraSteps = 24;
constexpr float kTitleHeight = 0.0778f;             // path and page name, 56 px
constexpr float kTitleOnlyHeight = 0.0639f;         // the main menu: no path, 46 px
constexpr float kPathScale = 0.25f;
constexpr float kTitleScale = 0.46f;
constexpr float kRowHeight = 0.0472f;               // 34 px
constexpr float kPillRadius = 0.0111f;              // 8 px
constexpr float kPillBar = 0.0023f;                 // the pill's bar, 3 px
constexpr float kTextScale = 0.36f;
constexpr float kCountScale = 0.27f;
constexpr float kChipScale = 0.25f;
constexpr float kChipHeight = 0.0264f;              // 19 px
constexpr float kChipPadX = 0.0063f;                // 8 px
constexpr float kTileSize = 0.0333f;                // a section's tile, 24 px
constexpr float kTileRadius = 0.0083f;              // 6 px
constexpr float kTileIcon = 0.0208f;                // the icon in it, 15 px
constexpr float kTileGap = 0.0094f;                 // from the tile to the name, 12 px
constexpr float kToggleHeight = 0.0222f;            // 16 px
constexpr float kCapsuleHeight = 0.0306f;           // a selected choice's capsule, 22 px
constexpr float kHelpScale = 0.285f;
constexpr float kHelpLineHeight = 0.0245f;
constexpr float kFooterPad = 0.0125f;               // 9 px
constexpr float kKeyHeight = 0.0236f;               // a key cap, 17 px
constexpr float kKeyPadX = 0.0043f;
constexpr float kKeyRadius = 0.0056f;
constexpr float kKeyGap = 0.0035f;
constexpr float kHintGap = 0.0117f;
constexpr float kKeyScale = 0.235f;
constexpr float kHintScale = 0.26f;

constexpr Rgba kPanel{13, 14, 30, 238};
constexpr Rgba kHeaderSheen{255, 255, 255, 10};     // the header, a touch lighter than the list
constexpr Rgba kSeparator{40, 43, 76, 255};
constexpr Rgba kLabel{182, 188, 220, 255};          // 4.5:1 and more over the panel
constexpr Rgba kPath{128, 136, 178, 255};
constexpr Rgba kCount{122, 130, 172, 255};
constexpr Rgba kValue = brand::kObsidianValue;
constexpr Rgba kArrow = brand::kObsidianArrow;
constexpr Rgba kChip{255, 255, 255, 18};
constexpr Rgba kCapsule{255, 255, 255, 20};
constexpr Rgba kHelp = brand::kObsidianHelp;
constexpr Rgba kKeyCap{255, 255, 255, 18};
constexpr Rgba kKeyText{188, 196, 226, 255};
constexpr Rgba kHint{104, 114, 152, 255};
constexpr Rgba kWhite{255, 255, 255, 255};

// The sunset line: pink, violet, cyan.
constexpr Rgba kDusk[] = {{255, 94, 170, 255}, {143, 134, 255, 255}, {79, 227, 255, 255}};

Rgba Dusk(float t) {
    t = std::clamp(t, 0.0f, 1.0f) * 2.0f;
    const int i = std::min(1, static_cast<int>(t));
    return brand::Lerp(kDusk[i], kDusk[i + 1], t - static_cast<float>(i));
}

}  // namespace au

// ---------- Sidebar ----------

namespace sb {

// Layout, as fractions of the screen (sizes at 1280 x 720 in the comments).
constexpr float kSideWidth = 0.1172f;               // the sections, 150 px
constexpr float kListWidth = 0.1984f;               // the options, 254 px
constexpr float kWidth = kSideWidth + kListWidth;
constexpr float kRadius = 0.025f;                   // the panel's corners, 18 px
constexpr float kLogoMiddle = 0.044f;               // the logo's middle, 32 px down: it fills the sidebar's width
constexpr float kLogoMargin = 0.0063f;              // from the sidebar's sides, 8 px
constexpr float kSideTop = 0.0833f;                 // where the sections start, 60 px
constexpr float kSideRow = 0.0444f;                 // 32 px
constexpr float kHeading = 0.025f;                  // a group's heading, 18 px
constexpr float kSidePill = 0.0063f;                // the pill, 8 px in from the sidebar's sides
constexpr float kPillHeight = 0.0417f;              // 30 px
constexpr float kPillRadius = 0.0111f;              // 8 px
constexpr float kTileX = 0.0125f;                   // 16 px
constexpr float kTile = 0.0278f;                    // a section's tile, 20 px
constexpr float kTileRadius = 0.0069f;              // 5 px
constexpr float kTileIcon = 0.0172f;
constexpr float kSideLabelX = 0.0344f;              // 44 px
constexpr float kSideScale = 0.31f;
constexpr float kHeadingScale = 0.245f;
constexpr float kPadX = 0.0141f;                    // the list's text inset, 18 px
constexpr float kTitleBlock = 0.0889f;              // path and page name, 64 px
constexpr float kTitleScale = 0.48f;
constexpr float kPathScale = 0.24f;
constexpr float kCountScale = 0.25f;
constexpr float kRow = 0.05f;                       // 36 px
constexpr float kGap = 0.0139f;                     // between two cards, 10 px
constexpr float kCardX = 0.0078f;                   // a card, 10 px in from the list's sides
constexpr float kCardRadius = 0.0153f;              // 11 px
constexpr float kRowScale = 0.335f;
constexpr float kValueScale = 0.31f;
constexpr int kListRows = 11;                       // the list's room, in rows
constexpr int kListGaps = 3;                        // and in gaps between cards
constexpr float kToggleHeight = 0.0278f;            // 20 px
constexpr float kCapsuleHeight = 0.0333f;           // 24 px
constexpr float kDetailHeight = 0.1167f;            // the card about the selection, 84 px
constexpr float kDetailTile = 0.0389f;              // 28 px
constexpr float kDetailTitleScale = 0.335f;
constexpr float kDetailScale = 0.255f;
constexpr float kDetailLine = 0.0208f;              // 15 px
constexpr float kKeysHeight = 0.0417f;              // 30 px
constexpr float kKeyHeight = 0.0208f;               // 15 px
constexpr float kKeyPadX = 0.0035f;
constexpr float kKeyRadius = 0.0056f;
constexpr float kKeyScale = 0.215f;
constexpr float kHintScale = 0.235f;

constexpr Rgba kPanel{13, 14, 22, 240};
constexpr Rgba kSideFill{255, 255, 255, 7};
constexpr Rgba kSeparator{255, 255, 255, 34};       // a line of light, brightest in the middle
constexpr Rgba kCard{255, 255, 255, 11};
// Light: the panel's depth. All of it is still while nothing moves, so a menu
// left open is drawn once (the overlay skips frames that are the same).
constexpr Rgba kShadow{0, 0, 0, 165};               // under the panel
constexpr float kShadowSpread = 0.034f;             // how far past the panel, 37 px
constexpr Rgba kSheen{255, 255, 255, 20};           // light from above on the glass, half the accent
constexpr Rgba kRim{255, 255, 255, 58};             // the top edge catching it
constexpr Rgba kCardEdge{255, 255, 255, 22};        // a card's lit top edge
constexpr Rgba kEdge{255, 255, 255, 24};            // the panel's outline, so it stands out on dark scenes
constexpr Rgba kGloss{255, 255, 255, 105};          // on a tile's upper half
constexpr float kMarker = 0.0021f;                  // the selection's bar of accent, 3 px
constexpr Rgba kHair{255, 255, 255, 16};
constexpr Rgba kText{242, 242, 247, 255};
constexpr Rgba kSideText{200, 202, 214, 255};       // sections that aren't open
constexpr Rgba kDim{220, 222, 232, 200};            // the list while the sidebar has the focus
constexpr Rgba kSub{150, 152, 166, 255};
constexpr Rgba kTer{112, 114, 130, 255};            // 3:1 and more over the panel
constexpr Rgba kHeadingText{132, 134, 150, 255};
constexpr Rgba kOn{52, 199, 123, 255};              // "On" in the card
constexpr Rgba kInactivePill{255, 255, 255, 24};    // the open section while the list has the focus
constexpr Rgba kCapsule{255, 255, 255, 22};
constexpr Rgba kKeyCap{255, 255, 255, 18};
constexpr Rgba kKeyText{205, 206, 216, 255};
constexpr Rgba kWhite{255, 255, 255, 255};

// Rows in one card share a kind: pages to open, things to switch or pick, and actions.
int Kind(const MenuItem& item) {
    switch (item.type) {
        case ItemType::Submenu: return 0;
        case ItemType::Toggle:
        case ItemType::Choice: return 1;
        case ItemType::Action: return 2;
    }
    return 2;
}

}  // namespace sb

// A hairline that is brightest in the middle and fades out towards both ends:
// a few centered layers, each one shorter, so it has no seams when see-through.
void DrawFadedLine(Canvas& game, float x, float y, float w, float h, Rgba color, float alpha) {
    constexpr int kLayers = 6;
    for (int i = 0; i < kLayers; ++i) {
        const float share = 1.0f - static_cast<float>(i) / static_cast<float>(kLayers);
        game.DrawBox(x + w * (1.0f - share) / 2.0f, y, w * share, h, Fade(color, alpha * 0.24f));
    }
}

// ---------- Light ----------
// Built from Icon::Fade*, Soft*, Disc and Line, which the overlay colors as it
// blends them: a light that follows the animated accent costs no more than
// a white one, and only the pixels it covers.

// A round glow centered on (cx, cy), w by h in screen heights.
void DrawGlow(Canvas& game, float cx, float cy, float w, float h, Rgba color, float aspect) {
    if (color.a == 0) return;
    game.DrawIcon(Icon::Disc, cx - w / aspect / 2.0f, cy - h / 2.0f, w / aspect, h, color);
}

// A soft halo around a rounded box (a shadow in black, a glow in a color):
// eight pieces around the box's inside edge and none over its middle, which
// the box covers. `spread`: how far past the box it reaches, in screen heights.
void DrawHalo(Canvas& game, float x, float y, float w, float h, float r, float spread, Rgba color, float aspect) {
    if (color.a == 0) return;
    const float rx = r / aspect;
    const float ix = x + rx, iy = y + r, iw = w - 2.0f * rx, ih = h - 2.0f * r;
    const float ey = r + spread, ex = ey / aspect;
    if (iw > 0.0f) {
        game.DrawIcon(Icon::FadeUp, ix, iy - ey, iw, ey, color);
        game.DrawIcon(Icon::FadeDown, ix, iy + ih, iw, ey, color);
    }
    if (ih > 0.0f) {
        game.DrawIcon(Icon::FadeLeft, ix - ex, iy, ex, ih, color);
        game.DrawIcon(Icon::FadeRight, ix + iw, iy, ex, ih, color);
    }
    game.DrawIcon(Icon::SoftTopLeft, ix - ex, iy - ey, ex, ey, color);
    game.DrawIcon(Icon::SoftTopRight, ix + iw, iy - ey, ex, ey, color);
    game.DrawIcon(Icon::SoftBottomLeft, ix - ex, iy + ih, ex, ey, color);
    game.DrawIcon(Icon::SoftBottomRight, ix + iw, iy + ih, ex, ey, color);
}

// Light from above on a rounded box: even along its rounded top, then fading
// out over `depth` below it.
void DrawSheen(Canvas& game, float x, float y, float w, float r, float depth, Rgba color, float aspect) {
    if (color.a == 0) return;
    const float rx = r / aspect;
    game.DrawBox(x + rx, y, w - 2.0f * rx, r, color);
    game.DrawIcon(Icon::CornerTopLeft, x, y, rx, r, color);
    game.DrawIcon(Icon::CornerTopRight, x + w - rx, y, rx, r, color);
    game.DrawIcon(Icon::FadeDown, x, y + r, w, depth, color);
}

// Light on a rounded box's left end, fading out over `reach` to the right.
void DrawLitLeft(Canvas& game, float x, float y, float h, float r, float reach, Rgba color, float aspect) {
    if (color.a == 0) return;
    const float rx = r / aspect;
    game.DrawBox(x, y + r, rx, h - 2.0f * r, color);
    game.DrawIcon(Icon::CornerTopLeft, x, y, rx, r, color);
    game.DrawIcon(Icon::CornerBottomLeft, x, y + h - r, rx, r, color);
    game.DrawIcon(Icon::FadeRight, x + rx, y, reach, h, color);
}

// The selection's marker: a short bar of the accent, glowing, centered on cy.
void DrawMarker(Canvas& game, float x, float cy, float h, Rgba color, float aspect) {
    DrawGlow(game, x + sb::kMarker / 2.0f, cy, 0.022f, h * 1.9f, Fade(color, color.a / 255.0f * 0.55f), aspect);
    DrawRoundedBox(game, x, cy - h / 2.0f, sb::kMarker, h, sb::kMarker * aspect / 2.0f, color, aspect);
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
// `sinceMs`: time since the menu opened. The light goes round once, then
// stays off, so a menu left open draws the same frame again and again (the
// overlay then skips it: no work, no lost frames in the game).
void DrawNeon(Canvas& game, float sx, float sy, float sw, float sh, double sinceMs, float alpha, float aspect) {
    if (sinceMs < 0.0 || sinceMs >= ob::kNeonRunMs) return;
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
    const double cycle = sinceMs;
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

std::string Menu::NoteOf(const MenuItem& item) const {
    if (!note || item.key.empty() || item.type == ItemType::Submenu) return {};
    const bool on = (item.type == ItemType::Toggle && item.value != nullptr && *item.value) ||
                    (item.type == ItemType::Choice && item.index != nullptr && *item.index > 0);
    return note(item.key, on);
}

std::string Menu::HelpOf(const MenuItem& item) const {
    const std::string help = lang::Tr(item.help.empty() ? DefaultHelp(item) : item.help);
    const std::string more = NoteOf(item);
    if (more.empty()) return help;
    return help.empty() ? more : more + ". " + help;
}

void Menu::SetPicture(const std::string& key, const std::string& picture) {
    for (auto& page : pages_) {
        for (auto& item : page.items) {
            if (item.key == key) item.picture = picture;
        }
    }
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
    return page == searchPage_ || page == favoritesPage_ || page == recentPage_ || page == activePage_;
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

std::function<bool(const std::string&)> Menu::Matcher(const std::string& query) {
    std::vector<std::string> words;
    std::string word;
    for (char c : Lower(Trim(query)) + " ") {
        if (c != ' ') {
            word += c;
        } else if (!word.empty()) {
            words.push_back(std::move(word));
            word.clear();
        }
    }
    return [words](const std::string& name) {
        if (words.empty()) return false;
        const std::string text = Lower(name);
        return std::all_of(words.begin(), words.end(), [&](const std::string& w) { return text.find(w) != std::string::npos; });
    };
}

int Menu::ShowSearchResults(const std::string& query, double nowMs, std::vector<MenuItem> more) {
    if (searchPage_ < 0 || searchPage_ >= static_cast<int>(pages_.size())) return 0;
    const std::string shown = Trim(query);
    const auto has = Matcher(shown);
    // The English name or the one shown in the menu's language.
    const auto matches = [&](const std::string& name) { return has(name) || has(lang::Tr(name)); };
    std::vector<MenuItem> rows, picks;
    for (std::size_t p = 0; p < pages_.size(); ++p) {
        if (IsDynamicPage(static_cast<int>(p))) continue;
        for (const MenuItem& item : pages_[p].items) {
            if (!item.searchable) continue;
            // A copy shares the original's callbacks and values, so it behaves the same.
            if (matches(item.label)) {
                if (static_cast<int>(rows.size()) < kMaxSearchResults) rows.push_back(item);
                continue;
            }
            if (item.type != ItemType::Choice) continue;
            int mine = 0;
            for (std::size_t o = 0; o < item.options.size(); ++o) {
                if (static_cast<int>(picks.size()) >= kMaxSearchResults || mine >= kMaxPicksPerList) break;
                const std::string row = lang::Tr(item.label) + ": " + lang::Tr(item.options[o]);
                if (!matches(item.options[o]) && !has(row)) continue;
                ++mine;
                // A list that changes the game as it moves, or with nothing to
                // run, is shown as it is, once.
                if (item.onChange || !item.onSelect || item.index == nullptr) {
                    picks.push_back(item);
                    break;
                }
                // Like "Weather: Rain": the pick and Select, in one row.
                MenuItem pick;
                pick.type = ItemType::Action;
                pick.label = row;
                pick.key = item.key;
                pick.help = item.help;
                pick.onSelect = [this, key = item.key, o, name = item.options[o]] {
                    // The list may have been read again since.
                    const MenuItem* found = FindItem(key);
                    if (found == nullptr || o >= found->options.size() || found->options[o] != name) return;
                    const auto run = found->onSelect;
                    *found->index = static_cast<int>(o);
                    if (run) run();
                };
                picks.push_back(std::move(pick));
            }
        }
    }
    Page& results = pages_[static_cast<std::size_t>(searchPage_)];
    results.title = "Search: " + (shown.size() > 16 ? shown.substr(0, 16) + "..." : shown);
    results.items = std::move(rows);
    for (auto* list : {&picks, &more}) {
        results.items.insert(results.items.end(), std::make_move_iterator(list->begin()), std::make_move_iterator(list->end()));
    }
    const int found = static_cast<int>(results.items.size());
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

void Menu::EnableActivePage(int page, const std::function<bool(const std::string& key)>& skip) {
    activePage_ = page;
    watched_.clear();
    std::set<std::string> seen;
    for (std::size_t p = 0; p < pages_.size(); ++p) {
        if (IsDynamicPage(static_cast<int>(p))) continue;
        for (const MenuItem& item : pages_[p].items) {
            const bool toggle = item.type == ItemType::Toggle && item.value != nullptr;
            const bool choice = item.type == ItemType::Choice && item.index != nullptr && !item.options.empty() && item.options.front() == "Off";
            if ((!toggle && !choice) || item.key.empty() || !item.searchable || skip(item.key) || !seen.insert(item.key).second) continue;
            watched_.push_back({item.key, toggle ? item.value : nullptr, toggle ? nullptr : item.index});
        }
    }
}

std::vector<std::string> Menu::Active() const {
    std::vector<std::string> keys;
    for (const Watched& each : watched_) {
        if (each.On()) keys.push_back(each.key);
    }
    return keys;
}

int Menu::TurnAllOff() {
    int count = 0;
    for (const std::string& key : Active()) {
        const MenuItem* found = FindItem(key);
        if (found == nullptr) continue;
        const MenuItem item = *found;  // a copy: a callback may rebuild its page
        ++count;
        if (item.type == ItemType::Toggle) {
            *item.value = false;
            if (item.onToggle) item.onToggle(false);
            continue;
        }
        *item.index = 0;
        // As if the player had moved it to "Off", and picked it where that's what applies it.
        if (item.onChange) item.onChange(0);
        else if (item.onSelect) item.onSelect();
    }
    return count;
}

void Menu::RebuildQuickPage(int page) {
    if (page >= 0 && page == activePage_ && page < static_cast<int>(pages_.size())) {
        Page& target = pages_[static_cast<std::size_t>(page)];
        // The first row is the action that turns them all off (Trainer): it stays.
        target.items.resize(std::min<std::size_t>(target.items.size(), 1));
        for (const std::string& key : Active()) {
            if (const MenuItem* item = FindItem(key); item != nullptr) target.items.push_back(*item);
        }
        if (target.items.size() < 2) {
            MenuItem empty;
            empty.label = "Nothing is on";
            empty.help = "Options that are on show up here, with what they cost";
            empty.searchable = false;
            target.items.push_back(std::move(empty));
        }
        return;
    }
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
    return n < favorites_.size() && UseOption(favorites_[n], nowMs);
}

std::string Menu::LabelOf(const std::string& key) const {
    const MenuItem* item = FindItem(key);
    return item != nullptr ? item->label : std::string();
}

bool Menu::CanUseOption(const std::string& key) const {
    const MenuItem* item = FindItem(key);
    if (item == nullptr || !item->searchable) return false;
    if (item->type == ItemType::Toggle) return item->value != nullptr;
    return item->type != ItemType::Submenu && item->onSelect != nullptr;
}

bool Menu::UseOption(const std::string& key, double nowMs) {
    const MenuItem* found = FindItem(key);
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

Menu::SetTo Menu::SetOption(const std::string& key, const std::string& value, double nowMs) {
    const MenuItem* found = FindItem(key);
    if (found == nullptr || found->type == ItemType::Submenu) return SetTo::NoOption;
    const MenuItem item = *found;  // a copy: a callback may rebuild its page
    const std::string wanted = Lower(value);
    switch (item.type) {
        case ItemType::Action:
            if (!item.onSelect) return SetTo::NoOption;
            if (trace) trace(key);
            item.onSelect();
            return SetTo::Done;
        case ItemType::Toggle: {
            if (item.value == nullptr) return SetTo::NoOption;
            if (wanted != "on" && wanted != "off" && !wanted.empty()) return SetTo::NoValue;
            const bool on = wanted != "off";
            if (*item.value == on) return SetTo::Done;
            if (trace) trace(key + (on ? " on" : " off"));
            *item.value = on;
            if (item.onToggle) {
                item.onToggle(on);
            } else {
                Notify(item.label + (on ? ": on" : ": off"), nowMs);
            }
            return SetTo::Done;
        }
        case ItemType::Choice: {
            if (item.index == nullptr) return SetTo::NoOption;
            for (std::size_t i = 0; i < item.options.size(); ++i) {
                if (Lower(item.options[i]) != wanted) continue;
                if (trace) trace(key + " = " + item.options[i]);
                *item.index = static_cast<int>(i);
                if (item.onChange) item.onChange(static_cast<int>(i));
                else if (item.onSelect) item.onSelect();
                return SetTo::Done;
            }
            return SetTo::NoValue;
        }
        case ItemType::Submenu: break;
    }
    return SetTo::NoOption;
}

std::string Menu::ValueOf(const std::string& key) const {
    const MenuItem* item = FindItem(key);
    if (item == nullptr) return {};
    if (item->type == ItemType::Toggle && item->value != nullptr) return *item->value ? "on" : "off";
    if (item->type == ItemType::Choice && item->index != nullptr && *item->index >= 0 &&
        *item->index < static_cast<int>(item->options.size())) {
        return item->options[static_cast<std::size_t>(*item->index)];
    }
    return {};
}

bool Menu::PutsBack(const std::string& key) const {
    const MenuItem* item = FindItem(key);
    if (item == nullptr) return false;
    return item->type == ItemType::Toggle || (item->type == ItemType::Choice && item->onChange != nullptr);
}

void Menu::TrimPage(int page, std::size_t rows) {
    auto& items = pages_.at(static_cast<std::size_t>(page)).items;
    if (items.size() > rows) items.erase(items.begin() + static_cast<std::ptrdiff_t>(rows), items.end());
    for (Level& level : stack_) {
        if (level.page != page) continue;
        level.selected = std::clamp(level.selected, 0, std::max(0, static_cast<int>(items.size()) - 1));
        if (&level == &stack_.back()) highlight_.Snap(static_cast<float>(level.selected));
    }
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
        case Action::Shortcut: break;  // the trainer's (Trainer::OnAction)
        case Action::Up: Move(-1, nowMs); break;
        case Action::Down: Move(1, nowMs); break;
        case Action::Left:
        case Action::Right: {
            // Sidebar: right opens what a row leads to and left goes back; choices still change.
            const MenuItem* item = SelectedItem();
            if (look == MenuLook::Sidebar && (item == nullptr || item->type != ItemType::Choice)) {
                if (action == Action::Right && item != nullptr && item->type == ItemType::Submenu) Select(nowMs);
                if (action == Action::Left && stack_.size() > 1) Back(nowMs);
                break;
            }
            Change(action == Action::Left ? -1 : 1);
            break;
        }
        case Action::Select: Select(nowMs); break;
        case Action::Back: Back(nowMs); break;
        case Action::Favorite: ToggleFavorite(nowMs); break;
        case Action::ToggleMenu: break;
    }
}

void Menu::Notify(const std::string& text, double nowMs, double durationMs) {
    toast_ = text;
    toastStartMs_ = nowMs;
    toastMs_ = durationMs > 0 ? durationMs : static_cast<double>(brand::kToastMs);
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
    if (open) openedAtMs_ = nowMs;
    openAnim_.SetTarget(open ? 1.0f : 0.0f, nowMs, reduceMotion ? 0 : brand::kOpenMs);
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
        highlight_.SetTarget(static_cast<float>(level.selected), nowMs, reduceMotion ? 0 : brand::kHighlightSlideMs);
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
    slide_.Snap(reduceMotion ? 0.0f : 1.0f);
    slide_.SetTarget(0.0f, nowMs, reduceMotion ? 0 : brand::kSubmenuSlideMs);
}

brand::Rgba Menu::TargetAccent(double nowMs) const {
    if (chase) {
        const bool red = reduceMotion || static_cast<long long>(nowMs / brand::kChaseFlashMs) % 2 == 0;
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
    accent_.SetTarget(TargetAccent(nowMs), nowMs, reduceMotion ? 0 : chase ? brand::kChaseFadeMs : brand::kColorFadeMs);
    accent_.Update(nowMs);

    // Laid out at full size on a 16:9 screen, then scaled around the menu's
    // top corner on the screen's edge (so every size starts in the same
    // place) and stretched to the real screen's shape: its text is sized by
    // the screen's height, so the rows keep the room it needs.
    const float screenAspect = game.AspectRatio();
    float xScale = screenAspect > 0.1f ? kLayoutAspect / screenAspect : 1.0f;
    const float widest = std::max({ob::kWidth, au::kWidth, sb::kWidth, kWidth}) * std::max(scale, 0.1f);
    xScale = std::clamp(xScale, 0.2f, (1.0f - 2.0f * kX) / widest);  // never wider than the screen
    ScaledCanvas canvas(game, rightSide ? 1.0f - kX : kX, kY, scale, xScale);
    const float aspect = canvas.AspectRatio();
    float bottom = kY;  // where the notification goes
    if (IsVisible() && !pages_.empty()) {
        if (open_) game.BlockGameInputThisFrame();
        bottom = look == MenuLook::Sidebar    ? DrawSidebar(canvas, nowMs, aspect)
                 : look == MenuLook::Aurora   ? DrawAurora(canvas, nowMs, aspect)
                 : look == MenuLook::Obsidian ? DrawObsidian(canvas, nowMs, aspect)
                                              : DrawHologram(canvas, nowMs, aspect);
    }
    if (open_ && IsVisible()) {
        const float width = look == MenuLook::Sidebar    ? sb::kWidth
                            : look == MenuLook::Aurora   ? au::kWidth
                            : look == MenuLook::Obsidian ? ob::kWidth
                                                         : kWidth;
        DrawItemPicture(game, width * scale * xScale);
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
            item.knob.SetTarget(*item.value ? 1.0f : 0.0f, nowMs, reduceMotion ? 0 : brand::kToggleMs);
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
            const std::string help = HelpOf(*item);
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
    holo::DrawScan(game, style, x, panelTop, kWidth, panelHeight, alpha, nowMs - openedAtMs_);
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
        if (neon) DrawNeon(game, wordX, wordY, wordW, wordH, nowMs - openedAtMs_, alpha, aspect);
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
            const std::string help = HelpOf(*item);
            const auto lines = WrapText(game, help, ob::kHelpScale, ob::kWidth - 2.0f * ob::kPadX, kHelpLines);
            for (std::size_t l = 0; l < lines.size(); ++l) {
                game.DrawLabel(lines[l], x + ob::kPadX, lineY + static_cast<float>(l) * ob::kHelpLineHeight, ob::kHelpScale,
                               Fade(ob::kHelp, listAlpha), TextAlign::Left, textRight);
            }
        }
        const float keyY = lineY + ob::kHelpLineHeight * kHelpLines + ob::kFooterPad * 0.4f;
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

int Menu::TargetCount(const MenuItem& item) const {
    if (item.type != ItemType::Submenu || item.target < 0 || item.target >= PageCount()) return -1;
    if (item.target == favoritesPage_) return static_cast<int>(favorites_.size());
    if (item.target == recentPage_) return static_cast<int>(recent_.size());
    if (item.target == activePage_) {
        return static_cast<int>(std::count_if(watched_.begin(), watched_.end(), [](const Watched& each) { return each.On(); }));
    }
    if (item.target == searchPage_) return -1;
    return static_cast<int>(GetPage(item.target).items.size());
}

float Menu::DrawAurora(Canvas& game, double nowMs, float aspect) {
    const float open = openAnim_.Value();
    const float alpha = open;
    const float baseX = rightSide ? 1.0f - kX - au::kWidth : kX;
    const float x = baseX + (rightSide ? 1.0f : -1.0f) * (1.0f - open) * kOpenSlide;
    const Rgba accent = accent_.Value();
    const float w = au::kWidth;
    float y = kY;

    Page& page = CurrentPage();
    const int count = static_cast<int>(page.items.size());
    const int selected = stack_.back().selected;
    const int visible = PrepareRows(nowMs);
    const bool scrolls = count > visible;

    // Where you are: the pages above this one, as a path.
    std::string path;
    for (std::size_t level = 0; level + 1 < stack_.size(); ++level) {
        if (!path.empty()) path += "  \xE2\x80\xBA  ";  // U+203A
        path += lang::Tr(GetPage(stack_[level].page).title);
    }
    const float titleHeight = path.empty() ? au::kTitleOnlyHeight : au::kTitleHeight;
    const float listHeight = static_cast<float>(visible) * au::kRowHeight;
    const float footerHeight = showHelp ? au::kFooterPad * 2.5f + au::kHelpLineHeight * kHelpLines + au::kKeyHeight
                                        : au::kFooterPad;
    const float height = au::kHeaderHeight + au::kAuroraHeight + titleHeight + listHeight + footerHeight;

    // The panel, rounded all round, and its header a touch lighter.
    DrawRoundedBox(game, x, y, w, height, au::kRadius, Fade(au::kPanel, alpha), aspect);
    DrawRoundedBox(game, x, y, w, au::kHeaderHeight, au::kRadius, Fade(au::kHeaderSheen, alpha), aspect, true, false);

    // Header: the logo on the left, the position on the right.
    const float cap = au::kLogoCap;
    const float capTop = y + (au::kHeaderHeight - cap) / 2.0f;
    float logoRight = x + au::kPadX;
    if (game.HasIcon(Icon::Mark) && game.HasIcon(Icon::WordVice)) {
        const float markW = cap * logo::kMarkAspect / aspect;
        const float wordH = cap / logo::kCapHeight;
        const float wordW = wordH * logo::kWordAspect / aspect;
        const float gap = cap * ob::kLogoGap / aspect;
        const float left = x + au::kPadX;
        const float wordX = left + markW + gap;
        const float wordY = capTop - logo::kCapTop * wordH;
        game.DrawIcon(Icon::Mark, left, capTop, markW, cap, Fade(au::kWhite, alpha));
        game.DrawIcon(Icon::WordVice, wordX, wordY, wordW, wordH, Fade(brand::kText, alpha));
        game.DrawIcon(Icon::WordXUnder, wordX, wordY, wordW, wordH, Fade(brand::kLilac, alpha));
        game.DrawIcon(Icon::WordXOver, wordX, wordY, wordW, wordH, Fade(brand::kAccent, alpha));
        if (neon) DrawNeon(game, wordX, wordY, wordW, wordH, nowMs - openedAtMs_, alpha, aspect);
        logoRight = wordX + wordW;
    } else {
        game.DrawLabel("ViceX", x + au::kPadX, capTop - 0.006f, 0.5f, Fade(brand::kText, alpha), TextAlign::Left, x + w / 2.0f);
        logoRight = x + w / 2.0f;
    }
    if (count > 0) {
        const std::string position = std::to_string(selected + 1) + " / " + std::to_string(count);
        const float chipWidth = game.MeasureLabel(position, au::kChipScale) + 2.0f * au::kChipPadX;
        const float chipX = std::max(logoRight + 0.004f, x + w - au::kPadX - chipWidth);
        const float chipY = y + (au::kHeaderHeight - au::kChipHeight) / 2.0f;
        DrawRoundedBox(game, chipX, chipY, chipWidth, au::kChipHeight, au::kChipHeight / 2.0f, Fade(au::kChip, alpha), aspect);
        game.DrawLabel(position, chipX + chipWidth / 2.0f, chipY + (au::kChipHeight - au::kChipScale * kTextHeightPerScale) / 2.0f,
                       au::kChipScale, Fade(au::kCount, alpha), TextAlign::Center, chipX + chipWidth);
    }
    y += au::kHeaderHeight;

    // The sunset line, edge to edge; red and blue while police chase.
    const float stepW = w / static_cast<float>(au::kAuroraSteps);
    for (int i = 0; i < au::kAuroraSteps; ++i) {
        const float t = (static_cast<float>(i) + 0.5f) / static_cast<float>(au::kAuroraSteps);
        const Rgba color = chase ? accent : au::Dusk(t);
        game.DrawBox(x + stepW * static_cast<float>(i), y, stepW + 0.0005f, au::kAuroraHeight, Fade(color, alpha));
    }
    y += au::kAuroraHeight;

    // Path and page name.
    const float slide = slide_.Value();
    const float listAlpha = alpha * (1.0f - slide);
    const float listX = x + slide * kSubmenuSlide * static_cast<float>(slideDirection_);
    const std::string title = lang::Tr(page.title);
    if (path.empty()) {
        game.DrawLabel(title, x + au::kPadX, y + (titleHeight - au::kTitleScale * kTextHeightPerScale) / 2.0f,
                       au::kTitleScale, Fade(au::kWhite, alpha), TextAlign::Left, x + w - au::kPadX);
    } else {
        const float pathY = y + 0.0125f;
        game.DrawLabel(FitText(game, path, au::kPathScale, w - 2.0f * au::kPadX), x + au::kPadX, pathY, au::kPathScale,
                       Fade(au::kPath, alpha), TextAlign::Left, x + w - au::kPadX);
        game.DrawLabel(title, x + au::kPadX, pathY + 0.021f, au::kTitleScale, Fade(au::kWhite, alpha), TextAlign::Left,
                       x + w - au::kPadX);
    }
    y += titleHeight;

    // Selection: a rounded pill in the section's color, with a short bar, sliding with the highlight.
    if (visible > 0) {
        const float row = std::clamp(highlight_.Value() - static_cast<float>(scrollTop_), 0.0f,
                                     static_cast<float>(visible - 1));
        const float pillX = x + au::kInsetX;
        const float pillW = w - 2.0f * au::kInsetX - (scrolls ? 0.004f : 0.0f);
        const float pillY = y + row * au::kRowHeight + 0.0014f;
        const float pillH = au::kRowHeight - 0.0028f;
        DrawRoundedBox(game, pillX, pillY, pillW, pillH, au::kPillRadius, Fade(accent, alpha * 0.26f), aspect);
        DrawRoundedBox(game, pillX + 0.0016f, pillY + pillH * 0.28f, au::kPillBar, pillH * 0.44f, au::kPillBar * aspect / 2.0f,
                       Fade(brand::Lerp(accent, au::kWhite, 0.25f), alpha), aspect);
    }

    // Pages whose options have icons (the main menu) show them in tiles of the section's color.
    bool pageHasIcons = false;
    for (const auto& item : page.items) pageHasIcons = pageHasIcons || (item.lead != Icon::None && game.HasIcon(item.lead));
    const float tileW = au::kTileSize / aspect;
    const float right = listX + w - au::kPadX - (scrolls ? 0.004f : 0.0f);
    for (int row = 0; row < visible; ++row) {
        const int i = scrollTop_ + row;
        const MenuItem& item = page.items[static_cast<std::size_t>(i)];
        const std::string label = lang::Tr(item.label);
        const float rowY = y + static_cast<float>(row) * au::kRowHeight;
        const float nearness = std::max(0.0f, 1.0f - std::fabs(highlight_.Value() - static_cast<float>(i)));
        const bool isSelected = i == selected;
        const Rgba textColor = Fade(brand::Lerp(au::kLabel, au::kWhite, nearness), listAlpha);
        const Rgba arrowColor = Fade(brand::Lerp(au::kArrow, au::kWhite, nearness * 0.85f), listAlpha);
        const float textY = rowY + (au::kRowHeight - au::kTextScale * kTextHeightPerScale) / 2.0f;
        const float labelX = listX + au::kPadX + (pageHasIcons ? tileW + au::kTileGap : 0.0f);
        if (pageHasIcons && item.lead != Icon::None) {
            const Rgba section = item.type == ItemType::Submenu && item.target >= 0 && item.target < PageCount()
                                     ? GetPage(item.target).accent
                                     : accent;
            const float tileY = rowY + (au::kRowHeight - au::kTileSize) / 2.0f;
            DrawRoundedBox(game, listX + au::kPadX, tileY, tileW, au::kTileSize, au::kTileRadius,
                           Fade(section, listAlpha * (0.2f + 0.14f * nearness)), aspect);
            const float iconW = au::kTileIcon / aspect;
            game.DrawIcon(item.lead, listX + au::kPadX + (tileW - iconW) / 2.0f, tileY + (au::kTileSize - au::kTileIcon) / 2.0f,
                          iconW, au::kTileIcon, Fade(brand::Lerp(section, au::kWhite, 0.3f + 0.4f * nearness), listAlpha));
        }

        // What the row shows on its right comes first: its name ends before it.
        const bool rowIcon = item.icon != Icon::None && !(pageHasIcons && item.icon == item.lead);
        const float arrowWidth = kIconSize / aspect;
        const float gap = 0.003f;
        std::string value;
        std::string countText;
        float rightWidth = 0.0f;
        switch (item.type) {
            case ItemType::Submenu: {
                const int options = TargetCount(item);
                if (options > 0) countText = std::to_string(options);
                rightWidth = arrowWidth + (countText.empty() ? 0.0f : game.MeasureLabel(countText, au::kCountScale) + 0.005f);
                break;
            }
            case ItemType::Action:
                if (rowIcon) rightWidth = arrowWidth;
                break;
            case ItemType::Choice:
                if (item.index != nullptr && !item.options.empty()) {
                    const int option = std::clamp(*item.index, 0, static_cast<int>(item.options.size()) - 1);
                    const float arrows = isSelected ? 2.0f * (arrowWidth + gap) + 0.008f : 0.0f;
                    value = FitText(game, lang::Tr(item.options[static_cast<std::size_t>(option)]), au::kTextScale,
                                    (right - labelX) * kValueShare - arrows);
                    rightWidth = game.MeasureLabel(value, au::kTextScale) + arrows;
                }
                break;
            case ItemType::Toggle:
                rightWidth = 2.0f * au::kToggleHeight / aspect;
                break;
        }
        const bool favorite = IsFavorite(item.key);
        const float starRoom = favorite ? kStarSize / aspect + 0.004f : 0.0f;
        const float labelRight =
            std::max(labelX, right - rightWidth - (rightWidth > 0.0f ? kLabelGap : 0.0f) - starRoom);
        game.DrawLabel(label, labelX, textY, au::kTextScale, textColor, TextAlign::Left, labelRight);
        if (favorite) {
            const float starX = std::min(labelX + game.MeasureLabel(label, au::kTextScale), labelRight) + 0.004f;
            game.DrawIcon(Icon::Star, starX, rowY + (au::kRowHeight - kStarSize) / 2.0f, kStarSize / aspect, kStarSize,
                          Fade(brand::kFavorites, listAlpha));
        }

        switch (item.type) {
            case ItemType::Submenu:
                DrawRowIcon(game, Icon::Chevron, right, rowY, arrowColor, aspect, au::kRowHeight);
                if (!countText.empty()) {
                    const float countRight = right - arrowWidth - 0.005f;
                    game.DrawLabel(countText, countRight, rowY + (au::kRowHeight - au::kCountScale * kTextHeightPerScale) / 2.0f,
                                   au::kCountScale, Fade(brand::Lerp(au::kCount, au::kWhite, nearness * 0.6f), listAlpha),
                                   TextAlign::Right, countRight);
                }
                break;
            case ItemType::Action:
                if (rowIcon) DrawRowIcon(game, item.icon, right, rowY, arrowColor, aspect, au::kRowHeight);
                break;
            case ItemType::Choice: {
                if (value.empty()) break;
                const Rgba valueColor = Fade(brand::Lerp(au::kValue, au::kWhite, nearness), listAlpha);
                if (!isSelected) {
                    game.DrawLabel(value, right, textY, au::kTextScale, valueColor, TextAlign::Right, right);
                    break;
                }
                // Selected: "< value >" in a capsule.
                const float valueWidth = game.MeasureLabel(value, au::kTextScale);
                const float capsuleW = valueWidth + 2.0f * (arrowWidth + gap) + 0.008f;
                const float capsuleX = right - capsuleW + 0.004f;
                DrawRoundedBox(game, capsuleX, rowY + (au::kRowHeight - au::kCapsuleHeight) / 2.0f, capsuleW, au::kCapsuleHeight,
                               au::kCapsuleHeight / 2.0f, Fade(au::kCapsule, listAlpha), aspect);
                const float valueRight = right - arrowWidth - gap;
                game.DrawLabel(value, valueRight, textY, au::kTextScale, valueColor, TextAlign::Right, valueRight);
                DrawRowIcon(game, Icon::ArrowLeft, valueRight - valueWidth - gap, rowY, valueColor, aspect, au::kRowHeight);
                DrawRowIcon(game, Icon::Chevron, right, rowY, valueColor, aspect, au::kRowHeight);
                break;
            }
            case ItemType::Toggle: {
                const float knob = item.knob.Value();
                const float th = au::kToggleHeight;
                const float tw = 2.0f * th / aspect;
                const float tx = right - tw;
                const float ty = rowY + (au::kRowHeight - th) / 2.0f;
                game.DrawIcon(Icon::ToggleFill, tx, ty, tw, th,
                              Fade(brand::Lerp(Fade(au::kWhite, 0.14f), brand::Lerp(accent, au::kWhite, 0.1f), knob), listAlpha));
                const float kh = th * 0.66f;
                const float kw = kh / aspect;
                const float pad = (th - kh) / 2.0f / aspect;
                game.DrawIcon(Icon::ToggleKnob, tx + pad + knob * (tw - 2.0f * pad - kw), ty + (th - kh) / 2.0f, kw, kh,
                              Fade(au::kWhite, listAlpha * (0.7f + 0.3f * knob)));
                break;
            }
        }
    }

    // Scrollbar: a thin rounded thumb, no track.
    if (scrolls) {
        const float barW = 0.0022f;
        const float trackX = x + w - barW - 0.0035f;
        const float thumbHeight = listHeight * static_cast<float>(visible) / static_cast<float>(count);
        const float thumbY = y + listHeight * static_cast<float>(scrollTop_) / static_cast<float>(count);
        DrawRoundedBox(game, trackX, thumbY, barW, thumbHeight, barW * aspect / 2.0f, Fade(au::kWhite, alpha * 0.22f), aspect);
    }
    y += listHeight;

    // Footer: what the selected option does (two lines kept free, so the keys never move), then the keys.
    if (showHelp) {
        const float textRight = x + w - au::kPadX;
        game.DrawBox(x + au::kPadX, y + au::kFooterPad * 0.5f, w - 2.0f * au::kPadX, holo::kLine, Fade(au::kSeparator, alpha));
        const float lineY = y + au::kFooterPad * 1.1f;
        if (const MenuItem* item = SelectedItem()) {
            const std::string help = HelpOf(*item);
            const auto lines = WrapText(game, help, au::kHelpScale, w - 2.0f * au::kPadX, kHelpLines);
            for (std::size_t l = 0; l < lines.size(); ++l) {
                game.DrawLabel(lines[l], x + au::kPadX, lineY + static_cast<float>(l) * au::kHelpLineHeight, au::kHelpScale,
                               Fade(au::kHelp, listAlpha), TextAlign::Left, textRight);
            }
        }
        const float keyY = lineY + au::kHelpLineHeight * kHelpLines + au::kFooterPad * 0.4f;
        const float keyTextY = keyY + (au::kKeyHeight - au::kKeyScale * kTextHeightPerScale) / 2.0f;
        const float hintTextY = keyY + (au::kKeyHeight - au::kHintScale * kTextHeightPerScale) / 2.0f;
        float keyX = x + au::kPadX;
        for (const auto& hint : ob::kKeyHints) {
            const float capWidth = std::max(au::kKeyHeight / aspect, game.MeasureLabel(hint.key, au::kKeyScale) + 2.0f * au::kKeyPadX);
            const std::string action = lang::Tr(hint.action);
            const float actionWidth = game.MeasureLabel(action, au::kHintScale);
            if (keyX + capWidth + au::kKeyGap + actionWidth > textRight) break;
            DrawRoundedBox(game, keyX, keyY, capWidth, au::kKeyHeight, au::kKeyRadius, Fade(au::kKeyCap, alpha), aspect);
            game.DrawLabel(hint.key, keyX + capWidth / 2.0f, keyTextY, au::kKeyScale, Fade(au::kKeyText, alpha),
                           TextAlign::Center, keyX + capWidth);
            keyX += capWidth + au::kKeyGap;
            game.DrawLabel(action, keyX, hintTextY, au::kHintScale, Fade(au::kHint, alpha), TextAlign::Left, textRight);
            keyX += actionWidth + au::kHintGap;
        }
    }
    return kY + height;
}

float Menu::DrawSidebar(Canvas& game, double nowMs, float aspect) {
    const float open = openAnim_.Value();
    const float alpha = open;
    const float baseX = rightSide ? 1.0f - kX - sb::kWidth : kX;
    const float x = baseX + (rightSide ? 1.0f : -1.0f) * (1.0f - open) * kOpenSlide;
    const float y = kY;
    const Rgba accent = accent_.Value();
    PrepareRows(nowMs);  // the toggles' knobs

    // Where the focus is: on the sections (the main menu is the page) or on a section's options.
    const bool sideFocus = stack_.size() == 1;
    const Page& mainPage = GetPage(stack_.front().page);
    const int sectionIndex = stack_.front().selected;
    const MenuItem* section = sectionIndex >= 0 && sectionIndex < static_cast<int>(mainPage.items.size())
                                  ? &mainPage.items[static_cast<std::size_t>(sectionIndex)]
                                  : nullptr;
    const bool sectionOpens =
        section != nullptr && section->type == ItemType::Submenu && section->target >= 0 && section->target < PageCount();
    // The page on the right: the open one, or a preview of the selected section's.
    int listPage = -1;
    if (!sideFocus) {
        listPage = stack_.back().page;
        sidebarPreview_ = -1;
    } else if (sectionOpens) {
        listPage = section->target;
        if (sidebarPreview_ != listPage && (listPage == favoritesPage_ || listPage == recentPage_ || listPage == activePage_)) RebuildQuickPage(listPage);
        sidebarPreview_ = listPage;
    }
    const Rgba sectionColor = sectionOpens ? GetPage(section->target).accent : brand::kAccent;

    // The sidebar's rows, with a heading where the group changes.
    std::vector<float> sideY(mainPage.items.size(), 0.0f);
    float sy = y + sb::kSideTop;
    {
        std::string group;
        for (std::size_t i = 0; i < mainPage.items.size(); ++i) {
            const MenuItem& item = mainPage.items[i];
            if (!item.group.empty() && item.group != group) {
                group = item.group;
                sy += sb::kHeading;
            }
            sideY[i] = sy;
            sy += sb::kSideRow;
        }
    }
    const float sideHeight = sy - y + 0.0139f;

    // The list's rows: a window of the page that fits its room, with a gap where the kind changes.
    const Page* list = listPage >= 0 ? &GetPage(listPage) : nullptr;
    const int count = list != nullptr ? static_cast<int>(list->items.size()) : 0;
    const float room = static_cast<float>(sb::kListRows) * sb::kRow + static_cast<float>(sb::kListGaps) * sb::kGap;
    auto gapBefore = [&](int i) {
        return i > 0 && sb::Kind(list->items[static_cast<std::size_t>(i)]) != sb::Kind(list->items[static_cast<std::size_t>(i - 1)]);
    };
    auto fits = [&](int first, int last) {
        float h = 0.0f;
        for (int i = first; i <= last; ++i) h += sb::kRow + (i > first && gapBefore(i) ? sb::kGap : 0.0f);
        return h <= room + 0.0001f;
    };
    const int selected = sideFocus ? -1 : stack_.back().selected;
    int top = 0;
    if (!sideFocus && count > 0) {
        top = std::clamp(scrollTop_, 0, count - 1);
        if (selected < top) top = selected;
        while (top < selected && !fits(top, selected)) ++top;
        while (top > 0 && fits(top - 1, count - 1)) --top;  // no empty room under the last row
        scrollTop_ = top;
    }
    int last = top - 1;
    while (last + 1 < count && fits(top, last + 1)) ++last;
    const bool scrolls = count > 0 && (top > 0 || last < count - 1);

    const float listHeight = sb::kTitleBlock + room + 0.0083f + (showHelp ? sb::kDetailHeight + sb::kKeysHeight : 0.0139f);
    const float height = std::max(sideHeight, listHeight);

    // The panel: a soft shadow under it, the accent's light behind it showing
    // round its top, then the glass, lit from above. The sidebar a touch
    // lighter, the accent's light pooled at the logo, and a line of light between the two.
    const float rx = sb::kRadius / aspect;
    DrawHalo(game, x, y, sb::kWidth, height, sb::kRadius, sb::kShadowSpread, Fade(sb::kShadow, alpha), aspect);
    DrawGlow(game, x + sb::kWidth / 2.0f, y + 0.01f, sb::kWidth * aspect * 1.2f, 0.17f, Fade(accent, alpha * 0.5f), aspect);
    constexpr float kPixel = 0.001f;
    DrawRoundedBox(game, x - kPixel / aspect, y - kPixel, sb::kWidth + 2.0f * kPixel / aspect, height + 2.0f * kPixel, sb::kRadius + kPixel,
                   Fade(sb::kEdge, alpha), aspect);
    DrawRoundedBox(game, x, y, sb::kWidth, height, sb::kRadius, Fade(sb::kPanel, alpha), aspect);
    DrawSheen(game, x, y, sb::kWidth, sb::kRadius, height * 0.45f, Fade(brand::Lerp(sb::kSheen, Fade(accent, sb::kSheen.a / 255.0f), 0.5f), alpha),
              aspect);
    DrawRoundedBox(game, x, y, sb::kSideWidth, height, sb::kRadius, Fade(sb::kSideFill, alpha), aspect);
    DrawGlow(game, x + sb::kSideWidth * 0.32f, y + 0.026f, 0.30f, 0.15f, Fade(accent, alpha * 0.16f), aspect);
    game.DrawIcon(Icon::Line, x + rx, y, sb::kWidth - 2.0f * rx, 0.0012f,
                  Fade(brand::Lerp(sb::kRim, Fade(accent, sb::kRim.a / 255.0f), 0.45f), alpha));
    game.DrawIcon(Icon::LineUp, x + sb::kSideWidth, y + 0.0194f, 0.0009f, height - 0.0389f, Fade(sb::kSeparator, alpha));

    // Sidebar: the logo, the headings and the sections.
    // The logo as wide as the sidebar, less its margins (the developer's
    // choice, 2026-12-17), and heavier than the artwork.
    const float px = 0.0011f / aspect;  // about a pixel
    const float logoWidth = sb::kSideWidth - 2.0f * sb::kLogoMargin - 2.0f * px;
    const float cap =
        std::min(0.036f, logoWidth * aspect / (logo::kMarkAspect + ob::kLogoGap + logo::kWordAspect / logo::kCapHeight));
    const float capTop = y + sb::kLogoMiddle - cap / 2.0f;
    if (game.HasIcon(Icon::Mark) && game.HasIcon(Icon::WordVice)) {
        const float markW = cap * logo::kMarkAspect / aspect;
        const float wordH = cap / logo::kCapHeight;
        const float wordW = wordH * logo::kWordAspect / aspect;
        const float gap = cap * ob::kLogoGap / aspect;
        const float left = x + sb::kLogoMargin;
        const float wordX = left + markW + gap;
        const float wordY = capTop - logo::kCapTop * wordH;
        // Each layer three times, a pixel apart: thicker strokes.
        constexpr float kHeavy[] = {0.0f, 1.0f, 2.0f};
        for (const float k : kHeavy) game.DrawIcon(Icon::Mark, left + k * px, capTop, markW, cap, Fade(sb::kWhite, alpha));
        for (const float k : kHeavy) game.DrawIcon(Icon::WordVice, wordX + k * px, wordY, wordW, wordH, Fade(brand::kText, alpha));
        for (const float k : kHeavy) game.DrawIcon(Icon::WordXUnder, wordX + k * px, wordY, wordW, wordH, Fade(brand::kLilac, alpha));
        for (const float k : kHeavy) game.DrawIcon(Icon::WordXOver, wordX + k * px, wordY, wordW, wordH, Fade(brand::kAccent, alpha));
        if (neon) DrawNeon(game, wordX, wordY, wordW, wordH, nowMs - openedAtMs_, alpha, aspect);
    } else {
        game.DrawLabel("ViceX", x + sb::kTileX, capTop - 0.004f, 0.4f, Fade(brand::kText, alpha), TextAlign::Left,
                       x + sb::kSideWidth);
    }
    if (!sideY.empty()) {
        // The pill slides with the selection while the sections have the focus, and rests on the open one after.
        const float pillRow = std::clamp(sideFocus ? highlight_.Value() : static_cast<float>(sectionIndex), 0.0f,
                                         static_cast<float>(sideY.size() - 1));
        const int below = static_cast<int>(std::floor(pillRow));
        const int above = std::min(below + 1, static_cast<int>(sideY.size()) - 1);
        const float t = pillRow - static_cast<float>(below);
        const float pillY = brand::Lerp(sideY[static_cast<std::size_t>(below)], sideY[static_cast<std::size_t>(above)], t) +
                            (sb::kSideRow - sb::kPillHeight) / 2.0f;
        const float pillX = x + sb::kSidePill;
        const float pillW = sb::kSideWidth - 2.0f * sb::kSidePill;
        const float pillCy = pillY + sb::kPillHeight / 2.0f;
        if (sideFocus) {
            // Lit: light pooled round it, brightest at its left where the marker is.
            DrawGlow(game, pillX + pillW / 2.0f, pillCy, pillW * aspect * 1.15f, sb::kPillHeight * 2.6f, Fade(accent, alpha * 0.2f),
                     aspect);
            DrawRoundedBox(game, pillX, pillY, pillW, sb::kPillHeight, sb::kPillRadius, Fade(accent, alpha * 0.2f), aspect);
            DrawLitLeft(game, pillX, pillY, sb::kPillHeight, sb::kPillRadius, pillW * 0.75f, Fade(accent, alpha * 0.26f), aspect);
        } else {
            DrawRoundedBox(game, pillX, pillY, pillW, sb::kPillHeight, sb::kPillRadius, Fade(sb::kInactivePill, alpha), aspect);
        }
        DrawMarker(game, pillX + 0.0012f, pillCy, sb::kPillHeight * 0.48f, Fade(accent, alpha * (sideFocus ? 1.0f : 0.55f)), aspect);
    }
    {
        std::string group;
        for (std::size_t i = 0; i < mainPage.items.size(); ++i) {
            const MenuItem& item = mainPage.items[i];
            if (!item.group.empty() && item.group != group) {
                group = item.group;
                game.DrawLabel(lang::Tr(group), x + sb::kTileX + 0.002f, sideY[i] - sb::kHeading + 0.0056f, sb::kHeadingScale,
                               Fade(sb::kHeadingText, alpha), TextAlign::Left, x + sb::kSideWidth - sb::kTileX);
            }
            const float cy = sideY[i] + sb::kSideRow / 2.0f;
            const bool isSection = static_cast<int>(i) == sectionIndex;
            const Rgba color = item.type == ItemType::Submenu && item.target >= 0 && item.target < PageCount()
                                   ? GetPage(item.target).accent
                                   : brand::kAccent;
            const float tileW = sb::kTile / aspect;
            const float tileCx = x + sb::kTileX + tileW / 2.0f;
            // The open section's tile glows in its color; every tile has a gloss on its upper half.
            if (isSection) {
                DrawGlow(game, tileCx, cy, sb::kTile * 2.7f, sb::kTile * 2.7f, Fade(color, alpha * (sideFocus ? 0.5f : 0.32f)), aspect);
            }
            DrawRoundedBox(game, x + sb::kTileX, cy - sb::kTile / 2.0f, tileW, sb::kTile, sb::kTileRadius, Fade(color, alpha),
                           aspect);
            DrawGlow(game, tileCx, cy - sb::kTile * 0.24f, sb::kTile * 0.92f, sb::kTile * 0.62f, Fade(sb::kGloss, alpha), aspect);
            if (item.lead != Icon::None && game.HasIcon(item.lead)) {
                const float iconW = sb::kTileIcon / aspect;
                game.DrawIcon(item.lead, x + sb::kTileX + (tileW - iconW) / 2.0f, cy - sb::kTileIcon / 2.0f, iconW, sb::kTileIcon,
                              Fade(sb::kWhite, alpha));
            }
            game.DrawLabel(lang::Tr(item.label), x + sb::kSideLabelX, cy - sb::kSideScale * kTextHeightPerScale / 2.0f,
                           sb::kSideScale, Fade(isSection ? sb::kText : sb::kSideText, alpha), TextAlign::Left,
                           x + sb::kSideWidth - sb::kSidePill - 0.003f);
        }
    }

    // The list: path, page name and position, then its cards.
    const float lx = x + sb::kSideWidth;
    const float slide = sideFocus ? 0.0f : slide_.Value();
    const float listAlpha = alpha * (1.0f - slide);
    const float listX = lx + slide * kSubmenuSlide * static_cast<float>(slideDirection_);
    const float right = listX + sb::kListWidth - sb::kPadX;
    {
        std::string path;
        for (std::size_t level = 1; level + 1 < stack_.size(); ++level) {
            if (!path.empty()) path += "  \xE2\x80\xBA  ";  // U+203A
            path += lang::Tr(GetPage(stack_[level].page).title);
        }
        const std::string title = list != nullptr      ? lang::Tr(list->title)
                                  : section != nullptr ? lang::Tr(section->label)
                                                       : std::string();
        const float titleY = y + (path.empty() ? 0.0278f : 0.0389f);
        if (!path.empty()) {
            game.DrawLabel(FitText(game, path, sb::kPathScale, sb::kListWidth - 2.0f * sb::kPadX), listX + sb::kPadX, y + 0.0194f,
                           sb::kPathScale, Fade(accent, listAlpha), TextAlign::Left, right);
        }
        float titleRight = right;
        if (!sideFocus && count > 0) {
            const std::string position = std::to_string(selected + 1) + " / " + std::to_string(count);
            const float positionY = titleY + (sb::kTitleScale - sb::kCountScale) * kTextHeightPerScale * 0.62f;
            game.DrawLabel(position, right, positionY, sb::kCountScale, Fade(sb::kSub, listAlpha), TextAlign::Right, right);
            titleRight = right - game.MeasureLabel(position, sb::kCountScale) - 0.006f;
        }
        game.DrawLabel(title, listX + sb::kPadX, titleY, sb::kTitleScale, Fade(sb::kText, listAlpha), TextAlign::Left, titleRight);
        // Under the page's name, a line of the accent that fades out to the right.
        game.DrawIcon(Icon::FadeRight, listX + sb::kPadX, y + sb::kTitleBlock - 0.0105f, sb::kListWidth * 0.46f, 0.0017f,
                      Fade(accent, listAlpha * 0.9f));
    }
    const float listTop = y + sb::kTitleBlock;
    std::vector<float> rowY(static_cast<std::size_t>(std::max(0, last - top + 1)), 0.0f);
    {
        float ry = listTop;
        for (int i = top; i <= last; ++i) {
            if (i > top && gapBefore(i)) ry += sb::kGap;
            rowY[static_cast<std::size_t>(i - top)] = ry;
            ry += sb::kRow;
        }
    }
    const float cardX = listX + sb::kCardX;
    const float cardW = sb::kListWidth - 2.0f * sb::kCardX - (scrolls ? 0.004f : 0.0f);
    // The cards behind the rows, one for each run of a kind.
    for (int i = top; i <= last;) {
        int end = i;
        while (end + 1 <= last && !gapBefore(end + 1)) ++end;
        const float cardTop = rowY[static_cast<std::size_t>(i - top)];
        const float cardBottom = rowY[static_cast<std::size_t>(end - top)] + sb::kRow;
        DrawRoundedBox(game, cardX, cardTop, cardW, cardBottom - cardTop, sb::kCardRadius, Fade(sb::kCard, listAlpha), aspect);
        const float edge = sb::kCardRadius / aspect;
        game.DrawIcon(Icon::Line, cardX + edge, cardTop, cardW - 2.0f * edge, 0.0009f, Fade(sb::kCardEdge, listAlpha));
        i = end + 1;
    }
    // The selection's pill, sliding between rows (and across a gap) with the highlight.
    if (!sideFocus && selected >= top && selected <= last) {
        const float h = std::clamp(highlight_.Value(), static_cast<float>(top), static_cast<float>(last));
        const int below = static_cast<int>(std::floor(h));
        const int above = std::min(below + 1, last);
        const float t = h - static_cast<float>(below);
        const float pillY = brand::Lerp(rowY[static_cast<std::size_t>(below - top)], rowY[static_cast<std::size_t>(above - top)], t);
        // Lit: light pooled round it and onto the rows beside it, brightest at its left, with the marker there.
        const float pillCy = pillY + sb::kRow / 2.0f;
        DrawGlow(game, cardX + cardW / 2.0f, pillCy, cardW * aspect * 1.08f, sb::kRow * 2.7f, Fade(accent, listAlpha * 0.2f), aspect);
        DrawRoundedBox(game, cardX, pillY, cardW, sb::kRow, sb::kCardRadius * 0.9f, Fade(accent, listAlpha * 0.19f), aspect);
        DrawLitLeft(game, cardX, pillY, sb::kRow, sb::kCardRadius * 0.9f, cardW * 0.7f, Fade(accent, listAlpha * 0.27f), aspect);
        DrawMarker(game, cardX + 0.0014f, pillCy, sb::kRow * 0.46f, Fade(accent, listAlpha), aspect);
    }
    const float arrowWidth = kIconSize / aspect;
    for (int i = top; i <= last; ++i) {
        const MenuItem& item = list->items[static_cast<std::size_t>(i)];
        const float ry = rowY[static_cast<std::size_t>(i - top)];
        const float cy = ry + sb::kRow / 2.0f;
        const bool isSelected = i == selected;
        const float nearness = sideFocus ? 0.0f : std::max(0.0f, 1.0f - std::fabs(highlight_.Value() - static_cast<float>(i)));
        const Rgba textColor = Fade(sideFocus ? sb::kDim : brand::Lerp(sb::kText, sb::kWhite, nearness), listAlpha);
        // The selected row's name steps right as the selection arrives, clear of the marker.
        const float labelX = cardX + 0.0094f + nearness * 0.003f;
        const float rowRight = cardX + cardW - 0.0094f;
        const float textY = cy - sb::kRowScale * kTextHeightPerScale / 2.0f;
        const float valueY = cy - sb::kValueScale * kTextHeightPerScale / 2.0f;

        // What the row shows on its right comes first: its name ends before it.
        std::string value;
        std::string countText;
        float rightWidth = 0.0f;
        switch (item.type) {
            case ItemType::Submenu: {
                const int options = TargetCount(item);
                if (options > 0) countText = std::to_string(options);
                rightWidth = arrowWidth + (countText.empty() ? 0.0f : game.MeasureLabel(countText, sb::kValueScale) + 0.005f);
                break;
            }
            case ItemType::Action:
                if (item.icon != Icon::None) rightWidth = arrowWidth;
                break;
            case ItemType::Choice:
                if (item.index != nullptr && !item.options.empty()) {
                    const int option = std::clamp(*item.index, 0, static_cast<int>(item.options.size()) - 1);
                    const float arrows = isSelected ? 2.0f * (arrowWidth + 0.003f) + 0.008f : 0.0f;
                    value = FitText(game, lang::Tr(item.options[static_cast<std::size_t>(option)]), sb::kValueScale,
                                    (rowRight - labelX) * kValueShare - arrows);
                    rightWidth = game.MeasureLabel(value, sb::kValueScale) + arrows;
                }
                break;
            case ItemType::Toggle:
                rightWidth = 1.7f * sb::kToggleHeight / aspect;
                break;
        }
        const bool favorite = IsFavorite(item.key);
        const float starRoom = favorite ? kStarSize / aspect + 0.004f : 0.0f;
        const float labelRight = std::max(labelX, rowRight - rightWidth - (rightWidth > 0.0f ? kLabelGap : 0.0f) - starRoom);
        const std::string label = lang::Tr(item.label);
        game.DrawLabel(label, labelX, textY, sb::kRowScale, textColor, TextAlign::Left, labelRight);
        if (favorite) {
            const float starX = std::min(labelX + game.MeasureLabel(label, sb::kRowScale), labelRight) + 0.004f;
            game.DrawIcon(Icon::Star, starX, cy - kStarSize / 2.0f, kStarSize / aspect, kStarSize, Fade(brand::kFavorites, listAlpha));
        }
        switch (item.type) {
            case ItemType::Submenu:
                DrawRowIcon(game, Icon::Chevron, rowRight, ry, Fade(sb::kTer, listAlpha), aspect, sb::kRow);
                if (!countText.empty()) {
                    const float countRight = rowRight - arrowWidth - 0.005f;
                    game.DrawLabel(countText, countRight, valueY, sb::kValueScale, Fade(sb::kSub, listAlpha), TextAlign::Right,
                                   countRight);
                }
                break;
            case ItemType::Action:
                if (item.icon != Icon::None) DrawRowIcon(game, item.icon, rowRight, ry, Fade(sb::kTer, listAlpha), aspect, sb::kRow);
                break;
            case ItemType::Choice: {
                if (value.empty()) break;
                if (!isSelected) {
                    game.DrawLabel(value, rowRight, valueY, sb::kValueScale, Fade(sb::kSub, listAlpha), TextAlign::Right, rowRight);
                    break;
                }
                // Selected: "< value >" in a capsule.
                const float valueWidth = game.MeasureLabel(value, sb::kValueScale);
                const float capsuleW = valueWidth + 2.0f * (arrowWidth + 0.003f) + 0.008f;
                DrawRoundedBox(game, rowRight - capsuleW + 0.004f, cy - sb::kCapsuleHeight / 2.0f, capsuleW, sb::kCapsuleHeight,
                               sb::kCapsuleHeight / 2.0f, Fade(brand::Lerp(sb::kCapsule, Fade(accent, 0.3f), 0.6f), listAlpha), aspect);
                const float valueRight = rowRight - arrowWidth - 0.003f;
                game.DrawLabel(value, valueRight, valueY, sb::kValueScale, Fade(sb::kText, listAlpha), TextAlign::Right, valueRight);
                DrawRowIcon(game, Icon::ArrowLeft, valueRight - valueWidth - 0.003f, ry, Fade(sb::kText, listAlpha), aspect, sb::kRow);
                DrawRowIcon(game, Icon::Chevron, rowRight, ry, Fade(sb::kText, listAlpha), aspect, sb::kRow);
                break;
            }
            case ItemType::Toggle: {
                // A previewed list hasn't animated its knobs: they show the value as it is.
                const float knob = sideFocus ? (item.value != nullptr && *item.value ? 1.0f : 0.0f) : item.knob.Value();
                const float th = sb::kToggleHeight;
                const float tw = 1.7f * th / aspect;
                const float tx = rowRight - tw;
                const float ty = cy - th / 2.0f;
                // On, the track glows in the accent; the knob casts a small shadow.
                if (knob > 0.0f) DrawGlow(game, tx + tw / 2.0f, cy, tw * aspect * 1.7f, th * 2.3f, Fade(accent, listAlpha * 0.38f * knob), aspect);
                game.DrawIcon(Icon::ToggleFill, tx, ty, tw, th, Fade(brand::Lerp(Fade(sb::kWhite, 0.14f), accent, knob), listAlpha));
                const float kh = th * 0.8f;
                const float kw = kh / aspect;
                const float pad = (th - kh) / 2.0f / aspect;
                const float kx = tx + pad + knob * (tw - 2.0f * pad - kw);
                DrawGlow(game, kx + kw / 2.0f, cy + kh * 0.1f, kh * 1.45f, kh * 1.45f, Fade(Rgba{0, 0, 0, 255}, listAlpha * 0.32f), aspect);
                game.DrawIcon(Icon::ToggleKnob, kx, ty + (th - kh) / 2.0f, kw, kh, Fade(sb::kWhite, listAlpha));
                break;
            }
        }
        // A hairline between two rows of a card, but not along the selection.
        if (i < last && !gapBefore(i + 1) && i != selected && i + 1 != selected) {
            game.DrawBox(labelX, ry + sb::kRow - 0.0004f, cardX + cardW - labelX, 0.0008f, Fade(sb::kHair, listAlpha));
        }
    }
    // Scrollbar: a thin rounded thumb, when the page holds more than fits.
    if (scrolls) {
        const float barW = 0.0018f;
        const float trackX = lx + sb::kListWidth - barW - 0.0035f;
        const float shown = static_cast<float>(last - top + 1);
        const float thumbH = room * shown / static_cast<float>(count);
        const float thumbY = listTop + (room - thumbH) * static_cast<float>(top) / std::max(1.0f, static_cast<float>(count) - shown);
        DrawRoundedBox(game, trackX, thumbY, barW, thumbH, barW * aspect / 2.0f, Fade(brand::Lerp(sb::kWhite, accent, 0.5f), alpha * 0.42f),
                       aspect);
    }

    if (!showHelp) return y + height;

    // The card about the selection: its section's tile, its name, its state and what it does.
    const MenuItem* about = sideFocus ? section : SelectedItem();
    const float cardY = y + height - sb::kKeysHeight - sb::kDetailHeight;
    if (about != nullptr) {
        const float cardLeft = lx + sb::kCardX;
        const float cardRight = lx + sb::kListWidth - sb::kCardX;
        DrawRoundedBox(game, cardLeft, cardY, cardRight - cardLeft, sb::kDetailHeight, sb::kCardRadius, Fade(sb::kCard, alpha * 1.2f),
                       aspect);
        const float cardEdge = sb::kCardRadius / aspect;
        game.DrawIcon(Icon::Line, cardLeft + cardEdge, cardY, cardRight - cardLeft - 2.0f * cardEdge, 0.0009f, Fade(sb::kCardEdge, alpha));
        const float tileX = cardLeft + 0.0094f;
        const float tileW = sb::kDetailTile / aspect;
        const float tileY = cardY + 0.0139f;
        const float tileCx = tileX + tileW / 2.0f, tileCy = tileY + sb::kDetailTile / 2.0f;
        DrawGlow(game, tileCx, tileCy, sb::kDetailTile * 2.6f, sb::kDetailTile * 2.6f, Fade(sectionColor, alpha * 0.4f), aspect);
        DrawRoundedBox(game, tileX, tileY, tileW, sb::kDetailTile, sb::kTileRadius * 1.4f, Fade(sectionColor, alpha), aspect);
        DrawGlow(game, tileCx, tileCy - sb::kDetailTile * 0.24f, sb::kDetailTile * 0.92f, sb::kDetailTile * 0.62f, Fade(sb::kGloss, alpha),
                 aspect);
        const Icon sectionIcon = section != nullptr ? section->lead : Icon::None;
        if (sectionIcon != Icon::None && game.HasIcon(sectionIcon)) {
            const float iconH = sb::kDetailTile * 0.6f;
            game.DrawIcon(sectionIcon, tileX + (tileW - iconH / aspect) / 2.0f, tileY + (sb::kDetailTile - iconH) / 2.0f,
                          iconH / aspect, iconH, Fade(sb::kWhite, alpha));
        }
        // Its state: on or off, the value, or how many options it opens.
        std::string state;
        Rgba stateColor = sb::kSub;
        if (about->type == ItemType::Toggle && about->value != nullptr) {
            state = lang::Tr(*about->value ? "On" : "Off");
            if (*about->value) stateColor = sb::kOn;
        } else if (about->type == ItemType::Choice && about->index != nullptr && !about->options.empty()) {
            const int option = std::clamp(*about->index, 0, static_cast<int>(about->options.size()) - 1);
            state = lang::Tr(about->options[static_cast<std::size_t>(option)]);
        } else if (about->type == ItemType::Submenu) {
            const int options = TargetCount(*about);
            if (options >= 0) state = lang::Tr(std::to_string(options) + (options == 1 ? " option" : " options"));
        }
        // What it costs or leaves in the save, beside its state.
        const std::string more = NoteOf(*about);
        const float textX = tileX + tileW + 0.0078f;
        const float textRight = cardRight - 0.0094f;
        const float nameY = state.empty() && more.empty() ? tileY + (sb::kDetailTile - sb::kDetailTitleScale * kTextHeightPerScale) / 2.0f
                                          : tileY - 0.0014f;
        game.DrawLabel(FitText(game, lang::Tr(about->label), sb::kDetailTitleScale, textRight - textX), textX, nameY,
                       sb::kDetailTitleScale, Fade(sb::kText, alpha), TextAlign::Left, textRight);
        if (!state.empty()) {
            game.DrawLabel(FitText(game, state, sb::kDetailScale, textRight - textX), textX, tileY + 0.0222f, sb::kDetailScale,
                           Fade(stateColor, alpha), TextAlign::Left, textRight);
        }
        if (!more.empty()) {
            const float gap = 0.0062f;
            const float after = state.empty() ? textX : textX + game.MeasureLabel(state, sb::kDetailScale) + gap;
            // A long state leaves no room: the note is the one that goes.
            if (textRight - after > 0.03f) {
                game.DrawLabel(FitText(game, more, sb::kDetailScale, textRight - after), after, tileY + 0.0222f, sb::kDetailScale,
                               Fade(sb::kSub, alpha), TextAlign::Left, textRight);
            }
        }
        const std::string help = lang::Tr(about->help.empty() ? DefaultHelp(*about) : about->help);
        const auto lines = WrapText(game, help, sb::kDetailScale, textRight - tileX, 2);
        for (std::size_t l = 0; l < lines.size(); ++l) {
            game.DrawLabel(lines[l], tileX, cardY + 0.0625f + static_cast<float>(l) * sb::kDetailLine, sb::kDetailScale,
                           Fade(sb::kSub, alpha), TextAlign::Left, textRight);
        }
    }

    // The keys, under the card.
    const float keyY = y + height - sb::kKeysHeight + (sb::kKeysHeight - sb::kKeyHeight) / 2.0f - 0.0028f;
    const float keyTextY = keyY + (sb::kKeyHeight - sb::kKeyScale * kTextHeightPerScale) / 2.0f;
    const float hintTextY = keyY + (sb::kKeyHeight - sb::kHintScale * kTextHeightPerScale) / 2.0f;
    const float keysRight = lx + sb::kListWidth - sb::kPadX;
    float keyX = lx + sb::kPadX;
    for (const auto& hint : ob::kKeyHints) {
        const float capWidth = std::max(sb::kKeyHeight / aspect, game.MeasureLabel(hint.key, sb::kKeyScale) + 2.0f * sb::kKeyPadX);
        const std::string action = lang::Tr(hint.action);
        const float actionWidth = game.MeasureLabel(action, sb::kHintScale);
        if (keyX + capWidth + 0.003f + actionWidth > keysRight) break;
        DrawRoundedBox(game, keyX, keyY, capWidth, sb::kKeyHeight, sb::kKeyRadius, Fade(sb::kKeyCap, alpha), aspect);
        game.DrawIcon(Icon::Line, keyX + sb::kKeyRadius / aspect, keyY, capWidth - 2.0f * sb::kKeyRadius / aspect, 0.0009f,
                      Fade(sb::kCardEdge, alpha));
        game.DrawLabel(hint.key, keyX + capWidth / 2.0f, keyTextY, sb::kKeyScale, Fade(sb::kKeyText, alpha), TextAlign::Center,
                       keyX + capWidth);
        keyX += capWidth + 0.003f;
        game.DrawLabel(action, keyX, hintTextY, sb::kHintScale, Fade(sb::kTer, alpha), TextAlign::Left, keysRight);
        keyX += actionWidth + 0.0078f;
    }
    return y + height;
}

// The selected option's picture, beside the menu at its top, in a frame of
// the panel's own color. `reach`: how wide the menu is on the screen.
void Menu::DrawItemPicture(IGame& game, float reach) {
    const MenuItem* item = SelectedItem();
    if (item == nullptr || item->picture.empty()) return;
    std::string name = item->picture;
    if (const auto hole = name.find("{}"); hole != std::string::npos) {
        name.replace(hole, 2, std::to_string((item->index != nullptr ? *item->index : 0) + 1));
    }
    if (!game.HasPicture(name)) return;
    constexpr float kPictureWidth = 0.17f, kFrame = 0.004f, kGapX = 0.008f;
    const float aspect = std::max(0.5f, game.AspectRatio());
    const float height = kPictureWidth * aspect * 9.0f / 16.0f, frameX = kFrame / aspect;
    const float alpha = openAnim_.Value();
    const float x = rightSide ? 1.0f - kX - reach - kGapX - kPictureWidth - frameX : kX + reach + kGapX + frameX;
    DrawRoundedBox(game, x - frameX, kY, kPictureWidth + 2.0f * frameX, height + 2.0f * kFrame, kFrame * 1.5f,
                   Fade(sb::kPanel, alpha), aspect);
    game.DrawPicture(name, x, kY + kFrame, kPictureWidth, height, alpha);
}

void Menu::DrawToast(Canvas& game, double nowMs, float top, float aspect) {
    const double elapsed = nowMs - toastStartMs_;
    const double life = toastMs_ > 0 ? toastMs_ : static_cast<double>(brand::kToastMs);
    if (toast_.empty() || elapsed < 0.0 || elapsed >= life) return;
    // In and out over the same times whatever the notice's lifetime.
    const double in = 0.1 * brand::kToastMs, out = 0.2 * brand::kToastMs;
    float alpha = 1.0f;
    if (elapsed < in) alpha = static_cast<float>(elapsed / in);
    else if (elapsed > life - out) alpha = static_cast<float>((life - elapsed) / out);
    const float lift = elapsed < in && !reduceMotion ? static_cast<float>(1.0 - elapsed / in) * 0.008f : 0.0f;
    const float toastY = top + 0.012f + lift;
    const Rgba accent = accent_.Value();

    // A long notice takes two lines rather than being cut short.
    constexpr float kToastLine = 0.026f;
    const std::string toast = lang::Tr(toast_);
    if (look == MenuLook::Aurora || look == MenuLook::Sidebar) {
        // Sidebar shows Aurora's notice, as wide as its own panel.
        const float width = look == MenuLook::Sidebar ? sb::kWidth : au::kWidth;
        const float baseX = rightSide ? 1.0f - kX - width : kX;
        const auto lines = WrapText(game, toast, au::kTextScale, width - 2.0f * au::kPadX - 0.004f, 2);
        const float height = au::kRowHeight + kToastLine * static_cast<float>(std::max<std::size_t>(1, lines.size()) - 1);
        if (look == MenuLook::Sidebar) {
            DrawHalo(game, baseX, toastY, width, height, au::kPillRadius * 1.4f, sb::kShadowSpread * 0.7f, Fade(sb::kShadow, alpha), aspect);
        }
        DrawRoundedBox(game, baseX, toastY, width, height, au::kPillRadius * 1.4f,
                       Fade(look == MenuLook::Sidebar ? sb::kPanel : au::kPanel, alpha), aspect);
        if (look == MenuLook::Sidebar) {
            DrawSheen(game, baseX, toastY, width, au::kPillRadius * 1.4f, height * 0.5f, Fade(sb::kSheen, alpha), aspect);
        }
        // A short sunset bar on the left, the chase colors while police chase.
        const float barH = height * 0.5f;
        for (int i = 0; i < 6; ++i) {
            const Rgba color = chase ? accent : au::Dusk(static_cast<float>(i) / 5.0f);
            game.DrawBox(baseX + au::kInsetX + 0.001f, toastY + height * 0.25f + barH * static_cast<float>(i) / 6.0f, 0.0024f,
                         barH / 6.0f + 0.0005f, Fade(color, alpha));
        }
        for (std::size_t l = 0; l < lines.size(); ++l) {
            game.DrawLabel(lines[l], baseX + au::kPadX + 0.004f,
                           toastY + (au::kRowHeight - au::kTextScale * kTextHeightPerScale) / 2.0f + kToastLine * static_cast<float>(l),
                           au::kTextScale, Fade(brand::kText, alpha), TextAlign::Left, baseX + width - au::kPadX);
        }
        return;
    }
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
