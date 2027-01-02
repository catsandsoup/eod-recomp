// The town of the Career as a place to drive in: gates, entrances, cars for sale and other drivers.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#ifndef DECOMP_PARITY_TEST
#include "../career_trace.h"
#endif

extern "C" {
void f_00119290(void), f_0011B8C8(void), f_0011C7B0(void), f_0011DC10(void), f_0011DC30(void), f_0011DC90(void), f_0011DF78(void);
void f_0011E030(void), f_0012A270(void), f_0012DC30(void), f_0012E870(void), f_0013E7B8(void), f_00144B60(void), f_00144BC0(void);
void f_00151700(void), f_00151768(void), f_00151930(void), f_00151BA0(void), f_0016F570(void), f_0016F748(void), f_0016F7B8(void);
void f_0016FB00(void), f_0016FB10(void), f_0016FB20(void), f_0016FB38(void), f_0016FDF8(void), f_00170950(void), f_00170988(void);
void f_001709D8(void), f_00170A38(void), f_00170B30(void), f_00170DB8(void), f_00170E38(void), f_00170F30(void), f_00170F38(void);
void f_00170F78(void), f_00171110(void), f_00171160(void), f_00179888(void), f_00179920(void), f_00179A08(void), f_0017B708(void);
void f_0018AA28(void), f_0018AA30(void), f_0018AA58(void), f_0018AA68(void), f_0018AA70(void), f_0018AA78(void), f_0018AA80(void);
void f_00197758(void), f_00197890(void), f_001D94D8(void), f_001DA9C8(void), f_002E0F10(void), f_002E1BB0(void), f_002E1D98(void);
void f_002E27F8(void), f_002E2B80(void), f_002E2F18(void), f_002E41E0(void), f_002E41F0(void), f_002E4280(void), f_002E6098(void);
void f_002E60C8(void), f_002E6AD0(void), f_002E6AE8(void), f_00331DF0(void), f_00380698(void), f_00381D08(void), f_00381D40(void);
void f_00382310(void), f_003A5FD0(void), f_003A7068(void), f_003A778C(void);
}

using namespace decomp_lang;

