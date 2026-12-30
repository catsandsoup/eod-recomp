// Malt shop drivers, nicknames and gate races: three small tables of the Career.
// Limits: 32 nicknames.
// Files: challenges.val, home_challenges.val, nicknames.val, time_challenge.val.
// Names it looks up (settings, widgets, parts): name, sample, gate, bet, seconds.
// Memory it takes, bytes: "MaltShopCList" 3264, "MaltShopHList" 2176, "NickNameList" 1280, "GateRaceInfo" 568.
// State: 0x4AE4E8, 0x3D9400, 0x3D93F0, 0x3D93F8, 0x3D93E8, 0x4AE4D0, 0x3D9410, 0x3D9408, 0x4AE4D4, 0x3D940C.
// Called by: menu_players, home_challenges, town_places, menu_cars, bets, race_loop, career_run, announcer, point_to_point.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/career_save.h"

extern "C" {
void f_00119290(void), f_00120BE8(void), f_00120C80(void), f_001252F0(void), f_00125388(void), f_00125558(void), f_0012A560(void);
void f_0012DC30(void), f_0012E7D0(void), f_0012E870(void), f_00134D60(void), f_00134DD0(void), f_002E0B50(void), f_002E0BF0(void);
void f_002E0C08(void), f_002E0E60(void), f_002E0E78(void), f_002E0E88(void), f_002E0EE8(void), f_002E0F10(void), f_002E0F20(void);
void f_002E0F30(void), f_002E1710(void), f_002E1D48(void), f_002E1D60(void), f_002E27F8(void), f_002E2BD0(void), f_002E2BE0(void);
void f_002E5078(void), f_002E5200(void), f_002E5238(void), f_002E52B8(void), f_002E5758(void), f_002E5C48(void), f_002E5E18(void);
void f_002E6548(void), f_002E68C0(void), f_002E6B38(void), f_002E6B80(void), f_002E6C58(void), f_002E6C78(void), f_00331DF0(void);
void f_00331E48(void), f_003A778C(void);
}

using namespace decomp_lang;

// EffectsCareerStaticInit
static void decomp_002E6030(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2E6044, 0x4AE4C8));
}
DECOMP_PORT(002E6030, 0)

// MaltshopChallenge
static void decomp_002E6050(void) {
    if (career_lists::challenge_is_home() == 0) return ret(career_lists::away_challenges() + career_lists::challenge() * 0x44);
    return ret(career_lists::home_challenges() + career_lists::challenge() * 0x44);
}
DECOMP_PORT(002E6050, 0)

// MaltshopIsHome
static void decomp_002E6098(void) {
    if (career_lists::challenge() != -1 && career_lists::challenge_is_home() != 0) return ret(1);
    return ret(0);
}
DECOMP_PORT(002E6098, 0)

// MaltshopIsAway
static void decomp_002E60C8(void) {
    if (career_lists::challenge() != -1 && career_lists::challenge_is_home() == 0) return ret(1);
    return ret(0);
}
DECOMP_PORT(002E60C8, 0)

// MaltshopStartHome
static void decomp_002E60F8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v14 = career_lists::home_challenges() + self * 0x44;
    int32_t v16 = call(f_0012A560, 0x2E612C, i32(v14 + 4));
    call(f_002E5C48, 0x2E6140, v14, v16, 0);
    call(f_002E5E18, 0x2E6150, v14, v16, 0);
    career_lists::challenge() = self;
    career_lists::challenge_is_home() = 1;
    return ret(1);
}
DECOMP_PORT(002E60F8, kDiffNoResult)

// MaltshopStartAway
static void decomp_002E6180(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17 = career_lists::away_challenges() + self * 0x44;
    int32_t v19 = call(f_0012A560, 0x2E61BC, i32(v17 + 4));
    call(f_002E5C48, 0x2E61D0, v17, v19, b);
    call(f_002E5E18, 0x2E61E0, v17, v19, b);
    career_lists::challenge() = self;
    career_lists::challenge_is_home() = 0;
    return ret(0x4B0000);
}
DECOMP_PORT(002E6180, kDiffNoResult)

