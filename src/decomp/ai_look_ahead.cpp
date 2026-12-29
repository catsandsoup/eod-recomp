// Race AI: how far a driver looks along the line and where it leaves it (lineinfo.val).
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_001326F8(void), f_00134D60(void), f_00134DD0(void), f_00138D58(void);
void f_0013E1C0(void), f_0013E348(void), f_0013E368(void), f_00150FC8(void), f_00151700(void), f_00151768(void), f_0015DDE0(void);
void f_0015E0E0(void), f_0015E1C0(void), f_001633C0(void), f_00163550(void), f_00163AF8(void), f_00163FF8(void), f_00164180(void);
void f_00331DF0(void), f_003A5FD0(void), f_003A72D8(void), f_003A778C(void), f_003A78A0(void);
}

using namespace decomp_lang;

static void decomp_001633B0(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = 0x3C;
    return ret(0x3C);
}
DECOMP_PORT(001633B0, 0)

static void decomp_001633C0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v15 = call(f_0012E870, 0x1633F4, 0x40, 0x3F6F18 /* "LineInfo" */);
    call(f_0015E1C0, 0x163408, v15 + 4);
    int32_t v25 = i32(self);
    i32(v15) = b;
    int32_t v31 = call_at(i32(v25 + 0x54), 0x163424, self, 0x3F6F28 /* "exceptions" */);
    call(f_0015DDE0, 0x163430, v15 + 4, v31);
    int32_t v42 = i32(self);
    f32(v15 + 0x28) = 0.5f;
    int32_t v51 = i32(v42 + 0x54);
    i32(v15 + 0x34) = 0;
    f32(v15 + 0x2C) = 1.0f;
    f32(v15 + 0x30) = 13.0f;
    f32(v15 + 0x38) = 60.0f;
    int32_t v53 = call_at(v51, 0x16347C, self, 0x3F6EB0 /* "lookahead" */);
    if (v53 != 0) {
        f32(v15 + 0x28) = call_f_at(i32(i32(v53) + 0x28), 0x1634A0, v53, 0x3F6EC0 /* "min_t" */, Num(f32(v15 + 0x28)));
        Num r76 = call_f_at(i32(i32(v53) + 0x28), 0x1634C0, v53, 0x3F6EC8 /* "max_t" */, Num(f32(v15 + 0x2C)));
        int32_t v81 = i32(i32(v53) + 0x28);
        f32(v15 + 0x2C) = r76;
        Num r86 = call_f_at(v81, 0x1634E0, v53, 0x3F6ED0 /* "min_dist" */, Num(f32(v15 + 0x30)));
        int32_t v91 = i32(i32(v53) + 0x28);
        f32(v15 + 0x30) = r86;
        Num r96 = call_f_at(v91, 0x163500, v53, 0x3F6EE0 /* "curv_dist" */, Num(f32(v15 + 0x38)));
        int32_t v101 = i32(i32(v53) + 0x28);
        f32(v15 + 0x38) = r96;
        f32(v15 + 0x34) = call_f_at(v101, 0x163520, v53, 0x3F6EF0 /* "curv_t" */, Num(f32(v15 + 0x34)));
    }
    i32(v15 + 0x3C) = 0;
    return ret(v15);
}
DECOMP_PORT(001633C0, 0)

