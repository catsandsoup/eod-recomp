// The original network car.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0012DC38(void), f_0012E7D0(void), f_00133568(void), f_00138EC8(void), f_00139E10(void), f_0013B948(void), f_0013C2B0(void);
void f_0013CE60(void), f_00176768(void), f_001796E0(void), f_00179A08(void), f_0017AF58(void), f_0017AF80(void), f_00185390(void);
void f_00185470(void), f_00187168(void), f_00187210(void), f_00187BC8(void), f_0018AA50(void), f_0018AA58(void), f_0018AA60(void);
void f_0018AA68(void), f_0018AA70(void), f_0018AA80(void), f_001A1F88(void), f_001A2088(void), f_001A29A8(void), f_001A3118(void);
void f_001A3888(void), f_001A3A80(void), f_001A41B8(void), f_001A6640(void), f_001A6678(void), f_001A6728(void), f_001B63E8(void);
void f_001BBEE8(void), f_001D8F58(void), f_00210F98(void), f_00212500(void), f_00212600(void), f_00212778(void), f_002CE180(void);
void f_002CE220(void), f_002CE228(void), f_002CE230(void), f_002CE238(void), f_002CE240(void), f_002CE250(void), f_00330790(void);
void f_00331DF0(void), f_00337718(void), f_003A2840(void), f_003A2898(void), f_003A2900(void), f_003A2BA8(void), f_003A30D0(void);
void f_003A3CC8(void), f_003A5ECC(void), f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_001A2E10(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v7 = self + 0x94;
    if (i32(self + 0x1C0C) == 0) {
        v8 = 0x3D0000;
        if (((i32(kRaceTick) + i32(self + 0x1DC)) & 0x1F) != 0) return ret(v8);
        v7 = self + 0x94;
    }
    int32_t v15 = i32(self + 0x90);
    u64(frame.sp) = u64(self + 0x88);
    i32(frame.sp + 8) = v15;
    if (call(f_00212600, 0x1A2E6C, v7, frame.sp) != 0) {
        i32(self + 0x1C0C) = 0;
    } else {
        i32(self + 0x1C0C) = i32(self + 0x1C0C) + 1;
    }
    v8 = i32(self + 0x1C0C) < 0xB;
    if (v8 == 0) {
        v8 = call(f_001B63E8, 0x1A2E9C, i32(self + 0x1DC), self);
        i32(self + 0x1C0C) = 0;
    }
    return ret(v8);
}
DECOMP_PORT(001A2E10, 0)

static void decomp_001A2EB0(void) {
    Frame frame(0x30);
    int32_t v13 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0x1C1C);
    if (v7 != 0) v13 = call_at(i32(i32(v7) + 0x30), 0x1A2EE0, v7, b);
    i32(self + 0x1C1C) = b;
    if (b != 0) {
        call_at(i32(i32(b) + 0x10), 0x1A2EFC, b, self);
        int32_t v24 = i32(self + 0x1C1C);
        v13 = call_at(i32(i32(v24) + 0x2C), 0x1A2F10, v24);
    }
    return ret(v13);
}
DECOMP_PORT(001A2EB0, kDiffNoResult)

static void decomp_001A2F28(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x1C08) = 0;
    call(f_00185470, 0x1A2F48, self, b);
    call(f_002CE250, 0x1A2F54);
    i32(self + 0x1C18) = 0;
    i32(self + 0x1C10) = 0;
    i32(self + 0x1C0C) = 0;
    call(f_001A1F88, 0x1A2F6C, self, 0);
    int32_t v22 = i32(self + 0x1C1C);
    call_at(i32(i32(v22) + 0xC), 0x1A2F84, v22, self, b);
    int32_t v31 = i32(self + 0x1C1C);
    call_at(i32(i32(v31) + 0x2C), 0x1A2F98, v31);
    i32(self + 0x1C24) = 1;
    i32(self + 0x1C28) = 0;
    i32(self + 0x1C30) = 0;
    i32(self + 0x1C2C) = 0;
    int32_t v40 = call(f_00176768, 0x1A2FB4);
    i32(self + 0x1C20) = i32(v40 + 0x14) == 0x100210F;
    return ret(0x100210F);
}
DECOMP_PORT(001A2F28, 0)

static void decomp_001A2FE0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00185390, 0x1A2FFC, self);
    i32(self + 0x1C1C) = b;
    i32(self + 0x98) = 0x3FB058;
    return ret(self);
}
DECOMP_PORT(001A2FE0, 0)

static void decomp_001A3028(void) {
    const int32_t self = arg(0);
    return tail(f_001A29A8, self);
}
DECOMP_PORT(001A3028, kDiffNoResult)

static void decomp_001A3030(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1C08));
}
DECOMP_PORT(001A3030, 0)

static void decomp_001A3038(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1C1C));
}
DECOMP_PORT(001A3038, 0)

static void decomp_001A3040(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00185390, 0x1A3054, self);
    i32(self + 0x98) = 0x3FB270;
    int32_t v14 = self + 0x1C14;
    int32_t v15 = 2;
    for (;;) {
        i32(v14 + 8) = 0;
        i32(v14 + 4) = 0;
        i32(v14) = 0;
        v14 += 0xC;
        --v15;
        if (v15 == -1) {
            i32(self + 0x1C38) = 0;
            i32(self + 0x1C40) = 0;
            i32(self + 0x1C3C) = 0;
            int32_t v18 = 0x1D;
            for (;;) {
                v18 -= 0x1E;
                if (v18 == -1) {
                    i32(self + 0x2058) = 0;
                    f32(self + 0x1C8C) = 1.0f;
                    f32(self + 0x1C94) = 1.0f;
                    f32(self + 0x1C90) = 1.0f;
                    return ret(self);
                }
            }
        }
    }
}
DECOMP_PORT(001A3040, 0)

static void decomp_001A30F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00187210, 0x1A3104, self);
    return tail(frame, f_001A3118, self);
}
DECOMP_PORT(001A30F0, 0)

static void decomp_001A3118(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(self + 0x1C78) = 0;
    i32(self + 0x20B8) = 4;
    int32_t v8 = call(f_00337718, 0x1A3138);
    f32(frame.sp + 4) = 0.05f;
    f32(frame.sp + 8) = 0.1f;
    f32(frame.sp) = 0.1f;
    f32(0x4827E4) = 0.1f;
    f32(0x4827E0) = 0.05f;
    f32(0x4827E8) = 0.3f;
    i32(self + 0x20BC) = v8;
    i32(self + 0x1C64) = (int32_t)0xFFF0BDC0u;
    f32(self + 0x1C44) = 0.3f;
    int32_t v26 = i32(frame.sp + 8);
    u64(self + 0x1C48) = u64(frame.sp);
    i32(self + 0x1C50) = v26;
    u64(self + 0x1C54) = u64(self + 0x1C44);
    u64(self + 0x1C5C) = u64(self + 0x1C4C);
    i32(self + 0x1C68) = 0;
    int32_t v30 = call(f_00337718, 0x1A31D4);
    i32(self + 0x20B4) = 0;
    f32(self + 0x1C6C) = 1.0f;
    f32(self + 0x1C70) = 1.0f;
    i32(self + 0x1C38) = 0;
    i32(self + 0x1C40) = 0;
    i32(self + 0x1C3C) = 0;
    i32(self + 0x1C14) = 0;
    i32(self + 0x1C1C) = 0;
    i32(self + 0x1C18) = 0;
    i32(self + 0x1C20) = 0;
    i32(self + 0x1C28) = 0;
    i32(self + 0x1C24) = 0;
    i32(self + 0x1C2C) = 0;
    i32(self + 0x1C10) = 0;
    i32(self + 0x1C74) = v30;
    i32(self + 0x1C34) = 0;
    i32(self + 0x1C30) = 0;
    int32_t v42 = call(f_003A5FD0, 0x1A3240, i32(self + 0x1C08), 0, 0x114);
    i32(self + 0x20C8) = 0;
    i32(self + 0x20C4) = 0;
    if (i32(self + 0x1C7C) != 0) v42 = call(f_001A6728, 0x1A3258, self);
    return ret(v42);
}
DECOMP_PORT(001A3118, 0)

static void decomp_001A3268(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00185470, 0x1A3290, self, b);
    i32(self + 0x208C) = call(f_001BBEE8, 0x1A3298, i32(self + 0x1DC));
    int32_t v22 = call(f_0012E7D0, 0x1A32AC, 0x114, 0x3FB108 /* "NetCar::pkt array" */);
    i32(self + 0x1C08) = v22;
    i32(self + 0x1C80) = 1;
    i32(self + 0x1C7C) = 0;
    i32(self + 0x1C0C) = v22;
    call(f_001A3118, 0x1A32C8, self);
    f32(self + 0x205C) = 1.0f;
    f32(self + 0x207C) = 1.0f;
    i32(self + 0x2060) = 0;
    i32(self + 0x2064) = 0;
    i32(self + 0x2068) = 0;
    f32(self + 0x206C) = 1.0f;
    i32(self + 0x2070) = 0;
    i32(self + 0x2074) = 0;
    i32(self + 0x2078) = 0;
    i32(self + 0x2080) = 0;
    i32(self + 0x2088) = 0;
    i32(self + 0x2084) = 0;
    int32_t v35 = call(f_002CE238, 0x1A330C);
    i32(self + 0x1BE4) = 1;
    return ret(v35);
}
DECOMP_PORT(001A3268, 0)

static void decomp_001A3330(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v15 = i32(0x3CE7C4);
    i32(self + 0x98) = 0x3FB270;
    if (v15 != -1) {
        call(f_00330790, 0x1A3378, 0x3CE7C4);
        i32(0x3CE7C4) = -1;
    }
    call(f_002CE230, 0x1A3384);
    int32_t v25 = i32(self + 0x1C08);
    if (v25 == 0) {
        i32(self + 0x1C08) = 0;
    } else {
        call(f_0012DC38, 0x1A3398, v25);
        i32(self + 0x1C08) = 0;
    }
    i32(self + 0x1C0C) = 0;
    return tail(frame, f_00187168, self, b);
}
DECOMP_PORT(001A3330, 0)

static void decomp_001A33C8(void) {
    return tail(f_00331DF0, 0x3FB120 /* "Netcar::ProcessState: This can't be meaningful." */);
}
DECOMP_PORT(001A33C8, 0)

static void decomp_001A33D8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v7 = call(f_002CE240, 0x1A33F0);
    int32_t v11 = call(f_002CE180, 0x1A33F8);
    if (v11 == 0) {
        v11 = v7 - i32(self + 0x1C78);
        if (0.06666667f < to_float(v11) * 0.001f) {
            i32(self + 0x1C78) = v7;
            int32_t car = call(f_00179A08, 0x1A344C, 0);
            call(f_001A2088, 0x1A3458, car, frame.sp);
            if (i32(0x3CE7C8) == 0) i32(0x3CE7C8) = 1;
            call(f_002CE228, 0x1A347C);
            call(f_002CE220, 0x1A3494);
            v11 = call(f_001A3A80, 0x1A34A0, self, 0x482760);
        }
    }
    return ret(v11);
}
DECOMP_PORT(001A33D8, 0)

