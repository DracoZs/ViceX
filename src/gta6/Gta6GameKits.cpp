// The menu's side of scenes, add-on files, what's going on (for the rules and
// the prompts) and the pictures the player's own ViceX takes in their game.
// Pictures stay in vicex\pictures on this PC: none come with ViceX, and
// nothing is sent anywhere.
#include <windows.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <iterator>

#include "core/AddOns.h"
#include "core/Lang.h"
#include "core/Names.h"
#include "gta6/Gta6Game.h"
#include "gta6/Log.h"

namespace vicex::gta6 {
namespace {

using Op = GameActions::ExtraOp;

constexpr std::size_t kScenePlaces = 10;
constexpr float kSteps[] = {0.5f, 1.0f, 5.0f, 0.05f, 0.25f};
constexpr float kTurns[] = {15.0f, 45.0f, 90.0f, 1.0f, 5.0f};
constexpr int kPictureSlots = 6;      // decoded pictures kept in memory
constexpr int kHiddenFrames = 5;      // ViceX off the screen before a picture is taken
constexpr unsigned long long kSettleMs = 1800;    // a new vehicle lands and loads its paint first
constexpr unsigned long long kSpawnWaitMs = 15000;

template <std::size_t N>
float At(const float (&list)[N], int pick) {
    return list[std::clamp<int>(pick, 0, static_cast<int>(N) - 1)];
}

std::string SceneFileName(std::size_t place) { return "scene-" + std::to_string(place + 1) + ".txt"; }

}  // namespace

// ---------- The menu's rows ----------

void Gta6Game::AddKitPages(std::vector<GamePage>& pages) {
    pages.push_back({"Scenes", brand::kWorld, Icon::SectionWorld, "World"});
    pages.push_back({"Pictures", brand::kFavorites, Icon::SectionSettings, "Tools"});
}

void Gta6Game::AddKitOptions(std::vector<GameOption>& options) {
    using K = GameOption::Kind;
    options.push_back({"Objects", "Step", "How far Up, Down, Away, Closer, Left and Right move the object each time", K::Choice,
                       {"50 cm", "1 m", "5 m", "5 cm", "25 cm"}, true});
    options.push_back({"Objects", "Turn step", "How far Turn left and Turn right turn it each time", K::Choice,
                       {"15 degrees", "45 degrees", "90 degrees", "1 degree", "5 degrees"}, true});
    std::vector<std::string> places;
    for (std::size_t i = 0; i < kScenePlaces; ++i) places.push_back(std::to_string(i + 1) + ": empty");
    GameOption place{"Scenes", "Scene place", "The ten places to keep a scene in: the options below work on the one picked", K::Choice, places, true};
    place.saved = false;
    place.picture = "scene-{}";
    options.push_back(std::move(place));
    options.push_back({"Scenes", "Save the scene", "Keeps every object you put with ViceX, where it is now", K::Action, {}});
    options.push_back({"Scenes", "Put the scene back", "Makes its objects again, each in its place: be near it, or use Go to the scene first", K::Action, {}});
    options.push_back({"Scenes", "Go to the scene", "Takes you to where you stood when you saved it", K::Action, {}});
    options.push_back({"Scenes", "Name this scene", "Type a name for the place picked", K::Action, {}});
    options.push_back({"Scenes", "Delete the objects you put", "Every object ViceX made since the game started goes away; saved scenes stay", K::Action, {}});
    options.push_back({"Pictures", "Take pictures", "Shown beside the menu for the option you're on. ViceX hides for a moment while it takes one",
                       K::Choice, {"New vehicles and what you save", "Only when I ask", "Never, and show none"}, true});
    options.push_back({"Pictures", "Picture of the last vehicle", "Of the last one you spawned, as your screen shows it now: turn the camera first", K::Action, {}});
    options.push_back({"Pictures", "Where they are", "Pictures stay on your PC and ViceX sends them nowhere", K::Action, {}});
}

bool Gta6Game::SupportsKits(const std::string& key, bool& known) {
    known = true;
    if (key == "Objects/Step" || key == "Objects/Turn step") return actions_.CanExtra(Op::ObjectDo);
    if (key == "Scenes/Go to the scene") return actions_.CanScenes() && (actions_.CanTeleport() || player_.Located());
    if (key.rfind("Scenes/", 0) == 0) return actions_.CanScenes();
    if (key.rfind("Pictures/", 0) == 0) return actions_.CanSpawn();
    known = false;
    return false;
}

bool Gta6Game::UseKits(const std::string& key, int value, std::string& notice) {
    if (key == "Objects/Step" || key == "Objects/Turn step") {
        KeepSteps(key == "Objects/Step" ? value : Pick("Objects/Step"), key == "Objects/Turn step" ? value : Pick("Objects/Turn step"));
        return true;
    }
    if (key == "Pictures/Take pictures") {
        picturesMode_ = value;
        return true;
    }
    if (key == "Pictures/Picture of the last vehicle") {
        if (picturesMode_ == 2) notice = "Pictures are off: change Take pictures first";
        else if (lastSpawn_.empty()) notice = "Spawn a vehicle first";
        else TakePicture(lastSpawn_, 0);
        return true;
    }
    if (key == "Pictures/Where they are") {
        notice = "In mods\\vicex\\pictures: " + std::to_string(pictureFiles_.size()) + ". Delete any you don't want";
        return true;
    }
    if (key.rfind("Scenes/", 0) != 0) return false;
    if (key == "Scenes/Scene place") return true;
    const auto place = static_cast<std::size_t>(std::clamp<int>(Pick("Scenes/Scene place"), 0, static_cast<int>(kScenePlaces) - 1));
    if (key == "Scenes/Delete the objects you put") {
        actions_.Extra(Op::SceneClear);
    } else if (key == "Scenes/Save the scene") {
        savingScene_ = static_cast<int>(place);
        actions_.Extra(Op::SceneRead);
    } else if (scenes_[place].objects.empty()) {
        notice = "That place is empty";
    } else if (key == "Scenes/Put the scene back") {
        const Scene& scene = scenes_[place];
        Vec3 me{};
        if (PlayerPosition(me) && std::hypot(me.x - scene.at[0], me.y - scene.at[1]) > 250.0f) {
            notice = "That scene is far from here: use Go to the scene first";
            return true;
        }
        actions_.LoadScene(scene);
        notice = "Putting the scene back: " + std::to_string(scene.objects.size());
    } else if (key == "Scenes/Go to the scene") {
        const Scene& scene = scenes_[place];
        TeleportTo({scene.at[0], scene.at[1], scene.at[2]});
    } else if (key == "Scenes/Name this scene") {
        std::string name = PlaceName("scene", place);
        if (!RequestText("Name", name)) return true;
        name = CleanName(name);
        SetPlaceName("scene", place, name);
        ShowScenes();
        notice = name.empty() ? "Name taken away" : "Named: " + name;
    }
    return true;
}

void Gta6Game::KeepSteps(int step, int turn) { actions_.SetObjectSteps(At(kSteps, step), At(kTurns, turn)); }

// ---------- Scenes ----------

void Gta6Game::ReadScenes() {
    scenes_.assign(kScenePlaces, {});
    for (std::size_t i = 0; i < kScenePlaces; ++i) scenes_[i] = ReadScene(ReadTextFile(SceneFileName(i).c_str()));
    ShowScenes();
}

void Gta6Game::ShowScenes() {
    std::vector<std::string> labels;
    for (std::size_t i = 0; i < scenes_.size(); ++i) {
        const std::size_t n = scenes_[i].objects.size();
        const std::string given = PlaceName("scene", i);
        labels.push_back(std::to_string(i + 1) + ": " + (n == 0           ? lang::Tr("empty")
                                                         : !given.empty() ? given
                                                                          : lang::Tr("objects") + " " + std::to_string(n)));
    }
    changedChoices_.push_back({"Scenes/Scene place", std::move(labels)});
}

void Gta6Game::KeepScene(const Scene& scene) {
    if (scene.objects.empty()) return notices_.push_back("Put some objects first, in World > Objects");
    if (savingScene_ < 0) return;
    const auto place = static_cast<std::size_t>(savingScene_);
    savingScene_ = -1;
    if (!WriteText(SceneFileName(place).c_str(), WriteScene(scene))) return notices_.push_back("Couldn't write it: see vicex.log");
    scenes_[place] = scene;
    notices_.push_back("Scene kept: " + std::to_string(scene.objects.size()));
    ShowScenes();
    PictureOfPlace("scene", place);
}

// ---------- What's going on ----------

Moment Gta6Game::Now() {
    actions_.WatchMoment();
    const GameActions::Surroundings around = actions_.LastMoment();
    Moment now;
    now.known = around.known;
    now.inVehicle = around.inVehicle;
    now.onRoof = around.onRoof;
    now.dead = around.dead;
    now.health = around.health;
    now.wanted = WantedLevel();
    int hour = 0, minute = 0;
    if (clock_.Located() && clock_.Running() && clock_.Read(hour, minute)) now.hour = hour;
    return now;
}

// ---------- Add-on files ----------

std::vector<std::pair<std::string, std::string>> Gta6Game::ReadAddOns() {
    std::vector<std::pair<std::string, std::string>> files;
    std::error_code error;
    for (std::filesystem::directory_iterator it(dataFolder_ / "addons", error), end; !error && it != end; it.increment(error)) {
        std::error_code mine;
        if (!it->is_regular_file(mine) || it->path().extension() != L".txt" || files.size() >= 200) continue;
        std::ifstream in(it->path(), std::ios::binary);
        std::string text(kMostAddOnBytes, '\0');
        in.read(text.data(), static_cast<std::streamsize>(text.size()));
        text.resize(static_cast<std::size_t>(std::max<std::streamsize>(0, in.gcount())));
        files.emplace_back(Narrow(it->path().stem().wstring()), std::move(text));
    }
    std::sort(files.begin(), files.end());
    return files;
}

bool Gta6Game::WriteAddOnFile(const std::string& name, const std::string& text) {
    std::error_code error;
    std::filesystem::create_directories(dataFolder_ / "addons", error);
    // Short names can be Windows' own ("con", "nul", "com1").
    const std::string file = name.size() <= 4 ? "addon-" + name : name;
    const auto path = dataFolder_ / "addons" / (file + ".txt");
    if (std::filesystem::exists(path, error)) return false;
    return WriteText(("addons\\" + file + ".txt").c_str(), text);
}

bool Gta6Game::CopyText(const std::string& text) {
    if (!OpenClipboard(nullptr)) return false;
    bool done = false;
    EmptyClipboard();
    const std::wstring wide = Widen(text);
    if (const HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, (wide.size() + 1) * sizeof(wchar_t)); memory != nullptr) {
        if (auto* to = static_cast<wchar_t*>(GlobalLock(memory)); to != nullptr) {
            std::copy(wide.c_str(), wide.c_str() + wide.size() + 1, to);
            GlobalUnlock(memory);
            done = SetClipboardData(CF_UNICODETEXT, memory) != nullptr;
        }
        if (!done) GlobalFree(memory);
    }
    CloseClipboard();
    return done;
}

