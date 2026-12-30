// The loop a race runs in: pause, finish, pit stalls and the ghost car.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/canvas.h"
#include "layout/view.h"

extern "C" {
void f_00101460(void), f_00106210(void), f_00106868(void), f_00106928(void), f_001114E0(void), f_00111558(void), f_001116E0(void);
void f_00111E10(void), f_00111E78(void), f_00111F10(void), f_001120D8(void), f_001125C0(void), f_00112A08(void), f_00112A70(void);
void f_00112B48(void), f_00112BE0(void), f_00112C80(void), f_00112CC8(void), f_00112DD8(void), f_00112F18(void), f_00112F60(void);
void f_00112F68(void), f_00112F78(void), f_001132C8(void), f_001134E0(void), f_001136C0(void), f_00113800(void), f_00113918(void);
void f_00113B28(void), f_00113C78(void), f_00113D10(void), f_00113D90(void), f_00113EE8(void), f_00113FF8(void), f_001141F8(void);
void f_00114330(void), f_00114358(void), f_00114860(void), f_001151B0(void), f_001155C8(void), f_00115758(void), f_00115AA8(void);
void f_00115C08(void), f_00115D40(void), f_00115E80(void), f_001163C8(void), f_00116558(void), f_00116600(void), f_00116768(void);
void f_00116778(void), f_00116910(void), f_00116990(void), f_00116A18(void), f_00116AC8(void), f_00116CD0(void), f_00116D38(void);
void f_00116E38(void), f_00116EA0(void), f_001170C0(void), f_001170D0(void), f_00117438(void), f_001175C8(void), f_00117CF0(void);
void f_00118090(void), f_00118988(void), f_00118F50(void), f_001191D8(void), f_00119238(void), f_00119290(void), f_0011A690(void);
void f_0011A700(void), f_0011B8C8(void), f_0011B960(void), f_0011C278(void), f_0011C730(void), f_0011C7B0(void), f_0011CE98(void);
void f_0011D298(void), f_0011D2B8(void), f_0011DB50(void), f_0011DB60(void), f_0011DB88(void), f_0011DBC0(void), f_0011DBE0(void);
void f_0011DBF0(void), f_0011DC10(void), f_0011DC90(void), f_0011E668(void), f_0011E8C0(void), f_0011F1E8(void), f_0011F430(void);
void f_0011F8D0(void), f_00120740(void), f_00120C50(void), f_00123958(void), f_00123960(void), f_00125388(void), f_001255A0(void);
void f_00128A90(void), f_0012A460(void), f_0012A508(void), f_0012A560(void), f_0012DC30(void), f_0012DC38(void), f_0012E6D0(void);
void f_0012E6E0(void), f_0012E7D0(void), f_0012E870(void), f_0012ED60(void), f_0012ED70(void), f_0012EE08(void), f_0012EE40(void);
void f_00131380(void), f_00131460(void), f_001315D8(void), f_00132548(void), f_00132638(void), f_00132720(void), f_00132798(void);
void f_00132820(void), f_00132890(void), f_00134620(void), f_00134708(void), f_00134D60(void), f_00134DD0(void), f_001377C0(void);
void f_00137838(void), f_00138E68(void), f_0013AE50(void), f_0013AE88(void), f_0013D3C8(void), f_0013D3E0(void), f_0013D460(void);
void f_0013D480(void), f_0013D4B0(void), f_0013DCE0(void), f_0013E070(void), f_0013E1C0(void), f_0013E368(void), f_001741C0(void);
void f_00175600(void), f_00175648(void), f_00175890(void), f_00175A68(void), f_001766E8(void), f_001766F8(void), f_00176710(void);
void f_00176768(void), f_00176798(void), f_001767A8(void), f_001B1590(void), f_001BEB70(void), f_001BECA0(void), f_001BF250(void);
void f_001D41B0(void), f_001D9B60(void), f_001DA0B0(void), f_001F0D68(void), f_001F0D78(void), f_00200C68(void), f_002040F8(void);
void f_0020EEC0(void), f_0020F168(void), f_0020F798(void), f_00210F98(void), f_00210FB8(void), f_002110A8(void), f_00211160(void);
void f_00211230(void), f_00211258(void), f_00211378(void), f_00211410(void), f_002114D0(void), f_002114E0(void), f_002114F8(void);
void f_002116A8(void), f_00213238(void), f_00213260(void), f_00239268(void), f_002392A0(void), f_002392E0(void), f_00239330(void);
void f_002393A8(void), f_002393B8(void), f_0023BD58(void), f_0023BDE0(void), f_0023BF38(void), f_00268590(void), f_00269428(void);
void f_0028D640(void), f_0028D6E8(void), f_00297548(void), f_00297A88(void), f_0029C778(void), f_0029C968(void), f_0029CA40(void);
void f_0029DC10(void), f_0029DC50(void), f_0029DD80(void), f_0029E138(void), f_002A22A0(void), f_002B7610(void), f_002CBCC8(void);
void f_002CE148(void), f_002CE178(void), f_002CE180(void), f_002CE1D8(void), f_002CE1E0(void), f_002CE1E8(void), f_002D5760(void);
void f_002D58E8(void), f_002D6098(void), f_002D60C0(void), f_002DBB40(void), f_002DDC08(void), f_002DDFB8(void), f_002DE108(void);
void f_002DE1A0(void), f_002DE1F8(void), f_002DE250(void), f_002E2850(void), f_002E2AE8(void), f_002E2B60(void), f_002E2D28(void);
void f_002E2EF0(void), f_002E2F00(void), f_002E2F28(void), f_002E5038(void), f_002E6050(void), f_002E6098(void), f_002E60C8(void);
void f_002E6AD0(void), f_002E6AE8(void), f_002E6B80(void), f_0032EC28(void), f_0032EDA0(void), f_0032EF80(void), f_0032FAB0(void);
void f_0032FD58(void), f_0032FFE0(void), f_00330030(void), f_003300A8(void), f_003301A8(void), f_003301F0(void), f_00330268(void);
void f_00330790(void), f_00331BF0(void), f_00331DF0(void), f_00331E48(void), f_00333630(void), f_00333C18(void), f_00335030(void);
void f_00335110(void), f_00335148(void), f_00335198(void), f_00335278(void), f_00335288(void), f_003353E8(void), f_003356D0(void);
void f_00335CF8(void), f_00335D00(void), f_00335D08(void), f_00335D10(void), f_00337718(void), f_00338398(void), f_0033C168(void);
void f_0033C2C8(void), f_0033C4C8(void), f_0033C4D0(void), f_0033C4D8(void), f_0033C4E8(void), f_0033C4F8(void), f_0033EC78(void);
void f_0033ECB0(void), f_0033FED0(void), f_00348C40(void), f_0034D5C0(void), f_0034D7D0(void), f_0034D8A0(void), f_0034D988(void);
void f_0034DEC0(void), f_0034DFE0(void), f_0034E120(void), f_0034E198(void), f_0034E530(void), f_0034E7E8(void), f_0034E818(void);
void f_0034E8D0(void), f_0034F670(void), f_0034FC78(void), f_00351320(void), f_00353140(void), f_00353460(void), f_00354B48(void);
void f_003694D0(void), f_003697B0(void), f_0036A2C0(void), f_0036A330(void), f_00386C90(void), f_0039C628(void), f_0039C750(void);
void f_003A3CC8(void), f_003A5CA8(void), f_003A5E1C(void), f_003A5FD0(void), f_003A7068(void), f_003A72D8(void), f_003A738C(void);
void f_003A778C(void), f_003A79D8(void);
}

using namespace decomp_lang;

static void decomp_00111000(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v12 = i32(self + 0x20);
    if (v12 != 0) {
        Num r28 = call_f(f_0039C750, 0x111060, Num(f32(kRaceClock) * 0.2f), Num(1.0f));
        Num r36 = call_f(f_001114E0, 0x111074, self, b, c) - r28 * 6.2831855f;
        if (3.1415927f < r36) r36 -= 6.2831855f;
        if (r36 < -3.1415927f) r36 += 6.2831855f;
        call(f_002110A8, 0x1110CC);
        call(f_001BECA0, 0x1110D4, Num(r36 * 0.7957747f));
        v12 = call(f_001BEB70, 0x1110DC);
    }
    return ret(v12);
}
DECOMP_PORT(00111000, 0)

static void decomp_00111100(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x20) = 0;
    return;
}
DECOMP_PORT(00111100, 0)

static void decomp_00111108(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    i32(self + 0x20) = 1;
    int32_t v6 = i32(self + 0x14);
    return ret(call_at(i32(v6 + 0x34), 0x11112C, self, kKeep, kKeep, v6));
}
DECOMP_PORT(00111108, 0)

static void decomp_00111138(void) {
    const int32_t self = arg(0);
    return tail(f_0028D640, self, 0, 0x3C3C68, 4);
}
DECOMP_PORT(00111138, 0)

static void decomp_00111150(void) {
    return ret(0);
}
DECOMP_PORT(00111150, 0)

static void decomp_00111158(void) {
    return ret(0);
}
DECOMP_PORT(00111158, 0)

static void decomp_00111160(void) {
    return ret(0);
}
DECOMP_PORT(00111160, 0)

static void decomp_00111168(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00111168, 0)

static void decomp_00111170(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00111170, 0)

static void decomp_00111178(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00111178, 0)

static void decomp_00111180(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00111180, 0)

static void decomp_00111188(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00111188, 0)

static void decomp_00111190(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00111190, 0)

static void decomp_00111198(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00111198, 0)

static void decomp_001111A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001111A0, 0)

static void decomp_001111A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001111A8, 0)

static void decomp_001111B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001111B0, 0)

static void decomp_001111B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001111B8, 0)

static void decomp_001111C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001111C0, 0)

static void decomp_001111C8(void) {
    const int32_t self = arg(0);
    return tail(f_0028D6E8, self);
}
DECOMP_PORT(001111C8, 0)

static void decomp_001111D0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001111D0, 0)

static void decomp_001111D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001111D8, 0)

static void decomp_001111E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001111E0, 0)

static void decomp_001111E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x14) = 0x3ED4F8;
    if ((b & 1) == 0) return ret(0x3ED4F8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(001111E8, 0)

static void decomp_00111210(void) {
    const int32_t self = arg(0);
    if (i32(self + 8) == i32(0x3CD008)) return ret(0x3D0000);
    return tail(f_00134620, self);
}
DECOMP_PORT(00111210, 0)

static void decomp_00111238(void) {
    Frame frame(0x100);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    Num r64;
    int32_t v71;
    int32_t v74;
    Num r82;
    int32_t v31;
    Num r32;
    int32_t v40;
    int32_t v104;
    int32_t v109;
    int32_t i;
    Num r47;
    int32_t v114;
    int32_t v115;
    Num r52;
    int32_t v120;
    Num r63;
    i32(frame.sp + 0x20) = c;
    call(f_00348C40, 0x111294, b);
    v31 = i32(0x437AFC);
    r32 = f32(kRaceClock);
    if (v31 != 0) {
        v40 = (-1 < e ? e : e + 3) >> 2;
        i = 0;
        r47 = 1.0f / to_float(v40);
        v31 = to_int(r32 / r47 / f32(0x437AF4));
        i32(frame.sp + 0x24) = quotient(e, v40);
        if (v40 > 0) {
            r52 = bits(v31);
            for (;;) {
                r63 = f32(0x437AF4);
                r64 = 0.0f;
                v71 = call(f_001BF250, 0x11135C, frame.sp, Num((to_float(i) * r47 - 0.5f) * r63 + to_float(bits_of(r52)) * r47 * r63));
                v74 = i32(0x437AFC);
                if (v71 != 0) {
                    if (v74 == 2) {
                        r82 = f32(frame.sp + 0xC);
                    } else {
                        if (v74 >= 3) {
                            if (v74 != 3) goto L1113E4;
                            r64 = f32(0x437AF8) * f32(frame.sp + 8) * 0.005f;
                            goto L1113E4;
                        }
                        if (v74 != 1) goto L1113E4;
                        r82 = f32(frame.sp + 0x10);
                    }
                    r64 = f32(0x437AF8) * 0.5f * (r82 * 0.5f) + 0.5f;
                }
L1113E4:
                if (r64 < 0.0f) r64 = 0.0f;
                if (1.0f < r64) r64 = 1.0f;
                v104 = d + f;
                v109 = i32(frame.sp + 0x20) + i * i32(frame.sp + 0x24);
                v114 = to_int((1.0f - r64) * to_float(f)) + d;
                v115 = v114;
                if ((uint32_t)(i32(0x437AFC) - 1) < (uint32_t)2) {
                    v104 = d + ((f + (int32_t)((uint32_t)f >> 0x1F)) >> 1);
                    if (v114 < v104) {
                        v120 = v109 + quotient(e, v40);
                        goto L111480;
                    }
                    v114 = v104;
                    v104 = v115;
                }
                v120 = v109 + quotient(e, v40);
L111480:
                ++i;
                call(f_0033FED0, 0x111490, v109, v114, v120 - 1, v104, colours::black());
                v31 = i < v40;
                if (v31 == 0) break;
            }
        }
    }
    return ret(v31);
}
DECOMP_PORT(00111238, 0)

static void decomp_001114E0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v24;
    Num r26;
    int32_t v7 = i32(self + 8);
    int32_t v8 = i32(self + 0xC);
    call(f_0039C628, 0x111540, Num(to_float(c - i32(self + 4) - ((v8 + (int32_t)((uint32_t)v8 >> 0x1F)) >> 1))), Num(to_float(b - i32(self) - ((v7 + (int32_t)((uint32_t)v7 >> 0x1F)) >> 1))));
    v24 = result();
    r26 = result_f();
    return ret_f(r26, v24);
}
DECOMP_PORT(001114E0, kDiffFloatRet | kDiffNoResult)

static void decomp_00111550(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00111550, 0)

static void decomp_00111558(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v36;
    int32_t i;
    int32_t v46;
    int32_t v48;
    int32_t v80;
    int32_t v19;
    int32_t v21;
    int32_t v25;
    int32_t v27;
    int32_t v62;
    v19 = -1;
    v21 = 0x2B;
    v25 = u8(c + 0x72);
L111630:
    for (;;) {
        v27 = v25;
        for (;;) {
            if (call(f_003A72D8, 0x111640, self, 0x3ED560 /* "bristol" */) != 0) {
                v36 = (uint32_t)v25 < (uint32_t)0x16;
                if (call(f_003A79D8, 0x111674, self, 0x3ED568 /* "sears" */, 5) == 0) {
                    v46 = 0;
                    if ((uint32_t)v25 >= (uint32_t)0x20) v46 = v25 != 0x2A;
                    v48 = v46;
                    goto L11169C;
                }
            } else if ((uint32_t)v25 < (uint32_t)0x16) {
                v36 = (uint32_t)v27 < (uint32_t)0xC;
            } else {
                v36 = (uint32_t)((v25 - 0x16) & 0xFF) < (uint32_t)0xC;
            }
            v48 = v36 ^ 1;
L11169C:
            if (v48 == 0) return ret((~v19 == 0 ? ((c - b) * (int32_t)0xEEEEEEEFu) >> 3 : v19) & 0xFF);
            v62 = i32(setup_fix(b + 0x960));
            for (;;) {
                v25 = (int32_t)((uint32_t)((v25 + 0xD) & 0xFF) % (uint32_t)0x2B) & 0xFF;
                if (v62 > 0) {
                    i = 1;
                    if (u8(b + 0x72) != v25) {
                        for (;;) {
                            if (i >= v62) break;
                            v80 = i * 0x78 + b;
                            if (u8(v80 + 0x72) == v25) {
                                v19 = i32(v80) == 0x51 ? i : v19;
                                break;
                            }
                            ++i;
                        }
                    } else {
                        v19 = i32(b) == 0x51 ? 0 : v19;
                    }
                }
                if (v19 != -1) goto L111630;
                --v21;
                v27 = v25;
                if (v21 <= 0) break;
            }
        }
    }
}
DECOMP_PORT(00111558, 0)

static void decomp_00111E10(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = i32(b + 0x444);
    int32_t i = 0;
    i32(setup_fix(self + 0x98C)) = v3;
    if (v3 > 0) {
        for (;;) {
            int32_t v9 = i * 4;
            int32_t v12 = i * 0x78;
            ++i;
            int32_t v13 = v12 + self + 0x2C;
            i32(v13 + 0x68) = i32(b + v9 + 4);
            i32(v13 + 0x6C) = i32(b + v9 + 0x448);
            if (i >= i32(setup_fix(self + 0x98C))) break;
        }
    }
    return tail(f_001116E0, self);
}
DECOMP_PORT(00111E10, kDiffNoResult)

static void decomp_00111E78(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t i = 0;
    i32(setup_fix(self + 0x98C)) = c;
    if (c > 0) {
        int32_t v14 = b;
        int32_t v15 = self + 0x2C;
        for (;;) {
            ++i;
            i32(v15 + 0x68) = i32(v14);
            int32_t v17 = i32(v14);
            v14 += 4;
            int32_t v18 = call(f_0012A560, 0x111EC8, v17);
            int32_t v22 = call(f_0012A508, 0x111ED0, i32(v18 + 0x4C));
            i32(v15 + 0x6C) = i32(v22 + 4);
            v15 += 0x78;
            if (i >= i32(setup_fix(self + 0x98C))) break;
        }
    }
    return tail(frame, f_001116E0, self);
}
DECOMP_PORT(00111E78, kDiffNoResult)

static void decomp_00111F10(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v7 = 0;
    call(f_0032FFE0, 0x111F30);
    call(f_0011F1E8, 0x111F50, 0x3ED5E8 /* "preload_track" */, 1, 1, Num(45345.0f));
    call(f_00239330, 0x111F5C, 0x3ED5F8 /* "racesnd.res" */);
    i32(0x437B2C) = call(f_0012EE40, 0x111F68, 0x3ED608 /* "speech" */);
    call(f_003A7068, 0x111F84, frame.sp, 0x3ED610 /* "%s.sfx" */, self + 0xC);
    call(f_002392E0, 0x111F94, 0x3ED618 /* "uibig.res" */, frame.sp);
    call(f_0011F430, 0x111F9C);
    int32_t v50 = i32(0x3C4190);
    if ((v50 & 1) != 0) v7 = (v50 & 0x200) != 0;
    if (i32(0x3C3CE0) != v7) {
        i32(0x3C3CE0) = v7;
        call(f_00131380, 0x111FD0, 0x3ED628 /* "race.res" */);
    }
    call(f_00354B48, 0x111FD8, v7);
    call(f_00132890, 0x111FE0, 0x3ED628 /* "race.res" */);
    call(f_00337718, 0x111FE8);
    int32_t v72 = call(f_001125C0, 0x111FF0);
    call(f_00132890, 0x111FF8, v72);
    call(f_0011F430, 0x112000);
    if (i32(0x3C39D4) == 0) {
        call(f_003A7068, 0x112020, frame.sp + 0x20, 0x3ED5A8 /* "%s.trk" */, self + 0xC);
        if (call(f_00132890, 0x112028, frame.sp + 0x20) != 0) {
            call(f_002392A0, 0x112038, frame.sp + 0x20);
            call(f_001315D8, 0x112040, frame.sp + 0x20);
            int32_t v104 = call(f_00132820, 0x112048, frame.sp + 0x20);
            int32_t v109 = 0x800000 - v104;
            int32_t v113 = -1 >= v109 ? 0 : v109;
            call(f_00331E48, 0x11208C, 0x3ED5B0 /* "texcache: %s has %dK resident, req'ing %dK for cache" */, frame.sp + 0x20, (-1 < v104 ? v104 : v104 + 0x3FF) >> 0xA, (-1 < v113 ? v113 : v113 + 0x3FF) >> 0xA);
            call(f_00353460, 0x112094, v113);
        }
    }
    call(f_0011F430, 0x11209C);
    int32_t v135 = call(f_00134DD0, 0x1120A8, 0x3ED638 /* "track.val" */);
    i32(0x3C3CD8) = v135;
    i32(0x437B28) = 1;
    return ret(v135);
}
DECOMP_PORT_INSIDE(00111F10, kDiffNoResult)

static void decomp_001120D8(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v66;
    int32_t v8;
    int32_t v74;
    int32_t v26;
    int32_t v29;
    int32_t i;
    int32_t v32;
    int32_t v40;
    int32_t v50;
    int32_t v59;
    int32_t v60;
    int32_t v61;
    v8 = i32(0x3C3CD8);
    if (v8 == 0) {
        call(f_00331DF0, 0x112120, 0x3ED670 /* "GameGetTrackInfoTable: No track info: track not loaded?" */, b);
        v8 = call(f_00101460, 0x112128);
    }
    v26 = 0;
    u64(frame.sp + 0x40) = u64(0x3ED6B8);
    v29 = self;
    i = 0;
    v32 = frame.sp + 0x40;
    for (;;) {
        if (call(f_003A72D8, 0x11217C, i32(v32), self) == 0) {
            v40 = call(f_0013D480, 0x11218C, -1);
            call(f_003A7068, 0x1121A0, frame.sp, 0x3ED6C0 /* "%s_%s" */, v40 + 0x18, self);
            v29 = frame.sp;
            v50 = i32(v8);
            break;
        }
        v32 += 4;
        ++i;
        if ((uint32_t)i >= (uint32_t)2) {
            v50 = i32(v8);
            break;
        }
    }
    v59 = v8;
    if (call_at(i32(v50 + 0x10), 0x1121B8, v8, v29) == 0) {
        if (v29 != self) {
            v66 = call_at(i32(i32(v8) + 0x10), 0x1121E4, v59, self);
            v59 = v8;
            if (v66 != 0) {
                v60 = i32(v8);
                v61 = self;
                goto L1121F4;
            }
        }
        v74 = v26;
        if (b != 0) return ret(v74);
        call(f_00331DF0, 0x112220, 0x3ED6C8 /* "game: Track info does not contain table %s" */, v29);
        goto L112220;
    }
    v60 = i32(v8);
    v61 = v29;
L1121F4:
    v26 = call_at(i32(v60 + 8), 0x112200, v59, v61);
L112220:
    v74 = v26;
    return ret(v74);
}
DECOMP_PORT(001120D8, 0)

static void decomp_00112250(void) {
    const int32_t self = arg(0);
    return tail(f_00112DD8, self, 0, 0);
}
DECOMP_PORT(00112250, 0)

static void decomp_00112260(void) {
    const int32_t self = arg(0);
    return tail(f_00112BE0, self, 0, 0);
}
DECOMP_PORT(00112260, kDiffNoResult)

static void decomp_00112270(void) {
    const int32_t self = arg(0);
    return tail(f_00111F10, self);
}
DECOMP_PORT(00112270, kDiffNoResult)

static void decomp_00112278(void) {
    const int32_t self = arg(0);
    int32_t v2 = (uint32_t)(self + 2) < (uint32_t)2;
    if (v2 != 0) return ret(v2);
    return tail(f_00351320, self);
}
DECOMP_PORT(00112278, kDiffNoResult)

