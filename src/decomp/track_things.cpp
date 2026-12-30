// Things a track file can hold besides solid objects: flares, effects, water, scoreboards, rotators, named points, sun, sky, fog and light.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00120C80(void), f_00125388(void), f_0012DC30(void), f_0012E7D0(void), f_0012E870(void), f_00211150(void), f_002114B0(void);
void f_00213210(void), f_00213238(void), f_00213260(void), f_002217A8(void), f_00222730(void), f_00222CD8(void), f_00222D08(void);
void f_00222D50(void), f_00222E20(void), f_00222ED0(void), f_00222EE8(void), f_00223BC0(void), f_00223D00(void), f_00223F98(void);
void f_002243E0(void), f_002243F0(void), f_00224878(void), f_00224E20(void), f_00225808(void), f_00326188(void), f_00326380(void);
void f_0032A498(void), f_0032A508(void), f_0032A548(void), f_00331DF0(void), f_00331E48(void), f_0034C1F0(void), f_0034CB98(void);
void f_0034CC98(void), f_0034DB70(void), f_0034DEC0(void), f_0034DFE0(void), f_0034E788(void), f_0034E7E8(void), f_0034F4A8(void);
void f_0034F710(void), f_0034F760(void), f_0034F888(void), f_0034F8D0(void), f_0034FA98(void), f_0034FC68(void), f_00351320(void);
void f_00355290(void), f_00359198(void), f_003591D0(void), f_00359248(void), f_00359280(void), f_0039C890(void), f_003A3CC8(void);
void f_003A5FD0(void), f_003A78A0(void), f_003A7AB8(void);
}

using namespace decomp_lang;

static void decomp_00222060(void) {
    Frame frame(0x50);
    int32_t v16 = result();
    const int32_t b = arg(1);
    int32_t v5 = b;
    if (v5 != 0) {
        for (;;) {
            int32_t v9 = i32(v5 + 4);
            int32_t v10 = call(f_0034FC68, 0x222088);
            v16 = v10 + 0x24;
            Num r19 = f32(v5 + 0x50) - f32(v10 + 0x24);
            f32(frame.sp) = r19;
            Num r22 = f32(v5 + 0x54) - f32(v16 + 4);
            f32(frame.sp + 4) = r22;
            Num r25 = f32(v5 + 0x58) - f32(v16 + 8);
            f32(frame.sp + 8) = r25;
            if (!(r19 * f32(v5 + 0x44) + r22 * f32(v5 + 0x48) + r25 * f32(v5 + 0x4C) < 0.0f)) {
                v5 = i32(v5 + 0xC);
            } else {
                v16 = call(f_0034CC98, 0x222100, v9);
                v5 = i32(v5 + 0xC);
            }
            if (v5 == 0) break;
        }
    }
    return ret(v16);
}
DECOMP_PORT(00222060, 0)

static void decomp_00222128(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00222128, 0)

static void decomp_00222130(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00222130, 0)

static void decomp_00222138(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00222138, 0)

static void decomp_00222140(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00222140, 0)

static void decomp_00222148(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r66;
    Num r71;
    Num r72;
    int32_t v77;
    int32_t v23;
    int32_t v85;
    int32_t v88;
    int32_t v30;
    Num r31;
    Num r33;
    int32_t v37;
    Num r41;
    Num r42;
    Num r43;
    Num r44;
    Num r48;
    Num r49;
    Num r53;
    Num r54;
    Num r55;
    Num r56;
    Num r63;
    if (i32(self + 0x84) >= 0x20) call(f_00331DF0, 0x222180, 0x407E88 /* "trackmod: only %d effect sources are allowed" */, 0x20);
    call(f_0032A498, 0x22218C, frame.sp);
    v23 = i32(b + 0x2C);
    if (v23 == 0) {
        r71 = f32(b + 0x40);
        r72 = f32(b + 0x4C);
        i32(frame.sp) = 1;
        v77 = i32(b + 0x48);
        u64(frame.sp + 8) = u64(b + 0x40);
        i32(frame.sp + 0x10) = v77;
        f32(frame.sp + 0x14) = r72 - r71;
        f32(frame.sp + 0x18) = f32(b + 0x50) - f32(b + 0x44);
        f32(frame.sp + 0x1C) = f32(b + 0x54) - f32(b + 0x48);
    } else {
        if (v23 != 1) {
            call(f_00331DF0, 0x2221A8, 0x407EB8 /* "trackmod: invalid effects type %d" */, v23);
            v30 = b + 0x30;
            goto L2222EC;
        }
        r31 = f32(b + 0x4C);
        r33 = f32(b + 0x40);
        i32(frame.sp) = 2;
        v37 = i32(b + 0x48);
        u64(frame.sp + 0x20) = u64(b + 0x40);
        i32(frame.sp + 0x28) = v37;
        r41 = f32(b + 0x64);
        r42 = f32(b + 0x58);
        f32(frame.sp + 0x2C) = r31 - r33;
        r43 = r33 - r41;
        r44 = r31 - r42;
        f32(frame.sp + 0x30) = f32(b + 0x50) - f32(b + 0x44);
        r48 = f32(b + 0x48);
        r49 = f32(b + 0x54);
        f32(frame.sp + 0x60) = r43;
        f32(frame.sp + 0x34) = r49 - r48;
        r53 = f32(b + 0x44) - f32(b + 0x68);
        f32(frame.sp + 0x64) = r53;
        r54 = f32(b + 0x6C);
        r55 = f32(b + 0x48);
        f32(frame.sp + 0x60) = r44;
        r56 = r55 - r54;
        f32(frame.sp + 0x68) = r56;
        f32(frame.sp + 0x38) = sqrt(r43 * r43 + r53 * r53 + r56 * r56);
        r63 = f32(b + 0x50) - f32(b + 0x5C);
        f32(frame.sp + 0x64) = r63;
        r66 = f32(b + 0x54) - f32(b + 0x60);
        f32(frame.sp + 0x68) = r66;
        f32(frame.sp + 0x3C) = sqrt(r44 * r44 + r63 * r63 + r66 * r66);
    }
    v30 = b + 0x30;
L2222EC:
    v85 = call(f_0032A548, 0x2222F4, v30, frame.sp);
    v88 = i32(self + 0x84);
    i32(self + v88 * 4 + 4) = v85;
    if (v85 != 0) {
        v85 = v88 + 1;
        i32(self + 0x84) = v85;
    }
    return ret(v85);
}
DECOMP_PORT(00222148, 0)

