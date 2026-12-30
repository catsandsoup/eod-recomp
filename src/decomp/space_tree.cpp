// A set of triangles cut by planes: finding what a line or a ball touches.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_002158F8(void), f_00215CC0(void), f_002160A0(void), f_002161C8(void), f_00216B70(void), f_00216BC8(void);
void f_00216C80(void), f_00331DF0(void), f_00331E48(void), f_0034CD10(void), f_0034CF78(void);
}

using namespace decomp_lang;

static void decomp_00215658(void) {
    Frame frame(0x10);
    call(f_00119290, 0x21566C, 0x495DE0);
    i32(0x495DDC) = (int32_t)0xFFFF0000u;
    f32(0x495DD8) = 0.78539824f;
    return ret_f(0.78539824f, (int32_t)0xFFFF0000u);
}
DECOMP_PORT(00215658, kDiffFloatRet)

static void decomp_00215698(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    int32_t v4 = v1 + b;
    if (v1 != 0) i32(self) = v4;
    return ret(v4);
}
DECOMP_PORT(00215698, kDiffNoResult)

static void decomp_002156B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    int32_t v4 = v1 + b;
    if (v1 != 0) i32(self) = v4;
    return ret(v4);
}
DECOMP_PORT(002156B0, kDiffNoResult)

static void decomp_002156C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    int32_t v4 = v1 + b;
    if (v1 != 0) i32(self) = v4;
    return ret(v4);
}
DECOMP_PORT(002156C8, kDiffNoResult)

static void decomp_002156E0(void) {
    Frame frame(0x20);
    int32_t v0 = 0x3C0000;
    if (i32(0x3C39D4) == 0) {
        int32_t v8 = i32(0x3D1B5C);
        call_at(i32(i32(v8) + 0x18), 0x215714, v8);
        int32_t v15 = i32(0x3D1B74);
        v0 = call_at(i32(i32(v15) + 0x18), 0x215728, v15);
    }
    return ret(v0);
}
DECOMP_PORT(002156E0, kDiffNoResult)

static void decomp_00215738(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00215738, 0)

static void decomp_00215740(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + 0x3D1BC8));
}
DECOMP_PORT(00215740, 0)

static void decomp_00215758(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self * 4 + 0x3D1BC8) = b;
    return ret(0x3D1BC8);
}
DECOMP_PORT(00215758, 0)

static void decomp_00215770(void) {
    const Num x0 = arg_f(0);
    f32(0x3D1B2C) = x0 * x0;
    return ret(0x3D0000);
}
DECOMP_PORT(00215770, 0)

static void decomp_00215780(void) {
    const Num x0 = arg_f(0);
    f32(0x3D1B28) = x0 * x0;
    return ret(0x3D0000);
}
DECOMP_PORT(00215780, kDiffNoResult)

static void decomp_00215790(void) {
    Frame frame(0x30);
    int32_t v0 = 0x3C0000;
    if (i32(0x3C39D4) == 0) {
        int32_t v8 = 0;
        int32_t v9 = 0x3D1B38;
        int32_t v10 = i32(0x3D1B38);
        for (;;) {
            v8 += 2;
            call_at(i32(i32(v10) + 0x1C), 0x2157D0, v10);
            int32_t v17 = i32(v9 + 4);
            v9 += 8;
            v0 = call_at(i32(i32(v17) + 0x1C), 0x2157E4, v17);
            if ((uint32_t)v8 >= (uint32_t)0x22) break;
            v10 = i32(v9);
        }
    }
    return ret(v0);
}
DECOMP_PORT(00215790, kDiffNoResult)

static void decomp_00215808(void) {
    Frame frame(0x20);
    int32_t v11 = result();
    const int32_t self = arg(0);
    int32_t v6 = i32(self);
    if (v6 == 0) {
        i32(self) = 0;
    } else {
        v11 = call_at(i32(i32(v6) + 8), 0x215834, v6, 3);
        i32(self) = 0;
    }
    return ret(v11);
}
DECOMP_PORT(00215808, kDiffNoResult)

