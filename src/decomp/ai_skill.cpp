// Race AI: difficulty, speed factors, catch-up (catchup.val) and track exceptions.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_001120D8(void), f_00118BB0(void), f_00119290(void), f_00125388(void), f_00125558(void), f_0012A550(void), f_0012A608(void);
void f_0012DC30(void), f_0012E870(void), f_0012F3C8(void), f_0012F470(void), f_00134D60(void), f_00134DD0(void), f_001385F8(void);
void f_00138D58(void), f_0015DA50(void), f_0015E278(void), f_0015E528(void), f_0015E778(void), f_0015EA98(void), f_0015ED10(void);
void f_0015F4D8(void), f_0015FFF0(void), f_00160018(void), f_001602E8(void), f_00160658(void), f_001741C0(void), f_00174238(void);
void f_00176798(void), f_00179920(void), f_00179A08(void), f_0018A990(void), f_001B0AC8(void), f_001B1200(void), f_001B1240(void);
void f_001B12A0(void), f_001B1358(void), f_001BBED0(void), f_001BC138(void), f_001BC2F8(void), f_001BC348(void), f_00211150(void);
void f_00211160(void), f_00213238(void), f_002DE250(void), f_002E03D0(void), f_002E2BF8(void), f_00331DF0(void), f_00331E48(void);
void f_003A3CC8(void), f_003A6130(void), f_003A70E0(void), f_003A72D8(void), f_003A738C(void), f_003A778C(void);
}

using namespace decomp_lang;

static void decomp_0015D9A0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x15D9B4, 0x446FA8);
    Num r10 = f32(0x3F0FF4);
    i32(0x446FA4) = (int32_t)0xFFFF0000u;
    f32(0x446F9C) = r10;
    i32(0x446F80) = 0x7F000000;
    f32(0x446FA0) = r10;
    i32(0x446F8C) = 0x7B;
    i32(0x446F88) = 0;
    i32(0x446F98) = 0;
    i32(0x446F90) = 0;
    i32(0x446F94) = 0;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(0015D9A0, kDiffFloatRet)

static void decomp_0015DA10(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015DA10, kDiffNoResult)

static void decomp_0015DA18(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015DA18, kDiffNoResult)

static void decomp_0015DA20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015DA20, kDiffNoResult)

static void decomp_0015DA28(void) {
    return ret(0);
}
DECOMP_PORT(0015DA28, 0)

static void decomp_0015DA30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015DA30, 0)

static void decomp_0015DA38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015DA38, kDiffNoResult)

static void decomp_0015DA40(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015DA40, kDiffNoResult)

static void decomp_0015DA48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015DA48, kDiffNoResult)

static void decomp_0015DA50(void) {
    Frame frame(0x20);
    int32_t v33;
    int32_t ranked = call(f_001BC2F8, 0x15DA68, 0);
    int32_t contest_car = call(f_001BBED0, 0x15DA70, ranked);
    int32_t v17 = call_at(i32(i32(contest_car) + 0x10), 0x15DA84, contest_car);
    int32_t v23 = i32(0x3CD75C);
    f32(0x3CD750) = 1.0f;
    if ((uint32_t)v23 >= (uint32_t)5) return tail(frame, f_00331DF0, 0x3F6478 /* "unrecognized power factor state." */, v17, 0x3D0000);
    if (v23 == 1) {
        v33 = 0x3CD748;
        if (i32(v17 + 0x50) == 0) {
            i32(0x3CD75C) = 2;
            v33 = 0x3CD748;
        }
        i32(v33 + 0x18) = 0;
    } else {
        if (v23 == 2) {
            if (f32(v17 + 8) < 1.0f) {
                i32(0x3CD75C) = 3;
                i32(0x3CD760) = v17;
                i32(0x3CD758) = i32(v17);
            }
            v33 = 0x3CD748;
            f32(0x3CD750) = f32(0x3CD748) * f32(0x3CD74C);
        } else if (v23 == 3) {
            v33 = 4;
            if (i32(v17) != i32(0x3CD758)) {
                i32(0x3CD75C) = v33;
            } else {
                v33 = i32(0x3CD760);
                Num r52 = f32(0x3CD748) * f32(0x3CD74C);
                f32(0x3CD750) = r52 + (1.0f - r52) * max(0.0f, min(f32(v33 + 8) / f32(0x3CD754), 1.0f));
            }
        } else if (v23 == 4) {
            int32_t v39 = i32(v17 + 0x50);
            v33 = 1;
            if (v39 == 1) {
                v33 = 0x3CD748;
                i32(0x3CD75C) = v39;
            }
        } else {
            v33 = call(f_00176798, 0x15DACC);
            if (v33 == 2) {
                v33 = 1;
                i32(0x3CD75C) = 1;
            }
        }
    }
    return ret(v33);
}
DECOMP_PORT(0015DA50, kDiffNoResult)

static void decomp_0015DC00(void) {
    Frame frame(0x80);
    Num r51;
    f32(0x3CD74C) = 1.0f;
    int32_t slot = call(f_00179920, 0x15DC44, 0);
    int32_t v20 = (uint32_t)slot < (uint32_t)0x14;
    if (v20 != 0) {
        call(f_00179A08, 0x15DC5C, slot);
        int32_t i = 0;
        for (;;) {
            v20 = call(f_00179A08, 0x15DC80, i);
            int32_t v35 = v20;
            if (v35 == 0) break;
            ++i;
            if (i32(v35 + 0xC) == 0x41434152) {
                Num r41 = call_f(f_0018A990, 0x15DCA0);
                Num r46 = call_f(f_0018A990, 0x15DCAC);
                call(f_00138D58, 0x15DCBC, 0x3F64E8 /* "power_factor_hp_effect" */, Num(1.0f));
                v20 = result();
                r51 = result_f();
                f32(0x3CD74C) = (r41 / r46 - 1.0f) * r51 + 1.0f;
                break;
            }
        }
    }
    return ret(v20);
}
DECOMP_PORT(0015DC00, kDiffNoResult)

static void decomp_0015DCF8(void) {
    return tail(f_0015DA50);
}
DECOMP_PORT(0015DCF8, kDiffNoResult)

static void decomp_0015DD00(void) {
    Frame frame(0x10);
    call(f_00119290, 0x15DD14, 0x446FB8);
    Num r10 = f32(0x3F0FF4);
    f32(0x446FB0) = r10;
    f32(0x446FB4) = r10;
    return ret_f(r10, 0x440000);
}
DECOMP_PORT(0015DD00, kDiffFloatRet)

static void decomp_0015DD38(void) {
    return ret_f(f32(0x3CD750), 0x3D0000);
}
DECOMP_PORT(0015DD38, kDiffFloatRet | kDiffNoResult)

static void decomp_0015DD48(void) {
    i32(0x3CD75C) = 0;
    f32(0x3CD750) = f32(0x3CD748);
    return ret(0x3CD748);
}
DECOMP_PORT(0015DD48, kDiffNoResult)

static void decomp_0015DD60(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015DD60, 0)

static void decomp_0015DD68(void) {
    Frame frame(0x30);
    Num r24;
    int32_t v22;
    f32(0x3CD748) = call_f(f_00138D58, 0x15DD94, 0x3F64B8 /* "start_power_factor" */, Num(1.0f));
    call(f_00138D58, 0x15DDBC, 0x3F64D0 /* "power_fade_interval" */, Num(0.01f));
    v22 = result();
    r24 = result_f();
    f32(0x3CD750) = 1.0f;
    f32(0x3CD754) = max(r24, 0.01f);
    return ret(v22);
}
DECOMP_PORT(0015DD68, kDiffNoResult)

