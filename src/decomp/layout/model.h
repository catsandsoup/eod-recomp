// Models: the table of those in use, the file they come from, and texture swaps. All [show]. Models are numbers: an index into the table,
// 0 never used, -1 none.
#pragma once
#include "../lang.h"

// Table entry, 20 bytes. [limit] 16,384 entries (0x50000 bytes, "model_node"), made by ModelTableBegin (0x34D1F8) at the start, checked for
// leftovers by ModelTableEnd (0x34D088). ModelInstance (0x34BB10) finds an entry with the same file and scene or takes the first free one.
namespace decomp_lang::model {
#ifdef DECOMP_PARITY_TEST
constexpr int32_t kSize = 0x14, kCount = 0x4000;
#else
constexpr int32_t kSize = 0x14, kCount = 0x8000;  // 32,768 nodes (lifted from retail 16,384)
#endif
inline I32 table() { return i32(0x4C96C0); }             // [pointer]
inline I32 surface_nodes() { return i32(0x4C96C4); }     // [pointer] "surf_node", 0xF000 bytes
inline I32 used(int32_t self) { return i32(self); }      // 1 = taken
inline I32 shares(int32_t self) { return i32(self + 4); }  // how many asked for it; ModelUnload lets go of the textures with the last one
inline I32 file(int32_t self) { return i32(self + 8); }  // [pointer] model_file
inline I32 scene(int32_t self) { return i32(self + 0xC); }  // number it was loaded for; also picks the texture swaps
inline I32 textures(int32_t self) { return i32(self + 0x10); }  // [pointer] a texture number per surface, -1 = not found
}  // namespace decomp_lang::model

// A .mod file in memory, tag "MLOD", version 9. [disc] The offsets in it become addresses once, in mrModelFixup (0x34B530).
namespace decomp_lang::model_file {
inline I32 surface_count(int32_t self) { return i32(self); }
inline I32 surfaces(int32_t self) { return i32(self + 4); }  // [pointer] list of addresses; the texture's name is at +8 of a surface
inline I32 extra_count(int32_t self) { return i32(self + 8); }
inline I32 extras(int32_t self) { return i32(self + 0xC); }  // [pointer] list of addresses; the first word is a tag, "MRBN" for bones
inline F32 radius(int32_t self) { return f32(self + 0x18); }  // metres
inline F32 low_x(int32_t self) { return f32(self + 0x28); }   // the box around it, metres
inline F32 low_y(int32_t self) { return f32(self + 0x2C); }
inline F32 low_z(int32_t self) { return f32(self + 0x30); }
inline F32 high_x(int32_t self) { return f32(self + 0x34); }
inline F32 high_y(int32_t self) { return f32(self + 0x38); }
inline F32 high_z(int32_t self) { return f32(self + 0x3C); }
}  // namespace decomp_lang::model_file

// Texture swaps, 44 bytes each at 0xBB000: in models of scene +0x10, the texture named at +0 (16 letters) is replaced by the one named at
// +0x14. [limit] nothing checks the room. Copied as a whole by TextureSwapsAdd (0x34CA70).
namespace decomp_lang::texture_swap {
constexpr int32_t kCapacity = 1024;  // battle_layout::kTexRemapCap (0xBB000..0xC5FFF)
inline I32 count() { return i32(0x4CA6E0); }
}  // namespace decomp_lang::texture_swap
