// Things in a race the announcer watches for.
// One object per kind of event, all with the same methods, reached through their method tables.
// State: 0x3D22B0, 0x4A15C4, 0x3D6124, 0x3D7220, 0x4A15C0, 0x4A0CA4, 0x4A0CEC, 0x3D22C4, 0x3D60D0, 0x3D6114.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00120C50(void), f_00120CE0(void), f_00120DA8(void), f_00125388(void), f_0012F4F0(void), f_0013F958(void), f_0023ECC0(void);
void f_00258080(void), f_002667A0(void), f_002679D0(void), f_00268490(void), f_002DE250(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// AnnounceNode793Say
static void decomp_0025C1A0(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40CD08);
    uint64_t v10 = u64(0x40CD10);
    u64(frame.sp) = u64(0x40CD00);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CD18);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25C294, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025C1A0, 0)

// AnnounceNode792Say
static void decomp_0025C2C8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40CCE8);
    uint64_t v10 = u64(0x40CCF0);
    u64(frame.sp) = u64(0x40CCE0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CCF8);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25C3BC, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025C2C8, 0)

// AnnounceNode791Say
static void decomp_0025C3F0(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40CCC8);
    uint64_t v10 = u64(0x40CCD0);
    u64(frame.sp) = u64(0x40CCC0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CCD8);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25C4E4, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025C3F0, 0)

// AnnounceNode790Check
static void decomp_0025C518(void) {
    Frame frame(0x10);
    int32_t v9;
    if (call(f_002667A0, 0x25C528) != 5) {
        v9 = 0x30B;
    } else {
        v9 = 0x31F;
    }
    i32(0x3D22B0) = v9;
    return ret(v9);
}
DECOMP_PORT(0025C518, 0)

// AnnounceNode786Check
static void decomp_0025C550(void) {
    if (i32(0x4A0CA4) != 0x100210F) {
        i32(0x3D22B0) = 0x2D6;
        return ret(0x2D6);
    }
    i32(0x3D22B0) = 0x2D5;
    return ret(0x2D5);
}
DECOMP_PORT(0025C550, 0)

// AnnounceNode783Say
static void decomp_0025C580(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40CCA8);
    uint64_t v10 = u64(0x40CCB0);
    u64(frame.sp) = u64(0x40CCA0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CCB8);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25C674, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025C580, 0)

// AnnounceNode782Check
static void decomp_0025C6A8(void) {
    if (i32(0x4A0CA4) != 0x2210C) {
        i32(0x3D22B0) = 0x2C8;
        return ret(0x2C8);
    }
    i32(0x3D22B0) = 0x30F;
    return ret(0x30F);
}
DECOMP_PORT(0025C6A8, 0)

// AnnounceNode781Say
static void decomp_0025C6D8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40CC88);
    uint64_t v10 = u64(0x40CC90);
    u64(frame.sp) = u64(0x40CC80);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CC98);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25C7CC, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025C6D8, 0)

// AnnounceNode780Go
static void decomp_0025C800(void) {
    i32(0x3D22B0) = 0x30D;
    return ret(0x30D);
}
DECOMP_PORT(0025C800, 0)

// AnnounceNode779Pick
static void decomp_0025C810(void) {
    Frame frame(0x10);
    int32_t v11;
    if (call(f_0012F4F0, 0x25C824, 5, 0x64) + 1 >= 0x32) {
        v11 = -1;
    } else {
        v11 = 0x31B;
    }
    i32(0x3D22B0) = v11;
    return ret(v11);
}
DECOMP_PORT(0025C810, 0)

// AnnounceNode778Check
static void decomp_0025C850(void) {
    Frame frame(0x10);
    int32_t v9;
    if (call(f_002667A0, 0x25C860) != 4) {
        v9 = 0x316;
    } else {
        v9 = 0x31E;
    }
    i32(0x3D22B0) = v9;
    return ret(v9);
}
DECOMP_PORT(0025C850, 0)

// AnnounceNode776Check
static void decomp_0025C888(void) {
    Frame frame(0x10);
    int32_t v9;
    if (call(f_002667A0, 0x25C898) != 3) {
        v9 = 0x30A;
    } else {
        v9 = 0x31D;
    }
    i32(0x3D22B0) = v9;
    return ret(v9);
}
DECOMP_PORT(0025C888, 0)

// AnnounceNode774Check
static void decomp_0025C8C0(void) {
    Frame frame(0x10);
    int32_t v9;
    if (call(f_002667A0, 0x25C8D0) != 2) {
        v9 = 0x308;
    } else {
        v9 = 0x31C;
    }
    i32(0x3D22B0) = v9;
    return ret(v9);
}
DECOMP_PORT(0025C8C0, 0)

// AnnounceNode772Check
static void decomp_0025C8F8(void) {
    Frame frame(0x10);
    int32_t v9;
    if (call(f_002667A0, 0x25C908) != 1) {
        v9 = 0x306;
    } else {
        v9 = -1;
    }
    i32(0x3D22B0) = v9;
    return ret(v9);
}
DECOMP_PORT(0025C8F8, 0)

// AnnounceNode770Go
static void decomp_0025C930(void) {
    i32(0x3D22B0) = 0x303;
    return ret(0x303);
}
DECOMP_PORT(0025C930, 0)

// AnnounceNode768Say
static void decomp_0025C940(void) {
    Frame frame(0xA0);
    int32_t v24;
    call(f_003A5FD0, 0x25C95C, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = call(f_002679D0, 0x25C968, i32(0x3D611C));
    i32(frame.sp + 0x24) = 0x1452;
    int32_t v17 = i32(0x3D6124);
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v17 == 0) {
        v24 = 0x3D7220;
    } else {
        v24 = 0x4A15A8;
    }
    uint64_t v27 = u64(v24 + 8);
    uint64_t v28 = u64(v24 + 0x10);
    u64(frame.sp + 0x20) = u64(v24);
    u64(frame.sp + 0x28) = v27;
    u64(frame.sp + 0x30) = v28;
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25CA54, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025C940, 0)

// AnnounceNode764Check
static void decomp_0025CA88(void) {
    if (i32(0x3D611C) != 2) {
        i32(0x3D22B0) = -1;
        return ret(-1);
    }
    i32(0x3D22B0) = 0x300;
    return ret(0x300);
}
DECOMP_PORT(0025CA88, 0)

// AnnounceNode763Check
static void decomp_0025CAB8(void) {
    if (i32(0x3D611C) != 5) {
        i32(0x3D22B0) = 0x2FC;
        return ret(0x2FC);
    }
    i32(0x3D22B0) = 0x2FF;
    return ret(0x2FF);
}
DECOMP_PORT(0025CAB8, 0)

// AnnounceNode762Check
static void decomp_0025CAE8(void) {
    if (i32(0x3D611C) != 0xA) {
        i32(0x3D22B0) = 0x2FB;
        return ret(0x2FB);
    }
    i32(0x3D22B0) = 0x2FE;
    return ret(0x2FE);
}
DECOMP_PORT(0025CAE8, 0)

// AnnounceNode761Check
static void decomp_0025CB18(void) {
    if (i32(0x3D611C) != 1) {
        i32(0x3D22B0) = 0x2FA;
        return ret(0x2FA);
    }
    i32(0x3D22B0) = 0x2FD;
    return ret(0x2FD);
}
DECOMP_PORT(0025CB18, 0)

// AnnounceNode760Check
static void decomp_0025CB48(void) {
    if (i32(0x4A0CA4) != 0x4214) {
        i32(0x3D22B0) = 0x2F9;
        return ret(0x2F9);
    }
    i32(0x3D22B0) = 0x3BC;
    return ret(0x3BC);
}
DECOMP_PORT(0025CB48, 0)

// AnnounceNode759Go
static void decomp_0025CB78(void) {
    i32(0x3D22B0) = 0x323;
    return ret(0x323);
}
DECOMP_PORT(0025CB78, 0)

// AnnounceNode758Go
static void decomp_0025CB88(void) {
    i32(0x3D22B0) = 0x2F5;
    return ret(0x2F5);
}
DECOMP_PORT(0025CB88, 0)