static void decomp_00215848(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = call_at(b, 0x21585C, self);
    i32(self) = v8;
    return ret(v8);
}
DECOMP_PORT(00215848, kDiffNoResult)

static void decomp_00215870(void) {
    Frame frame(0x20);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (i32(b + 4) != -1) {
        call(f_0034CF78, 0x215898, c);
        call(f_0034CD10, 0x2158A0, i32(b + 4));
    }
    int32_t v18 = 1;
    if (i32(b) == 1) {
        int32_t v25 = i32(i32(b + 0x10) * 4 + 0x3D1B38);
        v18 = call_at(i32(i32(v25) + 0x14), 0x2158D8, v25, b);
    }
    return ret(v18);
}
DECOMP_PORT(00215870, 0)

static void decomp_002158E8(void) {
    return ret(0);
}
DECOMP_PORT(002158E8, 0)

static void decomp_002158F0(void) {
    return tail(f_00216B70);
}
DECOMP_PORT(002158F0, kDiffNoResult)

static void decomp_002158F8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v134;
    int32_t v136;
    int32_t v11;
    int32_t v140;
    int32_t v142;
    int32_t v17;
    int32_t v18;
    Num r20;
    Num r21;
    Num r24;
    Num r27;
    int32_t v156;
    int32_t v158;
    Num r34;
    Num r37;
    Num r46;
    int32_t v60;
    int32_t v74;
    int32_t v75;
    int32_t v77;
    int32_t v78;
    int32_t v85;
    int32_t v87;
    int32_t v89;
    int32_t v109;
    int32_t v111;
    v11 = c;
    for (;;) {
        v17 = 0;
        if (v11 == 0) break;
        v18 = i32(v11);
        r20 = f32(v18 + 4);
        r21 = f32(v18 + 8);
        r24 = f32(v18 + 0xC);
        r27 = f32(v18 + 0x10);
        r34 = r20 * f32(self) + r21 * f32(self + 4) + r24 * f32(self + 8) + r27;
        if (abs(r34) < 0.001f) {
            r37 = f32(b);
        } else {
            r37 = f32(b);
            if (v17 == 0) goto L215998;
        }
        r34 = 0.0f;
L215998:
        r46 = r20 * r37 + r21 * f32(b + 4) + r24 * f32(b + 8) + r27;
        if (abs(r46) < 0.001f) r46 = 0.0f;
        if (r34 < 0.0f && r46 < 0.0f) {
            v11 = i32(v11 + 8);
        } else {
            if (!(0.0f < r34) || !(0.0f < r46)) {
                v60 = r34 == 0.0f;
                if (!v60) {
                    if (!(r46 == 0.0f)) {
                        i32(0x3D1C34) = i32(0x3D1C34) + 1;
                        v74 = 1;
                        if (call(f_002161C8, 0x215B90, self, b, v18, frame.sp, 0) == 0) {
                            call(f_00331E48, 0x215C90, 0x406D18);
                            goto L215C90;
                        }
                        v75 = i32(v11 + 4);
                        v77 = i32(v11 + 8);
                        v78 = v75;
                        if (r34 < 0.0f) {
                            v75 = v77;
                            v74 = 0;
                            v77 = v78;
                        }
                        v17 = 1;
                        if (call(f_002158F8, 0x215BC4, self, frame.sp, v75) != 0) break;
                        v85 = b;
                        if (v74 != 0) {
                            v87 = v77;
                            if (i32(v18) != 0) goto L215C6C;
                            v89 = i32(0x3D1C28);
                            if (v89 >= 0x40) {
                                call(f_00331E48, 0x215C1C, 0x406D00 /* "possible overflow" */, 0x3D0000, v87);
                            } else {
                                i32(0x3D1C28) = v89 + 1;
                                i32(v89 * 4 + 0x496110) = v18;
                            }
                            if (call(f_002160A0, 0x215C28, frame.sp, v18) != 0) {
                                v109 = i32(0x49621C);
                                i32(0x496218) = v18;
                                v17 = 1;
                                v111 = i32(frame.sp + 8);
                                u64(v109) = u64(frame.sp);
                                i32(v109 + 8) = v111;
                                break;
                            }
                            i32(v18) = 1;
                            v85 = b;
                        }
                        v87 = v77;
L215C6C:
                        v17 = 1;
                        if (call(f_002158F8, 0x215C74, frame.sp, v85, v87) == 0) goto L215C90;
                        break;
                    }
                    v60 = r34 == 0.0f;
                }
                i32(0x3D1C3C) = i32(0x3D1C3C) + 1;
                if (v60 != 0) {
                    if (call(f_002160A0, 0x215A88, self, v18) != 0) {
                        v134 = i32(0x49621C);
                        i32(0x496218) = v18;
                        v17 = 1;
                        v136 = i32(self + 8);
                        u64(v134) = u64(self);
                        i32(v134 + 8) = v136;
                        break;
                    }
                    if (r46 < 0.0f) {
                        v11 = i32(v11 + 8);
                        continue;
                    }
                    v17 = 0;
                    if (!(0.0f < r46)) break;
                    v11 = i32(v11 + 4);
                    continue;
                }
                if (!(r34 < 0.0f)) {
                    v142 = b;
                    if (!(0.0f < r34)) goto L215B30;
                    v140 = i32(v11 + 4);
                } else {
                    v140 = i32(v11 + 8);
                }
                v17 = 1;
                if (call(f_002158F8, 0x215B24, self, b, v140) != 0) break;
                v142 = b;
L215B30:
                if (call(f_002160A0, 0x215B38, v142, v18) != 0) {
                    v156 = i32(0x49621C);
                    i32(0x496218) = v18;
                    v17 = 1;
                    v158 = i32(b + 8);
                    u64(v156) = u64(b);
                    i32(v156 + 8) = v158;
                    break;
                }
L215C90:
                v17 = 0;
                break;
            }
            v11 = i32(v11 + 4);
        }
        i32(0x3D1C38) = i32(0x3D1C38) + 1;
    }
    return ret(v17);
}
DECOMP_PORT(002158F8, 0)

