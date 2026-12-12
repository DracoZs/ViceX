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
    AnimatedFloat knob;                 // Toggle switch position: 0 off, 1 on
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
enum class MenuLook { Obsidian, Hologram };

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
    // New labels for a choice (its pick kept when it still fits, else the first).
    bool SetChoices(const std::string& key, std::vector<std::string> options);
    // Removes every option whose key the game doesn't support, then each
    // submenu whose page ended up empty, and drops them from favorites and
    // recent options. Returns how many options were removed.
    int RemoveUnsupported(const std::function<bool(const std::string& key)>& supported);

    // Search: results go to this page. ShowSearchResults fills and opens it and
    // returns how many options matched.
    void EnableSearch(int resultsPage) { searchPage_ = resultsPage; }
    int ShowSearchResults(const std::string& query, double nowMs);

    // Quick access: pages that list the player's favorites and recent options.
    // They are rebuilt each time they open.
    void EnableQuickAccess(int favoritesPage, int recentPage);
    const std::vector<std::string>& Favorites() const { return favorites_; }
    void SetFavorites(std::vector<std::string> keys);
    const std::vector<std::string>& Recent() const { return recent_; }
    void SetRecent(std::vector<std::string> keys);
    bool IsFavorite(const std::string& key) const;
    // Runs favorite number n (from 0) as Select would, with the menu open or
    // closed (the favorite shortcuts). False when there's no such favorite or
    // it can't be run that way (a submenu, a choice that applies as it moves).
    bool UseFavorite(std::size_t n, double nowMs);

    void HandleAction(Action action, double nowMs);
    void Notify(const std::string& text, double nowMs);
    // Updates every animation and draws the menu, help line and any notification.
    void Draw(IGame& game, double nowMs);

    bool IsOpen() const { return open_; }
    bool IsVisible() const;  // true while open or still animating closed
    int CurrentPageId() const { return stack_.back().page; }
    int SelectedIndex() const { return stack_.back().selected; }
    const MenuItem* SelectedItem() const;
    int PageCount() const { return static_cast<int>(pages_.size()); }
    const Page& GetPage(int page) const { return pages_.at(static_cast<std::size_t>(page)); }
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
    holo::Style style;       // hologram look, from Settings > Hologram
    // Called for the menu's sounds; the trainer wires it to the game's UiSound.
    std::function<void(UiSound)> sound;
    // Told each row the player uses ("Page/Label", and on or off), before its
    // action runs: if the action brings the game down, it's the last line.
    std::function<void(const std::string&)> trace;

private:
    struct Level {
        int page = 0;
        int selected = 0;
    };

    Page& CurrentPage() { return pages_[static_cast<std::size_t>(stack_.back().page)]; }
    MenuItem& AddItem(int page, MenuItem item);
    const MenuItem* FindItem(const std::string& key) const;
    bool IsDynamicPage(int page) const;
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
    void DrawToast(Canvas& game, double nowMs, float top, float aspect);

    std::vector<Page> pages_;
    std::vector<Level> stack_;
    int searchPage_ = -1;
    int favoritesPage_ = -1;
    int recentPage_ = -1;
    std::vector<std::string> favorites_;
    std::vector<std::string> recent_;
    std::vector<std::string> announcements_;  // sent to the game on the next Draw
    bool open_ = false;
    AnimatedFloat openAnim_{0.0f};
    AnimatedFloat highlight_{0.0f};  // row the highlight is on, can be between rows
    AnimatedFloat slide_{0.0f};      // 1 when a submenu starts sliding in, 0 when settled
    int slideDirection_ = 1;
    AnimatedColor accent_{brand::kAccent};
    int scrollTop_ = 0;
    std::string toast_;
    double toastStartMs_ = -1e12;
};

}  // namespace vicex
