// A race from loading to the results: phases, the clock, messages and physics settings.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00101448(void), f_0010B830(void), f_001120D8(void), f_00119290(void), f_0012DB78(void), f_0012DC38(void), f_0012E7D0(void);
void f_0012E870(void), f_0012E9B0(void), f_0012EF50(void), f_00132F18(void), f_00132F30(void), f_00133188(void), f_00133308(void);
void f_001333D8(void), f_00133440(void), f_00134620(void), f_00134708(void), f_00137FC0(void), f_00138E18(void), f_0013A2B0(void);
void f_0013D460(void), f_00172E58(void), f_00172F80(void), f_001742B0(void), f_00175468(void), f_00175638(void), f_00175758(void);
void f_00175AF0(void), f_00175F00(void), f_00176080(void), f_001760C0(void), f_001761D0(void), f_001761E0(void), f_001761F0(void);
void f_00176278(void), f_001762F8(void), f_00176388(void), f_001763C0(void), f_001763F0(void), f_00176410(void), f_001764D8(void);
void f_00176598(void), f_001765F0(void), f_00176600(void), f_00176620(void), f_00176630(void), f_00176638(void), f_00176658(void);
void f_00176698(void), f_00176710(void), f_00176768(void), f_00176840(void), f_00176888(void), f_00176918(void), f_001769A8(void);
void f_00176DA8(void), f_00176FA8(void), f_00177400(void), f_00178378(void), f_001783E0(void), f_001789A0(void), f_00179218(void);
void f_001792B0(void), f_001794D8(void), f_001798A8(void), f_00179A20(void), f_00179AD0(void), f_00179B58(void), f_00179BD0(void);
void f_0017D340(void), f_0017D3A8(void), f_0017F5D0(void), f_00183FB0(void), f_00185300(void), f_00185370(void), f_001A00B8(void);
void f_001A0308(void), f_001ADDC8(void), f_001AF060(void), f_001AF118(void), f_001AF270(void), f_001AFE90(void), f_001AFEA0(void);
void f_001AFEB0(void), f_001B2488(void), f_001B24C0(void), f_001B4078(void), f_001B4080(void), f_001B4088(void), f_001B4630(void);
void f_001B47D0(void), f_001B4CB8(void), f_001B5000(void), f_001B69D8(void), f_001BB030(void), f_001BB038(void), f_001BC0B8(void);
void f_001BC900(void), f_001BC958(void), f_001BDE60(void), f_001BF408(void), f_001BF8B0(void), f_001BF8E8(void), f_001BF928(void);
void f_001BF9D0(void), f_001BFA30(void), f_001C29E8(void), f_001C2D10(void), f_001C3028(void), f_001C31A0(void), f_001D3F78(void);
void f_001D4190(void), f_001D5438(void), f_001D5590(void), f_001D5768(void), f_001D5D40(void), f_001DA6E8(void), f_001DA750(void);
void f_001DADE0(void), f_001DADF0(void), f_001DAE28(void), f_001E8860(void), f_001E88C0(void), f_001E8948(void), f_001F0DC8(void);
void f_00202BE0(void), f_00202C18(void), f_00203150(void), f_002031C0(void), f_00203248(void), f_00203258(void), f_00203280(void);
void f_002032B0(void), f_002032C8(void), f_00211098(void), f_00237770(void), f_0023BD58(void), f_0023BDE0(void), f_0023BF38(void);
void f_00268B08(void), f_00269170(void), f_00269258(void), f_002CE180(void), f_002CE190(void), f_00331C00(void), f_00331DF0(void);
void f_00331E48(void), f_00335CF8(void), f_00335D00(void), f_00335D08(void), f_00335D10(void), f_00336D18(void), f_00337718(void);
void f_003377A8(void), f_003A22E8(void), f_003A3CC8(void), f_003A4D78(void), f_003A5E1C(void), f_003A5FD0(void), f_003A7068(void);
}

using namespace decomp_lang;

static void decomp_00175468(void) {
    return tail(f_00175F00);
}
DECOMP_PORT(00175468, kDiffNoResult)

static void decomp_00175470(void) {
    Frame frame(0x60);
    call(f_00335D08, 0x1754A8);
    i32(0x3CDA9C) = 1;
    call(f_00133308, 0x1754BC, i32(0x4472E4), -1);
    int32_t i = 0;
    if (i32(0x3CDA9C) == 1) {
        for (;;) {
            ++i;
            call(f_00175F00, 0x1754D8);
            if (i >= 0xA) call(f_00331DF0, 0x1754EC, 0x3F8B68 /* "can't get physics out of init" */);
            if (i32(0x3CDA9C) != 1) break;
        }
    }
    i32(0x3CDA9C) = 3;
    call(f_00176080, 0x175518);
    i32(0x44735C) = call(f_0023BF38, 0x175520, 0x3F8B88 /* "physics" */);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00175470, kDiffNoResult)

static void decomp_00175550(void) {
    Frame frame(0x50);
    call(f_00335D08, 0x17557C);
    i32(0x3CDA9C) = 7;
    int32_t i = 0;
    if (i32(0x3CDA9C) != 8) {
        for (;;) {
            ++i;
            call(f_00175F00, 0x1755A8);
            if (i >= 0xA) call(f_00331DF0, 0x1755BC, 0x3F8B90 /* "can't get physics to end" */);
            if (i32(0x3CDA9C) == 8) break;
        }
    }
    call(f_0023BDE0, 0x1755D4, 0x44735C);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00175550, kDiffNoResult)

static void decomp_00175600(void) {
    Frame frame(0x10);
    if (call(f_001763F0, 0x175610) != 0) call(f_00331E48, 0x175620, 0x3F8BB0 /* "physics: hey, phys-fader was active (restart)" */);
    i32(0x4472D0) = 4;
    return tail(frame, f_001761D0);
}
DECOMP_PORT(00175600, kDiffNoResult)

