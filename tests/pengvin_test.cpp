// ViceX for PengVIn (src/pengvin) against a stand-in for PengVIn.
//
//   pengvin_test
//
// The stand-in has PengVIn's mod interface (third_party/pengvin/pengvin_mod.h)
// and a very small game behind its natives: a player, a vehicle, a clock. It
// checks ViceX's side only: that the menu opens and draws, that an option
// calls the right commands from the right thread and undoes them, that keys
// go where they should, the text box, the files, and what the menu costs.
// It doesn't show that anything works in PengVIn or in the game.
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "core/Lang.h"
#include "core/LangData.h"
#include "gta6/DataFiles.h"
#include "gta6/GameNames.h"
#include "gta6/NativeHashes.h"
#include "pengvin/Game.h"
#include "pengvin/Fonts.h"
#include "pengvin/Input.h"
#include "pengvin/Letters.h"
#include "pengvin/Script.h"
#include "pengvin_mod.h"

extern "C" bool pengvin_mod_entry(const pengvin_host_api_t* host, pengvin_mod_callbacks_t* callbacks);

namespace {

namespace native = vicex::gta6::native;
namespace nat = vicex::gta6::nat;
using namespace vicex;
using pengvin::AsFloat;
using pengvin::Bits;

int g_failures = 0;
void Check(bool ok, const std::string& what) {
    std::printf("%s  %s\n", ok ? "ok  " : "FAIL", what.c_str());
    if (!ok) ++g_failures;
}

double g_now = 1000.0;
double TestClock() { return g_now; }

struct Call {
    std::uint64_t hash;
    std::vector<std::uint64_t> args;
};

// A canvas of PengVIn's.
struct Sheet {
    std::uint32_t width = 0, height = 0;
    std::vector<std::uint8_t> rgba;
};

constexpr int kWide = 1920, kHigh = 1080;

// The game behind the stand-in.
struct World {
    bool inTick = false, missing = false;
    int wrongThread = 0, invokes = 0;
    std::vector<Call> calls;
    std::set<std::uint64_t> absent;
    bool inCar = false, inAir = false, jumping = false, waypoint = true, focused = true, handlesSpawn = true;
    std::uint64_t carModel = 0x1111, stars = 0;
    float x = 100.0f, y = 200.0f, z = 30.0f, speed = 0.0f;
    int health = 150, hour = 7, minute = 45;
    std::vector<std::string> log, emitted, texts;
    std::set<std::string> images;
    int boxes = 0, canvases = 0, canvasDraws = 0, measures = 0, meshes = 0, uploads = 0;
    bool paint = false;  // draws boxes and letters on `picture`, as PengVIn would
    std::vector<float> picture;
    std::map<std::uint32_t, Sheet> sheets;
    std::vector<std::uint32_t> typed;
    float look = 0.0f;  // the camera's heading
    bool wantText = false;
    pengvin_event_fn answer = nullptr;
    std::uintptr_t answerUser = 0;
} w;

int g_badUploads = 0, g_badMeshes = 0;

constexpr std::uint64_t kMe[2] = {0xAAAA, 0x10}, kCar[2] = {0xCCCC, 0x20}, kNew[2] = {0xDDDD, 0x30};
bool g_spawned = false;

std::string Text(pengvin_utf8_t t) { return {reinterpret_cast<const char*>(t.data), t.len}; }

void Blend(int x, int y, float r, float g, float b, float a) {
    if (x < 0 || y < 0 || x >= kWide || y >= kHigh) return;
    float* const p = &w.picture[static_cast<std::size_t>(y * kWide + x) * 3];
    p[0] += (r - p[0]) * a;
    p[1] += (g - p[1]) * a;
    p[2] += (b - p[2]) * a;
}

bool Invoke(std::uint64_t hash, const std::uint64_t* args, std::size_t count, std::uint64_t* out, std::size_t cap) {
    if (!w.inTick) ++w.wrongThread;
    ++w.invokes;
    w.calls.push_back({hash, {args, args + count}});
    if (cap < 3) return false;
    const auto put = [&](std::uint64_t a, std::uint64_t b = 0, std::uint64_t c = 0) {
        out[0] = a;
        out[1] = b;
        out[2] = c;
        return true;
    };
    if (hash == native::kPlayerPedId) return put(kMe[0], kMe[1]);
    if (hash == native::kIsPedInAnyVehicle) return put(w.inCar);
    if (hash == native::kGetVehiclePedIsUsing || hash == native::kGetPlayersLastVehicle) return put(kCar[0], kCar[1]);
    if (hash == native::kGetEntityCoords) return put(Bits(w.x, w.y), Bits(w.z));
    if (hash == native::kGetEntityForwardVector) return put(Bits(0.0f, 1.0f), Bits(0.0f));
    if (hash == native::kGetGameplayCamRot) return put(Bits(0.0f, 0.0f), Bits(w.look));
    if (hash == native::kGetEntitySpeed) return put(Bits(w.speed));
    if (hash == native::kGetEntityHealth) return put(static_cast<std::uint64_t>(w.health));
    if (hash == native::kGetEntityMaxHealth) return put(200);
    if (hash == native::kIsPedJumping) return put(w.jumping);
    if (hash == native::kIsEntityInAir) return put(w.inAir);
    if (hash == native::kIsGameplayCamRendering) return put(1);
    if (hash == native::kIsWaypointActive) return put(w.waypoint);
    if (hash == native::kGetWaypointCoords) return put(Bits(500.0f, 600.0f), Bits(0.0f));
    if (hash == native::kGetEntityModel) return put(args[0] == kNew[0] ? w.carModel : 0x1);
    if (hash == native::kGetClosestVehicle) return g_spawned ? put(kNew[0], kNew[1]) : put(kCar[0], kCar[1]);
    if (hash == native::kGetPlayerIndex) return put(3);
    if (hash == 0x3D4E6E6637D30DF7) return put(static_cast<std::uint64_t>(w.hour));
    if (hash == 0x47DC2440B1E9DDCE) return put(static_cast<std::uint64_t>(w.minute));
    if (hash == 0xF6740262543ACD06) return put(w.stars);
    if (hash == native::kGetGroundZAndNormal) {
        *reinterpret_cast<float*>(args[2]) = 12.0f;
        return put(1);
    }
    if (hash == native::kSetEntityCoords && args[0] == kMe[0]) {
        w.x = AsFloat(args[2]);
        w.y = AsFloat(args[2], 1);
        w.z = AsFloat(args[3]);
    }
    return put(0);
}

struct Host {
    pengvin_host_api_t api{};
    pengvin_mod_callbacks_t mod{};
    pengvin_overlay_t surface{};
    std::string modDir, dataDir;
    std::uint32_t frame = 0;