static void decomp_001A34B8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v18;
    int32_t v23;
    int32_t v38;
    int32_t v39;
    int32_t v41;
    int32_t v50;
    Num r74;
    int32_t v95;
    int32_t v99;
    int32_t v103;
    int32_t v133;
    int32_t v138;
    int32_t v150;
    int32_t v161;
    int32_t v162;
    int32_t v190;
    int32_t v201;
    int32_t v203;
    int32_t v208;
    int32_t v211;
    int32_t v213;
    i32(self + 0x1D8) = 0;
    v12 = i32(self + 0x1BA8);
    if (v12 != i32(self + 0x20B8)) i32(self + 0x20BC) = call(f_00337718, 0x1A34FC);
    v18 = call(f_002CE240, 0x1A3508);
    if (i32(self + 0x1C10) <= 0) {
        v41 = call(f_00210F98, 0x1A3574);
        if (v41 != 1) goto L1A35A8;
        v50 = call(f_00337718, 0x1A358C);
        v39 = v50 - i32(self + 0x20BC) < 0x7D1 ? 0 : v41;
    } else {
        v23 = call(f_002CE240, 0x1A3520);
        v38 = 1;
        if (!(2.0f < to_float(v23 - i32(i32(self + 0x1C0C))) * 0.001f)) v38 = 0;
        v39 = v38;
    }
    if (v39 != 0) {
        i32(self + 0x1C10) = 0;
        call(f_0013CE60, 0x1A360C, i32(0x3CD170), i32(self + 0x1DC), 0);
        i32(self + 0x1C7C) = 1;
        call(f_0017AF80, 0x1A3620, self, self + 0x205C);
        i32(self + 0x104) = 0;
        i32(self + 0x10C) = 0;
        i32(self + 0x108) = 0;
        i32(self + 0x110) = 0;
        i32(self + 0x114) = 0;
        i32(self + 0x118) = 0;
        r74 = f32(self + 0x114);
        call(f_0018AA68, 0x1A3650, self, r74);
        call(f_0018AA70, 0x1A365C, self, r74);
        call(f_0018AA60, 0x1A3668, self, r74);
        goto L1A3668;
    }
L1A35A8:
    if (i32(0x3D74A8) == 0) {
        if (i32(self + 0x1C7C) == 0) goto L1A3678;
        v95 = i32(self + 0x208C);
        v99 = call_at(i32(i32(v95) + 0x10), 0x1A35D8, v95);
        if (i32(v99 + 0x50) != 0) {
            v103 = i32(self + 0x1C7C);
            goto L1A366C;
        }
    }
    i32(self + 0x1C7C) = 0;
    i32(self + 0x1C80) = 1;
    i32(self + 0x1C84) = v18;
L1A3668:
    v103 = i32(self + 0x1C7C);
L1A366C:
    if (v103 != 0) {
        v190 = i32(self + 0x2058);
        goto L1A37B8;
    }
L1A3678:
    call(f_0013CE60, 0x1A3694, i32(0x3CD170), i32(self + 0x1DC), 1);
    call(f_002CE240, 0x1A369C);
    if (i32(self + 0x1C10) != 3) {
        if (i32(self + 0x1BA8) == 0) {
            v190 = i32(self + 0x2058);
            goto L1A37B8;
        }
        call(f_00187BC8, 0x1A37B4, self);
    } else {
        call(f_0018AA80, 0x1A36C0, self, Num(f32(i32(self + 0x1C0C) + 0x10)));
        call(f_0018AA58, 0x1A36CC, self, Num(0.0f));
        v133 = i32(i32(self + 0x1C0C) + 0x18);
        if (v133 == -1) {
            v138 = i32(self + 0x20C0);
        } else {
            call(f_0018AA50, 0x1A36E8, self, v133);
            v138 = i32(self + 0x20C0);
        }
        if (v138 != 0) {
            v150 = i32(0x3CD170);
        } else {
            call(f_0018AA60, 0x1A3700, self, Num(0.0f));
            call(f_0018AA68, 0x1A3710, self, Num(f32(i32(self + 0x1C0C) + 0xC)));
            v150 = i32(0x3CD170);
        }
        call(f_0013C2B0, 0x1A371C, v150, i32(self + 0x1DC));
        call(f_00187BC8, 0x1A3724, self);
        if (v12 != 2) {
            v161 = i32(self + 0x1C0C);
        } else {
            if (i32(self + 0x20B8) == 0) {
                i32(self + 0x1C80) = 0;
                goto L1A37B4;
            }
            v161 = i32(self + 0x1C0C);
        }
        v162 = i32(v161);
        if (0.0f < to_float(call(f_002CE240, 0x1A3748) - v162) * 0.001f - 0.7f) i32(self + 0x1C84) = v18 - 0x1F4;
        if (v12 == 0) {
            i32(self + 0x1C80) = 0;
        } else {
            call(f_001A6678, 0x1A379C, self);
            i32(self + 0x1C80) = 0;
        }
    }
L1A37B4:
    v190 = i32(self + 0x2058);
L1A37B8:
    i32(self + 0x20B8) = v12;
    if (v190 != 0x3C) {
        v211 = v190 * 0x10 + self;
        v213 = i32(self + 0x90);
        u64(v211 + 0x1C98) = u64(self + 0x88);
        i32(v211 + 0x1CA0) = v213;
        i32(self + i32(self + 0x2058) * 0x10 + 0x1CA4) = i32(kRaceTick);
        v208 = i32(self + 0x2058) + 1;
        i32(self + 0x2058) = v208;
    } else {
        call(f_003A5ECC, 0x1A37D4, self + 0x1C98, self + 0x1CA8, 0x3B0);
        v201 = i32(self + 0x2058) * 0x10 + self;
        v203 = i32(self + 0x90);
        u64(v201 + 0x1C88) = u64(self + 0x88);
        i32(v201 + 0x1C90) = v203;
        v208 = self + i32(self + 0x2058) * 0x10 - 0x10;
        i32(v208 + 0x1CA4) = i32(kRaceTick);
    }
    return ret(v208);
}
DECOMP_PORT(001A34B8, 0)

static void decomp_001A3888(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    Num r67;
    Num r68;
    int32_t v76;
    int32_t driver;
    uint64_t v85;
    uint64_t v86;
    uint64_t v87;
    uint64_t v89;
    int32_t v28;
    int32_t v34;
    int32_t v37;
    int32_t v38;
    int32_t v40;
    Num r42;
    Num r43;
    int32_t v52;
    int32_t v55;
    driver = call(f_001BBEE8, 0x1A38C8, 0);
    v28 = call_at(i32(i32(driver) + 0x18), 0x1A38DC, driver);
    v34 = call(f_00138EC8, 0x1A38EC, 0, 0);
    v37 = i32(b + 0xC);
    v38 = v34;
    if (v37 >= 3) {
        v40 = frame.sp + 0x10;
        if (v37 == 3) {
            r42 = f32(b + 4);
            r43 = f32(b + 8);
            goto L1A3960;
        }
    } else {
        v40 = frame.sp + 0x10;
        if (v37 > 0) {
            call(f_0013B948, 0x1A3950, v28, frame.sp, v40, v37, Num(f32(b + 4)), Num(f32(b + 8)));
            v52 = i32(b + 0xC);
            goto L1A398C;
        }
        if (v37 == 0) {
            r42 = f32(b + 4);
            r43 = f32(b + 8);
            v38 = v28;
            goto L1A3960;
        }
    }
    v55 = call(f_00331DF0, 0x1A3984, 0x3FB150 /* "netcar: Impossible pit mode" */);
    return ret(v55);
L1A3960:
    call(f_00139E10, 0x1A3974, v38, frame.sp, v40, 0, 0, r42, r43);
    v52 = i32(b + 0xC);
L1A398C:
    r67 = f32(frame.sp + 0x10);
    if (v52 != 3) {
        r68 = -x0;
        f32(frame.sp + 4) = f32(frame.sp + 4) + f32(frame.sp + 0x14) * r68;
        f32(frame.sp) = f32(frame.sp) + r67 * r68;
    }
    v76 = frame.sp + 0x20;
    if (d != 0) {
        u64(frame.sp + 0x10) = u64(d);
        v76 = frame.sp + 0x20;
    }
    i16(v76 + 0x40) = -1;
    call(f_001D8F58, 0x1A39F0, v76, frame.sp, v40);
    v55 = u16(frame.sp + 0x60);
    v85 = u64(frame.sp + 0x28);
    v86 = u64(frame.sp + 0x30);
    v87 = u64(frame.sp + 0x38);
    u64(self) = u64(frame.sp + 0x20);
    u64(self + 8) = v85;
    u64(self + 0x10) = v86;
    u64(self + 0x18) = v87;
    v89 = u64(frame.sp + 0x48);
    u64(self + 0x20) = u64(frame.sp + 0x40);
    u64(self + 0x28) = v89;
    i16(c) = v55;
    return ret(v55);
}
DECOMP_PORT(001A3888, kDiffNoResult)

