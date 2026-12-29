// Demolition Derby, Push-Off, Knock-Out and Red Rover: rules, ring-outs and the drivers of the arena.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0011B2E8(void), f_0011B8C8(void), f_0011C490(void), f_0011C7B0(void), f_0011CA78(void), f_0011DBF0(void);
void f_0011DC10(void), f_0011DC90(void), f_0011DEE0(void), f_0011DF78(void), f_0011E020(void), f_0011E860(void), f_0011E8C0(void);
void f_0011E960(void), f_0012DC30(void), f_0012E870(void), f_0012F470(void), f_0012F4F0(void), f_0013D460(void), f_0013E7B8(void);
void f_0013EEF0(void), f_0013F1E8(void), f_0013F958(void), f_0013FA88(void), f_00141680(void), f_001417B8(void), f_00143958(void);
void f_00143990(void), f_00143A30(void), f_00143D28(void), f_00143D60(void), f_00143DA8(void), f_00143DF0(void), f_00143E30(void);
void f_00143F48(void), f_00144368(void), f_001445F8(void), f_00144728(void), f_001447D8(void), f_00144858(void), f_00144868(void);
void f_00144878(void), f_00144968(void), f_00144970(void), f_00144A18(void), f_00144A90(void), f_00144AA0(void), f_00144AD8(void);
void f_00144B60(void), f_00144BB0(void), f_00144BC0(void), f_00144CA8(void), f_00144D00(void), f_00144EF8(void), f_001450A0(void);
void f_001452B8(void), f_00145498(void), f_001455B0(void), f_001455E0(void), f_001455F8(void), f_00145610(void), f_00145648(void);
void f_00145678(void), f_00145688(void), f_00145690(void), f_00145718(void), f_00145780(void), f_00145830(void), f_00145840(void);
void f_001458A8(void), f_001458F8(void), f_00145948(void), f_00145998(void), f_00145A18(void), f_00145A90(void), f_00145AD0(void);
void f_001511F0(void), f_00151878(void), f_00151930(void), f_00179888(void), f_00179920(void), f_00179A08(void), f_0018A970(void);
void f_0018AA28(void), f_0018AA30(void), f_0018AA50(void), f_0018AA58(void), f_0018AA60(void), f_0018AA68(void), f_0018AA70(void);
void f_0018AA78(void), f_0018AA80(void), f_00197758(void), f_00197890(void), f_001D6078(void), f_001D8F58(void), f_001DA528(void);
void f_001DA5D8(void), f_001DA9C8(void), f_00201368(void), f_002112E8(void), f_00211378(void), f_00213238(void), f_00213260(void);
void f_00257BB8(void), f_00327828(void), f_00327878(void), f_003278D8(void), f_00331DF0(void), f_0034CB98(void), f_003A5ECC(void);
void f_003A5FD0(void);
}

using namespace decomp_lang;

static void decomp_0013F1E8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r72;
    Num r9;
    Num r10;
    Num r75;
    Num r12;
    Num r13;
    Num r14;
    Num r15;
    Num r16;
    Num r17;
    Num r76;
    Num r19;
    Num r20;
    Num r22;
    Num r25;
    Num r26;
    Num r32;
    Num r33;
    Num r34;
    int32_t v39;
    Num r40;
    Num r42;
    Num r47;
    int32_t v51;
    Num r52;
    Num r54;
    Num r59;
    r9 = f32(self);
    r10 = f32(self + 4);
    r12 = f32(c + 0x88);
    r13 = f32(c + 0x90);
    r14 = f32(c + 0x64);
    r15 = r9 - r12;
    r16 = f32(c + 0x6C);
    r17 = r10 - r13;
    r19 = r14 * r15 + r16 * r17;
    r20 = f32(c + 0x7C);
    r22 = f32(c + 0x84);
    r25 = r20 * r15 + r22 * r17;
    r26 = f32(c + 0x10C);
    f32(frame.sp + 0x30) = f32(c + 0x104);
    f32(frame.sp + 0x34) = r26;
    f32(frame.sp) = r20;
    f32(frame.sp + 4) = r22;
    f32(frame.sp + 0x10) = r14;
    f32(frame.sp + 0x14) = r16;
    f32(frame.sp + 0x20) = r12;
    f32(frame.sp + 0x24) = r13;
    f32(frame.sp + 0x40) = r15;
    f32(frame.sp + 0x44) = r17;
    f32(frame.sp + 0x50) = r19;
    f32(frame.sp + 0x54) = r25;
    if (abs(r19) < 10.0f) {
        r32 = f32(frame.sp + 0x40);
        if (!(abs(r25) < 3.0f)) goto L13F2C0;
        r33 = -r19;
        r34 = r33 + r33;
        f32(self + 4) = r10 + r16 * r34;
        f32(self) = r9 + r14 * r34;
    }
    r32 = f32(frame.sp + 0x40);
L13F2C0:
    v39 = 1;
    r40 = f32(frame.sp);
    r42 = f32(frame.sp + 4);
    if (!(0.0f < r32 * r40 + f32(frame.sp + 0x44) * r42)) {
        v39 = 0;
        f32(b) = -f32(b);
        r47 = f32(frame.sp + 0x30);
    } else {
        r47 = f32(frame.sp + 0x30);
    }
    v51 = 1;
    r52 = f32(frame.sp + 0x34);
    r54 = r40 * r47 + r42 * r52;
    if (!(0.0f < r54)) v51 = 0;
    r59 = 1.3333334f;
    if (1.3333334f < abs(r54)) {
        v51 = v51 != 0;
        if (v39 == 0) {
            if (v51 != 0) i32(b) = 0;
        } else {
            v51 ^= 1;
            if (v51 != 0) i32(b) = 0;
        }
    }
    if (d != 0) {
        r72 = f32(c + 0x1B64) * 0.101936795f + 0.5f;
        r75 = f32(frame.sp + 0x24) + r52 * r72;
        r76 = f32(frame.sp + 0x20) + r47 * r72;
        f32(frame.sp + 0x64) = r75;
        f32(frame.sp + 0x60) = r76;
        call(f_00151878, 0x13F3C4, d, r76, r75);
        v51 = result();
        r59 = result_f();
        if (v51 == 0) {
            r59 = 0.44444445f;
            f32(b) = 0.44444445f;
        }
    }
    return ret_f(r59, v51);
}
DECOMP_PORT(0013F1E8, kDiffNoResult)

static void decomp_0013F8B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0013EEF0, self, b);
}
DECOMP_PORT(0013F8B8, 0)

static void decomp_0013F8C0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x13F8D4, 0x446DA0);
    Num r10 = f32(0x3F0FF4);
    i32(0x446D84) = 0x7F000000;
    i32(0x446D78) = (int32_t)0xFFFF0000u;
    i32(0x446D9C) = (int32_t)0xFFFF0000u;
    i32(0x446D8C) = 0x7B;
    f32(0x446D7C) = r10;
    i32(0x446D88) = 0;
    i32(0x446D98) = 0;
    f32(0x446D80) = r10;
    i32(0x446D90) = 0;
    i32(0x446D94) = 0;
    int32_t v21 = 0x16;
    for (;;) {
        --v21;
        if (v21 == -1) return ret_f(r10, -1);
    }
}
DECOMP_PORT(0013F8C0, kDiffFloatRet)

static void decomp_0013F958(void) {
    // reads register 2 on entry: v2
    return ret_f(30.0f);
}
DECOMP_PORT(0013F958, kDiffFloatRet | kDiffNoResult)

static void decomp_0013F968(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x13F984, 0x44, 0x3F3D10 /* "FootballDriver" */);
    call(f_00197890, 0x13F990, v7);
    i32(v7 + 4) = 0;
    i32(v7) = 0x3F4008;
    i32(v7 + 8) = 0;
    return ret(v7);
}
DECOMP_PORT(0013F968, 0)

static void decomp_0013F9B8(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x13F9D4, 0x48, 0x3F3D00 /* "KnockoffDriver" */);
    call(f_00197890, 0x13F9E0, v7);
    i32(v7) = 0x3F40C8;
    i32(v7 + 0xC) = 0x3CD524;
    call(f_0013FA88, 0x13FA00, v7 + 8);
    i32(v7 + 0x30) = 0;
    i32(v7 + 0x34) = 0;
    return ret(v7);
}
DECOMP_PORT(0013F9B8, 0)

static void decomp_0013FA20(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x13FA3C, 0x40, 0x3F3CF0 /* "DemoDerbyDriver" */);
    call(f_00197890, 0x13FA48, v7);
    i32(v7) = 0x3F4068;
    i32(v7 + 0x18) = 0;
    i32(v7 + 0x1C) = 0;
    i32(v7 + 0x3C) = 0x3CD520;
    call(f_0013FA88, 0x13FA70, v7 + 0x38);
    return ret(v7);
}
DECOMP_PORT(0013FA20, 0)

static void decomp_0013FA88(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 4);
    i32(self) = 0;
    i32(v1) = 0;
    return ret(v1);
}
DECOMP_PORT(0013FA88, kDiffNoResult)

static void decomp_0013FA98(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t car = call(f_00179A08, 0x13FAB8, b);
    Num r14 = f32(self + 4);
    Num r16 = f32(self);
    i32(frame.sp + 4) = 0;
    f32(frame.sp + 8) = r14;
    f32(frame.sp) = r16;
    f32(frame.sp + 4) = f32(car + 0x8C);
    return ret(call(f_001D6078, 0x13FAF4, frame.sp, car + 0x88, c, (int32_t)0xFF000000u, Num(0.1f)));
}
DECOMP_PORT(0013FA98, 0)

static void decomp_00140070(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v24;
    if (call(f_00143DA8, 0x140094, self, b) == 0) {
        int32_t v25 = i32(b + 0x260);
        if (call_at(i32(i32(v25) + 0x3C), 0x1400D0, v25) == 0) {
            if (call(f_00143D60, 0x140104, self, b) == 0) {
                if (call(f_00143D28, 0x140138, self, b) != 0) {
                    int32_t v62 = i32(b + 0x1DC);
                    i32(c) = 0x3F3C50 /* "You left the play area" */;
                    call(f_00201368, 0x140158, v62, -1, 1);
                }
                v24 = i32(c);
            } else {
                int32_t v48 = i32(b + 0x1DC);
                i32(c) = 0x3F3C38 /* "You left the zone!" */;
                call(f_00201368, 0x140124, v48, -1, 1);
                v24 = i32(c);
            }
        } else {
            int32_t v34 = i32(b + 0x1DC);
            i32(c) = 0x3F3C20 /* "Your car is wrecked" */;
            call(f_00201368, 0x1400F0, v34, -1, 2);
            v24 = i32(c);
        }
    } else {
        int32_t v17 = i32(b + 0x1DC);
        i32(c) = 0x3F3C08 /* "You didn't make it!" */;
        call(f_00201368, 0x1400B4, v17, -1, 4);
        v24 = i32(c);
    }
    return ret(v24 != 0);
}
DECOMP_PORT(00140070, 0)

static void decomp_00140178(void) {
    Frame frame(0x80);
    call(f_003278D8, 0x1401A8);
    int32_t v19 = 0;
    int32_t v20 = 1;
    for (;;) {
        int32_t v23 = v19 * 0xC;
        int32_t v30 = modulo(v20, 0x18) * 0xC;
        call(f_00327828, 0x1401DC, v23 + 0x3CD254, v30 + 0x3CD254);
        call(f_00327828, 0x1401E8, v23 + 0x3CD3DC, v30 + 0x3CD3DC);
        v19 = v20;
        v20 = v19 + 1;
        if (v19 >= 0x18) return tail(frame, f_00327878);
    }
}
DECOMP_PORT(00140178, 0)

static void decomp_00140220(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0011E020, 0x140244, 1);
    call(f_001417B8, 0x140250, self, b);
    int32_t v20 = call(f_002112E8, 0x140258, b);
    int32_t v29 = call_at(i32(i32(self) + 0x24), 0x140270, self, v20);
    if (v29 != 0) {
        call(f_00143DF0, 0x140280, self);
        v29 = call(f_00143A30, 0x140290, self, b, v20);
        if (v29 == 0) return tail(frame, f_00143990, self, b, v20);
    }
    return ret(v29);
}
DECOMP_PORT(00140220, 0)

static void decomp_001404D8(void) {
    const int32_t self = arg(0);
    i32(self + 0x90) = i32(kRaceTick);
    return ret(0x3D0000);
}
DECOMP_PORT(001404D8, 0)

static void decomp_001404E8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r16 = f32(0x3CD240);
    Num r22 = f32(0x3CD3C0);
    Num r26 = (to_float(c) + 1.0f) / (to_float(i32(self + 0x3C)) + 1.0f);
    Num r27 = f32(0x3CD3BC);
    Num r30 = f32(0x3CD23C);
    Num r40 = r27 + (f32(0x3CD3C4) - r27) * r26;
    Num r41 = r30 + (f32(0x3CD234) - r30) * r26;
    Num r42 = r22 + (f32(0x3CD3C8) - r22) * r26;
    Num r43 = r16 + (f32(0x3CD238) - r16) * r26;
    f32(frame.sp) = r40;
    Num r44 = r41 - r40;
    f32(frame.sp + 0x10) = r41;
    f32(frame.sp + 4) = r42;
    Num r45 = r43 - r42;
    f32(frame.sp + 0x14) = r43;
    Num r47 = r44 * r44 + r45 * r45;
    f32(frame.sp + 0x20) = r44;
    f32(frame.sp + 0x24) = r45;
    if (0.01f < r47) {
        Num r49 = rsqrt(1.0f, r47);
        f32(frame.sp + 0x24) = r45 * r49;
        f32(frame.sp + 0x20) = r44 * r49;
    }
    call(f_001D8F58, 0x1405E8, b, frame.sp, frame.sp + 0x20);
    i32(b + 0x44) = 2;
    return ret(1);
}
DECOMP_PORT(001404E8, 0)

static void decomp_001406B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001406B0, 0)

static void decomp_001406B8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v15 = 0;
    if (call(f_001DA5D8, 0x1406DC) != 0) v15 = call(f_00144858, 0x1406F8, self + b * 0x48 + 8) == 0;
    return ret(v15);
}
DECOMP_PORT(001406B8, 0)

