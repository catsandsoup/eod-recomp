// What happens once a frame of a race, in order.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/view.h"

extern "C" {
void f_00118348(void), f_00118800(void), f_00118820(void), f_00119280(void), f_00119290(void), f_0011C148(void), f_0011F1E8(void);
void f_0011F378(void), f_0011F538(void), f_00125388(void), f_0012DC30(void), f_0012DC38(void), f_0012E6D0(void), f_0012E6E0(void);
void f_0012E7D0(void), f_0012F3C8(void), f_0012F470(void), f_00131B10(void), f_00132208(void), f_00132798(void), f_00132890(void);
void f_00134D88(void), f_00137838(void), f_00137BB8(void), f_00137ED8(void), f_00138178(void), f_0013A2B0(void), f_0013A950(void);
void f_0013AD10(void), f_0013AE10(void), f_0013BBD8(void), f_001515B8(void), f_00151840(void), f_00175220(void), f_00175470(void);
void f_00175550(void), f_001758B8(void), f_00175960(void), f_00175A28(void), f_001767D8(void), f_00177368(void), f_00178DB0(void);
void f_00179B08(void), f_001B0018(void), f_001B1738(void), f_001C33C8(void), f_001C39B0(void), f_001C4318(void), f_001C5158(void);
void f_001C5160(void), f_001C57F0(void), f_001CF6F8(void), f_001CF9C0(void), f_001CFCD0(void), f_001D0868(void), f_001D43F0(void);
void f_001D48B0(void), f_001D49F0(void), f_001D4B10(void), f_001D51D0(void), f_001D53D8(void), f_001D54C8(void), f_001D99A8(void);
void f_001DA788(void), f_00207660(void), f_00207A58(void), f_00207B00(void), f_00207CD0(void), f_002080A8(void), f_0020E360(void);
void f_0020E7C0(void), f_0020EBA0(void), f_0020EC00(void), f_0020ECE0(void), f_0020F0D8(void), f_0020F2D8(void), f_002100C0(void);
void f_00210DC8(void), f_00210F20(void), f_00210FA8(void), f_00211150(void), f_00211518(void), f_00212060(void), f_00212778(void);
void f_002127B0(void), f_00212808(void), f_00212978(void), f_00212980(void), f_00212988(void), f_002129D0(void), f_00212AC0(void);
void f_00212AC8(void), f_00212E50(void), f_00212FE0(void), f_00213260(void), f_00213450(void), f_002134A0(void), f_00213578(void);
void f_00213588(void), f_00213640(void), f_00213EF8(void), f_00213FE0(void), f_00214060(void), f_0021C370(void), f_0021CAE0(void);
void f_0021CAF8(void), f_0021CBC0(void), f_0021CD88(void), f_0021CD90(void), f_0021DF40(void), f_0021E070(void), f_0021F1E8(void);
void f_0021F208(void), f_00226708(void), f_00226710(void), f_00226718(void), f_00226740(void), f_00226748(void), f_00226758(void);
void f_00226760(void), f_00228238(void), f_00228300(void), f_002283C0(void), f_0022D4A8(void), f_0022D5A8(void), f_0022D6C8(void);
void f_0022DB40(void), f_0022DBB8(void), f_00230D58(void), f_00230DC8(void), f_002375B8(void), f_002375C0(void), f_002CE138(void);
void f_002DD128(void), f_002E7000(void), f_002E7058(void), f_002E7090(void), f_002E7160(void), f_002E7278(void), f_002E7368(void);
void f_002E73E8(void), f_00304D50(void), f_00307B90(void), f_0030A5F8(void), f_0030B0B8(void), f_0030B0D8(void), f_0030B0E8(void);
void f_0032FAB0(void), f_0032FFE0(void), f_00330268(void), f_00330310(void), f_00330358(void), f_00330790(void), f_00331DF0(void);
void f_00331E48(void), f_00335CF8(void), f_00335D08(void), f_00337718(void), f_003377A8(void), f_0033ECC0(void), f_0034B818(void);
void f_0034B968(void), f_0034BDA8(void), f_0034BF78(void), f_0034C1F8(void), f_0034C860(void), f_0034C930(void), f_0034C9C0(void);
void f_0034CB98(void), f_0034CE78(void), f_0034D060(void), f_0034D7D0(void), f_0034D8A0(void), f_0034D988(void), f_0034DB80(void);
void f_0034DFE0(void), f_0034F570(void), f_0034F5A0(void), f_0034FB58(void), f_0034FC68(void), f_00350C38(void), f_00353958(void);
void f_00354D08(void), f_00354E08(void), f_003552B0(void), f_00355420(void), f_003A3CC8(void), f_003A5ECC(void), f_003A5FD0(void);
void f_003A7068(void), f_003A72D8(void), f_003A778C(void), f_003A78A0(void);
}

using namespace decomp_lang;

static void decomp_001D2BF0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    uint64_t v65;
    uint64_t v66;
    uint64_t v67;
    uint64_t v69;
    uint64_t v70;
    uint64_t v71;
    uint64_t v72;
    int32_t i;
    int32_t v22;
    int32_t v57;
    int32_t v58;
    int32_t v62;
    i = 0;
    if (i32(0x3CE9D4) > 0) {
        for (;;) {
            v22 = i * 0x48;
            ++i;
            if (call(f_003A72D8, 0x1D2C4C, v22 + 0x48BD90, self) == 0) {
                v32 = v22 + 0x48BD58;
                if (v32 != 0) goto L1D2C78;
                break;
            }
            if (i >= i32(0x3CE9D4)) break;
        }
    }
    v32 = i32(0x48D278);
L1D2C78:
    if (b != 0) return tail(frame, f_001C33C8, 0x48CADC, v32 + 4, 0, 0x20, Num(f32(0x48CB0C)), Num(f32(v32 + 0x34)), Num(1.0f));
    v57 = v32;
    v58 = 0x48CAD8;
    v62 = v57 + 0x40;
    if (((v57 | 0x48CAD8) & 7) == 0) {
        for (;;) {
            v69 = u64(v57 + 8);
            v70 = u64(v57 + 0x10);
            v71 = u64(v57 + 0x18);
            u64(v58) = u64(v57);
            u64(v58 + 8) = v69;
            u64(v58 + 0x10) = v70;
            u64(v58 + 0x18) = v71;
            v57 += 0x20;
            v58 += 0x20;
            if (v57 == v62) break;
        }
    } else {
        for (;;) {
            v65 = u64(v57 + 8);
            v66 = u64(v57 + 0x10);
            v67 = u64(v57 + 0x18);
            u64(v58) = u64(v57);
            u64(v58 + 8) = v65;
            u64(v58 + 0x10) = v66;
            u64(v58 + 0x18) = v67;
            v57 += 0x20;
            v58 += 0x20;
            if (v57 == v62) break;
        }
    }
    v72 = u64(v57);
    u64(v58) = v72;
    i32(0x48BC18) = 0;
    return ret(v72);
}
DECOMP_PORT(001D2BF0, kDiffNoResult)

// CameraDirectorPlayTrack
static void decomp_001D2DC8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    uint64_t v65;
    uint64_t v66;
    uint64_t v67;
    uint64_t v69;
    uint64_t v70;
    uint64_t v71;
    uint64_t v72;
    int32_t i;
    int32_t v22;
    int32_t v25;
    int32_t v58;
    int32_t v29;
    int32_t v62;
    int32_t v57;
    i = 0;
    if (i32(0x3CE9D4) > 0) {
        for (;;) {
            v22 = i * 0x48;
            v25 = call(f_003A72D8, 0x1D2E24, v22 + 0x48BD90, self);
            v29 = i32(0x3CE9D4);
            if (v25 == 0) {
                v33 = v22 + 0x48BD58;
                goto L1D2E40;
            }
            ++i;
            if (i >= v29) break;
        }
    }
    v33 = 0;
L1D2E40:
    if (b == 1) return tail(frame, f_001C33C8, 0x48CBD4, v33 + 4, 0, 0x20, Num(f32(0x48CC04)), Num(f32(v33 + 0x34)), Num(2.0f));
    v57 = v33;
    v58 = 0x48CAD8;
    v62 = v57 + 0x40;
    if (((v57 | 0x48CAD8) & 7) == 0) {
        for (;;) {
            v69 = u64(v57 + 8);
            v70 = u64(v57 + 0x10);
            v71 = u64(v57 + 0x18);
            u64(v58) = u64(v57);
            u64(v58 + 8) = v69;
            u64(v58 + 0x10) = v70;
            u64(v58 + 0x18) = v71;
            v57 += 0x20;
            v58 += 0x20;
            if (v57 == v62) break;
        }
    } else {
        for (;;) {
            v65 = u64(v57 + 8);
            v66 = u64(v57 + 0x10);
            v67 = u64(v57 + 0x18);
            u64(v58) = u64(v57);
            u64(v58 + 8) = v65;
            u64(v58 + 0x10) = v66;
            u64(v58 + 0x18) = v67;
            v57 += 0x20;
            v58 += 0x20;
            if (v57 == v62) break;
        }
    }
    v72 = u64(v57);
    u64(v58) = v72;
    i32(0x48BC18) = 0;
    return ret(v72);
}
DECOMP_PORT_INSIDE(001D2DC8, kDiffNoResult)

static void decomp_001D2F90(void) {
    Frame frame(0x260);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    uint64_t v25;
    int32_t v6 = 0x48CB80;
    int32_t v18 = frame.sp + 0x30;
    int32_t v20 = (uint32_t)self < (uint32_t)0x10;
    for (;;) {
        uint64_t v28 = u64(v6 + 8);
        uint64_t v29 = u64(v6 + 0x10);
        v25 = u64(v6 + 0x18);
        u64(v18) = u64(v6);
        u64(v18 + 8) = v28;
        u64(v18 + 0x10) = v29;
        u64(v18 + 0x18) = v25;
        v6 += 0x20;
        v18 += 0x20;
        if (v6 == 0x48CD20) {
            uint64_t v31 = u64(v6 + 8);
            uint64_t v32 = u64(v6 + 0x10);
            u64(v18) = u64(v6);
            u64(v18 + 8) = v31;
            u64(v18 + 0x10) = v32;
            i32(frame.sp + 0x30) = 0x13;
            i32(frame.sp + 0x13C) = 1;
            i32(frame.sp + 0x3C) = self;
            if (v20 != 0) {
                if (self == 0) {
                    call(f_001C4318, 0x1D30F8, frame.sp + 0x30);
                } else if (self == 1) {
                    call(f_001C5158, 0x1D30E8, frame.sp + 0x30);
                } else if (self == 2) {
                    call(f_001C5160, 0x1D311C, frame.sp + 0x30);
                } else if (self != 4 && self != 5) {
                    if (self == 9 || self == 0xF) call(f_00331E48, 0x1D3134, 0x3FF550 /* "Physcam: get_camera_frame: Unsupported camera to live transi" */, self, frame.sp + 0x30, v20, v31, v32, v25, x0);
                } else {
                    call(f_001C57F0, 0x1D310C, self, frame.sp + 0x30);
                }
            }
            u64(frame.sp) = u64(frame.sp + 0x84);
            u64(frame.sp + 8) = u64(frame.sp + 0x8C);
            u64(frame.sp + 0x10) = u64(frame.sp + 0x94);
            u64(frame.sp + 0x18) = u64(frame.sp + 0x9C);
            u64(frame.sp + 0x20) = u64(frame.sp + 0xA4);
            u64(frame.sp + 0x28) = u64(frame.sp + 0xAC);
            f32(frame.sp + 0x1F0) = f32(frame.sp + 0xB4);
            return ret(call(f_001C33C8, 0x1D31BC, 0x48CBD4, frame.sp, 0, self, Num(f32(0x48CC04)), Num(f32(frame.sp + 0x1F0)), x0));
        }
    }
}
DECOMP_PORT(001D2F90, kDiffNoResult)

static void decomp_001D31E0(void) {
    Frame frame(0x1A0);
    const int32_t self = arg(0);
    int32_t i = 0;
    int32_t v7 = i32(0x3CE9D4);
    if (v7 > 0) {
        for (;;) {
            int32_t v21 = i * 0x48;
            if (i32(v21 + 0x48BD58) != 0) {
                call(f_0032FAB0, 0x1D3250, self, frame.sp, 0x3FF6E0);
                call(f_0032FAB0, 0x1D326C, self, frame.sp, 0x3FF6F8, v21 + 0x48BD90);
                uint64_t v54 = call_wide(f_003A3CC8, 0x1D3284, Num(f32(v21 + 0x48BD80)));
                call(f_0032FAB0, 0x1D3298, self, frame.sp, 0x3FF708, v54);
                uint64_t v71 = call_wide(f_003A3CC8, 0x1D32A8, Num(f32(v21 + 0x48BD84)));
                call(f_0032FAB0, 0x1D32BC, self, frame.sp, 0x3FF720, v71);
                uint64_t v88 = call_wide(f_003A3CC8, 0x1D32CC, Num(f32(v21 + 0x48BD88)));
                call(f_0032FAB0, 0x1D32E0, self, frame.sp, 0x3FF738, v88);
                uint64_t v106 = call_wide(f_003A3CC8, 0x1D32F4, Num(f32(v21 + 0x48BD5C)));
                call(f_0032FAB0, 0x1D3308, self, frame.sp, 0x3FF750, v106);
                uint64_t v124 = call_wide(f_003A3CC8, 0x1D331C, Num(f32(v21 + 0x48BD60)));
                call(f_0032FAB0, 0x1D3330, self, frame.sp, 0x3FF768, v124);
                uint64_t v142 = call_wide(f_003A3CC8, 0x1D3344, Num(f32(v21 + 0x48BD64)));
                call(f_0032FAB0, 0x1D3358, self, frame.sp, 0x3FF780, v142);
                uint64_t v160 = call_wide(f_003A3CC8, 0x1D336C, Num(f32(v21 + 0x48BD68)));
                call(f_0032FAB0, 0x1D3380, self, frame.sp, 0x3FF798, v160);
                uint64_t v178 = call_wide(f_003A3CC8, 0x1D3394, Num(f32(v21 + 0x48BD6C)));
                call(f_0032FAB0, 0x1D33A8, self, frame.sp, 0x3FF7B0, v178);
                uint64_t v196 = call_wide(f_003A3CC8, 0x1D33BC, Num(f32(v21 + 0x48BD70)));
                call(f_0032FAB0, 0x1D33D0, self, frame.sp, 0x3FF7C8, v196);
                uint64_t v214 = call_wide(f_003A3CC8, 0x1D33E4, Num(f32(v21 + 0x48BD74)));
                call(f_0032FAB0, 0x1D33F8, self, frame.sp, 0x3FF7E0, v214);
                uint64_t v232 = call_wide(f_003A3CC8, 0x1D340C, Num(f32(v21 + 0x48BD78)));
                call(f_0032FAB0, 0x1D3420, self, frame.sp, 0x3FF7F8, v232);
                uint64_t v250 = call_wide(f_003A3CC8, 0x1D3434, Num(f32(v21 + 0x48BD7C)));
                call(f_0032FAB0, 0x1D3448, self, frame.sp, 0x3FF810, v250);
                uint64_t v268 = call_wide(f_003A3CC8, 0x1D345C, Num(f32(v21 + 0x48BD8C)));
                call(f_0032FAB0, 0x1D3470, self, frame.sp, 0x3FF828, v268);
                call(f_0032FAB0, 0x1D3484, self, frame.sp, 0x3FEDF8);
            }
            ++i;
            v7 = i < i32(0x3CE9D4);
            if (v7 == 0) break;
        }
    }
    return ret(v7);
}
DECOMP_PORT(001D31E0, 0)