    Host(const std::filesystem::path& mods, const std::filesystem::path& data) : modDir(mods.u8string()), dataDir(data.u8string()) {
        const auto utf8 = [](const std::string& s) { return pengvin_utf8_t{reinterpret_cast<const std::uint8_t*>(s.data()), s.size()}; };
        api.abi_version = PENGVIN_MOD_ABI_VERSION;
        api.size = sizeof(api);
        api.mod_dir = utf8(modDir);
        api.data_dir = utf8(dataDir);
        api.log = [](std::uintptr_t, pengvin_log_level_t, pengvin_utf8_t m) { w.log.push_back(Text(m)); };
        api.natives.exists = [](std::uint64_t h) { return !w.missing && w.absent.count(h) == 0; };
        api.natives.invoke = Invoke;
        api.input.window_focused = [] { return w.focused; };
        api.input_ext.set_want_text = [](std::uintptr_t, bool on) { w.wantText = on; };
        api.input_ext.drain_typed = [](std::uintptr_t, std::uint32_t* out, std::size_t cap) {
            const std::size_t n = std::min(cap, w.typed.size());
            std::copy_n(w.typed.begin(), n, out);
            w.typed.erase(w.typed.begin(), w.typed.begin() + static_cast<std::ptrdiff_t>(n));
            return n;
        };
        api.events.subscribe = [](std::uintptr_t, pengvin_utf8_t name, pengvin_event_fn fn, std::uintptr_t user) -> std::uint64_t {
            if (Text(name) == "pengvin:spawn_vehicle_result") {
                w.answer = fn;
                w.answerUser = user;
            }
            return 1;
        };
        api.events.emit = [](std::uintptr_t, pengvin_utf8_t name, pengvin_utf8_t payload, std::uint32_t) {
            w.emitted.push_back(Text(name) + " " + Text(payload));
            return w.handlesSpawn;
        };
        mod.size = sizeof(mod);
        surface.size = sizeof(surface);
        surface.width = 1920.0f;
        surface.height = 1080.0f;
        surface.rect = [](std::uintptr_t, float x, float y, float width, float height, float r, float g, float b, float a, float) {
            ++w.boxes;
            for (int py = 0; w.paint && py < static_cast<int>(height); ++py) {
                for (int px = 0; px < static_cast<int>(width); ++px) Blend(static_cast<int>(x) + px, static_cast<int>(y) + py, r, g, b, a);
            }
        };
        surface.line = [](std::uintptr_t, float, float, float, float, float, float, float, float, float) { ++w.boxes; };
        surface.circle = [](std::uintptr_t, float, float, float, float, float, float, float, float) { ++w.boxes; };
        surface.text = [](std::uintptr_t, float, float, pengvin_utf8_t t, float, float, float, float, float, std::int32_t) { w.texts.push_back(Text(t)); };
        surface.measure = [](std::uintptr_t, pengvin_utf8_t t, float scale, float* ow, float* oh) {
            ++w.measures;
            *ow = static_cast<float>(t.len) * scale * 9.0f;
            *oh = scale * 20.0f;
        };
        surface.image = [](std::uintptr_t, pengvin_utf8_t p, float, float, float, float, float, float, float, float) -> std::int32_t {
            w.images.insert(Text(p));
            return 1;
        };
        surface.canvas_create = [](std::uintptr_t, std::uint32_t width, std::uint32_t height) -> std::uint32_t {
            const auto id = static_cast<std::uint32_t>(++w.canvases);
            w.sheets[id] = {width, height, std::vector<std::uint8_t>(static_cast<std::size_t>(width) * height * 4)};
            return id;
        };
        surface.canvas_update_rect = [](std::uintptr_t, std::uint32_t id, std::uint32_t x, std::uint32_t y, std::uint32_t width, std::uint32_t height,
                                        const std::uint8_t* rgba, std::size_t size, std::uint32_t stride) -> std::int32_t {
            ++w.uploads;
            Sheet& sheet = w.sheets[id];
            if (x + width > sheet.width || y + height > sheet.height || size < static_cast<std::size_t>(stride) * height || stride < width * 4) {
                ++g_badUploads;
                return 0;
            }
            for (std::uint32_t row = 0; row < height; ++row) {
                std::copy_n(rgba + static_cast<std::size_t>(row) * stride, width * 4, &sheet.rgba[(static_cast<std::size_t>(y + row) * sheet.width + x) * 4]);
            }
            return 1;
        };
        // Upright rectangles only, a texel to a pixel, which is all ViceX draws.
        surface.draw_mesh = [](std::uintptr_t, std::uint32_t id, const pengvin_mesh_vertex_t* v, std::size_t corners, const std::uint32_t* order, std::size_t count) {
            ++w.meshes;
            const auto found = w.sheets.find(id);
            if (found == w.sheets.end() || corners % 4 != 0 || count != corners / 4 * 6 || corners > 65536) {
                ++g_badMeshes;
                return;
            }
            const Sheet& sheet = found->second;
            for (std::size_t i = 0; i < count; ++i) if (order[i] >= corners) ++g_badMeshes;
            for (std::size_t q = 0; q < corners; q += 4) {
                const auto &from = v[q], &to = v[q + 2];
                const float wide = to.x - from.x, u = from.u * static_cast<float>(sheet.width), t = from.v * static_cast<float>(sheet.height);
                if (std::fabs((to.u - from.u) * static_cast<float>(sheet.width) - wide) > 0.01f || from.x != std::floor(from.x) || from.y != std::floor(from.y)) ++g_badMeshes;
                for (int y = 0; w.paint && y < static_cast<int>(to.y - from.y); ++y) {
                    for (int x = 0; x < static_cast<int>(wide); ++x) {
                        const auto at = (static_cast<std::size_t>(std::lround(t)) + static_cast<std::size_t>(y)) * sheet.width + static_cast<std::size_t>(std::lround(u)) + static_cast<std::size_t>(x);
                        Blend(static_cast<int>(from.x) + x, static_cast<int>(from.y) + y, from.r, from.g, from.b, from.a * sheet.rgba[at * 4 + 3] / 255.0f);
                    }
                }
            }
        };
        surface.canvas_update = [](std::uintptr_t, std::uint32_t, const std::uint8_t*, std::size_t, std::uint32_t) -> std::int32_t { return 1; };
        surface.canvas_draw = [](std::uintptr_t, std::uint32_t, float, float, float, float, float, float, float, float) -> std::int32_t { ++w.canvasDraws; return 1; };
    }

