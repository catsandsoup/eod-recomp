// A track cut into rooms: which part of it a point lies in.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_00132548(void), f_00132638(void), f_00215CC0(void), f_002165D0(void);
void f_00216A80(void), f_00216C80(void), f_00216E48(void), f_00216EF8(void), f_002174F8(void), f_00217998(void), f_00217A28(void);
void f_00331DF0(void), f_00331E48(void);
}

using namespace decomp_lang;

static void decomp_00216A80(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v47;
    int32_t v13 = call(f_00132638, 0x216AB0, self, i32(0x3D1C1C), frame.sp, frame.sp + 4, 0, frame.sp + 8);
    int32_t v17 = i32(frame.sp + 8);
    if (v13 == 0) {
        call(f_00331DF0, 0x216B54, 0x406DE0 /* "bsp not found: %s" */, self);
        v47 = 0;
    } else {
        if (v17 != 0) {
            int32_t v22 = v13;
            if (i32(frame.sp) != i32(0x3D1C20)) {
                call(f_00331DF0, 0x216AE0, 0x406DD0 /* "bad bsp version" */);
                v22 = v13;
            }
            for (;;) {
                int32_t v28 = i32(v22);
                int32_t v30 = v28 + v13;
                if (v28 == 0) {
                    call(f_00331DF0, 0x216AFC, 0x406CF0 /* "bad node" */);
                    v30 = i32(v22) + v13;
                }
                int32_t v37 = i32(v22 + 4);
                i32(v22) = v30;
                if (v37 != 0) {
                    int32_t v38 = v37 + v13;
                    i32(v22 + 4) = v38;
                    call(f_00216E48, 0x216B24, v38, v13);
                }
                int32_t v44 = i32(v22 + 8);
                int32_t v46 = v44 + v13;
                if (v44 == 0) break;
                i32(v22 + 8) = v46;
                v22 = v46;
            }
        }
        v47 = v13;
    }
    return ret(v47);
}
DECOMP_PORT(00216A80, 0)

static void decomp_00216B70(void) {
    return tail(f_00132548, i32(0x3D1C24));
}
DECOMP_PORT(00216B70, kDiffNoResult)

static void decomp_00216B80(void) {
    Frame frame(0x10);
    call(f_00119290, 0x216B94, 0x496108);
    int32_t v10 = 0x1F;
    for (;;) {
        v10 -= 0x20;
        if (v10 == -1) return ret(v10);
    }
}
DECOMP_PORT(00216B80, 0)

static void decomp_00216BC8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r10 = f32(c) - f32(self);
    Num r13 = f32(c + 4) - f32(self + 4);
    Num r14 = f32(0x496210);
    Num r15 = f32(c + 8) - f32(self + 8);
    int32_t v16 = i32(0x3D1C50);
    Num r19 = r10 * r10 + r13 * r13 + r15 * r15;
    f32(frame.sp) = r10;
    uint64_t v21 = v16 + 1;
    i32(0x3D1C50) = v21;
    f32(frame.sp + 4) = r13;
    f32(frame.sp + 8) = r15;
    if (r19 < r14) {
        f32(0x496210) = r19;
        int32_t v27 = i32(c + 8);
        u64(0x495DF8) = u64(c);
        i32(0x495E00) = v27;
        i32(0x496214) = b;
        v21 = u64(d);
        int32_t v31 = i32(d + 8);
        u64(0x495DE8) = v21;
        i32(0x495DF0) = v31;
    }
    return ret(v21);
}
DECOMP_PORT(00216BC8, kDiffNoResult)

static void decomp_00216C80(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v13;
    int32_t v14;
    int32_t v8 = b;
    for (;;) {
        if (v8 == 0) {
            v13 = 0;
            break;
        }
        v14 = i32(v8);
        Num r30 = f32(v14 + 4) * f32(self) + f32(v14 + 8) * f32(self + 4) + f32(v14 + 0xC) * f32(self + 8) + f32(v14 + 0x10);
        i32(0x3D1C5C) = i32(0x3D1C5C) + 1;
        if (!(x0 < r30)) {
            if (!(r30 < -x0)) {
                i32(0x3D1C60) = i32(0x3D1C60) + 1;
                call(f_002165D0, 0x216D44, self, v14, x0);
                if (call(f_00216C80, 0x216D54, self, i32(v8 + 4), x0) == 0) {
                    v13 = 0;
                    if (call(f_00216C80, 0x216D6C, self, i32(v8 + 8), x0) == 0) break;
                }
                v13 = 1;
                break;
            }
            v8 = i32(v8 + 8);
        } else {
            v8 = i32(v8 + 4);
        }
    }
    return ret(v13);
}
DECOMP_PORT(00216C80, 0)