static void decomp_001D34C8(void) {
    Frame frame(0x40);
    int32_t v10 = 0x485A3C;
    for (;;) {
        call_at(i32(i32(v10 + 0x18) + 8), 0x1D350C, v10, 0);
        int32_t v20 = v10 != 0x4856D8;
        v10 -= 0x1C;
        if (v20 == 0) {
            int32_t v21 = 0x486658;
            int32_t v24 = v21;
            if (v21 != 0x48B478) {
                int32_t v25 = 0x48B414;
                for (;;) {
                    v21 = call(f_001D54C8, 0x1D354C, v25, 0);
                    int32_t v30 = v25 != v24;
                    v25 -= 0x64;
                    if (v30 == 0) break;
                }
            }
            return ret(v21);
        }
    }
}
DECOMP_PORT(001D34C8, 0)

static void decomp_001D3570(void) {
    Frame frame(0x70);
    call(f_00119290, 0x1D3598, 0x48D270);
    Num r17 = f32(0x3F0FF4);
    i32(0x48D268) = (int32_t)0xFFFF0000u;
    f32(0x48D260) = r17;
    f32(0x3CE9B8) = 1.4398968f;
    f32(0x48D264) = r17;
    call(f_001D53D8, 0x1D35E8, 0x48CCB4);
    call(f_001D51D0, 0x1D35F0, 0x48CCCC);
    call(f_001D53D8, 0x1D35F8, 0x48CE6C);
    call(f_001D51D0, 0x1D3600, 0x48CE84);
    call(f_001D53D8, 0x1D3608, 0x48D024);
    call(f_001D51D0, 0x1D3610, 0x48D03C);
    call(f_001D53D8, 0x1D3618, 0x48D1DC);
    call(f_001D51D0, 0x1D3620, 0x48D1F4);
    int32_t v60 = 0x2E;
    for (;;) {
        --v60;
        if (v60 == -1) {
            int32_t v64 = 2;
            for (;;) {
                --v64;
                if (v64 == -1) {
                    call(f_001D53D8, 0x1D367C, 0x48B66C);
                    call(f_001D51D0, 0x1D3684, 0x48B684);
                    call(f_001D53D8, 0x1D368C, 0x48B824);
                    call(f_001D51D0, 0x1D3694, 0x48B83C);
                    call(f_001D53D8, 0x1D369C, 0x48B9DC);
                    call(f_001D51D0, 0x1D36A4, 0x48B9F4);
                    call(f_001D53D8, 0x1D36AC, 0x48BB94);
                    call(f_001D51D0, 0x1D36B4, 0x48BBAC);
                    int32_t v104 = 2;
                    for (;;) {
                        --v104;
                        if (v104 == -1) {
                            int32_t v108 = 0xC6;
                            for (;;) {
                                --v108;
                                if (v108 == -1) {
                                    int32_t v112 = 0x1F;
                                    int32_t v113 = 0x485A58;
                                    for (;;) {
                                        v112 -= 0x10;
                                        call(f_001D48B0, 0x1D3714, v113);
                                        call(f_001D48B0, 0x1D371C, v113 + 0x60);
                                        call(f_001D48B0, 0x1D3724, v113 + 0xC0);
                                        call(f_001D48B0, 0x1D372C, v113 + 0x120);
                                        call(f_001D48B0, 0x1D3734, v113 + 0x180);
                                        call(f_001D48B0, 0x1D373C, v113 + 0x1E0);
                                        call(f_001D48B0, 0x1D3744, v113 + 0x240);
                                        call(f_001D48B0, 0x1D374C, v113 + 0x2A0);
                                        call(f_001D48B0, 0x1D3754, v113 + 0x300);
                                        call(f_001D48B0, 0x1D375C, v113 + 0x360);
                                        call(f_001D48B0, 0x1D3764, v113 + 0x3C0);
                                        call(f_001D48B0, 0x1D376C, v113 + 0x420);
                                        call(f_001D48B0, 0x1D3774, v113 + 0x480);
                                        call(f_001D48B0, 0x1D377C, v113 + 0x4E0);
                                        call(f_001D48B0, 0x1D3784, v113 + 0x540);
                                        call(f_001D48B0, 0x1D378C, v113 + 0x5A0);
                                        v113 += 0x600;
                                        if (v112 == -1) {
                                            int32_t v181 = 0x4856D8;
                                            int32_t v183 = 0x1F;
                                            for (;;) {
                                                i32(v181 + 0x18) = 0x3FF838;
                                                v183 -= 0x10;
                                                i32(v181) = 0;
                                                i32(v181 + 0x34) = 0x3FF838;
                                                i32(v181 + 0x1C) = 0;
                                                i32(v181 + 0x50) = 0x3FF838;
                                                i32(v181 + 0x38) = 0;
                                                i32(v181 + 0x6C) = 0x3FF838;
                                                i32(v181 + 0x54) = 0;
                                                i32(v181 + 0x88) = 0x3FF838;
                                                i32(v181 + 0x70) = 0;
                                                i32(v181 + 0xA4) = 0x3FF838;
                                                i32(v181 + 0x8C) = 0;
                                                i32(v181 + 0xC0) = 0x3FF838;
                                                i32(v181 + 0xA8) = 0;
                                                i32(v181 + 0xDC) = 0x3FF838;
                                                i32(v181 + 0xC4) = 0;
                                                i32(v181 + 0xF8) = 0x3FF838;
                                                i32(v181 + 0xE0) = 0;
                                                i32(v181 + 0x114) = 0x3FF838;
                                                i32(v181 + 0xFC) = 0;
                                                i32(v181 + 0x130) = 0x3FF838;
                                                i32(v181 + 0x118) = 0;
                                                i32(v181 + 0x14C) = 0x3FF838;
                                                i32(v181 + 0x134) = 0;
                                                i32(v181 + 0x168) = 0x3FF838;
                                                i32(v181 + 0x150) = 0;
                                                i32(v181 + 0x184) = 0x3FF838;
                                                i32(v181 + 0x16C) = 0;
                                                i32(v181 + 0x1A0) = 0x3FF838;
                                                i32(v181 + 0x188) = 0;
                                                i32(v181 + 0x1BC) = 0x3FF838;
                                                i32(v181 + 0x1A4) = 0;
                                                v181 += 0x1C0;
                                                if (v183 == -1) {
                                                    f32(0x4856D0) = 1.4398968f;
                                                    f32(0x4856CC) = 1.1693708f;
                                                    f32(0x4856C8) = 900.0f;
                                                    call(f_003A5FD0, 0x1D388C, frame.sp, 0, 0x20);
                                                    i32(frame.sp + 0x1C) = 1;
                                                    f32(frame.sp + 4) = 0.7f;
                                                    f32(frame.sp + 0x10) = 0.8f;
                                                    f32(frame.sp + 0x14) = 9.0f;
                                                    f32(frame.sp + 0x18) = 0.741765f;
                                                    uint64_t v220 = u64(frame.sp + 8);
                                                    uint64_t v221 = u64(frame.sp + 0x10);
                                                    u64(0x485668) = u64(frame.sp);
                                                    u64(0x485670) = v220;
                                                    u64(0x485678) = v221;
                                                    u64(0x485680) = u64(frame.sp + 0x18);
                                                    call(f_003A5FD0, 0x1D3924, frame.sp, 0, 0x20);
                                                    i32(frame.sp + 0x1C) = 1;
                                                    f32(frame.sp + 4) = -0.5f;
                                                    f32(frame.sp + 8) = -30.5f;
                                                    f32(frame.sp + 0x10) = 2.1f;
                                                    f32(frame.sp + 0x14) = 1.0f;
                                                    f32(frame.sp + 0x18) = 0.9599312f;
                                                    uint64_t v243 = u64(frame.sp + 8);
                                                    uint64_t v244 = u64(frame.sp + 0x10);
                                                    uint64_t v245 = u64(frame.sp + 0x18);
                                                    u64(0x485688) = u64(frame.sp);
                                                    u64(0x485690) = v243;
                                                    u64(0x485698) = v244;
                                                    u64(0x4856A0) = v245;
                                                    call(f_003A5FD0, 0x1D39BC, frame.sp, 0, 0x20);
                                                    f32(frame.sp) = 0.1f;
                                                    f32(frame.sp + 4) = 1.1f;
                                                    f32(frame.sp + 8) = -0.2f;
                                                    f32(frame.sp + 0xC) = -9.5f;
                                                    f32(frame.sp + 0x10) = 2.5f;
                                                    f32(frame.sp + 0x14) = 4.2f;
                                                    f32(frame.sp + 0x18) = 1.0471977f;
                                                    uint64_t v270 = u64(frame.sp + 8);
                                                    uint64_t v271 = u64(frame.sp + 0x10);
                                                    uint64_t v272 = u64(frame.sp + 0x18);
                                                    u64(0x4856A8) = u64(frame.sp);
                                                    u64(0x4856B0) = v270;
                                                    u64(0x4856B8) = v271;
                                                    u64(0x4856C0) = v272;
                                                    f32(0x485660) = 0.0001f;
                                                    return ret_f(0.0001f, 0x480000);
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
    }
}
DECOMP_PORT(001D3570, kDiffFloatRet)

static void decomp_001D3A98(void) {
    const int32_t self = arg(0);
    int32_t v5 = self * 0x50;
    if (i32(v5 + 0x48BC18) == 0) return ret_f(-1.0f, v5 + 0x48BC18);
    return ret_f((f32(kRaceClock) - f32(v5 + 0x48BC60)) / f32(v5 + 0x48BC5C), 0x3D0000);
}
DECOMP_PORT(001D3A98, kDiffFloatRet | kDiffNoResult)

static void decomp_001D3AE8(void) {
    return ret(i32(0x3CE9D4));
}
DECOMP_PORT(001D3AE8, 0)

static void decomp_001D3AF8(void) {
    const int32_t self = arg(0);
    return ret(self * 0x48 + 0x48BD90);
}
DECOMP_PORT(001D3AF8, 0)

static void decomp_001D3B10(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v24;
    if (self >= 0) {
        int32_t v5 = i32(0x3CE9D4);
        if (self < v5) {
            int32_t v11 = self * 0x48;
            i32(0x3CE9D4) = v5 - 1;
            call(f_003A5ECC, 0x1D3B60, v11 + 0x48BD58, v11 + 0x48BDA0, (v5 - 1 - self) * 0x48);
            v24 = 1;
            return ret(v24);
        }
    }
    v24 = 0;
    return ret(v24);
}
DECOMP_PORT(001D3B10, 0)

static void decomp_001D3B78(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    uint64_t v64;
    uint64_t v66;
    int32_t v68;
    int32_t v40;
    int32_t length;
    int32_t i;
    int32_t v16;
    int32_t v49;
    int32_t v28;
    uint64_t v62;
    uint64_t v63;
    i = 0;
    v16 = 0;
    if (i32(0x3CE9D4) > 0) {
        for (;;) {
            v28 = i * 0x48;
            if (i32(v28 + 0x48BD58) != 0) v16 = call(f_003A72D8, 0x1D3BF4, v28 + 0x48BD90, self) == 0 ? v28 + 0x48BD58 : v16;
            ++i;
            if (i >= i32(0x3CE9D4)) {
                v40 = self;
                if (v16 != 0) goto L1D3C58;
                break;
            }
        }
    }
    if ((uint32_t)i32(0x3CE9D4) < (uint32_t)0x2F) {
        length = call(f_003A78A0, 0x1D3C2C, self);
        v49 = i32(0x3CE9D4);
        if (length != 0) {
            i32(0x3CE9D4) = v49 + 1;
            v16 = v49 * 0x48 + 0x48BD58;
        }
    }
    v40 = self;
    if (v16 == 0) {
        v68 = 0;
        return ret(v68);
    }
L1D3C58:
    call(f_003A778C, 0x1D3C60, v16 + 0x38, v40);
    v62 = u64(b + 8);
    v63 = u64(b + 0x10);
    v64 = u64(b + 0x18);
    u64(v16 + 4) = u64(b);
    u64(v16 + 0xC) = v62;
    u64(v16 + 0x14) = v63;
    u64(v16 + 0x1C) = v64;
    v66 = u64(b + 0x28);
    u64(v16 + 0x24) = u64(b + 0x20);
    u64(v16 + 0x2C) = v66;
    i32(v16) = 1;
    v68 = 1;
    f32(v16 + 0x34) = x0;
    return ret(v68);
}
DECOMP_PORT(001D3B78, 0)

static void decomp_001D3D08(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(0x48D27C);
    uint64_t v3 = u64(v1 + 0xC);
    uint64_t v4 = u64(v1 + 0x14);
    uint64_t v5 = u64(v1 + 0x1C);
    u64(self) = u64(v1 + 4);
    u64(self + 8) = v3;
    u64(self + 0x10) = v4;
    u64(self + 0x18) = v5;
    uint64_t v8 = u64(v1 + 0x2C);
    u64(self + 0x20) = u64(v1 + 0x24);
    u64(self + 0x28) = v8;
    Num r10 = f32(i32(0x48D27C) + 0x34);
    f32(b) = r10;
    return ret_f(r10, v1);
}
DECOMP_PORT(001D3D08, kDiffFloatRet)

static void decomp_001D3D80(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(0x48BC18) != 0) call(f_001C39B0, 0x1D3DBC, 0x48CADC, 0x48CB0C, 0);
    uint64_t v21 = u64(0x48CAE4);
    uint64_t v22 = u64(0x48CAEC);
    u64(self) = u64(0x48CADC);
    u64(self + 8) = v21;
    u64(self + 0x10) = v22;
    uint64_t v24 = u64(0x48CAFC);
    uint64_t v25 = u64(0x48CB04);
    u64(self + 0x18) = u64(0x48CAF4);
    u64(self + 0x20) = v24;
    u64(self + 0x28) = v25;
    f32(b) = f32(0x48CB0C);
    return ret(0x48CADC);
}
DECOMP_PORT(001D3D80, kDiffNoResult)

static void decomp_001D3E50(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + 0x3CE938));
}
DECOMP_PORT(001D3E50, 0)

static void decomp_001D3E68(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v36;
    int32_t v43;
    int32_t v19 = 0;
    if (call(f_003A72D8, 0x1D3EA4, self, i32(0x3CE938)) != 0) {
        int32_t v20 = 1;
        int32_t v22 = 0x3CE93C;
        for (;;) {
            int32_t v24 = v20 + 1;
            if (v20 != 0xA) {
                v24 = v20 + 1;
                if (call(f_003A72D8, 0x1D3ED4, self, i32(v22)) == 0) {
                    v19 = v20;
                    break;
                }
            }
            if (v24 == 0xA) {
                v36 = v20 + 2;
            } else {
                v19 = v24;
                if (call(f_003A72D8, 0x1D3EF8, self, i32(v22 + 4)) == 0) break;
                v36 = v20 + 2;
            }
            if (v36 == 0xA) {
                v43 = v20 + 3;
            } else {
                v19 = v36;
                if (call(f_003A72D8, 0x1D3F18, self, i32(v22 + 8)) == 0) break;
                v43 = v20 + 3;
            }
            if (v43 == 0xA) {
                v20 += 4;
            } else {
                v20 += 4;
                if (call(f_003A72D8, 0x1D3F38, self, i32(v22 + 0xC)) == 0) {
                    v19 = v43;
                    break;
                }
            }
            v22 += 0x10;
            if (v20 >= 0x11) {
                v19 = 0xA;
                break;
            }
        }
    }
    return ret(v19);
}
DECOMP_PORT(001D3E68, 0)

static void decomp_001D3F78(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 0x1B8 + 0x48CB8C));
}
DECOMP_PORT(001D3F78, 0)

static void decomp_001D3F98(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 0x1B8 + 0x48CB9C));
}
DECOMP_PORT(001D3F98, 0)

static void decomp_001D4088(void) {
    const int32_t self = arg(0);
    uint64_t v4 = u64(self + 8);
    int32_t v5 = i32(self + 0x10);
    u64(0x48CD20) = u64(self);
    u64(0x48CD28) = v4;
    i32(0x48CD30) = v5;
    return ret(0x490000);
}
DECOMP_PORT(001D4088, 0)

static void decomp_001D40C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v5 = b * 0x1B8;
    uint64_t v11 = u64(self + 8);
    uint64_t v12 = u64(self + 0x10);
    uint64_t v13 = u64(self + 0x18);
    u64(v5 + 0x48CCEC) = u64(self);
    u64(v5 + 0x48CCF4) = v11;
    u64(v5 + 0x48CCFC) = v12;
    u64(v5 + 0x48CD04) = v13;
    uint64_t v15 = u64(self + 0x28);
    u64(v5 + 0x48CD0C) = u64(self + 0x20);
    u64(v5 + 0x48CD14) = v15;
    f32(v5 + 0x48CD1C) = x0;
    return ret(v5 + 0x48CCEC);
}
DECOMP_PORT(001D40C0, kDiffNoResult)

static void decomp_001D4140(void) {
    Frame frame(0x10);
    return ret(call(f_00213260, 0x1D4150));
}
DECOMP_PORT(001D4140, 0)

static void decomp_001D4160(void) {
    i32(0x3CE910) = 1;
    return ret(1);
}
DECOMP_PORT(001D4160, kDiffNoResult)

static void decomp_001D4178(void) {
    i32(0x3CE910) = -1;
    return ret(-1);
}
DECOMP_PORT(001D4178, kDiffNoResult)

static void decomp_001D4190(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(b * 0x1B8 + 0x48CBA0) = self;
    return ret(0x48CB80);
}
DECOMP_PORT(001D4190, kDiffNoResult)

static void decomp_001D41B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v7 = 0x48CB80;
    if (i32(0x3CE9C4) == 0) {
        v7 = 0x3D0000;
        i32(b * 0x1B8 + 0x48CB90) = self;
        i32(0x3CE9C0) = c;
    }
    return ret(v7);
}
DECOMP_PORT(001D41B0, kDiffNoResult)

static void decomp_001D41E8(void) {
    Frame frame(0x1F0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v16;
    int32_t v18;
    int32_t v19;
    int32_t v21;
    uint64_t v23;
    uint64_t v24;
    uint64_t v25;
    int32_t v26;
    uint64_t v28;
    uint64_t v29;
    uint64_t v30;
    uint64_t v31;
    uint64_t v32;
    Num r51;
    uint64_t v65;
    uint64_t v66;
    uint64_t v67;
    uint64_t v69;
    v16 = self * 0x1B8 + 0x48CB80;
    v18 = frame.sp;
    if ((v16 & 7) == 0) {
        v26 = v16 + 0x1A0;
        v21 = (uint32_t)b < (uint32_t)0x10;
        for (;;) {
            v28 = u64(v16 + 8);
            v29 = u64(v16 + 0x10);
            v24 = u64(v16 + 0x18);
            u64(v18) = u64(v16);
            u64(v18 + 8) = v28;
            u64(v18 + 0x10) = v29;
            u64(v18 + 0x18) = v24;
            v16 += 0x20;
            v18 += 0x20;
            if (v16 == v26) break;
        }
    } else {
        v19 = v16 + 0x1A0;
        v21 = (uint32_t)b < (uint32_t)0x10;
        for (;;) {
            v23 = u64(v16 + 8);
            v24 = u64(v16 + 0x10);
            v25 = u64(v16 + 0x18);
            u64(v18) = u64(v16);
            u64(v18 + 8) = v23;
            u64(v18 + 0x10) = v24;
            u64(v18 + 0x18) = v25;
            v16 += 0x20;
            v18 += 0x20;
            if (v16 == v19) break;
        }
    }
    v30 = u64(v16);
    v31 = u64(v16 + 8);
    v32 = u64(v16 + 0x10);
    u64(v18) = v30;
    u64(v18 + 8) = v31;
    u64(v18 + 0x10) = v32;
    i32(frame.sp) = 0x13;
    i32(frame.sp + 0x10C) = 1;
    i32(frame.sp + 0xC) = b;
    if (v21 != 0) {
        if (b == 0) {
            call(f_001C4318, 0x1D433C, frame.sp);
            r51 = f32(frame.sp + 0x84);
            goto L1D4378;
        }
        if (b == 1) {
            call(f_001C5158, 0x1D432C, frame.sp);
            r51 = f32(frame.sp + 0x84);
            goto L1D4378;
        }
        if (b == 2) {
            call(f_001C5160, 0x1D4360, frame.sp);
            r51 = f32(frame.sp + 0x84);
            goto L1D4378;
        }
        if (b == 4 || b == 5) {
            call(f_001C57F0, 0x1D4350, b, frame.sp);
            r51 = f32(frame.sp + 0x84);
            goto L1D4378;
        }
        if (b != 9 && b != 0xF) {
            if (b == 0x10) return ret(0x3FF850);
            if (b == 0x11) return ret(0x3FF850);
            if (b == 0x12) return ret(0x3FF850);
            if (b == 0x13) return ret(0x3FF850);
            if (b == 0x14) return ret(0x3FF850);
        } else {
            call(f_00331E48, 0x1D4374, 0x3FF550 /* "Physcam: get_camera_frame: Unsupported camera to live transi" */, b, v18, v21, v32, v24, v30, v31);
        }
    }
    r51 = f32(frame.sp + 0x84);
L1D4378:
    v65 = u64(frame.sp + 0x5C);
    v66 = u64(frame.sp + 0x64);
    v67 = u64(frame.sp + 0x6C);
    u64(c) = u64(frame.sp + 0x54);
    u64(c + 8) = v65;
    u64(c + 0x10) = v66;
    u64(c + 0x18) = v67;
    v69 = u64(frame.sp + 0x7C);
    u64(c + 0x20) = u64(frame.sp + 0x74);
    u64(c + 0x28) = v69;
    f32(d) = r51;
    return ret(v66);
}
DECOMP_PORT(001D41E8, kDiffNoResult)

static void decomp_001D43F0(void) {
    const int32_t self = arg(0);
    if ((uint32_t)(self - 9) >= (uint32_t)5) return ret(6);
    if (self == 0xA) return ret(1);
    if (self == 0xB) return ret(2);
    if (self == 0xC) return ret(3);
    if (self == 0xD) return ret(4);
    return ret(0);
}
DECOMP_PORT(001D43F0, 0)

static void decomp_001D4448(void) {
    Frame frame(0x90);
    call(f_0013A2B0, 0x1D4460, frame.sp, 0, 4);
    Num r13 = call_f(f_00138178, 0x1D4470, Num(-1.0f));
    call(f_0013A950, 0x1D4480, frame.sp + 0x70, frame.sp, r13);
    if (i32(frame.sp + 0x70) == 0) i32(frame.sp + 0x70) = i32(i32(frame.sp + 0x2C) + 0x20);
    call(f_001D0868, 0x1D44B4, 0x48CB20, i32(frame.sp + 0x70), Num(f32(frame.sp + 0x74)), Num(4.176f));
    return ret(call(f_0013BBD8, 0x1D44C0, frame.sp, 2));
}
DECOMP_PORT(001D4448, kDiffNoResult)

static void decomp_001D44D0(void) {
    Frame frame(0x80);
    call(f_0013A2B0, 0x1D44E8, frame.sp, 0, 4);
    call(f_001D0868, 0x1D450C, 0x48CB50, i32(i32(frame.sp + 0x2C) + 0x20), Num(0.0f), Num(2.088f));
    return ret(call(f_0013BBD8, 0x1D4518, frame.sp, 2));
}
DECOMP_PORT(001D44D0, kDiffNoResult)

static void decomp_001D4528(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v15;
    int32_t v7 = call(f_001D4B10, 0x1D4540, 0);
    if (self == 0) {
        v15 = i32(v7 + 0x120);
    } else if (i32(v7 + 0xC) == 9) {
        v15 = i32(v7 + 0x120);
    } else {
        v15 = call(f_001CF9C0, 0x1D4564, i32(v7 + 0x114), -1);
    }
    return ret(v15);
}
DECOMP_PORT(001D4528, 0)

static void decomp_001D4580(void) {
    Frame frame(0x30);
    int32_t v5 = call(f_00178DB0, 0x1D4598);
    int32_t v9 = i32(v5 + 8);
    int32_t v10 = call(f_00211150, 0x1D45A4);
    int32_t v15 = call(f_001CF6F8, 0x1D45B0, v5, i32(v10 + 0x14));
    i32(v5 + 8) = v9;
    return ret(v15);
}
DECOMP_PORT(001D4580, 0)

static void decomp_001D45C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v3 = i32(0x3CEBA0);
    int32_t v8 = self * 0x60;
    i32(0x3CEBA0) = v3 - 1;
    return ret(call(f_003A5ECC, 0x1D460C, v8 + 0x485A58, v8 + 0x485AB8, (v3 - 1 - self) * 0x60));
}
DECOMP_PORT(001D45C8, 0)

static void decomp_001D4618(void) {
    Frame frame(0x50);
    int32_t v19 = i32(0x3CEBA0) * 0x60 + 0x485A58;
    i32(v19) = 0;
    i32(v19 + 4) = 0;
    i32(v19 + 8) = 0;
    f32(v19 + 0xC) = 10.0f;
    call(f_003A5FD0, 0x1D4674, v19 + 0x10, 0, 8);
    int32_t v24 = i32(0x3CEBA0);
    i32(v19 + 0x5C) = 2;
    i32(v19 + 0x58) = 0;
    i32(0x3CEBA0) = v24 + 1;
    return ret(v24 * 0x60 + 0x485A58);
}
DECOMP_PORT(001D4618, 0)

static void decomp_001D46B8(void) {
    const int32_t self = arg(0);
    return ret(self * 0x60 + 0x485A58);
}
DECOMP_PORT(001D46B8, 0)

static void decomp_001D46D0(void) {
    return ret(i32(0x3CEBA0));
}
DECOMP_PORT(001D46D0, 0)

static void decomp_001D46E0(void) {
    Frame frame(0x30);
    int32_t v5 = call(f_00178DB0, 0x1D46F8);
    int32_t v9 = i32(v5 + 8);
    int32_t v10 = call(f_00211150, 0x1D4704);
    int32_t v15 = call(f_001CF6F8, 0x1D4710, v5, i32(v10 + 0x14));
    i32(v5 + 8) = v9;
    return ret(v15);
}
DECOMP_PORT(001D46E0, kDiffNoResult)

static void decomp_001D4728(void) {
    Frame frame(0x130);
    int32_t v42;
    if (call(f_00134D88, 0x1D475C) == 0) {
        v42 = 0;
    } else {
        call(f_003A7068, 0x1D4778, frame.sp, 0x3FF3E0 /* "%s/%s" */, 0x3FF3B0 /* "qcamera3.qrs" */, 0x3FF3C0 /* "qcamera3.val" */);
        call(f_0012E6D0, 0x1D4780);
        call(f_00132890, 0x1D4788, 0x3FF3B0 /* "qcamera3.qrs" */);
        call(f_001CFCD0, 0x1D4790, frame.sp);
        call(f_00132798, 0x1D4798, 0x3FF3B0 /* "qcamera3.qrs" */);
        call(f_0012E6E0, 0x1D47A0);
        v42 = 1;
    }
    return ret(v42);
}
DECOMP_PORT(001D4728, 0)

static void decomp_001D47C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4;
    int32_t v9;
    int32_t v3 = i32(self);
    if (i32(self + 4) == 0) {
        v4 = v3 + 4;
    } else {
        v4 = v3 + 0xC;
    }
    int32_t v8 = i32(b);
    if (i32(b + 4) == 0) {
        v9 = v8 + 4;
    } else {
        v9 = v8 + 0xC;
    }
    Num r12 = f32(v4) - f32(v9);
    return ret_f(r12, to_int(r12));
}
DECOMP_PORT(001D47C0, kDiffFloatRet)

static void decomp_001D4810(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self) = 0;
    int32_t v9 = call(f_003A5FD0, 0x1D4834, self + 4, 0, 0x10);
    i32(self + 0x14) = 0;
    return ret(v9);
}
DECOMP_PORT(001D4810, 0)

