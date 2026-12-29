// King of the Ring, an event the original game never offers.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0011B8C8(void), f_0011DC10(void), f_0011DC30(void), f_0011DC90(void), f_0011E960(void), f_00125388(void);
void f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0012F4F0(void), f_0013E7B8(void), f_00144B60(void);
void f_00144BB0(void), f_00144BC0(void), f_00151930(void), f_00151958(void), f_001519E8(void), f_00158CC0(void), f_00158D88(void);
void f_00158EA0(void), f_00158ED0(void), f_00159030(void), f_00159068(void), f_00159300(void), f_00159570(void), f_00159578(void);
void f_00179888(void), f_00179A08(void), f_0018A970(void), f_0018AA28(void), f_0018AA30(void), f_0018AA50(void), f_0018AA58(void);
void f_0018AA60(void), f_0018AA68(void), f_0018AA70(void), f_0018AA78(void), f_0018AA80(void), f_00197758(void), f_00197890(void);
void f_001DA528(void), f_001DA9C8(void), f_002112E8(void), f_00211CB8(void), f_00213238(void), f_00213260(void), f_00327828(void);
void f_00327878(void), f_003278D8(void), f_00331DF0(void), f_003A3CC8(void), f_003A5FD0(void), f_003A7068(void);
}

using namespace decomp_lang;

static void decomp_00157AA8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v21 = call(f_0012E870, 0x157AF8, 0xB4, 0x3F5B60 /* "KingOfRingMaster" */);
    int32_t v25 = i32(setup_fix(self + 0x98C));
    i32(v21) = 0x3F5B78;
    i32(v21 + 8) = v25;
    int32_t v31 = 0;
    int32_t v34 = call(f_0012E7D0, 0x157B2C, v25 * 0x10, 0x3F5A88 /* "kingofring::tab" */);
    int32_t v37 = v21 + 0x14;
    int32_t v38 = i32(setup_fix(self + 0x9D0));
    int32_t v39 = v21 + 0x1C;
    i32(v21 + 4) = v34;
    int32_t v40 = v37;
    int32_t v41 = call(f_00125388, 0x157B44, v38);
    int32_t v44 = i32(v41 + 0x20);
    Num r53 = call_f_at(i32(i32(v44) + 0x24), 0x157B60, v44, 0x3F5A98 /* "arena_ring_radius" */);
    int32_t v57 = i32(v44);
    f32(0x3CD72C) = r53 * r53;
    call_at(i32(v57 + 0x3C), 0x157B9C, frame.sp, v44, 0x3F5AB0 /* "arena_ring_center" */);
    u64(0x3CD718) = u64(frame.sp);
    u64(frame.sp) = u64(0x3CD718);
    i32(0x3CD728) = call(f_001519E8, 0x157BD4, frame.sp, 0xC, r53);
    u64(frame.sp) = u64(0x3CD718);
    i32(0x3CD724) = call(f_001519E8, 0x157BFC, frame.sp, 0xC, Num(max(14.0f, r53 + r53)));
    i32(v21 + 0xA4) = 0xC;
    for (;;) {
        int32_t v94 = i32(0x3CD728) + v31 * 8;
        f32(v40) = f32(v94);
        f32(v39) = f32(v94 + 4);
        call(f_00211CB8, 0x157C38, v37);
        int32_t v105 = i32(0x3CD728) + v31 * 8 + 8;
        f32(v40 + 0xC) = f32(v105);
        f32(v39 + 0xC) = f32(v105 + 4);
        call(f_00211CB8, 0x157C64, v37 + 0xC);
        int32_t v115 = v37 + 0x18;
        int32_t v116 = i32(0x3CD728) + v31 * 8 + 0x10;
        v31 += 3;
        v37 += 0x24;
        f32(v40 + 0x18) = f32(v116);
        v40 += 0x24;
        f32(v39 + 0x18) = f32(v116 + 4);
        call(f_00211CB8, 0x157C9C, v115);
        v39 += 0x24;
        if (v31 >= 0xC) {
            call(f_00151958, 0x157CB4, i32(setup_fix(self + 0x9D0)), 2);
            int32_t v129 = i32(v21 + 8);
            int32_t i = 0;
            if (v129 > 0) {
                int32_t v131 = i32(v21 + 4);
                for (;;) {
                    int32_t v134 = i * 0x10;
                    int32_t v137 = i * 0x78;
                    ++i;
                    i32(v134 + v131) = i32(v137 + self + 0x2C) == 0x50;
                    if (i >= v129) break;
                }
            }
            i32(v21 + 0x10) = 0;
            i32(0x3CD720) = v21;
            return ret(v21);
        }
    }
}
DECOMP_PORT(00157AA8, 0)

static void decomp_00157D40(void) {
    Frame frame(0x10);
    call(f_00119290, 0x157D54, 0x446F18);
    Num r10 = f32(0x3F0FF4);
    f32(0x446F10) = r10;
    i32(0x446F0C) = (int32_t)0xFFFF0000u;
    i32(0x446F08) = 0x7F000000;
    f32(0x446F14) = r10;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(00157D40, kDiffFloatRet)

static void decomp_00157D90(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x157DAC, 0x38, 0x3F5B48 /* "KingOfRingDriver" */);
    call(f_00197890, 0x157DB8, v7);
    i32(v7 + 4) = 0;
    i32(v7) = 0x3F5C18;
    i32(v7 + 8) = 0;
    return ret(v7);
}
DECOMP_PORT(00157D90, 0)

