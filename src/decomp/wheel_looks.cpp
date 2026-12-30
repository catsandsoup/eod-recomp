// How wheels look: classes, sizes, dirt, and wheels that came off.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_001326F8(void), f_00134D60(void);
void f_00134DD0(void), f_00211318(void), f_00212060(void), f_00213578(void), f_00213E80(void), f_00213E88(void), f_00213F28(void);
void f_00213FE0(void), f_0021F240(void), f_0021F3A0(void), f_0021F780(void), f_0021F988(void), f_0021FA98(void), f_0021FBF0(void);
void f_0021FD38(void), f_00220740(void), f_00220788(void), f_00220C30(void), f_00220F38(void), f_00220FA8(void), f_00220FB8(void);
void f_00221020(void), f_002210B8(void), f_002211D0(void), f_002214D8(void), f_00221510(void), f_0030A5F8(void), f_00331DF0(void);
void f_0034B720(void), f_0034B808(void), f_0034B968(void), f_0034BDA8(void), f_0034CA70(void), f_0034CB98(void), f_0034CE78(void);
void f_0034CEF0(void), f_0034F620(void), f_0034F710(void), f_0034F760(void), f_0034FA48(void), f_0034FC68(void), f_0039BB28(void);
void f_0039BD68(void), f_003A5FD0(void), f_003A7068(void), f_003A70E0(void), f_003A72D8(void), f_003A74B8(void), f_003A7C70(void);
}

using namespace decomp_lang;

static void decomp_0021F190(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = call(f_003A7C70, 0x21F1A8, self, b, 0x20);
    i32(self + 0x28) = 0;
    i8(self + 0x1F) = 0;
    return ret(v8);
}
DECOMP_PORT(0021F190, kDiffNoResult)

static void decomp_0021F1C0(void) {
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
DECOMP_PORT(0021F1C0, 0)

static void decomp_0021F1E8(void) {
    Frame frame(0x10);
    call(f_0021F988, 0x21F1F8);
    return tail(frame, f_00220C30);
}
DECOMP_PORT(0021F1E8, kDiffNoResult)

static void decomp_0021F208(void) {
    Frame frame(0x10);
    call(f_002210B8, 0x21F218);
    return tail(frame, f_0021FA98);
}
DECOMP_PORT(0021F208, kDiffNoResult)

static void decomp_0021F228(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v5
    if (self == 0) return;
    return tail(f_0021FD38, self, 3);
}
DECOMP_PORT(0021F228, 0)

static void decomp_0021F240(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t i = 0;
    int32_t v18 = self + 0x28;
    int32_t v25 = 0x400000 /* "rdtrdmg.sfx" */;
    for (;;) {
        call(f_003A7068, 0x21F350, frame.sp, v25 + 0x78A8, i);
        v25 = call_at(i32(i32(b) + 0xC), 0x21F364, b, frame.sp);
        if (v25 == 0) break;
        i32(frame.sp + 0x40) = 0;
        int32_t v45 = i8(0x4078B1);
        i8(frame.sp + 0x20) = i8(0x4078B0);
        i8(frame.sp + 0x21) = v45;
        call(f_003A5FD0, 0x21F2BC, frame.sp + 0x22, 0, 0x1E);
        int32_t v55 = call_at(i32(i32(b) + 0x14), 0x21F2D0, b, frame.sp);
        if (call(f_003A70E0, 0x21F2E4, v55, 0x4078B8 /* "%f %s" */, frame.sp + 0x40, frame.sp + 0x20) != 2) {
            int32_t v74 = call_at(i32(i32(b) + 0x14), 0x21F2FC, b, frame.sp);
            call(f_00331DF0, 0x21F30C, 0x4078C0 /* "wheelmod: bad lod entry in %s: %s" */, c, v74);
        }
        Num r83 = f32(frame.sp + 0x40);
        ++i;
        f32(v18 + 8) = r83 * r83;
        i32(v18 + 0xC) = call(f_003A74B8, 0x21F328, frame.sp + 0x20, 0x79) != 0;
        v18 += 0x10;
        v25 = 0x400000 /* "rdtrdmg.sfx" */;
        if (i >= 8) break;
    }
    i32(self + 0xA8) = i;
    return ret(v25);
}
DECOMP_PORT(0021F240, kDiffNoResult)

static void decomp_0021F3A0(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v135;
    int32_t v16;
    int32_t v21;
    int32_t j;
    int32_t v151;
    int32_t v157;
    int32_t v162;
    int32_t v164;
    int32_t v167;
    int32_t v44;
    int32_t v180;
    int32_t v55;
    int32_t v56;
    int32_t i;
    int32_t v72;
    int32_t v78;
    int32_t v83;
    int32_t v85;
    int32_t v88;
    int32_t v214;
    int32_t v216;
    int32_t v223;
    int32_t v101;
    int32_t v237;
    v16 = 0;
    v21 = i32(i32(b) + 0x14);
    i32(frame.sp + 0x74) = 0;
    i32(frame.sp + 0x70) = call_at(v21, 0x21F3F4, b, 0x407918 /* "base" */);
    if (i32(self + 0xA8) > 0) {
        i32(frame.sp + 0x80) = self + 0x28;
        i32(frame.sp + 0x84) = self + 0x2C;
        for (;;) {
            call(f_003A7068, 0x21F42C, frame.sp, 0x407920 /* "%s%d.mod" */, i32(frame.sp + 0x70), v16);
            if (call(f_001326F8, 0x21F434, frame.sp) == 0) {
                v44 = i32(frame.sp + 0x70);
                if (v16 == 0) {
                    call(f_003A7068, 0x21F454, frame.sp, 0x407950 /* "%s1.mod" */, v44);
                    i32(frame.sp + 0x74) = 1;
                }
            }
            if (v16 == 1) {
                v55 = 0x10;
                if (i32(frame.sp + 0x74) != 0) {
                    v56 = 2;
                    goto L21F6B4;
                }
            }
            if (call_at(i32(i32(b) + 0x54), 0x21F490, b, 0x407958 /* "slow_remap" */) == 0) {
                v56 = v16 + 1;
                v55 = v16 * 0x10;
                v135 = i32(b);
            } else {
                i = 0;
                v72 = call_at(i32(i32(b) + 0x54), 0x21F4AC, b, 0x407958 /* "slow_remap" */);
                i32(frame.sp + 0x78) = i32(self + 0x10);
                v78 = call(f_0034B720, 0x21F4C0, frame.sp);
                v56 = v16 + 1;
                if (i32(v78) <= 0) {
                    v55 = v16 * 0x10;
                } else {
                    v55 = v16 * 0x10;
                    v83 = i32(v78 + 4);
                    for (;;) {
                        v85 = i32(v72);
                        v88 = i32(i * 4 + v83);
                        if (call_at(i32(v85 + 0xC), 0x21F4FC, v72, v88 + 8, v85) != 0) {
                            v101 = call_at(i32(i32(v72) + 0x14), 0x21F514, v72, v88 + 8);
                            call(f_003A5FD0, 0x21F528, frame.sp + 0x40, 0, 0x2C);
                            call(f_003A7C70, 0x21F538, frame.sp + 0x40, v88 + 8, 0x10);
                            i8(frame.sp + 0x4F) = 0;
                            call(f_003A7C70, 0x21F54C, frame.sp + 0x54, v101, 0x10);
                            i8(frame.sp + 0x63) = 0;
                            i32(frame.sp + 0x50) = i32(frame.sp + 0x78);
                            call(f_0034CA70, 0x21F564, frame.sp + 0x40, 1);
                        }
                        ++i;
                        if (i >= i32(v78)) break;
                        v83 = i32(v78 + 4);
                    }
                }
                call(f_0034B808, 0x21F58C, v78);
                v135 = i32(b);
            }
            if (call_at(i32(v135 + 0x54), 0x21F5B8, b, 0x407968 /* "fast_remap" */) != 0) {
                j = 0;
                v151 = call_at(i32(i32(b) + 0x54), 0x21F5D4, b, 0x407968 /* "fast_remap" */);
                i32(frame.sp + 0x7C) = i32(self + 0x14);
                v157 = call(f_0034B720, 0x21F5E8, frame.sp);
                if (i32(v157) > 0) {
                    v162 = i32(v157 + 4);
                    for (;;) {
                        v164 = i32(v151);
                        v167 = i32(j * 4 + v162);
                        if (call_at(i32(v164 + 0xC), 0x21F624, v151, v167 + 8, v164) != 0) {
                            v180 = call_at(i32(i32(v151) + 0x14), 0x21F63C, v151, v167 + 8);
                            call(f_003A5FD0, 0x21F650, frame.sp + 0x40, 0, 0x2C);
                            call(f_003A7C70, 0x21F660, frame.sp + 0x40, v167 + 8, 0x10);
                            i8(frame.sp + 0x4F) = 0;
                            call(f_003A7C70, 0x21F674, frame.sp + 0x54, v180, 0x10);
                            i8(frame.sp + 0x63) = 0;
                            i32(frame.sp + 0x50) = i32(frame.sp + 0x7C);
                            call(f_0034CA70, 0x21F68C, frame.sp + 0x40, 1);
                        }
                        ++j;
                        if (j >= i32(v157)) break;
                        v162 = i32(v157 + 4);
                    }
                }
                call(f_0034B808, 0x21F6A8, v157);
                v214 = i32(self + 0x10);
                goto L21F6B8;
            }
L21F6B4:
            v214 = i32(self + 0x10);
L21F6B8:
            v16 = v56;
            v216 = call(f_0034CEF0, 0x21F6C4, frame.sp, v214);
            i32(i32(frame.sp + 0x80) + v55) = v216;
            v223 = call(f_0034CEF0, 0x21F6DC, frame.sp, i32(self + 0x14));
            i32(i32(frame.sp + 0x84) + v55) = v223;
            if (v16 >= i32(self + 0xA8)) break;
        }
    }
    if (!(abs(f32(self + 0x20)) <= 1.1920929e-07f)) {
        v237 = call(f_0034CB98, 0x21F734, i32(self + 0x28), frame.sp);
        f32(self + 0x24) = f32(self + 0x20) / (f32(frame.sp + 4) - f32(frame.sp));
    } else {
        v237 = 1;
    }
    return ret(v237);
}
DECOMP_PORT(0021F3A0, kDiffNoResult)

static void decomp_0021F780(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A7C70, 0x21F7AC, self, b, 0x10);
    i8(self + 0xF) = 0;
    call(f_003A7068, 0x21F7C4, frame.sp, 0x407988 /* "%s.val" */, b);
    if (call(f_001326F8, 0x21F7CC, frame.sp) == 0) call(f_00331DF0, 0x21F7E4, 0x407990 /* "wheelmod: invalid wheel class '%s'" */, b);
    int32_t v37 = call(f_00134DD0, 0x21F7F8, frame.sp);
    int32_t v47 = call_at(i32(i32(v37) + 8), 0x21F814, v37, 0x4079B8 /* "dimensions" */);
    Num r59 = call_f_at(i32(i32(v47) + 0x24), 0x21F830, v47, 0x407858 /* "tire_diameter" */);
    int32_t v64 = i32(i32(v47) + 0x24);
    f32(self + 0x18) = r59 * 0.0127f;
    Num r69 = call_f_at(v64, 0x21F850, v47, 0x407868 /* "rim_diameter" */);
    int32_t v74 = i32(i32(v47) + 0x24);
    f32(self + 0x1C) = r69 * 0.0127f;
    Num r79 = call_f_at(v74, 0x21F870, v47, 0x407878 /* "width" */);
    int32_t v89 = i32(i32(v37) + 8);
    f32(self + 0x24) = 1.0f;
    f32(self + 0x20) = r79 * 0.0254f;
    int32_t v92 = call_at(v89, 0x21F8A8, v37, 0x4079C8 /* "lod" */);
    call(f_0021F240, 0x21F8B8, self, v92, frame.sp);
    int32_t v108 = call_at(i32(i32(v37) + 8), 0x21F8D4, v37, 0x407978 /* "model" */);
    call(f_0021F3A0, 0x21F8E0, self, v108);
    if (call_at(i32(i32(v37) + 0x10), 0x21F8FC, v37, 0x4079D0 /* "shadow" */) == 0) {
        i32(self + 0xAC) = -1;
    } else {
        int32_t v131 = call_at(i32(i32(v37) + 8), 0x21F914, v37, 0x4079D0 /* "shadow" */);
        int32_t v140 = call_at(i32(i32(v131) + 0x14), 0x21F92C, v131, 0x407978 /* "model" */);
        int32_t v144 = call(f_0034CE78, 0x21F934, v140);
        int32_t v147 = i32(v131);
        i32(self + 0xAC) = v144;
        f32(self + 0xB0) = call_f_at(i32(v147 + 0x24), 0x21F950, v131, 0x407980 /* "dist" */);
    }
    return ret(call(f_00134D60, 0x21F968, v37));
}
DECOMP_PORT(0021F780, kDiffNoResult)

