// Old graphics chip: start, frames, blocks sent to its vector unit.
// Builds packets for the old graphics chip, so it is not counted as done: clearing the screen and the depth, start and end of a frame, copying the
// finished picture to the display, the fade and blur passes over it, and the start and stop of the interrupts. Its data: the display settings at
// 0x4D7C00-0x4D7CD0 and the two picture buffers at 0x4D8BC8. Waits for the chip let interrupts in through wait_turn().
// Names it looks up (settings, widgets, parts): vblank, VU1, VIF1, DMAC1, timeout.
// Memory it takes, bytes: "clear_GS" 262144.
// State: 0x4D7CCC, 0x4D7C4C, 0x3E57DC, 0x4D7D10, 0x3E57A4, 0x4D7C5C, 0x3E57EC, 0x4D7C04, 0x4D7C28, 0x4D7C2C.
// Called by: view, textures, model_render, graphics_setup, chip_shapes, flares, menu_settings, race_screens, canvas.
// Native code around it: render_trace.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/draw_state.h"
#include "layout/view.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E7D0(void), f_00331DF0(void), f_00331E48(void), f_0033C060(void), f_00359FC8(void);
void f_0035A0D0(void), f_0035A118(void), f_0035A250(void), f_0035A278(void), f_0035A290(void), f_0035A330(void), f_0035A478(void);
void f_0035A508(void), f_0035A5D8(void), f_0035A6E0(void), f_0035A810(void), f_0035ABF8(void), f_0035AD70(void), f_0035ADF8(void);
void f_0035AEF8(void), f_0035AF50(void), f_0035AFD8(void), f_0035B010(void), f_0035B060(void), f_0035B278(void), f_0035B330(void);
void f_0035B3D0(void), f_0035B8B8(void), f_0035BA10(void), f_0035BBD0(void), f_0035BE08(void), f_0035C3F8(void), f_0035C870(void);
void f_0035CD28(void), f_0035DAD0(void), f_0035E120(void), f_0035E200(void), f_0035E6D0(void), f_0035E948(void), f_0035EA18(void);
void f_0035EB70(void), f_0035EBF0(void), f_0035ED08(void), f_0035F908(void), f_00360680(void), f_00360808(void), f_00360A70(void);
void f_00360C78(void), f_00360E18(void), f_003613C0(void), f_00361F80(void), f_003620A8(void), f_00363218(void), f_00363640(void);
void f_00363708(void), f_003647B0(void), f_00365208(void), f_00365238(void), f_00365270(void), f_00365350(void), f_003653C8(void);
void f_00365428(void), f_00365550(void), f_00365578(void), f_003656E0(void), f_003659E8(void), f_00365A00(void), f_00366868(void);
void f_00366C80(void), f_00366C88(void), f_00366CD0(void), f_00366D30(void), f_00366E58(void), f_00388768(void), f_00388908(void);
void f_00389150(void), f_003891E8(void), f_00389500(void), f_003896E8(void), f_00389E88(void), f_0039BB28(void), f_0039BD68(void);
void f_0039BFF8(void), f_003A30D0(void), f_003A3CC8(void), f_003A5FD0(void), f_003AF8C0(void), f_003AF8E0(void), f_003AF8F0(void);
void f_003AF910(void), f_003AFE60(void), f_003B06C0(void), f_003B0728(void), f_003B0790(void), f_003B07F8(void);
}

using namespace decomp_lang;

// Waits until the chip has taken the last list: its state at 0x3E57F0 is then 1 (idle) or 7. Looks `looks` times between two
// interrupts and gives up, with a panic, after 50 million looks. Returns what is left in $v0.
static int32_t wait_for_chip(int32_t looks, int32_t print_ra, int32_t dump_ra, int32_t panic_ra) {
    if (i32(0x3E57F0) == 1) return 1;
    if (i32(0x3E57F0) == 7) return 7;
    int32_t state = 0;
    for (int32_t left = 0x2FAF080; left > 0; wait_turn()) {
        for (int32_t look = 0; look < looks; ++look) {
            --left;
            for (int32_t done : {1, 7}) {
                state = i32(0x3E57F0);
                if (state == done && left > 0) return state;
                if (state == done) goto gave_up;
            }
        }
        if (left <= 0) break;
    }
gave_up:
    call(f_00331E48, print_ra, 0x429AC0 /* "dma: (dmaSync) timed out" */, 0x3E0000);
    call(f_00366868, dump_ra);
    return call(f_00331DF0, panic_ra, 0x429AC0 /* "dma: (dmaSync) timed out" */);
}

// ChipVideoStaticInit
static void decomp_00359F60(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x359F74, 0x4D6F20));
}
DECOMP_PORT(00359F60, 0)

// VidGetVideoModeInfo
static void decomp_00359F80(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v12;
    if ((uint32_t)self >= (uint32_t)7) {
        call(f_00331DF0, 0x359FB8, 0x4297A0 /* "VidGetVideoModeInfo(%d): Unknown video mode" */, self);
        v12 = 0;
    } else {
        v12 = self * 0x18 + 0x3E56E8;
    }
    return ret(v12);
}
DECOMP_PORT(00359F80, 0)

// GeometryUnitClear
static void decomp_00359FC8(void) {
    Frame frame(0x20);
    i32(frame.sp + 0xC) = 0x3E3E3E3E;
    int32_t v5 = 0;
    i32(frame.sp) = 0x3E3E3E3E;
    int32_t v6 = 0x1100C000;
    i32(frame.sp + 4) = 0x3E3E3E3E;
    i32(frame.sp + 8) = 0x3E3E3E3E;
    for (;;) {
        v5 += 0x10;
        q128(v6) = q128(frame.sp);
        q128(v6 + 0x10) = q128(frame.sp);
        q128(v6 + 0x20) = q128(frame.sp);
        q128(v6 + 0x30) = q128(frame.sp);
        q128(v6 + 0x40) = q128(frame.sp);
        q128(v6 + 0x50) = q128(frame.sp);
        q128(v6 + 0x60) = q128(frame.sp);
        q128(v6 + 0x70) = q128(frame.sp);
        q128(v6 + 0x80) = q128(frame.sp);
        q128(v6 + 0x90) = q128(frame.sp);
        q128(v6 + 0xA0) = q128(frame.sp);
        q128(v6 + 0xB0) = q128(frame.sp);
        q128(v6 + 0xC0) = q128(frame.sp);
        q128(v6 + 0xD0) = q128(frame.sp);
        q128(v6 + 0xE0) = q128(frame.sp);
        q128(v6 + 0xF0) = q128(frame.sp);
        v6 += 0x100;
        if ((uint32_t)v5 >= (uint32_t)0x400) {
            i32(frame.sp + 0x10) = 0x8000;
            i32(frame.sp + 0x14) = 0x10224000;
            i32(frame.sp + 0x18) = 4;
            i32(frame.sp + 0x1C) = 0x3E3E3E3E;
            q128(0x1100C000) = q128(frame.sp + 0x10);
            q128(0x1100C8F0) = R128{};
            return ret(0);
        }
    }
}
DECOMP_PORT(00359FC8, kDiffNoResult)

// GeometryUnitInit
static void decomp_0035A0D0(void) {
    Frame frame(0x10);
    int32_t v4 = call(f_00366D30, 0x35A0E0, 1);
    i32(v4 + 0xC) = 0x2000190;
    i32(v4) = 0x10000000;
    i32(v4 + 8) = 0x30000E0;
    i32(v4 + 4) = 0;
    return tail(frame, f_00366CD0, 1);
}
DECOMP_PORT(0035A0D0, kDiffNoResult)

// GeometryProgramSend
static void decomp_0035A118(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v5 = b;
    int32_t v18 = call(f_00366D30, 0x35A154, (-1 < v5 + 0x7FF ? v5 + 0x7FF : v5 + 0xFFE) >> 0xB);
    int32_t v22 = c;
    if (v18 == 0) return ret(v18);
    int32_t v23 = v18;
    int32_t v24 = 0;
    if (v5 > 0) {
        int32_t v32 = v18 + 0xC;
        int32_t v33 = v18 + 4;
        for (;;) {
            int32_t v36 = 0x7FF >= v5 ? v5 : 0x800;
            i32(v32 - 0xC) = ((int32_t)((uint32_t)v36 >> 4) & 0xFFFF) | 0x30000000;
            i32(v33) = (self + v24) & 0x7FFFFFFF;
            i32(v33 + 4) = 0x10000000;
            v5 -= v36;
            i32(v32) = (int32_t)((((-1 < v22 ? v22 : v22 + 7) >> 3) & 0xFFFF) | ((uint64_t)((int64_t)(((-1 < v36 ? v36 : v36 + 7) >> 3) & 0xFF) << 0x10) | 0x4A000000));
            v33 += 0x10;
            v32 += 0x10;
            v23 += 0x10;
            v22 += v36;
            v24 += v36;
            if (v5 <= 0) break;
        }
    }
    return tail(frame, f_00366CD0, (v23 - v18) >> 4);
}
DECOMP_PORT(0035A118, kDiffNoResult)

// GeometryProgramSendAligned
static void decomp_0035A250(void) {
    int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t c = arg(2);
    int32_t v3 = b;
    if ((self & 0xF) != 0) {
        self -= 8;
        c -= 8;
        v3 += 8;
    }
    return tail(f_0035A118, self, (v3 & 0xF) == 0 ? v3 : v3 + 8, c);
}
DECOMP_PORT(0035A250, kDiffNoResult)

// GeometryProgramLoad
static void decomp_0035A278(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0035A250, self, ((b - self) >> 2) * 4, 0);
}
DECOMP_PORT(0035A278, kDiffNoResult)

