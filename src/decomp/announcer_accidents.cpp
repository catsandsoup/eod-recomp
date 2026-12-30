// Accidents as the announcer sees them: who hit whom, how hard, what came of it.
// Limits: 128 accidents remembered; the next is dropped with "Too many accidents!".
// State: 0x3D22B0, 0x4A15C4, 0x3D7220, 0x3D6124, 0x4A15C0, 0x4A0CEC, 0x3D22C4, 0x3D6048, 0x3D60D0, 0x4A0CCC.
// Called by: announcer, announcer_events, voices, announcer_facts.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/announcer.h"

extern "C" {
void f_00120C50(void), f_00120DA8(void), f_0012DC30(void), f_0012EDC0(void), f_0012F4F0(void), f_001BBED0(void), f_001BBEE8(void);
void f_001BC310(void), f_002010C8(void), f_0023BD58(void), f_0023E2F8(void), f_0023E7B8(void), f_0023E8D8(void), f_0023ECC0(void);
void f_00256290(void), f_00258080(void), f_002657C8(void), f_00265878(void), f_002663C0(void), f_002667E8(void), f_00266860(void);
void f_002668D0(void), f_00266A18(void), f_00266A58(void), f_00266A78(void), f_00266AD8(void), f_00266FA8(void), f_00267188(void);
void f_00267310(void), f_00267358(void), f_002679C0(void), f_002DD128(void), f_00331E48(void), f_0039BB28(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// AnnounceNode274Say
static void decomp_00262090(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40BD48);
    uint64_t v10 = u64(0x40BD50);
    u64(frame.sp) = u64(0x40BD40);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40BD60);
    uint64_t v13 = u64(0x40BD68);
    u64(frame.sp + 0x18) = u64(0x40BD58);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40BD78);
    u64(frame.sp + 0x30) = u64(0x40BD70);
    u64(frame.sp + 0x38) = v15;
    if (v6 == 0) {
        v17 = 0x3D7220;
    } else {
        v17 = 0x4A15A8;
    }
    uint64_t v20 = u64(v17 + 8);
    uint64_t v21 = u64(v17 + 0x10);
    u64(frame.sp + 0x40) = u64(v17);
    u64(frame.sp + 0x48) = v20;
    u64(frame.sp + 0x50) = v21;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x2621C4, frame.sp, 2, frame.sp + 0x80);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(00262090, 0)

// AnnounceNode271Check
static void decomp_002621F8(void) {
    int32_t v2 = u8(0xC6C80);
    int32_t i = 0;
    if (announcer::player_count() != 0) {
        for (;;) {
            int32_t v10 = announcer::player_count();
            if (u8(i + 0x4A0CE8) == v2) {
                announcer::node() = 0x113;
                return ret(0x113);
            }
            ++i;
            if (i >= v10) break;
        }
    }
    announcer::node() = 0x110;
    return ret(0x110);
}
DECOMP_PORT(002621F8, 0)

// AnnounceNode270Check
static void decomp_00262278(void) {
    Num r3 = announcer_facts::accident_force();
    if (!(r3 < 1.0f)) {
        announcer::node() = 0x10F;
        return ret_f(r3, 0x10F);
    }
    announcer::node() = 0x112;
    return ret_f(r3, 0x112);
}
DECOMP_PORT(00262278, kDiffFloatRet)

// AnnounceNode268Go
static void decomp_002622B0(void) {
    announcer::node() = 0x10E;
    return ret(0x10E);
}
DECOMP_PORT(002622B0, 0)

// AnnounceNode262Check
static void decomp_002622C0(void) {
    Frame frame(0x10);
    int32_t v19;
    int32_t v6 = announcer::car_places();
    int32_t v7 = announcer_facts::accident_other_car();
    int32_t v8 = announcer_facts::accident_car();
    if (call(f_00258080, 0x2622FC, (uint32_t)u8(v6 + v8) >= (uint32_t)u8(v6 + v7) ? v7 : v8) == 0) {
        v19 = 0x108;
    } else {
        v19 = 0x107;
    }
    announcer::node() = v19;
    return ret(v19);
}
DECOMP_PORT(002622C0, 0)

// AnnounceNode258Go
static void decomp_00262320(void) {
    announcer::node() = 0x121;
    return ret(0x121);
}
DECOMP_PORT(00262320, 0)

// AnnounceNode257Check
static void decomp_00262330(void) {
    Num r4 = announcer_facts::accident_force();
    if (!(2.6599998f < r4)) {
        announcer::node() = 0x102;
        return ret_f(r4, 0x102);
    }
    announcer::node() = 0x109;
    return ret_f(r4, 0x109);
}
DECOMP_PORT(00262330, kDiffFloatRet)

// AnnounceNode256Check
static void decomp_00262370(void) {
    Frame frame(0x20);
    int32_t v15;
    if (call(f_00258080, 0x26238C, announcer_facts::accident_car()) == 0 && call(f_00258080, 0x26239C, announcer_facts::accident_other_car()) == 0) {
        v15 = 0x101;
    } else {
        v15 = 0x106;
    }
    announcer::node() = v15;
    return ret(v15);
}
DECOMP_PORT(00262370, 0)

// AnnounceNode254Check
static void decomp_002623C8(void) {
    int32_t v2 = u8(0xC6C80);
    int32_t i = 0;
    if (announcer::player_count() != 0) {
        for (;;) {
            int32_t v10 = announcer::player_count();
            if (u8(i + 0x4A0CE8) == v2) {
                announcer::node() = 0x104;
                return ret(0x104);
            }
            ++i;
            if (i >= v10) break;
        }
    }
    announcer::node() = 0xFF;
    return ret(0xFF);
}
DECOMP_PORT(002623C8, 0)

// AnnounceNode253Check
static void decomp_00262448(void) {
    Num r3 = announcer_facts::accident_force();
    if (!(r3 < 1.0f)) {
        announcer::node() = 0xFE;
        return ret_f(r3, 0xFE);
    }
    announcer::node() = 0x103;
    return ret_f(r3, 0x103);
}
DECOMP_PORT(00262448, kDiffFloatRet)

// AnnounceNode252Check
static void decomp_00262480(void) {
    if (announcer_facts::accident_kind() != 0xB) {
        announcer::node() = 0x12D;
        return ret(0x12D);
    }
    announcer::node() = 0x115;
    return ret(0x115);
}
DECOMP_PORT(00262480, 0)

// AnnounceNode251Go
static void decomp_002624B0(void) {
    announcer::node() = 0xFC;
    return ret(0xFC);
}
DECOMP_PORT(002624B0, 0)

// AnnounceNode249Say
static void decomp_002624C0(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40BC68);
    uint64_t v10 = u64(0x40BC70);
    u64(frame.sp) = u64(0x40BC60);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40BC80);
    uint64_t v13 = u64(0x40BC88);
    u64(frame.sp + 0x18) = u64(0x40BC78);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40BC98);
    u64(frame.sp + 0x30) = u64(0x40BC90);
    u64(frame.sp + 0x38) = v15;
    if (v6 == 0) {
        v17 = 0x3D7220;
    } else {
        v17 = 0x4A15A8;
    }
    uint64_t v20 = u64(v17 + 8);
    uint64_t v21 = u64(v17 + 0x10);
    u64(frame.sp + 0x40) = u64(v17);
    u64(frame.sp + 0x48) = v20;
    u64(frame.sp + 0x50) = v21;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x2625F4, frame.sp, 2, frame.sp + 0x80);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(002624C0, 0)

// AnnounceNode248Say
static void decomp_00262628(void) {
    Frame frame(0x1A0);
    int32_t v28;
    int32_t v3 = 0x40BB60;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40BC60) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x100) = u64(v28);
            u64(frame.sp + 0x108) = v31;
            u64(frame.sp + 0x110) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x140) = u64(frame.sp + 0x100);
                u64(frame.sp + 0x148) = u64(frame.sp + 0x108);
                u64(frame.sp + 0x150) = u64(frame.sp + 0x110);
                announcer::spoke() = call(f_0023ECC0, 0x2627A0, frame.sp, 8, frame.sp + 0x140);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(00262628, 0)

// AnnounceNode247Say
static void decomp_002627D8(void) {
    Frame frame(0x100);
    int32_t v28;
    int32_t v3 = 0x40BB00;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40BB60) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x60) = u64(v28);
            u64(frame.sp + 0x68) = v31;
            u64(frame.sp + 0x70) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x262950, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0xF9;
            return ret(0xF9);
        }
    }
}
DECOMP_PORT(002627D8, 0)

// AnnounceNode246Say
static void decomp_00262988(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40BAC8);
    uint64_t v10 = u64(0x40BAD0);
    u64(frame.sp) = u64(0x40BAC0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40BAE0);
    uint64_t v13 = u64(0x40BAE8);
    u64(frame.sp + 0x18) = u64(0x40BAD8);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40BAF8);
    u64(frame.sp + 0x30) = u64(0x40BAF0);
    u64(frame.sp + 0x38) = v15;
    if (v6 == 0) {
        v17 = 0x3D7220;
    } else {
        v17 = 0x4A15A8;
    }
    uint64_t v20 = u64(v17 + 8);
    uint64_t v21 = u64(v17 + 0x10);
    u64(frame.sp + 0x40) = u64(v17);
    u64(frame.sp + 0x48) = v20;
    u64(frame.sp + 0x50) = v21;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x262ABC, frame.sp, 2, frame.sp + 0x80);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(00262988, 0)

