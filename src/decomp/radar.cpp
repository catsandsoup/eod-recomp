// The radar: the track picture turned under the car, and an icon for everybody in reach.
// Only in the town of a Career: HomeMaster makes it (0x16EF58) and draws it (0x170B30); races have none. It reads the place and the direction of the
// car and a list of places (x, y, z, kind; 16 bytes each), writes nothing, and draws two pictures: the map turned under the car, and one icon per
// place from a sheet of 4 x 2. A place out of reach sits at the edge, in its direction.
// Limits: 8 kinds of icon; any count of places.
// Files: radarmap.tex, radaricn.tex.
// Memory it takes, bytes: "radarmap" 8.
// State: 0x4DDCA0.
// Called by: tutorial.
// Native code around it: hle_hud.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
//
// It belongs to the Career town, the only part of the game that has one; no race ever calls it. HomeMaster (0x16EF58)
// makes it, 0x170B30 draws it once per screen: 100 x 100, 60 from the right edge, top at height - 70 (y points up). The
// places are the middles of the town's boundaries, in this order: home, malt shop, road out, scrapyard, paint shop,
// gate 1, gate 2, Pete's. The last three depend on how far the Career is (0x2E27F8(0); HomeMaster +0xBFC is 5 or 8).
//   radar, 8 bytes: +0 radarmap.tex, +4 radaricn.tex (8 icons, 4 across and 2 down; icon 0 is the player)
//   car: 3 rows of 3 and a place: forward at +0x18, place at +0x24; the ground plane is x and z
//   place, 16 bytes: x, y, z and a letter (H M T J P G ?) nobody draws
// All settings are the constants below; there is no file.
#include "port.h"
#include "layout/radar.h"

extern "C" {
void f_00119290(void), f_0012E870(void), f_00294D40(void), f_00297298(void), f_002972C0(void), f_00297A00(void), f_0034DB70(void);
void f_0034F888(void), f_0034F928(void), f_00355290(void), f_00382228(void), f_003A5FD0(void);
}

using namespace decomp_lang;

constexpr float kReach = 400.0f;              // from the car to the edge, in metres
constexpr float kOneOverReach = 0.0025f;
constexpr float kOneOverMap = 0.0007142857f;  // the picture shows 1400 m, the world's zero in its middle
constexpr float kIconHalf = 9.0f;
constexpr int32_t kTwoTriangles = 0x42E598;   // corners 0 1 3 and 0 3 2, six u16
constexpr int32_t kIconOfPlace = 0x42E5B0;    // eight int: 5 3 4 1 2 7 7 6
constexpr int32_t kCornerSize = 0x20;