static void decomp_00222328(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00222328, 0)

static void decomp_00222330(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x408070;
    int32_t i = 0;
    if (i32(self + 0x84) > 0) {
        for (;;) {
            int32_t v18 = self + i * 4 + 4;
            ++i;
            call(f_0032A508, 0x222384, i32(v18));
            int32_t v24 = i < i32(self + 0x84);
            i32(v18) = 0;
            if (v24 == 0) break;
        }
    }
    i32(self + 0x84) = 0;
    return tail(frame, f_00223D00, self, b);
}
DECOMP_PORT(00222330, 0)

static void decomp_002223C0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    if (i32(self + 4) != 0) call(f_00331DF0, 0x222404, 0x407E40 /* "trackmod: only one body of water is allowed per track." */, b, c, d);
    int32_t v27 = call(f_0012E870, 0x222418, 0xC, 0x407E78 /* "waterMLO" */);
    i32(v27 + 8) = d;
    i32(v27 + 4) = c + 0x2C;
    i32(v27) = 0x408450;
    call(f_00326188, 0x222440, c + 0x2C, c + 0x38, c + 0x44);
    i32(self + 4) = v27;
    return tail(frame, f_00359280, b, v27);
}
DECOMP_PORT(002223C0, 0)

static void decomp_00222470(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00222470, 0)

static void decomp_00222478(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00222478, 0)

static void decomp_00222480(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00222480, 0)

static void decomp_00222488(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4080A0;
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00222488, 0)

static void decomp_002224A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002224A0, 0)

static void decomp_002224A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002224A8, 0)

static void decomp_002224B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(002224B0, 0)

static void decomp_002224B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002224B8, 0)

static void decomp_00222508(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00222508, 0)

static void decomp_00222510(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00222510, 0)

static void decomp_00222518(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v16 = i32(self + 8);
    if (v16 == 0) {
        int32_t v22 = call(f_0012E870, 0x222564, 0x548, 0x407E30 /* "xfaderMLO" */);
        i32(v22) = 0x408468;
        i32(v22 + 0x544) = 0;
        i32(self + 8) = v22;
        call(f_00359280, 0x222584, b, v22);
        v16 = i32(self + 8);
    }
    int32_t v32 = i32(v16 + 0x544);
    if (v32 >= 0x30) {
        call(f_00331DF0, 0x2225A4, 0x407DF8 /* "trackmod: exceeded xfader limit!" */);
        v32 = i32(v16 + 0x544);
    }
    int32_t v45 = v32 * 0x1C + v16;
    call(f_0034CB98, 0x2225C0, i32(c + 4), frame.sp);
    Num r50 = f32(frame.sp);
    f32(v45 + 4) = f32(c + 0x20) + (r50 + (f32(frame.sp + 4) - r50) * 0.5f);
    Num r62 = f32(frame.sp + 8);
    f32(v45 + 8) = f32(c + 0x24) + (r62 + (f32(frame.sp + 0xC) - r62) * 0.5f);
    Num r69 = f32(frame.sp + 0x10);
    f32(v45 + 0xC) = f32(c + 0x28) + (r69 + (f32(frame.sp + 0x14) - r69) * 0.5f);
    Num r77 = f32(c + 0x2C);
    Num r78 = f32(c + 0x30);
    i32(v45 + 0x10) = i32(c + 4);
    i32(i32(v16 + 0x544) * 0x1C + v16 + 0x1C) = d;
    f32(v45 + 0x14) = 1.0f / (r77 - r78);
    int32_t v88 = i32(v16 + 0x544);
    Num r89 = f32(c + 0x30);
    f32(v45 + 0x18) = r89;
    i32(v16 + 0x544) = v88 + 1;
    return ret_f(r89, v88 + 1);
}
DECOMP_PORT(00222518, kDiffFloatRet)

static void decomp_00222698(void) {
    Frame frame(0x40);
    int32_t v16 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = b;
    if (v8 != 0) {
        int32_t v11 = i32(v8 + 0x14);
        for (;;) {
            v16 = v11 * 0x18;
            if ((uint32_t)v11 < (uint32_t)0x30) v16 = call(f_00222730, 0x2226D8, i32(self + 4) + v16);
            v8 = i32(v8 + 0xC);
            if (v8 == 0) break;
            v11 = i32(v8 + 0x14);
        }
    }
    return ret(v16);
}
DECOMP_PORT(00222698, 0)

