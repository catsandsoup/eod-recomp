// What a Career keeps: money, garage, parts, results.
// The part of a saved game about the Career. Its byte layout is fixed: old saves must load.
// Files: buycar.val.
// Names it looks up (settings, widgets, parts): settings, car_price_multiplier, car, price, chassis, vehicle, foo_vehicle, number.
// Memory it takes, bytes: "CareerSaveInfo" 3708, "CDBResSaveInfo" 404, "CDBupgr Info" 3176, "ASChassisList" 1040, "ASCarList" 10240.
// State: 0x3D9398, 0x3D9394, 0x3D9384, 0x3D93C0, 0x3D93C4, 0x3D93B8, 0x3D93BC, 0x3D93C8, 0x4AAFCC, 0x3D93A0.
// Called by: town, dealer, career_choice, career_run, effects_career, town_pages, career_pages, paint_shop, tutorial.
// Native code around it: hle_career.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_001252F0(void), f_00125558(void), f_00128CB0(void), f_00128DB8(void), f_00129D90(void), f_00129E48(void);
void f_00129E68(void), f_00129FC0(void), f_0012A280(void), f_0012A450(void), f_0012A508(void), f_0012C898(void), f_0012D018(void);
void f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0012F4F0(void), f_00134D60(void), f_00134DD0(void);
void f_0016F478(void), f_001767B8(void), f_00179910(void), f_00205230(void), f_00205368(void), f_00211230(void), f_00213238(void);
void f_00213260(void), f_002D5B60(void), f_002DD1C8(void), f_002DD250(void), f_002DD448(void), f_002DD710(void), f_002DD718(void);
void f_002DFC68(void), f_002E0168(void), f_002E0200(void), f_002E0250(void), f_002E03C8(void), f_002E0568(void), f_002E06E8(void);
void f_002E0780(void), f_002E09C8(void), f_002E09F0(void), f_002E09F8(void), f_002E0A08(void), f_002E0A10(void), f_002E0BC8(void);
void f_002E0BD8(void), f_002E0E58(void), f_002E0F10(void), f_002E1008(void), f_002E10E0(void), f_002E11E8(void), f_002E1220(void);
void f_002E1230(void), f_002E1238(void), f_002E1380(void), f_002E14A0(void), f_002E1638(void), f_002E1710(void), f_002E1870(void);
void f_002E18E0(void), f_002E1BB0(void), f_002E1BC0(void), f_002E1D18(void), f_002E1D48(void), f_002E1D60(void), f_002E1DA8(void);
void f_002E1E50(void), f_002E1F10(void), f_002E2000(void), f_002E2038(void), f_002E2040(void), f_002E2238(void), f_002E2318(void);
void f_002E23A8(void), f_002E26A8(void), f_002E26D0(void), f_002E27E8(void), f_002E27F0(void), f_002E27F8(void), f_002E2B10(void);
void f_002E2EC8(void), f_002E2ED8(void), f_002E2F98(void), f_002E2FC0(void), f_002E34B0(void), f_002E35F0(void), f_002E3BC8(void);
void f_002E3D20(void), f_002E3E70(void), f_002E3F20(void), f_002E3F98(void), f_002E4048(void), f_002E4280(void), f_002E5118(void);
void f_00331DF0(void), f_00331E48(void), f_00337718(void), f_00338398(void), f_0039BA50(void), f_003A3CC8(void), f_003A5FD0(void);
void f_003A6130(void), f_003A7068(void), f_003A72D8(void);
}

using namespace decomp_lang;

// CareerInfoNew
static void decomp_002E00C8(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x2E00E4, 0xE7C, 0x41EC80 /* "CareerSaveInfo" */);
    i32(0x3D9384) = v7;
    call(f_003A5FD0, 0x2E00FC, v7, 0, 0xE7C);
    return tail(frame, f_002E0250);
}
DECOMP_PORT(002E00C8, kDiffNoResult)

// CareerSaveRegister
static void decomp_002E0110(void) {
    return tail(f_00338398, 0x43726572, 2, i32(0x3D9384), 0xE7C, 0x2E02F0);
}
DECOMP_PORT(002E0110, kDiffNoResult)

// CareerSaveStore
static void decomp_002E0138(void) {
    Frame frame(0x20);
    const int32_t d = arg(3);
    call(f_002E0200, 0x2E014C, kKeep, kKeep, kKeep, d);
    call(f_002E1E50, 0x2E0154, i32(0x3D9384));
    return tail(frame, f_002E1008, i32(0x3D9384));
}
DECOMP_PORT(002E0138, kDiffNoResult)

// CareerPrintAll
static void decomp_002E0168(void) {
    Frame frame(0x20);
    call(f_00331E48, 0x2E0184, 0x41ECC0 /* "CDBase: Dumping career info" */);
    call(f_00331E48, 0x2E0198, 0x41ECE0 /* "Valid info? %d" */, i32(i32(0x3D9384)));
    call(f_00331E48, 0x2E01AC, 0x41ECF0, i32(0x3D9384) + 0x28);
    int32_t v24 = i32(0x3D9384);
    call(f_00331E48, 0x2E01C8, 0x41ED00, i32(v24 + 0x54), i32(v24 + 0x64), i32(v24 + 0x58));
    call(f_002E0E58, 0x2E01D0);
    return tail(frame, f_002E1DA8);
}
DECOMP_PORT(002E0168, kDiffNoResult)

// CareerDataStaticInit
static void decomp_002E01E0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2E01F4, 0x4AAF98));
}
DECOMP_PORT(002E01E0, 0)

// CareerCountPlayTime
static void decomp_002E0200(void) {
    Frame frame(0x20);
    int32_t v5 = call(f_00337718, 0x2E0214);
    call(f_002E0BD8, 0x2E0230, quotient(v5 - i32(0x4AAFA0), 0xEA60));
    int32_t v17 = call(f_00337718, 0x2E0238);
    i32(0x4AAFA0) = v17;
    return ret(v17);
}
DECOMP_PORT(002E0200, kDiffNoResult)

// CareerInfoDefaults
static void decomp_002E0250(void) {
    Frame frame(0x30);
    int32_t v5 = i32(0x3D9384);
    call(f_003A5FD0, 0x2E027C, v5 + 0x3C, 0, 0x44);
    i32(v5 + 0x58) = 0x21;
    i32(v5 + 0x5C) = 0xA;
    i32(v5 + 0x68) = 0x64;
    i32(v5 + 0x40) = 1;
    i32(v5 + 0x44) = 1;
    i32(v5 + 0x48) = 1;
    i32(v5 + 0x4C) = 0;
    i32(v5 + 0x54) = 1;
    i32(v5 + 0x60) = 0;
    i32(v5 + 0x64) = 1;
    i32(v5 + 0x3C) = 1;
    f32(v5 + 0x74) = 0.92f;
    f32(v5 + 0x6C) = 1.0f;
    i32(v5 + 0x70) = 1;
    return ret(0x21);
}
DECOMP_PORT(002E0250, kDiffNoResult)

// CareerSaveLoaded
static void decomp_002E02F0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v12;
    i32(0x3D938C) = 0;
    if (self != 2) {
        v12 = 1;
        if (self == 1) {
            v12 = 0x3E0000;
            i32(0x3D9388) = 0;
        }
    } else {
        call(f_00331E48, 0x2E0314, 0x41ED68 /* "cdbase: Career failed to load" */);
        v12 = 1;
        i32(0x3D9388) = 1;
    }
    return ret(v12);
}
DECOMP_PORT(002E02F0, 0)

// CareerCheatMoney
static void decomp_002E0348(void) {
    Frame frame(0x10);
    call(f_00331E48, 0x2E035C, 0x41ED38 /* "CDBase: HACK, player gets an extra $10,000" */);
    int32_t v10 = i32(0x3D9384);
    int32_t v11 = i32(v10 + 0x84);
    i32(v10 + 0x84) = v11 + 0x2710;
    return ret(v11 + 0x2710);
}
DECOMP_PORT(002E0348, 0)

// CareerMinutesPlayed
static void decomp_002E0380(void) {
    Frame frame(0x20);
    int32_t v4 = call(f_00337718, 0x2E0394);
    int32_t v9 = i32(0x4AAFA0);
    return ret(quotient(v4 - v9, 0xEA60) + call(f_002E0BC8, 0x2E03B4));
}
DECOMP_PORT(002E0380, 0)

// CareerPlayerNumber
static void decomp_002E03C8(void) {
    return ret(0);
}
DECOMP_PORT(002E03C8, 0)

// CareerSetDifficulty
static void decomp_002E03D0(void) {
    const Num x0 = arg_f(0);
    f32(i32(0x3D9384) + 0x74) = x0;
    return ret(0x3E0000);
}
DECOMP_PORT(002E03D0, kDiffNoResult)

// CareerSettingZero33
static void decomp_002E03E0(void) {
    return ret(0x21);
}
DECOMP_PORT(002E03E0, 0)

// CareerSettingsFrom
static void decomp_002E03E8(void) {
    int32_t self = arg(0);
    int32_t v2 = i32(0x3D9384) + 0x3C;
    int32_t v7 = self + 0x40;
    if (((self | v2) & 7) == 0) {
        for (;;) {
            uint64_t v13 = u64(self + 8);
            uint64_t v14 = u64(self + 0x10);
            uint64_t v15 = u64(self + 0x18);
            u64(v2) = u64(self);
            u64(v2 + 8) = v13;
            u64(v2 + 0x10) = v14;
            u64(v2 + 0x18) = v15;
            self += 0x20;
            v2 += 0x20;
            if (self == v7) break;
        }
    } else {
        for (;;) {
            uint64_t v9 = u64(self + 8);
            uint64_t v10 = u64(self + 0x10);
            uint64_t v11 = u64(self + 0x18);
            u64(v2) = u64(self);
            u64(v2 + 8) = v9;
            u64(v2 + 0x10) = v10;
            u64(v2 + 0x18) = v11;
            self += 0x20;
            v2 += 0x20;
            if (self == v7) break;
        }
    }
    int32_t v16 = i32(self);
    i32(v2) = v16;
    return ret(v16);
}
DECOMP_PORT(002E03E8, 0)

// CareerSettingsTo
static void decomp_002E04A0(void) {
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v1 = i32(0x3D9384);
    int32_t v2 = v1 + 0x3C;
    int32_t v6 = self;
    if (((v2 | self) & 7) == 0) {
        for (;;) {
            uint64_t v15 = u64(v2 + 8);
            uint64_t v16 = u64(v2 + 0x10);
            uint64_t v17 = u64(v2 + 0x18);
            u64(v6) = u64(v2);
            u64(v6 + 8) = v15;
            u64(v6 + 0x10) = v16;
            u64(v6 + 0x18) = v17;
            v2 += 0x20;
            v6 += 0x20;
            if (v2 == v1 + 0x7C) {
                v12 = self;
                break;
            }
        }
    } else {
        for (;;) {
            uint64_t v9 = u64(v2 + 8);
            uint64_t v10 = u64(v2 + 0x10);
            uint64_t v11 = u64(v2 + 0x18);
            u64(v6) = u64(v2);
            u64(v6 + 8) = v9;
            u64(v6 + 0x10) = v10;
            u64(v6 + 0x18) = v11;
            v2 += 0x20;
            v6 += 0x20;
            if (v2 == v1 + 0x7C) {
                v12 = self;
                break;
            }
        }
    }
    i32(v6) = i32(v2);
    return ret(v12);
}
DECOMP_PORT(002E04A0, 0)

// CareerGetDriver
static void decomp_002E0568(void) {
    return ret(i32(0x3D9384) + 4);
}
DECOMP_PORT(002E0568, 0)

// CareerStartNew
static void decomp_002E0578(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    if (i32(i32(0x3D9384)) != 0) call(f_00331E48, 0x2E05AC, 0x41EC90 /* "Stomping existing career with %s's career" */, self + 0x24);
    call(f_002E1230, 0x2E05B4);
    call(f_002E0780, 0x2E05BC);
    int32_t v22 = i32(0x3D9384);
    uint64_t v26 = u64(self + 8);
    uint64_t v27 = u64(self + 0x10);
    uint64_t v28 = u64(self + 0x18);
    u64(v22 + 4) = u64(self);
    u64(v22 + 0xC) = v26;
    u64(v22 + 0x14) = v27;
    u64(v22 + 0x1C) = v28;
    uint64_t v30 = u64(self + 0x28);
    uint64_t v31 = u64(self + 0x30);
    u64(v22 + 0x24) = u64(self + 0x20);
    u64(v22 + 0x2C) = v30;
    u64(v22 + 0x34) = v31;
    i32(i32(0x3D9384)) = 1;
    return ret(v22);
}
DECOMP_PORT(002E0578, kDiffNoResult)