static void decomp_00215CC0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v74;
    int32_t v11;
    int32_t v76;
    int32_t v77;
    int32_t v16;
    int32_t v17;
    Num r19;
    Num r20;
    Num r23;
    Num r26;
    int32_t v91;
    int32_t v93;
    Num r33;
    Num r36;
    int32_t v167;
    Num r45;
    int32_t v111;
    int32_t v175;
    int32_t v113;
    int32_t v177;
    int32_t v122;
    int32_t v59;
    v11 = c;
    for (;;) {
        v16 = 0;
        if (v11 == 0) break;
        v17 = i32(v11);
        r19 = f32(v17 + 4);
        r20 = f32(v17 + 8);
        r23 = f32(v17 + 0xC);
        r26 = f32(v17 + 0x10);
        r33 = r19 * f32(self) + r20 * f32(self + 4) + r23 * f32(self + 8) + r26;
        if (abs(r33) < 0.001f) {
            r36 = f32(b);
        } else {
            r36 = f32(b);
            if (v16 == 0) goto L215D5C;
        }
        r33 = 0.0f;
L215D5C:
        r45 = r19 * r36 + r20 * f32(b + 4) + r23 * f32(b + 8) + r26;
        if (abs(r45) < 0.001f) r45 = 0.0f;
        if (r33 < 0.0f && r45 < 0.0f) {
            v11 = i32(v11 + 8);
        } else {
            if (!(0.0f < r33) || !(0.0f < r45)) {
                v59 = r33 == 0.0f;
                if (!v59) {
                    if (!(r45 == 0.0f)) {
                        i32(0x3D1C34) = i32(0x3D1C34) + 1;
                        v16 = 0;
                        if (call(f_002161C8, 0x215FE0, self, b, v17, frame.sp, 0) == 0) break;
                        v74 = i32(v11 + 4);
                        v76 = i32(v11 + 8);
                        v77 = v74;
                        if (r33 <= 0.0f) {
                            v74 = v76;
                            v76 = v77;
                        }
                        v16 = 1;
                        if (call(f_00215CC0, 0x216010, self, frame.sp, v74) != 0) break;
                        if (call(f_002160A0, 0x216024, frame.sp, v17) == 0) {
                            v16 = 1;
                            if (call(f_00215CC0, 0x216068, frame.sp, b, v76) != 0) break;
                            goto L216074;
                        }
                        v91 = i32(0x49621C);
                        i32(0x496218) = v17;
                        v16 = 1;
                        v93 = i32(frame.sp + 8);
                        u64(v91) = u64(frame.sp);
                        i32(v91 + 8) = v93;
                        break;
                    }
                    v59 = r33 == 0.0f;
                }
                i32(0x3D1C3C) = i32(0x3D1C3C) + 1;
                if (v59 != 0) {
                    if (call(f_002160A0, 0x215E4C, self, v17) != 0) {
                        v111 = i32(0x49621C);
                        i32(0x496218) = v17;
                        v16 = 1;
                        v113 = i32(self + 8);
                        u64(v111) = u64(self);
                        i32(v111 + 8) = v113;
                        break;
                    }
                    if (!(r45 < 0.0f)) {
                        v16 = 0;
                        if (!(0.0f < r45)) break;
                        if (call(f_00215CC0, 0x215ED0, self, b, i32(v11 + 4)) != 0) goto L215EF4;
                        v122 = i32(v11 + 8);
                    } else {
                        if (call(f_00215CC0, 0x215EA0, self, b, i32(v11 + 8)) != 0) goto L215EF4;
                        v122 = i32(v11 + 4);
                    }
                    v16 = 0;
                    if (call(f_00215CC0, 0x215EE8, self, b, v122) == 0) break;
L215EF4:
                    v16 = 1;
                    break;
                }
                if (!(r33 < 0.0f)) {
                    if (!(0.0f < r33)) {
                        v167 = b;
                        goto L215F80;
                    }
                    v16 = 1;
                    if (call(f_00215CC0, 0x215F5C, self, b, i32(v11 + 4)) != 0) break;
                    v16 = 1;
                    if (call(f_00215CC0, 0x215F74, self, b, i32(v11 + 8)) != 0) break;
                } else {
                    v16 = 1;
                    if (call(f_00215CC0, 0x215F18, self, b, i32(v11 + 8)) != 0) break;
                    v16 = 1;
                    if (call(f_00215CC0, 0x215F30, self, b, i32(v11 + 4)) != 0) break;
                }
                v167 = b;
L215F80:
                if (call(f_002160A0, 0x215F88, v167, v17) != 0) {
                    v175 = i32(0x49621C);
                    i32(0x496218) = v17;
                    v16 = 1;
                    v177 = i32(b + 8);
                    u64(v175) = u64(b);
                    i32(v175 + 8) = v177;
                    break;
                }
L216074:
                v16 = 0;
                break;
            }
            v11 = i32(v11 + 4);
        }
        i32(0x3D1C38) = i32(0x3D1C38) + 1;
    }
    return ret(v16);
}
DECOMP_PORT(00215CC0, 0)

