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
}  // namespace decomp_lang::menu_state

namespace decomp_lang::dares {
inline I32 page_count() { return i32(0x3D8120); }                  // pages of dares read from the file
inline I32 page() { return i32(0x3D8130); }                        // the page shown, -1 = none
inline I32 line_count() { return i32(0x3D8124); }                  // dares on that page; [limit] 6. A bit per dare won: 0x4A8AFA + page
inline U8 beaten_pages() { return u8(0x4A8AF8); }                  // [packed save] a bit per page with every dare won
inline U8 open_pages() { return u8(0x4A8AF9); }                    // [packed save] a bit per page he may choose; the last needs all the others
}  // namespace decomp_lang::dares