static void decomp_0021F988(void) {
    Frame frame(0x20);
    int32_t v24;
    i32(0x3D1E08) = call(f_0012E7D0, 0x21F9A4, 0x5A0, 0x407A30 /* "wheelmod class tab" */);
    i32(0x3D1E0C) = 0;
    int32_t i = 0;
    for (;;) {
        int32_t v22 = i * 2;
        v24 = i32(0x3D1E08) + i * 0xB4;
        i32(v24 + 0x14) = v22 + 1;
        i8(v24) = 0;
        i32(v24 + 0x10) = v22;
        i32(v24 + 0x28) = -1;
        i32(v24 + 0x2C) = -1;
        f32(v24 + 0x30) = -1.0f;
        i32(v24 + 0x34) = 0;
        i32(v24 + 0x38) = -1;
        i32(v24 + 0x3C) = -1;
        f32(v24 + 0x40) = -1.0f;
        i32(v24 + 0x44) = 0;
        i32(v24 + 0x48) = -1;
        i32(v24 + 0x4C) = -1;
        f32(v24 + 0x50) = -1.0f;
        i32(v24 + 0x54) = 0;
        i32(v24 + 0x58) = -1;
        i32(v24 + 0x5C) = -1;
        f32(v24 + 0x60) = -1.0f;
        i32(v24 + 0x64) = 0;
        i32(v24 + 0x68) = -1;
        i32(v24 + 0x6C) = -1;
        f32(v24 + 0x70) = -1.0f;
        i32(v24 + 0x74) = 0;
        i32(v24 + 0x78) = -1;
        i32(v24 + 0x7C) = -1;
        f32(v24 + 0x80) = -1.0f;
        i32(v24 + 0x84) = 0;
        i32(v24 + 0x88) = -1;
        i32(v24 + 0x8C) = -1;
        f32(v24 + 0x90) = -1.0f;
        i32(v24 + 0x94) = 0;
        i32(v24 + 0x98) = -1;
        i32(v24 + 0x9C) = -1;
        f32(v24 + 0xA0) = -1.0f;
        i32(v24 + 0xA4) = 0;
        i32(v24 + 0xA8) = 0;
        ++i;
        i32(v24 + 0xAC) = -1;
        if (i >= 8) return ret(v24);
    }
}
DECOMP_PORT(0021F988, kDiffNoResult)

static void decomp_0021FA98(void) {
    Frame frame(0x90);
    int32_t v23;
    int32_t v31;
    int32_t v56;
    int32_t v59;
    int32_t v5 = i32(0x3D1E0C);
    int32_t v6 = 0;
    if (v5 <= 0) {
        v59 = i32(0x3D1E08);
    } else {
        v5 = 0xB4;
        for (;;) {
            int32_t i = 0;
            int32_t v20 = i32(0x3D1E08) + v6 * v5;
            if (i32(v20 + 0xA8) <= 0) {
                v23 = v6 + 1;
            } else {
                v23 = v6 + 1;
                int32_t v24 = i * 0x10;
                for (;;) {
                    int32_t v26 = v24 + v20 + 0x28;
                    int32_t v27 = i32(v26);
                    if (v27 == -1) {
                        v31 = i32(v26 + 4);
                    } else {
                        call(f_0034B968, 0x21FB1C, v27);
                        v31 = i32(v26 + 4);
                    }
                    if (v31 != -1) call(f_0034B968, 0x21FB30, v31);
                    ++i;
                    v24 = i * 0x10;
                    if (i >= i32(v6 * 0xB4 + i32(0x3D1E08) + 0xA8)) break;
                }
            }
            int32_t v51 = i32(v6 * 0xB4 + i32(0x3D1E08) + 0xAC);
            if (v51 == -1) {
                v56 = i32(0x3D1E0C);
            } else {
                call(f_0034B968, 0x21FB88, v51);
                v56 = i32(0x3D1E0C);
            }
            v6 = v23;
            v5 = 0xB4;
            if (v6 >= v56) {
                v59 = i32(0x3D1E08);
                break;
            }
        }
    }
    if (v59 == 0) {
        i32(0x3D1E08) = 0;
    } else {
        v5 = call(f_0012DC38, 0x21FBBC, v59);
        i32(0x3D1E08) = 0;
    }
    i32(0x3D1E0C) = 0;
    return ret(v5);
}
DECOMP_PORT(0021FA98, kDiffNoResult)

