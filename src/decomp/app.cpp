// Program start: archives, services and the order everything is set up and shut down in.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00100538(void), f_00100578(void), f_001005C0(void), f_00100998(void), f_00101488(void), f_00108AA8(void), f_0010B6F8(void);
void f_00116D20(void), f_00116D28(void), f_00119280(void), f_00119290(void), f_001192F0(void), f_001194B8(void), f_0011F0B8(void);
void f_0011F1E8(void), f_0011F430(void), f_0011F450(void), f_0011F4B0(void), f_0012A620(void), f_0012A680(void), f_0012CDE0(void);
void f_0012CE10(void), f_0012CF58(void), f_0012D0F0(void), f_0012DC38(void), f_0012E7D0(void), f_0012EEC8(void), f_0012EEF0(void);
void f_0012EF50(void), f_0012F4F0(void), f_00131460(void), f_001315D0(void), f_00131928(void), f_00131AA8(void), f_001322E0(void);
void f_001323B0(void), f_001323E8(void), f_001324F0(void), f_00132720(void), f_00132798(void), f_00132890(void), f_00134048(void);
void f_00134A10(void), f_001360D0(void), f_00136288(void), f_00137940(void), f_0013D0A8(void), f_0013D4C0(void), f_001AFD00(void);
void f_001B17A8(void), f_00205168(void), f_002054C8(void), f_00207650(void), f_00208230(void), f_00237620(void), f_00237708(void);
void f_0023C010(void), f_0023CE70(void), f_0023CF80(void), f_00269430(void), f_00269438(void), f_0026A6B8(void), f_0026A6F0(void);
void f_002968A8(void), f_00298340(void), f_002A2720(void), f_002AAAD8(void), f_002BE750(void), f_002C4120(void), f_002C4130(void);
void f_002CBB78(void), f_002CBC48(void), f_002CD370(void), f_002CD428(void), f_002CE200(void), f_002CE210(void), f_002D58A8(void);
void f_002D6160(void), f_002D6190(void), f_002DA8D0(void), f_002E00C8(void), f_002E0110(void), f_002E0670(void), f_0032EBD0(void);
void f_0032EC58(void), f_0032EDD8(void), f_003319F8(void), f_00331A00(void), f_00331DF0(void), f_00331E48(void), f_00335198(void);
void f_003353E8(void), f_00337160(void), f_00337718(void), f_00338588(void), f_003386B8(void), f_0033A040(void), f_0033A048(void);
void f_0033A050(void), f_0033A058(void), f_0033A3C8(void), f_0033A3D0(void), f_0033A3E0(void), f_0033A3F8(void), f_0033C150(void);
void f_0033C4E8(void), f_0033C4F8(void), f_0033EB30(void), f_0033EC28(void), f_0033EC78(void), f_00349078(void), f_003492A8(void);
void f_0034A080(void), f_0034A098(void), f_0034D328(void), f_0034D5C0(void), f_0034D7D0(void), f_0034D8A0(void), f_0034D988(void);
void f_0034DB70(void), f_0034E530(void), f_0034F4A8(void), f_0034F888(void), f_0034F8D0(void), f_0034FB58(void), f_0034FC78(void);
void f_00350BD0(void), f_00351320(void), f_00355290(void), f_0039C750(void), f_003A3BC8(void), f_003A3CC8(void), f_003A48F8(void);
void f_003A4950(void), f_003A79D8(void), f_003A7AB8(void), f_003A7C70(void), f_003A9110(void), f_003B9088(void);
}

using namespace decomp_lang;

static void decomp_00100218(void) {
    const int32_t self = arg(0);
    return tail(f_003B9088, self);
}
DECOMP_PORT(00100218, 0)

static void decomp_00100228(void) {
    Frame frame(0x20);
    return ret(call(f_003A48F8, 0x100250, 0x3C3480, 0x433048));
}
DECOMP_PORT(00100228, 0)

