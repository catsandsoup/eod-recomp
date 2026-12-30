// The developers' console: typed commands and named values.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "visual_car_list.h"

extern "C" {
void f_00119290(void), f_0012DB48(void), f_0015FFF0(void), f_00175468(void), f_00175A68(void), f_0020EEC0(void), f_0020F168(void);
void f_0021E090(void), f_0021E3F0(void), f_0021E588(void), f_0021E900(void), f_0021EA98(void), f_0021F190(void), f_002A0F40(void);
void f_002A0F88(void), f_002A0FB0(void), f_002A1108(void), f_003319A0(void), f_00331E48(void), f_00333630(void), f_00335CD8(void);
void f_00335CE0(void), f_00335CE8(void), f_00335CF0(void), f_00337718(void), f_0033C4F8(void), f_0033EC78(void), f_0034D5C0(void);
void f_0034FC78(void), f_003A30D0(void), f_003A3CC8(void), f_003A4D58(void), f_003A4D78(void), f_003A5FD0(void), f_003A7068(void);
void f_003A70E0(void), f_003A72D8(void), f_003A738C(void), f_003A7648(void), f_003A778C(void), f_003A78A0(void), f_003A79D8(void);
void f_003A7C70(void), f_003A9110(void);
}

using namespace decomp_lang;

static void decomp_0021DF40(void) {
    Frame frame(0x60);
    int32_t v8 = call(f_00335CF0, 0x21DF60);
    eod_visual_car_reset();
    i32(0x3D1CE0) = 1;
    i32(frame.sp + 0x20) = 1;
    i32(0x3D1CE8) = v8;
    i32(frame.sp + 0x24) = 0x21ED30;
    call(f_0021F190, 0x21DF90, frame.sp, 0x4076D0 /* "echo" */);
    call(f_0021E090, 0x21DF98, frame.sp);
    i32(frame.sp + 0x20) = 1;
    i32(frame.sp + 0x24) = 0x21ED38;
    call(f_0021F190, 0x21DFB8, frame.sp, 0x4076D8 /* "quit" */);
    call(f_0021E090, 0x21DFC0, frame.sp);
    i32(frame.sp + 0x20) = 1;
    i32(frame.sp + 0x24) = 0x21ED10;
    call(f_0021F190, 0x21DFE0, frame.sp, 0x4076E0 /* "log" */);
    call(f_0021E090, 0x21DFE8, frame.sp);
    i32(frame.sp + 0x20) = 1;
    i32(frame.sp + 0x24) = 0x21ED20;
    call(f_0021F190, 0x21E008, frame.sp, 0x4076E8 /* "help" */);
    call(f_0021E090, 0x21E010, frame.sp);
    i32(frame.sp + 0x20) = 1;
    i32(frame.sp + 0x24) = 0x21ED40;
    call(f_0021F190, 0x21E030, frame.sp, 0x4076F0 /* "dump_mem" */);
    call(f_0021E090, 0x21E038, frame.sp);
    i32(frame.sp + 0x20) = 1;
    i32(frame.sp + 0x24) = 0x21ED20;
    call(f_0021F190, 0x21E050, frame.sp, 0x407700);
    return ret(call(f_0021E090, 0x21E058, frame.sp));
}
DECOMP_PORT(0021DF40, kDiffNoResult)

static void decomp_0021E070(void) {
    eod_visual_car_reset();
    i32(0x3D1CE0) = 0;
    return tail(f_00335CD8);
}
DECOMP_PORT(0021E070, kDiffNoResult)

