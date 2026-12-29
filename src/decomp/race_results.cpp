// Lap times, results and records of a race.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00109E08(void), f_00112538(void), f_00119488(void), f_0012DC30(void), f_0012E7D0(void), f_0012E870(void), f_0013D4B0(void);
void f_00176798(void), f_001AF3E8(void), f_001AF620(void), f_001AF718(void), f_001AF878(void), f_001AF948(void), f_001B0C50(void);
void f_001B0C88(void), f_001B0CA0(void), f_001B0CB8(void), f_001B0D80(void), f_001B0D90(void), f_001B0FC8(void), f_001B0FD8(void);
void f_001B1358(void), f_001B14E8(void), f_001B19F0(void), f_001B1A88(void), f_001BBA70(void), f_00200F70(void), f_00213238(void);
void f_002DD128(void), f_00331DF0(void), f_00331E48(void), f_00337160(void), f_003A5ECC(void), f_003A5FD0(void), f_003A6130(void);
void f_003A72D8(void), f_003A778C(void), f_003A7C70(void);
}

using namespace decomp_lang;

static void decomp_001B0018(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v140;
    int32_t v141;
    int32_t v146;
    int32_t v19;
    int32_t v149;
    int32_t v23;
    Num r156;
    int32_t v37;
    int32_t v55;
    int32_t v59;
    int32_t v61;
    uint64_t v63;
    uint64_t v64;
    uint64_t v65;
    uint64_t v68;
    uint64_t v69;
    uint64_t v70;
    int32_t v74;
    int32_t v82;
    int32_t v84;
    int32_t v90;
    int32_t v92;
    int32_t v93;
    int32_t v98;
    int32_t v99;
    int32_t v100;
    uint64_t v102;
    uint64_t v103;
    uint64_t v104;
    uint64_t v106;
    uint64_t v107;
    uint64_t v108;
    uint64_t v110;
    uint64_t v111;
    int32_t v121;
    int32_t v122;
    v19 = setup_fix(self + 0x990);
    i32(0x484948) = 1;
    v23 = call(f_0012E870, 0x1B0074, 0x20C, 0x3FC9D0 /* "CarLapTable" */);
    call(f_003A5FD0, 0x1B0088, v23, 0, 0x208);
    i32(0x483E88) = v23;
    i32(v23 + 0x208) = 0x82;
    v37 = call(f_0012E870, 0x1B00A4, 8, 0x3FC9E0 /* "RaceResultTable" */);
    i32(v37 + 4) = 0x82;
    i32(v37) = call(f_0012E7D0, 0x1B00BC, 0xE38, 0x3FC8F0 /* "record:RaceResults" */);
    call(f_001B1A88, 0x1B00C8, v37);
    i32(0x483E8C) = v37;
    v55 = 0xA3000;
    i32(0x4848D8) = call(f_001B1358, 0x1B00D4, self + 0xC);
    v59 = v19;
    if (((v19 | 0xA3000) & 7) == 0) {
        v61 = self + 0x2C;
        for (;;) {
            v68 = u64(v59 + 8);
            v69 = u64(v59 + 0x10);
            v70 = u64(v59 + 0x18);
            u64(v55) = u64(v59);
            u64(v55 + 8) = v68;
            u64(v55 + 0x10) = v69;
            u64(v55 + 0x18) = v70;
            v59 += 0x20;
            v55 += 0x20;
            if (v59 == setup_fix(self + 0x9D0)) break;
        }
    } else {
        v61 = self + 0x2C;
        for (;;) {
            v63 = u64(v59 + 8);
            v64 = u64(v59 + 0x10);
            v65 = u64(v59 + 0x18);
            u64(v55) = u64(v59);
            u64(v55 + 8) = v63;
            u64(v55 + 0x10) = v64;
            u64(v55 + 0x18) = v65;
            v59 += 0x20;
            v55 += 0x20;
            if (v59 == setup_fix(self + 0x9D0)) break;
        }
    }
    i32(v55) = i32(v59);
    i32(0xA6C44) = 0;
    v74 = 0;
    if (i32(setup_fix(self + 0x98C)) > 0) {
        for (;;) {
            v82 = v74 * 0x78;
            v84 = i32(v61 + v82);
            if (call(f_002DD128, 0x1B01D8, v84, v19) == 0) break;
            v90 = v82 + self;
            v92 = v82 + 0xA3044;
            v93 = v90 + 0x2C;
            if (((v93 | v92) & 7) == 0) {
                v98 = v74 * 4;
                v99 = v84 ^ 0x50;
                v100 = v74 + 1;
                for (;;) {
                    v106 = u64(v93 + 8);
                    v107 = u64(v93 + 0x10);
                    v108 = u64(v93 + 0x18);
                    u64(v92) = u64(v93);
                    u64(v92 + 8) = v106;
                    u64(v92 + 0x10) = v107;
                    u64(v92 + 0x18) = v108;
                    v93 += 0x20;
                    v92 += 0x20;
                    if (v93 == v90 + 0x8C) break;
                }
            } else {
                v98 = v74 * 4;
                v99 = v84 ^ 0x50;
                v100 = v74 + 1;
                for (;;) {
                    v102 = u64(v93 + 8);
                    v103 = u64(v93 + 0x10);
                    v104 = u64(v93 + 0x18);
                    u64(v92) = u64(v93);
                    u64(v92 + 8) = v102;
                    u64(v92 + 0x10) = v103;
                    u64(v92 + 0x18) = v104;
                    v93 += 0x20;
                    v92 += 0x20;
                    if (v93 == v90 + 0x8C) break;
                }
            }
            v110 = u64(v93 + 8);
            v111 = u64(v93 + 0x10);
            u64(v92) = u64(v93);
            u64(v92 + 8) = v110;
            u64(v92 + 0x10) = v111;
            i32(v98 + 0xA7400) = v74;
            i32(0xA6C44) = i32(0xA6C44) + 1;
            if (v99 == 0) {
                v121 = i32(0x483E88) + v98;
                v122 = call(f_0012E870, 0x1B0310, 8, 0x3FC908 /* "LapResultTable" */);
                i32(v122 + 4) = 0x1F5;
                i32(v122) = call(f_0012E7D0, 0x1B0328, 0xFA8, 0x3FC908 /* "LapResultTable" */);
                call(f_001B19F0, 0x1B0334, v122);
                i32(v121) = v122;
            }
            v74 = v100;
            if (v74 >= i32(setup_fix(self + 0x98C))) break;
        }
    }
    v140 = i32(0xA6C44);
    v141 = v140;
    if (v140 > 0) {
        v146 = (0 - v141) & 3;
        v149 = 0xA7800;
        if (v146 != 0) {
            if (v146 < 3) {
                if (v146 >= 2) {
                    f32(v149) = -1.0f;
                } else {
                    f32(0xA7800) = -1.0f;
                    --v141;
                    f32(v149 + 4) = 1.0f;
                    v149 += 8;
                    f32(v149) = -1.0f;
                }
                --v141;
                f32(v149 + 4) = 1.0f;
                v149 += 8;
            }
            f32(v149) = -1.0f;
            --v141;
            f32(v149 + 4) = 1.0f;
            v149 += 8;
            if (v141 == 0) goto L1B03F4;
        }
        for (;;) {
            f32(v149) = -1.0f;
            v141 -= 4;
            f32(v149 + 4) = 1.0f;
            f32(v149 + 8) = -1.0f;
            f32(v149 + 0xC) = 1.0f;
            f32(v149 + 0x10) = -1.0f;
            f32(v149 + 0x14) = 1.0f;
            f32(v149 + 0x18) = -1.0f;
            f32(v149 + 0x1C) = 1.0f;
            v149 += 0x20;
            if (v141 == 0) break;
        }
    }
L1B03F4:
    i32(0x48493C) = 0;
    r156 = call_f(f_00112538, 0x1B0400);
    i32(0x484930) = -1;
    f32(0x484934) = r156;
    call(f_003A5FD0, 0x1B042C, 0x484950, 0, 0x10);
    call(f_003A5FD0, 0x1B043C, 0x484960, 0, 0x10);
    call(f_003A5FD0, 0x1B044C, 0x484970, 0, 0x10);
    return ret(call(f_003A5FD0, 0x1B045C, 0x484980, 0, 0x10));
}
DECOMP_PORT(001B0018, kDiffNoResult)

