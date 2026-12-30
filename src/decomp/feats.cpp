// Style points during a race, feats and their prizes.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0011B960(void), f_0011DDA0(void), f_0011DEE0(void), f_001237B0(void), f_001252F0(void), f_00125388(void);
void f_00125558(void), f_0012A270(void), f_0012DC38(void), f_00134D60(void), f_00134DD0(void), f_00137940(void), f_00176768(void);
void f_001AFE90(void), f_001AFEA0(void), f_001BBEE8(void), f_001BC348(void), f_001D9B60(void), f_00201638(void), f_00201728(void);
void f_002032E8(void), f_002034A0(void), f_002040E0(void), f_00204F68(void), f_002054F8(void), f_00238630(void), f_00298900(void);
void f_00298B00(void), f_00299548(void), f_002DE250(void), f_002E03C8(void), f_002E0C80(void), f_002E27F8(void), f_002E6AD0(void);
void f_002E6AE8(void), f_00331DF0(void), f_00331E48(void), f_00338398(void), f_0039BD68(void), f_003A5FD0(void), f_003A7068(void);
void f_003A7648(void);
}

using namespace decomp_lang;

static void decomp_00203150(void) {
    int32_t v12;
    int32_t i = 0;
    int32_t v2 = i32(0x495118);
    for (;;) {
        int32_t v8 = i * 0x30 + v2;
        i32(v8) = -1;
        i32(v8 + 8) = 0;
        i32(v8 + 4) = 0;
        i32(v8 + 0x10) = 0;
        i32(v8 + 0x14) = 0;
        i32(v8 + 0x24) = -1;
        i32(v8 + 0x1C) = 0;
        i32(v8 + 0x20) = 0;
        i32(v8 + 0xC) = -1;
        i32(v8 + 0x28) = 0;
        i32(v8 + 0x18) = -1;
        ++i;
        v12 = i < 0x80;
        i32(v8 + 0x2C) = 0;
        if (v12 == 0) return ret(v12);
    }
}
DECOMP_PORT(00203150, kDiffNoResult)

static void decomp_002031C0(void) {
    Frame frame(0x20);
    int32_t v6 = result();
    int32_t v5 = i32(0x495118);
    if (v5 == 0) {
        i32(0x495118) = 0;
    } else {
        v6 = call(f_0012DC38, 0x2031E4, v5);
        i32(0x495118) = 0;
    }
    return ret(v6);
}
DECOMP_PORT(002031C0, kDiffNoResult)

static void decomp_002031F8(void) {
    const int32_t self = arg(0);
    i32(0x3D1804) = self;
    if (self == 0) return tail(f_001AFE90);
    return tail(f_001AFEA0);
}
DECOMP_PORT(002031F8, kDiffNoResult)

static void decomp_00203218(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x20322C, 0x495120));
}
DECOMP_PORT(00203218, 0)

static void decomp_00203238(void) {
    return ret(i32(0x3D1808));
}
DECOMP_PORT(00203238, 0)

static void decomp_00203248(void) {
    return ret(i32(0x3D1804));
}
DECOMP_PORT(00203248, 0)

