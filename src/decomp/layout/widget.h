// The original menus: one thing on a page (a widget), and the kinds of it. All of it is [show].
#pragma once
#include "../lang.h"

// Base of every kind, 0x24C bytes, then the kind's own fields. Made while a window reads its .lyt file (WindowAddLayoutWidget 0x26D5E8)
// by the kind's Init, which first runs WidgetSetUp (0x2912F8); freed by the window (Destroy). A window points to it, and so do script code
// and the values it watches. [limit] 32 watched values per widget.
namespace decomp_lang::widget {
constexpr int32_t kWatched = 0x38, kWatchedSize = 0x10;        // [limit] 32: +0 value, +4 function told instead, +8 bytes, +0xC last seen copy
inline I32 left(int32_t self) { return i32(self); }            // pixels of the original's 640 x 448 screen, middle = 0; WidgetMoveTo, MoveBy
inline I32 top(int32_t self) { return i32(self + 4); }
inline I32 right(int32_t self) { return i32(self + 8); }       // inside
inline I32 bottom(int32_t self) { return i32(self + 0xC); }
inline I32 style(int32_t self) { return i32(self + 0x10); }    // number in the table of styles (ui_style.cpp)
inline I32 is_hovered(int32_t self) { return i32(self + 0x14); }   // mouse over it: MouseEnter, MouseLeave
inline I32 is_focused(int32_t self) { return i32(self + 0x18); }   // gets the keys: GotFocus, LostFocus
inline I32 is_shown(int32_t self) { return i32(self + 0x1C); }     // WidgetShow, WidgetHide, end of a fade
inline I32 is_enabled(int32_t self) { return i32(self + 0x20); }   // 0 is drawn grey and skipped by the keys
inline F32 fade_out(int32_t self) { return f32(self + 0x24); }     // 0..1 while it fades out, -1 = does not
inline F32 fade_in(int32_t self) { return f32(self + 0x28); }      // 0..1 while it fades in, -1 = does not
inline F32 fade_out_speed(int32_t self) { return f32(self + 0x2C); }  // share per second
inline F32 fade_in_speed(int32_t self) { return f32(self + 0x30); }
inline I32 window(int32_t self) { return i32(self + 0x34); }       // [pointer]
inline I32 watched_count(int32_t self) { return i32(self + 0x238); }
inline I32 needs_draw(int32_t self) { return i32(self + 0x23C); }  // 1: something changed, draw it on the canvas again
inline I32 groups(int32_t self) { return i32(self + 0x240); }      // [packed] a bit per group; windows show, hide and move groups
inline I32 animation(int32_t self) { return i32(self + 0x244); }   // number of its set of functions for coming and going
inline I32 kind(int32_t self) { return i32(self + 0x248); }        // [pointer] methods; tells the kinds apart
}  // namespace decomp_lang::widget

// Text on a page (TextWidgetInit).
namespace decomp_lang::text_widget {
inline I32 width(int32_t self) { return i32(self + 0x24C); }       // pixels, measured by TextWidgetMeasure
inline I32 height(int32_t self) { return i32(self + 0x250); }
}  // namespace decomp_lang::text_widget

// A block of text in a font of its own, also "Continued on ..." (TextBoxInit).
namespace decomp_lang::text_box {
inline I32 text(int32_t self) { return i32(self + 0x24C); }        // [pointer]
inline I32 font(int32_t self) { return i32(self + 0x250); }        // [pointer]
inline F32 scale(int32_t self) { return f32(self + 0x25C); }       // of the font: wanted height / its height
inline I32 ends_plain(int32_t self) { return i32(self + 0x260); }  // 1: no line "Continued on" under it
constexpr int32_t kContinued = 0x264;                              // that line, letter and number by chance
}  // namespace decomp_lang::text_box

// A slider for a number with decimals (SliderInit).
namespace decomp_lang::slider {
inline I32 is_held(int32_t self) { return i32(self + 0x24C); }     // the mouse drags it
inline F32 lowest(int32_t self) { return f32(self + 0x250); }
inline F32 highest(int32_t self) { return f32(self + 0x254); }
inline I32 value(int32_t self) { return i32(self + 0x258); }       // [pointer] to the number, a float
inline I32 steps(int32_t self) { return i32(self + 0x25C); }       // how many places it can stop at
inline I32 runs_down(int32_t self) { return i32(self + 0x260); }   // the layout gave a negative count of steps
inline I32 bar_picture(int32_t self) { return i32(self + 0x264); }     // [pointer] slider1.img
inline I32 thumb_picture(int32_t self) { return i32(self + 0x268); }   // [pointer] slider2.img
inline I32 bar_left(int32_t self) { return i32(self + 0x26C); }
inline I32 bar_top(int32_t self) { return i32(self + 0x270); }
inline I32 bar_width(int32_t self) { return i32(self + 0x274); }
inline I32 bar_height(int32_t self) { return i32(self + 0x278); }
}  // namespace decomp_lang::slider

// A list of lines with one chosen (ListBoxInit).
namespace decomp_lang::list_box {
inline I32 lines(int32_t self) { return i32(self + 0x24C); }       // [pointer] list of texts, its count at +8
inline I32 scroll(int32_t self) { return i32(self + 0x250); }      // [pointer] how many lines, lines on the page, first one shown; 0 = does not scroll
inline I32 lines_shown(int32_t self) { return i32(self + 0x264); }
inline I32 line_height(int32_t self) { return i32(self + 0x268); } // pixels
inline I32 chosen(int32_t self) { return i32(self + 0x26C); }      // [pointer] to the number of the chosen line
inline I32 mouse_is_outside(int32_t self) { return i32(self + 0x270); }  // -1 above, 1 below while held: it scrolls by itself
inline I32 is_held(int32_t self) { return i32(self + 0x278); }
}  // namespace decomp_lang::list_box

// A scroll bar (ScrollBarInit).
namespace decomp_lang::scroll_bar {
inline I32 scroll(int32_t self) { return i32(self + 0x24C); }          // [pointer] the same three numbers as list_box::scroll
inline I32 bar_picture(int32_t self) { return i32(self + 0x250); }     // [pointer] vscroll.img or hscroll.img
inline I32 thumb_picture(int32_t self) { return i32(self + 0x254); }   // [pointer] vthumb.img or hthumb.img
inline I32 is_level(int32_t self) { return i32(self + 0x25C); }        // 1: runs left to right
}  // namespace decomp_lang::scroll_bar

// The turning list of large names (ButtonListInit).
namespace decomp_lang::button_list {
inline I32 lines(int32_t self) { return i32(self + 0x24C); }           // [pointer] list of texts, its count at +8
inline I32 font(int32_t self) { return i32(self + 0x250); }            // [pointer] button_list.gtx
inline I32 copies(int32_t self) { return i32(self + 0x254); }          // 1..3
inline F32 left_edge(int32_t self) { return f32(self + 0x25C); }       // from the middle of the screen
inline F32 top_edge(int32_t self) { return f32(self + 0x260); }        // upwards from the middle
inline F32 line_height(int32_t self) { return f32(self + 0x264); }     // of the font + 5
inline F32 list_height(int32_t self) { return f32(self + 0x268); }     // line height x lines
}  // namespace decomp_lang::button_list