// AnnounceNode245Check
static void decomp_00262AF0(void) {
    Frame frame(0x10);
    int32_t v19;
    int32_t v6 = announcer::car_places();
    int32_t v7 = announcer_facts::accident_other_car();
    int32_t v8 = announcer_facts::accident_car();
    if (call(f_00258080, 0x262B2C, (uint32_t)u8(v6 + v8) >= (uint32_t)u8(v6 + v7) ? v7 : v8) == 0) {
        v19 = 0xF7;
    } else {
        v19 = 0xF6;
    }
    announcer::node() = v19;
    return ret(v19);
}
DECOMP_PORT(00262AF0, 0)

// AnnounceNode244Say
static void decomp_00262B50(void) {
    Frame frame(0x160);
    int32_t v28;
    int32_t v3 = 0x40BA00;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40BAC0) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0xC0) = u64(v28);
            u64(frame.sp + 0xC8) = v31;
            u64(frame.sp + 0xD0) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                announcer::spoke() = call(f_0023ECC0, 0x262CC8, frame.sp, 6, frame.sp + 0x100);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(00262B50, 0)

// AnnounceNode243Say
static void decomp_00262D00(void) {
    Frame frame(0x120);
    int32_t v28;
    int32_t v3 = 0x40B980;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40BA00) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x80) = u64(v28);
            u64(frame.sp + 0x88) = v31;
            u64(frame.sp + 0x90) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xC0) = u64(frame.sp + 0x80);
                u64(frame.sp + 0xC8) = u64(frame.sp + 0x88);
                u64(frame.sp + 0xD0) = u64(frame.sp + 0x90);
                announcer::spoke() = call(f_0023ECC0, 0x262E78, frame.sp, 4, frame.sp + 0xC0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(00262D00, 0)

// AnnounceNode241Check
static void decomp_00262EB0(void) {
    Num r4 = announcer_facts::accident_force();
    if (!(2.6599998f <= r4)) {
        announcer::node() = 0xF2;
        return ret_f(r4, 0xF2);
    }
    announcer::node() = 0xF8;
    return ret_f(r4, 0xF8);
}
DECOMP_PORT(00262EB0, kDiffFloatRet)

// AnnounceNode240Check
static void decomp_00262EF0(void) {
    Frame frame(0x20);
    int32_t v15;
    if (call(f_00258080, 0x262F0C, announcer_facts::accident_car()) == 0 && call(f_00258080, 0x262F1C, announcer_facts::accident_other_car()) == 0) {
        v15 = 0xF1;
    } else {
        v15 = 0xF5;
    }
    announcer::node() = v15;
    return ret(v15);
}
DECOMP_PORT(00262EF0, 0)

// AnnounceNode239Check
static void decomp_00262F48(void) {
    Num r4 = announcer_facts::accident_force();
    if (!(r4 < 2.6599998f)) {
        announcer::node() = 0xF0;
        return ret_f(r4, 0xF0);
    }
    announcer::node() = 0xF4;
    return ret_f(r4, 0xF4);
}
DECOMP_PORT(00262F48, kDiffFloatRet)

// AnnounceNode238Check
static void decomp_00262F88(void) {
    Num r3 = announcer_facts::accident_force();
    if (!(r3 < 1.0f)) {
        announcer::node() = 0xEF;
        return ret_f(r3, 0xEF);
    }
    announcer::node() = 0xF3;
    return ret_f(r3, 0xF3);
}
DECOMP_PORT(00262F88, kDiffFloatRet)

// AnnounceNode237Go
static void decomp_00262FC0(void) {
    announcer::node() = 0xEE;
    return ret(0xEE);
}
DECOMP_PORT(00262FC0, 0)

// AnnounceNode236Say
static void decomp_00262FD0(void) {
    Frame frame(0x140);
    int32_t v28;
    int32_t v3 = 0x40B8E0;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40B980) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0xA0) = u64(v28);
            u64(frame.sp + 0xA8) = v31;
            u64(frame.sp + 0xB0) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x263148, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(00262FD0, 0)

// AnnounceNode235Say
static void decomp_00263180(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40B8A8);
    uint64_t v10 = u64(0x40B8B0);
    u64(frame.sp) = u64(0x40B8A0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40B8C0);
    uint64_t v13 = u64(0x40B8C8);
    u64(frame.sp + 0x18) = u64(0x40B8B8);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40B8D8);
    u64(frame.sp + 0x30) = u64(0x40B8D0);
    u64(frame.sp + 0x38) = v15;
    if (v6 == 0) {
        v17 = 0x3D7220;
    } else {
        v17 = 0x4A15A8;
    }
    uint64_t v20 = u64(v17 + 8);
    uint64_t v21 = u64(v17 + 0x10);
    u64(frame.sp + 0x40) = u64(v17);
    u64(frame.sp + 0x48) = v20;
    u64(frame.sp + 0x50) = v21;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x2632B4, frame.sp, 2, frame.sp + 0x80);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(00263180, 0)

// AnnounceNode233Say
static void decomp_002632E8(void) {
    Frame frame(0x120);
    int32_t v28;
    int32_t v3 = 0x40B800;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40B880) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x80) = u64(v28);
            u64(frame.sp + 0x88) = v31;
            u64(frame.sp + 0x90) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xC0) = u64(frame.sp + 0x80);
                u64(frame.sp + 0xC8) = u64(frame.sp + 0x88);
                u64(frame.sp + 0xD0) = u64(frame.sp + 0x90);
                announcer::spoke() = call(f_0023ECC0, 0x263460, frame.sp, 4, frame.sp + 0xC0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(002632E8, 0)

// AnnounceNode231Check
static void decomp_00263498(void) {
    int32_t v2 = announcer::lap_count();
    if ((v2 + (int32_t)((uint32_t)v2 >> 0x1F)) >> 1 >= announcer::laps_to_go()) {
        announcer::node() = 0xE8;
        return ret(0xE8);
    }
    announcer::node() = 0xEC;
    return ret(0xEC);
}
DECOMP_PORT(00263498, 0)

// AnnounceNode229Check
static void decomp_002634D8(void) {
    int32_t v2 = u8(0xC6C80);
    int32_t i = 0;
    if (announcer::player_count() != 0) {
        for (;;) {
            int32_t v10 = announcer::player_count();
            if (u8(i + 0x4A0CE8) == v2) {
                announcer::node() = 0xEA;
                return ret(0xEA);
            }
            ++i;
            if (i >= v10) break;
        }
    }
    announcer::node() = 0xE6;
    return ret(0xE6);
}
DECOMP_PORT(002634D8, 0)

// AnnounceNode228Check
static void decomp_00263558(void) {
    Num r3 = announcer_facts::accident_force();
    if (!(r3 < 1.0f)) {
        announcer::node() = 0x13B;
        return ret_f(r3, 0x13B);
    }
    announcer::node() = 0xE9;
    return ret_f(r3, 0xE9);
}
DECOMP_PORT(00263558, kDiffFloatRet)

// AnnounceNode227Check
static void decomp_00263590(void) {
    if (announcer_facts::accident_kind() != 0xB) {
        announcer::node() = 0x12F;
        return ret(0x12F);
    }
    announcer::node() = 0x115;
    return ret(0x115);
}
DECOMP_PORT(00263590, 0)

// AnnounceNode226Go
static void decomp_002635C0(void) {
    announcer::node() = 0xE3;
    return ret(0xE3);
}
DECOMP_PORT(002635C0, 0)

// AnnounceNode225Say
static void decomp_002635D0(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40B7A8);
    uint64_t v10 = u64(0x40B7B0);
    u64(frame.sp) = u64(0x40B7A0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40B7B8);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x2636C4, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(002635D0, 0)

// AnnounceNode224Say
static void decomp_002636F8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40B788);
    uint64_t v10 = u64(0x40B790);
    u64(frame.sp) = u64(0x40B780);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40B798);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x2637EC, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(002636F8, 0)

// AnnounceNode222Say
static void decomp_00263820(void) {
    Frame frame(0x100);
    int32_t v28;
    int32_t v3 = 0x40B720;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40B780) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x60) = u64(v28);
            u64(frame.sp + 0x68) = v31;
            u64(frame.sp + 0x70) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x263998, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(00263820, 0)

// AnnounceNode221Say
static void decomp_002639D0(void) {
    Frame frame(0x100);
    int32_t v28;
    int32_t v3 = 0x40B6C0;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40B720) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x60) = u64(v28);
            u64(frame.sp + 0x68) = v31;
            u64(frame.sp + 0x70) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x263B48, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(002639D0, 0)

// AnnounceNode220Check
static void decomp_00263B80(void) {
    int32_t v2 = announcer::lap_count();
    if ((v2 + (int32_t)((uint32_t)v2 >> 0x1F)) >> 1 >= announcer::laps_to_go()) {
        announcer::node() = 0xDD;
        return ret(0xDD);
    }
    announcer::node() = 0xE1;
    return ret(0xE1);
}
DECOMP_PORT(00263B80, 0)

// AnnounceNode219Check
static void decomp_00263BC0(void) {
    int32_t v2 = u8(0xC6C80);
    int32_t i = 0;
    if (announcer::player_count() != 0) {
        for (;;) {
            int32_t v10 = announcer::player_count();
            if (u8(i + 0x4A0CE8) == v2) {
                announcer::node() = 0xE0;
                return ret(0xE0);
            }
            ++i;
            if (i >= v10) break;
        }
    }
    announcer::node() = 0xDC;
    return ret(0xDC);
}
DECOMP_PORT(00263BC0, 0)

// AnnounceNode217Check
static void decomp_00263C40(void) {
    Num r3 = announcer_facts::accident_force();
    if (!(r3 < 1.0f)) {
        announcer::node() = 0xDA;
        return ret_f(r3, 0xDA);
    }
    announcer::node() = 0xDE;
    return ret_f(r3, 0xDE);
}
DECOMP_PORT(00263C40, kDiffFloatRet)