static void decomp_00157DE0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x10) = 0;
    return;
}
DECOMP_PORT(00157DE0, 0)

static void decomp_00157DE8(void) {
    const int32_t self = arg(0);
    i32(self + 0x10) = 1;
    return ret(1);
}
DECOMP_PORT(00157DE8, 0)

static void decomp_00157DF8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x157E20, b, 0, 0x620);
    int32_t v15 = i32(self + 8);
    i8(b + 8) = 0;
    i32(b) = v15;
    int32_t v16 = i32(self + 8);
    int32_t i = 0;
    if (v16 > 0) {
        int32_t v18 = i32(self + 4);
        for (;;) {
            int32_t v21 = i * 0x10;
            int32_t v24 = i * 0xC;
            ++i;
            i32(v24 + b + 0x10) = i32(v18 + v21 + 8);
            v16 = i < i32(self + 8);
            if (v16 == 0) break;
        }
    }
    return ret(v16);
}
DECOMP_PORT(00157DF8, 0)

static void decomp_00157E88(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    call(f_003278D8, 0x157EA4);
    int32_t v11 = i32(self + 0xA4);
    int32_t v12 = 0;
    if (v11 > 0) {
        int32_t v14 = v12 + 1;
        for (;;) {
            call(f_00327828, 0x157EDC, self + v12 * 0xC + 0x14, self + modulo(v14, v11) * 0xC + 0x14);
            v11 = i32(self + 0xA4);
            v12 = v14;
            v14 = v12 + 1;
            if (v12 >= v11) break;
        }
    }
    return tail(frame, f_00327878);
}
DECOMP_PORT(00157E88, 0)

static void decomp_00157F08(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_002112E8, 0x157F28, b);
    int32_t v13 = i32(self + 8);
    int32_t v15 = -1;
    int32_t i = 0;
    if (v13 > 0) {
        int32_t v17 = i32(self + 4);
        int32_t v18 = i * 0x10;
        for (;;) {
            v15 = i32(v18 + v17 + 0xC) == 1 ? i : v15;
            ++i;
            v18 = i * 0x10;
            if (i >= v13) break;
        }
    }
    if (v15 != v10) {
        int32_t v42 = call(f_00213238, 0x157FAC, v15);
        call(f_003A7068, 0x157FBC, frame.sp, 0x3F5B30 /* "%s is King of the Ring" */, v42 + 0xB8);
    } else {
        uint64_t v30 = call_wide(f_003A3CC8, 0x157F8C, Num(f32(v15 * 0x10 + i32(self + 4) + 4)));
        call(f_003A7068, 0x157F9C, frame.sp, 0x3F5B00 /* "You are the King of the Ring (%1.1f seconds)" */, v30);
    }
    call(f_0011E960, 0x157FC8, frame.sp);
    return ret(1);
}
DECOMP_PORT(00157F08, 0)

static void decomp_00157FE0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v147;
    int32_t v21 = i32(self + 0xC);
    if (v21 == 0) {
        Num r29 = call_f(f_0011DC10, 0x158048, b);
        Num r36 = call_f(f_0011DC90, 0x15805C, b);
        Num r45 = 60.0f - f32(self + 0xAC);
        call(f_0011B8C8, 0x158098, -1, 0xC, 0x3F5AC8 /* "Time Remaining:" */, Num(1.0f), r29, r36);
        Num r64 = r36 - 18.0f;
        int32_t v66 = (int32_t)0xFFD6003Cu;
        if (10.0f < r45) v66 = -1;
        uint64_t v70 = call_wide(f_003A3CC8, 0x1580D4, r45);
        call(f_0011B8C8, 0x1580FC, v66, 0xC, 0x3F5AD8 /* "%2.1f" */, v70, Num(1.0f), r29, r64);
        int32_t v93 = call(f_002112E8, 0x158110, b);
        int32_t v101 = call(f_00158EA0, 0x158128, kKeep, v93);
        uint64_t v114 = call_wide(f_003A3CC8, 0x158154, Num(f32(v93 * 0x10 + i32(self + 4) + 4)));
        Num r124 = r36;
        call(f_0011B8C8, 0x158178, v101 == 0 ? -1 : -12225, 0xC, 0x3F5AE0 /* "Time in Center: %2.1f" */, v114, Num(1.0f), r29, Num(r64 - 25.0f));
        int32_t v138 = 0;
        Num r141 = call_f(f_0011DC30, 0x158180, b) - 200.0f;
        int32_t v143 = i32(self + 8);
        for (;;) {
            int32_t v144 = -1;
            int32_t i = 0;
            if (v143 <= 0) {
                v147 = v138 + 1;
            } else {
                int32_t v146 = i32(self + 4);
                v147 = v138 + 1;
                int32_t v148 = i * 0x10;
                for (;;) {
                    v144 = v147 == i32(v148 + v146 + 0xC) ? i : v144;
                    ++i;
                    v148 = i * 0x10;
                    if (i >= v143) break;
                }
            }
            int32_t v158 = v144 == v93 ? -12225 : -1;
            int32_t v159 = call(f_00213238, 0x158204, v144);
            call(f_0011B8C8, 0x158228, v158, 9, 0x3F5AF8 /* "%d. %s" */, v147, v159 + 0xB8, Num(0.875f), r141, r124);
            uint64_t v180 = call_wide(f_003A3CC8, 0x15823C, Num(f32(v144 * 0x10 + i32(self + 4) + 4)));
            Num r183 = r124;
            r124 -= 18.0f;
            call(f_0011B8C8, 0x158260, v158, 9, 0x3F5AD8 /* "%2.1f" */, v180, Num(0.875f), Num(r141 + 150.0f), r183);
            v138 = v147;
            v21 = v138 < 4;
            if (v21 == 0) break;
            v143 = i32(self + 8);
        }
    }
    return ret(v21);
}
DECOMP_PORT(00157FE0, 0)