    void Clear() {
        w.calls.clear();
        w.texts.clear();
        w.boxes = 0;
        w.canvasDraws = 0;
        w.measures = 0;
    }
    // One frame of the game: its script thread, then its HUD.
    void Frame(bool ready = true) {
        g_now += 1000.0 / 60.0;
        w.inTick = true;
        mod.tick(mod.user, ++frame, 1.0 / 60.0, ready);
        w.inTick = false;
        w.texts.clear();
        mod.overlay(mod.user, &surface);
    }
    void Frames(int n, bool ready = true) {
        for (int i = 0; i < n; ++i) Frame(ready);
    }
    bool Press(std::uint8_t vk) {
        const bool mine = mod.on_key(mod.user, vk, true, 0, 0);
        Frames(2);
        const bool release = mod.on_key(mod.user, vk, false, 0, 0);
        Frames(4);
        Check(mine == release, "key " + std::to_string(vk) + ": press and release go to the same place");
        return mine;
    }
    static bool Drawn(const std::string& part) {
        return std::any_of(w.texts.begin(), w.texts.end(), [&](const std::string& t) { return t.find(part) != std::string::npos; });
    }
    static int Called(std::uint64_t hash) {
        return static_cast<int>(std::count_if(w.calls.begin(), w.calls.end(), [&](const Call& c) { return c.hash == hash; }));
    }
    static const Call* Last(std::uint64_t hash) {
        for (auto it = w.calls.rbegin(); it != w.calls.rend(); ++it) {
            if (it->hash == hash) return &*it;
        }
        return nullptr;
    }
};

// ---------- Each option by itself, without the menu ----------

struct Bench {
    Host host;
    pengvin::Script script{host.api};
    pengvin::Input input;
    pengvin::Game game;
    Bench(const std::filesystem::path& mods, const std::filesystem::path& data) : host(mods, data), game(script, input, mods, data) {
        Ticks(130);
        game.Refresh();
    }
    void Ticks(int n, const std::function<void()>& each = {}) {
        for (int i = 0; i < n; ++i) {
            g_now += 1000.0 / 60.0;
            if (each) each();
            w.inTick = true;
            script.Tick(true);
            w.inTick = false;
        }
        game.Refresh();
    }
};

void TestOptions(const std::filesystem::path& mods, const std::filesystem::path& data) {
    w = {};
    w.missing = true;
    Bench b(mods, data);
    Check(!b.script.Checked() && w.invokes == 0, "no command runs before the game has its commands");
    w.missing = false;
    b.Ticks(130);
    Check(b.script.Checked() && b.game.InPlay(), "commands found, and in play");
    Check(b.game.PlayerPosition(*std::make_unique<Vec3>()), "position known");
    Check(b.game.Now().hour == 7, "the clock is read");

    // Kept up while asked for, undone after.
    w.calls.clear();
    b.Ticks(120, [&] { b.game.SetPlayerInvincible(true); });
    const int kept = Host::Called(native::kSetEntityInvincible);
    Check(kept >= 3 && kept <= 6, "God mode is set every half second, not each frame (" + std::to_string(kept) + " in 2 s)");
    Check(Host::Last(native::kSetEntityInvincible)->args == std::vector<std::uint64_t>{kMe[0], kMe[1], 1}, "God mode: you, and on");
    b.game.SetPlayerInvincible(false);
    b.Ticks(1);
    Check(Host::Last(native::kSetEntityInvincible)->args[2] == 0, "God mode off is undone at once");
    w.calls.clear();
    b.Ticks(120);
    Check(Host::Called(native::kSetEntityInvincible) == 0, "nothing is set while it's off");
    b.Ticks(5, [&] { b.game.SetTimeScale(0.5f); });
    b.Ticks(60);
    Check(Host::Last(nat::kSetTimeScale) && AsFloat(Host::Last(nat::kSetTimeScale)->args[0]) == 1.0f, "an option no longer asked for goes back by itself");

    // A choice, and a load in between.
    b.game.UseGameOption("World/Traffic density", 2);
    w.calls.clear();
    b.Ticks(3, [&] { b.game.DrawExtras(); });
    Check(Host::Called(nat::kVehicleDensityThisFrame) == 3 && AsFloat(Host::Last(nat::kVehicleDensityThisFrame)->args[0]) == 0.25f, "Traffic density each frame");
    b.game.UseGameOption("World/Traffic density", 0);
    b.Ticks(1, [&] { b.game.DrawExtras(); });
    w.calls.clear();
    b.Ticks(5, [&] { b.game.DrawExtras(); });
    Check(Host::Called(nat::kVehicleDensityThisFrame) == 0, "Traffic density back to the game's own");

    // Proofs share one command.
    b.Ticks(3, [&] { b.game.SetGameOption("Player/Bulletproof", true); b.game.SetGameOption("Player/Fireproof", true); });
    const Call* proofs = Host::Last(nat::kSetEntityProofs);
    Check(proofs != nullptr && proofs->args[2] != 0 && (proofs->args[2] & (proofs->args[2] - 1)) != 0, "two proofs together: two bits");
    b.Ticks(60);
    Check(Host::Last(nat::kSetEntityProofs)->args[2] == 0, "proofs taken off");

    // Never wanted only acts when there are stars.
    w.calls.clear();
    b.Ticks(90, [&] { b.game.ClearWantedLevel(); });
    Check(Host::Called(native::kClearPlayerWantedLevel) == 0, "Never wanted: nothing without stars");
    w.stars = 3;
    b.Ticks(40, [&] { b.game.ClearWantedLevel(); });
    Check(Host::Called(native::kClearPlayerWantedLevel) > 0 && b.game.WantedLevel() == 3, "Never wanted: clears stars");
    w.stars = 0;

    // Teleports.
    const float wasX = w.x;
    Check(b.game.TeleportToWaypoint(), "a waypoint is set");
    b.Ticks(120);
    Check(w.x == 500.0f && w.y == 600.0f && std::fabs(w.z - 13.0f) < 0.01f, "Teleport to waypoint lands on the ground");
    Check(Host::Last(native::kFreezeEntityPosition)->args[2] == 0, "and lets go of you");
    b.Ticks(200);
    Check(Host::Last(native::kSetEntityInvincible)->args[2] == 0, "and you can be hurt again");
    b.game.UseGameOption("Teleport/Undo last teleport", 0);
    b.Ticks(20);
    Check(w.x == wasX, "Undo last teleport");
    w.waypoint = false;
    b.Ticks(40);
    Check(!b.game.TeleportToWaypoint(), "no waypoint: said so");
    Check(!b.game.TeleportTo({NAN, 0, 0}), "a broken place is refused");

    b.Ticks(700);  // the last teleport is over

    // Super jump: once a jump, not while in the air.
    w.calls.clear();
    w.jumping = true;
    // The game as measured (JumpFlight.h): what rises you is the last push,
    // less the pull for the time in the air.
    const float ground = w.z;
    float top = ground, flown = 0.0f;
    bool limp = true, up = false;
    for (int i = 0; i < 400; ++i) {
        const std::size_t before = w.calls.size();
        b.Ticks(1, [&] { b.game.SuperJumpThisFrame(); });
        float push = 0.0f;
        for (std::size_t c = before; c < w.calls.size(); ++c) {
            if (w.calls[c].hash == 0xCCC0F63B0EA170A2) push = AsFloat(w.calls[c].args[4]);
            if (w.calls[c].hash == nat::kSetPedCanRagdoll) limp = w.calls[c].args[2] != 0;
        }
        flown += 1.0f / 60.0f;
        w.z = std::max(ground, w.z + (push - 9.81f * flown) / 60.0f);
        up = up || (w.z > ground + 1.0f && !limp);
        top = std::max(top, w.z);
        w.inAir = w.z > ground;
        if (i > 5) w.jumping = false;
    }
    Check(Host::Called(native::kSetEntityVelocity) >= 1 && std::fabs(top - ground - 11.5f) < 1.0f, "Super jump: up to the height asked, once for one jump");
    Check(up && limp && Host::Called(native::kClearPedTasksImmediately) == 1, "Super jump: landed standing, and may fall again after");
    b.Ticks(400);

    // Fly mode goes where the camera looks: the game's angles are radians.
    w.look = 1.5708f;  // a quarter turn from north: west
    b.input.Key('W', true);
    b.input.Read(true);
    const float x0 = w.x, y0 = w.y;
    b.Ticks(30, [&] { b.game.FlyThisFrame(); });
    const auto* const ghost = Host::Last(nat::kSetEntityCollision);
    Check(ghost && ghost->args.size() == 5 && ghost->args[0] == kMe[0] && ghost->args[2] == 0, "Fly mode: through people, vehicles and walls");
    b.input.Key('W', false);
    b.input.Read(true);
    Check(w.x < x0 - 1.0f && std::fabs(w.y - y0) < 0.05f, "Fly mode: forward is where the camera looks");
    w.look = 0.0f;
    b.Ticks(400);
    Check(Host::Last(nat::kSetEntityCollision)->args[2] == 1, "Fly mode off: solid again");

    // Spawning, through PengVIn's own event.
    const auto catalog = b.game.VehicleCatalog();
    Check(!catalog.empty(), "vehicles.txt read");
    const std::string model = catalog.front().models.front().id;
    w.carModel = gta6::ModelKey(model);
    Check(b.game.SpawnVehicle(model), "spawn asked");
    b.Ticks(1);
    char key[32];
    std::snprintf(key, sizeof(key), "0x%llx ", static_cast<unsigned long long>(w.carModel));
    Check(w.emitted.size() == 1 && w.emitted[0].find(std::string("pengvin:spawn_vehicle ") + key) == 0, "the event has the model's key");
    b.Ticks(30);
    Check(Host::Called(native::kSetPedIntoVehicle) == 0, "nothing until PengVIn answers");
    g_spawned = true;
    b.script.SpawnAnswer("ok");
    b.Ticks(20);
    const Call* seat = Host::Last(native::kSetPedIntoVehicle);
    Check(seat != nullptr && seat->args[2] == kNew[0] && seat->args[4] == ~0ull, "the new vehicle is found and you're put in its driver's seat");
    b.game.UseGameOption("Spawner/Delete all spawned", 0);
    b.Ticks(2);
    Check(Host::Called(nat::kDeleteEntity) == 1, "Delete all spawned");
    g_spawned = false;
    b.game.SpawnVehicle(model);
    b.Ticks(1);
    b.script.SpawnAnswer("err:no such model");
    b.Ticks(2);
    std::string notice, all;
    while (b.game.TakeNotice(notice)) all += notice + "\n";
    Check(all.find("The game couldn't make it") != std::string::npos, "a refused spawn is said");
    w.handlesSpawn = false;
    b.game.SpawnVehicle(model);
    b.Ticks(2);
    while (b.game.TakeNotice(notice)) all += notice + "\n";
    Check(all.find("doesn't make vehicles") != std::string::npos, "a PengVIn without the spawner is said");
    w.handlesSpawn = true;

    // Flip upright: turned level before it's set down (the stand-in's vehicle leans).
    w.inCar = true;
    b.Ticks(12);
    w.calls.clear();
    Check(b.game.FlipVehicle(), "Flip upright: in a vehicle");
    b.Ticks(1);
    std::vector<std::uint64_t> flip;
    for (const Call& c : w.calls) {
        if (c.hash == 0x0121BBE16337CEB2 || c.hash == native::kSetEntityHeading || c.hash == native::kSetVehicleOnGroundProperly) flip.push_back(c.hash);
    }
    Check(flip == std::vector<std::uint64_t>{0x0121BBE16337CEB2, native::kSetEntityHeading, native::kSetVehicleOnGroundProperly} &&
              Host::Last(0x0121BBE16337CEB2)->args[0] == kCar[0],
          "Flip upright: your vehicle is turned level, faced as it was and set down");
    w.inCar = false;
    b.Ticks(12);
    Check(!b.game.FlipVehicle(), "Flip upright: not on foot");

    // Riot mode is spread over many ticks.
    b.game.SetRiotMode(true);
    w.calls.clear();
    b.Ticks(1);
    Check(Host::Called(nat::kSetRelationshipBetweenGroups) <= 12, "Riot mode: a few groups a tick");
    b.game.SetRiotMode(false);

    // Frozen: exactly the time it had.
    b.game.FreezeTime(true);
    w.calls.clear();
    b.Ticks(70, [&] { b.game.DrawExtras(); });
    const Call* clock = Host::Last(0x04D21127C5AD3A60);
    Check(clock != nullptr && clock->args[0] == 7 && clock->args[1] == 45, "Freeze time keeps 7:45");
    b.game.FreezeTime(false);

    // Every option, on and off, in and out of a vehicle.
    for (const bool car : {false, true}) {
        w.inCar = car;
        w.speed = car ? 30.0f : 0.0f;
        b.Ticks(12);
        for (const GameOption& o : b.game.GameOptions()) {
            const std::string k = o.page + "/" + o.label;
            Check(b.game.Supports(k), k + " is there");
            if (o.kind == GameOption::Kind::Toggle) {
                b.Ticks(8, [&] { b.game.SetGameOption(k, true); b.game.DrawExtras(); });
                b.game.SetGameOption(k, false);
                b.Ticks(2);
            } else {
                for (int i = 0; i < std::max<int>(1, static_cast<int>(o.choices.size())); ++i) {
                    b.game.UseGameOption(k, i);
                    b.Ticks(3, [&] { b.game.DrawExtras(); });
                }
                if (o.kind == GameOption::Kind::Choice) b.game.UseGameOption(k, 0);
            }
        }
        b.game.UseGameOption("Spawner/Spawn by name", 0);  // the box it opened is answered, not left
        b.game.Type({}, {0, false, true});
        b.Ticks(120);
    }
    b.Ticks(700);
    Check(w.wrongThread == 0, "every command ran on the script thread");
    for (const Call& c : w.calls) {
        if (c.args.size() > 32) Check(false, "a command has too many arguments");
    }

    // Everything off: only what ViceX reads itself is left.
    w.calls.clear();
    w.inCar = false;
    b.Ticks(600);
    std::printf("      idle: %.1f commands a tick\n", static_cast<double>(w.calls.size()) / 600.0);
    Check(w.calls.size() < 600 * 12, "little is asked of the game with every option off");
    static const std::set<std::uint64_t> kReads{
        native::kPlayerPedId, native::kIsPedInAnyVehicle, native::kGetEntitySpeed, native::kGetEntityCoords, native::kGetEntityForwardVector,
        native::kGetEntityHealth, native::kGetEntityMaxHealth, native::kIsPedDeadOrDying, native::kIsWaypointActive,
        native::kIsGameplayCamRendering, native::kIsCinematicCamRendering, 0x3D4E6E6637D30DF7, 0x47DC2440B1E9DDCE, 0xF6740262543ACD06,
        0x95BE623A0D24F67E};
    std::set<std::uint64_t> others;
    for (const Call& c : w.calls) {
        if (kReads.count(c.hash) == 0) others.insert(c.hash);
    }
    for (std::uint64_t h : others) std::printf("      still called: 0x%016llX\n", static_cast<unsigned long long>(h));
    Check(others.empty(), "nothing is changed in the game with every option off");

    // A game build without some commands: those options say so, the rest stay.
    w = {};
    w.absent = {nat::kSetTimeScale, 0x562E51A9867EED7D};
    Bench less(mods, data);
    Check(!less.game.Supports("World/Game speed") && !less.game.Supports("Vehicles/Repair") && less.game.Supports("Player/God mode"),
          "options whose command is missing aren't offered");
    Check(less.game.WhyNot("Vehicles/Repair").find("game build") != std::string::npos, "and why is said");
    Check(!less.game.Supports("Weapons/Infinite ammo") && !less.game.Supports("Vehicles/Paint"), "what PengVIn can't do isn't offered");
}

void TestTranslations(const std::filesystem::path& mods, const std::filesystem::path& data) {
    w = {};
    Bench b(mods, data);
    std::set<std::string> known;
    for (std::size_t i = 0; i < lang::data::kRowCount; ++i) known.insert(lang::data::kRows[i].text[0]);
    std::set<std::string> missing;
    const auto want = [&](const std::string& s) {
        const bool words = std::any_of(s.begin(), s.end(), [](char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); });
        if (words && s.size() > 3 && !(s[0] >= '0' && s[0] <= '9' && s.size() <= 5) && known.count(s) == 0) missing.insert(s);
    };
    for (const GameOption& o : b.game.GameOptions()) {
        want(o.label);
        want(o.help);
        for (const auto& c : o.choices) want(c);
    }
    for (const char* s : {"Get in a vehicle first", "You're in it", "You have no last vehicle", "The other character isn't in the world right now",
                          "Couldn't spawn it here", "Face nearby water to spawn a boat", "The game couldn't make it", "Still making the last one",
                          "This PengVIn doesn't make vehicles for mods", "Delete all spawned: done", "Delete all spawned: none left",
                          "Not in ViceX for PengVIn yet", "The game code it needs wasn't found in this game build", "Speed: %.0f km/h",
                          "Game time: %02d:%02d", "Health: %.0f / %.0f", "Position: %.1f, %.1f, %.1f", "Game: %.0f FPS", "Waypoint",
                          "Vehicle model name", "Teleport to x y z", "Enter to confirm \xC2\xB7 Esc to cancel", "On your way", "Couldn't teleport",
                          "Back where you were", "No teleport to undo yet", "Type the place as: x y z", "Get out of the vehicle first"}) {
        want(s);
    }
    for (const auto& s : missing) std::printf("      not translated: %s\n", s.c_str());
    Check(missing.empty(), "every text of the PengVIn version is translated");
}