// AnnounceNode216Check
static void decomp_00263C78(void) {
    if (announcer_facts::accident_kind() != 0xB) {
        announcer::node() = 0x143;
        return ret(0x143);
    }
    announcer::node() = 0x115;
    return ret(0x115);
}
DECOMP_PORT(00263C78, 0)

// AnnounceNode215Go
static void decomp_00263CA8(void) {
    announcer::node() = 0xD8;
    return ret(0xD8);
}
DECOMP_PORT(00263CA8, 0)

// AnnounceNode212Say
static void decomp_00263CB8(void) {
    Frame frame(0x140);
    int32_t v28;
    int32_t v3 = 0x40B560;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40B600) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0xA0) = u64(v28);
            u64(frame.sp + 0xA8) = v31;
            u64(frame.sp + 0xB0) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x263E30, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(00263CB8, 0)

// AnnounceNode211Say
static void decomp_00263E68(void) {
    Frame frame(0x100);
    int32_t v28;
    int32_t v3 = 0x40B500;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40B560) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x60) = u64(v28);
            u64(frame.sp + 0x68) = v31;
            u64(frame.sp + 0x70) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x263FE0, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(00263E68, 0)

// AnnounceNode209Say
static void decomp_00264018(void) {
    Frame frame(0x100);
    int32_t v28;
    int32_t v3 = 0x40B440;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40B4A0) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x60) = u64(v28);
            u64(frame.sp + 0x68) = v31;
            u64(frame.sp + 0x70) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x264190, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(00264018, 0)

// AnnounceNode208Say
static void decomp_002641C8(void) {
    Frame frame(0x140);
    int32_t v28;
    int32_t v3 = 0x40B3A0;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40B440) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0xA0) = u64(v28);
            u64(frame.sp + 0xA8) = v31;
            u64(frame.sp + 0xB0) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x264340, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x12B;
            return ret(0x12B);
        }
    }
}
DECOMP_PORT(002641C8, 0)

// AnnounceNode207Check
static void decomp_00264378(void) {
    Frame frame(0x10);
    int32_t v16;
    int32_t v4 = call(f_0023E7B8, 0x264388, 1);
    if ((announcer_facts::accident_car() == v4 || announcer_facts::accident_other_car() == v4) && call(f_00120C50, 0x2643B4) > 0) {
        v16 = 0xD5;
    } else {
        v16 = 0xD0;
    }
    announcer::node() = v16;
    return ret(v16);
}
DECOMP_PORT(00264378, 0)

// AnnounceNode205Check
static void decomp_002643D8(void) {
    int32_t v3 = announcer::car_places();
    if (u8(v3 + announcer_facts::accident_car()) != 1 && u8(v3 + announcer_facts::accident_other_car()) != 1) {
        announcer::node() = 0xCE;
        return ret(0xCE);
    }
    announcer::node() = 0xD3;
    return ret(0xD3);
}
DECOMP_PORT(002643D8, 0)

// AnnounceNode204Check
static void decomp_00264430(void) {
    int32_t v2 = u8(0xC6C80);
    int32_t i = 0;
    if (announcer::player_count() != 0) {
        for (;;) {
            int32_t v10 = announcer::player_count();
            if (u8(i + 0x4A0CE8) == v2) {
                announcer::node() = 0xD2;
                return ret(0xD2);
            }
            ++i;
            if (i >= v10) break;
        }
    }
    announcer::node() = 0xCD;
    return ret(0xCD);
}
DECOMP_PORT(00264430, 0)

// AnnounceNode203Check
static void decomp_002644B0(void) {
    Num r3 = announcer_facts::accident_force();
    if (!(r3 < 1.0f)) {
        announcer::node() = 0xCC;
        return ret_f(r3, 0xCC);
    }
    announcer::node() = 0xD1;
    return ret_f(r3, 0xD1);
}
DECOMP_PORT(002644B0, kDiffFloatRet)

// AnnounceNode202Check
static void decomp_002644E8(void) {
    if (announcer_facts::accident_kind() != 0xB) {
        announcer::node() = 0xCB;
        return ret(0xCB);
    }
    announcer::node() = 0x115;
    return ret(0x115);
}
DECOMP_PORT(002644E8, 0)

// AnnounceNode201Go
static void decomp_00264518(void) {
    announcer::node() = 0xCA;
    return ret(0xCA);
}
DECOMP_PORT(00264518, 0)

// AnnounceNode190Check
static void decomp_00264528(void) {
    Frame frame(0x10);
    int32_t v18;
    int32_t v4 = call(f_0023E7B8, 0x264538, 1);
    int32_t v9 = announcer::car_places();
    if ((uint32_t)u8(v9 + v4) >= (uint32_t)u8(v9 + announcer_facts::car())) {
        v18 = 0xC7;
    } else {
        v18 = 0x4C;
    }
    announcer::node() = v18;
    return ret(v18);
}
DECOMP_PORT(00264528, 0)

// AnnounceNode132Check
static void decomp_00264580(void) {
    Frame frame(0x10);
    int32_t v7;
    if (call(f_00120C50, 0x264590) <= 0) {
        v7 = 0x40;
    } else {
        v7 = 0x3F;
    }
    announcer::node() = v7;
    return ret(v7);
}
DECOMP_PORT(00264580, 0)

// AnnounceNode131Check
static void decomp_002645B8(void) {
    Frame frame(0x10);
    int32_t v7;
    if (call(f_00120C50, 0x2645C8) <= 0) {
        v7 = 0x40;
    } else {
        v7 = 0x3E;
    }
    announcer::node() = v7;
    return ret(v7);
}
DECOMP_PORT(002645B8, 0)

// AnnounceNode130Check
static void decomp_002645F0(void) {
    Frame frame(0x10);
    int32_t v7;
    if (call(f_00120C50, 0x264600) <= 0) {
        v7 = 0x40;
    } else {
        v7 = 0x3B;
    }
    announcer::node() = v7;
    return ret(v7);
}
DECOMP_PORT(002645F0, 0)

// AnnounceNode129Check
static void decomp_00264628(void) {
    if (announcer::laps_to_go() != 0) {
        announcer::node() = 0x62;
        return ret(0x62);
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00264628, 0)

// AnnounceNode128Check
static void decomp_00264650(void) {
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        announcer::node() = 0x69;
        return ret(0x69);
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00264650, 0)

// AnnounceNode127Check
static void decomp_00264690(void) {
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        announcer::node() = 0x68;
        return ret(0x68);
    }
    announcer::node() = 0x80;
    return ret(0x80);
}
DECOMP_PORT(00264690, 0)

// AnnounceNode126Check
static void decomp_002646D0(void) {
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        announcer::node() = 0x65;
        return ret(0x65);
    }
    announcer::node() = 0x7F;
    return ret(0x7F);
}
DECOMP_PORT(002646D0, 0)

// AnnounceNode125Check
static void decomp_00264710(void) {
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        announcer::node() = 0x6A;
        return ret(0x6A);
    }
    announcer::node() = 0x7E;
    return ret(0x7E);
}
DECOMP_PORT(00264710, 0)

// AnnounceNode124Check
static void decomp_00264750(void) {
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        announcer::node() = 0x23;
        return ret(0x23);
    }
    announcer::node() = 0x41;
    return ret(0x41);
}
DECOMP_PORT(00264750, 0)

// AnnounceNode123Check
static void decomp_00264790(void) {
    Num r12 = to_float(quotient(announcer::laps_to_go(), announcer::lap_count()));
    Num r13 = 1.0f - r12;
    if (0.25f <= r13) {
        r12 = 0.75f;
        if (r13 <= 0.75f) {
            announcer::node() = 0x80;
            return ret_f(r12, 0x80);
        }
    }
    announcer::node() = -1;
    return ret_f(r12, -1);
}
DECOMP_PORT(00264790, kDiffFloatRet)

// AnnounceNode122Go
static void decomp_00264810(void) {
    announcer::node() = 0x65;
    return ret(0x65);
}
DECOMP_PORT(00264810, 0)

// AnnounceNode117Check
static void decomp_00264820(void) {
    int32_t v3 = announcer::car_count();
    Num r11 = to_float(v3) * 0.25f;
    if (u8(announcer::car_places() + announcer_facts::car()) < v3 - to_int(r11)) {
        announcer::node() = 0x77;
        return ret_f(r11, 0x77);
    }
    announcer::node() = 0x76;
    return ret_f(r11, 0x76);
}
DECOMP_PORT(00264820, kDiffFloatRet)

// AnnounceNode113Check
static void decomp_00264890(void) {
    if ((uint32_t)u8(announcer::car_places() + announcer_facts::car()) >= (uint32_t)6) {
        announcer::node() = 0x73;
        return ret(0x73);
    }
    announcer::node() = 0x72;
    return ret(0x72);
}
DECOMP_PORT(00264890, 0)

// AnnounceNode109Check
static void decomp_002648D0(void) {
    Frame frame(0x10);
    int32_t v9;
    if (call(f_00258080, 0x2648E8, announcer_facts::other_car()) == 0) {
        v9 = 0x6F;
    } else {
        v9 = 0x6E;
    }
    announcer::node() = v9;
    return ret(v9);
}
DECOMP_PORT(002648D0, 0)

// AnnounceNode107Check
static void decomp_00264910(void) {
    if (u8(announcer::car_places() + announcer_facts::car()) != 1) {
        announcer::node() = 0x6D;
        return ret(0x6D);
    }
    announcer::node() = 0x6C;
    return ret(0x6C);
}
DECOMP_PORT(00264910, 0)

// AnnounceNode106Go
static void decomp_00264950(void) {
    announcer::node() = 0x6B;
    return ret(0x6B);
}
DECOMP_PORT(00264950, 0)

