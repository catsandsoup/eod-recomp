// Records: best times, points, tracks changed by a cheat.
// Files: beat_times.val, namenter.lyt.
// Names it looks up (settings, widgets, parts): time%d, foo, Guest, player, namechooser, circle_list.
// Memory it takes, bytes: "name_chooser" 76.
// State: 0x3D764C, 0x4A8270, 0x4A8278, 0x4A8268, 0x417598, 0x4A8264, 0x4A8260, 0x4A826C, 0x4A8274.
// Called by: car_viewer, menu_players, menu_title, menu_race, menu_main, menu_cars.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00109D58(void), f_00109E08(void), f_00109E40(void), f_00119290(void), f_001193B0(void), f_00119428(void), f_00119488(void);
void f_00119498(void), f_00125558(void), f_00125590(void), f_0012E870(void), f_00134D60(void), f_00134DD0(void), f_0013D480(void);
void f_0013D4B0(void), f_00175AF0(void), f_001B0AC8(void), f_001B1258(void), f_001B1270(void), f_001B1288(void), f_001B1318(void);
void f_001B1358(void), f_00270C10(void), f_00271420(void), f_00271490(void), f_00273790(void), f_00273890(void), f_00273988(void);
void f_002B5AD8(void), f_002B5C60(void), f_002B5D88(void), f_002B5D90(void), f_002B5D98(void), f_002B5E60(void), f_002B6008(void);
void f_002B6010(void), f_002B6018(void), f_002B60D0(void), f_002B6188(void), f_002B6268(void), f_002B62C8(void), f_002B63C0(void);
void f_002B65F8(void), f_002B67D0(void), f_002C08F8(void), f_002C0A58(void), f_002C5A38(void), f_00331DF0(void), f_00331E48(void);
void f_00335288(void), f_003A5FD0(void), f_003A7068(void), f_003A72D8(void), f_003A738C(void), f_003A7648(void), f_003A778C(void);
void f_003A7E80(void);
}

using namespace decomp_lang;

// BeatTimesWon
static void decomp_002B5AD8(void) {
    Frame frame(0x1B0);
    const int32_t self = arg(0);
    int32_t v89;
    int32_t v12 = call(f_00109E08, 0x2B5B04, self);
    int32_t v18 = call(f_0013D4B0, 0x2B5B14);
    int32_t v22 = call(f_0013D480, 0x2B5B1C, v18);
    call(f_003A7068, 0x2B5B30, frame.sp, 0x417140 /* "%s_%s" */, v12, v22 + 0x18);
    int32_t v34 = call(f_00134DD0, 0x2B5B3C, 0x417148 /* "beat_times.val" */);
    if (call_at(i32(i32(v34) + 0x10), 0x2B5B54, v34, frame.sp) != 0) {
        int32_t i = 0;
        int32_t v59 = call_at(i32(i32(v34) + 8), 0x2B5B8C, v34, frame.sp);
        call(f_003A7068, 0x2B5BA8, frame.sp + 0x100, 0x417188 /* "time%d" */, 0);
        int32_t v72 = call(f_001B1358, 0x2B5BB0, v12);
        int32_t v78 = call(f_001B1318, 0x2B5BC0, v72, 0);
        if (v78 != 0) {
            Num r90 = f32(v78 + 0x18);
            for (;;) {
                if (i >= 0xA || !(r90 < call_f_at(i32(i32(v59) + 0x24), 0x2B5C0C, v59, frame.sp + 0x100))) {
                    call(f_001B0AC8, 0x2B5C24, v72);
                    call(f_00134D60, 0x2B5C2C, v34);
                    v89 = i;
                    return ret(v89);
                }
                ++i;
                call(f_003A7068, 0x2B5BF0, frame.sp + 0x100, 0x417188 /* "time%d" */, i);
            }
        } else {
            call(f_001B0AC8, 0x2B5BD0, v72);
        }
    } else {
        call(f_00331E48, 0x2B5B6C, 0x417158 /* "pointman: can't find %s in beat_times.val" */, frame.sp);
    }
    call(f_00134D60, 0x2B5BD8, v34);
    v89 = 0;
    return ret(v89);
}
DECOMP_PORT(002B5AD8, 0)