// CareerForget
static void decomp_002E0650(void) {
    i32(i32(0x3D9384)) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(002E0650, kDiffNoResult)

// CareerIsValid
static void decomp_002E0660(void) {
    return ret(i32(i32(0x3D9384)));
}
DECOMP_PORT(002E0660, 0)

// CareerInfoDelete
static void decomp_002E0670(void) {
    Frame frame(0x20);
    int32_t v6 = call(f_0012DC30, 0x2E0688, i32(0x3D9384));
    i32(0x3D9384) = 0;
    return ret(v6);
}
DECOMP_PORT(002E0670, kDiffNoResult)

// CareerBegin
static void decomp_002E06A0(void) {
    Frame frame(0x10);
    call(f_002E2000, 0x2E06B0);
    call(f_002E11E8, 0x2E06B8);
    call(f_002E06E8, 0x2E06C0);
    int32_t v12 = call(f_00337718, 0x2E06C8);
    i32(0x4AAFA0) = v12;
    i32(0x3D9390) = 1;
    return ret(v12);
}
DECOMP_PORT(002E06A0, kDiffNoResult)

// CareerRestoreOrReset
static void decomp_002E06E8(void) {
    Frame frame(0x40);
    int32_t v16;
    if (i32(0x3D938C) == 0 && i32(0x3D9388) == 0) {
        call(f_002E1F10, 0x2E0754, i32(0x3D9384));
        v16 = call(f_002E10E0, 0x2E075C, i32(0x3D9384));
    } else {
        call(f_002E1230, 0x2E072C);
        call(f_002E0780, 0x2E0734);
        call(f_002E0250, 0x2E073C);
        v16 = 0x3E0000;
        i32(i32(0x3D9384)) = 0;
    }
    i32(0x3D938C) = 0;
    i32(0x3D9388) = 0;
    return ret(v16);
}
DECOMP_PORT(002E06E8, kDiffNoResult)

// CareerResultsResetJump
static void decomp_002E0780(void) {
    return tail(f_002E0A10);
}
DECOMP_PORT(002E0780, kDiffNoResult)

// CareerResultsKeepEve
static void decomp_002E0788(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v58;
    int32_t v60;
    int32_t v11 = i32(0x3D9394);
    int32_t v14 = 0xFF;
    int32_t i = 0;
    int32_t v20 = call(f_002E09F8, 0x2E07D0, self);
    int32_t v23 = i32(b);
    i16(v11 + 0x1C) = v20;
    i8(v11 + 0x1E) = call(f_002E09F0, 0x2E07DC, v23);
    i8(v11 + 0x1F) = call(f_002E0A08, 0x2E07E8, i32(b + 4));
    if (i32(b + 4) <= 0) {
        v60 = i32(b + 0x1F8);
    } else {
        int32_t v32 = v11 + 0x28;
        int32_t v33 = b + 0x18;
        for (;;) {
            i8(v32) = call(f_002E0A08, 0x2E0808, i32(v33 + 4));
            int32_t v39 = call(f_002E09F8, 0x2E0814, i32(v33));
            int32_t v42 = i32(v33 + 8);
            i16(v32 + 2) = v39;
            int32_t v43 = call(f_002E09F8, 0x2E0820, v42);
            int32_t v46 = i32(v33 + 0xC);
            i16(v32 + 4) = v43;
            i16(v32 + 6) = call(f_002E09F8, 0x2E082C, v46);
            int32_t v50 = call(f_002E1710, 0x2E0834);
            if (i32(v33) != v50) {
                v58 = i32(b + 4);
            } else {
                call(f_002E1D60, 0x2E0848, i32(v33 + 0xC));
                v14 = i32(v33 + 4);
                v58 = i32(b + 4);
            }
            ++i;
            v33 += 0x10;
            v32 += 8;
            if (i >= v58) {
                v60 = i32(b + 0x1F8);
                break;
            }
        }
    }
    if (v60 != 0) call(f_002E1638, 0x2E0878, 0, b + 0x1FC);
    if (i32(b + 0x4AC) != 0) call(f_002E1638, 0x2E088C, 1, b + 0x4B0);
    if (i32(b + 0x760) != 0) call(f_002E1638, 0x2E08A0, 2, b + 0x764);
    if (i32(b + 0xA14) != 0) call(f_002E1638, 0x2E08B4, 3, b + 0xA18);
    call(f_002E1D60, 0x2E08BC, i32(b + 8));
    int32_t v89 = call(f_002E09F8, 0x2E08C4, i32(b + 8));
    int32_t v92 = i32(b + 0xC);
    i16(v11 + 0x22) = v89;
    int32_t v93 = call(f_002E09F8, 0x2E08D0, v92);
    int32_t v96 = i32(b + 0x10);
    i16(v11 + 0x20) = v93;
    int32_t v97 = call(f_002E09F8, 0x2E08DC, v96);
    int32_t v100 = i32(0x3D9394);
    int32_t v102 = i32(b + 0xC);
    int32_t v104 = i32(v100 + 0x178);
    i16(v11 + 0x24) = v97;
    int32_t v106 = v100 + self + 0x118;
    i32(v100 + 0x178) = v104 + v102;
    i32(v100 + 0x17C) = i32(v100 + 0x17C) + i32(b + 0x10);
    int32_t v112 = u16(b + 0x14);
    i32(v100 + 0x18) = 1;
    i16(v100 + 0x180) = u16(v100 + 0x180) + v112;
    int32_t v114 = u8(v106);
    int32_t v116 = v14 < v114;
    if (v114 == 0xFF || v116 != 0) i8(v106) = v14;
    return ret(v116);
}
DECOMP_PORT(002E0788, kDiffNoResult)

// CareerCheatRank
static void decomp_002E0970(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00331E48, 0x2E099C, 0x41ED98 /* "CDBRes: Cheating Career: stomp exisiting career to make rank" */, self + 1, b);
    int32_t v18 = i32(0x3D9394);
    i32(v18) = self;
    i32(v18 + 0x178) = 0x64;
    return tail(frame, f_002E1D60, b);
}
DECOMP_PORT(002E0970, kDiffNoResult)

// CareerMarkBeaten
static void decomp_002E09C8(void) {
    return tail(f_00205230, 7);
}
DECOMP_PORT(002E09C8, kDiffNoResult)

// CareerDataStaticInit2
static void decomp_002E09D0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2E09E4, 0x4AAFA8));
}
DECOMP_PORT(002E09D0, 0)

// ToYesNo
static void decomp_002E09F0(void) {
    const int32_t self = arg(0);
    return ret(self != 0);
}
DECOMP_PORT(002E09F0, 0)

// ToShort
static void decomp_002E09F8(void) {
    const int32_t self = arg(0);
    return ret((int16_t)self);
}
DECOMP_PORT(002E09F8, 0)

// ToByte
static void decomp_002E0A08(void) {
    const int32_t self = arg(0);
    return ret(self & 0xFF);
}
DECOMP_PORT(002E0A08, 0)

// CareerResultsReset
static void decomp_002E0A10(void) {
    Frame frame(0x20);
    int32_t v41;
    call(f_00331E48, 0x2E0A2C, 0x41EDE0 /* "CDBResults: resetting to defaults" */);
    call(f_003A5FD0, 0x2E0A3C, i32(0x3D9394), 0, 0x194);
    int32_t v16 = i32(0x3D9394);
    i32(v16) = 0x63;
    int32_t v20 = 0;
    i32(v16 + 4) = 0;
    i32(v16 + 0x18) = 0;
    for (;;) {
        i8(i32(0x3D9394) + v20 + 0x118) = 0xFF;
        i8(v20 + i32(0x3D9394) + 0x119) = 0xFF;
        i8(v20 + i32(0x3D9394) + 0x11A) = 0xFF;
        i8(v20 + i32(0x3D9394) + 0x11B) = 0xFF;
        i8(v20 + i32(0x3D9394) + 0x11C) = 0xFF;
        i8(v20 + i32(0x3D9394) + 0x11D) = 0xFF;
        i8(v20 + i32(0x3D9394) + 0x11E) = 0xFF;
        i8(v20 + i32(0x3D9394) + 0x11F) = 0xFF;
        i8(v20 + i32(0x3D9394) + 0x120) = 0xFF;
        int32_t v40 = v20 + i32(0x3D9394);
        v20 += 0xA;
        v41 = v20 < 0x28;
        i8(v40 + 0x121) = 0xFF;
        if (v41 == 0) return ret(v41);
    }
}
DECOMP_PORT(002E0A10, kDiffNoResult)

// CareerIsBeaten
static void decomp_002E0AF8(void) {
    Frame frame(0x10);
    return ret(call(f_00205368, 0x2E0B08, 7));
}
DECOMP_PORT(002E0AF8, 0)

// CareerBestFinishOfEve
static void decomp_002E0B18(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = u8(i32(0x3D9394) + self + 0x118);
    if (v8 == 0xFF) return ret(0);
    i32(b) = v8;
    return ret(1);
}
DECOMP_PORT(002E0B18, 0)

// CareerHomesAreOpen
static void decomp_002E0B50(void) {
    Frame frame(0x50);
    int32_t v9 = i32(i32(0x3D9394) + 0x17C);
    int32_t v10 = call(f_002E27F0, 0x2E0B78);
    int32_t v15 = i32(i32(0x3D9394) + 0x178);
    int32_t v16 = call(f_002E27E8, 0x2E0B88);
    int32_t v28 = v9 * v10 + v15 * v16 + i16(i32(0x3D9394) + 0x180);
    int32_t v29 = call(f_0012D018, 0x2E0BA4);
    return ret(v29 >= v28 ? v28 : v29);
}
DECOMP_PORT(002E0B50, 0)

// CareerMinutesStored
static void decomp_002E0BC8(void) {
    return ret(i32(i32(0x3D9394) + 0x170));
}
DECOMP_PORT(002E0BC8, 0)

// CareerAddMinutes
static void decomp_002E0BD8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(0x3D9394);
    i32(v1 + 0x170) = i32(v1 + 0x170) + self;
    return ret(0x3E0000);
}
DECOMP_PORT(002E0BD8, kDiffNoResult)

// CareerGateLevel
static void decomp_002E0BF0(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + i32(0x3D9394) + 0x18C));
}
DECOMP_PORT(002E0BF0, 0)

// CareerGateLevelUp
static void decomp_002E0C08(void) {
    const int32_t self = arg(0);
    int32_t v5 = i32(0x3D9394) + self * 4 + 0x18C;
    int32_t v6 = i32(v5);
    i32(v5) = v6 + 1;
    return ret(v6 + 1);
}
DECOMP_PORT(002E0C08, kDiffNoResult)

// CareerTextWasShown
static void decomp_002E0C30(void) {
    const int32_t self = arg(0);
    return ret(((1 << (self & 0x1F)) & i32(i32(0x3D9394) + 0x184)) != 0);
}
DECOMP_PORT(002E0C30, 0)

// CareerTextMarkShown
static void decomp_002E0C50(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(0x3D9394);
    int32_t v6 = i32(v2 + 0x184) | (1 << (self & 0x1F));
    i32(v2 + 0x184) = v6;
    return ret(v6);
}
DECOMP_PORT(002E0C50, kDiffNoResult)

// CareerPoints180
static void decomp_002E0C70(void) {
    return ret(i16(i32(0x3D9394) + 0x180));
}
DECOMP_PORT(002E0C70, 0)

// CareerPoints17C
static void decomp_002E0C80(void) {
    return ret(i32(i32(0x3D9394) + 0x17C));
}
DECOMP_PORT(002E0C80, 0)

// CareerPoints178
static void decomp_002E0C90(void) {
    return ret(i32(i32(0x3D9394) + 0x178));
}
DECOMP_PORT(002E0C90, 0)

// CareerHomeWasBeaten
static void decomp_002E0CA0(void) {
    const int32_t self = arg(0);
    return ret(((1 << (self & 0x1F)) & i32(i32(0x3D9394) + 0x174)) != 0);
}
DECOMP_PORT(002E0CA0, 0)

// CareerHomeMarkBeaten
static void decomp_002E0CC0(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(0x3D9394);
    int32_t v6 = i32(v2 + 0x174) | (1 << (self & 0x1F));
    i32(v2 + 0x174) = v6;
    return ret(v6);
}
DECOMP_PORT(002E0CC0, kDiffNoResult)

// CareerChallengeState
static void decomp_002E0CE0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v5 = u8(i32(0x3D9394) + self + 0x140);
    if (v5 == 0xFE) {
        i32(b) = 1;
        i32(d) = -1;
        i32(c) = 0;
        return ret(1);
    }
    if (v5 == 0xFF) {
        i32(b) = 1;
        i32(c) = 1;
        i32(d) = -1;
        return ret(1);
    }
    i32(b) = 0;
    i32(c) = 0;
    int32_t v15 = i32(0x3D9394) + self;
    i32(d) = u8(v15 + 0x140);
    return ret(v15);
}
DECOMP_PORT(002E0CE0, kDiffNoResult)