static void decomp_00203258(void) {
    Frame frame(0x10);
    call(f_00331E48, 0x20326C, 0x405590 /* "CSReplayEndReplayPlayback" */);
    i32(0x3D1808) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(00203258, kDiffNoResult)

static void decomp_00203280(void) {
    Frame frame(0x10);
    call(f_00331E48, 0x203294, 0x405570 /* "CSReplayStartReplayPlayback" */);
    i32(0x3D1808) = 1;
    return ret(1);
}
DECOMP_PORT(00203280, kDiffNoResult)

static void decomp_002032B0(void) {
    i32(0x3D1804) = 0;
    i32(0x3D1808) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(002032B0, kDiffNoResult)

static void decomp_002032C8(void) {
    i32(0x495128) = 1;
    i32(0x3D1804) = 1;
    i32(0x3D1808) = 0;
    return ret(0x490000);
}
DECOMP_PORT(002032C8, kDiffNoResult)

static void decomp_002032E8(void) {
    Frame frame(0x10);
    int32_t v3;
    int32_t v5;
    int32_t v7;
    int32_t v8;
    int32_t v9;
    int32_t v11;
    Num r15;
    Num r17;
    int32_t v21;
    uint64_t v25;
    v3 = 0;
    v5 = 1;
    v7 = 1;
L203308:
    for (;;) {
        v8 = v3 * 8;
        v9 = v8;
        for (;;) {
            v11 = v7 * 8;
            r15 = f32(v9 + 0x3D182C);
            if (r15 < 0.0f) {
                v9 = v7 * 8;
            } else {
                r17 = f32(v11 + 0x3D182C);
                if (!(0.0f < r17)) {
                    ++v7;
                    goto L203368;
                }
                if (!(r17 < r15)) {
                    ++v7;
                    goto L203368;
                }
                v9 = v7 * 8;
            }
            ++v7;
L203368:
            if ((uint32_t)v7 >= (uint32_t)0x10) {
                v21 = v9 + 0x3D1828;
                for (;;) {
                    u64(frame.sp) = u64(v21);
                    v3 = v5;
                    u64(v21) = u64(v8 + 0x3D1828);
                    v25 = u64(frame.sp);
                    u64(v8 + 0x3D1828) = v25;
                    if ((uint32_t)v3 >= (uint32_t)0x10) return ret(v25);
                    v5 = v3 + 1;
                    v7 = v5;
                    if ((uint32_t)v5 < (uint32_t)0x10) goto L203308;
                    v8 = v3 * 8;
                    v21 = v8 + 0x3D1828;
                }
            }
        }
    }
}
DECOMP_PORT(002032E8, kDiffNoResult)

static void decomp_002033D0(void) {
    const int32_t self = arg(0);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v5 = self * 8 + 0x3D1828;
    Num r22 = (f32(kRaceClock) - f32(v5 + 4)) * 0.2f;
    return tail(f_0011B960, (to_int(max(0.0f, min((1.0f - r22) * 255.0f, 255.0f))) << 0x18) | 0xFFFFFF, 0x14, 0x4055B8, i32(i32(v5) * 0xC + 0x40570C), 0xFFFFFF, f, g, h, Num(1.5f - r22 * 0.75f), x0, Num(x1 - r22 * 200.0f));
}
DECOMP_PORT(002033D0, 0)

static void decomp_002034A0(void) {
    Frame frame(0x40);
    const Num x0 = arg_f(0);
    Num r21 = max(0.0f, min(x0, 1.0f));
    Num r42 = call_f(f_0039BD68, 0x203544, Num((f32(kRaceClock) - f32(0x3D18D8)) * 10.0f));
    int32_t v55 = i32(0x3D1810);
    int32_t v62 = to_int((r42 * 0.25f + 0.75f) * 220.0f) & 0xFF;
    if (v55 == 0) return ret(v62);
    return tail(frame, f_00299548, v55, (to_int(r21 * -255.0f + 255.0f) << 0x18) | v62 | ((v62 * 0x100) | 0xDC0000), 0x14, 0x4055C8 /* "%s x%d" */, 0x4055C0 /* "HITS!" */, i32(0x3D18BC), Num(r21 * 250.0f), Num(-150.0f), Num(0.0f), Num(r21 * -1.2499999f + 2.1f), Num(1.0f));
}
DECOMP_PORT(002034A0, 0)

static void decomp_00203620(void) {
    Frame frame(0x40);
    int32_t v8 = call(f_00298900, 0x203640, 0x4055F0 /* "popupfnt.gtx" */);
    i32(0x3D1810) = v8;
    if (v8 == 0) call(f_00331E48, 0x203658, 0x405600 /* "Excite: Couldn't get font popupfnt.gtx!!!!" */);
    i32(0x3D181C) = call(f_00238630, 0x20366C, 0x405630 /* "excite.sfx" */, 0);
    call(f_00137940, 0x203688, 4, 0x405640 /* "effects_volume" */, 0x3D1820);
    int32_t v32 = i32(0x3D181C);
    Num r33 = f32(0x3D1820);
    if (!(r33 == f32(v32 + 4))) {
        f32(v32 + 4) = r33;
        i32(v32 + 0x64) = 1;
    }
    u64(0x3D18C0) = u64(0x3D18A8);
    u64(0x3D18C8) = u64(0x3D18B0);
    u64(0x3D18D0) = u64(0x3D18B8);
    int32_t v45 = call(f_00176768, 0x2036F8);
    int32_t i = 0;
    int32_t v50 = call(f_00125388, 0x203704, i32(v45 + 0x40));
    int32_t v54 = call(f_00125558, 0x20370C, i32(v50 + 4));
    i32(0x495158) = 0;
    int32_t v58 = i32(v54 + 0x70);
    if (v58 > 0) {
        for (;;) {
            int32_t v61 = i;
            ++i;
            int32_t v63 = call(f_001252F0, 0x203730, i32(v54), v61);
            v58 = call(f_001237B0, 0x20373C, i32(v63), 1);
            int32_t v73 = i < i32(v54 + 0x70);
            i32(0x495158) = i32(0x495158) + v58;
            if (v73 == 0) break;
        }
    }
    return ret(v58);
}
DECOMP_PORT(00203620, kDiffNoResult)

static void decomp_00203770(void) {
    Num r4;
    int32_t v38;
    int32_t v7;
    Num r39;
    int32_t v10;
    int32_t v46;
    Num r16;
    int32_t v22;
    Num r23;
    int32_t v30;
    Num r31;
    r4 = f32(kRaceClock);
    v7 = 0x3D182C;
    v10 = 0;
    for (;;) {
        r16 = f32(v7);
        if (!(0.0f <= r16)) {
            r23 = f32(v7 + 8);
        } else {
            if (r4 < r16 - 1.0f) {
                v22 = i32(0x3D18B0);
            } else {
                if (!(5.0f <= r4 - r16)) {
                    r23 = f32(v7 + 8);
                    goto L203800;
                }
                v22 = i32(0x3D18B0);
            }
            f32(v7) = -999.0f;
            i32(0x3D18B0) = v22 - 1;
            r23 = f32(v7 + 8);
        }
L203800:
        if (!(0.0f <= r23)) {
            r31 = f32(v7 + 0x10);
        } else {
            if (r4 < r23 - 1.0f) {
                v30 = i32(0x3D18B0);
            } else {
                if (!(5.0f <= r4 - r23)) {
                    r31 = f32(v7 + 0x10);
                    goto L20384C;
                }
                v30 = i32(0x3D18B0);
            }
            f32(v7 + 8) = -999.0f;
            i32(0x3D18B0) = v30 - 1;
            r31 = f32(v7 + 0x10);
        }
L20384C:
        if (!(0.0f <= r31)) {
            r39 = f32(v7 + 0x18);
        } else {
            if (r4 < r31 - 1.0f) {
                v38 = i32(0x3D18B0);
            } else {
                if (!(5.0f <= r4 - r31)) {
                    r39 = f32(v7 + 0x18);
                    goto L203898;
                }
                v38 = i32(0x3D18B0);
            }
            f32(v7 + 0x10) = -999.0f;
            i32(0x3D18B0) = v38 - 1;
            r39 = f32(v7 + 0x18);
        }
L203898:
        if (!(0.0f <= r39)) {
            v10 += 4;
        } else {
            if (r4 < r39 - 1.0f) {
                v46 = i32(0x3D18B0);
            } else {
                if (!(5.0f <= r4 - r39)) {
                    v10 += 4;
                    goto L2038E4;
                }
                v46 = i32(0x3D18B0);
            }
            f32(v7 + 0x18) = -999.0f;
            i32(0x3D18B0) = v46 - 1;
            v10 += 4;
        }
L2038E4:
        v7 += 0x20;
        if ((uint32_t)v10 >= (uint32_t)0x10) {
            f32(0x3D18A8) = min(f32(0x3D18A8) + 0.08341676f, to_float(i32(0x3D18AC)));
            return tail(f_002032E8);
        }
    }
}
DECOMP_PORT(00203770, kDiffNoResult)

static void decomp_00203920(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v79;
    int32_t v83;
    int32_t v12 = call(f_0012A270, 0x203940) < 2;
    if (v12 != 0) {
        int32_t v17 = 1;
        if (i32(0x3D18BC) < 0x63) {
            int32_t i = 0;
            if (i32(0x3D18B0) > 0) {
                for (;;) {
                    int32_t v22 = i * 8;
                    if (i32(v22 + 0x3D1828) == self && f32(kRaceClock) - f32(v22 + 0x3D182C) < 2.0f) v17 = 0;
                    ++i;
                    if (i >= i32(0x3D18B0)) break;
                }
            }
            if (v17 != 0) {
                Num r45 = f32(kRaceClock);
                int32_t v49 = i32(0x3D18B0);
                int32_t v50 = i32(self * 0xC + 0x405710);
                f32(0x3D1818) = r45;
                i32(0x3D18AC) = i32(0x3D18AC) + v50;
                if ((uint32_t)v49 < (uint32_t)0xF && self != 3) {
                    int32_t v59 = v49 * 8 + 0x3D1828;
                    i32(0x3D18B0) = v49 + 1;
                    f32(v59 + 4) = r45;
                    i32(v59) = self;
                }
            }
        }
        if (call(f_002DE250, 0x203A48) == 0) {
            v83 = 0x28;
        } else {
            int32_t v69 = i32(0x4055D8);
            u64(frame.sp) = u64(0x4055D0);
            i32(frame.sp + 8) = v69;
            int32_t j = 0;
            for (;;) {
                if (call(f_002E27F8, 0x203A8C, j) == 0) {
                    v79 = j * 4;
                    break;
                }
                ++j;
                v79 = 8;
                if (j >= 3) break;
            }
            v83 = i32(frame.sp + v79);
        }
        if (i32(0x3D18AC) >= v83) {
            int32_t v97 = i32(0x3D181C);
            f32(0x3D18D8) = f32(kRaceClock);
            i32(0x3D18BC) = i32(0x3D18BC) + 1;
            i32(0x3D18B4) = i32(0x3D18B4) + i32(0x3D18B8);
            i32(0x3D18AC) = 0;
            i32(0x3D1814) = 1;
            i32(v97 + 0x54) = 1;
            i32(v97 + 0x58) = 0;
            i32(v97 + 0x5C) = 0;
        }
        int32_t v103 = 0x64;
        if (call(f_002DE250, 0x203B18) == 0) {
            v12 = 0x3D18A8;
        } else {
            v103 = to_int(to_float(i32(0x495158)) * 0.132f);
            v12 = 0x3D18A8;
        }
        i32(v12 + 0x10) = v103;
    }
    return ret(v12);
}
DECOMP_PORT(00203920, 0)

static void decomp_00203B78(void) {
    Frame frame(0xF0);
    int32_t v133;
    int32_t v146;
    int32_t v23;
    int32_t i;
    int32_t v28;
    int32_t v30;
    Num r165;
    int32_t v40;
    int32_t v44;
    Num r173;
    Num r50;
    int32_t v186;
    int32_t v59;
    int32_t j;
    int32_t v69;
    int32_t v73;
    Num r79;
    Num r81;
    Num r209;
    Num r210;
    Num r211;
    Num r216;
    int32_t v126;
    if (call(f_002DE250, 0x203BB4) == 0) {
        v44 = 0x28;
        v28 = frame.sp + 1;
        v30 = frame.sp + 0x10;
    } else {
        v23 = i32(0x4055D8);
        u64(frame.sp) = u64(0x4055D0);
        i32(frame.sp + 8) = v23;
        i = 0;
        v28 = frame.sp + 1;
        v30 = frame.sp + 0x10;
        for (;;) {
            if (call(f_002E27F8, 0x203C14, i) == 0) {
                v40 = i * 4;
                break;
            }
            ++i;
            v40 = 8;
            if (i >= 3) break;
        }
        v44 = i32(frame.sp + v40);
    }
    r50 = to_float(i32(0x3D18AC)) / to_float(v44);
    if (call(f_002DE250, 0x203C70) == 0) {
        v73 = 0x28;
    } else {
        v59 = i32(0x4055D8);
        u64(frame.sp) = u64(0x4055D0);
        i32(frame.sp + 8) = v59;
        j = 0;
        for (;;) {
            if (call(f_002E27F8, 0x203CB4, j) == 0) {
                v69 = j * 4;
                break;
            }
            ++j;
            v69 = 8;
            if (j >= 3) break;
        }
        v73 = i32(frame.sp + v69);
    }
    r79 = f32(kRaceClock);
    r81 = f32(0x3D18A8) / to_float(v73);
    i8(frame.sp) = u8(0x405650);
    call(f_003A5FD0, 0x203D08, v28, 0, 7);
    if (i32(0x3D18BC) > 0) if (2.5f < r79 - f32(0x3D1818) && to_float(i32(0x3D18AC)) == f32(0x3D18A8)) goto L203D58;
    if (i32(0x3D1814) == 0) {
        call(f_003A7068, 0x203D98, frame.sp, 0x405660 /* " %d%%" */, to_int(r81 * 100.0f));
        goto L203D9C;
    }
L203D58:
    call(f_003A7068, 0x203D6C, frame.sp, 0x405658 /* " x%d" */, i32(0x3D18BC));
L203D9C:
    call(f_003A7068, 0x203DA8, v30, 0x405668 /* "HITS%s" */, frame.sp);
    v126 = i32(0x3D1814);
    if (v126 == 1) {
        call(f_0011DEE0, 0x203E40, v30, 0x64, 0x64, 9, Num(1.0f));
        v146 = call(f_002034A0, 0x203E4C, Num(0.0f));
        if (0.75f <= r79 - f32(0x3D18D8)) {
            v146 = 2;
            f32(0x3D18D8) = r79;
            i32(0x3D1814) = 2;
        }
    } else {
        if (v126 >= 2) {
            if (v126 == 2) {
                call(f_0011DEE0, 0x203EA0, v30, 0x64, 0x64, 9, Num(1.0f));
                r209 = -1.0f;
                r210 = r79 - f32(0x3D18D8);
                r211 = r210 + r210;
                if (!(r211 < -1.0f)) {
                    r209 = 1.0f;
                    if (!(1.0f < r211)) {
                        r216 = r211 * r211;
                        if (!(0.0f < r211)) {
                            r209 = r216 * (r211 * -2.0f) - r211 * (r211 * 3.0f);
                        } else {
                            r209 = r216 * (r211 * -2.0f) + r211 * (r211 * 3.0f);
                        }
                    }
                }
                v146 = call(f_002034A0, 0x203F4C, r209);
                if (!(1.0f <= r211)) return ret(v146);
                v146 = 3;
                f32(0x3D18D8) = r79;
                i32(0x3D1814) = 3;
                return ret(v146);
            }
            if (v126 == 3) {
                r165 = r79 - f32(0x3D18D8);
                r173 = r165 * 0.8f;
                v186 = to_int(((r50 - 1.0f) * r173 + 1.0f) * 100.0f);
                v146 = call(f_0011DDA0, 0x203FFC, v30, (to_int(r165 * 5.0f) & 1) == 0 ? v186 : 0, v186, to_int((1.0f - r173) * 100.0f), 9, Num(1.0f));
                if (!(1.25f <= r79 - f32(0x3D18D8))) return ret(v146);
                v146 = 0x3D0000;
                f32(0x3D18D8) = r79;
                i32(0x3D1814) = 0;
                i32(0x3D1818) = 0;
                return ret(v146);
            }
            v133 = i32(0x3D1814);
        } else {
            if (v126 == 0) {
                v146 = call(f_0011DEE0, 0x203E1C, v30, to_int(r81 * 100.0f), to_int(r50 * 100.0f), 9, Num(1.0f));
                return ret(v146);
            }
            v133 = i32(0x3D1814);
        }
        v146 = call(f_00331DF0, 0x20403C, 0x405670 /* "Unhandled excitement fill state %d" */, v133);
    }
    return ret(v146);
}
DECOMP_PORT(00203B78, 0)

static void decomp_00204078(void) {
    Frame frame(0x10);
    call(f_00119290, 0x20408C, 0x495150);
    i32(0x49513C) = 0x7B;
    i32(0x495130) = 0x7F000000;
    i32(0x495138) = 0;
    i32(0x495148) = 0;
    i32(0x495140) = 0;
    i32(0x495144) = 0;
    return ret(0x495138);
}
DECOMP_PORT(00204078, 0)

static void decomp_002040C8(void) {
    return ret(i32(0x3D18BC) - i32(0x3D18D4));
}
DECOMP_PORT(002040C8, 0)

static void decomp_002040E0(void) {
    const int32_t self = arg(0);
    i32(self) = i32(0x3D18BC);
    return ret(i32(0x3D18B4));
}
DECOMP_PORT(002040E0, 0)

static void decomp_002040F8(void) {
    u64(0x3D18A8) = u64(0x3D18C0);
    u64(0x3D18B0) = u64(0x3D18C8);
    u64(0x3D18B8) = u64(0x3D18D0);
    i32(0x3D18B0) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(002040F8, kDiffNoResult)

static void decomp_00204148(void) {
    Frame frame(0x30);
    i32(0x3D18A8) = 0;
    i32(0x3D18B4) = 0;
    i32(0x3D18AC) = 0;
    i32(0x3D18B0) = 0;
    int32_t v9 = 0x64;
    if (call(f_002DE250, 0x204170) != 0) v9 = to_int(to_float(i32(0x495158)) * 0.132f);
    i32(0x3D18B8) = v9;
    i32(0x3D18BC) = 0;
    u64(0x3D18C0) = u64(0x3D18A8);
    u64(0x3D18C8) = u64(0x3D18B0);
    uint64_t v25 = u64(0x3D18B8);
    u64(0x3D18D0) = v25;
    return ret(v25);
}
DECOMP_PORT(00204148, kDiffNoResult)

static void decomp_00204200(void) {
    Frame frame(0x30);
    i32(0x3D18A8) = 0;
    i32(0x3D18B4) = 0;
    i32(0x3D18AC) = 0;
    i32(0x3D18B0) = 0;
    int32_t v9 = 0x64;
    if (call(f_002DE250, 0x204228) != 0) v9 = to_int(to_float(i32(0x495158)) * 0.132f);
    i32(0x3D18B8) = v9;
    i32(0x3D18BC) = 0;
    u64(0x3D18C0) = u64(0x3D18A8);
    u64(0x3D18C8) = u64(0x3D18B0);
    uint64_t v25 = u64(0x3D18B8);
    u64(0x3D18D0) = v25;
    return ret(v25);
}
DECOMP_PORT(00204200, kDiffNoResult)

static void decomp_002042B8(void) {
    f32(0x3D182C) = -999.0f;
    f32(0x3D18A4) = -999.0f;
    f32(0x3D1834) = -999.0f;
    f32(0x3D183C) = -999.0f;
    f32(0x3D1844) = -999.0f;
    f32(0x3D184C) = -999.0f;
    f32(0x3D1854) = -999.0f;
    f32(0x3D185C) = -999.0f;
    f32(0x3D1864) = -999.0f;
    f32(0x3D186C) = -999.0f;
    f32(0x3D1874) = -999.0f;
    f32(0x3D187C) = -999.0f;
    f32(0x3D1884) = -999.0f;
    f32(0x3D188C) = -999.0f;
    f32(0x3D1894) = -999.0f;
    f32(0x3D189C) = -999.0f;
    i32(0x3D18B0) = 0;
    i32(0x3D1814) = 0;
    i32(0x3D18D8) = 0;
    i32(0x3D1818) = 0;
    return ret(0x3D1828);
}
DECOMP_PORT(002042B8, kDiffNoResult)

static void decomp_00204330(void) {
    Frame frame(0x20);
    int32_t v4 = 0x3D0000;
    int32_t v7 = i32(0x3D1810);
    u64(0x3D18C0) = u64(0x3D18A8);
    u64(0x3D18C8) = u64(0x3D18B0);
    u64(0x3D18D0) = u64(0x3D18B8);
    if (v7 != 0) {
        v4 = call(f_00298B00, 0x204394, v7);
        i32(0x3D1810) = 0;
    }
    int32_t v16 = i32(0x3D181C);
    if (v16 != 0) {
        v4 = call_at(i32(i32(v16 + 0x80) + 8), 0x2043B8, v16, 3);
        i32(0x3D181C) = 0;
    }
    return ret(v4);
}
DECOMP_PORT(00204330, kDiffNoResult)

static void decomp_002043D0(void) {
    Frame frame(0x30);
    i32(0x3D18A8) = 0;
    i32(0x3D18B4) = 0;
    i32(0x3D18AC) = 0;
    i32(0x3D18B0) = 0;
    int32_t v9 = 0x64;
    if (call(f_002DE250, 0x2043F8) != 0) v9 = to_int(to_float(i32(0x495158)) * 0.132f);
    i32(0x3D18B8) = v9;
    i32(0x3D18BC) = 0;
    u64(0x3D18C0) = u64(0x3D18A8);
    u64(0x3D18C8) = u64(0x3D18B0);
    uint64_t v25 = u64(0x3D18B8);
    u64(0x3D18D0) = v25;
    return ret(v25);
}
DECOMP_PORT(002043D0, 0)

static void decomp_00204488(void) {
    Frame frame(0x20);
    int32_t v7 = 0x64;
    if (call(f_002DE250, 0x204498) != 0) v7 = to_int(to_float(i32(0x495158)) * 0.132f);
    return ret(v7);
}
DECOMP_PORT(00204488, 0)

static void decomp_002044E0(void) {
    Frame frame(0x40);
    int32_t v27;
    int32_t v23;
    if (call(f_002DE250, 0x2044F4) == 0) {
        v27 = 0x28;
    } else {
        int32_t v13 = i32(0x4055D8);
        u64(frame.sp) = u64(0x4055D0);
        i32(frame.sp + 8) = v13;
        int32_t i = 0;
        for (;;) {
            if (call(f_002E27F8, 0x204534, i) == 0) {
                v23 = i * 4;
                break;
            }
            ++i;
            v23 = 8;
            if (i >= 3) break;
        }
        v27 = i32(frame.sp + v23);
    }
    return ret(v27);
}
DECOMP_PORT(002044E0, 0)

static void decomp_00204568(void) {
    Frame frame(0x30);
    int32_t v15;
    int32_t i = 0;
    for (;;) {
        if (call(f_002E27F8, 0x204594, i) == 0) {
            v15 = i;
            break;
        }
        ++i;
        v15 = 2;
        if (i >= 3) break;
    }
    return ret(v15);
}
DECOMP_PORT(00204568, 0)

static void decomp_002045B8(void) {
    const int32_t self = arg(0);
    return ret(self != 3);
}
DECOMP_PORT(002045B8, 0)

static void decomp_002045C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    u64(frame.sp) = u64(self);
    u64(self) = u64(b);
    uint64_t v6 = u64(frame.sp);
    u64(b) = v6;
    return ret(v6);
}
DECOMP_PORT(002045C8, 0)

static void decomp_00204608(void) {
    const int32_t self = arg(0);
    return ret(self * 0xC + 0x405708);
}
DECOMP_PORT(00204608, 0)

static void decomp_00204620(void) {
    Frame frame(0x690);
    int32_t drivers = call(f_001BC348, 0x204648);
    int32_t v14 = call(f_00176768, 0x204650);
    int32_t v21 = 0;
    if (i32(v14 + 0x14) == 0x8000217) {
        v21 = 0;
        if (drivers >= 2) {
            v21 = 0;
            if (call(f_001D9B60, 0x204678, frame.sp) != 0) {
                int32_t v29 = 1;
                int32_t i = 0;
                if (drivers > 0) {
                    int32_t v33 = frame.sp + 0x10;
                    for (;;) {
                        int32_t driver = call(f_001BBEE8, 0x2046A0, i);
                        int32_t v42 = call_at(i32(i32(driver) + 0x1C), 0x2046B4, driver);
                        int32_t driver2 = call(f_001BBEE8, 0x2046C0, i);
                        int32_t v54 = call_at(i32(i32(driver2) + 0x10), 0x2046D4, driver2);
                        if (i32(v42 + 0x1E0) != 0x50) {
                            v29 = 0;
                            if (v54 != 0) v29 = i32(v54 + 0x8C) != 0;
                        } else {
                            v29 = i32(v33) == 1;
                        }
                        ++i;
                        v33 += 0xC;
                        if (i >= drivers || v29 == 0) break;
                    }
                }
                v21 = v29;
            }
        }
    }
    return ret(v21);
}
DECOMP_PORT(00204620, 0)

static void decomp_00204748(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v4;
    int32_t driver6;
    Num r75;
    Num r76;
    int32_t v139;
    int32_t v18;
    int32_t v19;
    int32_t driver3;
    Num r152;
    int32_t v89;
    Num r153;
    int32_t v93;
    int32_t driver4;
    int32_t v33;
    int32_t drivers;
    int32_t v102;
    int32_t driver;
    int32_t v50;
    Num r115;
    Num r116;
    int32_t driver2;
    int32_t driver5;
    int32_t v62;
    int32_t v127;
    v4 = 0;
    v18 = 0;
    if (call(f_002DE250, 0x20477C) != 0) {
        v19 = call(f_00176768, 0x20478C);
        v18 = v4;
        if (i32(v19 + 0x14) == 0x8000217) {
            if (call(f_002E6AE8, 0x2047A8) == 0) {
                v18 = v4;
                if (call(f_002E6AD0, 0x2047B8) == 0) return ret(v18);
            }
            v33 = 0;
            drivers = call(f_001BC348, 0x2047C8);
            if (drivers > 0) {
                if ((drivers & 1) != 0) {
                    driver = call(f_001BBEE8, 0x2047EC, 0);
                    v50 = call_at(i32(i32(driver) + 0x1C), 0x204800, driver);
                    if (i32(v50 + 0x1E0) != 0x50) {
                        ++v33;
                    } else {
                        driver2 = call(f_001BBEE8, 0x204814, 0);
                        v62 = call_at(i32(i32(driver2) + 0x10), 0x204828, driver2);
                        if (v62 != 0) {
                            r75 = call_f_at(i32(i32(self) + 0x28), 0x20484C, self, 0x405798 /* "value" */, Num(70.0f));
                            r76 = f32(v62 + 0x18);
                            if (!(r76 < r75)) {
                                ++v33;
                                goto L204874;
                            }
                            if (0.0f <= r76) v4 = 1;
                        }
                        ++v33;
                    }
L204874:
                    v18 = v4;
                    if (v33 >= drivers) return ret(v18);
                }
                for (;;) {
                    driver3 = call(f_001BBEE8, 0x204888, v33);
                    v89 = call_at(i32(i32(driver3) + 0x1C), 0x20489C, driver3);
                    v93 = v33 + 1;
                    if (i32(v89 + 0x1E0) == 0x50) {
                        driver4 = call(f_001BBEE8, 0x2048B0, v33);
                        v102 = call_at(i32(i32(driver4) + 0x10), 0x2048C4, driver4);
                        if (v102 != 0) {
                            v4 = 0;
                            r115 = call_f_at(i32(i32(self) + 0x28), 0x2048EC, self, 0x405798 /* "value" */, Num(70.0f));
                            r116 = f32(v102 + 0x18);
                            v93 = v33 + 1;
                            if (!(r116 < r115)) goto L204914;
                            if (0.0f <= r116) {
                                v4 = 1;
                                goto L204914;
                            }
                        }
                        v93 = v33 + 1;
                    }
L204914:
                    driver5 = call(f_001BBEE8, 0x20491C, v93);
                    v127 = call_at(i32(i32(driver5) + 0x1C), 0x204930, driver5);
                    if (i32(v127 + 0x1E0) != 0x50) {
                        v33 += 2;
                    } else {
                        driver6 = call(f_001BBEE8, 0x204944, v93);
                        v139 = call_at(i32(i32(driver6) + 0x10), 0x204958, driver6);
                        if (v139 != 0) {
                            v4 = 0;
                            r152 = call_f_at(i32(i32(self) + 0x28), 0x204980, self, 0x405798 /* "value" */, Num(70.0f));
                            r153 = f32(v139 + 0x18);
                            if (!(r153 < r152)) {
                                v33 += 2;
                                goto L2049A8;
                            }
                            if (0.0f <= r153) v4 = 1;
                        }
                        v33 += 2;
                    }
L2049A8:
                    if (v33 >= drivers) break;
                }
            }
            v18 = v4;
        }
    }
    return ret(v18);
}
DECOMP_PORT(00204748, 0)

static void decomp_002049E8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v4 = 0;
    int32_t v20 = 0;
    if (call(f_002DE250, 0x204A24) == 0) {
        int32_t v22 = i32(0x3C4190);
        if ((v22 & 1) != 0) {
            v20 = v4;
            if ((v22 & 0x100) != 0) return ret(v20);
        }
        int32_t v28 = 0;
        int32_t drivers = call(f_001BC348, 0x204A58);
        if (drivers > 0) {
            if ((drivers & 1) != 0) {
                int32_t driver = call(f_001BBEE8, 0x204A80, 0);
                int32_t v46 = call_at(i32(i32(driver) + 0x1C), 0x204A94, driver);
                if (i32(v46 + 0x1E0) != 0x50) {
                    ++v28;
                } else {
                    int32_t driver2 = call(f_001BBEE8, 0x204AA8, 0);
                    int32_t v58 = call_at(i32(i32(driver2) + 0x10), 0x204ABC, driver2);
                    Num r71 = call_f_at(i32(i32(self) + 0x28), 0x204ADC, self, 0x405798 /* "value" */, Num(30.0f));
                    Num r72 = f32(v58 + 0x90);
                    if (!(r72 <= r71)) {
                        ++v28;
                    } else {
                        if (0.0f <= r72) v4 = call(f_00201638, 0x204B08, 0) == 2;
                        ++v28;
                    }
                }
                v20 = v4;
                if (v28 >= drivers) return ret(v20);
            }
            for (;;) {
                int32_t driver3 = call(f_001BBEE8, 0x204B28, v28);
                int32_t v91 = call_at(i32(i32(driver3) + 0x1C), 0x204B3C, driver3);
                int32_t v95 = v28 + 1;
                if (i32(v91 + 0x1E0) == 0x50) {
                    v4 = 0;
                    int32_t driver4 = call(f_001BBEE8, 0x204B54, v28);
                    int32_t v104 = call_at(i32(i32(driver4) + 0x10), 0x204B68, driver4);
                    Num r117 = call_f_at(i32(i32(self) + 0x28), 0x204B88, self, 0x405798 /* "value" */, Num(30.0f));
                    Num r118 = f32(v104 + 0x90);
                    v95 = v28 + 1;
                    if (r118 <= r117) {
                        int32_t v121 = v28;
                        if (0.0f <= r118) {
                            v4 = call(f_00201638, 0x204BB4, v121) == 2;
                            v95 = v28 + 1;
                        }
                    }
                }
                int32_t driver5 = call(f_001BBEE8, 0x204BC8, v95);
                int32_t v135 = call_at(i32(i32(driver5) + 0x1C), 0x204BDC, driver5);
                if (i32(v135 + 0x1E0) != 0x50) {
                    v28 += 2;
                } else {
                    v4 = 0;
                    int32_t driver6 = call(f_001BBEE8, 0x204BF4, v95);
                    int32_t v147 = call_at(i32(i32(driver6) + 0x10), 0x204C08, driver6);
                    Num r160 = call_f_at(i32(i32(self) + 0x28), 0x204C28, self, 0x405798 /* "value" */, Num(30.0f));
                    Num r161 = f32(v147 + 0x90);
                    if (!(r161 <= r160)) {
                        v28 += 2;
                    } else {
                        int32_t v164 = v95;
                        if (0.0f <= r161) v4 = call(f_00201638, 0x204C54, v164) == 2;
                        v28 += 2;
                    }
                }
                if (v28 >= drivers) break;
            }
        }
        v20 = v4;
    }
    return ret(v20);
}
DECOMP_PORT(002049E8, 0)

static void decomp_00204CA8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v7 = 0;
    int32_t drivers = call(f_001BC348, 0x204CE0);
    int32_t v19 = call(f_00176768, 0x204CE8);
    int32_t v26 = 0;
    if (i32(v19 + 0x14) == 0x100210F) {
        int32_t v27 = 0;
        if (drivers > 0) {
            if ((drivers & 1) != 0) {
                int32_t driver = call(f_001BBEE8, 0x204D20, 0);
                int32_t v40 = call_at(i32(i32(driver) + 0x1C), 0x204D34, driver);
                if (i32(v40 + 0x1E0) != 0x50) {
                    ++v27;
                } else {
                    int32_t driver2 = call(f_001BBEE8, 0x204D48, 0);
                    int32_t v52 = call_at(i32(i32(driver2) + 0x1C), 0x204D5C, driver2);
                    Num r55 = f32(v52 + 0x1BEC);
                    int32_t driver3 = call(f_001BBEE8, 0x204D68, 0);
                    int32_t v64 = call_at(i32(i32(driver3) + 0x10), 0x204D7C, driver3);
                    if (v64 == 0) {
                        ++v27;
                    } else {
                        if (i32(v64 + 4) != 1) {
                            ++v27;
                        } else {
                            if (r55 <= call_f_at(i32(i32(self) + 0x28), 0x204DB0, self, 0x405798 /* "value" */, Num(0.1f))) v7 = 1;
                            ++v27;
                        }
                    }
                }
                v26 = v7;
                if (v27 >= drivers) return ret(v26);
            }
            for (;;) {
                int32_t driver4 = call(f_001BBEE8, 0x204DD8, v27);
                int32_t v90 = call_at(i32(i32(driver4) + 0x1C), 0x204DEC, driver4);
                int32_t v94 = v27 + 1;
                if (i32(v90 + 0x1E0) == 0x50) {
                    int32_t driver5 = call(f_001BBEE8, 0x204E00, v27);
                    int32_t v103 = call_at(i32(i32(driver5) + 0x1C), 0x204E14, driver5);
                    Num r106 = f32(v103 + 0x1BEC);
                    int32_t driver6 = call(f_001BBEE8, 0x204E20, v27);
                    int32_t v115 = call_at(i32(i32(driver6) + 0x10), 0x204E34, driver6);
                    v94 = v27 + 1;
                    if (v115 != 0) {
                        v7 = 0;
                        if (i32(v115 + 4) == 1) {
                            if (r106 <= call_f_at(i32(i32(self) + 0x28), 0x204E68, self, 0x405798 /* "value" */, Num(0.1f))) v7 = 1;
                            v94 = v27 + 1;
                        }
                    }
                }
                int32_t driver7 = call(f_001BBEE8, 0x204E84, v94);
                int32_t v139 = call_at(i32(i32(driver7) + 0x1C), 0x204E98, driver7);
                if (i32(v139 + 0x1E0) != 0x50) {
                    v27 += 2;
                } else {
                    int32_t driver8 = call(f_001BBEE8, 0x204EAC, v94);
                    int32_t v151 = call_at(i32(i32(driver8) + 0x1C), 0x204EC0, driver8);
                    Num r154 = f32(v151 + 0x1BEC);
                    int32_t driver9 = call(f_001BBEE8, 0x204ECC, v94);
                    int32_t v163 = call_at(i32(i32(driver9) + 0x10), 0x204EE0, driver9);
                    if (v163 == 0) {
                        v27 += 2;
                    } else {
                        v7 = 0;
                        if (i32(v163 + 4) == 1 && r154 <= call_f_at(i32(i32(self) + 0x28), 0x204F14, self, 0x405798 /* "value" */, Num(0.1f))) v7 = 1;
                        v27 += 2;
                    }
                }
                v26 = v7;
                if (v27 >= drivers) break;
            }
        }
    }
    return ret(v26);
}
DECOMP_PORT(00204CA8, 0)