static void decomp_00175638(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(00175638, kDiffNoResult)

static void decomp_00175648(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13 = self & (~(i32(0x4472E8) == 0 ? 0 : 0x100) & 0xFF00);
    call(f_00175638, 0x175690);
    if (call(f_001763F0, 0x175698) != 0) call(f_00331E48, 0x1756AC, 0x3F8CF8 /* "physics: hey, phys-fader was active! (new race mode)" */);
    i32(0x4472D0) = self & 0xFF;
    i32(0x4472D4) = v13;
    if (b != 0) i32(0x4472D8) = i32(b);
    if ((v13 & 0x1000) != 0) return tail(frame, f_00176410);
    if ((v13 & 0x8000) != 0) return tail(frame, f_001763C0);
    return tail(frame, f_001761D0);
}
DECOMP_PORT(00175648, kDiffNoResult)

static void decomp_00175718(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_001BB038, 0x175728);
    if (v3 == 0) return ret(v3);
    call(f_00176710, 0x175738);
    return tail(frame, f_001761F0);
}
DECOMP_PORT(00175718, 0)

static void decomp_00175750(void) {
    const int32_t d = arg(3);
    return tail(f_00176388, kKeep, kKeep, kKeep, d);
}
DECOMP_PORT(00175750, kDiffNoResult)

static void decomp_00175758(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    if (self != 3) {
        call(f_00335D08, 0x175798);
        call(f_00176710, 0x1757A0);
        i32(0x3CDA9C) = 5;
        int32_t i = 0;
        if (i32(0x3CDA9C) == 5) {
            for (;;) {
                ++i;
                call(f_00175F00, 0x1757D0);
                if (i >= 0xA) call(f_00331DF0, 0x1757E4, 0x3F8D30 /* "can't get physics to restart" */);
                if (i32(0x3CDA9C) != 5) break;
            }
        }
        call(f_00335D00, 0x175810);
    }
    i32(0x3CDA98) = self;
    i32(0x447358) = 1;
    int32_t j = 0;
    int32_t v50 = i32(0x447358);
    if (v50 != 0) {
        for (;;) {
            ++j;
            call(f_00175F00, 0x175848);
            if (j >= 0xA) call(f_00331DF0, 0x17585C, 0x3F8D50 /* "can't get physics to postrace phobs" */);
            v50 = i32(0x447358);
            if (v50 == 0) break;
        }
    }
    return ret(v50);
}
DECOMP_PORT(00175758, kDiffNoResult)

static void decomp_00175890(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_001763F0, 0x1758A0);
    if (v3 != 0) return ret(v3);
    return tail(frame, f_001761E0);
}
DECOMP_PORT(00175890, 0)

static void decomp_001758B8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00335D08, 0x1758F8);
    int32_t v21 = i32(0x3CDAC0);
    i32(b) = v21;
    call(f_00133308, 0x175908, i32(0x4472E4), v21);
    call(f_00133188, 0x175918, i32(0x4472E4), self, i32(self + 4));
    int32_t v33 = call(f_001798A8, 0x175920, i32(self));
    i32(0x3CDAC0) = i32(0x3CDAC0) + v33;
    return tail(frame, f_00335D00);
}
DECOMP_PORT(001758B8, kDiffNoResult)

static void decomp_00175958(void) {
    const int32_t d = arg(3);
    return tail(f_001762F8, kKeep, kKeep, kKeep, d);
}
DECOMP_PORT(00175958, kDiffNoResult)

static void decomp_00175960(void) {
    Frame frame(0x40);
    call(f_00335D08, 0x175988);
    call(f_00335D00, 0x175998);
    call(f_00337718, 0x1759A0);
    int32_t v25 = call(f_003377A8, 0x1759A8);
    int32_t v30 = call(f_003377A8, 0x1759B0);
    call(f_00175468, 0x1759B8);
    Num r48 = call_f(f_003A22E8, 0x1759C4, v25 - u64(0x447170)) * 0.001f;
    u64(0x447170) = v30;
    f32(0x3CDAD0) = r48 + (f32(0x3CDAD0) - r48) * 0.95f;
    int32_t v55 = call(f_00177400, 0x175A00);
    i32(v55 + 0x1964) = call(f_00176278, 0x175A08);
    return ret(v55);
}
DECOMP_PORT(00175960, 0)

static void decomp_00175A28(void) {
    Frame frame(0x20);
    call(f_00335D08, 0x175A48);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00175A28, kDiffNoResult)

static void decomp_00175A68(void) {
    Frame frame(0x40);
    call(f_00335D08, 0x175A94);
    Num r16 = f32(kRaceClock);
    call(f_0017F5D0, 0x175AC8, Num(max(min(r16 - f32(0x3CDAA0), 0.25f), 0.01f)));
    f32(0x3CDAA0) = r16;
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00175A68, kDiffNoResult)

static void decomp_00175AF0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v64;
    int32_t v58;
    int32_t v15 = self & 1;
    call(f_00335D08, 0x175B38);
    Num r23 = abs(x0);
    int32_t v29 = (self >> 1) & 1;
    int32_t v33 = to_int(r23);
    int32_t v44 = to_int((r23 - to_float(v33) + 1e-05f) * 100.0f);
    int32_t v55 = v33 - quotient(v33, 0x3C) * 0x3C;
    int32_t v56 = quotient(v33, 0x3C) - quotient(quotient(v33, 0x3C), 0x3C) * 0x3C;
    if (!(x0 < 0.0f)) {
        v58 = 0x3F8E20;
    } else {
        v58 = 0x3F8E18;
    }
    if (quotient(quotient(v33, 0x3C), 0x3C) <= 0) {
        i8(frame.sp) = u8(0x3F8E20);
    } else {
        v15 = 0;
        if (v56 >= 0xA) {
            v64 = 0x3F8E20;
        } else {
            v64 = 0x3F8E30;
        }
        call(f_003A7068, 0x175BF8, frame.sp, 0x3F8E28 /* "%d:%s" */, quotient(quotient(v33, 0x3C), 0x3C), v64);
    }
    if (v15 == 0) {
        if (v29 == 0 && v56 <= 0 && i8(frame.sp) == 0) {
            call(f_003A7068, 0x175D20, 0x447178, 0x3F8E78 /* "%s%02d%c%01d" */, v58, v55, i8(i32(0x3CD0CC)), quotient(v44, 0xA));
        } else {
            call(f_003A7068, 0x175CE8, 0x447178, 0x3F8E60 /* "%s%s%01d:%02d%c%01d" */, v58, frame.sp, v56, v55, i8(i32(0x3CD0CC)), quotient(v44, 0xA));
        }
    } else if (v29 == 0 && v56 <= 0 && i8(frame.sp) == 0) {
        call(f_003A7068, 0x175C8C, 0x447178, 0x3F8E50 /* "%s%02d%c%02d" */, v58, v55, i8(i32(0x3CD0CC)), v44);
    } else {
        call(f_003A7068, 0x175C60, 0x447178, 0x3F8E38 /* "%s%s%01d:%02d%c%02d" */, v58, frame.sp, v56, v55, i8(i32(0x3CD0CC)), v44);
    }
    call(f_00335D00, 0x175D30);
    return ret(0x447178);
}
DECOMP_PORT(00175AF0, 0)