// CareerChallengesReopen
static void decomp_002E0D50(void) {
    int32_t v0 = 0;
    int32_t v4 = i32(0x3D9394);
    for (;;) {
        int32_t v6 = v4 + v0 + 0x140;
        if (u8(v6) == 0xFE) i8(v6) = 0xFF;
        int32_t v9 = v0 + i32(0x3D9394);
        if (u8(v9 + 0x141) == 0xFE) i8(v9 + 0x141) = 0xFF;
        int32_t v13 = v0 + i32(0x3D9394);
        if (u8(v13 + 0x142) == 0xFE) i8(v13 + 0x142) = 0xFF;
        int32_t v17 = v0 + i32(0x3D9394);
        if (u8(v17 + 0x143) == 0xFE) i8(v17 + 0x143) = 0xFF;
        int32_t v21 = v0 + i32(0x3D9394);
        if (u8(v21 + 0x144) == 0xFE) i8(v21 + 0x144) = 0xFF;
        int32_t v25 = v0 + i32(0x3D9394);
        if (u8(v25 + 0x145) == 0xFE) i8(v25 + 0x145) = 0xFF;
        v0 += 6;
        v4 = i32(0x3D9394);
        if (v0 >= 0x30) return ret(v4);
    }
}
DECOMP_PORT(002E0D50, kDiffNoResult)

// CareerChallengeLost
static void decomp_002E0E10(void) {
    const int32_t self = arg(0);
    int32_t v4 = i32(0x3D9394) + self + 0x140;
    int32_t v5 = u8(v4);
    if ((uint32_t)v5 < (uint32_t)0x63) i8(v4) = v5 + 1;
    return ret(v5 + 1);
}
DECOMP_PORT(002E0E10, kDiffNoResult)

// CareerChallengeWon
static void decomp_002E0E40(void) {
    const int32_t self = arg(0);
    i8(i32(0x3D9394) + self + 0x140) = 0xFE;
    return ret(0x3E0000);
}
DECOMP_PORT(002E0E40, kDiffNoResult)

// CareerPrintNothing
static void decomp_002E0E58(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002E0E58, kDiffNoResult)

// CareerRankListAt
static void decomp_002E0E60(void) {
    const int32_t self = arg(0);
    return ret(i32(i32(0x3D9394) + self * 4 + 8));
}
DECOMP_PORT(002E0E60, 0)

// CareerRankListCount
static void decomp_002E0E78(void) {
    return ret(i32(i32(0x3D9394) + 4));
}
DECOMP_PORT(002E0E78, 0)

// CareerRankListRemove
static void decomp_002E0E88(void) {
    const int32_t self = arg(0);
    int32_t v2 = self + 1;
    int32_t v3 = i32(0x3D9394);
    int32_t v7 = v2 * 4;
    if (v2 < i32(v3 + 4)) {
        int32_t v8 = v3;
        int32_t v10 = v7 + v8 + 4;
        for (;;) {
            ++v2;
            i32(v10) = i32(v10 + 4);
            v10 += 4;
            if (v2 >= i32(v8 + 4)) {
                v3 = i32(0x3D9394);
                break;
            }
        }
    }
    int32_t v14 = i32(v3 + 4);
    i32(v3 + 4) = v14 - 1;
    return ret(v14 - 1);
}
DECOMP_PORT(002E0E88, kDiffNoResult)

// CareerRankListAdd
static void decomp_002E0EE8(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(0x3D9394);
    int32_t v2 = i32(v1 + 4);
    int32_t v4 = v1 + v2 * 4;
    i32(v4 + 8) = self;
    i32(v1 + 4) = v2 + 1;
    return ret(v4);
}
DECOMP_PORT(002E0EE8, kDiffNoResult)

// CareerGetPlayerRank
static void decomp_002E0F10(void) {
    return ret(i32(i32(0x3D9394)));
}
DECOMP_PORT_INSIDE(002E0F10, 0)

// CareerSetRank
static void decomp_002E0F20(void) {
    const int32_t self = arg(0);
    i32(i32(0x3D9394)) = self;
    return ret(0x3E0000);
}
DECOMP_PORT(002E0F20, kDiffNoResult)

// CareerLastEveResults
static void decomp_002E0F30(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    int32_t v10 = i32(0x3D9394);
    if (i32(v10 + 0x18) != 0) {
        int32_t v16 = call(f_002E1220, 0x2E0F6C, u8(v10 + 0x1E));
        int32_t i = 0;
        if (v16 != 0) {
            int32_t v21 = i16(v10 + 0x1C);
            i32(b) = v16;
            i32(self) = v21;
            int32_t v22 = u8(v10 + 0x1F);
            i32(b + 4) = v22;
            i32(b + 0xC) = i16(v10 + 0x20);
            i32(b + 8) = i16(v10 + 0x22);
            if (v22 != 0) {
                int32_t v25 = v10 + 0x28;
                int32_t v26 = b + 0x18;
                for (;;) {
                    ++i;
                    i32(v26 + 4) = u8(v25);
                    i32(v26) = i16(v25 + 2);
                    i32(v26 + 8) = i16(v25 + 4);
                    int32_t v30 = i16(v25 + 6);
                    v25 += 8;
                    i32(v26 + 0xC) = v30;
                    v26 += 0x10;
                    if (i >= i32(b + 4)) break;
                }
            }
            v33 = 1;
            return ret(v33);
        }
    }
    v33 = 0;
    return ret(v33);
}
DECOMP_PORT(002E0F30, 0)

// CareerResultsTo
static void decomp_002E1008(void) {
    const int32_t self = arg(0);
    int32_t v2 = self + 0xCE8;
    int32_t v3 = i32(0x3D9394);
    int32_t v7 = v3 + 0x180;
    if (((v3 | v2) & 7) == 0) {
        for (;;) {
            uint64_t v13 = u64(v3 + 8);
            uint64_t v14 = u64(v3 + 0x10);
            uint64_t v15 = u64(v3 + 0x18);
            u64(v2) = u64(v3);
            u64(v2 + 8) = v13;
            u64(v2 + 0x10) = v14;
            u64(v2 + 0x18) = v15;
            v3 += 0x20;
            v2 += 0x20;
            if (v3 == v7) break;
        }
    } else {
        for (;;) {
            uint64_t v9 = u64(v3 + 8);
            uint64_t v10 = u64(v3 + 0x10);
            uint64_t v11 = u64(v3 + 0x18);
            u64(v2) = u64(v3);
            u64(v2 + 8) = v9;
            u64(v2 + 0x10) = v10;
            u64(v2 + 0x18) = v11;
            v3 += 0x20;
            v2 += 0x20;
            if (v3 == v7) break;
        }
    }
    uint64_t v16 = u64(v3);
    uint64_t v17 = u64(v3 + 8);
    int32_t v18 = i32(v3 + 0x10);
    u64(v2) = v16;
    u64(v2 + 8) = v17;
    i32(v2 + 0x10) = v18;
    return ret(v16);
}
DECOMP_PORT(002E1008, kDiffNoResult)

// CareerResultsFrom
static void decomp_002E10E0(void) {
    const int32_t self = arg(0);
    int32_t v2 = self + 0xCE8;
    int32_t v3 = i32(0x3D9394);
    if (((v2 | v3) & 7) == 0) {
        for (;;) {
            uint64_t v12 = u64(v2 + 8);
            uint64_t v13 = u64(v2 + 0x10);
            uint64_t v14 = u64(v2 + 0x18);
            u64(v3) = u64(v2);
            u64(v3 + 8) = v12;
            u64(v3 + 0x10) = v13;
            u64(v3 + 0x18) = v14;
            v2 += 0x20;
            v3 += 0x20;
            if (v2 == self + 0xE68) break;
        }
    } else {
        for (;;) {
            uint64_t v8 = u64(v2 + 8);
            uint64_t v9 = u64(v2 + 0x10);
            uint64_t v10 = u64(v2 + 0x18);
            u64(v3) = u64(v2);
            u64(v3 + 8) = v8;
            u64(v3 + 0x10) = v9;
            u64(v3 + 0x18) = v10;
            v2 += 0x20;
            v3 += 0x20;
            if (v2 == self + 0xE68) break;
        }
    }
    uint64_t v15 = u64(v2);
    uint64_t v16 = u64(v2 + 8);
    int32_t v17 = i32(v2 + 0x10);
    u64(v3) = v15;
    u64(v3 + 8) = v16;
    i32(v3 + 0x10) = v17;
    return ret(v15);
}
DECOMP_PORT(002E10E0, kDiffNoResult)

// CareerResultsDelete
static void decomp_002E11B8(void) {
    Frame frame(0x20);
    int32_t v6 = call(f_0012DC30, 0x2E11D0, i32(0x3D9394));
    i32(0x3D9394) = 0;
    return ret(v6);
}
DECOMP_PORT(002E11B8, 0)

// CareerResultsNew
static void decomp_002E11E8(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x2E1204, 0x194, 0x41ED88 /* "CDBResSaveInfo" */);
    i32(0x3D9394) = v7;
    return ret(v7);
}
DECOMP_PORT(002E11E8, kDiffNoResult)

// ToYesNoOfByte
static void decomp_002E1220(void) {
    const int32_t self = arg(0);
    return ret((self & 0xFF) != 0);
}
DECOMP_PORT(002E1220, 0)

// CareerGarageResetJump
static void decomp_002E1230(void) {
    return tail(f_002E14A0);
}
DECOMP_PORT(002E1230, kDiffNoResult)

// CareerRemoveCar
static void decomp_002E1238(void) {
    const int32_t self = arg(0);
    int32_t v35;
    int32_t v1 = -1;
    int32_t v2 = i32(0x3D9398);
    int32_t v3 = i32(v2 + 0xC);
    int32_t i = 0;
    if (v3 > 0) {
        int32_t v7 = v2 + 0x68;
        int32_t v8 = i32(v7);
        for (;;) {
            v1 = v8 == self ? i : v1;
            ++i;
            v7 += 0x300;
            if (i >= v3 || v1 != -1) break;
            v8 = i32(v7);
        }
    }
    int32_t v13 = v1;
    int32_t v14 = i32(0x3D9398);
    int32_t v15 = i32(v14 + 0xC);
    i32(v14 + 0xC) = v15 - 1;
    int32_t v17 = v13 < v15 - 1;
    if (v17 != 0) {
        int32_t v21 = v13 * 0x300;
        for (;;) {
            int32_t v23 = v21 + i32(0x3D9398);
            int32_t v24 = v23 + 0x68;
            int32_t v25 = v23 + 0x368;
            int32_t v29 = v13 + 1;
            if (((v25 | v24) & 7) == 0) {
                for (;;) {
                    uint64_t v38 = u64(v25 + 8);
                    uint64_t v39 = u64(v25 + 0x10);
                    uint64_t v40 = u64(v25 + 0x18);
                    u64(v24) = u64(v25);
                    u64(v24 + 8) = v38;
                    u64(v24 + 0x10) = v39;
                    u64(v24 + 0x18) = v40;
                    v25 += 0x20;
                    v24 += 0x20;
                    if (v25 == v23 + 0x668) {
                        v35 = i32(0x3D9398);
                        break;
                    }
                }
            } else {
                for (;;) {
                    uint64_t v32 = u64(v25 + 8);
                    uint64_t v33 = u64(v25 + 0x10);
                    uint64_t v34 = u64(v25 + 0x18);
                    u64(v24) = u64(v25);
                    u64(v24 + 8) = v32;
                    u64(v24 + 0x10) = v33;
                    u64(v24 + 0x18) = v34;
                    v25 += 0x20;
                    v24 += 0x20;
                    if (v25 == v23 + 0x668) {
                        v35 = i32(0x3D9398);
                        break;
                    }
                }
            }
            v13 = v29;
            v17 = v13 < i32(v35 + 0xC);
            v21 = v13 * 0x300;
            if (v17 == 0) break;
        }
    }
    return ret(v17);
}
DECOMP_PORT(002E1238, kDiffNoResult)

// CareerGarageReset
static void decomp_002E14A0(void) {
    Frame frame(0x30);
    call(f_00331E48, 0x2E14C4, 0x41EEE0 /* "CDBUpgrades: resetting to defaults" */);
    call(f_003A5FD0, 0x2E14D4, i32(0x3D9398), 0, 0xC68);
    int32_t v18 = i32(0x3D9398);
    i32(v18 + 0x14) = 1;
    i32(v18 + 4) = 0x4B;
    i32(v18) = 3;
    i32(v18 + 0x68) = 0x41;
    i32(v18 + 8) = 0;
    i32(v18 + 0x10) = 0;
    i32(v18 + 0xC) = 0;
    i32(v18 + 0x6C) = 0;
    call(f_002DD1C8, 0x2E150C, v18 + 0x70);
    int32_t v26 = i32(0x3D9398);
    i32(v26 + 0x70) = 1;
    call(f_002DD448, 0x2E151C, v26 + 0xBC);
    int32_t v31 = i32(0x3D9398);
    int32_t v33 = i32(v31 + 0xC);
    i32(v31 + 0xC) = v33 + 1;
    return ret(v33 + 1);
}
DECOMP_PORT(002E14A0, kDiffNoResult)

// CareerDataStaticInit3
static void decomp_002E1540(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2E1554, 0x4AAFB0));
}
DECOMP_PORT(002E1540, 0)

