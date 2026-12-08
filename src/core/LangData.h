// The menu's translations: one row per English text, in the order of
// lang::Language (English, French, Spanish, Russian, Chinese, German).
// "{}" in a row stands for a part translated on its own.
#pragma once

#include <cstddef>

namespace vicex::lang::data {

struct Row {
    const char* text[6];
};

extern const Row kRows[];
extern const std::size_t kRowCount;

}  // namespace vicex::lang::data
