// Race AI: centre and racing lines of a track, and the distances between cars along them.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "panic_guards_141.h"

extern "C" {
void f_00101458(void), f_00101470(void), f_001120D8(void), f_00118CF8(void), f_00119290(void), f_0011E668(void), f_00125388(void);
void f_00128CD0(void), f_00128DB8(void), f_0012A0B8(void), f_0012A260(void), f_0012A270(void), f_0012DB78(void), f_0012DC30(void);
void f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0012E9B0(void), f_00132548(void), f_00132638(void), f_00134D60(void);
void f_00134DD0(void), f_00137A68(void), f_00138288(void), f_001384C0(void), f_00138608(void), f_00138680(void), f_00138728(void);
void f_00138C70(void), f_00138D58(void), f_00138DA0(void), f_00138FE8(void), f_00139038(void), f_001390C0(void), f_00139110(void);
void f_00139120(void), f_00139130(void), f_00139140(void), f_00139260(void), f_001392F0(void), f_00139318(void), f_00139380(void);
void f_00139388(void), f_001393D0(void), f_00139968(void), f_00139B60(void), f_00139E10(void), f_0013A2B0(void), f_0013A3A0(void);
void f_0013A950(void), f_0013AE88(void), f_0013AED0(void), f_0013AF48(void), f_0013B0B8(void), f_0013B130(void), f_0013B210(void);
void f_0013B3B0(void), f_0013B408(void), f_0013B518(void), f_0013B5D0(void), f_0013B610(void), f_0013B698(void), f_0013B868(void);
void f_0013B8B0(void), f_0013B8F8(void), f_0013BBD8(void), f_0013BD18(void), f_0013BD78(void), f_0013BEB8(void), f_0013BF38(void);
void f_0013C0B8(void), f_0013C2E8(void), f_0013C4E0(void), f_0013C9C8(void), f_0013CAE8(void), f_0013CB30(void), f_0013CB70(void);
void f_0013CD90(void), f_0013CE78(void), f_0013CEC8(void), f_0013CEE0(void), f_0013D550(void), f_0013D740(void), f_0013D990(void);
void f_0013D9A8(void), f_0013DCE0(void), f_0013E070(void), f_0013E1B8(void), f_0013E328(void), f_0013E358(void), f_0013E368(void);
void f_0013E418(void), f_0013E420(void), f_0013E428(void), f_0013E430(void), f_0013E470(void), f_0013E478(void), f_0013E480(void);
void f_0013E488(void), f_0013E4A0(void), f_0013E630(void), f_0013EA18(void), f_0013EAF0(void), f_0013EB30(void), f_0013F968(void);
void f_0013F9B8(void), f_0013FA20(void), f_0014C1E0(void), f_00152F20(void), f_00157D90(void), f_00159B10(void), f_0015CD80(void);
void f_0015DA18(void), f_0015DA20(void), f_0015DA38(void), f_0015DA40(void), f_0015DA48(void), f_0015DC00(void), f_0015DCF8(void);
void f_0015DD48(void), f_0015DD68(void), f_0015F7D8(void), f_0015F7E8(void), f_00160498(void), f_001605E8(void), f_00160670(void);
void f_00161280(void), f_00163560(void), f_00163880(void), f_0016F520(void), f_00176768(void), f_001767A8(void), f_00179A08(void);
void f_00179AE8(void), f_0018AA68(void), f_0018AA70(void), f_0018AA80(void), f_001921C8(void), f_001A2FE0(void), f_001BBED0(void);
void f_00211150(void), f_00331DF0(void), f_00331E48(void), f_0039C750(void), f_003A30D0(void), f_003A3BC8(void), f_003A3CC8(void);
void f_003A4D58(void), f_003A5FD0(void), f_003A7068(void), f_003A72D8(void), f_003A738C(void), f_003A74B8(void), f_003A778C(void);
void f_003A78A0(void), f_003A7C70(void), f_003A7E30(void);
}

using namespace decomp_lang;

static void decomp_00137A68(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v52;
    call(f_0013B8B0, 0x137A98, self);
    call(f_0013B8B0, 0x137AA0, self + 0x3C);
    i32(self + 0x7C) = 1;
    i32(self + 0x78) = b;
    int32_t v21 = call(f_00211150, 0x137AAC);
    int32_t v28 = 0;
    if ((i32(v21 + 0x14) & 0x10000) != 0) v28 = call(f_00138728, 0x137ACC, b) != 0;
    int32_t v36 = v28 != 0 ? 0x304 : 0x104;
    if (call(f_0013B610, 0x137AEC, self, v36) != 0) {
        v52 = i32(v21 + 0x14);
    } else if (call(f_0013B610, 0x137B00, self, v36 & 0x204) != 0) {
        v52 = i32(v21 + 0x14);
    } else {
        call(f_00331E48, 0x137B14, 0x3F2D68 /* "ai: Can't load centerline" */);
        v52 = i32(v21 + 0x14);
    }
    if ((v52 & 0x100000) != 0) {
        if (call(f_0013B610, 0x137B30, self + 0x3C, v36 | 0x400) != 0) {
            v52 = i32(v21 + 0x14);
        } else {
            call(f_00331DF0, 0x137B44, 0x3F2D88 /* "ai: no shortcut racing line found, shortcut-race will not fu" */);
            v52 = i32(v21 + 0x14);
        }
    }
    if (((v52 & 0x40000) != 0 || v52 == 0x4214) && call(f_0013B610, 0x137B6C, self + 0x3C, 0x304) == 0) call(f_00331DF0, 0x137B7C, 0x3F2DD0 /* "ai: no backward racing line found, fwd/bwd-race will not fun" */);
    i32(self + 0x38) = call(f_00163560, 0x137B84, i32(self + 0x28));
    i32(self + 0x74) = call(f_00163560, 0x137B90, i32(self + 0x64));
    return ret(self);
}
DECOMP_PORT(00137A68, 0)

static void decomp_00137BB8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    i32(0x3CD0FC) = 0;
    int32_t v19 = call(f_00211150, 0x137C04);
    int32_t v23 = call(f_00125388, 0x137C0C, i32(v19 + 0x40));
    int32_t v26 = i32(v23 + 0x20);
    i32(0x3CD0F0) = call_at(i32(i32(v26) + 0x54), 0x137C24, v26, 0x3F2E18);
    int32_t v40 = call(f_001120D8, 0x137C40, 0x3F2E20, 0);
    int32_t v43 = i32(setup_fix(self + 0x98C));
    i32(0x3CD0F4) = v40;
    i32(0x3CD0F8) = v43;
    if (v43 > 0 && i32(v43 * 0x78 + self - 0x4C) == 0x53) {
        int32_t v58 = i32(0x3CD0F8);
        for (;;) {
            i32(0x3CD0F8) = v58 - 1;
            if (v58 - 1 <= 0) break;
            int32_t v66 = i32(v58 * 0x78 + self - 0xC4);
            v58 = i32(0x3CD0F8);
            if (v66 != 0x53) break;
        }
    }
    call(f_0015F7E8, 0x137CDC, self + 0x2C);
    call(f_0015DD68, 0x137CE4);
    f32(0x3CD0E0) = 13.333333f;
    Num r85 = call_f(f_00138D58, 0x137D04, 0x3F2E28 /* "greenflag_lon" */, Num(-1.0f));
    f32(0x3CD0E4) = r85;
    if (r85 < 0.0f) {
        Num r90 = call_f(f_0013AE88, 0x137D24);
        f32(0x3CD0E4) = r90 - call_f(f_00138D58, 0x137D3C, 0x3F2E38 /* "flag_offset" */, Num(350.0f)) * 0.305f;
    }
    Num r106 = call_f(f_0013AE88, 0x137D60);
    Num r113 = call_f(f_00138D58, 0x137D74, 0x3F2E48 /* "rtt_greenflag_lon" */, Num(r106 * 0.5f));
    int32_t v114 = i32(setup_fix(self + 0x9A4));
    f32(0x3CD0E8) = r113;
    if (v114 == 0x2210C) f32(0x3CD0E4) = call_f(f_0013AE88, 0x137D90) * 0.95f;
    int32_t i = 0;
    call(f_00211150, 0x137DB0);
    int32_t v129 = 0;
    call(f_0013E488, 0x137DBC);
    call(f_0013CB70, 0x137DC4, i32(0x3CD0F8));
    int32_t v137 = call(f_00211150, 0x137DCC);
    call(f_0013EA18, 0x137DD4, v137);
    call(f_0013E418, 0x137DDC);
    int32_t v147 = i32(0x3CD0F8);
    i32(0x3CD108) = 0;
    i32(0x3CD104) = (v147 + (int32_t)((uint32_t)v147 >> 0x1F)) >> 1;
    call(f_00160498, 0x137E04, v147);
    int32_t v157 = i32(setup_fix(self + 0x98C));
    if (v157 > 0) {
        int32_t v160 = 0xA1800;
        int32_t v163 = self + 0x2C;
        for (;;) {
            int32_t v164 = i32(v163);
            if (v164 != 0x53) {
                v129 = v164 == 0x54 ? 1 : v129;
                int32_t v169 = call(f_0012E870, 0x137E44, 0x80, 0x3F2E60 /* "AI::AICarInfo" */);
                i32(v160) = call(f_00137A68, 0x137E50, v169, i);
                v157 = i32(setup_fix(self + 0x98C));
            }
            ++i;
            v160 += 4;
            v163 += 0x78;
            if (i >= v157) break;
        }
    }
    call(f_0013EAF0, 0x137E74);
    call(f_0013EB30, 0x137E7C);
    call(f_0015DA48, 0x137E84);
    if (v129 == 0) {
        i32(0x3CD100) = 1;
    } else {
        i32(0x3CD100) = 1;
    }
    return ret(1);
}
DECOMP_PORT(00137BB8, kDiffNoResult)

static void decomp_00137ED8(void) {
    Frame frame(0x40);
    int32_t v21;
    int32_t v26;
    int32_t v31;
    int32_t v36;
    int32_t v7 = 0x81;
    call(f_0015DA40, 0x137EF8);
    call(f_0015F7D8, 0x137F00);
    int32_t v15 = 0xA1800;
    for (;;) {
        int32_t v16 = i32(v15);
        if (v16 == 0) {
            v21 = i32(v15 + 4);
        } else {
            call(f_00139038, 0x137F1C, v16, 3);
            i32(v15) = 0;
            v21 = i32(v15 + 4);
        }
        if (v21 == 0) {
            v26 = i32(v15 + 8);
        } else {
            call(f_00139038, 0x137F34, v21, 3);
            i32(v15 + 4) = 0;
            v26 = i32(v15 + 8);
        }
        if (v26 == 0) {
            v31 = i32(v15 + 0xC);
        } else {
            call(f_00139038, 0x137F4C, v26, 3);
            i32(v15 + 8) = 0;
            v31 = i32(v15 + 0xC);
        }
        if (v31 == 0) {
            v36 = i32(v15 + 0x10);
        } else {
            call(f_00139038, 0x137F64, v31, 3);
            i32(v15 + 0xC) = 0;
            v36 = i32(v15 + 0x10);
        }
        if (v36 == 0) {
            v7 -= 5;
        } else {
            call(f_00139038, 0x137F7C, v36, 3);
            i32(v15 + 0x10) = 0;
            v7 -= 5;
        }
        v15 += 0x14;
        if (v7 < 0) {
            i32(0x3CD0F0) = 0;
            i32(0x3CD0F4) = 0;
            call(f_0013E420, 0x137F9C);
            call(f_0013CB30, 0x137FA4);
            return tail(frame, f_0013E480);
        }
    }
}
DECOMP_PORT(00137ED8, kDiffNoResult)

static void decomp_00137FC0(void) {
    Frame frame(0x50);
    int32_t v20;
    int32_t v29;
    int32_t v38;
    int32_t v47;
    int32_t v5 = 0x81;
    int32_t v9 = 0xA1800;
    for (;;) {
        int32_t v11 = i32(v9);
        if (v11 == 0) {
            v20 = i32(v9 + 4);
        } else {
            call(f_00139130, 0x137FFC, i32(v11 + 0x78));
            call(f_0015DA20, 0x138004);
            i32(v11 + 0x7C) = 1;
            v20 = i32(v9 + 4);
        }
        if (v20 == 0) {
            v29 = i32(v9 + 8);
        } else {
            call(f_00139130, 0x13801C, i32(v20 + 0x78));
            call(f_0015DA20, 0x138024);
            i32(v20 + 0x7C) = 1;
            v29 = i32(v9 + 8);
        }
        if (v29 == 0) {
            v38 = i32(v9 + 0xC);
        } else {
            call(f_00139130, 0x13803C, i32(v29 + 0x78));
            call(f_0015DA20, 0x138044);
            i32(v29 + 0x7C) = 1;
            v38 = i32(v9 + 0xC);
        }
        if (v38 == 0) {
            v47 = i32(v9 + 0x10);
        } else {
            call(f_00139130, 0x13805C, i32(v38 + 0x78));
            call(f_0015DA20, 0x138064);
            i32(v38 + 0x7C) = 1;
            v47 = i32(v9 + 0x10);
        }
        if (v47 == 0) {
            v5 -= 5;
        } else {
            call(f_00139130, 0x13807C, i32(v47 + 0x78));
            call(f_0015DA20, 0x138084);
            i32(v47 + 0x7C) = 1;
            v5 -= 5;
        }
        v9 += 0x14;
        if (v5 < 0) return tail(frame, f_0015DC00);
    }
}
DECOMP_PORT(00137FC0, kDiffNoResult)

static void decomp_001380B0(void) {
    Frame frame(0x50);
    int32_t v21;
    int32_t i = 0;
    if (i32(0x3CD0F8) <= 0) {
        v21 = i32(kRaceTick);
    } else {
        for (;;) {
            int32_t v15 = i32(i * 4 + 0xA1800);
            int32_t v16 = i32(0x3CD0F8);
            if (v15 != 0) {
                call(f_00138FE8, 0x138104, v15);
                v16 = i32(0x3CD0F8);
            }
            ++i;
            if (i >= v16) {
                v21 = i32(kRaceTick);
                break;
            }
        }
    }
    if ((v21 & 1) != 0) call(f_00139110, 0x13813C);
    call(f_0015DCF8, 0x138144);
    call(f_0013E430, 0x13814C);
    call(f_001605E8, 0x138154);
    return tail(frame, f_0013E478);
}
DECOMP_PORT(001380B0, kDiffNoResult)

static void decomp_00138170(void) {
    return tail(f_00139120);
}
DECOMP_PORT(00138170, kDiffNoResult)

static void decomp_00138178(void) {
    Frame frame(0x30);
    const Num x0 = arg_f(0);
    Num r53;
    Num r42;
    Num r44;
    if (!(x0 < 0.0f)) {
        r44 = x0;
    } else {
        if (((call(f_001767A8, 0x1381A0) >> 8) & 1) == 0) {
            r42 = 4.0f;
        } else {
            int32_t v14 = 0;
            if (((call(f_001767A8, 0x1381B8) >> 8) & 1) != 0) v14 = i32(0x3CD100) == 0;
            int32_t v25 = i32(0x3CD0F8);
            r42 = to_float(v14) * f32(0x3EB1FC) + 4.0f + to_float((v25 + (int32_t)((uint32_t)(v25 + 1) >> 0x1F) + 1) >> 1) * f32(0x3EB200);
        }
        r44 = r42;
    }
    Num r46 = f32(0x3CD0E0);
    if ((call(f_001767A8, 0x13824C) & 0x800) == 0) {
        r53 = f32(0x3CD0E4);
    } else {
        r53 = f32(0x3CD0E8);
    }
    return ret_f(r53 - r44 * r46, 0x3D0000);
}
DECOMP_PORT(00138178, kDiffFloatRet | kDiffNoResult)

// DriverFactoryCreate
static void decomp_00138288(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v49;
    int32_t v25;
    if (self == 0x18000215) {
        v25 = call(f_0014C1E0, 0x13841C);
    } else {
        if ((uint32_t)0x18000215 < (uint32_t)self) {
            if ((uint32_t)0x18802221 < (uint32_t)self) {
                if (self == 0x18882207) goto L138434;
                if ((uint32_t)0x18882207 < (uint32_t)self) {
                    if (self == 0x18882211) goto L138434;
                    goto L1384A4;
                }
                if (self != 0x18882201) goto L1384A4;
            } else {
                if ((uint32_t)self >= (uint32_t)0x18802220) goto L138434;
                if (self == 0x18800216) {
                    v25 = call(f_00157D90, 0x13845C);
                    return ret(v25);
                }
                if ((uint32_t)0x18800216 >= (uint32_t)self) {
                    if (self != 0x1800421C) goto L1384A4;
                    v25 = call(f_00161280, 0x13848C);
                    return ret(v25);
                }
                if (self != 0x1880221E) goto L1384A4;
            }
            v25 = call(f_0013FA20, 0x13840C);
            return ret(v25);
L138434:
            v25 = call(f_0013F9B8, 0x13843C);
            return ret(v25);
        }
        if (self == 0x880421A) {
            v25 = call(f_00159B10, 0x13846C);
            return ret(v25);
        }
        if ((uint32_t)0x880421A < (uint32_t)self) {
            if (self != 0x9002223) {
                if ((uint32_t)0x9002223 < (uint32_t)self) {
                    if (self != 0xC00011B) goto L1384A4;
                    v25 = call(f_0015CD80, 0x13847C);
                    return ret(v25);
                }
                if (self != 0x8882213) goto L1384A4;
                v25 = call(f_0013F968, 0x13844C);
                return ret(v25);
            }
        } else {
            if (self == 0x8000217) {
                v25 = call(f_00152F20, 0x13842C);
                return ret(v25);
            }
            if ((uint32_t)0x8000217 < (uint32_t)self) {
                if (self != 0x8000226) goto L1384A4;
                v25 = call(f_0016F520, 0x13849C);
                return ret(v25);
            }
            if (self != 0x4214) goto L1384A4;
        }
        v49 = call(f_0012E870, 0x1383F4, 0x2CC, 0x3F2ED0 /* "AIDriver" */);
        v25 = call(f_001921C8, 0x1383FC, v49);
        return ret(v25);
L1384A4:
        call(f_00331E48, 0x1384AC, 0x3F2EE0 /* "WARNING: No arena driver for type 0x%x" */, self);
        v25 = call(f_00138680, 0x1384B4);
    }
    return ret(v25);
}
DECOMP_PORT(00138288, 0)

static void decomp_001384C0(void) {
    Frame frame(0x20);
    int32_t v16;
    int32_t v4 = call(f_00176768, 0x1384D4);
    int32_t v8 = call(f_00179AE8, 0x1384DC);
    if ((u8(v8 + 0xD8) & 4) == 0) {
        int32_t v17 = i32(v4 + 0x14);
        if ((v17 & 0x100) == 0) {
            if ((v17 & 0x200) == 0) {
                v16 = call(f_00138680, 0x138548);
            } else {
                v16 = call(f_00138288, 0x138538, v17);
            }
        } else {
            int32_t v22 = call(f_0012E870, 0x138514, 0x2CC, 0x3F2ED0 /* "AIDriver" */);
            v16 = call(f_001921C8, 0x13851C, v22);
        }
    } else {
        v16 = call(f_00138608, 0x1384F4);
    }
    int32_t v39 = call(f_0012E870, 0x13855C, 0x1C34, 0x3F2F08 /* "LocalCar (ai)" */);
    return ret(call(f_001A2FE0, 0x138568, v39, v16));
}
DECOMP_PORT_INSIDE(001384C0, 0)

static void decomp_00138578(void) {
    Frame frame(0x10);
    call(f_00119290, 0x13858C, 0x446CB8);
    Num r10 = f32(0x3F0FF4);
    f32(0x446CB0) = r10;
    f32(0x446CB4) = r10;
    return ret_f(r10, 0x440000);
}
DECOMP_PORT(00138578, kDiffFloatRet)

static void decomp_001385B0(void) {
    Frame frame(0x10);
    Num r16;
    int32_t v6 = call(f_00138C70, 0x1385C8, 0x3F2F38 /* "rtt_pack_lon" */, 0);
    if (v6 == 0) {
        r16 = -10.0f;
    } else {
        uint64_t v11 = call_wide(f_003A4D58, 0x1385D8, v6);
        call(f_003A30D0, 0x1385E0, v11);
        v6 = result();
        r16 = result_f();
    }
    return ret_f(r16, v6);
}
DECOMP_PORT(001385B0, kDiffFloatRet | kDiffNoResult)

static void decomp_001385F8(void) {
    return ret(i32(0x3CD0F8));
}
DECOMP_PORT(001385F8, 0)

static void decomp_00138608(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x138620, 0xC, 0x3F2F28 /* "ParkDriver" */);
    i32(v6) = 0x3F2F48;
    i32(v6 + 4) = 1;
    return ret(v6);
}
DECOMP_PORT(00138608, 0)

static void decomp_00138648(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x138660, 0xC, 0x3F2F28 /* "ParkDriver" */);
    i32(v6) = 0x3F2F48;
    i32(v6 + 4) = 0;
    return ret(v6);
}
DECOMP_PORT(00138648, 0)

static void decomp_00138680(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x138698, 4, 0x3F2F18 /* "NullDriver" */);
    i32(v6) = 0x3F2FB0;
    return ret(v6);
}
DECOMP_PORT(00138680, 0)

static void decomp_001386B8(void) {
    Frame frame(0x10);
    return ret(call(f_001384C0, 0x1386C8));
}
DECOMP_PORT(001386B8, 0)

static void decomp_001386D8(void) {
    Frame frame(0x10);
    return ret(call(f_001384C0, 0x1386E8));
}
DECOMP_PORT(001386D8, 0)

static void decomp_001386F8(void) {
    Frame frame(0x10);
    int32_t v6 = call(f_0012E870, 0x138710, 0x2CC, 0x3F2ED0 /* "AIDriver" */);
    return ret(call(f_001921C8, 0x138718, v6));
}
DECOMP_PORT(001386F8, 0)

static void decomp_00138728(void) {
    const int32_t self = arg(0);
    return ret((self ^ 1) & 1);
}
DECOMP_PORT(00138728, 0)

static void decomp_00138738(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = 0;
    if ((i32(b + 0x14) & 0x10000) != 0) v7 = call(f_00138728, 0x13875C, self) != 0;
    return ret((v7 == 0 ? 0x104 : 0x304) & 0x204);
}
DECOMP_PORT(00138738, 0)

static void decomp_00138780(void) {
    return ret(1);
}
DECOMP_PORT(00138780, 0)

static void decomp_00138788(void) {
    int32_t v1 = i32(0x3CD108);
    if (v1 > 0) i32(0x3CD108) = v1 - 1;
    return ret(v1 - 1);
}
DECOMP_PORT(00138788, 0)

static void decomp_001387A8(void) {
    int32_t v2 = i32(0x3CD108);
    if (v2 >= i32(0x3CD104)) return ret(0);
    i32(0x3CD108) = v2 + 1;
    return ret(1);
}
DECOMP_PORT(001387A8, 0)

static void decomp_001387D8(void) {
    Frame frame(0x20);
    Num r36;
    int32_t v8 = (call(f_001767A8, 0x1387E8) >> 8) & 1;
    if (v8 == 0) {
        r36 = 4.0f;
    } else {
        int32_t v9 = 0;
        if (((call(f_001767A8, 0x138800) >> 8) & 1) != 0) v9 = i32(0x3CD100) == 0;
        int32_t v20 = i32(0x3CD0F8);
        v8 = (v20 + (int32_t)((uint32_t)(v20 + 1) >> 0x1F) + 1) >> 1;
        r36 = to_float(v9) * f32(0x3EB1FC) + 4.0f + to_float(v8) * f32(0x3EB200);
    }
    return ret_f(r36, v8);
}
DECOMP_PORT(001387D8, kDiffFloatRet | kDiffNoResult)

