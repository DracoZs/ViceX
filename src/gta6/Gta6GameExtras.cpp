// The menu's side of GameActionsExtras.cpp: the Sandbox, One person, Objects,
// Animations, Items, Parts, Saved vehicles and Places pages, playing as
// someone else, loadouts and the free camera.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <random>
#include <set>

#include "core/Lang.h"
#include "gta6/Gta6Game.h"
#include "gta6/Log.h"

namespace vicex::gta6 {
namespace {

using A = GameActions;
using Toy = A::Toy;
using Op = A::ExtraOp;
using Labels = std::vector<std::string>;

struct ToyOption {
    const char* label;
    Toy toy;
    const char* help;
};
constexpr ToyOption kToys[] = {
    {"Telekinesis", Toy::Telekinesis, "Aim at a person or a vehicle to lift it and carry it; shoot to throw it"},
    {"Freeze gun", Toy::FreezeGun, "Whoever or whatever you shoot stays where it is, until you turn this off"},
    {"Gravity gun", Toy::GravityGun, "Whoever or whatever you shoot floats away, until you turn this off"},
    {"Knockout gun", Toy::KnockoutGun, "Whoever you aim at when you shoot is knocked out"},
    {"Vehicle gun", Toy::VehicleGun, "Each shot throws a vehicle from the traffic where you aim"},
    {"Super punch", Toy::SuperPunch, "Whoever you hit up close flies away"},
    {"Ignition touch", Toy::Ignition, "Whoever you touch catches fire"},
    {"Fire trail", Toy::FireTrail, "You leave a line of fire behind you"},
    {"Chain explosions", Toy::ChainExplosions, "A vehicle that blows up sets off the ones beside it"},
    {"Meteor shower", Toy::Meteors, "Meteors fall around you"},
    {"Tornado", Toy::Tornado, "A tornado wanders near you and takes people and vehicles with it"},
    {"Black hole", Toy::BlackHole, "A black hole ahead of you pulls in people and vehicles"},
    {"Earthquake", Toy::Earthquake, "The ground shakes, and people and vehicles jump"},
    {"Anti-gravity", Toy::AntiGravity, "People and vehicles around you float up, and come down when you turn this off"},
    {"Zombies", Toy::Zombies, "People in the street come for you with their hands"},
    {"Car rain", Toy::CarRain, "Vehicles from the traffic fall from the sky around you"},
};

struct Animation {
    const char* label;
    const char* scenario;
};
constexpr Animation kSitting[] = {
    {"Chair", "SIT_CHAIR"},
    {"Chair: bored", "SIT_CHAIR_BORED"},
    {"Chair: drinking", "SIT_CHAIR_DRINK"},
    {"Chair: laptop", "SIT_CHAIR_LAPTOP"},
    {"Chair: slumped", "SIT_CHAIR_SLUMPED"},
    {"Chair: smoking", "SIT_CHAIR_SMOKE"},
    {"Chair: tablet", "SIT_CHAIR_TABLET"},
    {"Chair: scared", "COWER_CHAIR"},
    {"Bench", "SIT_BENCH"},
    {"Bench: bored", "SIT_BENCH_BORED"},
    {"Bench: drinking", "SIT_BENCH_DRINK"},
    {"Bench: laptop", "SIT_BENCH_LAPTOP"},
    {"Bench: smoking", "SIT_BENCH_SMOKE"},
    {"Bar stool", "SIT_BARSTOOL"},
    {"Bar stool: drinking", "SIT_BARSTOOL_DRINK"},
    {"Ground", "SIT_GROUND"},
    {"Ground: bored", "SIT_GROUND_BORED"},
    {"Ground: drinking", "SIT_GROUND_DRINK"},
    {"Ground: homeless", "SIT_GROUND_HOMELESS"},
    {"Ground: meditating", "SIT_GROUND_MEDITATE"},
    {"Ground: smoking", "SIT_GROUND_SMOKE"},
    {"Ground: yoga", "SIT_GROUND_YOGA"},
    {"Curb", "SIT_CURB"},
    {"Curb: crying", "SIT_CURB_CRY"},
    {"Curb: drinking", "SIT_CURB_DRINK"},
    {"Curb: smoking", "SIT_CURB_SMOKE"},
    {"Steps", "SIT_STEPS"},
    {"Steps: drinking", "SIT_STEPS_DRINK"},
    {"Steps: reading", "SIT_STEPS_READ"},
    {"Steps: smoking", "SIT_STEPS_SMOKE"},
    {"Ledge", "SIT_LEDGE"},
    {"Ledge: drinking", "SIT_LEDGE_DRINK"},
    {"Ledge: fishing", "SIT_LEDGE_FISHING"},
    {"Ledge: at the pool", "SIT_LEDGE_POOL"},
    {"Ledge: smoking", "SIT_LEDGE_SMOKE"},
    {"Railing", "SIT_RAILING"},
    {"Bench: drinking drunk", "SIT_BENCH_DRINK_DRUNK"},
    {"Chair: drinking drunk", "SIT_CHAIR_DRINK_DRUNK"},
    {"Chair: drinking and smoking", "SIT_CHAIR_DRINK_SMOKE"},
    {"Chair: reading a book", "SIT_CHAIR_READ_BOOK"},
    {"Chair: reading a magazine", "SIT_CHAIR_READ_MAGAZINE"},
    {"Chair: slumped, drinking", "SIT_CHAIR_SLUMPED_DRINK"},
    {"Chair: slumped, smoking", "SIT_CHAIR_SLUMPED_SMOKE"},
    {"Ground: reading a book", "SIT_GROUND_READ_BOOK"},
    {"Ground: smoking a pipe", "SIT_GROUND_SMOKE_PIPE"},
    {"Ledge: smoking drunk", "SIT_LEDGE_SMOKE_DRUNK"},
    {"Ledge: throwing up", "SIT_LEDGE_VOMIT_DRUNK"},
    {"Steps: smoking a joint", "SIT_STEPS_SMOKE_JOINT"},
};
constexpr Animation kStanding[] = {
    {"Waiting", "STAND_WAIT"},
    {"Standing around", "STAND_GENERIC"},
    {"Police guard", "STAND_POLICE_GUARD"},
    {"Smoking", "STAND_SMOKE"},
    {"Smoking drunk", "STAND_SMOKE_DRUNK"},
    {"Smoking a pipe", "STAND_SMOKE_PIPE"},
    {"Drinking", "STAND_DRINK"},
    {"Drinking drunk", "STAND_DRINK_DRUNK"},
    {"Cheering", "STAND_CHEER"},
    {"Cheering with a drink", "STAND_CHEER_DRINK"},
    {"Cheering and smoking", "STAND_CHEER_SMOKE"},
    {"Dancing: hip hop", "STAND_DANCE_HIPHOP_SMOKE"},
    {"Dancing: twerk", "STAND_DANCE_TWERK"},
    {"Reading a magazine", "STAND_READ_MAGAZINE"},
    {"Using a tablet", "STAND_TABLET"},
    {"Laptop on a counter", "STAND_COUNTER_LAPTOP"},
    {"Looking through binoculars", "STAND_BINOCULARS"},
    {"Browsing a table", "STAND_BROWSE_TABLE"},
    {"Looking something over", "STAND_INSPECT"},
    {"Fishing", "STAND_FISHING"},
    {"Squats", "STAND_SQUATS"},
    {"Stretching", "STAND_STRETCH"},
    {"Stretching the arms", "STAND_STRETCH_ARMS"},
    {"Peeing", "STAND_PEE"},
    {"Drilling a wall", "STAND_DRILL_WALL"},
    {"Hammering a wall", "STAND_HAMMER_WALL"},
    {"Welding on a counter", "STAND_WELD_COUNTER"},
    {"Leaf blower", "STAND_LEAFBLOWER"},
    {"Raking", "STAND_RAKE"},
    {"Mopping the floor", "STAND_MOP_FLOOR"},
    {"Wiping a bar", "STAND_CLEAN_BAR"},
    {"Wiping a counter", "STAND_CLEAN_COUNTER"},
    {"Wiping a table", "STAND_CLEAN_TABLE"},
    {"Cleaning a glass", "STAND_CLEAN_GLASS"},
    {"Cleaning a window", "STAND_CLEAN_WINDOW"},
    {"Computer on a counter", "STAND_COUNTER_COMPUTER"},
    {"Dancing: hip hop, lively", "STAND_DANCE_HIPHOP_HIGH"},
    {"Dancing: hip hop, calm", "STAND_DANCE_HIPHOP_LOW"},
    {"Dancing: latin, lively", "STAND_DANCE_LATIN_HIGH"},
    {"Dancing: latin, calm", "STAND_DANCE_LATIN_LOW"},
    {"Selfie in the mirror", "STAND_MIRROR_SELFIE"},
};
constexpr Animation kLeaning[] = {
    {"Back against a wall", "LEAN_WALL_BACK"},
    {"On a counter", "LEAN_COUNTER"},
    {"On a counter, texting", "LEAN_COUNTER_TEXTING"},
    {"On a bar", "LEAN_BAR_FRONT"},
    {"On a railing", "LEAN_RAILING"},
    {"On a railing, facing it", "LEAN_RAILING_FRONT"},
    {"On a railing, stretching", "LEAN_RAILING_STRETCH"},
    {"On a bar, drinking drunk", "LEAN_BAR_FRONT_DRINK_DRUNK"},
    {"On a railing, twerking", "LEAN_RAILING_DANCE_TWERK"},
    {"On a railing, drinking", "LEAN_RAILING_FRONT_DRINK"},
    {"On a railing, drinking drunk", "LEAN_RAILING_FRONT_DRINK_DRUNK"},
    {"On a railing, drunk", "LEAN_RAILING_FRONT_DRUNK"},
    {"On a railing, smoking drunk", "LEAN_RAILING_FRONT_DRUNK_SMOKE"},
    {"On a railing, smoking", "LEAN_RAILING_FRONT_SMOKE"},
    {"On a railing, throwing up", "LEAN_RAILING_FRONT_VOMIT_DRUNK"},
    {"Back against a wall, clipboard", "LEAN_WALL_BACK_CLIPBOARD"},
    {"Back against a wall, drinking", "LEAN_WALL_BACK_DRINK"},
    {"Back against a wall, drinking drunk", "LEAN_WALL_BACK_DRINK_DRUNK"},
    {"Back against a wall, smoking", "LEAN_WALL_BACK_SMOKE"},
    {"Back against a wall, smoking drunk", "LEAN_WALL_BACK_SMOKE_DRUNK"},
    {"Facing a wall, drunk", "LEAN_WALL_FRONT_DRUNK"},
};
constexpr Animation kKneeling[] = {
    {"Squatting", "SQUAT_GROUND"},
    {"Push-ups", "KNEEL_PUSHUPS_GROUND"},
    {"Looking something over, kneeling", "KNEEL_INSPECT"},
    {"Looking at the ground", "KNEEL_INSPECT_GROUND"},
    {"Searching a box", "KNEEL_BROWSE_BOX"},
    {"Weeding", "KNEEL_WEED"},
    {"Throwing up", "KNEEL_VOMIT_DRUNK"},
    {"Hammering the ground", "KNEEL_HAMMER_GROUND"},
    {"Hammering low on a wall", "KNEEL_HAMMER_WALL"},
    {"Welding on the ground", "KNEEL_WELD_GROUND"},
    {"Welding low on a wall", "KNEEL_WELD_WALL"},
    {"Taking photos", "KNEEL_PHOTOGRAPH"},
    {"Cleaning something", "KNEEL_REPAIR_CLEAN_LOOP"},
};
struct AnimationList {
    const char* key;
    const Animation* list;
    std::size_t count;
};
const AnimationList kAnimationLists[] = {
    {"Animations/Sitting", kSitting, std::size(kSitting)},
    {"Animations/Standing", kStanding, std::size(kStanding)},
    {"Animations/Leaning", kLeaning, std::size(kLeaning)},
    {"Animations/Kneeling", kKneeling, std::size(kKneeling)},
};

// In the order of GameActions::PersonAct and ObjectAct.
constexpr const char* kPersonActs[] = {
    "Heal them",        "Kill them",         "Freeze them",       "Let them move",       "Hands up",      "Walk around",
    "Fight you",        "Run from you",      "Bring them here",   "Go to them",          "Make them a bodyguard",
    "Throw them",       "Knock them out",    "Set them on fire",  "Make them unhurtable", "Make another like them",
    "Play as them",     "Delete them",
};
static_assert(std::size(kPersonActs) == static_cast<std::size_t>(A::PersonAct::Count));
constexpr const char* kObjectActs[] = {
    "Bring it here", "Up", "Down", "Away from you", "Closer to you", "To your left", "To your right", "Turn left", "Turn right", "Freeze it", "Let it move", "Throw it", "Make another like it",
    "Attach it to your vehicle", "Attach it to the last one picked", "Let it go", "Delete it",
};
static_assert(std::size(kObjectActs) == static_cast<std::size_t>(A::ObjectAct::Count));

// Everyday objects to put in front of you: ViceX's own list of names, each
// checked against the game's models by its key.
struct ObjectModel {
    const char* label;
    const char* model;
};
constexpr ObjectModel kObjectModels[] = {
    {"Air mattress", "prop_am_inflatable_lilo_01a"},
    {"Anchor", "prop_am_anchor_02a"},
    {"Antenna", "prop_am_antenna_02a"},
    {"Ashtray", "prop_am_ashtray_01a"},
    {"Backpack", "prop_am_backpack_01a"},
    {"Banana", "prop_am_banana_01a"},
    {"Barbecue", "prop_am_bbq_01a"},
    {"Basketball", "prop_am_basketball_01a"},
    {"Beach bag", "prop_am_beach_bag_01a"},
    {"Beach ball", "prop_am_beachball_01a"},
    {"Bench", "prop_am_bench_01a"},
    {"Blender", "prop_am_blender_01a"},
    {"Bollard", "prop_am_bollard_01a"},
    {"Bong", "prop_am_bong_01a"},
    {"Bucket", "prop_am_bucket_02a"},
    {"Cable spool", "prop_am_cablespool_02a"},
    {"Candle", "prop_am_candle_03a"},
    {"Cardboard box", "prop_am_box_cardboard_01a"},
    {"Cement mixer", "prop_am_cement_mixer_01a"},
    {"Chain-link fence", "prop_am_fence_chainlink_02a"},
    {"Chainsaw", "prop_am_chainsaw_01a"},
    {"Chess set", "prop_am_chess_01a"},
    {"Cigarette", "prop_am_cigarette_01a"},
    {"Coffee machine", "prop_am_vending_coffee_01a"},
    {"Coffee table", "prop_am_table_coffee_01a"},
    {"Concrete barrier", "prop_am_barrier_concrete_01a"},
    {"Container", "prop_am_container_01a"},
    {"Cooler", "prop_am_coolbox_01a"},
    {"Deck chair", "prop_am_chair_deck_01a"},
    {"Defibrillator", "prop_am_defibrillator_01a"},
    {"Dining table", "prop_am_table_dining_02a"},
    {"Drum kit", "prop_am_drum_kit_01a"},
    {"Dryer", "prop_am_dryer_01a"},
    {"Dumbbell", "prop_am_dumbbell_01a"},
    {"Dumpster", "prop_am_dumpster_01a"},
    {"Electric guitar", "prop_am_guitar_electric_01a"},
    {"Fan", "prop_am_fan_03a"},
    {"Fire extinguisher", "prop_am_extinguisher_01a"},
    {"Flashlight", "prop_am_torch_01a"},
    {"Fridge", "prop_am_fridge_01a"},
    {"Generator", "prop_am_generator_01a"},
    {"Glass", "prop_am_glass_01a"},
    {"Globe", "prop_am_globe_01a"},
    {"Gnome", "prop_am_gnome_01a"},
    {"Inflatable", "prop_am_inflatable_01a"},
    {"Inflatable flamingo", "prop_am_inflatable_flamingo_01a"},
    {"Jerry can", "prop_am_jerrycan_01a"},
    {"Kettle", "prop_am_kettle_01a"},
    {"Lantern", "prop_am_lantern_01a"},
    {"Laptop", "prop_am_laptop_01a"},
    {"Lawnmower", "prop_am_lawnmower_01a"},
    {"Lighter", "prop_am_lighter_01a"},
    {"Log", "prop_am_log_02a"},
    {"Luggage trolley", "prop_am_trolley_luggage_01a"},
    {"Mailbox", "prop_am_mailbox_01a"},
    {"Mannequin", "prop_am_mannequin_01a"},
    {"Metal barrel", "prop_am_barrel_metal_01a"},
    {"Metal barrier", "prop_am_barrier_metal_01a"},
    {"Metal chair", "prop_am_chair_metal_01a"},
    {"Metal crate", "prop_am_crate_metal_01a"},
    {"Metal desk", "prop_am_desk_metal_01a"},
    {"Metal shelf", "prop_am_shelf_metal_01a"},
    {"Metal table", "prop_am_table_metal_03a"},
    {"Microphone stand", "prop_am_microphone_stand_01a"},
    {"Microwave", "prop_am_microwave_01a"},
    {"Office chair", "prop_am_chair_office_01a"},
    {"Old book", "prop_am_book_old_01a"},
    {"Old cable spool", "prop_am_cablespool_old_01a"},
    {"Orange", "prop_am_orange_01a"},
    {"Pallet", "prop_am_pallet_01a"},
    {"Parasol", "prop_am_parasol_01a"},
    {"Parking meter", "prop_am_parking_meter_01a"},
    {"Picnic table", "prop_am_table_picnic_01a"},
    {"Pineapple", "prop_am_pineapple_01a"},
    {"Plastic barrel", "prop_am_barrel_plastic_01a"},
    {"Plastic barrier", "prop_am_barrier_plastic_01a"},
    {"Plastic basket", "prop_am_basket_plastic_01a"},
    {"Plastic chair", "prop_am_chair_plastic_01a"},
    {"Plastic crate", "prop_am_crate_plastic_01a"},
    {"Plastic dumpster", "prop_am_dumpster_plastic_01a"},
    {"Plastic shelf", "prop_am_shelf_plastic_01a"},
    {"Plastic table", "prop_am_table_plastic_01a"},
    {"Plate", "prop_am_plate_02a"},
    {"Pool table", "prop_am_pool_table_01a"},
    {"Pot", "prop_am_pot_03a"},
    {"Printer", "prop_am_printer_02a"},
    {"Propeller", "prop_am_propeller_01a"},
    {"Pumpkin", "prop_am_pumpkin_01a"},
    {"Radio", "prop_am_radio_01a"},
    {"Scaffold", "prop_am_scaffold_01a"},
    {"Shopping bag", "prop_am_shopping_bag_01a"},
    {"Shopping basket", "prop_am_shopping_basket_01a"},
    {"Soda machine", "prop_am_vending_soda_01a"},
    {"Speaker", "prop_am_speaker_01a"},
    {"Stage light", "prop_am_stage_light_02a"},
    {"Stepladder", "prop_am_stepladder_02a"},
    {"Stop sign", "prop_am_sign_stop_01a"},
    {"Streetlight", "prop_am_streetlight_01a"},
    {"Sun lounger", "prop_am_lounger_01a"},
    {"Surfboard", "prop_am_surfboard_01a"},
    {"Table", "prop_am_table_01a"},
    {"Toolbox", "prop_am_toolbox_01a"},
    {"Towel", "prop_am_towel_01a"},
    {"Traffic cone", "prop_am_roadcone_01a"},
    {"Trash bag", "prop_am_binbag_01a"},
    {"Trash can", "prop_am_bin_02a"},
    {"TV", "prop_am_tv_01a"},
    {"Vacuum cleaner", "prop_am_vacuum_01a"},
    {"Watermelon", "prop_am_watermelon_01a"},
    {"Wheelbarrow", "prop_am_wheelbarrow_01a"},
    {"Wooden alligator", "prop_am_wooden_alligator_01a"},
    {"Wooden barrel", "prop_am_barrel_wood_01a"},
    {"Wooden bench", "prop_am_bench_wood_03a"},
    {"Wooden bollard", "prop_am_bollard_wood_01a"},
    {"Wooden chair", "prop_am_chair_wood_01a"},
    {"Wooden crate", "prop_am_crate_wood_01a"},
    {"Wooden fence", "prop_am_fence_wood_01a"},
    {"Yoga mat", "prop_am_yogamat_01a"},
};

// Percent of the weapon's own (Weapons/Bullet spread and the three after it).
constexpr const char* kPercentLabels[] = {"100%", "0%", "25%", "50%", "75%", "150%", "200%", "300%"};
constexpr int kPercents[] = {100, 0, 25, 50, 75, 150, 200, 300};
constexpr const char* kRecoverLabels[] = {"100%", "50%", "150%", "200%", "300%", "500%"};
constexpr int kRecovers[] = {100, 50, 150, 200, 300, 500};
constexpr float kAimCircles[] = {5.0f, 3.0f, 8.0f, 12.0f, 20.0f};
constexpr float kBrakeTimes[] = {0.0f, 2.0f, 3.0f, 5.0f, 10.0f, -1.0f};
constexpr int kSpawnLimits[] = {0, 2, 5, 10, 20, 30};

// In the order TrainingRead tells them: who << 16 | skill << 8, and how many levels it has.
struct TrainingOption {
    const char* key;
    const char* label;
    std::uint32_t word;
    int levels;
};
constexpr TrainingOption kTraining[] = {
    {"Training/Jason's strength", "Jason's strength", 0x00000, 4}, {"Training/Jason's cardio", "Jason's cardio", 0x00100, 4},
    {"Training/Jason's focus", "Jason's focus", 0x00200, 4},       {"Training/Lucia's strength", "Lucia's strength", 0x10000, 5},
    {"Training/Lucia's cardio", "Lucia's cardio", 0x10100, 4},     {"Training/Lucia's focus", "Lucia's focus", 0x10200, 4},
};

// Places of: near you, then locations.txt's regions and categories.
constexpr const char* kRegions[] = {"Vice City", "Vice Beach", "Towns", "Keys & Islands", "Counties & Wilderness"};
constexpr const char* kCategories[] = {"Nature & Landmarks", "Entertainment & Leisure", "Transport", "Emergency & Government",
                                       "Gas Stations"};
constexpr std::size_t kMostNear = 40;

constexpr float kCameraSpeeds[] = {15.0f, 5.0f, 30.0f, 60.0f};
constexpr std::size_t kGarage = 10, kLoadouts = 5, kOutfitPlaces = 10, kCameraPlaces = 5;

const char* const kListFirst = "Select to list them";

std::string Trimmed(std::string text) {
    const auto first = text.find_first_not_of(" \t");
    if (first == std::string::npos) return {};
    return text.substr(first, text.find_last_not_of(" \t") - first + 1);
}

std::uint32_t BitsOf(float value) {
    std::uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

Labels Numbers(std::size_t count) {
    Labels labels;
    for (std::size_t i = 0; i < count; ++i) labels.push_back(std::to_string(i + 1));
    return labels;
}

// A model's key: 0x... as it is, or its name's.
std::uint64_t TypedModel(const std::string& name) {
    const bool key = name.rfind("0x", 0) == 0 || name.rfind("0X", 0) == 0;
    return key ? std::strtoull(name.c_str() + 2, nullptr, 16) : ModelKey(name);
}

}  // namespace

std::string PieceLabel(const std::string& head, std::uint32_t item) {
    char hex[16];
    std::snprintf(hex, sizeof(hex), "%08X", item);
    return head + " (" + hex + ")";
}

void Gta6Game::AddExtraPages(std::vector<GamePage>& pages) {
    pages.push_back({"Sandbox", brand::kWorld, Icon::SectionWorld, "World"});
    pages.push_back({"One person", brand::kWorld, Icon::SectionWorld, "World"});
    pages.push_back({"Objects", brand::kWorld, Icon::SectionWorld, "World"});
    pages.push_back({"Animations", brand::kPlayer, Icon::SectionPlayer, "Player"});
    pages.push_back({"Training", brand::kPlayer, Icon::SectionPlayer, "Player"});
    pages.push_back({"Items", brand::kPlayer, Icon::SectionPlayer, "Player"});
    pages.push_back({"Parts", brand::kVehicles, Icon::SectionVehicles, "Vehicles"});
    pages.push_back({"Saved vehicles", brand::kVehicles, Icon::SectionVehicles, "Vehicles"});
    pages.push_back({"Places", brand::kTeleport, Icon::SectionTeleport, "Teleport"});
    AddFunPages(pages);
}

void Gta6Game::AddExtraOptions(std::vector<GameOption>& options) {
    using K = GameOption::Kind;
    const auto toggle = [&](const char* page, const char* label, const char* help) {
        options.push_back(GameOption{page, label, help, K::Toggle, {}});
    };
    const auto action = [&](const char* page, const char* label, const char* help) {
        options.push_back(GameOption{page, label, help, K::Action, {}});
    };
    const auto choice = [&](const char* page, const char* label, const char* help, Labels choices, bool live = false) {
        options.push_back(GameOption{page, label, help, K::Choice, std::move(choices), live});
    };

    for (const ToyOption& toy : kToys) toggle("Sandbox", toy.label, toy.help);
    action("Sandbox", "Shockwave", "Throws everyone and everything around you away");
    action("Sandbox", "Ground slam", "You jump and come down hard: the landing is a shockwave");
    action("Sandbox", "Ejector seat", "Throws you out of your vehicle, up into the air");

    action("One person", "Pick aimed person", "The person you aim at is the one the option below works on");
    choice("One person", "What to do", "Done to the person you picked, or the one you aim at; Select does it",
           Labels(std::begin(kPersonActs), std::end(kPersonActs)));

    action("Objects", "Pick aimed object", "The object you aim at (or the vehicle) is the one the option below works on");
    choice("Objects", "What to do with it", "Done to the object you picked; Select does it",
           Labels(std::begin(kObjectActs), std::end(kObjectActs)));
    Labels objects;
    for (const ObjectModel& object : kObjectModels) objects.emplace_back(object.label);
    choice("Objects", "Spawn an object", "Everyday objects of the game; Select puts one in front of you, and picks it", std::move(objects));
    choice("Objects", "Objects near you", "Those within 30 m, nearest first; Select picks one", {kListFirst});
    action("Objects", "List the objects again", "Reads the objects around you again, for the list above");
    action("Objects", "Spawn object by name", "Type an object's model name, or its key as 0x...: it's put in front of you, and picked");

    choice("Animations", "Who does it", "You, the person you picked (or aim at), or everyone near you on foot",
           {"You", "The person you picked", "Everyone near you"}, true);
    const auto animations = [&](const char* label, const char* help, const AnimationList& list) {
        Labels labels;
        for (std::size_t i = 0; i < list.count; ++i) labels.emplace_back(list.list[i].label);
        choice("Animations", label, help, std::move(labels));
    };
    animations("Sitting", "Your character sits that way, where you stand; Select starts it", kAnimationLists[0]);
    animations("Standing", "What your character does on their feet; Select starts it", kAnimationLists[1]);
    animations("Leaning", "Your character leans that way; Select starts it", kAnimationLists[2]);
    animations("Kneeling", "What your character does on their knees; Select starts it", kAnimationLists[3]);
    action("Animations", "Random animation", "One of those above, whichever");
    action("Animations", "The last one again", "Starts the last animation once more");
    action("Animations", "Animation by name", "Type the name of one of the game's scenarios (STAND_SMOKE, say)");
    action("Animations", "Stop the animation", "Your character is yours again (walking away stops it too)");

    for (const TrainingOption& t : kTraining) {
        choice("Training", t.label, "Select sets it in the story, as the game's own workouts do; the body changes once you save and load",
               Numbers(static_cast<std::size_t>(t.levels)));
    }
    action("Training", "Read the levels", "Marks, in the rows above, the level each one has now");

    choice("Wardrobe", "Who to dress", "Who this page works on: you, or the person picked in World > One person",
           {"You", "The person you picked"}, true);
    choice("Wardrobe", "Outfit place", "The ten places to keep an outfit in: the options below work on the one picked",
           Numbers(kOutfitPlaces), true);
    options.back().picture = "outfit-{}";
    action("Wardrobe", "Wear the saved outfit", "Puts on, piece by piece, the outfit kept in the place picked above");
    action("Wardrobe", "Save this outfit", "Keeps every catalog piece worn now in the place picked above");
    action("Wardrobe", "Clear this outfit", "Forgets the outfit kept in the place picked above");
    action("Wardrobe", "Wear their look", "You put on what the person you picked (or aim at) wears, when it fits your body");

    Labels kinds;
    for (int i = 0; i < A::kItemKindCount; ++i) kinds.emplace_back(A::kItemKinds[i].label);
    choice("Items", "Kind of item", "Which items the list below has, from the game's own catalog", std::move(kinds), true);
    choice("Items", "Item", "Every item of that kind, by its name in the game; Select gives you one", {kListFirst});

    choice("Parts", "Part type", "The places for parts on the vehicle you're in; Select reads them", {"Select to read them"}, true);
    choice("Parts", "Part", "Every part that fits there, by its name in the game; Select fits it", {"Pick a part type first"});
    action("Parts", "Take the part off", "The part fitted in that place comes off");

    Labels garage, loadouts;
    for (std::size_t i = 0; i < kGarage; ++i) garage.push_back(std::to_string(i + 1));
    for (std::size_t i = 0; i < kLoadouts; ++i) loadouts.push_back(std::to_string(i + 1));
    choice("Saved vehicles", "Garage place", "The ten places to keep a vehicle in: the options below work on the one picked", garage, true);
    options.back().picture = "garage-{}";
    action("Saved vehicles", "Spawn the saved vehicle", "The vehicle kept in the place picked above, with its parts and its colors");
    action("Saved vehicles", "Save this vehicle", "Keeps the model and the parts of the vehicle you're in, in the place picked above");
    action("Saved vehicles", "Clear this place", "Forgets the vehicle kept in the place picked above");

    Labels lists{"Near you"};
    lists.insert(lists.end(), std::begin(kRegions), std::end(kRegions));
    lists.insert(lists.end(), std::begin(kCategories), std::end(kCategories));
    choice("Places", "Places of", "Which places the list below has; Select lists them again", std::move(lists), true);
    choice("Places", "Place", "Select takes you there", {kListFirst});

    Labels people;
    for (int i = 0; const char* label = PersonLabel(i); ++i) people.emplace_back(label);
    choice("Body and clothes", "Play as",
           "You become someone else; your own character waits, hidden and unhurt (go back before you save). Select does it", people);
    action("Body and clothes", "Play as by name", "Type a person's model name, or its key as 0x..., to play as them");
    action("Body and clothes", "Back to your character", "You're yourself again, where you are now");
    action("NPCs", "Spawn person by name", "Type a person's model name, or its key as 0x...: they come in front of you");
    action("Body and clothes", "Swap character",
           "You play as the story's other character, who comes to you; a save keeps you as them, so swap back before one");
    choice("Vehicles", "Brake power", "How hard the vehicle you drive brakes while you hold the brake",
           {"Normal", "2x", "3x", "5x", "10x", "Stops dead"}, true);
    choice("Spawner", "Most spawned vehicles", "With more than these, the ones you spawned first are taken away (never the one you're in)",
           {"No limit", "2", "5", "10", "20", "30"}, true);
    toggle("World", "Riot includes you", "With Riot mode on, everyone is against you too");
    toggle("Camera and HUD", "Free camera",
           "The camera leaves your character: move it as in Fly mode. Your character waits where they are");
    choice("Camera and HUD", "Free camera speed", "How fast the free camera moves (faster with Sprint held)",
           {"15 m/s", "5 m/s", "30 m/s", "60 m/s"}, true);
    action("Camera and HUD", "Go where the camera is", "With the free camera on: your character is put there, on the ground");
    choice("Camera and HUD", "Camera place",
           "The five places to keep the free camera's spot in: the two options below work on the one picked", Numbers(kCameraPlaces), true);
    action("Camera and HUD", "Camera to the saved place", "With the free camera on: it goes to the place picked above");
    action("Camera and HUD", "Save the camera's place", "With the free camera on: keeps where it is, in the place picked above");
    toggle("Camera and HUD", "Clean screen",
           "To record: with the menu closed ViceX draws nothing, notices too (only the cinematic bars stay). Not saved");
    options.back().saved = false;
    toggle("ESP", "Arrows to hostiles", "An arrow around the crosshair to each person fighting you who is off the screen");
    toggle("Weapons", "Aim assist", "Your shot also hits the person nearest the crosshair, inside a circle (the story game's people only)");
    choice("Weapons", "Aim assist: where", "Where the assisted shot hits", {"Chest", "Head"}, true);
    choice("Weapons", "Aim assist: circle", "How far from the crosshair someone can be, in degrees", {"5", "3", "8", "12", "20"}, true);
    const Labels percents(std::begin(kPercentLabels), std::end(kPercentLabels));
    choice("Weapons", "Bullet spread", "How far your bullets stray, against the weapon's own (No spread, when on, wins)", percents, true);
    choice("Weapons", "Crosshair bloom", "The most the crosshair opens while you fire, against the weapon's own", percents, true);
    choice("Weapons", "Bloom per shot", "How much each shot opens the crosshair, against the weapon's own", percents, true);
    choice("Weapons", "Crosshair recovery", "How fast the crosshair closes again, against the weapon's own",
           Labels(std::begin(kRecoverLabels), std::end(kRecoverLabels)), true);
    choice("Weapons", "Weapon by name", "Every weapon in the game, by its name; Select gives you one, if you have a place for it",
           {kListFirst});
    choice("Weapons", "Loadout place", "The five places to keep your weapons in: the two options below work on the one picked", loadouts, true);
    action("Weapons", "Give loadout", "The weapons kept in the place picked above, with their parts, in place of the ones you carry");
    action("Weapons", "Save loadout", "Keeps the weapons you carry, with their parts, in the place picked above");
    AddFunOptions(options);
}

bool Gta6Game::SupportsExtra(const std::string& key, bool& known) {
    if (const bool can = SupportsFun(key, known); known) return can;
    known = true;
    const auto page = [&](const char* name) { return key.rfind(name, 0) == 0; };
    if (page("Sandbox/")) {
        for (const ToyOption& toy : kToys) {
            if (key.compare(8, std::string::npos, toy.label) == 0) return actions_.CanToy(toy.toy);
        }
        return actions_.CanExtra(key == "Sandbox/Shockwave" ? Op::Shockwave : key == "Sandbox/Ground slam" ? Op::GroundSlam : Op::EjectorSeat);
    }
    if (page("One person/")) return actions_.CanExtra(Op::PersonDo);
    if (key == "Objects/Spawn object by name" || key == "Objects/Spawn an object") return actions_.CanExtra(Op::ObjectDo) && actions_.CanSpawnObjects();
    if (page("Objects/")) return actions_.CanExtra(Op::ObjectDo);
    if (page("Animations/")) return actions_.CanExtra(Op::Animation);
    if (page("Training/")) return actions_.CanTraining();
    if (key == "Body and clothes/Swap character") return actions_.CanSwap();
    if (key == "Vehicles/Brake power") return actions_.CanBrakes();
    if (key == "Spawner/Most spawned vehicles") return Supports("Spawner/Despawn previous");
    if (page("Weapons/Aim assist")) return actions_.CanAimAssist();
    if (key == "Weapons/Bullet spread" || key == "Weapons/Crosshair bloom" || key == "Weapons/Bloom per shot" ||
        key == "Weapons/Crosshair recovery") {
        return actions_.CanGunplay();
    }
    if (key == "ESP/Arrows to hostiles") return Supports("ESP/People");
    if (key == "Camera and HUD/Clean screen") return true;
    if (key == "Camera and HUD/Camera place" || key == "Camera and HUD/Camera to the saved place" ||
        key == "Camera and HUD/Save the camera's place" || key == "Camera and HUD/Go where the camera is") {
        return actions_.CanToy(Toy::FreeCamera);
    }
    if (page("Items/")) return actions_.CanItems();
    if (page("Parts/")) return actions_.CanParts();
    if (page("Saved vehicles/")) return actions_.CanParts() && actions_.CanSpawn();
    if (page("Places/")) return landmarkCount_ > 0 && actions_.CanTeleport();
    if (key == "Body and clothes/Play as" || key == "Body and clothes/Play as by name" || key == "Body and clothes/Back to your character") {
        return actions_.CanPlayAs() && actions_.CanSpawnPeople();
    }
    if (key == "NPCs/Spawn person by name") return actions_.CanSpawnPeople();
    if (key == "Camera and HUD/Free camera" || key == "Camera and HUD/Free camera speed") return actions_.CanToy(Toy::FreeCamera);
    if (key == "Weapons/Weapon by name" || key == "Weapons/Loadout place" || key == "Weapons/Save loadout" ||
        key == "Weapons/Give loadout") {
        return actions_.CanExtra(Op::WeaponGive);
    }
    if (key == "World/Riot includes you") return Supports("World/Riot mode");
    known = false;
    return false;
}

// A toggle of these pages: asked for again every frame while it's on, and over by itself once it isn't.
bool Gta6Game::SetExtra(const std::string& key, bool on) {
    if (SetFun(key, on)) return true;
    if (key == "Camera and HUD/Free camera") {
        if (!on) return true;
        float forward = 0.0f, right = 0.0f, up = 0.0f;
        bool fast = false;
        ReadFlyKeys(forward, right, up, fast);
        actions_.FreeCamera(forward, right, up, fast,
                            kCameraSpeeds[std::clamp(Pick("Camera and HUD/Free camera speed"), 0, static_cast<int>(std::size(kCameraSpeeds)) - 1)]);
        return true;
    }
    if (key == "Weapons/Aim assist") {
        if (on) {
            actions_.KeepAimAssist(Pick("Weapons/Aim assist: where") == 1,
                                   kAimCircles[std::clamp(Pick("Weapons/Aim assist: circle"), 0, static_cast<int>(std::size(kAimCircles)) - 1)]);
        }
        return true;
    }
    // Both are read where they're drawn.
    if (key == "Camera and HUD/Clean screen" || key == "ESP/Arrows to hostiles") return true;
    if (key.rfind("Sandbox/", 0) != 0) return false;
    for (const ToyOption& toy : kToys) {
        if (on && key.compare(8, std::string::npos, toy.label) == 0) actions_.KeepToy(toy.toy);
    }
    return true;
}

void Gta6Game::EndExtras() {
    actions_.StopToys();
    // The game's driver would go on without ViceX; ~Gta6Game waits for this.
    if (actions_.Driving()) actions_.Extra(Op::DriveStop);
    if (!actions_.PlayingAs()) return;
    actions_.Extra(Op::BackToYou);
    for (int i = 0; i < 30 && actions_.PlayingAs(); ++i) Sleep(50);
}

// ---------- Vehicles and loadouts kept ----------

std::string Gta6Game::ReadTextFile(const char* name) const {
    std::ifstream in(dataFolder_ / name, std::ios::binary);
    return in ? std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()) : std::string();
}

void Gta6Game::ReadSaved() {
    garage_ = ReadSavedSets(ReadTextFile("saved-vehicles.txt"), kGarage);
    loadouts_ = ReadSavedSets(ReadTextFile("loadouts.txt"), kLoadouts);
    loadoutParts_ = ReadSavedSets(ReadTextFile("loadout-parts.txt"), kLoadouts);
    looks_ = ReadSavedSets(ReadTextFile("my-outfits.txt"), kOutfitPlaces);
    cameras_ = ReadSavedSets(ReadTextFile("camera-places.txt"), kCameraPlaces);
    placeNames_ = ReadNames(ReadTextFile("names.txt"));
    ShowSaved();
    ReadScenes();
    ReadPictures();
}

void Gta6Game::ShowSaved() {
    Labels cars, weapons;
    for (std::size_t i = 0; i < garage_.size(); ++i) {
        std::string what = lang::Tr("empty");
        if (garage_[i].model != 0) {
            const auto name = modelNames_.find(garage_[i].model);
            char hex[24];
            std::snprintf(hex, sizeof(hex), "%016llX", static_cast<unsigned long long>(garage_[i].model));
            what = name != modelNames_.end() ? name->second : std::string(hex);
            if (const std::string given = PlaceName("vehicle", i); !given.empty()) what = given + " (" + what + ")";
        }
        cars.push_back(std::to_string(i + 1) + ": " + what);
    }
    for (std::size_t i = 0; i < loadouts_.size(); ++i) {
        const std::size_t n = loadouts_[i].parts.size();
        const std::string given = PlaceName("loadout", i);
        weapons.push_back(std::to_string(i + 1) + ": " + (n == 0            ? lang::Tr("empty")
                                                          : !given.empty() ? given
                                                                           : lang::Tr("weapons") + " " + std::to_string(n)));
    }
    Labels outfits, cameras;
    for (std::size_t i = 0; i < looks_.size(); ++i) {
        const std::size_t n = looks_[i].parts.size();
        const std::string given = PlaceName("outfit", i);
        outfits.push_back(std::to_string(i + 1) + ": " + (n == 0            ? lang::Tr("empty")
                                                          : !given.empty() ? given
                                                                           : lang::Tr("pieces") + " " + std::to_string(n)));
    }
    for (std::size_t i = 0; i < cameras_.size(); ++i) {
        cameras.push_back(std::to_string(i + 1) + ": " + lang::Tr(cameras_[i].parts.size() == 3 ? "saved" : "empty"));
    }
    changedChoices_.push_back({"Wardrobe/Outfit place", std::move(outfits)});
    changedChoices_.push_back({"Camera and HUD/Camera place", std::move(cameras)});
    changedChoices_.push_back({"Saved vehicles/Garage place", std::move(cars)});
    changedChoices_.push_back({"Weapons/Loadout place", std::move(weapons)});
}

bool Gta6Game::WriteSaved(const char* name, const std::vector<SavedSet>& sets) {
    return WriteText(name, WriteSavedSets(sets));
}

// ---------- Places ----------

void Gta6Game::ListPlaces(int which) {
    spotsShown_.clear();
    Labels labels;
    const auto regions = static_cast<int>(std::size(kRegions)), categories = static_cast<int>(std::size(kCategories));
    if (which <= 0 || which > regions + categories) {
        Vec3 me;
        if (PlayerPosition(me)) {
            std::vector<std::pair<float, std::size_t>> near_;
            for (std::size_t i = 0; i < spots_.size(); ++i) {
                near_.emplace_back(std::hypot(spots_[i].place.position.x - me.x, spots_[i].place.position.y - me.y), i);
            }
            std::sort(near_.begin(), near_.end());
            if (near_.size() > kMostNear) near_.resize(kMostNear);
            for (const auto& [metres, i] : near_) {
                spotsShown_.push_back(i);
                labels.push_back(spots_[i].place.label + " - " + std::to_string(static_cast<int>(metres)) + " m");
            }
        }
    } else {
        const std::string wanted = which <= regions ? kRegions[which - 1] : kCategories[which - 1 - regions];
        for (std::size_t i = 0; i < spots_.size(); ++i) {
            if ((which <= regions ? spots_[i].region : spots_[i].category) == wanted) spotsShown_.push_back(i);
        }
        std::sort(spotsShown_.begin(), spotsShown_.end(),
                  [&](std::size_t a, std::size_t b) { return spots_[a].place.label < spots_[b].place.label; });
        for (std::size_t i : spotsShown_) labels.push_back(spots_[i].place.label);
    }
    if (labels.empty()) labels.push_back(lang::Tr("None"));
    changedChoices_.push_back({"Places/Place", std::move(labels)});
}

// ---------- Parts ----------

// The parts of the place picked, the fitted one marked.
void Gta6Game::ShowParts(int type) {
    partsShown_.clear();
    if (type < 0 || static_cast<std::size_t>(type) >= partTypes_.size()) return;
    const int slot = partTypes_[static_cast<std::size_t>(type)];
    const std::uint32_t fitted = partFitted_[static_cast<std::size_t>(slot)];
    Labels labels;
    for (const auto& part : parts_) {
        if (part.kind != slot) continue;
        partsShown_.push_back(part.item);
        std::string label = part.name.empty() ? PieceLabel(std::to_string(partsShown_.size()), part.item) : part.name;
        if (part.item == fitted) label += " [" + lang::Tr("fitted") + "]";
        labels.push_back(std::move(label));
    }
    changedChoices_.push_back({"Parts/Part", std::move(labels)});
}

void Gta6Game::TakeParts(GameActions::Answer& answer) {
    partTypes_.clear();
    partsShown_.clear();
    parts_ = std::move(answer.list);
    partSlots_ = std::move(answer.slots);
    partFitted_ = std::move(answer.fitted);
    partFitted_.resize(partSlots_.size());
    Labels labels;
    for (std::size_t slot = 0; slot < partSlots_.size(); ++slot) {
        // A place has no name of its own: its first named part stands for it.
        const auto mine = [&](const GameActions::NamedPiece& p) { return p.kind == static_cast<int>(slot); };
        const auto first = std::find_if(parts_.begin(), parts_.end(), mine);
        if (first == parts_.end()) continue;
        const std::string number = std::to_string(partTypes_.size() + 1);
        labels.push_back(first->name.empty() ? PieceLabel(number, partSlots_[slot]) : number + ": " + first->name);
        partTypes_.push_back(static_cast<int>(slot));
    }
    if (labels.empty()) {
        labels.push_back(lang::Tr("None for this vehicle"));
        changedChoices_.push_back({"Parts/Part", {lang::Tr("None")}});
    }
    const int pick = std::clamp(Pick("Parts/Part type"), 0, static_cast<int>(labels.size()) - 1);
    picks_["Parts/Part type"] = pick;
    changedChoices_.push_back({"Parts/Part type", std::move(labels)});
    ShowParts(pick);
}

// ---------- What was asked, and what came back ----------

void Gta6Game::TakeAnswers() {
    if (garage_.empty()) ReadSaved();
    GameActions::Answer answer;
    const auto names = [&](const char* key, std::vector<std::uint32_t>& items) {
        items.clear();
        Labels labels;
        for (const auto& piece : answer.list) {
            items.push_back(piece.item);
            labels.push_back(piece.name.empty() ? PieceLabel(std::to_string(items.size()), piece.item) : piece.name);
        }
        if (labels.empty()) labels.push_back(lang::Tr(answer.ok ? "None" : "Load a game first"));
        changedChoices_.push_back({key, std::move(labels)});
    };
    while (actions_.TakeAnswer(answer)) {
        switch (answer.what) {
            case Op::ItemList:
                if (static_cast<int>(answer.model) == itemKind_) names("Items/Item", items_);
                break;
            case Op::WeaponList: names("Weapons/Weapon by name", weapons_); break;
            case Op::PartsRead: TakeParts(answer); break;
            case Op::CarRead:
                if (!answer.ok || savingCar_ < 0) {
                    notices_.push_back("Get in a vehicle first");
                    break;
                }
                // Another model isn't the one the name was for.
                if (garage_[static_cast<std::size_t>(savingCar_)].model != answer.model) {
                    SetPlaceName("vehicle", static_cast<std::size_t>(savingCar_), {});
                }
                garage_[static_cast<std::size_t>(savingCar_)] = {answer.model, answer.fitted};
                notices_.push_back(WriteSaved("saved-vehicles.txt", garage_) ? "Saved vehicle: kept" : "Couldn't write it: see vicex.log");
                PictureOfPlace("garage", static_cast<std::size_t>(savingCar_));
                ShowSaved();
                break;
            case Op::LoadoutRead:
                if (!answer.ok || answer.fitted.empty() || savingLoadout_ < 0) {
                    notices_.push_back("You carry no weapons");
                    break;
                }
                loadouts_[static_cast<std::size_t>(savingLoadout_)] = {0, answer.fitted};
                loadoutParts_[static_cast<std::size_t>(savingLoadout_)] = {0, answer.slots};
                WriteSaved("loadout-parts.txt", loadoutParts_);
                notices_.push_back(WriteSaved("loadouts.txt", loadouts_) ? "Loadout: kept" : "Couldn't write it: see vicex.log");
                ShowSaved();
                break;
            case Op::LookRead:
                if (!answer.ok || answer.fitted.empty() || savingLook_ < 0) {
                    notices_.push_back("Nothing from the catalog to keep");
                    break;
                }
                looks_[static_cast<std::size_t>(savingLook_)] = {0, answer.fitted};
                notices_.push_back(WriteSaved("my-outfits.txt", looks_) ? "Outfit: kept" : "Couldn't write it: see vicex.log");
                PictureOfPlace("outfit", static_cast<std::size_t>(savingLook_));
                ShowSaved();
                break;
            case Op::CameraRead: {
                if (!answer.ok || savingCamera_ < 0) break;
                // An exact 0 is kept as the smallest step from it: the saved lists leave zeros out.
                SavedSet place{1, {}};
                for (float at : answer.at) place.parts.push_back(at == 0.0f ? 1u : BitsOf(at));
                cameras_[static_cast<std::size_t>(savingCamera_)] = place;
                notices_.push_back(WriteSaved("camera-places.txt", cameras_) ? "Camera place: kept" : "Couldn't write it: see vicex.log");
                ShowSaved();
                break;
            }
            case Op::TrainingRead:
            case Op::TrainingSet: ShowTraining(answer.fitted); break;
            case Op::ObjectsNear: {
                Labels labels;
                nearObjects_ = answer.list.size();
                for (const auto& object : answer.list) {
                    const std::uint64_t key = std::strtoull(object.name.c_str(), nullptr, 16);
                    std::string name = object.name;
                    for (const ObjectModel& known : kObjectModels) {
                        if (ModelKey(known.model) == key) name = lang::Tr(known.label);
                    }
                    labels.push_back(name + " - " + std::to_string(object.kind / 10) + " m");
                }
                if (labels.empty()) labels.push_back(lang::Tr("None"));
                changedChoices_.push_back({"Objects/Objects near you", std::move(labels)});
                break;
            }
            case Op::SceneRead: KeepScene(answer.scene); break;
            case Op::Names:
                if (answer.ok) names_ = std::move(answer.list);
                break;
            default: break;
        }
        answer = {};
    }
}

// The level each one has now marked in its row (what TrainingRead told).
void Gta6Game::ShowTraining(const std::vector<std::uint32_t>& levels) {
    for (std::size_t i = 0; i < std::size(kTraining) && i < levels.size(); ++i) {
        Labels labels = Numbers(static_cast<std::size_t>(kTraining[i].levels));
        if (levels[i] < labels.size()) labels[levels[i]] += " [" + lang::Tr("now") + "]";
        changedChoices_.push_back({kTraining[i].key, std::move(labels)});
    }
}

// ---------- The search: the game's own lists ----------

void Gta6Game::PrepareSearch() {
    if (names_.empty() && inPlay_ && actions_.CanExtra(Op::Names)) actions_.Extra(Op::Names);
}

std::vector<IGame::Found> Gta6Game::FindInLists(const std::function<bool(const std::string&)>& matches, std::size_t most) {
    TakeAnswers();
    std::vector<Found> found;
    const auto add = [&](const char* what, const std::string& name, const char* help, int kind, std::uint64_t id) {
        found.push_back({lang::Tr(what) + ": " + name, help, kind, id});
        return found.size() < most;
    };
    if (landmarkCount_ > 0 && actions_.CanTeleport()) {
        for (std::size_t i = 0; i < spots_.size(); ++i) {
            if (matches(spots_[i].place.label) && !add("Place", spots_[i].place.label, "Select takes you there", kFoundPlace, i)) return found;
        }
    }
    for (const auto& thing : names_) {
        if (thing.name.empty() || !matches(thing.name)) continue;
        const bool clothes = thing.kind >= A::kNamedClothes, item = !clothes && thing.kind >= A::kNamedItem;
        if (clothes ? !actions_.CanWardrobe() : item ? !actions_.CanItems() : !actions_.CanExtra(Op::WeaponGive)) continue;
        if (!add(clothes ? "Clothes" : item ? "Item" : "Weapon", thing.name,
                 clothes ? "Select puts it on, if it has a version for your body" : "Select gives you one",
                 clothes ? kFoundClothes : item ? kFoundItem : kFoundWeapon, thing.item)) {
            break;
        }
    }
    return found;
}

std::string Gta6Game::UseFound(const Found& found) {
    const auto item = static_cast<std::uint32_t>(found.id);
    switch (found.kind) {
        case kFoundPlace:
            if (found.id >= spots_.size()) return {};
            return TeleportTo(spots_[static_cast<std::size_t>(found.id)].place.position) ? "Teleported" : "Couldn't teleport";
        case kFoundClothes: actions_.WardrobeWear(item); return "Wardrobe: loading the piece";
        case kFoundItem: actions_.Extra(Op::ItemGive, item); return {};
        case kFoundWeapon: actions_.Extra(Op::WeaponGive, item); return {};
        default: return {};
    }
}

bool Gta6Game::UseExtra(const std::string& key, int value, std::string& notice) {
    if (UseFun(key, value, notice)) return true;
    const auto at = [&](std::size_t count) { return static_cast<std::size_t>(std::clamp<int>(value, 0, static_cast<int>(count) - 1)); };
    const auto typedModel = [&](const char* title, std::uint64_t& model) {
        std::string name;
        if (!RequestText(title, name)) return false;
        name = Trimmed(name);
        model = name.empty() ? 0 : TypedModel(name);
        return model != 0;
    };
    const auto pickedPlace = [&](const char* choice, std::size_t count) {
        return static_cast<std::size_t>(std::clamp<int>(Pick(choice), 0, static_cast<int>(count) - 1));
    };
    std::uint64_t model = 0;
    if (key == "Sandbox/Shockwave") {
        actions_.Extra(Op::Shockwave);
    } else if (key == "Sandbox/Ground slam") {
        actions_.Extra(Op::GroundSlam);
    } else if (key == "Sandbox/Ejector seat") {
        actions_.Extra(Op::EjectorSeat);
    } else if (key == "One person/Pick aimed person") {
        actions_.Extra(Op::PickPerson);
    } else if (key == "One person/What to do") {
        actions_.Extra(Op::PersonDo, at(std::size(kPersonActs)));
    } else if (key == "Objects/Pick aimed object") {
        actions_.Extra(Op::PickObject);
    } else if (key == "Objects/What to do with it") {
        actions_.Extra(Op::ObjectDo, at(std::size(kObjectActs)));
    } else if (key == "Objects/Spawn an object") {
        actions_.SpawnObject(ModelKey(kObjectModels[at(std::size(kObjectModels))].model));
    } else if (key == "Objects/Objects near you" && nearObjects_ != 0) {
        actions_.Extra(Op::ObjectPickNear, at(nearObjects_));
    } else if (key == "Objects/Objects near you" || key == "Objects/List the objects again") {
        actions_.Extra(Op::ObjectsNear);
        notice = "Listing them, try again in a moment";
    } else if (key == "Objects/Spawn object by name") {
        if (typedModel("Object model name", model)) actions_.SpawnObject(model);
    } else if (key.rfind("Animations/", 0) == 0) {
        if (key == "Animations/Who does it") return true;
        const auto who = static_cast<std::uint32_t>(std::clamp(Pick("Animations/Who does it"), 0, 2));
        std::uint32_t play = 0;
        if (key == "Animations/Stop the animation") {
            actions_.Extra(Op::Animation, 0, who);
            return true;
        }
        if (key == "Animations/Random animation") {
            static std::mt19937 random(static_cast<unsigned>(GetTickCount64()));
            std::size_t pick = random() % (std::size(kSitting) + std::size(kStanding) + std::size(kLeaning) + std::size(kKneeling));
            for (const AnimationList& list : kAnimationLists) {
                if (pick < list.count) {
                    play = Joaat(list.list[pick].scenario);
                    notice = list.list[pick].label;
                    break;
                }
                pick -= list.count;
            }
        } else if (key == "Animations/The last one again") {
            play = lastAnimation_;
            if (play == 0) notice = "No animation started yet";
        } else if (key == "Animations/Animation by name") {
            std::string name;
            if (!RequestText("Animation name", name)) return true;
            name = Trimmed(name);
            if (!name.empty()) play = Joaat(name);
        }
        for (const AnimationList& list : kAnimationLists) {
            if (key == list.key) play = Joaat(list.list[at(list.count)].scenario);
        }
        if (play == 0) return true;
        lastAnimation_ = play;
        actions_.Extra(Op::Animation, play, who);
    } else if (key == "Training/Read the levels") {
        actions_.Extra(Op::TrainingRead);
        notice = "Reading the levels...";
    } else if (key.rfind("Training/", 0) == 0) {
        for (const TrainingOption& t : kTraining) {
            if (key == t.key) actions_.Extra(Op::TrainingSet, t.word | static_cast<std::uint32_t>(at(static_cast<std::size_t>(t.levels))));
        }
    } else if (key == "Wardrobe/Who to dress") {
        actions_.SetDressOther(value == 1);
        // The lists are of whoever it dresses.
        wardrobePieces_.clear();
        wardrobeWorn_.clear();
        changedChoices_.push_back({"Wardrobe/Pieces", {lang::Tr("Select to list them")}});
        changedChoices_.push_back({"Wardrobe/Wearing now", {lang::Tr("Select to read them")}});
    } else if (key == "Wardrobe/Wear the saved outfit") {
        const std::size_t place = pickedPlace("Wardrobe/Outfit place", kOutfitPlaces);
        if (place >= looks_.size() || looks_[place].Empty()) {
            notice = "That place is empty";
        } else {
            actions_.WearLook(looks_[place].parts);
            notice = "Wardrobe: putting the outfit on";
        }
    } else if (key == "Wardrobe/Save this outfit") {
        savingLook_ = static_cast<int>(pickedPlace("Wardrobe/Outfit place", kOutfitPlaces));
        actions_.Extra(Op::LookRead);
    } else if (key == "Wardrobe/Clear this outfit") {
        const std::size_t place = pickedPlace("Wardrobe/Outfit place", kOutfitPlaces);
        if (place < looks_.size() && !looks_[place].Empty()) {
            looks_[place] = {};
            SetPlaceName("outfit", place, {});
            ForgetPicture("outfit-" + std::to_string(place + 1));
            WriteSaved("my-outfits.txt", looks_);
            ShowSaved();
            notice = "Place cleared";
        }
    } else if (key == "Wardrobe/Wear their look") {
        actions_.Extra(Op::LookCopy);
    } else if (key == "Body and clothes/Swap character") {
        actions_.Extra(Op::Swap);
    } else if (key == "Camera and HUD/Go where the camera is") {
        actions_.Extra(Op::CameraGo, 1);
    } else if (key == "Camera and HUD/Camera to the saved place") {
        const std::size_t place = pickedPlace("Camera and HUD/Camera place", kCameraPlaces);
        float spot[3] = {};
        if (place >= cameras_.size() || cameras_[place].parts.size() != 3) {
            notice = "That place is empty";
        } else {
            std::memcpy(spot, cameras_[place].parts.data(), sizeof(spot));
            // camera-places.txt can be edited by hand: only a place in the world.
            if (std::all_of(std::begin(spot), std::end(spot), [](float v) { return std::isfinite(v) && std::fabs(v) < 20000.0f; })) {
                actions_.CameraTo(spot);
            }
        }
    } else if (key == "Camera and HUD/Save the camera's place") {
        savingCamera_ = static_cast<int>(pickedPlace("Camera and HUD/Camera place", kCameraPlaces));
        actions_.Extra(Op::CameraRead);
    } else if (key == "Items/Kind of item") {
        itemKind_ = static_cast<int>(at(static_cast<std::size_t>(A::kItemKindCount)));
        items_.clear();
        actions_.Extra(Op::ItemList, static_cast<std::uint64_t>(itemKind_));
        changedChoices_.push_back({"Items/Item", {lang::Tr("Listing...")}});
    } else if (key == "Items/Item") {
        if (items_.empty()) {
            actions_.Extra(Op::ItemList, static_cast<std::uint64_t>(itemKind_));
            notice = "Listing them, try again in a moment";
        } else {
            actions_.Extra(Op::ItemGive, items_[at(items_.size())]);
        }
    } else if (key == "Parts/Part type") {
        if (!InVehicle()) {
            notice = "Get in a vehicle first";
        } else if (partTypes_.empty() || partsCar_ != actions_.PlayerVehicle()) {
            partsCar_ = actions_.PlayerVehicle();
            actions_.Extra(Op::PartsRead);
            notice = "Reading the vehicle's parts...";
        } else {
            ShowParts(value);
        }
    } else if (key == "Parts/Part" || key == "Parts/Take the part off") {
        const auto type = static_cast<std::size_t>(std::max(0, Pick("Parts/Part type")));
        if (!InVehicle()) {
            notice = "Get in a vehicle first";
        } else if (partsCar_ != actions_.PlayerVehicle() || type >= partTypes_.size() || partsShown_.empty()) {
            partsCar_ = actions_.PlayerVehicle();
            actions_.Extra(Op::PartsRead);
            notice = "Reading the vehicle's parts...";
        } else {
            const auto slot = static_cast<std::size_t>(partTypes_[type]);
            const bool fit = key == "Parts/Part";
            const std::uint32_t part = fit ? partsShown_[at(partsShown_.size())] : 0;
            if (fit) {
                actions_.Extra(Op::PartFit, part, partSlots_[slot]);
            } else {
                actions_.Extra(Op::PartOff, partSlots_[slot]);
            }
            partFitted_[slot] = part;
            ShowParts(static_cast<int>(type));
        }
    } else if (key == "Saved vehicles/Spawn the saved vehicle") {
        const std::size_t place = pickedPlace("Saved vehicles/Garage place", kGarage);
        if (place >= garage_.size() || garage_[place].model == 0) {
            notice = "That place is empty";
        } else {
            actions_.BuildCar(garage_[place].model, garage_[place].parts, spawnInside_);
        }
    } else if (key == "Saved vehicles/Save this vehicle") {
        if (!InVehicle()) {
            notice = "Get in a vehicle first";
        } else {
            savingCar_ = static_cast<int>(pickedPlace("Saved vehicles/Garage place", kGarage));
            actions_.Extra(Op::CarRead);
        }
    } else if (key == "Saved vehicles/Clear this place") {
        const std::size_t place = pickedPlace("Saved vehicles/Garage place", kGarage);
        if (place < garage_.size() && !garage_[place].Empty()) {
            garage_[place] = {};
            SetPlaceName("vehicle", place, {});
            ForgetPicture("garage-" + std::to_string(place + 1));
            WriteSaved("saved-vehicles.txt", garage_);
            ShowSaved();
            notice = "Place cleared";
        }
    } else if (key == "Weapons/Give loadout") {
        const std::size_t place = pickedPlace("Weapons/Loadout place", kLoadouts);
        if (place >= loadouts_.size() || loadouts_[place].Empty()) {
            notice = "That place is empty";
        } else {
            actions_.GiveLoadout(loadouts_[place].parts, loadoutParts_[place].parts);
        }
    } else if (key == "Weapons/Save loadout") {
        savingLoadout_ = static_cast<int>(pickedPlace("Weapons/Loadout place", kLoadouts));
        actions_.Extra(Op::LoadoutRead);
    } else if (key == "Weapons/Weapon by name") {
        if (weapons_.empty()) {
            actions_.Extra(Op::WeaponList);
            notice = "Listing them, try again in a moment";
        } else {
            actions_.Extra(Op::WeaponGive, weapons_[at(weapons_.size())]);
        }
    } else if (key == "Places/Places of") {
        ListPlaces(value);
    } else if (key == "Places/Place") {
        if (spotsShown_.empty()) {
            ListPlaces(Pick("Places/Places of"));
        } else {
            const Place& place = spots_[spotsShown_[at(spotsShown_.size())]].place;
            notice = TeleportTo(place.position) ? "Teleported" : "Couldn't teleport";
        }
    } else if (key == "Body and clothes/Play as") {
        actions_.PlayAsModel(PersonModel(value));
        notice = "Play as: making them...";
    } else if (key == "Body and clothes/Play as by name") {
        if (typedModel("Person model name", model)) actions_.PlayAsModel(model);
    } else if (key == "Body and clothes/Back to your character") {
        actions_.Extra(Op::BackToYou);
    } else if (key == "NPCs/Spawn person by name") {
        if (typedModel("Person model name", model)) actions_.SpawnModel(model);
    } else {
        // Picks only, read where they're used (KeepMore, SetExtra and above).
        static const std::set<std::string> kPicks{
            "Camera and HUD/Free camera speed", "Saved vehicles/Garage place", "Weapons/Loadout place", "Wardrobe/Outfit place",
            "Camera and HUD/Camera place",      "Vehicles/Brake power",        "Spawner/Most spawned vehicles",
            "Weapons/Aim assist: where",        "Weapons/Aim assist: circle",  "Weapons/Bullet spread",
            "Weapons/Crosshair bloom",          "Weapons/Bloom per shot",      "Weapons/Crosshair recovery",
        };
        return kPicks.count(key) != 0;
    }
    return true;
}

// The picks above that the game's thread keeps, told every frame in play.
void Gta6Game::KeepMore() {
    const auto picked = [&](const char* key, std::size_t count) {
        return static_cast<std::size_t>(std::clamp(Pick(key), 0, static_cast<int>(count) - 1));
    };
    const float brakes = kBrakeTimes[picked("Vehicles/Brake power", std::size(kBrakeTimes))];
    actions_.SetBrakes(brakes, brakes != 0.0f && InVehicle() && BrakeHeld());
    actions_.SetSpawnLimit(kSpawnLimits[picked("Spawner/Most spawned vehicles", std::size(kSpawnLimits))]);
    actions_.SetAccuracy(kPercents[picked("Weapons/Bullet spread", std::size(kPercents))],
                         kPercents[picked("Weapons/Crosshair bloom", std::size(kPercents))],
                         kPercents[picked("Weapons/Bloom per shot", std::size(kPercents))],
                         kRecovers[picked("Weapons/Crosshair recovery", std::size(kRecovers))]);
}

// An arrow around the crosshair to each person fighting you who is off the
// screen, the nearest twelve. Apart from the ESP: with it off, nothing runs.
void Gta6Game::DrawEspArrows() {
    if (!Asked("ESP/Arrows to hostiles")) return;
    static constexpr float kRanges[] = {50.0f, 100.0f, 200.0f, 400.0f};
    const float aspect = std::max(0.5f, overlay_.AspectRatio());
    if (!Asked("ESP/People")) {
        actions_.Watch(kRanges[std::clamp(Pick("ESP/Range"), 0, 3)], true, Asked("ESP/Vehicles"));
        actions_.TakeSeen(seen_, aspect);
    }
    direct::Camera camera;
    if (!actions_.ReadView(camera)) return;
    std::vector<const GameActions::Seen*> away;
    for (const auto& s : seen_) {
        const bool inside = s.onScreen && s.head[0] > 0.0f && s.head[0] < 1.0f && s.foot[1] > 0.0f && s.head[1] < 1.0f;
        if (!s.vehicle && s.hostile && !s.dead && !inside) away.push_back(&s);
    }
    constexpr std::ptrdiff_t kMost = 12;
    if (static_cast<std::ptrdiff_t>(away.size()) > kMost) {
        std::partial_sort(away.begin(), away.begin() + kMost, away.end(),
                          [](const auto* a, const auto* b) { return a->distance < b->distance; });
        away.resize(static_cast<std::size_t>(kMost));
    }
    constexpr brand::Rgba kColor{0xFF, 0x4A, 0x4A, 240};
    for (const auto* s : away) {
        float right = 0.0f, ahead = 0.0f;
        for (int i = 0; i < 3; ++i) {
            right += (s->world[i] - camera.at[i]) * camera.right[i];
            ahead += (s->world[i] - camera.at[i]) * camera.forward[i];
        }
        // Up is ahead and down is behind, as on a map that turns with you.
        const float angle = std::atan2(right, ahead), sn = std::sin(angle), cs = std::cos(angle);
        const auto point = [&](float along, float across) {
            return std::pair<float, float>{0.5f + (sn * along + cs * across) / aspect, 0.5f - (cs * along - sn * across)};
        };
        const auto tip = point(0.215f, 0.0f), one = point(0.185f, -0.016f), two = point(0.185f, 0.016f);
        overlay_.Line(tip.first, tip.second, one.first, one.second, 2.5f, kColor);
        overlay_.Line(tip.first, tip.second, two.first, two.second, 2.5f, kColor);
        overlay_.Line(one.first, one.second, two.first, two.second, 2.5f, kColor);
    }
}

}  // namespace vicex::gta6