static void decomp_001582C0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC));
}
DECOMP_PORT(001582C0, 0)

static void decomp_001582C8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC) ^ 1);
}
DECOMP_PORT(001582C8, 0)

static void decomp_001582D8(void) {
    const int32_t self = arg(0);
    Num r1 = f32(kRaceClock);
    i32(self + 0xAC) = 0;
    f32(self + 0xA8) = r1;
    return ret_f(r1, 0x3D0000);
}
DECOMP_PORT(001582D8, kDiffFloatRet)

static void decomp_001582F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t i = 0;
    if (i32(self + 8) > 0) {
        int32_t v9 = i32(self + 4);
        for (;;) {
            int32_t v10 = i * 0x10;
            ++i;
            call(f_00158ED0, 0x15832C, v9 + v10, i32(self + 0x10));
            if (i >= i32(self + 8)) break;
            v9 = i32(self + 4);
        }
    }
    i32(self + 0xC) = 0;
    i32(self + 0xB0) = -1;
    i32(self + 0xA8) = 0;
    i32(self + 0xAC) = 0;
    return ret(-1);
}
DECOMP_PORT(001582F0, 0)

static void decomp_00158368(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v35;
    int32_t v8 = i32(self + 0xC);
    if (v8 == 0) {
        Num r15 = f32(kRaceClock) - f32(self + 0xA8);
        Num r16 = f32(self + 0xAC);
        f32(self + 0xAC) = r15;
        if (r15 < 60.0f) {
            int32_t i = 0;
            i32(self + 0xB0) = call(f_00158CC0, 0x1583C0, self);
            if (i32(self + 8) > 0) {
                for (;;) {
                    if (call(f_00158EA0, 0x1583E0, kKeep, i) == 0) {
                        v35 = i32(self + 8);
                    } else if (i32(self + 0xB0) != i) {
                        v35 = i32(self + 8);
                    } else {
                        int32_t v32 = i * 0x10 + i32(self + 4);
                        f32(v32 + 4) = f32(v32 + 4) + (r15 - r16);
                        v35 = i32(self + 8);
                    }
                    ++i;
                    if (i >= v35) break;
                }
            }
        }
        call(f_00158D88, 0x158428, self);
        v8 = 1;
        if (60.0f <= f32(self + 0xAC)) i32(self + 0xC) = v8;
    }
    return ret(v8);
}
DECOMP_PORT(00158368, 0)

static void decomp_00158468(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v15 = i32(0x3CD724);
    i32(self) = 0x3F5B78;
    i32(0x3CD720) = 0;
    call(f_0012DC30, 0x1584AC, v15);
    i32(0x3CD724) = 0;
    call(f_0012DC30, 0x1584B8, i32(0x3CD728));
    int32_t v24 = i32(self + 4);
    i32(0x3CD728) = 0;
    if (v24 != 0) call(f_0012DC38, 0x1584CC, v24);
    return tail(frame, f_001DA9C8, self, b);
}
DECOMP_PORT(00158468, 0)