static void decomp_00100268(void) {
    Frame frame(0x20);
    return ret(call(f_003A4950, 0x100288, 0x3C3480));
}
DECOMP_PORT(00100268, 0)

static void decomp_001002A0(void) {
    Frame frame(0xC0);
    int32_t v135;
    uint64_t v14 = u64(0x3EADE8);
    uint64_t v15 = u64(0x3EADF0);
    u64(frame.sp) = u64(0x3EADE0);
    u64(frame.sp + 8) = v14;
    u64(frame.sp + 0x10) = v15;
    call(f_00131460, 0x100308, 0x3EADF8 /* "genesis.res" */);
    int32_t v25 = call(f_001323E8, 0x100320, i32(frame.sp), i32(frame.sp + 4), frame.sp + 0x40);
    i32(frame.sp + 0x24) = v25;
    if (v25 != 0) {
        int32_t v29 = call(f_001323B0, 0x100330, v25);
        int32_t v35 = call(f_0012E7D0, 0x100340, v29, 0x3EAE08 /* "buf" */);
        i32(frame.sp + 0x20) = v35;
        call(f_001322E0, 0x100358, i32(frame.sp + 0x24), v35, v29, 0);
    }
    int32_t v49 = call(f_001323E8, 0x10036C, i32(frame.sp + 8), i32(frame.sp + 0xC), frame.sp + 0x40);
    i32(frame.sp + 0x2C) = v49;
    if (v49 != 0) {
        int32_t v53 = call(f_001323B0, 0x10037C, v49);
        int32_t v59 = call(f_0012E7D0, 0x10038C, v53, 0x3EAE08 /* "buf" */);
        i32(frame.sp + 0x28) = v59;
        call(f_001322E0, 0x1003A4, i32(frame.sp + 0x2C), v59, v53, 0);
    }
    int32_t v73 = call(f_001323E8, 0x1003B8, i32(frame.sp + 0x10), i32(frame.sp + 0x14), frame.sp + 0x40);
    i32(frame.sp + 0x34) = v73;
    if (v73 != 0) {
        int32_t v77 = call(f_001323B0, 0x1003C8, v73);
        int32_t v83 = call(f_0012E7D0, 0x1003D8, v77, 0x3EAE08 /* "buf" */);
        i32(frame.sp + 0x30) = v83;
        call(f_001322E0, 0x1003F0, i32(frame.sp + 0x34), v83, v77, 0);
    }
    int32_t v93 = 0;
    int32_t v96 = i32(frame.sp + 0x24);
    for (;;) {
        if (v96 != 0) {
            if (call(f_00131928, 0x100410, v96, frame.sp + 0x44) == 0) {
                call(f_00331E48, 0x100448, 0x3EAE10 /* "%d not ready yet %d" */, 0, v93);
            } else {
                call(f_00131AA8, 0x100420, i32(frame.sp + 0x24));
                int32_t v107 = i32(frame.sp + 0x20);
                i32(frame.sp + 0x24) = 0;
                if (v107 != 0) call(f_0012DC38, 0x100434, v107);
                ++v93;
            }
        }
        int32_t v116 = i32(frame.sp + 0x2C);
        if (v116 == 0) {
            v135 = i32(frame.sp + 0x34);
        } else {
            if (call(f_00131928, 0x10045C, v116, frame.sp + 0x44) == 0) {
                call(f_00331E48, 0x100494, 0x3EAE10 /* "%d not ready yet %d" */, 1, v93);
            } else {
                call(f_00131AA8, 0x10046C, i32(frame.sp + 0x2C));
                int32_t v126 = i32(frame.sp + 0x28);
                i32(frame.sp + 0x2C) = 0;
                if (v126 != 0) call(f_0012DC38, 0x100480, v126);
                ++v93;
            }
            v135 = i32(frame.sp + 0x34);
        }
        if (v135 != 0) {
            if (call(f_00131928, 0x1004A8, v135, frame.sp + 0x44) == 0) {
                call(f_00331E48, 0x1004E0, 0x3EAE10 /* "%d not ready yet %d" */, 2, v93);
            } else {
                call(f_00131AA8, 0x1004B8, i32(frame.sp + 0x34));
                int32_t v145 = i32(frame.sp + 0x30);
                i32(frame.sp + 0x34) = 0;
                if (v145 != 0) call(f_0012DC38, 0x1004CC, v145);
                ++v93;
            }
        }
        call(f_0032EBD0, 0x1004E8);
        if (v93 == 3) {
            call(f_00132720, 0x1004F8, 0x3EADF8 /* "genesis.res" */);
            call(f_00331E48, 0x100504, 0x3EAE28);
            return ret(call(f_00331DF0, 0x100510, 0x3EAE48 /* "test over" */));
        }
        v96 = i32(frame.sp + 0x24);
    }
}
DECOMP_PORT(001002A0, 0)

