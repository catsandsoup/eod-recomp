// The view: camera, projection, viewport and drawing options. One of each, always there; a view of split-screen is drawn after
// setting them again. Set up by ViewBegin (0x34D458) when the graphics start. How to use these files: docs/MEMORY_LAYOUT.md.
// Units: metres, radians, pixels. Everything here is [show].
// Copied as a whole (u64 cells, not through the accessors): the camera's 48 bytes, by CameraCopy, CameraSet and FlatViewBegin, and into
// the drawing unit's own copy at 0x3E57A8; the drawing options with chip bits and blend mode (12 bytes), by DrawStatePush and DrawStatePop.
#pragma once
#include "../lang.h"

namespace decomp_lang::view {
// Camera: three directions one long, and its place. A point p is seen at (across . d, up . d, ahead . d) with d = p - place.
constexpr int32_t kCamera = 0x4CD2F8, kCameraSize = 48;
inline F32 across_x() { return f32(0x4CD2F8); }
inline F32 across_y() { return f32(0x4CD2FC); }
inline F32 across_z() { return f32(0x4CD300); }
inline F32 up_x() { return f32(0x4CD304); }
inline F32 up_y() { return f32(0x4CD308); }
inline F32 up_z() { return f32(0x4CD30C); }
inline F32 ahead_x() { return f32(0x4CD310); }
inline F32 ahead_y() { return f32(0x4CD314); }
inline F32 ahead_z() { return f32(0x4CD318); }
inline F32 camera_x() { return f32(0x4CD31C); }
inline F32 camera_y() { return f32(0x4CD320); }
inline F32 camera_z() { return f32(0x4CD324); }
constexpr int32_t kCameraBeforeFlat = 0x4CD328;         // copy kept while flat drawing goes on
inline I32 flat() { return i32(0x4CD364); }             // 1 while flat drawing goes on: pixels instead of metres

// Projection. Written by SetProjection (0x34E530).
inline F32 scale_x() { return f32(0x4CD368); }          // pixels per (across / ahead)
inline F32 scale_y() { return f32(0x4CD36C); }          // the same for up; negative, because rows count downwards
inline F32 near_plane() { return f32(0x4CD370); }
inline F32 far_plane() { return f32(0x4CD374); }
inline F32 half_width() { return f32(0x4CD378); }       // of the picture at distance 1: tangent of half the field of view
inline F32 half_angle_sine() { return f32(0x4CD37C); }
inline F32 side_per_radius() { return f32(0x4CD380); }  // how far a ball of radius 1 reaches over a side plane: 1 / cosine of half the field of view
inline F32 clip_per_side() { return f32(0x4CD384); }    // the same for the wider planes at 6.3984 pictures, up to which the chip clips by itself
inline F32 near_before() { return f32(0x4CD480); }      // kept by ScaleDepthRange for RestoreDepthRange
inline F32 far_before() { return f32(0x4CD484); }
inline F32 field_of_view() { return f32(0x4CD488); }    // as asked for, before the widening for a wide screen
inline F32 detail_scale() { return f32(0x3DD638); }     // half_width / tangent(0.8508): 1 at the usual field of view; far detail is chosen by it
inline F32 half_width_copy() { return f32(0x3DD670); }  // written with half_width

// Viewport, pixels. Written by ViewportSet (0x34D8A0).
inline I32 viewport_x() { return i32(0x4CD388); }
inline I32 viewport_y() { return i32(0x4CD38C); }
inline I32 viewport_width() { return i32(0x4CD390); }
inline I32 viewport_height() { return i32(0x4CD394); }

// Drawing options.
inline I32 chip_bits() { return i32(0x4CD398); }        // [packed] the same for the chip: 8 fog, 0x40 depth test, 0x80 depth write, 1 blending; unknown: 0x1000 0x100 0x400 0x800 2
inline I32 options() { return i32(0x4CD39C); }          // [packed] by option: 2 fog, 4 depth test, 8 depth write, 0x80 blending; 0x10 0x20 0x100 0x200 0x400 unknown
inline I32 blend_mode() { return i32(0x4CD3A0); }       // 0 laid over by alpha, else added (BlendSelect 0x3654E0); at 1 fog is left out too
inline I32 kept_count() { return i32(0x4CD3A4); }       // [limit] of kept options; the room has 16 of 12 bytes, up to 0x4CD468; nothing checks it
constexpr int32_t kKept = 0x4CD3A8;
inline I32 stage() { return i32(0x4CD468); }            // 0 no scene, 1 in a scene, 2 a texture is set, 3 flat with a texture
inline I32 exact_shape() { return i32(0x4CD474); }      // 1: draws into a texture or black bars, so no widening for a wide screen

// Shape of the screen. Setting display_type (0x4286E0) of set 1.
inline I32 display_type() { return i32(0x3DD660); }     // 0 normal, 1 widescreen, 2 letterbox [save]
inline I32 is_widescreen() { return i32(0x3DD64C); }
inline I32 is_letterbox() { return i32(0x3DD650); }
inline F32 width_shown() { return f32(0x3DD658); }      // part of the width that is used, 1 = all
inline F32 height_shown() { return f32(0x3DD65C); }
inline F32 clear_red() { return f32(0x3DD63C); }        // 0..1, what an empty picture is filled with
inline F32 clear_green() { return f32(0x3DD640); }
inline F32 clear_blue() { return f32(0x3DD644); }
inline I32 screen_width() { return i32(0x3DC978); }     // pixels, of the whole picture
inline I32 screen_height() { return i32(0x3DC97C); }
}  // namespace decomp_lang::view

// A strip of triangles kept and drawn again (DrawListCreate 0x34F188), 24 bytes, from a pool that grows by 16.
namespace decomp_lang::draw_list {
inline I32 pool() { return i32(0x3DD668); }             // [pointer]
inline I32 alive() { return i32(0x3DD66C); }            // the pool goes with the last one
inline I32 packets(int32_t self) { return i32(self); }  // [pointer] the chip's list (0x364930)
inline F32 ball_x(int32_t self) { return f32(self + 4); }  // the ball around every corner added, metres
inline F32 ball_y(int32_t self) { return f32(self + 8); }
inline F32 ball_z(int32_t self) { return f32(self + 0xC); }
inline F32 ball_radius(int32_t self) { return f32(self + 0x10); }
inline I32 count(int32_t self) { return i32(self + 0x14); }  // corners
}  // namespace decomp_lang::draw_list