// CareerRun
static void decomp_00112298(void) {
    Frame frame(0x20);
    call(f_001255A0, 0x1122A8);
    call(f_00123960, 0x1122B0);
    for (;;) {
        if (call(f_002DDFB8, 0x1122B8) != 0) {
            call(f_002D58E8, 0x1122C8);
            for (;;) {
                call(f_003694D0, 0x1122D0);
                int32_t v19 = call(f_002E2EF0, 0x1122D8);
                if (v19 == 0) {
                    int32_t v30 = call(f_002E2F28, 0x11230C);
                    call(f_002DDC08, 0x112314, v30);
                } else if (call(f_002D6098, 0x1122EC) != 0) {
                    call(f_002D5760, 0x1122FC);
                    continue;
                }
                call(f_002E2AE8, 0x11231C);
                if (v19 != 0) {
                    call(f_002D60C0, 0x11232C);
                    call(f_002DE108, 0x112334);
                    break;
                }
            }
        }
        if (call(f_002DE1A0, 0x11233C) == 0) {
            call(f_001255A0, 0x11234C);
            call(f_00123958, 0x112354);
            int32_t v55 = call(f_002E5038, 0x11235C);
            if (v55 == 0) return ret(v55);
            return tail(frame, f_002DBB40);
        }
    }
}
DECOMP_PORT_INSIDE(00112298, kDiffNoResult)

static void decomp_00112380(void) {
    Frame frame(0x10);
    call(f_00119290, 0x112394, 0x437B20);
    i32(0x437B1C) = (int32_t)0xFFFF0000u;
    i32(0x437B00) = 0x7F000000;
    i32(0x437B0C) = 0x7B;
    i32(0x437B08) = 0;
    i32(0x437B18) = 0;
    i32(0x437B10) = 0;
    i32(0x437B14) = 0;
    return ret(0x7F000000);
}
DECOMP_PORT(00112380, 0)

static void decomp_001123D8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0012A460, 0x1123EC, self);
    return ret(call(f_00128A90, 0x1123F8, v6 + 8, self));
}
DECOMP_PORT(001123D8, 0)

static void decomp_00112408(void) {
    Frame frame(0xA0);
    int32_t v19 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16 = i32(setup_fix(b + 0x960));
    int32_t i = 0;
    if (v16 > 0) {
        int32_t v18 = b + 0x72;
        for (;;) {
            i8(v18) = i;
            ++i;
            v18 += 0x78;
            v16 = i32(setup_fix(b + 0x960));
            v19 = i < v16;
            if (v19 == 0) break;
        }
    }
    int32_t v20 = 0;
    if (v16 > 0) {
        int32_t v25 = b;
        for (;;) {
            if (i32(v25) != 0x50) {
                ++v20;
            } else {
                int32_t v30 = call(f_00111558, 0x1124A4, self, b, v25);
                if (v30 == v20) {
                    call(f_00331E48, 0x1124F4, 0x3ED748 /* "pitstall: player #%d:%d is ok." */, i32(v25 + 0x68), u8(v25 + 0x72));
                } else {
                    int32_t v37 = v30 * 0x78;
                    int32_t v40 = b + v37;
                    call(f_00331E48, 0x1124D0, 0x3ED718 /* "pitstall: swapped player #%d:%d w/ ai #%d:%d" */, i32(v25 + 0x68), u8(v25 + 0x72), i32(b + v37 + 0x68), u8(v40 + 0x72));
                    int32_t v48 = u8(v25 + 0x72);
                    i8(v25 + 0x72) = u8(v40 + 0x72);
                    i8(v40 + 0x72) = v48;
                }
                v16 = i32(setup_fix(b + 0x960));
                ++v20;
            }
            v19 = v20 < v16;
            v25 += 0x78;
            if (v19 == 0) break;
        }
    }
    return ret(v19);
}
DECOMP_PORT(00112408, kDiffNoResult)

static void decomp_00112538(void) {
    Frame frame(0x30);
    Num r32;
    int32_t v27;
    Num r29;
    int32_t v8 = call(f_001120D8, 0x112558, 0x3ED6F8 /* "info" */, 0);
    if (call_at(i32(i32(v8) + 0xC), 0x112578, v8, 0x3ED700 /* "actual_length_miles" */) == 0) {
        call(f_0013AE88, 0x1125A8);
        v27 = result();
        r32 = result_f();
    } else {
        call_at(i32(i32(v8) + 0x24), 0x112590, v8, 0x3ED700 /* "actual_length_miles" */);
        v27 = result();
        r29 = result_f();
        r32 = r29 * 1600.0f;
    }
    return ret_f(r32, v27);
}
DECOMP_PORT(00112538, kDiffFloatRet | kDiffNoResult)

static void decomp_001125C0(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_0013D4B0, 0x1125D0);
    return ret(call(f_0013D480, 0x1125D8, v3) + 0x38);
}
DECOMP_PORT(001125C0, 0)

static void decomp_001125E8(void) {
    Frame frame(0x70);
    int32_t v52 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b > 0) {
        int32_t v8 = b;
        int32_t v12 = (0 - v8) & 3;
        int32_t v14 = self;
        if (v12 != 0) {
            if (v12 < 3) {
                if (v12 < 2) {
                    int32_t v20 = call(f_0012A460, 0x112640, i32(v14));
                    if (i8(v20 + 8) != 0) {
                        call(f_003A7068, 0x112658, frame.sp, 0x3ED5A0 /* "%s.car" */, v20 + 8);
                        call_at(0x132798, 0x112660, frame.sp);
                    }
                    v14 += 4;
                    --v8;
                }
                int32_t v36 = call(f_0012A460, 0x112670, i32(v14));
                if (i8(v36 + 8) != 0) {
                    call(f_003A7068, 0x112688, frame.sp, 0x3ED5A0 /* "%s.car" */, v36 + 8);
                    call_at(0x132798, 0x112690, frame.sp);
                }
                v14 += 4;
                --v8;
            }
            v52 = call(f_0012A460, 0x1126A0, i32(v14));
            int32_t v56 = v52 + 8;
            if (i8(v52 + 8) != 0) {
                call(f_003A7068, 0x1126B8, frame.sp, 0x3ED5A0 /* "%s.car" */, v56);
                v52 = call_at(0x132798, 0x1126C0, frame.sp);
            }
            --v8;
            v14 += 4;
            if (v8 == 0) return ret(v52);
        }
        for (;;) {
            int32_t v67 = call(f_0012A460, 0x1126D8, i32(v14));
            if (i8(v67 + 8) != 0) {
                call(f_003A7068, 0x1126F0, frame.sp, 0x3ED5A0 /* "%s.car" */, v67 + 8);
                call_at(0x132798, 0x1126F8, frame.sp);
            }
            int32_t v83 = call(f_0012A460, 0x112700, i32(v14 + 4));
            if (i8(v83 + 8) != 0) {
                call(f_003A7068, 0x112718, frame.sp, 0x3ED5A0 /* "%s.car" */, v83 + 8);
                call_at(0x132798, 0x112720, frame.sp);
            }
            int32_t v99 = call(f_0012A460, 0x112728, i32(v14 + 8));
            if (i8(v99 + 8) != 0) {
                call(f_003A7068, 0x112740, frame.sp, 0x3ED5A0 /* "%s.car" */, v99 + 8);
                call_at(0x132798, 0x112748, frame.sp);
            }
            v52 = call(f_0012A460, 0x112750, i32(v14 + 0xC));
            int32_t v118 = v52 + 8;
            if (i8(v52 + 8) != 0) {
                call(f_003A7068, 0x112768, frame.sp, 0x3ED5A0 /* "%s.car" */, v118);
                v52 = call_at(0x132798, 0x112770, frame.sp);
            }
            v8 -= 4;
            v14 += 0x10;
            if (v8 == 0) break;
        }
    }
    return ret(v52);
}
DECOMP_PORT(001125E8, kDiffNoResult)

static void decomp_00112798(void) {
    Frame frame(0x70);
    int32_t v52 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b > 0) {
        int32_t v8 = b;
        int32_t v12 = (0 - v8) & 3;
        int32_t v14 = self;
        if (v12 != 0) {
            if (v12 < 3) {
                if (v12 < 2) {
                    int32_t v20 = call(f_0012A460, 0x1127F0, i32(v14));
                    if (i8(v20 + 8) != 0) {
                        call(f_003A7068, 0x112808, frame.sp, 0x3ED5A0 /* "%s.car" */, v20 + 8);
                        call_at(0x132890, 0x112810, frame.sp);
                    }
                    v14 += 4;
                    --v8;
                }
                int32_t v36 = call(f_0012A460, 0x112820, i32(v14));
                if (i8(v36 + 8) != 0) {
                    call(f_003A7068, 0x112838, frame.sp, 0x3ED5A0 /* "%s.car" */, v36 + 8);
                    call_at(0x132890, 0x112840, frame.sp);
                }
                v14 += 4;
                --v8;
            }
            v52 = call(f_0012A460, 0x112850, i32(v14));
            int32_t v56 = v52 + 8;
            if (i8(v52 + 8) != 0) {
                call(f_003A7068, 0x112868, frame.sp, 0x3ED5A0 /* "%s.car" */, v56);
                v52 = call_at(0x132890, 0x112870, frame.sp);
            }
            --v8;
            v14 += 4;
            if (v8 == 0) return ret(v52);
        }
        for (;;) {
            int32_t v67 = call(f_0012A460, 0x112888, i32(v14));
            if (i8(v67 + 8) != 0) {
                call(f_003A7068, 0x1128A0, frame.sp, 0x3ED5A0 /* "%s.car" */, v67 + 8);
                call_at(0x132890, 0x1128A8, frame.sp);
            }
            int32_t v83 = call(f_0012A460, 0x1128B0, i32(v14 + 4));
            if (i8(v83 + 8) != 0) {
                call(f_003A7068, 0x1128C8, frame.sp, 0x3ED5A0 /* "%s.car" */, v83 + 8);
                call_at(0x132890, 0x1128D0, frame.sp);
            }
            int32_t v99 = call(f_0012A460, 0x1128D8, i32(v14 + 8));
            if (i8(v99 + 8) != 0) {
                call(f_003A7068, 0x1128F0, frame.sp, 0x3ED5A0 /* "%s.car" */, v99 + 8);
                call_at(0x132890, 0x1128F8, frame.sp);
            }
            v52 = call(f_0012A460, 0x112900, i32(v14 + 0xC));
            int32_t v118 = v52 + 8;
            if (i8(v52 + 8) != 0) {
                call(f_003A7068, 0x112918, frame.sp, 0x3ED5A0 /* "%s.car" */, v118);
                v52 = call_at(0x132890, 0x112920, frame.sp);
            }
            v8 -= 4;
            v14 += 0x10;
            if (v8 == 0) break;
        }
    }
    return ret(v52);
}
DECOMP_PORT(00112798, kDiffNoResult)

static void decomp_00112948(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    call(f_00134D60, 0x112970, i32(0x3C3CD8));
    i32(0x3C3CD8) = 0;
    i32(0x437B28) = 0;
    int32_t v15 = call(f_001125C0, 0x112980);
    call(f_00132798, 0x112988, v15);
    call(f_00132798, 0x112994, 0x3ED628 /* "race.res" */);
    call(f_0012EE08, 0x11299C);
    i32(0x437B2C) = 0;
    call(f_00239268, 0x1129A4);
    call(f_00269428, 0x1129AC);
    if (i32(0x3C39D4) == 0) {
        call(f_003A7068, 0x1129CC, frame.sp, 0x3ED5A8 /* "%s.trk" */, self + 0xC);
        if (call(f_00132798, 0x1129D4, frame.sp) != 0) call(f_00353140, 0x1129E4);
    }
    return ret(call(f_00354B48, 0x1129EC, 0));
}
DECOMP_PORT_INSIDE(00112948, kDiffNoResult)

static void decomp_00112A08(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    if (i32(0x3C39D4) == 0) {
        call(f_003A7068, 0x112A30, frame.sp, 0x3ED5A8 /* "%s.trk" */, self + 0xC);
        if (call(f_00132798, 0x112A38, frame.sp) != 0) call(f_00353140, 0x112A48);
    }
    int32_t v20 = call(f_001125C0, 0x112A50);
    call(f_00132798, 0x112A58, v20);
    return ret(call(f_00132798, 0x112A64, 0x3ED628 /* "race.res" */));
}
DECOMP_PORT_INSIDE(00112A08, kDiffNoResult)

static void decomp_00112A70(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    call(f_00132890, 0x112A8C, 0x3ED628 /* "race.res" */);
    int32_t v11 = call(f_001125C0, 0x112A94);
    call(f_00132890, 0x112A9C, v11);
    int32_t v19 = i32(0x3C39D4);
    if (v19 == 0) {
        call(f_003A7068, 0x112AC0, frame.sp, 0x3ED5A8 /* "%s.trk" */, self + 0xC);
        v19 = call(f_00132890, 0x112AC8, frame.sp);
        if (v19 != 0) {
            call(f_002392A0, 0x112AD8, frame.sp);
            call(f_001315D8, 0x112AE0, frame.sp);
            int32_t v41 = call(f_00132820, 0x112AE8, frame.sp);
            int32_t v46 = 0x800000 - v41;
            int32_t v50 = -1 >= v46 ? 0 : v46;
            call(f_00331E48, 0x112B2C, 0x3ED5B0 /* "texcache: %s has %dK resident, req'ing %dK for cache" */, frame.sp, (-1 < v41 ? v41 : v41 + 0x3FF) >> 0xA, (-1 < v50 ? v50 : v50 + 0x3FF) >> 0xA);
            v19 = call(f_00353460, 0x112B34, v50);
        }
    }
    return ret(v19);
}
DECOMP_PORT_INSIDE(00112A70, kDiffNoResult)

static void decomp_00112B48(void) {
    Frame frame(0x80);
    int32_t v28 = result();
    const int32_t self = arg(0);
    int32_t v10 = i32(setup_fix(self + 0x98C));
    int32_t i = 0;
    if (v10 > 0) {
        int32_t v15 = self + 0x70;
        for (;;) {
            if (i8(v15) != 0) {
                call(f_003A7068, 0x112BA0, frame.sp, 0x3ED5A0 /* "%s.car" */, v15);
                call_at(0x132798, 0x112BA8, frame.sp);
                v10 = i32(setup_fix(self + 0x98C));
            }
            ++i;
            v28 = i < v10;
            v15 += 0x78;
            if (v28 == 0) break;
        }
    }
    return ret(v28);
}
DECOMP_PORT(00112B48, kDiffNoResult)

static void decomp_00112BE0(void) {
    Frame frame(0x80);
    int32_t v12 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (b != 0) v12 = call(f_00111E78, 0x112C0C, self, b, c);
    int32_t v15 = i32(setup_fix(self + 0x98C));
    int32_t i = 0;
    if (v15 > 0) {
        int32_t v20 = self + 0x70;
        for (;;) {
            if (i8(v20) != 0) {
                call(f_003A7068, 0x112C40, frame.sp, 0x3ED5A0 /* "%s.car" */, v20);
                call_at(0x132890, 0x112C48, frame.sp);
                v15 = i32(setup_fix(self + 0x98C));
            }
            ++i;
            v12 = i < v15;
            v20 += 0x78;
            if (v12 == 0) break;
        }
    }
    return ret(v12);
}
DECOMP_PORT(00112BE0, kDiffNoResult)

static void decomp_00112C80(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v5 = i8(self);
    if (v5 != 0) {
        call(f_003A7068, 0x112CB0, frame.sp, 0x3ED5A0 /* "%s.car" */, self);
        v5 = call_at(0x132798, 0x112CB8, frame.sp);
    }
    return ret(v5);
}
DECOMP_PORT(00112C80, kDiffNoResult)

static void decomp_00112CC8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v5 = i8(self);
    if (v5 != 0) {
        call(f_003A7068, 0x112CF8, frame.sp, 0x3ED5A0 /* "%s.car" */, self);
        v5 = call_at(0x132890, 0x112D00, frame.sp);
    }
    return ret(v5);
}
DECOMP_PORT(00112CC8, kDiffNoResult)

static void decomp_00112D10(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    call(f_00112B48, 0x112D24, self);
    call(f_00112A08, 0x112D2C, self);
    i32(0x3C3CDC) = 0;
    return ret(0x3C0000);
}
DECOMP_PORT(00112D10, kDiffNoResult)

static void decomp_00112D48(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00112A70, 0x112D68, self);
    int32_t i = 0;
    call(f_00111E10, 0x112D78, self, b);
    if (i32(setup_fix(self + 0x98C)) > 0) {
        for (;;) {
            int32_t v24 = i * 0x78;
            ++i;
            call(f_00112CC8, 0x112D9C, v24 + self + 0x70);
            if (i >= i32(setup_fix(self + 0x98C))) break;
        }
    }
    i32(0x3C3CDC) = 1;
    return ret(1);
}
DECOMP_PORT(00112D48, kDiffNoResult)

static void decomp_00112DD8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00112A70, 0x112DFC, self);
    call(f_00112BE0, 0x112E0C, self, b, c);
    i32(0x3C3CDC) = 1;
    return ret(1);
}
DECOMP_PORT(00112DD8, 0)

static void decomp_00112E30(void) {
    int32_t v2 = 0;
    if (i32(0x3C3CD8) != 0 || i32(0x437B28) != 0) v2 = 1;
    return ret(v2);
}
DECOMP_PORT(00112E30, 0)

static void decomp_00112E60(void) {
    Frame frame(0x50);
    call(f_00297A88, 0x112E74, frame.sp);
    call(f_0034D7D0, 0x112E84, frame.sp);
    call(f_0034E530, 0x112EA0, Num(1.0f), Num(1000.0f), Num(1.4398968f));
    call(f_0034DFE0, 0x112EA8, 8);
    call(f_0034DFE0, 0x112EB0, 4);
    call(f_0034E818, 0x112EB8);
    call(f_0011B960, 0x112EE4, -256, 9, 0x3ED7E0 /* "DEMO" */, Num(1.0f), Num(-270.0f), Num(-180.0f));
    call(f_0011D298, 0x112EEC);
    call(f_0034E7E8, 0x112EF4);
    call(f_0034DEC0, 0x112EFC, 4);
    return ret(call(f_0034DEC0, 0x112F04, 8));
}
DECOMP_PORT(00112E60, 0)

static void decomp_00112F18(void) {
    Frame frame(0x10);
    if (call(f_001766E8, 0x112F28) == 0 && call(f_002CE180, 0x112F38) == 0) {
        call(f_00176710, 0x112F48);
        call(f_002393B8, 0x112F50);
    }
    return tail(frame, f_00115758);
}
DECOMP_PORT(00112F18, 0)

static void decomp_00112F60(void) {
    return tail(f_001155C8);
}
DECOMP_PORT(00112F60, 0)

static void decomp_00112F68(void) {
    return ret(1);
}
DECOMP_PORT(00112F68, 0)

static void decomp_00112F78(void) {
    Frame frame(0x310);
    int32_t v4;
    int32_t v6;
    int32_t v38;
    int32_t v40;
    int32_t v50;
    int32_t v59;
    int32_t v64;
    int32_t v65;
    uint64_t v119;
    int32_t v184;
    v6 = 0;
    if (call(f_002DE250, 0x112FB0) == 0) {
        if (call(f_002CBCC8, 0x1130E8) == 0) goto L11311C;
        v6 = 1;
        call(f_003A7068, 0x113100, frame.sp, 0x3ED8C0 /* "Are you sure you want" */);
        v38 = frame.sp + 0x100;
        v40 = 0x3ED8F0 /* "to abandon this dare?" */;
    } else {
        if (call(f_002E60C8, 0x112FC0) != 0 || call(f_002E6098, 0x112FD0) != 0 || call(f_002E6AE8, 0x112FE0) != 0 || call(f_002E6AD0, 0x112FF0) != 0) {
            if (call(f_002E60C8, 0x113000) == 0 && call(f_002E6098, 0x113010) == 0) {
                v50 = 0;
                if (call(f_002E6AE8, 0x113034) == 0) {
                    v50 = 1;
                    if (call(f_002E6AD0, 0x113044) == 0) {
                        call(f_00331DF0, 0x113078, 0x3ED860 /* "escape_confirm_exit: somebody is a liar!" */);
                        v59 = frame.sp + 0x200;
                        goto L113080;
                    }
                }
                v59 = frame.sp + 0x200;
                v64 = call(f_002E6B80, 0x113054, v50);
            } else {
                v65 = call(f_002E6050, 0x113020);
                v59 = frame.sp + 0x200;
                v64 = i32(v65 + 8);
            }
            call(f_002E2850, 0x113064, v64, v59);
L113080:
            call(f_003A7068, 0x113090, frame.sp, 0x3ED890 /* "Really forfeit this race" */);
            v38 = frame.sp + 0x100;
            call(f_003A7068, 0x1130A8, v38, 0x3ED8B0 /* "and your %s?" */, v59);
            goto L1;
        }
        if (call(f_0036A2C0, 0x1130B8) == 0) goto L11311C;
        v6 = 1;
        call(f_003A7068, 0x1130D0, frame.sp, 0x3ED8C0 /* "Are you sure you want" */);
        v38 = frame.sp + 0x100;
        v40 = 0x3ED8D8 /* "to leave career mode?" */;
    }
    call(f_003A7068, 0x113114, v38, v40);
    v59 = frame.sp + 0x200;
    goto L113124;
L11311C:
    v59 = frame.sp + 0x200;
    v38 = frame.sp + 0x100;
L113124:
    if (v6 == 0) {
        call(f_003A7068, 0x11313C, frame.sp, 0x3ED8C0 /* "Are you sure you want" */);
        call(f_003A7068, 0x11314C, v38, 0x3ED908 /* "to quit?" */);
        i32(frame.sp + 0x224) = v38;
        goto L113150;
    }
L1:
    i32(frame.sp + 0x224) = v38;
L113150:
    i32(frame.sp + 0x220) = frame.sp;
    i32(frame.sp + 0x228) = 0;
    u64(frame.sp + 0x200) = u64(frame.sp + 0x220);
    i32(frame.sp + 0x208) = i32(frame.sp + 0x228);
    v119 = u64(0x3ED858);
    u64(frame.sp + 0x230) = u64(0x3ED850);
    u64(frame.sp + 0x238) = v119;
    call(f_00116768, 0x1131AC, 1);
    for (;;) {
        call(f_0034D5C0, 0x1131C8);
        call(f_00113EE8, 0x1131D0);
        call(f_0034D8A0, 0x1131E4, 0, 0, view::screen_width(), view::screen_height());
        call(f_0034D988, 0x1131EC, 2);
        call(f_0034E530, 0x113210, Num(1.0f), Num(1000.0f), Num(1.4398968f));
        call(f_00297A88, 0x113218, frame.sp + 0x240);
        call(f_0034D7D0, 0x113220, frame.sp + 0x240);
        call(f_0011CE98, 0x113230, v59, frame.sp + 0x230, 2);
        call(f_0011D298, 0x113238);
        call(f_0034FC78, 0x113240);
        call(f_0033EC78, 0x113248);
        call(f_00335198, 0x113250);
        if (call(f_0033C4E8, 0x113258) != 0) {
            v184 = call(f_0033C4F8, 0x113268);
            if (v184 == 0xD) {
                v4 = 1;
            } else {
                if (v184 != 0x1B) continue;
                v4 = 0;
            }
            call(f_00116768, 0x113294, 0);
            return ret(v4);
        }
    }
}
DECOMP_PORT(00112F78, 0)