static void decomp_0021E090(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v31;
    int32_t i = 0;
    call(f_00335CE8, 0x21E0DC);
    int32_t v23 = i32(0x3D1CE4);
    if (v23 > 0) {
        int32_t v24 = 0x490000;
        for (;;) {
            i32(frame.sp) = v24;
            v31 = i * 0x2C + v24 + 0x6330;
            int32_t v33 = call(f_003A7648, 0x21E10C, v31, self);
            v24 = i32(frame.sp);
            if (v33 != 0) {
                int32_t v37 = i32(0x3D1CE4);
                if (v33 <= 0) {
                    ++i;
                    if (i < v37) continue;
                }
                v23 = i32(0x3D1CE4);
                break;
            }
            uint64_t v44 = u64(self + 8);
            uint64_t v45 = u64(self + 0x10);
            uint64_t v46 = u64(self + 0x18);
            u64(v31) = u64(self);
            u64(v31 + 8) = v44;
            u64(v31 + 0x10) = v45;
            u64(v31 + 0x18) = v46;
            int32_t v48 = i32(self + 0x28);
            u64(v31 + 0x20) = u64(self + 0x20);
            i32(v31 + 0x28) = v48;
            return ret(call(f_00335CE0, 0x21E3BC));
        }
    }
    int32_t v65 = i32(0x3D1CE4);
    if (v23 == 0) {
        int32_t v66 = 0;
        if (i < 0) {
            for (;;) {
                int32_t v72 = v66 * 0x2C;
                --v66;
                u64(v72 + 0x496330) = u64(v72 + 0x496304);
                u64(v72 + 0x496338) = u64(v72 + 0x49630C);
                u64(v72 + 0x496340) = u64(v72 + 0x496314);
                u64(v72 + 0x496348) = u64(v72 + 0x49631C);
                u64(v72 + 0x496350) = u64(v72 + 0x496324);
                i32(v72 + 0x496358) = i32(v72 + 0x49632C);
                if (i >= v66) break;
            }
        }
        int32_t v87 = i * 0x2C;
        int32_t v88 = i32(0x3D1CE4);
        uint64_t v92 = u64(self + 8);
        uint64_t v93 = u64(self + 0x10);
        uint64_t v94 = u64(self + 0x18);
        u64(v87 + 0x496330) = u64(self);
        u64(v87 + 0x496338) = v92;
        u64(v87 + 0x496340) = v93;
        u64(v87 + 0x496348) = v94;
        int32_t v96 = i32(self + 0x28);
        u64(v87 + 0x496350) = u64(self + 0x20);
        i32(v87 + 0x496358) = v96;
        i32(0x3D1CE4) = v88 + 1;
        v65 = i32(0x3D1CE4);
    }
    int32_t v97 = 1;
    int32_t v99 = 0x490000;
    if (1 < v65) {
        for (;;) {
            int32_t v109 = v97 * 0x2C + 0x496304;
            int32_t v111 = v109;
            int32_t v112 = v97 * 0x2C + 0x496330;
            int32_t v113 = v97 + 1;
            int32_t v114 = v97 - 1;
            for (;;) {
                int32_t v115 = i8(v109);
                i32(frame.sp) = v99;
                int32_t v116 = call(f_003A9110, 0x21E298, v115);
                int32_t v121 = call(f_003A9110, 0x21E2A4, i8(v112));
                v99 = i32(frame.sp);
                if (v116 != v121 || i8(v109) == 0) {
                    int32_t v126 = v99 + 0x6330;
                    int32_t v131 = v109 - v111;
                    int32_t v133 = v114 * 0x2C + v126 + 0x28;
                    if (i32(v133) < v131 + 1) i32(v133) = v131 + 1;
                    int32_t v139 = v97 * 0x2C + v126 + 0x28;
                    if (i32(v139) < v131 + 1) i32(v139) = v131 + 1;
                    v97 = v113;
                    if (v97 < i32(0x3D1CE4)) break;
                    return tail(frame, f_00335CE0);
                }
                ++v109;
                ++v112;
            }
        }
    }
    return tail(frame, f_00335CE0);
}
DECOMP_PORT(0021E090, kDiffNoResult)

static void decomp_0021E3F0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    int32_t v54;
    int32_t v15;
    int32_t v10 = i32(self + 0x20);
    if (v10 == 4) {
        uint64_t v107 = call_wide(f_003A3CC8, 0x21E540, Num(f32(i32(self + 0x24))));
        return tail(frame, f_0015FFF0, kKeep, self, v107);
    }
    if (v10 >= 5) {
        if (v10 == 5) {
            uint64_t v71 = call_wide(f_003A3CC8, 0x21E464, Num(f32(i32(self + 0x24))));
            uint64_t v77 = call_wide(f_003A3CC8, 0x21E474, Num(f32(i32(self + 0x24) + 4)));
            uint64_t v83 = call_wide(f_003A3CC8, 0x21E484, Num(f32(i32(self + 0x24) + 8)));
            return tail(frame, f_0015FFF0, kKeep, self, v71, v77, v83);
        }
        v15 = self;
        if (v10 == 6) {
            if (i32(i32(self + 0x24)) == 0) {
                v54 = 0x407740 /* "false" */;
            } else {
                v54 = 0x407738 /* "true" */;
            }
            return tail(frame, f_0015FFF0, kKeep, self, v54, d, e, f, g, h);
        }
    } else {
        v15 = self;
        if (v10 == 3) return tail(frame, f_0015FFF0, kKeep, v15, i32(i32(self + 0x24)), d, e, f, g, h);
    }
    return tail(frame, f_0015FFF0, kKeep, v15, c, d, e, f, g, h);
}
DECOMP_PORT(0021E3F0, kDiffNoResult)