// AnnounceNode105Say
static void decomp_00264960(void) {
    Frame frame(0x140);
    int32_t v28;
    int32_t v3 = 0x40B2B0;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40B350 /* "=======================CRASHCRASHCRASH======================" */) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0xA0) = u64(v28);
            u64(frame.sp + 0xA8) = v31;
            u64(frame.sp + 0xB0) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x264AD8, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00264960, 0)

// AnnounceNode104Say
static void decomp_00264B10(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40B278);
    uint64_t v10 = u64(0x40B280);
    u64(frame.sp) = u64(0x40B270);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40B290);
    uint64_t v13 = u64(0x40B298);
    u64(frame.sp + 0x18) = u64(0x40B288);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40B2A8);
    u64(frame.sp + 0x30) = u64(0x40B2A0);
    u64(frame.sp + 0x38) = v15;
    if (v6 == 0) {
        v17 = 0x3D7220;
    } else {
        v17 = 0x4A15A8;
    }
    uint64_t v20 = u64(v17 + 8);
    uint64_t v21 = u64(v17 + 0x10);
    u64(frame.sp + 0x40) = u64(v17);
    u64(frame.sp + 0x48) = v20;
    u64(frame.sp + 0x50) = v21;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x264C44, frame.sp, 2, frame.sp + 0x80);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00264B10, 0)

// AnnounceNode102Say
static void decomp_00264C78(void) {
    Frame frame(0x2A0);
    int32_t v28;
    int32_t v3 = 0x40B070;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40B270) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x200) = u64(v28);
            u64(frame.sp + 0x208) = v31;
            u64(frame.sp + 0x210) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x240) = u64(frame.sp + 0x200);
                u64(frame.sp + 0x248) = u64(frame.sp + 0x208);
                u64(frame.sp + 0x250) = u64(frame.sp + 0x210);
                announcer::spoke() = call(f_0023ECC0, 0x264DF0, frame.sp, 0x10, frame.sp + 0x240);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00264C78, 0)

// AnnounceNode101Pick
static void decomp_00264E28(void) {
    Frame frame(0x10);
    int32_t roll = call(f_0012F4F0, 0x264E3C, 5, 0x63);
    int32_t v11 = 0x66;
    if (roll + 1 >= 0x21) {
        if (roll + 1 >= 0x42) {
            v11 = -1;
        } else {
            v11 = 0x7B;
        }
    }
    announcer::node() = v11;
    return ret(v11);
}
DECOMP_PORT(00264E28, 0)

// AnnounceNode99Go
static void decomp_00264E80(void) {
    announcer::node() = 0x230;
    return ret(0x230);
}
DECOMP_PORT(00264E80, 0)

// AnnounceNode98Pick
static void decomp_00264E90(void) {
    Frame frame(0x10);
    int32_t roll = call(f_0012F4F0, 0x264EA4, 5, 0x64);
    int32_t v11 = 0x63;
    if (roll + 1 >= 0x19) {
        v11 = 0x7D;
        if (roll + 1 >= 0x32) {
            if (roll + 1 >= 0x4B) {
                v11 = -1;
            } else {
                v11 = 0x7E;
            }
        }
    }
    announcer::node() = v11;
    return ret(v11);
}
DECOMP_PORT(00264E90, 0)

// AnnounceNode97Go
static void decomp_00264EF8(void) {
    announcer::node() = 0x81;
    return ret(0x81);
}
DECOMP_PORT(00264EF8, 0)

// AnnounceNode92Check
static void decomp_00264F08(void) {
    Num r3 = f32(0x3D6058);
    if (!(700.0f < r3)) {
        announcer::node() = 0x60;
        return ret_f(r3, 0x60);
    }
    announcer::node() = 0x5F;
    return ret_f(r3, 0x5F);
}
DECOMP_PORT(00264F08, kDiffFloatRet)

// AnnounceNode91Check
static void decomp_00264F40(void) {
    Num r4 = f32(0x3D6058);
    if (!(1500.0f < r4)) {
        announcer::node() = 0x5C;
        return ret_f(r4, 0x5C);
    }
    announcer::node() = 0x5E;
    return ret_f(r4, 0x5E);
}
DECOMP_PORT(00264F40, kDiffFloatRet)

// AnnounceNode90Check
static void decomp_00264F80(void) {
    Num r4 = f32(0x3D6058);
    if (!(0.1f < r4)) {
        announcer::node() = 0x5D;
        return ret_f(r4, 0x5D);
    }
    announcer::node() = 0x5B;
    return ret_f(r4, 0x5B);
}
DECOMP_PORT(00264F80, kDiffFloatRet)

// AnnounceNode83Check
static void decomp_00264FC0(void) {
    Frame frame(0x30);
    int32_t v14;
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        int32_t v16 = call(f_001BC310, 0x265008, announcer_facts::car());
        v14 = 0x22B;
        if (u8(announcer::car_places() + announcer_facts::car()) >= v16 + 1) v14 = 0x52;
    } else {
        v14 = 0x5A;
    }
    announcer::node() = v14;
    return ret(v14);
}
DECOMP_PORT(00264FC0, 0)

// AnnounceNode82Check
static void decomp_00265048(void) {
    Frame frame(0x20);
    int32_t v17;
    int32_t v6 = call(f_001BC310, 0x265060, announcer_facts::car());
    if (v6 + 1 >= u8(announcer::car_places() + announcer_facts::car())) {
        v17 = 0x56;
    } else {
        v17 = 0x54;
    }
    announcer::node() = v17;
    return ret(v17);
}
DECOMP_PORT(00265048, 0)

// AnnounceNode71Check
static void decomp_002650A8(void) {
    Frame frame(0x10);
    int32_t v18;
    int32_t v4 = call(f_0023E7B8, 0x2650B8, 1);
    int32_t v9 = announcer::car_places();
    if ((uint32_t)u8(v9 + v4) >= (uint32_t)u8(v9 + announcer_facts::car())) {
        v18 = 0x4E;
    } else {
        v18 = 0x4D;
    }
    announcer::node() = v18;
    return ret(v18);
}
DECOMP_PORT(002650A8, 0)

// AnnounceNode70Check
static void decomp_00265100(void) {
    Frame frame(0x10);
    int32_t v19;
    int32_t v4 = call(f_0023E7B8, 0x265110, 1);
    int32_t v9 = announcer::car_places();
    int32_t v15 = u8(v9 + v4) - u8(v9 + announcer_facts::car());
    if (v15 < 0) v15 = 0 - v15;
    if (v15 >= 6) {
        v19 = 0x47;
    } else {
        v19 = 0xBE;
    }
    announcer::node() = v19;
    return ret(v19);
}
DECOMP_PORT(00265100, 0)

// AnnounceNode67Go
static void decomp_00265168(void) {
    announcer::node() = 0x44;
    return ret(0x44);
}
DECOMP_PORT(00265168, 0)

// AnnounceNode66Check
static void decomp_00265178(void) {
    int32_t v2 = announcer_facts::car();
    if (u8(announcer::car_places() + v2) != u8(v2 + 0xC6E30)) {
        announcer::node() = 0x43;
        return ret(0x43);
    }
    announcer::node() = 0x48;
    return ret(0x48);
}
DECOMP_PORT(00265178, 0)

// AnnounceNode65Go
static void decomp_002651C0(void) {
    announcer::node() = 0x242;
    return ret(0x242);
}
DECOMP_PORT(002651C0, 0)

// AnnounceNode64Go
static void decomp_002651D0(void) {
    announcer::node() = 0x61;
    return ret(0x61);
}
DECOMP_PORT(002651D0, 0)

// AnnounceNode63Go
static void decomp_002651E0(void) {
    announcer::node() = 0x61;
    return ret(0x61);
}
DECOMP_PORT(002651E0, 0)

// AnnounceNode62Go
static void decomp_002651F0(void) {
    announcer::node() = 0x61;
    return ret(0x61);
}
DECOMP_PORT(002651F0, 0)

// AnnounceNode58Check
static void decomp_00265200(void) {
    Frame frame(0x20);
    int32_t v20;
    int32_t v7 = call(f_001BC310, 0x26521C, announcer_facts::other_car());
    if (u8(announcer::car_places() + announcer_facts::other_car()) - v7 + 1 < 6) {
        v20 = 0x82;
    } else {
        v20 = 0x3D;
    }
    announcer::node() = v20;
    return ret(v20);
}
DECOMP_PORT(00265200, 0)

// AnnounceNode57Check
static void decomp_00265268(void) {
    Frame frame(0x20);
    int32_t v18;
    int32_t v6 = call(f_001BC310, 0x265280, announcer_facts::car());
    if (v6 - (u8(announcer::car_places() + announcer_facts::car()) - 1) < 6) {
        v18 = 0x3A;
    } else {
        v18 = 0x3C;
    }
    announcer::node() = v18;
    return ret(v18);
}
DECOMP_PORT(00265268, 0)

// AnnounceNode56Go
static void decomp_002652C8(void) {
    announcer::node() = 0x22D;
    return ret(0x22D);
}
DECOMP_PORT(002652C8, 0)

// AnnounceNode55Go
static void decomp_002652D8(void) {
    announcer::node() = 0x30;
    return ret(0x30);
}
DECOMP_PORT(002652D8, 0)

// AnnounceNode54Go
static void decomp_002652E8(void) {
    announcer::node() = 0x37;
    return ret(0x37);
}
DECOMP_PORT(002652E8, 0)

// AnnounceNode53Go
static void decomp_002652F8(void) {
    announcer::node() = 0x36;
    return ret(0x36);
}
DECOMP_PORT(002652F8, 0)

// AnnounceNode48Go
static void decomp_00265308(void) {
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00265308, 0)