static void decomp_001407B0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x24A0) = 0;
    return;
}
DECOMP_PORT(001407B0, 0)

static void decomp_001407B8(void) {
    const int32_t self = arg(0);
    i32(self + 0x24A0) = 1;
    return ret(1);
}
DECOMP_PORT(001407B8, 0)

static void decomp_001407C8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x1407F0, b, 0, 0x620);
    int32_t v15 = i32(self + 0x2498);
    i8(b + 8) = 0;
    i32(b) = v15;
    int32_t v16 = i32(self + 0x2498);
    int32_t i = 0;
    if (v16 > 0) {
        v16 = 0x48;
        for (;;) {
            int32_t v23 = i * v16;
            int32_t v27 = i * 0xC;
            ++i;
            i32(v27 + b + 0x10) = i32(v23 + self + 0x30);
            v16 = 0x48;
            if (i >= i32(self + 0x2498)) break;
        }
    }
    return ret(v16);
}
DECOMP_PORT(001407C8, 0)

static void decomp_00140BF0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00143F48, 0x140C00, self, b);
    return ret(1);
}
DECOMP_PORT(00140BF0, 0)

static void decomp_00140C10(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = call(f_002112E8, 0x140C34, b);
    if (call(f_00144728, 0x140C40) != 0 && call_at(i32(i32(self) + 0x24), 0x140C58, self, v11) != 0) call(f_001447D8, 0x140C6C, self, kKeep, v11);
    call(f_0013EEF0, 0x140C78, b, v11);
    call(f_00144368, 0x140C84, self);
    call(f_001445F8, 0x140C94, self, kKeep, v11);
    return tail(frame, f_00143E30, self, b);
}
DECOMP_PORT(00140C10, 0)

static void decomp_00140CB8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(c) = i32(b * 0x48 + self + 0x24);
    return ret(1);
}
DECOMP_PORT(00140CB8, 0)

static void decomp_00140CD8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x249C));
}
DECOMP_PORT(00140CD8, 0)

static void decomp_00140CE0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19 = 0;
    if (call(f_00144858, 0x140D0C, self + b * 0x48 + 8) != 0) v19 = i32(self + 0x249C) == 0;
    return ret(v19);
}
DECOMP_PORT(00140CE0, 0)

static void decomp_00140F58(void) {
    Frame frame(0x80);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v25;
    int32_t v26;
    int32_t v40;
    int32_t car = call(f_00179A08, 0x140F78, b);
    int32_t v16 = i32(kArena);
    int32_t i = 0;
    int32_t v19 = 0;
    int32_t v20 = i32(v16 + 0x800);
    f32(frame.sp) = f32(car + 0x88);
    Num r23 = 10000000.0f;
    f32(frame.sp + 4) = f32(car + 0x90);
    if (v20 <= 0) {
        v25 = frame.sp + 0x10;
        v26 = frame.sp + 0x20;
        v40 = i32(kArena);
    } else {
        v25 = frame.sp + 0x10;
        v26 = frame.sp + 0x20;
        int32_t v27 = i * 8;
        for (;;) {
            int32_t v29 = v27 + v16;
            Num r33 = f32(v29 + 4) - f32(frame.sp + 4);
            Num r34 = f32(v29) - f32(frame.sp);
            Num r36 = r34 * r34 + r33 * r33;
            f32(frame.sp + 0x14) = r33;
            f32(frame.sp + 0x10) = r34;
            if (r36 < r23) {
                r23 = r36;
                v19 = i;
            }
            ++i;
            v27 = i * 8;
            if (i >= v20) {
                v40 = i32(kArena);
                break;
            }
        }
    }
    int32_t v41 = v19 + d;
    int32_t v45 = i32(v40 + 0x800);
    int32_t v50 = modulo(v41, v45) * 8 + v40;
    u64(frame.sp + 0x10) = u64(v50);
    int32_t v59 = modulo(modulo(v41, v45) + 1, i32(v40 + 0x800)) * 8 + v40;
    Num r61 = f32(v59) - f32(v50);
    f32(frame.sp + 0x40) = r61;
    Num r62 = -r61;
    Num r63 = f32(v59 + 4);
    Num r64 = f32(v50 + 4);
    f32(frame.sp + 0x44) = r62;
    Num r65 = r63 - r64;
    Num r67 = r65 * r65 + r62 * r62;
    f32(frame.sp + 0x40) = r65;
    if (0.01f < r67) {
        Num r71 = rsqrt(1.0f, r67);
        f32(frame.sp + 0x44) = r62 * r71;
        f32(frame.sp + 0x40) = r65 * r71;
    }
    u64(frame.sp + 0x30) = u64(frame.sp + 0x40);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x30);
    call(f_001D8F58, 0x1410F8, c, v25, v26);
    return ret(1);
}
DECOMP_PORT(00140F58, 0)

static void decomp_00141110(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t car = call(f_00179A08, 0x141138, c);
    return ret(call(f_001511F0, 0x141154, i32(kArena), b, c, i32(self + 0x2498), car + 0x224));
}
DECOMP_PORT(00141110, 0)

static void decomp_00141170(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F3DF0;
    call(f_0012DC30, 0x1411A4, i32(self + 4));
    i32(self + 4) = 0;
    call(f_0012DC30, 0x1411B0, i32(kArena));
    i32(kArena) = 0;
    i32(0x3CD57C) = 0;
    return tail(frame, f_001DA9C8, self, b);
}
DECOMP_PORT(00141170, 0)

static void decomp_001411E0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v24;
    int32_t v57;
    i32(c) = 0;
    if (call(f_00144970, 0x141208, self, b) == 0) {
        int32_t v25 = i32(b + 0x260);
        if (call_at(i32(i32(v25) + 0x3C), 0x141244, v25) == 0) {
            if (call(f_00151930, 0x141278, b, i32(self + 0x28)) != 0) {
                v24 = i32(self + 0x43C);
            } else {
                int32_t v47 = i32(b + 0x1DC);
                i32(c) = 0x3F3AB0 /* "You're out!" */;
                call(f_00201368, 0x14129C, v47, -1, 1);
                v24 = i32(self + 0x43C);
            }
        } else {
            int32_t v34 = i32(b + 0x1DC);
            i32(c) = 0x3F3A98 /* "Your car is wrecked!" */;
            call(f_00201368, 0x141264, v34, -1, 2);
            v24 = i32(self + 0x43C);
        }
    } else {
        int32_t v17 = i32(b + 0x1DC);
        i32(c) = 0x3F3A80 /* "Your time ran out!" */;
        call(f_00201368, 0x141228, v17, -1, 5);
        v24 = i32(self + 0x43C);
    }
    if (i32(self + 0x10) != v24 - 3) {
        v57 = i32(c);
    } else {
        int32_t i = 0;
        if (v24 <= 0) {
            v57 = i32(c);
        } else {
            v57 = i32(c);
            int32_t v59 = i * 8;
            for (;;) {
                ++i;
                i32(v59 + self + 0x30) = i32(kRaceTick);
                v59 = i * 8;
                if (i >= i32(self + 0x43C)) break;
            }
        }
    }
    return ret(v57 != 0);
}
DECOMP_PORT(001411E0, 0)

static void decomp_001413A0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_001417B8, 0x1413C0, self, b);
    int32_t v14 = call(f_002112E8, 0x1413C8, b);
    int32_t v19 = call(f_00144968, 0x1413D4);
    if (v19 != 0) {
        v19 = call_at(i32(i32(self) + 0x24), 0x1413EC, self, v14);
        if (v19 != 0) return tail(frame, f_00144A18, self, kKeep, v14);
    }
    return ret(v19);
}
DECOMP_PORT(001413A0, 0)

static void decomp_00141510(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10 = i32(b + 0x1DC);
    int32_t v13 = i32(c + 0x1DC);
    int32_t v17 = call_at(i32(i32(self) + 0x24), 0x141544, self, v10, c);
    if (v17 != 0) {
        v17 = v10 * 8;
        if (call_at(i32(i32(self) + 0x24), 0x14155C, self, v13) != 0) {
            int32_t v30 = self + v17 + 0x2C;
            call(f_00144AA0, 0x141574, v30);
            int32_t v37 = self + v13 * 8 + 0x2C;
            call(f_00144AA0, 0x141588, v37);
            v17 = i32(self + 0x43C) - i32(self + 0x10) < 3;
            if (v17 == 0) {
                call(f_00144A90, 0x1415A8, v30);
                return tail(frame, f_00144A90, v37);
            }
        }
    }
    return ret(v17);
}
DECOMP_PORT(00141510, 0)

static void decomp_00141638(void) {
    const int32_t self = arg(0);
    if (i32(self + 0x10) >= i32(self + 0xC) - 1) i32(self + 0x14) = 1;
    return ret(1);
}
DECOMP_PORT(00141638, kDiffNoResult)

static void decomp_00141660(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0;
    i32(self + 8) = -1;
    if (b == 0) i32(self + 0xC) = -1;
    return ret(-1);
}
DECOMP_PORT(00141660, kDiffNoResult)

static void decomp_00141680(void) {
    const int32_t self = arg(0);
    return ret(~i32(self + 8) == 0);
}
DECOMP_PORT(00141680, 0)

static void decomp_00141690(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v15 = 0;
    if (call(f_001DA5D8, 0x1416B4) != 0) v15 = call(f_00141680, 0x1416CC, i32(self + 8) + b * 0x10) == 0;
    return ret(v15);
}
DECOMP_PORT(00141690, 0)

static void decomp_001416F0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x20) = 0;
    return;
}
DECOMP_PORT(001416F0, 0)

static void decomp_001416F8(void) {
    const int32_t self = arg(0);
    i32(self + 0x20) = 1;
    return ret(1);
}
DECOMP_PORT(001416F8, 0)

static void decomp_00141708(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v25;
    int32_t v28;
    int32_t v12 = call(f_003A5FD0, 0x141730, b, 0, 0x620);
    int32_t v15 = i32(self + 0xC);
    int32_t v16 = 0;
    i8(b + 8) = 0;
    i32(b) = v15;
    int32_t v17 = i32(self + 0xC);
    int32_t i = 0;
    if (v17 > 0) {
        int32_t v19 = i32(self + 8);
        v12 = i * 0x10;
        for (;;) {
            int32_t v23 = i32(v19 + v12 + 0xC);
            if (v23 != -1) {
                v25 = v17 - v23;
                v28 = i * 0xC;
            } else {
                v25 = v16 + 1;
                v28 = i * 0xC;
                v16 = v25;
            }
            i32(v28 + b + 0x10) = v25;
            ++i;
            v17 = i32(self + 0xC);
            v12 = i * 0x10;
            if (i >= v17) break;
        }
    }
    return ret(v12);
}
DECOMP_PORT(00141708, 0)

static void decomp_001417B8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_002112E8, 0x1417D8, b);
    call(f_0013EEF0, 0x1417E4, b, v10);
    return tail(frame, f_00144AD8, self);
}
DECOMP_PORT(001417B8, 0)

static void decomp_00141800(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_002112E8, 0x141820, b);
    int32_t v16 = i32(i32(self + 8) + v10 * 0x10);
    if (v16 != 0) call(f_0011E960, 0x141840, v16);
    return ret(1);
}
DECOMP_PORT(00141800, 0)

static void decomp_00141858(void) {
    const int32_t self = arg(0);
    i32(self + 0x14) = 1;
    return ret(1);
}
DECOMP_PORT(00141858, 0)

static void decomp_00141868(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x14));
}
DECOMP_PORT(00141868, 0)

static void decomp_00141870(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16 = 0;
    if (call(f_00141680, 0x141898, i32(self + 8) + b * 0x10) != 0) v16 = i32(self + 0x14) == 0;
    return ret(v16);
}
DECOMP_PORT(00141870, 0)

static void decomp_00141B80(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x260);
    return ret(call_at(i32(i32(v4) + 0x3C), 0x141B9C, v4));
}
DECOMP_PORT(00141B80, 0)

static void decomp_00141BA8(void) {
    return ret(-1);
}
DECOMP_PORT(00141BA8, 0)

static void decomp_00141BB8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    // reads register 2 on entry: v19
    Num r1 = f32(c);
    f32(self) = r1;
    Num r5 = f32(c + 8);
    Num r8 = rsqrt(1.0f, r1 * r1 + r5 * r5);
    f32(self + 4) = r5 * r8;
    f32(self) = r1 * r8;
    Num r11 = f32(c + 0x18);
    f32(b) = r11;
    Num r13 = f32(c + 0x20);
    Num r16 = rsqrt(1.0f, r11 * r11 + r13 * r13);
    Num r17 = r13 * r16;
    f32(b + 4) = r17;
    f32(b) = r11 * r16;
    return ret_f(r17);
}
DECOMP_PORT(00141BB8, kDiffFloatRet)

static void decomp_00141C18(void) {
    const int32_t self = arg(0);
    if ((uint32_t)self >= (uint32_t)5 || self == 0) return ret(0);
    if (self == 1) return ret(3);
    if (self == 3) return ret(1);
    return ret(2);
}
DECOMP_PORT(00141C18, 0)

