// Particles: smoke, dust, fire and sparks as many small pictures. All of it is [show].
#pragma once
#include "../lang.h"

// A system, 0x9C to 0x174 bytes by kind ("... particle system"), made by ParticleSystemMake (0x2F06C0) from settings with a table of
// particles of its own, freed by its owner. 12 kinds; ten of them share these fields.
namespace decomp_lang::particle_system {
constexpr int32_t kMaker = 0x14, kStep = 0x44, kStepSize = 0x3C;
inline I32 methods(int32_t self) { return i32(self); }             // [pointer] of the kind
// ParticleStep (0x2F10D0) gets the address of `lifetime` and reads the 13 numbers from there.
inline I32 type(int32_t self) { return i32(self + 4); }            // 0..0xB, see ParticleSystemMake
inline F32 bursts_per_step(int32_t self) { return f32(self + 8); }   // Spew_rate
inline F32 burst_due(int32_t self) { return f32(self + 0xC); }     // grows by that; at 1 the next Emit makes a burst
inline I32 per_burst(int32_t self) { return i32(self + 0x10); }    // Num_per_spew
inline F32 keeps_speed_x(int32_t self) { return f32(self + 0x14); }  // Velocity_scale: share of the maker's speed a particle starts with
inline F32 keeps_speed_y(int32_t self) { return f32(self + 0x18); }
inline F32 keeps_speed_z(int32_t self) { return f32(self + 0x1C); }
inline F32 spread_x(int32_t self) { return f32(self + 0x20); }     // Random_spread: metres a second, by chance both ways
inline F32 spread_y(int32_t self) { return f32(self + 0x24); }
inline F32 spread_z(int32_t self) { return f32(self + 0x28); }
inline F32 rise(int32_t self) { return f32(self + 0x2C); }         // Upwards_kick: metres a second added
inline F32 turn_chance(int32_t self) { return f32(self + 0x30); }  // Angular_spread: how fast it turns, by chance both ways
inline F32 lifetime(int32_t self) { return f32(self + 0x44); }     // Max_life: seconds
inline F32 fall(int32_t self) { return f32(self + 0x48); }         // Gravity x 9.81: metres a second each second, downwards
inline F32 drift(int32_t self) { return f32(self + 0x4C); }        // Random_drift: metres a second, new by chance for each particle and step
inline F32 drag(int32_t self) { return f32(self + 0x50); }         // Drag: share of the speed lost each second
inline F32 wind(int32_t self) { return f32(self + 0x54); }         // Wind_scalar: metres a second each second, one direction by chance per step
// Four things that change with age in a straight line: value = change x age + first. Alpha and brightness 0..1, size in metres.
inline F32 alpha_change(int32_t self) { return f32(self + 0x58); } // Alpha_ramp / Max_life, per second
inline F32 alpha_first(int32_t self) { return f32(self + 0x5C); }  // Alpha_constant
inline F32 bright_change(int32_t self) { return f32(self + 0x60); }
inline F32 bright_first(int32_t self) { return f32(self + 0x64); }
inline F32 size_change(int32_t self) { return f32(self + 0x68); }
inline F32 size_first(int32_t self) { return f32(self + 0x6C); }
inline F32 turn_change(int32_t self) { return f32(self + 0x70); }
inline F32 turn_first(int32_t self) { return f32(self + 0x74); }
inline I32 texture(int32_t self) { return i32(self + 0x84); }      // -1 = none
inline F32 time(int32_t self) { return f32(self + 0x90); }         // race time of the last step
inline I32 particles(int32_t self) { return i32(self + 0x94); }    // [pointer] "particle tab"
inline I32 count(int32_t self) { return i32(self + 0x98); }        // alive, all at the front of the table
inline I32 room(int32_t self) { return i32(self + 0x9C); }         // [limit] of the table; no room: the particle is not made
}  // namespace decomp_lang::particle_system