static void decomp_001D4848(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    call(f_0013A950, 0x1D4864, frame.sp, self, x0);
    Num r13 = f32(frame.sp + 4);
    int32_t v14 = i32(frame.sp);
    int32_t v15 = i32(v14 + 0x14);
    Num r16 = f32(v14);
    f32(b) = r16 + (f32(v15) - r16) * r13;
    Num r21 = f32(v14 + 4);
    Num r25 = (f32(v15 + 4) - r21) * r13;
    f32(b + 4) = r21 + r25;
    return ret_f(r25, v14);
}
DECOMP_PORT(001D4848, kDiffFloatRet)

static void decomp_001D48B0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self) = 0;
    i32(self + 4) = 0;
    i32(self + 8) = 0;
    f32(self + 0xC) = 10.0f;
    int32_t v11 = call(f_003A5FD0, 0x1D48E8, self + 0x10, 0, 8);
    i32(self + 0x58) = 0;
    i32(self + 0x5C) = 2;
    return ret(v11);
}
DECOMP_PORT(001D48B0, kDiffNoResult)

static void decomp_001D4908(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v23;
    int32_t i = 0;
    int32_t v6 = i32(self + 0x58);
    int32_t v7 = v6;
    if (v6 > 0) {
        int32_t v9 = i * 4;
        for (;;) {
            if (i32(self + v9 + 0x18) == b) {
                i32(self + 0x58) = v6 - 1;
                call(f_003A5ECC, 0x1D4964, self + v9 + 0x18, self + v9 + 0x1C, (v6 - 1 - i) * 4);
                v23 = 1;
                return ret(v23);
            }
            ++i;
            v6 = v7;
            v9 = i * 4;
            if (i >= v6) break;
        }
    }
    v23 = 0;
    return ret(v23);
}
DECOMP_PORT(001D4908, kDiffNoResult)