static void decomp_00141C60(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    int32_t v16;
    Num r18;
    Num r23;
    int32_t v24;
    int32_t v28;
    Num r30;
    Num r34;
    int32_t v42;
    Num r47;
    Num r53;
    int32_t v59;
    int32_t v64;
    Num r71;
    Num r74;
    int32_t v95;
    Num r104;
    Num r106;
    Num r114;
    int32_t v115;
    Num r118;
    Num r124;
    int32_t v125;
    Num r132;
    Num r133;
    Num r135;
    Num r137;
    Num r143;
    Num r149;
    Num r150;
    Num r152;
    Num r153;
    Num r154;
    Num r161;
    int32_t v165;
    Num r166;
    Num r167;
    Num r168;
    Num r169;
    Num r170;
    Num r171;
    int32_t v175;
    int32_t v184;
    Num r189;
    Num r191;
    Num r202;
    int32_t v219;
    Num r236;
    Num r245;
    v16 = i32(self + 0x40);
    if (v16 != 0) {
        r18 = 0.0f;
        call(f_00144BC0, 0x141CB0, self + 4);
        r23 = 0.0f;
        v24 = i32(self + 0x1C);
        v28 = i32(self + 0x18);
        r30 = f32(v24 + 0x84);
        r34 = f32(v24 + 0x90);
        f32(frame.sp) = f32(v24 + 0x88) + f32(v24 + 0x7C) * 5.0f;
        f32(frame.sp + 4) = r34 + r30 * 5.0f;
        f32(frame.sp + 0x10) = f32(v24 + 0x88);
        f32(frame.sp + 0x14) = f32(v24 + 0x90);
        if (call(f_001DA528, 0x141D04, v28) != 0) {
            v42 = i32(self + 0x30);
            if (v42 <= 0) {
                v59 = i32(self + 0x20);
                if (v59 == 1) {
                    v95 = i32(self + 0x34);
                    i32(self + 0x34) = v95 - 1;
                    if (v95 == 1) i32(self + 0x14) = v59;
                    u64(frame.sp) = u64(self + 0x24);
                    r104 = f32(self + 0x24) - f32(frame.sp + 0x10);
                    r23 = 15.0f;
                    r106 = f32(self + 0x28) - f32(frame.sp + 0x14);
                    f32(frame.sp + 0x20) = r104;
                    f32(frame.sp + 0x24) = r106;
                    if (r104 * r104 + r106 * r106 < 25.0f) r23 = r18;
                    call(f_00144D00, 0x141EB4, self);
                } else {
                    if (v59 >= 2) {
                        if (v59 == 2) {
                            call(f_001450A0, 0x141EC4, self);
                        } else if (v59 != 3) goto L141ED0;
                        r18 = 0.0f;
                        r23 = 0.0f;
                    } else {
                        if (v59 == 0) {
                            v64 = i32(self + 0x2C);
                            i32(self + 0x2C) = v64 - 1;
                            if (v64 - 1 < 0) i32(self + 0x20) = 2;
                            r71 = f32(self + 0x24) - f32(frame.sp + 0x10);
                            r74 = f32(self + 0x28) - f32(frame.sp + 0x14);
                            f32(frame.sp + 0x30) = r71;
                            f32(frame.sp + 0x34) = r74;
                            if (r71 * r71 + r74 * r74 < 25.0f) {
                                i32(self + 0x20) = 1;
                                call(f_001452B8, 0x141E1C, self, 1);
                            }
                            r23 = 100.0f;
                            u64(frame.sp) = u64(self + 0x24);
                            call(f_00144D00, 0x141E3C, self);
                        }
                    }
                }
            } else {
                i32(self + 0x14) = 1;
                i32(self + 0x30) = v42 - 1;
                if (v42 == 1) i32(self + 0x30) = -100;
                r47 = f32(v24 + 0x7C);
                r53 = f32(v24 + 0x88);
                r18 = -20.0f;
                f32(frame.sp + 0x24) = f32(v24 + 0x90) + f32(v24 + 0x84) * -5.0f;
                f32(frame.sp + 0x20) = r53 + r47 * -5.0f;
                u64(frame.sp) = u64(frame.sp + 0x20);
                r23 = -20.0f;
            }
        }
L141ED0:
        r114 = r23;
        v115 = call(f_00179888, 0x141ED8);
        r118 = f32(frame.sp);
        if (v115 == 0) {
            r124 = f32(frame.sp + 4);
            v125 = i32(self + 4);
            i32(frame.sp + 0x44) = 0;
            f32(frame.sp + 0x40) = r118;
            f32(frame.sp + 0x48) = r124;
            r132 = f32(frame.sp + 0x44);
            r133 = r118 - f32(v125 + 0x88);
            f32(frame.sp + 0x50) = r133;
            r135 = -f32(v125 + 0x8C);
            f32(frame.sp + 0x54) = r135;
            r137 = r124 - f32(v125 + 0x90);
            f32(frame.sp + 0x58) = r137;
            r143 = r133 * f32(v125 + 0x64) + r135 * f32(v125 + 0x68) + r137 * f32(v125 + 0x6C);
            r149 = r133 * f32(v125 + 0x7C) + r135 * f32(v125 + 0x80) + r137 * f32(v125 + 0x84);
            r150 = f32(v125 + 0x70);
            r152 = r143 * r143 + r149 * r149;
            r153 = f32(v125 + 0x74);
            r154 = f32(v125 + 0x78);
            f32(frame.sp + 0x50) = r143;
            f32(frame.sp + 0x54) = r133 * r150 + r135 * r153 + r137 * r154;
            f32(frame.sp + 0x58) = r149;
            f32(frame.sp + 0x60) = r143;
            f32(frame.sp + 0x64) = r149;
            if (0.001f < r152) {
                r152 = sqrt(r152);
                r161 = 1.0f / r152;
                f32(frame.sp + 0x64) = r149 * r161;
                f32(frame.sp + 0x60) = r143 * r161;
            }
            v165 = 1;
            r166 = f32(v125 + 0x1B64);
            if (!(r114 < r132)) v165 = 0;
            r167 = r132;
            r168 = abs(r18);
            r169 = r167;
            r170 = abs(r23);
            r171 = r169;
            if (v165 == 0) {
                v175 = 1.0f < f32(frame.sp + 0x58);
            } else {
                v175 = f32(frame.sp + 0x58) < -1.0f;
            }
            if (!v175) {
                r202 = max(-1.0f, min(f32(frame.sp + 0x50), 1.0f));
                if (!(r166 < 13.333333f)) r171 = 0.7f;
            } else {
                i32(frame.sp + 0x70) = 0;
                f32(frame.sp + 0x74) = 1.0f;
                v184 = i32(self + 4);
                r189 = f32(v184 + 0x484);
                r191 = 1.0f * f32(frame.sp + 0x60) + -f32(frame.sp + 0x70) * f32(frame.sp + 0x64);
                if (v165 == 0) {
                    r202 = r191 / r189;
                } else {
                    r202 = max(-1.0f, min((r191 + f32(v184 + 0x114) * 0.9f) / r189, 1.0f));
                }
                if (call(f_0013E7B8, 0x1420EC, r152, Num(r166 - r168), r166, Num(9.81f)) == 0) {
                    v219 = i32(self + 4);
                    goto L142154;
                }
                r170 = r168 - 2.2222223f;
            }
            v219 = i32(self + 4);
L142154:
            r236 = f32(v219 + 0x1B80);
            r245 = r236 + (max(-1.0f, min(r202, 1.0f)) - r236) * 0.5f;
            if (!(r170 == 0.0f)) {
                if (!(r170 < r166)) {
                    r167 = max(max(0.0f, min((r170 - r166) / 2.2222223f, 1.0f)), r132);
                } else {
                    r171 = max(max(0.0f, min((r166 - r170 - 2.2222223f) / 4.444444f, 1.0f)), r171);
                }
            } else {
                r171 = 1.0f;
            }
            if (0.01f < r171) r167 = 0.0f;
            if (v165 == 0) {
                call(f_0018AA78, 0x142288, i32(self + 4), r245);
                call(f_0018AA70, 0x1422A0, i32(self + 4), Num(max(0.0f, min(r167, 1.0f))));
                call(f_0018AA68, 0x1422B4, i32(self + 4), Num(max(0.0f, min(r171, 1.0f))));
                call(f_0018AA58, 0x1422C0, i32(self + 4), r169);
                call(f_0018AA30, 0x1422C8, i32(self + 4));
            } else {
                call(f_0018AA50, 0x14223C, i32(self + 4), -1);
                call(f_0018AA70, 0x142248, i32(self + 4), r167);
                call(f_0018AA68, 0x142254, i32(self + 4), r171);
                call(f_0018AA78, 0x142260, i32(self + 4), r245);
                call(f_0018AA60, 0x142270, i32(self + 4), Num(1.0f));
            }
            v16 = call(f_0018AA28, 0x1422E0);
        } else {
            v16 = call(f_00144B60, 0x141EE8, self + 4);
        }
    }
    return ret(v16);
}
DECOMP_PORT(00141C60, kDiffNoResult)

static void decomp_00142318(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00144BB0, 0x142338, self + 4);
    i32(self + 0x14) = 1;
    i32(self + 0x3C) = 1;
    i32(self + 0x20) = 2;
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 0;
    i32(self + 0x38) = 1;
    return ret(1);
}
DECOMP_PORT(00142318, 0)

static void decomp_00142370(void) {
    int32_t v6 = result();
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    if (d >= 0x1B) {
        int32_t v3 = i32(self + 0x30);
        if (v3 < 0) {
            i32(self + 0x30) = v3 + 1;
            return ret(v3 + 1);
        }
        v6 = 0x77;
        if (v3 == 0) i32(self + 0x30) = v6;
    }
    return ret(v6);
}
DECOMP_PORT(00142370, 0)

static void decomp_001423A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001423A8, 0)

static void decomp_001423B0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x40) = 0;
    return;
}
DECOMP_PORT(001423B0, 0)

static void decomp_001423B8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    i32(self + 0x40) = 1;
    int32_t v6 = i32(self);
    return ret(call_at(i32(v6 + 0x38), 0x1423DC, self, 1, v6));
}
DECOMP_PORT(001423B8, 0)

static void decomp_001423E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001423E8, 0)

static void decomp_001423F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(b + 0x1BE4) = 1;
    i32(self + 0x18) = i32(b + 0x1DC);
    i32(self + 0x1C) = b;
    i32(self + 0x40) = 0;
    i32(self + 4) = b;
    return ret(1);
}
DECOMP_PORT(001423F0, 0)

static void decomp_00142410(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00197758, self, b);
}
DECOMP_PORT(00142410, 0)