static void decomp_00216D98(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v29;
    i32(0x49621C) = c;
    i32(0x3D1C2C) = i32(0x3D1C2C) + 1;
    i32(0x3D1C28) = 0;
    i32(0x496218) = 0;
    call(f_00215CC0, 0x216DDC, self, b, i32(0x3D1C24));
    int32_t i = 0;
    if (i32(0x3D1C28) <= 0) {
        v29 = i32(0x3D1C28);
    } else {
        for (;;) {
            int32_t v27 = i32(i * 4 + 0x496110);
            ++i;
            int32_t v28 = i < i32(0x3D1C28);
            i32(v27) = 0;
            if (v28 == 0) {
                v29 = i32(0x3D1C28);
                break;
            }
        }
    }
    i32(0x3D1C30) = i32(0x3D1C30) + v29;
    return ret(i32(0x496218));
}
DECOMP_PORT(00216D98, 0)

static void decomp_00216E48(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v27;
    int32_t v8 = self;
    for (;;) {
        int32_t v9 = i32(v8);
        int32_t v11 = v9 + b;
        if (v9 == 0) {
            call(f_00331DF0, 0x216E78, 0x406CF0 /* "bad node" */);
            v11 = i32(v8) + b;
        }
        int32_t v18 = i32(v8 + 4);
        i32(v8) = v11;
        if (v18 != 0) {
            int32_t v19 = v18 + b;
            i32(v8 + 4) = v19;
            call(f_00216E48, 0x216EA0, v19, b);
        }
        int32_t v25 = i32(v8 + 8);
        v27 = v25 + b;
        if (v25 == 0) return ret(v27);
        i32(v8 + 8) = v27;
        v8 = v27;
    }
}
DECOMP_PORT(00216E48, kDiffNoResult)

static void decomp_00216ED0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = call(f_00216A80, 0x216EE0, self);
    i32(0x3D1C24) = v4;
    return ret(v4);
}
DECOMP_PORT(00216ED0, kDiffNoResult)

static void decomp_00216EF8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13 = i32(0x3D1C68);
    i32(self) = 0x406E90;
    if (v13 != 0) call(f_0012DC30, 0x216F34, i32(self + 4));
    i32(self + 4) = 0;
    i32(0x3D1C68) = 0;
    return tail(frame, f_00217A28, self, b);
}
DECOMP_PORT(00216EF8, 0)

static void decomp_00216F60(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v67;
    int32_t v69;
    int32_t v72;
    int32_t i;
    int32_t v85;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v31;
    int32_t v32;
    int32_t v35;
    int32_t v97;
    int32_t v37;
    int32_t v43;
    int32_t v44;
    int32_t v60;
    i = 0;
    i32(0x3D1C6C) = call(f_00132638, 0x216FB0, self, 0x42505054, frame.sp, frame.sp + 4, 0, frame.sp + 8);
    v26 = 0x496228;
    v27 = 0x496228;
    for (;;) {
        v28 = i32(0x3D1C6C);
        v31 = i32(v28 + i * 4 + 4);
        v32 = v28 + v31;
        if (v31 != 0) {
            v35 = v26;
            v37 = call(f_0012E870, 0x216FFC, 8, 0x406E80 /* "Indiv BPPTree" */);
            v43 = i32(frame.sp);
            v44 = i32(frame.sp + 8);
            i32(v37) = 0x406E90;
            i32(v37 + 4) = v32;
            if (v44 != 0) {
                if ((v43 & 0x7FFFFFFF) != 7) call(f_00331DF0, 0x217040, 0x406E48 /* "bad bpp version" */);
                if ((int32_t)((uint32_t)v43 >> 0x1F) != 0) {
                    v60 = i32(v32 + 0x1C);
                } else {
                    call(f_00331E48, 0x217054, 0x406E58 /* "bpp: Track should be rebuilt "release"" */);
                    v60 = i32(v32 + 0x1C);
                }
                v67 = v32 + i32(v32 + 0x14);
                i32(v32 + 0x14) = v67;
                i32(v32 + 0x10) = v32 + i32(v32 + 0x10);
                v69 = v60 * 0x14 + v67;
                i32(v32 + 0x1C) = v69;
                i32(v32 + 0x18) = v32 + i32(v32 + 0x18);
                if (v69 != 0) {
                    v72 = i32(v69 + 0xC);
                    if (v72 >= 0) call(f_00217998, 0x2170B4, v37, i32(i32(v37 + 4) + 0x14) + v72 * 0x14);
                    v85 = i32(v69 + 0x10);
                    if ((v85 & (int32_t)0x80000000u) != 0) {
                        i32(v35) = v37;
                        goto L2170E0;
                    }
                    call(f_00217998, 0x2170DC, v37, i32(i32(v37 + 4) + 0x14) + v85 * 0x14);
                }
            }
            i32(v35) = v37;
        } else {
            i32(v27) = 0;
        }
L2170E0:
        ++i;
        v26 += 4;
        v97 = i < 0x10;
        v27 += 4;
        if (v97 == 0) return ret(v97);
    }
}
DECOMP_PORT(00216F60, kDiffNoResult)