// ---------- The whole mod, through its entry ----------

void TestMod(const std::filesystem::path& mods, const std::filesystem::path& data) {
    w = {};
    Host h(mods, data);
    h.api.abi_version = 99;
    Check(!pengvin_mod_entry(&h.api, &h.mod), "another interface version is refused");
    h.api.abi_version = PENGVIN_MOD_ABI_VERSION;
    h.api.size = 100;
    Check(!pengvin_mod_entry(&h.api, &h.mod), "a PengVIn too old is refused");
    h.api.size = sizeof(h.api);
    Check(pengvin_mod_entry(&h.api, &h.mod), "loads");
    Check(h.mod.tick && h.mod.overlay && h.mod.on_key && h.mod.on_gamepad && h.mod.shutdown, "gives its callbacks");

    h.Frames(300, false);
    Check(w.calls.empty(), "no command while the game loads");
    h.Frames(600);
    Check(!Host::Drawn("Player"), "closed at first");

    Check(!h.Press('W'), "W is the game's");
    Check(h.Press(0x73), "F4 is ViceX's");
    Check(Host::Drawn("Player") && w.boxes > 0 && w.canvasDraws > 0 && !w.images.empty(), "the menu is drawn, with its pictures and glows");
    for (const std::string& image : w.images) Check(std::filesystem::is_regular_file(std::filesystem::u8path(image)), "picture exists: " + std::filesystem::u8path(image).filename().u8string());
    Check(!h.Press('W'), "W is still the game's with the menu open");
    Check(h.Press(0x28), "Down is the menu's");
    Check(h.Press(0x0D), "Enter is the menu's");
    Check(h.Press(0x08), "Backspace is the menu's");

    // The same menu on frames in between: replayed, not worked out again.
    h.Frames(30);
    w.measures = 0;
    w.boxes = 0;
    g_now += 1.0;
    h.mod.overlay(h.mod.user, &h.surface);
    const int first = w.boxes;
    w.boxes = 0;
    g_now += 1.0;
    h.mod.overlay(h.mod.user, &h.surface);
    Check(w.boxes == first && first > 0 && w.measures == 0, "at 1000 FPS the frames in between only draw");

    // Gamepad: its presses are the menu's, the sticks and the rest the game's.
    pengvin_pad_t pad{};
    pad.buttons = PENGVIN_PAD_DPAD_DOWN | PENGVIN_PAD_Y;
    Check(h.mod.on_gamepad(h.mod.user, 0, true, &pad) == PENGVIN_PAD_DPAD_DOWN, "D-pad kept from the game, Y not");
    h.Frames(2);
    pad.buttons = 0;
    h.mod.on_gamepad(h.mod.user, 0, true, &pad);
    h.Press(0x73);
    h.Frames(60);
    Check(!Host::Drawn("Teleport"), "F4 closes it");
    Check(!h.Press(0x28), "Down is the game's again");
    pad.buttons = PENGVIN_PAD_DPAD_DOWN;
    Check(h.mod.on_gamepad(h.mod.user, 0, true, &pad) == 0, "and the D-pad");
    pad.buttons = 0;
    h.mod.on_gamepad(h.mod.user, 0, true, &pad);

    // The left Ctrl is Ctrl.
    pengvin::Input keys;
    keys.Key(0xA2, true);
    keys.Key('1', true);
    keys.Read(true);
    Check(keys.FavoritePressed(Trainer::FavoriteKeys::Ctrl) == 1, "Ctrl+1 with the left Ctrl");

    // Another window in front.
    h.mod.on_key(h.mod.user, 0x73, true, 0, 0);
    h.Frames(3);
    w.focused = false;
    h.Frames(3);
    w.focused = true;
    h.Frames(3);
    Check(!h.mod.on_key(h.mod.user, 'W', true, 0, 0), "keys work again after another window had them");
    h.mod.on_key(h.mod.user, 'W', false, 0, 0);
    h.mod.on_key(h.mod.user, 0x73, false, 0, 0);

    Check(w.wrongThread == 0, "the mod only runs commands in its tick");
    h.mod.shutdown(h.mod.user);
    Check(!std::filesystem::exists(data / "running"), "a normal end isn't taken for a crash");
    Check(std::none_of(w.log.begin(), w.log.end(), [](const std::string& l) { return l.find("stopped") != std::string::npos; }), "ViceX never stopped by itself");
    for (const auto& l : w.log) std::printf("      log: %s\n", l.c_str());
}