static void decomp_00138890(void) {
    // reads register 2 on entry: v2
    return ret_f(4.0f);
}
DECOMP_PORT(00138890, kDiffFloatRet)

static void decomp_001388A0(void) {
    Frame frame(0x20);
    int32_t v4 = 0;
    if (((call(f_001767A8, 0x1388B4) >> 8) & 1) != 0) v4 = i32(0x3CD100) == 0;
    int32_t v15 = i32(0x3CD0F8);
    int32_t v27 = (v15 + (int32_t)((uint32_t)(v15 + 1) >> 0x1F) + 1) >> 1;
    return ret_f(to_float(v4) * f32(0x3EB1FC) + 4.0f + to_float(v27) * f32(0x3EB200), v27);
}
DECOMP_PORT(001388A0, kDiffFloatRet)

static void decomp_00138938(void) {
    Frame frame(0x20);
    int32_t v4 = 0;
    if (((call(f_001767A8, 0x13894C) >> 8) & 1) != 0) v4 = i32(0x3CD100) == 0;
    return ret(v4);
}
DECOMP_PORT(00138938, 0)

static void decomp_00138978(void) {
    Frame frame(0x10);
    Num r9;
    if ((call(f_001767A8, 0x138988) & 0x800) == 0) {
        r9 = f32(0x3CD0E4);
    } else {
        r9 = f32(0x3CD0E8);
    }
    return ret_f(r9, 0x3D0000);
}
DECOMP_PORT(00138978, kDiffFloatRet | kDiffNoResult)

static void decomp_001389B0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v18;
    if (self >= 0) {
        int32_t v8 = -1;
        if ((uint32_t)self < (uint32_t)0x14) {
            int32_t car = call(f_00179A08, 0x1389D8, self);
            v8 = i32(car + 0x248);
            if (v8 >= 0) {
                call(f_003A7068, 0x1389F0, b, 0x3F2EA8 /* "#%3d" */, v8);
                v18 = b;
                return ret(v18);
            }
        }
        int32_t v22 = v8 < -19;
        if (v8 == -20) {
            int32_t v40 = i8(0x3F2EBC);
            i32(b) = i32(0x3F2EB8 /* "#GST" */);
            i8(b + 4) = v40;
            v18 = b;
            return ret(v18);
        }
        if (v22 == 0) {
            if (v8 == -10) {
                int32_t v36 = i8(0x3F2EB4);
                i32(b) = i32(0x3F2EB0 /* "#PCE" */);
                i8(b + 4) = v36;
                v18 = b;
                return ret(v18);
            }
        } else if (v8 == -30) {
            int32_t v30 = i8(0x3F2EC4);
            i32(b) = i32(0x3F2EC0 /* "#WRK" */);
            i8(b + 4) = v30;
            v18 = b;
            return ret(v18);
        }
    }
    int32_t v43 = i8(0x3F2ECC);
    i32(b) = i32(0x3F2EC8);
    i8(b + 4) = v43;
    v18 = b;
    return ret(v18);
}
DECOMP_PORT(001389B0, 0)

static void decomp_00138AD8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14;
    if (self < 0) {
        if (self == -20) {
            int32_t v38 = i8(0x3F2EBC);
            i32(b) = i32(0x3F2EB8 /* "#GST" */);
            i8(b + 4) = v38;
            v14 = b;
        } else {
            if (self >= -19) {
                if (self == -10) {
                    int32_t v31 = i8(0x3F2EB4);
                    i32(b) = i32(0x3F2EB0 /* "#PCE" */);
                    i8(b + 4) = v31;
                    v14 = b;
                    return ret(v14);
                }
            } else if (self == -30) {
                int32_t v25 = i8(0x3F2EC4);
                i32(b) = i32(0x3F2EC0 /* "#WRK" */);
                i8(b + 4) = v25;
                v14 = b;
                return ret(v14);
            }
            int32_t v34 = i8(0x3F2ECC);
            i32(b) = i32(0x3F2EC8);
            i8(b + 4) = v34;
            v14 = b;
        }
    } else {
        call(f_003A7068, 0x138B00, b, 0x3F2EA8 /* "#%3d" */, self);
        v14 = b;
    }
    return ret(v14);
}
DECOMP_PORT(00138AD8, 0)

static void decomp_00138BE0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v8;
    if ((uint32_t)self >= (uint32_t)0x14) {
        v8 = -1;
    } else {
        int32_t car = call(f_00179A08, 0x138BF8, self);
        v8 = i32(car + 0x248);
    }
    return ret(v8);
}
DECOMP_PORT(00138BE0, 0)

static void decomp_00138C10(void) {
    Frame frame(0x10);
    Num r16;
    int32_t v6 = call(f_00138C70, 0x138C28, 0x3F2E98 /* "pit_over" */, 0);
    if (v6 == 0) {
        r16 = 1.5250001f;
    } else {
        uint64_t v11 = call_wide(f_003A4D58, 0x138C38, v6);
        call(f_003A30D0, 0x138C40, v11);
        v6 = result();
        r16 = result_f();
    }
    return ret_f(r16, v6);
}
DECOMP_PORT(00138C10, kDiffFloatRet)

static void decomp_00138C60(void) {
    return ret_f(f32(0x3CD0E0), 0x3D0000);
}
DECOMP_PORT(00138C60, kDiffFloatRet | kDiffNoResult)

static void decomp_00138C70(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v24;
    int32_t v8 = i32(0x3CD0F0);
    if (v8 != 0) {
        int32_t v16 = call_at(i32(i32(v8) + 0xC), 0x138CA8, v8, self);
        int32_t v19 = i32(0x3CD0F0);
        if (v16 != 0) {
            v24 = call_at(i32(i32(v19) + 0x14), 0x138CC0, v19, self);
            return ret(v24);
        }
    }
    int32_t v29 = i32(0x3CD0F4);
    if (v29 == 0) {
        v24 = b;
    } else {
        v24 = call_at(i32(i32(v29) + 0x18), 0x138CE8, v29, self, b);
    }
    return ret(v24);
}
DECOMP_PORT(00138C70, 0)

static void decomp_00138D10(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v8 = call(f_00138C70, 0x138D28, self, 0);
    if (v8 == 0) {
        v17 = b;
    } else {
        v17 = call(f_003A72D8, 0x138D3C, v8, 0x3F2E90 /* "yes" */) == 0;
    }
    return ret(v17);
}
DECOMP_PORT(00138D10, 0)

static void decomp_00138D58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v8 = call(f_00138C70, 0x138D70, self, 0);
    Num r11 = x0;
    if (v8 != 0) {
        uint64_t v13 = call_wide(f_003A4D58, 0x138D80, v8);
        call(f_003A30D0, 0x138D88, v13);
        v8 = result();
        r11 = result_f();
    }
    return ret_f(r11, v8);
}
DECOMP_PORT(00138D58, kDiffFloatRet)

static void decomp_00138DA0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v21;
    Num r23;
    int32_t v12 = 0x3F2E80 /* "pit_side" */;
    if ((self != 0 ? self : 1) == 2) v12 = call(f_00138C70, 0x138DDC, 0x3F2E70 /* "pit_side_2" */, 0) != 0 ? 0x3F2E70 /* "pit_side_2" */ : v12;
    call(f_00138D58, 0x138DF0, v12, Num(1.0f));
    v21 = result();
    r23 = result_f();
    return ret_f(r23, v21);
}
DECOMP_PORT(00138DA0, kDiffFloatRet | kDiffNoResult)

static void decomp_00138E08(void) {
    return ret(i32(kRaceTick) & 1);
}
DECOMP_PORT(00138E08, 0)

static void decomp_00138E18(void) {
    Frame frame(0x10);
    call(f_0013E470, 0x138E28);
    call(f_0013E428, 0x138E30);
    call(f_0015DD48, 0x138E38);
    call(f_00160670, 0x138E40);
    call(f_0013CAE8, 0x138E48);
    call(f_0015DA38, 0x138E50);
    i32(0x3CD108) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(00138E18, kDiffNoResult)

static void decomp_00138E68(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00138E68, kDiffNoResult)

static void decomp_00138E70(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_003A5FD0, 0x138E84, self, 0xEE, 0xC4));
}
DECOMP_PORT(00138E70, 0)

static void decomp_00138E90(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b == 0) return ret(i32(i32(self * 4 + 0xA1800) + 0x38));
    return ret(i32(i32(self * 4 + 0xA1800) + 0x74));
}
DECOMP_PORT(00138E90, 0)

static void decomp_00138EC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = i32(self * 4 + 0xA1800);
    return ret(b == 0 ? v5 : v5 + 0x3C);
}
DECOMP_PORT(00138EC8, 0)

static void decomp_00138EE8(void) {
    i32(0x3CD0F0) = 0;
    i32(0x3CD0F4) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(00138EE8, 0)

static void decomp_00138F00(void) {
    Frame frame(0x20);
    int32_t v5 = call(f_00211150, 0x138F14);
    int32_t v9 = call(f_00125388, 0x138F1C, i32(v5 + 0x40));
    int32_t v12 = i32(v9 + 0x20);
    i32(0x3CD0F0) = call_at(i32(i32(v12) + 0x54), 0x138F34, v12, 0x3F2E18);
    int32_t v25 = call(f_001120D8, 0x138F4C, 0x3F2E20, 0);
    i32(0x3CD0F4) = v25;
    return ret(v25);
}
DECOMP_PORT(00138F00, 0)

static void decomp_00138F60(void) {
    i32(0x3CD100) = 1;
    return ret(1);
}
DECOMP_PORT(00138F60, 0)

static void decomp_00138F70(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = 0;
    if ((i32(b + 0x14) & 0x10000) != 0) v7 = call(f_00138728, 0x138F94, self) != 0;
    return ret(v7 != 0 ? 0x304 : 0x104);
}
DECOMP_PORT(00138F70, 0)

static void decomp_00138FB0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = 0;
    if ((i32(b + 0x14) & 0x10000) != 0) v7 = call(f_00138728, 0x138FD4, self) != 0;
    return ret(v7);
}
DECOMP_PORT(00138FB0, 0)

static void decomp_00138FE8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    if (i32(self + 0x7C) == 0) {
        call(f_00139140, 0x13901C, i32(self + 0x78));
    } else {
        call(f_00139130, 0x13900C, i32(self + 0x78));
    }
    i32(self + 0x7C) = 0;
    return tail(frame, f_0015DA18);
}
DECOMP_PORT(00138FE8, kDiffNoResult)

static void decomp_00139038(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v7 = i32(self + 0x38);
    if (v7 != 0) call(f_00163880, 0x139060, v7);
    int32_t v13 = i32(self + 0x74);
    if (v13 == 0) {
        v17 = self + 0x3C;
    } else {
        call(f_00163880, 0x139074, v13);
        v17 = self + 0x3C;
    }
    call(f_001390C0, 0x139080, v17, 2);
    call(f_001390C0, 0x13908C, self, 2);
    int32_t v27 = b & 1;
    if (v27 == 0) return ret(v27);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00139038, kDiffNoResult)

static void decomp_001390C0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_00139318, 0x1390E0, self, 2);
    if ((b & 1) == 0) return ret(v10);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(001390C0, kDiffNoResult)

static void decomp_00139110(void) {
    return tail(f_0013C4E0, i32(0x3CD174));
}
DECOMP_PORT(00139110, kDiffNoResult)

static void decomp_00139120(void) {
    return tail(f_0013C2E8, i32(0x3CD174));
}
DECOMP_PORT(00139120, kDiffNoResult)

static void decomp_00139130(void) {
    const int32_t self = arg(0);
    return tail(f_0013CE78, i32(0x3CD174), self);
}
DECOMP_PORT(00139130, kDiffNoResult)

static void decomp_00139140(void) {
    const int32_t self = arg(0);
    return tail(f_0013C0B8, i32(0x3CD174), self);
}
DECOMP_PORT(00139140, kDiffNoResult)

static void decomp_00139150(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4) == 0 ? 0 : 0x100);
}
DECOMP_PORT(00139150, 0)

static void decomp_00139160(void) {
    return ret(0);
}
DECOMP_PORT(00139160, 0)

static void decomp_00139168(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139168, 0)

static void decomp_00139170(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139170, 0)

static void decomp_00139178(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139178, 0)

static void decomp_00139180(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139180, 0)

static void decomp_00139188(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0018AA68, 0x1391B0, i32(self + 8), Num(1.0f));
    call(f_0018AA70, 0x1391BC, i32(self + 8), Num(0.0f));
    return tail(frame, f_0018AA80, i32(self + 8), Num(0.0f));
}
DECOMP_PORT(00139188, 0)

static void decomp_001391D8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001391D8, 0)

static void decomp_001391E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 8) = b;
    return;
}
DECOMP_PORT(001391E0, 0)

static void decomp_001391E8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x10), 0x139200, self));
}
DECOMP_PORT(001391E8, 0)

static void decomp_00139210(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00139260, self, b);
}
DECOMP_PORT(00139210, 0)

static void decomp_00139218(void) {
    return ret(0);
}
DECOMP_PORT(00139218, 0)

static void decomp_00139220(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139220, 0)

static void decomp_00139228(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139228, 0)

static void decomp_00139230(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139230, 0)

static void decomp_00139238(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139238, 0)

static void decomp_00139240(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139240, 0)

static void decomp_00139248(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139248, 0)

static void decomp_00139250(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139250, 0)

static void decomp_00139258(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00139260, self, b);
}
DECOMP_PORT(00139258, 0)

static void decomp_00139260(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001392F0, self, b);
}
DECOMP_PORT(00139260, 0)

static void decomp_00139268(void) {
    return ret(0);
}
DECOMP_PORT(00139268, 0)

static void decomp_00139270(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139270, 0)

static void decomp_00139278(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139278, 0)

static void decomp_00139280(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139280, 0)

static void decomp_00139288(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139288, 0)

static void decomp_00139290(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139290, 0)

static void decomp_00139298(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00139298, 0)

static void decomp_001392A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001392A0, 0)

static void decomp_001392A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001392A8, 0)

static void decomp_001392B0(void) {
    return ret(0);
}
DECOMP_PORT(001392B0, 0)

static void decomp_001392B8(void) {
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    // reads register 2 on entry: v2
    i32(e) = 0;
    i32(d) = 0;
    return;
}
DECOMP_PORT(001392B8, 0)

static void decomp_001392C8(void) {
    return ret(0);
}
DECOMP_PORT(001392C8, 0)

static void decomp_001392D0(void) {
    return ret(0);
}
DECOMP_PORT(001392D0, 0)

static void decomp_001392D8(void) {
    return ret(0);
}
DECOMP_PORT(001392D8, 0)

static void decomp_001392E0(void) {
    return tail(f_00331DF0, 0x3F2D18 /* "idriver: SetCar not overridden" */);
}
DECOMP_PORT(001392E0, 0)

static void decomp_001392F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F3018;
    if ((b & 1) == 0) return ret(0x3F3018);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(001392F0, 0)

static void decomp_00139318(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x34) = 0x3F32A0;
    if (i32(self + 0x2C) != 0) {
        call(f_0013DCE0, 0x13934C, self + 0x2C);
        i32(self + 0x2C) = 0;
    }
    int32_t v16 = b & 1;
    if (v16 == 0) return ret(v16);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(00139318, 0)

static void decomp_00139380(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00139B60, self, b);
}
DECOMP_PORT(00139380, kDiffNoResult)

static void decomp_00139388(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    i32(self) = d;
    i32(self + 4) = 0;
    call(f_00139968, 0x1393B4, self, b, c, self);
    return tail(frame, f_00139B60, self, b);
}
DECOMP_PORT(00139388, kDiffNoResult)

static void decomp_001393D0(void) {
    Frame frame(0x180);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v4;
    int32_t v6;
    int32_t v22;
    Num r23;
    int32_t v25;
    Num r27;
    Num r28;
    Num r30;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v41;
    Num r45;
    Num r47;
    Num r51;
    int32_t v53;
    int32_t v54;
    int32_t i;
    uint64_t v60;
    uint64_t v65;
    int32_t v77;
    int32_t v78;
    uint64_t v81;
    uint64_t v87;
    int32_t v91;
    int32_t v101;
    int32_t v103;
    int32_t v105;
    int32_t v106;
    int32_t v108;
    int32_t v109;
    int32_t v110;
    int32_t v112;
    int32_t v114;
    int32_t v117;
    Num r120;
    int32_t j;
    int32_t v123;
    int32_t v124;
    Num r127;
    int32_t v128;
    Num r135;
    Num r138;
    Num r145;
    int32_t v148;
    int32_t v149;
    uint64_t v155;
    uint64_t v160;
    int32_t v174;
    int32_t v178;
    int32_t k;
    int32_t v180;
    Num r183;
    Num r184;
    Num r187;
    int32_t v189;
    int32_t v191;
    Num r195;
    int32_t v199;
    int32_t v200;
    int32_t v202;
    int32_t v203;
    int32_t v205;
    int32_t v206;
    int32_t v207;
    int32_t v208;
    int32_t v212;
    int32_t v213;
    int32_t v218;
    int32_t v221;
    int32_t v225;
    int32_t v240;
    int32_t v241;
    v4 = 0;
    v6 = 3;
    i32(frame.sp + 4) = 0;
    v22 = i32(self + 0x2C);
    r23 = f32(b);
    i32(frame.sp + 0xC0) = c;
    v25 = i32(v22 + 0x20);
    i32(frame.sp + 0xC4) = 1;
    r27 = f32(b + 4);
    r28 = r23 - f32(v25);
    i32(frame.sp) = 0;
    f32(frame.sp + 0x50) = r28;
    r30 = r27 - f32(v25 + 4);
    f32(frame.sp + 0x54) = r30;
    if (0.0f <= r28 * f32(v25 + 8) + r30 * f32(v25 + 0xC)) v4 = v25;
    v36 = i32(self + 8);
    v37 = 0;
    if (v36 == 0) {
        v41 = i32(v25 + 0x14);
    } else {
        v38 = i32(v25 + 0x38);
        if (v38 == 0) {
            v41 = i32(v25 + 0x14);
        } else {
            v39 = i32(v38);
            for (;;) {
                if (v39 != 0) {
                    v38 = i32(v38 + 4);
                } else {
                    if (i32(v38 + 8) == v36) {
                        v41 = i32(v38 + 0xC);
                        break;
                    }
                    v38 = i32(v38 + 4);
                }
                if (v38 == 0) {
                    v41 = i32(v25 + 0x14);
                    break;
                }
                v39 = i32(v38);
            }
        }
    }
    i32(frame.sp + 0xC8) = frame.sp + 4;
L1394C8:
    for (;;) {
        r45 = r23 - f32(v41);
        f32(frame.sp + 0x60) = r45;
        r47 = r27 - f32(v41 + 4);
        f32(frame.sp + 0x64) = r47;
        r51 = r45 * f32(v41 + 8) + r47 * f32(v41 + 0xC);
        if (v4 != 0) {
            v53 = v37 < 0x10;
            if (r51 < 0.0f) {
                v54 = i32(frame.sp + 0xC8);
                if (v53 != 0) {
                    i32(frame.sp) = v37 + 1;
                    i32(v54 + v37 * 4) = v4;
                    if (v53 != 0) {
                        v37 = i32(frame.sp);
                        goto L1395CC;
                    }
                }
                i = 0;
                v60 = call_wide(f_003A3CC8, 0x139534, Num(f32(b)));
                v65 = call_wide(f_003A3CC8, 0x139540, Num(f32(b + 4)));
                call(f_00331E48, 0x139554, 0x3F30A8 /* "ideal: match inf tri overflow at %.2f, %.2f" */, v60, v65);
                v37 = i32(frame.sp);
                if (v37 <= 0) {
                    v22 = i32(self + 0x2C);
                } else {
                    v77 = i * 4;
                    for (;;) {
                        v78 = frame.sp + v77 + 4;
                        v81 = call_wide(f_003A3CC8, 0x139578, Num(f32(i32(v78))));
                        v87 = call_wide(f_003A3CC8, 0x139588, Num(f32(i32(v78) + 4)));
                        v91 = i;
                        ++i;
                        call(f_00331E48, 0x1395A8, 0x3F30D8, v91, v81, v87, u8(i32(v78) + 0x34));
                        v37 = i32(frame.sp);
                        v77 = i * 4;
                        if (i >= v37) {
                            v22 = i32(self + 0x2C);
                            break;
                        }
                    }
                }
            }
        }
L1395CC:
        v101 = 0;
        if (0.0f <= r51) v101 = v41;
        v4 = v101;
        if (v41 == i32(v22 + 0x20)) {
            v103 = i32(frame.sp + 0xC4);
            i32(frame.sp + 0xC4) = v103 - 1;
            if (v103 == 1) {
                v105 = v37 < 2;
                goto L1396B8;
            }
        }
        v106 = i32(self + 8);
        if (v106 == 0) {
            v109 = u8(v41 + 0x34);
        } else {
            v108 = i32(v41 + 0x38);
            v109 = u8(v41 + 0x34);
            if (v108 != 0) {
                v110 = i32(v108);
                for (;;) {
                    if (v110 != 0) {
                        v108 = i32(v108 + 4);
                    } else {
                        if (i32(v108 + 8) == v106) {
                            v112 = i32(v108 + 0xC);
                            goto L139648;
                        }
                        v108 = i32(v108 + 4);
                    }
                    if (v108 == 0) {
                        v112 = i32(v41 + 0x14);
                        goto L139648;
                    }
                    v110 = i32(v108);
                }
            }
        }
        v112 = i32(v41 + 0x14);
L139648:
        if (v109 != u8(v112 + 0x34)) {
            --v6;
            v105 = v37 < 2;
            if (v6 == 0) goto L1396B8;
        }
        r23 = f32(b);
        if (v106 != 0) {
            v240 = i32(v41 + 0x38);
            if (v240 != 0) {
                r27 = f32(b + 4);
                v241 = i32(v240);
                for (;;) {
                    if (v241 != 0) {
                        v240 = i32(v240 + 4);
                    } else {
                        if (i32(v240 + 8) == v106) {
                            v41 = i32(v240 + 0xC);
                            goto L1394C8;
                        }
                        v240 = i32(v240 + 4);
                    }
                    if (v240 == 0) {
                        v41 = i32(v41 + 0x14);
                        goto L1394C8;
                    }
                    v241 = i32(v240);
                }
            }
        }
        r27 = f32(b + 4);
        v41 = i32(v41 + 0x14);
        continue;
L1396B8:
        v114 = i32(frame.sp + 4);
        if (v105 == 0) {
            if ((i32(self + 0x28) & 0x100) != 0) {
                v200 = i32(self + 0x30);
                v202 = -1;
                v203 = 0;
                v205 = 0;
                v206 = i32(i32(v200) + 0x10);
                if (v37 <= 0) {
                    v207 = frame.sp + 4;
                    v225 = v203 * 4;
                } else {
                    v207 = frame.sp + 4;
                    v208 = v205 * 4;
                    for (;;) {
                        v212 = i32(i32(v200 + 0x2C) + 0x1C);
                        v213 = i32(i32(v207 + v208) + 0x10);
                        v218 = (uint32_t)v213 < (uint32_t)v206 ? v206 - v213 : v213 - v206;
                        v221 = (uint32_t)(int32_t)((uint32_t)v212 >> 1) < (uint32_t)v218 ? v212 - v218 : v218;
                        if ((uint32_t)v221 >= (uint32_t)v202) {
                            ++v205;
                        } else {
                            v202 = v221;
                            v203 = v205;
                            ++v205;
                        }
                        v208 = v205 * 4;
                        if (v205 >= v37) {
                            v225 = v203 * 4;
                            break;
                        }
                    }
                }
                v114 = i32(v207 + v225);
            } else {
                i32(frame.sp + 0x70) = 0;
                v117 = 0;
                i32(frame.sp + 0x74) = 0;
                r120 = 10000.0f;
                j = 0;
                if (v37 <= 0) {
                    v123 = 0;
                    v174 = i32(frame.sp + 0xC0);
                } else {
                    v123 = 0;
                    v124 = j * 4;
                    for (;;) {
                        r127 = f32(b + 4);
                        v128 = i32(frame.sp + v124 + 4);
                        r135 = f32(b) - f32(v128);
                        f32(frame.sp + 0x60) = r135;
                        r138 = r127 - f32(v128 + 4);
                        f32(frame.sp + 0x64) = r138;
                        r145 = abs(r138 * f32(v128 + 8) + -r135 * f32(v128 + 0xC));
                        v148 = v123 < 0x10;
                        if (r145 < f32(v128 + 0x28) * 0.5f + 3.0500002f) {
                            v149 = v123 * 4;
                            if (v148 != 0) {
                                i32(frame.sp + 0x70) = v123 + 1;
                                i32(frame.sp + v149 + 0x74) = v128;
                                if (v148 != 0) goto L1397BC;
                            }
                            v155 = call_wide(f_003A3CC8, 0x13979C, Num(f32(b)));
                            v160 = call_wide(f_003A3CC8, 0x1397A8, Num(f32(b + 4)));
                            call(f_00331E48, 0x1397B8, 0x3F3118 /* "ideal: on track inf tri overflow at %.2f, %.2f" */, v155, v160);
                            v37 = i32(frame.sp);
L1397BC:
                            v123 = i32(frame.sp + 0x70);
                        }
                        ++j;
                        if (r145 < r120) {
                            v117 = v128;
                            r120 = r145;
                        }
                        v124 = j * 4;
                        if (j >= v37) {
                            v174 = i32(frame.sp + 0xC0);
                            if (v123 != 1) break;
                            v114 = i32(frame.sp + 0x74);
                            goto L139928;
                        }
                    }
                }
                v178 = v123 < 2;
                if (v174 == 0) {
                    v114 = v117;
                } else {
                    v114 = v117;
                    if (v178 == 0) {
                        v114 = i32(frame.sp + 0x74);
                        k = 1;
                        v180 = i32(frame.sp + 0xC0);
                        r183 = f32(v180 + 4);
                        r184 = f32(v180);
                        r187 = f32(v114 + 8) * r184 + f32(v114 + 0xC) * r183;
                        if (1 < v123) {
                            v189 = k * 4;
                            for (;;) {
                                v191 = i32(frame.sp + v189 + 0x74);
                                r195 = f32(v191 + 8) * r184 + f32(v191 + 0xC) * r183;
                                ++k;
                                if (r187 < r195) {
                                    v114 = v191;
                                    r187 = r195;
                                }
                                v189 = k * 4;
                                if (k >= v123) {
                                    v199 = v114;
                                    return ret(v199);
                                }
                            }
                        }
                    }
                }
            }
        }
L139928:
        v199 = v114;
        return ret(v199);
    }
}
DECOMP_PORT(001393D0, 0)

