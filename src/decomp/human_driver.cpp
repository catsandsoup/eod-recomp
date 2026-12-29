// The human driver: controls, shifting and the switch between player, AI and replay.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_00137750(void), f_00137940(void), f_00138648(void), f_001386F8(void);
void f_001392F0(void), f_0013D460(void), f_001741C0(void), f_001741F0(void), f_001766E8(void), f_00176768(void), f_001773D8(void);
void f_00178DC0(void), f_00183C28(void), f_00184FE0(void), f_0018A958(void), f_0018A9F0(void), f_0018AA10(void), f_0018AA68(void);
void f_0018AA70(void), f_0018EC28(void), f_001906C0(void), f_00190868(void), f_00190A30(void), f_00190A38(void), f_00191028(void);
void f_00191548(void), f_001A2FE0(void), f_001B63E8(void), f_001BBEE8(void), f_001BC2C0(void), f_001BFA30(void), f_001D6188(void);
void f_001D6198(void), f_001D61A8(void), f_001D61B0(void), f_001D61C0(void), f_001D8538(void), f_001D8548(void), f_001D8550(void);
void f_001DA3E0(void), f_001DA580(void), f_00203248(void), f_002DCFB0(void), f_0032EC48(void), f_00331E48(void), f_003A5FD0(void);
void f_003A778C(void);
}

using namespace decomp_lang;

static void decomp_0018E280(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x25C);
    int32_t i = 1;
    Num r7 = 10000000.0f;
    int32_t v11 = 0;
    if (1 < i32(v1 + 0x1C)) {
        Num r13 = f32(b + 8);
        Num r14 = f32(b);
        Num r15 = f32(b + 4);
        for (;;) {
            int32_t v21 = v1 + i * 0x34 + 0x20;
            Num r24 = r14 - f32(v21 + 0x1C);
            f32(frame.sp) = r24;
            Num r26 = r15 - f32(v21 + 0x20);
            f32(frame.sp + 4) = r26;
            Num r28 = r13 - f32(v21 + 0x24);
            Num r32 = sqrt(r24 * r24 + r26 * r26 + r28 * r28);
            f32(frame.sp + 8) = r28;
            if (r32 < r7) {
                r7 = r32;
                v11 = i;
            }
            ++i;
            if (i >= i32(v1 + 0x1C)) break;
        }
    }
    return ret(v11);
}
DECOMP_PORT(0018E280, 0)

static void decomp_0018E338(void) {
    Frame frame(0x30);
    int32_t v13;
    int32_t v5 = call(f_00176768, 0x18E34C);
    if ((i32(v5 + 0x14) & 0x100) == 0) {
        v13 = call(f_00138648, 0x18E374);
    } else {
        v13 = call(f_001386F8, 0x18E364);
    }
    int32_t v20 = call(f_0012E870, 0x18E388, 0x48, 0x3FA278 /* "PlayerDriver" */);
    int32_t v24 = call(f_00190868, 0x18E390, v20);
    int32_t v31 = call(f_0012E870, 0x18E3A4, 0x44, 0x3FA288 /* "Hybrid" */);
    int32_t v37 = call(f_00191028, 0x18E3B4, v31, v13, v24);
    int32_t v44 = call(f_0012E870, 0x18E3C8, 0x1C34, 0x3FA290 /* "LocalCar (player)" */);
    return ret(call(f_001A2FE0, 0x18E3D4, v44, v37));
}
DECOMP_PORT(0018E338, 0)

static void decomp_0018E3E8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v25;
    i32(self) = 0x3FA4B0;
    if (call(f_001D8538, 0x18E410) == 0) {
        v17 = i32(self + 4);
    } else {
        call(f_001D6198, 0x18E420);
        v17 = i32(self + 4);
    }
    if (v17 == 0) {
        v25 = i32(self + 8);
    } else {
        call_at(i32(i32(v17) + 0x70), 0x18E43C, v17, 3);
        v25 = i32(self + 8);
    }
    i32(self + 4) = 0;
    if (v25 != 0) call_at(i32(i32(v25) + 8), 0x18E458, v25, 3);
    int32_t v33 = i32(self + 0xC);
    i32(self + 8) = 0;
    if (v33 != 0) call_at(i32(i32(v33) + 8), 0x18E474, v33, 3);
    i32(self + 0xC) = 0;
    i32(0x3CE564) = i32(0x3CE564) - 1;
    return tail(frame, f_001392F0, self, b);
}
DECOMP_PORT(0018E3E8, 0)

static void decomp_0018E4A8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v86;
    i32(self + 0x34) = u8(b + 0x250) & 3;
    int32_t v19 = call(f_0012E870, 0x18E4EC, 0x38, 0x3FA338 /* "repl_di" */);
    int32_t v23 = i32(self + 0x34);
    i32(v19 + 0x34) = v23;
    i32(v19) = 0x3FA3D8;
    int32_t v26 = call(f_0013D460, 0x18E508);
    i32(v19 + 0x2C) = quotient(0x7620, v26);
    i32(v19 + 0x30) = quotient(0x400, v26);
    int32_t v56 = v23 * quotient(0x7620, v26) * 6 + 0x44B0A0;
    i32(v19 + 8) = v56;
    i32(v19 + 0x28) = v23 * quotient(0x400, v26) * 0x2C + 0x477560;
    i32(v19 + 0x24) = v56;
    i32(v19 + 4) = call(f_00183C28, 0x18E56C, v23);
    i32(0x482560) = 0;
    i32(v19 + 0xC) = 0;
    i32(v19 + 0x10) = 0;
    if (call(f_00203248, 0x18E584) == 0) {
        v86 = i32(c + 0x5C);
    } else {
        int32_t v65 = i32(v19 + 4);
        int32_t v69 = call_at(i32(i32(v65) + 0x54), 0x18E5A0, v65);
        int32_t v72 = i32(v19 + 4);
        i32(v19 + 0x18) = v69;
        int32_t v76 = call_at(i32(i32(v72) + 0x5C), 0x18E5B8, v72);
        int32_t v79 = i32(v19 + 4);
        i32(v19 + 0x1C) = v76;
        i32(v19 + 0x20) = call_at(i32(i32(v79) + 0x58), 0x18E5D0, v79);
        v86 = i32(c + 0x5C);
    }
    int32_t v87 = i32(b + 0x1DC);
    i32(self + 4) = v19;
    i32(self + 0x20) = b;
    i32(self + 0x10) = 0;
    i32(i32(self + 0xC) + 0x3C) = v19;
    i32(self + 0x2C) = v86 == 0;
    i32(self + 0x30) = v86 != 0;
    i32(self + 0x1C) = v87;
    int32_t driver = call(f_001BBEE8, 0x18E60C, v87);
    int32_t v95 = i32(driver);
    i32(self + 0x14) = driver;
    int32_t v99 = call_at(i32(v95 + 0x18), 0x18E624, driver);
    int32_t v102 = i32(self + 8);
    i32(self + 0x18) = v99;
    call_at(i32(i32(v102) + 0xC), 0x18E640, v102, b, c);
    int32_t v111 = i32(self + 0xC);
    return ret(call_at(i32(i32(v111) + 0xC), 0x18E658, v111, b, c));
}
DECOMP_PORT(0018E4A8, 0)