static void decomp_00100538(void) {
    Frame frame(0x10);
    call(f_0034D5C0, 0x100548);
    call(f_00101488, 0x10055C, Num(0.0f), Num(0.0f), Num(0.0f));
    call(f_0034D988, 0x100564, 3);
    call(f_0034FC78, 0x10056C);
    return tail(frame, f_0033EC78);
}
DECOMP_PORT(00100538, kDiffNoResult)

static void decomp_00100578(void) {
    Frame frame(0x10);
    call(f_0034D5C0, 0x100588);
    call(f_00101488, 0x1005A0, Num(1.0f), Num(1.0f), Num(1.0f));
    call(f_0034D988, 0x1005A8, 3);
    call(f_0034FC78, 0x1005B0);
    return tail(frame, f_0033EC78);
}
DECOMP_PORT(00100578, kDiffNoResult)

static void decomp_001005C0(void) {
    Frame frame(0xA0);
    int32_t v6 = call(f_00337718, 0x1005D8);
    call(f_00132890, 0x1005E8, 0x3EADF8 /* "genesis.res" */);
    call(f_00131460, 0x1005F8, 0x3EAE58 /* "uibig.res" */);
    call(f_001324F0, 0x100604);
    call(f_001360D0, 0x10060C);
    call(f_0033EB30, 0x100618);
    if (call(f_0032EC58, 0x100620) != 0) call(f_0034D328, 0x100630, 1);
    call(f_00331A00, 0x100640);
    call(f_00335198, 0x100648);
    call(f_00237620, 0x100650);
    call(f_00298340, 0x100658);
    call(f_002C4120, 0x100660);
    call(f_00132890, 0x100668, 0x3EAE78 /* "uimem.res" */);
    call(f_00338588, 0x100670);
    call(f_00132798, 0x100678, 0x3EAE78 /* "uimem.res" */);
    call(f_00100538, 0x100680);
    call(f_0011F0B8, 0x100688);
    call(f_0011F1E8, 0x1006A8, 0x3EAE88 /* "app_begin" */, 1, 1, Num(12538.0f));
    call(f_00335198, 0x1006B0);
    call(f_00132890, 0x1006BC, 0x3EAE98 /* "common.res" */);
    call(f_0013D0A8, 0x1006C4);
    call(f_0012A680, 0x1006CC);
    call(f_0011F430, 0x1006D4);
    call(f_001315D0, 0x1006DC);
    call(f_001315D0, 0x1006E8);
    call(f_00335198, 0x1006F0);
    call(f_00132890, 0x1006FC, 0x3EAEB8 /* "race.res" */);
    call(f_0011F430, 0x100704);
    call(f_00134048, 0x10070C);
    call(f_00335198, 0x100714);
    call(f_00208230, 0x10071C);
    call(f_00108AA8, 0x100724);
    call(f_001192F0, 0x10072C);
    call(f_00116D28, 0x100734);
    call(f_002CBB78, 0x10073C);
    call(f_001AFD00, 0x100744);
    call(f_0012CF58, 0x10074C);
    call(f_00205168, 0x100754);
    call(f_0012CE10, 0x10075C);
    call(f_002CD370, 0x100764);
    call(f_002E00C8, 0x10076C);
    call(f_002D6190, 0x100774);
    call(f_00269438, 0x10077C);
    call(f_00335198, 0x100784);
    call(f_0026A6B8, 0x10078C);
    call(f_0033A3F8, 0x100798);
    call(f_0033A058, 0x1007A4);
    call(f_0033A050, 0x1007B0);
    call(f_0033A048, 0x1007BC);
    call(f_0033A3E0, 0x1007C8);
    call(f_0033A3C8, 0x1007D4);
    call(f_0033A3D0, 0x1007E0);
    call(f_0033A040, 0x1007EC);
    call(f_002E0110, 0x1007F4);
    call(f_002D58A8, 0x1007FC);
    call(f_00335198, 0x100804);
    call(f_002AAAD8, 0x10080C);
    call(f_002BE750, 0x100814);
    call(f_003386B8, 0x10081C);
    f32(frame.sp + 0x50) = 1.0f;
    call(f_00137940, 0x10083C, 4, 0x3EAED8 /* "effects_volume" */, frame.sp + 0x50);
    call(f_0023C010, 0x100844, Num(f32(frame.sp + 0x50)));
    call(f_0032EDD8, 0x10084C);
    call(f_00335198, 0x100854);
    call(f_0033C150, 0x10085C);
    int32_t v260 = call(f_00337718, 0x100864);
    uint64_t v270 = call_wide(f_003A3CC8, 0x100888, Num(to_float(v260 - v6) * 0.001f));
    call(f_00331E48, 0x100894, 0x3EAEE8 /* "main: app_begin time-to-video: %.1fs" */, v270);
    call(f_00100578, 0x10089C);
    uint64_t v284 = u64(0x3EAFB8);
    uint64_t v285 = u64(0x3EAFC0);
    u64(frame.sp) = u64(0x3EAFB0);
    u64(frame.sp + 8) = v284;
    u64(frame.sp + 0x10) = v285;
    uint64_t v287 = u64(0x3EAFD0);
    u64(frame.sp + 0x18) = u64(0x3EAFC8);
    u64(frame.sp + 0x20) = v287;
    call(f_00337160, 0x1008FC, frame.sp + 0x30);
    int32_t v292 = u16(frame.sp + 0x38);
    int32_t v304 = u16(frame.sp + 0x3A);
    call(f_0012EF50, 0x100944, 6, (v304 ^ (u16(frame.sp + 0x36) * 0xE10)) & (v292 * 0x100), ((v292 * 0x3C) ^ (u16(frame.sp + 0x34) * 0xA8C0)) & (v304 * 0x100));
    int32_t roll = call(f_0012F4F0, 0x100950, 6, 0xA);
    if (call(f_002DA8D0, 0x100960, 0x3EAFD8 /* "logos.pss" */) != 0) call(f_002DA8D0, 0x100974, i32(frame.sp + roll * 4));
    return ret(call(f_0023CE70, 0x100980, 0x3EAFF8 /* "song.sfx" */));
}
DECOMP_PORT(001005C0, kDiffNoResult)

