// Fire: burning cars, burning ground, backfires, and what on a track can burn.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/effects.h"
#include "../track_fire.h"

#include <algorithm>
#include <cstdlib>

extern "C" {
void f_0021C658(void), f_0034CB98(void);
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0012F3C8(void), f_001D4F48(void);
void f_002112B8(void), f_002112E8(void), f_00211378(void), f_002114B0(void), f_002114D0(void), f_002117E8(void), f_002117F0(void);
void f_00212500(void), f_00212600(void), f_00213E80(void), f_0021CAF8(void), f_0021CD90(void), f_002E7D78(void), f_002E7E08(void);
void f_002E7E18(void), f_002E7EE8(void), f_002E8478(void), f_002E8648(void), f_002E8718(void), f_002E8768(void), f_002E87B0(void);
void f_002EDA58(void), f_002EDAA8(void), f_002F00B8(void), f_00303120(void), f_00303160(void), f_00303308(void), f_00308560(void);
void f_00309E00(void), f_0030A0B8(void), f_0030A148(void), f_0030B1A8(void), f_0030B210(void), f_0030B3C8(void), f_0030B3D0(void);
void f_0030B630(void), f_0030B7C0(void), f_0030BB40(void), f_0030BBD8(void), f_0030BDC8(void), f_0030BF98(void), f_0030C170(void);
void f_0030C2F0(void), f_0030C368(void), f_0030C598(void), f_0030C630(void), f_0030C9D0(void), f_0030CB78(void), f_0030CC08(void);
void f_0030CCB0(void), f_0030CE28(void), f_0030D010(void), f_0030D160(void), f_0030D1F0(void), f_0030D260(void), f_0030D2D8(void);
void f_0030D320(void), f_0030D340(void), f_0030D390(void), f_0030D3F8(void), f_0030D5A8(void), f_0030D740(void), f_0030D880(void);
void f_0030DB10(void), f_0030DCD0(void), f_0030DF20(void), f_0030E158(void), f_0030E310(void), f_0030E368(void), f_0030E458(void);
void f_0030E898(void), f_0030EAA0(void), f_0030EE18(void), f_0030EE80(void), f_0030EE88(void), f_0030EFD8(void), f_0030F120(void);
void f_0030F180(void), f_0030F368(void), f_0030F478(void), f_0030F500(void), f_0030F608(void), f_0030F800(void), f_0030F860(void);
void f_0030F930(void), f_0030FB18(void), f_0030FB50(void), f_0030FC10(void), f_0030FC30(void), f_0030FDB0(void), f_0030FED0(void);
void f_0030FF90(void), f_0030FFE0(void), f_003100E0(void), f_00310190(void), f_00310240(void), f_003102E0(void), f_00310320(void);
void f_003103A0(void), f_00310408(void), f_00310480(void), f_00310488(void), f_00310530(void), f_00310600(void), f_00310648(void);
void f_00310760(void), f_00310830(void), f_00310A10(void), f_00310A48(void), f_00310B58(void), f_00310BF8(void), f_00310C70(void);
void f_00310E58(void), f_00310FC8(void), f_00310FD0(void), f_00311A50(void), f_003139C0(void), f_00313C68(void), f_003147C0(void);
void f_00331DF0(void), f_00331E48(void), f_0034DFE0(void), f_0034F4A8(void), f_0034F710(void), f_0034F760(void), f_0034F888(void);
void f_0034F8D0(void), f_0034FC68(void), f_00351320(void), f_00354E28(void), f_00354E78(void), f_00355290(void), f_0035DF10(void);
void f_00361708(void), f_00361BC8(void), f_0039BB28(void), f_0039BD68(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// What on a track can burn (hay, mostly): a list of up to 256 things, each untouched, burning or burnt down, and one slot
// for every one that burns now. The original has four slots, so a fifth bale never caught fire. Ours lie behind the object.
constexpr int32_t kFireObjects = 0x3DC094;
constexpr int32_t kThings = 8, kThingSize = 0x28, kThingCount = 0x2808, kFourSlots = 0x280C, kSlotSize = 0x38, kBurning = 0x28EC, kSize = 0x2D78;
static bool slots_apart() {
#ifdef DECOMP_PARITY_TEST
    return false;
#else
    static const bool apart = !std::getenv("EOD_DIFF");   // beside the original there are its four
    return apart;
#endif
}
static int32_t slot_count() { return slots_apart() ? 64 : 4; }
static int32_t slots(int32_t self) { return self + (slots_apart() ? kSize : kFourSlots); }
static int32_t free_slot(int32_t self) {
    for (int32_t k = 0; k < slot_count(); ++k) if (i32(slots(self) + k * kSlotSize) == 0) return slots(self) + k * kSlotSize;
    return 0;
}

// FireEnd
static void decomp_0030AD28(void) {
    Frame frame(0x40);
    int32_t v9 = result();
    int32_t v5 = i32(0x3DC09C);
    if (v5 != 0) v9 = call(f_0030F120, 0x30AD50, v5, 3);
    i32(0x3DC09C) = 0;
    int32_t v13 = fire_managers::exhaust_torches();
    if (v13 != 0) v9 = call(f_0030EE18, 0x30AD6C, v13, 3);
    fire_managers::exhaust_torches() = 0;
    int32_t v18 = fire_managers::car_fires();
    if (v18 != 0) v9 = call(f_00310FD0, 0x30AD88, v18, 3);
    fire_managers::car_fires() = 0;
    int32_t v23 = i32(0x3DC08C);
    if (v23 != 0) v9 = call(f_0030C598, 0x30ADA4, v23, 3);
    i32(0x3DC08C) = 0;
    int32_t v28 = fire_managers::engines();
    if (v28 != 0) v9 = call(f_0030BB40, 0x30ADC0, v28, 3);
    fire_managers::engines() = 0;
    int32_t v33 = fire_managers::glow();
    if (v33 != 0) v9 = call(f_0030C2F0, 0x30ADDC, v33, 3);
    fire_managers::glow() = 0;
    int32_t v38 = fire_managers::ground();
    if (v38 != 0) v9 = call(f_0030B1A8, 0x30ADF8, v38, 3);
    fire_managers::ground() = 0;
    int32_t v43 = fire_managers::objects();
    if (v43 == 0) {
        fire_managers::objects() = 0;
    } else {
        v9 = call(f_0030D160, 0x30AE14, v43, 3);
        fire_managers::objects() = 0;
    }
    return ret(v9);
}
DECOMP_PORT(0030AD28, kDiffNoResult)

// FireDraw
static void decomp_0030AE30(void) {
    Frame frame(0x10);
    call(f_00310760, 0x30AE48, fire_managers::glow());
    call(f_0030B3C8, 0x30AE54, fire_managers::ground());
    call(f_0030BBD8, 0x30AE60, fire_managers::engines());
    call(f_0030D2D8, 0x30AE6C, fire_managers::objects());
    call(f_003103A0, 0x30AE78, i32(0x3DC08C));
    call(f_0030EE80, 0x30AE84, fire_managers::exhaust_torches());
    call(f_00310FC8, 0x30AE90, i32(0x3DC09C));
    return tail(frame, f_002F00B8);
}
DECOMP_PORT(0030AE30, kDiffNoResult)

// FireUpdate
static void decomp_0030AEA0(void) {
    Frame frame(0x290);
    int32_t v19;
    if (!(abs(call_f(f_002114B0, 0x30AECC)) <= 1.1920929e-07f)) {
        int32_t v26 = 0;
        call(f_00310830, 0x30AF10, fire_managers::glow());
        call(f_0030B210, 0x30AF1C, fire_managers::ground());
        call(f_00310B58, 0x30AF24, fire_managers::engines());
        call(f_0030D260, 0x30AF30, fire_managers::objects());
        call(f_00310408, 0x30AF3C, i32(0x3DC08C));
        call(f_0030CB78, 0x30AF44, fire_managers::car_fires());
        int32_t v54 = i32(0x3DC09C);
        int32_t v56 = i32(i32(v54));
        Num r59 = call_f(f_002114D0, 0x30AF58);
        call_at(i32(v56 + 0x14), 0x30AF68, i32(v54), r59);
        int32_t v68 = call(f_002E87B0, 0x30AF70);
        call(f_003A5FD0, 0x30AF84, frame.sp, 1, v68 * 4);
        for (;;) {
            int32_t v83 = v26;
            if (v26 >= call(f_00211378, 0x30AFF4)) {
                int32_t i = 0;
                if (v68 > 0) {
                    for (;;) {
                        int32_t v87 = call(f_002E8768, 0x30B018, i);
                        int32_t v92 = frame.sp + i * 4;
                        int32_t v94 = 0;
                        if (i32(v92) != 0) v94 = i32(v87 + 0x58) == 0xB;
                        call(f_0030BDC8, 0x30B048, fire_managers::engines(), i, v94);
                        call(f_0030EFD8, 0x30B058, fire_managers::exhaust_torches(), i, i32(v92));
                        int32_t v109 = i;
                        ++i;
                        call(f_0030CC08, 0x30B074, fire_managers::car_fires(), v109, i32(v87 + 0x58) == 0xC);
                        if (i >= v68) break;
                    }
                }
                v19 = i32(0x3DC0A0) + 1;
                i32(0x3DC0A0) = v19;
                break;
            }
            int32_t v129 = call(f_002112B8, 0x30AF98, v83);
            if ((uint32_t)(v129 - 1) >= (uint32_t)3 && ((uint32_t)(v129 - 0xA) >= (uint32_t)4 || call(f_001D4F48, 0x30AFC4) == 0)) {
                ++v26;
            } else {
                i32(call(f_002112E8, 0x30AFDC, v26) * 4 + frame.sp) = 0;
                ++v26;
            }
        }
    } else {
        v19 = 1;
    }
    return ret(v19);
}
DECOMP_PORT(0030AEA0, kDiffNoResult)

// ObjectFireRegister
static void decomp_0030B0B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_0030D320, fire_managers::objects(), self, b, c);
}
DECOMP_PORT(0030B0B8, kDiffNoResult)

// ObjectFireStart
static void decomp_0030B0D8(void) {
    const int32_t self = arg(0);
    return tail(f_0030D340, fire_managers::objects(), self);
}
DECOMP_PORT(0030B0D8, 0)

// ObjectFireStop
static void decomp_0030B0E8(void) {
    const int32_t self = arg(0);
    return tail(f_0030D390, fire_managers::objects(), self);
}
DECOMP_PORT(0030B0E8, 0)

// FireBurnAround
static void decomp_0030B0F8(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    return tail(f_0030FFE0, fire_managers::objects(), self, x0);
}
DECOMP_PORT(0030B0F8, kDiffNoResult)

// RingFireStart
static void decomp_0030B108(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    return tail(f_00310320, i32(0x3DC08C), self, x0);
}
DECOMP_PORT(0030B108, 0)

// GroundFireSpew
static void decomp_0030B118(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12 = i32(i32(0x3DC09C));
    call_at(i32(i32(v12) + 0x18), 0x30B160, v12, self, b, i16(0x406408), -1, Num(1.0f));
    int32_t v26 = i32(0x3DC0A0) & 0x1F;
    if (v26 != 0) return ret(v26);
    return tail(frame, f_0030FFE0, fire_managers::objects(), self, Num(0.09f));
}
DECOMP_PORT(0030B118, kDiffNoResult)

// GroundFireDestroy
static void decomp_0030B1A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0xB0);
    if (v7 != 0) call_at(i32(i32(v7) + 8), 0x30B1D8, v7, 3);
    int32_t v17 = b & 1;
    i32(self + 0xB0) = 0;
    if (v17 == 0) return ret(v17);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0030B1A8, kDiffNoResult)

// GroundFireUpdate
static void decomp_0030B210(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    Num r11 = call_f(f_002114B0, 0x30B230);
    int32_t v14 = i32(i32(self + 0xB0));
    Num r17 = call_f(f_002114D0, 0x30B240);
    call_at(i32(v14 + 0x14), 0x30B250, i32(self + 0xB0), r17);
    if (i32(self + 0x28) != 0) call(f_0030B630, 0x30B268, self, self, r11);
    if (i32(self + 0x54) != 0) call(f_0030B630, 0x30B280, self, self + 0x2C, r11);
    if (i32(self + 0x80) != 0) call(f_0030B630, 0x30B298, self, self + 0x58, r11);
    if (i32(self + 0xAC) != 0) call(f_0030B630, 0x30B2B0, self, self + 0x84, r11);
    int32_t v55 = i32(0x3DC0A0) & 0x3F;
    if (v55 == 0) {
        if (i32(self + 0x28) != 0) {
            Num r61 = f32(self + 0x14);
            Num r63 = f32(self + 0xC);
            Num r64 = f32(self + 0x10);
            call(f_0030FFE0, 0x30B300, fire_managers::objects(), self, Num(r63 * r63 + r64 * r64 + r61 * r61));
        }
        if (i32(self + 0x54) != 0) {
            Num r76 = f32(self + 0x40);
            Num r77 = f32(self + 0x38);
            Num r78 = f32(self + 0x3C);
            call(f_0030FFE0, 0x30B338, fire_managers::objects(), self + 0x2C, Num(r77 * r77 + r78 * r78 + r76 * r76));
        }
        if (i32(self + 0x80) != 0) {
            Num r89 = f32(self + 0x6C);
            Num r91 = f32(self + 0x64);
            Num r92 = f32(self + 0x68);
            call(f_0030FFE0, 0x30B370, fire_managers::objects(), self + 0x58, Num(r91 * r91 + r92 * r92 + r89 * r89));
        }
        v55 = i32(self + 0xAC);
        if (v55 != 0) {
            Num r102 = f32(self + 0x90);
            Num r104 = f32(self + 0x98);
            Num r105 = f32(self + 0x94);
            v55 = call(f_0030FFE0, 0x30B3A8, fire_managers::objects(), self + 0x84, Num(r102 * r102 + r105 * r105 + r104 * r104));
        }
    }
    return ret(v55);
}
DECOMP_PORT(0030B210, kDiffNoResult)

// GroundFireDraw
static void decomp_0030B3C8(void) {
    const int32_t self = arg(0);
    return tail(f_00303160, i32(self + 0xB0));
}
DECOMP_PORT(0030B3C8, kDiffNoResult)

// GroundFirePlace
static void decomp_0030B3D0(void) {
    Frame frame(0x80);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v79;
    int32_t v95;
    Num r3 = f32(d);
    int32_t v13 = i32(c + 8);
    u64(frame.sp) = u64(c);
    i32(frame.sp + 8) = v13;
    Num r15 = f32(e);
    Num r17 = f32(e + 8);
    Num r19 = f32(d + 4);
    Num r20 = f32(frame.sp);
    Num r21 = f32(frame.sp + 4);
    Num r22 = f32(frame.sp + 8);
    Num r24 = f32(d + 8);
    Num r26 = f32(e + 4);
    int32_t v29 = i32(0x3DC068);
    int32_t v31 = i32(0x3DC06C);
    f32(frame.sp + 0x10) = r20 + r3;
    f32(frame.sp + 0x14) = r21 + r19;
    f32(frame.sp + 0x20) = r20 + r15;
    f32(frame.sp + 0x18) = r22 + r24;
    f32(frame.sp + 0x24) = r21 + r26;
    f32(frame.sp + 0x28) = r22 + r17;
    call(f_002117E8, 0x30B468, v29, v31);
    if (call(f_00212600, 0x30B474, f, frame.sp) != 0 && call(f_00212600, 0x30B484, f, frame.sp + 0x10) != 0 && call(f_00212600, 0x30B494, f, frame.sp + 0x20) != 0) {
        call(f_002117F0, 0x30B4B4);
        Num r54 = f32(frame.sp);
        Num r56 = f32(frame.sp + 4);
        Num r57 = f32(frame.sp + 8);
        Num r61 = f32(frame.sp + 0x20) - r54;
        Num r63 = f32(frame.sp + 0x10) - r54;
        Num r65 = f32(frame.sp + 0x14) - r56;
        Num r66 = f32(frame.sp + 0x18) - r57;
        Num r70 = r63 * r63 + r65 * r65 + r66 * r66;
        Num r71 = f32(frame.sp + 0x24) - r56;
        f32(frame.sp + 0x30) = r63;
        Num r75 = f32(frame.sp + 0x28) - r57;
        f32(frame.sp + 0x34) = r65;
        f32(frame.sp + 0x38) = r66;
        f32(frame.sp + 0x40) = r61;
        f32(frame.sp + 0x44) = r71;
        f32(frame.sp + 0x48) = r75;
        if (!(abs(r70) <= 1.1920929e-07f)) {
            Num r84 = r61 * r61 + r71 * r71 + r75 * r75;
            if (abs(r84) <= 1.1920929e-07f) {
                v79 = 0;
            } else {
                int32_t v90 = i32(frame.sp + 8);
                u64(b) = u64(frame.sp);
                i32(b + 8) = v90;
                if (!(r84 < r70)) {
                    int32_t v97 = i32(frame.sp + 0x48);
                    u64(b + 0xC) = u64(frame.sp + 0x40);
                    i32(b + 0x14) = v97;
                    int32_t v99 = i32(frame.sp + 0x38);
                    u64(b + 0x18) = u64(frame.sp + 0x30);
                    i32(b + 0x20) = v99;
                    v95 = b + 0xC;
                } else {
                    int32_t v92 = i32(frame.sp + 0x38);
                    u64(b + 0xC) = u64(frame.sp + 0x30);
                    i32(b + 0x14) = v92;
                    int32_t v94 = i32(frame.sp + 0x48);
                    u64(b + 0x18) = u64(frame.sp + 0x40);
                    i32(b + 0x20) = v94;
                    v95 = b + 0xC;
                }
                Num r101 = f32(b + 0xC);
                Num r103 = f32(v95 + 8);
                Num r104 = f32(v95 + 4);
                call(f_0030FFE0, 0x30B618, fire_managers::objects(), frame.sp, Num(r101 * r101 + r104 * r104 + r103 * r103));
                v79 = 1;
            }
        } else {
            v79 = 0;
        }
    } else {
        call(f_002117F0, 0x30B4A4);
        v79 = 0;
    }
    return ret(v79);
}
DECOMP_PORT(0030B3D0, 0)