static void decomp_0016EF58(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
#ifndef DECOMP_PARITY_TEST
    career_trace::log_ee("HomeMaster", 0x0016EF58u, "self=0x%08X", static_cast<uint32_t>(self));
#endif
    int32_t v110;
    int32_t v111;
    int32_t v19 = call(f_0012E870, 0x16EFA0, 0xC04, 0x3F8350 /* "HomeMaster" */);
    i32(frame.sp + 0x60) = v19 + 0x550;
    i32(v19) = 0x3F8390;
    int32_t v31 = 3;
    for (;;) {
        --v31;
        if (v31 == -1) {
            int32_t v35 = 6;
            for (;;) {
                --v35;
                if (v35 == -1) {
                    int32_t v39 = 3;
                    for (;;) {
                        --v39;
                        if (v39 == -1) {
                            int32_t v43 = 6;
                            for (;;) {
                                --v43;
                                if (v43 == -1) {
                                    int32_t v46 = i32(setup_fix(self + 0x98C));
                                    i32(v19 + 0xBF8) = 0;
                                    i32(0x3CDA00) = 9;
                                    i32(v19 + 4) = v46;
                                    i32(v19 + 8) = 0;
                                    call(f_0016F7B8, 0x16F078, kKeep, 0x3F7FF8 /* "home" */, v19 + 0xC, 4);
                                    call(f_0016F7B8, 0x16F090, kKeep, 0x3F8000 /* "junkyard" */, v19 + 0xCC, 5);
                                    int32_t i = 0;
                                    call(f_0016F7B8, 0x16F0B0, kKeep, 0x3F8010 /* "sold_car" */, v19 + 0x1BC, 8);
                                    call(f_0016F7B8, 0x16F0C8, kKeep, 0x3F8020 /* "maltshop" */, v19 + 0x33C, 5);
                                    call(f_0016F570, 0x16F0D0, v19);
                                    call(f_00151768, 0x16F0E4, frame.sp, 0x3F8030 /* "Home Master" */, 0x3F8040 /* "entrances" */);
                                    int32_t v93 = i32(frame.sp);
                                    call(f_00151768, 0x16F0FC, frame.sp + 4, 0x3F8030 /* "Home Master" */, 0x3F8050 /* "insides" */);
                                    int32_t v100 = i32(frame.sp + 4);
                                    for (;;) {
                                        int32_t v104 = i;
                                        if (v104 == 1) {
                                            v110 = 0x3F8068 /* "malt" */;
                                            v111 = 0x3F8070 /* "The Malt Shop" */;
                                        } else {
                                            if (v104 == 2) {
                                                if (call(f_002E27F8, 0x16F154, 1) == 0) {
                                                    if (call(f_002E27F8, 0x16F16C, 0) == 0) {
                                                        v110 = 0x3F8098 /* "train_road" */;
                                                    } else {
                                                        v110 = 0x3F8088 /* "malt_road" */;
                                                    }
                                                } else {
                                                    v110 = 0x3F8080 /* "hiway" */;
                                                }
                                                v111 = 0x3F80A8 /* "The Highway" */;
                                            } else if (v104 == 3) {
                                                v110 = 0x3F8000 /* "junkyard" */;
                                                v111 = 0x3F80B8 /* "Sweeny's Scrapyard" */;
                                            } else if (v104 == 4) {
                                                v110 = 0x3F80D0 /* "paintshop" */;
                                                v111 = 0x3F80E0 /* "The Paintshop" */;
                                            } else if (v104 == 5) {
                                                v110 = 0x3F80F0 /* "gate1" */;
                                                v111 = 0x3F80F8 /* "Gate 1" */;
                                            } else if (v104 == 6) {
                                                v110 = 0x3F8100 /* "gate2" */;
                                                v111 = 0x3F8108 /* "Gate 2" */;
                                            } else if (v104 == 7) {
                                                v110 = 0x3F8110 /* "petes" */;
                                                v111 = 0x3F8118 /* "Pete's" */;
                                            } else {
                                                v110 = 0x3F7FF8 /* "home" */;
                                                v111 = 0x3F8058 /* "Your Home" */;
                                            }
                                        }
                                        for (;;) {
                                            int32_t v140 = i * 0xE4;
                                            ++i;
                                            int32_t v142 = v140 + v19;
                                            call(f_003A778C, 0x16F21C, v19 + v140 + 0x4D0, v111);
                                            call(f_003A7068, 0x16F230, frame.sp + 0x10, 0x3F8138 /* "%s_bound" */, v110);
                                            int32_t v155 = call(f_00151BA0, 0x16F238, frame.sp + 0x10);
                                            int32_t v158 = i32(frame.sp + 0x60);
                                            i32(v158 + v140) = v155;
                                            call(f_003A7068, 0x16F258, frame.sp + 0x10, 0x3F8148 /* "%s_entrance" */, v110, v158, 0x400000 /* "rdtrdmg.sfx" */);
                                            call_at(i32(i32(v93) + 0x44), 0x16F270, frame.sp + 0x30, v93, frame.sp + 0x10);
                                            uint64_t v180 = u64(frame.sp + 0x38);
                                            uint64_t v181 = u64(frame.sp + 0x40);
                                            uint64_t v182 = u64(frame.sp + 0x48);
                                            u64(v142 + 0x554) = u64(frame.sp + 0x30);
                                            u64(v142 + 0x55C) = v180;
                                            u64(v142 + 0x564) = v181;
                                            u64(v142 + 0x56C) = v182;
                                            uint64_t v184 = u64(frame.sp + 0x58);
                                            u64(v142 + 0x574) = u64(frame.sp + 0x50);
                                            u64(v142 + 0x57C) = v184;
                                            call(f_003A7068, 0x16F2E4, frame.sp + 0x10, 0x3F8158 /* "%s_inside" */, v110, v184, v181);
                                            call_at(i32(i32(v100) + 0x44), 0x16F2FC, frame.sp + 0x30, v100, frame.sp + 0x10);
                                            uint64_t v200 = u64(frame.sp + 0x38);
                                            uint64_t v201 = u64(frame.sp + 0x40);
                                            uint64_t v202 = u64(frame.sp + 0x48);
                                            u64(v142 + 0x584) = u64(frame.sp + 0x30);
                                            u64(v142 + 0x58C) = v200;
                                            u64(v142 + 0x594) = v201;
                                            u64(v142 + 0x59C) = v202;
                                            uint64_t v204 = u64(frame.sp + 0x58);
                                            u64(v142 + 0x5A4) = u64(frame.sp + 0x50);
                                            u64(v142 + 0x5AC) = v204;
                                            int32_t v205 = (uint32_t)i < (uint32_t)8;
                                            if (i >= 8) {
                                                if (call(f_002E60C8, 0x16F370) == 0) {
                                                    if (call(f_002E6AE8, 0x16F388) == 0) {
                                                        if (call(f_002E6AD0, 0x16F3A0) == 0) {
                                                            if (call(f_002E6098, 0x16F3B8) == 0) {
                                                                if (call(f_00380698, 0x16F3D0) == 0) {
                                                                    i32(v19 + 0xBF0) = 0;
                                                                } else {
                                                                    i32(v19 + 0xBF0) = 4;
                                                                }
                                                            } else {
                                                                i32(v19 + 0xBF0) = 7;
                                                            }
                                                        } else {
                                                            i32(v19 + 0xBF0) = 6;
                                                        }
                                                    } else {
                                                        i32(v19 + 0xBF0) = 5;
                                                    }
                                                } else {
                                                    i32(v19 + 0xBF0) = 1;
                                                }
                                                int32_t v231 = i32(v19 + 0xBF0);
                                                i32(0x3CDA00) = v231;
                                                i32(0x3CDA04) = v19;
                                                i32(v19 + 0xBF4) = v231;
                                                i32(v19 + 0xBFC) = call(f_002E27F8, 0x16F404, 0) != 0 ? 8 : 5;
                                                i32(v19 + 0xC00) = call(f_00382310, 0x16F418);
                                                call(f_0016FDF8, 0x16F424, v19);
                                                call(f_00151700, 0x16F430, frame.sp + 4, 2);
                                                call(f_00151700, 0x16F43C, frame.sp, 2);
                                                return ret(v19);
                                            }
                                            if (v205 != 0) break;
                                            v110 = 0x3F8120 /* "bug" */;
                                            v111 = 0x3F8128 /* "Bug's Place" */;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(0016EF58, 0)

static void decomp_0016F470(void) {
    return tail(f_0016FB38);
}
DECOMP_PORT(0016F470, kDiffNoResult)

static void decomp_0016F478(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0016FB20, self, b);
}
DECOMP_PORT(0016F478, kDiffNoResult)

static void decomp_0016F480(void) {
    return tail(f_0016FB10);
}
DECOMP_PORT(0016F480, kDiffNoResult)

// HomeTeleportToArea
static void decomp_0016F488(void) {
    const int32_t self = arg(0);
    return tail(f_0016FB00, self);
}
DECOMP_PORT(0016F488, kDiffNoResult)

static void decomp_0016F490(void) {
    Frame frame(0x10);
    call(f_00119290, 0x16F4A4, 0x4470F0);
    Num r10 = f32(0x3F0FF4);
    f32(0x4470E0) = r10;
    i32(0x4470DC) = (int32_t)0xFFFF0000u;
    i32(0x4470D8) = 0x7F000000;
    i32(0x4470E8) = (int32_t)0xFFFF0000u;
    f32(0x4470E4) = r10;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(0016F490, kDiffFloatRet)

// HomebaseGetSlotForCar
static void decomp_0016F4E8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_0016F748, 0x16F504, i32(0x3CDA04), self));
}
DECOMP_PORT(0016F4E8, 0)

static void decomp_0016F510(void) {
    return ret(i32(0x3CDA00));
}
DECOMP_PORT(0016F510, 0)

static void decomp_0016F520(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x16F53C, 0x20, 0x3F8380 /* "HomeDriver" */);
    call(f_00197890, 0x16F548, v7);
    i32(v7 + 4) = 0;
    i32(v7) = 0x3F8430;
    i32(v7 + 8) = 0;
    return ret(v7);
}
DECOMP_PORT(0016F520, 0)

static void decomp_0016F570(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v50;
    call(f_00151768, 0x16F5A0, frame.sp, 0x3F8030 /* "Home Master" */, 0x3F8320 /* "gate_positions" */);
    int32_t v16 = i32(frame.sp);
    if (v16 == 0) {
        f32(self + 0x42C) = 1.0f;
        f32(self + 0x44C) = 1.0f;
        i32(self + 0x430) = 0;
        i32(self + 0x434) = 0;
        i32(self + 0x438) = 0;
        f32(self + 0x43C) = 1.0f;
        i32(self + 0x440) = 0;
        i32(self + 0x444) = 0;
        i32(self + 0x448) = 0;
        i32(self + 0x450) = 0;
        i32(self + 0x458) = 0;
        i32(self + 0x454) = 0;
        f32(self + 0x45C) = 1.0f;
        f32(self + 0x47C) = 1.0f;
        i32(self + 0x460) = 0;
        i32(self + 0x464) = 0;
        i32(self + 0x468) = 0;
        f32(self + 0x46C) = 1.0f;
        i32(self + 0x470) = 0;
        i32(self + 0x474) = 0;
        i32(self + 0x478) = 0;
        i32(self + 0x480) = 0;
        i32(self + 0x488) = 0;
        i32(self + 0x484) = 0;
        v50 = frame.sp;
    } else {
        call_at(i32(i32(v16) + 0x44), 0x16F5C8, frame.sp + 0x10, v16, 0x3F8330 /* "gate1_start" */);
        uint64_t v29 = u64(frame.sp + 0x18);
        uint64_t v30 = u64(frame.sp + 0x20);
        uint64_t v31 = u64(frame.sp + 0x28);
        u64(self + 0x42C) = u64(frame.sp + 0x10);
        u64(self + 0x434) = v29;
        u64(self + 0x43C) = v30;
        u64(self + 0x444) = v31;
        uint64_t v33 = u64(frame.sp + 0x38);
        u64(self + 0x44C) = u64(frame.sp + 0x30);
        u64(self + 0x454) = v33;
        call_at(i32(i32(v16) + 0x44), 0x16F644, frame.sp + 0x10, v16, 0x3F8340 /* "gate2_start" */);
        uint64_t v45 = u64(frame.sp + 0x18);
        uint64_t v46 = u64(frame.sp + 0x20);
        uint64_t v47 = u64(frame.sp + 0x28);
        u64(self + 0x45C) = u64(frame.sp + 0x10);
        u64(self + 0x464) = v45;
        u64(self + 0x46C) = v46;
        u64(self + 0x474) = v47;
        uint64_t v49 = u64(frame.sp + 0x38);
        u64(self + 0x47C) = u64(frame.sp + 0x30);
        u64(self + 0x484) = v49;
        v50 = frame.sp;
    }
    return ret(call(f_00151700, 0x16F730, v50, 2));
}
DECOMP_PORT(0016F570, kDiffNoResult)

// HomebaseGetBuySlotForCar
static void decomp_0016F748(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = 0;
    if (i32(self + 0x4BC) != b) {
        if (i32(self + 0x4C0) != b) {
            if (i32(self + 0x4C4) != b) {
                if (i32(self + 0x4C8) != b) {
                    if (i32(self + 0x4CC) != b) {
                        call(f_00331DF0, 0x16F7A8, 0x3F82F0 /* "home: get_buy_slot_for_car: car %d not found" */, b);
                        v7 = 0;
                    } else {
                        v7 = 4;
                    }
                } else {
                    v7 = 3;
                }
            } else {
                v7 = 2;
            }
        } else {
            v7 = 1;
        }
    }
    return ret(v7);
}
DECOMP_PORT(0016F748, 0)

static void decomp_0016F7B8(void) {
    Frame frame(0x120);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v85;
    int32_t v9 = c;
    int32_t v20 = 0;
    call(f_003A7068, 0x16F808, frame.sp, 0x3F8268 /* "%s_positions" */, b, d);
    call(f_00151768, 0x16F820, frame.sp + 0x20, 0x3F8030 /* "Home Master" */, frame.sp);
    int32_t v34 = i32(frame.sp + 0x20);
    if (d > 0) {
        if (d <= 0 || (d & 1) != 0) {
            if (v34 == 0) {
                f32(v9) = 1.0f;
                i32(v9 + 4) = 0;
                i32(v9 + 8) = 0;
                i32(v9 + 0xC) = 0;
                f32(v9 + 0x10) = 1.0f;
                i32(v9 + 0x14) = 0;
                i32(v9 + 0x18) = 0;
                i32(v9 + 0x1C) = 0;
                f32(v9 + 0x20) = 1.0f;
                i32(v9 + 0x24) = 0;
                i32(v9 + 0x28) = 0;
                i32(v9 + 0x2C) = 0;
                ++v20;
            } else {
                call(f_003A7068, 0x16F860, frame.sp + 0x30, 0x3F8278 /* "%s_pos%d" */, b, 0);
                call_at(i32(i32(v34) + 0x44), 0x16F878, frame.sp + 0x50, v34, frame.sp + 0x30);
                uint64_t v57 = u64(frame.sp + 0x58);
                uint64_t v58 = u64(frame.sp + 0x60);
                uint64_t v59 = u64(frame.sp + 0x68);
                u64(v9) = u64(frame.sp + 0x50);
                u64(v9 + 8) = v57;
                u64(v9 + 0x10) = v58;
                u64(v9 + 0x18) = v59;
                uint64_t v61 = u64(frame.sp + 0x78);
                u64(v9 + 0x20) = u64(frame.sp + 0x70);
                u64(v9 + 0x28) = v61;
                ++v20;
            }
            v9 += 0x30;
            if (v20 >= d) return ret(call(f_00151700, 0x16FAD0, frame.sp + 0x20, 2));
        }
        for (;;) {
            if (v34 == 0) {
                f32(v9) = 1.0f;
                i32(v9 + 4) = 0;
                i32(v9 + 8) = 0;
                i32(v9 + 0xC) = 0;
                f32(v9 + 0x10) = 1.0f;
                i32(v9 + 0x14) = 0;
                i32(v9 + 0x18) = 0;
                i32(v9 + 0x1C) = 0;
                f32(v9 + 0x20) = 1.0f;
                i32(v9 + 0x24) = 0;
                i32(v9 + 0x28) = 0;
                i32(v9 + 0x2C) = 0;
                v85 = v9 + 0x30;
            } else {
                call(f_003A7068, 0x16F938, frame.sp + 0x30, 0x3F8278 /* "%s_pos%d" */, b, v20);
                call_at(i32(i32(v34) + 0x44), 0x16F950, frame.sp + 0x50, v34, frame.sp + 0x30);
                uint64_t v80 = u64(frame.sp + 0x58);
                uint64_t v81 = u64(frame.sp + 0x60);
                uint64_t v82 = u64(frame.sp + 0x68);
                u64(v9) = u64(frame.sp + 0x50);
                u64(v9 + 8) = v80;
                u64(v9 + 0x10) = v81;
                u64(v9 + 0x18) = v82;
                uint64_t v84 = u64(frame.sp + 0x78);
                u64(v9 + 0x20) = u64(frame.sp + 0x70);
                u64(v9 + 0x28) = v84;
                v85 = v9 + 0x30;
            }
            int32_t v86 = v20 + 1;
            if (v34 == 0) {
                f32(v9 + 0x30) = 1.0f;
                i32(v85 + 0x2C) = 0;
                i32(v85 + 4) = 0;
                i32(v85 + 8) = 0;
                i32(v85 + 0xC) = 0;
                f32(v85 + 0x10) = 1.0f;
                i32(v85 + 0x14) = 0;
                i32(v85 + 0x18) = 0;
                i32(v85 + 0x1C) = 0;
                f32(v85 + 0x20) = 1.0f;
                i32(v85 + 0x24) = 0;
                i32(v85 + 0x28) = 0;
                v20 += 2;
            } else {
                call(f_003A7068, 0x16FA04, frame.sp + 0x30, 0x3F8278 /* "%s_pos%d" */, b, v86);
                call_at(i32(i32(v34) + 0x44), 0x16FA1C, frame.sp + 0x50, v34, frame.sp + 0x30);
                uint64_t v103 = u64(frame.sp + 0x58);
                uint64_t v104 = u64(frame.sp + 0x60);
                uint64_t v105 = u64(frame.sp + 0x68);
                u64(v9 + 0x30) = u64(frame.sp + 0x50);
                u64(v9 + 0x38) = v103;
                u64(v9 + 0x40) = v104;
                u64(v9 + 0x48) = v105;
                uint64_t v107 = u64(frame.sp + 0x78);
                u64(v9 + 0x50) = u64(frame.sp + 0x70);
                u64(v9 + 0x58) = v107;
                v20 += 2;
            }
            v9 += 0x60;
            if (v20 >= d) break;
        }
    }
    return ret(call(f_00151700, 0x16FAD0, frame.sp + 0x20, 2));
}
DECOMP_PORT(0016F7B8, kDiffNoResult)

static void decomp_0016FB00(void) {
    const int32_t self = arg(0);
    return tail(f_00170988, i32(0x3CDA04), self);
}
DECOMP_PORT(0016FB00, kDiffNoResult)

static void decomp_0016FB10(void) {
    return tail(f_001709D8, i32(0x3CDA04));
}
DECOMP_PORT(0016FB10, kDiffNoResult)

static void decomp_0016FB20(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00170A38, i32(0x3CDA04), self, b);
}
DECOMP_PORT(0016FB20, kDiffNoResult)

static void decomp_0016FB38(void) {
    return tail(f_00170F38, i32(0x3CDA04));
}
DECOMP_PORT(0016FB38, kDiffNoResult)

static void decomp_0016FB48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0016FB48, 0)

static void decomp_0016FB50(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0016FB50, 0)

static void decomp_0016FB58(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A5FD0, 0x16FB80, b, 0, 0x620);
    i32(b) = i32(self + 4);
    i32(b + 4) = call(f_0012A270, 0x16FB8C);
    i8(b + 8) = 1;
    int32_t v24 = call_at(i32(i32(self) + 0x28), 0x16FBA8, self);
    int32_t i = 0;
    i32(b + 0xC) = v24;
    if (i32(b) > 0) {
        for (;;) {
            int32_t v33 = i * 0xC;
            ++i;
            i32(v33 + b + 0x14) = 0;
            v24 = i < i32(b);
            if (v24 == 0) break;
        }
    }
    return ret(v24);
}
DECOMP_PORT(0016FB58, 0)

static void decomp_0016FBF8(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = i32(0x3CDA00);
    if ((uint32_t)v3 < (uint32_t)8) {
        call(f_003A7068, 0x16FC40, frame.sp, 0x3F8230 /* "Loading %s" */, self + v3 * 0xE4 + 0x4D0);
        call(f_00170F78, 0x16FC50, kKeep, b, frame.sp);
    }
    return ret(1);
}
DECOMP_PORT(0016FBF8, 0)

static void decomp_0016FC68(void) {
    return ret(0x18);
}
DECOMP_PORT(0016FC68, 0)

static void decomp_0016FC70(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7;
    int32_t v18;
    int32_t v23;
    uint64_t v24;
    int32_t v25;
    v7 = i32(self + 0xBF8);
    if (v7 != 0) {
        if (i32(self + 0xBF0) != 9 && i32(self + 0xBF4) == 9) {
            if (call(f_002E2F18, 0x16FCB4) == 0) {
                v18 = i32(self + 0xBF0);
            } else {
                v18 = i32(self + 0xBF0);
                if (v18 != 2) {
                    v23 = u16(0x3F81B4);
                    v24 = u64(0x3F81A8 /* "he next race!" */);
                    v25 = i32(0x3F81B0 /* "race!" */);
                    u64(frame.sp) = u64(0x3F81A0 /* "Get to the next race!" */);
                    u64(frame.sp + 8) = v24;
                    i32(frame.sp + 0x10) = v25;
                    i16(frame.sp + 0x14) = v23;
                    goto L16FD18;
                }
            }
            call(f_003A7068, 0x16FD18, frame.sp, 0x3F81B8 /* "%s area is not implemented yet" */, self + v18 * 0xE4 + 0x4D0);
L16FD18:
            call(f_00170F78, 0x16FD28, kKeep, b, frame.sp);
        }
        if (call(f_00170950, 0x16FD30) == 0) {
            call(f_00170B30, 0x16FD68, self, b);
            v7 = call(f_00170DB8, 0x16FD74);
        } else {
            call(f_0011C7B0, 0x16FD44, 0x3F81D8 /* "Your car is impaired" */, 0xD);
            v7 = call(f_0011C7B0, 0x16FD54, 0x3F81F0 /* "Press the START button and jump to your home for repairs" */, 0xE);
        }
    }
    return ret(v7);
}
DECOMP_PORT(0016FC70, 0)

static void decomp_0016FD88(void) {
    const int32_t self = arg(0);
    if (i32(self + 0xBF8) == 0) return ret(1);
    return ret(i32(0x3CDA00) != 9);
}
DECOMP_PORT(0016FD88, 0)

static void decomp_0016FDB0(void) {
    Frame frame(0x20);
    const int32_t b = arg(1);
    int32_t v14;
    if (call(f_00179920, 0x16FDC8, 0) != b) {
        v14 = 0;
    } else {
        v14 = 1;
        if (call(f_002E2B80, 0x16FDD8) != 0) v14 = 0;
    }
    return ret(v14);
}
DECOMP_PORT(0016FDB0, 0)

static void decomp_0016FDF8(void) {
    const int32_t self = arg(0);
    i32(self + 0x498) = -1;
    i32(self + 0x494) = -1;
    i32(self + 0x490) = -1;
    i32(self + 0x48C) = -1;
    i32(self + 0x4B8) = -1;
    i32(self + 0x4B4) = -1;
    i32(self + 0x4B0) = -1;
    i32(self + 0x4AC) = -1;
    i32(self + 0x4A8) = -1;
    i32(self + 0x4A4) = -1;
    i32(self + 0x4A0) = -1;
    i32(self + 0x49C) = -1;
    i32(self + 0x4CC) = -1;
    i32(self + 0x4BC) = -1;
    i32(self + 0x4C8) = -1;
    i32(self + 0x4C4) = -1;
    i32(self + 0x4C0) = -1;
    return ret(-1);
}
DECOMP_PORT(0016FDF8, 0)

// HomeDriverUpdate
static void decomp_0016FE48(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v14;
    if (i32(self + 0xBF8) == 0) {
        int32_t slot = call(f_00179920, 0x16FEC0, 0);
        v14 = call(f_00179A08, 0x16FEC8, slot);
        int32_t v28 = v14 + 0x104;
        Num r29 = f32(v14 + 0x104);
        Num r30 = f32(v28 + 4);
        Num r31 = f32(v28 + 8);
        Num r38 = sqrt(r29 * r29 + r30 * r30 + r31 * r31);
        int32_t v40 = v14;
        if (12.222222f < r38) {
            Num r52 = (12.222222f / r38 - 1.0f) * (f32(v14 + 0xC0) * 59.94f);
            f32(frame.sp) = r29 * r52;
            f32(frame.sp + 4) = f32(v28 + 4) * r52;
            f32(frame.sp + 8) = f32(v28 + 8) * r52;
            v14 = call(f_0017B708, 0x16FF58, v40, frame.sp, v40 + 0x88);
        }
    } else {
        int32_t v8 = i32(self + 0xBF0);
        int32_t v9 = call(f_00170E38, 0x16FE70, self);
        int32_t v13 = i32(self + 0xBF4);
        v14 = 9;
        i32(self + 0xBF0) = v9;
        if (v13 != 9) {
            if (v9 != v13) i32(self + 0xBF4) = v14;
        } else if (v9 != v14) {
            v14 = 0x3D0000;
            if (v8 != v9) {
                i32(v14 - 0x2600) = v9;
                v14 = call(f_00170F30, 0x16FEA0, self);
            }
        }
    }
    return ret(v14);
}
DECOMP_PORT_INSIDE(0016FE48, 0)

// HomeSpawnLocation
static void decomp_0016FF70(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v130;
    int32_t v140;
    int32_t v28;
    int32_t v71;
    int32_t v124;
    i32(b + 0x44) = 2;
    if (d != 0x50) {
        if (c >= 5) {
            int32_t v79 = 2;
            int32_t car = call(f_00179A08, 0x1702A4, c);
            int32_t i = 0;
            int32_t v84 = i32(car + 0x24C);
            for (;;) {
                if (i >= call(f_002E41E0, 0x1702D8)) {
                    if (v79 == 2) {
                        int32_t j = 0;
                        for (;;) {
                            if (j >= call(f_002E1BB0, 0x170318)) break;
                            int32_t v101 = call(f_002E4280, 0x170300, j);
                            ++j;
                            v79 = i32(v101 + 4) == v84 ? 0 : v79;
                        }
                    }
                    if (v79 != 1) {
                        if (v79 != 0) {
                            int32_t v131 = i32(self + 0x49C);
                            int32_t m = 0;
                            if (v131 != -1 && v131 != c) {
                                int32_t v137 = 0;
                                int32_t v138 = self + 0x4A0;
                                for (;;) {
                                    v137 += 4;
                                    int32_t v139 = i32(v138);
                                    ++m;
                                    v140 = v137;
                                    if (v139 == -1) break;
                                    v138 += 4;
                                    if (v139 == c) break;
                                }
                            } else {
                                v140 = 0;
                            }
                            i32(self + v140 + 0x49C) = c;
                            v130 = m * 0x30 + 0x1BC;
                        } else {
                            int32_t v115 = i32(self + 0x490);
                            int32_t k = 1;
                            if (v115 != -1 && v115 != c) {
                                int32_t v121 = 4;
                                int32_t v122 = self + 0x494;
                                for (;;) {
                                    v121 += 4;
                                    int32_t v123 = i32(v122);
                                    ++k;
                                    v124 = v121;
                                    if (v123 == -1) break;
                                    v122 += 4;
                                    if (v123 == c) break;
                                }
                            } else {
                                v124 = 4;
                            }
                            i32(self + v124 + 0x48C) = c;
                            v130 = k * 0x30 + 0xC;
                        }
                        v71 = self + v130;
                    } else {
                        i32(self + c * 4 + 0x4A8) = c;
                        v71 = self + c * 0x30 - 0x24;
                    }
                    v28 = b;
                    break;
                }
                int32_t v160 = call(f_002E41F0, 0x1702C0, i);
                ++i;
                v79 = i32(v160 + 4) == v84 ? 1 : v79;
            }
        } else {
            v28 = b;
            v71 = self + c * 0x30 + 0x33C;
        }
    } else {
        if (call(f_002E60C8, 0x16FFB8) == 0) {
            if (call(f_002E6AE8, 0x170030) == 0) {
                if (call(f_002E6AD0, 0x1700A8) == 0) {
                    if (call(f_002E6098, 0x170120) == 0) {
                        if (call(f_00380698, 0x170198) == 0) {
                            uint64_t v66 = u64(self + 0x14);
                            uint64_t v67 = u64(self + 0x1C);
                            uint64_t v68 = u64(self + 0x24);
                            u64(frame.sp) = u64(self + 0xC);
                            u64(frame.sp + 8) = v66;
                            u64(frame.sp + 0x10) = v67;
                            u64(frame.sp + 0x18) = v68;
                            uint64_t v70 = u64(self + 0x34);
                            u64(frame.sp + 0x20) = u64(self + 0x2C);
                            u64(frame.sp + 0x28) = v70;
                            i32(self + 0x48C) = c;
                            v28 = b;
                        } else {
                            uint64_t v60 = u64(self + 0x8EC);
                            uint64_t v61 = u64(self + 0x8F4);
                            uint64_t v62 = u64(self + 0x8FC);
                            u64(frame.sp) = u64(self + 0x8E4);
                            u64(frame.sp + 8) = v60;
                            u64(frame.sp + 0x10) = v61;
                            u64(frame.sp + 0x18) = v62;
                            uint64_t v64 = u64(self + 0x90C);
                            u64(frame.sp + 0x20) = u64(self + 0x904);
                            u64(frame.sp + 0x28) = v64;
                            v28 = b;
                        }
                    } else {
                        uint64_t v51 = u64(self + 0xB98);
                        uint64_t v52 = u64(self + 0xBA0);
                        uint64_t v53 = u64(self + 0xBA8);
                        u64(frame.sp) = u64(self + 0xB90);
                        u64(frame.sp + 8) = v51;
                        u64(frame.sp + 0x10) = v52;
                        u64(frame.sp + 0x18) = v53;
                        uint64_t v55 = u64(self + 0xBB8);
                        u64(frame.sp + 0x20) = u64(self + 0xBB0);
                        u64(frame.sp + 0x28) = v55;
                        v28 = b;
                    }
                } else {
                    uint64_t v42 = u64(self + 0x464);
                    uint64_t v43 = u64(self + 0x46C);
                    uint64_t v44 = u64(self + 0x474);
                    u64(frame.sp) = u64(self + 0x45C);
                    u64(frame.sp + 8) = v42;
                    u64(frame.sp + 0x10) = v43;
                    u64(frame.sp + 0x18) = v44;
                    uint64_t v46 = u64(self + 0x484);
                    u64(frame.sp + 0x20) = u64(self + 0x47C);
                    u64(frame.sp + 0x28) = v46;
                    v28 = b;
                }
            } else {
                uint64_t v33 = u64(self + 0x434);
                uint64_t v34 = u64(self + 0x43C);
                uint64_t v35 = u64(self + 0x444);
                u64(frame.sp) = u64(self + 0x42C);
                u64(frame.sp + 8) = v33;
                u64(frame.sp + 0x10) = v34;
                u64(frame.sp + 0x18) = v35;
                uint64_t v37 = u64(self + 0x454);
                u64(frame.sp + 0x20) = u64(self + 0x44C);
                u64(frame.sp + 0x28) = v37;
                v28 = b;
            }
        } else {
            uint64_t v23 = u64(self + 0x640);
            uint64_t v24 = u64(self + 0x648);
            uint64_t v25 = u64(self + 0x650);
            u64(frame.sp) = u64(self + 0x638);
            u64(frame.sp + 8) = v23;
            u64(frame.sp + 0x10) = v24;
            u64(frame.sp + 0x18) = v25;
            uint64_t v27 = u64(self + 0x660);
            u64(frame.sp + 0x20) = u64(self + 0x658);
            u64(frame.sp + 0x28) = v27;
            v28 = b;
        }
        v71 = frame.sp;
    }
    call(f_001D94D8, 0x170434, v28, v71);
    return ret(1);
}
DECOMP_PORT_INSIDE(0016FF70, 0)

static void decomp_00170460(void) {
    return ret(1);
}
DECOMP_PORT(00170460, 0)

static void decomp_00170468(void) {
    const int32_t self = arg(0);
    return tail(f_00170F30, self);
}
DECOMP_PORT(00170468, 0)

static void decomp_00170470(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00170470, 0)

static void decomp_00170478(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F8390;
    i32(0x3CDA04) = 0;
    call(f_0012DC30, 0x1704B4, i32(self + 0x550));
    i32(self + 0x550) = 0;
    call(f_0012DC30, 0x1704C0, i32(self + 0x634));
    i32(self + 0x634) = 0;
    call(f_0012DC30, 0x1704CC, i32(self + 0x718));
    i32(self + 0x718) = 0;
    call(f_0012DC30, 0x1704D8, i32(self + 0x7FC));
    i32(self + 0x7FC) = 0;
    call(f_0012DC30, 0x1704E4, i32(self + 0x8E0));
    i32(self + 0x8E0) = 0;
    call(f_0012DC30, 0x1704F0, i32(setup_fix(self + 0x9C4)));
    i32(setup_fix(self + 0x9C4)) = 0;
    call(f_0012DC30, 0x1704FC, i32(self + 0xAA8));
    i32(self + 0xAA8) = 0;
    call(f_0012DC30, 0x170508, i32(self + 0xB8C));
    i32(self + 0xB8C) = 0;
    i32(self + 0xBF8) = 0;
    int32_t v47 = i32(self + 0xC00);
    i32(0x3CDA00) = 9;
    call(f_00381D08, 0x170520, v47);
    return tail(frame, f_001DA9C8, self, b);
}
DECOMP_PORT(00170478, 0)

static void decomp_00170540(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v25;
    Num r88;
    int32_t v91;
    call(f_00144BC0, 0x170578, self + 4);
    Num r19 = 0.0f;
    f32(frame.sp) = 0.0f;
    f32(frame.sp + 4) = 0.0f;
    int32_t v20 = call(f_00179888, 0x170590);
    Num r23 = f32(frame.sp);
    if (v20 == 0) {
        Num r29 = f32(frame.sp + 4);
        f32(frame.sp + 0x10) = r23;
        f32(frame.sp + 0x18) = r29;
        f32(frame.sp + 0x14) = r19;
        int32_t v33 = i32(self + 4);
        Num r37 = r23 - f32(v33 + 0x88);
        f32(frame.sp + 0x20) = r37;
        Num r39 = -f32(v33 + 0x8C);
        f32(frame.sp + 0x24) = r39;
        Num r41 = r29 - f32(v33 + 0x90);
        f32(frame.sp + 0x28) = r41;
        Num r47 = r37 * f32(v33 + 0x64) + r39 * f32(v33 + 0x68) + r41 * f32(v33 + 0x6C);
        Num r53 = r37 * f32(v33 + 0x7C) + r39 * f32(v33 + 0x80) + r41 * f32(v33 + 0x84);
        Num r54 = f32(v33 + 0x70);
        Num r56 = r47 * r47 + r53 * r53;
        Num r57 = f32(v33 + 0x74);
        Num r58 = f32(v33 + 0x78);
        f32(frame.sp + 0x20) = r47;
        f32(frame.sp + 0x24) = r37 * r54 + r39 * r57 + r41 * r58;
        f32(frame.sp + 0x28) = r53;
        f32(frame.sp + 0x30) = r47;
        f32(frame.sp + 0x34) = r53;
        if (0.001f < r56) {
            r56 = sqrt(r56);
            Num r65 = 1.0f / r56;
            f32(frame.sp + 0x34) = r53 * r65;
            f32(frame.sp + 0x30) = r47 * r65;
        }
        Num r72 = r19;
        Num r73 = f32(v33 + 0x1B64);
        Num r75 = r72;
        Num r76 = r72;
        if (1.0f < f32(frame.sp + 0x28)) {
            f32(frame.sp + 0x44) = 1.0f;
            f32(frame.sp + 0x40) = r75;
            v91 = i32(self + 4);
            r88 = (1.0f * f32(frame.sp + 0x30) + -r75 * f32(frame.sp + 0x34)) / f32(v91 + 0x484);
            if (i32(self + 8) != 0) {
                int32_t v106 = call(f_0013E7B8, 0x170708, r56, r73, r73, Num(9.81f));
                v91 = i32(self + 4);
                if (v106 != 0) r19 = 4.4444447f;
            }
        } else {
            r88 = max(-1.0f, min(f32(frame.sp + 0x20), 1.0f));
            if (r73 < 13.333333f) {
                v91 = i32(self + 4);
            } else {
                r72 = 0.7f;
                v91 = i32(self + 4);
            }
        }
        Num r115 = f32(v91 + 0x1B80);
        Num r116 = min(r88, 1.0f);
        if (!(r19 == 0.0f)) {
            if (!(r19 < r73)) {
                r76 = max(max(0.0f, min((r19 - r73) / 2.2222223f, 1.0f)), r76);
            } else {
                r72 = max(max(0.0f, min((r73 - r19 - 2.2222223f) / 4.444444f, 1.0f)), r72);
            }
        } else {
            r72 = 1.0f;
        }
        int32_t v148 = i32(self + 4);
        if (0.01f < r72) r76 = 0.0f;
        call(f_0018AA78, 0x170848, v148, Num(r115 + (max(-1.0f, r116) - r115) * 0.5f));
        call(f_0018AA70, 0x170860, i32(self + 4), Num(max(0.0f, min(r76, 1.0f))));
        call(f_0018AA68, 0x170874, i32(self + 4), Num(max(0.0f, min(r72, 1.0f))));
        call(f_0018AA58, 0x170880, i32(self + 4), r75);
        call(f_0018AA30, 0x170888, i32(self + 4));
        v25 = call(f_0018AA28, 0x170894);
    } else {
        v25 = call(f_00144B60, 0x1705A0, self + 4);
    }
    return ret(v25);
}
DECOMP_PORT(00170540, 0)

static void decomp_001708C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001708C0, 0)

static void decomp_001708C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001708C8, 0)

static void decomp_001708D0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x38), 0x1708E8, self));
}
DECOMP_PORT(001708D0, 0)

