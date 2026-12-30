// The original menus: a window (one screen of them) and the lists behind it. [show]
#pragma once
#include "../lang.h"

// A window, 0xD24 bytes. Made by WindowCreate (0x27F968) from a .lyt file, run by WindowRun (0x27C508) until something ends it, freed by
// WindowFree. [limit] 16 at a time, 256 widgets each.
namespace decomp_lang::window {
constexpr int32_t kSize = 0xD24, kWidgets = 0x30, kItems = 0x500, kAnimations = 0x700, kAnimationSize = 0x38;
inline I32 active() { return i32(0x4A1AD4); }                      // [pointer] the one the player uses
constexpr int32_t kAll = 0x4A1AE8;                                 // [limit pointer] 16
inline I32 is_ending() { return i32(0x4A1AC0); }                   // 1: WindowRun stops after this picture
inline I32 result() { return i32(0x4A1AC4); }                      // what WindowRun gives back
inline I32 art(int32_t self) { return i32(self); }                 // [pointer]
inline I32 picture(int32_t self) { return i32(self + 4); }         // [pointer] behind the widgets
inline I32 still_picture(int32_t self) { return i32(self + 8); }   // [pointer] with those widgets drawn in that do not move
constexpr int32_t kCanvas = 0xC;                                   // canvas the still picture is drawn on
inline I32 widget_count(int32_t self) { return i32(self + 0x430); }
inline I32 pump_function(int32_t self) { return i32(self + 0x434); }   // [pointer] run each picture
inline I32 open_function(int32_t self) { return i32(self + 0x438); }   // [pointer]
inline I32 close_function(int32_t self) { return i32(self + 0x43C); }  // [pointer]
inline I32 fade(int32_t self) { return i32(self + 0x440); }
inline I32 fade_function(int32_t self) { return i32(self + 0x444); }   // [pointer] draws the fade
inline I32 hovered(int32_t self) { return i32(self + 0x448); }     // [pointer] widget under the mouse
inline I32 held(int32_t self) { return i32(self + 0x44C); }        // [pointer] widget the mouse button went down on
inline I32 focused(int32_t self) { return i32(self + 0x450); }     // [pointer] widget that gets the keys
inline I32 left(int32_t self) { return i32(self + 0x454); }
inline I32 top(int32_t self) { return i32(self + 0x458); }
inline I32 width(int32_t self) { return i32(self + 0x45C); }
inline I32 height(int32_t self) { return i32(self + 0x460); }
inline I32 hidden_groups(int32_t self) { return i32(self + 0x464); }    // [packed] a bit per group
inline I32 disabled_groups(int32_t self) { return i32(self + 0x468); }  // [packed]
inline I32 kind(int32_t self) { return i32(self + 0x4F0); }
inline I32 item_count(int32_t self) { return i32(self + 0x4F4); }  // of the menu: widgets the up and down keys go through
inline I32 item(int32_t self) { return i32(self + 0x4F8); }        // the one chosen, -1 = none
inline I32 is_overlay(int32_t self) { return i32(self + 0xD20); }  // 1: drawn over the window before it, which stays on screen
}  // namespace decomp_lang::window