static void decomp_00175D60(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    call(f_00335D08, 0x175DA0);
    if (!(x0 < 0.0f)) {
        Num r38 = x0 - x1;
        if (!(abs(r38) <= 1.1920929e-07f)) {
            if (self != 0) {
                call(f_003A7068, 0x175E98, 0x447198, 0x3F8E98 /* "-%dL" */, self, r38);
            } else if (!(r38 < 60.0f)) {
                int32_t v78 = call(f_00175AF0, 0x175E68, 2, r38);
                call(f_003A7068, 0x175E7C, 0x447198, 0x3F8E90 /* "+%s" */, v78);
            } else {
                uint64_t v65 = call_wide(f_003A3CC8, 0x175E3C, r38);
                call(f_003A7068, 0x175E4C, 0x447198, 0x3F8E88 /* "+%1.3f" */, v65);
            }
        } else {
            int32_t v50 = call(f_00175AF0, 0x175EB8, 3, x0);
            call(f_003A7068, 0x175EC8, 0x447198, 0x3F8EA0, v50);
        }
    } else {
        call(f_0010B830, 0x175DCC, 0x447298);
        call(f_003A7068, 0x175DD8, 0x447198, i32(0x44729C));
    }
    call(f_00335D00, 0x175ED8);
    return ret(0x447198);
}
DECOMP_PORT(00175D60, 0)

static void decomp_00175F00(void) {
    Frame frame(0x20);
    call(f_00336D18, 0x175F18);
    if (i32(0x447360) != 0) {
        call(f_001789A0, 0x175F34, i32(0x447364), i32(0x447368));
        i32(0x447360) = 0;
    }
    int32_t v17 = i32(0x3CDA9C);
    if ((uint32_t)(v17 - 1) >= (uint32_t)8) {
        call(f_00331DF0, 0x176034, 0x3F8EA8 /* "Unknown physics state: %d" */, i32(0x3CDA9C));
    } else {
        if (v17 == 1) {
            call(f_001769A8, 0x175F74, i32(0x4472E0));
            i32(0x3CDA9C) = 2;
        } else {
            if (v17 != 3 && v17 != 6) {
                if (v17 == 4) {
                    if (i32(0x4472D0) != 4) {
                        u64(kRaceModeState) = u64(0x4472D0);
                        i32(0x4472C8) = i32(0x4472D8);
                        call(f_00176840, 0x175FC4, 0x4472D0);
                    }
                    call(f_00176FA8, 0x175FCC);
                    i32(0x3CDA9C) = 3;
                } else if (v17 == 5) {
                    call(f_00179BD0, 0x175FE4);
                    call(f_00179A20, 0x175FEC);
                    i32(0x3CDA9C) = 6;
                } else if (v17 == 7) {
                    call(f_00176DA8, 0x176014);
                    i32(0x3CDA9C) = 8;
                }
            } else {
                call(f_00179A20, 0x176004);
            }
        }
    }
    if (i32(0x4472DC) != 0) {
        call(f_001B47D0, 0x17604C);
        i32(0x4472DC) = 0;
    }
    int32_t v74 = i32(0x447358);
    if (v74 != 0) {
        v74 = call(f_00179B58, 0x176068);
        i32(0x447358) = 0;
    }
    return ret(v74);
}
DECOMP_PORT(00175F00, kDiffNoResult)

static void decomp_00176080(void) {
    const int32_t d = arg(3);
    return tail(f_00176638, 0x3CDAA8, kKeep, kKeep, d);
}
DECOMP_PORT(00176080, kDiffNoResult)

static void decomp_00176090(void) {
    Frame frame(0x10);
    call(f_00179AD0, 0x1760A0);
    i32(0x3CDAC8) = 2;
    return tail(frame, f_00176630, 0x3CDAA8);
}
DECOMP_PORT(00176090, 0)

static void decomp_001760C0(void) {
    Frame frame(0x30);
    if (i32(0x4472D0) != 4) {
        call(f_001AFEA0, 0x1760EC);
        if ((i32(0x4472D4) & 0x200) != 0) call(f_001AFE90, 0x176104);
    }
    int32_t v17 = call(f_00203248, 0x17610C);
    int32_t v20 = i32(0x4472D0);
    if (v17 == 0) {
        i32(kRaceTick) = 0;
        i32(kRaceClock) = 0;
        v20 = i32(0x4472D0);
    }
    if (v20 != 4) {
        u64(kRaceModeState) = u64(0x4472D0);
        i32(0x4472C8) = i32(0x4472D8);
        call(f_00176840, 0x176160, 0x4472D0);
    }
    call(f_00176FA8, 0x176168);
    i32(0x3CDA9C) = 3;
    i32(0x3CDAC8) = 2;
    return tail(frame, f_00176630, 0x3CDAA8);
}
DECOMP_PORT(001760C0, 0)