// CareerGetCarDamage
static void decomp_002E1560(void) {
    const int32_t self = arg(0);
    int32_t b = arg(1);
    int32_t v7 = self * 0x300 + i32(0x3D9398);
    int32_t v8 = v7 + 0xBC;
    if (((v8 | b) & 7) == 0) {
        for (;;) {
            uint64_t v18 = u64(v8 + 8);
            uint64_t v19 = u64(v8 + 0x10);
            uint64_t v20 = u64(v8 + 0x18);
            u64(b) = u64(v8);
            u64(b + 8) = v18;
            u64(b + 0x10) = v19;
            u64(b + 0x18) = v20;
            v8 += 0x20;
            b += 0x20;
            if (v8 == v7 + 0x35C) break;
        }
    } else {
        for (;;) {
            uint64_t v14 = u64(v8 + 8);
            uint64_t v15 = u64(v8 + 0x10);
            uint64_t v16 = u64(v8 + 0x18);
            u64(b) = u64(v8);
            u64(b + 8) = v14;
            u64(b + 0x10) = v15;
            u64(b + 0x18) = v16;
            v8 += 0x20;
            b += 0x20;
            if (v8 == v7 + 0x35C) break;
        }
    }
    uint64_t v21 = u64(v8);
    int32_t v22 = i32(v8 + 8);
    u64(b) = v21;
    i32(b + 8) = v22;
    return ret(v21);
}
DECOMP_PORT(002E1560, kDiffNoResult)

// CareerSetCarDamage
static void decomp_002E1638(void) {
    const int32_t self = arg(0);
    int32_t b = arg(1);
    int32_t v8 = self * 0x300 + i32(0x3D9398) + 0xBC;
    int32_t v13 = b + 0x2A0;
    if (((b | v8) & 7) == 0) {
        for (;;) {
            uint64_t v19 = u64(b + 8);
            uint64_t v20 = u64(b + 0x10);
            uint64_t v21 = u64(b + 0x18);
            u64(v8) = u64(b);
            u64(v8 + 8) = v19;
            u64(v8 + 0x10) = v20;
            u64(v8 + 0x18) = v21;
            b += 0x20;
            v8 += 0x20;
            if (b == v13) break;
        }
    } else {
        for (;;) {
            uint64_t v15 = u64(b + 8);
            uint64_t v16 = u64(b + 0x10);
            uint64_t v17 = u64(b + 0x18);
            u64(v8) = u64(b);
            u64(v8 + 8) = v15;
            u64(v8 + 0x10) = v16;
            u64(v8 + 0x18) = v17;
            b += 0x20;
            v8 += 0x20;
            if (b == v13) break;
        }
    }
    uint64_t v22 = u64(b);
    int32_t v23 = i32(b + 8);
    u64(v8) = v22;
    i32(v8 + 8) = v23;
    return ret(v22);
}
DECOMP_PORT(002E1638, kDiffNoResult)

// CareerDriverId
static void decomp_002E1710(void) {
    return ret(i32(i32(0x3D9398)));
}
DECOMP_PORT(002E1710, 0)

// CareerSetDriverId
static void decomp_002E1720(void) {
    const int32_t self = arg(0);
    i32(i32(0x3D9398)) = self;
    return ret(0x3E0000);
}
DECOMP_PORT(002E1720, 0)

// CareerCarCounterAdd
static void decomp_002E1730(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = call(f_002E2238, 0x2E1744, self);
    int32_t v18 = i32(0x3D9398) + v7 * 0x300 + 0x6C;
    int32_t v20 = i32(v18) + b;
    i32(v18) = v20;
    return ret(v20);
}
DECOMP_PORT(002E1730, 0)

// CareerHasSparePart
static void decomp_002E1778(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4;
    int32_t v9;
    int32_t v10;
    int32_t v11;
    int32_t v13;
    int32_t v14;
    int32_t v19;
    int32_t v20;
    int32_t v22;
    int32_t v23;
    v4 = call(f_002E2038, 0x2E1788, self);
    v9 = i32(0x3D9398);
    v10 = i32(v9 + 0x10);
    v11 = 0;
    if (v10 > 0) {
        v13 = v9 + 0x18;
        v14 = v10 & 3;
        if (v10 > 0) {
            if (v14 == 0) {
                v23 = u8(v13);
                goto L2E181C;
            }
            if (v14 < 2) {
                v22 = u8(v13);
                goto L2E17FC;
            }
            if (v14 < 3) {
                v20 = u8(v13);
            } else {
                v19 = 1;
                if (u8(v9 + 0x18) == v4) return ret(v19);
                v13 = v9 + 0x1C;
                v11 = 1;
                v20 = u8(v13);
            }
            v19 = 1;
            if (v20 == v4) return ret(v19);
            v13 += 4;
            ++v11;
        }
        v22 = u8(v13);
L2E17FC:
        v19 = 1;
        if (v22 == v4) return ret(v19);
        ++v11;
        v13 += 4;
        if (v11 >= v10) goto L2E185C;
L2E1818:
        for (;;) {
            v23 = u8(v13);
            break;
        }
L2E181C:
        if (v23 == v4) {
            v19 = 1;
            return ret(v19);
        }
        v19 = 1;
        if (u8(v13 + 4) == v4) return ret(v19);
        v19 = 1;
        if (u8(v13 + 8) == v4) return ret(v19);
        v19 = 1;
        if (u8(v13 + 0xC) == v4) return ret(v19);
        v11 += 4;
        v13 += 0x10;
        if (v11 < v10) goto L2E1818;
    }
L2E185C:
    v19 = 0;
    return ret(v19);
}
DECOMP_PORT(002E1778, 0)

// CDBupgr_GetCarPart
static void decomp_002E1870(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v9;
    int32_t i = 0;
    if (i32(i32(0x3D9398) + 0x10) > 0) {
        int32_t v7 = i32(0x3D9398);
        for (;;) {
            v9 = v7 + i * 4;
            int32_t v12 = i32(0x3D9398);
            if (u8(v9 + 0x19) == self) {
                v12 = i32(0x3D9398);
                if (u8(v9 + 0x1B) == b) {
                    i32(c) = u8(v9 + 0x18);
                    return ret(1);
                }
            }
            ++i;
            v7 = i32(0x3D9398);
            if (i >= i32(v12 + 0x10)) break;
        }
    }
    return ret(0);
}
DECOMP_PORT(002E1870, 0)

// CDBupgr_RemovePart
static void decomp_002E18E0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_002E2040, 0x2E18F0, self, b) + 1;
    int32_t v10 = i32(0x3D9398);
    if (v9 < i32(v10 + 0x10)) {
        int32_t v15 = i32(0x3D9398);
        int32_t v16 = v9 * 4;
        for (;;) {
            ++v9;
            int32_t v17 = v16 + v15;
            i32(v17 + 0x14) = i32(v17 + 0x18);
            v15 = i32(0x3D9398);
            v16 = v9 * 4;
            if (v9 >= i32(v15 + 0x10)) {
                v10 = i32(0x3D9398);
                break;
            }
        }
    }
    int32_t v23 = i32(v10 + 0x10);
    i32(v10 + 0x10) = v23 - 1;
    return ret(v23 - 1);
}
DECOMP_PORT(002E18E0, kDiffNoResult)

// CDBupgr_AddPart
static void decomp_002E1960(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15 = i32(i32(0x3D9398) + 0x10);
    int32_t v16 = call(f_002E2038, 0x2E1994, c);
    int32_t v20 = v15 * 4;
    i8(i32(0x3D9398) + v20 + 0x18) = v16;
    int32_t v23 = call(f_002E2038, 0x2E19AC, self);
    i8(i32(0x3D9398) + v20 + 0x19) = v23;
    i8(i32(0x3D9398) + v20 + 0x1A) = 0;
    int32_t v31 = call(f_002E2038, 0x2E19CC, b);
    i8(i32(0x3D9398) + v20 + 0x1B) = v31;
    int32_t v39 = i32(0x3D9398);
    int32_t v41 = i32(v39 + 0x10);
    i32(v39 + 0x10) = v41 + 1;
    return ret(v41 + 1);
}
DECOMP_PORT(002E1960, kDiffNoResult)

// CareerSetCarTuning
static void decomp_002E1A08(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v47;
    int32_t v18;
    int32_t i = 0;
    if (self == i32(i32(0x3D9398) + 0x68)) {
        v18 = b + 0x40;
    } else {
        v18 = b + 0x40;
        int32_t v19 = i32(0x3D9398);
        for (;;) {
            ++i;
            if (i32(v19 + 0xC) < i) {
                call(f_00331DF0, 0x2E1A70, 0x41EE50 /* "CDBupgr: Error in algorithm/assertions. couldn't find any ca" */, self);
                v19 = i32(0x3D9398);
            }
            int32_t v33 = i32(i * 0x300 + v19 + 0x68);
            v19 = i32(0x3D9398);
            if (self == v33) break;
        }
    }
    int32_t v40 = b;
    int32_t v42 = i * 0x300 + i32(0x3D9398) + 0x70;
    if (((v40 | v42) & 7) == 0) {
        for (;;) {
            uint64_t v50 = u64(v40 + 8);
            v47 = u64(v40 + 0x10);
            uint64_t v51 = u64(v40 + 0x18);
            u64(v42) = u64(v40);
            u64(v42 + 8) = v50;
            u64(v42 + 0x10) = v47;
            u64(v42 + 0x18) = v51;
            v40 += 0x20;
            v42 += 0x20;
            if (v40 == v18) break;
        }
    } else {
        for (;;) {
            uint64_t v46 = u64(v40 + 8);
            v47 = u64(v40 + 0x10);
            uint64_t v48 = u64(v40 + 0x18);
            u64(v42) = u64(v40);
            u64(v42 + 8) = v46;
            u64(v42 + 0x10) = v47;
            u64(v42 + 0x18) = v48;
            v40 += 0x20;
            v42 += 0x20;
            if (v40 == v18) break;
        }
    }
    int32_t v53 = i32(v40 + 8);
    u64(v42) = u64(v40);
    i32(v42 + 8) = v53;
    return ret(v47);
}
DECOMP_PORT(002E1A08, kDiffNoResult)

// CareerSetFirstBuy
static void decomp_002E1B90(void) {
    const int32_t self = arg(0);
    i32(i32(0x3D9398) + 0x14) = self;
    return ret(0x3E0000);
}
DECOMP_PORT(002E1B90, kDiffNoResult)

// CareerIsFirstBuy
static void decomp_002E1BA0(void) {
    return ret(i32(i32(0x3D9398) + 0x14));
}
DECOMP_PORT(002E1BA0, 0)

// CareerOwnsCar
static void decomp_002E1C50(void) {
    const int32_t self = arg(0);
    int32_t v1;
    int32_t v2;
    int32_t v3;
    int32_t v5;
    int32_t v6;
    int32_t v11;
    int32_t v12;
    int32_t v13;
    v1 = i32(0x3D9398);
    v2 = i32(v1 + 0xC);
    v3 = 0;
    if (v2 > 0) {
        v5 = v1 + 0x68;
        v6 = v2 & 3;
        if (v2 > 0) {
            if (v6 == 0) {
                v13 = i32(v5);
                goto L2E1CD4;
            }
            if (v6 < 2) {
                v12 = i32(v5);
                goto L2E1CB8;
            }
            if (v6 < 3) {
                v11 = i32(v5);
            } else {
                v5 = v1 + 0x368;
                if (i32(v1 + 0x68) == self) return ret(1);
                v3 = 1;
                v11 = i32(v5);
            }
            v5 += 0x300;
            if (v11 == self) return ret(1);
            ++v3;
        }
        v12 = i32(v5);
L2E1CB8:
        ++v3;
        if (v12 == self) return ret(1);
        v5 += 0x300;
        if (v3 >= v2) return ret(0);
L2E1CD0:
        for (;;) {
            v13 = i32(v5);
            break;
        }
L2E1CD4:
        if (v13 != self && i32(v5 + 0x300) != self && i32(v5 + 0x600) != self) {
            v3 += 4;
            if (i32(v5 + 0x900) != self) {
                v5 += 0xC00;
                if (v3 < v2) goto L2E1CD0;
                return ret(0);
            }
        }
        return ret(1);
    }
    return ret(0);
}
DECOMP_PORT(002E1C50, 0)

// CareerMoneyEarned
static void decomp_002E1D38(void) {
    return ret(i32(i32(0x3D9398) + 8));
}
DECOMP_PORT(002E1D38, 0)

// CareerSpendMoney
static void decomp_002E1D48(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(0x3D9398);
    i32(v1 + 4) = i32(v1 + 4) - self;
    return ret(0x3E0000);
}
DECOMP_PORT(002E1D48, kDiffNoResult)

// CareerAddMoney
static void decomp_002E1D60(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(0x3D9398);
    int32_t v2 = i32(v1 + 4);
    int32_t v4 = v2 + self;
    if (v2 < v4) i32(v1 + 4) = v4;
    int32_t v6 = i32(v1 + 8);
    int32_t v7 = v6 + self;
    int32_t v8 = v6 < v7;
    if (v8 != 0) i32(v1 + 8) = v7;
    return ret(v8);
}
DECOMP_PORT(002E1D60, kDiffNoResult)

