// Cloth: flags, banners and fabric that hang from anchors and move in the wind.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_001337F0(void), f_00134D60(void);
void f_00134DB0(void), f_00211430(void), f_00211460(void), f_002114B0(void), f_00223D00(void), f_00224E20(void), f_00228440(void);
void f_002286E8(void), f_00228950(void), f_00228B50(void), f_00228EC0(void), f_00229650(void), f_00229968(void), f_002299B0(void);
void f_00229A08(void), f_00229B30(void), f_00229CE8(void), f_00229D80(void), f_0022A030(void), f_0022A298(void), f_0022A330(void);
void f_0022A6B0(void), f_0022A948(void), f_0022A9E0(void), f_0022AC30(void), f_0022AF10(void), f_0022B3F0(void), f_0022B690(void);
void f_0022BB70(void), f_0022BBD0(void), f_0022BD88(void), f_0022BF10(void), f_0022BF48(void), f_002DE250(void), f_002E27F8(void);
void f_002E8648(void), f_00331DF0(void), f_0034F4A8(void), f_0034F888(void), f_0034F8D0(void), f_00351320(void), f_00355290(void);
void f_00359198(void), f_00359280(void), f_0035DF10(void), f_00361708(void), f_00361BC8(void), f_0039C890(void), f_003A5FD0(void);
void f_003A72D8(void);
}

using namespace decomp_lang;

static void decomp_00228238(void) {
    Frame frame(0x40);
    int32_t v11 = call(f_0012E870, 0x228264, 0x904, 0x408B30 /* "UniformFabricMan" */);
    i32(0x3D211C) = call(f_0022BF10, 0x228270, v11);
    int32_t v22 = call(f_0012E870, 0x228284, 0x2A4, 0x408B48 /* "NonUniformFabricMan" */);
    i32(0x3D2120) = call(f_0022BD88, 0x22828C, v22);
    int32_t v32 = call(f_0012E870, 0x2282A0, 0x124, 0x408B60 /* "ManualFabricMan" */);
    i32(0x3D2124) = call(f_0022BBD0, 0x2282A8, v32);
    i32(0x3D2128) = call(f_00134DB0, 0x2282B8, i32(0x3D2100));
    int32_t v47 = call(f_00134DB0, 0x2282CC, i32(0x3D2104));
    i32(0x3D212C) = v47;
    i32(0x3D2130) = 0;
    i32(0x3D2134) = 0;
    return ret(v47);
}
DECOMP_PORT(00228238, kDiffNoResult)

static void decomp_00228300(void) {
    Frame frame(0x30);
    int32_t v5 = i32(0x3D212C);
    if (v5 != 0) {
        call(f_00134D60, 0x228324, v5);
        i32(0x3D212C) = 0;
    }
    int32_t v11 = i32(0x3D2128);
    if (v11 != 0) {
        call(f_00134D60, 0x228340, v11);
        i32(0x3D2128) = 0;
    }
    int32_t v16 = i32(0x3D2124);
    if (v16 != 0) call(f_0022A948, 0x22835C, v16, 3);
    i32(0x3D2124) = 0;
    int32_t v22 = i32(0x3D2120);
    if (v22 != 0) call(f_0022A298, 0x228378, v22, 3);
    i32(0x3D2120) = 0;
    int32_t v28 = i32(0x3D211C);
    if (v28 == 0) {
        i32(0x3D211C) = 0;
    } else {
        call(f_00229CE8, 0x228394, v28, 3);
        i32(0x3D211C) = 0;
    }
    i32(0x3D2130) = 0;
    i32(0x3D2134) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(00228300, kDiffNoResult)

static void decomp_002283C0(void) {
    return tail(f_0022A9E0, i32(0x3D2124));
}
DECOMP_PORT(002283C0, kDiffNoResult)

static void decomp_002283D0(void) {
    return tail(f_0022BB70, i32(0x3D2124));
}
DECOMP_PORT(002283D0, kDiffNoResult)

static void decomp_002283E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (call(f_0022BF48, 0x2283FC, self) == 0) call(f_00331DF0, 0x228410, 0x408B70 /* "mesh: could not find table %s" */, self);
    int32_t v19 = call(f_0022BF48, 0x228418, self);
    return tail(frame, f_0022AC30, i32(0x3D2124), v19, b);
}
DECOMP_PORT(002283E0, 0)

static void decomp_00228440(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call_at(i32(i32(b) + 0x34), 0x228480, frame.sp + 0x10, b, 0x408C10 /* "offset" */);
    int32_t v23 = i32(b);
    u64(frame.sp) = u64(frame.sp + 0x10);
    i32(frame.sp + 8) = i32(frame.sp + 0x18);
    call_at(i32(v23 + 0x3C), 0x2284B4, frame.sp + 0x10, b, 0x408C18, v23);
    int32_t v38 = i32(b);
    f32(frame.sp + 0x50) = 1.0f;
    f32(frame.sp + 0x58) = 1.0f;
    f32(frame.sp + 0x54) = 1.0f;
    int32_t v44 = i32(frame.sp + 0x58);
    u64(frame.sp + 0x40) = u64(frame.sp + 0x50);
    i32(frame.sp + 0x48) = v44;
    call_at(i32(v38 + 0x38), 0x228504, frame.sp + 0x30, b, 0x408C20 /* "color" */, frame.sp + 0x40, v44);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x30);
    i32(frame.sp + 0x28) = i32(frame.sp + 0x38);
    Num r53 = f32(frame.sp);
    if (self != frame.sp) {
        Num r74 = f32(frame.sp + 4);
        Num r75 = f32(frame.sp + 8);
        f32(self) = r53 * f32(c) + r74 * f32(c + 0xC) + r75 * f32(c + 0x18);
        f32(self + 4) = r53 * f32(c + 4) + r74 * f32(c + 0x10) + r75 * f32(c + 0x1C);
        f32(self + 8) = r53 * f32(c + 8) + r74 * f32(c + 0x14) + r75 * f32(c + 0x20);
    } else {
        Num r56 = f32(frame.sp + 4);
        Num r57 = f32(frame.sp + 8);
        Num r62 = f32(c + 4);
        Num r63 = f32(c + 0x1C);
        Num r64 = f32(c + 0x10);
        Num r68 = f32(c + 8);
        Num r69 = f32(c + 0x14);
        Num r70 = f32(c + 0x20);
        f32(frame.sp) = r53 * f32(c) + r56 * f32(c + 0xC) + r57 * f32(c + 0x18);
        f32(frame.sp + 4) = r53 * r62 + r56 * r64 + r57 * r63;
        f32(frame.sp + 8) = r53 * r68 + r56 * r69 + r57 * r70;
    }
    Num r98 = f32(frame.sp + 0x20);
    Num r103 = f32(frame.sp + 0x24);
    Num r105 = f32(frame.sp + 0x28);
    f32(self) = f32(self) + f32(c + 0x24);
    int32_t v112 = to_int(r98 * 255.0f);
    int32_t v114 = to_int(r103 * 255.0f);
    int32_t v119 = to_int(r105 * 255.0f);
    f32(self + 4) = f32(self + 4) + f32(c + 0x28);
    int32_t v123 = 0 >= v112 ? 0 : v112;
    int32_t v124 = 0 >= v114 ? 0 : v114;
    int32_t v128 = 0 >= v119 ? 0 : v119;
    Num r142 = f32(frame.sp + 0x10);
    Num r144 = f32(frame.sp + 0x14);
    f32(self + 8) = f32(self + 8) + f32(c + 0x2C);
    i32(self + 0x10) = ((0xFE >= v128 ? v128 : 0xFF) & 0xFF) | (int32_t)0xFF000000u | ((((0xFE >= v124 ? v124 : 0xFF) & 0xFF) * 0x100) | (((0xFE >= v123 ? v123 : 0xFF) & 0xFF) << 0x10));
    f32(self + 0x18) = r142;
    f32(self + 0x1C) = r144;
    return ret((int32_t)0xFF000000u);
}
DECOMP_PORT(00228440, kDiffNoResult)

static void decomp_002286E8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v70;
    int32_t v139;
    int32_t v85;
    int32_t v161;
    int32_t v100;
    int32_t v169;
    int32_t v115;
    int32_t v57;
    if (call_at(i32(i32(b) + 0x54), 0x228738, b, 0x408C28, c) != 0 && call_at(i32(i32(b) + 0x54), 0x228754, b, 0x408C30) != 0 && call_at(i32(i32(b) + 0x54), 0x228770, b, 0x408C38) != 0 && call_at(i32(i32(b) + 0x54), 0x22878C, b, 0x408C40) != 0) {
        v57 = i32(b);
    } else {
        call(f_00331DF0, 0x2287A8, 0x408C48 /* "mesh: table %s is missing corner geometry" */);
        v57 = i32(b);
    }
    v70 = call_at(i32(v57 + 0x54), 0x2287CC, b, 0x408C28);
    call(f_00228440, 0x2287E0, self, v70, c);
    v85 = call_at(i32(i32(b) + 0x54), 0x2287F4, b, 0x408C30);
    call(f_00228440, 0x228804, self + 0x20, v85, c);
    v100 = call_at(i32(i32(b) + 0x54), 0x22881C, b, 0x408C38);
    call(f_00228440, 0x22882C, self + 0x40, v100, c);
    v115 = call_at(i32(i32(b) + 0x54), 0x228844, b, 0x408C40);
    call(f_00228440, 0x228854, self + 0x60, v115, c);
    if (call_at(i32(i32(b) + 0xC), 0x228870, b, 0x408C78 /* "col_density" */) != 0) {
        v139 = call_at(i32(i32(b) + 0x14), 0x228888, b, 0x408C78 /* "col_density" */);
        if (call(f_001337F0, 0x228898, self + 0x80, 4, v139) != 0) goto L2288B8;
    }
    f32(self + 0x80) = 0.6f;
L2288B8:
    v161 = call_at(i32(i32(b) + 0xC), 0x2288D8, b, 0x408C88 /* "row_density" */);
    if (v161 != 0) {
        v169 = call_at(i32(i32(b) + 0x14), 0x2288F0, b, 0x408C88 /* "row_density" */);
        v161 = call(f_001337F0, 0x228900, self + 0x84, 4, v169);
        if (v161 != 0) return ret(v161);
    }
    f32(self + 0x84) = 0.6f;
    return ret(v161);
}
DECOMP_PORT(002286E8, kDiffNoResult)