static void decomp_001761A0(void) {
    Frame frame(0x10);
    call(f_001BB030, 0x1761B0);
    i32(0x3CDAC8) = 2;
    return tail(frame, f_00176630, 0x3CDAA8);
}
DECOMP_PORT(001761A0, 0)

static void decomp_001761D0(void) {
    const int32_t d = arg(3);
    return tail(f_00176600, 0x3CDAA8, kKeep, kKeep, d);
}
DECOMP_PORT(001761D0, 0)

static void decomp_001761E0(void) {
    const int32_t d = arg(3);
    return tail(f_001765F0, 0x3CDAA8, kKeep, kKeep, d);
}
DECOMP_PORT(001761E0, 0)

static void decomp_001761F0(void) {
    const int32_t d = arg(3);
    return tail(f_00176620, 0x3CDAA8, kKeep, kKeep, d);
}
DECOMP_PORT(001761F0, 0)

static void decomp_00176200(void) {
    Frame frame(0x10);
    call(f_00119290, 0x176214, 0x4472B8);
    Num r11 = f32(0x3F0FF4);
    f32(0x4472B0) = r11;
    i32(0x4472AC) = (int32_t)0xFFFF0000u;
    f32(0x4472A8) = 292.0f;
    f32(0x4472A4) = 309.77777f;
    f32(0x4472B4) = r11;
    return tail(frame, f_00134708, 0x447298, 0x3F8EF0 /* "High_Scores:DNF" */);
}
DECOMP_PORT(00176200, 0)

static void decomp_00176278(void) {
    Frame frame(0x20);
    const int32_t d = arg(3);
    int32_t v15;
    call(f_001764D8, 0x176294, 0x3CDAA8, kKeep, kKeep, d);
    if ((uint32_t)i32(0x3CDAB4) >= (uint32_t)2) {
        v15 = u8(0x3CDABC);
    } else {
        v15 = ~u8(0x3CDABC) & 0xFF;
    }
    call(f_0023BD58, 0x1762E0, i32(0x44735C), Num(to_float(0xFF - v15) * 0.003921569f));
    return ret(v15);
}
DECOMP_PORT(00176278, 0)