// BeatTimeGet
static void decomp_002B5C60(void) {
    Frame frame(0x170);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v51;
    Num r55;
    int32_t v10 = call(f_00109E08, 0x2B5C80, self);
    int32_t v16 = call(f_0013D4B0, 0x2B5C90);
    int32_t v20 = call(f_0013D480, 0x2B5C98, v16);
    call(f_003A7068, 0x2B5CAC, frame.sp, 0x417140 /* "%s_%s" */, v10, v20 + 0x18);
    int32_t v32 = call(f_00134DD0, 0x2B5CB8, 0x417148 /* "beat_times.val" */);
    if (call_at(i32(i32(v32) + 0x10), 0x2B5CD0, v32, frame.sp) != 0) {
        int32_t v62 = call_at(i32(i32(v32) + 8), 0x2B5D10, v32, frame.sp);
        call(f_003A7068, 0x2B5D2C, frame.sp + 0x100, 0x417188 /* "time%d" */, b);
        call(f_00134D60, 0x2B5D34, v32);
        call_at(i32(i32(v62) + 0x24), 0x2B5D48, v62, frame.sp + 0x100);
        v51 = result();
        r55 = result_f();
    } else {
        call(f_00331E48, 0x2B5CE8, 0x417158 /* "pointman: can't find %s in beat_times.val" */, frame.sp);
        v51 = call(f_00134D60, 0x2B5CF0, v32);
        r55 = 10.0f;
    }
    return ret_f(r55, v51);
}
DECOMP_PORT(002B5C60, kDiffFloatRet | kDiffNoResult)

// RecordsStaticInit
static void decomp_002B5D68(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2B5D7C, 0x4A8250));
}
DECOMP_PORT(002B5D68, 0)

// PointsZero1
static void decomp_002B5D88(void) {
    return ret(0);
}
DECOMP_PORT(002B5D88, 0)

// PointsZero2
static void decomp_002B5D90(void) {
    return ret(0);
}
DECOMP_PORT(002B5D90, 0)

// PointsPossibleOnTracks
static void decomp_002B5D98(void) {
    Frame frame(0x60);
    int32_t i = 0;
    int32_t v6 = 0;
    for (;;) {
        int32_t v14 = 0;
        if (v6 >= call(f_00109E40, 0x2B5E24)) return ret(i * 0x64);
        int32_t v26 = v6 + 1;
        for (;;) {
            if (v14 >= call(f_00125590, 0x2B5DD0)) {
                v6 = v26;
                break;
            }
            int32_t v32 = call(f_00125558, 0x2B5DE4, v14);
            int32_t v36 = call(f_0013D4B0, 0x2B5DEC);
            if (i32(v32 + 4) != v36) {
                ++v14;
            } else {
                int32_t v41 = call(f_00109E08, 0x2B5E00, v6);
                ++v14;
                if (call(f_003A72D8, 0x2B5E0C, v41, v32 + 8) == 0) {
                    ++i;
                    v6 = v26;
                    break;
                }
            }
        }
    }
}
DECOMP_PORT(002B5D98, 0)

// PointsPerTrack
static void decomp_002B5E58(void) {
    return ret(0x64);
}
DECOMP_PORT(002B5E58, 0)