static void decomp_00228950(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v29;
    int32_t v66;
    int32_t v9 = i32(self + 0x2C);
    int32_t v10 = i32(self + 0x30);
    int32_t v19 = (v10 - 1) * v9 + v10 * (v9 - 1);
    int32_t v21 = call(f_0012E7D0, 0x228990, v19 * 8, 0x408C98 /* "fabric sticks" */);
    int32_t v24 = i32(self + 0x30);
    int32_t v26 = 0;
    int32_t i = 0;
    if (v24 <= 0) {
        v29 = i32(self + 0x2C);
        v66 = 0;
    } else {
        v29 = i32(self + 0x2C);
        int32_t v30 = 1;
        for (;;) {
            int32_t v34 = v26 * v29;
            if (v30 >= v29) {
                ++v26;
            } else {
                int32_t v35 = i32(self + 4);
                int32_t v36 = v26 + 1;
                for (;;) {
                    int32_t v37 = v34 + v30;
                    ++v30;
                    int32_t v45 = v37 * 0xC + v35;
                    int32_t v50 = v37 * 0xC + v35 - 0xC;
                    int32_t v53 = i * 8 + v21;
                    ++i;
                    Num r54 = f32(v50) - f32(v45);
                    i16(v53) = v37 - 1;
                    i16(v53 + 2) = v37;
                    f32(frame.sp) = r54;
                    Num r57 = f32(v50 + 4) - f32(v45 + 4);
                    f32(frame.sp + 4) = r57;
                    Num r60 = f32(v50 + 8) - f32(v45 + 8);
                    f32(v53 + 4) = r54 * r54 + r57 * r57 + r60 * r60;
                    f32(frame.sp + 8) = r60;
                    if (v30 >= v29) {
                        v26 = v36;
                        break;
                    }
                }
            }
            v30 = 1;
            if (v26 >= v24) {
                v66 = 0;
                break;
            }
        }
    }
    int32_t v67 = i * 8;
    if (v29 > 0) {
        int32_t v69 = v67 + v21;
        int32_t v71 = 1;
        for (;;) {
            int32_t v73 = v66 + 1;
            if (v71 >= v24) {
                v66 = v73;
            } else {
                int32_t v74 = i32(self + 4);
                for (;;) {
                    int32_t v77 = v71 * v29;
                    int32_t v78 = v71 - 1;
                    v69 += 8;
                    ++v71;
                    int32_t v80 = v77 + v66;
                    i16(v69 - 6) = v80;
                    int32_t v84 = v78 * v29 + v66;
                    i16(v69 - 8) = v84;
                    int32_t v91 = v80 * 0xC + v74;
                    int32_t v92 = v84 * 0xC + v74;
                    Num r95 = f32(v92) - f32(v91);
                    f32(frame.sp) = r95;
                    Num r98 = f32(v92 + 4) - f32(v91 + 4);
                    f32(frame.sp + 4) = r98;
                    Num r101 = f32(v92 + 8) - f32(v91 + 8);
                    f32(v69 - 4) = r95 * r95 + r98 * r98 + r101 * r101;
                    f32(frame.sp + 8) = r101;
                    if (v71 >= v24) {
                        v66 = v73;
                        break;
                    }
                }
            }
            v67 = v66 < v29;
            v71 = 1;
            if (v67 == 0) break;
        }
    }
    i32(self + 0x18) = v19;
    i32(self + 0x14) = v21;
    return ret(v67);
}
DECOMP_PORT(00228950, kDiffNoResult)

static void decomp_00228B50(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v131;
    int32_t v133;
    int32_t v136;
    int32_t v138;
    int32_t v16;
    int32_t v17;
    int32_t v24;
    int32_t v34;
    int32_t v38;
    int32_t v40;
    int32_t v48;
    int32_t v49;
    int32_t v53;
    int32_t v56;
    int32_t v57;
    int32_t v58;
    int32_t i;
    int32_t v60;
    int32_t v61;
    int32_t v64;
    int32_t v71;
    int32_t v73;
    int32_t v77;
    int32_t v79;
    int32_t v83;
    int32_t v88;
    int32_t v90;
    int32_t v91;
    int32_t j;
    int32_t v93;
    int32_t v98;
    int32_t v99;
    int32_t v102;
    int32_t v107;
    int32_t v110;
    int32_t v114;
    int32_t v119;
    int32_t v121;
    int32_t v122;
    int32_t v124;
    v16 = i32(self + 0x2C);
    v17 = i32(self + 0x30);
    if ((uint32_t)(b - 1) >= (uint32_t)5) {
        v24 = 0;
        call(f_00331DF0, 0x228BE0, 0x408B90 /* "mesh: invalid anchor style %d" */, b, v16);
    } else if (b == 2) {
        v24 = 4;
    } else if (b == 3) {
        v24 = v16;
    } else if (b == 5) {
        v24 = v17;
    } else {
        v24 = 2;
    }
    v34 = call(f_0012E7D0, 0x228BF0, v24 * 0x10, 0x408CA8 /* "fabric anchors" */);
    v38 = v24 - 1;
    if (v24 != 0) {
        v40 = ~v38 & 3;
        if (v40 != 0) {
            if (v40 < 3) v38 = (1 >= v40 ? v24 - 2 : v38) - 1;
            --v38;
            v48 = (uint32_t)(b - 1) < (uint32_t)5;
            if (v38 == -1) goto L228C58;
        }
        for (;;) {
            v38 -= 4;
            if (v38 == -1) break;
        }
    }
    v48 = (uint32_t)(b - 1) < (uint32_t)5;
L228C58:
    v49 = 0;
    if (v48 != 0) {
        v53 = 0x408CE0;
        if (b == 2) {
            v56 = i32(self + 0x2C);
            v107 = v49 * 0x10 + v34;
            v110 = (i32(self + 0x30) - 1) * v56;
            v57 = i32(self + 4);
            v114 = v110 + v56;
            i16(v107) = v110;
            v119 = v110 * 0xC + v57;
            v121 = i32(v119 + 8);
            u64(v107 + 4) = u64(v119);
            i32(v107 + 0xC) = v121;
            v122 = v114 * 0xC + v57 - 0xC;
            i16(v34 + 0x10) = v114 - 1;
            v124 = i32(v122 + 8);
            u64(v34 + 0x14) = u64(v122);
            i32(v34 + 0x1C) = v124;
            v49 = 2;
        } else {
            if (b == 3) {
                v91 = i32(self + 0x2C);
                j = 0;
                if (v91 <= 0) goto L228E94;
                v93 = i32(self + 4);
                for (;;) {
                    v98 = j * 0xC;
                    v99 = v49 * 0x10 + v34;
                    i16(v99) = j;
                    ++j;
                    v53 = v98 + v93;
                    v102 = i32(v53 + 8);
                    u64(v99 + 4) = u64(v53);
                    i32(v99 + 0xC) = v102;
                    ++v49;
                    if (j >= v91) {
                        i32(self + 0x20) = v24;
                        goto L228E98;
                    }
                }
            } else {
                if (b == 4) {
                    v77 = v49 * 0x10 + v34;
                    v79 = i32(self + 4);
                    v53 = (i32(self + 0x30) - 1) * i32(self + 0x2C);
                    i16(v77) = 0;
                    v83 = i32(v79 + 8);
                    u64(v77 + 4) = u64(v79);
                    i32(v77 + 0xC) = v83;
                    i16(v34 + 0x10) = v53;
                    v88 = v53 * 0xC + v79;
                    v90 = i32(v88 + 8);
                    u64(v34 + 0x14) = u64(v88);
                    i32(v34 + 0x1C) = v90;
                    i32(self + 0x20) = v24;
                    goto L228E98;
                }
                if (b == 5) {
                    v58 = i32(self + 0x30);
                    i = 0;
                    if (v58 <= 0) goto L228E94;
                    v60 = i32(self + 0x2C);
                    v61 = i32(self + 4);
                    for (;;) {
                        v64 = v60 * i;
                        ++i;
                        v53 = v49 * 0x10 + v34;
                        i16(v53) = v64;
                        v71 = v64 * 0xC + v61;
                        v73 = i32(v71 + 8);
                        u64(v53 + 4) = u64(v71);
                        i32(v53 + 0xC) = v73;
                        ++v49;
                        if (i >= v58) {
                            i32(self + 0x20) = v24;
                            goto L228E98;
                        }
                    }
                } else {
                    v56 = i32(self + 0x2C);
                    v57 = i32(self + 4);
                }
            }
        }
        v131 = v49 * 0x10 + v34;
        i16(v131) = 0;
        v133 = v56 * 0xC + v57 - 0xC;
        v53 = v49 * 0x10 + v34 + 0x10;
        v136 = i32(v57 + 8);
        u64(v131 + 4) = u64(v57);
        i32(v131 + 0xC) = v136;
        i16(v53) = v56 - 1;
        v138 = i32(v133 + 8);
        u64(v53 + 4) = u64(v133);
        i32(v53 + 0xC) = v138;
        i32(self + 0x20) = v24;
        goto L228E98;
    }
    v53 = call(f_00331DF0, 0x228E94, 0x408B90 /* "mesh: invalid anchor style %d" */, b);
L228E94:
    i32(self + 0x20) = v24;
L228E98:
    i32(self + 0x1C) = v34;
    return ret(v53);
}
DECOMP_PORT(00228B50, kDiffNoResult)