static void decomp_00222700(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(00222700, 0)

static void decomp_00222710(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00222710, 0)

static void decomp_00222718(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x408130;
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00222718, 0)

static void decomp_00222730(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6;
    Num r8;
    call(f_0034FA98, 0x222744, self);
    v6 = result();
    r8 = result_f();
    Num r10 = f32(self + 0x14);
    if (!(r10 < r8)) return ret(v6);
    call(f_0034E788, 0x222780, Num(max(0.0f, min((r8 - r10) * f32(self + 0x10), 1.0f))));
    call(f_0034CC98, 0x222788, i32(self + 0xC));
    return tail(frame, f_0034E7E8);
}
DECOMP_PORT(00222730, 0)

static void decomp_002227A8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r128;
    int32_t v69;
    int32_t v78;
    int32_t v18;
    int32_t v24;
    int32_t v25;
    int32_t v36;
    int32_t v37;
    int32_t v103;
    int32_t v106;
    int32_t v108;
    int32_t v110;
    int32_t v47;
    int32_t v54;
    Num r115;
    Num r118;
    Num r121;
    int32_t v58;
    int32_t v61;
    v18 = i32(self + 4);
    if (v18 != 0) {
        v24 = c + 0x2C;
    } else {
        v24 = c + 0x2C;
        v25 = call(f_0012E870, 0x222800, 0x2FC, 0x407DE0 /* "leader board MLO" */);
        i32(v25) = 0x408480;
        v36 = 2;
        for (;;) {
            v37 = 3;
            for (;;) {
                --v37;
                if (v37 == -1) {
                    v47 = v36;
                    v36 = v47 - 1;
                    if (v47 != -1) break;
                    i32(v25 + 0x2D4) = 0;
                    i32(v25 + 4) = -1;
                    i32(v25 + 8) = -1;
                    i32(v25 + 0x2CC) = -1;
                    i32(v25 + 0x2D8) = 0;
                    call(f_003A5FD0, 0x2228C0, v25 + 0xC, 0, 0x2C0);
                    i32(v25 + 0x2DC) = -1;
                    i32(v25 + 0x2E0) = -1;
                    i32(v25 + 0x2E4) = -1;
                    i32(v25 + 0x2E8) = -1;
                    i32(v25 + 0x2EC) = -1;
                    i32(v25 + 0x2F0) = -1;
                    v54 = call(f_00120C80, 0x2228DC);
                    v58 = call(f_00125388, 0x2228E4, v54);
                    v61 = i32(v58 + 8);
                    i32(self + 4) = v25;
                    i32(v25 + 0x2D0) = (v61 >> 8) & 1;
                    call(f_00359280, 0x222904, b, v25);
                    v18 = i32(self + 4);
                    goto L222914;
                }
            }
        }
    }
L222914:
    v69 = i32(v24 + 0x24);
    if (v69 != 0) {
        if ((uint32_t)(quotient(v69, 0xA) - 1) >= (uint32_t)4 || modulo(v69, 0xA) >= 4) call(f_00331DF0, 0x222980, 0x407DA8 /* "Invalid leader board section id: %d" */, v69);
        v103 = v18 + quotient(v69, 0xA) * 0xB0 + modulo(v69, 0xA) * 0x2C - 0xA4;
        v106 = i32(v24 + 8);
        u64(v103) = u64(v24);
        i32(v103 + 8) = v106;
        v108 = i32(v24 + 0x14);
        u64(v103 + 0xC) = u64(v24 + 0xC);
        i32(v103 + 0x14) = v108;
        v110 = i32(v24 + 0x20);
        u64(v103 + 0x18) = u64(v24 + 0x18);
        i32(v103 + 0x20) = v110;
        r115 = f32(v103) - f32(v103 + 0x18);
        f32(frame.sp) = r115;
        r118 = f32(v103 + 4) - f32(v103 + 0x1C);
        f32(frame.sp + 4) = r118;
        r121 = f32(v103 + 8) - f32(v103 + 0x20);
        f32(frame.sp + 8) = r121;
        r128 = call_f(f_0039C890, 0x222A34, Num(rsqrt(0.25f, r115 * r115 + r118 * r118 + r121 * r121)));
        v78 = i32(v18 + 0x2CC);
        f32(v18 + 0x2D8) = min(r128 * 1.442695f, f32(v18 + 0x2D8));
        if (v78 == -1) {
            v78 = call(f_00355290, 0x222A74, i32(i32(i32(c + 8) + 4)) + 8, 0);
            i32(v18 + 0x2CC) = v78;
        }
    } else {
        if (i32(v18 + 4) == -1) {
            v78 = i32(c + 4);
        } else {
            call(f_00331DF0, 0x22293C, 0x407D78 /* "Leaderboards can only have one static model" */, v69);
            v78 = i32(c + 4);
        }
        i32(v18 + 8) = d;
        i32(v18 + 4) = v78;
    }
    return ret(v78);
}
DECOMP_PORT(002227A8, 0)

static void decomp_00222AA8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v5
    int32_t v1 = i32(self + 4);
    if (v1 == 0) return;
    return tail(f_00222EE8, v1);
}
DECOMP_PORT(00222AA8, 0)

