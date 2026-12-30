// Pieces of the original Career pages: numbers that count up, the repair bar, typing a name. [show]
#pragma once
#include "../lang.h"

// A bar and a number 0..10 (speed, handling, durability) that move to a new value, 0x34 bytes, or 0x3C with a second value for
// the upgrade (only StatNumberStepUpgrade and StatNumberDrawPart use that). Part of the page that shows it.
namespace decomp_lang::stat_number {
inline I32 left(int32_t self) { return i32(self); }                    // page units
inline I32 top(int32_t self) { return i32(self + 0x4); }
inline I32 width(int32_t self) { return i32(self + 0x8); }
inline I32 height(int32_t self) { return i32(self + 0xC); }
inline F32 x0(int32_t self) { return f32(self + 0x18); }               // on the screen
inline F32 y0(int32_t self) { return f32(self + 0x1C); }
inline F32 x1(int32_t self) { return f32(self + 0x20); }               // end of the filled part
inline F32 y1(int32_t self) { return f32(self + 0x24); }
inline I32 goal(int32_t self) { return i32(self + 0x28); }             // the true value
inline F32 shown(int32_t self) { return f32(self + 0x2C); }            // moves to it by 20 per second
inline I32 upgraded_goal(int32_t self) { return i32(self + 0x34); }
inline F32 upgraded_shown(int32_t self) { return f32(self + 0x38); }
}  // namespace decomp_lang::stat_number

// The damage bar of the garage and the results, "RepairBar", a page, 0xB0 bytes.
namespace decomp_lang::repair_bar {
inline I32 can_choose(int32_t self) { return i32(self + 0x78); }       // 0: only shows the damage, in green, yellow or red; 1: the player moves the end
inline F32 health(int32_t self) { return f32(self + 0x7C); }           // 0..1 now
inline F32 chosen(int32_t self) { return f32(self + 0x80); }           // 0..1 after the repair he pays for
inline F32 x(int32_t self) { return f32(self + 0x84); }                // on the screen
inline F32 y(int32_t self) { return f32(self + 0x88); }
inline F32 width(int32_t self) { return f32(self + 0x8C); }
inline F32 height(int32_t self) { return f32(self + 0x90); }
inline I32 car_slot(int32_t self) { return i32(self + 0x94); }         // of the garage
inline F32 best(int32_t self) { return f32(self + 0x98); }             // 0..1: the rest is permanent damage
inline I32 picture(int32_t self) { return i32(self + 0x9C); }          // [pointer] damagemeter.art
inline I32 left_time(int32_t self) { return i32(self + 0xA0); }        // ms, when a key was last pressed; the arrow lights up for 250 ms
inline I32 right_time(int32_t self) { return i32(self + 0xA4); }
inline I32 left_arrow(int32_t self) { return i32(self + 0xA8); }       // 2 lit, 1 not
inline I32 right_arrow(int32_t self) { return i32(self + 0xAC); }
}  // namespace decomp_lang::repair_bar

// Typing a name with a pad, a page, 0x4C bytes. 5 rows of 9 keys.
namespace decomp_lang::name_chooser {
inline I32 mode(int32_t self) { return i32(self + 0x18); }               // 0 or 1, else the game stops
inline I32 text(int32_t self) { return i32(self + 0x1C); }             // [pointer] at most 17 letters, "_" is the cursor
inline I32 widest(int32_t self) { return i32(self + 0x20); }           // [pointer] a text no name may be wider than; "D Earnhardt " if none is given
inline U8 first_letter(int32_t self) { return u8(self + 0x24); }       // 'A' or 'a'
inline I32 row(int32_t self) { return i32(self + 0x28); }
inline I32 column(int32_t self) { return i32(self + 0x2C); }
inline I32 font(int32_t self) { return i32(self + 0x38); }             // [pointer]
inline I32 other_font(int32_t self) { return i32(self + 0x40); }       // [pointer] the name has to fit in both
inline I32 last_row(int32_t self) { return i32(self + 0x30); }
inline I32 last_column(int32_t self) { return i32(self + 0x34); }      // of the last row
inline I32 frame(int32_t self) { return i32(self + 0x3C); }            // [pointer] image "namebox.img" round the chosen key
inline I32 is_done(int32_t self) { return i32(self + 0x44); }          // 1: the end key was pressed
inline I32 is_untouched(int32_t self) { return i32(self + 0x48); }     // 1: the first letter clears the old name
}  // namespace decomp_lang::name_chooser
