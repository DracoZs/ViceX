// The ViceX menu: pages of options, navigation, search, favorites, recent
// options, contextual help, animations and drawing. It never calls the game
// directly; it draws through IGame.
#pragma once

#include <functional>
#include <string>
#include <vector>

#include "core/Animation.h"
#include "core/Brand.h"
#include "core/Holo.h"
#include "core/IGame.h"
#include "core/Input.h"

namespace vicex {

enum class ItemType { Submenu, Action, Toggle, Choice };

struct MenuItem {
    ItemType type = ItemType::Action;
    std::string label;
    std::string key;                    // stable name, "Page/Label", for favorites and recents
    std::string help;                   // one line shown under the menu when selected
    int target = -1;                    // Submenu: page to open
    std::function<void()> onSelect;     // Action, or Choice when confirmed with Select
    bool* value = nullptr;              // Toggle
    std::function<void(bool)> onToggle;
    std::vector<std::string> options;   // Choice
    int* index = nullptr;               // Choice
    std::function<void(int)> onChange;  // Choice, when the player moves left or right
    Icon icon = Icon::None;             // Action: drawn on the right
    Icon lead = Icon::None;             // drawn before the label (Obsidian style)
    bool searchable = true;             // shows up in search results and can be a favorite
    std::string group;                  // Sidebar: the heading this main menu row goes under
    AnimatedFloat knob;                 // Toggle switch position: 0 off, 1 on
    std::string picture;                // shown beside the menu while selected, when there's one by that
                                        // name; "{}" in it is the choice's pick, from 1
};

struct Page {
    std::string title;
    brand::Rgba accent;
    std::vector<MenuItem> items;
    // Keys of the items on a sub-page still name the top page ("Player/X"),
    // so favorites, help and the game's Supports() keep working.
    std::string keyPrefix;
};

enum class AccentMode { Reactive, Fixed };

// Obsidian: a solid, rounded panel with the logo in its header. Hologram:
// see-through glass with glowing edges, adjustable in Settings > Hologram.
// Aurora (V2): a rounded ink panel under a sunset line, where you are as a
// path, the selection as a pill and each section's color on its icon.
// Sidebar (V2, the default): the main menu's sections down a sidebar under
// headings, the open section's options beside it in cards by kind, and a
// card about the selected option under them. Left and right move between
// the two.
enum class MenuLook { Obsidian, Hologram, Aurora, Sidebar };

class Menu {
public:
    static constexpr int kMaxFavorites = 20;
    static constexpr int kMaxRecent = 8;

    Menu();

    // Building. The first page added is the main menu. Each Add returns the new
    // item so callers can tweak it right away (the reference is only valid until
    // the next item is added to that page).
    int AddPage(const std::string& title, brand::Rgba accent);
    // Items added to the page get keys "prefix/Label" instead of "Title/Label".
    void SetKeyPrefix(int page, const std::string& prefix) { pages_[static_cast<std::size_t>(page)].keyPrefix = prefix; }
    MenuItem& AddSubmenu(int page, const std::string& label, int target);
    MenuItem& AddAction(int page, const std::string& label, std::function<void()> onSelect);
    MenuItem& AddToggle(int page, const std::string& label, bool* value,
                        std::function<void(bool)> onToggle = {});
    // Left and right cycle the options. Select runs onSelect, or moves to the
    // next option when there is no onSelect.
    MenuItem& AddChoice(int page, const std::string& label, std::vector<std::string> options,
                        int* index, std::function<void(int)> onChange = {},
                        std::function<void()> onSelect = {});
    // Sets the help line of the item with this key. False if there is none.
    bool SetHelp(const std::string& key, const std::string& help);
    void SetPicture(const std::string& key, const std::string& picture);  // MenuItem::picture
    // New labels for a choice (its pick kept when it still fits, else the first).
    bool SetChoices(const std::string& key, std::vector<std::string> options);
    // Removes every option whose key the game doesn't support, then each
    // submenu whose page ended up empty, and drops them from favorites and
    // recent options. Returns how many options were removed.
    int RemoveUnsupported(const std::function<bool(const std::string& key)>& supported);