static void decomp_00163550(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(00163550, kDiffNoResult)

static void decomp_00163560(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v14;
    int32_t v15;
    int32_t v22;
    int32_t i;
    int32_t v31;
    int32_t v34;
    int32_t v162;
    int32_t v36;
    int32_t v163;
    int32_t v38;
    int32_t v168;
    int32_t v169;
    int32_t v44;
    int32_t v49;
    int32_t length;
    int32_t v66;
    int32_t v68;
    int32_t v80;
    int32_t v96;
    int32_t v114;
    if (self != 5) {
        v14 = 0;
        v15 = call(f_0013E368, 0x1635A0, self);
        i32(frame.sp + 0x80) = v15;
        v22 = i32(0x3CD8CC);
        if (v22 > 0) {
            if (i32(0x3CD8AC) != v15) {
                i = 1;
                for (;;) {
                    if (i >= v22) break;
                    v31 = i * 0xC;
                    if (i32(v31 + 0x3CD8AC) == i32(frame.sp + 0x80)) {
                        v14 = v31 + 0x3CD8A8;
                        break;
                    }
                    ++i;
                }
            } else {
                v14 = 0x3CD8A8;
            }
            if (v14 != 0) {
                v34 = i32(v14 + 8);
                goto L163818;
            }
        }
        v36 = i32(frame.sp + 0x80);
        v38 = 0;
        if (call(f_001326F8, 0x163620, 0x3F6FE0 /* "lineinfo.val" */) != 0) {
            v44 = call(f_00134DD0, 0x163630, 0x3F6FE0 /* "lineinfo.val" */);
            if (v44 != 0) {
                v49 = call(f_0013E348, 0x163644);
                call(f_003A778C, 0x163650, frame.sp, v49);
                length = call(f_003A78A0, 0x163658, frame.sp);
                v66 = frame.sp + call(f_003A78A0, 0x163664, frame.sp);
                v68 = call(f_0013E368, 0x163670, v36);
                if ((v68 & 0x100) == 0) {
                    u64(v66) = u64(0x3F6EA8 /* "default" */);
                    v80 = i32(v44);
                } else {
                    call(f_0013E1C0, 0x163690, v66, 0x80 - length, v68 & -257);
                    v80 = i32(v44);
                }
                if (call_at(i32(v80 + 0x10), 0x1636C4, v44, frame.sp) != 0) {
                    v96 = call_at(i32(i32(v44) + 8), 0x1636DC, v44, frame.sp);
                    if (v96 != 0) v38 = call(f_001633C0, 0x1636F8, v96, v36);
                }
                call(f_00134D60, 0x163704, v44);
            }
        }
        if (v38 == 0) {
            v114 = call(f_0012E870, 0x163718, 0x40, 0x3F6F18 /* "LineInfo" */);
            call(f_0015E1C0, 0x163728, v114 + 4);
            v38 = v114;
            f32(v114 + 0x28) = 0.5f;
            i32(v114) = v36;
            f32(v114 + 0x2C) = 1.0f;
            f32(v114 + 0x30) = 13.0f;
            f32(v114 + 0x38) = 60.0f;
            i32(v114 + 0x34) = 0;
            f32(v114 + 0x28) = call_f(f_00138D58, 0x16377C, 0x3F6F38 /* "min_lookahead" */, Num(0.3f));
            f32(v114 + 0x2C) = call_f(f_00138D58, 0x163798, 0x3F6F48 /* "max_lookahead" */, Num(0.7f));
            f32(v114 + 0x30) = call_f(f_00138D58, 0x1637B4, 0x3F6F58 /* "min_lookahead_m" */, Num(13.335f));
            f32(v114 + 0x38) = 70.0f;
            i32(v114 + 0x34) = 0;
            i32(v114 + 0x3C) = 0;
            if (v38 == 0) goto L16380C;
        }
        call(f_00163550, 0x1637DC);
        if (v38 != 0) {
            v162 = i32(0x3CD8CC);
            v163 = i32(frame.sp + 0x80);
            i32(0x3CD8CC) = v162 + 1;
            v168 = v162 * 0xC + 0x3CD8A8;
            i32(v168) = v38;
            v14 = v168;
            i32(v168 + 4) = v163;
            i32(v168 + 8) = 0;
        }
L16380C:
        v169 = 0;
        if (v14 == 0) goto L163824;
        v34 = i32(v14 + 8);
L163818:
        v169 = i32(v14);
        i32(v14 + 8) = v34 + 1;
L163824:
        v13 = v169;
    } else {
        v13 = 0;
    }
    return ret(v13);
}
DECOMP_PORT(00163560, 0)

static void decomp_00163858(void) {
    Frame frame(0x10);
    call(f_00119290, 0x16386C, 0x447038);
    i32(0x3CD8CC) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(00163858, 0)

static void decomp_00163880(void) {
    Frame frame(0x50);
    int32_t v19 = result();
    const int32_t self = arg(0);
    int32_t v9;
    int32_t v10;
    int32_t v12;
    int32_t v13;
    int32_t v27;
    int32_t v30;
    int32_t v32;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t v37;
    int32_t v45;
    int32_t v48;
    int32_t v51;
    int32_t v59;
    int32_t v62;
    int32_t v65;
    int32_t v73;
    int32_t v76;
    int32_t v84;
    int32_t v87;
    v9 = i32(0x3CD8CC);
    v10 = 0;
    if (v9 > 0) {
        v12 = 0x3CD8A8;
        v13 = v9 & 3;
        if (v9 > 0) {
            if (v13 == 0) {
                v35 = i32(v12);
                goto L163974;
            }
            if (v13 < 2) {
                v34 = i32(v12);
                goto L163954;
            }
            if (v13 < 3) {
                v32 = i32(v12);
            } else {
                if (i32(0x3CD8A8) == self) {
                    v19 = i32(v12 + 8) - 1;
                    i32(v12 + 8) = v19;
                    if (v19 != 0) return ret(v19);
                    call(f_00163AF8, 0x163900, self);
                    v19 = i32(v12 + 0x24) - 1;
                    i32(v12 + 0x24) = v19;
                    v27 = v19 * 0xC + v12;
                    v30 = i32(v27 + 8);
                    u64(0x3CD8A8) = u64(v27);
                    i32(0x3CD8B0) = v30;
                    return ret(v19);
                }
                v12 += 0xC;
                v10 = 1;
                v32 = i32(v12);
            }
            if (v32 == self) {
                v33 = i32(v12 + 8);
                goto L163980;
            }
            v12 += 0xC;
            ++v10;
        }
        v34 = i32(v12);
L163954:
        if (v34 == self) {
            v33 = i32(v12 + 8);
            goto L163980;
        }
        ++v10;
        v19 = v10 < v9;
        v12 += 0xC;
        if (v19 == 0) return ret(v19);
L163970:
        for (;;) {
            v35 = i32(v12);
            break;
        }
L163974:
        if (v35 != self) {
            v37 = v12 + 0xC;
            if (i32(v12 + 0xC) == self) {
                v19 = i32(v37 + 8) - 1;
                i32(v37 + 8) = v19;
                if (v19 != 0) return ret(v19);
                call(f_00163AF8, 0x1639E4, self);
                v19 = i32(0x3CD8CC) - 1;
                v45 = v19 * 0xC;
                i32(0x3CD8CC) = v19;
                v48 = i32(v45 + 0x3CD8B0);
                u64(v12 + 0xC) = u64(v45 + 0x3CD8A8);
                i32(v12 + 0x14) = v48;
                return ret(v19);
            }
            v51 = v12 + 0x18;
            if (i32(v12 + 0x18) == self) {
                v19 = i32(v51 + 8) - 1;
                i32(v51 + 8) = v19;
                if (v19 != 0) return ret(v19);
                call(f_00163AF8, 0x163A3C, self);
                v19 = i32(0x3CD8CC) - 1;
                v59 = v19 * 0xC;
                i32(0x3CD8CC) = v19;
                v62 = i32(v59 + 0x3CD8B0);
                u64(v12 + 0x18) = u64(v59 + 0x3CD8A8);
                i32(v12 + 0x20) = v62;
                return ret(v19);
            }
            v65 = v12 + 0x24;
            if (i32(v12 + 0x24) != self) {
                v10 += 4;
                v19 = v10 < v9;
                v12 += 0x30;
                if (v19 != 0) goto L163970;
                return ret(v19);
            }
            v19 = i32(v65 + 8) - 1;
            i32(v65 + 8) = v19;
            if (v19 != 0) return ret(v19);
            call(f_00163AF8, 0x163A94, self);
            v19 = i32(0x3CD8CC) - 1;
            v73 = v19 * 0xC;
            i32(0x3CD8CC) = v19;
            v76 = i32(v73 + 0x3CD8B0);
            u64(v12 + 0x24) = u64(v73 + 0x3CD8A8);
            i32(v12 + 0x2C) = v76;
            return ret(v19);
        }
        v33 = i32(v12 + 8);
L163980:
        v19 = v33 - 1;
        i32(v12 + 8) = v19;
        if (v19 == 0) {
            call(f_00163AF8, 0x163994, self);
            v19 = i32(0x3CD8CC) - 1;
            v84 = v19 * 0xC;
            i32(0x3CD8CC) = v19;
            v87 = i32(v84 + 0x3CD8B0);
            u64(v12) = u64(v84 + 0x3CD8A8);
            i32(v12 + 8) = v87;
        }
    }
    return ret(v19);
}
DECOMP_PORT(00163880, kDiffNoResult)

static void decomp_00163AF8(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x3C);
    if (v6 != 0) v7 = call(f_0012DC30, 0x163B1C, v6);
    if (self == 0) return ret(v7);
    return tail(frame, f_00163FF8, self, 3);
}
DECOMP_PORT(00163AF8, kDiffNoResult)

static void decomp_00163B48(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(00163B48, 0)

static void decomp_00163B58(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v11 = call(f_0012E870, 0x163B80, 0x40, 0x3F6F18 /* "LineInfo" */);
    call(f_0015E1C0, 0x163B90, v11 + 4);
    f32(v11 + 0x28) = 0.5f;
    i32(v11) = self;
    f32(v11 + 0x2C) = 1.0f;
    f32(v11 + 0x30) = 13.0f;
    f32(v11 + 0x38) = 60.0f;
    i32(v11 + 0x34) = 0;
    f32(v11 + 0x28) = call_f(f_00138D58, 0x163BE0, 0x3F6F38 /* "min_lookahead" */, Num(0.3f));
    f32(v11 + 0x2C) = call_f(f_00138D58, 0x163BFC, 0x3F6F48 /* "max_lookahead" */, Num(0.7f));
    Num r51 = call_f(f_00138D58, 0x163C18, 0x3F6F58 /* "min_lookahead_m" */, Num(13.335f));
    f32(v11 + 0x30) = r51;
    f32(v11 + 0x38) = 70.0f;
    i32(v11 + 0x34) = 0;
    i32(v11 + 0x3C) = 0;
    return ret_f(r51, v11);
}
DECOMP_PORT(00163B58, kDiffFloatRet)

static void decomp_00163C50(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v35;
    Num r37;
    i32(self + 0xC) = 0;
    f32(self) = 0.5f;
    f32(self + 4) = 1.0f;
    f32(self + 8) = 13.0f;
    f32(self + 0x10) = 60.0f;
    f32(self) = call_f(f_00138D58, 0x163CAC, 0x3F6F38 /* "min_lookahead" */, Num(0.3f));
    f32(self + 4) = call_f(f_00138D58, 0x163CC8, 0x3F6F48 /* "max_lookahead" */, Num(0.7f));
    call(f_00138D58, 0x163CE4, 0x3F6F58 /* "min_lookahead_m" */, Num(13.335f));
    v35 = result();
    r37 = result_f();
    f32(self + 8) = r37;
    f32(self + 0x10) = 70.0f;
    i32(self + 0xC) = 0;
    return ret_f(r37, v35);
}
DECOMP_PORT(00163C50, kDiffFloatRet)

static void decomp_00163D10(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v18;
    int32_t v26;
    call(f_00151768, 0x163D44, frame.sp, 0x3F6EF8 /* "lineinfo" */, 0x3F6F08 /* "exit_path" */);
    v17 = i32(frame.sp);
    v18 = 0;
    if (v17 == 0) {
        v17 = call_at(i32(i32(self) + 0x54), 0x163D64, self, 0x3F6F08 /* "exit_path" */);
        v26 = frame.sp;
        if (v17 == 0) goto L163D7C;
    }
    v18 = call(f_00150FC8, 0x163D74, v17);
    v26 = frame.sp;
L163D7C:
    call(f_00151700, 0x163D84, v26, 2);
    return ret(v18);
}
DECOMP_PORT(00163D10, 0)

static void decomp_00163DA0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r74;
    int32_t v20 = i32(i32(b) + 0x54);
    i32(self + 0xC) = 0;
    f32(self) = 0.5f;
    f32(self + 4) = 1.0f;
    f32(self + 8) = 13.0f;
    f32(self + 0x10) = 60.0f;
    int32_t v22 = call_at(v20, 0x163E00, b, 0x3F6EB0 /* "lookahead" */);
    int32_t v25 = v22;
    if (v25 != 0) {
        Num r35 = call_f_at(i32(i32(v25) + 0x28), 0x163E24, v25, 0x3F6EC0 /* "min_t" */, Num(f32(self)));
        int32_t v40 = i32(i32(v25) + 0x28);
        f32(self) = r35;
        Num r45 = call_f_at(v40, 0x163E44, v25, 0x3F6EC8 /* "max_t" */, Num(f32(self + 4)));
        int32_t v50 = i32(i32(v25) + 0x28);
        f32(self + 4) = r45;
        Num r55 = call_f_at(v50, 0x163E64, v25, 0x3F6ED0 /* "min_dist" */, Num(f32(self + 8)));
        int32_t v60 = i32(i32(v25) + 0x28);
        f32(self + 8) = r55;
        Num r65 = call_f_at(v60, 0x163E84, v25, 0x3F6EE0 /* "curv_dist" */, Num(f32(self + 0x10)));
        int32_t v70 = i32(i32(v25) + 0x28);
        f32(self + 0x10) = r65;
        call_at(v70, 0x163EA4, v25, 0x3F6EF0 /* "curv_t" */, Num(f32(self + 0xC)));
        v22 = result();
        r74 = result_f();
        f32(self + 0xC) = r74;
    }
    return ret(v22);
}
DECOMP_PORT(00163DA0, 0)

static void decomp_00163EC0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v9
    f32(self) = 0.5f;
    f32(self + 4) = 1.0f;
    f32(self + 8) = 13.0f;
    f32(self + 0x10) = 60.0f;
    i32(self + 0xC) = 0;
    return ret_f(1.0f);
}
DECOMP_PORT(00163EC0, kDiffFloatRet)