// GeometryOverlayUndo
static void decomp_0035A290(void) {
    Frame frame(0x20);
    if (call(f_00366D30, 0x35A2A8, 6) == 0) return tail(frame, f_00331E48, 0x4297D0 /* "vu1: dma shortage, Can't undo overlays." */);
    call(f_00366CD0, 0x35A2B8, 0);
    if (i32(0x4D6F48) == 0) return ret(0x4D0000);
    return tail(frame, f_0035A250, 0x4D6FC0, 8, 0x2E0);
}
DECOMP_PORT(0035A290, kDiffNoResult)

// GeometryOverlayPut
static void decomp_0035A330(void) {
    Frame frame(0x30);
    if (call(f_00366D30, 0x35A34C, 6) == 0) return tail(frame, f_00331E48, 0x4297F8 /* "vu1: dma shortage, Can't put overlays." */);
    call(f_00366CD0, 0x35A35C, 0);
    if (i32(0x4D6F48) == 0) {
        int32_t v19 = call(f_0035A508, 0x35A378, 0x4D6F80);
        u64(0x4D6FC0) = u64(0x3BFF60);
        u64(0x4D6FC8) = u64(0x3BFF68);
        u64(v19) = u64(0x4D6FC0);
        u64(v19 + 8) = u64(0x4D6FC8);
        i32(v19) = 0x4000000D;
        i32(0x4D6F48) = 1;
    }
    return tail(frame, f_0035A250, 0x4D6F80, 8, 0x2E0);
}
DECOMP_PORT(0035A330, kDiffNoResult)

// GeometryUnitReset
static void decomp_0035A478(void) {
    Frame frame(0x10);
    call(f_0035E6D0, 0x35A488);
    call(f_0035A0D0, 0x35A490);
    call(f_0035A278, 0x35A4A8, 0x3BFC80, 0x3C3450);
    i32(0x3E5790) = 0;
    call(f_003659E8, 0x35A4B4);
    call(f_0035ABF8, 0x35A4BC);
    call(f_0035E6D0, 0x35A4C4);
    return tail(frame, f_00359FC8);
}
DECOMP_PORT(0035A478, kDiffNoResult)

// GeometryOverlaySet
static void decomp_0035A4D0(void) {
    const int32_t self = arg(0);
    if (self == 0) return tail(f_0035A290);
    return tail(f_0035A330);
}
DECOMP_PORT(0035A4D0, kDiffNoResult)

// ChipVideoStaticInit2
static void decomp_0035A4E8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x35A4FC, 0x4D6F40));
}
DECOMP_PORT(0035A4E8, 0)

// UncachedAddress
static void decomp_0035A508(void) {
    const int32_t self = arg(0);
    return ret((self & 0xFFFFFFF) | 0x20000000);
}
DECOMP_PORT(0035A508, 0)

// GeometryPrintNothing
static void decomp_0035A520(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0035A520, kDiffNoResult)

// GeometryProgramSelect
static void decomp_0035A528(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7;
    int32_t v12;
    int32_t v13;
    v7 = self != 0 ? 2 : 0;
    if (v7 == 1) {
        v12 = 0x3BE4C0;
        v13 = 0x3BFC80;
    } else {
        if (v7 != 0) {
            if (v7 != 2) goto L35A5C4;
            call(f_0035A278, 0x35A5BC, 0x3BD670, 0x3BE4C0);
            goto L35A5C4;
        }
        v12 = 0x3BFC80;
        v13 = 0x3C3450;
    }
    call(f_0035A278, 0x35A59C, v12, v13);
L35A5C4:
    i32(0x3E5790) = v7;
    return ret(0x3E0000);
}
DECOMP_PORT(0035A528, kDiffNoResult)

// GeometryProgramSelectNow
static void decomp_0035A5D8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v5;
    int32_t v13;
    int32_t v14;
    v5 = self != 0;
    if (self != 0) {
        v13 = 0x3BE4C0;
        v14 = 0x3BFC80;
    } else {
        if (v5 >= 2) {
            if (v5 != 2) goto L35A66C;
            call(f_0035A278, 0x35A664, 0x3BD670, 0x3BE4C0);
            goto L35A66C;
        }
        if (v5 != 0) goto L35A66C;
        v13 = 0x3BFC80;
        v14 = 0x3C3450;
    }
    call(f_0035A278, 0x35A644, v13, v14);
L35A66C:
    i32(0x3E5790) = v5;
    return ret(0x3E0000);
}
DECOMP_PORT(0035A5D8, kDiffNoResult)

// GeometryProgramReload
static void decomp_0035A680(void) {
    Frame frame(0x10);
    call(f_0035A278, 0x35A6A0, 0x3BFC80, 0x3C3450);
    i32(0x3E5790) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(0035A680, kDiffNoResult)

// GeometryNothing1
static void decomp_0035A6B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0035A6B8, kDiffNoResult)