static void decomp_0018E678(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v27;
    int32_t v99;
    call(f_00190A38, 0x18E69C, self, 0);
    call(f_001D8550, 0x18E6A4);
    int32_t v18 = call(f_00190A30, 0x18E6AC, self);
    int32_t v21 = i32(self + 8);
    if (v18 == v21) {
        call(f_00190A38, 0x18E6D4, self, i32(self + 0xC));
        v27 = v18;
    } else {
        call(f_00190A38, 0x18E6C4, self, v21);
        v27 = v18;
    }
    call(f_00190A38, 0x18E6E0, self, v27);
    call(f_003A5FD0, 0x18E708, i32(self + 0x34) * 0x24 + 0x3CE578, 0, 0x24);
    int32_t v51 = i32(self + 0x34);
    f32(v51 * 0x24 + 0x3CE594) = 1.0f;
    f32(v51 * 0x24 + 0x3CE590) = 1.0f;
    f32(v51 * 0x24 + 0x3CE588) = 1.0f;
    f32(v51 * 0x24 + 0x3CE58C) = 1.0f;
    int32_t v61 = call(f_0018A958, 0x18E73C);
    f32(i32(self + 0x34) * 0x24 + 0x3CE584) = f32(v61 + 0x98);
    int32_t v71 = call(f_0018A958, 0x18E758);
    Num r76 = f32(v71 + 0xC);
    int32_t v80 = i32(self + 0x34) * 0x24;
    i32(v80 + 0x3CE578) = 2;
    f32(v80 + 0x3CE598) = r76;
    int32_t v86 = i32(self + 0x34) * 0x24;
    u64(v86 + 0x3CE608) = u64(v86 + 0x3CE578);
    u64(v86 + 0x3CE610) = u64(v86 + 0x3CE580);
    u64(v86 + 0x3CE618) = u64(v86 + 0x3CE588);
    u64(v86 + 0x3CE620) = u64(v86 + 0x3CE590);
    i32(v86 + 0x3CE628) = i32(v86 + 0x3CE598);
    if (i32(self + 0x40) == 0) {
        v99 = i32(self);
    } else {
        i32(self + 0x40) = 0;
        call(f_002DCFB0, 0x18E7EC, i32(self + 0x34));
        v99 = i32(self);
    }
    return ret(call_at(i32(v99 + 0x38), 0x18E7FC, self));
}
DECOMP_PORT(0018E678, 0)

static void decomp_0018E818(void) {
    const int32_t self = arg(0);
    return tail(f_00190A38, self, 0);
}
DECOMP_PORT(0018E818, 0)