static void decomp_0021FBF0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t v35;
    int32_t v37;
    int32_t i;
    int32_t v19;
    int32_t v20;
    int32_t v25;
    int32_t v28;
    i = 0;
    if (i32(0x3D1E0C) <= 0) {
        v19 = self + 0x14;
        v20 = self + 0x38;
        v35 = i32(0x3D1E0C);
    } else {
        v19 = self + 0x14;
        v20 = self + 0x38;
        for (;;) {
            v25 = i * 0xB4;
            v28 = call(f_003A72D8, 0x21FC54, i32(0x3D1E08) + v25, b);
            v32 = i32(0x3D1E0C);
            if (v28 == 0) {
                v37 = i32(0x3D1E08) + v25;
                goto L21FCB4;
            }
            ++i;
            if (i >= v32) {
                v35 = i32(0x3D1E0C);
                break;
            }
        }
    }
    i32(0x3D1E0C) = v35 + 1;
    v37 = i32(0x3D1E08) + v35 * 0xB4;
    call(f_0021F780, 0x21FCB4, v37, b);
L21FCB4:
    i32(self) = v37;
    f32(self + 0x14) = 1.0f;
    f32(v19 + 0x20) = 1.0f;
    i32(v19 + 4) = 0;
    i32(v19 + 8) = 0;
    i32(v19 + 0xC) = 0;
    f32(v19 + 0x10) = 1.0f;
    i32(v19 + 0x14) = 0;
    i32(v19 + 0x18) = 0;
    i32(v19 + 0x1C) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0xC) = -1;
    i32(self + 0x10) = 1;
    i32(v20 + 8) = 0;
    i32(self + 4) = 0;
    i32(self + 8) = -1;
    i32(v20 + 4) = 0;
    return ret(self);
}
DECOMP_PORT(0021FBF0, 0)

static void decomp_0021FD38(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(self + 0x10) == 0) call(f_00220FB8, 0x21FD60, self);
    int32_t v13 = b & 1;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0021FD38, 0)