static void decomp_0015DDE0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v193
    int32_t v28;
    if (b == 0) return;
    int32_t v14 = 0;
    for (;;) {
        int32_t v21 = call_at(i32(i32(b) + 0x58), 0x15E060, b, v14);
        if (v21 == 0) {
            if (v14 == 1) {
                v28 = 0x3F6618;
            } else {
                v28 = 0x3F6610;
            }
            return tail(frame, f_00331E48, 0x3F65F0 /* "ai: track has %d ai-exception%s" */, v14, v28);
        }
        int32_t v47 = call_at(i32(i32(v21) + 8), 0x15DE2C, v21);
        if (call(f_003A72D8, 0x15DE3C, v47, 0x3F6590 /* "exception" */) != 0) {
            ++v14;
        } else {
            int32_t v60 = call(f_0012E870, 0x15DE58, 0x2C, 0x3F65A0 /* "AIException" */);
            Num r72 = call_f_at(i32(i32(v21) + 0x24), 0x15DE74, v21, 0x3F65B0 /* "on_lon" */);
            int32_t v73 = i32(v21);
            f32(v60) = r72;
            Num r81 = call_f_at(i32(v73 + 0x24), 0x15DE90, v21, 0x3F65B8 /* "off_lon" */);
            Num r84 = f32(self + 4);
            int32_t v86 = i32(i32(v21) + 0x28);
            f32(v60 + 4) = r81;
            Num r91 = call_f_at(v86, 0x15DEB0, v21, 0x3F65C0 /* "on_t" */, r84);
            Num r94 = f32(self + 8);
            int32_t v96 = i32(i32(v21) + 0x28);
            f32(v60 + 8) = r91;
            Num r101 = call_f_at(v96, 0x15DED0, v21, 0x3F65C8 /* "moveout" */, r94);
            Num r104 = f32(self + 0xC);
            int32_t v106 = i32(i32(v21) + 0x28);
            f32(v60 + 0xC) = r101;
            Num r111 = call_f_at(v106, 0x15DEF0, v21, 0x3F65D0 /* "passout" */, r104);
            Num r114 = f32(self + 0x10);
            int32_t v116 = i32(i32(v21) + 0x28);
            f32(v60 + 0x10) = r111;
            Num r121 = call_f_at(v116, 0x15DF10, v21, 0x3F65D8 /* "width" */, r114);
            Num r124 = f32(self + 0x14);
            int32_t v126 = i32(i32(v21) + 0x28);
            f32(v60 + 0x14) = r121;
            Num r131 = call_f_at(v126, 0x15DF30, v21, 0x3F6560 /* "push_sensitivity" */, r124);
            Num r134 = f32(self + 0x18);
            int32_t v136 = i32(i32(v21) + 0x28);
            f32(v60 + 0x18) = r131;
            Num r141 = call_f_at(v136, 0x15DF50, v21, 0x3F6578 /* "rightwall" */, r134);
            Num r144 = f32(self + 0x1C);
            int32_t v146 = i32(i32(v21) + 0x28);
            f32(v60 + 0x1C) = r141;
            Num r151 = call_f_at(v146, 0x15DF70, v21, 0x3F65E0 /* "lookahead_f" */, r144);
            Num r154 = f32(self + 0x20);
            int32_t v156 = i32(i32(v21) + 0x28);
            f32(v60 + 0x20) = r151;
            Num r161 = call_f_at(v156, 0x15DF90, v21, 0x3F6588 /* "checks" */, r154);
            Num r162 = f32(v60);
            Num r163 = f32(v60 + 4);
            int32_t v164 = i32(self);
            f32(v60 + 0x24) = r161;
            i32(v60 + 0x28) = v164;
            i32(self) = v60;
            if (r163 < r162) {
                int32_t v168 = call(f_0012E870, 0x15DFBC, 0x2C, 0x3F65A0 /* "AIException" */);
                int32_t v171 = i32(self);
                uint64_t v173 = u64(v60 + 8);
                uint64_t v174 = u64(v60 + 0x10);
                uint64_t v175 = u64(v60 + 0x18);
                u64(v168) = u64(v60);
                u64(v168 + 8) = v173;
                u64(v168 + 0x10) = v174;
                u64(v168 + 0x18) = v175;
                int32_t v177 = i32(v60 + 0x28);
                u64(v168 + 0x20) = u64(v60 + 0x20);
                i32(v168 + 0x28) = v177;
                f32(v60 + 4) = 10000.0f;
                i32(v168 + 0x28) = v171;
                f32(v168 + 8) = 0.1f;
                i32(self) = v168;
                i32(v168) = 0;
            }
            ++v14;
        }
    }
}
DECOMP_PORT(0015DDE0, kDiffNoResult)

static void decomp_0015E0E0(void) {
    Frame frame(0x30);
    int32_t v14 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) {
        for (;;) {
            i32(self) = i32(v7 + 0x28);
            call(f_0012DC30, 0x15E10C, v7);
            v14 = i32(self);
            v7 = v14;
            if (v14 == 0) break;
        }
    }
    if ((b & 1) == 0) return ret(v14);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0015E0E0, kDiffNoResult)

static void decomp_0015E148(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x15E15C, 0x446FC0));
}
DECOMP_PORT(0015E148, 0)

static void decomp_0015E168(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v1 = i32(self);
    if (v1 != 0) {
        Num r2 = f32(v1);
        for (;;) {
            if (r2 <= x0 && x0 <= f32(v1 + 4)) return ret(v1 + 8);
            v1 = i32(v1 + 0x28);
            if (v1 == 0) break;
            r2 = f32(v1);
        }
    }
    return ret(self + 4);
}
DECOMP_PORT(0015E168, 0)

static void decomp_0015E1C0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    f32(self + 0xC) = call_f(f_00138D58, 0x15E1EC, 0x3F6540 /* "pushpass_factor" */, Num(1.0f));
    f32(self + 8) = call_f(f_00138D58, 0x15E200, 0x3F6550 /* "moveout_factor" */, Num(1.0f));
    f32(self + 0x14) = call_f(f_00138D58, 0x15E214, 0x3F6560 /* "push_sensitivity" */, Num(1.0f));
    f32(self + 0x18) = call_f(f_00138D58, 0x15E228, 0x3F6578 /* "rightwall" */, Num(0.0f));
    Num r39 = call_f(f_00138D58, 0x15E240, 0x3F6588 /* "checks" */, Num(10.0f));
    f32(self + 0x1C) = 1.0f;
    f32(self + 0x10) = 1.0f;
    f32(self + 0x20) = r39;
    f32(self + 4) = 3.0f;
    i32(self) = 0;
    return ret(self);
}
DECOMP_PORT(0015E1C0, kDiffNoResult)

static void decomp_0015E278(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v13 = call_at(i32(i32(self) + 0xC), 0x15E29C, self, b, c);
    if (v13 != 0) return ret(v13);
    return tail(frame, f_00331DF0, 0x3F6658 /* "AI: Warning: table "%s" has no element "%s"" */, c, b);
}
DECOMP_PORT(0015E278, 0)

static void decomp_0015E2D8(void) {
    Frame frame(0x70);
    const Num x1 = arg_f(1);
    Num r70;
    Num r75;
    int32_t v17;
    Num r20;
    Num r88;
    int32_t v27;
    Num r99;
    int32_t v109;
    Num r56;
    Num r60;
    v17 = call(f_001B1358, 0x15E318, 0x446FDC);
    r20 = f32(0x447000);
    v27 = call(f_001B12A0, 0x15E32C, v17, 0);
    if (v27 == 0 || i32(v27 + 0x18) == -1) {
        v27 = call(f_001B12A0, 0x15E350, v17, 1);
        if (v27 == 0 || i32(v27 + 0x18) == -1) {
            v27 = call(f_001B12A0, 0x15E370, v17, 2);
            if (v27 == 0 || i32(v27 + 0x18) == -1) {
                v27 = call(f_001B12A0, 0x15E390, v17, 3);
                if (v27 == 0 || i32(v27 + 0x18) == -1) {
                    v27 = call(f_001B12A0, 0x15E3B0, v17, 4);
                    if (v27 == 0) goto L15E4F0;
                }
            }
        }
    }
    if (v27 != 0 && i32(v27 + 0x18) != -1) {
        r56 = r20;
        if (call(f_002DE250, 0x15E3D8) != 0) {
            r75 = to_float(i32(v27 + 0x18));
            if (r75 < 2.0f) {
                r88 = (r20 + f32(0x446FFC) * ((2.0f - r75) / x1)) * 0.985f;
                if (r20 < r88) r20 = r88;
            }
        } else {
            r60 = f32(v27 + 0x1C);
            if (abs(r60 - -1.0f) <= 1.1920929e-07f) {
                r70 = r56 - r20;
                goto L15E49C;
            }
            if (!(1.0f < r60)) {
                r70 = r56 - r20;
                goto L15E49C;
            }
            r20 *= r60;
        }
        r70 = r56 - r20;
L15E49C:
        if (!(abs(r70) <= 1.1920929e-07f)) {
            r99 = r20;
            if (call(f_002DE250, 0x15E4D0) == 0) {
                call(f_001B1240, 0x15E4F0, v17, r99);
            } else {
                call(f_002E03D0, 0x15E4E0, r20);
            }
        }
    }
L15E4F0:
    v109 = call(f_001B0AC8, 0x15E4F8, v17);
    i32(0x446FD8) = 0;
    return ret(v109);
}
DECOMP_PORT(0015E2D8, 0)