static void decomp_0018E820(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v129;
    int32_t v132;
    int32_t v133;
    int32_t v7;
    int32_t v138;
    int32_t v11;
    int32_t v20;
    int32_t v145;
    int32_t v147;
    int32_t v149;
    int32_t v151;
    int32_t v153;
    int32_t v29;
    int32_t v155;
    int32_t v157;
    int32_t v159;
    int32_t v167;
    int32_t v40;
    int32_t v45;
    int32_t v175;
    int32_t v72;
    int32_t v73;
    int32_t v89;
    int32_t v93;
    int32_t v99;
    int32_t v103;
    int32_t v106;
    int32_t v118;
    v7 = i32(self + 0x14);
    v11 = call_at(i32(i32(v7) + 0x10), 0x18E848, v7);
    call(f_00191548, 0x18E858, i32(self + 4), i32(self + 0x20));
    v20 = i32(self + 4);
    call_at(i32(i32(v20) + 0x68), 0x18E86C, v20);
    if (i32(0x3CE560) != 0) {
        call(f_00190A38, 0x18E934, self, i32(self + 0xC));
        v45 = i32(self + 0x10);
    } else {
        v29 = i32(v11 + 0x50);
        if (v29 != 3 && i32(0x3CE55C) == 0) {
            if (i32(self + 0x2C) == 0) {
                if (v29 != 1) {
                    if (call(f_001DA580, 0x18E910, i32(self + 0x1C)) != 0) {
                        v40 = i32(self + 0xC);
                    } else {
                        v40 = i32(self + 8);
                    }
                } else if (call(f_001741C0, 0x18E8E8) == 0) {
                    v40 = i32(self + 8);
                } else if (call(f_001741F0, 0x18E8F8) == 0) {
                    v40 = i32(self + 0xC);
                } else {
                    v40 = i32(self + 8);
                }
            } else if (i32(self + 0x30) == 0) {
                v40 = i32(self + 0xC);
            } else {
                if (i32(self + 0x28) == 0) {
                    call(f_00190A38, 0x18E8D0, self, 0);
                    v45 = i32(self + 0x10);
                    goto L18E938;
                }
                v40 = i32(self + 8);
            }
        } else {
            v40 = i32(self + 8);
        }
        call(f_00190A38, 0x18E924, self, v40);
        v45 = i32(self + 0x10);
    }
L18E938:
    if (v45 != i32(self + 0xC)) {
        v73 = i32(self + 4);
        call_at(i32(i32(v73) + 0x6C), 0x18E96C, v73, 0);
        v72 = i32(self + 4);
    } else {
        call_at(i32(i32(v45) + 0x58), 0x18E954, v45);
        v72 = i32(self + 4);
    }
    if (call_at(i32(i32(v72) + 0x34), 0x18E980, v72) == 0) {
        i32(self + 0x24) = 0;
    } else {
        i32(self + 0x24) = 1;
    }
    v89 = i32(self + 0x14);
    v93 = call_at(i32(i32(v89) + 0x10), 0x18E9A8, v89);
    if (!(0.0f < f32(v93 + 0x84))) {
        v106 = i32(self + 4);
    } else {
        v99 = i32(self + 0x14);
        v103 = call_at(i32(i32(v99) + 0x14), 0x18E9D8, v99);
        v106 = i32(self + 4);
        if (v103 == 0) {
            if (call_at(i32(i32(v106) + 0x38), 0x18E9F0, v106) != 0) {
                call(f_001B63E8, 0x18EA04, i32(self + 0x1C), i32(self + 0x20));
                v118 = i32(self + 0x30);
                goto L18EA30;
            }
            v106 = i32(self + 4);
        }
    }
    if (call_at(i32(i32(v106) + 0x38), 0x18EA1C, v106) == 0) {
        v118 = i32(self + 0x30);
    } else {
        call(f_001DA3E0, 0x18EA2C, i32(self + 0x1C));
        v118 = i32(self + 0x30);
    }
L18EA30:
    if (v118 != 0) {
        v132 = i32(self + 0x10);
    } else {
        v129 = i32(self + 0x18);
        v118 = i32(v129);
        if (v118 != 0) {
            if (u8(v118 + 0x34) == 0) {
                v118 = 1;
                i32(v129 + 8) = 0;
                i32(self + 0x30) = 1;
                v132 = i32(self + 0x10);
                goto L18EA64;
            }
        }
        v132 = i32(self + 0x10);
    }
L18EA64:
    v133 = i32(self + 0xC);
    if (v132 == v133) {
        v118 = 0x450000;
        if (i32(0x44B09C) != 0) {
            v118 = i32(0x3CE698);
            if (v118 == 0) {
                v138 = i32(self + 0x20);
                v145 = i32(v138 + 0x1A44);
                if (v145 != 0 && v145 != 5 && v145 != 0x10 && v145 != 6) {
                    v147 = 1;
                } else {
                    v147 = 0;
                }
                v149 = i32(v138 + 0x1A98);
                if (v149 != 0 && v149 != 5 && v149 != 0x10 && v149 != 6) {
                    v151 = 1;
                } else {
                    v151 = v147;
                }
                v153 = i32(v138 + 0x1AEC);
                if (v153 != 0 && v153 != 5 && v153 != 0x10 && v153 != 6) {
                    v155 = 1;
                } else {
                    v155 = v151;
                }
                v157 = i32(v138 + 0x1B40);
                if (v157 != 0 && v157 != 5 && v157 != 0x10 && v157 != 6) {
                    v159 = 1;
                } else {
                    v159 = v155;
                }
                v118 = 1;
                if (v159 != 0) {
                    i32(0x3CE698) = v118;
                    v118 = call(f_001773D8, 0x18EB78, kKeep, kKeep, 6, 1, 5, 0x10, v133, v132);
                    v132 = i32(self + 0x10);
                    v133 = i32(self + 0xC);
                }
            }
        }
        if (v132 == v133) {
            v167 = i32(self + 0x14);
            v118 = call_at(i32(i32(v167) + 0x10), 0x18EB9C, v167, kKeep, kKeep, kKeep, kKeep, kKeep, v133, v132);
            if (i32(v118 + 0x7C) != 0) {
                v175 = i32(self + 0x20);
                v118 = i32(v175 + 0x1B9C);
                if (v118 > 0) {
                    v118 = v175 + 0x7C;
                    if (0.0f < f32(v175 + 0x7C) * f32(v175 + 0x104) + f32(v118 + 4) * f32(v175 + 0x108) + f32(v118 + 8) * f32(v175 + 0x10C)) return tail(frame, f_0018EC28, self, Num(4.4444447f));
                }
            }
        }
    }
    return ret(v118);
}
DECOMP_PORT(0018E820, 0)

static void decomp_0018EC28(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v64
    int32_t v30;
    int32_t v11 = i32(self + 0x20);
    Num r14 = f32(v11 + 0x1B64) - x0;
    if (!(-2.2222223f < r14)) return;
    if (!(0.0f < r14)) {
        v30 = i32(self + 4);
    } else {
        call(f_0018AA68, 0x18ECA4, v11, Num(max(0.0f, min(r14 * 0.45f, 1.0f))));
        v30 = i32(self + 4);
    }
    Num r36 = call_f_at(i32(i32(v30) + 0x10), 0x18ECB8, v30);
    return tail(frame, f_0018AA70, i32(self + 0x20), Num(min(max(0.0f, min(1.0f - (r14 + 2.2222223f) * 0.45f, 1.0f)), r36)));
}
DECOMP_PORT(0018EC28, 0)

static void decomp_0018ED20(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x10);
    if (v4 != 0) call_at(i32(i32(v4) + 0x34), 0x18ED44, v4);
    return tail(frame, f_001D61B0);
}
DECOMP_PORT(0018ED20, 0)

static void decomp_0018ED50(void) {
    const int32_t self = arg(0);
    return tail(f_001906C0, self);
}
DECOMP_PORT(0018ED50, 0)

static void decomp_0018ED58(void) {
    return tail(f_001D61C0);
}
DECOMP_PORT(0018ED58, 0)