static void decomp_001D4990(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3;
    int32_t v5;
    int32_t v10;
    int32_t v1 = i32(self + 0x58);
    int32_t i = 0;
    if (v1 <= 0) {
        v3 = self + 0x18;
        v10 = v1 * 4;
    } else {
        v3 = self + 0x18;
        int32_t v4 = i * 4;
        for (;;) {
            v5 = v3 + v4;
            ++i;
            if (i32(v5) == b) return ret(v5);
            v4 = i * 4;
            if (i >= v1) {
                v10 = v1 * 4;
                break;
            }
        }
    }
    v5 = v3 + v10;
    i32(v5) = b;
    i32(self + 0x58) = v1 + 1;
    return ret(v5);
}
DECOMP_PORT(001D4990, 0)

static void decomp_001D49F0(void) {
    const int32_t self = arg(0);
    i32(self) = 0;
    i32(self + 4) = 0;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x10) = 0;
    i32(self + 0x18) = 0;
    i8(self + 0x20) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x30) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x3C) = 0;
    i32(self + 0x44) = 0;
    i32(self + 0x40) = 0;
    i32(self + 0x48) = 0;
    i32(self + 0x4C) = 0;
    i32(self + 0x50) = 0;
    Num r6 = f32(self + 0x4C);
    i32(self + 0x5C) = 0;
    f32(self + 0x54) = r6;
    i32(self + 0x1C) = 0;
    f32(self + 0x58) = r6;
    return ret(self + 0x48);
}
DECOMP_PORT(001D49F0, kDiffNoResult)

static void decomp_001D4A70(void) {
    const int32_t self = arg(0);
    int32_t v1 = 0;
    if (self == 4 || self == 6 || self == 5 || self == 0x15) v1 = 1;
    return ret(v1);
}
DECOMP_PORT(001D4A70, 0)

static void decomp_001D4AA8(void) {
    i32(0x3CEBEC) = i32(0x3CEBF0);
    return ret(0x3D0000);
}
DECOMP_PORT(001D4AA8, 0)

static void decomp_001D4AC0(void) {
    int32_t v2 = i32(0x3CEBEC);
    if (v2 != i32(0x3CEBF0)) {
        i32(0x3CEBEC) = v2 + 1;
        if (v2 + 1 >= 3) i32(0x3CEBEC) = 0;
    }
    int32_t v7 = i32(0x3CEBEC);
    i32(0x3CEBF0) = v7 + 1;
    int32_t v9 = v7 + 1 < 3;
    if (v9 == 0) i32(0x3CEBF0) = 0;
    return ret(v9);
}
DECOMP_PORT(001D4AC0, 0)

static void decomp_001D4B10(void) {
    const int32_t self = arg(0);
    return ret(self * 0x1B8 + 0x48CB80);
}
DECOMP_PORT(001D4B10, 0)

static void decomp_001D4B28(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r10 = f32(kRaceClock);
    int32_t v23 = call(f_001D4B10, 0x1D4B70, 0);
    int32_t v24 = i32(v23 + 0x114);
    if (v24 == self && f32(v23 + 0x128) * (1.0f - (r10 - f32(v23 + 0x12C)) * 0.6666667f) < x0) {
        f32(v23 + 0x128) = x0;
    } else {
        v23 = call(f_001D4B10, 0x1D4BB0, 1);
        v24 = i32(v23 + 0x114);
        if (v24 == self && f32(v23 + 0x128) * (1.0f - (r10 - f32(v23 + 0x12C)) * 0.6666667f) < x0) {
            f32(v23 + 0x128) = x0;
        } else {
            v23 = call(f_001D4B10, 0x1D4BF0, 2);
            v24 = i32(v23 + 0x114);
            if (v24 == self && f32(v23 + 0x128) * (1.0f - (r10 - f32(v23 + 0x12C)) * 0.6666667f) < x0) {
                f32(v23 + 0x128) = x0;
            } else {
                v23 = call(f_001D4B10, 0x1D4C30, 3);
                v24 = i32(v23 + 0x114);
                if (v24 != self || !(f32(v23 + 0x128) * (1.0f - (r10 - f32(v23 + 0x12C)) * 0.6666667f) < x0)) return ret(v24);
                f32(v23 + 0x128) = x0;
            }
        }
    }
    f32(v23 + 0x12C) = r10;
    return ret(v24);
}
DECOMP_PORT(001D4B28, kDiffNoResult)

static void decomp_001D4C90(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_001D4B10, 0x1D4CA0, self));
}
DECOMP_PORT(001D4C90, 0)

static void decomp_001D4CB0(void) {
    Frame frame(0x20);
    int32_t v19;
    int32_t v5 = i32(0x48D28C);
    if ((uint32_t)v5 >= (uint32_t)0xC8) {
        v19 = 0;
    } else {
        call(f_001D49F0, 0x1D4CE4, v5 * 0x64 + 0x486658);
        v19 = 1;
        i32(0x48D28C) = i32(0x48D28C) + 1;
    }
    return ret(v19);
}
DECOMP_PORT(001D4CB0, 0)

static void decomp_001D4D10(void) {
    const int32_t self = arg(0);
    return ret(self * 0x64 + 0x486658);
}
DECOMP_PORT(001D4D10, 0)

static void decomp_001D4D28(void) {
    return ret(i32(0x48D28C));
}
DECOMP_PORT(001D4D28, 0)

static void decomp_001D4D38(void) {
    int32_t v1 = i32(0x3CEB9C);
    i32(0x3CEB9C) = v1 + 1;
    return ret(v1);
}
DECOMP_PORT(001D4D38, 0)

static void decomp_001D4D50(void) {
    return ret(i32(0x3CEB9C));
}
DECOMP_PORT(001D4D50, 0)

static void decomp_001D4D60(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = call(f_001D4B10, 0x1D4D74, self);
    i32(v7 + 0x18) = b;
    return ret(v7);
}
DECOMP_PORT(001D4D60, 0)

static void decomp_001D4D88(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = call(f_001D4B10, 0x1D4D98, self);
    return ret_f(f32(v4 + 0x84), v4);
}
DECOMP_PORT(001D4D88, kDiffFloatRet | kDiffNoResult)

static void decomp_001D4DA8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_001D4B10, 0x1D4DB8, self) + 0x54);
}
DECOMP_PORT(001D4DA8, 0)

static void decomp_001D4DC8(void) {
    Frame frame(0x10);
    int32_t v28;
    int32_t v5 = call(f_001D43F0, 0x1D4DE0, i32(0x48CB8C));
    if (v5 == 6) {
        v28 = 0;
    } else if (v5 == 0) {
        v28 = 0;
    } else {
        int32_t v19 = v5 * 0x14 + 0x3CF0D0;
        v28 = i32((i32(v19 + 0xC) + i32(v19 + 4)) * 0x2C + 0x3CE9E0) == 0;
    }
    return ret(v28);
}
DECOMP_PORT(001D4DC8, 0)

static void decomp_001D4E48(void) {
    Frame frame(0x10);
    int32_t v29;
    int32_t v5 = call(f_001D43F0, 0x1D4E60, i32(0x48CB8C));
    if (v5 == 6) {
        v29 = 0;
    } else if (v5 == 0) {
        v29 = 0;
    } else {
        int32_t v19 = v5 * 0x14 + 0x3CF0D0;
        v29 = i32((i32(v19 + 0xC) + i32(v19 + 4)) * 0x2C + 0x3CE9E0) == 2;
    }
    return ret(v29);
}
DECOMP_PORT(001D4E48, 0)

static void decomp_001D4EC8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v2 = 1;
    if (self != 1) {
        int32_t v7 = call(f_001D43F0, 0x1D4EE4, i32(0x48CB8C));
        if (v7 == 6) {
            v2 = 0;
        } else if (v7 == 0) {
            v2 = 0;
        } else {
            int32_t v21 = v7 * 0x14 + 0x3CF0D0;
            v2 = i32((i32(v21 + 0xC) + i32(v21 + 4)) * 0x2C + 0x3CEA08);
        }
    }
    return ret(v2);
}
DECOMP_PORT(001D4EC8, 0)

static void decomp_001D4F48(void) {
    Frame frame(0x10);
    int32_t v27;
    int32_t v5 = call(f_001D43F0, 0x1D4F60, i32(0x48CB8C));
    if (v5 == 6) {
        v27 = 0;
    } else if (v5 == 0) {
        v27 = 0;
    } else {
        int32_t v19 = v5 * 0x14 + 0x3CF0D0;
        v27 = i32((i32(v19 + 0xC) + i32(v19 + 4)) * 0x2C + 0x3CEA04);
    }
    return ret(v27);
}
DECOMP_PORT(001D4F48, 0)

static void decomp_001D4FC0(void) {
    Frame frame(0x20);
    call(f_00212778, 0x1D4FDC, 0x48CD34);
    call(f_00212778, 0x1D4FE4, 0x48CEEC);
    call(f_00212778, 0x1D4FEC, 0x48D0A4);
    return ret(call(f_00212778, 0x1D4FF4, 0x48D25C));
}
DECOMP_PORT(001D4FC0, kDiffNoResult)

static void decomp_001D5008(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    Num r1 = f32(c);
    Num r7 = f32(e + 4);
    Num r8 = r1 - f32(e);
    Num r9 = f32(e + 8);
    Num r10 = f32(c + 4);
    Num r11 = f32(c + 8);
    f32(frame.sp) = r8;
    Num r12 = r10 - r7;
    Num r13 = r11 - r9;
    Num r14 = f32(0x3CEBB8);
    Num r19 = f32(d);
    f32(frame.sp + 4) = r12;
    f32(frame.sp + 8) = r13;
    Num r24 = (sqrt(r8 * r8 + r12 * r12 + r13 * r13) - r14) * f32(self + 0xC);
    f32(b) = r1 + r19 * r24;
    f32(b + 4) = f32(c + 4) + f32(d + 4) * r24;
    Num r34 = f32(d + 8) * r24;
    f32(b + 8) = f32(c + 8) + r34;
    return ret_f(r34, 0x3D0000);
}
DECOMP_PORT(001D5008, kDiffFloatRet)