static void decomp_00222AC8(void) {
    Frame frame(0x60);
    int32_t v19 = result();
    const int32_t self = arg(0);
    int32_t v68;
    int32_t v70;
    int32_t v71;
    int32_t v9;
    int32_t v87;
    int32_t v89;
    int32_t v27;
    int32_t v97;
    int32_t v34;
    int32_t v35;
    int32_t v51;
    int32_t v53;
    int32_t v61;
    v9 = i32(self + 4);
    if (v9 != 0) {
        if (!(abs(call_f(f_002114B0, 0x222AF8)) <= 1.1920929e-07f)) {
            v19 = i32(v9 + 0x2D0);
            if (v19 != 0) {
                v19 = call(f_00213260, 0x222B38);
                if (v19 > 0) {
                    v27 = call(f_00213210, 0x222B48, 0);
                    if (i32(v9 + 0x2F8) >= i32(v27 + 0xC)) {
                        v34 = v9 + 0x21C;
                        v51 = 0;
                    } else {
                        i32(v9 + 0x2F4) = 0;
                        v34 = v9 + 0x21C;
                        v35 = call(f_00213210, 0x222B68, 0);
                        i32(v9 + 0x2F8) = i32(v35 + 0xC);
                        call(f_00222ED0, 0x222B78, v9 + 0xC);
                        call(f_00222ED0, 0x222B80, v9 + 0xBC);
                        call(f_00222ED0, 0x222B88, v9 + 0x16C);
                        v51 = 0;
                    }
                    for (;;) {
                        v53 = call(f_00213260, 0x222BCC);
                        if (v51 >= (3 >= v53 ? v53 : 3)) {
                            v68 = i32(v9 + 0x2F4);
                            break;
                        }
                        v61 = call(f_00213210, 0x222BEC, v51);
                        v68 = i32(v9 + 0x2F4);
                        if (i32(v61 + 0xC) != i32(v9 + 0x2F8)) break;
                        if (v68 >= 3) {
                            v70 = 0;
                            goto L222C18;
                        }
                        v71 = i32(v61 + 0x11C);
                        if (call(f_00222D08, 0x222BA8, v9, v71) != 0) {
                            ++v51;
                        } else {
                            call(f_00222CD8, 0x222BC0, v9, i32(v61 + 0x11C), i32(v61 + 4));
                            ++v51;
                        }
                    }
                    v70 = 0;
L222C18:
                    if (v68 > 0) {
                        for (;;) {
                            v87 = v70 * 0xB0;
                            v89 = i32(v9 + v70 * 8 + 0x2DC);
                            ++v70;
                            call(f_00222E20, 0x222C48, v9 + v87 + 0xC, v89);
                            v68 = i32(v9 + 0x2F4);
                            if (v70 >= v68) break;
                        }
                    }
                    if (v68 <= 0) {
                        v19 = call(f_00222ED0, 0x222C84, v34);
                    } else {
                        v97 = call(f_00213238, 0x222C68, i32(v9 + 0x2E0));
                        v19 = call(f_00222D50, 0x222C74, v34, Num(f32(v97 + 0x14)));
                    }
                }
            }
        } else {
            v19 = 1;
        }
    }
    return ret(v19);
}
DECOMP_PORT(00222AC8, 0)

static void decomp_00222CA8(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(00222CA8, 0)

static void decomp_00222CB8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00222CB8, 0)

static void decomp_00222CC0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x408160;
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00222CC0, 0)

static void decomp_00222CD8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self + i32(self + 0x2F4) * 8 + 0x2DC) = b;
    i32(self + i32(self + 0x2F4) * 8 + 0x2E0) = c;
    int32_t v9 = i32(self + 0x2F4);
    i32(self + 0x2F4) = v9 + 1;
    return ret(v9 + 1);
}
DECOMP_PORT(00222CD8, kDiffNoResult)

static void decomp_00222D08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x2F4);
    int32_t i = 0;
    if (v1 > 0) {
        int32_t v4 = i * 8;
        for (;;) {
            ++i;
            if (i32(self + v4 + 0x2DC) == b) return ret(1);
            v4 = i * 8;
            if (i >= v1) break;
        }
    }
    return ret(0);
}
DECOMP_PORT(00222D08, 0)

static void decomp_00222D50(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v17 = to_int(x0 * 0.016666668f);
    if (v17 <= 0) {
        i32(self + 0xAC) = 0;
    } else {
        i32(self + 0xAC) = 1;
        i8(self + 0xA9) = u8(self + 0xA8);
        i8(self + 0xA8) = modulo(v17, 0xA);
    }
    i8(self + 0x7D) = u8(self + 0x7C);
    i32(self + 0x80) = 1;
    i8(self + 0x7C) = quotient(modulo(to_int(x0), 0x3C), 0xA);
    i32(self + 0x54) = 1;
    int32_t v39 = u8(self + 0x50);
    i8(self + 0x50) = modulo(modulo(to_int(x0), 0x3C), 0xA);
    i8(self + 0x51) = v39;
    i32(self + 0x28) = 1;
    int32_t v40 = u8(self + 0x24);
    i8(self + 0x24) = modulo(to_int(x0 * 10.0f), 0xA);
    i8(self + 0x25) = v40;
    return ret(v40);
}
DECOMP_PORT(00222D50, 0)

static void decomp_00222E20(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0xAC) = 0;
    if (b < 0x64) {
        i32(self + 0x80) = 0;
        i32(self + 0x54) = 1;
        i8(self + 0x51) = u8(self + 0x50);
        i8(self + 0x50) = quotient(b, 0xA);
    } else {
        i32(self + 0x80) = 1;
        i8(self + 0x7D) = u8(self + 0x7C);
        i8(self + 0x7C) = quotient(b, 0x64);
        i32(self + 0x54) = 1;
        i8(self + 0x51) = u8(self + 0x50);
        i8(self + 0x50) = quotient(modulo(b, 0x64), 0xA);
    }
    i32(self + 0x28) = 1;
    i8(self + 0x25) = u8(self + 0x24);
    i8(self + 0x24) = modulo(b, 0xA);
    return ret(1);
}
DECOMP_PORT(00222E20, kDiffNoResult)

static void decomp_00222ED0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x28) = 0;
    i32(self + 0xAC) = 0;
    i32(self + 0x54) = 0;
    i32(self + 0x80) = 0;
    return;
}
DECOMP_PORT(00222ED0, 0)