static void decomp_0015E528(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v26 = call_at(i32(i32(b) + 0xC), 0x15E580, b, 0x3F6750 /* "easy_skill_range" */, c);
    int32_t v30 = v26;
    if (v26 != 0) {
        call(f_0015F4D8, 0x15E5A4, frame.sp + 0x50, frame.sp + 0x54, i32(c + 0x28));
        int32_t v39 = i32(frame.sp + 0x50);
        Num r41 = f32(frame.sp + 0x54);
        int32_t v45 = i32(0x3F66C8);
        u64(frame.sp + 0x40) = u64(0x3F66C0);
        i32(frame.sp + 0x48) = v45;
        int32_t v51 = i32(b);
        call(f_003A778C, 0x15E5EC, frame.sp, i32(frame.sp + v39 * 4 + 0x40));
        call(f_003A738C, 0x15E5F8, frame.sp, 0x3F66E0 /* "skill_range" */);
        Num r66 = call_f_at(i32(v51 + 0x24), 0x15E608, b, frame.sp);
        int32_t v70 = i32(0x3F66C8);
        u64(frame.sp + 0x40) = u64(0x3F66C0);
        i32(frame.sp + 0x48) = v70;
        int32_t v74 = i32(b);
        call(f_003A778C, 0x15E644, frame.sp + 0x20, i32(frame.sp + v39 * 4 + 0x44));
        call(f_003A738C, 0x15E650, frame.sp + 0x20, 0x3F66E0 /* "skill_range" */);
        Num r91 = call_f_at(i32(v74 + 0x24), 0x15E660, b, frame.sp + 0x20);
        int32_t v93 = i32(frame.sp + 0x50);
        Num r94 = f32(frame.sp + 0x54);
        int32_t v96 = i32(b);
        f32(self) = r66 + (r91 - r66) * r41;
        int32_t v105 = i32(0x3F66C8);
        u64(frame.sp + 0x40) = u64(0x3F66C0);
        i32(frame.sp + 0x48) = v105;
        call(f_003A778C, 0x15E6B4, frame.sp, i32(frame.sp + v93 * 4 + 0x40));
        call(f_003A738C, 0x15E6C0, frame.sp, 0x3F66D0 /* "speed_factor" */);
        Num r121 = call_f_at(i32(v96 + 0x24), 0x15E6D0, b, frame.sp);
        int32_t v125 = i32(0x3F66C8);
        u64(frame.sp + 0x40) = u64(0x3F66C0);
        i32(frame.sp + 0x48) = v125;
        int32_t v129 = i32(b);
        call(f_003A778C, 0x15E70C, frame.sp + 0x20, i32(frame.sp + v93 * 4 + 0x44));
        call(f_003A738C, 0x15E718, frame.sp + 0x20, 0x3F66D0 /* "speed_factor" */);
        f32(self + 4) = r121 + (call_f_at(i32(v129 + 0x24), 0x15E728, b, frame.sp + 0x20) - r121) * r94;
        v30 = v26;
    }
    return ret(v30);
}
DECOMP_PORT(0015E528, 0)

static void decomp_0015E778(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v92;
    int32_t v94;
    Num r207;
    Num r21 = 0.0f;
    int32_t v23 = i32(self);
    int32_t v26 = i32(0x3F66C8);
    u64(frame.sp + 0x20) = u64(0x3F66C0);
    i32(frame.sp + 0x28) = v26;
    call(f_003A778C, 0x15E7EC, frame.sp, i32(frame.sp + 0x20));
    call(f_003A738C, 0x15E7F8, frame.sp, b);
    if (call_at(i32(v23 + 0xC), 0x15E808, self, frame.sp) != 0) {
        v94 = frame.sp + 0x80;
    } else {
        int32_t v48 = i32(0x3F66C8);
        u64(frame.sp + 0x20) = u64(0x3F66C0);
        i32(frame.sp + 0x28) = v48;
        int32_t v51 = i32(self);
        call(f_003A778C, 0x15E83C, frame.sp, i32(frame.sp + 0x24));
        call(f_003A738C, 0x15E848, frame.sp, b);
        if (call_at(i32(v51 + 0xC), 0x15E858, self, frame.sp) != 0) {
            v94 = frame.sp + 0x80;
        } else {
            int32_t v71 = i32(0x3F66C8);
            u64(frame.sp + 0x20) = u64(0x3F66C0);
            i32(frame.sp + 0x28) = v71;
            int32_t v74 = i32(self);
            call(f_003A778C, 0x15E88C, frame.sp, i32(frame.sp + 0x28));
            call(f_003A738C, 0x15E898, frame.sp, b);
            if (call_at(i32(v74 + 0xC), 0x15E8A8, self, frame.sp) == 0) {
                v92 = 0;
                return ret_f(r21, v92);
            }
            v94 = frame.sp + 0x80;
        }
    }
    call(f_0015F4D8, 0x15E8D0, v94, frame.sp + 0x84, i32(d + 0x28));
    int32_t v104 = i32(0x3F66C8);
    u64(frame.sp + 0x20) = u64(0x3F66C0);
    i32(frame.sp + 0x28) = v104;
    call(f_003A778C, 0x15E8FC, frame.sp, i32(frame.sp + 0x20));
    call(f_003A738C, 0x15E908, frame.sp, b);
    call(f_0015E278, 0x15E918, self, frame.sp, c);
    int32_t v123 = i32(0x3F66C8);
    u64(frame.sp + 0x20) = u64(0x3F66C0);
    i32(frame.sp + 0x28) = v123;
    call(f_003A778C, 0x15E940, frame.sp, i32(frame.sp + 0x24));
    call(f_003A738C, 0x15E94C, frame.sp, b);
    call(f_0015E278, 0x15E95C, self, frame.sp, c);
    int32_t v142 = i32(0x3F66C8);
    u64(frame.sp + 0x20) = u64(0x3F66C0);
    i32(frame.sp + 0x28) = v142;
    call(f_003A778C, 0x15E984, frame.sp, i32(frame.sp + 0x28));
    call(f_003A738C, 0x15E990, frame.sp, b);
    call(f_0015E278, 0x15E9A0, self, frame.sp, c);
    int32_t v159 = i32(frame.sp + 0x80);
    Num r160 = f32(frame.sp + 0x84);
    int32_t v164 = i32(0x3F66C8);
    u64(frame.sp + 0x70) = u64(0x3F66C0);
    i32(frame.sp + 0x78) = v164;
    int32_t v168 = i32(self);
    call(f_003A778C, 0x15E9DC, frame.sp + 0x30, i32(frame.sp + v159 * 4 + 0x70));
    call(f_003A738C, 0x15E9E8, frame.sp + 0x30, b);
    Num r183 = call_f_at(i32(v168 + 0x24), 0x15E9F8, self, frame.sp + 0x30);
    int32_t v187 = i32(0x3F66C8);
    u64(frame.sp + 0x70) = u64(0x3F66C0);
    i32(frame.sp + 0x78) = v187;
    int32_t v191 = i32(self);
    call(f_003A778C, 0x15EA34, frame.sp + 0x50, i32(frame.sp + v159 * 4 + 0x74));
    call(f_003A738C, 0x15EA40, frame.sp + 0x50, b);
    call_at(i32(v191 + 0x24), 0x15EA50, self, frame.sp + 0x50);
    v92 = result();
    r207 = result_f();
    r21 = r183 + (r207 - r183) * r160;
    return ret_f(r21, v92);
}
DECOMP_PORT(0015E778, kDiffFloatRet | kDiffNoResult)