static void decomp_001A3A80(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v22;
    int32_t v24;
    int32_t v33;
    int32_t v45;
    int32_t v180;
    if (i32(0x3CE7CC) == 0) {
        f32(0x4827C8) = 0.0f;
        f32(0x4827C0) = 0.0f;
        i32(0x3CE7CC) = 1;
        f32(0x4827C4) = 0.0f;
    }
    if (i32(self + 0x1C10) == 0) {
        v24 = i32(b + 0x40);
    } else {
        v22 = i32(i32(self + 0x1C0C) + 4) < i32(b + 4);
        if (v22 == 0) return ret(v22);
        v24 = i32(b + 0x40);
    }
    v22 = i32(b + 0x20);
    if (v24 != 0 || v22 != 0) {
        int32_t v28 = b + 0x24;
        if (v22 == 0) v28 = 0x4827C0;
        int32_t v30 = i32(self + 0x20C8);
        int32_t v32 = i32(v28 + 8);
        u64(frame.sp) = u64(v28);
        i32(frame.sp + 8) = v32;
        if (v30 == 0) {
            v33 = i32(self + 0x1C0C);
        } else {
            v33 = i32(self + 0x1C0C);
            Num r34 = f32(self + 0x20C4);
            i32(v33 + 4) = v30;
            f32(v33 + 0x2C) = r34;
        }
        call(f_003A5ECC, 0x1A3B60, v33 + 0x5C, v33, 0xB8);
        int32_t v41 = i32(self + 0x1C0C);
        int32_t v44 = b;
        if (((b | v41) & 7) == 0) {
            v45 = b + 0x40;
            int32_t v51 = v45;
            for (;;) {
                uint64_t v53 = u64(v44 + 8);
                uint64_t v54 = u64(v44 + 0x10);
                uint64_t v55 = u64(v44 + 0x18);
                u64(v41) = u64(v44);
                u64(v41 + 8) = v53;
                u64(v41 + 0x10) = v54;
                u64(v41 + 0x18) = v55;
                v44 += 0x20;
                v41 += 0x20;
                if (v44 == v51) break;
            }
        } else {
            v45 = b + 0x40;
            int32_t v46 = v45;
            for (;;) {
                uint64_t v48 = u64(v44 + 8);
                uint64_t v49 = u64(v44 + 0x10);
                uint64_t v50 = u64(v44 + 0x18);
                u64(v41) = u64(v44);
                u64(v41 + 8) = v48;
                u64(v41 + 0x10) = v49;
                u64(v41 + 0x18) = v50;
                v44 += 0x20;
                v41 += 0x20;
                if (v44 == v46) break;
            }
        }
        uint64_t v57 = u64(v44 + 8);
        uint64_t v58 = u64(v44 + 0x10);
        int32_t v59 = i32(v44 + 0x18);
        u64(v41) = u64(v44);
        u64(v41 + 8) = v57;
        u64(v41 + 0x10) = v58;
        i32(v41 + 0x18) = v59;
        int32_t v60 = call(f_002CE240, 0x1A3C50);
        int32_t v63 = i32(self + 0x1C0C);
        i32(v63) = v60;
        int32_t v65 = i32(v63 + 0x20) ^ 1;
        i32(self + 0x20C0) = v65;
        if (i32(v63 + 0x20) != 0) {
            v180 = i32(self + 0x1C10);
        } else {
            if (v65 == 0) {
                call(f_001A3888, 0x1A3FA4, frame.sp + 0x10, v45, self + 0x94, 0, Num(1.0f));
                Num r237 = f32(frame.sp + 0x10);
                int32_t v241 = i32(self + 0x1C0C);
                Num r243 = r237 + f32(frame.sp + 0x20) + f32(frame.sp + 0x30);
                if (!(0.0f < r243)) {
                    int32_t v266 = 0;
                    if (r237 < f32(frame.sp + 0x20)) v266 = 1;
                    int32_t v267 = v266 * 0x10;
                    if (f32(v267 + frame.sp + 0x10) < f32(frame.sp + 0x30)) {
                        v266 = 2;
                        v267 = 0x20;
                    }
                    int32_t v279 = v266 * 4;
                    int32_t v290 = v266 * 0xC + frame.sp + 0x10;
                    int32_t v300 = modulo(v266 + 1, 3) * 4;
                    int32_t v306 = modulo(modulo(v266 + 1, 3) + 1, 3) * 4;
                    int32_t v308 = modulo(v266 + 1, 3) * 0xC + frame.sp + 0x10;
                    int32_t v311 = modulo(modulo(v266 + 1, 3) + 1, 3) * 0xC + frame.sp + 0x10;
                    Num r319 = sqrt(f32(v267 + frame.sp + 0x10) - (f32(modulo(v266 + 1, 3) * 0x10 + frame.sp + 0x10) + f32(modulo(modulo(v266 + 1, 3) + 1, 3) * 0x10 + frame.sp + 0x10)) + 1.0f);
                    Num r321 = 0.5f / r319;
                    f32(v279 + v241 + 0x30) = r319 * 0.5f;
                    f32(v241 + 0x3C) = (f32(v306 + v308) - f32(v300 + v311)) * r321;
                    f32(v300 + v241 + 0x30) = (f32(v300 + v290) + f32(v279 + v308)) * r321;
                    f32(v306 + v241 + 0x30) = (f32(v306 + v290) + f32(v279 + v311)) * r321;
                } else {
                    Num r249 = sqrt(r243 + 1.0f);
                    Num r251 = 0.5f / r249;
                    f32(v241 + 0x3C) = r249 * 0.5f;
                    f32(v241 + 0x30) = (f32(frame.sp + 0x24) - f32(frame.sp + 0x2C)) * r251;
                    f32(v241 + 0x34) = (f32(frame.sp + 0x28) - f32(frame.sp + 0x18)) * r251;
                    f32(v241 + 0x38) = (f32(frame.sp + 0x14) - f32(frame.sp + 0x1C)) * r251;
                }
                int32_t v335 = i32(frame.sp + 0x3C);
                u64(v241 + 0x24) = u64(frame.sp + 0x34);
                i32(v241 + 0x2C) = v335;
                v180 = i32(self + 0x1C10);
            } else {
                call(f_001A3888, 0x1A3C98, frame.sp + 0x10, v45, self + 0x94, 0, Num(1.0f));
                Num r78 = f32(frame.sp + 0x10);
                int32_t v82 = i32(self + 0x1C0C);
                Num r85 = r78 + f32(frame.sp + 0x20) + f32(frame.sp + 0x30);
                if (!(0.0f < r85)) {
                    int32_t v108 = 0;
                    if (r78 < f32(frame.sp + 0x20)) v108 = 1;
                    int32_t v109 = v108 * 0x10;
                    if (f32(v109 + frame.sp + 0x10) < f32(frame.sp + 0x30)) {
                        v108 = 2;
                        v109 = 0x20;
                    }
                    int32_t v121 = v108 * 4;
                    int32_t v132 = v108 * 0xC + frame.sp + 0x10;
                    int32_t v142 = modulo(v108 + 1, 3) * 4;
                    int32_t v148 = modulo(modulo(v108 + 1, 3) + 1, 3) * 4;
                    int32_t v150 = modulo(v108 + 1, 3) * 0xC + frame.sp + 0x10;
                    int32_t v153 = modulo(modulo(v108 + 1, 3) + 1, 3) * 0xC + frame.sp + 0x10;
                    Num r161 = sqrt(f32(v109 + frame.sp + 0x10) - (f32(modulo(v108 + 1, 3) * 0x10 + frame.sp + 0x10) + f32(modulo(modulo(v108 + 1, 3) + 1, 3) * 0x10 + frame.sp + 0x10)) + 1.0f);
                    Num r163 = 0.5f / r161;
                    f32(v121 + v82 + 0x30) = r161 * 0.5f;
                    f32(v82 + 0x3C) = (f32(v148 + v150) - f32(v142 + v153)) * r163;
                    f32(v142 + v82 + 0x30) = (f32(v142 + v132) + f32(v121 + v150)) * r163;
                    f32(v148 + v82 + 0x30) = (f32(v148 + v132) + f32(v121 + v153)) * r163;
                } else {
                    Num r91 = sqrt(r85 + 1.0f);
                    Num r93 = 0.5f / r91;
                    f32(v82 + 0x3C) = r91 * 0.5f;
                    f32(v82 + 0x30) = (f32(frame.sp + 0x24) - f32(frame.sp + 0x2C)) * r93;
                    f32(v82 + 0x34) = (f32(frame.sp + 0x28) - f32(frame.sp + 0x18)) * r93;
                    f32(v82 + 0x38) = (f32(frame.sp + 0x14) - f32(frame.sp + 0x1C)) * r93;
                }
                int32_t v177 = i32(frame.sp + 0x3C);
                u64(v82 + 0x24) = u64(frame.sp + 0x34);
                i32(v82 + 0x2C) = v177;
                i32(self + 0x20C8) = 0;
                int32_t v178 = i32(self + 0x1C0C);
                v180 = i32(self + 0x1C10);
                f32(v178 + 0x24) = f32(b + 0x44);
                Num r183 = f32(b + 0x48);
                f32(v178 + 0x2C) = r183;
                if (v180 >= 3) {
                    Num r184 = f32(v178 + 0xE4);
                    if (100.0f < r184 - r183) {
                        Num r189 = f32(v178 + 0x88);
                        if (!(100.0f < r184 - r189)) {
                            int32_t v206 = i32(v178 + 4);
                            f32(self + 0x20C4) = r183;
                            i32(self + 0x20C8) = v206;
                            Num r207 = f32(v178 + 0xE4);
                            Num r209 = to_float(i32(v178 + 0xBC));
                            Num r215 = f32(v178 + 0x88) - r207;
                            Num r216 = to_float(i32(v178 + 0x60)) - r209;
                            f32(v178 + 0x2C) = r207 + (r215 + r215);
                            f32(v178 + 4) = bits(to_int(r209 + (r216 + r216) + 0.5f));
                            v180 = i32(self + 0x1C10);
                        } else {
                            Num r193 = to_float(i32(v178 + 4));
                            Num r198 = r189 - r183;
                            Num r199 = to_float(i32(v178 + 0x60)) - r193;
                            f32(v178 + 0xE4) = r183 + (r198 + r198);
                            f32(v178 + 0xBC) = bits(to_int(r193 + (r199 + r199) + 0.5f));
                            v180 = i32(self + 0x1C10);
                        }
                    }
                }
                if (v180 > 0 && i32(v178 + 0xA8) != i32(b + 0x4C)) {
                    i32(self + 0x1C10) = 0;
                    v180 = 0;
                }
            }
        }
        v22 = 3 < v180 + 1;
        int32_t v338 = v22 == 0 ? v180 + 1 : 3;
        i32(self + 0x1C10) = v338;
        if (v338 >= 3) v22 = call(f_001A41B8, 0x1A4198, self);
    }
    return ret(v22);
}
DECOMP_PORT(001A3A80, 0)

