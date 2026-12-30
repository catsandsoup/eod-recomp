// The world of a track: which of its models are in sight, how detailed, in which order (mlist).
// Each view walks the list of a track's models and queues what is in sight, by priority.
// State: 0x4D2D80, 0x429660, 0x429668, 0x429658, 0x4D2EF0, 0x4D2E80, 0x4D6F10.
// Called by: track_motion, drones.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0039BE58(void);
void f_00331DF0(void), f_00351320(void), f_00354F90(void), f_00354FC8(void), f_00355290(void), f_003590F0(void), f_00359108(void);
void f_00359120(void), f_00359138(void), f_00359150(void), f_00359168(void), f_00359180(void), f_0035CD28(void), f_003A5FD0(void);
void f_003A6130(void), f_003A72D8(void), f_003A738C(void);
}

using namespace decomp_lang;

// MeshListBegin
static void decomp_00357BB8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    i8(0x4D2D80) = 0;
    uint64_t v19 = u64(0x429660);
    uint64_t v20 = u64(0x429668);
    u64(frame.sp) = u64(0x429658);
    u64(frame.sp + 8) = v19;
    u64(frame.sp + 0x10) = v20;
    call(f_003A738C, 0x357C34, 0x4D2D80, 0x429670);
    int32_t v27 = self >> 1;
    if ((self & 1) != 0) {
        call(f_003A738C, 0x357C4C, 0x4D2D80, i32(frame.sp));
        call(f_003A738C, 0x357C58, 0x4D2D80, 0x429678);
        v27 = self >> 1;
    }
    int32_t v40 = self >> 2;
    if ((v27 & 1) != 0) {
        call(f_003A738C, 0x357C78, 0x4D2D80, i32(frame.sp + 4));
        call(f_003A738C, 0x357C84, 0x4D2D80, 0x429678);
        v40 = self >> 2;
    }
    int32_t v53 = self >> 3;
    if ((v40 & 1) != 0) {
        call(f_003A738C, 0x357CA0, 0x4D2D80, i32(frame.sp + 8));
        call(f_003A738C, 0x357CAC, 0x4D2D80, 0x429678);
        v53 = self >> 3;
    }
    int32_t v66 = self >> 4;
    if ((v53 & 1) != 0) {
        call(f_003A738C, 0x357CC8, 0x4D2D80, i32(frame.sp + 0xC));
        call(f_003A738C, 0x357CD4, 0x4D2D80, 0x429678);
        v66 = self >> 4;
    }
    int32_t v79 = self >> 5;
    if ((v66 & 1) != 0) {
        call(f_003A738C, 0x357CF0, 0x4D2D80, i32(frame.sp + 0x10));
        call(f_003A738C, 0x357CFC, 0x4D2D80, 0x429678);
        v79 = self >> 5;
    }
    int32_t v91 = i32(frame.sp + 0x14);
    if ((v79 & 1) != 0) {
        call(f_003A738C, 0x357D14, 0x4D2D80, v91);
        call(f_003A738C, 0x357D20, 0x4D2D80, 0x429678);
    }
    call(f_003A738C, 0x357D34, 0x4D2D80, 0x429680);
    if (((self >> 6) & 1) != 0) {
        call(f_003A738C, 0x357D50, 0x4D2D80, i32(frame.sp));
        call(f_003A738C, 0x357D5C, 0x4D2D80, 0x429678);
    }
    int32_t v124 = self >> 8;
    if (((self >> 7) & 1) != 0) {
        call(f_003A738C, 0x357D7C, 0x4D2D80, i32(frame.sp + 4));
        call(f_003A738C, 0x357D88, 0x4D2D80, 0x429678);
        v124 = self >> 8;
    }
    int32_t v137 = self >> 9;
    if ((v124 & 1) != 0) {
        call(f_003A738C, 0x357DA4, 0x4D2D80, i32(frame.sp + 8));
        call(f_003A738C, 0x357DB0, 0x4D2D80, 0x429678);
        v137 = self >> 9;
    }
    int32_t v150 = self >> 0xA;
    if ((v137 & 1) != 0) {
        call(f_003A738C, 0x357DCC, 0x4D2D80, i32(frame.sp + 0xC));
        call(f_003A738C, 0x357DD8, 0x4D2D80, 0x429678);
        v150 = self >> 0xA;
    }
    int32_t v163 = self >> 0xB;
    if ((v150 & 1) != 0) {
        call(f_003A738C, 0x357DF4, 0x4D2D80, i32(frame.sp + 0x10));
        call(f_003A738C, 0x357E00, 0x4D2D80, 0x429678);
        v163 = self >> 0xB;
    }
    if ((v163 & 1) != 0) {
        call(f_003A738C, 0x357E1C, 0x4D2D80, i32(frame.sp + 0x14));
        call(f_003A738C, 0x357E28, 0x4D2D80, 0x429678);
    }
    call(f_003A738C, 0x357E38, 0x4D2D80, 0x429688);
    return ret(0x4D2D80);
}
DECOMP_PORT(00357BB8, 0)