// AnnounceNode47Go
static void decomp_00265318(void) {
    announcer::node() = 0x30;
    return ret(0x30);
}
DECOMP_PORT(00265318, 0)

// AnnounceNode45Go
static void decomp_00265328(void) {
    announcer::node() = 0x30;
    return ret(0x30);
}
DECOMP_PORT(00265328, 0)

// AnnounceNode44Check
static void decomp_00265338(void) {
    if ((uint32_t)u8(announcer::car_places() + announcer_facts::other_car()) >= (uint32_t)(int32_t)((uint32_t)announcer::car_count() >> 1)) {
        announcer::node() = 0xC4;
        return ret(0xC4);
    }
    announcer::node() = 0xC3;
    return ret(0xC3);
}
DECOMP_PORT(00265338, 0)

// AnnounceNode39Check
static void decomp_00265380(void) {
    if ((uint32_t)u8(announcer::car_places() + announcer_facts::car()) >= (uint32_t)(int32_t)((uint32_t)announcer::car_count() >> 1)) {
        announcer::node() = 0x28;
        return ret(0x28);
    }
    announcer::node() = 0x2E;
    return ret(0x2E);
}
DECOMP_PORT(00265380, 0)

// AnnounceNode35Check
static void decomp_002653C8(void) {
    int32_t v2 = u8(0xC6C80);
    int32_t i = 0;
    if (announcer::player_count() != 0) {
        for (;;) {
            int32_t v10 = announcer::player_count();
            if (u8(i + 0x4A0CE8) == v2) {
                announcer::node() = 0x29;
                return ret(0x29);
            }
            ++i;
            if (i >= v10) break;
        }
    }
    announcer::node() = 0x24;
    return ret(0x24);
}
DECOMP_PORT(002653C8, 0)

// AnnounceNode34Go
static void decomp_00265448(void) {
    announcer::node() = 0x7C;
    return ret(0x7C);
}
DECOMP_PORT(00265448, 0)

// AnnounceNode27Go
static void decomp_00265458(void) {
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00265458, 0)

// AnnounceNode21Check
static void decomp_00265468(void) {
    int32_t v2 = announcer_facts::car();
    int32_t i = 0;
    if (announcer::player_count() != 0) {
        for (;;) {
            int32_t v10 = announcer::player_count();
            if (u8(i + 0x4A0CE8) == v2) {
                announcer::node() = 0x18;
                return ret(0x18);
            }
            ++i;
            if (i >= v10) break;
        }
    }
    announcer::node() = 0x19;
    return ret(0x19);
}
DECOMP_PORT(00265468, 0)

// AnnounceNode20Check
static void decomp_002654E8(void) {
    Frame frame(0x10);
    int32_t v7;
    if (call(f_00120C50, 0x2654F8) <= 0) {
        v7 = 0x41;
    } else {
        v7 = 0x16;
    }
    announcer::node() = v7;
    return ret(v7);
}
DECOMP_PORT(002654E8, 0)

// AnnounceNode19Check
static void decomp_00265520(void) {
    if (announcer::laps_to_go() > 0) {
        announcer::node() = 0x14;
        return ret(0x14);
    }
    announcer::node() = 2;
    return ret(2);
}
DECOMP_PORT(00265520, 0)

// AnnounceNode18Go
static void decomp_00265548(void) {
    announcer::node() = 0x13;
    return ret(0x13);
}
DECOMP_PORT(00265548, 0)

// AnnounceNode11Check
static void decomp_00265558(void) {
    if (u8(announcer::car_places() + announcer_facts::car()) != 1) {
        announcer::node() = 6;
        return ret(6);
    }
    announcer::node() = 0x10;
    return ret(0x10);
}
DECOMP_PORT(00265558, 0)

// AnnounceNode7Go
static void decomp_00265598(void) {
    announcer::node() = 8;
    return ret(8);
}
DECOMP_PORT(00265598, 0)

// AnnounceNode6Check
static void decomp_002655A8(void) {
    Frame frame(0x10);
    int32_t v7;
    if (call(f_00120C50, 0x2655B8) <= 0) {
        v7 = 7;
    } else {
        v7 = 0xC;
    }
    announcer::node() = v7;
    return ret(v7);
}
DECOMP_PORT(002655A8, 0)

// AnnounceNode5Check
static void decomp_002655E0(void) {
    int32_t v2 = announcer_facts::other_car();
    int32_t i = 0;
    if (announcer::player_count() != 0) {
        for (;;) {
            int32_t v10 = announcer::player_count();
            if (u8(i + 0x4A0CE8) == v2) {
                announcer::node() = 0xB;
                return ret(0xB);
            }
            ++i;
            if (i >= v10) break;
        }
    }
    announcer::node() = 6;
    return ret(6);
}
DECOMP_PORT(002655E0, 0)

// AnnounceNode4Check
static void decomp_00265660(void) {
    Frame frame(0x10);
    int32_t v7;
    if (call(f_00120C50, 0x265670) <= 0) {
        v7 = 5;
    } else {
        v7 = 0xA;
    }
    announcer::node() = v7;
    return ret(v7);
}
DECOMP_PORT(00265660, 0)

// AnnounceNode3Check
static void decomp_00265698(void) {
    Frame frame(0x20);
    int32_t v13;
    int32_t v4 = call(f_00120DA8, 0x2656AC);
    if (call(f_00120C50, 0x2656B4) != v4 - 1) {
        v13 = 4;
    } else {
        v13 = 9;
    }
    announcer::node() = v13;
    return ret(v13);
}
DECOMP_PORT(00265698, 0)

// AnnounceNode2Go
static void decomp_002656E0(void) {
    announcer::node() = 3;
    return ret(3);
}
DECOMP_PORT(002656E0, 0)

// AnnounceNode1Go
static void decomp_002656F0(void) {
    announcer::node() = 0x384;
    return ret(0x384);
}
DECOMP_PORT(002656F0, 0)

// AccidentEventAdd
static void decomp_00265700(void) {
    Frame frame(0x70);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    uint64_t v13 = u64(b + 8);
    uint64_t v14 = u64(b + 0x10);
    u64(frame.sp) = u64(b);
    u64(frame.sp + 8) = v13;
    u64(frame.sp + 0x10) = v14;
    int32_t v15 = i32(f);
    if (v15 == 0) {
        v15 = 0;
        if (d > 0) {
            u64(frame.sp + 0x20) = u64(frame.sp);
            u64(frame.sp + 0x28) = u64(frame.sp + 8);
            u64(frame.sp + 0x30) = u64(frame.sp + 0x10);
            v15 = call(f_0023ECC0, 0x26579C, c, d, frame.sp + 0x20);
            announcer::event() = 0;
        }
        i32(e) = 0;
        i32(f) = v15;
    }
    return ret(v15);
}
DECOMP_PORT(00265700, 0)

// AccidentListClear
static void decomp_002657C8(void) {
    const int32_t self = arg(0);
    Num r2 = announcer::race_time();
    i32(self + 0x3C1C) = -1;
    accident_list::since(self) = r2;
    i32(self + 0x3C14) = 0;
    accident_list::count(self) = 0;
    i32(self + 0x3C10) = 0;
    i32(self + 0x3C18) = 0;
    return ret(-1);
}
DECOMP_PORT(002657C8, kDiffNoResult)

// AccidentListAge
static void decomp_002657F0(void) {
    const int32_t self = arg(0);
    int32_t v16;
    if (accident_list::is_told(self) != 0 && 5.0f < announcer::silence()) accident_list::is_told(self) = 0;
    Num r9 = accident_list::since(self);
    Num r10 = announcer::race_time();
    if (0.75f <= r10 - r9) {
        v16 = accident_list::is_told(self);
    } else {
        if (!(r10 < r9)) return ret(0x4A0000);
        v16 = accident_list::is_told(self);
    }
    if (v16 == 0) return tail(f_00265878, self);
    return tail(f_002657C8, self);
}
DECOMP_PORT(002657F0, kDiffNoResult)

// AccidentListUpdate
static void decomp_00265878(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = self;
    if (accident_list::count(self) > 0 && i32(self + 0x3C1C) >= 0) {
        if (call(f_00266A78, 0x2658AC, 2) != 0) {
            if (announcer::is_race() != 0 && accident_list::count(self) >= 0x80) {
                call(f_0023E2F8, 0x265970, 0xD, 1, 0, 0, 0, 0, 0, 0);
            } else {
                call(f_00266FA8, 0x2658D8, self);
                if (call(f_00266A18, 0x2658F4) != 0) {
                    if (~announcer::node() == 0) {
                        int32_t v62 = self + i32(self + 0x3C1C) * 0x78;
                        call(f_0023E2F8, 0x265944, 1, 1, 0, i32(v62 + 8), i32(v62 + 0x38), 0, 0, 0);
                        announcer::is_silenced() = 0;
                    }
                }
            }
            accident_list::is_told(self) = 1;
        }
        v8 = self;
    }
    return tail(frame, f_002657C8, v8);
}
DECOMP_PORT(00265878, kDiffNoResult)