void TestTextBox(const std::filesystem::path& mods, const std::filesystem::path& data) {
    w = {};
    Bench b(mods, data);
    std::string text = "1 2 3";
    Check(!b.game.RequestText("Teleport to x y z", text) && b.game.Typing(), "the box opens, and there's no answer yet");
    b.game.Type({' ', 0xF1, 0x4E2D, 7}, {});
    b.game.Type({}, {1, false, false});  // the whole character goes
    b.game.Type({}, {0, true, false});
    Check(!b.game.Typing() && b.game.TakeAnswered() && !b.game.TakeAnswered(), "Enter answers once");
    Check(b.game.RequestText("Teleport to x y z", text) && text == "1 2 3 \xC3\xB1", "whoever asked gets the text");
    b.game.ForgetAnswers();
    Check(!b.game.RequestText("Teleport to x y z", text), "asked anew the next time");
    b.game.Type({}, {0, false, true});
    Check(!b.game.Typing() && !b.game.TakeAnswered(), "Esc cancels");

    // Files stay in their own folder.
    std::string back;
    b.game.SaveSettings("a=1\n");
    Check(b.game.LoadSettings() == "a=1\n", "settings saved and read");
    Check(b.game.WriteProfileFile("mine.ini", "x") && b.game.ReadProfileFile("mine.ini", back) && back == "x", "profiles");
    Check(!b.game.WriteProfileFile("..\\evil.ini", "x") && !b.game.WriteProfileFile("../evil.ini", "x") && !b.game.WriteAddOnFile("../evil", "x"),
          "names that leave the folder are refused");
    Check(!b.game.ReadAddOns().empty(), "the add-ons that come with ViceX are read");
}