// GroundFireStep
static void decomp_0030B630(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v27;
    Num r9 = f32(b + 0x24);
    if (!(r9 < x0)) {
        f32(b + 0x24) = r9 - x0;
        Num chance = call_f(f_0012F3C8, 0x30B6BC, 0, Num(-1.0f), Num(1.0f));
        Num r46 = sqrt(1.0f - chance * chance);
        Num chance2 = call_f(f_0012F3C8, 0x30B6D8, 0, Num(-r46), r46);
        Num r51 = f32(b + 0xC);
        Num r53 = f32(b);
        i32(frame.sp) = 0;
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        Num r58 = r53 + r51 * chance;
        int32_t v59 = i16(0x406408);
        Num r60 = f32(b + 4);
        Num r62 = f32(b + 0x18);
        Num r64 = f32(b + 8);
        f32(frame.sp + 0x10) = r58;
        int32_t v72 = i32(self + 0xB0);
        Num r76 = r60 + f32(b + 0x10) * chance;
        int32_t v77 = i32(i32(v72) + 0x18);
        f32(frame.sp + 0x14) = r76;
        Num r78 = f32(b + 0x14);
        f32(frame.sp + 0x10) = r58 + r62 * chance2;
        Num r80 = r64 + r78 * chance;
        f32(frame.sp + 0x18) = r80;
        Num r83 = r76 + f32(b + 0x1C) * chance2;
        f32(frame.sp + 0x14) = r83;
        Num r85 = f32(b + 0x20);
        f32(frame.sp + 0x14) = r83 + 0.125f;
        f32(frame.sp + 0x18) = r80 + r85 * chance2;
        call_at(v77, 0x30B798, v72, frame.sp + 0x10, frame.sp, v59, -1, b + 0xC, b + 0x18, Num(1.0f));
        v27 = call(f_002EDAA8, 0x30B7A4, frame.sp + 0x10, frame.sp);
    } else {
        int32_t v22 = ((b - self) * (int32_t)0xBA2E8BA3u) >> 2;
        call(f_00310A48, 0x30B684, fire_managers::glow(), v22);
        v27 = 0x2C;
        i32(v22 * 0x2C + self + 0x28) = 0;
    }
    return ret(v27);
}
DECOMP_PORT(0030B630, kDiffNoResult)

// GroundFireMake
static void decomp_0030B7C0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x30B7DC, frame.sp);
    f32(frame.sp + 0x80) = 0.1f;
    f32(frame.sp + 4) = 1.35f;
    f32(frame.sp + 8) = 0.5f;
    f32(frame.sp + 0x84) = 0.05f;
    f32(frame.sp + 0x88) = 0.1f;
    i32(frame.sp + 0x10) = 3;
    i32(frame.sp) = 0xA0;
    i32(frame.sp + 0xC) = 1;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    int32_t v36 = i32(0x3DC070);
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x38) = -0.07f;
    f32(frame.sp + 0x48) = 0.25f;
    f32(frame.sp + 0x4C) = 0.5f;
    f32(frame.sp + 0x50) = -3.0f;
    f32(frame.sp + 0x54) = 3.0f;
    f32(frame.sp + 0x58) = -0.4f;
    f32(frame.sp + 0x5C) = 0.6f;
    f32(frame.sp + 0x68) = 1.45f;
    i32(frame.sp + 0x6C) = 0x40;
    i32(frame.sp + 0x70) = 1;
    i32(frame.sp + 0x30) = 0;
    f32(frame.sp + 0x3C) = 0.6f;
    f32(frame.sp + 0x44) = 0.25f;
    int32_t v57 = call(f_00303308, 0x30B918, frame.sp, 0x421D78 /* "ground fire" */, v36);
    int32_t v60 = i32(v57);
    i32(self + 0xB0) = v57;
    call_at(i32(v60 + 0x2C), 0x30B930, v57);
    return ret(call(f_00308560, 0x30B93C));
}
DECOMP_PORT(0030B7C0, kDiffNoResult)

// EngineFireReadCars
static void decomp_0030B950(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v75;
    int32_t v13 = call(f_002E87B0, 0x30B980);
    int32_t v23 = call(f_0012E7D0, 0x30B99C, v13 * 0x24, 0x421D88 /* "EngineFireMan tab" */);
    int32_t v27 = v13 - 1;
    if (v13 == 0) {
        i32(self) = v23;
    } else {
        for (;;) {
            --v27;
            if (v27 == -1) {
                i32(self) = v23;
                break;
            }
        }
    }
    int32_t i = 0;
    if (v13 > 0) {
        for (;;) {
            int32_t v34 = call(f_002E7D78, 0x30B9F4, i);
            if (call(f_002E8478, 0x30BA04, v34, 0x421DA0 /* "engine" */) == 0) {
                v75 = i32(self);
                i32(i * 0x24 + v75 + 0x18) = 0;
            } else {
                call(f_002E7EE8, 0x30BA20, frame.sp, v34, 0x421DA0 /* "engine" */, 0x421DA8 /* "arm" */);
                int32_t v55 = i * 0x24;
                int32_t v61 = v55 + i32(self);
                int32_t v63 = i32(frame.sp + 8);
                u64(v61) = u64(frame.sp);
                i32(v61 + 8) = v63;
                i32(frame.sp + 0x20) = 0;
                i32(frame.sp + 0x24) = 0;
                i32(frame.sp + 0x28) = 0;
                u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
                i32(frame.sp + 0x18) = i32(frame.sp + 0x28);
                call(f_002E7E18, 0x30BA88, frame.sp, v34, 0x421DA0 /* "engine" */, 0x421DB0 /* "spread" */, frame.sp + 0x10, v63);
                int32_t v72 = v55 + i32(self);
                int32_t v74 = i32(frame.sp + 8);
                u64(v72 + 0xC) = u64(frame.sp);
                i32(v72 + 0x14) = v74;
                v75 = i32(self);
                i32(v55 + v75 + 0x18) = 1;
            }
            int32_t v87 = i * 0x24;
            ++i;
            int32_t v88 = v87 + v75;
            f32(v88 + 0x20) = -1.0f;
            i32(v88 + 0x1C) = 0;
            if (i >= v13) break;
        }
    }
    call(f_0030C170, 0x30BB00, self);
    i32(self + 8) = call(f_00309E00, 0x30BB08, 0x421DB8 /* "expseq.val" */);
    return ret(self);
}
DECOMP_PORT(0030B950, 0)

// EngineFireDestroy
static void decomp_0030BB40(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v21;
    int32_t v7 = i32(self + 8);
    if (v7 != 0) {
        call(f_0030A0B8, 0x30BB68, v7);
        i32(self + 8) = 0;
    }
    int32_t v13 = i32(self + 4);
    if (v13 == 0) {
        v21 = i32(self);
    } else {
        call_at(i32(i32(v13) + 8), 0x30BB88, v13, 3);
        v21 = i32(self);
    }
    i32(self + 4) = 0;
    if (v21 != 0) call(f_0012DC38, 0x30BB9C, v21);
    int32_t v25 = b & 1;
    i32(self) = 0;
    if (v25 == 0) return ret(v25);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0030BB40, kDiffNoResult)

// EngineFireDraw
static void decomp_0030BBD8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v22;
    int32_t i = 0;
    int32_t v10 = 0;
    Num r13 = call_f(f_002114D0, 0x30BC00);
    call(f_00303160, 0x30BC0C, i32(self + 4));
    for (;;) {
        v22 = i < call(f_002E87B0, 0x30BDA0);
        if (v22 == 0) return ret(v22);
        if (!(0.0f < f32(v10 + i32(self) + 0x20))) {
            v10 += 0x24;
        } else {
            int32_t v35 = call(f_002E8768, 0x30BC3C, i);
            int32_t v38 = i32(self);
            int32_t v39 = v10 + v38;
            if (frame.sp != v39) {
                f32(frame.sp) = f32(v39) * f32(v35) + f32(v39 + 4) * f32(v35 + 0xC) + f32(v39 + 8) * f32(v35 + 0x18);
                f32(frame.sp + 4) = f32(v39) * f32(v35 + 4) + f32(v39 + 4) * f32(v35 + 0x10) + f32(v39 + 8) * f32(v35 + 0x1C);
                f32(frame.sp + 8) = f32(v39) * f32(v35 + 8) + f32(v39 + 4) * f32(v35 + 0x14) + f32(v39 + 8) * f32(v35 + 0x20);
            } else {
                Num r43 = f32(frame.sp);
                Num r45 = f32(frame.sp + 4);
                Num r46 = f32(frame.sp + 8);
                Num r50 = f32(v35 + 4);
                Num r51 = f32(v35 + 0x1C);
                Num r52 = f32(v35 + 0x10);
                Num r56 = f32(v35 + 8);
                Num r57 = f32(v35 + 0x14);
                Num r58 = f32(v35 + 0x20);
                f32(frame.sp) = r43 * f32(v35) + r45 * f32(v35 + 0xC) + r46 * f32(v35 + 0x18);
                f32(frame.sp + 4) = r43 * r50 + r45 * r52 + r46 * r51;
                f32(frame.sp + 8) = r43 * r56 + r45 * r57 + r46 * r58;
            }
            int32_t v97 = i32(self + 8);
            f32(frame.sp) = f32(frame.sp) + f32(v35 + 0x24);
            f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v35 + 0x28);
            f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v35 + 0x2C);
            if (call(f_0030A148, 0x30BD74, v97, frame.sp, Num(r13 - f32(v10 + v38 + 0x20))) != 0) {
                v10 += 0x24;
            } else {
                f32(v10 + i32(self) + 0x20) = -1.0f;
                v10 += 0x24;
            }
        }
        ++i;
    }
}
DECOMP_PORT(0030BBD8, kDiffNoResult)

// EngineFireSetLevel
static void decomp_0030BDC8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10 = b * 0x24;
    int32_t v17 = i32(self);
    int32_t v18 = v10 + v17;
    if (i32(v18 + 0x1C) != c) {
        if (c != 0) {
            Num r24 = call_f(f_002114D0, 0x30BE18);
            f32(v10 + i32(self) + 0x20) = r24;
            int32_t v28 = call(f_002E8768, 0x30BE2C, b);
            int32_t v33 = v10 + i32(self);
            if (frame.sp != v33) {
                f32(frame.sp) = f32(v33) * f32(v28) + f32(v33 + 4) * f32(v28 + 0xC) + f32(v33 + 8) * f32(v28 + 0x18);
                f32(frame.sp + 4) = f32(v33) * f32(v28 + 4) + f32(v33 + 4) * f32(v28 + 0x10) + f32(v33 + 8) * f32(v28 + 0x1C);
                f32(frame.sp + 8) = f32(v33) * f32(v28 + 8) + f32(v33 + 4) * f32(v28 + 0x14) + f32(v33 + 8) * f32(v28 + 0x20);
            } else {
                Num r37 = f32(frame.sp);
                Num r39 = f32(frame.sp + 4);
                Num r40 = f32(frame.sp + 8);
                Num r44 = f32(v28 + 4);
                Num r45 = f32(v28 + 0x1C);
                Num r46 = f32(v28 + 0x10);
                Num r50 = f32(v28 + 8);
                Num r51 = f32(v28 + 0x14);
                Num r52 = f32(v28 + 0x20);
                f32(frame.sp) = r37 * f32(v28) + r39 * f32(v28 + 0xC) + r40 * f32(v28 + 0x18);
                f32(frame.sp + 4) = r37 * r44 + r39 * r46 + r40 * r45;
                f32(frame.sp + 8) = r37 * r50 + r39 * r51 + r40 * r52;
            }
            int32_t v87 = fire_managers::objects();
            f32(frame.sp) = f32(frame.sp) + f32(v28 + 0x24);
            f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v28 + 0x28);
            f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v28 + 0x2C);
            call(f_0030FFE0, 0x30BF68, v87, frame.sp, Num(6.25f));
            v17 = i32(self);
        }
        v18 = b * 0x24 + v17;
        i32(v18 + 0x1C) = c;
    }
    return ret(v18);
}
DECOMP_PORT(0030BDC8, kDiffNoResult)

// EngineFireSpew
static void decomp_0030BF98(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18 = call(f_002E8768, 0x30BFD0, ((b - i32(self)) * 0x38E38E39) >> 2);
    if (frame.sp != b) {
        Num r44 = f32(b);
        Num r45 = f32(b + 4);
        Num r46 = f32(b + 8);
        f32(frame.sp) = r44 * f32(v18) + r45 * f32(v18 + 0xC) + r46 * f32(v18 + 0x18);
        f32(frame.sp + 4) = r44 * f32(v18 + 4) + r45 * f32(v18 + 0x10) + r46 * f32(v18 + 0x1C);
        f32(frame.sp + 8) = r44 * f32(v18 + 8) + r45 * f32(v18 + 0x14) + r46 * f32(v18 + 0x20);
    } else {
        Num r25 = f32(frame.sp);
        Num r27 = f32(frame.sp + 4);
        Num r28 = f32(frame.sp + 8);
        Num r32 = f32(v18 + 4);
        Num r33 = f32(v18 + 0x1C);
        Num r34 = f32(v18 + 0x10);
        Num r38 = f32(v18 + 8);
        Num r39 = f32(v18 + 0x14);
        Num r40 = f32(v18 + 0x20);
        f32(frame.sp) = r25 * f32(v18) + r27 * f32(v18 + 0xC) + r28 * f32(v18 + 0x18);
        f32(frame.sp + 4) = r25 * r32 + r27 * r34 + r28 * r33;
        f32(frame.sp + 8) = r25 * r38 + r27 * r39 + r28 * r40;
    }
    Num r69 = f32(b + 0xC);
    f32(frame.sp) = f32(frame.sp) + f32(v18 + 0x24);
    f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v18 + 0x28);
    f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v18 + 0x2C);
    Num chance = call_f(f_0012F3C8, 0x30C0E4, 0, Num(-r69), r69);
    Num r83 = f32(b + 0x10);
    f32(frame.sp) = f32(frame.sp) + chance;
    Num chance2 = call_f(f_0012F3C8, 0x30C100, 0, Num(-r83), r83);
    Num r91 = f32(b + 0x14);
    f32(frame.sp + 4) = f32(frame.sp + 4) + chance2;
    Num chance3 = call_f(f_0012F3C8, 0x30C11C, 0, Num(-r91), r91);
    int32_t v97 = i32(self + 4);
    int32_t v104 = i16(0x406408);
    int32_t v105 = i32(i32(v97) + 0x18);
    f32(frame.sp + 8) = f32(frame.sp + 8) + chance3;
    return ret(call_at(v105, 0x30C158, v97, frame.sp, v18 + 0x34, v104, -1, v105, Num(1.0f)));
}
DECOMP_PORT(0030BF98, kDiffNoResult)

// EngineFireMake
static void decomp_0030C170(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x30C18C, frame.sp);
    f32(frame.sp + 0x80) = 0.4f;
    f32(frame.sp + 4) = 0.4f;
    f32(frame.sp + 8) = 0.5f;
    f32(frame.sp + 0x88) = 0.4f;
    i32(frame.sp) = 0x80;
    i32(frame.sp + 0x10) = 3;
    f32(frame.sp + 0x84) = 0.4f;
    i32(frame.sp + 0xC) = 1;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    int32_t v30 = i32(0x3DC070);
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x30) = 0.3f;
    f32(frame.sp + 0x38) = -0.1f;
    f32(frame.sp + 0x40) = 0.05f;
    f32(frame.sp + 0x48) = 0.25f;
    f32(frame.sp + 0x50) = -1.0f;
    f32(frame.sp + 0x54) = 1.0f;
    f32(frame.sp + 0x58) = -0.4f;
    f32(frame.sp + 0x5C) = 0.85f;
    f32(frame.sp + 0x68) = 0.5f;
    i32(frame.sp + 0x6C) = 0x40;
    i32(frame.sp + 0x70) = 1;
    i32(frame.sp + 0x3C) = 0;
    i32(frame.sp + 0x44) = 0;
    f32(frame.sp + 0x4C) = 0.5f;
    int32_t v52 = call(f_00303308, 0x30C2B8, frame.sp, 0x421DF0 /* "engine fire" */, v30);
    int32_t v55 = i32(v52);
    i32(self + 4) = v52;
    call_at(i32(v55 + 0x2C), 0x30C2D0, v52);
    return ret(call(f_00308560, 0x30C2DC));
}
DECOMP_PORT(0030C170, kDiffNoResult)

// GroundGlowDestroy
static void decomp_0030C2F0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0xF4) = 0;
    i32(self + 0xB4) = 0;
    i32(self + 0x74) = 0;
    i32(self + 0x34) = 0;
    int32_t v12 = call(f_00351320, 0x30C328, i32(self + 0x100));
    i32(self + 0x100) = -1;
    if ((b & 1) == 0) return ret(v12);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0030C2F0, kDiffNoResult)

