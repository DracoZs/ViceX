// Everything ViceX needs from a game. The core only talks to this interface,
// so supporting another game means writing a new adapter, not a new trainer.
//
// Functions named ...ThisFrame only last one frame; the trainer calls them
// every frame while the feature is on.
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "core/Brand.h"

namespace vicex {

enum class TextAlign { Left, Center, Right };

// The menu's little sounds: moving, picking, going back and switching a
// feature on or off. Adapters without sound can ignore UiSound.
enum class UiSound { Navigate, Select, Back, ToggleOn, ToggleOff };

// Small UI images every adapter provides, drawn white and tinted (see
// branding/svg/ui-*.svg). ToggleTrack and ToggleFill are twice as wide as tall.
// Images the menu draws. Most are white and tinted by the color passed in;
// Mark is shaded in the brand's colors and is drawn with a white tint, as is.
enum class Icon {
    None, Search, Chevron, ArrowLeft, ToggleTrack, ToggleFill, ToggleKnob, Scanlines, Star,
    Mark,                                  // the two V's, for the menu's header
    CornerTopLeft, CornerTopRight, CornerBottomLeft, CornerBottomRight,  // quarter discs for rounded boxes
    // The wordmark in layers, all on one canvas, and a soft dot of light for
    // the neon tracing the X. Listed bottom to top: where these overlap, a
    // later one must be drawn over an earlier one.
    WordVice, WordXUnder, WordXOver, Glow,
    // One per section, before its name on the main menu.
    SectionFavorites, SectionRecent, SectionPlayer, SectionVehicles, SectionWeapons, SectionWorld,
    SectionTeleport, SectionPartner, SectionDisplay, SectionSettings, SectionActive,
    SectionEssentials, SectionMissions, SectionTools,
    Discord, GitHub,                       // their marks, beside the links on the welcome screen
    // Light, made in memory and drawn in any color at no extra cost (the
    // menu's glows, shadows and sheens). Fade<Way>: brightest on the opposite
    // side, fading towards <Way>. Soft<Corner>: brightest at the corner that
    // faces the middle of what it's around. Disc: a round glow. Line, LineUp:
    // brightest in the middle, fading towards both ends.
    FadeUp, FadeDown, FadeLeft, FadeRight,
    SoftTopLeft, SoftTopRight, SoftBottomLeft, SoftBottomRight,
    Disc, Line, LineUp,
};

// The menu header's background, one per menu style.
enum class Header { Hologram, Obsidian };

// An option the game offers, like a vehicle model or a weather type.
struct Choice {
    std::string id;     // what the game understands
    std::string label;  // what the player sees
};

struct VehicleCategory {
    std::string name;
    std::vector<Choice> models;
};

// Whether `optionKey` ("Page/Label") is a row on one of the spawner's pages
// for `catalog`: a kind's own page ("Boats", "Boats A to F"), a top kind's
// ("Cars", whose rows are "Cars/Sedans") or a sub-kind's ("Sedans",
// "Sedans A to F").
inline bool OnSpawnerPage(const std::vector<VehicleCategory>& catalog, const std::string& optionKey) {
    const auto starts = [&](const std::string& name) {
        return !name.empty() && (optionKey.rfind(name + "/", 0) == 0 || optionKey.rfind(name + " ", 0) == 0);
    };
    for (const VehicleCategory& category : catalog) {
        if (starts(category.name)) return true;
        const auto slash = category.name.find('/');
        if (slash != std::string::npos &&
            (starts(category.name.substr(0, slash)) || starts(category.name.substr(slash + 1)))) {
            return true;
        }
    }
    return false;
}

// A position in the game world.
struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct Place {
    std::string label;
    Vec3 position;
};

// An option only this game offers, which the adapter adds to one of the
// menu's pages (GameOptions). Its key is "Page/Label", like every option's.
struct GameOption {
    enum class Kind { Toggle, Action, Choice };
    std::string page;   // Player, Vehicles, Spawner, Weapons, World, Teleport or Display
    std::string label;
    std::string help;   // the help line
    Kind kind = Kind::Action;
    std::vector<std::string> choices;  // Choice: left and right pick one, Select uses it
    // Choice: used as soon as the pick changes (not only on Select), saved
    // with the settings and used again when ViceX starts. For settings like a
    // crosshair's color, not for actions like giving weapons.
    bool live = false;
    // Whether a toggle or a live choice is kept with the settings. Off for
    // what would puzzle someone who finds it on at the next start.
    bool saved = true;
    std::string picture;  // MenuItem::picture
};

// A page only this game has (police, people around the player...): the
// adapter names it in GamePages and puts options on it with GameOptions.
// Without a parent, its row goes on the main menu after Partner; with one,
// it becomes a submenu inside that page.
struct GamePage {
    std::string name;
    brand::Rgba color;
    Icon icon = Icon::None;
    std::string parent;
    std::string group;  // a page on the main menu: its heading in the Sidebar look ("World" when empty)
};

// What's going on around the player now: for the rules (core/AddOns.h) and
// the prompts. Whatever the game can't tell stays at "unknown".
struct Moment {
    bool known = false;     // false while nothing is known: nothing happens then
    bool inVehicle = false;
    bool onRoof = false;    // the vehicle lies on its roof or its side
    bool dead = false;
    int wanted = 0;         // stars
    int hour = -1;          // of the game's day; -1 unknown
    float health = -1.0f;   // 0 to 1; -1 unknown
};

// What the menu draws on. Positions and sizes are fractions of the screen,
// from 0 to 1, measured from the top-left corner. IGame is a Canvas;
// ScaledCanvas draws on one at another size.
class Canvas {
public:
    virtual ~Canvas() = default;