static void decomp_001762F8(void) {
    Frame frame(0x20);
    const int32_t d = arg(3);
    call(f_001764D8, 0x176314, 0x3CDAA8, kKeep, kKeep, d);
    int32_t v12 = 0xFF;
    if (u8(0x3CDABC) == 0xFF) {
        int32_t v14 = i32(0x3CDAB0);
        if (v14 > 0) i32(0x3CDAB0) = v14 - 1;
        v12 = i32(0x3CDAB0);
        if (v12 <= 0) {
            int32_t v18 = i32(0x3CDAB4);
            v12 = (uint32_t)(v18 - 1) < (uint32_t)2;
            if (v12 != 0) {
                v12 = v18 == 1 ? 0 : 3;
                int32_t v22 = i32(0x3CDAB8);
                i32(0x3CDAB4) = v12;
                if (v22 != 0) {
                    v12 = call_at(v22, 0x176370);
                    i32(0x3CDAB8) = 0;
                }
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(001762F8, kDiffNoResult)

static void decomp_00176388(void) {
    Frame frame(0x10);
    const int32_t d = arg(3);
    call(f_00176598, 0x1763A4, 0x3CDAA8, 0x176090, kKeep, d);
    i32(0x3CDAC8) = 2;
    return ret(2);
}
DECOMP_PORT(00176388, kDiffNoResult)

static void decomp_001763C0(void) {
    Frame frame(0x10);
    const int32_t d = arg(3);
    call(f_00176600, 0x1763D4, 0x3CDAA8, kKeep, kKeep, d);
    i32(0x3CDAC8) = 2;
    return ret(2);
}
DECOMP_PORT(001763C0, 0)

static void decomp_001763F0(void) {
    int32_t v1 = i32(0x3CDAB4);
    int32_t v2 = 0;
    if (v1 != 0) v2 = v1 != 3;
    return ret(v2);
}
DECOMP_PORT(001763F0, 0)

static void decomp_00176410(void) {
    Frame frame(0x30);
    if (i32(0x4472D0) != 4) {
        call(f_001AFEA0, 0x17643C);
        if ((i32(0x4472D4) & 0x200) != 0) call(f_001AFE90, 0x176454);
    }
    int32_t v17 = call(f_00203248, 0x17645C);
    int32_t v20 = i32(0x4472D0);
    if (v17 == 0) {
        i32(kRaceTick) = 0;
        i32(kRaceClock) = 0;
        v20 = i32(0x4472D0);
    }
    if (v20 != 4) {
        u64(kRaceModeState) = u64(0x4472D0);
        i32(0x4472C8) = i32(0x4472D8);
        call(f_00176840, 0x1764B0, 0x4472D0);
    }
    call(f_00176FA8, 0x1764B8);
    i32(0x3CDA9C) = 3;
    return ret(3);
}
DECOMP_PORT(00176410, kDiffNoResult)

static void decomp_001764D8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    int32_t v26;
    int32_t v10 = 0x3D0000;
    if ((uint32_t)(i32(self + 0xC) - 1) < (uint32_t)2) {
        int32_t v11 = i32(v10 - 0x253C);
        if (v11 != 0) {
            int32_t v28 = call(f_00337718, 0x17654C, kKeep, kKeep, kKeep, d);
            int32_t v35 = v28 - i32(self + 4);
            v10 = 0 < quotient(v35 * 0xFF, 0x2EE);
            int32_t v41 = v10 == 0 ? 0 : quotient(v35 * 0xFF, 0x2EE);
            v26 = 0xFE >= v41 ? v41 : 0xFF;
        } else {
            int32_t v18 = i32(kRaceTick) - i32(self);
            v10 = v11 >= quotient(v18 * 0xFF, 0x2D) ? 0 : quotient(v18 * 0xFF, 0x2D);
            v26 = 0xFE >= v10 ? v10 : 0xFF;
        }
        i8(self + 0x14) = v26;
    }
    return ret(v10);
}
DECOMP_PORT(001764D8, kDiffNoResult)

static void decomp_00176598(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    i32(self + 0xC) = 2;
    i32(self + 0x10) = b;
    int32_t v9 = call(f_00337718, 0x1765B8, kKeep, kKeep, kKeep, d);
    int32_t v14 = i32(kRaceTick);
    i32(self + 8) = 7;
    i32(self + 4) = v9;
    i32(self) = v14;
    i32(0x3CDAC8) = 1;
    return ret(v9);
}
DECOMP_PORT(00176598, 0)

static void decomp_001765F0(void) {
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    return tail(f_00176598, self, 0x176640, kKeep, d);
}
DECOMP_PORT(001765F0, 0)

static void decomp_00176600(void) {
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    if (i32(self + 0xC) != 3) return tail(f_00176598, self, 0x1760C0, kKeep, d);
    return tail(f_001760C0);
}
DECOMP_PORT(00176600, 0)

static void decomp_00176620(void) {
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    return tail(f_00176598, self, 0x1761A0, kKeep, d);
}
DECOMP_PORT(00176620, 0)

static void decomp_00176630(void) {
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    return tail(f_00176888, self, 0, kKeep, d);
}
DECOMP_PORT(00176630, 0)

static void decomp_00176638(void) {
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    return tail(f_00176630, self, kKeep, kKeep, d);
}
DECOMP_PORT(00176638, kDiffNoResult)

static void decomp_00176640(void) {
    i32(0x4472DC) = 1;
    return ret(1);
}
DECOMP_PORT(00176640, 0)

static void decomp_00176658(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = i32(b);
    i32(self) = v8;
    call(f_003A5E1C, 0x176680, self + 4, b + 4, v8);
    return ret(self);
}
DECOMP_PORT(00176658, kDiffNoResult)

static void decomp_001766C8(void) {
    return ret(i32(0x3CDA90));
}
DECOMP_PORT(001766C8, 0)

static void decomp_001766D8(void) {
    const int32_t self = arg(0);
    i32(0x3CDA90) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(001766D8, 0)

static void decomp_001766E8(void) {
    return ret(i32(0x3CDAC4));
}
DECOMP_PORT(001766E8, 0)

static void decomp_00176728(void) {
    const Num x0 = arg_f(0);
    f32(0x4472A8) = x0;
    return ret(0x440000);
}
DECOMP_PORT(00176728, 0)

static void decomp_00176738(void) {
    return ret_f(f32(0x4472A4), 0x440000);
}
DECOMP_PORT(00176738, kDiffFloatRet)

static void decomp_00176748(void) {
    return ret_f(f32(0x4472A8), 0x440000);
}
DECOMP_PORT(00176748, kDiffFloatRet)

static void decomp_00176758(void) {
    return ret(0x447338);
}
DECOMP_PORT(00176758, 0)

static void decomp_00176768(void) {
    return ret(0x4472F0);
}
DECOMP_PORT(00176768, 0)

static void decomp_00176778(void) {
    return ret(i32(0x3CDA98));
}
DECOMP_PORT(00176778, 0)

static void decomp_00176788(void) {
    return ret(0x4472C8);
}
DECOMP_PORT(00176788, kDiffNoResult)

static void decomp_001767A8(void) {
    return ret(i32(kEventBits));
}
DECOMP_PORT(001767A8, 0)

static void decomp_001767B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x447364) = self;
    i32(0x447368) = b;
    i32(0x447360) = 1;
    return ret(1);
}
DECOMP_PORT(001767B8, kDiffNoResult)

static void decomp_001767D8(void) {
    Frame frame(0x10);
    i32(0x3CDA9C) = 0;
    call(f_001D5D40, 0x1767F0);
    call(f_001AF270, 0x1767F8);
    call(f_00183FB0, 0x176800);
    call(f_00132F30, 0x17680C, i32(0x4472E4));
    call(f_00132F18, 0x176818, i32(0x4472E0));
    call(f_00335CF8, 0x17682C);
    i32(0x3CDA88) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(001767D8, kDiffNoResult)

static void decomp_00176840(void) {
    const int32_t self = arg(0);
    i32(self) = 4;
    i32(self + 4) = 0;
    return tail(f_003A5FD0, self + 8, 0, 4);
}
DECOMP_PORT(00176840, kDiffNoResult)

static void decomp_00176860(void) {
    const int32_t self = arg(0);
    if (i32(self + 8) == i32(0x3CD008)) return ret(0x3D0000);
    return tail(f_00134620, self);
}
DECOMP_PORT(00176860, 0)

static void decomp_00176888(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v9;
    Num r11;
    i32(self + 0xC) = 1;
    i32(self + 0x10) = b;
    call(f_00337718, 0x1768A8, kKeep, kKeep, kKeep, d);
    v9 = result();
    r11 = result_f();
    int32_t v14 = i32(kRaceTick);
    i32(self + 4) = v9 + 0x32;
    i32(self + 8) = 0;
    i32(self) = v14 + 3;
    return ret_f(r11, v9 + 0x32);
}
DECOMP_PORT(00176888, kDiffFloatRet)

static void decomp_001768D8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = call(f_003A4D78, 0x1768E8, self);
    int32_t v8 = v4;
    if (v4 < 0) v8 = 0 - v8;
    int32_t v9 = v8 < 0x65;
    if (v9 == 0) return ret(v9);
    return tail(frame, f_00331C00);
}
DECOMP_PORT(001768D8, 0)

static void decomp_001769A8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    call(f_002032C8, 0x1769FC);
    call(f_00176918, 0x176A04, 0x4473B0);
    call(f_00176918, 0x176A0C, 0x4473B8);
    call(f_00176918, 0x176A14, 0x4473C0);
    i32(0x3CDADC) = call(f_00335D10, 0x176A20);
    int32_t v49 = call(f_0012E870, 0x176A38, 0x70, 0x3F8F58 /* "util_centerline" */);
    i32(0x3CDAD8) = call(f_0013A2B0, 0x176A48, v49, 0, 4);
    call(f_003A5FD0, 0x176A60, 0x44A4C0, 0, 0x840);
    call(f_0012EF50, 0x176A74, 4, i32(0x4473B0), i32(0x4473B4));
    call(f_0012EF50, 0x176A84, 3, i32(0x4473B8), i32(0x4473BC));
    call(f_0012EF50, 0x176A94, 5, i32(0x4473C0), i32(0x4473C4));
    i32(0x447424) = call(f_001120D8, 0x176AA4, 0x3F8F68 /* "Physics" */, 0);
    i32(0x4473C8) = -1;
    call(f_003A5FD0, 0x176AD0, 0x4473D8, 0, 8);
    i32(0x4473CC) = -1;
    call(f_003A5FD0, 0x176AE4, 0x4473E0, 0, 8);
    i32(0x4473D0) = -1;
    call(f_003A5FD0, 0x176AF8, 0x4473E8, 0, 8);
    i32(0x4473D4) = -1;
    call(f_003A5FD0, 0x176B0C, 0x4473F0, 0, 8);
    i32(0x4473F8) = call(f_0013D460, 0x176B14);
    i32(0x447428) = 0;
    call(f_001BF9D0, 0x176B28);
    call(f_001D5590, 0x176B30);
    call(f_001BC900, 0x176B38);
    call(f_001B24C0, 0x176B40);
    call(f_001B4080, 0x176B48);
    call(f_001DAE28, 0x176B50);
    call(f_00202BE0, 0x176B58);
    call(f_00185300, 0x176B60);
    int32_t v148 = call(f_00176768, 0x176B68);
    call(f_001B4088, 0x176B70, v148);
    call(f_001E8860, 0x176B78);
    call(f_00268B08, 0x176B80);
    call(f_00172E58, 0x176B88);
    i32(0x447404) = call(f_0012E7D0, 0x176B98, 0x2000, 0x3F8F70 /* "phob_list" */);
    if (call(f_00211098, 0x176BA4) == 0) {
        i32(0x4473FC) = call(f_001A00B8, 0x176BC8, 0x3F8F80 /* "track.sol" */);
    } else {
        i32(0x4473FC) = call(f_00101448, 0x176BB4);
    }
    int32_t v184 = 0x81;
    int32_t v186 = 0x9F204;
    for (;;) {
        i32(v186) = 0;
        v184 -= 0xA;
        i32(v186 - 4) = 0;
        i32(v186 - 8) = 0;
        i32(v186 - 0xC) = 0;
        i32(v186 - 0x10) = 0;
        i32(v186 - 0x14) = 0;
        i32(v186 - 0x18) = 0;
        i32(v186 - 0x1C) = 0;
        i32(v186 - 0x20) = 0;
        i32(v186 - 0x24) = 0;
        v186 -= 0x28;
        if (v184 < 0) {
            i32(0x447450) = 0;
            i32(0x447448) = 0;
            i32(0x447454) = 0;
            i32(0x447408) = 0;
            i32(0x44744C) = 0;
            i32(0x4474A8) = 0;
            i32(0x4494B8) = 0;
            i32(0x4484B0) = 0;
            int32_t v196 = call(f_00133440, 0x176C5C, self);
            call(f_001333D8, 0x176C68, v196);
            call(f_001AF118, 0x176C70);
            int32_t v207 = v196;
            for (;;) {
                if (call(f_001783E0, 0x176C8C, v207, frame.sp) == 0) {
                    call(f_00132F30, 0x176C9C, v196);
                    call(f_001BF928, 0x176CA4);
                    call(f_0017D3A8, 0x176CAC, 0x1000);
                    int32_t v226 = i32(0x4473F8);
                    i32(0x447434) = 0;
                    int32_t v229 = 1 < v226 ? v226 : 1;
                    i32(0x44742C) = v229;
                    i32(0x447430) = v229;
                    call(f_001C29E8, 0x176CE0);
                    i32(0x447440) = call(f_0012E9B0, 0x176CF8, 0x3F8F90 /* "PhysMessage" */, i32(0x3CDAC0) + 0x8D80);
                    call(f_001ADDC8, 0x176D04);
                    call(f_001BC0B8, 0x176D0C);
                    call(f_001E88C0, 0x176D14);
                    i32(0x447394) = 1;
                    i32(0x447390) = 0;
                    call(f_001BF8B0, 0x176D34, 9, 0x178EE8);
                    call(f_0012EF50, 0x176D48, 4, i32(0x4473B0), i32(0x4473B4));
                    call(f_0012EF50, 0x176D5C, 3, i32(0x4473B8), i32(0x4473BC));
                    call(f_0012EF50, 0x176D70, 5, i32(0x4473C0), i32(0x4473C4));
                    return ret(call(f_00176FA8, 0x176D78));
                }
                call(f_00178378, 0x176C80, i32(frame.sp));
                v207 = v196;
            }
        }
    }
}
DECOMP_PORT(001769A8, kDiffNoResult)

static void decomp_00176DA8(void) {
    Frame frame(0x90);
    int32_t v52;
    int32_t v66;
    int32_t i = 0;
    call(f_001794D8, 0x176DE0);
    call(f_001BF408, 0x176DEC, 0x178EE8);
    call(f_001C3028, 0x176DF4);
    call(f_0017D340, 0x176DFC);
    call(f_0012DB78, 0x176E04, i32(0x447440));
    i32(0x447440) = 0;
    if (i32(0x447408) <= 0) {
        v52 = i32(0x447404);
    } else {
        int32_t v39 = i32(0x447404);
        for (;;) {
            int32_t v42 = i32(i * 4 + v39);
            int32_t v43 = i32(0x447408);
            if (v42 != 0) {
                call_at(i32(i32(v42 + 0x98) + 0xC), 0x176E54, v42, 3);
                v43 = i32(0x447408);
            }
            ++i;
            v39 = i32(0x447404);
            if (i >= v43) {
                v52 = i32(0x447404);
                break;
            }
        }
    }
    if (v52 != 0) call(f_0012DC38, 0x176E9C, v52);
    i32(0x447404) = 0;
    call(f_001AF060, 0x176EA4);
    if (call(f_00211098, 0x176EAC) == 0) {
        call(f_001A0308, 0x176ECC, i32(0x4473FC));
        v66 = i32(0x447400);
    } else {
        call(f_0012DB78, 0x176EBC, i32(0x4473FC));
        v66 = i32(0x447400);
    }
    i32(0x4473FC) = 0;
    if (v66 != 0) call(f_0012DB78, 0x176EE0, v66);
    i32(0x447400) = 0;
    call(f_001742B0, 0x176EE8);
    call(f_001B4630, 0x176EF0);
    call(f_001B2488, 0x176EF8);
    call(f_001B4078, 0x176F00);
    call(f_001F0DC8, 0x176F08);
    call(f_00269258, 0x176F10);
    call(f_00185370, 0x176F18);
    call(f_002031C0, 0x176F20);
    call(f_001DADF0, 0x176F28);
    call(f_001BDE60, 0x176F30);
    call(f_001D5768, 0x176F38);
    call(f_001BF8E8, 0x176F40);
    int32_t v110 = i32(0x3CDAD8);
    i32(0x447424) = 0;
    if (v110 != 0) call_at(i32(i32(v110 + 0x34) + 8), 0x176F5C, v110, 3);
    i32(0x3CDAD8) = 0;
    call(f_002032B0, 0x176F64);
    call(f_00237770, 0x176F6C, 1);
    return tail(frame, f_00335CF8);
}
DECOMP_PORT(00176DA8, kDiffNoResult)

static void decomp_00176FA8(void) {
    Frame frame(0x70);
    call(f_00335D08, 0x176FDC);
    i32(0x447428) = 0;
    i32(0x44743C) = 0;
    if (call(f_00203248, 0x176FF0) != 0) {
        call(f_00176918, 0x177008, 0x4473B0);
        call(f_00176918, 0x177010, 0x4473B8);
        call(f_00176918, 0x177018, 0x4473C0);
    }
    int32_t i = 0;
    call(f_0012EF50, 0x177044, 4, i32(0x4473B0), i32(0x4473B4));
    call(f_0012EF50, 0x177058, 3, i32(0x4473B8), i32(0x4473BC));
    call(f_0012EF50, 0x17706C, 5, i32(0x4473C0), i32(0x4473C4));
    call(f_00176698, 0x177074, 0);
    call(f_001DADE0, 0x17707C);
    call(f_001DA750, 0x177084);
    call(f_001BC958, 0x17708C);
    call(f_00172F80, 0x177094);
    call(f_00138E18, 0x17709C);
    call(f_001B4CB8, 0x1770A4);
    call(f_001AFEB0, 0x1770AC);
    if (i32(0x447408) > 0) {
        int32_t v91 = i32(0x447404);
        for (;;) {
            int32_t v94 = i32(i * 4 + v91);
            int32_t v95 = i32(v94 + 0x98);
            ++i;
            call_at(i32(v95 + 0x10), 0x1770E4, v94, v95);
            v91 = i32(0x447404);
            if (i >= i32(0x447408)) break;
        }
    }
    int32_t j = 0;
    call(f_001B5000, 0x17710C);
    call(f_001C2D10, 0x177114);
    if (i32(0x4473F8) > 0) {
        int32_t v112 = j * 4;
        for (;;) {
            int32_t v115 = j;
            ++j;
            call(f_001D4190, 0x177140, i32(v112 + 0x4473C8), v115);
            v112 = j * 4;
            if (j >= i32(0x4473F8)) break;
        }
    }
    call(f_003A5FD0, 0x177168, 0x4473D8, 0, 8);
    call(f_003A5FD0, 0x177178, 0x4473E0, 0, 8);
    call(f_003A5FD0, 0x177188, 0x4473E8, 0, 8);
    call(f_003A5FD0, 0x177198, 0x4473F0, 0, 8);
    i8(0x44ABF8) = 0;
    i8(0x44A5C8) = 0;
    i8(0x44A4C0) = 0;
    i8(0x44AAF0) = 0;
    i8(0x44A9E8) = 0;
    i8(0x44A8E0) = 0;
    i8(0x44A7D8) = 0;
    i8(0x44A6D0) = 0;
    call(f_002CE190, 0x1771C4);
    call(f_00203150, 0x1771CC);
    int32_t v156 = call(f_002CE180, 0x1771D4);
    int32_t v160 = i32(0x447434);
    if (v156 == 0) {
        i32(0x447394) = 1;
        i32(0x447390) = 0;
        v160 = i32(0x447434);
    }
    i32(0x447434) = v160 + 1;
    call(f_00137FC0, 0x177204);
    call(f_001E8948, 0x17720C);
    call(f_00269170, 0x177214);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00176FA8, kDiffNoResult)

static void decomp_00177248(void) {
    Frame frame(0x10);
    call(f_00203280, 0x177258);
    return tail(frame, f_001AFE90);
}
DECOMP_PORT(00177248, kDiffNoResult)

static void decomp_00177268(void) {
    Frame frame(0x10);
    call(f_00203258, 0x177278);
    return tail(frame, f_001AFEA0);
}
DECOMP_PORT(00177268, kDiffNoResult)

static void decomp_00177320(void) {
    return tail(f_00175758, 3);
}
DECOMP_PORT(00177320, kDiffNoResult)

static void decomp_00177328(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_00179218, 0x4474A8, self & 0xFF, b, c);
}
DECOMP_PORT(00177328, kDiffNoResult)