// The languages PengVIn's font can't write, with a real FreeType and Windows'
// own fonts in place of Linux's.
void TestLetters(const std::filesystem::path& mods, const std::filesystem::path& data, const char* freetype, const char* pictures) {
    using pengvin::Letters;
    Check(Letters::HostCan("God mode 5 \xC2\xB7 3\xC2\xB0") && !Letters::HostCan("\xC3\xB1") && !Letters::HostCan("\xD0\xAF") && !Letters::HostCan("\xE4\xB8\xAD"),
          "which letters PengVIn's font has");
    const auto start = [&](Host& h, const std::filesystem::path& folder, const std::string& code) {
        std::filesystem::create_directories(folder);
        std::ofstream(folder / "settings.ini") << "menu.language=" << (code == "en" ? 0 : 99) << "\nmenu.language_code=" << code << "\nmenu.reduce_motion=1\nmenu.welcome=2\n";
        Check(pengvin_mod_entry(&h.api, &h.mod), "loads (" + code + ")");
        h.Frames(400);
        h.Press(0x73);
    };
    const auto withQuestionMarks = [] {
        return std::count_if(w.texts.begin(), w.texts.end(), [](const std::string& t) { return !Letters::HostCan(t); });
    };
    {
        w = {};
        Host h(mods, data / "none");
        start(h, data / "none", "ru");
        const bool told = std::any_of(w.log.begin(), w.log.end(), [](const std::string& l) { return l.find("stays in English") != std::string::npos; });
        Check(Host::Drawn("Player") && withQuestionMarks() == 0 && told, "without fonts the menu stays in English, and the log says why");
        h.mod.shutdown(h.mod.user);
    }
    if (freetype == nullptr) {
        std::printf("      skipped: the letters themselves (give a FreeType library)\n");
        return;
    }
    const pengvin::FontSource before = pengvin::g_fontSource;
    pengvin::g_fontSource = {freetype, [](const std::vector<std::string>& codes, std::string&) {
                                 pengvin::FontLists lists;
                                 const std::string at = "C:/Windows/Fonts/";
                                 for (const std::string& code : codes) {
                                     auto& list = lists[code];
                                     if (code == "ja") list.push_back({at + "YuGothR.ttc", 0});
                                     if (code == "ko") list.push_back({at + "malgun.ttf", 0});
                                     list.push_back({at + "segoeui.ttf", 0});
                                     list.push_back({at + "msyh.ttc", 0});
                                     list.push_back({at + "malgun.ttf", 0});
                                 }
                                 return lists;
                             }};
    for (const char* code : {"es", "fr", "de", "ru", "zh", "it", "pt", "pl", "tr", "ja", "ko"}) {
        w = {};
        g_badUploads = g_badMeshes = 0;
        const auto folder = data / code;
        Host h(mods, folder);
        start(h, folder, code);
        h.Frames(60);
        const int uploads = w.uploads;
        h.Clear();
        w.meshes = 0;
        w.paint = true;
        w.picture.assign(static_cast<std::size_t>(kWide * kHigh * 3), 0.25f);
        h.Frame();
        w.paint = false;
        for (std::size_t i = 0; i < w.texts.size() && i < 5; ++i) std::printf("      in PengVIn's font: %s\n", w.texts[i].c_str());
        std::printf("      %s: %d letters, %d drawings\n", code, uploads, w.meshes);
        Check(w.texts.empty() && w.meshes > 0 && w.meshes < 200, std::string(code) + ": all of the menu is in the player's fonts, in a few drawings");
        Check(w.uploads == uploads && g_badUploads == 0 && g_badMeshes == 0, std::string(code) + ": each letter is made once, and drawn a texel to a pixel");
        if (pictures != nullptr) {
            std::ofstream out(std::filesystem::path(pictures) / (std::string(code) + ".ppm"), std::ios::binary);
            out << "P6 " << kWide << ' ' << kHigh << " 255\n";
            for (const float c : w.picture) out.put(static_cast<char>(static_cast<int>(std::clamp(c, 0.0f, 1.0f) * 255.0f + 0.5f)));
        }
        double spent = 0.0;
        for (int i = 0; i < 1000; ++i) {
            g_now += 1000.0 / 60.0;
            const auto a = std::chrono::steady_clock::now();
            h.mod.overlay(h.mod.user, &h.surface);
            spent += std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - a).count();
        }
        std::printf("      %s: %.1f us a frame on the HUD thread\n", code, spent / 1000.0);
        Check(spent / 1000.0 < 1000.0, std::string(code) + ": cheap to draw");
        h.mod.shutdown(h.mod.user);
    }
    {
        // English: PengVIn's own font, but for what it can't write.
        w = {};
        Host h(mods, data / "en");
        start(h, data / "en", "en");
        Check(Host::Drawn("Player") && withQuestionMarks() == 0, "English is still in PengVIn's font");
        h.mod.shutdown(h.mod.user);
    }
    {
        // How long the first sight of a page takes, and the sheets once they're all full.
        w = {};
        Host h(mods, data / "sheets");
        pengvin::Letters letters;
        letters.Load({"zh"});
        letters.Language("zh");
        Check(letters.Can("\xE4\xB8\xAD\xE6\x96\x87 menu") && !letters.Can("\xF3\xB0\x80\x80"), "knows which letters its fonts have");
        double worst = 0.0;
        int wrong = 0;
        for (int size = 20; size < 90; size += 5) {
            std::string all;
            for (int c = 0x4E00; c < 0x4E00 + 400; ++c) {
                all += static_cast<char>(0xE0 | (c >> 12));
                all += static_cast<char>(0x80 | ((c >> 6) & 0x3F));
                all += static_cast<char>(0x80 | (c & 0x3F));
            }
            for (int frame = 0; frame < 400; ++frame) {
                const int uploads = w.uploads;
                const auto a = std::chrono::steady_clock::now();
                letters.Begin();
                letters.Draw(h.surface, all, 0.0f, 0.0f, static_cast<float>(size), {255, 255, 255, 255});
                letters.Flush(h.surface);
                worst = std::max(worst, std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - a).count());
                if (w.uploads == uploads) break;
                if (frame == 399) ++wrong;
            }
        }
        std::printf("      %d letters made on %zu sheets, %.2f ms the slowest picture\n", w.uploads, w.sheets.size(), worst);
        Check(wrong == 0 && w.sheets.size() == 6 && g_badMeshes == 0, "full sheets start again, and every letter comes out");
        Check(worst < 8.0, "new letters are spread over several pictures");
    }
    pengvin::g_fontSource = before;
}

