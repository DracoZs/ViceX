// IGame for GTA VI, run on PC by darner and loaded as a darner mod
// (darner/ModFormat.h).
//
// What works: the whole menu, drawn over the game by Overlay, with its
// settings, profiles, favorites, search and both styles; the clock (World:
// Time and Freeze time, GameClock.h); and, with darner's DARNER_TRAINER=1,
// the controller's menu buttons held back from the game while the menu is
// open (DarnerPadHold.h; in VODKA, which has no page for it, XInputPadHold.h,
// SdlPadHold.h and HidPadHold.h).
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
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "core/IGame.h"
#include "gta6/DarnerPadHold.h"
#include "gta6/Host.h"
#include "gta6/ImportSlots.h"
#include "gta6/MenuKeyBlock.h"
#include "gta6/HidPadHold.h"
#include "gta6/Pads.h"
#include "gta6/SdlPadHold.h"
#include "gta6/XInputPadHold.h"
#include "gta6/MenuSounds.h"
#include "gta6/GameClock.h"
#include "gta6/GameMemory.h"
#include "gta6/DataFiles.h"
#include "gta6/GameActions.h"
#include "gta6/GamePlayer.h"
#include "gta6/Overlay.h"
#include "gta6/TextPrompt.h"
#include "gta6/PicturePack.h"
#include "gta6/Challenges.h"
#include "gta6/SavedLists.h"
#include "gta6/CrashReport.h"
#include "gta6/SaveGuard.h"

namespace vicex::gta6 {

// A piece the game has no name for: its kind or number, and its item.
std::string PieceLabel(const std::string& head, std::uint32_t item);

class Gta6Game : public IGame {
public:
    // dataFolder: vicex\ in darner's mods folder (images, settings, log).
    // stop: set when the core is being unloaded, to end a text prompt early.
    Gta6Game(const std::filesystem::path& dataFolder, const std::atomic<bool>& stop);
    ~Gta6Game() override;

    // Looks for the game's image and what ViceX uses in it. darner maps the
    // game after loading the mods, so call this until it's true (or give up)
    // before building the menu: Supports depends on what it finds.
    bool ConnectToGame();
    // Whether the game is in this process at all: ConnectToGame may still be waiting for it to start.
    bool GameIsThere() const { return imageThere_; }
    // Groups vehicles.txt's models by kind (cars, motorcycles, boats,
    // aircraft) from the game's model table, waiting up to 90 s for the game
    // to load it. Call after ConnectToGame and before the menu is built.
    void ClassifyVehicles();
    bool OnSpawnPage(const std::string& optionKey) const;

    Overlay& Screen() { return overlay_; }
    // Polled once a frame by the loop (CoreMain.cpp); the options read what it saw.
    Pads& Controllers() { return pads_; }
    // True once after the text prompt was used, so keys typed into it
    // (Enter, Backspace) can be dropped instead of reaching the menu.
    bool ConsumeTextInput();

    bool Supports(const std::string& optionKey) override;
    bool ReadProfileFile(const std::string& name, std::string& text) override;
    bool WriteProfileFile(const std::string& name, const std::string& text) override;
    std::string WhyNot(const std::string& optionKey) override;
    std::string DefaultKey(const std::string& setting) override { return HostDefaultKey(host_, setting); }
    // For the feature list (tools/dev/vicex-features.cpp), built without a
    // game: every option counts as supported, so the whole menu is built.
    void ListEverything() { listEverything_ = true; }
    void ListVehicles() { catalog_ = ReadVehicleList(); }  // the same tools: the spawner's pages without a game
    float GameFps() override;
    // What the menu says beside an option: that it stays in the save, and what it costs while on.
    std::string OptionNote(const std::string& key, bool on) override;
    // Once, before the menu is built: what the last game left behind (Gta6GameTrust.cpp).
    void BeginTrust(bool endedEarly);
    // How long ViceX's own thread worked on a frame, for the Performance monitor.
    void NoteOwnFrame(float ms) { ownFrameMs_ += (ms - ownFrameMs_) * 0.05f; }