// ChipVideoUnusedNothing1
static void decomp_0035A6C0(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(0035A6C0, 0)

// GeometryNothing2
static void decomp_0035A6D0(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(0035A6D0, kDiffNoResult)

// EnvironmentLightDefault
static void decomp_0035A6E0(void) {
    Frame frame(0x20);
    int32_t v5 = call(f_00366C88, 0x35A6F4, 6);
    if (v5 != 0) {
        i32(v5 + 4) = 0x6250408F;
        i32(v5) = (int32_t)0x1406049B;
        i32(v5 + 8) = 0;
        i32(v5 + 0xC) = 0;
        i32(v5 + 0x10) = 0;
        i32(v5 + 0x14) = 0;
        i32(v5 + 0x18) = 0;
        i32(v5 + 0x1C) = 0;
        i32(v5 + 0x20) = 0;
        i32(v5 + 0x24) = 0;
        i32(v5 + 0x28) = 0;
        i32(v5 + 0x2C) = 0;
        i32(v5 + 0x30) = 0;
        i32(v5 + 0x34) = 0;
        i32(v5 + 0x38) = 0;
        i32(v5 + 0x3C) = 0;
        i32(v5 + 0x40) = 0;
        i32(v5 + 0x44) = 0;
        i32(v5 + 0x48) = 0;
        i32(v5 + 0x4C) = 0;
        i32(v5 + 0x50) = 0;
        i32(v5 + 0x54) = 0;
        int32_t v26 = v5 + 0x5C;
        int32_t v28 = v26 - v5;
        i32(v5 + 0x58) = (int32_t)0x1400049B;
        if (((v28 >> 2) & 3) != 0) {
            int32_t v33 = v28;
            for (;;) {
                v33 += 4;
                i32(v26) = 0;
                v26 += 4;
                if (((v33 >> 2) & 3) == 0) break;
            }
        }
        call(f_00366C80, 0x35A7FC);
    }
    return ret(v5);
}
DECOMP_PORT(0035A6E0, 0)

// PictureStartInterrupt
static void decomp_0035A938(void) {
    i32(0x3E5798) = i32(0x3E5798) + 1;
    i32(0x4D7CA4) = 0;
    i32(0x3E57F0) = 5 >= i32(0x3E57F0) ? 4 : 0xA;
    u64(0x12000000) = 0x8027;
    u64(0x12000070) = 0x1400;
    u64(0x12000090) = 0x1400;
    return tail(f_0035E948);
}
DECOMP_PORT(0035A938, kDiffNoResult)

// GeometryRestart
static void decomp_0035ABF8(void) {
    Frame frame(0x10);
    i32(0x4D7CAC) = 1;
    call(f_00365A00, 0x35AC14);
    return tail(frame, f_0035EA18);
}
DECOMP_PORT(0035ABF8, kDiffNoResult)

// InterruptHandlerRemove
static void decomp_0035AD70(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v22;
    if (call(f_003B06C0, 0x35AD98, b) != 0) {
        v22 = b;
    } else {
        call(f_00331E48, 0x35ADB0, 0x429990 /* "intc: %s already disabled" */, c);
        v22 = b;
    }
    int32_t v24 = call(f_003AF8E0, 0x35ADBC, v22, self);
    if (v24 >= 0) return ret(v24);
    return tail(frame, f_00331E48, 0x4299B0 /* "intc: less than zero remaining %s handlers!" */, c);
}
DECOMP_PORT(0035AD70, 0)

// InterruptHandlersInstall
static void decomp_0035ADF8(void) {
    Frame frame(0x40);
    int32_t v13 = call(f_003AF8C0, 0x35AE2C, 2, 0x35A9A0, 0);
    if (v13 == -1) call(f_00331DF0, 0x35AE44, 0x429970 /* "Failed to install %s handler" */, 0x4299E0 /* "vblank" */);
    call(f_003B0728, 0x35AE4C, 2);
    i32(0x4D7BF8) = v13;
    int32_t v34 = call(f_003AF8C0, 0x35AE70, 7, 0x35EA90, 0);
    if (v34 == -1) call(f_00331DF0, 0x35AE88, 0x429970 /* "Failed to install %s handler" */, 0x4299E8 /* "VU1" */);
    call(f_003B0728, 0x35AE90, 7);
    i32(0x4D7BFC) = v34;
    int32_t v55 = call(f_003AF8C0, 0x35AEB4, 5, 0x35EA70, 0);
    if (v55 == -1) call(f_00331DF0, 0x35AECC, 0x429970 /* "Failed to install %s handler" */, 0x4299F0 /* "VIF1" */);
    int32_t v66 = call(f_003B0728, 0x35AED4, 5);
    i32(0x4D7C00) = v55;
    return ret(v66);
}
DECOMP_PORT(0035ADF8, kDiffNoResult)

// InterruptHandlersRemove
static void decomp_0035AEF8(void) {
    Frame frame(0x10);
    call(f_0035AD70, 0x35AF18, i32(0x4D7BF8), 2, 0x4299E0 /* "vblank" */);
    call(f_0035AD70, 0x35AF30, i32(0x4D7BFC), 7, 0x4299E8 /* "VU1" */);
    return tail(frame, f_0035AD70, i32(0x4D7C00), 5, 0x4299F0 /* "VIF1" */);
}
DECOMP_PORT(0035AEF8, 0)

// TransferHandlerRemove
static void decomp_0035AF50(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v22;
    if (call(f_003B0790, 0x35AF78, b) != 0) {
        v22 = b;
    } else {
        call(f_00331E48, 0x35AF90, 0x4299F8 /* "dmac: %s already disabled" */, c);
        v22 = b;
    }
    int32_t v24 = call(f_003AF910, 0x35AF9C, v22, self);
    if (v24 >= 0) return ret(v24);
    return tail(frame, f_00331E48, 0x429A18 /* "dmac: less than zero remaining %s handlers!" */, c);
}
DECOMP_PORT(0035AF50, kDiffNoResult)

// TransferHandlerUninstall
static void decomp_0035AFD8(void) {
    Frame frame(0x10);
    call(f_00331E48, 0x35AFEC, 0x429A70 /* "gx: uninstall dmac handler" */);
    return tail(frame, f_0035AF50, i32(0x4D7CA0), 1, 0x429A68 /* "DMAC1" */);
}
DECOMP_PORT(0035AFD8, kDiffNoResult)

// VideoModeSet
static void decomp_0035B010(void) {
    Frame frame(0x10);
    call(f_00389150, 0x35B020);
    if (i32(0x3E57E0) != 0) return tail(frame, f_00388768, 0, 0, 0x50, 1);
    return tail(frame, f_00388768, 0, 1, 2, 0);
}
DECOMP_PORT(0035B010, kDiffNoResult)

// VideoMemoryClear
static void decomp_0035B060(void) {
    Frame frame(0x90);
    int32_t v5 = 0;
    Shown page(17, 0);  // the native f_003896E8 clears this part of the picture memory
    call(f_0035B010, 0x35B078);
    int32_t v12 = call(f_0012E7D0, 0x35B088, 0x40000, 0x429948 /* "clear_GS" */);
    call(f_003A5FD0, 0x35B09C, v12, 0, 0x40000);
    int32_t v22 = 0;
    for (;;) {
        call(f_00389500, 0x35B0C4, frame.sp, v22 >> 0x10, 0x10, 0, 0, 0, 0x400, 0x40);
        call(f_003AFE60, 0x35B0CC, 0);
        call(f_003896E8, 0x35B0D8, frame.sp, v12);
        call(f_003891E8, 0x35B0E4, 0);
        call(f_00389500, 0x35B110, frame.sp, ((v5 + 1) << 0x1A) >> 0x10, 0x10, 0, 0, 0, 0x400, 0x40);
        call(f_003AFE60, 0x35B118, 0);
        call(f_003896E8, 0x35B124, frame.sp, v12);
        call(f_003891E8, 0x35B130, 0);
        call(f_00389500, 0x35B15C, frame.sp, ((v5 + 2) << 0x1A) >> 0x10, 0x10, 0, 0, 0, 0x400, 0x40);
        call(f_003AFE60, 0x35B164, 0);
        call(f_003896E8, 0x35B170, frame.sp, v12);
        call(f_003891E8, 0x35B17C, 0);
        call(f_00389500, 0x35B1A8, frame.sp, ((v5 + 3) << 0x1A) >> 0x10, 0x10, 0, 0, 0, 0x400, 0x40);
        v5 += 4;
        page = v5;
        call(f_003AFE60, 0x35B1B4, 0);
        call(f_003896E8, 0x35B1C0, frame.sp, v12);
        call(f_003891E8, 0x35B1CC, 0);
        v22 = v5 << 0x1A;
        if (v5 >= 0x10) {
            call(f_0012DC30, 0x35B1E8, v12);
            call(f_0035ADF8, 0x35B1F0);
            call(f_00331E48, 0x35B1FC, 0x429A48 /* "gx: install dmac handler" */);
            int32_t v184 = call(f_003AF8F0, 0x35B210, 1, 0x35AC20, 0);
            if (v184 == -1) call(f_00331DF0, 0x35B22C, 0x429970 /* "Failed to install %s handler" */, 0x429A68 /* "DMAC1" */);
            call(f_003B07F8, 0x35B234, 1);
            i32(0x4D7CA0) = v184;
            call(f_0035A478, 0x35B240);
            i32(0x3E57DC) = 0;
            i32(0x3E57EC) = 1;
            i32(0x4D7C04) = 0;
            return ret(call(f_0035C3F8, 0x35B260));
        }
    }
}
DECOMP_PORT(0035B060, 0)

// VideoStateReset
static void decomp_0035B278(void) {
    Frame frame(0x10);
    i32(0x4D7CB0) = 0;
    i32(0x4D7CA8) = 0;
    i32(0x4D7CAC) = 0;
    i32(0x3E57F0) = 1;
    i32(0x3E57F4) = 0;
    i32(0x3E5798) = 0;
    i32(0x3E579C) = 0;
    i32(0x3E57A0) = 0;
    i32(0x3E57A4) = 0;
    call(f_00388908, 0x35B2D4);
    call(f_00389E88, 0x35B2DC, 1);
    i32(0x10003C20) = i32(0x10003C20) | 6;
    i32(0x10003820) = i32(0x10003820) | 6;
    call(f_0035EB70, 0x35B318, 0xAF000, 0x118);
    call(f_00360E18, 0x35B324, 0x118, 0x3A);
    return tail(frame, f_0035B060);
}
DECOMP_PORT(0035B278, 0)

// VideoSleep
static void decomp_0035B330(void) {
    Frame frame(0x10);
    call(f_00331E48, 0x35B344, 0x429A90 /* "sleep!" */);
    call(f_00365238, 0x35B35C, 0x6BF, 0x71F, 0x93F, 0x71F, 0);
    call(f_0035C3F8, 0x35B364);
    call(f_00365238, 0x35B37C, 0x6BF, 0x71F, 0x93F, 0x71F, 0);
    call(f_0035C3F8, 0x35B384);
    call(f_00365238, 0x35B39C, 0x6BF, 0x71F, 0x93F, 0x71F, 0);
    call(f_0035C3F8, 0x35B3A4);
    call(f_0035E6D0, 0x35B3AC);
    call(f_00365550, 0x35B3B4);
    call(f_0035EBF0, 0x35B3BC);
    call(f_0035AFD8, 0x35B3C4);
    return tail(frame, f_0035AEF8);
}
DECOMP_PORT(0035B330, 0)

// FogSend
static void decomp_0035B8B8(void) {
    Frame frame(0x30);
    show_return(frame, 0x20);
    int32_t v7 = i32(0x4D7C3C);
    if (v7 != 0) {
        Num r10 = f32(0x4D7C20);
        if (i32(0x4D7C44) != 0) {
            Num r11 = f32(0x4D7C24);
            call(f_00365350, 0x35B934, to_int(r10), to_int(r11), to_int(r10 + f32(0x4D7C28) - 1.0f), to_int(r11 + f32(0x4D7C2C) - 1.0f));
            i32(0x4D7C44) = 0;
        }
        Num r31 = f32(0x4D7C20);
        Num r32 = f32(0x4D7C24);
        v7 = call(f_00365208, 0x35B9F8, to_int(r31 + 2047.9375f - 320.0f), to_int(r32 + 2047.9375f - 224.0f), to_int(r31 + f32(0x4D7C28) + 2047.9375f - 320.0f), to_int(r32 + f32(0x4D7C2C) + 2047.9375f - 224.0f), to_int(f32(0x4D7C30) * 127.0f) & 0xFF, to_int(f32(0x4D7C34) * 127.0f) & 0xFF, to_int(f32(0x4D7C38) * 127.0f) & 0xFF, i32(0x4D7C40));
        i32(0x4D7C3C) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(0035B8B8, kDiffNoResult)

// CameraSendIfChanged
static void decomp_0035BA10(void) {
    Frame frame(0x30);
    if (i32(0x3E57E4) != 0) {
        call(f_0035B3D0, 0x35BA34);
        draw_state::camera_sent() = -1;
    }
    int32_t v15 = i32(0x4D7C48);
    if (v15 != draw_state::camera_sent() && v15 != 0) {
        int32_t v19 = call(f_00366D30, 0x35BA6C, 1);
        if (v19 != 0) {
            i32(v19 + 0xC) = 0x5000000;
            i32(v19) = 0x30000009;
            i32(v19 + 4) = v15 & 0xFFFFFFF;
            i32(v19 + 8) = 0x1000101;
            call(f_00366CD0, 0x35BAAC, 1);
        }
        draw_state::camera_sent() = v15;
    }
    int32_t v36 = i32(0x4D7C54);
    if (v36 != i32(0x4D7C58) && v36 != 0) {
        if (v36 == -1) {
            i32(0x4D7C58) = v36;
        } else {
            int32_t v41 = call(f_00366D30, 0x35BAE8, 1);
            if (v41 != 0) {
                i32(v41) = u8(v36 + 2) | 0x30000000;
                i32(v41 + 0xC) = 0x5000000;
                i32(v41 + 4) = v36 & 0xFFFFFFF;
                i32(v41 + 8) = 0x1000101;
                call(f_00366CD0, 0x35BB2C, 1);
            }
            i32(0x4D7C58) = v36;
        }
    }
    if (i32(0x3E57EC) != 0) {
        Num r63 = f32(0x4D7C20);
        if (i32(0x4D7C44) != 0) {
            Num r64 = f32(0x4D7C24);
            call(f_00365350, 0x35BB9C, to_int(r63), to_int(r64), to_int(r63 + f32(0x4D7C28) - 1.0f), to_int(r64 + f32(0x4D7C2C) - 1.0f));
            i32(0x4D7C44) = 0;
        }
        i32(0x3E57EC) = 0;
    }
    call(f_0035B8B8, 0x35BBAC);
    return tail(frame, f_003620A8);
}
DECOMP_PORT(0035BA10, kDiffNoResult)

// VideoNothing1
static void decomp_0035BBC0(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(0035BBC0, kDiffNoResult)

// DisplayCopyBuildPacket
static void decomp_0035BBD0(void) {
    const int32_t self = arg(0);
    int32_t v5 = i32(0x3E57FC);
    if (i32(0x3E57A4) > 0) {
        v5 = 0x10 < v5 ? 0x10 : v5;
        i32(0x3E57A4) = i32(0x3E57A4) - 1;
    }
    i32(self) = 0x10000058;
    i32(self + 8) = 0x13000000;
    i32(self + 0xC) = 0x50000058;
    i32(self + 4) = 0;
    i32(self + 0x10) = 1;
    i32(self + 0x14) = 0x60000000;
    i32(self + 0x18) = 0xEEEEEE;
    i32(self + 0x1C) = 0;
    u64(self + 0x20) = 0xA0000;
    u64(self + 0x28) = 0x4C;
    int32_t v32 = i32(0x3E57F8);
    u64(self + 0x30) = (uint64_t)((int64_t)((uint64_t)((int64_t)1 << 0x10) | 0xA00) << 0x10) | 0x118;
    u64(self + 0x38) = 0x4E;
    u64(self + 0x40) = 0x30000;
    u64(self + 0x48) = 0x47;
    u64(self + 0x50) = (uint64_t)((int64_t)(v5 & 0xFF) << 0x20) | 0x24 | 0x40;
    u64(self + 0x58) = 0x42;
    u64(self + 0x68) = 0x14;
    u64(self + 0x60) = 0;
    u64(self + 0x70) = ((v32 * 0x20) & 0x3FE0) | (uint64_t)((int64_t)0x8500 << 0x13) | ((uint64_t)((int64_t)((uint64_t)((int64_t)0xA << 0x10) | 0x4002) << 0x10) | 0x8000) | (uint64_t)((int64_t)0x8000 << 0x2E);
    u64(self + 0x78) = 6;
    i32(self + 0x80) = 0x8014;
    i32(self + 0x84) = 0x40AB4000;
    int32_t v67 = 0;
    i32(self + 0x88) = 0x5353;
    i32(self + 0x8C) = 0;
    int32_t v70 = self + 0x90;
    int32_t v72 = 0x6BF0;
    int32_t v73 = v70 + 0x30;
    int32_t v74 = v70 + 0x10;
    for (;;) {
        i32(v73 - 0x2C) = 0;
        i32(v73 - 0x30) = v67 * 0x200;
        i32(v74 + 0x10) = v72 - 0x69F0;
        int32_t v77 = v72 + 0x200;
        i32(v74) = v72;
        i32(v74 + 4) = 0x71F0;
        int32_t v79 = v73 + 0x40;
        u64(v74 + 8) = 0;
        i32(v74 + 0x14) = 0x1C00;
        i32(v73) = v77;
        i32(v73 + 4) = 0x8DF0;
        int32_t v83 = v72 - 0x67F0;
        u64(v73 + 8) = 0;
        int32_t v84 = v72 + 0x400;
        i32(v79 - 0x30) = v67 * 0x200 + 0x200;
        v67 += 2;
        i32(v79 - 0x2C) = 0;
        v72 = v84;
        i32(v70 + 0x50) = v77;
        u64(v70 + 0x58) = 0;
        i32(v70 + 0x54) = 0x71F0;
        i32(v70 + 0x60) = v83;
        i32(v70 + 0x64) = 0x1C00;
        i32(v73 + 0x40) = v84;
        v70 += 0x80;
        u64(v79 + 8) = 0;
        v73 += 0x80;
        i32(v79 + 4) = 0x8DF0;
        v74 = v70 + 0x10;
        if (v67 >= 0x14) return ret((v70 - self) >> 4);
    }
}
DECOMP_PORT_INSIDE(0035BBD0, 0)

// BootstrapIconBuildQuad
static void decomp_0035BE08(void) {
    const int32_t self = arg(0);
    i32(self) = 0x1000000E;
    i32(self + 8) = 0x13000000;
    i32(self + 0xC) = 0x5000000E;
    i32(self + 4) = 0;
    i32(self + 0x10) = 1;
    i32(self + 0x14) = 0x40000000;
    i32(self + 0x18) = 0xEEEE;
    i32(self + 0x1C) = 0;
    u64(self + 0x20) = (uint64_t)((int64_t)0x80 << 0x20) | 0x44;
    u64(self + 0x28) = 0x42;
    u64(self + 0x30) = 0x60;
    u64(self + 0x38) = 0x14;
    u64(self + 0x40) = (uint64_t)((int64_t)((uint64_t)((int64_t)0x20000006 << 0x10) | 0x6802) << 0x10) | 0xA300;
    u64(self + 0x48) = 6;
    u64(self + 0x58) = 1;
    i32(self + 0x50) = 0x40808080;
    i32(self + 0x54) = 0;
    i32(self + 0x60) = 0x8001;
    i32(self + 0x64) = (int32_t)0x80AA4000u;
    i32(self + 0x68) = 0x53535353;
    i32(self + 0x6C) = 0;
    int32_t v53 = i32(0x4D7CE0);
    int32_t v55 = i32(0x4D7CE4);
    int32_t v57 = i32(0x4D7CE8);
    int32_t v58 = i32(0x4D7CD0) * 0x10 + 0x6BF0;
    int32_t v59 = i32(0x4D7CEC);
    int32_t v60 = i32(0x4D7CD4) * 0x10 + 0x71F0;
    int32_t v64 = i32(0x4D7CD8) * 0x10;
    int32_t v65 = i32(0x4D7CDC) * 0x10;
    int32_t v67 = i32(0x3E579C) * 2;
    int32_t v69 = v67 & 0x3F;
    int32_t v71 = v67 & 0x40;
    int32_t v72 = v69;
    if (v71 != 0) v72 = 0x3F - v69;
    int32_t v79 = v67 & 0x80;
    int32_t v80 = i32((v72 >> 1) * 4 + 0x429BF0);
    int32_t v82 = ((v67 & 0xFF) + 0x40) & 0x40;
    int32_t v83 = ((v67 & 0xFF) + 0x40) & 0x3F;
    int32_t v89 = ((v79 != 0 ? 0 - v80 : v80) * v64) >> 8;
    if (v82 != 0) v83 = 0x3F - v83;
    int32_t v92 = ((v67 & 0xFF) + 0x40) & 0x80;
    int32_t v95 = i32((v83 >> 1) * 4 + 0x429BF0);
    int32_t v101 = ((v92 != 0 ? 0 - v95 : v95) * v64) >> 8;
    if (v71 != 0) v69 = 0x3F - v69;
    int32_t v105 = ((v67 & 0xFF) + 0x40) & 0x3F;
    int32_t v107 = i32((v69 >> 1) * 4 + 0x429BF0);
    int32_t v113 = ((v79 != 0 ? 0 - v107 : v107) * v65) >> 8;
    if (v82 != 0) v105 = 0x3F - v105;
    int32_t v116 = v53 * 0x10;
    int32_t v118 = v55 * 0x10;
    int32_t v120 = v58 - v101;
    int32_t v121 = i32((v105 >> 1) * 4 + 0x429BF0);
    i32(self + 0x70) = v116;
    int32_t v123 = v57 * 0x10;
    i32(self + 0x74) = v118;
    u64(self + 0x78) = 0;
    i32(self + 0x80) = v120 + v89;
    int32_t v130 = v58 + v101;
    u64(self + 0x88) = 0;
    int32_t v132 = v59 * 0x10;
    int32_t v134 = ((v92 != 0 ? 0 - v121 : v121) * v65) >> 8;
    int32_t v136 = v60 - v134;
    int32_t v139 = v60 + v134;
    i32(self + 0x84) = v136 - v113;
    i32(self + 0x94) = v118;
    i32(self + 0x90) = v123;
    u64(self + 0x98) = 0;
    i32(self + 0xA0) = v130 + v89;
    i32(self + 0xA4) = v136 + v113;
    u64(self + 0xA8) = 0;
    i32(self + 0xB0) = v116;
    i32(self + 0xB4) = v132;
    u64(self + 0xB8) = 0;
    i32(self + 0xC0) = v120 - v89;
    i32(self + 0xC4) = v139 - v113;
    u64(self + 0xC8) = 0;
    i32(self + 0xD0) = v123;
    i32(self + 0xD4) = v132;
    u64(self + 0xD8) = 0;
    i32(self + 0xE0) = v130 - v89;
    i32(self + 0xE4) = v139 + v113;
    u64(self + 0xE8) = 0;
    return ret((self + 0xF0 - self) >> 4);
}
DECOMP_PORT_INSIDE(0035BE08, 0)

// DisplayCopySend
static void decomp_0035C138(void) {
    Frame frame(0x10);
    int32_t v4 = call(f_00366D30, 0x35C148, 0x59);
    if (v4 != 0) {
        int32_t v9 = call(f_0035BBD0, 0x35C158, v4);
        call(f_00366CD0, 0x35C160, v9);
    }
    return tail(frame, f_00365270);
}
DECOMP_PORT(0035C138, 0)

// VideoBegin
static void decomp_0035C170(void) {
    Frame frame(0x70);
    i32(0x3E57D8) = 1;
    i32(0x4D7CB8) = 0;
    call(f_003656E0, 0x35C1A0);
    call(f_0035B278, 0x35C1B0);
    call(f_0033C060, 0x35C1C4);
    call(f_0035E120, 0x35C1EC, Num(0.2f), Num(1000.0f), Num(2.8559933f));
    call(f_0035E200, 0x35C200, 0, 0, 0x280, 0x1C0);
    f32(frame.sp + 8) = 1.0f;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    Num r45 = call_f(f_0039BB28, 0x35C214, Num(1.2217306f));
    Num r50 = call_f(f_0039BD68, 0x35C220, Num(1.2217306f));
    i32(frame.sp + 0x14) = 0;
    Num r52 = f32(frame.sp);
    Num r54 = f32(frame.sp + 4);
    Num r56 = f32(frame.sp + 8);
    Num r58 = f32(frame.sp + 0x14);
    Num r59 = -r50;
    Num r62 = r52 * 1.0f + r54 * r58 + r56 * r58;
    f32(0x4D7C80) = r62;
    Num r67 = r52 * r58 + r54 * r50 + r56 * r45;
    f32(0x4D7C8C) = -1.0f;
    Num r70 = r52 * r58 + r54 * r45 + r56 * r59;
    f32(0x4D7C9C) = r58;
    f32(0x4D7C84) = r70;
    f32(0x4D7C88) = r67;
    f32(0x4D7C70) = 55.04f;
    f32(0x4D7C78) = 55.04f;
    f32(0x4D7C7C) = r58;
    f32(0x4D7C90) = 94.96f;
    f32(0x4D7C98) = 94.96f;
    f32(frame.sp + 0x10) = 1.0f;
    f32(frame.sp + 0x20) = r45;
    f32(frame.sp + 0x24) = r50;
    f32(frame.sp + 0x2C) = r59;
    f32(frame.sp + 0x30) = r45;
    f32(frame.sp) = r62;
    f32(frame.sp + 4) = r70;
    f32(frame.sp + 8) = r67;
    f32(0x4D7C74) = 55.04f;
    f32(0x4D7C94) = 94.96f;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    i32(frame.sp + 0x28) = 0;
    call(f_00365428, 0x35C304, 0, 0xFF, 0);
    i32(0x4D7CC0) = 0;
    i32(0x4D7CC4) = 0;
    i32(0x4D7CC8) = 0;
    i32(0x3E57DC) = 0;
    i32(0x4D7CCC) = 0;
    i32(0x4D7D10) = 0;
    return ret(call(f_0035C3F8, 0x35C338));
}
DECOMP_PORT(0035C170, kDiffNoResult)

// VideoSleepJump
static void decomp_0035C350(void) {
    return tail(f_0035B330);
}
DECOMP_PORT(0035C350, 0)

// VideoStateResetJump
static void decomp_0035C358(void) {
    return tail(f_0035B278);
}
DECOMP_PORT(0035C358, 0)

// VideoRestart
static void decomp_0035C360(void) {
    Frame frame(0x10);
    call(f_0035AFD8, 0x35C370);
    call(f_0035AEF8, 0x35C378);
    i32(0x4D7CB0) = 0;
    i32(0x3E57FC) = 0x80;
    call(f_00388908, 0x35C390);
    call(f_00389E88, 0x35C398, 1);
    i32(0x10003C20) = i32(0x10003C20) | 6;
    i32(0x10003820) = i32(0x10003820) | 6;
    call(f_00365578, 0x35C3C8);
    call(f_0035B060, 0x35C3D0);
    call(f_0035C870, 0x35C3D8);
    int32_t v38 = i32(0x4D7CB8);
    if (v38 == 0) return ret(0x4D0000);
    return tail(frame, f_0035DAD0, v38);
}
DECOMP_PORT(0035C360, kDiffNoResult)

// TexturePagesResetJump
static void decomp_0035C870(void) {
    return tail(f_0035ED08);
}
DECOMP_PORT(0035C870, kDiffNoResult)

// ViewportSend
static void decomp_0035C878(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    return tail(f_0035E200, self, b, c, d);
}
DECOMP_PORT(0035C878, 0)

// ScreenPasteBlock
static void decomp_0035C880(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v24;
    int32_t v7 = b & -128;
    int32_t v10 = c;
    int32_t v18 = i32(0x3E57F8);
    i32(frame.sp + 0x64) = i32(self + 8);
    i32(frame.sp + 0x60) = v18 * 0x800;
    int32_t v22 = i32(self + 0xC);
    int32_t v23 = i32(self + 4);
    if (v10 < 0) {
        v24 = 0 - v10;
        v22 -= v24;
        int32_t v25 = i32(frame.sp + 0x64);
        if (v22 <= 0) return ret(v24);
        v10 = 0;
        v23 += v24 * v25 * 2;
    }
    v24 = 0x1C0;
    if (v22 + v10 >= 0x1C1) {
        v22 = v24 - v10;
        if (v22 <= 0) return ret(v24);
    }
    int32_t v34 = i32(frame.sp + 0x64);
    if (v7 < 0) {
        int32_t v35 = 0 - v7;
        v34 -= v35;
        v23 += v35 * 2;
        v7 = 0;
    }
    int32_t v39 = i32(frame.sp + 0x64);
    if (v7 + v34 >= 0x281) {
        v24 = 0x280;
        v34 = 0x280 - v7;
        if (v34 <= 0) return ret(v24);
    }
    i32(frame.sp + 0x68) = 0x20;
    v24 = v34 ^ v39;
    int32_t v43 = v22;
    i32(frame.sp + 0x68) = v24 != 0 ? 1 : 0x20;
    int32_t v46 = v34 & -64;
    int32_t v47 = 0;
    if (v46 != 0) {
        v24 = i32(frame.sp + 0x60);
        if (v43 > 0) {
            int32_t v48 = v7 << 0x10;
            int32_t v50 = v24 + 0x3F;
            int32_t v51 = i32(frame.sp + 0x68);
            for (;;) {
                int32_t v55 = v43 < v51 ? v43 : v51;
                call(f_003AFE60, 0x35C9AC, 0);
                int32_t v59 = i32(frame.sp + 0x60);
                call(f_00389500, 0x35C9F0, frame.sp, ((-1 < v59 ? v59 : v50) * 0x400) >> 0x10, 0xA, 0, v48 >> 0x10, (int16_t)(v10 + v47), (int16_t)v46, (int16_t)v55);
                call(f_003AFE60, 0x35C9F8, 0);
                if (call(f_003896E8, 0x35CA14, frame.sp, i32(frame.sp + 0x64) * v47 * 4 + v23) != -1) {
                    v47 += v55;
                } else {
                    call(f_00331E48, 0x35CA28, 0x429BB0 /* "timeout" */);
                    v47 += v55;
                }
                int32_t v103 = v43 - v55;
                for (;;) {
                    if (call(f_003891E8, 0x35CA4C, 0) >= 0) {
                        v43 = v103;
                        v24 = call(f_003AFE60, 0x35CA60, 0);
                        v51 = i32(frame.sp + 0x68);
                        if (v43 > 0) break;
                        return ret(v24);
                    }
                    call(f_00331E48, 0x35CA40, 0x429BB8 /* "blit timeout" */);
                }
            }
        }
    }
    return ret(v24);
}
DECOMP_PORT(0035C880, 0)

// CameraSendJump
static void decomp_0035CA98(void) {
    return tail(f_0035BA10);
}
DECOMP_PORT(0035CA98, kDiffNoResult)

// Vu1EmitQueuedBatch
static void decomp_0035CB88(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0035BA10, 0x35CB9C);
    return tail(frame, f_003613C0, self + 0x38, i32(self + 0x34));
}
DECOMP_PORT_INSIDE(0035CB88, 0)

// PacketsEndDirect
static void decomp_0035CBC0(void) {
    i32(0x4D7CF0) = 0;
    return tail(f_00366CD0, i32(0x4D7CF8));
}
DECOMP_PORT(0035CBC0, 0)

// MatrixSetTopFrom
static void decomp_0035CBD8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v65;
    int32_t v66;
    Num r6;
    Num r7;
    Num r8;
    Num r9;
    Num r15;
    Num r18;
    int32_t v43;
    int32_t v60;
    r6 = f32(self + 0xC);
    r7 = f32(self + 4);
    r8 = f32(self);
    r9 = f32(self + 8);
    r15 = f32(self + 0x10);
    r18 = f32(self + 0x14);
    f32(frame.sp) = r8 * 10.0f;
    f32(frame.sp + 0x10) = r7 * -10.0f;
    f32(frame.sp + 0x24) = r6 * -10.0f;
    f32(frame.sp + 0x28) = r15 * -10.0f;
    f32(frame.sp + 0xC) = r8 * -10.0f;
    f32(frame.sp + 4) = r7 * 10.0f;
    f32(frame.sp + 0x18) = r6 * 10.0f;
    f32(frame.sp + 0x1C) = r15 * 10.0f;
    i32(frame.sp + 8) = (bits_of(r9 * 10.0f) & -256) | 0x80;
    i32(frame.sp + 0x2C) = (bits_of(r18 * -10.0f) & -256) | 0x80;
    i32(frame.sp + 0x14) = (bits_of(r9 * -10.0f) & -256) | 0x80;
    i32(frame.sp + 0x20) = (bits_of(r18 * 10.0f) & -256) | 0x80;
    v43 = call(f_00366C88, 0x35CCB0, 4);
    if (v43 != 0) {
        call(f_0035A810, 0x35CCD4, v43, 4, 0x1D, 3, 4, frame.sp);
        call(f_00366C80, 0x35CCDC);
        v60 = v43;
        if (v60 != 0) goto L35CD10;
    }
    v65 = i32(0x4D7C5C);
    v60 = v65;
    if (v65 == 0) {
        v66 = call(f_0035A6E0, 0x35CD04);
        i32(0x4D7C5C) = v66;
        v60 = v66;
    }
L35CD10:
    i32(0x4D7C54) = v60;
    return ret(0x4D0000);
}
DECOMP_PORT(0035CBD8, 0)

// Vu1WriteMatrixPacket
static void decomp_0035CD28(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = call(f_00366C88, 0x35CD44, 9);
    if (v8 != 0) {
        i32(v8) = 0x11;
        i32(v8 + 4) = 0x22;
        i32(v8 + 8) = 0x33;
        i32(v8 + 0xC) = 0x6C07C000;
        f32(v8 + 0x10) = f32(self);
        f32(v8 + 0x14) = f32(self + 4);
        Num r30 = f32(self + 8);
        i32(v8 + 0x1C) = 0;
        f32(v8 + 0x18) = r30;
        f32(v8 + 0x20) = f32(self + 0xC);
        f32(v8 + 0x24) = f32(self + 0x10);
        Num r33 = f32(self + 0x14);
        i32(v8 + 0x2C) = 0;
        f32(v8 + 0x28) = r33;
        f32(v8 + 0x30) = f32(self + 0x18);
        f32(v8 + 0x34) = f32(self + 0x1C);
        Num r36 = f32(self + 0x20);
        i32(v8 + 0x3C) = 0;
        f32(v8 + 0x38) = r36;
        f32(v8 + 0x40) = f32(self + 0x24);
        f32(v8 + 0x44) = f32(self + 0x28);
        Num r39 = f32(self + 0x2C);
        f32(v8 + 0x4C) = 1.0f;
        f32(v8 + 0x48) = r39;
        f32(v8 + 0x50) = f32(0x4D7C90);
        f32(v8 + 0x54) = f32(0x4D7C94);
        f32(v8 + 0x58) = f32(0x4D7C98);
        f32(v8 + 0x5C) = f32(0x4D7C9C);
        f32(0x4D7C7C) = f32(0x4D7D18);
        f32(v8 + 0x60) = f32(0x4D7C70);
        f32(v8 + 0x64) = f32(0x4D7C74);
        f32(v8 + 0x68) = f32(0x4D7C78);
        f32(v8 + 0x6C) = f32(0x4D7C7C);
        f32(v8 + 0x70) = f32(0x4D7C80);
        f32(v8 + 0x74) = f32(0x4D7C84);
        f32(v8 + 0x78) = f32(0x4D7C88);
        f32(v8 + 0x7C) = f32(0x4D7C8C);
        i32(v8 + 0x80) = 0;
        i32(v8 + 0x88) = (int32_t)0x14000000;
        i32(v8 + 0x8C) = (int32_t)0x1400049B;
        i32(v8 + 0x84) = 0;
        call(f_00366C80, 0x35CEF8);
    }
    return ret(v8);
}
DECOMP_PORT_INSIDE(0035CD28, 0)

// TextureBindClamped
static void decomp_0035CF10(void) {
    const int32_t self = arg(0);
    i32(0x3E57E8) = 1;
    return tail(f_00360808, self);
}
DECOMP_PORT(0035CF10, kDiffNoResult)

// TextureBindDefaultClamp
static void decomp_0035CF20(void) {
    i32(0x3E57E8) = 0;
    return tail(f_003653C8, i32(0x3E5808), 0, 0x280);
}
DECOMP_PORT(0035CF20, kDiffNoResult)

// TextureUseAsTarget
static void decomp_0035CF40(void) {
    const int32_t self = arg(0);
    return tail(f_0035F908, self, 0x230000, 0);
}
DECOMP_PORT(0035CF40, kDiffNoResult)

// SunHiddenReadBack
static void decomp_0035CF50(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v16 = i32(0x4D7D08);
    if (v16 == 0) {
        i32(0x4D7D08) = 1;
        v16 = call(f_00366D30, 0x35CFB4, 0xA);
        int32_t v31 = v16;
        if (v31 != 0) {
            int32_t v35 = call(f_003647B0, 0x35CFCC, v31, 0);
            int32_t v39 = call(f_00360A70, 0x35CFD4);
            int32_t v44 = i32(0x3E5808);
            i32(0x4D7D00) = v39;
            i32(0x4D7D04) = c;
            u64(v35 + 8) = 0x50;
            u64(v35) = ((v44 * 0x20) & 0x3FE0) | (uint64_t)((int64_t)((v39 * 0x20) & 0x3FE0) << 0x20) | (uint64_t)((int64_t)((uint64_t)((int64_t)0x10000 << 0x10) | 0xA) << 0x10);
            u64(v35 + 0x10) = (uint64_t)((int64_t)1 << 0x20) | 1;
            u64(v35 + 0x18) = 0x52;
            u64(v35 + 0x20) = (uint64_t)((int64_t)(quotient(b * 0x1C0, 0x1E0) & 0x7FF) << 0x10) | (self & 0x7FF);
            u64(v35 + 0x28) = 0x51;
            u64(v35 + 0x30) = 2;
            u64(v35 + 0x38) = 0x53;
            int32_t v77 = call(f_00361F80, 0x35D08C, v31, (v35 + 0x40 - v35) >> 4, 0x13000000, 0);
            return tail(frame, f_00366CD0, (v77 * 0x10) >> 4);
        }
    }
    return ret(v16);
}
DECOMP_PORT(0035CF50, kDiffNoResult)

// ScreenClearRect
static void decomp_0035D0E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    return tail(f_00365238, self + 0x6C0, to_int(to_float(b) * 0.9333334f) + 0x720, c + 0x6C0, to_int(to_float(b) * 0.9333334f) + to_int(to_float(d - b) * 0.9333334f + 0.5f) + 0x720, e);
}
DECOMP_PORT(0035D0E8, kDiffNoResult)

// BlendSet
static void decomp_0035D148(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(0x4D7D10);
    if ((v1 & 2) == 0) i32(0x4D7D10) = v1 | 2;
    i32(0x4D7D14) = self;
    return tail(f_00363708, self);
}
DECOMP_PORT(0035D148, kDiffNoResult)

// ScreenCopySend
static void decomp_0035D2B0(void) {
    Frame frame(0x10);
    int32_t v4 = call(f_00366D30, 0x35D2C0, 0x58);
    int32_t v9 = 0;
    if (v4 != 0) {
        i32(v4) = 0x10000057;
        i32(v4 + 8) = 0x11000000;
        i32(v4 + 0xC) = 0x50000057;
        i32(v4 + 4) = 0;
        i32(v4 + 0x10) = 1;
        i32(v4 + 0x14) = 0x50000000;
        i32(v4 + 0x18) = 0xEEEEE;
        i32(v4 + 0x1C) = 0;
        uint64_t v25 = u32(0x3E57F8);
        u64(v4 + 0x20) = 0x30000;
        u64(v4 + 0x28) = 0x47;
        u64(v4 + 0x30) = 0x20A0118;
        u64(v4 + 0x38) = 0x4C;
        u64(v4 + 0x40) = (v25 & 0x1FF) | 0x2000000 | (uint64_t)((int64_t)0x8000 << 0x11);
        u64(v4 + 0x48) = 0x4E;
        u64(v4 + 0x58) = 0x14;
        u64(v4 + 0x50) = 0;
        u64(v4 + 0x68) = 6;
        u64(v4 + 0x60) = (uint64_t)((int64_t)((uint64_t)((int64_t)0x2000000E << 0x10) | 0x6802) << 0x10) | 0x8000;
        int32_t v52 = 0;
        i32(v4 + 0x70) = 0x8014;
        i32(v4 + 0x74) = 0x408B4000;
        i32(v4 + 0x78) = 0x5353;
        i32(v4 + 0x7C) = 0;
        int32_t v56 = 0x6BF0;
        int32_t v57 = v4 + 0x80;
        int32_t v58 = v57 + 0x30;
        int32_t v59 = v57 + 0x10;
        for (;;) {
            i32(v58 - 0x2C) = 0;
            i32(v58 - 0x30) = v52 * 0x200;
            i32(v59 + 0x10) = v56 - 0x69F0;
            int32_t v62 = v56 + 0x200;
            i32(v59) = v56;
            i32(v59 + 4) = 0x71F0;
            int32_t v64 = v58 + 0x40;
            u64(v59 + 8) = 0;
            i32(v59 + 0x14) = 0x1C00;
            i32(v58) = v62;
            i32(v58 + 4) = 0x8DF0;
            int32_t v68 = v56 - 0x67F0;
            u64(v58 + 8) = 0;
            int32_t v69 = v56 + 0x400;
            i32(v64 - 0x30) = v52 * 0x200 + 0x200;
            v52 += 2;
            i32(v64 - 0x2C) = 0;
            v56 = v69;
            i32(v57 + 0x50) = v62;
            u64(v57 + 0x58) = 0;
            i32(v57 + 0x54) = 0x71F0;
            i32(v57 + 0x60) = v68;
            i32(v57 + 0x64) = 0x1C00;
            i32(v58 + 0x40) = v69;
            v57 += 0x80;
            u64(v64 + 8) = 0;
            v58 += 0x80;
            i32(v64 + 4) = 0x8DF0;
            v59 = v57 + 0x10;
            if (v52 >= 0x14) {
                call(f_00366CD0, 0x35D490, (v57 - v4) >> 4);
                call(f_003653C8, 0x35D4A4, i32(0x3E5808), 0, 0x280);
                call(f_00365270, 0x35D4AC);
                i32(0x4D7CC8) = 1;
                v9 = 1;
                break;
            }
        }
    }
    return ret(v9);
}
DECOMP_PORT(0035D2B0, 0)

// ScreenCopyToTexture
static void decomp_0035D4C8(void) {
    Frame frame(0x10);
    call(f_003620A8, 0x35D4D8);
    int32_t v7 = call(f_00366D30, 0x35D4E0, 0x57);
    int32_t v12 = 0;
    if (v7 != 0) {
        i32(v7) = 0x10000056;
        i32(v7 + 8) = 0x11000000;
        i32(v7 + 0xC) = 0x50000056;
        i32(v7 + 4) = 0;
        i32(v7 + 0x10) = 1;
        i32(v7 + 0x14) = 0x40000000;
        i32(v7 + 0x18) = 0xEEEE;
        i32(v7 + 0x1C) = 0;
        u64(v7 + 0x20) = 0x30000;
        u64(v7 + 0x28) = 0x47;
        u64(v7 + 0x30) = (uint64_t)((int64_t)0x8500 << 0x11);
        u64(v7 + 0x38) = 0x4E;
        int32_t v42 = 0;
        u64(v7 + 0x48) = 0x14;
        u64(v7 + 0x40) = 0;
        u64(v7 + 0x50) = (uint64_t)((int64_t)((uint64_t)((int64_t)0x2000000E << 0x10) | 0x6822) << 0x10) | 0xA300;
        int32_t v47 = 0x6BF0;
        u64(v7 + 0x58) = 6;
        i32(v7 + 0x60) = 0x8014;
        i32(v7 + 0x68) = 0x5353;
        i32(v7 + 0x64) = 0x408B4000;
        i32(v7 + 0x6C) = 0;
        int32_t v49 = v7 + 0x70;
        int32_t v50 = v49 + 0x30;
        int32_t v51 = v49 + 0x10;
        for (;;) {
            i32(v50 - 0x2C) = 0;
            i32(v50 - 0x30) = v42 * 0x200;
            i32(v51 + 0x10) = v47 - 0x69F0;
            int32_t v54 = v47 + 0x200;
            i32(v51) = v47;
            i32(v51 + 4) = 0x71F0;
            int32_t v56 = v50 + 0x40;
            u64(v51 + 8) = 0;
            i32(v51 + 0x14) = 0x1C00;
            i32(v50) = v54;
            i32(v50 + 4) = 0x8DF0;
            int32_t v60 = v47 - 0x67F0;
            u64(v50 + 8) = 0;
            int32_t v61 = v47 + 0x400;
            i32(v56 - 0x30) = v42 * 0x200 + 0x200;
            v42 += 2;
            i32(v56 - 0x2C) = 0;
            v47 = v61;
            i32(v49 + 0x50) = v54;
            u64(v49 + 0x58) = 0;
            i32(v49 + 0x54) = 0x71F0;
            i32(v49 + 0x60) = v60;
            i32(v49 + 0x64) = 0x1C00;
            i32(v50 + 0x40) = v61;
            v49 += 0x80;
            u64(v56 + 8) = 0;
            v50 += 0x80;
            i32(v56 + 4) = 0x8DF0;
            v51 = v49 + 0x10;
            if (v42 >= 0x14) {
                call(f_00366CD0, 0x35D680, (v49 - v7) >> 4);
                call(f_00365270, 0x35D688);
                v12 = 1;
                break;
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(0035D4C8, 0)

// VideoModeChange
static void decomp_0035D698(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v5 = i32(0x3E57E0);
    if (v5 != self) {
        if (i32(0x4D7CCC) == 0) {
            wait_for_chip(1, 0x35D764, 0x35D76C, 0x35D774);
        }
        call(f_00389150, 0x35D794);
        call(f_0035AFD8, 0x35D79C);
        call(f_0035AEF8, 0x35D7A4);
        i32(0x3E57E0) = self;
        call(f_0035B010, 0x35D7AC);
        call(f_0035ADF8, 0x35D7B4);
        call(f_00331E48, 0x35D7BC, 0x429A48 /* "gx: install dmac handler" */);
        int32_t v70 = call(f_003AF8F0, 0x35D7CC, 1, 0x35AC20, 0);
        if (v70 == -1) call(f_00331DF0, 0x35D7E8, 0x429970 /* "Failed to install %s handler" */, 0x429A68 /* "DMAC1" */);
        v5 = call(f_003B07F8, 0x35D7F0, 1);
        i32(0x4D7CA0) = v70;
    }
    return ret(v5);
}
DECOMP_PORT(0035D698, 0)

// ChipVideoStaticInit3
static void decomp_0035D820(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x35D834, 0x4D7BF0));
}
DECOMP_PORT(0035D820, 0)

// PictureWaitReset
static void decomp_0035D840(void) {
    Frame frame(0x20);
    i32(0x4D7CCC) = 0;
    i32(0x4D7CC8) = 0;
    int32_t v = i32(0x4D7CCC);
    if (v == 0) v = wait_for_chip(10, 0x35D9A8, 0x35D9B0, 0x35D9B8);
    return ret(v);
}
DECOMP_PORT(0035D840, 0)

// LineWidthSet
static void decomp_0035D9C8(void) {
    const Num x0 = arg_f(0);
    int32_t v1 = i32(0x4D7D10);
    int32_t v2 = v1 & 4;
    if (v2 == 0) {
        v2 = v1 | 4;
        i32(0x4D7D10) = v2;
    }
    f32(0x4D7D18) = x0;
    return ret(v2);
}
DECOMP_PORT(0035D9C8, kDiffNoResult)

// VideoStateRestore
static void decomp_0035D9F0(void) {
    Frame frame(0x10);
    call(f_0035A5D8, 0x35DA00, 0);
    call(f_00363640, 0x35DA08);
    draw_state::camera_sent() = -1;
    i32(0x4D7D10) = 0;
    return ret(-1);
}
DECOMP_PORT(0035D9F0, kDiffNoResult)

// ShadowMemoryFits
static void decomp_0035DA30(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v12 = to_int(f32(0x4D7C2C));
    int32_t v14 = to_int(f32(0x4D7C28));
    int32_t v26 = 0;
    if (call(f_00363218, 0x35DA84, 0x13F >= v14 ? v14 : 0x140, 0x1FF < v12 ? 0x200 : v12, self) != 0) {
        call(f_0035A5D8, 0x35DA94, 1);
        draw_state::camera_sent() = -1;
        v26 = 1;
        i32(0x4D7D10) = 1;
        i32(0x4D7D14) = 1;
        i32(0x4D7D18) = 0;
    }
    return ret(v26);
}
DECOMP_PORT(0035DA30, 0)

// SceneBeginOnTexture
static void decomp_0035DAD0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v11 = i32(0x3E57DC) ^ 1;
    i32(0x4D7CB8) = self;
    if (v11 != 0) {
        if (i32(0x4D7C04) != 0) {
            call(f_00331E48, 0x35DB20, 0x429AA0 /* "gx: drBeginScene with no flip!" */);
            call(f_0035C3F8, 0x35DB28);
        }
        i32(0x4D7C04) = 1;
        call(f_00365270, 0x35DB34);
        call(f_00360C78, 0x35DB3C);
        i32(0x4D7C54) = -1;
        draw_state::camera_sent() = -1;
        i32(0x4D7C48) = -1;
        i32(0x4D7C50) = 0;
        i32(0x4D7C58) = -1;
        i32(0x4D7C5C) = 0;
        i32(0x3E57DC) = 1;
    }
    call(f_00360680, 0x35DB84, self, 0);
    int32_t v44 = call(f_003620A8, 0x35DB8C);
    if (v11 != 0) {
        call(f_0035E200, 0x35DBA4, 0, 0, 0x280, 0x1E0);
        v44 = call(f_0035BA10, 0x35DBAC);
        i32(0x3E57DC) = 0;
    }
    return ret(v44);
}
DECOMP_PORT(0035DAD0, kDiffNoResult)

// SceneEndNothing
static void decomp_0035DBD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0035DBD0, kDiffNoResult)

// EnvironmentLightSet
static void decomp_0035DDC8(void) {
    Frame frame(0x20);
    int32_t self = arg(0);
    if (self == 0) {
        int32_t v6 = i32(0x4D7C5C);
        self = v6;
        if (v6 == 0) {
            int32_t v7 = call(f_0035A6E0, 0x35DDF0);
            i32(0x4D7C5C) = v7;
            self = v7;
        }
    }
    i32(0x4D7C54) = self;
    return ret(0x4D0000);
}
DECOMP_PORT(0035DDC8, kDiffNoResult)

// PacketHeaderWrite
static void decomp_0035DE10(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    q128(i32(0x4D7CF4)) = low_halves((int32_t)((c == 0 ? 0 : 0x200) | 0x4000000) | (uint64_t)((int64_t)0xA000 << 0x2B), (b & 0xFFFF) | 0x30000000 | (uint64_t)((int64_t)((self + 0x38) & 0x7FFFFFFF) << 0x20));
    int32_t v26 = i32(0x4D7CF8);
    i32(0x4D7CF4) = i32(0x4D7CF4) + 0x10;
    i32(0x4D7CF8) = v26 + 1;
    return ret(v26 + 1);
}
DECOMP_PORT(0035DE10, 0)

// PacketsBeginDirect
static void decomp_0035DE88(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    i32(0x4D7CFC) = self;
    i32(0x4D7CF8) = 0;
    i32(0x4D7CF0) = 1;
    call(f_0035BA10, 0x35DEB8);
    int32_t v14 = call(f_00366D30, 0x35DEC0, self);
    i32(0x4D7CF4) = v14;
    return ret(v14 != 0);
}
DECOMP_PORT(0035DE88, 0)

// TextureIsAlphaKind
static void decomp_0035DF40(void) {
    const int32_t self = arg(0);
    int32_t v1 = u8(self + 0x1C);
    int32_t v3 = 0;
    if (v1 == 3 || v1 == 5) v3 = 1;
    return ret(v3);
}
DECOMP_PORT(0035DF40, 0)

// VideoNothing2
static void decomp_0035DF68(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0035DF68, 0)

// VideoNothing3
static void decomp_0035DF70(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0035DF70, 0)

// ModelSurfaceCheck
static void decomp_0035DF78(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    int32_t v36;
    Num r38;
    int32_t v10 = i32(self);
    if (v10 != 0x53505334) call(f_00331DF0, 0x35DFB4, 0x429BC8 /* "gx: model %s has bad surf type %d" */, c, v10);
    Num r21 = f32(self + 0x30);
    uint64_t v22 = call_wide(f_003A3CC8, 0x35DFC4, Num(2.0f));
    uint64_t v27 = call_wide(f_003A3CC8, 0x35DFD0, r21);
    uint64_t v32 = call_wide(f_0039BFF8, 0x35DFDC, v22, v27);
    call(f_003A30D0, 0x35DFE4, v32);
    v36 = result();
    r38 = result_f();
    f32(self + 0x20) = r38;
    return ret(v36);
}
DECOMP_PORT(0035DF78, kDiffNoResult)

// CameraForgetSent
static void decomp_0035E000(void) {
    draw_state::camera_sent() = -1;
    return ret(-1);
}
DECOMP_PORT(0035E000, 0)

// ViewMatrixSet
static void decomp_0035E018(void) {
    Frame frame(0x50);
    int32_t self = arg(0);
    if (self == 0) {
        int32_t v6 = i32(0x4D7C50);
        self = v6;
        if (v6 == 0) {
            i32(frame.sp + 4) = 0;
            f32(frame.sp + 0x20) = 1.0f;
            f32(frame.sp) = 1.0f;
            i32(frame.sp + 8) = 0;
            i32(frame.sp + 0xC) = 0;
            f32(frame.sp + 0x10) = 1.0f;
            i32(frame.sp + 0x14) = 0;
            i32(frame.sp + 0x18) = 0;
            i32(frame.sp + 0x1C) = 0;
            i32(frame.sp + 0x24) = 0;
            i32(frame.sp + 0x2C) = 0;
            i32(frame.sp + 0x28) = 0;
            int32_t v11 = call(f_0035CD28, 0x35E07C, frame.sp);
            i32(0x4D7C50) = v11;
            self = v11;
        }
    }
    i32(0x4D7C48) = self;
    return ret(0x4D0000);
}
DECOMP_PORT(0035E018, kDiffNoResult)

// ProjectionStore
static void decomp_0035E0A0(void) {
    const int32_t self = arg(0);
    uint64_t v5 = u64(self + 8);
    uint64_t v6 = u64(self + 0x10);
    u64(0x3E57A8) = u64(self);
    u64(0x3E57B0) = v5;
    u64(0x3E57B8) = v6;
    uint64_t v8 = u64(self + 0x20);
    uint64_t v9 = u64(self + 0x28);
    u64(0x3E57C0) = u64(self + 0x18);
    u64(0x3E57C8) = v8;
    u64(0x3E57D0) = v9;
    i32(0x3E57E4) = 1;
    i32(0x3E57EC) = 1;
    return ret(0x3E0000);
}
DECOMP_PORT(0035E0A0, 0)

// PerspectiveSet
static void decomp_0035E120(void) {
    Frame frame(0x30);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    Num r7 = x2 * 0.5f;
    f32(0x4D7C10) = x0;
    f32(0x4D7C14) = x1;
    f32(0x4D7C18) = x2;
    Num r17 = call_f(f_0039BB28, 0x35E15C, r7);
    Num r22 = call_f(f_0039BD68, 0x35E168, r7);
    i32(0x3E57EC) = 1;
    i32(0x3E57E4) = 1;
    f32(0x4D7C1C) = r17 / r22;
    return ret(0x3E0000);
}
DECOMP_PORT(0035E120, kDiffNoResult)

// FogSet
static void decomp_0035E1A0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    i32(0x4D7C40) = self;
    f32(0x4D7C30) = x0;
    f32(0x4D7C34) = x1;
    f32(0x4D7C38) = x2;
    i32(0x4D7C3C) = 1;
    return ret(0x4D7C20);
}
DECOMP_PORT(0035E1A0, kDiffNoResult)

// ScreenAdjustGet
static void decomp_0035E1C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = i32(0x3E5800);
    i32(self) = v2;
    i32(b) = i32(0x3E5804);
    return ret(v2);
}
DECOMP_PORT(0035E1C8, kDiffNoResult)