// AccidentListAdd
static void decomp_00265990(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    int32_t driver6;
    int32_t v264;
    uint64_t v268;
    uint64_t v269;
    uint64_t v270;
    int32_t v273;
    int32_t v279;
    int32_t driver7;
    int32_t contest_car;
    int32_t v287;
    int32_t v33;
    int32_t driver8;
    int32_t contest_car2;
    int32_t v303;
    int32_t v51;
    int32_t v308;
    int32_t v59;
    int32_t v61;
    int32_t v62;
    int32_t v63;
    int32_t v320;
    int32_t v321;
    int32_t v68;
    int32_t v329;
    int32_t v74;
    int32_t v75;
    Num r333;
    int32_t v335;
    int32_t i;
    int32_t v85;
    int32_t v346;
    Num r357;
    int32_t v358;
    int32_t v366;
    int32_t v111;
    int32_t v117;
    int32_t v120;
    Num r132;
    int32_t driver;
    int32_t v142;
    int32_t v399;
    int32_t v406;
    int32_t driver2;
    int32_t v417;
    int32_t v164;
    Num r168;
    Num r169;
    Num r170;
    int32_t v427;
    Num r184;
    int32_t v441;
    int32_t j;
    int32_t driver3;
    int32_t v194;
    int32_t driver4;
    int32_t v465;
    int32_t v216;
    int32_t v475;
    Num r220;
    Num r221;
    Num r222;
    int32_t v479;
    int32_t v482;
    int32_t driver5;
    int32_t v242;
    uint64_t v247;
    uint64_t v248;
    uint64_t v249;
    contest_car = call(f_001BBED0, 0x2659E4, c);
    v33 = call_at(i32(i32(contest_car) + 0x1C), 0x2659F8, contest_car);
    if (call(f_002DD128, 0x265A04, i32(v33 + 0x1E0), 0) != 0) {
        if (b != 0xA) {
            v59 = accident_list::count(self);
        } else {
            contest_car2 = call(f_001BBED0, 0x265A1C, d);
            v51 = call_at(i32(i32(contest_car2) + 0x1C), 0x265A30, contest_car2);
            if (call(f_002DD128, 0x265A3C, i32(v51 + 0x1E0), 0) == 0) return tail(frame, f_00331E48, 0x40AB58 /* "Announce: Accident tried to add event with non-racing car!" */);
            v59 = accident_list::count(self);
        }
        i32(frame.sp) = 1;
        v61 = 0;
        v62 = 0;
        v63 = v59;
        if (v59 > 0) {
            for (;;) {
                v68 = v61 * 0x78;
                if (i32(self + v68 + 4) != b) {
                    ++v61;
                } else {
                    if (b != 0xA) {
                        if (b == 0xB) v62 = i32(self + v68 + 8) == c ? 1 : v62;
                    } else {
                        v74 = self + v68;
                        v75 = i32(v74 + 8);
                        if (v75 == c && i32(v74 + 0x38) == d) {
                            v62 = 1;
                            goto L265B20;
                        }
                        if (v75 == d && i32(self + v68 + 0x38) == c) {
                            v62 = 1;
                            goto L265B20;
                        }
                    }
                    if (v62 == 0) {
                        ++v61;
                        goto L265B2C;
                    }
L265B20:
                    i32(frame.sp) = 0;
                    v59 = v61;
                    ++v61;
                }
L265B2C:
                v85 = v59 < 0x80;
                if (v61 >= v63) goto L265B44;
                if (v62 != 0) break;
            }
        }
        v85 = v59 < 0x80;
L265B44:
        i32(frame.sp + 4) = v85;
        if (v85 == 0) return tail(frame, f_00331E48, 0x40AB98 /* "Announcer: Too many accidents!" */);
        i32(frame.sp + 8) = 0;
        v111 = self + v59 * 0x78 + 4;
        if (i32(frame.sp) != 0) {
            i32(v111) = b;
            i32(v111 + 4) = c;
            i32(v111 + 0x34) = d;
            i32(v111 + 8) = call(f_00266860, 0x265D9C, c);
            driver5 = call(f_001BBEE8, 0x265DA8, c);
            v242 = call_at(i32(i32(driver5) + 0x1C), 0x265DBC, driver5);
            v247 = u64(v242 + 0x6C);
            v248 = u64(v242 + 0x74);
            v249 = u64(v242 + 0x7C);
            u64(v111 + 0x10) = u64(v242 + 0x64);
            u64(v111 + 0x18) = v247;
            u64(v111 + 0x20) = v248;
            u64(v111 + 0x28) = v249;
            i32(v111 + 0x30) = i32(v242 + 0x84);
            if (b != 0xA) {
                i32(v111 + 0x38) = 0;
                i32(v111 + 0x74) = 1;
                i32(v111 + 0x70) = 0;
            } else {
                i32(v111 + 0x38) = call(f_00266860, 0x265E18, d);
                driver6 = call(f_001BBEE8, 0x265E24, d);
                v264 = call_at(i32(i32(driver6) + 0x1C), 0x265E38, driver6);
                v268 = u64(v264 + 0x6C);
                v269 = u64(v264 + 0x74);
                v270 = u64(v264 + 0x7C);
                u64(v111 + 0x40) = u64(v264 + 0x64);
                u64(v111 + 0x48) = v268;
                u64(v111 + 0x50) = v269;
                u64(v111 + 0x58) = v270;
                i32(v111 + 0x60) = i32(v264 + 0x84);
                v273 = 0;
                if (i32(v111 + 8) != 0 || i32(v111 + 0x38) != 0) v273 = 1;
                i32(v111 + 0x70) = v273;
                i32(v111 + 0x74) = 2;
            }
            i32(v111 + 0xC) = 0;
            i32(v111 + 0x3C) = 0;
            if (i32(v111) == 0xA) {
                v279 = i32(v111 + 4);
                i32(frame.sp + 8) = 0;
                driver7 = call(f_001BBEE8, 0x265ED8, v279);
                v287 = call_at(i32(i32(driver7) + 0x1C), 0x265EEC, driver7);
                i32(v111 + 0xC) = call(f_002667E8, 0x265EF8, i32(v111 + 4), v287 + 0x110);
                driver8 = call(f_001BBEE8, 0x265F04, i32(v111 + 0x34));
                v303 = call_at(i32(i32(driver8) + 0x1C), 0x265F18, driver8);
                v308 = call(f_002667E8, 0x265F24, i32(v111 + 0x34), v303 + 0x110);
                i32(v111 + 0x3C) = v308;
                if (i32(v111 + 0xC) != 0 || v308 != 0) i32(frame.sp + 8) = 1;
            }
            accident::force(v111) = x0;
            f32(v111 + 0x6C) = announcer::race_time();
            i32(v111 + 0x64) = call(f_0023E8D8, 0x265F5C, v111);
        } else {
            if (accident::force(v111) < x0) accident::force(v111) = x0;
            if (b == 0xA) {
                v117 = 0;
                if (i32(v111 + 0xC) != 0) goto L265F68;
                v120 = announcer::player_count();
                if (i32(v111 + 0x3C) != 0) goto L265F6C;
                r132 = call_f(f_0039BB28, 0x265C0C, Num(0.3490659f));
                driver = call(f_001BBEE8, 0x265C18, i32(v111 + 4));
                v142 = call_at(i32(i32(driver) + 0x1C), 0x265C2C, driver);
                if (f32(v111 + 0x28) * f32(v142 + 0x7C) + f32(v111 + 0x2C) * f32(v142 + 0x80) + f32(v111 + 0x30) * f32(v142 + 0x84) <= r132) {
                    driver2 = call(f_001BBEE8, 0x265C6C, i32(v111 + 4));
                    v164 = call_at(i32(i32(driver2) + 0x1C), 0x265C80, driver2);
                    r168 = f32(v164 + 0x110);
                    r169 = f32(v164 + 0x118);
                    r170 = f32(v164 + 0x114);
                    if (0.22f < sqrt(r168 * r168 + r170 * r170 + r169 * r169)) {
                        i32(v111 + 0xC) = 1;
                        i32(frame.sp + 8) = 1;
                    }
                }
                r184 = call_f(f_0039BB28, 0x265CD4, Num(0.3490659f));
                driver3 = call(f_001BBEE8, 0x265CE0, i32(v111 + 0x34));
                v194 = call_at(i32(i32(driver3) + 0x1C), 0x265CF4, driver3);
                if (f32(v111 + 0x58) * f32(v194 + 0x7C) + f32(v111 + 0x5C) * f32(v194 + 0x80) + f32(v111 + 0x60) * f32(v194 + 0x84) <= r184) {
                    driver4 = call(f_001BBEE8, 0x265D34, i32(v111 + 0x34));
                    v216 = call_at(i32(i32(driver4) + 0x1C), 0x265D48, driver4);
                    r220 = f32(v216 + 0x110);
                    r221 = f32(v216 + 0x118);
                    r222 = f32(v216 + 0x114);
                    if (0.22f < sqrt(r220 * r220 + r222 * r222 + r221 * r221)) {
                        i32(v111 + 0x3C) = 1;
                        i32(frame.sp + 8) = 1;
                    }
                }
            }
        }
        v117 = 0;
L265F68:
        v120 = announcer::player_count();
L265F6C:
        v320 = 0;
        if (v120 != 0) {
            v321 = i32(v111 + 0x74);
            for (;;) {
                if (v321 <= 0) {
                    v329 = v117 + 1;
                } else {
                    v329 = v117 + 1;
                    if (u8(v117 + 0x4A0CE8) != i32(v111 + 4)) {
                        i = 1;
                        for (;;) {
                            if (i >= v321) goto L266018;
                            v346 = i32(i * 0x30 + v111 + 4);
                            ++i;
                            if (u8(v117 + 0x4A0CE8) == v346) {
                                r333 = announcer::race_time();
                                v335 = v117 * 4 + 0x3D7288;
                                break;
                            }
                        }
                    } else {
                        r333 = announcer::race_time();
                        v335 = v117 * 4 + 0x3D7288;
                    }
                    v320 = 1;
                    f32(v335 + 0xC) = r333;
                }
L266018:
                v117 = v329;
                if (v117 >= announcer::player_count()) break;
            }
        }
        if (b != 0xA) {
            r357 = 2.67f;
            v358 = 1;
            if (v320 != 0) r357 = 1.33f;
        } else {
            r357 = 0.67f;
            v358 = 1;
            if (v320 == 0) r357 = 1.167f;
        }
        if (!(r357 < x0)) {
            v358 = 0;
            v366 = i32(frame.sp + 4);
        } else {
            v366 = i32(frame.sp + 4);
            if (v358 != 0) {
                call(f_002010C8, 0x2660BC, i32(v111 + 4), i32(v111 + 8), i32(v111 + 0x34), i32(v111 + 0x38), i32(v111 + 0x64), Num(accident::force(v111)));
                v366 = i32(frame.sp + 4);
            }
        }
        if (v366 != 0) {
            if (v358 != 0) {
                if (f32(self + 0x3C18) < x0 && i32(v111) == 0xA) {
                    f32(self + 0x3C18) = x0;
                    if (i32(self + 0x3C14) == 0) i32(self + 0x3C1C) = v59;
                }
                if (v320 != 0 && (i32(self + 0x3C14) == 0 || abs(x0 - f32(self + 0x3C18)) <= 1.1920929e-07f)) {
                    i32(self + 0x3C1C) = v59;
                    i32(self + 0x3C14) = 1;
                }
            }
            v399 = i32(0x3D7270);
            if (i32(0x3D7284) != 0) {
                if (v399 != c || i32(0x3D7274) != d) {
                    if (v399 != d) {
                        v406 = accident_list::count(self);
                        goto L2661A8;
                    }
                    if (i32(0x3D7274) != c) {
                        v406 = accident_list::count(self);
                        goto L2661A8;
                    }
                }
                if (f32(0x3D7280) < x0) f32(0x3D7280) = x0;
            }
            v406 = accident_list::count(self);
L2661A8:
            if (v59 == v406) accident_list::count(self) = v59 + 1;
        }
        i32(0x3D7240) = i32(0x3D7240) + 1;
        if (b != 0xA) {
            if (!(1.33f < x0)) goto L2662F0;
        } else if (!(0.67f < x0)) {
            v417 = i32(v111 + 4);
            goto L2662F4;
        }
        i32(0x3D723C) = i32(0x3D723C) + 1;
        if (b == 0xA) {
            v427 = 0;
            if (announcer::player_count() != 0) {
                for (;;) {
                    if (u8(v427 + 0x4A0CE8) != i32(v59 * 0x78 + self + 8)) {
                        v441 = v427 + 1;
                        j = 1;
                        for (;;) {
                            if (j >= 2) goto L2662D8;
                            if (u8(v427 + 0x4A0CE8) == i32(self + (j * 0x30 + v59 * 0x78) + 8)) break;
                            ++j;
                        }
                    } else {
                        v441 = v427 + 1;
                    }
                    i8(v427 + 0x4A0CE0) = u8(v427 + 0x4A0CE0) + 1;
L2662D8:
                    v427 = v441;
                    if (v427 >= announcer::player_count()) break;
                }
            }
        }
L2662F0:
        v417 = i32(v111 + 4);
L2662F4:
        v465 = 0;
        if (call(f_00258080, 0x2662FC, v417) != 0) {
            v465 = 1;
        } else if (b == 0xA && call(f_00258080, 0x266318, i32(v111 + 0x34)) != 0) v465 = 1;
        v475 = i32(0x4A0CAC);
        if (v475 == 0) {
            v475 = call(f_00256290, 0x26633C);
            v479 = i32(frame.sp);
            if (v475 != 0) {
                v475 = i32(frame.sp + 8);
                if ((v479 != 0 || v475 != 0) && v465 == 0) {
                    v482 = i32(frame.sp + 8);
                    if (v320 == 0) {
                        v475 = 0xB;
                        if (b != 0xB) return ret(v475);
                        v482 = i32(frame.sp + 8);
                    }
                    v475 = call(f_00266AD8, 0x266380, self, v111, v482);
                }
            }
        }
        return ret(v475);
    }
    return tail(frame, f_00331E48, 0x40AB58 /* "Announce: Accident tried to add event with non-racing car!" */);
}
DECOMP_PORT(00265990, 0)