static void decomp_001584F0(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    Num r256;
    Num r21;
    int32_t v22;
    Num r25;
    int32_t v27;
    Num r29;
    Num r33;
    Num r37;
    int32_t v41;
    int32_t v47;
    int32_t v65;
    int32_t v68;
    int32_t car;
    int32_t v78;
    Num r80;
    int32_t v86;
    Num r92;
    Num r100;
    Num r101;
    Num r108;
    Num r114;
    Num r115;
    int32_t v119;
    int32_t v120;
    Num r124;
    int32_t v125;
    Num r128;
    int32_t v130;
    Num r135;
    int32_t v136;
    Num r143;
    Num r144;
    Num r146;
    Num r148;
    Num r154;
    Num r160;
    Num r161;
    Num r163;
    Num r164;
    Num r165;
    Num r172;
    int32_t v176;
    Num r177;
    Num r178;
    Num r179;
    Num r180;
    Num r181;
    Num r182;
    int32_t v186;
    int32_t v195;
    Num r200;
    Num r202;
    Num r213;
    int32_t v230;
    Num r247;
    call(f_00144BC0, 0x158534, self + 4);
    r21 = 0.0f;
    v22 = i32(self + 0x1C);
    r25 = 0.0f;
    v27 = i32(self + 0x18);
    r29 = f32(v22 + 0x84);
    r33 = f32(v22 + 0x90);
    f32(frame.sp) = f32(v22 + 0x88) + f32(v22 + 0x7C) * 5.0f;
    f32(frame.sp + 4) = r33 + r29 * 5.0f;
    r37 = f32(v22 + 0x88);
    f32(frame.sp + 0x14) = f32(v22 + 0x90);
    f32(frame.sp + 0x10) = r37;
    if (call(f_001DA528, 0x15858C, v27) != 0) {
        v41 = i32(self + 0x34);
        if (v41 <= 0) {
            v47 = i32(self + 0x20);
            if ((uint32_t)v47 < (uint32_t)5) {
                if (v47 == 1) {
                    r108 = f32(0x3CD72C);
                    r114 = f32(self + 0x28) - f32(frame.sp + 0x10);
                    r115 = f32(self + 0x2C) - f32(frame.sp + 0x14);
                    f32(frame.sp + 0x20) = r114;
                    f32(frame.sp + 0x24) = r115;
                    if (!(r114 * r114 + r115 * r115 < r108 - 2.5f)) {
                        v120 = i32(self + 0x30);
                        i32(self + 0x30) = v120 - 1;
                        if (v120 - 1 >= 0) goto L1586E0;
                        v119 = 3;
                    } else {
                        v119 = 2;
                    }
                    i32(self + 0x20) = v119;
L1586E0:
                    r25 = 20.0f;
                    r21 = 0.0f;
                    u64(frame.sp) = u64(self + 0x28);
                } else {
                    if (v47 == 2) {
                        v86 = i32(self + 0x30);
                        u64(frame.sp) = u64(self + 0x28);
                        i32(self + 0x30) = v86 - 1;
                        if (v86 - 1 >= 0) {
                            r92 = f32(0x3CD72C);
                            r100 = f32(0x3CD718) - f32(frame.sp + 0x10);
                            r101 = f32(0x3CD71C) - f32(frame.sp + 0x14);
                            f32(frame.sp + 0x20) = r100;
                            f32(frame.sp + 0x24) = r101;
                            if (!(r92 - 2.5f < r100 * r100 + r101 * r101)) goto L158784;
                        }
                    } else {
                        if (v47 == 3) {
                            call(f_00159068, 0x158784, self);
                            goto L158784;
                        }
                        if (v47 == 4) goto L158784;
                        if (call(f_00159030, 0x1585F8, self) != 0) {
                            i32(self + 0x20) = 1;
                            u64(self + 0x28) = u64(0x3CD718);
                        }
                        v65 = i32(self + 0x24);
                        if (v65 == -100) {
                            v68 = call(f_00159300, 0x158634, self);
                            i32(self + 0x24) = v68;
                            if (v68 == v65) goto L158774;
                        }
                        r25 = 30.0f;
                        car = call(f_00179A08, 0x15864C, i32(self + 0x24));
                        r21 = 10.0f;
                        v78 = i32(self + 0x30);
                        f32(frame.sp) = f32(car + 0x88);
                        r80 = f32(car + 0x90);
                        i32(self + 0x30) = v78 - 1;
                        f32(frame.sp + 4) = r80;
                        if (v78 - 1 >= 0) goto L158784;
                    }
L158774:
                    i32(self + 0x20) = 3;
                }
            }
        } else {
            i32(self + 0x34) = v41 - 1;
            if (v41 == 1) i32(self + 0x34) = -100;
            r21 = -20.0f;
            i32(self + 0x24) = -100;
            r25 = -20.0f;
        }
    }
L158784:
    r124 = r25;
    v125 = call(f_00179888, 0x15878C);
    r128 = f32(frame.sp);
    if (v125 == 0) {
        r135 = f32(frame.sp + 4);
        v136 = i32(self + 4);
        i32(frame.sp + 0x34) = 0;
        f32(frame.sp + 0x30) = r128;
        f32(frame.sp + 0x38) = r135;
        r143 = f32(frame.sp + 0x34);
        r144 = r128 - f32(v136 + 0x88);
        f32(frame.sp + 0x40) = r144;
        r146 = -f32(v136 + 0x8C);
        f32(frame.sp + 0x44) = r146;
        r148 = r135 - f32(v136 + 0x90);
        f32(frame.sp + 0x48) = r148;
        r154 = r144 * f32(v136 + 0x64) + r146 * f32(v136 + 0x68) + r148 * f32(v136 + 0x6C);
        r160 = r144 * f32(v136 + 0x7C) + r146 * f32(v136 + 0x80) + r148 * f32(v136 + 0x84);
        r161 = f32(v136 + 0x70);
        r163 = r154 * r154 + r160 * r160;
        r164 = f32(v136 + 0x74);
        r165 = f32(v136 + 0x78);
        f32(frame.sp + 0x40) = r154;
        f32(frame.sp + 0x44) = r144 * r161 + r146 * r164 + r148 * r165;
        f32(frame.sp + 0x48) = r160;
        f32(frame.sp + 0x50) = r154;
        f32(frame.sp + 0x54) = r160;
        if (0.001f < r163) {
            r163 = sqrt(r163);
            r172 = 1.0f / r163;
            f32(frame.sp + 0x54) = r160 * r172;
            f32(frame.sp + 0x50) = r154 * r172;
        }
        v176 = 1;
        r177 = f32(v136 + 0x1B64);
        if (!(r124 < r143)) v176 = 0;
        r178 = r143;
        r179 = abs(r21);
        r180 = r178;
        r181 = abs(r25);
        r182 = r180;
        if (v176 == 0) {
            v186 = 1.0f < f32(frame.sp + 0x48);
        } else {
            v186 = f32(frame.sp + 0x48) < -1.0f;
        }
        if (!v186) {
            r213 = max(-1.0f, min(f32(frame.sp + 0x40), 1.0f));
            if (!(r177 < 13.333333f)) r182 = 0.7f;
        } else {
            i32(frame.sp + 0x60) = 0;
            f32(frame.sp + 0x64) = 1.0f;
            v195 = i32(self + 4);
            r200 = f32(v195 + 0x484);
            r202 = 1.0f * f32(frame.sp + 0x50) + -f32(frame.sp + 0x60) * f32(frame.sp + 0x54);
            if (v176 == 0) {
                r213 = r202 / r200;
            } else {
                r213 = max(-1.0f, min((r202 + f32(v195 + 0x114) * 0.9f) / r200, 1.0f));
            }
            if (call(f_0013E7B8, 0x1589A0, r163, Num(r177 - r179), r177, Num(9.81f)) == 0) {
                v230 = i32(self + 4);
                goto L158A08;
            }
            r181 = r179 - 2.2222223f;
        }
        v230 = i32(self + 4);
L158A08:
        r247 = f32(v230 + 0x1B80);
        r256 = r247 + (max(-1.0f, min(r213, 1.0f)) - r247) * 0.5f;
        if (!(r181 == 0.0f)) {
            if (!(r181 < r177)) {
                r178 = max(max(0.0f, min((r181 - r177) / 2.2222223f, 1.0f)), r143);
            } else {
                r182 = max(max(0.0f, min((r177 - r181 - 2.2222223f) / 4.444444f, 1.0f)), r182);
            }
        } else {
            r182 = 1.0f;
        }
        if (0.01f < r182) r178 = 0.0f;
        if (v176 == 0) {
            call(f_0018AA78, 0x158B3C, i32(self + 4), r256);
            call(f_0018AA70, 0x158B54, i32(self + 4), Num(max(0.0f, min(r178, 1.0f))));
            call(f_0018AA68, 0x158B68, i32(self + 4), Num(max(0.0f, min(r182, 1.0f))));
            call(f_0018AA58, 0x158B74, i32(self + 4), r180);
            call(f_0018AA30, 0x158B7C, i32(self + 4));
        } else {
            call(f_0018AA50, 0x158AF0, i32(self + 4), -1);
            call(f_0018AA70, 0x158AFC, i32(self + 4), r178);
            call(f_0018AA68, 0x158B08, i32(self + 4), r182);
            call(f_0018AA78, 0x158B14, i32(self + 4), r256);
            call(f_0018AA60, 0x158B24, i32(self + 4), Num(1.0f));
        }
        v130 = call(f_0018AA28, 0x158B94);
    } else {
        v130 = call(f_00144B60, 0x15879C, self + 4);
    }
    return ret(v130);
}
DECOMP_PORT(001584F0, 0)