static void decomp_001A41B8(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    int32_t v935;
    call(f_003A5ECC, 0x1A4200, self + 0x1C20, self + 0x1C14, 0x18);
    int32_t v24 = i32(self + 0x1C0C);
    if (i32(self + 0x20C0) == 1) {
        int32_t v860 = i32(v24 + 4);
        int32_t v861 = i32(v24 + 0xBC);
        int32_t v862 = i32(v24 + 0x60);
        Num r875 = to_float(v862 - v861) * 0.016683351f;
        Num r876 = to_float(v860 - v862) * 0.016683351f;
        Num r877 = to_float(v860 - v861) * 0.016683351f * 0.5f;
        Num r879 = f32(v24 + 0x80);
        f32(self + 0x1C38) = ((f32(v24 + 0x24) - r879) / r876 - (r879 - f32(v24 + 0xDC)) / r875) / r877;
        f32(self + 0x1C14) = (f32(v24 + 0x24) - f32(v24 + 0x80)) / r876;
        Num r892 = f32(v24 + 0x84);
        f32(self + 0x1C3C) = ((f32(v24 + 0x28) - r892) / r876 - (r892 - f32(v24 + 0xE0)) / r875) / r877;
        f32(self + 0x1C18) = (f32(v24 + 0x28) - f32(v24 + 0x84)) / r876;
        Num r905 = f32(v24 + 0x88);
        f32(self + 0x1C40) = ((f32(v24 + 0x2C) - r905) / r876 - (r905 - f32(v24 + 0xE4)) / r875) / r877;
        f32(self + 0x1C1C) = (f32(v24 + 0x2C) - f32(v24 + 0x88)) / r876;
    } else {
        int32_t v28 = i32(v24 + 0xBC);
        Num r38 = to_float(i32(v24 + 0x60) - v28) * 0.016683351f;
        Num r39 = to_float(i32(v24 + 4) - v28) * 0.016683351f;
        uint64_t v40 = call_wide(f_003A3CC8, 0x1A4258, Num(f32(v24 + 0xDC)));
        uint64_t v46 = call_wide(f_003A3CC8, 0x1A4268, Num(f32(i32(self + 0x1C0C) + 0x80)));
        u64(frame.sp + 0x10) = call_wide(f_003A3CC8, 0x1A4278, Num(f32(i32(self + 0x1C0C) + 0x24)));
        uint64_t v56 = call_wide(f_003A3CC8, 0x1A4284, r38);
        uint64_t v61 = call_wide(f_003A3CC8, 0x1A4290, r39);
        uint64_t v66 = call_wide(f_003A3CC8, 0x1A429C, r39);
        uint64_t v71 = call_wide(f_003A2840, 0x1A42A8, v66, v66);
        uint64_t v77 = call_wide(f_003A2898, 0x1A42B8, v71, v56);
        uint64_t v83 = call_wide(f_003A2898, 0x1A42C8, v77, v61);
        uint64_t v89 = call_wide(f_003A2898, 0x1A42D8, 0, v56);
        uint64_t v95 = call_wide(f_003A2898, 0x1A42E8, 0, v61);
        uint64_t v100 = call_wide(f_003A2900, 0x1A42F4, v89, v95);
        uint64_t v105 = call_wide(f_003A2BA8, 0x1A4300, v83, v100);
        uint64_t v110 = call_wide(f_003A2900, 0x1A430C, v40, v105);
        uint64_t v116 = call_wide(f_003A2898, 0x1A431C, v71, v61);
        uint64_t v122 = call_wide(f_003A2898, 0x1A432C, v56, v61);
        uint64_t v127 = call_wide(f_003A2900, 0x1A4338, v56, v122);
        uint64_t v132 = call_wide(f_003A2BA8, 0x1A4344, v116, v127);
        uint64_t v137 = call_wide(f_003A2900, 0x1A4350, v46, v132);
        uint64_t v143 = call_wide(f_003A2898, 0x1A4360, v61, v56);
        uint64_t v148 = call_wide(f_003A2900, 0x1A436C, v61, v143);
        uint64_t v153 = call_wide(f_003A2BA8, 0x1A4378, v77, v148);
        uint64_t v158 = call_wide(f_003A2900, 0x1A4384, u64(frame.sp + 0x10), v153);
        uint64_t v164 = call_wide(f_003A2840, 0x1A4394, v110, v137);
        uint64_t v169 = call_wide(f_003A2840, 0x1A43A0, v164, v158);
        f32(self + 0x1C14) = call_f(f_003A30D0, 0x1A43A8, v169);
        uint64_t v178 = call_wide(f_003A3CC8, 0x1A43B8, Num(f32(i32(self + 0x1C0C) + 0xE0)));
        uint64_t v184 = call_wide(f_003A3CC8, 0x1A43C8, Num(f32(i32(self + 0x1C0C) + 0x84)));
        u64(frame.sp + 0x18) = call_wide(f_003A3CC8, 0x1A43D8, Num(f32(i32(self + 0x1C0C) + 0x28)));
        uint64_t v194 = call_wide(f_003A3CC8, 0x1A43E4, r38);
        uint64_t v199 = call_wide(f_003A3CC8, 0x1A43F0, r39);
        uint64_t v204 = call_wide(f_003A3CC8, 0x1A43FC, r39);
        uint64_t v209 = call_wide(f_003A2840, 0x1A4408, v204, v204);
        uint64_t v215 = call_wide(f_003A2898, 0x1A4418, v209, v194);
        uint64_t v221 = call_wide(f_003A2898, 0x1A4428, v215, v199);
        uint64_t v227 = call_wide(f_003A2898, 0x1A4438, 0, v194);
        uint64_t v233 = call_wide(f_003A2898, 0x1A4448, 0, v199);
        uint64_t v238 = call_wide(f_003A2900, 0x1A4454, v227, v233);
        uint64_t v243 = call_wide(f_003A2BA8, 0x1A4460, v221, v238);
        uint64_t v248 = call_wide(f_003A2900, 0x1A446C, v178, v243);
        uint64_t v254 = call_wide(f_003A2898, 0x1A447C, v209, v199);
        uint64_t v260 = call_wide(f_003A2898, 0x1A448C, v194, v199);
        uint64_t v265 = call_wide(f_003A2900, 0x1A4498, v194, v260);
        uint64_t v270 = call_wide(f_003A2BA8, 0x1A44A4, v254, v265);
        uint64_t v275 = call_wide(f_003A2900, 0x1A44B0, v184, v270);
        uint64_t v281 = call_wide(f_003A2898, 0x1A44C0, v199, v194);
        uint64_t v286 = call_wide(f_003A2900, 0x1A44CC, v199, v281);
        uint64_t v291 = call_wide(f_003A2BA8, 0x1A44D8, v215, v286);
        uint64_t v296 = call_wide(f_003A2900, 0x1A44E4, u64(frame.sp + 0x18), v291);
        uint64_t v302 = call_wide(f_003A2840, 0x1A44F4, v248, v275);
        uint64_t v307 = call_wide(f_003A2840, 0x1A4500, v302, v296);
        f32(self + 0x1C18) = call_f(f_003A30D0, 0x1A4508, v307);
        uint64_t v316 = call_wide(f_003A3CC8, 0x1A4518, Num(f32(i32(self + 0x1C0C) + 0xE4)));
        uint64_t v322 = call_wide(f_003A3CC8, 0x1A4528, Num(f32(i32(self + 0x1C0C) + 0x88)));
        u64(frame.sp + 0x20) = call_wide(f_003A3CC8, 0x1A4538, Num(f32(i32(self + 0x1C0C) + 0x2C)));
        uint64_t v332 = call_wide(f_003A3CC8, 0x1A4544, r38);
        uint64_t v337 = call_wide(f_003A3CC8, 0x1A4550, r39);
        uint64_t v342 = call_wide(f_003A3CC8, 0x1A455C, r39);
        uint64_t v347 = call_wide(f_003A2840, 0x1A4568, v342, v342);
        uint64_t v353 = call_wide(f_003A2898, 0x1A4578, v347, v332);
        uint64_t v359 = call_wide(f_003A2898, 0x1A4588, v353, v337);
        uint64_t v365 = call_wide(f_003A2898, 0x1A4598, 0, v332);
        uint64_t v371 = call_wide(f_003A2898, 0x1A45A8, 0, v337);
        uint64_t v376 = call_wide(f_003A2900, 0x1A45B4, v365, v371);
        uint64_t v381 = call_wide(f_003A2BA8, 0x1A45C0, v359, v376);
        uint64_t v386 = call_wide(f_003A2900, 0x1A45CC, v316, v381);
        uint64_t v392 = call_wide(f_003A2898, 0x1A45DC, v347, v337);
        uint64_t v398 = call_wide(f_003A2898, 0x1A45EC, v332, v337);
        uint64_t v403 = call_wide(f_003A2900, 0x1A45F8, v332, v398);
        uint64_t v408 = call_wide(f_003A2BA8, 0x1A4604, v392, v403);
        uint64_t v413 = call_wide(f_003A2900, 0x1A4610, v322, v408);
        uint64_t v419 = call_wide(f_003A2898, 0x1A4620, v337, v332);
        uint64_t v424 = call_wide(f_003A2900, 0x1A462C, v337, v419);
        uint64_t v429 = call_wide(f_003A2BA8, 0x1A4638, v353, v424);
        uint64_t v434 = call_wide(f_003A2900, 0x1A4644, u64(frame.sp + 0x20), v429);
        uint64_t v440 = call_wide(f_003A2840, 0x1A4654, v386, v413);
        uint64_t v445 = call_wide(f_003A2840, 0x1A4660, v440, v434);
        f32(self + 0x1C1C) = call_f(f_003A30D0, 0x1A4668, v445);
        uint64_t v453 = call_wide(f_003A3CC8, 0x1A4674, Num(f32(self + 0x1C2C)));
        uint64_t v458 = call_wide(f_003A3CC8, 0x1A4680, Num(f32(self + 0x1C20)));
        u64(frame.sp + 0x28) = call_wide(f_003A3CC8, 0x1A468C, Num(f32(self + 0x1C14)));
        uint64_t v467 = call_wide(f_003A3CC8, 0x1A4698, r38);
        uint64_t v472 = call_wide(f_003A3CC8, 0x1A46A4, r39);
        uint64_t v477 = call_wide(f_003A3CC8, 0x1A46B0, r39);
        uint64_t v482 = call_wide(f_003A2840, 0x1A46BC, v477, v477);
        uint64_t v488 = call_wide(f_003A2898, 0x1A46CC, v482, v467);
        uint64_t v494 = call_wide(f_003A2898, 0x1A46DC, v488, v472);
        uint64_t v500 = call_wide(f_003A2898, 0x1A46EC, 0, v467);
        uint64_t v506 = call_wide(f_003A2898, 0x1A46FC, 0, v472);
        uint64_t v511 = call_wide(f_003A2900, 0x1A4708, v500, v506);
        uint64_t v516 = call_wide(f_003A2BA8, 0x1A4714, v494, v511);
        uint64_t v521 = call_wide(f_003A2900, 0x1A4720, v453, v516);
        uint64_t v527 = call_wide(f_003A2898, 0x1A4730, v482, v472);
        uint64_t v533 = call_wide(f_003A2898, 0x1A4740, v467, v472);
        uint64_t v538 = call_wide(f_003A2900, 0x1A474C, v467, v533);
        uint64_t v543 = call_wide(f_003A2BA8, 0x1A4758, v527, v538);
        uint64_t v548 = call_wide(f_003A2900, 0x1A4764, v458, v543);
        uint64_t v554 = call_wide(f_003A2898, 0x1A4774, v472, v467);
        uint64_t v559 = call_wide(f_003A2900, 0x1A4780, v472, v554);
        uint64_t v564 = call_wide(f_003A2BA8, 0x1A478C, v488, v559);
        uint64_t v569 = call_wide(f_003A2900, 0x1A4798, u64(frame.sp + 0x28), v564);
        uint64_t v575 = call_wide(f_003A2840, 0x1A47A8, v521, v548);
        uint64_t v580 = call_wide(f_003A2840, 0x1A47B4, v575, v569);
        f32(self + 0x1C38) = call_f(f_003A30D0, 0x1A47BC, v580);
        uint64_t v588 = call_wide(f_003A3CC8, 0x1A47C8, Num(f32(self + 0x1C30)));
        uint64_t v593 = call_wide(f_003A3CC8, 0x1A47D4, Num(f32(self + 0x1C24)));
        u64(frame.sp + 0x30) = call_wide(f_003A3CC8, 0x1A47E0, Num(f32(self + 0x1C18)));
        uint64_t v602 = call_wide(f_003A3CC8, 0x1A47EC, r38);
        uint64_t v607 = call_wide(f_003A3CC8, 0x1A47F8, r39);
        uint64_t v612 = call_wide(f_003A3CC8, 0x1A4804, r39);
        uint64_t v617 = call_wide(f_003A2840, 0x1A4810, v612, v612);
        uint64_t v623 = call_wide(f_003A2898, 0x1A4820, v617, v602);
        uint64_t v629 = call_wide(f_003A2898, 0x1A4830, v623, v607);
        uint64_t v635 = call_wide(f_003A2898, 0x1A4840, 0, v602);
        uint64_t v641 = call_wide(f_003A2898, 0x1A4850, 0, v607);
        uint64_t v646 = call_wide(f_003A2900, 0x1A485C, v635, v641);
        uint64_t v651 = call_wide(f_003A2BA8, 0x1A4868, v629, v646);
        uint64_t v656 = call_wide(f_003A2900, 0x1A4874, v588, v651);
        uint64_t v662 = call_wide(f_003A2898, 0x1A4884, v617, v607);
        uint64_t v668 = call_wide(f_003A2898, 0x1A4894, v602, v607);
        uint64_t v673 = call_wide(f_003A2900, 0x1A48A0, v602, v668);
        uint64_t v678 = call_wide(f_003A2BA8, 0x1A48AC, v662, v673);
        uint64_t v683 = call_wide(f_003A2900, 0x1A48B8, v593, v678);
        uint64_t v689 = call_wide(f_003A2898, 0x1A48C8, v607, v602);
        uint64_t v694 = call_wide(f_003A2900, 0x1A48D4, v607, v689);
        uint64_t v699 = call_wide(f_003A2BA8, 0x1A48E0, v623, v694);
        uint64_t v704 = call_wide(f_003A2900, 0x1A48EC, u64(frame.sp + 0x30), v699);
        uint64_t v710 = call_wide(f_003A2840, 0x1A48FC, v656, v683);
        uint64_t v715 = call_wide(f_003A2840, 0x1A4908, v710, v704);
        f32(self + 0x1C3C) = call_f(f_003A30D0, 0x1A4910, v715);
        uint64_t v723 = call_wide(f_003A3CC8, 0x1A491C, Num(f32(self + 0x1C34)));
        uint64_t v728 = call_wide(f_003A3CC8, 0x1A4928, Num(f32(self + 0x1C28)));
        u64(frame.sp + 0x38) = call_wide(f_003A3CC8, 0x1A4934, Num(f32(self + 0x1C1C)));
        uint64_t v737 = call_wide(f_003A3CC8, 0x1A4940, r38);
        uint64_t v742 = call_wide(f_003A3CC8, 0x1A494C, r39);
        uint64_t v747 = call_wide(f_003A3CC8, 0x1A4958, r39);
        uint64_t v752 = call_wide(f_003A2840, 0x1A4964, v747, v747);
        uint64_t v758 = call_wide(f_003A2898, 0x1A4974, v752, v737);
        uint64_t v764 = call_wide(f_003A2898, 0x1A4984, v758, v742);
        uint64_t v770 = call_wide(f_003A2898, 0x1A4994, 0, v737);
        uint64_t v776 = call_wide(f_003A2898, 0x1A49A4, 0, v742);
        uint64_t v781 = call_wide(f_003A2900, 0x1A49B0, v770, v776);
        uint64_t v786 = call_wide(f_003A2BA8, 0x1A49BC, v764, v781);
        uint64_t v791 = call_wide(f_003A2900, 0x1A49C8, v723, v786);
        uint64_t v797 = call_wide(f_003A2898, 0x1A49D8, v752, v742);
        uint64_t v803 = call_wide(f_003A2898, 0x1A49E8, v737, v742);
        uint64_t v808 = call_wide(f_003A2900, 0x1A49F4, v737, v803);
        uint64_t v813 = call_wide(f_003A2BA8, 0x1A4A00, v797, v808);
        uint64_t v818 = call_wide(f_003A2900, 0x1A4A0C, v728, v813);
        uint64_t v824 = call_wide(f_003A2898, 0x1A4A1C, v742, v737);
        uint64_t v829 = call_wide(f_003A2900, 0x1A4A28, v742, v824);
        uint64_t v834 = call_wide(f_003A2BA8, 0x1A4A34, v758, v829);
        uint64_t v839 = call_wide(f_003A2900, 0x1A4A40, u64(frame.sp + 0x38), v834);
        uint64_t v845 = call_wide(f_003A2840, 0x1A4A50, v791, v818);
        uint64_t v850 = call_wide(f_003A2840, 0x1A4A5C, v845, v839);
        f32(self + 0x1C40) = call_f(f_003A30D0, 0x1A4A64, v850);
        v24 = i32(self + 0x1C0C);
    }
    Num r918 = f32(self + 0x1C38);
    Num r919 = f32(self + 0x1C3C);
    Num r920 = f32(self + 0x1C40);
    Num r926 = r918 * r918 + r919 * r919 + r920 * r920;
    if (!(96.23611f < r926)) {
        v935 = i32(v24 + 0x60);
    } else {
        Num r928 = sqrt(r926);
        if (!(abs(r928) <= 1.1920929e-07f)) {
            Num r939 = 9.81f / r928;
            f32(self + 0x1C38) = r918 * r939;
            f32(self + 0x1C3C) = f32(self + 0x1C3C) * r939;
            f32(self + 0x1C40) = f32(self + 0x1C40) * r939;
            v935 = i32(v24 + 0x60);
        } else {
            v935 = i32(v24 + 0x60);
        }
    }
    int32_t v947 = i32(v24 + 4) - v935;
    Num r955 = f32(self + 0x1C6C) - 1.0f;
    f32(self + 0x1C6C) = r955;
    f32(self + 0x1C70) = (1.0f - r955) / (to_float(v947) * 0.016683351f * 59.94f);
    return ret(v947);
}
DECOMP_PORT(001A41B8, 0)