// Read only when the player asks for it (Add-ons > Add from the clipboard).
bool Gta6Game::PasteText(std::string& text) {
    text.clear();
    if (!OpenClipboard(nullptr)) return false;
    if (const HANDLE memory = GetClipboardData(CF_UNICODETEXT); memory != nullptr) {
        if (const auto* from = static_cast<const wchar_t*>(GlobalLock(memory)); from != nullptr) {
            std::wstring wide(from, wcsnlen(from, std::min<std::size_t>(GlobalSize(memory) / sizeof(wchar_t), kMostAddOnBytes)));
            GlobalUnlock(memory);
            text = Narrow(wide);
        }
    }
    CloseClipboard();
    return !text.empty();
}

// ---------- Pictures ----------

// "vehicle-<model>" as the core names it, to the model's key: typed names and
// keys of the same model share one picture.
std::string Gta6Game::PictureFile(const std::string& name) const {
    if (name.rfind("vehicle-", 0) != 0) return name;
    char file[40];
    std::snprintf(file, sizeof(file), "vehicle-%016llX", static_cast<unsigned long long>(ModelKey(name.substr(8))));
    return file;
}

void Gta6Game::ReadPictures() {
    pictureFiles_.clear();
    std::error_code error;
    for (std::filesystem::directory_iterator it(dataFolder_ / "pictures", error), end; !error && it != end; it.increment(error)) {
        if (it->path().extension() == L".jpg") pictureFiles_.insert(Narrow(it->path().stem().wstring()));
    }
}