static void decomp_00139968(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v67;
    int32_t v68;
    int32_t v70;
    int32_t v71;
    int32_t v73;
    int32_t v75;
    int32_t v13;
    int32_t v15;
    int32_t v20;
    Num r26;
    int32_t v27;
    Num r28;
    Num r33;
    Num r38;
    Num r42;
    Num r43;
    Num r44;
    Num r49;
    Num r52;
    Num r53;
    Num r56;
    Num r57;
    Num r58;
    Num r60;
    Num r63;
    v13 = i32(d);
    i32(d + 8) = i32(self + 8);
    if (v13 == 0) {
        v15 = call(f_001393D0, 0x1399A0, self, b, c);
        i32(d + 4) = 0;
        i32(d) = v15;
        if (v15 == 0) return ret(v15);
        v13 = v15;
    }
    v20 = 0;
    for (;;) {
        r26 = f32(d + 4);
        v27 = i32(v13 + 0x14);
        r28 = f32(v13);
        f32(frame.sp) = r28 + (f32(v27) - r28) * r26;
        r33 = f32(v13 + 4);
        v13 = i32(d);
        f32(frame.sp + 4) = r33 + (f32(v27 + 4) - r33) * r26;
        v15 = i32(v13 + 0x14);
        r38 = f32(v13 + 8);
        r42 = r38 + (f32(v15 + 8) - r38) * r26;
        f32(frame.sp + 0x10) = r42;
        r43 = f32(v13 + 0xC);
        r44 = f32(v15 + 0xC);
        r49 = f32(b) - f32(frame.sp);
        r52 = f32(b + 4) - f32(frame.sp + 4);
        f32(frame.sp + 0x20) = r49;
        r53 = r43 + (r44 - r43) * r26;
        f32(frame.sp + 0x24) = r52;
        r56 = rsqrt(1.0f, r42 * r42 + r53 * r53);
        r57 = r53 * r56;
        r58 = r42 * r56;
        r60 = r58 * r49 + r57 * r52;
        f32(frame.sp + 0x14) = r57;
        f32(frame.sp + 0x10) = r58;
        if (abs(r60) < 0.0005f) break;
        r63 = r60;
        if (r63 < 0.0f) {
            i32(d + 4) = 0;
            break;
        }
        v67 = v13;
        if (!(f32(v13 + 0x18) < r63)) {
            ++v20;
        } else {
            v68 = i32(self + 8);
            ++v20;
            for (;;) {
                r63 -= f32(v67 + 0x18);
                if (v68 != 0) {
                    v70 = i32(v67 + 0x38);
                    if (v70 == 0) {
                        v73 = i32(v67 + 0x14);
                        goto L139B10;
                    }
                    v71 = i32(v70);
                    for (;;) {
                        if (v71 != 0) {
                            v70 = i32(v70 + 4);
                        } else {
                            if (i32(v70 + 8) == v68) {
                                v73 = i32(v70 + 0xC);
                                goto L139B10;
                            }
                            v70 = i32(v70 + 4);
                        }
                        if (v70 == 0) break;
                        v71 = i32(v70);
                    }
                }
                v73 = i32(v67 + 0x14);
L139B10:
                v67 = v73;
                v75 = f32(v73 + 0x18) < r63;
                i32(d) = v73;
                if (!v75) {
                    v13 = v73;
                    break;
                }
            }
        }
        v15 = v20 < 0xA;
        f32(d + 4) = r63 / f32(v13 + 0x18);
        if (v15 == 0) break;
    }
    return ret(v15);
}
DECOMP_PORT(00139968, kDiffNoResult)

static void decomp_00139B60(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r2;
    int32_t v4;
    int32_t v5;
    Num r6;
    Num r11;
    Num r17;
    Num r23;
    int32_t v24;
    int32_t v26;
    Num r38;
    Num r39;
    Num r42;
    Num r48;
    Num r49;
    Num r54;
    Num r55;
    Num r58;
    Num r59;
    int32_t v64;
    Num r65;
    Num r67;
    Num r69;
    int32_t v72;
    Num r75;
    int32_t v76;
    int32_t v77;
    Num r79;
    int32_t v82;
    int32_t v83;
    int32_t i;
    int32_t v92;
    int32_t v100;
    r2 = f32(self + 4);
    v4 = i32(self);
    v5 = i32(v4 + 0x14);
    r6 = f32(v4);
    f32(self + 0x1C) = r6 + (f32(v5) - r6) * r2;
    r11 = f32(v4 + 4);
    f32(self + 0x20) = r11 + (f32(v5 + 4) - r11) * r2;
    r17 = f32(v4 + 8);
    f32(self + 0xC) = r17 + (f32(v5 + 8) - r17) * r2;
    r23 = f32(v4 + 0xC);
    v24 = v4;
    v26 = 1;
    r38 = r23 + (f32(v5 + 0xC) - r23) * r2;
    f32(self + 0x10) = r38;
    r39 = f32(self + 0xC);
    r42 = rsqrt(1.0f, r39 * r39 + r38 * r38);
    f32(self + 0xC) = r39 * r42;
    f32(self + 0x10) = r38 * r42;
    r48 = f32(self + 0xC);
    r49 = f32(b) - f32(self + 0x1C);
    f32(self + 0x14) = r49;
    r54 = f32(b + 4) - f32(self + 0x20);
    f32(self + 0x18) = r54;
    r55 = f32(self + 0x10);
    r58 = f32(v4 + 0x28);
    r59 = abs(r54 * r48 + -r49 * r55);
    if (!(30.5f < r59)) v26 = 0;
    v64 = 1;
    if (!(r58 * 0.5f + 4.5750003f < r59)) v64 = 0;
    i32(self + 0x24) = v64;
    if (v26 == 0) {
        r65 = f32(v4 + 0x18);
        r67 = r48 * r49 + r55 * r54;
        r69 = r2 + r67 / r65;
        if (!(1.0f < r69)) {
            r2 = r69;
            if (!(r2 < 0.0f)) {
                v100 = u8(v24 + 0x34);
                goto L139DE8;
            }
            i = 0;
            if (u8(v4 + 0x34) == 0) {
                for (;;) {
                    if (!(r2 < 0.0f)) {
                        v100 = u8(v24 + 0x34);
                        goto L139DE8;
                    }
                    v92 = i32(self + 0x2C);
                    r2 += 1.0f;
                    if (v4 == i32(v92 + 0x20)) {
                        v4 = u16(v92 + 0x1E) * 0x3C + v4 - 0x3C;
                    } else {
                        v4 -= 0x3C;
                    }
                    ++i;
                    if (i >= 3) break;
                }
            }
            r2 = 0.0f;
        } else {
            v72 = i32(self + 8);
            r75 = r67 - (1.0f - r2) * r65;
            if (v72 != 0) {
                v76 = i32(v4 + 0x38);
                v4 = v5;
                if (v76 == 0) goto L139D50;
                v77 = i32(v76);
                for (;;) {
                    if (v77 != 0) {
                        v76 = i32(v76 + 4);
                    } else {
                        if (i32(v76 + 8) == v72) {
                            v4 = i32(v76 + 0xC);
                            goto L139D50;
                        }
                        v76 = i32(v76 + 4);
                    }
                    if (v76 == 0) break;
                    v77 = i32(v76);
                }
            }
            v4 = v5;
L139D50:
            for (;;) {
                r79 = f32(v4 + 0x18);
                if (!(r79 < r75)) {
                    r2 = r75 / r79;
                    break;
                }
                r75 -= r79;
                if (v72 != 0) {
                    v82 = i32(v4 + 0x38);
                    if (v82 == 0) {
                        v4 = i32(v4 + 0x14);
                        continue;
                    }
                    v83 = i32(v82);
                    for (;;) {
                        if (v83 != 0) {
                            v82 = i32(v82 + 4);
                        } else {
                            if (i32(v82 + 8) == v72) {
                                v4 = i32(v82 + 0xC);
                                goto L139D50;
                            }
                            v82 = i32(v82 + 4);
                        }
                        if (v82 == 0) break;
                        v83 = i32(v82);
                    }
                }
                v4 = i32(v4 + 0x14);
            }
        }
    }
    v100 = u8(v24 + 0x34);
L139DE8:
    if (v100 == 0xFF) return tail(f_00139388, self, b, 0, 0);
    f32(self + 4) = r2;
    i32(self) = v4;
    return ret(0xFF);
}
DECOMP_PORT(00139B60, kDiffNoResult)

static void decomp_00139E10(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r69;
    Num r72;
    int32_t v11;
    Num r77;
    Num r78;
    Num r79;
    int32_t v80;
    int32_t v81;
    Num r82;
    int32_t v20;
    Num r86;
    Num r87;
    int32_t v24;
    Num r88;
    Num r31;
    Num r34;
    Num r100;
    Num r39;
    int32_t v40;
    Num r41;
    int32_t v42;
    int32_t v43;
    int32_t v45;
    Num r46;
    int32_t v53;
    int32_t v54;
    int32_t v57;
    Num r58;
    Num r62;
    Num r63;
    v11 = e;
    if (v11 != 0) {
        v20 = i32(self + 0x2C);
    } else {
        v20 = i32(self + 0x2C);
        v11 = i32(v20 + 0x20);
    }
    v24 = d * 4;
    if (!(0.0f < x1)) {
        r34 = f32(v20 + 0xC);
        r31 = r34 - call_f(f_0039C750, 0x139E9C, Num(-x1), Num(f32(v20 + v24 + 0xC)));
    } else {
        r31 = call_f(f_0039C750, 0x139E80, x1, Num(f32(v20 + v24 + 0xC)));
    }
    r39 = 0.0f;
    v40 = v11;
    for (;;) {
        r41 = f32(v40 + 0x1C);
        if (d != 0) {
            v42 = i32(v40 + 0x38);
            if (v42 == 0) {
                v45 = i32(v40 + 0x14);
                goto L139F3C;
            }
            v43 = i32(v42);
            for (;;) {
                if (v43 != 0) {
                    v42 = i32(v42 + 4);
                } else {
                    if (i32(v42 + 8) == d) {
                        v45 = i32(v42 + 0xC);
                        goto L139F3C;
                    }
                    v42 = i32(v42 + 4);
                }
                if (v42 == 0) break;
                v43 = i32(v42);
            }
        }
        v45 = i32(v40 + 0x14);
L139F3C:
        r46 = f32(v45 + 0x1C);
        if (r46 < r41) r46 = r41 + f32(v40 + 0x18);
        if (r41 <= r31 && r31 <= r46) {
            r39 = (r31 - r41) / (r46 - r41);
            i32(frame.sp) = v40;
        } else {
            if (d == 0) {
                v40 = i32(v40 + 0x14);
            } else {
                v53 = i32(v40 + 0x38);
                if (v53 == 0) {
                    v40 = i32(v40 + 0x14);
                } else {
                    v54 = i32(v53);
                    for (;;) {
                        if (v54 != 0) {
                            v53 = i32(v53 + 4);
                        } else {
                            if (i32(v53 + 8) == d) {
                                v40 = i32(v53 + 0xC);
                                break;
                            }
                            v53 = i32(v53 + 4);
                        }
                        if (v53 == 0) {
                            v40 = i32(v40 + 0x14);
                            break;
                        }
                        v54 = i32(v53);
                    }
                }
            }
            if (v40 == v11) {
                i32(frame.sp) = v40;
            } else {
                if (u8(v40 + 0x34) == d) continue;
                i32(frame.sp) = v40;
            }
        }
        i32(frame.sp + 8) = d;
        f32(frame.sp + 4) = r39;
        v57 = i32(v40 + 0x14);
        r58 = f32(v40 + 8);
        r62 = r58 + (f32(v57 + 8) - r58) * r39;
        f32(c) = r62;
        r63 = f32(v40 + 0xC);
        r69 = r63 + (f32(v57 + 0xC) - r63) * r39;
        r72 = rsqrt(1.0f, r62 * r62 + r69 * r69);
        f32(c) = r62 * r72;
        f32(c + 4) = r69 * r72;
        u64(frame.sp + 0x10) = u64(c);
        r77 = f32(frame.sp + 0x14);
        r78 = -f32(frame.sp + 0x10);
        r79 = f32(frame.sp + 4);
        v80 = i32(frame.sp);
        f32(frame.sp + 0x10) = r77;
        f32(frame.sp + 0x14) = r78;
        v81 = i32(v80 + 0x14);
        r82 = f32(v80);
        r86 = r82 + (f32(v81) - r82) * r79;
        f32(frame.sp + 0x20) = r86;
        r87 = f32(v80 + 4);
        r88 = f32(v81 + 4);
        f32(b) = r86 + r77 * x0;
        r100 = r87 + (r88 - r87) * r79;
        f32(frame.sp + 0x24) = r100;
        f32(b + 4) = r100 + r78 * x0;
        return ret(v80);
    }
}
DECOMP_PORT(00139E10, kDiffNoResult)

static void decomp_0013A080(void) {
    int32_t v7 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    int32_t v1;
    int32_t v2;
    Num r8;
    Num r9;
    Num r14;
    int32_t v17;
    Num r20;
    int32_t v21;
    Num r22;
    Num r25;
    int32_t v26;
    Num r27;
    Num r32;
    Num r37;
    Num r41;
    Num r42;
    Num r48;
    Num r51;
    int32_t v56;
    Num r57;
    int32_t v58;
    int32_t v59;
    v1 = i32(self);
    v2 = v1;
    if (v1 != 0) {
        r8 = f32(self + 4);
        r9 = f32(v2 + 0x18);
        r14 = r8 + x0 / r9;
        if (!(1.0f < r14)) {
            r25 = r14;
        } else {
            v17 = i32(self + 8);
            r20 = x0 - (1.0f - r8) * r9;
            if (v17 != 0) {
                v21 = i32(v2 + 0x38);
                if (v21 == 0) {
                    v2 = i32(v1 + 0x14);
                    goto L13A170;
                }
                v7 = i32(v21);
                for (;;) {
                    if (v7 != 0) {
                        v21 = i32(v21 + 4);
                    } else {
                        v7 = i32(v21 + 8);
                        if (v7 == v17) {
                            v2 = i32(v21 + 0xC);
                            goto L13A170;
                        }
                        v21 = i32(v21 + 4);
                    }
                    if (v21 == 0) break;
                    v7 = i32(v21);
                }
            }
            v2 = i32(v1 + 0x14);
L13A170:
            for (;;) {
                r22 = f32(v2 + 0x18);
                if (!(r22 < r20)) {
                    r25 = r20 / r22;
                    break;
                }
                r20 -= r22;
                if (v17 != 0) {
                    v26 = i32(v2 + 0x38);
                    if (v26 == 0) {
                        v2 = i32(v2 + 0x14);
                        continue;
                    }
                    v7 = i32(v26);
                    for (;;) {
                        if (v7 != 0) {
                            v26 = i32(v26 + 4);
                        } else {
                            v7 = i32(v26 + 8);
                            if (v7 == v17) {
                                v2 = i32(v26 + 0xC);
                                goto L13A170;
                            }
                            v26 = i32(v26 + 4);
                        }
                        if (v26 == 0) break;
                        v7 = i32(v26);
                    }
                }
                v2 = i32(v2 + 0x14);
            }
        }
        if (b != 0) {
            v7 = i32(v2 + 0x14);
            r27 = f32(v2);
            f32(b) = r27 + (f32(v7) - r27) * r25;
            r32 = f32(v2 + 4);
            f32(b + 4) = r32 + (f32(v7 + 4) - r32) * r25;
        }
        if (c != 0) {
            v7 = i32(v2 + 0x14);
            r37 = f32(v2 + 8);
            r41 = r37 + (f32(v7 + 8) - r37) * r25;
            f32(c) = r41;
            r42 = f32(v2 + 0xC);
            r48 = r42 + (f32(v7 + 0xC) - r42) * r25;
            r51 = rsqrt(1.0f, r41 * r41 + r48 * r48);
            f32(c + 4) = r48 * r51;
            f32(c) = r41 * r51;
        }
        if (e != 0) {
            v7 = i32(self + 8);
            i32(e) = v2;
            i32(e + 8) = v7;
            f32(e + 4) = r25;
        }
        if (d != 0) {
            v56 = i32(self + 8);
            r57 = f32(v2 + 0x20);
            if (v56 != 0) {
                v58 = i32(v2 + 0x38);
                if (v58 != 0) {
                    v59 = i32(v58);
                    for (;;) {
                        if (v59 != 0) {
                            v58 = i32(v58 + 4);
                        } else {
                            if (i32(v58 + 8) == v56) {
                                v7 = i32(v58 + 0xC);
                                goto L13A294;
                            }
                            v58 = i32(v58 + 4);
                        }
                        if (v58 == 0) {
                            v7 = i32(v2 + 0x14);
                            goto L13A294;
                        }
                        v59 = i32(v58);
                    }
                }
            }
            v7 = i32(v2 + 0x14);
L13A294:
            f32(d) = r57 + (f32(v7 + 0x20) - r57) * r25;
        }
    } else {
        if (c != 0) {
            i32(c) = 0;
            f32(c + 4) = 1.0f;
        }
        if (b != 0) {
            i32(b + 4) = 0;
            i32(b) = 0;
            return ret(v7);
        }
    }
    return ret(v7);
}
DECOMP_PORT(0013A080, 0)

static void decomp_0013A2B0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v39;
    int32_t v48;
    i32(self) = 0;
    i32(self + 4) = 0;
    i32(self + 0x34) = 0x3F32A0;
    i32(self + 8) = 0x2710;
    call(f_0013B868, 0x13A2F8, self);
    i32(self + 0x34) = 0x3F3290;
    call(f_0013B8F8, 0x13A30C, self + 0x54);
    i32(self + 0x54) = 0;
    if (call(f_0013B518, 0x13A31C, self, c) == 0) {
        call(f_00331DF0, 0x13A380, 0x3F3148 /* "Centerline: Can't load centerline (type 0x%x). Could an even" */, c);
        v48 = self;
    } else {
        if (b == 0) {
            i32(self + 0x58) = 0;
            i32(self + 0x5C) = 0;
            i32(self + 0x54) = 0;
            v39 = i32(self + 0x2C);
        } else {
            call(f_0013B5D0, 0x13A33C, self + 0x54, i16(i32(self + 0x2C) + 0x1E), 2);
            v39 = i32(self + 0x2C);
        }
        int32_t v43 = i32(v39 + 0x20);
        call(f_0013B408, 0x13A36C, self, v43, v43 + 8, b, 0);
        v48 = self;
    }
    return ret(v48);
}
DECOMP_PORT(0013A2B0, 0)