static void decomp_00100998(void) {
    Frame frame(0x10);
    call(f_00350BD0, 0x1009A8, -2);
    call(f_0023CF80, 0x1009B0);
    call(f_0033A3D0, 0x1009B8);
    call(f_0033A3C8, 0x1009C0);
    call(f_0033A048, 0x1009C8);
    call(f_0033A050, 0x1009D0);
    call(f_0033A3F8, 0x1009D8);
    call(f_0026A6F0, 0x1009E0);
    call(f_00269430, 0x1009E8);
    call(f_002D6160, 0x1009F0);
    call(f_002E0670, 0x1009F8);
    call(f_002CD428, 0x100A00);
    call(f_0012CDE0, 0x100A08);
    call(f_002054C8, 0x100A10);
    call(f_0012D0F0, 0x100A18);
    call(f_001B17A8, 0x100A20);
    call(f_002CBC48, 0x100A28);
    call(f_00116D20, 0x100A30);
    call(f_001194B8, 0x100A38);
    call(f_0010B6F8, 0x100A40);
    call(f_00207650, 0x100A48);
    call(f_00134A10, 0x100A50);
    call(f_00132798, 0x100A5C, 0x3EAEB8 /* "race.res" */);
    call(f_0012A620, 0x100A64);
    call(f_0013D4C0, 0x100A6C);
    call(f_00132798, 0x100A78, 0x3EAE98 /* "common.res" */);
    call(f_0011F4B0, 0x100A80);
    call(f_002C4130, 0x100A88);
    call(f_002968A8, 0x100A90);
    call(f_00237708, 0x100A98);
    call(f_0033EC28, 0x100AA0);
    call(f_00136288, 0x100AA8);
    call(f_003319F8, 0x100AB4);
    call(f_00132720, 0x100AC0, 0x3EAE58 /* "uibig.res" */);
    call(f_00132798, 0x100ACC, 0x3EADF8 /* "genesis.res" */);
    return tail(frame, f_00119280);
}
DECOMP_PORT(00100998, kDiffNoResult)