static void decomp_001132C8(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    int32_t v3 = (uint32_t)self < (uint32_t)0xA;
    if (v3 != 0) {
        if (self == 1) {
            call(f_00175890, 0x11336C);
            v3 = 0x430000;
            i32(0x437BB4) = 0;
        } else {
            if (self == 2) {
                if (call(f_00112F78, 0x1133E0) != 0) {
                    if (call(f_0036A330, 0x1133F0) != 0) call(f_002E2F00, 0x113400, 1);
                    call(f_0012ED60, 0x113408, 0);
                    call(f_00175890, 0x113410);
                    call(f_0032EC28, 0x113418, 4);
                    v3 = 1;
                    i32(0x437BAC) = 1;
                    return ret(v3);
                }
            } else {
                if (self == 3) {
                    int32_t v72 = call(f_00331BF0, 0x113328);
                    int32_t v76 = call(f_00211160, 0x113330);
                    call(f_003A7068, 0x113344, frame.sp, 0x3ED918 /* "%sstate\\%s.ste" */, v72, v76);
                    call(f_0012E6D0, 0x11334C);
                    call(f_002116A8, 0x113354, frame.sp);
                    v3 = call(f_0012E6E0, 0x11335C);
                    return ret(v3);
                }
                if (self == 4) {
                    call(f_0012E6D0, 0x113304);
                    call(f_002A22A0, 0x11330C);
                    v3 = call(f_0012E6E0, 0x113314);
                    return ret(v3);
                }
                if (self == 6) {
                    v3 = 0x430000;
                    if (call(f_002CE178, 0x113450) != 0) {
                        v3 = 0x430000;
                        if (call(f_00176798, 0x113460) != 0) {
                            v3 = call(f_002CE1E8, 0x113470);
                            return ret(v3);
                        }
                    }
                    i32(v3 + 0x7BB8) = 0;
                    return ret(v3);
                }
                if (self == 7) {
                    v3 = call(f_002CE1E0, 0x113488);
                    return ret(v3);
                }
                if (self == 8) {
                    v3 = 0x430000;
                    if (i32(0x437BB0) != 0) return ret(v3);
                    v3 = call(f_002CE180, 0x113390);
                    if (v3 != 0) return ret(v3);
                    call(f_001766F8, 0x1133A0);
                    v3 = call(f_002393A8, 0x1133A8);
                    return ret(v3);
                }
                if (self == 9) {
                    call(f_00386C90, 0x113498);
                    v3 = 0x430000;
                    if (i32(0x437BB0) != 0) return ret(v3);
                    v3 = call(f_002CE180, 0x1134B0);
                    if (v3 != 0) return ret(v3);
                    call(f_001766F8, 0x1134C0);
                    v3 = call(f_002393A8, 0x1134C8);
                    return ret(v3);
                }
                if (call(f_00112F68, 0x1133B8) != 0) {
                    call(f_0012ED60, 0x1133C8, 0);
                    v3 = call(f_00113C78, 0x1133D0);
                    return ret(v3);
                }
            }
            v3 = call(f_00113800, 0x113430);
            if (v3 != 0) v3 = call(f_00116558, 0x113440, v3);
        }
    }
    return ret(v3);
}
DECOMP_PORT(001132C8, 0)

static void decomp_001134E0(void) {
    Frame frame(0x140);
    int32_t v6 = i32(0x437BA4);
    if (v6 != 2) {
        int32_t v14 = 0;
        int32_t v15 = call(f_00116AC8, 0x113520);
        int32_t v19 = i32(0x437BA4);
        if (v15 == 0) {
            int32_t i = 0;
            for (;;) {
                int32_t v25 = i < call(f_0013D460, 0x1135A4);
                v19 = i32(0x437BA4);
                if (v25 == 0) break;
                int32_t v28 = call(f_0013D3C8, 0x113540, i);
                if (call(f_003353E8, 0x113550, frame.sp, v28) != 0 && call(f_003A5CA8, 0x113568, frame.sp + 0x20, 1, 8) != 0) {
                    v14 = 1;
                    int32_t v47 = call(f_003A5CA8, 0x113580, frame.sp + 0x20, 1, 8);
                    call(f_00331E48, 0x113598, 0x3ED958 /* "intro cancelled by button %d / c: %d" */, (v47 - 0x20 - frame.sp) >> 2, v28);
                }
                ++i;
            }
        }
        int32_t v59 = i32(0x437BA4);
        if (v19 != 2) {
            int32_t v60 = call(f_00211410, 0x1135C4);
            v59 = i32(0x437BA4);
            if (f32(v60 + 0x18) < 8.0f) {
                if ((call(f_001767A8, 0x1135EC) & 0x4000) == 0) i32(0x437BA4) = 2;
                v59 = i32(0x437BA4);
            }
        }
        v6 = 1;
        if (v59 == 0) {
            if (v14 == 0) {
                v6 = 1;
                i32(0x437BA4) = 1;
            }
        } else if (v59 == v6) {
            v6 = 2;
            if (v14 != 0) {
                i32(0x437BA4) = v6;
                if (call(f_002CE180, 0x113638) != 0) {
                    v6 = call(f_002CE178, 0x113680);
                    if (v6 != 0) {
                        call(f_00176798, 0x113690);
                        v6 = call(f_002CE1D8, 0x113698);
                    }
                } else {
                    int32_t v76 = call(f_00176768, 0x113648);
                    if (i32(v76 + 0x14) != 0x127) {
                        v6 = call(f_00175648, 0x113670, 2, 0);
                    } else {
                        v6 = call(f_00175890, 0x113660);
                    }
                }
            }
        }
    }
    return ret(v6);
}
DECOMP_PORT(001134E0, kDiffNoResult)

static void decomp_001136C0(void) {
    Frame frame(0x60);
    int32_t v13;
    int32_t v4 = 0;
    for (;;) {
        v13 = v4 < call(f_00211378, 0x1137D4);
        if (v13 == 0) return ret(v13);
        i32(frame.sp) = 0;
        i32(frame.sp + 4) = 0;
        int32_t v23 = call(f_00211258, 0x1136FC, v4, frame.sp, frame.sp + 4);
        int32_t v26 = i32(frame.sp);
        if (v23 != 0) {
            if (v26 == 0) {
                int32_t v57 = call(f_00211230, 0x113768, v4);
                int32_t v61 = call(f_00213238, 0x113770, v57);
                if (i32(v61 + 0x5C) != 3) {
                    if (i32(v4 * 0x1C + 0x3C4118) != 0x20) {
                        ++v4;
                        continue;
                    }
                    call(f_001151B0, 0x1137B4, v4, 0, v4 * 0x1C + 0x3C411C);
                    ++v4;
                    continue;
                }
            } else {
                int32_t v28 = i32(frame.sp + 4);
                if (v26 == 3) {
                    int32_t v30 = call(f_00211230, 0x11371C, v4);
                    int32_t v34 = call(f_00213238, 0x113724, v30);
                    if (i32(v34 + 0x5C) == v26) {
                        ++v4;
                        continue;
                    }
                    int32_t v42 = v4;
                    if (call(f_002114F8, 0x113738, v4) == 0) {
                        call(f_002114E0, 0x113758, v42, 3);
                        ++v4;
                        continue;
                    }
                    call(f_002114E0, 0x113748, v42, 0);
                    ++v4;
                    continue;
                }
                call(f_00106868, 0x1137C8, v4, v26, v28);
            }
        }
        ++v4;
    }
}
DECOMP_PORT(001136C0, kDiffNoResult)

static void decomp_00113800(void) {
    Frame frame(0xF0);
    int32_t v22;
    int32_t v25;
    if (call(f_002CE180, 0x113818) == 0) {
        if (call(f_00176798, 0x1138A0) != 1 && (call(f_0036A330, 0x1138B4) == 0 || call(f_001F0D78, 0x1138C4) == 0)) {
            if (call(f_0036A330, 0x1138E8) == 0) {
                v25 = 0x3C3E48;
            } else {
                v25 = 0x3C3E98;
            }
        } else {
            v25 = 0x3C3EE8;
        }
    } else {
        int32_t mode_state = call(f_00176798, 0x113828);
        if (call(f_002CE178, 0x113830) == 0) {
            if (mode_state != 0) {
                v25 = 0x3C4078;
            } else {
                v25 = 0x3C4028;
            }
        } else {
            int32_t v16 = call(f_00210F98, 0x113840);
            if (v16 != 1) {
                v22 = 0;
                return ret(v22);
            }
            if (mode_state == 0) {
                v25 = 0x3C3F88;
            } else {
                v22 = 0;
                if (mode_state != v16) return ret(v22);
                v25 = 0x3C3FD8;
            }
        }
    }
    v22 = v25;
    return ret(v22);
}
DECOMP_PORT(00113800, 0)

static void decomp_00113918(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = self & 0xFFFF;
    int32_t v10 = call(f_0013D3E0, 0x113938, b);
    if (v10 >= 0) {
        if (call(f_00116AC8, 0x113948) != 0) return tail(frame, f_001163C8, v7 != 0x12D ? v7 : 0x1B);
        int32_t v34 = i32(0x3C3CE8) * 0x18;
        if (i32(v34 + 0x3C3D08) != 0) {
            v10 = call_at(i32(v34 + 0x3C3D08), 0x1139A0, v7, 0x18, 0x3C3CF8);
            if (v10 != 0) return ret(v10);
        }
        v10 = v7 < 0x59;
        if (v7 != 0x58) {
            if (v10 == 0) {
                v10 = v7 < 0x7F;
                if (v7 == 0x7E) return ret(v10);
                if (v10 == 0) {
                    v10 = v7 < 0x123;
                    if (v7 == 0x122) return ret(v10);
                    int32_t v88 = v10 == 0;
                    v10 = 0x121;
                    if (v88 != 0) {
                        if (v7 == 0x124) {
                            v10 = call(f_00211230, 0x113AD0, -1);
                            if (v10 == -1) return ret(v10);
                            int32_t v101 = call(f_00211230, 0x113AE4, -1);
                            v10 = call(f_0020F798, 0x113AF0, v101);
                            return ret(v10);
                        }
                        v10 = i32(0x3C4118);
                    } else {
                        if (v7 == v10) return ret(v10);
                        v10 = i32(0x3C4118);
                    }
                } else {
                    v10 = 0x60;
                    if (v7 == 0x5C) {
                        v10 = call(f_001766E8, 0x113A80);
                        if (v10 != 0) return ret(v10);
                        v10 = call(f_00331E48, 0x113A94, 0x3ED980 /* "physics must be paused to start dma test." */);
                        return ret(v10);
                    }
                    if (v7 == v10) return ret(v10);
                    v10 = i32(0x3C4118);
                }
            } else {
                v10 = v7 < 0x32;
                if (v7 == 0x31) return ret(v10);
                if (v10 == 0) {
                    v10 = v7 < 0x43;
                    if (v7 == 0x43) return ret(v10);
                    if (v10 == 0 && v7 < 0x55) {
                        v10 = i32(0x3C4118);
                        if (v7 >= 0x53) return ret(v10);
                    } else {
                        v10 = i32(0x3C4118);
                    }
                } else {
                    v10 = 0x1B;
                    if (v7 == 0x10) return ret(v10);
                    if (v7 == v10) {
                        v10 = call(f_00113800, 0x113AA4);
                        int32_t v56 = v10;
                        if (v56 == 0) return ret(v10);
                        call(f_00335288, 0x113AB8, b);
                        v10 = call(f_00116558, 0x113AC0, v56);
                        return ret(v10);
                    }
                    v10 = i32(0x3C4118);
                }
            }
            v10 ^= 0x20;
            if (v10 == 0) v10 = call(f_00115AA8, 0x113B14, v7, 0x3C411C);
        }
    }
    return ret(v10);
}
DECOMP_PORT(00113918, kDiffNoResult)

static void decomp_00113B28(void) {
    Frame frame(0x20);
    int32_t v22;
    if (call(f_002B7610, 0x113B38) != 0) {
        call(f_00335198, 0x113B48);
        if (call(f_0033C4E8, 0x113B50) == 0) {
            int32_t v15 = call(f_00337718, 0x113B60);
            v22 = v15 - i32(0x437BC0);
            if (i32(0x3C3CF0) >= v22) return ret(v22);
        }
        return tail(frame, f_00175890);
    }
    if (call(f_00116AC8, 0x113B94) == 0) {
        if (call(f_001766E8, 0x113BB4) != 0) call(f_00335148, 0x113BC4);
        call(f_00335288, 0x113BCC, -1);
        call(f_00333630, 0x113BD4);
    } else {
        call(f_00335198, 0x113BA4);
    }
    if (call(f_00116AC8, 0x113BDC) == 0 && (call(f_001767A8, 0x113BEC) & 0x4000) == 0) call(f_001136C0, 0x113C00);
    if (((call(f_001767A8, 0x113C08) >> 8) & 1) != 0 || (call(f_001767A8, 0x113C20) & 0x4000) != 0) call(f_001134E0, 0x113C34);
    v22 = call(f_0033C4E8, 0x113C3C);
    if (v22 != 0) {
        int32_t v79 = call(f_0033C4F8, 0x113C4C);
        int32_t v83 = call(f_0033C2C8, 0x113C54);
        return tail(frame, f_00113918, v79, v83);
    }
    return ret(v22);
}
DECOMP_PORT(00113B28, kDiffNoResult)

static void decomp_00113C78(void) {
    Frame frame(0x20);
    call(f_002040F8, 0x113C8C);
    call(f_00200C68, 0x113C94);
    int32_t mode_state = call(f_00176798, 0x113C9C);
    if (call(f_002CE180, 0x113CA4) != 0) {
        call(f_002CE1D8, 0x113CF0);
        i32(0x437BA4) = 2;
    } else {
        if (call(f_001741C0, 0x113CB4) == 0 && mode_state == 2) {
            call(f_00175648, 0x113CCC, 0x102, 0);
        } else {
            call(f_00175600, 0x113CDC);
        }
        i32(0x437BA4) = 0;
    }
    return tail(frame, f_00112F60);
}
DECOMP_PORT(00113C78, 0)

static void decomp_00113D10(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00116AC8, 0x113D20);
    if (v3 == 0) {
        v3 = call(f_002B7610, 0x113D30);
        if (v3 == 0) {
            int32_t v11 = call(f_00337718, 0x113D40);
            v3 = v11 - i32(0x437BC0) < 0x1F5;
            if (v3 == 0) {
                int32_t v18 = call(f_00116A18, 0x113D60);
                v3 = -1;
                if (v18 != -1) return tail(frame, f_0033C168, ((v18 * 0x1000) | 0x1B) & 0xF01B);
            }
        }
    }
    return ret(v3);
}
DECOMP_PORT(00113D10, kDiffNoResult)

static void decomp_00113D90(void) {
    Frame frame(0x50);
    int32_t v74;
    if (call(f_002B7610, 0x113DAC) != 0) return tail(frame, f_001D41B0, 9, 0, 0);
    int32_t v26 = i32(0x3C4118);
    if (v26 != 0x20) {
        call(f_001D41B0, 0x113E1C, v26, 0, i32(0x437BC8));
        i32(0x3C4118) = 0x20;
    } else {
        call(f_001D41B0, 0x113E08, i32(0x3C411C), 0, i32(0x437BC8));
        i32(0x3C4118) = 0x20;
    }
    int32_t v40 = i32(0x3C4134);
    if (v40 != 0x20) {
        call(f_001D41B0, 0x113E54, v40, 1, i32(0x437BC8));
        i32(0x3C4134) = 0x20;
    } else {
        call(f_001D41B0, 0x113E40, i32(0x3C4138), 1, i32(0x437BC8));
        i32(0x3C4134) = 0x20;
    }
    int32_t v54 = i32(0x3C4150);
    if (v54 != 0x20) {
        call(f_001D41B0, 0x113E8C, v54, 2, i32(0x437BC8));
        i32(0x3C4150) = 0x20;
    } else {
        call(f_001D41B0, 0x113E78, i32(0x3C4154), 2, i32(0x437BC8));
        i32(0x3C4150) = 0x20;
    }
    int32_t v68 = i32(0x3C416C);
    if (v68 != 0x20) {
        v74 = call(f_001D41B0, 0x113EC4, v68, 3, i32(0x437BC8));
        i32(0x3C416C) = 0x20;
    } else {
        v74 = call(f_001D41B0, 0x113EB0, i32(0x3C4170), 3, i32(0x437BC8));
        i32(0x3C416C) = 0x20;
    }
    i32(0x437BC8) = 0;
    return ret(v74);
}
DECOMP_PORT(00113D90, kDiffNoResult)

static void decomp_00113EE8(void) {
    Frame frame(0x50);
    call(f_0020F168, 0x113F1C, kKeep, i32(i32(0x3C3CE8) * 0x18 + 0x3C3D04));
    if (i32(0x3C3CE8) != 0) {
        if (call(f_00116AC8, 0x113F30) != 0) {
            call(f_00297A88, 0x113F40, frame.sp);
            call(f_0034D7D0, 0x113F48, frame.sp);
            call(f_0034E530, 0x113F6C, Num(1.0f), Num(1000.0f), Num(1.4398968f));
            call(f_0034DFE0, 0x113F74, 4);
            call(f_00115E80, 0x113F7C);
        }
        call(f_0011D298, 0x113F84);
    }
    call(f_0034E8D0, 0x113F8C, 0);
    int32_t v58 = 0x430000;
    if (call(f_00210FB8, 0x113F94) == 0) {
        i32(v58 + 0x7BA0) = 0;
    } else if (i32(v58 + 0x7BA0) == 0) {
        call(f_0034E120, 0x113FB0);
        int32_t v65 = call(f_00210FB8, 0x113FB8);
        call(f_0034E198, 0x113FD4, 0, 0, view::screen_width(), view::screen_height(), v65 << 0x18);
        v58 = call(f_0034F670, 0x113FDC);
    }
    return ret(v58);
}
DECOMP_PORT(00113EE8, kDiffNoResult)

// SessionDrawFrame
static void decomp_00113FF8(void) {
    Frame frame(0x10);
    call(f_0034D5C0, 0x114008);
    call(f_00113EE8, 0x114010);
    return tail(frame, f_0034FC78);
}
DECOMP_PORT_INSIDE(00113FF8, kDiffNoResult)

static void decomp_00114020(void) {
    Frame frame(0x70);
    int32_t v111;
    i32(0x437BC0) = call(f_00337718, 0x114044);
    i32(0x437BA4) = 0;
    i32(0x437BB8) = 1;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = call(f_00337718, 0x114064);
    i32(frame.sp + 8) = 0;
    call(f_001766F8, 0x114070);
    int32_t v24 = i32(0x437BB8);
    for (;;) {
        if (v24 == 0 || call(f_0032EDA0, 0x114164) != 0) break;
        if (call(f_00210F98, 0x114174) == 3) {
            call(f_00331E48, 0x114188, 0x3EDA68 /* "game_loop: The Race is over" */);
            break;
        }
        call(f_003697B0, 0x114080);
        int32_t v42 = call(f_00210FB8, 0x114088);
        int32_t v46 = i32(frame.sp + 8);
        if (v42 == 0) {
            call(f_00113B28, 0x114098);
            v46 = i32(frame.sp + 8);
        }
        i32(frame.sp + 8) = v46 + 1;
        call(f_00113D10, 0x1140A8);
        if (call(f_002E2B60, 0x1140B0) == 0) call(f_00113D90, 0x1140C0);
        call(f_0020EEC0, 0x1140C8);
        call(f_00138E68, 0x1140D0);
        call(f_00115D40, 0x1140D8);
        call(f_00113FF8, 0x1140E0);
        call(f_00175A68, 0x1140E8);
        int32_t v82 = call(f_00116AC8, 0x1140F0) ^ 1;
        call(f_0012ED70, 0x114100, 0, v82);
        call(f_0012ED70, 0x11410C, 1, v82);
        call(f_00106928, 0x114114);
        call(f_0011D2B8, 0x11411C);
        call(f_002CE148, 0x114124);
        call(f_0033EC78, 0x11412C);
        v111 = i32(i32(0x3C3CE8) * 0x18 + 0x3C3CF8);
        if (v111 != 0) call_at(v111, 0x114150);
        v24 = i32(0x437BB8);
    }
    call(f_0012ED70, 0x114198, 0, 1);
    call(f_0012ED70, 0x1141A4, 1, 1);
    if (i32(0x437BA0) == 0) {
        i32(0x437BB8) = 0;
    } else {
        call(f_0033ECB0, 0x1141B8, 1);
        i32(0x437BA0) = 0;
        i32(0x437BB8) = 0;
    }
    call(f_00335288, 0x1141C8, -1);
    return ret(call(f_00115C08, 0x1141D4, frame.sp, 2));
}
DECOMP_PORT(00114020, kDiffNoResult)

static void decomp_001141F8(void) {
    Frame frame(0x680);
    int32_t v58;
    int32_t v54;
    int32_t v59;
    call(f_003A5FD0, 0x114224, frame.sp, 0, 0x620);
    if (call(f_001D9B60, 0x11422C, frame.sp) == 0) {
        i32(frame.sp + 4) = call(f_0013D460, 0x11423C);
        int32_t v26 = call(f_00213260, 0x114248);
        i8(frame.sp + 8) = 0;
        i32(frame.sp) = v26;
        int32_t v29 = 0;
        if (i32(setup_fix(i32(0x437BC4) + 0x960)) > 0) {
            for (;;) {
                int32_t i = 0;
                if (v26 <= 0) {
                    v54 = i32(0x437BC4);
                    ++v29;
                } else {
                    int32_t v31 = v29 + 1;
                    for (;;) {
                        int32_t v33 = call(f_00213238, 0x114280, i);
                        int32_t v46 = i32(frame.sp);
                        if (i32(v33 + 0x11C) == i32(i32(0x437BC4) + i * 0x78 + 0x68)) {
                            i32(v29 * 0xC + frame.sp + 0x10) = i32(v33 + 0x10);
                            v46 = i32(frame.sp);
                        }
                        ++i;
                        v26 = v46;
                        v54 = i32(0x437BC4);
                        if (i >= v26) {
                            v29 = v31;
                            break;
                        }
                    }
                }
                v58 = i32(0x437BC4);
                if (v29 >= i32(setup_fix(v54 + 0x960))) {
                    v59 = frame.sp;
                    return ret(call(f_00120740, 0x11430C, v59, v58, 0));
                }
            }
        }
    }
    v58 = i32(0x437BC4);
    v59 = frame.sp;
    return ret(call(f_00120740, 0x11430C, v59, v58, 0));
}
DECOMP_PORT(001141F8, kDiffNoResult)