static void decomp_001A4CB8(void) {
    Frame frame(0x1A0);
    const int32_t self = arg(0);
    Num r515;
    Num r519;
    Num r520;
    Num r521;
    Num r523;
    Num r526;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v28;
    Num r29;
    Num r30;
    Num r542;
    Num r543;
    Num r544;
    Num r547;
    Num r37;
    Num r38;
    Num r549;
    Num r550;
    uint64_t v557;
    uint64_t v558;
    Num r47;
    uint64_t v559;
    int32_t v54;
    int32_t v572;
    Num r579;
    Num r68;
    Num r69;
    Num r70;
    Num r580;
    uint64_t v72;
    Num r581;
    Num r585;
    Num r588;
    uint64_t v77;
    uint64_t v87;
    Num r600;
    Num r603;
    uint64_t v92;
    Num r605;
    uint64_t v97;
    Num r613;
    uint64_t v102;
    Num r615;
    Num r616;
    Num r617;
    Num r618;
    Num r619;
    uint64_t v108;
    Num r624;
    uint64_t v114;
    Num r629;
    Num r630;
    uint64_t v120;
    uint64_t v126;
    Num r638;
    uint64_t v131;
    uint64_t v136;
    Num r649;
    uint64_t v141;
    uint64_t v147;
    int32_t v662;
    uint64_t v153;
    uint64_t v669;
    uint64_t v158;
    Num r670;
    Num r671;
    Num r672;
    uint64_t v163;
    uint64_t v168;
    Num r680;
    Num r681;
    uint64_t v174;
    Num r690;
    uint64_t v179;
    uint64_t v184;
    Num r698;
    Num r699;
    Num r700;
    uint64_t v189;
    Num r701;
    uint64_t v195;
    Num r707;
    uint64_t v200;
    Num r719;
    uint64_t v209;
    uint64_t v215;
    Num r728;
    Num r729;
    Num r730;
    Num r736;
    uint64_t v225;
    Num r739;
    uint64_t v230;
    uint64_t v235;
    int32_t v748;
    uint64_t v240;
    uint64_t v246;
    uint64_t v252;
    uint64_t v258;
    uint64_t v264;
    uint64_t v269;
    uint64_t v274;
    uint64_t v279;
    uint64_t v285;
    uint64_t v291;
    uint64_t v296;
    uint64_t v301;
    uint64_t v306;
    uint64_t v312;
    uint64_t v317;
    uint64_t v322;
    uint64_t v327;
    uint64_t v333;
    uint64_t v338;
    uint64_t v347;
    uint64_t v353;
    uint64_t v363;
    uint64_t v368;
    uint64_t v373;
    uint64_t v378;
    uint64_t v384;
    uint64_t v390;
    uint64_t v396;
    uint64_t v402;
    uint64_t v407;
    uint64_t v412;
    uint64_t v417;
    uint64_t v423;
    uint64_t v429;
    uint64_t v434;
    uint64_t v439;
    uint64_t v444;
    uint64_t v450;
    uint64_t v455;
    uint64_t v460;
    uint64_t v465;
    uint64_t v471;
    uint64_t v476;
    Num r482;
    Num r483;
    Num r491;
    Num r492;
    int32_t v493;
    int32_t v499;
    int32_t v500;
    int32_t v501;
    int32_t v509;
    v18 = i32(self + 0x1C0C);
    v19 = i32(kRaceTick);
    v20 = i32(v18 + 4);
    v28 = i32(self + 0x20C0) ^ 1;
    r29 = 0.0f;
    r30 = to_float(v19 - v20) * 0.016683351f;
    if (v28 != 0) r29 = f32(self + 0x1C38);
    r37 = r30 * 0.5f;
    r38 = 0.0f;
    f32(frame.sp + 0x20) = f32(v18 + 0x24) + f32(self + 0x1C14) * r30 + r29 * r30 * r37;
    if (v28 != 0) r38 = f32(self + 0x1C3C);
    r47 = 0.0f;
    f32(frame.sp + 0x24) = f32(v18 + 0x28) + f32(self + 0x1C18) * r30 + r38 * r30 * r37;
    if (v28 != 0) r47 = f32(self + 0x1C40);
    v54 = i32(v18 + 0xBC);
    r68 = to_float(i32(v18 + 0x60) - v54) * 0.016683351f;
    f32(frame.sp + 0x28) = f32(v18 + 0x2C) + f32(self + 0x1C1C) * r30 + r47 * r30 * r37;
    r69 = to_float(v20 - v54) * 0.016683351f;
    r70 = to_float(v19 - v54) * 0.016683351f;
    v72 = call_wide(f_003A3CC8, 0x1A4E08, Num(f32(v18 + 0xDC)));
    v77 = call_wide(f_003A3CC8, 0x1A4E14, Num(f32(v18 + 0x80)));
    u64(frame.sp + 0xC8) = call_wide(f_003A3CC8, 0x1A4E24, Num(f32(i32(self + 0x1C0C) + 0x24)));
    v87 = call_wide(f_003A3CC8, 0x1A4E30, r68);
    v92 = call_wide(f_003A3CC8, 0x1A4E3C, r69);
    v97 = call_wide(f_003A3CC8, 0x1A4E48, r70);
    v102 = call_wide(f_003A2840, 0x1A4E54, v97, v97);
    v108 = call_wide(f_003A2898, 0x1A4E64, v102, v87);
    v114 = call_wide(f_003A2898, 0x1A4E74, v108, v92);
    v120 = call_wide(f_003A2898, 0x1A4E84, 0, v87);
    v126 = call_wide(f_003A2898, 0x1A4E94, 0, v92);
    v131 = call_wide(f_003A2900, 0x1A4EA0, v120, v126);
    v136 = call_wide(f_003A2BA8, 0x1A4EAC, v114, v131);
    v141 = call_wide(f_003A2900, 0x1A4EB8, v72, v136);
    v147 = call_wide(f_003A2898, 0x1A4EC8, v102, v92);
    v153 = call_wide(f_003A2898, 0x1A4ED8, v87, v92);
    v158 = call_wide(f_003A2900, 0x1A4EE4, v87, v153);
    v163 = call_wide(f_003A2BA8, 0x1A4EF0, v147, v158);
    v168 = call_wide(f_003A2900, 0x1A4EFC, v77, v163);
    v174 = call_wide(f_003A2898, 0x1A4F0C, v92, v87);
    v179 = call_wide(f_003A2900, 0x1A4F18, v92, v174);
    v184 = call_wide(f_003A2BA8, 0x1A4F24, v108, v179);
    v189 = call_wide(f_003A2900, 0x1A4F30, u64(frame.sp + 0xC8), v184);
    v195 = call_wide(f_003A2840, 0x1A4F40, v141, v168);
    v200 = call_wide(f_003A2840, 0x1A4F4C, v195, v189);
    f32(frame.sp + 0x30) = call_f(f_003A30D0, 0x1A4F54, v200);
    v209 = call_wide(f_003A3CC8, 0x1A4F64, Num(f32(i32(self + 0x1C0C) + 0xE0)));
    v215 = call_wide(f_003A3CC8, 0x1A4F74, Num(f32(i32(self + 0x1C0C) + 0x84)));
    u64(frame.sp + 0xD0) = call_wide(f_003A3CC8, 0x1A4F84, Num(f32(i32(self + 0x1C0C) + 0x28)));
    v225 = call_wide(f_003A3CC8, 0x1A4F90, r68);
    v230 = call_wide(f_003A3CC8, 0x1A4F9C, r69);
    v235 = call_wide(f_003A3CC8, 0x1A4FA8, r70);
    v240 = call_wide(f_003A2840, 0x1A4FB4, v235, v235);
    v246 = call_wide(f_003A2898, 0x1A4FC4, v240, v225);
    v252 = call_wide(f_003A2898, 0x1A4FD4, v246, v230);
    v258 = call_wide(f_003A2898, 0x1A4FE4, 0, v225);
    v264 = call_wide(f_003A2898, 0x1A4FF4, 0, v230);
    v269 = call_wide(f_003A2900, 0x1A5000, v258, v264);
    v274 = call_wide(f_003A2BA8, 0x1A500C, v252, v269);
    v279 = call_wide(f_003A2900, 0x1A5018, v209, v274);
    v285 = call_wide(f_003A2898, 0x1A5028, v240, v230);
    v291 = call_wide(f_003A2898, 0x1A5038, v225, v230);
    v296 = call_wide(f_003A2900, 0x1A5044, v225, v291);
    v301 = call_wide(f_003A2BA8, 0x1A5050, v285, v296);
    v306 = call_wide(f_003A2900, 0x1A505C, v215, v301);
    v312 = call_wide(f_003A2898, 0x1A506C, v230, v225);
    v317 = call_wide(f_003A2900, 0x1A5078, v230, v312);
    v322 = call_wide(f_003A2BA8, 0x1A5084, v246, v317);
    v327 = call_wide(f_003A2900, 0x1A5090, u64(frame.sp + 0xD0), v322);
    v333 = call_wide(f_003A2840, 0x1A50A0, v279, v306);
    v338 = call_wide(f_003A2840, 0x1A50AC, v333, v327);
    f32(frame.sp + 0x34) = call_f(f_003A30D0, 0x1A50B4, v338);
    v347 = call_wide(f_003A3CC8, 0x1A50C4, Num(f32(i32(self + 0x1C0C) + 0xE4)));
    v353 = call_wide(f_003A3CC8, 0x1A50D4, Num(f32(i32(self + 0x1C0C) + 0x88)));
    u64(frame.sp + 0xD8) = call_wide(f_003A3CC8, 0x1A50E4, Num(f32(i32(self + 0x1C0C) + 0x2C)));
    v363 = call_wide(f_003A3CC8, 0x1A50F0, r68);
    v368 = call_wide(f_003A3CC8, 0x1A50FC, r69);
    v373 = call_wide(f_003A3CC8, 0x1A5108, r70);
    v378 = call_wide(f_003A2840, 0x1A5114, v373, v373);
    v384 = call_wide(f_003A2898, 0x1A5124, v378, v363);
    v390 = call_wide(f_003A2898, 0x1A5134, v384, v368);
    v396 = call_wide(f_003A2898, 0x1A5144, 0, v363);
    v402 = call_wide(f_003A2898, 0x1A5154, 0, v368);
    v407 = call_wide(f_003A2900, 0x1A5160, v396, v402);
    v412 = call_wide(f_003A2BA8, 0x1A516C, v390, v407);
    v417 = call_wide(f_003A2900, 0x1A5178, v347, v412);
    v423 = call_wide(f_003A2898, 0x1A5188, v378, v368);
    v429 = call_wide(f_003A2898, 0x1A5198, v363, v368);
    v434 = call_wide(f_003A2900, 0x1A51A4, v363, v429);
    v439 = call_wide(f_003A2BA8, 0x1A51B0, v423, v434);
    v444 = call_wide(f_003A2900, 0x1A51BC, v353, v439);
    v450 = call_wide(f_003A2898, 0x1A51CC, v368, v363);
    v455 = call_wide(f_003A2900, 0x1A51D8, v368, v450);
    v460 = call_wide(f_003A2BA8, 0x1A51E4, v384, v455);
    v465 = call_wide(f_003A2900, 0x1A51F0, u64(frame.sp + 0xD8), v460);
    v471 = call_wide(f_003A2840, 0x1A5200, v417, v444);
    v476 = call_wide(f_003A2840, 0x1A520C, v471, v465);
    r482 = call_f(f_003A30D0, 0x1A5214, v476);
    r483 = f32(self + 0x88);
    f32(frame.sp + 0x38) = r482;
    r491 = f32(self + 0x8C);
    r492 = f32(self + 0x90);
    v493 = i32(self + 0x20C0);
    f32(frame.sp + 0x40) = r483 - f32(frame.sp + 0x20);
    f32(frame.sp + 0x44) = r491 - f32(frame.sp + 0x24);
    i32(frame.sp + 0x50) = 0;
    f32(frame.sp + 0x48) = r492 - f32(frame.sp + 0x28);
    f32(frame.sp + 0x54) = 1.0f;
    i32(frame.sp + 0x58) = 0;
    if (v493 == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        i32(frame.sp + 0x68) = i32(frame.sp + 0x28);
        call(f_00212500, 0x1A5454, self + 0x94, frame.sp + 0x60, frame.sp + 0x50, frame.sp + 0xC0);
    } else {
        v499 = 0;
        v500 = i32(self + 0x2058);
        v501 = i32(i32(self + 0x1C0C) + 0x4C);
        f32(frame.sp + 0x94) = f32(frame.sp + 0x20);
        f32(frame.sp + 0x98) = f32(frame.sp + 0x28);
        i32(frame.sp + 0x9C) = v501;
        if (v500 >= 2) {
            v509 = v500 * 0x10 + self;
            r515 = f32(v509 + 0x1C88) - f32(v509 + 0x1C78);
            f32(frame.sp + 0xB0) = r515;
            f32(frame.sp + 0xB4) = f32(v509 + 0x1C8C) - f32(v509 + 0x1C7C);
            r519 = f32(v509 + 0x1C90);
            r520 = f32(v509 + 0x1C80);
            f32(frame.sp + 0xA0) = r515;
            r521 = r519 - r520;
            r523 = r515 * r515 + r521 * r521;
            f32(frame.sp + 0xB8) = r521;
            f32(frame.sp + 0xA4) = r521;
            if (0.0019792656f < r523) {
                v499 = frame.sp + 0xA0;
                r526 = rsqrt(1.0f, r523);
                f32(frame.sp + 0xA4) = r521 * r526;
                f32(frame.sp + 0xA0) = r515 * r526;
                f32(self + 0x20B4) = sqrt(r523);
                goto L1A532C;
            }
        }
        i32(self + 0x20B4) = 0;
L1A532C:
        call(f_001A3888, 0x1A5344, frame.sp + 0x60, frame.sp + 0x90, self + 0x94, v499, Num(1.0f));
        u64(frame.sp + 0x20) = u64(frame.sp + 0x84);
        i32(frame.sp + 0x28) = i32(frame.sp + 0x8C);
        r542 = f32(frame.sp + 0x30);
        r543 = f32(frame.sp + 0x34);
        r544 = f32(frame.sp + 0x38);
        r547 = r542 * r542 + r543 * r543 + r544 * r544;
        r549 = f32(frame.sp + 0x78);
        if (!(0.0004948164f < r547)) {
            i32(frame.sp + 0x30) = 0;
            i32(frame.sp + 0x34) = 0;
            i32(frame.sp + 0x38) = 0;
        } else {
            r550 = sqrt(r547);
            f32(frame.sp + 0x30) = r549 * r550;
            f32(frame.sp + 0x38) = f32(frame.sp + 0x80) * r550;
            f32(frame.sp + 0x34) = f32(frame.sp + 0x7C) * r550;
        }
        v557 = u64(frame.sp + 0x68);
        v558 = u64(frame.sp + 0x70);
        v559 = u64(frame.sp + 0x78);
        u64(self + 0x2090) = u64(frame.sp + 0x60);
        u64(self + 0x2098) = v557;
        u64(self + 0x20A0) = v558;
        u64(self + 0x20A8) = v559;
        i32(self + 0x20B0) = i32(frame.sp + 0x80);
        u64(frame.sp + 0x50) = u64(frame.sp + 0x6C);
        i32(frame.sp + 0x58) = i32(frame.sp + 0x74);
    }
    v572 = i32(self + 0x90);
    u64(frame.sp + 0x60) = u64(self + 0x88);
    i32(frame.sp + 0x68) = v572;
    r579 = f32(frame.sp + 0x60);
    r580 = f32(frame.sp + 0x64);
    r581 = f32(frame.sp + 0x68);
    r585 = f32(self + 0x1C48);
    r588 = f32(self + 0x1C50);
    f32(frame.sp + 0x84) = r580 + (f32(frame.sp + 0x24) - r580) * f32(self + 0x1C4C);
    f32(frame.sp + 0x88) = r581 + (f32(frame.sp + 0x28) - r581) * r588;
    f32(frame.sp + 0x80) = r579 + (f32(frame.sp + 0x20) - r579) * r585;
    u64(frame.sp + 0x70) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x78) = i32(frame.sp + 0x88);
    r600 = f32(frame.sp + 0x60) - f32(frame.sp + 0x20);
    f32(frame.sp + 0x80) = r600;
    r603 = f32(frame.sp + 0x64) - f32(frame.sp + 0x24);
    f32(frame.sp + 0x84) = r603;
    r605 = f32(frame.sp + 0x68) - f32(frame.sp + 0x28);
    f32(frame.sp + 0x88) = r605;
    if (2500.0f < r600 * r600 + r603 * r603 + r605 * r605) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        i32(frame.sp + 0x68) = i32(frame.sp + 0x28);
    }
    r613 = f32(frame.sp + 0x50);
    if (i32(self + 0x20C0) != 0) {
        r615 = f32(frame.sp + 0x54);
        r616 = f32(frame.sp + 0x58);
        r617 = f32(frame.sp + 0x70);
        r618 = f32(frame.sp + 0x74);
        r619 = f32(frame.sp + 0x78);
        r624 = -(r617 * r613 + r618 * r615 + r619 * r616);
        r629 = f32(frame.sp + 0x60) * r613 + f32(frame.sp + 0x64) * r615 + f32(frame.sp + 0x68) * r616;
        r630 = f32(frame.sp + 0x24);
        r638 = r630 + 0.61f;
        r649 = max(r630 - 1.0f, min(r618 + r615 * r624 + r615 * r629, r638));
        f32(frame.sp + 0x74) = r649;
        f32(frame.sp + 0x78) = r619 + r616 * r624 + r616 * r629;
        f32(frame.sp + 0x70) = r617 + r613 * r624 + r613 * r629;
        if (!(abs(r649 - r638) <= 1.1920929e-07f)) {
            v662 = self;
            goto L1A5638;
        }
        f32(self + 0x108) = -0.32732737f;
    }
    v662 = self;