bool Gta6Game::HasPicture(const std::string& name) {
    if (picturesMode_ == 2 || clean_ || pictureFiles_.empty()) return false;
    if (name != askedPicture_) {
        askedPicture_ = name;
        askedPictureFile_ = PictureFile(name);
    }
    return pictureFiles_.count(askedPictureFile_) != 0;
}

bool Gta6Game::DrawPicture(const std::string& name, float x, float y, float width, float height, float alpha) {
    if (!HasPicture(name)) return false;
    const unsigned long long now = GetTickCount64();
    auto slot = std::find_if(slots_.begin(), slots_.end(), [&](const PictureSlot& s) { return s.file == askedPictureFile_; });
    if (slot == slots_.end()) {
        const auto path = dataFolder_ / "pictures" / (askedPictureFile_ + ".jpg");
        if (static_cast<int>(slots_.size()) < kPictureSlots) {
            slots_.push_back({});
            slot = std::prev(slots_.end());
            slot->image = overlay_.LoadImageFile(path);
        } else {
            slot = std::min_element(slots_.begin(), slots_.end(), [](const PictureSlot& a, const PictureSlot& b) { return a.used < b.used; });
            if (slot->image < 0) slot->image = overlay_.LoadImageFile(path);
            else if (!overlay_.ReloadImageFile(slot->image, path)) slot->bad = true;
        }
        slot->bad = slot->image < 0 || slot->bad;
        slot->file = askedPictureFile_;
        if (slot->bad) {  // not a picture after all: forgotten, so the disk isn't read again
            pictureFiles_.erase(slot->file);
            slot->file.clear();
            slot->bad = false;
            return false;
        }
    }
    slot->used = now;
    overlay_.Image(slot->image, x, y, width, height, {255, 255, 255, static_cast<std::uint8_t>(std::lround(std::clamp(alpha, 0.0f, 1.0f) * 255.0f))}, true);
    return true;
}

