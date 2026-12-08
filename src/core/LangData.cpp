// The menu's translations. Each row: English, French, Spanish, Russian,
// Chinese, German. To fix or add one, edit the rows in src/core/lang; an
// empty text ("") falls back to English for that language.
#include "core/LangData.h"

namespace vicex::lang::data {

const Row kRows[] = {
#include "core/lang/rows-menu.inc"
#include "core/lang/rows-world.inc"
#include "core/lang/rows-game.inc"
#include "core/lang/rows-tools.inc"
};

const std::size_t kRowCount = sizeof(kRows) / sizeof(kRows[0]);

}  // namespace vicex::lang::data