static void decomp_00222EE8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    call(f_0034CC98, 0x222F10, i32(self + 4));
    int32_t v14 = i32(self + 0x2D0);
    if (v14 == 0) return ret(v14);
    Num r20 = call_f(f_0034F4A8, 0x222F28, Num(f32(self + 0x2D8)));
    call(f_0034DFE0, 0x222F34, 8);
    call(f_0034F8D0, 0x222F3C, i32(self + 0x2CC));
    int32_t v30 = 0;
    int32_t v33 = 0;
    for (;;) {
        int32_t v35 = self + v33 + 0xC;
        int32_t v37 = v30 + 1;
        if (i32(v35 + 0x28) != 0) call(f_00223F98, 0x222F68, kKeep, v35);
        if (i32(v35 + 0x54) != 0) call(f_00223F98, 0x222F7C, kKeep, v35 + 0x2C);
        if (i32(v35 + 0x80) != 0) call(f_00223F98, 0x222F90, kKeep, v35 + 0x58);
        if (i32(v35 + 0xAC) != 0) call(f_00223F98, 0x222FA4, kKeep, v35 + 0x84);
        v30 = v37;
        v33 = v30 * 0xB0;
        if (v30 >= 4) {
            call(f_0034F888, 0x222FBC);
            call(f_0034DEC0, 0x222FC4, 8);
            return tail(frame, f_0034F4A8, r20);
        }
    }
}
DECOMP_PORT(00222EE8, 0)

static void decomp_00223008(void) {
    Frame frame(0x70);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v19 = call(f_00211150, 0x223040);
    int32_t v27 = (i32(v19 + 0x3C) & i32(b + 0x2C)) != 0;
    call(f_00359248, 0x223060, c, d, v27);
    return tail(frame, f_00359248, e, f, v27);
}
DECOMP_PORT(00223008, 0)

static void decomp_00223090(void) {
    Frame frame(0x30);
    const int32_t b = arg(1);
    int32_t v6 = b;
    int32_t v7 = call(f_00211150, 0x2230A8);
    int32_t v10 = i32(v7 + 0x3C);
    if (v10 != 0 && v6 != 0) {
        int32_t v12 = i32(v6 + 0x2C);
        for (;;) {
            v7 = v12 & v10;
            if (v7 == 0) {
                v6 = i32(v6 + 0xC);
            } else {
                v7 = call(f_0034CC98, 0x2230D4, i32(v6 + 4));
                v6 = i32(v6 + 0xC);
            }
            if (v6 == 0) break;
            v12 = i32(v6 + 0x2C);
        }
    }
    return ret(v7);
}
DECOMP_PORT(00223090, 0)

static void decomp_002230F8(void) {
    const int32_t b = arg(1);
    int32_t v1 = i32(b + 0x2C);
    i32(b + 0x2C) = 1 << ((v1 - 1) & 0x1F);
    return ret(v1 - 1);
}
DECOMP_PORT(002230F8, 0)

static void decomp_00223110(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223110, 0)

static void decomp_00223118(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00223118, 0)

static void decomp_00223120(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223120, 0)

static void decomp_00223128(void) {
    Frame frame(0x20);
    const int32_t b = arg(1);
    int32_t v17;
    call(f_002243E0, 0x22313C, kKeep, b, frame.sp, frame.sp + 4);
    int32_t v9 = i32(frame.sp + 4);
    if (i32(v9) != -1) {
        int32_t v12 = call(f_00211150, 0x223158);
        v9 = i32(frame.sp + 4);
        v17 = i32(v9) - 1;
        if (((i32(v12 + 0x3C) >> (v17 & 0x1F)) & 1) == 0) return ret(v17);
    }
    v17 = call(f_00225808, 0x223180, v9, i32(frame.sp));
    return ret(v17);
}
DECOMP_PORT(00223128, 0)

static void decomp_00223190(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    int32_t v4 = i32(b + 0x34);
    u64(frame.sp) = u64(b + 0x2C);
    i32(frame.sp + 8) = v4;
    uint64_t v5 = u64(frame.sp);
    int32_t v6 = i32(frame.sp + 8);
    u64(b + 0x2C) = v5;
    i32(b + 0x34) = v6;
    return ret(v5);
}
DECOMP_PORT(00223190, 0)

static void decomp_002231D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(002231D0, 0)

static void decomp_002231D8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v20;
    int32_t v24;
    int32_t v14 = i32(self + 4);
    if (v14 != 0) {
        v20 = c + 0x2C;
        v24 = c + 0x34;
    } else {
        v20 = c + 0x2C;
        int32_t v21 = call(f_0012E870, 0x223224, 0xC, 0x407D18 /* "mlro" */);
        v24 = c + 0x34;
        i32(v21) = 0x408498;
        i32(v21 + 4) = call(f_0012E7D0, 0x223248, 0x180, 0x407CE0 /* "rotator tab" */);
        i32(self + 4) = v21;
        i32(v21 + 8) = 0;
        call(f_00359280, 0x223260, b, v21);
        v14 = i32(self + 4);
    }
    int32_t v39 = i32(v14 + 8);
    Num r40 = f32(v20 + 4);
    int32_t v42 = i32(c + 0x2C);
    if (v39 >= 0x10) {
        call(f_00331DF0, 0x223290, 0x407CF0 /* "trackmod: exceeded rotator limit" */);
        v39 = i32(v14 + 8);
    }
    int32_t v56 = i32(v14 + 4) + v39 * 0x18;
    i32(v56) = v42;
    int32_t v58 = i32(c + 0x28);
    u64(v56 + 4) = u64(c + 0x20);
    i32(v56 + 0xC) = v58;
    f32(v56 + 0x14) = r40;
    int32_t v59 = i32(v14 + 8);
    i32(v56 + 0x10) = v24;
    i32(v14 + 8) = v59 + 1;
    return ret(v59 + 1);
}
DECOMP_PORT(002231D8, 0)