// ScreenAdjustSet
static void decomp_0035E1E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x3E5800) = self;
    i32(0x3E5804) = b;
    return ret(0x3E0000);
}
DECOMP_PORT(0035E1E8, 0)

// ViewportGetWhole
static void decomp_0035E300(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    f32(self) = bits(to_int(f32(0x4D7C20)));
    Num r6 = f32(0x4D7C28);
    Num r7 = f32(0x4D7C2C);
    f32(b) = bits(to_int(f32(0x4D7C24)));
    f32(c) = bits(to_int(r6));
    f32(d) = bits(to_int(r7));
    return ret(0x4D7C20);
}
DECOMP_PORT(0035E300, kDiffNoResult)

// ScreenFadeSet
static void decomp_0035E340(void) {
    const Num x0 = arg_f(0);
    Num r9 = (1.0f - x0) * 128.0f;
    int32_t v11 = to_int(r9);
    int32_t v13 = 0 >= v11 ? 0 : v11;
    i32(0x3E57FC) = 0x7F >= v13 ? v13 : 0x80;
    return ret_f(r9, v13);
}
DECOMP_PORT(0035E340, kDiffFloatRet | kDiffNoResult)

// ScreenShapeSet
static void decomp_0035E488(void) {
    const int32_t self = arg(0);
    if (self != 1) {
        i32(0x3E57A4) = 0;
    } else {
        i32(0x3E57A4) = 0x14;
    }
    i32(0x4D7CC0) = 0;
    i32(0x4D7CC4) = 0;
    return ret(0x4D0000);
}
DECOMP_PORT(0035E488, kDiffNoResult)