// GroundGlowStart
static void decomp_0030C368(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    i16(frame.sp + 0x30) = f;
    int32_t v22 = call(f_00310648, 0x30C3AC, self, frame.sp + 0x34);
    int32_t v25 = i32(frame.sp + 0x34);
    if (v22 != 0) {
        int32_t v28 = self + v25 * 0x40;
        i32(v28) = b;
        i32(v28 + 0x34) = 1;
        f32(v28 + 0x38) = call_f(f_002114D0, 0x30C3CC);
        i32(v28 + 0x3C) = 0;
        Num r35 = f32(e + 8);
        Num r37 = f32(d + 8);
        Num r39 = f32(d + 4);
        Num r40 = f32(e);
        Num r41 = f32(e + 4);
        Num r43 = f32(d);
        int32_t v51 = i32(0x3DC068);
        int32_t v53 = i32(0x3DC06C);
        Num r54 = f32(c) + r43 + r40;
        Num r55 = f32(c + 4) + r39 + r41;
        Num r56 = f32(c + 8) + r37 + r35;
        f32(frame.sp) = r54;
        f32(frame.sp + 4) = r55;
        f32(frame.sp + 8) = r56;
        Num r60 = r56 + r35 * -2.0f;
        Num r61 = r54 + r40 * -2.0f;
        Num r62 = r55 + r41 * -2.0f;
        Num r63 = r43 * -2.0f;
        f32(frame.sp + 0x20) = r60;
        Num r64 = r39 * -2.0f;
        f32(frame.sp + 0x18) = r61;
        Num r65 = r37 * -2.0f;
        f32(frame.sp + 0x1C) = r62;
        f32(frame.sp + 0x24) = r61 + r63;
        f32(frame.sp + 0x28) = r62 + r64;
        f32(frame.sp + 0x2C) = r60 + r65;
        f32(frame.sp + 0xC) = r54 + r63;
        f32(frame.sp + 0x10) = r55 + r64;
        f32(frame.sp + 0x14) = r56 + r65;
        call(f_002117E8, 0x30C4A8, v51, v53);
        call(f_00212600, 0x30C4B4, frame.sp + 0x30, frame.sp);
        f32(frame.sp + 4) = f32(frame.sp + 4) + 0.03f;
        int32_t v84 = i32(frame.sp + 8);
        u64(v28 + 4) = u64(frame.sp);
        i32(v28 + 0xC) = v84;
        call(f_00212600, 0x30C4E4, frame.sp + 0x30, frame.sp + 0xC);
        f32(frame.sp + 0x10) = f32(frame.sp + 0x10) + 0.03f;
        int32_t v93 = i32(frame.sp + 0x14);
        u64(v28 + 0x10) = u64(frame.sp + 0xC);
        i32(v28 + 0x18) = v93;
        call(f_00212600, 0x30C514, frame.sp + 0x30, frame.sp + 0x18);
        f32(frame.sp + 0x1C) = f32(frame.sp + 0x1C) + 0.03f;
        int32_t v102 = i32(frame.sp + 0x20);
        u64(v28 + 0x1C) = u64(frame.sp + 0x18);
        i32(v28 + 0x24) = v102;
        call(f_00212600, 0x30C544, frame.sp + 0x30, frame.sp + 0x24);
        f32(frame.sp + 0x28) = f32(frame.sp + 0x28) + 0.03f;
        int32_t v110 = i32(frame.sp + 0x2C);
        u64(v28 + 0x28) = u64(frame.sp + 0x24);
        i32(v28 + 0x30) = v110;
        v22 = call(f_002117F0, 0x30C570);
    }
    return ret(v22);
}
DECOMP_PORT(0030C368, 0)

// RingFireDestroy
static void decomp_0030C598(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v8 = i32(self + 0x138);
    int32_t i = 0;
    if (v8 <= 0) {
        v11 = b & 1;
        i32(self + 0x138) = 0;
    } else {
        v11 = b & 1;
        for (;;) {
            int32_t v16 = i * 0x9C;
            ++i;
            call(f_003102E0, 0x30C5DC, kKeep, v16 + self);
            v8 = i < i32(self + 0x138);
            if (v8 == 0) {
                i32(self + 0x138) = 0;
                break;
            }
        }
    }
    if (v11 == 0) return ret(v8);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0030C598, kDiffNoResult)

// RingFireMake
static void decomp_0030C630(void) {
    Frame frame(0xF0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    call(f_00303120, 0x30C66C, frame.sp);
    f32(frame.sp + 4) = 1.0f;
    f32(frame.sp + 0x80) = 0.2f;
    i32(frame.sp + 0x10) = 3;
    f32(frame.sp + 8) = 1.0f;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp) = 0xA0;
    f32(frame.sp + 0x84) = 0.2f;
    f32(frame.sp + 0x88) = 0.2f;
    i32(frame.sp + 0xC) = 1;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    int32_t v37 = i32(0x3DC070);
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x38) = -0.05f;
    f32(frame.sp + 0x44) = 0.2f;
    f32(frame.sp + 0x48) = 0.75f;
    f32(frame.sp + 0x4C) = 0.35f;
    f32(frame.sp + 0x50) = -3.0f;
    f32(frame.sp + 0x54) = 3.0f;
    f32(frame.sp + 0x58) = -0.4f;
    f32(frame.sp + 0x5C) = 0.6f;
    i32(frame.sp + 0x6C) = 0x40;
    i32(frame.sp + 0x70) = 1;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x34) = 0;
    f32(frame.sp + 0x3C) = 0.75f;
    f32(frame.sp + 0x68) = 1.0f;
    i32(b) = call(f_00303308, 0x30C78C, frame.sp, 0x421E48 /* "ring fire" */, v37);
    int32_t v70 = to_int(x0 * 4.0f);
    int32_t v72 = 0xB >= v70 ? v70 : 0xC;
    int32_t v74 = 1 < v72 ? v72 : 1;
    Num r77 = 6.2831855f / to_float(v74);
    Num r81 = call_f(f_0039BB28, 0x30C7E4, r77);
    Num r86 = call_f(f_0039BD68, 0x30C7F0, r77);
    f32(frame.sp + 0x10) = r81;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp) = r81;
    f32(frame.sp + 4) = r86;
    f32(frame.sp + 0xC) = -r86;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    uint64_t v89 = u64(c + 8);
    uint64_t v90 = u64(c + 0x10);
    uint64_t v91 = u64(c + 0x18);
    u64(frame.sp + 0x30) = u64(c);
    u64(frame.sp + 0x38) = v89;
    u64(frame.sp + 0x40) = v90;
    u64(frame.sp + 0x48) = v91;
    int32_t v92 = i32(c + 0x20);
    i32(frame.sp + 0x50) = v92;
    int32_t i = 0;
    if (v74 > 0) {
        for (;;) {
            int32_t v100 = i * 0xC;
            Num r103 = f32(frame.sp + 0x40);
            ++i;
            v92 = v100 + b + 4;
            f32(v92) = f32(c + 0x24) + f32(frame.sp + 0x3C) * x0;
            f32(v92 + 4) = f32(c + 0x28) + r103 * x0;
            f32(v92 + 8) = f32(c + 0x2C) + f32(frame.sp + 0x44) * x0;
            Num r114 = f32(frame.sp + 0x30);
            Num r115 = f32(frame.sp);
            Num r116 = f32(frame.sp + 4);
            Num r117 = f32(frame.sp + 8);
            Num r118 = f32(frame.sp + 0xC);
            Num r119 = f32(frame.sp + 0x10);
            Num r120 = f32(frame.sp + 0x14);
            Num r121 = f32(frame.sp + 0x3C);
            Num r122 = f32(frame.sp + 0x48);
            Num r123 = f32(frame.sp + 0x18);
            Num r127 = f32(frame.sp + 0x1C);
            Num r131 = f32(frame.sp + 0x20);
            Num r135 = f32(frame.sp + 0x34);
            Num r136 = f32(frame.sp + 0x40);
            Num r137 = f32(frame.sp + 0x4C);
            Num r138 = f32(frame.sp + 0x38);
            Num r142 = f32(frame.sp + 0x44);
            Num r146 = f32(frame.sp + 0x50);
            f32(frame.sp + 0x30) = r114 * r115 + r121 * r116 + r122 * r117;
            f32(frame.sp + 0x3C) = r114 * r118 + r121 * r119 + r122 * r120;
            f32(frame.sp + 0x48) = r114 * r123 + r121 * r127 + r122 * r131;
            f32(frame.sp + 0x34) = r135 * r115 + r136 * r116 + r137 * r117;
            f32(frame.sp + 0x40) = r135 * r118 + r136 * r119 + r137 * r120;
            f32(frame.sp + 0x4C) = r135 * r123 + r136 * r127 + r137 * r131;
            f32(frame.sp + 0x38) = r138 * r115 + r142 * r116 + r146 * r117;
            f32(frame.sp + 0x44) = r138 * r118 + r142 * r119 + r146 * r120;
            f32(frame.sp + 0x50) = r138 * r123 + r142 * r127 + r146 * r131;
            if (i >= v74) break;
        }
    }
    i32(b + 0x94) = v74;
    i32(b + 0x98) = 0;
    return ret(v92);
}
DECOMP_PORT(0030C630, kDiffNoResult)

// RingFireStep
static void decomp_0030C9D0(void) {
    Frame frame(0xA0);
    const int32_t b = arg(1);
    Num r87;
    int32_t v12 = i32(b);
    int32_t v16 = call_at(i32(i32(v12) + 0x14), 0x30CA0C, v12, b);
    Num r19 = f32(b + 0x98);
    Num r24 = r19;
    if (!(0.9999999f < r19)) {
        r87 = r19 + 0.25f;
    } else {
        int32_t v25 = i32(b + 0x94);
        int32_t v26 = 0;
        i32(frame.sp) = 0;
        i32(frame.sp + 4) = 0;
        i32(frame.sp + 8) = 0;
        if (v25 > 0) {
            int32_t v29 = v26 + 1;
            for (;;) {
                int32_t v33 = modulo(v29, v25);
                Num chance = call_f(f_0012F3C8, 0x30CA78, 0, Num(0.0f), Num(1.0f));
                int32_t v42 = i32(b);
                int32_t v45 = v26 * 0xC;
                int32_t v46 = i16(0x406408);
                v26 = v29;
                Num r55 = f32(v45 + b + 0xC);
                Num r56 = f32(v45 + b + 8);
                Num r57 = f32(v45 + b + 4);
                int32_t v61 = i32(i32(v42) + 0x18);
                Num r65 = f32(v33 * 0xC + b + 8);
                Num r66 = f32(v33 * 0xC + b + 4);
                f32(frame.sp + 0x18) = r55 + (f32(v33 * 0xC + b + 0xC) - r55) * chance;
                f32(frame.sp + 0x14) = r56 + (r65 - r56) * chance;
                f32(frame.sp + 0x10) = r57 + (r66 - r57) * chance;
                call_at(v61, 0x30CB08, v42, frame.sp + 0x10, frame.sp, v46, -1, 0xC, v61, Num(1.0f));
                call(f_002EDA58, 0x30CB14, frame.sp + 0x10, frame.sp);
                v25 = i32(b + 0x94);
                v16 = v26 < v25;
                v29 = v26 + 1;
                if (v16 == 0) {
                    r24 = f32(b + 0x98);
                    break;
                }
            }
        }
        r87 = r24 + -0.75f;
    }
    f32(b + 0x98) = r87;
    return ret(v16);
}
DECOMP_PORT(0030C9D0, kDiffNoResult)

// CarFireHeatFromGround
static void decomp_0030CB78(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x40);
    if (v8 != -1) {
        v8 = fire_managers::ground() + v8 * 0x2C;
        if (i32(v8 + 0x28) == 0) {
            i32(self + 0x40) = -1;
        } else {
            int32_t v17 = call(f_002E8768, 0x30CBC0, i32(self + 0x3C));
            v8 = call(f_00310190, 0x30CBD0, self, v17);
            if (v8 != 0) return tail(frame, f_0030D010, self, v17);
        }
    }
    return ret(v8);
}
DECOMP_PORT(0030CB78, kDiffNoResult)

// CarFireSetGround
static void decomp_0030CC08(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v10;
    if (c == 0) {
        v10 = i32(self + 0x3C);
        if (b == v10) {
            int32_t v21 = i32(self + 0x40);
            if (v21 != -1) {
                int32_t v30 = fire_managers::ground() + v21 * 0x2C + 0x28;
                v10 = 0x3E0000;
                if (i32(v30) != 0) {
                    v10 = call(f_00310A48, 0x30CC8C, i32(v10 - 0x3F7C), v21);
                    i32(v30) = 0;
                }
                i32(self + 0x40) = -1;
            }
        }
    } else {
        v10 = -1;
        if (i32(self + 0x40) == -1) return tail(frame, f_0030CE28, self, b);
    }
    return ret(v10);
}
DECOMP_PORT(0030CC08, kDiffNoResult)

// CarFireBoxPlace
static void decomp_0030CCB0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    Num r2 = f32(self);
    if (b != self + 0x30) {
        f32(b) = f32(self + 0x30) * r2 + f32(self + 0x34) * f32(self + 0xC) + f32(self + 0x38) * f32(self + 0x18);
        f32(b + 4) = f32(self + 0x30) * f32(self + 4) + f32(self + 0x34) * f32(self + 0x10) + f32(self + 0x38) * f32(self + 0x1C);
        f32(b + 8) = f32(self + 0x30) * f32(self + 8) + f32(self + 0x34) * f32(self + 0x14) + f32(self + 0x38) * f32(self + 0x20);
    } else {
        Num r4 = f32(self + 0x30);
        Num r5 = f32(b + 4);
        Num r6 = f32(b + 8);
        Num r18 = f32(self + 8);
        Num r19 = f32(self + 0x14);
        Num r20 = f32(self + 0x20);
        f32(self + 0x30) = r4 * r2 + r5 * f32(self + 0xC) + r6 * f32(self + 0x18);
        f32(b + 4) = r4 * f32(self + 4) + r5 * f32(self + 0x10) + r6 * f32(self + 0x1C);
        f32(b + 8) = r4 * r18 + r5 * r19 + r6 * r20;
    }
    f32(b) = f32(b) + f32(self + 0x24);
    f32(b + 4) = f32(b + 4) + f32(self + 0x28);
    f32(b + 8) = f32(b + 8) + f32(self + 0x2C);
    f32(c) = f32(self) * 0.4f;
    f32(c + 4) = f32(self + 4) * 0.4f;
    f32(c + 8) = f32(self + 8) * 0.4f;
    f32(d) = f32(self + 0x18) * 0.75f;
    f32(d + 4) = f32(self + 0x1C) * 0.75f;
    f32(d + 8) = f32(self + 0x20) * 0.75f;
    return ret(self + 0x24);
}
DECOMP_PORT(0030CCB0, kDiffNoResult)

// CarFireReadBox
static void decomp_0030CE28(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    int32_t v79;
    int32_t v80;
    int32_t v82;
    int32_t v22;
    int32_t v23;
    Num r31;
    Num r33;
    Num r35;
    uint64_t v38;
    uint64_t v39;
    uint64_t v40;
    uint64_t v42;
    int32_t v48;
    int32_t v54;
    int32_t v56;
    int32_t v59;
    v14 = call(f_002E8768, 0x30CE58, b);
    v22 = visual_car(b * 4 + 0x3D1C90);
    v23 = call(f_0021C658, 0x30CE74, v22);
    call(f_0034CB98, 0x30CE80, v23, frame.sp);
    r31 = f32(frame.sp);
    r33 = f32(frame.sp + 8);
    r35 = f32(frame.sp + 0x10);
    v38 = u64(v14 + 8);
    v39 = u64(v14 + 0x10);
    v40 = u64(v14 + 0x18);
    u64(self) = u64(v14);
    u64(self + 8) = v38;
    u64(self + 0x10) = v39;
    u64(self + 0x18) = v40;
    v42 = u64(v14 + 0x28);
    u64(self + 0x20) = u64(v14 + 0x20);
    u64(self + 0x28) = v42;
    f32(frame.sp + 0x20) = r31;
    f32(frame.sp + 0x24) = r33;
    f32(frame.sp + 0x28) = r35;
    v48 = i32(frame.sp + 0x28);
    u64(self + 0x30) = u64(frame.sp + 0x20);
    i32(self + 0x38) = v48;
    i32(self + 0x3C) = b;
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0;
    i32(frame.sp + 0x30) = 0;
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp + 0x38) = 0;
    i32(frame.sp + 0x40) = 0;
    i32(frame.sp + 0x44) = 0;
    i32(frame.sp + 0x48) = 0;
    call(f_0030CCB0, 0x30CF58, self, frame.sp + 0x20, frame.sp + 0x30, frame.sp + 0x40);
    v54 = fire_managers::ground();
    i16(frame.sp + 0x50) = u16(v14 + 0x30);
    v56 = call(f_00310C70, 0x30CF70, v54);
    v59 = v56;
    if (v59 != 0) {
        v56 = call(f_0030B3D0, 0x30CF94, kKeep, v59, frame.sp + 0x20, frame.sp + 0x30, frame.sp + 0x40, frame.sp + 0x50);
        if (v56 != 0) {
            f32(v59 + 0x24) = 20.0f;
            v79 = fire_managers::glow();
            v80 = i16(frame.sp + 0x50);
            v82 = ((v59 - v54) * (int32_t)0xBA2E8BA3u) >> 2;
            i32(v59 + 0x28) = 1;
            v56 = call(f_0030C368, 0x30CFE8, v79, v82, v59, v59 + 0xC, v59 + 0x18, v80);
            goto L30CFE8;
        }
    }
    v82 = -1;
L30CFE8:
    i32(self + 0x40) = v82;
    return ret(v56);
}
DECOMP_PORT(0030CE28, kDiffNoResult)

// CarFireBoxCopy
static void decomp_0030D010(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v15 = u64(b + 8);
    uint64_t v16 = u64(b + 0x10);
    uint64_t v17 = u64(b + 0x18);
    u64(self) = u64(b);
    u64(self + 8) = v15;
    u64(self + 0x10) = v16;
    u64(self + 0x18) = v17;
    uint64_t v19 = u64(b + 0x28);
    u64(self + 0x20) = u64(b + 0x20);
    u64(self + 0x28) = v19;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x10) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x20) = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0;
    call(f_0030CCB0, 0x30D0D4, self, frame.sp, frame.sp + 0x10, frame.sp + 0x20);
    int32_t v27 = i32(self + 0x40);
    int32_t v34 = fire_managers::ground();
    i16(frame.sp + 0x30) = u16(b + 0x30);
    int32_t v40 = v34 + v27 * 0x2C;
    int32_t v42 = call(f_0030B3D0, 0x30D110, kKeep, v40, frame.sp, frame.sp + 0x10, frame.sp + 0x20, frame.sp + 0x30);
    if (v42 != 0) {
        call(f_00310A48, 0x30D124, fire_managers::glow(), v27);
        v42 = call(f_0030C368, 0x30D140, fire_managers::glow(), v27, v40, v40 + 0xC, v40 + 0x18, i16(frame.sp + 0x30));
    }
    return ret(v42);
}
DECOMP_PORT(0030D010, kDiffNoResult)