static void decomp_00142418(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    Num r259;
    Num r263;
    int32_t v264;
    Num r265;
    Num r266;
    Num r267;
    Num r268;
    Num r269;
    int32_t v15;
    int32_t v273;
    int32_t v23;
    int32_t v282;
    int32_t v28;
    Num r287;
    Num r289;
    int32_t v39;
    int32_t v41;
    Num r300;
    Num r302;
    int32_t v308;
    Num r61;
    Num r64;
    int32_t v71;
    Num r329;
    Num r338;
    int32_t v96;
    int32_t v104;
    int32_t car;
    Num r129;
    Num r132;
    int32_t v137;
    int32_t v144;
    Num r149;
    Num r155;
    int32_t v163;
    int32_t roll;
    Num r201;
    Num r204;
    int32_t v205;
    Num r213;
    int32_t v214;
    Num r217;
    Num r225;
    int32_t v226;
    Num r230;
    Num r231;
    Num r233;
    Num r235;
    Num r241;
    Num r247;
    Num r248;
    Num r250;
    Num r251;
    Num r252;
    v15 = i32(self + 0x34);
    if (v15 != 0) {
        if (call(f_001DA528, 0x142460, i32(self + 0x2C)) != 0) {
            v23 = i32(self + 4);
            if (v23 == 1) {
                v71 = call(f_001455E0, 0x1424AC, self);
                v39 = self;
                if (call(f_001455B0, 0x1424BC, kKeep, 2) >= v71) goto L142590;
            } else {
                if (v23 < 2) {
                    v28 = self + 0x18;
                    if (v23 != 0) goto L142594;
                    call(f_00145498, 0x14257C, self);
                    v28 = self + 0x18;
                    goto L142594;
                }
                if (v23 == 2) {
                    v41 = call(f_001455E0, 0x1424D8, self);
                    v39 = self;
                    if (call(f_001455B0, 0x1424E8, kKeep, 0xC) >= v41) {
                        call(f_00145610, 0x142500, frame.sp, self);
                        r61 = f32(self + 0xC) - f32(frame.sp);
                        r64 = f32(self + 0x10) - f32(frame.sp + 4);
                        f32(frame.sp + 0x10) = r61;
                        f32(frame.sp + 0x14) = r64;
                        if (!(r61 * r61 + r64 * r64 < 100.0f)) goto L142590;
                        v39 = self;
                    }
                } else {
                    v28 = self + 0x18;
                    if (v23 != 3) goto L142594;
                    v28 = self + 0x18;
                    if (call(f_001DA528, 0x142558, i32(self + 0x14)) != 0) goto L142594;
                    v39 = self;
                }
            }
            call(f_001455F8, 0x14256C, v39, 0);
            v28 = self + 0x18;
            goto L142594;
        }
        call(f_001455F8, 0x142590, self, 0);
L142590:
        v28 = self + 0x18;
L142594:
        call(f_00144BC0, 0x14259C, v28);
        v96 = i32(self + 4);
        f32(frame.sp + 0xB0) = 0.0f;
        u64(frame.sp + 0x20) = u64(0x3CD208);
        if (v96 != 1) {
            if (v96 >= 2) {
                if (v96 == 2) goto L142634;
                v104 = frame.sp + 0x20;
                if (v96 != 3) goto L1427E4;
                car = call(f_00179A08, 0x1426C8, i32(self + 0x14));
                f32(frame.sp + 0x20) = f32(car + 0x88);
                f32(frame.sp + 0x24) = f32(car + 0x90);
                call(f_00145610, 0x1426E8, frame.sp + 0x30, self);
                r129 = f32(frame.sp + 0x30) - f32(frame.sp + 0x20);
                r132 = f32(frame.sp + 0x34) - f32(frame.sp + 0x24);
                v137 = i32(self + 0x30);
                f32(frame.sp + 0x50) = r129;
                f32(frame.sp + 0x54) = r132;
                f32(frame.sp + 0xB0) = (sqrt(r129 * r129 + r132 * r132) + 30.0f) * 1.5f;
                call(f_0013F1E8, 0x142748, frame.sp + 0x20, frame.sp + 0xB0, v137, 0);
                v144 = i32(self + 0x30);
                r149 = f32(v144 + 0x88) + f32(v144 + 0x104);
                f32(frame.sp + 0x30) = r149;
                f32(frame.sp + 0x34) = f32(v144 + 0x8C) + f32(v144 + 0x108);
                r155 = f32(v144 + 0x90) + f32(v144 + 0x10C);
                f32(frame.sp + 0x38) = r155;
                if (8.888889f < f32(v144 + 0x1B64)) {
                    if (call(f_00151878, 0x1427A0, i32(kArena), r149, r155) != 0) {
                        v104 = frame.sp + 0x20;
                        goto L1427E4;
                    }
                    v163 = i32(self + 0x30);
                    if (0.4f < abs(call_f(f_00144CA8, 0x1427BC, v163 + 0x64, car + 0x88, v163 + 0x88))) f32(frame.sp + 0xB0) = 8.888889f;
                }
            } else {
                v104 = frame.sp + 0x20;
                if (v96 != 0) goto L1427E4;
                f32(frame.sp + 0xB0) = 0.0f;
            }
            v104 = frame.sp + 0x20;
            goto L1427E4;
        }
        roll = call(f_0012F4F0, 0x142610, 4, i32(i32(kArena) + 0x800));
        u64(self + 0xC) = u64(roll * 8 + i32(kArena));
        i32(self + 4) = 2;
L142634:
        u64(frame.sp + 0x20) = u64(self + 0xC);
        call(f_00145610, 0x142654, frame.sp + 0x30, self);
        r201 = f32(self + 0xC) - f32(frame.sp + 0x30);
        r204 = f32(self + 0x10) - f32(frame.sp + 0x34);
        v205 = i32(self + 0x30);
        f32(frame.sp + 0x40) = r201;
        f32(frame.sp + 0x44) = r204;
        f32(frame.sp + 0xB0) = sqrt(r201 * r201 + r204 * r204) * 0.5f;
        call(f_0013F1E8, 0x1426A4, frame.sp + 0x20, frame.sp + 0xB0, v205, 0);
        v104 = frame.sp + 0x20;
L1427E4:
        r213 = f32(frame.sp + 0xB0);
        v214 = call(f_00179888, 0x1427EC);
        r217 = f32(frame.sp + 0x20);
        if (v214 == 0) {
            i32(frame.sp + 0x64) = 0;
            f32(frame.sp + 0x60) = r217;
            r225 = f32(v104 + 4);
            v226 = i32(self + 0x18);
            f32(frame.sp + 0x68) = r225;
            r230 = f32(frame.sp + 0x64);
            r231 = r217 - f32(v226 + 0x88);
            f32(frame.sp + 0x70) = r231;
            r233 = -f32(v226 + 0x8C);
            f32(frame.sp + 0x74) = r233;
            r235 = r225 - f32(v226 + 0x90);
            f32(frame.sp + 0x78) = r235;
            r241 = r231 * f32(v226 + 0x64) + r233 * f32(v226 + 0x68) + r235 * f32(v226 + 0x6C);
            r247 = r231 * f32(v226 + 0x7C) + r233 * f32(v226 + 0x80) + r235 * f32(v226 + 0x84);
            r248 = f32(v226 + 0x70);
            r250 = r241 * r241 + r247 * r247;
            r251 = f32(v226 + 0x74);
            r252 = f32(v226 + 0x78);
            f32(frame.sp + 0x70) = r241;
            f32(frame.sp + 0x74) = r231 * r248 + r233 * r251 + r235 * r252;
            f32(frame.sp + 0x78) = r247;
            f32(frame.sp + 0x80) = r241;
            f32(frame.sp + 0x84) = r247;
            if (0.001f < r250) {
                r250 = sqrt(r250);
                r259 = 1.0f / r250;
                f32(frame.sp + 0x84) = r247 * r259;
                f32(frame.sp + 0x80) = r241 * r259;
            }
            r263 = f32(v226 + 0x1B64);
            v264 = 1;
            if (!(r213 < r230)) v264 = 0;
            r265 = abs(r213);
            r266 = r230;
            r267 = r266;
            r268 = r267;
            r269 = r265;
            if (v264 == 0) {
                v273 = 1.0f < f32(frame.sp + 0x78);
            } else {
                v273 = f32(frame.sp + 0x78) < -1.0f;
            }
            if (!v273) {
                r300 = max(-1.0f, min(f32(frame.sp + 0x70), 1.0f));
                if (!(r263 < 13.333333f)) r268 = 0.7f;
                v282 = i32(v28);
            } else {
                i32(frame.sp + 0x90) = 0;
                f32(frame.sp + 0x94) = 1.0f;
                v282 = i32(v28);
                r287 = f32(v282 + 0x484);
                r289 = 1.0f * f32(frame.sp + 0x80) + -f32(frame.sp + 0x90) * f32(frame.sp + 0x84);
                if (v264 == 0) {
                    r300 = r289 / r287;
                } else {
                    r300 = max(-1.0f, min((r289 + f32(v282 + 0x114) * 0.9f) / r287, 1.0f));
                }
                r302 = r250;
                if (i32(v28 + 4) != 0) {
                    v308 = call(f_0013E7B8, 0x1429E4, r302, Num(r263 - r269), r263, Num(9.81f));
                    v282 = i32(v28);
                    if (v308 != 0) r265 = 4.4444447f;
                }
            }
            r329 = f32(v282 + 0x1B80);
            r338 = r329 + (max(-1.0f, min(r300, 1.0f)) - r329) * 0.5f;
            if (!(r265 == 0.0f)) {
                if (!(r265 < r263)) {
                    r266 = max(max(0.0f, min((r265 - r263) / 2.2222223f, 1.0f)), r230);
                } else {
                    r268 = max(max(0.0f, min((r263 - r265 - 2.2222223f) / 4.444444f, 1.0f)), r268);
                }
            } else {
                r268 = 1.0f;
            }
            if (0.01f < r268) r266 = 0.0f;
            if (v264 == 0) {
                call(f_0018AA78, 0x142B78, i32(v28), r338);
                call(f_0018AA70, 0x142B90, i32(v28), Num(max(0.0f, min(r266, 1.0f))));
                call(f_0018AA68, 0x142BA4, i32(v28), Num(max(0.0f, min(r268, 1.0f))));
                call(f_0018AA58, 0x142BB0, i32(v28), r267);
                call(f_0018AA30, 0x142BB8, i32(v28));
            } else {
                call(f_0018AA50, 0x142B2C, i32(v28), -1);
                call(f_0018AA70, 0x142B38, i32(v28), r266);
                call(f_0018AA68, 0x142B44, i32(v28), r268);
                call(f_0018AA78, 0x142B50, i32(v28), r338);
                call(f_0018AA60, 0x142B60, i32(v28), Num(1.0f));
            }
            v15 = call(f_0018AA28, 0x142BC4);
        } else {
            v15 = call(f_00144B60, 0x1427FC, v28);
        }
    }
    return ret(v15);
}
DECOMP_PORT(00142418, 0)

static void decomp_00142BF8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00144BB0, 0x142C18, self + 0x18);
    i32(self + 0x38) = 0;
    i32(i32(self + 0x3C)) = 0;
    i32(self + 0x28) = 1;
    i32(self + 0x14) = -1;
    i32(self + 4) = 0;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    return ret(-1);
}
DECOMP_PORT(00142BF8, 0)

static void decomp_00142C58(void) {
    int32_t v23 = result();
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    if (d >= 0x64) {
        int32_t v6 = i32(kRaceTick);
        if (0x64 < v6 - i32(self + 0x38)) {
            int32_t v11 = i32(self + 0x3C);
            int32_t v13 = i32(v11);
            i32(v11) = v13 + 1;
            if (0x1E < v13) {
                i32(self + 0x38) = v6;
                i32(v11) = 0;
                return tail(f_001455F8, self, 1);
            }
        }
        v23 = 0;
    }
    return ret(v23);
}
DECOMP_PORT(00142C58, 0)

static void decomp_00142CD0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x34) = 0;
    return;
}
DECOMP_PORT(00142CD0, 0)

static void decomp_00142CD8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    i32(self + 0x34) = 1;
    int32_t v6 = i32(self);
    return ret(call_at(i32(v6 + 0x38), 0x142CFC, self, 1, v6));
}
DECOMP_PORT(00142CD8, 0)

static void decomp_00142D08(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00142D08, 0)

static void decomp_00142D10(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(b + 0x1BE4) = 1;
    i32(self + 0x2C) = i32(b + 0x1DC);
    i32(self + 0x30) = b;
    i32(self + 0x34) = 0;
    i32(self + 0x18) = b;
    return ret(1);
}
DECOMP_PORT(00142D10, 0)

static void decomp_00142D30(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00197758, self, b);
}
DECOMP_PORT(00142D30, 0)