// MaltshopAnyHomeOpen
static void decomp_002E6210(void) {
    Frame frame(0x40);
    int32_t v23;
    int32_t i = 0;
    if (i32(0x4AE4DC) > 0) {
        for (;;) {
            int32_t v10 = call(f_002E0B50, 0x2E6240);
            v23 = 1;
            if (v10 >= i32(i * 0x44 + career_lists::home_challenges() + 0x2C)) return ret(v23);
            ++i;
            if (i >= i32(0x4AE4DC)) break;
        }
    }
    v23 = 0;
    return ret(v23);
}
DECOMP_PORT(002E6210, 0)

// MaltshopHomeIsOpen
static void decomp_002E6298(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_002E0B50, 0x2E62AC);
    return ret(v6 >= i32(self * 0x44 + career_lists::home_challenges() + 0x2C));
}
DECOMP_PORT(002E6298, 0)

// MaltshopTitleIsOpen
static void decomp_002E62E0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v12;
    if (call(f_002E27F8, 0x2E6300, 0) != 0) {
        v12 = call(f_002E27F8, 0x2E6318, 1) == 0 ? 6 : 0x30;
    } else {
        v12 = 1;
    }
    return ret(self < v12);
}
DECOMP_PORT(002E62E0, 0)

// MaltshopHomeCount
static void decomp_002E6338(void) {
    return ret(i32(0x4AE4DC));
}
DECOMP_PORT(002E6338, 0)

// MaltshopHomeGet
static void decomp_002E6348(void) {
    const int32_t self = arg(0);
    return ret(career_lists::home_challenges() + self * 0x44);
}
DECOMP_PORT(002E6348, 0)

// MaltshopLeader
static void decomp_002E6360(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v15;
    int32_t i = 0;
    if (i32(0x4AE4D8) > 0) {
        int32_t v11 = career_lists::away_challenges();
        for (;;) {
            v15 = i * 0x44 + v11;
            ++i;
            if (i32(v15 + 4) == self) return ret(v15);
            if (i >= i32(0x4AE4D8)) break;
        }
    }
    call(f_00331DF0, 0x2E63CC, 0x41F4D0 /* "Maltshop: couldn't find leader %d" */, self, i, 0x4B0000);
    v15 = career_lists::away_challenges();
    return ret(v15);
}
DECOMP_PORT(002E6360, 0)

// MaltshopEnd
static void decomp_002E63E0(void) {
    Frame frame(0x50);
    call(f_00134D60, 0x2E6410, i32(0x3D93F4));
    i32(0x3D93F4) = 0;
    call(f_0012DC30, 0x2E641C, career_lists::home_challenges());
    career_lists::home_challenges() = 0;
    call(f_00134D60, 0x2E6428, i32(0x3D93EC));
    i32(0x3D93EC) = 0;
    int32_t v24 = call(f_0012DC30, 0x2E6434, career_lists::away_challenges());
    career_lists::away_challenges() = 0;
    return ret(v24);
}
DECOMP_PORT(002E63E0, kDiffNoResult)

// MaltshopBegin
static void decomp_002E6458(void) {
    Frame frame(0x30);
    int32_t v9 = call(f_0012E7D0, 0x2E647C, 0xCC0, 0x41F440 /* "MaltShopCList" */);
    career_lists::away_challenges() = v9;
    i32(0x3D93EC) = call(f_002E5758, 0x2E64A4, 0x4AE4D8, 0x41F450 /* "challenges.val" */, v9, 0x30, 0);
    int32_t v27 = call(f_0012E7D0, 0x2E64BC, 0x880, 0x41F460 /* "MaltShopHList" */);
    career_lists::home_challenges() = v27;
    int32_t v37 = call(f_002E5758, 0x2E64E0, 0x4AE4DC, 0x41F470 /* "home_challenges.val" */, v27, 0x20, 1);
    i32(0x3D93F4) = v37;
    career_lists::challenge() = -1;
    return ret(v37);
}
DECOMP_PORT(002E6458, kDiffNoResult)