// ObjectFireDestroy
static void decomp_0030D160(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 4);
    if (v7 != 0) call_at(i32(i32(v7) + 8), 0x30D190, v7, 3);
    int32_t v17 = i32(self);
    int32_t v18 = b & 1;
    if (v17 != 0) {
        call_at(i32(i32(v17) + 8), 0x30D1AC, v17, 3);
        v18 = b & 1;
    }
    i32(self + 0x2808) = 0;
    i32(self + 0x28EC) = 0;
    i32(self + 0x2D70) = 0;
    if (v18 == 0) return ret(v18);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0030D160, kDiffNoResult)

// ObjectFireReset
static void decomp_0030D1F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v6 = i32(self);
    if (v6 == 0) {
        v13 = i32(self + 4);
    } else {
        call_at(i32(i32(v6) + 0xC), 0x30D21C, v6);
        v13 = i32(self + 4);
    }
    if (v13 != 0) call_at(i32(i32(v13) + 0xC), 0x30D238, v13);
    call(f_0030FB50, 0x30D240, self);
    call(f_0030FB18, 0x30D248, self);
    return tail(frame, f_0030F930, self);
}
DECOMP_PORT(0030D1F0, kDiffNoResult)

// ObjectFireUpdate
static void decomp_0030D260(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r9 = call_f(f_002114D0, 0x30D278);
    int32_t v10 = i32(self);
    if (v10 != 0) call_at(i32(i32(v10) + 0x14), 0x30D294, v10, r9);
    int32_t v19 = i32(self + 4);
    Num r20 = r9;
    if (v19 != 0) {
        call_at(i32(i32(v19) + 0x14), 0x30D2B0, v19, r9);
        r20 = r9;
    }
    call(f_0030D880, 0x30D2BC, self, r20);
    return tail(frame, f_0030F860, self);
}
DECOMP_PORT(0030D260, kDiffNoResult)

// ObjectFireDraw
static void decomp_0030D2D8(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v6 = i32(self);
    if (v6 == 0) {
        v10 = i32(self + 4);
    } else {
        v7 = call(f_00303160, 0x30D2FC, v6);
        v10 = i32(self + 4);
    }
    if (v10 == 0) return ret(v7);
    return tail(frame, f_00303160, v10);
}
DECOMP_PORT(0030D2D8, kDiffNoResult)

// ObjectFireAdd
static void decomp_0030D320(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    if ((d & 0x40) == 0) return tail(f_0030FDB0, self, b, c, d);
    return tail(f_0030D740, self, b, c);
}
DECOMP_PORT(0030D320, kDiffNoResult)

// ObjectFireLight
static void decomp_0030D340(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = call(f_0030FF90, 0x30D354, self, b);
    int32_t v10 = v7;
    if (v10 != 0) {
        v7 = i32(v10 + 0x24);
        if (v7 == 0) return tail(frame, f_0030FC30, self, v10);
    }
    return ret(v7);
}
DECOMP_PORT(0030D340, 0)

// ObjectFirePutOut
static void decomp_0030D390(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = call(f_0030FED0, 0x30D3A4, self, b);
    if (v7 == 0) return ret(v7);
    return tail(frame, f_0030FC10, self, v7);
}
DECOMP_PORT(0030D390, 0)

// ObjectFireMakeBoth
static void decomp_0030D3D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0030D3F8, 0x30D3E4, self);
    return tail(frame, f_0030D5A8, self);
}
DECOMP_PORT(0030D3D0, kDiffNoResult)

// ObjectFireMakeBox
static void decomp_0030D3F8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0x2808);
    if (v7 > 0) {
        call(f_00303120, 0x30D420, frame.sp);
        f32(frame.sp + 0x80) = 0.2f;
        f32(frame.sp + 8) = 1.0f;
        i32(frame.sp + 0x10) = 3;
        f32(frame.sp + 4) = 0.65f;
        i32(frame.sp + 0x14) = 0;
        i32(frame.sp) = slot_count() * 0x80;
        f32(frame.sp + 0x84) = 0.2f;
        f32(frame.sp + 0x88) = 0.2f;
        i32(frame.sp + 0xC) = 1;
        u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
        i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
        f32(frame.sp + 0x80) = 1.0f;
        int32_t v33 = i32(0x3DC070);
        f32(frame.sp + 0x88) = 1.0f;
        f32(frame.sp + 0x84) = 1.0f;
        u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
        i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
        f32(frame.sp + 0x38) = -0.05f;
        f32(frame.sp + 0x3C) = 0.75f;
        f32(frame.sp + 0x40) = 0.05f;
        f32(frame.sp + 0x44) = 0.2f;
        f32(frame.sp + 0x48) = 0.65f;
        f32(frame.sp + 0x4C) = 0.4f;
        f32(frame.sp + 0x50) = -3.0f;
        f32(frame.sp + 0x54) = 3.0f;
        f32(frame.sp + 0x58) = -0.4f;
        f32(frame.sp + 0x5C) = 0.6f;
        f32(frame.sp + 0x68) = 0.7f;
        i32(frame.sp + 0x6C) = 0x40;
        i32(frame.sp + 0x70) = 1;
        i32(frame.sp + 0x30) = 0;
        i32(frame.sp + 0x34) = 0;
        int32_t v60 = call(f_00303308, 0x30D56C, frame.sp, 0x421E80 /* "object fire" */, v33);
        int32_t v63 = i32(v60);
        i32(self) = v60;
        call_at(i32(v63 + 0x2C), 0x30D584, v60);
        v7 = call(f_00308560, 0x30D590);
    }
    return ret(v7);
}
DECOMP_PORT(0030D3F8, kDiffNoResult)

// ObjectFireMakeBarrel
static void decomp_0030D5A8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0x2D70);
    if (v7 > 0) {
        call(f_00303120, 0x30D5D0, frame.sp);
        int32_t v24 = i32(self + 0x2D70);
        f32(frame.sp + 0x80) = 0.1f;
        f32(frame.sp + 4) = 0.9f;
        f32(frame.sp + 8) = 1.0f;
        i32(frame.sp + 0x14) = 0;
        f32(frame.sp + 0x88) = 0.1f;
        i32(frame.sp + 0x10) = 3;
        i32(frame.sp) = v24 * 8;
        f32(frame.sp + 0x84) = 0.2f;
        i32(frame.sp + 0xC) = 1;
        u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
        i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
        f32(frame.sp + 0x80) = 1.0f;
        int32_t v37 = i32(0x3DC070);
        f32(frame.sp + 0x88) = 1.0f;
        f32(frame.sp + 0x84) = 1.0f;
        u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
        i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
        f32(frame.sp + 0x38) = -0.05f;
        f32(frame.sp + 0x44) = 0.2f;
        f32(frame.sp + 0x4C) = 0.4f;
        f32(frame.sp + 0x50) = -3.0f;
        f32(frame.sp + 0x54) = 3.0f;
        f32(frame.sp + 0x58) = -0.35f;
        f32(frame.sp + 0x5C) = 0.75f;
        f32(frame.sp + 0x68) = 1.0f;
        i32(frame.sp + 0x6C) = 0x40;
        i32(frame.sp + 0x70) = 1;
        i32(frame.sp + 0x30) = 0;
        i32(frame.sp + 0x34) = 0;
        f32(frame.sp + 0x3C) = 0.75f;
        f32(frame.sp + 0x48) = 0.4f;
        int32_t v55 = call(f_00303308, 0x30D704, frame.sp, 0x421E90 /* "barrel fire" */, v37);
        int32_t v58 = i32(v55);
        i32(self + 4) = v55;
        call_at(i32(v58 + 0x2C), 0x30D71C, v55);
        v7 = call(f_00308560, 0x30D728);
    }
    return ret(v7);
}
DECOMP_PORT(0030D5A8, kDiffNoResult)

// ObjectFireAddBarrel
static void decomp_0030D740(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v9;
    int32_t v4 = i32(self + 0x2D70);
    if (v4 < 0x20) {
        Num r18 = f32(c + 4);
        Num r20 = f32(c);
        Num r24 = f32(c + 0x14);
        Num r26 = f32(c + 0x10);
        Num r38 = f32(c + 0xC);
        f32(frame.sp + 4) = f32(c + 8);
        int32_t v43 = self + v4 * 0x24 + 0x28F0;
        f32(frame.sp + 0x28) = (r26 + r24) * 0.5f;
        Num r44 = (r18 - r20 + r24 - r26) * 0.25f;
        f32(frame.sp + 0x20) = (r20 + r18) * 0.5f;
        f32(frame.sp + 0x24) = r38;
        f32(frame.sp) = r20;
        f32(frame.sp + 8) = r26;
        f32(frame.sp + 0x10) = r18;
        f32(frame.sp + 0x14) = r38;
        f32(frame.sp + 0x18) = r24;
        i32(v43) = b;
        int32_t v49 = i32(frame.sp + 0x28);
        u64(v43 + 4) = u64(frame.sp + 0x20);
        i32(v43 + 0xC) = v49;
        int32_t v53 = i32(self + 0x2D70);
        i32(v43 + 0x20) = 0;
        Num r54 = sqrt(r44 * r44) - 0.2f;
        v9 = v53 + 1;
        i32(self + 0x2D70) = v9;
        f32(v43 + 0x10) = r54;
        Num r56 = f32(c + 0xC);
        i32(v43 + 0x1C) = 0;
        f32(v43 + 0x14) = r56 - 0.4f;
        f32(v43 + 0x18) = r54 * r54 / 0.25f;
    } else {
        v9 = 1;
        if (i32(0x4AEF8C) == 0) {
            i32(0x4AEF8C) = v9;
            v9 = call(f_00331E48, 0x30D780, 0x421EA0, 0x421ED0 /* "fire: exceeded MAX_BARRELS" */, c, v4);
        }
    }
    return ret(v9);
}
DECOMP_PORT(0030D740, kDiffNoResult)

// ObjectFireHeatAt
static void decomp_0030D880(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v79;
    int32_t v59;
    i32(frame.sp) = slots(self) + slot_count() * kSlotSize;
    int32_t v8 = slots(self);
    int32_t v13 = (uint32_t)v8 < (uint32_t)i32(frame.sp);
    if (v13 != 0) {
        int32_t v26 = i32(v8);
        for (;;) {
            int32_t v27 = v8 + 0x38;
            if (v26 != 0) {
                Num r30 = x0 - f32(v8 + 4);
                if (!(f32(self + 0x2D74) < r30)) {
                    int32_t v35 = v26 + 0x20;
                    int32_t v36 = 0;
                    v27 = v8 + 0x38;
                    int32_t v37 = v8 + 0xC;
                    int32_t v38 = v8 + 8;
                    for (;;) {
                        if (((i32(v35) >> (v36 & 0x1F)) & 1) == 0) {
                            v59 = i32(v35);
                        } else {
                            Num r42 = f32(v38);
                            int32_t v44 = to_int(r42);
                            int32_t v45 = v36 * 8;
                            if (v44 > 0) {
                                call(f_0030DF20, 0x30D980, self, i32(v8), v36, v44);
                                r42 = f32(v38);
                            }
                            f32(v38) = r42 + (f32(v37 + v45) - to_float(v44));
                            v59 = i32(v35);
                        }
                        int32_t v60 = v36 + 1;
                        if (((v59 >> (v60 & 0x1F)) & 1) == 0) {
                            v79 = i32(v35);
                        } else {
                            Num r63 = f32(v38 + 8);
                            int32_t v65 = to_int(r63);
                            if (v65 > 0) {
                                call(f_0030DF20, 0x30D9E4, self, i32(v8), v60, v65);
                                r63 = f32(v38 + 8);
                            }
                            f32(v38 + 8) = r63 + (f32(v37 + v60 * 8) - to_float(v65));
                            v79 = i32(v35);
                        }
                        int32_t v80 = v36 + 2;
                        if (((v79 >> (v80 & 0x1F)) & 1) == 0) {
                            v36 += 3;
                        } else {
                            Num r83 = f32(v38 + 0x10);
                            int32_t v85 = to_int(r83);
                            if (v85 > 0) {
                                call(f_0030DF20, 0x30DA48, self, i32(v8), v80, v85);
                                r83 = f32(v38 + 0x10);
                            }
                            f32(v38 + 0x10) = r83 + (f32(v37 + v80 * 8) - to_float(v85));
                            v36 += 3;
                        }
                        v38 += 0x18;
                        if (v36 >= 6) {
                            f32(i32(i32(v8)) + 0x44) = max(0.0f, min(r30 * 0.4f, 1.0f)) * -0.57f + 1.0f;
                            break;
                        }
                    }
                } else {
                    int32_t v33 = i32(self + kBurning);
                    v27 = v8 + 0x38;
                    i32(v26 + 0x24) = 2;
                    i32(v8) = 0;
                    i32(self + kBurning) = v33 - 1;
                }
            }
            v8 = v27;
            v13 = (uint32_t)v8 < (uint32_t)i32(frame.sp);
            if (v13 == 0) break;
            v26 = i32(v8);
        }
    }
    return ret(v13);
}
DECOMP_PORT(0030D880, kDiffNoResult)

// BarrelFireSpew
static void decomp_0030DB10(void) {
    Frame frame(0xC0);
    const int32_t b = arg(1);
    int32_t v9 = i32(b + 0x20);
    if (v9 == 0) {
        int32_t v11 = i32(b);
        int32_t v14 = call(f_00213E80, 0x30DB48, v11);
        Num r20 = f32(b + 0x10);
        Num r22 = f32(b + 0x14);
        f32(frame.sp + 4) = 1.0f;
        i32(frame.sp) = 0;
        Num r25 = r22 + r20;
        i32(frame.sp + 8) = 0;
        i16(frame.sp + 0x20) = v14;
        Num r28 = f32(v11 + 0x10);
        Num r29 = f32(v11 + 0x28);
        i32(frame.sp + 0x60) = 0;
        f32(frame.sp + 0x10) = r29 + r28 * r25;
        f32(frame.sp + 0x14) = f32(v11 + 0x2C) + f32(v11 + 0x14) * r25;
        f32(frame.sp + 0x18) = f32(v11 + 0x30) + f32(v11 + 0x18) * r25;
        v9 = call(f_00212500, 0x30DBC8, frame.sp + 0x20, frame.sp + 0x10, frame.sp, frame.sp + 0x60);
        Num r42 = f32(frame.sp);
        if (v9 != 0) {
            v9 = 0x3E0000;
            if (f32(v11 + 0x10) * r42 + f32(v11 + 0x14) * f32(frame.sp + 4) + f32(v11 + 0x18) * f32(frame.sp + 8) < 0.1f) {
                Num r55 = f32(b + 0x10);
                int32_t v56 = i32(v9 - 0x3F80);
                Num r57 = r55 + r55;
                i32(frame.sp + 0x34) = 0;
                i16(frame.sp + 0x50) = u16(frame.sp + 0x20);
                f32(frame.sp + 0x48) = r57;
                f32(frame.sp + 0x30) = r57;
                i32(frame.sp + 0x38) = 0;
                i32(frame.sp + 0x40) = 0;
                i32(frame.sp + 0x44) = 0;
                int32_t v60 = call(f_00310C70, 0x30DC40, v56);
                if (v60 != 0 && call(f_0030B3D0, 0x30DC64, kKeep, v60, frame.sp + 0x10, frame.sp + 0x30, frame.sp + 0x40, frame.sp + 0x50) != 0) {
                    f32(v60 + 0x24) = 10.0f;
                    int32_t v84 = fire_managers::glow();
                    int32_t v85 = i16(frame.sp + 0x50);
                    i32(v60 + 0x28) = 1;
                    call(f_0030C368, 0x30DCAC, v84, ((v60 - v56) * (int32_t)0xBA2E8BA3u) >> 2, v60, v60 + 0xC, v60 + 0x18, v85);
                }
                v9 = 1;
                i32(b + 0x20) = 1;
            }
        }
    }
    return ret(v9);
}
DECOMP_PORT(0030DB10, kDiffNoResult)

// ObjectFireMeasure
static void decomp_0030DCD0(void) {
    Frame frame(0xD0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    call(f_003A5FD0, 0x30DD00, frame.sp + 0x60, 0, 8);
    Num r22 = f32(d + 0x18);
    Num r24 = f32(d + 0xC);
    f32(frame.sp + 0x60) = f32(d + 0x14) - f32(d + 8);
    f32(frame.sp + 0x64) = r22 - r24;
    call(f_003A5FD0, 0x30DD30, frame.sp + 0x68, 0, 8);
    Num r34 = f32(d + 0x18);
    Num r36 = f32(d + 0xC);
    f32(frame.sp + 0x68) = f32(d + 0x14) - f32(d + 8);
    f32(frame.sp + 0x6C) = r34 - r36;
    call(f_003A5FD0, 0x30DD60, frame.sp + 0x70, 0, 8);
    Num r46 = f32(d + 0x18);
    Num r48 = f32(d + 0xC);
    f32(frame.sp + 0x70) = f32(d + 0x10) - f32(d + 4);
    f32(frame.sp + 0x74) = r46 - r48;
    call(f_003A5FD0, 0x30DD90, frame.sp + 0x78, 0, 8);
    Num r58 = f32(d + 0x18);
    Num r60 = f32(d + 0xC);
    f32(frame.sp + 0x78) = f32(d + 0x10) - f32(d + 4);
    f32(frame.sp + 0x7C) = r58 - r60;
    call(f_003A5FD0, 0x30DDC0, frame.sp + 0x80, 0, 8);
    Num r70 = f32(d + 0x14);
    Num r72 = f32(d + 8);
    f32(frame.sp + 0x80) = f32(d + 0x10) - f32(d + 4);
    f32(frame.sp + 0x84) = r70 - r72;
    call(f_003A5FD0, 0x30DDF0, frame.sp + 0x88, 0, 8);
    Num r78 = f32(d + 8);
    int32_t v79 = c * 8;
    int32_t v83 = frame.sp + v79 + 4;
    Num r84 = f32(d + 0x14);
    int32_t v90 = b + v79;
    f32(frame.sp + 0x88) = f32(d + 0x10) - f32(d + 4);
    f32(frame.sp + 0x8C) = r84 - r78;
    u64(frame.sp + 0x30) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x40) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x48) = u64(frame.sp + 0x78);
    u64(frame.sp + 0x50) = u64(frame.sp + 0x80);
    u64(frame.sp + 0x58) = u64(frame.sp + 0x88);
    u64(frame.sp) = u64(frame.sp + 0x30);
    u64(frame.sp + 8) = u64(frame.sp + 0x38);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x40);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x58);
    f32(v90 + 0xC) = f32(frame.sp + v79) * f32(v83) / 2.25f;
    i32(v90 + 8) = 0;
    return ret(v83);
}
DECOMP_PORT(0030DCD0, kDiffNoResult)