// PointsOfTrackSet
static void decomp_002B5E60(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v20;
    int32_t v5 = 0;
    if (self != 0xC) {
        int32_t i = 0;
        if (self != 0xD) {
            for (;;) {
                int32_t v19 = i;
                if (i >= call(f_002B67D0, 0x2B5EFC, self)) {
                    v20 = v5;
                    return ret(v20);
                }
                int32_t v22 = call(f_002B65F8, 0x2B5EA8, self, v19);
                ++i;
                int32_t v27 = call(f_002B5AD8, 0x2B5EB8, v22);
                int32_t v32 = call(f_002B6188, 0x2B5EC4, v22);
                int32_t v38 = call(f_002B60D0, 0x2B5ED4, v22);
                v5 = (0 < v27 * 4 + v32 * 4 + v38 * 4 + call(f_002B6018, 0x2B5EE4, v22) * 4) + v5;
            }
        }
    }
    v20 = 0;
    return ret(v20);
}
DECOMP_PORT(002B5E60, 0)

// PointsOfAllSets
static void decomp_002B5F30(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = call(f_00119488, 0x2B5F48);
    call(f_00119498, 0x2B5F54, self);
    int32_t v16 = call(f_002B5E60, 0x2B5F5C, 0);
    int32_t v21 = call(f_002B5E60, 0x2B5F68, 1);
    int32_t v26 = call(f_002B5E60, 0x2B5F74, 2);
    int32_t v31 = call(f_002B5E60, 0x2B5F80, 3);
    int32_t v36 = call(f_002B5E60, 0x2B5F8C, 4);
    int32_t v41 = call(f_002B5E60, 0x2B5F98, 5);
    int32_t v46 = call(f_002B5E60, 0x2B5FA4, 6);
    int32_t v51 = call(f_002B5E60, 0x2B5FB0, 7);
    int32_t v56 = call(f_002B5E60, 0x2B5FBC, 8);
    int32_t v61 = call(f_002B5E60, 0x2B5FC8, 9);
    int32_t v66 = call(f_002B5E60, 0x2B5FD4, 0xA);
    int32_t v71 = call(f_002B5E60, 0x2B5FE0, 0xB);
    call(f_00119498, 0x2B5FEC, v7);
    return ret(v16 + v21 + v26 + v31 + v36 + v41 + v46 + v51 + v56 + v61 + v66 + v71);
}
DECOMP_PORT(002B5F30, 0)

// PointsZero3
static void decomp_002B6008(void) {
    return ret(0);
}
DECOMP_PORT(002B6008, 0)

// PointsZero4
static void decomp_002B6010(void) {
    return ret(0);
}
DECOMP_PORT(002B6010, 0)

// RecordsMedal1B1258
static void decomp_002B6018(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = call(f_00109E08, 0x2B6030, self);
    int32_t v10 = call(f_001B1358, 0x2B6038, v6);
    int32_t v16 = call(f_001B1258, 0x2B6048, v10, 0);
    int32_t v22 = call(f_001B1258, 0x2B6058, v10, 1);
    int32_t v30 = call(f_001B1258, 0x2B6070, v10, 2);
    int32_t v38 = call(f_001B1258, 0x2B6088, v10, 3);
    int32_t v46 = call(f_001B1258, 0x2B60A0, v10, 4);
    call(f_001B0AC8, 0x2B60B4, v10);
    return ret(v46 >= 1 ? 5 : (v38 >= 1 ? 4 : (v30 >= 1 ? 3 : (v22 >= 1 ? 2 : 0 < v16))));
}
DECOMP_PORT(002B6018, 0)

// RecordsMedal1B1270
static void decomp_002B60D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = call(f_00109E08, 0x2B60E8, self);
    int32_t v10 = call(f_001B1358, 0x2B60F0, v6);
    int32_t v16 = call(f_001B1270, 0x2B6100, v10, 0);
    int32_t v22 = call(f_001B1270, 0x2B6110, v10, 1);
    int32_t v30 = call(f_001B1270, 0x2B6128, v10, 2);
    int32_t v38 = call(f_001B1270, 0x2B6140, v10, 3);
    int32_t v46 = call(f_001B1270, 0x2B6158, v10, 4);
    call(f_001B0AC8, 0x2B616C, v10);
    return ret(v46 >= 1 ? 5 : (v38 >= 1 ? 4 : (v30 >= 1 ? 3 : (v22 >= 1 ? 2 : 0 < v16))));
}
DECOMP_PORT(002B60D0, 0)

