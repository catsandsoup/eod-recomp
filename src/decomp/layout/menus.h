// What the original menus remember between calls: the pages keep these at fixed places. [show]
#pragma once
#include "../lang.h"

namespace decomp_lang::ui_state {
inline I32 mouse_x() { return i32(0x4A1ACC); }                     // WindowPump
inline I32 mouse_y() { return i32(0x4A1AD0); }                    
inline F32 motion_share() { return f32(0x4A1B38); }                // 0..1 how far a window has come in or gone out
inline F32 motion_speed() { return f32(0x4A1B3C); }                // share per second
inline I32 layout_value() { return i32(0x3D7408); }                // "animation" of the widget being made; its Init takes it from here
inline I32 art_set() { return i32(0x3D739C); }                     // which art is loaded: 1 the menus, 2 the home base
}  // namespace decomp_lang::ui_state

namespace decomp_lang::menu_state {
inline I32 nickname_choice_count() { return i32(0x3D74D0); }       // choices of a nickname on the page, listed at 0x3D74F0: no two may take one name
inline I32 car_picture() { return i32(0x3D74C8); }                 // [pointer] the texture all pictures of cars and movies share
inline I32 car_picture_users() { return i32(0x3D74C4); }          
inline I32 cars() { return i32(0x3D74EC); }                        // cars to choose from: 3 classes of 0x6F4 bytes, 0x58 per car
inline I32 save_file() { return i32(0x3D7534); }                   // which section of the settings the controls are read from
inline I32 points_shown() { return i32(0x3D7548); }                // [pointer] results on the page of points
inline I32 own_eve_track() { return i32(0x4A8580); }               // the track chosen on the page of the player's own Eve
inline I32 videos() { return i32(0x3D8160); }                      // [pointer] 0x54 bytes per video, on the stack of MenuDoVideos
inline I32 video_count() { return i32(0x3D8164); }                
inline I32 video() { return i32(0x3D817C); }                       // the one chosen
inline I32 pick_count() { return i32(0x3D7BA8); }                  // players who took a car; [limit] 4
inline I32 car_page_count() { return i32(0x3D74E4); }              // pages that use the list of cars; the last one frees it
inline I32 controls_page_kind() { return i32(0x3D7544); }          // 0 in a race, 1 or 2 from the options
}  // namespace decomp_lang::menu_state

namespace decomp_lang::dares {
inline I32 page_count() { return i32(0x3D8120); }                  // pages of dares read from the file
inline I32 page() { return i32(0x3D8130); }                        // the page shown, -1 = none
inline I32 line_count() { return i32(0x3D8124); }                  // dares on that page; [limit] 6. A bit per dare won: 0x4A8AFA + page
inline U8 beaten_pages() { return u8(0x4A8AF8); }                  // [packed save] a bit per page with every dare won
inline U8 open_pages() { return u8(0x4A8AF9); }                    // [packed save] a bit per page he may choose; the last needs all the others
}  // namespace decomp_lang::dares

namespace decomp_lang::ui_context {
inline I32 stack() { return i32(0x3D7418); }                       // [pointer] list of the UIContexts, the last one gets the keys
inline I32 node_pool() { return i32(0x3D741C); }                   // [pointer] pool that grows when empty, 8 bytes each
inline I32 nodes_in_use() { return i32(0x3D7420); }
inline I32 pool() { return i32(0x3D7424); }                        // [pointer] pool that grows when empty, 0x38 bytes each
inline I32 in_use() { return i32(0x3D7428); }
}  // namespace decomp_lang::ui_context

namespace decomp_lang::backdrop {
inline I32 first() { return i32(0x3D742C); }                       // [pointer] pieces from back to front, linked at +8
}  // namespace decomp_lang::backdrop

namespace decomp_lang::fonts {
inline I32 kept() { return i32(0x3D743C); }                        // [pointer] 12 bytes per font: font, name, users; count at +0x168. [limit] 30
}  // namespace decomp_lang::fonts

namespace decomp_lang::queued_text {
inline I32 lines() { return i32(0x3D7440); }                       // [pointer] 0x54 bytes each: words 0x40, x, y, colour, size, height; [limit] 96, then all are drawn at once
inline I32 count() { return i32(0x4A7E3C); }
}  // namespace decomp_lang::queued_text