    void BeginFrame() override;
    bool InPlay() override { return inPlay_; }
    bool InScene() override { return actions_.InScene(); }
    void PrepareSearch() override;
    std::vector<Found> FindInLists(const std::function<bool(const std::string&)>& matches, std::size_t most) override;
    std::string UseFound(const Found& found) override;
    float AspectRatio() override;
    void DrawBox(float x, float y, float width, float height, brand::Rgba color) override;
    void DrawLabel(const std::string& text, float x, float y, float scale, brand::Rgba color, TextAlign align,
                   float rightEdge) override;
    float MeasureLabel(const std::string& text, float scale) override;
    void DimGame(float amount) override {
        if (!clean_) overlay_.Dim(amount);
    }
    void DrawIcon(Icon icon, float x, float y, float width, float height, brand::Rgba color) override;
    bool DrawHeaderImage(Header header, float x, float y, float width, float height, brand::Rgba tint) override;
    bool HasIcon(Icon icon) override;
    bool RequestText(const std::string& title, std::string& text) override;
    bool InFront() override { return overlay_.GameWindow() == nullptr || overlay_.GameInFront(); }
    void ReduceMotion(bool on) override { reduceMotion_ = on; }
    void BlockGameInputThisFrame() override;
    void UiSound(vicex::UiSound sound) override { PlayUiSound(sound); }
    bool HasUiSounds() const override { return true; }
    void Trace(const std::string& what) override;
    void HideHudThisFrame() override {}

    // Player
    void SetPlayerInvincible(bool on) override { actions_.SetGod(on); }
    int WantedLevel() override;
    void SetWantedLevel(int level) override;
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
    Moment Now() override;
    bool KeepsInSave(const std::string& key) override;
    std::vector<std::pair<std::string, std::string>> ReadAddOns() override;
    bool WriteAddOnFile(const std::string& name, const std::string& text) override;
    bool CopyText(const std::string& text) override;
    bool PasteText(std::string& text) override;
    bool HasPicture(const std::string& name) override;
    bool DrawPicture(const std::string& name, float x, float y, float width, float height, float alpha) override;
    void RememberSpot();
    Vec3 undoSpot_{};
    bool haveUndo_ = false;

    // Options only GTA VI has (police, proofs, doors, rain, wind...), and
    // the pages of its own they go on.
    std::vector<GamePage> GamePages() override;
    std::vector<GameOption> GameOptions() override;
    void SetGameOption(const std::string& key, bool on) override;
    std::string UseGameOption(const std::string& key, int value) override;
    bool ChangedChoices(std::string& key, std::vector<std::string>& choices) override;
    bool TakeNotice(std::string& text) override;