// AnnounceNode757Check
static void decomp_0025CB98(void) {
    Frame frame(0x20);
    int32_t v22;
    int32_t v4 = call(f_00120C50, 0x25CBAC);
    if (v4 >= call(f_00120DA8, 0x25CBB4) - 1) {
        v22 = 0x2F7;
    } else {
        if (u8(i32(0x3D22B0) * 2 + 0x4A0D59) != 1) {
            v22 = 0x2F0;
            i32(0x3D22B0) = 0x2F0;
            return ret(v22);
        }
        v22 = 0x2F7;
    }
    i32(0x3D22B0) = v22;
    return ret(v22);
}
DECOMP_PORT(0025CB98, 0)

// AnnounceNode756Say
static void decomp_0025CC18(void) {
    Frame frame(0x200);
    int32_t v28;
    int32_t v3 = 0x40CB20;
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
        if (v3 == 0x40CC80) {
            if (i32(0x3D6124) == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x160) = u64(v28);
            u64(frame.sp + 0x168) = v31;
            u64(frame.sp + 0x170) = v32;
            if (i32(0x4A15C4) == 0) {
                u64(frame.sp + 0x1A0) = u64(frame.sp + 0x160);
                u64(frame.sp + 0x1A8) = u64(frame.sp + 0x168);
                u64(frame.sp + 0x1B0) = u64(frame.sp + 0x170);
                i32(0x4A15C4) = call(f_0023ECC0, 0x25CD90, frame.sp, 0xB, frame.sp + 0x1A0);
                i32(0x3D7220) = 0;
                i32(0x4A15C0) = 0;
            }
            i32(0x3D22B0) = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0025CC18, 0)

// AnnounceNode755Say
static void decomp_0025CDC8(void) {
    Frame frame(0x120);
    int32_t v28;
    int32_t v3 = 0x40CAA0;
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
        if (v3 == 0x40CB20) {
            if (i32(0x3D6124) == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x80) = u64(v28);
            u64(frame.sp + 0x88) = v31;
            u64(frame.sp + 0x90) = v32;
            if (i32(0x4A15C4) == 0) {
                u64(frame.sp + 0xC0) = u64(frame.sp + 0x80);
                u64(frame.sp + 0xC8) = u64(frame.sp + 0x88);
                u64(frame.sp + 0xD0) = u64(frame.sp + 0x90);
                i32(0x4A15C4) = call(f_0023ECC0, 0x25CF40, frame.sp, 4, frame.sp + 0xC0);
                i32(0x3D7220) = 0;
                i32(0x4A15C0) = 0;
            }
            i32(0x3D22B0) = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0025CDC8, 0)

// AnnounceNode754Check
static void decomp_0025CF78(void) {
    Frame frame(0x20);
    int32_t v8;
    int32_t v17;
    int32_t v4;
    int32_t v23;
    v4 = call(f_00120C50, 0x25CF8C);
    v8 = call(f_00120CE0, 0x25CF94, v4 + 1);
    if (call(f_002DE250, 0x25CF9C) != 0) {
        v17 = call(f_00125388, 0x25CFAC, v8);
        if ((i32(v17 + 8) & 0x100) != 0) {
            v23 = 0x2F3;
            goto L25CFCC;
        }
    }
    v23 = 0x2F4;
L25CFCC:
    i32(0x3D22B0) = v23;
    return ret(v23);
}
DECOMP_PORT(0025CF78, 0)

// AnnounceNode753Say
static void decomp_0025CFE0(void) {
    Frame frame(0x100);
    int32_t v28;
    int32_t v3 = 0x40CA40;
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
        if (v3 == 0x40CAA0) {
            if (i32(0x3D6124) == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x60) = u64(v28);
            u64(frame.sp + 0x68) = v31;
            u64(frame.sp + 0x70) = v32;
            if (i32(0x4A15C4) == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                i32(0x4A15C4) = call(f_0023ECC0, 0x25D158, frame.sp, 3, frame.sp + 0xA0);
                i32(0x3D7220) = 0;
                i32(0x4A15C0) = 0;
            }
            i32(0x3D22B0) = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0025CFE0, 0)

// AnnounceNode752Check
static void decomp_0025D190(void) {
    Frame frame(0x30);
    int32_t v19;
    int32_t v26;
    int32_t v11;
    int32_t v6;
    v6 = call(f_00120C50, 0x25D1A8);
    v11 = call(f_00120CE0, 0x25D1B4, v6 + 1);
    if (call(f_002DE250, 0x25D1BC) != 0) {
        v19 = call(f_00125388, 0x25D1CC, v11);
        if (i32(v19 + 8) == 0x10210B) {
            v26 = 0x2F1;
            goto L25D1F0;
        }
    }
    v26 = 0x3E8;
L25D1F0:
    i32(0x3D22B0) = v26;
    return ret(v26);
}
DECOMP_PORT(0025D190, 0)

// AnnounceNode751Say
static void decomp_0025D208(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40CA08);
    uint64_t v10 = u64(0x40CA10);
    u64(frame.sp) = u64(0x40CA00);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40CA20);
    uint64_t v13 = u64(0x40CA28);
    u64(frame.sp + 0x18) = u64(0x40CA18);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40CA38);
    u64(frame.sp + 0x30) = u64(0x40CA30);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25D33C, frame.sp, 2, frame.sp + 0x80);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025D208, 0)

// AnnounceNode750Check
static void decomp_0025D370(void) {
    if ((i32(0x4A0CA4) & 0x800) == 0) {
        i32(0x3D22B0) = 0x2C9;
        return ret(0x2C9);
    }
    i32(0x3D22B0) = 0x2EF;
    return ret(0x2EF);
}
DECOMP_PORT(0025D370, 0)

// AnnounceNode748Check
static void decomp_0025D3A0(void) {
    Frame frame(0x20);
    int32_t v16;
    int32_t v26;
    int32_t i;
    i = 0;
    if (u8(0x4A0CEC) != 0) {
        if (i32(0x3D6114) != u8(0x4A0CE8)) {
            v16 = u8(0x4A0CEC);
            for (;;) {
                ++i;
                if (i >= v16) goto L25D420;
                v16 = u8(0x4A0CEC);
                if (i32(0x3D6114) == u8(i + 0x4A0CE8)) break;
            }
        }
        v26 = 0x2E6;
        if (call(f_002DE250, 0x25D430) != 0) goto L25D43C;
        v26 = -1;
        goto L25D43C;
    }
L25D420:
    v26 = -1;
L25D43C:
    i32(0x3D22B0) = v26;
    return ret(v26);
}
DECOMP_PORT(0025D3A0, 0)