// WorldDetailLevel(what, eye in one register, plus, times): which of three distances the eye is within. The answer has bit 0,
// 2 or 4 set for each limit at +0, +4, +8 that is not farther than (distance squared to +0x10 + plus) * times.
static void decomp_00357E60(void) {
    const int32_t what = arg(0);
    const R128 eye = g_ee.r[5], middle = q128(what + 0x10), limits = q128(what);
    const Num plus = arg_f(0), times = arg_f(1);
    const Num x = Num(eye.f[0]) - middle.f[0], y = Num(eye.f[1]) - middle.f[1], z = Num(eye.f[2]) - middle.f[2];
    const Num far = abs((x * x + y * y + z * z + plus) * times);
    int32_t within = 0;
    for (int32_t i = 0; i < 3; ++i) if (!(Num(limits.f[i]) > far)) within |= 1 << i * 2;
    return ret(within);
}
DECOMP_PORT(00357E60, 0)

// MeshListDraw
static void decomp_00357EC8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v129;
    int32_t v132;
    int32_t i;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v147;
    int32_t v151;
    int32_t v25;
    int32_t v153;
    int32_t v27;
    int32_t v156;
    int32_t v35;
    int32_t v39;
    int32_t v169;
    int32_t v170;
    int32_t v171;
    int32_t v48;
    int32_t v172;
    int32_t v173;
    int32_t j;
    int32_t v52;
    int32_t v53;
    int32_t v174;
    int32_t v176;
    int32_t v178;
    int32_t v184;
    int32_t v58;
    int32_t v59;
    int32_t v62;
    int32_t v63;
    int32_t v66;
    int32_t v67;
    int32_t v68;
    int32_t v73;
    int32_t v78;
    int32_t v82;
    int32_t v83;
    int32_t v92;
    int32_t v102;
    int32_t v103;
    int32_t k;
    int32_t v111;
    int32_t v112;
    int32_t v115;
    int32_t v124;
    int32_t v125;
    i = 0;
    if (i32(self + 0x30) <= 0) {
        v17 = self + 0x38;
        v18 = self + 0x3C;
        v19 = self + 0x40;
        v20 = self + 0x44;
        v35 = i32(self + 0x34);
    } else {
        v17 = self + 0x38;
        v18 = self + 0x3C;
        v19 = self + 0x40;
        v20 = self + 0x44;
        for (;;) {
            v25 = i * 0x1C;
            ++i;
            v27 = i32(self + 0x34) + v25;
            i32(v27 + 0x10) = call(f_00355290, 0x357F3C, v27, 0);
            if (i >= i32(self + 0x30)) {
                v35 = i32(self + 0x34);
                break;
            }
        }
    }
    v39 = 0;
    call(f_003A6130, 0x357F84, v35, i32(self + 0x30), 0x1C, 0x3593D8);
    if (i32(self + 0x30) > 0) {
        v48 = v39 * 0x1C;
        for (;;) {
            j = 0;
            v52 = i32(self + 0x34) + v48;
            v53 = i32(v52 + 0x14);
            v58 = i32(v52 + 0x18) - v53;
            v59 = (int32_t)((uint32_t)v58 >> 0x1F);
            v62 = i32(self + 0x2C) + v53 * 0xC;
            if ((v58 + v59) >> 1 <= 0) {
                v63 = v39 + 1;
                v83 = i32(self + 0x30);
            } else {
                v63 = v39 + 1;
                for (;;) {
                    v66 = j * 0xC;
                    v67 = v58 - j;
                    ++j;
                    v68 = v66 + v62;
                    v73 = i32(v68 + 8);
                    u64(frame.sp) = u64(v68);
                    i32(frame.sp + 8) = v73;
                    v78 = i32(v67 * 0xC + v62 - 4);
                    u64(v68) = u64(v67 * 0xC + v62 - 0xC);
                    i32(v68 + 8) = v78;
                    v82 = i32(frame.sp + 8);
                    u64(v67 * 0xC + v62 - 0xC) = u64(frame.sp);
                    i32(v67 * 0xC + v62 - 4) = v82;
                    if (j >= (v58 + v59) >> 1) {
                        v83 = i32(self + 0x30);
                        break;
                    }
                }
            }
            v39 = v63;
            v48 = v39 * 0x1C;
            if (v39 >= v83) break;
        }
    }
    v92 = 0;
    call(f_003A6130, 0x358080, i32(self + 0x90), i32(self + 0x88), 4, 0x359388, kKeep, kKeep, kKeep, 0x1C);
    call(f_003A5FD0, 0x358090, v17, 0, 0x50);
    v102 = i32(self + 0x30);
    for (;;) {
        v103 = v92 * 0x10;
        i32(v17 + v103) = v102;
        i32(v18 + v103) = -1;
        i32(v19 + v103) = 0;
        i32(v20 + v103) = 0;
        k = 0;
        if (i32(self + 0x88) <= 0) {
            v111 = v92 + 1;
        } else {
            v111 = v92 + 1;
            v112 = i32(self + 0x90);
            for (;;) {
                v115 = i32(k * 4 + v112);
                if (call_at(i32(i32(v115) + 0x10), 0x3580F4, v115) != v92) {
                    ++k;
                    if (k >= i32(self + 0x88)) {
                        v92 = v111;
                        goto L358190;
                    }
                    v112 = i32(self + 0x90);
                } else {
                    i32(v19 + v103) = k;
                    v124 = v20 + v103;
                    i32(v124) = k + 1;
                    v125 = k + 1;
                    if (v125 >= i32(self + 0x88)) break;
                    v129 = i32(self + 0x90);
                    for (;;) {
                        v132 = i32(v125 * 4 + v129);
                        ++v125;
                        if (call_at(i32(i32(v132) + 0x10), 0x358144, v132) != v92) goto L35818C;
                        i32(v124) = i32(v124) + 1;
                        if (v125 >= i32(self + 0x88)) {
                            v92 = v111;
                            goto L358190;
                        }
                        v129 = i32(self + 0x90);
                    }
                }
            }
        }
L35818C:
        v92 = v111;
L358190:
        if (v92 >= 5) {
            v147 = 0;
            if (i32(self + 0x30) > 0) {
                v151 = 0;
                for (;;) {
                    v153 = 0;
                    v156 = call(f_00354FC8, 0x3581CC, i32(v151 + i32(self + 0x34) + 0x10));
                    if (v156 != 1) {
                        if ((uint32_t)(v156 - 2) >= (uint32_t)2) {
                            if (v156 != 4) {
                                if ((uint32_t)(v156 - 5) >= (uint32_t)4) {
                                    if (v156 != 9) {
                                        call(f_00331DF0, 0x35822C, 0x429690 /* "mlist: unhandled priority %d" */, v156);
                                    } else {
                                        v153 = 4;
                                    }
                                } else {
                                    v153 = 3;
                                }
                            } else {
                                v153 = 2;
                            }
                        } else {
                            v153 = 1;
                        }
                    }
                    v169 = v153 * 0x10;
                    v170 = v147;
                    v171 = v17 + v169;
                    v172 = v147 + 1;
                    v173 = i32(v171);
                    v174 = v18 + v169;
                    v176 = v147 < v173;
                    v147 = v172;
                    i32(v171) = v176 == 0 ? v173 : v170;
                    v178 = i32(v174);
                    i32(v174) = v178 >= v172 ? v178 : v172;
                    v151 += 0x1C;
                    if (v147 >= i32(self + 0x30)) break;
                }
            }
            v184 = i32(self + 8) | 2;
            i32(self + 8) = v184;
            return ret(v184);
        }
        v102 = i32(self + 0x30);
    }
}
DECOMP_PORT(00357EC8, 0)