static void decomp_001B0490(void) {
    return tail(f_00331DF0, 0x3FC9F0 /* "RecordProcessState unsupported" */);
}
DECOMP_PORT(001B0490, kDiffNoResult)

static void decomp_001B04A0(void) {
    Frame frame(0xD0);
    int32_t v22;
    Num r102;
    int32_t v113;
    int32_t mode_state = call(f_00176798, 0x1B04D4);
    int32_t v18 = mode_state != 2;
    if (v18 != 0) {
        v22 = i32(0xA6C44);
    } else {
        call(f_001AF718, 0x1B04F0);
        v22 = i32(0xA6C44);
    }
    int32_t i = 0;
    if (v22 > 0) {
        for (;;) {
            int32_t v33 = i32(i32(0x483E8C)) + i * 0x1C;
            if ((u16(v33 + 0xE) & 1) != 0) {
                int32_t v38 = call(f_00213238, 0x1B0538, i);
                if (i32(v38) != 0) i16(v33 + 0xE) = u16(v33 + 0xE) | 2;
            }
            ++i;
            if (i >= i32(0xA6C44)) break;
        }
    }
    int32_t j = 0;
    if (i32(i32(0x483E88) + 0x208) > 0) {
        int32_t v54 = i32(0x483E88);
        for (;;) {
            int32_t v57 = i32(v54 + j * 4);
            int32_t v58 = i32(0x4848D8);
            if (v57 != 0) {
                call(f_001B0C88, 0x1B05B0, v58, i32(v57), i32(v57 + 4));
                v54 = i32(0x483E88);
            }
            ++j;
            int32_t v65 = j < i32(v54 + 0x208);
            v54 = i32(0x483E88);
            if (v65 == 0) break;
        }
    }
    if (v18 == 0) {
        int32_t v69 = i32(0x483E8C);
        call(f_001B0CA0, 0x1B05EC, i32(0x4848D8), i32(v69), i32(v69 + 4));
    }
    if (mode_state == 1) {
        int32_t k = 0;
        if (i32(0xA6C44) > 0) {
            for (;;) {
                int32_t v84 = k * 8;
                if (v84 != (int32_t)0xFFF587FCu) f32(v84 + 0xA7804) = -1.0f;
                int32_t v95 = i32(i32(0x483E8C)) + k * 0x1C;
                if ((u16(v95 + 0xE) & 1) == 0) {
                    r102 = 86400.0f;
                } else {
                    if (v84 != (int32_t)0xFFF587FCu) f32(v84 + 0xA7804) = f32(0x484934) / f32(v95 + 8);
                    r102 = f32(v95 + 8);
                }
                ++k;
                int32_t v109 = k < i32(0xA6C44);
                f32(v84 + 0xA7800) = r102;
                if (v109 == 0) break;
            }
        }
    }
    if (mode_state != 1) {
        v113 = 0x1AF7A0;
    } else {
        v113 = 0x1B17E8;
    }
    call(f_003A6130, 0x1B06D8, 0xA7400, i32(0xA6C44), 4, v113);
    int32_t v122 = 0;
    if (i32(0xA6C44) > 0) {
        for (;;) {
            int32_t v128 = i32(v122 * 4 + 0xA7400);
            int32_t v131 = v122 + 1;
            v122 = v131;
            int32_t v137 = v122 < i32(0xA6C44);
            i16(i32(i32(0x483E8C)) + v128 * 0x1C + 0xC) = v131;
            if (v137 == 0) break;
        }
    }
    call(f_001AF878, 0x1B0730);
    int32_t v142 = call(f_0013D4B0, 0x1B0738);
    call(f_001AF3E8, 0x1B0740, v142);
    if (v18 == 0) {
        int32_t v151 = i32(0x483E8C);
        call(f_001B0CB8, 0x1B0760, i32(0x4848D8), i32(v151), i32(v151 + 4));
    }
    call(f_001AF620, 0x1B0768, mode_state);
    int32_t v162 = 1;
    if (mode_state == 1) {
        v162 = i32(0xA6C44);
        int32_t m = 0;
        if (v162 > 0) {
            int32_t v168 = 0xA7400;
            int32_t v169 = i32(0xA7400);
            for (;;) {
                v168 += 4;
                Num r174 = call_f(f_001B14E8, 0x1B07A8, v169, 0);
                int32_t v175 = m;
                ++m;
                call(f_001BBA70, 0x1B07BC, v169, v175, r174);
                v162 = m < i32(0xA6C44);
                if (v162 == 0) break;
                v169 = i32(v168);
            }
        }
    }
    return ret(v162);
}
DECOMP_PORT(001B04A0, kDiffNoResult)