static void decomp_0018ED60(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v70;
    int32_t v52;
    int32_t v60;
    int32_t v8 = i32(self + 4);
    call(f_00331E48, 0x18ED94, 0x3FA2A8 /* "HybridDriver::GetPitTasks (%d) tick = %d count = %d" */, i32(v8 + 0x34), i32(kRaceTick), i32(v8 + 0x10));
    if (call(f_00203248, 0x18ED9C) == 0) {
        v52 = i32(v8 + 0x10);
    } else {
        int32_t v20 = i32(v8 + 0x10);
        if (v20 >= i32(v8 + 0x30)) {
            call(f_00331E48, 0x18EE60, 0x3FA2E0 /* "ReplayDriver: Out of pit packets!!!" */);
        } else {
            int32_t v36 = i32(v8 + 0x28) + v20 * 0x2C;
            int32_t v37 = i32(v8 + 0x34) * 0x24 + 0x3CE578;
            uint64_t v39 = u64(v37 + 8);
            uint64_t v40 = u64(v37 + 0x10);
            uint64_t v41 = u64(v37 + 0x18);
            u64(v36 + 8) = u64(v37);
            u64(v36 + 0x10) = v39;
            u64(v36 + 0x18) = v40;
            u64(v36 + 0x20) = v41;
            i32(v36 + 0x28) = i32(v37 + 0x20);
            int32_t v44 = i32(kRaceTick);
            i32(v36 + 4) = i32(v8 + 0x34);
            i32(v36) = v44;
            i32(v8 + 0x10) = i32(v8 + 0x10) + 1;
        }
        v52 = i32(v8 + 0x10);
    }
    int32_t i = 0;
    if (v52 > 0) {
        int32_t v54 = i32(v8 + 0x28);
        for (;;) {
            v60 = i * 0x2C + v54;
            if (i32(v60) == i32(kRaceTick)) {
                call(f_00331E48, 0x18EE4C, 0x3FA308 /* "found slot %d" */, i, v54, v52);
                v70 = v60 + 8;
                return ret(v70);
            }
            ++i;
            if (i >= v52) break;
        }
    }
    v70 = i32(v8 + 0x34) * 0x24 + 0x3CE578;
    return ret(v70);
}
DECOMP_PORT(0018ED60, 0)

static void decomp_0018EED0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v95;
    i32(self + 0x44) = 0;
    int32_t v7 = i32(self + 0x3C);
    call_at(i32(i32(v7) + 0x58), 0x18EEFC, v7);
    int32_t v15 = i32(self + 0x3C);
    int32_t v16 = i32(self + 0x38);
    int32_t v17 = i32(v15);
    i32(self + 4) = 1;
    int32_t v18 = i32(v17 + 0x60);
    i32(v16 + 0x1BE4) = 0;
    int32_t v20 = call_at(v18, 0x18EF18, v15, v16);
    call(f_00137750, 0x18EF2C, v20, 0x3FA368 /* "auto_shifting" */, self + 4);
    int32_t v30 = i32(self + 0x3C);
    i32(self + 8) = 1;
    int32_t v34 = call_at(i32(i32(v30) + 0x60), 0x18EF44, v30);
    call(f_00137750, 0x18EF58, v34, 0x3FA378 /* "auto_clutch" */, self + 8);
    if (i32(self + 4) != 0) i32(self + 8) = 1;
    int32_t v45 = i32(self + 0x3C);
    i32(self + 0x34) = 0;
    int32_t v46 = i32(v45);
    i32(frame.sp) = 1;
    int32_t v47 = i32(v46 + 0x60);
    i32(frame.sp + 4) = 1;
    i32(frame.sp + 8) = 0;
    int32_t v49 = call_at(v47, 0x18EF84, v45);
    call(f_00137750, 0x18EF98, v49, 0x3FA388 /* "arc_stability_help" */, frame.sp);
    int32_t v59 = i32(self + 0x3C);
    int32_t v63 = call_at(i32(i32(v59) + 0x60), 0x18EFAC, v59);
    call(f_00137750, 0x18EFC0, v63, 0x3FA3A0 /* "arcade_braking_help" */, frame.sp + 4);
    int32_t v73 = i32(self + 0x3C);
    int32_t v77 = call_at(i32(i32(v73) + 0x60), 0x18EFD4, v73);
    call(f_00137750, 0x18EFE8, v77, 0x3FA3B8 /* "hardcore_mode" */, frame.sp + 8);
    int32_t v88 = i32(0x3C4190);
    if ((v88 & 1) != 0 && (v88 & 4) != 0) i32(frame.sp + 8) = 1;
    if (i32(frame.sp + 8) == 0) {
        v95 = i32(self + 0x3C);
    } else {
        i32(frame.sp) = 0;
        i32(frame.sp + 4) = 0;
        v95 = i32(self + 0x3C);
    }
    call_at(i32(i32(v95) + 0x5C), 0x18F038, v95);
    int32_t v102 = i32(self + 0x3C);
    int32_t v104 = i32(v102);
    call_at(i32(v104 + 0x24), 0x18F050, v102, i32(i32(self + 0x38) + 0x1B9C), v104);
    int32_t v111 = i32(self + 0x3C);
    int32_t v113 = i32(v111);
    call_at(i32(v113 + 0x28), 0x18F068, v111, v113, Num(f32(i32(self + 0x38) + 0x1B84)));
    i32(self + 0x14) = 0;
    int32_t v123 = i32(i32(self + 0x3C) + 0x34);
    i32(self + 0x1C) = 0;
    i32(self + 0xC) = v123;
    i32(self + 0x18) = 0;
    return ret(call(f_003A5FD0, 0x18F094, self + 0x24, 0, 0x10));
}
DECOMP_PORT(0018EED0, 0)

static void decomp_0018F0A8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x38) = b;
    int32_t v9 = i32(i32(self) + 0x2C);
    i32(self + 0x40) = i32(b + 0x1DC);
    call_at(v9, 0x18F0D0, self, b, v9);
    i32(self + 0x44) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x18) = 0;
    call(f_003A5FD0, 0x18F0F4, self + 0x24, 0, 0x10);
    int32_t v21 = i32(self + 0x3C);
    int32_t v24 = i32(v21);
    f32(self + 0x20) = 1.0f;
    int32_t v27 = call_at(i32(v24 + 0x64), 0x18F114, v21);
    return tail(frame, f_00137940, v27, 0x3FA3C8 /* "ff_jolt" */, self + 0x20);
}
DECOMP_PORT(0018F0A8, 0)