static void decomp_0021E588(void) {
    Frame frame(0x190);
    const int32_t self = arg(0);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    int32_t v132;
    int32_t v136;
    uint64_t v138;
    int32_t v142;
    int32_t v147;
    int32_t v30;
    int32_t v31;
    int32_t v160;
    int32_t v33;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v42;
    int32_t v44;
    int32_t i;
    int32_t v53;
    int32_t v57;
    int32_t v61;
    int32_t v65;
    int32_t v70;
    int32_t v94;
    int32_t v103;
    int32_t v107;
    int32_t v109;
    call(f_0015FFF0, 0x21E5C0, kKeep, 7, self, d, e, f, g, h);
    call(f_003A778C, 0x21E5CC, frame.sp, self);
    v30 = 0x4076C0;
    v31 = u8(frame.sp);
    v33 = frame.sp;
    if (i8(frame.sp) == 0x20) {
        for (;;) {
            ++v33;
            v31 = u8(v33);
            if (i8(v33) != 0x20) break;
        }
    }
    v37 = i32(0x3D1CE4);
    if (v31 != 0) {
        v38 = i8(v33 + 1);
        v30 = v33 + 1;
        v39 = u8(v33 + 1);
        if (v38 != 0) {
            v42 = v39;
            if (v38 != 0x20) {
                ++v30;
                for (;;) {
                    v44 = i8(v30);
                    v42 = u8(v30);
                    if (v44 == 0) goto L21E69C;
                    if (v44 == 0x20) break;
                    ++v30;
                }
            }
            v37 = i32(0x3D1CE4);
            if (v42 == 0) goto L21E6A0;
            i8(v30) = 0;
            for (;;) {
                ++v30;
                if (i8(v30) != 0x20) break;
            }
L21E69C:
            v37 = i32(0x3D1CE4);
        }
    }
L21E6A0:
    i = 0;
    if (v37 > 0) {
        for (;;) {
            v53 = i * 0x2C;
            v57 = call(f_003A72D8, 0x21E6C8, v53 + 0x496330, v33);
            v61 = i32(0x3D1CE4);
            if (v57 == 0) {
                if (v53 == (int32_t)0xFFB69CD0u) break;
                v65 = i32(v53 + 0x496350);
                if ((uint32_t)(v65 - 1) < (uint32_t)2) {
                    if (v65 != 2) {
                        v147 = call_at(i32(v53 + 0x496354), 0x21E8BC, v30);
                        return ret(v147);
                    }
                    v147 = i32(0x3D1DFC);
                    if (v147 != 0 && v147 != v65) return ret(v147);
                    i32(0x3D1DFC) = 3;
                    i32(0x496468) = 0;
                    v147 = call(f_003A778C, 0x21E8A4, 0x496368, v30);
                    v160 = i32(v53 + 0x496354);
                    i32(0x3D1DFC) = v65;
                    i32(0x496468) = v160;
                    return ret(v147);
                }
                v70 = i8(v30);
                if (v70 != 0) {
                    if (v65 == 4) {
                        v138 = call_wide(f_003A4D58, 0x21E804, v30);
                        v142 = i32(v53 + 0x496354);
                        f32(v142) = call_f(f_003A30D0, 0x21E810, v138);
                    } else {
                        if (v65 >= 5) {
                            if (v65 == 5) {
                                v109 = i32(v53 + 0x496354);
                                if (call(f_003A70E0, 0x21E768, v30, 0x407778 /* "%f,%f,%f" */, frame.sp + 0x110, frame.sp + 0x114, frame.sp + 0x118) != 3) {
                                    call(f_0015FFF0, 0x21E780, kKeep, v30);
                                    v132 = i32(v109 + 8);
                                    u64(frame.sp + 0x110) = u64(v109);
                                    i32(frame.sp + 0x118) = v132;
                                }
                                u64(frame.sp + 0x100) = u64(frame.sp + 0x110);
                                i32(frame.sp + 0x108) = i32(frame.sp + 0x118);
                                v136 = i32(frame.sp + 0x108);
                                u64(v109) = u64(frame.sp + 0x100);
                                i32(v109 + 8) = v136;
                            } else {
                                if (v65 == 6) {
                                    v103 = 0;
                                    if (v70 != 0x74 && v70 != 0x54 && v70 != 0x31) {
                                        v107 = i32(v53 + 0x496354);
                                    } else {
                                        v103 = 1;
                                        v107 = i32(v53 + 0x496354);
                                    }
                                    i32(v107) = v103;
                                }
                            }
                        } else if (v65 == 3) {
                            if (call(f_003A9110, 0x21E820, i8(v30 + 1)) != 0x78) {
                                v94 = call(f_003A4D78, 0x21E84C, v30);
                                i32(i32(v53 + 0x496354)) = v94;
                            } else {
                                call(f_003A70E0, 0x21E83C, v30, 0x4077A8, i32(v53 + 0x496354));
                            }
                        }
                    }
                }
                v147 = call(f_0021E3F0, 0x21E85C, v53 + 0x496330);
                return ret(v147);
            }
            ++i;
            if (i >= v61) break;
        }
    }
    v147 = i8(v33);
    if (v147 != 0) v147 = call(f_0015FFF0, 0x21E8D8);
    return ret(v147);
}
DECOMP_PORT(0021E588, kDiffNoResult)