    virtual float AspectRatio() = 0;
    virtual void DrawBox(float x, float y, float width, float height, brand::Rgba color) = 0;
    // Left: x is the left edge. Center: x is the middle. Right: text ends at rightEdge.
    virtual void DrawLabel(const std::string& text, float x, float y, float scale,
                           brand::Rgba color, TextAlign align, float rightEdge) = 0;
    // Width a label would take on screen, as a fraction of the screen width.
    virtual float MeasureLabel(const std::string& text, float scale) = 0;
    virtual void DrawIcon(Icon icon, float x, float y, float width, float height, brand::Rgba color) = 0;
    // Draws a header background image, multiplied by tint (tint.a is the opacity).
    // Returns false when it isn't available, so the menu can draw a plain header instead.
    virtual bool DrawHeaderImage(Header header, float x, float y, float width, float height, brand::Rgba tint) = 0;
    // Whether an image loaded. The menu draws a text fallback for a missing logo.
    // (Some games draw images above boxes and text whatever the order; the menu is laid out
    // so that never matters.)
    virtual bool HasIcon(Icon /*icon*/) { return true; }
};

class IGame : public Canvas {
public:

    // Called once at the start of every frame, before any drawing.
    virtual void BeginFrame() {}
    // False while the game is still loading (or reloading) a save: the
    // features left on are applied again only once it's playing.
    virtual bool InPlay() { return true; }
    // True during a cutscene, or while the game holds the camera in some other
    // way: options that act at once are refused, ones left on stay on.
    virtual bool InScene() { return false; }

    // Whether this game can do an option. Keys are "Page/Label", as in
    // Trainer::AddHelp (for example "Partner/Call partner"). An adapter that
    // isn't finished returns false for what it lacks: the menu hides those
    // options, and any page left empty, so a first release can ship with what
    // already works. The IGame functions behind a hidden option must still be
    // safe to call and do nothing, because settings and profiles may turn it on.
    virtual bool Supports(const std::string& /*optionKey*/) { return true; }
    // Why an option Supports() refuses isn't there, in one short line for
    // Settings > Not available here (docs/v2, REQ-UX-002).
    virtual std::string WhyNot(const std::string& /*optionKey*/) { return "The game code it needs wasn't found in this game build"; }