static void decomp_001708F8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001708F8, 0)

static void decomp_00170900(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(b + 0x1BE4) = 1;
    i32(self + 0x1C) = i32(b + 0x1DC);
    i32(self + 4) = b;
    i32(self + 0x18) = b;
    return ret(1);
}
DECOMP_PORT(00170900, 0)

static void decomp_00170920(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x10), 0x170938, self));
}
DECOMP_PORT(00170920, 0)

static void decomp_00170948(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00197758, self, b);
}
DECOMP_PORT(00170948, 0)

static void decomp_00170950(void) {
    Frame frame(0x10);
    int32_t slot = call(f_00179920, 0x170960, 0);
    int32_t car = call(f_00179A08, 0x170968, slot);
    int32_t v11 = i32(car + 0x260);
    return ret(call_at(i32(i32(v11) + 0x3C), 0x17097C, v11));
}
DECOMP_PORT(00170950, 0)

static void decomp_00170988(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t slot = call(f_00179920, 0x1709A8, 0);
    return tail(frame, f_00171110, kKeep, slot, b * 0xE4 + self + 0x584);
}
DECOMP_PORT(00170988, kDiffNoResult)

static void decomp_001709D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t slot = call(f_00179920, 0x1709F4, 0);
    call(f_00171160, 0x170A04, self, slot);
    return tail(frame, f_00171110, kKeep, slot, i32(0x3CDA00) * 0xE4 + self + 0x554);
}
DECOMP_PORT(001709D8, kDiffNoResult)