// CareerMoney
static void decomp_002E1D98(void) {
    return ret(i32(i32(0x3D9398) + 4));
}
DECOMP_PORT(002E1D98, 0)

// CareerGaragePrint
static void decomp_002E1DA8(void) {
    Frame frame(0x50);
    int32_t i = 0;
    int32_t v11 = i32(0x3D9398);
    call(f_00331E48, 0x2E1DE4, 0x41EE18 /* "Player has $%d, %d cars and %d parts" */, i32(v11 + 4), i32(v11 + 0xC), i32(v11 + 0x10));
    int32_t v18 = i32(0x3D9398);
    if (i32(v18 + 0xC) > 0) {
        int32_t v21 = 0;
        for (;;) {
            int32_t v24 = i32(0x3D9398);
            if (i < 4) call(f_00331E48, 0x2E1E18, 0x41EE40, i, i32(v24 + v21 + 0x68));
            ++i;
            v18 = i < i32(i32(0x3D9398) + 0xC);
            v21 += 0x300;
            if (v18 == 0) break;
        }
    }
    return ret(v18);
}
DECOMP_PORT(002E1DA8, kDiffNoResult)

// CareerGarageTo
static void decomp_002E1E50(void) {
    const int32_t self = arg(0);
    int32_t v2 = self + 0x80;
    int32_t v3 = i32(0x3D9398);
    int32_t v7 = v3 + 0xC60;
    if (((v3 | v2) & 7) == 0) {
        for (;;) {
            uint64_t v13 = u64(v3 + 8);
            uint64_t v14 = u64(v3 + 0x10);
            uint64_t v15 = u64(v3 + 0x18);
            u64(v2) = u64(v3);
            u64(v2 + 8) = v13;
            u64(v2 + 0x10) = v14;
            u64(v2 + 0x18) = v15;
            v3 += 0x20;
            v2 += 0x20;
            if (v3 == v7) break;
        }
    } else {
        for (;;) {
            uint64_t v9 = u64(v3 + 8);
            uint64_t v10 = u64(v3 + 0x10);
            uint64_t v11 = u64(v3 + 0x18);
            u64(v2) = u64(v3);
            u64(v2 + 8) = v9;
            u64(v2 + 0x10) = v10;
            u64(v2 + 0x18) = v11;
            v3 += 0x20;
            v2 += 0x20;
            if (v3 == v7) break;
        }
    }
    uint64_t v16 = u64(v3);
    u64(v2) = v16;
    return ret(v16);
}
DECOMP_PORT(002E1E50, kDiffNoResult)

// CareerGarageFrom
static void decomp_002E1F10(void) {
    const int32_t self = arg(0);
    int32_t v2 = self + 0x80;
    int32_t v3 = i32(0x3D9398);
    if (((v2 | v3) & 7) == 0) {
        for (;;) {
            uint64_t v12 = u64(v2 + 8);
            uint64_t v13 = u64(v2 + 0x10);
            uint64_t v14 = u64(v2 + 0x18);
            u64(v3) = u64(v2);
            u64(v3 + 8) = v12;
            u64(v3 + 0x10) = v13;
            u64(v3 + 0x18) = v14;
            v2 += 0x20;
            v3 += 0x20;
            if (v2 == self + 0xCE0) break;
        }
    } else {
        for (;;) {
            uint64_t v8 = u64(v2 + 8);
            uint64_t v9 = u64(v2 + 0x10);
            uint64_t v10 = u64(v2 + 0x18);
            u64(v3) = u64(v2);
            u64(v3 + 8) = v8;
            u64(v3 + 0x10) = v9;
            u64(v3 + 0x18) = v10;
            v2 += 0x20;
            v3 += 0x20;
            if (v2 == self + 0xCE0) break;
        }
    }
    uint64_t v15 = u64(v2);
    u64(v3) = v15;
    return ret(v15);
}
DECOMP_PORT(002E1F10, kDiffNoResult)

// CareerGarageDelete
static void decomp_002E1FD0(void) {
    Frame frame(0x20);
    int32_t v6 = call(f_0012DC30, 0x2E1FE8, i32(0x3D9398));
    i32(0x3D9398) = 0;
    return ret(v6);
}
DECOMP_PORT(002E1FD0, kDiffNoResult)

// CareerGarageNew
static void decomp_002E2000(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_0012E870, 0x2E201C, 0xC68, 0x41EE08 /* "CDBupgr Info" */);
    i32(0x3D9398) = v7;
    return ret(v7);
}
DECOMP_PORT(002E2000, kDiffNoResult)

// PartKeyByte
static void decomp_002E2038(void) {
    const int32_t self = arg(0);
    return ret(self & 0xFF);
}
DECOMP_PORT(002E2038, 0)

// CareerFindSparePart
static void decomp_002E2040(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1;
    int32_t v2;
    int32_t v3;
    int32_t v5;
    int32_t v6;
    int32_t v11;
    int32_t v12;
    int32_t v13;
    int32_t v14;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v27;
    int32_t v31;
    int32_t v32;
    int32_t v33;
    int32_t v37;
    int32_t v39;
    int32_t v41;
    v1 = i32(0x3D9398);
    v2 = i32(v1 + 0xC);
    v3 = 0;
    if (v2 > 0) {
        v5 = v1 + 0x68;
        v6 = v2 & 3;
        if (v2 > 0) {
            if (v6 == 0) {
                v14 = i32(v5);
                goto L2E20CC;
            }
            if (v6 < 2) {
                v13 = i32(v5);
                goto L2E20B0;
            }
            if (v6 < 3) {
                v11 = i32(v5);
            } else {
                if (i32(v1 + 0x68) == self) {
                    v12 = i32(v1 + 0x10);
                    goto L2E2110;
                }
                v5 = v1 + 0x368;
                v3 = 1;
                v11 = i32(v5);
            }
            v1 = i32(0x3D9398);
            if (v11 == self) goto L2E210C;
            v5 += 0x300;
            ++v3;
        }
        v13 = i32(v5);
L2E20B0:
        v1 = i32(0x3D9398);
        if (v13 == self) goto L2E210C;
        ++v3;
        v5 += 0x300;
        if (v3 >= v2) goto L2E210C;
L2E20C8:
        for (;;) {
            v14 = i32(v5);
            break;
        }
L2E20CC:
        v1 = i32(0x3D9398);
        if (v14 != self) {
            if (i32(v5 + 0x300) == self) {
                v12 = i32(v1 + 0x10);
                goto L2E2110;
            }
            if (i32(v5 + 0x600) == self) {
                v12 = i32(v1 + 0x10);
                goto L2E2110;
            }
            if (i32(v5 + 0x900) == self) {
                v12 = i32(v1 + 0x10);
                goto L2E2110;
            }
            v3 += 4;
            v5 += 0xC00;
            if (v3 < v2) goto L2E20C8;
            v1 = i32(0x3D9398);
        }
    }
L2E210C:
    v12 = i32(v1 + 0x10);
L2E2110:
    v20 = 0;
    if (v12 > 0) {
        v21 = v12;
        v22 = v1 + 0x1B;
        v23 = v21 & 3;
        if (v21 > 0) {
            if (v23 == 0) {
                v33 = u8(v22 - 2);
                goto L2E21BC;
            }
            if (v23 < 2) {
                v32 = u8(v22 - 2);
                goto L2E2190;
            }
            v27 = u8(v22 - 2);
            if (v23 >= 3) {
                v22 += 4;
                if (v27 != self) {
                    ++v20;
                } else {
                    ++v20;
                    if (u8(v1 + 0x1B) == b) return ret(0);
                }
                v27 = u8(v22 - 2);
            }
            if (v27 != self) {
                v22 += 4;
            } else {
                v31 = u8(v22);
                v22 += 4;
                if (v31 == b) return ret(v20);
            }
            ++v20;
        }
        v32 = u8(v22 - 2);
L2E2190:
        if (v32 != self) {
            ++v20;
        } else {
            if (u8(v22) == b) return ret(v20);
            ++v20;
        }
        v22 += 4;
        if (v20 >= v21) return ret(0);
L2E21B8:
        for (;;) {
            v33 = u8(v22 - 2);
            break;
        }
L2E21BC:
        if (v33 != self) {
            v37 = u8(v22 + 2);
        } else {
            if (u8(v22) == b) return ret(v20);
            v37 = u8(v22 + 2);
        }
        v39 = v20 + 1;
        if (v37 != self) {
            v41 = u8(v22 + 6);
        } else {
            if (u8(v22 + 4) == b) return ret(v39);
            v41 = u8(v22 + 6);
        }
        v39 = v20 + 2;
        if (v41 != self || u8(v22 + 8) != b) {
            v39 = v20 + 3;
            if (u8(v22 + 0xA) != self || u8(v22 + 0xC) != b) {
                v20 += 4;
                v22 += 0x10;
                if (v20 < v21) goto L2E21B8;
                return ret(0);
            }
        }
        return ret(v39);
        return ret(v20);
    }
    return ret(0);
}
DECOMP_PORT(002E2040, 0)

// CareerCarSlotOf
static void decomp_002E2238(void) {
    const int32_t self = arg(0);
    int32_t v1;
    int32_t v2;
    int32_t v3;
    int32_t v5;
    int32_t v6;
    int32_t v12;
    int32_t v13;
    int32_t v14;
    int32_t v17;
    v1 = i32(0x3D9398);
    v2 = i32(v1 + 0xC);
    v3 = 0;
    if (v2 > 0) {
        v5 = v1 + 0x68;
        v6 = v2 & 3;
        if (v2 > 0) {
            if (v6 == 0) {
                v14 = i32(v5);
                goto L2E22CC;
            }
            if (v6 < 2) {
                v13 = i32(v5);
                goto L2E22B0;
            }
            if (v6 < 3) {
                v12 = i32(v5);
            } else {
                v5 = v1 + 0x368;
                if (i32(v1 + 0x68) == self) return ret(0);
                v3 = 1;
                v12 = i32(v5);
            }
            v5 += 0x300;
            if (v12 == self) return ret(v3);
            ++v3;
        }
        v13 = i32(v5);
L2E22B0:
        if (v13 == self) return ret(v3);
        ++v3;
        v5 += 0x300;
        if (v3 >= v2) return ret(0);
L2E22C8:
        for (;;) {
            v14 = i32(v5);
            break;
        }
L2E22CC:
        if (v14 != self) {
            v17 = v3 + 1;
            if (i32(v5 + 0x300) != self) {
                v17 = v3 + 2;
                if (i32(v5 + 0x600) != self) {
                    v17 = v3 + 3;
                    if (i32(v5 + 0x900) != self) {
                        v3 += 4;
                        v5 += 0xC00;
                        if (v3 < v2) goto L2E22C8;
                        return ret(0);
                    }
                }
            }
            return ret(v17);
        }
        return ret(v3);
    }
    return ret(0);
}
DECOMP_PORT(002E2238, 0)

// CareerUseCar
static void decomp_002E2318(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = call(f_002E4280, 0x2E2338, self);
    int32_t v13 = call(f_002E1710, 0x2E2340);
    int32_t v17 = call(f_002E03C8, 0x2E2348);
    call(f_00129FC0, 0x2E235C, v17, v13, i32(v9 + 4));
    int32_t v27 = call(f_002E0568, 0x2E2364);
    int32_t v31 = call(f_002E03C8, 0x2E236C);
    call(f_00128CB0, 0x2E2378, v27 + 0x24, v31);
    call(f_002E2ED8, 0x2E2380, self);
    return tail(frame, f_002E26D0, i32(v9), v17);
}
DECOMP_PORT(002E2318, kDiffNoResult)

// CareerUseTuning
static void decomp_002E23A8(void) {
    Frame frame(0x20);
    int32_t v4 = call(f_002E03C8, 0x2E23BC);
    call(f_002E26A8, 0x2E23C8, v4);
    return tail(frame, f_00128DB8, v4);
}
DECOMP_PORT(002E23A8, kDiffNoResult)

// CareerTryTuning
static void decomp_002E23E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v7 = call(f_002E03C8, 0x2E23F8);
    call(f_002E26A8, 0x2E2404, v7);
    return tail(frame, f_002E26D0, self, v7);
}
DECOMP_PORT(002E23E0, kDiffNoResult)