static void decomp_001D50A0(void) {
    int32_t v5 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    Num r36;
    if (d != 0) {
        v5 = 0x3D0000;
        Num r7 = f32(0x3CEBB0);
        Num r8 = f32(0x3CEBB4);
        i32(self) = b;
        i32(self + 4) = 0;
        f32(self + 8) = min(r8, r7 * x0);
    }
    if (c != 0) {
        i32(self) = b;
        return ret(v5);
    }
    int32_t v17 = b - i32(self);
    Num r19 = to_float(i32(0x3CEBA8));
    int32_t v20 = i32(self + 4) + v17;
    Num r21 = f32(0x3CEBAC);
    i32(self) = b;
    Num r34 = max(0.0f, min((to_float(v20) - r19) / (to_float(bits_of(r21)) - r19), 1.0f));
    i32(self + 4) = v20;
    if (!(r34 < -1.0f)) {
        r36 = 1.0f;
        if (!(1.0f < r34)) {
            Num r39 = r34 * r34;
            if (!(0.0f < r34)) {
                r36 = r39 * (r34 * -2.0f) - r34 * (r34 * 3.0f);
            } else {
                r36 = r39 * (r34 * -2.0f) + r34 * (r34 * 3.0f);
            }
        }
    } else {
        r36 = -1.0f;
    }
    f32(self + 0xC) = r36;
    return ret(v17);
}
DECOMP_PORT(001D50A0, 0)

static void decomp_001D51D0(void) {
    const int32_t self = arg(0);
    Num r3 = f32(0x3CEBB4);
    f32(self + 0xC) = 1.0f;
    f32(self + 8) = r3;
    i32(self + 4) = 0;
    i32(self) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(001D51D0, kDiffNoResult)

static void decomp_001D51F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_001D51D0, 0x1D520C, self);
    return ret(self);
}
DECOMP_PORT(001D51F8, 0)

static void decomp_001D5220(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    // reads register 2 on entry: v27
    Num r1 = f32(d + 8);
    Num r4 = f32(d + 4);
    Num r5 = f32(d);
    Num r10 = f32(self + 0x10);
    Num r13 = f32(c);
    Num r14 = r5 * r10;
    Num r15 = f32(self + 0x14);
    Num r16 = r1 * r10;
    f32(frame.sp) = r14;
    f32(frame.sp + 8) = r16;
    f32(b) = r13 + r14;
    Num r21 = r4 * r10 + r15 * sqrt(r5 * r5 + r4 * r4 + r1 * r1);
    Num r22 = f32(c + 4);
    f32(frame.sp + 4) = r21;
    f32(b + 4) = r22 + r21;
    Num r25 = f32(c + 8) + r16;
    f32(b + 8) = r25;
    return ret_f(r25);
}
DECOMP_PORT(001D5220, kDiffFloatRet)

static void decomp_001D5298(void) {
    Frame frame(0x90);
    int32_t v74;
    int32_t v5 = 0x3CEC18;
    Num r21 = f32(0x3CEBD8);
    for (;;) {
        int32_t v23 = v5 + 0xC;
        Num chance = call_f(f_0012F3C8, 0x1D5300, 6, Num(-r21), r21);
        Num r28 = f32(0x3CEBDC);
        f32(v5) = chance * 0.017453294f;
        Num chance2 = call_f(f_0012F3C8, 0x1D5318, 6, Num(-r28), r28);
        int32_t v36 = i32(0x3CEBE0);
        int32_t v37 = i32(0x3CEBE4);
        f32(v5 + 4) = chance2 * 0.017453294f;
        int32_t v39 = call(f_0012F470, 0x1D5330, 6, v36, v37);
        int32_t v45 = call(f_0012F470, 0x1D5340, 6, v39, i32(0x3CEBE4));
        Num r48 = f32(0x3CEBD8);
        i32(v5 + 8) = v45;
        Num chance3 = call_f(f_0012F3C8, 0x1D5354, 6, Num(-r48), r48);
        Num r54 = f32(0x3CEBDC);
        f32(v5 + 0xC) = chance3 * 0.017453294f;
        v5 += 0x18;
        Num chance4 = call_f(f_0012F3C8, 0x1D5370, 6, Num(-r54), r54);
        int32_t v62 = i32(0x3CEBE0);
        int32_t v63 = i32(0x3CEBE4);
        f32(v23 + 4) = chance4 * 0.017453294f;
        int32_t v65 = call(f_0012F470, 0x1D5388, 6, v62, v63);
        i32(v23 + 8) = call(f_0012F470, 0x1D5398, 6, v65, i32(0x3CEBE4));
        v74 = v5 < 0x3CF0C8;
        r21 = f32(0x3CEBD8);
        if (v74 == 0) return ret(v74);
    }
}
DECOMP_PORT(001D5298, 0)

static void decomp_001D53D8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    i32(self + 8) = 0;
    f32(self + 0xC) = 0.0f;
    i32(self) = 0;
    f32(self + 0x14) = 0.0f;
    f32(self + 0x10) = 0.0f;
    i32(self + 4) = 0;
    return;
}
DECOMP_PORT(001D53D8, kDiffNoResult)

static void decomp_001D53F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_001D53D8, 0x1D540C, self);
    return ret(self);
}
DECOMP_PORT(001D53F8, 0)

static void decomp_001D54C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v6
    if ((b & 1) == 0) return;
    return tail(f_0012DC30, self);
}
DECOMP_PORT(001D54C8, 0)

static void decomp_001D54E8(void) {
    return ret(0x3CEC14);
}
DECOMP_PORT(001D54E8, 0)

static void decomp_001D54F8(void) {
    const int32_t self = arg(0);
    return ret(self + 0x10);
}
DECOMP_PORT(001D54F8, 0)

static void decomp_001D5500(void) {
    const int32_t self = arg(0);
    return ret(self + 0xC);
}
DECOMP_PORT(001D5500, 0)

static void decomp_001D5508(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x14));
}
DECOMP_PORT(001D5508, 0)

static void decomp_001D5510(void) {
    const int32_t self = arg(0);
    return ret(self + 8);
}
DECOMP_PORT(001D5510, 0)

static void decomp_001D5518(void) {
    const int32_t self = arg(0);
    return ret(self + 4);
}
DECOMP_PORT(001D5518, 0)

static void decomp_001D5520(void) {
    const int32_t self = arg(0);
    return ret(i32(self));
}
DECOMP_PORT(001D5520, 0)

static void decomp_001D5528(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self) = b;
    return;
}
DECOMP_PORT(001D5528, 0)

static void decomp_001D5530(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x18) = 0x3FF838;
    if ((b & 1) == 0) return ret(0x3FF838);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(001D5530, 0)

static void decomp_001D5558(void) {
    const int32_t self = arg(0);
    i32(self) = 0;
    i32(self + 0x18) = 0x3FF838;
    return ret(self);
}
DECOMP_PORT(001D5558, 0)

static void decomp_001D5570(void) {
    const int32_t self = arg(0);
    i32(0x3CEC10) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(001D5570, 0)

static void decomp_001D5580(void) {
    return ret(i32(0x3CEC10));
}
DECOMP_PORT(001D5580, 0)

static void decomp_001D5AA0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1D5AB4, 0x48D2A8);
    Num r10 = f32(0x3F0FF4);
    f32(0x48D29C) = r10;
    i32(0x48D298) = (int32_t)0xFFFF0000u;
    i32(0x48D2A4) = (int32_t)0xFFFF0000u;
    f32(0x48D2A0) = r10;
    return ret_f(r10, 0x490000);
}
DECOMP_PORT(001D5AA0, kDiffFloatRet)

static void decomp_001D5C08(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v22;
    int32_t v40;
    int32_t v6 = u8(self);
    if ((uint32_t)v6 >= (uint32_t)6) {
        call(f_00331DF0, 0x1D5D1C, 0x3FF940 /* "pgfx_handler: Unrecognized event type %d" */, v6);
        v22 = 0;
    } else {
        if (v6 == 1) {
            call(f_00207B00, 0x1D5C74, self + 4, self + 0x10, i32(self + 0x20), i32(self + 0x24), Num(f32(self + 0x1C)));
            v22 = 0x28;
        } else {
            if (v6 == 2) {
                call(f_00207A58, 0x1D5C8C, self + 4, Num(f32(self + 0x10)));
                v22 = 0x18;
            } else {
                if (v6 == 3) {
                    int32_t v36 = call(f_0034DB80, 0x1D5CA0, self + 4, frame.sp);
                    Num r39 = f32(frame.sp);
                    if (v36 == 0) {
                        v40 = self + 0x10;
                    } else {
                        v40 = self + 0x10;
                        call(f_0011C148, 0x1D5CC8, to_int(r39), to_int(f32(frame.sp + 4)), v40);
                    }
                    v22 = call(f_003A78A0, 0x1D5CDC, v40) + 0x11;
                } else if (v6 == 4) {
                    call(f_00207CD0, 0x1D5CF4, self + 4, i32(self + 0x14), Num(f32(self + 0x10)));
                    v22 = 0x18;
                } else if (v6 == 5) {
                    call(f_002080A8, 0x1D5D08, self + 4, Num(f32(self + 0x34)));
                    v22 = 0x38;
                } else {
                    call(f_00207660, 0x1D5C54, self + 4, self + 0x10, i32(self + 0x20), Num(f32(self + 0x1C)));
                    v22 = 0x24;
                }
            }
        }
    }
    return ret(v22);
}
DECOMP_PORT(001D5C08, 0)

static void decomp_001D5D30(void) {
    return tail(f_0021CD90, 0x1D5C08, 4);
}
DECOMP_PORT(001D5D30, kDiffNoResult)

static void decomp_001D5D40(void) {
    return tail(f_0021CAF8, 0x1D5C08);
}
DECOMP_PORT(001D5D40, kDiffNoResult)

static void decomp_001D5D50(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1D5D64, 0x48D2C8);
    i32(0x48D2C0) = (int32_t)0xFFFF0000u;
    return ret((int32_t)0xFFFF0000u);
}
DECOMP_PORT(001D5D50, 0)

static void decomp_001D5D80(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    Num r10 = f32(b + 8);
    Num r12 = f32(b);
    Num r13 = f32(b + 4);
    Num r14 = f32(self);
    Num r16 = f32(self + 4);
    Num r17 = f32(self + 8);
    i8(frame.sp + 0x10) = 1;
    f32(frame.sp) = r12 + r14;
    f32(frame.sp + 4) = r13 + r16;
    f32(frame.sp + 8) = r10 + r17;
    int32_t v22 = i32(self + 8);
    u64(frame.sp + 0x14) = u64(self);
    i32(frame.sp + 0x1C) = v22;
    u64(frame.sp + 0x20) = u64(frame.sp);
    i32(frame.sp + 0x28) = i32(frame.sp + 8);
    f32(frame.sp + 0x2C) = x0;
    i32(frame.sp + 0x34) = c;
    i32(frame.sp + 0x30) = c;
    return ret(call(f_00177368, 0x1D5E14, 4, frame.sp + 0x10, 0x28));
}
DECOMP_PORT(001D5D80, 0)

static void decomp_001D5E20(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    i8(frame.sp) = 5;
    uint64_t v8 = u64(self + 8);
    uint64_t v9 = u64(self + 0x10);
    uint64_t v10 = u64(self + 0x18);
    u64(frame.sp + 4) = u64(self);
    u64(frame.sp + 0xC) = v8;
    u64(frame.sp + 0x14) = v9;
    u64(frame.sp + 0x1C) = v10;
    uint64_t v12 = u64(self + 0x28);
    u64(frame.sp + 0x24) = u64(self + 0x20);
    u64(frame.sp + 0x2C) = v12;
    f32(frame.sp + 0x34) = x0;
    return ret(call(f_00177368, 0x1D5EA8, 4, frame.sp, 0x38));
}
DECOMP_PORT(001D5E20, 0)

static void decomp_001D5EB8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    i32(frame.sp) = 0;
    f32(frame.sp + 4) = 1.0f;
    i32(frame.sp + 8) = 0;
    i8(frame.sp + 0x10) = 0;
    int32_t v8 = i32(self + 8);
    u64(frame.sp + 0x14) = u64(self);
    i32(frame.sp + 0x1C) = v8;
    u64(frame.sp + 0x20) = u64(frame.sp);
    i32(frame.sp + 0x28) = i32(frame.sp + 8);
    i32(frame.sp + 0x30) = b;
    f32(frame.sp + 0x2C) = x0;
    return ret(call(f_00177368, 0x1D5F20, 4, frame.sp + 0x10, 0x24));
}
DECOMP_PORT(001D5EB8, 0)

static void decomp_001D5F30(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(frame.sp + 0x100) = frame.sp;
    i8(frame.sp) = 3;
    int32_t v6 = i32(frame.sp + 0x100);
    int32_t v9 = i32(self + 8);
    u64(v6 + 4) = u64(self);
    i32(v6 + 0xC) = v9;
    call(f_003A778C, 0x1D5F74, i32(frame.sp + 0x100) + 0x10, b);
    int32_t length = call(f_003A78A0, 0x1D5F84, i32(frame.sp + 0x100) + 0x10);
    return ret(call(f_00177368, 0x1D5F94, 4, frame.sp + 0x100, length + 0x11));
}
DECOMP_PORT(001D5F30, 0)

static void decomp_001D5FA8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    i8(frame.sp) = 0;
    int32_t v5 = i32(self + 8);
    u64(frame.sp + 4) = u64(self);
    i32(frame.sp + 0xC) = v5;
    int32_t v8 = i32(b + 8);
    u64(frame.sp + 0x10) = u64(b);
    i32(frame.sp + 0x18) = v8;
    i32(frame.sp + 0x20) = c;
    f32(frame.sp + 0x1C) = x0;
    return ret(call(f_00177368, 0x1D5FFC, 4, frame.sp, 0x24));
}
DECOMP_PORT(001D5FA8, 0)

static void decomp_0020E198(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0020E198, 0)

static void decomp_0020E1A0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x20E1B4, 0x4951B8));
}
DECOMP_PORT(0020E1A0, 0)

static void decomp_0020E1C0(void) {
    return ret(8);
}
DECOMP_PORT(0020E1C0, 0)

static void decomp_0020E1C8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1C));
}
DECOMP_PORT(0020E1C8, 0)

static void decomp_0020E1D0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x3C));
}
DECOMP_PORT(0020E1D0, kDiffFloatRet)

static void decomp_0020E1D8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x14);
    if (v1 == 0) return ret(0);
    int32_t v5 = 0;
    if (i32(self + 0x1C) >= i32(v1) && f32(v1 + 0xC) <= f32(self + 0x3C)) v5 = 1;
    return ret(v5);
}
DECOMP_PORT(0020E1D8, 0)