static void decomp_0021FD90(void) {
    Frame frame(0x180);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v18;
    int32_t v22;
    int32_t v36;
    int32_t v38;
    Num r41;
    int32_t v43;
    int32_t v47;
    Num r48;
    Num r51;
    Num r52;
    Num r53;
    Num r58;
    Num r59;
    Num r60;
    Num r64;
    Num r65;
    Num r66;
    Num r70;
    Num r71;
    uint64_t v109;
    uint64_t v110;
    uint64_t v111;
    Num r113;
    Num r114;
    Num r118;
    Num r123;
    Num r128;
    Num r133;
    Num r136;
    Num r137;
    Num r138;
    Num r139;
    Num r140;
    Num r141;
    Num r142;
    Num r143;
    Num r144;
    Num r148;
    Num r152;
    Num r156;
    Num r157;
    Num r158;
    Num r159;
    Num r163;
    Num r167;
    Num r182;
    Num r187;
    Num r189;
    Num r190;
    Num r191;
    Num r192;
    Num r193;
    Num r194;
    Num r195;
    Num r196;
    Num r197;
    Num r198;
    Num r201;
    Num r202;
    Num r208;
    Num r209;
    Num r210;
    Num r211;
    Num r214;
    Num r217;
    Num r218;
    Num r221;
    Num r222;
    Num r223;
    Num r226;
    Num r229;
    Num r232;
    Num r233;
    Num r234;
    Num r235;
    Num r236;
    Num r243;
    Num r247;
    Num r248;
    Num r249;
    Num r253;
    Num r257;
    Num r270;
    Num r279;
    Num r284;
    Num r289;
    Num r294;
    Num r297;
    Num r298;
    Num r299;
    Num r300;
    Num r301;
    Num r302;
    Num r303;
    Num r304;
    Num r305;
    Num r309;
    Num r313;
    Num r317;
    Num r318;
    Num r319;
    Num r320;
    Num r324;
    Num r328;
    Num r343;
    Num r347;
    Num r349;
    Num r350;
    Num r351;
    Num r352;
    Num r353;
    Num r354;
    Num r355;
    Num r356;
    Num r357;
    Num r358;
    Num r361;
    Num r362;
    Num r368;
    Num r369;
    Num r370;
    Num r371;
    Num r374;
    Num r377;
    Num r378;
    Num r381;
    Num r382;
    Num r383;
    Num r386;
    Num r389;
    Num r392;
    Num r393;
    Num r394;
    Num r395;
    Num r396;
    Num r403;
    Num r407;
    Num r408;
    Num r409;
    Num r413;
    Num r417;
    v18 = i32(b + 0x54);
    if ((v18 & 0x80) == 0) {
        if ((v18 & 0x10) == 0) {
            if ((v18 & 0x40) == 0) {
                i32(self + 4) = 0;
            } else {
                i32(self + 4) = 1;
            }
        } else {
            i32(self + 4) = 2;
        }
        if (30.0f < f32(b + 0x24)) i32(self + 4) = i32(self + 4) | 0x10;
        v36 = i32(b + 8);
        u64(frame.sp) = u64(b);
        i32(frame.sp + 8) = v36;
        v38 = 0;
        r41 = call_f(f_002214D8, 0x21FE64, self);
        v43 = i32(self + 0xC);
        f32(frame.sp + 4) = f32(frame.sp + 4) + r41;
        if (v43 != 0) {
            v47 = self + 0x38;
            if (v43 != 2) goto L21FE8C;
        }
        v38 = 1;
        v47 = self + 0x38;
L21FE8C:
        r48 = f32(frame.sp + 4);
        if (v47 != frame.sp) {
            r70 = f32(frame.sp + 8);
            r71 = f32(frame.sp);
            f32(self + 0x38) = r71 * f32(c) + r48 * f32(c + 0xC) + r70 * f32(c + 0x18);
            f32(v47 + 4) = r71 * f32(c + 4) + r48 * f32(c + 0x10) + r70 * f32(c + 0x1C);
            f32(v47 + 8) = f32(frame.sp) * f32(c + 8) + f32(frame.sp + 4) * f32(c + 0x14) + f32(frame.sp + 8) * f32(c + 0x20);
        } else {
            r51 = f32(frame.sp);
            r52 = f32(frame.sp + 4);
            r53 = f32(frame.sp + 8);
            r58 = f32(c + 4);
            r59 = f32(c + 0x1C);
            r60 = f32(c + 0x10);
            r64 = f32(c + 8);
            r65 = f32(c + 0x14);
            r66 = f32(c + 0x20);
            f32(frame.sp) = r51 * f32(c) + r52 * f32(c + 0xC) + r53 * f32(c + 0x18);
            f32(frame.sp + 4) = r51 * r58 + r52 * r60 + r53 * r59;
            f32(frame.sp + 8) = r51 * r64 + r52 * r65 + r53 * r66;
        }
        f32(v47) = f32(v47) + f32(c + 0x24);
        f32(v47 + 4) = f32(v47 + 4) + f32(c + 0x28);
        f32(v47 + 8) = f32(v47 + 8) + f32(c + 0x2C);
        i32(frame.sp + 0x10) = 0;
        v109 = u64(c + 8);
        v110 = u64(c + 0x10);
        v111 = u64(c + 0x18);
        u64(self + 0x14) = u64(c);
        u64(self + 0x1C) = v109;
        u64(self + 0x24) = v110;
        u64(self + 0x2C) = v111;
        i32(self + 0x34) = i32(c + 0x20);
        r113 = f32(frame.sp + 0x10);
        r114 = f32(b + 0x20);
        i32(frame.sp + 0x14) = 0;
        f32(frame.sp + 0x18) = r114;
        r118 = call_f(f_0039BB28, 0x22000C, r113);
        r123 = call_f(f_0039BD68, 0x220018, r113);
        f32(frame.sp + 0x20) = r118;
        f32(frame.sp + 0x24) = r113;
        f32(frame.sp + 0x2C) = r113;
        f32(frame.sp + 0x28) = -r123;
        f32(frame.sp + 0x30) = 1.0f;
        f32(frame.sp + 0x40) = r118;
        f32(frame.sp + 0x38) = r123;
        f32(frame.sp + 0x34) = r113;
        f32(frame.sp + 0x3C) = r113;
        r128 = call_f(f_0039BB28, 0x220048, r113);
        r133 = call_f(f_0039BD68, 0x220054, r113);
        f32(frame.sp + 0x70) = r128;
        f32(frame.sp + 0x60) = r128;
        f32(frame.sp + 0x50) = 1.0f;
        f32(frame.sp + 0x54) = r113;
        f32(frame.sp + 0x58) = r113;
        f32(frame.sp + 0x6C) = -r133;
        f32(frame.sp + 0x5C) = r113;
        f32(frame.sp + 0x64) = r133;
        f32(frame.sp + 0x68) = r113;
        r136 = f32(frame.sp + 0x20);
        r137 = f32(frame.sp + 0x58);
        r138 = f32(frame.sp + 0x60);
        r139 = f32(frame.sp + 0x64);
        r140 = f32(frame.sp + 0x54);
        r141 = f32(frame.sp + 0x5C);
        r142 = f32(frame.sp + 0x2C);
        r143 = f32(frame.sp + 0x38);
        r144 = f32(frame.sp + 0x68);
        r148 = f32(frame.sp + 0x6C);
        r152 = f32(frame.sp + 0x70);
        r156 = f32(frame.sp + 0x30);
        r157 = f32(frame.sp + 0x3C);
        r158 = f32(frame.sp + 0x24);
        r159 = f32(frame.sp + 0x28);
        r163 = f32(frame.sp + 0x34);
        r167 = f32(frame.sp + 0x40);
        f32(frame.sp + 0x20) = r136 * 1.0f + r142 * r140 + r143 * r137;
        f32(frame.sp + 0x2C) = r136 * r141 + r142 * r138 + r143 * r139;
        f32(frame.sp + 0x38) = r136 * r144 + r142 * r148 + r143 * r152;
        f32(frame.sp + 0x24) = r158 * 1.0f + r156 * r140 + r157 * r137;
        f32(frame.sp + 0x30) = r158 * r141 + r156 * r138 + r157 * r139;
        f32(frame.sp + 0x3C) = r158 * r144 + r156 * r148 + r157 * r152;
        f32(frame.sp + 0x28) = r159 * 1.0f + r163 * r140 + r167 * r137;
        f32(frame.sp + 0x34) = r159 * r141 + r163 * r138 + r167 * r139;
        f32(frame.sp + 0x40) = r159 * r144 + r163 * r148 + r167 * r152;
        r182 = call_f(f_0039BB28, 0x220158, r114);
        r187 = call_f(f_0039BD68, 0x220164, r114);
        f32(frame.sp + 0x50) = r182;
        f32(frame.sp + 0x60) = r182;
        f32(frame.sp + 0x54) = r187;
        f32(frame.sp + 0x58) = r113;
        f32(frame.sp + 0x5C) = -r187;
        f32(frame.sp + 0x64) = r113;
        f32(frame.sp + 0x68) = r113;
        f32(frame.sp + 0x6C) = r113;
        f32(frame.sp + 0x70) = 1.0f;
        r189 = f32(frame.sp + 0x54);
        r190 = f32(frame.sp + 0x58);
        r191 = f32(frame.sp + 0x60);
        r192 = f32(frame.sp + 0x64);
        r193 = f32(frame.sp + 0x20);
        r194 = f32(frame.sp + 0x5C);
        r195 = f32(frame.sp + 0x50);
        r196 = f32(frame.sp + 0x2C);
        r197 = f32(frame.sp + 0x38);
        r198 = f32(frame.sp + 0x6C);
        r201 = r193 * r194 + r196 * r191 + r197 * r192;
        r202 = f32(frame.sp + 0x68);
        r208 = r193 * r202 + r196 * r198 + r197 * 1.0f;
        r209 = f32(frame.sp + 0x30);
        r210 = f32(frame.sp + 0x3C);
        r211 = f32(frame.sp + 0x24);
        r214 = r211 * r195 + r209 * r189 + r210 * r190;
        r217 = r211 * r202 + r209 * r198 + r210 * 1.0f;
        r218 = f32(frame.sp + 0x28);
        r221 = r211 * r194 + r209 * r191 + r210 * r192;
        r222 = f32(frame.sp + 0x34);
        r223 = f32(frame.sp + 0x40);
        r226 = r218 * r195 + r222 * r189 + r223 * r190;
        f32(frame.sp + 0x20) = r193 * r195 + r196 * r189 + r197 * r190;
        r229 = r218 * r194 + r222 * r191 + r223 * r192;
        f32(frame.sp + 0x38) = r208;
        f32(frame.sp + 0x2C) = r201;
        r232 = r218 * r202 + r222 * r198 + r223 * 1.0f;
        f32(frame.sp + 0x24) = r214;
        f32(frame.sp + 0x30) = r221;
        f32(frame.sp + 0x3C) = r217;
        f32(frame.sp + 0x28) = r226;
        f32(frame.sp + 0x34) = r229;
        f32(frame.sp + 0x40) = r232;
        r233 = f32(self + 0x14);
        r234 = f32(frame.sp + 0x20);
        r235 = f32(self + 0x20);
        r236 = f32(self + 0x2C);
        r243 = f32(self + 0x18);
        r247 = f32(self + 0x24);
        r248 = f32(self + 0x30);
        r249 = f32(self + 0x1C);
        r253 = f32(self + 0x28);
        r257 = f32(self + 0x34);
        f32(self + 0x14) = r233 * r234 + r235 * r214 + r236 * r226;
        f32(self + 0x20) = r233 * r201 + r235 * r221 + r236 * r229;
        f32(self + 0x2C) = r233 * r208 + r235 * r217 + r236 * r232;
        f32(self + 0x18) = r243 * r234 + r247 * r214 + r248 * r226;
        f32(self + 0x24) = r243 * r201 + r247 * r221 + r248 * r229;
        f32(self + 0x30) = r243 * r208 + r247 * r217 + r248 * r232;
        f32(self + 0x1C) = r249 * r234 + r253 * r214 + r257 * r226;
        f32(self + 0x28) = r249 * r201 + r253 * r221 + r257 * r229;
        f32(self + 0x34) = r249 * r208 + r253 * r217 + r257 * r232;
        r270 = f32(b + 0x1C);
        if (v38 == 0) r270 += 3.1415927f;
        f32(frame.sp + 0x10) = r113;
        f32(frame.sp + 0x14) = r270;
        f32(frame.sp + 0x18) = r113;
        r279 = call_f(f_0039BB28, 0x220350, r270);
        r284 = call_f(f_0039BD68, 0x22035C, r270);
        f32(frame.sp + 0x80) = r279;
        f32(frame.sp + 0x84) = r113;
        f32(frame.sp + 0x8C) = r113;
        f32(frame.sp + 0x88) = -r284;
        f32(frame.sp + 0x90) = 1.0f;
        f32(frame.sp + 0xA0) = r279;
        f32(frame.sp + 0x98) = r284;
        f32(frame.sp + 0x94) = r113;
        f32(frame.sp + 0x9C) = r113;
        r289 = call_f(f_0039BB28, 0x22038C, r113);
        r294 = call_f(f_0039BD68, 0x220398, r113);
        f32(frame.sp + 0xD0) = r289;
        f32(frame.sp + 0xC0) = r289;
        f32(frame.sp + 0xB0) = 1.0f;
        f32(frame.sp + 0xB4) = r113;
        f32(frame.sp + 0xB8) = r113;
        f32(frame.sp + 0xCC) = -r294;
        f32(frame.sp + 0xBC) = r113;
        f32(frame.sp + 0xC4) = r294;
        f32(frame.sp + 0xC8) = r113;
        r297 = f32(frame.sp + 0x80);
        r298 = f32(frame.sp + 0xB8);
        r299 = f32(frame.sp + 0xC0);
        r300 = f32(frame.sp + 0xC4);
        r301 = f32(frame.sp + 0xB4);
        r302 = f32(frame.sp + 0xBC);
        r303 = f32(frame.sp + 0x8C);
        r304 = f32(frame.sp + 0x98);
        r305 = f32(frame.sp + 0xC8);
        r309 = f32(frame.sp + 0xCC);
        r313 = f32(frame.sp + 0xD0);
        r317 = f32(frame.sp + 0x90);
        r318 = f32(frame.sp + 0x9C);
        r319 = f32(frame.sp + 0x84);
        r320 = f32(frame.sp + 0x88);
        r324 = f32(frame.sp + 0x94);
        r328 = f32(frame.sp + 0xA0);
        f32(frame.sp + 0x80) = r297 * 1.0f + r303 * r301 + r304 * r298;
        f32(frame.sp + 0x8C) = r297 * r302 + r303 * r299 + r304 * r300;
        f32(frame.sp + 0x98) = r297 * r305 + r303 * r309 + r304 * r313;
        f32(frame.sp + 0x84) = r319 * 1.0f + r317 * r301 + r318 * r298;
        f32(frame.sp + 0x90) = r319 * r302 + r317 * r299 + r318 * r300;
        f32(frame.sp + 0x9C) = r319 * r305 + r317 * r309 + r318 * r313;
        f32(frame.sp + 0x88) = r320 * 1.0f + r324 * r301 + r328 * r298;
        f32(frame.sp + 0x94) = r320 * r302 + r324 * r299 + r328 * r300;
        f32(frame.sp + 0xA0) = r320 * r305 + r324 * r309 + r328 * r313;
        r343 = call_f(f_0039BB28, 0x22049C, r113);
        call(f_0039BD68, 0x2204A8, r113);
        v22 = result();
        r347 = result_f();
        f32(frame.sp + 0xB0) = r343;
        f32(frame.sp + 0xC0) = r343;
        f32(frame.sp + 0xCC) = r113;
        f32(frame.sp + 0xB4) = r347;
        f32(frame.sp + 0xBC) = -r347;
        f32(frame.sp + 0xB8) = r113;
        f32(frame.sp + 0xC4) = r113;
        f32(frame.sp + 0xC8) = r113;
        f32(frame.sp + 0xD0) = 1.0f;
        r349 = f32(frame.sp + 0xB4);
        r350 = f32(frame.sp + 0xB8);
        r351 = f32(frame.sp + 0xC0);
        r352 = f32(frame.sp + 0xC4);
        r353 = f32(frame.sp + 0x80);
        r354 = f32(frame.sp + 0xBC);
        r355 = f32(frame.sp + 0xB0);
        r356 = f32(frame.sp + 0x8C);
        r357 = f32(frame.sp + 0x98);
        r358 = f32(frame.sp + 0xCC);
        r361 = r353 * r354 + r356 * r351 + r357 * r352;
        r362 = f32(frame.sp + 0xC8);
        r368 = r353 * r362 + r356 * r358 + r357 * 1.0f;
        r369 = f32(frame.sp + 0x90);
        r370 = f32(frame.sp + 0x9C);
        r371 = f32(frame.sp + 0x84);
        r374 = r371 * r362 + r369 * r358 + r370 * 1.0f;
        r377 = r371 * r355 + r369 * r349 + r370 * r350;
        r378 = f32(frame.sp + 0x88);
        r381 = r371 * r354 + r369 * r351 + r370 * r352;
        r382 = f32(frame.sp + 0x94);
        r383 = f32(frame.sp + 0xA0);
        r386 = r378 * r355 + r382 * r349 + r383 * r350;
        f32(frame.sp + 0x80) = r353 * r355 + r356 * r349 + r357 * r350;
        r389 = r378 * r354 + r382 * r351 + r383 * r352;
        f32(frame.sp + 0x98) = r368;
        f32(frame.sp + 0x8C) = r361;
        r392 = r378 * r362 + r382 * r358 + r383 * 1.0f;
        f32(frame.sp + 0x84) = r377;
        f32(frame.sp + 0x90) = r381;
        f32(frame.sp + 0x9C) = r374;
        f32(frame.sp + 0x88) = r386;
        f32(frame.sp + 0x94) = r389;
        f32(frame.sp + 0xA0) = r392;
        r393 = f32(self + 0x14);
        r394 = f32(frame.sp + 0x80);
        r395 = f32(self + 0x20);
        r396 = f32(self + 0x2C);
        r403 = f32(self + 0x18);
        r407 = f32(self + 0x24);
        r408 = f32(self + 0x30);
        r409 = f32(self + 0x1C);
        r413 = f32(self + 0x28);
        r417 = f32(self + 0x34);
        f32(self + 0x14) = r393 * r394 + r395 * r377 + r396 * r386;
        f32(self + 0x34) = r409 * r368 + r413 * r374 + r417 * r392;
        f32(self + 0x20) = r393 * r361 + r395 * r381 + r396 * r389;
        f32(self + 0x2C) = r393 * r368 + r395 * r374 + r396 * r392;
        f32(self + 0x18) = r403 * r394 + r407 * r377 + r408 * r386;
        f32(self + 0x24) = r403 * r361 + r407 * r381 + r408 * r389;
        f32(self + 0x30) = r403 * r368 + r407 * r374 + r408 * r392;
        f32(self + 0x1C) = r409 * r394 + r413 * r377 + r417 * r386;
        f32(self + 0x28) = r409 * r361 + r413 * r381 + r417 * r389;
    } else {
        v22 = 3;
        i32(self + 4) = 3;
    }
    return ret(v22);
}
DECOMP_PORT(0021FD90, kDiffNoResult)