static void decomp_00204F68(void) {
    Frame frame(0xA0);
    int32_t v33;
    int32_t v106;
    int32_t v110;
    int32_t v60;
    int32_t v16 = 0;
    i32(0x3D1928) = call(f_00134DD0, 0x204FAC, 0x4057A8 /* "common.res/feats.val" */);
    call(f_003A5FD0, 0x204FC8, 0x3D18E8, 0, 0x40);
    int32_t v28 = i32(0x3D1928);
    for (;;) {
        v33 = call_at(i32(i32(v28) + 0xC), 0x204FE8, v28, v16);
        if (v33 == 0) return ret(v33);
        int32_t v42 = call_at(i32(i32(v33) + 8), 0x205004, v33);
        if (call(f_003A7648, 0x20501C, v42, 0x4057C0 /* "feat" */) != 0) {
            if (call(f_003A7648, 0x205060, v42, 0x4057C8 /* "map" */) != 0) {
                v60 = v16 + 1;
            } else {
                int32_t v80 = 0;
                int32_t v81 = call_at(i32(i32(v33) + 0x14), 0x205080, v33, 0x4057C0 /* "feat" */);
                int32_t v85 = call(f_002054F8, 0x205088, v81);
                int32_t v96 = call_at(i32(i32(v33) + 0x14), 0x2050A8, v33, 0x4057D0 /* "prize" */);
                v60 = v16 + 1;
                for (;;) {
                    int32_t v101 = i32(0x3D1928);
                    v106 = call_at(i32(i32(v101) + 0xC), 0x2050CC, v101, v80);
                    v110 = 0;
                    if (v106 == 0) break;
                    int32_t v115 = call_at(i32(i32(v106) + 8), 0x2050E8, v106);
                    if (call(f_003A7648, 0x2050F4, v115, 0x4057D0 /* "prize" */) != 0) {
                        ++v80;
                    } else {
                        int32_t v128 = call_at(i32(i32(v106) + 0x14), 0x205110, v106, 0x4057A0 /* "name" */);
                        ++v80;
                        if (call(f_003A7648, 0x20511C, v128, v96) == 0) {
                            v110 = v106;
                            break;
                        }
                    }
                }
                i32(v85 * 8 + 0x3D18EC) = v110;
            }
        } else {
            v60 = v16 + 1;
            int32_t v61 = call_at(i32(i32(v33) + 0x14), 0x20503C, v33, 0x4057A0 /* "name" */);
            i32(call(f_002054F8, 0x205044, v61) * 8 + 0x3D18E8) = v33;
        }
        v16 = v60;
        v28 = i32(0x3D1928);
    }
}
DECOMP_PORT(00204F68, kDiffNoResult)