static void decomp_0020E220(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0xC) = b;
    return;
}
DECOMP_PORT(0020E220, kDiffNoResult)

static void decomp_0020E228(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0xC));
}
DECOMP_PORT(0020E228, kDiffFloatRet)

static void decomp_0020E230(void) {
    Frame frame(0x20);
    call(f_00131B10, 0x20E24C, i32(0x4951C0));
    call(f_00131B10, 0x20E254, i32(0x4951C4));
    call(f_00131B10, 0x20E25C, i32(0x4951C8));
    call(f_00131B10, 0x20E264, i32(0x4951CC));
    call(f_00131B10, 0x20E26C, i32(0x4951D0));
    call(f_00131B10, 0x20E274, i32(0x4951D4));
    call(f_00131B10, 0x20E27C, i32(0x4951D8));
    return ret(call(f_00131B10, 0x20E284, i32(0x4951DC)));
}
DECOMP_PORT(0020E230, kDiffNoResult)

static void decomp_0020E298(void) {
    Frame frame(0x50);
    i32(0x4951C0) = call(f_00132208, 0x20E2C8, 0x4000);
    i32(0x4951E0) = 0;
    i32(0x4951C4) = call(f_00132208, 0x20E2D8, 0x4000);
    i32(0x4951E4) = 0;
    i32(0x4951C8) = call(f_00132208, 0x20E2E8, 0x4000);
    i32(0x4951E8) = 0;
    i32(0x4951CC) = call(f_00132208, 0x20E2F8, 0x4000);
    i32(0x4951EC) = 0;
    i32(0x4951D0) = call(f_00132208, 0x20E308, 0x4000);
    i32(0x4951F0) = 0;
    i32(0x4951D4) = call(f_00132208, 0x20E318, 0x4000);
    i32(0x4951F4) = 0;
    i32(0x4951D8) = call(f_00132208, 0x20E328, 0x4000);
    i32(0x4951F8) = 0;
    int32_t v40 = call(f_00132208, 0x20E338, 0x4000);
    i32(0x4951DC) = v40;
    i32(0x4951FC) = 0;
    return ret(v40);
}
DECOMP_PORT(0020E298, kDiffNoResult)

static void decomp_0020E360(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v73;
    int32_t v74;
    i32(0x3D1A84) = -2;
    call(f_00331E48, 0x20E3A8, 0x406170 /* "world: clear static textures (8)" */);
    call(f_003552B0, 0x20E3B0, 8);
    if (i32(setup_fix(self + 0x99C)) != 2) {
        call(f_0034FB58, 0x20E3E0, (int32_t)0xFF8080FFu);
    } else {
        call(f_0034FB58, 0x20E3CC, (int32_t)0xFF000014u);
    }
    call(f_0011F378, 0x20E3F4, 0x406198 /* "foo" */, Num(500.0f));
    call(f_0021DF40, 0x20E3FC);
    int32_t v48 = call(f_00125388, 0x20E404, i32(setup_fix(self + 0x9D0)));
    call(f_001515B8, 0x20E40C, v48);
    int32_t v57 = 0x9B000;
    i32(0x495C88) = -1;
    i32(0x495C48) = 0;
    int32_t v64 = self;
    i32(0x495C70) = 0;
    i32(0x495C9C) = 0;
    i32(0x495CA0) = 0;
    if (((self | 0x9B000) & 7) == 0) {
        v73 = setup_fix(self + 0x990);
        v74 = self + 0xC;
        for (;;) {
            uint64_t v81 = u64(v64 + 8);
            uint64_t v82 = u64(v64 + 0x10);
            uint64_t v83 = u64(v64 + 0x18);
            u64(v57) = u64(v64);
            u64(v57 + 8) = v81;
            u64(v57 + 0x10) = v82;
            u64(v57 + 0x18) = v83;
            v64 += 0x20;
            v57 += 0x20;
            if (v64 == setup_fix(self + 0x9C0)) break;
        }
    } else {
        v73 = setup_fix(self + 0x990);
        v74 = self + 0xC;
        for (;;) {
            uint64_t v76 = u64(v64 + 8);
            uint64_t v77 = u64(v64 + 0x10);
            uint64_t v78 = u64(v64 + 0x18);
            u64(v57) = u64(v64);
            u64(v57 + 8) = v76;
            u64(v57 + 0x10) = v77;
            u64(v57 + 0x18) = v78;
            v64 += 0x20;
            v57 += 0x20;
            if (v64 == setup_fix(self + 0x9C0)) break;
        }
    }
    uint64_t v85 = u64(v64 + 8);
    uint64_t v86 = u64(v64 + 0x10);
    u64(v57) = u64(v64);
    u64(v57 + 8) = v85;
    u64(v57 + 0x10) = v86;
    call(f_003A5FD0, 0x20E568, 0x495C50, 0, 0x10);
    i32(frame.sp) = 0;
    call(f_00137838, 0x20E57C, 1, 0x4061A0 /* "effect_level" */, frame.sp);
    i32(0x495C84) = 0;
    i32(0x495C7C) = 0;
    i32(0x495C78) = 0;
    i32(0x495C80) = 0;
    call(f_0020EC00, 0x20E59C);
    i32(0x495C8C) = 1;
    call(f_002127B0, 0x20E5B0);
    i32(0x495CB4) = call(f_0012E7D0, 0x20E5BC, 0x12C0, 0x4061B0 /* "world:objects[]" */);
    i32(0x495CB8) = call(f_0012E7D0, 0x20E5D4, 0x12C0, 0x4061C0 /* "world:wobjects[]" */);
    i32(0x495C60) = 1;
    i32(0x495CB0) = 0;
    i32(0x495CAC) = 0;
    i32(0x495CA4) = 0;
    call(f_0011F378, 0x20E608, 0x4061D8 /* "bar" */, Num(200.0f));
    call(f_0021CAE0, 0x20E610);
    call(f_00175220, 0x20E61C, v73, v74);
    call(f_0013AD10, 0x20E624);
    if (i32(0x495C90) == 0) call(f_00118348, 0x20E638, self);
    call(f_002E7000, 0x20E640, self);
    call(f_00228238, 0x20E648);
    call(f_00230DC8, 0x20E650, self);
    call(f_00212808, 0x20E658, v73);
    call(f_0021F1E8, 0x20E660);
    call(f_002375C0, 0x20E668);
    call(f_002134A0, 0x20E670);
    call(f_001B0018, 0x20E678, self);
    call(f_00226718, 0x20E680);
    call(f_001D99A8, 0x20E688, self);
    call(f_0022D4A8, 0x20E690, self);
    call(f_00137BB8, 0x20E698, self);
    call(f_0011F378, 0x20E6AC, 0x4061E0 /* "load track" */, Num(500.0f));
    call(f_00210DC8, 0x20E6B4, self);
    call(f_002100C0, 0x20E6BC, self);
    call(f_0022DBB8, 0x20E6C4, self);
    call(f_002E7090, 0x20E6CC, self);
    call(f_00175470, 0x20E6D4);
    call(f_0021C370, 0x20E6DC);
    call(f_0034B818, 0x20E6E4);
    call(f_00211518, 0x20E6EC);
    call(f_0011F378, 0x20E700, 0x4061F0 /* "Textures" */, Num(1000.0f));
    if (i32(setup_fix(self + 0x9D4)) != 0) call(f_0020EBA0, 0x20E714, self);
    i32(0x495C6C) = 0;
    i32(0x495C68) = 0;
    call(f_00226760, 0x20E728);
    call(f_00212978, 0x20E730);
    call(f_0011F538, 0x20E740, 0x406200 /* "-WorldBeginCommon" */);
    int32_t v267 = call(f_00354E08, 0x20E754, 0x406218 /* "damage.tex" */, 0);
    i32(0x3D1A7C) = v267;
    if (v267 != -1) call(f_00350C38, 0x20E768, v267);
    return ret(call(f_00119280, 0x20E770));
}
DECOMP_PORT(0020E360, kDiffNoResult)

static void decomp_0020E7A0(void) {
    const int32_t self = arg(0);
    i32(0x495C90) = 1;
    return tail(f_0020E360, self);
}
DECOMP_PORT(0020E7A0, kDiffNoResult)

static void decomp_0020E7B0(void) {
    const int32_t self = arg(0);
    i32(0x495C90) = 0;
    return tail(f_0020E360, self);
}
DECOMP_PORT(0020E7B0, kDiffNoResult)

static void decomp_0020E7C0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v103;
    i32(frame.sp) = self;
    call(f_0033ECC0, 0x20E800, Num(0.0f));
    int32_t v19 = i32(0x3D1A7C);
    if ((uint32_t)(v19 + 2) >= (uint32_t)2) {
        call(f_00354D08, 0x20E81C, v19);
        call(f_00350C38, 0x20E824, -2);
        i32(0x3D1A7C) = -2;
    }
    call(f_0011F1E8, 0x20E854, 0x406228 /* "WorldEndCommon" */, 1, 1, Num(8500.0f));
    i32(0x3D1A84) = -2;
    int32_t i = 0;
    call(f_00212980, 0x20E86C);
    call(f_0011F378, 0x20E87C, 0x406238 /* "PhysicsStop" */, Num(100.0f));
    call(f_00175550, 0x20E884);
    call(f_0011F378, 0x20E894, 0x406248 /* "EfxEnd" */, Num(100.0f));
    call(f_002E7160, 0x20E89C);
    call(f_00137ED8, 0x20E8A4);
    call(f_00228300, 0x20E8AC);
    call(f_0022D5A8, 0x20E8B4);
    call(f_001DA788, 0x20E8BC);
    call(f_00226708, 0x20E8C4);
    if (i32(0x495CAC) <= 0) {
        v103 = i32(0x495CB4);
    } else {
        int32_t v90 = i32(0x495CB4);
        for (;;) {
            int32_t v93 = i32(i * 4 + v90);
            int32_t v94 = i32(0x495CAC);
            if (v93 != 0) {
                call_at(i32(i32(v93) + 8), 0x20E914, v93, 3);
                v94 = i32(0x495CAC);
            }
            ++i;
            v90 = i32(0x495CB4);
            if (i >= v94) {
                v103 = i32(0x495CB4);
                break;
            }
        }
    }
    if (v103 != 0) call(f_0012DC38, 0x20E95C, v103);
    i32(0x495CB4) = 0;
    call(f_0011F378, 0x20E974, 0x406250 /* "del wobject" */, Num(100.0f));
    int32_t v114 = i32(0x495CB8);
    if (v114 == 0) {
        i32(0x495CB8) = 0;
    } else {
        call(f_0012DC38, 0x20E988, v114);
        i32(0x495CB8) = 0;
    }
    i32(0x495CB0) = 0;
    i32(0x495CAC) = 0;
    i32(0x495CA0) = 0;
    i32(0x495C48) = 0;
    call(f_0011F378, 0x20E9A8, 0x406260 /* "ghost save" */, Num(100.0f));
    call(f_00118800, 0x20E9B0);
    call(f_001B1738, 0x20E9B8);
    call(f_00213450, 0x20E9C0);
    call(f_002129D0, 0x20E9C8);
    call(f_002375B8, 0x20E9D0);
    call(f_0021F208, 0x20E9D8);
    call(f_0034C1F8, 0x20E9E0);
    call(f_00230D58, 0x20E9E8);
    call(f_002E7058, 0x20E9F0);
    if (i32(0x495C90) == 0) call(f_00118820, 0x20EA08, i32(frame.sp));
    call(f_0013AE10, 0x20EA10);
    call(f_0011F378, 0x20EA20, 0x406270 /* "+physics end" */, Num(100.0f));
    call(f_001767D8, 0x20EA28);
    call(f_0011F378, 0x20EA3C, 0x406280 /* "PhysicsEnd" */, Num(500.0f));
    call(f_0021CD88, 0x20EA44);
    call(f_00212E50, 0x20EA4C, 0);
    int32_t v184 = i32(0x495C68);
    i32(0x495C8C) = 0;
    if (v184 >= 0x12D) {
        uint64_t v199 = call_wide(f_003A3CC8, 0x20EA98, Num(to_float(v184) * 1000.0f / to_float(i32(0x495C6C))));
        call(f_00331E48, 0x20EAAC, 0x406290 /* "possible fps: %f (%d)" */, v199, i32(0x495C68));
    }
    call(f_00151840, 0x20EAB4);
    call(f_0021E070, 0x20EABC);
    call(f_0032FFE0, 0x20EAC4);
    return tail(frame, f_00119280);
}
DECOMP_PORT(0020E7C0, kDiffNoResult)

static void decomp_0020EAF8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00226740, 0x20EB0C);
    return tail(frame, f_0020E7C0, self);
}
DECOMP_PORT(0020EAF8, kDiffNoResult)

static void decomp_0020EB20(void) {
    Frame frame(0x10);
    call(f_002127B0, 0x20EB30);
    return tail(frame, f_0034B818);
}
DECOMP_PORT(0020EB20, kDiffNoResult)

static void decomp_0020EB40(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(setup_fix(self + 0x9D8)) != -1) call(f_00330790, 0x20EB6C, setup_fix(self + 0x9D8));
    int32_t v15 = b & 1;
    if (v15 == 0) return ret(v15);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0020EB40, kDiffNoResult)

static void decomp_0020EBA0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = call(f_00330358, 0x20EBBC, i32(setup_fix(self + 0x9D8)));
    call(f_00179B08, 0x20EBC8, i32(setup_fix(self + 0x9D8)));
    return tail(frame, f_00330310, i32(setup_fix(self + 0x9D8)), v8);
}
DECOMP_PORT(0020EBA0, kDiffNoResult)

static void decomp_0020EBE8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00330268, b, self, 0x3C78);
}
DECOMP_PORT(0020EBE8, kDiffNoResult)