void Cost(const std::filesystem::path& mods, const std::filesystem::path& data) {
    w = {};
    Host h(mods, data);
    pengvin_mod_entry(&h.api, &h.mod);
    h.Frames(300);
    using clock = std::chrono::steady_clock;
    const auto measure = [&](const char* what) {
        constexpr int kFrames = 6000;
        double tick = 0.0, overlay = 0.0;
        for (int i = 0; i < kFrames; ++i) {
            g_now += 1000.0 / 60.0;
            w.calls.clear();
            w.texts.clear();
            const auto a = clock::now();
            w.inTick = true;
            h.mod.tick(h.mod.user, ++h.frame, 1.0 / 60.0, true);
            w.inTick = false;
            const auto c = clock::now();
            h.mod.overlay(h.mod.user, &h.surface);
            const auto d = clock::now();
            tick += std::chrono::duration<double, std::micro>(c - a).count();
            overlay += std::chrono::duration<double, std::micro>(d - c).count();
        }
        std::printf("      %s: %.1f us on the script thread, %.1f us on the HUD thread a frame\n", what, tick / kFrames, overlay / kFrames);
        return (tick + overlay) / kFrames;
    };
    const double closed = measure("menu closed");
    h.Press(0x73);
    const double open = measure("menu open  ");
    Check(closed < 100.0 && open < 1000.0, "ViceX's own work is small (the game's commands and the drawing itself not counted)");
}

}  // namespace

// pengvin_test.exe [mod folder] [a FreeType library] [folder for pictures]
int main(int argc, char** argv) {
    pengvin::NowMs = TestClock;
    const std::filesystem::path mods = argc > 1 ? argv[1] : "build/pengvin/vicex";
    const auto data = std::filesystem::temp_directory_path() / "vicex-pengvin-test";
    std::filesystem::remove_all(data);
    if (!std::filesystem::is_regular_file(mods / "vehicles.txt")) {
        std::printf("No ViceX files in %s: run node tools/package-pengvin.mjs first\n", mods.string().c_str());
        return 2;
    }
    TestOptions(mods, data / "a");
    TestTranslations(mods, data / "b");
    TestTextBox(mods, data / "c");
    TestMod(mods, data / "d");
    TestLetters(mods, data / "f", argc > 2 ? argv[2] : nullptr, argc > 3 ? argv[3] : nullptr);
    Cost(mods, data / "e");
    std::filesystem::remove_all(data);
    std::printf(g_failures == 0 ? "\nAll PengVIn tests passed\n" : "\n%d FAILED\n", g_failures);
    return g_failures == 0 ? 0 : 1;
}