static void decomp_0018F138(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3FA450;
    i32(self + 0x3C) = 0;
    return tail(f_001392F0, self, b);
}
DECOMP_PORT(0018F138, 0)

static void decomp_0018F150(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    Num r34;
    int32_t v19;
    int32_t v20;
    int32_t v6;
    int32_t v22;
    int32_t v8;
    Num r38;
    v6 = i32(self + 0x34);
    if (v6 != 0) {
        v8 = i32(self + 0x3C);
        v19 = 1;
        if (!(0.1f < call_f_at(i32(i32(v8) + 0x14), 0x18F180, v8))) v19 = 0;
        v20 = i32(self + 0x38);
        v22 = i32(self + 0x34);
        r34 = f32(v20 + 0x7C) * f32(v20 + 0x104) + f32(v20 + 0x80) * f32(v20 + 0x108) + f32(v20 + 0x84) * f32(v20 + 0x10C);
        if (v22 != 4) {
            if (v19 == 0) {
                v6 = 4;
                goto L18F234;
            }
            r38 = 2.6666667f;
        } else {
            if (v19 == 0) {
                v6 = 4;
                goto L18F234;
            }
            r38 = 0.8888889f;
        }
        if (r34 < r38) {
            v6 = v22 < 5;
            if (v22 != 4) {
                if (v6 != 0) return ret(v6);
                i32(self + 0x34) = v22 + 1;
                if (v22 == 0x21) i32(self + 0x34) = 3;
                v6 = 3;
                if (!(r34 < -1.3333334f)) return ret(v6);
            } else {
                v6 = 5;
            }
            i32(self + 0x34) = v6;
            return ret(v6);
        }
        v6 = 4;
L18F234:
        i32(self + 0x34) = v6;
    }
    return ret(v6);
}
DECOMP_PORT(0018F150, kDiffNoResult)

static void decomp_001904B0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1904C4, 0x44B090);
    Num r10 = f32(0x3F0FF4);
    f32(0x44B088) = r10;
    i32(0x44B080) = (int32_t)0xFFFF0000u;
    f32(0x44B08C) = r10;
    i32(0x44B084) = (int32_t)0xFFFF0000u;
    return ret_f(r10, 0x450000);
}
DECOMP_PORT(001904B0, kDiffFloatRet)

static void decomp_00190500(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00190500, 0)

static void decomp_00190508(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(0x44B098);
    i32(0x44B098) = self;
    return ret(v1);
}
DECOMP_PORT(00190508, 0)

static void decomp_00190518(void) {
    const int32_t self = arg(0);
    i32(0x3CE55C) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(00190518, 0)

static void decomp_00190528(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    f32(self + 0x14) = f32(self + 0x14) + f32(b);
    Num r9 = f32(self + 0x18) + f32(b + 4);
    f32(self + 0x18) = r9;
    f32(self + 0x1C) = f32(self + 0x1C) + f32(b + 8);
    return ret_f(r9, self + 0x14);
}
DECOMP_PORT(00190528, kDiffFloatRet)

static void decomp_00190560(void) {
    return ret(0x20);
}
DECOMP_PORT(00190560, 0)

static void decomp_00190568(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v36;
    Num r38;
    i32(call(f_00178DC0, 0x190580)) = 0;
    int32_t v10 = call(f_00178DC0, 0x190588);
    i32(v10 + 4) = call(f_001BC2C0, 0x190594, i32(self + 0x40));
    int32_t v18 = call(f_00178DC0, 0x19059C);
    f32(v18 + 8) = f32(i32(self + 0x38) + 0x1B5C);
    int32_t v23 = call(f_00178DC0, 0x1905AC);
    f32(v23 + 0xC) = call_f(f_0018AA10, 0x1905B8);
    int32_t v31 = call(f_00178DC0, 0x1905C0);
    call(f_0018A9F0, 0x1905CC);
    v36 = result();
    r38 = result_f();
    f32(v31 + 0x10) = r38;
    return ret_f(r38, v36);
}
DECOMP_PORT(00190568, kDiffFloatRet)

static void decomp_001905E8(void) {
    const int32_t self = arg(0);
    i32(self + 0x10) = i32(kRaceTick);
    return ret(0x3D0000);
}
DECOMP_PORT(001905E8, 0)

static void decomp_001905F8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x190628, frame.sp, 0, 0xC);
    i32(frame.sp + 4) = 4;
    i32(frame.sp) = self + 4;
    i32(frame.sp + 8) = 0x3FA368 /* "auto_shifting" */;
    call(f_003A5FD0, 0x190650, frame.sp + 0xC, 0, 0xC);
    i32(frame.sp + 0x10) = 4;
    i32(frame.sp + 0xC) = self + 8;
    i32(frame.sp + 0x14) = 0x3FA378 /* "auto_clutch" */;
    call(f_003A5FD0, 0x190678, frame.sp + 0x18, 0, 0xC);
    int32_t v35 = i32(self + 0x3C);
    int32_t v37 = i32(v35);
    call_at(i32(v37 + 0x24), 0x190690, v35, i32(i32(self + 0x38) + 0x1B9C), v37);
    return ret(call_at(i32(i32(b) + 8), 0x1906A4, b, frame.sp));
}
DECOMP_PORT(001905F8, 0)