static void decomp_00205168(void) {
    Frame frame(0x20);
    i32(0x3D18E4) = 0;
    call(f_003A5FD0, 0x205194, 0x3D18E0, 0, 4);
    call(f_00338398, 0x2051B0, 0x46656174, 1, 0x3D18E0, 4, 0);
    return tail(frame, f_00204F68);
}
DECOMP_PORT(00205168, kDiffNoResult)

static void decomp_002051C0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2051D4, 0x495168);
    Num r10 = f32(0x3F0FF4);
    f32(0x495160) = r10;
    f32(0x495164) = r10;
    return ret_f(r10, 0x490000);
}
DECOMP_PORT(002051C0, kDiffFloatRet)

static void decomp_002051F8(void) {
    const int32_t self = arg(0);
    i32(0x3D18E4) = i32(0x3D18E4) | (1 << (self & 0x1F));
    return ret(0x3D0000);
}
DECOMP_PORT(002051F8, 0)

// FeatsUnlockAllCheats
static void decomp_00205218(void) {
    i32(0x3D18E4) = -1;
    return ret(-1);
}
DECOMP_PORT(00205218, kDiffNoResult)

// FeatMarkDone
static void decomp_00205230(void) {
    const int32_t self = arg(0);
    i32(0x3D18E0) = i32(0x3D18E0) | (1 << (self & 0x1F));
    return ret(0x3D0000);
}
DECOMP_PORT_INSIDE(00205230, 0)