static void decomp_00100AD8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v64;
    int32_t v58;
    int32_t v71;
    int32_t v77;
    int32_t v14;
    int32_t v16;
    int32_t v51;
    int32_t v26;
    int32_t v28;
    i32(0x433088) = 0;
    if (self != 0) {
        v14 = self;
        v16 = u8(v14);
        if (i8(v14) != 0) {
            for (;;) {
                v26 = (int8_t)v16;
                if (v26 != 0x2D) {
                    v28 = v14 + 1;
                    if (v26 < 0x2E) goto L100C38;
                    if (v26 != 0x2F) {
                        v14 = v28;
                        goto L100C3C;
                    }
                }
                v28 = v14 + 1;
                if (call(f_003A79D8, 0x100B80, v28, 0x3EB008 /* "server:" */, 7) != 0) {
                    v51 = v28;
                    if (call(f_003A79D8, 0x100BB4, v28, 0x3EB010 /* "multi" */, 5) != 0) {
                        v58 = v28;
                        if (call(f_003A79D8, 0x100BD4, v51, 0x3EB018 /* "gamepad" */, 7) != 0) {
                            v64 = v28;
                            if (call(f_003A7AB8, 0x100BE8, v58, 0x3EB020 /* "interlude" */, 9) != 0) {
                                v71 = v28;
                                if (call(f_003A7AB8, 0x100C08, v64, 0x3EB030 /* "pit_strategy" */, 0xC) != 0) {
                                    v77 = v28;
                                    if (call(f_003A7AB8, 0x100C1C, v71, 0x3EB040 /* "res:" */, 4) != 0) {
                                        call(f_003A9110, 0x100C30, i8(v77));
                                        v14 = v77 + 1;
                                        goto L100C3C;
                                    }
                                }
                            } else {
                                i32(0x3D9370) = 1;
                            }
                        }
                    } else {
                        i32(0x3D818C) = 1;
                    }
                } else {
                    i32(0x433088) = 1;
                    call(f_003A7C70, 0x100B9C, 0x3C39D8, v14 + 8, 0x7F);
                    i8(0x3C3A57) = 0;
                }
L100C38:
                v14 = v28;
L100C3C:
                v16 = u8(v14);
                if (i8(v14) == 0) break;
            }
        }
    }
    return ret(1);
}
DECOMP_PORT(00100AD8, 0)

static void decomp_00100C80(void) {
    Frame frame(0x10);
    call(f_002CE210, 0x100C90);
    call(f_0012EEC8, 0x100C98);
    call(f_001005C0, 0x100CA0);
    call(f_00331E48, 0x100CB4, 0x3EB060 /* "AppMain is 0x%x" */, 0x100C80);
    if (i32(0x433088) == 0) call(f_002A2720, 0x100CCC);
    call(f_00100998, 0x100CD4);
    call(f_0012EEF0, 0x100CDC);
    return tail(frame, f_002CE200);
}
DECOMP_PORT(00100C80, 0)