    std::vector<std::pair<const char*, double>> Readings() override;
    std::vector<std::string> TakeTrouble() override { return std::exchange(trouble_, {}); }
    void SetUnattended(bool on) override { unattended_ = on; }
    void SetMenuDraws(int perSecond) override { overlay_.MostDraws(perSecond); }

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
        std::string by;  // the option it's for, to tell what that one costs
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
    int unknownScans_ = 0;  // reads in a row that found no frozen stat still missing
    void LoadProfile();
    void MakeLights();  // the menu's glows, shadows and sheens (Icon::FadeUp and on)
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
    bool unattended_ = false;           // the self-test is on (core/AutoTest.h)
    std::vector<std::string> trouble_;  // for TakeTrouble
    // The wardrobe's lists, filled in from the game's thread (ChangedChoices).
    int wardrobeKind_ = 0;
    std::vector<GameActions::NamedPiece> wardrobePieces_, wardrobeWorn_;
    std::vector<std::pair<std::string, std::vector<std::string>>> changedChoices_;
    // ---------- Gta6GameTrust.cpp: copies of the saves, what each option costs, the last crash ----------
    static void AddTrustPages(std::vector<GamePage>& pages);
    static void AddTrustOptions(std::vector<GameOption>& options);
    bool SupportsTrust(const std::string& key, bool& known);
    bool UseTrust(const std::string& key, int value, std::string& notice);
    void StepTrust();
    void TraceTrust(const std::string& what);
    bool InUse(const std::string& key) const;
    float CostOf(const std::string& key) const;  // microseconds a frame, -1 when that isn't known
    float FpsLost(float micros);
    std::vector<std::pair<std::string, float>> Dearest() const;
    std::string CostSummary();
    std::string CrashDetail(const crash::Report& last) const;
    std::string CopyCrashReport();
    crash::Keeper keeper_;
    std::string crashNotice_, crashReport_, crashTell_;
    unsigned long long trustAt_ = 0;
    long long playedSeconds_ = 0, openSeconds_ = 0;
    int overFor_ = 0;
    bool guardOn_ = false;
    float ownFrameMs_ = 0.0f;
    std::set<std::string> toldDear_;
    saves::Guard guard_;
    // ---------- Gta6GameKits.cpp: scenes, add-on files, what's going on, pictures ----------
    static void AddKitPages(std::vector<GamePage>& pages);
    static void AddKitOptions(std::vector<GameOption>& options);
    bool SupportsKits(const std::string& key, bool& known);
    bool UseKits(const std::string& key, int value, std::string& notice);
    void KeepSteps(int step, int turn);
    void ReadScenes();
    void ShowScenes();
    void KeepScene(const Scene& scene);
    std::vector<Scene> scenes_;
    int savingScene_ = -1;
    std::string PictureFile(const std::string& name) const;
    void FindPicture(const std::string& name);
    void ReadPictures();
    void TakePicture(const std::string& name, unsigned long long inMs);
    void ForgetPicture(const std::string& file);
    void PictureOfPlace(const char* what, std::size_t place);
    void VehicleAsked(const std::string& modelId);
    void StepPictures();
    struct PictureSlot {
        std::string file;
        int image = -1;
        unsigned long long used = 0;
        bool bad = false;
    };
    std::vector<PictureSlot> slots_;
    std::set<std::string> pictureFiles_;  // in vicex\pictures, without the ending
    std::string askedPicture_, askedPictureFile_, lastSpawn_;
    std::uint64_t askedPackKey_ = 0;  // askedPicture_ comes from pack_
    PicturePack pack_;                // the vehicles' pictures that come with ViceX
    int picturesMode_ = 0;  // Pictures > Take pictures
    struct Shot {
        std::string file;
        unsigned long long at = 0, until = 0;
        int afterSpawn = 0, hidden = 0;
    } shot_;  // the picture to take next
    bool hidden_ = false, toldDark_ = false;
    // ---------- Gta6GameExtras.cpp: the sandbox, one person, objects, items... ----------
    static void AddExtraPages(std::vector<GamePage>& pages);
    static void AddExtraOptions(std::vector<GameOption>& options);
    bool SupportsExtra(const std::string& key, bool& known);
    bool SetExtra(const std::string& key, bool on);  // false: not one of its options
    bool UseExtra(const std::string& key, int value, std::string& notice);
    void EndExtras();    // ViceX is stopping: your own character back, nobody left frozen
    void TakeAnswers();  // the lists the game's thread read, into the menu
    void TakeParts(GameActions::Answer& answer);
    void ShowParts(int type);
    void ListPlaces(int which);
    void ShowTraining(const std::vector<std::uint32_t>& levels);
    void KeepMore();       // brake power, the spawn limit and the spread picks
    void DrawEspArrows();
    bool BrakeHeld();
    void PedalsHeld(bool& gas, bool& brake);  // for cruise control; the handbrake counts as the brake
    // ---------- Gta6GameFun.cpp: chaos mode, challenges, drive timers, names ----------
    static void AddFunPages(std::vector<GamePage>& pages);
    static void AddFunOptions(std::vector<GameOption>& options);
    bool SupportsFun(const std::string& key, bool& known);
    bool SetFun(const std::string& key, bool on);  // false: not one of its options
    bool UseFun(const std::string& key, int value, std::string& notice);
    void StepFun();
    void DrawFun();
    void KeepRunIndoors(bool on);
    bool StartSurprise();  // false: none can come now
    void KeepSurprise();
    void EndSurprise();
    void HoldTimeScale(float scale);
    bool TimeScaleYours() const { return timeScaleAt_ != 0 && GetTickCount64() - timeScaleAt_ < 250; }
    unsigned long long timeScaleAt_ = 0;  // when the menu last asked for a game speed
    ChaosClock chaos_;
    int surprise_ = -1, lastSurprise_ = -1;  // the one going on, and the last that came
    double surpriseLeft_ = 0.0, funAt_ = 0.0;
    Survival survival_;
    DragTimer drag_;
    JumpMeter jump_;
    bool jumpBest_ = false;
    double jumpShown_ = 0.0, dragBest_ = 0.0, recordsUntil_ = 0.0, forgetArmedAt_ = -10.0;  // on screen until
    Records records_;  // records.txt, read when first needed
    bool recordsRead_ = false;
    void ReadMyRecords();
    bool Record(const char* name, double value, bool lowerWins);  // true: a new record, kept
    double Best(const char* name);                                // 0: none yet
    PlaceNames placeNames_;  // names.txt
    std::string PlaceName(const char* what, std::size_t place) const;
    void SetPlaceName(const char* what, std::size_t place, const std::string& name);
    std::string NamePlace(const char* what, int pick, const std::vector<SavedSet>& sets);
    bool WriteText(const char* name, const std::string& text);
    enum : int { kFoundPlace, kFoundClothes, kFoundItem, kFoundWeapon };  // Found::kind
    void KeepRiotOnYou();
    void ReadFlyKeys(float& forward, float& right, float& up, bool& fast);
    static const char* PersonLabel(int pick);  // the kinds of people; nullptr past the last
    static std::uint64_t PersonModel(int pick);
    std::string ReadTextFile(const char* name) const;
    void ReadSaved();
    void ShowSaved();
    bool WriteSaved(const char* name, const std::vector<SavedSet>& sets);
    std::vector<SavedSet> garage_, loadouts_, loadoutParts_, looks_, cameras_;
    int savingCar_ = -1, savingLoadout_ = -1, savingLook_ = -1, savingCamera_ = -1;
    std::size_t nearObjects_ = 0;                    // how many Objects near you lists
    std::uint32_t lastAnimation_ = 0;
    std::vector<GameActions::NamedPiece> names_;     // the search's: every item, weapon and piece of clothing
    unsigned long long menuOpenAt_ = 0;              // when the menu was last open (Clean screen)
    bool clean_ = false;                             // Clean screen on and the menu closed
    int itemKind_ = 0;
    std::vector<std::uint32_t> items_, weapons_;     // what Item and Weapon by name list
    std::vector<GameActions::NamedPiece> parts_;     // the vehicle's, by the place (kind) they go in
    std::vector<std::uint32_t> partSlots_, partFitted_, partsShown_;
    std::vector<int> partTypes_;                     // the places Part type lists
    std::uintptr_t partsCar_ = 0;
    std::vector<Spot> spots_;               // locations.txt's
    std::vector<std::size_t> spotsShown_;   // what Place lists
    bool riotOnYou_ = false;
    std::string UseWardrobe(const std::string& key, int value);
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
    // Engine power, Top speed boost, Grip and Super jump's settings, kept from their picks.
    void KeepTuning();
    float JumpMetres() const;
    float AutopilotSpeed() const;        // m/s, Vehicles/Autopilot speed
    autodrive::Style DrivingStyle() const;  // with it, Vehicles/Driving style
    void KeepAutopilot();                // its settings, and whether you hold a driving key
    unsigned long long failArmedAt_ = 0;  // Missions/Fail mission: the first press, waiting for the second
    void SetAttitude(std::initializer_list<std::uint32_t> groups, int relation);
    std::vector<std::array<std::uint32_t, 3>> relations_;  // (relation, group, group), sent a few a frame
    void FlushRelations();
    void DrawEsp();
    void DrawCrosshair();
    void DrawWaypointMark();
    void DrawMonitors();
    std::vector<GameActions::Seen> seen_;
    std::map<std::uint64_t, std::string> modelNames_;  // vehicles.txt's names, by model key
    int normalMinute_ = -1;      // the game's own minute length, read before Clock speed changes it
    bool minuteChanged_ = false;
    unsigned long long minuteCheckedAt_ = 0;
    float fastRunTimes_ = 1.0f, runSpeedTimes_ = 1.0f;  // Fast run and Run speed: the push follows the larger
    int frozenWanted_ = -1;      // Police/Freeze wanted level: the level kept
    unsigned long long ghostClearedAt_ = 0;
    bool riot_ = false;
    bool backedUp_ = false;
    std::filesystem::file_time_type commandsWritten_{};
    unsigned long long commandsCheckedAt_ = 0;