static void decomp_00228EC0(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v227;
    int32_t v22 = i32(self + 0x30) * i32(self + 0x2C);
    int32_t v23 = v22 * 2;
    int32_t v28 = call(f_0012E7D0, 0x228F1C, v23 * 0xC, 0x408CF8 /* "fabric verts" */);
    int32_t v32 = v23 - 1;
    if (v23 != 0) {
        for (;;) {
            --v32;
            if (v32 == -1) break;
        }
    }
    int32_t v39 = v22 * 0xC;
    i32(self) = v28;
    i32(self + 4) = v28;
    i32(self + 8) = v28 + v39;
    int32_t v41 = call(f_0012E7D0, 0x228F78, v39, 0x408D08 /* "fabric draw tab" */);
    int32_t v44 = i32(self + 0x30);
    int32_t v45 = 0;
    i32(self + 0xC) = v41;
    int32_t v46 = v44;
    i32(self + 0x10) = v22;
    if (v46 > 0) {
        int32_t v47 = i32(self + 0x2C);
        v41 = v46 - 1;
        for (;;) {
            Num r61 = f32(b);
            Num r62 = f32(b + 4);
            int32_t v63 = v47;
            Num r64 = f32(b + 8);
            int32_t i = 0;
            Num r66 = to_float(v45) / to_float(v41);
            Num r67 = f32(b + 0x20);
            Num r68 = f32(b + 0x24);
            Num r69 = f32(b + 0x28);
            Num r71 = f32(b + 0x44);
            Num r72 = f32(b + 0x48);
            Num r74 = f32(b + 0x60);
            Num r76 = f32(b + 0x64);
            Num r78 = f32(b + 0x68);
            f32(frame.sp) = r61 + (f32(b + 0x40) - r61) * r66;
            f32(frame.sp + 4) = r62 + (r71 - r62) * r66;
            f32(frame.sp + 8) = r64 + (r72 - r64) * r66;
            f32(frame.sp + 0x10) = r67 + (r74 - r67) * r66;
            f32(frame.sp + 0x14) = r68 + (r76 - r68) * r66;
            f32(frame.sp + 0x18) = r69 + (r78 - r69) * r66;
            uint64_t v95 = u64(b + 8);
            uint64_t v96 = u64(b + 0x10);
            uint64_t v97 = u64(b + 0x18);
            u64(frame.sp + 0x40) = u64(b);
            u64(frame.sp + 0x48) = v95;
            u64(frame.sp + 0x50) = v96;
            u64(frame.sp + 0x58) = v97;
            uint64_t v99 = u64(b + 0x48);
            uint64_t v100 = u64(b + 0x50);
            uint64_t v101 = u64(b + 0x58);
            u64(frame.sp + 0x60) = u64(b + 0x40);
            u64(frame.sp + 0x68) = v99;
            u64(frame.sp + 0x70) = v100;
            u64(frame.sp + 0x78) = v101;
            i32(frame.sp + 0x80) = i32(frame.sp + 0x50);
            i32(frame.sp + 0x84) = i32(frame.sp + 0x70);
            Num r107 = to_float(u8(frame.sp + 0x80));
            Num r108 = f32(frame.sp + 0x58);
            Num r112 = f32(frame.sp + 0x5C);
            f32(frame.sp + 0x20) = r108 + (f32(frame.sp + 0x78) - r108) * r66;
            f32(frame.sp + 0x24) = r112 + (f32(frame.sp + 0x7C) - r112) * r66;
            i8(frame.sp + 0x88) = to_int(r107 + (to_float(u8(frame.sp + 0x84)) - r107) * r66);
            Num r130 = to_float(u8(frame.sp + 0x81));
            i8(frame.sp + 0x89) = to_int(r130 + (to_float(u8(frame.sp + 0x85)) - r130) * r66);
            Num r139 = to_float(u8(frame.sp + 0x82));
            i8(frame.sp + 0x8A) = to_int(r139 + (to_float(u8(frame.sp + 0x86)) - r139) * r66);
            Num r150 = to_float(u8(frame.sp + 0x83));
            i8(frame.sp + 0x8B) = to_int(r150 + (to_float(u8(frame.sp + 0x87)) - r150) * r66);
            i32(frame.sp + 0x28) = i32(frame.sp + 0x88);
            uint64_t v160 = u64(b + 0x28);
            uint64_t v161 = u64(b + 0x30);
            uint64_t v162 = u64(b + 0x38);
            u64(frame.sp + 0x40) = u64(b + 0x20);
            u64(frame.sp + 0x48) = v160;
            u64(frame.sp + 0x50) = v161;
            u64(frame.sp + 0x58) = v162;
            uint64_t v164 = u64(b + 0x68);
            uint64_t v165 = u64(b + 0x70);
            uint64_t v166 = u64(b + 0x78);
            u64(frame.sp + 0x60) = u64(b + 0x60);
            u64(frame.sp + 0x68) = v164;
            u64(frame.sp + 0x70) = v165;
            u64(frame.sp + 0x78) = v166;
            i32(frame.sp + 0x8C) = i32(frame.sp + 0x50);
            i32(frame.sp + 0x90) = i32(frame.sp + 0x70);
            Num r172 = to_float(u8(frame.sp + 0x8C));
            Num r173 = f32(frame.sp + 0x58);
            Num r177 = f32(frame.sp + 0x5C);
            f32(frame.sp + 0x30) = r173 + (f32(frame.sp + 0x78) - r173) * r66;
            f32(frame.sp + 0x34) = r177 + (f32(frame.sp + 0x7C) - r177) * r66;
            i8(frame.sp + 0x94) = to_int(r172 + (to_float(u8(frame.sp + 0x90)) - r172) * r66);
            Num r195 = to_float(u8(frame.sp + 0x8D));
            i8(frame.sp + 0x95) = to_int(r195 + (to_float(u8(frame.sp + 0x91)) - r195) * r66);
            Num r204 = to_float(u8(frame.sp + 0x8E));
            i8(frame.sp + 0x96) = to_int(r204 + (to_float(u8(frame.sp + 0x92)) - r204) * r66);
            Num r215 = to_float(u8(frame.sp + 0x8F));
            i8(frame.sp + 0x97) = to_int(r215 + (to_float(u8(frame.sp + 0x93)) - r215) * r66);
            i32(frame.sp + 0x38) = i32(frame.sp + 0x94);
            if (v63 <= 0) {
                v227 = v45 + 1;
            } else {
                v227 = v45 + 1;
                for (;;) {
                    Num r233 = f32(frame.sp);
                    Num r234 = f32(frame.sp + 4);
                    Num r238 = f32(frame.sp + 8);
                    Num r239 = to_float(i) / to_float(v63 - 1);
                    int32_t v250 = (v45 * v63 + i) * 0xC;
                    ++i;
                    int32_t v257 = v250 + i32(self + 8);
                    int32_t v259 = v250 + i32(self + 4);
                    f32(frame.sp + 0x40) = r233 + (f32(frame.sp + 0x10) - r233) * r239;
                    f32(frame.sp + 0x44) = r234 + (f32(frame.sp + 0x14) - r234) * r239;
                    f32(frame.sp + 0x48) = r238 + (f32(frame.sp + 0x18) - r238) * r239;
                    int32_t v262 = i32(frame.sp + 0x48);
                    u64(v257) = u64(frame.sp + 0x40);
                    i32(v257 + 8) = v262;
                    int32_t v264 = i32(self + 8) + v250;
                    int32_t v266 = i32(v264 + 8);
                    u64(v259) = u64(v264);
                    i32(v259 + 8) = v266;
                    Num r268 = f32(frame.sp + 0x20);
                    int32_t v270 = v250 + i32(self + 0xC);
                    i32(frame.sp + 0x98) = i32(frame.sp + 0x28);
                    i32(frame.sp + 0x9C) = i32(frame.sp + 0x38);
                    f32(v270) = r268 + (f32(frame.sp + 0x30) - r268) * r239;
                    Num r276 = f32(frame.sp + 0x24);
                    f32(v270 + 4) = r276 + (f32(frame.sp + 0x34) - r276) * r239;
                    Num r286 = to_float(u8(frame.sp + 0x98));
                    i8(frame.sp + 0xA0) = to_int(r286 + (to_float(u8(frame.sp + 0x9C)) - r286) * r239);
                    Num r295 = to_float(u8(frame.sp + 0x99));
                    i8(frame.sp + 0xA1) = to_int(r295 + (to_float(u8(frame.sp + 0x9D)) - r295) * r239);
                    Num r306 = to_float(u8(frame.sp + 0x9A));
                    i8(frame.sp + 0xA2) = to_int(r306 + (to_float(u8(frame.sp + 0x9E)) - r306) * r239);
                    Num r317 = to_float(u8(frame.sp + 0x9B));
                    i8(frame.sp + 0xA3) = to_int(r317 + (to_float(u8(frame.sp + 0x9F)) - r317) * r239);
                    i32(v270 + 8) = i32(frame.sp + 0xA0);
                    v63 = i32(self + 0x2C);
                    v47 = v63;
                    if (i >= v63) {
                        v44 = i32(self + 0x30);
                        break;
                    }
                }
            }
            v45 = v227;
            v41 = v44 - 1;
            if (v45 >= v44) break;
        }
    }
    return ret(v41);
}
DECOMP_PORT(00228EC0, kDiffNoResult)

static void decomp_00229650(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v97;
    Num r25 = f32(b);
    Num r26 = f32(b + 0x20);
    Num r27 = f32(b + 0x60);
    Num r28 = r25 - r26;
    Num r29 = f32(b + 4);
    Num r30 = f32(b + 8);
    Num r31 = r26 - r27;
    Num r32 = f32(b + 0x40);
    f32(frame.sp) = r28;
    Num r33 = r25 - r32;
    Num r35 = r32 - r27;
    Num r36 = r29 - f32(b + 0x24);
    f32(frame.sp + 4) = r36;
    Num r37 = f32(b + 0x28);
    f32(frame.sp) = r35;
    Num r38 = r30 - r37;
    f32(frame.sp + 8) = r38;
    Num r45 = f32(b + 0x44) - f32(b + 0x64);
    f32(frame.sp + 4) = r45;
    Num r46 = f32(b + 0x48);
    Num r47 = f32(b + 0x68);
    f32(frame.sp) = r33;
    Num r48 = r46 - r47;
    f32(frame.sp + 8) = r48;
    Num r54 = r29 - f32(b + 0x44);
    Num r55 = max(sqrt(r35 * r35 + r45 * r45 + r48 * r48), sqrt(r28 * r28 + r36 * r36 + r38 * r38));
    f32(frame.sp + 4) = r54;
    Num r56 = f32(b + 0x48);
    f32(frame.sp) = r31;
    Num r57 = r30 - r56;
    f32(frame.sp + 8) = r57;
    Num r64 = f32(b + 0x24) - f32(b + 0x64);
    f32(frame.sp + 4) = r64;
    Num r67 = f32(b + 0x28) - f32(b + 0x68);
    f32(frame.sp + 8) = r67;
    Num r72 = max(sqrt(r31 * r31 + r64 * r64 + r67 * r67), sqrt(r33 * r33 + r54 * r54 + r57 * r57));
    if ((e & 4) == 0) {
        if ((e & 1) != 0) {
            int32_t v114 = to_int(r55 * f32(b + 0x80) * 3.0f);
            int32_t v116 = to_int(r72 * f32(b + 0x84) * 3.0f);
            int32_t v119 = 2 < v114 ? v114 : 2;
            int32_t v120 = 2 < v116 ? v116 : 2;
            v97 = 3 >= v120 ? v120 : 4;
            i32(self + 0x2C) = 7 >= v119 ? v119 : 8;
        } else {
            int32_t v86 = to_int(r55 * f32(b + 0x80));
            int32_t v89 = to_int(r72 * f32(b + 0x84));
            int32_t v92 = 2 < v86 ? v86 : 2;
            int32_t v93 = 2 < v89 ? v89 : 2;
            v97 = 3 >= v93 ? v93 : 4;
            i32(self + 0x2C) = 7 >= v92 ? v92 : 8;
        }
        i32(self + 0x30) = v97;
    } else {
        i32(self + 0x30) = 2;
        i32(self + 0x2C) = 2;
    }
    Num r124 = f32(b + 0x58);
    Num r126 = f32(b + 0x78);
    Num r128 = f32(b + 0x5C);
    Num r129 = f32(b + 0x7C);
    Num r131 = f32(b + 0x38);
    Num r133 = f32(b + 0x3C);
    Num r135 = f32(b + 0x18);
    Num r137 = f32(b + 0x1C);
    i32(self + 0x24) = call(f_00355290, 0x2298DC, c, 0);
    f32(self + 0x28) = call_f(f_0039C890, 0x229900, Num(max(abs(max(max(max(r129, r128), r133), r137) - min(min(min(r129, r128), r133), r137)), abs(max(max(max(r126, r124), r131), r135) - min(min(min(r126, r124), r131), r135))) / max(r72, r55))) * 1.442695f;
    call(f_00228EC0, 0x229920, self, b);
    call(f_00228950, 0x229928, self);
    return ret(call(f_00228B50, 0x229934, self, d));
}
DECOMP_PORT(00229650, kDiffNoResult)

static void decomp_00229968(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v6 = i32(self + 0xC);
    if (v6 == 0) {
        v10 = i32(self);
    } else {
        v7 = call(f_0012DC38, 0x22998C, v6);
        v10 = i32(self);
    }
    if (v10 == 0) return ret(v7);
    return tail(frame, f_0012DC38, v10);
}
DECOMP_PORT(00229968, kDiffNoResult)