static void decomp_0015EA98(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v136;
    Num r74;
    int32_t v75;
    int32_t v16;
    int32_t v21;
    Num r149;
    int32_t v25;
    int32_t v152;
    Num r158;
    int32_t v33;
    Num r45;
    int32_t v46;
    int32_t v115;
    int32_t v54;
    int32_t v62;
    v16 = call(f_00125388, 0x15EAD0, i32(b + 0x40));
    v21 = call(f_00125558, 0x15EADC, i32(v16 + 4));
    v25 = i32(v16 + 0x20);
    v33 = call_at(i32(i32(v25) + 0xC), 0x15EB00, v25, 0x3F66D0 /* "speed_factor" */);
    if (v33 == 0) {
        v54 = i32(v21 + 0x80);
    } else {
        r45 = call_f_at(i32(i32(v25) + 0x24), 0x15EB20, v25, 0x3F66E0 /* "skill_range" */);
        v46 = i32(v25);
        f32(self) = r45;
        f32(self + 4) = call_f_at(i32(v46 + 0x24), 0x15EB38, v25, 0x3F66D0 /* "speed_factor" */);
        if (v33 != 0) goto L15EC80;
        v54 = i32(v21 + 0x80);
    }
    v62 = call_at(i32(i32(v54) + 0xC), 0x15EB60, v54, 0x3F66D0 /* "speed_factor" */);
    if (v62 != 0) {
        r74 = call_f_at(i32(i32(v54) + 0x24), 0x15EB80, v54, 0x3F66E0 /* "skill_range" */);
        v75 = i32(v54);
        f32(self) = r74;
        f32(self + 4) = call_f_at(i32(v75 + 0x24), 0x15EB98, v54, 0x3F66D0 /* "speed_factor" */);
        if (v62 != 0) goto L15EC80;
    }
    if (call(f_002DE250, 0x15EBA8) == 0) {
        if (call(f_0015E528, 0x15EBF8, self, i32(v16 + 0x20), b, 0x3F67F8 /* "Contest Table" */) == 0 && call(f_0015E528, 0x15EC10, self, i32(v21 + 0x80), b, 0x3F6808 /* "Eve Table" */) == 0) {
            v115 = call(f_001120D8, 0x15EC24, 0x3F6850 /* "Skill" */, 1);
            if (v115 == 0 || call(f_0015E528, 0x15EC40, self, v115, b, 0x3F6858 /* "Track Table" */) == 0) {
                f32(self) = 0.05f;
                f32(self + 4) = 1.5f;
                call(f_00331E48, 0x15EC70, 0x3F6868 /* "skill: !! !! no skill for this contest !! !!" */);
            }
        }
    } else {
        call(f_00331E48, 0x15EBB8, 0x3F6818 /* "skill: CAREER !!VERY BAD!! no skill for this contest!" */);
        f32(self + 4) = 0.2f;
        f32(self) = 0.1f;
    }
L15EC80:
    v136 = call(f_002DE250, 0x15EC88);
    if (v136 == 0) {
        r149 = call_f(f_0015E778, 0x15ECB0, i32(v16 + 0x20), 0x3F6898 /* "srd" */, 0x3F67F8 /* "Contest Table" */, b);
        v152 = i32(v16 + 0x20);
        f32(self) = f32(self) + r149;
        call(f_0015E778, 0x15ECD4, v152, 0x3F68A0 /* "sfd" */, 0x3F67F8 /* "Contest Table" */, b);
        v136 = result();
        r158 = result_f();
        f32(self + 4) = f32(self + 4) + r158;
    }
    return ret(v136);
}
DECOMP_PORT_INSIDE(0015EA98, kDiffNoResult)