static void decomp_002160A0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r1 = f32(self);
    Num r7 = f32(self + 8);
    Num r9 = f32(b + 0x14) - r1;
    Num r10 = f32(self + 4);
    Num r11 = f32(b + 0x38);
    f32(frame.sp) = r9;
    Num r16 = f32(b + 0x18) - r10;
    f32(frame.sp + 4) = r16;
    Num r18 = f32(b + 0x1C) - r7;
    f32(frame.sp + 8) = r18;
    int32_t v25 = 0;
    if (!(r9 * r11 + r16 * f32(b + 0x3C) + r18 * f32(b + 0x40) < -0.1f)) {
        Num r28 = f32(b + 0x44);
        Num r30 = f32(b + 0x20) - r1;
        f32(frame.sp) = r30;
        Num r32 = f32(b + 0x24) - r10;
        f32(frame.sp + 4) = r32;
        Num r34 = f32(b + 0x28) - r7;
        f32(frame.sp + 8) = r34;
        v25 = 0;
        if (!(r30 * r28 + r32 * f32(b + 0x48) + r34 * f32(b + 0x4C) < -0.1f)) {
            Num r43 = f32(b + 0x50);
            Num r45 = f32(b + 0x2C) - r1;
            v25 = 1;
            f32(frame.sp) = r45;
            Num r47 = f32(b + 0x30) - r10;
            f32(frame.sp + 4) = r47;
            Num r49 = f32(b + 0x34) - r7;
            f32(frame.sp + 8) = r49;
            if (r45 * r43 + r47 * f32(b + 0x54) + r49 * f32(b + 0x58) < -0.1f) v25 = 0;
        }
    }
    return ret(v25);
}
DECOMP_PORT(002160A0, 0)