static void decomp_001B07F8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    int32_t v64;
    int32_t v42;
    int32_t v23;
    int32_t v28;
    int32_t v29;
    if (i32(0x48493C) != 0) return ret(0x480000);
    v23 = i32(i32(0x483E88) + self * 4);
    if (v23 != 0) {
        v28 = i32(v23) + b * 8;
        v29 = u16(v28 + 6);
        if ((v29 & 1) != 0) {
            if (d == 0) goto L1B08EC;
            if ((v29 & 4) != 0) {
                call(f_00331E48, 0x1B0884, 0x3FC948 /* "record.cpp: double_official_result_bug...data to follow" */, b, c, d, x0);
                i32(0x484938) = 1;
            }
        }
        f32(v28) = x0;
        v42 = u16(v28 + 6) | 1;
        i16(v28 + 4) = c;
        i16(v28 + 6) = v42;
        if (d != 0) i16(v28 + 6) = v42 | 4;
        if (i32(self * 0x78 + 0xA3044) == 0x50) i16(v28 + 6) = u16(v28 + 6) | 2;
    }
L1B08EC:
    v64 = i32(i32(0x483E8C)) + self * 0x1C;
    if (0.0f < x0) f32(v64 + 8) = min(x0, f32(v64 + 8));
    i16(v64 + 0x18) = u16(v64 + 0x18) + 1;
    f32(v64) = f32(v64) + x0;
    return tail(frame, f_00200F70, self, c, x0);
}
DECOMP_PORT(001B07F8, kDiffNoResult)