static void decomp_00170A38(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v21;
    call(f_00171160, 0x170A5C, self, b);
    int32_t v16 = 0;
    if (c == 1) {
        v16 = self + 0x554;
    } else {
        if (c >= 2) {
            if (c == 2) {
                int32_t v32 = i32(self + 8);
                i32(self + 8) = v32 + 1;
                v16 = self + v32 * 0x30 + 0x1BC;
            } else {
                if (c != 3) {
                    v21 = b;
                    return tail(frame, f_00171110, kKeep, v21, v16);
                }
                v16 = self + 0x800;
            }
        } else {
            if (c != 0) {
                v21 = b;
                return tail(frame, f_00171110, kKeep, v21, v16);
            }
            int32_t i = 0;
            int32_t v24 = self + 0xC;
            int32_t v25 = self + 0x48C;
            int32_t v26 = i32(v25);
            for (;;) {
                ++i;
                if (v26 == -1) {
                    i32(v25) = b;
                    v16 = v24;
                }
                v24 += 0x30;
                v25 += 4;
                if (i >= 4 || v16 != 0) break;
                v26 = i32(v25);
            }
        }
    }
    v21 = b;
    return tail(frame, f_00171110, kKeep, v21, v16);
}
DECOMP_PORT(00170A38, kDiffNoResult)

