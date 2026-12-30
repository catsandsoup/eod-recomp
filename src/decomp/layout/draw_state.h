// What the original's drawing remembers between calls. [show] Goes away with the packets for the old chip.
#pragma once
#include "../lang.h"

namespace decomp_lang::draw_state {
inline I32 changed() { return i32(0x4D8B74); }                     // [packed] a bit per setting to send again before the next triangles; DrawStatesSend
inline I32 writes_depth() { return i32(0x4D8B7C); }               
inline I32 camera_sent() { return i32(0x4D7C4C); }                 // the camera the chip has, -1 = send it again
inline I32 screen_width() { return i32(0x3DC980); }                // 640, set by GraphicsBegin; the pictures of the menus are made for it
inline I32 screen_height() { return i32(0x3DC984); }               // 480
inline I32 packets() { return i32(0x3E5978); }                     // [pointer] triangles being collected
inline I32 picture_packets() { return i32(0x3E597C); }             // [pointer] the list for the whole picture
}  // namespace decomp_lang::draw_state