static void decomp_00163F00(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v44;
    int32_t v13 = call(f_0013E348, 0x163F28);
    call(f_003A778C, 0x163F34, self, v13);
    int32_t length = call(f_003A78A0, 0x163F3C, self);
    int32_t v30 = self + call(f_003A78A0, 0x163F48, self);
    int32_t v32 = call(f_0013E368, 0x163F54, c);
    if ((v32 & 0x100) == 0) {
        u64(v30) = u64(0x3F6EA8 /* "default" */);
        v44 = self;
    } else {
        call(f_0013E1C0, 0x163F74, v30, b - length, v32 & -257);
        v44 = self;
    }
    return ret(v44);
}
DECOMP_PORT(00163F00, 0)

static void decomp_00163FB8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10 = 0;
    if (call(f_001326F8, 0x163FCC, self) != 0) v10 = call(f_00134DD0, 0x163FDC, self);
    return ret(v10);
}
DECOMP_PORT(00163FB8, 0)

static void decomp_00163FF8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = call(f_0015E0E0, 0x16401C, self + 4, 2);
    if ((b & 1) == 0) return ret(v11);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00163FF8, kDiffNoResult)

static void decomp_00164050(void) {
    Frame frame(0x60);
    int32_t v30;
    call(f_003A5FD0, 0x164088, 0x3CD8D8, 0, 0x10);
    int32_t v19 = call(f_00134DD0, 0x164094, 0x3F6FF0 /* "carclass.val" */);
    i32(0x3CD8D0) = v19;
    if (v19 == 0) return tail(frame, f_00331DF0, 0x3F7000 /* "carclass: no class file?" */);
    int32_t i = 0;
    for (;;) {
        int32_t v25 = i32(0x3CD8D0);
        v30 = call_at(i32(i32(v25) + 0xC), 0x1640EC, v25, i);
        if (v30 == 0) return ret(v30);
        int32_t v45 = call_at(i32(i32(v30) + 8), 0x1640BC, v30);
        int32_t v49 = call(f_00164180, 0x1640C4, v45);
        if (v49 != 5) i32(v49 * 4 + 0x3CD8D8) = v30;
        ++i;
    }
}
DECOMP_PORT(00164050, 0)