static void decomp_0021E900(void) {
    Frame frame(0x180);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v111;
    int32_t v114;
    i8(frame.sp) = u8(0x4077B8);
    call(f_003A5FD0, 0x21E948, frame.sp + 1, 0, 0xFF);
    int32_t v22 = self < b;
    if (self != b) {
        call(f_0015FFF0, 0x21E95C);
        v22 = self < b;
    }
    int32_t v35 = self;
    if (v22 != 0) {
        for (;;) {
            int32_t v41 = v35 * 0x2C;
            int32_t length = call(f_003A78A0, 0x21E984, v41 + 0x496330);
            int32_t length2 = call(f_003A78A0, 0x21E990, frame.sp);
            int32_t v55 = i8(frame.sp);
            if ((uint32_t)(length2 + length) >= (uint32_t)0x38) {
                call(f_0015FFF0, 0x21E9B0, kKeep, frame.sp);
                i8(frame.sp) = 0;
                v55 = i8(frame.sp);
            }
            if (v55 != 0) call(f_003A738C, 0x21E9CC, frame.sp, 0x4077C8);
            call(f_003A738C, 0x21E9D8, frame.sp, v41 + 0x496330);
            ++v35;
            if (v35 >= b) break;
        }
    }
    if (i8(frame.sp) != 0) call(f_0015FFF0, 0x21EA00, kKeep, frame.sp);
    if (v22 == 0) {
        v114 = 0;
    } else {
        int32_t v97 = self * 0x2C + 0x496330;
        int32_t v99 = v97;
        int32_t v100 = b * 0x2C + 0x496304;
        for (;;) {
            int32_t v102 = call(f_003A9110, 0x21EA3C, i8(v97));
            v111 = v97 - v99;
            if (v102 != call(f_003A9110, 0x21EA48, i8(v100))) break;
            if (i8(v97) == 0) {
                v111 = v97 - v99;
                break;
            }
            ++v97;
            ++v100;
        }
        v114 = 0 >= v111 ? 0 : v111;
    }
    return ret(v114);
}
DECOMP_PORT(0021E900, 0)