static void decomp_00217128(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x21713C, 0x496220));
}
DECOMP_PORT(00217128, 0)

static void decomp_00217148(void) {
    Frame frame(0x40);
    int32_t v18;
    int32_t v26;
    int32_t v34;
    int32_t v7 = 0xF;
    int32_t v9 = 0x496228;
    for (;;) {
        int32_t v10 = i32(v9);
        if (v10 == 0) {
            v18 = i32(v9 + 4);
        } else {
            call_at(i32(i32(v10) + 8), 0x21718C, v10, 3);
            i32(v9) = 0;
            v18 = i32(v9 + 4);
        }
        if (v18 == 0) {
            v26 = i32(v9 + 8);
        } else {
            call_at(i32(i32(v18) + 8), 0x2171AC, v18, 3);
            i32(v9 + 4) = 0;
            v26 = i32(v9 + 8);
        }
        if (v26 == 0) {
            v34 = i32(v9 + 0xC);
        } else {
            call_at(i32(i32(v26) + 8), 0x2171CC, v26, 3);
            i32(v9 + 8) = 0;
            v34 = i32(v9 + 0xC);
        }
        if (v34 == 0) {
            v7 -= 4;
        } else {
            call_at(i32(i32(v34) + 8), 0x2171EC, v34, 3);
            i32(v9 + 0xC) = 0;
            v7 -= 4;
        }
        v9 += 0x10;
        if (v7 < 0) {
            int32_t v43 = call(f_00132548, 0x217204, i32(0x3D1C6C));
            i32(0x3D1C6C) = 0;
            return ret(v43);
        }
    }
}
DECOMP_PORT(00217148, kDiffNoResult)

static void decomp_00217230(void) {
    const int32_t self = arg(0);
    i32(0x3D1C70) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(00217230, kDiffNoResult)

static void decomp_002173B0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v36;
    int32_t v47;
    int32_t v24;
    int32_t v25;
    int32_t v4 = 0;
    int32_t v10 = self;
    if (v10 != 0) {
        int32_t v13 = 0x496228;
        int32_t v14 = v10 & 1;
        for (;;) {
            if (v14 == 0) {
                v25 = (int32_t)((uint32_t)v10 >> 1);
            } else {
                int32_t v15 = i32(v13);
                if (v15 == 0) {
                    v25 = (int32_t)((uint32_t)v10 >> 1);
                } else {
                    v24 = 1;
                    if (call_at(i32(i32(v15) + 0xC), 0x21740C, v15, b) != 0) return ret(v24);
                    v25 = (int32_t)((uint32_t)v10 >> 1);
                }
            }
            int32_t v26 = v25 & 1;
            if (v25 == 0) break;
            if (v26 == 0) {
                v36 = (int32_t)((uint32_t)v25 >> 1);
            } else {
                int32_t v27 = i32(v13 + 4);
                if (v27 == 0) {
                    v36 = (int32_t)((uint32_t)v25 >> 1);
                } else {
                    v24 = 1;
                    if (call_at(i32(i32(v27) + 0xC), 0x217444, v27, b) != 0) return ret(v24);
                    v36 = (int32_t)((uint32_t)v25 >> 1);
                }
            }
            int32_t v37 = v36 & 1;
            if (v36 == 0) break;
            if (v37 == 0) {
                v47 = (int32_t)((uint32_t)v36 >> 1);
            } else {
                int32_t v38 = i32(v13 + 8);
                if (v38 == 0) {
                    v47 = (int32_t)((uint32_t)v36 >> 1);
                } else {
                    v24 = 1;
                    if (call_at(i32(i32(v38) + 0xC), 0x21747C, v38, b) != 0) return ret(v24);
                    v47 = (int32_t)((uint32_t)v36 >> 1);
                }
            }
            int32_t v48 = v47 & 1;
            if (v47 == 0) break;
            if (v48 == 0) {
                v10 = (int32_t)((uint32_t)v47 >> 1);
            } else {
                int32_t v49 = i32(v13 + 0xC);
                if (v49 == 0) {
                    v10 = (int32_t)((uint32_t)v47 >> 1);
                } else {
                    v24 = 1;
                    if (call_at(i32(i32(v49) + 0xC), 0x2174B4, v49, b) != 0) return ret(v24);
                    v10 = (int32_t)((uint32_t)v47 >> 1);
                }
            }
            v13 += 0x10;
            v4 += 4;
            if (v10 == 0) break;
            v14 = v10 & 1;
            if (v4 >= 0x10) break;
        }
    }
    v24 = 0;
    return ret(v24);
}
DECOMP_PORT(002173B0, 0)

