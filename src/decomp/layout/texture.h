// Textures: the list of those in use, their file, name swaps and the cache that brought the largest picture in when it was needed.
// Textures are numbers: an index into the list; -1 none, -2 the screen itself.
#pragma once
#include "../lang.h"

// List entry, 68 bytes. [limit] 512 entries (0x8800 bytes, "texlist"). Made by TexturesBegin (0x3507F8), checked for leftovers by
// TexturesEnd (0x350A78). TextureLoadNamed (0x350F58) shares an entry with the same name; TextureForget (0x351320) gives one share back.
namespace decomp_lang::texture {
constexpr int32_t kSize = 0x44, kCount = 0x200;
inline I32 list() { return i32(0x4D2D30); }              // [pointer]
inline I32 none_on_chip() { return i32(0x4D2D34); }      // [pointer] what is bound for "none"
inline I32 bound() { return i32(0x4D2D38); }             // the one bound last; -2 = bind again whatever comes
inline I32 order_is_old() { return i32(0x4CD4B0); }      // 1: textures came or went, TexturesSort makes the lists again
inline I32 shares(int32_t self) { return i32(self); }    // 0 = free entry
constexpr int32_t kName = 4;                             // 20 letters, with ".tex"
inline I32 on_chip(int32_t self) { return i32(self + 0x18); }   // [pointer]
inline I32 file(int32_t self) { return i32(self + 0x1C); }      // [pointer] texture_file
inline I32 is_made(int32_t self) { return i32(self + 0x20); }   // 1: drawn or made by the game, has no file to give back
inline I32 needs_blending(int32_t self) { return i32(self + 0x28); }
inline F32 nearest(int32_t self) { return f32(self + 0x30); }   // smallest need for detail seen this picture; 1e12 when not seen
inline I32 large_file(int32_t self) { return i32(self + 0x34); }     // the ".tm0" file with the largest picture, 0 = has none
inline I32 large_on_chip(int32_t self) { return i32(self + 0x38); }  // [pointer] bound instead while it is there
inline I32 large_memory(int32_t self) { return i32(self + 0x3C); }   // [pointer]
inline I32 uses(int32_t self) { return i32(self + 0x40); }      // binds in this picture
}  // namespace decomp_lang::texture

// A .tex file in memory, tag "TEX ", version 10, at a multiple of 128. [disc]
namespace decomp_lang::texture_file {
inline I32 width(int32_t self) { return i32(self); }     // pixels, a power of two
inline I32 height(int32_t self) { return i32(self + 4); }
inline I32 last_level(int32_t self) { return i32(self + 8); }  // how many smaller pictures follow
inline U8 pixel_kind(int32_t self) { return u8(self + 0xC); }  // 1 a byte into a table of colours, 2 16 bits, 3 32 bits; bit 8: addresses are filled in
inline U8 blend_kind(int32_t self) { return u8(self + 0xD); }  // 4 = added to what is behind
inline U8 edge_kind(int32_t self) { return u8(self + 0xE); }   // 0 repeats both ways, 1 only across, 2 only down
inline U8 draw_order(int32_t self) { return u8(self + 0x11); } // 5 usual; the lists are sorted by it
inline U8 depth_kind(int32_t self) { return u8(self + 0x14); } // 1 or 3: does not write depth
inline I32 colours(int32_t self) { return i32(self + 0x18); }  // [pointer] table of colours, 0 = none
inline I32 level0(int32_t self) { return i32(self + 0x1C); }   // [pointer] one address per level from here
}  // namespace decomp_lang::texture_file

// The cache for the largest pictures (.tm0 files), one, "texcache", 0x284C bytes; it has a slot per texture. The game itself now keeps
// every picture (native texture loading), so nothing has to be brought in while driving.
namespace decomp_lang::texture_cache {
constexpr int32_t kSlots = 0x3C, kSlotSize = 0x14;       // [limit] 512
inline I32 cache() { return i32(0x3DD6C8); }             // [pointer]
inline F32 detail_per_pixel() { return f32(0x3DD6CC); }  // 2 x half_width of the view / viewport width
}  // namespace decomp_lang::texture_cache
namespace decomp_lang::texture_slot {
inline I32 number(int32_t self) { return i32(self); }    // the texture
inline I32 stage(int32_t self) { return i32(self + 4); } // 0 not there, 1 waits for the disc, 2 there
inline F32 need(int32_t self) { return f32(self + 8); }  // small = needed more; below 0.75 it is asked for
inline I32 last_used(int32_t self) { return i32(self + 0xC); }  // number of the picture
}  // namespace decomp_lang::texture_slot
namespace decomp_lang::texture_swap_all {                // names replaced everywhere: 32 bytes each at 0x3DD6D0, 16 letters old, 16 new
inline I32 count() { return i32(0x4CD4A8); }
}  // namespace decomp_lang::texture_swap_all

namespace decomp_lang::texture_pool {
inline I32 pool() { return i32(0x3E5834); }                        // [pointer] pool that grows when empty (400 records of 0xD00 bytes at a time)
inline I32 in_use() { return i32(0x3E5838); }
}  // namespace decomp_lang::texture_pool