L1A5638:
    call(f_0017AF58, 0x1A5640, v662, frame.sp + 0x70);
    v669 = self + 0x104;
    if (i32(self + 0x20C0) == 0) {
        r728 = f32(self + 0x104);
        r729 = f32(v669 + 8);
        r730 = f32(v669 + 4);
        r736 = f32(self + 0x1C50);
        r739 = f32(self + 0x1C48);
        f32(frame.sp + 0x94) = r730 + (f32(frame.sp + 0x34) - r730) * f32(self + 0x1C4C);
        f32(frame.sp + 0x90) = r728 + (f32(frame.sp + 0x30) - r728) * r739;
        f32(frame.sp + 0x98) = r729 + (f32(frame.sp + 0x38) - r729) * r736;
        u64(frame.sp + 0x80) = u64(frame.sp + 0x90);
        i32(frame.sp + 0x88) = i32(frame.sp + 0x98);
        v669 = u64(frame.sp + 0x80);
        v748 = i32(frame.sp + 0x88);
        u64(self + 0x104) = v669;
        i32(self + 0x10C) = v748;
    } else {
        r670 = f32(self + 0x104);
        r671 = f32(v669 + 4);
        r672 = f32(v669 + 8);
        r680 = f32(self + 0x1C50);
        r681 = f32(self + 0x1C48);
        r690 = r670 * f32(frame.sp + 0x50) + r671 * f32(frame.sp + 0x54) + r672 * f32(frame.sp + 0x58);
        f32(frame.sp + 0xA4) = r671 + (f32(frame.sp + 0x34) - r671) * f32(self + 0x1C4C);
        f32(frame.sp + 0xA0) = r670 + (f32(frame.sp + 0x30) - r670) * r681;
        f32(frame.sp + 0xA8) = r672 + (f32(frame.sp + 0x38) - r672) * r680;
        u64(frame.sp + 0x90) = u64(frame.sp + 0xA0);
        i32(frame.sp + 0x98) = i32(frame.sp + 0xA8);
        u64(frame.sp + 0x80) = u64(frame.sp + 0x90);
        i32(frame.sp + 0x88) = i32(frame.sp + 0x98);
        r698 = f32(frame.sp + 0x80);
        r699 = f32(frame.sp + 0x50);
        r700 = f32(frame.sp + 0x84);
        r701 = f32(frame.sp + 0x54);
        r707 = -(r698 * r699 + r700 * r701 + f32(frame.sp + 0x88) * f32(frame.sp + 0x58));
        f32(self + 0x104) = r698 + r699 * r707;
        f32(v669 + 4) = r700 + r701 * r707;
        f32(v669 + 8) = f32(frame.sp + 0x88) + f32(frame.sp + 0x58) * r707;
        r719 = f32(frame.sp + 0x54);
        f32(self + 0x104) = f32(self + 0x104) + f32(frame.sp + 0x50) * r690;
        f32(v669 + 4) = f32(v669 + 4) + r719 * r690;
        f32(v669 + 8) = f32(v669 + 8) + f32(frame.sp + 0x58) * r690;
    }
    return ret(v669);
}
DECOMP_PORT(001A4CB8, kDiffNoResult)