// NickNamesBegin
static void decomp_002E6508(void) {
    Frame frame(0x20);
    i32(0x3D93F8) = call(f_0012E7D0, 0x2E6524, 0x500, 0x41F838 /* "NickNameList" */);
    i32(0x4AE4E8) = 0;
    return tail(frame, f_002E6548);
}
DECOMP_PORT(002E6508, kDiffNoResult)

// NickNamesRead
static void decomp_002E6548(void) {
    Frame frame(0xA0);
    int32_t v39;
    int32_t v21 = call(f_00134DD0, 0x2E659C, 0x41F848 /* "nicknames.val" */);
    i32(0x4AE4E8) = 0;
    for (;;) {
        int32_t v25 = i32(0x4AE4E8);
        if (v25 >= 0x20) break;
        int32_t v32 = call_at(i32(i32(v21) + 0xC), 0x2E6638, v21, v25);
        int32_t v36 = i32(0x4AE4E8);
        if (v32 == 0) {
            if (i32(0x4AE4E8) >= 0x20) break;
            v39 = v21;
            return tail(frame, f_00134D60, v39);
        }
        int32_t v41 = i32(0x3D93F8);
        int32_t v47 = i32(i32(v32) + 0x14);
        int32_t v48 = v36 * 0x28 + v41;
        i32(v48) = v36;
        int32_t v50 = call_at(v47, 0x2E65CC, v32, 0x41F858 /* "name" */, v48, v41, v36);
        call(f_003A778C, 0x2E65E8, i32(0x3D93F8) + i32(0x4AE4E8) * 0x28 + 4, v50);
        int32_t v69 = call_at(i32(i32(v32) + 0x1C), 0x2E65FC, v32, 0x41F860 /* "sample" */);
        int32_t v72 = i32(0x4AE4E8);
        i32(v72 * 0x28 + i32(0x3D93F8) + 0x24) = v69;
        i32(0x4AE4E8) = v72 + 1;
    }
    call(f_00331DF0, 0x2E6664, 0x41F868 /* "Nickname: Max num names (%d) reached, get a programmer to in" */, 0x20);
    v39 = v21;
    return tail(frame, f_00134D60, v39);
}
DECOMP_PORT(002E6548, kDiffNoResult)

// EffectsCareerStaticInit2
static void decomp_002E6698(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2E66AC, 0x4AE4E0));
}
DECOMP_PORT(002E6698, 0)

// NickNameSample
static void decomp_002E66B8(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 0x28 + i32(0x3D93F8) + 0x24));
}
DECOMP_PORT(002E66B8, 0)

// NicknameAt
static void decomp_002E66D8(void) {
    const int32_t self = arg(0);
    return ret(i32(0x3D93F8) + self * 0x28 + 4);
}
DECOMP_PORT(002E66D8, 0)

// NicknameCount
static void decomp_002E66F8(void) {
    return ret(i32(0x4AE4E8));
}
DECOMP_PORT(002E66F8, 0)

// NickNamesEnd
static void decomp_002E6708(void) {
    Frame frame(0x20);
    int32_t v6 = call(f_0012DC30, 0x2E6720, i32(0x3D93F8));
    i32(0x3D93F8) = 0;
    return ret(v6);
}
DECOMP_PORT(002E6708, kDiffNoResult)