    // The key a setting ("menu.open_key", "menu.wheel_key") starts with where the
    // menu's own default is taken by the host. Empty: the menu's default. A key
    // the player chose always wins.
    virtual std::string DefaultKey(const std::string& /*setting*/) { return {}; }

    // Screen: the drawing functions are in Canvas, above.
    // Asks the player to type something. Returns false if they cancel.
    virtual bool RequestText(const std::string& title, std::string& text) = 0;
    // Describes what changed in the menu, for screen readers. Adapters without
    // assistive technology support can ignore it.
    virtual void Announce(const std::string& /*text*/) {}
    // Darkens the game behind what's drawn this frame, 0 (not at all) to 1.
    // Asked for again every frame it should last.
    virtual void DimGame(float /*amount*/) {}
    // Whether the player is looking at the game: false while another window is in front.
    virtual bool InFront() { return true; }
    // Settings > Reduce motion, for what the adapter animates itself. Told every frame.
    virtual void ReduceMotion(bool /*on*/) {}
    // Plays one of the menu's sounds. Adapters without sound can ignore it.
    virtual void UiSound(UiSound /*sound*/) {}
    // Whether it does: Settings > Menu sounds is only there when it has something to turn off.
    virtual bool HasUiSounds() const { return false; }
    // Notes what the player just used, for the log (nothing else reads it).
    virtual void Trace(const std::string& /*what*/) {}
    // Stops game controls that clash with menu keys (phone, weapon wheel...).
    // The frame rate the game runs at, when the adapter can read it; negative
    // when it can't, and the FPS counter counts the menu's own frames instead.
    virtual float GameFps() { return -1.0f; }
    virtual void BlockGameInputThisFrame() = 0;
    virtual void HideHudThisFrame() = 0;

    // Player
    virtual void SetPlayerInvincible(bool on) = 0;
    virtual int WantedLevel() = 0;
    virtual void SetWantedLevel(int level) = 0;  // 0 to 5
    virtual void ClearWantedLevel() = 0;
    virtual void SuperJumpThisFrame() = 0;
    virtual void SetFastRun(bool on) = 0;
    virtual void SetFastSwim(bool on) = 0;
    virtual void RestoreStaminaThisFrame() = 0;
    virtual void SetNeverRagdoll(bool on) = 0;
    virtual void SetInvisible(bool on) = 0;
    virtual void ExplosiveMeleeThisFrame() = 0;
    virtual void HealPlayer() = 0;
    virtual void CleanPlayer() = 0;  // blood, dirt, wet clothes
    virtual void SetUnlimitedBreath(bool on) = 0;  // stay underwater as long as you like
    virtual bool AddCash(int amount) = 0;  // false when the character has no story wallet
    virtual bool AddBankMoney(int amount) = 0;  // false when the bank account can't be found
    // Fly mode: the player, or the vehicle they're in, floats through walls and
    // moves where the camera looks, steered with the game's own movement
    // controls. StopFlying gives back gravity and collisions.
    virtual void FlyThisFrame() = 0;
    virtual void StopFlying() = 0;

    // Partner: an armed companion who follows and backs up the player. GTA VI
    // is built around a criminal duo, so this is the trainer's take on it.
    virtual std::vector<Choice> PartnerLooks() = 0;
    virtual bool SpawnPartner(const std::string& lookId) = 0;  // replaces any current partner
    virtual bool HasPartner() = 0;
    virtual void SetPartnerInvincible(bool on) = 0;
    virtual void DismissPartner() = 0;

    // Wildlife
    virtual std::vector<Choice> Animals() = 0;
    virtual bool SpawnAnimal(const std::string& modelId) = 0;