static void decomp_00177348(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_00179218, 0x4484B0, self & 0xFF, b, c);
}
DECOMP_PORT(00177348, 0)

static void decomp_00177368(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return tail(f_00179218, 0x4494B8, self & 0xFF, b, c);
}
DECOMP_PORT(00177368, 0)

static void decomp_00177388(void) {
    Frame frame(0x280);
    const uint64_t b = arg_pair(1);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    // reads register 2 on entry: v10
    u64(frame.sp + 0x248) = b;
    u64(frame.sp + 0x250) = c;
    u64(frame.sp + 0x258) = d;
    u64(frame.sp + 0x260) = e;
    u64(frame.sp + 0x268) = f;
    u64(frame.sp + 0x270) = g;
    u64(frame.sp + 0x278) = h;
    return;
}
DECOMP_PORT(00177388, kDiffNoResult)

static void decomp_001773B0(void) {
    Frame frame(0x280);
    const uint64_t b = arg_pair(1);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    // reads register 2 on entry: v10
    u64(frame.sp + 0x248) = b;
    u64(frame.sp + 0x250) = c;
    u64(frame.sp + 0x258) = d;
    u64(frame.sp + 0x260) = e;
    u64(frame.sp + 0x268) = f;
    u64(frame.sp + 0x270) = g;
    u64(frame.sp + 0x278) = h;
    return;
}
DECOMP_PORT(001773B0, 0)

