#pragma once

// The version as numbers, for the launcher's Windows resources (resource
// scripts can't read C++), plus the pre-release label ("-beta.1"; empty for
// a final release). Keep them in step with kVersion below; the launcher
// tests check that they match.
#define VICEX_VERSION_MAJOR 1
#define VICEX_VERSION_MINOR 1
#define VICEX_VERSION_PATCH 0
#define VICEX_VERSION_LABEL ""

// ViceX's version, shown in Settings > About ViceX and in vicex.log, and
// used in the download's name (tools/package.mjs).
namespace vicex {

inline constexpr const char* kName = "ViceX";
inline constexpr const char* kVersion = "1.1.0";

}  // namespace vicex