static void decomp_001A5840(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v12 = i32(self + 0x1C0C);
    Num r14 = f32(v12 + 0x30);
    Num r15 = f32(v12 + 0x34);
    Num r16 = f32(v12 + 0x38);
    Num r17 = r14 + r14;
    Num r18 = r15 + r15;
    Num r19 = f32(v12 + 0x3C);
    Num r20 = r16 + r16;
    Num r21 = r14 * r17;
    Num r22 = r15 * r18;
    Num r23 = r16 * r20;
    Num r24 = r19 * r20;
    Num r26 = r14 * r20;
    Num r27 = r19 * r17;
    Num r28 = r15 * r20;
    Num r29 = r19 * r18;
    Num r30 = r14 * r18;
    f32(frame.sp + 8) = r26 - r29;
    f32(frame.sp + 4) = r30 + r24;
    f32(frame.sp + 0x14) = r28 + r27;
    f32(frame.sp + 0x20) = 1.0f - (r21 + r22);
    f32(frame.sp) = 1.0f - (r22 + r23);
    f32(frame.sp + 0x10) = 1.0f - (r21 + r23);
    f32(frame.sp + 0xC) = r30 - r24;
    f32(frame.sp + 0x18) = r26 + r29;
    f32(frame.sp + 0x1C) = r28 - r27;
    int32_t v43 = i32(v12 + 0x2C);
    u64(frame.sp + 0x24) = u64(v12 + 0x24);
    i32(frame.sp + 0x2C) = v43;
    i16(frame.sp + 0x70) = -1;
    u64(frame.sp + 0x30) = u64(frame.sp);
    u64(frame.sp + 0x38) = u64(frame.sp + 8);
    u64(frame.sp + 0x40) = u64(frame.sp + 0x10);
    u64(frame.sp + 0x48) = u64(frame.sp + 0x18);
    u64(frame.sp + 0x50) = u64(frame.sp + 0x20);
    u64(frame.sp + 0x58) = u64(frame.sp + 0x28);
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x64) = 0;
    i32(frame.sp + 0x68) = 0;
    i32(frame.sp + 0x6C) = 0;
    call(f_00212778, 0x1A5994, frame.sp + 0x70);
    call_at(i32(i32(self + 0x98) + 0x50), 0x1A59A8, self, frame.sp + 0x30);
    int32_t v61 = call(f_002CE240, 0x1A59B0);
    i32(self + 0x1C74) = v61;
    i32(self + 0x1C68) = 1;
    return ret(v61);
}
DECOMP_PORT(001A5840, kDiffNoResult)