static void decomp_002299B0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v6 = i32(self + 0x1C);
    if (v6 == 0) {
        v10 = i32(self + 0x14);
    } else {
        call(f_0012DC38, 0x2299D4, v6);
        v10 = i32(self + 0x14);
    }
    if (v10 != 0) call(f_0012DC38, 0x2299E8, v10);
    call(f_00229968, 0x2299F0, self);
    return tail(frame, f_00351320, i32(self + 0x24));
}
DECOMP_PORT(002299B0, kDiffNoResult)

static void decomp_00229A08(void) {
    Frame frame(0x10);
    int32_t v20 = result();
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x18);
    int32_t i = 0;
    if (v1 > 0) {
        int32_t v5 = i32(self + 4);
        int32_t v6 = i32(self + 0x14);
        for (;;) {
            int32_t v9 = v6 + i * 8;
            ++i;
            v20 = u16(v9) * 0xC + v5;
            int32_t v25 = u16(v9 + 2) * 0xC + v5;
            Num r27 = f32(v25) - f32(v20);
            f32(frame.sp) = r27;
            Num r30 = f32(v25 + 4) - f32(v20 + 4);
            f32(frame.sp + 4) = r30;
            Num r33 = f32(v25 + 8) - f32(v20 + 8);
            f32(frame.sp + 8) = r33;
            Num r37 = f32(v9 + 4);
            Num r43 = 0.5f - r37 / (r27 * r27 + r30 * r30 + r33 * r33 + r37);
            Num r44 = r43 * 0.5f;
            Num r45 = r43 * -0.5f;
            f32(v20) = f32(v20) + r27 * r44;
            f32(v20 + 4) = f32(v20 + 4) + f32(frame.sp + 4) * r44;
            f32(v20 + 8) = f32(v20 + 8) + f32(frame.sp + 8) * r44;
            f32(v25) = f32(v25) + f32(frame.sp) * r45;
            f32(v25 + 4) = f32(v25 + 4) + f32(frame.sp + 4) * r45;
            f32(v25 + 8) = f32(v25 + 8) + f32(frame.sp + 8) * r45;
            if (i >= v1) break;
        }
    }
    return ret(v20);
}
DECOMP_PORT(00229A08, kDiffNoResult)

static void decomp_00229B30(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v76;
    int32_t v77;
    int32_t v78;
    Num r18;
    int32_t v88;
    int32_t v34;
    int32_t v37;
    int32_t i;
    int32_t v40;
    int32_t v41;
    int32_t v42;
    int32_t v45;
    int32_t v48;
    int32_t v53;
    int32_t v55;
    int32_t v56;
    r18 = call_f(f_0034F4A8, 0x229B6C, Num(f32(self + 0x28)));
    call(f_0034F8D0, 0x229B78, i32(self + 0x24));
    v34 = 1;
    if (call(f_0035DF10, 0x229B90, (i32(self + 0x30) * 2 - 2) * i32(self + 0x2C)) != 0) {
        v37 = 1;
        if (v34 < i32(self + 0x30)) {
            for (;;) {
                i = 0;
                if (v34 != 0) {
                    v40 = i32(self + 0x2C);
                    v41 = v37 - 1;
                    if (v40 > 0) {
                        v42 = v37 + 1;
                        v45 = v41 * v40;
                        for (;;) {
                            v48 = 0 < i;
                            v34 = 0;
                            v53 = (v45 + i) * 0xC;
                            v55 = i32(self + 0xC) + v53;
                            v56 = i32(self + 4) + v53;
                            if (call(f_00361708, 0x229C14, i32(v55 + 8), v48, Num(f32(v56)), Num(f32(v56 + 4)), Num(f32(v56 + 8)), Num(f32(v55)), Num(f32(v55 + 4))) != 0) goto L229C80;
                            v76 = (v37 * i32(self + 0x2C) + i) * 0xC;
                            v77 = i32(self + 0xC) + v76;
                            v78 = i32(self + 4) + v76;
                            v34 = call(f_00361708, 0x229C58, i32(v77 + 8), v48, Num(f32(v78)), Num(f32(v78 + 4)), Num(f32(v78 + 8)), Num(f32(v77)), Num(f32(v77 + 4))) == 0 ? 1 : v34;
                            ++i;
                            if (v34 == 0) goto L229C80;
                            v88 = i32(self + 0x2C);
                            v45 = v41 * v88;
                            if (i >= v88) {
                                v37 = v42;
                                goto L229C84;
                            }
                        }
                    }
                }
                v42 = v37 + 1;
L229C80:
                v37 = v42;
L229C84:
                if (v34 == 0 || v42 >= i32(self + 0x30)) break;
            }
        }
        call(f_00361BC8, 0x229CA4);
    }
    call(f_0034F888, 0x229CAC);
    return tail(frame, f_0034F4A8, r18);
}
DECOMP_PORT(00229B30, kDiffNoResult)

static void decomp_00229CE8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v8 = i32(self + 0x900);
    int32_t i = 0;
    if (v8 <= 0) {
        v11 = b & 1;
        i32(self + 0x900) = 0;
    } else {
        v11 = b & 1;
        for (;;) {
            int32_t v15 = i * 0x48;
            ++i;
            call(f_002299B0, 0x229D28, v15 + self);
            v8 = i < i32(self + 0x900);
            if (v8 == 0) {
                i32(self + 0x900) = 0;
                break;
            }
        }
    }
    if (v11 == 0) return ret(v8);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00229CE8, kDiffNoResult)

static void decomp_00229D80(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v61;
    int32_t v62;
    int32_t v118;
    int32_t v24 = 0;
    if (abs(call_f(f_002114B0, 0x229DBC)) <= 1.1920929e-07f) v24 = 1;
    int32_t v25 = i32(self + 0x900);
    int32_t v26 = v24 ^ 1;
    int32_t v27 = 0;
    if (v25 > 0) {
        for (;;) {
            int32_t v35 = v27 * 0x48 + self;
            if (v26 == 0) {
                v62 = v27 + 1;
                v118 = i32(v35 + 0x34);
            } else {
                Num r36 = f32(v35 + 0x40);
                Num r38 = f32(v35 + 0x3C);
                call(f_00211460, 0x229E20, frame.sp + 0x10);
                int32_t i = 0;
                Num r47 = f32(frame.sp + 0x10) * r36;
                Num r48 = f32(v35 + 0x44);
                Num r49 = f32(frame.sp + 0x18) * r36;
                int32_t v50 = i32(v35 + 0x10);
                Num r51 = f32(frame.sp + 0x14) * r36 - r38;
                f32(frame.sp) = r47;
                f32(frame.sp + 8) = r49;
                f32(frame.sp + 4) = r51;
                Num r59 = r48 - 1.0f;
                f32(frame.sp + 0x20) = r47 * 0.0002777778f;
                Num r60 = 2.0f - r48;
                f32(frame.sp + 0x28) = r49 * 0.0002777778f;
                f32(frame.sp + 0x24) = r51 * 0.0002777778f;
                if (v50 <= 0) {
                    v61 = i32(v35 + 4);
                    v62 = v27 + 1;
                    i32(v35 + 4) = i32(v35 + 8);
                } else {
                    v61 = i32(v35 + 4);
                    v62 = v27 + 1;
                    int32_t v63 = i32(v35 + 8);
                    for (;;) {
                        int32_t v68 = i * 0xC;
                        ++i;
                        int32_t v72 = v61 + v68;
                        int32_t v74 = v63 + v68;
                        Num r76 = f32(frame.sp + 0x20) + f32(v72) * r60;
                        f32(frame.sp + 0x30) = r76;
                        f32(frame.sp + 0x34) = f32(frame.sp + 0x24) + f32(v72 + 4) * r60;
                        f32(frame.sp + 0x38) = f32(frame.sp + 0x28) + f32(v72 + 8) * r60;
                        f32(v74) = r76 + f32(v74) * r59;
                        f32(v74 + 4) = f32(frame.sp + 0x34) + f32(v74 + 4) * r59;
                        f32(v74 + 8) = f32(frame.sp + 0x38) + f32(v74 + 8) * r59;
                        if (i >= v50) {
                            i32(v35 + 4) = v63;
                            break;
                        }
                    }
                }
                int32_t v95 = 0;
                i32(v35 + 8) = v61;
                for (;;) {
                    call(f_00229A08, 0x229F58, v35);
                    int32_t j = 0;
                    if (i32(v35 + 0x20) <= 0) {
                        ++v95;
                    } else {
                        int32_t v103 = v95 + 1;
                        int32_t v104 = i32(v35 + 0x1C);
                        for (;;) {
                            int32_t v105 = j * 0x10;
                            ++j;
                            int32_t v107 = v104 + v105;
                            int32_t v112 = u16(v107) * 0xC + i32(v35 + 4);
                            int32_t v114 = i32(v107 + 0xC);
                            u64(v112) = u64(v107 + 4);
                            i32(v112 + 8) = v114;
                            if (j >= i32(v35 + 0x20)) {
                                v95 = v103;
                                break;
                            }
                            v104 = i32(v35 + 0x1C);
                        }
                    }
                    if (v95 > 0) {
                        v118 = i32(v35 + 0x34);
                        break;
                    }
                }
            }
            v27 = v62;
            v25 = call(f_00359198, 0x229FE8, b, v118);
            int32_t v123 = v27 < i32(self + 0x900);
            i32(v35 + 0x38) = v25;
            if (v123 == 0) break;
        }
    }
    return ret(v25);
}
DECOMP_PORT(00229D80, 0)

