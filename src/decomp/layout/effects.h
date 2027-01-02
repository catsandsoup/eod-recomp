// Effects of a race: what they know of each car, and the marks on the road. All of it is [show].
#pragma once
#include "../lang.h"

// Per car a copy of what effects need, 0x120 bytes, "EfxCarInfo tab". Made by EfxCarsBegin (0x2E75C0) for the race's cars, filled each step
// by EfxCarsUpdate (0x2E7748) from the car's body (CHILD 1's layout), freed by EfxCarsEnd. Get one with EfxCarInfo (0x2E8768): up to 56
// cars the original kept the table in fast memory (0x70000000) during a step, which is why it is copied back whole at the end.
namespace decomp_lang::efx_car {
constexpr int32_t kSize = 0x120, kWheels = 0x68, kWheelSize = 0x2C;
inline I32 count() { return i32(0x3D9428); }
inline I32 racer_count() { return i32(0x3D9424); }     // the rest are parked or props and only keep a place that is never filled
inline I32 is_in_fast_memory() { return i32(0x3D942C); }
constexpr int32_t kTurn = 0;                           // 9 floats: right, up, ahead of the car
inline F32 x(int32_t self) { return f32(self + 0x24); }    // metres in the world
inline F32 y(int32_t self) { return f32(self + 0x28); }
inline F32 z(int32_t self) { return f32(self + 0x2C); }
inline F32 speed_x(int32_t self) { return f32(self + 0x34); }  // metres a second
inline F32 speed_y(int32_t self) { return f32(self + 0x38); }
inline F32 speed_z(int32_t self) { return f32(self + 0x3C); }
inline F32 heading_x(int32_t self) { return f32(self + 0x40); }  // that, 1 long; 0 when it stands
inline F32 heading_y(int32_t self) { return f32(self + 0x44); }
inline F32 heading_z(int32_t self) { return f32(self + 0x48); }
inline I32 state(int32_t self) { return i32(self + 0x60); }      // [packed] 1 the car takes part, 2 every wheel is on the ground
}  // namespace decomp_lang::efx_car

// A wheel in it, 0x2C bytes, four after each other.
namespace decomp_lang::efx_wheel {
inline F32 x(int32_t self) { return f32(self); }               // where it touches, seen from the car
inline F32 y(int32_t self) { return f32(self + 4); }
inline F32 z(int32_t self) { return f32(self + 8); }
inline F32 ground_x(int32_t self) { return f32(self + 0xC); }  // which way the ground faces there
inline F32 ground_y(int32_t self) { return f32(self + 0x10); }
inline F32 ground_z(int32_t self) { return f32(self + 0x14); }
inline I32 state(int32_t self) { return i32(self + 0x20); }    // [packed] 1 it slides
inline I32 is_down(int32_t self) { return i32(self + 0x24); }  // touches the ground
}  // namespace decomp_lang::efx_wheel

// Per kind of car in the race where smoke comes out, 0x28 bytes, "efx car tab" (0x3D943C). Read from <car>.car/efx.val by EfxReadModels.
namespace decomp_lang::efx_model {
constexpr int32_t kSize = 0x28, kExhausts = 4;                 // [limit] 8, 4 bytes each: the point on the car model it names
inline I32 settings(int32_t self) { return i32(self); }        // [pointer] the file, 0 = has none
inline I32 exhaust_count(int32_t self) { return i32(self + 0x24); }
}  // namespace decomp_lang::efx_model

// Skid marks: one ring of pieces for all cars, 0x60 bytes each, "skid tab". [limit] 192; a new one takes the oldest, and a piece is
// forgotten after 20 s. Each step a mark keeps 0.9975 of its strength.
namespace decomp_lang::skid_mark {
constexpr int32_t kSize = 0x60, kCount = 0xC0;
inline I32 marks() { return i32(0x3D9480); }                   // [pointer]
inline I32 by_wheel() { return i32(0x3D9484); }                // [pointer] 12 bytes per wheel: the two pieces it draws on now
inline I32 oldest() { return i32(0x4AE6B0); }                  // -1 = none
inline I32 newest() { return i32(0x4AE6B4); }
constexpr int32_t kPlace = 0, kSide = 0x10, kAlong = 0x20, kPlaceEnd = 0x30, kSideEnd = 0x40;  // 3 floats each; side = half its width
inline F32 half_length(int32_t self) { return f32(self + 0x2C); }    // metres
inline F32 strength(int32_t self) { return f32(self + 0x1C); }       // 0..1, first end
inline F32 time(int32_t self) { return f32(self + 0x3C); }           // race time it was made
inline F32 strength_end(int32_t self) { return f32(self + 0x4C); }   // 0..1, other end
}  // namespace decomp_lang::skid_mark

namespace decomp_lang::sparks {
inline I32 short_sparks() { return i32(0x3D946C); }                // [pointer] particle_system
inline I32 long_sparks() { return i32(0x3D9470); }                 // [pointer]
inline I32 feathers() { return i32(0x3D9474); }                    // [pointer] made at the first hit that needs them
inline I32 debris() { return i32(0x3D9478); }                      // [pointer] the bits of car thrown off at a hit
}  // namespace decomp_lang::sparks