// CareerCarMenuStep
static void decomp_002E2420(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v16 = -1;
    int32_t i = 0;
    int32_t v20 = call(f_002E03C8, 0x2E2464);
    int32_t v24 = call(f_00211230, 0x2E246C, v20);
    i32(frame.sp) = b < 4;
    for (;;) {
        if (i >= call(f_00213260, 0x2E24A0)) {
            if (v16 != v24) {
                call(f_001767B8, 0x2E24BC, v24, v16);
                int32_t v39 = -1;
                int32_t j = 0;
                for (;;) {
                    if (j >= call(f_002E1BB0, 0x2E24F0) || v39 != -1) {
                        call(f_002E23A8, 0x2E250C);
                        call(f_002E2318, 0x2E2514, v39);
                        call(f_00179910, 0x2E251C);
                        break;
                    }
                    int32_t v47 = call(f_002E4280, 0x2E24D8, j);
                    v39 = i32(v47 + 4) == self ? j : v39;
                    ++j;
                }
            }
            int32_t v62 = i32(frame.sp);
            if (c < 4 && v16 != v24) {
                call(f_0016F478, 0x2E2534, v24, c);
                v62 = i32(frame.sp);
            }
            if (v62 == 0) return ret(v62);
            return tail(frame, f_0016F478, v16, b);
        }
        int32_t v95 = call(f_00213238, 0x2E2488, i);
        v16 = i32(v95 + 0x120) == self ? i : v16;
        ++i;
    }
}
DECOMP_PORT(002E2420, kDiffNoResult)

// CareerRepairCost
static void decomp_002E25A0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v27;
    Num r29;
    int32_t v12 = call(f_002E2EC8, 0x2E25C8);
    int32_t v17 = call(f_002E4280, 0x2E25D4, v12);
    int32_t v20 = i32(v17 + 4);
    int32_t v22 = call(f_002DD718, 0x2E25E0, v20);
    if (v22 == 0) {
        int32_t v66 = call(f_002E2EC8, 0x2E265C);
        return tail(frame, f_00331DF0, 0x41EFB8 /* "CManager: No CarStateBlock for owned car %d (vehicle_id %d)" */, v66, v20);
    }
    call(f_002DD710, 0x2E25F4, v22);
    v27 = result();
    r29 = result_f();
    if (!(0.0f < r29)) return ret(v27);
    call(f_002DD250, 0x2E2618, v22, x0);
    call(f_00179910, 0x2E2620);
    int32_t v44 = call(f_002E4048, 0x2E2630, v12, self != 0, x0);
    return tail(frame, f_002E1D48, v44);
}
DECOMP_PORT(002E25A0, kDiffNoResult)

// CareerForgetTuning
static void decomp_002E26A8(void) {
    const int32_t self = arg(0);
    return tail(f_00129E48, self);
}
DECOMP_PORT(002E26A8, kDiffNoResult)

// CareerDataStaticInit4
static void decomp_002E26B0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2E26C4, 0x4AAFB8));
}
DECOMP_PORT(002E26B0, 0)

// CareerPutTuning
static void decomp_002E26D0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_002E1380, 0x2E26E8, self, frame.sp);
    return ret(call(f_00129E68, 0x2E26F4, frame.sp, b));
}
DECOMP_PORT(002E26D0, kDiffNoResult)

// AutoShopGetVehicleStats
static void decomp_002E2708(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    int32_t v41;
    int32_t v8 = call(f_002E4280, 0x2E2720, self);
    int32_t v13 = call(f_0012C898, 0x2E272C, i32(v8 + 0xC));
    if (v13 == 0) {
        call(f_003A5FD0, 0x2E276C, b, 0, 0x14);
    } else {
        uint64_t v18 = u64(v13 + 8);
        int32_t v19 = i32(v13 + 0x10);
        u64(b) = u64(v13);
        u64(b + 8) = v18;
        i32(b + 0x10) = v19;
    }
    if (call(f_002E1870, 0x2E277C, i32(v8), 0, frame.sp) == 0) {
        v33 = i32(v8);
    } else {
        i32(b + 4) = i32(b + 4) + 1;
        v33 = i32(v8);
    }
    if (call(f_002E1870, 0x2E27A0, v33, 1, frame.sp) == 0) {
        v41 = i32(v8);
    } else {
        i32(b + 8) = i32(b + 8) + 1;
        v41 = i32(v8);
    }
    int32_t v44 = call(f_002E1870, 0x2E27C4, v41, 4, frame.sp);
    if (v44 != 0) {
        v44 = i32(b + 0xC) + 1;
        i32(b + 0xC) = v44;
    }
    return ret(v44);
}
DECOMP_PORT(002E2708, kDiffNoResult)

// CareerPointsFor178
static void decomp_002E27E8(void) {
    return ret(0x64);
}
DECOMP_PORT(002E27E8, 0)

// CareerPointsFor17C
static void decomp_002E27F0(void) {
    return ret(0x32);
}
DECOMP_PORT(002E27F0, 0)

// CareerRankReached
static void decomp_002E27F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_002E0F10, 0x2E280C);
    return ret(i32(self * 4 + 0x41EFF8) >= v6);
}
DECOMP_PORT(002E27F8, 0)

// CareerRankNeeded
static void decomp_002E2838(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 4 + 0x41EFF8));
}
DECOMP_PORT(002E2838, 0)

// MoneyToText
static void decomp_002E2850(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v42;
    if (quotient(self, 0xF4240) <= 0) {
        if (quotient(self - quotient(self, 0xF4240) * 0xF4240, 0x3E8) <= 0) {
            call(f_003A7068, 0x2E2908, b, 0x41EFB0 /* "$%d" */, self, modulo(self, 0x3E8));
            v42 = b;
        } else {
            call(f_003A7068, 0x2E28F4, b, 0x41EFA0 /* "$%d,%03d" */, quotient(self - quotient(self, 0xF4240) * 0xF4240, 0x3E8), modulo(self, 0x3E8));
            v42 = b;
        }
    } else {
        uint64_t v33 = call_wide(f_003A3CC8, 0x2E28C0, Num(to_float(self) * 1e-06f));
        call(f_003A7068, 0x2E28D0, b, 0x41EF98 /* "$%.2f M" */, v33);
        v42 = b;
    }
    return ret(v42);
}
DECOMP_PORT(002E2850, 0)

// CareerLastCarSlot
static void decomp_002E2920(void) {
    Frame frame(0x10);
    return ret(call(f_002E1BB0, 0x2E2930) - 1);
}
DECOMP_PORT(002E2920, 0)

// EveSumOfContests
static void decomp_002E2940(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v10;
    int32_t v11;
    Num r74;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v23;
    int32_t v27;
    int32_t v32;
    int32_t v38;
    int32_t v44;
    int32_t v46;
    int32_t v49;
    int32_t v54;
    int32_t v58;
    v8 = 0;
    v10 = 0;
    v11 = call(f_00125558, 0x2E2968, self);
    v14 = i32(v11 + 0x70);
    if (v14 > 0) {
        v15 = v14 & 3;
        if (v14 > 0) {
            v16 = v8;
            if (v15 == 0) goto L2E29DC;
            if (v15 < 2) goto L2E29C4;
            if (v15 >= 3) {
                v23 = call(f_001252F0, 0x2E29A0, self, 0);
                v8 = 1;
                v10 = i32(v23 + 0x1C);
                v16 = 1;
            }
            v27 = call(f_001252F0, 0x2E29B4, self, v16);
            ++v8;
            v10 += i32(v27 + 0x1C);
        }
        v16 = v8;
L2E29C4:
        v32 = call(f_001252F0, 0x2E29CC, self, v16);
        ++v8;
L2E2A24:
        for (;;) {
            v10 += i32(v32 + 0x1C);
            if (v8 >= v14) goto L2E2A34;
            v16 = v8;
            break;
        }
L2E29DC:
        v38 = call(f_001252F0, 0x2E29E4, self, v16);
        v44 = v10 + i32(v38 + 0x1C);
        v46 = call(f_001252F0, 0x2E29F8, self, v8 + 1);
        v49 = i32(v46 + 0x1C);
        v54 = call(f_001252F0, 0x2E2A0C, self, v8 + 2);
        v58 = v8 + 3;
        v8 += 4;
        v10 = v44 + v49 + i32(v54 + 0x1C);
        v32 = call(f_001252F0, 0x2E2A24, self, v58);
        goto L2E2A24;
    }
L2E2A34:
    r74 = bits(to_int(to_float(v10) * call_f(f_002E5118, 0x2E2A3C)));
    return ret_f(r74, bits_of(r74));
}
DECOMP_PORT(002E2940, kDiffFloatRet)

// NumberEnding
static void decomp_002E2A70(void) {
    Frame frame(0x10);
    int32_t self = arg(0);
    int32_t v13;
    if (self < 0) self = 0 - self;
    uint64_t v7 = u64(0x41EF90);
    u64(frame.sp) = u64(0x41EF88);
    u64(frame.sp + 8) = v7;
    int32_t v8 = self < 4;
    if (self >= 0x15) {
        self = modulo(self, 0xA);
        v8 = self < 4;
    }
    if (v8 != 0) {
        v13 = i32(frame.sp + self * 4);
    } else {
        v13 = 0x41EF68;
    }
    return ret(v13);
}
DECOMP_PORT(002E2A70, 0)

// CareerNextResetJump
static void decomp_002E2AE8(void) {
    return tail(f_002E2B10);
}
DECOMP_PORT(002E2AE8, kDiffNoResult)

// CareerDataStaticInit5
static void decomp_002E2AF0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2E2B04, 0x4AAFC0));
}
DECOMP_PORT(002E2AF0, 0)