static void decomp_00142D38(void) {
    Frame frame(0x1D0);
    const int32_t self = arg(0);
    int32_t v21;
    int32_t v28;
    int32_t v32;
    int32_t v37;
    int32_t v38;
    int32_t v55;
    int32_t v61;
    Num r65;
    Num r68;
    int32_t v90;
    Num r94;
    Num r97;
    int32_t v136;
    Num r140;
    int32_t v141;
    Num r142;
    Num r149;
    int32_t v157;
    int32_t v158;
    int32_t v164;
    int32_t v172;
    Num r173;
    Num r175;
    int32_t v176;
    int32_t v177;
    Num r181;
    int32_t v182;
    Num r183;
    Num r188;
    Num r189;
    int32_t v201;
    int32_t v202;
    int32_t v207;
    int32_t v209;
    int32_t car;
    int32_t v225;
    int32_t slot;
    int32_t car2;
    int32_t v247;
    int32_t v256;
    Num r259;
    Num r263;
    Num r264;
    int32_t v265;
    Num r266;
    int32_t v267;
    int32_t v269;
    Num r274;
    Num r275;
    int32_t v283;
    int32_t v285;
    Num r288;
    int32_t v290;
    Num r293;
    int32_t v294;
    Num r297;
    Num r298;
    int32_t v303;
    int32_t car3;
    Num r312;
    int32_t v337;
    Num r346;
    int32_t v347;
    Num r350;
    Num r358;
    int32_t v359;
    Num r363;
    Num r364;
    Num r366;
    Num r368;
    Num r374;
    Num r380;
    Num r381;
    Num r383;
    Num r384;
    Num r385;
    Num r392;
    Num r396;
    int32_t v397;
    Num r398;
    Num r399;
    Num r400;
    Num r401;
    Num r402;
    int32_t v406;
    int32_t v415;
    Num r420;
    Num r422;
    Num r433;
    Num r435;
    int32_t v441;
    Num r462;
    Num r471;
    v21 = i32(self + 0x44);
    if (v21 != 0) {
        call(f_00144BC0, 0x142D98, self + 0x30);
        v28 = call(f_00145678, 0x142DA0, self);
        v32 = i32(self + 0x28);
        f32(frame.sp) = f32(v28 + 0x24);
        f32(frame.sp + 4) = f32(v28 + 0x2C);
        if (call(f_001DA528, 0x142DB8, v32) == 0) {
            call(f_00145688, 0x1431A8, self);
            v37 = i32(self + 4);
        } else {
            v37 = i32(self + 4);
            v38 = v37 - 1;
            if ((uint32_t)v38 >= (uint32_t)7) {
                call(f_00331DF0, 0x1430C8, 0x3F3CC0 /* "ai kod: don't know how to think about state %d" */, v37, v37);
            } else {
                if (v38 != 1) {
                    if (v38 == 2) {
                        v90 = i32(self + 0x20) * 8 + i32(kArena);
                        r94 = f32(frame.sp + 4) - f32(v90 + 4);
                        r97 = f32(frame.sp) - f32(v90);
                        f32(frame.sp + 0x14) = r94;
                        f32(frame.sp + 0x10) = r97;
                        if (!(r97 * r97 + r94 * r94 < 25.0f)) {
                            if (i32(self + 0x24) >= i32(kRaceTick) - i32(self + 0x18)) {
                                v55 = v37 - 3;
                                if (!(f32(i32(self + 0x2C) + 0x1B5C) < 0.0f)) goto L1430D0;
                            }
                            call(f_00145648, 0x143000, self, 1);
                            v37 = i32(self + 4);
                            goto L1430CC;
                        }
                        if (call(f_0012F4F0, 0x142F90, 4, 0x64) >= 0x14) {
                            call(f_00145648, 0x142FB4, self, 2);
                            v37 = i32(self + 4);
                            goto L1430CC;
                        }
                        call(f_00145648, 0x142FA4, self, 4);
                        v37 = i32(self + 4);
                        goto L1430CC;
                    }
                    if (v38 == 3) goto L1430CC;
                    if (v38 == 4) {
                        if (i32(kRaceTick) - i32(self + 0x14) >= 2 && call(f_001DA528, 0x1430A8, i32(self + 0x1C), kKeep, v37) != 0) {
                            v37 = i32(self + 4);
                            goto L1430CC;
                        }
                    } else if (v38 == 5) {
                        v61 = i32(self + 0x20) * 8 + i32(kArena);
                        r65 = f32(frame.sp + 4) - f32(v61 + 4);
                        r68 = f32(frame.sp) - f32(v61);
                        f32(frame.sp + 0x14) = r65;
                        f32(frame.sp + 0x10) = r68;
                        if (!(r68 * r68 + r65 * r65 < 64.0f)) goto L1430CC;
                    } else {
                        if (v38 != 6) {
                            call(f_00145718, 0x142DF4, self);
                            v37 = i32(self + 4);
                            goto L1430CC;
                        }
                        v55 = v37 - 3;
                        if (i32(self + 0x10) >= i32(kRaceTick)) goto L1430D0;
                    }
                    call(f_00145688, 0x14305C, self);
                    v37 = i32(self + 4);
                    goto L1430CC;
                }
                v136 = i32(self + 0x20) * 8 + i32(kArena);
                r140 = f32(frame.sp + 4) - f32(v136 + 4);
                v141 = i32(self + 0x2C);
                r142 = f32(frame.sp) - f32(v136);
                f32(frame.sp + 0x14) = r140;
                f32(frame.sp + 0x10) = r142;
                r149 = max(4.4444447f, f32(v141 + 0x1B64));
                if (!(r142 * r142 + r140 * r140 < r149 * r149)) goto L1430CC;
                call(f_00145648, 0x142E6C, self, 3);
                v157 = i32(kArena);
                v158 = i32(self + 0x20);
                i32(frame.sp + 0x30) = modulo(v158 + 2, i32(v157 + 0x800));
                v164 = i32(v157 + 0x800);
                i32(frame.sp + 0x34) = modulo(v158 + v164 - 2, v164);
                u64(frame.sp + 0x20) = u64(frame.sp + 0x30);
                u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
                v172 = i32(frame.sp + 0x10);
                r173 = f32(frame.sp);
                r175 = f32(frame.sp + 4);
                v176 = v172 * 8 + v157;
                v177 = i32(frame.sp + 0x14);
                r181 = r175 - f32(v176 + 4);
                v182 = v177 * 8 + v157;
                r183 = r173 - f32(v176);
                f32(frame.sp + 0x44) = r181;
                f32(frame.sp + 0x40) = r183;
                r188 = r175 - f32(v182 + 4);
                r189 = r173 - f32(v182);
                f32(frame.sp + 0x34) = r188;
                f32(frame.sp + 0x30) = r189;
                if (!(r183 * r183 + r181 * r181 < r189 * r189 + r188 * r188)) {
                    i32(self + 0x20) = v172;
                } else {
                    i32(self + 0x20) = v177;
                }
            }
            v37 = i32(self + 4);
L1430CC:
            v55 = v37 - 3;
L1430D0:
            if ((uint32_t)v55 < (uint32_t)2) {
                v201 = 0;
                v202 = call(f_00213260, 0x1430E4);
                if (v202 <= 0) {
                    v207 = frame.sp + 0xE0;
                    v209 = frame.sp + 0x50;
                    v225 = 0;
                } else {
                    v207 = frame.sp + 0xE0;
                    v209 = frame.sp + 0x50;
                    for (;;) {
                        if (i32(v201 * 4 + 0xA8000) != 5) {
                            ++v201;
                        } else {
                            car = call(f_00179A08, 0x143128, v201);
                            call(f_00145780, 0x143134, self, car);
                            ++v201;
                        }
                        if (v201 >= v202) {
                            v225 = 0;
                            break;
                        }
                    }
                }
                for (;;) {
                    if (v225 >= 4) {
                        v37 = i32(self + 4);
                        goto L1431BC;
                    }
                    slot = call(f_00179920, 0x143190, v225);
                    if (slot == -1) {
                        v37 = i32(self + 4);
                        goto L1431BC;
                    }
                    ++v225;
                    car2 = call(f_00179A08, 0x143170, slot);
                    call(f_00145780, 0x14317C, self, car2);
                }
            }
        }
        v207 = frame.sp + 0xE0;
        v209 = frame.sp + 0x50;
L1431BC:
        u64(frame.sp + 0x50) = u64(0x3CD208);
        v247 = v37 - 1;
        i32(frame.sp + 0xE0) = 0;
        if ((uint32_t)v247 >= (uint32_t)7) {
            call(f_00331DF0, 0x1433BC, 0x3F3CA0 /* "ai kod: unhandled mode %d" */, v37, v37);
        } else {
            if (v247 == 1) {
                u64(frame.sp + 0x50) = u64(i32(self + 0x20) * 8 + i32(kArena));
                f32(frame.sp + 0xE0) = 13.333333f;
            } else {
                if (v247 == 2) {
                    u64(frame.sp + 0x50) = u64(i32(self + 0x20) * 8 + i32(kArena));
                    f32(frame.sp + 0xE0) = 6.6666665f;
                } else {
                    if (v247 == 4) {
                        car3 = call(f_00179A08, 0x143204, i32(self + 0x1C));
                        f32(frame.sp + 0x50) = f32(car3 + 0x88);
                        r312 = f32(car3 + 0x90);
                        f32(frame.sp + 0xE0) = 44.444447f;
                        f32(frame.sp + 0x54) = r312;
                    } else {
                        if (v247 == 5) {
                            v285 = call(f_00145678, 0x1432A8, self);
                            r288 = f32(v285 + 0x24);
                            v290 = i32(self + 0x20);
                            f32(frame.sp + 0x60) = r288;
                            r293 = f32(v285 + 0x2C);
                            v294 = v290 * 8 + i32(kArena);
                            f32(frame.sp + 0x64) = r293;
                            r297 = f32(v294) - r288;
                            r298 = f32(v294 + 4) - r293;
                            f32(frame.sp + 0x70) = r297;
                            f32(frame.sp + 0x74) = r298;
                            f32(frame.sp + 0xE0) = sqrt(r297 * r297 + r298 * r298);
                            u64(frame.sp + 0x50) = u64(v294);
                            v303 = i32(0x3CD57C);
                            goto L1433C0;
                        }
                        if (v247 == 6) {
                            v256 = call(f_00145678, 0x143314, self);
                            r259 = f32(v256 + 0x24);
                            f32(frame.sp + 0x60) = r259;
                            r263 = f32(frame.sp + 0x50) - r259;
                            r264 = f32(v256 + 0x2C);
                            v265 = i32(self + 0x20);
                            r266 = f32(frame.sp + 0x54) - r264;
                            v267 = i32(kArena);
                            f32(frame.sp + 0x80) = r263;
                            f32(frame.sp + 0x64) = r264;
                            v269 = v265 * 8 + v267;
                            f32(frame.sp + 0x84) = r266;
                            r274 = f32(v269) - r259;
                            r275 = f32(v269 + 4) - r264;
                            f32(frame.sp + 0x80) = r274;
                            f32(frame.sp + 0x84) = r275;
                            if (r263 * r263 + r266 * r266 < r274 * r274 + r275 * r275) u64(frame.sp + 0x50) = u64(v269);
                            v283 = i32(kRaceTick);
                            f32(frame.sp + 0xE0) = 20.0f;
                            i32(self + 0x14) = v283;
                        } else {
                            i32(frame.sp + 0xE0) = 0;
                        }
                    }
                }
            }
        }
        v303 = i32(0x3CD57C);
L1433C0:
        v337 = 0;
        if (v303 != 0) v337 = i32(v303 + 4);
        call(f_0013F1E8, 0x1433DC, frame.sp + 0x50, v207, i32(self + 0x2C), v337);
        if (i32(self + 4) == 1) i32(frame.sp + 0xE0) = 0;
        r346 = f32(frame.sp + 0xE0);
        v347 = call(f_00179888, 0x1433F4);
        r350 = f32(frame.sp + 0x50);
        if (v347 == 0) {
            i32(frame.sp + 0x94) = 0;
            f32(frame.sp + 0x90) = r350;
            r358 = f32(v209 + 4);
            v359 = i32(self + 0x30);
            f32(frame.sp + 0x98) = r358;
            r363 = f32(frame.sp + 0x94);
            r364 = r350 - f32(v359 + 0x88);
            f32(frame.sp + 0xA0) = r364;
            r366 = -f32(v359 + 0x8C);
            f32(frame.sp + 0xA4) = r366;
            r368 = r358 - f32(v359 + 0x90);
            f32(frame.sp + 0xA8) = r368;
            r374 = r364 * f32(v359 + 0x64) + r366 * f32(v359 + 0x68) + r368 * f32(v359 + 0x6C);
            r380 = r364 * f32(v359 + 0x7C) + r366 * f32(v359 + 0x80) + r368 * f32(v359 + 0x84);
            r381 = f32(v359 + 0x70);
            r383 = r374 * r374 + r380 * r380;
            r384 = f32(v359 + 0x74);
            r385 = f32(v359 + 0x78);
            f32(frame.sp + 0xA0) = r374;
            f32(frame.sp + 0xA4) = r364 * r381 + r366 * r384 + r368 * r385;
            f32(frame.sp + 0xA8) = r380;
            f32(frame.sp + 0xB0) = r374;
            f32(frame.sp + 0xB4) = r380;
            if (0.001f < r383) {
                r383 = sqrt(r383);
                r392 = 1.0f / r383;
                f32(frame.sp + 0xB4) = r380 * r392;
                f32(frame.sp + 0xB0) = r374 * r392;
            }
            r396 = f32(v359 + 0x1B64);
            v397 = 1;
            if (!(r346 < r363)) v397 = 0;
            r398 = abs(r346);
            r399 = r363;
            r400 = r399;
            r401 = r400;
            r402 = r398;
            if (v397 == 0) {
                v406 = 1.0f < f32(frame.sp + 0xA8);
            } else {
                v406 = f32(frame.sp + 0xA8) < -1.0f;
            }
            if (!v406) {
                r433 = max(-1.0f, min(f32(frame.sp + 0xA0), 1.0f));
                if (!(r396 < 13.333333f)) r401 = 0.7f;
                v415 = i32(self + 0x30);
            } else {
                i32(frame.sp + 0xC0) = 0;
                f32(frame.sp + 0xC4) = 1.0f;
                v415 = i32(self + 0x30);
                r420 = f32(v415 + 0x484);
                r422 = 1.0f * f32(frame.sp + 0xB0) + -f32(frame.sp + 0xC0) * f32(frame.sp + 0xB4);
                if (v397 == 0) {
                    r433 = r422 / r420;
                } else {
                    r433 = max(-1.0f, min((r422 + f32(v415 + 0x114) * 0.9f) / r420, 1.0f));
                }
                r435 = r383;
                if (i32(self + 0x34) != 0) {
                    v441 = call(f_0013E7B8, 0x1435EC, r435, Num(r396 - r402), r396, Num(9.81f));
                    v415 = i32(self + 0x30);
                    if (v441 != 0) r398 = 4.4444447f;
                }
            }
            r462 = f32(v415 + 0x1B80);
            r471 = r462 + (max(-1.0f, min(r433, 1.0f)) - r462) * 0.5f;
            if (!(r398 == 0.0f)) {
                if (!(r398 < r396)) {
                    r399 = max(max(0.0f, min((r398 - r396) / 2.2222223f, 1.0f)), r363);
                } else {
                    r401 = max(max(0.0f, min((r396 - r398 - 2.2222223f) / 4.444444f, 1.0f)), r401);
                }
            } else {
                r401 = 1.0f;
            }
            if (0.01f < r401) r399 = 0.0f;
            if (v397 == 0) {
                call(f_0018AA78, 0x143780, i32(self + 0x30), r471);
                call(f_0018AA70, 0x143798, i32(self + 0x30), Num(max(0.0f, min(r399, 1.0f))));
                call(f_0018AA68, 0x1437AC, i32(self + 0x30), Num(max(0.0f, min(r401, 1.0f))));
                call(f_0018AA58, 0x1437B8, i32(self + 0x30), r400);
                call(f_0018AA30, 0x1437C0, i32(self + 0x30));
            } else {
                call(f_0018AA50, 0x143734, i32(self + 0x30), -1);
                call(f_0018AA70, 0x143740, i32(self + 0x30), r399);
                call(f_0018AA68, 0x14374C, i32(self + 0x30), r401);
                call(f_0018AA78, 0x143758, i32(self + 0x30), r471);
                call(f_0018AA60, 0x143768, i32(self + 0x30), Num(1.0f));
            }
            v21 = call(f_0018AA28, 0x1437CC);
        } else {
            v21 = call(f_00144B60, 0x143404, self + 0x30);
        }
    }
    return ret(v21);
}
DECOMP_PORT(00142D38, 0)

static void decomp_00143818(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00144BB0, 0x143838, self + 0x30);
    i32(self + 8) = 0;
    i32(self + 0x40) = 1;
    i32(i32(self + 0xC)) = 0;
    int32_t v16 = call(f_00145648, 0x143858, self, 1);
    i32(self + 0x14) = 0;
    return ret(v16);
}
DECOMP_PORT(00143818, 0)

static void decomp_00143870(void) {
    int32_t v23 = result();
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    if (d >= 0x64) {
        int32_t v6 = i32(kRaceTick);
        if (0x64 < v6 - i32(self + 8)) {
            int32_t v11 = i32(self + 0xC);
            int32_t v13 = i32(v11);
            i32(v11) = v13 + 1;
            if (0x1E < v13) {
                i32(self + 8) = v6;
                i32(v11) = 0;
                return tail(f_00145690, self, 0x7D0);
            }
        }
        v23 = 0;
    }
    return ret(v23);
}
DECOMP_PORT(00143870, 0)

static void decomp_001438E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001438E8, 0)

static void decomp_001438F0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x44) = 0;
    return;
}
DECOMP_PORT(001438F0, 0)

static void decomp_001438F8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    i32(self + 0x44) = 1;
    int32_t v6 = i32(self);
    return ret(call_at(i32(v6 + 0x38), 0x14391C, self, 1, v6));
}
DECOMP_PORT(001438F8, 0)

static void decomp_00143928(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00143928, 0)

static void decomp_00143930(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(b + 0x1BE4) = 1;
    i32(self + 0x28) = i32(b + 0x1DC);
    i32(self + 0x2C) = b;
    i32(self + 0x44) = 0;
    i32(self + 0x30) = b;
    return ret(1);
}
DECOMP_PORT(00143930, 0)

static void decomp_00143950(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00197758, self, b);
}
DECOMP_PORT(00143950, 0)