static void decomp_001B0988(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v2;
    int32_t v36;
    Num r37;
    Num r43;
    int32_t v24;
    int32_t v25;
    v2 = 0x480000;
    if (i32(0x48493C) == 0) {
        v24 = i32(i32(0x483E8C)) + self * 0x1C;
        v25 = u16(v24 + 0xE);
        if ((v25 & 1) == 0) {
            v2 = -100;
        } else {
            if (d == 0) {
                v2 = -100;
                return ret(v2);
            }
            if ((v25 & 4) != 0) {
                call(f_00331E48, 0x1B09FC, 0x3FC948 /* "record.cpp: double_official_result_bug...data to follow" */, 0x480000, c, d);
                i32(0x484938) = 1;
            }
            v2 = -100;
        }
        v36 = i16(v24 + 0x18);
        i16(v24 + 0x14) = c;
        i16(v24 + 0x16) = b;
        i16(v24 + 0xC) = v2;
        if (v36 > 0) {
            r37 = f32(v24);
            if (1.0f < r37) {
                r43 = to_float(v36);
                f32(v24 + 4) = f32(0x484934) * r43 / r37 * (r43 / to_float(i32(0x484930)));
                goto L1B0A8C;
            }
        }
        f32(v24 + 4) = -1.0f;
L1B0A8C:
        v2 = u16(v24 + 0xE) | 1;
        i16(v24 + 0xE) = v2;
        if (d != 0) {
            v2 |= 4;
            i16(v24 + 0xE) = v2;
        }
    }
    return ret(v2);
}
DECOMP_PORT(001B0988, 0)

static void decomp_001B0AC8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v5
    if (self == 0) return;
    return tail(f_001B0C50, self, 3);
}
DECOMP_PORT(001B0AC8, 0)

static void decomp_001B0AE0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v65;
    int32_t v80;
    int32_t v18;
    int32_t v83;
    int32_t v22;
    int32_t v33;
    int32_t v34;
    int32_t v43;
    int32_t v48;
    int32_t v59;
    int32_t v60;
    v18 = i32(0x484940) + b * 0x340;
    v22 = call(f_00119488, 0x1B0B28);
    v33 = b * 4 + 0x484998;
    v34 = i32(v33);
    i32(self) = v18 + v22 * 0x31C + 0x24;
    v43 = call(f_00109E08, 0x1B0B68, quotient(modulo(v34, 0x3E8), 0xA));
    v48 = i32(v33);
    if (call(f_003A72D8, 0x1B0B84, v18, v43) == 0) {
        v59 = i32(0x483E70);
        if (i32(v18 + 0x20) != modulo(v48, 0xA)) goto L1B0BC4;
        v60 = i32(self);
        if (i32(v60) == 0x31C) {
            v65 = self;
            if (i32(v60 + 4) == 9) return ret(v65);
        }
    }
    v59 = i32(0x483E70);