    // Search: results go to this page. ShowSearchResults fills and opens it and
    // returns how many matched: the rows with the words in their name, then
    // each matching pick of a list as a row of its own, then `more` (what the
    // game's own lists have, already matched).
    void EnableSearch(int resultsPage) { searchPage_ = resultsPage; }
    int ShowSearchResults(const std::string& query, double nowMs, std::vector<MenuItem> more = {});
    // Whether a name has every word of `query`, whatever its case.
    static std::function<bool(const std::string&)> Matcher(const std::string& query);

    // Quick access: pages that list the player's favorites and recent options.
    // They are rebuilt each time they open.
    void EnableQuickAccess(int favoritesPage, int recentPage);
    // The page that lists what's on. Call it once every option is in the
    // menu; `skip` names the options that only set how others behave.
    void EnableActivePage(int page, const std::function<bool(const std::string& key)>& skip);
    // The keys of the toggles that are on and of the choices that aren't at
    // their "Off", in the menu's order.
    std::vector<std::string> Active() const;
    // Turns all of those off. Returns how many there were.
    int TurnAllOff();
    const std::vector<std::string>& Favorites() const { return favorites_; }
    void SetFavorites(std::vector<std::string> keys);
    const std::vector<std::string>& Recent() const { return recent_; }
    void SetRecent(std::vector<std::string> keys);
    bool IsFavorite(const std::string& key) const;
    // Runs favorite number n (from 0) as Select would, with the menu open or
    // closed (the favorite shortcuts). False when there's no such favorite or
    // it can't be run that way (a submenu, a choice that applies as it moves).
    bool UseFavorite(std::size_t n, double nowMs);
    // The same for any option, by its key ("Page/Label"), and whether it can be.
    bool UseOption(const std::string& key, double nowMs);
    bool CanUseOption(const std::string& key) const;
    std::string LabelOf(const std::string& key) const;  // empty when there's no such option
    const MenuItem* FindItem(const std::string& key) const;  // valid until its page changes
    // An option set to a value, for add-ons and rules: "on" or "off", a
    // choice's name in English, or nothing for an action. A choice that acts
    // on Select is picked and run.
    enum class SetTo { Done, NoOption, NoValue };
    SetTo SetOption(const std::string& key, const std::string& value, double nowMs);
    // What SetOption would need to put it back: "on", "off" or the pick's
    // name; empty for an action, or when there's no such option.
    std::string ValueOf(const std::string& key) const;
    // Whether setting ValueOf again puts it back: a toggle, or a choice that
    // works as it changes. One that acts on Select isn't undone by its last pick.
    bool PutsBack(const std::string& key) const;
    // Keeps only the first `rows` rows of a page, to fill the rest again.
    void TrimPage(int page, std::size_t rows);

    void HandleAction(Action action, double nowMs);
    // Shown for brand::kToastMs, or `durationMs` (a first-run hint stays longer).
    void Notify(const std::string& text, double nowMs, double durationMs = 0);
    // Updates every animation and draws the menu, help line and any notification.
    void Draw(IGame& game, double nowMs);

    bool IsOpen() const { return open_; }
    bool IsVisible() const;  // true while open or still animating closed
    int CurrentPageId() const { return stack_.back().page; }
    int SelectedIndex() const { return stack_.back().selected; }
    const MenuItem* SelectedItem() const;
    int PageCount() const { return static_cast<int>(pages_.size()); }
    const Page& GetPage(int page) const { return pages_.at(static_cast<std::size_t>(page)); }
    // Search, Favorites and Recent: pages that fill themselves when opened.
    bool IsDynamicPage(int page) const;
    brand::Rgba TargetAccent(double nowMs) const;
    brand::Rgba CurrentAccent() const { return accent_.Value(); }  // mid-animation color