// MeshListFixUp
static void decomp_00358F50(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v34;
    int32_t v49;
    int32_t i = 0;
    call(f_00359180, 0x358F80, self + 0x14, b);
    call(f_00359168, 0x358F8C, self + 0x1C, b);
    call(f_00359150, 0x358F98, self + 0x24, b);
    call(f_00359138, 0x358FA4, self + 0x2C, b);
    if (i32(self + 0x28) <= 0) {
        v34 = self + 0x90;
        v49 = self + 0x34;
    } else {
        v34 = self + 0x90;
        for (;;) {
            int32_t v39 = i * 0xC;
            ++i;
            call(f_00359120, 0x358FD4, i32(self + 0x2C) + v39 + 8, b);
            if (i >= i32(self + 0x28)) {
                v49 = self + 0x34;
                break;
            }
        }
    }
    call(f_00359108, 0x358FFC, v49, b);
    int32_t j = 0;
    if (i32(self + 0x30) > 0) {
        int32_t v56 = i32(self + 0x34);
        for (;;) {
            int32_t v61 = j * 0x1C;
            ++j;
            i32(v61 + v56 + 0x10) = -2;
            if (j >= i32(self + 0x30)) break;
        }
    }
    call(f_003590F0, 0x359044, v34, b);
    int32_t v72 = i32(self + 8) | 1;
    i32(self + 8) = v72;
    return ret(v72);
}
DECOMP_PORT(00358F50, kDiffNoResult)