// ObjectFireSurfacePoint
static void decomp_0030DF20(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v26;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    int32_t v18 = i32(b + 0xC);
    u64(frame.sp + 0x10) = u64(b + 4);
    i32(frame.sp + 0x18) = v18;
    uint64_t v20 = u64(b + 0x10);
    int32_t v21 = i32(b + 0x18);
    u64(frame.sp + 0x20) = v20;
    i32(frame.sp + 0x28) = v21;
    if ((uint32_t)c >= (uint32_t)6) {
        v26 = call(f_00331DF0, 0x30E004, 0x421EF0 /* "fire: unexpected rect surface idx %d" */, c, c, v20);
    } else {
        v26 = 0x421F20;
        if (c == 1) {
            f32(frame.sp + 0x10) = f32(frame.sp + 0x20);
        } else if (c == 2) {
            f32(frame.sp + 0x24) = f32(frame.sp + 0x14);
        } else if (c == 3) {
            f32(frame.sp + 0x14) = f32(frame.sp + 0x24);
        } else if (c == 4) {
            f32(frame.sp + 0x28) = f32(frame.sp + 0x18);
        } else if (c == 5) {
            f32(frame.sp + 0x18) = f32(frame.sp + 0x28);
        } else {
            f32(frame.sp + 0x20) = f32(frame.sp + 0x10);
        }
    }
    int32_t v39 = 0;
    if (d > 0) {
        Num r42 = f32(frame.sp + 0x10);
        for (;;) {
            f32(frame.sp + 0x30) = call_f(f_0012F3C8, 0x30E024, 0, r42, Num(f32(frame.sp + 0x20)));
            f32(frame.sp + 0x34) = call_f(f_0012F3C8, 0x30E038, 0, Num(f32(frame.sp + 0x14)), Num(f32(frame.sp + 0x24)));
            Num chance = call_f(f_0012F3C8, 0x30E04C, 0, Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x28)));
            int32_t v60 = i32(b);
            f32(frame.sp + 0x38) = chance;
            Num r64 = f32(frame.sp + 0x30);
            Num r74 = f32(frame.sp + 0x34);
            Num r78 = r64 * f32(v60 + 0xC) + r74 * f32(v60 + 0x18) + chance * f32(v60 + 0x24);
            Num r82 = r64 * f32(v60 + 4) + r74 * f32(v60 + 0x10) + chance * f32(v60 + 0x1C);
            Num r86 = r64 * f32(v60 + 8) + r74 * f32(v60 + 0x14) + chance * f32(v60 + 0x20);
            f32(frame.sp + 0x30) = r82;
            f32(frame.sp + 0x34) = r86;
            f32(frame.sp + 0x38) = r78;
            int32_t v87 = i16(0x406408);
            int32_t v89 = i32(self);
            int32_t v94 = i32(i32(v89) + 0x18);
            f32(frame.sp + 0x30) = r82 + f32(v60 + 0x28);
            f32(frame.sp + 0x34) = r86 + f32(v60 + 0x2C);
            f32(frame.sp + 0x38) = r78 + f32(v60 + 0x30);
            call_at(v94, 0x30E108, v89, frame.sp + 0x30, frame.sp, v87, -1, v60 + 0x28, Num(1.0f));
            if (call(f_002E8718, 0x30E110, 5) != 0) {
                ++v39;
            } else {
                call(f_002EDA58, 0x30E124, frame.sp + 0x30, frame.sp);
                ++v39;
            }
            v26 = v39 < d;
            r42 = f32(frame.sp + 0x10);
            if (v26 == 0) break;
        }
    }
    return ret(v26);
}
DECOMP_PORT(0030DF20, kDiffNoResult)

// ObjectFireSpew
static void decomp_0030E158(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t i = 0;
    int32_t v21 = i32(b);
    i32(frame.sp) = 0;
    int32_t v22 = v21 + 4;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    if (c > 0) {
        int32_t v23 = v21 + 0x28;
        Num r26 = f32(b + 0x10);
        for (;;) {
            ++i;
            Num chance = call_f(f_0012F3C8, 0x30E1D8, 0, Num(-r26), r26);
            Num r32 = f32(b + 0x10);
            Num r38 = sqrt(r32 * r32 - chance * chance);
            Num chance2 = call_f(f_0012F3C8, 0x30E1FC, 0, Num(-r38), r38);
            Num r47 = f32(b + 4) + chance;
            Num r48 = f32(b + 8);
            Num r49 = f32(b + 0xC) + chance2;
            int32_t v50 = i32(self + 4);
            f32(frame.sp + 0x14) = r48;
            f32(frame.sp + 0x10) = r47;
            f32(frame.sp + 0x18) = r49;
            int32_t v54 = i16(0x406408);
            Num r60 = r47 * f32(v22) + r48 * f32(v22 + 0xC) + r49 * f32(v22 + 0x18);
            Num r66 = r47 * f32(v22 + 4) + r48 * f32(v22 + 0x10) + r49 * f32(v22 + 0x1C);
            int32_t v70 = i32(v50);
            Num r73 = r47 * f32(v22 + 8) + r48 * f32(v22 + 0x14) + r49 * f32(v22 + 0x20);
            f32(frame.sp + 0x10) = r60;
            f32(frame.sp + 0x14) = r66;
            f32(frame.sp + 0x18) = r73;
            int32_t v77 = i32(v70 + 0x18);
            f32(frame.sp + 0x10) = r60 + f32(v22 + 0x24);
            f32(frame.sp + 0x14) = r66 + f32(v23 + 4);
            f32(frame.sp + 0x18) = r73 + f32(v23 + 8);
            call_at(v77, 0x30E2C4, v50, frame.sp + 0x10, frame.sp, v54, -1, Num(1.0f));
            call(f_002EDA58, 0x30E2D0, frame.sp + 0x10, frame.sp);
            v21 = i < c;
            if (v21 == 0) break;
            r26 = f32(b + 0x10);
        }
    }
    return ret(v21);
}
DECOMP_PORT(0030E158, kDiffNoResult)

// BackfireDestroy
static void decomp_0030E310(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00351320, 0x30E330, i32(self + 0x1E04));
    int32_t v14 = call(f_00351320, 0x30E338, i32(self + 0x1E08));
    if ((b & 1) == 0) return ret(v14);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0030E310, kDiffNoResult)

// BackfireDraw
static void decomp_0030E368(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 0x1E00);
    if (v7 <= 0) return ret(v7);
    call(f_0034F760, 0x30E390);
    call(f_0034DFE0, 0x30E398, 8);
    Num r26 = call_f(f_0034F4A8, 0x30E3C0, Num(to_float(0 - i32(self + 0x1E0C)) * 3.0769231f));
    call(f_0034F8D0, 0x30E3CC, i32(self + 0x1E08));
    if (call(f_0035DF10, 0x30E3D8, i32(self + 0x1E00) * 4) != 0) {
        call(f_0030F500, 0x30E3E8, self);
        call(f_00361BC8, 0x30E3F0);
    }
    call(f_0034F888, 0x30E3F8);
    call(f_0034F8D0, 0x30E400, i32(self + 0x1E04));
    if (call(f_0035DF10, 0x30E40C, i32(self + 0x1E00) * 8) != 0) {
        call(f_0030F478, 0x30E41C, self);
        call(f_00361BC8, 0x30E424);
    }
    call(f_0034F888, 0x30E42C);
    call(f_0034F4A8, 0x30E434, r26);
    return tail(frame, f_0034F710);
}
DECOMP_PORT(0030E368, kDiffNoResult)

// BackfireSet
static void decomp_0030E458(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v223;
    int32_t v15 = b * 0x3C + self;
    if (c == 0) {
        v223 = i32(v15 + 0x38);
        if (v223 == 0) return ret(v223);
        int32_t v230 = i32(self + 0x1E00);
        i32(v15 + 0x38) = 0;
        v223 = v230 - 1;
    } else {
        int32_t v17 = call(f_002E8768, 0x30E48C, b);
        Num r23 = f32(v17);
        if (v15 + 0x24 != c + 0x24) {
            f32(v15 + 0x24) = f32(c + 0x24) * r23 + f32(c + 0x28) * f32(v17 + 0xC) + f32(c + 0x2C) * f32(v17 + 0x18);
            f32(v15 + 0x28) = f32(c + 0x24) * f32(v17 + 4) + f32(c + 0x28) * f32(v17 + 0x10) + f32(c + 0x2C) * f32(v17 + 0x1C);
            f32(v15 + 0x2C) = f32(c + 0x24) * f32(v17 + 8) + f32(c + 0x28) * f32(v17 + 0x14) + f32(c + 0x2C) * f32(v17 + 0x20);
        } else {
            Num r24 = f32(c + 0x24);
            Num r25 = f32(v15 + 0x28);
            Num r26 = f32(v15 + 0x2C);
            Num r32 = f32(v17 + 4);
            Num r33 = f32(v17 + 0x1C);
            Num r34 = f32(v17 + 0x10);
            Num r38 = f32(v17 + 8);
            Num r39 = f32(v17 + 0x14);
            Num r40 = f32(v17 + 0x20);
            f32(c + 0x24) = r24 * r23 + r25 * f32(v17 + 0xC) + r26 * f32(v17 + 0x18);
            f32(v15 + 0x28) = r24 * r32 + r25 * r34 + r26 * r33;
            f32(v15 + 0x2C) = r24 * r38 + r25 * r39 + r26 * r40;
        }
        f32(v15 + 0x24) = f32(v15 + 0x24) + f32(v17 + 0x24);
        f32(v15 + 0x28) = f32(v15 + 0x28) + f32(v17 + 0x28);
        f32(v15 + 0x2C) = f32(v15 + 0x2C) + f32(v17 + 0x2C);
        if (v15 != c && v15 != v17) {
            f32(v15) = f32(v17) * f32(c) + f32(v17 + 0xC) * f32(c + 4) + f32(v17 + 0x18) * f32(c + 8);
            f32(v15 + 0xC) = f32(v17) * f32(c + 0xC) + f32(v17 + 0xC) * f32(c + 0x10) + f32(v17 + 0x18) * f32(c + 0x14);
            f32(v15 + 0x18) = f32(v17) * f32(c + 0x18) + f32(v17 + 0xC) * f32(c + 0x1C) + f32(v17 + 0x18) * f32(c + 0x20);
            f32(v15 + 4) = f32(v17 + 4) * f32(c) + f32(v17 + 0x10) * f32(c + 4) + f32(v17 + 0x1C) * f32(c + 8);
            f32(v15 + 0x10) = f32(v17 + 4) * f32(c + 0xC) + f32(v17 + 0x10) * f32(c + 0x10) + f32(v17 + 0x1C) * f32(c + 0x14);
            f32(v15 + 0x1C) = f32(v17 + 4) * f32(c + 0x18) + f32(v17 + 0x10) * f32(c + 0x1C) + f32(v17 + 0x1C) * f32(c + 0x20);
            f32(v15 + 8) = f32(v17 + 8) * f32(c) + f32(v17 + 0x14) * f32(c + 4) + f32(v17 + 0x20) * f32(c + 8);
            f32(v15 + 0x14) = f32(v17 + 8) * f32(c + 0xC) + f32(v17 + 0x14) * f32(c + 0x10) + f32(v17 + 0x20) * f32(c + 0x14);
            f32(v15 + 0x20) = f32(v17 + 8) * f32(c + 0x18) + f32(v17 + 0x14) * f32(c + 0x1C) + f32(v17 + 0x20) * f32(c + 0x20);
        } else {
            Num r161 = f32(v17 + 0xC);
            Num r162 = f32(v17 + 0x18);
            Num r163 = f32(v17);
            Num r164 = f32(c);
            Num r165 = f32(c + 4);
            Num r166 = f32(c + 8);
            Num r167 = f32(c + 0xC);
            Num r171 = f32(c + 0x10);
            Num r172 = f32(c + 0x14);
            Num r173 = f32(c + 0x20);
            Num r177 = f32(c + 0x18);
            Num r178 = f32(c + 0x1C);
            Num r182 = f32(v17 + 4);
            Num r183 = f32(v17 + 0x10);
            Num r184 = f32(v17 + 0x1C);
            Num r185 = f32(v17 + 0x20);
            Num r189 = f32(v17 + 8);
            Num r193 = f32(v17 + 0x14);
            f32(v15) = r163 * r164 + r161 * r165 + r162 * r166;
            f32(v15 + 0xC) = r163 * r167 + r161 * r171 + r162 * r172;
            f32(v15 + 0x18) = r163 * r177 + r161 * r178 + r162 * r173;
            f32(v15 + 4) = r182 * r164 + r183 * r165 + r184 * r166;
            f32(v15 + 0x10) = r182 * r167 + r183 * r171 + r184 * r172;
            f32(v15 + 0x1C) = r182 * r177 + r183 * r178 + r184 * r173;
            f32(v15 + 8) = r189 * r164 + r193 * r165 + r185 * r166;
            f32(v15 + 0x14) = r189 * r167 + r193 * r171 + r185 * r172;
            f32(v15 + 0x20) = r189 * r177 + r193 * r178 + r185 * r173;
        }
        f32(v15 + 0x30) = (call_f(f_002E8648, 0x30E814, Num(-0.35f), Num(0.35f)) + 1.0f) * 0.1625f;
        v223 = call(f_002E8718, 0x30E840, 0x10);
        i8(v15 + 0x34) = v223;
        if (i32(v15 + 0x38) != 0) return ret(v223);
        int32_t v227 = i32(self + 0x1E00);
        i32(v15 + 0x38) = 1;
        v223 = v227 + 1;
    }
    i32(self + 0x1E00) = v223;
    return ret(v223);
}
DECOMP_PORT(0030E458, kDiffNoResult)

// BackfireDrawSide
static void decomp_0030E898(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    Num r5 = x0 + x0;
    Num r12 = f32(e);
    Num r17 = f32(self + 0x1E18);
    Num r21 = f32(d + 8);
    Num r28 = f32(b + 8);
    Num r29 = f32(e + 8);
    Num r30 = to_float(c >> (i32(self + 0x1E10) & 0x1F)) * r17;
    Num r32 = to_float(c & (i32(self + 0x1E0C) - 1)) * r17;
    Num r33 = f32(d + 4);
    Num r34 = -x0;
    Num r36 = r30 - r17;
    Num r37 = f32(e + 4);
    Num r38 = r32 + r17;
    Num r39 = f32(d);
    Num r57 = f32(b) + r39 * r34 + r12 * x0;
    Num r58 = f32(b + 4) + r33 * r34 + r37 * x0;
    f32(frame.sp) = r57;
    Num r61 = r28 + r21 * r34 + r29 * x0;
    Num r63 = x0 * -2.0f;
    f32(frame.sp + 4) = r58;
    Num r66 = r57 + r39 * r5;
    Num r68 = r58 + r33 * r5;
    f32(frame.sp + 8) = r61;
    Num r69 = r61 + r21 * r5;
    Num r70 = r29 * r63;
    f32(frame.sp + 0xC) = r66;
    Num r71 = r12 * r63;
    f32(frame.sp + 0x10) = r68;
    Num r72 = r37 * r63;
    f32(frame.sp + 0x14) = r69;
    f32(frame.sp + 0x2C) = r69 + r70;
    f32(frame.sp + 0x24) = r66 + r71;
    f32(frame.sp + 0x28) = r68 + r72;
    f32(frame.sp + 0x18) = r57 + r71;
    f32(frame.sp + 0x1C) = r58 + r72;
    f32(frame.sp + 0x20) = r61 + r70;
    int32_t v83 = 0;
    if (call(f_00361708, 0x30E9F4, (int32_t)0xC0FFFFFFu, 0, r57, r58, r61, r32, r30) == 0) {
        v83 = 0;
        if (call(f_00361708, 0x30EA20, (int32_t)0xC0FFFFFFu, 0, Num(f32(frame.sp + 0xC)), Num(f32(frame.sp + 0x10)), Num(f32(frame.sp + 0x14)), r38, r30) == 0) {
            v83 = 0;
            if (call(f_00361708, 0x30EA4C, (int32_t)0xC0FFFFFFu, 1, Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)), Num(f32(frame.sp + 0x20)), r32, r36) == 0) v83 = call(f_00361708, 0x30EA78, (int32_t)0xC0FFFFFFu, 1, Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x2C)), r38, r36) == 0;
        }
    }
    return ret(v83);
}
DECOMP_PORT(0030E898, 0)