static void decomp_0015ED10(void) {
    Frame frame(0xC70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v20;
    uint64_t v35;
    uint64_t v40;
    int32_t v51;
    Num r54;
    int32_t v62;
    int32_t i;
    int32_t v65;
    int32_t v69;
    int32_t v72;
    Num r82;
    Num r83;
    int32_t v84;
    int32_t v90;
    int32_t v91;
    int32_t v93;
    int32_t v96;
    int32_t v102;
    int32_t v110;
    int32_t v111;
    int32_t j;
    int32_t v130;
    int32_t v132;
    int32_t v135;
    int32_t v141;
    int32_t k;
    Num r160;
    Num r161;
    Num r162;
    int32_t v167;
    int32_t m;
    int32_t v189;
    int32_t v195;
    int32_t v197;
    int32_t n;
    Num r208;
    Num r209;
    int32_t v214;
    int32_t v227;
    Num r229;
    int32_t v231;
    int32_t v232;
    int32_t v233;
    int32_t v234;
    Num r237;
    Num r239;
    i32(frame.sp + 0xBB0) = b;
    v16 = call(f_00211150, 0x15ED4C);
    v20 = call(f_001385F8, 0x15ED54);
    call(f_00211160, 0x15ED5C);
    if (self != 0) {
        v35 = call_wide(f_003A3CC8, 0x15ED84, Num(f32(self + 4)));
        v40 = call_wide(f_003A3CC8, 0x15ED90, Num(f32(self)));
        call(f_00331E48, 0x15EDA0, 0x3F68C0 /* "skill: override %.2f/%.2f" */, v35, v40);
        u64(frame.sp) = u64(self);
    } else {
        call(f_0015EA98, 0x15ED70, frame.sp, v16);
    }
    v51 = call(f_00118BB0, 0x15EDB8, 0x104);
    if (v51 == 0) {
        call(f_00331E48, 0x15EDD0, 0x3F6688 /* "AI: Warning: No ghost data." */);
        r54 = 60.0f;
    } else {
        r54 = f32(v51 + 0x164);
    }
    v62 = i32(v16 + 0x40);
    i = 0;
    f32(0x3CD864) = r54;
    v65 = call(f_00125388, 0x15EDF0, v62);
    v69 = call(f_00125558, 0x15EDF8, i32(v65 + 4));
    v72 = i32(v69 + 0x80);
    r82 = call_f_at(i32(i32(v72) + 0x28), 0x15EE18, v72, 0x3F68A8 /* "rtt_speed_factor" */, Num(1.0f));
    r83 = f32(frame.sp + 4);
    f32(0x3CD868) = r82;
    f32(0xA1000) = r83;
    v84 = call(f_0012A550, 0x15EE28);
    if (v84 <= 0) {
        v90 = frame.sp + 0x5B0;
        v91 = v20 - 1;
        v102 = 0;
    } else {
        v90 = frame.sp + 0x5B0;
        v91 = v20 - 1;
        for (;;) {
            v93 = call(f_0012A608, 0x15EE48, i);
            v96 = i * 8;
            ++i;
            i32(frame.sp + v96 + 0x10) = i32(v93 + 4);
            i32(frame.sp + v96 + 0x14) = i32(v93 + 0x48);
            if (i >= v84) {
                v102 = 0;
                break;
            }
        }
    }
    if (v20 > 0) {
        for (;;) {
            v110 = v102 * 0xC;
            v111 = i32(frame.sp + 0xBB0);
            i32(v90 + v110) = v102;
            i32(frame.sp + v110 + 0x5B4) = i32(v102 * 4 + v111);
            if (call(f_002E2BF8, 0x15EEC0) == 0) {
                i32(frame.sp + v110 + 0x5B8) = call(f_0012F470, 0x15EEE0, 3, -2, 2);
            } else {
                i32(frame.sp + v110 + 0x5B8) = 0;
            }
            j = 0;
            if (i <= 0) {
                v130 = v102 + 1;
            } else {
                v130 = v102 + 1;
                for (;;) {
                    v132 = j * 8;
                    v135 = v102 * 0xC;
                    ++j;
                    if (i32(frame.sp + v135 + 0x5B4) == i32(frame.sp + v132 + 0x10)) {
                        v141 = frame.sp + v135 + 0x5B8;
                        i32(v141) = i32(v141) + i32(frame.sp + v132 + 0x14);
                        break;
                    }
                    if (j >= i) {
                        v102 = v130;
                        goto L15EF58;
                    }
                }
            }
            v102 = v130;
L15EF58:
            if (v102 >= v20) break;
        }
    }
    k = 0;
    call(f_003A6130, 0x15EF80, v90, v20, 0xC, 0x15FFA0);
    r160 = max(1.0f, to_float(v91));
    if (v20 > 0) {
        r161 = f32(frame.sp);
        for (;;) {
            r162 = bits(k);
            v167 = k * 0xC;
            ++k;
            f32(i32(v167 + v90) * 0xC + 0xA100C) = f32(0xA1000) - to_float(bits_of(r162)) / r160 * r161;
            if (k >= v20) break;
        }
    }
    if (call(f_002E2BF8, 0x15EFF0) == 0) {
        m = 0;
        if (v20 > 0) {
            for (;;) {
                v189 = call(f_0012F470, 0x15F018, 3, -2, 2);
                v195 = m * 0xC;
                ++m;
                v197 = v195 + frame.sp + 0x5B8;
                i32(v197) = i32(v197) + v189;
                if (m >= v20) break;
            }
        }
    }
    n = 0;
    call(f_003A6130, 0x15F058, v90, v20, 0xC, 0x15FFA0);
    r208 = f32(frame.sp);
    if (v20 > 0) {
        for (;;) {
            r209 = bits(n);
            v214 = n * 0xC;
            ++n;
            f32(i32(v214 + v90) * 0xC + 0xA1010) = f32(0xA1000) - to_float(bits_of(r209)) / r160 * r208;
            if (n >= v20) break;
        }
    }
    v227 = 0xA1000;
    r229 = f32(0xA10FC);
    f32(0xA1008) = r229 / f32(0xA1000);
    if (v20 > 0) {
        v231 = v227;
        v232 = v20;
        v227 = 0 - v20;
        v233 = v227 & 3;
        v234 = v231 + 0x14;
        if (v233 != 0) {
            v227 = v233 < 2;
            if (v233 < 3) {
                if (v227 == 0) {
                    r239 = f32(v231 + 0xFC);
                } else {
                    r237 = f32(v234 - 4);
                    v232 = v20 - 1;
                    v234 = v231 + 0x20;
                    f32(v231 + 0x14) = r229 / r237;
                    r239 = f32(v231 + 0xFC);
                }
                --v232;
                f32(v234) = r239 / f32(v234 - 4);
                v234 += 0xC;
            }
            --v232;
            f32(v234) = f32(v231 + 0xFC) / f32(v234 - 4);
            v234 += 0xC;
            if (v232 == 0) return ret(v227);
        }
        for (;;) {
            v232 -= 4;
            f32(v234) = f32(v231 + 0xFC) / f32(v234 - 4);
            f32(v234 + 0xC) = f32(v231 + 0xFC) / f32(v234 + 8);
            f32(v234 + 0x18) = f32(v231 + 0xFC) / f32(v234 + 0x14);
            f32(v234 + 0x24) = f32(v231 + 0xFC) / f32(v234 + 0x20);
            v234 += 0x30;
            if (v232 == 0) break;
        }
    }
    return ret(v227);
}
DECOMP_PORT(0015ED10, kDiffNoResult)

static void decomp_0015F1C0(void) {
    Frame frame(0x270);
    const int32_t self = arg(0);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v83;
    int32_t v37;
    int32_t v60;
    if (call(f_003A70E0, 0x15F1F0, self, 0x3F6948 /* "set %f %f" */, frame.sp + 4, frame.sp, e, f, g, h) != 2) {
        if (call(f_003A70E0, 0x15F294, self, 0x3F6978 /* "attract %d" */, frame.sp + 0x210) != 1) {
            call(f_0015FFF0, 0x15F2E8);
            v60 = call(f_0015FFF0, 0x15F2F4);
        } else {
            int32_t v80 = i32(frame.sp + 0x210) != 0;
            i32(0x3CD874) = v80;
            if (v80 == 0) {
                v83 = 0x3F69B0 /* "off" */;
            } else {
                v83 = 0x3F69A8;
            }
            v60 = call(f_0015FFF0, 0x15F2D8, kKeep, v83);
        }
    } else {
        int32_t i = 0;
        int32_t v23 = call(f_001385F8, 0x15F204);
        if (v23 <= 0) {
            v37 = frame.sp + 0x10;
        } else {
            for (;;) {
                int32_t v30 = call(f_00213238, 0x15F220, i);
                int32_t v34 = i * 4;
                ++i;
                i32(frame.sp + v34 + 0x10) = i32(v30 + 0x11C);
                if (i >= v23) {
                    v37 = frame.sp + 0x10;
                    break;
                }
            }
        }
        call(f_0015ED10, 0x15F254, frame.sp, v37);
        uint64_t v44 = call_wide(f_003A3CC8, 0x15F260, Num(f32(frame.sp + 4)));
        uint64_t v49 = call_wide(f_003A3CC8, 0x15F26C, Num(f32(frame.sp)));
        v60 = call(f_0015FFF0, 0x15F27C, kKeep, v44, v49);
    }
    return ret(v60);
}
DECOMP_PORT(0015F1C0, 0)

static void decomp_0015F310(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r16;
    int32_t v4 = i32(0x3CD874);
    if (v4 == 0) {
        v4 = 0x3D0000;
        if (call(f_001741C0, 0x15F360) == 0) {
            int32_t contest_car = call(f_001BBED0, 0x15F378, self);
            int32_t v29 = call_at(i32(i32(contest_car) + 0x10), 0x15F38C, contest_car);
            if (self != 0x3FFFFFFF) {
                v4 = self * 0xC + 0xA100C;
            } else {
                v4 = 0xA1000;
            }
            Num r43 = to_float(i32(v29));
            if (!(r43 < 3.0f)) {
                if (!(6.0f <= r43)) {
                    Num r55 = max(5.0f, f32(v29 + 0x1C));
                    Num r56 = f32(v4);
                    r16 = r56 + (f32(v4 + 4) - r56) * max(0.0f, min(((r43 - 3.0f) * r55 + f32(v29 + 8)) / (r55 * 3.0f), 1.0f));
                } else {
                    r16 = f32(v4 + 4);
                }
            } else {
                r16 = f32(v4);
            }
        } else {
            r16 = f32(v4 - 0x2798);
        }
    } else {
        r16 = 1.0f - to_float(self) * 0.01f;
    }
    return ret_f(r16, v4);
}
DECOMP_PORT(0015F310, kDiffFloatRet)

static void decomp_0015F470(void) {
    Frame frame(0x10);
    call(f_00119290, 0x15F484, 0x446FD0);
    Num r10 = f32(0x3F0FF4);
    f32(0x446FC8) = r10;
    f32(0x446FCC) = r10;
    return ret_f(r10, 0x440000);
}
DECOMP_PORT(0015F470, kDiffFloatRet)

static void decomp_0015F4A8(void) {
    const int32_t self = arg(0);
    i32(0x3CD874) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(0015F4A8, 0)

static void decomp_0015F4B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0015F4B8, 0)

static void decomp_0015F4C0(void) {
    // reads register 2 on entry: v3
    return ret_f(0.02f);
}
DECOMP_PORT(0015F4C0, kDiffFloatRet | kDiffNoResult)

static void decomp_0015F4D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v13;
    if (c >= 5) {
        v13 = call(f_00331DF0, 0x15F530, 0x3F6A58 /* "Unrecognized AI Strength %d" */, c, c);
        i32(self) = 0;
        i32(b) = 0;
    } else {
        int32_t v12 = c * 8;
        v13 = 0x3F6A30;
        int32_t v17 = i32(v12 + 0x3F6A30);
        f32(b) = f32(v12 + 0x3F6A34);
        i32(self) = v17;
    }
    return ret(v13);
}
DECOMP_PORT(0015F4D8, kDiffNoResult)