static void decomp_00143958(void) {
    int32_t v5 = result();
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x3C);
    int32_t i = 0;
    if (v1 > 0) {
        for (;;) {
            v5 = self + i * 4 + 0x94;
            ++i;
            i32(v5) = 0;
            if (i >= v1) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(00143958, 0)

static void decomp_00143990(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v21;
    int32_t v29;
    int32_t car = call(f_00179A08, 0x1439B0, c);
    int32_t v15 = i32(self + 0x28);
    int32_t v18 = 1;
    if (v15 != 2) {
        if (v15 != 0) {
            v21 = i32(0x3CD398);
        } else {
            v21 = i32(0x3CD210);
        }
        v18 = call(f_00151930, 0x1439E4, car, v21);
        if (v18 == 0) {
            if (i32(self + 0x28) != 0) {
                v29 = 0x3CD3A4;
            } else {
                v29 = 0x3CD21C;
            }
            return tail(frame, f_0011C490, v29, b);
        }
    }
    return ret(v18);
}
DECOMP_PORT(00143990, 0)

static void decomp_00143A30(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r66;
    int32_t car;
    int32_t v18;
    int32_t v24;
    int32_t v92;
    Num r38;
    Num r43;
    Num r55;
    car = call(f_00179A08, 0x143A5C, c);
    v18 = i32(self + 0x28);
    if (v18 != 2) {
        if (v18 != 0) {
            v24 = i32(0x3CD398);
        } else {
            v24 = i32(0x3CD210);
        }
        if (call(f_00151930, 0x143A90, car, v24) == 0) goto L143B54;
    }
    if (i32(self + 0x28) != 2) {
        r38 = call_f(f_0011E860, 0x143AB0, 0x16);
        r43 = call_f(f_0011DC10, 0x143ABC, b);
        if (call(f_0013D460, 0x143AC4) < 2) {
            r55 = call_f(f_0011DC90, 0x143AF0, b) - 70.0f;
        } else {
            r55 = call_f(f_0011DBF0, 0x143AD8, b) + 30.0f;
        }
        r66 = call_f(f_0011E8C0, 0x143B0C, 0x3F3C78 /* "Stay in the Box!" */, r38);
        call(f_0011CA78, 0x143B2C, 1, 0xC, r43, r55, r66, Num(22.0f));
        call(f_0011B8C8, 0x143B4C, -1, 0xC, 0x3F3C78 /* "Stay in the Box!" */, r38, r43, r55);
        v92 = 1;
        return ret(v92);
    }
L143B54:
    v92 = 0;
    if (i32(kRaceTick) - i32(self + 0x90) < 0xB3) {
        call(f_0011B2E8, 0x143B80, b, Num(-1.0f));
        v92 = 1;
    }
    return ret(v92);
}
DECOMP_PORT(00143A30, 0)

static void decomp_00143BA8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v16 = 2;
    if (call_at(i32(i32(self) + 0x28), 0x143BD4, self) == 0) {
        if (i32(self + 0x28) != v16) {
            int32_t i = 0;
            i32(self + 0x34) = 0;
            i32(self + 0x38) = 0;
            if (i32(self + 0x3C) > 0) {
                int32_t v30 = self + 0x94;
                for (;;) {
                    int32_t v39 = i;
                    if (call_at(i32(i32(self) + 0x24), 0x143C44, self, i) != 0) {
                        i32(self + 0x38) = i32(self + 0x38) + 1;
                        int32_t car = call(f_00179A08, 0x143C5C, v39);
                        if (call(f_001458A8, 0x143C68, self, car) == 0) {
                            i32(self + 0x34) = i32(self + 0x34) + 1;
                        } else if (i32(v30) != 0) {
                            i32(v30) = 1;
                        } else {
                            call(f_00257BB8, 0x143C90, 0xE, i, 0, Num(0.0f));
                            i32(v30) = 1;
                        }
                    }
                    ++i;
                    v30 += 4;
                    if (i >= i32(self + 0x3C)) break;
                }
            }
            v16 = i32(self + 0x34);
            if (v16 <= 0) {
                if (i32(self + 0x28) != 0) return tail(frame, f_00145840, self, 0);
                return tail(frame, f_00145840, self, 1);
            }
        } else {
            if (call(f_001DA5D8, 0x143BF8) != 0) call(f_00145840, 0x143C08, self, 0);
            v16 = -1;
            i32(self + 0x38) = -1;
            i32(self + 0x34) = -1;
        }
    } else {
        i32(self + 0x28) = v16;
    }
    return ret(v16);
}
DECOMP_PORT(00143BA8, kDiffNoResult)

static void decomp_00143D28(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v4 = i32(self + 0x2C);
    if (v4 == 0) {
        v11 = 0;
    } else {
        v11 = call(f_00151930, 0x143D44, b, v4) == 0;
    }
    return ret(v11);
}
DECOMP_PORT(00143D28, 0)

static void decomp_00143D60(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = 0;
    if (i32(self + 0x28) != 2) {
        if (i32(self + i32(b + 0x1DC) * 4 + 0x94) == 0) {
            v7 = 0;
        } else {
            v7 = call(f_001458A8, 0x143D98, self, b) ^ 1;
        }
    }
    return ret(v7);
}
DECOMP_PORT(00143D60, 0)

static void decomp_00143DA8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    if (i32(self + 0x28) != 2) {
        if (i32(self + 0x34) != 1) {
            v14 = 0;
            return ret(v14);
        }
        v14 = 1;
        if (call(f_001458A8, 0x143DD4, self, b) == 0) return ret(v14);
    }
    v14 = 0;
    return ret(v14);
}
DECOMP_PORT(00143DA8, 0)

static void decomp_00143DF0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x34);
    int32_t v5 = v4 < 2;
    if (v5 == 0) v5 = call(f_0011DEE0, 0x143E24, 0x3F3C68 /* "WAITING FOR" */, v4, 0, 3, Num(1.0f));
    return ret(v5);
}
DECOMP_PORT(00143DF0, kDiffNoResult)

static void decomp_00143E30(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16 = call(f_00211378, 0x143E5C) < 3;
    int32_t v17 = -1;
    if (v16 != 0) {
        int32_t v18 = i32(self + 0x2498);
        int32_t v19 = -1;
        int32_t v20 = 0;
        if (v18 > 0) {
            for (;;) {
                int32_t v26 = v20 * 0x48;
                if (i32(self + v26 + 0x2C) != 1) {
                    ++v20;
                } else {
                    v17 = i32(self + v26 + 0x24);
                    v19 = v20;
                    call(f_00213238, 0x143EAC, v20);
                    v18 = i32(self + 0x2498);
                    ++v20;
                }
                if (v20 >= v18 || v17 != -1) break;
            }
        }
        if (v17 > 0 && v19 != call(f_002112E8, 0x143ED8, b)) {
            v16 = call(f_0011DF78, 0x143EFC, 0x3F3B78 /* "LEADER" */, v17, 1, 3, Num(1.0f));
        } else {
            v16 = call(f_0011DF78, 0x143F24, 0x3F3A00, 0, 0, 1, Num(1.0f));
        }
    }
    return ret(v16);
}
DECOMP_PORT(00143E30, 0)

static void decomp_00143F48(void) {
    Frame frame(0x230);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_002112E8, 0x143F64, b);
    i8(frame.sp + 0x100) = u8(0x3F3B10);
    call(f_003A5FD0, 0x143F84, frame.sp + 0x101, 0, 0xFF);
    int32_t v26 = i32(self + v9 * 0x48 + 0x3C);
    if ((uint32_t)v26 < (uint32_t)5) {
        if (v26 == 0) {
            if (i32(self + 0x24AC) != i32(self + 0x2498) - 1) {
                i8(frame.sp) = 0;
            } else {
                uint64_t v59 = u64(0x3F3B30 /* "+1 Point!" */);
                int32_t v60 = u16(0x3F3B2C);
                int32_t v61 = u16(0x3F3B38);
                uint64_t v62 = u64(0x3F3B20 /* "the last car!" */);
                int32_t v63 = i32(0x3F3B28 /* " car!" */);
                u64(frame.sp) = u64(0x3F3B18 /* "You are the last car!" */);
                u64(frame.sp + 8) = v62;
                i32(frame.sp + 0x10) = v63;
                i16(frame.sp + 0x14) = v60;
                u64(frame.sp + 0x100) = v59;
                i16(frame.sp + 0x108) = v61;
            }
        } else if (v26 == 1) {
            int32_t v48 = u8(0x3F3A92);
            uint64_t v49 = u64(0x3F3A88 /* "e ran out!" */);
            int32_t v50 = u16(0x3F3A90);
            u64(frame.sp) = u64(0x3F3A80 /* "Your time ran out!" */);
            u64(frame.sp + 8) = v49;
            i16(frame.sp + 0x10) = v50;
            i8(frame.sp + 0x12) = v48;
        } else if (v26 == 3) {
            int32_t v44 = i32(0x3F3AB8 /* "ut!" */);
            u64(frame.sp) = u64(0x3F3AB0 /* "You're out!" */);
            i32(frame.sp + 8) = v44;
        } else {
            int32_t v38 = u8(0x3F3AAC);
            uint64_t v39 = u64(0x3F3AA0 /* " is wrecked!" */);
            int32_t v40 = i32(0x3F3AA8 /* "ked!" */);
            u64(frame.sp) = u64(0x3F3A98 /* "Your car is wrecked!" */);
            u64(frame.sp + 8) = v39;
            i32(frame.sp + 0x10) = v40;
            i8(frame.sp + 0x14) = v38;
        }
    }
    call(f_0011C7B0, 0x14408C, frame.sp, 0xD);
    int32_t v69 = i8(frame.sp + 0x100);
    if (v69 != 0) v69 = call(f_0011C7B0, 0x1440A0, frame.sp + 0x100, 0xE);
    return ret(v69);
}
DECOMP_PORT(00143F48, kDiffNoResult)

static void decomp_001440B8(void) {
    Frame frame(0x2B0);
    const int32_t self = arg(0);
    int32_t v7;
    int32_t v9;
    int32_t v16;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v27;
    int32_t v30;
    int32_t v31;
    int32_t v35;
    int32_t v37;
    int32_t v40;
    int32_t v43;
    int32_t v45;
    int32_t i;
    int32_t v49;
    int32_t roll;
    int32_t v56;
    int32_t v57;
    int32_t roll2;
    int32_t v73;
    int32_t v77;
    int32_t v78;
    int32_t roll3;
    int32_t v85;
    int32_t v91;
    int32_t j;
    int32_t v100;
    int32_t v108;
    v7 = 0;
    v9 = 0;
    v16 = i32(self + 0x2498);
    i32(frame.sp + 0x200) = v16 - 1 - i32(self + 0x24AC);
    if (v16 > 0) {
        v21 = self + 8;
        v22 = v16 & 3;
        v23 = frame.sp;
        if (v16 > 0) {
            if (v22 == 0) {
                v31 = i32(v21 + 0x2C);
                goto L1441AC;
            }
            if (v22 < 2) {
                v30 = i32(v21 + 0x2C);
                goto L14417C;
            }
            v27 = i32(v21 + 0x2C);
            if (v22 >= 3) {
                v21 = self + 0x50;
                if (v27 != 1) {
                    i32(frame.sp) = 0;
                    v23 = frame.sp + 4;
                    v9 = 1;
                }
                v7 = 1;
                v27 = i32(v21 + 0x2C);
            }
            v21 += 0x48;
            if (v27 != 1) {
                i32(v23) = v7;
                ++v9;
                v23 += 4;
            }
            ++v7;
        }
        v30 = i32(v21 + 0x2C);
L14417C:
        if (v30 == 1) {
            ++v7;
        } else {
            i32(v23) = v7;
            ++v9;
            v23 += 4;
            ++v7;
        }
        v21 += 0x48;
        if (v7 >= v16) goto L144228;
L1441A8:
        for (;;) {
            v31 = i32(v21 + 0x2C);
            break;
        }
L1441AC:
        if (v31 == 1) {
            v35 = i32(v21 + 0x74);
        } else {
            i32(v23) = v7;
            ++v9;
            v23 += 4;
            v35 = i32(v21 + 0x74);
        }
        v37 = v7 + 1;
        if (v35 != 1) {
            i32(v23) = v37;
            ++v9;
            v23 += 4;
        }
        v40 = v7 + 2;
        if (i32(v21 + 0xBC) != 1) {
            i32(v23) = v40;
            ++v9;
            v23 += 4;
        }
        v43 = v7 + 3;
        if (i32(v21 + 0x104) != 1) {
            i32(v23) = v43;
            ++v9;
            v23 += 4;
        }
        v7 += 4;
        v21 += 0x120;
        if (v7 < v16) goto L1441A8;
    }
L144228:
    v45 = i32(frame.sp + 0x200);
    i = 0;
    if (v45 > 0) {
        i32(frame.sp + 0x204) = self + 0x28;
        v49 = v9;
        for (;;) {
            roll = call(f_0012F4F0, 0x144250, 4, v49);
            v56 = frame.sp + roll * 4;
            v57 = i32(v56);
            --v9;
            call(f_003A5ECC, 0x144274, v56, v56 + 4, (v9 - roll) * 4);
            roll2 = call(f_0012F4F0, 0x144280, 4, v9);
            v73 = i32(frame.sp + roll2 * 4);
            v77 = v73 * 0x48;
            v78 = self + v77 + 0x24;
            i32(v78) = i32(v78) + 1;
            roll3 = call(f_0012F4F0, 0x1442B0, 4, 3);
            v85 = i32(frame.sp + 0x204);
            if (roll3 == 0) {
                i32(v78) = i32(v78) + 1;
                v85 = i32(frame.sp + 0x204);
            }
            v91 = v85 + v77;
            ++i;
            i32(v91) = i32(v91) + roll;
            call(f_00201368, 0x1442EC, v57, v73, 2);
            v45 = i < i32(frame.sp + 0x200);
            v49 = v9;
            if (v45 == 0) break;
        }
    }
    j = 0;
    if (v9 > 0) {
        for (;;) {
            v100 = j * 4;
            ++j;
            v108 = i32(frame.sp + v100) * 0x48 + self + 0x24;
            v45 = i32(v108) + 1;
            i32(v108) = v45;
            if (j >= v9) break;
        }
    }
    return ret(v45);
}
DECOMP_PORT_INSIDE(001440B8, kDiffNoResult)

static void decomp_00144368(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t i = 0;
    int32_t v6 = i32(self + 0x2498);
    int32_t v7 = 0;
    if (v6 <= 0) {
        v18 = v7;
    } else {
        for (;;) {
            int32_t v13 = i * 0x48;
            ++i;
            v7 = i32(v13 + self + 0x34) != 1 ? v7 + 1 : v7;
            if (i >= v6) {
                v18 = v7;
                break;
            }
        }
    }
    return ret(call(f_0011DEE0, 0x1443D8, 0x3F3A70 /* "CARS" */, v18, 0, 3, Num(1.0f)));
}
DECOMP_PORT(00144368, kDiffNoResult)

static void decomp_001443E8(void) {
    const int32_t self = arg(0);
    if (i32(self + 0x24AC) >= i32(self + 0x2498) - 1 || i32(self + 0x24A4) == 0) i32(self + 0x249C) = 1;
    return ret(1);
}
DECOMP_PORT_INSIDE(001443E8, kDiffNoResult)