static void decomp_0013A3A0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v16;
    int32_t v17;
    int32_t v19;
    int32_t v21;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    int32_t v34;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v43;
    int32_t v47;
    int32_t v48;
    int32_t v49;
    int32_t v50;
    int32_t v60;
    int32_t v65;
    int32_t v74;
    int32_t v75;
    int32_t v84;
    Num r96;
    int32_t v97;
    Num r100;
    int32_t v101;
    Num r102;
    int32_t v103;
    int32_t v104;
    int32_t v105;
    int32_t v106;
    int32_t v107;
    int32_t v109;
    int32_t v110;
    int32_t v113;
    int32_t v121;
    int32_t v122;
    Num r123;
    int32_t v125;
    int32_t v126;
    int32_t v128;
    int32_t v138;
    int32_t v139;
    int32_t v143;
    int32_t v144;
    int32_t v147;
    Num r148;
    int32_t v151;
    int32_t v156;
    int32_t v157;
    int32_t v160;
    int32_t v164;
    int32_t v165;
    int32_t v166;
    int32_t v167;
    int32_t v177;
    Num r183;
    Num r187;
    Num r198;
    Num r204;
    Num r209;
    Num r219;
    if (i32(self + 0x2C) != 0) {
        v17 = i32(self);
        v19 = i32(self + 0x64);
        v21 = i32(self + 8);
        u64(frame.sp) = u64(self);
        i32(frame.sp + 8) = v21;
        call(f_00139380, 0x13A40C, self, b);
        v28 = i32(frame.sp);
        v29 = i32(self + 0x38);
        v30 = i32(v28 + 0x10);
        if (v29 == 0) {
            v38 = v30;
            v39 = i32(self);
        } else {
            v34 = i32(i32(self + 0x2C) + 0x1C);
            v38 = modulou(v30 - v29 + v34, v34);
            v39 = i32(self);
        }
        v40 = i32(v39 + 0x10);
        if (v29 == 0) {
            v47 = v40;
            v48 = i32(self + 0x6C);
        } else {
            v43 = i32(i32(self + 0x2C) + 0x1C);
            v47 = modulou(v40 - v29 + v43, v43);
            v48 = i32(self + 0x6C);
        }
        v49 = 0;
        if (v48 != 0) {
            v50 = i32(self + 0x68);
            if (v50 == 0) {
                if ((uint32_t)v47 >= (uint32_t)(int32_t)((uint32_t)i32(i32(self + 0x2C) + 0x1C) >> 1)) goto L13A4D8;
                i32(self + 0x6C) = 0;
            } else {
                if (v50 != 1) goto L13A4D8;
                if ((uint32_t)v47 < (uint32_t)(int32_t)((uint32_t)i32(i32(self + 0x2C) + 0x1C) >> 1)) goto L13A4D8;
                i32(self + 0x6C) = 0;
            }
            v48 = 0;
            goto L13A4E0;
L13A4D8:
            if (v48 != 0) goto L13A5CC;
        }
L13A4E0:
        if (d != 0) {
            v60 = i32(self + 0x68);
            if (v60 == 0) {
                v74 = i32(i32(self + 0x2C) + 0x1C);
                v75 = (int32_t)((uint32_t)v74 >> 1);
                if ((uint32_t)v38 < (uint32_t)v75 && (uint32_t)v47 >= (uint32_t)v75 && (uint32_t)(int32_t)((uint32_t)v74 >> 2) < (uint32_t)v38) i32(self + 0x68) = 1;
            } else if (v60 == 1 && (uint32_t)v47 < (uint32_t)v38) {
                v65 = i32(i32(self + 0x2C) + 0x1C);
                if ((uint32_t)(int32_t)((uint32_t)(v65 * 3) >> 2) < (uint32_t)v38 && (uint32_t)v47 < (uint32_t)(int32_t)((uint32_t)v65 >> 2)) {
                    i32(self + 0x68) = 0;
                    v49 = 1;
                }
            }
        }
        if (v48 == 0) {
            v84 = i32(self + 0x68);
            if (v84 == 0) {
                if ((uint32_t)v47 >= (uint32_t)(int32_t)((uint32_t)i32(i32(self + 0x2C) + 0x1C) >> 1)) i32(self + 0x6C) = 1;
            } else if (v84 == 1) if ((uint32_t)v47 < (uint32_t)(int32_t)((uint32_t)i32(i32(self + 0x2C) + 0x1C) >> 1)) i32(self + 0x6C) = v84;
        }
L13A5CC:
        if (v49 == 0) {
            v104 = i32(self + 0x60);
        } else {
            r96 = f32(frame.sp + 4);
            if (c == 0) {
                v104 = i32(self + 0x60);
            } else {
                v97 = v28;
                r100 = 1.0f - r96;
                v101 = i32(self + 8);
                r102 = f32(self + 4);
                v103 = self + 0xC;
                v104 = i32(self + 0x60);
                v105 = self + 0x14;
L13A64C:
                for (;;) {
                    if (v101 == 0) {
                        v109 = i32(v97 + 0x14);
                    } else {
                        v106 = i32(v97 + 0x38);
                        if (v106 == 0) {
                            v109 = i32(v97 + 0x14);
                        } else {
                            v107 = i32(v106);
                            for (;;) {
                                if (v107 != 0) {
                                    v106 = i32(v106 + 4);
                                } else {
                                    if (i32(v106 + 8) == v101) {
                                        v109 = i32(v106 + 0xC);
                                        break;
                                    }
                                    v106 = i32(v106 + 4);
                                }
                                if (v106 == 0) {
                                    v109 = i32(v97 + 0x14);
                                    break;
                                }
                                v107 = i32(v106);
                            }
                        }
                    }
                    v110 = i32(v109 + 0x10);
                    if (v29 != 0) {
                        v113 = i32(i32(self + 0x2C) + 0x1C);
                        v110 = modulou(v110 - v29 + v113, v113);
                    }
                    if ((uint32_t)v38 < (uint32_t)v110) {
                        r100 += 1.0f;
                        if (v101 != 0) {
                            v143 = i32(v97 + 0x38);
                            if (v143 == 0) {
                                v97 = i32(v97 + 0x14);
                                continue;
                            }
                            v144 = i32(v143);
                            for (;;) {
                                if (v144 != 0) {
                                    v143 = i32(v143 + 4);
                                } else {
                                    if (i32(v143 + 8) == v101) {
                                        v97 = i32(v143 + 0xC);
                                        goto L13A64C;
                                    }
                                    v143 = i32(v143 + 4);
                                }
                                if (v143 == 0) break;
                                v144 = i32(v143);
                            }
                        }
                        v97 = i32(v97 + 0x14);
                    } else {
                        v121 = v28;
                        v122 = v39;
                        r123 = 1.0f - r96;
L13A714:
                        for (;;) {
                            if (v101 == 0) {
                                v128 = i32(v121 + 0x14);
                            } else {
                                v125 = i32(v121 + 0x38);
                                if (v125 == 0) {
                                    v128 = i32(v121 + 0x14);
                                } else {
                                    v126 = i32(v125);
                                    for (;;) {
                                        if (v126 != 0) {
                                            v125 = i32(v125 + 4);
                                        } else {
                                            if (i32(v125 + 8) == v101) {
                                                v128 = i32(v125 + 0xC);
                                                break;
                                            }
                                            v125 = i32(v125 + 4);
                                        }
                                        if (v125 == 0) {
                                            v128 = i32(v121 + 0x14);
                                            break;
                                        }
                                        v126 = i32(v125);
                                    }
                                }
                            }
                            if (v128 == v122) {
                                f32(c) = (1.0f - r100 / (r123 + r102)) * 0.016683351f;
                                goto L13A798;
                            }
                            r123 += 1.0f;
                            if (v101 != 0) {
                                v138 = i32(v121 + 0x38);
                                if (v138 == 0) {
                                    v121 = i32(v121 + 0x14);
                                    continue;
                                }
                                v139 = i32(v138);
                                for (;;) {
                                    if (v139 != 0) {
                                        v138 = i32(v138 + 4);
                                    } else {
                                        if (i32(v138 + 8) == v101) {
                                            v121 = i32(v138 + 0xC);
                                            goto L13A714;
                                        }
                                        v138 = i32(v138 + 4);
                                    }
                                    if (v138 == 0) break;
                                    v139 = i32(v138);
                                }
                            }
                            v121 = i32(v121 + 0x14);
                        }
                    }
                }
            }
        }
        v103 = self + 0xC;
        v105 = self + 0x14;
L13A798:
        if (v104 != 0) {
            v147 = i32(v104 + 0x10);
            r148 = f32(kRaceClock);
            if (v29 == 0) {
                v156 = v147 >> 0x10;
                v157 = i32(v39 + 0x10);
            } else {
                v151 = i32(i32(self + 0x2C) + 0x1C);
                v156 = modulou(v147 - v29 + v151, v151) >> 0x10;
                v157 = i32(v39 + 0x10);
                if (v29 != 0) {
                    v160 = i32(i32(self + 0x2C) + 0x1C);
                    v157 = modulou(v157 - v29 + v160, v160);
                }
            }
            v164 = v157 >> 0x10;
            v165 = v156;
            if (v165 == v164) {
                i32(self + 0x60) = v39;
                goto L13A824;
            }
            v166 = i32(self + 0x54);
            v167 = i32(self + 0x58);
            for (;;) {
                f32(v165 * 4 + v166) = r148;
                v165 = modulou(v165 + 1, v167);
                if (v165 == v164) break;
            }
        }
        i32(self + 0x60) = v39;
L13A824:
        call(f_0013B0B8, 0x13A82C, self);
        v177 = i32(self);
        r183 = f32(self + 0x4C);
        r187 = f32(self + 0x44);
        f32(self + 0x4C) = f32(v177 + 0x1C) + f32(v177 + 0x18) * f32(self + 4);
        f32(self + 0x44) = f32(v103 + 4) * f32(self + 0x14) + -f32(self + 0xC) * f32(v105 + 4);
        if (v17 == v19 && u16(i32(frame.sp) + 0x34) == u16(v177 + 0x34)) {
            r198 = f32(self + 0x4C) - r183;
            f32(self + 0x50) = r198;
            r204 = f32(i32(self + 0x2C) + u8(v177 + 0x34) * 4 + 0xC);
            if (!(r198 < -r204 * 0.5f)) {
                r209 = f32(self + 0x44);
            } else {
                f32(self + 0x50) = r198 + r204;
                r209 = f32(self + 0x44);
            }
            r219 = (r209 - r187) * 59.94f;
            f32(self + 0x50) = f32(self + 0x50) * 59.94f;
            f32(self + 0x48) = r219 + (f32(self + 0x48) - r219) * 0.93f;
            i32(self + 0x64) = v177;
        } else {
            i32(self + 0x64) = v177;
        }
        v16 = v49;
    } else {
        v16 = 0;
    }
    return ret(v16);
}
DECOMP_PORT(0013A3A0, 0)

static void decomp_0013A950(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r23;
    int32_t v24;
    int32_t v37;
    int32_t v59;
    int32_t v11 = i32(b + 0x2C);
    if (v11 != 0) {
        int32_t v18 = i32(b + 8);
        if (!(0.0f < x0)) {
            Num r29 = call_f(f_0039C750, 0x13AA08, Num(-x0), Num(f32(v11 + 0xC)));
            v24 = i32(b + 0x2C);
            r23 = f32(v24 + 0xC) - r29;
        } else {
            r23 = call_f(f_0039C750, 0x13A9B4, x0, Num(f32(v11 + 0xC)));
            v24 = i32(b + 0x2C);
        }
        int32_t v31 = i32(v24 + 0x20);
        int32_t v32 = 0x2710;
        int32_t v33 = v24;
        for (;;) {
            if (v18 == 0) {
                v37 = i32(v31 + 0x14);
            } else {
                int32_t v34 = i32(v31 + 0x38);
                if (v34 == 0) {
                    v37 = i32(v31 + 0x14);
                } else {
                    int32_t v35 = i32(v34);
                    for (;;) {
                        if (v35 != 0) {
                            v34 = i32(v34 + 4);
                        } else {
                            if (i32(v34 + 8) == v18) {
                                v37 = i32(v34 + 0xC);
                                break;
                            }
                            v34 = i32(v34 + 4);
                        }
                        if (v34 == 0) {
                            v37 = i32(v31 + 0x14);
                            break;
                        }
                        v35 = i32(v34);
                    }
                }
            }
            if (v37 == i32(v33 + 0x20)) {
                v59 = u8(v37 + 0x34);
            } else {
                if (!(r23 <= f32(v37 + 0x1C))) {
                    --v32;
                    v31 = v37;
                    if (v32 > 0) continue;
                    uint64_t v43 = call_wide(f_003A3CC8, 0x13A9CC, r23);
                    uint64_t v48 = call_wide(f_003A3CC8, 0x13A9D8, Num(f32(v24 + 0xC)));
                    call(f_00331E48, 0x13A9EC, 0x3F31A8 /* "CenterLine::convert_meters_to_ilpos(%f/%f) mode %d: INSANE" */, v43, v48, v18);
                    r23 = 0.0f;
                    v31 = i32(i32(b + 0x2C) + 0x20);
                }
                v59 = u8(v37 + 0x34);
            }
            Num r61 = 0.0f;
            if (u8(v31 + 0x34) != v59) {
                i32(self) = v31;
            } else {
                r61 = (r23 - f32(v31 + 0x1C)) / f32(v31 + 0x18);
                i32(self) = v31;
            }
            f32(self + 4) = r61;
            i32(self + 8) = v18;
            break;
        }
    } else {
        i32(self) = 0;
        i32(self + 8) = 0x2710;
        i32(self + 4) = 0;
    }
    return ret(self);
}
DECOMP_PORT(0013A950, kDiffNoResult)

static void decomp_0013AAE8(void) {
    int32_t v9 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v22;
    int32_t v46;
    Num r51;
    int32_t v2 = i32(self + 0x2C);
    if (v2 != 0) {
        int32_t v4 = i32(b);
        if (v4 != 0) {
            int32_t v5 = i32(self);
            if (v5 != 0) {
                int32_t v7 = i32(self + 0x58);
                v9 = v5 ^ v4;
                if (i32(b + 0x58) == v7) {
                    int32_t v12 = v9 == 0;
                    int32_t v14 = i32(self + 0x38);
                    int32_t v15 = i32(v5 + 0x10);
                    if (v14 == 0) {
                        v22 = v15 >> 0x10;
                    } else {
                        int32_t v16 = i32(v2 + 0x1C);
                        v22 = modulou(v15 - v14 + v16, v16) >> 0x10;
                    }
                    int32_t v24 = i32(b + 0x54);
                    int32_t v25 = v22 + (v12 != 0 ? -2 : -1);
                    Num r26 = f32(self + 4);
                    int32_t v31 = modulo(v25 + v7, v7) * 4;
                    Num r36 = f32(v31 + v24);
                    int32_t v38 = modulo(modulo(v25 + v7, v7) + 1, v7) * 4;
                    Num r40 = f32(v38 + v24);
                    if (v12 == 0) {
                        v46 = 0x3D0000;
                        r51 = f32(kRaceClock);
                    } else {
                        int32_t v44 = i32(self + 0x54);
                        v46 = v31 + v44;
                        Num r48 = f32(v46);
                        r51 = r48 + (f32(v38 + v44) - r48) * r26;
                    }
                    return ret_f(r51 - (r36 + (r40 - r36) * r26), v46);
                }
            }
        }
    }
    return ret_f(0.0f, v9);
}
DECOMP_PORT(0013AAE8, kDiffFloatRet | kDiffNoResult)

static void decomp_0013ABF0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r16;
    int32_t v8 = i32(i32(self + 0x2C) + 0x20);
    if (v8 != 0) {
        r16 = f32(v8 + 0x28);
    } else {
        call(f_00331E48, 0x13AC20, 0x3F31E8 /* "ideal: WARNING, calculating lane latitudes w/o track width" */);
        int32_t v15 = i32(i32(self + 0x2C) + 0x20);
        if (v15 == 0) {
            r16 = 15.0f;
        } else {
            r16 = f32(v15 + 0x28);
        }
    }
    Num r37 = (r16 - 1.905f) * 0.5f - 0.61f;
    Num r39 = r37 - 1.905f - 0.915f;
    Num r41 = 1.7149999f;
    if (!(r39 < 1.7149999f)) r41 = min(2.9162502f, (r39 - 1.7149999f) * 0.5f + 1.7149999f);
    Num r48 = -r37;
    i32(0x446CDC) = 0;
    f32(0x446CD8) = -r41;
    f32(0x446CE0) = r41;
    f32(0x446CE4) = r48 * call_f(f_00138DA0, 0x13ACDC, 1);
    f32(0x446CE8) = r48 * call_f(f_00138DA0, 0x13ACEC, 2);
    return ret(0x446CD8);
}
DECOMP_PORT(0013ABF0, 0)

static void decomp_0013AD10(void) {
    Frame frame(0x20);
    int32_t v15;
    i32(0x3CD164) = 1;
    int32_t v6 = call(f_00176768, 0x13AD2C);
    int32_t v10 = i32(v6 + 0x14);
    if ((v10 & 0x1000000) == 0) {
        v15 = (v10 & 0x4000000) != 0 ? 0x801 : 1;
    } else {
        v15 = 0;
    }
    call(f_0013E358, 0x13AD70, (v10 & 0x2000000) == 0 ? v15 : v15 | 0x200);
    int32_t v27 = call(f_00125388, 0x13AD78, i32(v6 + 0x40));
    int32_t v30 = i32(v27 + 0x20);
    int32_t v38 = call_at(i32(i32(v30) + 0x18), 0x13AD98, v30, 0x3F3278 /* "line_basename" */, 0x3F3288);
    call(f_0013D990, 0x13ADA0, v38);
    int32_t v46 = call(f_0013D9A8, 0x13ADA8, 4);
    i32(0x446CEC) = v46;
    return ret(v46);
}
DECOMP_PORT(0013AD10, kDiffNoResult)

static void decomp_0013ADC0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x13ADD4, 0x446CD0);
    Num r10 = f32(0x3F0FF4);
    i32(0x446CCC) = (int32_t)0xFFFF0000u;
    f32(0x446CC4) = r10;
    i32(0x446CC0) = 0x7F000000;
    f32(0x446CC8) = r10;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(0013ADC0, kDiffFloatRet)

static void decomp_0013AE10(void) {
    Frame frame(0x10);
    if (i32(0x446CEC) != 0) call(f_0013DCE0, 0x13AE30, 0x446CEC);
    call(f_0013D990, 0x13AE3C, 0x3F3288);
    i32(0x3CD164) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(0013AE10, kDiffNoResult)

static void decomp_0013AE50(void) {
    const int32_t self = arg(0);
    int32_t v3 = 0;
    if ((self & 0x1000000) == 0) v3 = (self & 0x4000000) != 0 ? 0x801 : 1;
    return ret((self & 0x2000000) == 0 ? v3 : v3 | 0x200);
}
DECOMP_PORT(0013AE50, 0)

static void decomp_0013AE88(void) {
    Frame frame(0x30);
    int32_t v5 = call(f_0013D9A8, 0x13AE9C, 4);
    Num r9 = 1000.0f;
    i32(frame.sp) = v5;
    if (v5 != 0) r9 = f32(v5 + 0xC);
    return ret_f(r9, call(f_0013AED0, 0x13AEBC, frame.sp, 2));
}
DECOMP_PORT(0013AE88, kDiffFloatRet | kDiffNoResult)

static void decomp_0013AED0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_0013DCE0, 0x13AEEC, self);
    if ((b & 1) == 0) return ret(v9);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0013AED0, kDiffNoResult)

static void decomp_0013AF20(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x2C);
    return ret(i32(v1 + 0x20) + modulou(b, u16(v1 + 0x1E)) * 0x3C);
}
DECOMP_PORT(0013AF20, 0)

static void decomp_0013AF48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2;
    int32_t v3;
    int32_t v5;
    int32_t v7;
    int32_t v8;
    int32_t v9;
    v2 = i32(i32(self + 0x2C) + 0x20);
    v3 = i32(v2 + 0x14);
    if (v3 != v2) {
        for (;;) {
            v5 = i32(v3 + 0x14);
            if (b != 0) {
                v7 = i32(v3 + 0x38);
                v8 = v5;
                if (v7 == 0) goto L13AF9C;
                v9 = i32(v7);
                for (;;) {
                    if (v9 != 0) {
                        v7 = i32(v7 + 4);
                    } else {
                        if (i32(v7 + 8) == b) {
                            v8 = i32(v7 + 0xC);
                            goto L13AF9C;
                        }
                        v7 = i32(v7 + 4);
                    }
                    if (v7 == 0) break;
                    v9 = i32(v7);
                }
            }
            v8 = v5;
L13AF9C:
            if (v5 != v8) return ret(v3);
            v3 = v5;
            if (v3 == v2) break;
        }
    }
    return ret(0);
}
DECOMP_PORT(0013AF48, 0)

static void decomp_0013AFC0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r11;
    int32_t v12;
    int32_t v13;
    int32_t v14;
    int32_t v15;
    int32_t v19;
    int32_t v20;
    int32_t v24;
    int32_t v29;
    Num r30;
    r11 = 0.0f;
    v12 = call(f_0013AF48, 0x13AFD8, self, b);
    v13 = v12;
    if (v12 != 0) {
        v14 = 0;
        v15 = 0;
        for (;;) {
            if (b == 0) {
                v12 = i32(v12 + 0x14);
            } else {
                v19 = i32(v12 + 0x38);
                if (v19 == 0) {
                    v12 = i32(v12 + 0x14);
                } else {
                    v20 = i32(v19);
                    for (;;) {
                        if (v20 != 0) {
                            v19 = i32(v19 + 4);
                        } else {
                            if (i32(v19 + 8) == b) {
                                v12 = i32(v19 + 0xC);
                                break;
                            }
                            v19 = i32(v19 + 4);
                        }
                        if (v19 == 0) {
                            v12 = i32(v12 + 0x14);
                            break;
                        }
                        v20 = i32(v19);
                    }
                }
            }
            if ((u8(v12 + 0x35) & 1) == 0) {
                v15 = (u8(v12 + 0x35) & -2) != 0 ? 1 : v15;
            } else {
                v24 = v14 == 0;
                v14 = 1;
                if (v24 == 0 && v15 != 0) {
                    r11 = f32(v12 + 0x1C) + f32(v12 + 0x30);
                    break;
                }
            }
            v29 = i32(0x3C39D4);
            if (v12 == v13) goto L13B08C;
        }
    }
    v29 = i32(0x3C39D4);
L13B08C:
    r30 = r11;
    if (v29 != 0) r30 = 0.0f;
    return ret_f(r30, v29);
}
DECOMP_PORT(0013AFC0, kDiffFloatRet)

static void decomp_0013B0B8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v4
    f32(self + 0x3C) = f32(self + 0x10);
    f32(self + 0x40) = -f32(self + 0xC);
    return;
}
DECOMP_PORT(0013B0B8, kDiffNoResult)

static void decomp_0013B0D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(self) == 0 || i32(i32(self + 0x2C) + 0x20) == 0) return ret(0);
    int32_t v15 = 1;
    if (!(f32(b) * f32(self + 0xC) + f32(b + 8) * f32(self + 0x10) < -1.0f)) v15 = 0;
    return ret(v15);
}
DECOMP_PORT(0013B0D0, 0)

static void decomp_0013B130(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(frame.sp + 8) = 0x2710;
    i32(frame.sp) = 0;
    i32(frame.sp + 4) = 0;
    call(f_00139968, 0x13B168, b, c, 0, frame.sp);
    int32_t v18 = i32(frame.sp + 8);
    u64(self) = u64(frame.sp);
    i32(self + 8) = v18;
    return ret(self);
}
DECOMP_PORT(0013B130, kDiffNoResult)

static void decomp_0013B198(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r6;
    int32_t v3 = c & 0xFFFF;
    if (v3 < 0) {
        Num r12 = to_float((c & 1) | (int32_t)((uint32_t)v3 >> 1));
        r6 = r12 + r12;
    } else {
        r6 = to_float(v3);
    }
    int32_t v21 = i32(i32(b + 0x2C) + 0x20);
    i32(self + 8) = 0;
    i32(self) = (int32_t)((uint32_t)c >> 0x10) * 0x3C + v21;
    f32(self + 4) = r6 * 0.000015259022f;
    return ret(self);
}
DECOMP_PORT(0013B198, kDiffNoResult)

static void decomp_0013B210(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = i32(b);
    int32_t v7 = i32(i32(v3 + 0x14) + 0x10);
    int32_t v8 = i32(v3 + 0x10);
    if (v7 == 0) v7 = i32(i32(self + 0x2C) + 0x1C);
    return ret(call(f_003A3BC8, 0x13B254, Num(f32(b + 4) * to_float(v7 - v8))) + v8);
}
DECOMP_PORT(0013B210, 0)

static void decomp_0013B268(void) {
    const int32_t self = arg(0);
    Num x0 = arg_f(0);
    Num r10;
    int32_t v1 = i32(self);
    int32_t v2 = 0;
    if (v1 != 0) {
        for (;;) {
            Num r6 = f32(v1 + 0x18);
            Num r7 = f32(self + 4);
            r10 = r7 + x0 / r6;
            if (!(1.0f < r10)) {
                f32(self + 4) = r10;
                if (v1 == 0) break;
                f32(self + 0x4C) = f32(v1 + 0x1C) + f32(v1 + 0x18) * f32(self + 4);
                return ret(v2);
            }
            int32_t v13 = i32(v1 + 0x14);
            i32(self + 4) = 0;
            int32_t v14 = i32(v13 + 0x10);
            v1 = v13;
            i32(self) = v13;
            v2 = v14 == 0 ? 1 : v2;
            x0 -= (1.0f - r7) * r6;
        }
    }
    i32(self + 0x4C) = 0;
    return ret(v2);
}
DECOMP_PORT(0013B268, 0)

