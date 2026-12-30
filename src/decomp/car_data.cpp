// What the files of a car say about it: size, weight, springs and wheels.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_001120D8(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_001326F8(void), f_00134D60(void);
void f_00134DD0(void), f_00211150(void), f_002DC000(void), f_002DC658(void), f_00331DF0(void), f_00331E48(void), f_003A5FD0(void);
void f_003A7068(void), f_003A72D8(void), f_003A7C70(void);
}

using namespace decomp_lang;

// LayoutReadBones
static void decomp_002DC000(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r292;
    int32_t v366;
    int32_t v251;
    int32_t v255;
    i32(frame.sp + 0x40) = d;
    if (b == 0) {
        call(f_00331E48, 0x2DC5F8, 0x41E3C8 /* "layout: WARNING: No bone info for car "%s"" */, i32(frame.sp + 0x40), c, d);
        call(f_003A5FD0, 0x2DC608, self + 0x20, 0, 0x20E8);
        i32(self + 0x210C) = 0;
        v255 = call(f_003A5FD0, 0x2DC61C, self + 0x2110, 0, 0x40);
    } else {
        i32(self + 0x1C) = 0;
        i32(self + 0x20) = 0;
        int32_t v23 = 1;
        i32(frame.sp + 0x44) = frame.sp + 0x20;
        for (;;) {
            int32_t v41 = self + v23 * 0x34 + 0x20;
            i32(v41) = v23;
            call(f_003A7068, 0x2DC0AC, frame.sp, 0x41E218 /* "bone_%d" */, v23);
            if (call_at(i32(i32(b) + 0x10), 0x2DC0C0, b, frame.sp) == 0) break;
            int32_t v58 = v23 + 1;
            int32_t v59 = call_at(i32(i32(b) + 8), 0x2DC0DC, b, frame.sp);
            i32(self + 0x1C) = v58;
            int32_t v63 = v59;
            if (c != 0 && call_at(i32(i32(c) + 0x10), 0x2DC100, c, frame.sp) != 0) v63 = call_at(i32(i32(c) + 8), 0x2DC118, c, frame.sp);
            if (v59 == 0) {
                call(f_00331E48, 0x2DC2B0, 0x41E2B8 /* "layout: WARNING: Car "%s" using bad bone info for bone %d" */, i32(frame.sp + 0x40), v23);
                f32(v41 + 4) = -10.0f;
                f32(v41 + 0xC) = -10.0f;
                f32(v41 + 8) = -10.0f;
                f32(v41 + 0x10) = 10.0f;
                f32(v41 + 0x18) = 10.0f;
                f32(v41 + 0x14) = 10.0f;
                i32(v41 + 0x1C) = 0;
                i32(v41 + 0x24) = 0;
                i32(v41 + 0x20) = 0;
                f32(v41 + 0x2C) = 1.0f;
            } else {
                call_at(i32(i32(v63) + 0x34), 0x2DC13C, frame.sp, v63, 0x41E220 /* "travel_min" */);
                int32_t v91 = i32(frame.sp + 8);
                u64(v41 + 4) = u64(frame.sp);
                i32(v41 + 0xC) = v91;
                int32_t v100 = i32(i32(v63) + 0x34);
                f32(v41 + 4) = f32(v41 + 4) * 0.0254f;
                f32(v41 + 8) = f32(v41 + 8) * 0.0254f;
                f32(v41 + 0xC) = f32(v41 + 0xC) * 0.0254f;
                call_at(v100, 0x2DC198, frame.sp, v63, 0x41E230 /* "travel_max" */, v100);
                int32_t v110 = i32(frame.sp + 8);
                u64(v41 + 0x10) = u64(frame.sp);
                i32(v41 + 0x18) = v110;
                int32_t v119 = i32(i32(v63) + 0x34);
                f32(v41 + 0x10) = f32(v41 + 0x10) * 0.0254f;
                f32(v41 + 0x14) = f32(v41 + 0x14) * 0.0254f;
                f32(v41 + 0x18) = f32(v41 + 0x18) * 0.0254f;
                call_at(v119, 0x2DC1F4, frame.sp, v63, 0x41E240 /* "link_center" */, v119);
                int32_t v129 = i32(frame.sp + 8);
                u64(v41 + 0x1C) = u64(frame.sp);
                i32(v41 + 0x24) = v129;
                int32_t v138 = i32(i32(v59) + 0x30);
                f32(v41 + 0x1C) = f32(v41 + 0x1C) * 0.0254f;
                f32(v41 + 0x20) = f32(v41 + 0x20) * 0.0254f;
                f32(v41 + 0x24) = f32(v41 + 0x24) * 0.0254f;
                int32_t v144 = call_at(v138, 0x2DC250, v59, 0x41E250 /* "is_welded" */, 0, v41 + 0x1C);
                int32_t v147 = i32(v59);
                i32(v41 + 0x30) = v144;
                Num r155 = call_f_at(i32(v147 + 0x24), 0x2DC26C, v59, 0x41E260 /* "weakness" */, 0x420000 /* "Allocated:" */);
                int32_t v162 = i32(i32(v59) + 0x28);
                f32(v41 + 0x2C) = r155;
                f32(v41 + 0x28) = call_f_at(v162, 0x2DC294, v59, 0x41E270 /* "dmg_dist" */, Num(0.2032f));
            }
            v23 = v58;
            if (v23 >= 0xA2) break;
        }
        i32(self + 0x210C) = 0;
        int32_t i = 0;
        for (;;) {
            int32_t v184 = i32(b);
            for (;;) {
                int32_t v185 = i;
                ++i;
                int32_t v189 = call_at(i32(v184 + 0xC), 0x2DC354, b, v185);
                if (v189 != 0) {
                    int32_t v377 = call_at(i32(i32(v189) + 8), 0x2DC31C, v189);
                    if (call(f_003A72D8, 0x2DC328, v377, 0x41E2F8 /* "link" */) == 0) {
                        i32(self + 0x210C) = i32(self + 0x210C) + 1;
                        break;
                    }
                    v184 = i32(b);
                } else {
                    int32_t j = 0;
                    i32(self + 0x2108) = call(f_0012E7D0, 0x2DC38C, i32(self + 0x210C) * 0x14, 0x41E300 /* "layout: boneconn" */);
                    i32(self + 0x210C) = 0;
                    for (;;) {
                        int32_t v207 = i32(b);
                        for (;;) {
                            int32_t v208 = j;
                            ++j;
                            int32_t v212 = call_at(i32(v207 + 0xC), 0x2DC4AC, b, v208);
                            if (v212 != 0) {
                                int32_t v298 = call_at(i32(i32(v212) + 8), 0x2DC3A4, v212);
                                if (call(f_003A72D8, 0x2DC3B4, v298, 0x41E2F8 /* "link" */) != 0) {
                                    v207 = i32(b);
                                } else {
                                    int32_t v307 = i32(self + 0x210C);
                                    int32_t v310 = i32(self + 0x2108);
                                    int32_t v313 = v307 * 0x14;
                                    i32(self + 0x210C) = v307 + 1;
                                    int32_t v320 = v310 + v313;
                                    int32_t v321 = call_at(i32(i32(v212) + 0x1C), 0x2DC3F0, v212, 0x41E318, v313, v310);
                                    int32_t v324 = i32(v212);
                                    i32(v320) = v321;
                                    i32(v320 + 4) = call_at(i32(v324 + 0x1C), 0x2DC40C, v212, 0x41E320, 0x420000 /* "Allocated:" */);
                                    Num r341 = call_f_at(i32(i32(v212) + 0x24), 0x2DC428, v212, 0x41E328 /* "linear" */);
                                    int32_t v342 = i32(v212);
                                    f32(v320 + 8) = r341;
                                    Num r349 = call_f_at(i32(v342 + 0x24), 0x2DC440, v212, 0x41E330 /* "planar" */);
                                    int32_t v354 = i32(i32(v212) + 0x28);
                                    f32(v320 + 0xC) = r349;
                                    Num r358 = call_f_at(v354, 0x2DC45C, v212, 0x41E338 /* "pop" */, Num(0.0f));
                                    int32_t v359 = i32(v320);
                                    f32(v320 + 0x10) = r358;
                                    if ((uint32_t)(v359 - 1) >= (uint32_t)0xA1) call(f_00331DF0, 0x2DC478, 0x41E340 /* "layout: link: "i" out of range (%d)" */, v359);
                                    v366 = i32(v320 + 4);
                                    if ((uint32_t)(v366 - 1) >= (uint32_t)0xA1) {
                                        call(f_00331DF0, 0x2DC494, 0x41E340 /* "layout: link: "i" out of range (%d)" */, v366);
                                        break;
                                    }
                                    v207 = i32(b);
                                }
                            } else {
                                int32_t v216 = self + 0x2110;
                                int32_t v218 = i32(frame.sp + 0x44);
                                int32_t v219 = frame.sp;
                                int32_t v223 = 3;
                                for (;;) {
                                    uint64_t v227 = u64(0x41E390);
                                    u64(frame.sp) = u64(0x41E388);
                                    u64(frame.sp + 8) = v227;
                                    call(f_003A7068, 0x2DC514, v218, 0x41E398 /* "wheel_%s" */, i32(v219));
                                    if (call_at(i32(i32(b) + 0x10), 0x2DC528, b, v218) == 0) {
                                        v251 = 0;
                                    } else {
                                        v251 = call_at(i32(i32(b) + 8), 0x2DC540, b, i32(frame.sp + 0x44));
                                    }
                                    v255 = call(f_003A5FD0, 0x2DC55C, v216, 0, 0x10);
                                    if (v251 != 0) {
                                        int32_t v264 = call_at(i32(i32(v251) + 0x1C), 0x2DC578, v251, 0x41E3A8 /* "bone_id" */, 0x420000 /* "Allocated:" */);
                                        int32_t v267 = i32(v251);
                                        i32(v216) = v264;
                                        Num r275 = call_f_at(i32(v267 + 0x28), 0x2DC594, v251, 0x41E3B0 /* "x_scale" */, Num(0.0f));
                                        int32_t v276 = i32(v251);
                                        f32(v216 + 4) = r275;
                                        Num r284 = call_f_at(i32(v276 + 0x28), 0x2DC5B0, v251, 0x41E3B8 /* "y_scale" */, Num(0.0f));
                                        int32_t v285 = i32(v251);
                                        f32(v216 + 8) = r284;
                                        call_at(i32(v285 + 0x28), 0x2DC5CC, v251, 0x41E3C0 /* "z_scale" */, Num(0.0f));
                                        v255 = result();
                                        r292 = result_f();
                                        f32(v216 + 0xC) = r292;
                                    }
                                    v216 += 0x10;
                                    --v223;
                                    v219 += 4;
                                    if (v223 < 0) return ret(v255);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return ret(v255);
}
DECOMP_PORT(002DC000, kDiffNoResult)

// CarLayoutLoad
static void decomp_002DC658(void) {
    Frame frame(0x2F0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v281;
    int32_t v391;
    int32_t v422;
    int32_t v237;
    i32(frame.sp + 0x230) = b;
    i32(frame.sp + 0x234) = i32(frame.sp + 0x230) == 0;
    int32_t v20 = call(f_0012E870, 0x2DC6A8, 0x2480, 0x41E3F8 /* "layout" */);
    i32(frame.sp + 0x240) = v20 + 0x2458;
    int32_t v29 = 0x86;
    for (;;) {
        v29 -= 0x1B;
        if (v29 == -1) {
            int32_t v31 = 2;
            for (;;) {
                --v31;
                if (v31 == -1) {
                    int32_t v35 = 0x1E;
                    for (;;) {
                        --v35;
                        if (v35 == -1) {
                            call(f_003A7068, 0x2DC738, frame.sp, 0x41E400 /* "%s.car/physics.val" */, self);
                            i32(v20 + 0x2450) = call(f_00134DD0, 0x2DC740, frame.sp);
                            call(f_003A7068, 0x2DC758, frame.sp, 0x41E418 /* "%s.car/bone.mvl" */, self);
                            if (call(f_001326F8, 0x2DC760, frame.sp) == 0) call(f_003A7068, 0x2DC778, frame.sp, 0x41E428 /* "%s.car/bone.val" */, self);
                            i32(frame.sp + 0x238) = call(f_00134DD0, 0x2DC780, frame.sp);
                            call(f_003A7068, 0x2DC798, frame.sp + 0x80, 0x41E438 /* "%s.car/bonemod.bvl" */, self);
                            if (call(f_001326F8, 0x2DC7A0, frame.sp + 0x80) == 0) {
                                i32(frame.sp + 0x23C) = 0;
                            } else {
                                i32(frame.sp + 0x23C) = call(f_00134DD0, 0x2DC7B0, frame.sp + 0x80);
                            }
                            call(f_002DC000, 0x2DC7C8, v20, i32(frame.sp + 0x238), i32(frame.sp + 0x23C), self);
                            call(f_003A5FD0, 0x2DC7E0, v20 + 0x2150, 0, 0x300);
                            int32_t v101 = i32(frame.sp + 0x238);
                            int32_t v106 = call_at(i32(i32(v101) + 0x10), 0x2DC7F4, v101, 0x41E450 /* "bounds" */);
                            int32_t v109 = i32(frame.sp + 0x238);
                            if (v106 == 0) {
                                call(f_00331E48, 0x2DC968, 0x41E468 /* "layout: %s has no bounds table" */, self);
                            } else {
                                int32_t v110 = 0;
                                int32_t v112 = v20;
                                int32_t v117 = call_at(i32(i32(v109) + 8), 0x2DC818, i32(frame.sp + 0x238), 0x41E450 /* "bounds" */);
                                for (;;) {
                                    call(f_003A7068, 0x2DC838, frame.sp + 0x100, 0x41E458 /* "min_%d" */, v110, 0x420000 /* "Allocated:" */);
                                    int32_t v130 = v110 + 1;
                                    int32_t v137 = v112 + 0x18;
                                    call_at(i32(i32(v117) + 0x34), 0x2DC858, frame.sp + 0x120, v117, frame.sp + 0x100);
                                    int32_t v142 = v110;
                                    int32_t v146 = i32(frame.sp + 0x128);
                                    u64(v112 + 0x2150) = u64(frame.sp + 0x120);
                                    i32(v112 + 0x2158) = v146;
                                    v110 += 2;
                                    call(f_003A7068, 0x2DC888, frame.sp + 0x100, 0x41E460 /* "max_%d" */, v142);
                                    call_at(i32(i32(v117) + 0x34), 0x2DC8A0, frame.sp + 0x120, v117, frame.sp + 0x100);
                                    int32_t v163 = i32(frame.sp + 0x128);
                                    u64(v112 + 0x215C) = u64(frame.sp + 0x120);
                                    i32(v112 + 0x2164) = v163;
                                    call(f_003A7068, 0x2DC8CC, frame.sp + 0x100, 0x41E458 /* "min_%d" */, v130, v163);
                                    v112 += 0x30;
                                    call_at(i32(i32(v117) + 0x34), 0x2DC8E8, frame.sp + 0x120, v117, frame.sp + 0x100);
                                    uint64_t v180 = u64(frame.sp + 0x120);
                                    int32_t v181 = i32(frame.sp + 0x128);
                                    u64(v137 + 0x2150) = v180;
                                    i32(v137 + 0x2158) = v181;
                                    call(f_003A7068, 0x2DC914, frame.sp + 0x100, 0x41E460 /* "max_%d" */, v130, v180, v181);
                                    call_at(i32(i32(v117) + 0x34), 0x2DC92C, frame.sp + 0x120, v117, frame.sp + 0x100);
                                    int32_t v197 = i32(frame.sp + 0x128);
                                    u64(v137 + 0x215C) = u64(frame.sp + 0x120);
                                    i32(v137 + 0x2164) = v197;
                                    if (v110 >= 0x20) break;
                                }
                            }
                            call(f_00134D60, 0x2DC970, i32(frame.sp + 0x238));
                            int32_t v208 = i32(frame.sp + 0x23C);
                            if (v208 != 0) call(f_00134D60, 0x2DC984, v208);
                            int32_t v214 = i32(frame.sp + 0x240);
                            i32(v20 + 0x2478) = 1;
                            call(f_003A7C70, 0x2DC99C, v214, self, 0x20);
                            i8(v20 + 0x2477) = 0;
                            int32_t v221 = i32(v20 + 0x2450);
                            i32(v20) = call_at(i32(i32(v221) + 8), 0x2DC9BC, v221, 0x41E488 /* "Chassis" */);
                            if (i32(frame.sp + 0x234) == 0) {
                                call(f_003A7068, 0x2DC9FC, frame.sp + 0x130, 0x41E498 /* "*%s.trk/track.val" */, i32(frame.sp + 0x230));
                                int32_t v246 = call(f_00134DD0, 0x2DCA04, frame.sp + 0x130);
                                int32_t v249 = i32(v246);
                                i32(v20 + 0x2454) = v246;
                                v237 = call_at(i32(v249 + 8), 0x2DCA20, v246, 0x41E490 /* "Physics" */, 0x420000 /* "Allocated:" */);
                            } else {
                                v237 = call(f_001120D8, 0x2DC9DC, 0x41E490 /* "Physics" */, 0);
                                i32(v20 + 0x2454) = 0;
                            }
                            int32_t v265 = call_at(i32(i32(v237) + 0x30), 0x2DCA40, v237, 0x41E4B0 /* "dirt_track" */, 1);
                            if (call_at(i32(i32(v237) + 0x2C), 0x2DCA5C, v237, 0x41E4C0 /* "restrictor_plate" */) != 0) {
                                v281 = 0x41E4E8 /* "EngineRestrictor" */;
                            } else {
                                v281 = 0x41E4D8 /* "EngineNormal" */;
                            }
                            int32_t v282 = i32(v20 + 0x2450);
                            int32_t v286 = i32(v282);
                            i32(v20 + 0x18) = v237;
                            int32_t v289 = 0x41E500 /* "BodyNormal" */;
                            int32_t v290 = call_at(i32(v286 + 8), 0x2DCA98, v282, v281, kKeep, 0x420000 /* "Allocated:" */);
                            int32_t v293 = i32(v237);
                            i32(v20 + 4) = v290;
                            int32_t v301 = v237;
                            if (call_at(i32(v293 + 0xC), 0x2DCAB0, v237, 0x41E510 /* "track_type" */) != 0) {
                                int32_t v306 = call_at(i32(i32(v237) + 0x14), 0x2DCAC8, v301, 0x41E510 /* "track_type" */);
                                if (call(f_003A72D8, 0x2DCADC, v306, 0x41E520 /* "Short Course" */) != 0) {
                                    if (call(f_003A72D8, 0x2DCAFC, v306, 0x41E540 /* "Speedway" */) != 0) {
                                        if (call(f_003A72D8, 0x2DCB1C, v306, 0x41E560 /* "Road Course" */) != 0) {
                                            call(f_00331DF0, 0x2DCB3C, 0x41E580 /* "Unknown track type: %s" */, v306);
                                        } else {
                                            v289 = 0x41E570 /* "BodyRoadCourse" */;
                                        }
                                    } else {
                                        v289 = 0x41E550 /* "BodySpeedway" */;
                                    }
                                } else {
                                    v289 = 0x41E530 /* "BodyShortCourse" */;
                                }
                            }
                            int32_t v337 = i32(v20 + 0x2450);
                            int32_t v342 = call_at(i32(i32(v337) + 0x10), 0x2DCB50, v337, v289);
                            int32_t v345 = i32(v20 + 0x2450);
                            if (v342 == 0) v289 = 0x41E500 /* "BodyNormal" */;
                            int32_t v351 = call_at(i32(i32(v345) + 0x10), 0x2DCB70, v345, v289);
                            int32_t v354 = i32(v20 + 0x2450);
                            if (v351 == 0) v289 = 0x41E488 /* "Chassis" */;
                            int32_t v360 = call_at(i32(i32(v354) + 8), 0x2DCB90, v354, v289);
                            int32_t v363 = i32(v20 + 0x2450);
                            i32(v20 + 0xC) = v360;
                            i32(v20 + 8) = call_at(i32(i32(v363) + 8), 0x2DCBAC, v363, 0x41E598 /* "Transmission" */);
                            if (v265 == 0) {
                                i32(v20 + 0x10) = 0;
                                i32(v20 + 0x14) = 0;
                            } else {
                                int32_t v372 = i32(v20 + 0x2450);
                                if (call_at(i32(i32(v372) + 0x10), 0x2DCBD4, v372, 0x41E5A8 /* "FrontDirt" */) == 0) {
                                    v391 = 0;
                                } else {
                                    v391 = call_at(i32(i32(v372) + 8), 0x2DCBEC, v372, 0x41E5A8 /* "FrontDirt" */);
                                }
                                int32_t v392 = i32(v20 + 0x2450);
                                i32(v20 + 0x10) = v391;
                                if (call_at(i32(i32(v392) + 0x10), 0x2DCC1C, v392, 0x41E5B8 /* "RearDirt" */) == 0) {
                                    i32(v20 + 0x14) = 0;
                                } else {
                                    i32(v20 + 0x14) = call_at(i32(i32(v392) + 8), 0x2DCC34, v392, 0x41E5B8 /* "RearDirt" */);
                                }
                            }
                            if (i32(v20 + 0x10) != 0) {
                                v422 = i32(v20 + 0x14);
                            } else {
                                int32_t v413 = i32(v20 + 0x2450);
                                i32(v20 + 0x10) = call_at(i32(i32(v413) + 8), 0x2DCC74, v413, 0x41E5C8 /* "Front" */);
                                v422 = i32(v20 + 0x14);
                            }
                            if (v422 == 0) {
                                int32_t v424 = i32(v20 + 0x2450);
                                i32(v20 + 0x14) = call_at(i32(i32(v424) + 8), 0x2DCC9C, v424, 0x41E5D0 /* "Rear" */);
                            }
                            int32_t v434 = i32(0x3D90E8);
                            i32(0x3D90E8) = v20;
                            i32(v20 + 0x247C) = v434;
                            return ret(v20);
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(002DC658, 0)

// CarLayoutRelease
static void decomp_002DCCE8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v24;
    int32_t v28;
    int32_t v6 = i32(self + 0x2478);
    i32(self + 0x2478) = v6 - 1;
    if (v6 != 1) return ret(v6 - 1);
    int32_t v9 = i32(0x3D90E8);
    if (v9 != 0) {
        if (v9 != self) {
            int32_t v12 = i32(0x3D90E8);
            for (;;) {
                int32_t v13 = i32(v12 + 0x247C);
                int32_t v14 = v12 + 0x247C;
                if (v13 == 0) break;
                if (v13 == self) {
                    i32(v12 + 0x247C) = i32(self + 0x247C);
                    break;
                }
                v12 = i32(v14);
            }
        } else {
            i32(0x3D90E8) = i32(self + 0x247C);
        }
    }
    call(f_00134D60, 0x2DCD54, i32(self + 0x2450));
    int32_t v20 = i32(self + 0x2454);
    if (v20 == 0) {
        v24 = i32(self + 0x2108);
    } else {
        call(f_00134D60, 0x2DCD68, v20);
        v24 = i32(self + 0x2108);
    }
    if (v24 == 0) {
        v28 = self;
    } else {
        call(f_0012DC38, 0x2DCD7C, v24);
        v28 = self;
    }
    return tail(frame, f_0012DC30, v28);
}
DECOMP_PORT(002DCCE8, kDiffNoResult)

// CarLayoutHold
static void decomp_002DCE40(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v5 = i32(0x3D90E8);
    for (;;) {
        int32_t v9 = v5 + 0x2458;
        if (v5 == 0) {
            v5 = call(f_002DC658, 0x2DCE94, self, 0);
            break;
        }
        if (call(f_003A72D8, 0x2DCE70, v9, self) == 0) {
            i32(v5 + 0x2478) = i32(v5 + 0x2478) + 1;
            break;
        }
        v5 = i32(v5 + 0x247C);
    }
    return ret(v5);
}
DECOMP_PORT(002DCE40, 0)

// HeatPartsReset
static void decomp_002DCFB0(void) {
    const int32_t self = arg(0);
    int32_t v13 = self * 0xA0 + 0x3D90F0;
    i8(v13) = 0;
    f32(v13 + 0x28) = 287.55554f;
    f32(v13 + 0x24) = 287.55554f;
    f32(v13 + 0x20) = 287.55554f;
    f32(v13 + 0x3C) = 35.0f;
    f32(v13 + 0x34) = 1.0f;
    f32(v13 + 0x30) = 1.0f;
    f32(v13 + 0x2C) = 1.0f;
    f32(v13 + 0x38) = 25.0f;
    f32(v13 + 0x48) = 287.55554f;
    f32(v13 + 0x44) = 287.55554f;
    f32(v13 + 0x40) = 287.55554f;
    f32(v13 + 0x5C) = 35.0f;
    f32(v13 + 0x54) = 1.0f;
    f32(v13 + 0x50) = 1.0f;
    f32(v13 + 0x4C) = 1.0f;
    f32(v13 + 0x58) = 25.0f;
    f32(v13 + 0x68) = 287.55554f;
    f32(v13 + 0x64) = 287.55554f;
    f32(v13 + 0x60) = 287.55554f;
    f32(v13 + 0x7C) = 35.0f;
    f32(v13 + 0x74) = 1.0f;
    f32(v13 + 0x70) = 1.0f;
    f32(v13 + 0x6C) = 1.0f;
    f32(v13 + 0x78) = 25.0f;
    f32(v13 + 0x88) = 287.55554f;
    f32(v13 + 0x84) = 287.55554f;
    f32(v13 + 0x80) = 287.55554f;
    f32(v13 + 0x9C) = 35.0f;
    f32(v13 + 0x8C) = 1.0f;
    f32(v13 + 0x98) = 25.0f;
    f32(v13 + 0x94) = 1.0f;
    f32(v13 + 0x90) = 1.0f;
    return ret(v13 + 0x80);
}
DECOMP_PORT(002DCFB0, kDiffNoResult)

// CarTypeIsReal
static void decomp_002DD128(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    int32_t v13;
    if ((uint32_t)(self - 0x50) >= (uint32_t)7) {
        call(f_00331DF0, 0x2DD194, 0x41E5F0 /* "CarTypeIsReal: Unrecognized CarType: %d" */, self, self);
    } else {
        if (self == 0x53) {
            if (b != 0) {
                v19 = i32(b + 0x18);
            } else {
                int32_t v15 = call(f_00211150, 0x2DD174);
                v19 = i32(v15 + 0x18);
            }
            v13 = v19 == 0;
            return ret(v13);
        }
        if (self != 0x54 && self != 0x55 && self != 0x56) {
            v13 = 1;
            return ret(v13);
        }
    }
    v13 = 0;
    return ret(v13);
}
DECOMP_PORT(002DD128, 0)

// CarConditionInit
static void decomp_002DD1C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x2DD1E4, self, 0, 0x4C);
    i32(self) = 1;
    f32(self + 0x48) = 1.0f;
    f32(self + 4) = 1.0f;
    f32(self + 8) = 1.0f;
    f32(self + 0xC) = 1.0f;
    f32(self + 0x10) = 1.0f;
    f32(self + 0x14) = 1.0f;
    f32(self + 0x18) = 1.0f;
    f32(self + 0x1C) = 1.0f;
    f32(self + 0x20) = 1.0f;
    i32(self + 0x24) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 0;
    f32(self + 0x34) = 1.0f;
    f32(self + 0x38) = 1.0f;
    f32(self + 0x3C) = 1.0f;
    f32(self + 0x40) = 1.0f;
    f32(self + 0x44) = 1.0f;
    return ret(1);
}
DECOMP_PORT(002DD1C8, kDiffNoResult)

// CarStateInit
static void decomp_002DD448(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v14;
    call(f_003A5FD0, 0x2DD464, self, 0, 0x2AC);
    i32(self + 0x290) = 0;
    i32(self + 0x294) = 0;
    int32_t v12 = self;
    i32(self + 0x298) = 0;
    int32_t v13 = 0xA3;
    for (;;) {
        i8(v12) = 0x80;
        v14 = v12 + 4;
        i8(v12 + 1) = 0x80;
        i8(v12 + 2) = 0x80;
        int32_t v16 = v12 + 0xC;
        i8(v12 + 4) = 0x80;
        v13 -= 4;
        i8(v14 + 2) = 0x80;
        i8(v14 + 1) = 0x80;
        i8(v12 + 8) = 0x80;
        i8(v12 + 0xA) = 0x80;
        i8(v12 + 9) = 0x80;
        i8(v12 + 0xC) = 0x80;
        i8(v16 + 2) = 0x80;
        v12 += 0x10;
        i8(v16 + 1) = 0x80;
        if (v13 < 0) return ret(v14);
    }
}
DECOMP_PORT(002DD448, kDiffNoResult)

// CarStateOf
static void decomp_002DD718(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t i = 0;
    if (i32(0x4AAF4C) > 0) {
        int32_t v10 = i32(0x4AAF48);
        for (;;) {
            v14 = i * 0x2B0 + v10;
            ++i;
            if (i32(v14) == self) return ret(v14);
            if (i >= i32(0x4AAF4C)) break;
        }
    }
    call(f_00331E48, 0x2DD770, 0x41E650 /* "carstate: can't find vehicle #%d" */, self, i);
    v14 = 0;
    return ret(v14);
}
DECOMP_PORT(002DD718, 0)

// CarStatesEnd
static void decomp_002DD868(void) {
    Frame frame(0x20);
    int32_t v6 = result();
    int32_t v5 = i32(0x4AAF48);
    if (v5 == 0) {
        i32(0x4AAF48) = 0;
    } else {
        v6 = call(f_0012DC38, 0x2DD88C, v5);
        i32(0x4AAF48) = 0;
    }
    return ret(v6);
}
DECOMP_PORT(002DD868, kDiffNoResult)

// CarStatesBegin
static void decomp_002DD8A0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t i = 0;
    i32(0x4AAF4C) = b;
    i32(0x4AAF48) = call(f_0012E7D0, 0x2DD8F0, b * 0x2B0, 0x41E640 /* "cs_block" */);
    if (i32(0x4AAF4C) > 0) {
        int32_t v26 = self;
        int32_t v27 = 0;
        for (;;) {
            ++i;
            int32_t v31 = i32(0x4AAF48) + v27;
            v27 += 0x2B0;
            call(f_003A5FD0, 0x2DD928, v31, 0, 0x2B0);
            int32_t v36 = i32(v26);
            v26 += 4;
            int32_t v38 = i < i32(0x4AAF4C);
            i32(v31) = v36;
            if (v38 == 0) break;
        }
    }
    int32_t v39 = i32(0x4AAF4C);
    int32_t v40 = 0;
    if (v39 > 0) {
        v39 = v40 * 0x2B0;
        for (;;) {
            int32_t v48 = i32(0x4AAF48) + v39;
            call(f_003A5FD0, 0x2DD974, v48 + 4, 0, 0x2AC);
            i32(v48 + 0x294) = 0;
            int32_t v54 = v40 + 1;
            i32(v48 + 0x298) = 0;
            int32_t v55 = v48 + 4;
            i32(v48 + 0x29C) = 0;
            int32_t v56 = 0xA3;
            for (;;) {
                i8(v55) = 0x80;
                i8(v55 + 1) = 0x80;
                i8(v55 + 2) = 0x80;
                int32_t v59 = v55 + 0xC;
                i8(v55 + 4) = 0x80;
                v56 -= 4;
                i8(v55 + 6) = 0x80;
                i8(v55 + 5) = 0x80;
                i8(v55 + 8) = 0x80;
                i8(v55 + 0xA) = 0x80;
                i8(v55 + 9) = 0x80;
                i8(v55 + 0xC) = 0x80;
                i8(v59 + 2) = 0x80;
                v55 += 0x10;
                i8(v59 + 1) = 0x80;
                if (v56 < 0) {
                    v40 = v54;
                    v39 = v40 * 0x2B0;
                    if (v40 < i32(0x4AAF4C)) break;
                    return ret(v39);
                }
            }
        }
    }
    return ret(v39);
}
DECOMP_PORT(002DD8A0, kDiffNoResult)