// EveContestIndex
static void decomp_002E6738(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v7;
    int32_t i;
    int32_t j;
    int32_t v15;
    int32_t v19;
    int32_t v22;
    int32_t v24;
    int32_t v33;
    int32_t v39;
    int32_t v43;
    int32_t v56;
    v7 = -1;
    i = 0;
    j = 0;
    v15 = call(f_00120C80, 0x2E6770);
    v19 = call(f_00125388, 0x2E6778, v15);
    v22 = i32(v19 + 4);
    v24 = call(f_00125558, 0x2E6784, v22);
    if (i32(v24 + 0x70) > 0) {
        for (;;) {
            v33 = call(f_001252F0, 0x2E67A4, v22, j);
            if (i32(v33 + 8) != 0x8000217) {
                v39 = i32(v24 + 0x70);
            } else {
                if (i != self) {
                    ++i;
                } else {
                    v7 = j;
                }
                v39 = i32(v24 + 0x70);
            }
            ++j;
            if (j >= v39) break;
            v43 = v7;
            if (v7 != -1) goto L2E67EC;
        }
    }
    v43 = v7;
L2E67EC:
    call(f_00120BE8, 0x2E67F4, v43);
    call(f_002E2BE0, 0x2E67FC);
    i32(0x3D9408) = self;
    i32(0x3D940C) = call(f_002E6B38, 0x2E6808, self);
    i32(0x3D9410) = 0;
    v56 = call(f_002E6B80, 0x2E6818, self);
    i32(0x3D9418) = v56;
    return ret(v56);
}
DECOMP_PORT(002E6738, kDiffNoResult)

// GateRaceFinish
static void decomp_002E6848(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    if (i32(0x3D9410) != 0 && i32(0x3D940C) >= i32(0x3D9414)) {
        call(f_002E1D60, 0x2E688C, i32(0x3D9418));
        call(f_002E0C08, 0x2E6894, self);
    } else {
        call(f_002E1D48, 0x2E68A4, i32(0x3D9418));
    }
    i32(0x3D9408) = 3;
    return tail(frame, f_002E2BD0);
}
DECOMP_PORT(002E6848, kDiffNoResult)

// GateRaceRead
static void decomp_002E68C0(void) {
    Frame frame(0xA0);
    int32_t v6 = i32(0x3D9400);
    i32(v6 + 0x234) = 0;
    i32(v6 + 0x230) = 0;
    int32_t v16 = call(f_00134DD0, 0x2E6908, 0x41F8C0 /* "time_challenge.val" */);
    int32_t i = 0;
    int32_t v29 = call_at(i32(i32(v16) + 0xC), 0x2E6924, v16, 0);
    if (v29 != 0) {
        int32_t v32 = i32(v29);
        for (;;) {
            int32_t v38 = call_at(i32(v32 + 0x1C), 0x2E694C, v29, 0x41F8D8 /* "gate" */);
            if ((uint32_t)(v38 - 1) >= (uint32_t)2) call(f_00331DF0, 0x2E6974, 0x41F8E0 /* "GateRace: Invalid gate race specified %d (try 1-%d (inclusiv" */, v38, 2);
            int32_t v52 = i32(0x3D9400);
            int32_t v56 = v38 * 4 - 4;
            ++i;
            int32_t v66 = v38 * 0x118 + v52 + i32(v52 + v56 + 0x230) * 8 - 0x118;
            int32_t v67 = call_at(i32(i32(v29) + 0x1C), 0x2E69B0, v29, 0x41F920 /* "bet" */);
            int32_t v70 = i32(v29);
            i32(v66) = v67;
            Num r77 = call_f_at(i32(v70 + 0x24), 0x2E69C8, v29, 0x41F928 /* "seconds" */);
            int32_t v84 = i32(0x3D9400);
            int32_t v85 = i32(i32(v16) + 0xC);
            f32(v66 + 4) = bits(to_int(r77 * 1000.0f));
            int32_t v88 = v84 + v56 + 0x230;
            i32(v88) = i32(v88) + 1;
            v29 = call_at(v85, 0x2E6A08, v16, i, v88);
            if (v29 == 0) break;
            v32 = i32(v29);
        }
    }
    return tail(frame, f_00134D60, v16);
}
DECOMP_PORT(002E68C0, kDiffNoResult)