// AnnounceNode747Say
static void decomp_0025D450(void) {
    Frame frame(0x140);
    int32_t v28;
    int32_t v3 = 0x40C960;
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
        if (v3 == 0x40CA00) {
            if (i32(0x3D6124) == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0xA0) = u64(v28);
            u64(frame.sp + 0xA8) = v31;
            u64(frame.sp + 0xB0) = v32;
            if (i32(0x4A15C4) == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                i32(0x4A15C4) = call(f_0023ECC0, 0x25D5C8, frame.sp, 5, frame.sp + 0xE0);
                i32(0x3D7220) = 0;
                i32(0x4A15C0) = 0;
            }
            i32(0x3D22B0) = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0025D450, 0)

// AnnounceNode745Say
static void decomp_0025D600(void) {
    Frame frame(0x140);
    int32_t v28;
    int32_t v3 = 0x40C8C0;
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
        if (v3 == 0x40C960) {
            if (i32(0x3D6124) == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0xA0) = u64(v28);
            u64(frame.sp + 0xA8) = v31;
            u64(frame.sp + 0xB0) = v32;
            if (i32(0x4A15C4) == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                i32(0x4A15C4) = call(f_0023ECC0, 0x25D778, frame.sp, 5, frame.sp + 0xE0);
                i32(0x3D7220) = 0;
                i32(0x4A15C0) = 0;
            }
            i32(0x3D22B0) = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0025D600, 0)

// AnnounceNode743Say
static void decomp_0025D7B0(void) {
    Frame frame(0x100);
    int32_t v28;
    int32_t v3 = 0x40C860;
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
        if (v3 == 0x40C8C0) {
            if (i32(0x3D6124) == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x60) = u64(v28);
            u64(frame.sp + 0x68) = v31;
            u64(frame.sp + 0x70) = v32;
            if (i32(0x4A15C4) == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                i32(0x4A15C4) = call(f_0023ECC0, 0x25D928, frame.sp, 3, frame.sp + 0xA0);
                i32(0x3D7220) = 0;
                i32(0x4A15C0) = 0;
            }
            i32(0x3D22B0) = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0025D7B0, 0)

// AnnounceNode735Check
static void decomp_0025D960(void) {
    if (u8(i32(0x3D22C4) + i32(0x3D6114)) != u8(0x4A0CED)) {
        i32(0x3D22B0) = 0x2E0;
        return ret(0x2E0);
    }
    i32(0x3D22B0) = 0x2E5;
    return ret(0x2E5);
}
DECOMP_PORT(0025D960, 0)

// AnnounceNode734Check
static void decomp_0025D9A0(void) {
    if ((uint32_t)u8(i32(0x3D22C4) + i32(0x3D6114)) >= (uint32_t)0xB) {
        i32(0x3D22B0) = 0x2DF;
        return ret(0x2DF);
    }
    i32(0x3D22B0) = 0x2E4;
    return ret(0x2E4);
}
DECOMP_PORT(0025D9A0, 0)

// AnnounceNode733Check
static void decomp_0025D9E0(void) {
    if (u8(i32(0x3D22B0) * 2 + 0x4A0D59) == 1) {
        i32(0x3D22B0) = -1;
        return ret(-1);
    }
    if ((uint32_t)u8(i32(0x3D22C4) + i32(0x3D6114)) >= (uint32_t)6) {
        i32(0x3D22B0) = 0x2DE;
        return ret(0x2DE);
    }
    i32(0x3D22B0) = 0x2E3;
    return ret(0x2E3);
}
DECOMP_PORT(0025D9E0, 0)

// AnnounceNode732Check
static void decomp_0025DA48(void) {
    if (u8(i32(0x3D22C4) + i32(0x3D6114)) != 2) {
        i32(0x3D22B0) = 0x2DD;
        return ret(0x2DD);
    }
    i32(0x3D22B0) = 0x2E2;
    return ret(0x2E2);
}
DECOMP_PORT(0025DA48, 0)

// AnnounceNode731Check
static void decomp_0025DA88(void) {
    if (u8(i32(0x3D22C4) + i32(0x3D6114)) != 1) {
        i32(0x3D22B0) = 0x2DC;
        return ret(0x2DC);
    }
    i32(0x3D22B0) = 0x2E1;
    return ret(0x2E1);
}
DECOMP_PORT(0025DA88, 0)

// AnnounceNode730Go
static void decomp_0025DAC8(void) {
    i32(0x3D22B0) = 0x2DB;
    return ret(0x2DB);
}
DECOMP_PORT(0025DAC8, 0)

// AnnounceNode729Say
static void decomp_0025DAD8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C848);
    uint64_t v10 = u64(0x40C850);
    u64(frame.sp) = u64(0x40C840);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C858);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25DBCC, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025DAD8, 0)

// AnnounceNode728Check
static void decomp_0025DC00(void) {
    if (i32(0x4A0CA4) != 0x10210B) {
        i32(0x3D22B0) = 0x30E;
        return ret(0x30E);
    }
    i32(0x3D22B0) = 0x2D9;
    return ret(0x2D9);
}
DECOMP_PORT(0025DC00, 0)

// AnnounceNode727Say
static void decomp_0025DC30(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C828);
    uint64_t v10 = u64(0x40C830);
    u64(frame.sp) = u64(0x40C820);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C838);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25DD24, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025DC30, 0)

// AnnounceNode726Check
static void decomp_0025DD58(void) {
    if (i32(0x4A0CA4) != 0x8882213) {
        i32(0x3D22B0) = 0x2D8;
        return ret(0x2D8);
    }
    i32(0x3D22B0) = 0x2D7;
    return ret(0x2D7);
}
DECOMP_PORT(0025DD58, 0)

// AnnounceNode725Say
static void decomp_0025DD88(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C808);
    uint64_t v10 = u64(0x40C810);
    u64(frame.sp) = u64(0x40C800);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C818);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25DE7C, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025DD88, 0)

// AnnounceNode724Say
static void decomp_0025DEB0(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C7E8);
    uint64_t v10 = u64(0x40C7F0);
    u64(frame.sp) = u64(0x40C7E0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C7F8);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25DFA4, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025DEB0, 0)

// AnnounceNode723Check
static void decomp_0025DFD8(void) {
    if (i32(0x4A0CA4) != 0x1880221E) {
        i32(0x3D22B0) = 0x312;
        return ret(0x312);
    }
    i32(0x3D22B0) = 0x2D4;
    return ret(0x2D4);
}
DECOMP_PORT(0025DFD8, 0)

// AnnounceNode722Say
static void decomp_0025E008(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C7A8);
    uint64_t v10 = u64(0x40C7B0);
    u64(frame.sp) = u64(0x40C7A0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40C7C0);
    uint64_t v13 = u64(0x40C7C8);
    u64(frame.sp + 0x18) = u64(0x40C7B8);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40C7D8);
    u64(frame.sp + 0x30) = u64(0x40C7D0);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25E13C, frame.sp, 2, frame.sp + 0x80);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025E008, 0)

// AnnounceNode721Say
static void decomp_0025E170(void) {
    Frame frame(0xA0);
    int32_t v23;
    call(f_00268490, 0x25E19C, 1, Num(8.75f), Num(10.0f), Num(1.0f));
    int32_t v16 = i32(0x3D6124);
    uint64_t v19 = u64(0x40C788);
    uint64_t v20 = u64(0x40C790);
    u64(frame.sp) = u64(0x40C780);
    u64(frame.sp + 8) = v19;
    u64(frame.sp + 0x10) = v20;
    u64(frame.sp + 0x18) = u64(0x40C798);
    if (v16 == 0) {
        v23 = 0x3D7220;
    } else {
        v23 = 0x4A15A8;
    }
    uint64_t v26 = u64(v23 + 8);
    uint64_t v27 = u64(v23 + 0x10);
    u64(frame.sp + 0x20) = u64(v23);
    u64(frame.sp + 0x28) = v26;
    u64(frame.sp + 0x30) = v27;
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25E284, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025E170, 0)

// AnnounceNode720Go
static void decomp_0025E2B8(void) {
    i32(0x3D22B0) = 0x2D1;
    return ret(0x2D1);
}
DECOMP_PORT(0025E2B8, 0)

// AnnounceNode719Check
static void decomp_0025E2C8(void) {
    if (i32(0x4A0CA4) != 0x8000217) {
        i32(0x3D22B0) = 0x2D3;
        return ret(0x2D3);
    }
    i32(0x3D22B0) = 0x2D2;
    return ret(0x2D2);
}
DECOMP_PORT(0025E2C8, 0)

// AnnounceNode718Say
static void decomp_0025E2F8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C768);
    uint64_t v10 = u64(0x40C770);
    u64(frame.sp) = u64(0x40C760);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C778);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25E3EC, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025E2F8, 0)

// AnnounceNode717Check
static void decomp_0025E420(void) {
    if (i32(0x4A0CA4) != 0x82118) {
        i32(0x3D22B0) = 0x2CF;
        return ret(0x2CF);
    }
    i32(0x3D22B0) = 0x2CE;
    return ret(0x2CE);
}
DECOMP_PORT(0025E420, 0)

// AnnounceNode716Say
static void decomp_0025E450(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C748);
    uint64_t v10 = u64(0x40C750);
    u64(frame.sp) = u64(0x40C740);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C758);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25E544, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025E450, 0)

// AnnounceNode715Check
static void decomp_0025E578(void) {
    if (i32(0x4A0CA4) != 0x42119) {
        i32(0x3D22B0) = 0x2CD;
        return ret(0x2CD);
    }
    i32(0x3D22B0) = 0x2CC;
    return ret(0x2CC);
}
DECOMP_PORT(0025E578, 0)