static void decomp_00100CE8(void) {
    Frame frame(0xD0);
    Num r125;
    call(f_0011F450, 0x100D34);
    int32_t v29 = call(f_00349078, 0x100D54, 0x3EB070 /* "badmedia.img" */);
    for (;;) {
        call(f_00101488, 0x100D7C, Num(0.0f), Num(0.0f), Num(0.0f));
        call(f_0034D5C0, 0x100D84);
        call(f_0034E530, 0x100DA0, Num(1.0f), Num(1000.0f), Num(1.5707965f));
        call(f_0034D8A0, 0x100DB4, 0, 0, i32(0x3DC978), i32(0x3DC97C));
        call(f_0034D988, 0x100DBC, 3);
        f32(frame.sp) = 1.0f;
        f32(frame.sp + 4) = 0.0f;
        f32(frame.sp + 8) = 0.0f;
        f32(frame.sp + 0xC) = 0.0f;
        f32(frame.sp + 0x10) = 1.0f;
        f32(frame.sp + 0x14) = 0.0f;
        f32(frame.sp + 0x18) = 0.0f;
        f32(frame.sp + 0x1C) = 0.0f;
        f32(frame.sp + 0x20) = 1.0f;
        f32(frame.sp + 0x24) = 0.0f;
        f32(frame.sp + 0x28) = 0.0f;
        f32(frame.sp + 0x2C) = 0.0f;
        call(f_0034D7D0, 0x100DF4, frame.sp);
        if (v29 != 0) {
            int32_t v74 = call(f_0034A098, 0x100E0C, v29);
            int32_t v82 = call(f_0034A080, 0x100E28, v29);
            int32_t v88 = call(f_00337718, 0x100E3C);
            Num r92 = to_float(i32(0x3DC97C));
            Num r102 = r92 * 0.5f;
            Num r105 = (r92 + r92) * 0.33333334f;
            Num r109 = call_f(f_0039C750, 0x100E80, Num(to_float(v88) * 0.001f), Num(2.0f));
            if (1.0f < r109) r109 = 2.0f - r109;
            Num r112 = -1.0f;
            if (r109 < -1.0f) {
                r125 = r105 - r102;
            } else {
                r112 = 1.0f;
                if (!(1.0f < r109)) {
                    Num r116 = r109 * r109;
                    if (!(0.0f < r109)) {
                        r112 = r116 * (r109 * -2.0f) - r109 * (r109 * 3.0f);
                    } else {
                        r112 = r116 * (r109 * -2.0f) + r109 * (r109 * 3.0f);
                    }
                }
                r125 = r105 - r102;
            }
            call(f_003492A8, 0x100F1C, v29, 0, Num(to_float(0 - v74) * 0.5f), Num(to_float(v82) * 0.5f), Num(r102 + r125 * r112));
        }
        call(f_0034FC78, 0x100F24);
        call(f_0033EC78, 0x100F2C);
        call(f_0032EBD0, 0x100F34);
    }
}
DECOMP_PORT(00100CE8, 0)