static void decomp_0022A030(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v51;
    int32_t v122;
    int32_t v20 = i32(self + 0x900);
    if (v20 >= 0x20) {
        call(f_00331DF0, 0x22A088, 0x408D18 /* "mesh: exceeded uniform fabric limit" */, b, c, d, e);
        v20 = i32(self + 0x900);
    }
    int32_t v33 = v20 * 0x48;
    int32_t v39 = v33 + self;
    int32_t v40 = call_at(i32(i32(d) + 0x14), 0x22A0B0, d, 0x408D40 /* "anchor" */, v33);
    if (call(f_003A72D8, 0x22A0C8, v40, i32(0x3D2108)) != 0) {
        int32_t v52 = i32(0x3D210C);
        if (call(f_003A72D8, 0x22A0E0, v40, v52) != 0) {
            int32_t v57 = i32(0x3D2110);
            if (call(f_003A72D8, 0x22A0F8, v40, v57) != 0) {
                int32_t v62 = i32(0x3D2114);
                if (call(f_003A72D8, 0x22A110, v40, v62) != 0) {
                    int32_t v67 = i32(0x3D2118);
                    if (call(f_003A72D8, 0x22A128, v40, v67) != 0) {
                        v51 = 0;
                        call(f_00331DF0, 0x22A148, 0x408BB0 /* "mesh: invalid anchor style %s" */, v40);
                    } else {
                        v51 = 5;
                    }
                } else {
                    v51 = 4;
                }
            } else {
                v51 = 3;
            }
        } else {
            v51 = 2;
        }
    } else {
        v51 = 1;
    }
    int32_t v91 = call_at(i32(i32(d) + 0x30), 0x22A16C, d, 0x408BD0 /* "flag" */, 0) != 0;
    int32_t v103 = call_at(i32(i32(d) + 0x30), 0x22A18C, d, 0x408BD8 /* "career_win" */, 0) != 0 ? v91 | 2 : v91;
    int32_t v115 = call_at(i32(i32(d) + 0x30), 0x22A1B0, d, 0x408BE8 /* "rigid" */, 0) != 0 ? v103 | 4 : v103;
    if ((v115 & 5) != 5) {
        v122 = b;
    } else {
        call(f_00331DF0, 0x22A1D4, 0x408BF0 /* "mesh: flags can't be rigid" */);
        v122 = b;
    }
    call(f_00229650, 0x22A1EC, v39, v122, c, v51, v115);
    int32_t v130 = i32(d);
    i32(v39 + 0x34) = e;
    i32(v39 + 0x38) = 1;
    Num r138 = call_f_at(i32(v130 + 0x24), 0x22A20C, d, 0x408D48 /* "gravity" */);
    int32_t v147 = i32(i32(d) + 0x24);
    f32(v39 + 0x3C) = r138 * 9.81f;
    Num r151 = call_f_at(v147, 0x22A238, d, 0x408D50 /* "wind" */);
    int32_t v152 = i32(d);
    f32(v39 + 0x40) = r151;
    Num r160 = call_f_at(i32(v152 + 0x24), 0x22A254, d, 0x408D58 /* "drag" */, v152);
    int32_t v161 = i32(self + 0x900);
    f32(v39 + 0x44) = r160;
    i32(self + 0x900) = v161 + 1;
    return ret(v161 + 1);
}
DECOMP_PORT(0022A030, 0)

static void decomp_0022A298(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v8 = i32(self + 0x2A0);
    int32_t i = 0;
    if (v8 <= 0) {
        v11 = b & 1;
        i32(self + 0x2A0) = 0;
    } else {
        v11 = b & 1;
        for (;;) {
            int32_t v15 = i * 0x54;
            ++i;
            call(f_002299B0, 0x22A2D8, v15 + self);
            v8 = i < i32(self + 0x2A0);
            if (v8 == 0) {
                i32(self + 0x2A0) = 0;
                break;
            }
        }
    }
    if (v11 == 0) return ret(v8);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0022A298, kDiffNoResult)

static void decomp_0022A330(void) {
    Frame frame(0x290);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v166;
    int32_t v44;
    int32_t v107;
    i32(frame.sp + 0x194) = b;
    int32_t v31 = 0;
    if (abs(call_f(f_002114B0, 0x22A38C)) <= 1.1920929e-07f) v31 = 1;
    int32_t v32 = i32(self + 0x2A0);
    int32_t v33 = v31 ^ 1;
    int32_t v34 = 0;
    if (v32 > 0) {
        for (;;) {
            int32_t v40 = v34 * 0x54 + self;
            if (v33 == 0) {
                v44 = v34 + 1;
                v166 = i32(v40 + 0x34);
            } else {
                Num r41 = f32(v40 + 0x3C);
                Num r43 = f32(v40 + 0x40);
                v44 = v34 + 1;
                int32_t v45 = i32(v40 + 0x10);
                i32(frame.sp + 0x190) = 0;
                int32_t i = 0;
                call(f_00211430, 0x22A404, frame.sp + 0x180, frame.sp + 0x190);
                Num r54 = f32(frame.sp + 0x184);
                Num r55 = f32(frame.sp + 0x190) * r43;
                Num r57 = f32(v40 + 0x48);
                Num r58 = f32(v40 + 0x4C);
                Num r60 = f32(frame.sp + 0x180);
                Num r61 = f32(frame.sp + 0x188);
                Num r62 = f32(v40 + 0x50) * r55;
                f32(frame.sp + 0x190) = r55;
                Num r66 = r57 * r55;
                Num r67 = r58 * r55;
                if (v45 > 0) {
                    for (;;) {
                        int32_t v78 = i * 0xC;
                        ++i;
                        int32_t v82 = v78 + frame.sp;
                        f32(v82) = r60 * r55 + call_f(f_002E8648, 0x22A464, Num(-r66), r66);
                        f32(v82 + 4) = r54 * r55 - r41 + call_f(f_002E8648, 0x22A484, Num(-r67), r67);
                        f32(v82 + 8) = r61 * r55 + call_f(f_002E8648, 0x22A498, Num(-r62), r62);
                        if (i >= v45) break;
                    }
                }
                Num r94 = f32(v40 + 0x44);
                int32_t j = 0;
                int32_t v101 = i32(v40 + 0x10);
                Num r102 = 2.0f - r94;
                Num r106 = r94 - 1.0f;
                if (v101 <= 0) {
                    v107 = i32(v40 + 4);
                    i32(v40 + 4) = i32(v40 + 8);
                } else {
                    v107 = i32(v40 + 4);
                    int32_t v108 = i32(v40 + 8);
                    for (;;) {
                        int32_t v111 = j * 0xC;
                        ++j;
                        int32_t v113 = v107 + v111;
                        int32_t v114 = v108 + v111;
                        int32_t v116 = v111 + frame.sp;
                        Num r117 = f32(v113) * r102;
                        f32(frame.sp + 0x180) = r117;
                        Num r119 = f32(v113 + 4) * r102;
                        f32(frame.sp + 0x184) = r119;
                        Num r121 = f32(v113 + 8) * r102;
                        f32(frame.sp + 0x188) = r121;
                        Num r124 = r117 + f32(v114) * r106;
                        f32(frame.sp + 0x180) = r124;
                        f32(frame.sp + 0x184) = r119 + f32(v114 + 4) * r106;
                        f32(frame.sp + 0x188) = r121 + f32(v114 + 8) * r106;
                        f32(v114) = r124 + f32(v116) * 0.0002777778f;
                        f32(v114 + 4) = f32(frame.sp + 0x184) + f32(v116 + 4) * 0.0002777778f;
                        f32(v114 + 8) = f32(frame.sp + 0x188) + f32(v116 + 8) * 0.0002777778f;
                        if (j >= v101) {
                            i32(v40 + 4) = v108;
                            break;
                        }
                    }
                }
                int32_t v143 = 0;
                i32(v40 + 8) = v107;
                for (;;) {
                    call(f_00229A08, 0x22A5B8, v40);
                    int32_t k = 0;
                    if (i32(v40 + 0x20) <= 0) {
                        ++v143;
                    } else {
                        int32_t v151 = v143 + 1;
                        int32_t v152 = i32(v40 + 0x1C);
                        for (;;) {
                            int32_t v153 = k * 0x10;
                            ++k;
                            int32_t v155 = v152 + v153;
                            int32_t v160 = u16(v155) * 0xC + i32(v40 + 4);
                            int32_t v162 = i32(v155 + 0xC);
                            u64(v160) = u64(v155 + 4);
                            i32(v160 + 8) = v162;
                            if (k >= i32(v40 + 0x20)) {
                                v143 = v151;
                                break;
                            }
                            v152 = i32(v40 + 0x1C);
                        }
                    }
                    if (v143 > 0) {
                        v166 = i32(v40 + 0x34);
                        break;
                    }
                }
            }
            v32 = call(f_00359198, 0x22A644, i32(frame.sp + 0x194), v166);
            v34 = v44;
            int32_t v171 = v34 < i32(self + 0x2A0);
            i32(v40 + 0x38) = v32;
            if (v171 == 0) break;
        }
    }
    return ret(v32);
}
DECOMP_PORT(0022A330, 0)

static void decomp_0022A6B0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v51;
    int32_t v122;
    int32_t v20 = i32(self + 0x2A0);
    if (v20 >= 8) {
        call(f_00331DF0, 0x22A708, 0x408D60 /* "mesh: exceeded non-uniform fabric limit" */, b, c, d, e);
        v20 = i32(self + 0x2A0);
    }
    int32_t v33 = v20 * 0x54;
    int32_t v39 = v33 + self;
    int32_t v40 = call_at(i32(i32(d) + 0x14), 0x22A730, d, 0x408D40 /* "anchor" */, v33);
    if (call(f_003A72D8, 0x22A748, v40, i32(0x3D2108)) != 0) {
        int32_t v52 = i32(0x3D210C);
        if (call(f_003A72D8, 0x22A760, v40, v52) != 0) {
            int32_t v57 = i32(0x3D2110);
            if (call(f_003A72D8, 0x22A778, v40, v57) != 0) {
                int32_t v62 = i32(0x3D2114);
                if (call(f_003A72D8, 0x22A790, v40, v62) != 0) {
                    int32_t v67 = i32(0x3D2118);
                    if (call(f_003A72D8, 0x22A7A8, v40, v67) != 0) {
                        v51 = 0;
                        call(f_00331DF0, 0x22A7C8, 0x408BB0 /* "mesh: invalid anchor style %s" */, v40);
                    } else {
                        v51 = 5;
                    }
                } else {
                    v51 = 4;
                }
            } else {
                v51 = 3;
            }
        } else {
            v51 = 2;
        }
    } else {
        v51 = 1;
    }
    int32_t v91 = call_at(i32(i32(d) + 0x30), 0x22A7EC, d, 0x408BD0 /* "flag" */, 0) != 0;
    int32_t v103 = call_at(i32(i32(d) + 0x30), 0x22A80C, d, 0x408BD8 /* "career_win" */, 0) != 0 ? v91 | 2 : v91;
    int32_t v115 = call_at(i32(i32(d) + 0x30), 0x22A830, d, 0x408BE8 /* "rigid" */, 0) != 0 ? v103 | 4 : v103;
    if ((v115 & 5) != 5) {
        v122 = b;
    } else {
        call(f_00331DF0, 0x22A854, 0x408BF0 /* "mesh: flags can't be rigid" */);
        v122 = b;
    }
    call(f_00229650, 0x22A86C, v39, v122, c, v51, v115);
    int32_t v130 = i32(d);
    i32(v39 + 0x34) = e;
    i32(v39 + 0x38) = 1;
    Num r138 = call_f_at(i32(v130 + 0x24), 0x22A88C, d, 0x408D48 /* "gravity" */);
    int32_t v147 = i32(i32(d) + 0x24);
    f32(v39 + 0x3C) = r138 * 9.81f;
    Num r151 = call_f_at(v147, 0x22A8B8, d, 0x408D50 /* "wind" */);
    int32_t v152 = i32(d);
    f32(v39 + 0x40) = r151;
    Num r160 = call_f_at(i32(v152 + 0x24), 0x22A8D4, d, 0x408D58 /* "drag" */);
    int32_t v161 = i32(d);
    f32(v39 + 0x44) = r160;
    call_at(i32(v161 + 0x34), 0x22A8F4, frame.sp, d, 0x408D88 /* "random_wind" */);
    int32_t v172 = i32(frame.sp + 8);
    u64(v39 + 0x48) = u64(frame.sp);
    i32(v39 + 0x50) = v172;
    int32_t v174 = i32(self + 0x2A0);
    i32(self + 0x2A0) = v174 + 1;
    return ret(v174 + 1);
}
DECOMP_PORT(0022A6B0, 0)