static void decomp_002161C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    Num r1 = f32(c + 4);
    Num r3 = f32(self);
    Num r4 = f32(c + 8);
    Num r5 = f32(self + 4);
    Num r7 = f32(c + 0xC);
    Num r9 = f32(self + 8);
    Num r10 = f32(c + 0x10);
    Num r17 = r1 * r3 + r4 * r5 + r7 * r9 + r10;
    if (!(abs(r17) < 0.001f)) {
        Num r26 = f32(b);
        Num r27 = f32(b + 4);
        Num r29 = f32(b + 8);
        if (!(abs(r1 * r26 + r4 * r27 + r7 * r29 + r10) < 0.001f)) {
            Num r41 = r27 - r5;
            Num r42 = r26 - r3;
            Num r43 = r29 - r9;
            Num r48 = r1 * r42 + r4 * r41 + r7 * r43;
            if (abs(r48) < 0.001f) return ret(0);
            Num r56 = -r17 / r48;
            if (!(0.0f <= r56) || !(r56 <= 1.0f)) return ret(0);
            if (d != 0) {
                f32(d) = r56 * r42 + r3;
                f32(d + 4) = r56 * r41 + f32(self + 4);
                f32(d + 8) = r56 * r43 + f32(self + 8);
            }
            if (e != 0) f32(e) = r56;
        } else if (d != 0) {
            int32_t v40 = i32(b + 8);
            u64(d) = u64(b);
            i32(d + 8) = v40;
        }
    } else if (d != 0) {
        int32_t v24 = i32(self + 8);
        u64(d) = u64(self);
        i32(d + 8) = v24;
    }
    return ret(1);
}
DECOMP_PORT(002161C8, 0)

static void decomp_00216380(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v62;
    Num r7 = x0 * x0;
    i32(0x3D1C40) = i32(0x3D1C40) + 1;
    f32(0x496210) = r7;
    i32(0x3D1C50) = 0;
    i32(0x3D1C5C) = 0;
    i32(0x3D1C60) = 0;
    call(f_00216C80, 0x2163EC, self, i32(0x3D1C24), x0);
    int32_t v29 = i32(0x3D1C50);
    if (v29 > 0) {
        i32(0x3D1C54) = i32(0x3D1C54) + 1;
        i32(0x3D1C58) = i32(0x3D1C58) + v29;
    }
    if (i32(0x3D1C4C) < v29) i32(0x3D1C4C) = v29;
    int32_t v41 = i32(0x3D1C5C);
    if (i32(0x3D1C48) < v41) i32(0x3D1C48) = v41;
    Num r46 = f32(0x496210);
    i32(0x3D1C44) = i32(0x3D1C44) + v41;
    i32(0x3D1C64) = i32(0x3D1C64) + i32(0x3D1C60);
    if (!(r46 < r7)) {
        v62 = 0;
    } else {
        int32_t v57 = i32(0x495E00);
        u64(b) = u64(0x495DF8);
        i32(b + 8) = v57;
        int32_t v60 = i32(0x495DF0);
        u64(c) = u64(0x495DE8);
        i32(c + 8) = v60;
        v62 = i32(0x496214);
    }
    return ret_f(r46, v62);
}
DECOMP_PORT(00216380, kDiffFloatRet)