static void decomp_00220698(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    if (i32(self + 4) == 3) return ret(3);
    int32_t v12 = call(f_002211D0, 0x2206C4, self, self + 0x38);
    return tail(frame, f_00220788, self, v12, x0);
}
DECOMP_PORT(00220698, 0)

static void decomp_002206F8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    if (i32(self + 4) == 3) return ret(3);
    return tail(f_00220788, self, 0, x0);
}
DECOMP_PORT(002206F8, kDiffNoResult)

static void decomp_00220718(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    if (i32(self + 4) == 3) return ret(3);
    return tail(f_00220788, self, i32(i32(self) + 0xA8) - 1, x0);
}
DECOMP_PORT(00220718, kDiffNoResult)

// LooseWheelDraw
static void decomp_00220740(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(self);
    int32_t v10 = call(f_00220F38, 0x220760, 0);
    return tail(frame, f_0034BDA8, i32(v8 + 0x28), b, 0, v10);
}
DECOMP_PORT_INSIDE(00220740, 0)

// WheelSelectSlowOrFastModel
static void decomp_00220788(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v14;
    int32_t v15;
    int32_t v19;
    int32_t v22;
    int32_t v23;
    uint64_t v25;
    uint64_t v26;
    uint64_t v27;
    uint64_t v29;
    Num r34;
    Num r37;
    Num r43;
    Num r48;
    Num r53;
    Num r58;
    Num r61;
    Num r62;
    Num r63;
    Num r64;
    Num r65;
    Num r66;
    Num r67;
    Num r68;
    Num r69;
    Num r73;
    Num r77;
    Num r81;
    Num r82;
    Num r83;
    Num r84;
    Num r88;
    Num r92;
    Num r107;
    Num r112;
    Num r114;
    Num r115;
    Num r116;
    Num r117;
    Num r118;
    Num r119;
    Num r120;
    Num r121;
    Num r122;
    Num r123;
    Num r126;
    Num r127;
    Num r133;
    Num r134;
    Num r135;
    Num r136;
    Num r139;
    Num r142;
    Num r143;
    Num r146;
    Num r147;
    Num r148;
    Num r151;
    Num r154;
    Num r157;
    Num r158;
    Num r159;
    Num r160;
    Num r161;
    Num r165;
    Num r169;
    Num r170;
    Num r174;
    Num r178;
    Num r179;
    Num r200;
    int32_t v206;
    int32_t v208;
    v14 = i32(self + 0xC);
    v15 = 0;
    if (v14 != 0) {
        v19 = b * 0x10;
        if (v14 != 2) goto L2207D8;
    }
    v15 = 1;
    v19 = b * 0x10;
L2207D8:
    v22 = i32(self + 4);
    v23 = i32(self) + v19 + 0x28;
    v25 = u64(self + 0x1C);
    v26 = u64(self + 0x24);
    v27 = u64(self + 0x2C);
    u64(frame.sp) = u64(self + 0x14);
    u64(frame.sp + 8) = v25;
    u64(frame.sp + 0x10) = v26;
    u64(frame.sp + 0x18) = v27;
    v29 = u64(self + 0x3C);
    u64(frame.sp + 0x20) = u64(self + 0x34);
    u64(frame.sp + 0x28) = v29;
    if (i32(v23 + 0xC) != 0) {
        r34 = x0;
        if (v15 == 0) r34 = -r34;
        i32(frame.sp + 0x34) = 0;
        f32(frame.sp + 0x30) = r34;
        r37 = f32(frame.sp + 0x34);
        i32(frame.sp + 0x38) = 0;
        r43 = call_f(f_0039BB28, 0x22088C, r37);
        r48 = call_f(f_0039BD68, 0x220898, r37);
        f32(frame.sp + 0x40) = r43;
        f32(frame.sp + 0x44) = r37;
        f32(frame.sp + 0x4C) = r37;
        f32(frame.sp + 0x48) = -r48;
        f32(frame.sp + 0x50) = 1.0f;
        f32(frame.sp + 0x60) = r43;
        f32(frame.sp + 0x54) = r37;
        f32(frame.sp + 0x5C) = r37;
        f32(frame.sp + 0x58) = r48;
        r53 = call_f(f_0039BB28, 0x2208C8, r34);
        r58 = call_f(f_0039BD68, 0x2208D4, r34);
        f32(frame.sp + 0x90) = r53;
        f32(frame.sp + 0x70) = 1.0f;
        f32(frame.sp + 0x74) = r37;
        f32(frame.sp + 0x78) = r37;
        f32(frame.sp + 0x7C) = r37;
        f32(frame.sp + 0x80) = r53;
        f32(frame.sp + 0x88) = r37;
        f32(frame.sp + 0x8C) = -r58;
        f32(frame.sp + 0x84) = r58;
        r61 = f32(frame.sp + 0x40);
        r62 = f32(frame.sp + 0x78);
        r63 = f32(frame.sp + 0x80);
        r64 = f32(frame.sp + 0x84);
        r65 = f32(frame.sp + 0x74);
        r66 = f32(frame.sp + 0x7C);
        r67 = f32(frame.sp + 0x4C);
        r68 = f32(frame.sp + 0x58);
        r69 = f32(frame.sp + 0x88);
        r73 = f32(frame.sp + 0x8C);
        r77 = f32(frame.sp + 0x90);
        r81 = f32(frame.sp + 0x50);
        r82 = f32(frame.sp + 0x5C);
        r83 = f32(frame.sp + 0x44);
        r84 = f32(frame.sp + 0x48);
        r88 = f32(frame.sp + 0x54);
        r92 = f32(frame.sp + 0x60);
        f32(frame.sp + 0x40) = r61 * 1.0f + r67 * r65 + r68 * r62;
        f32(frame.sp + 0x4C) = r61 * r66 + r67 * r63 + r68 * r64;
        f32(frame.sp + 0x58) = r61 * r69 + r67 * r73 + r68 * r77;
        f32(frame.sp + 0x44) = r83 * 1.0f + r81 * r65 + r82 * r62;
        f32(frame.sp + 0x50) = r83 * r66 + r81 * r63 + r82 * r64;
        f32(frame.sp + 0x5C) = r83 * r69 + r81 * r73 + r82 * r77;
        f32(frame.sp + 0x48) = r84 * 1.0f + r88 * r65 + r92 * r62;
        f32(frame.sp + 0x54) = r84 * r66 + r88 * r63 + r92 * r64;
        f32(frame.sp + 0x60) = r84 * r69 + r88 * r73 + r92 * r77;
        r107 = call_f(f_0039BB28, 0x2209D8, r37);
        r112 = call_f(f_0039BD68, 0x2209E4, r37);
        f32(frame.sp + 0x70) = r107;
        f32(frame.sp + 0x80) = r107;
        f32(frame.sp + 0x8C) = r37;
        f32(frame.sp + 0x78) = r37;
        f32(frame.sp + 0x84) = r37;
        f32(frame.sp + 0x88) = r37;
        f32(frame.sp + 0x74) = r112;
        f32(frame.sp + 0x7C) = -r112;
        f32(frame.sp + 0x90) = 1.0f;
        r114 = f32(frame.sp + 0x74);
        r115 = f32(frame.sp + 0x78);
        r116 = f32(frame.sp + 0x80);
        r117 = f32(frame.sp + 0x84);
        r118 = f32(frame.sp + 0x40);
        r119 = f32(frame.sp + 0x7C);
        r120 = f32(frame.sp + 0x70);
        r121 = f32(frame.sp + 0x4C);
        r122 = f32(frame.sp + 0x58);
        r123 = f32(frame.sp + 0x8C);
        r126 = r118 * r119 + r121 * r116 + r122 * r117;
        r127 = f32(frame.sp + 0x88);
        r133 = r118 * r127 + r121 * r123 + r122 * 1.0f;
        r134 = f32(frame.sp + 0x50);
        r135 = f32(frame.sp + 0x5C);
        r136 = f32(frame.sp + 0x44);
        r139 = r136 * r120 + r134 * r114 + r135 * r115;
        r142 = r136 * r127 + r134 * r123 + r135 * 1.0f;
        r143 = f32(frame.sp + 0x48);
        r146 = r136 * r119 + r134 * r116 + r135 * r117;
        r147 = f32(frame.sp + 0x54);
        r148 = f32(frame.sp + 0x60);
        r151 = r143 * r120 + r147 * r114 + r148 * r115;
        f32(frame.sp + 0x40) = r118 * r120 + r121 * r114 + r122 * r115;
        r154 = r143 * r119 + r147 * r116 + r148 * r117;
        f32(frame.sp + 0x58) = r133;
        f32(frame.sp + 0x4C) = r126;
        r157 = r143 * r127 + r147 * r123 + r148 * 1.0f;
        f32(frame.sp + 0x44) = r139;
        f32(frame.sp + 0x50) = r146;
        f32(frame.sp + 0x5C) = r142;
        f32(frame.sp + 0x48) = r151;
        f32(frame.sp + 0x54) = r154;
        f32(frame.sp + 0x60) = r157;
        r158 = f32(frame.sp);
        r159 = f32(frame.sp + 0xC);
        r160 = f32(frame.sp + 0x18);
        r161 = f32(frame.sp + 4);
        r165 = f32(frame.sp + 0x10);
        r169 = f32(frame.sp + 0x1C);
        r170 = f32(frame.sp + 8);
        r174 = f32(frame.sp + 0x14);
        r178 = f32(frame.sp + 0x20);
        r179 = f32(frame.sp + 0x40);
        f32(frame.sp) = r158 * r179 + r159 * r139 + r160 * r151;
        f32(frame.sp + 0xC) = r158 * r126 + r159 * r146 + r160 * r154;
        f32(frame.sp + 0x18) = r158 * r133 + r159 * r142 + r160 * r157;
        f32(frame.sp + 4) = r161 * r179 + r165 * r139 + r169 * r151;
        f32(frame.sp + 0x10) = r161 * r126 + r165 * r146 + r169 * r154;
        f32(frame.sp + 0x1C) = r161 * r133 + r165 * r142 + r169 * r157;
        f32(frame.sp + 8) = r170 * r179 + r174 * r139 + r178 * r151;
        f32(frame.sp + 0x14) = r170 * r126 + r174 * r146 + r178 * r154;
        f32(frame.sp + 0x20) = r170 * r133 + r174 * r142 + r178 * r157;
    }
    call(f_0034F760, 0x220BA0);
    r200 = f32(i32(self) + 0x24);
    f32(frame.sp) = f32(frame.sp) * r200;
    f32(frame.sp + 4) = f32(frame.sp + 4) * r200;
    f32(frame.sp + 8) = f32(frame.sp + 8) * r200;
    if ((v22 & 0x10) == 0) {
        v206 = i32(v23);
    } else {
        v206 = i32(v23 + 4);
    }
    v208 = call(f_00220F38, 0x220BE4, i32(self + 4));
    call(f_0034BDA8, 0x220BF8, v206, frame.sp, 0, v208);
    return ret(call(f_0034F710, 0x220C00));
}
DECOMP_PORT_INSIDE(00220788, 0)