static void decomp_0013B2F0(void) {
    const int32_t self = arg(0);
    Num x0 = arg_f(0);
    Num r10;
    int32_t v1 = i32(self);
    int32_t v2 = 0;
    if (v1 != 0) {
        for (;;) {
            Num r6 = f32(v1 + 0x18);
            Num r7 = f32(self + 4);
            r10 = r7 + x0 / r6;
            if (!(1.0f < r10)) {
                f32(self + 4) = r10;
                break;
            }
            int32_t v13 = i32(v1 + 0x14);
            i32(self + 4) = 0;
            int32_t v14 = i32(v13 + 0x10);
            v1 = v13;
            i32(self) = v13;
            v2 = v14 == 0 ? 1 : v2;
            x0 -= (1.0f - r7) * r6;
        }
    }
    return ret(v2);
}
DECOMP_PORT(0013B2F0, 0)

static void decomp_0013B358(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    call(f_0013A950, 0x13B37C, frame.sp, self, x0);
    uint64_t v14 = u64(frame.sp);
    int32_t v15 = i32(frame.sp + 8);
    u64(self) = v14;
    i32(self + 8) = v15;
    f32(self + 0x4C) = x0;
    return ret(v14);
}
DECOMP_PORT(0013B358, 0)

static void decomp_0013B3B0(void) {
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v11;
    int32_t v2 = i32(self + 0x38);
    i32(self + 0x6C) = 0;
    int32_t v3 = i32(i32(self) + 0x10);
    if (v2 == 0) {
        v10 = v3;
        v11 = i32(i32(self + 0x2C) + 0x1C);
    } else {
        int32_t v4 = i32(self + 0x2C);
        int32_t v6 = i32(v4 + 0x1C);
        v10 = modulou(v3 - v2 + v6, v6);
        v11 = i32(v4 + 0x1C);
    }
    int32_t v15 = (uint32_t)v10 >= (uint32_t)(int32_t)((uint32_t)v11 >> 1);
    i32(self + 0x68) = v15;
    return ret(v15);
}
DECOMP_PORT(0013B3B0, kDiffNoResult)

static void decomp_0013B408(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v21;
    int32_t v22;
    Num r27;
    int32_t i;
    int32_t v29;
    int32_t v31;
    int32_t v32;
    int32_t v40;
    Num r42;
    Num r43;
    call(f_00139388, 0x13B42C, self, b, c, e);
    call(f_0013B0B8, 0x13B434, self);
    v21 = self + 0xC;
    if (d != 0) {
        v22 = i32(self + 0x54);
        if (v22 != 0) {
            r27 = f32(kRaceClock);
            i = 0;
            v29 = i32(self + 0x58);
            if (v29 <= 0) {
                v31 = self + 0x14;
            } else {
                v21 = self + 0xC;
                v31 = self + 0x14;
                for (;;) {
                    v32 = i * 4;
                    ++i;
                    f32(v32 + v22) = r27 + 1000000.0f;
                    if (i >= v29) break;
                }
            }
            call(f_0013B3B0, 0x13B4A0, self);
            goto L13B4AC;
        }
    }
    v31 = self + 0x14;
L13B4AC:
    v40 = i32(self);
    f32(self + 0x50) = 0.0f;
    f32(self + 0x48) = 0.0f;
    r42 = f32(v40 + 0x18);
    r43 = f32(v40 + 0x1C);
    i32(self + 0x64) = 0;
    i32(self + 0x60) = 0;
    f32(self + 0x4C) = r43 + r42 * f32(self + 4);
    f32(self + 0x44) = f32(v21 + 4) * f32(self + 0x14) + -f32(self + 0xC) * f32(v31 + 4);
    return ret(v40);
}
DECOMP_PORT(0013B408, kDiffNoResult)

static void decomp_0013B518(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v29;
    int32_t v10 = call(f_0013E368, 0x13B538, b);
    if (v10 == i32(self + 0x28)) {
        v29 = 2;
    } else {
        i32(self + 0x28) = 5;
        i32(self) = 0;
        if (i32(self + 0x2C) != 0) call(f_0013DCE0, 0x13B55C, self + 0x2C);
        int32_t v22 = call(f_0013D9A8, 0x13B564, b);
        i32(self + 0x2C) = v22;
        if (v22 == 0) {
            v29 = 0;
        } else {
            i32(self + 0x28) = call(f_0013E368, 0x13B574, b);
            v29 = 1;
            i32(self + 0x38) = 0;
            i32(self + 0x60) = 0;
            if (i32(self + 0x54) != 0) i32(self + 0x58) = i16(i32(self + 0x2C) + 0x1E);
        }
    }
    return ret(v29);
}
DECOMP_PORT(0013B518, 0)

static void decomp_0013B5D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v4 = b + c;
    i32(self + 4) = b;
    i32(self + 8) = v4;
    int32_t v12 = call(f_0012E7D0, 0x13B5FC, v4 * 4, 0x3F3198 /* "dlatlong:times" */);
    i32(self) = v12;
    return ret(v12);
}
DECOMP_PORT(0013B5D0, kDiffNoResult)

static void decomp_0013B610(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v29;
    int32_t v10 = call(f_0013E368, 0x13B630, b);
    if (v10 == i32(self + 0x28)) {
        v29 = 2;
    } else {
        i32(self + 0x28) = 5;
        i32(self) = 0;
        if (i32(self + 0x2C) != 0) call(f_0013DCE0, 0x13B654, self + 0x2C);
        int32_t v22 = call(f_0013D9A8, 0x13B65C, b);
        i32(self + 0x2C) = v22;
        if (v22 == 0) {
            v29 = 0;
        } else {
            i32(self + 0x28) = call(f_0013E368, 0x13B66C, b);
            v29 = 1;
        }
    }
    return ret(v29);
}
DECOMP_PORT(0013B610, 0)

static void decomp_0013B698(void) {
    // reads register 2 on entry: v1
    return ret_f(0.0f);
}
DECOMP_PORT(0013B698, kDiffFloatRet)

static void decomp_0013B6A8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    Num x0 = arg_f(0);
    int32_t v6;
    int32_t v7;
    int32_t v9;
    Num r10;
    Num r11;
    Num r14;
    int32_t v19;
    int32_t v20;
    int32_t v22;
    int32_t v24;
    int32_t v25;
    Num r26;
    int32_t v27;
    int32_t v29;
    Num r30;
    v6 = i32(self + 8);
    u64(frame.sp) = u64(self);
    i32(frame.sp + 8) = v6;
    v7 = i32(frame.sp + 8);
    for (;;) {
        v9 = i32(frame.sp);
        r10 = f32(frame.sp + 4);
        r11 = f32(v9 + 0x18);
        r14 = r10 + x0 / r11;
        if (!(1.0f < r14)) {
            f32(frame.sp + 4) = r14;
            if (v7 != 0) {
                v24 = i32(v9 + 0x38);
                v25 = v9 + 0x2C;
                if (v24 != 0) {
                    r26 = r14;
                    v27 = i32(v24);
                    for (;;) {
                        if (v27 != 0) {
                            v24 = i32(v24 + 4);
                        } else {
                            if (i32(v24 + 8) == v7) {
                                v29 = i32(v24 + 0xC);
                                goto L13B7A4;
                            }
                            v24 = i32(v24 + 4);
                        }
                        if (v24 == 0) {
                            v29 = i32(v9 + 0x14);
                            goto L13B7A4;
                        }
                        v27 = i32(v24);
                    }
                }
            }
            v25 = v9 + 0x2C;
            r26 = r14;
            v29 = i32(v9 + 0x14);
L13B7A4:
            r30 = f32(v25);
            return ret_f(r30 + (f32(v29 + 0x2C) - r30) * r26, v29);
        }
        x0 -= (1.0f - r10) * r11;
        if (v7 != 0) {
            v19 = i32(v9 + 0x38);
            if (v19 == 0) {
                v22 = i32(v9 + 0x14);
                goto L13B744;
            }
            v20 = i32(v19);
            for (;;) {
                if (v20 != 0) {
                    v19 = i32(v19 + 4);
                } else {
                    if (i32(v19 + 8) == v7) {
                        v22 = i32(v19 + 0xC);
                        goto L13B744;
                    }
                    v19 = i32(v19 + 4);
                }
                if (v19 == 0) break;
                v20 = i32(v19);
            }
        }
        v22 = i32(v9 + 0x14);
L13B744:
        i32(frame.sp) = v22;
        i32(frame.sp + 4) = 0;
    }
}
DECOMP_PORT(0013B6A8, kDiffFloatRet)

static void decomp_0013B7C0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v7;
    Num r13;
    int32_t v1 = i32(b + 0x2C);
    i32(frame.sp) = 0;
    i32(frame.sp + 8) = 0x2710;
    int32_t v5 = i32(v1 + 0x24);
    i32(frame.sp + 4) = 0;
    i32(frame.sp) = v5;
    if (v5 != 0) {
        for (;;) {
            v7 = i32(frame.sp);
            int32_t v8 = i32(v7 + 0x14);
            if (x0 <= f32(v8 + 0x1C)) {
                r13 = f32(v7 + 0x1C);
                break;
            }
            if (u8(v8 + 0x34) != 3) {
                r13 = f32(v7 + 0x1C);
                break;
            }
            i32(frame.sp) = v8;
        }
        f32(frame.sp + 4) = (x0 - r13) / f32(v7 + 0x18);
    }
    i32(frame.sp + 8) = 0;
    int32_t v20 = i32(frame.sp + 8);
    u64(self) = u64(frame.sp);
    i32(self + 8) = v20;
    return ret(self);
}
DECOMP_PORT(0013B7C0, kDiffNoResult)

static void decomp_0013B850(void) {
    const int32_t self = arg(0);
    i32(self + 4) = 0;
    int32_t v2 = i32(i32(self + 0x2C) + 0x20);
    i32(self) = v2;
    return ret(v2);
}
DECOMP_PORT(0013B850, kDiffNoResult)

static void decomp_0013B868(void) {
    const int32_t self = arg(0);
    i32(self + 0x30) = 0;
    f32(self + 0xC) = 1.0f;
    i32(self + 0x28) = 5;
    i32(self + 4) = 0;
    i32(self) = 0;
    i32(self + 8) = 0;
    i32(self + 0x1C) = 0;
    i32(self + 0x20) = 0;
    i32(self + 0x10) = 0;
    i32(self + 0x14) = 0;
    i32(self + 0x18) = 0;
    i32(self + 0x24) = 0;
    i32(self + 0x2C) = 0;
    return ret(5);
}
DECOMP_PORT(0013B868, kDiffNoResult)

static void decomp_0013B8B0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self) = 0;
    i32(self + 4) = 0;
    i32(self + 0x34) = 0x3F32A0;
    i32(self + 8) = 0x2710;
    call(f_0013B868, 0x13B8E0, self);
    return ret(self);
}
DECOMP_PORT(0013B8B0, kDiffNoResult)

static void decomp_0013B8F8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self) = 0;
    i32(self + 8) = 0;
    i32(self + 4) = 0;
    return;
}
DECOMP_PORT(0013B8F8, kDiffNoResult)

static void decomp_0013B908(void) {
    const int32_t b = arg(1);
    return ret(b >> 0x10);
}
DECOMP_PORT(0013B908, 0)

static void decomp_0013B910(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = i32(self + 0x38);
    if (v2 == 0) return ret(b);
    int32_t v7 = i32(i32(self + 0x2C) + 0x1C);
    return ret(modulou(b - v2 + v7, v7));
}
DECOMP_PORT(0013B910, 0)

static void decomp_0013B948(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v22 = call(f_0013AF48, 0x13B988, self, d);
    return tail(frame, f_00139E10, self, b, c, d, v22, x0, x1);
}
DECOMP_PORT(0013B948, kDiffNoResult)

static void decomp_0013B9C8(void) {
    const int32_t self = arg(0);
    return ret(self + 0xC);
}
DECOMP_PORT(0013B9C8, 0)

static void decomp_0013B9D0(void) {
    const int32_t self = arg(0);
    return ret(self + 0x3C);
}
DECOMP_PORT(0013B9D0, 0)

static void decomp_0013B9D8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x50));
}
DECOMP_PORT(0013B9D8, kDiffFloatRet)

static void decomp_0013B9E0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x4C));
}
DECOMP_PORT(0013B9E0, kDiffFloatRet)

static void decomp_0013B9E8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x48));
}
DECOMP_PORT(0013B9E8, kDiffFloatRet)

static void decomp_0013B9F0(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v2
    return ret_f(f32(self + 0x44));
}
DECOMP_PORT(0013B9F0, kDiffFloatRet)

static void decomp_0013B9F8(void) {
    const int32_t self = arg(0);
    return ret(u8(i32(self) + 0x35));
}
DECOMP_PORT(0013B9F8, 0)

static void decomp_0013BA08(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self);
    return ret_f(f32(v1 + 0x30), v1);
}
DECOMP_PORT(0013BA08, kDiffFloatRet)

static void decomp_0013BA18(void) {
    const int32_t self = arg(0);
    int32_t v1;
    int32_t v2;
    int32_t v3;
    Num r4;
    int32_t v5;
    int32_t v6;
    int32_t v8;
    Num r9;
    v1 = i32(self + 8);
    v2 = i32(self);
    if (v1 == 0) {
        r4 = f32(self + 4);
    } else {
        v3 = i32(v2 + 0x38);
        r4 = f32(self + 4);
        if (v3 != 0) {
            v5 = v2 + 0x2C;
            v6 = i32(v3);
            for (;;) {
                if (v6 != 0) {
                    v3 = i32(v3 + 4);
                } else {
                    if (i32(v3 + 8) == v1) {
                        v8 = i32(v3 + 0xC);
                        goto L13BA6C;
                    }
                    v3 = i32(v3 + 4);
                }
                if (v3 == 0) {
                    v8 = i32(v2 + 0x14);
                    goto L13BA6C;
                }
                v6 = i32(v3);
            }
        }
    }
    v5 = v2 + 0x2C;
    v8 = i32(v2 + 0x14);
L13BA6C:
    r9 = f32(v5);
    return ret_f(r9 + (f32(v8 + 0x2C) - r9) * r4, v8);
}
DECOMP_PORT(0013BA18, kDiffFloatRet)

static void decomp_0013BA88(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self);
    return ret_f(f32(v1 + 0x28), v1);
}
DECOMP_PORT(0013BA88, kDiffFloatRet)

static void decomp_0013BA98(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v6 = 0;
    if (i32(self + 0x6C) == 0) v6 = call(f_0013B210, 0x13BAB4, self, self);
    return ret(v6);
}
DECOMP_PORT(0013BA98, 0)

static void decomp_0013BAC0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x24));
}
DECOMP_PORT(0013BAC0, 0)

static void decomp_0013BAC8(void) {
    return ret(0);
}
DECOMP_PORT(0013BAC8, 0)

static void decomp_0013BAD0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r8 = f32(c);
    f32(frame.sp + 4) = f32(c + 8);
    f32(frame.sp) = r8;
    call(f_0013B130, 0x13BAF8, self, b, frame.sp);
    return ret(self);
}
DECOMP_PORT(0013BAD0, 0)

static void decomp_0013BB10(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    call(f_0013A950, 0x13BB2C, frame.sp, self, x0);
    int32_t v14 = call(f_0013B210, 0x13BB38, self, frame.sp);
    i32(self + 0x38) = v14;
    return ret(v14);
}
DECOMP_PORT(0013BB10, 0)

static void decomp_0013BB50(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x38) = b;
    return;
}
DECOMP_PORT(0013BB50, 0)

static void decomp_0013BB58(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x68) = b;
    return;
}
DECOMP_PORT(0013BB58, 0)

static void decomp_0013BB60(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v15 = call_at(i32(i32(self + 0x34) + 0xC), 0x13BB8C, self);
    if (v15 != 1) return ret(v15);
    return tail(frame, f_0013B408, self, c, d, 1, 0);
}
DECOMP_PORT(0013BB60, kDiffNoResult)

static void decomp_0013BBD8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0013BD18, 0x13BBFC, self + 0x54, 2);
    return tail(frame, f_00139318, self, b);
}
DECOMP_PORT(0013BBD8, 0)

static void decomp_0013BC18(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 0x30) = b;
    return;
}
DECOMP_PORT(0013BC18, 0)

static void decomp_0013BC20(void) {
    return tail(f_0013B698);
}
DECOMP_PORT(0013BC20, 0)

static void decomp_0013BC28(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self);
    return ret_f(f32(v1 + 0x1C) + f32(v1 + 0x18) * f32(self + 4), v1);
}
DECOMP_PORT(0013BC28, kDiffFloatRet)

static void decomp_0013BC48(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v8
    return ret_f(f32(self + 0x10) * f32(self + 0x14) + -f32(self + 0xC) * f32(self + 0x18));
}
DECOMP_PORT(0013BC48, kDiffFloatRet)

static void decomp_0013BC70(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self);
    int32_t v2 = 3;
    if (v1 != 0) v2 = u8(v1 + 0x34);
    return ret(v2);
}
DECOMP_PORT(0013BC70, 0)

static void decomp_0013BC88(void) {
    const int32_t self = arg(0);
    return ret(self + 0xC);
}
DECOMP_PORT(0013BC88, 0)

static void decomp_0013BC90(void) {
    const int32_t self = arg(0);
    return ret(self);
}
DECOMP_PORT(0013BC90, 0)

static void decomp_0013BC98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 8) = b;
    return;
}
DECOMP_PORT(0013BC98, 0)

static void decomp_0013BCA0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 8));
}
DECOMP_PORT(0013BCA0, 0)

static void decomp_0013BCA8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x28));
}
DECOMP_PORT(0013BCA8, 0)

static void decomp_0013BCB0(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 0x2C) + 0x1C));
}
DECOMP_PORT(0013BCB0, 0)

static void decomp_0013BCC0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4 = i32(self + 0x2C) + b * 4;
    return ret_f(f32(v4 + 0xC), v4);
}
DECOMP_PORT(0013BCC0, kDiffFloatRet)

static void decomp_0013BCD8(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 0x2C) + 0x24));
}
DECOMP_PORT(0013BCD8, 0)

static void decomp_0013BCE8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x2C);
    return ret_f(f32(v1 + 0x18), v1);
}
DECOMP_PORT(0013BCE8, kDiffFloatRet)

static void decomp_0013BCF8(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(self + 0x2C) + 0x20));
}
DECOMP_PORT(0013BCF8, 0)

static void decomp_0013BD08(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x2C) != 0);
}
DECOMP_PORT(0013BD08, 0)

static void decomp_0013BD18(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    if (v7 != 0) call(f_0012DC38, 0x13BD40, v7);
    int32_t v13 = b & 1;
    i32(self) = 0;
    if (v13 == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0013BD18, kDiffNoResult)

static void decomp_0013BD78(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = b * (b - 1);
    i32(self) = b;
    int32_t v20 = (v10 + (int32_t)((uint32_t)v10 >> 0x1F)) >> 1;
    int32_t v27 = call(f_0012E7D0, 0x13BDD4, (1 < v20 ? v20 : 1) * 0x2C, 0x3F32E8 /* "proxer delta" */);
    int32_t v32 = i32(self);
    int32_t v33 = v27;
    int32_t v37 = v32 * (v32 - 1);
    int32_t v40 = (v37 + (int32_t)((uint32_t)v37 >> 0x1F)) >> 1;
    int32_t v42 = 1 < v40 ? v40 : 1;
    int32_t v43 = v42 - 1;
    if (v42 != 0) {
        for (;;) {
            i32(v33 + 0x28) = 0;
            i32(v33 + 0x24) = 0;
            --v43;
            i32(v33 + 0x20) = 0;
            i32(v33 + 0x1C) = 0;
            i32(v33 + 0x14) = -1;
            i32(v33 + 0xC) = -1;
            i32(v33) = 0;
            v33 += 0x2C;
            if (v43 == -1) break;
        }
    }
    i32(self + 8) = v27;
    int32_t v49 = b * 0xC;
    int32_t v54 = b * (v49 + 0x20);
    i32(self + 0xC) = v49 + 0x20;
    int32_t v56 = call(f_0012E9B0, 0x13BE68, 0x3F32F8 /* "proxer tab" */, v54);
    i32(self + 0x10) = v56;
    if (v56 != 0 && i32(self + 8) != 0) {
        call(f_003A5FD0, 0x13BE88, v56, 0, v54);
        call(f_0013BF38, 0x13BE90, self);
    }
    f32(self + 0x14) = call_f(f_0013AE88, 0x13BE98);
    return ret(self);
}
DECOMP_PORT(0013BD78, 0)

static void decomp_0013BEB8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0x10);
    if (v7 != 0) {
        call(f_0012DB78, 0x13BEE0, v7);
        i32(self + 0x10) = 0;
    }
    int32_t v13 = i32(self + 8);
    if (v13 != 0) {
        call(f_0012DC38, 0x13BEF8, v13);
        i32(self + 8) = 0;
    }
    i32(0x3CD170) = 0;
    if ((b & 1) == 0) return ret(0x3D0000);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0013BEB8, kDiffNoResult)

static void decomp_0013BF38(void) {
    int32_t v77 = result();
    const int32_t self = arg(0);
    int32_t i = 0;
    int32_t v6 = i32(self);
    int32_t v7 = v6;
    int32_t v8 = 0;
    if (v7 > 0) {
        int32_t v9 = i32(self + 0x10);
        int32_t v10 = i32(self + 0xC);
        for (;;) {
            int32_t v11 = v8 + 1;
            int32_t v17 = v8 * 4;
            int32_t v23 = v11;
            int32_t v24 = v8 * v10 + v9;
            i32(v24 + 0x18) = 1;
            i32(v24 + v17 + 0x20) = 0;
            i32(v24 + (v8 + v7) * 4 + 0x20) = 0;
            i32(v24 + (v8 + v7 * 2) * 4 + 0x20) = 0;
            if (v11 < v7) {
                int32_t v29 = i32(self + 8);
                int32_t v30 = v8 << 0x10;
                for (;;) {
                    int32_t v33 = v8 * v10;
                    int32_t v37 = i * 0x2C;
                    int32_t v39 = v6 * 2;
                    int32_t v45 = v23 * v10;
                    i32(v33 + v9 + v23 * 4 + 0x20) = v29 + v37;
                    int32_t v53 = v23 + v39;
                    i32(v33 + v9 + (v23 + v6) * 4 + 0x20) = i32(self + 8) + v37;
                    int32_t v65 = v23 << 0x10;
                    ++v23;
                    i32(v33 + v9 + v53 * 4 + 0x20) = i32(self + 8) + v37;
                    i32(v45 + v9 + v17 + 0x20) = i32(self + 8) + v37;
                    i32(v45 + v9 + (v8 + v6) * 4 + 0x20) = i32(self + 8) + v37;
                    i32(v45 + v9 + (v8 + v39) * 4 + 0x20) = i32(self + 8) + v37;
                    v29 = i32(self + 8);
                    int32_t v75 = v37 + v29;
                    i32(v75 + 0x14) = v65 >> 0x10;
                    i32(v75 + 0xC) = v30 >> 0x10;
                    v6 = i32(self);
                    ++i;
                    if (v23 >= v6) break;
                    v10 = i32(self + 0xC);
                }
            }
            v8 = v11;
            v7 = v6;
            v77 = v8 < v7;
            if (v77 == 0) break;
            v10 = i32(self + 0xC);
        }
    }
    return ret(v77);
}
DECOMP_PORT(0013BF38, kDiffNoResult)

