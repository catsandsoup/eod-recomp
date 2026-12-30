// The radar: what it needs from its caller and its two pictures.
#pragma once
#include "../lang.h"

// The radar, 8 bytes, "radarmap". Made by RadarCreate (0x382310) when a race loads its screen, freed with it; one for the race.
namespace decomp_lang::radar {
inline I32 track_picture(int32_t self) { return i32(self); }   // [show pointer] radarmap.tex of the track
inline I32 icons(int32_t self) { return i32(self + 4); }       // [show pointer] radaricn.tex: 8 icons, 4 across and 2 down; 0 is the player
}  // namespace decomp_lang::radar

// One place on it, 16 bytes; the caller fills a list of them for each picture and keeps none. [show]
namespace decomp_lang::radar_place {
constexpr int32_t kSize = 0x10;
inline F32 x(int32_t self) { return f32(self); }               // metres in the world
inline F32 y(int32_t self) { return f32(self + 4); }           // height, not used
inline F32 z(int32_t self) { return f32(self + 8); }
inline I32 letter(int32_t self) { return i32(self + 0xC); }    // for the pages that write it; the radar draws icon n for the n-th place
}  // namespace decomp_lang::radar_place