static void decomp_0015F550(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v5 = call(f_001B1358, 0x15F564, self);
    f32(frame.sp) = 0.92f;
    call(f_001B1200, 0x15F584, v5, frame.sp);
    int32_t v18 = call(f_001B0AC8, 0x15F58C, v5);
    return ret_f(f32(frame.sp), v18);
}
DECOMP_PORT(0015F550, kDiffFloatRet | kDiffNoResult)

static void decomp_0015F5A0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v5 = self * 0xC;
    f32(v5 + 0xA1010) = x0;
    f32(v5 + 0xA100C) = x0;
    f32(v5 + 0xA1014) = f32(0xA10FC) / f32(v5 + 0xA1010);
    return ret(0xA1000);
}
DECOMP_PORT(0015F5A0, kDiffNoResult)

static void decomp_0015F5E8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r33;
    int32_t v19;
    int32_t v11;
    Num r15;
    if (self != call(f_00174238, 0x15F5FC)) {
        if (self != 0x3FFFFFFF) {
            v19 = self * 0xC + 0xA100C;
        } else {
            v19 = 0xA1000;
        }
        call(f_0012F3C8, 0x15F664, 3, Num(-0.005f), Num(0.005f));
        v11 = result();
        r33 = result_f();
        Num r34 = f32(v19 + 8);
        r15 = r34 + r34 * r33;
    } else {
        v11 = 0x3D0000;
        r15 = f32(0x3CD864) * 5.0f;
    }
    return ret_f(r15, v11);
}
DECOMP_PORT(0015F5E8, kDiffFloatRet | kDiffNoResult)

static void decomp_0015F680(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v22;
    int32_t v8;
    Num r24;
    if (self != 0x3FFFFFFF) {
        v8 = self * 0xC + 0xA100C;
    } else {
        v8 = 0xA1000;
    }
    call(f_0012F3C8, 0x15F6D8, 1, Num(-0.005f), Num(0.005f));
    v22 = result();
    r24 = result_f();
    Num r25 = f32(v8 + 8);
    return ret_f(r25 + r25 * r24, v22);
}
DECOMP_PORT(0015F680, kDiffFloatRet)

static void decomp_0015F6F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v22;
    int32_t v8;
    Num r24;
    if (self != 0x3FFFFFFF) {
        v8 = self * 0xC + 0xA100C;
    } else {
        v8 = 0xA1000;
    }
    call(f_0012F3C8, 0x15F750, 3, Num(-0.005f), Num(0.005f));
    v22 = result();
    r24 = result_f();
    Num r25 = f32(v8 + 8);
    return ret_f(r25 + r25 * r24, v22);
}
DECOMP_PORT(0015F6F8, kDiffFloatRet | kDiffNoResult)

static void decomp_0015F770(void) {
    const int32_t self = arg(0);
    int32_t v5;
    if (self != 0x3FFFFFFF) {
        v5 = self * 0xC + 0xA100C;
    } else {
        v5 = 0xA1000;
    }
    return ret_f(f32(v5 + 8), v5);
}
DECOMP_PORT(0015F770, kDiffFloatRet | kDiffNoResult)

static void decomp_0015F7A8(void) {
    const int32_t self = arg(0);
    if (self != 0x3FFFFFFF) return ret(self * 0xC + 0xA100C);
    return ret(0xA1000);
}
DECOMP_PORT(0015F7A8, 0)

static void decomp_0015F7D8(void) {
    i32(0x3CD870) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(0015F7D8, kDiffNoResult)

static void decomp_0015F7E8(void) {
    Frame frame(0x230);
    const int32_t self = arg(0);
    int32_t v6 = i32(setup_fix(self + 0x960));
    int32_t i = 0;
    if (v6 > 0) {
        for (;;) {
            int32_t v12 = i * 4;
            int32_t v15 = i * 0x78;
            ++i;
            i32(frame.sp + v12) = i32(v15 + self + 0x68);
            if (i >= v6) break;
        }
    }
    call(f_0015ED10, 0x15F854, 0, frame.sp);
    i32(0x3CD874) = 0;
    i32(0x3CD870) = 1;
    return ret(1);
}
DECOMP_PORT(0015F7E8, kDiffNoResult)

static void decomp_0015F878(void) {
    return ret(i32(0x3CD870));
}
DECOMP_PORT(0015F878, 0)

static void decomp_0015F888(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v5 = call(f_00125388, 0x15F898, i32(self + 0x40));
    int32_t v9 = call(f_00125558, 0x15F8A0, i32(v5 + 4));
    int32_t v12 = i32(v9 + 0x80);
    return ret(call_at(i32(i32(v12) + 0x28), 0x15F8C0, v12, 0x3F68A8 /* "rtt_speed_factor" */, Num(1.0f)));
}
DECOMP_PORT(0015F888, 0)

static void decomp_0015F8D0(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v66;
    Num r68;
    int32_t v25 = i32(0x3F66C8);
    u64(frame.sp + 0x40) = u64(0x3F66C0);
    i32(frame.sp + 0x48) = v25;
    int32_t v28 = i32(self);
    call(f_003A778C, 0x15F944, frame.sp, i32(frame.sp + c * 4 + 0x40));
    call(f_003A738C, 0x15F950, frame.sp, b);
    Num r43 = call_f_at(i32(v28 + 0x24), 0x15F960, self, frame.sp);
    int32_t v47 = i32(0x3F66C8);
    u64(frame.sp + 0x40) = u64(0x3F66C0);
    i32(frame.sp + 0x48) = v47;
    int32_t v51 = i32(self);
    call(f_003A778C, 0x15F99C, frame.sp + 0x20, i32(frame.sp + c * 4 + 0x44));
    call(f_003A738C, 0x15F9A8, frame.sp + 0x20, b);
    call_at(i32(v51 + 0x24), 0x15F9B8, self, frame.sp + 0x20);
    v66 = result();
    r68 = result_f();
    return ret_f(r43 + (r68 - r43) * x0, v66);
}
DECOMP_PORT(0015F8D0, kDiffFloatRet)

static void decomp_0015F9F0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18 = call_at(i32(i32(b) + 0xC), 0x15FA2C, b, 0x3F66D0 /* "speed_factor" */);
    int32_t v22 = v18;
    if (v18 != 0) {
        Num r31 = call_f_at(i32(i32(b) + 0x24), 0x15FA50, b, 0x3F66E0 /* "skill_range" */);
        int32_t v32 = i32(b);
        f32(self) = r31;
        f32(self + 4) = call_f_at(i32(v32 + 0x24), 0x15FA68, b, 0x3F66D0 /* "speed_factor" */);
        v22 = v18;
    }
    return ret(v22);
}
DECOMP_PORT(0015F9F0, 0)

static void decomp_0015FA90(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v86;
    int32_t v17 = i32(self);
    int32_t v20 = i32(0x3F66C8);
    u64(frame.sp + 0x20) = u64(0x3F66C0);
    i32(frame.sp + 0x28) = v20;
    call(f_003A778C, 0x15FAF0, frame.sp, i32(frame.sp + 0x20));
    call(f_003A738C, 0x15FAFC, frame.sp, b);
    if (call_at(i32(v17 + 0xC), 0x15FB0C, self, frame.sp) == 0) {
        int32_t v42 = i32(0x3F66C8);
        u64(frame.sp + 0x20) = u64(0x3F66C0);
        i32(frame.sp + 0x28) = v42;
        int32_t v45 = i32(self);
        call(f_003A778C, 0x15FB40, frame.sp, i32(frame.sp + 0x24));
        call(f_003A738C, 0x15FB4C, frame.sp, b);
        if (call_at(i32(v45 + 0xC), 0x15FB5C, self, frame.sp) == 0) {
            int32_t v65 = i32(0x3F66C8);
            u64(frame.sp + 0x20) = u64(0x3F66C0);
            i32(frame.sp + 0x28) = v65;
            int32_t v68 = i32(self);
            call(f_003A778C, 0x15FB90, frame.sp, i32(frame.sp + 0x28));
            call(f_003A738C, 0x15FB9C, frame.sp, b);
            if (call_at(i32(v68 + 0xC), 0x15FBAC, self, frame.sp) == 0) {
                v86 = 0;
                return ret(v86);
            }
        }
    }
    int32_t v93 = i32(0x3F66C8);
    u64(frame.sp + 0x20) = u64(0x3F66C0);
    i32(frame.sp + 0x28) = v93;
    call(f_003A778C, 0x15FBE8, frame.sp, i32(frame.sp + 0x20));
    call(f_003A738C, 0x15FBF4, frame.sp, b);
    call(f_0015E278, 0x15FC04, self, frame.sp, c);
    int32_t v112 = i32(0x3F66C8);
    u64(frame.sp + 0x20) = u64(0x3F66C0);
    i32(frame.sp + 0x28) = v112;
    call(f_003A778C, 0x15FC2C, frame.sp, i32(frame.sp + 0x24));
    call(f_003A738C, 0x15FC38, frame.sp, b);
    call(f_0015E278, 0x15FC48, self, frame.sp, c);
    int32_t v131 = i32(0x3F66C8);
    u64(frame.sp + 0x20) = u64(0x3F66C0);
    i32(frame.sp + 0x28) = v131;
    call(f_003A778C, 0x15FC70, frame.sp, i32(frame.sp + 0x28));
    call(f_003A738C, 0x15FC7C, frame.sp, b);
    v86 = call(f_0015E278, 0x15FC8C, self, frame.sp, c);
    return ret(v86);
}
DECOMP_PORT(0015FA90, 0)