static void decomp_0022A948(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v8 = i32(self + 0x120);
    int32_t i = 0;
    if (v8 <= 0) {
        v11 = b & 1;
        i32(self + 0x120) = 0;
    } else {
        v11 = b & 1;
        for (;;) {
            int32_t v15 = i * 0x48;
            ++i;
            call(f_002299B0, 0x22A988, v15 + self);
            v8 = i < i32(self + 0x120);
            if (v8 == 0) {
                i32(self + 0x120) = 0;
                break;
            }
        }
    }
    if (v11 == 0) return ret(v8);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0022A948, kDiffNoResult)

static void decomp_0022A9E0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v47;
    int32_t v48;
    int32_t v13 = i32(self + 0x120);
    int32_t v14 = 0;
    if (v13 > 0) {
        v13 = 0x48;
        for (;;) {
            int32_t v22 = v14 * v13 + self;
            Num r23 = f32(v22 + 0x40);
            Num r24 = f32(v22 + 0x3C);
            call(f_00211460, 0x22AA40, frame.sp + 0x10);
            int32_t i = 0;
            Num r33 = f32(frame.sp + 0x10) * r23;
            int32_t v34 = i32(v22 + 0x10);
            Num r35 = f32(frame.sp + 0x18) * r23;
            Num r38 = f32(frame.sp + 0x14) * r23 - r24;
            f32(frame.sp) = r33;
            f32(frame.sp + 8) = r35;
            f32(frame.sp + 4) = r38;
            Num r44 = f32(v22 + 0x44);
            f32(frame.sp + 0x20) = r33 * 0.0002777778f;
            Num r45 = r44 - 1.0f;
            f32(frame.sp + 0x24) = r38 * 0.0002777778f;
            Num r46 = 2.0f - r44;
            f32(frame.sp + 0x28) = r35 * 0.0002777778f;
            if (v34 <= 0) {
                v47 = i32(v22 + 4);
                v48 = v14 + 1;
                i32(v22 + 4) = i32(v22 + 8);
            } else {
                v47 = i32(v22 + 4);
                v48 = v14 + 1;
                int32_t v49 = i32(v22 + 8);
                for (;;) {
                    int32_t v54 = i * 0xC;
                    ++i;
                    int32_t v58 = v47 + v54;
                    int32_t v60 = v49 + v54;
                    Num r62 = f32(frame.sp + 0x20) + f32(v58) * r46;
                    f32(frame.sp + 0x30) = r62;
                    f32(frame.sp + 0x34) = f32(frame.sp + 0x24) + f32(v58 + 4) * r46;
                    f32(frame.sp + 0x38) = f32(frame.sp + 0x28) + f32(v58 + 8) * r46;
                    f32(v60) = r62 + f32(v60) * r45;
                    f32(v60 + 4) = f32(frame.sp + 0x34) + f32(v60 + 4) * r45;
                    f32(v60 + 8) = f32(frame.sp + 0x38) + f32(v60 + 8) * r45;
                    if (i >= v34) {
                        i32(v22 + 4) = v49;
                        break;
                    }
                }
            }
            int32_t v81 = 0;
            i32(v22 + 8) = v47;
            for (;;) {
                call(f_00229A08, 0x22AB78, v22);
                int32_t j = 0;
                if (i32(v22 + 0x20) <= 0) {
                    ++v81;
                } else {
                    int32_t v89 = v81 + 1;
                    int32_t v90 = i32(v22 + 0x1C);
                    for (;;) {
                        int32_t v91 = j * 0x10;
                        ++j;
                        int32_t v93 = v90 + v91;
                        int32_t v98 = u16(v93) * 0xC + i32(v22 + 4);
                        int32_t v100 = i32(v93 + 0xC);
                        u64(v98) = u64(v93 + 4);
                        i32(v98 + 8) = v100;
                        if (j >= i32(v22 + 0x20)) {
                            v81 = v89;
                            break;
                        }
                        v90 = i32(v22 + 0x1C);
                    }
                }
                if (v81 > 0) {
                    v14 = v48;
                    v13 = 0x48;
                    if (v48 < i32(self + 0x120)) break;
                    return ret(v13);
                }
            }
        }
    }
    return ret(v13);
}
DECOMP_PORT(0022A9E0, kDiffNoResult)

static void decomp_0022AC30(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v116;
    if (i32(self + 0x120) >= 4) call(f_00331DF0, 0x22AC7C, 0x408D98 /* "mesh: exceeded manual fabric limit" */, b, c);
    int32_t v35 = call_at(i32(i32(b) + 0x30), 0x22AC98, b, 0x408BD0 /* "flag" */, 0) != 0;
    int32_t v47 = call_at(i32(i32(b) + 0x30), 0x22ACB8, b, 0x408BD8 /* "career_win" */, 0) != 0 ? v35 | 2 : v35;
    int32_t v59 = call_at(i32(i32(b) + 0x30), 0x22ACDC, b, 0x408BE8 /* "rigid" */, 0) != 0 ? v47 | 4 : v47;
    int32_t v62 = v59 & 2;
    if ((v59 & 5) == 5) {
        call(f_00331DF0, 0x22AD00, 0x408BF0 /* "mesh: flags can't be rigid" */);
        v62 = v59 & 2;
    }
    int32_t v69 = v59 & 1;
    if (v62 != 0) {
        v69 = call(f_002DE250, 0x22AD14);
        if (v69 == 0) return ret(v69);
        v69 = v59 & 1;
        if (call(f_002E27F8, 0x22AD24, 2) == 0) return ret(v69);
    }
    if (v69 != 0) call(f_00331DF0, 0x22AD3C, 0x408DC0 /* "mesh: only uniform meshes can be added manually" */);
    int32_t v94 = i32(self + 0x120) * 0x48 + self;
    int32_t v95 = call_at(i32(i32(b) + 0x14), 0x22AD64, b, 0x408DF0 /* "texture" */, 0x48);
    int32_t v105 = call_at(i32(i32(b) + 0x14), 0x22AD80, b, 0x408D40 /* "anchor" */);
    if (call(f_003A72D8, 0x22AD98, v105, i32(0x3D2108)) != 0) {
        int32_t v117 = i32(0x3D210C);
        if (call(f_003A72D8, 0x22ADB0, v105, v117) != 0) {
            int32_t v122 = i32(0x3D2110);
            if (call(f_003A72D8, 0x22ADC8, v105, v122) != 0) {
                int32_t v127 = i32(0x3D2114);
                if (call(f_003A72D8, 0x22ADE0, v105, v127) != 0) {
                    int32_t v132 = i32(0x3D2118);
                    if (call(f_003A72D8, 0x22ADF8, v105, v132) != 0) {
                        v116 = 0;
                        call(f_00331DF0, 0x22AE18, 0x408BB0 /* "mesh: invalid anchor style %s" */, v105);
                    } else {
                        v116 = 5;
                    }
                } else {
                    v116 = 4;
                }
            } else {
                v116 = 3;
            }
        } else {
            v116 = 2;
        }
    } else {
        v116 = 1;
    }
    call(f_002286E8, 0x22AE28, frame.sp, b, c);
    call(f_00229650, 0x22AE40, v94, frame.sp, v95, v116, v59);
    int32_t v157 = i32(b);
    i32(v94 + 0x38) = 1;
    int32_t v160 = i32(v157 + 0x24);
    i32(v94 + 0x34) = -1;
    Num r167 = call_f_at(v160, 0x22AE68, b, 0x408D48 /* "gravity" */, v160);
    int32_t v176 = i32(i32(b) + 0x24);
    f32(v94 + 0x3C) = r167 * 9.81f;
    Num r180 = call_f_at(v176, 0x22AE94, b, 0x408D50 /* "wind" */);
    int32_t v181 = i32(b);
    f32(v94 + 0x40) = r180;
    Num r189 = call_f_at(i32(v181 + 0x24), 0x22AEB0, b, 0x408D58 /* "drag" */, v181);
    int32_t v190 = i32(self + 0x120);
    f32(v94 + 0x44) = r189;
    v69 = v190 + 1;
    i32(self + 0x120) = v69;
    return ret(v69);
}
DECOMP_PORT(0022AC30, 0)

static void decomp_0022AEF0(void) {
    const int32_t b = arg(1);
    return tail(f_00229D80, i32(0x3D211C), b);
}
DECOMP_PORT(0022AEF0, 0)

static void decomp_0022AF00(void) {
    const int32_t b = arg(1);
    return tail(f_0022A330, i32(0x3D2120), b);
}
DECOMP_PORT(0022AF00, 0)

static void decomp_0022AF10(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r17 = f32(b + 0x18) + f32(b + 0xC);
    Num r18 = f32(b);
    int32_t v19 = i32(i32(self + 8) + 4);
    Num r21 = f32(b + 4);
    Num r22 = f32(b + 8);
    f32(frame.sp) = r17;
    int32_t v26 = i32(v19);
    Num r27 = f32(b + 0x1C) + f32(b + 0x10);
    int32_t v28 = i32(b + 0x34);
    Num r29 = f32(b + 0x28);
    Num r31 = f32(b + 0x2C);
    Num r32 = f32(b + 0x24);
    f32(frame.sp + 4) = r27;
    Num r34 = f32(b + 0x20);
    Num r35 = f32(b + 0x14);
    Num r36 = f32(b + 0x30);
    f32(frame.sp) = r17 - r18;
    f32(frame.sp + 4) = r27 - r21;
    f32(frame.sp + 8) = r34 + r35 - r22;
    int32_t v43 = i32(b + 8);
    u64(frame.sp + 0x10) = u64(b);
    i32(frame.sp + 0x18) = v43;
    i32(frame.sp + 0x20) = v28;
    f32(frame.sp + 0x28) = r32;
    f32(frame.sp + 0x2C) = r31;
    int32_t v45 = i32(b + 0x14);
    u64(frame.sp + 0x30) = u64(b + 0xC);
    i32(frame.sp + 0x38) = v45;
    i32(frame.sp + 0x40) = v28;
    f32(frame.sp + 0x4C) = r31;
    f32(frame.sp + 0x48) = r29;
    int32_t v47 = i32(b + 0x20);
    u64(frame.sp + 0x50) = u64(b + 0x18);
    i32(frame.sp + 0x58) = v47;
    f32(frame.sp + 0x68) = r32;
    int32_t v48 = i32(b + 0x38);
    i32(frame.sp + 0x60) = v28;
    f32(frame.sp + 0x6C) = r36;
    u64(frame.sp + 0x70) = u64(frame.sp);
    i32(frame.sp + 0x78) = i32(frame.sp + 8);
    i32(frame.sp + 0x80) = v28;
    int32_t v51 = i32(0x3D211C);
    f32(frame.sp + 0x88) = r29;
    int32_t v52 = i32(v51 + 0x900);
    f32(frame.sp + 0x8C) = r36;
    f32(frame.sp + 0x94) = 0.6f;
    f32(frame.sp + 0x90) = 0.6f;
    if (v52 >= 0x20) {
        call(f_00331DF0, 0x22B078, 0x408D18 /* "mesh: exceeded uniform fabric limit" */, b, c, b + 0xC, 0x3D0000);
        v52 = i32(v51 + 0x900);
    }
    int32_t v67 = v52 * 0x48 + v51;
    call(f_00229650, 0x22B0A0, v67, frame.sp + 0x10, v26 + 8, v48, 0);
    i32(v67 + 0x34) = c;
    int32_t v75 = i32(v51 + 0x900);
    i32(v51 + 0x900) = v75 + 1;
    f32(v67 + 0x44) = 0.01f;
    i32(v67 + 0x38) = 1;
    f32(v67 + 0x3C) = 1.0f;
    f32(v67 + 0x40) = 0.75f;
    return ret_f(0.01f, v75 + 1);
}
DECOMP_PORT(0022AF10, kDiffFloatRet)