// RecordsMedal1B1288
static void decomp_002B6188(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = call(f_00109E08, 0x2B61A0, self);
    int32_t v10 = call(f_001B1358, 0x2B61A8, v6);
    int32_t v16 = call(f_001B1288, 0x2B61B8, v10, 0);
    int32_t v22 = call(f_001B1288, 0x2B61C8, v10, 1);
    int32_t v30 = call(f_001B1288, 0x2B61E0, v10, 2);
    int32_t v38 = call(f_001B1288, 0x2B61F8, v10, 3);
    int32_t v46 = call(f_001B1288, 0x2B6210, v10, 4);
    call(f_001B0AC8, 0x2B6224, v10);
    return ret(v46 >= 1 ? 5 : (v38 >= 1 ? 4 : (v30 >= 1 ? 3 : (v22 >= 1 ? 2 : 0 < v16))));
}
DECOMP_PORT(002B6188, 0)

// BeatTimeAsText
static void decomp_002B6240(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r7 = call_f(f_002B5C60, 0x2B6250, self, b);
    return ret(call(f_00175AF0, 0x2B625C, 0, r7));
}
DECOMP_PORT(002B6240, 0)

// PointsOfTrack
static void decomp_002B6268(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = call(f_002B5AD8, 0x2B6280, self);
    int32_t v12 = call(f_002B6188, 0x2B628C, self);
    int32_t v18 = call(f_002B60D0, 0x2B629C, self);
    return ret(v7 * 4 + v12 * 4 + v18 * 4 + call(f_002B6018, 0x2B62AC, self) * 4);
}
DECOMP_PORT(002B6268, 0)

// PointsOfCarOnTracks
static void decomp_002B62C8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v8 = 0;
    int32_t v12 = 0;
    int32_t v13 = call(f_00119488, 0x2B62F8);
    call(f_00119498, 0x2B6304, self);
    for (;;) {
        int32_t v25 = 0;
        if (v12 >= call(f_00109E40, 0x2B6380)) {
            call(f_00119498, 0x2B6394, v13);
            return ret(v8);
        }
        int32_t v39 = v12 + 1;
        for (;;) {
            if (v25 >= call(f_00125590, 0x2B6320)) {
                v12 = v39;
                break;
            }
            int32_t v45 = call(f_00125558, 0x2B6334, v25);
            int32_t v49 = call(f_0013D4B0, 0x2B633C);
            if (i32(v45 + 4) != v49) {
                ++v25;
            } else {
                int32_t v55 = call(f_00109E08, 0x2B6354, v12);
                ++v25;
                if (call(f_003A72D8, 0x2B6360, v45 + 8, v55) == 0) {
                    v8 += call(f_002B6268, 0x2B6370, v12);
                    v12 = v39;
                    break;
                }
            }
        }
    }
}
DECOMP_PORT(002B62C8, 0)

// PointsSumOfTrackSet
static void decomp_002B63C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v4 = 0;
    int32_t i = 0;
    for (;;) {
        int32_t v15 = i;
        if (i >= call(f_002B67D0, 0x2B6408, self)) return ret(v4);
        int32_t v23 = call(f_002B65F8, 0x2B63F0, self, v15);
        ++i;
        v4 += call(f_002B6268, 0x2B63FC, v23);
    }
}
DECOMP_PORT(002B63C0, 0)