    std::filesystem::path dataFolder_;
    bool listEverything_ = false;
    std::size_t landmarkCount_ = 0;  // places read from locations.txt
    const std::atomic<bool>& stop_;
    Overlay overlay_;
    Host host_ = CurrentHost();
    bool Ask(TextBox& box, std::string& text);     // the text box, over the game
    bool AskAmount(bool bank, long long& amount);  // Set cash, Set bank money
    bool reduceMotion_ = false;
    DarnerPadHold padHold_;                        // darner and larp (their trainer page)
    // No trainer page: ViceX holds them itself, on each way the host reads a controller.
    XInputPadHold xinputHold_{HoldsPadOnImport(host_, TrainerPageOn(host_), NativeHost() != nullptr), KeepsXInputGetStateEx(host_)};
    SdlPadHold sdlHold_{HoldsPadOnImport(host_, TrainerPageOn(host_), NativeHost() != nullptr)};
    HidPadHold hidHold_{HoldsPadOnImport(host_, TrainerPageOn(host_), NativeHost() != nullptr)};
    Pads pads_;
    MenuKeyBlock keyBlock_;

    GameImage image_;
    bool imageThere_ = false;  // seen, though not looked into yet
    GameClock clock_;
    GamePlayer player_;
    GameActions actions_;
    std::vector<VehicleCategory> catalog_;  // from vehicles.txt, read once
    unsigned long long rainbowAt_ = 0;      // Rainbow paint: when the vehicle was last painted
    unsigned long long starsAskedAt_ = 0;   // Wanted level 1 to 5: when, until the stars come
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
    static constexpr int kIconCount = static_cast<int>(Icon::LineUp) + 1;
    std::array<int, kIconCount> icons_{};
    bool textInputUsed_ = false;
};

}  // namespace vicex::gta6