static void decomp_001906C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    call(f_003A778C, 0x1906FC, i32(self + 0x34) * 0xA0 + 0x3D90F0, i32(self + 0x20) + 0x224);
    int32_t v28 = i32(self + 0x34) * 0xA0 + 0x3D9110;
    i32(v28 + 8) = 0;
    i32(v28 + 4) = 0;
    f32(v28 + 0x14) = 1.0f;
    f32(v28 + 0x10) = 1.0f;
    f32(v28 + 0xC) = 1.0f;
    f32(v28 + 0x18) = 1.0f;
    f32(v28 + 0x1C) = 1.0f;
    i32(v28) = 0;
    f32(v28 + 0x3C) = 1.0f;
    i32(v28 + 0x28) = 0;
    i32(v28 + 0x24) = 0;
    f32(v28 + 0x34) = 1.0f;
    f32(v28 + 0x30) = 1.0f;
    f32(v28 + 0x2C) = 1.0f;
    f32(v28 + 0x38) = 1.0f;
    i32(v28 + 0x20) = 0;
    i32(v28 + 0x48) = 0;
    i32(v28 + 0x44) = 0;
    i32(v28 + 0x40) = 0;
    f32(v28 + 0x5C) = 1.0f;
    f32(v28 + 0x54) = 1.0f;
    f32(v28 + 0x50) = 1.0f;
    f32(v28 + 0x4C) = 1.0f;
    f32(v28 + 0x58) = 1.0f;
    i32(v28 + 0x68) = 0;
    i32(v28 + 0x64) = 0;
    i32(v28 + 0x60) = 0;
    f32(v28 + 0x7C) = 1.0f;
    f32(v28 + 0x74) = 1.0f;
    f32(v28 + 0x70) = 1.0f;
    f32(v28 + 0x6C) = 1.0f;
    f32(v28 + 0x78) = 1.0f;
    return ret_f(1.0f, v28);
}
DECOMP_PORT(001906C0, kDiffFloatRet)

static void decomp_001907C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x3C);
    call_at(i32(i32(v6) + 0x24), 0x1907E4, v6, 0);
    if (i32(self + 0x34) != 0) i32(self + 0x34) = 4;
    i32(self + 0x10) = -1;
    return ret(-1);
}
DECOMP_PORT(001907C0, 0)

static void decomp_00190810(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(b + 0x1DC);
    i32(self + 0x38) = b;
    i32(self + 0x40) = v1;
    return ret(v1);
}
DECOMP_PORT(00190810, 0)

static void decomp_00190820(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x3C);
    call_at(i32(i32(v6) + 0x6C), 0x190844, v6, 0);
    i32(self + 0xC) = -1;
    i32(i32(self + 0x38) + 0x1BA0) = 0;
    return ret(-1);
}
DECOMP_PORT(00190820, 0)

static void decomp_00190868(void) {
    const int32_t self = arg(0);
    i32(self + 0xC) = -1;
    i32(self) = 0x3FA450;
    i32(self + 0x38) = 0;
    i32(self + 0x3C) = 0;
    return ret(self);
}
DECOMP_PORT(00190868, 0)

static void decomp_00190890(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00190890, 0)

static void decomp_00190898(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(self + 0xC);
    int32_t v14 = call_at(i32(i32(v8) + 0x28), 0x1908C4, v8, b);
    int32_t v17 = i32(self + 8);
    int32_t v18 = b + v14;
    return ret(v18 + call_at(i32(i32(v17) + 0x28), 0x1908DC, v17, v18) - b);
}
DECOMP_PORT(00190898, 0)

static void decomp_00190900(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    int32_t v21 = i32(self + 0xC);
    call_at(i32(i32(v21) + 0x24), 0x190950, v21, b, c, frame.sp, frame.sp + 4, x0);
    int32_t v30 = i32(self + 8);
    call_at(i32(i32(v30) + 0x24), 0x19097C, v30, b + i32(frame.sp), c + i32(frame.sp + 4), frame.sp + 8, frame.sp + 0xC, x0);
    int32_t v46 = i32(frame.sp + 4);
    int32_t v47 = i32(frame.sp + 0xC);
    i32(d) = i32(frame.sp) + i32(frame.sp + 8);
    i32(e) = v46 + v47;
    call(f_001D8548, 0x1909A0);
    int32_t v53 = i32(self + 0x20);
    i32(v53 + 0x1BA0) = 0;
    return ret(v53);
}
DECOMP_PORT(00190900, 0)

static void decomp_001909D0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(self + 0xC);
    int32_t v14 = call_at(i32(i32(v8) + 0x20), 0x1909FC, v8, b);
    int32_t v17 = i32(self + 8);
    return ret(v14 + call_at(i32(i32(v17) + 0x20), 0x190A14, v17, b + v14));
}
DECOMP_PORT(001909D0, 0)

static void decomp_00190A30(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC));
}
DECOMP_PORT(00190A30, 0)

static void decomp_00190AA0(void) {
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0x34) * 0x24;
    i32(v7 + 0x3CE578) = i32(v7 + 0x3CE608);
    int32_t v16 = i32(self + 0x34) * 0x24;
    i32(v16 + 0x3CE57C) = i32(v16 + 0x3CE60C);
    int32_t v23 = i32(self + 0x34) * 0x24;
    i32(v23 + 0x3CE580) = i32(v23 + 0x3CE610);
    return ret(v23);
}
DECOMP_PORT(00190AA0, 0)

static void decomp_00190C30(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x10);
    return ret(call_at(i32(i32(v4) + 0x44), 0x190C4C, v4));
}
DECOMP_PORT(00190C30, 0)

static void decomp_00190C58(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 8);
    call_at(i32(i32(v7) + 0x3C), 0x190C80, v7, b);
    int32_t v16 = i32(self + 0xC);
    return ret(call_at(i32(i32(v16) + 0x3C), 0x190C94, v16, b));
}
DECOMP_PORT(00190C58, 0)

static void decomp_00190CA8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v16 = i32(self + 0x34) * 0x24;
    u64(v16 + 0x3CE578) = u64(v16 + 0x3CE608);
    u64(v16 + 0x3CE580) = u64(v16 + 0x3CE610);
    u64(v16 + 0x3CE588) = u64(v16 + 0x3CE618);
    u64(v16 + 0x3CE590) = u64(v16 + 0x3CE620);
    i32(v16 + 0x3CE598) = i32(v16 + 0x3CE628);
    i32(self + 0x30) = 1;
    i32(self + 0x24) = 1;
    i32(self + 0x2C) = 0;
    int32_t v25 = i32(self + 4);
    i32(0x3CE698) = 0;
    if (call(f_00203248, 0x190D48) != 0) {
        i32(v25 + 0xC) = 0;
        i32(0x482560) = 0;
        i32(v25 + 0x10) = 0;
    }
    int32_t v31 = i32(self + 8);
    int32_t v33 = i32(v31);
    i32(v25 + 8) = i32(v25 + 0x24);
    call_at(i32(v33 + 0x38), 0x190D78, v31, v33);
    int32_t v39 = i32(self + 0xC);
    call_at(i32(i32(v39) + 0x38), 0x190D8C, v39);
    call(f_00190A38, 0x190D98, self, 0);
    int32_t v52 = call(f_00190A30, 0x190DA0, self);
    call(f_00190A38, 0x190DAC, self, v52);
    int32_t v60 = call(f_001D61A8, 0x190DB4);
    i32(self + 0x3C) = 0;
    f32(self + 0x38) = -1000.0f;
    return ret_f(-1000.0f, v60);
}
DECOMP_PORT(00190CA8, kDiffFloatRet)