// PointsSumOfAllSets
static void decomp_002B6430(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = call(f_00119488, 0x2B6448);
    call(f_00119498, 0x2B6454, self);
    int32_t v16 = call(f_002B63C0, 0x2B645C, 0);
    int32_t v21 = call(f_002B63C0, 0x2B6468, 1);
    int32_t v26 = call(f_002B63C0, 0x2B6474, 2);
    int32_t v31 = call(f_002B63C0, 0x2B6480, 3);
    int32_t v36 = call(f_002B63C0, 0x2B648C, 4);
    int32_t v41 = call(f_002B63C0, 0x2B6498, 5);
    int32_t v46 = call(f_002B63C0, 0x2B64A4, 6);
    int32_t v51 = call(f_002B63C0, 0x2B64B0, 7);
    int32_t v56 = call(f_002B63C0, 0x2B64BC, 8);
    int32_t v61 = call(f_002B63C0, 0x2B64C8, 9);
    int32_t v66 = call(f_002B63C0, 0x2B64D4, 0xA);
    int32_t v71 = call(f_002B63C0, 0x2B64E0, 0xB);
    int32_t v75 = call(f_002B6010, 0x2B64E8);
    int32_t v79 = call(f_002B6008, 0x2B64F0);
    call(f_00119498, 0x2B64FC, v7);
    return ret(v16 + v21 + v26 + v31 + v36 + v41 + v46 + v51 + v56 + v61 + v66 + v71 + v75 + v79);
}
DECOMP_PORT(002B6430, 0)

// PointsPossibleSum
static void decomp_002B6518(void) {
    Frame frame(0x20);
    int32_t v4 = call(f_002B5D98, 0x2B652C);
    int32_t v8 = call(f_002B5D98, 0x2B6534);
    int32_t v12 = call(f_002B5D98, 0x2B653C);
    int32_t v16 = call(f_002B5D98, 0x2B6544);
    int32_t v20 = call(f_002B5D90, 0x2B654C);
    return ret(v4 + v8 + v12 + v16 + v20 + call(f_002B5D88, 0x2B6554));
}
DECOMP_PORT(002B6518, 0)

// PointsOfCarSum
static void decomp_002B6568(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8 = call(f_00119488, 0x2B6584);
    call(f_00119498, 0x2B6590, self);
    int32_t v17 = call(f_002B62C8, 0x2B6598, self);
    int32_t v22 = call(f_002B62C8, 0x2B65A4, self);
    int32_t v27 = call(f_002B62C8, 0x2B65B0, self);
    int32_t v32 = call(f_002B62C8, 0x2B65BC, self);
    int32_t v36 = call(f_002B6010, 0x2B65C4);
    int32_t v40 = call(f_002B6008, 0x2B65CC);
    call(f_00119498, 0x2B65D8, v8);
    return ret(v17 + v22 + v27 + v32 + v36 + v40);
}
DECOMP_PORT(002B6568, 0)

