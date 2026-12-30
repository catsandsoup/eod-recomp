// Fireworks: read from fw files by name, set off by a place on the track. [show]. The words in quotes are the names in those files.
#pragma once
#include "../lang.h"

// A place that sets them off, 0x34 bytes, "fwSource tab". Read when a race loads, freed after it. [limit] 16, more are left out.
namespace decomp_lang::firework_source {
constexpr int32_t kSize = 0x34, kPlace = 4, kDirection = 0x10;     // "loc", "dir": 3 floats each
inline I32 sources() { return i32(0x3DC104); }                     // [pointer]
inline I32 count() { return i32(0x3DC108); }
inline I32 effect(int32_t self) { return i32(self); }              // [pointer] firework_effect
inline I32 colour(int32_t self) { return i32(self + 0x1C); }       // "color": [packed] blue, green, red, 255
inline I32 trigger(int32_t self) { return i32(self + 0x20); }      // "trigger": 0 = when the scene is in state 3, 1 or 2 = only by command
inline F32 delay(int32_t self) { return f32(self + 0x24); }        // "delay": seconds after that
inline F32 started(int32_t self) { return f32(self + 0x28); }      // scene time
inline F32 smoke_due(int32_t self) { return f32(self + 0x2C); }    // at 1 the next puff
constexpr int32_t kState = 0x30;                                   // 16 bits: 0 waits for the trigger, 1 for the delay, 2 runs
}  // namespace decomp_lang::firework_source

// An effect: up to four lists set off one after another, and smoke. [limit] 8 effects
namespace decomp_lang::firework_effect {
constexpr int32_t kLists = 0x10, kListSize = 0x10, kSmoke = 0x5C;  // [limit] 4 lists; name in the first 0x10
inline I32 list_count(int32_t self) { return i32(self + 0x50); }
inline F32 lifetime(int32_t self) { return f32(self + 0x54); }     // "lifetime": seconds, more than 0
inline I32 has_smoke(int32_t self) { return i32(self + 0x58); }    // "smoke" is there
}  // namespace decomp_lang::firework_effect

// One of those four.
namespace decomp_lang::firework_step {
inline I32 list(int32_t self) { return i32(self); }                // [pointer] firework_entry
inline F32 speed(int32_t self) { return f32(self + 4); }           // times the direction of the source
inline F32 first(int32_t self) { return f32(self + 8); }           // seconds after the start
inline F32 every(int32_t self) { return f32(self + 0xC); }         // seconds between two
}  // namespace decomp_lang::firework_step

// An entry of a list ("list"): which system bursts, in which colour.
namespace decomp_lang::firework_entry {
inline I32 system(int32_t self) { return i32(self); }              // [pointer] "system"
inline I32 colour(int32_t self) { return i32(self + 4); }          // "color"
inline I32 has_colour(int32_t self) { return i32(self + 8); }      // as the port reads it: 0 = take the source's colour
inline I32 next(int32_t self) { return i32(self + 0xC); }          // [pointer]
}  // namespace decomp_lang::firework_entry

namespace decomp_lang::firework_files {
inline I32 shared() { return i32(0x3DC114); }                      // [pointer] file with the names every track can use
inline I32 of_track() { return i32(0x3DC118); }                    // [pointer] the track's own file, 0 = none
inline I32 spewer_count() { return i32(0x3DC0D8); }               
inline I32 spewers() { return i32(0x3DC0D4); }                     // [pointer] [limit] 4
inline I32 system_count() { return i32(0x3DC0E4); }               
inline I32 systems() { return i32(0x3DC0E0); }                     // [pointer] [limit] 8
inline I32 lists() { return i32(0x3DC0EC); }                       // [pointer] [limit] 8
inline I32 list_count() { return i32(0x3DC0F0); }                 
inline I32 effects() { return i32(0x3DC0F8); }                     // [pointer] [limit] 8
inline I32 effect_count() { return i32(0x3DC0FC); }               
inline I32 node_pool() { return i32(0x3DC120); }                   // [pointer] pool that grows when empty, 0x10 bytes each
inline I32 nodes_in_use() { return i32(0x3DC124); }
}  // namespace decomp_lang::firework_files

// Sparks that draw a line behind them, 0x74 bytes, made by FireworkTrailsInit from two entries of the file: the spark (+4) and its line (+0x3C).
namespace decomp_lang::firework_trails {
inline I32 max_count(int32_t self) { return i32(self + 0x4); }         // sparks
inline I32 per_spew(int32_t self) { return i32(self + 0x8); }          // new ones at a time
inline F32 life(int32_t self) { return f32(self + 0xC); }              // seconds
inline F32 gravity(int32_t self) { return f32(self + 0x1C); }          // metres per second squared (9.81 x the file)
inline F32 drag(int32_t self) { return f32(self + 0x20); }
inline F32 radius(int32_t self) { return f32(self + 0x24); }
inline F32 alpha_ramp(int32_t self) { return f32(self + 0x28); }       // per second
inline F32 alpha_constant(int32_t self) { return f32(self + 0x2C); }
inline I32 texture(int32_t self) { return i32(self + 0x30); }
inline I32 sparks(int32_t self) { return i32(self + 0x34); }           // [pointer] 0x24 bytes each: place, velocity, birth
inline I32 spark_count(int32_t self) { return i32(self + 0x38); }
inline I32 line_max_count(int32_t self) { return i32(self + 0x3C); }   // points
inline F32 line_life(int32_t self) { return f32(self + 0x40); }        // seconds
inline F32 line_step(int32_t self) { return f32(self + 0x44); }        // seconds between two points
inline F32 line_gravity(int32_t self) { return f32(self + 0x48); }
inline F32 line_drag(int32_t self) { return f32(self + 0x4C); }
inline I32 line_texture(int32_t self) { return i32(self + 0x5C); }
inline I32 points(int32_t self) { return i32(self + 0x60); }           // [pointer] 0x14 bytes each: place, birth, next
inline I32 free_point(int32_t self) { return i32(self + 0x64); }       // [pointer]
inline I32 lines(int32_t self) { return i32(self + 0x68); }            // [pointer] first point per spark
inline I32 ended_lines(int32_t self) { return i32(self + 0x6C); }      // [pointer] 0x24 bytes each: lines whose spark is gone
inline I32 ended_line_count(int32_t self) { return i32(self + 0x70); }
}  // namespace decomp_lang::firework_trails