static void decomp_00158BD0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00144BB0, 0x158BF0, self + 4);
    i32(self + 0x14) = 1;
    i32(self + 0x20) = 3;
    i32(self + 0x24) = -100;
    i32(self + 0x34) = 0;
    i32(self + 0x30) = 0;
    return ret(1);
}
DECOMP_PORT(00158BD0, 0)

static void decomp_00158C28(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x34);
    if (v1 < 0) {
        i32(self + 0x34) = v1 + 1;
        return ret(v1 + 1);
    }
    if (v1 == 0) i32(self + 0x34) = 0x59;
    return ret(0x59);
}
DECOMP_PORT(00158C28, 0)

static void decomp_00158C58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00158C58, 0)

static void decomp_00158C60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00158C60, 0)

static void decomp_00158C68(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x38), 0x158C80, self));
}
DECOMP_PORT(00158C68, 0)

static void decomp_00158C90(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00158C90, 0)

static void decomp_00158C98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(b + 0x1DC);
    i32(self + 0x1C) = b;
    i32(b + 0x1BE4) = 1;
    i32(self + 0x18) = v1;
    i32(self + 4) = b;
    return ret(1);
}
DECOMP_PORT(00158C98, 0)

static void decomp_00158CB8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00197758, self, b);
}
DECOMP_PORT(00158CB8, 0)