static void decomp_0021EA98(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v5;
    int32_t length2;
    int32_t v72;
    int32_t v14;
    int32_t v21;
    int32_t v88;
    int32_t v26;
    int32_t v27;
    int32_t length;
    int32_t v33;
    int32_t v42;
    int32_t v46;
    int32_t v50;
    int32_t v51;
    int32_t v53;
    int32_t v54;
    int32_t v60;
    v5 = self;
    v14 = i8(v5);
    if (v14 != 0 && (u8(v14 + 0x431DB1) & 8) != 0) {
        ++v5;
        for (;;) {
            v21 = i8(v5);
            if (v21 == 0) break;
            if ((u8(v21 + 0x431DB1) & 8) == 0) {
                v26 = v5;
                goto L21EB40;
            }
            ++v5;
        }
    }
    v26 = v5;
L21EB40:
    v27 = 0;
    length = call(f_003A78A0, 0x21EB48, v26);
    v33 = 0x496330;
    for (;;) {
        if (v27 >= i32(0x3D1CE4) || call(f_003A79D8, 0x21EB78, v5, v33, length) == 0) {
            v42 = v27;
            v46 = v42 * 0x2C;
            v50 = v46;
            v51 = v46 + 0x496358;
            for (;;) {
                v53 = v27 < i32(0x3D1CE4);
                v54 = v50 + 0x496330;
                if (v53 == 0) break;
                v53 = call(f_003A79D8, 0x21EC04, v5, v54, length);
                if (v53 != 0) break;
                v60 = i32(v51);
                if (call(f_003A79D8, 0x21EBBC, v5, v54, v60 < length ? length : v60) != 0) {
                    v51 += 0x2C;
                } else {
                    length2 = call(f_003A78A0, 0x21EBCC, v54);
                    v72 = i32(v51);
                    v51 += 0x2C;
                    if (length2 >= v72) {
                        call(f_003A778C, 0x21EB20, v5, v54);
                        v53 = call(f_003A738C, 0x21EB30, v5, 0x4077D0);
                        return ret(v53);
                    }
                }
                v50 += 0x2C;
                ++v27;
            }
            if (v42 != v27) {
                v88 = call(f_0021E900, 0x21EC20, v42, v27);
                v53 = call(f_003A7C70, 0x21EC44, v5, v42 * 0x2C + 0x496330, v88);
                i8(v5 + v88) = 0;
            }
            return ret(v53);
        }
        v33 += 0x2C;
        ++v27;
    }
}
DECOMP_PORT(0021EA98, kDiffNoResult)

static void decomp_0021EC80(void) {
    Frame frame(0x20);
    int32_t v19;
    int32_t v4 = call(f_00337718, 0x21EC90);
    int32_t v9 = v4 - i32(0x3D1E00);
    if (v9 >= 0x7D) {
        v19 = 0;
    } else {
        v19 = to_int(to_float(v9) * 0.416f) - 0x34;
    }
    call(f_002A1108, 0x21ECE0);
    call(f_002A0FB0, 0x21ECFC, 0, 0, i32(0x3DC978), v19 + 0x34, (int32_t)0x8F000000u);
    return tail(frame, f_002A0F40);
}
DECOMP_PORT(0021EC80, 0)

static void decomp_0021ED10(void) {
    const int32_t self = arg(0);
    return tail(f_00331E48, 0x4077D8 /* "MSG: %s" */, self);
}
DECOMP_PORT(0021ED10, 0)

static void decomp_0021ED20(void) {
    return tail(f_0021E900, 0, i32(0x3D1CE4));
}
DECOMP_PORT(0021ED20, 0)

static void decomp_0021ED30(void) {
    const uint64_t b = arg_pair(1);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    return tail(f_0015FFF0, kKeep, b, c, d, e, f, g, h);
}
DECOMP_PORT(0021ED30, 0)

static void decomp_0021ED38(void) {
    return tail(f_003319A0, 0);
}
DECOMP_PORT(0021ED38, 0)

static void decomp_0021ED40(void) {
    return tail(f_0012DB48, 1);
}
DECOMP_PORT(0021ED40, 0)