static void decomp_00220C30(void) {
    return tail(f_003A5FD0, 0xA8400, 0, 0x820);
}
DECOMP_PORT(00220C30, kDiffNoResult)

static void decomp_00220C48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x407B78;
    return tail(f_00213FE0, self, b);
}
DECOMP_PORT(00220C48, 0)

static void decomp_00220C60(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v7
    int32_t v2 = i32(self + 0x80);
    if (v2 == 0) return;
    return tail(f_00220740, v2, self + 4);
}
DECOMP_PORT(00220C60, 0)

static void decomp_00220C80(void) {
    Frame frame(0x10);
    call(f_00119290, 0x220C94, 0x496478);
    f32(0x496470) = 0.78539824f;
    return ret_f(0.78539824f, 0x490000);
}
DECOMP_PORT(00220C80, kDiffFloatRet)

static void decomp_00220CB8(void) {
    Frame frame(0x70);
    int32_t v11 = result();
    const int32_t self = arg(0);
    Num r31;
    int32_t v9 = i32(self + 0x80);
    if (v9 == 0) {
        r31 = 0.0f;
    } else {
        v11 = call(f_00213E80, 0x220CE8, self);
        Num r14 = 0.0f;
        int32_t v15 = i32(v9 + 4);
        i16(frame.sp + 0x10) = v11;
        if (v15 == 3) {
            v11 = i32(v9);
            if (i32(v11 + 0xAC) != -1) {
                int32_t v22 = i32(self + 0x30);
                u64(frame.sp) = u64(self + 0x28);
                i32(frame.sp + 8) = v22;
                v11 = call(f_00212060, 0x220D30, frame.sp + 0x10, frame.sp);
                Num r26 = f32(frame.sp + 4);
                if (v11 != 0) {
                    Num r27 = f32(self + 0x2C);
                    if (!(r26 < r27)) {
                        r31 = r14;
                        return ret_f(r31, v11);
                    }
                    v11 = i32(v9);
                    r14 = f32(v11 + 0xB0) + r27 - r26;
                }
            }
        }
        r31 = r14;
    }
    return ret_f(r31, v11);
}
DECOMP_PORT(00220CB8, kDiffFloatRet)

static void decomp_00220D88(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x80);
    if (v1 == 0) return ret(-1);
    return ret(i32(i32(v1) + 0xAC));
}
DECOMP_PORT(00220D88, 0)

static void decomp_00220DA8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00213E88, 0x220DC4, self, b);
    int32_t v12 = self + 0x3C;
    int32_t v15 = b;
    if (((b | v12) & 7) == 0) {
        for (;;) {
            uint64_t v23 = u64(v15 + 8);
            uint64_t v24 = u64(v15 + 0x10);
            uint64_t v25 = u64(v15 + 0x18);
            u64(v12) = u64(v15);
            u64(v12 + 8) = v23;
            u64(v12 + 0x10) = v24;
            u64(v12 + 0x18) = v25;
            v15 += 0x20;
            v12 += 0x20;
            if (v15 == b + 0x40) break;
        }
    } else {
        for (;;) {
            uint64_t v18 = u64(v15 + 8);
            uint64_t v19 = u64(v15 + 0x10);
            uint64_t v20 = u64(v15 + 0x18);
            u64(v12) = u64(v15);
            u64(v12 + 8) = v18;
            u64(v12 + 0x10) = v19;
            u64(v12 + 0x18) = v20;
            v15 += 0x20;
            v12 += 0x20;
            if (v15 == b + 0x40) break;
        }
    }
    i32(v12) = i32(v15);
    int32_t v27 = i32(b + 0x40);
    if (v27 == 0) {
        i32(self + 0x80) = 0;
    } else {
        v27 = call(f_00220FA8, 0x220E90, i32(b + 0x34), i32(b + 0x38)) * 4 + 0xA8400;
        i32(self + 0x80) = i32(v27);
    }
    return ret(v27);
}
DECOMP_PORT(00220DA8, 0)