static void decomp_0013C0B8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v71;
    int32_t v72;
    int32_t v15;
    int32_t contest_car;
    int32_t v23;
    int32_t v27;
    int32_t v29;
    int32_t v32;
    int32_t v33;
    Num r34;
    int32_t v36;
    int32_t v37;
    Num r38;
    Num r39;
    int32_t v40;
    Num r41;
    Num r42;
    Num r43;
    int32_t v44;
    int32_t v46;
    Num r47;
    Num r52;
    Num r54;
    Num r57;
    v15 = i32(self + 0x10) + b * i32(self + 0xC);
    contest_car = call(f_001BBED0, 0x13C0E8, b);
    v23 = call_at(i32(i32(contest_car) + 0x18), 0x13C0FC, contest_car);
    v27 = i32(v15 + 0x18);
    if (v27 == 0) {
        i8(v15 + 0x1C) = 0;
        f32(v15 + 8) = 0.0f;
        f32(v15 + 4) = 0.0f;
        f32(v15) = 0.0f;
        f32(v15 + 0xC) = 0.0f;
    } else {
        v29 = call(f_0013E328, 0x13C114, v23);
        v32 = i32(v23);
        v33 = i32(v23 + 8);
        r34 = f32(v23 + 0x44);
        i32(v15 + 0x14) = v29;
        if (v33 == 0) {
            v37 = v29;
            v40 = v32 + 0x2C;
            r38 = f32(v23 + 4);
            r39 = f32(v23 + 0x4C);
        } else {
            v36 = i32(v32 + 0x38);
            v37 = v29;
            if (v36 == 0) {
                r38 = f32(v23 + 4);
                r39 = f32(v23 + 0x4C);
                v40 = v32 + 0x2C;
            } else {
                r38 = f32(v23 + 4);
                r39 = f32(v23 + 0x4C);
                v40 = v32 + 0x2C;
                r41 = f32(v23 + 0x48);
                r42 = f32(v15 + 0xC);
                r43 = f32(v15 + 0x10);
                v44 = i32(v36);
                for (;;) {
                    if (v44 != 0) {
                        v36 = i32(v36 + 4);
                    } else {
                        if (i32(v36 + 8) == v33) {
                            v46 = i32(v36 + 0xC);
                            goto L13C1B0;
                        }
                        v36 = i32(v36 + 4);
                    }
                    if (v36 == 0) {
                        v46 = i32(v32 + 0x14);
                        goto L13C1B0;
                    }
                    v44 = i32(v36);
                }
            }
        }
        r41 = f32(v23 + 0x48);
        r42 = f32(v15 + 0xC);
        r43 = f32(v15 + 0x10);
        v46 = i32(v32 + 0x14);
L13C1B0:
        r47 = f32(v40);
        r52 = r34 + (r47 + (f32(v46 + 0x2C) - r47) * r38);
        if (v37 == 0) {
            r54 = r39 + f32(v32 + 0x30);
        } else {
            r52 = -r52;
            r54 = r39 + f32(v32 + 0x30);
            if (v37 != 0) r54 = f32(self + 0x14) - r54;
        }
        f32(v15 + 8) = r41;
        f32(v15) = r52;
        f32(v15 + 4) = r54;
        r57 = f32(v23 + 0x50);
        f32(v15 + 0xC) = r57;
        if (v37 != 0) f32(v15 + 0xC) = -r57;
        f32(v15 + 0x10) = r43 + ((f32(v15 + 0xC) - r42) * 59.939995f - r43) * 0.8f;
        v71 = u8(v32 + 0x35);
        i8(v15 + 0x1C) = v71;
        v72 = v71 & 0xFF;
        v27 = v72 & 1;
        if ((v72 & 0xFE) != 0 && v27 != 0) {
            v27 = i32(v23);
            if ((u8(i32(v27 + 0x14) + 0x35) & 1) == 0) {
                v27 = v72 & 0xFE;
                i8(v15 + 0x1C) = v27;
            }
        }
    }
    return ret(v27);
}
DECOMP_PORT(0013C0B8, kDiffNoResult)

static void decomp_0013C2B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = b * i32(self + 0xC);
    int32_t v14 = i32(self + 0x10) + v8;
    return tail(f_0013C9C8, self, v14 + i32(self) * 8 + 0x20, u64(0x3F3310), b, v14, v8);
}
DECOMP_PORT(0013C2B0, kDiffNoResult)

static void decomp_0013C2E8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9;
    int32_t i;
    int32_t v12;
    int32_t v13;
    int32_t v17;
    int32_t v18;
    int32_t contest_car;
    int32_t v26;
    Num r32;
    int32_t v37;
    int32_t v39;
    int32_t v40;
    int32_t v42;
    int32_t v44;
    int32_t v45;
    int32_t v46;
    int32_t v48;
    int32_t v49;
    int32_t v52;
    int32_t v53;
    int32_t v54;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    int32_t v67;
    int32_t v68;
    int32_t v85;
    int32_t v92;
    int32_t v93;
    v9 = i32(self);
    i = 0;
    if (v9 > 0) {
        v12 = i32(self + 0xC);
        for (;;) {
            v13 = i;
            v17 = i * v12;
            ++i;
            v18 = i32(self + 0x10) + v17;
            contest_car = call(f_001BBED0, 0x13C330, v13);
            v26 = call_at(i32(i32(contest_car) + 0x1C), 0x13C344, contest_car);
            f32(v18) = f32(v26 + 0x88);
            f32(v18 + 4) = f32(v26 + 0x90);
            f32(v18 + 8) = f32(v26 + 0x104);
            r32 = f32(v26 + 0x10C);
            i8(v18 + 0x1C) = 1;
            f32(v18 + 0xC) = r32;
            v9 = i32(self);
            if (i >= v9) break;
            v12 = i32(self + 0xC);
        }
    }
    v37 = v9 * (v9 - 1);
    v39 = v37 + (int32_t)((uint32_t)v37 >> 0x1F);
    v40 = v39 >> 1;
    if (v40 > 0) {
        v42 = 0;
        v44 = v40;
        if ((v40 & 1) == 0) {
            v54 = i32(self + 8);
L13C3D4:
            for (;;) {
                v44 -= 2;
                v55 = i32(self + 0xC);
                v56 = v42 + v54;
                v57 = i32(self + 0x10);
                v67 = i32(v56 + 0x14) * v55 + v57;
                v68 = v57 + i32(v56 + 0xC) * v55;
                f32(v56 + 0x24) = f32(v67 + 8) - f32(v68 + 8);
                f32(v56 + 0x28) = f32(v67 + 0xC) - f32(v68 + 0xC);
                f32(v56 + 0x1C) = f32(v67) - f32(v68);
                f32(v56 + 0x20) = f32(v67 + 4) - f32(v68 + 4);
                call(f_0013CD90, 0x13C444, v56);
                v85 = v42 + 0x2C;
                v46 = i32(self + 0xC);
                v42 += 0x58;
                v45 = v85 + i32(self + 8);
                v53 = i32(self + 0x10);
                v48 = v45;
                v49 = i32(v45 + 0xC);
                v52 = i32(v45 + 0x14) * v46;
                break;
            }
        } else {
            v45 = i32(self + 8);
            v44 = v40 - 1;
            v46 = i32(self + 0xC);
            v42 = 0x2C;
            v48 = v45;
            v49 = i32(v45 + 0xC);
            v52 = i32(v45 + 0x14) * v46;
            v53 = i32(self + 0x10);
        }
        v92 = v52 + v53;
        v93 = v53 + v49 * v46;
        f32(v45 + 0x24) = f32(v92 + 8) - f32(v93 + 8);
        f32(v45 + 0x28) = f32(v92 + 0xC) - f32(v93 + 0xC);
        f32(v45 + 0x1C) = f32(v92) - f32(v93);
        f32(v45 + 0x20) = f32(v92 + 4) - f32(v93 + 4);
        v39 = call(f_0013CD90, 0x13C4BC, v48);
        if (v44 != 0) {
            v54 = i32(self + 8);
            goto L13C3D4;
        }
    }
    return ret(v39);
}
DECOMP_PORT(0013C2E8, kDiffNoResult)

static void decomp_0013C4E0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    Num r65;
    Num r66;
    Num r131;
    Num r68;
    Num r138;
    int32_t v13;
    Num r80;
    int32_t v17;
    int32_t v83;
    int32_t v20;
    int32_t v21;
    int32_t v84;
    int32_t v93;
    int32_t v31;
    Num r98;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    Num r105;
    Num r106;
    int32_t v49;
    int32_t v50;
    Num r117;
    Num r118;
    Num r120;
    Num r123;
    Num r127;
    v13 = i32(self);
    v17 = v13 * (v13 - 1);
    v20 = (v17 + (int32_t)((uint32_t)v17 >> 0x1F)) >> 1;
    v21 = v20;
    if (v20 > 0) {
        v31 = 0;
        for (;;) {
            v35 = i32(self + 8);
            v36 = i32(self + 0xC);
            v37 = v31 + v35;
            v38 = i32(self + 0x10);
            v49 = i32(v37 + 0x14) * v36 + v38;
            v50 = v38 + i32(v37 + 0xC) * v36;
            f32(v37 + 0x24) = f32(v49 + 8) - f32(v50 + 8);
            f32(v37 + 0x28) = f32(v49 + 0xC) - f32(v50 + 0xC);
            f32(v37 + 0x1C) = f32(v49) - f32(v50);
            f32(v37 + 0x20) = f32(v49 + 4) - f32(v50 + 4);
            r65 = f32(self + 0x14);
            r66 = f32(v49 + 4) - f32(v50 + 4);
            r68 = abs(r66);
            if (r65 * 0.5f < r68 && ((u8(v50 + 0x1C) | u8(v49 + 0x1C)) & 8) == 0) {
                if (!(0.0f < r66)) {
                    r80 = 1.0f;
                } else {
                    r80 = -1.0f;
                }
                r66 += r80 * r65;
                r68 = abs(r66);
            }
            v83 = v31 + v35;
            f32(v83 + 0x20) = r66;
            v84 = 0;
            if (r68 < 5.334f && 1.143f < abs(f32(v83 + 0x1C))) v84 = 1;
            v93 = v31 + v35;
            i32(v83) = v84;
            f32(v93 + 4) = 123.0f;
            if ((u8(v50 + 0x1C) & u8(v49 + 0x1C)) == 0) {
                i32(v93 + 8) = 0;
            } else {
                if (i32(v93) != 0) {
                    i32(v93 + 8) = 1;
                    i32(v93 + 0x10) = 1;
                    goto L13C854;
                }
                r98 = f32(v50 + 0xC);
                if (0.0f <= r98 * f32(v49 + 0xC)) {
                    r117 = -1.0f;
                    r118 = f32(v93 + 0x20);
                    if (0.0f < r98) r117 = 1.0f;
                    r120 = r117 * r118;
                    if (!(0.0f < r120)) {
                        r131 = f32(v93 + 0x28);
                        i32(v93 + 8) = 0;
                        if (!(r117 * -r131 < -0.8888889f)) {
                            if (!(r117 * -r118 <= 26.67f)) {
                                i32(v93 + 0x10) = 0;
                                goto L13C854;
                            }
                            i32(v93 + 0x10) = 1;
                            f32(v93 + 4) = 8.0f;
                            goto L13C854;
                        }
                        r138 = -((r120 + 5.334f) / (r117 * r131));
                        if (r138 < 8.0f) {
                            f32(v93 + 4) = r138;
                        } else {
                            if (!(r117 * -r118 <= 26.67f)) {
                                i32(v93 + 0x10) = 0;
                                goto L13C854;
                            }
                            f32(v93 + 4) = r138;
                        }
                        i32(v93 + 0x10) = 1;
                        goto L13C854;
                    }
                    r123 = r117 * f32(v93 + 0x28);
                    i32(v93 + 0x10) = 0;
                    if (!(r123 < -0.8888889f)) {
                        if (!(r120 <= 26.67f)) {
                            i32(v93 + 8) = 0;
                            goto L13C854;
                        }
                        i32(v93 + 8) = 1;
                        f32(v93 + 4) = 8.0f;
                        goto L13C854;
                    }
                    r127 = -((r120 - 5.334f) / r123);
                    if (r127 < 8.0f) {
                        f32(v93 + 4) = r127;
                    } else {
                        if (!(r120 <= 26.67f)) {
                            i32(v93 + 8) = 0;
                            goto L13C854;
                        }
                        f32(v93 + 4) = r127;
                    }
                    i32(v93 + 8) = 1;
                    goto L13C854;
                }
                r105 = f32(v93 + 0x28);
                r106 = f32(v93 + 0x20);
                if (!(0.0f <= r105 * r106)) {
                    i32(v93 + 8) = 1;
                    i32(v93 + 0x10) = 1;
                    f32(v93 + 4) = (abs(r106) - 5.334f) / abs(r105);
                    goto L13C854;
                }
                i32(v93 + 8) = 0;
            }
            i32(v93 + 0x10) = 0;
L13C854:
            --v21;
            v20 = call(f_0013CD90, 0x13C860, v35 + v31);
            v31 += 0x2C;
            if (v21 == 0) break;
        }
    }
    return ret(v20);
}
DECOMP_PORT(0013C4E0, kDiffNoResult)

static void decomp_0013C898(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v5;
    int32_t v7;
    int32_t v9;
    int32_t v10;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    Num r23;
    int32_t v28;
    if (b != 0 && c != 0) {
        v5 = i32(self + 4);
        if (v5 != i32(b + 0xC)) {
            v7 = i32(b + 0x10);
        } else {
            v7 = i32(b + 8);
        }
        if (v5 != i32(c + 0xC)) {
            v9 = i32(c + 0x10);
        } else {
            v9 = i32(c + 8);
        }
        v10 = v7 != 0;
        if (v9 == 0) {
            if (v10 == 0) goto L13C900;
        } else if (v10 == 1) goto L13C900;
        return ret(v7 == 0 ? 1 : -1);
L13C900:
        if (v7 != 0 && v9 != 0) {
            v15 = i32(b);
            v16 = i32(c);
            if (v15 != 0) {
                v17 = v15 != 0;
            } else {
                v17 = v15 != 0;
                if (v16 == 0) {
                    r23 = f32(b + 4) - f32(c + 4);
                    if (abs(r23) < 0.01f) return ret(0);
                    v28 = 1;
                    if (0.0f < r23) return ret(v28);
                    return ret(-1);
                }
            }
            if (v16 == 0) {
                if (v17 == 0) return ret(0);
            } else if (v17 == 1) return ret(0);
            return ret(v15 != 0 ? 1 : -1);
        }
        return ret(0);
    }
    v28 = b != 0 ? -1 : 1;
    return ret(v28);
}
DECOMP_PORT(0013C898, 0)

static void decomp_0013C9C8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const uint64_t c = arg_pair(2);
    const int32_t d = arg(3);
    int32_t v43;
    int32_t v25;
    u64(frame.sp) = c;
    int32_t v8 = 0;
    int32_t v13 = 1;
    i32(self + 4) = d;
    int32_t v20 = i32(self);
    int32_t v21 = u16(frame.sp);
    int32_t v22 = i32(frame.sp + 4);
    for (;;) {
        int32_t v23 = 1;
        int32_t v24 = v20;
        v25 = v13 < v20;
        int32_t v26 = v13;
        if (v25 == 0) break;
        for (;;) {
            int32_t v30 = v26 * 4 + b;
            int32_t v39 = v26 - 2;
            if (call_at(v22, 0x13CA5C, self + (int16_t)v21, i32(v30 - 4), i32(v30)) <= 0) {
                v43 = v26 + 1;
            } else {
                int32_t v41 = i32(v30);
                v24 = v26 + 1;
                v43 = v24;
                i32(v30) = i32(v30 - 4);
                i32(v30 - 4) = v41;
                if (v23 != 0) v8 = -1 < v39 ? v39 : 0;
                v23 = 0;
            }
            v26 = v43;
            v25 = v26 < v20;
            v21 = u16(frame.sp);
            if (v25 == 0) {
                v13 = v8 + 1;
                v22 = i32(frame.sp + 4);
                v20 = v24;
                if (v23 == 0) break;
                return ret(v25);
            }
            v22 = i32(frame.sp + 4);
        }
    }
    return ret(v25);
}
DECOMP_PORT(0013C9C8, kDiffNoResult)

static void decomp_0013CAE8(void) {
    return tail(f_0013BF38, i32(0x3CD174));
}
DECOMP_PORT(0013CAE8, kDiffNoResult)

static void decomp_0013CAF8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x13CB0C, 0x446CF8);
    Num r10 = f32(0x3F0FF4);
    f32(0x446CF0) = r10;
    f32(0x446CF4) = r10;
    return ret_f(r10, 0x440000);
}
DECOMP_PORT(0013CAF8, kDiffFloatRet)

static void decomp_0013CB30(void) {
    Frame frame(0x20);
    int32_t v5 = i32(0x3CD174);
    if (v5 == 0) {
        i32(0x3CD174) = 0;
    } else {
        call(f_0013BEB8, 0x13CB54, v5, 3);
        i32(0x3CD174) = 0;
    }
    i32(0x3CD170) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(0013CB30, kDiffNoResult)

static void decomp_0013CB70(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v10 = call(f_0012E870, 0x13CB94, 0x18, 0x3F3340 /* "Proxer" */);
    int32_t v16 = call(f_0013BD78, 0x13CBA4, v10, self);
    i32(0x3CD170) = v16;
    i32(0x3CD174) = v16;
    return ret(v16);
}
DECOMP_PORT(0013CB70, kDiffNoResult)

static void decomp_0013CBC8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v11 = call(f_0013CEC8, 0x13CBF0, i32(0x3CD170), i32(self + 0x18));
    int32_t v17 = call(f_0013CEC8, 0x13CC00, i32(0x3CD170), i32(self + 0x18));
    return ret_f(f32(v17) + f32(i32(self) + 4) * f32(v11 + 8), v17);
}
DECOMP_PORT(0013CBC8, kDiffFloatRet | kDiffNoResult)

static void decomp_0013CC30(void) {
    const int32_t self = arg(0);
    f32(self + 0x1C) = -f32(self + 0x1C);
    f32(self + 0x20) = -f32(self + 0x20);
    f32(self + 0x24) = -f32(self + 0x24);
    Num r10 = -f32(self + 0x28);
    f32(self + 0x28) = r10;
    return ret_f(r10, self + 0x1C);
}
DECOMP_PORT(0013CC30, kDiffFloatRet)

static void decomp_0013CC70(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    uint64_t v20;
    int32_t v14 = call(f_0013CEC8, 0x13CC9C, i32(0x3CD170), b);
    int32_t v17 = i32(v14 + 0x14);
    if (b != i32(self + 0x14)) {
        v20 = v17 != 0;
    } else {
        v20 = v17 != 1;
    }
    if (v20 == 0) {
        v20 = u64(self + 0x24);
        u64(c) = v20;
    } else {
        f32(c) = -f32(self + 0x24);
        f32(c + 4) = -f32(self + 0x28);
    }
    return ret(v20);
}
DECOMP_PORT(0013CC70, kDiffNoResult)

static void decomp_0013CD00(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    uint64_t v20;
    int32_t v14 = call(f_0013CEC8, 0x13CD2C, i32(0x3CD170), b);
    int32_t v17 = i32(v14 + 0x14);
    if (b != i32(self + 0x14)) {
        v20 = v17 != 0;
    } else {
        v20 = v17 != 1;
    }
    if (v20 == 0) {
        v20 = u64(self + 0x1C);
        u64(c) = v20;
    } else {
        f32(c) = -f32(self + 0x1C);
        f32(c + 4) = -f32(self + 0x20);
    }
    return ret(v20);
}
DECOMP_PORT(0013CD00, kDiffNoResult)

static void decomp_0013CD90(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v5
    Num r1 = f32(self + 0x1C);
    Num r2 = f32(self + 0x20);
    f32(self + 0x18) = r1 * r1 + r2 * r2;
    return;
}
DECOMP_PORT(0013CD90, kDiffNoResult)

static void decomp_0013CDA8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = i16(0x3CD178);
    return ret(call_at(i32(0x3CD17C), 0x13CDDC, i32(0x3CD174) + v5, i32(self), i32(b), v5, 0x3D0000, 0x3CD178));
}
DECOMP_PORT(0013CDA8, 0)

static void decomp_0013CDE8(void) {
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v2;
    if (b == 0) {
        v2 = 1;
    } else {
        v2 = 1;
        if (c != 0) {
            Num r9 = f32(b + 0x18) - f32(c + 0x18);
            if (!(0.1f < r9)) {
                v2 = -1;
                if (!(r9 < -0.1f)) return ret(0);
            }
            return ret(v2);
        }
    }
    return ret(b != 0 ? -1 : v2);
}
DECOMP_PORT(0013CDE8, 0)

static void decomp_0013CE60(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v7 = i32(self + 0x10) + b * i32(self + 0xC);
    i32(v7 + 0x18) = c;
    return ret(v7);
}
DECOMP_PORT(0013CE60, kDiffNoResult)

static void decomp_0013CE78(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0013C0B8, 0x13CE94, self, b);
    int32_t v19 = i32(self + 0x10) + b * i32(self + 0xC);
    i32(v19 + 0x10) = 0;
    i32(v19 + 8) = 0;
    i32(v19 + 0xC) = 0;
    return ret(v19);
}
DECOMP_PORT(0013CE78, kDiffNoResult)

static void decomp_0013CEC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 0x10) + b * i32(self + 0xC));
}
DECOMP_PORT(0013CEC8, 0)

static void decomp_0013CEE0(void) {
    Frame frame(0x1A0);
    int32_t v49;
    int32_t v6 = i32(0x3CD180);
    if (v6 == -1) {
        call(f_00331DF0, 0x13CF28, 0x3F36F0 /* "AIDriver: league not set!" */);
        v6 = i32(0x3CD180);
    }
    int32_t v26 = i32(v6 * 4 + 0x446D08);
    int32_t i = 0;
    call(f_003A7068, 0x13CF60, frame.sp, 0x3F3710 /* "%s.val" */, v26 + 0x18);
    int32_t v38 = call(f_00134DD0, 0x13CF70, frame.sp);
    i32(v26) = 0;
    i32(v26 + 4) = 0;
    i32(v26 + 0x14) = 3;
    for (;;) {
        int32_t v44 = i32(v38);
        for (;;) {
            int32_t v45 = i;
            ++i;
            v49 = call_at(i32(v44 + 0xC), 0x13D060, v38, v45);
            if (v49 == 0) return ret(call(f_00134D60, 0x13D074, v38));
            int32_t v72 = call_at(i32(i32(v49) + 8), 0x13CF9C, v49);
            if (call(f_003A72D8, 0x13CFAC, v72, 0x3F3718 /* "Info" */) == 0) {
                int32_t v87 = call_at(i32(i32(v49) + 0x1C), 0x13CFCC, v49, 0x3F3720 /* "max_pack_size" */);
                int32_t v90 = i32(v49);
                i32(v26 + 0x14) = v87;
                int32_t v95 = call_at(i32(v90 + 0x2C), 0x13CFE4, v49, 0x3F3730 /* "yellow_flags" */);
                int32_t v98 = i32(v49);
                i32(v26) = v95;
                int32_t v103 = call_at(i32(v98 + 0x2C), 0x13CFFC, v49, 0x3F3740 /* "can_pit" */);
                int32_t v106 = i32(v49);
                i32(v26 + 4) = v103;
                Num r113 = call_f_at(i32(v106 + 0x24), 0x13D014, v49, 0x3F3748 /* "car_wid" */);
                int32_t v114 = i32(v49);
                f32(v26 + 8) = r113;
                Num r121 = call_f_at(i32(v114 + 0x24), 0x13D02C, v49, 0x3F3750 /* "car_len" */);
                int32_t v122 = i32(v49);
                f32(v26 + 0xC) = r121;
                f32(v26 + 0x10) = call_f_at(i32(v122 + 0x24), 0x13D044, v49, 0x3F3758 /* "lite_grip" */);
                break;
            }
            v44 = i32(v38);
        }
    }
}
DECOMP_PORT(0013CEE0, kDiffNoResult)