static void decomp_00170B30(void) {
    Frame frame(0x150);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v89;
    int32_t slot = call(f_00179920, 0x170B64, b);
    int32_t car = call(f_00179A08, 0x170B7C, slot);
    uint64_t v27 = u64(car + 0x3C);
    uint64_t v28 = u64(car + 0x44);
    uint64_t v29 = u64(car + 0x4C);
    u64(frame.sp) = u64(car + 0x34);
    u64(frame.sp + 8) = v27;
    u64(frame.sp + 0x10) = v28;
    u64(frame.sp + 0x18) = v29;
    uint64_t v31 = u64(car + 0x5C);
    u64(frame.sp + 0x20) = u64(car + 0x54);
    u64(frame.sp + 0x28) = v31;
    Num r35 = call_f(f_0011DC30, 0x170BE4, b);
    Num r41 = call_f(f_0011DC90, 0x170BF4, b);
    int32_t v45 = i32(self + 0xBFC);
    int32_t v49 = 0;
    int32_t i = 0;
    if (v45 > 0) {
        for (;;) {
            int32_t v56 = i32(v49 * 0xE4 + self + 0x550);
            if (v56 == 0) {
                ++v49;
            } else {
                int32_t v57 = i32(v56 + 0x800);
                if (v57 > 0) {
                    Num r59 = f32(v56);
                    i32(frame.sp + 0xC4) = 0;
                    f32(frame.sp + 0xC0) = r59;
                    Num r65 = f32(v56 + 4);
                    int32_t v66 = ((v57 + (int32_t)((uint32_t)v57 >> 0x1F)) >> 1) * 8 + v56;
                    f32(frame.sp + 0xC8) = r65;
                    int32_t v71 = frame.sp + i * 0x10 + 0x30;
                    Num r72 = f32(v66);
                    i32(frame.sp + 0xD4) = 0;
                    f32(frame.sp + 0xD0) = r72;
                    Num r76 = f32(v66 + 4);
                    f32(frame.sp + 0xB4) = f32(frame.sp + 0xC4);
                    f32(frame.sp + 0xD8) = r76;
                    f32(frame.sp + 0xB0) = r59 * 0.5f + r72 * 0.5f;
                    f32(frame.sp + 0xB8) = r65 * 0.5f + r76 * 0.5f;
                    int32_t v81 = i32(frame.sp + 0xB8);
                    u64(v71) = u64(frame.sp + 0xB0);
                    i32(v71 + 8) = v81;
                    ++i;
                    if ((uint32_t)v49 >= (uint32_t)7) {
                        v89 = 0x3F82D8;
                    } else {
                        int32_t v83 = v49;
                        if (v83 == 0) {
                            v89 = 0x3F82A8;
                        } else if (v83 == 1) {
                            v89 = 0x3F82B0;
                        } else if (v83 == 2) {
                            v89 = 0x3F82B8;
                        } else if (v83 == 3) {
                            v89 = 0x3F82C0;
                        } else if (v83 == 4) {
                            v89 = 0x3F82C8;
                        } else {
                            v89 = 0x3F82D0;
                        }
                    }
                    call(f_003A778C, 0x170D4C, v71 + 0xC, v89);
                    v45 = i32(self + 0xBFC);
                }
                ++v49;
            }
            if (v49 >= v45) break;
        }
    }
    return ret(call(f_00381D40, 0x170D90, i32(self + 0xC00), frame.sp, frame.sp + 0x30, i, Num(r35 - 50.0f - 10.0f - 50.0f), Num(r41 - 50.0f - 10.0f - 60.0f + 50.0f), Num(100.0f), Num(100.0f)));
}
DECOMP_PORT(00170B30, kDiffNoResult)

