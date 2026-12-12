// The games the launcher knows. Everything game-specific about loading ViceX
// lives here: GTA V through Script Hook V, GTA VI through darner, larp or
// VODKA.
#pragma once

#include <string>
#include <vector>

#include "gtav/ScriptHookVExports.h"

namespace vicex::launcher {

struct GameProfile {
    std::string name;       // as players know it, for messages
    std::string shortName;  // for buttons and titles
    // Process names of the game itself. The first one found is used.
    std::vector<std::string> exeNames;
    // The process is the game only once it maps a module whose file name
    // starts with one of these (darner.exe hosts GTA VI as
    // darner-image-*.dll, larp.exe as larp-image-*.dll). Empty: the exe
    // name alone is enough.
    std::vector<std::string> modulePrefixes;

    // The game's anti-cheat. While any of these processes or services runs,
    // the launcher refuses to load anything. It never tries to get around it.
    std::string antiCheatName;
    std::vector<std::string> antiCheatProcesses;
    std::vector<std::string> antiCheatServices;
    std::string antiCheatOff;  // how the player turns it off for story mode

    // The community script loader ViceX runs on, loaded before ViceX when the
    // game doesn't already load it from its own folder.
    std::string loaderName;
    std::string loaderFile;
    // Where players get it: its author's page, which the launcher opens in
    // their browser. The launcher itself never downloads anything.
    std::string loaderPage;
    std::string loaderZipPrefix;  // the start of its zip's name, like ScriptHookV_3889.0.zip
    std::vector<std::string> loaderExports;  // the functions ViceX needs from it

    std::string trainerFile;  // the ViceX module
    // BundledPayload: the trainer ships inside the launcher and is unpacked
    // into payloadDir under the player's own folder (e.g. "vicex"), then
    // loaded from there. Otherwise trainerFile must sit next to ViceX.exe.
    bool bundledPayload = false;
    std::string payloadDir;
    // How the player starts the game, for the "Open <game>" step.
    std::string startHint;
};

// GTA V on PC: the original (Legacy) edition and the Enhanced edition.
inline GameProfile GtaV() {
    GameProfile game;
    game.name = "Grand Theft Auto V";
    game.shortName = "GTA V";
    game.exeNames = {"GTA5.exe", "GTA5_Enhanced.exe"};
    game.antiCheatName = "BattlEye";
    // BattlEye's own launchers and service. BEService is shared by every
    // BattlEye game, so another game's BattlEye also stops the launcher.
    game.antiCheatProcesses = {"GTA5_BE.exe", "GTA5_Enhanced_BE.exe", "BEService.exe", "BEService_x64.exe"};
    game.antiCheatServices = {"BEService", "BEDaisy"};
    game.antiCheatOff =
        "Close the game, turn BattlEye off in the Rockstar Games Launcher (Settings, then Grand Theft Auto V), "
        "and open the game again.";
    game.loaderName = "Script Hook V";
    game.loaderFile = "ScriptHookV.dll";
    game.loaderPage = "https://www.dev-c.com/gtav/scripthookv/";
    game.loaderZipPrefix = "ScriptHookV";
    for (const auto& function : gtav::shv::kExports) game.loaderExports.emplace_back(function.name);
    game.trainerFile = "ViceX.asi";
    game.startHint = "Start it the way you always do: Steam, Epic Games or the Rockstar Games Launcher.";
    return game;
}

// GTA VI on PC through darner, larp or VODKA: the title runs inside the
// host's exe, which maps the game as <host>-image-*.dll (VODKA, a fork of
// larp, keeps larp's name). There's no script loader
// to fetch: the launcher carries vicex.dll itself and injects it once the
// game is running (it could also sit in the host's mods folder, but the
// injection works even with the host's mod loading off).
inline GameProfile GtaVI() {
    GameProfile game;
    game.name = "Grand Theft Auto VI";
    game.shortName = "GTA VI";
    game.exeNames = {"darner.exe", "larp.exe", "vodka.exe"};
    game.modulePrefixes = {"darner-image-", "larp-image-"};
    game.loaderName = "the game host";  // only for failure texts; nothing is fetched
    game.trainerFile = "vicex.dll";
    game.bundledPayload = true;
    game.payloadDir = "vicex";
    game.startHint = "Start it with darner, larp or Vodka, the way you always do.";
    return game;
}

}  // namespace vicex::launcher