static void decomp_0013D0A8(void) {
    Frame frame(0xA0);
    int32_t v64;
    int32_t v66;
    int32_t i;
    int32_t v88;
    int32_t v26;
    int32_t v27;
    int32_t v39;
    int32_t v43;
    int32_t v45;
    int32_t v60;
    i32(0x3CD184) = 1;
    i = 0;
    i32(0x3CD180) = -1;
    for (;;) {
        v26 = i * 4;
        v27 = call(f_0012E870, 0x13D11C, 0x58, 0x3F3768 /* "league" */);
        i32(v26 + 0x446D08) = v27;
        call(f_003A5FD0, 0x13D13C, v27, 0, 0x58);
        v39 = i32(v26 + 0x446D08);
        if (i == 1) {
            v45 = 0x3F3650 /* "Modified" */;
        } else {
            if (i >= 2) {
                if (i == 2) {
                    v45 = 0x3F3660 /* "Truck" */;
                    goto L13D1B0;
                }
                if (i == 3) {
                    v45 = 0x3F3648 /* "Cup" */;
                    goto L13D1B0;
                }
                v43 = i;
            } else {
                if (i == 0) {
                    v45 = 0x3F3668 /* "Dirt" */;
                    goto L13D1B0;
                }
                v43 = i;
            }
            call(f_00331DF0, 0x13D1AC, 0x3F3670 /* "driver: bad league %d" */, v43);
            v45 = 0;
        }
L13D1B0:
        call(f_003A778C, 0x13D1B8, v39 + 0x18, v45);
        v60 = i32(v26 + 0x446D08);
        if (i == 1) {
            v66 = 0x3F3698 /* "ModfySet.res" */;
        } else {
            if (i >= 2) {
                if (i == 2) {
                    v66 = 0x3F36A8 /* "TruckSet.res" */;
                    goto L13D238;
                }
                if (i == 3) {
                    v66 = 0x3F3688 /* "Paint256.res" */;
                    goto L13D238;
                }
                v64 = i;
            } else {
                if (i == 0) {
                    v66 = 0x3F36B8 /* "HobbySet.res" */;
                    goto L13D238;
                }
                v64 = i;
            }
            call(f_00331DF0, 0x13D234, 0x3F36C8 /* "driver (paintname): bad league %d" */, v64);
            v66 = 0;
        }
L13D238:
        call(f_003A778C, 0x13D240, v60 + 0x38, v66);
        i32(0x3CD180) = i;
        if (i == -1) call(f_00331DF0, 0x13D254, 0x3F36F0 /* "AIDriver: league not set!" */);
        i32(0x446D24) = 5;
        i32(0x446D18) = 5;
        i32(0x446D20) = 5;
        i32(0x446D1C) = 5;
        call(f_0013CEE0, 0x13D270);
        ++i;
        v88 = i < 4;
        i32(0x3CD180) = -1;
        if (v88 == 0) {
            i32(0x3CD180) = 0;
            return ret(v88);
        }
    }
}
DECOMP_PORT(0013D0A8, kDiffNoResult)

static void decomp_0013D2B8(void) {
    const int32_t self = arg(0);
    return tail(f_0012A260, self);
}
DECOMP_PORT(0013D2B8, kDiffNoResult)

static void decomp_0013D2C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0012A0B8, self, b);
}
DECOMP_PORT(0013D2C0, kDiffNoResult)

static void decomp_0013D2C8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    return tail(f_00128CD0, self, b, c, d);
}
DECOMP_PORT(0013D2C8, kDiffNoResult)

static void decomp_0013D2D0(void) {
    const int32_t self = arg(0);
    return tail(f_00128DB8, self);
}
DECOMP_PORT(0013D2D0, kDiffNoResult)

static void decomp_0013D2D8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x13D2EC, 0x446D00));
}
DECOMP_PORT(0013D2D8, 0)

static void decomp_0013D2F8(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v36;
    call(f_003A778C, 0x13D31C, frame.sp, b);
    int32_t v19 = call(f_003A7E30, 0x13D328, frame.sp, 0x20);
    int32_t v20 = self;
    if (v19 != 0) {
        if ((uint32_t)call(f_003A78A0, 0x13D33C, v19) < (uint32_t)5) v19 = call(f_003A74B8, 0x13D350, frame.sp, 0x20);
        if (v19 != 0) {
            v36 = call(f_003A7068, 0x13D370, self, 0x3F3770 /* "%c %s" */, i8(frame.sp), v19 + 1);
            return ret(v36);
        }
        v20 = self;
    }
    v36 = call(f_003A778C, 0x13D384, v20, b);
    return ret(v36);
}
DECOMP_PORT(0013D2F8, kDiffNoResult)

static void decomp_0013D3A0(void) {
    i32(0x446D24) = 3;
    i32(0x446D20) = 2;
    i32(0x446D18) = 0;
    i32(0x446D1C) = 1;
    return ret(0x446D18);
}
DECOMP_PORT(0013D3A0, kDiffNoResult)

static void decomp_0013D3C8(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + 0x446D18));
}
DECOMP_PORT(0013D3C8, 0)

static void decomp_0013D3E0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v6 = call(f_0012A270, 0x13D3F4);
    int32_t i = 0;
    if (v6 > 0) {
        for (;;) {
            if (i32(i * 4 + 0x446D18) == self) {
                v16 = i;
                return ret(v16);
            }
            ++i;
            if (i >= v6) break;
        }
    }
    v16 = -1;
    return ret(v16);
}
DECOMP_PORT(0013D3E0, 0)

static void decomp_0013D448(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(b * 4 + 0x446D18) = self;
    return ret(0x446D18);
}
DECOMP_PORT_INSIDE(0013D448, kDiffNoResult)

static void decomp_0013D460(void) {
    Frame frame(0x10);
    return ret(call(f_0012A270, 0x13D470));
}
DECOMP_PORT(0013D460, 0)

static void decomp_0013D480(void) {
    int32_t self = arg(0);
    if (self == -1) self = i32(0x3CD180);
    return ret(i32(self * 4 + 0x446D08));
}
DECOMP_PORT(0013D480, 0)

static void decomp_0013D4B0(void) {
    return ret(i32(0x3CD180));
}
DECOMP_PORT(0013D4B0, 0)

static void decomp_0013D4C0(void) {
    Frame frame(0x40);
    call(f_0012DC30, 0x13D4E8, i32(0x446D08));
    i32(0x446D08) = 0;
    call(f_0012DC30, 0x13D4F4, i32(0x446D0C));
    i32(0x446D0C) = 0;
    call(f_0012DC30, 0x13D500, i32(0x446D10));
    i32(0x446D10) = 0;
    int32_t v22 = call(f_0012DC30, 0x13D50C, i32(0x446D14));
    i32(0x446D14) = 0;
    i32(0x3CD184) = 0;
    return ret(v22);
}
DECOMP_PORT(0013D4C0, kDiffNoResult)

static void decomp_0013D530(void) {
    i32(0x3CD180) = -1;
    return ret(-1);
}
DECOMP_PORT(0013D530, 0)

static void decomp_0013D540(void) {
    const int32_t self = arg(0);
    i32(0x3CD180) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(0013D540, 0)

static void decomp_0013D550(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v10;
    int32_t v12;
    int32_t v19;
    int32_t i;
    int32_t v22;
    int32_t v25;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v42;
    int32_t v43;
    int32_t v46;
    int32_t v47;
    int32_t v49;
    int32_t v51;
    int32_t v58;
    int32_t v59;
    v8 = i32(self + 0x2C);
    if (v8 > 0) {
        v10 = v8;
        v12 = (0 - v10) & 3;
        if (v12 == 0) {
            v19 = v10 - 4;
L13D5BC:
            for (;;) {
                if (v19 != 0) break;
                goto L13D5D4;
            }
        } else {
            if (v12 < 3) v10 = (1 >= v12 ? v10 - 1 : v10) - 1;
            v19 = v10 - 1;
            if (v19 == 0) goto L13D5D4;
        }
        v19 -= 4;
        goto L13D5BC;
    }
L13D5D4:
    i = 0;
    if (v8 > 0) {
        v22 = i * 4;
        for (;;) {
            ++i;
            v25 = self + i32(self + v22 + 0x30);
            i32(v25) = i32(v25) + self;
            v22 = i * 4;
            if (i >= i32(self + 0x2C)) break;
        }
    }
    call(f_0013E1B8, 0x13D61C);
    call(f_0013E1B8, 0x13D624);
    v38 = i32(self + 0x24);
    v39 = i32(self + 0x20);
    v40 = 0;
    v41 = 0;
L13D670:
    for (;;) {
        v42 = 1;
        for (;;) {
            v43 = i32(v39 + 0x14);
L13D6BC:
            for (;;) {
                if (v43 == v39) {
                    v40 = v42;
                } else {
                    if (u8(v43 + 0x34) != v40) {
                        if (v41 != 0) {
                            v40 = v42;
                            goto L13D6E4;
                        }
                    } else {
                        v41 = 1;
                    }
                    if (v40 == 0) {
                        v43 = i32(v43 + 0x14);
                        continue;
                    }
                    v46 = i32(v43 + 0x38);
                    if (v46 == 0) {
                        v43 = i32(v43 + 0x14);
                        continue;
                    }
                    v47 = i32(v46);
                    for (;;) {
                        if (v47 != 0) {
                            v46 = i32(v46 + 4);
                        } else {
                            if (i32(v46 + 8) == v40) {
                                v43 = i32(v46 + 0xC);
                                goto L13D6BC;
                            }
                            v46 = i32(v46 + 4);
                        }
                        if (v46 == 0) {
                            v43 = i32(v43 + 0x14);
                            goto L13D6BC;
                        }
                        v47 = i32(v46);
                    }
                }
L13D6E4:
                v49 = v40 < 3;
                if (v49 == 0) {
                    if (v38 != 0) {
                        v51 = v38;
                        v49 = u8(v51 + 0x34);
                        if (v49 == 3) {
                            for (;;) {
                                v51 = i32(v51 + 0x14);
                                v49 = u8(v51 + 0x34);
                                if (v49 != 3) break;
                            }
                        }
                    }
                    return ret(v49);
                }
                v41 = 0;
                if (v40 == 0) goto L13D670;
                v58 = i32(v39 + 0x38);
                v42 = v40 + 1;
                if (v58 == 0) break;
                v59 = i32(v58);
                for (;;) {
                    if (v59 != 0) {
                        v58 = i32(v58 + 4);
                    } else {
                        if (i32(v58 + 8) == v40) {
                            v43 = i32(v58 + 0xC);
                            break;
                        }
                        v58 = i32(v58 + 4);
                    }
                    if (v58 == 0) {
                        v43 = i32(v39 + 0x14);
                        break;
                    }
                    v59 = i32(v58);
                }
            }
        }
    }
}
DECOMP_PORT(0013D550, kDiffNoResult)

static void decomp_0013D740(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    int32_t v3;
    int32_t v26;
    int32_t v28;
    int32_t i;
    int32_t v36;
    int32_t v39;
    int32_t v40;
    int32_t v42;
    int32_t v56;
    int32_t v64;
    int32_t v65;
    int32_t v74;
    int32_t v76;
    int32_t v77;
    int32_t v86;
    int32_t v87;
    int32_t v96;
    int32_t v104;
    int32_t v105;
    int32_t v110;
    int32_t v111;
    v3 = self;
    i32(frame.sp + 0x70) = self;
    if ((v3 & -3841) == 4) {
        if ((v3 & 0x200) != 0) v3 = (~i32(0x3CD188) & 0x200) | (v3 & -513);
        v3 = (v3 & 0xF00) | i32(0x3CD188);
    }
    i32(frame.sp + 0x70) = v3;
    v26 = i32(0x3CD1B4);
    v28 = 0;
    if (v26 > 0) {
        if (i32(0x3CD194) != v3) {
            i = 1;
            for (;;) {
                if (i >= v26) break;
                v36 = i * 0xC;
                if (i32(v36 + 0x3CD194) == i32(frame.sp + 0x70)) {
                    v28 = v36 + 0x3CD190;
                    break;
                }
                ++i;
            }
        } else {
            v28 = 0x3CD190;
        }
        if (v28 != 0) {
            v39 = i32(v28 + 8);
            goto L13D958;
        }
    }
    v40 = i32(frame.sp + 0x70);
    v42 = call(f_00118CF8, 0x13D81C, v40);
    if (v42 != 0) {
        if (i32(v42 + 0x2C) != 0) {
            call(f_0013A2B0, 0x13D844, frame.sp, 1, v40 & -1281);
            if ((v40 & 0x400) != 0) i32(frame.sp + 8) = 2;
            v56 = i32(v42 + 0x20);
            call(f_0013B408, 0x13D86C, frame.sp, v56, v56 + 8, 0, 0);
            v64 = i32(v42 + 0x20);
            v65 = v64;
            for (;;) {
                call(f_0013A3A0, 0x13D888, frame.sp, v65, 0, 1);
                v74 = i32(i32(frame.sp) + 0x10);
                f32(v64 + 0x2C) = f32(frame.sp + 0x44);
                i32(v64 + 0x10) = v74;
                v64 = i32(v64 + 0x14);
                v65 = v64;
                if (v64 == i32(v42 + 0x20)) {
                    v76 = i32(v42 + 0x24);
                    v77 = i32(frame.sp + 0x2C);
                    if (v76 != 0) {
                        call(f_0013B408, 0x13D8D0, frame.sp, v76, v76 + 8, 0, i32(v77 + 0x24));
                        v86 = i32(v42 + 0x24);
                        v87 = v86;
                        for (;;) {
                            call(f_0013A3A0, 0x13D8E8, frame.sp, v87, 0, 1);
                            v96 = i32(i32(frame.sp) + 0x10);
                            f32(v86 + 0x2C) = f32(frame.sp + 0x44);
                            i32(v86 + 0x10) = v96;
                            v86 = i32(v86 + 0x14);
                            v87 = v86;
                            if (u8(v86 + 0x34) != 3) break;
                        }
                    }
                    i32(v42 + 0x2C) = 0;
                    call(f_0013BBD8, 0x13D91C, frame.sp, 2);
                    break;
                }
            }
        }
        if (v42 != 0) {
            v104 = i32(0x3CD1B4);
            v105 = i32(frame.sp + 0x70);
            i32(0x3CD1B4) = v104 + 1;
            v110 = v104 * 0xC + 0x3CD190;
            i32(v110) = v42;
            v28 = v110;
            i32(v110 + 4) = v105;
            i32(v110 + 8) = 0;
        }
    }
    v111 = 0;
    if (v28 == 0) return ret(v111);
    v39 = i32(v28 + 8);
L13D958:
    v111 = i32(v28);
    i32(v28 + 8) = v39 + 1;
    return ret(v111);
}
DECOMP_PORT(0013D740, 0)

static void decomp_0013D990(void) {
    const int32_t self = arg(0);
    return tail(f_003A7C70, 0x3CD1C0, self, 0x40);
}
DECOMP_PORT(0013D990, kDiffNoResult)

static void decomp_0013D9A8(void) {
    Frame frame(0x80);
    int32_t self = arg(0);
    int32_t v64;
    int32_t v6;
    int32_t v11;
    int32_t v23;
    int32_t v34;
    int32_t v101;
    int32_t v103;
    int32_t v51;
    int32_t v59;
    v6 = self;
    v11 = 0;
    if ((v6 & -3841) == 4) {
        if ((v6 & 0x200) != 0) self = (~i32(0x3CD188) & 0x200) | (v6 & -513);
        self = (self & 0xF00) | i32(0x3CD188);
        v6 = self;
    }
    v23 = v6 & 0x800;
    if ((v6 & 0x100) != 0) {
        if (v23 == 0) v11 = call(f_0013D740, 0x13DA24, self);
        if (v11 == 0) {
            v6 = (v6 & 0x200) | (i32(0x3CD188) & -513);
        } else {
            i32(v11) = 0x104F128B;
        }
    }
    v34 = v11;
    if (v11 == 0) {
        if ((v6 & 0x800) == 0) {
            if (i32(0x3C39D4) == 0) {
                v51 = 0;
                if (v6 == 5) {
                    call(f_00331DF0, 0x13DB70, 0x3F3808 /* "idealres: someone tried to use a centerline without specifyi" */);
                } else {
                    if ((uint32_t)v6 >= (uint32_t)6) {
                        v64 = (uint32_t)v6 < (uint32_t)0x202;
                        if (v6 == 0x201) {
                            v51 = 0x3F37F0 /* "bw_oval.ild" */;
                            goto L13DB84;
                        }
                        if (v64 == 0) {
                            if (v6 == 0x202) {
                                v51 = 0x3F3800 /* "bw.ild" */;
                                goto L13DB84;
                            }
                            if (v6 == 0x802) goto L13DB38;
                            v59 = v6;
                        } else {
                            if (v6 == 0x200) {
                                v51 = 0x3F37E0 /* "bw_fig8.ild" */;
                                goto L13DB84;
                            }
                            v59 = v6;
                        }
                    } else {
                        if (v6 == 1) goto L13DB38;
                        if (v6 == 0) {
                            v51 = 0x3F37B0 /* "fig8.ild" */;
                            goto L13DB84;
                        }
                        if (v6 == 2) {
                            v51 = 0x3F37D0 /* "track.ild" */;
                            goto L13DB84;
                        }
                        v59 = v6;
                    }
                    call(f_00331DF0, 0x13DB80, 0x3F3858 /* "idealres: No resname for type %d" */, v59);
                    goto L13DB84;
L13DB38:
                    v51 = 0x3F37C0 /* "oval.ild" */;
                }
L13DB84:
                call(f_003A7068, 0x13DB9C, frame.sp, 0x3F3880 /* "%s%s" */, 0x3CD1C0, v51);
                v11 = call(f_0013E070, 0x13DBA4, frame.sp);
            } else {
                v11 = call(f_00101470, 0x13DA80);
                if (v11 != 0) {
                    i32(v11) = 0x104F1289;
                    call(f_0013D550, 0x13DA9C, v11);
                }
            }
        }
        v34 = v11;
        if ((v6 & -3841) != 2 && v11 == 0) {
            v101 = (v6 & 0xF00) | 2;
            v103 = 0;
            if (v101 == 5) {
                call(f_00331DF0, 0x13DC8C, 0x3F3808 /* "idealres: someone tried to use a centerline without specifyi" */, v101);
            } else {
                if ((uint32_t)v101 >= (uint32_t)6) {
                    if (v101 == 0x201) {
                        v103 = 0x3F37F0 /* "bw_oval.ild" */;
                        goto L13DCA0;
                    }
                    if ((uint32_t)v101 >= (uint32_t)0x202) {
                        if (v101 == 0x202) {
                            v103 = 0x3F3800 /* "bw.ild" */;
                            goto L13DCA0;
                        }
                        if (v101 == 0x802) goto L13DC58;
                    } else if (v101 == 0x200) {
                        v103 = 0x3F37E0 /* "bw_fig8.ild" */;
                        goto L13DCA0;
                    }
                } else {
                    if (v101 == 1) goto L13DC58;
                    if (v101 == 0) {
                        v103 = 0x3F37B0 /* "fig8.ild" */;
                        goto L13DCA0;
                    }
                    if (v101 == 2) {
                        v103 = 0x3F37D0 /* "track.ild" */;
                        goto L13DCA0;
                    }
                }
                call(f_00331DF0, 0x13DC9C, 0x3F3858 /* "idealres: No resname for type %d" */, v101);
                goto L13DCA0;
L13DC58:
                v103 = 0x3F37C0 /* "oval.ild" */;
            }
L13DCA0:
            call(f_003A7068, 0x13DCB8, frame.sp, 0x3F3880 /* "%s%s" */, 0x3CD1C0, v103);
            v34 = call(f_0013E070, 0x13DCC0, frame.sp);
        }
    }
    return ret(v34);
}
DECOMP_PORT(0013D9A8, 0)

static void decomp_0013DCE0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v67;
    int32_t v70;
    int32_t v8;
    int32_t v9;
    int32_t v72;
    int32_t v77;
    int32_t v15;
    int32_t v16;
    int32_t v80;
    int32_t v84;
    int32_t v87;
    int32_t v28;
    int32_t v29;
    int32_t v31;
    int32_t v34;
    int32_t v39;
    int32_t v44;
    int32_t v46;
    int32_t v47;
    int32_t v48;
    int32_t v49;
    int32_t v50;
    int32_t v52;
    int32_t v57;
    int32_t v60;
    int32_t v62;
#ifndef DECOMP_PARITY_TEST
    if (self == 0) return ret(0);
    v8 = i32(self);
    if (v8 == 0) return ret(0);
    v9 = i32(v8);
    if (decomp_guards::iline_destroy_should_noop(self, v8, v9)) {
        // Already destroyed or zero-initialized ILine; clear pointer safely instead of panicking.
        i32(self) = 0;
        return ret(0);
    }
#else
    v8 = i32(self);
    v9 = i32(v8);
#endif
    if (v9 == 0x104F128A) {
        v16 = call(f_00132548, 0x13DD4C, v8);
        i32(self) = 0;
    } else {
        if (0x104F128A < v9) {
            if (v9 == 0x104F128B) {
                v16 = i32(0x3CD1B4);
                v28 = 0;
                if (v16 <= 0) goto L13DFAC;
                v29 = v16;
                v31 = v29 & 3;
                v34 = 0x3CD190;
                if (v29 > 0) {
                    if (v31 == 0) {
                        v50 = i32(v34);
                        goto L13DE44;
                    }
                    if (v31 < 2) {
                        v49 = i32(v34);
                        goto L13DE28;
                    }
                    if (v31 < 3) {
                        v47 = i32(v34);
                    } else {
                        if (i32(0x3CD190) == v8) {
                            v16 = i32(v34 + 8) - 1;
                            i32(v34 + 8) = v16;
                            if (v16 != 0) goto L13DFAC;
                            i32(v8) = 0x104F128A;
                            v39 = i32(v34 + 0x24);
                            i32(v34 + 0x24) = v39 - 1;
                            v44 = v39 * 0xC + v34 - 0xC;
                            v16 = 0x3CD190;
                            v46 = i32(v44 + 8);
                            u64(0x3CD190) = u64(v44);
                            i32(0x3CD198) = v46;
                            i32(self) = 0;
                            return ret(v16);
                        }
                        v34 += 0xC;
                        v28 = 1;
                        v47 = i32(v34);
                    }
                    if (v47 == v8) {
                        v48 = i32(v34 + 8);
                        goto L13DE50;
                    }
                    v34 += 0xC;
                    ++v28;
                }
                v49 = i32(v34);
L13DE28:
                if (v49 == v8) {
                    v48 = i32(v34 + 8);
                    goto L13DE50;
                }
                ++v28;
                v16 = v28 < v29;
                v34 += 0xC;
                if (v16 == 0) goto L13DFAC;
L13DE40:
                for (;;) {
                    v50 = i32(v34);
                    break;
                }
L13DE44:
                if (v50 != v8) {
                    v52 = v34 + 0xC;
                    if (i32(v34 + 0xC) == v8) {
                        v16 = i32(v52 + 8) - 1;
                        i32(v52 + 8) = v16;
                        if (v16 != 0) goto L13DFAC;
                        i32(v8) = 0x104F128A;
                        v16 = i32(0x3CD1B4) - 1;
                        v57 = v16 * 0xC;
                        i32(0x3CD1B4) = v16;
                        v60 = i32(v57 + 0x3CD198);
                        u64(v34 + 0xC) = u64(v57 + 0x3CD190);
                        i32(v34 + 0x14) = v60;
                        i32(self) = 0;
                        return ret(v16);
                    }
                    v62 = v34 + 0x18;
                    if (i32(v34 + 0x18) == v8) {
                        v16 = i32(v62 + 8) - 1;
                        i32(v62 + 8) = v16;
                        if (v16 != 0) goto L13DFAC;
                        i32(v8) = 0x104F128A;
                        v16 = i32(0x3CD1B4) - 1;
                        v67 = v16 * 0xC;
                        i32(0x3CD1B4) = v16;
                        v70 = i32(v67 + 0x3CD198);
                        u64(v34 + 0x18) = u64(v67 + 0x3CD190);
                        i32(v34 + 0x20) = v70;
                        i32(self) = 0;
                        return ret(v16);
                    }
                    v72 = v34 + 0x24;
                    if (i32(v34 + 0x24) != v8) {
                        v28 += 4;
                        v16 = v28 < v29;
                        v34 += 0x30;
                        if (v16 != 0) goto L13DE40;
                        i32(self) = 0;
                        return ret(v16);
                    }
                    v16 = i32(v72 + 8) - 1;
                    i32(v72 + 8) = v16;
                    if (v16 != 0) goto L13DFAC;
                    i32(v8) = 0x104F128A;
                    v16 = i32(0x3CD1B4) - 1;
                    v77 = v16 * 0xC;
                    i32(0x3CD1B4) = v16;
                    v80 = i32(v77 + 0x3CD198);
                    u64(v34 + 0x24) = u64(v77 + 0x3CD190);
                    i32(v34 + 0x2C) = v80;
                    i32(self) = 0;
                    return ret(v16);
                }
                v48 = i32(v34 + 8);
L13DE50:
                v16 = v48 - 1;
                i32(v34 + 8) = v16;
                if (v16 != 0) goto L13DFAC;
                i32(v8) = 0x104F128A;
                v16 = i32(0x3CD1B4) - 1;
                v84 = v16 * 0xC;
                i32(0x3CD1B4) = v16;
                v87 = i32(v84 + 0x3CD198);
                u64(v34) = u64(v84 + 0x3CD190);
                i32(v34 + 8) = v87;
                goto L13DFAC;
            }
            v16 = 0x104F128C;
            if (v9 == 0x104F128C) {
                i32(self) = 0;
                return ret(v16);
            }
            v15 = i32(v8);
        } else {
            if (v9 == 0x104F1289) {
                v16 = call(f_00101458, 0x13DD5C);
                i32(self) = 0;
                return ret(v16);
            }
            v15 = i32(v8);
        }
        v16 = call(f_00331DF0, 0x13DFAC, 0x3F3888 /* "ILineDestroy: Unrecognized alloc mode! 0x%x" */, v15);
L13DFAC:
        i32(self) = 0;
    }
    return ret(v16);
}
DECOMP_PORT(0013DCE0, kDiffNoResult)