static void decomp_002164F0(void) {
    Frame frame(0x20);
    int32_t v26;
    int32_t v38;
    int32_t v49;
    call(f_00331E48, 0x216510, 0x406D20 /* "max_considered: %d" */, i32(0x3D1C48));
    call(f_00331E48, 0x216524, 0x406D38 /* "max_cnt: %d" */, i32(0x3D1C4C));
    int32_t v20 = i32(0x3D1C54);
    if (v20 == 0) {
        v26 = 0;
    } else {
        v26 = quotient(i32(0x3D1C58), v20);
    }
    call(f_00331E48, 0x21655C, 0x406D48 /* "avg tests: %d" */, v26);
    int32_t v32 = i32(0x3D1C40);
    if (v32 == 0) {
        v38 = 0;
    } else {
        v38 = quotient(i32(0x3D1C44), v32);
    }
    call(f_00331E48, 0x216590, 0x406D58 /* "avg considered: %d" */, v38);
    int32_t v43 = i32(0x3D1C40);
    if (v43 == 0) {
        v49 = 0;
    } else {
        v49 = quotient(i32(0x3D1C64), v43);
    }
    return tail(frame, f_00331E48, 0x406D70 /* "avg straddle: %d" */, v49);
}
DECOMP_PORT(002164F0, 0)