static void decomp_00220EC0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00213F28, 0x220EE0, self);
    i32(self) = 0x407B78;
    call(f_00213578, 0x220EFC, self, b);
    call(f_003A5FD0, 0x220F0C, self + 0x3C, 0, 0x44);
    i32(self + 0x80) = 0;
    call(f_0030A5F8, 0x220F18, self);
    return ret(self);
}
DECOMP_PORT(00220EC0, 0)

static void decomp_00220F38(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v18;
    int32_t v8 = self & -17;
    if (v8 == 1) {
        v18 = 0x102;
    } else if (v8 == 0) {
        v18 = 0x101;
    } else {
        if (v8 != 2) {
            call(f_00331DF0, 0x220F78, 0x407B40 /* "wheelmod: can't create model mask (invalid state %x)" */, v8);
            v17 = -1;
            return ret(v17);
        }
        v18 = 0x200;
    }
    v17 = v18;
    return ret(v17);
}
DECOMP_PORT(00220F38, 0)

static void decomp_00220FA8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(self * 4 + b);
}
DECOMP_PORT(00220FA8, 0)

static void decomp_00220FB8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v15 = call(f_00220FA8, 0x220FD8, i32(self + 8), i32(self + 0xC)) * 4 + 0xA8400;
    int32_t v16 = i32(v15);
    if (v16 != 0) {
        i32(v15) = 0;
    } else {
        v16 = call(f_00331DF0, 0x221008, 0x407B08 /* "wheelmod: could not find wheel entry: car %d, wheel %d" */, i32(self + 8), i32(self + 0xC));
        i32(v15) = 0;
    }
    return ret(v16);
}
DECOMP_PORT(00220FB8, kDiffNoResult)

static void decomp_00221020(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v15 = call(f_00220FA8, 0x221040, i32(self + 8), i32(self + 0xC)) * 4 + 0xA8400;
    int32_t v16 = i32(v15);
    if (v16 == 0) {
        i32(v15) = self;
    } else {
        v16 = call(f_00331DF0, 0x221070, 0x407AD0 /* "wheelmod: duplicate wheel entry: car %d, wheel %d" */, i32(self + 8), i32(self + 0xC));
        i32(v15) = self;
    }
    return ret(v16);
}
DECOMP_PORT(00221020, kDiffNoResult)

static void decomp_00221088(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = call(f_00220FA8, 0x221098, self, b);
    return ret(i32(v5 * 4 + 0xA8400));
}
DECOMP_PORT(00221088, 0)

static void decomp_002210B8(void) {
    Frame frame(0x40);
    int32_t v15;
    int32_t v20;
    int32_t v25;
    int32_t v30;
    int32_t v35;
    int32_t v40;
    int32_t v45;
    int32_t v50;
    int32_t v55;
    int32_t v5 = 0x207;
    int32_t v9 = 0xA8400;
    for (;;) {
        if (i32(v9) == 0) {
            v15 = i32(v9 + 4);
        } else {
            call(f_00331DF0, 0x2210F4, 0x407AA8 /* "wheelmod: not all wheels deallocated!" */);
            v15 = i32(v9 + 4);
        }
        if (v15 == 0) {
            v20 = i32(v9 + 8);
        } else {
            call(f_00331DF0, 0x221108, 0x407AA8 /* "wheelmod: not all wheels deallocated!" */);
            v20 = i32(v9 + 8);
        }
        if (v20 == 0) {
            v25 = i32(v9 + 0xC);
        } else {
            call(f_00331DF0, 0x22111C, 0x407AA8 /* "wheelmod: not all wheels deallocated!" */);
            v25 = i32(v9 + 0xC);
        }
        if (v25 == 0) {
            v30 = i32(v9 + 0x10);
        } else {
            call(f_00331DF0, 0x221130, 0x407AA8 /* "wheelmod: not all wheels deallocated!" */);
            v30 = i32(v9 + 0x10);
        }
        if (v30 == 0) {
            v35 = i32(v9 + 0x14);
        } else {
            call(f_00331DF0, 0x221144, 0x407AA8 /* "wheelmod: not all wheels deallocated!" */);
            v35 = i32(v9 + 0x14);
        }
        if (v35 == 0) {
            v40 = i32(v9 + 0x18);
        } else {
            call(f_00331DF0, 0x221158, 0x407AA8 /* "wheelmod: not all wheels deallocated!" */);
            v40 = i32(v9 + 0x18);
        }
        if (v40 == 0) {
            v45 = i32(v9 + 0x1C);
        } else {
            call(f_00331DF0, 0x22116C, 0x407AA8 /* "wheelmod: not all wheels deallocated!" */);
            v45 = i32(v9 + 0x1C);
        }
        if (v45 == 0) {
            v50 = i32(v9 + 0x20);
        } else {
            call(f_00331DF0, 0x221180, 0x407AA8 /* "wheelmod: not all wheels deallocated!" */);
            v50 = i32(v9 + 0x20);
        }
        if (v50 == 0) {
            v55 = i32(v9 + 0x24);
        } else {
            call(f_00331DF0, 0x221194, 0x407AA8 /* "wheelmod: not all wheels deallocated!" */);
            v55 = i32(v9 + 0x24);
        }
        if (v55 == 0) {
            v5 -= 0xA;
        } else {
            v55 = call(f_00331DF0, 0x2211A8, 0x407AA8 /* "wheelmod: not all wheels deallocated!" */);
            v5 -= 0xA;
        }
        v9 += 0x28;
        if (v5 < 0) return ret(v55);
    }
}
DECOMP_PORT(002210B8, kDiffNoResult)

static void decomp_002211D0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v34;
    Num r35;
    Num r37;
    Num r38;
    Num r12;
    Num r16;
    Num r21;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    Num r26;
    int32_t v27;
    int32_t v28;
    int32_t v29;
    r12 = call_f(f_0034FA48, 0x2211F0, b);
    r16 = call_f(f_0034F620, 0x2211F8);
    r21 = r16 * call_f(f_00211318, 0x221200);
    v22 = i32(self);
    v23 = 0;
    v24 = i32(v22 + 0xA8);
    r26 = r12 * (r21 * r21);
    if (v24 > 0) {
        v27 = v24;
        v28 = v22 + 0x30;
        v29 = v27 & 3;
        if (v27 > 0) {
            if (v29 == 0) {
                r38 = f32(v28);
                goto L2212AC;
            }
            if (v29 < 2) {
                r37 = f32(v28);
                goto L221288;
            }
            if (v29 < 3) {
                r35 = f32(v28);
            } else {
                v34 = 0;
                if (r26 < f32(v22 + 0x30)) return ret(v34);
                v28 = v22 + 0x40;
                v23 = 1;
                r35 = f32(v28);
            }
            v34 = v23;
            if (r26 < r35) return ret(v34);
            v28 += 0x10;
            ++v23;
        }
        r37 = f32(v28);
L221288:
        v34 = v23;
        if (r26 < r37) return ret(v34);
        ++v23;
        v28 += 0x10;
        if (v23 >= v27) goto L221308;
L2212A8:
        for (;;) {
            r38 = f32(v28);
            break;
        }
L2212AC:
        v34 = v23;
        if (r26 < r38) return ret(v34);
        v34 = v23 + 1;
        if (r26 < f32(v28 + 0x10)) return ret(v34);
        v34 = v23 + 2;
        if (r26 < f32(v28 + 0x20)) return ret(v34);
        v34 = v23 + 3;
        if (r26 < f32(v28 + 0x30)) return ret(v34);
        v23 += 4;
        v28 += 0x40;
        if (v23 < v27) goto L2212A8;
L221308:
        v24 = i32(v22 + 0xA8);
    }
    v34 = v24 - 1;
    return ret(v34);
}
DECOMP_PORT(002211D0, 0)