static void decomp_00100F40(void) {
    Frame frame(0x290);
    i32(frame.sp + 0x1C0) = 0;
    call(f_00132890, 0x100F8C, 0x3EB080 /* "paint256.res" */);
    uint64_t v25 = u64(0x3EB0F8);
    uint64_t v26 = u64(0x3EB100);
    u64(frame.sp) = u64(0x3EB0F0);
    u64(frame.sp + 8) = v25;
    u64(frame.sp + 0x10) = v26;
    i32(frame.sp + 0x20) = call(f_00355290, 0x100FD4, i32(frame.sp), 0);
    i32(frame.sp + 0x24) = call(f_00355290, 0x100FE4, i32(frame.sp + 4), 0);
    i32(frame.sp + 0x28) = call(f_00355290, 0x100FF4, i32(frame.sp + 8), 0);
    i32(frame.sp + 0x2C) = call(f_00355290, 0x101004, i32(frame.sp + 0xC), 0);
    i32(frame.sp + 0x30) = call(f_00355290, 0x101014, i32(frame.sp + 0x10), 0);
    i32(frame.sp + 0x34) = call(f_00355290, 0x101024, i32(frame.sp + 0x14), 0);
    for (;;) {
        int32_t i = 0;
        call(f_0034D5C0, 0x101040);
        call(f_0034D8A0, 0x10106C, 0, 0, i32(0x3DC978), i32(0x3DC97C));
        call(f_0034D988, 0x101084, 3);
        int32_t v96 = frame.sp + 0x20;
        call(f_0034E530, 0x1010B4, Num(0.2f), Num(1000.0f), Num(1.4398968f));
        f32(frame.sp + 0x40) = 1.0f;
        i32(frame.sp + 0x44) = 0;
        i32(frame.sp + 0x48) = 0;
        i32(frame.sp + 0x4C) = 0;
        f32(frame.sp + 0x50) = 1.0f;
        i32(frame.sp + 0x54) = 0;
        i32(frame.sp + 0x58) = 0;
        i32(frame.sp + 0x5C) = 0;
        f32(frame.sp + 0x60) = 1.0f;
        f32(frame.sp + 0x6C) = -4.0f;
        i32(frame.sp + 0x64) = 0;
        i32(frame.sp + 0x68) = 0;
        call(f_0034D7D0, 0x1010F4, frame.sp + 0x40);
        for (;;) {
            Num r107 = -10.0f;
            call(f_0034F8D0, 0x101108, i32(v96));
            int32_t v114 = call(f_003353E8, 0x101114, frame.sp + 0x70, 0);
            Num r117 = f32(frame.sp + 0x70);
            if (v114 != 0) r107 = r117 * r107;
            v96 += 4;
            Num r121 = call_f(f_0034F4A8, 0x10112C, r107);
            i32(frame.sp + 0x138) = 0;
            i32(frame.sp + 0x144) = (int32_t)0xFF000000u;
            i32(frame.sp + 0x148) = 0;
            i32(frame.sp + 0x14C) = 0;
            i32(frame.sp + 0x140) = -1;
            Num r133 = to_float(modulo(i, 3));
            Num r137 = -to_float(quotient(i, 3));
            f32(frame.sp + 0x130) = r133 + r133 + -3.0f;
            f32(frame.sp + 0x134) = r137 + r137;
            u64(frame.sp + 0x150) = u64(frame.sp + 0x130);
            u64(frame.sp + 0x158) = u64(frame.sp + 0x138);
            u64(frame.sp + 0x160) = u64(frame.sp + 0x140);
            u64(frame.sp + 0x168) = u64(frame.sp + 0x148);
            u64(frame.sp + 0x170) = u64(frame.sp + 0x130);
            u64(frame.sp + 0x178) = u64(frame.sp + 0x138);
            u64(frame.sp + 0x180) = u64(frame.sp + 0x140);
            u64(frame.sp + 0x188) = u64(frame.sp + 0x148);
            u64(frame.sp + 0x190) = u64(frame.sp + 0x130);
            u64(frame.sp + 0x198) = u64(frame.sp + 0x138);
            u64(frame.sp + 0x1A0) = u64(frame.sp + 0x140);
            u64(frame.sp + 0x1A8) = u64(frame.sp + 0x148);
            f32(frame.sp + 0x18C) = 1.0f;
            f32(frame.sp + 0x168) = 1.0f;
            f32(frame.sp + 0x150) = f32(frame.sp + 0x150) + 2.0f;
            f32(frame.sp + 0x174) = f32(frame.sp + 0x174) + 2.0f;
            u64(frame.sp + 0x190) = u64(frame.sp + 0x150);
            u64(frame.sp + 0x198) = u64(frame.sp + 0x158);
            u64(frame.sp + 0x1A0) = u64(frame.sp + 0x160);
            u64(frame.sp + 0x1A8) = u64(frame.sp + 0x168);
            f32(frame.sp + 0x194) = f32(frame.sp + 0x174);
            f32(frame.sp + 0x1AC) = f32(frame.sp + 0x18C);
            int32_t v165 = i32(0x3EB110);
            u64(frame.sp + 0x1B0) = u64(0x3EB108);
            i32(frame.sp + 0x1B8) = v165;
            ++i;
            call(f_0034DB70, 0x1012F4, frame.sp + 0x130, kKeep, frame.sp + 0x1B0, 6);
            call(f_0034F888, 0x1012FC);
            call(f_0034F4A8, 0x101304, r121);
            if ((uint32_t)i >= (uint32_t)6) {
                call(f_0034FC78, 0x101318);
                call(f_0033EC78, 0x101320);
                call(f_00335198, 0x101328);
                int32_t v186 = call(f_0033C4E8, 0x101330);
                int32_t v189 = i32(frame.sp + 0x1C0);
                if (v186 != 0) {
                    int32_t v190 = call(f_0033C4F8, 0x101340);
                    i32(frame.sp + 0x1C0) = v190 == 0x1B ? 1 : (int32_t)i32(frame.sp + 0x1C0);
                    v189 = i32(frame.sp + 0x1C0);
                }
                if (v189 == 0) break;
                call(f_00351320, 0x101368, i32(frame.sp + 0x20));
                call(f_00351320, 0x101370, i32(frame.sp + 0x24));
                call(f_00351320, 0x101378, i32(frame.sp + 0x28));
                call(f_00351320, 0x101380, i32(frame.sp + 0x2C));
                call(f_00351320, 0x101388, i32(frame.sp + 0x30));
                call(f_00351320, 0x101390, i32(frame.sp + 0x34));
                return ret(call(f_00132798, 0x10139C, 0x3EB080 /* "paint256.res" */));
            }
        }
    }
}
DECOMP_PORT(00100F40, 0)

