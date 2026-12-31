cmake_minimum_required(VERSION 3.21)
project(ViceX VERSION 2.0.0 LANGUAGES CXX)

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
  src/core/AddOns.cpp
  src/core/AutoTest.cpp
  src/core/Holo.cpp
  src/core/Lang.cpp
  src/core/LangData.cpp
  src/core/Menu.cpp
  src/core/Overlays.cpp
  src/core/PadInput.cpp
  src/core/Settings.cpp
  src/core/Trainer.cpp
  src/core/TrainerExtras.cpp
)
target_include_directories(vicex_core PUBLIC src)
vicex_warnings(vicex_core)

if(VICEX_BUILD_TESTS)
  enable_testing()
  add_executable(vicex_tests tests/core_tests.cpp)
  if(WIN32)
    target_sources(vicex_tests PRIVATE src/gta6/CrashReport.cpp src/gta6/SaveGuard.cpp)
    target_compile_definitions(vicex_tests PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  endif()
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
  src/gta6/CrashReport.cpp
  src/gta6/DarnerPadHold.cpp
  src/gta6/GameActions.cpp
  src/gta6/GameActionsDirect.cpp
  src/gta6/GameActionsExtras.cpp
  src/gta6/GameActionsMore.cpp
  src/gta6/GameActionsScenes.cpp
  src/gta6/GameTraining.cpp
  src/gta6/GameWeaponParts.cpp
  src/gta6/GameDirect.cpp
  src/gta6/GameClock.cpp
  src/gta6/GameMemory.cpp
  src/gta6/GamePlayer.cpp
  src/gta6/Gta6Game.cpp
  src/gta6/Gta6GameExtras.cpp
  src/gta6/Gta6GameFun.cpp
  src/gta6/Gta6GameKits.cpp
  src/gta6/Gta6GameTrust.cpp
  src/gta6/HidPadHold.cpp
  src/gta6/ImportSlots.cpp
  src/gta6/Log.cpp
  src/gta6/MenuKeyBlock.cpp
  src/gta6/MenuSounds.cpp
  src/gta6/Overlay.cpp
  src/gta6/Pads.cpp
  src/gta6/Probe.cpp
  src/gta6/SaveGuard.cpp
  src/gta6/SdlPadHold.cpp
  src/gta6/TextPrompt.cpp
  src/gta6/ViceHookBridge.cpp
  src/gta6/Watch.cpp
  src/gta6/XInputPadHold.cpp
)
target_compile_definitions(vicex_darner_core PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_link_libraries(vicex_darner_core PRIVATE vicex_core gdiplus gdi32 user32 winmm ole32 hid cfgmgr32)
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

# Players install the mod with installer\install.bat, which tools/package.mjs packs with it into
# release/v<version>/ViceX-<version>.zip (see docs/MANUAL-INSTALL.md).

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
                 src/gta6/DarnerPadHold.cpp src/gta6/ImportSlots.cpp src/gta6/XInputPadHold.cpp src/gta6/Log.cpp)
  target_include_directories(clock_test PRIVATE src)
  target_compile_definitions(clock_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  vicex_warnings(clock_test)
  add_dependencies(clock_test clock_fake_image)
  add_test(NAME clock COMMAND clock_test $<TARGET_FILE:clock_fake_image>)
  # The same, linked as LarpMoreBetter is: xinput1_4.dll is a delayed import.
  add_executable(clock_test_delay tests/clock_test.cpp src/gta6/GameClock.cpp src/gta6/GameMemory.cpp
                 src/gta6/DarnerPadHold.cpp src/gta6/ImportSlots.cpp src/gta6/XInputPadHold.cpp src/gta6/Log.cpp)
  target_include_directories(clock_test_delay PRIVATE src)
  target_compile_definitions(clock_test_delay PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE VICEX_TEST_DELAYED_XINPUT)
  target_link_libraries(clock_test_delay PRIVATE delayimp)
  target_link_options(clock_test_delay PRIVATE /DELAYLOAD:xinput1_4.dll)
  vicex_warnings(clock_test_delay)
  add_dependencies(clock_test_delay clock_fake_image)
  add_test(NAME clock_delayed_xinput COMMAND clock_test_delay $<TARGET_FILE:clock_fake_image>)

  # Darner Native, where the game is the process's exe: this test is the exe,
  # and the stand-in library carries the real one's name (tests/native_test.cpp).
  add_library(darner_fake_native SHARED tests/darner_fake_native.cpp)
  target_compile_definitions(darner_fake_native PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  target_link_libraries(darner_fake_native PRIVATE user32 xinput)
  set_target_properties(darner_fake_native PROPERTIES OUTPUT_NAME "darner_native")
  add_executable(native_test tests/native_test.cpp src/gta6/GameMemory.cpp src/gta6/ImportSlots.cpp
                 src/gta6/MenuKeyBlock.cpp src/gta6/XInputPadHold.cpp src/gta6/Log.cpp)
  target_include_directories(native_test PRIVATE src)
  target_compile_definitions(native_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  target_link_libraries(native_test PRIVATE user32)
  vicex_warnings(native_test)
  add_dependencies(native_test darner_fake_native)
  add_test(NAME native COMMAND native_test $<TARGET_FILE:darner_fake_native>)
  # The same for Mandy's native engine, whose library is leonida_native.dll.
  add_custom_command(TARGET darner_fake_native POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
                     $<TARGET_FILE:darner_fake_native> $<TARGET_FILE_DIR:darner_fake_native>/leonida_native.dll)
  add_test(NAME native_mandy COMMAND native_test $<TARGET_FILE_DIR:darner_fake_native>/leonida_native.dll)
  # And LarpMoreBetter's (0.9 on), whose library is larp_runtime.dll.
  add_custom_command(TARGET darner_fake_native POST_BUILD COMMAND ${CMAKE_COMMAND} -E copy_if_different
                     $<TARGET_FILE:darner_fake_native> $<TARGET_FILE_DIR:darner_fake_native>/larp_runtime.dll)
  add_test(NAME native_larp COMMAND native_test $<TARGET_FILE_DIR:darner_fake_native>/larp_runtime.dll)

  # The player against stand-ins in the test's own process (tests/player_test.cpp).
  add_executable(player_test tests/player_test.cpp src/gta6/GamePlayer.cpp src/gta6/GameMemory.cpp)
  target_include_directories(player_test PRIVATE src)
  target_compile_definitions(player_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  vicex_warnings(player_test)
  add_test(NAME player COMMAND player_test)

  # The game actions: places by their patterns, natives by their handlers, names' hashes (tests/actions_test.cpp).
  add_executable(actions_test tests/actions_test.cpp src/gta6/GameActions.cpp src/gta6/GameActionsDirect.cpp src/gta6/GameActionsExtras.cpp
    src/gta6/GameActionsMore.cpp src/gta6/GameActionsScenes.cpp src/gta6/GameTraining.cpp src/gta6/GameWeaponParts.cpp
    src/gta6/GameDirect.cpp src/gta6/GameMemory.cpp src/gta6/ImportSlots.cpp src/gta6/ViceHookBridge.cpp)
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

  # The controllers: PlayStation reports, and the holds on SDL's table and on
  # the test's own imports (tests/pads_test.cpp).
  add_executable(pads_test tests/pads_test.cpp src/gta6/Pads.cpp src/gta6/HidPadHold.cpp src/gta6/SdlPadHold.cpp
                 src/gta6/ImportSlots.cpp src/gta6/Log.cpp)
  target_include_directories(pads_test PRIVATE src)
  target_compile_definitions(pads_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  target_link_libraries(pads_test PRIVATE hid cfgmgr32)
  vicex_warnings(pads_test)
  add_test(NAME pads COMMAND pads_test)

  # ViceX's window stays over the game's (tests/overlay_test.cpp).
  add_executable(overlay_test tests/overlay_test.cpp src/gta6/Overlay.cpp src/gta6/Log.cpp)
  target_include_directories(overlay_test PRIVATE src)
  target_compile_definitions(overlay_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  target_link_libraries(overlay_test PRIVATE user32 gdi32 gdiplus ole32)
  vicex_warnings(overlay_test)
  add_test(NAME overlay COMMAND overlay_test)

  # The text box, typed in on a desktop nobody sees (tests/prompt_test.cpp).
  add_executable(prompt_test tests/prompt_test.cpp src/gta6/TextPrompt.cpp src/gta6/Overlay.cpp src/gta6/Log.cpp
                 src/core/Lang.cpp src/core/LangData.cpp)
  target_include_directories(prompt_test PRIVATE src)
  target_compile_definitions(prompt_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  target_link_libraries(prompt_test PRIVATE user32 gdi32 gdiplus ole32)
  vicex_warnings(prompt_test)
  add_test(NAME prompt COMMAND prompt_test)

  # The .bat install end to end, against stand-in game folders (tests/installer_integration.mjs).
  find_program(VICEX_NODE_EXE NAMES node)
  if(VICEX_NODE_EXE)
    add_test(NAME autotest_report COMMAND ${VICEX_NODE_EXE} "${CMAKE_CURRENT_SOURCE_DIR}/tests/autotest_report.mjs")
    add_test(NAME installer_integration
             COMMAND ${VICEX_NODE_EXE} "${CMAKE_CURRENT_SOURCE_DIR}/tests/installer_integration.mjs"
                     "${CMAKE_BINARY_DIR}")
    set_tests_properties(installer_integration PROPERTIES TIMEOUT 300)
  else()
    message(WARNING "node isn't on PATH: the installer's integration test won't run.")
  endif()

  # The developer injection (tools/dev/GameProcess.*, which vicex-inject uses) against a stand-in game
  # (tests/inject_test.cpp).
  add_executable(inject_target tests/inject_target.cpp)
  add_library(inject_payload SHARED tests/inject_payload.cpp)
  add_executable(inject_test tests/inject_test.cpp tools/dev/GameProcess.cpp)
  target_include_directories(inject_test PRIVATE tools/dev)
  target_compile_definitions(inject_test PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
  target_link_libraries(inject_test PRIVATE shell32 ole32 user32)
  vicex_warnings(inject_test)
  add_dependencies(inject_test inject_target inject_payload)
endif()