void Gta6Game::TakePicture(const std::string& name, unsigned long long inMs) {
    shot_ = {};
    shot_.file = PictureFile(name);
    shot_.at = GetTickCount64() + inMs;
}

// The picture of a place just saved to; without one, the old one would show
// what was there before.
void Gta6Game::PictureOfPlace(const char* what, std::size_t place) {
    const std::string name = std::string(what) + "-" + std::to_string(place + 1);
    if (picturesMode_ == 0) return TakePicture(name, 0);
    ForgetPicture(name);
}

void Gta6Game::ForgetPicture(const std::string& file) {
    if (pictureFiles_.erase(file) == 0) return;
    std::error_code error;
    std::filesystem::remove(dataFolder_ / "pictures" / (file + ".jpg"), error);
    for (PictureSlot& slot : slots_) {
        if (slot.file == file) slot.file.clear();
    }
}

void Gta6Game::VehicleAsked(const std::string& modelId) {
    lastSpawn_ = "vehicle-" + modelId;
    if (picturesMode_ != 0 || pictureFiles_.count(PictureFile(lastSpawn_)) != 0) return;
    TakePicture(lastSpawn_, 0);
    shot_.afterSpawn = actions_.SpawnsFound() + 1;
    shot_.until = GetTickCount64() + kSpawnWaitMs;
}

// Waits for the vehicle, takes ViceX off the screen for a few frames, copies
// the middle of the game's window, and that's it: one copy of the screen for
// each picture, never one a frame.
void Gta6Game::StepPictures() {
    hidden_ = false;
    if (shot_.file.empty()) return;
    const unsigned long long now = GetTickCount64();
    if (shot_.afterSpawn != 0) {
        if (now > shot_.until) shot_ = {};  // it never came
        else if (actions_.SpawnsFound() >= shot_.afterSpawn) {
            shot_.afterSpawn = 0;
            shot_.at = now + kSettleMs;
        }
        return;
    }
    if (now < shot_.at) return;
    if (!InPlay() || InScene() || !overlay_.GameInFront()) {
        if (now - shot_.at > kSpawnWaitMs) shot_ = {};
        return;
    }
    if (shot_.hidden < kHiddenFrames) {
        ++shot_.hidden;
        hidden_ = true;
        return;
    }
    const std::string file = shot_.file;
    shot_ = {};
    std::error_code error;
    std::filesystem::create_directories(dataFolder_ / "pictures", error);
    LARGE_INTEGER from{}, to{}, second{};
    QueryPerformanceFrequency(&second);
    QueryPerformanceCounter(&from);
    const auto taken = overlay_.TakePicture(dataFolder_ / "pictures" / (file + ".jpg"));
    QueryPerformanceCounter(&to);
    char line[120];
    std::snprintf(line, sizeof(line), "Picture: %s, %.1f ms on ViceX's thread",
                  taken == Overlay::Picture::Taken ? "taken" : taken == Overlay::Picture::Dark ? "all dark, not kept" : "couldn't be written",
                  static_cast<double>(to.QuadPart - from.QuadPart) * 1000.0 / static_cast<double>(second.QuadPart));
    log::Write(line);
    if (taken == Overlay::Picture::Taken) {
        pictureFiles_.insert(file);
        for (PictureSlot& slot : slots_) {
            if (slot.file == file) slot.file.clear();
        }
    } else if (!toldDark_) {
        toldDark_ = true;  // once: with full screen on, Windows gives other programs a black picture
        notices_.push_back(taken == Overlay::Picture::Dark ? "The picture came out dark: use borderless window in the game's settings"
                                                           : "The picture couldn't be written: see vicex.log");
    }
}

}  // namespace vicex::gta6