// PictureWait
static void decomp_0035E4C8(void) {
    Frame frame(0x20);
    i32(0x4D7CCC) = 0;
    int32_t v = i32(0x4D7CCC);
    if (v == 0) v = wait_for_chip(10, 0x35E628, 0x35E630, 0x35E638);
    return ret(v);
}
DECOMP_PORT(0035E4C8, kDiffNoResult)

// PictureShow
static void decomp_0035E648(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    i32(0x4D7CCC) = 1;
    i32(0x4D7CD0) = self;
    i32(0x4D7CD8) = c;
    int32_t v6 = 0x3E0000;
    i32(0x4D7CD4) = b;
    i32(0x4D7CDC) = c;
    if (view::is_widescreen() != 0) {
        v6 = quotient(i32(0x4D7CD0) * 0x24 - 0x2D00, 0x30) + 0x140;
        i32(0x4D7CD0) = v6;
        i32(0x4D7CD8) = quotient(i32(0x4D7CD8) * 0x24, 0x30);
    }
    i32(0x4D7CE0) = d;
    i32(0x4D7CE4) = e;
    i32(0x4D7CE8) = f;
    i32(0x4D7CEC) = g;
    return ret(v6);
}
DECOMP_PORT(0035E648, kDiffNoResult)

// PictureWaitIfAny
static void decomp_0035E6D0(void) {
    Frame frame(0x20);
    // $v0 is left at 0x4D0000 when there is nothing to wait for
    if (i32(0x4D7CCC) != 0) return ret(0x4D0000);
    return ret(wait_for_chip(10, 0x35E828, 0x35E830, 0x35E838));
}
DECOMP_PORT(0035E6D0, kDiffNoResult)