static void decomp_002174F8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v30;
    int32_t v58;
    i32(self) = 0x406E90;
    i32(self + 4) = b;
    if (e != 0) {
        if ((d & 0x7FFFFFFF) != 7) call(f_00331DF0, 0x217554, 0x406E48 /* "bad bpp version" */, b);
        if ((int32_t)((uint32_t)d >> 0x1F) != 0) {
            v30 = i32(b + 0x1C);
        } else {
            call(f_00331E48, 0x217568, 0x406E58 /* "bpp: Track should be rebuilt "release"" */);
            v30 = i32(b + 0x1C);
        }
        int32_t v37 = b + i32(b + 0x14);
        i32(b + 0x14) = v37;
        i32(b + 0x10) = b + i32(b + 0x10);
        int32_t v39 = v30 * 0x14 + v37;
        i32(b + 0x1C) = v39;
        i32(b + 0x18) = b + i32(b + 0x18);
        if (v39 != 0) {
            int32_t v42 = i32(v39 + 0xC);
            if (v42 >= 0) call(f_00217998, 0x2175C8, self, i32(i32(self + 4) + 0x14) + v42 * 0x14);
            int32_t v55 = i32(v39 + 0x10);
            v58 = self;
            if ((v55 & (int32_t)0x80000000u) != 0) return ret(v58);
            call(f_00217998, 0x2175F0, self, i32(i32(self + 4) + 0x14) + v55 * 0x14);
        }
    }
    v58 = self;
    return ret(v58);
}
DECOMP_PORT(002174F8, kDiffNoResult)

static void decomp_00217610(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v41;
    i32(self) = 0x406E90;
    call(f_00331E48, 0x217640, 0x406E10 /* "using old-style bpp constructor" */, b);
    i32(self + 4) = 0;
    i32(0x3D1C68) = 1;
    int32_t v25 = call(f_00132638, 0x217670, b, 0x42505054, frame.sp + 0x10, frame.sp + 0x14, 0, frame.sp + 0x18);
    int32_t v28 = i32(frame.sp + 0x14);
    if (v25 == 0) {
        call(f_00331DF0, 0x2176B0, 0x406E30 /* "bpp not found: %s" */, b, v28);
        v41 = self;
    } else {
        call(f_002174F8, 0x21768C, frame.sp, v25, kKeep, i32(frame.sp + 0x10), i32(frame.sp + 0x18));
        call(f_00216EF8, 0x217698, frame.sp, 2);
        v41 = self;
    }
    return ret(v41);
}
DECOMP_PORT(00217610, 0)

