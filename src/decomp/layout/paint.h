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
}  // namespace decomp_lang::paint_kit