// One particle, 0x28 bytes in the ten kinds that share the system above. A dead one is overwritten by the last of the table.
namespace decomp_lang::particle {
constexpr int32_t kSize = 0x28;
inline F32 x(int32_t self) { return f32(self); }                   // metres in the world
inline F32 y(int32_t self) { return f32(self + 4); }
inline F32 z(int32_t self) { return f32(self + 8); }
inline F32 speed_x(int32_t self) { return f32(self + 0xC); }       // metres a second
inline F32 speed_y(int32_t self) { return f32(self + 0x10); }
inline F32 speed_z(int32_t self) { return f32(self + 0x14); }
inline F32 born(int32_t self) { return f32(self + 0x18); }         // race time
inline U8 look(int32_t self) { return u8(self + 0x1C); }           // 0..3 which corner of the picture is first
inline U8 alpha(int32_t self) { return u8(self + 0x1D); }          // 0..255
inline U8 brightness(int32_t self) { return u8(self + 0x1E); }     // 0..255
inline F32 turn_speed(int32_t self) { return f32(self + 0x20); }   // radians a second, times a number that changes with age
inline F32 turn(int32_t self) { return f32(self + 0x24); }         // radians, 0..2 pi
}  // namespace decomp_lang::particle

// How a system behaves, 0x80 bytes, read from a .val file by ParticleSettingsRead (0x2F01F8) under the names given here; no owner, it is
// copied into the system by SetSettings and given back by GetSettings. [disc: the names, not the layout]
namespace decomp_lang::particle_settings {
constexpr int32_t kSize = 0x80;
inline I32 most(int32_t self) { return i32(self); }                // Max_particles: size of the table
inline F32 lifetime(int32_t self) { return f32(self + 4); }        // Max_life
inline F32 rate(int32_t self) { return f32(self + 8); }            // Spew_rate
inline I32 per_burst(int32_t self) { return i32(self + 0xC); }     // Num_per_spew
inline I32 type(int32_t self) { return i32(self + 0x10); }         // Type, by name from the table at 0x3D9498
inline F32 shading(int32_t self) { return f32(self + 0x14); }      // Shading
inline F32 rise(int32_t self) { return f32(self + 0x30); }         // Upwards_kick
inline F32 turn_chance(int32_t self) { return f32(self + 0x34); }  // Angular_spread
inline F32 gravity(int32_t self) { return f32(self + 0x38); }      // Gravity, 1 = the real one
inline F32 drag(int32_t self) { return f32(self + 0x3C); }         // Drag
inline F32 drift(int32_t self) { return f32(self + 0x40); }        // Random_drift
inline F32 wind(int32_t self) { return f32(self + 0x44); }         // Wind_scalar
inline F32 size_ramp(int32_t self) { return f32(self + 0x48); }    // Size_ramp
inline F32 size_first(int32_t self) { return f32(self + 0x4C); }   // Size_constant
inline F32 alpha_ramp(int32_t self) { return f32(self + 0x50); }
inline F32 alpha_first(int32_t self) { return f32(self + 0x54); }
inline F32 bright_ramp(int32_t self) { return f32(self + 0x58); }
inline F32 bright_first(int32_t self) { return f32(self + 0x5C); }
inline F32 turn_ramp(int32_t self) { return f32(self + 0x60); }
inline F32 turn_first(int32_t self) { return f32(self + 0x64); }
}  // namespace decomp_lang::particle_settings

namespace decomp_lang::particle_lists {
inline I32 generic_count() { return i32(0x3D94D4); }               // systems read from trkefx.val; [limit] 8, 0x18 bytes each at 0x4AE6C8
inline I32 fading() { return i32(0x3D94D8); }                      // [pointer] the one system weather, exhausts and fireworks smoke share
inline I32 queued() { return i32(0x3D94E0); }                      // systems waiting to be drawn this view; [limit] 16
}  // namespace decomp_lang::particle_lists