    // Vehicles. Functions that return bool return false when the player isn't in a vehicle.
    virtual std::vector<VehicleCategory> VehicleCatalog() = 0;
    virtual bool SpawnVehicle(const std::string& modelId) = 0;
    // Whether the player is put in the driver's seat of what they spawn (a
    // setting of the spawner's, given at start and whenever it changes).
    virtual void SetSpawnInside(bool on) { (void)on; }
    virtual bool RepairVehicle() = 0;
    virtual bool FlipVehicle() = 0;
    virtual bool UpgradeVehicle() = 0;  // best engine, brakes, transmission, suspension, armor, turbo
    virtual bool PaintVehicle(brand::Rgba color) = 0;
    virtual bool SetNeon(bool on, brand::Rgba color) = 0;
    virtual bool SetPlate(const std::string& text) = 0;
    virtual bool CleanVehicle() = 0;
    virtual bool BoostVehicle() = 0;
    virtual bool DeleteVehicle() = 0;
    virtual float VehicleSpeed() = 0;  // meters per second, negative when on foot
    virtual void SetVehicleInvincible(bool on) = 0;
    virtual void SetBulletproofTires(bool on) = 0;
    virtual void SetSeatbelt(bool on) = 0;
    virtual void SetStayOnBike(bool on) = 0;
    virtual void HornBoostThisFrame() = 0;  // speeds the vehicle up while the horn is held
    virtual void SetDriftMode(bool on) = 0;  // tires lose grip, so the car slides
    // Repaints the vehicle without a notice, for colors that change every frame.
    virtual void RainbowPaintThisFrame(brand::Rgba color) = 0;
    // Puts the player back in the last vehicle they used. False when there is
    // none or it can't be driven.
    virtual bool EnterLastVehicle() = 0;

    // Weapons
    virtual void GiveAllWeapons() = 0;
    virtual void RemoveAllWeapons() = 0;
    virtual void SetInfiniteAmmo(bool on) = 0;
    virtual void ExplosiveAmmoThisFrame() = 0;
    virtual void FireAmmoThisFrame() = 0;
    virtual void SetOneHitKill(bool on) = 0;
    virtual void TeleportGunThisFrame() = 0;  // takes the player to where their last shot hit

    // World
    virtual void SetTime(int hour, int minute) = 0;
    virtual std::vector<Choice> WeatherTypes() = 0;
    virtual void SetWeather(const std::string& weatherId) = 0;
    virtual void FreezeTime(bool on) = 0;
    virtual void SetTimeScale(float scale) = 0;  // 1 is normal speed
    virtual void SetGravity(int level) = 0;      // 0 normal, 1 low, 2 very low, 3 none
    virtual void SetBlackout(bool on) = 0;
    virtual void TrafficOffThisFrame() = 0;
    virtual void PedestriansOffThisFrame() = 0;
    virtual void ClearArea() = 0;
    virtual void SetRiotMode(bool on) = 0;  // people on the streets fight each other
    // Atmospheres that set weather, time, wind and rain together (tropical storm, heat wave...).
    virtual std::vector<Choice> WeatherScenes() = 0;
    virtual void ApplyWeatherScene(const std::string& sceneId) = 0;

    // Teleport
    virtual bool TeleportToWaypoint() = 0;  // false when no waypoint is set
    virtual std::vector<Place> Landmarks() = 0;
    virtual bool TeleportForward(float meters) = 0;
    virtual bool PlayerPosition(Vec3& position) = 0;
    virtual bool TeleportTo(const Vec3& position) = 0;