static void decomp_0020EC00(void) {
    Frame frame(0x40);
    int32_t v48;
    Num r50;
    f32(0x495240) = call_f(f_0012F3C8, 0x20EC3C, 0, Num(-1.0f), Num(1.0f));
    f32(0x495244) = call_f(f_0012F3C8, 0x20EC64, 0, Num(-0.33f), Num(0.33f));
    Num chance = call_f(f_0012F3C8, 0x20EC78, 0, Num(-1.0f), Num(1.0f));
    Num r35 = f32(0x495240);
    Num r37 = f32(0x495244);
    Num r42 = rsqrt(1.0f, r35 * r35 + r37 * r37 + chance * chance);
    f32(0x495248) = chance * r42;
    f32(0x495240) = r35 * r42;
    f32(0x495244) = r37 * r42;
    call(f_0012F3C8, 0x20ECBC, 0, Num(0.0f), Num(3.0f));
    v48 = result();
    r50 = result_f();
    f32(0x49524C) = r50;
    return ret(v48);
}
DECOMP_PORT(0020EC00, kDiffNoResult)

static void decomp_0020ECE0(void) {
    Frame frame(0x40);
    Num r66;
    Num r67;
    Num r69;
    Num r75;
    Num chance;
    int32_t v85;
    Num r87;
    Num chance2;
    Num chance3;
    Num r38;
    Num r41;
    Num r42;
    Num r44;
    Num r45;
    Num r54;
    Num r55;
    Num r60;
    chance = call_f(f_0012F3C8, 0x20ED24, 0, Num(-0.05f), Num(0.05f));
    f32(0x495240) = f32(0x495240) + chance;
    chance2 = call_f(f_0012F3C8, 0x20ED44, 0, Num(-0.05f), Num(0.05f));
    f32(0x495244) = f32(0x495244) + chance2;
    chance3 = call_f(f_0012F3C8, 0x20ED60, 0, Num(-0.05f), Num(0.05f));
    r38 = f32(0x495244);
    r41 = 0.33f;
    r42 = f32(0x495248) + chance3;
    f32(0x495248) = r42;
    if (!(0.33f < r38)) {
        r41 = -0.33f;
        r44 = f32(0x495240);
        if (!(r38 < -0.33f)) goto L20EE1C;
        r45 = r41 - r38;
    } else {
        r44 = f32(0x495240);
        r45 = r38 - r41;
    }
    r54 = -1.0f;
    r55 = r45 * 0.5f;
    if (0.0f < r44) r54 = 1.0f;
    f32(0x495244) = r41;
    r60 = -1.0f;
    f32(0x495240) = r44 + r54 * r55;
    if (0.0f < r42) r60 = 1.0f;
    f32(0x495248) = r42 + r60 * r55;
L20EE1C:
    r66 = f32(0x495240);
    r67 = f32(0x495244);
    r69 = f32(0x495248);
    r75 = rsqrt(1.0f, r66 * r66 + r67 * r67 + r69 * r69);
    f32(0x495248) = r69 * r75;
    f32(0x495240) = r66 * r75;
    f32(0x495244) = r67 * r75;
    call(f_0012F3C8, 0x20EE80, 0, Num(-0.20000002f), Num(0.20000002f));
    v85 = result();
    r87 = result_f();
    f32(0x49524C) = max(0.0f, min(f32(0x49524C) + r87, 3.0f));
    return ret(v85);
}
DECOMP_PORT(0020ECE0, kDiffNoResult)

static void decomp_0020EEC0(void) {
    Frame frame(0xA0);
    int32_t v49;
    int32_t v52;
    int32_t v13 = call(f_00175960, 0x20EEF4);
    Num r18 = f32(v13);
    int32_t v30 = i32(v13 + 0x3A4);
    int32_t v33 = i32(v13 + 0x38);
    int32_t v34 = i32(v13 + 0x3AC);
    Num r36 = f32(v13 + 0x34);
    int32_t v38 = i32(v13 + 0x3A8);
    f32(0x495C94) = max(0.0f, max(-0.5f, min(r18 - f32(0x495C98), 0.5f)));
    f32(0x495C98) = r18;
    i32(0x3D1A74) = v30;
    i32(0x495CA0) = 1;
    f32(0x495CA8) = r36;
    i32(0x495CA4) = v33;
    i32(0x495C70) = v34;
    i32(0x495C48) = v13;
    if (i32(0x495C88) != v38) {
        i32(0x495C88) = v38;
        call(f_00210F20, 0x20EF8C);
    }
    int32_t v48 = 0;
    if (i32(0x495CB0) <= 0) {
        v49 = v13 + 0x2970;
        v52 = v13 + 0x196C;
    } else {
        v49 = v13 + 0x2970;
        v52 = v13 + 0x196C;
        int32_t v54 = i32(0x495CB8);
        for (;;) {
            int32_t v55 = v48 * 4;
            ++v48;
            call(f_00213EF8, 0x20EFD0, i32(v55 + v54), v13 + 0x8D80);
            v54 = i32(0x495CB8);
            if (v48 >= i32(0x495CB0)) {
                v48 = 0;
                break;
            }
        }
    }
    int32_t v64 = 0x3980;
    for (;;) {
        int32_t v68 = v48 < call(f_00213260, 0x20F01C);
        int32_t v69 = i32(0x495C48);
        if (v68 == 0) {
            int32_t i = 0;
            call(f_00175A28, 0x20F030);
            call(f_002E7278, 0x20F038);
            call(f_00212AC0, 0x20F040);
            call(f_0021CBC0, 0x20F048, v52);
            call(f_0021CBC0, 0x20F050, v49);
            call(f_0020ECE0, 0x20F058);
            call(f_0022D6C8, 0x20F060);
            call(f_002283C0, 0x20F068);
            int32_t v97 = i32(0x495CAC);
            if (v97 > 0) {
                int32_t v99 = i32(0x495CB4);
                for (;;) {
                    int32_t v102 = i32(i * 4 + v99);
                    int32_t v103 = i32(v102);
                    ++i;
                    call_at(i32(v103 + 0x10), 0x20F094, v102, v103);
                    v97 = i < i32(0x495CAC);
                    v99 = i32(0x495CB4);
                    if (v97 == 0) break;
                }
            }
            return ret(v97);
        }
        int32_t v121 = v48;
        ++v48;
        call(f_00212FE0, 0x20F010, v121, v69 + v64);
        v64 += 0xA8;
    }
}
DECOMP_PORT(0020EEC0, 0)

static void decomp_0020F0D8(void) {
    Frame frame(0x3880);
    call(f_00226758, 0x20F0F4);
    int32_t i = 0;
    if (i32(0x495CAC) > 0) {
        int32_t v13 = i32(0x495CB4);
        for (;;) {
            int32_t v16 = i32(i * 4 + v13);
            int32_t v17 = i32(v16);
            ++i;
            call_at(i32(v17 + 0x18), 0x20F124, v16, v17);
            v13 = i32(0x495CB4);
            if (i >= i32(0x495CAC)) break;
        }
    }
    call(f_002E73E8, 0x20F13C);
    call(f_00226748, 0x20F144);
    return ret(call(f_0022DB40, 0x20F14C));
}
DECOMP_PORT(0020F0D8, kDiffNoResult)

static void decomp_0020F168(void) {
    Frame frame(0x90);
    const int32_t b = arg(1);
    int32_t i = 0;
    Num r19 = call_f(f_00210FA8, 0x20F1A8);
    call(f_0033ECC0, 0x20F1B0, r19);
    int32_t v25 = call(f_003377A8, 0x20F1B8);
    i32(0x495C9C) = i32(0x495C9C) + 1;
    call(f_00226710, 0x20F1D0);
    call(f_00212988, 0x20F1D8);
    call(f_0034D8A0, 0x20F1EC, 0, 0, view::screen_width(), view::screen_height());
    call(f_0034D988, 0x20F1F4, 3);
    call(f_00353958, 0x20F200, i32(0x3D1A74) < 3);
    if (i32(0x3D1A74) > 0) {
        for (;;) {
            i32(0x3D1A78) = i;
            call(f_0020F2D8, 0x20F218);
            ++i;
            if (i >= i32(0x3D1A74)) break;
        }
    }
    call(f_00353958, 0x20F240, 1);
    i32(0x3D1A78) = 0;
    if (i32(0x3D1A74) != 1) call(f_0034D8A0, 0x20F264, 0, 0, view::screen_width(), view::screen_height());
    if (b != 0) call_at(b, 0x20F274);
    int32_t v89 = (int32_t)(call(f_003377A8, 0x20F27C) - v25);
    f32(0x3D1AF8) = to_float(v89) * 0.001f;
    return ret(v89);
}
DECOMP_PORT(0020F168, 0)

// ViewportRenderFinish
static void decomp_0020F2D8(void) {
    Frame frame(0x70);
    int32_t v21 = i32(0x495C48) + i32(0x3D1A78) * 0xE4 + 4;
    f32(0x495CA8) = f32(v21 + 0x30);
    int32_t v23 = call(f_00337718, 0x20F330);
    int32_t v26 = i32(0x3D1A74);
    int32_t v31 = i32(0x3DC978);
    int32_t v32 = v26 < 2 ? 1 : 2;
    int32_t v35 = i32(0x3DC97C);
    int32_t v37 = i32(0x3D1A78);
    if (v26 != 0) call(f_0034D8A0, 0x20F398, quotient(v31, quotient(v26 + v32 - 1, v32)) * modulo(v37, quotient(v26 + v32 - 1, v32)), quotient(v35, v32) * quotient(v37, quotient(v26 + v32 - 1, v32)), quotient(v31, quotient(v26 + v32 - 1, v32)), quotient(v35, v32));
    call(f_0034D7D0, 0x20F3A0, v21);
    call(f_00212AC8, 0x20F3AC, kKeep, 0);
    call(f_00355420, 0x20F3B4);
    call(f_0034C9C0, 0x20F3BC);
    call(f_0020F0D8, 0x20F3C4);
    call(f_0034C930, 0x20F3CC);
    call(f_0034C860, 0x20F3D4);
    call(f_002E7368, 0x20F3DC, 0);
    if (i32(0x3D1A74) == 1) call(f_00304D50, 0x20F3F0);
    int32_t i = 0;
    if (i32(0x495CAC) > 0) {
        int32_t v100 = i32(0x495CB4);
        for (;;) {
            int32_t v103 = i32(i * 4 + v100);
            int32_t v104 = i32(v103);
            ++i;
            call_at(i32(v104 + 0x1C), 0x20F42C, v103, v104);
            v100 = i32(0x495CB4);
            if (i >= i32(0x495CAC)) break;
        }
    }
    int32_t v112 = call(f_00337718, 0x20F454);
    i32(0x495C6C) = i32(0x495C6C) + (v112 - v23);
    i32(0x495C68) = i32(0x495C68) + 1;
    return ret(call(f_0034DFE0, 0x20F478, 2));
}
DECOMP_PORT_INSIDE(0020F2D8, kDiffNoResult)

static void decomp_00213120(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x213134, 0x495D78));
}
DECOMP_PORT(00213120, 0)

static void decomp_00213140(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(0x495D80) + self * 0x12C;
    i32(v7 + 8) = b;
    return ret(v7);
}
DECOMP_PORT(00213140, kDiffNoResult)

static void decomp_00213160(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = 0x50;
    int32_t v14 = i32(0x495D80) + self * 0x12C;
    i32(v14 + 0xB4) = b;
    if (b != 0x50) {
        v11 = 0x52;
        if (b != 0x52) {
            i32(v14) = 0;
            return ret(v11);
        }
        v11 = call(f_002CE138, 0x2131AC);
        if (v11 == 0) {
            i32(v14) = 0;
            return ret(v11);
        }
    }
    i32(v14) = 1;
    return ret(v11);
}
DECOMP_PORT(00213160, kDiffNoResult)

static void decomp_002131D0(void) {
    const int32_t self = arg(0);
    return ret(i32(0x495D80) + self * 0x12C);
}
DECOMP_PORT(002131D0, 0)

static void decomp_002131E8(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(0x495D80);
    return ret(i32(v3 + self * 4 + 0x9808) * 0x12C + v3);
}
DECOMP_PORT(002131E8, 0)

static void decomp_00213210(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(0x495D80);
    return ret(i32(v3 + self * 4 + 0x9608) * 0x12C + v3);
}
DECOMP_PORT(00213210, 0)

static void decomp_00213238(void) {
    const int32_t self = arg(0);
    return ret(i32(0x495D80) + self * 0x12C);
}
DECOMP_PORT(00213238, 0)

static void decomp_00213250(void) {
    return ret(i32(i32(0x495D80) + 0x9600));
}
DECOMP_PORT(00213250, 0)

static void decomp_00213260(void) {
    return ret(i32(i32(0x495D80) + 0x9604));
}
DECOMP_PORT(00213260, 0)

static void decomp_00213270(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v66;
    int32_t v30;
    int32_t v31;
    int32_t v34;
    uint64_t v37;
    uint64_t v38;
    uint64_t v39;
    uint64_t v42;
    uint64_t v43;
    uint64_t v44;
    uint64_t v46;
    uint64_t v47;
    int32_t v48;
    int32_t v50;
    int32_t v53;
    int32_t v55;
    int32_t v58;
    int32_t v63;
    call(f_00335D08, 0x2132BC);
    v30 = i32(0x495D80) + self * 0x12C;
    v31 = v30 + 0xB4;
    v34 = c;
    if (((c | v31) & 7) == 0) {
        for (;;) {
            v42 = u64(v34 + 8);
            v43 = u64(v34 + 0x10);
            v44 = u64(v34 + 0x18);
            u64(v31) = u64(v34);
            u64(v31 + 8) = v42;
            u64(v31 + 0x10) = v43;
            u64(v31 + 0x18) = v44;
            v34 += 0x20;
            v31 += 0x20;
            if (v34 == c + 0x60) break;
        }
    } else {
        for (;;) {
            v37 = u64(v34 + 8);
            v38 = u64(v34 + 0x10);
            v39 = u64(v34 + 0x18);
            u64(v31) = u64(v34);
            u64(v31 + 8) = v37;
            u64(v31 + 0x10) = v38;
            u64(v31 + 0x18) = v39;
            v34 += 0x20;
            v31 += 0x20;
            if (v34 == c + 0x60) break;
        }
    }
    v46 = u64(v34 + 8);
    v47 = u64(v34 + 0x10);
    u64(v31) = u64(v34);
    u64(v31 + 8) = v46;
    u64(v31 + 0x10) = v47;
    v48 = i32(c);
    v50 = 0;
    if (v48 != 0x50) {
        v53 = i32(0x495D80);
        if (v48 != 0x52) goto L2133DC;
        v55 = call(f_002CE138, 0x2133CC);
        v53 = i32(0x495D80);
        if (v55 == 0) goto L2133DC;
    }
    v50 = 1;
    v53 = i32(0x495D80);
L2133DC:
    i32(v30 + 4) = self;
    i32(v30) = v50;
    v58 = i32(v53 + 0x9600);
    i32(v30 + 8) = b;
    if (self >= v58) i32(v53 + 0x9600) = self + 1;
    v63 = call(f_002DD128, 0x213408, i32(c), 0);
    v66 = i32(0x495D80);
    if (v63 != 0) {
        v63 = self < i32(v66 + 0x9604);
        if (v63 == 0) {
            v63 = self + 1;
            i32(v66 + 0x9604) = v63;
        }
    }
    return ret(v63);
}
DECOMP_PORT(00213270, kDiffNoResult)