static void decomp_0015FCB0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v16 = i32(0x3F66C8);
    u64(frame.sp + 0x20) = u64(0x3F66C0);
    i32(frame.sp + 0x28) = v16;
    call(f_003A778C, 0x15FD00, frame.sp, i32(frame.sp + 0x20));
    call(f_003A738C, 0x15FD0C, frame.sp, b);
    call(f_0015E278, 0x15FD1C, self, frame.sp, c);
    int32_t v35 = i32(0x3F66C8);
    u64(frame.sp + 0x20) = u64(0x3F66C0);
    i32(frame.sp + 0x28) = v35;
    call(f_003A778C, 0x15FD44, frame.sp, i32(frame.sp + 0x24));
    call(f_003A738C, 0x15FD50, frame.sp, b);
    call(f_0015E278, 0x15FD60, self, frame.sp, c);
    int32_t v54 = i32(0x3F66C8);
    u64(frame.sp + 0x20) = u64(0x3F66C0);
    i32(frame.sp + 0x28) = v54;
    call(f_003A778C, 0x15FD88, frame.sp, i32(frame.sp + 0x28));
    call(f_003A738C, 0x15FD94, frame.sp, b);
    return ret(call(f_0015E278, 0x15FDA4, self, frame.sp, c));
}
DECOMP_PORT(0015FCB0, 0)

static void decomp_0015FDC0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12 = i32(self);
    int32_t v15 = i32(0x3F66C8);
    u64(frame.sp + 0x20) = u64(0x3F66C0);
    i32(frame.sp + 0x28) = v15;
    call(f_003A778C, 0x15FE10, frame.sp, i32(frame.sp + 0x20));
    call(f_003A738C, 0x15FE1C, frame.sp, b);
    int32_t v34 = 1;
    if (call_at(i32(v12 + 0xC), 0x15FE2C, self, frame.sp) == 0) {
        int32_t v37 = i32(0x3F66C8);
        u64(frame.sp + 0x20) = u64(0x3F66C0);
        i32(frame.sp + 0x28) = v37;
        int32_t v40 = i32(self);
        call(f_003A778C, 0x15FE60, frame.sp, i32(frame.sp + 0x24));
        call(f_003A738C, 0x15FE6C, frame.sp, b);
        v34 = 1;
        if (call_at(i32(v40 + 0xC), 0x15FE7C, self, frame.sp) == 0) {
            int32_t v59 = i32(0x3F66C8);
            u64(frame.sp + 0x20) = u64(0x3F66C0);
            i32(frame.sp + 0x28) = v59;
            int32_t v62 = i32(self);
            call(f_003A778C, 0x15FEB0, frame.sp, i32(frame.sp + 0x28));
            call(f_003A738C, 0x15FEBC, frame.sp, b);
            v34 = 1;
            if (call_at(i32(v62 + 0xC), 0x15FECC, self, frame.sp) == 0) v34 = 0;
        }
    }
    return ret(v34);
}
DECOMP_PORT(0015FDC0, 0)

static void decomp_0015FEF8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v14 = i32(0x3F66C8);
    u64(frame.sp) = u64(0x3F66C0);
    i32(frame.sp + 8) = v14;
    call(f_003A778C, 0x15FF40, self, i32(frame.sp + b * 4));
    call(f_003A738C, 0x15FF4C, self, c);
    return ret(self);
}
DECOMP_PORT(0015FEF8, 0)

static void decomp_0015FF68(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v5 = i32(0x3F66C8);
    u64(frame.sp) = u64(0x3F66C0);
    i32(frame.sp + 8) = v5;
    return ret(i32(frame.sp + self * 4));
}
DECOMP_PORT(0015FF68, 0)

static void decomp_0015FFA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 8) - i32(b + 8));
}
DECOMP_PORT(0015FFA0, 0)

static void decomp_0015FFB0(void) {
    Frame frame(0x10);
    Num r7;
    int32_t v4 = call(f_00118BB0, 0x15FFC0, 0x104);
    if (v4 == 0) {
        v4 = call(f_00331E48, 0x15FFD8, 0x3F6688 /* "AI: Warning: No ghost data." */);
        r7 = 60.0f;
    } else {
        r7 = f32(v4 + 0x164);
    }
    return ret_f(r7, v4);
}
DECOMP_PORT(0015FFB0, kDiffFloatRet)

static void decomp_0015FFF0(void) {
    Frame frame(0x80);
    const uint64_t b = arg_pair(1);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    // reads register 2 on entry: v10
    u64(frame.sp + 0x48) = b;
    u64(frame.sp + 0x50) = c;
    u64(frame.sp + 0x58) = d;
    u64(frame.sp + 0x60) = e;
    u64(frame.sp + 0x68) = f;
    u64(frame.sp + 0x70) = g;
    u64(frame.sp + 0x78) = h;
    return;
}
DECOMP_PORT(0015FFF0, 0)