static void decomp_00164148(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x16415C, 0x447040));
}
DECOMP_PORT(00164148, 0)

static void decomp_00164168(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + 0x3CD8D8));
}
DECOMP_PORT(00164168, 0)

static void decomp_00164180(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v14;
    if (call(f_003A72D8, 0x1641A8, self, i32(0x3F7048)) != 0) {
        int32_t v15 = i32(0x3F7050);
        if (call(f_003A72D8, 0x1641C4, self, v15) == 0) {
            v14 = i32(0x3F7054);
        } else {
            int32_t v22 = 0x3F7058;
            if (call(f_003A72D8, 0x1641DC, self, i32(0x3F7058)) != 0) {
                v22 = 0x3F7060;
                v14 = 5;
                if (call(f_003A72D8, 0x1641F0, self, i32(0x3F7060)) != 0) return ret(v14);
            }
            v14 = i32(v22 + 4);
        }
    } else {
        v14 = i32(0x3F704C);
    }
    return ret(v14);
}
DECOMP_PORT(00164180, 0)

static void decomp_00164218(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v11 = i32(0x3CD8D8);
    int32_t v16 = call_at(i32(i32(v11) + 0x54), 0x164250, v11, 0x3F7020 /* "chassis" */);
    int32_t v28 = 0;
    if (call_at(i32(i32(v16) + 0xC), 0x164264, v16, self) == 0) {
        int32_t v29 = i32(0x3CD8DC);
        int32_t v34 = call_at(i32(i32(v29) + 0x54), 0x164280, v29, 0x3F7020 /* "chassis" */);
        v28 = 1;
        if (call_at(i32(i32(v34) + 0xC), 0x164294, v34, self) == 0) {
            int32_t v46 = i32(0x3CD8E0);
            int32_t v51 = call_at(i32(i32(v46) + 0x54), 0x1642B0, v46, 0x3F7020 /* "chassis" */);
            v28 = 2;
            if (call_at(i32(i32(v51) + 0xC), 0x1642C4, v51, self) == 0) {
                int32_t v63 = i32(0x3CD8E4);
                int32_t v68 = call_at(i32(i32(v63) + 0x54), 0x1642E0, v63, 0x3F7020 /* "chassis" */);
                v28 = 3;
                if (call_at(i32(i32(v68) + 0xC), 0x1642F4, v68, self) == 0) v28 = 5;
            }
        }
    }
    return ret(v28);
}
DECOMP_PORT_INSIDE(00164218, 0)

static void decomp_00164318(void) {
    Frame frame(0x20);
    call(f_003A5FD0, 0x16433C, 0x3CD8D8, 0, 0x10);
    int32_t v13 = call(f_00134D60, 0x164344, i32(0x3CD8D0));
    i32(0x3CD8D0) = 0;
    return ret(v13);
}
DECOMP_PORT(00164318, 0)
