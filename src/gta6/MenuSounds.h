// The menu's sounds, made here: tiny sine sweeps synthesized into WAV
// images in memory and played with PlaySound, so nothing is unpacked or
// read from disk. One per UiSound, built once on first use.
#pragma once

#include "core/IGame.h"

namespace vicex::gta6 {

void PlayUiSound(vicex::UiSound sound);

}  // namespace vicex::gta6