static void decomp_002176C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v43;
    Num r18;
    int32_t v20;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v1 = i32(self + 4);
    Num r5 = f32(b);
    Num r7 = f32(b + 8);
    int32_t v9 = i32(v1 + 0x1C);
    for (;;) {
        r18 = f32(v9) * r5 + f32(v9 + 4) * r7 + f32(v9 + 8);
        if (!(r18 <= 0.0f)) {
            v26 = i32(v9 + 0x10);
            if ((v26 & (int32_t)0x80000000u) != 0) {
                v25 = v26 ^ (int32_t)0x80000000u;
                break;
            }
            v24 = v26 * 0x14;
        } else {
            v20 = i32(v9 + 0xC);
            if (v20 < 0) {
                v25 = v20 ^ (int32_t)0x80000000u;
                break;
            }
            v24 = v20 * 0x14;
        }
        v9 = i32(v1 + 0x14) + v24;
    }
    if (v25 != 0x7FFFFFFF) {
        int32_t v42 = i32(v1 + 0x10) + v25 * 0x14;
        v43 = 1;
        if (v42 != 0) {
            f32(b + 4) = -(f32(v42) * r5 + f32(v42 + 8) * r7 + f32(v42 + 0xC)) / f32(v42 + 4);
            r18 = f32(v42 + 4);
            Num r55 = f32(v42 + 8);
            f32(frame.sp) = f32(v42);
            f32(frame.sp + 4) = r18;
            f32(frame.sp + 8) = r55;
            int32_t v57 = i32(frame.sp + 8);
            u64(c) = u64(frame.sp);
            i32(c + 8) = v57;
            i32(d) = i16(v42 + 0x10);
            return ret_f(r18, v43);
        }
    }
    v43 = 0;
    return ret_f(r18, v43);
}
DECOMP_PORT(002176C8, kDiffFloatRet)

static void decomp_002177F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r16;
    int32_t v18;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v1 = i32(self + 4);
    Num r4 = f32(b);
    Num r6 = f32(b + 8);
    int32_t v8 = i32(v1 + 0x1C);
    for (;;) {
        r16 = f32(v8) * r4 + f32(v8 + 4) * r6 + f32(v8 + 8);
        if (!(r16 <= 0.0f)) {
            v24 = i32(v8 + 0x10);
            if ((v24 & (int32_t)0x80000000u) != 0) {
                v23 = v24 ^ (int32_t)0x80000000u;
                break;
            }
            v22 = v24 * 0x14;
        } else {
            v18 = i32(v8 + 0xC);
            if (v18 < 0) {
                v23 = v18 ^ (int32_t)0x80000000u;
                break;
            }
            v22 = v18 * 0x14;
        }
        v8 = i32(v1 + 0x14) + v22;
    }
    if (v23 != 0x7FFFFFFF) {
        int32_t v40 = i32(v1 + 0x10) + v23 * 0x14;
        if (v40 != 0) {
            Num r51 = -(f32(v40) * r4 + f32(v40 + 8) * r6 + f32(v40 + 0xC)) / f32(v40 + 4);
            f32(b + 4) = r51;
            return ret_f(r51, 1);
        }
    }
    return ret_f(r16, 0);
}
DECOMP_PORT(002177F8, kDiffFloatRet)

static void decomp_002178E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b != 0x7FFFFFFF) return ret(i32(i32(self + 4) + 0x10) + b * 0x14);
    return ret(0);
}
DECOMP_PORT(002178E8, 0)

static void decomp_00217918(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v16;
    int32_t v21;
    int32_t v22;
    Num r14;
    int32_t v1 = i32(self + 4);
    int32_t v5 = i32(v1 + 0x1C);
    for (;;) {
        r14 = f32(v5) * x0 + f32(v5 + 4) * x1 + f32(v5 + 8);
        if (!(r14 <= 0.0f)) {
            v22 = i32(v5 + 0x10);
            if (v22 < 0) return ret_f(r14, v22 ^ (int32_t)0x80000000u);
            v21 = v22 * 0x14;
        } else {
            v16 = i32(v5 + 0xC);
            if (v16 < 0) return ret_f(r14, v16 ^ (int32_t)0x80000000u);
            v21 = v16 * 0x14;
        }
        v5 = i32(v1 + 0x14) + v21;
    }
}
DECOMP_PORT(00217918, kDiffFloatRet)

static void decomp_00217998(void) {
    Frame frame(0x40);
    int32_t v24 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b != 0) {
        int32_t v10 = i32(b + 0xC);
        if (v10 >= 0) call(f_00217998, 0x2179E0, self, i32(i32(self + 4) + 0x14) + v10 * 0x14);
        int32_t v23 = i32(b + 0x10);
        v24 = v23 & (int32_t)0x80000000u;
        if (v24 == 0) v24 = call(f_00217998, 0x217A0C, self, i32(i32(self + 4) + 0x14) + v23 * 0x14);
    }
    return ret(v24);
}
DECOMP_PORT(00217998, kDiffNoResult)

static void decomp_00217A28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x406EA8;
    if ((b & 1) == 0) return ret(0x406EA8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00217A28, 0)