// TrackSetTrackAt
static void decomp_002B65F8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v17;
    int32_t v19;
    int32_t v24;
    if ((uint32_t)self >= (uint32_t)0xE) {
        call(f_00331DF0, 0x2B67A0, 0x4174B8 /* "Asked for invalid set #(%d)" */, self);
        v24 = -2;
    } else {
        if (self == 1) {
            if (b >= 6) goto L2B675C;
            v16 = b * 4;
            v17 = 0x3D7578;
        } else {
            if (self == 2) {
                if (b >= 7) goto L2B675C;
                v16 = b * 4;
                v17 = 0x3D7590;
            } else {
                if (self == 3) {
                    if (b >= 3) goto L2B675C;
                    v16 = b * 4;
                    v17 = 0x3D75B0;
                } else {
                    if (self == 4) {
                        if (b >= 2) goto L2B675C;
                        v16 = b * 4;
                        v17 = 0x3D75C0;
                    } else {
                        if (self == 5) {
                            if (b > 0) goto L2B675C;
                            v16 = b * 4;
                            v17 = 0x3D75C8;
                        } else {
                            if (self == 6) {
                                if (b >= 3) goto L2B675C;
                                v16 = b * 4;
                                v17 = 0x3D75D0;
                            } else {
                                if (self == 7) {
                                    if (b >= 7) goto L2B675C;
                                    v16 = b * 4;
                                    v17 = 0x3D75E0;
                                } else {
                                    if (self == 8) {
                                        if (b >= 2) goto L2B675C;
                                        v16 = b * 4;
                                        v17 = 0x3D7600;
                                    } else {
                                        if (self == 9) {
                                            if (b >= 7) goto L2B675C;
                                            v16 = b * 4;
                                            v17 = 0x3D7608;
                                        } else {
                                            if (self == 0xA) {
                                                if (b > 0) goto L2B675C;
                                                v16 = b * 4;
                                                v17 = 0x3D7628;
                                            } else {
                                                if (self != 0xB) {
                                                    if (self == 0xC) {
                                                        v19 = 0x417450 /* "mpoints: Asked for track number on Beat the heat" */;
                                                    } else {
                                                        if (self != 0xD) {
                                                            if (b >= 2) goto L2B675C;
                                                            v16 = b * 4;
                                                            v17 = 0x3D7570;
                                                            goto L2B6744;
                                                        }
                                                        v19 = 0x417488 /* "mpoints: Asked for track number on race the pro" */;
                                                    }
                                                    call(f_00331E48, 0x2B6788, v19, b);
                                                    v24 = -1;
                                                    return ret(v24);
                                                }
                                                if (b >= 7) goto L2B675C;
                                                v16 = b * 4;
                                                v17 = 0x3D7630;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
L2B6744:
        v24 = call(f_00109D58, 0x2B6750, i32(v16 + v17));
        return ret(v24);
L2B675C:
        call(f_00331E48, 0x2B6764, 0x417428 /* "mpoints: Problems, index %d was invalid" */, b);
        v24 = -1;
    }
    return ret(v24);
}
DECOMP_PORT(002B65F8, 0)

// RecordsStaticInit2
static void decomp_002B67B0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2B67C4, 0x4A8258));
}
DECOMP_PORT(002B67B0, 0)

// TrackSetSize
static void decomp_002B67D0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v12;
    if ((uint32_t)self >= (uint32_t)0xE) {
        call(f_00331DF0, 0x2B6834, 0x417400 /* "I don't know the size of set #(%d)" */, self);
        v12 = -1;
    } else if (self != 0 && self != 4 && self != 8) {
        if (self == 1) {
            v12 = 6;
        } else if (self != 3 && self != 6) {
            if (self != 5 && self != 0xA && self != 0xC && self != 0xD) {
                v12 = 7;
            } else {
                v12 = 1;
            }
        } else {
            v12 = 3;
        }
    } else {
        v12 = 2;
    }
    return ret(v12);
}
DECOMP_PORT(002B67D0, 0)

// TrackSetTitle
static void decomp_002B6848(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v13;
    if ((uint32_t)self >= (uint32_t)0xE) {
        call(f_00331DF0, 0x2B68F0, 0x4173B8 /* "Tried to translate invalid number (%d) into a Raceway title" */, self);
        v13 = 0x4173F8 /* "foo" */;
    } else if (self != 1 && self != 6) {
        if (self != 2 && self != 7) {
            if (self != 3 && self != 8) {
                if (self != 4 && self != 0xA) {
                    if (self == 9) {
                        v13 = 0x417378 /* "Modified Tracks" */;
                    } else if (self == 0xB) {
                        v13 = 0x417388 /* "Dirt Tracks" */;
                    } else if (self == 0xC) {
                        v13 = 0x417398 /* "Beat the Heat" */;
                    } else if (self == 0xD) {
                        v13 = 0x4173A8 /* "Race the Pro" */;
                    } else {
                        v13 = 0x417348 /* "Super Speedways" */;
                    }
                } else {
                    v13 = 0x417368 /* "Road Courses" */;
                }
            } else {
                v13 = 0x417358 /* "Short Courses" */;
            }
        } else {
            v13 = 0x417330 /* "Speedways (Lowbanked)" */;
        }
    } else {
        v13 = 0x417318 /* "Speedways (Highbanked)" */;
    }
    return ret(v13);
}
DECOMP_PORT(002B6848, 0)

// NameMenuKeysOpen
static void decomp_002B6908(void) {
    Frame frame(0x10);
    call(f_00271420, 0x2B6918, 0xC);
    call(f_002C5A38, 0x2B6920);
    call(f_00271420, 0x2B6928, 0x1F);
    return tail(frame, f_00271490, 0xC);
}
DECOMP_PORT(002B6908, 0)

// NameMenuLoop
static void decomp_002B6938(void) {
    Frame frame(0x1C0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp + 0x110) = self;
    i32(frame.sp + 0x114) = b;
    int32_t v14 = call(f_00119428, 0x2B6970, self);
    call(f_003A778C, 0x2B697C, frame.sp, v14);
    if (call(f_003A7E80, 0x2B698C, frame.sp, 0x4175A0 /* "Player-" */) != 0 || call(f_003A7E80, 0x2B69A4, frame.sp, 0x4175A8 /* "Guest" */) != 0 || call(f_003A7E80, 0x2B69BC, frame.sp, 0x4175B0 /* "Driver-" */) != 0) i8(frame.sp) = u8(0x417598);
    call(f_003A738C, 0x2B69E0, frame.sp, 0x4175B8);
    int32_t v53 = call(f_0012E870, 0x2B69F4, 0x4C, 0x4175C0 /* "name_chooser" */);
    i32(0x3D764C) = call(f_002C0A58, 0x2B6A08, v53, 1, frame.sp, 0);
    call(f_00273790, 0x2B6A24, frame.sp + 0x20, 0xA, 0x20);
    i32(frame.sp + 0x11C) = frame.sp + 0xD0;
    i32(frame.sp + 0x118) = frame.sp + 0xF0;
    call(f_00273988, 0x2B6A5C, frame.sp + 0x20, 0x4175D0 /* "ENTER NAME" */, 0);
    call(f_00273988, 0x2B6A6C, frame.sp + 0x20, 0x4175D0 /* "ENTER NAME" */, 0);
    call(f_00273988, 0x2B6A7C, frame.sp + 0x20, 0x4175D0 /* "ENTER NAME" */, 0);
    call(f_00273988, 0x2B6A8C, frame.sp + 0x20, 0x4175D0 /* "ENTER NAME" */, 0);
    call(f_00273988, 0x2B6A9C, frame.sp + 0x20, 0x4175D0 /* "ENTER NAME" */, 0);
    call(f_00273988, 0x2B6AAC, frame.sp + 0x20, 0x4175D0 /* "ENTER NAME" */, 0);
    call(f_00273988, 0x2B6ABC, frame.sp + 0x20, 0x4175D0 /* "ENTER NAME" */, 0);
    call(f_00273988, 0x2B6ACC, frame.sp + 0x20, 0x4175D0 /* "ENTER NAME" */, 0);
    call(f_00273988, 0x2B6ADC, frame.sp + 0x20, 0x4175D0 /* "ENTER NAME" */, 0);
    call(f_00273988, 0x2B6AEC, frame.sp + 0x20, 0x4175D0 /* "ENTER NAME" */, 0);
    i32(frame.sp + 0x44) = 8;
    i32(frame.sp + 0x4C) = 0;
    i32(frame.sp + 0x50) = 0;
    int32_t v146 = i32(0x3D764C);
    i32(frame.sp + 0x58) = 3;
    i32(frame.sp + 0x60) = 0x13;
    i32(frame.sp + 0x64) = 0;
    i32(frame.sp + 0x48) = 0x2B6908;
    i32(frame.sp + 0x6C) = 5;
    i32(frame.sp + 0x78) = 0;
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x5C) = frame.sp;
    i32(frame.sp + 0x80) = 0xA;
    i32(frame.sp + 0x70) = v146;
    i32(frame.sp + 0x8C) = 0;
    i32(frame.sp + 0x88) = 0;
    i32(frame.sp + 0x9C) = 2;
    i32(frame.sp + 0x94) = 8;
    i32(frame.sp + 0xA0) = 0;
    i32(frame.sp + 0x84) = frame.sp + 0x20;
    i32(frame.sp + 0x98) = 0x29FB78;
    i32(frame.sp + 0xB4) = 0x1B;
    i32(frame.sp + 0x54) = 0x4175E0 /* "player" */;
    i32(frame.sp + 0x68) = 0x4175E8 /* "namechooser" */;
    i32(frame.sp + 0x7C) = 0x4175F8 /* "circle_list" */;
    i32(frame.sp + 0xA8) = 6;
    i32(frame.sp + 0xB0) = -1;
    i32(frame.sp + 0x40) = 0x417598;
    i32(frame.sp + 0x90) = 0x417598;
    i32(frame.sp + 0xA4) = 0x417598;
    i32(frame.sp + 0xAC) = 0;
    uint64_t v166 = u64(0x4A8270);
    int32_t v167 = i32(0x4A8278);
    u64(frame.sp + 0xB8) = u64(0x4A8268);
    u64(frame.sp + 0xC0) = v166;
    i32(frame.sp + 0xC8) = v167;
    call(f_003A5FD0, 0x2B6BFC, i32(frame.sp + 0x118), 0, 0x14);
    i32(frame.sp + 0xF0) = 0x417608 /* "namenter.lyt" */;
    i32(frame.sp + 0xF4) = frame.sp + 0x40;
    i32(frame.sp + 0xF8) = 0x2B6D70;
    u64(frame.sp + 0xD0) = u64(frame.sp + 0xF0);
    u64(frame.sp + 0xD8) = u64(frame.sp + 0xF8);
    i32(frame.sp + 0xE0) = i32(frame.sp + 0x100);
    int32_t v179 = i32(frame.sp + 0x114);
    int32_t v180 = i32(frame.sp + 0x11C);
    if (v179 >= 0) {
        call(f_00335288, 0x2B6C54, v179);
        v180 = i32(frame.sp + 0x11C);
    }
    call(f_00270C10, 0x2B6C68, v180, -999, -999, 1);
    if (i32(frame.sp + 0x114) >= 0) call(f_00335288, 0x2B6C7C, -1);
    int32_t v197 = i32(0x3D764C);
    if (v197 != 0) call_at(i32(i32(v197 + 0x14) + 8), 0x2B6C9C, v197, 3, 0x3D0000);
    int32_t v206 = i32(frame.sp + 0x110);
    i32(0x3D764C) = 0;
    int32_t v207 = call(f_00119428, 0x2B6CAC, v206);
    if (call(f_003A7648, 0x2B6CB8, v207, frame.sp) != 0) {
        int32_t v217 = call(f_003A7648, 0x2B6CC8, frame.sp, 0x417598);
        int32_t v220 = i32(frame.sp + 0x110);
        if (v217 != 0) call(f_001193B0, 0x2B6CD8, frame.sp, v220);
    }
    return ret(call(f_00273890, 0x2B6CE4, frame.sp + 0x20, 2));
}
DECOMP_PORT(002B6938, kDiffNoResult)

// RecordsStaticInit3
static void decomp_002B6D18(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2B6D2C, 0x4A8280);
    i32(0x4A8264) = 0x7F000000;
    i32(0x4A8260) = (int32_t)0xFFFF0000u;
    i32(0x4A826C) = 0x7B;
    i32(0x4A8268) = 0;
    i32(0x4A8278) = 0;
    i32(0x4A8270) = 0;
    i32(0x4A8274) = 0;
    return ret((int32_t)0xFFFF0000u);
}
DECOMP_PORT(002B6D18, 0)

// NameMenuCheckDone
static void decomp_002B6D70(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v12;
    if (call(f_002C08F8, 0x2B6D8C, i32(0x3D764C)) == 0) {
        v12 = 0;
    } else {
        v12 = 1;
        i32(self) = -2;
    }
    return ret(v12);
}
DECOMP_PORT(002B6D70, 0)