// EffectsCareerStaticInit3
static void decomp_002E6A48(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2E6A5C, 0x4AE4F0));
}
DECOMP_PORT(002E6A48, 0)

// GateRaceCancel
static void decomp_002E6A68(void) {
    i32(0x3D9410) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(002E6A68, 0)

// GateRaceResult
static void decomp_002E6A78(void) {
    const int32_t self = arg(0);
    int32_t v1 = 0;
    int32_t v4 = i32(0x3D9410);
    i32(self) = i32(0x3D9418);
    if (v4 != 0) v1 = i32(0x3D9414) < i32(0x3D940C);
    return ret(v1);
}
DECOMP_PORT(002E6A78, 0)

// GateRaceSetTime
static void decomp_002E6AA8(void) {
    const int32_t self = arg(0);
    i32(0x3D9410) = 1;
    i32(0x3D9414) = self;
    return ret(0x3D9408);
}
DECOMP_PORT(002E6AA8, kDiffNoResult)

// GateRaceTime
static void decomp_002E6AC0(void) {
    return ret(i32(0x3D940C));
}
DECOMP_PORT(002E6AC0, 0)

// GateRaceIsRunning
static void decomp_002E6AD0(void) {
    return ret(i32(0x3D9408) == 1);
}
DECOMP_PORT(002E6AD0, 0)

// GateRaceIsWaiting
static void decomp_002E6AE8(void) {
    return ret(i32(0x3D9408) == 0);
}
DECOMP_PORT(002E6AE8, 0)

// GateRaceIsDone
static void decomp_002E6AF8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_002E0BF0, 0x2E6B0C, self);
    return ret(v6 >= i32(i32(0x3D9400) + self * 4 + 0x230));
}
DECOMP_PORT(002E6AF8, 0)

// GateRaceBet
static void decomp_002E6B38(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_002E6C58, 0x2E6B4C, self);
    return ret(i32(i32(0x3D9400) + (v6 * 8 + self * 0x118) + 4));
}
DECOMP_PORT(002E6B38, 0)

// GateRaceSeconds
static void decomp_002E6B80(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_002E6C58, 0x2E6B94, self);
    return ret(i32(i32(0x3D9400) + (v6 * 8 + self * 0x118)));
}
DECOMP_PORT(002E6B80, 0)

// GateRaceEnd
static void decomp_002E6BC8(void) {
    Frame frame(0x20);
    i32(0x3D9408) = 3;
    i32(0x3D9410) = 0;
    int32_t v9 = call(f_0012DC30, 0x2E6BF4, i32(0x3D9400));
    i32(0x3D9400) = 0;
    return ret(v9);
}
DECOMP_PORT(002E6BC8, kDiffNoResult)

// GateRaceBegin
static void decomp_002E6C08(void) {
    Frame frame(0x20);
    i32(0x3D9400) = call(f_0012E870, 0x2E6C28, 0x238, 0x41F8B0 /* "GateRaceInfo" */);
    call(f_002E68C0, 0x2E6C30);
    i32(0x3D9408) = 3;
    i32(0x3D9410) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(002E6C08, kDiffNoResult)

// GateRaceLevel
static void decomp_002E6C58(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_002E0BF0, 0x2E6C68, self));
}
DECOMP_PORT(002E6C58, 0)