static void decomp_00213450(void) {
    Frame frame(0x30);
    call(f_0012DC30, 0x213470, i32(0x495D80));
    i32(0x495D80) = 0;
    int32_t v14 = call(f_00335CF8, 0x213484);
    i32(0x3D1B14) = 0;
    return ret(v14);
}
DECOMP_PORT(00213450, kDiffNoResult)

static void decomp_00213578(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001758B8, b, self + 0x34);
}
DECOMP_PORT(00213578, kDiffNoResult)

static void decomp_00213588(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x4066E8;
    call(f_0034B968, 0x2135B4, i32(self + 0x3C));
    return tail(frame, f_00213FE0, self, b);
}
DECOMP_PORT(00213588, 0)

static void decomp_002135D0(void) {
    const int32_t self = arg(0);
    return tail(f_0034BF78, i32(self + 0x3C), self + 4);
}
DECOMP_PORT(002135D0, 0)

static void decomp_002135E0(void) {
    const int32_t self = arg(0);
    return tail(f_0034BF78, i32(self + 0x3C), self + 4);
}
DECOMP_PORT(002135E0, 0)

static void decomp_002135F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x406688;
    if (i32(self + 0x40) != 0) call(f_0034B968, 0x213624, i32(self + 0x3C));
    return tail(frame, f_00213FE0, self, b);
}
DECOMP_PORT(002135F0, 0)

static void decomp_00213640(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r14 = call_f(f_0034F570, 0x213668, Num(f32(self + 0x44)));
    int32_t v17 = call(f_0034F5A0, 0x213674, 0);
    Num r21 = f32(self + 0x44);
    call(f_0034F5A0, 0x213700, (to_int(to_float(v17 & 0xFF) * r21) & 0xFF) | (int32_t)0xFF000000u | (((to_int(to_float((int32_t)((uint32_t)v17 >> 8) & 0xFF) * r21) & 0xFF) * 0x100) | ((to_int(to_float((int32_t)((uint32_t)v17 >> 0x10) & 0xFF) * r21) & 0xFF) << 0x10)));
    call(f_0034BDA8, 0x213718, i32(self + 0x3C), self + 4, -1, b);
    call(f_0034F5A0, 0x213720, v17);
    return tail(frame, f_0034F570, r14);
}
DECOMP_PORT(00213640, kDiffFloatRet)

static void decomp_00213740(void) {
    const int32_t self = arg(0);
    return tail(f_0030B0D8, self);
}
DECOMP_PORT(00213740, 0)

static void decomp_00213748(void) {
    const int32_t self = arg(0);
    return tail(f_0030B0E8, self);
}
DECOMP_PORT(00213748, 0)

static void decomp_00213750(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v55;
    f32(self + 4) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    f32(self + 0x14) = 1.0f;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    f32(self + 0x24) = 1.0f;
    i32(self + 0x28) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 0;
    int32_t v21 = u16(0x406408);
    f32(self + 4) = 1.0f;
    f32(self + 0x24) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    f32(self + 0x14) = 1.0f;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x30) = 0;
    i16(self + 0x38) = v21;
    i32(self) = 0x4066E8;
    i32(self + 0x2C) = 0;
    i32(self + 0x3C) = call(f_0034CE78, 0x213800, c);
    call(f_00213578, 0x213810, self, b);
    i32(self) = 0x406658;
    int32_t v33 = call(f_0034CE78, 0x213824, d);
    i32(self + 0x40) = v33;
    if (v33 == -1) {
        i32(self + 0x44) = 0;
        v55 = self;
    } else {
        int32_t v38 = call(f_0034D060, 0x21383C, v33);
        Num r42 = f32(v38 + 0x1C);
        Num r43 = f32(v38 + 0x24);
        Num r45 = f32(v38 + 0x20);
        f32(self + 0x44) = sqrt(r42 * r42 + r45 * r45 + r43 * r43) + f32(v38 + 0x18);
        call(f_0030A5F8, 0x213870, self);
        v55 = self;
    }
    return ret(v55);
}
DECOMP_PORT(00213750, 0)

static void decomp_00213898(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x406658;
    int32_t v10 = i32(self + 0x40);
    if (v10 != -1) call(f_0034B968, 0x2138D0, v10);
    return tail(frame, f_00213588, self, b);
}
DECOMP_PORT(00213898, 0)

static void decomp_002138F0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x213904, 0x495D90);
    f32(0x495D88) = 0.78539824f;
    return ret_f(0.78539824f, 0x490000);
}
DECOMP_PORT(002138F0, kDiffFloatRet)

static void decomp_00213928(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    Num r23;
    i16(frame.sp) = i16(self + 0x38);
    int32_t v11 = i32(self + 0x30);
    u64(frame.sp + 0x10) = u64(self + 0x28);
    i32(frame.sp + 0x18) = v11;
    int32_t v13 = call(f_00212060, 0x21396C, frame.sp, frame.sp + 0x10);
    Num r16 = f32(frame.sp + 0x14);
    if (v13 == 0) {
        r23 = f32(self + 0x44) * 1.5f;
    } else {
        r23 = (f32(self + 0x44) + f32(self + 0x2C) - r16) * 1.5f;
    }
    return ret_f(r23, v13);
}
DECOMP_PORT(00213928, kDiffFloatRet)

static void decomp_002139C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    f32(self + 4) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    f32(self + 0x14) = 1.0f;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    f32(self + 0x24) = 1.0f;
    i32(self + 0x28) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 0;
    int32_t v21 = u16(0x406408);
    f32(self + 4) = 1.0f;
    f32(self + 0x24) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    f32(self + 0x14) = 1.0f;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x28) = 0;
    i16(self + 0x38) = v21;
    i32(self) = 0x4066E8;
    i32(self + 0x30) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x3C) = call(f_0034CE78, 0x213A70, c);
    call(f_00213578, 0x213A80, self, b);
    i32(self) = 0x406748;
    call(f_00307B90, 0x213A98, self, d);
    return ret(self);
}
DECOMP_PORT(002139C0, 0)

static void decomp_00213AB8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    f32(self + 4) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    f32(self + 0x14) = 1.0f;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    f32(self + 0x24) = 1.0f;
    i32(self + 0x28) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 0;
    int32_t v16 = u16(0x406408);
    f32(self + 4) = 1.0f;
    f32(self + 0x24) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    f32(self + 0x14) = 1.0f;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x40) = 0;
    i16(self + 0x38) = v16;
    i32(self) = 0x406688;
    i32(self + 0x3C) = c;
    i32(self + 0x30) = 0;
    i32(self + 0x2C) = 0;
    call(f_00213578, 0x213B64, self, b);
    call(f_0034CB98, 0x213B70, i32(self + 0x3C), frame.sp);
    call(f_0030B0B8, 0x213B80, self, frame.sp, d);
    return ret(self);
}
DECOMP_PORT(00213AB8, 0)

static void decomp_00213B98(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    f32(self + 4) = 1.0f;
    f32(self + 0x14) = 1.0f;
    f32(self + 0x24) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 0;
    f32(self + 4) = 1.0f;
    int32_t v22 = u16(0x406408);
    f32(self + 0x24) = 1.0f;
    f32(self + 0x14) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x28) = 0;
    i16(self + 0x38) = v22;
    i32(self) = 0x406688;
    i32(self + 0x30) = 0;
    i32(self + 0x2C) = 0;
    int32_t v23 = call(f_0034CE78, 0x213C4C, c);
    f32(self + 0x44) = 1.0f;
    i32(self + 0x3C) = v23;
    i32(self + 0x40) = 1;
    call(f_00213578, 0x213C68, self, b);
    call(f_0034CB98, 0x213C74, i32(self + 0x3C), frame.sp);
    call(f_0030B0B8, 0x213C84, self, frame.sp, d);
    return ret(self);
}
DECOMP_PORT(00213B98, kDiffNoResult)

static void decomp_00213CA8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    f32(self + 4) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    f32(self + 0x14) = 1.0f;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    f32(self + 0x24) = 1.0f;
    i32(self + 0x28) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 0;
    int32_t v13 = u16(0x406408);
    f32(self + 4) = 1.0f;
    f32(self + 0x24) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    f32(self + 0x14) = 1.0f;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x28) = 0;
    i16(self + 0x38) = v13;
    i32(self) = 0x4066B8;
    i32(self + 0x3C) = c;
    i32(self + 0x30) = 0;
    i32(self + 0x2C) = 0;
    call(f_00213578, 0x213D48, self, b);
    return ret(self);
}
DECOMP_PORT(00213CA8, 0)

static void decomp_00213D60(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    f32(self + 4) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    f32(self + 0x14) = 1.0f;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    f32(self + 0x24) = 1.0f;
    i32(self + 0x28) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 0;
    int32_t v18 = u16(0x406408);
    f32(self + 4) = 1.0f;
    f32(self + 0x24) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    f32(self + 0x14) = 1.0f;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x28) = 0;
    i16(self + 0x38) = v18;
    i32(self) = 0x4066E8;
    i32(self + 0x30) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x3C) = call(f_0034CE78, 0x213E08, c);
    call(f_00213578, 0x213E18, self, b);
    return ret(self);
}
DECOMP_PORT(00213D60, 0)

static void decomp_00213E30(void) {
    Frame frame(0x10);
    return ret_f(0.0f, call(f_00331DF0, 0x213E44, 0x406628 /* "GetShadowDist called for an invalid object" */));
}
DECOMP_PORT(00213E30, kDiffFloatRet)

static void decomp_00213E58(void) {
    Frame frame(0x10);
    call(f_00331DF0, 0x213E6C, 0x4065F8 /* "GetShadowModel called for an invalid object" */);
    return ret(-1);
}
DECOMP_PORT(00213E58, 0)

static void decomp_00213E80(void) {
    const int32_t self = arg(0);
    return ret(i16(self + 0x38));
}
DECOMP_PORT(00213E80, 0)

static void decomp_00213E88(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v2 = u64(b + 8);
    uint64_t v3 = u64(b + 0x10);
    uint64_t v4 = u64(b + 0x18);
    u64(self + 4) = u64(b);
    u64(self + 0xC) = v2;
    u64(self + 0x14) = v3;
    u64(self + 0x1C) = v4;
    uint64_t v7 = u64(b + 0x28);
    u64(self + 0x24) = u64(b + 0x20);
    u64(self + 0x2C) = v7;
    int32_t v8 = u16(b + 0x30);
    i16(self + 0x38) = v8;
    return ret(v8);
}
DECOMP_PORT(00213E88, 0)

static void decomp_00213EF8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = i32(self);
    int32_t v7 = i32(v5 + 0x2C);
    return ret(call_at(v7, 0x213F18, self, b + i32(self + 0x34), v7, v5));
}
DECOMP_PORT(00213EF8, kDiffNoResult)

static void decomp_00213F28(void) {
    const int32_t self = arg(0);
    f32(self + 4) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    f32(self + 0x14) = 1.0f;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    f32(self + 0x24) = 1.0f;
    i32(self + 0x28) = 0;
    i32(self + 0x2C) = 0;
    i32(self + 0x30) = 0;
    f32(self + 4) = 1.0f;
    f32(self + 0x24) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    i32(self + 0x10) = 0;
    f32(self + 0x14) = 1.0f;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    int32_t v9 = u16(0x406408);
    i32(self + 0x28) = 0;
    i32(self) = 0x406718;
    i32(self + 0x30) = 0;
    i16(self + 0x38) = v9;
    i32(self + 0x2C) = 0;
    return ret(self);
}
DECOMP_PORT(00213F28, kDiffNoResult)

static void decomp_00213FB8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x40));
}
DECOMP_PORT(00213FB8, 0)

static void decomp_00213FC0(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    // reads register 2 on entry: v2
    f32(self + 0x44) = x0;
    return;
}
DECOMP_PORT(00213FC0, 0)

static void decomp_00213FC8(void) {
    const int32_t self = arg(0);
    return tail(f_00213640, self, -1);
}
DECOMP_PORT(00213FC8, 0)

static void decomp_00213FD8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00213FE0, self, b);
}
DECOMP_PORT(00213FD8, 0)

static void decomp_00213FE0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00214060, self, b);
}
DECOMP_PORT(00213FE0, 0)

static void decomp_00213FE8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0034FC68, 0x213FFC);
    Num r15 = f32(self + 0x28) - f32(v6 + 0x24);
    f32(frame.sp) = r15;
    Num r18 = f32(self + 0x2C) - f32(v6 + 0x28);
    f32(frame.sp + 4) = r18;
    Num r22 = f32(self + 0x30) - f32(v6 + 0x2C);
    f32(frame.sp + 8) = r22;
    return ret_f(r15 * f32(v6 + 0x18) + r18 * f32(v6 + 0x1C) + r22 * f32(v6 + 0x20), v6);
}
DECOMP_PORT(00213FE8, kDiffFloatRet)