// AnnounceNode714Say
static void decomp_0025E5A8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C728);
    uint64_t v10 = u64(0x40C730);
    u64(frame.sp) = u64(0x40C720);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C738);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25E69C, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025E5A8, 0)

// AnnounceNode713Check
static void decomp_0025E6D0(void) {
    if (i32(0x4A0CA4) != 0x402112) {
        i32(0x3D22B0) = 0x2CB;
        return ret(0x2CB);
    }
    i32(0x3D22B0) = 0x2CA;
    return ret(0x2CA);
}
DECOMP_PORT(0025E6D0, 0)

// AnnounceNode712Check
static void decomp_0025E700(void) {
    if (i32(0x4A0CA4) != 0x4214) {
        i32(0x3D22B0) = 0x2BD;
        return ret(0x2BD);
    }
    i32(0x3D22B0) = 0x3B7;
    return ret(0x3B7);
}
DECOMP_PORT(0025E700, 0)

// AnnounceNode711Say
static void decomp_0025E730(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C708);
    uint64_t v10 = u64(0x40C710);
    u64(frame.sp) = u64(0x40C700);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C718);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25E824, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025E730, 0)

// AnnounceNode710Go
static void decomp_0025E858(void) {
    i32(0x3D22B0) = 0x2C7;
    return ret(0x2C7);
}
DECOMP_PORT(0025E858, 0)

// AnnounceNode709Say
static void decomp_0025E868(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C6C8);
    uint64_t v10 = u64(0x40C6D0);
    u64(frame.sp) = u64(0x40C6C0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40C6E0);
    uint64_t v13 = u64(0x40C6E8);
    u64(frame.sp + 0x18) = u64(0x40C6D8);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40C6F8);
    u64(frame.sp + 0x30) = u64(0x40C6F0);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25E99C, frame.sp, 2, frame.sp + 0x80);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025E868, 0)

// AnnounceNode708Check
static void decomp_0025E9D0(void) {
    if (i32(0x4A0CA4) != 0x1210A) {
        i32(0x3D22B0) = 0x2EE;
        return ret(0x2EE);
    }
    i32(0x3D22B0) = 0x2C5;
    return ret(0x2C5);
}
DECOMP_PORT(0025E9D0, 0)

// AnnounceNode707Say
static void decomp_0025EA00(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C6A8);
    uint64_t v10 = u64(0x40C6B0);
    u64(frame.sp) = u64(0x40C6A0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C6B8);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25EAF4, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025EA00, 0)

// AnnounceNode706Check
static void decomp_0025EB28(void) {
    int32_t v2 = i32(0x4A0CA4);
    if (v2 != 0x18882211 && v2 != 0x18802221) {
        i32(0x3D22B0) = 0x2C4;
        return ret(0x2C4);
    }
    i32(0x3D22B0) = 0x2C3;
    return ret(0x2C3);
}
DECOMP_PORT(0025EB28, 0)

// AnnounceNode705Say
static void decomp_0025EB68(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C668);
    uint64_t v10 = u64(0x40C670);
    u64(frame.sp) = u64(0x40C660);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40C680);
    uint64_t v13 = u64(0x40C688);
    u64(frame.sp + 0x18) = u64(0x40C678);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40C698);
    u64(frame.sp + 0x30) = u64(0x40C690);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25EC9C, frame.sp, 2, frame.sp + 0x80);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025EB68, 0)

// AnnounceNode704Check
static void decomp_0025ECD0(void) {
    int32_t v2 = i32(0x4A0CA4);
    if (v2 != 0x18882207 && v2 != 0x18802220) {
        i32(0x3D22B0) = 0x2C2;
        return ret(0x2C2);
    }
    i32(0x3D22B0) = 0x2C1;
    return ret(0x2C1);
}
DECOMP_PORT(0025ECD0, 0)

// AnnounceNode703Say
static void decomp_0025ED10(void) {
    Frame frame(0x120);
    int32_t v28;
    int32_t v3 = 0x40C5E0;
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
        if (v3 == 0x40C660) {
            if (i32(0x3D6124) == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x80) = u64(v28);
            u64(frame.sp + 0x88) = v31;
            u64(frame.sp + 0x90) = v32;
            if (i32(0x4A15C4) == 0) {
                u64(frame.sp + 0xC0) = u64(frame.sp + 0x80);
                u64(frame.sp + 0xC8) = u64(frame.sp + 0x88);
                u64(frame.sp + 0xD0) = u64(frame.sp + 0x90);
                i32(0x4A15C4) = call(f_0023ECC0, 0x25EE88, frame.sp, 4, frame.sp + 0xC0);
                i32(0x3D7220) = 0;
                i32(0x4A15C0) = 0;
            }
            i32(0x3D22B0) = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0025ED10, 0)

// AnnounceNode702Check
static void decomp_0025EEC0(void) {
    int32_t v2 = i32(0x4A0CA4);
    if (v2 != 0x18882201 && v2 != 0x1880221E) {
        i32(0x3D22B0) = 0x2C0;
        return ret(0x2C0);
    }
    i32(0x3D22B0) = 0x2BF;
    return ret(0x2BF);
}
DECOMP_PORT(0025EEC0, 0)

// AnnounceNode701Say
static void decomp_0025EF00(void) {
    Frame frame(0x280);
    int32_t v28;
    int32_t v3 = 0x40C400;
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
        if (v3 == 0x40C5E0) {
            if (i32(0x3D6124) == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x1E0) = u64(v28);
            u64(frame.sp + 0x1E8) = v31;
            u64(frame.sp + 0x1F0) = v32;
            if (i32(0x4A15C4) == 0) {
                u64(frame.sp + 0x220) = u64(frame.sp + 0x1E0);
                u64(frame.sp + 0x228) = u64(frame.sp + 0x1E8);
                u64(frame.sp + 0x230) = u64(frame.sp + 0x1F0);
                i32(0x4A15C4) = call(f_0023ECC0, 0x25F078, frame.sp, 0xF, frame.sp + 0x220);
                i32(0x3D7220) = 0;
                i32(0x4A15C0) = 0;
            }
            i32(0x3D22B0) = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0025EF00, 0)

// AnnounceNode700Go
static void decomp_0025F0B0(void) {
    Frame frame(0x10);
    call(f_00268490, 0x25F0D8, 0, Num(2.5f), Num(6.5f), Num(1.0f));
    i32(0x3D22B0) = 0x2BE;
    return ret(0x2BE);
}
DECOMP_PORT(0025F0B0, 0)

// AnnounceNode581Say
static void decomp_0025F0F0(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C3E8);
    uint64_t v10 = u64(0x40C3F0);
    u64(frame.sp) = u64(0x40C3E0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C3F8);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25F1E4, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = 0x241;
    return ret(0x241);
}
DECOMP_PORT(0025F0F0, 0)

// AnnounceNode580Pick
static void decomp_0025F218(void) {
    Frame frame(0x10);
    int32_t v11;
    if (call(f_0012F4F0, 0x25F22C, 5, 0x64) + 1 >= 0x32) {
        v11 = 0x4F;
    } else {
        v11 = 0x5A;
    }
    i32(0x3D22B0) = v11;
    return ret(v11);
}
DECOMP_PORT(0025F218, 0)

// AnnounceNode579Pick
static void decomp_0025F258(void) {
    Frame frame(0x10);
    int32_t roll = call(f_0012F4F0, 0x25F26C, 5, 0x64);
    int32_t v11 = 0x42;
    if (roll + 1 >= 0x19) {
        v11 = 0x50;
        if (roll + 1 >= 0x32) {
            if (roll + 1 >= 0x4B) {
                v11 = 0x5A;
            } else {
                v11 = 0x4F;
            }
        }
    }
    i32(0x3D22B0) = v11;
    return ret(v11);
}
DECOMP_PORT(0025F258, 0)

// AnnounceNode578Check
static void decomp_0025F2C0(void) {
    if (i32(0x3D724C) >= 2) {
        i32(0x3D22B0) = 0x243;
        return ret(0x243);
    }
    i32(0x3D22B0) = 0x244;
    return ret(0x244);
}
DECOMP_PORT(0025F2C0, 0)

// AnnounceNode577Pick
static void decomp_0025F2F0(void) {
    Frame frame(0x10);
    int32_t v11;
    if (call(f_0012F4F0, 0x25F304, 5, 0x64) + 1 >= 0x50) {
        v11 = -1;
    } else {
        v11 = 0x7B;
    }
    i32(0x3D22B0) = v11;
    return ret(v11);
}
DECOMP_PORT(0025F2F0, 0)

// AnnounceNode573Say
static void decomp_0025F330(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C3C8);
    uint64_t v10 = u64(0x40C3D0);
    u64(frame.sp) = u64(0x40C3C0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C3D8);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25F424, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = 0x241;
    return ret(0x241);
}
DECOMP_PORT(0025F330, 0)