static void decomp_00190DD8(void) {
    Frame frame(0x40);
    int32_t v5 = i32(0x3CE564);
    int32_t i = 0;
    if (v5 > 0) {
        int32_t v10 = i * 4;
        for (;;) {
            int32_t v13 = i32(v10 + 0x3CE568);
            ++i;
            call_at(i32(i32(v13) + 0x58), 0x190E24, v13);
            v5 = i < i32(0x3CE564);
            v10 = i * 4;
            if (v5 == 0) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(00190DD8, kDiffNoResult)

static void decomp_00190E50(void) {
    Frame frame(0x40);
    int32_t v5 = i32(0x3CE564);
    int32_t i = 0;
    if (v5 > 0) {
        int32_t v10 = i * 4;
        for (;;) {
            int32_t v13 = i32(v10 + 0x3CE568);
            ++i;
            call_at(i32(i32(v13) + 0x58), 0x190E9C, v13);
            v5 = i < i32(0x3CE564);
            v10 = i * 4;
            if (v5 == 0) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(00190E50, 0)

static void decomp_00190EC8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v10;
    int32_t v15;
    int32_t v23;
    int32_t v27;
    v10 = 0;
    if (call(f_001BFA30, 0x190EDC) == 0) {
        if (i32(self + 4) == 0) {
            v23 = i32(self + 0x10);
        } else if (call(f_001766E8, 0x190EF8) == 0) {
            v23 = i32(self + 0x10);
        } else {
            v15 = i32(self + 4);
            call_at(i32(i32(v15) + 0x6C), 0x190F14, v15, 0);
            v23 = i32(self + 0x10);
        }
        v10 = 4;
        if (v23 != 0) {
            v27 = call_at(i32(i32(v23) + 0x1C), 0x190F30, v23);
            if ((u8(i32(self + 0x20) + 0x250) & 4) != 0) {
                v36 = call(f_00176768, 0x190F50);
                if (i32(v36 + 0x14) == 0x127) goto L190F6C;
            }
            v10 = v27;
            if (i32(0x44B098) == 0) return ret(v10);
L190F6C:
            v10 = v27 | 0x100;
        }
    }
    return ret(v10);
}
DECOMP_PORT(00190EC8, 0)

static void decomp_00190F88(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x20) = b;
    int32_t v9 = i32(self + 8);
    int32_t v10 = i32(b + 0x1DC);
    int32_t v11 = i32(v9);
    i32(self + 0x1C) = v10;
    call_at(i32(v11 + 0x10), 0x190FC0, v9, b, v10);
    int32_t v17 = i32(self + 0xC);
    return ret(call_at(i32(i32(v17) + 0x10), 0x190FD4, v17, b));
}
DECOMP_PORT(00190F88, 0)

static void decomp_00190FE8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 8);
    int32_t v10 = call_at(i32(i32(v6) + 0x18), 0x19100C, v6);
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 1;
    return ret(v10);
}
DECOMP_PORT(00190FE8, 0)

static void decomp_00191028(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v3 = i32(0x3CE564);
    i32(self) = 0x3FA4B0;
    i32(0x3CE564) = v3 + 1;
    i32(self + 0x40) = 1;
    i32(v3 * 4 + 0x3CE568) = self;
    i32(0x3CE698) = 0;
    i32(0x44B09C) = 0;
    int32_t v24 = call(f_00176768, 0x191094);
    int32_t v27 = i32(v24 + 0x34);
    i32(self + 8) = b;
    i32(self + 0xC) = c;
    i32(self + 4) = 0;
    i32(self + 0x28) = v27;
    i32(self + 0x34) = 0x10000;
    if (call(f_001D8538, 0x1910B4) == 0) call(f_001D6188, 0x1910C4);
    Num r49 = to_float(call(f_0032EC48, 0x1910CC)) * 0.001f;
    f32(0x3CE558) = r49;
    f32(0x3CE554) = max(r49 - 5.0f, 0.5f);
    return ret(self);
}
DECOMP_PORT(00191028, 0)

static void decomp_00191130(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    return ret(call_at(i32(i32(v4) + 0x64), 0x19114C, v4));
}
DECOMP_PORT(00191130, 0)

static void decomp_00191158(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    return ret(call_at(i32(i32(v4) + 0x60), 0x191174, v4));
}
DECOMP_PORT(00191158, 0)

static void decomp_00191180(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1C));
}
DECOMP_PORT(00191180, 0)

static void decomp_00191188(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x20));
}
DECOMP_PORT(00191188, 0)

static void decomp_00191190(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x18));
}
DECOMP_PORT(00191190, 0)

static void decomp_00191198(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    return ret(call_at(i32(i32(v4) + 0x50), 0x1911B4, v4));
}
DECOMP_PORT(00191198, 0)

static void decomp_001911C0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    return ret(call_at(i32(i32(v4) + 0x4C), 0x1911DC, v4));
}
DECOMP_PORT(001911C0, 0)

static void decomp_001911E8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    return ret(call_at(i32(i32(v4) + 0x48), 0x191204, v4));
}
DECOMP_PORT(001911E8, 0)

static void decomp_00191210(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    return ret(call_at(i32(i32(v4) + 0x44), 0x19122C, v4));
}
DECOMP_PORT(00191210, 0)

static void decomp_00191238(void) {
    // reads register 2 on entry: v1
    return ret_f(0.0f);
}
DECOMP_PORT(00191238, kDiffFloatRet)