namespace decomp_lang::fire_managers {
inline I32 ground() { return i32(0x3DC080); }                      // [pointer] GroundFireMan, 4 places at once
inline I32 glow() { return i32(0x3DC084); }                        // [pointer] FireBaseMan: the glow on the ground under a fire
inline I32 objects() { return i32(0x3DC094); }                     // [pointer] things that can burn, 256
inline I32 engines() { return i32(0x3DC088); }                     // [pointer] EngineFireMan
inline I32 car_fires() { return i32(0x3DC090); }                   // [pointer] FuelLeakMan
inline I32 exhaust_torches() { return i32(0x3DC098); }             // [pointer]
}  // namespace decomp_lang::fire_managers

namespace decomp_lang::static_shadows {
inline I32 shadows() { return i32(0x3DC05C); }                     // [pointer] 0x40 bytes each, "static shadows"; [limit] 512
inline I32 count() { return i32(0x3DC060); }                      
}  // namespace decomp_lang::static_shadows

namespace decomp_lang::car_lights {
#ifdef DECOMP_PARITY_TEST
constexpr int32_t kMaxSets = 10;
constexpr int32_t kMaxOnScreen = 8;
#else
constexpr int32_t kMaxSets = 128;      // lifted from retail 10
constexpr int32_t kMaxOnScreen = 64;   // lifted from retail 8
#endif
inline I32 set_count() { return i32(0x3DBFCC); }                   // kinds of car with lights read so far
inline I32 on_screen_count() { return i32(0x3DBFD0); }             // lights drawn on the screen this picture
#ifndef DECOMP_PARITY_TEST
inline int32_t g_extra_set_ptr[kMaxSets] = {};
inline int32_t g_extra_set_car[kMaxSets] = {};
inline int32_t g_extra_on_screen[kMaxOnScreen] = {};
#endif
inline int32_t get_set_ptr(int32_t idx) {
#ifndef DECOMP_PARITY_TEST
    if (idx >= 10) return (idx < kMaxSets) ? g_extra_set_ptr[idx] : 0;
#endif
    return i32(idx * 8 + 0x3DBFD8);
}
inline int32_t get_set_car(int32_t idx) {
#ifndef DECOMP_PARITY_TEST
    if (idx >= 10) return (idx < kMaxSets) ? g_extra_set_car[idx] : 0;
#endif
    return i32(idx * 8 + 0x3DBFD8 + 4);
}
inline void set_set_entry(int32_t idx, int32_t ptr, int32_t car) {
#ifndef DECOMP_PARITY_TEST
    if (idx >= 10) {
        if (idx < kMaxSets) { g_extra_set_ptr[idx] = ptr; g_extra_set_car[idx] = car; }
        return;
    }
#endif
    i32(idx * 8 + 0x3DBFD8) = ptr;
    i32(idx * 8 + 0x3DBFD8 + 4) = car;
}
inline void clear_extra_sets() {
#ifndef DECOMP_PARITY_TEST
    for (int32_t i = 10; i < kMaxSets; ++i) { g_extra_set_ptr[i] = 0; g_extra_set_car[i] = 0; }
#endif
}
inline int32_t get_on_screen(int32_t idx) {
#ifndef DECOMP_PARITY_TEST
    if (idx >= 8) return (idx < kMaxOnScreen) ? g_extra_on_screen[idx] : 0;
#endif
    return i32(idx * 4 + 0x3DC028);
}
inline void set_on_screen(int32_t idx, int32_t ptr) {
#ifndef DECOMP_PARITY_TEST
    if (idx >= 8) {
        if (idx < kMaxOnScreen) g_extra_on_screen[idx] = ptr;
        return;
    }
#endif
    i32(idx * 4 + 0x3DC028) = ptr;
}
inline void clear_extra_on_screen() {
#ifndef DECOMP_PARITY_TEST
    for (int32_t i = 8; i < kMaxOnScreen; ++i) g_extra_on_screen[i] = 0;
#endif
}
}  // namespace decomp_lang::car_lights

namespace decomp_lang::car_flags {
inline I32 poles() { return i32(0x3DC1B0); }                       // [pointer] 0x30 bytes per car
inline I32 models() { return i32(0x3DC1AC); }                      // [pointer] 0x38 bytes per flag
inline I32 model_count() { return i32(0x3DC1B4); }                
}  // namespace decomp_lang::car_flags

namespace decomp_lang::flares {
inline I32 waiting() { return i32(0x3D94F0); }                     // flares in the list to draw at the end of this view
}  // namespace decomp_lang::flares

namespace decomp_lang::track_effects {
constexpr int32_t kInlineCap = 0x18;                               // 24 inline in 0x4AEFE8 + host overflow
inline I32 count() { return i32(0x3DC164); }                       // inline count in 0x4AEFE8
}  // namespace decomp_lang::track_effects

namespace decomp_lang::flipbooks {
inline I32 first() { return i32(0x3DC048); }                       // [pointer] books in use, linked at +0x20; users at +0x28
}  // namespace decomp_lang::flipbooks

namespace decomp_lang::shadow_casters {
inline I32 count() { return i32(0x3DC058); }                       // in the list at 0x4AE988; [limit] 384
}  // namespace decomp_lang::shadow_casters

namespace decomp_lang::efx_lists {
inline I32 models() { return i32(0x3D943C); }                      // [pointer] efx_model, one per kind of car
inline I32 cars() { return i32(0x3D9420); }                        // [pointer] efx_car, one per car
}  // namespace decomp_lang::efx_lists

namespace decomp_lang::ground_light {
inline I32 count() { return i32(0x3DC18C); }                       // entries read by GroundLightRead
}  // namespace decomp_lang::ground_light