// AnnounceNode571Say
static void decomp_0025F458(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C3A8);
    uint64_t v10 = u64(0x40C3B0);
    u64(frame.sp) = u64(0x40C3A0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C3B8);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25F54C, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = 0x241;
    return ret(0x241);
}
DECOMP_PORT(0025F458, 0)

// AnnounceNode569Say
static void decomp_0025F580(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C388);
    uint64_t v10 = u64(0x40C390);
    u64(frame.sp) = u64(0x40C380);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C398);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25F674, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = 0x241;
    return ret(0x241);
}
DECOMP_PORT(0025F580, 0)

// AnnounceNode567Say
static void decomp_0025F6A8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C368);
    uint64_t v10 = u64(0x40C370);
    u64(frame.sp) = u64(0x40C360);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C378);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25F79C, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = 0x241;
    return ret(0x241);
}
DECOMP_PORT(0025F6A8, 0)

// AnnounceNode565Say
static void decomp_0025F7D0(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C348);
    uint64_t v10 = u64(0x40C350);
    u64(frame.sp) = u64(0x40C340);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C358);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25F8C4, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = 0x241;
    return ret(0x241);
}
DECOMP_PORT(0025F7D0, 0)

// AnnounceNode563Say
static void decomp_0025F8F8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C328);
    uint64_t v10 = u64(0x40C330);
    u64(frame.sp) = u64(0x40C320);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C338);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25F9EC, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = 0x241;
    return ret(0x241);
}
DECOMP_PORT(0025F8F8, 0)

// AnnounceNode561Say
static void decomp_0025FA20(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C308);
    uint64_t v10 = u64(0x40C310);
    u64(frame.sp) = u64(0x40C300);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C318);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25FB14, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = 0x245;
    return ret(0x245);
}
DECOMP_PORT(0025FA20, 0)

// AnnounceNode558Pick
static void decomp_0025FB48(void) {
    Frame frame(0x10);
    int32_t v11;
    if (call(f_0012F4F0, 0x25FB5C, 5, 0x64) + 1 >= 0xF) {
        v11 = 0x40;
    } else {
        v11 = 0x39;
    }
    i32(0x3D22B0) = v11;
    return ret(v11);
}
DECOMP_PORT(0025FB48, 0)