static void decomp_0022B100(void) {
    Frame frame(0x50);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    if (i32(0x3D2130) == 0) {
        int32_t v18 = call(f_0012E870, 0x22B140, 4, 0x408DF8 /* "uniformfabricMLO" */);
        i32(0x3D2130) = v18;
        i32(v18) = 0x408EF8;
        call(f_00359280, 0x22B15C, b, v18);
    }
    return tail(frame, f_0022AF10, c, c + 0x2C, d);
}
DECOMP_PORT(0022B100, 0)

static void decomp_0022B188(void) {
    Frame frame(0xF0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    if (i32(0x3D2134) == 0) {
        int32_t v18 = call(f_0012E870, 0x22B1C8, 4, 0x408E20 /* "nonuniformMLO" */);
        i32(0x3D2134) = v18;
        i32(v18) = 0x408EE0;
        call(f_00359280, 0x22B1E4, b, v18);
    }
    int32_t v30 = i32(0x3D2120);
    int32_t v35 = i32(i32(i32(c + 8) + 4));
    uint64_t v37 = u64(c + 0x64);
    uint64_t v38 = u64(c + 0x6C);
    uint64_t v39 = u64(c + 0x74);
    u64(frame.sp) = u64(c + 0x5C);
    u64(frame.sp + 8) = v37;
    u64(frame.sp + 0x10) = v38;
    u64(frame.sp + 0x18) = v39;
    uint64_t v42 = u64(c + 0x84);
    uint64_t v43 = u64(c + 0x8C);
    uint64_t v44 = u64(c + 0x94);
    u64(frame.sp + 0x20) = u64(c + 0x7C);
    u64(frame.sp + 0x28) = v42;
    u64(frame.sp + 0x30) = v43;
    u64(frame.sp + 0x38) = v44;
    uint64_t v46 = u64(c + 0xA4);
    uint64_t v47 = u64(c + 0xAC);
    uint64_t v48 = u64(c + 0xB4);
    u64(frame.sp + 0x40) = u64(c + 0x9C);
    u64(frame.sp + 0x48) = v46;
    u64(frame.sp + 0x50) = v47;
    u64(frame.sp + 0x58) = v48;
    uint64_t v49 = u64(c + 0xBC);
    uint64_t v50 = u64(c + 0xC4);
    uint64_t v51 = u64(c + 0xCC);
    uint64_t v52 = u64(c + 0xD4);
    u64(frame.sp + 0x60) = v49;
    u64(frame.sp + 0x68) = v50;
    u64(frame.sp + 0x70) = v51;
    u64(frame.sp + 0x78) = v52;
    f32(frame.sp + 0x84) = 0.6f;
    int32_t v53 = i32(v30 + 0x2A0);
    f32(frame.sp + 0x80) = 0.6f;
    if (v53 >= 8) {
        call(f_00331DF0, 0x22B328, 0x408D60 /* "mesh: exceeded non-uniform fabric limit" */, v49, v50);
        v53 = i32(v30 + 0x2A0);
    }
    f32(frame.sp + 0x90) = 1.25f;
    int32_t v72 = v53 * 0x54 + v30;
    f32(frame.sp + 0x98) = 1.25f;
    f32(frame.sp + 0x94) = 0.5f;
    call(f_00229650, 0x22B374, v72, frame.sp, v35 + 8, 5, 1);
    i32(v72 + 0x34) = d;
    i32(v72 + 0x38) = 1;
    f32(v72 + 0x3C) = 3.4335f;
    f32(v72 + 0x40) = 5.0f;
    f32(v72 + 0x44) = 0.02f;
    int32_t v88 = i32(frame.sp + 0x98);
    u64(v72 + 0x48) = u64(frame.sp + 0x90);
    i32(v72 + 0x50) = v88;
    int32_t v90 = i32(v30 + 0x2A0);
    i32(v30 + 0x2A0) = v90 + 1;
    return ret_f(5.0f, v90 + 1);
}
DECOMP_PORT(0022B188, kDiffFloatRet)

static void decomp_0022B3F0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v84;
    int32_t v21;
    uint64_t v23;
    uint64_t v24;
    uint64_t v25;
    int32_t v31;
    uint64_t v33;
    uint64_t v34;
    uint64_t v35;
    int32_t v38;
    uint64_t v39;
    uint64_t v40;
    uint64_t v41;
    uint64_t v42;
    int32_t v106;
    int32_t v114;
    v21 = i32(b + 0x70) * 0x20 + b;
    v23 = u64(v21 + 0x18);
    v24 = u64(v21 + 0x20);
    v25 = u64(v21 + 0x28);
    u64(self) = u64(v21 + 0x10);
    u64(self + 8) = v23;
    u64(self + 0x10) = v24;
    u64(self + 0x18) = v25;
    v31 = i32(b + 0x74) * 0x20 + b;
    v33 = u64(v31 + 0x18);
    v34 = u64(v31 + 0x20);
    v35 = u64(v31 + 0x28);
    u64(self + 0x20) = u64(v31 + 0x10);
    u64(self + 0x28) = v33;
    u64(self + 0x30) = v34;
    u64(self + 0x38) = v35;
    v38 = i32(b + 0x78) * 0x20 + b;
    v39 = u64(v38 + 0x10);
    v40 = u64(v38 + 0x18);
    v41 = u64(v38 + 0x20);
    v42 = u64(v38 + 0x28);
    u64(self + 0x40) = v39;
    u64(self + 0x48) = v40;
    u64(self + 0x50) = v41;
    u64(self + 0x58) = v42;
    f32(self + 0x60) = f32(self + 0x40) + f32(self + 0x20);
    f32(self + 0x64) = f32(self + 0x44) + f32(self + 0x24);
    f32(self + 0x68) = f32(self + 0x48) + f32(self + 0x28);
    f32(self + 0x60) = f32(self + 0x60) - f32(self);
    f32(self + 0x64) = f32(self + 0x64) - f32(self + 4);
    f32(self + 0x68) = f32(self + 0x68) - f32(self + 8);
    f32(self + 0x78) = f32(self + 0x38) + f32(self + 0x58) - f32(self + 0x18);
    f32(self + 0x7C) = f32(self + 0x3C) + f32(self + 0x5C) - f32(self + 0x1C);
    i32(self + 0x70) = i32(self + 0x30);
    if (call_at(i32(i32(c) + 0xC), 0x22B5C4, c, 0x408C78 /* "col_density" */, v35, v39, self + 0x60, self + 0x40, self + 0x20, v40) != 0) {
        v84 = call_at(i32(i32(c) + 0x14), 0x22B5DC, c, 0x408C78 /* "col_density" */);
        if (call(f_001337F0, 0x22B5EC, self + 0x80, 4, v84) != 0) goto L22B60C;
    }
    f32(self + 0x80) = 0.6f;
L22B60C:
    v106 = call_at(i32(i32(c) + 0xC), 0x22B62C, c, 0x408C88 /* "row_density" */);
    if (v106 != 0) {
        v114 = call_at(i32(i32(c) + 0x14), 0x22B644, c, 0x408C88 /* "row_density" */);
        v106 = call(f_001337F0, 0x22B654, self + 0x84, 4, v114);
        if (v106 != 0) return ret(v106);
    }
    f32(self + 0x84) = 0.6f;
    return ret(v106);
}
DECOMP_PORT(0022B3F0, kDiffNoResult)

static void decomp_0022B690(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v65;
    int32_t v67;
    int32_t v134;
    int32_t v72;
    int32_t v16;
    int32_t v82;
    int32_t v24;
    int32_t v27;
    int32_t v29;
    int32_t v158;
    int32_t v35;
    int32_t v100;
    int32_t v45;
    int32_t v112;
    int32_t v53;
    int32_t v180;
    int32_t v55;
    int32_t v124;
    int32_t v62;
    int32_t v127;
    v16 = i32(0x3D212C);
    if (v16 != 0) {
        v24 = call_at(i32(i32(v16) + 0x10), 0x22B6E4, v16, b, c, d);
        v27 = i32(0x3D212C);
        if (v24 != 0) goto L22B714;
    }
    v29 = i32(0x3D2128);
    if (v29 == 0) goto L22B738;
    v35 = call_at(i32(i32(v29) + 0x10), 0x22B70C, v29, b);
    v27 = i32(0x3D2128);
    if (v35 == 0) goto L22B738;
L22B714:
    if (call_at(i32(i32(v27) + 8), 0x22B724, v27, b) != 0) {
        v45 = i32(self + 8);
        goto L22B74C;
    }
L22B738:
    call(f_00331DF0, 0x22B748, 0x408B70 /* "mesh: could not find table %s" */, b);
    v45 = i32(self + 8);
L22B74C:
    v53 = i32(0x3D212C);
    v55 = i32(i32(v45 + 4));
    if (v53 != 0) {
        v62 = call_at(i32(i32(v53) + 0x10), 0x22B774, v53, b);
        v65 = i32(0x3D212C);
        if (v62 != 0) goto L22B7A4;
    }
    v67 = i32(0x3D2128);
    if (v67 == 0) {
        v82 = 0;
        goto L22B7C0;
    }
    v72 = call_at(i32(i32(v67) + 0x10), 0x22B79C, v67, b);
    v65 = i32(0x3D2128);
    if (v72 == 0) {
        v82 = 0;
        goto L22B7C0;
    }
L22B7A4:
    v82 = call_at(i32(i32(v65) + 8), 0x22B7B4, v65, b);
L22B7C0:
    call(f_0022B3F0, 0x22B7D0, frame.sp, b, v82);
    v100 = call_at(i32(i32(v82) + 0x30), 0x22B7EC, v82, 0x408BD0 /* "flag" */, 0) != 0;
    v112 = call_at(i32(i32(v82) + 0x30), 0x22B80C, v82, 0x408BD8 /* "career_win" */, 0) != 0 ? v100 | 2 : v100;
    v124 = call_at(i32(i32(v82) + 0x30), 0x22B830, v82, 0x408BE8 /* "rigid" */, 0) != 0 ? v112 | 4 : v112;
    v127 = v124 & 2;
    if ((v124 & 5) == 5) {
        call(f_00331DF0, 0x22B854, 0x408BF0 /* "mesh: flags can't be rigid" */);
        v127 = v124 & 2;
    }
    v134 = v124 & 1;
    if (v127 != 0) {
        v134 = call(f_002DE250, 0x22B868);
        if (v134 == 0) return ret(v134);
        v134 = v124 & 1;
        if (call(f_002E27F8, 0x22B878, 2) == 0) return ret(v134);
    }
    if (v134 != 0) {
        v134 = call(f_0022A6B0, 0x22B904, i32(0x3D2120), frame.sp, v55 + 8, v82, d);
        if (c != 0) {
            v134 = i32(0x3D2134);
            if (v134 == 0) {
                v180 = call(f_0012E870, 0x22B928, 4, 0x408E20 /* "nonuniformMLO" */);
                i32(0x3D2134) = v180;
                i32(v180) = 0x408EE0;
                v134 = call(f_00359280, 0x22B944, c, v180);
            }
        }
    } else {
        v134 = call(f_0022A030, 0x22B8A4, i32(0x3D211C), frame.sp, v55 + 8, v82, d);
        if (c != 0) {
            v134 = i32(0x3D2130);
            if (v134 == 0) {
                v158 = call(f_0012E870, 0x22B8C8, 4, 0x408DF8 /* "uniformfabricMLO" */);
                i32(0x3D2130) = v158;
                i32(v158) = 0x408EF8;
                v134 = call(f_00359280, 0x22B8E4, c, v158);
            }
        }
    }
    return ret(v134);
}
DECOMP_PORT(0022B690, 0)

