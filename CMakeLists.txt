cmake_minimum_required(VERSION 3.21)
project(ViceX VERSION 1.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# Static runtime, so players don't need the Visual C++ redistributable.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

option(VICEX_BUILD_TESTS "Build the tests" ON)

function(vicex_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra)
  endif()
endfunction()

# Core: menu, animations, features. No game code, builds anywhere.
add_library(vicex_core STATIC
  src/core/Holo.cpp
  src/core/Lang.cpp
  src/core/LangData.cpp
  src/core/Menu.cpp
  src/core/Overlays.cpp
  src/core/PadInput.cpp
  src/core/Settings.cpp
  src/core/Trainer.cpp
)
target_include_directories(vicex_core PUBLIC src)
vicex_warnings(vicex_core)

# The launcher's steps, without Windows code, so they're tested anywhere.
add_library(vicex_launcher_flow STATIC src/launcher/Flow.cpp src/launcher/PeFile.cpp src/launcher/Zip.cpp)
target_include_directories(vicex_launcher_flow PUBLIC src)
vicex_warnings(vicex_launcher_flow)

if(VICEX_BUILD_TESTS)
  enable_testing()
  add_executable(vicex_tests tests/core_tests.cpp)
  target_link_libraries(vicex_tests PRIVATE vicex_core)
  vicex_warnings(vicex_tests)
  add_test(NAME core COMMAND vicex_tests)
endif()

# The mod itself is Windows x64, like darner.
if(NOT (WIN32 AND CMAKE_SIZEOF_VOID_P EQUAL 8))
  message(STATUS "Not Windows x64: building and testing the core only.")
  return()
endif()

# ViceX as a darner mod, laid out like worldsmith (src/darner/ModFormat.h).
# Everything in build/darner/<config> goes into %LOCALAPPDATA%\darner\mods as
# it is: vicex.dll, the loader darner loads, and the vicex folder with the
# trainer (vicex_core.dll) and the menu images.
set(VICEX_DARNER_DIR "${CMAKE_BINARY_DIR}/darner/$<CONFIG>")
set(VICEX_DARNER_LIB_DIR "${CMAKE_BINARY_DIR}/darner-lib/$<CONFIG>")  # import libraries, not part of the mod

add_library(vicex_darner_loader SHARED src/darner/Loader.cpp)
target_include_directories(vicex_darner_loader PRIVATE src)
target_compile_definitions(vicex_darner_loader PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
vicex_warnings(vicex_darner_loader)
set_target_properties(vicex_darner_loader PROPERTIES
  OUTPUT_NAME "vicex"
  RUNTIME_OUTPUT_DIRECTORY "${VICEX_DARNER_DIR}"
  ARCHIVE_OUTPUT_DIRECTORY "${VICEX_DARNER_LIB_DIR}"
  PDB_OUTPUT_DIRECTORY "${VICEX_DARNER_LIB_DIR}")

add_library(vicex_darner_core SHARED
  src/gta6/CoreMain.cpp
  src/gta6/DarnerPadHold.cpp
  src/gta6/GameActions.cpp
  src/gta6/GameActionsDirect.cpp
  src/gta6/GameDirect.cpp
  src/gta6/GameClock.cpp
  src/gta6/GameMemory.cpp
  src/gta6/GamePlayer.cpp
  src/gta6/Gta6Game.cpp
  src/gta6/Log.cpp
  src/gta6/MenuKeyBlock.cpp
  src/gta6/MenuSounds.cpp
  src/gta6/Overlay.cpp
  src/gta6/Probe.cpp
  src/gta6/TextPrompt.cpp
  src/gta6/ViceHookBridge.cpp
  src/gta6/Watch.cpp
  src/gta6/XInputPadHold.cpp
)
target_compile_definitions(vicex_darner_core PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_link_libraries(vicex_darner_core PRIVATE vicex_core gdiplus gdi32 user32 winmm)
vicex_warnings(vicex_darner_core)
set_target_properties(vicex_darner_core PROPERTIES
  OUTPUT_NAME "vicex_core"
  RUNTIME_OUTPUT_DIRECTORY "${VICEX_DARNER_DIR}/vicex"
  ARCHIVE_OUTPUT_DIRECTORY "${VICEX_DARNER_LIB_DIR}"
  PDB_OUTPUT_DIRECTORY "${VICEX_DARNER_LIB_DIR}")

# The menu images go next to vicex_core.dll.
file(GLOB VICEX_UI_IMAGES "${CMAKE_CURRENT_SOURCE_DIR}/branding/png/ui-*.png")
add_custom_command(TARGET vicex_darner_core POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          "${CMAKE_CURRENT_SOURCE_DIR}/branding/png/menu-header@2x.png"
          "$<TARGET_FILE_DIR:vicex_darner_core>/menu-header.png"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different
          "${CMAKE_CURRENT_SOURCE_DIR}/branding/png/menu-header-obsidian@2x.png"
          "$<TARGET_FILE_DIR:vicex_darner_core>/menu-header-obsidian.png"
  COMMAND ${CMAKE_COMMAND} -E copy_if_different ${VICEX_UI_IMAGES} "$<TARGET_FILE_DIR:vicex_darner_core>/"
)

# ViceX.exe, the unified launcher. It doesn't carry the mod any more: it
# finds darner and larp, downloads the ViceX edition for each from GTA Hub
# (with the player's consent, checked against the release's SHA256SUMS.txt),
# installs it to %USERPROFILE%\vicex-<host>, loads it into the game, and
# updates itself. Its version is src/launcher/LauncherVersion.h's, apart from
# ViceX's own. tools/package.mjs packs the releases: the mod's payload zip
# (from build/darner/<config>) and the launcher exe.
# The launcher's logic without the network or a window: releases, checksums,
# installs, migration, the saved state.
# Built twice: as players get it, and for the test launchers with
# VICEX_TEST_ENDPOINTS (Products.cpp and HostReleases.cpp may then talk to
# local stand-ins), so a test exe never reaches the real servers.
set(VICEX_LAUNCHER_UPDATE_SOURCES
  src/launcher/Hosts.cpp
  src/launcher/HostReleases.cpp
  src/launcher/Installs.cpp
  src/launcher/Json.cpp
  src/launcher/LauncherState.cpp
  src/launcher/Products.cpp
  src/launcher/Releases.cpp
  src/launcher/SemVer.cpp
  src/launcher/Sha256.cpp
  src/launcher/Updater.cpp
)
function(vicex_add_launcher_update target)
  add_library(${target} STATIC ${VICEX_LAUNCHER_UPDATE_SOURCES})
  target_include_directories(${target} PUBLIC src)
  target_compile_definitions(${target} PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE ${ARGN})
  target_link_libraries(${target} PUBLIC vicex_launcher_flow)
  vicex_warnings(${target})
endfunction()
vicex_add_launcher_update(vicex_launcher_update)
vicex_add_launcher_update(vicex_launcher_update_test VICEX_TEST_ENDPOINTS)

# The update library a launcher or installer target links: the test one when
# the target is a test build.
function(vicex_update_library out)
  if("VICEX_TEST_ENDPOINTS" IN_LIST ARGN)
    set(${out} vicex_launcher_update_test PARENT_SCOPE)
  else()
    set(${out} vicex_launcher_update PARENT_SCOPE)
  endif()
endfunction()

set(VICEX_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
configure_file(src/launcher/launcher.rc.in "${CMAKE_CURRENT_BINARY_DIR}/launcher.rc" @ONLY)

# One launcher exe. The tests build two more of them (see below).
function(vicex_add_launcher target)
  add_executable(${target} WIN32
    src/launcher/main.cpp
    src/launcher/InstallLayout.cpp
    src/launcher/LauncherApp.cpp
    src/launcher/SelfUpdate.cpp
    src/launcher/WinHttp.cpp
    src/launcher/WinSystem.cpp
    src/launcher/ui/Gfx.cpp
    src/launcher/ui/LauncherUi.cpp
    src/launcher/ui/Screens.cpp
    "${CMAKE_CURRENT_BINARY_DIR}/launcher.rc"
  )
  target_compile_definitions(${target} PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE ${ARGN})
  vicex_update_library(update ${ARGN})
  target_link_libraries(${target} PRIVATE ${update}
    d2d1 dwrite windowscodecs winhttp dwmapi ole32 shell32 user32 advapi32 gdi32)
  vicex_warnings(${target})
  set_target_properties(${target} PROPERTIES OUTPUT_NAME "ViceX" PDB_NAME "${target}")
  if(MSVC)
    # The manifest is in launcher.rc, so the linker mustn't add another one.
    target_link_options(${target} PRIVATE /MANIFEST:NO)
  endif()
endfunction()

vicex_add_launcher(vicex_launcher)
set_target_properties(vicex_launcher PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/launcher/$<CONFIG>")

# ViceX-Setup.exe, the one-click installer: a launcher exe inside it (RCDATA,
# src/setup/setup.rc), installed for the current user without administrator
# rights. `launcher` is the launcher target to embed.
function(vicex_add_setup target launcher)
  set(payload_dir "${CMAKE_BINARY_DIR}/${target}-payload")
  add_custom_command(OUTPUT "${payload_dir}/ViceX-payload.exe"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${payload_dir}"
    COMMAND ${CMAKE_COMMAND} -E copy "$<TARGET_FILE:${launcher}>" "${payload_dir}/ViceX-payload.exe"
    DEPENDS ${launcher}
    COMMENT "Copying the launcher into ${target}")
  add_executable(${target} WIN32
    src/setup/SetupMain.cpp
    src/setup/SetupOps.cpp
    src/setup/setup.rc
    src/launcher/InstallLayout.cpp
    src/launcher/ui/Gfx.cpp
    "${payload_dir}/ViceX-payload.exe"
  )
  set_source_files_properties("${payload_dir}/ViceX-payload.exe" PROPERTIES HEADER_FILE_ONLY TRUE)
  set_source_files_properties(src/setup/setup.rc PROPERTIES OBJECT_DEPENDS "${payload_dir}/ViceX-payload.exe")
  target_include_directories(${target} PRIVATE src src/setup branding/app "${payload_dir}")
  target_compile_definitions(${target} PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE ${ARGN})
  vicex_update_library(update ${ARGN})
  target_link_libraries(${target} PRIVATE ${update}
    d2d1 dwrite windowscodecs dwmapi ole32 shell32 user32 advapi32 gdi32)
  vicex_warnings(${target})
  set_target_properties(${target} PROPERTIES OUTPUT_NAME "ViceX-Setup" PDB_NAME "${target}")
  if(MSVC)
    target_link_options(${target} PRIVATE /MANIFEST:NO)
  endif()
endfunction()

vicex_add_setup(vicex_setup vicex_launcher)
set_target_properties(vicex_setup PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/launcher/$<CONFIG>")

if(VICEX_BUILD_TESTS)
  # The loader against a stand-in core (tests/darner_loader_test.cpp).
  add_library(darner_fake_core SHARED tests/darner_fake_core.cpp)
  target_compile_definitions(darner_fake_core PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  add_executable(darner_loader_test tests/darner_loader_test.cpp)
  target_compile_definitions(darner_loader_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  vicex_warnings(darner_loader_test)
  add_dependencies(darner_loader_test vicex_darner_loader darner_fake_core)
  add_test(NAME darner_loader
           COMMAND darner_loader_test $<TARGET_FILE:vicex_darner_loader> $<TARGET_FILE:darner_fake_core>)

  # The porting probe against a stand-in for the game's image (tests/probe_test.cpp).
  add_library(probe_fake_image SHARED tests/probe_fake_image.cpp)
  target_compile_definitions(probe_fake_image PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  add_executable(probe_test tests/probe_test.cpp src/gta6/Probe.cpp src/gta6/GameMemory.cpp src/gta6/Log.cpp)
  target_include_directories(probe_test PRIVATE src)
  target_compile_definitions(probe_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  target_link_libraries(probe_test PRIVATE user32)
  vicex_warnings(probe_test)
  add_dependencies(probe_test probe_fake_image)
  add_test(NAME probe COMMAND probe_test $<TARGET_FILE:probe_fake_image>)

  # The clock and darner's menu page against a stand-in for the game's image,
  # and VODKA's controller hold on the test's own import (tests/clock_test.cpp).
  add_library(clock_fake_image SHARED tests/clock_fake_image.cpp)
  target_compile_definitions(clock_fake_image PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  add_executable(clock_test tests/clock_test.cpp src/gta6/GameClock.cpp src/gta6/GameMemory.cpp
                 src/gta6/DarnerPadHold.cpp src/gta6/XInputPadHold.cpp src/gta6/Log.cpp)
  target_include_directories(clock_test PRIVATE src)
  target_compile_definitions(clock_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  vicex_warnings(clock_test)
  add_dependencies(clock_test clock_fake_image)
  add_test(NAME clock COMMAND clock_test $<TARGET_FILE:clock_fake_image>)

  # The player against stand-ins in the test's own process (tests/player_test.cpp).
  add_executable(player_test tests/player_test.cpp src/gta6/GamePlayer.cpp src/gta6/GameMemory.cpp)
  target_include_directories(player_test PRIVATE src)
  target_compile_definitions(player_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  vicex_warnings(player_test)
  add_test(NAME player COMMAND player_test)

  # The game actions: places by their patterns, natives by their handlers, names' hashes (tests/actions_test.cpp).
  add_executable(actions_test tests/actions_test.cpp src/gta6/GameActions.cpp src/gta6/GameActionsDirect.cpp
    src/gta6/GameDirect.cpp src/gta6/GameMemory.cpp src/gta6/ViceHookBridge.cpp)
  target_include_directories(actions_test PRIVATE src)
  target_compile_definitions(actions_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  vicex_warnings(actions_test)
  add_test(NAME actions COMMAND actions_test)

  # The watchpoints, on the test's own process (tests/watch_test.cpp).
  add_executable(watch_test tests/watch_test.cpp src/gta6/Watch.cpp)
  target_include_directories(watch_test PRIVATE src)
  target_compile_definitions(watch_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  vicex_warnings(watch_test)
  add_test(NAME watch COMMAND watch_test)

  # The launcher's steps against a fake system (tests/launcher_tests.cpp).
  add_executable(launcher_tests tests/launcher_tests.cpp)
  target_link_libraries(launcher_tests PRIVATE vicex_launcher_flow)
  vicex_warnings(launcher_tests)
  add_test(NAME launcher COMMAND launcher_tests)

  # Releases, checksums, installs and migration without the network (tests/update_tests.cpp).
  add_executable(update_tests tests/update_tests.cpp)
  target_link_libraries(update_tests PRIVATE vicex_launcher_update)
  vicex_warnings(update_tests)
  add_test(NAME update COMMAND update_tests)

  # The real launcher end to end against a local stand-in for GTA Hub
  # (tests/launcher_integration.mjs): two test builds that may talk to it,
  # the second one a launcher version newer, for the self-update.
  vicex_add_launcher(vicex_launcher_it VICEX_TEST_ENDPOINTS)
  vicex_add_launcher(vicex_launcher_it_next VICEX_TEST_ENDPOINTS VICEX_LAUNCHER_VERSION_PATCH=99)
  set_target_properties(vicex_launcher_it PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/launcher-it/$<CONFIG>")
  set_target_properties(vicex_launcher_it_next PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/launcher-it-next/$<CONFIG>")
  find_program(VICEX_NODE_EXE NAMES node)
  if(VICEX_NODE_EXE)
    add_test(NAME launcher_integration
             COMMAND ${VICEX_NODE_EXE} "${CMAKE_CURRENT_SOURCE_DIR}/tests/launcher_integration.mjs"
                     "${CMAKE_BINARY_DIR}/launcher-it-work")
    set_tests_properties(launcher_integration PROPERTIES TIMEOUT 600 ENVIRONMENT
      "VICEX_IT_EXE=$<TARGET_FILE:vicex_launcher_it>;VICEX_IT_NEXT_EXE=$<TARGET_FILE:vicex_launcher_it_next>"
      RESOURCE_LOCK vicex_launcher_window)
    # The installer end to end in a scratch profile (tests/setup_integration.mjs).
    vicex_add_setup(vicex_setup_it vicex_launcher_it VICEX_TEST_ENDPOINTS)
    set_target_properties(vicex_setup_it PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/launcher-it/$<CONFIG>")
    add_test(NAME setup_integration
             COMMAND ${VICEX_NODE_EXE} "${CMAKE_CURRENT_SOURCE_DIR}/tests/setup_integration.mjs"
                     "${CMAKE_BINARY_DIR}/setup-it-work")
    set_tests_properties(setup_integration PROPERTIES TIMEOUT 300 ENVIRONMENT
      "VICEX_IT_SETUP_EXE=$<TARGET_FILE:vicex_setup_it>;VICEX_IT_EXE=$<TARGET_FILE:vicex_launcher_it>;VICEX_IT_NEXT_EXE=$<TARGET_FILE:vicex_launcher_it_next>"
      RESOURCE_LOCK vicex_launcher_window)
  else()
    message(WARNING "node isn't on PATH: the launcher's integration tests won't run.")
  endif()

  # The launcher's Windows side against a stand-in game (tests/inject_test.cpp).
  add_executable(inject_target tests/inject_target.cpp)
  add_library(inject_payload SHARED tests/inject_payload.cpp)
  add_library(inject_loader SHARED tests/inject_payload.cpp)
  add_executable(inject_test tests/inject_test.cpp src/launcher/WinSystem.cpp)
  target_compile_definitions(inject_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  target_link_libraries(inject_test PRIVATE vicex_launcher_flow advapi32 shell32 ole32)
  vicex_warnings(inject_test)
endif()