// AnnounceNode557Check
static void decomp_0025FB88(void) {
    if (i32(0x3D724C) >= 2) {
        i32(0x3D22B0) = 0x22E;
        return ret(0x22E);
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025FB88, 0)

// AnnounceNode556Check
static void decomp_0025FBB8(void) {
    if (i32(0x3D724C) >= 2) {
        i32(0x3D22B0) = 0x61;
        return ret(0x61);
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025FBB8, 0)

// AnnounceNode555Check
static void decomp_0025FBE8(void) {
    int32_t v2 = i32(0x3D6048);
    if (u8(i32(0x3D22C4) + v2) - u8(v2 + 0xC6E30) < 3) {
        i32(0x3D22B0) = 0x55;
        return ret(0x55);
    }
    i32(0x3D22B0) = 0x41;
    return ret(0x41);
}
DECOMP_PORT(0025FBE8, 0)

// AnnounceNode441Check
static void decomp_0025FC38(void) {
    if (i32(0x4A0CA4) != 0x8882213) {
        i32(0x3D22B0) = 0x1A8;
        return ret(0x1A8);
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025FC38, 0)

// AnnounceNode440Check
static void decomp_0025FC68(void) {
    if (i32(0x4A0CA4) != 0x8882213) {
        i32(0x3D22B0) = 0x1AB;
        return ret(0x1AB);
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025FC68, 0)

// AnnounceNode438Check
static void decomp_0025FC98(void) {
    int32_t v2 = i32(0x4A0CA4);
    if (v2 != 0x18882207 && v2 != 0x18882211 && v2 != 0x18802220 && v2 != 0x18802221) {
        i32(0x3D22B0) = 0x1A5;
        return ret(0x1A5);
    }
    i32(0x3D22B0) = 0x1B7;
    return ret(0x1B7);
}
DECOMP_PORT(0025FC98, 0)

// AnnounceNode437Go
static void decomp_0025FCF0(void) {
    i32(0x3D22B0) = 0x1B6;
    return ret(0x1B6);
}
DECOMP_PORT(0025FCF0, 0)

// AnnounceNode436Say
static void decomp_0025FD00(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C2C8);
    uint64_t v10 = u64(0x40C2D0);
    u64(frame.sp) = u64(0x40C2C0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40C2E0);
    uint64_t v13 = u64(0x40C2E8);
    u64(frame.sp + 0x18) = u64(0x40C2D8);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40C2F8);
    u64(frame.sp + 0x30) = u64(0x40C2F0);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        i32(0x4A15C4) = call(f_0023ECC0, 0x25FE34, frame.sp, 2, frame.sp + 0x80);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(0025FD00, 0)

// AnnounceNode435Check
static void decomp_0025FE68(void) {
    if (i32(0x3D60DC) < 4) {
        i32(0x3D22B0) = 0x192;
        return ret(0x192);
    }
    i32(0x3D22B0) = 0x1B4;
    return ret(0x1B4);
}
DECOMP_PORT(0025FE68, 0)

// AnnounceNode433Check
static void decomp_0025FE98(void) {
    Frame frame(0x10);
    int32_t v9;
    if (call(f_002667A0, 0x25FEA8) != 1) {
        v9 = 0x1A0;
    } else {
        v9 = 0x1B2;
    }
    i32(0x3D22B0) = v9;
    return ret(v9);
}
DECOMP_PORT(0025FE98, 0)

// AnnounceNode432Say
static void decomp_0025FED0(void) {
    Frame frame(0x100);
    int32_t v28;
    int32_t v3 = 0x40C260;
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
        if (v3 == 0x40C2C0) {
            if (i32(0x3D6124) == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x60) = u64(v28);
            u64(frame.sp + 0x68) = v31;
            u64(frame.sp + 0x70) = v32;
            if (i32(0x4A15C4) == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                i32(0x4A15C4) = call(f_0023ECC0, 0x260048, frame.sp, 3, frame.sp + 0xA0);
                i32(0x3D7220) = 0;
                i32(0x4A15C0) = 0;
            }
            i32(0x3D22B0) = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0025FED0, 0)

// AnnounceNode429Check
static void decomp_00260080(void) {
    Frame frame(0x10);
    int32_t v20;
    Num r5 = call_f(f_0013F958, 0x260090);
    Num r17 = r5 - (f32(0x4A0CCC) - f32(i32(0x3D6100) * 4 + 0x3D6104));
    if (!(r17 < 20.0f)) {
        v20 = -1;
    } else {
        v20 = 0x1B0;
    }
    i32(0x3D22B0) = v20;
    return ret_f(r17, v20);
}
DECOMP_PORT(00260080, kDiffFloatRet)

// AnnounceNode428Check
static void decomp_002600F0(void) {
    Frame frame(0x10);
    int32_t v20;
    Num r5 = call_f(f_0013F958, 0x260100);
    Num r17 = r5 - (f32(0x4A0CCC) - f32(i32(0x3D6100) * 4 + 0x3D6104));
    if (!(r17 < 10.0f)) {
        v20 = 0x1AD;
    } else {
        v20 = 0x1AF;
    }
    i32(0x3D22B0) = v20;
    return ret_f(r17, v20);
}
DECOMP_PORT(002600F0, kDiffFloatRet)

// AnnounceNode427Check
static void decomp_00260160(void) {
    Frame frame(0x10);
    int32_t v20;
    Num r5 = call_f(f_0013F958, 0x260170);
    Num r17 = r5 - (f32(0x4A0CCC) - f32(i32(0x3D6100) * 4 + 0x3D6104));
    if (!(r17 < 5.0f)) {
        v20 = 0x1AC;
    } else {
        v20 = 0x1AE;
    }
    i32(0x3D22B0) = v20;
    return ret_f(r17, v20);
}
DECOMP_PORT(00260160, kDiffFloatRet)

// AnnounceNode426Go
static void decomp_002601D0(void) {
    i32(0x3D22B0) = 0x1B8;
    return ret(0x1B8);
}
DECOMP_PORT(002601D0, 0)

// AnnounceNode425Say
static void decomp_002601E0(void) {
    Frame frame(0x120);
    int32_t v28;
    int32_t v3 = 0x40C1E0;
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
        if (v3 == 0x40C260) {
            if (i32(0x3D6124) == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x80) = u64(v28);
            u64(frame.sp + 0x88) = v31;
            u64(frame.sp + 0x90) = v32;
            if (i32(0x4A15C4) == 0) {
                u64(frame.sp + 0xC0) = u64(frame.sp + 0x80);
                u64(frame.sp + 0xC8) = u64(frame.sp + 0x88);
                u64(frame.sp + 0xD0) = u64(frame.sp + 0x90);
                i32(0x4A15C4) = call(f_0023ECC0, 0x260358, frame.sp, 4, frame.sp + 0xC0);
                i32(0x3D7220) = 0;
                i32(0x4A15C0) = 0;
            }
            i32(0x3D22B0) = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(002601E0, 0)

// AnnounceNode423Say
static void decomp_00260390(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C1C8);
    uint64_t v10 = u64(0x40C1D0);
    u64(frame.sp) = u64(0x40C1C0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C1D8);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x260484, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(00260390, 0)

// AnnounceNode422Say
static void decomp_002604B8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C1A8);
    uint64_t v10 = u64(0x40C1B0);
    u64(frame.sp) = u64(0x40C1A0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C1B8);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x2605AC, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(002604B8, 0)

// AnnounceNode420Check
static void decomp_002605E0(void) {
    Frame frame(0x10);
    int32_t v11;
    int32_t v3 = call(f_002667A0, 0x2605F0);
    if (v3 != u8(0x4A0CED) - 1) {
        v11 = -1;
    } else {
        v11 = 0x1A9;
    }
    i32(0x3D22B0) = v11;
    return ret(v11);
}
DECOMP_PORT(002605E0, 0)

// AnnounceNode419Check
static void decomp_00260620(void) {
    Frame frame(0x10);
    int32_t v11;
    int32_t v3 = call(f_002667A0, 0x260630);
    if (v3 != u8(0x4A0CED) - 2) {
        v11 = 0x1A4;
    } else {
        v11 = 0x1B9;
    }
    i32(0x3D22B0) = v11;
    return ret(v11);
}
DECOMP_PORT(00260620, 0)

// AnnounceNode418Check
static void decomp_00260660(void) {
    Frame frame(0x10);
    int32_t v11;
    int32_t v3 = call(f_002667A0, 0x260670);
    if (v3 != u8(0x4A0CED) - 3) {
        v11 = 0x1A3;
    } else {
        v11 = 0x1A7;
    }
    i32(0x3D22B0) = v11;
    return ret(v11);
}
DECOMP_PORT(00260660, 0)

// AnnounceNode417Check
static void decomp_002606A0(void) {
    Frame frame(0x10);
    int32_t v11;
    int32_t v3 = call(f_002667A0, 0x2606B0);
    if (v3 != u8(0x4A0CED) - 5) {
        v11 = 0x1A2;
    } else {
        v11 = 0x1A6;
    }
    i32(0x3D22B0) = v11;
    return ret(v11);
}
DECOMP_PORT(002606A0, 0)

// AnnounceNode416Check
static void decomp_002606E0(void) {
    Frame frame(0x50);
    int32_t v22;
    int32_t i = 0;
    for (;;) {
        if (i >= u8(0x4A0CEC)) {
            v22 = 0x1B5;
            break;
        }
        int32_t v18 = call(f_00258080, 0x260728, u8(i + 0x4A0CE8));
        ++i;
        if (v18 == 0) {
            v22 = 0x1A1;
            break;
        }
    }
    i32(0x3D22B0) = v22;
    return ret(v22);
}
DECOMP_PORT(002606E0, 0)

// AnnounceNode415Check
static void decomp_00260760(void) {
    int32_t v2 = i32(0x4A0CA4);
    if (v2 != 0x4214) {
        if (v2 != 0x8882213) {
            i32(0x3D22B0) = 0x1B1;
            return ret(0x1B1);
        }
        i32(0x3D22B0) = 0x347;
        return ret(0x347);
    }
    int32_t v6 = i32(0x3D60F8);
    int32_t i = 0;
    if (u8(0x4A0CEC) != 0) {
        for (;;) {
            int32_t v14 = u8(0x4A0CEC);
            if (u8(i + 0x4A0CE8) == v6) {
                i32(0x3D22B0) = 0x3C7;
                return ret(0x3C7);
            }
            ++i;
            if (i >= v14) break;
        }
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(00260760, 0)

// AnnounceNode409Say
static void decomp_00260810(void) {
    Frame frame(0x140);
    int32_t v28;
    int32_t v3 = 0x40C100;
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
        if (v3 == 0x40C1A0) {
            if (i32(0x3D6124) == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0xA0) = u64(v28);
            u64(frame.sp + 0xA8) = v31;
            u64(frame.sp + 0xB0) = v32;
            if (i32(0x4A15C4) == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                i32(0x4A15C4) = call(f_0023ECC0, 0x260988, frame.sp, 5, frame.sp + 0xE0);
                i32(0x3D7220) = 0;
                i32(0x4A15C0) = 0;
            }
            i32(0x3D22B0) = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00260810, 0)

// AnnounceNode408Say
static void decomp_002609C0(void) {
    Frame frame(0x160);
    int32_t v28;
    int32_t v3 = 0x40C040;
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
        if (v3 == 0x40C100) {
            if (i32(0x3D6124) == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0xC0) = u64(v28);
            u64(frame.sp + 0xC8) = v31;
            u64(frame.sp + 0xD0) = v32;
            if (i32(0x4A15C4) == 0) {
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                i32(0x4A15C4) = call(f_0023ECC0, 0x260B38, frame.sp, 6, frame.sp + 0x100);
                i32(0x3D7220) = 0;
                i32(0x4A15C0) = 0;
            }
            i32(0x3D22B0) = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(002609C0, 0)

// AnnounceNode407Check
static void decomp_00260B70(void) {
    Frame frame(0x10);
    int32_t v9;
    if (call(f_00258080, 0x260B88, i32(0x3D609C)) == 0) {
        v9 = 0x19C;
    } else {
        v9 = 0x19D;
    }
    i32(0x3D22B0) = v9;
    return ret(v9);
}
DECOMP_PORT(00260B70, 0)

// AnnounceNode406Check
static void decomp_00260BB0(void) {
    Frame frame(0x10);
    int32_t v9;
    if (call(f_00258080, 0x260BC8, i32(0x3D609C)) == 0) {
        v9 = 0x19A;
    } else {
        v9 = 0x19B;
    }
    i32(0x3D22B0) = v9;
    return ret(v9);
}
DECOMP_PORT(00260BB0, 0)

// AnnounceNode405Check
static void decomp_00260BF0(void) {
    Frame frame(0x10);
    int32_t v9;
    if (call(f_00258080, 0x260C08, i32(0x3D609C)) == 0) {
        v9 = 0x198;
    } else {
        v9 = 0x199;
    }
    i32(0x3D22B0) = v9;
    return ret(v9);
}
DECOMP_PORT(00260BF0, 0)

// AnnounceNode404Go
static void decomp_00260C30(void) {
    i32(0x3D22B0) = 0x197;
    return ret(0x197);
}
DECOMP_PORT(00260C30, 0)

// AnnounceNode403Check
static void decomp_00260C40(void) {
    Num r4 = f32(0x3D60D0);
    if (!(r4 < 2.6599998f)) {
        i32(0x3D22B0) = 0x194;
        return ret_f(r4, 0x194);
    }
    i32(0x3D22B0) = 0x196;
    return ret_f(r4, 0x196);
}
DECOMP_PORT(00260C40, kDiffFloatRet)

// AnnounceNode402Check
static void decomp_00260C80(void) {
    Num r3 = f32(0x3D60D0);
    if (!(r3 < 1.0f)) {
        i32(0x3D22B0) = 0x193;
        return ret_f(r3, 0x193);
    }
    i32(0x3D22B0) = 0x195;
    return ret_f(r3, 0x195);
}
DECOMP_PORT(00260C80, kDiffFloatRet)

// AnnounceNode401Go
static void decomp_00260CB8(void) {
    i32(0x3D22B0) = 0x1B3;
    return ret(0x1B3);
}
DECOMP_PORT(00260CB8, 0)

// AnnounceNode323Check
static void decomp_00260CC8(void) {
    Frame frame(0x10);
    int32_t v7;
    if (call(f_00120C50, 0x260CD8) != 0) {
        v7 = 0x12E;
    } else {
        v7 = 0x121;
    }
    i32(0x3D22B0) = v7;
    return ret(v7);
}
DECOMP_PORT(00260CC8, 0)

// AnnounceNode322Say
static void decomp_00260D00(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40C028);
    uint64_t v10 = u64(0x40C030);
    u64(frame.sp) = u64(0x40C020);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40C038);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x260DF4, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(00260D00, 0)

// AnnounceNode321Check
static void decomp_00260E28(void) {
    if (u8(i32(0x3D22C4) + i32(0x3D609C)) == 1 && i32(0x3D60CC) == 3) {
        i32(0x3D22B0) = 0x142;
        return ret(0x142);
    }
    i32(0x3D22B0) = 0x13D;
    return ret(0x13D);
}
DECOMP_PORT(00260E28, 0)

// AnnounceNode320Say
static void decomp_00260E78(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40BFE8);
    uint64_t v10 = u64(0x40BFF0);
    u64(frame.sp) = u64(0x40BFE0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40C000);
    uint64_t v13 = u64(0x40C008);
    u64(frame.sp + 0x18) = u64(0x40BFF8);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40C018);
    u64(frame.sp + 0x30) = u64(0x40C010);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        i32(0x4A15C4) = call(f_0023ECC0, 0x260FAC, frame.sp, 2, frame.sp + 0x80);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(00260E78, 0)

// AnnounceNode319Check
static void decomp_00260FE0(void) {
    if (i32(0x3D60CC) != 3) {
        i32(0x3D22B0) = 0x126;
        return ret(0x126);
    }
    i32(0x3D22B0) = 0x140;
    return ret(0x140);
}
DECOMP_PORT(00260FE0, 0)

// AnnounceNode318Say
static void decomp_00261010(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40BFC8);
    uint64_t v10 = u64(0x40BFD0);
    u64(frame.sp) = u64(0x40BFC0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40BFD8);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x261104, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(00261010, 0)

// AnnounceNode317Check
static void decomp_00261138(void) {
    if (u8(i32(0x3D22C4) + i32(0x3D609C)) == 1 && i32(0x3D60CC) == 5) {
        i32(0x3D22B0) = 0x13E;
        return ret(0x13E);
    }
    i32(0x3D22B0) = 0xE5;
    return ret(0xE5);
}
DECOMP_PORT(00261138, 0)

// AnnounceNode316Say
static void decomp_00261188(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40BFA8);
    uint64_t v10 = u64(0x40BFB0);
    u64(frame.sp) = u64(0x40BFA0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40BFB8);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x26127C, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(00261188, 0)

// AnnounceNode315Check
static void decomp_002612B0(void) {
    if (u8(i32(0x3D22C4) + i32(0x3D609C)) == 1 && i32(0x3D60CC) == 0) {
        i32(0x3D22B0) = 0x13C;
        return ret(0x13C);
    }
    i32(0x3D22B0) = 0x141;
    return ret(0x141);
}
DECOMP_PORT(002612B0, 0)

// AnnounceNode314Say
static void decomp_00261300(void) {
    Frame frame(0x100);
    int32_t v28;
    int32_t v3 = 0x40BF40;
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
        if (v3 == 0x40BFA0) {
            if (i32(0x3D6124) == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x60) = u64(v28);
            u64(frame.sp + 0x68) = v31;
            u64(frame.sp + 0x70) = v32;
            if (i32(0x4A15C4) == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                i32(0x4A15C4) = call(f_0023ECC0, 0x261478, frame.sp, 3, frame.sp + 0xA0);
                i32(0x3D7220) = 0;
                i32(0x4A15C0) = 0;
            }
            i32(0x3D22B0) = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00261300, 0)

// AnnounceNode313Check
static void decomp_002614B0(void) {
    int32_t v4 = i32(0x3D606C);
    int32_t i = 0;
    if (u8(0x4A0CEC) != 0) {
        for (;;) {
            int32_t v11 = u8(0x4A0CEC);
            if (u8(i + 0x4A0CE8) == v4) {
                if (u8(i32(0x3D22C4) + i32(0x3D606C)) != 1) break;
                i32(0x3D22B0) = 0x13A;
                return ret(0x13A);
            }
            ++i;
            if (i >= v11) break;
        }
    }
    i32(0x3D22B0) = 0x118;
    return ret(0x118);
}
DECOMP_PORT(002614B0, 0)

// AnnounceNode311Check
static void decomp_00261550(void) {
    Num r2 = f32(0x4A0CCC);
    Num r3 = f32(0x3D612C);
    if (!(r2 < r3)) {
        Num r6 = r2 - r3;
        r3 = 20.0f;
        if (!(20.0f < r6)) {
            i32(0x3D22B0) = 0x124;
            return ret_f(r3, 0x124);
        }
    }
    f32(0x3D612C) = r2;
    i32(0x3D22B0) = 0x128;
    return ret_f(r3, 0x128);
}
DECOMP_PORT(00261550, kDiffFloatRet)

// AnnounceNode308Check
static void decomp_002615A8(void) {
    if (i32(0x3D60CC) != 5) {
        i32(0x3D22B0) = 0x13F;
        return ret(0x13F);
    }
    i32(0x3D22B0) = 0x136;
    return ret(0x136);
}
DECOMP_PORT(002615A8, 0)

// AnnounceNode307Check
static void decomp_002615D8(void) {
    if ((uint32_t)i32(0x3D60CC) >= (uint32_t)2) {
        i32(0x3D22B0) = 0x134;
        return ret(0x134);
    }
    i32(0x3D22B0) = 0x135;
    return ret(0x135);
}
DECOMP_PORT(002615D8, 0)

// AnnounceNode306Check
static void decomp_00261608(void) {
    if (u8(i32(0x3D22B0) * 2 + 0x4A0D59) != 1) {
        i32(0x3D22B0) = 0x129;
        return ret(0x129);
    }
    i32(0x3D22B0) = 0x125;
    return ret(0x125);
}
DECOMP_PORT(00261608, 0)

// AnnounceNode305Say
static void decomp_00261648(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40BF28);
    uint64_t v10 = u64(0x40BF30);
    u64(frame.sp) = u64(0x40BF20);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40BF38);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        i32(0x4A15C4) = call(f_0023ECC0, 0x26173C, frame.sp, 1, frame.sp + 0x60);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(00261648, 0)

// AnnounceNode304Check
static void decomp_00261770(void) {
    if (i32(0x3D60DC) < 3) {
        i32(0x3D22B0) = 0x123;
        return ret(0x123);
    }
    i32(0x3D22B0) = 0x131;
    return ret(0x131);
}
DECOMP_PORT(00261770, 0)

// AnnounceNode303Check
static void decomp_002617A0(void) {
    Num r2 = f32(0x4A0CCC);
    Num r3 = f32(0x3D6128);
    if (!(r2 < r3)) {
        Num r6 = r2 - r3;
        r3 = 20.0f;
        if (!(20.0f < r6)) {
            i32(0x3D22B0) = 0x121;
            return ret_f(r3, 0x121);
        }
    }
    f32(0x3D6128) = r2;
    i32(0x3D22B0) = 0xE4;
    return ret_f(r3, 0xE4);
}
DECOMP_PORT(002617A0, kDiffFloatRet)

// AnnounceNode302Check
static void decomp_002617F8(void) {
    if (u8(i32(0x3D22B0) * 2 + 0x4A0D59) != 1) {
        i32(0x3D22B0) = 0xD9;
        return ret(0xD9);
    }
    i32(0x3D22B0) = 0x121;
    return ret(0x121);
}
DECOMP_PORT(002617F8, 0)

// AnnounceNode301Check
static void decomp_00261838(void) {
    if (u8(i32(0x3D22B0) * 2 + 0x4A0D59) != 1) {
        i32(0x3D22B0) = 0xFD;
        return ret(0xFD);
    }
    i32(0x3D22B0) = 0x121;
    return ret(0x121);
}
DECOMP_PORT(00261838, 0)

// AnnounceNode299Go
static void decomp_00261878(void) {
    i32(0x3D22B0) = -1;
    return ret(-1);
}
DECOMP_PORT(00261878, 0)

// AnnounceNode297Go
static void decomp_00261888(void) {
    i32(0x3D22B0) = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(00261888, 0)

// AnnounceNode293Check
static void decomp_00261898(void) {
    Num r4 = f32(0x3D60D0);
    if (!(2.6599998f <= r4)) {
        i32(0x3D22B0) = 0x133;
        return ret_f(r4, 0x133);
    }
    i32(0x3D22B0) = 0x12A;
    return ret_f(r4, 0x12A);
}
DECOMP_PORT(00261898, kDiffFloatRet)

// AnnounceNode291Check
static void decomp_002618D8(void) {
    int32_t v2 = u8(0xC6C80);
    int32_t i = 0;
    if (u8(0x4A0CEC) != 0) {
        for (;;) {
            int32_t v10 = u8(0x4A0CEC);
            if (u8(i + 0x4A0CE8) == v2) {
                i32(0x3D22B0) = 0x137;
                return ret(0x137);
            }
            ++i;
            if (i >= v10) break;
        }
    }
    i32(0x3D22B0) = 0x124;
    return ret(0x124);
}
DECOMP_PORT(002618D8, 0)

// AnnounceNode290Check
static void decomp_00261958(void) {
    Num r3 = f32(0x3D60D0);
    if (!(r3 < 1.0f)) {
        i32(0x3D22B0) = 0x130;
        return ret_f(r3, 0x130);
    }
    i32(0x3D22B0) = 0x127;
    return ret_f(r3, 0x127);
}
DECOMP_PORT(00261958, kDiffFloatRet)

// AnnounceNode289Go
static void decomp_00261990(void) {
    i32(0x3D22B0) = 0x122;
    return ret(0x122);
}
DECOMP_PORT(00261990, 0)

// AnnounceNode288Say
static void decomp_002619A0(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40BEE8);
    uint64_t v10 = u64(0x40BEF0);
    u64(frame.sp) = u64(0x40BEE0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40BF00);
    uint64_t v13 = u64(0x40BF08);
    u64(frame.sp + 0x18) = u64(0x40BEF8);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40BF18);
    u64(frame.sp + 0x30) = u64(0x40BF10);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        i32(0x4A15C4) = call(f_0023ECC0, 0x261AD4, frame.sp, 2, frame.sp + 0x80);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(002619A0, 0)

// AnnounceNode287Say
static void decomp_00261B08(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40BEA8);
    uint64_t v10 = u64(0x40BEB0);
    u64(frame.sp) = u64(0x40BEA0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40BEC0);
    uint64_t v13 = u64(0x40BEC8);
    u64(frame.sp + 0x18) = u64(0x40BEB8);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40BED8);
    u64(frame.sp + 0x30) = u64(0x40BED0);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        i32(0x4A15C4) = call(f_0023ECC0, 0x261C3C, frame.sp, 2, frame.sp + 0x80);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(00261B08, 0)

// AnnounceNode285Say
static void decomp_00261C70(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40BE68);
    uint64_t v10 = u64(0x40BE70);
    u64(frame.sp) = u64(0x40BE60);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40BE80);
    uint64_t v13 = u64(0x40BE88);
    u64(frame.sp + 0x18) = u64(0x40BE78);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40BE98);
    u64(frame.sp + 0x30) = u64(0x40BE90);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        i32(0x4A15C4) = call(f_0023ECC0, 0x261DA4, frame.sp, 2, frame.sp + 0x80);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(00261C70, 0)

// AnnounceNode284Check
static void decomp_00261DD8(void) {
    Num r4 = f32(0x3D60D0);
    if (!(r4 < 3.32f)) {
        i32(0x3D22B0) = 0x11E;
        return ret_f(r4, 0x11E);
    }
    i32(0x3D22B0) = 0x11D;
    return ret_f(r4, 0x11D);
}
DECOMP_PORT(00261DD8, kDiffFloatRet)

// AnnounceNode281Check
static void decomp_00261E18(void) {
    Num r4 = f32(0x3D60D0);
    if (!(3.32f <= r4)) {
        i32(0x3D22B0) = 0x11A;
        return ret_f(r4, 0x11A);
    }
    i32(0x3D22B0) = 0x120;
    return ret_f(r4, 0x120);
}
DECOMP_PORT(00261E18, kDiffFloatRet)

// AnnounceNode280Check
static void decomp_00261E58(void) {
    Num r4 = f32(0x3D60D0);
    if (!(r4 < 3.32f)) {
        i32(0x3D22B0) = 0x119;
        return ret_f(r4, 0x119);
    }
    i32(0x3D22B0) = 0x11F;
    return ret_f(r4, 0x11F);
}
DECOMP_PORT(00261E58, kDiffFloatRet)

// AnnounceNode279Check
static void decomp_00261E98(void) {
    int32_t v2 = i32(0x4A0CF0);
    if ((v2 + (int32_t)((uint32_t)v2 >> 0x1F)) >> 1 >= i32(0x3D7264)) {
        i32(0x3D22B0) = 0x139;
        return ret(0x139);
    }
    i32(0x3D22B0) = 0x11C;
    return ret(0x11C);
}
DECOMP_PORT(00261E98, 0)

// AnnounceNode278Check
static void decomp_00261ED8(void) {
    Num r4 = f32(0x3D60D0);
    if (!(r4 < 1.6600001f)) {
        i32(0x3D22B0) = 0x117;
        return ret_f(r4, 0x117);
    }
    i32(0x3D22B0) = 0x11B;
    return ret_f(r4, 0x11B);
}
DECOMP_PORT(00261ED8, kDiffFloatRet)

// AnnounceNode277Go
static void decomp_00261F18(void) {
    i32(0x3D22B0) = 0x116;
    return ret(0x116);
}
DECOMP_PORT(00261F18, 0)

// AnnounceNode275Say
static void decomp_00261F28(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = i32(0x3D6124);
    uint64_t v9 = u64(0x40BD88);
    uint64_t v10 = u64(0x40BD90);
    u64(frame.sp) = u64(0x40BD80);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40BDA0);
    uint64_t v13 = u64(0x40BDA8);
    u64(frame.sp + 0x18) = u64(0x40BD98);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40BDB8);
    u64(frame.sp + 0x30) = u64(0x40BDB0);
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
    if (i32(0x4A15C4) == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        i32(0x4A15C4) = call(f_0023ECC0, 0x26205C, frame.sp, 2, frame.sp + 0x80);
        i32(0x3D7220) = 0;
        i32(0x4A15C0) = 0;
    }
    i32(0x3D22B0) = 0x12B;
    return ret(0x12B);
}
DECOMP_PORT(00261F28, 0)
