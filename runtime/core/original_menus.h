// Developer tests only (EOD_ORIGINAL_MENUS=1 in the environment, never a setting): the original game's own title, menus,
// pause and result screens run instead of the Unified UI, so that their code can be seen running and compared (EOD_DIFF).
#pragma once
#include <cstdlib>

inline bool original_menus_for_test() {
    static const bool on = [] { const char *s = std::getenv("EOD_ORIGINAL_MENUS"); return s && s[0] == '1'; }();
    return on;
}