// RankFill
static void decomp_002E6D08(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v64;
    int32_t v70;
    int32_t v79;
    int32_t k;
    int32_t v19;
    int32_t i;
    int32_t v85;
    int32_t v88;
    int32_t j;
    int32_t v47;
    int32_t v52;
    int32_t v53;
    int32_t v54;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    i32(frame.sp) = call(f_002E0F10, 0x2E6D40);
    if (b != 0) {
        v19 = -1;
        i = 0;
        for (;;) {
            if (i >= call(f_002E0E78, 0x2E6D74)) {
                if (v19 != -1) {
                    call(f_002E0E88, 0x2E6DA0, v19);
                    break;
                }
                call(f_00331E48, 0x2E6D90, 0x41F930 /* "rank: No valid slot? Tell chris unless you were cheating" */);
                break;
            }
            v19 = self == call(f_002E0E60, 0x2E6D60, i) ? i : v19;
            ++i;
        }
    }
    j = 0;
    v47 = 0;
    if (call(f_002E0E78, 0x2E6DA8) < 4) {
        v52 = 4 - call(f_002E0E78, 0x2E6DBC);
        v53 = 0;
        if (v52 > 0) {
            v54 = 0x2710;
            for (;;) {
                v55 = -1;
                v56 = 0;
                v57 = v53 + 1;
                for (;;) {
                    if (v56 >= call(f_002E5238, 0x2E6E70)) {
                        v64 = v55;
                        if (v55 != -1) {
                            ++j;
                            call(f_002E0EE8, 0x2E6E8C, v64);
                        }
                        v53 = v57;
                        v54 = 0x2710;
                        if (v53 < v52) break;
                        goto L2E6E9C;
                    }
                    v70 = call(f_002E52B8, 0x2E6DE8, v56);
                    v79 = 0;
                    if (call(f_002E5200, 0x2E6DF8, i32(frame.sp), v56) == 0) {
                        ++v56;
                    } else {
                        k = 0;
                        ++v56;
                        for (;;) {
                            if (k >= call(f_002E0E78, 0x2E6E34)) {
                                if (v79 != 0) break;
                                v85 = i32(v70 + 8);
                                if (v85 >= v54) break;
                                v55 = i32(v70);
                                v54 = v85;
                                break;
                            }
                            v88 = call(f_002E0E60, 0x2E6E18, k);
                            ++k;
                            v79 = v88 == i32(v70) ? 1 : v79;
                        }
                    }
                }
            }
        }
L2E6E9C:
        v47 = j;
    }
    return ret(v47);
}
DECOMP_PORT(002E6D08, 0)

// EffectsCareerStaticInit4
static void decomp_002E6ED0(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2E6EE4, 0x4AE4F8));
}
DECOMP_PORT(002E6ED0, 0)

// RankHasRoom
static void decomp_002E6EF0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v21;
    int32_t v4 = -1;
    int32_t i = 0;
    if (i32(self + 4) > 0) {
        for (;;) {
            int32_t v14 = i * 0x10;
            int32_t v15 = call(f_002E1710, 0x2E6F30);
            if (i32(self + v14 + 0x18) != v15) {
                v21 = i32(self + 4);
            } else {
                v4 = i32(self + v14 + 0x1C);
                v21 = i32(self + 4);
            }
            ++i;
            if (i >= v21 || v4 != -1) break;
        }
    }
    return ret(v4);
}
DECOMP_PORT(002E6EF0, 0)

// RankApplyAfterEve
static void decomp_002E6F88(void) {
    Frame frame(0xD10);
    i32(frame.sp + 0xCD0) = -1;
    int32_t v8 = call(f_002E0F30, 0x2E6FAC, frame.sp + 0xCD0, frame.sp);
    if (v8 != 0) {
        int32_t v12 = call(f_002E0F10, 0x2E6FBC);
        int32_t v18 = call(f_002E6C78, 0x2E6FCC, kKeep, frame.sp);
        call(f_002E5078, 0x2E6FD8, v12);
        v8 = call(f_002E0F20, 0x2E6FE0, v18);
    }
    return ret(v8);
}
DECOMP_PORT(002E6F88, kDiffNoResult)

// RankNothing
static void decomp_002E6FF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(002E6FF8, kDiffNoResult)