static void decomp_0013DFC0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    u64(frame.sp) = u64(self + 8);
    Num r6 = f32(frame.sp);
    Num r7 = f32(frame.sp + 4);
    Num r10 = rsqrt(1.0f, r6 * r6 + r7 * r7);
    f32(frame.sp + 4) = r7 * r10;
    f32(frame.sp) = r6 * r10;
    int32_t v13 = i32(self + 0x14);
    u64(frame.sp + 0x10) = u64(v13 + 8);
    Num r15 = f32(frame.sp + 0x10);
    Num r16 = f32(frame.sp + 0x14);
    Num r20 = rsqrt(1.0f, r15 * r15 + r16 * r16);
    Num r22 = r16 * r20;
    Num r23 = f32(self + 0x18);
    Num r24 = r15 * r20;
    Num r25 = r22 - f32(frame.sp + 4);
    f32(frame.sp + 0x14) = r22;
    Num r26 = r24 - f32(frame.sp);
    f32(frame.sp + 0x10) = r24;
    f32(frame.sp + 0x24) = r25;
    f32(frame.sp + 0x20) = r26;
    return ret_f(sqrt(r26 * r26 + r25 * r25) / r23, v13);
}
DECOMP_PORT(0013DFC0, kDiffFloatRet)

static void decomp_0013E070(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v11 = call(f_00132638, 0x13E098, self, 0x494C494E, frame.sp, frame.sp + 4, 0, frame.sp + 8);
    int32_t v14 = v11;
    i32(frame.sp + 0xC) = v11;
    if (v14 != 0) {
        i32(v14) = 0x104F128A;
        int32_t v18 = 0;
        if (i32(frame.sp + 4) != 0) {
            int32_t v19 = i32(frame.sp);
            if (v19 != 0x1B) {
                call(f_00331E48, 0x13E130, 0x3F3998 /* "ideal: bad IdealLineRes version (%d != %d)" */, v19, 0x1B);
            } else {
                int32_t v21 = i32(v14 + 8);
                int32_t v23 = i32(v14 + 4);
                if (v21 == 0x3C && v23 == 0x30) {
                    v18 = 1;
                    if (i32(frame.sp + 8) == 0) {
                        v14 = i32(frame.sp + 0xC);
                        return ret(v14);
                    }
                    call(f_0013D550, 0x13E0FC, v14);
                } else {
                    call(f_00331E48, 0x13E11C, 0x3F3948 /* "ideal: IdealLineRes has mismatched sizes ilseg:(%x vs %x) re" */, v21, 0x3C, v23, 0x30, i32(frame.sp + 8));
                }
            }
            v14 = i32(frame.sp + 0xC);
            if (v18 != 0) return ret(v14);
        }
        call(f_0013DCE0, 0x13E140, frame.sp + 0xC);
        i32(frame.sp + 0xC) = 0;
        v14 = 0;
    }
    return ret(v14);
}
DECOMP_PORT(0013E070, 0)

static void decomp_0013E160(void) {
    Frame frame(0x10);
    call(f_00119290, 0x13E174, 0x446D38);
    Num r10 = f32(0x3F0FF4);
    i32(0x446D34) = (int32_t)0xFFFF0000u;
    f32(0x446D2C) = r10;
    i32(0x446D28) = 0x7F000000;
    f32(0x446D30) = r10;
    i32(0x3CD1B4) = 0;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(0013E160, kDiffFloatRet)

static void decomp_0013E1B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E1B8, kDiffNoResult)

static void decomp_0013E1C0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    uint64_t v14 = u64(0x3F38F0);
    int32_t v15 = i32(0x3F38F8);
    u64(frame.sp) = u64(0x3F38E8);
    u64(frame.sp + 8) = v14;
    i32(frame.sp + 0x10) = v15;
    call(f_003A778C, 0x13E228, self, i32(frame.sp + (c & -3841) * 4));
    if ((c & 0x200) != 0) call(f_003A738C, 0x13E240, self, 0x3F3900 /* "-BW" */);
    if ((c & 0x400) != 0) call(f_003A738C, 0x13E258, self, 0x3F3908 /* "-SC" */);
    if ((c & 0x100) != 0) call(f_003A738C, 0x13E270, self, 0x3F3910 /* "-GC" */);
    if ((c & 0x800) != 0) call(f_003A738C, 0x13E288, self, 0x3F3918 /* "-AR" */);
    int32_t v59 = self;
    if ((uint32_t)call(f_003A78A0, 0x13E290, self) >= (uint32_t)b) {
        call(f_00331DF0, 0x13E2A8, 0x3F3920 /* "idealres: LineTypeString overrun" */);
        v59 = self;
    }
    return ret(v59);
}
DECOMP_PORT(0013E1C0, 0)

static void decomp_0013E2C8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    u64(frame.sp) = u64(self + 8);
    int32_t v5 = i32(self + 0x14);
    int32_t v6 = 1;
    Num r8 = f32(frame.sp + 4);
    Num r9 = -f32(frame.sp);
    f32(frame.sp) = r8;
    f32(frame.sp + 4) = r9;
    if (!(r8 * f32(v5 + 8) + r9 * f32(v5 + 0xC) < 0.0f)) v6 = 0;
    return ret(v6);
}
DECOMP_PORT(0013E2C8, 0)

static void decomp_0013E328(void) {
    const int32_t self = arg(0);
    return ret(((i32(self + 0x28) ^ i32(0x3CD188)) >> 9) & 1);
}
DECOMP_PORT(0013E328, 0)

static void decomp_0013E348(void) {
    return ret(0x3CD1C0);
}
DECOMP_PORT(0013E348, 0)

static void decomp_0013E358(void) {
    const int32_t self = arg(0);
    i32(0x3CD188) = self;
    return ret(0x3D0000);
}
DECOMP_PORT(0013E358, kDiffNoResult)

static void decomp_0013E368(void) {
    int32_t self = arg(0);
    int32_t v5 = self & 0x200;
    if ((self & -3841) == 4) {
        if (v5 != 0) self = (~i32(0x3CD188) & 0x200) | (self & -513);
        self = (self & 0xF00) | i32(0x3CD188);
    }
    return ret(self);
}
DECOMP_PORT(0013E368, 0)

static void decomp_0013E3B0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E3B0, 0)

static void decomp_0013E3B8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E3B8, 0)

static void decomp_0013E3C0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E3C0, 0)

static void decomp_0013E3C8(void) {
    int32_t self = arg(0);
    int32_t v5 = self & 0x200;
    if ((self & -3841) == 4) {
        if (v5 != 0) self = (~i32(0x3CD188) & 0x200) | (self & -513);
        self = (self & 0xF00) | i32(0x3CD188);
    }
    return ret(self);
}
DECOMP_PORT(0013E3C8, 0)

static void decomp_0013E410(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E410, 0)

static void decomp_0013E418(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E418, kDiffNoResult)

static void decomp_0013E420(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E420, kDiffNoResult)

static void decomp_0013E428(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E428, kDiffNoResult)

static void decomp_0013E430(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E430, kDiffNoResult)

static void decomp_0013E438(void) {
    return ret(0);
}
DECOMP_PORT(0013E438, 0)

static void decomp_0013E440(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E440, 0)

static void decomp_0013E448(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E448, 0)

static void decomp_0013E450(void) {
    return ret(0);
}
DECOMP_PORT(0013E450, 0)

static void decomp_0013E458(void) {
    return ret(0);
}
DECOMP_PORT(0013E458, 0)

static void decomp_0013E460(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E460, 0)

static void decomp_0013E468(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E468, 0)

static void decomp_0013E470(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E470, kDiffNoResult)

static void decomp_0013E478(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E478, kDiffNoResult)

static void decomp_0013E480(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E480, kDiffNoResult)

static void decomp_0013E488(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E488, kDiffNoResult)

static void decomp_0013E490(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013E490, 0)

static void decomp_0013E498(void) {
    return ret(0);
}
DECOMP_PORT(0013E498, 0)

static void decomp_0013E4A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r46;
    int32_t v52;
    if (c != 0) i32(c) = 0;
    Num r14 = (f32(self + 0x14) - f32(self + 8)) * 0.5f;
    Num r17 = f32(self + 0x10) - f32(self + 4);
    Num r18 = abs(r14);
    Num r20 = f32(self + 0xC) - f32(self);
    if (r18 <= 1.1920929e-06f) {
        v52 = 0;
    } else {
        Num r28 = r17 * r17 - r14 * (r20 * 4.0f);
        if (!(0.0f <= r28)) {
            v52 = 0;
            if (c == 0) return ret(v52);
            Num r58 = (r18 + r18) * (max(0.0f, -r17) + r17);
            f32(c) = (r58 * r58 - r28) / (r20 + r20);
        } else {
            Num r30 = sqrt(r28);
            Num r31 = -r17;
            Num r32 = r14 + r14;
            f32(frame.sp + 0x24) = (r31 - r30) / r32;
            f32(frame.sp + 0x20) = (r31 + r30) / r32;
            u64(frame.sp + 0x10) = u64(frame.sp + 0x20);
            u64(frame.sp) = u64(frame.sp + 0x10);
            Num r39 = f32(frame.sp);
            Num r40 = f32(frame.sp + 4);
            if (r39 * r40 < 0.0f) {
                r46 = max(r40, r39);
            } else if (!(0.0f <= r39)) {
                r46 = -1.0f;
            } else {
                r46 = min(r40, r39);
            }
            f32(b) = r46;
            v52 = 1;
            if (0.0f <= f32(b)) return ret(v52);
        }
        v52 = 0;
    }
    return ret(v52);
}
DECOMP_PORT(0013E4A0, 0)

static void decomp_0013E630(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v34;
    Num r44;
    Num r11 = f32(self + 0xC) - f32(self);
    if (abs(r11) <= 1.1920929e-06f) {
        v34 = -1;
        i32(0x446D48) = -1;
        r44 = 0.0f;
    } else {
        if (abs(f32(self + 0x14) - f32(self + 8)) <= 1.1920929e-06f) {
            Num r51 = f32(self + 0x10) - f32(self + 4);
            Num r52 = r51 * r11;
            r44 = r51 * r51 / (r11 + r11);
            if (r52 < 0.0f) r44 = -r44;
            int32_t v57 = 1;
            if (!(r52 < 0.0f)) v57 = 0;
            v34 = v57 != 0 ? -3 : -2;
            i32(0x446D48) = v34;
        } else {
            int32_t v28 = call(f_0013E4A0, 0x13E6B8, self, frame.sp, frame.sp + 4);
            Num r31 = f32(frame.sp);
            if (v28 == 0) {
                v34 = -4;
                i32(0x446D48) = -4;
                r44 = f32(frame.sp + 4);
            } else {
                Num r33 = f32(self + 0x14);
                v34 = -5;
                Num r35 = f32(self + 0x10);
                Num r37 = f32(self + 4);
                i32(0x446D48) = -5;
                r44 = (r33 * r31 + r35 - r37) / max(0.01f, r31);
            }
        }
    }
    return ret_f(r44, v34);
}
DECOMP_PORT(0013E630, kDiffFloatRet | kDiffNoResult)

static void decomp_0013E798(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x13E7AC, 0x446D40));
}
DECOMP_PORT(0013E798, 0)

static void decomp_0013E7B8(void) {
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    Num r1 = -x3;
    Num r6 = -x1 / r1;
    int32_t v15 = 0;
    if (x0 < x2 * r6 + r1 * r6 * (r6 * 0.5f) || x0 < 0.0f) v15 = 1;
    return ret(v15);
}
DECOMP_PORT(0013E7B8, 0)

static void decomp_0013E818(void) {
    return ret(i32(0x446D48));
}
DECOMP_PORT(0013E818, 0)

static void decomp_0013E828(void) {
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    // reads register 2 on entry: v13
    if (!(x1 < x0) || !(x0 < 0.0f)) return ret_f(min(11.772001f, x0));
    Num r5 = x0 / x1;
    return ret_f((x1 - 9.81f) * (r5 * r5) + 9.81f);
}
DECOMP_PORT(0013E828, kDiffFloatRet | kDiffNoResult)

static void decomp_0013E890(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    Num r44;
    int32_t v46;
    Num r12 = f32(self + 0x10);
    i32(0x446D48) = -6;
    if (0.0f < r12 && f32(self + 0x14) < 0.0f) {
        int32_t v19 = call(f_0013E4A0, 0x13E8EC, self, frame.sp + 0x20, 0);
        Num r22 = f32(frame.sp + 0x20);
        if (v19 != 0) {
            Num r23 = f32(self + 0x10);
            Num r26 = -r23 / f32(self + 0x14);
            if (r26 <= r22) {
                uint64_t v30 = u64(self + 8);
                uint64_t v31 = u64(self + 0x10);
                u64(frame.sp) = u64(self);
                u64(frame.sp + 8) = v30;
                u64(frame.sp + 0x10) = v31;
                Num r37 = f32(self + 0xC);
                Num r38 = f32(self + 0x14);
                f32(frame.sp + 0x10) = 0.0f;
                f32(frame.sp + 0x14) = 0.0f;
                f32(frame.sp + 0xC) = r37 + r26 * r23 + r38 * (r26 * r26 * 0.5f);
                r44 = call_f(f_0013E630, 0x13E980, frame.sp);
                v46 = i32(0x446D48) + 6;
                i32(0x446D48) = v46;
                return ret_f(r44, v46);
            }
        }
    }
    call(f_0013E630, 0x13E998, self);
    v46 = result();
    r44 = result_f();
    return ret_f(r44, v46);
}
DECOMP_PORT(0013E890, kDiffFloatRet | kDiffNoResult)

static void decomp_0013E9B8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x13E9CC, 0x446D60);
    Num r10 = f32(0x3F0FF4);
    f32(0x446D54) = r10;
    i32(0x446D50) = (int32_t)0xFFFF0000u;
    i32(0x446D5C) = (int32_t)0xFFFF0000u;
    f32(0x446D58) = r10;
    return ret_f(r10, 0x440000);
}
DECOMP_PORT(0013E9B8, kDiffFloatRet)

static void decomp_0013EA08(void) {
    return ret_f(f32(0x3CD200), 0x3D0000);
}
DECOMP_PORT(0013EA08, kDiffFloatRet | kDiffNoResult)

static void decomp_0013EA18(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 0x14);
    f32(0x3CD200) = 2.9720001f;
    if ((v1 & 0x800) != 0) f32(0x3CD200) = 7.852f;
    Num r12 = f32(0x3CD200);
    if ((v1 & 0x8000) != 0) f32(0x3CD200) = r12 + 6.1000004f;
    if (v1 == 0x11F) f32(0x3CD200) = f32(0x3CD200) + 5.0f;
    Num r25 = f32(0x3CD200);
    if ((v1 & 0x20000) != 0) f32(0x3CD200) = r25 + 6.1000004f;
    Num r32 = f32(0x3CD200);
    if (v1 == 0x402112) f32(0x3CD200) = r32 + 3.0500002f;
    return ret(0x402112);
}
DECOMP_PORT(0013EA18, kDiffNoResult)

static void decomp_0013EAF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013EAF0, kDiffNoResult)

static void decomp_0013EAF8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x13EB0C, 0x446D70);
    i32(0x446D6C) = (int32_t)0xFFFF0000u;
    i32(0x446D68) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(0013EAF8, 0)

static void decomp_0013EB30(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013EB30, kDiffNoResult)

static void decomp_0013EB38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0013EB38, 0)

static void decomp_0013EB40(void) {
    return ret(0);
}
DECOMP_PORT(0013EB40, 0)

static void decomp_0013EB48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r5;
    int32_t v7;
    Num r16;
    Num r31;
    int32_t v32;
    Num r42;
    Num r56;
    int32_t v57;
    Num r67;
    Num r80;
    int32_t v81;
    Num r89;
    int32_t v1 = (int32_t)((uint32_t)self >> 0x18);
    int32_t v2 = v1 & 0xFF;
    if (v2 < 0) {
        Num r11 = to_float((v1 & 1) | (int32_t)((uint32_t)v2 >> 1));
        r5 = r11 + r11;
        v7 = (int32_t)((uint32_t)b >> 0x18);
    } else {
        r5 = to_float(v2);
        v7 = (int32_t)((uint32_t)b >> 0x18);
    }
    int32_t v12 = v7 & 0xFF;
    int32_t v13 = v7 & 1;
    if (v12 < 0) {
        Num r20 = to_float(v13 | (int32_t)((uint32_t)v12 >> 1));
        r16 = r20 + r20 - r5;
    } else {
        r16 = to_float(v12) - r5;
    }
    int32_t v22 = (int32_t)((uint32_t)self >> 0x10);
    int32_t v23 = v22 & 0xFF;
    Num r26 = r5 + r16 * x0;
    if (v23 < 0) {
        Num r37 = to_float((v22 & 1) | (int32_t)((uint32_t)v23 >> 1));
        r31 = r37 + r37;
        v32 = (int32_t)((uint32_t)b >> 0x10);
    } else {
        r31 = to_float(v23);
        v32 = (int32_t)((uint32_t)b >> 0x10);
    }
    int32_t v38 = v32 & 0xFF;
    int32_t v39 = v32 & 1;
    if (v38 < 0) {
        Num r46 = to_float(v39 | (int32_t)((uint32_t)v38 >> 1));
        r42 = r46 + r46 - r31;
    } else {
        r42 = to_float(v38) - r31;
    }
    int32_t v48 = (int32_t)((uint32_t)self >> 8);
    int32_t v49 = v48 & 0xFF;
    Num r51 = r31 + r42 * x0;
    if (v49 < 0) {
        Num r62 = to_float((v48 & 1) | (int32_t)((uint32_t)v49 >> 1));
        r56 = r62 + r62;
        v57 = (int32_t)((uint32_t)b >> 8);
    } else {
        r56 = to_float(v49);
        v57 = (int32_t)((uint32_t)b >> 8);
    }
    int32_t v63 = v57 & 0xFF;
    int32_t v64 = v57 & 1;
    if (v63 < 0) {
        Num r71 = to_float(v64 | (int32_t)((uint32_t)v63 >> 1));
        r67 = r71 + r71 - r56;
    } else {
        r67 = to_float(v63) - r56;
    }
    int32_t v73 = self & 0xFF;
    Num r75 = r56 + r67 * x0;
    if (v73 < 0) {
        Num r86 = to_float((self & 1) | (int32_t)((uint32_t)v73 >> 1));
        r80 = r86 + r86;
        v81 = b & 0xFF;
    } else {
        r80 = to_float(v73);
        v81 = b & 0xFF;
    }
    if (v81 < 0) {
        Num r94 = to_float((b & 1) | (int32_t)((uint32_t)v81 >> 1));
        r89 = r94 + r94 - r80;
    } else {
        r89 = to_float(v81) - r80;
    }
    Num r101 = r80 + r89 * x0;
    return ret_f(r101, ((to_int(r26) & 0xFF) << 0x18) | (to_int(r101) & 0xFF) | (((to_int(r75) & 0xFF) * 0x100) | ((to_int(r51) & 0xFF) << 0x10)));
}
DECOMP_PORT(0013EB48, kDiffFloatRet)

static void decomp_0013EDA0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const Num x0 = arg_f(0);
    Num r34;
    Num r3;
    Num r35;
    Num r67;
    Num r68;
    Num r41;
    Num r10;
    Num r42;
    Num r14;
    Num r15;
    Num r46;
    Num r19;
    Num r22;
    Num r25;
    r3 = f32(d);
    r10 = f32(d + 8);
    r14 = r3 - f32(self);
    r15 = r10 - f32(self + 4);
    r19 = r14 * f32(b) + r15 * f32(b + 4);
    r22 = r14 * f32(c) + r15 * f32(c + 4);
    f32(frame.sp) = r3;
    f32(frame.sp + 4) = r10;
    r25 = sqrt(r19 * r19 + r22 * r22);
    f32(frame.sp + 0x10) = r14;
    f32(frame.sp + 0x14) = r15;
    f32(frame.sp + 0x20) = r19;
    f32(frame.sp + 0x24) = r22;
    if (x0 < r25) {
        if (abs(r25) <= 1.1920929e-07f) {
            r34 = -x0;
            goto L13EE58;
        }
        r35 = x0 / r25;
        f32(frame.sp + 0x24) = r22 * r35;
        f32(frame.sp + 0x20) = r19 * r35;
    }
    r34 = -x0;
L13EE58:
    r41 = f32(e + 4);
    r42 = x0 - r34;
    r46 = f32(e);
    r67 = r41 + (f32(f + 4) - r41) * max(0.0f, min((f32(frame.sp + 0x24) - r34) / r42, 1.0f));
    r68 = r46 + (f32(f) - r46) * max(0.0f, min((f32(frame.sp + 0x20) - r34) / r42, 1.0f));
    f32(frame.sp + 0x24) = r67;
    f32(frame.sp + 0x20) = r68;
    return ret(call(f_0011E668, 0x13EEE0, g, Num(r68 - 2.0f), Num(r67 - 2.0f), Num(4.0f), Num(4.0f)));
}
DECOMP_PORT(0013EDA0, kDiffNoResult)
