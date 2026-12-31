// GTA VI on PengVIn, for ViceX's menu: the adapter between the core (IGame)
// and what PengVIn gives a mod. It lives on PengVIn's HUD thread; everything
// that touches the game goes through Script.
//
// An option is here only if PengVIn's documented mod interface can do it. The
// rest say so in Settings > Not available here (WhyNot).
#pragma once

#include <array>
#include <filesystem>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

#include "core/IGame.h"
#include "gta6/DataFiles.h"
#include "pengvin/Input.h"
#include "pengvin/Screen.h"
#include "pengvin/Script.h"

namespace vicex::pengvin {

class Game final : public IGame {
public:
    // `mod`: ViceX's own files. `data`: the player's (settings, profiles).
    Game(Script& script, Input& input, const std::filesystem::path& mod, const std::filesystem::path& data);

    // Each menu frame, before and after the trainer's.
    void Refresh() { now_ = script_.Look(); }
    void DrawExtras();
    void SetFps(float fps) { fps_ = fps; }
    pengvin::Screen& Drawing() { return screen_; }

    // The text box. PengVIn's callbacks can't wait for the player to type, so
    // RequestText answers "cancelled" the first time and opens the box; once
    // there's an answer, whoever asked runs again and gets it.
    bool Typing() const { return typing_; }
    void Type(const std::vector<std::uint32_t>& letters, const Input::Edits& edits);
    void DrawTextBox();
    bool TakeAnswered();       // the box was just accepted: run what asked again
    void ForgetAnswers() { answers_.clear(); }

    // ---------- Canvas ----------
    float AspectRatio() override { return screen_.AspectRatio(); }
    void DrawBox(float x, float y, float w, float h, brand::Rgba color) override { screen_.Box(x, y, w, h, color); }
    void DrawLabel(const std::string& text, float x, float y, float scale, brand::Rgba color, TextAlign align,
                   float rightEdge) override {
        screen_.Label(text, x, y, scale, color, align, rightEdge);
    }
    float MeasureLabel(const std::string& text, float scale) override { return screen_.Measure(text, scale); }
    void DrawIcon(Icon icon, float x, float y, float w, float h, brand::Rgba color) override {
        screen_.Draw(icon, x, y, w, h, color);
    }
    bool DrawHeaderImage(Header header, float x, float y, float w, float h, brand::Rgba tint) override {
        return screen_.DrawHeader(header, x, y, w, h, tint);
    }
    bool HasIcon(Icon icon) override { return screen_.Has(icon); }

    // ---------- IGame ----------
    bool InPlay() override { return now_.ready; }
    bool InScene() override { return now_.scene; }
    bool Supports(const std::string& key) override;
    std::string WhyNot(const std::string& key) override;
    bool RequestText(const std::string& title, std::string& text) override;
    void Trace(const std::string& what) override { script_.Log("used: " + what); }
    float GameFps() override { return fps_; }
    void BlockGameInputThisFrame() override {}  // Input keeps the menu's keys from the game
    void HideHudThisFrame() override {}

    void SetPlayerInvincible(bool on) override;
    int WantedLevel() override { return now_.wanted; }
    void SetWantedLevel(int) override {}
    void ClearWantedLevel() override;
    void SuperJumpThisFrame() override;
    void SetFastRun(bool on) override;
    void SetFastSwim(bool) override {}
    void RestoreStaminaThisFrame() override;
    void SetNeverRagdoll(bool on) override;
    void SetInvisible(bool on) override;
    void ExplosiveMeleeThisFrame() override {}
    void HealPlayer() override;
    void CleanPlayer() override;
    void SetUnlimitedBreath(bool on) override;
    bool AddCash(int) override { return false; }
    bool AddBankMoney(int) override { return false; }
    void FlyThisFrame() override;
    void StopFlying() override { script_.StopFlying(); }

    std::vector<Choice> PartnerLooks() override { return {}; }
    bool SpawnPartner(const std::string&) override { return false; }
    bool HasPartner() override { return false; }
    void SetPartnerInvincible(bool) override {}
    void DismissPartner() override {}
    std::vector<Choice> Animals() override { return {}; }
    bool SpawnAnimal(const std::string&) override { return false; }