static void decomp_00114330(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00112F18, 0x114344);
    return tail(frame, f_001132C8, self);
}
DECOMP_PORT_INSIDE(00114330, 0)

static void decomp_001147C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    if (call(f_001F0D68, 0x1147DC) == 0) {
        call(f_00175648, 0x1147FC, 0x1102, self);
    } else {
        call(f_00175648, 0x1147EC, 0x5200, self);
    }
    int32_t v18 = call(f_002DE1F8, 0x114808);
    if (v18 != 0) {
        v18 = call(f_002E2D28, 0x114818);
        if (v18 == 0) {
            int32_t v25 = call(f_00176768, 0x114828);
            v18 = 0x127;
            if (i32(v25 + 0x14) != 0x127) {
                call(f_0033ECB0, 0x114840, 1);
                v18 = 1;
                i32(0x437BA0) = 1;
            }
        }
    }
    return ret(v18);
}
DECOMP_PORT(001147C8, kDiffNoResult)

static void decomp_00114CE0(void) {
    const int32_t self = arg(0);
    return tail(f_00114860, self);
}
DECOMP_PORT(00114CE0, 0)

static void decomp_00114CE8(void) {
    Frame frame(0x3D80);
    const SetupOwner setup(frame.sp);
    const int32_t self = arg(0);
    int32_t v129;
    int32_t v13;
    int32_t v15;
    int32_t v16;
    int32_t v19;
    uint64_t v21;
    uint64_t v22;
    uint64_t v23;
    uint64_t v26;
    uint64_t v27;
    uint64_t v28;
    uint64_t v30;
    uint64_t v31;
    int32_t v34;
    int32_t v40;
    int32_t v43;
    int32_t v44;
    int32_t v45;
    int32_t v46;
    uint64_t v52;
    uint64_t v53;
    uint64_t v54;
    uint64_t v57;
    uint64_t v58;
    uint64_t v59;
    uint64_t v61;
    uint64_t v62;
    int32_t v65;
    int32_t i;
    int32_t v72;
    int32_t v75;
    int32_t v77;
    int32_t v78;
    uint64_t v83;
    uint64_t v84;
    uint64_t v85;
    uint64_t v88;
    uint64_t v89;
    uint64_t v90;
    uint64_t v92;
    uint64_t v93;
    int32_t v97;
    int32_t v98;
    uint64_t v104;
    uint64_t v105;
    uint64_t v106;
    uint64_t v108;
    uint64_t v109;
    uint64_t v110;
    uint64_t v112;
    uint64_t v113;
    int32_t v119;
    int32_t v123;
    call(f_00331E48, 0x114D0C, 0x3EDB58 /* "Testing..." */);
    v13 = frame.sp;
    v15 = self;
    if ((self & 7) == 0) {
        v16 = i32(setup_fix(self + 0x98C));
        v19 = frame.sp + 0x3C80;
        for (;;) {
            v26 = u64(v15 + 8);
            v27 = u64(v15 + 0x10);
            v28 = u64(v15 + 0x18);
            u64(v13) = u64(v15);
            u64(v13 + 8) = v26;
            u64(v13 + 0x10) = v27;
            u64(v13 + 0x18) = v28;
            v15 += 0x20;
            v13 += 0x20;
            if (v15 == setup_fix(self + 0x9C0)) break;
        }
    } else {
        v16 = i32(setup_fix(self + 0x98C));
        v19 = frame.sp + 0x3C80;
        for (;;) {
            v21 = u64(v15 + 8);
            v22 = u64(v15 + 0x10);
            v23 = u64(v15 + 0x18);
            u64(v13) = u64(v15);
            u64(v13 + 8) = v21;
            u64(v13 + 0x10) = v22;
            u64(v13 + 0x18) = v23;
            v15 += 0x20;
            v13 += 0x20;
            if (v15 == setup_fix(self + 0x9C0)) break;
        }
    }
    v30 = u64(v15 + 8);
    v31 = u64(v15 + 0x10);
    u64(v13) = u64(v15);
    u64(v13 + 8) = v30;
    u64(v13 + 0x10) = v31;
    v34 = 0;
    i32(frame.sp + 0x3C50) = 0xC8;
    i32(frame.sp + 0x3C2C) = 1;
    i32(frame.sp + 0x3C48) = 0;
    if (v16 > 0) {
        for (;;) {
            v40 = v34 * 0x78;
            v43 = v34 + 1;
            if (i32(self + v40 + 0x2C) == 0x50) {
                v44 = v40 + self;
                v45 = frame.sp + 0x2C;
                v46 = v44 + 0x2C;
                v43 = v34 + 1;
                if (((v46 | v45) & 7) == 0) {
                    for (;;) {
                        v57 = u64(v46 + 8);
                        v58 = u64(v46 + 0x10);
                        v59 = u64(v46 + 0x18);
                        u64(v45) = u64(v46);
                        u64(v45 + 8) = v57;
                        u64(v45 + 0x10) = v58;
                        u64(v45 + 0x18) = v59;
                        v46 += 0x20;
                        v45 += 0x20;
                        if (v46 == v44 + 0x8C) break;
                    }
                } else {
                    for (;;) {
                        v52 = u64(v46 + 8);
                        v53 = u64(v46 + 0x10);
                        v54 = u64(v46 + 0x18);
                        u64(v45) = u64(v46);
                        u64(v45 + 8) = v52;
                        u64(v45 + 0x10) = v53;
                        u64(v45 + 0x18) = v54;
                        v46 += 0x20;
                        v45 += 0x20;
                        if (v46 == v44 + 0x8C) break;
                    }
                }
                v61 = u64(v46 + 8);
                v62 = u64(v46 + 0x10);
                u64(v45) = u64(v46);
                u64(v45 + 8) = v61;
                u64(v45 + 0x10) = v62;
            }
            v34 = v43;
            if (v34 >= v16) break;
        }
    }
    v65 = v19;
    if (i32(frame.sp + 0x3C54) != 0) {
        i32(frame.sp + 0x3C48) = 0;
        i = 0;
        if (v16 > 0) {
            for (;;) {
                v72 = i * 0x78;
                ++i;
                if (i32(self + v72 + 0x2C) == 0x53) {
                    v75 = v72 + self;
                    v77 = frame.sp + 0xA4;
                    v78 = v75 + 0x2C;
                    i32(frame.sp + 0x3C2C) = 2;
                    if (((v78 | v77) & 7) == 0) {
                        for (;;) {
                            v88 = u64(v78 + 8);
                            v89 = u64(v78 + 0x10);
                            v90 = u64(v78 + 0x18);
                            u64(v77) = u64(v78);
                            u64(v77 + 8) = v88;
                            u64(v77 + 0x10) = v89;
                            u64(v77 + 0x18) = v90;
                            v78 += 0x20;
                            v77 += 0x20;
                            if (v78 == v75 + 0x8C) break;
                        }
                    } else {
                        for (;;) {
                            v83 = u64(v78 + 8);
                            v84 = u64(v78 + 0x10);
                            v85 = u64(v78 + 0x18);
                            u64(v77) = u64(v78);
                            u64(v77 + 8) = v83;
                            u64(v77 + 0x10) = v84;
                            u64(v77 + 0x18) = v85;
                            v78 += 0x20;
                            v77 += 0x20;
                            if (v78 == v75 + 0x8C) break;
                        }
                    }
                    v92 = u64(v78 + 8);
                    v93 = u64(v78 + 0x10);
                    u64(v77) = u64(v78);
                    u64(v77 + 8) = v92;
                    u64(v77 + 0x10) = v93;
                    break;
                }
                if (i >= v16) break;
            }
        }
        v97 = frame.sp + 0xA4;
        if (i32(frame.sp + 0x3C2C) < 2) {
            v98 = self + 0x2C;
            if (((v98 | v97) & 7) == 0) {
                for (;;) {
                    v108 = u64(v98 + 8);
                    v109 = u64(v98 + 0x10);
                    v110 = u64(v98 + 0x18);
                    u64(v97) = u64(v98);
                    u64(v97 + 8) = v108;
                    u64(v97 + 0x10) = v109;
                    u64(v97 + 0x18) = v110;
                    v98 += 0x20;
                    v97 += 0x20;
                    if (v98 == self + 0x8C) break;
                }
            } else {
                for (;;) {
                    v104 = u64(v98 + 8);
                    v105 = u64(v98 + 0x10);
                    v106 = u64(v98 + 0x18);
                    u64(v97) = u64(v98);
                    u64(v97 + 8) = v104;
                    u64(v97 + 0x10) = v105;
                    u64(v97 + 0x18) = v106;
                    v98 += 0x20;
                    v97 += 0x20;
                    if (v98 == self + 0x8C) break;
                }
            }
            v112 = u64(v98 + 8);
            v113 = u64(v98 + 0x10);
            u64(v97) = u64(v98);
            u64(v97 + 8) = v112;
            u64(v97 + 0x10) = v113;
            i32(frame.sp + 0xA4) = 0x53;
            i32(frame.sp + 0x3C2C) = 2;
        }
        v65 = v19;
    }
    v119 = call(f_003353E8, 0x115168, v65, 0);
    v123 = i32(frame.sp + 0x3CB8);
    if (v119 != 0) {
        if (v123 != 0 && i32(frame.sp + 0x3CBC) != 0) {
            i32(0x437BA8) = 0;
            goto L115188;
        }
    }
    i32(0x437BA8) = 1;
L115188:
    v129 = call(f_00114860, 0x115194, frame.sp);
    i32(0x437BA8) = 0;
    return ret(v129);
}
DECOMP_PORT(00114CE8, kDiffNoResult)

static void decomp_001151B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t n;
    int32_t j;
    int32_t v66;
    int32_t v131;
    int32_t v71;
    int32_t v77;
    int32_t v79;
    int32_t v80;
    int32_t k;
    int32_t v87;
    int32_t v25;
    int32_t v90;
    int32_t v27;
    int32_t i;
    int32_t v41;
    int32_t v105;
    int32_t m;
    int32_t v110;
    int32_t v115;
    int32_t v52;
    int32_t v126;
    int32_t v62;
    if (b == 0x374) {
        i32(c) = 3;
    } else {
        if ((uint32_t)b >= (uint32_t)0x375) {
            if (b == 0x378) {
                i32(c) = 8;
            } else if ((uint32_t)b >= (uint32_t)0x379) {
                if (b == 0x37A) {
                    i32(c) = 9;
                } else {
                    v115 = 1;
                    if ((uint32_t)b < (uint32_t)0x37A) return ret(v115);
                    if (b != 0x37B) {
                        v115 = 0;
                        if (b != 0x97B) return ret(v115);
                    }
                }
            } else if (b == 0x376) {
                i32(c) = 6;
            } else if ((uint32_t)b >= (uint32_t)0x377) {
                i32(c) = 7;
            } else {
                i32(c) = 5;
            }
        } else {
            if (b == 0x172) {
                v77 = 0x3EDC00;
                v79 = 3;
                v126 = i32(c);
                v27 = self * 0x1C + 0x3C4120;
                if (v126 == i32(0x3EDC00)) goto L115490;
                n = 1;
                for (;;) {
                    v131 = n * 4;
                    if (n >= 3) goto L1154F8;
                    if (v126 == i32(v131 + v77)) {
                        v90 = n + 1;
                        break;
                    }
                    ++n;
                }
            } else {
                if ((uint32_t)b >= (uint32_t)0x173) {
                    if (b == 0x17A) {
                        i32(c) = 9;
                        i32(0x437BC8) = 1;
                        goto L11555C;
                    }
                    if ((uint32_t)b >= (uint32_t)0x17B) {
                        v115 = 0;
                        if (b == 0x17B) goto L11555C;
                        return ret(v115);
                    }
                    if (b != 0x173) return ret(0);
                    v77 = 0x3EDC20;
                    v79 = 3;
                    v105 = i32(c);
                    v27 = self * 0x1C + 0x3C412C;
                    if (v105 == i32(0x3EDC20)) goto L115490;
                    m = 1;
                    for (;;) {
                        v110 = m * 4;
                        if (m >= 3) goto L1154F8;
                        if (v105 == i32(v110 + v77)) {
                            v90 = m + 1;
                            break;
                        }
                        ++m;
                    }
                } else {
                    if (b != 0x170) {
                        if ((uint32_t)b >= (uint32_t)0x171) {
                            v62 = i32(c);
                            v27 = self * 0x1C + 0x3C4128;
                            if (v62 != i32(0x3EDC18)) {
                                j = 1;
                                for (;;) {
                                    v66 = j * 4;
                                    if (j > 0) {
                                        v71 = i32(0x3EDC18);
                                        goto L1154FC;
                                    }
                                    if (v62 == i32(v66 + 0x3EDC18)) {
                                        i32(v27) = i32(0x3EDC18);
                                        break;
                                    }
                                    ++j;
                                }
                            } else {
                                i32(v27) = v62;
                            }
                            v52 = i32(v27);
                            goto L115504;
                        }
                        if (b != 0) return ret(0);
                        v25 = i32(c);
                        v27 = self * 0x1C + 0x3C4130;
                        if (v25 != i32(0x3EDC30)) {
                            i = 1;
                            for (;;) {
                                v41 = i * 4;
                                if (i >= 5) {
                                    i32(v27) = 5;
                                    goto L115500;
                                }
                                if (v25 == i32(v41 + 0x3EDC30)) {
                                    i32(v27) = i32(modulo(i + 1, 5) * 4 + 0x3EDC30);
                                    break;
                                }
                                ++i;
                            }
                        } else {
                            i32(v27) = i32(modulo(1, 5) * 4 + 0x3EDC30);
                        }
                        v52 = i32(v27);
                        goto L115504;
                    }
                    v77 = 0x3EDC10;
                    v79 = 2;
                    v80 = i32(c);
                    v27 = self * 0x1C + 0x3C4124;
                    if (v80 == i32(0x3EDC10)) goto L115490;
                    k = 1;
                    for (;;) {
                        v87 = k * 4;
                        if (k >= 2) goto L1154F8;
                        if (v80 == i32(v87 + v77)) {
                            v90 = k + 1;
                            break;
                        }
                        ++k;
                    }
                }
            }
            i32(v27) = i32(modulo(v90, v79) * 4 + v77);
            goto L7;
L1154F8:
            v71 = i32(v77);
L1154FC:
            i32(v27) = v71;
L115500:
            v52 = i32(v27);
            goto L115504;
L115490:
            i32(v27) = i32(modulo(1, v79) * 4 + v77);
L7:
            v52 = i32(v27);
L115504:
            i32(c) = v52;
        }
    }
L11555C:
    v115 = 1;
    return ret(v115);
}
DECOMP_PORT_INSIDE(001151B0, 0)

static void decomp_00115568(void) {
    return tail(f_00114330, 2);
}
DECOMP_PORT(00115568, 0)

static void decomp_00115570(void) {
    return tail(f_00114330, 0);
}
DECOMP_PORT(00115570, 0)

static void decomp_00115578(void) {
    Frame frame(0x10);
    call(f_001141F8, 0x115588);
    if (call(f_001DA0B0, 0x115590) == 0) return tail(frame, f_00175648, 0x102, 0);
    return tail(frame, f_00175648, 0, 0);
}
DECOMP_PORT(00115578, kDiffNoResult)

static void decomp_001155B8(void) {
    return tail(f_00175648, 0x102, 0);
}
DECOMP_PORT(001155B8, kDiffNoResult)

static void decomp_001155C8(void) {
    Frame frame(0xA0);
    int32_t v80;
    int32_t v8 = 0;
    call(f_0033C4D0, 0x1155F8);
    for (;;) {
        call(f_0033C4D8, 0x115610);
        call(f_0033C4D8, 0x11561C);
        v8 += 3;
        call(f_0033C4D8, 0x11562C);
        if ((uint32_t)v8 >= (uint32_t)0x21) {
            int32_t v37 = i32(0x3C3CE8);
            int32_t v49 = i8(0x3EDB69);
            i8(frame.sp) = i8(0x3EDB68);
            i8(frame.sp + 1) = v49;
            int32_t v50 = v37 * 0x18 + 0x3C3CF8;
            call(f_003A5FD0, 0x11567C, frame.sp + 0x10, 0, 8);
            int32_t v54 = i32(v50 + 0x14);
            if (v54 != 0) {
                int32_t v57 = 0;
                if (u8(v54) != 0xFF) {
                    int32_t v61 = v54 + v57;
                    for (;;) {
                        int32_t v64 = v57 + 1;
                        if (u8(v61) == u8(frame.sp)) i32(frame.sp + 0x10) = 1;
                        if (u8(v61) == u8(frame.sp + 1)) i32(frame.sp + 0x14) = 1;
                        call(f_0033C4D8, 0x1156D4);
                        int32_t v71 = i32(v50 + 0x14);
                        v57 = v64;
                        v61 = v71 + v57;
                        if (u8(v71 + v57) == 0xFF) break;
                    }
                }
            }
            int32_t v75 = i32(frame.sp + 0x10);
            i32(0x437BBC) = 0;
            if (v75 != 0) {
                int32_t i = 1;
                for (;;) {
                    v80 = i * 4;
                    if ((uint32_t)i >= (uint32_t)2) return ret(v80);
                    if (i32(frame.sp + v80 + 0x10) == 0) break;
                    ++i;
                }
            }
            v80 = 1;
            i32(0x437BBC) = 1;
            return ret(v80);
        }
    }
}
DECOMP_PORT(001155C8, 0)

static void decomp_00115758(void) {
    return tail(f_0033C4C8);
}
DECOMP_PORT(00115758, 0)

static void decomp_00115760(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    int32_t v18;
    int32_t v20;
    int32_t v28;
    int32_t v44;
    int32_t v49;
    int32_t v52;
    int32_t v53;
    int32_t v56;
    int32_t v72;
    int32_t v80;
    int32_t v82;
    int32_t v88;
    int32_t v101;
    int32_t v114;
    int32_t v127;
    i32(0x437BAC) = 1;
    v18 = 0x3C4118;
    v20 = 0;
    i32(frame.sp + 0x24) = 0;
    i32(frame.sp + 0x28) = 0;
    i32(frame.sp + 0x2C) = frame.sp + 0x24;
    i32(frame.sp + 0x30) = frame.sp + 0x28;
    for (;;) {
        v28 = (i32(setup_fix(self + 0x9A4)) & 0x8800) != 0 ? 5 : 4;
        i32(frame.sp + 0x20) = v28;
        if (call(f_00120C50, 0x1157EC) <= 0) {
            v49 = i32(frame.sp + 0x20);
        } else {
            call(f_003A7068, 0x115800, frame.sp, 0x3EDB10 /* "race_camera%d" */, v20);
            call(f_00137838, 0x115810, 8, frame.sp, frame.sp + 0x20);
            v44 = i32(frame.sp + 0x20);
            if ((uint32_t)v44 < (uint32_t)0xA && (uint32_t)(v44 - 4) >= (uint32_t)3) {
                i32(v18 + 4) = v44;
                goto L115840;
            }
            v49 = v28;
            i32(frame.sp + 0x20) = v28;
        }
        i32(v18 + 4) = v49;
L115840:
        i32(v18) = 0x20;
        v52 = v18 + 0x1C;
        v53 = v20 + 1;
        v56 = (i32(setup_fix(self + 0x9A4)) & 0x8800) != 0 ? 5 : 4;
        i32(frame.sp + 0x20) = v56;
        if (call(f_00120C50, 0x115868) <= 0) {
            v72 = i32(frame.sp + 0x20);
        } else {
            call(f_003A7068, 0x11587C, frame.sp, 0x3EDB10 /* "race_camera%d" */, v53);
            call(f_00137838, 0x11588C, 8, frame.sp, frame.sp + 0x20);
            v72 = i32(frame.sp + 0x20);
            if ((uint32_t)v72 < (uint32_t)0xA && (uint32_t)(v72 - 4) >= (uint32_t)3) {
                v20 += 2;
                goto L1158BC;
            }
            v72 = v56;
            i32(frame.sp + 0x20) = v56;
        }
        v20 += 2;
L1158BC:
        i32(v52 + 4) = v72;
        i32(v52) = 0x20;
        v18 += 0x38;
        if (v20 >= 4) {
            v80 = i32(frame.sp + 0x2C);
            v82 = i32(frame.sp + 0x30);
            i32(0x3C3CEC) = 1;
            call(f_00114358, 0x1158EC, self, v80, v82);
            v88 = i32(0x3C411C);
            call(f_003A7068, 0x115908, frame.sp, 0x3EDB10 /* "race_camera%d" */, 0);
            call(f_001377C0, 0x115918, 8, frame.sp, v88);
            v101 = i32(0x3C4138);
            call(f_003A7068, 0x11592C, frame.sp, 0x3EDB10 /* "race_camera%d" */, 1);
            call(f_001377C0, 0x11593C, 8, frame.sp, v101);
            v114 = i32(0x3C4154);
            call(f_003A7068, 0x115950, frame.sp, 0x3EDB10 /* "race_camera%d" */, 2);
            call(f_001377C0, 0x115960, 8, frame.sp, v114);
            v127 = i32(0x3C4170);
            call(f_003A7068, 0x115974, frame.sp, 0x3EDB10 /* "race_camera%d" */, 3);
            call(f_001377C0, 0x115984, 8, frame.sp, v127);
            i32(0x3C3CEC) = 0;
            return ret(0x3C0000);
        }
    }
}
DECOMP_PORT(00115760, kDiffNoResult)

static void decomp_001159C0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1159D4, 0x437B98);
    i32(0x437B94) = (int32_t)0xFFFF0000u;
    i32(0x437B78) = 0x7F000000;
    i32(0x437B74) = i32(0x3C3CF0);
    i32(0x437B84) = 0x7B;
    i32(0x437B80) = 0;
    i32(0x437B90) = 0;
    i32(0x437B88) = 0;
    i32(0x437B8C) = 0;
    call(f_00134708, 0x115A30, 0x437B68, 0x3EDB70 /* "EscapeMenu:Resume" */);
    call(f_00134708, 0x115A44, 0x437B58, 0x3EDB88 /* "EscapeMenu:Restart" */);
    call(f_00134708, 0x115A58, 0x437B48, 0x3EDBA0 /* "EscapeMenu:EndRace" */);
    return tail(frame, f_00134708, 0x437B38, 0x3EDBB8 /* "EscapeMenuMulti:Disconnect" */);
}
DECOMP_PORT(001159C0, 0)

static void decomp_00115A78(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 0x1C + 0x3C411C));
}
DECOMP_PORT(00115A78, 0)

static void decomp_00115A98(void) {
    i32(0x437BA0) = 1;
    return ret(1);
}
DECOMP_PORT(00115A98, kDiffNoResult)

static void decomp_00115AA8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_001151B0, 0x115AC0, 0, self & 0xFFFF, b));
}
DECOMP_PORT(00115AA8, 0)