static void decomp_00170DB8(void) {
    Frame frame(0x30);
    int32_t v9 = call(f_002E0F10, 0x170DDC);
    call(f_0011DF78, 0x170DF4, 0x3F82E0 /* "Rank:" */, v9 + 1, 5, 3, Num(1.0f));
    int32_t v22 = call(f_002E1D98, 0x170E00);
    call(f_0011DF78, 0x170E18, 0x3F82E8 /* "Money:" */, v22, 6, 3, Num(1.0f));
    return ret(call(f_0011E030, 0x170E20, 1));
}
DECOMP_PORT(00170DB8, 0)

static void decomp_00170E38(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v4 = 0;
    int32_t v6 = 9;
    int32_t v9 = self + 0x550;
    for (;;) {
        int32_t v14 = v4 + 1;
        int32_t slot = call(f_00179920, 0x170E70, 0);
        int32_t v18 = v4 + 2;
        int32_t v20 = v4 + 3;
        int32_t car = call(f_00179A08, 0x170E80, slot);
        int32_t v29 = call(f_00151930, 0x170E8C, car, i32(v9)) != 0 ? v4 : v6;
        int32_t slot2 = call(f_00179920, 0x170E98, 0);
        v4 += 4;
        int32_t car2 = call(f_00179A08, 0x170EA4, slot2);
        int32_t v40 = call(f_00151930, 0x170EB0, car2, i32(v9 + 0xE4));
        int32_t slot3 = call(f_00179920, 0x170EBC, 0);
        int32_t car3 = call(f_00179A08, 0x170EC4, slot3);
        int32_t v54 = call(f_00151930, 0x170ED0, car3, i32(v9 + 0x1C8));
        int32_t slot4 = call(f_00179920, 0x170EDC, 0);
        int32_t car4 = call(f_00179A08, 0x170EE4, slot4);
        int32_t v66 = i32(v9 + 0x2AC);
        v9 += 0x390;
        v6 = call(f_00151930, 0x170EF4, car4, v66) != 0 ? v20 : (v54 != 0 ? v18 : (v40 != 0 ? v14 : v29));
        if (v4 >= 8) return ret(v6);
    }
}
DECOMP_PORT(00170E38, 0)

static void decomp_00170F30(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0xBF8) = 0;
    return;
}
DECOMP_PORT(00170F30, 0)

static void decomp_00170F38(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_00170E38, 0x170F4C, self);
    i32(self + 0xBF0) = v6;
    i32(self + 0xBF4) = v6;
    i32(self + 0xBF8) = 1;
    i32(0x3CDA00) = 9;
    return ret(9);
}
DECOMP_PORT(00170F38, kDiffNoResult)

static void decomp_00170F78(void) {
    Frame frame(0x40);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r13 = call_f(f_0011DC10, 0x170F9C, b);
    Num r18 = call_f(f_0011DC90, 0x170FA8, b);
    return tail(frame, f_0011B8C8, -1, 0xC, c, Num(1.0f), r13, r18);
}
DECOMP_PORT(00170F78, kDiffNoResult)

static void decomp_00170FE0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0018AA70, 0x171004, i32(self), Num(0.0f));
    call(f_0018AA68, 0x171014, i32(self), Num(1.0f));
    return tail(frame, f_0018AA80, i32(self), Num(0.0f));
}
DECOMP_PORT(00170FE0, 0)
