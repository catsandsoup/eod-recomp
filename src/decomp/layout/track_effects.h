// Effects a track or a model brings along: things that swing or turn, smoke and dust at a place, light bugs. [show]
// Read from "effects" blocks of the track's files by TrackEffectReadCommon; at most 24 (effects.h, track_effects).
#pragma once
#include "../lang.h"

// A model that turns or swings about an axis (signs, windmills), 0x80 bytes, SwingingTrackEffectInit (0x329D88).
namespace decomp_lang::swinging_effect {
inline I32 model(int32_t self) { return i32(self + 0x4); }             // handle, -1 = none
inline F32 turned_x_x(int32_t self) { return f32(self + 0x8); }        // three rows: where its own x, y and z axes point
inline F32 turned_x_y(int32_t self) { return f32(self + 0xC); }
inline F32 turned_x_z(int32_t self) { return f32(self + 0x10); }
inline F32 turned_y_x(int32_t self) { return f32(self + 0x14); }
inline F32 turned_y_y(int32_t self) { return f32(self + 0x18); }
inline F32 turned_y_z(int32_t self) { return f32(self + 0x1C); }
inline F32 turned_z_x(int32_t self) { return f32(self + 0x20); }
inline F32 turned_z_y(int32_t self) { return f32(self + 0x24); }
inline F32 turned_z_z(int32_t self) { return f32(self + 0x28); }
inline F32 offset_x(int32_t self) { return f32(self + 0x2C); }         // "offset", from the place
inline F32 offset_y(int32_t self) { return f32(self + 0x30); }
inline F32 offset_z(int32_t self) { return f32(self + 0x34); }
inline F32 place_x_x(int32_t self) { return f32(self + 0x38); }        // three rows: where its own x, y and z axes point
inline F32 place_x_y(int32_t self) { return f32(self + 0x3C); }
inline F32 place_x_z(int32_t self) { return f32(self + 0x40); }
inline F32 place_y_x(int32_t self) { return f32(self + 0x44); }
inline F32 place_y_y(int32_t self) { return f32(self + 0x48); }
inline F32 place_y_z(int32_t self) { return f32(self + 0x4C); }
inline F32 place_z_x(int32_t self) { return f32(self + 0x50); }
inline F32 place_z_y(int32_t self) { return f32(self + 0x54); }
inline F32 place_z_z(int32_t self) { return f32(self + 0x58); }
inline F32 x(int32_t self) { return f32(self + 0x5C); }                // of the place
inline F32 y(int32_t self) { return f32(self + 0x60); }
inline F32 z(int32_t self) { return f32(self + 0x64); }
inline F32 speed(int32_t self) { return f32(self + 0x68); }            // radians per second
inline F32 angle(int32_t self) { return f32(self + 0x70); }            // radians from the middle, only with a limit
inline F32 max_angle(int32_t self) { return f32(self + 0x74); }        // radians
inline F32 direction(int32_t self) { return f32(self + 0x78); }        // 1 or -1
inline I32 has_limit(int32_t self) { return i32(self + 0x7C); }        // "limit_to_arc": 0 turns round and round
}  // namespace decomp_lang::swinging_effect

// A place that gives off particles, 0x6C bytes, ScrollingTrackEffectInit (0x32A330).
namespace decomp_lang::scrolling_effect {
inline I32 system(int32_t self) { return i32(self + 0x4); }            // [pointer] generic particle system
inline I32 flags(int32_t self) { return i32(self + 0x8); }             // [packed] 2: place and direction are used as they are, not turned with the place
inline F32 place_x_x(int32_t self) { return f32(self + 0xC); }         // three rows: where its own x, y and z axes point
inline F32 place_x_y(int32_t self) { return f32(self + 0x10); }
inline F32 place_x_z(int32_t self) { return f32(self + 0x14); }
inline F32 place_y_x(int32_t self) { return f32(self + 0x18); }
inline F32 place_y_y(int32_t self) { return f32(self + 0x1C); }
inline F32 place_y_z(int32_t self) { return f32(self + 0x20); }
inline F32 place_z_x(int32_t self) { return f32(self + 0x24); }
inline F32 place_z_y(int32_t self) { return f32(self + 0x28); }
inline F32 place_z_z(int32_t self) { return f32(self + 0x2C); }
inline F32 x(int32_t self) { return f32(self + 0x30); }                // of the place
inline F32 y(int32_t self) { return f32(self + 0x34); }
inline F32 z(int32_t self) { return f32(self + 0x38); }
inline F32 offset_x(int32_t self) { return f32(self + 0x3C); }         // "offset"
inline F32 offset_y(int32_t self) { return f32(self + 0x40); }
inline F32 offset_z(int32_t self) { return f32(self + 0x44); }
inline F32 velocity_x(int32_t self) { return f32(self + 0x48); }       // given to the particles
inline F32 velocity_y(int32_t self) { return f32(self + 0x4C); }
inline F32 velocity_z(int32_t self) { return f32(self + 0x50); }
inline F32 reach_squared(int32_t self) { return f32(self + 0x54); }    // "dist": farther from the camera it does nothing; metres squared, 1000 if not given
inline F32 random_scalar(int32_t self) { return f32(self + 0x58); }
inline I32 is_on(int32_t self) { return i32(self + 0x5C); }
}  // namespace decomp_lang::scrolling_effect

// Insects in the cone of a lamp, 32 at most, 0x3E0 bytes, LightBugsInit (0x32A080).
namespace decomp_lang::light_bugs {
inline F32 place_x_x(int32_t self) { return f32(self + 0x4); }         // three rows: where its own x, y and z axes point
inline F32 place_x_y(int32_t self) { return f32(self + 0x8); }
inline F32 place_x_z(int32_t self) { return f32(self + 0xC); }
inline F32 place_y_x(int32_t self) { return f32(self + 0x10); }
inline F32 place_y_y(int32_t self) { return f32(self + 0x14); }
inline F32 place_y_z(int32_t self) { return f32(self + 0x18); }
inline F32 place_z_x(int32_t self) { return f32(self + 0x1C); }
inline F32 place_z_y(int32_t self) { return f32(self + 0x20); }
inline F32 place_z_z(int32_t self) { return f32(self + 0x24); }
inline F32 x(int32_t self) { return f32(self + 0x28); }                // of the lamp
inline F32 y(int32_t self) { return f32(self + 0x2C); }
inline F32 z(int32_t self) { return f32(self + 0x30); }
inline F32 length(int32_t self) { return f32(self + 0x34); }           // of the cone, metres
inline F32 radius_at_lamp(int32_t self) { return f32(self + 0x38); }   // metres
inline F32 radius_at_end(int32_t self) { return f32(self + 0x3C); }    // metres
inline I32 step_count(int32_t self) { return i32(self + 0x44); }       // one lost bug comes back per step, in turn
inline I32 detail_count(int32_t self) { return i32(self + 0x58); }     // of the distances squared at +0x48; [limit] 4. Farther than the last: no bugs
}  // namespace decomp_lang::light_bugs
// The 32 bugs from +0x5C, 0x1C bytes each: place, velocity (+0xC), brightness 0..255 (+0x18, 0 = left the cone).