    AccentMode accentMode = AccentMode::Reactive;
    brand::Rgba fixedAccent = brand::kAccent;
    bool chase = false;      // the trainer sets this each frame
    bool rightSide = false;  // draw the menu on the right edge of the screen
    float scale = 1.0f;      // the menu's size; 1 is the size it's laid out at (Settings > Menu size)
    bool showHelp = true;    // the help footer under the options
    MenuLook look = MenuLook::Obsidian;
    bool neon = true;        // Obsidian: a light runs along the X in the header
    // REQ-UX-006: nothing moves by itself; opening, sliding and highlights jump
    // to where they end, and police chase shows a steady red instead of flashing.
    bool reduceMotion = false;
    holo::Style style;       // hologram look, from Settings > Hologram
    // Called for the menu's sounds; the trainer wires it to the game's UiSound.
    std::function<void(UiSound)> sound;
    // Told each row the player uses ("Page/Label", and on or off), before its
    // action runs: if the action brings the game down, it's the last line.
    std::function<void(const std::string&)> trace;
    // A few words about the selected option, shown before its help line (in
    // the Sidebar look, beside its state). Already translated; empty for none.
    std::function<std::string(const std::string& key, bool on)> note;

private:
    struct Level {
        int page = 0;
        int selected = 0;
    };

    Page& CurrentPage() { return pages_[static_cast<std::size_t>(stack_.back().page)]; }
    MenuItem& AddItem(int page, MenuItem item);
    std::string NoteOf(const MenuItem& item) const;
    std::string HelpOf(const MenuItem& item) const;  // translated, with its note
    void RebuildQuickPage(int page);
    void Remember(const std::string& key);
    void ToggleFavorite(double nowMs);
    void OpenPage(int page, double nowMs);
    void SetOpen(bool open, double nowMs);
    void Move(int delta, double nowMs);
    void Change(int delta);
    void Select(double nowMs);
    void Back(double nowMs);
    void StartSlide(int direction, double nowMs);
    void AnnounceSelection(const std::string& prefix = {});
    void DrawTabBar(Canvas& game, float x, float y, const Page& page, int selected, int count,
                    brand::Rgba accent, float alpha);
    // Animates the toggles and keeps the selection in view. Returns how many rows show.
    int PrepareRows(double nowMs);
    // Each draws the open menu and returns where it ends, for the notification below it.
    float DrawHologram(Canvas& game, double nowMs, float aspect);
    float DrawObsidian(Canvas& game, double nowMs, float aspect);
    float DrawAurora(Canvas& game, double nowMs, float aspect);
    float DrawSidebar(Canvas& game, double nowMs, float aspect);
    int sidebarPreview_ = -1;  // the quick page last rebuilt for the sidebar's preview
    // Aurora: how many options a submenu row leads to, or -1 when that isn't known (search).
    int TargetCount(const MenuItem& item) const;
    void DrawToast(Canvas& game, double nowMs, float top, float aspect);
    void DrawItemPicture(IGame& game, float right);

    std::vector<Page> pages_;
    std::vector<Level> stack_;
    int searchPage_ = -1;
    int favoritesPage_ = -1;
    int recentPage_ = -1;
    int activePage_ = -1;
    // What EnableActivePage watches: where each option keeps its state.
    struct Watched {
        std::string key;
        const bool* value = nullptr;
        const int* index = nullptr;
        bool On() const { return value != nullptr ? *value : index != nullptr && *index > 0; }
    };
    std::vector<Watched> watched_;
    std::vector<std::string> favorites_;
    std::vector<std::string> recent_;
    std::vector<std::string> announcements_;  // sent to the game on the next Draw
    bool open_ = false;
    AnimatedFloat openAnim_{0.0f};
    double openedAtMs_ = -1e12;  // when the menu last opened: the logo's light and the hologram's band run once from it
    AnimatedFloat highlight_{0.0f};  // row the highlight is on, can be between rows
    AnimatedFloat slide_{0.0f};      // 1 when a submenu starts sliding in, 0 when settled
    int slideDirection_ = 1;
    AnimatedColor accent_{brand::kAccent};
    int scrollTop_ = 0;
    std::string toast_;
    double toastStartMs_ = -1e12;
    double toastMs_ = 0;  // this notice's lifetime
};

}  // namespace vicex
