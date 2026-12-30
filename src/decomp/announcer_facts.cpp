// What the announcer knows about a race, and the sentences for it, first part.
// One function per question a sentence may ask: who leads, who wrecked last, how many laps remain. All read the race and the Eve.
// State: 0x4A15C4, 0x3D22D8, 0x3D22B0, 0x3D7220, 0x3D6124, 0x4A15C0, 0x496930, 0x3D6048, 0x3D7224, 0x4A0CED.
// Called by: announcer_events, announcer, announcer_lines, announcer_accidents.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/announcer.h"

extern "C" {
void f_00120C50(void), f_00120C80(void), f_00120D10(void), f_00120D40(void), f_00120DD8(void), f_00123890(void), f_0012F4F0(void);
void f_001BBEE8(void), f_001BC288(void), f_0023E0D8(void), f_0023E228(void), f_0023E7B8(void), f_0023ECC0(void), f_00257E38(void);
void f_00257E50(void), f_00258080(void), f_002663C0(void), f_002676B0(void), f_002679C0(void), f_002679E0(void), f_00267A20(void);
void f_00267A30(void), f_00267A40(void), f_00267A50(void), f_00267A70(void), f_00268490(void), f_00331E48(void), f_0039BB28(void);
void f_003A5FD0(void);
}

using namespace decomp_lang;

// AnnouncerCarInEvePlace
static void decomp_0023E7B8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v44;
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x23E7EC, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t v18 = announcer::eve_driver_count();
    int32_t i = 0;
    if (v18 > 0) {
        int32_t v21 = i * 0x10;
        for (;;) {
            ++i;
            if (i32(v21 + 0x496754) == self) {
                int32_t j = 0;
                if (announcer::car_count() != 0) {
                    int32_t v27 = v21 + 0x496750;
                    for (;;) {
                        int32_t driver = call(f_001BBEE8, 0x23E850, j);
                        int32_t v36 = call_at(i32(i32(driver) + 0x1C), 0x23E864, driver);
                        int32_t v42 = announcer::car_count();
                        if (i32(v36 + 0x248) == i32(v27)) {
                            v44 = j;
                            return ret(v44);
                        }
                        ++j;
                        if (j >= v42) break;
                    }
                }
                call(f_00331E48, 0x23E894, 0x40AEB0 /* "Driver in eve pos %d isn't in current race! Fooing result!" */, self);
                v44 = 0;
                return ret(v44);
            }
            if (i >= v18) break;
            v21 = i * 0x10;
        }
    }
    call(f_00331E48, 0x23E8B8, 0x40AEF0 /* "Announce: get_car_by_eve_pos() found no car in %d place!" */, self, v18);
    v44 = 0;
    return ret(v44);
}
DECOMP_PORT(0023E7B8, 0)

// AnnouncerCodeForName
static void decomp_0023E8D8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    Num r66;
    Num r67;
    Num r68;
    Num r69;
    Num r70;
    Num r71;
    Num r72;
    Num r76;
    int32_t v16;
    Num r81;
    int32_t driver;
    Num r84;
    int32_t v25;
    Num r91;
    int32_t driver2;
    Num r98;
    int32_t v37;
    Num r105;
    Num r48;
    Num r112;
    int32_t v115;
    Num r57;
    Num r60;
    v16 = 6;
    if (i32(self) != 0xB) {
        driver = call(f_001BBEE8, 0x23E91C, i32(self + 4));
        v25 = call_at(i32(i32(driver) + 0x1C), 0x23E930, driver);
        driver2 = call(f_001BBEE8, 0x23E93C, i32(self + 0x34));
        v37 = call_at(i32(i32(driver2) + 0x1C), 0x23E950, driver2);
        r48 = f32(v25 + 0x88) - f32(v37 + 0x88);
        f32(frame.sp) = r48;
        r57 = f32(v25 + 0x8C) - f32(v37 + 0x8C);
        f32(frame.sp + 4) = r57;
        r60 = f32(v25 + 0x90) - f32(v37 + 0x90);
        r66 = 1.0f / max(sqrt(r48 * r48 + r57 * r57 + r60 * r60), 0.001f);
        r67 = r60 * r66;
        r68 = r48 * r66;
        r69 = r57 * r66;
        f32(frame.sp + 8) = r67;
        f32(frame.sp) = r68;
        f32(frame.sp + 4) = r69;
        r70 = f32(v37 + 0x7C);
        r71 = f32(v37 + 0x84);
        r72 = f32(v37 + 0x80);
        r76 = r70 * r68 + r72 * r69 + r71 * r67;
        r81 = f32(v25 + 0x7C) * r70 + f32(v25 + 0x80) * r72 + f32(v25 + 0x84) * r71;
        r84 = call_f(f_0039BB28, 0x23EA14, Num(0.6108653f));
        r91 = call_f(f_0039BB28, 0x23EA28, Num(1.5707965f));
        r98 = call_f(f_0039BB28, 0x23EA3C, Num(2.7052605f));
        r105 = call_f(f_0039BB28, 0x23EA50, Num(0.78539824f));
        r112 = call_f(f_0039BB28, 0x23EA64, Num(2.3561947f));
        if (!(r84 < r76)) {
            if (!(r91 < r76)) {
                if (r98 < r76) {
                    v115 = 5;
                    if (r105 < r81 || !(r112 < r81)) goto L23EB44;
                    v115 = 0;
                    goto L23EB44;
                }
                v115 = 3;
                if (r105 < r81) goto L23EB44;
                v115 = 1;
                if (!(r112 < r81)) {
                    v115 = 4;
                    goto L23EB44;
                }
            } else {
                v115 = 5;
                if (r105 < r81) goto L23EB44;
                v115 = 0;
                if (!(r112 < r81)) {
                    v115 = 5;
                    goto L23EB44;
                }
            }
        } else {
            v115 = 3;
            if (!(r105 < r81)) {
                v115 = 0;
                if (!(r112 < r81)) {
                    v115 = 2;
                    goto L23EB44;
                }
            }
        }
        call(f_00257E50, 0x23EB38, self + 4, self + 0x34);
L23EB44:
        if (call(f_00258080, 0x23EB4C, i32(self + 4)) != 0) call(f_00257E50, 0x23EB5C, self + 4, self + 0x34);
        v16 = v115;
    }
    return ret(v16);
}
DECOMP_PORT(0023E8D8, 0)

// AnnouncerNameWording
static void decomp_0023EB90(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t driver = call(f_001BBEE8, 0x23EBC4, self);
    int32_t v23 = call_at(i32(i32(driver) + 0x10), 0x23EBD8, driver);
    int32_t v26 = i32(v23);
    int32_t driver2 = call(f_001BBEE8, 0x23EBE4, b);
    int32_t v35 = call_at(i32(i32(driver2) + 0x10), 0x23EBF8, driver2);
    int32_t v38 = i32(v35);
    int32_t v39 = v26 - v38;
    if (v39 < 0) v39 = 0 - v39;
    int32_t v42 = 0;
    if (v39 < 2) {
        int32_t driver3 = call(f_001BBEE8, 0x23EC1C, self);
        int32_t v51 = call_at(i32(i32(driver3) + 0x18), 0x23EC30, driver3);
        Num r54 = f32(v51 + 0x4C);
        int32_t driver4 = call(f_001BBEE8, 0x23EC3C, b);
        int32_t v63 = call_at(i32(i32(driver4) + 0x18), 0x23EC50, driver4);
        Num r66 = f32(v63 + 0x4C);
        Num r69 = call_f(f_001BC288, 0x23EC58);
        if (v38 >= v26) {
            if (v26 < v38) r66 += r69;
        } else {
            r54 += r69;
        }
        v42 = 0;
        if (abs(r66 - r54) < x0) v42 = 1;
    }
    return ret(v42);
}
DECOMP_PORT(0023EB90, 0)

// AnnouncerSaySentence
static void decomp_0023ECC0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v73;
    int32_t v77;
    uint64_t v16;
    uint64_t v17;
    int32_t v23;
    int32_t v24;
    int32_t v25;
    int32_t v32;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v42;
    int32_t v45;
    int32_t v46;
    int32_t v47;
    int32_t v52;
    int32_t v55;
    int32_t v59;
    v16 = u64(c + 8);
    v17 = u64(c + 0x10);
    u64(frame.sp) = u64(c);
    u64(frame.sp + 8) = v16;
    u64(frame.sp + 0x10) = v17;
    v23 = call(f_0012F4F0, 0x23ED28, 5, b);
    v24 = v23;
    v25 = i32(frame.sp);
    for (;;) {
        if (v25 != 0) break;
        v32 = v23 + 1;
        if (call(f_0023E0D8, 0x23ED4C, self + v23 * 0x20) != 0) break;
        v23 = modulo(v32, b);
        if (v23 == v24) goto L23EE20;
        v25 = i32(frame.sp);
    }
    v37 = v23 * 0x20;
    if (v23 >= 0) {
        v38 = i32(frame.sp);
        v39 = v37 + self;
        v42 = 0;
        if (i32(v39) != 0x1452) {
            v45 = v39;
            v46 = i32(0x3D2420);
            for (;;) {
                v47 = i32(v45);
                v52 = v47;
                if (call(f_002679C0, 0x23EDA4, v47) != 0) {
                    v55 = call(f_002663C0, 0x23EDB8, v46, v52, v38);
                    if (v55 == 0) {
                        ++v42;
                        goto L23EDF4;
                    }
                    v47 = i32(v55 + 4);
                }
                v59 = call(f_002676B0, 0x23EDCC, v47);
                call(f_0023E228, 0x23EDD4, v59);
                if ((uint32_t)v47 < (uint32_t)0x1451) f32(v46 + v47 * 4 + 0x51AC) = announcer::race_time();
                ++v42;
L23EDF4:
                v73 = v42 * 4;
                if (v42 >= 8) break;
                v45 = v73 + v39;
                v46 = i32(0x3D2420);
                if (i32(v45) == 0x1452) break;
            }
        }
        v77 = 1;
        return ret(v77);
    }
L23EE20:
    v77 = 0;
    return ret(v77);
}
DECOMP_PORT(0023ECC0, 0)

// AnnouncerForgetAll
static void decomp_0023EE48(void) {
    Frame frame(0x30);
    i32(0x3D22D0) = 0;
    announcer::last_event_time() = -999.0f;
    call(f_003A5FD0, 0x23EE90, 0x3D6048, 0, 0xDC);
    call(f_003A5FD0, 0x23EEA0, 0x3D7220, 0, 0x18);
    call(f_003A5FD0, 0x23EEB4, 0x4A0D58, 0, 0x850);
    announcer::node() = -1;
    announcer::event() = 0;
    announcer::event_car() = -1;
    i32(0x3D7234) = 0;
    i32(0x3D7230) = -1;
    i32(0x3D722C) = -1;
    announcer::event_other_car() = -1;
    return ret(-1);
}
DECOMP_PORT(0023EE48, kDiffNoResult)

// AnnounceNode0Check
static void decomp_0023EEF8(void) {
    Frame frame(0x50);
    int32_t v15;
    int32_t v51;
    int32_t v58;
    if (u8(announcer::car_places() + announcer_facts::car()) != 1) {
        int32_t v17 = announcer::laps_to_go();
        if (v17 != 0) {
            int32_t v20 = announcer::lap_count();
            if (v17 != (v20 + (int32_t)((uint32_t)v20 >> 0x1F)) >> 1) {
                int32_t v27 = announcer_facts::other_car();
                if (announcer::has_eve_drivers() == 0) {
                    call(f_00120D10, 0x23EFA0, 0x496750, kKeep, 0x3D6048);
                    announcer::has_eve_drivers() = 1;
                }
                int32_t driver = call(f_001BBEE8, 0x23EFB8, v27);
                int32_t v42 = call_at(i32(i32(driver) + 0x1C), 0x23EFCC, driver);
                int32_t v45 = i32(v42 + 0x248);
                if (announcer::has_eve_drivers() != 0) {
                    v51 = announcer::eve_driver_count();
                } else {
                    call(f_00120D10, 0x23EFE4, 0x496750);
                    announcer::has_eve_drivers() = 1;
                    v51 = announcer::eve_driver_count();
                }
                int32_t i = 0;
                if (v51 <= 0) {
                    v58 = 0;
                } else {
                    int32_t v55 = i * 0x10;
                    for (;;) {
                        v58 = i;
                        if (i32(v55 + 0x496750) == v45) break;
                        ++i;
                        v55 = i * 0x10;
                        if (i >= v51) {
                            v58 = 0;
                            break;
                        }
                    }
                }
                v15 = 0x41;
                if (i32(v58 * 0x10 + 0x496754) == 1) v15 = 0x12;
                announcer::node() = v15;
            } else {
                v15 = 0x22;
                announcer::node() = 0x22;
            }
        } else {
            v15 = 2;
            announcer::node() = 2;
        }
    } else {
        v15 = 0x3D0000;
        announcer::node() = 1;
    }
    return ret(v15);
}
DECOMP_PORT(0023EEF8, 0)

// AnnounceNode8Say
static void decomp_0023F070(void) {
    Frame frame(0x710);
    int32_t v320;
    int32_t driver = call(f_001BBEE8, 0x23F09C, announcer_facts::car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x23F0B0, driver);
    int32_t v21 = frame.sp + 0x360;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x23F0C8, v21, 0, 0x20);
    int32_t v30 = call(f_00267A50, 0x23F0D0, v22);
    i32(frame.sp + 0x368) = 0x1452;
    i32(frame.sp + 0x360) = v30;
    i32(frame.sp + 0x364) = 0x133B;
    call(f_003A5FD0, 0x23F0F0, frame.sp + 0x380, 0, 0x20);
    i32(frame.sp + 0x380) = 0x1341;
    int32_t v42 = call(f_00267A20, 0x23F100, v22);
    i32(frame.sp + 0x388) = 0x1452;
    i32(frame.sp + 0x384) = v42;
    call(f_003A5FD0, 0x23F118, frame.sp + 0x3A0, 0, 0x20);
    i32(frame.sp + 0x3A0) = 0x1348;
    int32_t v53 = call(f_00267A40, 0x23F128, v22);
    i32(frame.sp + 0x3A8) = 0x1452;
    i32(frame.sp + 0x3A4) = v53;
    call(f_003A5FD0, 0x23F140, frame.sp + 0x3C0, 0, 0x20);
    i32(frame.sp + 0x3C0) = 0x1349;
    int32_t v64 = call(f_00267A20, 0x23F150, v22);
    i32(frame.sp + 0x3C8) = 0x1452;
    i32(frame.sp + 0x3C4) = v64;
    call(f_003A5FD0, 0x23F168, frame.sp + 0x3E0, 0, 0x20);
    i32(frame.sp + 0x3E4) = 0x1452;
    i32(frame.sp + 0x3E0) = 0x134A;
    call(f_003A5FD0, 0x23F184, frame.sp + 0x400, 0, 0x20);
    int32_t v81 = call(f_00267A30, 0x23F18C, v22);
    i32(frame.sp + 0x408) = 0x1452;
    i32(frame.sp + 0x400) = v81;
    i32(frame.sp + 0x404) = 0x134B;
    call(f_003A5FD0, 0x23F1AC, frame.sp + 0x420, 0, 0x20);
    int32_t v92 = call(f_00267A50, 0x23F1B4, v22);
    i32(frame.sp + 0x428) = 0x1452;
    i32(frame.sp + 0x420) = v92;
    i32(frame.sp + 0x424) = 0x134C;
    call(f_003A5FD0, 0x23F1D4, frame.sp + 0x440, 0, 0x20);
    i32(frame.sp + 0x444) = 0x1452;
    i32(frame.sp + 0x440) = 0x134D;
    call(f_003A5FD0, 0x23F1F0, frame.sp + 0x460, 0, 0x20);
    i32(frame.sp + 0x460) = 0x132F;
    int32_t v111 = call(f_00267A40, 0x23F200, v22);
    i32(frame.sp + 0x468) = 0x1452;
    i32(frame.sp + 0x464) = v111;
    call(f_003A5FD0, 0x23F218, frame.sp + 0x480, 0, 0x20);
    int32_t v121 = call(f_00267A50, 0x23F220, v22);
    i32(frame.sp + 0x488) = 0x1452;
    i32(frame.sp + 0x480) = v121;
    i32(frame.sp + 0x484) = 0x1330;
    call(f_003A5FD0, 0x23F240, frame.sp + 0x4A0, 0, 0x20);
    int32_t v132 = call(f_00267A50, 0x23F248, v22);
    i32(frame.sp + 0x4A8) = 0x1452;
    i32(frame.sp + 0x4A0) = v132;
    i32(frame.sp + 0x4A4) = 0x1331;
    call(f_003A5FD0, 0x23F268, frame.sp + 0x4C0, 0, 0x20);
    int32_t v143 = call(f_00267A30, 0x23F270, v22);
    i32(frame.sp + 0x4C8) = 0x1452;
    i32(frame.sp + 0x4C0) = v143;
    i32(frame.sp + 0x4C4) = 0x1332;
    call(f_003A5FD0, 0x23F290, frame.sp + 0x4E0, 0, 0x20);
    int32_t v154 = call(f_00267A50, 0x23F298, v22);
    i32(frame.sp + 0x4E8) = 0x1452;
    i32(frame.sp + 0x4E0) = v154;
    i32(frame.sp + 0x4E4) = 0x1333;
    call(f_003A5FD0, 0x23F2B8, frame.sp + 0x500, 0, 0x20);
    int32_t v165 = call(f_00267A50, 0x23F2C0, v22);
    i32(frame.sp + 0x508) = 0x1452;
    i32(frame.sp + 0x500) = v165;
    i32(frame.sp + 0x504) = 0x1334;
    call(f_003A5FD0, 0x23F2E0, frame.sp + 0x520, 0, 0x20);
    i32(frame.sp + 0x524) = 0x1452;
    i32(frame.sp + 0x520) = 0x1335;
    call(f_003A5FD0, 0x23F2FC, frame.sp + 0x540, 0, 0x20);
    i32(frame.sp + 0x540) = 0x1336;
    int32_t v184 = call(f_00267A30, 0x23F30C, v22);
    i32(frame.sp + 0x54C) = 0x1452;
    i32(frame.sp + 0x544) = v184;
    i32(frame.sp + 0x548) = 0x1337;
    call(f_003A5FD0, 0x23F32C, frame.sp + 0x560, 0, 0x20);
    i32(frame.sp + 0x560) = 0x1338;
    int32_t v196 = call(f_00267A20, 0x23F33C, v22);
    i32(frame.sp + 0x56C) = 0x1452;
    i32(frame.sp + 0x564) = v196;
    i32(frame.sp + 0x568) = 0x1339;
    call(f_003A5FD0, 0x23F35C, frame.sp + 0x580, 0, 0x20);
    int32_t v207 = call(f_00267A30, 0x23F364, v22);
    i32(frame.sp + 0x588) = 0x1452;
    i32(frame.sp + 0x580) = v207;
    i32(frame.sp + 0x584) = 0x133A;
    call(f_003A5FD0, 0x23F384, frame.sp + 0x5A0, 0, 0x20);
    int32_t v218 = call(f_00267A50, 0x23F38C, v22);
    i32(frame.sp + 0x5A8) = 0x1452;
    i32(frame.sp + 0x5A0) = v218;
    i32(frame.sp + 0x5A4) = 0x133C;
    call(f_003A5FD0, 0x23F3AC, frame.sp + 0x5C0, 0, 0x20);
    int32_t v229 = call(f_00267A50, 0x23F3B4, v22);
    i32(frame.sp + 0x5C8) = 0x1452;
    i32(frame.sp + 0x5C0) = v229;
    i32(frame.sp + 0x5C4) = 0x133D;
    call(f_003A5FD0, 0x23F3D4, frame.sp + 0x5E0, 0, 0x20);
    i32(frame.sp + 0x5E0) = 0x133E;
    int32_t v241 = call(f_00267A50, 0x23F3E4, v22);
    i32(frame.sp + 0x5EC) = 0x1452;
    i32(frame.sp + 0x5E4) = v241;
    i32(frame.sp + 0x5E8) = 0x133F;
    call(f_003A5FD0, 0x23F404, frame.sp + 0x600, 0, 0x20);
    i32(frame.sp + 0x600) = 0x1340;
    int32_t v253 = call(f_00267A40, 0x23F414, v22);
    i32(frame.sp + 0x608) = 0x1452;
    i32(frame.sp + 0x604) = v253;
    call(f_003A5FD0, 0x23F42C, frame.sp + 0x620, 0, 0x20);
    i32(frame.sp + 0x624) = 0x1452;
    i32(frame.sp + 0x620) = 0x1342;
    call(f_003A5FD0, 0x23F448, frame.sp + 0x640, 0, 0x20);
    int32_t v270 = call(f_00267A30, 0x23F450, v22);
    i32(frame.sp + 0x648) = 0x1452;
    i32(frame.sp + 0x640) = v270;
    i32(frame.sp + 0x644) = 0x1343;
    call(f_003A5FD0, 0x23F470, frame.sp + 0x660, 0, 0x20);
    i32(frame.sp + 0x660) = 0x1344;
    int32_t v282 = call(f_00267A40, 0x23F480, v22);
    i32(frame.sp + 0x66C) = 0x1452;
    i32(frame.sp + 0x664) = v282;
    i32(frame.sp + 0x668) = 0x1345;
    call(f_003A5FD0, 0x23F4A0, frame.sp + 0x680, 0, 0x20);
    i32(frame.sp + 0x680) = 0x1346;
    int32_t v294 = call(f_00267A20, 0x23F4B0, v22);
    i32(frame.sp + 0x688) = 0x1452;
    i32(frame.sp + 0x684) = v294;
    call(f_003A5FD0, 0x23F4C8, frame.sp + 0x6A0, 0, 0x20);
    i32(frame.sp + 0x6A0) = call(f_00267A30, 0x23F4D0, v22);
    i32(frame.sp + 0x6A4) = 0x1347;
    int32_t v309 = frame.sp;
    i32(frame.sp + 0x6A8) = 0x1452;
    for (;;) {
        uint64_t v314 = u64(v21 + 8);
        uint64_t v315 = u64(v21 + 0x10);
        uint64_t v316 = u64(v21 + 0x18);
        u64(v309) = u64(v21);
        u64(v309 + 8) = v314;
        u64(v309 + 0x10) = v315;
        u64(v309 + 0x18) = v316;
        v21 += 0x20;
        v309 += 0x20;
        if (v21 == frame.sp + 0x6C0) {
            if (announcer::uses_copy() == 0) {
                v320 = 0x3D7220;
            } else {
                v320 = 0x4A15A8;
            }
            uint64_t v323 = u64(v320 + 8);
            uint64_t v324 = u64(v320 + 0x10);
            u64(frame.sp + 0x360) = u64(v320);
            u64(frame.sp + 0x368) = v323;
            u64(frame.sp + 0x370) = v324;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x3A0) = u64(frame.sp + 0x360);
                u64(frame.sp + 0x3A8) = u64(frame.sp + 0x368);
                u64(frame.sp + 0x3B0) = u64(frame.sp + 0x370);
                announcer::spoke() = call(f_0023ECC0, 0x23F5C0, frame.sp, 0x1B, frame.sp + 0x3A0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x61;
            return ret(0x61);
        }
    }
}
DECOMP_PORT(0023F070, 0)

// AnnounceNode9Check
static void decomp_0023F5F8(void) {
    Frame frame(0xB0);
    int32_t v51;
    int32_t v57;
    int32_t v100;
    int32_t v103;
    int32_t v107;
    int32_t v13 = call(f_00120C80, 0x23F62C);
    int32_t v19 = announcer_facts::car();
    int32_t v23 = u8(announcer::car_places() + v19);
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x23F65C, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver = call(f_001BBEE8, 0x23F674, v19);
    int32_t v39 = call_at(i32(i32(driver) + 0x1C), 0x23F688, driver);
    int32_t v42 = i32(v39 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v51 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x23F6A4, 0x496750);
        announcer::has_eve_drivers() = 1;
        v51 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v51 <= 0) {
        v57 = 0;
    } else {
        int32_t v54 = i * 0x10;
        for (;;) {
            v57 = i;
            if (i32(v54 + 0x496750) == v42) break;
            ++i;
            v54 = i * 0x10;
            if (i >= v51) {
                v57 = 0;
                break;
            }
        }
    }
    int32_t v64 = i32(v57 * 0x10 + 0x496758);
    int32_t v65 = 0;
    int32_t v66 = call(f_00123890, 0x23F714, v13, v23);
    int32_t v69 = 0;
    int32_t v72 = announcer::car_count();
    i32(frame.sp) = v64 + v66;
    if (v72 != 0) {
        for (;;) {
            if (v65 == announcer_facts::car()) {
                v103 = v65 + 1;
            } else {
                int32_t v78 = v65;
                if (announcer::has_eve_drivers() == 0) {
                    call(f_00120D10, 0x23F758, 0x496750);
                    announcer::has_eve_drivers() = 1;
                    v78 = v65;
                }
                int32_t driver2 = call(f_001BBEE8, 0x23F768, v78);
                int32_t v91 = call_at(i32(i32(driver2) + 0x1C), 0x23F77C, driver2);
                int32_t v94 = i32(v91 + 0x248);
                if (announcer::has_eve_drivers() != 0) {
                    v100 = announcer::eve_driver_count();
                } else {
                    call(f_00120D10, 0x23F794, 0x496750);
                    announcer::has_eve_drivers() = 1;
                    v100 = announcer::eve_driver_count();
                }
                int32_t j = 0;
                if (v100 <= 0) {
                    v103 = v65 + 1;
                    v107 = 0;
                } else {
                    v103 = v65 + 1;
                    int32_t v104 = j * 0x10;
                    for (;;) {
                        v107 = j;
                        if (i32(v104 + 0x496750) == v94) break;
                        ++j;
                        v104 = j * 0x10;
                        if (j >= v100) {
                            v107 = 0;
                            break;
                        }
                    }
                }
                int32_t v114 = i32(v107 * 0x10 + 0x496758);
                int32_t v121 = v114 + call(f_00123890, 0x23F808, v13, u8(announcer::car_places() + v65));
                v69 = v69 < v121 ? v121 : v69;
            }
            v65 = v103;
            if (v65 >= announcer::car_count()) break;
        }
    }
    int32_t v129 = 0xE;
    if (v69 >= i32(frame.sp)) {
        v129 = 4;
        announcer::node() = 4;
    } else {
        announcer::node() = v129;
    }
    return ret(v129);
}
DECOMP_PORT(0023F5F8, 0)

// AnnounceNode10Check
static void decomp_0023F890(void) {
    Frame frame(0xB0);
    int32_t v142;
    int32_t v145;
    int32_t v149;
    int32_t v44;
    int32_t v50;
    int32_t v93;
    int32_t v99;
    int32_t v6 = announcer_facts::car();
    int32_t v9 = 0;
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x23F8E0, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver = call(f_001BBEE8, 0x23F8F8, v6);
    int32_t v32 = call_at(i32(i32(driver) + 0x1C), 0x23F90C, driver);
    int32_t v35 = i32(v32 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v44 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x23F928, 0x496750);
        announcer::has_eve_drivers() = 1;
        v44 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v44 <= 0) {
        v50 = 0;
    } else {
        int32_t v47 = i * 0x10;
        for (;;) {
            v50 = i;
            if (i32(v47 + 0x496750) == v35) break;
            ++i;
            v47 = i * 0x10;
            if (i >= v44) {
                v50 = 0;
                break;
            }
        }
    }
    if (i32(v50 * 0x10 + 0x496754) >= 2) {
        int32_t v57 = call(f_00120C80, 0x23F998, kKeep, v44, 0x496754);
        int32_t v64 = announcer_facts::car();
        int32_t v68 = u8(announcer::car_places() + v64);
        if (announcer::has_eve_drivers() == 0) {
            call(f_00120D10, 0x23F9C8, 0x496750);
            announcer::has_eve_drivers() = 1;
        }
        int32_t driver2 = call(f_001BBEE8, 0x23F9D8, v64);
        int32_t v83 = call_at(i32(i32(driver2) + 0x1C), 0x23F9EC, driver2);
        int32_t v86 = i32(v83 + 0x248);
        if (announcer::has_eve_drivers() != 0) {
            v93 = announcer::eve_driver_count();
        } else {
            call(f_00120D10, 0x23FA04, 0x496750);
            announcer::has_eve_drivers() = 1;
            v93 = announcer::eve_driver_count();
        }
        int32_t j = 0;
        if (v93 <= 0) {
            v99 = 0;
        } else {
            int32_t v96 = j * 0x10;
            for (;;) {
                v99 = j;
                if (i32(v96 + 0x496750) == v86) break;
                ++j;
                v96 = j * 0x10;
                if (j >= v93) {
                    v99 = 0;
                    break;
                }
            }
        }
        int32_t v106 = i32(v99 * 0x10 + 0x496758);
        int32_t v107 = 0;
        int32_t v108 = call(f_00123890, 0x23FA6C, v57, v68);
        int32_t v111 = 0;
        int32_t v114 = announcer::car_count();
        i32(frame.sp) = v106 + v108;
        if (v114 != 0) {
            for (;;) {
                if (v107 == announcer_facts::car()) {
                    v145 = v107 + 1;
                } else {
                    int32_t v120 = v107;
                    if (announcer::has_eve_drivers() == 0) {
                        call(f_00120D10, 0x23FAB0, 0x496750);
                        announcer::has_eve_drivers() = 1;
                        v120 = v107;
                    }
                    int32_t driver3 = call(f_001BBEE8, 0x23FAC0, v120);
                    int32_t v133 = call_at(i32(i32(driver3) + 0x1C), 0x23FAD4, driver3);
                    int32_t v136 = i32(v133 + 0x248);
                    if (announcer::has_eve_drivers() != 0) {
                        v142 = announcer::eve_driver_count();
                    } else {
                        call(f_00120D10, 0x23FAEC, 0x496750);
                        announcer::has_eve_drivers() = 1;
                        v142 = announcer::eve_driver_count();
                    }
                    int32_t k = 0;
                    if (v142 <= 0) {
                        v145 = v107 + 1;
                        v149 = 0;
                    } else {
                        v145 = v107 + 1;
                        int32_t v146 = k * 0x10;
                        for (;;) {
                            v149 = k;
                            if (i32(v146 + 0x496750) == v136) break;
                            ++k;
                            v146 = k * 0x10;
                            if (k >= v142) {
                                v149 = 0;
                                break;
                            }
                        }
                    }
                    int32_t v156 = i32(v149 * 0x10 + 0x496758);
                    int32_t v163 = v156 + call(f_00123890, 0x23FB60, v57, u8(announcer::car_places() + v107));
                    v111 = v111 < v163 ? v163 : v111;
                }
                v107 = v145;
                if (v107 >= announcer::car_count()) break;
            }
        }
        v9 = v111 < i32(frame.sp);
    }
    int32_t v169 = 0xF;
    if (v9 == 0) {
        v169 = 5;
        announcer::node() = 5;
    } else {
        announcer::node() = v169;
    }
    return ret(v169);
}
DECOMP_PORT(0023F890, 0)

// AnnounceNode12Check
static void decomp_0023FBE8(void) {
    Frame frame(0x40);
    int32_t v35;
    int32_t v42;
    int32_t v9 = announcer_facts::other_car();
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x23FC1C, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver = call(f_001BBEE8, 0x23FC38, v9);
    int32_t v25 = call_at(i32(i32(driver) + 0x1C), 0x23FC4C, driver);
    int32_t v28 = i32(v25 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v35 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x23FC64, 0x496750);
        announcer::has_eve_drivers() = 1;
        v35 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v35 <= 0) {
        v42 = 0;
    } else {
        int32_t v39 = i * 0x10;
        for (;;) {
            v42 = i;
            if (i32(v39 + 0x496750) == v28) break;
            ++i;
            v39 = i * 0x10;
            if (i >= v35) {
                v42 = 0;
                break;
            }
        }
    }
    int32_t v49 = 7;
    if (i32(v42 * 0x10 + 0x496754) == 1) v49 = 0x11;
    announcer::node() = v49;
    return ret(v49);
}
DECOMP_PORT(0023FBE8, 0)

// AnnounceNode13Say
static void decomp_0023FCF8(void) {
    Frame frame(0x2D0);
    int32_t v150;
    int32_t driver = call(f_001BBEE8, 0x23FD24, announcer_facts::car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x23FD38, driver);
    int32_t v21 = frame.sp + 0x140;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x23FD50, v21, 0, 0x20);
    int32_t v30 = call(f_00267A50, 0x23FD58, v22);
    i32(frame.sp + 0x148) = 0x1452;
    i32(frame.sp + 0x140) = v30;
    i32(frame.sp + 0x144) = 0xE8F;
    call(f_003A5FD0, 0x23FD78, frame.sp + 0x160, 0, 0x20);
    int32_t v41 = call(f_00267A50, 0x23FD80, v22);
    i32(frame.sp + 0x168) = 0x1452;
    i32(frame.sp + 0x160) = v41;
    i32(frame.sp + 0x164) = 0xE92;
    call(f_003A5FD0, 0x23FDA0, frame.sp + 0x180, 0, 0x20);
    i32(frame.sp + 0x180) = 0xE93;
    int32_t v53 = call(f_00267A40, 0x23FDB0, v22);
    i32(frame.sp + 0x188) = 0x1452;
    i32(frame.sp + 0x184) = v53;
    call(f_003A5FD0, 0x23FDC8, frame.sp + 0x1A0, 0, 0x20);
    int32_t v63 = call(f_00267A50, 0x23FDD0, v22);
    i32(frame.sp + 0x1A8) = 0x1452;
    i32(frame.sp + 0x1A0) = v63;
    i32(frame.sp + 0x1A4) = 0xE94;
    call(f_003A5FD0, 0x23FDF0, frame.sp + 0x1C0, 0, 0x20);
    i32(frame.sp + 0x1C0) = 0xE95;
    int32_t v75 = call(f_00267A40, 0x23FE00, v22);
    i32(frame.sp + 0x1CC) = 0x1452;
    i32(frame.sp + 0x1C4) = v75;
    i32(frame.sp + 0x1C8) = 0xE96;
    call(f_003A5FD0, 0x23FE20, frame.sp + 0x1E0, 0, 0x20);
    int32_t v86 = call(f_00267A50, 0x23FE28, v22);
    i32(frame.sp + 0x1E8) = 0x1452;
    i32(frame.sp + 0x1E0) = v86;
    i32(frame.sp + 0x1E4) = 0xE97;
    call(f_003A5FD0, 0x23FE48, frame.sp + 0x200, 0, 0x20);
    i32(frame.sp + 0x200) = 0xE98;
    int32_t v98 = call(f_00267A50, 0x23FE58, v22);
    i32(frame.sp + 0x20C) = 0x1452;
    i32(frame.sp + 0x204) = v98;
    i32(frame.sp + 0x208) = 0xE99;
    call(f_003A5FD0, 0x23FE78, frame.sp + 0x220, 0, 0x20);
    i32(frame.sp + 0x220) = 0xE9A;
    int32_t v110 = call(f_00267A40, 0x23FE88, v22);
    i32(frame.sp + 0x22C) = 0x1452;
    i32(frame.sp + 0x224) = v110;
    i32(frame.sp + 0x228) = 0xE9B;
    call(f_003A5FD0, 0x23FEA8, frame.sp + 0x240, 0, 0x20);
    i32(frame.sp + 0x240) = 0xE8D;
    int32_t v122 = call(f_00267A40, 0x23FEB8, v22);
    i32(frame.sp + 0x24C) = 0x1452;
    i32(frame.sp + 0x244) = v122;
    i32(frame.sp + 0x248) = 0xE8E;
    call(f_003A5FD0, 0x23FED8, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x260) = 0xE90;
    i32(frame.sp + 0x264) = call(f_00267A40, 0x23FEEC, v22);
    i32(frame.sp + 0x268) = 0xE91;
    int32_t v139 = frame.sp;
    i32(frame.sp + 0x26C) = 0x1452;
    for (;;) {
        uint64_t v144 = u64(v21 + 8);
        uint64_t v145 = u64(v21 + 0x10);
        uint64_t v146 = u64(v21 + 0x18);
        u64(v139) = u64(v21);
        u64(v139 + 8) = v144;
        u64(v139 + 0x10) = v145;
        u64(v139 + 0x18) = v146;
        v21 += 0x20;
        v139 += 0x20;
        if (v21 == frame.sp + 0x280) {
            if (announcer::uses_copy() == 0) {
                v150 = 0x3D7220;
            } else {
                v150 = 0x4A15A8;
            }
            uint64_t v153 = u64(v150 + 8);
            uint64_t v154 = u64(v150 + 0x10);
            u64(frame.sp + 0x140) = u64(v150);
            u64(frame.sp + 0x148) = v153;
            u64(frame.sp + 0x150) = v154;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x180) = u64(frame.sp + 0x140);
                u64(frame.sp + 0x188) = u64(frame.sp + 0x148);
                u64(frame.sp + 0x190) = u64(frame.sp + 0x150);
                announcer::spoke() = call(f_0023ECC0, 0x23FFD8, frame.sp, 0xA, frame.sp + 0x180);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x61;
            return ret(0x61);
        }
    }
}
DECOMP_PORT(0023FCF8, 0)

// AnnounceNode14Say
static void decomp_00240010(void) {
    Frame frame(0xB0);
    int32_t v50;
    int32_t driver = call(f_001BBEE8, 0x240030, announcer_facts::car());
    int32_t v15 = call_at(i32(i32(driver) + 0x1C), 0x240044, driver);
    int32_t v19 = i32(v15 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x240050, announcer_facts::other_car());
    call_at(i32(i32(driver2) + 0x1C), 0x240064, driver2);
    call(f_003A5FD0, 0x240074, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = call(f_00267A50, 0x24007C, v19);
    i32(frame.sp + 0x24) = 0xEA8;
    i32(frame.sp + 0x28) = 0x1452;
    int32_t v43 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v43 == 0) {
        v50 = 0x3D7220;
    } else {
        v50 = 0x4A15A8;
    }
    uint64_t v53 = u64(v50 + 8);
    uint64_t v54 = u64(v50 + 0x10);
    u64(frame.sp + 0x20) = u64(v50);
    u64(frame.sp + 0x28) = v53;
    u64(frame.sp + 0x30) = v54;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x240170, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00240010, 0)

// AnnounceNode15Say
static void decomp_002401A8(void) {
    Frame frame(0xA0);
    int32_t v25;
    int32_t driver = call(f_001BBEE8, 0x2401C0, announcer_facts::car());
    call_at(i32(i32(driver) + 0x1C), 0x2401D4, driver);
    int32_t v18 = announcer::uses_copy();
    uint64_t v21 = u64(0x40B058);
    uint64_t v22 = u64(0x40B060);
    u64(frame.sp) = u64(0x40B050);
    u64(frame.sp + 8) = v21;
    u64(frame.sp + 0x10) = v22;
    u64(frame.sp + 0x18) = u64(0x40B068);
    if (v18 == 0) {
        v25 = 0x3D7220;
    } else {
        v25 = 0x4A15A8;
    }
    uint64_t v28 = u64(v25 + 8);
    uint64_t v29 = u64(v25 + 0x10);
    u64(frame.sp + 0x20) = u64(v25);
    u64(frame.sp + 0x28) = v28;
    u64(frame.sp + 0x30) = v29;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x2402BC, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x61;
    return ret(0x61);
}
DECOMP_PORT(002401A8, 0)

// AnnounceNode16Say
static void decomp_002402F0(void) {
    Frame frame(0x290);
    int32_t v124;
    int32_t driver = call(f_001BBEE8, 0x24031C, announcer_facts::other_car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x240330, driver);
    int32_t v21 = frame.sp + 0x120;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x240348, v21, 0, 0x20);
    i32(frame.sp + 0x120) = 0xEC8;
    int32_t v31 = call(f_00267A30, 0x240358, v22);
    i32(frame.sp + 0x12C) = 0x1452;
    i32(frame.sp + 0x124) = v31;
    i32(frame.sp + 0x128) = 0xEC9;
    call(f_003A5FD0, 0x240378, frame.sp + 0x140, 0, 0x20);
    i32(frame.sp + 0x140) = 0xECF;
    int32_t v43 = call(f_00267A30, 0x240388, v22);
    i32(frame.sp + 0x14C) = 0x1452;
    i32(frame.sp + 0x144) = v43;
    i32(frame.sp + 0x148) = 0xED0;
    call(f_003A5FD0, 0x2403A8, frame.sp + 0x160, 0, 0x20);
    int32_t v54 = call(f_00267A50, 0x2403B0, v22);
    i32(frame.sp + 0x168) = 0x1452;
    i32(frame.sp + 0x160) = v54;
    i32(frame.sp + 0x164) = 0xEDA;
    call(f_003A5FD0, 0x2403D0, frame.sp + 0x180, 0, 0x20);
    i32(frame.sp + 0x184) = 0x1452;
    i32(frame.sp + 0x180) = 0xEDB;
    call(f_003A5FD0, 0x2403EC, frame.sp + 0x1A0, 0, 0x20);
    i32(frame.sp + 0x1A4) = 0x1452;
    i32(frame.sp + 0x1A0) = 0xEE5;
    call(f_003A5FD0, 0x240408, frame.sp + 0x1C0, 0, 0x20);
    int32_t v79 = call(f_00267A50, 0x240410, v22);
    i32(frame.sp + 0x1C8) = 0x1452;
    i32(frame.sp + 0x1C0) = v79;
    i32(frame.sp + 0x1C4) = 0xEE7;
    call(f_003A5FD0, 0x240430, frame.sp + 0x1E0, 0, 0x20);
    int32_t v90 = call(f_00267A50, 0x240438, v22);
    i32(frame.sp + 0x1E8) = 0x1452;
    i32(frame.sp + 0x1E0) = v90;
    i32(frame.sp + 0x1E4) = 0xEC2;
    call(f_003A5FD0, 0x240458, frame.sp + 0x200, 0, 0x20);
    int32_t v101 = call(f_00267A50, 0x240460, v22);
    i32(frame.sp + 0x208) = 0x1452;
    i32(frame.sp + 0x200) = v101;
    i32(frame.sp + 0x204) = 0xEC3;
    call(f_003A5FD0, 0x240484, frame.sp + 0x220, 0, 0x20);
    i32(frame.sp + 0x224) = 0x1452;
    i32(frame.sp + 0x220) = 0xEC4;
    int32_t v113 = frame.sp;
    for (;;) {
        uint64_t v118 = u64(v21 + 8);
        uint64_t v119 = u64(v21 + 0x10);
        uint64_t v120 = u64(v21 + 0x18);
        u64(v113) = u64(v21);
        u64(v113 + 8) = v118;
        u64(v113 + 0x10) = v119;
        u64(v113 + 0x18) = v120;
        v21 += 0x20;
        v113 += 0x20;
        if (v21 == frame.sp + 0x240) {
            if (announcer::uses_copy() == 0) {
                v124 = 0x3D7220;
            } else {
                v124 = 0x4A15A8;
            }
            uint64_t v127 = u64(v124 + 8);
            uint64_t v128 = u64(v124 + 0x10);
            u64(frame.sp + 0x120) = u64(v124);
            u64(frame.sp + 0x128) = v127;
            u64(frame.sp + 0x130) = v128;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x160) = u64(frame.sp + 0x120);
                u64(frame.sp + 0x168) = u64(frame.sp + 0x128);
                u64(frame.sp + 0x170) = u64(frame.sp + 0x130);
                announcer::spoke() = call(f_0023ECC0, 0x24056C, frame.sp, 9, frame.sp + 0x160);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(002402F0, 0)

// AnnounceNode17Say
static void decomp_002405A0(void) {
    Frame frame(0x160);
    int32_t v77;
    int32_t driver = call(f_001BBEE8, 0x2405D4, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x2405E8, driver);
    int32_t v23 = frame.sp + 0x80;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x240600, v23, 0, 0x20);
    int32_t v32 = call(f_00267A30, 0x240608, v24);
    i32(frame.sp + 0x88) = 0x1452;
    i32(frame.sp + 0x80) = v32;
    i32(frame.sp + 0x84) = 0xF03;
    call(f_003A5FD0, 0x240628, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA4) = 0x1452;
    i32(frame.sp + 0xA0) = 0xF07;
    call(f_003A5FD0, 0x240644, frame.sp + 0xC0, 0, 0x20);
    int32_t v50 = call(f_00267A30, 0x24064C, v24);
    i32(frame.sp + 0xC8) = 0x1452;
    i32(frame.sp + 0xC0) = v50;
    i32(frame.sp + 0xC4) = 0xF08;
    call(f_003A5FD0, 0x24066C, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE0) = call(f_00267A30, 0x240674, v24);
    i32(frame.sp + 0xE4) = 0xF0A;
    int32_t v66 = frame.sp;
    i32(frame.sp + 0xE8) = 0x1452;
    for (;;) {
        uint64_t v71 = u64(v23 + 8);
        uint64_t v72 = u64(v23 + 0x10);
        uint64_t v73 = u64(v23 + 0x18);
        u64(v66) = u64(v23);
        u64(v66 + 8) = v71;
        u64(v66 + 0x10) = v72;
        u64(v66 + 0x18) = v73;
        v23 += 0x20;
        v66 += 0x20;
        if (v23 == frame.sp + 0x100) {
            if (announcer::uses_copy() == 0) {
                v77 = 0x3D7220;
            } else {
                v77 = 0x4A15A8;
            }
            uint64_t v79 = u64(v77 + 8);
            uint64_t v80 = u64(v77 + 0x10);
            u64(frame.sp + 0x80) = u64(v77);
            u64(frame.sp + 0x88) = v79;
            u64(frame.sp + 0x90) = v80;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xC0) = u64(frame.sp + 0x80);
                u64(frame.sp + 0xC8) = u64(frame.sp + 0x88);
                u64(frame.sp + 0xD0) = u64(frame.sp + 0x90);
                announcer::spoke() = call(f_0023ECC0, 0x240760, frame.sp, 4, frame.sp + 0xC0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x61;
            return ret(0x61);
        }
    }
}
DECOMP_PORT(002405A0, 0)

// AnnounceNode22Check
static void decomp_00240798(void) {
    Frame frame(0xB0);
    int32_t v129;
    int32_t v3;
    int32_t v132;
    int32_t v138;
    int32_t k;
    int32_t v141;
    int32_t v142;
    int32_t v145;
    int32_t v21;
    int32_t v154;
    int32_t driver;
    int32_t v159;
    int32_t v36;
    int32_t v39;
    int32_t v169;
    int32_t v171;
    int32_t v46;
    int32_t i;
    int32_t v176;
    int32_t v49;
    int32_t v52;
    int32_t v59;
    int32_t v67;
    int32_t driver2;
    int32_t v82;
    int32_t v85;
    int32_t v92;
    int32_t j;
    int32_t v95;
    int32_t v98;
    int32_t v105;
    int32_t v106;
    int32_t v107;
    int32_t v110;
    int32_t v113;
    int32_t v115;
    int32_t v116;
    int32_t driver3;
    v3 = announcer::player_count();
    i32(frame.sp + 4) = 0;
    i32(frame.sp) = 0;
    if (v3 != 0) {
        for (;;) {
            v21 = u8(i32(frame.sp + 4) + 0x4A0CE8);
            if (announcer::has_eve_drivers() == 0) {
                call(f_00120D10, 0x240804, 0x496750);
                announcer::has_eve_drivers() = 1;
            }
            driver = call(f_001BBEE8, 0x240818, v21);
            v36 = call_at(i32(i32(driver) + 0x1C), 0x24082C, driver);
            v39 = i32(v36 + 0x248);
            if (announcer::has_eve_drivers() != 0) {
                v46 = announcer::eve_driver_count();
            } else {
                call(f_00120D10, 0x240844, 0x496750);
                announcer::has_eve_drivers() = 1;
                v46 = announcer::eve_driver_count();
            }
            i = 0;
            if (v46 <= 0) {
                v52 = 0;
            } else {
                v49 = i * 0x10;
                for (;;) {
                    v52 = i;
                    if (i32(v49 + 0x496750) == v39) break;
                    ++i;
                    v49 = i * 0x10;
                    if (i >= v46) {
                        v52 = 0;
                        break;
                    }
                }
            }
            v59 = i32(frame.sp);
            if (i32(v52 * 0x10 + 0x496754) >= 2) {
                i32(frame.sp + 8) = call(f_00120C80, 0x2408B0, kKeep, v46, 0x496754);
                v67 = u8(announcer::car_places() + v21);
                if (announcer::has_eve_drivers() == 0) {
                    call(f_00120D10, 0x2408D4, 0x496750);
                    announcer::has_eve_drivers() = 1;
                }
                driver2 = call(f_001BBEE8, 0x2408E8, v21);
                v82 = call_at(i32(i32(driver2) + 0x1C), 0x2408FC, driver2);
                v85 = i32(v82 + 0x248);
                if (announcer::has_eve_drivers() != 0) {
                    v92 = announcer::eve_driver_count();
                } else {
                    call(f_00120D10, 0x240914, 0x496750);
                    announcer::has_eve_drivers() = 1;
                    v92 = announcer::eve_driver_count();
                }
                j = 0;
                if (v92 <= 0) {
                    v98 = 0;
                } else {
                    v95 = j * 0x10;
                    for (;;) {
                        v98 = j;
                        if (i32(v95 + 0x496750) == v85) break;
                        ++j;
                        v95 = j * 0x10;
                        if (j >= v92) {
                            v98 = 0;
                            break;
                        }
                    }
                }
                v105 = i32(v98 * 0x10 + 0x496758);
                v106 = 0;
                v107 = call(f_00123890, 0x24097C, i32(frame.sp + 8), v67);
                v110 = 0;
                v113 = announcer::car_count();
                i32(frame.sp + 0xC) = v105 + v107;
                if (v113 != 0) {
                    for (;;) {
                        v115 = announcer::has_eve_drivers();
                        if (v106 == v21) {
                            v141 = v106 + 1;
                        } else {
                            v116 = v106;
                            if (v115 == 0) {
                                call(f_00120D10, 0x2409B0, 0x496750);
                                announcer::has_eve_drivers() = 1;
                                v116 = v106;
                            }
                            driver3 = call(f_001BBEE8, 0x2409C0, v116);
                            v129 = call_at(i32(i32(driver3) + 0x1C), 0x2409D4, driver3);
                            v132 = i32(v129 + 0x248);
                            if (announcer::has_eve_drivers() != 0) {
                                v138 = announcer::eve_driver_count();
                            } else {
                                call(f_00120D10, 0x2409EC, 0x496750);
                                announcer::has_eve_drivers() = 1;
                                v138 = announcer::eve_driver_count();
                            }
                            k = 0;
                            if (v138 <= 0) {
                                v141 = v106 + 1;
                                v145 = 0;
                            } else {
                                v141 = v106 + 1;
                                v142 = k * 0x10;
                                for (;;) {
                                    v145 = k;
                                    if (i32(v142 + 0x496750) == v132) break;
                                    ++k;
                                    v142 = k * 0x10;
                                    if (k >= v138) {
                                        v145 = 0;
                                        break;
                                    }
                                }
                            }
                            v154 = i32(v145 * 0x10 + 0x496758);
                            v159 = v154 + call(f_00123890, 0x240A60, i32(frame.sp + 8), u8(announcer::car_places() + v106));
                            v110 = v110 < v159 ? v159 : v110;
                        }
                        v106 = v141;
                        if (v106 >= announcer::car_count()) break;
                    }
                }
                i32(frame.sp) = v110 < i32(frame.sp + 0xC) ? 1 : (int32_t)i32(frame.sp);
                v59 = i32(frame.sp);
            }
            v169 = i32(frame.sp + 4);
            if (v59 != 0) goto L240AD4;
            v171 = announcer::player_count();
            i32(frame.sp + 4) = v169 + 1;
            if (v169 + 1 >= v171) break;
        }
    }
    v176 = 0x17;
    if (i32(frame.sp) == 0) {
        announcer::node() = v176;
        return ret(v176);
    }
L240AD4:
    v176 = 0x1D;
    announcer::node() = 0x1D;
    return ret(v176);
}
DECOMP_PORT(00240798, 0)

// AnnounceNode23Check
static void decomp_00240B20(void) {
    Frame frame(0xB0);
    int32_t v49;
    int32_t v52;
    int32_t v56;
    int32_t v5 = -1;
    int32_t v7 = -1;
    int32_t v9 = 0;
    i32(frame.sp) = call(f_0023E7B8, 0x240B60, 1);
    if (announcer::car_count() != 0) {
        int32_t v24 = announcer::has_eve_drivers();
        for (;;) {
            int32_t v25 = v9;
            if (v24 == 0) {
                call(f_00120D10, 0x240B90, 0x496750);
                announcer::has_eve_drivers() = 1;
                v25 = v9;
            }
            int32_t driver = call(f_001BBEE8, 0x240BA4, v25);
            int32_t v39 = call_at(i32(i32(driver) + 0x1C), 0x240BB8, driver);
            int32_t v42 = i32(v39 + 0x248);
            if (announcer::has_eve_drivers() != 0) {
                v49 = announcer::eve_driver_count();
            } else {
                call(f_00120D10, 0x240BD0, 0x496750);
                announcer::has_eve_drivers() = 1;
                v49 = announcer::eve_driver_count();
            }
            int32_t i = 0;
            if (v49 <= 0) {
                v52 = v9 + 1;
                v56 = 0;
            } else {
                v52 = v9 + 1;
                int32_t v53 = i * 0x10;
                for (;;) {
                    v56 = i;
                    if (i32(v53 + 0x496750) == v42) break;
                    ++i;
                    v53 = i * 0x10;
                    if (i >= v49) {
                        v56 = 0;
                        break;
                    }
                }
            }
            int32_t v61 = i32(v56 * 0x10 + 0x496758);
            int32_t v62 = call(f_00120C80, 0x240C34, kKeep, v49, 0x496758);
            int32_t v72 = v61 + call(f_00123890, 0x240C48, v62, u8(announcer::car_places() + v9));
            if (v7 < v72) {
                v7 = v72;
                v5 = v9;
            }
            v9 = v52;
            v24 = announcer::has_eve_drivers();
            if (v9 >= announcer::car_count()) break;
        }
    }
    int32_t v80 = 0x1E;
    if (v5 == i32(frame.sp)) v80 = 0x15;
    announcer::node() = v80;
    return ret(v80);
}
DECOMP_PORT(00240B20, 0)

// AnnounceNode24Check
static void decomp_00240CC0(void) {
    Frame frame(0x70);
    int32_t v82;
    int32_t v88;
    int32_t v42;
    int32_t v50;
    int32_t v12 = call(f_0023E7B8, 0x240CF0, 1);
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x240D08, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver = call(f_001BBEE8, 0x240D18, v12);
    int32_t v32 = call_at(i32(i32(driver) + 0x1C), 0x240D2C, driver);
    int32_t v35 = i32(v32 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v42 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x240D44, 0x496750);
        announcer::has_eve_drivers() = 1;
        v42 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v42 <= 0) {
        v50 = 0;
    } else {
        int32_t v47 = i * 0x10;
        for (;;) {
            v50 = i;
            if (i32(v47 + 0x496750) == v35) break;
            ++i;
            v47 = i * 0x10;
            if (i >= v42) {
                v50 = 0;
                break;
            }
        }
    }
    int32_t v56 = announcer_facts::car();
    int32_t v57 = i32(v50 * 0x10 + 0x496758);
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x240DC0, 0x496750, kKeep, v42, 0x496758);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver2 = call(f_001BBEE8, 0x240DD0, v56);
    int32_t v72 = call_at(i32(i32(driver2) + 0x1C), 0x240DE4, driver2);
    int32_t v75 = i32(v72 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v82 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x240DFC, 0x496750);
        announcer::has_eve_drivers() = 1;
        v82 = announcer::eve_driver_count();
    }
    int32_t j = 0;
    if (v82 <= 0) {
        v88 = 0;
    } else {
        int32_t v85 = j * 0x10;
        for (;;) {
            v88 = j;
            if (i32(v85 + 0x496750) == v75) break;
            ++j;
            v85 = j * 0x10;
            if (j >= v82) {
                v88 = 0;
                break;
            }
        }
    }
    int32_t v96 = 0x1F;
    if (v57 - i32(v88 * 0x10 + 0x496758) >= 0x64) v96 = 0x19;
    announcer::node() = v96;
    return ret(v96);
}
DECOMP_PORT(00240CC0, 0)

// AnnounceNode25Check
static void decomp_00240E90(void) {
    Frame frame(0x90);
    int32_t v130;
    int32_t v42;
    int32_t v49;
    int32_t v82;
    int32_t v84;
    int32_t v89;
    int32_t v124;
    int32_t v10 = 0;
    int32_t v16 = announcer_facts::car();
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x240EE0, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver = call(f_001BBEE8, 0x240EF8, v16);
    int32_t v32 = call_at(i32(i32(driver) + 0x1C), 0x240F0C, driver);
    int32_t v35 = i32(v32 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v42 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x240F24, 0x496750);
        announcer::has_eve_drivers() = 1;
        v42 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v42 <= 0) {
        v49 = 0;
    } else {
        int32_t v46 = i * 0x10;
        for (;;) {
            v49 = i;
            if (i32(v46 + 0x496750) == v35) break;
            ++i;
            v46 = i * 0x10;
            if (i >= v42) {
                v49 = 0;
                break;
            }
        }
    }
    int32_t v54 = i32(v49 * 0x10 + 0x496754);
    int32_t v56 = announcer::has_eve_drivers();
    if (v54 >= 2) {
        int32_t v57 = announcer_facts::car();
        if (v56 == 0) {
            call(f_00120D10, 0x240FA4, 0x496750, kKeep, 0x496754);
            announcer::has_eve_drivers() = 1;
        }
        int32_t driver2 = call(f_001BBEE8, 0x240FB4, v57);
        int32_t v72 = call_at(i32(i32(driver2) + 0x1C), 0x240FC8, driver2);
        int32_t v75 = i32(v72 + 0x248);
        if (announcer::has_eve_drivers() != 0) {
            v82 = announcer::eve_driver_count();
        } else {
            call(f_00120D10, 0x240FE0, 0x496750);
            announcer::has_eve_drivers() = 1;
            v82 = announcer::eve_driver_count();
        }
        int32_t j = 0;
        if (v82 <= 0) {
            v84 = v54 - 1;
            v89 = 0;
        } else {
            v84 = v54 - 1;
            int32_t v86 = j * 0x10;
            for (;;) {
                v89 = j;
                if (i32(v86 + 0x496750) == v75) break;
                ++j;
                v86 = j * 0x10;
                if (j >= v82) {
                    v89 = 0;
                    break;
                }
            }
        }
        int32_t v94 = i32(v89 * 0x10 + 0x496758);
        int32_t v95 = call(f_0023E7B8, 0x241044, v84, kKeep, v82, 0x496758);
        if (announcer::has_eve_drivers() == 0) {
            call(f_00120D10, 0x24105C, 0x496750);
            announcer::has_eve_drivers() = 1;
        }
        int32_t driver3 = call(f_001BBEE8, 0x24106C, v95);
        int32_t v114 = call_at(i32(i32(driver3) + 0x1C), 0x241080, driver3);
        int32_t v117 = i32(v114 + 0x248);
        if (announcer::has_eve_drivers() != 0) {
            v124 = announcer::eve_driver_count();
        } else {
            call(f_00120D10, 0x241098, 0x496750);
            announcer::has_eve_drivers() = 1;
            v124 = announcer::eve_driver_count();
        }
        int32_t k = 0;
        if (v124 <= 0) {
            v130 = 0;
        } else {
            int32_t v127 = k * 0x10;
            for (;;) {
                v130 = k;
                if (i32(v127 + 0x496750) == v117) break;
                ++k;
                v127 = k * 0x10;
                if (k >= v124) {
                    v130 = 0;
                    break;
                }
            }
        }
        v10 = i32(v130 * 0x10 + 0x496758) - v94 < 0x64;
    }
    int32_t v137 = 0x20;
    if (v10 == 0) v137 = 0x1A;
    announcer::node() = v137;
    return ret(v137);
}
DECOMP_PORT(00240E90, 0)

// AnnounceNode26Say
static void decomp_00241140(void) {
    Frame frame(0x2D0);
    int32_t v145;
    int32_t driver = call(f_001BBEE8, 0x24116C, announcer_facts::car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x241180, driver);
    int32_t v21 = frame.sp + 0x140;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x241198, v21, 0, 0x20);
    int32_t v30 = call(f_00267A30, 0x2411A0, v22);
    i32(frame.sp + 0x148) = 0x1452;
    i32(frame.sp + 0x140) = v30;
    i32(frame.sp + 0x144) = 0x1019;
    call(f_003A5FD0, 0x2411C0, frame.sp + 0x160, 0, 0x20);
    int32_t v41 = call(f_00267A50, 0x2411C8, v22);
    i32(frame.sp + 0x168) = 0x1452;
    i32(frame.sp + 0x160) = v41;
    i32(frame.sp + 0x164) = 0x101D;
    call(f_003A5FD0, 0x2411E8, frame.sp + 0x180, 0, 0x20);
    int32_t v52 = call(f_00267A30, 0x2411F0, v22);
    i32(frame.sp + 0x188) = 0x1452;
    i32(frame.sp + 0x180) = v52;
    i32(frame.sp + 0x184) = 0x1021;
    call(f_003A5FD0, 0x241210, frame.sp + 0x1A0, 0, 0x20);
    int32_t v63 = call(f_00267A50, 0x241218, v22);
    i32(frame.sp + 0x1A8) = 0x1452;
    i32(frame.sp + 0x1A0) = v63;
    i32(frame.sp + 0x1A4) = 0x100F;
    call(f_003A5FD0, 0x241238, frame.sp + 0x1C0, 0, 0x20);
    int32_t v74 = call(f_00267A50, 0x241240, v22);
    i32(frame.sp + 0x1C8) = 0x1452;
    i32(frame.sp + 0x1C0) = v74;
    i32(frame.sp + 0x1C4) = 0x1010;
    call(f_003A5FD0, 0x241260, frame.sp + 0x1E0, 0, 0x20);
    int32_t v85 = call(f_00267A50, 0x241268, v22);
    i32(frame.sp + 0x1E8) = 0x1452;
    i32(frame.sp + 0x1E0) = v85;
    i32(frame.sp + 0x1E4) = 0x1011;
    call(f_003A5FD0, 0x241288, frame.sp + 0x200, 0, 0x20);
    int32_t v96 = call(f_00267A50, 0x241290, v22);
    i32(frame.sp + 0x208) = 0x1452;
    i32(frame.sp + 0x200) = v96;
    i32(frame.sp + 0x204) = 0x1014;
    call(f_003A5FD0, 0x2412B0, frame.sp + 0x220, 0, 0x20);
    int32_t v107 = call(f_00267A50, 0x2412B8, v22);
    i32(frame.sp + 0x228) = 0x1452;
    i32(frame.sp + 0x220) = v107;
    i32(frame.sp + 0x224) = 0x1016;
    call(f_003A5FD0, 0x2412D8, frame.sp + 0x240, 0, 0x20);
    int32_t v118 = call(f_00267A50, 0x2412E0, v22);
    i32(frame.sp + 0x248) = 0x1452;
    i32(frame.sp + 0x240) = v118;
    i32(frame.sp + 0x244) = 0x1018;
    call(f_003A5FD0, 0x241300, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x260) = call(f_00267A50, 0x241308, v22);
    i32(frame.sp + 0x264) = 0x101C;
    int32_t v134 = frame.sp;
    i32(frame.sp + 0x268) = 0x1452;
    for (;;) {
        uint64_t v139 = u64(v21 + 8);
        uint64_t v140 = u64(v21 + 0x10);
        uint64_t v141 = u64(v21 + 0x18);
        u64(v134) = u64(v21);
        u64(v134 + 8) = v139;
        u64(v134 + 0x10) = v140;
        u64(v134 + 0x18) = v141;
        v21 += 0x20;
        v134 += 0x20;
        if (v21 == frame.sp + 0x280) {
            if (announcer::uses_copy() == 0) {
                v145 = 0x3D7220;
            } else {
                v145 = 0x4A15A8;
            }
            uint64_t v148 = u64(v145 + 8);
            uint64_t v149 = u64(v145 + 0x10);
            u64(frame.sp + 0x140) = u64(v145);
            u64(frame.sp + 0x148) = v148;
            u64(frame.sp + 0x150) = v149;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x180) = u64(frame.sp + 0x140);
                u64(frame.sp + 0x188) = u64(frame.sp + 0x148);
                u64(frame.sp + 0x190) = u64(frame.sp + 0x150);
                announcer::spoke() = call(f_0023ECC0, 0x2413F8, frame.sp, 0xA, frame.sp + 0x180);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x22C;
            return ret(0x22C);
        }
    }
}
DECOMP_PORT(00241140, 0)

// AnnounceNode28Say
static void decomp_00241430(void) {
    Frame frame(0x250);
    int32_t v112;
    int32_t driver = call(f_001BBEE8, 0x24145C, announcer_facts::car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x241470, driver);
    int32_t v21 = frame.sp + 0x100;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x241488, v21, 0, 0x20);
    int32_t v30 = call(f_00267A30, 0x241490, v22);
    i32(frame.sp + 0x108) = 0x1452;
    i32(frame.sp + 0x100) = v30;
    i32(frame.sp + 0x104) = 0x1062;
    call(f_003A5FD0, 0x2414B0, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x120) = 0x1051;
    int32_t v42 = call(f_00267A50, 0x2414C0, v22);
    i32(frame.sp + 0x12C) = 0x1452;
    i32(frame.sp + 0x124) = v42;
    i32(frame.sp + 0x128) = 0x1052;
    call(f_003A5FD0, 0x2414E0, frame.sp + 0x140, 0, 0x20);
    i32(frame.sp + 0x144) = 0x1452;
    i32(frame.sp + 0x140) = 0x1053;
    call(f_003A5FD0, 0x2414FC, frame.sp + 0x160, 0, 0x20);
    int32_t v60 = call(f_00267A30, 0x241504, v22);
    i32(frame.sp + 0x168) = 0x1452;
    i32(frame.sp + 0x160) = v60;
    i32(frame.sp + 0x164) = 0x1055;
    call(f_003A5FD0, 0x241524, frame.sp + 0x180, 0, 0x20);
    int32_t v71 = call(f_00267A30, 0x24152C, v22);
    i32(frame.sp + 0x188) = 0x1452;
    i32(frame.sp + 0x180) = v71;
    i32(frame.sp + 0x184) = 0x1056;
    call(f_003A5FD0, 0x24154C, frame.sp + 0x1A0, 0, 0x20);
    i32(frame.sp + 0x1A4) = 0x1452;
    i32(frame.sp + 0x1A0) = 0x1057;
    call(f_003A5FD0, 0x241568, frame.sp + 0x1C0, 0, 0x20);
    i32(frame.sp + 0x1C4) = 0x1452;
    i32(frame.sp + 0x1C0) = 0x1058;
    call(f_003A5FD0, 0x241584, frame.sp + 0x1E0, 0, 0x20);
    i32(frame.sp + 0x1E0) = call(f_00267A30, 0x24158C, v22);
    i32(frame.sp + 0x1E4) = 0x1050;
    int32_t v101 = frame.sp;
    i32(frame.sp + 0x1E8) = 0x1452;
    for (;;) {
        uint64_t v106 = u64(v21 + 8);
        uint64_t v107 = u64(v21 + 0x10);
        uint64_t v108 = u64(v21 + 0x18);
        u64(v101) = u64(v21);
        u64(v101 + 8) = v106;
        u64(v101 + 0x10) = v107;
        u64(v101 + 0x18) = v108;
        v21 += 0x20;
        v101 += 0x20;
        if (v21 == frame.sp + 0x200) {
            if (announcer::uses_copy() == 0) {
                v112 = 0x3D7220;
            } else {
                v112 = 0x4A15A8;
            }
            uint64_t v115 = u64(v112 + 8);
            uint64_t v116 = u64(v112 + 0x10);
            u64(frame.sp + 0x100) = u64(v112);
            u64(frame.sp + 0x108) = v115;
            u64(frame.sp + 0x110) = v116;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x140) = u64(frame.sp + 0x100);
                u64(frame.sp + 0x148) = u64(frame.sp + 0x108);
                u64(frame.sp + 0x150) = u64(frame.sp + 0x110);
                announcer::spoke() = call(f_0023ECC0, 0x24167C, frame.sp, 8, frame.sp + 0x140);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x1B;
            return ret(0x1B);
        }
    }
}
DECOMP_PORT(00241430, 0)

// AnnounceNode29Say
static void decomp_002416B0(void) {
    Frame frame(0x3D0);
    int32_t v203;
    int32_t driver = call(f_001BBEE8, 0x2416DC, announcer_facts::car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x2416F0, driver);
    int32_t v22 = i32(v18 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x2416FC, announcer_facts::other_car());
    int32_t v30 = call_at(i32(i32(driver2) + 0x1C), 0x241710, driver2);
    int32_t v33 = frame.sp + 0x1C0;
    int32_t v34 = i32(v30 + 0x248);
    call(f_003A5FD0, 0x241728, v33, 0, 0x20);
    int32_t v42 = call(f_00267A50, 0x241730, v22);
    i32(frame.sp + 0x1C8) = 0x1452;
    i32(frame.sp + 0x1C0) = v42;
    i32(frame.sp + 0x1C4) = 0x10C9;
    call(f_003A5FD0, 0x241750, frame.sp + 0x1E0, 0, 0x20);
    int32_t v53 = call(f_00267A50, 0x241758, v22);
    i32(frame.sp + 0x1E8) = 0x1452;
    i32(frame.sp + 0x1E0) = v53;
    i32(frame.sp + 0x1E4) = 0x10CC;
    call(f_003A5FD0, 0x241778, frame.sp + 0x200, 0, 0x20);
    int32_t v64 = call(f_00267A50, 0x241780, v22);
    i32(frame.sp + 0x208) = 0x1452;
    i32(frame.sp + 0x200) = v64;
    i32(frame.sp + 0x204) = 0x10CD;
    call(f_003A5FD0, 0x2417A0, frame.sp + 0x220, 0, 0x20);
    int32_t v75 = call(f_00267A50, 0x2417A8, v22);
    i32(frame.sp + 0x228) = 0x1452;
    i32(frame.sp + 0x220) = v75;
    i32(frame.sp + 0x224) = 0x10CE;
    call(f_003A5FD0, 0x2417C8, frame.sp + 0x240, 0, 0x20);
    int32_t v86 = call(f_00267A50, 0x2417D0, v22);
    i32(frame.sp + 0x248) = 0x1452;
    i32(frame.sp + 0x240) = v86;
    i32(frame.sp + 0x244) = 0x10CF;
    call(f_003A5FD0, 0x2417F0, frame.sp + 0x260, 0, 0x20);
    int32_t v97 = call(f_00267A50, 0x2417F8, v22);
    i32(frame.sp + 0x268) = 0x1452;
    i32(frame.sp + 0x260) = v97;
    i32(frame.sp + 0x264) = 0x10D0;
    call(f_003A5FD0, 0x241818, frame.sp + 0x280, 0, 0x20);
    i32(frame.sp + 0x280) = call(f_00267A50, 0x241820, v34);
    i32(frame.sp + 0x284) = 0x10D1;
    int32_t v114 = call(f_00267A50, 0x241838, v22);
    i32(frame.sp + 0x290) = 0x1452;
    i32(frame.sp + 0x288) = v114;
    i32(frame.sp + 0x28C) = 0x10D2;
    call(f_003A5FD0, 0x241858, frame.sp + 0x2A0, 0, 0x20);
    int32_t v125 = call(f_00267A50, 0x241860, v22);
    i32(frame.sp + 0x2A8) = 0x1452;
    i32(frame.sp + 0x2A0) = v125;
    i32(frame.sp + 0x2A4) = 0x10D3;
    call(f_003A5FD0, 0x241880, frame.sp + 0x2C0, 0, 0x20);
    int32_t v136 = call(f_00267A50, 0x241888, v22);
    i32(frame.sp + 0x2C8) = 0x1452;
    i32(frame.sp + 0x2C0) = v136;
    i32(frame.sp + 0x2C4) = 0x10D4;
    call(f_003A5FD0, 0x2418A8, frame.sp + 0x2E0, 0, 0x20);
    int32_t v147 = call(f_00267A50, 0x2418B0, v22);
    i32(frame.sp + 0x2E8) = 0x1452;
    i32(frame.sp + 0x2E0) = v147;
    i32(frame.sp + 0x2E4) = 0x10C7;
    call(f_003A5FD0, 0x2418D0, frame.sp + 0x300, 0, 0x20);
    int32_t v158 = call(f_00267A50, 0x2418D8, v22);
    i32(frame.sp + 0x308) = 0x1452;
    i32(frame.sp + 0x300) = v158;
    i32(frame.sp + 0x304) = 0x10C8;
    call(f_003A5FD0, 0x2418F8, frame.sp + 0x320, 0, 0x20);
    i32(frame.sp + 0x324) = 0x1452;
    i32(frame.sp + 0x320) = 0x10CA;
    call(f_003A5FD0, 0x241914, frame.sp + 0x340, 0, 0x20);
    int32_t v176 = call(f_00267A30, 0x24191C, v22);
    i32(frame.sp + 0x348) = 0x1452;
    i32(frame.sp + 0x340) = v176;
    i32(frame.sp + 0x344) = 0x10CB;
    call(f_003A5FD0, 0x24193C, frame.sp + 0x360, 0, 0x20);
    i32(frame.sp + 0x360) = call(f_00267A50, 0x241944, v22);
    i32(frame.sp + 0x364) = 0x10C6;
    int32_t v192 = frame.sp;
    i32(frame.sp + 0x368) = 0x1452;
    for (;;) {
        uint64_t v197 = u64(v33 + 8);
        uint64_t v198 = u64(v33 + 0x10);
        uint64_t v199 = u64(v33 + 0x18);
        u64(v192) = u64(v33);
        u64(v192 + 8) = v197;
        u64(v192 + 0x10) = v198;
        u64(v192 + 0x18) = v199;
        v33 += 0x20;
        v192 += 0x20;
        if (v33 == frame.sp + 0x380) {
            if (announcer::uses_copy() == 0) {
                v203 = 0x3D7220;
            } else {
                v203 = 0x4A15A8;
            }
            uint64_t v206 = u64(v203 + 8);
            uint64_t v207 = u64(v203 + 0x10);
            u64(frame.sp + 0x1C0) = u64(v203);
            u64(frame.sp + 0x1C8) = v206;
            u64(frame.sp + 0x1D0) = v207;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x200) = u64(frame.sp + 0x1C0);
                u64(frame.sp + 0x208) = u64(frame.sp + 0x1C8);
                u64(frame.sp + 0x210) = u64(frame.sp + 0x1D0);
                announcer::spoke() = call(f_0023ECC0, 0x241A34, frame.sp, 0xE, frame.sp + 0x200);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x22C;
            return ret(0x22C);
        }
    }
}
DECOMP_PORT(002416B0, 0)

// AnnounceNode30Check
static void decomp_00241A68(void) {
    Frame frame(0xB0);
    int32_t v45;
    int32_t v48;
    int32_t v52;
    int32_t v7 = -1;
    int32_t v9 = 0;
    int32_t v16 = announcer::car_count();
    i32(frame.sp) = -1;
    if (v16 != 0) {
        int32_t v20 = announcer::has_eve_drivers();
        for (;;) {
            int32_t v21 = v9;
            if (v20 == 0) {
                call(f_00120D10, 0x241AD0, 0x496750);
                announcer::has_eve_drivers() = 1;
                v21 = v9;
            }
            int32_t driver = call(f_001BBEE8, 0x241AE4, v21);
            int32_t v35 = call_at(i32(i32(driver) + 0x1C), 0x241AF8, driver);
            int32_t v38 = i32(v35 + 0x248);
            if (announcer::has_eve_drivers() != 0) {
                v45 = announcer::eve_driver_count();
            } else {
                call(f_00120D10, 0x241B10, 0x496750);
                announcer::has_eve_drivers() = 1;
                v45 = announcer::eve_driver_count();
            }
            int32_t i = 0;
            if (v45 <= 0) {
                v48 = v9 + 1;
                v52 = 0;
            } else {
                v48 = v9 + 1;
                int32_t v49 = i * 0x10;
                for (;;) {
                    v52 = i;
                    if (i32(v49 + 0x496750) == v38) break;
                    ++i;
                    v49 = i * 0x10;
                    if (i >= v45) {
                        v52 = 0;
                        break;
                    }
                }
            }
            int32_t v57 = i32(v52 * 0x10 + 0x496758);
            int32_t v58 = call(f_00120C80, 0x241B74, kKeep, v45, 0x496758);
            int32_t v68 = v57 + call(f_00123890, 0x241B88, v58, u8(announcer::car_places() + v9));
            int32_t v71 = announcer::car_count();
            if (v7 < v68) {
                i32(frame.sp) = v9;
                v7 = v68;
                v71 = announcer::car_count();
            }
            v9 = v48;
            v20 = announcer::has_eve_drivers();
            if (v9 >= v71) break;
        }
    }
    int32_t v78 = 0x1C;
    if (i32(frame.sp) == announcer_facts::car()) v78 = 0x21;
    announcer::node() = v78;
    return ret(v78);
}
DECOMP_PORT(00241A68, 0)

// AnnounceNode31Say
static void decomp_00241C08(void) {
    Frame frame(0x120);
    int32_t v70;
    int32_t driver = call(f_001BBEE8, 0x241C3C, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x241C50, driver);
    int32_t v23 = frame.sp + 0x60;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x241C68, v23, 0, 0x20);
    int32_t v32 = call(f_00267A50, 0x241C70, v24);
    i32(frame.sp + 0x68) = 0x1452;
    i32(frame.sp + 0x60) = v32;
    i32(frame.sp + 0x64) = 0x10F4;
    call(f_003A5FD0, 0x241C90, frame.sp + 0x80, 0, 0x20);
    int32_t v43 = call(f_00267A50, 0x241C98, v24);
    i32(frame.sp + 0x88) = 0x1452;
    i32(frame.sp + 0x80) = v43;
    i32(frame.sp + 0x84) = 0x10F5;
    call(f_003A5FD0, 0x241CB8, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA0) = call(f_00267A50, 0x241CC0, v24);
    i32(frame.sp + 0xA4) = 0x10F6;
    int32_t v59 = frame.sp;
    i32(frame.sp + 0xA8) = 0x1452;
    for (;;) {
        uint64_t v64 = u64(v23 + 8);
        uint64_t v65 = u64(v23 + 0x10);
        uint64_t v66 = u64(v23 + 0x18);
        u64(v59) = u64(v23);
        u64(v59 + 8) = v64;
        u64(v59 + 0x10) = v65;
        u64(v59 + 0x18) = v66;
        v23 += 0x20;
        v59 += 0x20;
        if (v23 == frame.sp + 0xC0) {
            if (announcer::uses_copy() == 0) {
                v70 = 0x3D7220;
            } else {
                v70 = 0x4A15A8;
            }
            uint64_t v72 = u64(v70 + 8);
            uint64_t v73 = u64(v70 + 0x10);
            u64(frame.sp + 0x60) = u64(v70);
            u64(frame.sp + 0x68) = v72;
            u64(frame.sp + 0x70) = v73;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x241DAC, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x22C;
            return ret(0x22C);
        }
    }
}
DECOMP_PORT(00241C08, 0)

// AnnounceNode32Say
static void decomp_00241DE8(void) {
    Frame frame(0x110);
    int32_t v56;
    int32_t driver = call(f_001BBEE8, 0x241E14, announcer::event_car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x241E28, driver);
    int32_t v21 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x241E3C, frame.sp + 0x40, 0, 0x20);
    i32(frame.sp + 0x40) = call(f_00267A50, 0x241E44, v21);
    i32(frame.sp + 0x44) = 0x10F9;
    i32(frame.sp + 0x48) = 0x1452;
    call(f_003A5FD0, 0x241E64, frame.sp + 0x60, 0, 0x20);
    i32(frame.sp + 0x60) = call(f_00267A50, 0x241E6C, v21);
    i32(frame.sp + 0x64) = 0x10FA;
    i32(frame.sp + 0x68) = 0x1452;
    int32_t v45 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x40);
    u64(frame.sp + 8) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
    if (v45 == 0) {
        v56 = 0x3D7220;
    } else {
        v56 = 0x4A15A8;
    }
    uint64_t v58 = u64(v56 + 8);
    uint64_t v59 = u64(v56 + 0x10);
    u64(frame.sp + 0x40) = u64(v56);
    u64(frame.sp + 0x48) = v58;
    u64(frame.sp + 0x50) = v59;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
        u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x241F98, frame.sp, 2, frame.sp + 0xA0);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x22C;
    return ret(0x22C);
}
DECOMP_PORT(00241DE8, 0)

// AnnounceNode33Say
static void decomp_00241FD8(void) {
    Frame frame(0x1E0);
    int32_t v104;
    int32_t driver = call(f_001BBEE8, 0x24200C, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x242020, driver);
    int32_t v23 = frame.sp + 0xC0;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x242038, v23, 0, 0x20);
    int32_t v32 = call(f_00267A50, 0x242040, v24);
    i32(frame.sp + 0xC8) = 0x1452;
    i32(frame.sp + 0xC0) = v32;
    i32(frame.sp + 0xC4) = 0x10FB;
    call(f_003A5FD0, 0x242060, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE0) = 0x10FC;
    int32_t v44 = call(f_00267A50, 0x242070, v24);
    i32(frame.sp + 0xEC) = 0x1452;
    i32(frame.sp + 0xE4) = v44;
    i32(frame.sp + 0xE8) = 0x10FD;
    call(f_003A5FD0, 0x242090, frame.sp + 0x100, 0, 0x20);
    int32_t v55 = call(f_00267A50, 0x242098, v24);
    i32(frame.sp + 0x108) = 0x1452;
    i32(frame.sp + 0x100) = v55;
    i32(frame.sp + 0x104) = 0x10FE;
    call(f_003A5FD0, 0x2420B8, frame.sp + 0x120, 0, 0x20);
    int32_t v66 = call(f_00267A50, 0x2420C0, v24);
    i32(frame.sp + 0x128) = 0x1452;
    i32(frame.sp + 0x120) = v66;
    i32(frame.sp + 0x124) = 0x10FF;
    call(f_003A5FD0, 0x2420E0, frame.sp + 0x140, 0, 0x20);
    int32_t v77 = call(f_00267A50, 0x2420E8, v24);
    i32(frame.sp + 0x148) = 0x1452;
    i32(frame.sp + 0x140) = v77;
    i32(frame.sp + 0x144) = 0x1100;
    call(f_003A5FD0, 0x242108, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x160) = call(f_00267A50, 0x242110, v24);
    i32(frame.sp + 0x164) = 0x1101;
    int32_t v93 = frame.sp;
    i32(frame.sp + 0x168) = 0x1452;
    for (;;) {
        uint64_t v98 = u64(v23 + 8);
        uint64_t v99 = u64(v23 + 0x10);
        uint64_t v100 = u64(v23 + 0x18);
        u64(v93) = u64(v23);
        u64(v93 + 8) = v98;
        u64(v93 + 0x10) = v99;
        u64(v93 + 0x18) = v100;
        v23 += 0x20;
        v93 += 0x20;
        if (v23 == frame.sp + 0x180) {
            if (announcer::uses_copy() == 0) {
                v104 = 0x3D7220;
            } else {
                v104 = 0x4A15A8;
            }
            uint64_t v106 = u64(v104 + 8);
            uint64_t v107 = u64(v104 + 0x10);
            u64(frame.sp + 0xC0) = u64(v104);
            u64(frame.sp + 0xC8) = v106;
            u64(frame.sp + 0xD0) = v107;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                announcer::spoke() = call(f_0023ECC0, 0x2421FC, frame.sp, 6, frame.sp + 0x100);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x22C;
            return ret(0x22C);
        }
    }
}
DECOMP_PORT(00241FD8, 0)

// AnnounceNode36Check
static void decomp_00242238(void) {
    Frame frame(0x270);
    int32_t v35;
    int32_t v4;
    int32_t v36;
    int32_t v6;
    int32_t v38;
    int32_t v66;
    int32_t v43;
    int32_t driver;
    int32_t v19;
    int32_t v53;
    int32_t driver2;
    int32_t v31;
    v4 = 0;
    v6 = 0;
L242334:
    for (;;) {
        if (v6 >= call(f_00120C50, 0x24233C)) {
            v19 = 0x2A;
            if (v4 == 0) v19 = 0x25;
            announcer::node() = v19;
            return ret(v19);
        }
        v31 = 0;
        call(f_00120D40, 0x242280, i32(0x4A0CAC), frame.sp);
        v35 = i32(frame.sp + 0x1E0);
        v36 = v6 + 1;
        if (v35 > 0) {
            v38 = v31 * 0x10;
            for (;;) {
                if (i32(frame.sp + v38 + 4) != 1) {
                    ++v31;
                } else {
                    v43 = frame.sp + v38;
                    driver = call(f_001BBEE8, 0x2422C0, announcer_facts::car());
                    v53 = call_at(i32(i32(driver) + 0x1C), 0x2422D4, driver);
                    if (i32(v43) == i32(v53 + 0x248)) {
                        v4 = 1;
                        break;
                    }
                    driver2 = call(f_001BBEE8, 0x2422EC, announcer_facts::other_car());
                    v66 = call_at(i32(i32(driver2) + 0x1C), 0x242300, driver2);
                    v35 = i32(frame.sp + 0x1E0);
                    if (i32(v43) == i32(v66 + 0x248)) {
                        v4 = 1;
                        break;
                    }
                    ++v31;
                }
                v38 = v31 * 0x10;
                if (v31 >= v35) {
                    v6 = v36;
                    goto L242334;
                }
            }
        }
        v6 = v36;
    }
}
DECOMP_PORT(00242238, 0)

// AnnounceNode37Check
static void decomp_00242380(void) {
    Frame frame(0x4A0);
    int32_t v6;
    int32_t v18;
    int32_t v19;
    int32_t driver;
    int32_t v37;
    int32_t v40;
    int32_t v47;
    int32_t i;
    int32_t v50;
    int32_t v51;
    int32_t v54;
    int32_t v59;
    int32_t v60;
    int32_t v66;
    int32_t v67;
    int32_t v73;
    int32_t v74;
    int32_t v76;
    int32_t v79;
    int32_t v80;
    int32_t v82;
    int32_t v84;
    int32_t v85;
    int32_t v88;
    int32_t v89;
    int32_t v92;
    int32_t v94;
    int32_t v98;
    int32_t v102;
    int32_t v104;
    int32_t v105;
    int32_t v107;
    int32_t v108;
    int32_t v110;
    int32_t v113;
    int32_t v128;
    int32_t v129;
    int32_t v130;
    int32_t v137;
    int32_t v138;
    int32_t v145;
    int32_t driver2;
    int32_t v162;
    int32_t v165;
    int32_t v172;
    int32_t j;
    int32_t v175;
    int32_t v178;
    int32_t v185;
    int32_t v189;
    int32_t driver3;
    int32_t v206;
    int32_t v209;
    int32_t v216;
    int32_t k;
    int32_t v219;
    int32_t v222;
    v6 = 0;
    if (announcer::car_count() == 0) {
        v74 = announcer::car_count();
    } else {
        for (;;) {
            v18 = v6 * 4;
            v19 = announcer::has_eve_drivers();
            i32(frame.sp + v18 + 0x200) = v6;
            if (v19 == 0) {
                call(f_00120D10, 0x2423E8, 0x496750);
                announcer::has_eve_drivers() = 1;
            }
            driver = call(f_001BBEE8, 0x242400, v6);
            v37 = call_at(i32(i32(driver) + 0x1C), 0x242414, driver);
            v40 = i32(v37 + 0x248);
            if (announcer::has_eve_drivers() != 0) {
                v47 = announcer::eve_driver_count();
            } else {
                call(f_00120D10, 0x24242C, 0x496750);
                announcer::has_eve_drivers() = 1;
                v47 = announcer::eve_driver_count();
            }
            i = 0;
            if (v47 <= 0) {
                v50 = v6 + 1;
                v54 = 0;
            } else {
                v50 = v6 + 1;
                v51 = i * 0x10;
                for (;;) {
                    v54 = i;
                    if (i32(v51 + 0x496750) == v40) break;
                    ++i;
                    v51 = i * 0x10;
                    if (i >= v47) {
                        v54 = 0;
                        break;
                    }
                }
            }
            v59 = i32(v54 * 0x10 + 0x496758);
            v60 = call(f_00120C80, 0x242494, kKeep, v47, 0x496758);
            v66 = u8(announcer::car_places() + v6);
            v6 = v50;
            v67 = call(f_00123890, 0x2424AC, v60, v66);
            v73 = v6 < announcer::car_count();
            i32(frame.sp + v18) = v59 + v67;
            if (v73 == 0) {
                v74 = announcer::car_count();
                break;
            }
        }
    }
    v76 = 0;
    if (v74 != 0) {
        for (;;) {
            v79 = v76 * 4;
            v80 = v76 + 1;
            v82 = i32(frame.sp + v79);
            v84 = v76;
            v85 = v80;
            if (v80 < announcer::car_count()) {
                v88 = announcer::car_count();
                v89 = v80 * 4 + frame.sp;
                v92 = (v88 - v80) & 3;
                if (v80 < v88) {
                    if (v92 == 0) {
                        v98 = i32(v89);
                        goto L2425AC;
                    }
                    v94 = i32(v89);
                    if (v92 < 2) goto L242584;
                    if (v92 >= 3) {
                        v89 += 4;
                        if (v82 < v94) {
                            v82 = v94;
                            v84 = v80;
                        }
                        v85 = v76 + 2;
                        v94 = i32(v89);
                    }
                    v89 += 4;
                    if (v82 < v94) {
                        v82 = v94;
                        v84 = v85;
                    }
                    ++v85;
                }
                v94 = i32(v89);
L242584:
                if (v82 >= v94) {
                    ++v85;
                } else {
                    v82 = v94;
                    v84 = v85;
                    ++v85;
                }
                v89 += 4;
                if (v85 >= v88) goto L242618;
L2425A8:
                for (;;) {
                    v98 = i32(v89);
                    break;
                }
L2425AC:
                if (v82 >= v98) {
                    v102 = i32(v89 + 4);
                } else {
                    v82 = v98;
                    v84 = v85;
                    v102 = i32(v89 + 4);
                }
                v104 = v85 + 1;
                if (v82 < v102) {
                    v82 = v102;
                    v84 = v104;
                }
                v105 = i32(v89 + 8);
                v107 = v85 + 2;
                if (v82 < v105) {
                    v82 = v105;
                    v84 = v107;
                }
                v108 = i32(v89 + 0xC);
                v110 = v85 + 3;
                if (v82 < v108) {
                    v82 = v108;
                    v84 = v110;
                }
                v85 += 4;
                v89 += 0x10;
                if (v85 < v88) goto L2425A8;
            }
L242618:
            v113 = v84 * 4;
            if (v76 != v84) {
                call(f_00257E38, 0x242630, frame.sp + v79, frame.sp + v113);
                call(f_00257E38, 0x24263C, frame.sp + v79 + 0x200, frame.sp + v113 + 0x200);
            }
            v76 = v80;
            if (v76 >= announcer::car_count()) break;
        }
    }
    v128 = 0;
    v129 = 0;
    v130 = 0;
    if (announcer::car_count() != 0) {
        for (;;) {
            v137 = i32(frame.sp + v129 * 4 + 0x200);
            if (v137 != announcer_facts::car()) {
                v138 = v129 + 1;
                v130 = v137 == announcer_facts::other_car() ? v138 : v130;
            } else {
                v128 = v129 + 1;
                v138 = v128;
            }
            v129 = v138;
            if (v129 >= announcer::car_count()) break;
        }
    }
    v145 = announcer_facts::car();
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x2426D4, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    driver2 = call(f_001BBEE8, 0x2426EC, v145);
    v162 = call_at(i32(i32(driver2) + 0x1C), 0x242700, driver2);
    v165 = i32(v162 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v172 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x242718, 0x496750);
        announcer::has_eve_drivers() = 1;
        v172 = announcer::eve_driver_count();
    }
    j = 0;
    if (v172 <= 0) {
        v178 = 0;
    } else {
        v175 = j * 0x10;
        for (;;) {
            v178 = j;
            if (i32(v175 + 0x496750) == v165) break;
            ++j;
            v175 = j * 0x10;
            if (j >= v172) {
                v178 = 0;
                break;
            }
        }
    }
    v185 = 0x2B;
    if (v128 >= i32(v178 * 0x10 + 0x496754)) {
        v189 = announcer_facts::other_car();
        if (announcer::has_eve_drivers() == 0) {
            call(f_00120D10, 0x2427A0, 0x496750, kKeep, 0x496754);
            announcer::has_eve_drivers() = 1;
        }
        driver3 = call(f_001BBEE8, 0x2427B8, v189);
        v206 = call_at(i32(i32(driver3) + 0x1C), 0x2427CC, driver3);
        v209 = i32(v206 + 0x248);
        if (announcer::has_eve_drivers() != 0) {
            v216 = announcer::eve_driver_count();
        } else {
            call(f_00120D10, 0x2427E4, 0x496750);
            announcer::has_eve_drivers() = 1;
            v216 = announcer::eve_driver_count();
        }
        k = 0;
        if (v216 <= 0) {
            v222 = 0;
        } else {
            v219 = k * 0x10;
            for (;;) {
                v222 = k;
                if (i32(v219 + 0x496750) == v209) break;
                ++k;
                v219 = k * 0x10;
                if (k >= v216) {
                    v222 = 0;
                    break;
                }
            }
        }
        v185 = 0x2B;
        if (v130 >= i32(v222 * 0x10 + 0x496754)) {
            v185 = 0x26;
            announcer::node() = 0x26;
            return ret(v185);
        }
    }
    announcer::node() = v185;
    return ret(v185);
}
DECOMP_PORT(00242380, 0)

// AnnounceNode38Say
static void decomp_00242890(void) {
    Frame frame(0x4D0);
    int32_t v262;
    int32_t driver = call(f_001BBEE8, 0x2428BC, announcer_facts::car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x2428D0, driver);
    int32_t v22 = i32(v18 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x2428DC, announcer_facts::other_car());
    int32_t v30 = call_at(i32(i32(driver2) + 0x1C), 0x2428F0, driver2);
    int32_t v33 = frame.sp + 0x240;
    int32_t v34 = i32(v30 + 0x248);
    call(f_003A5FD0, 0x242908, v33, 0, 0x20);
    i32(frame.sp + 0x240) = call(f_00267A30, 0x242910, v22);
    i32(frame.sp + 0x244) = 0x1103;
    int32_t v47 = call(f_00267A20, 0x242924, v34);
    i32(frame.sp + 0x24C) = 0x1452;
    i32(frame.sp + 0x248) = v47;
    call(f_003A5FD0, 0x24293C, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x260) = 0x110B;
    int32_t v58 = call(f_00267A40, 0x24294C, v22);
    i32(frame.sp + 0x26C) = 0x1452;
    i32(frame.sp + 0x264) = v58;
    i32(frame.sp + 0x268) = 0x110C;
    call(f_003A5FD0, 0x24296C, frame.sp + 0x280, 0, 0x20);
    int32_t v69 = call(f_00267A30, 0x242974, v22);
    i32(frame.sp + 0x288) = 0x1452;
    i32(frame.sp + 0x280) = v69;
    i32(frame.sp + 0x284) = 0x110E;
    call(f_003A5FD0, 0x242994, frame.sp + 0x2A0, 0, 0x20);
    i32(frame.sp + 0x2A0) = call(f_00267A50, 0x24299C, v22);
    i32(frame.sp + 0x2A4) = 0x110F;
    int32_t v85 = call(f_00267A20, 0x2429B0, v34);
    i32(frame.sp + 0x2AC) = 0x1452;
    i32(frame.sp + 0x2A8) = v85;
    call(f_003A5FD0, 0x2429C8, frame.sp + 0x2C0, 0, 0x20);
    i32(frame.sp + 0x2C0) = 0x1110;
    int32_t v96 = call(f_00267A20, 0x2429D8, v22);
    i32(frame.sp + 0x2C8) = 0x1452;
    i32(frame.sp + 0x2C4) = v96;
    call(f_003A5FD0, 0x2429F0, frame.sp + 0x2E0, 0, 0x20);
    i32(frame.sp + 0x2E0) = 0x1111;
    int32_t v107 = call(f_00267A20, 0x242A00, v22);
    i32(frame.sp + 0x2E8) = 0x1452;
    i32(frame.sp + 0x2E4) = v107;
    call(f_003A5FD0, 0x242A18, frame.sp + 0x300, 0, 0x20);
    i32(frame.sp + 0x300) = 0x1112;
    int32_t v118 = call(f_00267A30, 0x242A28, v22);
    i32(frame.sp + 0x30C) = 0x1452;
    i32(frame.sp + 0x304) = v118;
    i32(frame.sp + 0x308) = 0x1113;
    call(f_003A5FD0, 0x242A48, frame.sp + 0x320, 0, 0x20);
    i32(frame.sp + 0x320) = 0x1114;
    int32_t v130 = call(f_00267A50, 0x242A58, v22);
    i32(frame.sp + 0x32C) = 0x1452;
    i32(frame.sp + 0x324) = v130;
    i32(frame.sp + 0x328) = 0x1115;
    call(f_003A5FD0, 0x242A78, frame.sp + 0x340, 0, 0x20);
    i32(frame.sp + 0x340) = 0x1116;
    i32(frame.sp + 0x344) = call(f_00267A30, 0x242A88, v22);
    i32(frame.sp + 0x348) = 0x1117;
    int32_t v147 = call(f_00267A20, 0x242A9C, v34);
    i32(frame.sp + 0x350) = 0x1452;
    i32(frame.sp + 0x34C) = v147;
    call(f_003A5FD0, 0x242AB4, frame.sp + 0x360, 0, 0x20);
    int32_t v157 = call(f_00267A30, 0x242ABC, v22);
    i32(frame.sp + 0x368) = 0x1452;
    i32(frame.sp + 0x360) = v157;
    i32(frame.sp + 0x364) = 0x1102;
    call(f_003A5FD0, 0x242ADC, frame.sp + 0x380, 0, 0x20);
    int32_t v168 = call(f_00267A30, 0x242AE4, v22);
    i32(frame.sp + 0x388) = 0x1452;
    i32(frame.sp + 0x380) = v168;
    i32(frame.sp + 0x384) = 0x1104;
    call(f_003A5FD0, 0x242B04, frame.sp + 0x3A0, 0, 0x20);
    int32_t v179 = call(f_00267A30, 0x242B0C, v22);
    i32(frame.sp + 0x3A8) = 0x1452;
    i32(frame.sp + 0x3A0) = v179;
    i32(frame.sp + 0x3A4) = 0x1105;
    call(f_003A5FD0, 0x242B2C, frame.sp + 0x3C0, 0, 0x20);
    i32(frame.sp + 0x3C0) = 0x1106;
    int32_t v191 = call(f_00267A40, 0x242B3C, v22);
    i32(frame.sp + 0x3C8) = 0x1452;
    i32(frame.sp + 0x3C4) = v191;
    call(f_003A5FD0, 0x242B54, frame.sp + 0x3E0, 0, 0x20);
    int32_t v201 = call(f_00267A50, 0x242B5C, v22);
    i32(frame.sp + 0x3E8) = 0x1452;
    i32(frame.sp + 0x3E0) = v201;
    i32(frame.sp + 0x3E4) = 0x1107;
    call(f_003A5FD0, 0x242B7C, frame.sp + 0x400, 0, 0x20);
    i32(frame.sp + 0x400) = call(f_00267A50, 0x242B84, v22);
    i32(frame.sp + 0x404) = 0x1108;
    int32_t v218 = call(f_00267A20, 0x242B9C, v34);
    i32(frame.sp + 0x40C) = 0x1452;
    i32(frame.sp + 0x408) = v218;
    call(f_003A5FD0, 0x242BB4, frame.sp + 0x420, 0, 0x20);
    int32_t v228 = call(f_00267A50, 0x242BBC, v22);
    i32(frame.sp + 0x428) = 0x1452;
    i32(frame.sp + 0x420) = v228;
    i32(frame.sp + 0x424) = 0x1109;
    call(f_003A5FD0, 0x242BDC, frame.sp + 0x440, 0, 0x20);
    i32(frame.sp + 0x444) = 0x1452;
    i32(frame.sp + 0x440) = 0x110A;
    call(f_003A5FD0, 0x242BF8, frame.sp + 0x460, 0, 0x20);
    i32(frame.sp + 0x460) = call(f_00267A30, 0x242C00, v22);
    i32(frame.sp + 0x464) = 0x110D;
    int32_t v251 = frame.sp;
    i32(frame.sp + 0x468) = 0x1452;
    for (;;) {
        uint64_t v256 = u64(v33 + 8);
        uint64_t v257 = u64(v33 + 0x10);
        uint64_t v258 = u64(v33 + 0x18);
        u64(v251) = u64(v33);
        u64(v251 + 8) = v256;
        u64(v251 + 0x10) = v257;
        u64(v251 + 0x18) = v258;
        v33 += 0x20;
        v251 += 0x20;
        if (v33 == frame.sp + 0x480) {
            if (announcer::uses_copy() == 0) {
                v262 = 0x3D7220;
            } else {
                v262 = 0x4A15A8;
            }
            uint64_t v265 = u64(v262 + 8);
            uint64_t v266 = u64(v262 + 0x10);
            u64(frame.sp + 0x240) = u64(v262);
            u64(frame.sp + 0x248) = v265;
            u64(frame.sp + 0x250) = v266;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x280) = u64(frame.sp + 0x240);
                u64(frame.sp + 0x288) = u64(frame.sp + 0x248);
                u64(frame.sp + 0x290) = u64(frame.sp + 0x250);
                announcer::spoke() = call(f_0023ECC0, 0x242CF0, frame.sp, 0x12, frame.sp + 0x280);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x27;
            return ret(0x27);
        }
    }
}
DECOMP_PORT(00242890, 0)

// AnnounceNode40Say
static void decomp_00242D28(void) {
    Frame frame(0x3A0);
    int32_t v179;
    int32_t driver = call(f_001BBEE8, 0x242D5C, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x242D70, driver);
    int32_t v23 = frame.sp + 0x1A0;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x242D88, v23, 0, 0x20);
    i32(frame.sp + 0x1A0) = 0x112E;
    int32_t v33 = call(f_00267A40, 0x242D98, v24);
    i32(frame.sp + 0x1AC) = 0x1452;
    i32(frame.sp + 0x1A4) = v33;
    i32(frame.sp + 0x1A8) = 0x112F;
    call(f_003A5FD0, 0x242DB8, frame.sp + 0x1C0, 0, 0x20);
    i32(frame.sp + 0x1C0) = 0x1130;
    int32_t v45 = call(f_00267A50, 0x242DC8, v24);
    i32(frame.sp + 0x1CC) = 0x1452;
    i32(frame.sp + 0x1C4) = v45;
    i32(frame.sp + 0x1C8) = 0x1131;
    call(f_003A5FD0, 0x242DE8, frame.sp + 0x1E0, 0, 0x20);
    i32(frame.sp + 0x1E0) = 0x1132;
    int32_t v57 = call(f_00267A50, 0x242DF8, v24);
    i32(frame.sp + 0x1EC) = 0x1452;
    i32(frame.sp + 0x1E4) = v57;
    i32(frame.sp + 0x1E8) = 0x1133;
    call(f_003A5FD0, 0x242E18, frame.sp + 0x200, 0, 0x20);
    int32_t v68 = call(f_00267A50, 0x242E20, v24);
    i32(frame.sp + 0x208) = 0x1452;
    i32(frame.sp + 0x200) = v68;
    i32(frame.sp + 0x204) = 0x1134;
    call(f_003A5FD0, 0x242E40, frame.sp + 0x220, 0, 0x20);
    i32(frame.sp + 0x220) = 0x1135;
    int32_t v80 = call(f_00267A40, 0x242E50, v24);
    i32(frame.sp + 0x22C) = 0x1452;
    i32(frame.sp + 0x224) = v80;
    i32(frame.sp + 0x228) = 0x1136;
    call(f_003A5FD0, 0x242E70, frame.sp + 0x240, 0, 0x20);
    i32(frame.sp + 0x240) = 0x1121;
    int32_t v92 = call(f_00267A50, 0x242E80, v24);
    i32(frame.sp + 0x24C) = 0x1452;
    i32(frame.sp + 0x244) = v92;
    i32(frame.sp + 0x248) = 0x1122;
    call(f_003A5FD0, 0x242EA0, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x260) = 0x1123;
    int32_t v104 = call(f_00267A30, 0x242EB0, v24);
    i32(frame.sp + 0x26C) = 0x1452;
    i32(frame.sp + 0x264) = v104;
    i32(frame.sp + 0x268) = 0x1124;
    call(f_003A5FD0, 0x242ED0, frame.sp + 0x280, 0, 0x20);
    i32(frame.sp + 0x280) = 0x1125;
    int32_t v116 = call(f_00267A50, 0x242EE0, v24);
    i32(frame.sp + 0x28C) = 0x1452;
    i32(frame.sp + 0x284) = v116;
    i32(frame.sp + 0x288) = 0x1126;
    call(f_003A5FD0, 0x242F00, frame.sp + 0x2A0, 0, 0x20);
    int32_t v127 = call(f_00267A50, 0x242F08, v24);
    i32(frame.sp + 0x2A8) = 0x1452;
    i32(frame.sp + 0x2A0) = v127;
    i32(frame.sp + 0x2A4) = 0x1127;
    call(f_003A5FD0, 0x242F28, frame.sp + 0x2C0, 0, 0x20);
    i32(frame.sp + 0x2C4) = 0x1452;
    i32(frame.sp + 0x2C0) = 0x1128;
    call(f_003A5FD0, 0x242F44, frame.sp + 0x2E0, 0, 0x20);
    int32_t v145 = call(f_00267A50, 0x242F4C, v24);
    i32(frame.sp + 0x2E8) = 0x1452;
    i32(frame.sp + 0x2E0) = v145;
    i32(frame.sp + 0x2E4) = 0x1129;
    call(f_003A5FD0, 0x242F6C, frame.sp + 0x300, 0, 0x20);
    i32(frame.sp + 0x304) = 0x1452;
    i32(frame.sp + 0x300) = 0x112A;
    call(f_003A5FD0, 0x242F88, frame.sp + 0x320, 0, 0x20);
    i32(frame.sp + 0x320) = 0x112B;
    i32(frame.sp + 0x324) = call(f_00267A20, 0x242F9C, v24);
    i32(frame.sp + 0x328) = 0x1452;
    int32_t v169 = frame.sp;
    for (;;) {
        uint64_t v173 = u64(v23 + 8);
        uint64_t v174 = u64(v23 + 0x10);
        uint64_t v175 = u64(v23 + 0x18);
        u64(v169) = u64(v23);
        u64(v169 + 8) = v173;
        u64(v169 + 0x10) = v174;
        u64(v169 + 0x18) = v175;
        v23 += 0x20;
        v169 += 0x20;
        if (v23 == frame.sp + 0x340) {
            if (announcer::uses_copy() == 0) {
                v179 = 0x3D7220;
            } else {
                v179 = 0x4A15A8;
            }
            uint64_t v181 = u64(v179 + 8);
            uint64_t v182 = u64(v179 + 0x10);
            u64(frame.sp + 0x1A0) = u64(v179);
            u64(frame.sp + 0x1A8) = v181;
            u64(frame.sp + 0x1B0) = v182;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x1E0) = u64(frame.sp + 0x1A0);
                u64(frame.sp + 0x1E8) = u64(frame.sp + 0x1A8);
                u64(frame.sp + 0x1F0) = u64(frame.sp + 0x1B0);
                announcer::spoke() = call(f_0023ECC0, 0x24307C, frame.sp, 0xD, frame.sp + 0x1E0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x2D;
            return ret(0x2D);
        }
    }
}
DECOMP_PORT(00242D28, 0)

// AnnounceNode41Say
static void decomp_002430B8(void) {
    Frame frame(0x1F0);
    int32_t v151;
    int32_t driver = call(f_001BBEE8, 0x2430EC, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x243100, driver);
    int32_t v24 = i32(v20 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x24310C, announcer::event_other_car());
    int32_t v32 = call_at(i32(i32(driver2) + 0x1C), 0x243120, driver2);
    int32_t v36 = i32(v32 + 0x248);
    int32_t driver3 = call(f_001BBEE8, 0x243130, u8(0xC6C80));
    int32_t v45 = call_at(i32(i32(driver3) + 0x1C), 0x243144, driver3);
    int32_t v48 = frame.sp + 0xC0;
    int32_t v49 = i32(v45 + 0x248);
    call(f_003A5FD0, 0x24315C, v48, 0, 0x20);
    i32(frame.sp + 0xC0) = 0x115A;
    i32(frame.sp + 0xC4) = call(f_00267A50, 0x24316C, v49);
    i32(frame.sp + 0xC8) = 0x115B;
    i32(frame.sp + 0xCC) = call(f_00267A40, 0x243180, v24);
    i32(frame.sp + 0xD0) = 0x115C;
    int32_t v68 = call(f_00267A20, 0x243194, v36);
    i32(frame.sp + 0xD8) = 0x1452;
    i32(frame.sp + 0xD4) = v68;
    call(f_003A5FD0, 0x2431AC, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE0) = 0x115D;
    i32(frame.sp + 0xE4) = call(f_00267A30, 0x2431BC, v24);
    i32(frame.sp + 0xE8) = 0x115E;
    int32_t v84 = call(f_00267A40, 0x2431D0, v24);
    i32(frame.sp + 0xF0) = 0x1452;
    i32(frame.sp + 0xEC) = v84;
    call(f_003A5FD0, 0x2431E8, frame.sp + 0x100, 0, 0x20);
    i32(frame.sp + 0x100) = 0x1153;
    int32_t v95 = call(f_00267A50, 0x2431F8, v49);
    i32(frame.sp + 0x10C) = 0x1452;
    i32(frame.sp + 0x104) = v95;
    i32(frame.sp + 0x108) = 0x1154;
    call(f_003A5FD0, 0x243218, frame.sp + 0x120, 0, 0x20);
    int32_t v106 = call(f_00267A50, 0x243220, v24);
    i32(frame.sp + 0x128) = 0x1452;
    i32(frame.sp + 0x120) = v106;
    i32(frame.sp + 0x124) = 0x1155;
    call(f_003A5FD0, 0x243240, frame.sp + 0x140, 0, 0x20);
    i32(frame.sp + 0x140) = 0x1156;
    int32_t v118 = call(f_00267A20, 0x243250, v49);
    i32(frame.sp + 0x148) = 0x1452;
    i32(frame.sp + 0x144) = v118;
    call(f_003A5FD0, 0x243268, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x160) = 0x1157;
    i32(frame.sp + 0x164) = call(f_00267A40, 0x24327C, v49);
    i32(frame.sp + 0x168) = 0xE14;
    i32(frame.sp + 0x16C) = call(f_00267A50, 0x243294, v24);
    i32(frame.sp + 0x170) = 0x1158;
    int32_t v140 = frame.sp;
    i32(frame.sp + 0x174) = 0x1452;
    for (;;) {
        uint64_t v145 = u64(v48 + 8);
        uint64_t v146 = u64(v48 + 0x10);
        uint64_t v147 = u64(v48 + 0x18);
        u64(v140) = u64(v48);
        u64(v140 + 8) = v145;
        u64(v140 + 0x10) = v146;
        u64(v140 + 0x18) = v147;
        v48 += 0x20;
        v140 += 0x20;
        if (v48 == frame.sp + 0x180) {
            if (announcer::uses_copy() == 0) {
                v151 = 0x3D7220;
            } else {
                v151 = 0x4A15A8;
            }
            uint64_t v153 = u64(v151 + 8);
            uint64_t v154 = u64(v151 + 0x10);
            u64(frame.sp + 0xC0) = u64(v151);
            u64(frame.sp + 0xC8) = v153;
            u64(frame.sp + 0xD0) = v154;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                announcer::spoke() = call(f_0023ECC0, 0x24337C, frame.sp, 6, frame.sp + 0x100);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x61;
            return ret(0x61);
        }
    }
}
DECOMP_PORT(002430B8, 0)

// AnnounceNode42Check
static void decomp_002433B8(void) {
    Frame frame(0x260);
    int32_t v33;
    int32_t v34;
    int32_t v4;
    int32_t v36;
    int32_t v6;
    int32_t driver;
    int32_t v18;
    int32_t v50;
    int32_t v29;
    v4 = 0;
    v6 = 0;
L243478:
    for (;;) {
        if (v6 >= call(f_00120C50, 0x243480)) {
            v18 = 0x31;
            if (v4 == 0) v18 = 0x32;
            announcer::node() = v18;
            return ret(v18);
        }
        v29 = 0;
        call(f_00120D40, 0x2433F8, i32(0x4A0CAC), frame.sp);
        v33 = i32(frame.sp + 0x1E0);
        v34 = v6 + 1;
        if (v33 > 0) {
            v36 = v29 * 0x10;
            for (;;) {
                if (i32(frame.sp + v36 + 4) != 1) {
                    ++v29;
                } else {
                    driver = call(f_001BBEE8, 0x243434, announcer_facts::car());
                    v50 = call_at(i32(i32(driver) + 0x1C), 0x243448, driver);
                    v33 = i32(frame.sp + 0x1E0);
                    if (i32(frame.sp + v36) == i32(v50 + 0x248)) {
                        v4 = 1;
                        break;
                    }
                    ++v29;
                }
                v36 = v29 * 0x10;
                if (v29 >= v33) {
                    v6 = v34;
                    goto L243478;
                }
            }
        }
        v6 = v34;
    }
}
DECOMP_PORT(002433B8, 0)

// AnnounceNode43Check
static void decomp_002434C0(void) {
    Frame frame(0x4A0);
    int32_t v6;
    int32_t v18;
    int32_t v19;
    int32_t driver;
    int32_t v37;
    int32_t v40;
    int32_t v47;
    int32_t i;
    int32_t v50;
    int32_t v51;
    int32_t v54;
    int32_t v59;
    int32_t v60;
    int32_t v66;
    int32_t v67;
    int32_t v73;
    int32_t v74;
    int32_t v76;
    int32_t v79;
    int32_t v80;
    int32_t v82;
    int32_t v84;
    int32_t v85;
    int32_t v88;
    int32_t v89;
    int32_t v92;
    int32_t v94;
    int32_t v98;
    int32_t v102;
    int32_t v104;
    int32_t v105;
    int32_t v107;
    int32_t v108;
    int32_t v110;
    int32_t v113;
    int32_t j;
    int32_t v127;
    int32_t v132;
    int32_t v142;
    int32_t driver2;
    int32_t v159;
    int32_t v162;
    int32_t v169;
    int32_t k;
    int32_t v172;
    int32_t v175;
    int32_t v182;
    v6 = 0;
    if (announcer::car_count() == 0) {
        v74 = announcer::car_count();
    } else {
        for (;;) {
            v18 = v6 * 4;
            v19 = announcer::has_eve_drivers();
            i32(frame.sp + v18 + 0x200) = v6;
            if (v19 == 0) {
                call(f_00120D10, 0x243528, 0x496750);
                announcer::has_eve_drivers() = 1;
            }
            driver = call(f_001BBEE8, 0x243540, v6);
            v37 = call_at(i32(i32(driver) + 0x1C), 0x243554, driver);
            v40 = i32(v37 + 0x248);
            if (announcer::has_eve_drivers() != 0) {
                v47 = announcer::eve_driver_count();
            } else {
                call(f_00120D10, 0x24356C, 0x496750);
                announcer::has_eve_drivers() = 1;
                v47 = announcer::eve_driver_count();
            }
            i = 0;
            if (v47 <= 0) {
                v50 = v6 + 1;
                v54 = 0;
            } else {
                v50 = v6 + 1;
                v51 = i * 0x10;
                for (;;) {
                    v54 = i;
                    if (i32(v51 + 0x496750) == v40) break;
                    ++i;
                    v51 = i * 0x10;
                    if (i >= v47) {
                        v54 = 0;
                        break;
                    }
                }
            }
            v59 = i32(v54 * 0x10 + 0x496758);
            v60 = call(f_00120C80, 0x2435D4, kKeep, v47, 0x496758);
            v66 = u8(announcer::car_places() + v6);
            v6 = v50;
            v67 = call(f_00123890, 0x2435EC, v60, v66);
            v73 = v6 < announcer::car_count();
            i32(frame.sp + v18) = v59 + v67;
            if (v73 == 0) {
                v74 = announcer::car_count();
                break;
            }
        }
    }
    v76 = 0;
    if (v74 != 0) {
        for (;;) {
            v79 = v76 * 4;
            v80 = v76 + 1;
            v82 = i32(frame.sp + v79);
            v84 = v76;
            v85 = v80;
            if (v80 < announcer::car_count()) {
                v88 = announcer::car_count();
                v89 = v80 * 4 + frame.sp;
                v92 = (v88 - v80) & 3;
                if (v80 < v88) {
                    if (v92 == 0) {
                        v98 = i32(v89);
                        goto L2436EC;
                    }
                    v94 = i32(v89);
                    if (v92 < 2) goto L2436C4;
                    if (v92 >= 3) {
                        v89 += 4;
                        if (v82 < v94) {
                            v82 = v94;
                            v84 = v80;
                        }
                        v85 = v76 + 2;
                        v94 = i32(v89);
                    }
                    v89 += 4;
                    if (v82 < v94) {
                        v82 = v94;
                        v84 = v85;
                    }
                    ++v85;
                }
                v94 = i32(v89);
L2436C4:
                if (v82 >= v94) {
                    ++v85;
                } else {
                    v82 = v94;
                    v84 = v85;
                    ++v85;
                }
                v89 += 4;
                if (v85 >= v88) goto L243758;
L2436E8:
                for (;;) {
                    v98 = i32(v89);
                    break;
                }
L2436EC:
                if (v82 >= v98) {
                    v102 = i32(v89 + 4);
                } else {
                    v82 = v98;
                    v84 = v85;
                    v102 = i32(v89 + 4);
                }
                v104 = v85 + 1;
                if (v82 < v102) {
                    v82 = v102;
                    v84 = v104;
                }
                v105 = i32(v89 + 8);
                v107 = v85 + 2;
                if (v82 < v105) {
                    v82 = v105;
                    v84 = v107;
                }
                v108 = i32(v89 + 0xC);
                v110 = v85 + 3;
                if (v82 < v108) {
                    v82 = v108;
                    v84 = v110;
                }
                v85 += 4;
                v89 += 0x10;
                if (v85 < v88) goto L2436E8;
            }
L243758:
            if (v76 != v84) {
                v113 = v84 * 4;
                call(f_00257E38, 0x24376C, frame.sp + v79, frame.sp + v113);
                call(f_00257E38, 0x243778, frame.sp + v79 + 0x200, frame.sp + v113 + 0x200);
            }
            v76 = v80;
            if (v76 >= announcer::car_count()) break;
        }
    }
    j = 0;
    v127 = 0;
    if (announcer::car_count() != 0) {
        v132 = announcer::car_count();
        if (i32(frame.sp + 0x200) != announcer_facts::car()) {
            for (;;) {
                ++j;
                if (j >= v132) break;
                v132 = announcer::car_count();
                if (i32(frame.sp + j * 4 + 0x50) == announcer_facts::car()) {
                    v127 = j + 1;
                    break;
                }
            }
        } else {
            v127 = 1;
        }
    }
    v142 = announcer_facts::car();
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x243800, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    driver2 = call(f_001BBEE8, 0x243818, v142);
    v159 = call_at(i32(i32(driver2) + 0x1C), 0x24382C, driver2);
    v162 = i32(v159 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v169 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x243844, 0x496750);
        announcer::has_eve_drivers() = 1;
        v169 = announcer::eve_driver_count();
    }
    k = 0;
    if (v169 <= 0) {
        v175 = 0;
    } else {
        v172 = k * 0x10;
        for (;;) {
            v175 = k;
            if (i32(v172 + 0x496750) == v162) break;
            ++k;
            v172 = k * 0x10;
            if (k >= v169) {
                v175 = 0;
                break;
            }
        }
    }
    v182 = 0x33;
    if (v127 >= i32(v175 * 0x10 + 0x496754)) {
        v182 = 0x34;
        announcer::node() = 0x34;
    } else {
        announcer::node() = v182;
    }
    return ret(v182);
}
DECOMP_PORT(002434C0, 0)

// AnnounceNode46Say
static void decomp_002438F0(void) {
    Frame frame(0x620);
    int32_t v286;
    int32_t driver = call(f_001BBEE8, 0x243924, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x243938, driver);
    int32_t v23 = frame.sp + 0x2E0;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x243950, v23, 0, 0x20);
    int32_t v32 = call(f_00267A50, 0x243958, v24);
    i32(frame.sp + 0x2E8) = 0x1452;
    i32(frame.sp + 0x2E0) = v32;
    i32(frame.sp + 0x2E4) = 0x11A8;
    call(f_003A5FD0, 0x243978, frame.sp + 0x300, 0, 0x20);
    int32_t v43 = call(f_00267A50, 0x243980, v24);
    i32(frame.sp + 0x308) = 0x1452;
    i32(frame.sp + 0x300) = v43;
    i32(frame.sp + 0x304) = 0x11B5;
    call(f_003A5FD0, 0x2439A0, frame.sp + 0x320, 0, 0x20);
    i32(frame.sp + 0x320) = 0x11C2;
    int32_t v55 = call(f_00267A40, 0x2439B0, v24);
    i32(frame.sp + 0x328) = 0x1452;
    i32(frame.sp + 0x324) = v55;
    call(f_003A5FD0, 0x2439C8, frame.sp + 0x340, 0, 0x20);
    i32(frame.sp + 0x340) = 0x11C6;
    int32_t v66 = call(f_00267A40, 0x2439D8, v24);
    i32(frame.sp + 0x34C) = 0x1452;
    i32(frame.sp + 0x344) = v66;
    i32(frame.sp + 0x348) = 0x11C7;
    call(f_003A5FD0, 0x2439F8, frame.sp + 0x360, 0, 0x20);
    i32(frame.sp + 0x360) = 0x11C8;
    int32_t v78 = call(f_00267A50, 0x243A08, v24);
    i32(frame.sp + 0x36C) = 0x1452;
    i32(frame.sp + 0x364) = v78;
    i32(frame.sp + 0x368) = 0x11C9;
    call(f_003A5FD0, 0x243A28, frame.sp + 0x380, 0, 0x20);
    int32_t v89 = call(f_00267A50, 0x243A30, v24);
    i32(frame.sp + 0x388) = 0x1452;
    i32(frame.sp + 0x380) = v89;
    i32(frame.sp + 0x384) = 0x11CC;
    call(f_003A5FD0, 0x243A50, frame.sp + 0x3A0, 0, 0x20);
    int32_t v100 = call(f_00267A50, 0x243A58, v24);
    i32(frame.sp + 0x3A8) = 0x1452;
    i32(frame.sp + 0x3A0) = v100;
    i32(frame.sp + 0x3A4) = 0x11CD;
    call(f_003A5FD0, 0x243A78, frame.sp + 0x3C0, 0, 0x20);
    i32(frame.sp + 0x3C0) = 0x11CE;
    int32_t v112 = call(f_00267A50, 0x243A88, v24);
    i32(frame.sp + 0x3CC) = 0x1452;
    i32(frame.sp + 0x3C4) = v112;
    i32(frame.sp + 0x3C8) = 0x11CF;
    call(f_003A5FD0, 0x243AA8, frame.sp + 0x3E0, 0, 0x20);
    i32(frame.sp + 0x3E0) = 0x11A4;
    int32_t v124 = call(f_00267A50, 0x243AB8, v24);
    i32(frame.sp + 0x3EC) = 0x1452;
    i32(frame.sp + 0x3E4) = v124;
    i32(frame.sp + 0x3E8) = 0x11A5;
    call(f_003A5FD0, 0x243AD8, frame.sp + 0x400, 0, 0x20);
    i32(frame.sp + 0x400) = 0x11A6;
    int32_t v136 = call(f_00267A40, 0x243AE8, v24);
    i32(frame.sp + 0x40C) = 0x1452;
    i32(frame.sp + 0x404) = v136;
    i32(frame.sp + 0x408) = 0x11A7;
    call(f_003A5FD0, 0x243B08, frame.sp + 0x420, 0, 0x20);
    i32(frame.sp + 0x420) = 0x11AA;
    int32_t v148 = call(f_00267A40, 0x243B18, v24);
    i32(frame.sp + 0x428) = 0x1452;
    i32(frame.sp + 0x424) = v148;
    call(f_003A5FD0, 0x243B30, frame.sp + 0x440, 0, 0x20);
    i32(frame.sp + 0x444) = 0x1452;
    i32(frame.sp + 0x440) = 0x11AB;
    call(f_003A5FD0, 0x243B4C, frame.sp + 0x460, 0, 0x20);
    i32(frame.sp + 0x464) = 0x1452;
    i32(frame.sp + 0x460) = 0x11AC;
    call(f_003A5FD0, 0x243B68, frame.sp + 0x480, 0, 0x20);
    i32(frame.sp + 0x480) = 0x11AD;
    int32_t v173 = call(f_00267A40, 0x243B78, v24);
    i32(frame.sp + 0x48C) = 0x1452;
    i32(frame.sp + 0x484) = v173;
    i32(frame.sp + 0x488) = 0x11AE;
    call(f_003A5FD0, 0x243B98, frame.sp + 0x4A0, 0, 0x20);
    int32_t v184 = call(f_00267A50, 0x243BA0, v24);
    i32(frame.sp + 0x4A8) = 0x1452;
    i32(frame.sp + 0x4A0) = v184;
    i32(frame.sp + 0x4A4) = 0x11AF;
    call(f_003A5FD0, 0x243BC0, frame.sp + 0x4C0, 0, 0x20);
    int32_t v195 = call(f_00267A50, 0x243BC8, v24);
    i32(frame.sp + 0x4C8) = 0x1452;
    i32(frame.sp + 0x4C0) = v195;
    i32(frame.sp + 0x4C4) = 0x11B0;
    call(f_003A5FD0, 0x243BE8, frame.sp + 0x4E0, 0, 0x20);
    i32(frame.sp + 0x4E0) = 0x11B1;
    int32_t v207 = call(f_00267A50, 0x243BF8, v24);
    i32(frame.sp + 0x4EC) = 0x1452;
    i32(frame.sp + 0x4E4) = v207;
    i32(frame.sp + 0x4E8) = 0x11B2;
    call(f_003A5FD0, 0x243C18, frame.sp + 0x500, 0, 0x20);
    int32_t v218 = call(f_00267A50, 0x243C20, v24);
    i32(frame.sp + 0x508) = 0x1452;
    i32(frame.sp + 0x500) = v218;
    i32(frame.sp + 0x504) = 0x11B3;
    call(f_003A5FD0, 0x243C40, frame.sp + 0x520, 0, 0x20);
    int32_t v229 = call(f_00267A50, 0x243C48, v24);
    i32(frame.sp + 0x528) = 0x1452;
    i32(frame.sp + 0x520) = v229;
    i32(frame.sp + 0x524) = 0x11B8;
    call(f_003A5FD0, 0x243C68, frame.sp + 0x540, 0, 0x20);
    int32_t v240 = call(f_00267A50, 0x243C70, v24);
    i32(frame.sp + 0x548) = 0x1452;
    i32(frame.sp + 0x540) = v240;
    i32(frame.sp + 0x544) = 0x11BA;
    call(f_003A5FD0, 0x243C90, frame.sp + 0x560, 0, 0x20);
    i32(frame.sp + 0x560) = 0x11BC;
    int32_t v252 = call(f_00267A50, 0x243CA0, v24);
    i32(frame.sp + 0x56C) = 0x1452;
    i32(frame.sp + 0x564) = v252;
    i32(frame.sp + 0x568) = 0x11BD;
    call(f_003A5FD0, 0x243CC0, frame.sp + 0x580, 0, 0x20);
    int32_t v263 = call(f_00267A50, 0x243CC8, v24);
    i32(frame.sp + 0x588) = 0x1452;
    i32(frame.sp + 0x580) = v263;
    i32(frame.sp + 0x584) = 0x11BE;
    call(f_003A5FD0, 0x243CEC, frame.sp + 0x5A0, 0, 0x20);
    i32(frame.sp + 0x5A4) = 0x1452;
    i32(frame.sp + 0x5A0) = 0x11C1;
    int32_t v275 = frame.sp;
    for (;;) {
        uint64_t v280 = u64(v23 + 8);
        uint64_t v281 = u64(v23 + 0x10);
        uint64_t v282 = u64(v23 + 0x18);
        u64(v275) = u64(v23);
        u64(v275 + 8) = v280;
        u64(v275 + 0x10) = v281;
        u64(v275 + 0x18) = v282;
        v23 += 0x20;
        v275 += 0x20;
        if (v23 == frame.sp + 0x5C0) {
            if (announcer::uses_copy() == 0) {
                v286 = 0x3D7220;
            } else {
                v286 = 0x4A15A8;
            }
            uint64_t v288 = u64(v286 + 8);
            uint64_t v289 = u64(v286 + 0x10);
            u64(frame.sp + 0x2E0) = u64(v286);
            u64(frame.sp + 0x2E8) = v288;
            u64(frame.sp + 0x2F0) = v289;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x320) = u64(frame.sp + 0x2E0);
                u64(frame.sp + 0x328) = u64(frame.sp + 0x2E8);
                u64(frame.sp + 0x330) = u64(frame.sp + 0x2F0);
                announcer::spoke() = call(f_0023ECC0, 0x243DD0, frame.sp, 0x17, frame.sp + 0x320);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x2F;
            return ret(0x2F);
        }
    }
}
DECOMP_PORT(002438F0, 0)

// AnnounceNode49Say
static void decomp_00243E08(void) {
    Frame frame(0x120);
    int32_t v80;
    int32_t driver = call(f_001BBEE8, 0x243E38, announcer::event_car());
    int32_t v19 = call_at(i32(i32(driver) + 0x1C), 0x243E4C, driver);
    int32_t v25 = frame.sp + 0x60;
    int32_t v28 = i32(v19 + 0x248);
    int32_t v32 = u8(announcer::car_places() + announcer_facts::car());
    call(f_003A5FD0, 0x243E7C, v25, 0, 0x20);
    int32_t v37 = call(f_00267A30, 0x243E84, v28);
    i32(frame.sp + 0x68) = 0x1452;
    i32(frame.sp + 0x60) = v37;
    i32(frame.sp + 0x64) = 0x11D5;
    call(f_003A5FD0, 0x243EA4, frame.sp + 0x80, 0, 0x20);
    i32(frame.sp + 0x80) = call(f_00267A30, 0x243EAC, v28);
    i32(frame.sp + 0x84) = 0x11D0;
    int32_t v54 = call(f_002679E0, 0x243EC4, v32);
    i32(frame.sp + 0x8C) = 0x1452;
    i32(frame.sp + 0x88) = v54;
    call(f_003A5FD0, 0x243EDC, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA0) = call(f_00267A50, 0x243EE4, v28);
    i32(frame.sp + 0xA4) = 0x11D1;
    int32_t v69 = frame.sp;
    i32(frame.sp + 0xA8) = 0x1452;
    for (;;) {
        uint64_t v74 = u64(v25 + 8);
        uint64_t v75 = u64(v25 + 0x10);
        uint64_t v76 = u64(v25 + 0x18);
        u64(v69) = u64(v25);
        u64(v69 + 8) = v74;
        u64(v69 + 0x10) = v75;
        u64(v69 + 0x18) = v76;
        v25 += 0x20;
        v69 += 0x20;
        if (v25 == frame.sp + 0xC0) {
            if (announcer::uses_copy() == 0) {
                v80 = 0x3D7220;
            } else {
                v80 = 0x4A15A8;
            }
            uint64_t v82 = u64(v80 + 8);
            uint64_t v83 = u64(v80 + 0x10);
            u64(frame.sp + 0x60) = u64(v80);
            u64(frame.sp + 0x68) = v82;
            u64(frame.sp + 0x70) = v83;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x243FD0, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x61;
            return ret(0x61);
        }
    }
}
DECOMP_PORT(00243E08, 0)

// AnnounceNode50Say
static void decomp_00244008(void) {
    Frame frame(0x120);
    int32_t v70;
    int32_t driver = call(f_001BBEE8, 0x244038, announcer::event_car());
    int32_t v19 = call_at(i32(i32(driver) + 0x1C), 0x24404C, driver);
    int32_t v23 = i32(v19 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x244058, announcer::event_other_car());
    int32_t v31 = call_at(i32(i32(driver2) + 0x1C), 0x24406C, driver2);
    int32_t v34 = i32(v31 + 0x248);
    call(f_003A5FD0, 0x244080, frame.sp + 0x40, 0, 0x20);
    i32(frame.sp + 0x40) = 0x11D8;
    i32(frame.sp + 0x44) = call(f_00267A50, 0x244090, v34);
    i32(frame.sp + 0x48) = 0x11D9;
    i32(frame.sp + 0x4C) = 0x1452;
    call(f_003A5FD0, 0x2440B0, frame.sp + 0x60, 0, 0x20);
    i32(frame.sp + 0x60) = call(f_00267A50, 0x2440B8, v23);
    i32(frame.sp + 0x64) = 0x11D7;
    i32(frame.sp + 0x68) = 0x1452;
    int32_t v59 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x40);
    u64(frame.sp + 8) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
    if (v59 == 0) {
        v70 = 0x3D7220;
    } else {
        v70 = 0x4A15A8;
    }
    uint64_t v72 = u64(v70 + 8);
    uint64_t v73 = u64(v70 + 0x10);
    u64(frame.sp + 0x40) = u64(v70);
    u64(frame.sp + 0x48) = v72;
    u64(frame.sp + 0x50) = v73;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
        u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x2441E4, frame.sp, 2, frame.sp + 0xA0);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x35;
    return ret(0x35);
}
DECOMP_PORT(00244008, 0)

// AnnounceNode51Say
static void decomp_00244220(void) {
    Frame frame(0x1A0);
    int32_t v89;
    int32_t driver = call(f_001BBEE8, 0x244254, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x244268, driver);
    int32_t v23 = frame.sp + 0xA0;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x244280, v23, 0, 0x20);
    int32_t v32 = call(f_00267A50, 0x244288, v24);
    i32(frame.sp + 0xA8) = 0x1452;
    i32(frame.sp + 0xA0) = v32;
    i32(frame.sp + 0xA4) = 0x11E5;
    call(f_003A5FD0, 0x2442A8, frame.sp + 0xC0, 0, 0x20);
    int32_t v43 = call(f_00267A50, 0x2442B0, v24);
    i32(frame.sp + 0xC8) = 0x1452;
    i32(frame.sp + 0xC0) = v43;
    i32(frame.sp + 0xC4) = 0x11E6;
    call(f_003A5FD0, 0x2442D0, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE4) = 0x1452;
    i32(frame.sp + 0xE0) = 0x11DC;
    call(f_003A5FD0, 0x2442EC, frame.sp + 0x100, 0, 0x20);
    i32(frame.sp + 0x100) = 0x11DD;
    int32_t v62 = call(f_00267A50, 0x2442FC, v24);
    i32(frame.sp + 0x10C) = 0x1452;
    i32(frame.sp + 0x104) = v62;
    i32(frame.sp + 0x108) = 0x11DE;
    call(f_003A5FD0, 0x24431C, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x120) = call(f_00267A30, 0x244324, v24);
    i32(frame.sp + 0x124) = 0x11E0;
    int32_t v78 = frame.sp;
    i32(frame.sp + 0x128) = 0x1452;
    for (;;) {
        uint64_t v83 = u64(v23 + 8);
        uint64_t v84 = u64(v23 + 0x10);
        uint64_t v85 = u64(v23 + 0x18);
        u64(v78) = u64(v23);
        u64(v78 + 8) = v83;
        u64(v78 + 0x10) = v84;
        u64(v78 + 0x18) = v85;
        v23 += 0x20;
        v78 += 0x20;
        if (v23 == frame.sp + 0x140) {
            if (announcer::uses_copy() == 0) {
                v89 = 0x3D7220;
            } else {
                v89 = 0x4A15A8;
            }
            uint64_t v91 = u64(v89 + 8);
            uint64_t v92 = u64(v89 + 0x10);
            u64(frame.sp + 0xA0) = u64(v89);
            u64(frame.sp + 0xA8) = v91;
            u64(frame.sp + 0xB0) = v92;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x244410, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x27;
            return ret(0x27);
        }
    }
}
DECOMP_PORT(00244220, 0)

// AnnounceNode52Say
static void decomp_00244448(void) {
    Frame frame(0x110);
    int32_t v57;
    int32_t driver = call(f_001BBEE8, 0x244474, announcer::event_other_car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x244488, driver);
    int32_t v21 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x24449C, frame.sp + 0x40, 0, 0x20);
    i32(frame.sp + 0x40) = call(f_00267A50, 0x2444A4, v21);
    i32(frame.sp + 0x44) = 0x11E9;
    i32(frame.sp + 0x48) = 0x1452;
    call(f_003A5FD0, 0x2444C4, frame.sp + 0x60, 0, 0x20);
    i32(frame.sp + 0x60) = 0x11EA;
    i32(frame.sp + 0x64) = call(f_00267A50, 0x2444D4, v21);
    i32(frame.sp + 0x68) = 0x11EB;
    i32(frame.sp + 0x6C) = 0x1452;
    int32_t v46 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x40);
    u64(frame.sp + 8) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
    if (v46 == 0) {
        v57 = 0x3D7220;
    } else {
        v57 = 0x4A15A8;
    }
    uint64_t v59 = u64(v57 + 8);
    uint64_t v60 = u64(v57 + 0x10);
    u64(frame.sp + 0x40) = u64(v57);
    u64(frame.sp + 0x48) = v59;
    u64(frame.sp + 0x50) = v60;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
        u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x244600, frame.sp, 2, frame.sp + 0xA0);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x2C;
    return ret(0x2C);
}
DECOMP_PORT(00244448, 0)

// AnnounceNode59Say
static void decomp_00244640(void) {
    Frame frame(0x830);
    int32_t v35;
    int32_t v39;
    int32_t v57;
    int32_t v245;
    int32_t v9 = -1;
    int32_t driver = call(f_001BBEE8, 0x244678, announcer::event_car());
    int32_t i = 0;
    int32_t v22 = call_at(i32(i32(driver) + 0x1C), 0x24468C, driver);
    int32_t v25 = i32(v22 + 0x248);
    int32_t v26 = call(f_00120C50, 0x244694);
    call(f_00120D40, 0x2446A0, v26 - 1, frame.sp);
    for (;;) {
        v35 = i32(frame.sp + 0x1E0);
        if (i >= v35) break;
        v39 = i * 0x10;
        int32_t driver2 = call(f_001BBEE8, 0x2446C8, announcer_facts::car());
        int32_t v49 = call_at(i32(i32(driver2) + 0x1C), 0x2446DC, driver2);
        if (i32(frame.sp + v39) == i32(v49 + 0x248)) {
            v35 = i32(frame.sp + 0x1E0);
            v9 = i32(frame.sp + v39 + 4);
            break;
        }
        ++i;
    }
    int32_t v56 = frame.sp + 0x4D0;
    if (i != v35) {
        call(f_003A5FD0, 0x24471C, v56, 0, 0x20);
        i32(frame.sp + 0x4D4) = 0x1452;
        i32(frame.sp + 0x4D0) = 0x1203;
        call(f_003A5FD0, 0x24473C, frame.sp + 0x4F0, 0, 0x20);
        i32(frame.sp + 0x4F4) = 0x1452;
        i32(frame.sp + 0x4F0) = 0x120E;
        call(f_003A5FD0, 0x24475C, frame.sp + 0x510, 0, 0x20);
        i32(frame.sp + 0x514) = 0x1452;
        i32(frame.sp + 0x510) = 0x1219;
        call(f_003A5FD0, 0x244778, frame.sp + 0x530, 0, 0x20);
        i32(frame.sp + 0x534) = 0x1452;
        i32(frame.sp + 0x530) = 0x121D;
        call(f_003A5FD0, 0x244794, frame.sp + 0x550, 0, 0x20);
        i32(frame.sp + 0x550) = 0x121E;
        int32_t v96 = call(f_002679E0, 0x2447A4, v9);
        i32(frame.sp + 0x55C) = 0x1452;
        i32(frame.sp + 0x554) = v96;
        i32(frame.sp + 0x558) = 0x121F;
        call(f_003A5FD0, 0x2447C4, frame.sp + 0x570, 0, 0x20);
        i32(frame.sp + 0x574) = 0x1452;
        i32(frame.sp + 0x570) = 0x1220;
        call(f_003A5FD0, 0x2447E0, frame.sp + 0x590, 0, 0x20);
        i32(frame.sp + 0x594) = 0x1452;
        i32(frame.sp + 0x590) = 0x1221;
        call(f_003A5FD0, 0x2447FC, frame.sp + 0x5B0, 0, 0x20);
        i32(frame.sp + 0x5B4) = 0x1452;
        i32(frame.sp + 0x5B0) = 0x1222;
        call(f_003A5FD0, 0x244818, frame.sp + 0x5D0, 0, 0x20);
        i32(frame.sp + 0x5D4) = 0x1452;
        i32(frame.sp + 0x5D0) = 0x11FC;
        call(f_003A5FD0, 0x244834, frame.sp + 0x5F0, 0, 0x20);
        int32_t v135 = call(f_00267A50, 0x24483C, v25);
        i32(frame.sp + 0x5F8) = 0x1452;
        i32(frame.sp + 0x5F0) = v135;
        i32(frame.sp + 0x5F4) = 0x1200;
        call(f_003A5FD0, 0x24485C, frame.sp + 0x610, 0, 0x20);
        i32(frame.sp + 0x614) = 0x1452;
        i32(frame.sp + 0x610) = 0x1201;
        call(f_003A5FD0, 0x244878, frame.sp + 0x630, 0, 0x20);
        i32(frame.sp + 0x634) = 0x1452;
        i32(frame.sp + 0x630) = 0x1205;
        call(f_003A5FD0, 0x244894, frame.sp + 0x650, 0, 0x20);
        i32(frame.sp + 0x654) = 0x1452;
        i32(frame.sp + 0x650) = 0x1208;
        call(f_003A5FD0, 0x2448B0, frame.sp + 0x670, 0, 0x20);
        i32(frame.sp + 0x674) = 0x1452;
        i32(frame.sp + 0x670) = 0x1209;
        call(f_003A5FD0, 0x2448CC, frame.sp + 0x690, 0, 0x20);
        i32(frame.sp + 0x694) = 0x1452;
        i32(frame.sp + 0x690) = 0x120A;
        call(f_003A5FD0, 0x2448E8, frame.sp + 0x6B0, 0, 0x20);
        i32(frame.sp + 0x6B4) = 0x1452;
        i32(frame.sp + 0x6B0) = 0x120B;
        call(f_003A5FD0, 0x244904, frame.sp + 0x6D0, 0, 0x20);
        i32(frame.sp + 0x6D4) = 0x1452;
        i32(frame.sp + 0x6D0) = 0x120C;
        call(f_003A5FD0, 0x244920, frame.sp + 0x6F0, 0, 0x20);
        i32(frame.sp + 0x6F4) = 0x1452;
        i32(frame.sp + 0x6F0) = 0x120D;
        call(f_003A5FD0, 0x24493C, frame.sp + 0x710, 0, 0x20);
        i32(frame.sp + 0x714) = 0x1452;
        i32(frame.sp + 0x710) = 0x120F;
        call(f_003A5FD0, 0x244958, frame.sp + 0x730, 0, 0x20);
        i32(frame.sp + 0x734) = 0x1452;
        i32(frame.sp + 0x730) = 0x1212;
        call(f_003A5FD0, 0x244974, frame.sp + 0x750, 0, 0x20);
        int32_t v216 = call(f_00267A50, 0x24497C, v25);
        i32(frame.sp + 0x758) = 0x1452;
        i32(frame.sp + 0x750) = v216;
        i32(frame.sp + 0x754) = 0x1213;
        call(f_003A5FD0, 0x24499C, frame.sp + 0x770, 0, 0x20);
        i32(frame.sp + 0x774) = 0x1452;
        i32(frame.sp + 0x770) = 0x1214;
        call(f_003A5FD0, 0x2449B8, frame.sp + 0x790, 0, 0x20);
        i32(frame.sp + 0x794) = 0x1452;
        i32(frame.sp + 0x790) = 0x121C;
        int32_t v234 = frame.sp + 0x1F0;
        for (;;) {
            uint64_t v239 = u64(v56 + 8);
            uint64_t v240 = u64(v56 + 0x10);
            uint64_t v241 = u64(v56 + 0x18);
            u64(v234) = u64(v56);
            u64(v234 + 8) = v239;
            u64(v234 + 0x10) = v240;
            u64(v234 + 0x18) = v241;
            v56 += 0x20;
            v234 += 0x20;
            if (v56 == frame.sp + 0x7B0) {
                if (announcer::uses_copy() == 0) {
                    v245 = 0x3D7220;
                } else {
                    v245 = 0x4A15A8;
                }
                uint64_t v247 = u64(v245 + 8);
                uint64_t v248 = u64(v245 + 0x10);
                u64(frame.sp) = u64(v245);
                u64(frame.sp + 8) = v247;
                u64(frame.sp + 0x10) = v248;
                v57 = 0x61;
                if (announcer::spoke() != 0) break;
                u64(frame.sp + 0x40) = u64(frame.sp);
                u64(frame.sp + 0x48) = u64(frame.sp + 8);
                u64(frame.sp + 0x50) = u64(frame.sp + 0x10);
                announcer::spoke() = call(f_0023ECC0, 0x244AA0, frame.sp + 0x1F0, 0x17, frame.sp + 0x40);
                announcer::event() = 0;
                announcer::walks_on() = 0;
                v57 = 0x61;
                break;
            }
        }
    } else {
        v57 = -1;
    }
    announcer::node() = v57;
    return ret(v57);
}
DECOMP_PORT(00244640, 0)

// AnnounceNode60Say
static void decomp_00244AE0(void) {
    Frame frame(0x1A0);
    int32_t v92;
    int32_t driver = call(f_001BBEE8, 0x244B14, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x244B28, driver);
    int32_t v23 = frame.sp + 0xA0;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x244B40, v23, 0, 0x20);
    int32_t v32 = call(f_00267A30, 0x244B48, v24);
    i32(frame.sp + 0xA8) = 0x1452;
    i32(frame.sp + 0xA0) = v32;
    i32(frame.sp + 0xA4) = 0x1224;
    call(f_003A5FD0, 0x244B68, frame.sp + 0xC0, 0, 0x20);
    int32_t v43 = call(f_00267A50, 0x244B70, v24);
    i32(frame.sp + 0xC8) = 0x1452;
    i32(frame.sp + 0xC0) = v43;
    i32(frame.sp + 0xC4) = 0x1225;
    call(f_003A5FD0, 0x244B90, frame.sp + 0xE0, 0, 0x20);
    int32_t v54 = call(f_00267A50, 0x244B98, v24);
    i32(frame.sp + 0xE8) = 0x1452;
    i32(frame.sp + 0xE0) = v54;
    i32(frame.sp + 0xE4) = 0x1226;
    call(f_003A5FD0, 0x244BB8, frame.sp + 0x100, 0, 0x20);
    int32_t v65 = call(f_00267A50, 0x244BC0, v24);
    i32(frame.sp + 0x108) = 0x1452;
    i32(frame.sp + 0x100) = v65;
    i32(frame.sp + 0x104) = 0x1227;
    call(f_003A5FD0, 0x244BE0, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x120) = 0x1228;
    i32(frame.sp + 0x124) = call(f_00267A40, 0x244BF4, v24);
    i32(frame.sp + 0x128) = 0x1452;
    int32_t v82 = frame.sp;
    for (;;) {
        uint64_t v86 = u64(v23 + 8);
        uint64_t v87 = u64(v23 + 0x10);
        uint64_t v88 = u64(v23 + 0x18);
        u64(v82) = u64(v23);
        u64(v82 + 8) = v86;
        u64(v82 + 0x10) = v87;
        u64(v82 + 0x18) = v88;
        v23 += 0x20;
        v82 += 0x20;
        if (v23 == frame.sp + 0x140) {
            if (announcer::uses_copy() == 0) {
                v92 = 0x3D7220;
            } else {
                v92 = 0x4A15A8;
            }
            uint64_t v94 = u64(v92 + 8);
            uint64_t v95 = u64(v92 + 0x10);
            u64(frame.sp + 0xA0) = u64(v92);
            u64(frame.sp + 0xA8) = v94;
            u64(frame.sp + 0xB0) = v95;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x244CD4, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            int32_t v114 = 0x84;
            if (call(f_0012F4F0, 0x244CF0, 5, 0x64) + 1 >= 0x19) v114 = 0x40;
            announcer::node() = v114;
            return ret(v114);
        }
    }
}
DECOMP_PORT(00244AE0, 0)

// AnnounceNode61Say
static void decomp_00244D28(void) {
    Frame frame(0x1E0);
    int32_t v95;
    int32_t driver = call(f_001BBEE8, 0x244D5C, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x244D70, driver);
    int32_t v23 = frame.sp + 0xC0;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x244D88, v23, 0, 0x20);
    int32_t v32 = call(f_00267A50, 0x244D90, v24);
    i32(frame.sp + 0xC8) = 0x1452;
    i32(frame.sp + 0xC0) = v32;
    i32(frame.sp + 0xC4) = 0x1230;
    call(f_003A5FD0, 0x244DB0, frame.sp + 0xE0, 0, 0x20);
    int32_t v43 = call(f_00267A50, 0x244DB8, v24);
    i32(frame.sp + 0xE8) = 0x1452;
    i32(frame.sp + 0xE0) = v43;
    i32(frame.sp + 0xE4) = 0x1232;
    call(f_003A5FD0, 0x244DD8, frame.sp + 0x100, 0, 0x20);
    int32_t v54 = call(f_00267A50, 0x244DE0, v24);
    i32(frame.sp + 0x108) = 0x1452;
    i32(frame.sp + 0x100) = v54;
    i32(frame.sp + 0x104) = 0x1229;
    call(f_003A5FD0, 0x244E00, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0x122A;
    call(f_003A5FD0, 0x244E1C, frame.sp + 0x140, 0, 0x20);
    i32(frame.sp + 0x144) = 0x1452;
    i32(frame.sp + 0x140) = 0x122B;
    call(f_003A5FD0, 0x244E38, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x160) = call(f_00267A30, 0x244E40, v24);
    i32(frame.sp + 0x164) = 0x122E;
    int32_t v84 = frame.sp;
    i32(frame.sp + 0x168) = 0x1452;
    for (;;) {
        uint64_t v89 = u64(v23 + 8);
        uint64_t v90 = u64(v23 + 0x10);
        uint64_t v91 = u64(v23 + 0x18);
        u64(v84) = u64(v23);
        u64(v84 + 8) = v89;
        u64(v84 + 0x10) = v90;
        u64(v84 + 0x18) = v91;
        v23 += 0x20;
        v84 += 0x20;
        if (v23 == frame.sp + 0x180) {
            if (announcer::uses_copy() == 0) {
                v95 = 0x3D7220;
            } else {
                v95 = 0x4A15A8;
            }
            uint64_t v97 = u64(v95 + 8);
            uint64_t v98 = u64(v95 + 0x10);
            u64(frame.sp + 0xC0) = u64(v95);
            u64(frame.sp + 0xC8) = v97;
            u64(frame.sp + 0xD0) = v98;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                announcer::spoke() = call(f_0023ECC0, 0x244F2C, frame.sp, 6, frame.sp + 0x100);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            int32_t v117 = 0x83;
            if (call(f_0012F4F0, 0x244F48, 5, 0x64) + 1 >= 0x19) v117 = 0x40;
            announcer::node() = v117;
            return ret(v117);
        }
    }
}
DECOMP_PORT(00244D28, 0)

// AnnounceNode68Pick
static void decomp_00244F80(void) {
    Frame frame(0x270);
    int32_t v64;
    int32_t v4;
    int32_t v6;
    int32_t v38;
    int32_t v44;
    int32_t i;
    int32_t v26;
    int32_t v28;
    int32_t driver;
    v4 = 0;
    v6 = 0;
L245058:
    for (;;) {
        if (v6 >= call(f_00120C50, 0x245060) || v4 != 0) {
            if (v4 == 0) {
                v64 = 0xC5;
            } else {
                v64 = 0x45;
                if (call(f_0012F4F0, 0x245084, 5, 0xA) + 1 >= 5) v64 = 0x4A;
            }
            announcer::node() = v64;
            return ret(v64);
        }
        i = 0;
        call(f_00120D40, 0x244FC8, i32(0x4A0CAC), frame.sp);
        v26 = v6 + 1;
        if (v4 < i32(frame.sp + 0x1E0)) {
            v28 = i * 0x10;
            for (;;) {
                driver = call(f_001BBEE8, 0x244FEC, announcer_facts::car());
                v38 = call_at(i32(i32(driver) + 0x1C), 0x245000, driver);
                v44 = i32(frame.sp + 0x1E0);
                if (i32(frame.sp + v28) == i32(v38 + 0x248)) {
                    v4 = i32(frame.sp + v28 + 4) < u8(announcer::car_places() + announcer_facts::car()) ? 1 : v4;
                    break;
                }
                ++i;
                v28 = i * 0x10;
                if (i >= v44) {
                    v6 = v26;
                    goto L245058;
                }
            }
        }
        v6 = v26;
    }
}
DECOMP_PORT(00244F80, 0)

// AnnounceNode69Pick
static void decomp_002450D0(void) {
    Frame frame(0x270);
    int32_t v64;
    int32_t v4;
    int32_t v6;
    int32_t v38;
    int32_t v44;
    int32_t i;
    int32_t v26;
    int32_t v28;
    int32_t driver;
    v4 = 0;
    v6 = 0;
L2451A8:
    for (;;) {
        if (v6 >= call(f_00120C50, 0x2451B0) || v4 != 0) {
            if (v4 == 0) {
                v64 = 0xC6;
            } else {
                v64 = 0x46;
                if (call(f_0012F4F0, 0x2451D4, 5, 0xA) + 1 >= 5) v64 = 0x4B;
            }
            announcer::node() = v64;
            return ret(v64);
        }
        i = 0;
        call(f_00120D40, 0x245118, i32(0x4A0CAC), frame.sp);
        v26 = v6 + 1;
        if (v4 < i32(frame.sp + 0x1E0)) {
            v28 = i * 0x10;
            for (;;) {
                driver = call(f_001BBEE8, 0x24513C, announcer_facts::car());
                v38 = call_at(i32(i32(driver) + 0x1C), 0x245150, driver);
                v44 = i32(frame.sp + 0x1E0);
                if (i32(frame.sp + v28) == i32(v38 + 0x248)) {
                    v4 = u8(announcer::car_places() + announcer_facts::car()) < i32(frame.sp + v28 + 4) ? 1 : v4;
                    break;
                }
                ++i;
                v28 = i * 0x10;
                if (i >= v44) {
                    v6 = v26;
                    goto L2451A8;
                }
            }
        }
        v6 = v26;
    }
}
DECOMP_PORT(002450D0, 0)

// AnnounceNode72Say
static void decomp_00245220(void) {
    Frame frame(0x130);
    int32_t v77;
    int32_t v18;
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        int32_t driver = call(f_001BBEE8, 0x245280, announcer::event_car());
        int32_t v29 = call_at(i32(i32(driver) + 0x1C), 0x245294, driver);
        int32_t v38 = i32(v29 + 0x248);
        int32_t v41 = u8(announcer::car_places() + announcer_facts::car());
        call(f_003A5FD0, 0x2452C0, frame.sp + 0x40, 0, 0x20);
        i32(frame.sp + 0x40) = call(f_00267A50, 0x2452C8, v38);
        i32(frame.sp + 0x44) = 0x1256;
        i32(frame.sp + 0x48) = call(f_002679E0, 0x2452DC, v41);
        i32(frame.sp + 0x4C) = 0x1452;
        call(f_003A5FD0, 0x2452F4, frame.sp + 0x60, 0, 0x20);
        i32(frame.sp + 0x60) = call(f_00267A50, 0x2452FC, v38);
        i32(frame.sp + 0x64) = 0x1258;
        i32(frame.sp + 0x68) = 0x1452;
        int32_t v66 = announcer::uses_copy();
        u64(frame.sp) = u64(frame.sp + 0x40);
        u64(frame.sp + 8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
        u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
        u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
        u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
        u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
        u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
        if (v66 == 0) {
            v77 = 0x3D7220;
        } else {
            v77 = 0x4A15A8;
        }
        uint64_t v79 = u64(v77 + 8);
        uint64_t v80 = u64(v77 + 0x10);
        u64(frame.sp + 0x40) = u64(v77);
        u64(frame.sp + 0x48) = v79;
        u64(frame.sp + 0x50) = v80;
        v18 = 0x38;
        if (announcer::spoke() == 0) {
            u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
            u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
            u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
            announcer::spoke() = call(f_0023ECC0, 0x245428, frame.sp, 2, frame.sp + 0xA0);
            announcer::event() = 0;
            announcer::walks_on() = 0;
            v18 = 0x38;
        }
    } else {
        v18 = 0x43;
    }
    announcer::node() = v18;
    return ret(v18);
}
DECOMP_PORT(00245220, 0)

// AnnounceNode73Say
static void decomp_00245468(void) {
    Frame frame(0x2A0);
    int32_t v17;
    int32_t v147;
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        int32_t driver = call(f_001BBEE8, 0x2454C4, announcer::event_other_car());
        int32_t v28 = call_at(i32(i32(driver) + 0x1C), 0x2454D8, driver);
        int32_t v31 = frame.sp + 0x120;
        int32_t v32 = i32(v28 + 0x248);
        call(f_003A5FD0, 0x2454F0, v31, 0, 0x20);
        int32_t v40 = call(f_00267A50, 0x2454F8, v32);
        i32(frame.sp + 0x128) = 0x1452;
        i32(frame.sp + 0x120) = v40;
        i32(frame.sp + 0x124) = 0x125D;
        call(f_003A5FD0, 0x245518, frame.sp + 0x140, 0, 0x20);
        i32(frame.sp + 0x140) = 0x125E;
        int32_t v52 = call(f_00267A40, 0x245528, v32);
        i32(frame.sp + 0x14C) = 0x1452;
        i32(frame.sp + 0x144) = v52;
        i32(frame.sp + 0x148) = 0x125F;
        call(f_003A5FD0, 0x245548, frame.sp + 0x160, 0, 0x20);
        i32(frame.sp + 0x160) = 0x1260;
        int32_t v64 = call(f_00267A40, 0x245558, v32);
        i32(frame.sp + 0x16C) = 0x1452;
        i32(frame.sp + 0x164) = v64;
        i32(frame.sp + 0x168) = 0x1261;
        call(f_003A5FD0, 0x245578, frame.sp + 0x180, 0, 0x20);
        i32(frame.sp + 0x180) = 0x1262;
        int32_t v76 = call(f_00267A40, 0x245588, v32);
        i32(frame.sp + 0x18C) = 0x1452;
        i32(frame.sp + 0x184) = v76;
        i32(frame.sp + 0x188) = 0x1263;
        call(f_003A5FD0, 0x2455A8, frame.sp + 0x1A0, 0, 0x20);
        int32_t v87 = call(f_00267A50, 0x2455B0, v32);
        i32(frame.sp + 0x1A8) = 0x1452;
        i32(frame.sp + 0x1A0) = v87;
        i32(frame.sp + 0x1A4) = 0x1264;
        call(f_003A5FD0, 0x2455D0, frame.sp + 0x1C0, 0, 0x20);
        i32(frame.sp + 0x1C0) = 0x1259;
        int32_t v99 = call(f_00267A20, 0x2455E0, v32);
        i32(frame.sp + 0x1C8) = 0x1452;
        i32(frame.sp + 0x1C4) = v99;
        call(f_003A5FD0, 0x2455F8, frame.sp + 0x1E0, 0, 0x20);
        i32(frame.sp + 0x1E0) = 0x125A;
        int32_t v110 = call(f_00267A20, 0x245608, v32);
        i32(frame.sp + 0x1E8) = 0x1452;
        i32(frame.sp + 0x1E4) = v110;
        call(f_003A5FD0, 0x245620, frame.sp + 0x200, 0, 0x20);
        i32(frame.sp + 0x200) = 0x125B;
        int32_t v121 = call(f_00267A20, 0x245630, v32);
        i32(frame.sp + 0x208) = 0x1452;
        i32(frame.sp + 0x204) = v121;
        call(f_003A5FD0, 0x245648, frame.sp + 0x220, 0, 0x20);
        i32(frame.sp + 0x220) = call(f_00267A50, 0x245650, v32);
        i32(frame.sp + 0x224) = 0x125C;
        int32_t v136 = frame.sp;
        i32(frame.sp + 0x228) = 0x1452;
        for (;;) {
            uint64_t v141 = u64(v31 + 8);
            uint64_t v142 = u64(v31 + 0x10);
            uint64_t v143 = u64(v31 + 0x18);
            u64(v136) = u64(v31);
            u64(v136 + 8) = v141;
            u64(v136 + 0x10) = v142;
            u64(v136 + 0x18) = v143;
            v31 += 0x20;
            v136 += 0x20;
            if (v31 == frame.sp + 0x240) {
                if (announcer::uses_copy() == 0) {
                    v147 = 0x3D7220;
                } else {
                    v147 = 0x4A15A8;
                }
                uint64_t v149 = u64(v147 + 8);
                uint64_t v150 = u64(v147 + 0x10);
                u64(frame.sp + 0x120) = u64(v147);
                u64(frame.sp + 0x128) = v149;
                u64(frame.sp + 0x130) = v150;
                v17 = 0x38;
                if (announcer::spoke() != 0) break;
                u64(frame.sp + 0x160) = u64(frame.sp + 0x120);
                u64(frame.sp + 0x168) = u64(frame.sp + 0x128);
                u64(frame.sp + 0x170) = u64(frame.sp + 0x130);
                announcer::spoke() = call(f_0023ECC0, 0x24573C, frame.sp, 9, frame.sp + 0x160);
                announcer::event() = 0;
                announcer::walks_on() = 0;
                v17 = 0x38;
                break;
            }
        }
    } else {
        v17 = 0x44;
    }
    announcer::node() = v17;
    return ret(v17);
}
DECOMP_PORT(00245468, 0)

// AnnounceNode74Say
static void decomp_00245778(void) {
    Frame frame(0x230);
    int32_t v18;
    int32_t v151;
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        int32_t driver = call(f_001BBEE8, 0x2457D8, announcer::event_car());
        int32_t v29 = call_at(i32(i32(driver) + 0x1C), 0x2457EC, driver);
        int32_t v35 = frame.sp + 0xE0;
        int32_t v38 = i32(v29 + 0x248);
        int32_t v42 = u8(announcer::car_places() + announcer_facts::car());
        call(f_003A5FD0, 0x24581C, v35, 0, 0x20);
        i32(frame.sp + 0xE0) = call(f_00267A50, 0x245824, v38);
        i32(frame.sp + 0xE4) = 0x1274;
        int32_t v52 = call(f_002679E0, 0x245838, v42);
        i32(frame.sp + 0xF0) = 0x1452;
        i32(frame.sp + 0xE8) = v52;
        i32(frame.sp + 0xEC) = 0x1275;
        call(f_003A5FD0, 0x245858, frame.sp + 0x100, 0, 0x20);
        i32(frame.sp + 0x100) = 0x1276;
        i32(frame.sp + 0x104) = call(f_00267A40, 0x245868, v38);
        i32(frame.sp + 0x108) = 0x1277;
        int32_t v69 = call(f_002679E0, 0x24587C, v42);
        i32(frame.sp + 0x114) = 0x1452;
        i32(frame.sp + 0x10C) = v69;
        i32(frame.sp + 0x110) = 0x1278;
        call(f_003A5FD0, 0x24589C, frame.sp + 0x120, 0, 0x20);
        i32(frame.sp + 0x120) = 0x1279;
        int32_t v81 = call(f_00267A40, 0x2458AC, v38);
        i32(frame.sp + 0x12C) = 0x1452;
        i32(frame.sp + 0x124) = v81;
        i32(frame.sp + 0x128) = 0x127A;
        call(f_003A5FD0, 0x2458CC, frame.sp + 0x140, 0, 0x20);
        i32(frame.sp + 0x140) = call(f_00267A50, 0x2458D4, v38);
        i32(frame.sp + 0x144) = 0x127B;
        int32_t v97 = call(f_002679E0, 0x2458E8, v42);
        i32(frame.sp + 0x150) = 0x1452;
        i32(frame.sp + 0x148) = v97;
        i32(frame.sp + 0x14C) = 0x127C;
        call(f_003A5FD0, 0x245908, frame.sp + 0x160, 0, 0x20);
        i32(frame.sp + 0x160) = call(f_00267A50, 0x245910, v38);
        i32(frame.sp + 0x164) = 0x127D;
        int32_t v113 = call(f_002679E0, 0x245924, v42);
        i32(frame.sp + 0x170) = 0x1452;
        i32(frame.sp + 0x168) = v113;
        i32(frame.sp + 0x16C) = 0x127E;
        call(f_003A5FD0, 0x245944, frame.sp + 0x180, 0, 0x20);
        int32_t v124 = call(f_00267A50, 0x24594C, v38);
        i32(frame.sp + 0x188) = 0x1452;
        i32(frame.sp + 0x180) = v124;
        i32(frame.sp + 0x184) = 0x1272;
        call(f_003A5FD0, 0x24596C, frame.sp + 0x1A0, 0, 0x20);
        i32(frame.sp + 0x1A0) = call(f_00267A50, 0x245974, v38);
        i32(frame.sp + 0x1A4) = 0x1273;
        int32_t v140 = frame.sp;
        i32(frame.sp + 0x1A8) = 0x1452;
        for (;;) {
            uint64_t v145 = u64(v35 + 8);
            uint64_t v146 = u64(v35 + 0x10);
            uint64_t v147 = u64(v35 + 0x18);
            u64(v140) = u64(v35);
            u64(v140 + 8) = v145;
            u64(v140 + 0x10) = v146;
            u64(v140 + 0x18) = v147;
            v35 += 0x20;
            v140 += 0x20;
            if (v35 == frame.sp + 0x1C0) {
                if (announcer::uses_copy() == 0) {
                    v151 = 0x3D7220;
                } else {
                    v151 = 0x4A15A8;
                }
                uint64_t v153 = u64(v151 + 8);
                uint64_t v154 = u64(v151 + 0x10);
                u64(frame.sp + 0xE0) = u64(v151);
                u64(frame.sp + 0xE8) = v153;
                u64(frame.sp + 0xF0) = v154;
                v18 = 0x38;
                if (announcer::spoke() != 0) break;
                u64(frame.sp + 0x120) = u64(frame.sp + 0xE0);
                u64(frame.sp + 0x128) = u64(frame.sp + 0xE8);
                u64(frame.sp + 0x130) = u64(frame.sp + 0xF0);
                announcer::spoke() = call(f_0023ECC0, 0x245A60, frame.sp, 7, frame.sp + 0x120);
                announcer::event() = 0;
                announcer::walks_on() = 0;
                v18 = 0x38;
                break;
            }
        }
    } else {
        v18 = 0x45;
    }
    announcer::node() = v18;
    return ret(v18);
}
DECOMP_PORT(00245778, 0)

// AnnounceNode75Say
static void decomp_00245A98(void) {
    Frame frame(0x2E0);
    int32_t v17;
    int32_t v150;
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        int32_t driver = call(f_001BBEE8, 0x245AF4, announcer::event_car());
        int32_t v28 = call_at(i32(i32(driver) + 0x1C), 0x245B08, driver);
        int32_t v31 = frame.sp + 0x140;
        int32_t v32 = i32(v28 + 0x248);
        call(f_003A5FD0, 0x245B20, v31, 0, 0x20);
        int32_t v40 = call(f_00267A50, 0x245B28, v32);
        i32(frame.sp + 0x148) = 0x1452;
        i32(frame.sp + 0x140) = v40;
        i32(frame.sp + 0x144) = 0x1298;
        call(f_003A5FD0, 0x245B48, frame.sp + 0x160, 0, 0x20);
        int32_t v51 = call(f_00267A50, 0x245B50, v32);
        i32(frame.sp + 0x168) = 0x1452;
        i32(frame.sp + 0x160) = v51;
        i32(frame.sp + 0x164) = 0x1299;
        call(f_003A5FD0, 0x245B70, frame.sp + 0x180, 0, 0x20);
        i32(frame.sp + 0x180) = 0x129A;
        int32_t v63 = call(f_00267A40, 0x245B80, v32);
        i32(frame.sp + 0x18C) = 0x1452;
        i32(frame.sp + 0x184) = v63;
        i32(frame.sp + 0x188) = 0x129B;
        call(f_003A5FD0, 0x245BA0, frame.sp + 0x1A0, 0, 0x20);
        i32(frame.sp + 0x1A0) = 0x129C;
        int32_t v75 = call(f_00267A40, 0x245BB0, v32);
        i32(frame.sp + 0x1AC) = 0x1452;
        i32(frame.sp + 0x1A4) = v75;
        i32(frame.sp + 0x1A8) = 0x129D;
        call(f_003A5FD0, 0x245BD0, frame.sp + 0x1C0, 0, 0x20);
        i32(frame.sp + 0x1C0) = 0x129E;
        int32_t v87 = call(f_00267A40, 0x245BE0, v32);
        i32(frame.sp + 0x1CC) = 0x1452;
        i32(frame.sp + 0x1C4) = v87;
        i32(frame.sp + 0x1C8) = 0x129F;
        call(f_003A5FD0, 0x245C00, frame.sp + 0x1E0, 0, 0x20);
        int32_t v98 = call(f_00267A50, 0x245C08, v32);
        i32(frame.sp + 0x1E8) = 0x1452;
        i32(frame.sp + 0x1E0) = v98;
        i32(frame.sp + 0x1E4) = 0x1293;
        call(f_003A5FD0, 0x245C28, frame.sp + 0x200, 0, 0x20);
        i32(frame.sp + 0x200) = 0x1294;
        int32_t v110 = call(f_00267A40, 0x245C38, v32);
        i32(frame.sp + 0x208) = 0x1452;
        i32(frame.sp + 0x204) = v110;
        call(f_003A5FD0, 0x245C50, frame.sp + 0x220, 0, 0x20);
        i32(frame.sp + 0x220) = 0x1295;
        int32_t v122 = call(f_00267A40, 0x245C64, v32);
        i32(frame.sp + 0x228) = 0x1452;
        i32(frame.sp + 0x224) = v122;
        call(f_003A5FD0, 0x245C7C, frame.sp + 0x240, 0, 0x20);
        i32(frame.sp + 0x244) = 0x1452;
        i32(frame.sp + 0x240) = 0x1296;
        call(f_003A5FD0, 0x245C98, frame.sp + 0x260, 0, 0x20);
        i32(frame.sp + 0x264) = 0x1452;
        i32(frame.sp + 0x260) = 0x1297;
        int32_t v139 = frame.sp;
        for (;;) {
            uint64_t v144 = u64(v31 + 8);
            uint64_t v145 = u64(v31 + 0x10);
            uint64_t v146 = u64(v31 + 0x18);
            u64(v139) = u64(v31);
            u64(v139 + 8) = v144;
            u64(v139 + 0x10) = v145;
            u64(v139 + 0x18) = v146;
            v31 += 0x20;
            v139 += 0x20;
            if (v31 == frame.sp + 0x280) {
                if (announcer::uses_copy() == 0) {
                    v150 = 0x3D7220;
                } else {
                    v150 = 0x4A15A8;
                }
                uint64_t v152 = u64(v150 + 8);
                uint64_t v153 = u64(v150 + 0x10);
                u64(frame.sp + 0x140) = u64(v150);
                u64(frame.sp + 0x148) = v152;
                u64(frame.sp + 0x150) = v153;
                v17 = 0x38;
                if (announcer::spoke() != 0) break;
                u64(frame.sp + 0x180) = u64(frame.sp + 0x140);
                u64(frame.sp + 0x188) = u64(frame.sp + 0x148);
                u64(frame.sp + 0x190) = u64(frame.sp + 0x150);
                announcer::spoke() = call(f_0023ECC0, 0x245D7C, frame.sp, 0xA, frame.sp + 0x180);
                announcer::event() = 0;
                announcer::walks_on() = 0;
                v17 = 0x38;
                break;
            }
        }
    } else {
        v17 = 0x46;
    }
    announcer::node() = v17;
    return ret(v17);
}
DECOMP_PORT(00245A98, 0)

// AnnounceNode76Say
static void decomp_00245DB8(void) {
    Frame frame(0x1E0);
    int32_t v17;
    int32_t v113;
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        int32_t driver = call(f_001BBEE8, 0x245E14, announcer::event_car());
        int32_t v28 = call_at(i32(i32(driver) + 0x1C), 0x245E28, driver);
        int32_t v31 = frame.sp + 0xC0;
        int32_t v32 = i32(v28 + 0x248);
        call(f_003A5FD0, 0x245E40, v31, 0, 0x20);
        int32_t v40 = call(f_00267A50, 0x245E48, v32);
        i32(frame.sp + 0xC8) = 0x1452;
        i32(frame.sp + 0xC0) = v40;
        i32(frame.sp + 0xC4) = 0x12A4;
        call(f_003A5FD0, 0x245E68, frame.sp + 0xE0, 0, 0x20);
        int32_t v51 = call(f_00267A50, 0x245E70, v32);
        i32(frame.sp + 0xE8) = 0x1452;
        i32(frame.sp + 0xE0) = v51;
        i32(frame.sp + 0xE4) = 0x12A5;
        call(f_003A5FD0, 0x245E90, frame.sp + 0x100, 0, 0x20);
        i32(frame.sp + 0x100) = 0x12A6;
        int32_t v63 = call(f_00267A50, 0x245EA0, v32);
        i32(frame.sp + 0x10C) = 0x1452;
        i32(frame.sp + 0x104) = v63;
        i32(frame.sp + 0x108) = 0x12A7;
        call(f_003A5FD0, 0x245EC0, frame.sp + 0x120, 0, 0x20);
        i32(frame.sp + 0x120) = 0x12A8;
        int32_t v75 = call(f_00267A40, 0x245ED0, v32);
        i32(frame.sp + 0x12C) = 0x1452;
        i32(frame.sp + 0x124) = v75;
        i32(frame.sp + 0x128) = 0x12A9;
        call(f_003A5FD0, 0x245EF0, frame.sp + 0x140, 0, 0x20);
        int32_t v86 = call(f_00267A50, 0x245EF8, v32);
        i32(frame.sp + 0x148) = 0x1452;
        i32(frame.sp + 0x140) = v86;
        i32(frame.sp + 0x144) = 0x12AA;
        call(f_003A5FD0, 0x245F18, frame.sp + 0x160, 0, 0x20);
        i32(frame.sp + 0x160) = call(f_00267A50, 0x245F20, v32);
        i32(frame.sp + 0x164) = 0x12A3;
        int32_t v102 = frame.sp;
        i32(frame.sp + 0x168) = 0x1452;
        for (;;) {
            uint64_t v107 = u64(v31 + 8);
            uint64_t v108 = u64(v31 + 0x10);
            uint64_t v109 = u64(v31 + 0x18);
            u64(v102) = u64(v31);
            u64(v102 + 8) = v107;
            u64(v102 + 0x10) = v108;
            u64(v102 + 0x18) = v109;
            v31 += 0x20;
            v102 += 0x20;
            if (v31 == frame.sp + 0x180) {
                if (announcer::uses_copy() == 0) {
                    v113 = 0x3D7220;
                } else {
                    v113 = 0x4A15A8;
                }
                uint64_t v115 = u64(v113 + 8);
                uint64_t v116 = u64(v113 + 0x10);
                u64(frame.sp + 0xC0) = u64(v113);
                u64(frame.sp + 0xC8) = v115;
                u64(frame.sp + 0xD0) = v116;
                v17 = 0x38;
                if (announcer::spoke() != 0) break;
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                announcer::spoke() = call(f_0023ECC0, 0x24600C, frame.sp, 6, frame.sp + 0x100);
                announcer::event() = 0;
                announcer::walks_on() = 0;
                v17 = 0x38;
                break;
            }
        }
    } else {
        v17 = 0x4F;
    }
    announcer::node() = v17;
    return ret(v17);
}
DECOMP_PORT(00245DB8, 0)

// AnnounceNode77Say
static void decomp_00246048(void) {
    Frame frame(0x120);
    int32_t v78;
    int32_t v17;
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        int32_t driver = call(f_001BBEE8, 0x2460A4, announcer::event_car());
        int32_t v28 = call_at(i32(i32(driver) + 0x1C), 0x2460B8, driver);
        int32_t v31 = frame.sp + 0x60;
        int32_t v32 = i32(v28 + 0x248);
        call(f_003A5FD0, 0x2460D0, v31, 0, 0x20);
        int32_t v40 = call(f_00267A50, 0x2460D8, v32);
        i32(frame.sp + 0x68) = 0x1452;
        i32(frame.sp + 0x60) = v40;
        i32(frame.sp + 0x64) = 0x12B0;
        call(f_003A5FD0, 0x2460F8, frame.sp + 0x80, 0, 0x20);
        int32_t v51 = call(f_00267A50, 0x246100, v32);
        i32(frame.sp + 0x88) = 0x1452;
        i32(frame.sp + 0x80) = v51;
        i32(frame.sp + 0x84) = 0x12B1;
        call(f_003A5FD0, 0x246120, frame.sp + 0xA0, 0, 0x20);
        i32(frame.sp + 0xA0) = call(f_00267A50, 0x246128, v32);
        i32(frame.sp + 0xA4) = 0x12AF;
        int32_t v67 = frame.sp;
        i32(frame.sp + 0xA8) = 0x1452;
        for (;;) {
            uint64_t v72 = u64(v31 + 8);
            uint64_t v73 = u64(v31 + 0x10);
            uint64_t v74 = u64(v31 + 0x18);
            u64(v67) = u64(v31);
            u64(v67 + 8) = v72;
            u64(v67 + 0x10) = v73;
            u64(v67 + 0x18) = v74;
            v31 += 0x20;
            v67 += 0x20;
            if (v31 == frame.sp + 0xC0) {
                if (announcer::uses_copy() == 0) {
                    v78 = 0x3D7220;
                } else {
                    v78 = 0x4A15A8;
                }
                uint64_t v80 = u64(v78 + 8);
                uint64_t v81 = u64(v78 + 0x10);
                u64(frame.sp + 0x60) = u64(v78);
                u64(frame.sp + 0x68) = v80;
                u64(frame.sp + 0x70) = v81;
                v17 = 0x38;
                if (announcer::spoke() != 0) break;
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x246214, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
                v17 = 0x38;
                break;
            }
        }
    } else {
        v17 = 0x4F;
    }
    announcer::node() = v17;
    return ret(v17);
}
DECOMP_PORT(00246048, 0)

// AnnounceNode78Say
static void decomp_00246250(void) {
    Frame frame(0x2E0);
    int32_t v17;
    int32_t v152;
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        int32_t driver = call(f_001BBEE8, 0x2462AC, announcer::event_car());
        int32_t v28 = call_at(i32(i32(driver) + 0x1C), 0x2462C0, driver);
        int32_t v31 = frame.sp + 0x140;
        int32_t v32 = i32(v28 + 0x248);
        call(f_003A5FD0, 0x2462D8, v31, 0, 0x20);
        i32(frame.sp + 0x140) = 0x12B9;
        i32(frame.sp + 0x144) = call(f_00267A50, 0x2462E8, v32);
        i32(frame.sp + 0x148) = 0x12BA;
        int32_t v46 = call(f_00267A50, 0x2462FC, v32);
        i32(frame.sp + 0x154) = 0x1452;
        i32(frame.sp + 0x14C) = v46;
        i32(frame.sp + 0x150) = 0x12BB;
        call(f_003A5FD0, 0x24631C, frame.sp + 0x160, 0, 0x20);
        i32(frame.sp + 0x160) = 0x12BC;
        int32_t v58 = call(f_00267A50, 0x24632C, v32);
        i32(frame.sp + 0x16C) = 0x1452;
        i32(frame.sp + 0x164) = v58;
        i32(frame.sp + 0x168) = 0x12BD;
        call(f_003A5FD0, 0x24634C, frame.sp + 0x180, 0, 0x20);
        int32_t v69 = call(f_00267A50, 0x246354, v32);
        i32(frame.sp + 0x188) = 0x1452;
        i32(frame.sp + 0x180) = v69;
        i32(frame.sp + 0x184) = 0x12BE;
        call(f_003A5FD0, 0x246374, frame.sp + 0x1A0, 0, 0x20);
        i32(frame.sp + 0x1A4) = 0x1452;
        i32(frame.sp + 0x1A0) = 0x12BF;
        call(f_003A5FD0, 0x246390, frame.sp + 0x1C0, 0, 0x20);
        i32(frame.sp + 0x1C0) = 0x12C0;
        int32_t v88 = call(f_00267A40, 0x2463A0, v32);
        i32(frame.sp + 0x1CC) = 0x1452;
        i32(frame.sp + 0x1C4) = v88;
        i32(frame.sp + 0x1C8) = 0x12C1;
        call(f_003A5FD0, 0x2463C0, frame.sp + 0x1E0, 0, 0x20);
        i32(frame.sp + 0x1E0) = 0x12B3;
        int32_t v100 = call(f_00267A50, 0x2463D0, v32);
        i32(frame.sp + 0x1EC) = 0x1452;
        i32(frame.sp + 0x1E4) = v100;
        i32(frame.sp + 0x1E8) = 0x12B4;
        call(f_003A5FD0, 0x2463F0, frame.sp + 0x200, 0, 0x20);
        int32_t v111 = call(f_00267A50, 0x2463F8, v32);
        i32(frame.sp + 0x208) = 0x1452;
        i32(frame.sp + 0x200) = v111;
        i32(frame.sp + 0x204) = 0x12B5;
        call(f_003A5FD0, 0x246418, frame.sp + 0x220, 0, 0x20);
        int32_t v122 = call(f_00267A50, 0x246420, v32);
        i32(frame.sp + 0x228) = 0x1452;
        i32(frame.sp + 0x220) = v122;
        i32(frame.sp + 0x224) = 0x12B6;
        call(f_003A5FD0, 0x246444, frame.sp + 0x240, 0, 0x20);
        i32(frame.sp + 0x244) = 0x1452;
        i32(frame.sp + 0x240) = 0x12B7;
        call(f_003A5FD0, 0x246460, frame.sp + 0x260, 0, 0x20);
        i32(frame.sp + 0x264) = 0x1452;
        i32(frame.sp + 0x260) = 0x12B8;
        int32_t v141 = frame.sp;
        for (;;) {
            uint64_t v146 = u64(v31 + 8);
            uint64_t v147 = u64(v31 + 0x10);
            uint64_t v148 = u64(v31 + 0x18);
            u64(v141) = u64(v31);
            u64(v141 + 8) = v146;
            u64(v141 + 0x10) = v147;
            u64(v141 + 0x18) = v148;
            v31 += 0x20;
            v141 += 0x20;
            if (v31 == frame.sp + 0x280) {
                if (announcer::uses_copy() == 0) {
                    v152 = 0x3D7220;
                } else {
                    v152 = 0x4A15A8;
                }
                uint64_t v154 = u64(v152 + 8);
                uint64_t v155 = u64(v152 + 0x10);
                u64(frame.sp + 0x140) = u64(v152);
                u64(frame.sp + 0x148) = v154;
                u64(frame.sp + 0x150) = v155;
                v17 = 0x38;
                if (announcer::spoke() != 0) break;
                u64(frame.sp + 0x180) = u64(frame.sp + 0x140);
                u64(frame.sp + 0x188) = u64(frame.sp + 0x148);
                u64(frame.sp + 0x190) = u64(frame.sp + 0x150);
                announcer::spoke() = call(f_0023ECC0, 0x246544, frame.sp, 0xA, frame.sp + 0x180);
                announcer::event() = 0;
                announcer::walks_on() = 0;
                v17 = 0x38;
                break;
            }
        }
    } else {
        v17 = 0x4F;
    }
    announcer::node() = v17;
    return ret(v17);
}
DECOMP_PORT(00246250, 0)

// AnnounceNode79Say
static void decomp_00246580(void) {
    Frame frame(0x630);
    int32_t v305;
    int32_t driver = call(f_001BBEE8, 0x2465B4, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x2465C8, driver);
    int32_t v24 = i32(v20 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x2465D4, announcer::event_other_car());
    int32_t v32 = call_at(i32(i32(driver2) + 0x1C), 0x2465E8, driver2);
    int32_t v38 = frame.sp + 0x2E0;
    int32_t v41 = i32(v32 + 0x248);
    int32_t v45 = u8(announcer::car_places() + announcer_facts::car());
    call(f_003A5FD0, 0x246618, v38, 0, 0x20);
    i32(frame.sp + 0x2E0) = call(f_00267A30, 0x246620, v24);
    i32(frame.sp + 0x2E4) = 0x12D9;
    int32_t v56 = call(f_00267A20, 0x246638, v41);
    i32(frame.sp + 0x2EC) = 0x1452;
    i32(frame.sp + 0x2E8) = v56;
    call(f_003A5FD0, 0x246650, frame.sp + 0x300, 0, 0x20);
    i32(frame.sp + 0x300) = 0x12E4;
    int32_t v67 = call(f_00267A20, 0x246660, v24);
    i32(frame.sp + 0x308) = 0x1452;
    i32(frame.sp + 0x304) = v67;
    call(f_003A5FD0, 0x246678, frame.sp + 0x320, 0, 0x20);
    i32(frame.sp + 0x320) = 0x12E6;
    int32_t v78 = call(f_00267A20, 0x246688, v24);
    i32(frame.sp + 0x328) = 0x1452;
    i32(frame.sp + 0x324) = v78;
    call(f_003A5FD0, 0x2466A0, frame.sp + 0x340, 0, 0x20);
    i32(frame.sp + 0x340) = 0x12E7;
    int32_t v89 = call(f_00267A50, 0x2466B0, v24);
    i32(frame.sp + 0x34C) = 0x1452;
    i32(frame.sp + 0x344) = v89;
    i32(frame.sp + 0x348) = 0x12E8;
    call(f_003A5FD0, 0x2466D0, frame.sp + 0x360, 0, 0x20);
    i32(frame.sp + 0x360) = 0x12E9;
    int32_t v101 = call(f_00267A50, 0x2466E0, v24);
    i32(frame.sp + 0x36C) = 0x1452;
    i32(frame.sp + 0x364) = v101;
    i32(frame.sp + 0x368) = 0x12EA;
    call(f_003A5FD0, 0x246700, frame.sp + 0x380, 0, 0x20);
    i32(frame.sp + 0x380) = 0x12EB;
    i32(frame.sp + 0x384) = call(f_00267A40, 0x246710, v24);
    i32(frame.sp + 0x388) = 0x12EC;
    int32_t v118 = call(f_002679E0, 0x246724, v45);
    i32(frame.sp + 0x390) = 0x1452;
    i32(frame.sp + 0x38C) = v118;
    call(f_003A5FD0, 0x24673C, frame.sp + 0x3A0, 0, 0x20);
    i32(frame.sp + 0x3A4) = 0x1452;
    i32(frame.sp + 0x3A0) = 0x12ED;
    call(f_003A5FD0, 0x246758, frame.sp + 0x3C0, 0, 0x20);
    i32(frame.sp + 0x3C0) = 0x12EE;
    int32_t v136 = call(f_00267A20, 0x246768, v24);
    i32(frame.sp + 0x3C8) = 0x1452;
    i32(frame.sp + 0x3C4) = v136;
    call(f_003A5FD0, 0x246780, frame.sp + 0x3E0, 0, 0x20);
    int32_t v146 = call(f_00267A30, 0x246788, v24);
    i32(frame.sp + 0x3E8) = 0x1452;
    i32(frame.sp + 0x3E0) = v146;
    i32(frame.sp + 0x3E4) = 0x12EF;
    call(f_003A5FD0, 0x2467A8, frame.sp + 0x400, 0, 0x20);
    int32_t v157 = call(f_00267A50, 0x2467B0, v24);
    i32(frame.sp + 0x408) = 0x1452;
    i32(frame.sp + 0x400) = v157;
    i32(frame.sp + 0x404) = 0x12CF;
    call(f_003A5FD0, 0x2467D0, frame.sp + 0x420, 0, 0x20);
    i32(frame.sp + 0x420) = 0x12D0;
    int32_t v169 = call(f_00267A20, 0x2467E0, v24);
    i32(frame.sp + 0x42C) = 0x1452;
    i32(frame.sp + 0x424) = v169;
    i32(frame.sp + 0x428) = 0x12D1;
    call(f_003A5FD0, 0x246800, frame.sp + 0x440, 0, 0x20);
    int32_t v180 = call(f_00267A50, 0x246808, v24);
    i32(frame.sp + 0x448) = 0x1452;
    i32(frame.sp + 0x440) = v180;
    i32(frame.sp + 0x444) = 0x12D2;
    call(f_003A5FD0, 0x246828, frame.sp + 0x460, 0, 0x20);
    int32_t v191 = call(f_00267A50, 0x246830, v24);
    i32(frame.sp + 0x468) = 0x1452;
    i32(frame.sp + 0x460) = v191;
    i32(frame.sp + 0x464) = 0x12D3;
    call(f_003A5FD0, 0x246850, frame.sp + 0x480, 0, 0x20);
    int32_t v202 = call(f_00267A50, 0x246858, v24);
    i32(frame.sp + 0x488) = 0x1452;
    i32(frame.sp + 0x480) = v202;
    i32(frame.sp + 0x484) = 0x12D6;
    call(f_003A5FD0, 0x246878, frame.sp + 0x4A0, 0, 0x20);
    int32_t v213 = call(f_00267A50, 0x246880, v24);
    i32(frame.sp + 0x4A8) = 0x1452;
    i32(frame.sp + 0x4A0) = v213;
    i32(frame.sp + 0x4A4) = 0x12D7;
    call(f_003A5FD0, 0x2468A0, frame.sp + 0x4C0, 0, 0x20);
    int32_t v224 = call(f_00267A30, 0x2468A8, v24);
    i32(frame.sp + 0x4C8) = 0x1452;
    i32(frame.sp + 0x4C0) = v224;
    i32(frame.sp + 0x4C4) = 0x12DA;
    call(f_003A5FD0, 0x2468C8, frame.sp + 0x4E0, 0, 0x20);
    int32_t v235 = call(f_00267A30, 0x2468D0, v24);
    i32(frame.sp + 0x4E8) = 0x1452;
    i32(frame.sp + 0x4E0) = v235;
    i32(frame.sp + 0x4E4) = 0x12DB;
    call(f_003A5FD0, 0x2468F0, frame.sp + 0x500, 0, 0x20);
    i32(frame.sp + 0x500) = 0x12DC;
    int32_t v247 = call(f_002679E0, 0x246900, v45);
    i32(frame.sp + 0x508) = 0x1452;
    i32(frame.sp + 0x504) = v247;
    call(f_003A5FD0, 0x246918, frame.sp + 0x520, 0, 0x20);
    i32(frame.sp + 0x524) = 0x1452;
    i32(frame.sp + 0x520) = 0x12DD;
    call(f_003A5FD0, 0x246934, frame.sp + 0x540, 0, 0x20);
    i32(frame.sp + 0x544) = 0x1452;
    i32(frame.sp + 0x540) = 0x12DF;
    call(f_003A5FD0, 0x246950, frame.sp + 0x560, 0, 0x20);
    i32(frame.sp + 0x560) = 0x12E0;
    int32_t v272 = call(f_00267A20, 0x246960, v24);
    i32(frame.sp + 0x568) = 0x1452;
    i32(frame.sp + 0x564) = v272;
    call(f_003A5FD0, 0x246978, frame.sp + 0x580, 0, 0x20);
    i32(frame.sp + 0x584) = 0x1452;
    i32(frame.sp + 0x580) = 0x12E1;
    call(f_003A5FD0, 0x246994, frame.sp + 0x5A0, 0, 0x20);
    i32(frame.sp + 0x5A0) = call(f_00267A50, 0x24699C, v24);
    i32(frame.sp + 0x5A4) = 0x12E3;
    int32_t v294 = frame.sp;
    i32(frame.sp + 0x5A8) = 0x1452;
    for (;;) {
        uint64_t v299 = u64(v38 + 8);
        uint64_t v300 = u64(v38 + 0x10);
        uint64_t v301 = u64(v38 + 0x18);
        u64(v294) = u64(v38);
        u64(v294 + 8) = v299;
        u64(v294 + 0x10) = v300;
        u64(v294 + 0x18) = v301;
        v38 += 0x20;
        v294 += 0x20;
        if (v38 == frame.sp + 0x5C0) {
            if (announcer::uses_copy() == 0) {
                v305 = 0x3D7220;
            } else {
                v305 = 0x4A15A8;
            }
            uint64_t v307 = u64(v305 + 8);
            uint64_t v308 = u64(v305 + 0x10);
            u64(frame.sp + 0x2E0) = u64(v305);
            u64(frame.sp + 0x2E8) = v307;
            u64(frame.sp + 0x2F0) = v308;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x320) = u64(frame.sp + 0x2E0);
                u64(frame.sp + 0x328) = u64(frame.sp + 0x2E8);
                u64(frame.sp + 0x330) = u64(frame.sp + 0x2F0);
                announcer::spoke() = call(f_0023ECC0, 0x246A88, frame.sp, 0x17, frame.sp + 0x320);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x38;
            return ret(0x38);
        }
    }
}
DECOMP_PORT(00246580, 0)

// AnnounceNode80Check
static void decomp_00246AC0(void) {
    Frame frame(0x90);
    int32_t v67;
    int32_t i;
    int32_t v21;
    int32_t driver;
    int32_t v36;
    int32_t v39;
    int32_t v46;
    int32_t j;
    int32_t v49;
    int32_t v52;
    int32_t v59;
    i = 0;
    if (announcer::player_count() != 0) {
        for (;;) {
            v21 = u8(i + 0x4A0CE8);
            if (announcer::has_eve_drivers() == 0) {
                call(f_00120D10, 0x246B28, 0x496750);
                announcer::has_eve_drivers() = 1;
            }
            driver = call(f_001BBEE8, 0x246B38, v21);
            v36 = call_at(i32(i32(driver) + 0x1C), 0x246B4C, driver);
            v39 = i32(v36 + 0x248);
            if (announcer::has_eve_drivers() != 0) {
                v46 = announcer::eve_driver_count();
            } else {
                call(f_00120D10, 0x246B64, 0x496750);
                announcer::has_eve_drivers() = 1;
                v46 = announcer::eve_driver_count();
            }
            j = 0;
            if (v46 <= 0) {
                v52 = 0;
            } else {
                v49 = j * 0x10;
                for (;;) {
                    v52 = j;
                    if (i32(v49 + 0x496750) == v39) break;
                    ++j;
                    v49 = j * 0x10;
                    if (j >= v46) {
                        v52 = 0;
                        break;
                    }
                }
            }
            v59 = announcer::player_count();
            if (i32(v52 * 0x10 + 0x496754) == 1) {
                v67 = 0x57;
                goto L246BFC;
            }
            ++i;
            if (i >= v59) break;
        }
    }
    v67 = 0x51;
L246BFC:
    announcer::node() = v67;
    return ret(v67);
}
DECOMP_PORT(00246AC0, 0)

// AnnounceNode81Check
static void decomp_00246C30(void) {
    Frame frame(0x50);
    int32_t v40;
    int32_t v47;
    int32_t v5 = announcer_facts::car();
    int32_t v14 = u8(announcer::car_places() + v5);
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x246C78, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver = call(f_001BBEE8, 0x246C94, v5);
    int32_t v30 = call_at(i32(i32(driver) + 0x1C), 0x246CA8, driver);
    int32_t v33 = i32(v30 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v40 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x246CC0, 0x496750);
        announcer::has_eve_drivers() = 1;
        v40 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v40 <= 0) {
        v47 = 0;
    } else {
        int32_t v44 = i * 0x10;
        for (;;) {
            v47 = i;
            if (i32(v44 + 0x496750) == v33) break;
            ++i;
            v44 = i * 0x10;
            if (i >= v40) {
                v47 = 0;
                break;
            }
        }
    }
    int32_t v54 = 0x58;
    if (v14 >= i32(v47 * 0x10 + 0x496754)) v54 = 0x59;
    announcer::node() = v54;
    return ret(v54);
}
DECOMP_PORT(00246C30, 0)

// AnnounceNode84Say
static void decomp_00246D50(void) {
    Frame frame(0x1A0);
    int32_t v108;
    int32_t driver = call(f_001BBEE8, 0x246D80, announcer::event_car());
    int32_t v19 = call_at(i32(i32(driver) + 0x1C), 0x246D94, driver);
    int32_t v25 = frame.sp + 0xA0;
    int32_t v28 = i32(v19 + 0x248);
    int32_t v32 = u8(announcer::car_places() + announcer_facts::car());
    call(f_003A5FD0, 0x246DC4, v25, 0, 0x20);
    i32(frame.sp + 0xA0) = call(f_00267A50, 0x246DCC, v28);
    i32(frame.sp + 0xA4) = 0x12F3;
    int32_t v42 = call(f_002679E0, 0x246DE0, v32);
    i32(frame.sp + 0xB0) = 0x1452;
    i32(frame.sp + 0xA8) = v42;
    i32(frame.sp + 0xAC) = 0x12F4;
    call(f_003A5FD0, 0x246E00, frame.sp + 0xC0, 0, 0x20);
    i32(frame.sp + 0xC0) = 0x12F5;
    int32_t v54 = call(f_00267A40, 0x246E10, v28);
    i32(frame.sp + 0xCC) = 0x1452;
    i32(frame.sp + 0xC4) = v54;
    i32(frame.sp + 0xC8) = 0x12F6;
    call(f_003A5FD0, 0x246E30, frame.sp + 0xE0, 0, 0x20);
    int32_t v65 = call(f_00267A50, 0x246E38, v28);
    i32(frame.sp + 0xE8) = 0x1452;
    i32(frame.sp + 0xE0) = v65;
    i32(frame.sp + 0xE4) = 0x12F8;
    call(f_003A5FD0, 0x246E58, frame.sp + 0x100, 0, 0x20);
    int32_t v76 = call(f_00267A50, 0x246E60, v28);
    i32(frame.sp + 0x108) = 0x1452;
    i32(frame.sp + 0x100) = v76;
    i32(frame.sp + 0x104) = 0x12F9;
    call(f_003A5FD0, 0x246E80, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x120) = call(f_00267A30, 0x246E88, v28);
    i32(frame.sp + 0x124) = 0x12F2;
    i32(frame.sp + 0x128) = call(f_002679E0, 0x246EA4, v32);
    i32(frame.sp + 0x12C) = 0x1452;
    int32_t v98 = frame.sp;
    for (;;) {
        uint64_t v102 = u64(v25 + 8);
        uint64_t v103 = u64(v25 + 0x10);
        uint64_t v104 = u64(v25 + 0x18);
        u64(v98) = u64(v25);
        u64(v98 + 8) = v102;
        u64(v98 + 0x10) = v103;
        u64(v98 + 0x18) = v104;
        v25 += 0x20;
        v98 += 0x20;
        if (v25 == frame.sp + 0x140) {
            if (announcer::uses_copy() == 0) {
                v108 = 0x3D7220;
            } else {
                v108 = 0x4A15A8;
            }
            uint64_t v110 = u64(v108 + 8);
            uint64_t v111 = u64(v108 + 0x10);
            u64(frame.sp + 0xA0) = u64(v108);
            u64(frame.sp + 0xA8) = v110;
            u64(frame.sp + 0xB0) = v111;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x246F84, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x38;
            return ret(0x38);
        }
    }
}
DECOMP_PORT(00246D50, 0)

// AnnounceNode85Say
static void decomp_00246FC0(void) {
    Frame frame(0x120);
    int32_t v81;
    int32_t driver = call(f_001BBEE8, 0x246FF0, announcer::event_car());
    int32_t v19 = call_at(i32(i32(driver) + 0x1C), 0x247004, driver);
    int32_t v25 = frame.sp + 0x60;
    int32_t v28 = i32(v19 + 0x248);
    int32_t v32 = u8(announcer::car_places() + announcer_facts::car());
    call(f_003A5FD0, 0x247034, v25, 0, 0x20);
    i32(frame.sp + 0x60) = call(f_00267A50, 0x24703C, v28);
    i32(frame.sp + 0x64) = 0x12FA;
    int32_t v43 = call(f_002679E0, 0x247054, v32);
    i32(frame.sp + 0x70) = 0x1452;
    i32(frame.sp + 0x68) = v43;
    i32(frame.sp + 0x6C) = 0x12FB;
    call(f_003A5FD0, 0x247074, frame.sp + 0x80, 0, 0x20);
    int32_t v54 = call(f_00267A50, 0x24707C, v28);
    i32(frame.sp + 0x88) = 0x1452;
    i32(frame.sp + 0x80) = v54;
    i32(frame.sp + 0x84) = 0x12FD;
    call(f_003A5FD0, 0x24709C, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA0) = call(f_00267A50, 0x2470A4, v28);
    i32(frame.sp + 0xA4) = 0x12FE;
    int32_t v70 = frame.sp;
    i32(frame.sp + 0xA8) = 0x1452;
    for (;;) {
        uint64_t v75 = u64(v25 + 8);
        uint64_t v76 = u64(v25 + 0x10);
        uint64_t v77 = u64(v25 + 0x18);
        u64(v70) = u64(v25);
        u64(v70 + 8) = v75;
        u64(v70 + 0x10) = v76;
        u64(v70 + 0x18) = v77;
        v25 += 0x20;
        v70 += 0x20;
        if (v25 == frame.sp + 0xC0) {
            if (announcer::uses_copy() == 0) {
                v81 = 0x3D7220;
            } else {
                v81 = 0x4A15A8;
            }
            uint64_t v83 = u64(v81 + 8);
            uint64_t v84 = u64(v81 + 0x10);
            u64(frame.sp + 0x60) = u64(v81);
            u64(frame.sp + 0x68) = v83;
            u64(frame.sp + 0x70) = v84;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x247190, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x38;
            return ret(0x38);
        }
    }
}
DECOMP_PORT(00246FC0, 0)

// AnnounceNode86Say
static void decomp_002471C8(void) {
    Frame frame(0x260);
    int32_t v137;
    int32_t driver = call(f_001BBEE8, 0x2471F8, announcer::event_car());
    int32_t v19 = call_at(i32(i32(driver) + 0x1C), 0x24720C, driver);
    int32_t v25 = frame.sp + 0x100;
    int32_t v28 = i32(v19 + 0x248);
    int32_t v32 = u8(announcer::car_places() + announcer_facts::car());
    call(f_003A5FD0, 0x24723C, v25, 0, 0x20);
    i32(frame.sp + 0x100) = call(f_00267A50, 0x247244, v28);
    i32(frame.sp + 0x104) = 0x12FF;
    int32_t v42 = call(f_002679E0, 0x247258, v32);
    i32(frame.sp + 0x110) = 0x1452;
    i32(frame.sp + 0x108) = v42;
    i32(frame.sp + 0x10C) = 0x1300;
    call(f_003A5FD0, 0x247278, frame.sp + 0x120, 0, 0x20);
    int32_t v53 = call(f_00267A50, 0x247280, v28);
    i32(frame.sp + 0x128) = 0x1452;
    i32(frame.sp + 0x120) = v53;
    i32(frame.sp + 0x124) = 0x1301;
    call(f_003A5FD0, 0x2472A0, frame.sp + 0x140, 0, 0x20);
    int32_t v64 = call(f_00267A50, 0x2472A8, v28);
    i32(frame.sp + 0x148) = 0x1452;
    i32(frame.sp + 0x140) = v64;
    i32(frame.sp + 0x144) = 0x1302;
    call(f_003A5FD0, 0x2472C8, frame.sp + 0x160, 0, 0x20);
    int32_t v75 = call(f_00267A50, 0x2472D0, v28);
    i32(frame.sp + 0x168) = 0x1452;
    i32(frame.sp + 0x160) = v75;
    i32(frame.sp + 0x164) = 0x1303;
    call(f_003A5FD0, 0x2472F0, frame.sp + 0x180, 0, 0x20);
    i32(frame.sp + 0x180) = 0x1304;
    i32(frame.sp + 0x184) = call(f_00267A50, 0x247300, v28);
    i32(frame.sp + 0x188) = 0x1305;
    int32_t v93 = call(f_002679E0, 0x247318, v32);
    i32(frame.sp + 0x190) = 0x1452;
    i32(frame.sp + 0x18C) = v93;
    call(f_003A5FD0, 0x247330, frame.sp + 0x1A0, 0, 0x20);
    int32_t v103 = call(f_00267A50, 0x247338, v28);
    i32(frame.sp + 0x1A8) = 0x1452;
    i32(frame.sp + 0x1A0) = v103;
    i32(frame.sp + 0x1A4) = 0x1307;
    call(f_003A5FD0, 0x247358, frame.sp + 0x1C0, 0, 0x20);
    i32(frame.sp + 0x1C4) = 0x1452;
    i32(frame.sp + 0x1C0) = 0x1308;
    call(f_003A5FD0, 0x247374, frame.sp + 0x1E0, 0, 0x20);
    i32(frame.sp + 0x1E0) = call(f_00267A50, 0x24737C, v28);
    i32(frame.sp + 0x1E4) = 0x1309;
    int32_t v126 = frame.sp;
    i32(frame.sp + 0x1E8) = 0x1452;
    for (;;) {
        uint64_t v131 = u64(v25 + 8);
        uint64_t v132 = u64(v25 + 0x10);
        uint64_t v133 = u64(v25 + 0x18);
        u64(v126) = u64(v25);
        u64(v126 + 8) = v131;
        u64(v126 + 0x10) = v132;
        u64(v126 + 0x18) = v133;
        v25 += 0x20;
        v126 += 0x20;
        if (v25 == frame.sp + 0x200) {
            if (announcer::uses_copy() == 0) {
                v137 = 0x3D7220;
            } else {
                v137 = 0x4A15A8;
            }
            uint64_t v139 = u64(v137 + 8);
            uint64_t v140 = u64(v137 + 0x10);
            u64(frame.sp + 0x100) = u64(v137);
            u64(frame.sp + 0x108) = v139;
            u64(frame.sp + 0x110) = v140;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x140) = u64(frame.sp + 0x100);
                u64(frame.sp + 0x148) = u64(frame.sp + 0x108);
                u64(frame.sp + 0x150) = u64(frame.sp + 0x110);
                announcer::spoke() = call(f_0023ECC0, 0x247468, frame.sp, 8, frame.sp + 0x140);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x38;
            return ret(0x38);
        }
    }
}
DECOMP_PORT(002471C8, 0)

// AnnounceNode87Say
static void decomp_002474A0(void) {
    Frame frame(0x250);
    int32_t v117;
    int32_t driver = call(f_001BBEE8, 0x2474CC, announcer_facts::car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x2474E0, driver);
    int32_t v21 = frame.sp + 0x100;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x2474F8, v21, 0, 0x20);
    i32(frame.sp + 0x100) = 0x131C;
    int32_t v31 = call(f_00267A50, 0x247508, v22);
    i32(frame.sp + 0x10C) = 0x1452;
    i32(frame.sp + 0x104) = v31;
    i32(frame.sp + 0x108) = 0x131D;
    call(f_003A5FD0, 0x247528, frame.sp + 0x120, 0, 0x20);
    int32_t v42 = call(f_00267A50, 0x247530, v22);
    i32(frame.sp + 0x128) = 0x1452;
    i32(frame.sp + 0x120) = v42;
    i32(frame.sp + 0x124) = 0x131E;
    call(f_003A5FD0, 0x247550, frame.sp + 0x140, 0, 0x20);
    i32(frame.sp + 0x144) = 0x1452;
    i32(frame.sp + 0x140) = 0x130C;
    call(f_003A5FD0, 0x24756C, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x160) = 0x130D;
    int32_t v61 = call(f_00267A50, 0x24757C, v22);
    i32(frame.sp + 0x16C) = 0x1452;
    i32(frame.sp + 0x164) = v61;
    i32(frame.sp + 0x168) = 0x130E;
    call(f_003A5FD0, 0x24759C, frame.sp + 0x180, 0, 0x20);
    i32(frame.sp + 0x184) = 0x1452;
    i32(frame.sp + 0x180) = 0x1311;
    call(f_003A5FD0, 0x2475B8, frame.sp + 0x1A0, 0, 0x20);
    int32_t v79 = call(f_00267A50, 0x2475C0, v22);
    i32(frame.sp + 0x1A8) = 0x1452;
    i32(frame.sp + 0x1A0) = v79;
    i32(frame.sp + 0x1A4) = 0x1312;
    call(f_003A5FD0, 0x2475E0, frame.sp + 0x1C0, 0, 0x20);
    int32_t v90 = call(f_00267A50, 0x2475E8, v22);
    i32(frame.sp + 0x1C8) = 0x1452;
    i32(frame.sp + 0x1C0) = v90;
    i32(frame.sp + 0x1C4) = 0x1313;
    call(f_003A5FD0, 0x247608, frame.sp + 0x1E0, 0, 0x20);
    i32(frame.sp + 0x1E0) = call(f_00267A50, 0x247610, v22);
    i32(frame.sp + 0x1E4) = 0x130A;
    int32_t v106 = frame.sp;
    i32(frame.sp + 0x1E8) = 0x1452;
    for (;;) {
        uint64_t v111 = u64(v21 + 8);
        uint64_t v112 = u64(v21 + 0x10);
        uint64_t v113 = u64(v21 + 0x18);
        u64(v106) = u64(v21);
        u64(v106 + 8) = v111;
        u64(v106 + 0x10) = v112;
        u64(v106 + 0x18) = v113;
        v21 += 0x20;
        v106 += 0x20;
        if (v21 == frame.sp + 0x200) {
            if (announcer::uses_copy() == 0) {
                v117 = 0x3D7220;
            } else {
                v117 = 0x4A15A8;
            }
            uint64_t v120 = u64(v117 + 8);
            uint64_t v121 = u64(v117 + 0x10);
            u64(frame.sp + 0x100) = u64(v117);
            u64(frame.sp + 0x108) = v120;
            u64(frame.sp + 0x110) = v121;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x140) = u64(frame.sp + 0x100);
                u64(frame.sp + 0x148) = u64(frame.sp + 0x108);
                u64(frame.sp + 0x150) = u64(frame.sp + 0x110);
                announcer::spoke() = call(f_0023ECC0, 0x247700, frame.sp, 8, frame.sp + 0x140);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x38;
            return ret(0x38);
        }
    }
}
DECOMP_PORT(002474A0, 0)

// AnnounceNode88Say
static void decomp_00247738(void) {
    Frame frame(0x1F0);
    int32_t v156;
    int32_t v59;
    int32_t v62;
    int32_t v63;
    int32_t v64;
    int32_t v65;
    int32_t v66;
    int32_t v67;
    int32_t v71;
    int32_t driver = call(f_001BBEE8, 0x247778, announcer::event_car());
    int32_t v23 = call_at(i32(i32(driver) + 0x1C), 0x24778C, driver);
    int32_t v26 = i32(v23 + 0x248);
    int32_t v29 = announcer::has_eve_drivers();
    int32_t v30 = announcer_facts::car();
    i32(frame.sp + 0x140) = u8(announcer::car_places() + v30);
    if (v29 == 0) {
        call(f_00120D10, 0x2477C0, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver2 = call(f_001BBEE8, 0x2477DC, v30);
    int32_t v49 = call_at(i32(i32(driver2) + 0x1C), 0x2477F0, driver2);
    int32_t v52 = i32(v49 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v59 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x247808, 0x496750);
        announcer::has_eve_drivers() = 1;
        v59 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v59 <= 0) {
        v62 = frame.sp + 0xA0;
        v63 = frame.sp + 0xC0;
        v64 = frame.sp + 0xE0;
        v65 = frame.sp + 0x100;
        v66 = frame.sp + 0x120;
        v67 = frame.sp + 0x140;
        v71 = 0;
    } else {
        v62 = frame.sp + 0xA0;
        v63 = frame.sp + 0xC0;
        v64 = frame.sp + 0xE0;
        v65 = frame.sp + 0x100;
        v66 = frame.sp + 0x120;
        v67 = frame.sp + 0x140;
        int32_t v68 = i * 0x10;
        for (;;) {
            v71 = i;
            if (i32(v68 + 0x496750) == v52) break;
            ++i;
            v68 = i * 0x10;
            if (i >= v59) {
                v71 = 0;
                break;
            }
        }
    }
    int32_t v78 = i32(v71 * 0x10 + 0x496754);
    call(f_003A5FD0, 0x2478A4, v62, 0, 0x20);
    i32(frame.sp + 0xA0) = call(f_00267A50, 0x2478B0, v26);
    i32(frame.sp + 0xA4) = 0x1322;
    i32(frame.sp + 0xA8) = call(f_002679E0, 0x2478C4, i32(frame.sp + 0x140));
    i32(frame.sp + 0xAC) = 0x1323;
    i32(frame.sp + 0xB0) = call(f_002679E0, 0x2478D8, v78);
    i32(frame.sp + 0xB4) = 0x1452;
    call(f_003A5FD0, 0x2478F0, v63, 0, 0x20);
    i32(frame.sp + 0xC0) = call(f_00267A50, 0x2478F8, v26);
    i32(frame.sp + 0xC4) = 0x1324;
    i32(frame.sp + 0xC8) = 0x1452;
    call(f_003A5FD0, 0x247918, v64, 0, 0x20);
    i32(frame.sp + 0xE0) = call(f_00267A30, 0x247920, v26);
    i32(frame.sp + 0xE4) = 0x1325;
    i32(frame.sp + 0xE8) = 0x1452;
    call(f_003A5FD0, 0x247940, v65, 0, 0x20);
    i32(frame.sp + 0x100) = call(f_00267A30, 0x247948, v26);
    i32(frame.sp + 0x104) = 0x131F;
    i32(frame.sp + 0x108) = call(f_002679E0, 0x24795C, i32(frame.sp + 0x140));
    i32(frame.sp + 0x10C) = 0x1452;
    call(f_003A5FD0, 0x247974, v66, 0, 0x20);
    i32(frame.sp + 0x120) = call(f_00267A50, 0x24797C, v26);
    i32(frame.sp + 0x124) = 0x1321;
    int32_t v146 = v62;
    i32(frame.sp + 0x128) = 0x1452;
    int32_t v147 = frame.sp;
    for (;;) {
        uint64_t v149 = u64(v146 + 8);
        uint64_t v150 = u64(v146 + 0x10);
        uint64_t v151 = u64(v146 + 0x18);
        u64(v147) = u64(v146);
        u64(v147 + 8) = v149;
        u64(v147 + 0x10) = v150;
        u64(v147 + 0x18) = v151;
        v146 += 0x20;
        v147 += 0x20;
        if (v146 == v67) {
            if (announcer::uses_copy() == 0) {
                v156 = 0x3D7220;
            } else {
                v156 = 0x4A15A8;
            }
            uint64_t v159 = u64(v156 + 8);
            uint64_t v160 = u64(v156 + 0x10);
            u64(frame.sp + 0xA0) = u64(v156);
            u64(frame.sp + 0xA8) = v159;
            u64(frame.sp + 0xB0) = v160;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x247A68, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x38;
            return ret(0x38);
        }
    }
}
DECOMP_PORT(00247738, 0)

// AnnounceNode89Say
static void decomp_00247AC0(void) {
    Frame frame(0x230);
    int32_t v179;
    int32_t v59;
    int32_t v63;
    int32_t v64;
    int32_t v65;
    int32_t v66;
    int32_t v67;
    int32_t v68;
    int32_t v72;
    int32_t driver = call(f_001BBEE8, 0x247B00, announcer::event_car());
    int32_t v23 = call_at(i32(i32(driver) + 0x1C), 0x247B14, driver);
    int32_t v26 = i32(v23 + 0x248);
    int32_t v29 = announcer::has_eve_drivers();
    int32_t v30 = announcer_facts::car();
    i32(frame.sp + 0x180) = u8(announcer::car_places() + v30);
    if (v29 == 0) {
        call(f_00120D10, 0x247B48, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver2 = call(f_001BBEE8, 0x247B64, v30);
    int32_t v49 = call_at(i32(i32(driver2) + 0x1C), 0x247B78, driver2);
    int32_t v52 = i32(v49 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v59 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x247B90, 0x496750);
        announcer::has_eve_drivers() = 1;
        v59 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v59 <= 0) {
        i32(frame.sp + 0x184) = frame.sp + 0x160;
        v63 = frame.sp + 0xC0;
        v64 = frame.sp + 0xE0;
        v65 = frame.sp + 0x100;
        v66 = frame.sp + 0x120;
        v67 = frame.sp + 0x140;
        v68 = frame.sp + 0x180;
        v72 = 0;
    } else {
        i32(frame.sp + 0x184) = frame.sp + 0x160;
        v63 = frame.sp + 0xC0;
        v64 = frame.sp + 0xE0;
        v65 = frame.sp + 0x100;
        v66 = frame.sp + 0x120;
        v67 = frame.sp + 0x140;
        v68 = frame.sp + 0x180;
        int32_t v69 = i * 0x10;
        for (;;) {
            v72 = i;
            if (i32(v69 + 0x496750) == v52) break;
            ++i;
            v69 = i * 0x10;
            if (i >= v59) {
                v72 = 0;
                break;
            }
        }
    }
    int32_t v80 = i32(v72 * 0x10 + 0x496754);
    call(f_003A5FD0, 0x247C3C, v63, 0, 0x20);
    i32(frame.sp + 0xC0) = call(f_00267A50, 0x247C48, v26);
    i32(frame.sp + 0xC4) = 0x132A;
    i32(frame.sp + 0xC8) = call(f_002679E0, 0x247C5C, i32(frame.sp + 0x180));
    i32(frame.sp + 0xCC) = 0x132B;
    i32(frame.sp + 0xD0) = call(f_002679E0, 0x247C70, v80);
    i32(frame.sp + 0xD4) = 0x1452;
    call(f_003A5FD0, 0x247C88, v64, 0, 0x20);
    i32(frame.sp + 0xE0) = call(f_00267A50, 0x247C90, v26);
    i32(frame.sp + 0xE4) = 0x132C;
    i32(frame.sp + 0xE8) = call(f_002679E0, 0x247CA4, i32(frame.sp + 0x180));
    i32(frame.sp + 0xEC) = 0x132D;
    i32(frame.sp + 0xF0) = 0x1452;
    call(f_003A5FD0, 0x247CC4, v65, 0, 0x20);
    i32(frame.sp + 0x100) = call(f_00267A50, 0x247CCC, v26);
    i32(frame.sp + 0x104) = 0x132E;
    i32(frame.sp + 0x108) = 0x1452;
    call(f_003A5FD0, 0x247CEC, v66, 0, 0x20);
    i32(frame.sp + 0x120) = call(f_00267A50, 0x247CF4, v26);
    i32(frame.sp + 0x124) = 0x1326;
    i32(frame.sp + 0x128) = call(f_002679E0, 0x247D08, i32(frame.sp + 0x180));
    i32(frame.sp + 0x12C) = 0x1327;
    i32(frame.sp + 0x130) = 0x1452;
    call(f_003A5FD0, 0x247D28, v67, 0, 0x20);
    i32(frame.sp + 0x140) = call(f_00267A50, 0x247D30, v26);
    i32(frame.sp + 0x144) = 0x1328;
    i32(frame.sp + 0x148) = call(f_002679E0, 0x247D44, i32(frame.sp + 0x180));
    i32(frame.sp + 0x14C) = 0x1452;
    call(f_003A5FD0, 0x247D5C, i32(frame.sp + 0x184), 0, 0x20);
    i32(frame.sp + 0x160) = call(f_00267A50, 0x247D64, v26);
    i32(frame.sp + 0x164) = 0x1329;
    int32_t v169 = v63;
    i32(frame.sp + 0x168) = 0x1452;
    int32_t v170 = frame.sp;
    for (;;) {
        uint64_t v172 = u64(v169 + 8);
        uint64_t v173 = u64(v169 + 0x10);
        uint64_t v174 = u64(v169 + 0x18);
        u64(v170) = u64(v169);
        u64(v170 + 8) = v172;
        u64(v170 + 0x10) = v173;
        u64(v170 + 0x18) = v174;
        v169 += 0x20;
        v170 += 0x20;
        if (v169 == v68) {
            if (announcer::uses_copy() == 0) {
                v179 = 0x3D7220;
            } else {
                v179 = 0x4A15A8;
            }
            uint64_t v182 = u64(v179 + 8);
            uint64_t v183 = u64(v179 + 0x10);
            u64(frame.sp + 0xC0) = u64(v179);
            u64(frame.sp + 0xC8) = v182;
            u64(frame.sp + 0xD0) = v183;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                announcer::spoke() = call(f_0023ECC0, 0x247E50, frame.sp, 6, frame.sp + 0x100);
                announcer::walks_on() = 0;
                announcer::event() = 0;
            }
            announcer::node() = 0x38;
            return ret(0x38);
        }
    }
}
DECOMP_PORT(00247AC0, 0)

// AnnounceNode93Say
static void decomp_00247EA8(void) {
    Frame frame(0x2D0);
    int32_t v125;
    int32_t driver = call(f_001BBEE8, 0x247ED8, announcer_facts::car());
    int32_t v19 = call_at(i32(i32(driver) + 0x1C), 0x247EEC, driver);
    int32_t v23 = i32(v19 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x247EF8, announcer_facts::other_car());
    call_at(i32(i32(driver2) + 0x1C), 0x247F0C, driver2);
    int32_t v34 = frame.sp + 0x140;
    call(f_003A5FD0, 0x247F20, v34, 0, 0x20);
    int32_t v42 = call(f_00267A30, 0x247F28, v23);
    i32(frame.sp + 0x148) = 0x1452;
    i32(frame.sp + 0x140) = v42;
    i32(frame.sp + 0x144) = 0x1352;
    call(f_003A5FD0, 0x247F48, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x164) = 0x1452;
    i32(frame.sp + 0x160) = 0x1353;
    call(f_003A5FD0, 0x247F64, frame.sp + 0x180, 0, 0x20);
    i32(frame.sp + 0x184) = 0x1452;
    i32(frame.sp + 0x180) = 0x1355;
    call(f_003A5FD0, 0x247F80, frame.sp + 0x1A0, 0, 0x20);
    i32(frame.sp + 0x1A4) = 0x1452;
    i32(frame.sp + 0x1A0) = 0x1356;
    call(f_003A5FD0, 0x247F9C, frame.sp + 0x1C0, 0, 0x20);
    i32(frame.sp + 0x1C4) = 0x1452;
    i32(frame.sp + 0x1C0) = 0x1357;
    call(f_003A5FD0, 0x247FB8, frame.sp + 0x1E0, 0, 0x20);
    i32(frame.sp + 0x1E4) = 0x1452;
    i32(frame.sp + 0x1E0) = 0x1358;
    call(f_003A5FD0, 0x247FD4, frame.sp + 0x200, 0, 0x20);
    i32(frame.sp + 0x204) = 0x1452;
    i32(frame.sp + 0x200) = 0x1359;
    call(f_003A5FD0, 0x247FF0, frame.sp + 0x220, 0, 0x20);
    i32(frame.sp + 0x224) = 0x1452;
    i32(frame.sp + 0x220) = 0x1350;
    call(f_003A5FD0, 0x24800C, frame.sp + 0x240, 0, 0x20);
    i32(frame.sp + 0x244) = 0x1452;
    i32(frame.sp + 0x240) = 0x1351;
    call(f_003A5FD0, 0x248028, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x260) = call(f_00267A30, 0x248030, v23);
    i32(frame.sp + 0x264) = 0x1354;
    int32_t v114 = frame.sp;
    i32(frame.sp + 0x268) = 0x1452;
    for (;;) {
        uint64_t v119 = u64(v34 + 8);
        uint64_t v120 = u64(v34 + 0x10);
        uint64_t v121 = u64(v34 + 0x18);
        u64(v114) = u64(v34);
        u64(v114 + 8) = v119;
        u64(v114 + 0x10) = v120;
        u64(v114 + 0x18) = v121;
        v34 += 0x20;
        v114 += 0x20;
        if (v34 == frame.sp + 0x280) {
            if (announcer::uses_copy() == 0) {
                v125 = 0x3D7220;
            } else {
                v125 = 0x4A15A8;
            }
            uint64_t v128 = u64(v125 + 8);
            uint64_t v129 = u64(v125 + 0x10);
            u64(frame.sp + 0x140) = u64(v125);
            u64(frame.sp + 0x148) = v128;
            u64(frame.sp + 0x150) = v129;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x180) = u64(frame.sp + 0x140);
                u64(frame.sp + 0x188) = u64(frame.sp + 0x148);
                u64(frame.sp + 0x190) = u64(frame.sp + 0x150);
                announcer::spoke() = call(f_0023ECC0, 0x248120, frame.sp, 0xA, frame.sp + 0x180);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x38;
            return ret(0x38);
        }
    }
}
DECOMP_PORT(00247EA8, 0)

// AnnounceNode94Say
static void decomp_00248158(void) {
    Frame frame(0x6D0);
    int32_t v264;
    int32_t driver = call(f_001BBEE8, 0x248184, announcer_facts::car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x248198, driver);
    int32_t v22 = i32(v18 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x2481A4, announcer_facts::other_car());
    int32_t v30 = call_at(i32(i32(driver2) + 0x1C), 0x2481B8, driver2);
    int32_t v33 = frame.sp + 0x340;
    int32_t v34 = i32(v30 + 0x248);
    call(f_003A5FD0, 0x2481D0, v33, 0, 0x20);
    i32(frame.sp + 0x344) = 0x1452;
    i32(frame.sp + 0x340) = 0x1365;
    call(f_003A5FD0, 0x2481EC, frame.sp + 0x360, 0, 0x20);
    i32(frame.sp + 0x364) = 0x1452;
    i32(frame.sp + 0x360) = 0x136E;
    call(f_003A5FD0, 0x248208, frame.sp + 0x380, 0, 0x20);
    i32(frame.sp + 0x384) = 0x1452;
    i32(frame.sp + 0x380) = 0x1372;
    call(f_003A5FD0, 0x248224, frame.sp + 0x3A0, 0, 0x20);
    i32(frame.sp + 0x3A4) = 0x1452;
    i32(frame.sp + 0x3A0) = 0x1373;
    call(f_003A5FD0, 0x248240, frame.sp + 0x3C0, 0, 0x20);
    i32(frame.sp + 0x3C0) = call(f_00267A50, 0x248248, v22);
    i32(frame.sp + 0x3C4) = 0x1374;
    int32_t v76 = call(f_00267A20, 0x248260, v34);
    i32(frame.sp + 0x3D0) = 0x1452;
    i32(frame.sp + 0x3C8) = v76;
    i32(frame.sp + 0x3CC) = 0x1375;
    call(f_003A5FD0, 0x248280, frame.sp + 0x3E0, 0, 0x20);
    int32_t v87 = call(f_00267A50, 0x248288, v22);
    i32(frame.sp + 0x3E8) = 0x1452;
    i32(frame.sp + 0x3E0) = v87;
    i32(frame.sp + 0x3E4) = 0x1376;
    call(f_003A5FD0, 0x2482A8, frame.sp + 0x400, 0, 0x20);
    int32_t v98 = call(f_00267A50, 0x2482B0, v22);
    i32(frame.sp + 0x408) = 0x1452;
    i32(frame.sp + 0x400) = v98;
    i32(frame.sp + 0x404) = 0x1377;
    call(f_003A5FD0, 0x2482D0, frame.sp + 0x420, 0, 0x20);
    i32(frame.sp + 0x424) = 0x1452;
    i32(frame.sp + 0x420) = 0x135A;
    call(f_003A5FD0, 0x2482EC, frame.sp + 0x440, 0, 0x20);
    i32(frame.sp + 0x440) = 0x135B;
    int32_t v117 = call(f_00267A40, 0x2482FC, v22);
    i32(frame.sp + 0x44C) = 0x1452;
    i32(frame.sp + 0x444) = v117;
    i32(frame.sp + 0x448) = 0x135C;
    call(f_003A5FD0, 0x24831C, frame.sp + 0x460, 0, 0x20);
    i32(frame.sp + 0x464) = 0x1452;
    i32(frame.sp + 0x460) = 0x135D;
    call(f_003A5FD0, 0x248338, frame.sp + 0x480, 0, 0x20);
    i32(frame.sp + 0x484) = 0x1452;
    i32(frame.sp + 0x480) = 0x135E;
    call(f_003A5FD0, 0x248354, frame.sp + 0x4A0, 0, 0x20);
    i32(frame.sp + 0x4A4) = 0x1452;
    i32(frame.sp + 0x4A0) = 0x135F;
    call(f_003A5FD0, 0x248370, frame.sp + 0x4C0, 0, 0x20);
    i32(frame.sp + 0x4C4) = 0x1452;
    i32(frame.sp + 0x4C0) = 0x1360;
    call(f_003A5FD0, 0x24838C, frame.sp + 0x4E0, 0, 0x20);
    int32_t v156 = call(f_00267A50, 0x248394, v22);
    i32(frame.sp + 0x4E8) = 0x1452;
    i32(frame.sp + 0x4E0) = v156;
    i32(frame.sp + 0x4E4) = 0x1361;
    call(f_003A5FD0, 0x2483B4, frame.sp + 0x500, 0, 0x20);
    i32(frame.sp + 0x504) = 0x1452;
    i32(frame.sp + 0x500) = 0x1363;
    call(f_003A5FD0, 0x2483D0, frame.sp + 0x520, 0, 0x20);
    i32(frame.sp + 0x524) = 0x1452;
    i32(frame.sp + 0x520) = 0x1364;
    call(f_003A5FD0, 0x2483EC, frame.sp + 0x540, 0, 0x20);
    int32_t v181 = call(f_00267A50, 0x2483F4, v22);
    i32(frame.sp + 0x548) = 0x1452;
    i32(frame.sp + 0x540) = v181;
    i32(frame.sp + 0x544) = 0x1366;
    call(f_003A5FD0, 0x248414, frame.sp + 0x560, 0, 0x20);
    i32(frame.sp + 0x564) = 0x1452;
    i32(frame.sp + 0x560) = 0x1367;
    call(f_003A5FD0, 0x248430, frame.sp + 0x580, 0, 0x20);
    i32(frame.sp + 0x584) = 0x1452;
    i32(frame.sp + 0x580) = 0x1368;
    call(f_003A5FD0, 0x24844C, frame.sp + 0x5A0, 0, 0x20);
    i32(frame.sp + 0x5A4) = 0x1452;
    i32(frame.sp + 0x5A0) = 0x1369;
    call(f_003A5FD0, 0x248468, frame.sp + 0x5C0, 0, 0x20);
    i32(frame.sp + 0x5C4) = 0x1452;
    i32(frame.sp + 0x5C0) = 0x136A;
    call(f_003A5FD0, 0x248484, frame.sp + 0x5E0, 0, 0x20);
    i32(frame.sp + 0x5E4) = 0x1452;
    i32(frame.sp + 0x5E0) = 0x136B;
    call(f_003A5FD0, 0x2484A0, frame.sp + 0x600, 0, 0x20);
    i32(frame.sp + 0x604) = 0x1452;
    i32(frame.sp + 0x600) = 0x136D;
    call(f_003A5FD0, 0x2484BC, frame.sp + 0x620, 0, 0x20);
    i32(frame.sp + 0x624) = 0x1452;
    i32(frame.sp + 0x620) = 0x136F;
    call(f_003A5FD0, 0x2484D8, frame.sp + 0x640, 0, 0x20);
    int32_t v241 = call(f_00267A30, 0x2484E0, v22);
    i32(frame.sp + 0x648) = 0x1452;
    i32(frame.sp + 0x640) = v241;
    i32(frame.sp + 0x644) = 0x1370;
    call(f_003A5FD0, 0x248504, frame.sp + 0x660, 0, 0x20);
    i32(frame.sp + 0x664) = 0x1452;
    i32(frame.sp + 0x660) = 0x1371;
    int32_t v253 = frame.sp;
    for (;;) {
        uint64_t v258 = u64(v33 + 8);
        uint64_t v259 = u64(v33 + 0x10);
        uint64_t v260 = u64(v33 + 0x18);
        u64(v253) = u64(v33);
        u64(v253 + 8) = v258;
        u64(v253 + 0x10) = v259;
        u64(v253 + 0x18) = v260;
        v33 += 0x20;
        v253 += 0x20;
        if (v33 == frame.sp + 0x680) {
            if (announcer::uses_copy() == 0) {
                v264 = 0x3D7220;
            } else {
                v264 = 0x4A15A8;
            }
            uint64_t v267 = u64(v264 + 8);
            uint64_t v268 = u64(v264 + 0x10);
            u64(frame.sp + 0x340) = u64(v264);
            u64(frame.sp + 0x348) = v267;
            u64(frame.sp + 0x350) = v268;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x380) = u64(frame.sp + 0x340);
                u64(frame.sp + 0x388) = u64(frame.sp + 0x348);
                u64(frame.sp + 0x390) = u64(frame.sp + 0x350);
                announcer::spoke() = call(f_0023ECC0, 0x2485EC, frame.sp, 0x1A, frame.sp + 0x380);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x38;
            return ret(0x38);
        }
    }
}
DECOMP_PORT(00248158, 0)

// AnnounceNode95Say
static void decomp_00248620(void) {
    Frame frame(0x4E0);
    int32_t v192;
    int32_t driver = call(f_001BBEE8, 0x248650, announcer::event_car());
    int32_t v19 = call_at(i32(i32(driver) + 0x1C), 0x248664, driver);
    int32_t v23 = i32(v19 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x248670, announcer::event_other_car());
    int32_t v31 = call_at(i32(i32(driver2) + 0x1C), 0x248684, driver2);
    int32_t v34 = frame.sp + 0x240;
    int32_t v35 = i32(v31 + 0x248);
    call(f_003A5FD0, 0x24869C, v34, 0, 0x20);
    i32(frame.sp + 0x240) = call(f_00267A30, 0x2486A4, v23);
    i32(frame.sp + 0x244) = 0x1381;
    int32_t v49 = call(f_00267A20, 0x2486BC, v35);
    i32(frame.sp + 0x250) = 0x1452;
    i32(frame.sp + 0x248) = v49;
    i32(frame.sp + 0x24C) = 0x1382;
    call(f_003A5FD0, 0x2486DC, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x264) = 0x1452;
    i32(frame.sp + 0x260) = 0x1380;
    call(f_003A5FD0, 0x2486F8, frame.sp + 0x280, 0, 0x20);
    i32(frame.sp + 0x284) = 0x1452;
    i32(frame.sp + 0x280) = 0x138D;
    call(f_003A5FD0, 0x248714, frame.sp + 0x2A0, 0, 0x20);
    int32_t v74 = call(f_00267A50, 0x24871C, v23);
    i32(frame.sp + 0x2A8) = 0x1452;
    i32(frame.sp + 0x2A0) = v74;
    i32(frame.sp + 0x2A4) = 0x1393;
    call(f_003A5FD0, 0x24873C, frame.sp + 0x2C0, 0, 0x20);
    i32(frame.sp + 0x2C4) = 0x1452;
    i32(frame.sp + 0x2C0) = 0x1394;
    call(f_003A5FD0, 0x248758, frame.sp + 0x2E0, 0, 0x20);
    int32_t v92 = call(f_00267A50, 0x248760, v23);
    i32(frame.sp + 0x2E8) = 0x1452;
    i32(frame.sp + 0x2E0) = v92;
    i32(frame.sp + 0x2E4) = 0x1395;
    call(f_003A5FD0, 0x248784, frame.sp + 0x300, 0, 0x20);
    i32(frame.sp + 0x304) = 0x1452;
    i32(frame.sp + 0x300) = 0x1396;
    call(f_003A5FD0, 0x2487A0, frame.sp + 0x320, 0, 0x20);
    i32(frame.sp + 0x324) = 0x1452;
    i32(frame.sp + 0x320) = 0x1397;
    call(f_003A5FD0, 0x2487BC, frame.sp + 0x340, 0, 0x20);
    i32(frame.sp + 0x344) = 0x1452;
    i32(frame.sp + 0x340) = 0x1383;
    call(f_003A5FD0, 0x2487D8, frame.sp + 0x360, 0, 0x20);
    i32(frame.sp + 0x364) = 0x1452;
    i32(frame.sp + 0x360) = 0x1384;
    call(f_003A5FD0, 0x2487F4, frame.sp + 0x380, 0, 0x20);
    i32(frame.sp + 0x384) = 0x1452;
    i32(frame.sp + 0x380) = 0x1385;
    call(f_003A5FD0, 0x248810, frame.sp + 0x3A0, 0, 0x20);
    i32(frame.sp + 0x3A4) = 0x1452;
    i32(frame.sp + 0x3A0) = 0x1386;
    call(f_003A5FD0, 0x24882C, frame.sp + 0x3C0, 0, 0x20);
    i32(frame.sp + 0x3C4) = 0x1452;
    i32(frame.sp + 0x3C0) = 0x1388;
    call(f_003A5FD0, 0x248848, frame.sp + 0x3E0, 0, 0x20);
    i32(frame.sp + 0x3E4) = 0x1452;
    i32(frame.sp + 0x3E0) = 0x1389;
    call(f_003A5FD0, 0x248864, frame.sp + 0x400, 0, 0x20);
    i32(frame.sp + 0x404) = 0x1452;
    i32(frame.sp + 0x400) = 0x138B;
    call(f_003A5FD0, 0x248880, frame.sp + 0x420, 0, 0x20);
    i32(frame.sp + 0x424) = 0x1452;
    i32(frame.sp + 0x420) = 0x138C;
    call(f_003A5FD0, 0x24889C, frame.sp + 0x440, 0, 0x20);
    i32(frame.sp + 0x444) = 0x1452;
    i32(frame.sp + 0x440) = 0x138E;
    call(f_003A5FD0, 0x2488B8, frame.sp + 0x460, 0, 0x20);
    i32(frame.sp + 0x464) = 0x1452;
    i32(frame.sp + 0x460) = 0x138F;
    int32_t v181 = frame.sp;
    for (;;) {
        uint64_t v186 = u64(v34 + 8);
        uint64_t v187 = u64(v34 + 0x10);
        uint64_t v188 = u64(v34 + 0x18);
        u64(v181) = u64(v34);
        u64(v181 + 8) = v186;
        u64(v181 + 0x10) = v187;
        u64(v181 + 0x18) = v188;
        v34 += 0x20;
        v181 += 0x20;
        if (v34 == frame.sp + 0x480) {
            if (announcer::uses_copy() == 0) {
                v192 = 0x3D7220;
            } else {
                v192 = 0x4A15A8;
            }
            uint64_t v194 = u64(v192 + 8);
            uint64_t v195 = u64(v192 + 0x10);
            u64(frame.sp + 0x240) = u64(v192);
            u64(frame.sp + 0x248) = v194;
            u64(frame.sp + 0x250) = v195;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x280) = u64(frame.sp + 0x240);
                u64(frame.sp + 0x288) = u64(frame.sp + 0x248);
                u64(frame.sp + 0x290) = u64(frame.sp + 0x250);
                announcer::spoke() = call(f_0023ECC0, 0x24899C, frame.sp, 0x12, frame.sp + 0x280);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x38;
            return ret(0x38);
        }
    }
}
DECOMP_PORT(00248620, 0)

// AnnounceNode96Say
static void decomp_002489D8(void) {
    Frame frame(0x2D0);
    int32_t v147;
    int32_t driver = call(f_001BBEE8, 0x248A04, announcer_facts::car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x248A18, driver);
    int32_t v22 = i32(v18 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x248A24, announcer_facts::other_car());
    int32_t v30 = call_at(i32(i32(driver2) + 0x1C), 0x248A38, driver2);
    int32_t v33 = frame.sp + 0x140;
    int32_t v34 = i32(v30 + 0x248);
    call(f_003A5FD0, 0x248A50, v33, 0, 0x20);
    i32(frame.sp + 0x140) = call(f_00267A30, 0x248A58, v22);
    i32(frame.sp + 0x144) = 0x13C1;
    int32_t v48 = call(f_00267A20, 0x248A70, v34);
    i32(frame.sp + 0x150) = 0x1452;
    i32(frame.sp + 0x148) = v48;
    i32(frame.sp + 0x14C) = 0x13C2;
    call(f_003A5FD0, 0x248A90, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x160) = 0x13C3;
    int32_t v60 = call(f_00267A20, 0x248AA0, v22);
    i32(frame.sp + 0x168) = 0x1452;
    i32(frame.sp + 0x164) = v60;
    call(f_003A5FD0, 0x248AB8, frame.sp + 0x180, 0, 0x20);
    int32_t v70 = call(f_00267A30, 0x248AC0, v22);
    i32(frame.sp + 0x188) = 0x1452;
    i32(frame.sp + 0x180) = v70;
    i32(frame.sp + 0x184) = 0x13C4;
    call(f_003A5FD0, 0x248AE0, frame.sp + 0x1A0, 0, 0x20);
    int32_t v81 = call(f_00267A50, 0x248AE8, v22);
    i32(frame.sp + 0x1A8) = 0x1452;
    i32(frame.sp + 0x1A0) = v81;
    i32(frame.sp + 0x1A4) = 0x13C5;
    call(f_003A5FD0, 0x248B08, frame.sp + 0x1C0, 0, 0x20);
    i32(frame.sp + 0x1C4) = 0x1452;
    i32(frame.sp + 0x1C0) = 0x13C6;
    call(f_003A5FD0, 0x248B24, frame.sp + 0x1E0, 0, 0x20);
    i32(frame.sp + 0x1E4) = 0x1452;
    i32(frame.sp + 0x1E0) = 0x13C7;
    call(f_003A5FD0, 0x248B40, frame.sp + 0x200, 0, 0x20);
    int32_t v106 = call(f_00267A50, 0x248B48, v22);
    i32(frame.sp + 0x208) = 0x1452;
    i32(frame.sp + 0x200) = v106;
    i32(frame.sp + 0x204) = 0x13C8;
    call(f_003A5FD0, 0x248B68, frame.sp + 0x220, 0, 0x20);
    i32(frame.sp + 0x224) = 0x1452;
    i32(frame.sp + 0x220) = 0x13BC;
    call(f_003A5FD0, 0x248B84, frame.sp + 0x240, 0, 0x20);
    i32(frame.sp + 0x244) = 0x1452;
    i32(frame.sp + 0x240) = 0x13BF;
    call(f_003A5FD0, 0x248BA0, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x260) = call(f_00267A50, 0x248BA8, v22);
    i32(frame.sp + 0x264) = 0x13C0;
    int32_t v136 = frame.sp;
    i32(frame.sp + 0x268) = 0x1452;
    for (;;) {
        uint64_t v141 = u64(v33 + 8);
        uint64_t v142 = u64(v33 + 0x10);
        uint64_t v143 = u64(v33 + 0x18);
        u64(v136) = u64(v33);
        u64(v136 + 8) = v141;
        u64(v136 + 0x10) = v142;
        u64(v136 + 0x18) = v143;
        v33 += 0x20;
        v136 += 0x20;
        if (v33 == frame.sp + 0x280) {
            if (announcer::uses_copy() == 0) {
                v147 = 0x3D7220;
            } else {
                v147 = 0x4A15A8;
            }
            uint64_t v150 = u64(v147 + 8);
            uint64_t v151 = u64(v147 + 0x10);
            u64(frame.sp + 0x140) = u64(v147);
            u64(frame.sp + 0x148) = v150;
            u64(frame.sp + 0x150) = v151;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x180) = u64(frame.sp + 0x140);
                u64(frame.sp + 0x188) = u64(frame.sp + 0x148);
                u64(frame.sp + 0x190) = u64(frame.sp + 0x150);
                announcer::spoke() = call(f_0023ECC0, 0x248C98, frame.sp, 0xA, frame.sp + 0x180);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x38;
            return ret(0x38);
        }
    }
}
DECOMP_PORT(002489D8, 0)

// AnnounceNode103Say
static void decomp_00248CD0(void) {
    Frame frame(0x1A0);
    int32_t v105;
    int32_t driver = call(f_001BBEE8, 0x248D00, announcer::event_car());
    int32_t v19 = call_at(i32(i32(driver) + 0x1C), 0x248D14, driver);
    int32_t v23 = i32(v19 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x248D20, announcer::event_other_car());
    int32_t v31 = call_at(i32(i32(driver2) + 0x1C), 0x248D34, driver2);
    int32_t v34 = frame.sp + 0xA0;
    int32_t v35 = i32(v31 + 0x248);
    call(f_003A5FD0, 0x248D4C, v34, 0, 0x20);
    i32(frame.sp + 0xA0) = 0xE60;
    int32_t v44 = call(f_00267A40, 0x248D5C, v23);
    i32(frame.sp + 0xAC) = 0x1452;
    i32(frame.sp + 0xA4) = v44;
    i32(frame.sp + 0xA8) = 0xE61;
    call(f_003A5FD0, 0x248D7C, frame.sp + 0xC0, 0, 0x20);
    int32_t v55 = call(f_00267A50, 0x248D84, v35);
    i32(frame.sp + 0xC8) = 0x1452;
    i32(frame.sp + 0xC0) = v55;
    i32(frame.sp + 0xC4) = 0xE62;
    call(f_003A5FD0, 0x248DA8, frame.sp + 0xE0, 0, 0x20);
    int32_t v67 = call(f_00267A50, 0x248DB0, v23);
    i32(frame.sp + 0xE8) = 0x1452;
    i32(frame.sp + 0xE0) = v67;
    i32(frame.sp + 0xE4) = 0xE63;
    call(f_003A5FD0, 0x248DD0, frame.sp + 0x100, 0, 0x20);
    int32_t v78 = call(f_00267A50, 0x248DD8, v23);
    i32(frame.sp + 0x108) = 0x1452;
    i32(frame.sp + 0x100) = v78;
    i32(frame.sp + 0x104) = 0xE64;
    call(f_003A5FD0, 0x248DF8, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x120) = call(f_00267A50, 0x248E00, v23);
    i32(frame.sp + 0x124) = 0xE65;
    int32_t v94 = frame.sp;
    i32(frame.sp + 0x128) = 0x1452;
    for (;;) {
        uint64_t v99 = u64(v34 + 8);
        uint64_t v100 = u64(v34 + 0x10);
        uint64_t v101 = u64(v34 + 0x18);
        u64(v94) = u64(v34);
        u64(v94 + 8) = v99;
        u64(v94 + 0x10) = v100;
        u64(v94 + 0x18) = v101;
        v34 += 0x20;
        v94 += 0x20;
        if (v34 == frame.sp + 0x140) {
            if (announcer::uses_copy() == 0) {
                v105 = 0x3D7220;
            } else {
                v105 = 0x4A15A8;
            }
            uint64_t v107 = u64(v105 + 8);
            uint64_t v108 = u64(v105 + 0x10);
            u64(frame.sp + 0xA0) = u64(v105);
            u64(frame.sp + 0xA8) = v107;
            u64(frame.sp + 0xB0) = v108;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x248EEC, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            int32_t v127 = -1;
            if (call(f_0012F4F0, 0x248F08, 5, 0x64) + 1 >= 0x14) v127 = 0x68;
            announcer::node() = v127;
            return ret(v127);
        }
    }
}
DECOMP_PORT(00248CD0, 0)

// AnnounceNode108Say
static void decomp_00248F40(void) {
    Frame frame(0x120);
    int32_t v70;
    int32_t driver = call(f_001BBEE8, 0x248F74, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x248F88, driver);
    int32_t v23 = frame.sp + 0x60;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x248FA0, v23, 0, 0x20);
    int32_t v32 = call(f_00267A50, 0x248FA8, v24);
    i32(frame.sp + 0x68) = 0x1452;
    i32(frame.sp + 0x60) = v32;
    i32(frame.sp + 0x64) = 0xE6E;
    call(f_003A5FD0, 0x248FC8, frame.sp + 0x80, 0, 0x20);
    int32_t v43 = call(f_00267A50, 0x248FD0, v24);
    i32(frame.sp + 0x88) = 0x1452;
    i32(frame.sp + 0x80) = v43;
    i32(frame.sp + 0x84) = 0xE6F;
    call(f_003A5FD0, 0x248FF0, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA0) = call(f_00267A50, 0x248FF8, v24);
    i32(frame.sp + 0xA4) = 0xE70;
    int32_t v59 = frame.sp;
    i32(frame.sp + 0xA8) = 0x1452;
    for (;;) {
        uint64_t v64 = u64(v23 + 8);
        uint64_t v65 = u64(v23 + 0x10);
        uint64_t v66 = u64(v23 + 0x18);
        u64(v59) = u64(v23);
        u64(v59 + 8) = v64;
        u64(v59 + 0x10) = v65;
        u64(v59 + 0x18) = v66;
        v23 += 0x20;
        v59 += 0x20;
        if (v23 == frame.sp + 0xC0) {
            if (announcer::uses_copy() == 0) {
                v70 = 0x3D7220;
            } else {
                v70 = 0x4A15A8;
            }
            uint64_t v72 = u64(v70 + 8);
            uint64_t v73 = u64(v70 + 0x10);
            u64(frame.sp + 0x60) = u64(v70);
            u64(frame.sp + 0x68) = v72;
            u64(frame.sp + 0x70) = v73;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x2490E4, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x65;
            return ret(0x65);
        }
    }
}
DECOMP_PORT(00248F40, 0)

// AnnounceNode110Say
static void decomp_00249120(void) {
    Frame frame(0x120);
    int32_t v70;
    int32_t driver = call(f_001BBEE8, 0x249154, announcer::event_other_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x249168, driver);
    int32_t v23 = frame.sp + 0x60;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x249180, v23, 0, 0x20);
    int32_t v32 = call(f_00267A50, 0x249188, v24);
    i32(frame.sp + 0x68) = 0x1452;
    i32(frame.sp + 0x60) = v32;
    i32(frame.sp + 0x64) = 0xE71;
    call(f_003A5FD0, 0x2491A8, frame.sp + 0x80, 0, 0x20);
    int32_t v43 = call(f_00267A50, 0x2491B0, v24);
    i32(frame.sp + 0x88) = 0x1452;
    i32(frame.sp + 0x80) = v43;
    i32(frame.sp + 0x84) = 0xE72;
    call(f_003A5FD0, 0x2491D0, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA0) = 0xE73;
    i32(frame.sp + 0xA4) = call(f_00267A40, 0x2491E4, v24);
    i32(frame.sp + 0xA8) = 0x1452;
    int32_t v60 = frame.sp;
    for (;;) {
        uint64_t v64 = u64(v23 + 8);
        uint64_t v65 = u64(v23 + 0x10);
        uint64_t v66 = u64(v23 + 0x18);
        u64(v60) = u64(v23);
        u64(v60 + 8) = v64;
        u64(v60 + 0x10) = v65;
        u64(v60 + 0x18) = v66;
        v23 += 0x20;
        v60 += 0x20;
        if (v23 == frame.sp + 0xC0) {
            if (announcer::uses_copy() == 0) {
                v70 = 0x3D7220;
            } else {
                v70 = 0x4A15A8;
            }
            uint64_t v72 = u64(v70 + 8);
            uint64_t v73 = u64(v70 + 0x10);
            u64(frame.sp + 0x60) = u64(v70);
            u64(frame.sp + 0x68) = v72;
            u64(frame.sp + 0x70) = v73;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x2492C4, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x65;
            return ret(0x65);
        }
    }
}
DECOMP_PORT(00249120, 0)

// AnnounceNode111Check
static void decomp_00249300(void) {
    Frame frame(0x40);
    int32_t v35;
    int32_t v42;
    int32_t v9 = announcer_facts::car();
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x249334, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver = call(f_001BBEE8, 0x249350, v9);
    int32_t v25 = call_at(i32(i32(driver) + 0x1C), 0x249364, driver);
    int32_t v28 = i32(v25 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v35 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x24937C, 0x496750);
        announcer::has_eve_drivers() = 1;
        v35 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v35 <= 0) {
        v42 = 0;
    } else {
        int32_t v39 = i * 0x10;
        for (;;) {
            v42 = i;
            if (i32(v39 + 0x496750) == v28) break;
            ++i;
            v39 = i * 0x10;
            if (i >= v35) {
                v42 = 0;
                break;
            }
        }
    }
    int32_t v49 = 0x71;
    if (i32(v42 * 0x10 + 0x496754) == 1) v49 = 0x70;
    announcer::node() = v49;
    return ret(v49);
}
DECOMP_PORT(00249300, 0)

// AnnounceNode112Say
static void decomp_00249410(void) {
    Frame frame(0x120);
    int32_t v66;
    int32_t driver = call(f_001BBEE8, 0x249444, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x249458, driver);
    int32_t v23 = frame.sp + 0x60;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x249470, v23, 0, 0x20);
    i32(frame.sp + 0x64) = 0x1452;
    i32(frame.sp + 0x60) = 0xE74;
    call(f_003A5FD0, 0x24948C, frame.sp + 0x80, 0, 0x20);
    int32_t v39 = call(f_00267A50, 0x249494, v24);
    i32(frame.sp + 0x88) = 0x1452;
    i32(frame.sp + 0x80) = v39;
    i32(frame.sp + 0x84) = 0xE75;
    call(f_003A5FD0, 0x2494B4, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA0) = call(f_00267A50, 0x2494BC, v24);
    i32(frame.sp + 0xA4) = 0xE76;
    int32_t v55 = frame.sp;
    i32(frame.sp + 0xA8) = 0x1452;
    for (;;) {
        uint64_t v60 = u64(v23 + 8);
        uint64_t v61 = u64(v23 + 0x10);
        uint64_t v62 = u64(v23 + 0x18);
        u64(v55) = u64(v23);
        u64(v55 + 8) = v60;
        u64(v55 + 0x10) = v61;
        u64(v55 + 0x18) = v62;
        v23 += 0x20;
        v55 += 0x20;
        if (v23 == frame.sp + 0xC0) {
            if (announcer::uses_copy() == 0) {
                v66 = 0x3D7220;
            } else {
                v66 = 0x4A15A8;
            }
            uint64_t v68 = u64(v66 + 8);
            uint64_t v69 = u64(v66 + 0x10);
            u64(frame.sp + 0x60) = u64(v66);
            u64(frame.sp + 0x68) = v68;
            u64(frame.sp + 0x70) = v69;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x2495A8, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x65;
            return ret(0x65);
        }
    }
}
DECOMP_PORT(00249410, 0)

// AnnounceNode114Say
static void decomp_002495E0(void) {
    Frame frame(0x120);
    int32_t v66;
    int32_t driver = call(f_001BBEE8, 0x249614, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x249628, driver);
    int32_t v23 = frame.sp + 0x60;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x249640, v23, 0, 0x20);
    int32_t v32 = call(f_00267A30, 0x249648, v24);
    i32(frame.sp + 0x68) = 0x1452;
    i32(frame.sp + 0x60) = v32;
    i32(frame.sp + 0x64) = 0xE77;
    call(f_003A5FD0, 0x249668, frame.sp + 0x80, 0, 0x20);
    int32_t v43 = call(f_00267A50, 0x249670, v24);
    i32(frame.sp + 0x88) = 0x1452;
    i32(frame.sp + 0x80) = v43;
    i32(frame.sp + 0x84) = 0xE78;
    call(f_003A5FD0, 0x249694, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA4) = 0x1452;
    i32(frame.sp + 0xA0) = 0xE79;
    int32_t v55 = frame.sp;
    for (;;) {
        uint64_t v60 = u64(v23 + 8);
        uint64_t v61 = u64(v23 + 0x10);
        uint64_t v62 = u64(v23 + 0x18);
        u64(v55) = u64(v23);
        u64(v55 + 8) = v60;
        u64(v55 + 0x10) = v61;
        u64(v55 + 0x18) = v62;
        v23 += 0x20;
        v55 += 0x20;
        if (v23 == frame.sp + 0xC0) {
            if (announcer::uses_copy() == 0) {
                v66 = 0x3D7220;
            } else {
                v66 = 0x4A15A8;
            }
            uint64_t v68 = u64(v66 + 8);
            uint64_t v69 = u64(v66 + 0x10);
            u64(frame.sp + 0x60) = u64(v66);
            u64(frame.sp + 0x68) = v68;
            u64(frame.sp + 0x70) = v69;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x249778, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x65;
            return ret(0x65);
        }
    }
}
DECOMP_PORT(002495E0, 0)

// AnnounceNode115Check
static void decomp_002497B0(void) {
    Frame frame(0x40);
    int32_t v35;
    int32_t v42;
    int32_t v9 = announcer_facts::car();
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x2497E4, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver = call(f_001BBEE8, 0x249800, v9);
    int32_t v25 = call_at(i32(i32(driver) + 0x1C), 0x249814, driver);
    int32_t v28 = i32(v25 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v35 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x24982C, 0x496750);
        announcer::has_eve_drivers() = 1;
        v35 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v35 <= 0) {
        v42 = 0;
    } else {
        int32_t v39 = i * 0x10;
        for (;;) {
            v42 = i;
            if (i32(v39 + 0x496750) == v28) break;
            ++i;
            v39 = i * 0x10;
            if (i >= v35) {
                v42 = 0;
                break;
            }
        }
    }
    int32_t v49 = 0x74;
    if (i32(v42 * 0x10 + 0x496754) >= 6) v49 = 0x75;
    announcer::node() = v49;
    return ret(v49);
}
DECOMP_PORT(002497B0, 0)

// AnnounceNode116Say
static void decomp_002498C0(void) {
    Frame frame(0x1E0);
    int32_t v83;
    int32_t driver = call(f_001BBEE8, 0x2498F4, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x249908, driver);
    int32_t v23 = frame.sp + 0xC0;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x249920, v23, 0, 0x20);
    int32_t v32 = call(f_00267A30, 0x249928, v24);
    i32(frame.sp + 0xC8) = 0x1452;
    i32(frame.sp + 0xC0) = v32;
    i32(frame.sp + 0xC4) = 0xE7A;
    call(f_003A5FD0, 0x24994C, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE4) = 0x1452;
    i32(frame.sp + 0xE0) = 0xE7B;
    call(f_003A5FD0, 0x249968, frame.sp + 0x100, 0, 0x20);
    i32(frame.sp + 0x104) = 0x1452;
    i32(frame.sp + 0x100) = 0xE7C;
    call(f_003A5FD0, 0x249984, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0xE7D;
    call(f_003A5FD0, 0x2499A0, frame.sp + 0x140, 0, 0x20);
    i32(frame.sp + 0x144) = 0x1452;
    i32(frame.sp + 0x140) = 0xE7E;
    call(f_003A5FD0, 0x2499BC, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x164) = 0x1452;
    i32(frame.sp + 0x160) = 0xE7F;
    int32_t v72 = frame.sp;
    for (;;) {
        uint64_t v77 = u64(v23 + 8);
        uint64_t v78 = u64(v23 + 0x10);
        uint64_t v79 = u64(v23 + 0x18);
        u64(v72) = u64(v23);
        u64(v72 + 8) = v77;
        u64(v72 + 0x10) = v78;
        u64(v72 + 0x18) = v79;
        v23 += 0x20;
        v72 += 0x20;
        if (v23 == frame.sp + 0x180) {
            if (announcer::uses_copy() == 0) {
                v83 = 0x3D7220;
            } else {
                v83 = 0x4A15A8;
            }
            uint64_t v85 = u64(v83 + 8);
            uint64_t v86 = u64(v83 + 0x10);
            u64(frame.sp + 0xC0) = u64(v83);
            u64(frame.sp + 0xC8) = v85;
            u64(frame.sp + 0xD0) = v86;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                announcer::spoke() = call(f_0023ECC0, 0x249AA0, frame.sp, 6, frame.sp + 0x100);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x65;
            return ret(0x65);
        }
    }
}
DECOMP_PORT(002498C0, 0)

// AnnounceNode118Say
static void decomp_00249AD8(void) {
    Frame frame(0x1A0);
    int32_t v80;
    int32_t driver = call(f_001BBEE8, 0x249B0C, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x249B20, driver);
    int32_t v23 = frame.sp + 0xA0;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x249B38, v23, 0, 0x20);
    int32_t v32 = call(f_00267A30, 0x249B40, v24);
    i32(frame.sp + 0xA8) = 0x1452;
    i32(frame.sp + 0xA0) = v32;
    i32(frame.sp + 0xA4) = 0xE80;
    call(f_003A5FD0, 0x249B60, frame.sp + 0xC0, 0, 0x20);
    int32_t v43 = call(f_00267A50, 0x249B68, v24);
    i32(frame.sp + 0xC8) = 0x1452;
    i32(frame.sp + 0xC0) = v43;
    i32(frame.sp + 0xC4) = 0xE81;
    call(f_003A5FD0, 0x249B8C, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE4) = 0x1452;
    i32(frame.sp + 0xE0) = 0xE82;
    call(f_003A5FD0, 0x249BA8, frame.sp + 0x100, 0, 0x20);
    i32(frame.sp + 0x104) = 0x1452;
    i32(frame.sp + 0x100) = 0xE83;
    call(f_003A5FD0, 0x249BC4, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0xE84;
    int32_t v69 = frame.sp;
    for (;;) {
        uint64_t v74 = u64(v23 + 8);
        uint64_t v75 = u64(v23 + 0x10);
        uint64_t v76 = u64(v23 + 0x18);
        u64(v69) = u64(v23);
        u64(v69 + 8) = v74;
        u64(v69 + 0x10) = v75;
        u64(v69 + 0x18) = v76;
        v23 += 0x20;
        v69 += 0x20;
        if (v23 == frame.sp + 0x140) {
            if (announcer::uses_copy() == 0) {
                v80 = 0x3D7220;
            } else {
                v80 = 0x4A15A8;
            }
            uint64_t v82 = u64(v80 + 8);
            uint64_t v83 = u64(v80 + 0x10);
            u64(frame.sp + 0xA0) = u64(v80);
            u64(frame.sp + 0xA8) = v82;
            u64(frame.sp + 0xB0) = v83;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x249CA8, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x65;
            return ret(0x65);
        }
    }
}
DECOMP_PORT(00249AD8, 0)

// AnnounceNode119Check
static void decomp_00249CE0(void) {
    Frame frame(0x40);
    int32_t v35;
    int32_t v42;
    int32_t v9 = announcer_facts::car();
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x249D14, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver = call(f_001BBEE8, 0x249D30, v9);
    int32_t v25 = call_at(i32(i32(driver) + 0x1C), 0x249D44, driver);
    int32_t v28 = i32(v25 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v35 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x249D5C, 0x496750);
        announcer::has_eve_drivers() = 1;
        v35 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v35 <= 0) {
        v42 = 0;
    } else {
        int32_t v39 = i * 0x10;
        for (;;) {
            v42 = i;
            if (i32(v39 + 0x496750) == v28) break;
            ++i;
            v39 = i * 0x10;
            if (i >= v35) {
                v42 = 0;
                break;
            }
        }
    }
    int32_t v47 = i32(v42 * 0x10 + 0x496754);
    int32_t v53 = call(f_00120DD8, 0x249DC4, kKeep, v35, 0x496754) * 3;
    int32_t v59 = 0x79;
    if (v47 >= (-1 < v53 ? v53 : v53 + 3) >> 2) v59 = 0x78;
    announcer::node() = v59;
    return ret(v59);
}
DECOMP_PORT(00249CE0, 0)

// AnnounceNode120Say
static void decomp_00249E10(void) {
    Frame frame(0x1E0);
    int32_t v88;
    int32_t driver = call(f_001BBEE8, 0x249E44, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x249E58, driver);
    int32_t v23 = frame.sp + 0xC0;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x249E70, v23, 0, 0x20);
    int32_t v32 = call(f_00267A50, 0x249E78, v24);
    i32(frame.sp + 0xC8) = 0x1452;
    i32(frame.sp + 0xC0) = v32;
    i32(frame.sp + 0xC4) = 0xE85;
    call(f_003A5FD0, 0x249E98, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE4) = 0x1452;
    i32(frame.sp + 0xE0) = 0xE86;
    call(f_003A5FD0, 0x249EB4, frame.sp + 0x100, 0, 0x20);
    i32(frame.sp + 0x100) = 0xE88;
    int32_t v52 = call(f_00267A50, 0x249EC8, v24);
    i32(frame.sp + 0x10C) = 0x1452;
    i32(frame.sp + 0x104) = v52;
    i32(frame.sp + 0x108) = 0xE89;
    call(f_003A5FD0, 0x249EE8, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0xE8A;
    call(f_003A5FD0, 0x249F04, frame.sp + 0x140, 0, 0x20);
    i32(frame.sp + 0x144) = 0x1452;
    i32(frame.sp + 0x140) = 0xE8B;
    call(f_003A5FD0, 0x249F20, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x164) = 0x1452;
    i32(frame.sp + 0x160) = 0xE8C;
    int32_t v77 = frame.sp;
    for (;;) {
        uint64_t v82 = u64(v23 + 8);
        uint64_t v83 = u64(v23 + 0x10);
        uint64_t v84 = u64(v23 + 0x18);
        u64(v77) = u64(v23);
        u64(v77 + 8) = v82;
        u64(v77 + 0x10) = v83;
        u64(v77 + 0x18) = v84;
        v23 += 0x20;
        v77 += 0x20;
        if (v23 == frame.sp + 0x180) {
            if (announcer::uses_copy() == 0) {
                v88 = 0x3D7220;
            } else {
                v88 = 0x4A15A8;
            }
            uint64_t v90 = u64(v88 + 8);
            uint64_t v91 = u64(v88 + 0x10);
            u64(frame.sp + 0xC0) = u64(v88);
            u64(frame.sp + 0xC8) = v90;
            u64(frame.sp + 0xD0) = v91;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                announcer::spoke() = call(f_0023ECC0, 0x24A004, frame.sp, 6, frame.sp + 0x100);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x65;
            return ret(0x65);
        }
    }
}
DECOMP_PORT(00249E10, 0)

// AnnounceNode121Check
static void decomp_0024A040(void) {
    Frame frame(0x270);
    int32_t v4;
    int32_t v6;
    int32_t v38;
    int32_t v44;
    int32_t v51;
    int32_t i;
    int32_t v26;
    int32_t v28;
    int32_t driver;
    v4 = 0;
    v6 = 0;
L24A104:
    for (;;) {
        if (v6 >= call(f_00120C50, 0x24A10C) || v4 != 0) {
            v51 = 0x7A;
            if (v4 == 0) v51 = 0x65;
            announcer::node() = v51;
            return ret(v51);
        }
        i = 0;
        call(f_00120D40, 0x24A088, i32(0x4A0CAC), frame.sp);
        v26 = v6 + 1;
        if (v4 < i32(frame.sp + 0x1E0)) {
            v28 = i * 0x10;
            for (;;) {
                driver = call(f_001BBEE8, 0x24A0AC, announcer_facts::car());
                v38 = call_at(i32(i32(driver) + 0x1C), 0x24A0C0, driver);
                v44 = i32(frame.sp + 0x1E0);
                if (i32(frame.sp + v28) == i32(v38 + 0x248)) {
                    v4 = i32(frame.sp + v28 + 4) == 1 ? 1 : v4;
                    break;
                }
                ++i;
                v28 = i * 0x10;
                if (i >= v44) {
                    v6 = v26;
                    goto L24A104;
                }
            }
        }
        v6 = v26;
    }
}
DECOMP_PORT(0024A040, 0)

// AnnounceNode195Say
static void decomp_0024A158(void) {
    Frame frame(0xC0);
    int32_t v41;
    int32_t driver = call(f_001BBEE8, 0x24A17C, announcer::event_other_car());
    int32_t v16 = call_at(i32(i32(driver) + 0x1C), 0x24A190, driver);
    int32_t v19 = i32(v16 + 0x248);
    call(f_003A5FD0, 0x24A1A4, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = 0xF16;
    i32(frame.sp + 0x24) = call(f_00267A50, 0x24A1B4, v19);
    i32(frame.sp + 0x28) = 0xF17;
    i32(frame.sp + 0x2C) = 0x1452;
    int32_t v34 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v34 == 0) {
        v41 = 0x3D7220;
    } else {
        v41 = 0x4A15A8;
    }
    uint64_t v43 = u64(v41 + 8);
    uint64_t v44 = u64(v41 + 0x10);
    u64(frame.sp + 0x20) = u64(v41);
    u64(frame.sp + 0x28) = v43;
    u64(frame.sp + 0x30) = v44;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x24A2A4, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x2F;
    return ret(0x2F);
}
DECOMP_PORT(0024A158, 0)

// AnnounceNode196Say
static void decomp_0024A2D8(void) {
    Frame frame(0x160);
    int32_t v82;
    int32_t driver = call(f_001BBEE8, 0x24A30C, announcer::event_other_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x24A320, driver);
    int32_t v23 = frame.sp + 0x80;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x24A338, v23, 0, 0x20);
    i32(frame.sp + 0x80) = 0xF28;
    int32_t v33 = call(f_00267A40, 0x24A348, v24);
    i32(frame.sp + 0x8C) = 0x1452;
    i32(frame.sp + 0x84) = v33;
    i32(frame.sp + 0x88) = 0xF29;
    call(f_003A5FD0, 0x24A368, frame.sp + 0xA0, 0, 0x20);
    int32_t v44 = call(f_00267A50, 0x24A370, v24);
    i32(frame.sp + 0xA8) = 0x1452;
    i32(frame.sp + 0xA0) = v44;
    i32(frame.sp + 0xA4) = 0xF1E;
    call(f_003A5FD0, 0x24A390, frame.sp + 0xC0, 0, 0x20);
    i32(frame.sp + 0xC0) = 0xF21;
    int32_t v56 = call(f_00267A20, 0x24A3A0, v24);
    i32(frame.sp + 0xC8) = 0x1452;
    i32(frame.sp + 0xC4) = v56;
    call(f_003A5FD0, 0x24A3B8, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE0) = call(f_00267A50, 0x24A3C0, v24);
    i32(frame.sp + 0xE4) = 0xF22;
    int32_t v71 = frame.sp;
    i32(frame.sp + 0xE8) = 0x1452;
    for (;;) {
        uint64_t v76 = u64(v23 + 8);
        uint64_t v77 = u64(v23 + 0x10);
        uint64_t v78 = u64(v23 + 0x18);
        u64(v71) = u64(v23);
        u64(v71 + 8) = v76;
        u64(v71 + 0x10) = v77;
        u64(v71 + 0x18) = v78;
        v23 += 0x20;
        v71 += 0x20;
        if (v23 == frame.sp + 0x100) {
            if (announcer::uses_copy() == 0) {
                v82 = 0x3D7220;
            } else {
                v82 = 0x4A15A8;
            }
            uint64_t v84 = u64(v82 + 8);
            uint64_t v85 = u64(v82 + 0x10);
            u64(frame.sp + 0x80) = u64(v82);
            u64(frame.sp + 0x88) = v84;
            u64(frame.sp + 0x90) = v85;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xC0) = u64(frame.sp + 0x80);
                u64(frame.sp + 0xC8) = u64(frame.sp + 0x88);
                u64(frame.sp + 0xD0) = u64(frame.sp + 0x90);
                announcer::spoke() = call(f_0023ECC0, 0x24A4AC, frame.sp, 4, frame.sp + 0xC0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x2D;
            return ret(0x2D);
        }
    }
}
DECOMP_PORT(0024A2D8, 0)

// AnnounceNode197Say
static void decomp_0024A4E8(void) {
    Frame frame(0x120);
    int32_t v78;
    int32_t v17;
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        int32_t driver = call(f_001BBEE8, 0x24A544, announcer::event_car());
        int32_t v28 = call_at(i32(i32(driver) + 0x1C), 0x24A558, driver);
        int32_t v31 = frame.sp + 0x60;
        int32_t v32 = i32(v28 + 0x248);
        call(f_003A5FD0, 0x24A570, v31, 0, 0x20);
        int32_t v40 = call(f_00267A50, 0x24A578, v32);
        i32(frame.sp + 0x68) = 0x1452;
        i32(frame.sp + 0x60) = v40;
        i32(frame.sp + 0x64) = 0xF31;
        call(f_003A5FD0, 0x24A598, frame.sp + 0x80, 0, 0x20);
        int32_t v51 = call(f_00267A50, 0x24A5A0, v32);
        i32(frame.sp + 0x88) = 0x1452;
        i32(frame.sp + 0x80) = v51;
        i32(frame.sp + 0x84) = 0xF32;
        call(f_003A5FD0, 0x24A5C0, frame.sp + 0xA0, 0, 0x20);
        i32(frame.sp + 0xA0) = call(f_00267A50, 0x24A5C8, v32);
        i32(frame.sp + 0xA4) = 0xF2E;
        int32_t v67 = frame.sp;
        i32(frame.sp + 0xA8) = 0x1452;
        for (;;) {
            uint64_t v72 = u64(v31 + 8);
            uint64_t v73 = u64(v31 + 0x10);
            uint64_t v74 = u64(v31 + 0x18);
            u64(v67) = u64(v31);
            u64(v67 + 8) = v72;
            u64(v67 + 0x10) = v73;
            u64(v67 + 0x18) = v74;
            v31 += 0x20;
            v67 += 0x20;
            if (v31 == frame.sp + 0xC0) {
                if (announcer::uses_copy() == 0) {
                    v78 = 0x3D7220;
                } else {
                    v78 = 0x4A15A8;
                }
                uint64_t v80 = u64(v78 + 8);
                uint64_t v81 = u64(v78 + 0x10);
                u64(frame.sp + 0x60) = u64(v78);
                u64(frame.sp + 0x68) = v80;
                u64(frame.sp + 0x70) = v81;
                v17 = 0x38;
                if (announcer::spoke() != 0) break;
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x24A6B4, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
                v17 = 0x38;
                break;
            }
        }
    } else {
        v17 = 0x45;
    }
    announcer::node() = v17;
    return ret(v17);
}
DECOMP_PORT(0024A4E8, 0)

// AnnounceNode198Say
static void decomp_0024A6F0(void) {
    Frame frame(0xE0);
    int32_t v17;
    int32_t v62;
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        int32_t driver = call(f_001BBEE8, 0x24A748, announcer::event_car());
        int32_t v27 = call_at(i32(i32(driver) + 0x1C), 0x24A75C, driver);
        int32_t v36 = i32(v27 + 0x248);
        int32_t v39 = u8(announcer::car_places() + announcer_facts::car());
        call(f_003A5FD0, 0x24A788, frame.sp + 0x20, 0, 0x20);
        i32(frame.sp + 0x20) = call(f_00267A50, 0x24A790, v36);
        i32(frame.sp + 0x24) = 0xF38;
        i32(frame.sp + 0x28) = call(f_002679E0, 0x24A7A4, v39);
        i32(frame.sp + 0x2C) = 0xF39;
        i32(frame.sp + 0x30) = 0x1452;
        int32_t v55 = announcer::uses_copy();
        u64(frame.sp) = u64(frame.sp + 0x20);
        u64(frame.sp + 8) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
        u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
        if (v55 == 0) {
            v62 = 0x3D7220;
        } else {
            v62 = 0x4A15A8;
        }
        uint64_t v64 = u64(v62 + 8);
        uint64_t v65 = u64(v62 + 0x10);
        u64(frame.sp + 0x20) = u64(v62);
        u64(frame.sp + 0x28) = v64;
        u64(frame.sp + 0x30) = v65;
        v17 = 0x38;
        if (announcer::spoke() == 0) {
            u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
            u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
            u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
            announcer::spoke() = call(f_0023ECC0, 0x24A894, frame.sp, 1, frame.sp + 0x60);
            announcer::event() = 0;
            announcer::walks_on() = 0;
            v17 = 0x38;
        }
    } else {
        v17 = 0x46;
    }
    announcer::node() = v17;
    return ret(v17);
}
DECOMP_PORT(0024A6F0, 0)

// AnnounceNode199Say
static void decomp_0024A8D0(void) {
    Frame frame(0x120);
    int32_t v66;
    int32_t v17;
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        int32_t driver = call(f_001BBEE8, 0x24A92C, announcer::event_car());
        int32_t v28 = call_at(i32(i32(driver) + 0x1C), 0x24A940, driver);
        int32_t v31 = i32(v28 + 0x248);
        call(f_003A5FD0, 0x24A954, frame.sp + 0x40, 0, 0x20);
        i32(frame.sp + 0x40) = call(f_00267A50, 0x24A95C, v31);
        i32(frame.sp + 0x44) = 0xF3C;
        i32(frame.sp + 0x48) = 0x1452;
        call(f_003A5FD0, 0x24A97C, frame.sp + 0x60, 0, 0x20);
        i32(frame.sp + 0x60) = call(f_00267A50, 0x24A984, v31);
        i32(frame.sp + 0x64) = 0xF3D;
        i32(frame.sp + 0x68) = 0x1452;
        int32_t v55 = announcer::uses_copy();
        u64(frame.sp) = u64(frame.sp + 0x40);
        u64(frame.sp + 8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
        u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
        u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
        u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
        u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
        u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
        if (v55 == 0) {
            v66 = 0x3D7220;
        } else {
            v66 = 0x4A15A8;
        }
        uint64_t v68 = u64(v66 + 8);
        uint64_t v69 = u64(v66 + 0x10);
        u64(frame.sp + 0x40) = u64(v66);
        u64(frame.sp + 0x48) = v68;
        u64(frame.sp + 0x50) = v69;
        v17 = 0x38;
        if (announcer::spoke() == 0) {
            u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
            u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
            u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
            announcer::spoke() = call(f_0023ECC0, 0x24AAB0, frame.sp, 2, frame.sp + 0xA0);
            announcer::event() = 0;
            announcer::walks_on() = 0;
            v17 = 0x38;
        }
    } else {
        v17 = 0x4F;
    }
    announcer::node() = v17;
    return ret(v17);
}
DECOMP_PORT(0024A8D0, 0)

// AnnounceNode200Check
static void decomp_0024AAF0(void) {
    Frame frame(0x60);
    int32_t v68;
    int32_t v71;
    int32_t v13;
    int32_t v78;
    int32_t i;
    int32_t v16;
    int32_t v82;
    int32_t v85;
    int32_t v105;
    int32_t v52;
    int32_t driver;
    if (announcer_facts::accident_kind() != 0xB) {
        if (i32(0x3D60D8) == 0) {
            v16 = announcer_facts::accident_other_car();
            if (call(f_00258080, 0x24AB54, v16) != 0 && (announcer::has_referee() == 0 || v16 != i32(0x3D7288) || !(announcer::race_time() - f32(0x3D728C) < 5.75f))) {
                v13 = 0x10C;
                announcer::node() = 0x10C;
            } else {
                if (announcer::race_type() != 0x4214) {
                    if (announcer::has_referee() == 0) {
                        if (announcer::laps_to_go() != 0) {
                            v52 = announcer_facts::accident_other_car();
                            if (announcer::has_eve_drivers() == 0) {
                                call(f_00120D10, 0x24AC38, 0x496750);
                                announcer::has_eve_drivers() = 1;
                            }
                            driver = call(f_001BBEE8, 0x24AC54, v52);
                            v68 = call_at(i32(i32(driver) + 0x1C), 0x24AC68, driver);
                            v71 = i32(v68 + 0x248);
                            if (announcer::has_eve_drivers() != 0) {
                                v78 = announcer::eve_driver_count();
                            } else {
                                call(f_00120D10, 0x24AC80, 0x496750);
                                announcer::has_eve_drivers() = 1;
                                v78 = announcer::eve_driver_count();
                            }
                            i = 0;
                            if (v78 <= 0) {
                                v85 = 0;
                            } else {
                                v82 = i * 0x10;
                                for (;;) {
                                    v85 = i;
                                    if (i32(v82 + 0x496750) == v71) break;
                                    ++i;
                                    v82 = i * 0x10;
                                    if (i >= v78) {
                                        v85 = 0;
                                        break;
                                    }
                                }
                            }
                            if (i32(v85 * 0x10 + 0x496754) == 1) {
                                v13 = 0xD7;
                                if (call(f_00120C50, 0x24ACF4, kKeep, v78, 0x496754) > 0) goto L24AD4C;
                            }
                            if (u8(announcer::car_places() + announcer_facts::accident_other_car()) != 1) {
                                v105 = announcer::lap_count();
                                v13 = 0x121;
                                if (announcer::laps_to_go() == (v105 + (int32_t)((uint32_t)v105 >> 0x1F)) >> 1) v13 = 0xFB;
                            } else {
                                v13 = 0xE2;
                            }
L24AD4C:
                            announcer::node() = v13;
                        } else {
                            v13 = 0xC9;
                            announcer::node() = 0xC9;
                        }
                    } else {
                        v13 = 0x191;
                        announcer::node() = 0x191;
                    }
                } else {
                    v13 = 0x3CF;
                    announcer::node() = 0x3CF;
                }
            }
        } else {
            v13 = 0xED;
            announcer::node() = 0xED;
        }
    } else {
        v13 = 0x115;
        announcer::node() = 0x115;
    }
    return ret(v13);
}
DECOMP_PORT(0024AAF0, 0)

// AnnounceNode206Check
static void decomp_0024AD70(void) {
    Frame frame(0x90);
    int32_t v64;
    int32_t v46;
    int32_t v52;
    int32_t i = 0;
    if (announcer::player_count() == 0) {
        v64 = 0xCF;
    } else {
        for (;;) {
            int32_t v21 = u8(i + 0x4A0CE8);
            if (announcer::has_eve_drivers() == 0) {
                call(f_00120D10, 0x24ADD8, 0x496750);
                announcer::has_eve_drivers() = 1;
            }
            int32_t driver = call(f_001BBEE8, 0x24ADE8, v21);
            int32_t v36 = call_at(i32(i32(driver) + 0x1C), 0x24ADFC, driver);
            int32_t v39 = i32(v36 + 0x248);
            if (announcer::has_eve_drivers() != 0) {
                v46 = announcer::eve_driver_count();
            } else {
                call(f_00120D10, 0x24AE14, 0x496750);
                announcer::has_eve_drivers() = 1;
                v46 = announcer::eve_driver_count();
            }
            int32_t j = 0;
            if (v46 <= 0) {
                v52 = 0;
            } else {
                int32_t v49 = j * 0x10;
                for (;;) {
                    v52 = j;
                    if (i32(v49 + 0x496750) == v39) break;
                    ++j;
                    v49 = j * 0x10;
                    if (j >= v46) {
                        v52 = 0;
                        break;
                    }
                }
            }
            int32_t v59 = announcer::player_count();
            if (i32(v52 * 0x10 + 0x496754) == 1) {
                v64 = 0xD4;
                if (call(f_00120C50, 0x24AEB0, kKeep, v46, 0x496754) > 0) break;
                v64 = 0xCF;
                break;
            }
            ++i;
            if (i >= v59) {
                v64 = 0xCF;
                break;
            }
        }
    }
    announcer::node() = v64;
    return ret(v64);
}
DECOMP_PORT(0024AD70, 0)

// AnnounceNode210Say
static void decomp_0024AEF0(void) {
    Frame frame(0x100);
    int32_t v26;
    int32_t v28;
    int32_t v54;
    int32_t v10 = announcer_facts::accident_car();
    if (u8(announcer::car_places() + v10) != 1) {
        int32_t driver2 = call(f_001BBEE8, 0x24AF58, v10);
        call_at(i32(i32(driver2) + 0x1C), 0x24AF6C, driver2);
        v26 = 0x40B4A0;
        v28 = frame.sp;
    } else {
        int32_t driver = call(f_001BBEE8, 0x24AF34, announcer_facts::accident_other_car());
        call_at(i32(i32(driver) + 0x1C), 0x24AF48, driver);
        v26 = 0x40B4A0;
        v28 = frame.sp;
    }
    int32_t v42 = v26 + 0x60;
    for (;;) {
        uint64_t v48 = u64(v26 + 8);
        uint64_t v49 = u64(v26 + 0x10);
        uint64_t v50 = u64(v26 + 0x18);
        u64(v28) = u64(v26);
        u64(v28 + 8) = v48;
        u64(v28 + 0x10) = v49;
        u64(v28 + 0x18) = v50;
        v26 += 0x20;
        v28 += 0x20;
        if (v26 == v42) {
            if (announcer::uses_copy() == 0) {
                v54 = 0x3D7220;
            } else {
                v54 = 0x4A15A8;
            }
            uint64_t v57 = u64(v54 + 8);
            uint64_t v58 = u64(v54 + 0x10);
            u64(frame.sp + 0x60) = u64(v54);
            u64(frame.sp + 0x68) = v57;
            u64(frame.sp + 0x70) = v58;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x24B0D0, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(0024AEF0, 0)

// AnnounceNode213Say
static void decomp_0024B108(void) {
    Frame frame(0x1B0);
    int32_t v41;
    int32_t v52;
    int32_t v71;
    int32_t v90;
    int32_t v98;
    int32_t v15 = announcer_facts::accident_car();
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x24B154, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver = call(f_001BBEE8, 0x24B170, v15);
    int32_t v31 = call_at(i32(i32(driver) + 0x1C), 0x24B184, driver);
    int32_t v34 = i32(v31 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v41 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x24B19C, 0x496750);
        announcer::has_eve_drivers() = 1;
        v41 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v41 <= 0) {
        v52 = 0;
    } else {
        int32_t v49 = i * 0x10;
        for (;;) {
            v52 = i;
            if (i32(v49 + 0x496750) == v34) break;
            ++i;
            v49 = i * 0x10;
            if (i >= v41) {
                v52 = 0;
                break;
            }
        }
    }
    if (i32(v52 * 0x10 + 0x496754) != 1) {
        int32_t driver3 = call(f_001BBEE8, 0x24B258, announcer_facts::accident_car());
        call_at(i32(i32(driver3) + 0x1C), 0x24B26C, driver3);
        v71 = 0x40B600;
    } else {
        int32_t driver2 = call(f_001BBEE8, 0x24B234, announcer_facts::accident_other_car());
        call_at(i32(i32(driver2) + 0x1C), 0x24B248, driver2);
        v71 = 0x40B600;
    }
    int32_t v84 = frame.sp;
    if ((v71 & 7) == 0) {
        int32_t v91 = v71 + 0xC0;
        for (;;) {
            uint64_t v93 = u64(v71 + 8);
            uint64_t v94 = u64(v71 + 0x10);
            uint64_t v95 = u64(v71 + 0x18);
            u64(v84) = u64(v71);
            u64(v84 + 8) = v93;
            u64(v84 + 0x10) = v94;
            u64(v84 + 0x18) = v95;
            v71 += 0x20;
            v84 += 0x20;
            if (v71 == v91) {
                v90 = announcer::uses_copy();
                break;
            }
        }
    } else {
        int32_t v85 = v71 + 0xC0;
        for (;;) {
            uint64_t v87 = u64(v71 + 8);
            uint64_t v88 = u64(v71 + 0x10);
            uint64_t v89 = u64(v71 + 0x18);
            u64(v84) = u64(v71);
            u64(v84 + 8) = v87;
            u64(v84 + 0x10) = v88;
            u64(v84 + 0x18) = v89;
            v71 += 0x20;
            v84 += 0x20;
            if (v71 == v85) {
                v90 = announcer::uses_copy();
                break;
            }
        }
    }
    if (v90 == 0) {
        v98 = 0x3D7220;
    } else {
        v98 = 0x4A15A8;
    }
    uint64_t v101 = u64(v98 + 8);
    uint64_t v102 = u64(v98 + 0x10);
    u64(frame.sp + 0xC0) = u64(v98);
    u64(frame.sp + 0xC8) = v101;
    u64(frame.sp + 0xD0) = v102;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
        u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
        u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
        announcer::spoke() = call(f_0023ECC0, 0x24B3AC, frame.sp, 6, frame.sp + 0x100);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(0024B108, 0)

// AnnounceNode218Check
static void decomp_0024B3F0(void) {
    Frame frame(0x90);
    int32_t v67;
    int32_t i;
    int32_t v21;
    int32_t driver;
    int32_t v36;
    int32_t v39;
    int32_t v46;
    int32_t j;
    int32_t v49;
    int32_t v52;
    int32_t v59;
    i = 0;
    if (announcer::player_count() != 0) {
        for (;;) {
            v21 = u8(i + 0x4A0CE8);
            if (announcer::has_eve_drivers() == 0) {
                call(f_00120D10, 0x24B458, 0x496750);
                announcer::has_eve_drivers() = 1;
            }
            driver = call(f_001BBEE8, 0x24B468, v21);
            v36 = call_at(i32(i32(driver) + 0x1C), 0x24B47C, driver);
            v39 = i32(v36 + 0x248);
            if (announcer::has_eve_drivers() != 0) {
                v46 = announcer::eve_driver_count();
            } else {
                call(f_00120D10, 0x24B494, 0x496750);
                announcer::has_eve_drivers() = 1;
                v46 = announcer::eve_driver_count();
            }
            j = 0;
            if (v46 <= 0) {
                v52 = 0;
            } else {
                v49 = j * 0x10;
                for (;;) {
                    v52 = j;
                    if (i32(v49 + 0x496750) == v39) break;
                    ++j;
                    v49 = j * 0x10;
                    if (j >= v46) {
                        v52 = 0;
                        break;
                    }
                }
            }
            v59 = announcer::player_count();
            if (i32(v52 * 0x10 + 0x496754) == 1) {
                v67 = 0xDF;
                goto L24B52C;
            }
            ++i;
            if (i >= v59) break;
        }
    }
    v67 = 0xDB;
L24B52C:
    announcer::node() = v67;
    return ret(v67);
}
DECOMP_PORT(0024B3F0, 0)

// AnnounceNode223Say
static void decomp_0024B560(void) {
    Frame frame(0x110);
    int32_t v91;
    int32_t v41;
    int32_t v44;
    int32_t v52;
    int32_t v60;
    int32_t v15 = announcer_facts::accident_car();
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x24B5AC, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver = call(f_001BBEE8, 0x24B5C8, v15);
    int32_t v31 = call_at(i32(i32(driver) + 0x1C), 0x24B5DC, driver);
    int32_t v34 = i32(v31 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v41 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x24B5F4, 0x496750);
        announcer::has_eve_drivers() = 1;
        v41 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v41 <= 0) {
        v44 = frame.sp + 0x20;
        v52 = 0;
    } else {
        v44 = frame.sp + 0x20;
        int32_t v49 = i * 0x10;
        for (;;) {
            v52 = i;
            if (i32(v49 + 0x496750) == v34) break;
            ++i;
            v49 = i * 0x10;
            if (i >= v41) {
                v52 = 0;
                break;
            }
        }
    }
    if (i32(v52 * 0x10 + 0x496754) != 1) {
        v60 = announcer_facts::accident_car();
    } else {
        v60 = announcer_facts::accident_other_car();
    }
    int32_t driver2 = call(f_001BBEE8, 0x24B698, v60);
    int32_t v68 = call_at(i32(i32(driver2) + 0x1C), 0x24B6AC, driver2);
    int32_t v71 = i32(v68 + 0x248);
    call(f_003A5FD0, 0x24B6C0, v44, 0, 0x20);
    i32(frame.sp + 0x20) = call(f_00267A30, 0x24B6C8, v71);
    i32(frame.sp + 0x24) = 0xF70;
    i32(frame.sp + 0x28) = 0x1452;
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (announcer::uses_copy() == 0) {
        v91 = 0x3D7220;
    } else {
        v91 = 0x4A15A8;
    }
    uint64_t v94 = u64(v91 + 8);
    uint64_t v95 = u64(v91 + 0x10);
    u64(frame.sp + 0x20) = u64(v91);
    u64(frame.sp + 0x28) = v94;
    u64(frame.sp + 0x30) = v95;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x24B7B4, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(0024B560, 0)

// AnnounceNode230Check
static void decomp_0024B7F8(void) {
    Frame frame(0x90);
    int32_t v64;
    int32_t v46;
    int32_t v52;
    int32_t i = 0;
    if (announcer::player_count() == 0) {
        v64 = 0xE7;
    } else {
        for (;;) {
            int32_t v21 = u8(i + 0x4A0CE8);
            if (announcer::has_eve_drivers() == 0) {
                call(f_00120D10, 0x24B860, 0x496750);
                announcer::has_eve_drivers() = 1;
            }
            int32_t driver = call(f_001BBEE8, 0x24B870, v21);
            int32_t v36 = call_at(i32(i32(driver) + 0x1C), 0x24B884, driver);
            int32_t v39 = i32(v36 + 0x248);
            if (announcer::has_eve_drivers() != 0) {
                v46 = announcer::eve_driver_count();
            } else {
                call(f_00120D10, 0x24B89C, 0x496750);
                announcer::has_eve_drivers() = 1;
                v46 = announcer::eve_driver_count();
            }
            int32_t j = 0;
            if (v46 <= 0) {
                v52 = 0;
            } else {
                int32_t v49 = j * 0x10;
                for (;;) {
                    v52 = j;
                    if (i32(v49 + 0x496750) == v39) break;
                    ++j;
                    v49 = j * 0x10;
                    if (j >= v46) {
                        v52 = 0;
                        break;
                    }
                }
            }
            int32_t v59 = announcer::player_count();
            if (i32(v52 * 0x10 + 0x496754) == 1) {
                v64 = 0xEB;
                if (call(f_00120C50, 0x24B938, kKeep, v46, 0x496754) > 0) break;
                v64 = 0xE7;
                break;
            }
            ++i;
            if (i >= v59) {
                v64 = 0xE7;
                break;
            }
        }
    }
    announcer::node() = v64;
    return ret(v64);
}
DECOMP_PORT(0024B7F8, 0)

// AnnounceNode232Say
static void decomp_0024B978(void) {
    Frame frame(0xC0);
    int32_t v47;
    int32_t v8 = announcer_facts::accident_car();
    if (u8(announcer::car_places() + v8) != 1) {
        int32_t driver2 = call(f_001BBEE8, 0x24B9D8, v8);
        call_at(i32(i32(driver2) + 0x1C), 0x24B9EC, driver2);
    } else {
        int32_t driver = call(f_001BBEE8, 0x24B9B4, announcer_facts::accident_other_car());
        call_at(i32(i32(driver) + 0x1C), 0x24B9C8, driver);
    }
    int32_t v36 = announcer::uses_copy();
    uint64_t v39 = u64(0x40B7C8);
    uint64_t v40 = u64(0x40B7D0);
    u64(frame.sp) = u64(0x40B7C0);
    u64(frame.sp + 8) = v39;
    u64(frame.sp + 0x10) = v40;
    uint64_t v42 = u64(0x40B7E0);
    uint64_t v43 = u64(0x40B7E8);
    u64(frame.sp + 0x18) = u64(0x40B7D8);
    u64(frame.sp + 0x20) = v42;
    u64(frame.sp + 0x28) = v43;
    uint64_t v45 = u64(0x40B7F8);
    u64(frame.sp + 0x30) = u64(0x40B7F0);
    u64(frame.sp + 0x38) = v45;
    if (v36 == 0) {
        v47 = 0x3D7220;
    } else {
        v47 = 0x4A15A8;
    }
    uint64_t v50 = u64(v47 + 8);
    uint64_t v51 = u64(v47 + 0x10);
    u64(frame.sp + 0x40) = u64(v47);
    u64(frame.sp + 0x48) = v50;
    u64(frame.sp + 0x50) = v51;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x24BB14, frame.sp, 2, frame.sp + 0x80);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(0024B978, 0)

// AnnounceNode234Say
static void decomp_0024BB48(void) {
    Frame frame(0xA0);
    int32_t v43;
    int32_t v8 = announcer_facts::accident_car();
    if (u8(announcer::car_places() + v8) != 1) {
        int32_t driver2 = call(f_001BBEE8, 0x24BBA8, v8);
        call_at(i32(i32(driver2) + 0x1C), 0x24BBBC, driver2);
    } else {
        int32_t driver = call(f_001BBEE8, 0x24BB84, announcer_facts::accident_other_car());
        call_at(i32(i32(driver) + 0x1C), 0x24BB98, driver);
    }
    int32_t v36 = announcer::uses_copy();
    uint64_t v39 = u64(0x40B888);
    uint64_t v40 = u64(0x40B890);
    u64(frame.sp) = u64(0x40B880);
    u64(frame.sp + 8) = v39;
    u64(frame.sp + 0x10) = v40;
    u64(frame.sp + 0x18) = u64(0x40B898);
    if (v36 == 0) {
        v43 = 0x3D7220;
    } else {
        v43 = 0x4A15A8;
    }
    uint64_t v46 = u64(v43 + 8);
    uint64_t v47 = u64(v43 + 0x10);
    u64(frame.sp + 0x20) = u64(v43);
    u64(frame.sp + 0x28) = v46;
    u64(frame.sp + 0x30) = v47;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x24BCA4, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(0024BB48, 0)

// AnnounceNode242Say
static void decomp_0024BCD8(void) {
    Frame frame(0x120);
    int32_t v66;
    int32_t driver = call(f_001BBEE8, 0x24BD0C, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x24BD20, driver);
    int32_t v23 = frame.sp + 0x60;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x24BD38, v23, 0, 0x20);
    i32(frame.sp + 0x64) = 0x1452;
    i32(frame.sp + 0x60) = 0xF93;
    call(f_003A5FD0, 0x24BD54, frame.sp + 0x80, 0, 0x20);
    int32_t v39 = call(f_00267A50, 0x24BD5C, v24);
    i32(frame.sp + 0x88) = 0x1452;
    i32(frame.sp + 0x80) = v39;
    i32(frame.sp + 0x84) = 0xF97;
    call(f_003A5FD0, 0x24BD7C, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA0) = call(f_00267A50, 0x24BD84, v24);
    i32(frame.sp + 0xA4) = 0xF98;
    int32_t v55 = frame.sp;
    i32(frame.sp + 0xA8) = 0x1452;
    for (;;) {
        uint64_t v60 = u64(v23 + 8);
        uint64_t v61 = u64(v23 + 0x10);
        uint64_t v62 = u64(v23 + 0x18);
        u64(v55) = u64(v23);
        u64(v55 + 8) = v60;
        u64(v55 + 0x10) = v61;
        u64(v55 + 0x18) = v62;
        v23 += 0x20;
        v55 += 0x20;
        if (v23 == frame.sp + 0xC0) {
            if (announcer::uses_copy() == 0) {
                v66 = 0x3D7220;
            } else {
                v66 = 0x4A15A8;
            }
            uint64_t v68 = u64(v66 + 8);
            uint64_t v69 = u64(v66 + 0x10);
            u64(frame.sp + 0x60) = u64(v66);
            u64(frame.sp + 0x68) = v68;
            u64(frame.sp + 0x70) = v69;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x24BE70, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(0024BCD8, 0)

// AnnounceNode255Check
static void decomp_0024BEA8(void) {
    Frame frame(0x90);
    int32_t v64;
    int32_t v46;
    int32_t v52;
    int32_t i = 0;
    if (announcer::player_count() == 0) {
        v64 = 0x100;
    } else {
        for (;;) {
            int32_t v21 = u8(i + 0x4A0CE8);
            if (announcer::has_eve_drivers() == 0) {
                call(f_00120D10, 0x24BF10, 0x496750);
                announcer::has_eve_drivers() = 1;
            }
            int32_t driver = call(f_001BBEE8, 0x24BF20, v21);
            int32_t v36 = call_at(i32(i32(driver) + 0x1C), 0x24BF34, driver);
            int32_t v39 = i32(v36 + 0x248);
            if (announcer::has_eve_drivers() != 0) {
                v46 = announcer::eve_driver_count();
            } else {
                call(f_00120D10, 0x24BF4C, 0x496750);
                announcer::has_eve_drivers() = 1;
                v46 = announcer::eve_driver_count();
            }
            int32_t j = 0;
            if (v46 <= 0) {
                v52 = 0;
            } else {
                int32_t v49 = j * 0x10;
                for (;;) {
                    v52 = j;
                    if (i32(v49 + 0x496750) == v39) break;
                    ++j;
                    v49 = j * 0x10;
                    if (j >= v46) {
                        v52 = 0;
                        break;
                    }
                }
            }
            int32_t v59 = announcer::player_count();
            if (i32(v52 * 0x10 + 0x496754) == 1) {
                v64 = 0x105;
                if (call(f_00120C50, 0x24BFE8, kKeep, v46, 0x496754) > 0) break;
                v64 = 0x100;
                break;
            }
            ++i;
            if (i >= v59) {
                v64 = 0x100;
                break;
            }
        }
    }
    announcer::node() = v64;
    return ret(v64);
}
DECOMP_PORT(0024BEA8, 0)

// AnnounceNode259Say
static void decomp_0024C028(void) {
    Frame frame(0x110);
    int32_t v56;
    int32_t driver = call(f_001BBEE8, 0x24C054, announcer::event_car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x24C068, driver);
    int32_t v21 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x24C07C, frame.sp + 0x40, 0, 0x20);
    i32(frame.sp + 0x40) = 0xFC3;
    i32(frame.sp + 0x44) = call(f_00267A20, 0x24C08C, v21);
    i32(frame.sp + 0x48) = 0x1452;
    call(f_003A5FD0, 0x24C0A4, frame.sp + 0x60, 0, 0x20);
    i32(frame.sp + 0x60) = call(f_00267A50, 0x24C0AC, v21);
    i32(frame.sp + 0x64) = 0xFC8;
    i32(frame.sp + 0x68) = 0x1452;
    int32_t v45 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x40);
    u64(frame.sp + 8) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
    if (v45 == 0) {
        v56 = 0x3D7220;
    } else {
        v56 = 0x4A15A8;
    }
    uint64_t v58 = u64(v56 + 8);
    uint64_t v59 = u64(v56 + 0x10);
    u64(frame.sp + 0x40) = u64(v56);
    u64(frame.sp + 0x48) = v58;
    u64(frame.sp + 0x50) = v59;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
        u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x24C1D8, frame.sp, 2, frame.sp + 0xA0);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(0024C028, 0)

// AnnounceNode260Say
static void decomp_0024C218(void) {
    Frame frame(0x100);
    int32_t v26;
    int32_t v28;
    int32_t v54;
    int32_t v10 = announcer_facts::accident_car();
    if (u8(announcer::car_places() + v10) != 1) {
        int32_t driver2 = call(f_001BBEE8, 0x24C280, announcer_facts::accident_other_car());
        call_at(i32(i32(driver2) + 0x1C), 0x24C294, driver2);
        v26 = 0x40BCA0;
        v28 = frame.sp;
    } else {
        int32_t driver = call(f_001BBEE8, 0x24C25C, v10);
        call_at(i32(i32(driver) + 0x1C), 0x24C270, driver);
        v26 = 0x40BCA0;
        v28 = frame.sp;
    }
    int32_t v42 = v26 + 0x60;
    for (;;) {
        uint64_t v48 = u64(v26 + 8);
        uint64_t v49 = u64(v26 + 0x10);
        uint64_t v50 = u64(v26 + 0x18);
        u64(v28) = u64(v26);
        u64(v28 + 8) = v48;
        u64(v28 + 0x10) = v49;
        u64(v28 + 0x18) = v50;
        v26 += 0x20;
        v28 += 0x20;
        if (v26 == v42) {
            if (announcer::uses_copy() == 0) {
                v54 = 0x3D7220;
            } else {
                v54 = 0x4A15A8;
            }
            uint64_t v57 = u64(v54 + 8);
            uint64_t v58 = u64(v54 + 0x10);
            u64(frame.sp + 0x60) = u64(v54);
            u64(frame.sp + 0x68) = v57;
            u64(frame.sp + 0x70) = v58;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x24C3F8, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(0024C218, 0)

// AnnounceNode261Say
static void decomp_0024C430(void) {
    Frame frame(0x1E0);
    int32_t v42;
    int32_t v45;
    int32_t v46;
    int32_t v47;
    int32_t v48;
    int32_t v49;
    int32_t v50;
    int32_t v54;
    int32_t v62;
    int32_t v124;
    int32_t v16 = announcer_facts::accident_car();
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x24C480, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver = call(f_001BBEE8, 0x24C49C, v16);
    int32_t v32 = call_at(i32(i32(driver) + 0x1C), 0x24C4B0, driver);
    int32_t v35 = i32(v32 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v42 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x24C4C8, 0x496750);
        announcer::has_eve_drivers() = 1;
        v42 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v42 <= 0) {
        v45 = frame.sp + 0xA0;
        v46 = frame.sp + 0xC0;
        v47 = frame.sp + 0xE0;
        v48 = frame.sp + 0x100;
        v49 = frame.sp + 0x120;
        v50 = frame.sp + 0x140;
        v54 = 0;
    } else {
        v45 = frame.sp + 0xA0;
        v46 = frame.sp + 0xC0;
        v47 = frame.sp + 0xE0;
        v48 = frame.sp + 0x100;
        v49 = frame.sp + 0x120;
        v50 = frame.sp + 0x140;
        int32_t v51 = i * 0x10;
        for (;;) {
            v54 = i;
            if (i32(v51 + 0x496750) == v35) break;
            ++i;
            v51 = i * 0x10;
            if (i >= v42) {
                v54 = 0;
                break;
            }
        }
    }
    if (i32(v54 * 0x10 + 0x496754) != 1) {
        v62 = announcer_facts::accident_other_car();
    } else {
        v62 = announcer_facts::accident_car();
    }
    int32_t driver2 = call(f_001BBEE8, 0x24C574, v62);
    int32_t v71 = call_at(i32(i32(driver2) + 0x1C), 0x24C588, driver2);
    int32_t v74 = i32(v71 + 0x248);
    call(f_003A5FD0, 0x24C59C, v45, 0, 0x20);
    i32(frame.sp + 0xA0) = 0xFD4;
    i32(frame.sp + 0xA4) = 0x1452;
    call(f_003A5FD0, 0x24C5B8, v46, 0, 0x20);
    i32(frame.sp + 0xC0) = call(f_00267A50, 0x24C5C0, v74);
    i32(frame.sp + 0xC4) = 0xFD9;
    i32(frame.sp + 0xC8) = 0x1452;
    call(f_003A5FD0, 0x24C5E0, v47, 0, 0x20);
    i32(frame.sp + 0xE0) = 0xFDA;
    i32(frame.sp + 0xE4) = 0x1452;
    call(f_003A5FD0, 0x24C5FC, v48, 0, 0x20);
    i32(frame.sp + 0x100) = 0xFDB;
    i32(frame.sp + 0x104) = 0x1452;
    call(f_003A5FD0, 0x24C618, v49, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0xFDD;
    int32_t v114 = v45;
    int32_t v115 = frame.sp;
    for (;;) {
        uint64_t v117 = u64(v114 + 8);
        uint64_t v118 = u64(v114 + 0x10);
        uint64_t v119 = u64(v114 + 0x18);
        u64(v115) = u64(v114);
        u64(v115 + 8) = v117;
        u64(v115 + 0x10) = v118;
        u64(v115 + 0x18) = v119;
        v114 += 0x20;
        v115 += 0x20;
        if (v114 == v50) {
            if (announcer::uses_copy() == 0) {
                v124 = 0x3D7220;
            } else {
                v124 = 0x4A15A8;
            }
            uint64_t v127 = u64(v124 + 8);
            uint64_t v128 = u64(v124 + 0x10);
            u64(frame.sp + 0xA0) = u64(v124);
            u64(frame.sp + 0xA8) = v127;
            u64(frame.sp + 0xB0) = v128;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x24C700, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(0024C430, 0)

// AnnounceNode263Say
static void decomp_0024C758(void) {
    Frame frame(0xC0);
    int32_t v45;
    if (call(f_00258080, 0x24C774, announcer_facts::accident_car()) == 0) {
        int32_t driver2 = call(f_001BBEE8, 0x24C7A8, announcer_facts::accident_other_car());
        call_at(i32(i32(driver2) + 0x1C), 0x24C7BC, driver2);
    } else {
        int32_t driver = call(f_001BBEE8, 0x24C784, announcer_facts::accident_car());
        call_at(i32(i32(driver) + 0x1C), 0x24C798, driver);
    }
    int32_t v34 = announcer::uses_copy();
    uint64_t v37 = u64(0x40BD08);
    uint64_t v38 = u64(0x40BD10);
    u64(frame.sp) = u64(0x40BD00);
    u64(frame.sp + 8) = v37;
    u64(frame.sp + 0x10) = v38;
    uint64_t v40 = u64(0x40BD20);
    uint64_t v41 = u64(0x40BD28);
    u64(frame.sp + 0x18) = u64(0x40BD18);
    u64(frame.sp + 0x20) = v40;
    u64(frame.sp + 0x28) = v41;
    uint64_t v43 = u64(0x40BD38);
    u64(frame.sp + 0x30) = u64(0x40BD30);
    u64(frame.sp + 0x38) = v43;
    if (v34 == 0) {
        v45 = 0x3D7220;
    } else {
        v45 = 0x4A15A8;
    }
    uint64_t v48 = u64(v45 + 8);
    uint64_t v49 = u64(v45 + 0x10);
    u64(frame.sp + 0x40) = u64(v45);
    u64(frame.sp + 0x48) = v48;
    u64(frame.sp + 0x50) = v49;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x24C8E4, frame.sp, 2, frame.sp + 0x80);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(0024C758, 0)

// AnnounceNode264Say
static void decomp_0024C918(void) {
    Frame frame(0x110);
    int32_t v65;
    int32_t v13;
    if (call(f_00258080, 0x24C940, announcer_facts::accident_car()) == 0) {
        v13 = announcer_facts::accident_other_car();
    } else {
        v13 = announcer_facts::accident_car();
    }
    int32_t driver = call(f_001BBEE8, 0x24C954, v13);
    int32_t v23 = call_at(i32(i32(driver) + 0x1C), 0x24C968, driver);
    int32_t v26 = i32(v23 + 0x248);
    int32_t v27 = frame.sp + 0x60;
    call(f_003A5FD0, 0x24C980, v27, 0, 0x20);
    int32_t v35 = call(f_00267A50, 0x24C988, v26);
    i32(frame.sp + 0x68) = 0x1452;
    i32(frame.sp + 0x60) = v35;
    i32(frame.sp + 0x64) = 0xFED;
    call(f_003A5FD0, 0x24C9AC, frame.sp + 0x80, 0, 0x20);
    i32(frame.sp + 0x84) = 0x1452;
    i32(frame.sp + 0x80) = 0xFF0;
    call(f_003A5FD0, 0x24C9C8, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA4) = 0x1452;
    i32(frame.sp + 0xA0) = 0xFF2;
    int32_t v54 = frame.sp;
    for (;;) {
        uint64_t v59 = u64(v27 + 8);
        uint64_t v60 = u64(v27 + 0x10);
        uint64_t v61 = u64(v27 + 0x18);
        u64(v54) = u64(v27);
        u64(v54 + 8) = v59;
        u64(v54 + 0x10) = v60;
        u64(v54 + 0x18) = v61;
        v27 += 0x20;
        v54 += 0x20;
        if (v27 == frame.sp + 0xC0) {
            if (announcer::uses_copy() == 0) {
                v65 = 0x3D7220;
            } else {
                v65 = 0x4A15A8;
            }
            uint64_t v68 = u64(v65 + 8);
            uint64_t v69 = u64(v65 + 0x10);
            u64(frame.sp + 0x60) = u64(v65);
            u64(frame.sp + 0x68) = v68;
            u64(frame.sp + 0x70) = v69;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x24CAB0, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x10A;
            return ret(0x10A);
        }
    }
}
DECOMP_PORT(0024C918, 0)

// AnnounceNode265Say
static void decomp_0024CAE8(void) {
    Frame frame(0x420);
    int32_t v159;
    int32_t driver = call(f_001BBEE8, 0x24CB1C, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x24CB30, driver);
    int32_t v23 = frame.sp + 0x1E0;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x24CB48, v23, 0, 0x20);
    i32(frame.sp + 0x1E4) = 0x1452;
    i32(frame.sp + 0x1E0) = 0xFFD;
    call(f_003A5FD0, 0x24CB64, frame.sp + 0x200, 0, 0x20);
    i32(frame.sp + 0x200) = 0x1001;
    int32_t v40 = call(f_00267A50, 0x24CB74, v24);
    i32(frame.sp + 0x20C) = 0x1452;
    i32(frame.sp + 0x204) = v40;
    i32(frame.sp + 0x208) = 0x1002;
    call(f_003A5FD0, 0x24CB94, frame.sp + 0x220, 0, 0x20);
    i32(frame.sp + 0x224) = 0x1452;
    i32(frame.sp + 0x220) = 0x100B;
    call(f_003A5FD0, 0x24CBB0, frame.sp + 0x240, 0, 0x20);
    i32(frame.sp + 0x244) = 0x1452;
    i32(frame.sp + 0x240) = 0x100C;
    call(f_003A5FD0, 0x24CBCC, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x264) = 0x1452;
    i32(frame.sp + 0x260) = 0xFF4;
    call(f_003A5FD0, 0x24CBE8, frame.sp + 0x280, 0, 0x20);
    i32(frame.sp + 0x284) = 0x1452;
    i32(frame.sp + 0x280) = 0xFF5;
    call(f_003A5FD0, 0x24CC04, frame.sp + 0x2A0, 0, 0x20);
    i32(frame.sp + 0x2A4) = 0x1452;
    i32(frame.sp + 0x2A0) = 0xFF8;
    call(f_003A5FD0, 0x24CC20, frame.sp + 0x2C0, 0, 0x20);
    i32(frame.sp + 0x2C0) = 0xFF9;
    int32_t v87 = call(f_00267A40, 0x24CC30, v24);
    i32(frame.sp + 0x2C8) = 0x1452;
    i32(frame.sp + 0x2C4) = v87;
    call(f_003A5FD0, 0x24CC48, frame.sp + 0x2E0, 0, 0x20);
    i32(frame.sp + 0x2E4) = 0x1452;
    i32(frame.sp + 0x2E0) = 0xFFC;
    call(f_003A5FD0, 0x24CC64, frame.sp + 0x300, 0, 0x20);
    int32_t v104 = call(f_00267A30, 0x24CC6C, v24);
    i32(frame.sp + 0x308) = 0x1452;
    i32(frame.sp + 0x300) = v104;
    i32(frame.sp + 0x304) = 0xFFF;
    call(f_003A5FD0, 0x24CC8C, frame.sp + 0x320, 0, 0x20);
    i32(frame.sp + 0x324) = 0x1452;
    i32(frame.sp + 0x320) = 0x1000;
    call(f_003A5FD0, 0x24CCA8, frame.sp + 0x340, 0, 0x20);
    i32(frame.sp + 0x344) = 0x1452;
    i32(frame.sp + 0x340) = 0xFBE;
    call(f_003A5FD0, 0x24CCC4, frame.sp + 0x360, 0, 0x20);
    int32_t v129 = call(f_00267A50, 0x24CCCC, v24);
    i32(frame.sp + 0x368) = 0x1452;
    i32(frame.sp + 0x360) = v129;
    i32(frame.sp + 0x364) = 0xFC0;
    call(f_003A5FD0, 0x24CCF0, frame.sp + 0x380, 0, 0x20);
    i32(frame.sp + 0x384) = 0x1452;
    i32(frame.sp + 0x380) = 0xFC1;
    call(f_003A5FD0, 0x24CD0C, frame.sp + 0x3A0, 0, 0x20);
    i32(frame.sp + 0x3A4) = 0x1452;
    i32(frame.sp + 0x3A0) = 0xFC2;
    int32_t v148 = frame.sp;
    for (;;) {
        uint64_t v153 = u64(v23 + 8);
        uint64_t v154 = u64(v23 + 0x10);
        uint64_t v155 = u64(v23 + 0x18);
        u64(v148) = u64(v23);
        u64(v148 + 8) = v153;
        u64(v148 + 0x10) = v154;
        u64(v148 + 0x18) = v155;
        v23 += 0x20;
        v148 += 0x20;
        if (v23 == frame.sp + 0x3C0) {
            if (announcer::uses_copy() == 0) {
                v159 = 0x3D7220;
            } else {
                v159 = 0x4A15A8;
            }
            uint64_t v161 = u64(v159 + 8);
            uint64_t v162 = u64(v159 + 0x10);
            u64(frame.sp + 0x1E0) = u64(v159);
            u64(frame.sp + 0x1E8) = v161;
            u64(frame.sp + 0x1F0) = v162;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x220) = u64(frame.sp + 0x1E0);
                u64(frame.sp + 0x228) = u64(frame.sp + 0x1E8);
                u64(frame.sp + 0x230) = u64(frame.sp + 0x1F0);
                announcer::spoke() = call(f_0023ECC0, 0x24CDF0, frame.sp, 0xF, frame.sp + 0x220);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(0024CAE8, 0)

// AnnounceNode266Say
static void decomp_0024CE28(void) {
    Frame frame(0xF0);
    int32_t v16;
    int32_t v59;
    int32_t v8 = announcer::car_places();
    int32_t v9 = announcer_facts::accident_other_car();
    int32_t v10 = announcer_facts::accident_car();
    if ((uint32_t)u8(v8 + v9) >= (uint32_t)u8(v8 + v10)) {
        v16 = v9;
    } else {
        v16 = v10;
    }
    int32_t driver = call(f_001BBEE8, 0x24CE78, v16);
    int32_t v25 = call_at(i32(i32(driver) + 0x1C), 0x24CE8C, driver);
    int32_t v28 = i32(v25 + 0x248);
    call(f_003A5FD0, 0x24CEA0, frame.sp + 0x40, 0, 0x20);
    i32(frame.sp + 0x44) = 0x1452;
    i32(frame.sp + 0x40) = 0x100D;
    call(f_003A5FD0, 0x24CEBC, frame.sp + 0x60, 0, 0x20);
    i32(frame.sp + 0x60) = call(f_00267A30, 0x24CEC4, v28);
    i32(frame.sp + 0x64) = 0x100E;
    i32(frame.sp + 0x68) = 0x1452;
    int32_t v48 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x40);
    u64(frame.sp + 8) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
    if (v48 == 0) {
        v59 = 0x3D7220;
    } else {
        v59 = 0x4A15A8;
    }
    uint64_t v62 = u64(v59 + 8);
    uint64_t v63 = u64(v59 + 0x10);
    u64(frame.sp + 0x40) = u64(v59);
    u64(frame.sp + 0x48) = v62;
    u64(frame.sp + 0x50) = v63;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
        u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x24CFF4, frame.sp, 2, frame.sp + 0xA0);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0024CE28, 0)

// AnnounceNode272Check
static void decomp_0024D030(void) {
    Frame frame(0x90);
    int32_t v64;
    int32_t v46;
    int32_t v52;
    int32_t i = 0;
    if (announcer::player_count() == 0) {
        v64 = 0x111;
    } else {
        for (;;) {
            int32_t v21 = u8(i + 0x4A0CE8);
            if (announcer::has_eve_drivers() == 0) {
                call(f_00120D10, 0x24D098, 0x496750);
                announcer::has_eve_drivers() = 1;
            }
            int32_t driver = call(f_001BBEE8, 0x24D0A8, v21);
            int32_t v36 = call_at(i32(i32(driver) + 0x1C), 0x24D0BC, driver);
            int32_t v39 = i32(v36 + 0x248);
            if (announcer::has_eve_drivers() != 0) {
                v46 = announcer::eve_driver_count();
            } else {
                call(f_00120D10, 0x24D0D4, 0x496750);
                announcer::has_eve_drivers() = 1;
                v46 = announcer::eve_driver_count();
            }
            int32_t j = 0;
            if (v46 <= 0) {
                v52 = 0;
            } else {
                int32_t v49 = j * 0x10;
                for (;;) {
                    v52 = j;
                    if (i32(v49 + 0x496750) == v39) break;
                    ++j;
                    v49 = j * 0x10;
                    if (j >= v46) {
                        v52 = 0;
                        break;
                    }
                }
            }
            int32_t v59 = announcer::player_count();
            if (i32(v52 * 0x10 + 0x496754) == 1) {
                v64 = 0x114;
                if (call(f_00120C50, 0x24D170, kKeep, v46, 0x496754) > 0) break;
                v64 = 0x111;
                break;
            }
            ++i;
            if (i >= v59) {
                v64 = 0x111;
                break;
            }
        }
    }
    announcer::node() = v64;
    return ret(v64);
}
DECOMP_PORT(0024D030, 0)

// AnnounceNode273Say
static void decomp_0024D1B0(void) {
    Frame frame(0x1D0);
    int32_t v13;
    int32_t v86;
    if (call(f_00258080, 0x24D1D8, announcer_facts::accident_car()) == 0) {
        v13 = announcer_facts::accident_car();
    } else {
        v13 = announcer_facts::accident_other_car();
    }
    int32_t driver = call(f_001BBEE8, 0x24D1EC, v13);
    int32_t v23 = call_at(i32(i32(driver) + 0x1C), 0x24D200, driver);
    int32_t v26 = i32(v23 + 0x248);
    int32_t v27 = frame.sp + 0xC0;
    call(f_003A5FD0, 0x24D218, v27, 0, 0x20);
    i32(frame.sp + 0xC4) = 0x1452;
    i32(frame.sp + 0xC0) = 0x102D;
    call(f_003A5FD0, 0x24D234, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE4) = 0x1452;
    i32(frame.sp + 0xE0) = 0x1030;
    call(f_003A5FD0, 0x24D250, frame.sp + 0x100, 0, 0x20);
    i32(frame.sp + 0x104) = 0x1452;
    i32(frame.sp + 0x100) = 0x1032;
    call(f_003A5FD0, 0x24D26C, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0x1025;
    call(f_003A5FD0, 0x24D288, frame.sp + 0x140, 0, 0x20);
    int32_t v63 = call(f_00267A50, 0x24D290, v26);
    i32(frame.sp + 0x148) = 0x1452;
    i32(frame.sp + 0x140) = v63;
    i32(frame.sp + 0x144) = 0x1028;
    call(f_003A5FD0, 0x24D2B4, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x164) = 0x1452;
    i32(frame.sp + 0x160) = 0x1029;
    int32_t v75 = frame.sp;
    for (;;) {
        uint64_t v80 = u64(v27 + 8);
        uint64_t v81 = u64(v27 + 0x10);
        uint64_t v82 = u64(v27 + 0x18);
        u64(v75) = u64(v27);
        u64(v75 + 8) = v80;
        u64(v75 + 0x10) = v81;
        u64(v75 + 0x18) = v82;
        v27 += 0x20;
        v75 += 0x20;
        if (v27 == frame.sp + 0x180) {
            if (announcer::uses_copy() == 0) {
                v86 = 0x3D7220;
            } else {
                v86 = 0x4A15A8;
            }
            uint64_t v89 = u64(v86 + 8);
            uint64_t v90 = u64(v86 + 0x10);
            u64(frame.sp + 0xC0) = u64(v86);
            u64(frame.sp + 0xC8) = v89;
            u64(frame.sp + 0xD0) = v90;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                announcer::spoke() = call(f_0023ECC0, 0x24D39C, frame.sp, 6, frame.sp + 0x100);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(0024D1B0, 0)

// AnnounceNode276Say
static void decomp_0024D3D0(void) {
    Frame frame(0x100);
    int32_t v24;
    int32_t v26;
    int32_t v52;
    if (call(f_00258080, 0x24D3F4, announcer_facts::accident_car()) == 0) {
        int32_t driver2 = call(f_001BBEE8, 0x24D428, announcer_facts::accident_car());
        call_at(i32(i32(driver2) + 0x1C), 0x24D43C, driver2);
        v24 = 0x40BDC0;
        v26 = frame.sp;
    } else {
        int32_t driver = call(f_001BBEE8, 0x24D404, announcer_facts::accident_other_car());
        call_at(i32(i32(driver) + 0x1C), 0x24D418, driver);
        v24 = 0x40BDC0;
        v26 = frame.sp;
    }
    int32_t v40 = v24 + 0x60;
    for (;;) {
        uint64_t v46 = u64(v24 + 8);
        uint64_t v47 = u64(v24 + 0x10);
        uint64_t v48 = u64(v24 + 0x18);
        u64(v26) = u64(v24);
        u64(v26 + 8) = v46;
        u64(v26 + 0x10) = v47;
        u64(v26 + 0x18) = v48;
        v24 += 0x20;
        v26 += 0x20;
        if (v24 == v40) {
            if (announcer::uses_copy() == 0) {
                v52 = 0x3D7220;
            } else {
                v52 = 0x4A15A8;
            }
            uint64_t v55 = u64(v52 + 8);
            uint64_t v56 = u64(v52 + 0x10);
            u64(frame.sp + 0x60) = u64(v52);
            u64(frame.sp + 0x68) = v55;
            u64(frame.sp + 0x70) = v56;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x24D5A0, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(0024D3D0, 0)

// AnnounceNode282Say
static void decomp_0024D5D8(void) {
    Frame frame(0xD0);
    int32_t v31;
    int32_t driver = call(f_001BBEE8, 0x24D5F8, announcer::event_car());
    call_at(i32(i32(driver) + 0x1C), 0x24D60C, driver);
    int32_t v20 = announcer::uses_copy();
    uint64_t v23 = u64(0x40BE28);
    uint64_t v24 = u64(0x40BE30);
    u64(frame.sp) = u64(0x40BE20);
    u64(frame.sp + 8) = v23;
    u64(frame.sp + 0x10) = v24;
    uint64_t v26 = u64(0x40BE40);
    uint64_t v27 = u64(0x40BE48);
    u64(frame.sp + 0x18) = u64(0x40BE38);
    u64(frame.sp + 0x20) = v26;
    u64(frame.sp + 0x28) = v27;
    uint64_t v29 = u64(0x40BE58);
    u64(frame.sp + 0x30) = u64(0x40BE50);
    u64(frame.sp + 0x38) = v29;
    if (v20 == 0) {
        v31 = 0x3D7220;
    } else {
        v31 = 0x4A15A8;
    }
    uint64_t v33 = u64(v31 + 8);
    uint64_t v34 = u64(v31 + 0x10);
    u64(frame.sp + 0x40) = u64(v31);
    u64(frame.sp + 0x48) = v33;
    u64(frame.sp + 0x50) = v34;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x24D730, frame.sp, 2, frame.sp + 0x80);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(0024D5D8, 0)

// AnnounceNode283Say
static void decomp_0024D768(void) {
    Frame frame(0x160);
    int32_t v73;
    int32_t driver = call(f_001BBEE8, 0x24D79C, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x24D7B0, driver);
    int32_t v23 = frame.sp + 0x80;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x24D7C8, v23, 0, 0x20);
    i32(frame.sp + 0x84) = 0x1452;
    i32(frame.sp + 0x80) = 0x1043;
    call(f_003A5FD0, 0x24D7E4, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA4) = 0x1452;
    i32(frame.sp + 0xA0) = 0x1044;
    call(f_003A5FD0, 0x24D800, frame.sp + 0xC0, 0, 0x20);
    int32_t v46 = call(f_00267A30, 0x24D808, v24);
    i32(frame.sp + 0xC8) = 0x1452;
    i32(frame.sp + 0xC0) = v46;
    i32(frame.sp + 0xC4) = 0x1045;
    call(f_003A5FD0, 0x24D828, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE0) = call(f_00267A30, 0x24D830, v24);
    i32(frame.sp + 0xE4) = 0x1046;
    int32_t v62 = frame.sp;
    i32(frame.sp + 0xE8) = 0x1452;
    for (;;) {
        uint64_t v67 = u64(v23 + 8);
        uint64_t v68 = u64(v23 + 0x10);
        uint64_t v69 = u64(v23 + 0x18);
        u64(v62) = u64(v23);
        u64(v62 + 8) = v67;
        u64(v62 + 0x10) = v68;
        u64(v62 + 0x18) = v69;
        v23 += 0x20;
        v62 += 0x20;
        if (v23 == frame.sp + 0x100) {
            if (announcer::uses_copy() == 0) {
                v73 = 0x3D7220;
            } else {
                v73 = 0x4A15A8;
            }
            uint64_t v75 = u64(v73 + 8);
            uint64_t v76 = u64(v73 + 0x10);
            u64(frame.sp + 0x80) = u64(v73);
            u64(frame.sp + 0x88) = v75;
            u64(frame.sp + 0x90) = v76;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xC0) = u64(frame.sp + 0x80);
                u64(frame.sp + 0xC8) = u64(frame.sp + 0x88);
                u64(frame.sp + 0xD0) = u64(frame.sp + 0x90);
                announcer::spoke() = call(f_0023ECC0, 0x24D91C, frame.sp, 4, frame.sp + 0xC0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(0024D768, 0)

// AnnounceNode286Say
static void decomp_0024D958(void) {
    Frame frame(0x110);
    int32_t v52;
    int32_t driver = call(f_001BBEE8, 0x24D984, announcer::event_car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x24D998, driver);
    int32_t v21 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x24D9AC, frame.sp + 0x40, 0, 0x20);
    i32(frame.sp + 0x40) = call(f_00267A50, 0x24D9B4, v21);
    i32(frame.sp + 0x44) = 0x104A;
    i32(frame.sp + 0x48) = 0x1452;
    call(f_003A5FD0, 0x24D9D4, frame.sp + 0x60, 0, 0x20);
    i32(frame.sp + 0x60) = 0x1442;
    i32(frame.sp + 0x64) = 0x1452;
    int32_t v41 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x40);
    u64(frame.sp + 8) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
    if (v41 == 0) {
        v52 = 0x3D7220;
    } else {
        v52 = 0x4A15A8;
    }
    uint64_t v54 = u64(v52 + 8);
    uint64_t v55 = u64(v52 + 0x10);
    u64(frame.sp + 0x40) = u64(v52);
    u64(frame.sp + 0x48) = v54;
    u64(frame.sp + 0x50) = v55;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
        u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x24DAFC, frame.sp, 2, frame.sp + 0xA0);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(0024D958, 0)

// AnnounceNode292Check
static void decomp_0024DB38(void) {
    Frame frame(0x90);
    int32_t v64;
    int32_t v46;
    int32_t v52;
    int32_t i = 0;
    if (announcer::player_count() == 0) {
        v64 = 0x125;
    } else {
        for (;;) {
            int32_t v21 = u8(i + 0x4A0CE8);
            if (announcer::has_eve_drivers() == 0) {
                call(f_00120D10, 0x24DBA0, 0x496750);
                announcer::has_eve_drivers() = 1;
            }
            int32_t driver = call(f_001BBEE8, 0x24DBB0, v21);
            int32_t v36 = call_at(i32(i32(driver) + 0x1C), 0x24DBC4, driver);
            int32_t v39 = i32(v36 + 0x248);
            if (announcer::has_eve_drivers() != 0) {
                v46 = announcer::eve_driver_count();
            } else {
                call(f_00120D10, 0x24DBDC, 0x496750);
                announcer::has_eve_drivers() = 1;
                v46 = announcer::eve_driver_count();
            }
            int32_t j = 0;
            if (v46 <= 0) {
                v52 = 0;
            } else {
                int32_t v49 = j * 0x10;
                for (;;) {
                    v52 = j;
                    if (i32(v49 + 0x496750) == v39) break;
                    ++j;
                    v49 = j * 0x10;
                    if (j >= v46) {
                        v52 = 0;
                        break;
                    }
                }
            }
            int32_t v59 = announcer::player_count();
            if (i32(v52 * 0x10 + 0x496754) == 1) {
                v64 = 0x132;
                if (call(f_00120C50, 0x24DC78, kKeep, v46, 0x496754) > 0) break;
                v64 = 0x125;
                break;
            }
            ++i;
            if (i >= v59) {
                v64 = 0x125;
                break;
            }
        }
    }
    announcer::node() = v64;
    return ret(v64);
}
DECOMP_PORT(0024DB38, 0)

// AnnounceNode294Say
static void decomp_0024DCB8(void) {
    Frame frame(0x450);
    int32_t v159;
    int32_t driver = call(f_001BBEE8, 0x24DCE4, announcer_facts::accident_car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x24DCF8, driver);
    int32_t v21 = frame.sp + 0x200;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x24DD10, v21, 0, 0x20);
    i32(frame.sp + 0x204) = 0x1452;
    i32(frame.sp + 0x200) = 0x1096;
    call(f_003A5FD0, 0x24DD2C, frame.sp + 0x220, 0, 0x20);
    i32(frame.sp + 0x224) = 0x1452;
    i32(frame.sp + 0x220) = 0x109C;
    call(f_003A5FD0, 0x24DD48, frame.sp + 0x240, 0, 0x20);
    i32(frame.sp + 0x244) = 0x1452;
    i32(frame.sp + 0x240) = 0x109E;
    call(f_003A5FD0, 0x24DD64, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x264) = 0x1452;
    i32(frame.sp + 0x260) = 0x109F;
    call(f_003A5FD0, 0x24DD80, frame.sp + 0x280, 0, 0x20);
    i32(frame.sp + 0x284) = 0x1452;
    i32(frame.sp + 0x280) = 0x10A0;
    call(f_003A5FD0, 0x24DD9C, frame.sp + 0x2A0, 0, 0x20);
    i32(frame.sp + 0x2A4) = 0x1452;
    i32(frame.sp + 0x2A0) = 0x10A1;
    call(f_003A5FD0, 0x24DDB8, frame.sp + 0x2C0, 0, 0x20);
    i32(frame.sp + 0x2C4) = 0x1452;
    i32(frame.sp + 0x2C0) = 0x10A2;
    call(f_003A5FD0, 0x24DDD4, frame.sp + 0x2E0, 0, 0x20);
    i32(frame.sp + 0x2E4) = 0x1452;
    i32(frame.sp + 0x2E0) = 0x1092;
    call(f_003A5FD0, 0x24DDF0, frame.sp + 0x300, 0, 0x20);
    i32(frame.sp + 0x304) = 0x1452;
    i32(frame.sp + 0x300) = 0x1093;
    call(f_003A5FD0, 0x24DE0C, frame.sp + 0x320, 0, 0x20);
    i32(frame.sp + 0x324) = 0x1452;
    i32(frame.sp + 0x320) = 0x1094;
    call(f_003A5FD0, 0x24DE28, frame.sp + 0x340, 0, 0x20);
    int32_t v100 = call(f_00267A30, 0x24DE30, v22);
    i32(frame.sp + 0x348) = 0x1452;
    i32(frame.sp + 0x340) = v100;
    i32(frame.sp + 0x344) = 0x1095;
    call(f_003A5FD0, 0x24DE50, frame.sp + 0x360, 0, 0x20);
    i32(frame.sp + 0x364) = 0x1452;
    i32(frame.sp + 0x360) = 0x1097;
    call(f_003A5FD0, 0x24DE6C, frame.sp + 0x380, 0, 0x20);
    i32(frame.sp + 0x384) = 0x1452;
    i32(frame.sp + 0x380) = 0x1098;
    call(f_003A5FD0, 0x24DE88, frame.sp + 0x3A0, 0, 0x20);
    i32(frame.sp + 0x3A4) = 0x1452;
    i32(frame.sp + 0x3A0) = 0x1099;
    call(f_003A5FD0, 0x24DEA4, frame.sp + 0x3C0, 0, 0x20);
    int32_t v132 = call(f_00267A50, 0x24DEAC, v22);
    i32(frame.sp + 0x3C8) = 0x1452;
    i32(frame.sp + 0x3C0) = v132;
    i32(frame.sp + 0x3C4) = 0x109A;
    call(f_003A5FD0, 0x24DECC, frame.sp + 0x3E0, 0, 0x20);
    i32(frame.sp + 0x3E0) = call(f_00267A30, 0x24DED4, v22);
    i32(frame.sp + 0x3E4) = 0x109B;
    int32_t v148 = frame.sp;
    i32(frame.sp + 0x3E8) = 0x1452;
    for (;;) {
        uint64_t v153 = u64(v21 + 8);
        uint64_t v154 = u64(v21 + 0x10);
        uint64_t v155 = u64(v21 + 0x18);
        u64(v148) = u64(v21);
        u64(v148 + 8) = v153;
        u64(v148 + 0x10) = v154;
        u64(v148 + 0x18) = v155;
        v21 += 0x20;
        v148 += 0x20;
        if (v21 == frame.sp + 0x400) {
            if (announcer::uses_copy() == 0) {
                v159 = 0x3D7220;
            } else {
                v159 = 0x4A15A8;
            }
            uint64_t v162 = u64(v159 + 8);
            uint64_t v163 = u64(v159 + 0x10);
            u64(frame.sp + 0x200) = u64(v159);
            u64(frame.sp + 0x208) = v162;
            u64(frame.sp + 0x210) = v163;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x240) = u64(frame.sp + 0x200);
                u64(frame.sp + 0x248) = u64(frame.sp + 0x208);
                u64(frame.sp + 0x250) = u64(frame.sp + 0x210);
                announcer::spoke() = call(f_0023ECC0, 0x24DFC4, frame.sp, 0x10, frame.sp + 0x240);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(0024DCB8, 0)

// AnnounceNode295Say
static void decomp_0024DFF8(void) {
    Frame frame(0x150);
    int32_t v67;
    int32_t driver = call(f_001BBEE8, 0x24E024, announcer_facts::accident_car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x24E038, driver);
    int32_t v21 = frame.sp + 0x80;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x24E050, v21, 0, 0x20);
    i32(frame.sp + 0x84) = 0x1452;
    i32(frame.sp + 0x80) = 0x10A3;
    call(f_003A5FD0, 0x24E06C, frame.sp + 0xA0, 0, 0x20);
    int32_t v37 = call(f_00267A50, 0x24E074, v22);
    i32(frame.sp + 0xA8) = 0x1452;
    i32(frame.sp + 0xA0) = v37;
    i32(frame.sp + 0xA4) = 0x10A4;
    call(f_003A5FD0, 0x24E098, frame.sp + 0xC0, 0, 0x20);
    i32(frame.sp + 0xC4) = 0x1452;
    i32(frame.sp + 0xC0) = 0x10A5;
    call(f_003A5FD0, 0x24E0B4, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE4) = 0x1452;
    i32(frame.sp + 0xE0) = 0x1443;
    int32_t v56 = frame.sp;
    for (;;) {
        uint64_t v61 = u64(v21 + 8);
        uint64_t v62 = u64(v21 + 0x10);
        uint64_t v63 = u64(v21 + 0x18);
        u64(v56) = u64(v21);
        u64(v56 + 8) = v61;
        u64(v56 + 0x10) = v62;
        u64(v56 + 0x18) = v63;
        v21 += 0x20;
        v56 += 0x20;
        if (v21 == frame.sp + 0x100) {
            if (announcer::uses_copy() == 0) {
                v67 = 0x3D7220;
            } else {
                v67 = 0x4A15A8;
            }
            uint64_t v70 = u64(v67 + 8);
            uint64_t v71 = u64(v67 + 0x10);
            u64(frame.sp + 0x80) = u64(v67);
            u64(frame.sp + 0x88) = v70;
            u64(frame.sp + 0x90) = v71;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xC0) = u64(frame.sp + 0x80);
                u64(frame.sp + 0xC8) = u64(frame.sp + 0x88);
                u64(frame.sp + 0xD0) = u64(frame.sp + 0x90);
                announcer::spoke() = call(f_0023ECC0, 0x24E19C, frame.sp, 4, frame.sp + 0xC0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(0024DFF8, 0)

// AnnounceNode296Say
static void decomp_0024E1D0(void) {
    Frame frame(0x1D0);
    int32_t v15;
    int32_t v102;
    int32_t v11 = announcer_facts::accident_car();
    if (u8(announcer::car_places() + v11) != 1) {
        v15 = announcer_facts::accident_other_car();
    } else {
        v15 = v11;
    }
    int32_t driver = call(f_001BBEE8, 0x24E21C, v15);
    int32_t v25 = call_at(i32(i32(driver) + 0x1C), 0x24E230, driver);
    int32_t v28 = i32(v25 + 0x248);
    int32_t v29 = frame.sp + 0xC0;
    call(f_003A5FD0, 0x24E248, v29, 0, 0x20);
    i32(frame.sp + 0xC0) = 0x10A9;
    int32_t v38 = call(f_00267A30, 0x24E258, v28);
    i32(frame.sp + 0xCC) = 0x1452;
    i32(frame.sp + 0xC4) = v38;
    i32(frame.sp + 0xC8) = 0x10AA;
    call(f_003A5FD0, 0x24E278, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE0) = 0x10AB;
    int32_t v50 = call(f_00267A30, 0x24E288, v28);
    i32(frame.sp + 0xEC) = 0x1452;
    i32(frame.sp + 0xE4) = v50;
    i32(frame.sp + 0xE8) = 0x10AC;
    call(f_003A5FD0, 0x24E2A8, frame.sp + 0x100, 0, 0x20);
    i32(frame.sp + 0x104) = 0x1452;
    i32(frame.sp + 0x100) = 0x10AD;
    call(f_003A5FD0, 0x24E2C4, frame.sp + 0x120, 0, 0x20);
    int32_t v68 = call(f_00267A70, 0x24E2CC, v28);
    i32(frame.sp + 0x128) = 0x1452;
    i32(frame.sp + 0x120) = v68;
    i32(frame.sp + 0x124) = 0x10AE;
    call(f_003A5FD0, 0x24E2EC, frame.sp + 0x140, 0, 0x20);
    i32(frame.sp + 0x144) = 0x1452;
    i32(frame.sp + 0x140) = 0x10AF;
    call(f_003A5FD0, 0x24E308, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x160) = call(f_00267A30, 0x24E310, v28);
    i32(frame.sp + 0x164) = 0x10B0;
    int32_t v91 = frame.sp;
    i32(frame.sp + 0x168) = 0x1452;
    for (;;) {
        uint64_t v96 = u64(v29 + 8);
        uint64_t v97 = u64(v29 + 0x10);
        uint64_t v98 = u64(v29 + 0x18);
        u64(v91) = u64(v29);
        u64(v91 + 8) = v96;
        u64(v91 + 0x10) = v97;
        u64(v91 + 0x18) = v98;
        v29 += 0x20;
        v91 += 0x20;
        if (v29 == frame.sp + 0x180) {
            if (announcer::uses_copy() == 0) {
                v102 = 0x3D7220;
            } else {
                v102 = 0x4A15A8;
            }
            uint64_t v105 = u64(v102 + 8);
            uint64_t v106 = u64(v102 + 0x10);
            u64(frame.sp + 0xC0) = u64(v102);
            u64(frame.sp + 0xC8) = v105;
            u64(frame.sp + 0xD0) = v106;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                announcer::spoke() = call(f_0023ECC0, 0x24E400, frame.sp, 6, frame.sp + 0x100);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(0024E1D0, 0)

// AnnounceNode298Say
static void decomp_0024E438(void) {
    Frame frame(0x420);
    int32_t v168;
    int32_t driver = call(f_001BBEE8, 0x24E46C, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x24E480, driver);
    int32_t v29 = i32(v20 + 0x248);
    call(f_00268490, 0x24E4A0, 2, Num(0.0f), Num(7.0f), Num(1.0f));
    int32_t v33 = frame.sp + 0x1E0;
    call(f_003A5FD0, 0x24E4B4, v33, 0, 0x20);
    i32(frame.sp + 0x1E4) = 0x1452;
    i32(frame.sp + 0x1E0) = 0x10BE;
    call(f_003A5FD0, 0x24E4D0, frame.sp + 0x200, 0, 0x20);
    i32(frame.sp + 0x200) = 0x10BF;
    int32_t v49 = call(f_00267A50, 0x24E4E0, v29);
    i32(frame.sp + 0x20C) = 0x1452;
    i32(frame.sp + 0x204) = v49;
    i32(frame.sp + 0x208) = 0x10C0;
    call(f_003A5FD0, 0x24E500, frame.sp + 0x220, 0, 0x20);
    i32(frame.sp + 0x224) = 0x1452;
    i32(frame.sp + 0x220) = 0x10C4;
    call(f_003A5FD0, 0x24E51C, frame.sp + 0x240, 0, 0x20);
    i32(frame.sp + 0x244) = 0x1452;
    i32(frame.sp + 0x240) = 0x10C5;
    call(f_003A5FD0, 0x24E538, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x264) = 0x1452;
    i32(frame.sp + 0x260) = 0x10B1;
    call(f_003A5FD0, 0x24E554, frame.sp + 0x280, 0, 0x20);
    i32(frame.sp + 0x284) = 0x1452;
    i32(frame.sp + 0x280) = 0x10B2;
    call(f_003A5FD0, 0x24E570, frame.sp + 0x2A0, 0, 0x20);
    i32(frame.sp + 0x2A4) = 0x1452;
    i32(frame.sp + 0x2A0) = 0x10B3;
    call(f_003A5FD0, 0x24E58C, frame.sp + 0x2C0, 0, 0x20);
    i32(frame.sp + 0x2C4) = 0x1452;
    i32(frame.sp + 0x2C0) = 0x10B4;
    call(f_003A5FD0, 0x24E5A8, frame.sp + 0x2E0, 0, 0x20);
    i32(frame.sp + 0x2E4) = 0x1452;
    i32(frame.sp + 0x2E0) = 0x10B5;
    call(f_003A5FD0, 0x24E5C4, frame.sp + 0x300, 0, 0x20);
    i32(frame.sp + 0x304) = 0x1452;
    i32(frame.sp + 0x300) = 0x10B8;
    call(f_003A5FD0, 0x24E5E0, frame.sp + 0x320, 0, 0x20);
    int32_t v116 = call(f_00267A50, 0x24E5E8, v29);
    i32(frame.sp + 0x328) = 0x1452;
    i32(frame.sp + 0x320) = v116;
    i32(frame.sp + 0x324) = 0x10B9;
    call(f_003A5FD0, 0x24E608, frame.sp + 0x340, 0, 0x20);
    int32_t v127 = call(f_00267A50, 0x24E610, v29);
    i32(frame.sp + 0x348) = 0x1452;
    i32(frame.sp + 0x340) = v127;
    i32(frame.sp + 0x344) = 0x10BA;
    call(f_003A5FD0, 0x24E630, frame.sp + 0x360, 0, 0x20);
    int32_t v138 = call(f_00267A30, 0x24E638, v29);
    i32(frame.sp + 0x368) = 0x1452;
    i32(frame.sp + 0x360) = v138;
    i32(frame.sp + 0x364) = 0x10BB;
    call(f_003A5FD0, 0x24E65C, frame.sp + 0x380, 0, 0x20);
    i32(frame.sp + 0x384) = 0x1452;
    i32(frame.sp + 0x380) = 0x10BC;
    call(f_003A5FD0, 0x24E678, frame.sp + 0x3A0, 0, 0x20);
    i32(frame.sp + 0x3A4) = 0x1452;
    i32(frame.sp + 0x3A0) = 0x10BD;
    int32_t v157 = frame.sp;
    for (;;) {
        uint64_t v162 = u64(v33 + 8);
        uint64_t v163 = u64(v33 + 0x10);
        uint64_t v164 = u64(v33 + 0x18);
        u64(v157) = u64(v33);
        u64(v157 + 8) = v162;
        u64(v157 + 0x10) = v163;
        u64(v157 + 0x18) = v164;
        v33 += 0x20;
        v157 += 0x20;
        if (v33 == frame.sp + 0x3C0) {
            if (announcer::uses_copy() == 0) {
                v168 = 0x3D7220;
            } else {
                v168 = 0x4A15A8;
            }
            uint64_t v170 = u64(v168 + 8);
            uint64_t v171 = u64(v168 + 0x10);
            u64(frame.sp + 0x1E0) = u64(v168);
            u64(frame.sp + 0x1E8) = v170;
            u64(frame.sp + 0x1F0) = v171;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x220) = u64(frame.sp + 0x1E0);
                u64(frame.sp + 0x228) = u64(frame.sp + 0x1E8);
                u64(frame.sp + 0x230) = u64(frame.sp + 0x1F0);
                announcer::spoke() = call(f_0023ECC0, 0x24E75C, frame.sp, 0xF, frame.sp + 0x220);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x138;
            return ret(0x138);
        }
    }
}
DECOMP_PORT(0024E438, 0)

// AnnounceNode309Say
static void decomp_0024E798(void) {
    Frame frame(0x4A0);
    int32_t v192;
    int32_t driver = call(f_001BBEE8, 0x24E7CC, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x24E7E0, driver);
    int32_t v23 = frame.sp + 0x220;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x24E7F8, v23, 0, 0x20);
    i32(frame.sp + 0x224) = 0x1452;
    i32(frame.sp + 0x220) = 0x10DA;
    call(f_003A5FD0, 0x24E814, frame.sp + 0x240, 0, 0x20);
    i32(frame.sp + 0x244) = 0x1452;
    i32(frame.sp + 0x240) = 0x10DB;
    call(f_003A5FD0, 0x24E830, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x264) = 0x1452;
    i32(frame.sp + 0x260) = 0x10DC;
    call(f_003A5FD0, 0x24E84C, frame.sp + 0x280, 0, 0x20);
    i32(frame.sp + 0x280) = 0x10DD;
    int32_t v54 = call(f_00267A50, 0x24E85C, v24);
    i32(frame.sp + 0x28C) = 0x1452;
    i32(frame.sp + 0x284) = v54;
    i32(frame.sp + 0x288) = 0x10DE;
    call(f_003A5FD0, 0x24E87C, frame.sp + 0x2A0, 0, 0x20);
    i32(frame.sp + 0x2A0) = 0x10DF;
    int32_t v66 = call(f_00267A50, 0x24E88C, v24);
    i32(frame.sp + 0x2AC) = 0x1452;
    i32(frame.sp + 0x2A4) = v66;
    i32(frame.sp + 0x2A8) = 0x10E0;
    call(f_003A5FD0, 0x24E8AC, frame.sp + 0x2C0, 0, 0x20);
    i32(frame.sp + 0x2C0) = 0x10E1;
    int32_t v78 = call(f_00267A50, 0x24E8BC, v24);
    i32(frame.sp + 0x2CC) = 0x1452;
    i32(frame.sp + 0x2C4) = v78;
    i32(frame.sp + 0x2C8) = 0x10E2;
    call(f_003A5FD0, 0x24E8DC, frame.sp + 0x2E0, 0, 0x20);
    i32(frame.sp + 0x2E0) = 0x10E3;
    int32_t v90 = call(f_00267A50, 0x24E8EC, v24);
    i32(frame.sp + 0x2EC) = 0x1452;
    i32(frame.sp + 0x2E4) = v90;
    i32(frame.sp + 0x2E8) = 0x10E4;
    call(f_003A5FD0, 0x24E90C, frame.sp + 0x300, 0, 0x20);
    i32(frame.sp + 0x304) = 0x1452;
    i32(frame.sp + 0x300) = 0x10E5;
    call(f_003A5FD0, 0x24E928, frame.sp + 0x320, 0, 0x20);
    int32_t v108 = call(f_00267A50, 0x24E930, v24);
    i32(frame.sp + 0x328) = 0x1452;
    i32(frame.sp + 0x320) = v108;
    i32(frame.sp + 0x324) = 0x10E6;
    call(f_003A5FD0, 0x24E950, frame.sp + 0x340, 0, 0x20);
    int32_t v119 = call(f_00267A50, 0x24E958, v24);
    i32(frame.sp + 0x348) = 0x1452;
    i32(frame.sp + 0x340) = v119;
    i32(frame.sp + 0x344) = 0x10D5;
    call(f_003A5FD0, 0x24E978, frame.sp + 0x360, 0, 0x20);
    int32_t v130 = call(f_00267A30, 0x24E980, v24);
    i32(frame.sp + 0x368) = 0x1452;
    i32(frame.sp + 0x360) = v130;
    i32(frame.sp + 0x364) = 0x10D6;
    call(f_003A5FD0, 0x24E9A0, frame.sp + 0x380, 0, 0x20);
    int32_t v141 = call(f_00267A50, 0x24E9A8, v24);
    i32(frame.sp + 0x388) = 0x1452;
    i32(frame.sp + 0x380) = v141;
    i32(frame.sp + 0x384) = 0x10D7;
    call(f_003A5FD0, 0x24E9CC, frame.sp + 0x3A0, 0, 0x20);
    i32(frame.sp + 0x3A4) = 0x1452;
    i32(frame.sp + 0x3A0) = 0x10D8;
    call(f_003A5FD0, 0x24E9E8, frame.sp + 0x3C0, 0, 0x20);
    i32(frame.sp + 0x3C4) = 0x1452;
    i32(frame.sp + 0x3C0) = 0x10D9;
    call(f_003A5FD0, 0x24EA04, frame.sp + 0x3E0, 0, 0x20);
    i32(frame.sp + 0x3E4) = 0x1452;
    i32(frame.sp + 0x3E0) = 0x144A;
    call(f_003A5FD0, 0x24EA20, frame.sp + 0x400, 0, 0x20);
    i32(frame.sp + 0x404) = 0x1452;
    i32(frame.sp + 0x400) = 0x144B;
    call(f_003A5FD0, 0x24EA3C, frame.sp + 0x420, 0, 0x20);
    i32(frame.sp + 0x424) = 0x1452;
    i32(frame.sp + 0x420) = 0x144C;
    int32_t v181 = frame.sp;
    for (;;) {
        uint64_t v186 = u64(v23 + 8);
        uint64_t v187 = u64(v23 + 0x10);
        uint64_t v188 = u64(v23 + 0x18);
        u64(v181) = u64(v23);
        u64(v181 + 8) = v186;
        u64(v181 + 0x10) = v187;
        u64(v181 + 0x18) = v188;
        v23 += 0x20;
        v181 += 0x20;
        if (v23 == frame.sp + 0x440) {
            if (announcer::uses_copy() == 0) {
                v192 = 0x3D7220;
            } else {
                v192 = 0x4A15A8;
            }
            uint64_t v194 = u64(v192 + 8);
            uint64_t v195 = u64(v192 + 0x10);
            u64(frame.sp + 0x220) = u64(v192);
            u64(frame.sp + 0x228) = v194;
            u64(frame.sp + 0x230) = v195;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x260) = u64(frame.sp + 0x220);
                u64(frame.sp + 0x268) = u64(frame.sp + 0x228);
                u64(frame.sp + 0x270) = u64(frame.sp + 0x230);
                announcer::spoke() = call(f_0023ECC0, 0x24EB20, frame.sp, 0x11, frame.sp + 0x260);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0024E798, 0)

// AnnounceNode310Say
static void decomp_0024EB58(void) {
    Frame frame(0x1A0);
    int32_t v77;
    int32_t driver = call(f_001BBEE8, 0x24EB8C, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x24EBA0, driver);
    int32_t v23 = frame.sp + 0xA0;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x24EBB8, v23, 0, 0x20);
    i32(frame.sp + 0xA4) = 0x1452;
    i32(frame.sp + 0xA0) = 0x10E7;
    call(f_003A5FD0, 0x24EBD4, frame.sp + 0xC0, 0, 0x20);
    i32(frame.sp + 0xC4) = 0x1452;
    i32(frame.sp + 0xC0) = 0x10E8;
    call(f_003A5FD0, 0x24EBF0, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE0) = 0x10E9;
    int32_t v48 = call(f_00267A50, 0x24EC04, v24);
    i32(frame.sp + 0xEC) = 0x1452;
    i32(frame.sp + 0xE4) = v48;
    i32(frame.sp + 0xE8) = 0x10EA;
    call(f_003A5FD0, 0x24EC24, frame.sp + 0x100, 0, 0x20);
    i32(frame.sp + 0x104) = 0x1452;
    i32(frame.sp + 0x100) = 0x10EB;
    call(f_003A5FD0, 0x24EC40, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0x10ED;
    int32_t v66 = frame.sp;
    for (;;) {
        uint64_t v71 = u64(v23 + 8);
        uint64_t v72 = u64(v23 + 0x10);
        uint64_t v73 = u64(v23 + 0x18);
        u64(v66) = u64(v23);
        u64(v66 + 8) = v71;
        u64(v66 + 0x10) = v72;
        u64(v66 + 0x18) = v73;
        v23 += 0x20;
        v66 += 0x20;
        if (v23 == frame.sp + 0x140) {
            if (announcer::uses_copy() == 0) {
                v77 = 0x3D7220;
            } else {
                v77 = 0x4A15A8;
            }
            uint64_t v79 = u64(v77 + 8);
            uint64_t v80 = u64(v77 + 0x10);
            u64(frame.sp + 0xA0) = u64(v77);
            u64(frame.sp + 0xA8) = v79;
            u64(frame.sp + 0xB0) = v80;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x24ED24, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0024EB58, 0)

// AnnounceNode312Say
static void decomp_0024ED60(void) {
    Frame frame(0x1A0);
    int32_t v76;
    int32_t driver = call(f_001BBEE8, 0x24ED94, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x24EDA8, driver);
    int32_t v23 = frame.sp + 0xA0;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x24EDC0, v23, 0, 0x20);
    i32(frame.sp + 0xA4) = 0x1452;
    i32(frame.sp + 0xA0) = 0x10EE;
    call(f_003A5FD0, 0x24EDDC, frame.sp + 0xC0, 0, 0x20);
    i32(frame.sp + 0xC4) = 0x1452;
    i32(frame.sp + 0xC0) = 0x1444;
    call(f_003A5FD0, 0x24EDF8, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE4) = 0x1452;
    i32(frame.sp + 0xE0) = 0x1445;
    call(f_003A5FD0, 0x24EE14, frame.sp + 0x100, 0, 0x20);
    i32(frame.sp + 0x100) = 0x1446;
    int32_t v55 = call(f_00267A40, 0x24EE28, v24);
    i32(frame.sp + 0x108) = 0x1452;
    i32(frame.sp + 0x104) = v55;
    call(f_003A5FD0, 0x24EE40, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0x1447;
    int32_t v65 = frame.sp;
    for (;;) {
        uint64_t v70 = u64(v23 + 8);
        uint64_t v71 = u64(v23 + 0x10);
        uint64_t v72 = u64(v23 + 0x18);
        u64(v65) = u64(v23);
        u64(v65 + 8) = v70;
        u64(v65 + 0x10) = v71;
        u64(v65 + 0x18) = v72;
        v23 += 0x20;
        v65 += 0x20;
        if (v23 == frame.sp + 0x140) {
            if (announcer::uses_copy() == 0) {
                v76 = 0x3D7220;
            } else {
                v76 = 0x4A15A8;
            }
            uint64_t v78 = u64(v76 + 8);
            uint64_t v79 = u64(v76 + 0x10);
            u64(frame.sp + 0xA0) = u64(v76);
            u64(frame.sp + 0xA8) = v78;
            u64(frame.sp + 0xB0) = v79;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x24EF24, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(0024ED60, 0)

// AnnounceNode410Say
static void decomp_0024EF60(void) {
    Frame frame(0x2D0);
    int32_t v109;
    int32_t driver = call(f_001BBEE8, 0x24EF8C, announcer_facts::accident_car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x24EFA0, driver);
    int32_t v21 = frame.sp + 0x140;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x24EFB8, v21, 0, 0x20);
    int32_t v30 = call(f_00267A30, 0x24EFC0, v22);
    i32(frame.sp + 0x148) = 0x1452;
    i32(frame.sp + 0x140) = v30;
    i32(frame.sp + 0x144) = 0x113B;
    call(f_003A5FD0, 0x24EFE4, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x164) = 0x1452;
    i32(frame.sp + 0x160) = 0x1141;
    call(f_003A5FD0, 0x24F000, frame.sp + 0x180, 0, 0x20);
    i32(frame.sp + 0x184) = 0x1452;
    i32(frame.sp + 0x180) = 0x1137;
    call(f_003A5FD0, 0x24F01C, frame.sp + 0x1A0, 0, 0x20);
    i32(frame.sp + 0x1A4) = 0x1452;
    i32(frame.sp + 0x1A0) = 0x1138;
    call(f_003A5FD0, 0x24F038, frame.sp + 0x1C0, 0, 0x20);
    i32(frame.sp + 0x1C4) = 0x1452;
    i32(frame.sp + 0x1C0) = 0x1139;
    call(f_003A5FD0, 0x24F054, frame.sp + 0x1E0, 0, 0x20);
    i32(frame.sp + 0x1E4) = 0x1452;
    i32(frame.sp + 0x1E0) = 0x113A;
    call(f_003A5FD0, 0x24F070, frame.sp + 0x200, 0, 0x20);
    i32(frame.sp + 0x204) = 0x1452;
    i32(frame.sp + 0x200) = 0x113C;
    call(f_003A5FD0, 0x24F08C, frame.sp + 0x220, 0, 0x20);
    i32(frame.sp + 0x224) = 0x1452;
    i32(frame.sp + 0x220) = 0x113D;
    call(f_003A5FD0, 0x24F0A8, frame.sp + 0x240, 0, 0x20);
    i32(frame.sp + 0x244) = 0x1452;
    i32(frame.sp + 0x240) = 0x113E;
    call(f_003A5FD0, 0x24F0C4, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x264) = 0x1452;
    i32(frame.sp + 0x260) = 0x1140;
    int32_t v98 = frame.sp;
    for (;;) {
        uint64_t v103 = u64(v21 + 8);
        uint64_t v104 = u64(v21 + 0x10);
        uint64_t v105 = u64(v21 + 0x18);
        u64(v98) = u64(v21);
        u64(v98 + 8) = v103;
        u64(v98 + 0x10) = v104;
        u64(v98 + 0x18) = v105;
        v21 += 0x20;
        v98 += 0x20;
        if (v21 == frame.sp + 0x280) {
            if (announcer::uses_copy() == 0) {
                v109 = 0x3D7220;
            } else {
                v109 = 0x4A15A8;
            }
            uint64_t v112 = u64(v109 + 8);
            uint64_t v113 = u64(v109 + 0x10);
            u64(frame.sp + 0x140) = u64(v109);
            u64(frame.sp + 0x148) = v112;
            u64(frame.sp + 0x150) = v113;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x180) = u64(frame.sp + 0x140);
                u64(frame.sp + 0x188) = u64(frame.sp + 0x148);
                u64(frame.sp + 0x190) = u64(frame.sp + 0x150);
                announcer::spoke() = call(f_0023ECC0, 0x24F1AC, frame.sp, 0xA, frame.sp + 0x180);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0024EF60, 0)

// AnnounceNode411Say
static void decomp_0024F1E0(void) {
    Frame frame(0x110);
    int32_t v68;
    int32_t driver = call(f_001BBEE8, 0x24F20C, announcer_facts::accident_car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x24F220, driver);
    int32_t v21 = frame.sp + 0x60;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x24F238, v21, 0, 0x20);
    int32_t v30 = call(f_00267A30, 0x24F240, v22);
    i32(frame.sp + 0x68) = 0x1452;
    i32(frame.sp + 0x60) = v30;
    i32(frame.sp + 0x64) = 0x1142;
    call(f_003A5FD0, 0x24F260, frame.sp + 0x80, 0, 0x20);
    int32_t v41 = call(f_00267A30, 0x24F268, v22);
    i32(frame.sp + 0x88) = 0x1452;
    i32(frame.sp + 0x80) = v41;
    i32(frame.sp + 0x84) = 0x1143;
    call(f_003A5FD0, 0x24F288, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA0) = call(f_00267A30, 0x24F290, v22);
    i32(frame.sp + 0xA4) = 0x1144;
    int32_t v57 = frame.sp;
    i32(frame.sp + 0xA8) = 0x1452;
    for (;;) {
        uint64_t v62 = u64(v21 + 8);
        uint64_t v63 = u64(v21 + 0x10);
        uint64_t v64 = u64(v21 + 0x18);
        u64(v57) = u64(v21);
        u64(v57 + 8) = v62;
        u64(v57 + 0x10) = v63;
        u64(v57 + 0x18) = v64;
        v21 += 0x20;
        v57 += 0x20;
        if (v21 == frame.sp + 0xC0) {
            if (announcer::uses_copy() == 0) {
                v68 = 0x3D7220;
            } else {
                v68 = 0x4A15A8;
            }
            uint64_t v71 = u64(v68 + 8);
            uint64_t v72 = u64(v68 + 0x10);
            u64(frame.sp + 0x60) = u64(v68);
            u64(frame.sp + 0x68) = v71;
            u64(frame.sp + 0x70) = v72;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x24F380, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0024F1E0, 0)

// AnnounceNode412Say
static void decomp_0024F3B8(void) {
    Frame frame(0x2D0);
    int32_t v113;
    int32_t driver = call(f_001BBEE8, 0x24F3E4, announcer_facts::accident_car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x24F3F8, driver);
    int32_t v21 = frame.sp + 0x140;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x24F410, v21, 0, 0x20);
    i32(frame.sp + 0x144) = 0x1452;
    i32(frame.sp + 0x140) = 0x1146;
    call(f_003A5FD0, 0x24F42C, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x164) = 0x1452;
    i32(frame.sp + 0x160) = 0x1148;
    call(f_003A5FD0, 0x24F448, frame.sp + 0x180, 0, 0x20);
    int32_t v44 = call(f_00267A50, 0x24F450, v22);
    i32(frame.sp + 0x188) = 0x1452;
    i32(frame.sp + 0x180) = v44;
    i32(frame.sp + 0x184) = 0x1149;
    call(f_003A5FD0, 0x24F470, frame.sp + 0x1A0, 0, 0x20);
    i32(frame.sp + 0x1A4) = 0x1452;
    i32(frame.sp + 0x1A0) = 0x114D;
    call(f_003A5FD0, 0x24F48C, frame.sp + 0x1C0, 0, 0x20);
    i32(frame.sp + 0x1C4) = 0x1452;
    i32(frame.sp + 0x1C0) = 0x1145;
    call(f_003A5FD0, 0x24F4A8, frame.sp + 0x1E0, 0, 0x20);
    i32(frame.sp + 0x1E4) = 0x1452;
    i32(frame.sp + 0x1E0) = 0x1147;
    call(f_003A5FD0, 0x24F4C4, frame.sp + 0x200, 0, 0x20);
    i32(frame.sp + 0x204) = 0x1452;
    i32(frame.sp + 0x200) = 0x114A;
    call(f_003A5FD0, 0x24F4E0, frame.sp + 0x220, 0, 0x20);
    i32(frame.sp + 0x224) = 0x1452;
    i32(frame.sp + 0x220) = 0x114B;
    call(f_003A5FD0, 0x24F4FC, frame.sp + 0x240, 0, 0x20);
    int32_t v90 = call(f_00267A50, 0x24F504, v22);
    i32(frame.sp + 0x248) = 0x1452;
    i32(frame.sp + 0x240) = v90;
    i32(frame.sp + 0x244) = 0x114C;
    call(f_003A5FD0, 0x24F528, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x264) = 0x1452;
    i32(frame.sp + 0x260) = 0x1449;
    int32_t v102 = frame.sp;
    for (;;) {
        uint64_t v107 = u64(v21 + 8);
        uint64_t v108 = u64(v21 + 0x10);
        uint64_t v109 = u64(v21 + 0x18);
        u64(v102) = u64(v21);
        u64(v102 + 8) = v107;
        u64(v102 + 0x10) = v108;
        u64(v102 + 0x18) = v109;
        v21 += 0x20;
        v102 += 0x20;
        if (v21 == frame.sp + 0x280) {
            if (announcer::uses_copy() == 0) {
                v113 = 0x3D7220;
            } else {
                v113 = 0x4A15A8;
            }
            uint64_t v116 = u64(v113 + 8);
            uint64_t v117 = u64(v113 + 0x10);
            u64(frame.sp + 0x140) = u64(v113);
            u64(frame.sp + 0x148) = v116;
            u64(frame.sp + 0x150) = v117;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x180) = u64(frame.sp + 0x140);
                u64(frame.sp + 0x188) = u64(frame.sp + 0x148);
                u64(frame.sp + 0x190) = u64(frame.sp + 0x150);
                announcer::spoke() = call(f_0023ECC0, 0x24F610, frame.sp, 0xA, frame.sp + 0x180);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0024F3B8, 0)

// AnnounceNode413Say
static void decomp_0024F648(void) {
    Frame frame(0x190);
    int32_t v74;
    int32_t driver = call(f_001BBEE8, 0x24F674, announcer_facts::accident_car());
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x24F688, driver);
    int32_t v21 = frame.sp + 0xA0;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x24F6A0, v21, 0, 0x20);
    int32_t v30 = call(f_00267A50, 0x24F6A8, v22);
    i32(frame.sp + 0xA8) = 0x1452;
    i32(frame.sp + 0xA0) = v30;
    i32(frame.sp + 0xA4) = 0x114F;
    call(f_003A5FD0, 0x24F6CC, frame.sp + 0xC0, 0, 0x20);
    i32(frame.sp + 0xC4) = 0x1452;
    i32(frame.sp + 0xC0) = 0x114E;
    call(f_003A5FD0, 0x24F6E8, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE4) = 0x1452;
    i32(frame.sp + 0xE0) = 0x1150;
    call(f_003A5FD0, 0x24F704, frame.sp + 0x100, 0, 0x20);
    i32(frame.sp + 0x104) = 0x1452;
    i32(frame.sp + 0x100) = 0x1151;
    call(f_003A5FD0, 0x24F720, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0x1152;
    int32_t v63 = frame.sp;
    for (;;) {
        uint64_t v68 = u64(v21 + 8);
        uint64_t v69 = u64(v21 + 0x10);
        uint64_t v70 = u64(v21 + 0x18);
        u64(v63) = u64(v21);
        u64(v63 + 8) = v68;
        u64(v63 + 0x10) = v69;
        u64(v63 + 0x18) = v70;
        v21 += 0x20;
        v63 += 0x20;
        if (v21 == frame.sp + 0x140) {
            if (announcer::uses_copy() == 0) {
                v74 = 0x3D7220;
            } else {
                v74 = 0x4A15A8;
            }
            uint64_t v77 = u64(v74 + 8);
            uint64_t v78 = u64(v74 + 0x10);
            u64(frame.sp + 0xA0) = u64(v74);
            u64(frame.sp + 0xA8) = v77;
            u64(frame.sp + 0xB0) = v78;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x24F808, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0024F648, 0)

// AnnounceNode421Say
static void decomp_0024F840(void) {
    Frame frame(0x290);
    int32_t v114;
    int32_t driver = call(f_001BBEE8, 0x24F86C, i32(0x3D60F8));
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x24F880, driver);
    int32_t v21 = frame.sp + 0x120;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x24F898, v21, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0x116B;
    call(f_003A5FD0, 0x24F8B4, frame.sp + 0x140, 0, 0x20);
    i32(frame.sp + 0x144) = 0x1452;
    i32(frame.sp + 0x140) = 0x1164;
    call(f_003A5FD0, 0x24F8D0, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x164) = 0x1452;
    i32(frame.sp + 0x160) = 0x1165;
    call(f_003A5FD0, 0x24F8EC, frame.sp + 0x180, 0, 0x20);
    i32(frame.sp + 0x184) = 0x1452;
    i32(frame.sp + 0x180) = 0x1166;
    call(f_003A5FD0, 0x24F908, frame.sp + 0x1A0, 0, 0x20);
    int32_t v58 = call(f_00267A50, 0x24F910, v22);
    i32(frame.sp + 0x1A8) = 0x1452;
    i32(frame.sp + 0x1A0) = v58;
    i32(frame.sp + 0x1A4) = 0x1167;
    call(f_003A5FD0, 0x24F930, frame.sp + 0x1C0, 0, 0x20);
    int32_t v69 = call(f_00267A50, 0x24F938, v22);
    i32(frame.sp + 0x1C8) = 0x1452;
    i32(frame.sp + 0x1C0) = v69;
    i32(frame.sp + 0x1C4) = 0x1168;
    call(f_003A5FD0, 0x24F958, frame.sp + 0x1E0, 0, 0x20);
    i32(frame.sp + 0x1E0) = 0x1169;
    int32_t v81 = call(f_00267A40, 0x24F968, v22);
    i32(frame.sp + 0x1E8) = 0x1452;
    i32(frame.sp + 0x1E4) = v81;
    call(f_003A5FD0, 0x24F980, frame.sp + 0x200, 0, 0x20);
    int32_t v91 = call(f_00267A50, 0x24F988, v22);
    i32(frame.sp + 0x208) = 0x1452;
    i32(frame.sp + 0x200) = v91;
    i32(frame.sp + 0x204) = 0x116A;
    call(f_003A5FD0, 0x24F9AC, frame.sp + 0x220, 0, 0x20);
    i32(frame.sp + 0x224) = 0x1452;
    i32(frame.sp + 0x220) = 0x1161;
    int32_t v103 = frame.sp;
    for (;;) {
        uint64_t v108 = u64(v21 + 8);
        uint64_t v109 = u64(v21 + 0x10);
        uint64_t v110 = u64(v21 + 0x18);
        u64(v103) = u64(v21);
        u64(v103 + 8) = v108;
        u64(v103 + 0x10) = v109;
        u64(v103 + 0x18) = v110;
        v21 += 0x20;
        v103 += 0x20;
        if (v21 == frame.sp + 0x240) {
            if (announcer::uses_copy() == 0) {
                v114 = 0x3D7220;
            } else {
                v114 = 0x4A15A8;
            }
            uint64_t v117 = u64(v114 + 8);
            uint64_t v118 = u64(v114 + 0x10);
            u64(frame.sp + 0x120) = u64(v114);
            u64(frame.sp + 0x128) = v117;
            u64(frame.sp + 0x130) = v118;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x160) = u64(frame.sp + 0x120);
                u64(frame.sp + 0x168) = u64(frame.sp + 0x128);
                u64(frame.sp + 0x170) = u64(frame.sp + 0x130);
                announcer::spoke() = call(f_0023ECC0, 0x24FA94, frame.sp, 9, frame.sp + 0x160);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0024F840, 0)

// AnnounceNode424Say
static void decomp_0024FAC8(void) {
    Frame frame(0x160);
    int32_t v4;
    int32_t v6;
    int32_t v8;
    int32_t v24;
    int32_t driver;
    int32_t v96;
    int32_t v97;
    uint64_t v99;
    uint64_t v100;
    int32_t v37;
    uint64_t v101;
    int32_t v41;
    int32_t v106;
    uint64_t v109;
    uint64_t v110;
    int32_t driver2;
    int32_t v54;
    v4 = -1;
    v6 = -1;
    v8 = 0;
    for (;;) {
        v24 = announcer::car_count();
        if (v8 >= announcer::car_count()) {
L24FB5C:
            for (;;) {
                v41 = frame.sp + 0x60;
                if (v8 >= v24) break;
                if (call(f_00258080, 0x24FB70, v8) != 0) {
                    ++v8;
                    goto L24FB58;
                }
                driver2 = call(f_001BBEE8, 0x24FB80, v8);
                v54 = call_at(i32(i32(driver2) + 0x1C), 0x24FB94, driver2);
                v4 = i32(v54 + 0x248);
                v41 = frame.sp + 0x60;
                break;
            }
            call(f_003A5FD0, 0x24FBB0, v41, 0, 0x20);
            i32(frame.sp + 0x60) = call(f_00267A50, 0x24FBB8, v6);
            i32(frame.sp + 0x64) = 0x116E;
            i32(frame.sp + 0x68) = call(f_00267A50, 0x24FBCC, v4);
            i32(frame.sp + 0x6C) = 0x116F;
            i32(frame.sp + 0x70) = 0x1452;
            call(f_003A5FD0, 0x24FBEC, frame.sp + 0x80, 0, 0x20);
            i32(frame.sp + 0x80) = call(f_00267A50, 0x24FBF4, v6);
            i32(frame.sp + 0x84) = 0x1170;
            i32(frame.sp + 0x88) = call(f_00267A50, 0x24FC08, v4);
            i32(frame.sp + 0x8C) = 0x1171;
            i32(frame.sp + 0x90) = 0x1452;
            call(f_003A5FD0, 0x24FC28, frame.sp + 0xA0, 0, 0x20);
            i32(frame.sp + 0xA4) = 0x1452;
            i32(frame.sp + 0xA0) = 0x1172;
            v96 = frame.sp + 0x60;
            v97 = frame.sp;
            for (;;) {
                v99 = u64(v96 + 8);
                v100 = u64(v96 + 0x10);
                v101 = u64(v96 + 0x18);
                u64(v97) = u64(v96);
                u64(v97 + 8) = v99;
                u64(v97 + 0x10) = v100;
                u64(v97 + 0x18) = v101;
                v96 += 0x20;
                v97 += 0x20;
                if (v96 == frame.sp + 0xC0) {
                    if (announcer::uses_copy() == 0) {
                        v106 = 0x3D7220;
                    } else {
                        v106 = 0x4A15A8;
                    }
                    v109 = u64(v106 + 8);
                    v110 = u64(v106 + 0x10);
                    u64(frame.sp + 0x60) = u64(v106);
                    u64(frame.sp + 0x68) = v109;
                    u64(frame.sp + 0x70) = v110;
                    if (announcer::spoke() == 0) {
                        u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                        u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                        u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                        announcer::spoke() = call(f_0023ECC0, 0x24FD0C, frame.sp, 3, frame.sp + 0xA0);
                        announcer::event() = 0;
                        announcer::walks_on() = 0;
                    }
                    announcer::node() = -1;
                    return ret(-1);
                }
            }
        } else {
            if (call(f_00258080, 0x24FB30, v8) == 0) {
                driver = call(f_001BBEE8, 0x24FB40, v8);
                ++v8;
                v37 = call_at(i32(i32(driver) + 0x1C), 0x24FB54, driver);
                v6 = i32(v37 + 0x248);
                break;
            }
            ++v8;
        }
    }
L24FB58:
    v24 = announcer::car_count();
    goto L24FB5C;
}
DECOMP_PORT(0024FAC8, 0)

// AnnounceNode430Say
static void decomp_0024FD60(void) {
    Frame frame(0x1D0);
    int32_t v85;
    int32_t driver = call(f_001BBEE8, 0x24FD9C, u8(i32(0x3D6100) + 0x4A0CE8));
    int32_t v22 = call_at(i32(i32(driver) + 0x1C), 0x24FDB0, driver);
    int32_t v25 = frame.sp + 0xC0;
    int32_t v26 = i32(v22 + 0x248);
    call(f_003A5FD0, 0x24FDC8, v25, 0, 0x20);
    i32(frame.sp + 0xC4) = 0x1452;
    i32(frame.sp + 0xC0) = 0x117C;
    call(f_003A5FD0, 0x24FDE4, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE4) = 0x1452;
    i32(frame.sp + 0xE0) = 0x117D;
    call(f_003A5FD0, 0x24FE00, frame.sp + 0x100, 0, 0x20);
    i32(frame.sp + 0x104) = 0x1452;
    i32(frame.sp + 0x100) = 0x117E;
    call(f_003A5FD0, 0x24FE1C, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0x1177;
    call(f_003A5FD0, 0x24FE38, frame.sp + 0x140, 0, 0x20);
    int32_t v62 = call(f_00267A50, 0x24FE40, v26);
    i32(frame.sp + 0x148) = 0x1452;
    i32(frame.sp + 0x140) = v62;
    i32(frame.sp + 0x144) = 0x1179;
    call(f_003A5FD0, 0x24FE64, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x164) = 0x1452;
    i32(frame.sp + 0x160) = 0x117B;
    int32_t v74 = frame.sp;
    for (;;) {
        uint64_t v79 = u64(v25 + 8);
        uint64_t v80 = u64(v25 + 0x10);
        uint64_t v81 = u64(v25 + 0x18);
        u64(v74) = u64(v25);
        u64(v74 + 8) = v79;
        u64(v74 + 0x10) = v80;
        u64(v74 + 0x18) = v81;
        v25 += 0x20;
        v74 += 0x20;
        if (v25 == frame.sp + 0x180) {
            if (announcer::uses_copy() == 0) {
                v85 = 0x3D7220;
            } else {
                v85 = 0x4A15A8;
            }
            uint64_t v88 = u64(v85 + 8);
            uint64_t v89 = u64(v85 + 0x10);
            u64(frame.sp + 0xC0) = u64(v85);
            u64(frame.sp + 0xC8) = v88;
            u64(frame.sp + 0xD0) = v89;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                announcer::spoke() = call(f_0023ECC0, 0x24FF4C, frame.sp, 6, frame.sp + 0x100);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0024FD60, 0)

// AnnounceNode431Say
static void decomp_0024FF80(void) {
    Frame frame(0x2D0);
    int32_t v141;
    int32_t driver = call(f_001BBEE8, 0x24FFBC, u8(i32(0x3D6100) + 0x4A0CE8));
    int32_t v22 = call_at(i32(i32(driver) + 0x1C), 0x24FFD0, driver);
    int32_t v25 = frame.sp + 0x140;
    int32_t v26 = i32(v22 + 0x248);
    call(f_003A5FD0, 0x24FFE8, v25, 0, 0x20);
    int32_t v34 = call(f_00267A30, 0x24FFF0, v26);
    i32(frame.sp + 0x148) = 0x1452;
    i32(frame.sp + 0x140) = v34;
    i32(frame.sp + 0x144) = 0x1180;
    call(f_003A5FD0, 0x250010, frame.sp + 0x160, 0, 0x20);
    int32_t v45 = call(f_00267A50, 0x250018, v26);
    i32(frame.sp + 0x168) = 0x1452;
    i32(frame.sp + 0x160) = v45;
    i32(frame.sp + 0x164) = 0x1181;
    call(f_003A5FD0, 0x250038, frame.sp + 0x180, 0, 0x20);
    int32_t v56 = call(f_00267A30, 0x250040, v26);
    i32(frame.sp + 0x188) = 0x1452;
    i32(frame.sp + 0x180) = v56;
    i32(frame.sp + 0x184) = 0x1182;
    call(f_003A5FD0, 0x250060, frame.sp + 0x1A0, 0, 0x20);
    i32(frame.sp + 0x1A4) = 0x1452;
    i32(frame.sp + 0x1A0) = 0x1183;
    call(f_003A5FD0, 0x25007C, frame.sp + 0x1C0, 0, 0x20);
    int32_t v74 = call(f_00267A50, 0x250084, v26);
    i32(frame.sp + 0x1C8) = 0x1452;
    i32(frame.sp + 0x1C0) = v74;
    i32(frame.sp + 0x1C4) = 0x1184;
    call(f_003A5FD0, 0x2500A4, frame.sp + 0x1E0, 0, 0x20);
    i32(frame.sp + 0x1E4) = 0x1452;
    i32(frame.sp + 0x1E0) = 0x1185;
    call(f_003A5FD0, 0x2500C0, frame.sp + 0x200, 0, 0x20);
    int32_t v92 = call(f_00267A50, 0x2500C8, v26);
    i32(frame.sp + 0x208) = 0x1452;
    i32(frame.sp + 0x200) = v92;
    i32(frame.sp + 0x204) = 0x1186;
    call(f_003A5FD0, 0x2500E8, frame.sp + 0x220, 0, 0x20);
    int32_t v103 = call(f_00267A50, 0x2500F0, v26);
    i32(frame.sp + 0x228) = 0x1452;
    i32(frame.sp + 0x220) = v103;
    i32(frame.sp + 0x224) = 0x1187;
    call(f_003A5FD0, 0x250110, frame.sp + 0x240, 0, 0x20);
    int32_t v114 = call(f_00267A50, 0x250118, v26);
    i32(frame.sp + 0x248) = 0x1452;
    i32(frame.sp + 0x240) = v114;
    i32(frame.sp + 0x244) = 0x1188;
    call(f_003A5FD0, 0x250138, frame.sp + 0x260, 0, 0x20);
    i32(frame.sp + 0x260) = call(f_00267A30, 0x250140, v26);
    i32(frame.sp + 0x264) = 0x117F;
    int32_t v130 = frame.sp;
    i32(frame.sp + 0x268) = 0x1452;
    for (;;) {
        uint64_t v135 = u64(v25 + 8);
        uint64_t v136 = u64(v25 + 0x10);
        uint64_t v137 = u64(v25 + 0x18);
        u64(v130) = u64(v25);
        u64(v130 + 8) = v135;
        u64(v130 + 0x10) = v136;
        u64(v130 + 0x18) = v137;
        v25 += 0x20;
        v130 += 0x20;
        if (v25 == frame.sp + 0x280) {
            if (announcer::uses_copy() == 0) {
                v141 = 0x3D7220;
            } else {
                v141 = 0x4A15A8;
            }
            uint64_t v144 = u64(v141 + 8);
            uint64_t v145 = u64(v141 + 0x10);
            u64(frame.sp + 0x140) = u64(v141);
            u64(frame.sp + 0x148) = v144;
            u64(frame.sp + 0x150) = v145;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x180) = u64(frame.sp + 0x140);
                u64(frame.sp + 0x188) = u64(frame.sp + 0x148);
                u64(frame.sp + 0x190) = u64(frame.sp + 0x150);
                announcer::spoke() = call(f_0023ECC0, 0x250230, frame.sp, 0xA, frame.sp + 0x180);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0024FF80, 0)