static void decomp_00205250(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9 = i32(self * 8 + 0x3D18EC);
    int32_t v19 = 1 << (call_at(i32(i32(v9) + 0x1C), 0x205280, v9, 0x405878 /* "hack" */) & 0x1F);
    return ret(v19 != 0x10 ? v19 : 0x18);
}
DECOMP_PORT(00205250, 0)

static void decomp_002052A8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9 = i32(self * 8 + 0x3D18EC);
    return ret(call_at(i32(i32(v9) + 0x14), 0x2052D8, v9, 0x405868 /* "friendly_name" */));
}
DECOMP_PORT(002052A8, 0)

static void decomp_002052E8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9 = i32(self * 8 + 0x3D18EC);
    return ret(call_at(i32(i32(v9) + 0x14), 0x205318, v9, 0x405858 /* "desc" */));
}
DECOMP_PORT(002052E8, 0)

static void decomp_00205328(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9 = i32(self * 8 + 0x3D18E8);
    return ret(call_at(i32(i32(v9) + 0x14), 0x205358, v9, 0x405858 /* "desc" */));
}
DECOMP_PORT(00205328, 0)

// FeatsGetCompletedUnion
static void decomp_00205368(void) {
    const int32_t self = arg(0);
    return ret(((i32(0x3D18E4) | i32(0x3D18E0)) >> (self & 0x1F)) & 1);
}
DECOMP_PORT(00205368, 0)