// CareerNextReset
static void decomp_002E2B10(void) {
    i32(0x3D93A4) = 0;
    i32(0x3D93A8) = 0;
    i32(0x3D93B0) = 0;
    i32(0x3D93B4) = 0;
    i32(0x4AAFD8) = 0;
    i32(0x3D93AC) = 0;
    i32(0x4AAFCC) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(002E2B10, kDiffNoResult)

// CareerNextTaken
static void decomp_002E2B50(void) {
    i32(0x4AAFCC) = 0;
    return ret(0x4B0000);
}
DECOMP_PORT(002E2B50, kDiffNoResult)

// CareerNextIsWaiting
static void decomp_002E2B60(void) {
    if (i32(0x3D93A0) == 0) return ret(0);
    return ret(i32(0x4AAFCC));
}
DECOMP_PORT(002E2B60, 0)

// CareerNextIsAny
static void decomp_002E2B80(void) {
    int32_t v2 = 0;
    if (i32(0x3D93AC) == 0) {
        if (i32(0x3D93A8) != 0) {
            v2 = 1;
            return ret(v2);
        }
        if (i32(0x3D93A4) == 0) return ret(v2);
    }
    v2 = 1;
    return ret(v2);
}
DECOMP_PORT(002E2B80, 0)

// CareerNextFlagGet
static void decomp_002E2BC0(void) {
    return ret(i32(0x3D93AC));
}
DECOMP_PORT(002E2BC0, 0)

// CareerNextFlagClear
static void decomp_002E2BD0(void) {
    i32(0x3D93AC) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(002E2BD0, kDiffNoResult)

// CareerNextFlagSet
static void decomp_002E2BE0(void) {
    i32(0x3D93AC) = 1;
    i32(0x4AAFCC) = 1;
    return ret(1);
}
DECOMP_PORT(002E2BE0, kDiffNoResult)

// CareerIsChallengeRace2
static void decomp_002E2BF8(void) {
    int32_t v2 = 0;
    if (i32(0x3D93A0) != 0) v2 = i32(0x4AAFD8) != 0;
    return ret(v2);
}
DECOMP_PORT(002E2BF8, 0)

// CareerIsChallengeRace
static void decomp_002E2D28(void) {
    int32_t v2 = 0;
    if (i32(0x3D93A0) != 0) v2 = i32(0x4AAFD8) != 0;
    return ret(v2);
}
DECOMP_PORT(002E2D28, 0)

// CareerSetChallengeRace
static void decomp_002E2D50(void) {
    int32_t self = arg(0);
    int32_t v3 = 0x4AAFDC;
    i32(0x4AAFD8) = 1;
    if (((self | 0x4AAFDC) & 7) == 0) {
        int32_t v12 = self + 0xE0;
        for (;;) {
            uint64_t v14 = u64(self + 8);
            uint64_t v15 = u64(self + 0x10);
            uint64_t v16 = u64(self + 0x18);
            u64(v3) = u64(self);
            u64(v3 + 8) = v14;
            u64(v3 + 0x10) = v15;
            u64(v3 + 0x18) = v16;
            self += 0x20;
            v3 += 0x20;
            if (self == v12) break;
        }
    } else {
        int32_t v7 = self + 0xE0;
        for (;;) {
            uint64_t v9 = u64(self + 8);
            uint64_t v10 = u64(self + 0x10);
            uint64_t v11 = u64(self + 0x18);
            u64(v3) = u64(self);
            u64(v3 + 8) = v9;
            u64(v3 + 0x10) = v10;
            u64(v3 + 0x18) = v11;
            self += 0x20;
            v3 += 0x20;
            if (self == v7) break;
        }
    }
    uint64_t v17 = u64(self);
    uint64_t v18 = u64(self + 8);
    uint64_t v19 = u64(self + 0x10);
    u64(v3) = v17;
    u64(v3 + 8) = v18;
    u64(v3 + 0x10) = v19;
    return ret(v17);
}
DECOMP_PORT(002E2D50, kDiffNoResult)

// CareerEveWasLeft
static void decomp_002E2E40(void) {
    if (i32(0x3D93A0) == 0) return ret(i32(0x3D93B0) != 0);
    if (i32(0x3D93B0) == 0) return ret(0);
    return ret(i32(0x3D93B4) == 1);
}
DECOMP_PORT(002E2E40, 0)

// CareerEveLeaveAnswer
static void decomp_002E2E80(void) {
    const int32_t self = arg(0);
    if (self == 0) {
        i32(0x3D93B4) = 2;
        return ret(2);
    }
    i32(0x3D93B4) = 1;
    return ret(1);
}
DECOMP_PORT(002E2E80, kDiffNoResult)

// CareerEveLeaveReset
static void decomp_002E2EA0(void) {
    i32(0x3D93B0) = 1;
    i32(0x3D93B4) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(002E2EA0, kDiffNoResult)

// CareerForgetCarSlot
static void decomp_002E2EB8(void) {
    i32(0x4AAFD0) = 0;
    return ret(0x4B0000);
}
DECOMP_PORT(002E2EB8, kDiffNoResult)

// CareerCarSlot
static void decomp_002E2EC8(void) {
    return ret(i32(0x4AAFD4));
}
DECOMP_PORT(002E2EC8, 0)

// CareerSetCarSlot
static void decomp_002E2ED8(void) {
    const int32_t self = arg(0);
    i32(0x4AAFD0) = 1;
    i32(0x4AAFD4) = self;
    return ret(0x4B0000);
}
DECOMP_PORT(002E2ED8, kDiffNoResult)

// CareerNextPlace
static void decomp_002E2EF0(void) {
    return ret(i32(0x3D93A8));
}
DECOMP_PORT(002E2EF0, 0)

// CareerSetNextPlace
static void decomp_002E2F00(void) {
    const int32_t self = arg(0);
    i32(0x3D93A8) = self;
    i32(0x4AAFCC) = 1;
    return ret(0x3E0000);
}
DECOMP_PORT(002E2F00, kDiffNoResult)

// CareerNextIsEve
static void decomp_002E2F18(void) {
    return ret(i32(0x3D93A4));
}
DECOMP_PORT(002E2F18, 0)

// CareerNextEve
static void decomp_002E2F28(void) {
    return ret(i32(0x4AAFC8));
}
DECOMP_PORT(002E2F28, 0)

// CareerSetNextEve
static void decomp_002E2F38(void) {
    const int32_t self = arg(0);
    i32(0x4AAFC8) = self;
    i32(0x4AAFCC) = 1;
    i32(0x3D93A4) = 1;
    return ret(0x4B0000);
}
DECOMP_PORT(002E2F38, kDiffNoResult)

// CareerNextEnd
static void decomp_002E2F58(void) {
    i32(0x3D93A0) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(002E2F58, kDiffNoResult)

// CareerNextBegin
static void decomp_002E2F68(void) {
    Frame frame(0x10);
    call(f_002E2B10, 0x2E2F78);
    i32(0x4AAFD0) = 0;
    i32(0x3D93A0) = 1;
    return ret(0x4B0000);
}
DECOMP_PORT(002E2F68, kDiffNoResult)

// AutoShopLoad
static void decomp_002E2F98(void) {
    Frame frame(0x10);
    i32(0x3D93D4) = 1;
    call(f_002E2FC0, 0x2E2FB0);
    return tail(frame, f_002E3F98);
}
DECOMP_PORT(002E2F98, kDiffNoResult)

// AutoShopLoadPrices
static void decomp_002E2FC0(void) {
    Frame frame(0xB0);
    int32_t v134;
    int32_t v265;
    int32_t v15;
    int32_t v146;
    Num r19;
    int32_t v274;
    int32_t v152;
    int32_t v25;
    int32_t v280;
    int32_t v281;
    int32_t v156;
    int32_t v29;
    int32_t v162;
    int32_t v165;
    int32_t v170;
    int32_t v44;
    int32_t v304;
    int32_t v179;
    int32_t v181;
    int32_t v186;
    int32_t v189;
    int32_t i;
    int32_t v63;
    int32_t v191;
    int32_t v319;
    int32_t v194;
    int32_t v67;
    int32_t v327;
    int32_t v73;
    int32_t v77;
    int32_t v205;
    int32_t v208;
    int32_t v247;
    Num r93;
    int32_t v100;
    int32_t v104;
    int32_t v234;
    int32_t v108;
    int32_t v238;
    int32_t v113;
    int32_t v119;
    int32_t v120;
    int32_t v255;
    v15 = call(f_00134DD0, 0x2E2FFC, 0x41F008 /* "buycar.val" */);
    r19 = 1.0f;
    i32(0x3D93BC) = 0;
    v25 = call(f_0012E7D0, 0x2E3020, 0x410, 0x41F018 /* "ASChassisList" */);
    v29 = i32(v15);
    i32(0x3D93B8) = v25;
    if (call_at(i32(v29 + 0x10), 0x2E3044, v15, 0x41F028 /* "settings" */) != 0) {
        v44 = call_at(i32(i32(v15) + 8), 0x2E305C, v15, 0x41F028 /* "settings" */);
        r19 = call_f_at(i32(i32(v44) + 0x28), 0x2E307C, v44, 0x41F038 /* "car_price_multiplier" */, r19);
    }
    v63 = 0;
    v67 = call_at(i32(i32(v15) + 0xC), 0x2E3098, v15, 0);
    if (v67 != 0) {
        v73 = i32(v67);
        for (;;) {
            v77 = call_at(i32(v73 + 8), 0x2E30C4, v67);
            if (call(f_003A72D8, 0x2E30D0, v77, 0x41F050 /* "car" */) != 0) {
                v119 = i32(v15);
            } else {
                r93 = call_f_at(i32(i32(v67) + 0x24), 0x2E30F0, v67, 0x41F058 /* "price" */);
                v100 = i32(v67);
                v104 = i32(v100 + 0x14);
                f32(i32(0x3D93BC) * 8 + i32(0x3D93B8) + 4) = bits(to_int(r93 * r19));
                v108 = call_at(v104, 0x2E312C, v67, 0x41F060 /* "chassis" */, v100);
                v113 = i32(0x3D93BC);
                i32(v113 * 8 + i32(0x3D93B8)) = v108;
                i32(0x3D93BC) = v113 + 1;
                v119 = i32(v15);
            }
            v120 = v63 + 1;
            v63 = v120;
            v67 = call_at(i32(v119 + 0xC), 0x2E3170, v15, v120, v119);
            if (v67 == 0) break;
            v73 = i32(v67);
        }
    }
    v134 = 0;
    call(f_003A6130, 0x2E31B4, i32(0x3D93B8), i32(0x3D93BC), 8, 0x2E3F88);
    v146 = call_at(i32(i32(v15) + 0xC), 0x2E31C8, v15, 0);
    i32(0x3D93C0) = call(f_0012E7D0, 0x2E31D8, 0x2800, 0x41F068 /* "ASCarList" */);
    i32(0x3D93C4) = 0;
    if (v146 != 0) {
        v152 = i32(v146);
        for (;;) {
            v156 = call_at(i32(v152 + 8), 0x2E31F4, v146);
            v162 = call(f_003A72D8, 0x2E3204, v156, 0x41F078 /* "vehicle" */);
            v165 = i32(0x3D93C4);
            if (v162 != 0) {
                v170 = call_at(i32(i32(v146) + 8), 0x2E321C, v146, kKeep, kKeep, v165);
                v179 = v134 + 1;
                if (call(f_003A72D8, 0x2E322C, v170, 0x41F080 /* "foo_vehicle" */) != 0) goto L2E3454;
                v165 = i32(0x3D93C4);
            }
            v181 = i32(0x3D93C0);
            v186 = i32(v146);
            v189 = i32(v186 + 0x14);
            i = 0;
            v191 = 0;
            i32(v165 * 0x14 + v181) = v165;
            v194 = call_at(v189, 0x2E326C, v146, 0x41F060 /* "chassis" */, v186, v165, v181);
            i32(i32(0x3D93C4) * 0x14 + i32(0x3D93C0) + 0xC) = v194;
            v179 = v134 + 1;
            if (i32(0x3D93BC) <= 0) {
                v234 = i32(v146);
            } else {
                v205 = i32(0x3D93C4);
                for (;;) {
                    v208 = i * 8;
                    if (call(f_003A72D8, 0x2E32C4, i32(v208 + i32(0x3D93B8)), i32(v205 * 0x14 + i32(0x3D93C0) + 0xC)) == 0) {
                        v191 = 1;
                        i32(i32(0x3D93C4) * 0x14 + i32(0x3D93C0) + 8) = i32(v208 + i32(0x3D93B8) + 4);
                    }
                    ++i;
                    if (i >= i32(0x3D93BC)) {
                        v234 = i32(v146);
                        break;
                    }
                    v205 = i32(0x3D93C4);
                    if (v191 != 0) {
                        v234 = i32(v146);
                        break;
                    }
                }
            }
            v238 = call_at(i32(v234 + 8), 0x2E332C, v146);
            v247 = 0;
            if (call(f_003A72D8, 0x2E333C, v238, 0x41F078 /* "vehicle" */) != 0) {
                v274 = 0;
                for (;;) {
                    v280 = v274;
                    if (v274 >= call(f_0012A450, 0x2E3414)) {
                        v281 = i32(0x3D93C4);
                        if (v247 != 0) goto L2E344C;
                        call(f_00331DF0, 0x2E3448, 0x41F098 /* "autoshop: No matching chassis to %s from buy list found" */, i32(v281 * 0x14 + i32(0x3D93C0) + 0xC));
                        break;
                    }
                    v304 = call(f_0012A508, 0x2E33A8, v280);
                    if (call(f_003A72D8, 0x2E33C8, v304 + 8, i32(i32(0x3D93C4) * 0x14 + i32(0x3D93C0) + 0xC)) != 0) {
                        ++v274;
                    } else {
                        v319 = i32(0x3D93C4);
                        if (v247 != 0 && (i32(v304 + 0x48) & 0x100000) == 0) {
                            ++v274;
                        } else {
                            v247 = 1;
                            v327 = v319 * 0x14 + i32(0x3D93C0);
                            i32(v327 + 4) = i32(v304 + 4);
                            i32(v327 + 0x10) = i32(v304 + 0x38);
                            ++v274;
                        }
                    }
                }
            } else {
                v255 = call_at(i32(i32(v146) + 0x1C), 0x2E3360, v146, 0x41F090 /* "number" */);
                i32(i32(0x3D93C4) * 0x14 + i32(0x3D93C0) + 4) = v255;
                v265 = call(f_00129D90, 0x2E337C, v146);
                i32(i32(0x3D93C4) * 0x14 + i32(0x3D93C0) + 0x10) = v265;
            }
            v281 = i32(0x3D93C4);
L2E344C:
            i32(0x3D93C4) = v281 + 1;
L2E3454:
            v134 = v179;
            v146 = call_at(i32(i32(v15) + 0xC), 0x2E346C, v15, v179);
            if (v146 == 0) break;
            v152 = i32(v146);
        }
    }
    return tail(frame, f_00134D60, v15);
}
DECOMP_PORT(002E2FC0, kDiffNoResult)

// AutoShopDrivenCar
static void decomp_002E34B0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v10 = 0;
    int32_t v15 = call(f_002E03C8, 0x2E34E8);
    int32_t v19 = call(f_0012A280, 0x2E34F0, v15);
    int32_t v22 = i32(v19 + 4);
    int32_t i = 0;
    if (i32(0x3D93C8) > 0) {
        for (;;) {
            v10 = i * 0x14 + 0x4AB0E0;
            int32_t v32 = i32(0x3D93C8);
            if (i32(v10 + 4) == v22) {
                i32(self) = i;
                return ret(v10);
            }
            ++i;
            if (i >= v32) break;
        }
    }
    int32_t j = 0;
    call(f_00331E48, 0x2E3544, 0x41F0D0 /* "Dumping status: autoshop %d owned cars" */, i);
    if (i32(0x3D93C8) > 0) {
        for (;;) {
            int32_t v49 = j * 0x14;
            int32_t v50 = j;
            ++j;
            call(f_00331E48, 0x2E3584, 0x41F0F8, v50, i32(v49 + 0x4AB0E4), i32(v49 + 0x4AB0E0));
            if (j >= i32(0x3D93C8)) break;
        }
    }
    call(f_002E0168, 0x2E35B0);
    call(f_00331DF0, 0x2E35BC, 0x41F110 /* "autoshop: Player info not found (driving %d)" */, v22);
    i32(self) = 0;
    return ret(v10);
}
DECOMP_PORT(002E34B0, 0)

// AutoShopPickCarOfChassis
static void decomp_002E3A90(void) {
    Frame frame(0x270);
    const int32_t self = arg(0);
    int32_t v40;
    int32_t i;
    int32_t v11;
    int32_t v48;
    int32_t v55;
    int32_t v26;
    int32_t j;
    int32_t v29;
    int32_t v30;
    int32_t roll;
    i = 0;
    v11 = 0;
    if (i32(0x3D93C4) > 0) {
        for (;;) {
            v26 = v11 + 1;
            if (call(f_003A72D8, 0x2E3AE8, i32(v11 * 0x14 + i32(0x3D93C0) + 0xC), self) == 0) {
                j = 0;
                v29 = i32(0x3D93C8);
                v30 = 0;
                if (v29 > 0) {
                    v26 = v11 + 1;
                    for (;;) {
                        v40 = j * 0x14;
                        ++j;
                        v30 = i32(v40 + 0x4AB0E0) == i32(v11 * 0x14 + i32(0x3D93C0)) ? 1 : v30;
                        if (j >= v29 || v30 != 0) {
                            v48 = i32(0x3D93C4);
                            if (v30 != 0) goto L2E3B80;
                            break;
                        }
                    }
                }
                v55 = i * 4;
                ++i;
                i32(frame.sp + v55) = i32(v11 * 0x14 + i32(0x3D93C0));
            }
            v48 = i32(0x3D93C4);
L2E3B80:
            v11 = v26;
            if (v11 >= v48) break;
        }
    }
    roll = call(f_0012F4F0, 0x2E3B9C, 1, i);
    return ret(i32(frame.sp + roll * 4));
}
DECOMP_PORT(002E3A90, 0)

// CareerDataStaticInit6
static void decomp_002E3D00(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2E3D14, 0x4AB0D8));
}
DECOMP_PORT(002E3D00, 0)

// AutoShopUpgradesValue
static void decomp_002E3D20(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v7 = call(f_002E1D18, 0x2E3D3C, self);
    Num r10 = 0.0f;
    int32_t v17 = call(f_002E1870, 0x2E3D5C, v7, 0, frame.sp);
    int32_t v20 = i32(frame.sp);
    if (v17 != 0) r10 = to_float(call(f_002DFC68, 0x2E3D6C, v20, v7)) * 0.75f;
    int32_t v30 = call(f_002E1870, 0x2E3D90, v7, 1, frame.sp);
    int32_t v33 = i32(frame.sp);
    if (v30 != 0) r10 += to_float(call(f_002DFC68, 0x2E3DA0, v33, v7)) * 0.75f;
    int32_t v44 = call(f_002E1870, 0x2E3DC4, v7, 2, frame.sp);
    int32_t v47 = i32(frame.sp);
    if (v44 != 0) r10 += to_float(call(f_002DFC68, 0x2E3DD4, v47, v7)) * 0.75f;
    int32_t v58 = call(f_002E1870, 0x2E3DF8, v7, 3, frame.sp);
    int32_t v61 = i32(frame.sp);
    if (v58 != 0) r10 += to_float(call(f_002DFC68, 0x2E3E08, v61, v7)) * 0.75f;
    int32_t v72 = call(f_002E1870, 0x2E3E2C, v7, 4, frame.sp);
    int32_t v75 = i32(frame.sp);
    if (v72 != 0) r10 += to_float(call(f_002DFC68, 0x2E3E3C, v75, v7)) * 0.75f;
    return ret(to_int(r10));
}
DECOMP_PORT(002E3D20, 0)

// AutoShopPriceLevel
static void decomp_002E3EB0(void) {
    const int32_t self = arg(0);
    int32_t i = 1;
    int32_t v6 = 0;
    if (1 < i32(0x3D93C4)) {
        int32_t v8 = i32(0x3D93B8);
        for (;;) {
            int32_t v13 = i32(i * 8 + v8 + 4);
            if (i32(v6 * 8 + v8 + 4) < v13) v6 = self >= v13 ? i : v6;
            ++i;
            v8 = i32(0x3D93B8);
            if (i >= i32(0x3D93C4)) break;
        }
    }
    return ret(v6);
}
DECOMP_PORT(002E3EB0, 0)

// AutoShopSellValue
static void decomp_002E3F20(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v11 = call(f_002E3E70, 0x2E3F44, self);
    int32_t v16 = call(f_002E3D20, 0x2E3F50, self);
    return ret(v11 + v16 - call(f_002E3BC8, 0x2E3F60, self, x0));
}
DECOMP_PORT(002E3F20, 0)

// AutoShopOrder
static void decomp_002E3F88(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 4) - i32(b + 4));
}
DECOMP_PORT(002E3F88, 0)