static void decomp_00115AD0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b != -1) {
        i32(b * 0x1C + 0x3C4118) = self;
        return ret(0x3C4118);
    }
    i32(0x3C416C) = self;
    i32(0x3C4118) = self;
    i32(0x3C4134) = self;
    i32(0x3C4150) = self;
    return ret(0x3C4118);
}
DECOMP_PORT(00115AD0, 0)

static void decomp_00115B10(void) {
    Frame frame(0x10);
    if (i32(0x437BB8) != 0) {
        call(f_00106210, 0x115B2C);
        if (call(f_00116AC8, 0x115B34) != 0) call(f_001163C8, 0x115B44, 0x113);
    }
    call(f_0011F8D0, 0x115B4C);
    call(f_002393A8, 0x115B54);
    i32(0x437BB0) = 0;
    i32(0x437BA4) = 0;
    return ret(0x430000);
}
DECOMP_PORT(00115B10, kDiffNoResult)

static void decomp_00115B70(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v25;
    int32_t i = 0;
    i32(self + 4) = call(f_0013D460, 0x115B98);
    i32(self) = 0;
    int32_t v15 = i32(setup_fix(b + 0x960));
    int32_t v16 = self + 0x10;
    if (v15 > 0) {
        for (;;) {
            int32_t v18 = call(f_001B1590, 0x115BB8, i);
            if (v18 == 0) {
                v25 = i32(setup_fix(b + 0x960));
            } else {
                i32(self) = i32(self) + 1;
                i32(v16) = i16(v18 + 0xC);
                v25 = i32(setup_fix(b + 0x960));
            }
            ++i;
            v15 = i < v25;
            v16 += 0xC;
            if (v15 == 0) break;
        }
    }
    return ret(v15);
}
DECOMP_PORT(00115B70, kDiffNoResult)

static void decomp_00115C08(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13 = call(f_00337718, 0x115C30);
    int32_t v19 = b & 1;
    if (i32(self + 8) > 0) {
        int32_t v20 = i32(self + 4);
        if (v20 < v13) {
            Num r31 = to_float(v13 - v20) * 0.001f;
            uint64_t v33 = call_wide(f_003A3CC8, 0x115C7C, r31);
            call(f_00331E48, 0x115C8C, 0x3ED9E0 /* "Total frames: %d   Total time: %1.1f" */, i32(self + 8), v33);
            uint64_t v47 = call_wide(f_003A3CC8, 0x115CA4, Num(to_float(i32(self + 8)) / r31));
            uint64_t v57 = call_wide(f_003A3CC8, 0x115CC4, Num(r31 * 1000.0f / to_float(i32(self + 8))));
            call(f_00331E48, 0x115CD4, 0x3EDA08 /* "Avg FPS: %1.1f  Avg ms/f: %1.2f" */, v47, v57);
        }
        v19 = b & 1;
    }
    if (v19 == 0) return ret(v19);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00115C08, kDiffNoResult)

static void decomp_00115D20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00115D20, 0)

static void decomp_00115D28(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00115D28, kDiffNoResult)

static void decomp_00115D30(void) {
    return ret(0);
}
DECOMP_PORT(00115D30, 0)

static void decomp_00115D38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00115D38, 0)

static void decomp_00115D40(void) {
    Frame frame(0x40);
    const int32_t d = arg(3);
    int32_t v26;
    Num r49;
    int32_t v0 = 0x430000;
    int32_t v3 = i32(0x437BF8);
    if (v3 != 0) {
        if (i32(0x437C00) == 0) {
            call(f_00116910, 0x115E10, 0x437C04, i32(0x437C08), kKeep, d);
            r49 = f32(0x437C04);
        } else {
            if (abs(f32(0x437C04) - 1.0f) <= 1.1920929e-07f) {
                if (i32(0x437C10) == 0) {
                    v26 = i32(i32(0x437BFC) * 0xC + v3 + 4);
                } else {
                    v26 = i32(v3 + 0x34);
                }
                return tail(frame, f_00116600, v26, v3);
            }
            call(f_00116990, 0x115DF8, 0x437C04, i32(0x437C08), kKeep, d);
            r49 = f32(0x437C04);
        }
        Num r67 = max(0.0f, min(r49 * 4.0f - 3.0f, 1.0f));
        call(f_0023BD58, 0x115E50, i32(0x437C14), r67);
        call(f_00268590, 0x115E58, r67);
        v0 = call(f_00337718, 0x115E60);
        i32(0x437C08) = v0;
    }
    return ret(v0);
}
DECOMP_PORT(00115D40, kDiffNoResult)

static void decomp_00115E80(void) {
    Frame frame(0x1D0);
    int32_t v5;
    int32_t v265;
    int32_t v21;
    int32_t v279;
    int32_t v26;
    int32_t v30;
    Num r290;
    Num r39;
    Num r47;
    Num r308;
    Num r55;
    Num r57;
    Num r315;
    Num r63;
    Num r72;
    Num r75;
    Num r79;
    Num r86;
    int32_t v344;
    Num r89;
    int32_t v347;
    Num r95;
    int32_t v355;
    uint64_t v356;
    Num r101;
    uint64_t v357;
    uint64_t v358;
    uint64_t v359;
    uint64_t v360;
    Num r111;
    Num r124;
    int32_t v145;
    Num r153;
    Num r156;
    int32_t v161;
    Num r181;
    Num r195;
    Num r209;
    int32_t i;
    Num r215;
    int32_t v223;
    int32_t v225;
    Num r240;
    v5 = i32(0x437BF8);
    if (v5 != 0) {
        v21 = call(f_00335278, 0x115EDC);
        v26 = call(f_00337718, 0x115EE4);
        v30 = call(f_00116A18, 0x115EEC);
        if (v30 != -1) {
            v5 = 0xBB8;
            if (modulo(v26, 0xBB8) >= 0x1F5) {
                call(f_003A7068, 0x1162E0, frame.sp, 0x3EDC80 /* "Please reconnect the controller to" */);
                v344 = v30 * 0x40 + 0x437C30;
                if (v30 < 4) {
                    v347 = frame.sp;
                    if (i32(0x437D70) == 0) goto L116364;
                    v347 = frame.sp;
                    if (call(f_00335110, 0x116310) != 0) goto L116364;
                    v344 = 0x3EDCE0 /* "to controller port 1" */;
                    v355 = u16(0x3EDCD8);
                    v356 = u64(0x3EDCB0);
                    v357 = u64(0x3EDCB8);
                    v358 = u64(0x3EDCC0);
                    v359 = u64(0x3EDCC8);
                    v360 = u64(0x3EDCD0);
                    u64(frame.sp) = u64(0x3EDCA8);
                    u64(frame.sp + 8) = v356;
                    u64(frame.sp + 0x10) = v357;
                    u64(frame.sp + 0x18) = v358;
                    u64(frame.sp + 0x20) = v359;
                    u64(frame.sp + 0x28) = v360;
                    i16(frame.sp + 0x30) = v355;
                }
                v347 = frame.sp;
L116364:
                call(f_0011C7B0, 0x11636C, v347, 0xC);
                v5 = call(f_0011C7B0, 0x116378, v344, 0xC);
            }
        } else {
            r39 = call_f(f_0011DBE0, 0x115F04);
            r47 = call_f(f_0029DD80, 0x115F1C, i32(0x3C418C), 1);
            r55 = call_f(f_0029DD80, 0x115F34, i32(0x3C418C), 3);
            r57 = -1.0f;
            r63 = call_f(f_0029DD80, 0x115F4C, i32(0x3C418C), 2);
            r72 = r47 + r55 + r63 + call_f(f_0029DD80, 0x115F5C, i32(0x3C418C), 4);
            r75 = call_f(f_0011DB50, 0x115F6C);
            r79 = r39 + r72;
            r86 = r79 + (r39 - r75 - 5.0f - r79) * f32(0x437C04) - r72;
            r89 = call_f(f_0011DB60, 0x115F9C);
            r95 = call_f(f_0029DC50, 0x115FAC, i32(0x3C418C), 6);
            r101 = call_f(f_0029DC50, 0x115FBC, i32(0x3C418C), 2);
            r111 = r89 + (to_float(i32(i32(0x437BF8) + 0x30)) * r95 + r101) * 0.5f;
            call(f_0029DD80, 0x115FE8, i32(0x3C418C), 0xC);
            call(f_0029DC50, 0x115FF4, i32(0x3C418C), 0xC);
            r124 = call_f(f_0029DD80, 0x116000, i32(0x3C418C), 0);
            call(f_0011C730, 0x11601C, i32(0x3C418C), 0, Num(r86 - r124), r111, Num(0.0f), Num(0.0f));
            v145 = modulo(v26, 0x320) >= 0x191;
            call(f_0011C730, 0x11604C, i32(0x3C418C), 1, r86, r111, Num(0.0f), Num(0.0f));
            r153 = call_f(f_0029DD80, 0x116058, i32(0x3C418C), 1);
            if (v145 != 0) r57 = r86 + r153 * 0.5f;
            r156 = r86 + r153;
            v161 = 2;
            if (call(f_0013D460, 0x116070) >= 2) v161 = call(f_0013D3E0, 0x116084, v21) + 8;
            call(f_0011C730, 0x1160A8, i32(0x3C418C), v161, r156, r111, Num(0.0f), Num(0.0f));
            r181 = r156 + call_f(f_0029DD80, 0x1160B4, i32(0x3C418C), v161);
            call(f_0011C730, 0x1160D4, i32(0x3C418C), 3, r181, r111, Num(0.0f), Num(0.0f));
            r195 = call_f(f_0029DD80, 0x1160E0, i32(0x3C418C), 3);
            if (v145 == 0) r57 = r181 + r195 * 0.5f;
            call(f_0011C730, 0x116118, i32(0x3C418C), 4, Num(r181 + r195), r111, Num(0.0f), Num(0.0f));
            r209 = r111 - r101;
            i = 0;
            r215 = call_f(f_0029DD80, 0x11612C, i32(0x3C418C), 6);
            if (i32(i32(0x437BF8) + 0x30) > 0) {
                v223 = i32(0x437BFC);
                for (;;) {
                    v225 = i == v223;
                    if (v225 != 0) call(f_0011C730, 0x116178, i32(0x3C418C), 7, r86, r209, Num(0.0f), Num(0.0f));
                    r240 = call_f(f_0029DD80, 0x116188, i32(0x3C418C), 5);
                    call(f_0011C730, 0x1161A4, i32(0x3C418C), 5, Num(r86 - r240), r209, Num(0.0f), Num(0.0f));
                    call(f_0011C730, 0x1161C0, i32(0x3C418C), 6, r86, r209, Num(0.0f), Num(0.0f));
                    v265 = i32(i32(0x437BF8) + i * 0xC);
                    if (v225 == 0) {
                        v279 = -1;
                    } else {
                        v279 = (to_int(call_f(f_00297548, 0x1161E0, 1) * 255.0f) << 0x18) | 0xFFD03F;
                    }
                    ++i;
                    r290 = r209 - r95 * 0.5f;
                    r209 -= r95;
                    call(f_0011B8C8, 0x116248, v279, 0x14, v265, Num(1.4f), Num(r86 + r215 * 0.5f), r290);
                    v223 = i32(0x437BFC);
                    if (i >= i32(i32(0x437BF8) + 0x30)) break;
                }
            }
            r308 = call_f(f_0029DD80, 0x116270, i32(0x3C418C), 0xC);
            r315 = call_f(f_0029DC50, 0x116284, i32(0x3C418C), 0xC);
            v5 = call(f_0011C730, 0x1162B0, i32(0x3C418C), 0xC, Num(r57 - r308 * 0.5f), Num(r111 - 23.0f + r315 * 0.5f), Num(0.0f), Num(0.0f));
        }
    }
    return ret(v5);
}
DECOMP_PORT(00115E80, kDiffNoResult)

static void decomp_001163C8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v5 = i32(0x437BF8);
    int32_t v7 = self & 0xFFFF;
    if (v5 != 0) {
        v5 = i32(0x437C00);
        if (v5 == 0) {
            call(f_00335D08, 0x116414);
            i32(0x437C0C) = call(f_00337718, 0x11641C);
            if (v7 == 0x113) {
                int32_t v64 = i32(0x437BF8);
                i32(0x437C00) = 1;
                int32_t v67 = i32(v64 + 0x44);
                i32(0x437C10) = 1;
                if (v67 != 0) call_at(v67, 0x116488, i32(v64 + 0x34), v67);
            } else if (v7 >= 0x114) {
                if (v7 == 0x126) {
                    int32_t v59 = i32(0x437BFC);
                    i32(0x437BFC) = v59 - 1;
                    if (v59 - 1 < 0) i32(0x437BFC) = i32(i32(0x437BF8) + 0x30) - 1;
                } else if (v7 == 0x128) {
                    int32_t v54 = i32(0x437BFC);
                    int32_t v55 = i32(i32(0x437BF8) + 0x30);
                    i32(0x437BFC) = v54 + 1;
                    if (v54 + 1 >= v55) i32(0x437BFC) = 0;
                }
            } else if (v7 == 0xD) {
                int32_t v31 = i32(0x437BF8);
                i32(0x437C00) = 1;
                int32_t v33 = i32(v31 + 0x44);
                if (v33 != 0) call_at(v33, 0x1164C0, i32(i32(0x437BFC) * 0xC + v31 + 4), v33, v31);
            }
            return tail(frame, f_00335D00);
        }
    }
    return ret(v5);
}
DECOMP_PORT(001163C8, kDiffNoResult)

static void decomp_00116600(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v5;
    int32_t v9;
    int32_t v14;
    v5 = i32(0x437BF8);
    i32(0x437BF8) = 0;
    if (self != (int32_t)0xFFF5D3D6u) {
        v9 = i32(v5 + 0x40);
        if (v9 == 0) {
            v14 = i32(v5 + 0x3C);
            goto L11663C;
        }
        call_at(v9, 0x116638, self);
    }
    v14 = i32(v5 + 0x3C);
L11663C:
    if (v14 != 0) call_at(v14, 0x11664C);
    return tail(frame, f_00116778);
}
DECOMP_PORT(00116600, kDiffNoResult)

static void decomp_00116660(void) {
    Frame frame(0x40);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    call(f_0011E668, 0x1166AC, 0x64FFFFFF, x0, Num(x1 + 1.0f), Num(x2 + 1.0f), Num(1.0f));
    call(f_0011E668, 0x1166C4, 0x64000000, x0, x1, x2, Num(1.0f));
    call(f_0011E668, 0x1166E0, 0x64FFFFFF, Num(x0 + x2), x1, Num(1.0f), x3);
    return tail(frame, f_0011E668, (int32_t)0x80000000u, x0, x1, x2, x3);
}
DECOMP_PORT(00116660, 0)

static void decomp_00116718(void) {
    Frame frame(0x10);
    call(f_00119290, 0x11672C, 0x437BF0);
    i32(0x437BDC) = 0x7B;
    i32(0x437BD0) = 0x7F000000;
    i32(0x437BD8) = 0;
    i32(0x437BE8) = 0;
    i32(0x437BE0) = 0;
    i32(0x437BE4) = 0;
    return ret(0x437BD8);
}
DECOMP_PORT(00116718, 0)

static void decomp_00116768(void) {
    const int32_t self = arg(0);
    i32(0x437D74) = self;
    return ret(0x430000);
}
DECOMP_PORT(00116768, kDiffNoResult)

static void decomp_00116778(void) {
    Frame frame(0x70);
    if (call(f_003356D0, 0x1167B4, 0) == 0) {
        i32(0x437C18) = 0;
    } else {
        i32(0x437C18) = call(f_00335030, 0x1167C4, 0);
    }
    int32_t v23 = 0x437C1C;
    int32_t v24 = call(f_00333C18, 0x1167D4, 0);
    int32_t v27 = 1;
    call(f_003A778C, 0x1167E4, 0x437C30, v24);
    int32_t v34 = 0x437C70;
    for (;;) {
        if (call(f_003356D0, 0x1167F8, v27) == 0) {
            i32(v23) = 0;
        } else {
            i32(v23) = call(f_00335030, 0x116808, v27);
        }
        int32_t v44 = v27 + 1;
        int32_t v45 = call(f_00333C18, 0x116818, v27);
        int32_t v48 = v34 + 0x40;
        call(f_003A778C, 0x116828, v34, v45);
        if (call(f_003356D0, 0x116830, v44) == 0) {
            i32(v23 + 4) = 0;
        } else {
            i32(v23 + 4) = call(f_00335030, 0x116840, v44);
        }
        int32_t v63 = v34 + 0x80;
        int32_t v64 = call(f_00333C18, 0x116850, v44);
        int32_t v67 = v27 + 2;
        call(f_003A778C, 0x116860, v48, v64);
        if (call(f_003356D0, 0x116868, v67) == 0) {
            i32(v23 + 8) = 0;
        } else {
            i32(v23 + 8) = call(f_00335030, 0x116878, v67);
        }
        int32_t v82 = v34 + 0xC0;
        int32_t v83 = call(f_00333C18, 0x116888, v67);
        int32_t v86 = v27 + 3;
        call(f_003A778C, 0x116898, v63, v83);
        if (call(f_003356D0, 0x1168A0, v86) == 0) {
            i32(v23 + 0xC) = 0;
        } else {
            i32(v23 + 0xC) = call(f_00335030, 0x1168B0, v86);
        }
        v27 += 4;
        int32_t v101 = call(f_00333C18, 0x1168C0, v86);
        v34 += 0x100;
        call(f_003A778C, 0x1168D0, v82, v101);
        v23 += 0x10;
        if (v27 >= 5) {
            int32_t v110 = call(f_00335110, 0x1168E4);
            i32(0x437D70) = v110;
            return ret(v110);
        }
    }
}
DECOMP_PORT(00116778, kDiffNoResult)

static void decomp_00116910(void) {
    Frame frame(0x40);
    int32_t v17 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (!(f32(self) == 0.0f)) {
        v17 = call(f_00337718, 0x116948) - b;
        f32(self) = max(0.0f, f32(self) - to_float(v17) * 0.002f);
    }
    return ret(v17);
}
DECOMP_PORT(00116910, kDiffNoResult)

static void decomp_00116990(void) {
    Frame frame(0x40);
    int32_t v18 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (!(f32(self) == 1.0f)) {
        v18 = call(f_00337718, 0x1169CC) - b;
        f32(self) = min(1.0f, f32(self) + to_float(v18) * 0.0025f);
    }
    return ret(v18);
}
DECOMP_PORT(00116990, kDiffNoResult)

static void decomp_00116A18(void) {
    Frame frame(0x60);
    int32_t v17;
    int32_t v19;
    int32_t v9 = 0;
    for (;;) {
        v17 = -1;
        if (v9 >= call(f_0013D460, 0x116A50)) break;
        v19 = call(f_0013D3C8, 0x116A64, v9);
        if (call(f_003356D0, 0x116A70, v19) != 0) {
            int32_t v29 = v19 * 4 + 0x437C18;
            if (i32(v29) == 0) {
                ++v9;
                continue;
            }
            int32_t v32 = call(f_00335030, 0x116A90, v19);
            ++v9;
            if (v32 == i32(v29)) continue;
        }
        v17 = v19;
        break;
    }
    return ret(v17);
}
DECOMP_PORT(00116A18, 0)

static void decomp_00116AC8(void) {
    Frame frame(0x20);
    call(f_00335D08, 0x116AE8);
    call(f_00335D00, 0x116AF8);
    int32_t v19 = 0;
    if (i32(0x437BF8) != 0 || i32(0x437D74) != 0) v19 = 1;
    return ret(v19);
}
DECOMP_PORT(00116AC8, 0)

static void decomp_00116B30(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 0x48) = 0;
    return;
}
DECOMP_PORT(00116B30, kDiffNoResult)

static void decomp_00116B38(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v2 = 0x2015;
    int32_t i = 0;
    i32(self + 0x48) = 0x2015;
    i32(self + 0x4C) = 0;
    if (i32(self + 0x30) > 0) {
        int32_t v11 = self;
        for (;;) {
            int32_t v13 = call(f_00116CD0, 0x116B78, i32(v11));
            if (i32(self + 0x4C) < v13) i32(self + 0x4C) = v13;
            ++i;
            v2 = i < i32(self + 0x30);
            v11 += 0xC;
            if (v2 == 0) break;
        }
    }
    return ret(v2);
}
DECOMP_PORT(00116B38, kDiffNoResult)

static void decomp_00116BB8(void) {
    Frame frame(0x20);
    call(f_0023BDE0, 0x116BD4, 0x437C14);
    call(f_00335CF8, 0x116BE8);
    int32_t v18 = call(f_0029C968, 0x116BF0, i32(0x3C418C));
    i32(0x3C418C) = 0;
    return ret(v18);
}
DECOMP_PORT(00116BB8, kDiffNoResult)

static void decomp_00116C08(void) {
    Frame frame(0x40);
    i32(0x3C4188) = call(f_00335D10, 0x116C34);
    f32(0x437C04) = 1000.0f;
    i32(0x437C08) = -1000;
    i32(0x437BF8) = 0;
    i32(0x437C00) = 0;
    i32(0x437C10) = 0;
    i32(0x437C14) = call(f_0023BF38, 0x116C7C, 0x3EDC60 /* "escape-menu" */);
    i32(0x437C28) = 0;
    i32(0x437C1C) = 0;
    i32(0x437C18) = 0;
    i32(0x437C24) = 0;
    i32(0x437C20) = 0;
    call(f_00116778, 0x116CA4);
    int32_t v35 = call(f_0029C778, 0x116CAC, 0x3EDC70 /* "pause.art" */);
    i32(0x3C418C) = v35;
    i32(0x437D74) = 0;
    return ret(v35);
}
DECOMP_PORT(00116C08, kDiffNoResult)

static void decomp_00116CD0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(to_int(call_f(f_0011E8C0, 0x116CEC, self, Num(1.4f))));
}
DECOMP_PORT(00116CD0, 0)

static void decomp_00116D00(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x116D14, 0x437D78));
}
DECOMP_PORT(00116D00, 0)

static void decomp_00116D20(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00116D20, kDiffNoResult)

static void decomp_00116D28(void) {
    i32(0x3C4190) = 0;
    return ret(0x3C0000);
}
DECOMP_PORT(00116D28, kDiffNoResult)

static void decomp_00116D38(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t e = arg(4);
    int32_t v44;
    call(f_003A778C, 0x116D64, self, e);
    call(f_003A738C, 0x116D78, self, 0x3EDD80);
    call(f_003A738C, 0x116D88, self, 0x3EDD88 /* "simulation" */);
    call(f_003A738C, 0x116D94, self, 0x3EDD80);
    if (c != 5) {
        if (c != 3) {
            if (c != 2) {
                call(f_00331DF0, 0x116E10, 0x3EDDC0 /* "Why get a filename for gc type %d" */, c);
                v44 = self;
            } else {
                call(f_003A738C, 0x116DFC, self, 0x3EDDB0 /* "best_ever" */);
                v44 = self;
            }
        } else {
            call(f_003A738C, 0x116DD0, self, 0x3EDDA0 /* "best_in_car_" */);
            call(f_003A738C, 0x116DDC, self, b);
            v44 = self;
        }
    } else {
        call(f_003A738C, 0x116DB0, self, 0x3EDD98);
        v44 = self;
    }
    return tail(frame, f_003A738C, v44, 0x3EDDE8 /* ".gcf" */);
}
DECOMP_PORT(00116D38, kDiffNoResult)