static void decomp_00221328(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v34;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t i;
    int32_t v27;
    int32_t v30;
    if (i32(self + 0x10) == 0) call(f_00331DF0, 0x221364, 0x407A70 /* "wheelmod: can't change classes of an attached wheel" */, b);
    i = 0;
    if (i32(0x3D1E0C) <= 0) {
        v37 = i32(0x3D1E0C);
    } else {
        for (;;) {
            v27 = i * 0xB4;
            v30 = call(f_003A72D8, 0x221394, i32(0x3D1E08) + v27, b);
            v34 = i32(0x3D1E0C);
            if (v30 == 0) {
                v38 = i32(0x3D1E08);
                v39 = v38 + v27;
                goto L2213EC;
            }
            ++i;
            if (i >= v34) {
                v37 = i32(0x3D1E0C);
                break;
            }
        }
    }
    i32(0x3D1E0C) = v37 + 1;
    v39 = i32(0x3D1E08) + v37 * 0xB4;
    v38 = call(f_0021F780, 0x2213EC, v39, b);
L2213EC:
    i32(self) = v39;
    return ret(v38);
}
DECOMP_PORT(00221328, kDiffNoResult)

static void decomp_00221418(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r26;
    int32_t v2 = 3;
    Num r11 = 0.0f;
    int32_t v12 = i32(self + 4);
    i16(frame.sp + 0x10) = c;
    if (v12 == 3) {
        v2 = i32(self);
        if (i32(v2 + 0xAC) != -1) {
            int32_t v19 = i32(b + 8);
            u64(frame.sp) = u64(b);
            i32(frame.sp + 8) = v19;
            v2 = call(f_00212060, 0x22147C, frame.sp + 0x10, frame.sp);
            Num r23 = f32(frame.sp + 4);
            if (v2 != 0) {
                Num r24 = f32(b + 4);
                r26 = r11;
                if (!(r23 < r24)) return ret_f(r26, v2);
                v2 = i32(self);
                r11 = f32(v2 + 0xB0) + r24 - r23;
            }
        }
    }
    r26 = r11;
    return ret_f(r26, v2);
}
DECOMP_PORT(00221418, kDiffFloatRet)

static void decomp_002214C8(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self) + 0xAC));
}
DECOMP_PORT(002214C8, 0)

static void decomp_002214D8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self);
    return ret_f(f32(v1 + 0x18), v1);
}
DECOMP_PORT(002214D8, kDiffFloatRet | kDiffNoResult)

static void decomp_002214E8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 4);
    if (v1 == 3) return ret_f(0.0f, v1);
    int32_t v4 = i32(self);
    return ret_f(f32(v4 + 0x20), v4);
}
DECOMP_PORT(002214E8, kDiffFloatRet)

static void decomp_00221510(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v14;
    int32_t i;
    int32_t v23;
    int32_t v24;
    int32_t v29;
    int32_t v32;
    int32_t v36;
    int32_t v39;
    int32_t v41;
    int32_t v56;
    v14 = i32(0x3D1E0C);
    i = 0;
    i32(frame.sp) = d;
    if (v14 <= 0) {
        v23 = self + 0x14;
        v24 = self + 0x38;
        v39 = i32(0x3D1E0C);
    } else {
        v23 = self + 0x14;
        v24 = self + 0x38;
        for (;;) {
            v29 = i * 0xB4;
            v32 = call(f_003A72D8, 0x221584, i32(0x3D1E08) + v29, b);
            v36 = i32(0x3D1E0C);
            if (v32 == 0) {
                v41 = i32(0x3D1E08) + v29;
                goto L2215E4;
            }
            ++i;
            if (i >= v36) {
                v39 = i32(0x3D1E0C);
                break;
            }
        }
    }
    i32(0x3D1E0C) = v39 + 1;
    v41 = i32(0x3D1E08) + v39 * 0xB4;
    call(f_0021F780, 0x2215E4, v41, b);
L2215E4:
    i32(self + 8) = c;
    f32(self + 0x14) = 1.0f;
    f32(v23 + 0x20) = 1.0f;
    i32(v23 + 4) = 0;
    i32(v23 + 8) = 0;
    i32(v23 + 0xC) = 0;
    f32(v23 + 0x10) = 1.0f;
    i32(v23 + 0x14) = 0;
    i32(v23 + 0x18) = 0;
    i32(v23 + 0x1C) = 0;
    i32(self + 0x38) = 0;
    v56 = i32(frame.sp);
    i32(v24 + 8) = 0;
    i32(self + 0xC) = v56;
    i32(self + 4) = 0;
    i32(self + 0x10) = 0;
    i32(v24 + 4) = 0;
    i32(self) = v41;
    call(f_00221020, 0x22163C, self);
    return ret(self);
}
DECOMP_PORT(00221510, 0)

static void decomp_00221670(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call(f_0012E870, 0x221690, 0x44, 0x407810 /* "detached wheel" */);
    return ret(call(f_0021FBF0, 0x22169C, v9, self));
}
DECOMP_PORT(00221670, 0)

static void decomp_002216B0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15 = call(f_0012E870, 0x2216E0, 0x44, 0x407808 /* "wheel" */);
    return ret(call(f_00221510, 0x2216F4, v15, self, b, c));
}
DECOMP_PORT(002216B0, 0)

static void decomp_00221710(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0034FC68, 0x221724);
    Num r15 = f32(self + 0x28) - f32(v6 + 0x24);
    f32(frame.sp) = r15;
    Num r18 = f32(self + 0x2C) - f32(v6 + 0x28);
    f32(frame.sp + 4) = r18;
    Num r22 = f32(self + 0x30) - f32(v6 + 0x2C);
    f32(frame.sp + 8) = r22;
    return ret_f(r15 * f32(v6 + 0x18) + r18 * f32(v6 + 0x1C) + r22 * f32(v6 + 0x20), v6);
}
DECOMP_PORT(00221710, kDiffFloatRet)

static void decomp_00221788(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00221788, 0)

static void decomp_00221790(void) {
    return ret(0);
}
DECOMP_PORT(00221790, 0)

static void decomp_00221798(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00221798, 0)

static void decomp_002217A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002217A0, 0)

static void decomp_002217A8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r26;
    Num r35;
    Num r62;
    int32_t v6 = call(f_0034FC68, 0x2217BC);
    i32(self + 0xC) = 0;
    f32(self + 0x10) = 1.0f;
    i32(self + 0x14) = 0;
    f32(self + 0x18) = -f32(v6 + 0x18);
    Num r19 = -f32(v6 + 0x1C);
    f32(self + 0x1C) = r19;
    Num r21 = -f32(v6 + 0x20);
    f32(self + 0x20) = r21;
    if (self != self + 0xC && self != self + 0x18) {
        r26 = f32(self + 0x18);
        f32(self) = f32(self + 0x10) * r21 - f32(self + 0x14) * r19;
        Num r27 = f32(self + 0xC);
        f32(self + 4) = f32(self + 0x14) * r26 - r27 * f32(self + 0x20);
        r35 = r27 * f32(self + 0x1C) - f32(self + 0x10) * r26;
    } else {
        Num r36 = f32(self + 0x10);
        Num r37 = f32(self + 0x14);
        r26 = f32(self + 0x18);
        Num r40 = f32(self + 0xC);
        r35 = r40 * r19 - r36 * r26;
        f32(self) = r36 * r21 - r37 * r19;
        f32(self + 4) = r37 * r26 - r40 * r21;
    }
    f32(self + 8) = r35;
    Num r44 = f32(self);
    Num r45 = f32(self + 4);
    Num r46 = f32(self + 8);
    Num r52 = r44 * r44 + r45 * r45 + r46 * r46;
    if (!(0.0001f < r52)) {
        i32(self + 4) = 0;
        f32(self) = 1.0f;
        i32(self + 8) = 0;
    } else {
        Num r56 = rsqrt(1.0f, r52);
        f32(self + 8) = r46 * r56;
        f32(self) = r44 * r56;
        f32(self + 4) = r45 * r56;
    }
    if (self + 0xC == self + 0x18) {
        r62 = f32(self + 0x20);
    } else {
        if (self + 0xC != self) {
            Num r65 = f32(self + 8);
            f32(self + 0xC) = f32(self + 0x1C) * r65 - f32(self + 0x20) * f32(self + 4);
            f32(self + 0x10) = f32(self + 0x20) * f32(self) - r26 * r65;
            f32(self + 0x14) = f32(self + 0x18) * f32(self + 4) - f32(self + 0x1C) * f32(self);
            return ret(v6);
        }
        r62 = f32(self + 0x20);
    }
    Num r79 = f32(self + 0x1C);
    Num r80 = f32(self + 8);
    Num r81 = f32(self + 4);
    Num r82 = f32(self);
    f32(self + 0xC) = r79 * r80 - r62 * r81;
    f32(self + 0x14) = r26 * r81 - r79 * r82;
    f32(self + 0x10) = r62 * r82 - r26 * r80;
    return ret(v6);
}
DECOMP_PORT(002217A8, kDiffNoResult)

static void decomp_002219A0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2219B4, 0x496488);
    i32(0x496484) = (int32_t)0xFFFF0000u;
    f32(0x496480) = 0.78539824f;
    return ret_f(0.78539824f, (int32_t)0xFFFF0000u);
}
DECOMP_PORT(002219A0, kDiffFloatRet)