static void decomp_00191248(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    return ret(call_at(i32(i32(v4) + 0x3C), 0x191264, v4));
}
DECOMP_PORT(00191248, 0)

static void decomp_00191270(void) {
    const int32_t self = arg(0);
    return ret((int32_t)((uint32_t)u16(i32(self + 8) + 4) >> 0xE) & 1);
}
DECOMP_PORT(00191270, 0)

static void decomp_00191288(void) {
    const int32_t self = arg(0);
    return ret((int32_t)((uint32_t)u16(i32(self + 8) + 4) >> 0xD) & 1);
}
DECOMP_PORT(00191288, 0)

static void decomp_001912A0(void) {
    const int32_t self = arg(0);
    return ret((int32_t)((uint32_t)u16(i32(self + 8) + 4) >> 0xC) & 1);
}
DECOMP_PORT(001912A0, 0)

static void decomp_001912B8(void) {
    const int32_t self = arg(0);
    return ret((int32_t)((uint32_t)u16(i32(self + 8) + 4) >> 0xF));
}
DECOMP_PORT(001912B8, 0)

static void decomp_001912C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    return ret(call_at(i32(i32(v4) + 0x28), 0x1912E4, v4));
}
DECOMP_PORT(001912C8, 0)

static void decomp_001912F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 4);
    call_at(i32(i32(v7) + 0x24), 0x191318, v7, b);
    int32_t v16 = i32(self + 8);
    int32_t v24 = (u16(v16 + 4) & 0xF0FF) | (((b + 1) & 0xF) * 0x100);
    i16(v16 + 4) = v24;
    return ret(v24);
}
DECOMP_PORT(001912F0, 0)

static void decomp_00191350(void) {
    const int32_t self = arg(0);
    return ret(((int32_t)((uint32_t)u16(i32(self + 8) + 4) >> 8) & 0xF) - 1);
}
DECOMP_PORT(00191350, 0)

static void decomp_00191368(void) {
    const int32_t self = arg(0);
    int32_t v9 = (int32_t)((uint32_t)u16(i32(self + 8) + 4) >> 4) & 0xF;
    int32_t v11 = (v9 * 0x10) | v9;
    return ret_f(max(0.0f, min(to_float(v11) / 255.0f, 1.0f)), v11);
}
DECOMP_PORT(00191368, kDiffFloatRet)

static void decomp_001913B0(void) {
    const int32_t self = arg(0);
    int32_t v7 = u8(i32(self + 8) + 4) & 0xF;
    int32_t v10 = (v7 * 0x10) | v7;
    return ret_f(max(0.0f, min(to_float(v10) / 255.0f, 1.0f)), v10);
}
DECOMP_PORT(001913B0, kDiffFloatRet)

static void decomp_001913F8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 8);
    return ret_f(max(0.0f, min(to_float(u8(v1 + 3)) / 255.0f, 1.0f)), v1);
}
DECOMP_PORT(001913F8, kDiffFloatRet)

static void decomp_00191438(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 8);
    return ret_f(max(0.0f, min(to_float(u8(v1 + 2)) / 255.0f, 1.0f)), v1);
}
DECOMP_PORT(00191438, kDiffFloatRet)

static void decomp_00191478(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 8);
    return ret_f(max(0.0f, min(to_float(u16(v1)) / 65535.0f, 1.0f)) * 6.0f + -3.0f, v1);
}
DECOMP_PORT(00191478, kDiffFloatRet)

static void decomp_001914D0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    return ret(call_at(i32(i32(v4) + 8), 0x1914EC, v4));
}
DECOMP_PORT(001914D0, 0)

static void decomp_001914F8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    return ret(call_at(i32(i32(v4) + 0x6C), 0x191514, v4));
}
DECOMP_PORT(001914F8, 0)

static void decomp_00191520(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 4);
    return ret(call_at(i32(i32(v4) + 0x68), 0x19153C, v4));
}
DECOMP_PORT(00191520, 0)

static void decomp_001918A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00184FE0, self, b);
}
DECOMP_PORT(001918A8, 0)

static void decomp_001918B0(void) {
    return ret_f(to_float(i32(0x482560)) * 0.016683351f, 0x480000);
}
DECOMP_PORT(001918B0, kDiffFloatRet | kDiffNoResult)

static void decomp_001918D0(void) {
    return ret(i32(kRaceTick) + 1 >= i32(0x482560));
}
DECOMP_PORT(001918D0, 0)

static void decomp_001918F0(void) {
    const int32_t self = arg(0);
    if (i32(self + 0x34) != 0) i32(self + 0x34) = 4;
    return ret(4);
}
DECOMP_PORT(001918F0, 0)

static void decomp_00191908(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x38) + 0x64);
}
DECOMP_PORT(00191908, 0)

static void decomp_00191918(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00191918, 0)

static void decomp_00191920(void) {
    return ret(0);
}
DECOMP_PORT(00191920, 0)

static void decomp_00191928(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00191928, 0)

static void decomp_00191930(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00191930, 0)

static void decomp_00191938(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00191938, 0)

static void decomp_00191940(void) {
    return ret(0);
}
DECOMP_PORT(00191940, 0)

static void decomp_00191948(void) {
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    // reads register 2 on entry: v2
    i32(e) = 0;
    i32(d) = 0;
    return;
}
DECOMP_PORT(00191948, 0)

static void decomp_00191958(void) {
    return ret(0);
}
DECOMP_PORT(00191958, 0)

static void decomp_00191960(void) {
    return ret(0);
}
DECOMP_PORT(00191960, 0)

static void decomp_00191968(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F3018;
    if ((b & 1) == 0) return ret(0x3F3018);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00191968, 0)

static void decomp_00191990(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F9AD8;
    if ((b & 1) == 0) return ret(0x3F9AD8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00191990, 0)

static void decomp_001919B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001919B8, 0)

static void decomp_001919C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001919C0, 0)

static void decomp_001919C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001919C8, 0)

static void decomp_001919D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001919D0, 0)

static void decomp_001919D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001919D8, 0)

static void decomp_001919E0(void) {
    return ret(0);
}
DECOMP_PORT(001919E0, 0)