// AnnouncerPickWording
static void decomp_002663C0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r67;
    Num r69;
    int32_t v75;
    int32_t v25;
    int32_t v28;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v42;
    int32_t v43;
    int32_t v56;
    int32_t v57;
    int32_t v59;
    int32_t v60;
    Num r62;
    i32(frame.sp) = c;
    v25 = call(f_002668D0, 0x266408, b) * 4;
    v28 = self + v25 + 0xA2F0;
    v35 = call(f_0012F4F0, 0x26642C, 5, i32(v28));
    v36 = i32(self + v25 + 0x5148);
    v37 = v35;
    v38 = v35 * 8;
    for (;;) {
        v39 = v36 + v38;
        v42 = v39;
        if (i32(frame.sp) != 0) break;
        v43 = i32(v39 + 4);
        if (call(f_002679C0, 0x26645C, v43) == 0) {
            v57 = v43 * 4;
            v59 = i32(self + v57 + 4);
            v60 = 0xFF;
            if (v59 != 0) v60 = u8(v59 + 1);
            r62 = f32(self + v57 + 0x51AC);
            if (!(r62 < 0.0f)) {
                if (v60 == 0xFF) {
                    v56 = 0;
                    goto L266500;
                }
                r67 = to_float(v60);
                r69 = announcer::race_time();
                if (!(r62 + (r67 + r67) < r69)) {
                    v56 = 0;
                    if (!(r69 < r62)) goto L266500;
                }
            }
            v56 = 1;
        } else {
            v56 = call(f_002663C0, 0x266470, self, v43, 0) != 0;
        }
L266500:
        v75 = v35 + 1;
        if (v56 != 0) {
            v38 = v35 * 8;
            if (v39 != 0) {
                v42 = v39;
                break;
            }
        } else {
            v35 = modulo(v75, i32(v28));
            if (v35 == v37) {
                v42 = 0;
                break;
            }
            v38 = v35 * 8;
        }
    }
    return ret(v42);
}
DECOMP_PORT(002663C0, 0)

// AccidentListInit
static void decomp_00266568(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x266588, self + 4, 0, 0x5144);
    return tail(frame, f_00267188, self);
}
DECOMP_PORT(00266568, kDiffNoResult)

// AccidentListDestroy
static void decomp_002665A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v6
    if ((b & 1) == 0) return;
    return tail(f_0012DC30, self);
}
DECOMP_PORT(002665A0, 0)

// AnnouncerDrawDebug
static void decomp_002665C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    if (call(f_00266A18, 0x2665DC) == 0) {
        Num r37 = f32(0x3D241C);
        i32(0x4A0CC8) = 0;
        if (abs(r37) <= 1.1920929e-07f) f32(0x3D2418) = f32(0x3D2414);
        f32(0x3D241C) = r37 + (announcer::race_time() - announcer::time_before());
        call(f_00266A58, 0x2666D8);
        Num r54 = f32(0x3D241C);
        Num r55 = f32(0x3D2418);
        f32(0x3D2414) = r55 + (0.65f - r55) * max(0.0f, min(r54 + r54, 1.0f));
    } else {
        Num r15 = f32(0x3D241C);
        i32(self) = 1;
        i32(0x3D22D0) = 0;
        if (0.01f < r15) f32(0x3D2418) = f32(0x3D2414);
        Num r23 = f32(0x3D2418);
        Num r24 = announcer::silence();
        f32(0x3D241C) = 0.0f;
        f32(0x3D2414) = r23 + (1.0f - r23) * max(0.0f, min(r24 + r24, 1.0f));
    }
    call(f_0023BD58, 0x266728, i32(0x4A0CA0), Num(f32(0x3D2414)));
    Num r76 = announcer::last_event_time();
    int32_t v78 = 0x4A0000;
    if (0.0f < r76 && 5.0f < announcer::race_time() - r76) {
        v78 = -1;
        announcer::last_event_time() = -999.0f;
        announcer::node() = -1;
        i32(0x3D22D0) = 0;
    }
    return ret(v78);
}
DECOMP_PORT(002665C0, kDiffNoResult)

// AnnouncerCarsOut
static void decomp_002667A0(void) {
    int32_t i = 0;
    int32_t v2 = announcer::car_count();
    int32_t v3 = 0;
    if (v2 != 0) {
        for (;;) {
            int32_t v8 = u8(i + 0x3D7250);
            ++i;
            v3 = v8 == 1 ? v3 + 1 : v3;
            if (i >= v2) break;
        }
    }
    return ret(v3);
}
DECOMP_PORT(002667A0, 0)

// AccidentIsHard
static void decomp_002667E8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = f32(b);
    int32_t v5 = 0;
    Num r8 = f32(b + 8);
    Num r9 = f32(b + 4);
    if (1.25f < sqrt(r3 * r3 + r9 * r9 + r8 * r8)) {
        int32_t driver = call(f_001BBEE8, 0x266830, self);
        int32_t v24 = call_at(i32(i32(driver) + 0x1C), 0x266844, driver);
        v5 = i32(v24 + 0x1BB8) >= 2;
    }
    return ret(v5);
}
DECOMP_PORT(002667E8, 0)

// AnnouncerCarIsRacing
static void decomp_00266860(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t driver = call(f_001BBEE8, 0x266870, self);
    int32_t v11 = call_at(i32(i32(driver) + 0x1C), 0x266884, driver);
    int32_t v17 = 0;
    if (i32(v11 + 0x1BB8) < 2) {
        int32_t v21 = 1;
        if (!(f32(v11 + 0x74) < 0.0f)) v21 = 0;
        v17 = v21 ^ 1;
    }
    return ret(v17);
}
DECOMP_PORT(00266860, 0)