// FeatsTestAll
static void decomp_00205388(void) {
    Frame frame(0xA0);
    int32_t v12 = 0x3D18E8;
    int32_t v14 = 0;
    int32_t v16 = 0x405908;
    int32_t v18 = 0;
    for (;;) {
        int32_t v28 = i32(0x3D18E4);
        if ((((i32(0x3D18E4) | i32(0x3D18E0)) >> (v18 & 0x1F)) & 1) == 0) {
            int32_t v32 = call_at(i32(v16 + 4), 0x205408, i32(v12));
            int32_t v36 = i32(0x3D18E0);
            if (v32 != 0) {
                int32_t v37 = 1 << (v18 & 0x1F);
                int32_t v38 = i32(v16);
                v14 |= v37;
                i32(0x3D18E0) = v36 | v37;
                call(f_00331E48, 0x20542C, 0x4057D8 /* "Feats: Successfully completed feat "%s"!" */, v38);
            }
            v28 = i32(0x3D18E4);
        }
        int32_t v44 = v18 + 1;
        int32_t v49 = v16 + 8;
        if ((((v28 | i32(0x3D18E0)) >> (v44 & 0x1F)) & 1) == 0) {
            int32_t v53 = call_at(i32(v49 + 4), 0x205458, i32(v12 + 8));
            int32_t v57 = i32(0x3D18E0);
            if (v53 != 0) {
                int32_t v58 = 1 << (v44 & 0x1F);
                int32_t v59 = i32(v16 + 8);
                v14 |= v58;
                i32(0x3D18E0) = v57 | v58;
                call(f_00331E48, 0x20547C, 0x4057D8 /* "Feats: Successfully completed feat "%s"!" */, v59);
            }
        }
        v18 += 2;
        v12 += 0x10;
        v16 += 0x10;
        if ((uint32_t)v18 >= (uint32_t)8) return ret(v14);
    }
}
DECOMP_PORT_INSIDE(00205388, 0)