static void decomp_00144418(void) {
    Frame frame(0x220);
    int32_t v10 = result();
    const int32_t self = arg(0);
    int32_t v68;
    int32_t v6;
    int32_t i;
    int32_t v8;
    int32_t v14;
    int32_t v18;
    int32_t v19;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v27;
    int32_t v31;
    int32_t v33;
    int32_t v41;
    int32_t v43;
    int32_t v44;
    int32_t j;
    int32_t v50;
    int32_t v52;
    int32_t v53;
    int32_t k;
    v6 = i32(self + 0x2498);
    i = 0;
    if (v6 <= 0) {
        v8 = i32(self + 0x24A0);
        v18 = v6;
    } else {
        v8 = i32(self + 0x24A0);
        v10 = 0x48;
        for (;;) {
            v14 = i * v10;
            ++i;
            i32(v14 + self + 0x2C) = -1;
            v6 = i32(self + 0x2498);
            v10 = 0x48;
            if (i >= v6) {
                v18 = v6;
                break;
            }
        }
    }
    v19 = 0;
    if (v6 > 0) {
        for (;;) {
            v24 = -1;
            v25 = -1;
            v26 = 0;
            v27 = 0;
            if (v18 > 0) {
                v31 = v26 * 0x48;
                for (;;) {
                    v33 = i32(self + v31 + 0x24);
                    if (v33 < v24) {
                        ++v26;
                    } else {
                        if (i32(self + v31 + 0x2C) != -1) {
                            ++v26;
                        } else {
                            if (v24 < v33) {
                                v43 = self + v31 + 0x28;
                            } else {
                                v41 = i32(self + v31 + 0x28);
                                if (v25 >= v41) {
                                    if (v33 != v24) {
                                        ++v26;
                                        goto L14453C;
                                    }
                                    if (v41 != v25) {
                                        ++v26;
                                        goto L14453C;
                                    }
                                    v44 = v27 * 4;
                                    ++v27;
                                    i32(frame.sp + v44) = v26;
                                    goto L144538;
                                }
                                v43 = self + v31 + 0x28;
                            }
                            v24 = v33;
                            v25 = i32(v43);
                            v27 = 1;
                            i32(frame.sp) = v26;
L144538:
                            ++v26;
                        }
                    }
L14453C:
                    v31 = v26 * 0x48;
                    if (v26 >= v6) {
                        j = 0;
                        if (v27 <= 0) break;
                        v50 = v19 + v27;
                        v52 = v19 + 1;
                        for (;;) {
                            v53 = j * 4;
                            ++j;
                            i32(i32(frame.sp + v53) * 0x48 + self + 0x2C) = v52;
                            if (j >= v27) {
                                v6 = i32(self + 0x2498);
                                goto L144590;
                            }
                        }
                    }
                }
            }
            v50 = v19 + v27;
L144590:
            v19 = v50;
            v10 = v19 < v6;
            v18 = v6;
            if (v10 == 0) break;
        }
    }
    if (v8 == 0) {
        k = 0;
        if (v6 > 0) {
            for (;;) {
                v68 = k * 0x48;
                ++k;
                i32(self + v68 + 0x30) = i32(self + v68 + 0x2C);
                v10 = k < i32(self + 0x2498);
                if (v10 == 0) break;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(00144418, 0)

static void decomp_001445F8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    return ret(call(f_0011DF78, 0x144630, 0x3F3AD8 /* "SCORE" */, i32(self + c * 0x48 + 0x24), 0, 3, Num(1.0f)));
}
DECOMP_PORT(001445F8, kDiffNoResult)

static void decomp_00144640(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v11 = i32(self + 0x2498);
    int32_t i = 0;
    if (v11 > 0) {
        for (;;) {
            int32_t car = call(f_00179A08, 0x144688, i);
            call(f_0034CB98, 0x144694, i32(car + 0x3D0), frame.sp);
            Num r26 = f32(frame.sp + 0x14);
            Num r28 = f32(frame.sp);
            int32_t v31 = i * 0x48;
            Num r32 = f32(frame.sp + 4);
            ++i;
            Num r36 = r26 - f32(frame.sp + 0x10);
            int32_t v41 = i < i32(self + 0x2498);
            Num r42 = r36 / (r28 - r32);
            v11 = self + v31 + 0x4C;
            Num r43 = r36 / (r32 - r28);
            f32(self + v31 + 0x40) = r42;
            f32(self + v31 + 0x48) = r26 - r42 * r28;
            f32(self + v31 + 0x44) = r43;
            f32(v11) = r26 - r43 * r32;
            if (v41 == 0) break;
        }
    }
    return ret(v11);
}
DECOMP_PORT(00144640, kDiffNoResult)

static void decomp_00144728(void) {
    return ret(1);
}
DECOMP_PORT(00144728, 0)

static void decomp_00144730(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v27;
    int32_t v7 = 0;
    if (call(f_00144728, 0x144754) != 0) {
        int32_t v20 = i32(kRaceTick);
        int32_t v23 = i32(b * 0x48 + self + 0x10);
        if (i32(self + 0x2498) - i32(self + 0x24AC) >= 3) {
            v27 = to_int(call_f(f_0013F958, 0x144798) * 59.94f);
        } else {
            v27 = 0xE0C;
        }
        v7 = v27 < v20 - v23;
    }
    return ret(v7);
}
DECOMP_PORT(00144730, 0)

static void decomp_001447D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    int32_t v9 = call(f_001458F8, 0x1447F4, self);
    int32_t v17 = i32(kRaceTick);
    int32_t v25 = i32(c * 0x48 + self + 0x10);
    return ret(call(f_0011DEE0, 0x144840, 0x3F3AC0 /* "CLOCK" */, quotient(v9 - (v17 - v25), 0x3C) + 1, quotient(v9 - (v17 - v25), 0x3C) + 1 < 0xA, 3, Num(1.0f)));
}
DECOMP_PORT(001447D8, kDiffNoResult)

static void decomp_00144858(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x2C) ^ 1);
}
DECOMP_PORT(00144858, 0)

static void decomp_00144868(void) {
    const int32_t self = arg(0);
    i32(self + 8) = i32(kRaceTick);
    return ret(0x3D0000);
}
DECOMP_PORT(00144868, 0)

static void decomp_00144878(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v11;
    int32_t v12;
    if (c != 0 && b != -1) {
        if (b != i32(self + 4)) {
            v12 = i32(self + 0x20);
        } else {
            v11 = i32(kRaceTick);
            if (i32(self) + 0x17 >= i32(kRaceTick)) goto L1448C8;
            v12 = i32(self + 0x20);
        }
        i32(self + 0x20) = v12 + 1;
    }
    v11 = i32(kRaceTick);
L1448C8:
    i32(self + 4) = b;
    i32(self) = v11;
    return ret(v11);
}
DECOMP_PORT(00144878, kDiffNoResult)

static void decomp_001448D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00144878, 0x1448FC, self, -1, 0);
    call(f_00144868, 0x144904, self);
    f32(self + 0x18) = 80000.0f;
    f32(self + 0x14) = 40000.0f;
    f32(self + 0xC) = 80000.0f;
    f32(self + 0x10) = 40000.0f;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x24) = -1;
    i32(self + 0x2C) = 0;
    i32(self + 0x34) = 0;
    if (b == 0) i32(self + 0x28) = -1;
    return ret(-1);
}
DECOMP_PORT(001448D8, kDiffNoResult)

static void decomp_00144968(void) {
    return ret(1);
}
DECOMP_PORT(00144968, 0)

static void decomp_00144970(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v25;
    int32_t v7 = 0;
    if (call(f_00144968, 0x144994) != 0) {
        int32_t v20 = i32(kRaceTick);
        int32_t v21 = i32(self + i32(b + 0x1DC) * 8 + 0x30);
        if (i32(self + 0x43C) - i32(self + 0x10) >= 3) {
            v25 = to_int(call_f(f_0013F958, 0x1449D8) * 59.94f);
        } else {
            v25 = 0xE0C;
        }
        v7 = v25 < v20 - v21;
    }
    return ret(v7);
}
DECOMP_PORT(00144970, 0)

static void decomp_00144A18(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    int32_t v9 = call(f_00145948, 0x144A34, self);
    int32_t v15 = i32(kRaceTick);
    int32_t v16 = i32(self + c * 8 + 0x30);
    return ret(call(f_0011DEE0, 0x144A7C, 0x3F3AC0 /* "CLOCK" */, quotient(v9 - (v15 - v16), 0x3C) + 1, quotient(v9 - (v15 - v16), 0x3C) + 1 < 0xA, 3, Num(1.0f)));
}
DECOMP_PORT(00144A18, 0)

static void decomp_00144A90(void) {
    const int32_t self = arg(0);
    i32(self + 4) = i32(kRaceTick);
    return ret(0x3D0000);
}
DECOMP_PORT(00144A90, 0)

static void decomp_00144AA0(void) {
    const int32_t self = arg(0);
    i32(self) = i32(kRaceTick);
    return ret(0x3D0000);
}
DECOMP_PORT(00144AA0, kDiffNoResult)

static void decomp_00144AB0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00144AA0, 0x144AC4, self);
    return tail(frame, f_00144A90, self);
}
DECOMP_PORT(00144AB0, kDiffNoResult)

static void decomp_00144AD8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v4 = i32(self + 4);
    if (v4 == 0) {
        int32_t v6 = i32(self + 0xC);
        int32_t i = 0;
        int32_t v8 = 0;
        if (v6 <= 0) {
            v17 = v8;
        } else {
            int32_t v9 = i32(self + 8);
            for (;;) {
                int32_t v11 = i * 0x10;
                ++i;
                v8 = ~i32(v11 + v9 + 8) == 0 ? v8 + 1 : v8;
                if (i >= v6) {
                    v17 = v8;
                    break;
                }
            }
        }
        v4 = call(f_0011DEE0, 0x144B54, 0x3F3A70 /* "CARS" */, v17, 0, 3, Num(1.0f));
    }
    return ret(v4);
}
DECOMP_PORT(00144AD8, 0)

static void decomp_00144B60(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0018AA70, 0x144B84, i32(self), Num(0.0f));
    call(f_0018AA68, 0x144B94, i32(self), Num(1.0f));
    return tail(frame, f_0018AA80, i32(self), Num(0.0f));
}
DECOMP_PORT(00144B60, 0)

static void decomp_00144BB0(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = 0x3C;
    return ret(0x3C);
}
DECOMP_PORT(00144BB0, 0)

static void decomp_00144BC0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v6 = i32(self + 0xC);
    i32(self + 0xC) = v6 - 1;
    if (v6 != 1) return ret(v6 - 1);
    if (!(f32(i32(self) + 0x74) < 0.1f)) {
        v17 = self;
    } else {
        call(f_0018A970, 0x144C0C);
        v17 = self;
    }
    return tail(frame, f_00144BB0, v17);
}
DECOMP_PORT(00144BC0, kDiffNoResult)

static void decomp_00144C30(void) {
    return ret(0);
}
DECOMP_PORT(00144C30, 0)

static void decomp_00144C38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00144C38, 0)

static void decomp_00144C40(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00144C40, 0)

static void decomp_00144C48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00144C48, 0)

static void decomp_00144C50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00144C50, 0)

static void decomp_00144C58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00144C58, 0)

static void decomp_00144C60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00144C60, 0)

static void decomp_00144C68(void) {
    return ret(0);
}
DECOMP_PORT(00144C68, 0)

static void decomp_00144C70(void) {
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    // reads register 2 on entry: v2
    i32(e) = 0;
    i32(d) = 0;
    return;
}
DECOMP_PORT(00144C70, 0)

static void decomp_00144C80(void) {
    return ret(0);
}
DECOMP_PORT(00144C80, 0)

static void decomp_00144C88(void) {
    return ret(0);
}
DECOMP_PORT(00144C88, 0)

static void decomp_00144C90(void) {
    return ret(0);
}
DECOMP_PORT(00144C90, 0)

static void decomp_00144C98(void) {
    return tail(f_00331DF0, 0x3F3A08 /* "idriver: SetCar not overridden" */);
}
DECOMP_PORT(00144C98, 0)

static void decomp_00144CA8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    // reads register 2 on entry: v21
    Num r7 = f32(b + 8) - f32(c + 8);
    Num r11 = f32(b + 4) - f32(c + 4);
    Num r13 = f32(self + 8);
    Num r14 = f32(b) - f32(c);
    Num r15 = f32(self + 4);
    Num r16 = f32(self);
    f32(frame.sp + 4) = r11;
    f32(frame.sp) = r14;
    f32(frame.sp + 8) = r7;
    return ret_f(r16 * r14 + r15 * r11 + r13 * r7);
}
DECOMP_PORT(00144CA8, kDiffFloatRet | kDiffNoResult)

static void decomp_00144D00(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v20;
    int32_t v10 = call(f_00145830, 0x144D24, i32(0x3CD578));
    int32_t v14 = i32(0x3CD578);
    if (i32(self + 0x38) != v10) {
        i32(self + 0x20) = 0;
        int32_t v15 = call(f_00145830, 0x144D38, v14);
        if (v15 == 0) {
            v20 = 0x3CD398;
        } else {
            v20 = 0x3CD210;
        }
        i32(self + 0x38) = v15;
        int32_t car = call(f_00179A08, 0x144EA4, i32(self + 0x18));
        call(f_00144EF8, 0x144EB8, frame.sp, kKeep, v20 + 0x24, car + 0x88);
        u64(self + 0x24) = u64(frame.sp);
        i32(self + 0x2C) = 0x12B;
        v10 = 1;
        i32(self + 0x14) = 1;
    }
    return ret(v10);
}
DECOMP_PORT(00144D00, kDiffNoResult)