// MinimapDraw(radar, car, places, count, left, top, width, height)
static void decomp_00381D40(void) {
    Frame frame(0x1F0);
    const int32_t radar = arg(0), car = arg(1), places = arg(2), count = arg(3);
    const Num left = arg_f(0), top = arg_f(1), width = arg_f(2), height = arg_f(3);
    const int32_t layer = call(f_00294D40, 0x381DB0);

    // The car's directions on the ground, both 1 long: what is ahead of it points up on the radar.
    const Num shrink = rsqrt(1.0f, f32(car + 0x18) * f32(car + 0x18) + f32(car + 0x20) * f32(car + 0x20));
    const Num ahead_x = f32(car + 0x18) * shrink, ahead_z = f32(car + 0x20) * shrink;
    const Num right_x = ahead_z, right_z = 0.0f - ahead_x;
    const Num car_x = f32(car + 0x24), car_z = f32(car + 0x2C);

    // The four corners: top left, top right, bottom left, bottom right.
    const int32_t white = call(f_00297A00, 0x381E70, -1);  // faded like the rest of the screen
    const int32_t corners = frame.sp + 0x30, triangles = frame.sp + 0xB0;
    for (int32_t i = 0; i < 4; ++i) {
        const bool at_right = i & 1, at_bottom = i & 2;
        const Num to_right = at_right ? kReach : -kReach, to_front = at_bottom ? -kReach : kReach;
        const Num x = to_right * right_x + to_front * ahead_x + car_x;
        const Num z = to_right * right_z + to_front * ahead_z + car_z;
        call(f_00297298, 0x381F90, corners + i * kCornerSize, white, at_right ? left + width : left, at_bottom ? top - height : top, Num(0.0f),
             Num(x * kOneOverMap + 0.5f), Num(1.0f - z * kOneOverMap + 0.5f));
    }
    u64(triangles) = u64(kTwoTriangles);
    i32(triangles + 8) = i32(kTwoTriangles + 8);
    call(f_0034F928, 0x381FD4, radar::track_picture(radar), layer);
    call(f_0034DB70, 0x381FE8, corners, kKeep, triangles, 6);
    call(f_0034F888, 0x381FF0);

    const Num half = width * 0.5f;  // of the width both ways, so the radar has to be square
    const Num middle_x = left + half, middle_y = top - height * 0.5f;
    for (int32_t i = 0; i < count; ++i) {
        const Num x = radar_place::x(places + i * radar_place::kSize) - car_x, z = radar_place::z(places + i * radar_place::kSize) - car_z;
        Num across = (x * right_x + z * right_z) * kOneOverReach;
        Num up = (x * ahead_x + z * ahead_z) * kOneOverReach;
        const Num far = max(abs(up), abs(across));
        if (1.0f < far) {  // out of reach: it waits at the edge, in its direction
            const Num back = 1.0f / far;
            across = across * back;
            up = up * back;
        }
        call(f_00382228, 0x382144, radar::icons(radar), i, Num(middle_x + across * half), Num(middle_y + up * half), Num(kIconHalf));
    }
    // The player, always in the middle and pointing up.
    call(f_002972C0, 0x38218C, radar::icons(radar), Num(middle_x - kIconHalf), Num(middle_y + kIconHalf), Num(kIconHalf * 2.0f), Num(kIconHalf * 2.0f),
         Num(0.0f), Num(0.0f), Num(0.25f), Num(0.5f));
}
DECOMP_PORT_INSIDE(00381D40, kDiffNoResult)

// One icon by itself, for the directions a place gives (0x383FC8): (radar, place, x, y, size)
// RadarDrawIconAt
static void decomp_003821E0(void) {
    const int32_t radar = arg(0), place = arg(1);
    const Num x = arg_f(0), y = arg_f(1), size = arg_f(2);
    return tail(f_00382228, radar::icons(radar), place, x, y, Num(size * 0.5f));
}
DECOMP_PORT(003821E0, kDiffNoResult)

// Start of the program: a list and a number nothing else of the radar reads.
// RadarStaticInit
static void decomp_003821F8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x38220C, 0x4DDCA8);
    i32(0x4DDCA0) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(003821F8, 0)

// MinimapDrawIcon(icons, place, x, y, half its size)
static void decomp_00382228(void) {
    Frame frame(0x30);
    const int32_t icons = arg(0), place = arg(1);
    const Num x = arg_f(0), y = arg_f(1), half = arg_f(2);
    const int32_t icon = static_cast<uint32_t>(place) < 8u ? static_cast<int32_t>(i32(kIconOfPlace + place * 4)) : 0;
    const int32_t row = icon / 4;
    const Num u = to_float(icon - row * 4) * 0.25f, v = to_float(row) * 0.5f, size = half + half;
    call(f_002972C0, 0x382300, icons, Num(x - half), Num(y + half), size, size, u, v, Num(u + 0.25f), Num(v + 0.5f));
}
DECOMP_PORT_INSIDE(00382228, kDiffNoResult)

// RadarCreate() -> radar
static void decomp_00382310(void) {
    Frame frame(0x20);
    const int32_t radar = call(f_0012E870, 0x38232C, 8, 0x42E568 /* "radarmap" */);
    call(f_003A5FD0, 0x382340, radar, 0, 8);
    radar::track_picture(radar) = call(f_00355290, 0x382350, 0x42E578 /* "radarmap.tex" */, 0);
    radar::icons(radar) = call(f_00355290, 0x382364, 0x42E588 /* "radaricn.tex" */, 0);
    return ret(radar);
}
DECOMP_PORT(00382310, 0)