static void decomp_00160018(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v139;
    int32_t v32;
    int32_t v18 = call(f_00134DD0, 0x160058, 0x3F6A78 /* "catchup.val" */);
    i32(frame.sp + 0x10) = v18;
    if (v18 == 0) {
        v32 = call(f_00331DF0, 0x1602B8, 0x3F6AE8 /* "no catchup.val?" */);
    } else {
        int32_t v21 = 0;
        for (;;) {
            int32_t v22 = i32(frame.sp + 0x10);
            int32_t v27 = call_at(i32(i32(v22) + 0xC), 0x160290, v22, v21);
            if (v27 == 0) {
                v32 = call(f_00134D60, 0x1602A4, i32(frame.sp + 0x10));
                break;
            }
            int32_t v36 = i32(v27);
            i32(frame.sp + 0x14) = v21 + 1;
            int32_t v42 = call_at(i32(v36 + 8), 0x160080, v27);
            int32_t v49 = i32(0x3F6AA8);
            u64(frame.sp) = u64(0x3F6AA0);
            i32(frame.sp + 8) = v49;
            int32_t v55 = self + 0x10;
            if (call(f_003A72D8, 0x1600B0, i32(frame.sp), v42) == 0) {
                Num r64 = call_f_at(i32(i32(v27) + 0x24), 0x1600D0, v27, 0x3F6AB0 /* "begin_t" */);
                int32_t v65 = i32(v27);
                f32(self) = r64;
                Num r73 = call_f_at(i32(v65 + 0x24), 0x1600EC, v27, 0x3F6AB8 /* "effect_t" */, 0x3F0000 /* "driver: Everything is okay.  Verify completed in %2.1f secon" */);
                int32_t v78 = i32(i32(v27) + 0x24);
                f32(self + 4) = r73;
                Num r82 = call_f_at(v78, 0x160108, v27, 0x3F6AC8 /* "speed_factor" */);
                int32_t v83 = i32(v27);
                f32(self + 8) = r82;
                f32(self + 0xC) = to_float(b) * call_f_at(i32(v83 + 0x24), 0x160120, v27, 0x3F6AD8 /* "compare_car_pct" */);
                v55 = self + 0x10;
            }
            int32_t v94 = frame.sp + 4;
            int32_t v95 = 1;
            for (;;) {
                if (call(f_003A72D8, 0x16014C, i32(v94), v42) != 0) {
                    v139 = i32(v94 + 4);
                } else {
                    Num r109 = call_f_at(i32(i32(v27) + 0x24), 0x16016C, v27, 0x3F6AB0 /* "begin_t" */, 0x3F0000 /* "driver: Everything is okay.  Verify completed in %2.1f secon" */);
                    int32_t v114 = i32(i32(v27) + 0x24);
                    f32(v55) = r109;
                    Num r118 = call_f_at(v114, 0x160188, v27, 0x3F6AB8 /* "effect_t" */);
                    int32_t v119 = i32(v27);
                    f32(v55 + 4) = r118;
                    Num r127 = call_f_at(i32(v119 + 0x24), 0x1601A4, v27, 0x3F6AC8 /* "speed_factor" */, 0x3F0000 /* "driver: Everything is okay.  Verify completed in %2.1f secon" */);
                    int32_t v128 = i32(v27);
                    f32(v55 + 8) = r127;
                    f32(v55 + 0xC) = to_float(b) * call_f_at(i32(v128 + 0x24), 0x1601BC, v27, 0x3F6AD8 /* "compare_car_pct" */);
                    v139 = i32(v94 + 4);
                }
                int32_t v140 = v55 + 0x10;
                if (call(f_003A72D8, 0x1601E0, v139, v42) != 0) {
                    v95 += 2;
                } else {
                    Num r153 = call_f_at(i32(i32(v27) + 0x24), 0x160200, v27, 0x3F6AB0 /* "begin_t" */);
                    int32_t v154 = i32(v27);
                    f32(v55 + 0x10) = r153;
                    Num r162 = call_f_at(i32(v154 + 0x24), 0x16021C, v27, 0x3F6AB8 /* "effect_t" */, 0x3F0000 /* "driver: Everything is okay.  Verify completed in %2.1f secon" */);
                    int32_t v167 = i32(i32(v27) + 0x24);
                    f32(v140 + 4) = r162;
                    Num r171 = call_f_at(v167, 0x160238, v27, 0x3F6AC8 /* "speed_factor" */);
                    int32_t v172 = i32(v27);
                    f32(v140 + 8) = r171;
                    f32(v140 + 0xC) = to_float(b) * call_f_at(i32(v172 + 0x24), 0x160250, v27, 0x3F6AD8 /* "compare_car_pct" */);
                    v95 += 2;
                }
                v55 += 0x20;
                v94 += 8;
                if ((uint32_t)v95 >= (uint32_t)3) {
                    v21 = i32(frame.sp + 0x14);
                    break;
                }
            }
        }
    }
    return ret(v32);
}
DECOMP_PORT(00160018, kDiffNoResult)

static void decomp_001602E8(void) {
    Frame frame(0x90);
    Num r90;
    i32(0x3CD87C) = 0;
    int32_t slot = call(f_00179920, 0x160320, 0);
    if (slot >= 0) {
        int32_t v18 = 0;
        int32_t v19 = i32(0x3CD888);
        int32_t v20 = -1;
        int32_t v24 = call(f_001BC348, 0x16033C) - 1;
        for (;;) {
            if (v24 < 0) break;
            int32_t ranked = call(f_001BC2F8, 0x160350, v24);
            int32_t contest_car = call(f_001BBED0, 0x16035C, ranked);
            int32_t v38 = call_at(i32(i32(contest_car) + 0x10), 0x160370, contest_car);
            --v19;
            if (i32(v38 + 0x58) == 0) {
                v18 = v38;
                v20 = ranked;
            }
            if (v19 <= 0) break;
            --v24;
        }
        if (v18 != 0) {
            int32_t contest_car2 = call(f_001BBED0, 0x1603A0, slot);
            int32_t v51 = call_at(i32(i32(contest_car2) + 0x10), 0x1603B4, contest_car2);
            if (i32(v18 + 4) < i32(v51 + 4)) {
                Num r61 = call_f(f_001BC138, 0x1603D0, slot, v20);
                i32(0x3CD884) = v20;
                int32_t v65 = 1;
                f32(0x3CD878) = r61;
                if (!(r61 < 1000.0f)) v65 = 0;
                i32(0x3CD87C) = v65;
            }
        }
    }
    if (call(f_00160658, 0x160404, frame.sp) == 0) {
        r90 = 1.0f;
    } else {
        Num r75 = f32(0x3CD890);
        r90 = (f32(0x3CD898) - 1.0f) * max(0.0f, min((f32(frame.sp) - r75) / (r75 + f32(0x3CD894) - r75), 1.0f)) + 1.0f;
    }
    f32(0x3CD880) = r90;
    return ret_f(r90, 0x3CD878);
}
DECOMP_PORT(001602E8, kDiffFloatRet | kDiffNoResult)

static void decomp_00160498(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    i32(0x3CD87C) = 0;
    call(f_00160018, 0x1604BC, frame.sp, self);
    int32_t v13 = call(f_00211150, 0x1604C4);
    call(f_0015F4D8, 0x1604D8, frame.sp + 0x50, frame.sp + 0x54, i32(v13 + 0x28));
    int32_t v28 = frame.sp + i32(frame.sp + 0x50) * 0x10;
    i32(frame.sp + 0x40) = v28;
    i32(frame.sp + 0x44) = v28 + 0x10;
    u64(frame.sp + 0x30) = u64(frame.sp + 0x40);
    Num r31 = f32(frame.sp + 0x54);
    int32_t v32 = i32(frame.sp + 0x30);
    int32_t v33 = i32(frame.sp + 0x34);
    Num r35 = f32(v32);
    Num r37 = f32(v33);
    i32(frame.sp + 0x30) = v32 + 0x10;
    i32(frame.sp + 0x34) = v33 + 0x10;
    f32(0x3CD890) = r35 + (r37 - r35) * r31;
    Num r42 = f32(v32 + 4);
    f32(0x3CD894) = r42 + (f32(v33 + 4) - r42) * r31;
    Num r47 = f32(v32 + 8);
    f32(0x3CD898) = r47 + (f32(v33 + 8) - r47) * r31;
    Num r52 = f32(v32 + 0xC);
    f32(0x3CD89C) = r52 + (f32(v33 + 0xC) - r52) * r31;
    int32_t v69 = to_int(f32(0x3CD89C) + 0.5f);
    f32(0x3CD898) = min(1.0f, f32(0x3CD898));
    int32_t v71 = 1 < v69 ? v69 : 1;
    int32_t v73 = v71 >= self - 1 ? self - 1 : v71;
    i32(0x3CD888) = v73;
    return ret(v73);
}
DECOMP_PORT(00160498, kDiffNoResult)

static void decomp_001605E8(void) {
    int32_t v1 = i32(0x3CD88C);
    i32(0x3CD88C) = v1 + 1;
    int32_t v3 = (v1 + 1) & 7;
    if (v3 != 0) return ret(v3);
    return tail(f_001602E8);
}
DECOMP_PORT(001605E8, kDiffNoResult)

static void decomp_00160618(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x16062C, 0x447010));
}
DECOMP_PORT(00160618, 0)

static void decomp_00160638(void) {
    return ret(i32(0x3CD884));
}
DECOMP_PORT(00160638, 0)

static void decomp_00160648(void) {
    return ret_f(f32(0x3CD880), 0x3D0000);
}
DECOMP_PORT(00160648, kDiffFloatRet)

static void decomp_00160658(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(0x3CD87C);
    f32(self) = f32(0x3CD878);
    return ret(v3);
}
DECOMP_PORT(00160658, 0)

static void decomp_00160670(void) {
    f32(0x3CD880) = 1.0f;
    i32(0x3CD88C) = 0;
    i32(0x3CD87C) = 0;
    return ret(0x3CD878);
}
DECOMP_PORT(00160670, kDiffNoResult)

static void decomp_00160698(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00160698, 0)