static void decomp_00223300(void) {
    Frame frame(0x30);
    int32_t v11 = result();
    const int32_t b = arg(1);
    int32_t v7 = b;
    if (v7 != 0) {
        int32_t v9 = v7;
        for (;;) {
            v11 = call(f_002243F0, 0x223328, kKeep, v9);
            v7 = i32(v7 + 0xC);
            v9 = v7;
            if (v7 == 0) break;
        }
    }
    return ret(v11);
}
DECOMP_PORT(00223300, 0)

static void decomp_00223348(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223348, 0)

static void decomp_00223350(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00223350, 0)

static void decomp_00223358(void) {
    return tail(f_00331DF0, 0x407CC0 /* "NamedPointTMH: shouldn't draw!" */);
}
DECOMP_PORT(00223358, 0)

static void decomp_00223368(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223368, 0)

static void decomp_00223370(void) {
    Frame frame(0x80);
    const int32_t b = arg(1);
    int32_t v49;
    int32_t i = 0;
    uint64_t v19 = call_wide(f_003A3CC8, 0x2233B8, Num(f32(b + 0x2C)));
    uint64_t v24 = call_wide(f_003A3CC8, 0x2233C4, Num(f32(b + 0x30)));
    uint64_t v29 = call_wide(f_003A3CC8, 0x2233D0, Num(f32(b + 0x34)));
    call(f_00331E48, 0x2233E8, 0x407CA0 /* "named point: "%s", (%f,%f,%f)" */, b + 0x38, v19, v24, v29);
    int32_t v41 = 0x3D2090;
    for (;;) {
        ++i;
        int32_t length = call(f_003A78A0, 0x2233FC, i32(v41));
        v49 = call(f_003A7AB8, 0x22340C, b + 0x38, i32(v41), length);
        if (v49 == 0) {
            v49 = i32(v41 + 4);
            if (v49 != 0) v49 = call_at(v49, 0x223428, b + 0x38, b + 0x2C);
        }
        v41 += 8;
        if (i != 0) return ret(v49);
    }
}
DECOMP_PORT(00223370, 0)

static void decomp_00223458(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223458, 0)

static void decomp_00223460(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x408228;
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00223460, 0)

static void decomp_00223478(void) {
    return tail(f_00331DF0, 0x407C78 /* "FogColorTMH: shouldn't draw!" */);
}
DECOMP_PORT(00223478, 0)

static void decomp_002234F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x408258;
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(002234F8, 0)

static void decomp_00223510(void) {
    return tail(f_00331DF0, 0x407C50 /* "SunIntensityTMH: shouldn't draw!" */);
}
DECOMP_PORT(00223510, 0)

static void decomp_002235A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002235A8, 0)

static void decomp_002235B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x408288;
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(002235B0, 0)

static void decomp_002235C8(void) {
    return tail(f_00331DF0, 0x407C30 /* "ShadowColorTMH: shouldn't draw!" */);
}
DECOMP_PORT(002235C8, 0)

static void decomp_00223610(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4082B8;
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00223610, 0)

static void decomp_00223628(void) {
    return tail(f_00331DF0, 0x407C08 /* "AmbientColorTMH: shouldn't draw!" */);
}
DECOMP_PORT(00223628, 0)

static void decomp_00223690(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4082E8;
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00223690, 0)

static void decomp_00223850(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223850, 0)

static void decomp_00223A58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x408348;
    i32(self + 0x3C) = 0;
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00223A58, 0)

static void decomp_00223A70(void) {
    Frame frame(0x30);
    int32_t v11 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = b;
    if (v7 != 0) {
        int32_t v9 = v7;
        for (;;) {
            v11 = call(f_00224878, 0x223A98, self, v9);
            v7 = i32(v7 + 0xC);
            v9 = v7;
            if (v7 == 0) break;
        }
    }
    return ret(v11);
}
DECOMP_PORT(00223A70, 0)

static void decomp_00223AB8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x408378;
    call(f_00351320, 0x223AE4, i32(self + 4));
    return tail(frame, f_00223D00, self, b);
}
DECOMP_PORT(00223AB8, 0)

static void decomp_00223B00(void) {
    Frame frame(0x50);
    const int32_t b = arg(1);
    int32_t v6 = b;
    call(f_002217A8, 0x223B18, frame.sp);
    call(f_0034C1F0, 0x223B20, frame.sp);
    call(f_0034F760, 0x223B28);
    call(f_0034DFE0, 0x223B30, 8);
    if (v6 != 0) {
        for (;;) {
            call(f_0034CC98, 0x223B40, i32(v6 + 4));
            v6 = i32(v6 + 0xC);
            if (v6 == 0) break;
        }
    }
    return ret(call(f_0034F710, 0x223B54));
}
DECOMP_PORT(00223B00, 0)

static void decomp_00223B68(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00223B68, 0)

static void decomp_00223B70(void) {
    Frame frame(0x50);
    const int32_t b = arg(1);
    int32_t v6 = b;
    call(f_002217A8, 0x223B88, frame.sp);
    int32_t v11 = call(f_0034C1F0, 0x223B90, frame.sp);
    for (;;) {
        if (v6 == 0) return ret(v11);
        call(f_00223BC0, 0x223BA0, i32(v6 + 4));
        v11 = call(f_0034CC98, 0x223BAC, i32(i32(v6) + 4));
        v6 = i32(v6 + 8);
    }
}
DECOMP_PORT(00223B70, 0)

static void decomp_00223BC0(void) {
    Frame frame(0x20);
    int32_t v13 = result();
    const int32_t self = arg(0);
    int32_t v5 = self;
    for (;;) {
        if (v5 == 0) return ret(v13);
        call(f_00223BC0, 0x223BE0, i32(v5 + 4));
        v13 = call(f_0034CC98, 0x223BEC, i32(i32(v5) + 4));
        v5 = i32(v5 + 8);
    }
}
DECOMP_PORT(00223BC0, kDiffNoResult)