static void decomp_00116E38(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b == 0) return tail(frame, f_003A7068, self, 0x3EDE00 /* "~ghostcar" */);
    int32_t v10 = call(f_00331BF0, 0x116E5C);
    return tail(frame, f_003A7068, self, 0x3EDDF0 /* "%sghostcar" */, v10);
}
DECOMP_PORT(00116E38, kDiffNoResult)

static void decomp_00116EA0(void) {
    return ret(1);
}
DECOMP_PORT(00116EA0, 0)

static void decomp_00116EB0(void) {
    Frame frame(0x200);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v39;
    int32_t v88;
    int32_t v12 = i32(self + 0x18);
    int32_t v13 = call(f_00211160, 0x116EDC);
    i32(frame.sp + 4) = 0x47434632;
    i32(frame.sp) = 0x52455330;
    i32(frame.sp + 8) = 1;
    i32(frame.sp + 0x14) = 0x4D474921;
    i32(frame.sp + 0x20) = 2;
    i32(frame.sp + 0x24) = 0x960;
    i32(frame.sp + 0x28) = 0x25974;
    i32(frame.sp + 0x10) = 0;
    call(f_003A778C, 0x116F34, frame.sp + 0x30, v13);
    int32_t v32 = frame.sp + 0x54;
    int32_t v33 = self + 0x50;
    if (((v33 | v32) & 7) == 0) {
        for (;;) {
            uint64_t v42 = u64(v33 + 8);
            v39 = u64(v33 + 0x10);
            uint64_t v43 = u64(v33 + 0x18);
            u64(v32) = u64(v33);
            u64(v32 + 8) = v42;
            u64(v32 + 0x10) = v39;
            u64(v32 + 0x18) = v43;
            v33 += 0x20;
            v32 += 0x20;
            if (v33 == self + 0x170) break;
        }
    } else {
        for (;;) {
            uint64_t v38 = u64(v33 + 8);
            v39 = u64(v33 + 0x10);
            uint64_t v40 = u64(v33 + 0x18);
            u64(v32) = u64(v33);
            u64(v32 + 8) = v38;
            u64(v32 + 0x10) = v39;
            u64(v32 + 0x18) = v40;
            v33 += 0x20;
            v32 += 0x20;
            if (v33 == self + 0x170) break;
        }
    }
    uint64_t v45 = u64(v33 + 8);
    int32_t v46 = i32(v33 + 0x10);
    u64(v32) = u64(v33);
    u64(v32 + 8) = v45;
    i32(v32 + 0x10) = v46;
    uint64_t v48 = u64(self + 0x184);
    int32_t v49 = i32(self + 0x18C);
    u64(frame.sp + 0x188) = v48;
    i32(frame.sp + 0x190) = v49;
    call(f_003301F0, 0x117028, b, 1, v46, v39, v48);
    call(f_003301A8, 0x117030, b);
    int32_t v59 = call(f_0032EF80, 0x117038, b);
    i32(frame.sp + 0x1A0) = v59;
    if (v59 == 0) {
        v88 = call(f_00331E48, 0x1170A4, 0x3EDE38 /* "ghost: Can't save to %s" */, b);
    } else {
        call(f_00330268, 0x117050, v59, frame.sp, 0xC);
        call(f_00330268, 0x117060, i32(frame.sp + 0x1A0), frame.sp + 0x10, 8);
        call(f_00330268, 0x117070, i32(frame.sp + 0x1A0), frame.sp + 0x20, 0x174);
        call(f_00330268, 0x117084, i32(frame.sp + 0x1A0), v12, i32(self + 0x18C) * 0x40);
        v88 = call(f_00330790, 0x11708C, frame.sp + 0x1A0);
    }
    return ret(v88);
}
DECOMP_PORT(00116EB0, 0)