static void decomp_002054C8(void) {
    Frame frame(0x20);
    int32_t v6 = call(f_00134D60, 0x2054E0, i32(0x3D1928));
    i32(0x3D1928) = 0;
    return ret(v6);
}
DECOMP_PORT(002054C8, kDiffNoResult)

static void decomp_002054F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v13;
    if (call(f_003A7648, 0x20551C, self, i32(0x405908)) != 0) {
        int32_t v14 = i32(0x405910);
        if (call(f_003A7648, 0x205538, self, v14) != 0) {
            int32_t v19 = i32(0x405918);
            if (call(f_003A7648, 0x205550, self, v19) != 0) {
                int32_t v24 = i32(0x405920);
                if (call(f_003A7648, 0x205568, self, v24) != 0) {
                    int32_t v29 = i32(0x405928);
                    if (call(f_003A7648, 0x205580, self, v29) != 0) {
                        int32_t v34 = i32(0x405930);
                        if (call(f_003A7648, 0x205598, self, v34) != 0) {
                            int32_t v39 = i32(0x405938);
                            if (call(f_003A7648, 0x2055B0, self, v39) != 0) {
                                int32_t v44 = i32(0x405940);
                                if (call(f_003A7648, 0x2055C8, self, v44) != 0) {
                                    call(f_00331DF0, 0x2055E4, 0x405830 /* "feat: There is no feat called "%s"" */, self);
                                    v13 = -1;
                                } else {
                                    v13 = 7;
                                }
                            } else {
                                v13 = 6;
                            }
                        } else {
                            v13 = 5;
                        }
                    } else {
                        v13 = 4;
                    }
                } else {
                    v13 = 3;
                }
            } else {
                v13 = 2;
            }
        } else {
            v13 = 1;
        }
    } else {
        v13 = 0;
    }
    return ret(v13);
}
DECOMP_PORT(002054F8, 0)