namespace decomp_lang::motion_sets {
inline I32 first() { return i32(0x3D7458); }                       // [pointer]
inline I32 current() { return i32(0x3D745C); }                     // [pointer] the last pushed; widgets made now belong to it
}  // namespace decomp_lang::motion_sets

namespace decomp_lang::art_list {
inline I32 first() { return i32(0x3D7448); }                       // [pointer] art in memory
}  // namespace decomp_lang::art_list

namespace decomp_lang::info_text {
inline I32 count() { return i32(0x3E5C70); }                       // tutorials read from infotext.val, 0x128 bytes each at 0x3E5C88
}  // namespace decomp_lang::info_text

namespace decomp_lang::file_dialog {
inline I32 name() { return i32(0x4A1A88); }                        // [pointer] file name being typed, on the stack of the dialog
inline I32 row() { return i32(0x4A1A80); }                         // -1 = none
}  // namespace decomp_lang::file_dialog

// A picture behind the original menus, "gBack", 0xB8 bytes. Place and rotation first (0x30 bytes).
namespace decomp_lang::backdrop_piece {
inline F32 x(int32_t self) { return f32(self + 0x24); }
inline F32 y(int32_t self) { return f32(self + 0x28); }
inline F32 z(int32_t self) { return f32(self + 0x2C); }
inline I32 texture(int32_t self) { return i32(self + 0x30); }          // -1 = none
inline I32 second_colour(int32_t self) { return i32(self + 0x34); }     // goes with every corner beside the colour; 0xFF000000 from the start
inline I32 colour(int32_t self) { return i32(self + 0x38); }           // red, green, blue, alpha; -1 = as the picture is
inline F32 depth(int32_t self) { return f32(self + 0x7C); }
inline I32 repeats(int32_t self) { return i32(self + 0x80); }          // times the picture fits across
inline I32 half_width(int32_t self) { return i32(self + 0x84); }
inline I32 half_height(int32_t self) { return i32(self + 0x88); }
inline F32 turn_speed(int32_t self) { return f32(self + 0x8C); }       // radians per second
inline F32 speed_x(int32_t self) { return f32(self + 0x94); }          // per second
inline F32 speed_y(int32_t self) { return f32(self + 0x98); }
inline I32 turns(int32_t self) { return i32(self + 0x9C); }            // 1: turns to and fro by chance
inline I32 drifts(int32_t self) { return i32(self + 0xA0); }           // 1: moves about by chance
inline F32 drift_reach(int32_t self) { return f32(self + 0xA4); }      // it turns back past this
inline F32 turn_jitter(int32_t self) { return f32(self + 0xA8); }      // largest change of turn_speed per step
inline F32 turn_most(int32_t self) { return f32(self + 0xAC); }
inline F32 drift_jitter(int32_t self) { return f32(self + 0xB0); }     // the same for the speed
inline F32 drift_most(int32_t self) { return f32(self + 0xB4); }
}  // namespace decomp_lang::backdrop_piece

// A group of widgets that slides to a new place, a page, 0x5C bytes; the timer of the motion is at +0x38.
namespace decomp_lang::sliding_group {
inline I32 is_open(int32_t self) { return i32(self + 0x18); }
inline I32 group(int32_t self) { return i32(self + 0x1C); }            // of the window
inline I32 is_hidden(int32_t self) { return i32(self + 0x20); }
inline I32 was_hidden(int32_t self) { return i32(self + 0x24); }       // at the step before
inline I32 from_left(int32_t self) { return i32(self + 0x28); }
inline I32 from_top(int32_t self) { return i32(self + 0x2C); }
inline I32 to_left(int32_t self) { return i32(self + 0x30); }
inline I32 to_top(int32_t self) { return i32(self + 0x34); }
inline I32 is_moving(int32_t self) { return i32(self + 0x40); }
inline I32 jump_left(int32_t self) { return i32(self + 0x44); }        // with has_jump: be there at once
inline I32 jump_top(int32_t self) { return i32(self + 0x48); }
inline I32 has_jump(int32_t self) { return i32(self + 0x4C); }
inline I32 next_left(int32_t self) { return i32(self + 0x50); }        // with has_next: slide there
inline I32 next_top(int32_t self) { return i32(self + 0x54); }
inline I32 has_next(int32_t self) { return i32(self + 0x58); }
}  // namespace decomp_lang::sliding_group