// WorldDrawStaticInit
static void decomp_00359070(void) {
    Frame frame(0x20);
    call(f_00119290, 0x359084, 0x4D2EF8);
    f32(frame.sp) = 1.0f;
    q128(0x4D2ED0) = q128(frame.sp);  // one number that counts, three left over from other code
    i32(0x4D2EF0) = (int32_t)0xFFFF0000u;
    for (int32_t row = 0; row < 4; ++row) {
        u64(0x4D2E90 + row * 0x10) = (uint64_t)0;
        i32(0x4D2E98 + row * 0x10) = 0;
        f32(0x4D2E9C + row * 0x10) = 1.0f;
    }
    f32(0x4D2E80) = call_f(f_0039BE58, 0x3590D8, Num(bits(0x3F278D37)));  // of 0.6545, 37.5 degrees
    return ret(0x4D0000);
}
DECOMP_PORT(00359070, kDiffNoResult)

// PointerFixUp1
static void decomp_003590F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    int32_t v4 = v1 + b;
    if (v1 != 0) i32(self) = v4;
    return ret(v4);
}
DECOMP_PORT(003590F0, kDiffNoResult)

// PointerFixUp2
static void decomp_00359108(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    int32_t v4 = v1 + b;
    if (v1 != 0) i32(self) = v4;
    return ret(v4);
}
DECOMP_PORT(00359108, kDiffNoResult)

// PointerFixUp3
static void decomp_00359120(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    int32_t v4 = v1 + b;
    if (v1 != 0) i32(self) = v4;
    return ret(v4);
}
DECOMP_PORT(00359120, kDiffNoResult)

// PointerFixUp4
static void decomp_00359138(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    int32_t v4 = v1 + b;
    if (v1 != 0) i32(self) = v4;
    return ret(v4);
}
DECOMP_PORT(00359138, kDiffNoResult)

// PointerFixUp5
static void decomp_00359150(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    int32_t v4 = v1 + b;
    if (v1 != 0) i32(self) = v4;
    return ret(v4);
}
DECOMP_PORT(00359150, kDiffNoResult)

// PointerFixUp6
static void decomp_00359168(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    int32_t v4 = v1 + b;
    if (v1 != 0) i32(self) = v4;
    return ret(v4);
}
DECOMP_PORT(00359168, kDiffNoResult)

// PointerFixUp7
static void decomp_00359180(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self);
    int32_t v4 = v1 + b;
    if (v1 != 0) i32(self) = v4;
    return ret(v4);
}
DECOMP_PORT(00359180, kDiffNoResult)

// MeshListPartIsShown
static void decomp_00359198(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b >= 0) return ret(u8(i32(self + 0x10) + i32(self + 0x18) + b + 0x70000001) != 0);
    return ret(0);
}
DECOMP_PORT(00359198, 0)