static void decomp_001170C0(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(001170C0, kDiffNoResult)

static void decomp_001170D0(void) {
    Frame frame(0x160);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    uint64_t v129;
    int32_t v153;
    int32_t v36;
    int32_t v47;
    int32_t v48;
    int32_t v59;
    int32_t v60;
    uint64_t v67;
    int32_t v70;
    int32_t v72;
    int32_t v92;
    int32_t v122;
    i8(frame.sp) = u8(0x3EDED0);
    call(f_003A5FD0, 0x117128, frame.sp + 1, 0, 0x7F);
    if (e == 0) {
        v47 = u8(0x3EDEE4);
        v48 = i32(0x3EDEE0 /* ".res" */);
        u64(frame.sp) = u64(0x3EDED8 /* "ghostcar.res" */);
        i32(frame.sp + 8) = v48;
        i8(frame.sp + 0xC) = v47;
    } else {
        if (e != 1) {
            call(f_00331DF0, 0x117144, 0x3EDEF0 /* "get_line_name: unknown src %d" */, e);
            v36 = 0;
            goto L117188;
        }
        call(f_003A7068, 0x117184, frame.sp, 0x3EDEE8 /* "%s.trk" */, c);
    }
    v36 = 0;
L117188:
    if ((uint32_t)b >= (uint32_t)5) {
        call(f_00331DF0, 0x1173CC, 0x3EDF20 /* "get_line_name: unknown purpose %d" */, b);
        v59 = d & 0x200;
    } else {
        if (b == 1) {
            i8(frame.sp + 0xA0) = 0;
            v59 = d & 0x200;
            call(f_003A778C, 0x117224, frame.sp + 0xA0, i32(0x437F40));
            if (v59 != 0) call(f_003A738C, 0x117238, frame.sp + 0xA0, 0x3EDE80 /* "bw_" */);
            if ((d & 0x400) != 0) call(f_003A738C, 0x117250, frame.sp + 0xA0, 0x3EDE88 /* "sc_" */);
            v153 = d & -3841;
            if (v153 == 1) {
                call(f_003A738C, 0x1172B0, frame.sp + 0xA0, 0x3EDE98 /* "oval_" */);
            } else {
                if (v153 == 0) {
                    call(f_003A738C, 0x11729C, frame.sp + 0xA0, 0x3EDE90 /* "fig8_" */);
                    v36 = frame.sp + 0xA0;
                    goto L1173D0;
                }
                if (v153 != 2) {
                    call(f_00331DF0, 0x117284, 0x3EDEA0 /* "ghost: don't know linetype prefix for type 0x%x" */, d);
                    v36 = frame.sp + 0xA0;
                    goto L1173D0;
                }
            }
            v36 = frame.sp + 0xA0;
        } else {
            if (b == 2) {
                v59 = d & 0x200;
                v122 = call(f_0013D4B0, 0x1171D4);
                v129 = u64(0x3EDE78);
                u64(frame.sp + 0xC0) = u64(0x3EDE70);
                u64(frame.sp + 0xC8) = v129;
                v36 = i32(frame.sp + v122 * 4 + 0xC0);
            } else {
                if (b == 3) {
                    v59 = d & 0x200;
                    v36 = 0x3EDD00;
                } else {
                    if (b == 4) {
                        v59 = d & 0x200;
                        v36 = 0x3EDF10 /* "lame_" */;
                    } else {
                        v36 = frame.sp + 0x80;
                        v59 = d & 0x200;
                        v60 = call(f_0013D4B0, 0x1172CC);
                        v67 = u64(0x3EDE78);
                        u64(frame.sp + 0xC0) = u64(0x3EDE70);
                        u64(frame.sp + 0xC8) = v67;
                        v70 = i32(frame.sp + v60 * 4 + 0xC0);
                        v72 = i32(0x437F40);
                        i8(frame.sp + 0xA0) = 0;
                        call(f_003A778C, 0x117314, frame.sp + 0xA0, v72);
                        if (v59 != 0) call(f_003A738C, 0x117328, frame.sp + 0xA0, 0x3EDE80 /* "bw_" */);
                        if ((d & 0x400) != 0) call(f_003A738C, 0x117340, frame.sp + 0xA0, 0x3EDE88 /* "sc_" */);
                        v92 = d & -3841;
                        if (v92 == 1) {
                            call(f_003A738C, 0x1173A0, frame.sp + 0xA0, 0x3EDE98 /* "oval_" */);
                        } else if (v92 == 0) {
                            call(f_003A738C, 0x11738C, frame.sp + 0xA0, 0x3EDE90 /* "fig8_" */);
                        } else if (v92 != 2) call(f_00331DF0, 0x117374, 0x3EDEA0 /* "ghost: don't know linetype prefix for type 0x%x" */, d);
                        call(f_003A7068, 0x1173B4, v36, 0x3EDF18 /* "%s%s" */, v70, frame.sp + 0xA0);
                    }
                }
            }
        }
    }
L1173D0:
    if (v59 != 0 && b != 1 && b != 0) v36 = 0x3EDF48 /* "invalid" */;
    return ret(call(f_003A7068, 0x117408, self, 0x3EDF50 /* "*%s/%s%s.ili" */, frame.sp, v36, c));
}
DECOMP_PORT(001170D0, kDiffNoResult)

static void decomp_00117438(void) {
    Frame frame(0x180);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v71;
    int32_t v72;
    int32_t v14;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v28;
    int32_t v32;
    int32_t v33;
    int32_t v39;
    int32_t v48;
    int32_t v49;
    int32_t v50;
    int32_t v54;
    Num r56;
    uint64_t v60;
    v14 = 0;
    v17 = 0;
    for (;;) {
        v18 = v14 + 1;
        v19 = v17;
        for (;;) {
            ++v17;
            call(f_001170D0, 0x117498, frame.sp, v19, self, b, v14);
            v28 = call(f_0013E070, 0x1174A0, frame.sp);
            v32 = v17 < 4;
            if (v28 != 0) {
L1174C0:
                for (;;) {
                    v14 = v18;
                    goto L1174C4;
                }
            } else {
                v19 = v17;
                if (v32 == 0) {
                    v14 = v18;
                    break;
                }
            }
        }
L1174C4:
        v33 = v18 < 2;
        if (v28 != 0) {
            v49 = i32(v28 + 0x28);
            v50 = 0;
            if (v49 != 0) {
                if (i32(v49) != 0) {
                    v54 = i32(v49 + 4);
                    for (;;) {
                        if (v54 == 0) {
                            r56 = f32(v50 + 0x164);
                            goto L117550;
                        }
                        if (i32(v54) == 0) {
                            v50 = v54 + 8;
                            break;
                        }
                        v54 = i32(v54 + 4);
                    }
                } else {
                    v50 = v49 + 8;
                }
            }
            r56 = f32(v50 + 0x164);
L117550:
            v60 = call_wide(f_003A3CC8, 0x117560, r56);
            call(f_00331E48, 0x117574, 0x3EDF90 /* "ghost: Loading trackline %s (%s) [%f sec]" */, frame.sp, v50 + 0x38, v60);
            v71 = i32(0x437DD0);
            v72 = v71 * 8;
            i32(v72 + 0x437DBC) = b;
            i32(v72 + 0x437DB8) = v28;
            i32(0x437DD0) = v71 + 1;
            v48 = 1;
        } else {
            if (v33 != 0) {
                v17 = 0;
                if (v28 == 0) continue;
                v18 = v14 + 1;
                goto L1174C0;
            }
            v39 = call(f_0013E1C0, 0x1174E8, frame.sp + 0x80, 0x80, b);
            call(f_00331E48, 0x1174F8, 0x3EDFC0 /* "ghost: Can't load trackline for %s (lt %s)" */, self, v39);
            v48 = 0;
        }
        return ret(v48);
    }
}
DECOMP_PORT(00117438, 0)

static void decomp_001175C8(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v26;
    int32_t v68;
    int32_t v72;
    int32_t v73;
    int32_t v77;
    Num r79;
    uint64_t v82;
    int32_t v93;
    int32_t v94;
    int32_t v96;
    int32_t v97;
    int32_t v103;
    int32_t v105;
    int32_t v113;
    int32_t v117;
    int32_t v118;
    call(f_00131460, 0x117600, 0x3EDED8 /* "ghostcar.res" */);
    i32(0x437DD0) = 0;
    if (i32(0x3C39D4) == 0) {
        v26 = call(f_0013AE50, 0x11761C, b) | 0x100;
        call(f_00117438, 0x11762C, self, v26);
        if (((b & 0x50000) != 0 || b == 0x4214) && call(f_00117438, 0x117664, self, (v26 & -513) | (~v26 & 0x200)) == 0 && b == 0x4214) call(f_00331DF0, 0x117684, 0x3EDFF0 /* "ghost: Can't run gauntlet event without backwards ghostcar" */);
        if ((b & 0x100000) != 0) call(f_00117438, 0x11769C, self, v26 | 0x400);
    }
    call(f_003A7068, 0x1176B0, frame.sp, 0x3EDF78 /* "*ghostcar.res/%s_e.ili" */, self);
    v68 = call(f_0013E070, 0x1176B8, frame.sp);
    if (v68 != 0) {
        v72 = i32(v68 + 0x28);
        v73 = 0;
        if (v72 != 0) {
            if (i32(v72) != 0) {
                v77 = i32(v72 + 4);
                for (;;) {
                    if (v77 == 0) {
                        r79 = f32(v73 + 0x164);
                        goto L117718;
                    }
                    if (i32(v77) == 0) {
                        v73 = v77 + 8;
                        break;
                    }
                    v77 = i32(v77 + 4);
                }
            } else {
                v73 = v72 + 8;
            }
        }
        r79 = f32(v73 + 0x164);
L117718:
        v82 = call_wide(f_003A3CC8, 0x117724, r79);
        call(f_00331E48, 0x117738, 0x3EE030 /* "ghost: got entry line %s (%s) [%f sec]" */, frame.sp, v73 + 0x38, v82);
        v93 = i32(0x437DD0);
        v94 = v93;
        if (v93 > 0) {
            v96 = (0 - v94) & 3;
            v97 = 0x437DB8;
            if (v96 != 0) {
                if (v96 < 3) {
                    if (v96 >= 2) {
                        v103 = i32(v97);
                    } else {
                        v97 = 0x437DC0;
                        --v94;
                        i32(i32(0x437DB8) + 0x24) = i32(v68 + 0x24);
                        v103 = i32(0x437DC0);
                    }
                    --v94;
                    v97 += 8;
                    i32(v103 + 0x24) = i32(v68 + 0x24);
                }
                v105 = i32(v97);
                --v94;
                v97 += 8;
                i32(v105 + 0x24) = i32(v68 + 0x24);
                if (v94 == 0) goto L1177EC;
            }
            for (;;) {
                v94 -= 4;
                i32(i32(v97) + 0x24) = i32(v68 + 0x24);
                i32(i32(v97 + 8) + 0x24) = i32(v68 + 0x24);
                i32(i32(v97 + 0x10) + 0x24) = i32(v68 + 0x24);
                v113 = i32(v97 + 0x18);
                v97 += 0x20;
                i32(v113 + 0x24) = i32(v68 + 0x24);
                if (v94 == 0) break;
            }
        }
L1177EC:
        v117 = i32(0x437DD0);
        v118 = v117 * 8;
        i32(v118 + 0x437DBC) = 5;
        i32(v118 + 0x437DB8) = v68;
        i32(0x437DD0) = v117 + 1;
    }
    return ret(call(f_00132720, 0x11781C, 0x3EDED8 /* "ghostcar.res" */));
}
DECOMP_PORT(001175C8, kDiffNoResult)

static void decomp_00117840(void) {
    Frame frame(0x250);
    const int32_t self = arg(0);
    int32_t v40;
    call(f_001170D0, 0x117878, frame.sp, 4, self, 5, 0);
    int32_t v22 = call(f_00118988, 0x117880, frame.sp);
    if (v22 == 0) {
        call(f_001170D0, 0x1178A0, frame.sp, 4, self, 5, 1);
        v22 = call(f_00118988, 0x1178A8, frame.sp);
        if (v22 == 0) {
            call(f_00331E48, 0x1178BC, 0x3EE068 /* "ghost: no lame ghostcar." */);
            v40 = 0x437DA8;
            i32(0x437DB0) = 0;
            return ret(v40);
        }
    }
    int32_t v45 = call(f_0012E870, 0x1178DC, 0x190, 0x3EE058 /* "Ghost::lame" */);
    i32(v45 + 0x14) = 0x960;
    i32(v45 + 0x10) = 0x7FFFFFFF;
    i32(v45) = 0;
    i32(v45 + 4) = 0;
    i32(v45 + 8) = 0;
    int32_t v56 = call(f_0012E7D0, 0x117914, 0x25800, 0x3EDD40 /* "LiveGhost::frames" */);
    int32_t v60 = v22 + 0x160;
    int32_t v61 = v22 + 0x174;
    int32_t v64 = 0x946;
    for (;;) {
        v64 -= 0x19;
        if (v64 == -1) {
            i32(0x437DB0) = v45;
            i32(v45 + 0x18) = v56;
            int32_t v66 = i32(0x437DB0);
            int32_t v67 = v66 + 0x1C;
            int32_t v70 = v22;
            if (((v22 | v67) & 7) == 0) {
                for (;;) {
                    uint64_t v76 = u64(v70 + 8);
                    uint64_t v77 = u64(v70 + 0x10);
                    uint64_t v78 = u64(v70 + 0x18);
                    u64(v67) = u64(v70);
                    u64(v67 + 8) = v76;
                    u64(v67 + 0x10) = v77;
                    u64(v67 + 0x18) = v78;
                    v70 += 0x20;
                    v67 += 0x20;
                    if (v70 == v60) break;
                }
            } else {
                for (;;) {
                    uint64_t v72 = u64(v70 + 8);
                    uint64_t v73 = u64(v70 + 0x10);
                    uint64_t v74 = u64(v70 + 0x18);
                    u64(v67) = u64(v70);
                    u64(v67 + 8) = v72;
                    u64(v67 + 0x10) = v73;
                    u64(v67 + 0x18) = v74;
                    v70 += 0x20;
                    v67 += 0x20;
                    if (v70 == v60) break;
                }
            }
            uint64_t v80 = u64(v70 + 8);
            int32_t v81 = i32(v70 + 0x10);
            u64(v67) = u64(v70);
            u64(v67 + 8) = v80;
            i32(v67 + 0x10) = v81;
            i32(v66 + 0x10) = i32(v66 + 0x184);
            call(f_003A5E1C, 0x117A38, i32(v66 + 0x18), v61, i32(v66 + 0x18C) * 0x40);
            i32(v66 + 4) = 1;
            v40 = call(f_00132548, 0x117A48, v22);
            break;
        }
    }
    return ret(v40);
}
DECOMP_PORT(00117840, 0)

static void decomp_00117A68(void) {
    Frame frame(0x3A0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v51;
    int32_t v112;
    int32_t i = 0;
    call(f_003A778C, 0x117AC4, frame.sp, 0x437E40);
    int32_t v29 = call(f_0013AE50, 0x117ACC, b);
    call(f_001170D0, 0x117AE8, frame.sp + 0x100, 3, self, v29, 1);
    call(f_001170D0, 0x117B00, frame.sp + 0x200, 3, self, v29, 0);
    int32_t v49 = frame.sp;
    for (;;) {
        v51 = call(f_00118988, 0x117B10, v49);
        if (v51 == 0) {
            ++i;
            i32(0x437DA8) = 0;
            v112 = i < 3;
            v49 += 0x100;
            if (v112 == 0) break;
        } else {
            uint64_t v58 = call_wide(f_003A3CC8, 0x117B28, Num(f32(v51 + 0x164)));
            call(f_00331E48, 0x117B3C, 0x3EE088 /* "ghost: Loading custom %s (%s) [%+6.3f sec]" */, v49, v51 + 0x38, v58);
            int32_t v70 = call(f_0012E870, 0x117B48, 0x190, 0x3EE0B8 /* "Ghost::custom" */);
            i32(v70 + 0x14) = 0x960;
            i32(v70 + 0x10) = 0x7FFFFFFF;
            i32(v70) = 0;
            i32(v70 + 4) = 0;
            i32(v70 + 8) = 0;
            int32_t v79 = call(f_0012E7D0, 0x117B78, 0x25800, 0x3EDD40 /* "LiveGhost::frames" */);
            int32_t v86 = 0x946;
            for (;;) {
                v86 -= 0x19;
                if (v86 == -1) {
                    i32(0x437DA8) = v70;
                    i32(v70 + 0x18) = v79;
                    int32_t v87 = i32(0x437DA8);
                    int32_t v88 = v87 + 0x1C;
                    int32_t v91 = v51;
                    if (((v51 | v88) & 7) == 0) {
                        for (;;) {
                            uint64_t v97 = u64(v91 + 8);
                            uint64_t v98 = u64(v91 + 0x10);
                            uint64_t v99 = u64(v91 + 0x18);
                            u64(v88) = u64(v91);
                            u64(v88 + 8) = v97;
                            u64(v88 + 0x10) = v98;
                            u64(v88 + 0x18) = v99;
                            v91 += 0x20;
                            v88 += 0x20;
                            if (v91 == v51 + 0x160) break;
                        }
                    } else {
                        for (;;) {
                            uint64_t v93 = u64(v91 + 8);
                            uint64_t v94 = u64(v91 + 0x10);
                            uint64_t v95 = u64(v91 + 0x18);
                            u64(v88) = u64(v91);
                            u64(v88 + 8) = v93;
                            u64(v88 + 0x10) = v94;
                            u64(v88 + 0x18) = v95;
                            v91 += 0x20;
                            v88 += 0x20;
                            if (v91 == v51 + 0x160) break;
                        }
                    }
                    uint64_t v101 = u64(v91 + 8);
                    int32_t v102 = i32(v91 + 0x10);
                    u64(v88) = u64(v91);
                    u64(v88 + 8) = v101;
                    i32(v88 + 0x10) = v102;
                    i32(v87 + 0x10) = i32(v87 + 0x184);
                    call(f_003A5E1C, 0x117C94, i32(v87 + 0x18), v51 + 0x174, i32(v87 + 0x18C) * 0x40);
                    i32(v87 + 4) = 1;
                    v112 = call(f_00132548, 0x117CA4, v51);
                    return ret(v112);
                }
            }
        }
    }
    return ret(v112);
}
DECOMP_PORT(00117A68, kDiffNoResult)

static void decomp_00117F80(void) {
    Frame frame(0x220);
    int32_t v5 = call(f_0032EF80, 0x117F94, 0x3EE128 /* "offsets.h" */);
    i32(frame.sp + 0x200) = v5;
    int32_t v9 = -1;
    if (v5 != -1) {
        call(f_0032FAB0, 0x117FB8, v5, frame.sp, 0x3EE138, 0x10);
        call(f_0032FAB0, 0x117FD0, i32(frame.sp + 0x200), frame.sp, 0x3EE158, 0x38);
        call(f_0032FAB0, 0x117FE8, i32(frame.sp + 0x200), frame.sp, 0x3EE170, 0x78);
        call(f_0032FAB0, 0x118000, i32(frame.sp + 0x200), frame.sp, 0x3EE190, 0x164);
        call(f_0032FAB0, 0x11801C, i32(frame.sp + 0x200), frame.sp, 0x3EE1A8, 0x25974);
        call(f_0032FAB0, 0x118034, i32(frame.sp + 0x200), frame.sp, 0x3EE1D0, 0x174);
        call(f_0032FAB0, 0x11804C, i32(frame.sp + 0x200), frame.sp, 0x3EE1F0, 0x40);
        call(f_0032FAB0, 0x118064, i32(frame.sp + 0x200), frame.sp, 0x3EE210, 6);
        call(f_0032FAB0, 0x11807C, i32(frame.sp + 0x200), frame.sp, 0x3EE228, 0x98);
        v9 = call(f_00330790, 0x118084, frame.sp + 0x200);
    }
    return ret(v9);
}
DECOMP_PORT(00117F80, 0)

static void decomp_00118090(void) {
    Frame frame(0xA0);
    int32_t v130;
    int32_t m;
    int32_t v135;
    int32_t v8;
    int32_t i;
    int32_t v19;
    int32_t v147;
    int32_t v152;
    int32_t v34;
    int32_t v39;
    int32_t v52;
    int32_t j;
    int32_t v58;
    int32_t v73;
    int32_t v78;
    int32_t v91;
    int32_t k;
    int32_t v97;
    int32_t v105;
    int32_t v112;
    int32_t v117;
    v8 = i32(0x437DA8);
    if (v8 != 0) {
        i = 0;
        if (i32(v8 + 4) != 0) {
            i32(frame.sp) = 0x3EE250 /* "stock" */;
            v19 = frame.sp;
            for (;;) {
                if (call(f_003A72D8, 0x1180F4, i32(v19), v8 + 0x94) == 0) break;
                ++i;
                v19 += 4;
                if (i != 0) {
                    v34 = call(f_0012A460, 0x118128, i32(v8 + 0x178));
                    v39 = v34 != 0 ? v34 + 8 : 0x3EE250 /* "stock" */;
                    call(f_00331E48, 0x118148, 0x3EE258 /* "ghost: %8x replacing illegal chassis %s w/%s" */, v8, v8 + 0x94, v39);
                    call(f_003A778C, 0x118154, v8 + 0x94, v39);
                    break;
                }
            }
        }
    }
    v52 = i32(0x437DAC);
    if (v52 != 0) {
        j = 0;
        if (i32(v52 + 4) != 0) {
            i32(frame.sp + 4) = 0x3EE250 /* "stock" */;
            v58 = frame.sp + 4;
            for (;;) {
                if (call(f_003A72D8, 0x11818C, i32(v58), v52 + 0x94) == 0) break;
                ++j;
                v58 += 4;
                if (j != 0) {
                    v73 = call(f_0012A460, 0x1181C0, i32(v52 + 0x178));
                    v78 = v73 != 0 ? v73 + 8 : 0x3EE250 /* "stock" */;
                    call(f_00331E48, 0x1181E0, 0x3EE258 /* "ghost: %8x replacing illegal chassis %s w/%s" */, v52, v52 + 0x94, v78);
                    call(f_003A778C, 0x1181EC, v52 + 0x94, v78);
                    break;
                }
            }
        }
    }
    v91 = i32(0x437DB0);
    if (v91 != 0) {
        k = 0;
        if (i32(v91 + 4) != 0) {
            i32(frame.sp + 8) = 0x3EE250 /* "stock" */;
            v97 = frame.sp + 8;
            for (;;) {
                if (call(f_003A72D8, 0x118224, i32(v97), v91 + 0x94) == 0) {
                    v105 = 0x437DA8;
                    goto L118288;
                }
                ++k;
                v97 += 4;
                if (k != 0) {
                    v112 = call(f_0012A460, 0x118258, i32(v91 + 0x178));
                    v117 = v112 != 0 ? v112 + 8 : 0x3EE250 /* "stock" */;
                    call(f_00331E48, 0x118278, 0x3EE258 /* "ghost: %8x replacing illegal chassis %s w/%s" */, v91, v91 + 0x94, v117);
                    call(f_003A778C, 0x118284, v91 + 0x94, v117);
                    break;
                }
            }
        }
    }
    v105 = 0x437DA8;
L118288:
    v130 = i32(v105 + 0xC);
    if (v130 != 0) {
        v105 = i32(v130 + 4);
        if (v105 != 0) {
            i32(frame.sp + 0xC) = 0x3EE250 /* "stock" */;
            m = 0;
            v135 = frame.sp + 0xC;
            for (;;) {
                ++m;
                if (call(f_003A72D8, 0x1182BC, i32(v135), v130 + 0x94) == 0) {
                    v105 = 1;
                    break;
                }
                v135 += 4;
                if (m != 0) {
                    v147 = call(f_0012A460, 0x1182F0, i32(v130 + 0x178));
                    v152 = v147 != 0 ? v147 + 8 : 0x3EE250 /* "stock" */;
                    call(f_00331E48, 0x118310, 0x3EE258 /* "ghost: %8x replacing illegal chassis %s w/%s" */, v130, v130 + 0x94, v152);
                    v105 = call(f_003A778C, 0x11831C, v130 + 0x94, v152);
                    break;
                }
            }
        }
    }
    return ret(v105);
}
DECOMP_PORT(00118090, kDiffNoResult)

static void decomp_00118348(void) {
    Frame frame(0x1B0);
    const int32_t self = arg(0);
    int32_t v4;
    int32_t v15;
    int32_t i;
    int32_t v17;
    int32_t v23;
    int32_t v36;
    int32_t j;
    int32_t v51;
    int32_t v54;
    int32_t v60;
    int32_t v63;
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v93;
    int32_t v94;
    int32_t v98;
    int32_t v102;
    int32_t v103;
    int32_t v108;
    int32_t v112;
    int32_t v122;
    int32_t v127;
    v4 = -1;
    v15 = i32(setup_fix(self + 0x98C));
    i = 0;
    if (v15 <= 0) {
        v17 = self + 0x2C;
        v23 = self + 0xC;
    } else {
        v17 = self + 0x2C;
        v23 = self + 0xC;
        for (;;) {
            v4 = i32(i * 0x78 + v17) == 0x53 ? i : v4;
            ++i;
            if (i >= v15) break;
        }
    }
    v36 = i32(setup_fix(v17 + 0x960));
    i32(0x437E30) = 1;
    i32(kPlayerSlot) = -1;
    if (v36 > 0) {
        j = 1;
        if (i32(self + 0x2C) != 0x50) {
            for (;;) {
                if (j >= v36) break;
                if (i32(j * 0x78 + v17) == 0x50) {
                    i32(kPlayerSlot) = j;
                    break;
                }
                ++j;
            }
        } else {
            i32(kPlayerSlot) = 0;
        }
    }
    v51 = call(f_00125388, 0x118460, i32(setup_fix(self + 0x9D0)));
    v54 = i32(v51 + 0x20);
    v60 = call_at(i32(i32(v54) + 0x18), 0x118478, v54, 0x3EE288 /* "line_basename" */, 0x3EDD00);
    v63 = i32(setup_fix(self + 0x9A4));
    i32(0x437F40) = v60;
    call(f_001175C8, 0x118488, v23, v63);
    call(f_00117CF0, 0x118494, self, v4);
    call(f_00118090, 0x11849C);
    if (i32(kPlayerSlot) != -1) {
        v89 = i32(setup_fix(self + 0x98C));
    } else {
        call(f_00331E48, 0x1184B8, 0x3EE298 /* "GhostBegin: how bizarre, no player car." */);
        v89 = i32(setup_fix(self + 0x98C));
    }
    v90 = 0;
    if (v89 > 0) {
        v91 = v89;
        v93 = (0 - v91) & 3;
        v94 = v17;
        if (v93 == 0) {
L118528:
            for (;;) {
                v91 -= 4;
                v108 = i32(v94) == 0x53 ? v90 + 1 : v90;
                v112 = i32(v94 + 0x78) == 0x53 ? v108 + 1 : v108;
                v102 = i32(v94 + 0x168);
                v90 = i32(v94 + 0xF0) == 0x53 ? v112 + 1 : v112;
                v103 = v90 + 1;
                v94 += 0x1E0;
                break;
            }
        } else {
            if (v93 < 3) {
                v98 = i32(v94);
                if (v93 < 2) {
                    --v91;
                    v94 += 0x78;
                    v90 = v98 == 0x53;
                    v98 = i32(v94);
                }
                v94 += 0x78;
                --v91;
                v90 = v98 == 0x53 ? v90 + 1 : v90;
            }
            v102 = i32(v94);
            v103 = v90 + 1;
            v94 += 0x78;
            --v91;
        }
        v90 = v102 == 0x53 ? v103 : v90;
        if (v91 != 0) goto L118528;
        if (v90 >= 2) {
            call(f_00331DF0, 0x11858C, 0x3EE2C0 /* "GhostBegin(): Somehow I added more than one ghostcar!" */, v102, v94, v91);
            v122 = i32(setup_fix(self + 0x9B4));
            goto L118590;
        }
    }
    v122 = i32(setup_fix(self + 0x9B4));
L118590:
    i32(0x437E34) = 1;
    v127 = v122 == 4;
    i32(0x437E38) = v127;
    return ret(v127);
}
DECOMP_PORT(00118348, kDiffNoResult)

static void decomp_001185D8(void) {
    Frame frame(0x1A0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t v35;
    uint64_t v68;
    uint64_t v69;
    uint64_t v75;
    int32_t v3 = i32(kPlayerSlot);
    int32_t v7 = -1;
    if (v3 != -1) {
        int32_t v22 = v3 * 0x78 + self;
        int32_t v23 = b * 0x78 + self;
        i32(0x437E2C) = i8(v23 + 0x44) == 0;
        int32_t v27 = call(f_00118F50, 0x118634, frame.sp);
        int32_t v31 = i32(frame.sp);
        if (v27 == 0) {
            int32_t v62 = v23;
            int32_t v64 = v22;
            if (((v22 | v23) & 7) == 0) {
                v32 = v23 + 4;
                v35 = v23 + 0x44;
                for (;;) {
                    uint64_t v72 = u64(v64 + 8);
                    v68 = u64(v64 + 0x10);
                    v69 = u64(v64 + 0x18);
                    u64(v62) = u64(v64);
                    u64(v62 + 8) = v72;
                    u64(v62 + 0x10) = v68;
                    u64(v62 + 0x18) = v69;
                    v64 += 0x20;
                    v62 += 0x20;
                    if (v64 == v22 + 0x60) break;
                }
            } else {
                v32 = v23 + 4;
                v35 = v23 + 0x44;
                for (;;) {
                    uint64_t v67 = u64(v64 + 8);
                    v68 = u64(v64 + 0x10);
                    v69 = u64(v64 + 0x18);
                    u64(v62) = u64(v64);
                    u64(v62 + 8) = v67;
                    u64(v62 + 0x10) = v68;
                    u64(v62 + 0x18) = v69;
                    v64 += 0x20;
                    v62 += 0x20;
                    if (v64 == v22 + 0x60) break;
                }
            }
            uint64_t v74 = u64(v64 + 8);
            v75 = u64(v64 + 0x10);
            u64(v62) = u64(v64);
            u64(v62 + 8) = v74;
            u64(v62 + 0x10) = v75;
        } else {
            v32 = v23 + 4;
            i32(v23) = v31;
            v35 = v23 + 0x44;
            call(f_003A778C, 0x118654, v32, frame.sp + 4);
            call(f_003A778C, 0x118660, v35, frame.sp + 0x44);
            int32_t v46 = u8(frame.sp + 0x12D);
            int32_t v47 = u8(frame.sp + 0x12E);
            int32_t v48 = i32(frame.sp + 0x128);
            i8(v23 + 0x70) = u8(frame.sp + 0x12C);
            i8(v23 + 0x71) = v46;
            i8(v23 + 0x72) = v47;
            i32(v23 + 0x68) = v48;
            if (i32(0x437E38) != 0) {
                int32_t v52 = call(f_0012A560, 0x118698, v48);
                call(f_003A778C, 0x1186A4, v32, v52 + 8);
            }
        }
        i32(v23) = 0x53;
        call(f_00119238, 0x1187C8);
        v7 = i32(0x437E2C);
        if (v7 != 0) v7 = call(f_00112CC8, 0x1187DC, v35);
    }
    return ret(v7);
}
DECOMP_PORT(001185D8, kDiffNoResult)

static void decomp_00118800(void) {
    if (i32(0x437E34) == 0) return ret(0x430000);
    return tail(f_001170C0);
}
DECOMP_PORT(00118800, kDiffNoResult)

static void decomp_00118820(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v11 = i32(0x437E34);
    if (v11 != 0) {
        if (i32(0x437E2C) != 0) {
            int32_t v17 = i32(setup_fix(self + 0x98C));
            int32_t v18 = 0;
            if (v17 > 0) {
                for (;;) {
                    int32_t v25 = v18 * 0x78;
                    if (i32(self + v25 + 0x2C) != 0x53) {
                        ++v18;
                    } else {
                        int32_t v29 = self + v25 + 0x2C;
                        call(f_00112C80, 0x1188A8, v29 + 0x44);
                        i8(v29 + 0x44) = 0;
                        v17 = i32(setup_fix(self + 0x98C));
                        ++v18;
                    }
                    if (v18 >= v17) break;
                }
            }
        }
        int32_t v36 = i32(0x437DA8);
        i32(0x437DB4) = 0;
        if (v36 != 0) {
            call(f_001191D8, 0x1188E4, v36, 3);
            i32(0x437DA8) = 0;
        }
        int32_t v41 = i32(0x437DB0);
        if (v41 != 0) {
            call(f_001191D8, 0x1188FC, v41, 3);
            i32(0x437DB0) = 0;
        }
        int32_t i = 0;
        if (i32(0x437DD0) > 0) {
            int32_t v49 = 0x437DB8;
            for (;;) {
                ++i;
                call(f_0013DCE0, 0x118924, v49);
                v49 += 8;
                if (i >= i32(0x437DD0)) break;
            }
        }
        v11 = -1;
        i32(0x437DD0) = 0;
        i32(kPlayerSlot) = -1;
    }
    i32(0x437E34) = 0;
    return ret(v11);
}
DECOMP_PORT(00118820, kDiffNoResult)

static void decomp_00118970(void) {
    const int32_t self = arg(0);
    return tail(f_00132548, self - 0x34);
}
DECOMP_PORT(00118970, kDiffNoResult)

static void decomp_00118978(void) {
    const int32_t self = arg(0);
    return tail(f_003A778C, 0x437E40, self);
}
DECOMP_PORT(00118978, 0)

static void decomp_00118988(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v6;
    int32_t v7;
    int32_t v18;
    int32_t v20;
    int32_t v22;
    int32_t v23;
    int32_t i;
    int32_t v35;
    int32_t v55;
    v6 = i8(self);
    v7 = 0;
    if (v6 == 0x7E || v6 == 0x2A) {
        v7 = call(f_00132638, 0x1189CC, self, 0x47434632, frame.sp, frame.sp + 4, 0, frame.sp + 8);
        v18 = i32(frame.sp);
        if (v7 == 0) goto L118B38;
        v20 = v18;
        if (v18 == 1) {
            v22 = i32(frame.sp + 4);
            if (i32(frame.sp + 8) != 0) {
                v23 = i32(v7 + 0x170);
                i = 0;
                if (v23 > 0) {
                    v22 = i32(frame.sp + 4);
                    for (;;) {
                        ++i;
                        if (i >= v23) break;
                    }
                }
            }
            if (v20 != 1 || (uint32_t)0x25972 < (uint32_t)(v22 - 1)) goto L118AE0;
            v35 = i32(v7 + 8);
            if (v35 == 0x25974 && i32(v7 + 4) == 0x960) {
                if (call(f_00116EA0, 0x118A94) != 0) {
                    if (i32(v7) == 2) goto L118AEC;
                    call(f_00331E48, 0x118ACC, 0x3EE348 /* "ghostcar: Bad Version" */);
                    v18 = i32(frame.sp);
                } else {
                    call(f_00331E48, 0x118AA8, 0x3EE330 /* "ghostcar: Bogus data" */);
                    v18 = i32(frame.sp);
                }
            } else {
                call(f_00331E48, 0x118A84, 0x3EE300 /* "ghostcar: Mismatched size (%d vs %d, %d vs %d)" */, v35, 0x25974, i32(v7 + 4), 0x960);
                v18 = i32(frame.sp);
            }
        }
        v22 = i32(frame.sp + 4);
L118AE0:
        call(f_00331E48, 0x118AEC, 0x3EE360 /* "ghost: bogus file (ver %d size %d)" */, v18, v22);
        v55 = 0;
        return ret(v55);
    }
L118AEC:
    v55 = v7;
    if (v7 == 0 || !(f32(v7 + 0x164) < 0.1f)) return ret(v55);
    f32(v7 + 0x164) = to_float(i32(v7 + 0x168)) * 0.016f;
L118B38:
    v55 = v7;
    return ret(v55);
}
DECOMP_PORT(00118988, 0)

static void decomp_00118B50(void) {
    const int32_t self = arg(0);
    return tail(f_00132548, self);
}
DECOMP_PORT(00118B50, 0)

static void decomp_00118B58(void) {
    Frame frame(0x10);
    call(f_00119290, 0x118B6C, 0x437DA0);
    Num r10 = f32(0x3F0FF4);
    i32(0x437D8C) = 0x7B;
    f32(0x437D80) = r10;
    i32(0x437D88) = 0;
    i32(0x437D98) = 0;
    f32(0x437D84) = r10;
    i32(0x437D90) = 0;
    i32(0x437D94) = 0;
    return ret_f(r10, 0x430000);
}
DECOMP_PORT(00118B58, kDiffFloatRet)

static void decomp_00118BB0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v34;
    int32_t v4;
    int32_t v36;
    int32_t v6;
    int32_t v12;
    int32_t v13;
    int32_t v16;
    int32_t v17;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    v4 = 0;
    v6 = call(f_0013E368, 0x118BC4, self);
    v12 = i32(0x437DD0);
    v13 = 0;
    if (v12 > 0) {
        v16 = v12 & 3;
        v17 = 0x437DBC;
        if (v12 > 0) {
            if (v16 == 0) {
                v24 = i32(v17);
                goto L118C5C;
            }
            if (v16 < 2) {
                v23 = i32(v17);
                goto L118C3C;
            }
            if (v16 < 3) {
                v22 = i32(v17);
            } else {
                v21 = 0;
                if (i32(0x437DBC) == v6) goto L118CB8;
                v17 = 0x437DC4;
                v13 = 1;
                v22 = i32(0x437DC4);
            }
            v21 = v13 * 8;
            if (v22 == v6) goto L118CB8;
            v17 += 8;
            ++v13;
        }
        v23 = i32(v17);
L118C3C:
        v21 = v13 * 8;
        if (v23 == v6) goto L118CB8;
        ++v13;
        v17 += 8;
        if (v13 >= v12) return ret(v4);
L118C58:
        for (;;) {
            v24 = i32(v17);
            break;
        }
L118C5C:
        v21 = v13 * 8;
        if (v24 != v6) {
            v21 = v13 * 8 + 8;
            if (i32(v17 + 8) != v6) {
                v21 = v13 * 8 + 0x10;
                if (i32(v17 + 0x10) != v6) {
                    v21 = v13 * 8 + 0x18;
                    if (i32(v17 + 0x18) != v6) {
                        v13 += 4;
                        v17 += 0x20;
                        if (v13 < v12) goto L118C58;
                        return ret(v4);
                    }
                }
            }
        }
L118CB8:
        v34 = i32(v21 + 0x437DB8);
        if (v34 != 0) {
            v36 = i32(v34 + 0x28);
            for (;;) {
                v4 = 0;
                if (v36 == 0) break;
                if (i32(v36) == 0) {
                    v4 = v36 + 8;
                    break;
                }
                v36 = i32(v36 + 4);
            }
        }
    }
    return ret(v4);
}
DECOMP_PORT(00118BB0, 0)

static void decomp_00118CF8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4;
    int32_t v10;
    int32_t v11;
    int32_t v13;
    int32_t v14;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    v4 = call(f_0013E368, 0x118D08, self);
    v10 = i32(0x437DD0);
    v11 = 0;
    if (v10 > 0) {
        v13 = 0x437DB8;
        v14 = v10 & 3;
        if (v10 > 0) {
            if (v14 == 0) {
                v21 = i32(v13 + 4);
                goto L118D9C;
            }
            if (v14 < 2) {
                v20 = i32(v13 + 4);
                goto L118D7C;
            }
            v18 = i32(v13 + 4);
            if (v14 >= 3) {
                v13 = 0x437DC0;
                if (v18 == v4) {
                    v19 = i32(0x437DB8);
                    return ret(v19);
                }
                v11 = 1;
                v18 = i32(v13 + 4);
            }
            if (v18 == v4) {
                v19 = i32(v13);
                return ret(v19);
            }
            v13 += 8;
            ++v11;
        }
        v20 = i32(v13 + 4);
L118D7C:
        if (v20 == v4) {
            v19 = i32(v13);
            return ret(v19);
        }
        ++v11;
        v13 += 8;
        if (v11 >= v10) goto L118DE8;
L118D98:
        for (;;) {
            v21 = i32(v13 + 4);
            break;
        }
L118D9C:
        if (v21 == v4) {
            v19 = i32(v13);
            return ret(v19);
        }
        if (i32(v13 + 0xC) == v4) {
            v19 = i32(v13 + 8);
            return ret(v19);
        }
        if (i32(v13 + 0x14) == v4) {
            v19 = i32(v13 + 0x10);
            return ret(v19);
        }
        if (i32(v13 + 0x1C) == v4) {
            v19 = i32(v13 + 0x18);
            return ret(v19);
        }
        v11 += 4;
        v13 += 0x20;
        if (v11 < v10) goto L118D98;
    }
L118DE8:
    v19 = 0;
    return ret(v19);
}
DECOMP_PORT(00118CF8, 0)

static void decomp_00118DF8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v1 = i32(0x437DB4);
    if (v1 == 0 || i32(v1 + 4) == 0) return ret(0);
    i32(d) = i32(v1 + 0xC);
    int32_t v6 = i32(v1 + 0x18C);
    u64(b) = u64(v1 + 0x184);
    i32(b + 8) = v6;
    if (c != 0) i32(c) = i32(v1 + 0x18);
    if (self != 0) f32(self) = f32(v1 + 0x180);
    return ret(1);
}
DECOMP_PORT(00118DF8, 0)