// SceneEndWhole
static void decomp_0035E848(void) {
    Frame frame(0x10);
    call(f_0035E200, 0x35E864, 0, 0, 0x280, 0x1E0);
    call(f_0035BA10, 0x35E86C);
    i32(0x3E57DC) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(0035E848, kDiffNoResult)

// SceneBeginChecks
static void decomp_0035E880(void) {
    Frame frame(0x30);
    if (i32(0x4D7C04) != 0) {
        call(f_00331E48, 0x35E8A8, 0x429AA0 /* "gx: drBeginScene with no flip!" */);
        call(f_0035C3F8, 0x35E8B0);
    }
    i32(0x4D7C04) = 1;
    call(f_00365270, 0x35E8BC);
    call(f_00360C78, 0x35E8C4);
    i32(0x3E57DC) = 1;
    i32(0x4D7C54) = -1;
    draw_state::camera_sent() = -1;
    i32(0x4D7C48) = -1;
    i32(0x4D7C50) = 0;
    i32(0x4D7C58) = -1;
    i32(0x4D7C5C) = 0;
    return ret(-1);
}
DECOMP_PORT(0035E880, kDiffNoResult)

// VideoEnd
static void decomp_0035E918(void) {
    Frame frame(0x10);
    call(f_0035B330, 0x35E928);
    call(f_00366E58, 0x35E930);
    i32(0x3E57D8) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(0035E918, kDiffNoResult)

// BootPictureSend
static void decomp_0035E948(void) {
    Frame frame(0x40);
    int32_t v9 = call(f_0035A508, 0x35E96C, 0x4D70C0);
    int32_t v18 = call(f_0035BBD0, 0x35E978, v9);
    int32_t v20 = v18 * 0x10;
    if (i32(0x4D7CCC) != 0) v18 += call(f_0035BE08, 0x35E994, v9 + v20);
    int32_t v27 = v9 + v18 * 0x10;
    i32(v27) = 0x70000000;
    i32(v27 + 0xC) = 0;
    i32(v27 + 4) = 0;
    i32(v27 + 8) = 0;
    i32(0x1000E010) = 2;
    i32(0x10009020) = 0;
    i32(0x10009030) = 0x4D70C0;
    i32(0x10009000) = 0x1C5;
    return ret(0x10009000);
}
DECOMP_PORT(0035E948, kDiffNoResult)

// ChipVideoUnusedNothing2
static void decomp_0035EAB8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0035EAB8, 0)

// ChipVideoUnusedNothing3
static void decomp_0035EAC0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0035EAC0, 0)

// UncachedAddress2
static void decomp_0035EAC8(void) {
    const int32_t self = arg(0);
    return ret((self & 0xFFFFFFF) | 0x20000000);
}
DECOMP_PORT(0035EAC8, 0)