L1B0BC4:
    if (v59 == 0) {
        i32(0x483E70) = 1;
        call(f_00331E48, 0x1B0BE4, 0x3FCC08, 0x3FCC10 /* "RecordMgr: resetting records, version change" */);
    }
    call(f_003A778C, 0x1B0BF0, v18, v43);
    v80 = call(f_0013D4B0, 0x1B0BF8);
    v83 = i32(self);
    i32(v18 + 0x20) = v80;
    call(f_003A5FD0, 0x1B0C10, v83, 0, 0x31C);
    i32(v83 + 4) = 9;
    i32(v83) = 0x31C;
    v65 = self;
    return ret(v65);
}
DECOMP_PORT(001B0AE0, 0)

static void decomp_001B0C50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v6
    i32(self) = 0;
    if ((b & 1) == 0) return;
    return tail(f_0012DC30, self);
}
DECOMP_PORT(001B0C50, 0)

static void decomp_001B0C70(void) {
    const int32_t self = arg(0);
    return tail(f_003A5FD0, i32(self) + 8, 0, 0x314);
}
DECOMP_PORT(001B0C70, 0)

static void decomp_001B0C88(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_001B0D90, b, c, i32(self) + 0x120, 0xA);
}
DECOMP_PORT(001B0C88, kDiffNoResult)

static void decomp_001B0CA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_001B0FD8, b, c, i32(self) + 8, 0xA);
}
DECOMP_PORT(001B0CA0, kDiffNoResult)

static void decomp_001B0CB8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v1 = i32(self);
    return tail(f_001AF948, b, c, v1 + 0x238, 5, v1 + 0x2D8);
}
DECOMP_PORT(001B0CB8, kDiffNoResult)

static void decomp_001B0CD8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(0x3C4190);
    if ((v1 & 1) != 0) {
        int32_t v5 = (v1 & 8) != 0;
        if (v5 != 0) return tail(f_00331E48, 0x3FCC48 /* "record: not recording top5/top10/wins (fast hacks are on)" */, b, v5);
    }
    int32_t v14 = i32(self);
    int32_t v16 = i32(0xA3028);
    if (b < 0xB) {
        int32_t v19 = v14 + v16 * 4 + 0x304;
        i32(v19) = i32(v19) + 1;
    }
    if (b < 6) {
        int32_t v25 = v14 + v16 * 4 + 0x2F0;
        i32(v25) = i32(v25) + 1;
    }
    if (b != 1) return ret(1);
    int32_t v31 = v14 + v16 * 4 + 0x2DC;
    int32_t v32 = i32(v31);
    i32(v31) = v32 + 1;
    return ret(v32 + 1);
}
DECOMP_PORT(001B0CD8, kDiffNoResult)

static void decomp_001B0D80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_003A5ECC, self, self + 0x1C, b * 0x1C);
}
DECOMP_PORT(001B0D80, kDiffNoResult)

static void decomp_001B0D90(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v4;
    int32_t v82;
    int32_t v19;
    int32_t i;
    int32_t v87;
    int32_t v90;
    int32_t v93;
    int32_t v32;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v103;
    int32_t v48;
    Num r112;
    int32_t v55;
    v4 = i32(0x3C4190);
    v19 = v4 & 1;
    if (v19 != 0) {
        v19 = v4 & 8;
        if (v19 != 0) {
            v19 = call(f_00331E48, 0x1B0F98, 0x3FCC88 /* "record: not recording high score (fast hacks are on)" */, b, c, d);
            return ret(v19);
        }
    }
    v32 = 0;
    v33 = 0;
    if (b > 0) {
        v19 = v33 * 8;
        for (;;) {
            v34 = self + v19;
            v35 = u16(v34 + 6);
            if ((v35 & 1) == 0) {
                v39 = v33 + 1;
            } else {
                v39 = v33 + 1;
                if ((v35 & 0xA) == 2) {
                    v40 = d - 1;
                    v41 = 0;
                    for (;;) {
                        if (v41 >= d) break;
                        v48 = v41 * 0x1C + c;
                        if (u16(v48 + 0x12) == 0) {
                            ++v41;
                        } else {
                            if (f32(v48 + 0x18) < f32(v34)) {
                                v40 = v41 - 1;
                                break;
                            }
                            ++v41;
                        }
                    }
                    v33 = v39;
                    if (v40 < 0) goto L1B0F7C;
                    v55 = v40;
                    if (v32 == 0) {
                        call(f_00337160, 0x1B0E88, frame.sp);
                        v32 = ((((int32_t)((uint32_t)u16(frame.sp) % (uint32_t)0x64) * 0x20) | (u16(frame.sp + 4) & 0x1F)) * 0x10) | (u16(frame.sp + 2) & 0xF);
                        v55 = v40;
                    }
                    call(f_001B0D80, 0x1B0EC4, c, v55);
                    v82 = v40 * 0x1C + c;
                    i = 0;
                    if (i32(i32(0x483E88) + 0x208) <= 0) {
                        v93 = 0;
                    } else {
                        v87 = i32(0x483E88);
                        for (;;) {
                            v90 = i32(v87 + i * 4);
                            if (v90 != 0) {
                                v93 = i;
                                if (i32(v90) == self) break;
                            }
                            ++i;
                            v87 = i32(0x483E88);
                            if (i >= i32(i32(0x483E88) + 0x208)) {
                                v93 = 0;
                                break;
                            }
                        }
                    }
                    v103 = v93 * 0x78;
                    call(f_003A7C70, 0x1B0F58, v82, v103 + 0xA3048, 0x12);
                    i8(v82 + 0x11) = 0;
                    r112 = f32(v34);
                    i16(v82 + 0x14) = u16(v103 + 0xA30AC);
                    f32(v82 + 0x18) = r112;
                    i16(v82 + 0x12) = v32;
                }
            }
            v33 = v39;
L1B0F7C:
            v19 = v33 * 8;
            if (v33 >= b) break;
        }
    }
    return ret(v19);
}
DECOMP_PORT(001B0D90, kDiffNoResult)

