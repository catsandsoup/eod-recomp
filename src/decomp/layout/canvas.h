// Pictures in memory: canvases that are drawn on, .img pictures and stamps (small pictures with several frames). [show]
#pragma once
#include "../lang.h"

// A canvas, 0x24 bytes, usually part of something else (a window, the paint shop); made by CanvasInitFormat (0x33EDA8), its points
// ("canvas") freed by CanvasFree. A saved one is a file with the tag "CANV", version 1: these 0x24 bytes, then the points. [disc save]
namespace decomp_lang::canvas {
constexpr int32_t kSize = 0x24;
inline I32 target() { return i32(0x3DD630); }                      // [pointer] the canvas every drawing word draws on
inline U8 format(int32_t self) { return u8(self); }                // 5 = 32 bits a point; 6 and the others 16
inline U8 flags(int32_t self) { return u8(self + 1); }             // [packed] 4: letters set points as they are, without blending
inline I32 points(int32_t self) { return i32(self + 4); }          // [pointer]
inline I32 width(int32_t self) { return i32(self + 8); }           // points
inline I32 height(int32_t self) { return i32(self + 0xC); }
inline I32 row_bytes(int32_t self) { return i32(self + 0x10); }
inline I32 clip_left(int32_t self) { return i32(self + 0x14); }    // nothing is drawn outside; right and bottom are just outside
inline I32 clip_top(int32_t self) { return i32(self + 0x18); }
inline I32 clip_right(int32_t self) { return i32(self + 0x1C); }
inline I32 clip_bottom(int32_t self) { return i32(self + 0x20); }
}  // namespace decomp_lang::canvas

// A .img file in memory, tag "IMAG", version 3. [disc]
namespace decomp_lang::picture_file {
inline I32 width(int32_t self) { return i32(self); }
inline I32 height(int32_t self) { return i32(self + 4); }
inline I32 part_count(int32_t self) { return i32(self + 8); }      // cut in parts the old chip could hold
inline U8 packing(int32_t self) { return u8(self + 0x10); }        // 0..3; 1 and 3 one way, 0 and 2 another (ImageFixUp, ImageUnpack)
}  // namespace decomp_lang::picture_file

// A stamp file in memory, tag "STMP", version 3. [disc]
namespace decomp_lang::stamp {
constexpr int32_t kFrames = 0x414;                                 // [pointer] one per frame
inline I32 width(int32_t self) { return i32(self); }
inline I32 height(int32_t self) { return i32(self + 4); }
inline I32 origin_x(int32_t self) { return i32(self + 8); }        // the point of it that is put where it is asked
inline I32 origin_y(int32_t self) { return i32(self + 0xC); }
inline I32 frame_count(int32_t self) { return i32(self + 0x10); }
}  // namespace decomp_lang::stamp

namespace decomp_lang::colours {
inline U64 black() { return u64(0x3DD5B0); }
inline U64 dark_red() { return u64(0x3DD5B8); }
inline U64 dark_green() { return u64(0x3DD5C0); }
inline U64 dark_yellow() { return u64(0x3DD5C8); }
inline U64 dark_blue() { return u64(0x3DD5D0); }
inline U64 dark_magenta() { return u64(0x3DD5D8); }
inline U64 dark_cyan() { return u64(0x3DD5E0); }
inline U64 grey() { return u64(0x3DD5E8); }
inline U64 dark_grey() { return u64(0x3DD5F0); }
inline U64 red() { return u64(0x3DD5F8); }
inline U64 green() { return u64(0x3DD600); }
inline U64 yellow() { return u64(0x3DD608); }
inline U64 blue() { return u64(0x3DD610); }
inline U64 magenta() { return u64(0x3DD618); }
inline U64 cyan() { return u64(0x3DD620); }
inline U64 white() { return u64(0x3DD628); }
}  // namespace decomp_lang::colours