static void decomp_0022B970(void) {
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    return tail(f_0022B690, c, c + 0x2C, b, d);
}
DECOMP_PORT(0022B970, 0)

static void decomp_0022B980(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x22B994, 0x4964F8));
}
DECOMP_PORT(0022B980, 0)

static void decomp_0022B9A0(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x22B9B8, 4, 0x408E40 /* "FabricTMH" */);
    i32(v6) = 0x408E50;
    return ret(v6);
}
DECOMP_PORT(0022B9A0, 0)

static void decomp_0022B9D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022B9D8, 0)

static void decomp_0022B9E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022B9E0, 0)

static void decomp_0022B9E8(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x22BA00, 4, 0x408E30 /* "OldFlagTMH" */);
    i32(v6) = 0x408E80;
    return ret(v6);
}
DECOMP_PORT(0022B9E8, 0)

static void decomp_0022BA20(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(0022BA20, 0)

static void decomp_0022BA30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022BA30, 0)

static void decomp_0022BA38(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x22BA50, 4, 0x408E10 /* "OldBannerTMH" */);
    i32(v6) = 0x408EB0;
    return ret(v6);
}
DECOMP_PORT(0022BA38, 0)

static void decomp_0022BA70(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022BA70, 0)

static void decomp_0022BA78(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022BA78, 0)

static void decomp_0022BA80(void) {
    Frame frame(0x40);
    int32_t v2 = 0x3D0000;
    int32_t v7 = i32(0x3D2120);
    int32_t v8 = i32(v7 + 0x2A0);
    int32_t v9 = 0;
    if (v8 > 0) {
        v2 = 0x54;
        for (;;) {
            int32_t v13 = v9 * v2;
            if (i32(v7 + v13 + 0x38) == 0) {
                ++v9;
            } else {
                call(f_00229B30, 0x22BACC, v7 + v13);
                v8 = i32(v7 + 0x2A0);
                ++v9;
            }
            v2 = 0x54;
            if (v9 >= v8) break;
        }
    }
    return ret(v2);
}
DECOMP_PORT(0022BA80, 0)

static void decomp_0022BAF8(void) {
    Frame frame(0x40);
    int32_t v2 = 0x3D0000;
    int32_t v7 = i32(0x3D211C);
    int32_t v8 = i32(v7 + 0x900);
    int32_t v9 = 0;
    if (v8 > 0) {
        v2 = 0x48;
        for (;;) {
            int32_t v13 = v9 * v2;
            if (i32(v7 + v13 + 0x38) == 0) {
                ++v9;
            } else {
                call(f_00229B30, 0x22BB44, v7 + v13);
                v8 = i32(v7 + 0x900);
                ++v9;
            }
            v2 = 0x48;
            if (v9 >= v8) break;
        }
    }
    return ret(v2);
}
DECOMP_PORT(0022BAF8, 0)

static void decomp_0022BB70(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x120);
    int32_t i = 0;
    if (v8 > 0) {
        int32_t v10 = self;
        for (;;) {
            ++i;
            call(f_00229B30, 0x22BBA4, v10);
            v8 = i < i32(self + 0x120);
            v10 += 0x48;
            if (v8 == 0) break;
        }
    }
    return ret(v8);
}
DECOMP_PORT(0022BB70, kDiffNoResult)

static void decomp_0022BBD0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x22BBEC, self, 0, 0x120);
    i32(self + 0x120) = 0;
    return ret(self);
}
DECOMP_PORT(0022BBD0, 0)

static void decomp_0022BC08(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v14 = i32(self + 0x2A0);
    if (v14 >= 8) {
        call(f_00331DF0, 0x22BC4C, 0x408D60 /* "mesh: exceeded non-uniform fabric limit" */, b, c, d);
        v14 = i32(self + 0x2A0);
    }
    f32(frame.sp + 8) = 1.25f;
    f32(frame.sp + 4) = 0.5f;
    int32_t v35 = v14 * 0x54 + self;
    f32(frame.sp) = 1.25f;
    call(f_00229650, 0x22BC90, v35, b, c, 5, 1);
    i32(v35 + 0x34) = d;
    i32(v35 + 0x38) = 1;
    f32(v35 + 0x3C) = 3.4335f;
    f32(v35 + 0x40) = 5.0f;
    f32(v35 + 0x44) = 0.02f;
    int32_t v50 = i32(frame.sp + 8);
    u64(v35 + 0x48) = u64(frame.sp);
    i32(v35 + 0x50) = v50;
    int32_t v52 = i32(self + 0x2A0);
    i32(self + 0x2A0) = v52 + 1;
    return ret_f(5.0f, v52 + 1);
}
DECOMP_PORT(0022BC08, kDiffFloatRet)

static void decomp_0022BD10(void) {
    Frame frame(0x40);
    int32_t v11 = result();
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x2A0);
    int32_t v9 = 0;
    if (v8 > 0) {
        v11 = 0x54;
        for (;;) {
            int32_t v14 = v9 * v11;
            if (i32(self + v14 + 0x38) == 0) {
                ++v9;
            } else {
                call(f_00229B30, 0x22BD5C, self + v14);
                v8 = i32(self + 0x2A0);
                ++v9;
            }
            v11 = 0x54;
            if (v9 >= v8) break;
        }
    }
    return ret(v11);
}
DECOMP_PORT(0022BD10, 0)

static void decomp_0022BD88(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x22BDA4, self, 0, 0x2A0);
    i32(self + 0x2A0) = 0;
    return ret(self);
}
DECOMP_PORT(0022BD88, 0)

static void decomp_0022BDC0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v17 = i32(self + 0x900);
    if (v17 >= 0x20) {
        call(f_00331DF0, 0x22BE0C, 0x408D18 /* "mesh: exceeded uniform fabric limit" */, b, c, d, e);
        v17 = i32(self + 0x900);
    }
    int32_t v34 = v17 * 0x48 + self;
    call(f_00229650, 0x22BE34, v34, b, c, d, 0);
    i32(v34 + 0x34) = e;
    int32_t v42 = i32(self + 0x900);
    i32(self + 0x900) = v42 + 1;
    f32(v34 + 0x44) = 0.01f;
    i32(v34 + 0x38) = 1;
    f32(v34 + 0x3C) = 1.0f;
    f32(v34 + 0x40) = 0.75f;
    return ret_f(0.01f, v42 + 1);
}
DECOMP_PORT(0022BDC0, kDiffFloatRet)

static void decomp_0022BE98(void) {
    Frame frame(0x40);
    int32_t v11 = result();
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x900);
    int32_t v9 = 0;
    if (v8 > 0) {
        v11 = 0x48;
        for (;;) {
            int32_t v14 = v9 * v11;
            if (i32(self + v14 + 0x38) == 0) {
                ++v9;
            } else {
                call(f_00229B30, 0x22BEE4, self + v14);
                v8 = i32(self + 0x900);
                ++v9;
            }
            v11 = 0x48;
            if (v9 >= v8) break;
        }
    }
    return ret(v11);
}
DECOMP_PORT(0022BE98, 0)

static void decomp_0022BF10(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x22BF2C, self, 0, 0x900);
    i32(self + 0x900) = 0;
    return ret(self);
}
DECOMP_PORT(0022BF10, 0)

static void decomp_0022BF48(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v18;
    int32_t v19;
    int32_t v8;
    int32_t v24;
    int32_t v13;
    v8 = i32(0x3D212C);
    if (v8 != 0) {
        v13 = call_at(i32(i32(v8) + 0x10), 0x22BF7C, v8, self);
        v16 = i32(0x3D212C);
        if (v13 != 0) goto L22BFAC;
    }
    v18 = i32(0x3D2128);
    v19 = 0;
    if (v18 == 0) return ret(v19);
    v24 = call_at(i32(i32(v18) + 0x10), 0x22BFA4, v18, self);
    v16 = i32(0x3D2128);
    if (v24 == 0) {
        v19 = 0;
        return ret(v19);
    }
L22BFAC:
    v19 = call_at(i32(i32(v16) + 8), 0x22BFBC, v16, self);
    return ret(v19);
}
DECOMP_PORT(0022BF48, 0)

static void decomp_0022BFE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022BFE0, 0)

static void decomp_0022BFE8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(0022BFE8, 0)

static void decomp_0022BFF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022BFF0, 0)

static void decomp_0022BFF8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(0022BFF8, 0)

static void decomp_0022C000(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022C000, 0)

static void decomp_0022C008(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00223D00, self, b);
}
DECOMP_PORT(0022C008, 0)

static void decomp_0022C010(void) {
    return ret(3);
}
DECOMP_PORT(0022C010, 0)

static void decomp_0022C018(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00224E20, self, b);
}
DECOMP_PORT(0022C018, 0)

static void decomp_0022C020(void) {
    return ret(3);
}
DECOMP_PORT(0022C020, 0)

static void decomp_0022C028(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00224E20, self, b);
}
DECOMP_PORT(0022C028, 0)

static void decomp_0022C030(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v3 = i32(self);
    return ret(call_at(i32(v3 + 0x28), 0x22C050, self, c, b, kKeep, v3));
}
DECOMP_PORT(0022C030, 0)

static void decomp_0022C060(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022C060, 0)

static void decomp_0022C068(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022C068, 0)

static void decomp_0022C070(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022C070, 0)

static void decomp_0022C078(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022C078, 0)

static void decomp_0022C080(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4084B0;
    if ((b & 1) == 0) return ret(0x4084B0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0022C080, 0)

static void decomp_0022C0A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4084E0;
    if ((b & 1) == 0) return ret(0x4084E0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(0022C0A8, 0)

static void decomp_0022C0D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022C0D0, 0)

static void decomp_0022C0D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022C0D8, 0)

static void decomp_0022C0E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022C0E0, 0)

static void decomp_0022C0E8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0022C0E8, 0)

static void decomp_0022C0F0(void) {
    return ret(-1);
}
DECOMP_PORT(0022C0F0, 0)