static void decomp_00223C00(void) {
    Frame frame(0x50);
    const int32_t b = arg(1);
    int32_t v6 = b;
    call(f_002217A8, 0x223C18, frame.sp);
    int32_t v11 = call(f_0034C1F0, 0x223C20, frame.sp);
    if (v6 != 0) {
        for (;;) {
            v11 = call(f_0034CC98, 0x223C30, i32(v6 + 4));
            v6 = i32(v6 + 0xC);
            if (v6 == 0) break;
        }
    }
    return ret(v11);
}
DECOMP_PORT(00223C00, 0)

static void decomp_00223C48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00223C48, 0)

static void decomp_00223C50(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t b = arg(1);
    int32_t v4 = b;
    if (v4 != 0) {
        for (;;) {
            v7 = call(f_0034CC98, 0x223C70, i32(v4 + 4));
            v4 = i32(v4 + 0xC);
            if (v4 == 0) break;
        }
    }
    return ret(v7);
}
DECOMP_PORT(00223C50, 0)

static void decomp_00223C90(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(00223C90, 0)

static void decomp_00223C98(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v3 = i32(self);
    return ret(call_at(i32(v3 + 0x28), 0x223CB8, self, c, b, kKeep, v3));
}
DECOMP_PORT(00223C98, 0)

static void decomp_00223CC8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223CC8, 0)

static void decomp_00223CD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223CD0, 0)

static void decomp_00223CD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223CD8, 0)

static void decomp_00223CE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223CE0, 0)

static void decomp_00223CE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223CE8, 0)

static void decomp_00223CF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223CF0, 0)

static void decomp_00223CF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223CF8, 0)

static void decomp_00223D00(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4084B0;
    if ((b & 1) == 0) return ret(0x4084B0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00223D00, 0)

static void decomp_00223D28(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12 = call(f_00359198, 0x223D50, b, i32(self + 8));
    if (v12 != 0) {
        int32_t v16 = i32(self + 4);
        int32_t v17 = call(f_0034FC68, 0x223D60);
        v12 = v17 + 0x24;
        Num r25 = f32(v16 + 0x24) - f32(v17 + 0x24);
        f32(frame.sp) = r25;
        Num r29 = f32(v16 + 0x28) - f32(v12 + 4);
        f32(frame.sp + 4) = r29;
        Num r32 = f32(v16 + 0x2C) - f32(v12 + 8);
        f32(frame.sp + 8) = r32;
        if (!(r25 * f32(v16 + 0x18) + r29 * f32(v16 + 0x1C) + r32 * f32(v16 + 0x20) < 0.0f)) v12 = call(f_003591D0, 0x223DE0, b, i32(self + 8));
    }
    return ret(v12);
}
DECOMP_PORT(00223D28, 0)

static void decomp_00223DF8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00224E20, self, b);
}
DECOMP_PORT(00223DF8, 0)

static void decomp_00223E00(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(self + 4);
    int32_t v10 = call(f_00359198, 0x223E20, b, i32(self + 8));
    return tail(frame, f_00326380, v8, v10);
}
DECOMP_PORT(00223E00, 0)

static void decomp_00223E38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00224E20, self, b);
}
DECOMP_PORT(00223E38, 0)

static void decomp_00223E40(void) {
    return ret(4);
}
DECOMP_PORT(00223E40, 0)

static void decomp_00223E48(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    int32_t i = 0;
    int32_t j = 0;
    if (i32(self + 0x544) <= 0) {
        v33 = 0 - j;
    } else {
        for (;;) {
            int32_t v21 = i * 0x1C;
            int32_t v27 = j * 4;
            if (call(f_00359198, 0x223E9C, b, i32(self + v21 + 0x1C)) != 0) {
                i32(frame.sp + v27) = self + v21 + 4;
                ++j;
            }
            ++i;
            if (i >= i32(self + 0x544)) {
                v33 = 0 - j;
                if (j <= 0) break;
                int32_t v34 = frame.sp;
                int32_t v35 = v33 & 3;
                int32_t v36 = j;
                if (v35 != 0) {
                    if (v35 < 3) {
                        int32_t v40 = i32(frame.sp);
                        if (v35 < 2) {
                            v36 = j - 1;
                            call(f_00222730, 0x223F00, v40);
                            v34 = frame.sp + 4;
                        }
                        int32_t v44 = i32(v34);
                        --v36;
                        v34 += 4;
                        call(f_00222730, 0x223F14, v44);
                    }
                    int32_t v48 = i32(v34);
                    --v36;
                    v34 += 4;
                    v33 = call(f_00222730, 0x223F24, v48);
                    if (v36 == 0) break;
                }
                int32_t v52 = i32(v34);
                for (;;) {
                    v36 -= 4;
                    call(f_00222730, 0x223F3C, v52);
                    call(f_00222730, 0x223F44, i32(v34 + 4));
                    call(f_00222730, 0x223F4C, i32(v34 + 8));
                    int32_t v64 = i32(v34 + 0xC);
                    v34 += 0x10;
                    v33 = call(f_00222730, 0x223F58, v64);
                    if (v36 == 0) return ret(v33);
                    v52 = i32(v34);
                }
            }
        }
    }
    return ret(v33);
}
DECOMP_PORT(00223E48, 0)

static void decomp_00223F88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00223F88, 0)

static void decomp_00223F90(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00224E20, self, b);
}
DECOMP_PORT(00223F90, 0)

