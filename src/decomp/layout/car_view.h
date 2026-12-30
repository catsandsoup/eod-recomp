// The car that turns on a page: menus, dealer, Paint shop, results. [show]
#pragma once
#include "../lang.h"

// 0x524 bytes, "CarModelViewer", made by CarViewInit (0x2B1E78) inside a page or a list of choices; CarViewClose gives the model back.
// One per car on the page (4 players: 4). It holds one car model at a time and up to 6 parts of a driver.
namespace decomp_lang::car_view {
inline I32 methods(int32_t self) { return i32(self + 0x14); }          // [pointer]
inline I32 target(int32_t self) { return i32(self + 0x18); }           // where the camera goes next: 0 or another place; CarViewCameraFinish takes the place for it
inline I32 choice(int32_t self) { return i32(self + 0x1C); }           // [pointer] the number of the car shown, a row of the list
inline I32 car_count(int32_t self) { return i32(self + 0x20); }        // cars in the list
inline I32 cars(int32_t self) { return i32(self + 0x24); }             // [pointer] chassis number of each
inline I32 use(int32_t self) { return i32(self + 0x28); }              // which page: 0..9; 2 and 4 have a moving camera, 5 and 9 take the car of the first player
inline F32 size(int32_t self) { return f32(self + 0x38); }             // 1 = full
inline F32 turn_speed(int32_t self) { return f32(self + 0x3C); }       // radians per second
inline F32 turn(int32_t self) { return f32(self + 0x40); }             // radians
inline I32 model(int32_t self) { return i32(self + 0x44); }            // handle, -1 = none
inline I32 front_wheels(int32_t self) { return i32(self + 0x70); }     // [pointer] wheels for this car
inline I32 rear_wheels(int32_t self) { return i32(self + 0x74); }      // [pointer]
inline F32 wheelbase(int32_t self) { return f32(self + 0x78); }        // metres, from physics.val in inches
inline F32 front_track(int32_t self) { return f32(self + 0x7C); }      // metres
inline F32 rear_track(int32_t self) { return f32(self + 0x80); }       // metres
inline F32 rear_wheel_height(int32_t self) { return f32(self + 0x84); } // metres: tire radius less the ride height
inline F32 rear_ride(int32_t self) { return f32(self + 0x88); }        // metres
inline I32 is_held_still(int32_t self) { return i32(self + 0xA0); }    // 1: does not turn by itself
inline F32 light_x(int32_t self) { return f32(self + 0xA4); }          // direction of the light, length 1
inline F32 light_y(int32_t self) { return f32(self + 0xA8); }
inline F32 light_z(int32_t self) { return f32(self + 0xAC); }
inline F32 x(int32_t self) { return f32(self + 0xD4); }                // the car, seen from the camera; three rows of its rotation before it at +0xB0
inline F32 y(int32_t self) { return f32(self + 0xD8); }
inline F32 z(int32_t self) { return f32(self + 0xDC); }
inline F32 move_share(int32_t self) { return f32(self + 0x160); }      // 0..1 of the way between two places of the camera; 1 = there
inline I32 is_on(int32_t self) { return i32(self + 0x1AC); }           // 0: nothing is drawn
inline F32 turn_began(int32_t self) { return f32(self + 0x1D4); }      // UI seconds
inline F32 turn_stopped(int32_t self) { return f32(self + 0x1D8); }    // UI seconds
inline I32 is_stopped(int32_t self) { return i32(self + 0x1DC); }      // 1: CarViewSpinStop
inline I32 is_painted(int32_t self) { return i32(self + 0x504); }      // 1: shows the design of the Paint shop (use 3 and 4)
inline I32 driver_parts(int32_t self) { return i32(self + 0x50C); }    // [pointer] 6 of them, 0 = none; the driver in the seat
}  // namespace decomp_lang::car_view