static void decomp_00158CC0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v4 = -1;
    Num r13 = 1000000.0f;
    int32_t i = 0;
    if (i32(self + 8) > 0) {
        for (;;) {
            int32_t car = call(f_00179A08, 0x158D08, i);
            Num r21 = f32(car + 0x88);
            Num r23 = f32(0x3CD718);
            f32(frame.sp) = r21;
            Num r25 = r21 - r23;
            Num r26 = f32(car + 0x90);
            Num r27 = r26 - f32(0x3CD71C);
            f32(frame.sp + 0x10) = r25;
            Num r29 = r25 * r25 + r27 * r27;
            f32(frame.sp + 4) = r26;
            f32(frame.sp + 0x14) = r27;
            if (r29 < r13) {
                r13 = r29;
                v4 = i;
            }
            ++i;
            if (i >= i32(self + 8)) break;
        }
    }
    return ret(v4);
}
DECOMP_PORT(00158CC0, 0)

static void decomp_00158D88(void) {
    Frame frame(0x50);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v15;
    int32_t v25;
    int32_t v2 = i32(self + 0x10);
    if (v2 == 0) {
        int32_t v5 = i32(self + 8);
        int32_t v6 = 0x13;
        v7 = frame.sp + 0x4C;
        for (;;) {
            i32(v7) = 0;
            v6 -= 0xA;
            i32(v7 - 4) = 0;
            i32(v7 - 8) = 0;
            i32(v7 - 0xC) = 0;
            i32(v7 - 0x10) = 0;
            i32(v7 - 0x14) = 0;
            i32(v7 - 0x18) = 0;
            i32(v7 - 0x1C) = 0;
            i32(v7 - 0x20) = 0;
            i32(v7 - 0x24) = 0;
            v7 -= 0x28;
            if (v6 < 0) {
                int32_t v8 = v5;
                int32_t v9 = 0;
                if (v8 <= 0) break;
                int32_t v10 = i32(self + 4);
                for (;;) {
                    int32_t v11 = -1;
                    Num r13 = -1.0f;
                    int32_t v14 = 0;
                    if (v8 <= 0) {
                        v15 = v9 + 1;
                        v25 = v11 * 0x10;
                    } else {
                        v15 = v9 + 1;
                        int32_t v16 = v14 * 4;
                        for (;;) {
                            if (i32(frame.sp + v16) != 0) {
                                ++v14;
                            } else {
                                Num r21 = f32(v14 * 0x10 + v10 + 4);
                                if (!(r13 < r21)) {
                                    ++v14;
                                } else {
                                    r13 = r21;
                                    v11 = v14;
                                    ++v14;
                                }
                            }
                            v16 = v14 * 4;
                            if (v14 >= v5) {
                                v25 = v11 * 0x10;
                                break;
                            }
                        }
                    }
                    int32_t v27 = v25 + v10;
                    i32(v27 + 0xC) = v15;
                    i32(frame.sp + v11 * 4) = 1;
                    if (v2 == 0) i32(v27 + 8) = v15;
                    v8 = i32(self + 8);
                    v9 = v15;
                    v7 = v9 < v8;
                    v5 = v8;
                    if (v7 == 0) return ret(v7);
                }
            }
        }
    }
    return ret(v7);
}
DECOMP_PORT(00158D88, kDiffNoResult)

static void decomp_00158EA0(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    int32_t car = call(f_00179A08, 0x158EB0, b);
    return ret(call(f_00151930, 0x158EC0, car, i32(0x3CD728)));
}
DECOMP_PORT(00158EA0, 0)

static void decomp_00158ED0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 4) = 0;
    i32(self + 0xC) = -1;
    if (b == 0) i32(self + 8) = -1;
    return ret(-1);
}
DECOMP_PORT(00158ED0, kDiffNoResult)

static void decomp_00158EF0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0018AA70, 0x158F14, i32(self), Num(0.0f));
    call(f_0018AA68, 0x158F24, i32(self), Num(1.0f));
    return tail(frame, f_0018AA80, i32(self), Num(0.0f));
}
DECOMP_PORT(00158EF0, 0)

static void decomp_00158F40(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = 0x3C;
    return ret(0x3C);
}
DECOMP_PORT(00158F40, 0)

static void decomp_00158F50(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v6 = i32(self + 0xC);
    i32(self + 0xC) = v6 - 1;
    if (v6 != 1) return ret(v6 - 1);
    if (!(f32(i32(self) + 0x74) < 0.1f)) {
        v17 = self;
    } else {
        call(f_0018A970, 0x158F9C);
        v17 = self;
    }
    return tail(frame, f_00144BB0, v17);
}
DECOMP_PORT(00158F50, 0)

static void decomp_00158FC0(void) {
    return ret(0);
}
DECOMP_PORT(00158FC0, 0)

static void decomp_00158FC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00158FC8, 0)

static void decomp_00158FD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00158FD0, 0)

static void decomp_00158FD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00158FD8, 0)

static void decomp_00158FE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00158FE0, 0)

static void decomp_00158FE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00158FE8, 0)

static void decomp_00158FF0(void) {
    return ret(0);
}
DECOMP_PORT(00158FF0, 0)

static void decomp_00158FF8(void) {
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    // reads register 2 on entry: v2
    i32(e) = 0;
    i32(d) = 0;
    return;
}
DECOMP_PORT(00158FF8, 0)

