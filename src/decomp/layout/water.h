// Water. No track has any and nothing makes it (0x326188 is never called). [show]
#pragma once
#include "../lang.h"

namespace decomp_lang::water {
inline I32 surface() { return i32(0x3DC134); }                     // [pointer] the one water of the track
inline I32 cell_pool() { return i32(0x3DC138); }                   // [pointer] pool that grows when empty, 0x1BC bytes each
inline I32 cells_in_use() { return i32(0x3DC13C); }
}  // namespace decomp_lang::water
