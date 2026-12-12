// IGame for GTA VI, run on PC by darner and loaded as a darner mod
// (darner/ModFormat.h).
//
// What works: the whole menu, drawn over the game by Overlay, with its
// settings, profiles, favorites, search and both styles; the clock (World:
// Time and Freeze time, GameClock.h); and, with darner's DARNER_TRAINER=1,
// the controller's menu buttons held back from the game while the menu is
// open (DarnerPadHold.h; in VODKA, which has no page for it, XInputPadHold.h).
//
// What doesn't yet: the rest of what changes the game. GTA VI under darner
// has no script loader and no native database, so each game function has to
// be found in the game first (docs/PORTING.md). Until one is, Supports hides
// its options, and the function behind it does nothing, as IGame asks of
// hidden options. To turn an option on, implement its function here, try it
// in the game, and add its key to kPorted in Gta6Game.cpp.
#pragma once

#include <array>
#include <atomic>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

#include "core/IGame.h"
#include "gta6/DarnerPadHold.h"
#include "gta6/Host.h"
#include "gta6/MenuKeyBlock.h"
#include "gta6/XInputPadHold.h"
#include "gta6/MenuSounds.h"
#include "gta6/GameClock.h"
#include "gta6/GameMemory.h"
#include "gta6/GameActions.h"
#include "gta6/GamePlayer.h"
#include "gta6/Overlay.h"

namespace vicex::gta6 {

class Gta6Game final : public IGame {
public:
    // dataFolder: vicex\ in darner's mods folder (images, settings, log).
    // stop: set when the core is being unloaded, to end a text prompt early.
    Gta6Game(const std::filesystem::path& dataFolder, const std::atomic<bool>& stop);
    ~Gta6Game() override;

    // Looks for the game's image and what ViceX uses in it. darner maps the
    // game after loading the mods, so call this until it's true (or give up)
    // before building the menu: Supports depends on what it finds.
    bool ConnectToGame();
    // Groups vehicles.txt's models by kind (cars, motorcycles, boats,
    // aircraft) from the game's model table, waiting up to 90 s for the game
    // to load it. Call after ConnectToGame and before the menu is built.
    void ClassifyVehicles();
    bool OnSpawnPage(const std::string& optionKey) const;

    Overlay& Screen() { return overlay_; }
    // True once after the text prompt was used, so keys typed into it
    // (Enter, Backspace) can be dropped instead of reaching the menu.
    bool ConsumeTextInput();

    bool Supports(const std::string& optionKey) override;
    float GameFps() override;

    void BeginFrame() override;
    bool InPlay() override { return inPlay_; }
    float AspectRatio() override;
    void DrawBox(float x, float y, float width, float height, brand::Rgba color) override;
    void DrawLabel(const std::string& text, float x, float y, float scale, brand::Rgba color, TextAlign align,
                   float rightEdge) override;
    float MeasureLabel(const std::string& text, float scale) override;
    void DrawIcon(Icon icon, float x, float y, float width, float height, brand::Rgba color) override;
    bool DrawHeaderImage(Header header, float x, float y, float width, float height, brand::Rgba tint) override;
    bool HasIcon(Icon icon) override;
    bool RequestText(const std::string& title, std::string& text) override;
    void BlockGameInputThisFrame() override {
        padHold_.MenuOpenThisFrame();
        xinputHold_.MenuOpenThisFrame();
        keyBlock_.MenuOpenThisFrame();
    }
    void UiSound(vicex::UiSound sound) override { PlayUiSound(sound); }
    void Trace(const std::string& what) override;
    void HideHudThisFrame() override {}

    // Player
    void SetPlayerInvincible(bool on) override { actions_.SetGod(on); }
    int WantedLevel() override;
    void SetWantedLevel(int level) override { actions_.SetWanted(level); }
    void ClearWantedLevel() override;
    void SuperJumpThisFrame() override;
    void SetFastRun(bool on) override;
    void SetFastSwim(bool) override {}
    void RestoreStaminaThisFrame() override;
    void SetNeverRagdoll(bool on) override;
    void SetInvisible(bool on) override;
    void ExplosiveMeleeThisFrame() override {}  // no native found to tell a melee hit
    void HealPlayer() override { actions_.Heal(); }
    void CleanPlayer() override;
    void SetUnlimitedBreath(bool on) override;
    bool AddCash(int amount) override;
    bool AddBankMoney(int amount) override;
    void FlyThisFrame() override;
    void StopFlying() override;

    // Partner and wildlife
    std::vector<Choice> PartnerLooks() override { return {}; }
    bool SpawnPartner(const std::string&) override { return false; }
    bool HasPartner() override { return false; }
    void SetPartnerInvincible(bool) override {}
    void DismissPartner() override {}
    std::vector<Choice> Animals() override { return {}; }
    bool SpawnAnimal(const std::string&) override { return false; }