static void decomp_00118E68(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    call(f_00337718, 0x118EB0);
    if (i32(kPlayerSlot) != -1 && i32(0x437E30) != 0 && to_int(x0 * 59.939995f + 0.5f) > 0) {
        call(f_00213238, 0x118EE0, self);
        int32_t v34 = call(f_00213238, 0x118EE8, self);
        if (i32(v34) != 0) {
            int32_t v39 = i32(0x437E3C);
            if (v39 != 0) {
                int32_t v41 = i32(0x437DA8);
                if (v41 != 0 && x0 < f32(v41 + 0x180)) call_at(v39, 0x118F28);
            }
        }
    }
    return ret(call(f_00337718, 0x118F30));
}
DECOMP_PORT(00118E68, kDiffNoResult)

static void decomp_00118F48(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00118F48, 0)

static void decomp_00118F50(void) {
    int32_t self = arg(0);
    int32_t v22;
    int32_t v2 = i32(0x437DB4);
    if (v2 == 0) {
        v22 = i32(0x437DB4);
    } else {
        int32_t v4 = v2 + 0x50;
        if (i32(v2 + 4) != 0) {
            if (((v4 | self) & 7) == 0) {
                for (;;) {
                    uint64_t v15 = u64(v4 + 8);
                    uint64_t v16 = u64(v4 + 0x10);
                    uint64_t v17 = u64(v4 + 0x18);
                    u64(self) = u64(v4);
                    u64(self + 8) = v15;
                    u64(self + 0x10) = v16;
                    u64(self + 0x18) = v17;
                    v4 += 0x20;
                    self += 0x20;
                    if (v4 == v2 + 0x170) break;
                }
            } else {
                for (;;) {
                    uint64_t v11 = u64(v4 + 8);
                    uint64_t v12 = u64(v4 + 0x10);
                    uint64_t v13 = u64(v4 + 0x18);
                    u64(self) = u64(v4);
                    u64(self + 8) = v11;
                    u64(self + 0x10) = v12;
                    u64(self + 0x18) = v13;
                    v4 += 0x20;
                    self += 0x20;
                    if (v4 == v2 + 0x170) break;
                }
            }
            uint64_t v19 = u64(v4 + 8);
            int32_t v20 = i32(v4 + 0x10);
            u64(self) = u64(v4);
            u64(self + 8) = v19;
            i32(self + 0x10) = v20;
        }
        v22 = i32(0x437DB4);
    }
    int32_t v23 = 0;
    if (v22 != 0) v23 = i32(v22 + 4) != 0;
    return ret(v23);
}
DECOMP_PORT(00118F50, 0)

static void decomp_00119058(void) {
    return ret(i32(kPlayerSlot));
}
DECOMP_PORT(00119058, 0)

static void decomp_00119068(void) {
    const int32_t self = arg(0);
    i32(0x437E3C) = self;
    return ret(0x430000);
}
DECOMP_PORT(00119068, 0)

static void decomp_00119078(void) {
    Frame frame(0x10);
    int32_t v5 = call(f_00118988, 0x11908C, 0x437E40);
    return ret(v5 == 0 ? 0 : v5 + 0x34);
}
DECOMP_PORT(00119078, 0)

static void decomp_001190A8(void) {
    Frame frame(0x850);
    const int32_t self = arg(0);
    call(f_00116E38, 0x1190D4, frame.sp, 1);
    int32_t v21 = i8(0x3EE2FC);
    int32_t v22 = i8(0x3EE2FD);
    i32(frame.sp + 0x200) = i32(0x3EE2F8 /* "foobaz" */);
    i8(frame.sp + 0x204) = v21;
    i8(frame.sp + 0x205) = v22;
    i8(frame.sp + 0x206) = i8(0x3EE2FE);
    call(f_003A5FD0, 0x119118, frame.sp + 0x207, 0, 0x1F9);
    call(f_00116E38, 0x119124, frame.sp + 0x400, 1);
    call(f_00116D38, 0x11913C, frame.sp + 0x600, 0, 5, kKeep, self);
    call(f_003A7068, 0x119150, frame.sp + 0x200, 0x3EDE10 /* "%s\\%s" */, frame.sp + 0x400, frame.sp + 0x600);
    int32_t v52 = call(f_003300A8, 0x119164, frame.sp + 0x200, frame.sp + 0x400, 0x200);
    int32_t v57 = -1;
    if (v52 != -1) {
        int32_t v59 = frame.sp + 0x600;
        for (;;) {
            call(f_003A7068, 0x119190, v59, 0x3EDE10 /* "%s\\%s" */, frame.sp, frame.sp + 0x400);
            call(f_003301A8, 0x119198, frame.sp + 0x600);
            v59 = frame.sp + 0x600;
            if (call(f_00330030, 0x1191A8, v52, frame.sp + 0x400, 0x200) == 0) {
                v57 = call(f_0032FD58, 0x1191B8, v52);
                break;
            }
        }
    }
    return ret(v57);
}
DECOMP_PORT(001190A8, 0)

static void decomp_001191D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0x18);
    if (v7 != 0) call(f_0012DC38, 0x119200, v7);
    int32_t v13 = b & 1;
    i32(self + 0x18) = 0;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(001191D8, kDiffNoResult)

static void decomp_00119238(void) {
    Frame frame(0x80);
    const uint64_t b = arg_pair(1);
    const uint64_t c = arg_pair(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    // reads register 2 on entry: v10
    u64(frame.sp + 0x48) = b;
    u64(frame.sp + 0x50) = c;
    u64(frame.sp + 0x58) = d;
    u64(frame.sp + 0x60) = e;
    u64(frame.sp + 0x68) = f;
    u64(frame.sp + 0x70) = g;
    u64(frame.sp + 0x78) = h;
    return;
}
DECOMP_PORT(00119238, kDiffNoResult)

static void decomp_00119260(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x119274, 0x437F48));
}
DECOMP_PORT(00119260, 0)

static void decomp_00119280(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(00119280, kDiffNoResult)

static void decomp_00119290(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x1192AC, self, 0x31, 1);
    int32_t v13 = i32(0x3C4198);
    i32(self + 4) = v13;
    i32(0x3C4198) = self;
    return ret(v13);
}
DECOMP_PORT(00119290, 0)

static void decomp_001192D0(void) {
    return ret(0x3EE3C0);
}
DECOMP_PORT(001192D0, 0)

static void decomp_001192E0(void) {
    return ret(0x3EE388 /* "Jul 13 2004 10:39:38 N PS2-NTSC GCC-2.9 R  dave_p2 " */);
}
DECOMP_PORT(001192E0, 0)

static void decomp_001192F0(void) {
    Frame frame(0x50);
    i32(0x437F98) = 0;
    call(f_003A7068, 0x119338, 0x437F9C, 0x3EE418 /* "player%d" */, 1);
    i32(0x437FE4) = -1;
    call(f_003A7068, 0x11934C, 0x437FAE, 0x3EE418 /* "player%d" */, 2);
    i32(0x437FE8) = -1;
    call(f_003A7068, 0x119360, 0x437FC0, 0x3EE418 /* "player%d" */, 3);
    i32(0x437FEC) = -1;
    call(f_003A7068, 0x119374, 0x437FD2, 0x3EE418 /* "player%d" */, 4);
    i32(0x437FF0) = -1;
    return tail(frame, f_00338398, 0x49646E74, 1, 0x437F98, 0x5C, 0x1193F0);
}
DECOMP_PORT(001192F0, kDiffNoResult)

static void decomp_001193B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_003A778C, b * 0x12 + 0x437F9C, self);
}
DECOMP_PORT(001193B0, kDiffNoResult)

static void decomp_001193D0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x1193E4, 0x437F90));
}
DECOMP_PORT(001193D0, 0)

static void decomp_001193F0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001193F0, 0)

static void decomp_001193F8(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + 0x437FE4));
}
DECOMP_PORT(001193F8, 0)

static void decomp_00119410(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = b * 4 + 0x437F98;
    i32(v4 + 0x4C) = self;
    return ret(v4);
}
DECOMP_PORT(00119410, kDiffNoResult)

static void decomp_00119440(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_003A7068, 0x119470, 0x437F50, 0x3EE428 /* "%s%d" */, self, i32(0x437F98));
    return ret(0x437F50);
}
DECOMP_PORT(00119440, 0)

static void decomp_00119488(void) {
    return ret(i32(0x437F98));
}
DECOMP_PORT(00119488, 0)

static void decomp_00119498(void) {
    const int32_t self = arg(0);
    i32(0x437F98) = self;
    return ret(0x430000);
}
DECOMP_PORT(00119498, kDiffNoResult)

static void decomp_001194A8(void) {
    i32(0x437F98) = 0;
    return ret(0x430000);
}
DECOMP_PORT(001194A8, kDiffNoResult)

static void decomp_001194B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001194B8, kDiffNoResult)

static void decomp_001194C0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v16 = i32(self + 0x34);
    if (v16 > 0 && i32(self + 0x38) == 9) call(f_0011C278, 0x119560, (to_int(to_float(v16) * 2.55f) << 0x18) | 0xFDB300, x0, Num(x1 + 8.5f), Num(89.0f), Num(17.0f));
    Num r52 = x1 + 8.5f;
    call(f_0011C278, 0x1195A4, -1, x0, r52, Num(to_float(i32(self + 0x30)) * 0.89f), Num(17.0f));
    call(f_0011C278, 0x1195C4, b, x0, r52, Num(to_float(i32(self + 0x2C)) * 0.89f), Num(17.0f));
    return tail(frame, f_0011B960, -1, 0x14, 0x3EE4C0, self, Num(1.0f), Num(x0 + 44.5f), x1);
}
DECOMP_PORT(001194C0, kDiffNoResult)

static void decomp_00119620(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v16 = i32(self + 0x34);
    if (v16 > 0 && i32(self + 0x38) == 9) call(f_0011C278, 0x1196C0, (to_int(to_float(v16) * 2.55f) << 0x18) | 0xFDB300, x0, Num(x1 + 8.5f), Num(89.0f), Num(17.0f));
    Num r52 = x1 + 8.5f;
    call(f_0011C278, 0x119704, -1, x0, r52, Num(to_float(i32(self + 0x30)) * 0.89f), Num(17.0f));
    call(f_0011C278, 0x119724, b, x0, r52, Num(to_float(i32(self + 0x2C)) * 0.89f), Num(17.0f));
    return tail(frame, f_0011B960, -1, 0x11, 0x3EE4C0, self, Num(1.0f), Num(x0 + 4.0f), x1);
}
DECOMP_PORT(00119620, kDiffNoResult)

static void decomp_00119780(void) {
    const int32_t self = arg(0);
    if ((uint32_t)self < (uint32_t)5) {
        if (self == 1) return ret((int32_t)0xFFD6003Cu);
        if (self == 2) return ret((int32_t)0xFF2DC82Du);
        if (self == 3) return ret((int32_t)0xFF2D2DC8u);
        if (self == 4) return ret(-256);
    }
    return ret(-1);
}
DECOMP_PORT(00119780, 0)

static void decomp_001197E0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v25;
    int32_t v27;
    if (self >= 0x10) {
        v25 = self < 0x29;
    } else {
        Num r15 = call_f(f_002114D0, 0x119818);
        v25 = self < 0x29;
        if (0.5f < call_f(f_0039C750, 0x119828, r15, Num(1.0f))) {
            v27 = -1;
            return ret(v27);
        }
    }
    v27 = (int32_t)0xFFF70000u;
    if (v25 == 0) v27 = 0x46 < self ? (int32_t)0xFF278F27u : (int32_t)0xFFE5A703u;
    return ret(v27);
}
DECOMP_PORT(001197E0, 0)

static void decomp_0011A690(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v18;
    if (self != 0xC) {
        if (self >= 0xD) {
            if (self == 0xD) goto L11A6E8;
            if (self == 0xE) goto L11A6D4;
        } else if (self == 0xB) goto L11A6E8;
        call(f_00331DF0, 0x11A6E8, 0x3EE5A0 /* "get_center_item_color(%d) - not a center (DCIT_) item!" */, self);
L11A6E8:
        v18 = -1;
        return ret(v18);
    }
L11A6D4:
    v18 = -21504;
    return ret(v18);
}
DECOMP_PORT(0011A690, 0)

static void decomp_0011A700(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r17;
    Num r29;
    int32_t v38;
    Num r48;
    Num r53;
    Num r54;
    Num r55;
    Num r72;
    int32_t v81;
    Num r146;
    Num r197;
    int32_t v206;
    if (self >= 0) {
        r17 = call_f(f_0011DC10, 0x11A748, self);
    } else {
        r17 = call_f(f_0011DB88, 0x11A738);
    }
    if (call(f_00211378, 0x11A754) != 1) {
        if (self >= 0) {
            Num r151 = call_f(f_0011DBF0, 0x11A960, self);
            r146 = r151 * 0.8f + call_f(f_0011DC90, 0x11A96C, self) * 0.2f;
        } else {
            r146 = call_f(f_0011DB60, 0x11A950);
        }
        v38 = 0x3C0000;
        Num r165 = r17;
        int32_t v166 = i32(0x438050);
        Num r167 = r146;
        Num r168 = f32(0x3C4260);
        if (v166 == 0) return ret(v38);
        Num r171 = f32(0x438000);
        Num r173 = f32(0x43800C);
        r54 = r168 + (r171 + f32(0x438004));
        r55 = x0 + (r173 + f32(0x438008));
        r53 = r165 - r168 * 0.5f - r171;
        r48 = r167 + x0 * 0.5f + r173;
        if (call(f_0029DC10, 0x11A9F4, v166) < 8) {
            v206 = i32(0x438054);
        } else {
            Num r194 = max(f32(0x438040) + f32(0x438048), f32(0x438030) + f32(0x438038)) - r54;
            if (!(0.0f < r194)) {
                r197 = f32(0x438034);
            } else {
                r54 += r194;
                r53 -= r194 * 0.5f;
                r197 = f32(0x438034);
            }
            Num r204 = max(f32(0x43803C) + f32(0x43804C), r197 + f32(0x438044)) - r55;
            v206 = i32(0x438054);
            if (0.0f < r204) {
                r55 += r204;
                r48 += r204 * 0.5f;
            }
        }
        call(f_0011C278, 0x11AA94, v206, r53, r48, r54, r55);
        if (call(f_0029DC10, 0x11AA9C, i32(0x438050)) < 8) {
            call(f_0029CA40, 0x11AC0C, i32(0x438050), 3, r53, r48, Num(0.0f));
            call(f_0029CA40, 0x11AC2C, i32(0x438050), 2, r53, Num(r48 - r55 + f32(0x438024)), Num(0.0f));
            Num r336 = f32(0x43802C);
            Num r346 = r55 - r336 - f32(0x438024);
            call(f_0029E138, 0x11AC64, i32(0x438050), 0, -1, r53, Num(r48 - r336), Num(0.0f), Num(f32(0x438010)), r346);
            Num r352 = f32(0x438018);
            v38 = call(f_0029E138, 0x11AC98, i32(0x438050), 1, -1, Num(r53 + r54 - r352), Num(r48 - f32(0x43802C)), Num(0.0f), r352, r346);
            return ret(v38);
        }
    } else {
        if (self >= 0) {
            r29 = call_f(f_0011DC90, 0x11A780, self);
        } else {
            r29 = call_f(f_0011DBC0, 0x11A770);
        }
        v38 = 0x3C0000;
        int32_t v39 = i32(0x438050);
        Num r40 = r29 - 100.0f;
        Num r41 = f32(0x3C4260);
        if (v39 == 0) return ret(v38);
        Num r44 = f32(0x43800C);
        Num r46 = f32(0x438000);
        r48 = r40 + r44;
        r53 = r17 - r41 * 0.5f - r46;
        r54 = r41 + (r46 + f32(0x438004));
        r55 = x0 + (r44 + f32(0x438008));
        if (call(f_0029DC10, 0x11A7E4, v39) < 8) {
            v81 = i32(0x438054);
        } else {
            Num r69 = max(f32(0x438040) + f32(0x438048), f32(0x438030) + f32(0x438038)) - r54;
            if (!(0.0f < r69)) {
                r72 = f32(0x438034);
            } else {
                r54 += r69;
                r53 -= r69 * 0.5f;
                r72 = f32(0x438034);
            }
            Num r79 = max(f32(0x43803C) + f32(0x43804C), r72 + f32(0x438044)) - r55;
            v81 = i32(0x438054);
            if (0.0f < r79) {
                r55 += r79;
                r48 += r79 * 0.5f;
            }
        }
        call(f_0011C278, 0x11A884, v81, r53, r48, r54, r55);
        Num r95 = r53;
        if (call(f_0029DC10, 0x11A88C, i32(0x438050)) < 8) {
            call(f_0029CA40, 0x11A8AC, i32(0x438050), 3, r95, r48, Num(0.0f));
            call(f_0029CA40, 0x11A8CC, i32(0x438050), 2, r53, Num(r48 - r55 + f32(0x438024)), Num(0.0f));
            Num r113 = f32(0x43802C);
            Num r123 = r55 - r113 - f32(0x438024);
            call(f_0029E138, 0x11A904, i32(0x438050), 0, -1, r53, Num(r48 - r113), Num(0.0f), Num(f32(0x438010)), r123);
            Num r129 = f32(0x438018);
            v38 = call(f_0029E138, 0x11A938, i32(0x438050), 1, -1, Num(r53 + r54 - r129), Num(r48 - f32(0x43802C)), Num(0.0f), r129, r123);
            return ret(v38);
        }
    }
    Num r220 = f32(0x438030);
    Num r232 = r48 - r55;
    Num r233 = r53 + r54;
    call(f_0029E138, 0x11AAE4, i32(0x438050), 3, -1, Num(r53 + r220), r48, Num(0.0f), Num(r54 - r220 - f32(0x438038)), Num(f32(0x43802C)));
    Num r237 = f32(0x438040);
    Num r239 = f32(0x438024);
    call(f_0029E138, 0x11AB18, i32(0x438050), 2, -1, Num(r53 + r237), Num(r232 + r239), Num(0.0f), Num(r54 - r237 - f32(0x438048)), r239);
    Num r252 = f32(0x438034);
    call(f_0029E138, 0x11AB4C, i32(0x438050), 0, -1, r53, Num(r48 - r252), Num(0.0f), Num(f32(0x438010)), Num(r55 - r252 - f32(0x438044)));
    Num r267 = f32(0x43803C);
    Num r269 = f32(0x438018);
    call(f_0029E138, 0x11AB80, i32(0x438050), 1, -1, Num(r233 - r269), Num(r48 - r267), Num(0.0f), r269, Num(r55 - r267 - f32(0x43804C)));
    call(f_0029CA40, 0x11AB98, i32(0x438050), 4, r53, r48, Num(0.0f));
    call(f_0029CA40, 0x11ABB4, i32(0x438050), 6, r53, Num(r232 + f32(0x438044)), Num(0.0f));
    call(f_0029CA40, 0x11ABD0, i32(0x438050), 5, Num(r233 - f32(0x438038)), r48, Num(0.0f));
    v38 = call(f_0029CA40, 0x11ABF0, i32(0x438050), 7, Num(r233 - f32(0x438048)), Num(r232 + f32(0x43804C)), Num(0.0f));
    return ret(v38);
}
DECOMP_PORT(0011A700, kDiffNoResult)

static void decomp_0011ACC0(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    int32_t v133;
    int32_t v6;
    Num r140;
    Num r147;
    Num r149;
    int32_t v150;
    Num r26;
    Num r32;
    int32_t i;
    int32_t v40;
    int32_t v52;
    Num r62;
    Num r72;
    Num r84;
    Num r91;
    Num r95;
    Num r99;
    int32_t j;
    int32_t v126;
    int32_t v127;
    v6 = 0x3C4890;
    if (i32(0x3C4B18) != 0) {
        if (self >= 0) {
            r26 = call_f(f_0011DC10, 0x11AD38, self);
        } else {
            r26 = call_f(f_0011DB88, 0x11AD28);
        }
        r32 = 0.0f;
        i = 0;
        if (i32(0x3C4B18) > 0) {
            for (;;) {
                v40 = i32(i * 0x40 + 0x3C48D0);
                if (call(f_00211378, 0x11AD70) < 3) {
                    if (v40 == 0xC) {
                        r62 = 1.5f;
                        goto L11ADF0;
                    }
                    if (v40 >= 0xD) {
                        if (v40 == 0xD) {
                            r62 = 1.8f;
                            goto L11ADF0;
                        }
                        if (v40 == 0xE) goto L11ADE4;
                        v52 = v40;
                    } else {
                        if (v40 == 0xB) goto L11ADE4;
                        v52 = v40;
                    }
                    call(f_00331DF0, 0x11ADE4, 0x3EE568 /* "get_center_item_scale(%d) - not a center (DCIT_) item!" */, v52);
                }
L11ADE4:
                r62 = 1.0f;
L11ADF0:
                ++i;
                r32 += r62;
                if (i >= i32(0x3C4B18)) break;
            }
        }
        r72 = r32 * to_float(i32(0x3C41A4));
        call(f_0011A700, 0x11AE24, self, r72);
        if (call(f_00211378, 0x11AE2C) != 1) {
            if (self >= 0) {
                r99 = call_f(f_0011DBF0, 0x11AE8C, self);
                r95 = r99 * 0.8f + call_f(f_0011DC90, 0x11AE98, self) * 0.2f;
            } else {
                r95 = call_f(f_0011DB60, 0x11AE7C);
            }
            r91 = r95 + r72 * 0.5f;
        } else {
            if (self >= 0) {
                r84 = call_f(f_0011DC90, 0x11AE58, self);
            } else {
                r84 = call_f(f_0011DBC0, 0x11AE48);
            }
            r91 = r84 - 100.0f;
        }
        v6 = i32(0x3C4B18);
        j = 0;
        if (v6 > 0) {
            v126 = 0x3C4898;
            for (;;) {
                v127 = i32(v126 + 0x38);
                if (call(f_00211378, 0x11AF10) < 3) {
                    if (v127 == 0xC) {
                        r140 = 1.5f;
                        goto L11AF8C;
                    }
                    if (v127 >= 0xD) {
                        if (v127 == 0xD) {
                            r140 = 1.8f;
                            goto L11AF8C;
                        }
                        v133 = v127;
                        if (v127 == 0xE) goto L11AF80;
                    } else {
                        v133 = v127;
                        if (v127 == 0xB) goto L11AF80;
                    }
                    call(f_00331DF0, 0x11AF80, 0x3EE568 /* "get_center_item_scale(%d) - not a center (DCIT_) item!" */, v133);
                }
L11AF80:
                r140 = 1.0f;
L11AF8C:
                ++j;
                r147 = r140 * to_float(i32(0x3C41A4));
                r149 = r91 - r147 * 0.5f;
                v150 = call(f_0011A690, 0x11AFAC, i32(v126 + 0x38));
                r91 -= r147;
                call(f_0011B960, 0x11AFCC, v150, 0x14, v126, r140, r26, r149);
                v6 = j < i32(0x3C4B18);
                v126 += 0x40;
                if (v6 == 0) break;
            }
        }
    }
    return ret(v6);
}
DECOMP_PORT(0011ACC0, kDiffNoResult)
