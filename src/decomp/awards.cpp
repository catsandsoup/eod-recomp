// Awards after a race: what is counted for each of them, and who gets which.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

#include "battle_layout.h"

#include <algorithm>

extern "C" {
void f_00119290(void), f_00120C50(void), f_00120D10(void), f_00120D40(void), f_0012A270(void), f_0012A2D8(void), f_0012DC30(void);
void f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_00134D60(void), f_00134DD0(void), f_00179920(void), f_00179A08(void);
void f_001DB158(void), f_001E7780(void), f_001ED2E0(void), f_001F0E08(void), f_001F0EC0(void), f_001F0FA8(void), f_001F12F0(void);
void f_001F1548(void), f_001FD960(void), f_001FDB20(void), f_00202708(void), f_00202710(void), f_00202730(void), f_00202750(void);
void f_00202788(void), f_00203150(void), f_00213260(void), f_00331DF0(void), f_00331E48(void), f_003A30D0(void), f_003A3CC8(void);
void f_003A4D58(void), f_003A5ECC(void), f_003A5FD0(void), f_003A6130(void), f_003A7068(void), f_003A778C(void), f_003A78A0(void);
void f_003A79D8(void), f_003A7C70(void);
void eod_awards_fix_humans(uint32_t record);  // src/race_setup.cpp
}

using namespace decomp_lang;

static void decomp_001F03F0(void) {
    Frame frame(0x30);
    call(f_003A778C, 0x1F0414, 0x3CF5B8, 0x3CF4B0);
    int32_t v14 = u8(0x401658);
    i8(0x3CF4B0) = v14;
    if (i8(0x3CF5B8) == 0) {
        v14 = 0x400000 /* "rdtrdmg.sfx" */;
        i32(0x3CF5B8) = i32(0x401330 /* "all" */);
    }
    return ret(v14);
}
DECOMP_PORT(001F03F0, 0)

static void decomp_001F0458(void) {
    Frame frame(0x20);
    i32(0x3CF2F4) = 1;
    i32(0x3CF7C0) = 0;
    call(f_001ED2E0, 0x1F0480, 1);
    i32(0x3CF2EC) = 1;
    i32(0x3CF9DC) = 0x1F0B80;
    return ret(0x1F0B80);
}
DECOMP_PORT(001F0458, 0)

static void decomp_001F04A8(void) {
    Frame frame(0x30);
    call(f_003A778C, 0x1F04CC, 0x3CF6B8, 0x3CF4B0);
    i8(0x3CF4B0) = u8(0x401658);
    if (i8(0x3CF6B8) == 0) {
        i32(0x3CF6B8) = i32(0x401328 /* "nobody" */);
        i8(0x3CF6BC) = i8(0x40132C);
        i8(0x3CF6BD) = i8(0x40132D);
        i8(0x3CF6BE) = i8(0x40132E);
    }
    i32(0x3CF9DC) = 0x1F0C88;
    i32(0x3CF2EC) = 0;
    return ret(0x1F0C88);
}
DECOMP_PORT(001F04A8, 0)

static void decomp_001F0540(void) {
    Frame frame(0x30);
    call(f_003A778C, 0x1F0564, 0x3CF5B8, 0x3CF4B0);
    int32_t v14 = u8(0x401658);
    i8(0x3CF4B0) = v14;
    if (i8(0x3CF5B8) == 0) {
        v14 = 0x400000 /* "rdtrdmg.sfx" */;
        i32(0x3CF5B8) = i32(0x401328 /* "nobody" */);
        i8(0x3CF5BC) = i8(0x40132C);
        i8(0x3CF5BD) = i8(0x40132D);
        i8(0x3CF5BE) = i8(0x40132E);
    }
    return ret(v14);
}
DECOMP_PORT(001F0540, 0)

static void decomp_001F05C0(void) {
    Frame frame(0x20);
    uint64_t v6 = call_wide(f_003A4D58, 0x1F05D8, 0x3CF4B0);
    Num r12 = call_f(f_003A30D0, 0x1F05E0, v6);
    f32(0x3CF338) = r12;
    i8(0x3CF4B0) = u8(0x401658);
    f32(0x3CF330) = 0.0f;
    f32(0x3CF334) = 0.0f;
    return ret_f(r12, 0x400000 /* "rdtrdmg.sfx" */);
}
DECOMP_PORT(001F05C0, kDiffFloatRet)

static void decomp_001F0618(void) {
    Frame frame(0x40);
    i32(0x3CF9DC) = 0x1F0C88;
    i32(0x3CF2F4) = 1;
    i32(0x3CF2F8) = 0;
    i32(0x3CF2EC) = 0;
    u64(0x3CF330) = u64(0x3CF2C8);
    i32(0x3CF338) = i32(0x3CF2D0);
    call(f_001ED2E0, 0x1F0688, 1);
    i32(0x3CF2EC) = 1;
    i32(0x3CF9DC) = 0x1F0B80;
    return ret(0x1F0B80);
}
DECOMP_PORT(001F0618, 0)

static void decomp_001F06B0(void) {
    i32(0x3CF9DC) = 0x1F0C88;
    i32(0x3CF2F8) = 1;
    i32(0x3CF2F0) = 0;
    uint64_t v10 = u64(0x3CF2C8);
    u64(0x3CF320) = v10;
    i32(0x3CF328) = i32(0x3CF2D0);
    return ret(v10);
}
DECOMP_PORT(001F06B0, 0)

static void decomp_001F0708(void) {
    i32(0x3CF2F0) = 1;
    i32(0x3CF9DC) = 0x1F0778;
    u64(0x3CF2B8) = u64(0x3CF2C8);
    i32(0x3CF2C0) = i32(0x3CF2D0);
    uint64_t v14 = u64(0x3CF2C8);
    u64(0x3CF310) = v14;
    i32(0x3CF318) = i32(0x3CF2D0);
    return ret(v14);
}
DECOMP_PORT(001F0708, 0)

static void decomp_001F0778(void) {
    u64(0x3CF2A8) = u64(0x3CF2C8);
    i32(0x3CF2B0) = i32(0x3CF2D0);
    return ret(0x3D0000);
}
DECOMP_PORT(001F0778, 0)

static void decomp_001F07A8(void) {
    i32(0x3CF2EC) = 1;
    i32(0x3CF9DC) = 0x1F0C88;
    i32(0x3CF7B8) = 0;
    return ret(0x1F0C88);
}
DECOMP_PORT(001F07A8, 0)

static void decomp_001F07D0(void) {
    Frame frame(0x20);
    i32(0x3CF2F4) = 1;
    call(f_001ED2E0, 0x1F07F0, 1);
    i32(0x3CF2EC) = 1;
    i32(0x3CF9DC) = 0x1F0B80;
    i32(0x3CF7B8) = 2;
    return ret(0x1F0B80);
}
DECOMP_PORT(001F07D0, 0)

static void decomp_001F0828(void) {
    Frame frame(0x20);
    i32(0x3CF2F4) = 1;
    call(f_001ED2E0, 0x1F0848, 1);
    i32(0x3CF2EC) = 1;
    i32(0x3CF9DC) = 0x1F0B80;
    return ret(0x1F0B80);
}
DECOMP_PORT(001F0828, 0)

static void decomp_001F0870(void) {
    int32_t v2 = i32(0x3CF308) ^ 1;
    i32(0x3CF308) = v2;
    return ret(v2);
}
DECOMP_PORT(001F0870, 0)

static void decomp_001F0888(void) {
    int32_t v2 = i32(0x3CF304) ^ 1;
    i32(0x3CF304) = v2;
    return ret(v2);
}
DECOMP_PORT(001F0888, 0)

static void decomp_001F08A0(void) {
    int32_t v2 = i32(0x3CF300) ^ 1;
    i32(0x3CF300) = v2;
    return ret(v2);
}
DECOMP_PORT(001F08A0, 0)

static void decomp_001F08B8(void) {
    int32_t v2 = i32(0x3CF2FC) ^ 1;
    i32(0x3CF2FC) = v2;
    return ret(v2);
}
DECOMP_PORT(001F08B8, 0)

static void decomp_001F08D0(void) {
    Frame frame(0x10);
    int32_t v2 = i32(0x3CF23C);
    int32_t v5 = i32(0x494F30);
    if (v5 != 0) {
        v5 = v2 + 1 < v5;
        if (v2 + 1 >= 0 && v5 != 0) {
            int32_t v16 = i32(0x494F38);
            int32_t v19 = v2 * 0x30C + v16 + 0x30C;
            int32_t v20 = v2 * 0x30C + v16;
            v5 = 0;
            if (abs(f32(v20) - f32(v19)) <= 1.1920929e-07f) {
                int32_t v29 = i32(v20 + 4);
                i32(v20 + 4) = i32(v19 + 4);
                i32(v19 + 4) = v29;
                v5 = call(f_001F0E08, 0x1F0960);
            }
        }
    }
    return ret(v5);
}
DECOMP_PORT(001F08D0, 0)

static void decomp_001F0970(void) {
    Frame frame(0x10);
    int32_t v2 = i32(0x3CF23C);
    int32_t v5 = i32(0x494F30);
    if (v5 != 0) {
        v5 = v2 - 1 < v5;
        if (v2 - 1 >= 0 && v5 != 0) {
            int32_t v16 = i32(0x494F38);
            int32_t v19 = v2 * 0x30C + v16 - 0x30C;
            int32_t v20 = v2 * 0x30C + v16;
            v5 = 0;
            if (abs(f32(v20) - f32(v19)) <= 1.1920929e-07f) {
                int32_t v29 = i32(v20 + 4);
                i32(v20 + 4) = i32(v19 + 4);
                i32(v19 + 4) = v29;
                v5 = call(f_001F0E08, 0x1F0A00);
            }
        }
    }
    return ret(v5);
}
DECOMP_PORT(001F0970, 0)

static void decomp_001F0A10(void) {
    Frame frame(0x50);
    int32_t v5 = i32(0x494F30);
    if (v5 > 0) {
        int32_t v17 = i32(0x3CF23C) * 0x30C;
        call(f_003A5FD0, 0x1F0A5C, i32(0x494F38) + v17, 0, 0x30C);
        f32(v17 + i32(0x494F38)) = -999.0f;
        call(f_001F0E08, 0x1F0A78);
        int32_t v31 = i32(0x494F30);
        v5 = v31 - 1;
        i32(0x494F30) = v5;
        if (v31 - 2 < i32(0x3CF23C)) i32(0x3CF23C) = v31 - 2;
    }
    return ret(v5);
}
DECOMP_PORT(001F0A10, 0)

static void decomp_001F0AB8(void) {
    i32(0x3CF2E8) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(001F0AB8, 0)

static void decomp_001F0AC8(void) {
    i32(0x3CF2E8) = 1;
    return ret(1);
}
DECOMP_PORT(001F0AC8, 0)

static void decomp_001F0AD8(void) {
    i32(0x3CF9DC) = 0x1F0C88;
    i32(0x3CF2EC) = 0;
    return ret(0x1F0C88);
}
DECOMP_PORT(001F0AD8, 0)

static void decomp_001F0AF8(void) {
    Num r2 = f32(0x3CE9B8);
    u64(0x3CF248) = u64(0x3CE988);
    u64(0x3CF250) = u64(0x3CE990);
    u64(0x3CF258) = u64(0x3CE998);
    u64(0x3CF260) = u64(0x3CE9A0);
    u64(0x3CF268) = u64(0x3CE9A8);
    u64(0x3CF270) = u64(0x3CE9B0);
    f32(0x3CF5B4) = r2;
    return ret_f(r2, 0x3D0000);
}
DECOMP_PORT(001F0AF8, kDiffFloatRet)

static void decomp_001F0B80(void) {
    Frame frame(0x80);
    int32_t v7 = -1;
    int32_t i = 0;
    if (i32(0x4950E0) > 0) {
        for (;;) {
            int32_t car = call(f_00179A08, 0x1F0BD0, i);
            Num r23 = f32(0x3CF2CC);
            Num r25 = f32(car + 0x88) - f32(0x3CF2C8);
            Num r26 = f32(0x3CF2D0);
            f32(frame.sp) = r25;
            Num r30 = f32(car + 0x8C) - r23;
            f32(frame.sp + 4) = r30;
            Num r32 = f32(car + 0x90) - r26;
            f32(frame.sp + 8) = r32;
            if (r25 * r25 + r30 * r30 + r32 * r32 < 2.25f) {
                v7 = i;
                break;
            }
            ++i;
            if (i >= i32(0x4950E0)) break;
        }
    }
    return ret(call(f_003A7068, 0x1F0C64, 0x3CF4B0, 0x4017E0 /* "%s %d" */, 0x3CF4B0, v7));
}
DECOMP_PORT(001F0B80, 0)

static void decomp_001F0C88(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001F0C88, 0)

static void decomp_001F0C90(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t v6 = -1;
    int32_t i = 0;
    if (i32(0x4950E0) > 0) {
        for (;;) {
            int32_t car = call(f_00179A08, 0x1F0CD8, i);
            Num r22 = f32(self + 4);
            Num r24 = f32(car + 0x88) - f32(self);
            Num r25 = f32(self + 8);
            f32(frame.sp) = r24;
            Num r27 = f32(car + 0x8C) - r22;
            f32(frame.sp + 4) = r27;
            Num r29 = f32(car + 0x90) - r25;
            f32(frame.sp + 8) = r29;
            if (r24 * r24 + r27 * r27 + r29 * r29 < 2.25f) {
                v6 = i;
                break;
            }
            ++i;
            if (i >= i32(0x4950E0)) break;
        }
    }
    return ret(v6);
}
DECOMP_PORT(001F0C90, 0)

static void decomp_001F0D68(void) {
    return ret(0 < i32(0x494F30));
}
DECOMP_PORT(001F0D68, 0)

static void decomp_001F0D78(void) {
    return ret(i32(0x494F18));
}
DECOMP_PORT(001F0D78, 0)

static void decomp_001F0D88(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(0x3CF224) = self;
    call(f_001E7780, 0x1F0DA8, 0x4016D0 /* "intrlude.val" */);
    i32(0x3CF224) = 0;
    i32(0x494F18) = 1;
    return ret(1);
}
DECOMP_PORT(001F0D88, kDiffNoResult)

static void decomp_001F0DC8(void) {
    Frame frame(0x20);
    int32_t v5 = call(f_001F0EC0, 0x1F0DDC);
    int32_t v8 = i32(0x494F38);
    if (v8 != 0) {
        v5 = call(f_0012DC38, 0x1F0DF0, v8);
        i32(0x494F38) = 0;
    }
    return ret(v5);
}
DECOMP_PORT(001F0DC8, kDiffNoResult)

static void decomp_001F0E08(void) {
    return tail(f_003A6130, i32(0x494F38), i32(0x494F30), 0x30C, 0x1F0E28);
}
DECOMP_PORT(001F0E08, 0)

static void decomp_001F0E28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r3 = f32(b);
    if (r3 < -1.0f) return ret_f(-1.0f, -1);
    Num r7 = f32(self);
    if (r7 < -1.0f) return ret_f(-1.0f, 1);
    Num r13 = abs(r7 - r3);
    if (r13 <= 1.1920929e-07f) return ret_f(r13, i32(self + 4) - i32(b + 4));
    int32_t v21 = 1;
    if (r7 < r3) v21 = -1;
    return ret_f(r13, v21);
}
DECOMP_PORT(001F0E28, kDiffFloatRet)

static void decomp_001F0EC0(void) {
    Frame frame(0x40);
    int32_t v35;
    int32_t v4 = 0;
    for (;;) {
        int32_t v9 = v4 * 0x10;
        int32_t v10 = v9 + i32(0x3CF33C);
        int32_t v11 = i32(v10);
        int32_t v12 = i32(0x3CF33C);
        if (v11 != 0) {
            call(f_0012DC38, 0x1F0F00, v11);
            v10 = v9 + i32(0x3CF33C);
            v12 = i32(0x3CF33C);
        }
        i32(v10) = 0;
        int32_t v18 = v4 * 0x10 + 0x10;
        int32_t v20 = i32(v18 + v12);
        int32_t v21 = v18 + v12;
        if (v20 != 0) {
            call(f_0012DC38, 0x1F0F30, v20);
            v21 = v18 + i32(0x3CF33C);
        }
        int32_t v27 = i32(0x3CF33C);
        int32_t v28 = v4 * 0x10 + 0x20;
        i32(v21) = 0;
        int32_t v29 = v28 + v27;
        int32_t v30 = i32(v29);
        v4 += 3;
        if (v30 != 0) {
            call(f_0012DC38, 0x1F0F60, v30);
            v29 = v28 + i32(0x3CF33C);
        }
        v35 = v4 < 0x21;
        i32(v29) = 0;
        if (v35 == 0) {
            int32_t v36 = i32(0x3CF33C);
            if (v36 == 0) {
                i32(0x3CF33C) = 0;
            } else {
                v35 = call(f_0012DC38, 0x1F0F88, v36);
                i32(0x3CF33C) = 0;
            }
            return ret(v35);
        }
    }
}
DECOMP_PORT(001F0EC0, kDiffNoResult)

static void decomp_001F0FA8(void) {
    Frame frame(0x70);
    int32_t v14 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v130;
    int32_t v132;
    int32_t v10;
    int32_t v18;
    int32_t car;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v42;
    Num r43;
    int32_t v44;
    int32_t v45;
    Num r50;
    Num r53;
    Num r57;
    int32_t v63;
    int32_t v65;
    int32_t v70;
    int32_t v72;
    int32_t v77;
    Num r78;
    int32_t v79;
    Num r84;
    Num r87;
    Num r91;
    int32_t v97;
    int32_t v99;
    int32_t v102;
    int32_t v104;
    int32_t v109;
    Num r110;
    int32_t v111;
    int32_t v112;
    Num r115;
    Num r117;
    Num r120;
    Num r124;
    v10 = 0;
    if (b > 0) {
        v14 = 0xE8;
        for (;;) {
            v18 = v10 * v14 + self;
            i32(v18 + 0xC) = i32(v18 + 0x10);
            i32(v18 + 0x14) = i32(v18 + 0x18);
            car = call(f_00179A08, 0x1F1000, i32(v18));
            f32(v18 + 0xA8) = max(f32(car + 0x1B64), f32(v18 + 0xA8));
            f32(v18 + 0xAC) = min(f32(car + 0x1B64), f32(v18 + 0xAC));
            v35 = 1;
            if (!(f32(car + 0x74) < 0.0f)) v35 = 0;
            v36 = i32(car + 0x1BB8);
            v37 = 0;
            i32(v18 + 0x18) = v35;
            if (v36 == 0) v37 = v35 ^ 1;
            v42 = i32(kRaceTick);
            r43 = f32(v18 + 0x1C) - f32(car + 0x88);
            v44 = i32(v18 + 0x28);
            v45 = i32(v18 + 0x34);
            i32(v18 + 0x10) = v37;
            f32(frame.sp) = r43;
            i32(v18 + 0x34) = v45 + (v42 - v44);
            r50 = f32(v18 + 0x20) - f32(car + 0x8C);
            f32(frame.sp + 4) = r50;
            r53 = f32(v18 + 0x24) - f32(car + 0x90);
            r57 = sqrt(r43 * r43 + r50 * r50 + r53 * r53);
            f32(frame.sp + 8) = r53;
            f32(v18 + 0x2C) = max(r57, f32(v18 + 0x2C));
            f32(v18 + 0x30) = f32(v18 + 0x30) + r57;
            v63 = i32(car + 0x90);
            u64(v18 + 0x1C) = u64(car + 0x88);
            i32(v18 + 0x24) = v63;
            v65 = i32(kRaceTick);
            i32(v18 + 0x28) = v65;
            i32(v18 + 0x38) = i32(v18 + 0x38) + 1;
            if (i32(v18 + 0xC) != 0) {
                if (i32(v18 + 0x10) != 0) {
                    v72 = i32(v18 + 0x14);
                    goto L1F11E0;
                }
                v77 = i32(v18 + 0x48);
                r78 = f32(v18 + 0x3C) - f32(car + 0x88);
                v79 = i32(v18 + 0x54);
                f32(frame.sp) = r78;
                i32(v18 + 0x54) = v79 + (v65 - v77);
                r84 = f32(v18 + 0x40) - f32(car + 0x8C);
                f32(frame.sp + 4) = r84;
                r87 = f32(v18 + 0x44) - f32(car + 0x90);
                r91 = sqrt(r78 * r78 + r84 * r84 + r87 * r87);
                f32(frame.sp + 8) = r87;
                f32(v18 + 0x4C) = max(r91, f32(v18 + 0x4C));
                f32(v18 + 0x50) = f32(v18 + 0x50) + r91;
                v97 = i32(car + 0x90);
                u64(v18 + 0x3C) = u64(car + 0x88);
                i32(v18 + 0x44) = v97;
                v99 = i32(kRaceTick);
                i32(v18 + 0x58) = i32(v18 + 0x58) + 1;
                i32(v18 + 0x48) = v99;
            } else {
                if (i32(v18 + 0x10) == 0) {
                    v72 = i32(v18 + 0x14);
                    goto L1F11E0;
                }
                v70 = i32(car + 0x90);
                u64(v18 + 0x3C) = u64(car + 0x88);
                i32(v18 + 0x44) = v70;
                i32(v18 + 0x48) = i32(kRaceTick);
            }
            v72 = i32(v18 + 0x14);
L1F11E0:
            v102 = i32(v18 + 0x18);
            if (v72 != 0) {
                if (v102 != 0) {
                    ++v10;
                    goto L1F12C0;
                }
                v109 = i32(v18 + 0x68);
                r110 = f32(v18 + 0x5C) - f32(car + 0x88);
                v111 = i32(v18 + 0x74);
                v112 = i32(kRaceTick);
                f32(frame.sp) = r110;
                r115 = f32(car + 0x8C);
                i32(v18 + 0x74) = v111 + (v112 - v109);
                r117 = f32(v18 + 0x60) - r115;
                f32(frame.sp + 4) = r117;
                r120 = f32(v18 + 0x64) - f32(car + 0x90);
                r124 = sqrt(r110 * r110 + r117 * r117 + r120 * r120);
                f32(frame.sp + 8) = r120;
                f32(v18 + 0x6C) = max(r124, f32(v18 + 0x6C));
                f32(v18 + 0x70) = f32(v18 + 0x70) + r124;
                v130 = i32(car + 0x90);
                u64(v18 + 0x5C) = u64(car + 0x88);
                i32(v18 + 0x64) = v130;
                v132 = i32(kRaceTick);
                i32(v18 + 0x78) = i32(v18 + 0x78) + 1;
                i32(v18 + 0x68) = v132;
            } else {
                if (v102 == 0) {
                    ++v10;
                    goto L1F12C0;
                }
                v104 = i32(car + 0x90);
                u64(v18 + 0x5C) = u64(car + 0x88);
                i32(v18 + 0x64) = v104;
                i32(v18 + 0x68) = i32(kRaceTick);
            }
            ++v10;
L1F12C0:
            v14 = 0xE8;
            if (v10 >= b) break;
        }
    }
    return ret(v14);
}
DECOMP_PORT(001F0FA8, kDiffNoResult)

static void decomp_001F12F0(void) {
    Frame frame(0xA0);
    int32_t v41;
    int32_t v106;
    int32_t v110;
    int32_t v14 = call(f_00134DD0, 0x1F1328, 0x402900 /* "titles.val" */);
    int32_t i = 0;
    if (v14 == 0) return tail(frame, f_00331E48, 0x402910 /* "Awards: value file 'titles.val' not found!" */);
    int32_t v35 = 0;
    for (;;) {
        int32_t v36 = i32(v14);
        for (;;) {
            v41 = call_at(i32(v36 + 0xC), 0x1F1504, v14, v35);
            if (v41 == 0) return tail(frame, f_00134D60, v14);
            int32_t v64 = call_at(i32(i32(v41) + 8), 0x1F1384, v41);
            if (call(f_003A79D8, 0x1F1398, 0x402960 /* "title" */, v64, 5) != 0) {
                ++v35;
                break;
            }
            if (call_at(i32(i32(v41) + 0xC), 0x1F13BC, v41, 0x402968 /* "type" */) != 0) {
                int32_t v89 = i32(v41);
                if (call_at(i32(v89 + 0xC), 0x1F13F0, v41, 0x402998 /* "name" */) != 0) {
                    v106 = -1;
                    int32_t j = 0;
                    v110 = call_at(i32(i32(v41) + 0x14), 0x1F1428, v41, 0x402968 /* "type" */);
                    int32_t length = call(f_003A78A0, 0x1F1434, v110);
                    ++v35;
                    for (;;) {
                        if (call(f_003A79D8, 0x1F146C, v110, i32(j * 0x2C + 0x3CF9E4), length) == 0) {
                            v106 = j;
                            break;
                        }
                        ++j;
                        if (j >= 0x16) break;
                    }
                    if (v106 >= 0) {
                        int32_t v143 = v106 * 0x2C + 0x3CF9E0;
                        if (i32(v143 + 0x28) >= 0) call(f_00331E48, 0x1F14C0, 0x4029E8 /* "title type "%s" - rank is set, are there two table entries f" */, v110);
                        int32_t v152 = i32(v41);
                        i32(v143 + 0x28) = i;
                        ++i;
                        int32_t v157 = call_at(i32(v152 + 0x14), 0x1F14DC, v41, 0x402998 /* "name" */);
                        call(f_003A7C70, 0x1F14EC, v143 + 8, v157, 0x1D);
                        i8(v143 + 0x25) = 0;
                        break;
                    }
                    call(f_00331E48, 0x1F1490, 0x4029C8 /* "title type "%s" not found!" */, v110);
                    v36 = i32(v14);
                } else {
                    ++v35;
                    call(f_00331E48, 0x1F1408, 0x4029A0 /* "title table has no "name", skipping" */);
                    v36 = i32(v14);
                }
            } else {
                ++v35;
                call(f_00331E48, 0x1F13D4, 0x402970 /* "title table has no "type", skipping" */);
                v36 = i32(v14);
            }
        }
    }
}
DECOMP_PORT(001F12F0, kDiffNoResult)

static void decomp_001F1548(void) {
    Frame frame(0xB0);
    int32_t v40;
    int32_t v116;
    int32_t v119;
    int32_t v123;
    int32_t v14 = call(f_00134DD0, 0x1F1580, 0x403068 /* "awards.val" */);
    if (v14 == 0) return tail(frame, f_00331E48, 0x403078 /* "Awards: value file 'awards.val' not found!" */);
    i32(frame.sp) = 0;
    int32_t v34 = 0;
    for (;;) {
        int32_t v35 = i32(v14);
        for (;;) {
            v40 = call_at(i32(v35 + 0xC), 0x1F17B8, v14, v34);
            if (v40 == 0) return tail(frame, f_00134D60, v14);
            int32_t v63 = call_at(i32(i32(v40) + 8), 0x1F15DC, v40);
            if (call(f_003A79D8, 0x1F15F0, 0x4030C8 /* "award" */, v63, 5) != 0) {
                ++v34;
                break;
            }
            if (call_at(i32(i32(v40) + 0xC), 0x1F1614, v40, 0x402968 /* "type" */) != 0) {
                int32_t v88 = i32(v40);
                if (call_at(i32(v88 + 0xC), 0x1F1648, v40, 0x402998 /* "name" */) != 0) {
                    int32_t v102 = i32(v40);
                    if (call_at(i32(v102 + 0xC), 0x1F167C, v40, 0x403120 /* "desc" */) != 0) {
                        v116 = i32(v40);
                    } else {
                        call(f_00331E48, 0x1F1690, 0x403128 /* "award table has no "desc", please fill it in!" */);
                        v116 = i32(v40);
                    }
                    v119 = -1;
                    int32_t i = 0;
                    v123 = call_at(i32(v116 + 0x14), 0x1F16AC, v40, 0x402968 /* "type" */);
                    int32_t length = call(f_003A78A0, 0x1F16B8, v123);
                    ++v34;
                    for (;;) {
                        if (call(f_003A79D8, 0x1F16EC, i32(i * 0x50 + 0x3CFDAC), v123, length) == 0) {
                            v119 = i;
                            break;
                        }
                        ++i;
                        if (i >= 0x4A) break;
                    }
                    if (v119 >= 0) {
                        int32_t v156 = v119 * 0x50 + 0x3CFDA8;
                        if (i32(v156 + 0x4C) >= 0) call(f_00331E48, 0x1F1740, 0x403178 /* "award type "%s" - rank is set, are there two table entries f" */, v123);
                        int32_t v167 = i32(v40);
                        i32(v156 + 0x4C) = i32(frame.sp);
                        int32_t v169 = i32(v167 + 0x14);
                        i32(frame.sp) = i32(frame.sp) + 1;
                        int32_t v173 = call_at(v169, 0x1F1768, v40, 0x402998 /* "name" */);
                        call(f_003A7C70, 0x1F1778, v156 + 8, v173, 0x18);
                        i8(v156 + 0x20) = 0;
                        int32_t v187 = call_at(i32(i32(v40) + 0x14), 0x1F1790, v40, 0x403120 /* "desc" */);
                        call(f_003A7C70, 0x1F17A0, v156 + 0x21, v187, 0x27);
                        i8(v156 + 0x48) = 0;
                        break;
                    }
                    call(f_00331E48, 0x1F1710, 0x403158 /* "award type "%s" not found!" */, v123);
                    v35 = i32(v14);
                } else {
                    ++v34;
                    call(f_00331E48, 0x1F1660, 0x4030F8 /* "award table has no "name", skipping" */);
                    v35 = i32(v14);
                }
            } else {
                ++v34;
                call(f_00331E48, 0x1F162C, 0x4030D0 /* "award table has no "type", skipping" */);
                v35 = i32(v14);
            }
        }
    }
}
DECOMP_PORT(001F1548, kDiffNoResult)

static void decomp_001F17F8(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v128;
    uint64_t v129;
    uint64_t v131;
    uint64_t v132;
    int32_t v133;
    int32_t v13;
    int32_t v18;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v27;
    int32_t v44;
    int32_t v46;
    int32_t v53;
    int32_t v54;
    int32_t v56;
    int32_t v75;
    int32_t v77;
    Num r79;
    uint64_t v80;
    int32_t v92;
    int32_t v96;
    int32_t v97;
    int32_t v98;
    int32_t v99;
    int32_t v103;
    int32_t v104;
    int32_t v105;
    int32_t v119;
    uint64_t v127;
    v13 = i32(self);
    if ((v13 & 0x100) == 0) {
        v18 = 0x8000217;
        if (v13 != 0x8000217) return ret(v18);
    }
    v20 = i32(self + 0x1228);
    v21 = -1;
    v22 = 0;
    if (v20 <= 0) {
        v18 = 0xE8;
    } else {
        for (;;) {
            v27 = v22 * 0xE8;
            if (i32(self + v27 + 0x84) <= 0) {
                ++v22;
            } else if (v21 >= 0 && !(f32(self + v27 + 0x98) < f32(v21 * 0xE8 + self + 0x98))) {
                ++v22;
            } else {
                v21 = v22;
                ++v22;
            }
            if (v22 >= v20) {
                v18 = 0xE8;
                if (v21 < 0) break;
                v44 = i32(v21 * v18 + self + 0x10);
                v18 = -1;
                if (v44 == 0) break;
                v46 = 0x3CFDA8;
                i32(frame.sp + 0x34) = v18;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v53 = i32(0x3CFDA8);
                for (;;) {
                    if (v53 == 0x44) {
                        v54 = v46;
                        break;
                    }
                    v56 = v46 + 0x50;
                    if (i32(v46 + 0x50) == 0x44) {
                        v54 = v56;
                        break;
                    }
                    v46 += 0xA0;
                    if (v46 >= 0x3D14C8) {
                        v54 = 0x3CFDA8;
                        call(f_00331DF0, 0x1F1944, 0x403010 /* "get_award_type: type %d not found!" */, 0x44, 0x44, 0x3D14C8, self + 0x84, v20);
                        break;
                    }
                    v53 = i32(v46);
                }
                call(f_003A7C70, 0x1F1958, frame.sp, v54 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                v75 = v21 * 0xE8;
                i8(frame.sp + 0x19) = 0;
                v77 = i32(v54);
                i32(frame.sp + 0x34) = i32(v54 + 0x4C);
                r79 = f32(self + v75 + 0x98);
                i32(frame.sp + 0x38) = v77;
                v80 = call_wide(f_003A3CC8, 0x1F1988, r79);
                call(f_003A7068, 0x1F1998, frame.sp + 0x19, 0x4033A8 /* "%.3f seconds" */, v80);
                v18 = i32(self + v75 + 0xC);
                v92 = i32(frame.sp + 0x34);
                v96 = v18 * 0x84 + b;
                if (v92 < 0) break;
                v97 = i32(v96 + 0x78);
                v98 = 0;
                v99 = v97;
                if (v97 > 0) {
                    v103 = v98 < 2;
                    if (v92 < i32(v96 + 0x34)) goto L1F1A0C;
                    v104 = v97;
                    v105 = v96 + 0x34;
                    ++v98;
                    for (;;) {
                        v105 += 0x3C;
                        if (v98 >= v104 || i32(frame.sp + 0x34) < i32(v105)) break;
                        ++v98;
                    }
                }
                v103 = v98 < 2;
L1F1A0C:
                v18 = 2;
                if (v103 == 0) break;
                if (v99 == v18) {
                    v97 = 1;
                    i32(v96 + 0x78) = 1;
                }
                v119 = v98 * 0x3C + v96;
                call(f_003A5ECC, 0x1F1A48, v119 + 0x3C, v119, (v97 - v98) * 0x3C);
                v127 = u64(frame.sp + 8);
                v128 = u64(frame.sp + 0x10);
                v129 = u64(frame.sp + 0x18);
                u64(v119) = u64(frame.sp);
                u64(v119 + 8) = v127;
                u64(v119 + 0x10) = v128;
                u64(v119 + 0x18) = v129;
                v131 = u64(frame.sp + 0x28);
                v132 = u64(frame.sp + 0x30);
                v133 = i32(frame.sp + 0x38);
                u64(v119 + 0x20) = u64(frame.sp + 0x20);
                u64(v119 + 0x28) = v131;
                u64(v119 + 0x30) = v132;
                i32(v119 + 0x38) = v133;
                v18 = i32(v96 + 0x78) + 1;
                i32(v96 + 0x78) = v18;
                break;
            }
        }
    }
    return ret(v18);
}
DECOMP_PORT(001F17F8, 0)

static void decomp_001F1B00(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v128;
    uint64_t v129;
    uint64_t v131;
    uint64_t v132;
    int32_t v133;
    int32_t v13;
    int32_t v18;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v27;
    int32_t v44;
    int32_t v46;
    int32_t v53;
    int32_t v54;
    int32_t v56;
    int32_t v75;
    int32_t v77;
    Num r79;
    uint64_t v80;
    int32_t v92;
    int32_t v96;
    int32_t v97;
    int32_t v98;
    int32_t v99;
    int32_t v103;
    int32_t v104;
    int32_t v105;
    int32_t v119;
    uint64_t v127;
    v13 = i32(self);
    if ((v13 & 0x100) == 0) {
        v18 = 0x8000217;
        if (v13 != 0x8000217) return ret(v18);
    }
    v20 = i32(self + 0x1228);
    v21 = -1;
    v22 = 0;
    if (v20 <= 0) {
        v18 = 0xE8;
    } else {
        for (;;) {
            v27 = v22 * 0xE8;
            if (i32(self + v27 + 0x84) <= 0) {
                ++v22;
            } else if (v21 >= 0 && !(f32(v21 * 0xE8 + self + 0x9C) < f32(self + v27 + 0x9C))) {
                ++v22;
            } else {
                v21 = v22;
                ++v22;
            }
            if (v22 >= v20) {
                v18 = 0xE8;
                if (v21 < 0) break;
                v44 = i32(v21 * v18 + self + 0x10);
                v18 = -1;
                if (v44 == 0) break;
                v46 = 0x3CFDA8;
                i32(frame.sp + 0x34) = v18;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v53 = i32(0x3CFDA8);
                for (;;) {
                    if (v53 == 0x45) {
                        v54 = v46;
                        break;
                    }
                    v56 = v46 + 0x50;
                    if (i32(v46 + 0x50) == 0x45) {
                        v54 = v56;
                        break;
                    }
                    v46 += 0xA0;
                    if (v46 >= 0x3D14C8) {
                        v54 = 0x3CFDA8;
                        call(f_00331DF0, 0x1F1C4C, 0x403010 /* "get_award_type: type %d not found!" */, 0x45, 0x45, 0x3D14C8, self + 0x84, v20);
                        break;
                    }
                    v53 = i32(v46);
                }
                call(f_003A7C70, 0x1F1C60, frame.sp, v54 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                v75 = v21 * 0xE8;
                i8(frame.sp + 0x19) = 0;
                v77 = i32(v54);
                i32(frame.sp + 0x34) = i32(v54 + 0x4C);
                r79 = f32(self + v75 + 0x9C);
                i32(frame.sp + 0x38) = v77;
                v80 = call_wide(f_003A3CC8, 0x1F1C90, r79);
                call(f_003A7068, 0x1F1CA0, frame.sp + 0x19, 0x4033A8 /* "%.3f seconds" */, v80);
                v18 = i32(self + v75 + 0xC);
                v92 = i32(frame.sp + 0x34);
                v96 = v18 * 0x84 + b;
                if (v92 < 0) break;
                v97 = i32(v96 + 0x78);
                v98 = 0;
                v99 = v97;
                if (v97 > 0) {
                    v103 = v98 < 2;
                    if (v92 < i32(v96 + 0x34)) goto L1F1D14;
                    v104 = v97;
                    v105 = v96 + 0x34;
                    ++v98;
                    for (;;) {
                        v105 += 0x3C;
                        if (v98 >= v104 || i32(frame.sp + 0x34) < i32(v105)) break;
                        ++v98;
                    }
                }
                v103 = v98 < 2;
L1F1D14:
                v18 = 2;
                if (v103 == 0) break;
                if (v99 == v18) {
                    v97 = 1;
                    i32(v96 + 0x78) = 1;
                }
                v119 = v98 * 0x3C + v96;
                call(f_003A5ECC, 0x1F1D50, v119 + 0x3C, v119, (v97 - v98) * 0x3C);
                v127 = u64(frame.sp + 8);
                v128 = u64(frame.sp + 0x10);
                v129 = u64(frame.sp + 0x18);
                u64(v119) = u64(frame.sp);
                u64(v119 + 8) = v127;
                u64(v119 + 0x10) = v128;
                u64(v119 + 0x18) = v129;
                v131 = u64(frame.sp + 0x28);
                v132 = u64(frame.sp + 0x30);
                v133 = i32(frame.sp + 0x38);
                u64(v119 + 0x20) = u64(frame.sp + 0x20);
                u64(v119 + 0x28) = v131;
                u64(v119 + 0x30) = v132;
                i32(v119 + 0x38) = v133;
                v18 = i32(v96 + 0x78) + 1;
                i32(v96 + 0x78) = v18;
                break;
            }
        }
    }
    return ret(v18);
}
DECOMP_PORT(001F1B00, 0)

static void decomp_001F1E08(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v140;
    int32_t v15;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v145;
    int32_t v22;
    int32_t v146;
    int32_t v148;
    int32_t v25;
    int32_t v29;
    int32_t v172;
    int32_t v175;
    int32_t v176;
    int32_t v177;
    int32_t v178;
    int32_t v51;
    int32_t v52;
    int32_t v182;
    int32_t v183;
    int32_t v184;
    int32_t v67;
    int32_t v198;
    int32_t v77;
    uint64_t v206;
    uint64_t v207;
    uint64_t v208;
    uint64_t v210;
    int32_t v83;
    uint64_t v211;
    int32_t v212;
    int32_t v93;
    int32_t v98;
    int32_t v100;
    int32_t v110;
    int32_t v115;
    int32_t v117;
    v10 = i32(self);
    if ((v10 & 0x100) == 0) {
        v15 = 0x8000217;
        if (v10 != 0x8000217) return ret(v15);
    }
    v15 = i32(self + 0x1228);
    v17 = -1;
    v18 = -1;
    v19 = 0;
    if (v15 > 0) {
        v20 = v15;
        v22 = v20 & 3;
        v25 = self + 8;
        if (v20 > 0) {
            if (v22 == 0) {
                v52 = i32(v25 + 0x7C);
                goto L1F1FAC;
            }
            if (v22 < 2) {
                v51 = i32(v25 + 0x7C);
                goto L1F1F3C;
            }
            v29 = i32(v25 + 0x7C);
            if (v22 >= 3) {
                if (v29 <= 0) {
                    v25 += 0xE8;
                } else {
                    v17 = 0;
                    if (v18 >= 0 && !(f32(v25 + 0x90) < f32(v18 * 0xE8 + self + 0x98))) {
                        v25 += 0xE8;
                    } else {
                        v18 = v19;
                        v25 += 0xE8;
                    }
                }
                ++v19;
                v29 = i32(v25 + 0x7C);
            }
            if (v29 <= 0) {
                v25 += 0xE8;
            } else {
                if (v17 < 0 || f32(v17 * 0xE8 + self + 0x9C) < f32(v25 + 0x94)) v17 = v19;
                if (v18 >= 0 && !(f32(v25 + 0x90) < f32(v18 * 0xE8 + self + 0x98))) {
                    v25 += 0xE8;
                } else {
                    v18 = v19;
                    v25 += 0xE8;
                }
            }
            ++v19;
        }
        v51 = i32(v25 + 0x7C);
L1F1F3C:
        if (v51 <= 0) {
            ++v19;
        } else {
            if (v17 < 0 || f32(v17 * 0xE8 + self + 0x9C) < f32(v25 + 0x94)) v17 = v19;
            if (v18 >= 0 && !(f32(v25 + 0x90) < f32(v18 * 0xE8 + self + 0x98))) {
                ++v19;
            } else {
                v18 = v19;
                ++v19;
            }
        }
        v15 = v19 < v20;
        v25 += 0xE8;
        if (v15 == 0) goto L1F2134;
L1F1FA8:
        for (;;) {
            v52 = i32(v25 + 0x7C);
            break;
        }
L1F1FAC:
        v67 = v25 + 0xE8;
        if (v52 > 0) {
            if (v17 < 0 || f32(v17 * 0xE8 + self + 0x9C) < f32(v25 + 0x94)) v17 = v19;
            v77 = v18 * 0xE8;
            if (v18 >= 0) {
                v67 = v25 + 0xE8;
                if (!(f32(v25 + 0x90) < f32(v77 + self + 0x98))) goto L1F2008;
            }
            v18 = v19;
            v67 = v25 + 0xE8;
        }
L1F2008:
        v83 = v19 + 1;
        if (i32(v67 + 0x7C) > 0) {
            if (v17 < 0 || f32(v17 * 0xE8 + self + 0x9C) < f32(v67 + 0x94)) v17 = v83;
            v93 = v18 * 0xE8;
            if (v18 >= 0) {
                v98 = v25 + 0x1D0;
                if (!(f32(v67 + 0x90) < f32(v93 + self + 0x98))) goto L1F2068;
            }
            v18 = v83;
        }
        v98 = v25 + 0x1D0;
L1F2068:
        v100 = v19 + 2;
        if (i32(v98 + 0x7C) > 0) {
            if (v17 < 0 || f32(v17 * 0xE8 + self + 0x9C) < f32(v98 + 0x94)) v17 = v100;
            v110 = v18 * 0xE8;
            if (v18 >= 0) {
                v115 = v25 + 0x2B8;
                if (!(f32(v98 + 0x90) < f32(v110 + self + 0x98))) goto L1F20C8;
            }
            v18 = v100;
        }
        v115 = v25 + 0x2B8;
L1F20C8:
        v117 = v19 + 3;
        if (i32(v115 + 0x7C) > 0) {
            if (v17 < 0 || f32(v17 * 0xE8 + self + 0x9C) < f32(v115 + 0x94)) v17 = v117;
            if (v18 >= 0 && !(f32(v115 + 0x90) < f32(v18 * 0xE8 + self + 0x98))) {
                v19 += 4;
                goto L1F2128;
            }
            v18 = v117;
        }
        v19 += 4;
L1F2128:
        v15 = v19 < v20;
        v25 += 0x3A0;
        if (v15 != 0) goto L1F1FA8;
L1F2134:
        if (v18 >= 0 && v18 == v17) {
            v15 = -1;
            if (i32(v18 * 0xE8 + self + 0x10) != 0) {
                v140 = 0x3CFDA8;
                i32(frame.sp + 0x34) = v15;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v145 = i32(0x3CFDA8);
                for (;;) {
                    if (v145 == 0x16) {
                        v146 = v140;
                        break;
                    }
                    v148 = v140 + 0x50;
                    if (i32(v140 + 0x50) == 0x16) {
                        v146 = v148;
                        break;
                    }
                    v140 += 0xA0;
                    if (v140 >= 0x3D14C8) {
                        v146 = 0x3CFDA8;
                        call(f_00331DF0, 0x1F21CC, 0x403010 /* "get_award_type: type %d not found!" */, 0x16, 0x3D14C8);
                        break;
                    }
                    v145 = i32(v140);
                }
                call(f_003A7C70, 0x1F21DC, frame.sp, v146 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                i8(frame.sp + 0x19) = 0;
                i32(frame.sp + 0x34) = i32(v146 + 0x4C);
                i32(frame.sp + 0x38) = i32(v146);
                v172 = i32(frame.sp + 0x34);
                v15 = i32(v18 * 0xE8 + self + 0xC) * 0x84;
                v175 = v15 + b;
                if (v172 >= 0) {
                    v176 = i32(v175 + 0x78);
                    v177 = 0;
                    v178 = v176;
                    if (v176 > 0) {
                        v182 = v177 < 2;
                        if (v172 < i32(v175 + 0x34)) goto L1F226C;
                        v183 = v176;
                        v184 = v175 + 0x34;
                        ++v177;
                        for (;;) {
                            v184 += 0x3C;
                            if (v177 >= v183 || i32(frame.sp + 0x34) < i32(v184)) break;
                            ++v177;
                        }
                    }
                    v182 = v177 < 2;
L1F226C:
                    v15 = 2;
                    if (v182 != 0) {
                        if (v178 == v15) {
                            v176 = 1;
                            i32(v175 + 0x78) = 1;
                        }
                        v198 = v177 * 0x3C + v175;
                        call(f_003A5ECC, 0x1F22A8, v198 + 0x3C, v198, (v176 - v177) * 0x3C);
                        v206 = u64(frame.sp + 8);
                        v207 = u64(frame.sp + 0x10);
                        v208 = u64(frame.sp + 0x18);
                        u64(v198) = u64(frame.sp);
                        u64(v198 + 8) = v206;
                        u64(v198 + 0x10) = v207;
                        u64(v198 + 0x18) = v208;
                        v210 = u64(frame.sp + 0x28);
                        v211 = u64(frame.sp + 0x30);
                        v212 = i32(frame.sp + 0x38);
                        u64(v198 + 0x20) = u64(frame.sp + 0x20);
                        u64(v198 + 0x28) = v210;
                        u64(v198 + 0x30) = v211;
                        i32(v198 + 0x38) = v212;
                        v15 = i32(v175 + 0x78) + 1;
                        i32(v175 + 0x78) = v15;
                    }
                }
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001F1E08, 0)

static void decomp_001F2350(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v128;
    int32_t v129;
    int32_t v130;
    int32_t v134;
    int32_t v135;
    int32_t v136;
    int32_t v11;
    int32_t v16;
    int32_t v18;
    int32_t v19;
    Num r20;
    int32_t v21;
    int32_t v150;
    int32_t v23;
    int32_t v24;
    int32_t v28;
    uint64_t v158;
    uint64_t v159;
    uint64_t v160;
    uint64_t v162;
    Num r35;
    uint64_t v163;
    int32_t v37;
    int32_t v38;
    int32_t v164;
    Num r42;
    int32_t v46;
    Num r49;
    int32_t v51;
    int32_t v53;
    Num r56;
    int32_t v58;
    int32_t v61;
    Num r64;
    int32_t v66;
    int32_t v69;
    Num r72;
    int32_t v79;
    int32_t v85;
    int32_t v86;
    int32_t v87;
    int32_t v89;
    int32_t v91;
    int32_t v95;
    int32_t v99;
    int32_t v100;
    int32_t v105;
    int32_t v116;
    int32_t v121;
    int32_t v127;
    v11 = i32(self);
    if ((v11 & 0x100) == 0) {
        v16 = 0x8000217;
        if (v11 != 0x8000217) return ret(v16);
    }
    v18 = i32(self + 0x1228);
    v19 = -1;
    r20 = 0.0f;
    v21 = 0;
    if (v18 <= 0) {
        v16 = 0xE8;
    } else {
        v23 = self + 8;
        v24 = v18 & 3;
        if (v18 > 0) {
            if (v24 == 0) {
                v38 = i32(v23 + 0x7C);
                goto L1F248C;
            }
            if (v24 < 2) {
                v37 = i32(v23 + 0x7C);
                goto L1F2440;
            }
            v28 = i32(v23 + 0x7C);
            if (v24 >= 3) {
                if (v28 < 3) {
                    v23 += 0xE8;
                } else {
                    v19 = 0;
                    r20 = f32(v23 + 0x94) - f32(v23 + 0x90);
                    v23 += 0xE8;
                }
                ++v21;
                v28 = i32(v23 + 0x7C);
            }
            if (v28 < 3) {
                v23 += 0xE8;
            } else {
                r35 = f32(v23 + 0x94) - f32(v23 + 0x90);
                if (v19 >= 0 && !(r35 < r20)) {
                    v23 += 0xE8;
                } else {
                    r20 = r35;
                    v19 = v21;
                    v23 += 0xE8;
                }
            }
            ++v21;
        }
        v37 = i32(v23 + 0x7C);
L1F2440:
        if (v37 < 3) {
            ++v21;
        } else {
            r42 = f32(v23 + 0x94) - f32(v23 + 0x90);
            if (v19 >= 0 && !(r42 < r20)) {
                ++v21;
            } else {
                r20 = r42;
                v19 = v21;
                ++v21;
            }
        }
        v23 += 0xE8;
        if (v21 >= v18) goto L1F2584;
L1F2488:
        for (;;) {
            v38 = i32(v23 + 0x7C);
            break;
        }
L1F248C:
        v46 = v23 + 0xE8;
        if (v38 >= 3) {
            r49 = f32(v23 + 0x94) - f32(v23 + 0x90);
            if (v19 >= 0 && !(r49 < r20)) {
                v51 = i32(v46 + 0x7C);
                goto L1F24C8;
            }
            r20 = r49;
            v19 = v21;
            v46 = v23 + 0xE8;
        }
        v51 = i32(v46 + 0x7C);
L1F24C8:
        v53 = v21 + 1;
        if (v51 >= 3) {
            r56 = f32(v46 + 0x94) - f32(v46 + 0x90);
            if (v19 >= 0) {
                v58 = v23 + 0x1D0;
                if (!(r56 < r20)) goto L1F2500;
            }
            v19 = v53;
            r20 = r56;
        }
        v58 = v23 + 0x1D0;
L1F2500:
        v61 = v21 + 2;
        if (i32(v58 + 0x7C) >= 3) {
            r64 = f32(v58 + 0x94) - f32(v58 + 0x90);
            if (v19 >= 0) {
                v66 = v23 + 0x2B8;
                if (!(r64 < r20)) goto L1F253C;
            }
            v19 = v61;
            r20 = r64;
        }
        v66 = v23 + 0x2B8;
L1F253C:
        v69 = v21 + 3;
        if (i32(v66 + 0x7C) >= 3) {
            r72 = f32(v66 + 0x94) - f32(v66 + 0x90);
            if (v19 >= 0 && !(r72 < r20)) {
                v21 += 4;
                goto L1F2578;
            }
            v19 = v69;
            r20 = r72;
        }
        v21 += 4;
L1F2578:
        v23 += 0x3A0;
        if (v21 < v18) goto L1F2488;
L1F2584:
        v16 = 0xE8;
        if (v19 >= 0) {
            v79 = i32(v19 * v16 + self + 0x10);
            v16 = -1;
            if (v79 != 0) {
                i32(frame.sp + 0x34) = v16;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                if (!(r20 <= 0.5f)) {
                    if (!(r20 <= 1.5f)) {
                        v16 = 0xE8;
                        return ret(v16);
                    }
                    v85 = frame.sp;
                    v99 = 0x3CFDA8;
                    v87 = 0x21;
                    v100 = 0x3CFDA8;
                    for (;;) {
                        v91 = v100;
                        if (i32(v99) == v87) goto L1F260C;
                        v91 = v100 + 0x50;
                        if (i32(v99 + 0x50) == v87) goto L1F260C;
                        v99 += 0xA0;
                        v100 += 0xA0;
                        if (v99 >= 0x3D14C8) {
                            v95 = 0x21;
                            break;
                        }
                    }
                } else {
                    v85 = frame.sp;
                    v86 = 0x3CFDA8;
                    v87 = 0x20;
                    v89 = 0x3CFDA8;
                    for (;;) {
                        v91 = v89;
                        if (i32(v86) == v87) goto L1F260C;
                        v91 += 0x50;
                        if (i32(v86 + 0x50) == v87) goto L1F260C;
                        v86 += 0xA0;
                        v89 += 0xA0;
                        if (v86 >= 0x3D14C8) {
                            v95 = 0x20;
                            break;
                        }
                    }
                }
                v105 = 0x3CFDA8;
                call(f_00331DF0, 0x1F2684, 0x403010 /* "get_award_type: type %d not found!" */, v95, v87, 0x3D14C8);
                goto L1F2684;
L1F260C:
                v105 = v91;
L1F2684:
                call(f_003A7C70, 0x1F2694, v85, v105 + 8, 0x19);
                i8(v85 + 0x18) = 0;
                i8(v85 + 0x19) = 0;
                v116 = i32(v105);
                i32(v85 + 0x34) = i32(v105 + 0x4C);
                i32(v85 + 0x38) = v116;
                v121 = i32(frame.sp + 0x34);
                v16 = i32(v19 * 0xE8 + self + 0xC) * 0x84;
                v127 = v16 + b;
                if (v121 >= 0) {
                    v128 = i32(v127 + 0x78);
                    v129 = 0;
                    v130 = v128;
                    if (v128 > 0) {
                        v134 = v129 < 2;
                        if (v121 < i32(v127 + 0x34)) goto L1F2734;
                        v135 = v128;
                        v136 = v127 + 0x34;
                        ++v129;
                        for (;;) {
                            v136 += 0x3C;
                            if (v129 >= v135 || i32(frame.sp + 0x34) < i32(v136)) break;
                            ++v129;
                        }
                    }
                    v134 = v129 < 2;
L1F2734:
                    v16 = 2;
                    if (v134 != 0) {
                        if (v130 == v16) {
                            v128 = 1;
                            i32(v127 + 0x78) = 1;
                        }
                        v150 = v129 * 0x3C + v127;
                        call(f_003A5ECC, 0x1F2770, v150 + 0x3C, v150, (v128 - v129) * 0x3C);
                        v158 = u64(frame.sp + 8);
                        v159 = u64(frame.sp + 0x10);
                        v160 = u64(frame.sp + 0x18);
                        u64(v150) = u64(frame.sp);
                        u64(v150 + 8) = v158;
                        u64(v150 + 0x10) = v159;
                        u64(v150 + 0x18) = v160;
                        v162 = u64(frame.sp + 0x28);
                        v163 = u64(frame.sp + 0x30);
                        v164 = i32(frame.sp + 0x38);
                        u64(v150 + 0x20) = u64(frame.sp + 0x20);
                        u64(v150 + 0x28) = v162;
                        u64(v150 + 0x30) = v163;
                        i32(v150 + 0x38) = v164;
                        v16 = i32(v127 + 0x78) + 1;
                        i32(v127 + 0x78) = v16;
                    }
                }
            }
        }
    }
    return ret(v16);
}
DECOMP_PORT(001F2350, 0)

static void decomp_001F2818(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v138;
    int32_t v14;
    int32_t v17;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v24;
    int32_t v152;
    int32_t v26;
    int32_t v158;
    int32_t v159;
    int32_t v32;
    int32_t v160;
    int32_t v161;
    int32_t v165;
    int32_t v166;
    int32_t v167;
    int32_t v181;
    int32_t v54;
    uint64_t v189;
    int32_t v62;
    uint64_t v190;
    uint64_t v191;
    uint64_t v193;
    uint64_t v194;
    int32_t v195;
    int32_t v70;
    int32_t v82;
    Num r87;
    int32_t v92;
    int32_t v93;
    int32_t v94;
    int32_t v96;
    int32_t v98;
    int32_t v102;
    int32_t v106;
    int32_t v107;
    int32_t v114;
    int32_t v115;
    int32_t v120;
    v14 = i32(self);
    if (v14 != 0x100210F) {
        v17 = 0x210E;
        if (v14 != 0x210E) return ret(v17);
    }
    v19 = i32(self + 0x1228);
    v20 = -1;
    v21 = 0;
    if (v19 <= 0) {
        v17 = 0xE8;
    } else {
        v24 = v19 & 3;
        v26 = self + 0x54;
        if (v19 > 0) {
            if (v24 == 0) goto L1F2918;
            if (v24 >= 2) {
                if (v24 < 3) {
                    v32 = v20 * 0xE8;
                    if (v20 < 0) goto L1F28D0;
                } else {
                    v20 = 0;
                    v26 += 0xE8;
                    ++v21;
                    v32 = 0;
                }
                if (!(f32(v32 + self + 0x54) < f32(v26))) {
                    v26 += 0xE8;
                    goto L1F28D8;
                }
L1F28D0:
                v20 = v21;
                v26 += 0xE8;
L1F28D8:
                ++v21;
            }
        }
        if (v20 >= 0 && !(f32(v20 * 0xE8 + self + 0x54) < f32(v26))) {
            ++v21;
        } else {
            v20 = v21;
            ++v21;
        }
        v26 += 0xE8;
        if (v21 >= v19) goto L1F29D4;
L1F2918:
        for (;;) {
            if (v20 < 0) {
                v20 = v21;
            } else if (f32(v20 * 0xE8 + self + 0x54) < f32(v26)) v20 = v21;
            v54 = v21 + 1;
            if (v20 < 0 || f32(v20 * 0xE8 + self + 0x54) < f32(v26 + 0xE8)) v20 = v54;
            v62 = v21 + 2;
            if (v20 < 0 || f32(v20 * 0xE8 + self + 0x54) < f32(v26 + 0x1D0)) v20 = v62;
            v70 = v21 + 3;
            if (v20 >= 0 && !(f32(v20 * 0xE8 + self + 0x54) < f32(v26 + 0x2B8))) {
                v21 += 4;
            } else {
                v20 = v70;
                v21 += 4;
            }
            v26 += 0x3A0;
            if (v21 >= v19) break;
        }
L1F29D4:
        v17 = 0xE8;
        if (v20 >= 0) {
            v82 = self + v20 * v17;
            v17 = v82;
            if (i32(v82 + 0x10) != 0) {
                r87 = f32(v17 + 0x54);
                i32(frame.sp + 0x34) = -1;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                if (!(30.0f <= r87)) {
                    if (!(20.0f <= r87)) {
                        v92 = frame.sp;
                        if (!(10.0f <= r87)) return ret(v17);
                        v114 = 0x3CFDA8;
                        v94 = 0x43;
                        v115 = 0x3CFDA8;
                        for (;;) {
                            v98 = v115;
                            if (i32(v114) == v94) goto L1F2ACC;
                            v98 = v115 + 0x50;
                            if (i32(v114 + 0x50) == v94) goto L1F2ACC;
                            v114 += 0xA0;
                            v115 += 0xA0;
                            if (v114 >= 0x3D14C8) {
                                v102 = 0x43;
                                break;
                            }
                        }
                    } else {
                        v92 = frame.sp;
                        v106 = 0x3CFDA8;
                        v94 = 0x40;
                        v107 = 0x3CFDA8;
                        for (;;) {
                            v98 = v107;
                            if (i32(v106) == v94) goto L1F2ACC;
                            v98 = v107 + 0x50;
                            if (i32(v106 + 0x50) == v94) goto L1F2ACC;
                            v106 += 0xA0;
                            v107 += 0xA0;
                            if (v106 >= 0x3D14C8) {
                                v102 = 0x40;
                                break;
                            }
                        }
                    }
                } else {
                    v92 = frame.sp;
                    v93 = 0x3CFDA8;
                    v94 = 0x3B;
                    v96 = 0x3CFDA8;
                    for (;;) {
                        v98 = v96;
                        if (i32(v93) == v94) goto L1F2ACC;
                        v98 += 0x50;
                        if (i32(v93 + 0x50) == v94) goto L1F2ACC;
                        v93 += 0xA0;
                        v96 += 0xA0;
                        if (v93 >= 0x3D14C8) {
                            v102 = 0x3B;
                            break;
                        }
                    }
                }
                v120 = 0x3CFDA8;
                call(f_00331DF0, 0x1F2B3C, 0x403010 /* "get_award_type: type %d not found!" */, v102, v94, 0x3D14C8);
                goto L1F2B3C;
L1F2ACC:
                v120 = v98;
L1F2B3C:
                call(f_003A7C70, 0x1F2B4C, v92, v120 + 8, 0x19);
                i8(v92 + 0x18) = 0;
                i8(v92 + 0x19) = 0;
                v17 = i32(v120);
                i32(v92 + 0x34) = i32(v120 + 0x4C);
                i32(v92 + 0x38) = v17;
                v138 = call_wide(f_003A3CC8, 0x1F2B90, Num(r87 * 3.2786884f));
                call(f_003A7068, 0x1F2BA0, frame.sp + 0x19, 0x403520 /* "%.3f feet" */, v138);
                v152 = i32(frame.sp + 0x34);
                v17 = i32(v20 * 0xE8 + self + 0xC) * 0x84;
                v158 = v17 + b;
                if (v152 >= 0) {
                    v159 = i32(v158 + 0x78);
                    v160 = 0;
                    v161 = v159;
                    if (v159 > 0) {
                        v165 = v160 < 2;
                        if (v152 < i32(v158 + 0x34)) goto L1F2C1C;
                        v166 = v159;
                        v167 = v158 + 0x34;
                        ++v160;
                        for (;;) {
                            v167 += 0x3C;
                            if (v160 >= v166 || i32(frame.sp + 0x34) < i32(v167)) break;
                            ++v160;
                        }
                    }
                    v165 = v160 < 2;
L1F2C1C:
                    v17 = 2;
                    if (v165 != 0) {
                        if (v161 == v17) {
                            v159 = 1;
                            i32(v158 + 0x78) = 1;
                        }
                        v181 = v160 * 0x3C + v158;
                        call(f_003A5ECC, 0x1F2C58, v181 + 0x3C, v181, (v159 - v160) * 0x3C);
                        v189 = u64(frame.sp + 8);
                        v190 = u64(frame.sp + 0x10);
                        v191 = u64(frame.sp + 0x18);
                        u64(v181) = u64(frame.sp);
                        u64(v181 + 8) = v189;
                        u64(v181 + 0x10) = v190;
                        u64(v181 + 0x18) = v191;
                        v193 = u64(frame.sp + 0x28);
                        v194 = u64(frame.sp + 0x30);
                        v195 = i32(frame.sp + 0x38);
                        u64(v181 + 0x20) = u64(frame.sp + 0x20);
                        u64(v181 + 0x28) = v193;
                        u64(v181 + 0x30) = v194;
                        i32(v181 + 0x38) = v195;
                        v17 = i32(v158 + 0x78) + 1;
                        i32(v158 + 0x78) = v17;
                    }
                }
            }
        }
    }
    return ret(v17);
}
DECOMP_PORT(001F2818, 0)

static void decomp_001F2D08(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v138;
    int32_t v14;
    int32_t v17;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v24;
    int32_t v152;
    int32_t v26;
    int32_t v158;
    int32_t v159;
    int32_t v32;
    int32_t v160;
    int32_t v161;
    int32_t v165;
    int32_t v166;
    int32_t v167;
    int32_t v181;
    int32_t v54;
    uint64_t v189;
    int32_t v62;
    uint64_t v190;
    uint64_t v191;
    uint64_t v193;
    uint64_t v194;
    int32_t v195;
    int32_t v70;
    int32_t v82;
    Num r87;
    int32_t v92;
    int32_t v93;
    int32_t v94;
    int32_t v96;
    int32_t v98;
    int32_t v102;
    int32_t v106;
    int32_t v107;
    int32_t v114;
    int32_t v115;
    int32_t v120;
    v14 = i32(self);
    if (v14 != 0x100210F) {
        v17 = 0x210E;
        if (v14 != 0x210E) return ret(v17);
    }
    v19 = i32(self + 0x1228);
    v20 = -1;
    v21 = 0;
    if (v19 <= 0) {
        v17 = 0xE8;
    } else {
        v24 = v19 & 3;
        v26 = self + 0x58;
        if (v19 > 0) {
            if (v24 == 0) goto L1F2E08;
            if (v24 >= 2) {
                if (v24 < 3) {
                    v32 = v20 * 0xE8;
                    if (v20 < 0) goto L1F2DC0;
                } else {
                    v20 = 0;
                    v26 += 0xE8;
                    ++v21;
                    v32 = 0;
                }
                if (!(f32(v32 + self + 0x58) < f32(v26))) {
                    v26 += 0xE8;
                    goto L1F2DC8;
                }
L1F2DC0:
                v20 = v21;
                v26 += 0xE8;
L1F2DC8:
                ++v21;
            }
        }
        if (v20 >= 0 && !(f32(v20 * 0xE8 + self + 0x58) < f32(v26))) {
            ++v21;
        } else {
            v20 = v21;
            ++v21;
        }
        v26 += 0xE8;
        if (v21 >= v19) goto L1F2EC4;
L1F2E08:
        for (;;) {
            if (v20 < 0) {
                v20 = v21;
            } else if (f32(v20 * 0xE8 + self + 0x58) < f32(v26)) v20 = v21;
            v54 = v21 + 1;
            if (v20 < 0 || f32(v20 * 0xE8 + self + 0x58) < f32(v26 + 0xE8)) v20 = v54;
            v62 = v21 + 2;
            if (v20 < 0 || f32(v20 * 0xE8 + self + 0x58) < f32(v26 + 0x1D0)) v20 = v62;
            v70 = v21 + 3;
            if (v20 >= 0 && !(f32(v20 * 0xE8 + self + 0x58) < f32(v26 + 0x2B8))) {
                v21 += 4;
            } else {
                v20 = v70;
                v21 += 4;
            }
            v26 += 0x3A0;
            if (v21 >= v19) break;
        }
L1F2EC4:
        v17 = 0xE8;
        if (v20 >= 0) {
            v82 = self + v20 * v17;
            v17 = v82;
            if (i32(v82 + 0x10) != 0) {
                r87 = f32(v17 + 0x58);
                i32(frame.sp + 0x34) = -1;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                if (!(300.0f <= r87)) {
                    if (!(200.0f <= r87)) {
                        v92 = frame.sp;
                        if (!(100.0f <= r87)) return ret(v17);
                        v114 = 0x3CFDA8;
                        v94 = 0x48;
                        v115 = 0x3CFDA8;
                        for (;;) {
                            v98 = v115;
                            if (i32(v114) == v94) goto L1F2FBC;
                            v98 = v115 + 0x50;
                            if (i32(v114 + 0x50) == v94) goto L1F2FBC;
                            v114 += 0xA0;
                            v115 += 0xA0;
                            if (v114 >= 0x3D14C8) {
                                v102 = 0x48;
                                break;
                            }
                        }
                    } else {
                        v92 = frame.sp;
                        v106 = 0x3CFDA8;
                        v94 = 0x47;
                        v107 = 0x3CFDA8;
                        for (;;) {
                            v98 = v107;
                            if (i32(v106) == v94) goto L1F2FBC;
                            v98 = v107 + 0x50;
                            if (i32(v106 + 0x50) == v94) goto L1F2FBC;
                            v106 += 0xA0;
                            v107 += 0xA0;
                            if (v106 >= 0x3D14C8) {
                                v102 = 0x47;
                                break;
                            }
                        }
                    }
                } else {
                    v92 = frame.sp;
                    v93 = 0x3CFDA8;
                    v94 = 0x46;
                    v96 = 0x3CFDA8;
                    for (;;) {
                        v98 = v96;
                        if (i32(v93) == v94) goto L1F2FBC;
                        v98 += 0x50;
                        if (i32(v93 + 0x50) == v94) goto L1F2FBC;
                        v93 += 0xA0;
                        v96 += 0xA0;
                        if (v93 >= 0x3D14C8) {
                            v102 = 0x46;
                            break;
                        }
                    }
                }
                v120 = 0x3CFDA8;
                call(f_00331DF0, 0x1F302C, 0x403010 /* "get_award_type: type %d not found!" */, v102, v94, 0x3D14C8);
                goto L1F302C;
L1F2FBC:
                v120 = v98;
L1F302C:
                call(f_003A7C70, 0x1F303C, v92, v120 + 8, 0x19);
                i8(v92 + 0x18) = 0;
                i8(v92 + 0x19) = 0;
                v17 = i32(v120);
                i32(v92 + 0x34) = i32(v120 + 0x4C);
                i32(v92 + 0x38) = v17;
                v138 = call_wide(f_003A3CC8, 0x1F3080, Num(r87 * 3.2786884f));
                call(f_003A7068, 0x1F3090, frame.sp + 0x19, 0x403520 /* "%.3f feet" */, v138);
                v152 = i32(frame.sp + 0x34);
                v17 = i32(v20 * 0xE8 + self + 0xC) * 0x84;
                v158 = v17 + b;
                if (v152 >= 0) {
                    v159 = i32(v158 + 0x78);
                    v160 = 0;
                    v161 = v159;
                    if (v159 > 0) {
                        v165 = v160 < 2;
                        if (v152 < i32(v158 + 0x34)) goto L1F310C;
                        v166 = v159;
                        v167 = v158 + 0x34;
                        ++v160;
                        for (;;) {
                            v167 += 0x3C;
                            if (v160 >= v166 || i32(frame.sp + 0x34) < i32(v167)) break;
                            ++v160;
                        }
                    }
                    v165 = v160 < 2;
L1F310C:
                    v17 = 2;
                    if (v165 != 0) {
                        if (v161 == v17) {
                            v159 = 1;
                            i32(v158 + 0x78) = 1;
                        }
                        v181 = v160 * 0x3C + v158;
                        call(f_003A5ECC, 0x1F3148, v181 + 0x3C, v181, (v159 - v160) * 0x3C);
                        v189 = u64(frame.sp + 8);
                        v190 = u64(frame.sp + 0x10);
                        v191 = u64(frame.sp + 0x18);
                        u64(v181) = u64(frame.sp);
                        u64(v181 + 8) = v189;
                        u64(v181 + 0x10) = v190;
                        u64(v181 + 0x18) = v191;
                        v193 = u64(frame.sp + 0x28);
                        v194 = u64(frame.sp + 0x30);
                        v195 = i32(frame.sp + 0x38);
                        u64(v181 + 0x20) = u64(frame.sp + 0x20);
                        u64(v181 + 0x28) = v193;
                        u64(v181 + 0x30) = v194;
                        i32(v181 + 0x38) = v195;
                        v17 = i32(v158 + 0x78) + 1;
                        i32(v158 + 0x78) = v17;
                    }
                }
            }
        }
    }
    return ret(v17);
}
DECOMP_PORT(001F2D08, 0)

static void decomp_001F31F8(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v257;
    uint64_t v258;
    uint64_t v259;
    Num r132;
    uint64_t v261;
    uint64_t v262;
    int32_t v263;
    int32_t v14;
    int32_t v17;
    int32_t v145;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    Num r148;
    Num r158;
    Num r38;
    int32_t v169;
    int32_t v170;
    int32_t v171;
    int32_t v173;
    int32_t v174;
    int32_t v176;
    int32_t v178;
    int32_t v182;
    int32_t v183;
    int32_t v184;
    Num r57;
    int32_t v189;
    int32_t v200;
    Num r75;
    uint64_t v206;
    int32_t v83;
    int32_t v220;
    Num r94;
    int32_t v226;
    int32_t v227;
    int32_t v228;
    int32_t v229;
    int32_t v102;
    int32_t v249;
    int32_t v233;
    int32_t v234;
    int32_t v235;
    Num r113;
    int32_t v121;
    v14 = i32(self);
    if (v14 != 0x100210F) {
        v17 = 0x210E;
        if (v14 != 0x210E) return ret(v17);
    }
    v17 = i32(self + 0x1228);
    v19 = -1;
    v20 = -1;
    v21 = 0;
    if (v17 > 0) {
        v22 = v17;
        v23 = v22 & 3;
        if (v22 > 0) {
            if (v23 == 0) goto L1F3360;
            if (v23 >= 2) {
                if (v23 < 3) {
                    if (v19 < 0) goto L1F32B4;
                } else {
                    v19 = 0;
                    ++v21;
                }
                r38 = f32(self + v21 * 0xE8 + 0x54);
                if (!(r38 < f32(v19 * 0xE8 + self + 0x54))) {
                    if (v20 >= 0 && !(r38 < f32(v20 * 0xE8 + self + 0x54))) {
                        ++v21;
                        goto L1F32E8;
                    }
                    v20 = v21;
                    goto L1F32E4;
                }
L1F32B4:
                v20 = v19;
                v19 = v21;
L1F32E4:
                ++v21;
            }
        }
L1F32E8:
        if (v19 >= 0) {
            r57 = f32(self + v21 * 0xE8 + 0x54);
            if (!(r57 < f32(v19 * 0xE8 + self + 0x54))) {
                if (v20 >= 0 && !(r57 < f32(v20 * 0xE8 + self + 0x54))) {
                    ++v21;
                    goto L1F3350;
                }
                v20 = v21;
                goto L1F334C;
            }
        }
        v20 = v19;
        v19 = v21;
L1F334C:
        ++v21;
L1F3350:
        v17 = v21 < v22;
        if (v17 == 0) goto L1F350C;
L1F3360:
        for (;;) {
            if (v19 >= 0) {
                r75 = f32(self + v21 * 0xE8 + 0x54);
                if (!(r75 < f32(v19 * 0xE8 + self + 0x54))) {
                    if (v20 >= 0 && !(r75 < f32(v20 * 0xE8 + self + 0x54))) goto L1F33C4;
                    v20 = v21;
                    goto L1F33C4;
                }
            }
            v20 = v19;
            v19 = v21;
L1F33C4:
            v83 = v21 + 1;
            if (v19 >= 0) {
                r94 = f32(self + v83 * 0xE8 + 0x54);
                if (!(r94 < f32(v19 * 0xE8 + self + 0x54))) {
                    if (v20 >= 0 && !(r94 < f32(v20 * 0xE8 + self + 0x54))) goto L1F342C;
                    v20 = v83;
                    goto L1F342C;
                }
            }
            v20 = v19;
            v19 = v83;
L1F342C:
            v102 = v21 + 2;
            if (v19 >= 0) {
                r113 = f32(self + v102 * 0xE8 + 0x54);
                if (!(r113 < f32(v19 * 0xE8 + self + 0x54))) {
                    if (v20 >= 0 && !(r113 < f32(v20 * 0xE8 + self + 0x54))) goto L1F3494;
                    v20 = v102;
                    goto L1F3494;
                }
            }
            v20 = v19;
            v19 = v102;
L1F3494:
            v121 = v21 + 3;
            if (v19 >= 0) {
                r132 = f32(self + v121 * 0xE8 + 0x54);
                if (!(r132 < f32(v19 * 0xE8 + self + 0x54))) {
                    if (v20 >= 0 && !(r132 < f32(v20 * 0xE8 + self + 0x54))) {
                        v21 += 4;
                        goto L1F3500;
                    }
                    v20 = v121;
                    goto L1F34FC;
                }
            }
            v20 = v19;
            v19 = v121;
L1F34FC:
            v21 += 4;
L1F3500:
            v17 = v21 < v22;
            if (v17 == 0) break;
        }
L1F350C:
        if (v19 >= 0 && v20 >= 0) {
            v145 = v19 * 0xE8;
            v17 = self + v145 + 0x54;
            r148 = f32(v17);
            if (!(5.0f <= r148)) {
                v17 = v20 * 0xE8;
                if (i32(self + v145 + 0x10) != 0) {
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    i32(frame.sp + 0x34) = -1;
                    r158 = f32(v17 + self + 0x54);
                    if (!(abs(r158) <= 1.1920929e-07f)) {
                        v169 = self + 0xC;
                        if (!(0.6f < r148 / r158)) {
                            v183 = 0x3CFDA8;
                            v171 = frame.sp;
                            v173 = 0x41;
                            v174 = frame.sp + 0x19;
                            v184 = 0x3CFDA8;
                            for (;;) {
                                v178 = v184;
                                if (i32(v183) == v173) goto L1F360C;
                                v178 = v184 + 0x50;
                                if (i32(v183 + 0x50) == v173) goto L1F360C;
                                v183 += 0xA0;
                                v184 += 0xA0;
                                if (v183 >= 0x3D14C8) {
                                    v182 = 0x41;
                                    goto L1F3660;
                                }
                            }
                        }
                    }
                    v169 = self + 0xC;
                    v170 = 0x3CFDA8;
                    v171 = frame.sp;
                    v173 = 0x42;
                    v174 = frame.sp + 0x19;
                    v176 = 0x3CFDA8;
                    for (;;) {
                        v178 = v176;
                        if (i32(v170) == v173) goto L1F360C;
                        v178 += 0x50;
                        if (i32(v170 + 0x50) == v173) goto L1F360C;
                        v170 += 0xA0;
                        v176 += 0xA0;
                        if (v170 >= 0x3D14C8) {
                            v182 = 0x42;
                            break;
                        }
                    }
L1F3660:
                    v189 = 0x3CFDA8;
                    call(f_00331DF0, 0x1F366C, 0x403010 /* "get_award_type: type %d not found!" */, v182, v173, 0x3D14C8, v20, v22, 0xE8);
                    goto L1F366C;
L1F360C:
                    v189 = v178;
L1F366C:
                    call(f_003A7C70, 0x1F367C, v171, v189 + 8, 0x19);
                    i8(v171 + 0x18) = 0;
                    i8(v171 + 0x19) = 0;
                    v200 = i32(v189);
                    i32(v171 + 0x34) = i32(v189 + 0x4C);
                    i32(v171 + 0x38) = v200;
                    v206 = call_wide(f_003A3CC8, 0x1F36AC, Num(r148 * 3.2786884f));
                    call(f_003A7068, 0x1F36BC, v174, 0x403520 /* "%.3f feet" */, v206);
                    v220 = i32(frame.sp + 0x34);
                    v17 = i32(v19 * 0xE8 + v169) * 0x84;
                    v226 = v17 + b;
                    if (v220 >= 0) {
                        v227 = i32(v226 + 0x78);
                        v228 = 0;
                        v229 = v227;
                        if (v227 > 0) {
                            v233 = v228 < 2;
                            if (v220 < i32(v226 + 0x34)) goto L1F3734;
                            v234 = v227;
                            v235 = v226 + 0x34;
                            ++v228;
                            for (;;) {
                                v235 += 0x3C;
                                if (v228 >= v234 || i32(frame.sp + 0x34) < i32(v235)) break;
                                ++v228;
                            }
                        }
                        v233 = v228 < 2;
L1F3734:
                        v17 = 2;
                        if (v233 != 0) {
                            if (v229 == v17) {
                                v227 = 1;
                                i32(v226 + 0x78) = 1;
                            }
                            v249 = v228 * 0x3C + v226;
                            call(f_003A5ECC, 0x1F3770, v249 + 0x3C, v249, (v227 - v228) * 0x3C);
                            v257 = u64(frame.sp + 8);
                            v258 = u64(frame.sp + 0x10);
                            v259 = u64(frame.sp + 0x18);
                            u64(v249) = u64(frame.sp);
                            u64(v249 + 8) = v257;
                            u64(v249 + 0x10) = v258;
                            u64(v249 + 0x18) = v259;
                            v261 = u64(frame.sp + 0x28);
                            v262 = u64(frame.sp + 0x30);
                            v263 = i32(frame.sp + 0x38);
                            u64(v249 + 0x20) = u64(frame.sp + 0x20);
                            u64(v249 + 0x28) = v261;
                            u64(v249 + 0x30) = v262;
                            i32(v249 + 0x38) = v263;
                            v17 = i32(v226 + 0x78) + 1;
                            i32(v226 + 0x78) = v17;
                        }
                    }
                }
            }
        }
    }
    return ret(v17);
}
DECOMP_PORT(001F31F8, 0)

static void decomp_001F3820(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r130;
    int32_t v12;
    int32_t v15;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v145;
    Num r148;
    Num r36;
    int32_t v164;
    int32_t v169;
    int32_t v170;
    int32_t v172;
    Num r55;
    int32_t v196;
    int32_t v199;
    int32_t v200;
    Num r73;
    int32_t v201;
    int32_t v202;
    int32_t v206;
    int32_t v207;
    int32_t v208;
    int32_t v81;
    Num r92;
    int32_t v222;
    int32_t v100;
    uint64_t v230;
    uint64_t v231;
    uint64_t v232;
    uint64_t v234;
    uint64_t v235;
    int32_t v236;
    Num r111;
    int32_t v119;
    v12 = i32(self);
    if (v12 != 0x100210F) {
        v15 = 0x210E;
        if (v12 != 0x210E) return ret(v15);
    }
    v15 = i32(self + 0x1228);
    v17 = -1;
    v18 = -1;
    v19 = 0;
    if (v15 > 0) {
        v20 = v15;
        v21 = v20 & 3;
        if (v20 > 0) {
            if (v21 == 0) goto L1F3980;
            if (v21 >= 2) {
                if (v21 < 3) {
                    if (v17 < 0) goto L1F38D4;
                } else {
                    v17 = 0;
                    ++v19;
                }
                r36 = f32(self + v19 * 0xE8 + 0x58);
                if (!(r36 < f32(v17 * 0xE8 + self + 0x58))) {
                    if (v18 >= 0 && !(r36 < f32(v18 * 0xE8 + self + 0x58))) {
                        ++v19;
                        goto L1F3908;
                    }
                    v18 = v19;
                    goto L1F3904;
                }
L1F38D4:
                v18 = v17;
                v17 = v19;
L1F3904:
                ++v19;
            }
        }
L1F3908:
        if (v17 >= 0) {
            r55 = f32(self + v19 * 0xE8 + 0x58);
            if (!(r55 < f32(v17 * 0xE8 + self + 0x58))) {
                if (v18 >= 0 && !(r55 < f32(v18 * 0xE8 + self + 0x58))) {
                    ++v19;
                    goto L1F3970;
                }
                v18 = v19;
                goto L1F396C;
            }
        }
        v18 = v17;
        v17 = v19;
L1F396C:
        ++v19;
L1F3970:
        v15 = v19 < v20;
        if (v15 == 0) goto L1F3B2C;
L1F3980:
        for (;;) {
            if (v17 >= 0) {
                r73 = f32(self + v19 * 0xE8 + 0x58);
                if (!(r73 < f32(v17 * 0xE8 + self + 0x58))) {
                    if (v18 >= 0 && !(r73 < f32(v18 * 0xE8 + self + 0x58))) goto L1F39E4;
                    v18 = v19;
                    goto L1F39E4;
                }
            }
            v18 = v17;
            v17 = v19;
L1F39E4:
            v81 = v19 + 1;
            if (v17 >= 0) {
                r92 = f32(self + v81 * 0xE8 + 0x58);
                if (!(r92 < f32(v17 * 0xE8 + self + 0x58))) {
                    if (v18 >= 0 && !(r92 < f32(v18 * 0xE8 + self + 0x58))) goto L1F3A4C;
                    v18 = v81;
                    goto L1F3A4C;
                }
            }
            v18 = v17;
            v17 = v81;
L1F3A4C:
            v100 = v19 + 2;
            if (v17 >= 0) {
                r111 = f32(self + v100 * 0xE8 + 0x58);
                if (!(r111 < f32(v17 * 0xE8 + self + 0x58))) {
                    if (v18 >= 0 && !(r111 < f32(v18 * 0xE8 + self + 0x58))) goto L1F3AB4;
                    v18 = v100;
                    goto L1F3AB4;
                }
            }
            v18 = v17;
            v17 = v100;
L1F3AB4:
            v119 = v19 + 3;
            if (v17 >= 0) {
                r130 = f32(self + v119 * 0xE8 + 0x58);
                if (!(r130 < f32(v17 * 0xE8 + self + 0x58))) {
                    if (v18 >= 0 && !(r130 < f32(v18 * 0xE8 + self + 0x58))) {
                        v19 += 4;
                        goto L1F3B20;
                    }
                    v18 = v119;
                    goto L1F3B1C;
                }
            }
            v18 = v17;
            v17 = v119;
L1F3B1C:
            v19 += 4;
L1F3B20:
            v15 = v19 < v20;
            if (v15 == 0) break;
        }
L1F3B2C:
        if (v17 >= 0) {
            v15 = 0xE8;
            if (v18 >= 0) {
                v145 = v17 * v15;
                v15 = v18 * v15 + self + 0x58;
                r148 = f32(v15);
                if (!(abs(r148) <= 1.1920929e-07f) && !(0.5f < f32(self + v145 + 0x58) / r148)) {
                    v15 = -1;
                    if (i32(self + v145 + 0x10) != 0) {
                        v164 = 0x3CFDA8;
                        i32(frame.sp + 0x34) = v15;
                        i8(frame.sp + 0x19) = 0;
                        i8(frame.sp) = 0;
                        v169 = i32(0x3CFDA8);
                        for (;;) {
                            if (v169 == 0x49) {
                                v170 = v164;
                                break;
                            }
                            v172 = v164 + 0x50;
                            if (i32(v164 + 0x50) == 0x49) {
                                v170 = v172;
                                break;
                            }
                            v164 += 0xA0;
                            if (v164 >= 0x3D14C8) {
                                v170 = 0x3CFDA8;
                                call(f_00331DF0, 0x1F3C1C, 0x403010 /* "get_award_type: type %d not found!" */, 0x49, 0x3D14C8, v19, v18, v20, 0xE8);
                                break;
                            }
                            v169 = i32(v164);
                        }
                        call(f_003A7C70, 0x1F3C2C, frame.sp, v170 + 8, 0x19);
                        i8(frame.sp + 0x18) = 0;
                        i8(frame.sp + 0x19) = 0;
                        i32(frame.sp + 0x34) = i32(v170 + 0x4C);
                        i32(frame.sp + 0x38) = i32(v170);
                        v196 = i32(frame.sp + 0x34);
                        v15 = i32(v17 * 0xE8 + self + 0xC) * 0x84;
                        v199 = v15 + b;
                        if (v196 >= 0) {
                            v200 = i32(v199 + 0x78);
                            v201 = 0;
                            v202 = v200;
                            if (v200 > 0) {
                                v206 = v201 < 2;
                                if (v196 < i32(v199 + 0x34)) goto L1F3CBC;
                                v207 = v200;
                                v208 = v199 + 0x34;
                                ++v201;
                                for (;;) {
                                    v208 += 0x3C;
                                    if (v201 >= v207 || i32(frame.sp + 0x34) < i32(v208)) break;
                                    ++v201;
                                }
                            }
                            v206 = v201 < 2;
L1F3CBC:
                            v15 = 2;
                            if (v206 != 0) {
                                if (v202 == v15) {
                                    v200 = 1;
                                    i32(v199 + 0x78) = 1;
                                }
                                v222 = v201 * 0x3C + v199;
                                call(f_003A5ECC, 0x1F3CF8, v222 + 0x3C, v222, (v200 - v201) * 0x3C);
                                v230 = u64(frame.sp + 8);
                                v231 = u64(frame.sp + 0x10);
                                v232 = u64(frame.sp + 0x18);
                                u64(v222) = u64(frame.sp);
                                u64(v222 + 8) = v230;
                                u64(v222 + 0x10) = v231;
                                u64(v222 + 0x18) = v232;
                                v234 = u64(frame.sp + 0x28);
                                v235 = u64(frame.sp + 0x30);
                                v236 = i32(frame.sp + 0x38);
                                u64(v222 + 0x20) = u64(frame.sp + 0x20);
                                u64(v222 + 0x28) = v234;
                                u64(v222 + 0x30) = v235;
                                i32(v222 + 0x38) = v236;
                                v15 = i32(v199 + 0x78) + 1;
                                i32(v199 + 0x78) = v15;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001F3820, 0)

static void decomp_001F3DA0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v128;
    int32_t v10;
    int32_t v139;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v144;
    int32_t v18;
    int32_t v20;
    int32_t v150;
    int32_t v151;
    int32_t v152;
    int32_t v153;
    int32_t v26;
    int32_t v157;
    int32_t v158;
    int32_t v159;
    int32_t v173;
    int32_t v47;
    uint64_t v181;
    uint64_t v182;
    int32_t v55;
    uint64_t v183;
    uint64_t v185;
    uint64_t v186;
    int32_t v187;
    int32_t v63;
    int32_t v79;
    int32_t v83;
    int32_t v85;
    int32_t v90;
    int32_t v91;
    int32_t v92;
    int32_t v94;
    int32_t v96;
    int32_t v100;
    int32_t v103;
    int32_t v104;
    int32_t v108;
    int32_t v109;
    int32_t v117;
    int32_t v118;
    int32_t v122;
    int32_t v123;
    v10 = -1;
    v14 = i32(self + 0x1228);
    v15 = 0;
    if (v14 > 0) {
        v16 = v14;
        v18 = v16 & 3;
        v20 = self + 0xB8;
        if (v16 > 0) {
            if (v18 == 0) goto L1F3E78;
            if (v18 >= 2) {
                if (v18 < 3) {
                    v26 = v10 * 0xE8;
                    if (v10 < 0) goto L1F3E34;
                } else {
                    v10 = 0;
                    v20 += 0xE8;
                    ++v15;
                    v26 = 0;
                }
                if (i32(v26 + self + 0xB8) >= i32(v20)) {
                    v20 += 0xE8;
                    goto L1F3E3C;
                }
L1F3E34:
                v10 = v15;
                v20 += 0xE8;
L1F3E3C:
                ++v15;
            }
        }
        if (v10 >= 0 && i32(v10 * 0xE8 + self + 0xB8) >= i32(v20)) {
            ++v15;
        } else {
            v10 = v15;
            ++v15;
        }
        v14 = v15 < v16;
        v20 += 0xE8;
        if (v14 == 0) goto L1F3F24;
L1F3E78:
        for (;;) {
            if (v10 < 0 || i32(v10 * 0xE8 + self + 0xB8) < i32(v20)) v10 = v15;
            v47 = v15 + 1;
            if (v10 < 0 || i32(v10 * 0xE8 + self + 0xB8) < i32(v20 + 0xE8)) v10 = v47;
            v55 = v15 + 2;
            if (v10 < 0 || i32(v10 * 0xE8 + self + 0xB8) < i32(v20 + 0x1D0)) v10 = v55;
            v63 = v15 + 3;
            if (v10 >= 0 && i32(v10 * 0xE8 + self + 0xB8) >= i32(v20 + 0x2B8)) {
                v15 += 4;
            } else {
                v10 = v63;
                v15 += 4;
            }
            v14 = v15 < v16;
            v20 += 0x3A0;
            if (v14 == 0) break;
        }
L1F3F24:
        if (v10 >= 0) {
            v14 = v10 * 0xE8 + self;
            v79 = v15 * 0xE8;
            if (i32(v14 + 0x10) != 0) {
                v83 = i32(self);
                i8(frame.sp) = 0;
                i8(frame.sp + 0x19) = 0;
                i32(frame.sp + 0x34) = -1;
                v85 = i32(v79 + self + 0xB8);
                if ((v83 & 0x100) == 0) {
                    if (v85 < 0x3C) {
                        if (v85 < 0x28) {
                            v14 = 0xE8;
                            return ret(v14);
                        }
                        v90 = frame.sp;
                        v122 = 0x3CFDA8;
                        v92 = 0x31;
                        v123 = 0x3CFDA8;
                        for (;;) {
                            v96 = v123;
                            if (i32(v122) == v92) goto L1F40CC;
                            v96 = v123 + 0x50;
                            if (i32(v122 + 0x50) == v92) goto L1F40CC;
                            v122 += 0xA0;
                            v123 += 0xA0;
                            if (v122 >= 0x3D14C8) {
                                v100 = 0x31;
                                break;
                            }
                        }
                    } else {
                        v90 = frame.sp;
                        v117 = 0x3CFDA8;
                        v92 = 0x30;
                        v118 = 0x3CFDA8;
                        for (;;) {
                            v96 = v118;
                            if (i32(v117) == v92) goto L1F40CC;
                            v96 = v118 + 0x50;
                            if (i32(v117 + 0x50) == v92) goto L1F40CC;
                            v117 += 0xA0;
                            v118 += 0xA0;
                            if (v117 >= 0x3D14C8) {
                                v100 = 0x30;
                                break;
                            }
                        }
                    }
                } else {
                    if (v85 < 0xF) {
                        if (v85 < 0xA) {
                            if (v85 < 5) {
                                v14 = 0xE8;
                                return ret(v14);
                            }
                            v90 = frame.sp;
                            v108 = 0x3CFDA8;
                            v92 = 0x22;
                            v109 = 0x3CFDA8;
                            for (;;) {
                                v96 = v109;
                                if (i32(v108) == v92) goto L1F40CC;
                                v96 = v109 + 0x50;
                                if (i32(v108 + 0x50) == v92) goto L1F40CC;
                                v108 += 0xA0;
                                v109 += 0xA0;
                                if (v108 >= 0x3D14C8) {
                                    v100 = 0x22;
                                    break;
                                }
                            }
                        } else {
                            v90 = frame.sp;
                            v103 = 0x3CFDA8;
                            v92 = 0x18;
                            v104 = 0x3CFDA8;
                            for (;;) {
                                v96 = v104;
                                if (i32(v103) == v92) goto L1F40CC;
                                v96 = v104 + 0x50;
                                if (i32(v103 + 0x50) == v92) goto L1F40CC;
                                v103 += 0xA0;
                                v104 += 0xA0;
                                if (v103 >= 0x3D14C8) {
                                    v100 = 0x18;
                                    break;
                                }
                            }
                        }
                    } else {
                        v90 = frame.sp;
                        v91 = 0x3CFDA8;
                        v92 = 0x12;
                        v94 = 0x3CFDA8;
                        for (;;) {
                            v96 = v94;
                            if (i32(v91) == v92) goto L1F40CC;
                            v96 += 0x50;
                            if (i32(v91 + 0x50) == v92) goto L1F40CC;
                            v91 += 0xA0;
                            v94 += 0xA0;
                            if (v91 >= 0x3D14C8) {
                                v100 = 0x12;
                                break;
                            }
                        }
                    }
                }
                v128 = 0x3CFDA8;
                call(f_00331DF0, 0x1F4134, 0x403010 /* "get_award_type: type %d not found!" */, v100, v92, 0x3D14C8, 0xE8, v16, self + 0xB8);
                goto L1F4134;
L1F40CC:
                v128 = v96;
L1F4134:
                call(f_003A7C70, 0x1F4144, v90, v128 + 8, 0x19);
                i8(v90 + 0x18) = 0;
                i8(v90 + 0x19) = 0;
                v139 = i32(v128);
                i32(v90 + 0x34) = i32(v128 + 0x4C);
                i32(v90 + 0x38) = v139;
                v144 = i32(frame.sp + 0x34);
                v14 = i32(v10 * 0xE8 + self + 0xC) * 0x84;
                v150 = v14 + b;
                if (v144 >= 0) {
                    v151 = i32(v150 + 0x78);
                    v152 = 0;
                    v153 = v151;
                    if (v151 > 0) {
                        v157 = v152 < 2;
                        if (v144 < i32(v150 + 0x34)) goto L1F41DC;
                        v158 = v151;
                        v159 = v150 + 0x34;
                        ++v152;
                        for (;;) {
                            v159 += 0x3C;
                            if (v152 >= v158 || i32(frame.sp + 0x34) < i32(v159)) break;
                            ++v152;
                        }
                    }
                    v157 = v152 < 2;
L1F41DC:
                    v14 = 2;
                    if (v157 != 0) {
                        if (v153 == v14) {
                            v151 = 1;
                            i32(v150 + 0x78) = 1;
                        }
                        v173 = v152 * 0x3C + v150;
                        call(f_003A5ECC, 0x1F4218, v173 + 0x3C, v173, (v151 - v152) * 0x3C);
                        v181 = u64(frame.sp + 8);
                        v182 = u64(frame.sp + 0x10);
                        v183 = u64(frame.sp + 0x18);
                        u64(v173) = u64(frame.sp);
                        u64(v173 + 8) = v181;
                        u64(v173 + 0x10) = v182;
                        u64(v173 + 0x18) = v183;
                        v185 = u64(frame.sp + 0x28);
                        v186 = u64(frame.sp + 0x30);
                        v187 = i32(frame.sp + 0x38);
                        u64(v173 + 0x20) = u64(frame.sp + 0x20);
                        u64(v173 + 0x28) = v185;
                        u64(v173 + 0x30) = v186;
                        i32(v173 + 0x38) = v187;
                        v14 = i32(v150 + 0x78) + 1;
                        i32(v150 + 0x78) = v14;
                    }
                }
            }
        }
    }
    return ret(v14);
}
DECOMP_PORT(001F3DA0, 0)

static void decomp_001F42C0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2;
    int32_t v4;
    int32_t v12;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t v20;
    int32_t v22;
    int32_t v25;
    int32_t v29;
    int32_t v34;
    int32_t v35;
    int32_t v36;
    int32_t v40;
    int32_t v42;
    int32_t v45;
    int32_t v46;
    int32_t v47;
    int32_t v48;
    int32_t v53;
    int32_t v54;
    int32_t v55;
    int32_t v56;
    int32_t v61;
    int32_t v62;
    int32_t v63;
    int32_t v64;
    int32_t v68;
    int32_t v74;
    int32_t v75;
    int32_t v79;
    int32_t v80;
    int32_t v81;
    int32_t v83;
    int32_t v85;
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v92;
    int32_t v96;
    int32_t v97;
    int32_t v111;
    int32_t v112;
    int32_t v117;
    int32_t v128;
    int32_t v133;
    int32_t v139;
    int32_t v140;
    int32_t v141;
    int32_t v142;
    int32_t v146;
    int32_t v147;
    int32_t v148;
    int32_t v162;
    uint64_t v170;
    uint64_t v171;
    uint64_t v172;
    uint64_t v174;
    uint64_t v175;
    int32_t v176;
    v2 = 0;
    v4 = 0;
    v12 = -1;
    v16 = i32(self + 0x1228);
    v17 = -1;
    if (v16 > 0) {
        v18 = v16;
        v20 = v18 & 3;
        v22 = self + 0xB8;
        if (v18 > 0) {
            if (v20 == 0) {
                v36 = i32(v22);
                goto L1F43CC;
            }
            if (v20 < 2) {
                v35 = i32(v22);
                goto L1F4390;
            }
            if (v20 < 3) {
                v29 = i32(v22);
                v4 = v29 >= 1 ? 1 : v4;
                if (v12 < 0) goto L1F4374;
            } else {
                v25 = i32(self + 0xB8);
                v12 = 0;
                v22 += 0xE8;
                v17 = v25;
                ++v2;
                v29 = i32(v22);
                v4 = v29 >= 1 ? 1 : v25 >= 1;
            }
            v34 = v29 ^ v17;
            if (v29 >= v17) {
                v12 = v34 == 0 ? -1 : v12;
                goto L1F4384;
            }
L1F4374:
            v17 = v29;
            v12 = v2;
L1F4384:
            v22 += 0xE8;
            ++v2;
        }
        v35 = i32(v22);
L1F4390:
        v4 = v35 >= 1 ? 1 : v4;
        if (v12 >= 0) {
            v40 = v35 ^ v17;
            if (v35 >= v17) {
                v12 = v40 == 0 ? -1 : v12;
                goto L1F43B8;
            }
        }
        v17 = v35;
        v12 = v2;
L1F43B8:
        ++v2;
        v16 = v2 < v18;
        v22 += 0xE8;
        if (v16 == 0) goto L1F4494;
L1F43C8:
        for (;;) {
            v36 = i32(v22);
            break;
        }
L1F43CC:
        v42 = v36 >= 1 ? 1 : v4;
        if (v12 >= 0) {
            v45 = v36 ^ v17;
            if (v36 >= v17) {
                v46 = v45 == 0 ? -1 : v12;
                goto L1F43F4;
            }
        }
        v17 = v36;
        v46 = v2;
L1F43F4:
        v47 = i32(v22 + 0xE8);
        v48 = v2 + 1;
        if (v46 >= 0) {
            v53 = v47 ^ v17;
            if (v47 >= v17) {
                v54 = v53 == 0 ? -1 : v46;
                goto L1F4424;
            }
        }
        v54 = v48;
        v17 = v47;
L1F4424:
        v55 = i32(v22 + 0x1D0);
        v56 = v2 + 2;
        if (v54 >= 0) {
            v61 = v55 ^ v17;
            if (v55 >= v17) {
                v62 = v61 == 0 ? -1 : v54;
                goto L1F4454;
            }
        }
        v62 = v56;
        v17 = v55;
L1F4454:
        v63 = i32(v22 + 0x2B8);
        v64 = v2 + 3;
        v4 = v63 >= 1 ? 1 : (v55 >= 1 ? 1 : (v47 >= 1 ? 1 : v42));
        if (v62 >= 0) {
            v68 = v63 ^ v17;
            if (v63 >= v17) {
                v12 = v68 == 0 ? -1 : v62;
                goto L1F4484;
            }
        }
        v12 = v64;
        v17 = v63;
L1F4484:
        v2 += 4;
        v16 = v2 < v18;
        v22 += 0x3A0;
        if (v16 != 0) goto L1F43C8;
L1F4494:
        if (v12 >= 0) {
            v16 = 0xE8;
            if (v4 != 0) {
                v74 = i32(v12 * v16 + self + 0x10);
                v16 = -1;
                if (v74 != 0) {
                    v75 = i32(self);
                    i32(frame.sp + 0x34) = v16;
                    i8(frame.sp) = 0;
                    i8(frame.sp + 0x19) = 0;
                    if ((v75 & 0x100) == 0) {
                        if (v75 != 0x1880221E && v75 != 0x18802220 && v75 != 0x18802221) {
                            v16 = 0xE8;
                            return ret(v16);
                        }
                        if (v17 != 0) {
                            v16 = 0xE8;
                            return ret(v16);
                        }
                        v79 = frame.sp;
                        v111 = 0x3CFDA8;
                        v81 = 0x2F;
                        v112 = 0x3CFDA8;
                        for (;;) {
                            v85 = v112;
                            if (i32(v111) == v81) goto L1F45CC;
                            v85 = v112 + 0x50;
                            if (i32(v111 + 0x50) == v81) goto L1F45CC;
                            v111 += 0xA0;
                            v112 += 0xA0;
                            if (v111 >= 0x3D14C8) {
                                v89 = 0x2F;
                                break;
                            }
                        }
                    } else {
                        if (v17 != 0) {
                            v90 = v17 < 4;
                            if (v17 != 1) {
                                if (v90 == 0) {
                                    v16 = 0xE8;
                                    return ret(v16);
                                }
                                v79 = frame.sp;
                                v96 = 0x3CFDA8;
                                v81 = 0x34;
                                v97 = 0x3CFDA8;
                                for (;;) {
                                    v85 = v97;
                                    if (i32(v96) == v81) goto L1F45CC;
                                    v85 = v97 + 0x50;
                                    if (i32(v96 + 0x50) == v81) goto L1F45CC;
                                    v96 += 0xA0;
                                    v97 += 0xA0;
                                    if (v96 >= 0x3D14C8) {
                                        v89 = 0x34;
                                        break;
                                    }
                                }
                            } else {
                                v79 = frame.sp;
                                v91 = 0x3CFDA8;
                                v81 = 0x33;
                                v92 = 0x3CFDA8;
                                for (;;) {
                                    v85 = v92;
                                    if (i32(v91) == v81) goto L1F45CC;
                                    v85 = v92 + 0x50;
                                    if (i32(v91 + 0x50) == v81) goto L1F45CC;
                                    v91 += 0xA0;
                                    v92 += 0xA0;
                                    if (v91 >= 0x3D14C8) {
                                        v89 = 0x33;
                                        break;
                                    }
                                }
                            }
                        } else {
                            v79 = frame.sp;
                            v80 = 0x3CFDA8;
                            v81 = 0x32;
                            v83 = 0x3CFDA8;
                            for (;;) {
                                v85 = v83;
                                if (i32(v80) == v81) goto L1F45CC;
                                v85 += 0x50;
                                if (i32(v80 + 0x50) == v81) goto L1F45CC;
                                v80 += 0xA0;
                                v83 += 0xA0;
                                if (v80 >= 0x3D14C8) {
                                    v89 = 0x32;
                                    break;
                                }
                            }
                        }
                    }
                    v117 = 0x3CFDA8;
                    call(f_00331DF0, 0x1F465C, 0x403010 /* "get_award_type: type %d not found!" */, v89, v81, 0x3D14C8, v2, 1, -1, v18);
                    goto L1F465C;
L1F45CC:
                    v117 = v85;
L1F465C:
                    call(f_003A7C70, 0x1F466C, v79, v117 + 8, 0x19);
                    i8(v79 + 0x18) = 0;
                    i8(v79 + 0x19) = 0;
                    v128 = i32(v117);
                    i32(v79 + 0x34) = i32(v117 + 0x4C);
                    i32(v79 + 0x38) = v128;
                    v133 = i32(frame.sp + 0x34);
                    v16 = i32(v12 * 0xE8 + self + 0xC) * 0x84;
                    v139 = v16 + b;
                    if (v133 >= 0) {
                        v140 = i32(v139 + 0x78);
                        v141 = 0;
                        v142 = v140;
                        if (v140 > 0) {
                            v146 = v141 < 2;
                            if (v133 < i32(v139 + 0x34)) goto L1F470C;
                            v147 = v140;
                            v148 = v139 + 0x34;
                            ++v141;
                            for (;;) {
                                v148 += 0x3C;
                                if (v141 >= v147 || i32(frame.sp + 0x34) < i32(v148)) break;
                                ++v141;
                            }
                        }
                        v146 = v141 < 2;
L1F470C:
                        v16 = 2;
                        if (v146 != 0) {
                            if (v142 == v16) {
                                v140 = 1;
                                i32(v139 + 0x78) = 1;
                            }
                            v162 = v141 * 0x3C + v139;
                            call(f_003A5ECC, 0x1F4748, v162 + 0x3C, v162, (v140 - v141) * 0x3C);
                            v170 = u64(frame.sp + 8);
                            v171 = u64(frame.sp + 0x10);
                            v172 = u64(frame.sp + 0x18);
                            u64(v162) = u64(frame.sp);
                            u64(v162 + 8) = v170;
                            u64(v162 + 0x10) = v171;
                            u64(v162 + 0x18) = v172;
                            v174 = u64(frame.sp + 0x28);
                            v175 = u64(frame.sp + 0x30);
                            v176 = i32(frame.sp + 0x38);
                            u64(v162 + 0x20) = u64(frame.sp + 0x20);
                            u64(v162 + 0x28) = v174;
                            u64(v162 + 0x30) = v175;
                            i32(v162 + 0x38) = v176;
                            v16 = i32(v139 + 0x78) + 1;
                            i32(v139 + 0x78) = v16;
                        }
                    }
                }
            }
        }
    }
    return ret(v16);
}
DECOMP_PORT(001F42C0, 0)

static void decomp_001F47F0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v23;
    int32_t v40;
    int32_t v42;
    int32_t v47;
    int32_t v48;
    int32_t v50;
    int32_t v74;
    int32_t v77;
    int32_t v78;
    int32_t v79;
    int32_t v80;
    int32_t v84;
    int32_t v85;
    int32_t v86;
    int32_t v100;
    uint64_t v108;
    uint64_t v109;
    uint64_t v110;
    uint64_t v112;
    uint64_t v113;
    int32_t v114;
    v12 = i32(self) & 0x200;
    if (v12 != 0) {
        v15 = i32(self + 0x1228);
        v16 = -1;
        v17 = 0;
        if (v15 <= 0) {
            v12 = 0xE8;
        } else {
            for (;;) {
                v23 = v17 * 0xE8;
                if (i32(self + v23 + 0xE8) != 3) {
                    ++v17;
                } else if (v16 >= 0 && i32(self + v23 + 0xEC) >= i32(v16 * 0xE8 + self + 0xEC)) {
                    ++v17;
                } else {
                    v16 = v17;
                    ++v17;
                }
                if (v17 >= v15) {
                    v12 = 0xE8;
                    if (v16 < 0) break;
                    v40 = i32(v16 * v12 + self + 0x10);
                    v12 = -1;
                    if (v40 == 0) break;
                    v42 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v12;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v47 = i32(0x3CFDA8);
                    for (;;) {
                        if (v47 == 0x35) {
                            v48 = v42;
                            break;
                        }
                        v50 = v42 + 0x50;
                        if (i32(v42 + 0x50) == 0x35) {
                            v48 = v50;
                            break;
                        }
                        v42 += 0xA0;
                        if (v42 >= 0x3D14C8) {
                            v48 = 0x3CFDA8;
                            call(f_00331DF0, 0x1F491C, 0x403010 /* "get_award_type: type %d not found!" */, 0x35, 0x3D14C8, v23, self, self + 0xE8, v15);
                            break;
                        }
                        v47 = i32(v42);
                    }
                    call(f_003A7C70, 0x1F492C, frame.sp, v48 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    i32(frame.sp + 0x34) = i32(v48 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v48);
                    v74 = i32(frame.sp + 0x34);
                    v12 = i32(v16 * 0xE8 + self + 0xC) * 0x84;
                    v77 = v12 + b;
                    if (v74 < 0) break;
                    v78 = i32(v77 + 0x78);
                    v79 = 0;
                    v80 = v78;
                    if (v78 > 0) {
                        v84 = v79 < 2;
                        if (v74 < i32(v77 + 0x34)) goto L1F49BC;
                        v85 = v78;
                        v86 = v77 + 0x34;
                        ++v79;
                        for (;;) {
                            v86 += 0x3C;
                            if (v79 >= v85 || i32(frame.sp + 0x34) < i32(v86)) break;
                            ++v79;
                        }
                    }
                    v84 = v79 < 2;
L1F49BC:
                    v12 = 2;
                    if (v84 == 0) break;
                    if (v80 == v12) {
                        v78 = 1;
                        i32(v77 + 0x78) = 1;
                    }
                    v100 = v79 * 0x3C + v77;
                    call(f_003A5ECC, 0x1F49F8, v100 + 0x3C, v100, (v78 - v79) * 0x3C);
                    v108 = u64(frame.sp + 8);
                    v109 = u64(frame.sp + 0x10);
                    v110 = u64(frame.sp + 0x18);
                    u64(v100) = u64(frame.sp);
                    u64(v100 + 8) = v108;
                    u64(v100 + 0x10) = v109;
                    u64(v100 + 0x18) = v110;
                    v112 = u64(frame.sp + 0x28);
                    v113 = u64(frame.sp + 0x30);
                    v114 = i32(frame.sp + 0x38);
                    u64(v100 + 0x20) = u64(frame.sp + 0x20);
                    u64(v100 + 0x28) = v112;
                    u64(v100 + 0x30) = v113;
                    i32(v100 + 0x38) = v114;
                    v12 = i32(v77 + 0x78) + 1;
                    i32(v77 + 0x78) = v12;
                    break;
                }
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(001F47F0, 0)

static void decomp_001F4AA0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v133;
    int32_t v136;
    int32_t v137;
    int32_t v138;
    int32_t v11;
    int32_t v139;
    int32_t v15;
    int32_t v143;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v144;
    int32_t v22;
    int32_t v145;
    int32_t v24;
    int32_t v28;
    int32_t v31;
    int32_t v159;
    int32_t v33;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v40;
    int32_t v42;
    uint64_t v167;
    int32_t v44;
    uint64_t v168;
    uint64_t v169;
    int32_t v47;
    uint64_t v171;
    int32_t v49;
    uint64_t v172;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    int32_t v173;
    int32_t v56;
    int32_t v58;
    int32_t v60;
    int32_t v61;
    int32_t v62;
    int32_t v65;
    int32_t v67;
    int32_t v70;
    int32_t v71;
    int32_t v74;
    int32_t v76;
    int32_t v81;
    int32_t v90;
    int32_t v100;
    int32_t v105;
    int32_t v107;
    int32_t v113;
    v11 = i32(self);
    if (v11 != 0x210E) {
        v15 = 0x100210F;
        if (v11 != 0x100210F) return ret(v15);
    }
    v15 = i32(self + 0x1228);
    v17 = -1;
    v18 = -1;
    v19 = 0;
    if (v15 > 0) {
        v20 = v15;
        v22 = v20 & 3;
        v24 = self + 0xC8;
        if (v20 > 0) {
            if (v22 == 0) {
                v37 = i32(v24);
                goto L1F4BCC;
            }
            if (v22 < 2) {
                v36 = i32(v24);
                goto L1F4B84;
            }
            if (v22 < 3) {
                v28 = i32(v24);
            } else {
                if (i32(self + 0xC8) > 0) v17 = 0;
                v24 += 0xE8;
                ++v19;
                v28 = i32(v24);
            }
            if (v28 <= 0) {
                v24 += 0xE8;
            } else {
                v31 = v17 * 0xE8;
                if (v17 >= 0) {
                    v33 = i32(v31 + self + 0xC8);
                    v35 = v28 ^ v33;
                    if (v33 >= v28) {
                        v18 = v35 == 0 ? v19 : v18;
                        goto L1F4B78;
                    }
                }
                v17 = v19;
                v18 = -1;
L1F4B78:
                v24 += 0xE8;
            }
            ++v19;
        }
        v36 = i32(v24);
L1F4B84:
        if (v36 <= 0) {
            ++v19;
        } else {
            v40 = v17 * 0xE8;
            if (v17 >= 0) {
                v42 = i32(v40 + self + 0xC8);
                v44 = v36 ^ v42;
                if (v42 >= v36) {
                    v18 = v44 == 0 ? v19 : v18;
                    goto L1F4BB8;
                }
            }
            v17 = v19;
            v18 = -1;
L1F4BB8:
            ++v19;
        }
        v15 = v19 < v20;
        v24 += 0xE8;
        if (v15 == 0) goto L1F4CB8;
L1F4BC8:
        for (;;) {
            v37 = i32(v24);
            break;
        }
L1F4BCC:
        if (v37 <= 0) {
            v52 = i32(v24 + 0xE8);
        } else {
            v47 = v17 * 0xE8;
            if (v17 >= 0) {
                v49 = i32(v47 + self + 0xC8);
                v51 = v37 ^ v49;
                if (v49 >= v37) {
                    v18 = v51 == 0 ? v19 : v18;
                    goto L1F4C00;
                }
            }
            v17 = v19;
            v18 = -1;
L1F4C00:
            v52 = i32(v24 + 0xE8);
        }
        v53 = v19 + 1;
        if (v52 > 0) {
            v56 = v17 * 0xE8;
            if (v17 >= 0) {
                v58 = i32(v56 + self + 0xC8);
                v60 = v52 ^ v58;
                if (v58 >= v52) {
                    v18 = v60 == 0 ? v53 : v18;
                    goto L1F4C38;
                }
            }
            v17 = v53;
            v18 = -1;
        }
L1F4C38:
        v61 = i32(v24 + 0x1D0);
        v62 = v19 + 2;
        if (v61 > 0) {
            v65 = v17 * 0xE8;
            if (v17 >= 0) {
                v67 = i32(v65 + self + 0xC8);
                if (v67 >= v61) {
                    v18 = v61 == v67 ? v62 : v18;
                    goto L1F4C70;
                }
            }
            v17 = v62;
            v18 = -1;
        }
L1F4C70:
        v70 = i32(v24 + 0x2B8);
        v71 = v19 + 3;
        if (v70 > 0) {
            v74 = v17 * 0xE8;
            if (v17 >= 0) {
                v76 = i32(v74 + self + 0xC8);
                if (v76 >= v70) {
                    v18 = v70 == v76 ? v71 : v18;
                    goto L1F4CA8;
                }
            }
            v17 = v71;
            v18 = -1;
        }
L1F4CA8:
        v19 += 4;
        v15 = v19 < v20;
        v24 += 0x3A0;
        if (v15 != 0) goto L1F4BC8;
L1F4CB8:
        if (v17 >= 0) {
            if (v18 < 0) {
                v81 = self + 0x10;
            } else {
                v81 = self + 0x10;
                v90 = v17 * 0xE8;
                if (i32(v81 + v18 * 0xE8) != 0) {
                    v15 = v90 + v81;
                    if (i32(v15) != 0) return ret(v15);
                    v17 = v18;
                }
            }
            v15 = -1;
            if (i32(v17 * 0xE8 + v81) != 0) {
                v100 = 0x3CFDA8;
                i32(frame.sp + 0x34) = v15;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v105 = 0x3CFDA8;
                for (;;) {
                    v107 = v105;
                    if (i32(v100) == 0x2A) break;
                    v107 = v105 + 0x50;
                    if (i32(v100 + 0x50) == 0x2A) break;
                    v100 += 0xA0;
                    v105 += 0xA0;
                    if (v100 >= 0x3D14C8) {
                        v113 = 0x3CFDA8;
                        call(f_00331DF0, 0x1F4D84, 0x403010 /* "get_award_type: type %d not found!" */, 0x2A, 0x2A, 0x3D14C8, v24, 0xE8, v18, v20);
                        goto L1F4D84;
                    }
                }
                v113 = v107;
L1F4D84:
                call(f_003A7C70, 0x1F4D94, frame.sp, v113 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                i8(frame.sp + 0x19) = 0;
                i32(frame.sp + 0x34) = i32(v113 + 0x4C);
                i32(frame.sp + 0x38) = i32(v113);
                v133 = i32(frame.sp + 0x34);
                v15 = i32(v17 * 0xE8 + self + 0xC) * 0x84;
                v136 = v15 + b;
                if (v133 >= 0) {
                    v137 = i32(v136 + 0x78);
                    v138 = 0;
                    v139 = v137;
                    if (v137 > 0) {
                        v143 = v138 < 2;
                        if (v133 < i32(v136 + 0x34)) goto L1F4E24;
                        v144 = v137;
                        v145 = v136 + 0x34;
                        ++v138;
                        for (;;) {
                            v145 += 0x3C;
                            if (v138 >= v144 || i32(frame.sp + 0x34) < i32(v145)) break;
                            ++v138;
                        }
                    }
                    v143 = v138 < 2;
L1F4E24:
                    v15 = 2;
                    if (v143 != 0) {
                        if (v139 == v15) {
                            v137 = 1;
                            i32(v136 + 0x78) = 1;
                        }
                        v159 = v138 * 0x3C + v136;
                        call(f_003A5ECC, 0x1F4E60, v159 + 0x3C, v159, (v137 - v138) * 0x3C);
                        v167 = u64(frame.sp + 8);
                        v168 = u64(frame.sp + 0x10);
                        v169 = u64(frame.sp + 0x18);
                        u64(v159) = u64(frame.sp);
                        u64(v159 + 8) = v167;
                        u64(v159 + 0x10) = v168;
                        u64(v159 + 0x18) = v169;
                        v171 = u64(frame.sp + 0x28);
                        v172 = u64(frame.sp + 0x30);
                        v173 = i32(frame.sp + 0x38);
                        u64(v159 + 0x20) = u64(frame.sp + 0x20);
                        u64(v159 + 0x28) = v171;
                        u64(v159 + 0x30) = v172;
                        i32(v159 + 0x38) = v173;
                        v15 = i32(v136 + 0x78) + 1;
                        i32(v136 + 0x78) = v15;
                    }
                }
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001F4AA0, 0)

static void decomp_001F4F08(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5;
    int32_t v10;
    int32_t v142;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    Num r144;
    Num r148;
    int32_t v149;
    Num r150;
    int32_t v160;
    Num r33;
    int32_t v169;
    int32_t v171;
    int32_t v174;
    int32_t v175;
    int32_t v177;
    Num r52;
    Num r70;
    int32_t v201;
    int32_t v204;
    int32_t v205;
    int32_t v78;
    int32_t v206;
    int32_t v207;
    int32_t v211;
    int32_t v212;
    int32_t v213;
    Num r89;
    int32_t v97;
    int32_t v227;
    uint64_t v235;
    Num r108;
    uint64_t v236;
    uint64_t v237;
    uint64_t v239;
    uint64_t v240;
    int32_t v241;
    int32_t v116;
    Num r127;
    v5 = -1;
    v10 = -1;
    v15 = i32(self + 0x1228);
    v16 = 0;
    if (v15 > 0) {
        v17 = v15;
        v18 = v17 & 3;
        if (v17 > 0) {
            if (v18 == 0) goto L1F5050;
            if (v18 >= 2) {
                if (v18 < 3) {
                    if (v10 < 0) goto L1F4FA4;
                } else {
                    v10 = 0;
                    ++v16;
                }
                r33 = f32(self + v16 * 0xE8 + 0x38);
                if (!(r33 < f32(v10 * 0xE8 + self + 0x38))) {
                    if (v5 >= 0 && !(r33 < f32(v5 * 0xE8 + self + 0x38))) {
                        ++v16;
                        goto L1F4FD8;
                    }
                    v5 = v16;
                    goto L1F4FD4;
                }
L1F4FA4:
                v5 = v10;
                v10 = v16;
L1F4FD4:
                ++v16;
            }
        }
L1F4FD8:
        if (v10 >= 0) {
            r52 = f32(self + v16 * 0xE8 + 0x38);
            if (!(r52 < f32(v10 * 0xE8 + self + 0x38))) {
                if (v5 >= 0 && !(r52 < f32(v5 * 0xE8 + self + 0x38))) {
                    ++v16;
                    goto L1F5040;
                }
                v5 = v16;
                goto L1F503C;
            }
        }
        v5 = v10;
        v10 = v16;
L1F503C:
        ++v16;
L1F5040:
        v15 = v16 < v17;
        if (v15 == 0) goto L1F51FC;
L1F5050:
        for (;;) {
            if (v10 >= 0) {
                r70 = f32(self + v16 * 0xE8 + 0x38);
                if (!(r70 < f32(v10 * 0xE8 + self + 0x38))) {
                    if (v5 >= 0 && !(r70 < f32(v5 * 0xE8 + self + 0x38))) goto L1F50B4;
                    v5 = v16;
                    goto L1F50B4;
                }
            }
            v5 = v10;
            v10 = v16;
L1F50B4:
            v78 = v16 + 1;
            if (v10 >= 0) {
                r89 = f32(self + v78 * 0xE8 + 0x38);
                if (!(r89 < f32(v10 * 0xE8 + self + 0x38))) {
                    if (v5 >= 0 && !(r89 < f32(v5 * 0xE8 + self + 0x38))) goto L1F511C;
                    v5 = v78;
                    goto L1F511C;
                }
            }
            v5 = v10;
            v10 = v78;
L1F511C:
            v97 = v16 + 2;
            if (v10 >= 0) {
                r108 = f32(self + v97 * 0xE8 + 0x38);
                if (!(r108 < f32(v10 * 0xE8 + self + 0x38))) {
                    if (v5 >= 0 && !(r108 < f32(v5 * 0xE8 + self + 0x38))) goto L1F5184;
                    v5 = v97;
                    goto L1F5184;
                }
            }
            v5 = v10;
            v10 = v97;
L1F5184:
            v116 = v16 + 3;
            if (v10 >= 0) {
                r127 = f32(self + v116 * 0xE8 + 0x38);
                if (!(r127 < f32(v10 * 0xE8 + self + 0x38))) {
                    if (v5 >= 0 && !(r127 < f32(v5 * 0xE8 + self + 0x38))) {
                        v16 += 4;
                        goto L1F51F0;
                    }
                    v5 = v116;
                    goto L1F51EC;
                }
            }
            v5 = v10;
            v10 = v116;
L1F51EC:
            v16 += 4;
L1F51F0:
            v15 = v16 < v17;
            if (v15 == 0) break;
        }
L1F51FC:
        if (v10 >= 0) {
            v15 = 0xE8;
            if (v5 >= 0) {
                v142 = v10 * v15;
                r144 = 1.5f;
                r148 = f32(v5 * v15 + self + 0x38);
                v149 = i32(self) & 0x100;
                r150 = f32(self + v142 + 0x38);
                if (v149 != 0) r144 = 1.2f;
                if (!(abs(r148) <= 1.1920929e-07f)) {
                    v15 = self + v142;
                    if (r150 / r148 <= r144) return ret(v15);
                    v160 = self + v142;
                } else {
                    v160 = self + v142;
                }
                v15 = -1;
                if (i32(v160 + 0x10) != 0) {
                    i32(frame.sp + 0x34) = v15;
                    v169 = 0x3CFDA8;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v171 = v149 != 0 ? 0x2B : 0x2C;
                    v174 = i32(0x3CFDA8);
                    for (;;) {
                        if (v174 == v171) {
                            v175 = v169;
                            break;
                        }
                        v177 = v169 + 0x50;
                        if (i32(v169 + 0x50) == v171) {
                            v175 = v177;
                            break;
                        }
                        v169 += 0xA0;
                        if (v169 >= 0x3D14C8) {
                            v175 = 0x3CFDA8;
                            call(f_00331DF0, 0x1F530C, 0x403010 /* "get_award_type: type %d not found!" */, v171, v171, 0x3D14C8, self, v17, 0xE8);
                            break;
                        }
                        v174 = i32(v169);
                    }
                    call(f_003A7C70, 0x1F531C, frame.sp, v175 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    i32(frame.sp + 0x34) = i32(v175 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v175);
                    v201 = i32(frame.sp + 0x34);
                    v15 = i32(v10 * 0xE8 + self + 0xC) * 0x84;
                    v204 = v15 + b;
                    if (v201 >= 0) {
                        v205 = i32(v204 + 0x78);
                        v206 = 0;
                        v207 = v205;
                        if (v205 > 0) {
                            v211 = v206 < 2;
                            if (v201 < i32(v204 + 0x34)) goto L1F53AC;
                            v212 = v205;
                            v213 = v204 + 0x34;
                            ++v206;
                            for (;;) {
                                v213 += 0x3C;
                                if (v206 >= v212 || i32(frame.sp + 0x34) < i32(v213)) break;
                                ++v206;
                            }
                        }
                        v211 = v206 < 2;
L1F53AC:
                        v15 = 2;
                        if (v211 != 0) {
                            if (v207 == v15) {
                                v205 = 1;
                                i32(v204 + 0x78) = 1;
                            }
                            v227 = v206 * 0x3C + v204;
                            call(f_003A5ECC, 0x1F53E8, v227 + 0x3C, v227, (v205 - v206) * 0x3C);
                            v235 = u64(frame.sp + 8);
                            v236 = u64(frame.sp + 0x10);
                            v237 = u64(frame.sp + 0x18);
                            u64(v227) = u64(frame.sp);
                            u64(v227 + 8) = v235;
                            u64(v227 + 0x10) = v236;
                            u64(v227 + 0x18) = v237;
                            v239 = u64(frame.sp + 0x28);
                            v240 = u64(frame.sp + 0x30);
                            v241 = i32(frame.sp + 0x38);
                            u64(v227 + 0x20) = u64(frame.sp + 0x20);
                            u64(v227 + 0x28) = v239;
                            u64(v227 + 0x30) = v240;
                            i32(v227 + 0x38) = v241;
                            v15 = i32(v204 + 0x78) + 1;
                            i32(v204 + 0x78) = v15;
                        }
                    }
                }
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001F4F08, 0)

static void decomp_001F5490(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v128;
    int32_t v129;
    int32_t v130;
    int32_t v134;
    int32_t v135;
    int32_t v136;
    int32_t v9;
    int32_t v14;
    int32_t v15;
    int32_t v18;
    int32_t v20;
    int32_t v150;
    int32_t v26;
    uint64_t v158;
    uint64_t v159;
    uint64_t v160;
    uint64_t v162;
    uint64_t v163;
    int32_t v164;
    int32_t v48;
    int32_t v56;
    int32_t v64;
    int32_t v73;
    int32_t v77;
    int32_t v79;
    int32_t v80;
    int32_t v82;
    int32_t v92;
    int32_t v93;
    int32_t v97;
    int32_t v99;
    int32_t v103;
    int32_t v124;
    int32_t v127;
    v9 = -1;
    v14 = i32(self + 0x1228);
    v15 = 0;
    if (v14 <= 0) {
        v73 = 0xE8;
    } else {
        v18 = v14 & 3;
        v20 = self + 0xC0;
        if (v14 > 0) {
            if (v18 == 0) goto L1F5568;
            if (v18 >= 2) {
                if (v18 < 3) {
                    v26 = v9 * 0xE8;
                    if (v9 < 0) goto L1F5524;
                } else {
                    v9 = 0;
                    v20 += 0xE8;
                    ++v15;
                    v26 = 0;
                }
                if (i32(v20) >= i32(v26 + self + 0xC0)) {
                    v20 += 0xE8;
                    goto L1F552C;
                }
L1F5524:
                v9 = v15;
                v20 += 0xE8;
L1F552C:
                ++v15;
            }
        }
        if (v9 >= 0 && i32(v20) >= i32(v9 * 0xE8 + self + 0xC0)) {
            ++v15;
        } else {
            v9 = v15;
            ++v15;
        }
        v20 += 0xE8;
        if (v15 >= v14) goto L1F5614;
L1F5568:
        for (;;) {
            if (v9 < 0 || i32(v20) < i32(v9 * 0xE8 + self + 0xC0)) v9 = v15;
            v48 = v15 + 1;
            if (v9 < 0 || i32(v20 + 0xE8) < i32(v9 * 0xE8 + self + 0xC0)) v9 = v48;
            v56 = v15 + 2;
            if (v9 < 0 || i32(v20 + 0x1D0) < i32(v9 * 0xE8 + self + 0xC0)) v9 = v56;
            v64 = v15 + 3;
            if (v9 >= 0 && i32(v20 + 0x2B8) >= i32(v9 * 0xE8 + self + 0xC0)) {
                v15 += 4;
            } else {
                v9 = v64;
                v15 += 4;
            }
            v20 += 0x3A0;
            if (v15 >= v14) break;
        }
L1F5614:
        v73 = 0xE8;
        if (v9 >= 0) {
            v77 = self + v9 * v73;
            v73 = v77;
            v79 = i32(v73 + 0xC0);
            if (i32(v77 + 0x10) != 0) {
                v80 = i32(self);
                v82 = 0;
                if ((v80 & 0x100) == 0 && v80 != 0x8000217) {
                    v73 = v79 < 7;
                    if (v82 == 0) {
                        v73 = v79 < 0xA;
                        if (v73 != 0) return ret(v73);
                        goto L1F5684;
                    }
                } else {
                    v82 = 1;
                    v73 = v79 < 7;
                }
                if (v73 != 0) return ret(v73);
L1F5684:
                i32(frame.sp + 0x34) = -1;
                v92 = 0x3CFDA8;
                v93 = v82 != 0 ? 0x3C : 0x3D;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v97 = 0x3CFDA8;
                for (;;) {
                    v99 = v97;
                    if (i32(v92) == v93) break;
                    v99 = v97 + 0x50;
                    if (i32(v92 + 0x50) == v93) break;
                    v92 += 0xA0;
                    v97 += 0xA0;
                    if (v92 >= 0x3D14C8) {
                        v103 = 0x3CFDA8;
                        call(f_00331DF0, 0x1F56F0, 0x403010 /* "get_award_type: type %d not found!" */, v93, v92, 0x3D14C8, 0xE8, v14, self, self + 0xC0);
                        goto L1F56F0;
                    }
                }
                v103 = v99;
L1F56F0:
                call(f_003A7C70, 0x1F5700, frame.sp, v103 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                i8(frame.sp + 0x19) = 0;
                i32(frame.sp + 0x34) = i32(v103 + 0x4C);
                i32(frame.sp + 0x38) = i32(v103);
                v124 = i32(frame.sp + 0x34);
                v73 = i32(v9 * 0xE8 + self + 0xC) * 0x84;
                v127 = v73 + b;
                if (v124 >= 0) {
                    v128 = i32(v127 + 0x78);
                    v129 = 0;
                    v130 = v128;
                    if (v128 > 0) {
                        v134 = v129 < 2;
                        if (v124 < i32(v127 + 0x34)) goto L1F5794;
                        v135 = v128;
                        v136 = v127 + 0x34;
                        ++v129;
                        for (;;) {
                            v136 += 0x3C;
                            if (v129 >= v135 || i32(frame.sp + 0x34) < i32(v136)) break;
                            ++v129;
                        }
                    }
                    v134 = v129 < 2;
L1F5794:
                    v73 = 2;
                    if (v134 != 0) {
                        if (v130 == v73) {
                            v128 = 1;
                            i32(v127 + 0x78) = 1;
                        }
                        v150 = v129 * 0x3C + v127;
                        call(f_003A5ECC, 0x1F57D0, v150 + 0x3C, v150, (v128 - v129) * 0x3C);
                        v158 = u64(frame.sp + 8);
                        v159 = u64(frame.sp + 0x10);
                        v160 = u64(frame.sp + 0x18);
                        u64(v150) = u64(frame.sp);
                        u64(v150 + 8) = v158;
                        u64(v150 + 0x10) = v159;
                        u64(v150 + 0x18) = v160;
                        v162 = u64(frame.sp + 0x28);
                        v163 = u64(frame.sp + 0x30);
                        v164 = i32(frame.sp + 0x38);
                        u64(v150 + 0x20) = u64(frame.sp + 0x20);
                        u64(v150 + 0x28) = v162;
                        u64(v150 + 0x30) = v163;
                        i32(v150 + 0x38) = v164;
                        v73 = i32(v127 + 0x78) + 1;
                        i32(v127 + 0x78) = v73;
                    }
                }
            }
        }
    }
    return ret(v73);
}
DECOMP_PORT(001F5490, 0)

static void decomp_001F5878(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v131;
    int32_t v134;
    int32_t v135;
    int32_t v136;
    int32_t v137;
    int32_t v11;
    int32_t v141;
    int32_t v142;
    int32_t v143;
    int32_t v16;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v24;
    int32_t v25;
    int32_t v157;
    int32_t v31;
    uint64_t v165;
    uint64_t v166;
    uint64_t v167;
    uint64_t v169;
    uint64_t v170;
    int32_t v171;
    int32_t v53;
    int32_t v61;
    int32_t v69;
    int32_t v81;
    int32_t v86;
    int32_t v87;
    int32_t v99;
    int32_t v104;
    int32_t v105;
    int32_t v107;
    v11 = i32(self);
    if ((v11 & 0x100) == 0) {
        v16 = 0x8000217;
        if (v11 != 0x8000217) return ret(v16);
    }
    v16 = i32(self + 0x12D0);
    v18 = -1;
    if (v16 != 0) {
        v19 = i32(self + 0x1228);
        v20 = 0;
        if (v19 > 0) {
            v24 = self + 0xB8;
            v25 = v19 & 3;
            if (v19 > 0) {
                if (v25 == 0) goto L1F5970;
                if (v25 >= 2) {
                    if (v25 < 3) {
                        v31 = v18 * 0xE8;
                        if (v18 < 0) goto L1F5930;
                    } else {
                        v18 = 0;
                        v24 += 0xE8;
                        ++v20;
                        v31 = 0;
                    }
                    if (i32(v31 + self + 0xB8) >= i32(v24)) {
                        v24 += 0xE8;
                        goto L1F5938;
                    }
L1F5930:
                    v18 = v20;
                    v24 += 0xE8;
L1F5938:
                    ++v20;
                }
            }
            if (v18 >= 0 && i32(v18 * 0xE8 + self + 0xB8) >= i32(v24)) {
                ++v20;
            } else {
                v18 = v20;
                ++v20;
            }
            v24 += 0xE8;
            if (v20 >= v19) goto L1F5A1C;
L1F5970:
            for (;;) {
                if (v18 < 0 || i32(v18 * 0xE8 + self + 0xB8) < i32(v24)) v18 = v20;
                v53 = v20 + 1;
                if (v18 < 0 || i32(v18 * 0xE8 + self + 0xB8) < i32(v24 + 0xE8)) v18 = v53;
                v61 = v20 + 2;
                if (v18 < 0 || i32(v18 * 0xE8 + self + 0xB8) < i32(v24 + 0x1D0)) v18 = v61;
                v69 = v20 + 3;
                if (v18 >= 0 && i32(v18 * 0xE8 + self + 0xB8) >= i32(v24 + 0x2B8)) {
                    v20 += 4;
                } else {
                    v18 = v69;
                    v20 += 4;
                }
                v24 += 0x3A0;
                if (v20 >= v19) break;
            }
        }
L1F5A1C:
        v16 = 0xE8;
        if (v18 >= 0) {
            v81 = v18 * v16;
            v86 = (-1 < v19 ? v19 : v19 + 3) >> 2;
            v87 = self + v81;
            v16 = self + i32(v87 + 8) * 4;
            if ((1 < v86 ? v86 : 1) >= i32(v16 + 0x1280)) {
                v16 = i32(v87 + 0xB8) < 5;
                if (v16 == 0) {
                    v16 = v87;
                    if (i32(v16 + 0x10) != 0) {
                        i32(frame.sp + 0x34) = -1;
                        v99 = 0x3CFDA8;
                        i8(frame.sp + 0x19) = 0;
                        i8(frame.sp) = 0;
                        v104 = i32(0x3CFDA8);
                        for (;;) {
                            if (v104 == 3) {
                                v105 = v99;
                                break;
                            }
                            v107 = v99 + 0x50;
                            if (i32(v99 + 0x50) == 3) {
                                v105 = v107;
                                break;
                            }
                            v99 += 0xA0;
                            if (v99 >= 0x3D14C8) {
                                v105 = 0x3CFDA8;
                                call(f_00331DF0, 0x1F5AF4, 0x403010 /* "get_award_type: type %d not found!" */, 3, 0x3D14C8, v81, v19, self, -1);
                                break;
                            }
                            v104 = i32(v99);
                        }
                        call(f_003A7C70, 0x1F5B04, frame.sp, v105 + 8, 0x19);
                        i8(frame.sp + 0x18) = 0;
                        i8(frame.sp + 0x19) = 0;
                        i32(frame.sp + 0x34) = i32(v105 + 0x4C);
                        i32(frame.sp + 0x38) = i32(v105);
                        v131 = i32(frame.sp + 0x34);
                        v16 = i32(v18 * 0xE8 + self + 0xC) * 0x84;
                        v134 = v16 + b;
                        if (v131 >= 0) {
                            v135 = i32(v134 + 0x78);
                            v136 = 0;
                            v137 = v135;
                            if (v135 > 0) {
                                v141 = v136 < 2;
                                if (v131 < i32(v134 + 0x34)) goto L1F5B94;
                                v142 = v135;
                                v143 = v134 + 0x34;
                                ++v136;
                                for (;;) {
                                    v143 += 0x3C;
                                    if (v136 >= v142 || i32(frame.sp + 0x34) < i32(v143)) break;
                                    ++v136;
                                }
                            }
                            v141 = v136 < 2;
L1F5B94:
                            v16 = 2;
                            if (v141 != 0) {
                                if (v137 == v16) {
                                    v135 = 1;
                                    i32(v134 + 0x78) = 1;
                                }
                                v157 = v136 * 0x3C + v134;
                                call(f_003A5ECC, 0x1F5BD0, v157 + 0x3C, v157, (v135 - v136) * 0x3C);
                                v165 = u64(frame.sp + 8);
                                v166 = u64(frame.sp + 0x10);
                                v167 = u64(frame.sp + 0x18);
                                u64(v157) = u64(frame.sp);
                                u64(v157 + 8) = v165;
                                u64(v157 + 0x10) = v166;
                                u64(v157 + 0x18) = v167;
                                v169 = u64(frame.sp + 0x28);
                                v170 = u64(frame.sp + 0x30);
                                v171 = i32(frame.sp + 0x38);
                                u64(v157 + 0x20) = u64(frame.sp + 0x20);
                                u64(v157 + 0x28) = v169;
                                u64(v157 + 0x30) = v170;
                                i32(v157 + 0x38) = v171;
                                v16 = i32(v134 + 0x78) + 1;
                                i32(v134 + 0x78) = v16;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret(v16);
}
DECOMP_PORT(001F5878, 0)

static void decomp_001F5C78(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v132;
    int32_t v135;
    int32_t v136;
    int32_t v137;
    int32_t v138;
    int32_t v11;
    int32_t v142;
    int32_t v143;
    int32_t v16;
    int32_t v144;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v24;
    int32_t v25;
    int32_t v158;
    int32_t v31;
    uint64_t v166;
    uint64_t v167;
    uint64_t v168;
    uint64_t v170;
    uint64_t v171;
    int32_t v172;
    int32_t v52;
    int32_t v60;
    int32_t v68;
    int32_t v80;
    int32_t v84;
    int32_t v96;
    int32_t v100;
    int32_t v105;
    int32_t v106;
    int32_t v108;
    v11 = i32(self);
    if ((v11 & 0x100) == 0) {
        v16 = 0x8000217;
        if (v11 != 0x8000217) return ret(v16);
    }
    v16 = i32(self + 0x12D0);
    v18 = -1;
    if (v16 != 0) {
        v19 = i32(self + 0x1228);
        v20 = 0;
        if (v19 > 0) {
            v24 = self + 0xD4;
            v25 = v19 & 3;
            if (v19 > 0) {
                if (v25 == 0) goto L1F5D70;
                if (v25 >= 2) {
                    if (v25 < 3) {
                        v31 = v18 * 0xE8;
                        if (v18 < 0) goto L1F5D30;
                    } else {
                        v18 = 0;
                        v24 += 0xE8;
                        ++v20;
                        v31 = 0;
                    }
                    if (i32(v31 + self + 0xD4) >= i32(v24)) {
                        v24 += 0xE8;
                        goto L1F5D38;
                    }
L1F5D30:
                    v18 = v20;
                    v24 += 0xE8;
L1F5D38:
                    ++v20;
                }
            }
            if (v18 >= 0 && i32(v18 * 0xE8 + self + 0xD4) >= i32(v24)) {
                ++v20;
            } else {
                v18 = v20;
                ++v20;
            }
            v16 = v20 < v19;
            v24 += 0xE8;
            if (v16 == 0) goto L1F5E1C;
L1F5D70:
            for (;;) {
                if (v18 < 0 || i32(v18 * 0xE8 + self + 0xD4) < i32(v24)) v18 = v20;
                v52 = v20 + 1;
                if (v18 < 0 || i32(v18 * 0xE8 + self + 0xD4) < i32(v24 + 0xE8)) v18 = v52;
                v60 = v20 + 2;
                if (v18 < 0 || i32(v18 * 0xE8 + self + 0xD4) < i32(v24 + 0x1D0)) v18 = v60;
                v68 = v20 + 3;
                if (v18 >= 0 && i32(v18 * 0xE8 + self + 0xD4) >= i32(v24 + 0x2B8)) {
                    v20 += 4;
                } else {
                    v18 = v68;
                    v20 += 4;
                }
                v16 = v20 < v19;
                v24 += 0x3A0;
                if (v16 == 0) break;
            }
        }
L1F5E1C:
        if (v18 >= 0) {
            v80 = v18 * 0xE8;
            v84 = (-1 < v19 ? v19 : v19 + 3) >> 2;
            v16 = i32(self + i32(self + v80 + 8) * 4 + 0x1280) < v19 - (0 >= v84 ? v84 - 1 : 0);
            if (v16 == 0) {
                v96 = self + v80;
                v16 = i32(v96 + 0xD4) < 5;
                if (v16 == 0) {
                    v16 = v96;
                    if (i32(v16 + 0x10) != 0) {
                        i32(frame.sp + 0x34) = -1;
                        v100 = 0x3CFDA8;
                        i8(frame.sp + 0x19) = 0;
                        i8(frame.sp) = 0;
                        v105 = i32(0x3CFDA8);
                        for (;;) {
                            if (v105 == 0x11) {
                                v106 = v100;
                                break;
                            }
                            v108 = v100 + 0x50;
                            if (i32(v100 + 0x50) == 0x11) {
                                v106 = v108;
                                break;
                            }
                            v100 += 0xA0;
                            if (v100 >= 0x3D14C8) {
                                v106 = 0x3CFDA8;
                                call(f_00331DF0, 0x1F5EFC, 0x403010 /* "get_award_type: type %d not found!" */, 0x11, 0x3D14C8, -1, v19, self);
                                break;
                            }
                            v105 = i32(v100);
                        }
                        call(f_003A7C70, 0x1F5F0C, frame.sp, v106 + 8, 0x19);
                        i8(frame.sp + 0x18) = 0;
                        i8(frame.sp + 0x19) = 0;
                        i32(frame.sp + 0x34) = i32(v106 + 0x4C);
                        i32(frame.sp + 0x38) = i32(v106);
                        v132 = i32(frame.sp + 0x34);
                        v16 = i32(v18 * 0xE8 + self + 0xC) * 0x84;
                        v135 = v16 + b;
                        if (v132 >= 0) {
                            v136 = i32(v135 + 0x78);
                            v137 = 0;
                            v138 = v136;
                            if (v136 > 0) {
                                v142 = v137 < 2;
                                if (v132 < i32(v135 + 0x34)) goto L1F5F9C;
                                v143 = v136;
                                v144 = v135 + 0x34;
                                ++v137;
                                for (;;) {
                                    v144 += 0x3C;
                                    if (v137 >= v143 || i32(frame.sp + 0x34) < i32(v144)) break;
                                    ++v137;
                                }
                            }
                            v142 = v137 < 2;
L1F5F9C:
                            v16 = 2;
                            if (v142 != 0) {
                                if (v138 == v16) {
                                    v136 = 1;
                                    i32(v135 + 0x78) = 1;
                                }
                                v158 = v137 * 0x3C + v135;
                                call(f_003A5ECC, 0x1F5FD8, v158 + 0x3C, v158, (v136 - v137) * 0x3C);
                                v166 = u64(frame.sp + 8);
                                v167 = u64(frame.sp + 0x10);
                                v168 = u64(frame.sp + 0x18);
                                u64(v158) = u64(frame.sp);
                                u64(v158 + 8) = v166;
                                u64(v158 + 0x10) = v167;
                                u64(v158 + 0x18) = v168;
                                v170 = u64(frame.sp + 0x28);
                                v171 = u64(frame.sp + 0x30);
                                v172 = i32(frame.sp + 0x38);
                                u64(v158 + 0x20) = u64(frame.sp + 0x20);
                                u64(v158 + 0x28) = v170;
                                u64(v158 + 0x30) = v171;
                                i32(v158 + 0x38) = v172;
                                v16 = i32(v135 + 0x78) + 1;
                                i32(v135 + 0x78) = v16;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret(v16);
}
DECOMP_PORT(001F5C78, 0)

static void decomp_001F6080(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v133;
    int32_t v136;
    int32_t v137;
    int32_t v138;
    int32_t v11;
    int32_t v139;
    int32_t v143;
    int32_t v16;
    int32_t v144;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v145;
    int32_t v24;
    int32_t v25;
    int32_t v31;
    int32_t v159;
    uint64_t v167;
    uint64_t v168;
    uint64_t v169;
    uint64_t v171;
    uint64_t v172;
    int32_t v173;
    int32_t v53;
    int32_t v61;
    int32_t v69;
    int32_t v81;
    int32_t v86;
    int32_t v87;
    int32_t v101;
    int32_t v106;
    int32_t v107;
    int32_t v109;
    v11 = i32(self);
    if ((v11 & 0x100) == 0) {
        v16 = 0x8000217;
        if (v11 != 0x8000217) return ret(v16);
    }
    v16 = i32(self + 0x12D0);
    v18 = -1;
    if (v16 != 0) {
        v19 = i32(self + 0x1228);
        v20 = 0;
        if (v19 > 0) {
            v24 = self + 0xB8;
            v25 = v19 & 3;
            if (v19 > 0) {
                if (v25 == 0) goto L1F6178;
                if (v25 >= 2) {
                    if (v25 < 3) {
                        v31 = v18 * 0xE8;
                        if (v18 < 0) goto L1F6138;
                    } else {
                        v18 = 0;
                        v24 += 0xE8;
                        ++v20;
                        v31 = 0;
                    }
                    if (i32(v24) >= i32(v31 + self + 0xB8)) {
                        v24 += 0xE8;
                        goto L1F6140;
                    }
L1F6138:
                    v18 = v20;
                    v24 += 0xE8;
L1F6140:
                    ++v20;
                }
            }
            if (v18 >= 0 && i32(v24) >= i32(v18 * 0xE8 + self + 0xB8)) {
                ++v20;
            } else {
                v18 = v20;
                ++v20;
            }
            v24 += 0xE8;
            if (v20 >= v19) goto L1F6224;
L1F6178:
            for (;;) {
                if (v18 < 0 || i32(v24) < i32(v18 * 0xE8 + self + 0xB8)) v18 = v20;
                v53 = v20 + 1;
                if (v18 < 0 || i32(v24 + 0xE8) < i32(v18 * 0xE8 + self + 0xB8)) v18 = v53;
                v61 = v20 + 2;
                if (v18 < 0 || i32(v24 + 0x1D0) < i32(v18 * 0xE8 + self + 0xB8)) v18 = v61;
                v69 = v20 + 3;
                if (v18 >= 0 && i32(v24 + 0x2B8) >= i32(v18 * 0xE8 + self + 0xB8)) {
                    v20 += 4;
                } else {
                    v18 = v69;
                    v20 += 4;
                }
                v24 += 0x3A0;
                if (v20 >= v19) break;
            }
        }
L1F6224:
        v16 = 0xE8;
        if (v18 >= 0) {
            v81 = v18 * v16;
            v86 = (-1 < v19 ? v19 : v19 + 3) >> 2;
            v87 = self + v81;
            v16 = self + i32(v87 + 8) * 4;
            if ((1 < v86 ? v86 : 1) >= i32(v16 + 0x1280)) {
                v16 = v87;
                if (i32(v87 + 0xB8) < 4 && i32(v16 + 0x10) != 0) {
                    i32(frame.sp + 0x34) = -1;
                    v101 = 0x3CFDA8;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v106 = i32(0x3CFDA8);
                    for (;;) {
                        if (v106 == 5) {
                            v107 = v101;
                            break;
                        }
                        v109 = v101 + 0x50;
                        if (i32(v101 + 0x50) == 5) {
                            v107 = v109;
                            break;
                        }
                        v101 += 0xA0;
                        if (v101 >= 0x3D14C8) {
                            v107 = 0x3CFDA8;
                            call(f_00331DF0, 0x1F62FC, 0x403010 /* "get_award_type: type %d not found!" */, 5, 0x3D14C8, v81, v19, self, -1);
                            break;
                        }
                        v106 = i32(v101);
                    }
                    call(f_003A7C70, 0x1F630C, frame.sp, v107 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    i32(frame.sp + 0x34) = i32(v107 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v107);
                    v133 = i32(frame.sp + 0x34);
                    v16 = i32(v18 * 0xE8 + self + 0xC) * 0x84;
                    v136 = v16 + b;
                    if (v133 >= 0) {
                        v137 = i32(v136 + 0x78);
                        v138 = 0;
                        v139 = v137;
                        if (v137 > 0) {
                            v143 = v138 < 2;
                            if (v133 < i32(v136 + 0x34)) goto L1F639C;
                            v144 = v137;
                            v145 = v136 + 0x34;
                            ++v138;
                            for (;;) {
                                v145 += 0x3C;
                                if (v138 >= v144 || i32(frame.sp + 0x34) < i32(v145)) break;
                                ++v138;
                            }
                        }
                        v143 = v138 < 2;
L1F639C:
                        v16 = 2;
                        if (v143 != 0) {
                            if (v139 == v16) {
                                v137 = 1;
                                i32(v136 + 0x78) = 1;
                            }
                            v159 = v138 * 0x3C + v136;
                            call(f_003A5ECC, 0x1F63D8, v159 + 0x3C, v159, (v137 - v138) * 0x3C);
                            v167 = u64(frame.sp + 8);
                            v168 = u64(frame.sp + 0x10);
                            v169 = u64(frame.sp + 0x18);
                            u64(v159) = u64(frame.sp);
                            u64(v159 + 8) = v167;
                            u64(v159 + 0x10) = v168;
                            u64(v159 + 0x18) = v169;
                            v171 = u64(frame.sp + 0x28);
                            v172 = u64(frame.sp + 0x30);
                            v173 = i32(frame.sp + 0x38);
                            u64(v159 + 0x20) = u64(frame.sp + 0x20);
                            u64(v159 + 0x28) = v171;
                            u64(v159 + 0x30) = v172;
                            i32(v159 + 0x38) = v173;
                            v16 = i32(v136 + 0x78) + 1;
                            i32(v136 + 0x78) = v16;
                        }
                    }
                }
            }
        }
    }
    return ret(v16);
}
DECOMP_PORT(001F6080, 0)

static void decomp_001F6480(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v15;
    int32_t v18;
    int32_t i;
    int32_t v28;
    int32_t v34;
    int32_t v38;
    int32_t v40;
    int32_t v46;
    int32_t v59;
    int32_t v63;
    int32_t v64;
    int32_t v65;
    int32_t v66;
    int32_t v67;
    int32_t v71;
    int32_t v72;
    int32_t v73;
    int32_t v87;
    uint64_t v95;
    uint64_t v96;
    uint64_t v97;
    uint64_t v99;
    uint64_t v100;
    int32_t v101;
    v10 = i32(self);
    if ((v10 & 0x100) == 0) {
        v15 = 0x8000217;
        if (v10 != 0x8000217) return ret(v15);
    }
    v15 = i32(self + 0x12D0);
    if (v15 != 0) {
        v18 = i32(self + 0x1228);
        i = 0;
        if (v18 > 0) {
            v15 = i * 4;
            for (;;) {
                if (i32(self + v15 + 0x1280) == 1) {
                    v15 = i * 0xE8 + 8;
                    v28 = self + v15;
                    if (i32(v28 + 0xB0) != 0) break;
                    v15 = -1;
                    if (i32(v28 + 8) == 0) break;
                    v34 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v15;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v38 = 0x3CFDA8;
                    for (;;) {
                        v40 = v38;
                        if (i32(v34) == 2) break;
                        v40 += 0x50;
                        if (i32(v34 + 0x50) == 2) break;
                        v34 += 0xA0;
                        v38 += 0xA0;
                        if (v34 >= 0x3D14C8) {
                            v46 = 0x3CFDA8;
                            call(f_00331DF0, 0x1F657C, 0x403010 /* "get_award_type: type %d not found!" */, 2, 2, 0x3D14C8, v18);
                            goto L1F657C;
                        }
                    }
                    v46 = v40;
L1F657C:
                    call(f_003A7C70, 0x1F658C, frame.sp, v46 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    v15 = i32(v28 + 4);
                    v59 = i32(v46 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v46);
                    i32(frame.sp + 0x34) = v59;
                    v63 = i32(frame.sp + 0x34);
                    v64 = v15 * 0x84 + b;
                    if (v63 < 0) break;
                    v65 = i32(v64 + 0x78);
                    v66 = 0;
                    v67 = v65;
                    if (v65 > 0) {
                        v71 = v66 < 2;
                        if (v63 < i32(v64 + 0x34)) goto L1F6614;
                        v72 = v65;
                        v73 = v64 + 0x34;
                        ++v66;
                        for (;;) {
                            v73 += 0x3C;
                            if (v66 >= v72 || i32(frame.sp + 0x34) < i32(v73)) break;
                            ++v66;
                        }
                    }
                    v71 = v66 < 2;
L1F6614:
                    v15 = 2;
                    if (v71 == 0) break;
                    if (v67 == v15) {
                        v65 = 1;
                        i32(v64 + 0x78) = 1;
                    }
                    v87 = v66 * 0x3C + v64;
                    call(f_003A5ECC, 0x1F6650, v87 + 0x3C, v87, (v65 - v66) * 0x3C);
                    v95 = u64(frame.sp + 8);
                    v96 = u64(frame.sp + 0x10);
                    v97 = u64(frame.sp + 0x18);
                    u64(v87) = u64(frame.sp);
                    u64(v87 + 8) = v95;
                    u64(v87 + 0x10) = v96;
                    u64(v87 + 0x18) = v97;
                    v99 = u64(frame.sp + 0x28);
                    v100 = u64(frame.sp + 0x30);
                    v101 = i32(frame.sp + 0x38);
                    u64(v87 + 0x20) = u64(frame.sp + 0x20);
                    u64(v87 + 0x28) = v99;
                    u64(v87 + 0x30) = v100;
                    i32(v87 + 0x38) = v101;
                    v15 = i32(v64 + 0x78) + 1;
                    i32(v64 + 0x78) = v15;
                    break;
                }
                ++i;
                v15 = i * 4;
                if (i >= v18) break;
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001F6480, 0)

static void decomp_001F6710(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v134;
    int32_t v137;
    int32_t v138;
    int32_t v11;
    int32_t v139;
    int32_t v140;
    int32_t v16;
    int32_t v144;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v145;
    int32_t v146;
    int32_t v24;
    int32_t v25;
    int32_t v31;
    int32_t v160;
    uint64_t v168;
    uint64_t v169;
    uint64_t v170;
    uint64_t v172;
    uint64_t v173;
    int32_t v174;
    int32_t v52;
    int32_t v60;
    int32_t v68;
    int32_t v80;
    int32_t v85;
    int32_t v86;
    int32_t v102;
    int32_t v107;
    int32_t v108;
    int32_t v110;
    v11 = i32(self);
    if ((v11 & 0x100) == 0) {
        v16 = 0x8000217;
        if (v11 != 0x8000217) return ret(v16);
    }
    v16 = i32(self + 0x12D0);
    v18 = -1;
    if (v16 != 0) {
        v19 = i32(self + 0x1228);
        v20 = 0;
        if (v19 > 0) {
            v24 = self + 0xB8;
            v25 = v19 & 3;
            if (v19 > 0) {
                if (v25 == 0) goto L1F6808;
                if (v25 >= 2) {
                    if (v25 < 3) {
                        v31 = v18 * 0xE8;
                        if (v18 < 0) goto L1F67C8;
                    } else {
                        v18 = 0;
                        v24 += 0xE8;
                        ++v20;
                        v31 = 0;
                    }
                    if (i32(v24) >= i32(v31 + self + 0xB8)) {
                        v24 += 0xE8;
                        goto L1F67D0;
                    }
L1F67C8:
                    v18 = v20;
                    v24 += 0xE8;
L1F67D0:
                    ++v20;
                }
            }
            if (v18 >= 0 && i32(v24) >= i32(v18 * 0xE8 + self + 0xB8)) {
                ++v20;
            } else {
                v18 = v20;
                ++v20;
            }
            v16 = v20 < v19;
            v24 += 0xE8;
            if (v16 == 0) goto L1F68B4;
L1F6808:
            for (;;) {
                if (v18 < 0 || i32(v24) < i32(v18 * 0xE8 + self + 0xB8)) v18 = v20;
                v52 = v20 + 1;
                if (v18 < 0 || i32(v24 + 0xE8) < i32(v18 * 0xE8 + self + 0xB8)) v18 = v52;
                v60 = v20 + 2;
                if (v18 < 0 || i32(v24 + 0x1D0) < i32(v18 * 0xE8 + self + 0xB8)) v18 = v60;
                v68 = v20 + 3;
                if (v18 >= 0 && i32(v24 + 0x2B8) >= i32(v18 * 0xE8 + self + 0xB8)) {
                    v20 += 4;
                } else {
                    v18 = v68;
                    v20 += 4;
                }
                v16 = v20 < v19;
                v24 += 0x3A0;
                if (v16 == 0) break;
            }
        }
L1F68B4:
        if (v18 >= 0) {
            v80 = v18 * 0xE8;
            v85 = (-1 < v19 ? v19 : v19 + 3) >> 2;
            v86 = self + v80;
            v16 = i32(self + i32(v86 + 8) * 4 + 0x1280) < v19 - ((1 < v85 ? v85 : 1) - 1);
            if (v16 == 0) {
                v16 = v86;
                if (i32(v86 + 0xB8) < 4 && i32(v16 + 0x10) != 0) {
                    i32(frame.sp + 0x34) = -1;
                    v102 = 0x3CFDA8;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v107 = i32(0x3CFDA8);
                    for (;;) {
                        if (v107 == 0x19) {
                            v108 = v102;
                            break;
                        }
                        v110 = v102 + 0x50;
                        if (i32(v102 + 0x50) == 0x19) {
                            v108 = v110;
                            break;
                        }
                        v102 += 0xA0;
                        if (v102 >= 0x3D14C8) {
                            v108 = 0x3CFDA8;
                            call(f_00331DF0, 0x1F6994, 0x403010 /* "get_award_type: type %d not found!" */, 0x19, 0x3D14C8, v80, v19, self, -1);
                            break;
                        }
                        v107 = i32(v102);
                    }
                    call(f_003A7C70, 0x1F69A4, frame.sp, v108 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    i32(frame.sp + 0x34) = i32(v108 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v108);
                    v134 = i32(frame.sp + 0x34);
                    v16 = i32(v18 * 0xE8 + self + 0xC) * 0x84;
                    v137 = v16 + b;
                    if (v134 >= 0) {
                        v138 = i32(v137 + 0x78);
                        v139 = 0;
                        v140 = v138;
                        if (v138 > 0) {
                            v144 = v139 < 2;
                            if (v134 < i32(v137 + 0x34)) goto L1F6A34;
                            v145 = v138;
                            v146 = v137 + 0x34;
                            ++v139;
                            for (;;) {
                                v146 += 0x3C;
                                if (v139 >= v145 || i32(frame.sp + 0x34) < i32(v146)) break;
                                ++v139;
                            }
                        }
                        v144 = v139 < 2;
L1F6A34:
                        v16 = 2;
                        if (v144 != 0) {
                            if (v140 == v16) {
                                v138 = 1;
                                i32(v137 + 0x78) = 1;
                            }
                            v160 = v139 * 0x3C + v137;
                            call(f_003A5ECC, 0x1F6A70, v160 + 0x3C, v160, (v138 - v139) * 0x3C);
                            v168 = u64(frame.sp + 8);
                            v169 = u64(frame.sp + 0x10);
                            v170 = u64(frame.sp + 0x18);
                            u64(v160) = u64(frame.sp);
                            u64(v160 + 8) = v168;
                            u64(v160 + 0x10) = v169;
                            u64(v160 + 0x18) = v170;
                            v172 = u64(frame.sp + 0x28);
                            v173 = u64(frame.sp + 0x30);
                            v174 = i32(frame.sp + 0x38);
                            u64(v160 + 0x20) = u64(frame.sp + 0x20);
                            u64(v160 + 0x28) = v172;
                            u64(v160 + 0x30) = v173;
                            i32(v160 + 0x38) = v174;
                            v16 = i32(v137 + 0x78) + 1;
                            i32(v137 + 0x78) = v16;
                        }
                    }
                }
            }
        }
    }
    return ret(v16);
}
DECOMP_PORT(001F6710, 0)

static void decomp_001F6B18(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9;
    int32_t v14;
    int32_t v17;
    int32_t i;
    int32_t v27;
    int32_t v33;
    int32_t v37;
    int32_t v39;
    int32_t v45;
    int32_t v58;
    int32_t v62;
    int32_t v63;
    int32_t v64;
    int32_t v65;
    int32_t v66;
    int32_t v70;
    int32_t v71;
    int32_t v72;
    int32_t v86;
    uint64_t v94;
    uint64_t v95;
    uint64_t v96;
    uint64_t v98;
    uint64_t v99;
    int32_t v100;
    v9 = i32(self);
    if ((v9 & 0x100) == 0) {
        v14 = 0x8000217;
        if (v9 != 0x8000217) return ret(v14);
    }
    v14 = i32(self + 0x12D0);
    if (v14 != 0) {
        v17 = i32(self + 0x1228);
        i = 0;
        if (v17 > 0) {
            v14 = i * 4;
            for (;;) {
                if (i32(self + v14 + 0x1280) == v17) {
                    v14 = i * 0xE8 + 8;
                    v27 = self + v14;
                    if (i32(v27 + 0xB0) != 0) break;
                    v14 = -1;
                    if (i32(v27 + 8) == 0) break;
                    v33 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v14;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v37 = 0x3CFDA8;
                    for (;;) {
                        v39 = v37;
                        if (i32(v33) == 7) break;
                        v39 += 0x50;
                        if (i32(v33 + 0x50) == 7) break;
                        v33 += 0xA0;
                        v37 += 0xA0;
                        if (v33 >= 0x3D14C8) {
                            v45 = 0x3CFDA8;
                            call(f_00331DF0, 0x1F6C14, 0x403010 /* "get_award_type: type %d not found!" */, 7, 7, 0x3D14C8, v17);
                            goto L1F6C14;
                        }
                    }
                    v45 = v39;
L1F6C14:
                    call(f_003A7C70, 0x1F6C24, frame.sp, v45 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    v14 = i32(v27 + 4);
                    v58 = i32(v45 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v45);
                    i32(frame.sp + 0x34) = v58;
                    v62 = i32(frame.sp + 0x34);
                    v63 = v14 * 0x84 + b;
                    if (v62 < 0) break;
                    v64 = i32(v63 + 0x78);
                    v65 = 0;
                    v66 = v64;
                    if (v64 > 0) {
                        v70 = v65 < 2;
                        if (v62 < i32(v63 + 0x34)) goto L1F6CAC;
                        v71 = v64;
                        v72 = v63 + 0x34;
                        ++v65;
                        for (;;) {
                            v72 += 0x3C;
                            if (v65 >= v71 || i32(frame.sp + 0x34) < i32(v72)) break;
                            ++v65;
                        }
                    }
                    v70 = v65 < 2;
L1F6CAC:
                    v14 = 2;
                    if (v70 == 0) break;
                    if (v66 == v14) {
                        v64 = 1;
                        i32(v63 + 0x78) = 1;
                    }
                    v86 = v65 * 0x3C + v63;
                    call(f_003A5ECC, 0x1F6CE8, v86 + 0x3C, v86, (v64 - v65) * 0x3C);
                    v94 = u64(frame.sp + 8);
                    v95 = u64(frame.sp + 0x10);
                    v96 = u64(frame.sp + 0x18);
                    u64(v86) = u64(frame.sp);
                    u64(v86 + 8) = v94;
                    u64(v86 + 0x10) = v95;
                    u64(v86 + 0x18) = v96;
                    v98 = u64(frame.sp + 0x28);
                    v99 = u64(frame.sp + 0x30);
                    v100 = i32(frame.sp + 0x38);
                    u64(v86 + 0x20) = u64(frame.sp + 0x20);
                    u64(v86 + 0x28) = v98;
                    u64(v86 + 0x30) = v99;
                    i32(v86 + 0x38) = v100;
                    v14 = i32(v63 + 0x78) + 1;
                    i32(v63 + 0x78) = v14;
                    break;
                }
                ++i;
                v14 = i * 4;
                if (i >= v17) break;
            }
        }
    }
    return ret(v14);
}
DECOMP_PORT(001F6B18, 0)

static void decomp_001F6DA8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v15;
    int32_t v18;
    int32_t i;
    int32_t v22;
    int32_t v32;
    int32_t v35;
    int32_t v39;
    int32_t v41;
    int32_t v47;
    int32_t v60;
    int32_t v64;
    int32_t v65;
    int32_t v66;
    int32_t v67;
    int32_t v68;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v88;
    uint64_t v96;
    uint64_t v97;
    uint64_t v98;
    uint64_t v100;
    uint64_t v101;
    int32_t v102;
    v10 = i32(self);
    if ((v10 & 0x100) == 0) {
        v15 = 0x8000217;
        if (v10 != 0x8000217) return ret(v15);
    }
    v15 = i32(self + 0x12D0);
    if (v15 != 0) {
        v15 = i32(self + 0x127C);
        if (v15 != 0) {
            v18 = i32(self + 0x1228);
            i = 0;
            if (v18 > 0) {
                v22 = i * 4;
                for (;;) {
                    if (i32(self + v22 + 0x122C) == v18) {
                        v15 = 0xE8;
                        if (i32(self + v22 + 0x1280) != 1) break;
                        v32 = self + i * v15 + 8;
                        v15 = -1;
                        if (i32(v32 + 8) == 0) break;
                        v35 = 0x3CFDA8;
                        i32(frame.sp + 0x34) = v15;
                        i8(frame.sp + 0x19) = 0;
                        i8(frame.sp) = 0;
                        v39 = 0x3CFDA8;
                        for (;;) {
                            v41 = v39;
                            if (i32(v35) == 0x1A) break;
                            v41 += 0x50;
                            if (i32(v35 + 0x50) == 0x1A) break;
                            v35 += 0xA0;
                            v39 += 0xA0;
                            if (v35 >= 0x3D14C8) {
                                v47 = 0x3CFDA8;
                                call(f_00331DF0, 0x1F6EB4, 0x403010 /* "get_award_type: type %d not found!" */, 0x1A, 0x1A, 0x3D14C8, v18, v18);
                                goto L1F6EB4;
                            }
                        }
                        v47 = v41;
L1F6EB4:
                        call(f_003A7C70, 0x1F6EC4, frame.sp, v47 + 8, 0x19);
                        i8(frame.sp + 0x18) = 0;
                        i8(frame.sp + 0x19) = 0;
                        v15 = i32(v32 + 4);
                        v60 = i32(v47 + 0x4C);
                        i32(frame.sp + 0x38) = i32(v47);
                        i32(frame.sp + 0x34) = v60;
                        v64 = i32(frame.sp + 0x34);
                        v65 = v15 * 0x84 + b;
                        if (v64 < 0) break;
                        v66 = i32(v65 + 0x78);
                        v67 = 0;
                        v68 = v66;
                        if (v66 > 0) {
                            v72 = v67 < 2;
                            if (v64 < i32(v65 + 0x34)) goto L1F6F4C;
                            v73 = v66;
                            v74 = v65 + 0x34;
                            ++v67;
                            for (;;) {
                                v74 += 0x3C;
                                if (v67 >= v73 || i32(frame.sp + 0x34) < i32(v74)) break;
                                ++v67;
                            }
                        }
                        v72 = v67 < 2;
L1F6F4C:
                        v15 = 2;
                        if (v72 == 0) break;
                        if (v68 == v15) {
                            v66 = 1;
                            i32(v65 + 0x78) = 1;
                        }
                        v88 = v67 * 0x3C + v65;
                        call(f_003A5ECC, 0x1F6F88, v88 + 0x3C, v88, (v66 - v67) * 0x3C);
                        v96 = u64(frame.sp + 8);
                        v97 = u64(frame.sp + 0x10);
                        v98 = u64(frame.sp + 0x18);
                        u64(v88) = u64(frame.sp);
                        u64(v88 + 8) = v96;
                        u64(v88 + 0x10) = v97;
                        u64(v88 + 0x18) = v98;
                        v100 = u64(frame.sp + 0x28);
                        v101 = u64(frame.sp + 0x30);
                        v102 = i32(frame.sp + 0x38);
                        u64(v88 + 0x20) = u64(frame.sp + 0x20);
                        u64(v88 + 0x28) = v100;
                        u64(v88 + 0x30) = v101;
                        i32(v88 + 0x38) = v102;
                        v15 = i32(v65 + 0x78) + 1;
                        i32(v65 + 0x78) = v15;
                        break;
                    }
                    ++i;
                    v15 = i < v18;
                    v22 = i * 4;
                    if (v15 == 0) break;
                }
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001F6DA8, 0)

static void decomp_001F7048(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v15;
    int32_t v18;
    int32_t i;
    int32_t v20;
    int32_t v22;
    int32_t v32;
    int32_t v35;
    int32_t v39;
    int32_t v41;
    int32_t v47;
    int32_t v60;
    int32_t v64;
    int32_t v65;
    int32_t v66;
    int32_t v67;
    int32_t v68;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v88;
    uint64_t v96;
    uint64_t v97;
    uint64_t v98;
    uint64_t v100;
    uint64_t v101;
    int32_t v102;
    v10 = i32(self);
    if ((v10 & 0x100) == 0) {
        v15 = 0x8000217;
        if (v10 != 0x8000217) return ret(v15);
    }
    v15 = i32(self + 0x12D0);
    if (v15 != 0) {
        v15 = i32(self + 0x127C);
        if (v15 != 0) {
            v18 = i32(self + 0x1228);
            i = 0;
            v20 = v18;
            if (v18 > 0) {
                v22 = i * 4;
                for (;;) {
                    if (i32(self + v22 + 0x122C) == 1) {
                        v15 = 0xE8;
                        if (i32(self + v22 + 0x1280) != v18) break;
                        v32 = self + i * v15 + 8;
                        v15 = -1;
                        if (i32(v32 + 8) == 0) break;
                        v35 = 0x3CFDA8;
                        i32(frame.sp + 0x34) = v15;
                        i8(frame.sp + 0x19) = 0;
                        i8(frame.sp) = 0;
                        v39 = 0x3CFDA8;
                        for (;;) {
                            v41 = v39;
                            if (i32(v35) == 0x1C) break;
                            v41 += 0x50;
                            if (i32(v35 + 0x50) == 0x1C) break;
                            v35 += 0xA0;
                            v39 += 0xA0;
                            if (v35 >= 0x3D14C8) {
                                v47 = 0x3CFDA8;
                                call(f_00331DF0, 0x1F7154, 0x403010 /* "get_award_type: type %d not found!" */, 0x1C, 0x1C, 0x3D14C8, self, self + 0x122C, v20);
                                goto L1F7154;
                            }
                        }
                        v47 = v41;
L1F7154:
                        call(f_003A7C70, 0x1F7164, frame.sp, v47 + 8, 0x19);
                        i8(frame.sp + 0x18) = 0;
                        i8(frame.sp + 0x19) = 0;
                        v15 = i32(v32 + 4);
                        v60 = i32(v47 + 0x4C);
                        i32(frame.sp + 0x38) = i32(v47);
                        i32(frame.sp + 0x34) = v60;
                        v64 = i32(frame.sp + 0x34);
                        v65 = v15 * 0x84 + b;
                        if (v64 < 0) break;
                        v66 = i32(v65 + 0x78);
                        v67 = 0;
                        v68 = v66;
                        if (v66 > 0) {
                            v72 = v67 < 2;
                            if (v64 < i32(v65 + 0x34)) goto L1F71EC;
                            v73 = v66;
                            v74 = v65 + 0x34;
                            ++v67;
                            for (;;) {
                                v74 += 0x3C;
                                if (v67 >= v73 || i32(frame.sp + 0x34) < i32(v74)) break;
                                ++v67;
                            }
                        }
                        v72 = v67 < 2;
L1F71EC:
                        v15 = 2;
                        if (v72 == 0) break;
                        if (v68 == v15) {
                            v66 = 1;
                            i32(v65 + 0x78) = 1;
                        }
                        v88 = v67 * 0x3C + v65;
                        call(f_003A5ECC, 0x1F7228, v88 + 0x3C, v88, (v66 - v67) * 0x3C);
                        v96 = u64(frame.sp + 8);
                        v97 = u64(frame.sp + 0x10);
                        v98 = u64(frame.sp + 0x18);
                        u64(v88) = u64(frame.sp);
                        u64(v88 + 8) = v96;
                        u64(v88 + 0x10) = v97;
                        u64(v88 + 0x18) = v98;
                        v100 = u64(frame.sp + 0x28);
                        v101 = u64(frame.sp + 0x30);
                        v102 = i32(frame.sp + 0x38);
                        u64(v88 + 0x20) = u64(frame.sp + 0x20);
                        u64(v88 + 0x28) = v100;
                        u64(v88 + 0x30) = v101;
                        i32(v88 + 0x38) = v102;
                        v15 = i32(v65 + 0x78) + 1;
                        i32(v65 + 0x78) = v15;
                        break;
                    }
                    ++i;
                    v18 = v20;
                    v15 = i < v18;
                    v22 = i * 4;
                    if (v15 == 0) break;
                }
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001F7048, 0)

static void decomp_001F72E8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v15;
    int32_t v18;
    int32_t i;
    int32_t v28;
    int32_t v35;
    int32_t v39;
    int32_t v41;
    int32_t v47;
    int32_t v60;
    int32_t v64;
    int32_t v65;
    int32_t v66;
    int32_t v67;
    int32_t v68;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v88;
    uint64_t v96;
    uint64_t v97;
    uint64_t v98;
    uint64_t v100;
    uint64_t v101;
    int32_t v102;
    v10 = i32(self);
    if ((v10 & 0x100) == 0) {
        v15 = 0x8000217;
        if (v10 != 0x8000217) return ret(v15);
    }
    v15 = i32(self + 0x12D0);
    if (v15 != 0) {
        v18 = i32(self + 0x1228);
        i = 0;
        if (v18 > 0) {
            v15 = i * 4;
            for (;;) {
                if (i32(self + v15 + 0x1280) == 1) {
                    v15 = i * 0xE8 + 8;
                    v28 = self + v15;
                    if (i32(v28 + 0xB8) < 5) break;
                    v15 = -1;
                    if (i32(v28 + 8) == 0) break;
                    v35 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v15;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v39 = 0x3CFDA8;
                    for (;;) {
                        v41 = v39;
                        if (i32(v35) == 0x1F) break;
                        v41 += 0x50;
                        if (i32(v35 + 0x50) == 0x1F) break;
                        v35 += 0xA0;
                        v39 += 0xA0;
                        if (v35 >= 0x3D14C8) {
                            v47 = 0x3CFDA8;
                            call(f_00331DF0, 0x1F73EC, 0x403010 /* "get_award_type: type %d not found!" */, 0x1F, 0x1F, 0x3D14C8, v18);
                            goto L1F73EC;
                        }
                    }
                    v47 = v41;
L1F73EC:
                    call(f_003A7C70, 0x1F73FC, frame.sp, v47 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    v15 = i32(v28 + 4);
                    v60 = i32(v47 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v47);
                    i32(frame.sp + 0x34) = v60;
                    v64 = i32(frame.sp + 0x34);
                    v65 = v15 * 0x84 + b;
                    if (v64 < 0) break;
                    v66 = i32(v65 + 0x78);
                    v67 = 0;
                    v68 = v66;
                    if (v66 > 0) {
                        v72 = v67 < 2;
                        if (v64 < i32(v65 + 0x34)) goto L1F7484;
                        v73 = v66;
                        v74 = v65 + 0x34;
                        ++v67;
                        for (;;) {
                            v74 += 0x3C;
                            if (v67 >= v73 || i32(frame.sp + 0x34) < i32(v74)) break;
                            ++v67;
                        }
                    }
                    v72 = v67 < 2;
L1F7484:
                    v15 = 2;
                    if (v72 == 0) break;
                    if (v68 == v15) {
                        v66 = 1;
                        i32(v65 + 0x78) = 1;
                    }
                    v88 = v67 * 0x3C + v65;
                    call(f_003A5ECC, 0x1F74C0, v88 + 0x3C, v88, (v66 - v67) * 0x3C);
                    v96 = u64(frame.sp + 8);
                    v97 = u64(frame.sp + 0x10);
                    v98 = u64(frame.sp + 0x18);
                    u64(v88) = u64(frame.sp);
                    u64(v88 + 8) = v96;
                    u64(v88 + 0x10) = v97;
                    u64(v88 + 0x18) = v98;
                    v100 = u64(frame.sp + 0x28);
                    v101 = u64(frame.sp + 0x30);
                    v102 = i32(frame.sp + 0x38);
                    u64(v88 + 0x20) = u64(frame.sp + 0x20);
                    u64(v88 + 0x28) = v100;
                    u64(v88 + 0x30) = v101;
                    i32(v88 + 0x38) = v102;
                    v15 = i32(v65 + 0x78) + 1;
                    i32(v65 + 0x78) = v15;
                    break;
                }
                ++i;
                v15 = i * 4;
                if (i >= v18) break;
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001F72E8, 0)

static void decomp_001F7580(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5;
    int32_t v14;
    int32_t v15;
    int32_t v20;
    int32_t v33;
    int32_t v38;
    int32_t v40;
    int32_t v45;
    int32_t v46;
    int32_t v48;
    int32_t v72;
    int32_t v75;
    int32_t v76;
    int32_t v77;
    int32_t v78;
    int32_t v82;
    int32_t v83;
    int32_t v84;
    int32_t v98;
    uint64_t v106;
    uint64_t v107;
    uint64_t v108;
    uint64_t v110;
    uint64_t v111;
    int32_t v112;
    v5 = 0;
    v14 = i32(self + 0x1228);
    v15 = -1;
    if (v14 <= 0) {
        v33 = 0xE8;
    } else {
        for (;;) {
            v20 = v5 * 0xE8;
            if (i32(self + v20 + 0xE8) == 0) {
                ++v5;
            } else if (v15 >= 0 && i32(self + v20 + 0xEC) >= i32(v15 * 0xE8 + self + 0xEC)) {
                ++v5;
            } else {
                v15 = v5;
                ++v5;
            }
            if (v5 >= v14) {
                v33 = 0xE8;
                if (v15 < 0) break;
                v38 = i32(v15 * v33 + self + 0x10);
                v33 = -1;
                if (v38 == 0) break;
                v40 = 0x3CFDA8;
                i32(frame.sp + 0x34) = v33;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v45 = i32(0x3CFDA8);
                for (;;) {
                    if (v45 == 0x39) {
                        v46 = v40;
                        break;
                    }
                    v48 = v40 + 0x50;
                    if (i32(v40 + 0x50) == 0x39) {
                        v46 = v48;
                        break;
                    }
                    v40 += 0xA0;
                    if (v40 >= 0x3D14C8) {
                        v46 = 0x3CFDA8;
                        call(f_00331DF0, 0x1F769C, 0x403010 /* "get_award_type: type %d not found!" */, 0x39, 0x3D14C8, self, self + 0xE8, v14);
                        break;
                    }
                    v45 = i32(v40);
                }
                call(f_003A7C70, 0x1F76AC, frame.sp, v46 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                i8(frame.sp + 0x19) = 0;
                i32(frame.sp + 0x34) = i32(v46 + 0x4C);
                i32(frame.sp + 0x38) = i32(v46);
                v72 = i32(frame.sp + 0x34);
                v33 = i32(v15 * 0xE8 + self + 0xC) * 0x84;
                v75 = v33 + b;
                if (v72 < 0) break;
                v76 = i32(v75 + 0x78);
                v77 = 0;
                v78 = v76;
                if (v76 > 0) {
                    v82 = v77 < 2;
                    if (v72 < i32(v75 + 0x34)) goto L1F773C;
                    v83 = v76;
                    v84 = v75 + 0x34;
                    ++v77;
                    for (;;) {
                        v84 += 0x3C;
                        if (v77 >= v83 || i32(frame.sp + 0x34) < i32(v84)) break;
                        ++v77;
                    }
                }
                v82 = v77 < 2;
L1F773C:
                v33 = 2;
                if (v82 == 0) break;
                if (v78 == v33) {
                    v76 = 1;
                    i32(v75 + 0x78) = 1;
                }
                v98 = v77 * 0x3C + v75;
                call(f_003A5ECC, 0x1F7778, v98 + 0x3C, v98, (v76 - v77) * 0x3C);
                v106 = u64(frame.sp + 8);
                v107 = u64(frame.sp + 0x10);
                v108 = u64(frame.sp + 0x18);
                u64(v98) = u64(frame.sp);
                u64(v98 + 8) = v106;
                u64(v98 + 0x10) = v107;
                u64(v98 + 0x18) = v108;
                v110 = u64(frame.sp + 0x28);
                v111 = u64(frame.sp + 0x30);
                v112 = i32(frame.sp + 0x38);
                u64(v98 + 0x20) = u64(frame.sp + 0x20);
                u64(v98 + 0x28) = v110;
                u64(v98 + 0x30) = v111;
                i32(v98 + 0x38) = v112;
                v33 = i32(v75 + 0x78) + 1;
                i32(v75 + 0x78) = v33;
                break;
            }
        }
    }
    return ret(v33);
}
DECOMP_PORT(001F7580, 0)

static void decomp_001F7820(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v133;
    int32_t v136;
    int32_t v137;
    int32_t v138;
    int32_t v139;
    int32_t v12;
    int32_t v143;
    int32_t v144;
    int32_t v145;
    int32_t v19;
    int32_t v21;
    int32_t v22;
    Num r25;
    int32_t v26;
    int32_t v28;
    int32_t v29;
    int32_t v159;
    int32_t v32;
    int32_t v33;
    Num r38;
    uint64_t v167;
    int32_t v40;
    uint64_t v168;
    uint64_t v169;
    uint64_t v171;
    uint64_t v172;
    Num r45;
    int32_t v173;
    int32_t v47;
    int32_t v48;
    int32_t v49;
    Num r54;
    int32_t v57;
    int32_t v58;
    Num r63;
    int32_t v65;
    int32_t v66;
    int32_t v67;
    Num r72;
    int32_t v74;
    int32_t v75;
    int32_t v76;
    int32_t v77;
    Num r82;
    int32_t v84;
    int32_t v85;
    int32_t v86;
    int32_t v87;
    Num r92;
    int32_t v99;
    int32_t v101;
    int32_t v106;
    int32_t v107;
    int32_t v109;
    v12 = i32(self);
    if (v12 != 0x1880221E && v12 != 0x18802220) {
        v19 = 0x18802221;
        if (v12 != 0x18802221) return ret(v19);
    }
    v21 = i32(self + 0x1228);
    v22 = -1;
    r25 = 49.9999f;
    v26 = 0;
    if (v21 <= 0) {
        v19 = 0xE8;
    } else {
        v28 = self + 8;
        v29 = v21 & 3;
        if (v21 > 0) {
            if (v29 == 0) {
                v48 = i32(v28 + 0xB0);
                goto L1F79BC;
            }
            if (v29 < 2) {
                v47 = i32(v28 + 0xB0);
                goto L1F795C;
            }
            v32 = i32(v28 + 0xB0);
            if (v29 >= 3) {
                if (v32 <= 0) {
                    v28 += 0xE8;
                } else {
                    v33 = i32(v28 + 0xD8);
                    v28 += 0xE8;
                    if (v33 > 0) {
                        r38 = to_float(v32) / to_float(v33);
                        if (r25 < r38) {
                            r25 = r38;
                            v22 = 0;
                        }
                    }
                }
                ++v26;
                v32 = i32(v28 + 0xB0);
            }
            if (v32 <= 0) {
                v28 += 0xE8;
            } else {
                v40 = i32(v28 + 0xD8);
                v28 += 0xE8;
                if (v40 > 0) {
                    r45 = to_float(v32) / to_float(v40);
                    if (r25 < r45) {
                        r25 = r45;
                        v22 = v26;
                    }
                }
            }
            ++v26;
        }
        v47 = i32(v28 + 0xB0);
L1F795C:
        if (v47 <= 0) {
            ++v26;
        } else {
            v49 = i32(v28 + 0xD8);
            if (v49 <= 0) {
                ++v26;
            } else {
                r54 = to_float(v47) / to_float(v49);
                if (!(r25 < r54)) {
                    ++v26;
                } else {
                    r25 = r54;
                    v22 = v26;
                    ++v26;
                }
            }
        }
        v28 += 0xE8;
        if (v26 >= v21) goto L1F7B00;
L1F79B8:
        for (;;) {
            v48 = i32(v28 + 0xB0);
            break;
        }
L1F79BC:
        v57 = v28 + 0xE8;
        if (v48 > 0) {
            v58 = i32(v28 + 0xD8);
            if (v58 <= 0) {
                v57 = v28 + 0xE8;
            } else {
                r63 = to_float(v48) / to_float(v58);
                v57 = v28 + 0xE8;
                if (r25 < r63) {
                    r25 = r63;
                    v22 = v26;
                }
            }
        }
        v65 = i32(v57 + 0xB0);
        v66 = v26 + 1;
        if (v65 > 0) {
            v67 = i32(v57 + 0xD8);
            if (v67 <= 0) {
                v74 = v28 + 0x1D0;
                goto L1F7A54;
            }
            r72 = to_float(v65) / to_float(v67);
            v74 = v28 + 0x1D0;
            if (!(r25 < r72)) goto L1F7A54;
            v22 = v66;
            r25 = r72;
        }
        v74 = v28 + 0x1D0;
L1F7A54:
        v75 = i32(v74 + 0xB0);
        v76 = v26 + 2;
        if (v75 > 0) {
            v77 = i32(v74 + 0xD8);
            if (v77 <= 0) {
                v84 = v28 + 0x2B8;
                goto L1F7AA4;
            }
            r82 = to_float(v75) / to_float(v77);
            v84 = v28 + 0x2B8;
            if (!(r25 < r82)) goto L1F7AA4;
            v22 = v76;
            r25 = r82;
        }
        v84 = v28 + 0x2B8;
L1F7AA4:
        v85 = i32(v84 + 0xB0);
        v86 = v26 + 3;
        if (v85 > 0) {
            v87 = i32(v84 + 0xD8);
            if (v87 <= 0) {
                v26 += 4;
                goto L1F7AF4;
            }
            r92 = to_float(v85) / to_float(v87);
            if (!(r25 < r92)) {
                v26 += 4;
                goto L1F7AF4;
            }
            v22 = v86;
            r25 = r92;
        }
        v26 += 4;
L1F7AF4:
        v28 += 0x3A0;
        if (v26 < v21) goto L1F79B8;
L1F7B00:
        v19 = 0xE8;
        if (v22 >= 0) {
            v99 = i32(v22 * v19 + self + 0x10);
            v19 = -1;
            if (v99 != 0) {
                v101 = 0x3CFDA8;
                i32(frame.sp + 0x34) = v19;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v106 = i32(0x3CFDA8);
                for (;;) {
                    if (v106 == 0xB) {
                        v107 = v101;
                        break;
                    }
                    v109 = v101 + 0x50;
                    if (i32(v101 + 0x50) == 0xB) {
                        v107 = v109;
                        break;
                    }
                    v101 += 0xA0;
                    if (v101 >= 0x3D14C8) {
                        v107 = 0x3CFDA8;
                        call(f_00331DF0, 0x1F7B8C, 0x403010 /* "get_award_type: type %d not found!" */, 0xB, 0x3D14C8);
                        break;
                    }
                    v106 = i32(v101);
                }
                call(f_003A7C70, 0x1F7B9C, frame.sp, v107 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                i8(frame.sp + 0x19) = 0;
                i32(frame.sp + 0x34) = i32(v107 + 0x4C);
                i32(frame.sp + 0x38) = i32(v107);
                v133 = i32(frame.sp + 0x34);
                v19 = i32(v22 * 0xE8 + self + 0xC) * 0x84;
                v136 = v19 + b;
                if (v133 >= 0) {
                    v137 = i32(v136 + 0x78);
                    v138 = 0;
                    v139 = v137;
                    if (v137 > 0) {
                        v143 = v138 < 2;
                        if (v133 < i32(v136 + 0x34)) goto L1F7C2C;
                        v144 = v137;
                        v145 = v136 + 0x34;
                        ++v138;
                        for (;;) {
                            v145 += 0x3C;
                            if (v138 >= v144 || i32(frame.sp + 0x34) < i32(v145)) break;
                            ++v138;
                        }
                    }
                    v143 = v138 < 2;
L1F7C2C:
                    v19 = 2;
                    if (v143 != 0) {
                        if (v139 == v19) {
                            v137 = 1;
                            i32(v136 + 0x78) = 1;
                        }
                        v159 = v138 * 0x3C + v136;
                        call(f_003A5ECC, 0x1F7C68, v159 + 0x3C, v159, (v137 - v138) * 0x3C);
                        v167 = u64(frame.sp + 8);
                        v168 = u64(frame.sp + 0x10);
                        v169 = u64(frame.sp + 0x18);
                        u64(v159) = u64(frame.sp);
                        u64(v159 + 8) = v167;
                        u64(v159 + 0x10) = v168;
                        u64(v159 + 0x18) = v169;
                        v171 = u64(frame.sp + 0x28);
                        v172 = u64(frame.sp + 0x30);
                        v173 = i32(frame.sp + 0x38);
                        u64(v159 + 0x20) = u64(frame.sp + 0x20);
                        u64(v159 + 0x28) = v171;
                        u64(v159 + 0x30) = v172;
                        i32(v159 + 0x38) = v173;
                        v19 = i32(v136 + 0x78) + 1;
                        i32(v136 + 0x78) = v19;
                    }
                }
            }
        }
    }
    return ret(v19);
}
DECOMP_PORT(001F7820, 0)

static void decomp_001F7D10(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v133;
    int32_t v136;
    int32_t v137;
    int32_t v138;
    int32_t v139;
    int32_t v12;
    int32_t v143;
    int32_t v144;
    int32_t v145;
    int32_t v19;
    int32_t v21;
    int32_t v22;
    Num r25;
    int32_t v26;
    int32_t v28;
    int32_t v29;
    int32_t v159;
    int32_t v32;
    int32_t v33;
    Num r38;
    uint64_t v167;
    int32_t v40;
    uint64_t v168;
    uint64_t v169;
    uint64_t v171;
    uint64_t v172;
    Num r45;
    int32_t v173;
    int32_t v47;
    int32_t v48;
    int32_t v49;
    Num r54;
    int32_t v57;
    int32_t v58;
    Num r63;
    int32_t v65;
    int32_t v66;
    int32_t v67;
    Num r72;
    int32_t v74;
    int32_t v75;
    int32_t v76;
    int32_t v77;
    Num r82;
    int32_t v84;
    int32_t v85;
    int32_t v86;
    int32_t v87;
    Num r92;
    int32_t v99;
    int32_t v101;
    int32_t v106;
    int32_t v107;
    int32_t v109;
    v12 = i32(self);
    if (v12 != 0x1880221E && v12 != 0x18802220) {
        v19 = 0x18802221;
        if (v12 != 0x18802221) return ret(v19);
    }
    v21 = i32(self + 0x1228);
    v22 = -1;
    r25 = 10.0001f;
    v26 = 0;
    if (v21 <= 0) {
        v19 = 0xE8;
    } else {
        v28 = self + 8;
        v29 = v21 & 3;
        if (v21 > 0) {
            if (v29 == 0) {
                v48 = i32(v28 + 0xB0);
                goto L1F7EAC;
            }
            if (v29 < 2) {
                v47 = i32(v28 + 0xB0);
                goto L1F7E4C;
            }
            v32 = i32(v28 + 0xB0);
            if (v29 >= 3) {
                if (v32 <= 0) {
                    v28 += 0xE8;
                } else {
                    v33 = i32(v28 + 0xD8);
                    v28 += 0xE8;
                    if (v33 > 0) {
                        r38 = to_float(v32) / to_float(v33);
                        if (r38 < r25) {
                            r25 = r38;
                            v22 = 0;
                        }
                    }
                }
                ++v26;
                v32 = i32(v28 + 0xB0);
            }
            if (v32 <= 0) {
                v28 += 0xE8;
            } else {
                v40 = i32(v28 + 0xD8);
                v28 += 0xE8;
                if (v40 > 0) {
                    r45 = to_float(v32) / to_float(v40);
                    if (r45 < r25) {
                        r25 = r45;
                        v22 = v26;
                    }
                }
            }
            ++v26;
        }
        v47 = i32(v28 + 0xB0);
L1F7E4C:
        if (v47 <= 0) {
            ++v26;
        } else {
            v49 = i32(v28 + 0xD8);
            if (v49 <= 0) {
                ++v26;
            } else {
                r54 = to_float(v47) / to_float(v49);
                if (!(r54 < r25)) {
                    ++v26;
                } else {
                    r25 = r54;
                    v22 = v26;
                    ++v26;
                }
            }
        }
        v28 += 0xE8;
        if (v26 >= v21) goto L1F7FF0;
L1F7EA8:
        for (;;) {
            v48 = i32(v28 + 0xB0);
            break;
        }
L1F7EAC:
        v57 = v28 + 0xE8;
        if (v48 > 0) {
            v58 = i32(v28 + 0xD8);
            if (v58 <= 0) {
                v57 = v28 + 0xE8;
            } else {
                r63 = to_float(v48) / to_float(v58);
                v57 = v28 + 0xE8;
                if (r63 < r25) {
                    r25 = r63;
                    v22 = v26;
                }
            }
        }
        v65 = i32(v57 + 0xB0);
        v66 = v26 + 1;
        if (v65 > 0) {
            v67 = i32(v57 + 0xD8);
            if (v67 <= 0) {
                v74 = v28 + 0x1D0;
                goto L1F7F44;
            }
            r72 = to_float(v65) / to_float(v67);
            v74 = v28 + 0x1D0;
            if (!(r72 < r25)) goto L1F7F44;
            v22 = v66;
            r25 = r72;
        }
        v74 = v28 + 0x1D0;
L1F7F44:
        v75 = i32(v74 + 0xB0);
        v76 = v26 + 2;
        if (v75 > 0) {
            v77 = i32(v74 + 0xD8);
            if (v77 <= 0) {
                v84 = v28 + 0x2B8;
                goto L1F7F94;
            }
            r82 = to_float(v75) / to_float(v77);
            v84 = v28 + 0x2B8;
            if (!(r82 < r25)) goto L1F7F94;
            v22 = v76;
            r25 = r82;
        }
        v84 = v28 + 0x2B8;
L1F7F94:
        v85 = i32(v84 + 0xB0);
        v86 = v26 + 3;
        if (v85 > 0) {
            v87 = i32(v84 + 0xD8);
            if (v87 <= 0) {
                v26 += 4;
                goto L1F7FE4;
            }
            r92 = to_float(v85) / to_float(v87);
            if (!(r92 < r25)) {
                v26 += 4;
                goto L1F7FE4;
            }
            v22 = v86;
            r25 = r92;
        }
        v26 += 4;
L1F7FE4:
        v28 += 0x3A0;
        if (v26 < v21) goto L1F7EA8;
L1F7FF0:
        v19 = 0xE8;
        if (v22 >= 0) {
            v99 = i32(v22 * v19 + self + 0x10);
            v19 = -1;
            if (v99 != 0) {
                v101 = 0x3CFDA8;
                i32(frame.sp + 0x34) = v19;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v106 = i32(0x3CFDA8);
                for (;;) {
                    if (v106 == 0xC) {
                        v107 = v101;
                        break;
                    }
                    v109 = v101 + 0x50;
                    if (i32(v101 + 0x50) == 0xC) {
                        v107 = v109;
                        break;
                    }
                    v101 += 0xA0;
                    if (v101 >= 0x3D14C8) {
                        v107 = 0x3CFDA8;
                        call(f_00331DF0, 0x1F807C, 0x403010 /* "get_award_type: type %d not found!" */, 0xC, 0x3D14C8);
                        break;
                    }
                    v106 = i32(v101);
                }
                call(f_003A7C70, 0x1F808C, frame.sp, v107 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                i8(frame.sp + 0x19) = 0;
                i32(frame.sp + 0x34) = i32(v107 + 0x4C);
                i32(frame.sp + 0x38) = i32(v107);
                v133 = i32(frame.sp + 0x34);
                v19 = i32(v22 * 0xE8 + self + 0xC) * 0x84;
                v136 = v19 + b;
                if (v133 >= 0) {
                    v137 = i32(v136 + 0x78);
                    v138 = 0;
                    v139 = v137;
                    if (v137 > 0) {
                        v143 = v138 < 2;
                        if (v133 < i32(v136 + 0x34)) goto L1F811C;
                        v144 = v137;
                        v145 = v136 + 0x34;
                        ++v138;
                        for (;;) {
                            v145 += 0x3C;
                            if (v138 >= v144 || i32(frame.sp + 0x34) < i32(v145)) break;
                            ++v138;
                        }
                    }
                    v143 = v138 < 2;
L1F811C:
                    v19 = 2;
                    if (v143 != 0) {
                        if (v139 == v19) {
                            v137 = 1;
                            i32(v136 + 0x78) = 1;
                        }
                        v159 = v138 * 0x3C + v136;
                        call(f_003A5ECC, 0x1F8158, v159 + 0x3C, v159, (v137 - v138) * 0x3C);
                        v167 = u64(frame.sp + 8);
                        v168 = u64(frame.sp + 0x10);
                        v169 = u64(frame.sp + 0x18);
                        u64(v159) = u64(frame.sp);
                        u64(v159 + 8) = v167;
                        u64(v159 + 0x10) = v168;
                        u64(v159 + 0x18) = v169;
                        v171 = u64(frame.sp + 0x28);
                        v172 = u64(frame.sp + 0x30);
                        v173 = i32(frame.sp + 0x38);
                        u64(v159 + 0x20) = u64(frame.sp + 0x20);
                        u64(v159 + 0x28) = v171;
                        u64(v159 + 0x30) = v172;
                        i32(v159 + 0x38) = v173;
                        v19 = i32(v136 + 0x78) + 1;
                        i32(v136 + 0x78) = v19;
                    }
                }
            }
        }
    }
    return ret(v19);
}
DECOMP_PORT(001F7D10, 0)

static void decomp_001F8200(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v132;
    int32_t v11;
    int32_t v12;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v143;
    int32_t v20;
    int32_t v148;
    int32_t v22;
    int32_t v154;
    int32_t v155;
    int32_t v28;
    int32_t v156;
    int32_t v157;
    int32_t v161;
    int32_t v162;
    int32_t v163;
    int32_t v177;
    int32_t v50;
    uint64_t v185;
    int32_t v58;
    uint64_t v186;
    uint64_t v187;
    uint64_t v189;
    uint64_t v190;
    int32_t v191;
    int32_t v66;
    int32_t v78;
    int32_t v82;
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v93;
    int32_t v95;
    int32_t v99;
    int32_t v100;
    int32_t v101;
    int32_t v105;
    int32_t v106;
    int32_t v114;
    int32_t v115;
    int32_t v121;
    int32_t v122;
    int32_t v126;
    int32_t v127;
    v11 = i32(self);
    v12 = v11 & 0x200;
    if (v12 != 0) {
        v15 = i32(self + 0x1228);
        v16 = -1;
        v17 = 0;
        if (v15 <= 0) {
            v12 = 0xE8;
        } else {
            v20 = v15 & 3;
            v22 = self + 0xE0;
            if (v15 > 0) {
                if (v20 == 0) goto L1F82E0;
                if (v20 >= 2) {
                    if (v20 < 3) {
                        v28 = v16 * 0xE8;
                        if (v16 < 0) goto L1F82A0;
                    } else {
                        v16 = 0;
                        v22 += 0xE8;
                        ++v17;
                        v28 = 0;
                    }
                    if (i32(v28 + self + 0xE0) >= i32(v22)) {
                        v22 += 0xE8;
                        goto L1F82A8;
                    }
L1F82A0:
                    v16 = v17;
                    v22 += 0xE8;
L1F82A8:
                    ++v17;
                }
            }
            if (v16 >= 0 && i32(v16 * 0xE8 + self + 0xE0) >= i32(v22)) {
                ++v17;
            } else {
                v16 = v17;
                ++v17;
            }
            v22 += 0xE8;
            if (v17 >= v15) goto L1F838C;
L1F82E0:
            for (;;) {
                if (v16 < 0 || i32(v16 * 0xE8 + self + 0xE0) < i32(v22)) v16 = v17;
                v50 = v17 + 1;
                if (v16 < 0 || i32(v16 * 0xE8 + self + 0xE0) < i32(v22 + 0xE8)) v16 = v50;
                v58 = v17 + 2;
                if (v16 < 0 || i32(v16 * 0xE8 + self + 0xE0) < i32(v22 + 0x1D0)) v16 = v58;
                v66 = v17 + 3;
                if (v16 >= 0 && i32(v16 * 0xE8 + self + 0xE0) >= i32(v22 + 0x2B8)) {
                    v17 += 4;
                } else {
                    v16 = v66;
                    v17 += 4;
                }
                v22 += 0x3A0;
                if (v17 >= v15) break;
            }
L1F838C:
            v12 = 0xE8;
            if (v16 >= 0) {
                v78 = self + v16 * v12;
                v12 = v78;
                if (i32(v78 + 0x10) != 0) {
                    v82 = i32(v12 + 0xE0);
                    i32(frame.sp + 0x34) = -1;
                    i8(frame.sp) = 0;
                    i8(frame.sp + 0x19) = 0;
                    if ((v11 & 0x100) == 0) {
                        if (v82 < 5) {
                            if (v82 < 4) {
                                if (v82 < 3) {
                                    v12 = 0xE8;
                                    return ret(v12);
                                }
                                v89 = frame.sp;
                                v126 = 0x3CFDA8;
                                v91 = 0x15;
                                v127 = 0x3CFDA8;
                                for (;;) {
                                    v95 = v127;
                                    if (i32(v126) == v91) goto L1F8574;
                                    v95 = v127 + 0x50;
                                    if (i32(v126 + 0x50) == v91) goto L1F8574;
                                    v126 += 0xA0;
                                    v127 += 0xA0;
                                    if (v126 >= 0x3D14C8) {
                                        v99 = 0x15;
                                        break;
                                    }
                                }
                            } else {
                                v89 = frame.sp;
                                v121 = 0x3CFDA8;
                                v91 = 0x14;
                                v122 = 0x3CFDA8;
                                for (;;) {
                                    v95 = v122;
                                    if (i32(v121) == v91) goto L1F8574;
                                    v95 = v122 + 0x50;
                                    if (i32(v121 + 0x50) == v91) goto L1F8574;
                                    v121 += 0xA0;
                                    v122 += 0xA0;
                                    if (v121 >= 0x3D14C8) {
                                        v99 = 0x14;
                                        break;
                                    }
                                }
                            }
                        } else {
                            v89 = frame.sp;
                            v114 = 0x3CFDA8;
                            v91 = 4;
                            v115 = 0x3CFDA8;
                            for (;;) {
                                v95 = v115;
                                if (i32(v114) == v91) goto L1F8574;
                                v95 = v115 + 0x50;
                                if (i32(v114 + 0x50) == v91) goto L1F8574;
                                v114 += 0xA0;
                                v115 += 0xA0;
                                if (v114 >= 0x3D14C8) {
                                    v99 = 4;
                                    break;
                                }
                            }
                        }
                    } else {
                        if (v82 < 5) {
                            if (v82 < 3) {
                                v89 = frame.sp;
                                if (v82 <= 0) {
                                    v12 = 0xE8;
                                    return ret(v12);
                                }
                                v105 = 0x3CFDA8;
                                v91 = 0x13;
                                v106 = 0x3CFDA8;
                                for (;;) {
                                    v95 = v106;
                                    if (i32(v105) == v91) goto L1F8574;
                                    v95 = v106 + 0x50;
                                    if (i32(v105 + 0x50) == v91) goto L1F8574;
                                    v105 += 0xA0;
                                    v106 += 0xA0;
                                    if (v105 >= 0x3D14C8) {
                                        v99 = 0x13;
                                        break;
                                    }
                                }
                            } else {
                                v89 = frame.sp;
                                v100 = 0x3CFDA8;
                                v91 = 0x10;
                                v101 = 0x3CFDA8;
                                for (;;) {
                                    v95 = v101;
                                    if (i32(v100) == v91) goto L1F8574;
                                    v95 = v101 + 0x50;
                                    if (i32(v100 + 0x50) == v91) goto L1F8574;
                                    v100 += 0xA0;
                                    v101 += 0xA0;
                                    if (v100 >= 0x3D14C8) {
                                        v99 = 0x10;
                                        break;
                                    }
                                }
                            }
                        } else {
                            v89 = frame.sp;
                            v90 = 0x3CFDA8;
                            v91 = 8;
                            v93 = 0x3CFDA8;
                            for (;;) {
                                v95 = v93;
                                if (i32(v90) == v91) goto L1F8574;
                                v95 += 0x50;
                                if (i32(v90 + 0x50) == v91) goto L1F8574;
                                v90 += 0xA0;
                                v93 += 0xA0;
                                if (v90 >= 0x3D14C8) {
                                    v99 = 8;
                                    break;
                                }
                            }
                        }
                    }
                    v132 = 0x3CFDA8;
                    call(f_00331DF0, 0x1F85DC, 0x403010 /* "get_award_type: type %d not found!" */, v99, v91, 0x3D14C8, 0xE8, v15, v11, self + 0xE0);
                    goto L1F85DC;
L1F8574:
                    v132 = v95;
L1F85DC:
                    call(f_003A7C70, 0x1F85EC, v89, v132 + 8, 0x19);
                    i8(v89 + 0x18) = 0;
                    i8(v89 + 0x19) = 0;
                    v143 = i32(v132);
                    i32(v89 + 0x34) = i32(v132 + 0x4C);
                    i32(v89 + 0x38) = v143;
                    v148 = i32(frame.sp + 0x34);
                    v12 = i32(v16 * 0xE8 + self + 0xC) * 0x84;
                    v154 = v12 + b;
                    if (v148 >= 0) {
                        v155 = i32(v154 + 0x78);
                        v156 = 0;
                        v157 = v155;
                        if (v155 > 0) {
                            v161 = v156 < 2;
                            if (v148 < i32(v154 + 0x34)) goto L1F868C;
                            v162 = v155;
                            v163 = v154 + 0x34;
                            ++v156;
                            for (;;) {
                                v163 += 0x3C;
                                if (v156 >= v162 || i32(frame.sp + 0x34) < i32(v163)) break;
                                ++v156;
                            }
                        }
                        v161 = v156 < 2;
L1F868C:
                        v12 = 2;
                        if (v161 != 0) {
                            if (v157 == v12) {
                                v155 = 1;
                                i32(v154 + 0x78) = 1;
                            }
                            v177 = v156 * 0x3C + v154;
                            call(f_003A5ECC, 0x1F86C8, v177 + 0x3C, v177, (v155 - v156) * 0x3C);
                            v185 = u64(frame.sp + 8);
                            v186 = u64(frame.sp + 0x10);
                            v187 = u64(frame.sp + 0x18);
                            u64(v177) = u64(frame.sp);
                            u64(v177 + 8) = v185;
                            u64(v177 + 0x10) = v186;
                            u64(v177 + 0x18) = v187;
                            v189 = u64(frame.sp + 0x28);
                            v190 = u64(frame.sp + 0x30);
                            v191 = i32(frame.sp + 0x38);
                            u64(v177 + 0x20) = u64(frame.sp + 0x20);
                            u64(v177 + 0x28) = v189;
                            u64(v177 + 0x30) = v190;
                            i32(v177 + 0x38) = v191;
                            v12 = i32(v154 + 0x78) + 1;
                            i32(v154 + 0x78) = v12;
                        }
                    }
                }
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(001F8200, 0)

static void decomp_001F8770(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v128;
    int32_t v129;
    int32_t v133;
    int32_t v134;
    int32_t v135;
    int32_t v9;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v18;
    int32_t v20;
    int32_t v149;
    int32_t v26;
    uint64_t v157;
    uint64_t v158;
    uint64_t v159;
    uint64_t v161;
    uint64_t v162;
    int32_t v163;
    int32_t v47;
    int32_t v55;
    int32_t v63;
    int32_t v91;
    int32_t v96;
    int32_t v97;
    int32_t v99;
    int32_t v123;
    int32_t v126;
    int32_t v127;
    v9 = -1;
    v14 = i32(self + 0x1228);
    v15 = 0;
    if (v14 > 0) {
        v16 = v14;
        v18 = v16 & 3;
        v20 = self + 0x7C;
        if (v16 > 0) {
            if (v18 == 0) goto L1F8848;
            if (v18 >= 2) {
                if (v18 < 3) {
                    v26 = v9 * 0xE8;
                    if (v9 < 0) goto L1F8804;
                } else {
                    v9 = 0;
                    v20 += 0xE8;
                    ++v15;
                    v26 = 0;
                }
                if (i32(v26 + self + 0x7C) >= i32(v20)) {
                    v20 += 0xE8;
                    goto L1F880C;
                }
L1F8804:
                v9 = v15;
                v20 += 0xE8;
L1F880C:
                ++v15;
            }
        }
        if (v9 >= 0 && i32(v9 * 0xE8 + self + 0x7C) >= i32(v20)) {
            ++v15;
        } else {
            v9 = v15;
            ++v15;
        }
        v14 = v15 < v16;
        v20 += 0xE8;
        if (v14 == 0) goto L1F88F4;
L1F8848:
        for (;;) {
            if (v9 < 0 || i32(v9 * 0xE8 + self + 0x7C) < i32(v20)) v9 = v15;
            v47 = v15 + 1;
            if (v9 < 0 || i32(v9 * 0xE8 + self + 0x7C) < i32(v20 + 0xE8)) v9 = v47;
            v55 = v15 + 2;
            if (v9 < 0 || i32(v9 * 0xE8 + self + 0x7C) < i32(v20 + 0x1D0)) v9 = v55;
            v63 = v15 + 3;
            if (v9 >= 0 && i32(v9 * 0xE8 + self + 0x7C) >= i32(v20 + 0x2B8)) {
                v15 += 4;
            } else {
                v9 = v63;
                v15 += 4;
            }
            v14 = v15 < v16;
            v20 += 0x3A0;
            if (v14 == 0) break;
        }
L1F88F4:
        if (v9 >= 0) {
            v14 = v15 * 0xE8 + self;
            if (!(to_float(i32(v14 + 0x7C)) * 0.016683351f < 3.0f)) {
                v14 = -1;
                if (i32(v9 * 0xE8 + self + 0x10) != 0) {
                    v91 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v14;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v96 = i32(0x3CFDA8);
                    for (;;) {
                        if (v96 == 0x3E) {
                            v97 = v91;
                            break;
                        }
                        v99 = v91 + 0x50;
                        if (i32(v91 + 0x50) == 0x3E) {
                            v97 = v99;
                            break;
                        }
                        v91 += 0xA0;
                        if (v91 >= 0x3D14C8) {
                            v97 = 0x3CFDA8;
                            call(f_00331DF0, 0x1F89B4, 0x403010 /* "get_award_type: type %d not found!" */, 0x3E, 0x3D14C8);
                            break;
                        }
                        v96 = i32(v91);
                    }
                    call(f_003A7C70, 0x1F89C4, frame.sp, v97 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    i32(frame.sp + 0x34) = i32(v97 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v97);
                    v123 = i32(frame.sp + 0x34);
                    v14 = i32(v9 * 0xE8 + self + 0xC) * 0x84;
                    v126 = v14 + b;
                    if (v123 >= 0) {
                        v127 = i32(v126 + 0x78);
                        v128 = 0;
                        v129 = v127;
                        if (v127 > 0) {
                            v133 = v128 < 2;
                            if (v123 < i32(v126 + 0x34)) goto L1F8A54;
                            v134 = v127;
                            v135 = v126 + 0x34;
                            ++v128;
                            for (;;) {
                                v135 += 0x3C;
                                if (v128 >= v134 || i32(frame.sp + 0x34) < i32(v135)) break;
                                ++v128;
                            }
                        }
                        v133 = v128 < 2;
L1F8A54:
                        v14 = 2;
                        if (v133 != 0) {
                            if (v129 == v14) {
                                v127 = 1;
                                i32(v126 + 0x78) = 1;
                            }
                            v149 = v128 * 0x3C + v126;
                            call(f_003A5ECC, 0x1F8A90, v149 + 0x3C, v149, (v127 - v128) * 0x3C);
                            v157 = u64(frame.sp + 8);
                            v158 = u64(frame.sp + 0x10);
                            v159 = u64(frame.sp + 0x18);
                            u64(v149) = u64(frame.sp);
                            u64(v149 + 8) = v157;
                            u64(v149 + 0x10) = v158;
                            u64(v149 + 0x18) = v159;
                            v161 = u64(frame.sp + 0x28);
                            v162 = u64(frame.sp + 0x30);
                            v163 = i32(frame.sp + 0x38);
                            u64(v149 + 0x20) = u64(frame.sp + 0x20);
                            u64(v149 + 0x28) = v161;
                            u64(v149 + 0x30) = v162;
                            i32(v149 + 0x38) = v163;
                            v14 = i32(v126 + 0x78) + 1;
                            i32(v126 + 0x78) = v14;
                        }
                    }
                }
            }
        }
    }
    return ret(v14);
}
DECOMP_PORT(001F8770, 0)

static void decomp_001F8B38(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9;
    int32_t v141;
    int32_t v14;
    int32_t v15;
    int32_t v18;
    int32_t v20;
    uint64_t v149;
    uint64_t v150;
    uint64_t v151;
    uint64_t v153;
    int32_t v26;
    uint64_t v154;
    int32_t v155;
    int32_t v48;
    int32_t v56;
    int32_t v64;
    int32_t v73;
    int32_t v77;
    int32_t v83;
    int32_t v88;
    int32_t v89;
    int32_t v91;
    int32_t v115;
    int32_t v118;
    int32_t v119;
    int32_t v120;
    int32_t v121;
    int32_t v125;
    int32_t v126;
    int32_t v127;
    v9 = -1;
    v14 = i32(self + 0x1228);
    v15 = 0;
    if (v14 <= 0) {
        v73 = 0xE8;
    } else {
        v18 = v14 & 3;
        v20 = self + 0x80;
        if (v14 > 0) {
            if (v18 == 0) goto L1F8C10;
            if (v18 >= 2) {
                if (v18 < 3) {
                    v26 = v9 * 0xE8;
                    if (v9 < 0) goto L1F8BCC;
                } else {
                    v9 = 0;
                    v20 += 0xE8;
                    ++v15;
                    v26 = 0;
                }
                if (i32(v26 + self + 0x80) >= i32(v20)) {
                    v20 += 0xE8;
                    goto L1F8BD4;
                }
L1F8BCC:
                v9 = v15;
                v20 += 0xE8;
L1F8BD4:
                ++v15;
            }
        }
        if (v9 >= 0 && i32(v9 * 0xE8 + self + 0x80) >= i32(v20)) {
            ++v15;
        } else {
            v9 = v15;
            ++v15;
        }
        v20 += 0xE8;
        if (v15 >= v14) goto L1F8CBC;
L1F8C10:
        for (;;) {
            if (v9 < 0 || i32(v9 * 0xE8 + self + 0x80) < i32(v20)) v9 = v15;
            v48 = v15 + 1;
            if (v9 < 0 || i32(v9 * 0xE8 + self + 0x80) < i32(v20 + 0xE8)) v9 = v48;
            v56 = v15 + 2;
            if (v9 < 0 || i32(v9 * 0xE8 + self + 0x80) < i32(v20 + 0x1D0)) v9 = v56;
            v64 = v15 + 3;
            if (v9 >= 0 && i32(v9 * 0xE8 + self + 0x80) >= i32(v20 + 0x2B8)) {
                v15 += 4;
            } else {
                v9 = v64;
                v15 += 4;
            }
            v20 += 0x3A0;
            if (v15 >= v14) break;
        }
L1F8CBC:
        v73 = 0xE8;
        if (v9 >= 0) {
            v77 = self + v9 * v73;
            v73 = i32(v77 + 0x80) < 3;
            if (v73 == 0) {
                v73 = -1;
                if (i32(v77 + 0x10) != 0) {
                    v83 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v73;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v88 = i32(0x3CFDA8);
                    for (;;) {
                        if (v88 == 0x3F) {
                            v89 = v83;
                            break;
                        }
                        v91 = v83 + 0x50;
                        if (i32(v83 + 0x50) == 0x3F) {
                            v89 = v91;
                            break;
                        }
                        v83 += 0xA0;
                        if (v83 >= 0x3D14C8) {
                            v89 = 0x3CFDA8;
                            call(f_00331DF0, 0x1F8D5C, 0x403010 /* "get_award_type: type %d not found!" */, 0x3F, 0x3D14C8);
                            break;
                        }
                        v88 = i32(v83);
                    }
                    call(f_003A7C70, 0x1F8D6C, frame.sp, v89 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    i32(frame.sp + 0x34) = i32(v89 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v89);
                    v115 = i32(frame.sp + 0x34);
                    v73 = i32(v9 * 0xE8 + self + 0xC) * 0x84;
                    v118 = v73 + b;
                    if (v115 >= 0) {
                        v119 = i32(v118 + 0x78);
                        v120 = 0;
                        v121 = v119;
                        if (v119 > 0) {
                            v125 = v120 < 2;
                            if (v115 < i32(v118 + 0x34)) goto L1F8DFC;
                            v126 = v119;
                            v127 = v118 + 0x34;
                            ++v120;
                            for (;;) {
                                v127 += 0x3C;
                                if (v120 >= v126 || i32(frame.sp + 0x34) < i32(v127)) break;
                                ++v120;
                            }
                        }
                        v125 = v120 < 2;
L1F8DFC:
                        v73 = 2;
                        if (v125 != 0) {
                            if (v121 == v73) {
                                v119 = 1;
                                i32(v118 + 0x78) = 1;
                            }
                            v141 = v120 * 0x3C + v118;
                            call(f_003A5ECC, 0x1F8E38, v141 + 0x3C, v141, (v119 - v120) * 0x3C);
                            v149 = u64(frame.sp + 8);
                            v150 = u64(frame.sp + 0x10);
                            v151 = u64(frame.sp + 0x18);
                            u64(v141) = u64(frame.sp);
                            u64(v141 + 8) = v149;
                            u64(v141 + 0x10) = v150;
                            u64(v141 + 0x18) = v151;
                            v153 = u64(frame.sp + 0x28);
                            v154 = u64(frame.sp + 0x30);
                            v155 = i32(frame.sp + 0x38);
                            u64(v141 + 0x20) = u64(frame.sp + 0x20);
                            u64(v141 + 0x28) = v153;
                            u64(v141 + 0x30) = v154;
                            i32(v141 + 0x38) = v155;
                            v73 = i32(v118 + 0x78) + 1;
                            i32(v118 + 0x78) = v73;
                        }
                    }
                }
            }
        }
    }
    return ret(v73);
}
DECOMP_PORT(001F8B38, 0)

static void decomp_001F8EE0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v256;
    int32_t v257;
    Num r133;
    int32_t v13;
    int32_t v18;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v149;
    Num r154;
    Num r157;
    int32_t v159;
    Num r39;
    int32_t v168;
    int32_t v174;
    int32_t v175;
    int32_t v177;
    Num r58;
    int32_t v196;
    int32_t v200;
    Num r202;
    Num r76;
    uint64_t v204;
    int32_t v84;
    int32_t v216;
    int32_t v220;
    int32_t v221;
    int32_t v222;
    Num r95;
    int32_t v223;
    int32_t v227;
    int32_t v228;
    int32_t v229;
    int32_t v103;
    Num r114;
    int32_t v243;
    int32_t v122;
    uint64_t v251;
    uint64_t v252;
    uint64_t v253;
    uint64_t v255;
    v13 = i32(self);
    if ((v13 & 0x100) == 0) {
        v18 = 0x8000217;
        if (v13 != 0x8000217) return ret(v18);
    }
    v18 = i32(self + 0x1228);
    v20 = -1;
    v21 = -1;
    v22 = 0;
    if (v18 > 0) {
        v23 = v18;
        v24 = v23 & 3;
        if (v23 > 0) {
            if (v24 == 0) goto L1F9048;
            if (v24 >= 2) {
                if (v24 < 3) {
                    if (v20 < 0) goto L1F8FA0;
                } else {
                    v20 = 0;
                    ++v22;
                }
                r39 = f32(self + v22 * 0xE8 + 0xB0);
                if (!(f32(v20 * 0xE8 + self + 0xB0) < r39)) {
                    if (v21 >= 0 && !(f32(v21 * 0xE8 + self + 0xB0) < r39)) {
                        ++v22;
                        goto L1F8FD4;
                    }
                    v21 = v22;
                    goto L1F8FD0;
                }
L1F8FA0:
                v21 = v20;
                v20 = v22;
L1F8FD0:
                ++v22;
            }
        }
L1F8FD4:
        if (v20 >= 0) {
            r58 = f32(self + v22 * 0xE8 + 0xB0);
            if (!(f32(v20 * 0xE8 + self + 0xB0) < r58)) {
                if (v21 >= 0 && !(f32(v21 * 0xE8 + self + 0xB0) < r58)) {
                    ++v22;
                    goto L1F903C;
                }
                v21 = v22;
                goto L1F9038;
            }
        }
        v21 = v20;
        v20 = v22;
L1F9038:
        ++v22;
L1F903C:
        v18 = v22 < v23;
        if (v18 == 0) goto L1F91F4;
L1F9048:
        for (;;) {
            if (v20 >= 0) {
                r76 = f32(self + v22 * 0xE8 + 0xB0);
                if (!(f32(v20 * 0xE8 + self + 0xB0) < r76)) {
                    if (v21 >= 0 && !(f32(v21 * 0xE8 + self + 0xB0) < r76)) goto L1F90AC;
                    v21 = v22;
                    goto L1F90AC;
                }
            }
            v21 = v20;
            v20 = v22;
L1F90AC:
            v84 = v22 + 1;
            if (v20 >= 0) {
                r95 = f32(self + v84 * 0xE8 + 0xB0);
                if (!(f32(v20 * 0xE8 + self + 0xB0) < r95)) {
                    if (v21 >= 0 && !(f32(v21 * 0xE8 + self + 0xB0) < r95)) goto L1F9114;
                    v21 = v84;
                    goto L1F9114;
                }
            }
            v21 = v20;
            v20 = v84;
L1F9114:
            v103 = v22 + 2;
            if (v20 >= 0) {
                r114 = f32(self + v103 * 0xE8 + 0xB0);
                if (!(f32(v20 * 0xE8 + self + 0xB0) < r114)) {
                    if (v21 >= 0 && !(f32(v21 * 0xE8 + self + 0xB0) < r114)) goto L1F917C;
                    v21 = v103;
                    goto L1F917C;
                }
            }
            v21 = v20;
            v20 = v103;
L1F917C:
            v122 = v22 + 3;
            if (v20 >= 0) {
                r133 = f32(self + v122 * 0xE8 + 0xB0);
                if (!(f32(v20 * 0xE8 + self + 0xB0) < r133)) {
                    if (v21 >= 0 && !(f32(v21 * 0xE8 + self + 0xB0) < r133)) {
                        v22 += 4;
                        goto L1F91E8;
                    }
                    v21 = v122;
                    goto L1F91E4;
                }
            }
            v21 = v20;
            v20 = v122;
L1F91E4:
            v22 += 4;
L1F91E8:
            v18 = v22 < v23;
            if (v18 == 0) break;
        }
L1F91F4:
        if (v20 >= 0 && v21 >= 0) {
            v149 = v20 * 0xE8;
            r154 = f32(v21 * 0xE8 + self + 0xB0);
            v18 = self + v149 + 0xB0;
            r157 = f32(v18);
            if (!(abs(r154) <= 1.1920929e-07f)) {
                if (r157 / r154 <= 1.2f) return ret(v18);
                v159 = self + v149;
            } else {
                v159 = self + v149;
            }
            v18 = -1;
            if (i32(v159 + 0x10) != 0) {
                v168 = 0x3CFDA8;
                i32(frame.sp + 0x34) = v18;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v174 = i32(0x3CFDA8);
                for (;;) {
                    if (v174 == 0x23) {
                        v175 = v168;
                        break;
                    }
                    v177 = v168 + 0x50;
                    if (i32(v168 + 0x50) == 0x23) {
                        v175 = v177;
                        break;
                    }
                    v168 += 0xA0;
                    if (v168 >= 0x3D14C8) {
                        v175 = 0x3CFDA8;
                        call(f_00331DF0, 0x1F92EC, 0x403010 /* "get_award_type: type %d not found!" */, 0x23, 0x3D14C8, v22, v21, v23, 0xE8);
                        break;
                    }
                    v174 = i32(v168);
                }
                call(f_003A7C70, 0x1F9300, frame.sp, v175 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                v196 = v20 * 0xE8;
                i8(frame.sp + 0x19) = 0;
                v200 = i32(v175);
                i32(frame.sp + 0x34) = i32(v175 + 0x4C);
                r202 = f32(self + v196 + 0xB0);
                i32(frame.sp + 0x38) = v200;
                v204 = call_wide(f_003A3CC8, 0x1F933C, Num(r202 * 2.25f));
                call(f_003A7068, 0x1F934C, frame.sp + 0x19, 0x403700 /* "%.3f mph" */, v204);
                v18 = i32(self + v196 + 0xC);
                v216 = i32(frame.sp + 0x34);
                v220 = v18 * 0x84 + b;
                if (v216 >= 0) {
                    v221 = i32(v220 + 0x78);
                    v222 = 0;
                    v223 = v221;
                    if (v221 > 0) {
                        v227 = v222 < 2;
                        if (v216 < i32(v220 + 0x34)) goto L1F93BC;
                        v228 = v221;
                        v229 = v220 + 0x34;
                        ++v222;
                        for (;;) {
                            v229 += 0x3C;
                            if (v222 >= v228 || i32(frame.sp + 0x34) < i32(v229)) break;
                            ++v222;
                        }
                    }
                    v227 = v222 < 2;
L1F93BC:
                    v18 = 2;
                    if (v227 != 0) {
                        if (v223 == v18) {
                            v221 = 1;
                            i32(v220 + 0x78) = 1;
                        }
                        v243 = v222 * 0x3C + v220;
                        call(f_003A5ECC, 0x1F93F8, v243 + 0x3C, v243, (v221 - v222) * 0x3C);
                        v251 = u64(frame.sp + 8);
                        v252 = u64(frame.sp + 0x10);
                        v253 = u64(frame.sp + 0x18);
                        u64(v243) = u64(frame.sp);
                        u64(v243 + 8) = v251;
                        u64(v243 + 0x10) = v252;
                        u64(v243 + 0x18) = v253;
                        v255 = u64(frame.sp + 0x28);
                        v256 = u64(frame.sp + 0x30);
                        v257 = i32(frame.sp + 0x38);
                        u64(v243 + 0x20) = u64(frame.sp + 0x20);
                        u64(v243 + 0x28) = v255;
                        u64(v243 + 0x30) = v256;
                        i32(v243 + 0x38) = v257;
                        v18 = i32(v220 + 0x78) + 1;
                        i32(v220 + 0x78) = v18;
                    }
                }
            }
        }
    }
    return ret(v18);
}
DECOMP_PORT(001F8EE0, 0)

static void decomp_001F94B0(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v256;
    int32_t v257;
    Num r133;
    int32_t v13;
    int32_t v18;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v149;
    Num r154;
    Num r157;
    int32_t v159;
    Num r39;
    int32_t v168;
    int32_t v174;
    int32_t v175;
    int32_t v177;
    Num r58;
    int32_t v196;
    int32_t v200;
    Num r202;
    Num r76;
    uint64_t v204;
    int32_t v84;
    int32_t v216;
    int32_t v220;
    int32_t v221;
    int32_t v222;
    Num r95;
    int32_t v223;
    int32_t v227;
    int32_t v228;
    int32_t v229;
    int32_t v103;
    Num r114;
    int32_t v243;
    int32_t v122;
    uint64_t v251;
    uint64_t v252;
    uint64_t v253;
    uint64_t v255;
    v13 = i32(self);
    if ((v13 & 0x100) == 0) {
        v18 = 0x8000217;
        if (v13 != 0x8000217) return ret(v18);
    }
    v18 = i32(self + 0x1228);
    v20 = -1;
    v21 = -1;
    v22 = 0;
    if (v18 > 0) {
        v23 = v18;
        v24 = v23 & 3;
        if (v23 > 0) {
            if (v24 == 0) goto L1F9618;
            if (v24 >= 2) {
                if (v24 < 3) {
                    if (v20 < 0) goto L1F9570;
                } else {
                    v20 = 0;
                    ++v22;
                }
                r39 = f32(self + v22 * 0xE8 + 0xB0);
                if (!(r39 < f32(v20 * 0xE8 + self + 0xB0))) {
                    if (v21 >= 0 && !(r39 < f32(v21 * 0xE8 + self + 0xB0))) {
                        ++v22;
                        goto L1F95A4;
                    }
                    v21 = v22;
                    goto L1F95A0;
                }
L1F9570:
                v21 = v20;
                v20 = v22;
L1F95A0:
                ++v22;
            }
        }
L1F95A4:
        if (v20 >= 0) {
            r58 = f32(self + v22 * 0xE8 + 0xB0);
            if (!(r58 < f32(v20 * 0xE8 + self + 0xB0))) {
                if (v21 >= 0 && !(r58 < f32(v21 * 0xE8 + self + 0xB0))) {
                    ++v22;
                    goto L1F960C;
                }
                v21 = v22;
                goto L1F9608;
            }
        }
        v21 = v20;
        v20 = v22;
L1F9608:
        ++v22;
L1F960C:
        v18 = v22 < v23;
        if (v18 == 0) goto L1F97C4;
L1F9618:
        for (;;) {
            if (v20 >= 0) {
                r76 = f32(self + v22 * 0xE8 + 0xB0);
                if (!(r76 < f32(v20 * 0xE8 + self + 0xB0))) {
                    if (v21 >= 0 && !(r76 < f32(v21 * 0xE8 + self + 0xB0))) goto L1F967C;
                    v21 = v22;
                    goto L1F967C;
                }
            }
            v21 = v20;
            v20 = v22;
L1F967C:
            v84 = v22 + 1;
            if (v20 >= 0) {
                r95 = f32(self + v84 * 0xE8 + 0xB0);
                if (!(r95 < f32(v20 * 0xE8 + self + 0xB0))) {
                    if (v21 >= 0 && !(r95 < f32(v21 * 0xE8 + self + 0xB0))) goto L1F96E4;
                    v21 = v84;
                    goto L1F96E4;
                }
            }
            v21 = v20;
            v20 = v84;
L1F96E4:
            v103 = v22 + 2;
            if (v20 >= 0) {
                r114 = f32(self + v103 * 0xE8 + 0xB0);
                if (!(r114 < f32(v20 * 0xE8 + self + 0xB0))) {
                    if (v21 >= 0 && !(r114 < f32(v21 * 0xE8 + self + 0xB0))) goto L1F974C;
                    v21 = v103;
                    goto L1F974C;
                }
            }
            v21 = v20;
            v20 = v103;
L1F974C:
            v122 = v22 + 3;
            if (v20 >= 0) {
                r133 = f32(self + v122 * 0xE8 + 0xB0);
                if (!(r133 < f32(v20 * 0xE8 + self + 0xB0))) {
                    if (v21 >= 0 && !(r133 < f32(v21 * 0xE8 + self + 0xB0))) {
                        v22 += 4;
                        goto L1F97B8;
                    }
                    v21 = v122;
                    goto L1F97B4;
                }
            }
            v21 = v20;
            v20 = v122;
L1F97B4:
            v22 += 4;
L1F97B8:
            v18 = v22 < v23;
            if (v18 == 0) break;
        }
L1F97C4:
        if (v20 >= 0 && v21 >= 0) {
            v149 = v20 * 0xE8;
            r154 = f32(v21 * 0xE8 + self + 0xB0);
            v18 = self + v149 + 0xB0;
            r157 = f32(v18);
            if (!(abs(r154) <= 1.1920929e-07f)) {
                if (r157 / r154 <= 0.8f) return ret(v18);
                v159 = self + v149;
            } else {
                v159 = self + v149;
            }
            v18 = -1;
            if (i32(v159 + 0x10) != 0) {
                v168 = 0x3CFDA8;
                i32(frame.sp + 0x34) = v18;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v174 = i32(0x3CFDA8);
                for (;;) {
                    if (v174 == 0x2D) {
                        v175 = v168;
                        break;
                    }
                    v177 = v168 + 0x50;
                    if (i32(v168 + 0x50) == 0x2D) {
                        v175 = v177;
                        break;
                    }
                    v168 += 0xA0;
                    if (v168 >= 0x3D14C8) {
                        v175 = 0x3CFDA8;
                        call(f_00331DF0, 0x1F98BC, 0x403010 /* "get_award_type: type %d not found!" */, 0x2D, 0x3D14C8, v22, v21, v23, 0xE8);
                        break;
                    }
                    v174 = i32(v168);
                }
                call(f_003A7C70, 0x1F98D0, frame.sp, v175 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                v196 = v20 * 0xE8;
                i8(frame.sp + 0x19) = 0;
                v200 = i32(v175);
                i32(frame.sp + 0x34) = i32(v175 + 0x4C);
                r202 = f32(self + v196 + 0xB0);
                i32(frame.sp + 0x38) = v200;
                v204 = call_wide(f_003A3CC8, 0x1F990C, Num(r202 * 2.25f));
                call(f_003A7068, 0x1F991C, frame.sp + 0x19, 0x403700 /* "%.3f mph" */, v204);
                v18 = i32(self + v196 + 0xC);
                v216 = i32(frame.sp + 0x34);
                v220 = v18 * 0x84 + b;
                if (v216 >= 0) {
                    v221 = i32(v220 + 0x78);
                    v222 = 0;
                    v223 = v221;
                    if (v221 > 0) {
                        v227 = v222 < 2;
                        if (v216 < i32(v220 + 0x34)) goto L1F998C;
                        v228 = v221;
                        v229 = v220 + 0x34;
                        ++v222;
                        for (;;) {
                            v229 += 0x3C;
                            if (v222 >= v228 || i32(frame.sp + 0x34) < i32(v229)) break;
                            ++v222;
                        }
                    }
                    v227 = v222 < 2;
L1F998C:
                    v18 = 2;
                    if (v227 != 0) {
                        if (v223 == v18) {
                            v221 = 1;
                            i32(v220 + 0x78) = 1;
                        }
                        v243 = v222 * 0x3C + v220;
                        call(f_003A5ECC, 0x1F99C8, v243 + 0x3C, v243, (v221 - v222) * 0x3C);
                        v251 = u64(frame.sp + 8);
                        v252 = u64(frame.sp + 0x10);
                        v253 = u64(frame.sp + 0x18);
                        u64(v243) = u64(frame.sp);
                        u64(v243 + 8) = v251;
                        u64(v243 + 0x10) = v252;
                        u64(v243 + 0x18) = v253;
                        v255 = u64(frame.sp + 0x28);
                        v256 = u64(frame.sp + 0x30);
                        v257 = i32(frame.sp + 0x38);
                        u64(v243 + 0x20) = u64(frame.sp + 0x20);
                        u64(v243 + 0x28) = v255;
                        u64(v243 + 0x30) = v256;
                        i32(v243 + 0x38) = v257;
                        v18 = i32(v220 + 0x78) + 1;
                        i32(v220 + 0x78) = v18;
                    }
                }
            }
        }
    }
    return ret(v18);
}
DECOMP_PORT(001F94B0, 0)

static void decomp_001F9A80(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v130;
    int32_t v131;
    int32_t v132;
    int32_t v11;
    int32_t v16;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v146;
    int32_t v23;
    int32_t v25;
    uint64_t v154;
    uint64_t v155;
    uint64_t v156;
    uint64_t v158;
    int32_t v31;
    uint64_t v159;
    int32_t v160;
    int32_t v53;
    int32_t v61;
    int32_t v69;
    int32_t v88;
    int32_t v93;
    int32_t v94;
    int32_t v96;
    int32_t v120;
    int32_t v123;
    int32_t v124;
    int32_t v125;
    int32_t v126;
    v11 = i32(self);
    if ((v11 & 0x100) == 0) {
        v16 = 0x8000217;
        if (v11 != 0x8000217) return ret(v16);
    }
    v16 = i32(self + 0x12D0);
    v18 = -1;
    if (v16 != 0) {
        v19 = i32(self + 0x1228);
        v20 = 0;
        if (v19 > 0) {
            v23 = v19 & 3;
            v25 = self + 0xB0;
            if (v19 > 0) {
                if (v23 == 0) goto L1F9B80;
                if (v23 >= 2) {
                    if (v23 < 3) {
                        v31 = v18 * 0xE8;
                        if (v18 < 0) goto L1F9B3C;
                    } else {
                        v18 = 0;
                        v25 += 0xE8;
                        ++v20;
                        v31 = 0;
                    }
                    if (!(f32(v31 + self + 0xB0) < f32(v25))) {
                        v25 += 0xE8;
                        goto L1F9B44;
                    }
L1F9B3C:
                    v18 = v20;
                    v25 += 0xE8;
L1F9B44:
                    ++v20;
                }
            }
            if (v18 >= 0 && !(f32(v18 * 0xE8 + self + 0xB0) < f32(v25))) {
                ++v20;
            } else {
                v18 = v20;
                ++v20;
            }
            v25 += 0xE8;
            if (v20 >= v19) goto L1F9C3C;
L1F9B80:
            for (;;) {
                if (v18 < 0) {
                    v18 = v20;
                } else if (f32(v18 * 0xE8 + self + 0xB0) < f32(v25)) v18 = v20;
                v53 = v20 + 1;
                if (v18 < 0 || f32(v18 * 0xE8 + self + 0xB0) < f32(v25 + 0xE8)) v18 = v53;
                v61 = v20 + 2;
                if (v18 < 0 || f32(v18 * 0xE8 + self + 0xB0) < f32(v25 + 0x1D0)) v18 = v61;
                v69 = v20 + 3;
                if (v18 >= 0 && !(f32(v18 * 0xE8 + self + 0xB0) < f32(v25 + 0x2B8))) {
                    v20 += 4;
                } else {
                    v18 = v69;
                    v20 += 4;
                }
                v25 += 0x3A0;
                if (v20 >= v19) break;
            }
        }
L1F9C3C:
        v16 = v18 * 4;
        if (v18 >= 0) {
            v16 = self + v16;
            if (i32(v16 + 0x1280) == 1) {
                v16 = -1;
                if (i32(v18 * 0xE8 + self + 0x10) != 0) {
                    v88 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v16;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v93 = i32(0x3CFDA8);
                    for (;;) {
                        if (v93 == 0x27) {
                            v94 = v88;
                            break;
                        }
                        v96 = v88 + 0x50;
                        if (i32(v88 + 0x50) == 0x27) {
                            v94 = v96;
                            break;
                        }
                        v88 += 0xA0;
                        if (v88 >= 0x3D14C8) {
                            v94 = 0x3CFDA8;
                            call(f_00331DF0, 0x1F9CDC, 0x403010 /* "get_award_type: type %d not found!" */, 0x27, 0x3D14C8, self);
                            break;
                        }
                        v93 = i32(v88);
                    }
                    call(f_003A7C70, 0x1F9CEC, frame.sp, v94 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    i32(frame.sp + 0x34) = i32(v94 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v94);
                    v120 = i32(frame.sp + 0x34);
                    v16 = i32(v18 * 0xE8 + self + 0xC) * 0x84;
                    v123 = v16 + b;
                    if (v120 >= 0) {
                        v124 = i32(v123 + 0x78);
                        v125 = 0;
                        v126 = v124;
                        if (v124 > 0) {
                            v130 = v125 < 2;
                            if (v120 < i32(v123 + 0x34)) goto L1F9D7C;
                            v131 = v124;
                            v132 = v123 + 0x34;
                            ++v125;
                            for (;;) {
                                v132 += 0x3C;
                                if (v125 >= v131 || i32(frame.sp + 0x34) < i32(v132)) break;
                                ++v125;
                            }
                        }
                        v130 = v125 < 2;
L1F9D7C:
                        v16 = 2;
                        if (v130 != 0) {
                            if (v126 == v16) {
                                v124 = 1;
                                i32(v123 + 0x78) = 1;
                            }
                            v146 = v125 * 0x3C + v123;
                            call(f_003A5ECC, 0x1F9DB8, v146 + 0x3C, v146, (v124 - v125) * 0x3C);
                            v154 = u64(frame.sp + 8);
                            v155 = u64(frame.sp + 0x10);
                            v156 = u64(frame.sp + 0x18);
                            u64(v146) = u64(frame.sp);
                            u64(v146 + 8) = v154;
                            u64(v146 + 0x10) = v155;
                            u64(v146 + 0x18) = v156;
                            v158 = u64(frame.sp + 0x28);
                            v159 = u64(frame.sp + 0x30);
                            v160 = i32(frame.sp + 0x38);
                            u64(v146 + 0x20) = u64(frame.sp + 0x20);
                            u64(v146 + 0x28) = v158;
                            u64(v146 + 0x30) = v159;
                            i32(v146 + 0x38) = v160;
                            v16 = i32(v123 + 0x78) + 1;
                            i32(v123 + 0x78) = v16;
                        }
                    }
                }
            }
        }
    }
    return ret(v16);
}
DECOMP_PORT(001F9A80, 0)

static void decomp_001F9E60(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v128;
    int32_t v129;
    int32_t v130;
    int32_t v10;
    int32_t v15;
    int32_t v144;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v23;
    int32_t v24;
    uint64_t v152;
    uint64_t v153;
    uint64_t v154;
    uint64_t v156;
    uint64_t v157;
    int32_t v30;
    int32_t v158;
    int32_t v52;
    int32_t v60;
    int32_t v68;
    int32_t v86;
    int32_t v91;
    int32_t v92;
    int32_t v94;
    int32_t v118;
    int32_t v121;
    int32_t v122;
    int32_t v123;
    int32_t v124;
    v10 = i32(self);
    if ((v10 & 0x100) == 0) {
        v15 = 0x8000217;
        if (v10 != 0x8000217) return ret(v15);
    }
    v15 = i32(self + 0x12D0);
    v17 = -1;
    if (v15 != 0) {
        v18 = i32(self + 0x1228);
        v19 = 0;
        if (v18 > 0) {
            v23 = self + 0xB0;
            v24 = v18 & 3;
            if (v18 > 0) {
                if (v24 == 0) goto L1F9F60;
                if (v24 >= 2) {
                    if (v24 < 3) {
                        v30 = v17 * 0xE8;
                        if (v17 < 0) goto L1F9F18;
                    } else {
                        v17 = 0;
                        v23 += 0xE8;
                        ++v19;
                        v30 = 0;
                    }
                    if (!(f32(v30 + self + 0xB0) < f32(v23))) {
                        v23 += 0xE8;
                        goto L1F9F20;
                    }
L1F9F18:
                    v17 = v19;
                    v23 += 0xE8;
L1F9F20:
                    ++v19;
                }
            }
            if (v17 >= 0 && !(f32(v17 * 0xE8 + self + 0xB0) < f32(v23))) {
                ++v19;
            } else {
                v17 = v19;
                ++v19;
            }
            v23 += 0xE8;
            if (v19 >= v18) goto L1FA01C;
L1F9F60:
            for (;;) {
                if (v17 < 0) {
                    v17 = v19;
                } else if (f32(v17 * 0xE8 + self + 0xB0) < f32(v23)) v17 = v19;
                v52 = v19 + 1;
                if (v17 < 0 || f32(v17 * 0xE8 + self + 0xB0) < f32(v23 + 0xE8)) v17 = v52;
                v60 = v19 + 2;
                if (v17 < 0 || f32(v17 * 0xE8 + self + 0xB0) < f32(v23 + 0x1D0)) v17 = v60;
                v68 = v19 + 3;
                if (v17 >= 0 && !(f32(v17 * 0xE8 + self + 0xB0) < f32(v23 + 0x2B8))) {
                    v19 += 4;
                } else {
                    v17 = v68;
                    v19 += 4;
                }
                v23 += 0x3A0;
                if (v19 >= v18) break;
            }
        }
L1FA01C:
        v15 = v17 * 4;
        if (v17 >= 0) {
            v15 = self + v15;
            if (i32(v15 + 0x1280) == v18) {
                v15 = -1;
                if (i32(v17 * 0xE8 + self + 0x10) != 0) {
                    v86 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v15;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v91 = i32(0x3CFDA8);
                    for (;;) {
                        if (v91 == 0x28) {
                            v92 = v86;
                            break;
                        }
                        v94 = v86 + 0x50;
                        if (i32(v86 + 0x50) == 0x28) {
                            v92 = v94;
                            break;
                        }
                        v86 += 0xA0;
                        if (v86 >= 0x3D14C8) {
                            v92 = 0x3CFDA8;
                            call(f_00331DF0, 0x1FA0BC, 0x403010 /* "get_award_type: type %d not found!" */, 0x28, 0x3D14C8);
                            break;
                        }
                        v91 = i32(v86);
                    }
                    call(f_003A7C70, 0x1FA0CC, frame.sp, v92 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    i32(frame.sp + 0x34) = i32(v92 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v92);
                    v118 = i32(frame.sp + 0x34);
                    v15 = i32(v17 * 0xE8 + self + 0xC) * 0x84;
                    v121 = v15 + b;
                    if (v118 >= 0) {
                        v122 = i32(v121 + 0x78);
                        v123 = 0;
                        v124 = v122;
                        if (v122 > 0) {
                            v128 = v123 < 2;
                            if (v118 < i32(v121 + 0x34)) goto L1FA15C;
                            v129 = v122;
                            v130 = v121 + 0x34;
                            ++v123;
                            for (;;) {
                                v130 += 0x3C;
                                if (v123 >= v129 || i32(frame.sp + 0x34) < i32(v130)) break;
                                ++v123;
                            }
                        }
                        v128 = v123 < 2;
L1FA15C:
                        v15 = 2;
                        if (v128 != 0) {
                            if (v124 == v15) {
                                v122 = 1;
                                i32(v121 + 0x78) = 1;
                            }
                            v144 = v123 * 0x3C + v121;
                            call(f_003A5ECC, 0x1FA198, v144 + 0x3C, v144, (v122 - v123) * 0x3C);
                            v152 = u64(frame.sp + 8);
                            v153 = u64(frame.sp + 0x10);
                            v154 = u64(frame.sp + 0x18);
                            u64(v144) = u64(frame.sp);
                            u64(v144 + 8) = v152;
                            u64(v144 + 0x10) = v153;
                            u64(v144 + 0x18) = v154;
                            v156 = u64(frame.sp + 0x28);
                            v157 = u64(frame.sp + 0x30);
                            v158 = i32(frame.sp + 0x38);
                            u64(v144 + 0x20) = u64(frame.sp + 0x20);
                            u64(v144 + 0x28) = v156;
                            u64(v144 + 0x30) = v157;
                            i32(v144 + 0x38) = v158;
                            v15 = i32(v121 + 0x78) + 1;
                            i32(v121 + 0x78) = v15;
                        }
                    }
                }
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001F9E60, 0)

static void decomp_001FA240(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v130;
    int32_t v131;
    int32_t v132;
    int32_t v11;
    int32_t v16;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v146;
    int32_t v23;
    int32_t v25;
    uint64_t v154;
    uint64_t v155;
    uint64_t v156;
    uint64_t v158;
    int32_t v31;
    uint64_t v159;
    int32_t v160;
    int32_t v53;
    int32_t v61;
    int32_t v69;
    int32_t v88;
    int32_t v93;
    int32_t v94;
    int32_t v96;
    int32_t v120;
    int32_t v123;
    int32_t v124;
    int32_t v125;
    int32_t v126;
    v11 = i32(self);
    if ((v11 & 0x100) == 0) {
        v16 = 0x8000217;
        if (v11 != 0x8000217) return ret(v16);
    }
    v16 = i32(self + 0x12D0);
    v18 = -1;
    if (v16 != 0) {
        v19 = i32(self + 0x1228);
        v20 = 0;
        if (v19 > 0) {
            v23 = v19 & 3;
            v25 = self + 0xB0;
            if (v19 > 0) {
                if (v23 == 0) goto L1FA340;
                if (v23 >= 2) {
                    if (v23 < 3) {
                        v31 = v18 * 0xE8;
                        if (v18 < 0) goto L1FA2FC;
                    } else {
                        v18 = 0;
                        v25 += 0xE8;
                        ++v20;
                        v31 = 0;
                    }
                    if (!(f32(v25) < f32(v31 + self + 0xB0))) {
                        v25 += 0xE8;
                        goto L1FA304;
                    }
L1FA2FC:
                    v18 = v20;
                    v25 += 0xE8;
L1FA304:
                    ++v20;
                }
            }
            if (v18 >= 0 && !(f32(v25) < f32(v18 * 0xE8 + self + 0xB0))) {
                ++v20;
            } else {
                v18 = v20;
                ++v20;
            }
            v25 += 0xE8;
            if (v20 >= v19) goto L1FA3FC;
L1FA340:
            for (;;) {
                if (v18 < 0) {
                    v18 = v20;
                } else if (f32(v25) < f32(v18 * 0xE8 + self + 0xB0)) v18 = v20;
                v53 = v20 + 1;
                if (v18 < 0 || f32(v25 + 0xE8) < f32(v18 * 0xE8 + self + 0xB0)) v18 = v53;
                v61 = v20 + 2;
                if (v18 < 0 || f32(v25 + 0x1D0) < f32(v18 * 0xE8 + self + 0xB0)) v18 = v61;
                v69 = v20 + 3;
                if (v18 >= 0 && !(f32(v25 + 0x2B8) < f32(v18 * 0xE8 + self + 0xB0))) {
                    v20 += 4;
                } else {
                    v18 = v69;
                    v20 += 4;
                }
                v25 += 0x3A0;
                if (v20 >= v19) break;
            }
        }
L1FA3FC:
        v16 = v18 * 4;
        if (v18 >= 0) {
            v16 = self + v16;
            if (i32(v16 + 0x1280) == 1) {
                v16 = -1;
                if (i32(v18 * 0xE8 + self + 0x10) != 0) {
                    v88 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v16;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v93 = i32(0x3CFDA8);
                    for (;;) {
                        if (v93 == 0x29) {
                            v94 = v88;
                            break;
                        }
                        v96 = v88 + 0x50;
                        if (i32(v88 + 0x50) == 0x29) {
                            v94 = v96;
                            break;
                        }
                        v88 += 0xA0;
                        if (v88 >= 0x3D14C8) {
                            v94 = 0x3CFDA8;
                            call(f_00331DF0, 0x1FA49C, 0x403010 /* "get_award_type: type %d not found!" */, 0x29, 0x3D14C8, self);
                            break;
                        }
                        v93 = i32(v88);
                    }
                    call(f_003A7C70, 0x1FA4AC, frame.sp, v94 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    i32(frame.sp + 0x34) = i32(v94 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v94);
                    v120 = i32(frame.sp + 0x34);
                    v16 = i32(v18 * 0xE8 + self + 0xC) * 0x84;
                    v123 = v16 + b;
                    if (v120 >= 0) {
                        v124 = i32(v123 + 0x78);
                        v125 = 0;
                        v126 = v124;
                        if (v124 > 0) {
                            v130 = v125 < 2;
                            if (v120 < i32(v123 + 0x34)) goto L1FA53C;
                            v131 = v124;
                            v132 = v123 + 0x34;
                            ++v125;
                            for (;;) {
                                v132 += 0x3C;
                                if (v125 >= v131 || i32(frame.sp + 0x34) < i32(v132)) break;
                                ++v125;
                            }
                        }
                        v130 = v125 < 2;
L1FA53C:
                        v16 = 2;
                        if (v130 != 0) {
                            if (v126 == v16) {
                                v124 = 1;
                                i32(v123 + 0x78) = 1;
                            }
                            v146 = v125 * 0x3C + v123;
                            call(f_003A5ECC, 0x1FA578, v146 + 0x3C, v146, (v124 - v125) * 0x3C);
                            v154 = u64(frame.sp + 8);
                            v155 = u64(frame.sp + 0x10);
                            v156 = u64(frame.sp + 0x18);
                            u64(v146) = u64(frame.sp);
                            u64(v146 + 8) = v154;
                            u64(v146 + 0x10) = v155;
                            u64(v146 + 0x18) = v156;
                            v158 = u64(frame.sp + 0x28);
                            v159 = u64(frame.sp + 0x30);
                            v160 = i32(frame.sp + 0x38);
                            u64(v146 + 0x20) = u64(frame.sp + 0x20);
                            u64(v146 + 0x28) = v158;
                            u64(v146 + 0x30) = v159;
                            i32(v146 + 0x38) = v160;
                            v16 = i32(v123 + 0x78) + 1;
                            i32(v123 + 0x78) = v16;
                        }
                    }
                }
            }
        }
    }
    return ret(v16);
}
DECOMP_PORT(001FA240, 0)

static void decomp_001FA620(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v128;
    int32_t v129;
    int32_t v130;
    int32_t v10;
    int32_t v15;
    int32_t v144;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v23;
    int32_t v24;
    uint64_t v152;
    uint64_t v153;
    uint64_t v154;
    uint64_t v156;
    uint64_t v157;
    int32_t v30;
    int32_t v158;
    int32_t v52;
    int32_t v60;
    int32_t v68;
    int32_t v86;
    int32_t v91;
    int32_t v92;
    int32_t v94;
    int32_t v118;
    int32_t v121;
    int32_t v122;
    int32_t v123;
    int32_t v124;
    v10 = i32(self);
    if ((v10 & 0x100) == 0) {
        v15 = 0x8000217;
        if (v10 != 0x8000217) return ret(v15);
    }
    v15 = i32(self + 0x12D0);
    v17 = -1;
    if (v15 != 0) {
        v18 = i32(self + 0x1228);
        v19 = 0;
        if (v18 > 0) {
            v23 = self + 0xB0;
            v24 = v18 & 3;
            if (v18 > 0) {
                if (v24 == 0) goto L1FA720;
                if (v24 >= 2) {
                    if (v24 < 3) {
                        v30 = v17 * 0xE8;
                        if (v17 < 0) goto L1FA6D8;
                    } else {
                        v17 = 0;
                        v23 += 0xE8;
                        ++v19;
                        v30 = 0;
                    }
                    if (!(f32(v23) < f32(v30 + self + 0xB0))) {
                        v23 += 0xE8;
                        goto L1FA6E0;
                    }
L1FA6D8:
                    v17 = v19;
                    v23 += 0xE8;
L1FA6E0:
                    ++v19;
                }
            }
            if (v17 >= 0 && !(f32(v23) < f32(v17 * 0xE8 + self + 0xB0))) {
                ++v19;
            } else {
                v17 = v19;
                ++v19;
            }
            v23 += 0xE8;
            if (v19 >= v18) goto L1FA7DC;
L1FA720:
            for (;;) {
                if (v17 < 0) {
                    v17 = v19;
                } else if (f32(v23) < f32(v17 * 0xE8 + self + 0xB0)) v17 = v19;
                v52 = v19 + 1;
                if (v17 < 0 || f32(v23 + 0xE8) < f32(v17 * 0xE8 + self + 0xB0)) v17 = v52;
                v60 = v19 + 2;
                if (v17 < 0 || f32(v23 + 0x1D0) < f32(v17 * 0xE8 + self + 0xB0)) v17 = v60;
                v68 = v19 + 3;
                if (v17 >= 0 && !(f32(v23 + 0x2B8) < f32(v17 * 0xE8 + self + 0xB0))) {
                    v19 += 4;
                } else {
                    v17 = v68;
                    v19 += 4;
                }
                v23 += 0x3A0;
                if (v19 >= v18) break;
            }
        }
L1FA7DC:
        v15 = v17 * 4;
        if (v17 >= 0) {
            v15 = self + v15;
            if (i32(v15 + 0x1280) == v18) {
                v15 = -1;
                if (i32(v17 * 0xE8 + self + 0x10) != 0) {
                    v86 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v15;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v91 = i32(0x3CFDA8);
                    for (;;) {
                        if (v91 == 0x24) {
                            v92 = v86;
                            break;
                        }
                        v94 = v86 + 0x50;
                        if (i32(v86 + 0x50) == 0x24) {
                            v92 = v94;
                            break;
                        }
                        v86 += 0xA0;
                        if (v86 >= 0x3D14C8) {
                            v92 = 0x3CFDA8;
                            call(f_00331DF0, 0x1FA87C, 0x403010 /* "get_award_type: type %d not found!" */, 0x24, 0x3D14C8);
                            break;
                        }
                        v91 = i32(v86);
                    }
                    call(f_003A7C70, 0x1FA88C, frame.sp, v92 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    i32(frame.sp + 0x34) = i32(v92 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v92);
                    v118 = i32(frame.sp + 0x34);
                    v15 = i32(v17 * 0xE8 + self + 0xC) * 0x84;
                    v121 = v15 + b;
                    if (v118 >= 0) {
                        v122 = i32(v121 + 0x78);
                        v123 = 0;
                        v124 = v122;
                        if (v122 > 0) {
                            v128 = v123 < 2;
                            if (v118 < i32(v121 + 0x34)) goto L1FA91C;
                            v129 = v122;
                            v130 = v121 + 0x34;
                            ++v123;
                            for (;;) {
                                v130 += 0x3C;
                                if (v123 >= v129 || i32(frame.sp + 0x34) < i32(v130)) break;
                                ++v123;
                            }
                        }
                        v128 = v123 < 2;
L1FA91C:
                        v15 = 2;
                        if (v128 != 0) {
                            if (v124 == v15) {
                                v122 = 1;
                                i32(v121 + 0x78) = 1;
                            }
                            v144 = v123 * 0x3C + v121;
                            call(f_003A5ECC, 0x1FA958, v144 + 0x3C, v144, (v122 - v123) * 0x3C);
                            v152 = u64(frame.sp + 8);
                            v153 = u64(frame.sp + 0x10);
                            v154 = u64(frame.sp + 0x18);
                            u64(v144) = u64(frame.sp);
                            u64(v144 + 8) = v152;
                            u64(v144 + 0x10) = v153;
                            u64(v144 + 0x18) = v154;
                            v156 = u64(frame.sp + 0x28);
                            v157 = u64(frame.sp + 0x30);
                            v158 = i32(frame.sp + 0x38);
                            u64(v144 + 0x20) = u64(frame.sp + 0x20);
                            u64(v144 + 0x28) = v156;
                            u64(v144 + 0x30) = v157;
                            i32(v144 + 0x38) = v158;
                            v15 = i32(v121 + 0x78) + 1;
                            i32(v121 + 0x78) = v15;
                        }
                    }
                }
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001FA620, 0)

static void decomp_001FAA00(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v12;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t v24;
    int32_t v40;
    int32_t v44;
    int32_t v46;
    int32_t v51;
    int32_t v52;
    int32_t v54;
    int32_t v78;
    int32_t v81;
    int32_t v82;
    int32_t v83;
    int32_t v84;
    int32_t v88;
    int32_t v89;
    int32_t v90;
    int32_t v104;
    uint64_t v112;
    uint64_t v113;
    uint64_t v114;
    uint64_t v116;
    uint64_t v117;
    int32_t v118;
    v11 = i32(self);
    v12 = v11 & 0x200;
    if (v12 != 0) {
        v12 = 0x18000224;
        v16 = -1;
        if (v11 != 0x18000224) {
            v17 = i32(self + 0x1228);
            v18 = 0;
            if (v17 > 0) {
                for (;;) {
                    v24 = v18 * 0xE8;
                    if (i32(self + v24 + 0xE8) != 2) {
                        ++v18;
                    } else if (v16 >= 0 && i32(self + v24 + 0xB8) >= i32(v16 * 0xE8 + self + 0xB8)) {
                        ++v18;
                    } else {
                        v16 = v18;
                        ++v18;
                    }
                    if (v18 >= v17) break;
                }
            }
            v12 = 0xE8;
            if (v16 >= 0) {
                v40 = self + v16 * v12;
                v12 = v40;
                if (i32(v40 + 0xB8) < 0xA) {
                    v44 = i32(v12 + 0x10);
                    v12 = -1;
                    if (v44 != 0) {
                        v46 = 0x3CFDA8;
                        i32(frame.sp + 0x34) = v12;
                        i8(frame.sp + 0x19) = 0;
                        i8(frame.sp) = 0;
                        v51 = i32(0x3CFDA8);
                        for (;;) {
                            if (v51 == 0x17) {
                                v52 = v46;
                                break;
                            }
                            v54 = v46 + 0x50;
                            if (i32(v46 + 0x50) == 0x17) {
                                v52 = v54;
                                break;
                            }
                            v46 += 0xA0;
                            if (v46 >= 0x3D14C8) {
                                v52 = 0x3CFDA8;
                                call(f_00331DF0, 0x1FAB44, 0x403010 /* "get_award_type: type %d not found!" */, 0x17, 0x3D14C8);
                                break;
                            }
                            v51 = i32(v46);
                        }
                        call(f_003A7C70, 0x1FAB54, frame.sp, v52 + 8, 0x19);
                        i8(frame.sp + 0x18) = 0;
                        i8(frame.sp + 0x19) = 0;
                        i32(frame.sp + 0x34) = i32(v52 + 0x4C);
                        i32(frame.sp + 0x38) = i32(v52);
                        v78 = i32(frame.sp + 0x34);
                        v12 = i32(v16 * 0xE8 + self + 0xC) * 0x84;
                        v81 = v12 + b;
                        if (v78 >= 0) {
                            v82 = i32(v81 + 0x78);
                            v83 = 0;
                            v84 = v82;
                            if (v82 > 0) {
                                v88 = v83 < 2;
                                if (v78 < i32(v81 + 0x34)) goto L1FABE4;
                                v89 = v82;
                                v90 = v81 + 0x34;
                                ++v83;
                                for (;;) {
                                    v90 += 0x3C;
                                    if (v83 >= v89 || i32(frame.sp + 0x34) < i32(v90)) break;
                                    ++v83;
                                }
                            }
                            v88 = v83 < 2;
L1FABE4:
                            v12 = 2;
                            if (v88 != 0) {
                                if (v84 == v12) {
                                    v82 = 1;
                                    i32(v81 + 0x78) = 1;
                                }
                                v104 = v83 * 0x3C + v81;
                                call(f_003A5ECC, 0x1FAC20, v104 + 0x3C, v104, (v82 - v83) * 0x3C);
                                v112 = u64(frame.sp + 8);
                                v113 = u64(frame.sp + 0x10);
                                v114 = u64(frame.sp + 0x18);
                                u64(v104) = u64(frame.sp);
                                u64(v104 + 8) = v112;
                                u64(v104 + 0x10) = v113;
                                u64(v104 + 0x18) = v114;
                                v116 = u64(frame.sp + 0x28);
                                v117 = u64(frame.sp + 0x30);
                                v118 = i32(frame.sp + 0x38);
                                u64(v104 + 0x20) = u64(frame.sp + 0x20);
                                u64(v104 + 0x28) = v116;
                                u64(v104 + 0x30) = v117;
                                i32(v104 + 0x38) = v118;
                                v12 = i32(v81 + 0x78) + 1;
                                i32(v81 + 0x78) = v12;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(001FAA00, 0)

static void decomp_001FACC8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v128;
    int32_t v129;
    int32_t v2;
    int32_t v4;
    Num r12;
    int32_t v14;
    int32_t i;
    int32_t v20;
    Num r22;
    int32_t v27;
    int32_t v34;
    int32_t v37;
    int32_t v45;
    int32_t v46;
    int32_t v47;
    int32_t v49;
    int32_t v51;
    int32_t v55;
    int32_t v60;
    int32_t v61;
    int32_t v69;
    int32_t v70;
    int32_t v75;
    int32_t v86;
    int32_t v87;
    int32_t v92;
    int32_t v93;
    int32_t v94;
    int32_t v95;
    int32_t v99;
    int32_t v100;
    int32_t v101;
    int32_t v115;
    uint64_t v123;
    uint64_t v124;
    uint64_t v125;
    uint64_t v127;
    v2 = -1;
    v4 = -1;
    r12 = 0.0f;
    v14 = i32(self + 0x1228);
    i = 0;
    if (v14 <= 0) {
        v27 = 0xE8;
    } else {
        for (;;) {
            v20 = i * 0xE8;
            r22 = f32(v20 + self + 0xBC);
            if (v2 >= 0 && !(r12 < r22)) {
                if (r22 == r12) v4 = i;
            } else {
                r12 = r22;
                v2 = i;
                v4 = -1;
            }
            ++i;
            if (i >= v14) {
                v27 = 0xE8;
                if (v2 < 0) break;
                v34 = v2 * v27;
                v27 = i32(v4 * v27 + self + 0xC);
                v37 = i32(self + v34 + 0xC);
                if (v27 >= 0) {
                    if (v37 >= 0) break;
                    v37 = v27;
                }
                v27 = -1;
                if (v37 < 0) break;
                i32(frame.sp + 0x34) = v27;
                i8(frame.sp) = 0;
                i8(frame.sp + 0x19) = 0;
                if (!(30000.0f < r12)) {
                    if (!(20000.0f < r12)) {
                        v45 = frame.sp;
                        if (!(10000.0f < r12)) {
                            v27 = 0x84;
                            break;
                        }
                        v69 = 0x3CFDA8;
                        v47 = 0x3A;
                        v70 = 0x3CFDA8;
                        for (;;) {
                            v51 = v70;
                            if (i32(v69) == v47) goto L1FAE6C;
                            v51 = v70 + 0x50;
                            if (i32(v69 + 0x50) == v47) goto L1FAE6C;
                            v69 += 0xA0;
                            v70 += 0xA0;
                            if (v69 >= 0x3D14C8) {
                                v55 = 0x3A;
                                break;
                            }
                        }
                    } else {
                        v45 = frame.sp;
                        v60 = 0x3CFDA8;
                        v47 = 0x38;
                        v61 = 0x3CFDA8;
                        for (;;) {
                            v51 = v61;
                            if (i32(v60) == v47) goto L1FAE6C;
                            v51 = v61 + 0x50;
                            if (i32(v60 + 0x50) == v47) goto L1FAE6C;
                            v60 += 0xA0;
                            v61 += 0xA0;
                            if (v60 >= 0x3D14C8) {
                                v55 = 0x38;
                                break;
                            }
                        }
                    }
                } else {
                    v45 = frame.sp;
                    v46 = 0x3CFDA8;
                    v47 = 0x37;
                    v49 = 0x3CFDA8;
                    for (;;) {
                        v51 = v49;
                        if (i32(v46) == v47) goto L1FAE6C;
                        v51 += 0x50;
                        if (i32(v46 + 0x50) == v47) goto L1FAE6C;
                        v46 += 0xA0;
                        v49 += 0xA0;
                        if (v46 >= 0x3D14C8) {
                            v55 = 0x37;
                            break;
                        }
                    }
                }
                v75 = 0x3CFDA8;
                call(f_00331DF0, 0x1FAEE4, 0x403010 /* "get_award_type: type %d not found!" */, v55, v47, 0x3D14C8, v4, v20);
                goto L1FAEE4;
L1FAE6C:
                v75 = v51;
L1FAEE4:
                call(f_003A7C70, 0x1FAEF4, v45, v75 + 8, 0x19);
                i8(v45 + 0x18) = 0;
                i8(v45 + 0x19) = 0;
                v86 = i32(v75);
                i32(v45 + 0x34) = i32(v75 + 0x4C);
                i32(v45 + 0x38) = v86;
                v27 = 0x84;
                v87 = i32(frame.sp + 0x34);
                v92 = v37 * 0x84 + b;
                if (v87 < 0) break;
                v93 = i32(v92 + 0x78);
                v94 = 0;
                v95 = v93;
                if (v93 > 0) {
                    v99 = v94 < 2;
                    if (v87 < i32(v92 + 0x34)) goto L1FAF84;
                    v100 = v93;
                    v101 = v92 + 0x34;
                    ++v94;
                    for (;;) {
                        v101 += 0x3C;
                        if (v94 >= v100 || i32(frame.sp + 0x34) < i32(v101)) break;
                        ++v94;
                    }
                }
                v99 = v94 < 2;
L1FAF84:
                v27 = 2;
                if (v99 == 0) break;
                if (v95 == v27) {
                    v93 = 1;
                    i32(v92 + 0x78) = 1;
                }
                v115 = v94 * 0x3C + v92;
                call(f_003A5ECC, 0x1FAFC0, v115 + 0x3C, v115, (v93 - v94) * 0x3C);
                v123 = u64(frame.sp + 8);
                v124 = u64(frame.sp + 0x10);
                v125 = u64(frame.sp + 0x18);
                u64(v115) = u64(frame.sp);
                u64(v115 + 8) = v123;
                u64(v115 + 0x10) = v124;
                u64(v115 + 0x18) = v125;
                v127 = u64(frame.sp + 0x28);
                v128 = u64(frame.sp + 0x30);
                v129 = i32(frame.sp + 0x38);
                u64(v115 + 0x20) = u64(frame.sp + 0x20);
                u64(v115 + 0x28) = v127;
                u64(v115 + 0x30) = v128;
                i32(v115 + 0x38) = v129;
                v27 = i32(v92 + 0x78) + 1;
                i32(v92 + 0x78) = v27;
                break;
            }
        }
    }
    return ret(v27);
}
DECOMP_PORT(001FACC8, 0)

static void decomp_001FB068(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v131;
    int32_t v134;
    int32_t v135;
    int32_t v136;
    int32_t v137;
    int32_t v11;
    int32_t v141;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v142;
    int32_t v143;
    int32_t v20;
    int32_t v21;
    int32_t v27;
    int32_t v157;
    uint64_t v165;
    uint64_t v166;
    uint64_t v167;
    uint64_t v169;
    uint64_t v170;
    int32_t v171;
    int32_t v49;
    int32_t v57;
    int32_t v65;
    int32_t v78;
    int32_t v87;
    int32_t v88;
    int32_t v99;
    int32_t v100;
    int32_t v104;
    int32_t v106;
    int32_t v110;
    v11 = i32(self + 0x12D0);
    if (v11 != 0) {
        v14 = i32(self + 0x1228);
        v15 = -1;
        v16 = 0;
        if (v14 <= 0) {
            v11 = v15 * 4;
        } else {
            v20 = self + 0xD0;
            v21 = v14 & 3;
            if (v14 > 0) {
                if (v21 == 0) goto L1FB148;
                if (v21 >= 2) {
                    if (v21 < 3) {
                        v27 = v15 * 0xE8;
                        if (v15 < 0) goto L1FB104;
                    } else {
                        v15 = 0;
                        v20 += 0xE8;
                        ++v16;
                        v27 = 0;
                    }
                    if (i32(v27 + self + 0xD0) >= i32(v20)) {
                        v20 += 0xE8;
                        goto L1FB10C;
                    }
L1FB104:
                    v15 = v16;
                    v20 += 0xE8;
L1FB10C:
                    ++v16;
                }
            }
            if (v15 >= 0 && i32(v15 * 0xE8 + self + 0xD0) >= i32(v20)) {
                ++v16;
            } else {
                v15 = v16;
                ++v16;
            }
            v20 += 0xE8;
            if (v16 >= v14) goto L1FB1F4;
L1FB148:
            for (;;) {
                if (v15 < 0 || i32(v15 * 0xE8 + self + 0xD0) < i32(v20)) v15 = v16;
                v49 = v16 + 1;
                if (v15 < 0 || i32(v15 * 0xE8 + self + 0xD0) < i32(v20 + 0xE8)) v15 = v49;
                v57 = v16 + 2;
                if (v15 < 0 || i32(v15 * 0xE8 + self + 0xD0) < i32(v20 + 0x1D0)) v15 = v57;
                v65 = v16 + 3;
                if (v15 >= 0 && i32(v15 * 0xE8 + self + 0xD0) >= i32(v20 + 0x2B8)) {
                    v16 += 4;
                } else {
                    v15 = v65;
                    v16 += 4;
                }
                v20 += 0x3A0;
                if (v16 >= v14) break;
            }
L1FB1F4:
            v11 = v15 * 4;
            if (v15 >= 0) {
                v78 = i32(self + v11 + 0x1280);
                v11 = 0xE8;
                if (((v14 + (int32_t)((uint32_t)v14 >> 0x1F)) >> 1) + 1 < v78) {
                    v87 = (i32(self) >> 8) & 1;
                    v88 = i32(v15 * v11 + self + 0xD0);
                    if (v87 == 0) {
                        v11 = v88 < 0x14;
                    } else {
                        v11 = v88 < 5;
                    }
                    if (v11 == 0) {
                        v11 = -1;
                        if (i32(v15 * 0xE8 + self + 0x10) != 0) {
                            i32(frame.sp + 0x34) = v11;
                            v99 = 0x3CFDA8;
                            v100 = v87 != 0 ? 0x1D : 0x1E;
                            i8(frame.sp + 0x19) = 0;
                            i8(frame.sp) = 0;
                            v104 = 0x3CFDA8;
                            for (;;) {
                                v106 = v104;
                                if (i32(v99) == v100) break;
                                v106 = v104 + 0x50;
                                if (i32(v99 + 0x50) == v100) break;
                                v99 += 0xA0;
                                v104 += 0xA0;
                                if (v99 >= 0x3D14C8) {
                                    v110 = 0x3CFDA8;
                                    call(f_00331DF0, 0x1FB2D8, 0x403010 /* "get_award_type: type %d not found!" */, v100, v99, 0x3D14C8, 0xE8, self, v14, v14);
                                    goto L1FB2D8;
                                }
                            }
                            v110 = v106;
L1FB2D8:
                            call(f_003A7C70, 0x1FB2E8, frame.sp, v110 + 8, 0x19);
                            i8(frame.sp + 0x18) = 0;
                            i8(frame.sp + 0x19) = 0;
                            i32(frame.sp + 0x34) = i32(v110 + 0x4C);
                            i32(frame.sp + 0x38) = i32(v110);
                            v131 = i32(frame.sp + 0x34);
                            v11 = i32(v15 * 0xE8 + self + 0xC) * 0x84;
                            v134 = v11 + b;
                            if (v131 >= 0) {
                                v135 = i32(v134 + 0x78);
                                v136 = 0;
                                v137 = v135;
                                if (v135 > 0) {
                                    v141 = v136 < 2;
                                    if (v131 < i32(v134 + 0x34)) goto L1FB37C;
                                    v142 = v135;
                                    v143 = v134 + 0x34;
                                    ++v136;
                                    for (;;) {
                                        v143 += 0x3C;
                                        if (v136 >= v142 || i32(frame.sp + 0x34) < i32(v143)) break;
                                        ++v136;
                                    }
                                }
                                v141 = v136 < 2;
L1FB37C:
                                v11 = 2;
                                if (v141 != 0) {
                                    if (v137 == v11) {
                                        v135 = 1;
                                        i32(v134 + 0x78) = 1;
                                    }
                                    v157 = v136 * 0x3C + v134;
                                    call(f_003A5ECC, 0x1FB3B8, v157 + 0x3C, v157, (v135 - v136) * 0x3C);
                                    v165 = u64(frame.sp + 8);
                                    v166 = u64(frame.sp + 0x10);
                                    v167 = u64(frame.sp + 0x18);
                                    u64(v157) = u64(frame.sp);
                                    u64(v157 + 8) = v165;
                                    u64(v157 + 0x10) = v166;
                                    u64(v157 + 0x18) = v167;
                                    v169 = u64(frame.sp + 0x28);
                                    v170 = u64(frame.sp + 0x30);
                                    v171 = i32(frame.sp + 0x38);
                                    u64(v157 + 0x20) = u64(frame.sp + 0x20);
                                    u64(v157 + 0x28) = v169;
                                    u64(v157 + 0x30) = v170;
                                    i32(v157 + 0x38) = v171;
                                    v11 = i32(v134 + 0x78) + 1;
                                    i32(v134 + 0x78) = v11;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return ret(v11);
}
DECOMP_PORT(001FB068, 0)

static void decomp_001FB460(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v12;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t i;
    int32_t v24;
    int32_t v33;
    int32_t v47;
    int32_t v52;
    int32_t v53;
    int32_t v55;
    int32_t v79;
    int32_t v82;
    int32_t v83;
    int32_t v84;
    int32_t v85;
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v105;
    uint64_t v113;
    uint64_t v114;
    uint64_t v115;
    uint64_t v117;
    uint64_t v118;
    int32_t v119;
    v11 = i32(self);
    v12 = v11 & 0x200;
    if (v12 != 0) {
        v12 = 0x18000224;
        if (v11 != 0x18000224) {
            v12 = i32(self + 0x12D0);
            v17 = -1;
            if (v12 != 0) {
                v18 = i32(self + 0x1228);
                v19 = -1;
                i = 0;
                if (v18 > 0) {
                    v12 = i * 4;
                    for (;;) {
                        v24 = i32(self + v12 + 0x1280);
                        if (v24 != 1) {
                            v19 = v24 == 2 ? i : v19;
                        } else {
                            v17 = i;
                        }
                        ++i;
                        v12 = i * 4;
                        if (i >= v18) break;
                    }
                }
                if (v17 >= 0 && v19 >= 0) {
                    v33 = v17 * 0xE8;
                    v12 = v19 * 0xE8;
                    if (i32(self + v33 + 0xE4) != 0) {
                        v12 = i32(v12 + self + 0xE0) + 1 < i32(self + v33 + 0xE0);
                        if (v12 == 0) {
                            v12 = -1;
                            if (i32(self + v33 + 0x10) != 0) {
                                v47 = 0x3CFDA8;
                                i32(frame.sp + 0x34) = v12;
                                i8(frame.sp + 0x19) = 0;
                                i8(frame.sp) = 0;
                                v52 = i32(0x3CFDA8);
                                for (;;) {
                                    if (v52 == 9) {
                                        v53 = v47;
                                        break;
                                    }
                                    v55 = v47 + 0x50;
                                    if (i32(v47 + 0x50) == 9) {
                                        v53 = v55;
                                        break;
                                    }
                                    v47 += 0xA0;
                                    if (v47 >= 0x3D14C8) {
                                        v53 = 0x3CFDA8;
                                        call(f_00331DF0, 0x1FB5BC, 0x403010 /* "get_award_type: type %d not found!" */, 9, 0x3D14C8, self, v19);
                                        break;
                                    }
                                    v52 = i32(v47);
                                }
                                call(f_003A7C70, 0x1FB5CC, frame.sp, v53 + 8, 0x19);
                                i8(frame.sp + 0x18) = 0;
                                i8(frame.sp + 0x19) = 0;
                                i32(frame.sp + 0x34) = i32(v53 + 0x4C);
                                i32(frame.sp + 0x38) = i32(v53);
                                v79 = i32(frame.sp + 0x34);
                                v12 = i32(v17 * 0xE8 + self + 0xC) * 0x84;
                                v82 = v12 + b;
                                if (v79 >= 0) {
                                    v83 = i32(v82 + 0x78);
                                    v84 = 0;
                                    v85 = v83;
                                    if (v83 > 0) {
                                        v89 = v84 < 2;
                                        if (v79 < i32(v82 + 0x34)) goto L1FB65C;
                                        v90 = v83;
                                        v91 = v82 + 0x34;
                                        ++v84;
                                        for (;;) {
                                            v91 += 0x3C;
                                            if (v84 >= v90 || i32(frame.sp + 0x34) < i32(v91)) break;
                                            ++v84;
                                        }
                                    }
                                    v89 = v84 < 2;
L1FB65C:
                                    v12 = 2;
                                    if (v89 != 0) {
                                        if (v85 == v12) {
                                            v83 = 1;
                                            i32(v82 + 0x78) = 1;
                                        }
                                        v105 = v84 * 0x3C + v82;
                                        call(f_003A5ECC, 0x1FB698, v105 + 0x3C, v105, (v83 - v84) * 0x3C);
                                        v113 = u64(frame.sp + 8);
                                        v114 = u64(frame.sp + 0x10);
                                        v115 = u64(frame.sp + 0x18);
                                        u64(v105) = u64(frame.sp);
                                        u64(v105 + 8) = v113;
                                        u64(v105 + 0x10) = v114;
                                        u64(v105 + 0x18) = v115;
                                        v117 = u64(frame.sp + 0x28);
                                        v118 = u64(frame.sp + 0x30);
                                        v119 = i32(frame.sp + 0x38);
                                        u64(v105 + 0x20) = u64(frame.sp + 0x20);
                                        u64(v105 + 0x28) = v117;
                                        u64(v105 + 0x30) = v118;
                                        i32(v105 + 0x38) = v119;
                                        v12 = i32(v82 + 0x78) + 1;
                                        i32(v82 + 0x78) = v12;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(001FB460, 0)

static void decomp_001FB740(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9;
    int32_t v14;
    int32_t v18;
    int32_t i;
    int32_t v24;
    int32_t v25;
    int32_t v35;
    int32_t v42;
    int32_t v46;
    int32_t v48;
    int32_t v54;
    int32_t v67;
    int32_t v71;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v75;
    int32_t v79;
    int32_t v80;
    int32_t v81;
    int32_t v95;
    uint64_t v103;
    uint64_t v104;
    uint64_t v105;
    uint64_t v107;
    uint64_t v108;
    int32_t v109;
    v9 = i32(self);
    if ((v9 & 0x100) == 0) {
        v14 = 0x8000217;
        if (v9 != 0x8000217) return ret(v14);
    }
    v14 = -1;
    if (i32(self + 0x12D0) != 0) {
        v18 = i32(self + 0x1228);
        i = 0;
        v24 = (v14 < v18 ? v18 : v18 + 3) >> 2;
        v14 = 1 < v24;
        v25 = v14 != 0 ? v24 : 1;
        if (v18 > 0) {
            v14 = i * 4;
            for (;;) {
                if (v25 < i32(self + v14 + 0x1280)) {
                    v35 = self + i * 0xE8 + 8;
                    v14 = 1;
                    if (i32(v35 + 0x7C) <= 0 || i32(v35 + 0x80) != 1) break;
                    v14 = -1;
                    if (i32(v35 + 8) == 0) break;
                    v42 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v14;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v46 = 0x3CFDA8;
                    for (;;) {
                        v48 = v46;
                        if (i32(v42) == 0xF) break;
                        v48 += 0x50;
                        if (i32(v42 + 0x50) == 0xF) break;
                        v42 += 0xA0;
                        v46 += 0xA0;
                        if (v42 >= 0x3D14C8) {
                            v54 = 0x3CFDA8;
                            call(f_00331DF0, 0x1FB85C, 0x403010 /* "get_award_type: type %d not found!" */, 0xF, 0xF, 0x3D14C8, v25);
                            goto L1FB85C;
                        }
                    }
                    v54 = v48;
L1FB85C:
                    call(f_003A7C70, 0x1FB86C, frame.sp, v54 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    v14 = i32(v35 + 4);
                    v67 = i32(v54 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v54);
                    i32(frame.sp + 0x34) = v67;
                    v71 = i32(frame.sp + 0x34);
                    v72 = v14 * 0x84 + b;
                    if (v71 < 0) break;
                    v73 = i32(v72 + 0x78);
                    v74 = 0;
                    v75 = v73;
                    if (v73 > 0) {
                        v79 = v74 < 2;
                        if (v71 < i32(v72 + 0x34)) goto L1FB8F4;
                        v80 = v73;
                        v81 = v72 + 0x34;
                        ++v74;
                        for (;;) {
                            v81 += 0x3C;
                            if (v74 >= v80 || i32(frame.sp + 0x34) < i32(v81)) break;
                            ++v74;
                        }
                    }
                    v79 = v74 < 2;
L1FB8F4:
                    v14 = 2;
                    if (v79 == 0) break;
                    if (v75 == v14) {
                        v73 = 1;
                        i32(v72 + 0x78) = 1;
                    }
                    v95 = v74 * 0x3C + v72;
                    call(f_003A5ECC, 0x1FB930, v95 + 0x3C, v95, (v73 - v74) * 0x3C);
                    v103 = u64(frame.sp + 8);
                    v104 = u64(frame.sp + 0x10);
                    v105 = u64(frame.sp + 0x18);
                    u64(v95) = u64(frame.sp);
                    u64(v95 + 8) = v103;
                    u64(v95 + 0x10) = v104;
                    u64(v95 + 0x18) = v105;
                    v107 = u64(frame.sp + 0x28);
                    v108 = u64(frame.sp + 0x30);
                    v109 = i32(frame.sp + 0x38);
                    u64(v95 + 0x20) = u64(frame.sp + 0x20);
                    u64(v95 + 0x28) = v107;
                    u64(v95 + 0x30) = v108;
                    i32(v95 + 0x38) = v109;
                    v14 = i32(v72 + 0x78) + 1;
                    i32(v72 + 0x78) = v14;
                    break;
                }
                ++i;
                v14 = i * 4;
                if (i >= v18) break;
            }
        }
    }
    return ret(v14);
}
DECOMP_PORT(001FB740, 0)

static void decomp_001FB9F0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v15;
    int32_t v18;
    int32_t i;
    int32_t v24;
    int32_t v33;
    int32_t v40;
    int32_t v44;
    int32_t v46;
    int32_t v52;
    int32_t v65;
    int32_t v69;
    int32_t v70;
    int32_t v71;
    int32_t v72;
    int32_t v73;
    int32_t v77;
    int32_t v78;
    int32_t v79;
    int32_t v93;
    uint64_t v101;
    uint64_t v102;
    uint64_t v103;
    uint64_t v105;
    uint64_t v106;
    int32_t v107;
    v10 = i32(self);
    if ((v10 & 0x100) == 0) {
        v15 = 0x8000217;
        if (v10 != 0x8000217) return ret(v15);
    }
    v15 = i32(self + 0x12D0);
    if (v15 != 0) {
        v18 = i32(self + 0x1228);
        i = 0;
        v15 = (v18 + (int32_t)((uint32_t)v18 >> 0x1F)) >> 1;
        v24 = 1 < v15 ? v15 : 1;
        if (v18 > 0) {
            v15 = i * 4;
            for (;;) {
                if (i32(self + v15 + 0x1280) == 1) {
                    v15 = i * 0xE8 + 8;
                    v33 = self + v15;
                    if (i32(v33 + 0x7C) <= 0) break;
                    v15 = v24 < i32(v33 + 0x80);
                    if (v15 == 0) break;
                    v15 = -1;
                    if (i32(v33 + 8) == 0) break;
                    v40 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v15;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v44 = 0x3CFDA8;
                    for (;;) {
                        v46 = v44;
                        if (i32(v40) == 0xE) break;
                        v46 += 0x50;
                        if (i32(v40 + 0x50) == 0xE) break;
                        v40 += 0xA0;
                        v44 += 0xA0;
                        if (v40 >= 0x3D14C8) {
                            v52 = 0x3CFDA8;
                            call(f_00331DF0, 0x1FBB14, 0x403010 /* "get_award_type: type %d not found!" */, 0xE, 0xE, 0x3D14C8, v18, v24);
                            goto L1FBB14;
                        }
                    }
                    v52 = v46;
L1FBB14:
                    call(f_003A7C70, 0x1FBB24, frame.sp, v52 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    v15 = i32(v33 + 4);
                    v65 = i32(v52 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v52);
                    i32(frame.sp + 0x34) = v65;
                    v69 = i32(frame.sp + 0x34);
                    v70 = v15 * 0x84 + b;
                    if (v69 < 0) break;
                    v71 = i32(v70 + 0x78);
                    v72 = 0;
                    v73 = v71;
                    if (v71 > 0) {
                        v77 = v72 < 2;
                        if (v69 < i32(v70 + 0x34)) goto L1FBBAC;
                        v78 = v71;
                        v79 = v70 + 0x34;
                        ++v72;
                        for (;;) {
                            v79 += 0x3C;
                            if (v72 >= v78 || i32(frame.sp + 0x34) < i32(v79)) break;
                            ++v72;
                        }
                    }
                    v77 = v72 < 2;
L1FBBAC:
                    v15 = 2;
                    if (v77 == 0) break;
                    if (v73 == v15) {
                        v71 = 1;
                        i32(v70 + 0x78) = 1;
                    }
                    v93 = v72 * 0x3C + v70;
                    call(f_003A5ECC, 0x1FBBE8, v93 + 0x3C, v93, (v71 - v72) * 0x3C);
                    v101 = u64(frame.sp + 8);
                    v102 = u64(frame.sp + 0x10);
                    v103 = u64(frame.sp + 0x18);
                    u64(v93) = u64(frame.sp);
                    u64(v93 + 8) = v101;
                    u64(v93 + 0x10) = v102;
                    u64(v93 + 0x18) = v103;
                    v105 = u64(frame.sp + 0x28);
                    v106 = u64(frame.sp + 0x30);
                    v107 = i32(frame.sp + 0x38);
                    u64(v93 + 0x20) = u64(frame.sp + 0x20);
                    u64(v93 + 0x28) = v105;
                    u64(v93 + 0x30) = v106;
                    i32(v93 + 0x38) = v107;
                    v15 = i32(v70 + 0x78) + 1;
                    i32(v70 + 0x78) = v15;
                    break;
                }
                ++i;
                v15 = i * 4;
                if (i >= v18) break;
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001FB9F0, 0)

static void decomp_001FBCA8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v23;
    int32_t v30;
    int32_t v32;
    int32_t v37;
    int32_t v38;
    int32_t v40;
    int32_t v64;
    int32_t v67;
    int32_t v68;
    int32_t v69;
    int32_t v70;
    int32_t v74;
    int32_t v75;
    int32_t v76;
    int32_t v90;
    uint64_t v98;
    uint64_t v99;
    uint64_t v100;
    uint64_t v102;
    uint64_t v103;
    int32_t v104;
    v11 = i32(self) & 0x200;
    if (v11 != 0) {
        v14 = i32(self + 0x1228);
        v15 = -1;
        v16 = 0;
        if (v14 <= 0) {
            v11 = 0xE8;
        } else {
            for (;;) {
                v11 = v16 * 0xE8 + self + 0xE0;
                if (i32(v11) <= 0) {
                    ++v16;
                } else {
                    v23 = v15 >= 0;
                    v15 = v16;
                    if (v23 != 0) break;
                    ++v16;
                }
                if (v16 >= v14) {
                    v11 = 0xE8;
                    if (v15 < 0) break;
                    v30 = i32(v15 * v11 + self + 0x10);
                    v11 = -1;
                    if (v30 == 0) break;
                    v32 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v11;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v37 = i32(0x3CFDA8);
                    for (;;) {
                        if (v37 == 0xA) {
                            v38 = v32;
                            break;
                        }
                        v40 = v32 + 0x50;
                        if (i32(v32 + 0x50) == 0xA) {
                            v38 = v40;
                            break;
                        }
                        v32 += 0xA0;
                        if (v32 >= 0x3D14C8) {
                            v38 = 0x3CFDA8;
                            call(f_00331DF0, 0x1FBDA4, 0x403010 /* "get_award_type: type %d not found!" */, 0xA, 0x3D14C8, v14);
                            break;
                        }
                        v37 = i32(v32);
                    }
                    call(f_003A7C70, 0x1FBDB4, frame.sp, v38 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    i32(frame.sp + 0x34) = i32(v38 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v38);
                    v64 = i32(frame.sp + 0x34);
                    v11 = i32(v15 * 0xE8 + self + 0xC) * 0x84;
                    v67 = v11 + b;
                    if (v64 < 0) break;
                    v68 = i32(v67 + 0x78);
                    v69 = 0;
                    v70 = v68;
                    if (v68 > 0) {
                        v74 = v69 < 2;
                        if (v64 < i32(v67 + 0x34)) goto L1FBE44;
                        v75 = v68;
                        v76 = v67 + 0x34;
                        ++v69;
                        for (;;) {
                            v76 += 0x3C;
                            if (v69 >= v75 || i32(frame.sp + 0x34) < i32(v76)) break;
                            ++v69;
                        }
                    }
                    v74 = v69 < 2;
L1FBE44:
                    v11 = 2;
                    if (v74 == 0) break;
                    if (v70 == v11) {
                        v68 = 1;
                        i32(v67 + 0x78) = 1;
                    }
                    v90 = v69 * 0x3C + v67;
                    call(f_003A5ECC, 0x1FBE80, v90 + 0x3C, v90, (v68 - v69) * 0x3C);
                    v98 = u64(frame.sp + 8);
                    v99 = u64(frame.sp + 0x10);
                    v100 = u64(frame.sp + 0x18);
                    u64(v90) = u64(frame.sp);
                    u64(v90 + 8) = v98;
                    u64(v90 + 0x10) = v99;
                    u64(v90 + 0x18) = v100;
                    v102 = u64(frame.sp + 0x28);
                    v103 = u64(frame.sp + 0x30);
                    v104 = i32(frame.sp + 0x38);
                    u64(v90 + 0x20) = u64(frame.sp + 0x20);
                    u64(v90 + 0x28) = v102;
                    u64(v90 + 0x30) = v103;
                    i32(v90 + 0x38) = v104;
                    v11 = i32(v67 + 0x78) + 1;
                    i32(v67 + 0x78) = v11;
                    break;
                }
            }
        }
    }
    return ret(v11);
}
DECOMP_PORT(001FBCA8, 0)

static void decomp_001FBF28(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v141;
    int32_t v15;
    int32_t v17;
    int32_t v18;
    Num r19;
    int32_t v20;
    int32_t v21;
    uint64_t v149;
    uint64_t v150;
    uint64_t v151;
    uint64_t v153;
    int32_t v29;
    uint64_t v154;
    int32_t v155;
    int32_t v33;
    int32_t v35;
    int32_t v36;
    int32_t v38;
    int32_t v44;
    int32_t v47;
    Num r59;
    int32_t v75;
    int32_t v77;
    int32_t v78;
    int32_t v79;
    int32_t v81;
    int32_t v82;
    int32_t v84;
    int32_t v88;
    int32_t v89;
    int32_t v90;
    int32_t v95;
    int32_t v106;
    int32_t v112;
    int32_t v118;
    int32_t v119;
    int32_t v120;
    int32_t v121;
    int32_t v125;
    int32_t v126;
    int32_t v127;
    v10 = i32(self);
    if ((v10 & 0x100) == 0) {
        v15 = 0x8000217;
        if (v10 != 0x8000217) return ret(v15);
    }
    v15 = i32(self + 0x12D0);
    v17 = -1;
    if (v15 != 0) {
        v18 = i32(self + 0x1228);
        r19 = 0.0f;
        v20 = 0;
        v21 = v18;
        if (v18 > 0) {
            for (;;) {
                v29 = v20 * 4;
                if (i32(v20 * 0xE8 + self + 0x84) != 0) {
                    v33 = i32(self + v29 + 0x1280);
                    if (v33 != 1) {
                        v35 = v20 + 1;
                        if (v33 >= 5) goto L1FC078;
                        v36 = 0;
                        if (v18 <= 0) goto L1FC078;
                        v35 = v20 + 1;
                        v38 = v36 * 4;
                        for (;;) {
                            if (i32(self + v38 + 0x1280) != v33 - 1) {
                                ++v36;
                            } else {
                                v44 = v36 * 0xE8;
                                v47 = v20 * 0xE8;
                                if (i32(self + v47 + 0x84) == i32(self + v44 + 0x84)) {
                                    r59 = f32(self + v47 + 0x94) - f32(self + v44 + 0x94);
                                    if (!(r59 < 0.5f)) {
                                        v20 = v35;
                                        goto L1FC07C;
                                    }
                                    if (v17 < 0) {
                                        r19 = r59;
                                    } else {
                                        if (!(r59 < r19)) {
                                            v20 = v35;
                                            goto L1FC07C;
                                        }
                                        r19 = r59;
                                    }
                                    v17 = v20;
                                    goto L1FC078;
                                }
                                ++v36;
                            }
                            v38 = v36 * 4;
                            if (v36 >= v21) {
                                v20 = v35;
                                goto L1FC07C;
                            }
                        }
                    }
                }
                v35 = v20 + 1;
L1FC078:
                v20 = v35;
L1FC07C:
                v18 = v21;
                if (v20 >= v18) break;
            }
        }
        v15 = 0xE8;
        if (v17 >= 0) {
            v15 = v17 * v15 + self;
            if (i32(v15 + 0x10) != 0) {
                i32(frame.sp + 0x34) = -1;
                v75 = i32(self + v17 * 4 + 0x1280);
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                if (v75 != 2) {
                    v77 = self + 0xC;
                    v89 = 0x3CFDA8;
                    v79 = frame.sp;
                    v81 = 1;
                    v90 = 0x3CFDA8;
                    for (;;) {
                        v84 = v90;
                        if (i32(v89) == v81) goto L1FC11C;
                        v84 = v90 + 0x50;
                        if (i32(v89 + 0x50) == v81) goto L1FC11C;
                        v89 += 0xA0;
                        v90 += 0xA0;
                        if (v89 >= 0x3D14C8) {
                            v88 = 1;
                            break;
                        }
                    }
                } else {
                    v77 = self + 0xC;
                    v78 = 0x3CFDA8;
                    v79 = frame.sp;
                    v81 = 0xD;
                    v82 = 0x3CFDA8;
                    for (;;) {
                        v84 = v82;
                        if (i32(v78) == v81) goto L1FC11C;
                        v84 += 0x50;
                        if (i32(v78 + 0x50) == v81) goto L1FC11C;
                        v78 += 0xA0;
                        v82 += 0xA0;
                        if (v78 >= 0x3D14C8) {
                            v88 = 0xD;
                            break;
                        }
                    }
                }
                v95 = 0x3CFDA8;
                call(f_00331DF0, 0x1FC17C, 0x403010 /* "get_award_type: type %d not found!" */, v88, v81, 0x3D14C8);
                goto L1FC17C;
L1FC11C:
                v95 = v84;
L1FC17C:
                call(f_003A7C70, 0x1FC18C, v79, v95 + 8, 0x19);
                i8(v79 + 0x18) = 0;
                i8(v79 + 0x19) = 0;
                v106 = i32(v95);
                i32(v79 + 0x34) = i32(v95 + 0x4C);
                i32(v79 + 0x38) = v106;
                v112 = i32(frame.sp + 0x34);
                v15 = i32(v17 * 0xE8 + v77) * 0x84;
                v118 = v15 + b;
                if (v112 >= 0) {
                    v119 = i32(v118 + 0x78);
                    v120 = 0;
                    v121 = v119;
                    if (v119 > 0) {
                        v125 = v120 < 2;
                        if (v112 < i32(v118 + 0x34)) goto L1FC21C;
                        v126 = v119;
                        v127 = v118 + 0x34;
                        ++v120;
                        for (;;) {
                            v127 += 0x3C;
                            if (v120 >= v126 || i32(frame.sp + 0x34) < i32(v127)) break;
                            ++v120;
                        }
                    }
                    v125 = v120 < 2;
L1FC21C:
                    v15 = 2;
                    if (v125 != 0) {
                        if (v121 == v15) {
                            v119 = 1;
                            i32(v118 + 0x78) = 1;
                        }
                        v141 = v120 * 0x3C + v118;
                        call(f_003A5ECC, 0x1FC258, v141 + 0x3C, v141, (v119 - v120) * 0x3C);
                        v149 = u64(frame.sp + 8);
                        v150 = u64(frame.sp + 0x10);
                        v151 = u64(frame.sp + 0x18);
                        u64(v141) = u64(frame.sp);
                        u64(v141 + 8) = v149;
                        u64(v141 + 0x10) = v150;
                        u64(v141 + 0x18) = v151;
                        v153 = u64(frame.sp + 0x28);
                        v154 = u64(frame.sp + 0x30);
                        v155 = i32(frame.sp + 0x38);
                        u64(v141 + 0x20) = u64(frame.sp + 0x20);
                        u64(v141 + 0x28) = v153;
                        u64(v141 + 0x30) = v154;
                        i32(v141 + 0x38) = v155;
                        v15 = i32(v118 + 0x78) + 1;
                        i32(v118 + 0x78) = v15;
                    }
                }
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001FBF28, 0)

static void decomp_001FC300(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v128;
    uint64_t v129;
    int32_t v130;
    int32_t v10;
    int32_t v15;
    int32_t v17;
    int32_t v18;
    int32_t v20;
    int32_t v24;
    int32_t v28;
    int32_t v30;
    int32_t v38;
    int32_t v42;
    int32_t v44;
    int32_t v56;
    int32_t v58;
    int32_t v63;
    int32_t v64;
    int32_t v66;
    int32_t v90;
    int32_t v93;
    int32_t v94;
    int32_t v95;
    int32_t v96;
    int32_t v100;
    int32_t v101;
    int32_t v102;
    int32_t v116;
    uint64_t v124;
    uint64_t v125;
    uint64_t v126;
    v10 = i32(self);
    if ((v10 & 0x100) == 0) {
        v15 = 0x8000217;
        if (v10 != 0x8000217) return ret(v15);
    }
    v15 = i32(self + 0x12D0);
    v17 = -1;
    if (v15 != 0) {
        v18 = i32(self + 0x1228);
        v20 = 0;
        v24 = (v17 < v18 ? v18 : v18 + 3) >> 2;
        if (v18 > 0) {
            v28 = v20 * 4;
            for (;;) {
                v30 = i32(self + v28 + 0x1280);
                if ((1 < v24 ? v24 : 1) < v30) {
                    v38 = i32(self + v20 * 0xE8 + 0xA4);
                    if (v38 < 3) {
                        ++v20;
                        goto L1FC3F4;
                    }
                    v42 = v17 * 0xE8;
                    if (v17 >= 0) {
                        v44 = i32(v42 + self + 0xA4);
                        if (v44 >= v38) {
                            if (v38 != v44) {
                                ++v20;
                                goto L1FC3F4;
                            }
                            v17 = v30 < i32(self + v17 * 4 + 0x1280) ? v20 : v17;
                            goto L1FC3F0;
                        }
                    }
                    v17 = v20;
                }
L1FC3F0:
                ++v20;
L1FC3F4:
                v28 = v20 * 4;
                if (v20 >= v18) break;
            }
        }
        v15 = 0xE8;
        if (v17 >= 0) {
            v56 = i32(v17 * v15 + self + 0x10);
            v15 = -1;
            if (v56 != 0) {
                v58 = 0x3CFDA8;
                i32(frame.sp + 0x34) = v15;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v63 = i32(0x3CFDA8);
                for (;;) {
                    if (v63 == 0x1B) {
                        v64 = v58;
                        break;
                    }
                    v66 = v58 + 0x50;
                    if (i32(v58 + 0x50) == 0x1B) {
                        v64 = v66;
                        break;
                    }
                    v58 += 0xA0;
                    if (v58 >= 0x3D14C8) {
                        v64 = 0x3CFDA8;
                        call(f_00331DF0, 0x1FC48C, 0x403010 /* "get_award_type: type %d not found!" */, 0x1B, 0x3D14C8);
                        break;
                    }
                    v63 = i32(v58);
                }
                call(f_003A7C70, 0x1FC49C, frame.sp, v64 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                i8(frame.sp + 0x19) = 0;
                i32(frame.sp + 0x34) = i32(v64 + 0x4C);
                i32(frame.sp + 0x38) = i32(v64);
                v90 = i32(frame.sp + 0x34);
                v15 = i32(v17 * 0xE8 + self + 0xC) * 0x84;
                v93 = v15 + b;
                if (v90 >= 0) {
                    v94 = i32(v93 + 0x78);
                    v95 = 0;
                    v96 = v94;
                    if (v94 > 0) {
                        v100 = v95 < 2;
                        if (v90 < i32(v93 + 0x34)) goto L1FC52C;
                        v101 = v94;
                        v102 = v93 + 0x34;
                        ++v95;
                        for (;;) {
                            v102 += 0x3C;
                            if (v95 >= v101 || i32(frame.sp + 0x34) < i32(v102)) break;
                            ++v95;
                        }
                    }
                    v100 = v95 < 2;
L1FC52C:
                    v15 = 2;
                    if (v100 != 0) {
                        if (v96 == v15) {
                            v94 = 1;
                            i32(v93 + 0x78) = 1;
                        }
                        v116 = v95 * 0x3C + v93;
                        call(f_003A5ECC, 0x1FC568, v116 + 0x3C, v116, (v94 - v95) * 0x3C);
                        v124 = u64(frame.sp + 8);
                        v125 = u64(frame.sp + 0x10);
                        v126 = u64(frame.sp + 0x18);
                        u64(v116) = u64(frame.sp);
                        u64(v116 + 8) = v124;
                        u64(v116 + 0x10) = v125;
                        u64(v116 + 0x18) = v126;
                        v128 = u64(frame.sp + 0x28);
                        v129 = u64(frame.sp + 0x30);
                        v130 = i32(frame.sp + 0x38);
                        u64(v116 + 0x20) = u64(frame.sp + 0x20);
                        u64(v116 + 0x28) = v128;
                        u64(v116 + 0x30) = v129;
                        i32(v116 + 0x38) = v130;
                        v15 = i32(v93 + 0x78) + 1;
                        i32(v93 + 0x78) = v15;
                    }
                }
            }
        }
    }
    return ret(v15);
}
DECOMP_PORT(001FC300, 0)

static void decomp_001FC610(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v16;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v25;
    int32_t v33;
    int32_t v52;
    int32_t v54;
    int32_t v59;
    int32_t v60;
    int32_t v62;
    int32_t v86;
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v92;
    int32_t v96;
    int32_t v97;
    int32_t v98;
    int32_t v112;
    uint64_t v120;
    uint64_t v121;
    uint64_t v122;
    uint64_t v124;
    uint64_t v125;
    int32_t v126;
    v11 = i32(self);
    if ((v11 & 0x100) == 0) {
        v16 = 0x8000217;
        if (v11 != 0x8000217) return ret(v16);
    }
    v18 = i32(self + 0x1228);
    v19 = -1;
    v20 = 0;
    if (v18 <= 0) {
        v16 = 0xE8;
    } else {
        for (;;) {
            v25 = v20 * 0xE8;
            if (i32(self + v25 + 0xA8) != 0) {
                ++v20;
            } else if (i32(self + v25 + 0x84) < 3) {
                ++v20;
            } else {
                v33 = v19 * 0xE8;
                if (v19 >= 0 && !(f32(self + v33 + 0x9C) - f32(self + v33 + 0x98) < f32(self + v25 + 0x9C) - f32(self + v25 + 0x98))) {
                    ++v20;
                } else {
                    v19 = v20;
                    ++v20;
                }
            }
            if (v20 >= v18) {
                v16 = 0xE8;
                if (v19 < 0) break;
                v52 = i32(v19 * v16 + self + 0x10);
                v16 = -1;
                if (v52 == 0) break;
                v54 = 0x3CFDA8;
                i32(frame.sp + 0x34) = v16;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v59 = i32(0x3CFDA8);
                for (;;) {
                    if (v59 == 0x25) {
                        v60 = v54;
                        break;
                    }
                    v62 = v54 + 0x50;
                    if (i32(v54 + 0x50) == 0x25) {
                        v60 = v62;
                        break;
                    }
                    v54 += 0xA0;
                    if (v54 >= 0x3D14C8) {
                        v60 = 0x3CFDA8;
                        call(f_00331DF0, 0x1FC77C, 0x403010 /* "get_award_type: type %d not found!" */, 0x25, 0x3D14C8, v25, v20, self, self + 0xA8, v18);
                        break;
                    }
                    v59 = i32(v54);
                }
                call(f_003A7C70, 0x1FC78C, frame.sp, v60 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                i8(frame.sp + 0x19) = 0;
                i32(frame.sp + 0x34) = i32(v60 + 0x4C);
                i32(frame.sp + 0x38) = i32(v60);
                v86 = i32(frame.sp + 0x34);
                v16 = i32(v19 * 0xE8 + self + 0xC) * 0x84;
                v89 = v16 + b;
                if (v86 < 0) break;
                v90 = i32(v89 + 0x78);
                v91 = 0;
                v92 = v90;
                if (v90 > 0) {
                    v96 = v91 < 2;
                    if (v86 < i32(v89 + 0x34)) goto L1FC81C;
                    v97 = v90;
                    v98 = v89 + 0x34;
                    ++v91;
                    for (;;) {
                        v98 += 0x3C;
                        if (v91 >= v97 || i32(frame.sp + 0x34) < i32(v98)) break;
                        ++v91;
                    }
                }
                v96 = v91 < 2;
L1FC81C:
                v16 = 2;
                if (v96 == 0) break;
                if (v92 == v16) {
                    v90 = 1;
                    i32(v89 + 0x78) = 1;
                }
                v112 = v91 * 0x3C + v89;
                call(f_003A5ECC, 0x1FC858, v112 + 0x3C, v112, (v90 - v91) * 0x3C);
                v120 = u64(frame.sp + 8);
                v121 = u64(frame.sp + 0x10);
                v122 = u64(frame.sp + 0x18);
                u64(v112) = u64(frame.sp);
                u64(v112 + 8) = v120;
                u64(v112 + 0x10) = v121;
                u64(v112 + 0x18) = v122;
                v124 = u64(frame.sp + 0x28);
                v125 = u64(frame.sp + 0x30);
                v126 = i32(frame.sp + 0x38);
                u64(v112 + 0x20) = u64(frame.sp + 0x20);
                u64(v112 + 0x28) = v124;
                u64(v112 + 0x30) = v125;
                i32(v112 + 0x38) = v126;
                v16 = i32(v89 + 0x78) + 1;
                i32(v89 + 0x78) = v16;
                break;
            }
        }
    }
    return ret(v16);
}
DECOMP_PORT(001FC610, 0)

static void decomp_001FC900(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v16;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v25;
    int32_t v33;
    int32_t v52;
    int32_t v54;
    int32_t v59;
    int32_t v60;
    int32_t v62;
    int32_t v86;
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v92;
    int32_t v96;
    int32_t v97;
    int32_t v98;
    int32_t v112;
    uint64_t v120;
    uint64_t v121;
    uint64_t v122;
    uint64_t v124;
    uint64_t v125;
    int32_t v126;
    v11 = i32(self);
    if ((v11 & 0x100) == 0) {
        v16 = 0x8000217;
        if (v11 != 0x8000217) return ret(v16);
    }
    v18 = i32(self + 0x1228);
    v19 = -1;
    v20 = 0;
    if (v18 <= 0) {
        v16 = 0xE8;
    } else {
        for (;;) {
            v25 = v20 * 0xE8;
            if (i32(self + v25 + 0xAC) != 0) {
                ++v20;
            } else if (i32(self + v25 + 0x84) < 3) {
                ++v20;
            } else {
                v33 = v19 * 0xE8;
                if (v19 >= 0 && !(f32(self + v33 + 0x9C) - f32(self + v33 + 0x98) < f32(self + v25 + 0x9C) - f32(self + v25 + 0x98))) {
                    ++v20;
                } else {
                    v19 = v20;
                    ++v20;
                }
            }
            if (v20 >= v18) {
                v16 = 0xE8;
                if (v19 < 0) break;
                v52 = i32(v19 * v16 + self + 0x10);
                v16 = -1;
                if (v52 == 0) break;
                v54 = 0x3CFDA8;
                i32(frame.sp + 0x34) = v16;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v59 = i32(0x3CFDA8);
                for (;;) {
                    if (v59 == 0x26) {
                        v60 = v54;
                        break;
                    }
                    v62 = v54 + 0x50;
                    if (i32(v54 + 0x50) == 0x26) {
                        v60 = v62;
                        break;
                    }
                    v54 += 0xA0;
                    if (v54 >= 0x3D14C8) {
                        v60 = 0x3CFDA8;
                        call(f_00331DF0, 0x1FCA6C, 0x403010 /* "get_award_type: type %d not found!" */, 0x26, 0x3D14C8, v25, v20, self, self + 0xAC, v18);
                        break;
                    }
                    v59 = i32(v54);
                }
                call(f_003A7C70, 0x1FCA7C, frame.sp, v60 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                i8(frame.sp + 0x19) = 0;
                i32(frame.sp + 0x34) = i32(v60 + 0x4C);
                i32(frame.sp + 0x38) = i32(v60);
                v86 = i32(frame.sp + 0x34);
                v16 = i32(v19 * 0xE8 + self + 0xC) * 0x84;
                v89 = v16 + b;
                if (v86 < 0) break;
                v90 = i32(v89 + 0x78);
                v91 = 0;
                v92 = v90;
                if (v90 > 0) {
                    v96 = v91 < 2;
                    if (v86 < i32(v89 + 0x34)) goto L1FCB0C;
                    v97 = v90;
                    v98 = v89 + 0x34;
                    ++v91;
                    for (;;) {
                        v98 += 0x3C;
                        if (v91 >= v97 || i32(frame.sp + 0x34) < i32(v98)) break;
                        ++v91;
                    }
                }
                v96 = v91 < 2;
L1FCB0C:
                v16 = 2;
                if (v96 == 0) break;
                if (v92 == v16) {
                    v90 = 1;
                    i32(v89 + 0x78) = 1;
                }
                v112 = v91 * 0x3C + v89;
                call(f_003A5ECC, 0x1FCB48, v112 + 0x3C, v112, (v90 - v91) * 0x3C);
                v120 = u64(frame.sp + 8);
                v121 = u64(frame.sp + 0x10);
                v122 = u64(frame.sp + 0x18);
                u64(v112) = u64(frame.sp);
                u64(v112 + 8) = v120;
                u64(v112 + 0x10) = v121;
                u64(v112 + 0x18) = v122;
                v124 = u64(frame.sp + 0x28);
                v125 = u64(frame.sp + 0x30);
                v126 = i32(frame.sp + 0x38);
                u64(v112 + 0x20) = u64(frame.sp + 0x20);
                u64(v112 + 0x28) = v124;
                u64(v112 + 0x30) = v125;
                i32(v112 + 0x38) = v126;
                v16 = i32(v89 + 0x78) + 1;
                i32(v89 + 0x78) = v16;
                break;
            }
        }
    }
    return ret(v16);
}
DECOMP_PORT(001FC900, 0)

static void decomp_001FCBF0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v20;
    int32_t v24;
    int32_t v25;
    int32_t v42;
    int32_t v44;
    int32_t v49;
    int32_t v50;
    int32_t v52;
    int32_t v76;
    int32_t v79;
    int32_t v80;
    int32_t v81;
    int32_t v82;
    int32_t v86;
    int32_t v87;
    int32_t v88;
    int32_t v102;
    uint64_t v110;
    uint64_t v111;
    uint64_t v112;
    uint64_t v114;
    uint64_t v115;
    int32_t v116;
    v11 = i32(self) & 0x100;
    if (v11 != 0) {
        v14 = i32(self + 0x1228);
        v15 = -1;
        v16 = 0;
        v17 = v14;
        if (v14 <= 0) {
            v11 = 0xE8;
        } else {
            v20 = self + 8;
            for (;;) {
                if (i32(v20 + 8) == 0) {
                    ++v16;
                } else {
                    v24 = (int32_t)((uint32_t)v14 >> 0x1F);
                    if (i32(v20 + 0x7C) > 0) {
                        v25 = i32(v20 + 0x98);
                        if ((v14 + v24) >> 1 >= v25) {
                            ++v16;
                            goto L1FCCAC;
                        }
                        if (i32(v20 + 0xB0) != 0) {
                            ++v16;
                            goto L1FCCAC;
                        }
                        if (i32(v20 + 0xB8) != 0) {
                            ++v16;
                            goto L1FCCAC;
                        }
                        if (v15 >= 0 && v25 >= i32(v15 * 0xE8 + self + 0xA0)) {
                            ++v16;
                            goto L1FCCAC;
                        }
                        v15 = v16;
                    }
                    ++v16;
                }
L1FCCAC:
                v14 = v17;
                v20 += 0xE8;
                if (v16 >= v14) {
                    v11 = 0xE8;
                    if (v15 < 0) break;
                    v42 = i32(v15 * v11 + self + 0x10);
                    v11 = -1;
                    if (v42 == 0) break;
                    v44 = 0x3CFDA8;
                    i32(frame.sp + 0x34) = v11;
                    i8(frame.sp + 0x19) = 0;
                    i8(frame.sp) = 0;
                    v49 = i32(0x3CFDA8);
                    for (;;) {
                        if (v49 == 0x2E) {
                            v50 = v44;
                            break;
                        }
                        v52 = v44 + 0x50;
                        if (i32(v44 + 0x50) == 0x2E) {
                            v50 = v52;
                            break;
                        }
                        v44 += 0xA0;
                        if (v44 >= 0x3D14C8) {
                            v50 = 0x3CFDA8;
                            call(f_00331DF0, 0x1FCD44, 0x403010 /* "get_award_type: type %d not found!" */, 0x2E, 0x3D14C8, v16, v17, 0xE8, self + 0xA0);
                            break;
                        }
                        v49 = i32(v44);
                    }
                    call(f_003A7C70, 0x1FCD54, frame.sp, v50 + 8, 0x19);
                    i8(frame.sp + 0x18) = 0;
                    i8(frame.sp + 0x19) = 0;
                    i32(frame.sp + 0x34) = i32(v50 + 0x4C);
                    i32(frame.sp + 0x38) = i32(v50);
                    v76 = i32(frame.sp + 0x34);
                    v11 = i32(v15 * 0xE8 + self + 0xC) * 0x84;
                    v79 = v11 + b;
                    if (v76 < 0) break;
                    v80 = i32(v79 + 0x78);
                    v81 = 0;
                    v82 = v80;
                    if (v80 > 0) {
                        v86 = v81 < 2;
                        if (v76 < i32(v79 + 0x34)) goto L1FCDE4;
                        v87 = v80;
                        v88 = v79 + 0x34;
                        ++v81;
                        for (;;) {
                            v88 += 0x3C;
                            if (v81 >= v87 || i32(frame.sp + 0x34) < i32(v88)) break;
                            ++v81;
                        }
                    }
                    v86 = v81 < 2;
L1FCDE4:
                    v11 = 2;
                    if (v86 == 0) break;
                    if (v82 == v11) {
                        v80 = 1;
                        i32(v79 + 0x78) = 1;
                    }
                    v102 = v81 * 0x3C + v79;
                    call(f_003A5ECC, 0x1FCE20, v102 + 0x3C, v102, (v80 - v81) * 0x3C);
                    v110 = u64(frame.sp + 8);
                    v111 = u64(frame.sp + 0x10);
                    v112 = u64(frame.sp + 0x18);
                    u64(v102) = u64(frame.sp);
                    u64(v102 + 8) = v110;
                    u64(v102 + 0x10) = v111;
                    u64(v102 + 0x18) = v112;
                    v114 = u64(frame.sp + 0x28);
                    v115 = u64(frame.sp + 0x30);
                    v116 = i32(frame.sp + 0x38);
                    u64(v102 + 0x20) = u64(frame.sp + 0x20);
                    u64(v102 + 0x28) = v114;
                    u64(v102 + 0x30) = v115;
                    i32(v102 + 0x38) = v116;
                    v11 = i32(v79 + 0x78) + 1;
                    i32(v79 + 0x78) = v11;
                    break;
                }
            }
        }
    }
    return ret(v11);
}
DECOMP_PORT(001FCBF0, 0)

static void decomp_001FCEC8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v137;
    int32_t v12;
    int32_t v140;
    int32_t v141;
    int32_t v142;
    int32_t v143;
    int32_t v19;
    int32_t v147;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v148;
    int32_t v149;
    int32_t v26;
    int32_t v31;
    int32_t v35;
    int32_t v163;
    Num r38;
    uint64_t v171;
    uint64_t v172;
    uint64_t v173;
    int32_t v46;
    int32_t v47;
    Num r48;
    uint64_t v175;
    uint64_t v176;
    int32_t v177;
    int32_t v57;
    Num r58;
    int32_t v62;
    int32_t v66;
    int32_t v67;
    Num r68;
    int32_t v70;
    int32_t v73;
    int32_t v78;
    Num r79;
    int32_t v81;
    int32_t v84;
    int32_t v89;
    Num r90;
    int32_t v103;
    int32_t v105;
    int32_t v110;
    int32_t v111;
    int32_t v113;
    v12 = i32(self);
    if (v12 != 0x1880221E && v12 != 0x18802220) {
        v19 = 0x18802221;
        if (v12 != 0x18802221) return ret(v19);
    }
    v21 = i32(self + 0x1228);
    v22 = -1;
    v23 = 0;
    if (v21 <= 0) {
        v19 = 0xE8;
    } else {
        v26 = v21 & 3;
        v31 = self + 8;
        if (v21 > 0) {
            if (v26 == 0) {
                v47 = i32(v31 + 0xB0);
                goto L1FD034;
            }
            if (v26 < 2) {
                v46 = i32(v31 + 0xB0);
                goto L1FCFE0;
            }
            v35 = i32(v31 + 0xB0);
            if (v26 >= 3) {
                if (v35 <= 0) {
                    v31 += 0xE8;
                } else {
                    if (f32(v31 + 0xB4) < 10000.0f) v22 = 0;
                    v31 += 0xE8;
                }
                ++v23;
                v35 = i32(v31 + 0xB0);
            }
            if (v35 <= 0) {
                v31 += 0xE8;
            } else {
                r38 = f32(v31 + 0xB4);
                if (!(r38 < 10000.0f)) {
                    v31 += 0xE8;
                } else if (v22 >= 0 && !(r38 < f32(v22 * 0xE8 + self + 0xBC))) {
                    v31 += 0xE8;
                } else {
                    v22 = v23;
                    v31 += 0xE8;
                }
            }
            ++v23;
        }
        v46 = i32(v31 + 0xB0);
L1FCFE0:
        if (v46 <= 0) {
            ++v23;
        } else {
            r48 = f32(v31 + 0xB4);
            if (!(r48 < 10000.0f)) {
                ++v23;
            } else if (v22 >= 0 && !(r48 < f32(v22 * 0xE8 + self + 0xBC))) {
                ++v23;
            } else {
                v22 = v23;
                ++v23;
            }
        }
        v31 += 0xE8;
        if (v23 >= v21) goto L1FD15C;
L1FD030:
        for (;;) {
            v47 = i32(v31 + 0xB0);
            break;
        }
L1FD034:
        v57 = v31 + 0xE8;
        if (v47 > 0) {
            r58 = f32(v31 + 0xB4);
            if (!(r58 < 10000.0f)) {
                v66 = i32(v57 + 0xB0);
                goto L1FD07C;
            }
            v62 = v22 * 0xE8;
            if (v22 >= 0) {
                v57 = v31 + 0xE8;
                if (!(r58 < f32(v62 + self + 0xBC))) goto L1FD078;
            }
            v22 = v23;
            v57 = v31 + 0xE8;
        }
L1FD078:
        v66 = i32(v57 + 0xB0);
L1FD07C:
        v67 = v23 + 1;
        if (v66 > 0) {
            r68 = f32(v57 + 0xB4);
            v70 = v31 + 0x1D0;
            if (!(r68 < 10000.0f)) goto L1FD0C0;
            v73 = v22 * 0xE8;
            if (v22 >= 0) {
                v70 = v31 + 0x1D0;
                if (!(r68 < f32(v73 + self + 0xBC))) goto L1FD0C0;
            }
            v22 = v67;
        }
        v70 = v31 + 0x1D0;
L1FD0C0:
        v78 = v23 + 2;
        if (i32(v70 + 0xB0) > 0) {
            r79 = f32(v70 + 0xB4);
            v81 = v31 + 0x2B8;
            if (!(r79 < 10000.0f)) goto L1FD108;
            v84 = v22 * 0xE8;
            if (v22 >= 0) {
                v81 = v31 + 0x2B8;
                if (!(r79 < f32(v84 + self + 0xBC))) goto L1FD108;
            }
            v22 = v78;
        }
        v81 = v31 + 0x2B8;
L1FD108:
        v89 = v23 + 3;
        if (i32(v81 + 0xB0) > 0) {
            r90 = f32(v81 + 0xB4);
            if (!(r90 < 10000.0f)) {
                v23 += 4;
                goto L1FD150;
            }
            if (v22 >= 0 && !(r90 < f32(v22 * 0xE8 + self + 0xBC))) {
                v23 += 4;
                goto L1FD150;
            }
            v22 = v89;
        }
        v23 += 4;
L1FD150:
        v31 += 0x3A0;
        if (v23 < v21) goto L1FD030;
L1FD15C:
        v19 = 0xE8;
        if (v22 >= 0) {
            v103 = i32(v22 * v19 + self + 0x10);
            v19 = -1;
            if (v103 != 0) {
                v105 = 0x3CFDA8;
                i32(frame.sp + 0x34) = v19;
                i8(frame.sp + 0x19) = 0;
                i8(frame.sp) = 0;
                v110 = i32(0x3CFDA8);
                for (;;) {
                    if (v110 == 0x36) {
                        v111 = v105;
                        break;
                    }
                    v113 = v105 + 0x50;
                    if (i32(v105 + 0x50) == 0x36) {
                        v111 = v113;
                        break;
                    }
                    v105 += 0xA0;
                    if (v105 >= 0x3D14C8) {
                        v111 = 0x3CFDA8;
                        call(f_00331DF0, 0x1FD1E4, 0x403010 /* "get_award_type: type %d not found!" */, 0x36, 0x3D14C8);
                        break;
                    }
                    v110 = i32(v105);
                }
                call(f_003A7C70, 0x1FD1F4, frame.sp, v111 + 8, 0x19);
                i8(frame.sp + 0x18) = 0;
                i8(frame.sp + 0x19) = 0;
                i32(frame.sp + 0x34) = i32(v111 + 0x4C);
                i32(frame.sp + 0x38) = i32(v111);
                v137 = i32(frame.sp + 0x34);
                v19 = i32(v22 * 0xE8 + self + 0xC) * 0x84;
                v140 = v19 + b;
                if (v137 >= 0) {
                    v141 = i32(v140 + 0x78);
                    v142 = 0;
                    v143 = v141;
                    if (v141 > 0) {
                        v147 = v142 < 2;
                        if (v137 < i32(v140 + 0x34)) goto L1FD284;
                        v148 = v141;
                        v149 = v140 + 0x34;
                        ++v142;
                        for (;;) {
                            v149 += 0x3C;
                            if (v142 >= v148 || i32(frame.sp + 0x34) < i32(v149)) break;
                            ++v142;
                        }
                    }
                    v147 = v142 < 2;
L1FD284:
                    v19 = 2;
                    if (v147 != 0) {
                        if (v143 == v19) {
                            v141 = 1;
                            i32(v140 + 0x78) = 1;
                        }
                        v163 = v142 * 0x3C + v140;
                        call(f_003A5ECC, 0x1FD2C0, v163 + 0x3C, v163, (v141 - v142) * 0x3C);
                        v171 = u64(frame.sp + 8);
                        v172 = u64(frame.sp + 0x10);
                        v173 = u64(frame.sp + 0x18);
                        u64(v163) = u64(frame.sp);
                        u64(v163 + 8) = v171;
                        u64(v163 + 0x10) = v172;
                        u64(v163 + 0x18) = v173;
                        v175 = u64(frame.sp + 0x28);
                        v176 = u64(frame.sp + 0x30);
                        v177 = i32(frame.sp + 0x38);
                        u64(v163 + 0x20) = u64(frame.sp + 0x20);
                        u64(v163 + 0x28) = v175;
                        u64(v163 + 0x30) = v176;
                        i32(v163 + 0x38) = v177;
                        v19 = i32(v140 + 0x78) + 1;
                        i32(v140 + 0x78) = v19;
                    }
                }
            }
        }
    }
    return ret(v19);
}
DECOMP_PORT(001FCEC8, 0)

static void decomp_001FD368(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12;
    int32_t i;
    int32_t v16;
    int32_t v17;
    int32_t v23;
    int32_t v26;
    int32_t j;
    int32_t v36;
    int32_t v40;
    int32_t v42;
    int32_t v47;
    int32_t v49;
    int32_t v55;
    int32_t v74;
    int32_t v78;
    int32_t v79;
    int32_t v80;
    int32_t v81;
    int32_t v85;
    int32_t v86;
    int32_t v87;
    int32_t v101;
    uint64_t v109;
    uint64_t v110;
    uint64_t v111;
    uint64_t v113;
    uint64_t v114;
    int32_t v115;
    v12 = i32(self) & 0x100;
    if (v12 != 0) {
        v12 = i32(self + 0x12D0);
        i = 0;
        if (v12 != 0) {
            v16 = i32(self + 0x1228);
            v17 = 0;
            if (v16 > 0) {
                for (;;) {
                    v23 = i * 0xE8;
                    ++i;
                    v26 = i32(v23 + self + 0x84);
                    v12 = v17 < v26;
                    v17 = v12 != 0 ? v26 : v17;
                    if (i >= v16) {
                        if (v17 == 0) break;
                        j = 0;
                        if (v16 <= 0) break;
                        v12 = j * 4;
                        for (;;) {
                            if (i32(self + v12 + 0x1280) == v16) {
                                v36 = self + j * 0xE8;
                                v12 = v36;
                                if (i32(v36 + 0x84) >= v17) return ret(v12);
                                v40 = i32(v12 + 0x10);
                                v12 = -1;
                                if (v40 == 0) return ret(v12);
                                v42 = 0x3CFDA8;
                                i32(frame.sp + 0x34) = v12;
                                i8(frame.sp + 0x19) = 0;
                                i8(frame.sp) = 0;
                                v47 = 0x3CFDA8;
                                for (;;) {
                                    v49 = v47;
                                    if (i32(v42) == 6) break;
                                    v49 += 0x50;
                                    if (i32(v42 + 0x50) == 6) break;
                                    v42 += 0xA0;
                                    v47 += 0xA0;
                                    if (v42 >= 0x3D14C8) {
                                        v55 = 0x3CFDA8;
                                        call(f_00331DF0, 0x1FD49C, 0x403010 /* "get_award_type: type %d not found!" */, 6, 6, self, 0x3D14C8, v17, v16);
                                        goto L1FD49C;
                                    }
                                }
                                v55 = v49;
L1FD49C:
                                call(f_003A7C70, 0x1FD4AC, frame.sp, v55 + 8, 0x19);
                                i8(frame.sp + 0x18) = 0;
                                i8(frame.sp + 0x19) = 0;
                                i32(frame.sp + 0x34) = i32(v55 + 0x4C);
                                i32(frame.sp + 0x38) = i32(v55);
                                v12 = i32(j * 0xE8 + self + 0xC);
                                v74 = i32(frame.sp + 0x34);
                                v78 = v12 * 0x84 + b;
                                if (v74 < 0) return ret(v12);
                                v79 = i32(v78 + 0x78);
                                v80 = 0;
                                v81 = v79;
                                if (v79 > 0) {
                                    v85 = v80 < 2;
                                    if (v74 < i32(v78 + 0x34)) goto L1FD53C;
                                    v86 = v79;
                                    v87 = v78 + 0x34;
                                    ++v80;
                                    for (;;) {
                                        v87 += 0x3C;
                                        if (v80 >= v86 || i32(frame.sp + 0x34) < i32(v87)) break;
                                        ++v80;
                                    }
                                }
                                v85 = v80 < 2;
L1FD53C:
                                v12 = 2;
                                if (v85 == 0) return ret(v12);
                                if (v81 == v12) {
                                    v79 = 1;
                                    i32(v78 + 0x78) = 1;
                                }
                                v101 = v80 * 0x3C + v78;
                                call(f_003A5ECC, 0x1FD578, v101 + 0x3C, v101, (v79 - v80) * 0x3C);
                                v109 = u64(frame.sp + 8);
                                v110 = u64(frame.sp + 0x10);
                                v111 = u64(frame.sp + 0x18);
                                u64(v101) = u64(frame.sp);
                                u64(v101 + 8) = v109;
                                u64(v101 + 0x10) = v110;
                                u64(v101 + 0x18) = v111;
                                v113 = u64(frame.sp + 0x28);
                                v114 = u64(frame.sp + 0x30);
                                v115 = i32(frame.sp + 0x38);
                                u64(v101 + 0x20) = u64(frame.sp + 0x20);
                                u64(v101 + 0x28) = v113;
                                u64(v101 + 0x30) = v114;
                                i32(v101 + 0x38) = v115;
                                v12 = i32(v78 + 0x78) + 1;
                                i32(v78 + 0x78) = v12;
                                return ret(v12);
                            }
                            ++j;
                            v12 = j * 4;
                            if (j >= v16) return ret(v12);
                        }
                    }
                }
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(001FD368, 0)

static void decomp_001FD638(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v129;
    uint64_t v130;
    uint64_t v131;
    uint64_t v133;
    uint64_t v134;
    int32_t v135;
    int32_t v12;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t i;
    int32_t v42;
    int32_t v45;
    int32_t v61;
    int32_t v63;
    int32_t v67;
    int32_t v69;
    int32_t v75;
    int32_t v94;
    int32_t v98;
    int32_t v99;
    int32_t v100;
    int32_t v101;
    int32_t v105;
    int32_t v106;
    int32_t v107;
    int32_t v121;
    v12 = i32(self) & 0x100;
    if (v12 != 0) {
        v12 = i32(self + 0x12D0);
        if (v12 != 0) {
            v16 = i32(self + 0x1228);
            v17 = -1;
            v18 = 0;
            if (v16 > 0) {
                v12 = v18 * 4;
                for (;;) {
                    if (i32(self + v12 + 0x1280) != 2) {
                        ++v18;
                    } else {
                        v17 = i32(v18 * 0xE8 + self + 0x84) >= 1 ? v18 : v17;
                        ++v18;
                    }
                    v12 = v18 * 4;
                    if (v18 >= v16) {
                        if (v17 < 0) break;
                        i = 0;
                        if (v16 <= 0) break;
                        v12 = i * 4;
                        for (;;) {
                            if (i32(self + v12 + 0x1280) == 1) {
                                v42 = v17 * 0xE8;
                                v45 = i * 0xE8;
                                v12 = self + v45;
                                if (i32(self + v42 + 0x84) >= i32(self + v45 + 0x84)) {
                                    v12 = self + v45;
                                    if (!(f32(self + v45 + 0x94) + 10.0f < f32(self + v42 + 0x94))) return ret(v12);
                                }
                                v61 = i32(v12 + 0x10);
                                v12 = -1;
                                if (v61 == 0) return ret(v12);
                                v63 = 0x3CFDA8;
                                i32(frame.sp + 0x34) = v12;
                                i8(frame.sp + 0x19) = 0;
                                i8(frame.sp) = 0;
                                v67 = 0x3CFDA8;
                                for (;;) {
                                    v69 = v67;
                                    if (i32(v63) == 0) break;
                                    v69 += 0x50;
                                    if (i32(v63 + 0x50) == 0) break;
                                    v63 += 0xA0;
                                    v67 += 0xA0;
                                    if (v63 >= 0x3D14C8) {
                                        v75 = 0x3CFDA8;
                                        call(f_00331DF0, 0x1FD7C4, 0x403010 /* "get_award_type: type %d not found!" */, 0, 0x3D14C8, self, v42);
                                        goto L1FD7C4;
                                    }
                                }
                                v75 = v69;
L1FD7C4:
                                call(f_003A7C70, 0x1FD7D4, frame.sp, v75 + 8, 0x19);
                                i8(frame.sp + 0x18) = 0;
                                i8(frame.sp + 0x19) = 0;
                                i32(frame.sp + 0x34) = i32(v75 + 0x4C);
                                i32(frame.sp + 0x38) = i32(v75);
                                v12 = i32(i * 0xE8 + self + 0xC);
                                v94 = i32(frame.sp + 0x34);
                                v98 = v12 * 0x84 + b;
                                if (v94 < 0) return ret(v12);
                                v99 = i32(v98 + 0x78);
                                v100 = 0;
                                v101 = v99;
                                if (v99 > 0) {
                                    v105 = v100 < 2;
                                    if (v94 < i32(v98 + 0x34)) goto L1FD864;
                                    v106 = v99;
                                    v107 = v98 + 0x34;
                                    ++v100;
                                    for (;;) {
                                        v107 += 0x3C;
                                        if (v100 >= v106 || i32(frame.sp + 0x34) < i32(v107)) break;
                                        ++v100;
                                    }
                                }
                                v105 = v100 < 2;
L1FD864:
                                v12 = 2;
                                if (v105 == 0) return ret(v12);
                                if (v101 == v12) {
                                    v99 = 1;
                                    i32(v98 + 0x78) = 1;
                                }
                                v121 = v100 * 0x3C + v98;
                                call(f_003A5ECC, 0x1FD8A0, v121 + 0x3C, v121, (v99 - v100) * 0x3C);
                                v129 = u64(frame.sp + 8);
                                v130 = u64(frame.sp + 0x10);
                                v131 = u64(frame.sp + 0x18);
                                u64(v121) = u64(frame.sp);
                                u64(v121 + 8) = v129;
                                u64(v121 + 0x10) = v130;
                                u64(v121 + 0x18) = v131;
                                v133 = u64(frame.sp + 0x28);
                                v134 = u64(frame.sp + 0x30);
                                v135 = i32(frame.sp + 0x38);
                                u64(v121 + 0x20) = u64(frame.sp + 0x20);
                                u64(v121 + 0x28) = v133;
                                u64(v121 + 0x30) = v134;
                                i32(v121 + 0x38) = v135;
                                v12 = i32(v98 + 0x78) + 1;
                                i32(v98 + 0x78) = v12;
                                return ret(v12);
                            }
                            ++i;
                            v12 = i * 4;
                            if (i >= v16) return ret(v12);
                        }
                    }
                }
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(001FD638, 0)

static void decomp_001FD960(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v17;
    int32_t v101;
    if (i32(self + 0x127C) != 0) {
        v16 = i32(self + 0x12D0);
        v17 = self + 0x1280;
    } else {
        int32_t v12 = i32(self + 0x1228);
        int32_t v13 = 0;
        if (v12 > 0 && i32(self + 0x122C) > 0) {
            v16 = i32(self + 0x12D0);
            v17 = self + 0x1280;
            ++v13;
            for (;;) {
                if (v13 >= v12 || i32(self + v13 * 4 + 0x122C) <= 0) break;
                ++v13;
            }
        } else {
            v16 = i32(self + 0x12D0);
            v17 = self + 0x1280;
        }
        if (v13 == v12) i32(self + 0x127C) = 1;
    }
    if (v16 == 0) {
        int32_t v24 = i32(self + 0x1228);
        int32_t v25 = 0;
        if (v24 > 0) {
            int32_t v27 = v17;
            if (i32(self + 0x1280) > 0) {
                ++v25;
                for (;;) {
                    v27 += 4;
                    if (v25 >= v24 || i32(v27) <= 0) break;
                    ++v25;
                }
            }
        }
        if (v25 == v24) i32(self + 0x12D0) = 1;
    }
    int32_t v32 = 0x31;
    int32_t v33 = 0x3D14C8;
    int32_t v34 = i32(0x3D14C8);
    for (;;) {
        v32 -= 0xA;
        call_at(v34, 0x1FDA68, self, b);
        call_at(i32(v33 + 4), 0x1FDA78, self, b);
        call_at(i32(v33 + 8), 0x1FDA88, self, b);
        call_at(i32(v33 + 0xC), 0x1FDA98, self, b);
        call_at(i32(v33 + 0x10), 0x1FDAA8, self, b);
        call_at(i32(v33 + 0x14), 0x1FDAB8, self, b);
        call_at(i32(v33 + 0x18), 0x1FDAC8, self, b);
        call_at(i32(v33 + 0x1C), 0x1FDAD8, self, b);
        call_at(i32(v33 + 0x20), 0x1FDAE8, self, b);
        int32_t v97 = i32(v33 + 0x24);
        v33 += 0x28;
        v101 = call_at(v97, 0x1FDAFC, self, b);
        if (v32 < 0) return ret(v101);
        v34 = i32(v33);
    }
}
DECOMP_PORT(001FD960, kDiffNoResult)

static void decomp_001FDB20(void) {
    Frame frame(0x230);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v12;
    int32_t v20;
    int32_t v21;
    int32_t i;
    int32_t v23;
    int32_t v25;
    int32_t v40;
    int32_t v41;
    int32_t v48;
    int32_t j;
    int32_t v52;
    int32_t v59;
    int32_t v60;
    int32_t k;
    int32_t v67;
    int32_t v70;
    int32_t v71;
    int32_t v81;
    int32_t v84;
    int32_t m;
    int32_t v88;
    int32_t v90;
    int32_t v92;
    int32_t n;
    int32_t v95;
    int32_t v96;
    int32_t v98;
    int32_t v100;
    int32_t v101;
    int32_t v105;
    int32_t v106;
    int32_t v109;
    int32_t v111;
    v12 = call(f_00120C50, 0x1FDB44);
    call(f_00120D40, 0x1FDB50, v12 - 1, frame.sp);
    v20 = 0;
    if (c > 0) {
        v21 = i32(frame.sp + 0x1E0);
        for (;;) {
            i = 0;
            if (v21 <= 0) {
                v23 = v20 + 1;
            } else {
                v23 = v20 + 1;
                for (;;) {
                    v25 = i * 0x10;
                    ++i;
                    if (i32(frame.sp + v25) == i32(v20 * 0x84 + b + 0x7C)) {
                        v40 = i32(frame.sp + v25 + 4);
                        v41 = self + v20 * 0x10;
                        i32(v41 + 0x12D4) = i32(frame.sp + v25 + 8);
                        i32(v41 + 0x12D8) = v40;
                        break;
                    }
                    if (i >= v21) {
                        v20 = v23;
                        goto L1FDBDC;
                    }
                }
            }
            v20 = v23;
L1FDBDC:
            if (v20 >= c) break;
        }
    }
    call(f_00120D10, 0x1FDBF0, frame.sp, kKeep, kKeep, kKeep, v20);
    v48 = i32(frame.sp + 0x1E0);
    if (v48 != 0) {
        v59 = 0;
        if (c > 0) {
            v60 = v48;
            for (;;) {
                k = 0;
                if (v60 <= 0) {
                    v67 = v59 + 1;
                } else {
                    v67 = v59 + 1;
                    v70 = v59 * 0x84;
                    for (;;) {
                        v71 = k * 0x10;
                        ++k;
                        if (i32(frame.sp + v71) == i32(v70 + b + 0x7C)) {
                            v81 = v59 * 0x10;
                            v84 = i32(frame.sp + v71 + 4);
                            i32(self + v81 + 0x12DC) = i32(frame.sp + v71 + 8);
                            i32(self + v81 + 0x12E0) = v84;
                            break;
                        }
                        v70 = v59 * 0x84;
                        if (k >= v60) {
                            v59 = v67;
                            goto L1FDCD8;
                        }
                    }
                }
                v59 = v67;
L1FDCD8:
                v48 = v59 < c;
                if (v48 == 0) break;
            }
        }
        m = 0;
        v88 = 0;
        if (c > 0) {
            for (;;) {
                v90 = m * 0x10;
                ++m;
                v92 = i32(self + v90 + 0x12DC);
                v48 = v88 < v92;
                v88 = v48 != 0 ? v92 : v88;
                if (m >= c) break;
            }
        }
        n = 0;
        v95 = 0 < c;
        v96 = 1;
        if (v95 != 0) {
            for (;;) {
                v98 = 0;
                if (c <= 0) {
                    v100 = v96 + 1;
                } else {
                    v100 = v96 + 1;
                    v101 = v98 * 0x10;
                    for (;;) {
                        ++v98;
                        if (i32(self + v101 + 0x12DC) == v88) {
                            ++n;
                            i32(self + v101 + 0x12E0) = v96;
                        }
                        v48 = v98 < c;
                        v101 = v98 * 0x10;
                        if (v48 == 0) {
                            v95 = n < c;
                            break;
                        }
                    }
                }
                v105 = v88;
                v96 = v100;
                v88 = -1;
                v106 = 0;
                if (c > 0) {
                    v48 = v106 * 0x10;
                    for (;;) {
                        v109 = i32(self + v48 + 0x12DC);
                        v111 = v109 < v88;
                        if (v109 < v105) v88 = v111 == 0 ? v109 : v88;
                        ++v106;
                        v48 = v106 * 0x10;
                        if (v106 >= c) break;
                    }
                }
                if (v95 == 0) break;
            }
        }
    } else {
        v48 = v48 < c;
        j = 0;
        if (v48 != 0) {
            for (;;) {
                v52 = j * 0x10;
                i32(self + v52 + 0x12DC) = 0xF4240;
                ++j;
                v48 = j < c;
                i32(self + v52 + 0x12E0) = 0x64;
                if (v48 == 0) break;
            }
        }
    }
    return ret(v48);
}
DECOMP_PORT(001FDB20, kDiffNoResult)

static void decomp_001FDDE0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v130;
    int32_t v131;
    int32_t v134;
    int32_t v135;
    int32_t v8;
    int32_t v9;
    int32_t v136;
    int32_t v137;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t i;
    int32_t v19;
    int32_t v22;
    int32_t v24;
    int32_t v153;
    int32_t v154;
    int32_t v156;
    int32_t v29;
    int32_t v167;
    int32_t v41;
    int32_t v42;
    int32_t v43;
    int32_t v170;
    int32_t v45;
    int32_t v46;
    int32_t v172;
    int32_t v50;
    Num r51;
    int32_t v179;
    int32_t v59;
    Num r60;
    int32_t v69;
    Num r70;
    int32_t v78;
    Num r80;
    int32_t v88;
    Num r90;
    int32_t v98;
    Num r100;
    int32_t v109;
    Num r115;
    int32_t v121;
    int32_t v123;
    int32_t v124;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp) = 0;
    v8 = i32(self + 0x26280);
    v9 = 0;
    if (v8 > 0) {
        v15 = v9 * 0x1314;
        for (;;) {
            v16 = v15 + self;
            v17 = i32(v16 + 0x1228);
            i = 0;
            if (v17 <= 0) {
                ++v9;
            } else {
                v19 = v9 + 1;
                v22 = i * 0xE8;
                for (;;) {
                    v24 = v16 + v22 + 8;
                    ++i;
                    if (i32(v24 + 8) != 0) {
                        v29 = frame.sp + i32(v24 + 4) * 4;
                        f32(v29) = max(f32(v29), f32(v24 + 0xA8));
                    }
                    v22 = i * 0xE8;
                    if (i >= v17) {
                        v9 = v19;
                        break;
                    }
                }
            }
            v15 = v9 * 0x1314;
            if (v9 >= v8) break;
        }
    }
    v41 = -1;
    v42 = -1;
    v43 = 0;
    if (c <= 0) {
        v109 = v42 * 4;
    } else {
        v45 = frame.sp;
        v46 = c & 3;
        if (c > 0) {
            if (v46 == 0) goto L1FDF98;
            if (v46 >= 2) {
                if (v46 < 3) {
                    v50 = v41 * 4;
                    if (v41 < 0) goto L1FDEFC;
                } else {
                    v41 = 0;
                    v45 += 4;
                    ++v43;
                    v50 = 0;
                }
                r51 = f32(v45);
                if (!(r51 < f32(frame.sp + v50))) {
                    if (v42 >= 0 && !(r51 < f32(frame.sp + v42 * 4))) {
                        v45 += 4;
                        goto L1FDF30;
                    }
                    v42 = v43;
                    goto L1FDF2C;
                }
L1FDEFC:
                v42 = v41;
                v41 = v43;
L1FDF2C:
                v45 += 4;
L1FDF30:
                ++v43;
            }
        }
        v59 = v41 * 4;
        if (v41 >= 0) {
            r60 = f32(v45);
            if (!(r60 < f32(frame.sp + v59))) {
                if (v42 >= 0 && !(r60 < f32(frame.sp + v42 * 4))) {
                    ++v43;
                    goto L1FDF8C;
                }
                v42 = v43;
                goto L1FDF88;
            }
        }
        v42 = v41;
        v41 = v43;
L1FDF88:
        ++v43;
L1FDF8C:
        v45 += 4;
        if (v43 >= c) goto L1FE104;
L1FDF98:
        for (;;) {
            v69 = v41 * 4;
            if (v41 >= 0) {
                r70 = f32(v45);
                if (!(r70 < f32(frame.sp + v69))) {
                    if (v42 >= 0 && !(r70 < f32(frame.sp + v42 * 4))) goto L1FDFEC;
                    v42 = v43;
                    goto L1FDFEC;
                }
            }
            v42 = v41;
            v41 = v43;
L1FDFEC:
            v78 = v43 + 1;
            if (v41 >= 0) {
                r80 = f32(v45 + 4);
                if (!(r80 < f32(frame.sp + v41 * 4))) {
                    if (v42 >= 0 && !(r80 < f32(frame.sp + v42 * 4))) goto L1FE044;
                    v42 = v78;
                    goto L1FE044;
                }
            }
            v42 = v41;
            v41 = v78;
L1FE044:
            v88 = v43 + 2;
            if (v41 >= 0) {
                r90 = f32(v45 + 8);
                if (!(r90 < f32(frame.sp + v41 * 4))) {
                    if (v42 >= 0 && !(r90 < f32(frame.sp + v42 * 4))) goto L1FE09C;
                    v42 = v88;
                    goto L1FE09C;
                }
            }
            v42 = v41;
            v41 = v88;
L1FE09C:
            v98 = v43 + 3;
            if (v41 >= 0) {
                r100 = f32(v45 + 0xC);
                if (!(r100 < f32(frame.sp + v41 * 4))) {
                    if (v42 >= 0 && !(r100 < f32(frame.sp + v42 * 4))) {
                        v43 += 4;
                        goto L1FE0F8;
                    }
                    v42 = v98;
                    goto L1FE0F4;
                }
            }
            v42 = v41;
            v41 = v98;
L1FE0F4:
            v43 += 4;
L1FE0F8:
            v45 += 0x10;
            if (v43 >= c) break;
        }
L1FE104:
        v109 = v42 * 4;
        if (v42 >= 0) {
            r115 = f32(frame.sp + v109);
            v109 = frame.sp + v41 * 4;
            if (!(f32(v109) < r115 * 0.8f)) {
                v121 = 0;
                v123 = i32(self + 0x26280);
                v124 = 0;
                if (v123 <= 0) {
                    v109 = 0x84;
                } else {
                    v130 = v121 * 0x1314;
                    for (;;) {
                        v131 = v130 + self;
                        v134 = -1;
                        if ((i32(v131) & 0x100) == 0) {
                            v137 = v121 + 1;
                        } else {
                            v135 = i32(v131 + 0x1228);
                            v136 = 0;
                            if (v135 <= 0) {
                                v137 = v121 + 1;
                            } else {
                                v137 = v121 + 1;
                                for (;;) {
                                    if (v134 >= 0 && !(f32(v131 + v136 * 0xE8 + 0xB0) < f32(v134 * 0xE8 + v131 + 0xB0))) {
                                        ++v136;
                                    } else {
                                        v134 = v136;
                                        ++v136;
                                    }
                                    if (v136 >= v135) break;
                                }
                            }
                            v153 = v134 * 0xE8;
                            if (v134 >= 0) {
                                v154 = v131 + v153;
                                v156 = v124 + 1;
                                if (i32(v154 + 0x10) != 0) v124 = i32(v154 + 0xC) == v41 ? v156 : v124;
                            }
                        }
                        v121 = v137;
                        v130 = v121 * 0x1314;
                        if (v121 >= v123) {
                            v109 = 0x84;
                            if (v124 == 0) break;
                            v167 = 0x3CF9E0;
                            v170 = v41 * v109 + b;
                            v109 = i32(0x3CF9E0);
                            for (;;) {
                                if (v109 == 0xD) {
                                    v179 = i32(v167 + 0x28);
                                    break;
                                }
                                v109 = i32(v167 + 0x2C);
                                v172 = v167 + 0x2C;
                                if (v109 != 0xD) {
                                    v167 += 0x58;
                                    if (v167 < 0x3CFDA8) {
                                        v109 = i32(v167);
                                        continue;
                                    }
                                    v109 = call(f_00331DF0, 0x1FE27C, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0xD, 0x3CFDA8, v131, v134, v137);
                                    v167 = 0;
                                } else {
                                    v167 = v172;
                                }
                                v179 = i32(v167 + 0x28);
                                break;
                            }
                            if (v179 < 0) break;
                            v109 = i32(v170 + 0x80);
                            if (v109 == 0) {
                                i32(v170 + 0x80) = v167;
                                break;
                            }
                            v109 = v179 < i32(v109 + 0x28);
                            if (v109 == 0) break;
                            i32(v170 + 0x80) = v167;
                            break;
                        }
                    }
                }
            }
        }
    }
    return ret(v109);
}
DECOMP_PORT(001FDDE0, 0)

static void decomp_001FE2C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7;
    int32_t v8;
    int32_t v9;
    int32_t v71;
    int32_t v11;
    int32_t v73;
    int32_t v75;
    int32_t v15;
    int32_t v16;
    int32_t v18;
    int32_t v82;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v27;
    int32_t v30;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v44;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    int32_t v55;
    int32_t v60;
    v7 = -1;
    v8 = i32(self + 0x26280);
    v9 = 0;
    if (v8 > 0) {
        v11 = self;
        v15 = self + 0x1280;
        if (v8 > 0 && (v8 & 1) == 0) {
            v16 = i32(v11 + 0x12D0);
L1FE394:
            for (;;) {
                v35 = v11 + 0x1314;
                if (v16 != 0) {
                    v36 = i32(v11 + 0x1228);
                    v37 = 0;
                    if (v36 > 0) {
                        v38 = v15;
                        v39 = v37 * 4;
                        for (;;) {
                            if (i32(v38 + v39) != 1) {
                                ++v37;
                            } else {
                                v44 = v37 * 0xE8;
                                v30 = v11 + v44;
                                if (i32(v15 + v44 - 0x1270) == 0) return ret(v30);
                                v30 = i32(v30 + 0xC);
                                if (v7 >= 0 && v7 != v30) return ret(v30);
                                v7 = v30;
                                ++v37;
                            }
                            v39 = v37 * 4;
                            if (v37 >= v36) {
                                v35 = v11 + 0x1314;
                                break;
                            }
                        }
                    }
                }
                v51 = v15 + 0x1314;
                if (i32(v35 + 0x12D0) != 0) {
                    v52 = i32(v35 + 0x1228);
                    v53 = 0;
                    if (v52 > 0) {
                        v55 = v53 * 4;
                        for (;;) {
                            if (i32(v51 + v55) != 1) {
                                ++v53;
                            } else {
                                v60 = v53 * 0xE8;
                                v30 = v35 + v60;
                                if (i32(v51 + v60 - 0x1270) == 0) return ret(v30);
                                v30 = i32(v30 + 0xC);
                                if (v7 >= 0 && v7 != v30) return ret(v30);
                                v7 = v30;
                                ++v53;
                            }
                            v55 = v53 * 4;
                            if (v53 >= v52) break;
                        }
                    }
                }
                v9 += 2;
                v15 += 0x2628;
                v11 += 0x2628;
                if (v9 < v8) goto L1FE390;
                break;
            }
        } else {
            if (i32(v11 + 0x12D0) == 0) {
                ++v9;
            } else {
                v18 = i32(v11 + 0x1228);
                v20 = 0;
                if (v9 < v18) {
                    v21 = v15;
                    v22 = v20 * 4;
                    for (;;) {
                        if (i32(v21 + v22) != 1) {
                            ++v20;
                        } else {
                            v27 = v20 * 0xE8;
                            v30 = v11 + v27;
                            if (i32(v15 + v27 - 0x1270) == 0) return ret(v30);
                            v30 = i32(v30 + 0xC);
                            if (v7 >= 0 && v7 != v30) return ret(v30);
                            v7 = v30;
                            ++v20;
                        }
                        v22 = v20 * 4;
                        if (v20 >= v18) break;
                    }
                }
                ++v9;
            }
            v15 += 0x1314;
            v11 += 0x1314;
            if (v9 < v8) goto L1FE390;
        }
        v30 = 0x84;
        if (v7 < 0) return ret(v30);
        v71 = 0x3CF9E0;
        v73 = v7 * v30 + b;
        v30 = i32(0x3CF9E0);
        for (;;) {
            if (v30 == 0) {
                v82 = i32(v71 + 0x28);
                break;
            }
            v30 = i32(v71 + 0x2C);
            v75 = v71 + 0x2C;
            if (v30 != 0) {
                v71 += 0x58;
                if (v71 < 0x3CFDA8) {
                    v30 = i32(v71);
                    continue;
                }
                v30 = call(f_00331DF0, 0x1FE4DC, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0);
                v71 = 0;
            } else {
                v71 = v75;
            }
            v82 = i32(v71 + 0x28);
            break;
        }
        if (v82 < 0) return ret(v30);
        v30 = i32(v73 + 0x80);
        if (v30 == 0) {
            i32(v73 + 0x80) = v71;
            return ret(v30);
        }
        v30 = v82 < i32(v30 + 0x28);
        if (v30 == 0) return ret(v30);
        i32(v73 + 0x80) = v71;
        return ret(v30);
L1FE390:
        v16 = i32(v11 + 0x12D0);
        goto L1FE394;
    }
    v30 = 0x84;
    return ret(v30);
}
DECOMP_PORT(001FE2C0, 0)

static void decomp_001FE520(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v11;
    int32_t v12;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v26;
    int32_t v29;
    int32_t v37;
    int32_t v39;
    int32_t v44;
    int32_t v46;
    int32_t v49;
    int32_t v55;
    v11 = i32(self + 0x26280);
    v12 = v11 < 3;
    if (v12 == 0) {
        v14 = -1;
        v15 = 0;
        v16 = 0;
        if (c <= 0) {
            v12 = v16 < 3;
        } else {
            v22 = 0;
            for (;;) {
                v23 = 0;
                if (v11 <= 0) {
                    v26 = v15 + 1;
                } else {
                    v24 = v15 * 0x10;
                    v26 = v15 + 1;
                    for (;;) {
                        v29 = v22 * 0x1314;
                        ++v22;
                        v23 = i32(self + (v29 + v24) + 0x12D8) == 1 ? v23 + 1 : v23;
                        if (v22 >= i32(self + 0x26280)) break;
                    }
                }
                v37 = v16 < v23;
                if (v14 >= 0) {
                    v39 = v23 ^ v16;
                    if (v37 == 0) {
                        v14 = v39 == 0 ? -1 : v14;
                        goto L1FE5E8;
                    }
                }
                v14 = v15;
                v16 = v23;
L1FE5E8:
                v15 = v26;
                v22 = 0;
                if (v15 >= c) {
                    v12 = v16 < 3;
                    if (v14 < 0 || v12 != 0) break;
                    v44 = b + v14 * 0x84;
                    v46 = 0x3CF9E0;
                    v12 = i32(0x3CF9E0);
                    for (;;) {
                        if (v12 == 1) {
                            v55 = i32(v46 + 0x28);
                            break;
                        }
                        v12 = i32(v46 + 0x2C);
                        v49 = v46 + 0x2C;
                        if (v12 != 1) {
                            v46 += 0x58;
                            if (v46 < 0x3CFDA8) {
                                v12 = i32(v46);
                                continue;
                            }
                            v12 = call(f_00331DF0, 0x1FE660, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 1, 0x3CFDA8, v23, v22);
                            v46 = 0;
                        } else {
                            v46 = v49;
                        }
                        v55 = i32(v46 + 0x28);
                        break;
                    }
                    if (v55 < 0) break;
                    v12 = i32(v44 + 0x80);
                    if (v12 == 0) {
                        i32(v44 + 0x80) = v46;
                        break;
                    }
                    v12 = v55 < i32(v12 + 0x28);
                    if (v12 == 0) break;
                    i32(v44 + 0x80) = v46;
                    break;
                }
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(001FE520, 0)

static void decomp_001FE6A8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v42;
    int32_t v22;
    int32_t v9 = i32(self + 0x26280);
    int32_t v10 = 0x1314;
    if (v9 != 0) {
        v10 = v9 * v10 - 0x1314;
        int32_t v14 = self + v10;
        if (i32(v14 + 0x12D0) != 0) {
            int32_t v17 = i32(v14 + 0x1228);
            int32_t i = 0;
            if (v17 > 0) {
                v10 = i * 4;
                for (;;) {
                    v22 = i32(v14 + v10 + 0x1280);
                    if (v22 == 1) {
                        int32_t v27 = v14 + i * 0xE8;
                        v10 = v27;
                        if (i32(v27 + 0x10) == 0) break;
                        int32_t v30 = i32(v10 + 0xC);
                        v10 = 0x84;
                        if (i32(v14 + v30 * 0x10 + 0x12E0) == v22) break;
                        int32_t v36 = 0x3CF9E0;
                        int32_t v37 = b + v30 * v10;
                        int32_t v41 = 0x3CF9E0;
                        for (;;) {
                            v10 = i32(v36);
                            v42 = v41;
                            if (v10 == 3) break;
                            v10 = i32(v36 + 0x2C);
                            v42 += 0x2C;
                            if (v10 == 3) break;
                            v36 += 0x58;
                            v41 += 0x58;
                            if (v36 >= 0x3CFDA8) {
                                v10 = call(f_00331DF0, 0x1FE790, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 3, 3, 0x3CFDA8, v17);
                                v42 = 0;
                                break;
                            }
                        }
                        int32_t v49 = i32(v42 + 0x28);
                        if (v49 < 0) break;
                        v10 = i32(v37 + 0x80);
                        if (v10 == 0) {
                            i32(v37 + 0x80) = v42;
                            break;
                        }
                        v10 = v49 < i32(v10 + 0x28);
                        if (v10 == 0) break;
                        i32(v37 + 0x80) = v42;
                        break;
                    }
                    ++i;
                    v10 = i * 4;
                    if (i >= v17) break;
                }
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(001FE6A8, 0)

static void decomp_001FE7E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10;
    int32_t v11;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t i;
    int32_t v21;
    int32_t v24;
    int32_t v26;
    int32_t v31;
    int32_t v37;
    int32_t v49;
    int32_t v50;
    int32_t v52;
    int32_t v53;
    int32_t v54;
    int32_t v57;
    int32_t v60;
    int32_t v66;
    int32_t v71;
    int32_t v77;
    int32_t v80;
    int32_t v85;
    int32_t v87;
    int32_t v91;
    int32_t v93;
    int32_t v95;
    int32_t v99;
    int32_t v101;
    int32_t v103;
    int32_t v107;
    int32_t v112;
    int32_t v115;
    int32_t v116;
    int32_t v123;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp) = 0;
    v10 = i32(self + 0x26280);
    v11 = 0;
    if (v10 > 0) {
        v17 = v11 * 0x1314;
        for (;;) {
            v18 = v17 + self;
            v19 = i32(v18 + 0x1228);
            i = 0;
            if (v19 <= 0) {
                ++v11;
            } else {
                v21 = v11 + 1;
                v24 = i * 0xE8;
                for (;;) {
                    v26 = v18 + v24 + 8;
                    ++i;
                    if (i32(v26 + 8) != 0) {
                        v31 = frame.sp + i32(v26 + 4) * 4;
                        i32(v31) = i32(v31) + i32(v26 + 0xB0);
                        v37 = frame.sp + i32(v26 + 4) * 4;
                        i32(v37) = i32(v37) + i32(v26 + 0xB8);
                    }
                    v24 = i * 0xE8;
                    if (i >= v19) {
                        v11 = v21;
                        break;
                    }
                }
            }
            v17 = v11 * 0x1314;
            if (v11 >= v10) break;
        }
    }
    v49 = -1;
    v50 = 0;
    if (c <= 0) {
        v107 = 0x84;
    } else {
        v52 = frame.sp;
        v53 = c & 3;
        if (c > 0) {
            v54 = v49 * 4;
            if (v53 == 0) goto L1FE98C;
            v57 = v49 * 4;
            if (v53 < 2) goto L1FE948;
            v60 = v49 * 4;
            if (v53 >= 3) {
                v52 += 4;
                ++v50;
                v49 = i32(frame.sp - 4) < 0x1E ? -1 : 0;
                v60 = v49 * 4;
            }
            v66 = i32(frame.sp + v60);
            if (v66 < 0x1E) {
                v52 += 4;
            } else {
                if (v49 < 0) {
                    v49 = v50;
                } else {
                    if (v66 >= i32(v52)) {
                        v52 += 4;
                        goto L1FE940;
                    }
                    v49 = v50;
                }
                v52 += 4;
            }
L1FE940:
            ++v50;
        }
        v57 = v49 * 4;
L1FE948:
        v71 = i32(frame.sp + v57);
        if (v71 < 0x1E) {
            ++v50;
        } else {
            if (v49 < 0) {
                v49 = v50;
            } else {
                if (v71 >= i32(v52)) {
                    ++v50;
                    goto L1FE97C;
                }
                v49 = v50;
            }
            ++v50;
        }
L1FE97C:
        v52 += 4;
        if (v50 >= c) goto L1FEA68;
L1FE988:
        for (;;) {
            v54 = v49 * 4;
            break;
        }
L1FE98C:
        v77 = i32(frame.sp + v54);
        v80 = v49 * 4;
        if (v77 >= 0x1E) {
            if (v49 < 0) {
                v49 = v50;
            } else {
                v80 = v49 * 4;
                if (v77 >= i32(v52)) goto L1FE9C0;
                v49 = v50;
            }
            v80 = v49 * 4;
        }
L1FE9C0:
        v85 = i32(frame.sp + v80);
        v87 = v50 + 1;
        if (v85 >= 0x1E) {
            if (v49 < 0) {
                v49 = v87;
            } else {
                v91 = v49 * 4;
                if (v85 >= i32(v52 + 4)) goto L1FE9F4;
                v49 = v87;
            }
        }
        v91 = v49 * 4;
L1FE9F4:
        v93 = i32(frame.sp + v91);
        v95 = v50 + 2;
        if (v93 >= 0x1E) {
            if (v49 < 0) {
                v49 = v95;
            } else {
                v99 = v49 * 4;
                if (v93 >= i32(v52 + 8)) goto L1FEA28;
                v49 = v95;
            }
        }
        v99 = v49 * 4;
L1FEA28:
        v101 = i32(frame.sp + v99);
        v103 = v50 + 3;
        if (v101 >= 0x1E) {
            if (v49 < 0) {
                v49 = v103;
            } else {
                if (v101 >= i32(v52 + 0xC)) {
                    v50 += 4;
                    goto L1FEA5C;
                }
                v49 = v103;
            }
        }
        v50 += 4;
L1FEA5C:
        v52 += 0x10;
        if (v50 < c) goto L1FE988;
L1FEA68:
        v107 = 0x84;
        if (v49 >= 0) {
            v112 = 0x3CF9E0;
            v115 = v49 * v107 + b;
            v107 = i32(0x3CF9E0);
            for (;;) {
                if (v107 == 4) {
                    v123 = i32(v112 + 0x28);
                    break;
                }
                v107 = i32(v112 + 0x2C);
                v116 = v112 + 0x2C;
                if (v107 != 4) {
                    v112 += 0x58;
                    if (v112 < 0x3CFDA8) {
                        v107 = i32(v112);
                        continue;
                    }
                    v107 = call(f_00331DF0, 0x1FEACC, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 4, 0x3CFDA8, v49);
                    v112 = 0;
                } else {
                    v112 = v116;
                }
                v123 = i32(v112 + 0x28);
                break;
            }
            if (v123 >= 0) {
                v107 = i32(v115 + 0x80);
                if (v107 == 0) {
                    i32(v115 + 0x80) = v112;
                } else {
                    v107 = v123 < i32(v107 + 0x28);
                    if (v107 != 0) i32(v115 + 0x80) = v112;
                }
            }
        }
    }
    return ret(v107);
}
DECOMP_PORT(001FE7E0, 0)

static void decomp_001FEB10(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v66;
    int32_t v68;
    int32_t v70;
    int32_t v72;
    int32_t v10;
    int32_t v11;
    int32_t v12;
    int32_t v74;
    int32_t v76;
    int32_t v18;
    int32_t v20;
    int32_t v21;
    int32_t i;
    int32_t v26;
    int32_t v29;
    int32_t v96;
    int32_t v33;
    int32_t v99;
    int32_t v36;
    int32_t v100;
    int32_t v107;
    int32_t v46;
    int32_t v47;
    int32_t v48;
    int32_t v51;
    int32_t v52;
    int32_t v55;
    int32_t v57;
    int32_t v60;
    int32_t v61;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp) = 0;
    v10 = i32(self + 0x26280);
    v11 = 0;
    if (v10 > 0) {
        v12 = v10;
        v10 = v11 * 0x1314;
        for (;;) {
            v18 = v10 + self;
            v20 = v11 + 1;
            if (i32(v18 + 0x12D0) != 0) {
                v21 = i32(v18 + 0x1228);
                i = 0;
                if (v21 > 0) {
                    v20 = v11 + 1;
                    v26 = i * 0xE8;
                    for (;;) {
                        v29 = i * 4;
                        if (i32(v18 + v26 + 0x10) != 0) {
                            v33 = v18 + v26;
                            if (i32(v18 + v29 + 0x1280) == 1) {
                                v36 = frame.sp + i32(v33 + 0xC) * 4;
                                i32(v36) = i32(v36) + 1;
                                break;
                            }
                        }
                        ++i;
                        v26 = i * 0xE8;
                        if (i >= v21) {
                            v11 = v20;
                            goto L1FEBDC;
                        }
                    }
                }
            }
            v11 = v20;
L1FEBDC:
            v10 = v11 * 0x1314;
            if (v11 >= v12) break;
        }
    }
    v46 = -1;
    v47 = 0;
    v48 = 0;
    if (c > 0) {
        v51 = frame.sp;
        v52 = c & 3;
        if (c > 0) {
            if (v52 == 0) {
                v61 = i32(v51);
                goto L1FECBC;
            }
            if (v52 < 2) {
                v60 = i32(v51);
                goto L1FEC7C;
            }
            if (v52 < 3) {
                v57 = i32(v51);
            } else {
                v55 = i32(frame.sp);
                v51 += 4;
                if (v48 < v55) {
                    v47 = v55;
                    v46 = 0;
                }
                ++v48;
                v57 = i32(v51);
            }
            if (v47 >= v57) {
                if (v57 != v47) {
                    v51 += 4;
                    goto L1FEC74;
                }
                v46 = v46 >= 0 ? -1 : v46;
            } else {
                v47 = v57;
                v46 = v48;
            }
            v51 += 4;
L1FEC74:
            ++v48;
        }
        v60 = i32(v51);
L1FEC7C:
        if (v47 >= v60) {
            if (v60 != v47) {
                ++v48;
                goto L1FECA8;
            }
            v46 = v46 >= 0 ? -1 : v46;
        } else {
            v47 = v60;
            v46 = v48;
        }
        ++v48;
L1FECA8:
        v10 = v48 < c;
        v51 += 4;
        if (v10 == 0) goto L1FED78;
L1FECB8:
        for (;;) {
            v61 = i32(v51);
            break;
        }
L1FECBC:
        if (v47 >= v61) {
            if (v61 != v47) {
                v66 = i32(v51 + 4);
                goto L1FECE8;
            }
            v46 = v46 >= 0 ? -1 : v46;
        } else {
            v47 = v61;
            v46 = v48;
        }
        v66 = i32(v51 + 4);
L1FECE8:
        v68 = v48 + 1;
        if (v47 >= v66) {
            if (v66 != v47) {
                v70 = i32(v51 + 8);
                goto L1FED14;
            }
            v46 = v46 >= 0 ? -1 : v46;
        } else {
            v46 = v68;
            v47 = v66;
        }
        v70 = i32(v51 + 8);
L1FED14:
        v72 = v48 + 2;
        if (v47 >= v70) {
            if (v70 != v47) {
                v74 = i32(v51 + 0xC);
                goto L1FED40;
            }
            v46 = v46 >= 0 ? -1 : v46;
        } else {
            v46 = v72;
            v47 = v70;
        }
        v74 = i32(v51 + 0xC);
L1FED40:
        v76 = v48 + 3;
        if (v47 >= v74) {
            if (v74 != v47) {
                v48 += 4;
                goto L1FED6C;
            }
            v46 = v46 >= 0 ? -1 : v46;
        } else {
            v46 = v76;
            v47 = v74;
        }
        v48 += 4;
L1FED6C:
        v10 = v48 < c;
        v51 += 0x10;
        if (v10 != 0) goto L1FECB8;
L1FED78:
        if (v46 >= 0) {
            v10 = 0x84;
            if (i32(self + (v46 * 0x10 + i32(self + 0x26280) * 0x1314) - 0x34) != 1) {
                v96 = 0x3CF9E0;
                v99 = v46 * v10 + b;
                v10 = i32(0x3CF9E0);
                for (;;) {
                    if (v10 == 5) {
                        v107 = i32(v96 + 0x28);
                        break;
                    }
                    v10 = i32(v96 + 0x2C);
                    v100 = v96 + 0x2C;
                    if (v10 != 5) {
                        v96 += 0x58;
                        if (v96 < 0x3CFDA8) {
                            v10 = i32(v96);
                            continue;
                        }
                        v10 = call(f_00331DF0, 0x1FEE0C, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 5, 0x3CFDA8, v46, v51, v47, -1);
                        v96 = 0;
                    } else {
                        v96 = v100;
                    }
                    v107 = i32(v96 + 0x28);
                    break;
                }
                if (v107 >= 0) {
                    v10 = i32(v99 + 0x80);
                    if (v10 == 0) {
                        i32(v99 + 0x80) = v96;
                    } else {
                        v10 = v107 < i32(v10 + 0x28);
                        if (v10 != 0) i32(v99 + 0x80) = v96;
                    }
                }
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(001FEB10, 0)

static void decomp_001FEE50(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v51;
    int32_t v58;
    int32_t v7 = i32(self + 0x26280);
    int32_t v8 = 0x1314;
    if (v7 != 0) {
        int32_t v9 = -1;
        int32_t v13 = -1;
        int32_t i = 0;
        v8 = v7 * v8 - 0x1314;
        int32_t v15 = self + v8;
        if (c > 0) {
            v8 = i * 0x10;
            for (;;) {
                int32_t v20 = i32(v15 + v8 + 0x12E0);
                if (v20 != 1) {
                    v13 = v20 == 2 ? i : v13;
                } else {
                    v9 = i;
                }
                ++i;
                v8 = i * 0x10;
                if (i >= c) {
                    if (v9 < 0 || v13 < 0) break;
                    v8 = i32(v15 + v13 * 0x10 + 0x12DC) < to_int(to_float(i32(v15 + v9 * 0x10 + 0x12DC)) * 0.95f);
                    if (v8 != 0) break;
                    int32_t v46 = 0x3CF9E0;
                    int32_t v49 = v13 * 0x84 + b;
                    v8 = i32(0x3CF9E0);
                    for (;;) {
                        if (v8 == 6) {
                            v58 = i32(v46 + 0x28);
                            break;
                        }
                        v8 = i32(v46 + 0x2C);
                        v51 = v46 + 0x2C;
                        if (v8 != 6) {
                            v46 += 0x58;
                            if (v46 < 0x3CFDA8) {
                                v8 = i32(v46);
                                continue;
                            }
                            v8 = call(f_00331DF0, 0x1FEF7C, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 6, 0x3CFDA8, i, v15 + 0x12E0, v13, v9);
                            v46 = 0;
                        } else {
                            v46 = v51;
                        }
                        v58 = i32(v46 + 0x28);
                        break;
                    }
                    if (v58 < 0) break;
                    v8 = i32(v49 + 0x80);
                    if (v8 == 0) {
                        i32(v49 + 0x80) = v46;
                        break;
                    }
                    v8 = v58 < i32(v8 + 0x28);
                    if (v8 == 0) break;
                    i32(v49 + 0x80) = v46;
                    break;
                }
            }
        }
    }
    return ret(v8);
}
DECOMP_PORT(001FEE50, 0)

static void decomp_001FEFC0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v64;
    int32_t v65;
    int32_t v66;
    int32_t v3;
    int32_t v7;
    int32_t v71;
    int32_t v12;
    int32_t i;
    int32_t v77;
    int32_t v15;
    int32_t v79;
    int32_t v80;
    int32_t v81;
    int32_t v86;
    int32_t v33;
    int32_t v98;
    int32_t v101;
    int32_t v102;
    int32_t v41;
    int32_t v43;
    int32_t v109;
    int32_t v47;
    int32_t v48;
    int32_t v51;
    int32_t v52;
    int32_t v57;
    v3 = self;
    v7 = v3 + 0x20000;
    if (i32(v7 + 0x6280) >= 2) {
        v12 = -1;
        i = 0;
        if (c > 0) {
            v15 = v3 + 0x12E0;
            for (;;) {
                v12 = i32(v15 + (i * 0x10 + i32(v3 + 0x26280) * 0x1314) - 0x1314) == 1 ? i : v12;
                ++i;
                v7 = i < c;
                if (v7 == 0) {
                    if (v12 < 0) break;
                    v33 = i32(v3 + 0x26280);
                    v7 = i32(v3 + (i * 0x10 + v33 * 0x1314) - 0x38);
                    if (v7 == 0) break;
                    v41 = 0;
                    if (v33 > 0) {
                        v43 = v3;
                        v47 = v3 + 0x1280;
                        if (v33 > 0 && (v33 & 1) == 0) {
                            v48 = i32(v43 + 0x12D0);
L1FF114:
                            for (;;) {
                                v64 = v43 + 0x1314;
                                if (v48 != 0) {
                                    v15 = i32(v43 + 0x1228);
                                    v65 = 0;
                                    if (v15 > 0) {
                                        v3 = v47;
                                        v66 = v65 * 4;
                                        for (;;) {
                                            if (i32(v3 + v66) != 1) {
                                                ++v65;
                                            } else {
                                                v71 = v65 * 0xE8;
                                                v7 = v43 + v71;
                                                if (i32(v47 + v71 - 0x1270) != 0) return ret(v7);
                                                ++v65;
                                                if (i32(v7 + 0xC) == v12) return ret(v7);
                                            }
                                            v66 = v65 * 4;
                                            if (v65 >= v15) {
                                                v64 = v43 + 0x1314;
                                                break;
                                            }
                                        }
                                    }
                                }
                                v77 = v47 + 0x1314;
                                v79 = v41 + 1;
                                if (i32(v64 + 0x12D0) != 0) {
                                    v15 = i32(v64 + 0x1228);
                                    v80 = 0;
                                    if (v15 > 0) {
                                        v3 = v77;
                                        v81 = v80 * 4;
                                        for (;;) {
                                            if (i32(v3 + v81) != 1) {
                                                ++v80;
                                            } else {
                                                v86 = v80 * 0xE8;
                                                v7 = v64 + v86;
                                                if (i32(v77 + v86 - 0x1270) != 0) return ret(v7);
                                                ++v80;
                                                if (i32(v7 + 0xC) == v12) return ret(v7);
                                            }
                                            v81 = v80 * 4;
                                            if (v80 >= v15) break;
                                        }
                                    }
                                }
                                v41 = v79 + 1;
                                v47 += 0x2628;
                                v43 += 0x2628;
                                if (v41 < v33) break;
                                goto L1FF1E8;
                            }
                        } else {
                            if (i32(v43 + 0x12D0) == 0) {
                                ++v41;
                            } else {
                                v15 = i32(v43 + 0x1228);
                                v51 = 0;
                                if (v41 < v15) {
                                    v3 = v47;
                                    v52 = v51 * 4;
                                    for (;;) {
                                        if (i32(v3 + v52) != 1) {
                                            ++v51;
                                        } else {
                                            v57 = v51 * 0xE8;
                                            v7 = v43 + v57;
                                            if (i32(v47 + v57 - 0x1270) != 0) return ret(v7);
                                            ++v51;
                                            if (i32(v7 + 0xC) == v12) return ret(v7);
                                        }
                                        v52 = v51 * 4;
                                        if (v51 >= v15) break;
                                    }
                                }
                                ++v41;
                            }
                            v47 += 0x1314;
                            v43 += 0x1314;
                            if (v41 >= v33) goto L1FF1E8;
                        }
                        v48 = i32(v43 + 0x12D0);
                        goto L1FF114;
                    }
L1FF1E8:
                    v98 = 0x3CF9E0;
                    v101 = v12 * 0x84 + b;
                    v7 = i32(0x3CF9E0);
                    for (;;) {
                        if (v7 == 7) {
                            v109 = i32(v98 + 0x28);
                            break;
                        }
                        v7 = i32(v98 + 0x2C);
                        v102 = v98 + 0x2C;
                        if (v7 != 7) {
                            v98 += 0x58;
                            if (v98 < 0x3CFDA8) {
                                v7 = i32(v98);
                                continue;
                            }
                            v7 = call(f_00331DF0, 0x1FF244, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 7, 0x3CFDA8, v3, v15);
                            v98 = 0;
                        } else {
                            v98 = v102;
                        }
                        v109 = i32(v98 + 0x28);
                        break;
                    }
                    if (v109 < 0) break;
                    v7 = i32(v101 + 0x80);
                    if (v7 == 0) {
                        i32(v101 + 0x80) = v98;
                        break;
                    }
                    v7 = v109 < i32(v7 + 0x28);
                    if (v7 == 0) break;
                    i32(v101 + 0x80) = v98;
                    break;
                }
            }
        }
    }
    return ret(v7);
}
DECOMP_PORT(001FEFC0, 0)

static void decomp_001FF288(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v51;
    int32_t v58;
    int32_t v8 = i32(self + 0x26280);
    int32_t v9 = v8 < 2;
    if (v9 == 0) {
        int32_t v12 = -1;
        int32_t i = 0;
        v9 = self + v8 * 0x1314 - 0x2628;
        if (c > 0) {
            int32_t v19 = v9 + 0x12E0;
            v9 = i * 0x10;
            for (;;) {
                v12 = i32(v19 + v9) == 1 ? i : v12;
                ++i;
                v9 = i * 0x10;
                if (i >= c) {
                    if (v12 < 0) break;
                    int32_t v28 = -1;
                    int32_t j = 0;
                    v9 = self + i32(self + 0x26280) * 0x1314 - 0x1314;
                    if (c <= 0) break;
                    int32_t v35 = v9 + 0x12E0;
                    v9 = j * 0x10;
                    for (;;) {
                        v28 = i32(v35 + v9) == 1 ? j : v28;
                        ++j;
                        v9 = j * 0x10;
                        if (j >= c) {
                            if (v28 < 0) return ret(v9);
                            v9 = 0x84;
                            if (v28 == v12) return ret(v9);
                            int32_t v46 = 0x3CF9E0;
                            int32_t v49 = v12 * v9 + b;
                            v9 = i32(0x3CF9E0);
                            for (;;) {
                                if (v9 == 8) {
                                    v58 = i32(v46 + 0x28);
                                    break;
                                }
                                v9 = i32(v46 + 0x2C);
                                v51 = v46 + 0x2C;
                                if (v9 != 8) {
                                    v46 += 0x58;
                                    if (v46 < 0x3CFDA8) {
                                        v9 = i32(v46);
                                        continue;
                                    }
                                    v9 = call(f_00331DF0, 0x1FF3BC, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 8, 0x3CFDA8, j, v28, v12, self);
                                    v46 = 0;
                                } else {
                                    v46 = v51;
                                }
                                v58 = i32(v46 + 0x28);
                                break;
                            }
                            if (v58 < 0) return ret(v9);
                            v9 = i32(v49 + 0x80);
                            if (v9 == 0) {
                                i32(v49 + 0x80) = v46;
                                return ret(v9);
                            }
                            v9 = v58 < i32(v9 + 0x28);
                            if (v9 == 0) return ret(v9);
                            i32(v49 + 0x80) = v46;
                            return ret(v9);
                        }
                    }
                }
            }
        }
    }
    return ret(v9);
}
DECOMP_PORT(001FF288, 0)

static void decomp_001FF400(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v51;
    int32_t v58;
    int32_t v8 = i32(self + 0x26280);
    int32_t v9 = v8 < 2;
    if (v9 == 0) {
        int32_t v12 = -1;
        int32_t i = 0;
        v9 = self + v8 * 0x1314 - 0x2628;
        if (c > 0) {
            int32_t v19 = v9 + 0x12E0;
            v9 = i * 0x10;
            for (;;) {
                v12 = i32(v19 + v9) == 1 ? i : v12;
                ++i;
                v9 = i * 0x10;
                if (i >= c) {
                    if (v12 < 0) break;
                    int32_t v28 = -1;
                    int32_t j = 0;
                    v9 = self + i32(self + 0x26280) * 0x1314 - 0x1314;
                    if (c <= 0) break;
                    int32_t v35 = v9 + 0x12E0;
                    v9 = j * 0x10;
                    for (;;) {
                        v28 = i32(v35 + v9) == 1 ? j : v28;
                        ++j;
                        v9 = j * 0x10;
                        if (j >= c) {
                            if (v28 < 0) return ret(v9);
                            v9 = 0x84;
                            if (v28 == v12) return ret(v9);
                            int32_t v46 = 0x3CF9E0;
                            int32_t v49 = v28 * v9 + b;
                            v9 = i32(0x3CF9E0);
                            for (;;) {
                                if (v9 == 9) {
                                    v58 = i32(v46 + 0x28);
                                    break;
                                }
                                v9 = i32(v46 + 0x2C);
                                v51 = v46 + 0x2C;
                                if (v9 != 9) {
                                    v46 += 0x58;
                                    if (v46 < 0x3CFDA8) {
                                        v9 = i32(v46);
                                        continue;
                                    }
                                    v9 = call(f_00331DF0, 0x1FF534, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 9, 0x3CFDA8, j, v28, self, v12);
                                    v46 = 0;
                                } else {
                                    v46 = v51;
                                }
                                v58 = i32(v46 + 0x28);
                                break;
                            }
                            if (v58 < 0) return ret(v9);
                            v9 = i32(v49 + 0x80);
                            if (v9 == 0) {
                                i32(v49 + 0x80) = v46;
                                return ret(v9);
                            }
                            v9 = v58 < i32(v9 + 0x28);
                            if (v9 == 0) return ret(v9);
                            i32(v49 + 0x80) = v46;
                            return ret(v9);
                        }
                    }
                }
            }
        }
    }
    return ret(v9);
}
DECOMP_PORT(001FF400, 0)

static void decomp_001FF578(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v101;
    int32_t v108;
    int32_t v8 = i32(self + 0x26280);
    int32_t v9 = v8 < 2;
    if (v9 == 0) {
        int32_t v12 = -1;
        int32_t v16 = -1;
        int32_t i = 0;
        v9 = self + v8 * 0x1314 - 0x2628;
        if (c > 0) {
            int32_t v20 = v9 + 0x12E0;
            v9 = i * 0x10;
            for (;;) {
                int32_t v23 = i32(v20 + v9);
                if (v23 != 1) {
                    v16 = v23 == 2 ? i : v16;
                } else {
                    v12 = i;
                }
                ++i;
                v9 = i * 0x10;
                if (i >= c) {
                    if (v12 < 0 || v16 < 0) break;
                    int32_t v32 = -1;
                    int32_t v34 = -1;
                    int32_t j = 0;
                    v9 = self + i32(self + 0x26280) * 0x1314 - 0x1314;
                    if (c <= 0) break;
                    int32_t v40 = v9 + 0x12E0;
                    v9 = j * 0x10;
                    for (;;) {
                        int32_t v43 = i32(v40 + v9);
                        if (v43 != 1) {
                            v34 = v43 == 2 ? j : v34;
                        } else {
                            v32 = j;
                        }
                        ++j;
                        v9 = j * 0x10;
                        if (j >= c) {
                            if (v32 < 0 || v34 < 0) return ret(v9);
                            v9 = 0x20000;
                            if (v32 != v12) return ret(v9);
                            int32_t v52 = v32 * 0x10;
                            int32_t v53 = i32(self + v9 + 0x6280);
                            int32_t v58 = v16 * 0x10;
                            int32_t v62 = v53 * 0x1314 - 0x2628;
                            v9 = v53 - 1;
                            if (to_int(to_float(i32(self + (v52 + v62) + 0x12DC)) * 0.8f) < i32(self + (v58 + v62) + 0x12DC)) return ret(v9);
                            int32_t v80 = v9 * 0x1314;
                            v9 = 0x84;
                            if (i32(self + (v58 + v80) + 0x12DC) < to_int(to_float(i32(self + (v52 + v80) + 0x12DC)) * 0.95f)) return ret(v9);
                            int32_t v96 = 0x3CF9E0;
                            int32_t v99 = v32 * v9 + b;
                            v9 = i32(0x3CF9E0);
                            for (;;) {
                                if (v9 == 0xA) {
                                    v108 = i32(v96 + 0x28);
                                    break;
                                }
                                v9 = i32(v96 + 0x2C);
                                v101 = v96 + 0x2C;
                                if (v9 != 0xA) {
                                    v96 += 0x58;
                                    if (v96 < 0x3CFDA8) {
                                        v9 = i32(v96);
                                        continue;
                                    }
                                    v9 = call(f_00331DF0, 0x1FF784, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0xA, 0x3CFDA8, v53, v58, self, v52, v16);
                                    v96 = 0;
                                } else {
                                    v96 = v101;
                                }
                                v108 = i32(v96 + 0x28);
                                break;
                            }
                            if (v108 < 0) return ret(v9);
                            v9 = i32(v99 + 0x80);
                            if (v9 == 0) {
                                i32(v99 + 0x80) = v96;
                                return ret(v9);
                            }
                            v9 = v108 < i32(v9 + 0x28);
                            if (v9 == 0) return ret(v9);
                            i32(v99 + 0x80) = v96;
                            return ret(v9);
                        }
                    }
                }
            }
        }
    }
    return ret(v9);
}
DECOMP_PORT(001FF578, 0)

static void decomp_001FF7C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v5;
    int32_t v70;
    int32_t v7;
    int32_t v11;
    int32_t v75;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v82;
    int32_t v19;
    int32_t v23;
    int32_t v87;
    int32_t v28;
    int32_t v35;
    int32_t v40;
    int32_t v108;
    int32_t v111;
    int32_t v112;
    int32_t v51;
    int32_t v119;
    int32_t v58;
    int32_t v63;
    v5 = self + 0x20000;
    v7 = i32(v5 + 0x6280);
    if (v7 != 0) {
        v11 = -1;
        v15 = -1;
        v16 = 0;
        v5 = v7 * 0x1314 - 0x1314;
        v17 = self + v5;
        if (c > 0) {
            v19 = c & 3;
            if (c > 0) {
                if (v19 == 0) goto L1FF8F8;
                if (v19 >= 2) {
                    if (v19 < 3) {
                        v23 = v17 + 0x12DC;
                        if (v11 < 0) goto L1FF85C;
                    } else {
                        v11 = 0;
                        ++v16;
                        v23 = v17 + 0x12DC;
                    }
                    v28 = i32(v23 + v16 * 0x10);
                    if (v28 >= i32(v23 + v11 * 0x10)) {
                        if (v15 >= 0 && v28 >= i32(v23 + v15 * 0x10)) {
                            ++v16;
                            goto L1FF88C;
                        }
                        v15 = v16;
                        goto L1FF888;
                    }
L1FF85C:
                    v15 = v11;
                    v11 = v16;
L1FF888:
                    ++v16;
                }
            }
L1FF88C:
            v35 = v17 + 0x12DC;
            if (v11 >= 0) {
                v40 = i32(v35 + v16 * 0x10);
                if (v40 >= i32(v35 + v11 * 0x10)) {
                    if (v15 >= 0 && v40 >= i32(v35 + v15 * 0x10)) {
                        ++v16;
                        goto L1FF8E8;
                    }
                    v15 = v16;
                    goto L1FF8E4;
                }
            }
            v15 = v11;
            v11 = v16;
L1FF8E4:
            ++v16;
L1FF8E8:
            v5 = v16 < c;
            if (v5 == 0) goto L1FFA74;
L1FF8F8:
            for (;;) {
                v35 = v17 + 0x12DC;
                if (v11 >= 0) {
                    v51 = i32(v35 + v16 * 0x10);
                    if (v51 >= i32(v35 + v11 * 0x10)) {
                        if (v15 >= 0 && v51 >= i32(v35 + v15 * 0x10)) goto L1FF950;
                        v15 = v16;
                        goto L1FF950;
                    }
                }
                v15 = v11;
                v11 = v16;
L1FF950:
                v58 = v16 + 1;
                if (v11 >= 0) {
                    v35 = v17 + 0x12DC;
                    v63 = i32(v35 + v58 * 0x10);
                    if (v63 >= i32(v35 + v11 * 0x10)) {
                        if (v15 >= 0 && v63 >= i32(v35 + v15 * 0x10)) goto L1FF9AC;
                        v15 = v58;
                        goto L1FF9AC;
                    }
                }
                v15 = v11;
                v11 = v58;
L1FF9AC:
                v70 = v16 + 2;
                if (v11 >= 0) {
                    v35 = v17 + 0x12DC;
                    v75 = i32(v35 + v70 * 0x10);
                    if (v75 >= i32(v35 + v11 * 0x10)) {
                        if (v15 >= 0 && v75 >= i32(v35 + v15 * 0x10)) goto L1FFA08;
                        v15 = v70;
                        goto L1FFA08;
                    }
                }
                v15 = v11;
                v11 = v70;
L1FFA08:
                v82 = v16 + 3;
                if (v11 >= 0) {
                    v35 = v17 + 0x12DC;
                    v87 = i32(v35 + v82 * 0x10);
                    if (v87 >= i32(v35 + v11 * 0x10)) {
                        if (v15 >= 0 && v87 >= i32(v35 + v15 * 0x10)) {
                            v16 += 4;
                            goto L1FFA68;
                        }
                        v15 = v82;
                        goto L1FFA64;
                    }
                }
                v15 = v11;
                v11 = v82;
L1FFA64:
                v16 += 4;
L1FFA68:
                v5 = v16 < c;
                if (v5 == 0) break;
            }
L1FFA74:
            if (v11 >= 0 && v15 >= 0) {
                v5 = 0x84;
                if (i32(v17 + v11 * 0x10 + 0x12DC) < i32(v17 + v15 * 0x10 + 0x12DC) - 0x64) {
                    v108 = 0x3CF9E0;
                    v111 = v11 * v5 + b;
                    v5 = i32(0x3CF9E0);
                    for (;;) {
                        if (v5 == 0xB) {
                            v119 = i32(v108 + 0x28);
                            break;
                        }
                        v5 = i32(v108 + 0x2C);
                        v112 = v108 + 0x2C;
                        if (v5 != 0xB) {
                            v108 += 0x58;
                            if (v108 < 0x3CFDA8) {
                                v5 = i32(v108);
                                continue;
                            }
                            v5 = call(f_00331DF0, 0x1FFB04, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0xB, 0x3CFDA8, v35);
                            v108 = 0;
                        } else {
                            v108 = v112;
                        }
                        v119 = i32(v108 + 0x28);
                        break;
                    }
                    if (v119 >= 0) {
                        v5 = i32(v111 + 0x80);
                        if (v5 == 0) {
                            i32(v111 + 0x80) = v108;
                        } else {
                            v5 = v119 < i32(v5 + 0x28);
                            if (v5 != 0) i32(v111 + 0x80) = v108;
                        }
                    }
                }
            }
        }
    }
    return ret(v5);
}
DECOMP_PORT(001FF7C8, 0)

static void decomp_001FFB48(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v5;
    int32_t v70;
    int32_t v7;
    int32_t v11;
    int32_t v75;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v82;
    int32_t v19;
    int32_t v23;
    int32_t v87;
    int32_t v28;
    int32_t v35;
    int32_t v40;
    int32_t v109;
    int32_t v112;
    int32_t v113;
    int32_t v51;
    int32_t v120;
    int32_t v58;
    int32_t v63;
    v5 = self + 0x20000;
    v7 = i32(v5 + 0x6280);
    if (v7 != 0) {
        v11 = -1;
        v15 = -1;
        v16 = 0;
        v5 = v7 * 0x1314 - 0x1314;
        v17 = self + v5;
        if (c > 0) {
            v19 = c & 3;
            if (c > 0) {
                if (v19 == 0) goto L1FFC78;
                if (v19 >= 2) {
                    if (v19 < 3) {
                        v23 = v17 + 0x12DC;
                        if (v11 < 0) goto L1FFBDC;
                    } else {
                        v11 = 0;
                        ++v16;
                        v23 = v17 + 0x12DC;
                    }
                    v28 = i32(v23 + v16 * 0x10);
                    if (i32(v23 + v11 * 0x10) >= v28) {
                        if (v15 >= 0 && i32(v23 + v15 * 0x10) >= v28) {
                            ++v16;
                            goto L1FFC0C;
                        }
                        v15 = v16;
                        goto L1FFC08;
                    }
L1FFBDC:
                    v15 = v11;
                    v11 = v16;
L1FFC08:
                    ++v16;
                }
            }
L1FFC0C:
            v35 = v17 + 0x12DC;
            if (v11 >= 0) {
                v40 = i32(v35 + v16 * 0x10);
                if (i32(v35 + v11 * 0x10) >= v40) {
                    if (v15 >= 0 && i32(v35 + v15 * 0x10) >= v40) {
                        ++v16;
                        goto L1FFC68;
                    }
                    v15 = v16;
                    goto L1FFC64;
                }
            }
            v15 = v11;
            v11 = v16;
L1FFC64:
            ++v16;
L1FFC68:
            v5 = v16 < c;
            if (v5 == 0) goto L1FFDF4;
L1FFC78:
            for (;;) {
                v35 = v17 + 0x12DC;
                if (v11 >= 0) {
                    v51 = i32(v35 + v16 * 0x10);
                    if (i32(v35 + v11 * 0x10) >= v51) {
                        if (v15 >= 0 && i32(v35 + v15 * 0x10) >= v51) goto L1FFCD0;
                        v15 = v16;
                        goto L1FFCD0;
                    }
                }
                v15 = v11;
                v11 = v16;
L1FFCD0:
                v58 = v16 + 1;
                if (v11 >= 0) {
                    v35 = v17 + 0x12DC;
                    v63 = i32(v35 + v58 * 0x10);
                    if (i32(v35 + v11 * 0x10) >= v63) {
                        if (v15 >= 0 && i32(v35 + v15 * 0x10) >= v63) goto L1FFD2C;
                        v15 = v58;
                        goto L1FFD2C;
                    }
                }
                v15 = v11;
                v11 = v58;
L1FFD2C:
                v70 = v16 + 2;
                if (v11 >= 0) {
                    v35 = v17 + 0x12DC;
                    v75 = i32(v35 + v70 * 0x10);
                    if (i32(v35 + v11 * 0x10) >= v75) {
                        if (v15 >= 0 && i32(v35 + v15 * 0x10) >= v75) goto L1FFD88;
                        v15 = v70;
                        goto L1FFD88;
                    }
                }
                v15 = v11;
                v11 = v70;
L1FFD88:
                v82 = v16 + 3;
                if (v11 >= 0) {
                    v35 = v17 + 0x12DC;
                    v87 = i32(v35 + v82 * 0x10);
                    if (i32(v35 + v11 * 0x10) >= v87) {
                        if (v15 >= 0 && i32(v35 + v15 * 0x10) >= v87) {
                            v16 += 4;
                            goto L1FFDE8;
                        }
                        v15 = v82;
                        goto L1FFDE4;
                    }
                }
                v15 = v11;
                v11 = v82;
L1FFDE4:
                v16 += 4;
L1FFDE8:
                v5 = v16 < c;
                if (v5 == 0) break;
            }
L1FFDF4:
            if (v11 >= 0 && v15 >= 0) {
                v5 = i32(v17 + v15 * 0x10 + 0x12DC) * 2;
                if (i32(v17 + v11 * 0x10 + 0x12DC) >= v5) {
                    v109 = 0x3CF9E0;
                    v112 = v11 * 0x84 + b;
                    v5 = i32(0x3CF9E0);
                    for (;;) {
                        if (v5 == 0xC) {
                            v120 = i32(v109 + 0x28);
                            break;
                        }
                        v5 = i32(v109 + 0x2C);
                        v113 = v109 + 0x2C;
                        if (v5 != 0xC) {
                            v109 += 0x58;
                            if (v109 < 0x3CFDA8) {
                                v5 = i32(v109);
                                continue;
                            }
                            v5 = call(f_00331DF0, 0x1FFE8C, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0xC, 0x3CFDA8, v35);
                            v109 = 0;
                        } else {
                            v109 = v113;
                        }
                        v120 = i32(v109 + 0x28);
                        break;
                    }
                    if (v120 >= 0) {
                        v5 = i32(v112 + 0x80);
                        if (v5 == 0) {
                            i32(v112 + 0x80) = v109;
                        } else {
                            v5 = v120 < i32(v5 + 0x28);
                            if (v5 != 0) i32(v112 + 0x80) = v109;
                        }
                    }
                }
            }
        }
    }
    return ret(v5);
}
DECOMP_PORT(001FFB48, 0)

static void decomp_001FFED0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v9;
    int32_t v10;
    int32_t v11;
    int32_t v12;
    int32_t v14;
    int32_t v15;
    int32_t v21;
    int32_t v32;
    int32_t v34;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v43;
    int32_t v44;
    int32_t i;
    int32_t v46;
    int32_t v48;
    int32_t v50;
    int32_t v56;
    int32_t v57;
    int32_t v58;
    int32_t v67;
    int32_t v71;
    int32_t v73;
    int32_t v76;
    int32_t v77;
    int32_t v84;
    int32_t v89;
    int32_t v91;
    int32_t v94;
    int32_t v95;
    int32_t v102;
    int32_t v103;
    v9 = 0;
    v10 = i32(self + 0x26280);
    v11 = 0;
    if (v10 > 0) {
        v12 = v10;
        v14 = (0 - v12) & 3;
        v15 = self;
        if (v14 != 0) {
            if (v14 < 3) {
                if (v14 >= 2) {
                    v21 = i32(v15);
                } else {
                    if ((i32(self) & 0x100) == 0) {
                        v11 = 1;
                    } else {
                        v9 = 1;
                    }
                    v15 += 0x1314;
                    --v12;
                    v21 = i32(v15);
                }
                if ((v21 & 0x100) == 0) {
                    ++v11;
                } else {
                    ++v9;
                }
                v15 += 0x1314;
                --v12;
            }
            v10 = i32(v15) & 0x100;
            if (v10 == 0) {
                ++v11;
            } else {
                ++v9;
            }
            --v12;
            v15 += 0x1314;
            if (v12 == 0) goto L1FFFD4;
        }
        for (;;) {
            if ((i32(v15) & 0x100) == 0) {
                ++v11;
            } else {
                ++v9;
            }
            if ((i32(v15 + 0x1314) & 0x100) == 0) {
                ++v11;
            } else {
                ++v9;
            }
            if ((i32(v15 + 0x2628) & 0x100) == 0) {
                ++v11;
            } else {
                ++v9;
            }
            v10 = i32(v15 + 0x393C) & 0x100;
            if (v10 == 0) {
                ++v11;
            } else {
                ++v9;
            }
            v12 -= 4;
            v15 += 0x4C50;
            if (v12 == 0) break;
        }
L1FFFD4:
        if (v9 != 0) {
            v10 = 0x20000;
            if (v11 != 0) {
                v32 = -1;
                v34 = -1;
                v35 = i32(self + v10 + 0x6280);
                v36 = 1;
                v37 = 1;
                v38 = 0;
                if (v35 > 0) {
                    v43 = v38 * 0x1314;
                    for (;;) {
                        v44 = -1;
                        i = 0;
                        v46 = v43 + self;
                        if (c <= 0) {
                            v11 = i32(v46);
                            v48 = v38 + 1;
                            v56 = v11 & 0x100;
                        } else {
                            v48 = v38 + 1;
                            v11 = i32(v46);
                            v50 = i * 0x10;
                            for (;;) {
                                v44 = i32(v46 + v50 + 0x12D8) == 1 ? i : v44;
                                ++i;
                                v50 = i * 0x10;
                                if (i >= c) {
                                    v56 = v11 & 0x100;
                                    break;
                                }
                            }
                        }
                        if (v56 == 0) {
                            if (v44 >= 0) {
                                v58 = v34 ^ v44;
                                if (v34 >= 0) {
                                    v37 = v58 != 0 ? 0 : v37;
                                } else {
                                    v34 = v44;
                                }
                            } else {
                                v37 = 0;
                            }
                        } else if (v44 >= 0) {
                            v57 = v32 ^ v44;
                            if (v32 >= 0) {
                                v36 = v57 != 0 ? 0 : v36;
                            } else {
                                v32 = v44;
                            }
                        } else {
                            v36 = 0;
                        }
                        v38 = v48;
                        v43 = v38 * 0x1314;
                        if (v38 >= v35) break;
                    }
                }
                v10 = -1 < v32;
                v67 = v10 == 0 ? 0 : v36 & 1;
                if (v67 != (-1 >= v34 ? 0 : v37 & 1)) {
                    if (v67 == 0) {
                        v89 = b + v34 * 0x84;
                        v91 = 0x3CF9E0;
                        v94 = 0x3CF9E0;
                        for (;;) {
                            v10 = i32(v91);
                            v95 = v94;
                            if (v10 == 0xE) break;
                            v10 = i32(v91 + 0x2C);
                            v95 = v94 + 0x2C;
                            if (v10 == 0xE) break;
                            v91 += 0x58;
                            v94 += 0x58;
                            if (v91 >= 0x3CFDA8) {
                                v10 = call(f_00331DF0, 0x2001D8, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0xE, 0xE, 0x3CFDA8, v38, v11);
                                v102 = 0;
                                goto L2001DC;
                            }
                        }
                        v102 = v95;
L2001DC:
                        v103 = i32(v102 + 0x28);
                        if (v103 >= 0) {
                            v10 = i32(v89 + 0x80);
                            if (v10 == 0) {
                                i32(v89 + 0x80) = v102;
                            } else {
                                v10 = v103 < i32(v10 + 0x28);
                                if (v10 != 0) i32(v89 + 0x80) = v102;
                            }
                        }
                    } else {
                        v71 = b + v32 * 0x84;
                        v73 = 0x3CF9E0;
                        v76 = 0x3CF9E0;
                        for (;;) {
                            v10 = i32(v73);
                            v77 = v76;
                            if (v10 == 0xE) break;
                            v10 = i32(v73 + 0x2C);
                            v77 += 0x2C;
                            if (v10 == 0xE) break;
                            v73 += 0x58;
                            v76 += 0x58;
                            if (v73 >= 0x3CFDA8) {
                                v10 = call(f_00331DF0, 0x200148, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0xE, 0xE, 0x3CFDA8, v38, v11);
                                v77 = 0;
                                break;
                            }
                        }
                        v84 = i32(v77 + 0x28);
                        if (v84 >= 0) {
                            v10 = i32(v71 + 0x80);
                            if (v10 == 0) {
                                i32(v71 + 0x80) = v77;
                            } else {
                                v10 = v84 < i32(v10 + 0x28);
                                if (v10 != 0) i32(v71 + 0x80) = v77;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(001FFED0, 0)

static void decomp_00200218(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v128;
    int32_t v5;
    int32_t v10;
    int32_t v13;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t i;
    int32_t v25;
    int32_t v32;
    int32_t v33;
    int32_t v37;
    int32_t v44;
    int32_t v45;
    int32_t v49;
    int32_t v56;
    int32_t v57;
    int32_t v61;
    int32_t v68;
    int32_t v69;
    int32_t v70;
    int32_t j;
    int32_t v72;
    int32_t v76;
    int32_t v83;
    int32_t v84;
    int32_t v85;
    int32_t k;
    int32_t v87;
    int32_t v91;
    int32_t v98;
    int32_t v99;
    int32_t v100;
    int32_t m;
    int32_t v105;
    int32_t v112;
    int32_t v117;
    int32_t v120;
    int32_t v121;
    v5 = -1;
    v10 = 0;
    if (c <= 0) {
        v13 = 0x84;
    } else {
        v13 = 0x20000;
        v17 = i32(self + 0x26280);
        v18 = 0;
        v19 = c & 3;
        if (c > 0) {
            v20 = 0;
            if (v19 == 0) goto L200394;
            v13 = v19 < 2;
            if (v13 != 0) goto L200330;
            v13 = v19 < 3;
            if (v13 == 0) {
                v13 = v10 < v17;
                i = 0;
                if (v13 != 0) {
                    for (;;) {
                        v25 = i * 0x1314;
                        ++i;
                        v13 = i32(self + (v25 + v18) + 0x12D8) ^ 1;
                        v20 = v13 == 0 ? v20 + 1 : v20;
                        if (i >= i32(self + 0x26280)) break;
                    }
                }
                if (v20 != 1) {
                    v18 += 0x10;
                } else {
                    v32 = v5 >= 0;
                    v5 = v10;
                    if (v32 != 0) return ret(v13);
                    v18 += 0x10;
                }
                ++v10;
                v20 = 0;
            }
            v33 = 0;
            if (v17 > 0) {
                for (;;) {
                    v37 = v20 * 0x1314;
                    ++v20;
                    v13 = i32(self + (v37 + v18) + 0x12D8) ^ 1;
                    v33 = v13 == 0 ? v33 + 1 : v33;
                    if (v20 >= i32(self + 0x26280)) break;
                }
            }
            if (v33 != 1) {
                v18 += 0x10;
            } else {
                v44 = v5 >= 0;
                v5 = v10;
                if (v44 != 0) return ret(v13);
                v18 += 0x10;
            }
            ++v10;
        }
        v20 = 0;
L200330:
        v45 = 0;
        if (v17 > 0) {
            for (;;) {
                v49 = v20 * 0x1314;
                ++v20;
                v13 = i32(self + (v49 + v18) + 0x12D8) ^ 1;
                v45 = v13 == 0 ? v45 + 1 : v45;
                if (v20 >= i32(self + 0x26280)) break;
            }
        }
        if (v45 != 1) {
            ++v10;
        } else {
            v56 = v5 >= 0;
            v5 = v10;
            if (v56 != 0) return ret(v13);
            ++v10;
        }
        v13 = v10 < c;
        v18 += 0x10;
        if (v13 == 0) goto L2004F4;
L200390:
        for (;;) {
            v20 = 0;
            break;
        }
L200394:
        v57 = 0;
        if (v17 > 0) {
            for (;;) {
                v61 = v20 * 0x1314;
                ++v20;
                v13 = i32(self + (v61 + v18) + 0x12D8) ^ 1;
                v57 = v13 == 0 ? v57 + 1 : v57;
                if (v20 >= i32(self + 0x26280)) break;
            }
        }
        v68 = v18 + 0x10;
        if (v57 == 1) {
            v69 = v5 >= 0;
            v5 = v10;
            if (v69 != 0) return ret(v13);
            v68 = v18 + 0x10;
        }
        v70 = v10 + 1;
        j = 0;
        v72 = 0;
        if (v17 > 0) {
            for (;;) {
                v76 = j * 0x1314;
                ++j;
                v13 = i32(self + (v76 + v68) + 0x12D8) ^ 1;
                v72 = v13 == 0 ? v72 + 1 : v72;
                if (j >= i32(self + 0x26280)) break;
            }
        }
        v83 = v18 + 0x20;
        if (v72 == 1) {
            v84 = v5 >= 0;
            v5 = v70;
            if (v84 != 0) return ret(v13);
            v83 = v18 + 0x20;
        }
        v85 = v10 + 2;
        k = 0;
        v87 = 0;
        if (v17 > 0) {
            for (;;) {
                v91 = k * 0x1314;
                ++k;
                v13 = i32(self + (v91 + v83) + 0x12D8) ^ 1;
                v87 = v13 == 0 ? v87 + 1 : v87;
                if (k >= i32(self + 0x26280)) break;
            }
        }
        v98 = v18 + 0x30;
        if (v87 == 1) {
            v99 = v5 >= 0;
            v5 = v85;
            if (v99 != 0) return ret(v13);
            v98 = v18 + 0x30;
        }
        v100 = v10 + 3;
        m = 0;
        v45 = 0;
        if (v17 > 0) {
            for (;;) {
                v105 = m * 0x1314;
                ++m;
                v13 = i32(self + (v105 + v98) + 0x12D8) ^ 1;
                v45 = v13 == 0 ? v45 + 1 : v45;
                if (m >= i32(self + 0x26280)) break;
            }
        }
        if (v45 != 1) {
            v10 += 4;
        } else {
            v112 = v5 >= 0;
            v5 = v100;
            if (v112 != 0) return ret(v13);
            v10 += 4;
        }
        v13 = v10 < c;
        v18 += 0x40;
        if (v13 != 0) goto L200390;
L2004F4:
        v13 = 0x84;
        if (v5 >= 0) {
            v117 = 0x3CF9E0;
            v120 = v5 * v13 + b;
            v13 = i32(0x3CF9E0);
            for (;;) {
                if (v13 == 0xF) {
                    v128 = i32(v117 + 0x28);
                    break;
                }
                v13 = i32(v117 + 0x2C);
                v121 = v117 + 0x2C;
                if (v13 != 0xF) {
                    v117 += 0x58;
                    if (v117 < 0x3CFDA8) {
                        v13 = i32(v117);
                        continue;
                    }
                    v13 = call(f_00331DF0, 0x200554, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0xF, 0x3CFDA8, v45);
                    v117 = 0;
                } else {
                    v117 = v121;
                }
                v128 = i32(v117 + 0x28);
                break;
            }
            if (v128 >= 0) {
                v13 = i32(v120 + 0x80);
                if (v13 == 0) {
                    i32(v120 + 0x80) = v117;
                } else {
                    v13 = v128 < i32(v13 + 0x28);
                    if (v13 != 0) i32(v120 + 0x80) = v117;
                }
            }
        }
    }
    return ret(v13);
}
DECOMP_PORT(00200218, 0)

static void decomp_002005A0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v64;
    int32_t v67;
    int32_t v68;
    int32_t v75;
    int32_t v12;
    int32_t v13;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v27;
    int32_t v30;
    int32_t v31;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t v39;
    int32_t v42;
    int32_t v47;
    int32_t v53;
    v12 = i32(self + 0x26280);
    v13 = v12 < 2;
    if (v13 == 0) {
        v16 = -1;
        v17 = -1;
        v18 = 0;
        if (c <= 0) {
            v13 = 0x84;
        } else {
            v24 = -1;
            for (;;) {
                v25 = 1;
                v26 = 0;
                if (v12 <= 0) {
                    v27 = v18 + 1;
                } else {
                    v27 = v18 + 1;
                    v30 = v26 * 0x1314;
                    for (;;) {
                        v31 = v30 + self;
                        v33 = v26 + 1;
                        if (i32(v31 + 0x12D0) != 0) {
                            v34 = i32(v31 + 0x1228);
                            v35 = 0;
                            if (v34 > 0) {
                                v33 = v26 + 1;
                                v39 = v35 * 0xE8;
                                for (;;) {
                                    v42 = v31 + v39;
                                    if (i32(v31 + v39 + 0x10) == 0) {
                                        ++v35;
                                    } else {
                                        if (i32(v42 + 0xC) == v18) {
                                            v47 = i32(v31 + v35 * 4 + 0x1280);
                                            if (v24 >= 0 && v47 >= v24) {
                                                v25 &= 0;
                                            } else {
                                                v25 &= 1;
                                            }
                                            v24 = v47;
                                            break;
                                        }
                                        ++v35;
                                    }
                                    v39 = v35 * 0xE8;
                                    if (v35 >= v34) {
                                        v53 = i32(self + 0x26280);
                                        goto L2006A8;
                                    }
                                }
                            }
                        }
                        v53 = i32(self + 0x26280);
L2006A8:
                        v26 = v33;
                        v30 = v26 * 0x1314;
                        if (v26 >= v53) break;
                    }
                }
                if (v25 == 0) {
                    v18 = v27;
                } else if (v16 >= 0 && v24 >= v17) {
                    v18 = v27;
                } else {
                    v16 = v18;
                    v17 = v24;
                    v18 = v27;
                }
                v24 = -1;
                if (v18 >= c) {
                    v13 = 0x84;
                    if (v16 < 0) break;
                    v64 = 0x3CF9E0;
                    v67 = v16 * v13 + b;
                    v13 = i32(0x3CF9E0);
                    for (;;) {
                        if (v13 == 0x10) {
                            v75 = i32(v64 + 0x28);
                            break;
                        }
                        v13 = i32(v64 + 0x2C);
                        v68 = v64 + 0x2C;
                        if (v13 != 0x10) {
                            v64 += 0x58;
                            if (v64 < 0x3CFDA8) {
                                v13 = i32(v64);
                                continue;
                            }
                            v13 = call(f_00331DF0, 0x200754, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0x10, 0x3CFDA8);
                            v64 = 0;
                        } else {
                            v64 = v68;
                        }
                        v75 = i32(v64 + 0x28);
                        break;
                    }
                    if (v75 < 0) break;
                    v13 = i32(v67 + 0x80);
                    if (v13 == 0) {
                        i32(v67 + 0x80) = v64;
                        break;
                    }
                    v13 = v75 < i32(v13 + 0x28);
                    if (v13 == 0) break;
                    i32(v67 + 0x80) = v64;
                    break;
                }
            }
        }
    }
    return ret(v13);
}
DECOMP_PORT(002005A0, 0)

static void decomp_002007A8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v64;
    int32_t v67;
    int32_t v68;
    int32_t v75;
    int32_t v12;
    int32_t v13;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v27;
    int32_t v30;
    int32_t v31;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t v39;
    int32_t v42;
    int32_t v47;
    int32_t v53;
    v12 = i32(self + 0x26280);
    v13 = v12 < 2;
    if (v13 == 0) {
        v16 = -1;
        v17 = -1;
        v18 = 0;
        if (c <= 0) {
            v13 = 0x84;
        } else {
            v24 = -1;
            for (;;) {
                v25 = 1;
                v26 = 0;
                if (v12 <= 0) {
                    v27 = v18 + 1;
                } else {
                    v27 = v18 + 1;
                    v30 = v26 * 0x1314;
                    for (;;) {
                        v31 = v30 + self;
                        v33 = v26 + 1;
                        if (i32(v31 + 0x12D0) != 0) {
                            v34 = i32(v31 + 0x1228);
                            v35 = 0;
                            if (v34 > 0) {
                                v33 = v26 + 1;
                                v39 = v35 * 0xE8;
                                for (;;) {
                                    v42 = v31 + v39;
                                    if (i32(v31 + v39 + 0x10) == 0) {
                                        ++v35;
                                    } else {
                                        if (i32(v42 + 0xC) == v18) {
                                            v47 = i32(v31 + v35 * 4 + 0x1280);
                                            if (v24 >= 0 && v24 >= v47) {
                                                v25 &= 0;
                                            } else {
                                                v25 &= 1;
                                            }
                                            v24 = v47;
                                            break;
                                        }
                                        ++v35;
                                    }
                                    v39 = v35 * 0xE8;
                                    if (v35 >= v34) {
                                        v53 = i32(self + 0x26280);
                                        goto L2008B0;
                                    }
                                }
                            }
                        }
                        v53 = i32(self + 0x26280);
L2008B0:
                        v26 = v33;
                        v30 = v26 * 0x1314;
                        if (v26 >= v53) break;
                    }
                }
                if (v25 == 0) {
                    v18 = v27;
                } else if (v16 >= 0 && v24 >= v17) {
                    v18 = v27;
                } else {
                    v16 = v18;
                    v17 = v24;
                    v18 = v27;
                }
                v24 = -1;
                if (v18 >= c) {
                    v13 = 0x84;
                    if (v16 < 0) break;
                    v64 = 0x3CF9E0;
                    v67 = v16 * v13 + b;
                    v13 = i32(0x3CF9E0);
                    for (;;) {
                        if (v13 == 0x11) {
                            v75 = i32(v64 + 0x28);
                            break;
                        }
                        v13 = i32(v64 + 0x2C);
                        v68 = v64 + 0x2C;
                        if (v13 != 0x11) {
                            v64 += 0x58;
                            if (v64 < 0x3CFDA8) {
                                v13 = i32(v64);
                                continue;
                            }
                            v13 = call(f_00331DF0, 0x20095C, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0x11, 0x3CFDA8);
                            v64 = 0;
                        } else {
                            v64 = v68;
                        }
                        v75 = i32(v64 + 0x28);
                        break;
                    }
                    if (v75 < 0) break;
                    v13 = i32(v67 + 0x80);
                    if (v13 == 0) {
                        i32(v67 + 0x80) = v64;
                        break;
                    }
                    v13 = v75 < i32(v13 + 0x28);
                    if (v13 == 0) break;
                    i32(v67 + 0x80) = v64;
                    break;
                }
            }
        }
    }
    return ret(v13);
}
DECOMP_PORT(002007A8, 0)

static void decomp_002009B0(void) {
    Frame frame(0x50);
    i32(0x3D17FC) = 2;
    int32_t v14 = call(f_0012E870, 0x2009EC, 0x26288, 0x405190 /* "Awards:eve_info" */);
    int32_t v23 = 0x1E;
    int32_t v25 = 0x13;
    for (;;) {
        v25 -= 4;
        if (v25 == -1) {
            int32_t v26 = v23;
            if (v26 == -1) {
                i32(0x3D1800) = v14;
                int32_t v31 = i32(0x3D1800);
                int32_t i = 0;
                call(f_003A5FD0, 0x200A90, v31, 0, 0x26280);
                i32(v31 + 0x26284) = -1;
                i32(v31 + 0x26280) = 0;
                call(f_003A5FD0, 0x200AB4, 0x3D15E8, 0, 0x210);
                int32_t v48 = call(f_0012A270, 0x200ABC);
                i32(0x3D17F8) = v48;
                if (v48 > 0) {
                    int32_t v51 = 0x3D1664;
                    for (;;) {
                        int32_t v53 = call(f_0012A2D8, 0x200AD0, i);
                        ++i;
                        int32_t v57 = i32(0x3D17F8);
                        i32(v51) = i32(v53 + 4);
                        v51 += 0x84;
                        if (i >= v57) break;
                    }
                }
                call(f_001F1548, 0x200AF4);
                return tail(frame, f_001F12F0);
            }
            v23 = v26 - 1;
            v25 = 0x13;
        }
    }
}
DECOMP_PORT(002009B0, kDiffNoResult)

static void decomp_00200B10(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v47;
    int32_t v54;
    i32(0x3D17FC) = 4;
    int32_t v15 = i32(0x3D1800);
    int32_t v21 = i32(v15 + 0x26280);
    int32_t v22 = 0;
    i32(v15 + 0x26284) = v21;
    int32_t v26 = v21 * 0x1314 + v15;
    i32(v15 + 0x26280) = v21 + 1;
    call(f_003A5FD0, 0x200B84, v26, 0, 0x1314);
    i32(v26) = self;
    int32_t v32 = std::min<int32_t>(call(f_00213260, 0x200B8C), battle_layout::kAwardsEntries);
    i32(v26 + 0x1228) = v32;
    if (v32 > 0) {
        v32 = 0xE8;
        for (;;) {
            i32(v22 * v32 + v26 + 8) = v22;
            int32_t v42 = call(f_0012A270, 0x200BB8);
            int32_t v46 = v42 - 1;
            if (v42 <= 0) {
                v47 = v22 + 1;
                v54 = -1;
            } else {
                v47 = v22 + 1;
                for (;;) {
                    int32_t v53 = v46;
                    if (call(f_00179920, 0x200BD0, v46) == v22) {
                        v54 = v46;
                        break;
                    }
                    --v46;
                    if (v53 <= 0) {
                        v54 = -1;
                        break;
                    }
                }
            }
            int32_t v59 = v22 * 0xE8;
            v22 = v47;
            i32(v26 + v59 + 0xC) = v54;
            i32(v26 + v59 + 0x10) = (int32_t)((uint32_t)~v54 >> 0x1F);
            v32 = 0xE8;
            if (v22 >= i32(v26 + 0x1228)) break;
        }
    }
    eod_awards_fix_humans(v26);
    return ret(v32);
}
DECOMP_PORT(00200B10, 0)

static void decomp_00200C58(void) {
    return tail(f_00202750, i32(0x3D1800));
}
DECOMP_PORT(00200C58, kDiffNoResult)

static void decomp_00200C68(void) {
    Frame frame(0x80);
    int32_t v49;
    int32_t v56;
    int32_t v3 = i32(0x3D1800);
    int32_t v14 = 0;
    int32_t v19 = i32(v3 + 0x26280);
    int32_t v25 = i32(i32(v3 + 0x26284) * 0x1314 + v3);
    i32(v3 + 0x26284) = v19 - 1;
    int32_t v29 = v19 * 0x1314 + v3 - 0x1314;
    call(f_003A5FD0, 0x200CD8, v29, 0, 0x1314);
    i32(v29) = v25;
    int32_t v34 = std::min<int32_t>(call(f_00213260, 0x200CE0), battle_layout::kAwardsEntries);
    i32(v29 + 0x1228) = v34;
    if (v34 > 0) {
        v34 = 0xE8;
        for (;;) {
            i32(v14 * v34 + v29 + 8) = v14;
            int32_t v44 = call(f_0012A270, 0x200D08);
            int32_t v48 = v44 - 1;
            if (v44 <= 0) {
                v49 = v14 + 1;
                v56 = -1;
            } else {
                v49 = v14 + 1;
                for (;;) {
                    int32_t v55 = v48;
                    if (call(f_00179920, 0x200D20, v48) == v14) {
                        v56 = v48;
                        break;
                    }
                    --v48;
                    if (v55 <= 0) {
                        v56 = -1;
                        break;
                    }
                }
            }
            int32_t v61 = v14 * 0xE8;
            v14 = v49;
            i32(v29 + v61 + 0xC) = v56;
            i32(v29 + v61 + 0x10) = (int32_t)((uint32_t)~v56 >> 0x1F);
            v34 = 0xE8;
            if (v14 >= i32(v29 + 0x1228)) break;
        }
    }
    eod_awards_fix_humans(v29);
    return ret(v34);
}
DECOMP_PORT(00200C68, 0)

static void decomp_00200DA8(void) {
    return tail(f_00202788, i32(0x3D1800));
}
DECOMP_PORT(00200DA8, kDiffNoResult)

static void decomp_00200DB8(void) {
    Frame frame(0x70);
    int32_t v21;
    int32_t v10 = call(f_00120C50, 0x200DE0);
    int32_t v13 = i32(0x3D1800);
    int32_t v16 = i32(v13 + 0x26280);
    if (v10 >= v16) {
        i32(0x3D17FC) = 8;
        int32_t v26 = 0x3D15E8;
        int32_t i = 0;
        call(f_00202730, 0x200E40, v13, 0x3D15E8, i32(0x3D17F8));
        if (i32(0x3D17F8) > 0) {
            for (;;) {
                ++i;
                call(f_003A5FD0, 0x200E64, v26, 0, 0x78);
                int32_t v40 = i32(0x3D17F8);
                i32(v26 + 0x78) = 0;
                i32(v26 + 0x80) = 0;
                v26 += 0x84;
                if (i >= v40) break;
            }
        }
        int32_t v45 = 0x14;
        call(f_00202710, 0x200E90, i32(0x3D1800), 0x3D15E8);
        int32_t v50 = i32(0x3D17F8);
        int32_t v51 = i32(0x3D1800);
        int32_t v52 = 0x3D1590;
        for (;;) {
            call_at(i32(v52), 0x200EB4, v51, 0x3D15E8, v50);
            v45 -= 7;
            call_at(i32(v52 + 4), 0x200ECC, v51, 0x3D15E8, v50);
            call_at(i32(v52 + 8), 0x200EE0, v51, 0x3D15E8, v50);
            call_at(i32(v52 + 0xC), 0x200EF4, v51, 0x3D15E8, v50);
            call_at(i32(v52 + 0x10), 0x200F08, v51, 0x3D15E8, v50);
            call_at(i32(v52 + 0x14), 0x200F1C, v51, 0x3D15E8, v50);
            v21 = call_at(i32(v52 + 0x18), 0x200F30, v51, 0x3D15E8, v50);
            v52 += 0x1C;
            if (v45 < 0) break;
        }
    } else {
        i32(0x3D17FC) = 0x10;
        v21 = v16 - 1;
        i32(v13 + 0x26284) = -1;
        i32(v13 + 0x26280) = v21;
    }
    return ret(v21);
}
DECOMP_PORT(00200DB8, kDiffNoResult)

static void decomp_00200F60(void) {
    return tail(f_00202708);
}
DECOMP_PORT(00200F60, 0)

static void decomp_00200F70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r46;
    int32_t v21;
    int32_t v4 = 4;
    if (i32(0x3D17FC) == 4) {
        int32_t v9 = i32(0x3D1800);
        v4 = i32(v9 + 0x26284);
        int32_t v15 = v4 * 0x1314 + v9;
        int32_t v16 = i32(v15 + 0x1228);
        int32_t i = 0;
        if (v16 > 0) {
            v4 = 0xE8;
            for (;;) {
                v21 = i * v4;
                ++i;
                if (i32(v15 + v21 + 8) == self) {
                    v4 = v21 + 8;
                    int32_t v26 = v15 + v4;
                    if (v26 == 0) break;
                    Num r30 = f32(kRaceClock);
                    i32(v26 + 0x80) = i32(v26 + 0x84);
                    i32(v26 + 0x84) = b;
                    f32(v26 + 0x8C) = r30;
                    int32_t v31 = i32(v26 + 0x7C);
                    f32(v26 + 0x88) = x0;
                    if (v31 <= 0) {
                        i32(v26 + 0x98) = b;
                        f32(v26 + 0x90) = x0;
                    } else {
                        int32_t v33 = i32(v26 + 0x98);
                        f32(v26 + 0x90) = min(x0, f32(v26 + 0x90));
                        i32(v26 + 0x98) = b >= v33 ? v33 : b;
                    }
                    if (v31 < 2) {
                        f32(v26 + 0x94) = x0;
                    } else {
                        f32(v26 + 0x94) = max(x0, f32(v26 + 0x94));
                    }
                    i32(v26 + 0x7C) = v31 + 1;
                    if (i32(v26 + 0x84) != 1) {
                        r46 = f32(v26 + 0x88);
                    } else {
                        i32(v26 + 0x9C) = i32(v26 + 0x9C) + 1;
                        r46 = f32(v26 + 0x88);
                    }
                    Num r47 = f32(v26 + 0x90);
                    int32_t v49 = i32(v26 + 0xA0);
                    if (r47 < r46) v49 |= 1;
                    i32(v26 + 0xA0) = v49 != 0;
                    int32_t v52 = i32(v26 + 0xA4);
                    if (r46 < r47) v52 |= 1;
                    v4 = v52 != 0;
                    i32(v26 + 0xA4) = v4;
                    break;
                }
                v4 = 0xE8;
                if (i >= v16) break;
            }
        }
    }
    return ret(v4);
}
DECOMP_PORT(00200F70, kDiffNoResult)

static void decomp_002010C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    int32_t v65;
    int32_t v4;
    int32_t v12;
    int32_t v18;
    int32_t v19;
    int32_t i;
    int32_t v83;
    int32_t v24;
    int32_t v91;
    int32_t v92;
    int32_t v29;
    int32_t k;
    int32_t v31;
    int32_t v97;
    int32_t v102;
    int32_t v40;
    int32_t v108;
    int32_t v47;
    int32_t v48;
    int32_t j;
    int32_t v54;
    int32_t v60;
    v4 = 4;
    if (i32(0x3D17FC) == 4) {
        v4 = e < 7;
        if (e != 6) {
            if (v4 != 0) {
                v40 = i32(0x3D1800);
                v47 = i32(v40 + 0x26284) * 0x1314 + v40;
                v48 = i32(v47 + 0x1228);
                j = 0;
                if (v48 > 0) {
                    for (;;) {
                        v54 = j * 0xE8;
                        ++j;
                        if (i32(v47 + v54 + 8) == self) {
                            v60 = v47 + v54 + 8;
                            if (v60 == 0) break;
                            if (b == 0) {
                                v65 = i32(v60 + 0xB0);
                            } else {
                                i32(v60 + 0xC0) = i32(v60 + 0xC0) + 1;
                                f32(v60 + 0xC4) = max(x0, f32(v60 + 0xC4));
                                v65 = i32(v60 + 0xB0);
                            }
                            i32(v60 + 0xB0) = v65 + 1;
                            f32(v60 + 0xB4) = max(x0, f32(v60 + 0xB4));
                            if ((uint32_t)e < (uint32_t)6) {
                                if (e == 2) i32(v60 + 0xC8) = i32(v60 + 0xC8) + 1;
                                i32(v60 + 0xCC) = i32(v60 + 0xCC) + 1;
                            }
                            i32(v60 + 0xD0) = c;
                            i32(v60 + 0xD4) = i32(kRaceTick);
                            v83 = i32(0x3D1800);
                            goto L201280;
                        }
                        if (j >= v48) break;
                    }
                }
                v83 = i32(0x3D1800);
L201280:
                v4 = i32(v83 + 0x26284) * 0x1314;
                v91 = v4 + v83;
                v92 = i32(v91 + 0x1228);
                k = 0;
                if (v92 > 0) {
                    v4 = 0xE8;
                    for (;;) {
                        v97 = k * v4;
                        ++k;
                        if (i32(v91 + v97 + 8) == c) {
                            v4 = v97 + 8;
                            v102 = v91 + v4;
                            if (v102 == 0) break;
                            if (d == 0) {
                                v108 = i32(v102 + 0xB0);
                            } else {
                                i32(v102 + 0xC0) = i32(v102 + 0xC0) + 1;
                                f32(v102 + 0xC4) = max(x0, f32(v102 + 0xC4));
                                v108 = i32(v102 + 0xB0);
                            }
                            i32(v102 + 0xB0) = v108 + 1;
                            f32(v102 + 0xB4) = max(x0, f32(v102 + 0xB4));
                            if ((uint32_t)e < (uint32_t)6) {
                                if (e == 2) i32(v102 + 0xCC) = i32(v102 + 0xCC) + 1;
                                i32(v102 + 0xC8) = i32(v102 + 0xC8) + 1;
                            }
                            i32(v102 + 0xD0) = self;
                            v4 = i32(kRaceTick);
                            i32(v102 + 0xD4) = v4;
                            break;
                        }
                        v4 = 0xE8;
                        if (k >= v92) break;
                    }
                }
            }
        } else {
            v12 = i32(0x3D1800);
            v4 = i32(v12 + 0x26284);
            v18 = v4 * 0x1314 + v12;
            v19 = i32(v18 + 0x1228);
            i = 0;
            if (v19 > 0) {
                v4 = 0xE8;
                for (;;) {
                    v24 = i * v4;
                    ++i;
                    if (i32(v18 + v24 + 8) == self) {
                        v4 = v24 + 8;
                        v29 = v18 + v4;
                        if (v29 == 0) break;
                        v31 = i32(v29 + 0xB8);
                        i32(v29 + 0xD0) = -1;
                        i32(v29 + 0xB8) = v31 + 1;
                        f32(v29 + 0xBC) = max(x0, f32(v29 + 0xBC));
                        return ret(v31 + 1);
                    }
                    v4 = 0xE8;
                    if (i >= v19) break;
                }
            }
        }
    }
    return ret(v4);
}
DECOMP_PORT(002010C8, kDiffNoResult)

static void decomp_00201368(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v65;
    int32_t v4;
    int32_t v6;
    int32_t v9;
    int32_t v15;
    int32_t v16;
    int32_t i;
    int32_t v21;
    int32_t v26;
    int32_t v30;
    int32_t v31;
    int32_t v32;
    int32_t v43;
    int32_t v46;
    int32_t v47;
    int32_t v54;
    int32_t v55;
    int32_t j;
    int32_t v60;
    v4 = 4;
    v6 = b;
    if (i32(0x3D17FC) == 4) {
        v9 = i32(0x3D1800);
        v4 = i32(v9 + 0x26284);
        v15 = v4 * 0x1314 + v9;
        v16 = i32(v15 + 0x1228);
        i = 0;
        if (v16 > 0) {
            v4 = 0xE8;
            for (;;) {
                v21 = i * v4;
                ++i;
                if (i32(v15 + v21 + 8) == self) {
                    v4 = v21 + 8;
                    v26 = v15 + v4;
                    if (v26 == 0) break;
                    v4 = 0x3D0000;
                    if (i32(v26 + 0xE0) != 0) break;
                    i32(v26 + 0xE0) = c;
                    v30 = i32(v4 - 0x2574);
                    v31 = c < 3;
                    i32(v26 + 0xE4) = v30;
                    if (v31 != 0) {
                        v32 = i32(0x3D1800);
                        if (c > 0) {
                            v4 = i32(v32 + 0x26284) * 0x1314 + v32;
                            if (((i32(v4) >> 8) & 1) == 0) {
                                if (v6 < 0) {
                                    v46 = i32(v26 + 0xDC);
                                } else {
                                    if (v6 != self) goto L201494;
                                    v46 = i32(v26 + 0xDC);
                                }
                            } else {
                                v43 = i32(v26 + 0xD0);
                                if (v43 < 0) {
                                    v46 = i32(v26 + 0xDC);
                                } else {
                                    v4 = v30 - i32(v26 + 0xD4) < 0x18;
                                    if (v4 != 0) {
                                        v6 = v43;
                                        goto L201494;
                                    }
                                    v46 = i32(v26 + 0xDC);
                                }
                            }
                            v4 = v46 + 1;
                            i32(v26 + 0xDC) = v4;
                        }
                    }
L201494:
                    if (v6 < 0 || v6 == self || v31 == 0) break;
                    v47 = i32(0x3D1800);
                    if (c <= 0) break;
                    v4 = i32(v47 + 0x26284) * 0x1314;
                    v54 = v4 + v47;
                    v55 = i32(v54 + 0x1228);
                    j = 0;
                    if (v55 <= 0) break;
                    v4 = 0xE8;
                    for (;;) {
                        v60 = j * v4;
                        ++j;
                        if (i32(v54 + v60 + 8) == v6) {
                            v4 = v60 + 8;
                            v65 = v54 + v4;
                            if (v65 == 0) return ret(v4);
                            v4 = i32(v65 + 0xD8) + 1;
                            i32(v65 + 0xD8) = v4;
                            return ret(v4);
                        }
                        v4 = 0xE8;
                        if (j >= v55) return ret(v4);
                    }
                } else {
                    v4 = 0xE8;
                    if (i >= v16) break;
                }
            }
        }
    }
    return ret(v4);
}
DECOMP_PORT(00201368, 0)

static void decomp_00201520(void) {
    Frame frame(0x10);
    int32_t v26;
    call(f_00119290, 0x201534, 0x495100);
    Num r10 = f32(0x3F0FF4);
    i32(0x4950FC) = (int32_t)0xFFFF0000u;
    f32(0x4950F4) = r10;
    f32(0x4950F8) = r10;
    int32_t v16 = 0x3D15E8;
    int32_t v17 = 3;
    for (;;) {
        int32_t v19 = v17 - 1;
        int32_t v21 = v16;
        int32_t v22 = 1;
        int32_t v23 = v16 + 0x84;
        v26 = 0;
        i32(v21 + 0x34) = -1;
        i8(v21 + 0x19) = 0;
        i8(v21) = 0;
        i32(v21 + 0x70) = -1;
        v22 -= 2;
        i8(v21 + 0x55) = 0;
        i8(v21 + 0x3C) = 0;
        v21 += 0x78;
        if (v22 != -1) {
            for (;;) {
                i32(v21 + 0x34) = -1;
                v26 = v21 + 0x3C;
                i8(v21 + 0x19) = 0;
                i8(v21) = 0;
                i8(v26 + 0x19) = 0;
                v22 -= 4;
                i32(v26 + 0x34) = -1;
                i8(v21 + 0x3C) = 0;
                i8(v21 + 0x91) = 0;
                i32(v21 + 0xAC) = -1;
                i8(v21 + 0x78) = 0;
                i8(v21 + 0xCD) = 0;
                i32(v21 + 0xE8) = -1;
                i8(v21 + 0xB4) = 0;
                v21 += 0xF0;
                if (v22 == -1) break;
            }
        }
        v17 = v19;
        v16 = v23;
        if (v17 == -1) return ret_f(r10, v26);
    }
}
DECOMP_PORT(00201520, kDiffFloatRet)

static void decomp_00201638(void) {
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v2 = i32(0x3D1800);
    int32_t v9 = i32(v2 + 0x26284) * 0x1314 + v2;
    int32_t v10 = i32(v9 + 0x1228);
    int32_t i = 0;
    if (v10 > 0) {
        for (;;) {
            v16 = i * 0xE8;
            ++i;
            if (i32(v9 + v16 + 8) == self) {
                int32_t v23 = v9 + v16 + 8;
                if (v23 == 0) break;
                return ret(i32(v23 + 0xE0));
            }
            if (i >= v10) break;
        }
    }
    return ret(0);
}
DECOMP_PORT(00201638, 0)

static void decomp_002016B8(void) {
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v21;
    int32_t v2 = i32(0x3D1800);
    int32_t v9 = i32(v2 + 0x26284) * 0x1314 + v2;
    int32_t v10 = i32(v9 + 0x1228);
    int32_t i = 0;
    if (v10 > 0) {
        for (;;) {
            v16 = i * 0xE8;
            ++i;
            if (i32(v9 + v16 + 0xC) == self) {
                v21 = v9 + v16 + 8;
                return ret(i32(v21 + 0xD8));
            }
            if (i >= v10) break;
        }
    }
    v21 = 0;
    return ret(i32(v21 + 0xD8));
}
DECOMP_PORT(002016B8, 0)

static void decomp_00201728(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v32;
    int32_t v5;
    int32_t v6;
    int32_t v38;
    int32_t v39;
    int32_t v49;
    int32_t v19;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v29;
    v5 = i32(0x3D1800);
    v6 = 0;
    v19 = 0;
    if (i32(v5 + 0x26280) > 0) {
        v26 = v6 * 0x1314;
        for (;;) {
            v27 = 0;
            v28 = v26 + v5;
            v29 = i32(v28 + 0x1228);
            if (v29 > 0) {
                v32 = v6 + 1;
                if (i32(v28 + 0xC) != self) {
                    ++v27;
                    for (;;) {
                        v38 = v27 * 0xE8;
                        if (v27 >= v29) goto L2017F8;
                        v39 = v28 + v38;
                        ++v27;
                        if (i32(v39 + 0xC) == self) {
                            v19 += i32(v39 + 0xE0);
                            break;
                        }
                    }
                } else {
                    v19 += i32(v28 + 0xE0);
                }
                v49 = i32(v5 + 0x26280);
                goto L201808;
            }
            v32 = v6 + 1;
L2017F8:
            call(f_00331DF0, 0x201804, 0x403D70 /* "Didn't find player %d in event %d" */, self, v6, v27, 0, v29);
            v49 = i32(v5 + 0x26280);
L201808:
            v6 = v32;
            v26 = v6 * 0x1314;
            if (v6 >= v49) break;
        }
    }
    return ret(v19);
}
DECOMP_PORT(00201728, 0)

static void decomp_00201848(void) {
    const int32_t self = arg(0);
    int32_t v19;
    int32_t v5 = 0x3D0000;
    if (i32(0x3D17FC) == 4) {
        int32_t v7 = i32(v5 + 0x1800);
        v5 = i32(v7 + 0x26284);
        int32_t v13 = v5 * 0x1314 + v7;
        int32_t v14 = i32(v13 + 0x1228);
        int32_t i = 0;
        if (v14 > 0) {
            v5 = 0xE8;
            for (;;) {
                v19 = i * v5;
                if (i32(v13 + v19 + 8) == self) {
                    v5 = v19 + 8;
                    int32_t v22 = v13 + v5;
                    if (v22 == 0) break;
                    v5 = i32(v22 + 0xE0);
                    if (v5 == 0) break;
                    i32(v22 + 0xE0) = 0;
                    break;
                }
                ++i;
                v5 = 0xE8;
                if (i >= v14) break;
            }
        }
    }
    return ret(v5);
}
DECOMP_PORT(00201848, 0)

static void decomp_002018E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if ((uint32_t)self >= battle_layout::kAwardsEntries) return;  // the record has 20 places
    int32_t v4 = 0x3D0000;
    if (i32(0x3D17FC) == 4) {
        int32_t v6 = i32(v4 + 0x1800);
        int32_t v8 = i32(v6 + 0x26284);
        if (v8 < 0) v8 = i32(v6 + 0x26280) - 1;
        v4 = v8 * 0x1314 + v6 + self * 4;
        i32(v4 + 0x1280) = b;
    }
    return ret(v4);
}
DECOMP_PORT(002018E0, 0)

static void decomp_00201938(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v2;
    int32_t v7;
    int32_t v9;
    int32_t v74;
    int32_t v14;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v27;
    int32_t v28;
    int32_t v30;
    int32_t v31;
    int32_t v36;
    int32_t v37;
    int32_t v41;
    int32_t v42;
    int32_t v43;
    int32_t v44;
    int32_t v48;
    int32_t v52;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    int32_t v61;
    v2 = 4;
    if (i32(0x3D17FC) == 4) {
        v7 = i32(0x3D1800);
        v9 = i32(v7 + 0x26284);
        if (v9 >= 0) {
            v2 = 0x1314;
        } else {
            v9 = i32(v7 + 0x26280) - 1;
            v2 = 0x1314;
        }
        v14 = v9 * v2 + v7;
        if (i32(v14 + 4) <= 0) {
            i32(v14 + 0x12D0) = 0;
            if (b > 0) {
                v19 = (0 - b) & 3;
                v20 = v14 + 0x1280;
                v21 = b;
                if (v19 != 0) {
                    if (v19 < 3) {
                        if (v19 >= 2) {
                            i32(v20) = -1;
                        } else {
                            i32(v14 + 0x1280) = -1;
                            v20 = v14 + 0x1284;
                            v21 = b - 1;
                            i32(v20) = -1;
                        }
                        --v21;
                        v20 += 4;
                    }
                    i32(v20) = -1;
                    --v21;
                    v20 += 4;
                    if (v21 == 0) goto L201A08;
                }
                for (;;) {
                    i32(v20) = -1;
                    v21 -= 4;
                    i32(v20 + 4) = -1;
                    i32(v20 + 8) = -1;
                    i32(v20 + 0xC) = -1;
                    v20 += 0x10;
                    if (v21 == 0) break;
                }
            }
L201A08:
            if (c == 0) {
                v42 = 0;
                if (b > 0) {
                    v43 = self;
                    v44 = b & 3;
                    if (b > 0) {
                        if (v44 == 0) {
                            v56 = i32(v43);
                            goto L201B4C;
                        }
                        if (v44 < 2) {
                            v55 = i32(v43);
                            goto L201B24;
                        }
                        v48 = i32(v43);
                        if (v44 >= 3) {
                            v43 += 4;
                            v42 = 1;
                            i32(v14 + v48 * 4 + 0x1280) = 1;
                            v48 = i32(v43);
                        }
                        v52 = v42 + 1;
                        v42 = v52;
                        v43 += 4;
                        i32(v14 + v48 * 4 + 0x1280) = v52;
                    }
                    v55 = i32(v43);
L201B24:
                    v57 = v42 + 1;
                    v42 = v57;
                    v43 += 4;
                    i32(v14 + v55 * 4 + 0x1280) = v57;
                    if (v42 >= b) goto L201BA8;
L201B48:
                    for (;;) {
                        v56 = i32(v43);
                        break;
                    }
L201B4C:
                    v61 = v42 + 1;
                    i32(v14 + v56 * 4 + 0x1280) = v61;
                    v42 = v61 + 3;
                    i32(v14 + i32(v43 + 4) * 4 + 0x1280) = v61 + 1;
                    i32(v14 + i32(v43 + 8) * 4 + 0x1280) = v61 + 2;
                    v74 = i32(v43 + 0xC);
                    v43 += 0x10;
                    i32(v14 + v74 * 4 + 0x1280) = v61 + 3;
                    if (v42 < b) goto L201B48;
                }
            } else {
                if (b > 0) {
                    v27 = v14 + 0x1280;
                    v28 = (0 - b) & 3;
                    v30 = self;
                    v31 = b;
                    if (v28 != 0) {
                        if (v28 < 3) {
                            if (v28 >= 2) {
                                v36 = i32(v30);
                            } else {
                                v30 = self + 4;
                                v31 = b - 1;
                                v27 = v14 + 0x1284;
                                i32(v14 + 0x1280) = i32(self);
                                v36 = i32(v30);
                            }
                            --v31;
                            v30 += 4;
                            i32(v27) = v36;
                            v27 += 4;
                        }
                        v37 = i32(v30);
                        --v31;
                        v30 += 4;
                        i32(v27) = v37;
                        v27 += 4;
                        if (v31 == 0) goto L201BA8;
                    }
                    for (;;) {
                        v31 -= 4;
                        i32(v27) = i32(v30);
                        i32(v27 + 4) = i32(v30 + 4);
                        i32(v27 + 8) = i32(v30 + 8);
                        v41 = i32(v30 + 0xC);
                        v30 += 0x10;
                        i32(v27 + 0xC) = v41;
                        v27 += 0x10;
                        if (v31 == 0) {
                            v2 = 1;
                            goto L201BAC;
                        }
                    }
                }
            }
L201BA8:
            v2 = 1;
L201BAC:
            i32(v14 + 0x12D0) = v2;
        }
    }
    return ret(v2);
}
DECOMP_PORT(00201938, 0)

static void decomp_00201BB8(void) {
    const int32_t self = arg(0);
    const int32_t b = std::min<int32_t>(arg(1), battle_layout::kAwardsEntries);
    const int32_t c = arg(2);
    int32_t v2;
    int32_t v4;
    int32_t v9;
    int32_t v73;
    int32_t i;
    int32_t v79;
    int32_t v16;
    int32_t v82;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v36;
    int32_t v37;
    int32_t v41;
    int32_t v42;
    int32_t v43;
    int32_t v47;
    int32_t v51;
    int32_t v54;
    int32_t v55;
    int32_t v56;
    int32_t v60;
    v2 = self;
    v4 = 4;
    if (i32(0x3D17FC) == 4) {
        v9 = i32(0x3D1800);
        v16 = i32(v9 + 0x26284) * 0x1314 + v9;
        v4 = i32(v16 + 4);
        if (v4 <= 0) {
            i32(v16 + 0x127C) = 0;
            if (b > 0) {
                v20 = (0 - b) & 3;
                v21 = v16 + 0x122C;
                v22 = b;
                if (v20 != 0) {
                    if (v20 < 3) {
                        if (v20 >= 2) {
                            i32(v21) = -1;
                        } else {
                            i32(v16 + 0x122C) = -1;
                            v21 = v16 + 0x1230;
                            v22 = b - 1;
                            i32(v21) = -1;
                        }
                        --v22;
                        v21 += 4;
                    }
                    i32(v21) = -1;
                    --v22;
                    v21 += 4;
                    if (v22 == 0) goto L201C78;
                }
                for (;;) {
                    i32(v21) = -1;
                    v22 -= 4;
                    i32(v21 + 4) = -1;
                    i32(v21 + 8) = -1;
                    i32(v21 + 0xC) = -1;
                    v21 += 0x10;
                    if (v22 == 0) break;
                }
            }
L201C78:
            if (c == 0) {
                v42 = 0;
                if (b > 0) {
                    v43 = b & 3;
                    if (b > 0) {
                        if (v43 == 0) {
                            v55 = i32(v2);
                            goto L201DB4;
                        }
                        if (v43 < 2) {
                            v54 = i32(v2);
                            goto L201D90;
                        }
                        v47 = i32(v2);
                        if (v43 >= 3) {
                            v2 += 4;
                            v42 = 1;
                            i32(v16 + v47 * 4 + 0x122C) = 1;
                            v47 = i32(v2);
                        }
                        v51 = v42 + 1;
                        v42 = v51;
                        v2 += 4;
                        i32(v16 + v47 * 4 + 0x122C) = v51;
                    }
                    v54 = i32(v2);
L201D90:
                    v56 = v42 + 1;
                    v42 = v56;
                    v2 += 4;
                    i32(v16 + v54 * 4 + 0x122C) = v56;
                    if (v42 >= b) goto L201E10;
L201DB0:
                    for (;;) {
                        v55 = i32(v2);
                        break;
                    }
L201DB4:
                    v60 = v42 + 1;
                    i32(v16 + v55 * 4 + 0x122C) = v60;
                    v42 = v60 + 3;
                    i32(v16 + i32(v2 + 4) * 4 + 0x122C) = v60 + 1;
                    i32(v16 + i32(v2 + 8) * 4 + 0x122C) = v60 + 2;
                    v73 = i32(v2 + 0xC);
                    v2 += 0x10;
                    i32(v16 + v73 * 4 + 0x122C) = v60 + 3;
                    if (v42 < b) goto L201DB0;
                }
            } else {
                if (b > 0) {
                    v28 = v16 + 0x122C;
                    v29 = (0 - b) & 3;
                    v30 = v2;
                    v31 = b;
                    if (v29 != 0) {
                        if (v29 < 3) {
                            if (v29 >= 2) {
                                v36 = i32(v30);
                            } else {
                                v30 = v2 + 4;
                                v28 = v16 + 0x1230;
                                v31 = b - 1;
                                i32(v16 + 0x122C) = i32(v2);
                                v36 = i32(v30);
                            }
                            --v31;
                            v30 += 4;
                            i32(v28) = v36;
                            v28 += 4;
                        }
                        v37 = i32(v30);
                        --v31;
                        v30 += 4;
                        i32(v28) = v37;
                        v28 += 4;
                        if (v31 == 0) goto L201E10;
                    }
                    for (;;) {
                        v31 -= 4;
                        i32(v28) = i32(v30);
                        i32(v28 + 4) = i32(v30 + 4);
                        i32(v28 + 8) = i32(v30 + 8);
                        v41 = i32(v30 + 0xC);
                        v30 += 0x10;
                        i32(v28 + 0xC) = v41;
                        v28 += 0x10;
                        if (v31 == 0) {
                            v4 = 1;
                            goto L201E14;
                        }
                    }
                }
            }
L201E10:
            v4 = 1;
L201E14:
            i = 0;
            i32(v16 + 0x127C) = v4;
            if (b > 0) {
                for (;;) {
                    v79 = i * 4;
                    v82 = i * 0xE8;
                    ++i;
                    v4 = i < b;
                    i32(v82 + v16 + 0x8C) = i32(v16 + v79 + 0x122C);
                    if (v4 == 0) break;
                }
            }
        }
    }
    return ret(v4);
}
DECOMP_PORT(00201BB8, 0)

static void decomp_00201E58(void) {
    Frame frame(0x60);
    int32_t v71;
    i32(0x3D17FC) = 1;
    int32_t v11 = i32(0x3D1800);
    call(f_003A5FD0, 0x201EA0, v11, 0, 0x26280);
    int32_t v21 = i32(0x3D1800);
    i32(v11 + 0x26284) = -1;
    i32(v11 + 0x26280) = 0;
    call(f_0012DC30, 0x201EBC, v21);
    int32_t v28 = 0x3CF9E0;
    i32(0x3CFA08) = -1;
    for (;;) {
        call(f_003A5FD0, 0x201EE0, v28 + 8, 0, 0x1E);
        i32(v28 + 0x54) = -1;
        call(f_003A5FD0, 0x201EF4, v28 + 0x34, 0, 0x1E);
        v28 += 0x58;
        if (v28 < 0x3CFDA8) {
            i32(v28 + 0x28) = -1;
        } else {
            int32_t v46 = 0x3CFDA8;
            int32_t v47 = 0x3CFDB0;
            i32(0x3CFDF4) = -1;
            for (;;) {
                call(f_003A5FD0, 0x201F30, v47, 0, 0x19);
                int32_t v55 = v46 + 0x71;
                call(f_003A5FD0, 0x201F44, v46 + 0x21, 0, 0x28);
                i32(v46 + 0x9C) = -1;
                call(f_003A5FD0, 0x201F58, v47 + 0x50, 0, 0x19);
                v46 += 0xA0;
                v47 += 0xA0;
                v71 = call(f_003A5FD0, 0x201F70, v55, 0, 0x28);
                if ((uint32_t)v46 >= (uint32_t)0x3D14C8) return ret(v71);
                i32(v46 + 0x4C) = -1;
            }
        }
    }
}
DECOMP_PORT(00201E58, kDiffNoResult)

static void decomp_00201FA0(void) {
    Frame frame(0x20);
    int32_t v5 = i32(0x3D1800);
    call(f_003A5FD0, 0x201FC8, v5, 0, 0x26280);
    i32(v5 + 0x26284) = -1;
    i32(v5 + 0x26280) = 0;
    return ret(-1);
}
DECOMP_PORT(00201FA0, kDiffNoResult)

static void decomp_00201FF0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t i;
    int32_t v11;
    int32_t v15;
    i = 0;
    if (i32(0x3D17F8) > 0) {
        for (;;) {
            v11 = i * 0x84;
            if (i32(v11 + 0x3D1664) == self) {
                v15 = i32(v11 + 0x3D1668);
                v17 = v15 + 8;
                if (v15 == 0) goto L202078;
                return ret(v17);
            }
            ++i;
            if (i >= i32(0x3D17F8)) break;
        }
    }
    if (i32(0x4950F0) == 0) {
        i32(0x4950F0) = 1;
        call(f_00331E48, 0x202074, 0x405320, 0x405328 /* "AwardsGetDriverEveTitle: tried to get title for non-player d" */, i);
    }
L202078:
    v17 = 0;
    return ret(v17);
}
DECOMP_PORT(00201FF0, 0)

static void decomp_00202088(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v12;
    int32_t v7 = 0x3CFDA8;
    int32_t v9 = i32(0x3CFDA8);
    for (;;) {
        if (v9 == self) {
            v10 = v7;
            break;
        }
        v12 = v7 + 0x50;
        if (i32(v7 + 0x50) == self) {
            v10 = v12;
            break;
        }
        v7 += 0xA0;
        if (v7 >= 0x3D14C8) {
            call(f_00331DF0, 0x2020E4, 0x403010 /* "get_award_type: type %d not found!" */, self, 0x3D14C8);
            v10 = 0x3CFDA8;
            break;
        }
        v9 = i32(v7);
    }
    return ret(v10 + 0x21);
}
DECOMP_PORT(00202088, 0)

static void decomp_00202100(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t v34;
    int32_t v14;
    int32_t i = 0;
    if (i32(0x3D17F8) > 0) {
        for (;;) {
            v14 = i * 0x84;
            int32_t v17 = i32(0x3D17F8);
            if (i32(v14 + 0x3D1664) == b) {
                int32_t v24 = v14 + self * 0x3C + 0x3D15E8;
                if (i8(v24) != 0) {
                    v32 = i8(v24 + 0x19);
                } else {
                    call(f_003A7068, 0x20216C, v24, 0x404260, i, 0x3D15E8, 0x3D0000, 0x3D0000, self);
                    v32 = i8(v24 + 0x19);
                }
                v34 = v24;
                if (v32 != 0) return ret(v34);
                call(f_003A7068, 0x202188, v24 + 0x19, 0x404260);
                v34 = v24;
                return ret(v34);
            }
            ++i;
            if (i >= v17) break;
        }
    }
    call(f_00331E48, 0x2021AC, 0x4052E8 /* "AwardsGetDriverAward: WARNING: driver %d not found!" */, b, i);
    v34 = 0;
    return ret(v34);
}
DECOMP_PORT(00202100, 0)

static void decomp_002021C0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v13;
    int32_t i = 0;
    if (i32(0x3D17F8) > 0) {
        for (;;) {
            v13 = i * 0x84;
            if (i32(v13 + 0x3D1664) == self) {
                v17 = i32(v13 + 0x3D1660);
                return ret(v17);
            }
            ++i;
            if (i >= i32(0x3D17F8)) break;
        }
    }
    call(f_00331E48, 0x202228, 0x4052A8 /* "AwardsGetDriverAwardCount: WARNING: driver %d not found!" */, self, i);
    v17 = 0;
    return ret(v17);
}
DECOMP_PORT(002021C0, 0)

static void decomp_00202238(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v70;
    int32_t v5 = 0x14;
    int32_t v7 = 0x3D1590;
    for (;;) {
        call_at(i32(v7), 0x202284, self, b, c);
        v5 -= 7;
        call_at(i32(v7 + 4), 0x20229C, self, b, c);
        call_at(i32(v7 + 8), 0x2022B0, self, b, c);
        call_at(i32(v7 + 0xC), 0x2022C4, self, b, c);
        call_at(i32(v7 + 0x10), 0x2022D8, self, b, c);
        call_at(i32(v7 + 0x14), 0x2022EC, self, b, c);
        v70 = call_at(i32(v7 + 0x18), 0x202300, self, b, c);
        v7 += 0x1C;
        if (v5 < 0) return ret(v70);
    }
}
DECOMP_PORT(00202238, 0)

static void decomp_00202328(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v29;
    int32_t v9 = i32(self + 0x26280);
    int32_t v10 = 0x1314;
    if (v9 != 0) {
        int32_t i = 0;
        v10 = self + v9 * v10 - 0x1314;
        if (c > 0) {
            int32_t v17 = v10 + 0x12E0;
            v10 = i * 0x10;
            for (;;) {
                if (i32(v17 + v10) == 4) {
                    int32_t v23 = 0x3CF9E0;
                    int32_t v24 = b + i * 0x84;
                    int32_t v28 = 0x3CF9E0;
                    for (;;) {
                        v10 = i32(v23);
                        v29 = v28;
                        if (v10 == 0x15) break;
                        v10 = i32(v23 + 0x2C);
                        v29 += 0x2C;
                        if (v10 == 0x15) break;
                        v23 += 0x58;
                        v28 += 0x58;
                        if (v23 >= 0x3CFDA8) {
                            v10 = call(f_00331DF0, 0x2023D0, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0x15, 0x15, 0x3CFDA8);
                            v29 = 0;
                            break;
                        }
                    }
                    int32_t v36 = i32(v29 + 0x28);
                    if (v36 < 0) break;
                    v10 = i32(v24 + 0x80);
                    if (v10 == 0) {
                        i32(v24 + 0x80) = v29;
                        break;
                    }
                    v10 = v36 < i32(v10 + 0x28);
                    if (v10 == 0) break;
                    i32(v24 + 0x80) = v29;
                    break;
                }
                ++i;
                v10 = i * 0x10;
                if (i >= c) break;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(00202328, 0)

static void decomp_00202420(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v29;
    int32_t v9 = i32(self + 0x26280);
    int32_t v10 = 0x1314;
    if (v9 != 0) {
        int32_t i = 0;
        v10 = self + v9 * v10 - 0x1314;
        if (c > 0) {
            int32_t v17 = v10 + 0x12E0;
            v10 = i * 0x10;
            for (;;) {
                if (i32(v17 + v10) == 3) {
                    int32_t v23 = 0x3CF9E0;
                    int32_t v24 = b + i * 0x84;
                    int32_t v28 = 0x3CF9E0;
                    for (;;) {
                        v10 = i32(v23);
                        v29 = v28;
                        if (v10 == 0x14) break;
                        v10 = i32(v23 + 0x2C);
                        v29 += 0x2C;
                        if (v10 == 0x14) break;
                        v23 += 0x58;
                        v28 += 0x58;
                        if (v23 >= 0x3CFDA8) {
                            v10 = call(f_00331DF0, 0x2024C8, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0x14, 0x14, 0x3CFDA8);
                            v29 = 0;
                            break;
                        }
                    }
                    int32_t v36 = i32(v29 + 0x28);
                    if (v36 < 0) break;
                    v10 = i32(v24 + 0x80);
                    if (v10 == 0) {
                        i32(v24 + 0x80) = v29;
                        break;
                    }
                    v10 = v36 < i32(v10 + 0x28);
                    if (v10 == 0) break;
                    i32(v24 + 0x80) = v29;
                    break;
                }
                ++i;
                v10 = i * 0x10;
                if (i >= c) break;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(00202420, 0)

static void decomp_00202518(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v29;
    int32_t v9 = i32(self + 0x26280);
    int32_t v10 = 0x1314;
    if (v9 != 0) {
        int32_t i = 0;
        v10 = self + v9 * v10 - 0x1314;
        if (c > 0) {
            int32_t v17 = v10 + 0x12E0;
            v10 = i * 0x10;
            for (;;) {
                if (i32(v17 + v10) == 2) {
                    int32_t v23 = 0x3CF9E0;
                    int32_t v24 = b + i * 0x84;
                    int32_t v28 = 0x3CF9E0;
                    for (;;) {
                        v10 = i32(v23);
                        v29 = v28;
                        if (v10 == 0x13) break;
                        v10 = i32(v23 + 0x2C);
                        v29 += 0x2C;
                        if (v10 == 0x13) break;
                        v23 += 0x58;
                        v28 += 0x58;
                        if (v23 >= 0x3CFDA8) {
                            v10 = call(f_00331DF0, 0x2025C0, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0x13, 0x13, 0x3CFDA8);
                            v29 = 0;
                            break;
                        }
                    }
                    int32_t v36 = i32(v29 + 0x28);
                    if (v36 < 0) break;
                    v10 = i32(v24 + 0x80);
                    if (v10 == 0) {
                        i32(v24 + 0x80) = v29;
                        break;
                    }
                    v10 = v36 < i32(v10 + 0x28);
                    if (v10 == 0) break;
                    i32(v24 + 0x80) = v29;
                    break;
                }
                ++i;
                v10 = i * 0x10;
                if (i >= c) break;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(00202518, 0)

static void decomp_00202610(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v29;
    int32_t v9 = i32(self + 0x26280);
    int32_t v10 = 0x1314;
    if (v9 != 0) {
        int32_t i = 0;
        v10 = self + v9 * v10 - 0x1314;
        if (c > 0) {
            int32_t v17 = v10 + 0x12E0;
            v10 = i * 0x10;
            for (;;) {
                if (i32(v17 + v10) == 1) {
                    int32_t v23 = 0x3CF9E0;
                    int32_t v24 = b + i * 0x84;
                    int32_t v28 = 0x3CF9E0;
                    for (;;) {
                        v10 = i32(v23);
                        v29 = v28;
                        if (v10 == 0x12) break;
                        v10 = i32(v23 + 0x2C);
                        v29 += 0x2C;
                        if (v10 == 0x12) break;
                        v23 += 0x58;
                        v28 += 0x58;
                        if (v23 >= 0x3CFDA8) {
                            v10 = call(f_00331DF0, 0x2026B8, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, 0x12, 0x12, 0x3CFDA8);
                            v29 = 0;
                            break;
                        }
                    }
                    int32_t v36 = i32(v29 + 0x28);
                    if (v36 < 0) break;
                    v10 = i32(v24 + 0x80);
                    if (v10 == 0) {
                        i32(v24 + 0x80) = v29;
                        break;
                    }
                    v10 = v36 < i32(v10 + 0x28);
                    if (v10 == 0) break;
                    i32(v24 + 0x80) = v29;
                    break;
                }
                ++i;
                v10 = i * 0x10;
                if (i >= c) break;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(00202610, 0)

static void decomp_00202708(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00202708, 0)

static void decomp_00202710(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001FD960, i32(self + 0x26284) * 0x1314 + self, b);
}
DECOMP_PORT(00202710, kDiffNoResult)

static void decomp_00202730(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_001FDB20, i32(self + 0x26284) * 0x1314 + self, b, c, self);
}
DECOMP_PORT(00202730, kDiffNoResult)

static void decomp_00202750(void) {
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 0x26284);
    if (v4 < 0) return ret(v4);
    int32_t v9 = v4 * 0x1314 + self;
    return tail(f_001F0FA8, v9 + 8, i32(v9 + 0x1228));
}
DECOMP_PORT(00202750, kDiffNoResult)

static void decomp_00202788(void) {
    const int32_t self = arg(0);
    int32_t v12 = self + i32(self + 0x26284) * 0x1314 + 4;
    i32(v12) = i32(v12) + 1;
    int32_t v18 = i32(self + 0x26284) * 0x1314;
    int32_t v19 = self + v18;
    int32_t v20 = self + v18 + 4;
    i32(v19 + 0x127C) = 0;
    int32_t v22 = i32(v20);
    i32(v19 + 0x12D0) = 0;
    return tail(f_00331E48, 0x403D98 /* "AwardsAdvanceRound: %d rounds passed" */, v22, self + 0x20000, v20, v19, 0x1314);
}
DECOMP_PORT(00202788, kDiffNoResult)

static void decomp_002027E0(void) {
    Frame frame(0x60);
    int32_t v36;
    int32_t v6 = 0x3CFDA8;
    int32_t v12 = 0x3CFDB0;
    i32(0x3CFDF4) = -1;
    for (;;) {
        call(f_003A5FD0, 0x202828, v12, 0, 0x19);
        int32_t v20 = v6 + 0x71;
        call(f_003A5FD0, 0x20283C, v6 + 0x21, 0, 0x28);
        i32(v6 + 0x9C) = -1;
        call(f_003A5FD0, 0x202850, v12 + 0x50, 0, 0x19);
        v6 += 0xA0;
        v12 += 0xA0;
        v36 = call(f_003A5FD0, 0x202868, v20, 0, 0x28);
        if ((uint32_t)v6 >= (uint32_t)0x3D14C8) return ret(v36);
        i32(v6 + 0x4C) = -1;
    }
}
DECOMP_PORT(002027E0, 0)

static void decomp_00202898(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v12;
    int32_t v7 = 0x3CFDA8;
    int32_t v9 = i32(0x3CFDA8);
    for (;;) {
        if (v9 == self) {
            v10 = v7;
            break;
        }
        v12 = v7 + 0x50;
        if (i32(v7 + 0x50) == self) {
            v10 = v12;
            break;
        }
        v7 += 0xA0;
        if (v7 >= 0x3D14C8) {
            call(f_00331DF0, 0x2028F4, 0x403010 /* "get_award_type: type %d not found!" */, self, 0x3D14C8);
            v10 = 0x3CFDA8;
            break;
        }
        v9 = i32(v7);
    }
    return ret(v10 + 0x21);
}
DECOMP_PORT(00202898, 0)

static void decomp_00202910(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13;
    int32_t v15;
    int32_t v9 = 0x3CFDA8;
    int32_t v12 = i32(0x3CFDA8);
    for (;;) {
        if (v12 == b) {
            v13 = v9;
            break;
        }
        v15 = v9 + 0x50;
        if (i32(v9 + 0x50) == b) {
            v13 = v15;
            break;
        }
        v9 += 0xA0;
        if (v9 >= 0x3D14C8) {
            v13 = 0x3CFDA8;
            call(f_00331DF0, 0x20297C, 0x403010 /* "get_award_type: type %d not found!" */, b, b);
            break;
        }
        v12 = i32(v9);
    }
    call(f_003A7C70, 0x20298C, self, v13 + 8, 0x19);
    i8(self + 0x18) = 0;
    i8(self + 0x19) = 0;
    int32_t v31 = i32(v13);
    i32(self + 0x34) = i32(v13 + 0x4C);
    i32(self + 0x38) = v31;
    return ret(v31);
}
DECOMP_PORT(00202910, 0)

static void decomp_002029B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v12;
    int32_t v7 = 0x3CFDA8;
    int32_t v9 = i32(0x3CFDA8);
    for (;;) {
        if (v9 == self) {
            v10 = v7;
            break;
        }
        v12 = v7 + 0x50;
        if (i32(v7 + 0x50) == self) {
            v10 = v12;
            break;
        }
        v7 += 0xA0;
        if (v7 >= 0x3D14C8) {
            call(f_00331DF0, 0x202A14, 0x403010 /* "get_award_type: type %d not found!" */, self, 0x3D14C8);
            v10 = 0x3CFDA8;
            break;
        }
        v9 = i32(v7);
    }
    return ret(v10);
}
DECOMP_PORT(002029B8, 0)

static void decomp_00202A28(void) {
    Frame frame(0x40);
    int32_t v22;
    int32_t v5 = 0x3CF9E0;
    i32(0x3CFA08) = -1;
    for (;;) {
        call(f_003A5FD0, 0x202A60, v5 + 8, 0, 0x1E);
        i32(v5 + 0x54) = -1;
        call(f_003A5FD0, 0x202A74, v5 + 0x34, 0, 0x1E);
        v5 += 0x58;
        v22 = v5 < 0x3CFDA8;
        if (v22 == 0) return ret(v22);
        i32(v5 + 0x28) = -1;
    }
}
DECOMP_PORT(00202A28, 0)

static void decomp_00202AA0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v9;
    int32_t v11;
    int32_t v3 = 0x3CF9E0;
    int32_t v8 = i32(0x3CF9E0);
    for (;;) {
        if (v8 == self) {
            v9 = v3;
            break;
        }
        v11 = v3 + 0x2C;
        if (i32(v3 + 0x2C) == self) {
            v9 = v11;
            break;
        }
        v3 += 0x58;
        if (v3 >= 0x3CFDA8) {
            call(f_00331DF0, 0x202AFC, 0x4028C8 /* "Awards: get_title_info did not find title for type %d" */, self, 0x3CFDA8);
            v9 = 0;
            break;
        }
        v8 = i32(v3);
    }
    return ret(v9);
}
DECOMP_PORT(00202AA0, 0)

static void decomp_00202B10(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v7 = call(f_0012A270, 0x202B28);
    int32_t v11 = v7 - 1;
    if (v7 > 0) {
        for (;;) {
            v17 = v11;
            if (call(f_00179920, 0x202B40, v11) == self) return ret(v17);
            --v11;
            if (v17 <= 0) break;
        }
    }
    v17 = -1;
    return ret(v17);
}
DECOMP_PORT(00202B10, 0)

static void decomp_00202B70(void) {
    const int32_t self = arg(0);
    if ((uint32_t)self < (uint32_t)6) {
        if (self == 1) return ret(0x4026A8 /* "went out of bounds" */);
        if (self == 2) return ret(0x4026C0 /* "car was impaired" */);
        if (self == 3) return ret(0x4026D8 /* "timer ran out" */);
        if (self == 4) return ret(0x4026E8 /* "was too slow" */);
        if (self != 5) return ret(0x402698 /* "did not go out" */);
    }
    return ret(0x4026F8 /* "an unknown reason" */);
}
DECOMP_PORT(00202B70, 0)

static void decomp_00202BE0(void) {
    Frame frame(0x20);
    i32(0x495118) = call(f_0012E7D0, 0x202BFC, 0x1800, 0x405560 /* "dmg_car_info" */);
    return tail(frame, f_00203150);
}
DECOMP_PORT(00202BE0, kDiffNoResult)

static void decomp_00202C18(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v13 = 0;
    if (i32(self + 0x3A4) > 0) {
        for (;;) {
            int32_t v16 = v13 + 1;
            int32_t v23 = self + v13 * 0xE4 + 4;
            int32_t v25 = v23 + 0x84;
            int32_t v29 = i32(0x495118) + i32(v23 + 0x3C) * 0x30;
            int32_t v30 = v29 + 0x30;
            for (;;) {
                int32_t v32 = i32(v29);
                f32(v25 + 4) = f32(v29 + 4);
                i32(v25) = v32;
                f32(v25 + 0x10) = f32(v29 + 8);
                if (v32 < 0) {
                    i32(v25 + 8) = 0;
                    i32(v25 + 0x14) = 0;
                } else {
                    int32_t car = call(f_00179A08, 0x202CAC, v32);
                    int32_t v38 = i32(car + 0x1BE8);
                    f32(v25 + 8) = f32(car + 0x1BEC);
                    i32(v25 + 0x14) = v38;
                    f32(v25 + 0xC) = f32(car + 0x1BF0);
                }
                int32_t v41 = v25 + 0x18;
                int32_t v43 = i32(v29 + 0xC);
                f32(v41 + 4) = f32(v29 + 0x10);
                i32(v25 + 0x18) = v43;
                f32(v41 + 0x10) = f32(v29 + 0x14);
                if (v43 < 0) {
                    i32(v41 + 0x14) = 0;
                    i32(v41 + 8) = 0;
                    v29 += 0x18;
                } else {
                    v29 += 0x18;
                    int32_t car2 = call(f_00179A08, 0x202CFC, v43);
                    int32_t v49 = i32(car2 + 0x1BE8);
                    f32(v41 + 8) = f32(car2 + 0x1BEC);
                    i32(v41 + 0x14) = v49;
                    f32(v41 + 0xC) = f32(car2 + 0x1BF0);
                }
                v25 += 0x30;
                if (v29 >= v30) {
                    v13 = v16;
                    if (v13 < i32(self + 0x3A4)) break;
                    return tail(frame, f_001DB158, self);
                }
            }
        }
    }
    return tail(frame, f_001DB158, self);
}
DECOMP_PORT(00202C18, kDiffNoResult)

static void decomp_00202D70(void) {
    Frame frame(0x10);
    call(f_00119290, 0x202D84, 0x495110);
    Num r10 = f32(0x3F0FF4);
    f32(0x495108) = r10;
    f32(0x49510C) = r10;
    return ret_f(r10, 0x490000);
}
DECOMP_PORT(00202D70, kDiffFloatRet)

static void decomp_00202FB0(void) {
    Num r33;
    int32_t v4;
    int32_t v5;
    int32_t v39;
    Num r42;
    int32_t v48;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    Num r51;
    Num r24;
    int32_t v30;
    v4 = i32(0x495118);
    v5 = 0;
    v18 = 0;
    for (;;) {
        v19 = v5 + 1;
        v20 = v18 + v4;
        if (i32(v20) < 0) {
            v30 = i32(v20 + 0xC);
        } else {
            r24 = f32(v20 + 4) + 0.016683351f;
            f32(v20 + 4) = r24;
            if (!(1.5f < r24)) {
                if (!(0.5f < r24)) {
                    v30 = i32(v20 + 0xC);
                    goto L203054;
                }
                f32(v20 + 8) = max(f32(v20 + 8) - 0.008341676f, 0.0f);
            } else {
                i32(v20) = -1;
            }
            v30 = i32(v20 + 0xC);
        }
L203054:
        if (v30 >= 0) {
            r33 = f32(v20 + 0x10) + 0.016683351f;
            f32(v20 + 0x10) = r33;
            if (!(1.5f < r33)) {
                if (!(0.5f < r33)) {
                    v39 = i32(v20 + 0x18);
                    goto L2030A0;
                }
                f32(v20 + 0x14) = max(f32(v20 + 0x14) - 0.008341676f, 0.0f);
            } else {
                i32(v20 + 0xC) = -1;
            }
        }
        v39 = i32(v20 + 0x18);
L2030A0:
        if (v39 >= 0) {
            r42 = f32(v20 + 0x1C) + 0.016683351f;
            f32(v20 + 0x1C) = r42;
            if (!(1.5f < r42)) {
                if (!(0.5f < r42)) {
                    v48 = i32(v20 + 0x24);
                    goto L2030EC;
                }
                f32(v20 + 0x20) = max(f32(v20 + 0x20) - 0.008341676f, 0.0f);
            } else {
                i32(v20 + 0x18) = -1;
            }
        }
        v48 = i32(v20 + 0x24);
L2030EC:
        if (v48 >= 0) {
            r51 = f32(v20 + 0x28) + 0.016683351f;
            f32(v20 + 0x28) = r51;
            if (!(1.5f < r51)) {
                if (!(0.5f < r51)) {
                    v5 = v19;
                    goto L203138;
                }
                f32(v20 + 0x2C) = max(f32(v20 + 0x2C) - 0.008341676f, 0.0f);
            } else {
                i32(v20 + 0x24) = -1;
            }
        }
        v5 = v19;
L203138:
        v18 = v5 * 0x30;
        if (v5 >= 0x80) return ret(v18);
    }
}
DECOMP_PORT(00202FB0, kDiffNoResult)