// AutoShopRefreshGarage
static void decomp_002E3F98(void) {
    Frame frame(0x50);
    int32_t i = 0;
    uint64_t v9 = call(f_002E1BB0, 0x2E3FBC);
    i32(0x3D93C8) = v9;
    if ((int64_t)v9 > (int64_t)0) {
        for (;;) {
            int32_t v15 = call(f_002E1D18, 0x2E3FD8, i);
            int32_t v25 = i * 0x14;
            ++i;
            int32_t v28 = i < i32(0x3D93C8);
            int32_t v29 = i32(0x3D93C0) + v15 * 0x14;
            v9 = u64(v29);
            uint64_t v31 = u64(v29 + 8);
            int32_t v32 = i32(v29 + 0x10);
            u64(v25 + 0x4AB0E0) = v9;
            u64(v25 + 0x4AB0E8) = v31;
            i32(v25 + 0x4AB0F0) = v32;
            if (v28 == 0) break;
        }
    }
    return ret(v9);
}
DECOMP_PORT(002E3F98, kDiffNoResult)

// AutoShopRepairCost
static void decomp_002E4048(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v18 = call(f_002E3D20, 0x2E407C, self);
    Num r29 = to_float(v18 + i32(self * 0x14 + 0x4AB0E8)) * x0 * 0.33f;
    if (b == 0) r29 *= 0.5f;
    return ret(to_int(call_f(f_0039BA50, 0x2E40C0, r29) + 0.5f));
}
DECOMP_PORT(002E4048, 0)

// AutoShopDrivenDamageLoss
static void decomp_002E40F0(void) {
    Frame frame(0x20);
    int32_t v4 = call(f_002E34B0, 0x2E4100, frame.sp);
    int32_t v8 = call(f_002DD718, 0x2E4108, i32(v4 + 4));
    Num r14 = call_f(f_002DD710, 0x2E4110, v8);
    return ret(call(f_002E3BC8, 0x2E411C, i32(frame.sp), r14));
}
DECOMP_PORT(002E40F0, 0)

// AutoShopDrivenUpgrades
static void decomp_002E4128(void) {
    Frame frame(0x20);
    call(f_002E34B0, 0x2E4138, frame.sp);
    return ret(call(f_002E3D20, 0x2E4140, i32(frame.sp)));
}
DECOMP_PORT(002E4128, 0)

// AutoShopDrivenResale
static void decomp_002E4150(void) {
    Frame frame(0x20);
    call(f_002E34B0, 0x2E4160, frame.sp);
    return ret(call(f_002E3E70, 0x2E4168, i32(frame.sp)));
}
DECOMP_PORT(002E4150, 0)

// AutoShopDrivenValue
static void decomp_002E4178(void) {
    Frame frame(0x30);
    int32_t v5 = call(f_002E34B0, 0x2E418C, frame.sp);
    int32_t v9 = call(f_002DD718, 0x2E4194, i32(v5 + 4));
    int32_t v12 = i32(frame.sp);
    Num r16 = call_f(f_002DD710, 0x2E41A0, v9);
    return ret(call(f_002E3F20, 0x2E41AC, v12, r16));
}
DECOMP_PORT(002E4178, 0)

// AutoShopFillDriven
static void decomp_002E41C0(void) {
    Frame frame(0x20);
    return ret(call(f_002E34B0, 0x2E41D0, frame.sp));
}
DECOMP_PORT(002E41C0, 0)

// AutoShopForSaleCount
static void decomp_002E41E0(void) {
    return ret(i32(0x3D93D0));
}
DECOMP_PORT(002E41E0, 0)

// AutoShopForSaleAt
static void decomp_002E41F0(void) {
    const int32_t self = arg(0);
    return ret(i32(0x3D93C0) + i32(self * 4 + 0x4AB130) * 0x14);
}
DECOMP_PORT(002E41F0, 0)

// AutoShopForgetChoice
static void decomp_002E4220(void) {
    i32(0x3D93CC) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(002E4220, kDiffNoResult)

// AutoShopChooseCars
static void decomp_002E4230(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = call(f_002E27F8, 0x2E424C, 1);
    call(f_002E35F0, 0x2E4260, self, v8 != 0 ? 0x82 : 0x12);
    i32(0x3D93CC) = 1;
    return ret(1);
}
DECOMP_PORT(002E4230, kDiffNoResult)

// CareerGarageCar
static void decomp_002E4280(void) {
    const int32_t self = arg(0);
    return ret(self * 0x14 + 0x4AB0E0);
}
DECOMP_PORT(002E4280, 0)

// CareerSellCar
static void decomp_002E4298(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    if (call(f_002E1870, 0x2E42B4, self, 0, frame.sp) != 0) call(f_002E18E0, 0x2E42C4, self, 0);
    if (call(f_002E1870, 0x2E42D8, self, 1, frame.sp) != 0) call(f_002E18E0, 0x2E42E8, self, 1);
    if (call(f_002E1870, 0x2E42F8, self, 2, frame.sp) != 0) call(f_002E18E0, 0x2E4308, self, 2);
    if (call(f_002E1870, 0x2E4318, self, 3, frame.sp) != 0) call(f_002E18E0, 0x2E4328, self, 3);
    if (call(f_002E1870, 0x2E4338, self, 4, frame.sp) != 0) call(f_002E18E0, 0x2E4348, self, 4);
    call(f_002E1238, 0x2E4350, self);
    call(f_002D5B60, 0x2E4358, self);
    return ret(call(f_002E3F98, 0x2E4360));
}
DECOMP_PORT(002E4298, kDiffNoResult)

// CareerBuyCar
static void decomp_002E4370(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002E1BC0, 0x2E4384, self);
    call(f_002E3F98, 0x2E438C);
    int32_t v13 = -1;
    int32_t v14 = i32(0x3D93D0);
    int32_t i = 0;
    if (v14 > 0) {
        int32_t v18 = i * 4;
        for (;;) {
            v13 = i32(v18 + 0x4AB130) == self ? i : v13;
            ++i;
            if (i >= v14) break;
            v18 = i * 4;
            if (v13 != -1) break;
        }
    }
    int32_t v26 = i32(0x3D93D0);
    int32_t v27 = v13;
    i32(0x3D93D0) = v26 - 1;
    int32_t v29 = v27 < v26 - 1;
    if (v29 != 0) {
        int32_t v31 = i32(0x3D93D0);
        for (;;) {
            int32_t v36 = v27 * 4;
            int32_t v39 = i32(v27 * 4 + 0x4AB134);
            ++v27;
            v29 = v27 < v31;
            i32(v36 + 0x4AB130) = v39;
            if (v29 == 0) break;
        }
    }
    return ret(v29);
}
DECOMP_PORT(002E4370, kDiffNoResult)

// AutoShopCarAt
static void decomp_002E4440(void) {
    const int32_t self = arg(0);
    return ret(i32(0x3D93C0) + self * 0x14);
}
DECOMP_PORT(002E4440, 0)

// AutoShopCarCount
static void decomp_002E4458(void) {
    return ret(i32(0x3D93C4));
}
DECOMP_PORT(002E4458, 0)

// AutoShopReload
static void decomp_002E4468(void) {
    Frame frame(0x30);
    call(f_002E2F98, 0x2E4480);
    call(f_002E3F98, 0x2E4488);
    int32_t v13 = 2;
    int32_t v14 = i32(0x3D93C0);
    i32(0x3D93D4) = 2;
    if (v14 != 0) v13 = call(f_0012DC38, 0x2E44A4, v14);
    i32(0x3D93C0) = 0;
    int32_t v18 = i32(0x3D93B8);
    if (v18 == 0) {
        i32(0x3D93B8) = 0;
    } else {
        v13 = call(f_0012DC38, 0x2E44C0, v18);
        i32(0x3D93B8) = 0;
    }
    return ret(v13);
}
DECOMP_PORT(002E4468, kDiffNoResult)

// AutoShopEnd
static void decomp_002E44D8(void) {
    Frame frame(0x30);
    int32_t v4 = 2;
    int32_t v7 = i32(0x3D93C0);
    i32(0x3D93D4) = 2;
    if (v7 != 0) v4 = call(f_0012DC38, 0x2E4508, v7);
    i32(0x3D93C0) = 0;
    int32_t v12 = i32(0x3D93B8);
    if (v12 == 0) {
        i32(0x3D93B8) = 0;
    } else {
        v4 = call(f_0012DC38, 0x2E4524, v12);
        i32(0x3D93B8) = 0;
    }
    return ret(v4);
}
DECOMP_PORT(002E44D8, kDiffNoResult)

// CareerSetHasWon
static void decomp_002E4540(void) {
    const int32_t self = arg(0);
    i32(0x3D93E0) = self;
    if (self == 0) return ret(0x3E0000);
    return tail(f_002E09C8);
}
DECOMP_PORT(002E4540, kDiffNoResult)