    // Vehicles
    std::vector<VehicleCategory> VehicleCatalog() override;
    bool SpawnVehicle(const std::string& modelId) override;
    bool RepairVehicle() override;
    bool FlipVehicle() override;
    bool UpgradeVehicle() override;
    bool PaintVehicle(brand::Rgba color) override;
    bool SetNeon(bool on, brand::Rgba color) override;
    bool SetPlate(const std::string&) override { return false; }
    bool CleanVehicle() override;
    bool BoostVehicle() override;
    bool DeleteVehicle() override;
    float VehicleSpeed() override;
    void SetVehicleInvincible(bool on) override;
    void SetBulletproofTires(bool on) override;
    void SetSeatbelt(bool on) override;
    void SetStayOnBike(bool on) override;
    void HornBoostThisFrame() override { actions_.HornBoost(); }
    void SetDriftMode(bool on) override;
    void SetSpawnInside(bool on) override { spawnInside_ = on; }
    void RainbowPaintThisFrame(brand::Rgba color) override;
    bool EnterLastVehicle() override;

    // Weapons
    void GiveAllWeapons() override;
    void RemoveAllWeapons() override;
    void SetInfiniteAmmo(bool on) override;
    void ExplosiveAmmoThisFrame() override { actions_.ShotEffect(GameActions::kShotExplode); }
    void FireAmmoThisFrame() override { actions_.ShotEffect(GameActions::kShotFire); }
    void SetOneHitKill(bool on) override;
    void TeleportGunThisFrame() override { actions_.ShotEffect(GameActions::kShotTeleport); }

    // World
    void SetTime(int hour, int minute) override;
    std::vector<Choice> WeatherTypes() override;
    void SetWeather(const std::string& weatherId) override;
    void FreezeTime(bool on) override;
    void SetTimeScale(float scale) override;
    void SetGravity(int level) override;
    void SetBlackout(bool on) override;
    void TrafficOffThisFrame() override;
    void PedestriansOffThisFrame() override;
    void ClearArea() override;
    void SetRiotMode(bool on) override;
    std::vector<Choice> WeatherScenes() override;
    void ApplyWeatherScene(const std::string& sceneId) override;

    // Teleport
    bool TeleportToWaypoint() override;
    void SetRainModule(const char* module);
    std::vector<Place> Landmarks() override;
    bool TeleportForward(float meters) override;
    bool PlayerPosition(Vec3& position) override;
    bool TeleportTo(const Vec3& position) override;

    // Options only GTA VI has (police, proofs, doors, rain, wind...), and
    // the pages of its own they go on.
    std::vector<GamePage> GamePages() override;
    std::vector<GameOption> GameOptions() override;
    void SetGameOption(const std::string& key, bool on) override;
    std::string UseGameOption(const std::string& key, int value) override;
    bool ChangedChoices(std::string& key, std::vector<std::string>& choices) override;
    bool TakeNotice(std::string& text) override;

    std::string LoadSettings() override;
    void SaveSettings(const std::string& text) override;

private:
    // A game setting kept up by the game's thread while the trainer keeps
    // asking for it (every frame while on), and undone with `off` once it
    // stops asking or asks for it off.
    using Args = std::initializer_list<GameActions::Arg>;
    void Hold(int id, std::uint64_t hash, Args args, int every, std::uint64_t offHash = 0, Args off = {});
    void Release(int id);
    void ReleaseLapsed();
    bool InVehicle() const { return actions_.PlayerVehicle() != 0; }
    struct Held {
        bool on = false;
        unsigned long long askedAt = 0;
        std::vector<GameActions::Arg> args;
        std::uint64_t offHash = 0;
        std::vector<GameActions::Arg> off;
    };
    std::array<Held, 64> held_{};
    // Proofs (bullet, fire...): one native takes them all, as bits; when each
    // was last asked for.
    std::array<unsigned long long, 8> proofAskedAt_{};
    void KeepProofs();
    void GiveLoadout(const char* name);
    void FillAmmo();
    bool spawnInside_ = true;  // Spawner/Spawn inside
    // Whether the game has what an option needs: a native by its hash, or one
    // of the needs (need:: in Gta6Game.cpp) met by the game's own functions.
    bool Have(std::uint64_t hash) const;
    void KeepDirectOptions();
    // The game data read at start, from vicex/body.txt and outfits.txt (they
    // come with the zip: ViceX's source has none of the game's lists).
    struct Outfit {
        std::uint32_t hash = 0;
        std::string name;
    };
    std::array<std::vector<Outfit>, 3> outfits_;  // Jason's, Lucia's and anyone's
    std::size_t bodyAxes_ = 0;
    void ReadGameData();
    void KeepPhysique();
    unsigned long long oneHitAt_ = 0;  // Weapons/One-hit kill: last asked