// BackfireDrawFlame
static void decomp_0030EAA0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    Num r16 = -x0;
    Num r18 = x0 + x0;
    Num r24 = f32(self + 0x1E18);
    Num r34 = f32(b + 0x18);
    Num r36 = to_float(c >> (i32(self + 0x1E10) & 0x1F)) * r24;
    Num r37 = to_float(c & (i32(self + 0x1E0C) - 1)) * r24;
    Num r38 = r36 - r24;
    Num r39 = r37 + r24;
    Num r44 = f32(b + 0x20);
    Num r45 = f32(b + 0x24) + r34 * r16;
    Num r46 = f32(b + 0x1C);
    Num r52 = f32(b + 0x10);
    Num r53 = r45 + f32(b + 0xC) * r18;
    Num r54 = f32(b + 0x14);
    Num r55 = f32(b + 0x2C) + r44 * r16;
    Num r56 = f32(b + 0x28) + r46 * r16;
    f32(frame.sp) = r45;
    Num r61 = r34 * r18;
    Num r63 = r56 + r52 * r18;
    f32(frame.sp + 4) = r56;
    Num r64 = r55 + r54 * r18;
    f32(frame.sp + 8) = r55;
    Num r65 = r46 * r18;
    f32(frame.sp + 0xC) = r53;
    Num r66 = r44 * r18;
    f32(frame.sp + 0x10) = r63;
    f32(frame.sp + 0x14) = r64;
    f32(frame.sp + 0x24) = r53 + r61;
    f32(frame.sp + 0x28) = r63 + r65;
    f32(frame.sp + 0x2C) = r64 + r66;
    f32(frame.sp + 0x18) = r45 + r61;
    f32(frame.sp + 0x1C) = r56 + r65;
    f32(frame.sp + 0x20) = r55 + r66;
    int32_t v79 = 0;
    if (call(f_00361708, 0x30EBF4, (int32_t)0xC0FFFFFFu, 0, r45, r56, r55, r37, r36) == 0) {
        v79 = 0;
        if (call(f_00361708, 0x30EC20, (int32_t)0xC0FFFFFFu, 0, Num(f32(frame.sp + 0xC)), Num(f32(frame.sp + 0x10)), Num(f32(frame.sp + 0x14)), r39, r36) == 0) {
            v79 = 0;
            if (call(f_00361708, 0x30EC4C, (int32_t)0xC0FFFFFFu, 1, Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)), Num(f32(frame.sp + 0x20)), r37, r38) == 0) {
                v79 = 0;
                if (call(f_00361708, 0x30EC78, (int32_t)0xC0FFFFFFu, 1, Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x2C)), r39, r38) == 0) {
                    Num r116 = f32(b);
                    Num r118 = f32(b + 4);
                    Num r120 = f32(b + 8);
                    Num r128 = f32(b + 0x10);
                    Num r129 = f32(b + 0x24) + r116 * r16;
                    Num r131 = f32(b + 0x28) + r118 * r16;
                    Num r132 = f32(b + 0x14);
                    Num r134 = f32(b + 0x2C) + r120 * r16;
                    Num r138 = r129 + f32(b + 0xC) * r18;
                    f32(frame.sp) = r129;
                    Num r139 = r131 + r128 * r18;
                    Num r141 = r134 + r132 * r18;
                    f32(frame.sp + 4) = r131;
                    Num r142 = r120 * r18;
                    f32(frame.sp + 8) = r134;
                    Num r143 = r116 * r18;
                    f32(frame.sp + 0xC) = r138;
                    Num r144 = r118 * r18;
                    f32(frame.sp + 0x10) = r139;
                    f32(frame.sp + 0x14) = r141;
                    f32(frame.sp + 0x2C) = r141 + r142;
                    f32(frame.sp + 0x24) = r138 + r143;
                    f32(frame.sp + 0x28) = r139 + r144;
                    f32(frame.sp + 0x18) = r129 + r143;
                    f32(frame.sp + 0x1C) = r131 + r144;
                    f32(frame.sp + 0x20) = r134 + r142;
                    v79 = 0;
                    if (call(f_00361708, 0x30ED50, (int32_t)0xC0FFFFFFu, 0, r129, r131, r134, r37, r36) == 0) {
                        v79 = 0;
                        if (call(f_00361708, 0x30ED7C, (int32_t)0xC0FFFFFFu, 0, Num(f32(frame.sp + 0xC)), Num(f32(frame.sp + 0x10)), Num(f32(frame.sp + 0x14)), r39, r36) == 0) {
                            v79 = 0;
                            if (call(f_00361708, 0x30EDA8, (int32_t)0xC0FFFFFFu, 1, Num(f32(frame.sp + 0x18)), Num(f32(frame.sp + 0x1C)), Num(f32(frame.sp + 0x20)), r37, r38) == 0) v79 = call(f_00361708, 0x30EDD4, (int32_t)0xC0FFFFFFu, 1, Num(f32(frame.sp + 0x24)), Num(f32(frame.sp + 0x28)), Num(f32(frame.sp + 0x2C)), r39, r38) == 0;
                        }
                    }
                }
            }
        }
    }
    return ret(v79);
}
DECOMP_PORT(0030EAA0, 0)

// ExhaustTorchDestroy
static void decomp_0030EE18(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0021CAF8, 0x30EE3C, 0x30F338);
    int32_t v14 = i32(self);
    int32_t v15 = b & 1;
    if (v14 != 0) {
        call(f_0030E310, 0x30EE50, v14, 3);
        v15 = b & 1;
    }
    if (v15 == 0) return ret(v15);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0030EE18, kDiffNoResult)

// ExhaustTorchDraw
static void decomp_0030EE80(void) {
    const int32_t self = arg(0);
    return tail(f_0030E368, i32(self));
}
DECOMP_PORT(0030EE80, kDiffNoResult)

// ExhaustTorchOnEngine
static void decomp_0030EE88(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v53;
    int32_t v57;
    int32_t v10 = i32(b);
    if (v10 >= 0) {
        int32_t v13 = call(f_002E87B0, 0x30EEBC);
        int32_t v16 = i32(b);
        v10 = v16 < v13;
        if (v10 != 0) {
            v10 = (i32(v16 * 0x14 + self + 4) & 0xF) ^ 1;
            if (v10 == 0) {
                int32_t v25 = call(f_002E7D78, 0x30EEF0, v16);
                int32_t v31 = i32(v25 + 0x24);
                int32_t v36 = self + i32(b) * 0x14 + 4;
                if (i32(b + 0xC) >= 0) {
                    Num r58 = f32(b + 4);
                    i32(v36) = 0x12;
                    f32(v36 + 4) = r58;
                    Num r68 = call_f(f_002E8648, 0x30EF90, Num(0.05f), Num(0.1f));
                    i32(v36 + 0xC) = 0;
                    v53 = v25;
                    f32(v36 + 8) = r68;
                    v57 = modulo(i32(b + 0xC), v31);
                } else {
                    Num r37 = f32(b + 4);
                    i32(v36) = 2;
                    f32(v36 + 4) = r37;
                    f32(v36 + 8) = call_f(f_002E8648, 0x30EF34, Num(0.5f), Num(1.0f));
                    int32_t v47 = call(f_002E8718, 0x30EF40, v31);
                    v53 = v25;
                    i32(v36 + 0xC) = v47;
                    v57 = modulo(i32(v47 * 4 + 0x421F88), v31);
                }
                v10 = call(f_002E7E08, 0x30EFB0, v53, v57);
                i32(v36 + 0x10) = v10;
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(0030EE88, kDiffNoResult)

// ExhaustTorchSet
static void decomp_0030EFD8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v67;
    int32_t v42;
    int32_t v45;
    int32_t v60;
    int32_t v15;
    int32_t v48;
    int32_t v20;
    int32_t v57;
    Num r28;
    Num r31;
    v15 = self + b * 0x14 + 4;
    if (c != 0) {
        v20 = i32(v15);
        if (v20 == 3) {
            i32(v15) = 1;
            goto L30F0FC;
        }
        if ((v20 & 0xF) != 2) {
            v67 = i32(self);
            return tail(frame, f_0030E458, v67, b, i32(v15 + 0x10));
        }
        r28 = call_f(f_002114B0, 0x30F04C);
        r31 = f32(v15 + 8) - r28;
        f32(v15 + 8) = r31;
        if (!(r31 < 0.0f)) {
            if (((i32(v15) >> 4) & 1) != 0) {
                v67 = i32(self);
                return tail(frame, f_0030E458, v67, b, i32(v15 + 0x10));
            }
            if (call(f_002E8718, 0x30F098, 0x28) != 0) {
                v67 = i32(self);
                return tail(frame, f_0030E458, v67, b, i32(v15 + 0x10));
            }
            v42 = call(f_002E7D78, 0x30F0A8, b);
            v45 = i32(v15 + 0xC);
            v48 = i32(v42 + 0x24);
            v57 = v45 + 1 - ((-1 < v45 + 1 ? v45 + 1 : v45 + 8) >> 3) * 8;
            v60 = i32(v57 * 4 + 0x421F88);
            i32(v15 + 0xC) = v57;
            i32(v15 + 0x10) = call(f_002E7E08, 0x30F0F8, v42, modulo(v60, v48));
            goto L30F0FC;
        }
        f32(v15 + 8) = 0.0f;
        i32(v15) = 1;
    } else if (i32(v15) != 0) i32(v15) = 3;
    i32(v15 + 0x10) = 0;
L30F0FC:
    v67 = i32(self);
    return tail(frame, f_0030E458, v67, b, i32(v15 + 0x10));
}
DECOMP_PORT(0030EFD8, kDiffNoResult)

// DebrisFireDestroy
static void decomp_0030F120(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) call_at(i32(i32(v7) + 8), 0x30F150, v7, 3);
    int32_t v17 = b & 1;
    if (v17 == 0) return ret(v17);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0030F120, kDiffNoResult)

// DebrisFireMake
static void decomp_0030F180(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x30F19C, frame.sp);
    f32(frame.sp + 4) = 0.25f;
    f32(frame.sp + 8) = 1.0f;
    f32(frame.sp + 0x80) = 0.2f;
    i32(frame.sp + 0x10) = 3;
    f32(frame.sp + 0x84) = 0.2f;
    f32(frame.sp + 0x88) = 0.2f;
    i32(frame.sp) = 0x40;
    i32(frame.sp + 0xC) = 1;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 0.5f;
    int32_t v31 = i32(0x3DC070);
    f32(frame.sp + 0x88) = 0.5f;
    f32(frame.sp + 0x84) = 0.5f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x38) = -0.05f;
    f32(frame.sp + 0x4C) = 0.2f;
    f32(frame.sp + 0x50) = -3.0f;
    f32(frame.sp + 0x54) = 3.0f;
    f32(frame.sp + 0x58) = -0.4f;
    f32(frame.sp + 0x5C) = 0.75f;
    f32(frame.sp + 0x68) = 0.3f;
    i32(frame.sp + 0x6C) = 0x40;
    i32(frame.sp + 0x70) = 1;
    i32(frame.sp + 0x30) = 0;
    f32(frame.sp + 0x3C) = 0.75f;
    f32(frame.sp + 0x48) = 0.2f;
    int32_t v49 = call(f_00303308, 0x30F2B4, frame.sp, 0x421F78 /* "debris fire" */, v31);
    int32_t v52 = i32(v49);
    i32(self) = v49;
    call_at(i32(v52 + 0x2C), 0x30F2CC, v49);
    return ret(call(f_00308560, 0x30F2D8));
}
DECOMP_PORT(0030F180, kDiffNoResult)

// FireStaticInit
static void decomp_0030F2F0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x30F304, 0x4AEF90));
}
DECOMP_PORT(0030F2F0, 0)

// DebrisFireInit
static void decomp_0030F310(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0030F180, 0x30F324, self);
    return ret(self);
}
DECOMP_PORT(0030F310, 0)

// ExhaustTorchEvent
static void decomp_0030F338(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    call(f_0030EE88, 0x30F354, fire_managers::exhaust_torches(), self);
    return ret(0x10);
}
DECOMP_PORT(0030F338, 0)

// ExhaustTorchReset
static void decomp_0030F368(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t i = 0;
    int32_t v11 = self + 0x14;
    for (;;) {
        if (i >= call(f_002E87B0, 0x30F3C4)) {
            int32_t v17 = i32(self);
            int32_t v20 = call(f_003A5FD0, 0x30F3E0, v17, 0, 0x1E00);
            i32(v17 + 0x1E00) = 0;
            return ret(v20);
        }
        int32_t v30 = call(f_002E7D78, 0x30F3A0, i);
        if (i32(v30 + 0x24) <= 0) {
            i32(v11 - 0x10) = 0;
        } else {
            i32(v11 - 0x10) = 1;
        }
        i32(v11) = 0;
        ++i;
        v11 += 0x14;
    }
}
DECOMP_PORT(0030F368, kDiffNoResult)

// ExhaustTorchInit
static void decomp_0030F400(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v12 = call(f_0012E870, 0x30F42C, 0x1E1C, 0x421F68 /* "ExhaustTorchMan" */);
    call(f_0030F608, 0x30F438, v12);
    call(f_0030F800, 0x30F440, v12);
    i32(self) = v12;
    call(f_0021CD90, 0x30F450, 0x30F338, 5);
    call(f_0030F368, 0x30F458, self);
    return ret(self);
}
DECOMP_PORT(0030F400, 0)

// BackfireDrawFlames
static void decomp_0030F478(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t i = 0;
    int32_t v9 = self;
    for (;;) {
        if (i >= call(f_002E87B0, 0x30F4D8)) {
            v14 = 1;
            break;
        }
        if (i32(v9 + 0x38) == 0) {
            v9 += 0x3C;
        } else {
            int32_t v20 = call(f_0030EAA0, 0x30F4B8, self, v9, u8(v9 + 0x34), Num(f32(v9 + 0x30)));
            v9 += 0x3C;
            if (v20 == 0) {
                v14 = 0;
                break;
            }
        }
        ++i;
    }
    return ret(v14);
}
DECOMP_PORT(0030F478, kDiffNoResult)

// BackfireDrawGlows
static void decomp_0030F500(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v28;
    int32_t i = 0;
    int32_t v12 = self + 0xC;
    int32_t v13 = call(f_0034FC68, 0x30F530);
    int32_t v20 = call(f_0034FC68, 0x30F544);
    for (;;) {
        if (i >= call(f_002E87B0, 0x30F5D0)) {
            v28 = 1;
            break;
        }
        if (i32(v12 + 0x2C) == 0) {
            v12 += 0x3C;
        } else {
            Num r31 = f32(v12 + 0x24);
            Num r34 = f32(v12 + 4);
            Num r36 = f32(v12 + 8);
            Num r41 = f32(v12 + 0x1C);
            Num r42 = f32(v12 + 0x20);
            int32_t v45 = u8(v12 + 0x28);
            f32(frame.sp) = f32(v12 + 0x18) + f32(v12) * r31;
            f32(frame.sp + 4) = r41 + r34 * r31;
            f32(frame.sp + 8) = r42 + r36 * r31;
            v12 += 0x3C;
            if (call(f_0030E898, 0x30F5B0, self, frame.sp, v45, v13, v20 + 0xC, Num(r31 * 0.4f)) == 0) {
                v28 = 0;
                break;
            }
        }
        ++i;
    }
    return ret(v28);
}
DECOMP_PORT(0030F500, kDiffNoResult)