static void decomp_001773D8(void) {
    Frame frame(0x270);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    // reads register 2 on entry: v9
    u64(frame.sp + 0x240) = c;
    u64(frame.sp + 0x248) = d;
    u64(frame.sp + 0x250) = e;
    u64(frame.sp + 0x258) = f;
    u64(frame.sp + 0x260) = g;
    u64(frame.sp + 0x268) = h;
    return;
}
DECOMP_PORT(001773D8, 0)

static void decomp_00177400(void) {
    Frame frame(0xB0);
    int32_t v5;
    uint64_t v134;
    int32_t v135;
    int32_t i;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    Num r150;
    int32_t v29;
    int32_t v35;
    int32_t v42;
    int32_t v44;
    int32_t v46;
    int32_t v49;
    int32_t v52;
    int32_t v53;
    int32_t v59;
    int32_t v61;
    int32_t v70;
    int32_t v82;
    int32_t v94;
    int32_t j;
    int32_t v105;
    int32_t v109;
    int32_t v110;
    v5 = i32(0x447440);
    i32(frame.sp) = v5 + 0x8D80;
    i32(v5 + 0x1968) = 0;
    i = 0;
    if (i32(0x44742C) <= 0) {
        v20 = v5 + 0x394;
        v21 = v5 + 0x196C;
        v22 = v5 + 0x2970;
    } else {
        v20 = v5 + 0x394;
        v21 = v5 + 0x196C;
        v22 = v5 + 0x2970;
        for (;;) {
            v29 = v5 + i * 0xE4 + 4;
            call(f_001C31A0, 0x177480, v29, i);
            v35 = i * 8;
            v42 = i32(i32(v29 + 0x3C) * 4 + kParticipantTable);
            i32(v29 + 0x50) = i32(v35 + 0x4473D8);
            v44 = i32(v42 + 0x260);
            v46 = i32(v44);
            i32(v29 + 0x4C) = i32(v35 + 0x4473DC);
            v49 = call_at(i32(v46 + 0x18), 0x1774C8, v44, v35 + 0x4473D8, v35, kParticipantTable);
            v52 = i32(v49);
            v53 = 3;
            f32(v29 + 0x5C) = f32(v52 + 0x28);
            f32(v29 + 0x54) = f32(v49 + 0x44);
            f32(v29 + 0x58) = f32(v49 + 0x4C);
            if (v52 != 0) v53 = u8(v52 + 0x34);
            i32(v29 + 0x68) = v53;
            ++i;
            u64(v29 + 0x60) = u64(v49 + 0xC);
            v59 = i32(v42 + 0x90);
            u64(v29 + 0x6C) = u64(v42 + 0x88);
            i32(v29 + 0x74) = v59;
            v61 = i32(v42 + 0x78);
            u64(v29 + 0x78) = u64(v42 + 0x70);
            i32(v29 + 0x80) = v61;
            if (i >= i32(0x44742C)) break;
        }
    }
    v70 = i32(0x44742C);
    i32(v5 + 0x3A8) = i32(0x447434);
    i32(v5 + 0x3A4) = v70;
    i32(v20) = i32(0x4473C8);
    i32(v20 + 4) = i32(0x4473CC);
    i32(v20 + 8) = i32(0x4473D0);
    i32(v20 + 0xC) = i32(0x4473D4);
    if (call(f_00203248, 0x1775A4) != 0) {
        v82 = call(f_001D3F78, 0x1775B4, 0);
        if (call(f_001792B0, 0x1775BC, v82) == 0 && call(f_001BFA30, 0x1775CC) == 0) goto L1775DC;
    }
    i32(v5 + 0x3A4) = 1;
L1775DC:
    v94 = i32(v5 + 0x3A4);
    j = 0;
    i32(0x447430) = v94;
    call(f_00237770, 0x1775F0, v94);
    f32(v5) = f32(kRaceClock);
    if (i32(0x447408) > 0) {
        v105 = i32(0x447404);
        for (;;) {
            v109 = i32(j * 4 + v105);
            v110 = i32(v109 + 0x98);
            ++j;
            call_at(i32(v110 + 0x24), 0x177630, v109, i32(frame.sp), v110);
            v105 = i32(0x447404);
            if (j >= i32(0x447408)) break;
        }
    }
    call(f_001B69D8, 0x17764C, v5);
    call(f_00202C18, 0x177654, v5);
    call(f_001DA6E8, 0x17765C, v5);
    v134 = u64(0x447418);
    v135 = i32(0x447420);
    u64(v5 + 0x1130) = u64(0x447410);
    u64(v5 + 0x1138) = v134;
    i32(v5 + 0x1140) = v135;
    call(f_00176658, 0x17769C, v21, 0x4474A8);
    call(f_00176658, 0x1776AC, v22, 0x4484B0);
    r150 = call_f(f_001D5438, 0x1776B4);
    f32(v5 + 0x1968) = max(0.0f, min(f32(v5 + 0x1968) + r150, 0.85f));
    i32(0x4484B0) = 0;
    return ret(v5);
}
DECOMP_PORT(00177400, 0)