static void decomp_0021ED48(void) {
    Frame frame(0x2B0);
    int32_t v24;
    int32_t v30;
    int32_t v31;
    int32_t v32;
    int32_t v40;
    int32_t length;
    int32_t v69;
    int32_t v115;
    int32_t v120;
    int32_t v122;
    int32_t v133;
    int32_t v134;
    int32_t v136;
    int32_t v138;
    int32_t v140;
    int32_t v143;
    int32_t v146;
    int32_t v154;
    int32_t v165;
    i32(0x49646C) = 0;
    i8(frame.sp) = u8(0x4077B8);
    call(f_003A5FD0, 0x21EDA4, frame.sp + 1, 0, 0xFF);
    for (;;) {
        v24 = call(f_0033C4F8, 0x21EDB0);
        v30 = 0x7E;
        if (v24 == 0x1B) break;
        v31 = v24 == v30;
        v30 = 0x60;
        if (v31 != 0) break;
        v32 = v24 == v30;
        v30 = 0xD;
        if (v32 != 0) break;
        i8(frame.sp + 0x100) = v24;
        i8(frame.sp + 0x101) = 0;
        if (v24 == v30) {
            call(f_003A7C70, 0x21EEB0, 0x3D1D78, frame.sp, 0x80);
            i8(0x3D1DF7) = 0;
            i32(0x3D1DF8) = i32(0x3D1DF8) + 1;
            call(f_0021E588, 0x21EEC8, frame.sp);
            call(f_003A5FD0, 0x21EED8, frame.sp, 0, 0x100);
        } else {
            if (v24 >= 0xE) {
                if (v24 == 0x126) {
                    v69 = frame.sp;
                    i32(0x49646C) = 0;
                } else {
                    if (v24 != 0x128) {
                        v40 = (v24 - 0x20) & 0xFFFF;
                        goto L21EE18;
                    }
                    v69 = frame.sp;
                    i32(0x49646C) = 0;
                }
                call(f_003A778C, 0x21EE70, v69, 0x3D1D78);
                goto L21EEDC;
            }
            if (v24 == 8) {
                length = call(f_003A78A0, 0x21EE90, frame.sp);
                if (length <= 0) goto L21EEDC;
                i8(length + frame.sp - 1) = 0;
                goto L21EEDC;
            }
            if (v24 == 9) {
                call(f_0021EA98, 0x21EE80, frame.sp);
                goto L21EEDC;
            }
            v40 = (v24 - 0x20) & 0xFFFF;
L21EE18:
            if ((uint32_t)v40 < (uint32_t)0x5F && (uint32_t)(call(f_003A78A0, 0x21EE2C, frame.sp) + 2) < (uint32_t)0x100) call(f_003A738C, 0x21EE44, frame.sp, frame.sp + 0x100);
        }
L21EEDC:
        if (v24 != 0x126 && v24 != 0x128 && v24 != 0) i32(0x49646C) = 0;
        call(f_0020EEC0, 0x21EF00);
        call(f_0034D5C0, 0x21EF08);
        call(f_0020F168, 0x21EF18, kKeep, 0x21EC80);
        call(f_002A1108, 0x21EF20);
        v115 = call(f_00337718, 0x21EF28);
        v120 = v115 - i32(0x3D1E00);
        v122 = 0;
        if (v120 < 0x7D) v122 = to_int(to_float(v120) * 0.416f) - 0x34;
        v133 = i32(0x3D1D70);
        v134 = v133 - 1;
        v136 = v122;
        if (v134 >= v133) {
            v138 = frame.sp + 0x110;
        } else {
            v138 = frame.sp + 0x110;
            v140 = u8(0x3D1CF0);
            for (;;) {
                v143 = 0x3D1CF0;
                v146 = (int32_t)0xFF2DC82Du;
                if ((uint32_t)(v140 - 6) < (uint32_t)2) {
                    v143 = 0x3D1CF1;
                    v146 = (int8_t)v140 == 6 ? (int32_t)0xFF00FFFFu : -1;
                }
                v154 = i8(v143);
                if (v154 != 0) v143 = 0x1F >= v154 ? v143 + 1 : v143;
                v136 += 0xC;
                ++v134;
                call(f_002A0F88, 0x21F00C, 0x1E, v136, v143, v146);
                v140 = u8(0x3D1CF0);
                if (v134 >= i32(0x3D1D70)) break;
            }
        }
        v165 = call(f_00337718, 0x21F038);
        call(f_003A7068, 0x21F064, v138, 0x4077E8 /* "]%s%c" */, frame.sp, i8((quotient(v165, 0x1F4) & 1) + 0x4077E0));
        call(f_002A0F88, 0x21F07C, 0x1E, v136 + 0xC, v138, -1);
        call(f_002A0F40, 0x21F084);
        call(f_0034FC78, 0x21F08C);
        call(f_00175A68, 0x21F094);
        call(f_00333630, 0x21F09C);
        call(f_00175468, 0x21F0A4);
        call(f_0033EC78, 0x21F0AC);
    }
    return ret(v30);
}
DECOMP_PORT(0021ED48, 0)

static void decomp_0021F0E8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x21F0FC, 0x496360);
    i32(0x49635C) = 0x7F000000;
    i32(0x496350) = 0;
    call(f_0021F190, 0x21F120, 0x496330, 0x4076C0);
    i32(0x3D1D70) = 0;
    i32(0x3D1DF8) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(0021F0E8, 0)
