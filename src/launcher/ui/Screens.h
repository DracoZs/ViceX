// ViceX.exe --render-screens <folder>: draws every page, dialog and state
// of the launcher into PNG files, at several window sizes and scalings, from
// made-up example data (never the player's). It's how the interface is
// checked without clicking through it. RenderView draws one given view.
#pragma once

#include <filesystem>

#include "launcher/LauncherApp.h"
#include "launcher/ui/LauncherUi.h"

namespace vicex::ui {

int RenderScreens(const std::filesystem::path& folder);
bool RenderView(const launcher::LauncherView& view, const std::filesystem::path& png, unsigned width, unsigned height,
                float scale, Page page);

}  // namespace vicex::ui