static void decomp_00223F98(void) {
    Frame frame(0x130);
    const int32_t b = arg(1);
    int32_t v95;
    int32_t v15 = i32(b + 8);
    u64(frame.sp) = u64(b);
    i32(frame.sp + 8) = v15;
    int32_t v17 = i32(b + 0x14);
    u64(frame.sp + 0x20) = u64(b + 0xC);
    i32(frame.sp + 0x28) = v17;
    int32_t v20 = i32(b + 0x20);
    u64(frame.sp + 0x40) = u64(b + 0x18);
    i32(frame.sp + 0x48) = v20;
    int32_t v21 = u8(b + 0x24);
    Num r27 = f32(frame.sp + 0x40) - f32(frame.sp);
    Num r29 = f32(frame.sp + 0x44) - f32(frame.sp + 4);
    Num r31 = f32(frame.sp + 0x48) - f32(frame.sp + 8);
    int32_t v36 = u8(b + 0x25);
    f32(frame.sp + 0x80) = r27;
    f32(frame.sp + 0x60) = f32(frame.sp + 0x20) + r27;
    f32(frame.sp + 0x64) = f32(frame.sp + 0x24) + r29;
    f32(frame.sp + 0x68) = f32(frame.sp + 0x28) + r31;
    f32(frame.sp + 0x84) = r29;
    f32(frame.sp + 0x88) = r31;
    i32(frame.sp + 0x14) = (int32_t)0xFF000000u;
    i32(frame.sp + 0x74) = (int32_t)0xFF000000u;
    i32(frame.sp + 0x34) = (int32_t)0xFF000000u;
    i32(frame.sp + 0x54) = (int32_t)0xFF000000u;
    if ((v21 & 0xFF) == (v36 & 0xFF)) {
        int32_t v99 = u8(b + 0x24);
        i32(frame.sp + 0x70) = -1;
        i32(frame.sp + 0x10) = -1;
        i32(frame.sp + 0x50) = -1;
        i32(frame.sp + 0x30) = -1;
        int32_t v109 = (-1 < v99 ? v99 : v99 + 3) >> 2;
        Num r119 = to_float(v109) * 0.25f;
        Num r120 = to_float(v99 - v109 * 4) * 0.25f;
        Num r121 = r119 + 0.25f;
        Num r122 = r120 + 0.25f;
        f32(frame.sp + 0x58) = r120;
        f32(frame.sp + 0x18) = r120;
        f32(frame.sp + 0x78) = r122;
        f32(frame.sp + 0x38) = r122;
        f32(frame.sp + 0x3C) = r119;
        f32(frame.sp + 0x1C) = r119;
        f32(frame.sp + 0x7C) = r121;
        f32(frame.sp + 0x5C) = r121;
        int32_t v125 = i32(0x407DD8);
        u64(frame.sp + 0x90) = u64(0x407DD0);
        i32(frame.sp + 0x98) = v125;
        v95 = call(f_0034DB70, 0x2242D4, frame.sp, kKeep, frame.sp + 0x90, 6);
    } else {
        int32_t v40 = u8(b + 0x25);
        i32(frame.sp + 0x70) = (int32_t)0x80FFFFFFu;
        i32(frame.sp + 0x50) = (int32_t)0x80FFFFFFu;
        i32(frame.sp + 0x30) = (int32_t)0x80FFFFFFu;
        i32(frame.sp + 0x10) = (int32_t)0x80FFFFFFu;
        int32_t v52 = (-1 < v40 ? v40 : v40 + 3) >> 2;
        Num r62 = to_float(v52) * 0.25f;
        Num r63 = to_float(v40 - v52 * 4) * 0.25f;
        Num r64 = r62 + 0.25f;
        Num r65 = r63 + 0.25f;
        f32(frame.sp + 0x58) = r63;
        f32(frame.sp + 0x18) = r63;
        f32(frame.sp + 0x78) = r65;
        f32(frame.sp + 0x38) = r65;
        f32(frame.sp + 0x3C) = r62;
        f32(frame.sp + 0x1C) = r62;
        f32(frame.sp + 0x7C) = r64;
        f32(frame.sp + 0x5C) = r64;
        int32_t v68 = i32(0x407DD8);
        u64(frame.sp + 0x90) = u64(0x407DD0);
        i32(frame.sp + 0x98) = v68;
        call(f_0034DB70, 0x224158, frame.sp, kKeep, frame.sp + 0x90, 6);
        int32_t v73 = u8(b + 0x24);
        i32(frame.sp + 0x70) = (int32_t)0x80FFFFFFu;
        i32(frame.sp + 0x10) = (int32_t)0x80FFFFFFu;
        i32(frame.sp + 0x50) = (int32_t)0x80FFFFFFu;
        i32(frame.sp + 0x30) = (int32_t)0x80FFFFFFu;
        int32_t v78 = (-1 < v73 ? v73 : v73 + 3) >> 2;
        Num r87 = to_float(v78) * 0.25f;
        Num r88 = to_float(v73 - v78 * 4) * 0.25f;
        Num r89 = r87 + 0.25f;
        Num r90 = r88 + 0.25f;
        f32(frame.sp + 0x58) = r88;
        f32(frame.sp + 0x18) = r88;
        f32(frame.sp + 0x78) = r90;
        f32(frame.sp + 0x38) = r90;
        f32(frame.sp + 0x3C) = r87;
        f32(frame.sp + 0x1C) = r87;
        f32(frame.sp + 0x7C) = r89;
        f32(frame.sp + 0x5C) = r89;
        int32_t v93 = i32(0x407DD8);
        u64(frame.sp + 0x90) = u64(0x407DD0);
        i32(frame.sp + 0x98) = v93;
        v95 = call(f_0034DB70, 0x224204, frame.sp, kKeep, frame.sp + 0x90, 6);
    }
    return ret(v95);
}
DECOMP_PORT(00223F98, kDiffNoResult)