    std::vector<VehicleCategory> VehicleCatalog() override { return catalog_; }
    bool SpawnVehicle(const std::string& modelId) override;
    void SetSpawnInside(bool on) override { script_.SetSpawnInside(on); }
    bool RepairVehicle() override;
    bool FlipVehicle() override;
    bool UpgradeVehicle() override;
    bool PaintVehicle(brand::Rgba) override { return false; }
    bool SetNeon(bool, brand::Rgba) override { return false; }
    bool SetPlate(const std::string&) override { return false; }
    bool CleanVehicle() override;
    bool BoostVehicle() override;
    bool DeleteVehicle() override;
    float VehicleSpeed() override { return now_.inVehicle ? now_.speed : -1.0f; }
    void SetVehicleInvincible(bool on) override;
    void SetBulletproofTires(bool on) override;
    void SetSeatbelt(bool on) override;
    void SetStayOnBike(bool on) override;
    void HornBoostThisFrame() override { script_.HornBoost(); }
    void SetDriftMode(bool) override {}
    void RainbowPaintThisFrame(brand::Rgba) override {}
    bool EnterLastVehicle() override;

    void GiveAllWeapons() override;
    void RemoveAllWeapons() override;
    void SetInfiniteAmmo(bool) override {}
    void ExplosiveAmmoThisFrame() override {}
    void FireAmmoThisFrame() override {}
    void SetOneHitKill(bool) override {}
    void TeleportGunThisFrame() override {}

    void SetTime(int hour, int minute) override;
    std::vector<Choice> WeatherTypes() override;
    void SetWeather(const std::string& weatherId) override;
    void FreezeTime(bool on) override;
    void SetTimeScale(float scale) override;
    void SetGravity(int) override {}
    void SetBlackout(bool on) override;
    void TrafficOffThisFrame() override;
    void PedestriansOffThisFrame() override;
    void ClearArea() override;
    void SetRiotMode(bool on) override;
    std::vector<Choice> WeatherScenes() override;
    void ApplyWeatherScene(const std::string& sceneId) override;

    bool TeleportToWaypoint() override;
    std::vector<Place> Landmarks() override;
    bool TeleportForward(float metres) override;
    bool PlayerPosition(Vec3& position) override;
    bool TeleportTo(const Vec3& position) override;

    std::vector<GamePage> GamePages() override;
    std::vector<GameOption> GameOptions() override;
    void SetGameOption(const std::string& key, bool on) override;
    std::string UseGameOption(const std::string& key, int value) override;
    bool TakeNotice(std::string& text) override { return script_.TakeNotice(text); }
    int MenuLanguage(int wanted) override;
    Moment Now() override;

    std::vector<std::pair<std::string, std::string>> ReadAddOns() override;
    bool WriteAddOnFile(const std::string& name, const std::string& text) override;
    std::string LoadSettings() override;
    void SaveSettings(const std::string& text) override;
    bool ReadProfileFile(const std::string& name, std::string& text) override;
    bool WriteProfileFile(const std::string& name, const std::string& text) override;

private:
    struct Option;                      // a row of ViceX's own on PengVIn (Game.cpp)
    static const std::vector<Option>& Options();
    static const Option* Find(const std::string& key);

    bool Asked(const char* key) const;  // a toggle asked for a moment ago
    int Pick(const char* key) const;    // a choice's place, 0 when never picked
    void RememberSpot();
    void SetAttitude(std::initializer_list<std::uint32_t> groups, int pick);
    void KeepPicks();                   // the choices that are kept up, not used once
    void KeepProofs();
    void ClearEveryFewSeconds();
    void SetRainModule(const char* module);
    std::string Spawn(std::uint64_t key, const std::string& name, int size);
    void DrawCrosshair();
    void DrawMark();
    void DrawMonitors();
    void DrawPanel(float y, const std::vector<std::string>& lines);

    Script& script_;
    Input& input_;
    std::filesystem::path mod_, data_;
    pengvin::Screen screen_;
    Snapshot now_;
    float fps_ = -1.0f;
    std::vector<VehicleCategory> catalog_;
    std::vector<gta6::Spot> spots_;
    std::unordered_map<std::string, double> askedAt_;
    std::unordered_map<std::string, int> picks_;
    double clearedAt_ = -1e9;
    bool frozen_ = false, riot_ = false, haveUndo_ = false;
    float freezeAt_ = 0.0f;  // hour * 60 + minute
    Vec3 undo_{};

    bool typing_ = false, answered_ = false;
    std::string typingTitle_, typed_;
    std::map<std::string, std::string> answers_;
};

}  // namespace vicex::pengvin
