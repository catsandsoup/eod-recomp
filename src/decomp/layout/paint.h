// The original paint shop, and the designs it saves.
#pragma once
#include "../lang.h"

// Saved designs, 0x41014 bytes, "PaintkitSave", tag "Pant". One, made when a Career or the shop needs it. [save limit] 4 designs
namespace decomp_lang::paint_save {
inline I32 designs() { return i32(0x3D81B4); }                     // [pointer]
constexpr int32_t kDesignSize = 0x10404;                           // car (4), 256 colours (0x400), picture of 256 x 256 bytes
}  // namespace decomp_lang::paint_save

// The shop's page, 792 bytes, one while it is open (TemplateControlInit). [show]
namespace decomp_lang::paint_page {
inline I32 page() { return i32(0x3D8198); }                        // [pointer]
inline I32 car_picture() { return i32(0x3D81C4); }                 // the car being painted
inline I32 template_count(int32_t self) { return i32(self + 0xAC); }
inline I32 template_number(int32_t self) { return i32(self + 0xD8); }
inline I32 is_changed(int32_t self) { return i32(self + 0xDC); }   // 1: ask before it is thrown away
inline I32 step(int32_t self) { return i32(self + 0xE0); }         // 0 template, 2 colour to spray, 3 size and spraying, 4 a colour he mixes; 1 is not used (its help text is "Bug")
inline I32 is_applied(int32_t self) { return i32(self + 0xEC); }
inline I32 one_colour(int32_t self) { return i32(self + 0xF0); }   // 1: the palette sets the base colour, not the spray
inline I32 base_colour(int32_t self) { return i32(self + 0xF4); }  // [packed] red, green, blue, alpha
inline I32 car_view(int32_t self) { return i32(self + 0xF8); }     // [pointer] CarLocationControl
inline I32 spray(int32_t self) { return i32(self + 0xFC); }        // [pointer] SprayControl
inline I32 step_before(int32_t self) { return i32(self + 0x114); }
}  // namespace decomp_lang::paint_page

namespace decomp_lang::paint_kit {
inline I32 decals() { return i32(0x3D819C); }                      // [pointer] DecalControl
inline I32 brush() { return i32(0x3D81BC); }                       // [pointer] SprayBrush, moves over the car
inline I32 held_decal() { return i32(0x3D81A8); }                  // [pointer], 0 = none
inline I32 model() { return i32(0x3D81A0); }                       // [pointer] ModelControl: the car being painted
inline I32 spectrum() { return i32(0x3D81A4); }                    // [pointer] SpectrumControl: picks the colour
}  // namespace decomp_lang::paint_kit

// Spraying by hand, "SprayControl", a page over the car picture, 0x110 bytes. One, on the stack of the spray menu.
namespace decomp_lang::spray_control {
inline I32 size_choice(int32_t self) { return i32(self + 0x18); }      // set by SprayControlSetSize
inline F32 x(int32_t self) { return f32(self + 0x1C); }                // points in the picture of the car side
inline F32 y(int32_t self) { return f32(self + 0x20); }
inline I32 is_pressed(int32_t self) { return i32(self + 0x48); }       // 1: the button is down now
inline I32 unknown_4C(int32_t self) { return i32(self + 0x4C); }       // 1 and 0 in turn while spraying; nothing else reads it
inline I32 was_released(int32_t self) { return i32(self + 0x50); }     // 1: up since the page opened, so the press that opened it does not spray
inline F32 speed_up(int32_t self) { return f32(self + 0x54); }         // 1..3, grows while the stick is held far out
inline I32 is_unchanged(int32_t self) { return i32(self + 0x58); }     // 0 once a point was sprayed
inline F32 marked_x(int32_t self) { return f32(self + 0x60); }         // where the mark was drawn last, -1 = nowhere
inline F32 marked_y(int32_t self) { return f32(self + 0x64); }
inline I32 under_left(int32_t self) { return i32(self + 0x68); }       // box of the picture saved under the mark
inline I32 under_top(int32_t self) { return i32(self + 0x6C); }
inline I32 under_right(int32_t self) { return i32(self + 0x70); }
inline I32 under_bottom(int32_t self) { return i32(self + 0x74); }
inline I32 radius(int32_t self) { return i32(self + 0x9C); }           // points; 1..7
inline I32 colour_count(int32_t self) { return i32(self + 0xE0); }     // of the 16 at +0xA0
inline I32 colour(int32_t self) { return i32(self + 0xE4); }           // which of the 16
inline I32 next_replaced(int32_t self) { return i32(self + 0xE8); }    // of the 16, when all are taken
inline I32 changed_left(int32_t self) { return i32(self + 0xEC); }     // box to send again
inline I32 changed_right(int32_t self) { return i32(self + 0xF0); }
inline I32 changed_top(int32_t self) { return i32(self + 0xF4); }
inline I32 changed_bottom(int32_t self) { return i32(self + 0xF8); }
inline I32 picture(int32_t self) { return i32(self + 0xFC); }          // texture "spraypic.tex"
inline I32 is_done(int32_t self) { return i32(self + 0x100); }         // 1: left with Enter
inline I32 picks_size(int32_t self) { return i32(self + 0x104); }      // 1: arrows choose the size, 0: they move it
inline I32 left_arrow(int32_t self) { return i32(self + 0x108); }      // [pointer] image
inline I32 right_arrow(int32_t self) { return i32(self + 0x10C); }     // [pointer] image
}  // namespace decomp_lang::spray_control
// Two canvases are part of it: +0x24, 512 x 256, what is sprayed; +0x78, 16 x 16, what lies under the mark.

// The brush over the turning car, "SprayBrush", 0x1EC bytes or more: the same as above with a car in view. One.
namespace decomp_lang::spray_brush {
inline I32 radius(int32_t self) { return i32(self + 0x104); }          // points
inline F32 x(int32_t self) { return f32(self + 0x15C); }               // points in the picture of the car side
inline F32 y(int32_t self) { return f32(self + 0x160); }
inline F32 marked_x(int32_t self) { return f32(self + 0x198); }
inline F32 marked_y(int32_t self) { return f32(self + 0x19C); }
inline I32 under_left(int32_t self) { return i32(self + 0x1A0); }      // box of the picture saved under the mark
inline I32 under_top(int32_t self) { return i32(self + 0x1A4); }
inline I32 under_right(int32_t self) { return i32(self + 0x1A8); }
inline I32 under_bottom(int32_t self) { return i32(self + 0x1AC); }
inline I32 changed_left(int32_t self) { return i32(self + 0x1D4); }    // box to send again
inline I32 changed_right(int32_t self) { return i32(self + 0x1D8); }
inline I32 changed_top(int32_t self) { return i32(self + 0x1DC); }
inline I32 changed_bottom(int32_t self) { return i32(self + 0x1E0); }
}  // namespace decomp_lang::spray_brush
// Canvases in it: +0x12C the whole side, +0x164 what is sprayed, +0x1B0 what lies under the mark.