static void decomp_002165D0(void) {
    Frame frame(0x50);
    int32_t v92 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r9;
    Num r10;
    int32_t v11;
    Num r12;
    Num r13;
    Num r14;
    Num r15;
    Num r16;
    Num r18;
    Num r20;
    Num r25;
    Num r30;
    Num r32;
    Num r34;
    Num r36;
    Num r38;
    Num r43;
    Num r47;
    Num r49;
    Num r51;
    Num r53;
    Num r55;
    Num r60;
    Num r64;
    Num r65;
    Num r66;
    Num r68;
    Num r70;
    Num r72;
    Num r76;
    int32_t v84;
    Num r96;
    int32_t v99;
    int32_t v100;
    int32_t v101;
    Num r103;
    Num r104;
    Num r107;
    int32_t v108;
    Num r109;
    int32_t v110;
    Num r111;
    Num r114;
    int32_t v115;
    Num r117;
    Num r119;
    Num r125;
    Num r127;
    Num r128;
    Num r131;
    Num r132;
    Num r133;
    Num r136;
    Num r140;
    Num r147;
    Num r148;
    Num r149;
    Num r152;
    Num r154;
    Num r161;
    Num r164;
    Num r165;
    Num r166;
    Num r167;
    Num r170;
    Num r172;
    Num r179;
    Num r182;
    Num r184;
    Num r185;
    Num r189;
    r9 = -x0;
    r10 = f32(b + 0x14);
    v11 = 0;
    r12 = f32(self);
    r13 = f32(self + 4);
    r14 = r10 - r12;
    r15 = f32(self + 8);
    r16 = f32(b + 0x38);
    f32(frame.sp) = r14;
    r18 = f32(b + 0x18) - r13;
    f32(frame.sp + 4) = r18;
    r20 = f32(b + 0x1C) - r15;
    f32(frame.sp + 8) = r20;
    r25 = r14 * r16 + r18 * f32(b + 0x3C) + r20 * f32(b + 0x40);
    if (!(r25 < r9)) {
        if (r25 <= 0.0f) v11 = 1;
        r30 = f32(b + 0x20);
        r32 = f32(b + 0x44);
        r34 = r30 - r12;
        f32(frame.sp) = r34;
        r36 = f32(b + 0x24) - r13;
        f32(frame.sp + 4) = r36;
        r38 = f32(b + 0x28) - r15;
        f32(frame.sp + 8) = r38;
        r43 = r34 * r32 + r36 * f32(b + 0x48) + r38 * f32(b + 0x4C);
        if (!(r43 < r9)) {
            if (r43 <= 0.0f) v11 |= 2;
            r47 = f32(b + 0x2C);
            r49 = f32(b + 0x50);
            r51 = r47 - r12;
            f32(frame.sp) = r51;
            r53 = f32(b + 0x30) - r13;
            f32(frame.sp + 4) = r53;
            r55 = f32(b + 0x34) - r15;
            f32(frame.sp + 8) = r55;
            r60 = r51 * r49 + r53 * f32(b + 0x54) + r55 * f32(b + 0x58);
            if (!(r60 < r9)) {
                if (r60 <= 0.0f) v11 |= 4;
                r64 = r12 - r10;
                r65 = f32(b + 4);
                r66 = f32(b + 8);
                r68 = f32(b + 0xC);
                f32(frame.sp + 0x10) = r12;
                f32(frame.sp + 0x14) = r13;
                f32(frame.sp + 0x18) = r15;
                f32(frame.sp + 0x20) = r65;
                f32(frame.sp + 0x24) = r66;
                f32(frame.sp + 0x28) = r68;
                f32(frame.sp + 0x30) = r64;
                r70 = r13 - f32(b + 0x18);
                f32(frame.sp + 0x34) = r70;
                r72 = r15 - f32(b + 0x1C);
                r76 = -(r65 * r64 + r66 * r70 + r68 * r72);
                f32(frame.sp + 0x38) = r72;
                f32(frame.sp + 0x18) = r15 + r68 * r76;
                f32(frame.sp + 0x10) = r12 + r65 * r76;
                f32(frame.sp + 0x14) = r13 + r66 * r76;
                if ((uint32_t)v11 >= (uint32_t)7) {
                    v92 = call(f_00331DF0, 0x216A74, 0x406D88 /* "impossible! no sphere intersection" */, b, self, r9, r49, r10, r32, r16);
                } else {
                    v84 = v11;
                    if (v84 == 1) {
                        r165 = f32(frame.sp + 0x10);
                        v108 = self;
                        r166 = f32(frame.sp + 0x14);
                        v110 = frame.sp + 0x10;
                        r167 = r165 - r10;
                        r114 = f32(frame.sp + 0x18);
                        v115 = frame.sp + 0x30;
                        f32(frame.sp + 0x30) = r167;
                        r170 = r166 - f32(b + 0x18);
                        f32(frame.sp + 0x34) = r170;
                        r172 = r114 - f32(b + 0x1C);
                        f32(frame.sp + 0x38) = r172;
                        r125 = -(r16 * r167 + f32(b + 0x3C) * r170 + f32(b + 0x40) * r172);
                        r179 = r165 + r16 * r125;
                        f32(frame.sp + 0x10) = r179;
                        r128 = r12 - r179;
                        r182 = r166 + f32(b + 0x3C) * r125;
                        f32(frame.sp + 0x14) = r182;
                        r132 = r13 - r182;
                        r133 = f32(b + 0x40);
                    } else {
                        if (v84 != 2) {
                            if (v84 == 3) {
                                r96 = r12 - r30;
                                v99 = self;
                                v100 = frame.sp + 0x30;
                                v101 = b + 0x20;
                                f32(frame.sp + 0x30) = r96;
                                r103 = r13 - f32(b + 0x24);
                                f32(frame.sp + 0x34) = r103;
                                r104 = f32(b + 0x28);
                            } else {
                                if (v84 == 4) {
                                    r107 = f32(frame.sp + 0x10);
                                    v108 = self;
                                    r109 = f32(frame.sp + 0x14);
                                    v110 = frame.sp + 0x10;
                                    r111 = r107 - r47;
                                    r114 = f32(frame.sp + 0x18);
                                    v115 = frame.sp + 0x30;
                                    f32(frame.sp + 0x30) = r111;
                                    r117 = r109 - f32(b + 0x30);
                                    f32(frame.sp + 0x34) = r117;
                                    r119 = r114 - f32(b + 0x34);
                                    f32(frame.sp + 0x38) = r119;
                                    r125 = -(r49 * r111 + f32(b + 0x54) * r117 + f32(b + 0x58) * r119);
                                    r127 = r107 + r49 * r125;
                                    f32(frame.sp + 0x10) = r127;
                                    r128 = r12 - r127;
                                    r131 = r109 + f32(b + 0x54) * r125;
                                    f32(frame.sp + 0x14) = r131;
                                    r132 = r13 - r131;
                                    r133 = f32(b + 0x58);
                                    goto L216A24;
                                }
                                if (v84 == 5) {
                                    r96 = r12 - r10;
                                    v99 = self;
                                    v100 = frame.sp + 0x30;
                                    v101 = b + 0x14;
                                    f32(frame.sp + 0x30) = r96;
                                    r103 = r13 - f32(b + 0x18);
                                    f32(frame.sp + 0x34) = r103;
                                    r104 = f32(b + 0x1C);
                                } else {
                                    if (v84 != 6) {
                                        v92 = call(f_00216BC8, 0x2167D0, self, b, frame.sp + 0x10, frame.sp + 0x20);
                                        return ret(v92);
                                    }
                                    r96 = r12 - r47;
                                    v99 = self;
                                    v100 = frame.sp + 0x30;
                                    v101 = b + 0x2C;
                                    f32(frame.sp + 0x30) = r96;
                                    r103 = r13 - f32(b + 0x30);
                                    f32(frame.sp + 0x34) = r103;
                                    r104 = f32(b + 0x34);
                                }
                            }
                            r136 = r15 - r104;
                            r140 = rsqrt(1.0f, r96 * r96 + r103 * r103 + r136 * r136);
                            f32(frame.sp + 0x38) = r136 * r140;
                            f32(frame.sp + 0x30) = r96 * r140;
                            f32(frame.sp + 0x34) = r103 * r140;
                            v92 = call(f_00216BC8, 0x21699C, v99, b, v101, v100);
                            return ret(v92);
                        }
                        r147 = f32(frame.sp + 0x10);
                        v108 = self;
                        r148 = f32(frame.sp + 0x14);
                        v110 = frame.sp + 0x10;
                        r149 = r147 - r30;
                        r114 = f32(frame.sp + 0x18);
                        v115 = frame.sp + 0x30;
                        f32(frame.sp + 0x30) = r149;
                        r152 = r148 - f32(b + 0x24);
                        f32(frame.sp + 0x34) = r152;
                        r154 = r114 - f32(b + 0x28);
                        f32(frame.sp + 0x38) = r154;
                        r125 = -(r32 * r149 + f32(b + 0x48) * r152 + f32(b + 0x4C) * r154);
                        r161 = r147 + r32 * r125;
                        f32(frame.sp + 0x10) = r161;
                        r128 = r12 - r161;
                        r164 = r148 + f32(b + 0x48) * r125;
                        f32(frame.sp + 0x14) = r164;
                        r132 = r13 - r164;
                        r133 = f32(b + 0x4C);
                    }
L216A24:
                    r184 = r114 + r133 * r125;
                    r185 = r15 - r184;
                    f32(frame.sp + 0x18) = r184;
                    r189 = rsqrt(1.0f, r128 * r128 + r132 * r132 + r185 * r185);
                    f32(frame.sp + 0x38) = r185 * r189;
                    f32(frame.sp + 0x30) = r128 * r189;
                    f32(frame.sp + 0x34) = r132 * r189;
                    v92 = call(f_00216BC8, 0x216A60, v108, b, v110, v115);
                }
            }
        }
    }
    return ret(v92);
}
DECOMP_PORT(002165D0, kDiffNoResult)