static void decomp_00159008(void) {
    return ret(0);
}
DECOMP_PORT(00159008, 0)

static void decomp_00159010(void) {
    return ret(0);
}
DECOMP_PORT(00159010, 0)

static void decomp_00159018(void) {
    return ret(0);
}
DECOMP_PORT(00159018, 0)

static void decomp_00159020(void) {
    return tail(f_00331DF0, 0x3F5A50 /* "idriver: SetCar not overridden" */);
}
DECOMP_PORT(00159020, 0)

static void decomp_00159030(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = call(f_00159570, 0x15904C, i32(0x3CD720));
    return ret(i32(self + 0x18) == v8);
}
DECOMP_PORT(00159030, 0)

static void decomp_00159068(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t car;
    int32_t v70;
    int32_t v73;
    int32_t v75;
    int32_t v81;
    int32_t v19;
    int32_t v20;
    int32_t v83;
    int32_t v85;
    int32_t roll;
    int32_t car2;
    int32_t v97;
    int32_t v100;
    int32_t v102;
    int32_t v41;
    int32_t v108;
    int32_t v48;
    int32_t v49;
    int32_t car3;
    int32_t v55;
    int32_t v122;
    int32_t v125;
    int32_t v127;
    v19 = 4;
    if (call(f_001DA528, 0x1590A0, i32(self + 0x18)) != 0) {
        v20 = call(f_00213260, 0x1590B8);
        i32(frame.sp) = -100;
        roll = call(f_0012F4F0, 0x1590D0, 4, 0x64);
        if (roll < 0x55 && call(f_00151930, 0x1590EC, i32(self + 0x1C), i32(0x3CD728)) != 0) {
            v41 = 2;
        } else {
            if (roll >= 0x46) {
                v48 = 0x64;
                i32(self + 0x30) = 0x77;
                v49 = 0;
                if (v20 > 0) {
                    if (v20 > 0) {
                        v55 = roll + v49;
                        if ((v20 & 1) == 0) goto L1591E0;
                    }
                    if (modulo(roll, v20) == i32(self + 0x18)) {
                        ++v49;
                    } else {
                        if (call(f_001DA528, 0x159180, modulo(roll, v20)) == 0) {
                            ++v49;
                        } else {
                            car = call(f_00179A08, 0x159190, modulo(roll, v20));
                            v70 = call(f_00151930, 0x15919C, car, i32(0x3CD728));
                            v73 = i32(0x3CD720);
                            if (v70 != 0) {
                                v75 = call(f_00159578, 0x1591AC, v73, modulo(roll, v20));
                                if (v75 >= 0x64) {
                                    ++v49;
                                    goto L1591CC;
                                }
                                i32(self + 0x30) = 0x1A3;
                                v48 = v75;
                                i32(frame.sp) = modulo(roll, v20);
                            }
                            ++v49;
                        }
                    }
L1591CC:
                    if (v49 >= v20) {
                        i32(self + 0x20) = 0;
                        goto L1592C4;
                    }
                    v55 = roll + v49;
L1591E0:
                    for (;;) {
                        v81 = i32(self + 0x18);
                        v83 = modulo(v55, v20);
                        v85 = v49 + 1;
                        if (v83 != v81) {
                            v85 = v49 + 1;
                            if (call(f_001DA528, 0x1591FC, v83) != 0) {
                                car2 = call(f_00179A08, 0x15920C, v83);
                                v97 = call(f_00151930, 0x159218, car2, i32(0x3CD728));
                                v100 = i32(0x3CD720);
                                if (v97 != 0) {
                                    v102 = call(f_00159578, 0x159228, v100, v83);
                                    v85 = v49 + 1;
                                    if (v102 >= v48) goto L159248;
                                    i32(self + 0x30) = 0x1A3;
                                    v48 = v102;
                                    i32(frame.sp) = v83;
                                }
                                v85 = v49 + 1;
                            }
L159248:
                            v81 = i32(self + 0x18);
                        }
                        v108 = roll + v85;
                        if (modulo(v108, v20) == v81) {
                            v49 += 2;
                        } else {
                            if (call(f_001DA528, 0x159268, modulo(v108, v20)) == 0) {
                                v49 += 2;
                            } else {
                                car3 = call(f_00179A08, 0x159278, modulo(v108, v20));
                                v122 = call(f_00151930, 0x159284, car3, i32(0x3CD728));
                                v125 = i32(0x3CD720);
                                if (v122 != 0) {
                                    v127 = call(f_00159578, 0x159294, v125, modulo(v108, v20));
                                    if (v127 >= v48) {
                                        v49 += 2;
                                        goto L1592B4;
                                    }
                                    i32(self + 0x30) = 0x1A3;
                                    v48 = v127;
                                    i32(frame.sp) = modulo(v108, v20);
                                }
                                v49 += 2;
                            }
                        }
L1592B4:
                        v55 = roll + v49;
                        if (v49 >= v20) break;
                    }
                }
                i32(self + 0x20) = 0;
L1592C4:
                v19 = i32(frame.sp);
                goto L1592C8;
            }
            v41 = 1;
        }
        i32(self + 0x30) = 0x4AE;
        i32(self + 0x20) = v41;
        u64(self + 0x28) = u64(0x3CD718);
        v19 = i32(frame.sp);
L1592C8:
        i32(self + 0x24) = v19;
    } else {
        i32(self + 0x20) = v19;
    }
    return ret(v19);
}
DECOMP_PORT(00159068, kDiffNoResult)