static void decomp_00144EF8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r31;
    Num r4 = f32(d);
    int32_t v5 = 3;
    f32(frame.sp + 4) = f32(d + 8);
    f32(frame.sp) = r4;
    u64(frame.sp + 0x10) = u64(c);
    u64(frame.sp + 0x20) = u64(c + 8);
    Num r11 = f32(frame.sp + 0x10);
    for (;;) {
        Num r12 = f32(frame.sp + 0x20);
        Num r13 = f32(frame.sp + 0x14);
        Num r14 = f32(frame.sp + 0x24);
        Num r16 = f32(frame.sp);
        Num r18 = f32(frame.sp + 4);
        Num r19 = r12 - r16;
        Num r20 = r14 - r18;
        Num r21 = r11 - r16;
        Num r24 = r13 - r18;
        f32(frame.sp + 0x40) = r19;
        f32(frame.sp + 0x44) = r20;
        f32(frame.sp + 0x30) = (r11 + r12) * 0.5f;
        f32(frame.sp + 0x34) = (r13 + r14) * 0.5f;
        if (!(r21 * r21 + r24 * r24 < r19 * r19 + r20 * r20)) {
            u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
            r31 = f32(frame.sp + 0x10);
        } else {
            u64(frame.sp + 0x20) = u64(frame.sp + 0x30);
            r31 = f32(frame.sp + 0x10);
        }
        Num r33 = f32(frame.sp + 0x20);
        Num r34 = f32(frame.sp + 0x14);
        Num r35 = f32(frame.sp + 0x24);
        Num r37 = f32(frame.sp);
        Num r39 = f32(frame.sp + 4);
        Num r40 = r33 - r37;
        Num r41 = r35 - r39;
        Num r42 = r31 - r37;
        Num r45 = r34 - r39;
        f32(frame.sp + 0x40) = r40;
        f32(frame.sp + 0x44) = r41;
        f32(frame.sp + 0x30) = (r31 + r33) * 0.5f;
        f32(frame.sp + 0x34) = (r34 + r35) * 0.5f;
        if (!(r42 * r42 + r45 * r45 < r40 * r40 + r41 * r41)) {
            u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
            v5 -= 2;
        } else {
            u64(frame.sp + 0x20) = u64(frame.sp + 0x30);
            v5 -= 2;
        }
        r11 = f32(frame.sp + 0x10);
        if (v5 < 0) {
            Num r53 = f32(frame.sp + 0x10);
            Num r56 = f32(frame.sp + 0x14);
            Num r58 = f32(frame.sp + 0x24);
            f32(self) = r53 + (f32(frame.sp + 0x20) - r53) * 0.5f;
            f32(self + 4) = r56 + (r58 - r56) * 0.5f;
            return ret(self);
        }
    }
}
DECOMP_PORT(00144EF8, kDiffNoResult)

static void decomp_001450A0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v22;
    int32_t v23;
    int32_t car;
    int32_t v28;
    if (call(f_001DA528, 0x1450C0, i32(self + 0x18)) != 0) {
        if (i32(self + 0x3C) != 0) {
            v12 = 2;
            if (call(f_0012F4F0, 0x1450E0, 4, 0x64) >= 3) goto L145298;
        }
        i32(self + 0x20) = 0;
        v22 = i32(0x3CD578);
        i32(self + 0x3C) = 0;
        v23 = call(f_00145830, 0x145100, v22);
        if (v23 == 0) {
            v28 = 0x3CD398;
        } else {
            v28 = 0x3CD210;
        }
        i32(self + 0x38) = v23;
        car = call(f_00179A08, 0x145268, i32(self + 0x18));
        call(f_00144EF8, 0x14527C, frame.sp, kKeep, v28 + 0x24, car + 0x88);
        v12 = 0x12B;
        u64(self + 0x24) = u64(frame.sp);
        i32(self + 0x2C) = 0x12B;
        return ret(v12);
    }
    v12 = 3;
L145298:
    i32(self + 0x20) = v12;
    return ret(v12);
}
DECOMP_PORT(001450A0, kDiffNoResult)

static void decomp_001452B8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t roll;
    int32_t v13;
    int32_t v78;
    int32_t car2;
    int32_t v18;
    int32_t car;
    Num r26;
    Num r32;
    Num r42;
    Num r46;
    int32_t v51;
    Num r54;
    Num r55;
    int32_t v60;
    v13 = call(f_00145830, 0x1452E4, i32(0x3CD578));
    if (v13 == 0) {
        v18 = 0x3CD398;
    } else {
        v18 = 0x3CD210;
    }
    i32(self + 0x38) = v13;
    if (b != 1) {
        car2 = call(f_00179A08, 0x145450, i32(self + 0x18));
        call(f_00144EF8, 0x145464, frame.sp, kKeep, v18 + 0x24, car2 + 0x88);
        v78 = 0x12B;
        u64(self + 0x24) = u64(frame.sp);
        i32(self + 0x2C) = 0x12B;
    } else {
        car = call(f_00179A08, 0x145314, i32(self + 0x18));
        r26 = f32(car + 0x64);
        r32 = f32(car + 0x88);
        f32(frame.sp + 4) = f32(car + 0x90) + f32(car + 0x6C) * 20.0f;
        f32(frame.sp) = r32 + r26 * 20.0f;
        r42 = f32(car + 0x6C);
        r46 = f32(car + 0x90);
        f32(frame.sp + 0x10) = f32(car + 0x88) + f32(car + 0x64) * -20.0f;
        f32(frame.sp + 0x14) = r46 + r42 * -20.0f;
        u64(frame.sp + 0x30) = u64(frame.sp);
        v51 = call(f_00145998, 0x14539C, kKeep, frame.sp + 0x30, v18);
        r54 = f32(frame.sp + 0x10);
        if (v51 == 0) {
            u64(frame.sp + 0x30) = u64(frame.sp + 0x10);
            v60 = call(f_00145998, 0x1453CC, kKeep, frame.sp + 0x30, v18);
            r54 = f32(frame.sp);
            if (v60 == 0) {
                roll = call(f_0012F4F0, 0x1453E0, 4, 0x64);
                r54 = f32(frame.sp);
                if (roll >= 0x33) {
                    r54 = f32(frame.sp + 0x10);
                    r55 = f32(frame.sp + 0x14);
                    goto L1453FC;
                }
            }
            r55 = f32(frame.sp + 4);
        } else {
            r55 = f32(frame.sp + 0x14);
        }
L1453FC:
        f32(frame.sp + 0x20) = r54;
        f32(frame.sp + 0x28) = r55;
        i32(frame.sp + 0x24) = 0;
        f32(frame.sp + 0x24) = f32(car + 0x8C);
        call(f_00144EF8, 0x145424, frame.sp + 0x30, kKeep, v18 + 0x14, frame.sp + 0x20);
        u64(self + 0x24) = u64(frame.sp + 0x30);
        v78 = 0x59;
        i32(self + 0x34) = 0x59;
        i32(self + 0x14) = 0;
    }
    return ret(v78);
}
DECOMP_PORT(001452B8, kDiffNoResult)

static void decomp_00145498(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v41;
    int32_t v31;
    int32_t roll = call(f_0012F4F0, 0x1454C8, 4, 0x64);
    if (roll >= 0x1E) {
        int32_t v33 = 0;
        i32(self + 0x14) = -1;
        int32_t v34 = call(f_00213260, 0x14552C);
        for (;;) {
            v41 = roll + v33;
            if (v33 >= v34) break;
            if (modulo(v41, v34) == i32(self + 0x2C)) {
                ++v33;
            } else {
                ++v33;
                if (call(f_001DA528, 0x145560, modulo(v41, v34)) != 0) {
                    i32(self + 0x14) = modulo(v41, v34);
                    break;
                }
            }
        }
        v31 = ~i32(self + 0x14);
        i32(self + 8) = i32(kRaceTick);
        i32(self + 4) = v31 == 0 ? 0 : 3;
    } else {
        int32_t roll2 = call(f_0012F4F0, 0x1454E8, 4, i32(i32(kArena) + 0x800));
        u64(self + 0xC) = u64(roll2 * 8 + i32(kArena));
        i32(self + 4) = 2;
        v31 = i32(kRaceTick);
        i32(self + 8) = v31;
    }
    return ret(v31);
}
DECOMP_PORT(00145498, kDiffNoResult)

static void decomp_001455B0(void) {
    const int32_t b = arg(1);
    return ret(to_int(to_float(b) * 59.94f));
}
DECOMP_PORT(001455B0, 0)

static void decomp_001455E0(void) {
    const int32_t self = arg(0);
    return ret(i32(kRaceTick) - i32(self + 8));
}
DECOMP_PORT(001455E0, 0)

static void decomp_001455F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(kRaceTick);
    i32(self + 4) = b;
    i32(self + 8) = v1;
    return ret(0x3D0000);
}
DECOMP_PORT(001455F8, 0)

static void decomp_00145610(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(b + 0x30);
    f32(frame.sp) = f32(v1 + 0x88);
    f32(frame.sp + 4) = f32(v1 + 0x90);
    u64(self) = u64(frame.sp);
    return ret(self);
}
DECOMP_PORT(00145610, kDiffNoResult)

static void decomp_00145648(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = i32(kRaceTick);
    int32_t v7 = i32(self + 0x28) * 4 + 0xA8000;
    i32(self + 4) = b;
    i32(v7) = b;
    i32(self + 0x18) = v5;
    return ret(v7);
}
DECOMP_PORT(00145648, 0)

static void decomp_00145678(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x2C) + 0x64);
}
DECOMP_PORT(00145678, 0)

static void decomp_00145688(void) {
    const int32_t self = arg(0);
    return tail(f_00145648, self, 1);
}
DECOMP_PORT(00145688, kDiffNoResult)

static void decomp_00145690(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x20) = call(f_0012F4F0, 0x1456BC, 4, i32(i32(kArena) + 0x800));
    i32(self + 0x10) = i32(kRaceTick) + to_int(to_float(b) * 0.059940003f);
    return tail(frame, f_00145648, self, 7);
}
DECOMP_PORT(00145690, 0)

static void decomp_00145718(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t roll = call(f_0012F4F0, 0x145734, 4, 0x64);
    if (roll < 0x2D) return tail(frame, f_00145AD0, self);
    if (roll >= 0x4B) return tail(frame, f_00145A90, self);
    return tail(frame, f_00145A18, self);
}
DECOMP_PORT(00145718, kDiffNoResult)

static void decomp_00145780(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_00145678, 0x14579C, self);
    Num r15 = f32(b + 0x1B64);
    int32_t v16 = v9 + 0x24;
    Num r17 = f32(v9 + 0x24) - f32(b + 0x88);
    Num r18 = f32(b + 0x8C);
    Num r19 = f32(b + 0x90);
    f32(frame.sp) = r17;
    Num r22 = f32(v16 + 4) - r18;
    f32(frame.sp + 4) = r22;
    Num r24 = f32(v16 + 8) - r19;
    f32(frame.sp + 8) = r24;
    if (r17 * r17 + r22 * r22 + r24 * r24 < r15 * r15) {
        call(f_00145A90, 0x1457FC, self);
        v16 = i32(kRaceTick) & 2;
        if (v16 != 0) v16 = call(f_00145690, 0x145818, self, 0x7D0);
    }
    return ret(v16);
}
DECOMP_PORT(00145780, kDiffNoResult)

static void decomp_00145830(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x28) == 0);
}
DECOMP_PORT(00145830, 0)

static void decomp_00145840(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = i32(self + 0x30);
    if (v6 != 0) {
        i32(v6 + 0x58) = 0;
        i32(v6 + 0x54) = 1;
        i32(v6 + 0x5C) = 0;
    }
    i32(self + 0x28) = b;
    call(f_00257BB8, 0x145884, 0xD, b, 0, Num(0.0f));
    call(f_00143958, 0x14588C, self);
    i32(self + 0x90) = i32(kRaceTick);
    return ret(0x3D0000);
}
DECOMP_PORT(00145840, kDiffNoResult)

static void decomp_001458A8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8;
    int32_t v11;
    int32_t v5 = i32(self + 0x28);
    if (v5 != 2) {
        if (v5 != 0) {
            v11 = i32(0x3CD398);
        } else {
            v11 = i32(0x3CD210);
        }
        v8 = call(f_00151930, 0x1458E8, b, v11);
    } else {
        v8 = 1;
    }
    return ret(v8);
}
DECOMP_PORT(001458A8, 0)

static void decomp_001458F8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9 = 0xE0C;
    if (i32(self + 0x5A8) - i32(self + 0x5BC) >= 3) v9 = to_int(call_f(f_0013F958, 0x145920) * 59.94f);
    return ret(v9);
}
DECOMP_PORT(001458F8, 0)

static void decomp_00145948(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9 = 0xE0C;
    if (i32(self + 0xCC) - i32(self + 0x10) >= 3) v9 = to_int(call_f(f_0013F958, 0x145970) * 59.94f);
    return ret(v9);
}
DECOMP_PORT(00145948, 0)

static void decomp_00145998(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v21;
    int32_t v1 = i32(c);
    int32_t i = 0;
    if (i32(v1 + 0x800) > 0) {
        Num r8 = f32(b + 4);
        Num r9 = f32(b);
        int32_t v10 = i * 8;
        for (;;) {
            int32_t v13 = v10 + v1;
            Num r16 = r8 - f32(v13 + 4);
            Num r17 = r9 - f32(v13);
            f32(frame.sp + 4) = r16;
            f32(frame.sp) = r17;
            v21 = 1;
            if (r17 * r17 + r16 * r16 < 100.0f) return ret(v21);
            ++i;
            v10 = i * 8;
            if (i >= i32(v1 + 0x800)) break;
        }
    }
    v21 = 0;
    return ret(v21);
}
DECOMP_PORT(00145998, 0)

static void decomp_00145A18(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0x20) = call(f_0012F4F0, 0x145A3C, 4, i32(i32(kArena) + 0x800));
    call(f_00145648, 0x145A4C, self, 2);
    int32_t v21 = call(f_0012F470, 0x145A5C, 4, 0xA, 0x14);
    Num r30 = to_float(v21) * 59.94f;
    f32(self + 0x24) = bits(to_int(r30));
    return ret_f(r30, v21);
}
DECOMP_PORT(00145A18, kDiffFloatRet | kDiffNoResult)

static void decomp_00145A90(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0x20) = call(f_0012F4F0, 0x145AB4, 4, i32(i32(kArena) + 0x800));
    return tail(frame, f_00145648, self, 6);
}
DECOMP_PORT(00145A90, kDiffNoResult)

static void decomp_00145AD0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v24;
    int32_t v10 = 0;
    int32_t roll = call(f_0012F4F0, 0x145B00, 4, 0x64);
    int32_t v17 = call(f_00213260, 0x145B08);
    i32(self + 0x1C) = -1;
    for (;;) {
        v24 = roll + v10;
        if (v10 >= v17) break;
        if (modulo(v24, v17) == i32(self + 0x28)) {
            ++v10;
        } else {
            ++v10;
            if (call(f_001DA528, 0x145B40, modulo(v24, v17)) != 0) {
                i32(self + 0x1C) = modulo(v24, v17);
                break;
            }
        }
    }
    return tail(frame, f_00145648, self, 5);
}
DECOMP_PORT(00145AD0, kDiffNoResult)