// BackfireLoad
static void decomp_0030F608(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v32;
    int32_t v36;
    int32_t v44;
    int32_t v79;
    int32_t v20;
    int32_t v53;
    int32_t v55;
    int32_t v24;
    int32_t v28;
    i32(self + 0x1E04) = call(f_00355290, 0x30F628, i32(0x3DC074), 0);
    i32(self + 0x1E08) = call(f_00355290, 0x30F63C, i32(0x3DC078), 0);
    v20 = 1;
    v24 = 2;
    for (;;) {
        if (v24 * v24 == 0x10) {
            i32(self + 0x1E0C) = v24;
            break;
        }
        v28 = v20 + 2;
        if (v28 * v28 == 0x10) {
            i32(self + 0x1E0C) = v28;
            break;
        }
        v32 = v20 + 3;
        if (v32 * v32 == 0x10) {
            i32(self + 0x1E0C) = v32;
            break;
        }
        v36 = v20 + 4;
        if (v36 * v36 == 0x10) {
            i32(self + 0x1E0C) = v36;
            break;
        }
        v20 += 5;
        v44 = v20 * v20;
        if (v20 >= 0x10) goto L30F758;
        v24 = v20 + 1;
        if (v44 == 0x10) {
            i32(self + 0x1E0C) = v20;
            break;
        }
    }
    v53 = i32(self + 0x1E0C);
    if (v53 == 1) {
        i32(self + 0x1E10) = 0;
        goto L30F764;
    }
    v55 = 1;
    if (v53 != 2) {
        v55 = 2;
        if (v53 != 4) {
            v55 = 3;
            if (v53 != 8) {
                v55 = 4;
                if (v53 != 0x10) {
                    v55 = 5;
                    if (v53 != 0x20) {
                        v55 = 6;
                        if (v53 != 0x40) {
                            v55 = 7;
                            if (v53 != 0x80) {
                                v55 = 8;
                                if (v53 != 0x100) {
                                    v55 = 9;
                                    if (v53 != 0x200) goto L30F758;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    i32(self + 0x1E10) = v55;
    goto L30F764;
L30F758:
    call(f_00331DF0, 0x30F764, 0x421F38 /* "fire: numerical error with backfire textures" */, self + 0x1E0C, 0x10);
L30F764:
    v79 = i32(self + 0x1E10) * 2;
    i32(self + 0x1E14) = 0x10 - v79;
    f32(self + 0x1E18) = 1.0f / to_float(i32(self + 0x1E0C));
    return ret(v79);
}
DECOMP_PORT(0030F608, kDiffNoResult)

// BackfireFrameCorner
static void decomp_0030F7A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v4 = i32(self + 0x1E10);
    int32_t v6 = b & (i32(self + 0x1E0C) - 1);
    Num r12 = to_float(v6) * f32(self + 0x1E18);
    f32(c) = r12;
    f32(d) = r12 + f32(self + 0x1E18);
    Num r18 = to_float(b >> (v4 & 0x1F)) * f32(self + 0x1E18);
    f32(e) = r18;
    Num r20 = f32(self + 0x1E18);
    f32(f) = r18 - r20;
    return ret_f(r20, v6);
}
DECOMP_PORT(0030F7A0, kDiffFloatRet)

// BackfireReset
static void decomp_0030F800(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = call(f_003A5FD0, 0x30F81C, self, 0, 0x1E00);
    i32(self + 0x1E00) = 0;
    return ret(v8);
}
DECOMP_PORT(0030F800, kDiffNoResult)

// BackfireInit
static void decomp_0030F830(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_0030F608, 0x30F844, self);
    call(f_0030F800, 0x30F84C, self);
    return ret(self);
}
DECOMP_PORT(0030F830, 0)

// ObjectFireSpewBarrels
static void decomp_0030F860(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = self + 0x28F0;
    int32_t v15 = i32(self + 0x2D70) * 0x24 + 0x28F0;
    int32_t v16 = self + v15;
    if ((uint32_t)v9 < (uint32_t)v16) {
        for (;;) {
            call(f_0030DB10, 0x30F8B0, kKeep, v9);
            if (i32(v9 + 0x20) != 0) {
                v9 += 0x24;
            } else {
                Num r25 = f32(v9 + 0x1C);
                int32_t v27 = to_int(r25);
                if (v27 > 0) {
                    call(f_0030E158, 0x30F8E0, self, v9, v27);
                    r25 = f32(v9 + 0x1C);
                }
                f32(v9 + 0x1C) = r25 + (f32(v9 + 0x18) - to_float(v27));
                v9 += 0x24;
            }
            v15 = (uint32_t)v9 < (uint32_t)v16;
            if (v15 == 0) break;
        }
    }
    return ret(v15);
}
DECOMP_PORT(0030F860, kDiffNoResult)

// ObjectFireResetBarrels
static void decomp_0030F930(void) {
    int32_t v8 = result();
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x2D70);
    int32_t i = 0;
    if (v1 > 0) {
        for (;;) {
            int32_t v7 = i * 0x24;
            ++i;
            v8 = v7 + self + 0x2910;
            i32(v8) = 0;
            if (i >= v1) break;
        }
    }
    return ret(v8);
}
DECOMP_PORT(0030F930, kDiffNoResult)

// FlammableSideAreas
static void decomp_0030F968(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v78;
    int32_t v59;
    int32_t v14 = 0;
    int32_t v16 = b + 8;
    int32_t v18 = i32(b);
    int32_t v19 = i32(v18 + 0x20);
    for (;;) {
        int32_t v23 = v14 + 1;
        if (((v19 >> (v14 & 0x1F)) & 1) != 0) {
            Num r24 = f32(v16);
            int32_t v26 = to_int(r24);
            int32_t v27 = v14 * 8;
            if (v26 > 0) {
                call(f_0030DF20, 0x30F9EC, self, i32(b), v14, v26);
                v19 = i32(v18 + 0x20);
                r24 = f32(v16);
            }
            f32(v16) = r24 + (f32(b + v27 + 0xC) - to_float(v26));
            v23 = v14 + 1;
        }
        if (((v19 >> (v23 & 0x1F)) & 1) == 0) {
            v59 = v14 + 2;
        } else {
            Num r43 = f32(v16 + 8);
            int32_t v45 = to_int(r43);
            int32_t v46 = v23 * 8;
            if (v45 > 0) {
                call(f_0030DF20, 0x30FA50, self, i32(b), v23, v45);
                v19 = i32(v18 + 0x20);
                r43 = f32(v16 + 8);
            }
            f32(v16 + 8) = r43 + (f32(b + v46 + 0xC) - to_float(v45));
            v59 = v14 + 2;
        }
        if (((v19 >> (v59 & 0x1F)) & 1) == 0) {
            v14 += 3;
        } else {
            Num r62 = f32(v16 + 0x10);
            int32_t v64 = to_int(r62);
            int32_t v65 = v59 * 8;
            if (v64 > 0) {
                call(f_0030DF20, 0x30FAB4, self, i32(b), v59, v64);
                v19 = i32(v18 + 0x20);
                r62 = f32(v16 + 0x10);
            }
            f32(v16 + 0x10) = r62 + (f32(b + v65 + 0xC) - to_float(v64));
            v14 += 3;
        }
        v78 = v14 < 6;
        v16 += 0x18;
        if (v78 == 0) return ret(v78);
    }
}
DECOMP_PORT(0030F968, 0)

// ObjectFireClearSlots
static void decomp_0030FB18(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call(f_003A5FD0, 0x30FB38, slots(self), 0, slot_count() * kSlotSize);
    i32(self + kBurning) = 0;
    return ret(v9);
}
DECOMP_PORT(0030FB18, kDiffNoResult)

// ObjectFireResetObjects
static void decomp_0030FB50(void) {
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v1 = i32(self + 0x2808);
    int32_t v2 = v1;
    if (v1 > 0) {
        int32_t v6 = (0 - v2) & 3;
        int32_t v7 = self + 8;
        if (v6 != 0) {
            if (v6 < 3) {
                if (v6 >= 2) {
                    v12 = i32(v7);
                } else {
                    int32_t v11 = i32(self + 8);
                    --v2;
                    i32(v7 + 0x24) = 0;
                    f32(v11 + 0x44) = 1.0f;
                    v7 = self + 0x30;
                    v12 = i32(v7);
                }
                --v2;
                i32(v7 + 0x24) = 0;
                f32(v12 + 0x44) = 1.0f;
                v7 += 0x28;
            }
            v1 = i32(v7);
            --v2;
            i32(v7 + 0x24) = 0;
            f32(v1 + 0x44) = 1.0f;
            v7 += 0x28;
            if (v2 == 0) return ret(v1);
        }
        for (;;) {
            v2 -= 4;
            i32(v7 + 0x24) = 0;
            f32(i32(v7) + 0x44) = 1.0f;
            i32(v7 + 0x4C) = 0;
            f32(i32(v7 + 0x28) + 0x44) = 1.0f;
            i32(v7 + 0x74) = 0;
            f32(i32(v7 + 0x50) + 0x44) = 1.0f;
            v1 = i32(v7 + 0x78);
            i32(v7 + 0x9C) = 0;
            f32(v1 + 0x44) = 1.0f;
            v7 += 0xA0;
            if (v2 == 0) break;
        }
    }
    return ret(v1);
}
DECOMP_PORT(0030FB50, kDiffNoResult)

// ObjectFireEndSlot
static void decomp_0030FC10(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x28EC);
    int32_t v4 = i32(b);
    i32(b) = 0;
    i32(v4 + 0x24) = 2;
    i32(self + 0x28EC) = v1 - 1;
    return ret(v1 - 1);
}
DECOMP_PORT(0030FC10, 0)

// ObjectFireStartSlot
static void decomp_0030FC30(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    int32_t v20;
    v18 = free_slot(self);
    if (v18 != 0) {
        i32(v18) = b;
        i32(b + 0x24) = 1;
        f32(v18 + 4) = call_f(f_002114D0, 0x30FCA8);
        if ((i32(b + 0x20) & 1) != 0) call(f_0030DCD0, 0x30FCCC, kKeep, v18, 0, b);
        if (((i32(b + 0x20) >> 1) & 1) != 0) call(f_0030DCD0, 0x30FCF4, kKeep, v18, 1, b);
        if (((i32(b + 0x20) >> 2) & 1) != 0) call(f_0030DCD0, 0x30FD18, kKeep, v18, 2, b);
        if (((i32(b + 0x20) >> 3) & 1) != 0) call(f_0030DCD0, 0x30FD3C, kKeep, v18, 3, b);
        if (((i32(b + 0x20) >> 4) & 1) != 0) call(f_0030DCD0, 0x30FD60, kKeep, v18, 4, b);
        if (((i32(b + 0x20) >> 5) & 1) != 0) call(f_0030DCD0, 0x30FD84, kKeep, v18, 5, b);
        v20 = 1;
        i32(self + kBurning) = i32(self + kBurning) + 1;
        if (track_fire::caught) track_fire::caught((b - self - kThings) / kThingSize);
        return ret(v20);
    }
    v20 = 0;
    return ret(v20);
}
DECOMP_PORT(0030FC30, 0)

// ObjectFireAddBox
static void decomp_0030FDB0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v12;
    int32_t v5 = i32(self + 0x2808);
    if (v5 < 0x100) {
        Num r26 = f32(c + 8);
        Num r27 = f32(c + 0x10);
        f32(frame.sp) = f32(c);
        f32(frame.sp + 4) = r26;
        f32(frame.sp + 8) = r27;
        v12 = self + v5 * 0x28 + 8;
        i32(v12) = b;
        int32_t v32 = i32(frame.sp + 8);
        u64(v12 + 4) = u64(frame.sp);
        i32(v12 + 0xC) = v32;
        Num r34 = f32(c + 0x14);
        Num r36 = f32(c + 0xC);
        f32(frame.sp) = f32(c + 4);
        f32(frame.sp + 4) = r36;
        f32(frame.sp + 8) = r34;
        int32_t v38 = i32(frame.sp + 8);
        u64(v12 + 0x10) = u64(frame.sp);
        i32(v12 + 0x18) = v38;
        i32(v12 + 0x20) = d;
        Num r39 = f32(v12 + 0xC);
        Num r40 = f32(v12 + 8);
        Num r41 = f32(v12 + 0x18);
        Num r42 = f32(v12 + 0x14);
        Num r44 = f32(v12 + 4);
        Num r45 = f32(v12 + 0x10);
        i32(self + 0x2808) = i32(self + 0x2808) + 1;
        f32(v12 + 0x1C) = max(r45 * r45 + r42 * r42 + r41 * r41, r44 * r44 + r40 * r40 + r39 * r39);
        i32(v12 + 0x24) = 0;
    } else {
        v12 = 1;
        if (i32(0x4AEF88) == 0) {
            i32(0x4AEF88) = v12;
            v12 = call(f_00331E48, 0x30FDF4, 0x421EA0, 0x421EA8 /* "fire: exceeded MAX_FLAMMABLE_OBJECTS" */, c, d, self);
        }
    }
    return ret(v12);
}
DECOMP_PORT(0030FDB0, kDiffNoResult)

// ObjectFireSlotOf
static void decomp_0030FED0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    for (int32_t k = 0; k < slot_count(); ++k) {
        const int32_t slot = slots(self) + k * kSlotSize, thing = i32(slot);
        if (thing != 0 && i32(thing) == b) return ret(slot);
    }
    return ret(0);
}
DECOMP_PORT(0030FED0, 0)

// ObjectFireFreeSlot
static void decomp_0030FF48(void) {
    const int32_t self = arg(0);
    return ret(free_slot(self));
}
DECOMP_PORT(0030FF48, 0)

// ObjectFireFind
static void decomp_0030FF90(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7;
    int32_t v1 = i32(self + 0x2808);
    int32_t i = 0;
    if (v1 > 0) {
        for (;;) {
            v7 = i * 0x28;
            ++i;
            if (i32(self + v7 + 8) == b) return ret(self + v7 + 8);
            if (i >= v1) break;
        }
    }
    return ret(0);
}
DECOMP_PORT(0030FF90, 0)

// ObjectFireSpread
static void decomp_0030FFE0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v13 = i32(self + kBurning) < slot_count();
    if (v13 != 0) {
        int32_t v16 = i32(self + 0x2808);
        int32_t v17 = 0;
        if (v16 > 0) {
            int32_t v18 = self + 8;
            for (;;) {
                if (i32(v18 + 0x24) != 0) {
                    ++v17;
                } else {
                    int32_t v20 = i32(v18);
                    Num r23 = f32(b + 4);
                    Num r25 = f32(v20 + 0x28) - f32(b);
                    Num r26 = f32(v18 + 0x1C);
                    Num r27 = f32(b + 8);
                    f32(frame.sp) = r25;
                    Num r30 = f32(v20 + 0x2C) - r23;
                    f32(frame.sp + 4) = r30;
                    Num r32 = f32(v20 + 0x30) - r27;
                    f32(frame.sp + 8) = r32;
                    if (r25 * r25 + r30 * r30 + r32 * r32 < x0 + r26) {
                        v13 = call(f_0030FC30, 0x310098, self, v18);
                        if (i32(self + kBurning) >= slot_count()) break;
                        v16 = i32(self + 0x2808);
                    }
                    ++v17;
                }
                v13 = v17 < v16;
                v18 += 0x28;
                if (v13 == 0) break;
            }
        }
    }
    return ret(v13);
}
DECOMP_PORT(0030FFE0, kDiffNoResult)

// ObjectFireInit
static void decomp_003100E0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = 0xDF;
    for (;;) {
        v9 -= 0x20;
        if (v9 == -1) {
            int32_t v11 = 0x1E;
            for (;;) {
                --v11;
                if (v11 == -1) {
                    call(f_003A5FD0, 0x310148, self + 0x280C, 0, 0xE0);
                    i32(self + 0x2808) = 0;
                    i32(self + 0x28EC) = 0;
                    i32(self + 0x2D70) = 0;
                    int32_t v19 = call(f_00211378, 0x310158);
                    i32(self) = 0;
                    i32(self + 4) = 0;
                    f32(self + 0x2D74) = 12.5f / to_float(v19);
                    return ret(self);
                }
            }
        }
    }
}
DECOMP_PORT(003100E0, 0)

// CarFireTouches
static void decomp_00310190(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v35;
    Num r10 = f32(self + 0x24) - f32(b + 0x24);
    f32(frame.sp) = r10;
    Num r14 = f32(self + 0x28) - f32(b + 0x28);
    f32(frame.sp + 4) = r14;
    Num r17 = f32(self + 0x2C) - f32(b + 0x2C);
    f32(frame.sp + 8) = r17;
    if (!(0.25f < r10 * r10 + r14 * r14 + r17 * r17)) {
        v35 = 0;
        if (!(f32(self) * f32(b) + f32(self + 4) * f32(b + 4) + f32(self + 8) * f32(b + 8) < 0.9659f)) return ret(v35);
    }
    v35 = 1;
    return ret(v35);
}
DECOMP_PORT(00310190, 0)

// CarFireBoxClear
static void decomp_00310240(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    i32(self + 4) = 0;
    f32(self + 0x20) = 1.0f;
    i32(self + 8) = 0;
    i32(self + 0xC) = 0;
    f32(self + 0x10) = 1.0f;
    i32(self + 0x14) = 0;
    i32(self + 0x18) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x24) = 0;
    f32(self) = 1.0f;
    i32(self + 0x2C) = 0;
    i32(self + 0x28) = 0;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    i32(frame.sp + 8) = 0;
    uint64_t v7 = u64(frame.sp);
    int32_t v8 = i32(frame.sp + 8);
    u64(self + 0x30) = v7;
    i32(self + 0x38) = v8;
    i32(self + 0x40) = -1;
    i32(self + 0x3C) = -1;
    return ret(v7);
}
DECOMP_PORT(00310240, kDiffNoResult)

// CarFireInit
static void decomp_003102B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00310240, 0x3102CC, self);
    return ret(self);
}
DECOMP_PORT(003102B8, 0)

// RingFireFreeOne
static void decomp_003102E0(void) {
    Frame frame(0x20);
    int32_t v11 = result();
    const int32_t b = arg(1);
    int32_t v6 = i32(b);
    if (v6 == 0) {
        i32(b) = 0;
    } else {
        v11 = call_at(i32(i32(v6) + 8), 0x31030C, v6, 3);
        i32(b) = 0;
    }
    return ret(v11);
}
DECOMP_PORT(003102E0, kDiffNoResult)

// RingFireAdd
static void decomp_00310320(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v10 = i32(self + 0x138);
    if (v10 >= 2) {
        call(f_00331DF0, 0x310358, 0x421E28 /* "fire: exceeded ring fire limit" */, b, x0);
        v10 = i32(self + 0x138);
    }
    call(f_0030C630, 0x310378, kKeep, v10 * 0x9C + self, b, x0);
    int32_t v30 = i32(self + 0x138);
    i32(self + 0x138) = v30 + 1;
    return ret(v30 + 1);
}
DECOMP_PORT(00310320, 0)

// RingFireDraw
static void decomp_003103A0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8 = i32(self + 0x138);
    int32_t i = 0;
    if (v8 > 0) {
        int32_t v10 = self;
        int32_t v11 = i32(v10);
        for (;;) {
            ++i;
            v10 += 0x9C;
            call(f_00303160, 0x3103DC, v11);
            v8 = i < i32(self + 0x138);
            if (v8 == 0) break;
            v11 = i32(v10);
        }
    }
    return ret(v8);
}
DECOMP_PORT(003103A0, kDiffNoResult)

// RingFireUpdate
static void decomp_00310408(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t i = 0;
    Num r12 = call_f(f_002114D0, 0x31042C);
    int32_t v13 = i32(self + 0x138);
    if (v13 > 0) {
        int32_t v15 = self;
        for (;;) {
            ++i;
            call(f_0030C9D0, 0x310454, kKeep, v15, r12);
            v13 = i < i32(self + 0x138);
            v15 += 0x9C;
            if (v13 == 0) break;
        }
    }
    return ret(v13);
}
DECOMP_PORT(00310408, kDiffNoResult)

// RingFireReset
static void decomp_00310480(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00310480, kDiffNoResult)

// RingFireInit
static void decomp_00310488(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = 0;
    int32_t v11 = 0xB;
    for (;;) {
        v11 -= 4;
        if (v11 == -1) {
            int32_t v12 = v9;
            if (v12 == -1) {
                call(f_003A5FD0, 0x310518, self, 0, 0x138);
                i32(self + 0x138) = 0;
                return ret(self);
            }
            v9 = v12 - 1;
            v11 = 0xB;
        }
    }
}
DECOMP_PORT(00310488, 0)

// GroundGlowDrawOne
static void decomp_00310530(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v6 = self + b * 0x40;
    int32_t v15 = to_int(f32(v6 + 0x3C) * 255.0f);
    if (v15 > 0) {
        int32_t v18 = v6 + 4;
        int32_t i = 0;
        Num r21 = 0.0f;
        int32_t v23 = 0;
        for (;;) {
            Num r25 = 1.0f;
            int32_t v26 = i < 2;
            if (v23 != 0) r25 = 0.0f;
            ++i;
            if (call(f_00361708, 0x3105CC, v15 << 0x18, v26 ^ 1, Num(f32(v18)), Num(f32(v18 + 4)), Num(f32(v18 + 8)), r21, r25) != 0) {
                v17 = 0;
                break;
            }
            v18 += 0xC;
            if (i >= 4) {
                v17 = 1;
                break;
            }
            r21 = 0.0f;
            v23 = i & 2;
            if ((i & 1) != 0) r21 = 1.0f;
        }
    } else {
        v17 = 1;
    }
    return ret(v17);
}
DECOMP_PORT(00310530, 0)