// MeshListHidePart
static void decomp_003591D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(self + 0x10) + i32(self + 0x18) + b + 0x70000001;
    i8(v8) = 0;
    return ret(v8);
}
DECOMP_PORT(003591D0, 0)

// MeshListSetMatrix
static void decomp_003591F8(void) {
    Frame frame(0x20);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v8 = call(f_0035CD28, 0x359210, c);
    i32(b * 4 + 0x70001C00) = v8;
    return ret(v8);
}
DECOMP_PORT(003591F8, kDiffNoResult)

// MeshListClear
static void decomp_00359238(void) {
    i32(0x4D6F10) = 0;
    return ret(0x4D0000);
}
DECOMP_PORT(00359238, kDiffNoResult)

// MeshListSetSeeThrough
static void decomp_00359248(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1 = i32(self + 0x24);
    if (c == 0) {
        int32_t v9 = b * 0x20 + v1;
        int32_t v11 = u16(v9 + 0x12) | 0x40;
        i16(v9 + 0x12) = v11;
        return ret(v11);
    }
    int32_t v5 = b * 0x20 + v1;
    int32_t v7 = u16(v5 + 0x12) & 0xFFBF;
    i16(v5 + 0x12) = v7;
    return ret(v7);
}
DECOMP_PORT(00359248, 0)

// MeshListAddLight
static void decomp_00359280(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x88);
    int32_t v4 = v1 * 4 + i32(self + 0x90);
    i32(v4) = b;
    i32(self + 0x88) = v1 + 1;
    return ret(v4);
}
DECOMP_PORT(00359280, 0)

// MeshListForgetTextures
static void decomp_003592A0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t i = 0;
    if (i32(self + 0x30) > 0) {
        int32_t v13 = 0;
        int32_t v14 = i32(self + 0x34);
        for (;;) {
            ++i;
            int32_t v15 = v14 + v13;
            v13 += 0x1C;
            call(f_00351320, 0x3592EC, i32(v15 + 0x10));
            i32(v15 + 0x10) = -2;
            if (i >= i32(self + 0x30)) break;
            v14 = i32(self + 0x34);
        }
    }
    int32_t v22 = i32(self + 0x88);
    int32_t j = 0;
    if (v22 > 0) {
        int32_t v24 = i32(self + 0x90);
        for (;;) {
            int32_t v25 = j * 4;
            int32_t v27 = i32(v25 + v24);
            int32_t v28 = v25 + v24;
            if (v27 != 0) {
                call_at(i32(i32(v27) + 8), 0x359334, v27, 3, v22);
                v22 = i32(self + 0x88);
                v24 = i32(self + 0x90);
                v28 = v25 + v24;
            }
            ++j;
            i32(v28) = 0;
            if (j >= v22) break;
        }
    }
    i32(self + 0x88) = 0;
    i32(self + 8) = i32(self + 8) & -3;
    return ret(-3);
}
DECOMP_PORT(003592A0, kDiffNoResult)

// DrawItemOrder
static void decomp_00359388(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v6 = i32(self);
    int32_t v11 = i32(b);
    int32_t v12 = call_at(i32(i32(v6) + 0x10), 0x3593AC, v6, b);
    return ret(v12 - call_at(i32(i32(v11) + 0x10), 0x3593C0, v11));
}
DECOMP_PORT(00359388, 0)

// MeshOrderByTexture
static void decomp_003593D8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = call(f_00354FC8, 0x3593FC, i32(self + 0x10));
    int32_t v16 = call(f_00354FC8, 0x359408, i32(b + 0x10));
    int32_t v20 = v11 - v16;
    if (v11 == v16) {
        int32_t v22 = call(f_00354F90, 0x359418, i32(self + 0x10));
        int32_t v27 = call(f_00354F90, 0x359424, i32(b + 0x10));
        v20 = v22 - v27;
        if (v22 == v27) {
            if (i32(self + 0x10) != -1) {
                if (i32(b + 0x10) != -1) {
                    v20 = call(f_003A72D8, 0x35945C, self, b);
                } else {
                    v20 = -1;
                }
            } else {
                v20 = 1;
            }
        }
    }
    return ret(v20);
}
DECOMP_PORT(003593D8, 0)