static void decomp_001B0FC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_003A5ECC, self, self + 0x1C, b * 0x1C);
}
DECOMP_PORT(001B0FC8, kDiffNoResult)

static void decomp_001B0FD8(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v4;
    int32_t v86;
    int32_t v28;
    int32_t v33;
    int32_t v34;
    int32_t v38;
    int32_t v39;
    Num r104;
    int32_t v43;
    int32_t v44;
    int32_t v45;
    int32_t v50;
    int32_t v51;
    int32_t v58;
    int32_t v59;
    v4 = i32(0x3C4190);
    i32(frame.sp + 0x20) = b;
    if ((v4 & 1) != 0 && (v4 & 8) != 0) {
        v28 = call(f_00331E48, 0x1B1194, 0x3FCC88 /* "record: not recording high score (fast hacks are on)" */, b, c, d);
    } else {
        v28 = i32(frame.sp + 0x20);
        v33 = 0;
        v34 = 0;
        if (v28 > 0) {
            v28 = v34 * 0x1C;
            for (;;) {
                v38 = v28 + self;
                v39 = u16(v38 + 0xE);
                if ((v39 & 1) == 0) {
                    v43 = v34 + 1;
                } else {
                    v43 = v34 + 1;
                    if ((v39 & 0xA) == 2) {
                        v44 = d - 1;
                        v45 = 0;
                        for (;;) {
                            v50 = v45 * 0x1C;
                            if (v45 >= d) break;
                            v51 = v50 + c;
                            if (u16(v51 + 0x12) == 0) {
                                ++v45;
                            } else {
                                if (f32(v38 + 4) < f32(v51 + 0x18)) {
                                    v44 = v45 - 1;
                                    break;
                                }
                                ++v45;
                            }
                        }
                        v58 = i32(frame.sp + 0x20);
                        if (v44 < 0) goto L1B1174;
                        v59 = v44;
                        if (v33 == 0) {
                            call(f_00337160, 0x1B10D4, frame.sp);
                            v33 = ((((int32_t)((uint32_t)u16(frame.sp) % (uint32_t)0x64) * 0x20) | (u16(frame.sp + 4) & 0x1F)) * 0x10) | (u16(frame.sp + 2) & 0xF);
                            v59 = v44;
                        }
                        call(f_001B0FC8, 0x1B1110, c, v59);
                        v86 = v44 * 0x1C + c;
                        call(f_003A7C70, 0x1B1150, v86, (((v38 - self) * (int32_t)0xB6DB6DB7u) >> 2) * 0x78 + 0xA3048, 0x12);
                        i8(v86 + 0x11) = 0;
                        r104 = f32(v38 + 4);
                        i16(v86 + 0x14) = u16((((v38 - self) * (int32_t)0xB6DB6DB7u) >> 2) * 0x78 + 0xA30AC);
                        f32(v86 + 0x18) = r104;
                        i16(v86 + 0x12) = v33;
                    }
                }
                v58 = i32(frame.sp + 0x20);
L1B1174:
                v34 = v43;
                v28 = v34 * 0x1C;
                if (v34 >= v58) break;
            }
        }
    }
    return ret(v28);
}
DECOMP_PORT(001B0FD8, kDiffNoResult)
