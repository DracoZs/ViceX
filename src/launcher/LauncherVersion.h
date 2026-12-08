// The unified launcher's own version. It's released on its own (GTA Hub
// tags launcher-v<version> in ViceX-Larp), apart from the ViceX editions it
// installs, which carry src/core/Version.h's version. launcher.rc writes it
// into ViceX.exe's file version, which the self-update checks. (The self-
// update test builds a second launcher with /DVICEX_LAUNCHER_VERSION_PATCH=99
// to have something newer to update to.)
#pragma once

#ifndef VICEX_LAUNCHER_VERSION_MAJOR
#define VICEX_LAUNCHER_VERSION_MAJOR 2
#endif
#ifndef VICEX_LAUNCHER_VERSION_MINOR
#define VICEX_LAUNCHER_VERSION_MINOR 1
#endif
#ifndef VICEX_LAUNCHER_VERSION_PATCH
#define VICEX_LAUNCHER_VERSION_PATCH 1
#endif

#define VICEX_LAUNCHER_STR2(x) #x
#define VICEX_LAUNCHER_STR(x) VICEX_LAUNCHER_STR2(x)
#define VICEX_LAUNCHER_VERSION_TEXT                                                   \
    VICEX_LAUNCHER_STR(VICEX_LAUNCHER_VERSION_MAJOR)                                  \
    "." VICEX_LAUNCHER_STR(VICEX_LAUNCHER_VERSION_MINOR) "." VICEX_LAUNCHER_STR( \
        VICEX_LAUNCHER_VERSION_PATCH)

#ifdef __cplusplus
namespace vicex::launcher {
inline constexpr const char* kLauncherVersion = VICEX_LAUNCHER_VERSION_TEXT;
}  // namespace vicex::launcher
#endif