static void decomp_00205600(void) {
    Frame frame(0x20);
    int32_t v6 = call(f_00134D60, 0x205618, i32(0x3D1928));
    i32(0x3D1928) = 0;
    return ret(v6);
}
DECOMP_PORT(00205600, 0)

static void decomp_00205630(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    int32_t v23;
    int32_t v10 = 0;
    for (;;) {
        int32_t v14 = i32(0x3D1928);
        v19 = call_at(i32(i32(v14) + 0xC), 0x205674, v14, v10);
        v23 = 0;
        if (v19 == 0) break;
        int32_t v28 = call_at(i32(i32(v19) + 8), 0x205690, v19);
        if (call(f_003A7648, 0x20569C, v28, self) != 0) {
            ++v10;
        } else {
            int32_t v42 = call_at(i32(i32(v19) + 0x14), 0x2056BC, v19, 0x4057A0 /* "name" */);
            ++v10;
            if (call(f_003A7648, 0x2056C8, v42, b) == 0) {
                v23 = v19;
                break;
            }
        }
    }
    return ret(v23);
}
DECOMP_PORT(00205630, 0)

static void decomp_002056F8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v25;
    if (call(f_002DE250, 0x20570C) == 0) {
        v25 = 0;
    } else {
        i32(frame.sp) = 0;
        call(f_002040E0, 0x205720, frame.sp);
        int32_t v20 = call_at(i32(i32(self) + 0x20), 0x20573C, self, 0x405798 /* "value" */, 0xF);
        v25 = i32(frame.sp) >= v20;
    }
    return ret(v25);
}
DECOMP_PORT(002056F8, 0)

static void decomp_00205758(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    Num r64;
    Num r65;
    int32_t v128;
    int32_t v7;
    int32_t driver3;
    Num r141;
    int32_t v14;
    int32_t v78;
    Num r142;
    int32_t v82;
    int32_t driver4;
    int32_t v21;
    int32_t v22;
    int32_t drivers;
    int32_t v91;
    int32_t driver;
    int32_t v39;
    Num r104;
    Num r105;
    int32_t driver2;
    int32_t driver5;
    int32_t v51;
    int32_t v116;
    int32_t driver6;
    v7 = 0;
    v14 = call(f_00176768, 0x20578C);
    v21 = 0;
    if (i32(v14 + 0x14) == 0x880421A) {
        v22 = 0;
        drivers = call(f_001BC348, 0x2057A8);
        if (drivers > 0) {
            if ((drivers & 1) != 0) {
                driver = call(f_001BBEE8, 0x2057CC, 0);
                v39 = call_at(i32(i32(driver) + 0x1C), 0x2057E0, driver);
                if (i32(v39 + 0x1E0) == 0x50) {
                    ++v22;
                } else {
                    driver2 = call(f_001BBEE8, 0x2057F4, 0);
                    v51 = call_at(i32(i32(driver2) + 0x10), 0x205808, driver2);
                    if (v51 != 0) {
                        r64 = call_f_at(i32(i32(self) + 0x28), 0x20582C, self, 0x405798 /* "value" */, Num(10.0f));
                        r65 = f32(v51 + 0x90);
                        if (!(r65 < r64)) {
                            ++v22;
                            goto L205854;
                        }
                        if (0.0f <= r65) v7 = 1;
                    }
                    ++v22;
                }
L205854:
                v21 = v7;
                if (v22 >= drivers) return ret(v21);
            }
            for (;;) {
                driver3 = call(f_001BBEE8, 0x205868, v22);
                v78 = call_at(i32(i32(driver3) + 0x1C), 0x20587C, driver3);
                v82 = v22 + 1;
                if (i32(v78 + 0x1E0) != 0x50) {
                    driver4 = call(f_001BBEE8, 0x205890, v22);
                    v91 = call_at(i32(i32(driver4) + 0x10), 0x2058A4, driver4);
                    if (v91 != 0) {
                        v7 = 0;
                        r104 = call_f_at(i32(i32(self) + 0x28), 0x2058CC, self, 0x405798 /* "value" */, Num(10.0f));
                        r105 = f32(v91 + 0x90);
                        v82 = v22 + 1;
                        if (!(r105 < r104)) goto L2058F4;
                        if (0.0f <= r105) {
                            v7 = 1;
                            goto L2058F4;
                        }
                    }
                    v82 = v22 + 1;
                }
L2058F4:
                driver5 = call(f_001BBEE8, 0x2058FC, v82);
                v116 = call_at(i32(i32(driver5) + 0x1C), 0x205910, driver5);
                if (i32(v116 + 0x1E0) == 0x50) {
                    v22 += 2;
                } else {
                    driver6 = call(f_001BBEE8, 0x205924, v82);
                    v128 = call_at(i32(i32(driver6) + 0x10), 0x205938, driver6);
                    if (v128 != 0) {
                        v7 = 0;
                        r141 = call_f_at(i32(i32(self) + 0x28), 0x205960, self, 0x405798 /* "value" */, Num(10.0f));
                        r142 = f32(v128 + 0x90);
                        if (!(r142 < r141)) {
                            v22 += 2;
                            goto L205988;
                        }
                        if (0.0f <= r142) v7 = 1;
                    }
                    v22 += 2;
                }
L205988:
                if (v22 >= drivers) break;
            }
        }
        v21 = v7;
    }
    return ret(v21);
}
DECOMP_PORT(00205758, 0)

static void decomp_002059C8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v33;
    if (call(f_002DE250, 0x2059E0) == 0) {
        v33 = 0;
    } else {
        int32_t v10 = call(f_002E0C80, 0x2059F0);
        int32_t v14 = call(f_002E03C8, 0x2059F8);
        int32_t v18 = call(f_00201728, 0x205A00, v14);
        v33 = 1;
        if (v10 + v18 < call_at(i32(i32(self) + 0x20), 0x205A20, self, 0x405798 /* "value" */, 0x64)) v33 = 0;
    }
    return ret(v33);
}
DECOMP_PORT(002059C8, 0)

static void decomp_00205A48(void) {
    return ret(0);
}
DECOMP_PORT(00205A48, 0)

static void decomp_00205A50(void) {
    return ret(0);
}
DECOMP_PORT(00205A50, 0)