static void decomp_001A59D0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    Num r518;
    Num r519;
    Num r520;
    Num r521;
    Num r522;
    int32_t v11;
    Num r523;
    Num r524;
    Num r527;
    Num r16;
    Num r17;
    Num r18;
    Num r528;
    Num r529;
    Num r530;
    Num r531;
    Num r533;
    Num r534;
    Num r535;
    Num r536;
    Num r42;
    Num r44;
    Num r45;
    Num r46;
    Num r47;
    Num r57;
    int32_t v65;
    Num r66;
    Num r72;
    Num r78;
    Num r81;
    Num r82;
    Num r86;
    int32_t v93;
    Num r94;
    Num r113;
    Num r114;
    Num r115;
    Num r116;
    Num r119;
    uint64_t v127;
    Num r131;
    Num r132;
    Num r133;
    Num r136;
    Num r142;
    Num r144;
    int32_t v158;
    int32_t v159;
    int32_t v170;
    int32_t v181;
    int32_t v191;
    int32_t v197;
    int32_t v199;
    int32_t v202;
    Num r210;
    Num r212;
    Num r226;
    Num r227;
    Num r228;
    Num r231;
    Num r236;
    Num r238;
    Num r242;
    Num r243;
    Num r244;
    Num r245;
    Num r246;
    Num r249;
    int32_t v255;
    int32_t v256;
    int32_t v267;
    int32_t v280;
    int32_t v290;
    int32_t v296;
    int32_t v298;
    int32_t v301;
    Num r309;
    Num r311;
    Num r331;
    Num r332;
    Num r333;
    Num r334;
    Num r335;
    Num r336;
    Num r337;
    Num r340;
    Num r341;
    Num r342;
    Num r343;
    Num r344;
    Num r346;
    Num r347;
    Num r348;
    Num r349;
    int32_t v361;
    int32_t v363;
    int32_t v365;
    int32_t v385;
    int32_t v387;
    Num r413;
    Num r415;
    Num r417;
    Num r418;
    Num r420;
    Num r425;
    Num r427;
    Num r431;
    Num r432;
    Num r433;
    Num r434;
    Num r435;
    Num r438;
    int32_t v444;
    int32_t v445;
    int32_t v456;
    int32_t v469;
    int32_t v479;
    int32_t v485;
    int32_t v487;
    int32_t v490;
    Num r498;
    Num r500;
    if (i32(self + 0x20C0) == 0) {
        v361 = i32(self + 0x1C0C);
        v363 = i32(kRaceTick);
        v365 = i32(v361 + 0x60);
        call(f_00133568, 0x1A610C, frame.sp + 0x10, v361 + 0x8C, v361 + 0x30, Num(to_float(v363 - v365) * 0.016683351f / (to_float(i32(v361 + 4) - v365) * 0.016683351f)));
        v385 = i32(self + 0x1C0C);
        v387 = i32(v385 + 0xBC);
        call(f_00133568, 0x1A6154, frame.sp, v385 + 0xE8, v385 + 0x8C, Num(to_float(v363 - v387) * 0.016683351f / (to_float(i32(v385 + 0x60) - v387) * 0.016683351f)));
        call(f_00133568, 0x1A616C, frame.sp + 0x20, frame.sp, frame.sp + 0x10, Num(f32(self + 0x1C6C)));
        r413 = f32(self + 0x64);
        r415 = f32(self + 0x1C44);
        f32(self + 0x1C6C) = f32(self + 0x1C6C) + f32(self + 0x1C70);
        r417 = f32(self + 0x74);
        r418 = f32(self + 0x84);
        r420 = r413 + r417 + r418;
        if (!(0.0f < r420)) {
            v444 = 0;
            if (r413 < r417) v444 = 1;
            v445 = v444 * 0x10;
            if (f32(v445 + self + 0x64) < r418) {
                v444 = 2;
                v445 = 0x20;
            }
            v456 = v444 * 4;
            v469 = v444 * 0xC + self + 0x64;
            v479 = modulo(v444 + 1, 3) * 4;
            v485 = modulo(modulo(v444 + 1, 3) + 1, 3) * 4;
            v487 = modulo(v444 + 1, 3) * 0xC + self + 0x64;
            v490 = modulo(modulo(v444 + 1, 3) + 1, 3) * 0xC + self + 0x64;
            r498 = sqrt(f32(v445 + self + 0x64) - (f32(modulo(v444 + 1, 3) * 0x10 + self + 0x64) + f32(modulo(modulo(v444 + 1, 3) + 1, 3) * 0x10 + self + 0x64)) + 1.0f);
            r500 = 0.5f / r498;
            f32(v456 + frame.sp + 0x30) = r498 * 0.5f;
            f32(frame.sp + 0x3C) = (f32(v485 + v487) - f32(v479 + v490)) * r500;
            f32(v479 + frame.sp + 0x30) = (f32(v479 + v469) + f32(v456 + v487)) * r500;
            f32(v485 + frame.sp + 0x30) = (f32(v485 + v469) + f32(v456 + v490)) * r500;
        } else {
            r425 = f32(self + 0x6C);
            r427 = f32(self + 0x7C);
            r431 = f32(self + 0x78);
            r432 = sqrt(r420 + 1.0f);
            r433 = f32(self + 0x80);
            r434 = f32(self + 0x68);
            r435 = f32(self + 0x70);
            r438 = 0.5f / r432;
            f32(frame.sp + 0x3C) = r432 * 0.5f;
            f32(frame.sp + 0x38) = (r434 - r435) * r438;
            f32(frame.sp + 0x30) = (r431 - r433) * r438;
            f32(frame.sp + 0x34) = (r427 - r425) * r438;
        }
        v127 = call(f_00133568, 0x1A6340, frame.sp + 0x20, frame.sp + 0x30, frame.sp + 0x20, r415);
        r518 = f32(frame.sp + 0x24);
        r519 = f32(frame.sp + 0x28);
        r520 = f32(frame.sp + 0x20);
        r521 = r518 + r518;
        r522 = r519 + r519;
        r523 = f32(frame.sp + 0x2C);
        r524 = r520 + r520;
        r527 = r518 * r521;
        r528 = r519 * r522;
        r529 = r520 * r524;
        r530 = r520 * r522;
        r531 = r523 * r522;
        r533 = r523 * r524;
        r534 = r518 * r522;
        r535 = r523 * r521;
        r536 = r520 * r521;
        f32(self + 0x64) = 1.0f - (r527 + r528);
        f32(self + 0x6C) = r530 - r535;
        f32(self + 0x68) = r536 + r531;
        f32(self + 0x78) = r534 + r533;
        f32(self + 0x84) = 1.0f - (r529 + r527);
        f32(self + 0x74) = 1.0f - (r529 + r528);
        f32(self + 0x70) = r536 - r531;
        f32(self + 0x7C) = r530 + r535;
        f32(self + 0x80) = r534 - r533;
    } else {
        v11 = i32(self + 0x78);
        u64(frame.sp) = u64(self + 0x70);
        i32(frame.sp + 8) = v11;
        r16 = f32(frame.sp);
        r17 = f32(frame.sp + 4);
        r18 = f32(frame.sp + 8);
        if (!(0.5f < f32(self + 0x209C) * r16 + f32(self + 0x20A0) * r17 + f32(self + 0x20A4) * r18)) {
            r131 = f32(self + 0x2090);
            r132 = f32(self + 0x20A0);
            r133 = f32(self + 0x20B0);
            r136 = r131 + r132 + r133;
            if (!(0.0f < r136)) {
                v158 = 0;
                if (r131 < r132) v158 = 1;
                v159 = v158 * 0x10;
                if (f32(v159 + self + 0x2090) < r133) {
                    v158 = 2;
                    v159 = 0x20;
                }
                v170 = v158 * 4;
                v181 = v158 * 0xC + self + 0x2090;
                v191 = modulo(v158 + 1, 3) * 4;
                v197 = modulo(modulo(v158 + 1, 3) + 1, 3) * 4;
                v199 = modulo(v158 + 1, 3) * 0xC + self + 0x2090;
                v202 = modulo(modulo(v158 + 1, 3) + 1, 3) * 0xC + self + 0x2090;
                r210 = sqrt(f32(v159 + self + 0x2090) - (f32(modulo(v158 + 1, 3) * 0x10 + self + 0x2090) + f32(modulo(modulo(v158 + 1, 3) + 1, 3) * 0x10 + self + 0x2090)) + 1.0f);
                r212 = 0.5f / r210;
                f32(v170 + frame.sp + 0x20) = r210 * 0.5f;
                f32(frame.sp + 0x2C) = (f32(v197 + v199) - f32(v191 + v202)) * r212;
                f32(v191 + frame.sp + 0x20) = (f32(v191 + v181) + f32(v170 + v199)) * r212;
                f32(v197 + frame.sp + 0x20) = (f32(v197 + v181) + f32(v170 + v202)) * r212;
            } else {
                r142 = sqrt(r136 + 1.0f);
                r144 = 0.5f / r142;
                f32(frame.sp + 0x2C) = r142 * 0.5f;
                f32(frame.sp + 0x20) = (f32(self + 0x20A4) - f32(self + 0x20AC)) * r144;
                f32(frame.sp + 0x24) = (f32(self + 0x20A8) - f32(self + 0x2098)) * r144;
                f32(frame.sp + 0x28) = (f32(self + 0x2094) - f32(self + 0x209C)) * r144;
            }
            r226 = f32(self + 0x64);
            r227 = f32(self + 0x74);
            r228 = f32(self + 0x84);
            r231 = r226 + r227 + r228;
            if (!(0.0f < r231)) {
                v255 = 0;
                if (r226 < r227) v255 = 1;
                v256 = v255 * 0x10;
                if (f32(v256 + self + 0x64) < r228) {
                    v255 = 2;
                    v256 = 0x20;
                }
                v267 = v255 * 4;
                v280 = v255 * 0xC + self + 0x64;
                v290 = modulo(v255 + 1, 3) * 4;
                v296 = modulo(modulo(v255 + 1, 3) + 1, 3) * 4;
                v298 = modulo(v255 + 1, 3) * 0xC + self + 0x64;
                v301 = modulo(modulo(v255 + 1, 3) + 1, 3) * 0xC + self + 0x64;
                r309 = sqrt(f32(v256 + self + 0x64) - (f32(modulo(v255 + 1, 3) * 0x10 + self + 0x64) + f32(modulo(modulo(v255 + 1, 3) + 1, 3) * 0x10 + self + 0x64)) + 1.0f);
                r311 = 0.5f / r309;
                f32(v267 + frame.sp + 0x30) = r309 * 0.5f;
                f32(frame.sp + 0x3C) = (f32(v296 + v298) - f32(v290 + v301)) * r311;
                f32(v290 + frame.sp + 0x30) = (f32(v290 + v280) + f32(v267 + v298)) * r311;
                f32(v296 + frame.sp + 0x30) = (f32(v296 + v280) + f32(v267 + v301)) * r311;
            } else {
                r236 = f32(self + 0x6C);
                r238 = f32(self + 0x7C);
                r242 = f32(self + 0x78);
                r243 = sqrt(r231 + 1.0f);
                r244 = f32(self + 0x80);
                r245 = f32(self + 0x68);
                r246 = f32(self + 0x70);
                r249 = 0.5f / r243;
                f32(frame.sp + 0x3C) = r243 * 0.5f;
                f32(frame.sp + 0x38) = (r245 - r246) * r249;
                f32(frame.sp + 0x30) = (r242 - r244) * r249;
                f32(frame.sp + 0x34) = (r238 - r236) * r249;
            }
            v127 = call(f_00133568, 0x1A6010, frame.sp + 0x40, frame.sp + 0x30, frame.sp + 0x20, Num(f32(0x4827E8)));
            r331 = f32(frame.sp + 0x44);
            r332 = f32(frame.sp + 0x48);
            r333 = f32(frame.sp + 0x40);
            r334 = r331 + r331;
            r335 = r332 + r332;
            r336 = f32(frame.sp + 0x4C);
            r337 = r333 + r333;
            r340 = r331 * r334;
            r341 = r332 * r335;
            r342 = r333 * r337;
            r343 = r333 * r335;
            r344 = r336 * r335;
            r346 = r336 * r337;
            r347 = r331 * r335;
            r348 = r336 * r334;
            r349 = r333 * r334;
            f32(self + 0x64) = 1.0f - (r340 + r341);
            f32(self + 0x6C) = r343 - r348;
            f32(self + 0x68) = r349 + r344;
            f32(self + 0x78) = r347 + r346;
            f32(self + 0x84) = 1.0f - (r342 + r340);
            f32(self + 0x74) = 1.0f - (r342 + r341);
            f32(self + 0x70) = r349 - r344;
            f32(self + 0x7C) = r343 + r348;
            f32(self + 0x80) = r347 - r346;
        } else {
            r42 = f32(self + 0x20A8);
            r44 = f32(self + 0x80);
            r45 = f32(self + 0x20AC);
            r46 = f32(self + 0x20B0);
            r47 = f32(self + 0x7C);
            r57 = max(0.0f, min((f32(self + 0x20B4) - 13.333333f) / -8.888888f, 1.0f)) * 0.75f + 0.05f;
            f32(frame.sp + 0x18) = r46 + (f32(self + 0x84) - r46) * r57;
            f32(frame.sp + 0x10) = r42 + (r47 - r42) * r57;
            f32(frame.sp + 0x14) = r45 + (r44 - r45) * r57;
            v65 = i32(frame.sp + 0x18);
            u64(self + 0x20A8) = u64(frame.sp + 0x10);
            i32(self + 0x20B0) = v65;
            r66 = f32(self + 0x20A8);
            r72 = -(r16 * r66 + r17 * f32(self + 0x20AC) + r18 * f32(self + 0x20B0));
            f32(self + 0x20A8) = r66 + r16 * r72;
            r78 = f32(self + 0x20AC) + r17 * r72;
            f32(self + 0x20AC) = r78;
            r81 = f32(self + 0x20B0) + f32(frame.sp + 8) * r72;
            f32(self + 0x20B0) = r81;
            r82 = f32(self + 0x20A8);
            r86 = rsqrt(1.0f, r82 * r82 + r78 * r78 + r81 * r81);
            f32(self + 0x20A8) = r82 * r86;
            f32(self + 0x20AC) = f32(self + 0x20AC) * r86;
            f32(self + 0x20B0) = f32(self + 0x20B0) * r86;
            v93 = i32(frame.sp + 8);
            u64(self + 0x209C) = u64(frame.sp);
            i32(self + 0x20A4) = v93;
            if (self + 0x2090 == self + 0x209C) {
                r94 = f32(self + 0x20A4);
            } else {
                if (self + 0x2090 != self + 0x20A8) {
                    f32(self + 0x2090) = f32(self + 0x20A0) * f32(self + 0x20B0) - f32(self + 0x20A4) * f32(self + 0x20AC);
                    f32(self + 0x2094) = f32(self + 0x20A4) * f32(self + 0x20A8) - f32(self + 0x209C) * f32(self + 0x20B0);
                    f32(self + 0x2098) = f32(self + 0x209C) * f32(self + 0x20AC) - f32(self + 0x20A0) * f32(self + 0x20A8);
                    goto L1A5C44;
                }
                r94 = f32(self + 0x20A4);
            }
            r113 = f32(self + 0x20AC);
            r114 = f32(self + 0x20A0);
            r115 = f32(self + 0x20B0);
            r116 = f32(self + 0x20A8);
            r119 = f32(self + 0x209C);
            f32(self + 0x2090) = r114 * r115 - r94 * r113;
            f32(self + 0x2098) = r119 * r113 - r114 * r116;
            f32(self + 0x2094) = r94 * r116 - r119 * r115;
L1A5C44:
            v127 = u64(self + 0x20A8);
            u64(self + 0x64) = u64(self + 0x2090);
            u64(self + 0x6C) = u64(self + 0x2098);
            u64(self + 0x74) = u64(self + 0x20A0);
            u64(self + 0x7C) = v127;
            i32(self + 0x84) = i32(self + 0x20B0);
        }
    }
    return ret(v127);
}
DECOMP_PORT(001A59D0, kDiffNoResult)

static void decomp_001A63F8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    Num r32;
    Num r33;
    Num r34;
    Num r36;
    int32_t v9;
    int32_t v10;
    int32_t v13;
    int32_t v46;
    int32_t v49;
    Num r50;
    Num r56;
    v9 = i32(self + 0x1C0C);
    v10 = i32(kRaceTick);
    v13 = call(f_001796E0, 0x1A6424, i32(v9 + 4), kKeep, kKeep, d);
    r32 = to_float(i32(v9) - v13) * 0.001f;
    r33 = to_float(v10 - i32(self + 0x1C64)) * 0.016683351f;
    r34 = r32 + r32;
    r36 = r34 * 7.0f;
    if (!(r33 < r34)) {
        if (r33 < r34 + r36) {
            call(f_001A6640, 0x1A64AC, self + 0x1C44, self + 0x1C54, Num((r33 - r34) / r36));
            v46 = i32(self + 0x1BA8);
            goto L1A64D8;
        }
        u64(self + 0x1C44) = u64(self + 0x1C54);
        u64(self + 0x1C4C) = u64(self + 0x1C5C);
    }
    v46 = i32(self + 0x1BA8);
L1A64D8:
    if (v46 != 0) {
        v49 = i32(self + 0x1C80);
        if (v49 == 0) {
            r50 = f32(self + 0x1C44);
            goto L1A650C;
        }
    }
    v49 = self + 0x1C48;
    f32(self + 0x1C48) = 1.0f;
    f32(v49 + 8) = 1.0f;
    f32(v49 + 4) = 1.0f;
    f32(self + 0x1C44) = 1.0f;
    r50 = f32(self + 0x1C44);
L1A650C:
    r56 = 1.0f - r50;
    f32(self + 0x118) = f32(self + 0x118) * r56;
    f32(self + 0x110) = f32(self + 0x110) * r56;
    f32(self + 0x114) = f32(self + 0x114) * r56;
    return ret(v49);
}
DECOMP_PORT(001A63F8, kDiffNoResult)