// AnnouncerWordingTable
static void decomp_002668D0(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    int32_t v33;
    uint64_t v12;
    uint64_t v13;
    int32_t v21;
    int32_t v5 = 0x40ACB8;
    int32_t v8 = frame.sp;
    for (;;) {
        uint64_t v17 = u64(v5 + 8);
        v12 = u64(v5 + 0x10);
        v13 = u64(v5 + 0x18);
        u64(v8) = u64(v5);
        u64(v8 + 8) = v17;
        u64(v8 + 0x10) = v12;
        u64(v8 + 0x18) = v13;
        v5 += 0x20;
        v8 += 0x20;
        if (v5 == 0x40AD78 /* "Announce: Couldn't find valid SID to AST mapping for sid %d" */) {
            int32_t v14 = 0;
            int32_t v18 = frame.sp;
            int32_t v19 = frame.sp;
            for (;;) {
                v21 = v19;
                if (i32(v18) == self) break;
                v21 = v19 + 8;
                if (i32(v18 + 8) == self) break;
                v21 = v19 + 0x10;
                if (i32(v18 + 0x10) == self) break;
                v21 = v19 + 0x18;
                if (i32(v18 + 0x18) == self) break;
                v21 = v19 + 0x20;
                if (i32(v18 + 0x20) == self) break;
                v21 = v19 + 0x28;
                if (i32(v18 + 0x28) == self) break;
                v14 += 6;
                v18 += 0x30;
                v19 += 0x30;
                if ((uint32_t)v14 >= (uint32_t)0x18) {
                    call(f_00331E48, 0x266A08, 0x40AD78 /* "Announce: Couldn't find valid SID to AST mapping for sid %d" */, self, v18, v14, v12, v13);
                    v33 = 0x18;
                    return ret(v33);
                }
            }
            v33 = u8(v21 + 4);
            return ret(v33);
        }
    }
}
DECOMP_PORT(002668D0, 0)

// SpeechIsDone
static void decomp_00266A18(void) {
    Frame frame(0x10);
    int32_t v11 = 1;
    if (!(call_f(f_0012EDC0, 0x266A28, 0) < 0.1f)) v11 = 0;
    return ret(v11);
}
DECOMP_PORT(00266A18, 0)

// SpeechSecondsLeft
static void decomp_00266A58(void) {
    Frame frame(0x10);
    return ret(call(f_0012EDC0, 0x266A68, 0));
}
DECOMP_PORT(00266A58, kDiffNoResult)

// AnnouncerEveHas
static void decomp_00266A78(void) {
    const int32_t self = arg(0);
    int32_t v6;
    int32_t v8;
    int32_t v2 = announcer::race_type();
    int32_t v3 = 0x3D22E0;
    int32_t v4 = 0;
    for (;;) {
        if (i32(v3) == v2) {
            v6 = i32(v3 + 4);
            break;
        }
        v8 = v3 + 8;
        if (i32(v3 + 8) == v2) {
            v6 = i32(v8 + 4);
            break;
        }
        v4 += 2;
        v3 += 0x10;
        if ((uint32_t)v4 >= (uint32_t)0x26) return ret(0);
    }
    return ret((v6 & self) != 0);
}
DECOMP_PORT(00266A78, 0)

// AccidentListSort
static void decomp_00266FA8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v70;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v78;
    int32_t v25;
    int32_t i;
    int32_t v89;
    int32_t v28;
    int32_t v34;
    int32_t v37;
    int32_t v40;
    int32_t v41;
    int32_t v46;
    int32_t v49;
    int32_t v52;
    int32_t v55;
    int32_t v58;
    int32_t v59;
    int32_t v63;
    v14 = i32(self);
    v15 = v14;
    v16 = v15 - 1;
    v17 = 0;
    if (v16 > 0) {
        v16 = 0x78;
        for (;;) {
            v25 = v17 + 1;
            if (i32(v17 * v16 + self + 4) == 0xA) {
                i = 0;
                v28 = v25;
                if (v25 < v15) {
                    for (;;) {
                        v34 = v28 * 0x78;
                        v37 = v17 * 0x78;
                        v40 = i32(self + v37 + 8);
                        v41 = i32(self + v34 + 8);
                        if (v40 == v41 || v40 == i32(self + v34 + 0x38)) {
                            v46 = i32(self + v37 + 0x38);
                            if (v46 != v41 && v46 != i32(self + v34 + 0x38)) {
                                v49 = i32(self + 0x3C14);
                                goto L2670C8;
                            }
                        }
                        v52 = v28 * 0x78;
                        v55 = v17 * 0x78;
                        v58 = i32(self + v55 + 0x38);
                        v59 = i32(self + v52 + 8);
                        if (v58 != v59 && v58 != i32(self + v52 + 0x38)) {
                            ++v28;
                            goto L267104;
                        }
                        v63 = i32(self + v55 + 8);
                        if (v63 == v59) goto L267100;
                        if (v63 == i32(self + v52 + 0x38)) {
                            ++v28;
                            goto L267104;
                        }
                        v49 = i32(self + 0x3C14);
L2670C8:
                        if (v49 != 0) {
                            v70 = v17 * 0x78;
                            if (call(f_00267310, 0x2670E0, i32(self + v70 + 8)) != 0) {
                                v14 = i32(self);
                            } else {
                                v78 = call(f_00267310, 0x2670F4, i32(self + v70 + 0x38));
                                v14 = i32(self);
                                if (v78 == 0) goto L267100;
                            }
                        }
                        ++i;
L267100:
                        ++v28;
L267104:
                        if (v28 >= v14) {
                            if (i <= 0) break;
                            i32(self + 0x3C1C) = v17;
                            i32(self + 0x3C10) = 1;
                            v89 = self + v17 * 0x78 + 0x78;
                            v16 = i32(v89) + i;
                            i32(v89) = v16;
                            return ret(v16);
                        }
                    }
                }
            }
            v15 = v14;
            v17 = v25;
            v16 = 0x78;
            if (v17 >= v15 - 1) break;
        }
    }
    return ret(v16);
}
DECOMP_PORT(00266FA8, kDiffNoResult)

// AccidentWordingsInit
static void decomp_00267188(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v34;
    i32(self) = 0x40D5B0;
    i32(self + 0xA354) = 0x3CE;
    call(f_003A5FD0, 0x2671D4, self + 4, 0, 0x5144);
    int32_t v21 = i32(self + 0xA354);
    int32_t v22 = v21;
    if (v21 > 0) {
        int32_t v23 = 0x40D5B0;
        int32_t v26 = (0 - v22) & 3;
        int32_t v27 = 0x40D5B4;
        if (v26 != 0) {
            if (v26 < 3) {
                if (v26 >= 2) {
                    v34 = i32(v27);
                } else {
                    v27 += 8;
                    --v22;
                    i32(self + i32(v23 + 4) * 4 + 4) = v23;
                    v23 += 8;
                    v34 = i32(v27);
                }
                --v22;
                v27 += 8;
                i32(self + v34 * 4 + 4) = v23;
                v23 += 8;
            }
            int32_t v37 = i32(v27);
            --v22;
            v27 += 8;
            i32(self + v37 * 4 + 4) = v23;
            v23 += 8;
            if (v22 == 0) return tail(frame, f_00267358, self);
        }
        for (;;) {
            int32_t v41 = v23 + 8;
            int32_t v42 = v23 + 0x10;
            int32_t v43 = v23 + 0x18;
            v22 -= 4;
            int32_t v45 = i32(v27 + 8);
            i32(self + i32(v27) * 4 + 4) = v23;
            v23 += 0x20;
            int32_t v48 = i32(v27 + 0x10);
            i32(self + v45 * 4 + 4) = v41;
            int32_t v52 = i32(v27 + 0x18);
            i32(self + v48 * 4 + 4) = v42;
            v27 += 0x20;
            i32(self + v52 * 4 + 4) = v43;
            if (v22 == 0) break;
        }
    }
    return tail(frame, f_00267358, self);
}
DECOMP_PORT(00267188, kDiffNoResult)

// AccidentIsUnset
static void decomp_002672E8(void) {
    const int32_t self = arg(0);
    int32_t v4 = 1;
    if (!(f32(self + 0x10) < 0.0f)) v4 = 0;
    return ret(v4);
}
DECOMP_PORT(002672E8, 0)

// AccidentShuffle
static void decomp_00267358(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x26737C, frame.sp, 0, 0x64);
    call(f_003A5FD0, 0x267390, frame.sp + 0x70, 0, 0x64);
    int32_t v20 = i32(self);
    int32_t i = 1;
    int32_t v29 = 0;
    int32_t v31 = 1 < i32(self + 0xA354);
    i32(self + u8(v20) * 4 + 0x5148) = v20;
    int32_t v32 = i32(self);
    i32(frame.sp + u8(v32) * 4 + 0x70) = 1;
    if (v31 != 0) {
        int32_t v41 = i * 8;
        for (;;) {
            int32_t v42 = v41 + v32;
            int32_t v44 = u8(v42 - 8);
            if (u8(v42) != v44) {
                int32_t v47 = i - v29;
                v29 = i;
                i32(frame.sp + v44 * 4) = 1;
                i32(self + u8(v42 - 8) * 4 + 0xA2F0) = v47;
                i32(frame.sp + u8(v42) * 4 + 0x70) = 1;
                i32(self + u8(v42) * 4 + 0x5148) = v42;
                v32 = i32(self);
            }
            ++i;
            v41 = i * 8;
            if (i >= i32(self + 0xA354)) break;
        }
    }
    int32_t v68 = u8(i * 8 + v32 - 8) * 4;
    i32(self + v68 + 0xA2F0) = i - v29;
    return ret(v68);
}
DECOMP_PORT(00267358, kDiffNoResult)