static void decomp_00159300(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v65;
    int32_t v68;
    int32_t v70;
    int32_t v76;
    int32_t v78;
    int32_t v15;
    int32_t v80;
    int32_t roll;
    int32_t car2;
    int32_t v92;
    int32_t v95;
    int32_t v97;
    int32_t v35;
    int32_t v103;
    int32_t v41;
    int32_t v43;
    int32_t v44;
    int32_t car3;
    int32_t v50;
    int32_t v117;
    int32_t v120;
    int32_t v122;
    int32_t car;
    i32(frame.sp) = -100;
    v15 = call(f_00213260, 0x15933C);
    roll = call(f_0012F4F0, 0x15934C, 4, 0x64);
    if (roll < 0x55 && call(f_00151930, 0x159368, i32(self + 0x1C), i32(0x3CD728)) != 0) {
        v35 = 2;
    } else {
        if (roll >= 0x46) {
            v43 = 0x64;
            i32(self + 0x30) = 0x77;
            v44 = 0;
            if (v15 > 0) {
                if (v15 > 0) {
                    v50 = roll + v44;
                    if ((v15 & 1) == 0) goto L159458;
                }
                if (modulo(roll, v15) == i32(self + 0x18)) {
                    ++v44;
                } else {
                    if (call(f_001DA528, 0x1593FC, modulo(roll, v15)) == 0) {
                        ++v44;
                    } else {
                        car = call(f_00179A08, 0x15940C, modulo(roll, v15));
                        v65 = call(f_00151930, 0x159418, car, i32(0x3CD728));
                        v68 = i32(0x3CD720);
                        if (v65 != 0) {
                            v70 = call(f_00159578, 0x159428, v68, modulo(roll, v15));
                            if (v70 >= 0x64) {
                                ++v44;
                                goto L159448;
                            }
                            i32(self + 0x30) = 0x1A3;
                            v43 = v70;
                            i32(frame.sp) = modulo(roll, v15);
                        }
                        ++v44;
                    }
                }
L159448:
                if (v44 >= v15) {
                    i32(self + 0x20) = 0;
                    goto L15953C;
                }
                v50 = roll + v44;
L159458:
                for (;;) {
                    v76 = i32(self + 0x18);
                    v78 = modulo(v50, v15);
                    v80 = v44 + 1;
                    if (v78 != v76) {
                        v80 = v44 + 1;
                        if (call(f_001DA528, 0x159474, v78) != 0) {
                            car2 = call(f_00179A08, 0x159484, v78);
                            v92 = call(f_00151930, 0x159490, car2, i32(0x3CD728));
                            v95 = i32(0x3CD720);
                            if (v92 != 0) {
                                v97 = call(f_00159578, 0x1594A0, v95, v78);
                                v80 = v44 + 1;
                                if (v97 >= v43) goto L1594C0;
                                i32(self + 0x30) = 0x1A3;
                                v43 = v97;
                                i32(frame.sp) = v78;
                            }
                            v80 = v44 + 1;
                        }
L1594C0:
                        v76 = i32(self + 0x18);
                    }
                    v103 = roll + v80;
                    if (modulo(v103, v15) == v76) {
                        v44 += 2;
                    } else {
                        if (call(f_001DA528, 0x1594E0, modulo(v103, v15)) == 0) {
                            v44 += 2;
                        } else {
                            car3 = call(f_00179A08, 0x1594F0, modulo(v103, v15));
                            v117 = call(f_00151930, 0x1594FC, car3, i32(0x3CD728));
                            v120 = i32(0x3CD720);
                            if (v117 != 0) {
                                v122 = call(f_00159578, 0x15950C, v120, modulo(v103, v15));
                                if (v122 >= v43) {
                                    v44 += 2;
                                    goto L15952C;
                                }
                                i32(self + 0x30) = 0x1A3;
                                v43 = v122;
                                i32(frame.sp) = modulo(v103, v15);
                            }
                            v44 += 2;
                        }
                    }
L15952C:
                    v50 = roll + v44;
                    if (v44 >= v15) break;
                }
            }
            i32(self + 0x20) = 0;
L15953C:
            v41 = i32(frame.sp);
            return ret(v41);
        }
        v35 = 1;
    }
    i32(self + 0x30) = 0x4AE;
    i32(self + 0x20) = v35;
    u64(self + 0x28) = u64(0x3CD718);
    v41 = i32(frame.sp);
    return ret(v41);
}
DECOMP_PORT(00159300, 0)

static void decomp_00159570(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xB0));
}
DECOMP_PORT(00159570, 0)

static void decomp_00159578(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(b * 0x10 + i32(self + 4) + 0xC));
}
DECOMP_PORT(00159578, 0)