// GroundGlowOf
static void decomp_00310600(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(self) == b) return ret(self);
    int32_t v5 = self + 0x40;
    if (i32(self + 0x40) != b) {
        v5 = self + 0x80;
        if (i32(self + 0x80) != b) {
            v5 = self + 0xC0;
            if (i32(self + 0xC0) != b) return ret(0);
        }
    }
    return ret(v5);
}
DECOMP_PORT(00310600, 0)

// GroundGlowFreeSlot
static void decomp_00310648(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    int32_t v4;
    int32_t v6;
    int32_t v7;
    int32_t v25;
    int32_t v12;
    int32_t v13;
    v4 = -1;
    v6 = 0;
    v7 = i32(self + 0x34);
    if (v7 == 0) {
        i32(b) = 0;
        return ret(1);
    }
    v12 = i32(self + 0x74);
    if (v7 == 2) {
        v4 = 0;
        v6 = 1;
    }
    v13 = 1;
    if (v12 != 0) {
        if (v12 != 2) {
            v19 = i32(self + 0xB4);
        } else if (v6 != 0 && !(f32(self + 0x78) < f32(self + v4 * 0x40 + 0x38))) {
            v19 = i32(self + 0xB4);
        } else {
            v4 = 1;
            v6 = 1;
            v19 = i32(self + 0xB4);
        }
        v13 = 2;
        if (v19 != 0) {
            if (v19 != 2) {
                v25 = i32(self + 0xF4);
            } else if (v6 != 0 && !(f32(self + 0xB8) < f32(self + v4 * 0x40 + 0x38))) {
                v25 = i32(self + 0xF4);
            } else {
                v4 = 2;
                v6 = 1;
                v25 = i32(self + 0xF4);
            }
            v13 = 3;
            if (v25 != 0) {
                if (v25 == 2) {
                    if (v6 == 0 || f32(self + 0xF8) < f32(self + v4 * 0x40 + 0x38)) {
                        v4 = 3;
                        v6 = 1;
                        goto L5;
                    }
                }
                if (v6 == 0) return ret(v6);
L5:
                i32(b) = v4;
                return ret(v6);
            }
        }
    }
    i32(b) = v13;
    return ret(1);
}
DECOMP_PORT(00310648, 0)

// GroundGlowDraw
static void decomp_00310760(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    uint64_t v11 = u64(0x421E20);
    u64(frame.sp) = u64(0x421E18);
    u64(frame.sp + 8) = v11;
    call(f_0034F760, 0x3107A8);
    call(f_0034DFE0, 0x3107B0, 8);
    call(f_0034F8D0, 0x3107B8, i32(self + 0x100));
    int32_t i = 0;
    if (call(f_0035DF10, 0x3107C0, 0x14) != 0) {
        int32_t v28 = self + 0x34;
        for (;;) {
            if (i >= 4) break;
            if (i32(v28) == 0) {
                v28 += 0x40;
            } else {
                v28 += 0x40;
                if (call(f_00310530, 0x3107F8, self, i) == 0) break;
            }
            ++i;
        }
        call(f_00361BC8, 0x310808);
    }
    call(f_0034F888, 0x310810);
    return ret(call(f_0034F710, 0x310818));
}
DECOMP_PORT(00310760, kDiffNoResult)

// GroundGlowUpdate
static void decomp_00310830(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v64;
    int32_t v65;
    int32_t v35;
    Num r8;
    Num r12;
    Num r45;
    Num r76;
    int32_t v49;
    int32_t v50;
    int32_t v19;
    int32_t v26;
    Num r60;
    Num r31;
    r8 = call_f(f_002114B0, 0x310844);
    r12 = -r8;
    v19 = i32(self + 0x34);
    if (v19 != 1) {
        v26 = self + 0x40;
        if (v19 != 2) goto L3108D4;
        r31 = max(0.0f, min(f32(self + 0x3C) + r12 * 0.25f, 1.0f));
        f32(self + 0x3C) = r31;
        if (to_int(r31 * 255.0f) <= 0) i32(self + 0x34) = 0;
    } else {
        f32(self + 0x3C) = max(0.0f, min(f32(self + 0x3C) + r8 * 0.25f, 1.0f));
    }
    v26 = self + 0x40;
L3108D4:
    v35 = i32(v26 + 0x34);
    if (v35 != 1) {
        if (v35 != 2) {
            v49 = self + 0x80;
            goto L310938;
        }
        r45 = max(0.0f, min(f32(v26 + 0x3C) + r12 * 0.25f, 1.0f));
        f32(v26 + 0x3C) = r45;
        if (to_int(r45 * 255.0f) <= 0) i32(v26 + 0x34) = 0;
    } else {
        f32(v26 + 0x3C) = max(0.0f, min(f32(v26 + 0x3C) + r8 * 0.25f, 1.0f));
    }
    v49 = self + 0x80;
L310938:
    v50 = i32(v49 + 0x34);
    if (v50 != 1) {
        if (v50 != 2) {
            v64 = self + 0xC0;
            goto L31099C;
        }
        r60 = max(0.0f, min(f32(v49 + 0x3C) + r12 * 0.25f, 1.0f));
        f32(v49 + 0x3C) = r60;
        if (to_int(r60 * 255.0f) <= 0) i32(v49 + 0x34) = 0;
    } else {
        f32(v49 + 0x3C) = max(0.0f, min(f32(v49 + 0x3C) + r8 * 0.25f, 1.0f));
    }
    v64 = self + 0xC0;
L31099C:
    v65 = i32(v64 + 0x34);
    if (v65 != 1) {
        if (v65 == 2) {
            r76 = max(0.0f, min(f32(v64 + 0x3C) + r12 * 0.25f, 1.0f));
            f32(v64 + 0x3C) = r76;
            v65 = to_int(r76 * 255.0f);
            if (v65 <= 0) i32(v64 + 0x34) = 0;
        }
    } else {
        f32(v64 + 0x3C) = max(0.0f, min(f32(v64 + 0x3C) + r8 * 0.25f, 1.0f));
    }
    return ret(v65);
}
DECOMP_PORT(00310830, kDiffNoResult)

// GroundGlowReset
static void decomp_00310A10(void) {
    const int32_t self = arg(0);
    i32(self) = -1;
    i32(self + 0xC0) = -1;
    i32(self + 0xF8) = 0;
    i32(self + 0x34) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x40) = -1;
    i32(self + 0x74) = 0;
    i32(self + 0x78) = 0;
    i32(self + 0x80) = -1;
    i32(self + 0xB4) = 0;
    i32(self + 0xB8) = 0;
    i32(self + 0xF4) = 0;
    return ret(-1);
}
DECOMP_PORT(00310A10, kDiffNoResult)

// GroundGlowFade
static void decomp_00310A48(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12;
    Num r14;
    int32_t v6 = call(f_00310600, 0x310A5C, self, b);
    i32(v6 + 0x34) = 2;
    i32(v6) = -1;
    call(f_002114D0, 0x310A74);
    v12 = result();
    r14 = result_f();
    f32(v6 + 0x38) = r14;
    return ret_f(r14, v12);
}
DECOMP_PORT(00310A48, kDiffFloatRet | kDiffNoResult)

// GroundGlowInit
static void decomp_00310A88(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10 = 2;
    int32_t v12 = 3;
    for (;;) {
        v12 -= 4;
        if (v12 == -1) {
            int32_t v13 = v10;
            if (v13 == -1) {
                i32(self) = -1;
                i32(self + 0xC0) = -1;
                i32(self + 0xF4) = 0;
                i32(self + 0x34) = 0;
                i32(self + 0x40) = -1;
                i32(self + 0x74) = 0;
                i32(self + 0x80) = -1;
                i32(self + 0xB4) = 0;
                i32(self + 0x100) = call(f_00355290, 0x310B3C, i32(0x3DC07C), 0);
                return ret(self);
            }
            v10 = v13 - 1;
            v12 = 3;
        }
    }
}
DECOMP_PORT(00310A88, 0)

// EngineFireUpdate
static void decomp_00310B58(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v26;
    int32_t i = 0;
    int32_t v6 = 0;
    int32_t v12 = i32(i32(self + 4));
    Num r15 = call_f(f_002114D0, 0x310B88);
    call_at(i32(v12 + 0x14), 0x310B98, i32(self + 4), r15);
    for (;;) {
        v26 = i < call(f_002E87B0, 0x310BC8);
        ++i;
        if (v26 == 0) return ret(v26);
        int32_t v35 = v6 + i32(self);
        v6 += 0x24;
        if (i32(v35 + 0x1C) != 0) call(f_0030BF98, 0x310BC0, self, v35);
    }
}
DECOMP_PORT(00310B58, kDiffNoResult)

// EngineFireReset
static void decomp_00310BF8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t i = 0;
    int32_t v9 = 0;
    for (;;) {
        if (i >= call(f_002E87B0, 0x310C38)) {
            int32_t v14 = i32(self + 4);
            return ret(call_at(i32(i32(v14) + 0xC), 0x310C58, v14));
        }
        ++i;
        i32(v9 + i32(self) + 0x1C) = 0;
        v9 += 0x24;
    }
}
DECOMP_PORT(00310BF8, kDiffNoResult)

// GroundFireFreeSlot
static void decomp_00310C70(void) {
    const int32_t self = arg(0);
    if (i32(self + 0x28) == 0) return ret(self);
    int32_t v4 = self + 0x2C;
    if (i32(self + 0x54) != 0) {
        v4 = self + 0x58;
        if (i32(self + 0x80) != 0) {
            v4 = self + 0x84;
            if (i32(self + 0xAC) != 0) return ret(0);
        }
    }
    return ret(v4);
}
DECOMP_PORT(00310C70, 0)

// GroundFireStart
static void decomp_00310CB8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    i16(frame.sp) = f;
    int32_t v15 = b * 0x2C + self;
    int32_t v20 = call(f_0030B3D0, 0x310CEC, kKeep, v15, c, d, e, frame.sp);
    if (v20 != 0) {
        call(f_00310A48, 0x310D00, fire_managers::glow(), b);
        v20 = call(f_0030C368, 0x310D1C, fire_managers::glow(), b, v15, v15 + 0xC, v15 + 0x18, i16(frame.sp));
    }
    return ret(v20);
}
DECOMP_PORT(00310CB8, 0)

// GroundFireStop
static void decomp_00310D38(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r13 = call_f(f_00310A48, 0x310D5C, fire_managers::glow(), b);
    i32(self + b * 0x2C + 0x28) = 0;
    return ret_f(r13, 0x2C);
}
DECOMP_PORT(00310D38, kDiffFloatRet)

// GroundFireStartFor
static void decomp_00310D80(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    int32_t v51;
    i16(frame.sp) = e;
    int32_t v20 = call(f_00310C70, 0x310DBC, self);
    if (v20 != 0 && call(f_0030B3D0, 0x310DE0, kKeep, v20, b, c, d, frame.sp) != 0) {
        f32(v20 + 0x24) = x0;
        int32_t v42 = fire_managers::glow();
        int32_t v44 = i16(frame.sp);
        int32_t v46 = ((v20 - self) * (int32_t)0xBA2E8BA3u) >> 2;
        i32(v20 + 0x28) = 1;
        call(f_0030C368, 0x310E2C, v42, v46, v20, v20 + 0xC, v20 + 0x18, v44);
        v51 = v46;
    } else {
        v51 = -1;
    }
    return ret(v51);
}
DECOMP_PORT(00310D80, 0)

// GroundFireReset
static void decomp_00310E58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0xB0);
    int32_t v10 = call_at(i32(i32(v6) + 0xC), 0x310E7C, v6);
    i32(self + 0xAC) = 0;
    i32(self + 0x28) = 0;
    i32(self + 0x80) = 0;
    i32(self + 0x54) = 0;
    return ret(v10);
}
DECOMP_PORT(00310E58, kDiffNoResult)

// GroundFireInit
static void decomp_00310EA0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self + 0xAC) = 0;
    i32(self + 0x80) = 0;
    i32(self + 0x54) = 0;
    i32(self + 0x28) = 0;
    call(f_0030B7C0, 0x310EC4, self);
    return ret(self);
}
DECOMP_PORT(00310EA0, 0)

// FireReset
static void decomp_00310ED8(void) {
    Frame frame(0x10);
    call(f_00310A10, 0x310EF0, fire_managers::glow());
    call(f_00310E58, 0x310EFC, fire_managers::ground());
    call(f_00310BF8, 0x310F08, fire_managers::engines());
    call(f_0030D1F0, 0x310F14, fire_managers::objects());
    call(f_00310480, 0x310F20);
    call(f_00310240, 0x310F2C, fire_managers::car_fires());
    call(f_0030F368, 0x310F38, fire_managers::exhaust_torches());
    int32_t v40 = i32(i32(0x3DC09C));
    int32_t v41 = i32(v40);
    return ret(call_at(i32(v41 + 0xC), 0x310F54, v40, v41));
}
DECOMP_PORT(00310ED8, kDiffNoResult)

// FireBegin
static void decomp_00310F60(void) {
    Frame frame(0x30);
    int32_t v9 = call(f_0012E870, 0x310F84, 0x13C, 0x421CA8 /* "RingFireMan" */);
    i32(0x3DC08C) = call(f_00310488, 0x310F90, v9);
    int32_t v20 = call(f_0012E870, 0x310FA4, slots_apart() ? kSize + slot_count() * kSlotSize : kSize, 0x421CB8 /* "ObjectFireMan" */);
    int32_t v24 = call(f_003100E0, 0x310FAC, v20);
    fire_managers::objects() = v24;
    return ret(v24);
}
DECOMP_PORT(00310F60, kDiffNoResult)

// ParticlePointerDraw
static void decomp_00310FC8(void) {
    const int32_t self = arg(0);
    return tail(f_00303160, i32(self));
}
DECOMP_PORT(00310FC8, kDiffNoResult)

// FireObjectDestroy
static void decomp_00310FD0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v6
    if ((b & 1) == 0) return;
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00310FD0, kDiffNoResult)

// TextureEffectInit
static void decomp_00310FF0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v35;
    call(f_003A5FD0, 0x311014, self, 0, 0x4C);
    int32_t v15 = call(f_00354E78, 0x31101C, b);
    int32_t v20 = call(f_003147C0, 0x311028, u8(v15 + 0xC));
    if (v20 == 0x10) {
        call(f_003139C0, 0x311080, self, v15);
    } else {
        if (v20 >= 0x11) {
            if (v20 == 0x11) {
                call(f_00313C68, 0x311090);
                return tail(frame, f_00354E28);
            }
            v35 = u8(v15 + 0xC);
        } else if (v20 >= 2) {
            v35 = u8(v15 + 0xC);
        } else {
            if (v20 >= 0) {
                call(f_00311A50, 0x311058, self, v15);
                return tail(frame, f_00354E28);
            }
            v35 = u8(v15 + 0xC);
        }
        int32_t v40 = call(f_003147C0, 0x3110A8, v35);
        call(f_00331DF0, 0x3110B8, 0x421FC0 /* "texfx: Unsupported texture type 0x%x (line %d)" */, v40, 0xF0);
    }
    return tail(frame, f_00354E28);
}
DECOMP_PORT(00310FF0, 0)

// TextureEffectDestroy
static void decomp_003110D0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v23;
    int32_t v27;
    int32_t v8 = i32(self + 0x10);
    int32_t i = 0;
    if (v8 > 0) {
        int32_t v11 = i * 4;
        for (;;) {
            int32_t v13 = i32(self + v11 + 0x14);
            ++i;
            if (v13 != 0) {
                call(f_0012DC38, 0x311118, v13);
                v8 = i32(self + 0x10);
            }
            v11 = i * 4;
            if (i >= v8) break;
        }
    }
    int32_t v19 = i32(self + 0x40);
    if (v19 == 0) {
        v23 = i32(self + 0x44);
    } else {
        call(f_0012DC38, 0x31113C, v19);
        v23 = i32(self + 0x44);
    }
    if (v23 == 0) {
        v27 = self;
    } else {
        call(f_0012DC38, 0x311150, v23);
        v27 = self;
    }
    return tail(frame, f_003A5FD0, v27, 0, 0x4C);
}
DECOMP_PORT(003110D0, kDiffNoResult)

// ---- For the rules (src/track_fire.h) ----
namespace track_fire {
static int32_t things() {
    const int32_t self = i32(kFireObjects);
    return self > 0 && !(self & 3) && self < static_cast<int32_t>(EE_RAM_SIZE) - kSize ? self : 0;
}
int count() { const int32_t self = things(); return self ? std::clamp<int32_t>(i32(self + kThingCount), 0, 256) : 0; }
bool look(int n, Thing &out) {
    if (n < 0 || n >= count()) return false;
    const int32_t thing = things() + kThings + n * kThingSize, where = i32(thing);
    if (where <= 0 || (where & 3) || where >= static_cast<int32_t>(EE_RAM_SIZE) - 0x48) return false;
    out = {static_cast<Num>(f32(where + 0x28)).v, static_cast<Num>(f32(where + 0x2C)).v, static_cast<Num>(f32(where + 0x30)).v, static_cast<State>(std::clamp<int32_t>(i32(thing + 0x24), 0, 2))};
    return true;
}
bool regrow(int n) {
    Thing t;
    if (!look(n, t) || t.state != State::Burnt) return false;
    const int32_t thing = things() + kThings + n * kThingSize;
    i32(thing + 0x24) = 0;
    f32(i32(thing) + 0x44) = 1.0f;   // its brightness
    return true;
}
bool light(int n) {
    Thing t;
    if (!look(n, t) || t.state != State::Whole) return false;
    const int32_t self = things();
    const EEState saved = g_ee;
    {
        Frame frame(0x10);
        call(f_0030FC30, 0, self, self + kThings + n * kThingSize);
    }
    g_ee = saved;
    return look(n, t) && t.state != State::Whole;
}
}  // namespace track_fire