    // Pages only this game has, in the order they go on the main menu or
    // inside their parent page.
    virtual std::vector<GamePage> GamePages() { return {}; }
    // Options only this game offers, added at the end of their pages.
    virtual std::vector<GameOption> GameOptions() { return {}; }
    // A toggle: true every frame while it's on, false once when it's turned off.
    virtual void SetGameOption(const std::string& /*key*/, bool /*on*/) {}
    // An action (value 0) or a choice (the index picked). Returns the notice
    // to show, or nothing.
    virtual std::string UseGameOption(const std::string& /*key*/, int /*value*/) { return {}; }
    // A few words to show with an option, already in the menu's language: that
    // it stays in the save, what it costs. `on`: it's on, or its choice isn't
    // the first. Asked each time the menu draws the selected option.
    virtual std::string OptionNote(const std::string& /*key*/, bool /*on*/) { return {}; }
    // A choice whose labels the game only knows later (read from the game
    // after the menu was built): one key and its new labels per call, asked
    // every frame until it returns false.
    virtual bool ChangedChoices(std::string& /*key*/, std::vector<std::string>& /*choices*/) { return false; }
    // Search: names in the game's own lists that aren't menu rows (places,
    // items, clothes...). PrepareSearch is called as the search box opens, so
    // a game that reads them on its own thread can start.
    struct Found {
        std::string label;  // as shown, already in the menu's language
        std::string help;
        int kind = 0;       // the adapter's own
        std::uint64_t id = 0;
    };
    virtual void PrepareSearch() {}
    virtual std::vector<Found> FindInLists(const std::function<bool(const std::string&)>& /*matches*/, std::size_t /*most*/) {
        return {};
    }
    virtual std::string UseFound(const Found& /*found*/) { return {}; }  // the notice to show, or nothing
    // A notice about something the game finished later than it was asked
    // (an action done on the game's own thread): one per call, asked every
    // frame until it returns false.
    virtual bool TakeNotice(std::string& /*text*/) { return false; }
    // The language to show the menu in when the player has `wanted`: another
    // one, English, where its letters can't be drawn. Asked every frame.
    virtual int MenuLanguage(int wanted) { return wanted; }

    // ---- Rules, prompts, add-ons and pictures ----
    // What's going on now. Asked twice a second, only while a rule or the
    // prompts use it.
    virtual Moment Now() { return {}; }
    // Whether using it stays in the player's save (an add-on asks twice then).
    virtual bool KeepsInSave(const std::string& /*key*/) { return false; }
    // The add-on files in vicex\addons, by file name without its ending.
    virtual std::vector<std::pair<std::string, std::string>> ReadAddOns() { return {}; }
    virtual bool WriteAddOnFile(const std::string& /*name*/, const std::string& /*text*/) { return false; }
    virtual bool CopyText(const std::string& /*text*/) { return false; }  // to the clipboard
    virtual bool PasteText(std::string& /*text*/) { return false; }
    // A picture the player's own ViceX took in their game (vicex\pictures),
    // by its name. False when there's none.
    virtual bool DrawPicture(const std::string& /*name*/, float /*x*/, float /*y*/, float /*width*/, float /*height*/,
                             float /*alpha*/) { return false; }
    virtual bool HasPicture(const std::string& /*name*/) { return false; }

    // ---- The self-test (core/AutoTest.h), only for developing ViceX ----
    // What the game says of itself now, by name: health (0 to 1), wanted, x, y, z, vehicle, updates...
    virtual std::vector<std::pair<const char*, double>> Readings() { return {}; }
    // The lines about something that went wrong on the game's side since the last call.
    virtual std::vector<std::string> TakeTrouble() { return {}; }
    // Nobody is there to type: RequestText answers no at once.
    virtual void SetUnattended(bool /*on*/) {}
    // The most times a second the menu is drawn; 0: as often as it changes. For the self-test's measuring.
    virtual void SetMenuDraws(int /*perSecond*/) {}

    // Storage for the player's ViceX settings, as text.
    virtual std::string LoadSettings() = 0;
    virtual void SaveSettings(const std::string& text) = 0;
    // Profile files in vicex\profiles, to share (REQ-UX-004). `name` is a plain
    // file name the core makes ("profile-1.ini"); anything else is refused.
    virtual bool ReadProfileFile(const std::string& /*name*/, std::string& /*text*/) { return false; }
    virtual bool WriteProfileFile(const std::string& /*name*/, const std::string& /*text*/) { return false; }
};

}  // namespace vicex