static void decomp_001013E0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1013F4, 0x433080);
    i32(0x43307C) = (int32_t)0xFFFF0000u;
    i32(0x433060) = 0x7F000000;
    i32(0x43306C) = 0x7B;
    i32(0x433068) = 0;
    i32(0x433078) = 0;
    i32(0x433070) = 0;
    i32(0x433074) = 0;
    return ret(0x7F000000);
}
DECOMP_PORT(001013E0, 0)

static void decomp_00101438(void) {
    const int32_t self = arg(0);
    i32(self) = 0;
    return ret(0);
}
DECOMP_PORT(00101438, 0)

static void decomp_00101448(void) {
    return ret(0);
}
DECOMP_PORT(00101448, 0)

static void decomp_00101450(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00101450, kDiffNoResult)

static void decomp_00101458(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00101458, kDiffNoResult)

static void decomp_00101460(void) {
    return ret(0);
}
DECOMP_PORT(00101460, 0)

static void decomp_00101468(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00101468, kDiffNoResult)

static void decomp_00101470(void) {
    return ret(0);
}
DECOMP_PORT(00101470, 0)

static void decomp_00101478(void) {
    return ret(0);
}
DECOMP_PORT(00101478, 0)

static void decomp_00101480(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00101480, kDiffNoResult)

static void decomp_00101488(void) {
    Frame frame(0x50);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v16 = call(f_003A3BC8, 0x1014BC, Num(x0 * 255.0f));
    int32_t v21 = call(f_003A3BC8, 0x1014C8, Num(x1 * 255.0f));
    int32_t v26 = call(f_003A3BC8, 0x1014D4, Num(x2 * 255.0f));
    return tail(frame, f_0034FB58, (v26 & 0xFF) | (int32_t)0xFF000000u | (((v21 & 0xFF) * 0x100) | ((v16 & 0xFF) << 0x10)));
}
DECOMP_PORT(00101488, kDiffNoResult)