    // The criminal profile: the game's crime stats, what ViceX first read of
    // each, and the frozen ones (kept in vicex\criminal-profile.ini).
    struct ProfileStat {
        GameActions::Stat stat;
        float first = 0.0f;        // as first read this session
        bool known = false;        // found in the game's stats (a frozen one may not be yet)
        bool frozen = false;
        float frozenValue = 0.0f;
    };
    std::vector<ProfileStat> profile_;
    std::vector<GameActions::Stat> pendingStats_;  // to write, a few a frame
    bool profileAsked_ = false;
    bool toldProfile_ = false;
    // Playing: the character there for 10 s; not once it's gone for 3 s (a load).
    void TrackPlay();
    bool inPlay_ = false;
    unsigned long long pedSince_ = 0, pedSeenAt_ = 0;
    unsigned long long profileReadAt_ = 0;
    unsigned long long frozenWrittenAt_ = 0;
    void LoadProfile();
    void SaveProfile() const;
    void KeepProfile();
    // The criminal profile's level (GameActions::Temperament).
    GameActions::Temper temper_;
    int pickedLevel_ = -1;  // picked in the menu this session
    int keepLevel_ = -1;    // kept while Keep level is on
    bool temperChanged_ = false;
    unsigned long long temperAt_ = 0;
    void KeepTemper();
    int relationLevel_ = -1;  // the relationship level picked this session
    std::string SaveAllStats(const std::vector<GameActions::Stat>& stats, bool faulted) const;
    void FreezeRecord(bool on);
    std::vector<std::string> notices_;  // for TakeNotice
    bool freezeRecord_ = false;
    void WriteStat(ProfileStat& p, float value);
    std::string UseProfileOption(const std::string& key);
    void DrawProfile();

    void KeepClock();
    void FindGravity();
    std::vector<VehicleCategory> ReadVehicleList() const;
    void TrackSpeed();
    void RunCommandFile();
    void RunCommand(const std::string& line);

    // GTA VI's own options: when each toggle was last asked for (every frame
    // while on), and the live choices' picks, by "Page/Label" key.
    std::map<std::string, unsigned long long> askedAt_;
    std::map<std::string, int> picks_;
    bool Asked(const std::string& key) const;
    int Pick(const std::string& key) const;
    // Toggles done to the people or vehicles nearby, again every second while on.
    struct NearbyHold {
        const char* key;
        GameActions::NearbyOp on, off;
        bool vehicles;
        bool undo;  // `off` once the toggle is turned off
        bool active = false;
        unsigned long long next = 0;
    };
    std::vector<NearbyHold> nearbyHolds_;
    float NearbyRange() const;
    void KeepNearby();
    void KeepWorld();
    void SetAttitude(std::initializer_list<std::uint32_t> groups, int relation);
    std::vector<std::array<std::uint32_t, 3>> relations_;  // (relation, group, group), sent a few a frame
    void FlushRelations();
    void DrawEsp();
    void DrawCrosshair();
    void DrawMonitors();
    std::vector<GameActions::Seen> seen_;
    std::map<std::uint64_t, std::string> modelNames_;  // vehicles.txt's names, by model key
    int normalMinute_ = -1;      // the game's own minute length, read before Clock speed changes it
    bool minuteChanged_ = false;
    unsigned long long minuteCheckedAt_ = 0;
    int frozenWanted_ = -1;      // Police/Freeze wanted level: the level kept
    unsigned long long ghostClearedAt_ = 0;
    bool riot_ = false;
    bool backedUp_ = false;
    std::filesystem::file_time_type commandsWritten_{};
    unsigned long long commandsCheckedAt_ = 0;

    std::filesystem::path dataFolder_;
    std::size_t landmarkCount_ = 0;  // places read from locations.txt
    const std::atomic<bool>& stop_;
    Overlay overlay_;
    Host host_ = CurrentHost();
    DarnerPadHold padHold_;                        // darner and larp (their trainer page)
    XInputPadHold xinputHold_{host_ == Host::Vodka};  // VODKA: no trainer page, its XInput import instead
    MenuKeyBlock keyBlock_;

    GameImage image_;
    GameClock clock_;
    GamePlayer player_;
    GameActions actions_;
    std::vector<VehicleCategory> catalog_;  // from vehicles.txt, read once
    unsigned long long rainbowAt_ = 0;      // Rainbow paint: when the vehicle was last painted
    unsigned long long clearAskedAt_ = 0;   // Never wanted: asked every frame while it's on
    // The speedometer: speed from how the player moved.
    float speed_ = 0.0f;
    Vec3 lastPosition_{};
    unsigned long long lastPositionAt_ = 0;
    bool frozen_ = false;
    bool pausedBefore_ = false;  // the clock's pause before Freeze time, given back after
    int wantedHour_ = -1;        // a time just set, checked for a few frames in case the game's update missed it
    int wantedMinute_ = 0;
    int checksLeft_ = 0;
    bool toldNotRunning_ = false;
    std::uintptr_t gravity_ = 0;  // the game's gravity, a float (m/s², -9.8), once found
    bool gravityChanged_ = false;
    bool gravityChecked_ = false;  // seen holding the game's -9.8 (it's 0 until the game starts)
    float gameFps_ = -1.0f;        // from darner's title, read twice a second
    unsigned long long fpsReadAt_ = 0;
    std::array<int, 2> headers_{-1, -1};  // by the Header enum
    static constexpr int kIconCount = static_cast<int>(Icon::SectionSettings) + 1;
    std::array<int, kIconCount> icons_{};
    bool textInputUsed_ = false;
};

}  // namespace vicex::gta6
