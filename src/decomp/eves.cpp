// Eves and their contests: what is on offer, in which order, and what comes next.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00107D00(void), f_001095E0(void), f_00109870(void), f_00109D58(void), f_0010A2F8(void), f_0010AFA0(void), f_00112270(void);
void f_00112278(void), f_001123D8(void), f_001125E8(void), f_00112798(void), f_00112948(void), f_00112D10(void), f_00112D48(void);
void f_00115AD0(void), f_00116AC8(void), f_00118970(void), f_00119078(void), f_00119290(void), f_0011B8C8(void), f_0011B960(void);
void f_0011C278(void), f_0011C730(void), f_0011C7B0(void), f_0011D6D0(void), f_0011DB60(void), f_0011DBB0(void), f_0011DBC0(void);
void f_0011DBD0(void), f_0011DBE0(void), f_0011DBF0(void), f_0011DC10(void), f_0011DC30(void), f_0011DC90(void), f_0011DE40(void);
void f_0011DEE0(void), f_0011DF78(void), f_0011E860(void), f_0011E8C0(void), f_001207D8(void), f_00120838(void), f_00120930(void);
void f_00120940(void), f_00120A18(void), f_00120D10(void), f_001218C0(void), f_00122AE8(void), f_00122B70(void), f_00122B88(void);
void f_00122C98(void), f_00122D28(void), f_001232C8(void), f_001236A0(void), f_00123798(void), f_00123890(void), f_001244A8(void);
void f_00124870(void), f_001248E0(void), f_00124E08(void), f_00125298(void), f_001252F0(void), f_00125388(void), f_00125558(void);
void f_001256D8(void), f_001257C0(void), f_00126248(void), f_00126520(void), f_00126570(void), f_00126D80(void), f_00127890(void);
void f_00127970(void), f_00127C00(void), f_00127CB0(void), f_00127DE8(void), f_00128090(void), f_00128550(void), f_001285D8(void);
void f_00128680(void), f_001287A8(void), f_00128860(void), f_00129F50(void), f_00129F88(void), f_0012A270(void), f_0012A2D8(void);
void f_0012A560(void), f_0012AEF0(void), f_0012DC30(void), f_0012E870(void), f_0012F2A8(void), f_0012F470(void), f_001326F8(void);
void f_00134D60(void), f_00134DD0(void), f_00137750(void), f_0013D460(void), f_00164050(void), f_00164318(void), f_00173878(void);
void f_001740D0(void), f_001740E0(void), f_001740E8(void), f_00175AF0(void), f_001D4DC8(void), f_002009B0(void), f_00201728(void);
void f_00201E58(void), f_00203B78(void), f_002040E0(void), f_00204148(void), f_00204200(void), f_00210F98(void), f_002112B8(void);
void f_002112E8(void), f_00211398(void), f_00211420(void), f_002114B0(void), f_00212EE8(void), f_00212F08(void), f_00212F10(void);
void f_00213260(void), f_0029C778(void), f_0029C968(void), f_0029CA40(void), f_0029DC50(void), f_0029DD80(void), f_002DD4F8(void);
void f_002DD5B8(void), f_002DD718(void), f_002DE250(void), f_002E1560(void), f_002E1BB0(void), f_002E2318(void), f_002E23A8(void);
void f_002E2D28(void), f_002E2EC8(void), f_002E2EF0(void), f_002E2F18(void), f_002E4280(void), f_002E5118(void), f_00331DF0(void);
void f_00331E48(void), f_00337718(void), f_0034D840(void), f_0034E530(void), f_0034FAF0(void), f_0036A330(void), f_0039BC30(void);
void f_0039BD40(void), f_003A5FD0(void), f_003A6130(void), f_003A7068(void), f_003A72D8(void), f_003A74B8(void), f_003A79D8(void);
}

using namespace decomp_lang;

constexpr int32_t kTrackerDrivers = 30;  // room for drivers in a tracker; the Eve's id stands behind them
// Who drives what in an Eve; it grew with the grid (src/battle_layout.h).
static void copy_davmap(int32_t to, int32_t from) {
    for (int32_t at = 0; at < static_cast<int32_t>(battle_layout::kDavmapSize); at += 4) i32(to + at) = i32(from + at);
}

// EventSetupSelectInitial
static void decomp_0011F9E8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v32;
    int32_t i;
    int32_t v51;
    int32_t v62;
    int32_t v72;
    int32_t j;
    int32_t v80;
    int32_t v91;
    int32_t v95;
    int32_t v99;
    int32_t v100;
    int32_t v103;
    int32_t v106;
    int32_t v110;
    int32_t v114;
    int32_t k;
    int32_t v118;
    int32_t m;
    int32_t v132;
    int32_t v143;
    int32_t v147;
    int32_t v151;
    int32_t v152;
    int32_t v155;
    int32_t v158;
    int32_t v162;
    int32_t v166;
    int32_t n;
    int32_t v170;
    int32_t v186;
    int32_t v187;
    int32_t v198;
    int32_t v202;
    int32_t v206;
    int32_t v207;
    int32_t v210;
    int32_t v213;
    int32_t v217;
    int32_t v221;
    int32_t v222;
    int32_t v225;
    int32_t v232;
    i32(0x3C4BE4) = 1;
    i32(0x4394F0) = c;
    call(f_00120A18, 0x11FA34);
    v32 = b + 0x448;
    copy_davmap(0xA0000, b);
    i = 0;
    call(f_00120930, 0x11FB34);
    v51 = i32(setup_fix(self + 0x9CC));
    i32(0x4394F4) = i32(setup_fix(self + 0x9B0));
    i32(0x4394F8) = v51;
    call(f_00112270, 0x11FB4C, self);
    call(f_00112798, 0x11FB58, v32, i32(b + 0x444));
    if (i32(b + 0x444) > 0) {
        v62 = i * 4;
        for (;;) {
            ++i;
            i32(v62 + 0xBA000) = call(f_001123D8, 0x11FB78, i32(v32 + v62));
            v62 = i * 4;
            if (i >= i32(b + 0x444)) break;
        }
    }
    v72 = i32(0x4394F0);
    if (v72 != 0) {
        if (v72 != 1) {
            if (v72 != 2) {
                v232 = i32(b + 0x444);
                goto L11FE98;
            }
            v186 = 0;
            v187 = call(f_0012E870, 0x11FDB4, 0x2824, 0x3EEAF8 /* "UncaringEveResultsTracker" */);
            i32(v187) = 0x3EEC40;
            call(f_00122AE8, 0x11FDCC, v187);
            v198 = call(f_00125388, 0x11FDD4, i32(setup_fix(self + 0x9D0)));
            v202 = call(f_00125558, 0x11FDDC, i32(v198 + 4));
            v206 = i32(setup_fix(self + 0x9AC));
            i32(v187 + 0x1898) = i32(v202);
            v207 = i32(v202 + 0x70);
            i32(v187 + 0x1794) = v206;
            i32(v187 + 0xC) = v207;
            if (v207 <= 0) {
                v221 = i32(b);
            } else {
                v210 = i32(v187 + 0x1898);
                for (;;) {
                    v213 = call(f_001252F0, 0x11FE10, v210, v186);
                    v217 = v186 * 4;
                    ++v186;
                    i32(v187 + v217 + 0x1798) = i32(v213);
                    if (v186 >= i32(v187 + 0xC)) {
                        v221 = i32(b);
                        break;
                    }
                    v210 = i32(v187 + 0x1898);
                }
            }
            v222 = 0;
            v221 = at_most(v221, kTrackerDrivers);
            i32(v187 + 0x181C) = v221;
            if (v221 > 0) {
                v225 = v222 * 4;
                for (;;) {
                    ++v222;
                    i32(v187 + v225 + 0x1820) = i32(b + v225 + 4);
                    v225 = v222 * 4;
                    if (v222 >= i32(v187 + 0x181C)) break;
                }
            }
            i32(0x3C4BF8) = v187;
            i32(v187) = 0x3EEB50;
            i32(v187 + 4) = 0;
        } else {
            m = 0;
            v132 = call(f_0012E870, 0x11FCA8, 0x28A4, 0x3EEAD8 /* "UnorderedEveResultsTracker" */);
            i32(v132) = 0x3EEC40;
            call(f_00122AE8, 0x11FCC0, v132);
            v143 = call(f_00125388, 0x11FCC8, i32(setup_fix(self + 0x9D0)));
            v147 = call(f_00125558, 0x11FCD0, i32(v143 + 4));
            v151 = i32(setup_fix(self + 0x9AC));
            i32(v132 + 0x1898) = i32(v147);
            v152 = i32(v147 + 0x70);
            i32(v132 + 0x1794) = v151;
            i32(v132 + 0xC) = v152;
            if (v152 <= 0) {
                v166 = i32(b);
            } else {
                v155 = i32(v132 + 0x1898);
                for (;;) {
                    v158 = call(f_001252F0, 0x11FD00, v155, m);
                    v162 = m * 4;
                    ++m;
                    i32(v132 + v162 + 0x1798) = i32(v158);
                    if (m >= i32(v132 + 0xC)) {
                        v166 = i32(b);
                        break;
                    }
                    v155 = i32(v132 + 0x1898);
                }
            }
            n = 0;
            v166 = at_most(v166, kTrackerDrivers);
            i32(v132 + 0x181C) = v166;
            if (v166 > 0) {
                v170 = n * 4;
                for (;;) {
                    ++n;
                    i32(v132 + v170 + 0x1820) = i32(b + v170 + 4);
                    v170 = n * 4;
                    if (n >= i32(v132 + 0x181C)) break;
                }
            }
            i32(v132 + 0x28A0) = d;
            i32(v132) = 0x3EEBC8;
            call(f_001218C0, 0x11FD88, v132);
            i32(0x3C4BF8) = v132;
        }
    } else {
        j = 0;
        v80 = call(f_0012E870, 0x11FBBC, 0x2820, 0x3EEAC0 /* "EveResultsTracker" */);
        i32(v80) = 0x3EEC40;
        call(f_00122AE8, 0x11FBD4, v80);
        v91 = call(f_00125388, 0x11FBDC, i32(setup_fix(self + 0x9D0)));
        v95 = call(f_00125558, 0x11FBE4, i32(v91 + 4));
        v99 = i32(setup_fix(self + 0x9AC));
        i32(v80 + 0x1898) = i32(v95);
        v100 = i32(v95 + 0x70);
        i32(v80 + 0x1794) = v99;
        i32(v80 + 0xC) = v100;
        if (v72 < v100) {
            v103 = i32(v80 + 0x1898);
            for (;;) {
                v106 = call(f_001252F0, 0x11FC18, v103, j);
                v110 = j * 4;
                ++j;
                i32(v80 + v110 + 0x1798) = i32(v106);
                if (j >= i32(v80 + 0xC)) break;
                v103 = i32(v80 + 0x1898);
            }
        }
        v114 = at_most(i32(b), kTrackerDrivers);
        k = 0;
        i32(v80 + 0x181C) = v114;
        if (v114 > 0) {
            v118 = k * 4;
            for (;;) {
                ++k;
                i32(v80 + v118 + 0x1820) = i32(b + v118 + 4);
                v118 = k * 4;
                if (k >= i32(v80 + 0x181C)) break;
            }
        }
        i32(0x3C4BF8) = v80;
    }
    v232 = i32(b + 0x444);
L11FE98:
    call(f_00212EE8, 0x11FEA0, v32, v232);
    call(f_002009B0, 0x11FEA8);
    call(f_001740E8, 0x11FEB0);
    return tail(frame, f_00120838, v32, i32(b + 0x444));
}
DECOMP_PORT(0011F9E8, kDiffNoResult)

static void decomp_0011FEE8(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (c != 0) {
        int32_t v19 = i32(0x3C4BF8);
        call_at(i32(i32(v19) + 0x6C), 0x11FF3C, v19, c, c);
    }
    call(f_001740E0, 0x11FF50);
    call(f_00201E58, 0x11FF58);
    call(f_00204148, 0x11FF60);
    int32_t v35 = i32(0x3C4BF8);
    if (v35 != 0) {
        call_at(i32(i32(v35) + 8), 0x11FF7C, v35, 3);
        i32(0x3C4BF8) = 0;
    }
    const int32_t v52 = b + 0x448;
    i32(setup_fix(self + 0x9B0)) = i32(0x4394F4);
    copy_davmap(b, 0xA0000);
    int32_t i = 0;
    if (i32(b + 0x444) > 0) {
        int32_t v71 = i * 4;
        for (;;) {
            ++i;
            call(f_00112278, 0x1200B4, i32(v71 + 0xBA000));
            v71 = i * 4;
            if (i >= i32(b + 0x444)) break;
        }
    }
    call(f_00212F08, 0x1200CC);
    call(f_001125E8, 0x1200D8, v52, i32(b + 0x444));
    int32_t v89 = call(f_00112948, 0x1200E0, self);
    i32(0x3C4BEC) = 0;
    i32(0x4394FC) = 0;
    i32(0x3C4BE8) = 0;
    i32(0x4394F4) = 0;
    i32(0x3C4BE4) = 0;
    return ret(v89);
}
DECOMP_PORT(0011FEE8, kDiffNoResult)

static void decomp_00120128(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v48;
    int32_t v56;
    int32_t i;
    int32_t v59;
    int32_t j;
    int32_t v81;
    int32_t v92;
    int32_t v98;
    int32_t k;
    int32_t v110;
    int32_t v114;
    int32_t v118;
    int32_t v119;
    int32_t v122;
    int32_t v125;
    int32_t v129;
    int32_t v133;
    int32_t m;
    int32_t v137;
    int32_t v147;
    int32_t n;
    int32_t v159;
    int32_t v163;
    int32_t v167;
    int32_t v168;
    int32_t v171;
    int32_t v174;
    int32_t v178;
    int32_t v182;
    int32_t v183;
    int32_t v186;
    int32_t v198;
    call(f_00201E58, 0x120164);
    i32(setup_fix(self + 0x9B0)) = i32(0x4394F4);
    copy_davmap(b, 0xA0000);
    call(f_00212F08, 0x120274);
    v48 = i32(0x3C4BF8);
    if (v48 == 0) {
        v56 = i32(b + 0x444);
    } else {
        call_at(i32(i32(v48) + 8), 0x120290, v48, 3);
        i32(0x3C4BF8) = 0;
        v56 = i32(b + 0x444);
    }
    i = 0;
    if (v56 > 0) {
        v59 = i * 4;
        for (;;) {
            ++i;
            call(f_00112278, 0x1202BC, i32(v59 + 0xBA000));
            v59 = i * 4;
            if (i >= i32(b + 0x444)) break;
        }
    }
    j = 0;
    call(f_001125E8, 0x1202DC, b + 0x448, i32(b + 0x444));
    call(f_00112798, 0x1202E8, c + 0x448, i32(c + 0x444));
    if (i32(c + 0x444) > 0) {
        v81 = j * 4;
        for (;;) {
            ++j;
            i32(v81 + 0xBA000) = call(f_001123D8, 0x120308, i32(c + 0x448 + v81));
            v81 = j * 4;
            if (j >= i32(c + 0x444)) break;
        }
    }
    v92 = i32(0x4394F0);
    if (v92 != 0) {
        if (v92 != 1) {
            v198 = i32(c + 0x444);
            goto L120524;
        }
        v147 = call(f_0012E870, 0x120430, 0x28A4, 0x3EEAD8 /* "UnorderedEveResultsTracker" */);
        n = 0;
        i32(v147) = 0x3EEC40;
        call(f_00122AE8, 0x12044C, v147);
        v159 = call(f_00125388, 0x120454, i32(setup_fix(self + 0x9D0)));
        v163 = call(f_00125558, 0x12045C, i32(v159 + 4));
        v167 = i32(setup_fix(self + 0x9AC));
        i32(v147 + 0x1898) = i32(v163);
        v168 = i32(v163 + 0x70);
        i32(v147 + 0x1794) = v167;
        i32(v147 + 0xC) = v168;
        if (v168 <= 0) {
            v182 = i32(c);
        } else {
            v171 = i32(v147 + 0x1898);
            for (;;) {
                v174 = call(f_001252F0, 0x120490, v171, n);
                v178 = n * 4;
                ++n;
                i32(v147 + v178 + 0x1798) = i32(v174);
                if (n >= i32(v147 + 0xC)) {
                    v182 = i32(c);
                    break;
                }
                v171 = i32(v147 + 0x1898);
            }
        }
        v183 = 0;
        v182 = at_most(v182, kTrackerDrivers);
        i32(v147 + 0x181C) = v182;
        if (v182 > 0) {
            v186 = v183 * 4;
            for (;;) {
                ++v183;
                i32(v147 + v186 + 0x1820) = i32(c + v186 + 4);
                v186 = v183 * 4;
                if (v183 >= i32(v147 + 0x181C)) break;
            }
        }
        i32(v147 + 0x28A0) = 1;
        i32(v147) = 0x3EEBC8;
        call(f_001218C0, 0x12051C, v147);
        i32(0x3C4BF8) = v147;
    } else {
        v98 = call(f_0012E870, 0x120348, 0x2820, 0x3EEAC0 /* "EveResultsTracker" */);
        k = 0;
        i32(v98) = 0x3EEC40;
        call(f_00122AE8, 0x120364, v98);
        v110 = call(f_00125388, 0x12036C, i32(setup_fix(self + 0x9D0)));
        v114 = call(f_00125558, 0x120374, i32(v110 + 4));
        v118 = i32(setup_fix(self + 0x9AC));
        i32(v98 + 0x1898) = i32(v114);
        v119 = i32(v114 + 0x70);
        i32(v98 + 0x1794) = v118;
        i32(v98 + 0xC) = v119;
        if (v92 < v119) {
            v122 = i32(v98 + 0x1898);
            for (;;) {
                v125 = call(f_001252F0, 0x1203A8, v122, k);
                v129 = k * 4;
                ++k;
                i32(v98 + v129 + 0x1798) = i32(v125);
                if (k >= i32(v98 + 0xC)) break;
                v122 = i32(v98 + 0x1898);
            }
        }
        v133 = i32(c);
        m = 0;
        v133 = at_most(v133, kTrackerDrivers);
        i32(v98 + 0x181C) = v133;
        if (v133 > 0) {
            v137 = m * 4;
            for (;;) {
                ++m;
                i32(v98 + v137 + 0x1820) = i32(c + v137 + 4);
                v137 = m * 4;
                if (m >= i32(v98 + 0x181C)) break;
            }
        }
        i32(0x3C4BF8) = v98;
    }
    v198 = i32(c + 0x444);
L120524:
    call(f_00212EE8, 0x12052C, c + 0x448, v198);
    call(f_002009B0, 0x120534);
    call(f_00120838, 0x120540, c + 0x448, i32(c + 0x444));
    copy_davmap(0xA0000, c);
    return tail(frame, f_00120A18);
}
DECOMP_PORT(00120128, 0)

static void decomp_00120650(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (i32(0x4394F0) != 3) {
        int32_t v15 = i32(0x3C4BF8);
        call_at(i32(i32(v15) + 0xC), 0x120698, v15, b);
        call(f_001207D8, 0x1206A0);
        int32_t v25 = i32(0x3C4BF8);
        int32_t v29 = call_at(i32(i32(v25) + 0x40), 0x1206B4, v25);
        int32_t v32 = i32(0x3C4BF8);
        int32_t v41 = 0;
        if (call_at(i32(i32(v32) + 0x60), 0x1206CC, v32) != 0) {
            int32_t v42 = i32(0x3C4BF8);
            v41 = call_at(i32(i32(v42) + 0x58), 0x1206E8, v42);
        }
        call(f_0012AEF0, 0x120708, b, v29, 0xA0000, v41);
        call(f_00120940, 0x120718, self, v29, i32(b));
    }
    return tail(frame, f_00112D48, self, b);
}
DECOMP_PORT_INSIDE(00120650, kDiffNoResult)

static void decomp_00120740(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (i32(self) == 0) return tail(frame, f_00331E48, 0x3EEB18 /* "Heatman: Warning: empty results.  No contest recorded" */, b, c, c, self, b);
    int32_t v20 = 0x3C0000;
    if (i32(0x4394F0) != 3) {
        int32_t v22 = i32(v20 + 0x4BF8);
        v20 = call_at(i32(i32(v22) + 0x1C), 0x12079C, v22, self, b, c, self, b);
    }
    return ret(v20);
}
DECOMP_PORT(00120740, kDiffNoResult)

static void decomp_001207A8(void) {
    Frame frame(0x10);
    call(f_00120A18, 0x1207B8);
    call(f_00212F10, 0x1207C0);
    return tail(frame, f_00120838, 0xA0448, i32(0xA0444));
}
DECOMP_PORT(001207A8, kDiffNoResult)

static void decomp_001207D8(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_002DE250, 0x1207E8);
    if (v3 == 0) return ret(v3);
    call(f_002E23A8, 0x1207F8);
    int32_t v10 = call(f_002E2EC8, 0x120800);
    return tail(frame, f_002E2318, v10);
}
DECOMP_PORT(001207D8, kDiffNoResult)

static void decomp_00120818(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x12082C, 0x4394E8));
}
DECOMP_PORT(00120818, 0)

static void decomp_00120838(void) {
    Frame frame(0x330);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v14 = call(f_002DE250, 0x120868);
    if (v14 != 0) {
        int32_t v18 = 0;
        if (b > 0) {
            int32_t v20 = -1;
            for (;;) {
                int32_t i = 0;
                int32_t v22 = v18 + 1;
                for (;;) {
                    if (i >= call(f_002E1BB0, 0x1208BC)) {
                        int32_t v27 = v20;
                        if (v20 != -1) {
                            call(f_002E1560, 0x1208D8, v27, frame.sp);
                            int32_t v35 = call(f_002DD718, 0x1208E8, i32(v18 * 4 + self));
                            call(f_002DD4F8, 0x1208F4, v35, frame.sp);
                        }
                        v18 = v22;
                        v14 = v18 < b;
                        v20 = -1;
                        if (v14 != 0) break;
                        return ret(v14);
                    }
                    int32_t v45 = call(f_002E4280, 0x120898, i);
                    v20 = i32(v45 + 4) == i32(v18 * 4 + self) ? i : v20;
                    ++i;
                }
            }
        }
    }
    return ret(v14);
}
DECOMP_PORT(00120838, kDiffNoResult)

static void decomp_00120930(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(00120930, kDiffNoResult)

static void decomp_00120940(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v42;
    int32_t v14 = call(f_00125388, 0x12096C, b);
    i32(setup_fix(self + 0x9D0)) = b;
    int32_t v19 = call(f_00125558, 0x12097C, i32(v14 + 4));
    i32(setup_fix(self + 0x99C)) = call(f_00125298, 0x120984, Num(f32(v19 + 0x78)));
    int32_t v28 = i32(0x4394F8);
    i32(setup_fix(self + 0x9A4)) = i32(v14 + 8);
    if (v28 == 0) v28 = i32(v14 + 0x14);
    i32(setup_fix(self + 0x9CC)) = v28;
    int32_t v33 = 2;
    if ((i32(v14 + 8) & 0x800000) == 0) v33 = 1;
    i32(setup_fix(self + 0x994)) = v33;
    int32_t v36 = call(f_0010A2F8, 0x1209CC, i32(setup_fix(self + 0x9AC)), b);
    int32_t v40 = i32(setup_fix(self + 0x9A4));
    i32(setup_fix(self + 0x9B0)) = v36;
    if (v40 != 0x82118) {
        v42 = 0x4214;
        if (v40 != 0x4214) return ret(v42);
        v42 = i32(v14 + 0xC);
    } else {
        v42 = c - 1;
    }
    i32(setup_fix(self + 0x9B0)) = v42;
    return ret(v42);
}
DECOMP_PORT(00120940, kDiffNoResult)

static void decomp_00120A18(void) {
    Frame frame(0x10);
    i32(0x3C4BE8) = 0;
    i32(0x3C4BEC) = 0;
    i32(0x3C4BF0) = 0;
    i32(0x4394FC) = 0;
    call(f_00204200, 0x120A44);
    call(f_001740E8, 0x120A4C);
    int32_t v13 = 0x3C0000;
    int32_t v14 = i32(0x3C4BF8);
    if (v14 != 0) v13 = call_at(i32(i32(v14) + 0x10), 0x120A6C, v14);
    return ret(v13);
}
DECOMP_PORT(00120A18, 0)

static void decomp_00120A78(void) {
    return ret(0);
}
DECOMP_PORT(00120A78, 0)

static void decomp_00120A80(void) {
    Frame frame(0x10);
    int32_t v11;
    if (i32(0x4394F0) == 3) {
        v11 = 0;
    } else {
        int32_t v7 = i32(0x3C4BF8);
        v11 = call_at(i32(i32(v7) + 0x5C), 0x120AB0, v7);
    }
    return ret(v11);
}
DECOMP_PORT(00120A80, 0)

static void decomp_00120AC8(void) {
    Frame frame(0x10);
    int32_t v11;
    if (i32(0x4394F0) == 3) {
        v11 = 0;
    } else {
        int32_t v7 = i32(0x3C4BF8);
        v11 = call_at(i32(i32(v7) + 0x54), 0x120AF8, v7);
    }
    return ret(v11);
}
DECOMP_PORT(00120AC8, 0)

static void decomp_00120B10(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v6 = i32(0x3C4BF8);
    return ret(call_at(i32(i32(v6) + 0x50), 0x120B34, v6, self));
}
DECOMP_PORT(00120B10, kDiffNoResult)

static void decomp_00120B40(void) {
    Frame frame(0x10);
    int32_t v11;
    if (i32(0x4394F0) == 3) {
        v11 = 0;
    } else {
        int32_t v7 = i32(0x3C4BF8);
        v11 = call_at(i32(i32(v7) + 0x4C), 0x120B70, v7);
    }
    return ret(v11);
}
DECOMP_PORT(00120B40, 0)

static void decomp_00120B88(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v6 = i32(0x3C4BF8);
    return ret(call_at(i32(i32(v6) + 0x28), 0x120BAC, v6, self));
}
DECOMP_PORT(00120B88, kDiffNoResult)

static void decomp_00120BB8(void) {
    Frame frame(0x10);
    int32_t v4 = i32(0x3C4BF8);
    return ret(call_at(i32(i32(v4) + 0x18), 0x120BD8, v4));
}
DECOMP_PORT(00120BB8, 0)

static void decomp_00120C28(void) {
    if (i32(0x3C4BE4) != 0) return ret(i32(0x4394F0) != 3);
    return ret(0);
}
DECOMP_PORT(00120C28, 0)

static void decomp_00120C50(void) {
    Frame frame(0x10);
    int32_t v4 = i32(0x3C4BF8);
    return ret(call_at(i32(i32(v4) + 0x44), 0x120C70, v4));
}
DECOMP_PORT(00120C50, 0)

static void decomp_00120C80(void) {
    Frame frame(0x10);
    int32_t v4 = i32(0x3C4BF8);
    return ret(call_at(i32(i32(v4) + 0x40), 0x120CA0, v4));
}
DECOMP_PORT(00120C80, 0)

static void decomp_00120CB0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v6 = i32(0x3C4BF8);
    return ret(call_at(i32(i32(v6) + 0x3C), 0x120CD4, v6, self));
}
DECOMP_PORT(00120CB0, kDiffNoResult)

static void decomp_00120CE0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v6 = i32(0x3C4BF8);
    return ret(call_at(i32(i32(v6) + 0x38), 0x120D04, v6, self));
}
DECOMP_PORT(00120CE0, 0)

static void decomp_00120D10(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v6 = i32(0x3C4BF8);
    return ret(call_at(i32(i32(v6) + 0x68), 0x120D34, v6, self));
}
DECOMP_PORT(00120D10, kDiffNoResult)

static void decomp_00120D40(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v5 = i32(0x3C4BF8);
    return ret(call_at(i32(i32(v5) + 0x64), 0x120D6C, v5, self, b));
}
DECOMP_PORT(00120D40, kDiffNoResult)

static void decomp_00120D78(void) {
    Frame frame(0x10);
    int32_t v4 = i32(0x3C4BF8);
    return ret(call_at(i32(i32(v4) + 0x34), 0x120D98, v4));
}
DECOMP_PORT(00120D78, 0)

static void decomp_00120DA8(void) {
    Frame frame(0x10);
    int32_t v4 = i32(0x3C4BF8);
    return ret(call_at(i32(i32(v4) + 0x30), 0x120DC8, v4));
}
DECOMP_PORT(00120DA8, 0)

static void decomp_00120DD8(void) {
    Frame frame(0x10);
    int32_t v4 = i32(0x3C4BF8);
    return ret(call_at(i32(i32(v4) + 0x70), 0x120DF8, v4));
}
DECOMP_PORT(00120DD8, 0)

static void decomp_00120E08(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v0 = 0x3C0000;
    if (i32(0x3C4BE4) != 0) {
        v0 = i32(0x4394FC);
        if (v0 == 0) {
            if ((uint32_t)i32(0x4394F0) < (uint32_t)2) {
                int32_t v17 = i32(0x3C4BF8);
                call_at(i32(i32(v17) + 0x24), 0x120E60, v17, self, b);
            }
            v0 = 1;
            i32(0x4394FC) = 1;
        }
    }
    return ret(v0);
}
DECOMP_PORT(00120E08, kDiffNoResult)

static void decomp_00120E78(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v5 = i32(0x3C4BF8);
    int32_t v12 = i32(v5);
    return ret(call_at(i32(v12 + 0x20), 0x120EA8, v5, self, b, c, v12, b));
}
DECOMP_PORT(00120E78, kDiffNoResult)

static void decomp_00120EB8(void) {
    const int32_t self = arg(0);
    if (i32(0x3C4BEC) == 0) return ret(0);
    i32(0x3C4BEC) = 0;
    i32(self) = 2;
    return ret(1);
}
DECOMP_PORT(00120EB8, 0)

static void decomp_00120EE0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v14;
    if (i32(0x3C4BE8) == 0) {
        v14 = 0;
    } else {
        call(f_003A5FD0, 0x120F08, self, 0, 4);
        v14 = 1;
        i32(self) = 1;
    }
    return ret(v14);
}
DECOMP_PORT(00120EE0, 0)

static void decomp_00120F30(void) {
    i32(0x3C4BE8) = 0;
    i32(0x3C4BEC) = 1;
    return ret(0x3C0000);
}
DECOMP_PORT(00120F30, kDiffNoResult)

static void decomp_00120F48(void) {
    i32(0x3C4BE8) = 1;
    return ret(1);
}
DECOMP_PORT(00120F48, 0)

static void decomp_00120F58(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t i = 0;
    call(f_00112D10, 0x120F6C, self);
    for (;;) {
        v12 = i < call(f_0012A270, 0x120F9C);
        int32_t v13 = i;
        if (v12 == 0) return ret(v12);
        int32_t v20 = i;
        if (call(f_00129F88, 0x120F80, v13) != 0) call(f_00129F50, 0x120F90, v20);
        ++i;
    }
}
DECOMP_PORT(00120F58, kDiffNoResult)

static void decomp_00120FF8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v6 = i32(0x3C4BF8);
    return ret(call_at(i32(i32(v6) + 0x6C), 0x12101C, v6, self));
}
DECOMP_PORT(00120FF8, kDiffNoResult)

static void decomp_00121028(void) {
    const int32_t b = arg(1);
    return tail(f_003A5FD0, b, 0, 0x1E8);
}
DECOMP_PORT(00121028, 0)

static void decomp_00121038(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_003A5FD0, 0x121068, c, 0, 0x1E8);
    int32_t v21 = i32(self + b * 4 + 0x1798);
    i32(c + 0x1E4) = v21;
    return ret(v21);
}
DECOMP_PORT(00121038, 0)

static void decomp_00121090(void) {
    Frame frame(0x10);
    int32_t v7 = 0;
    if (call(f_002E2EF0, 0x1210A0) == 0) {
        v7 = 0;
        if (call(f_002E2F18, 0x1210B0) == 0) v7 = 1;
    }
    return ret(v7);
}
DECOMP_PORT(00121090, 0)

static void decomp_001210C8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001210C8, 0)

static void decomp_001210D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 4) = b;
    return;
}
DECOMP_PORT(001210D0, 0)

static void decomp_001210D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v9;
    int32_t v8 = i32(self + 4);
    if (v8 != -1) {
        v9 = i32(self);
    } else {
        i32(self + 4) = 0;
        v8 = 0;
        v9 = i32(self);
    }
    i32(self + 0x10) = v8;
    int32_t v11 = i32(v9 + 0x48);
    i32(self + 8) = v8;
    int32_t v13 = call_at(v11, 0x12111C, self, v8);
    i32(self + 4) = -1;
    return ret(v13);
}
DECOMP_PORT(001210D8, 0)

static void decomp_00121138(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00122B70, self, b);
}
DECOMP_PORT(00121138, 0)

static void decomp_00121140(void) {
    Frame frame(0x230);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v28;
    int32_t v38;
    int32_t v46;
    call(f_003A5FD0, 0x121168, b, 0, 0xCC8);
    int32_t v15 = i32(self + 0x28A0);
    if (i32(self + 0x10) >= v15) {
        i32(b) = 1;
    } else {
        i32(self + 0x10) = v15;
        i32(b) = 0;
    }
    call(f_00120D10, 0x121194, frame.sp);
    int32_t v24 = i32(self + 0x181C);
    int32_t v25 = 0;
    i32(b + 4) = v24;
    if (v24 <= 0) {
        v28 = b + 0x1F8;
        i32(v28) = 0;
    } else {
        int32_t v26 = i32(frame.sp + 0x1E0);
        v28 = b + 0x1F8;
        int32_t v29 = v25 * 4;
        for (;;) {
            int32_t v33 = i32(self + v29 + 0x1820);
            int32_t v34 = b + v25 * 0x10 + 0x18;
            int32_t i = 0;
            int32_t v36 = 0;
            i32(v34) = v33;
            if (v26 <= 0) {
                v38 = v25 + 1;
                v46 = i32(b + 4);
            } else {
                v38 = v25 + 1;
                int32_t v39 = i * 0x10;
                for (;;) {
                    int32_t v40 = frame.sp + v39;
                    ++i;
                    if (i32(v40) == v33) {
                        int32_t v42 = i32(v40 + 0xC);
                        v36 = 1;
                        int32_t v44 = i32(v40 + 8);
                        i32(v34 + 4) = i32(v40 + 4);
                        i32(v34 + 8) = v44;
                        i32(v34 + 0xC) = v42;
                    }
                    if (i >= v26) {
                        v46 = i32(b + 4);
                        break;
                    }
                    v39 = i * 0x10;
                    if (v36 != 0) {
                        v46 = i32(b + 4);
                        break;
                    }
                }
            }
            v25 = v38;
            v29 = v25 * 4;
            if (v25 >= v46) {
                i32(v28) = 0;
                break;
            }
        }
    }
    i32(v28 + 0x81C) = 0;
    i32(v28 + 0x568) = 0;
    i32(v28 + 0x2B4) = 0;
    int32_t v49 = call(f_0012A270, 0x121268);
    if (v49 != 1) {
        i32(b + 0x14) = 0;
        i32(b + 8) = 0;
        i32(b + 0xC) = 0;
        i32(b + 0x10) = 0;
    } else {
        i32(b + 0x14) = call(f_001740D0, 0x12127C);
        i32(frame.sp + 0x1F0) = 0;
        int32_t v57 = call(f_002040E0, 0x12128C, frame.sp + 0x1F0);
        int32_t v60 = i32(frame.sp + 0x1F0);
        i32(b + 8) = v57;
        i32(b + 0xC) = v60;
        v49 = call(f_00201728, 0x1212A0, 0);
        i32(b + 0x10) = v49;
    }
    return ret(v49);
}
DECOMP_PORT(00121140, 0)

static void decomp_001213D8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_00122C98, 0x1213E8, self));
}
DECOMP_PORT(001213D8, 0)

static void decomp_001213F8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_00122D28, 0x121408, self) ^ 1);
}
DECOMP_PORT(001213F8, 0)

static void decomp_00121418(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v20;
    int32_t v10 = i32(self + i32(self + 0x10) * 4 + 0x2820);
    if (v10 != -1) {
        int32_t v12 = i32(self + 0x1818);
        int32_t v15 = call(f_00125388, 0x121454, v10);
        v20 = 0;
        if (v12 + 1 < i32(v15 + 0x18)) return ret(v20);
    }
    v20 = 1;
    return ret(v20);
}
DECOMP_PORT(00121418, 0)

static void decomp_00121480(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v8 = call(f_00125388, 0x12149C, i32(self + i32(self + 0x10) * 4 + 0x2820));
    return ret(i32(v8 + 0x18) >= 2);
}
DECOMP_PORT(00121480, 0)

static void decomp_001214B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + b * 4 + 0x2820));
}
DECOMP_PORT(001214B8, 0)

static void decomp_001214C8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x28A0));
}
DECOMP_PORT(001214C8, 0)

static void decomp_001214D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10 = 1;
    if (call(f_00122C98, 0x1214E4, self) == 0) v10 = ~i32(self + 4) != 0;
    return ret(v10);
}
DECOMP_PORT(001214D0, 0)

static void decomp_00121578(void) {
    const int32_t self = arg(0);
    int32_t v3 = i32(self + 0x10) * 4;
    i32(self + v3 + 0x2820) = -1;
    return ret(v3);
}
DECOMP_PORT(00121578, 0)

static void decomp_00121850(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 4) = b;
    return;
}
DECOMP_PORT(00121850, 0)

static void decomp_00121858(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_00122C98, 0x12186C, self);
    if (v6 == 0) {
        int32_t v10 = i32(self + 4);
        i32(self + 8) = v10;
        int32_t v15 = i32(self);
        int32_t v17 = i32(self + v10 * 4 + 0x1798);
        int32_t v19 = i32(v15 + 0x48);
        i32(self + i32(self + 0x10) * 4 + 0x2820) = v17;
        call_at(v19, 0x1218A8, self, v19, v17, v15);
        v6 = -1;
        i32(self + 4) = -1;
    }
    return ret(v6);
}
DECOMP_PORT(00121858, 0)

static void decomp_00121988(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00122B70, self, b);
}
DECOMP_PORT(00121988, 0)

static void decomp_00121990(void) {
    Frame frame(0x170);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v17;
    int32_t i;
    int32_t v30;
    int32_t v32;
    int32_t v39;
    int32_t v43;
    int32_t v56;
    int32_t v60;
    int32_t v65;
    int32_t v68;
    int32_t v69;
    int32_t v74;
    int32_t v75;
    int32_t v76;
    int32_t v77;
    int32_t v78;
    int32_t v79;
    int32_t v80;
    int32_t v83;
    int32_t v91;
    int32_t v94;
    int32_t v95;
    int32_t v96;
    int32_t v100;
    int32_t v104;
    int32_t v107;
    int32_t v126;
    int32_t v130;
    int32_t j;
    int32_t v134;
    int32_t v136;
    int32_t v137;
    int32_t v138;
    int32_t k;
    int32_t v140;
    int32_t v141;
    int32_t v142;
    int32_t v143;
    int32_t v144;
    int32_t v146;
    int32_t v147;
    int32_t v154;
    int32_t v157;
    int32_t v162;
    int32_t v165;
    int32_t v180;
    int32_t v181;
    int32_t v182;
    int32_t v183;
    int32_t v186;
    int32_t v187;
    int32_t v188;
    int32_t v189;
    int32_t v193;
    int32_t v194;
    int32_t v196;
    int32_t v198;
    int32_t v200;
    int32_t v201;
    int32_t v202;
    int32_t v204;
    int32_t v207;
    int32_t v209;
    int32_t v211;
    int32_t v212;
    int32_t v213;
    int32_t v215;
    int32_t v217;
    int32_t v218;
    int32_t v219;
    int32_t v221;
    int32_t v223;
    int32_t v224;
    int32_t v225;
    int32_t v227;
    int32_t m;
    int32_t v231;
    int32_t v233;
    int32_t v234;
    int32_t v242;
    int32_t v243;
    int32_t v244;
    i32(frame.sp + 0xA0) = b;
    v17 = i32(self + 0x1818);
    i32(frame.sp + 0xA4) = c;
    i32(frame.sp + 0xA8) = d;
    i32(frame.sp + 0xAC) = f;
    if (v17 <= 0) {
        i32(e) = 0;
    } else {
        i32(e) = i32(self + 0x189C);
        i = 0;
        i32(frame.sp + 0xB0) = i32(self + 0x1994);
        call(f_003A5FD0, 0x121A00, frame.sp, 0, 0x50);
        v30 = i32(e);
        if (v30 <= 0) {
            v68 = i32(self + 0x1818);
        } else {
            v32 = i32(frame.sp + 0xB0);
            for (;;) {
                if (v32 != 0) {
                    v43 = i * 4;
                    i32(v43 + i32(frame.sp + 0xA8)) = i16(i * 0xC + self + 0x18A2);
                } else {
                    v39 = call(f_00123798, 0x121A30, i16(i * 0xC + self + 0x18A4));
                    v43 = i * 4;
                    i32(v43 + i32(frame.sp + 0xA8)) = v39;
                }
                v56 = i * 0xC;
                v60 = v43 + i32(frame.sp + 0xA4);
                ++i;
                v65 = i32(self + v56 + 0x18A8);
                i32(v43 + i32(frame.sp + 0xA0)) = i16(self + v56 + 0x18A0);
                i32(v60) = -1;
                i32(frame.sp + v43) = v65 ^ 1;
                v30 = i32(e);
                v32 = i32(frame.sp + 0xB0);
                if (i >= v30) {
                    v68 = i32(self + 0x1818);
                    break;
                }
            }
        }
        v69 = 1;
        v17 = i32(frame.sp + 0xAC);
        if (1 < v68) {
            v74 = self + 0x18A8;
            v75 = v30;
            for (;;) {
                v76 = 0;
                if (v30 <= 0) {
                    v77 = v69 + 1;
                } else {
                    v77 = v69 + 1;
                    for (;;) {
                        v78 = 0;
                        if (v75 <= 0) {
                            ++v76;
                        } else {
                            v79 = v76 + 1;
                            v80 = v76 * 4;
                            v83 = v78 * 0xC;
                            for (;;) {
                                v91 = self + (v83 + v69 * 0xF8);
                                if (i32(v80 + i32(frame.sp + 0xA0)) != i16(v91 + 0x18A0)) {
                                    ++v78;
                                } else {
                                    v94 = i32(frame.sp + 0xA8);
                                    if (i32(frame.sp + 0xB0) != 0) {
                                        v104 = v80 + v94;
                                        i32(v104) = i32(v104) + i16(v91 + 0x18A2);
                                    } else {
                                        v95 = i16(v91 + 0x18A4);
                                        i32(frame.sp + 0xC0) = v74;
                                        v96 = call(f_00123798, 0x121B3C, v95);
                                        v100 = v80 + i32(frame.sp + 0xA8);
                                        i32(v100) = i32(v100) + v96;
                                        v74 = i32(frame.sp + 0xC0);
                                    }
                                    v107 = frame.sp + v80;
                                    if (i32(v107) == 0 && i32(v74 + (v78 * 0xC + v69 * 0xF8)) != 0) {
                                        i32(v107) = 0;
                                    } else {
                                        i32(v107) = 1;
                                    }
                                    v30 = i32(e);
                                    ++v78;
                                }
                                v83 = v78 * 0xC;
                                if (v78 >= v30) {
                                    v76 = v79;
                                    break;
                                }
                            }
                        }
                        v75 = v30;
                        if (v76 >= v30) {
                            v68 = i32(self + 0x1818);
                            break;
                        }
                    }
                }
                v69 = v77;
                v75 = v30;
                if (v69 >= v68) {
                    v17 = i32(frame.sp + 0xAC);
                    break;
                }
            }
        }
        v126 = v30;
        if (v17 != 0) {
            v17 = call(f_0013D460, 0x121C00) < 3;
            v130 = i32(frame.sp + 0xAC);
            if (v17 != 0) {
                v17 = i32(v130);
                j = 0;
                if (v17 > 0) {
                    v134 = 0;
                    for (;;) {
                        v136 = i32(self + 0x181C);
                        v137 = -1;
                        v138 = -1;
                        k = 0;
                        if (v136 > 0) {
                            v140 = i32(e);
                            v141 = 1;
                            for (;;) {
                                v142 = -1;
                                v143 = 0;
                                if (v140 > 0) {
                                    v144 = k * 4;
                                    v146 = i32(frame.sp + 0xA0);
                                    for (;;) {
                                        v147 = v143 * 4;
                                        if (i32(self + v144 + 0x1820) != i32(v147 + v146)) {
                                            ++v143;
                                        } else {
                                            v142 = v143;
                                            v141 = i32(frame.sp + v147) != 0 ? 0 : v141;
                                            ++v143;
                                        }
                                        v17 = v143 < v140;
                                        v146 = i32(frame.sp + 0xA0);
                                        if (v17 == 0) break;
                                    }
                                }
                                if (v141 != 0) {
                                    v137 = k;
                                    v138 = v142;
                                    break;
                                }
                                ++k;
                                v17 = k < v136;
                                v141 = 1;
                                if (v17 == 0) break;
                            }
                        }
                        if (v137 == -1) {
                            v30 = i32(e);
                            goto L121D64;
                        }
                        v154 = i32(frame.sp + 0xA0);
                        if (v138 < 0) {
                            v138 = i32(e);
                            i32(e) = v138 + 1;
                            v154 = i32(frame.sp + 0xA0);
                        }
                        v157 = v138 * 4;
                        i32(v157 + v154) = i32(self + v137 * 4 + 0x1820);
                        v162 = i32(frame.sp + 0xAC);
                        if (i32(frame.sp + 0xB0) != 0) {
                            i32(v157 + i32(frame.sp + 0xA8)) = i32(v162 + v134 + 0x14);
                        } else {
                            v165 = call(f_00123798, 0x121D04, i32(v130 + v134 + 0x10));
                            i32(v157 + i32(frame.sp + 0xA8)) = v165;
                        }
                        ++j;
                        i32(v157 + i32(frame.sp + 0xA4)) = -1;
                        i32(frame.sp + v157) = 1;
                        v17 = j < i32(i32(frame.sp + 0xAC));
                        v134 += 0xC;
                        if (v17 == 0) break;
                    }
                }
            }
            v30 = i32(e);
L121D64:
            v126 = v30;
        }
        v180 = 0;
        if (v30 > 0) {
            for (;;) {
                v181 = -1;
                v182 = 0;
                v183 = 0;
                if (v126 > 0) {
                    v186 = v30;
                    v187 = i32(frame.sp + 0xA8);
                    v188 = i32(frame.sp + 0xA4);
                    v189 = v30 & 3;
                    if (v30 > 0) {
                        if (v189 == 0) {
                            v201 = i32(v188);
                            goto L121EAC;
                        }
                        if (v189 < 2) {
                            v200 = i32(v188);
                            goto L121E54;
                        }
                        v193 = i32(v188);
                        if (v189 >= 3) {
                            if (v193 != v181) {
                                v187 += 4;
                            } else {
                                v194 = i32(v187);
                                if (v181 >= v194) {
                                    if (v194 != v181) {
                                        v187 += 4;
                                        goto L121DF8;
                                    }
                                    i32(frame.sp + 0x50) = 0;
                                    v183 = 1;
                                } else {
                                    v181 = v194;
                                    v183 = 1;
                                    i32(frame.sp + 0x50) = 0;
                                }
                                v187 += 4;
                            }
L121DF8:
                            v188 += 4;
                            ++v182;
                            v193 = i32(v188);
                        }
                        if (v193 != -1) {
                            v187 += 4;
                        } else {
                            v196 = i32(v187);
                            if (v181 >= v196) {
                                if (v196 != v181) {
                                    v187 += 4;
                                    goto L121E48;
                                }
                                v198 = v183 * 4;
                                ++v183;
                                i32(frame.sp + v198 + 0x50) = v182;
                            } else {
                                v181 = v196;
                                v183 = 1;
                                i32(frame.sp + 0x50) = v182;
                            }
                            v187 += 4;
                        }
L121E48:
                        v188 += 4;
                        ++v182;
                    }
                    v200 = i32(v188);
L121E54:
                    if (v200 != -1) {
                        ++v182;
                    } else {
                        v202 = i32(v187);
                        if (v181 >= v202) {
                            if (v202 != v181) {
                                ++v182;
                                goto L121E98;
                            }
                            v204 = v183 * 4;
                            ++v183;
                            i32(frame.sp + v204 + 0x50) = v182;
                        } else {
                            v181 = v202;
                            v183 = 1;
                            i32(frame.sp + 0x50) = v182;
                        }
                        ++v182;
                    }
L121E98:
                    v187 += 4;
                    v188 += 4;
                    if (v182 >= v186) goto L121FCC;
L121EA8:
                    for (;;) {
                        v201 = i32(v188);
                        break;
                    }
L121EAC:
                    if (v201 != -1) {
                        v211 = i32(v188 + 4);
                    } else {
                        v207 = i32(v187);
                        if (v181 >= v207) {
                            if (v207 != v181) {
                                v211 = i32(v188 + 4);
                                goto L121EF0;
                            }
                            v209 = v183 * 4;
                            ++v183;
                            i32(frame.sp + v209 + 0x50) = v182;
                        } else {
                            v181 = v207;
                            v183 = 1;
                            i32(frame.sp + 0x50) = v182;
                        }
                        v211 = i32(v188 + 4);
                    }
L121EF0:
                    v212 = v182 + 1;
                    if (v211 == -1) {
                        v213 = i32(v187 + 4);
                        if (v181 >= v213) {
                            if (v213 != v181) {
                                v217 = i32(v188 + 8);
                                goto L121F34;
                            }
                            v215 = v183 * 4;
                            ++v183;
                            i32(frame.sp + v215 + 0x50) = v212;
                        } else {
                            i32(frame.sp + 0x50) = v212;
                            v181 = v213;
                            v183 = 1;
                        }
                    }
                    v217 = i32(v188 + 8);
L121F34:
                    v218 = v182 + 2;
                    if (v217 == -1) {
                        v219 = i32(v187 + 8);
                        if (v181 >= v219) {
                            if (v219 != v181) {
                                v223 = i32(v188 + 0xC);
                                goto L121F78;
                            }
                            v221 = v183 * 4;
                            ++v183;
                            i32(frame.sp + v221 + 0x50) = v218;
                        } else {
                            i32(frame.sp + 0x50) = v218;
                            v181 = v219;
                            v183 = 1;
                        }
                    }
                    v223 = i32(v188 + 0xC);
L121F78:
                    v224 = v182 + 3;
                    if (v223 == -1) {
                        v225 = i32(v187 + 0xC);
                        if (v181 >= v225) {
                            if (v225 != v181) {
                                v182 += 4;
                                goto L121FBC;
                            }
                            v227 = v183 * 4;
                            ++v183;
                            i32(frame.sp + v227 + 0x50) = v224;
                        } else {
                            i32(frame.sp + 0x50) = v224;
                            v181 = v225;
                            v183 = 1;
                        }
                    }
                    v182 += 4;
L121FBC:
                    v187 += 0x10;
                    v188 += 0x10;
                    if (v182 < v186) goto L121EA8;
L121FCC:
                    m = 0;
                    if (v183 > 0) {
                        v231 = v180 + v183;
                        v233 = v180 + 1;
                        for (;;) {
                            v234 = m * 4;
                            ++m;
                            i32(i32(frame.sp + v234 + 0x50) * 4 + i32(frame.sp + 0xA4)) = v233;
                            if (m >= v183) {
                                v30 = i32(e);
                                goto L122014;
                            }
                        }
                    }
                }
                v231 = v180 + v183;
L122014:
                v180 = v231;
                v17 = v180 < v30;
                v126 = v30;
                if (v17 == 0) break;
            }
        }
        v242 = v30;
        if (v30 > 0) {
            v17 = 0 - v242;
            v243 = v17 & 3;
            v244 = v242;
            if (v243 != 0) {
                v17 = 1;
                if (v243 < 3) {
                    v17 = v17 < v243;
                    v244 = (v17 != 0 ? v242 : v242 - 1) - 1;
                }
                --v244;
                if (v244 == 0) return ret(v17);
            }
            for (;;) {
                v244 -= 4;
                if (v244 == 0) break;
            }
        }
    }
    return ret(v17);
}
DECOMP_PORT(00121990, kDiffNoResult)

static void decomp_001220C0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x181C));
}
DECOMP_PORT(001220C0, 0)

static void decomp_001220C8(void) {
    Frame frame(0x280);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v20;
    int32_t v26;
    int32_t v30;
    int32_t v31;
    int32_t v33;
    int32_t v37;
    int32_t v38;
    int32_t i;
    int32_t v40;
    int32_t v42;
    int32_t v43;
    int32_t v45;
    int32_t v47;
    int32_t v49;
    int32_t v53;
    int32_t v60;
    int32_t v62;
    int32_t v71;
    int32_t v74;
    int32_t j;
    int32_t v77;
    int32_t v78;
    int32_t v85;
    int32_t v97;
    int32_t v105;
    int32_t v108;
    call(f_003A5FD0, 0x122104, b, 0, 0xCC8);
    v20 = i32(self + 0xC);
    if (i32(self + 0x10) >= v20) {
        i32(b) = 1;
    } else {
        i32(self + 0x10) = v20;
        i32(b) = 0;
    }
    v26 = 0;
    call(f_00120D10, 0x122134, frame.sp);
    v30 = i32(self + 0x181C);
    i32(b + 4) = v30;
    if (v30 > 0) {
        v31 = i32(frame.sp + 0x1E0);
        v33 = v26 * 4;
        for (;;) {
            v37 = i32(self + v33 + 0x1820);
            v38 = b + v26 * 0x10 + 0x18;
            i = 0;
            v40 = 0;
            i32(v38) = v37;
            if (v31 <= 0) {
                ++v26;
                v49 = i32(b + 4);
            } else {
                ++v26;
                v42 = i * 0x10;
                for (;;) {
                    v43 = frame.sp + v42;
                    ++i;
                    if (i32(v43) == v37) {
                        v45 = i32(v43 + 0xC);
                        v40 = 1;
                        v47 = i32(v43 + 8);
                        i32(v38 + 4) = i32(v43 + 4);
                        i32(v38 + 8) = v47;
                        i32(v38 + 0xC) = v45;
                    }
                    if (i >= v31) {
                        v49 = i32(b + 4);
                        break;
                    }
                    v42 = i * 0x10;
                    if (v40 != 0) {
                        v49 = i32(b + 4);
                        break;
                    }
                }
            }
            v33 = v26 * 4;
            if (v26 >= v49) break;
        }
    }
    v53 = 0;
    v60 = 0;
    for (;;) {
        v62 = b + v60 + 0x1F8;
        if (call(f_002DE250, 0x122204) == 0) {
            i32(v62) = 0;
        } else {
            if (v53 < call(f_002E1BB0, 0x122214)) {
                v71 = call(f_002E4280, 0x122228, v53);
                v74 = i32(v71 + 4);
                j = 0;
                v77 = 0;
                if (i32(0xA0444) <= 0) {
                    ++v53;
                } else {
                    ++v53;
                    v78 = j * 4;
                    for (;;) {
                        ++j;
                        v77 = i32(v78 + 0xA0448) == v74 ? 1 : v77;
                        if (j >= i32(0xA0444)) break;
                        v78 = j * 4;
                        if (v77 != 0) break;
                    }
                }
                if (v77 == 0) {
                    i32(v62) = 0;
                    goto L1222AC;
                }
                i32(v62 + 0x2B0) = v74;
                v85 = call(f_002DD718, 0x12228C, v74);
                call(f_002DD5B8, 0x122298, v85, v62 + 4);
                i32(v62) = 1;
                goto L1222AC;
            }
            i32(v62) = 0;
        }
        ++v53;
L1222AC:
        v60 = v53 * 0x2B4;
        if (v53 >= 4) {
            v97 = call(f_0012A270, 0x1222C0);
            if (v97 != 1) {
                i32(b + 0x14) = 0;
                i32(b + 8) = 0;
                i32(b + 0xC) = 0;
                i32(b + 0x10) = 0;
            } else {
                i32(b + 0x14) = call(f_001740D0, 0x1222D4);
                i32(frame.sp + 0x1F0) = 0;
                v105 = call(f_002040E0, 0x1222E4, frame.sp + 0x1F0);
                v108 = i32(frame.sp + 0x1F0);
                i32(b + 8) = v105;
                i32(b + 0xC) = v108;
                v97 = call(f_00201728, 0x1222F8, 0);
                i32(b + 0x10) = v97;
            }
            return ret(v97);
        }
    }
}
DECOMP_PORT(001220C8, 0)

static void decomp_001225D8(void) {
    const int32_t self = arg(0);
    const int32_t eve = arg(1);
    const int32_t out = arg(2);
    return tail(f_001232C8, self, eve, out, i32(self + eve * 4 + 0x1798));
}
DECOMP_PORT(001225D8, 0)

static void decomp_001225F0(void) {
    return ret(0);
}
DECOMP_PORT(001225F0, 0)

static void decomp_001225F8(void) {
    return ret(0);
}
DECOMP_PORT(001225F8, 0)

static void decomp_00122600(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x1818));
}
DECOMP_PORT(00122600, 0)

static void decomp_00122608(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v10 = call(f_00125388, 0x12262C, i32(self + i32(self + 0x10) * 4 + 0x1798));
    return ret(i32(self + 0x1818) + 1 >= i32(v10 + 0x18));
}
DECOMP_PORT(00122608, 0)

static void decomp_00122730(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v8 = call(f_00125388, 0x12274C, i32(self + i32(self + 0x10) * 4 + 0x1798));
    return ret(i32(v8 + 0x18) >= 2);
}
DECOMP_PORT(00122730, 0)

static void decomp_001227A0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x10));
}
DECOMP_PORT(001227A0, 0)

static void decomp_001227A8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call_at(i32(i32(self) + 0x38), 0x1227C0, self, i32(self + 8)));
}
DECOMP_PORT(001227A8, 0)

static void decomp_001227D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + b * 4 + 0x1798));
}
DECOMP_PORT(001227D0, 0)

static void decomp_001227E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + b * 4 + 0x1798));
}
DECOMP_PORT(001227E0, 0)

static void decomp_001227F0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC));
}
DECOMP_PORT(001227F0, 0)

static void decomp_001227F8(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0xC));
}
DECOMP_PORT(001227F8, 0)

static void decomp_00122800(void) {
    const int32_t self = arg(0);
    return ret(~i32(self + 4) != 0);
}
DECOMP_PORT(00122800, 0)

static void decomp_00122A80(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v3
    i32(self + 0x10) = b + 1;
    return;
}
DECOMP_PORT(00122A80, 0)

static void decomp_00122A90(void) {
    const int32_t self = arg(0);
    i32(self + 4) = -1;
    return ret(-1);
}
DECOMP_PORT(00122A90, 0)

static void decomp_00122AA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    // reads register 2 on entry: v2
    i32(self + 4) = b;
    return;
}
DECOMP_PORT(00122AA0, 0)

static void decomp_00122AA8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v7 = i32(self + 4);
    int32_t v8 = i32(i32(self) + 0x48);
    i32(self + 0x10) = v7;
    i32(self + 8) = v7;
    call_at(v8, 0x122AD0, self, v8);
    i32(self + 4) = -1;
    return ret(-1);
}
DECOMP_PORT(00122AA8, 0)

static void decomp_00122B70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3EEC40;
    return tail(f_00122B88, self, b);
}
DECOMP_PORT(00122B70, 0)

static void decomp_00122B88(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3EECB8;
    if ((b & 1) == 0) return ret(0x3EECB8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00122B88, 0)

static void decomp_00122BB0(void) {
    int32_t self = arg(0);
    int32_t v1;
    int32_t v2;
    int32_t v3;
    int32_t v33;
    int32_t v5;
    int32_t v10;
    int32_t v16;
    int32_t v17;
    int32_t v18;
    int32_t v24;
    int32_t v29;
    v1 = i32(setup_fix(self + 0x960));
    v2 = 0;
    if (v1 > 0) {
        v3 = v1;
        v5 = (0 - v3) & 3;
        if (v5 == 0) {
L122C30:
            for (;;) {
                v3 -= 4;
                v24 = (uint32_t)2 >= (uint32_t)(i32(self) - 0x50) ? v2 + 1 : v2;
                v29 = (uint32_t)2 >= (uint32_t)(i32(self + 0x78) - 0x50) ? v24 + 1 : v24;
                v33 = i32(self + 0x168);
                v2 = (uint32_t)2 >= (uint32_t)(i32(self + 0xF0) - 0x50) ? v29 + 1 : v29;
                self += 0x1E0;
                v18 = v33 - 0x50;
                v17 = v2 + 1;
                break;
            }
        } else {
            if (v5 < 3) {
                v10 = i32(self);
                if (v5 < 2) {
                    --v3;
                    self += 0x78;
                    v2 = (uint32_t)2 >= (uint32_t)(v10 - 0x50);
                    v10 = i32(self);
                }
                self += 0x78;
                --v3;
                v2 = (uint32_t)2 >= (uint32_t)(v10 - 0x50) ? v2 + 1 : v2;
            }
            v16 = i32(self);
            v17 = v2 + 1;
            self += 0x78;
            --v3;
            v18 = v16 - 0x50;
        }
        v2 = (uint32_t)2 >= (uint32_t)v18 ? v17 : v2;
        if (v3 != 0) goto L122C30;
    }
    return ret(v2);
}
DECOMP_PORT(00122BB0, 0)

static void decomp_00122C98(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v4 = i32(self + 0x10);
    if (v4 >= i32(self + 0x28A0)) {
        v12 = 0;
    } else {
        int32_t v11 = i32(self + v4 * 4 + 0x2820);
        v12 = 0;
        if (v11 != -1) {
            int32_t v13 = call(f_00125388, 0x122CD0, v11);
            int32_t v16 = i32(v13 + 8);
            if (v16 != 0x4214 && v16 != 0x9002223 && v16 != 0x880421A) {
                v12 = 0;
                if (v16 != 0x1800421C) return ret(v12);
            }
            v12 = 1;
        }
    }
    return ret(v12);
}
DECOMP_PORT(00122C98, 0)

static void decomp_00122D28(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v16;
    if (call(f_00122C98, 0x122D44, self) != 0) {
        int32_t v11 = call(f_0012A270, 0x122D54);
        v16 = 0;
        if (i32(self + 0x1818) < v11) return ret(v16);
    }
    v16 = 1;
    return ret(v16);
}
DECOMP_PORT(00122D28, 0)

static void decomp_00122D80(void) {
    Frame frame(0x1C0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r27;
    int32_t v28;
    int32_t v37;
    int32_t v42;
    int32_t v44;
    int32_t v88;
    int32_t v97;
    int32_t v120;
    int32_t v121;
    int32_t i = 0;
    int32_t v19 = i32(self + 0x181C);
    i32(frame.sp + 0x100) = c;
    int32_t v21 = call(f_0012A270, 0x122DCC);
    if (v21 <= 0) {
        r27 = to_float(v19);
        v28 = v19 - 1;
        v37 = 0;
    } else {
        r27 = to_float(v19);
        v28 = v19 - 1;
        for (;;) {
            int32_t v30 = call(f_0012A2D8, 0x122DF0, i);
            int32_t v34 = i * 4;
            ++i;
            i32(frame.sp + v34 + 0x50) = i32(v30 + 4);
            if (i >= v21) {
                v37 = 0;
                break;
            }
        }
    }
    int32_t v39 = 0;
    if (v19 > 0) {
        for (;;) {
            int32_t v41 = 0;
            if (v21 <= 0) {
                v42 = v37 + 1;
                v44 = v37 * 4;
            } else {
                v42 = v37 + 1;
                v44 = v37 * 4;
                for (;;) {
                    int32_t v50 = i32(frame.sp + v39 * 4 + 0x50);
                    ++v39;
                    v41 = i32(self + v44 + 0x1820) == v50 ? 1 : v41;
                    if (v39 >= v21) break;
                }
            }
            if (v41 == 0) {
                int32_t v64 = call(f_0012A560, 0x122EBC, i32(self + v44 + 0x1820));
                i32(frame.sp + v44 + 0x60) = i32(v64 + 0x48);
            } else {
                i32(frame.sp + v44 + 0x60) = call(f_0012F470, 0x122EA0, 1, 0, 0x270F) + 0x2710;
            }
            v37 = v42;
            v39 = 0;
            if (v37 >= v19) break;
        }
    }
    int32_t v76 = 0;
    Num r77 = r27 * 3.0f;
    Num r82 = to_float(v28) * 10.0f + r77 + 1.0f;
    if (v19 > 0) {
        int32_t v86 = 0;
        for (;;) {
            int32_t v87 = 0;
            if (v19 <= 0) {
                v88 = v76 + 1;
                v97 = v87 * 4;
            } else {
                v88 = v76 + 1;
                int32_t v89 = v86 * 4;
                for (;;) {
                    v87 = i32(frame.sp + v89 + 0x60) < i32(frame.sp + v87 * 4 + 0x60) ? v86 : v87;
                    ++v86;
                    v89 = v86 * 4;
                    if (v86 >= v19) {
                        v97 = v87 * 4;
                        break;
                    }
                }
            }
            i32(frame.sp + v97 + 0x60) = 0x4E20;
            if (v76 < v19 - v21) {
                f32(frame.sp + v97 + 0xB0) = to_float(v76) * 10.0f + call_f(f_0012F2A8, 0x122FA8, 1, 3, Num(-r77), r77);
            } else {
                f32(frame.sp + v97 + 0xB0) = r82;
            }
            v76 = v88;
            v86 = 0;
            if (v76 >= v19) break;
        }
    }
    int32_t v117 = 0;
    if (v19 > 0) {
        for (;;) {
            int32_t j = 0;
            if (v19 <= 0) {
                v120 = v117 + 1;
                v121 = 0;
            } else {
                v120 = v117 + 1;
                v121 = 0;
                int32_t v122 = j * 4;
                for (;;) {
                    if (f32(frame.sp + v122 + 0xB0) < f32(frame.sp + v121 + 0xB0)) v121 = v122;
                    ++j;
                    v122 = j * 4;
                    if (j >= v19) break;
                }
            }
            i32(frame.sp + v121) = v117;
            v117 = v120;
            f32(frame.sp + v121 + 0xB0) = r82 + 1.0f;
            if (v117 >= v19) break;
        }
    }
    int32_t v136 = call(f_00125388, 0x123070, i32(frame.sp + 0x100));
    int32_t v139 = i32(v136 + 0x10);
    int32_t v140 = i32(self + 0x181C);
    int32_t v141 = v139 < v140;
    int32_t v142 = v141 == 0 ? v140 : v139;
    i32(b + 0xB4) = v142;
    if (v19 > 0) {
        int32_t v143 = v19;
        int32_t v144 = self + 0x1820;
        int32_t v146 = frame.sp;
        int32_t v147 = (0 - v143) & 3;
        int32_t v148 = b + 2;
        if (v147 != 0) {
            if (v147 < 3) {
                int32_t v152 = i32(frame.sp);
                if (v147 < 2) {
                    int32_t v154 = i32(frame.sp + 0x100);
                    if (v152 < v142) {
                        i16(v148 - 2) = u16(self + 0x1820);
                        int32_t v156 = u16(frame.sp);
                        i16(b + 2) = v156 + 1;
                        i16(v148 + 2) = call(f_00123890, 0x1230E4, v154, (int16_t)(v156 + 1));
                        v148 = b + 8;
                    }
                    v144 = self + 0x1824;
                    v146 = frame.sp + 4;
                    --v143;
                }
                int32_t v166 = i32(frame.sp + 0x100);
                if (i32(v146) < i32(b + 0xB4)) {
                    i16(v148 - 2) = u16(v144);
                    int32_t v168 = u16(v146);
                    i16(v148) = v168 + 1;
                    i16(v148 + 2) = call(f_00123890, 0x12312C, v166, (int16_t)(v168 + 1));
                    v148 += 6;
                }
                v144 += 4;
                v146 += 4;
                --v143;
            }
            v141 = i32(v146) < i32(b + 0xB4);
            int32_t v177 = i32(frame.sp + 0x100);
            if (v141 != 0) {
                i16(v148 - 2) = u16(v144);
                int32_t v179 = u16(v146);
                i16(v148) = v179 + 1;
                v141 = call(f_00123890, 0x123174, v177, (int16_t)(v179 + 1));
                i16(v148 + 2) = v141;
                v148 += 6;
            }
            v144 += 4;
            --v143;
            v146 += 4;
            if (v143 == 0) return ret(v141);
        }
        for (;;) {
            int32_t v188 = i32(frame.sp + 0x100);
            if (i32(v146) < i32(b + 0xB4)) {
                i16(v148 - 2) = u16(v144);
                int32_t v190 = u16(v146);
                i16(v148) = v190 + 1;
                i16(v148 + 2) = call(f_00123890, 0x1231C4, v188, (int16_t)(v190 + 1));
                v148 += 6;
            }
            int32_t v200 = i32(frame.sp + 0x100);
            if (i32(v146 + 4) < i32(b + 0xB4)) {
                i16(v148 - 2) = u16(v144 + 4);
                int32_t v202 = u16(v146 + 4);
                i16(v148) = v202 + 1;
                i16(v148 + 2) = call(f_00123890, 0x123200, v200, (int16_t)(v202 + 1));
                v148 += 6;
            }
            int32_t v212 = i32(frame.sp + 0x100);
            if (i32(v146 + 8) < i32(b + 0xB4)) {
                i16(v148 - 2) = u16(v144 + 8);
                int32_t v214 = u16(v146 + 8);
                i16(v148) = v214 + 1;
                i16(v148 + 2) = call(f_00123890, 0x12323C, v212, (int16_t)(v214 + 1));
                v148 += 6;
            }
            v141 = i32(v146 + 0xC) < i32(b + 0xB4);
            int32_t v223 = i32(frame.sp + 0x100);
            if (v141 != 0) {
                i16(v148 - 2) = u16(v144 + 0xC);
                int32_t v225 = u16(v146 + 0xC);
                i16(v148) = v225 + 1;
                v141 = call(f_00123890, 0x123278, v223, (int16_t)(v225 + 1));
                i16(v148 + 2) = v141;
                v148 += 6;
            }
            v144 += 0x10;
            v143 -= 4;
            v146 += 0x10;
            if (v143 == 0) break;
        }
    }
    return ret(v141);
}
DECOMP_PORT(00122D80, kDiffNoResult)

static void decomp_001236A0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8;
    int32_t v12;
    int32_t v14;
    int32_t v15;
    if (self != 1) {
        if (self >= 2) {
            if (self < 4) {
                if (b <= 0) goto L123750;
                if (0x2B < b) {
                    v15 = 0;
                    return ret(v15);
                }
                v12 = b - 1;
                v14 = 0x3EED30;
                goto L123740;
            }
            v8 = self;
        } else {
            if (self == 0) {
                if (b <= 0) goto L123750;
                if (8 < b) {
                    v15 = 0;
                    return ret(v15);
                }
                v12 = b - 1;
                v14 = 0x3EEEA0;
                goto L123740;
            }
            v8 = self;
        }
        call(f_00331DF0, 0x123764, 0x3EEEC0 /* "RacePointsGet: unsupported league %d" */, v8);
        v15 = -1;
        return ret(v15);
    }
    if (b <= 0) goto L123750;
    if (0x30 < b) {
        v15 = 0;
        return ret(v15);
    }
    v12 = b - 1;
    v14 = 0x3EEDE0;
L123740:
    v15 = i32(v12 * 4 + v14);
    return ret(v15);
L123750:
    v15 = 0;
    return ret(v15);
}
DECOMP_PORT(001236A0, 0)

static void decomp_00123778(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x12378C, 0x439670));
}
DECOMP_PORT(00123778, 0)

static void decomp_001237B0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r30;
    uint64_t v11 = u64(0x3EEF08);
    uint64_t v12 = u64(0x3EEF10);
    u64(frame.sp) = u64(0x3EEF00);
    u64(frame.sp + 8) = v11;
    u64(frame.sp + 0x10) = v12;
    u64(frame.sp + 0x18) = u64(0x3EEF18);
    int32_t v15 = 0;
    if ((uint32_t)(b - 1) < (uint32_t)8) {
        int32_t v17 = call(f_00125388, 0x123820, self);
        Num r21 = to_float(i32(v17 + 0x1C));
        if (call(f_002DE250, 0x123830) == 0) {
            r30 = r21 * f32(0x3D811C);
        } else {
            r30 = r21 * call_f(f_002E5118, 0x123840);
        }
        v15 = to_int(r30 * f32(frame.sp + b * 4 - 4) + 0.5f);
    }
    return ret(v15);
}
DECOMP_PORT(001237B0, 0)

static void decomp_00123890(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v40;
    int32_t v8 = call(f_00125388, 0x1238A8, self);
    int32_t v13 = call(f_00125558, 0x1238B4, i32(v8 + 4));
    int32_t v16 = i32(v13 + 4);
    uint64_t v20 = u64(0x3EEEF0);
    int32_t v21 = i32(0x3EEEF8);
    u64(frame.sp) = u64(0x3EEEE8);
    u64(frame.sp + 8) = v20;
    i32(frame.sp + 0x10) = v21;
    int32_t v22 = i32(v8 + 8);
    if ((v22 == i32(frame.sp + 0x10) ? 0 : (v22 == i32(frame.sp + 0xC) ? 0 : (v22 == i32(frame.sp + 8) ? 0 : (v22 == i32(frame.sp + 4) ? 0 : v22 != i32(frame.sp))))) == 0) {
        v40 = 0;
    } else {
        v40 = call(f_001236A0, 0x123938, v16, b);
    }
    return ret(v40);
}
DECOMP_PORT(00123890, 0)

static void decomp_00123958(void) {
    return tail(f_00124E08, 0x12F);
}
DECOMP_PORT(00123958, 0)

static void decomp_00123960(void) {
    return tail(f_00124E08, 0x130);
}
DECOMP_PORT(00123960, kDiffNoResult)

static void decomp_00123968(void) {
    return tail(f_00124E08, 0x131);
}
DECOMP_PORT(00123968, kDiffNoResult)

static void decomp_00123970(void) {
    return tail(f_00124E08, 0x132);
}
DECOMP_PORT(00123970, kDiffNoResult)

static void decomp_00123978(void) {
    return tail(f_00124E08, 0x133);
}
DECOMP_PORT(00123978, kDiffNoResult)

static void decomp_00123980(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v38;
    Num r14 = x0 - to_float(to_int(x0 * 0.041666668f)) * 24.0f;
    if (13.0f <= r14) r14 -= 12.0f;
    int32_t v19 = to_int(r14);
    int32_t v34 = to_int((r14 - to_float(v19)) * 60.0f + 0.001f);
    if (v34 >= 0xA) {
        v38 = 0x3EEF20;
    } else {
        v38 = 0x3EF068;
    }
    return tail(f_003A7068, self, 0x3EF060 /* "%d:%s%d" */, v19 != 0 ? v19 : 0xC, v38, v34, r14);
}
DECOMP_PORT(00123980, kDiffNoResult)

static void decomp_00123A58(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t i;
    int32_t v20;
    int32_t v24;
    int32_t j;
    int32_t k;
    int32_t v34;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v49;
    i = 0;
    if (i32(0x3C4CF4) > 0) {
        for (;;) {
            v20 = call(f_003A72D8, 0x123AA4, self, i * 0x84 + 0x3C4D10);
            v24 = i32(0x3C4CF4);
            if (v20 == 0) {
                j = 0;
                k = 0;
                if (i32(0x3C4CF8) > 0) {
                    for (;;) {
                        v34 = k * 0x28;
                        if (i32(v34 + 0x90004) != i) {
                            v39 = i32(0x3C4CF8);
                        } else if (i32(v34 + 0x90024) == 0) {
                            v39 = i32(0x3C4CF8);
                        } else {
                            v38 = j == 0;
                            ++j;
                            if (v38 != 0) {
                                v40 = v34 + 0x90000;
                                goto L123B20;
                            }
                            v39 = i32(0x3C4CF8);
                        }
                        ++k;
                        if (k >= v39) break;
                    }
                }
                call(f_00331DF0, 0x123B1C, 0x3EEFE0 /* "Eve: Chris sucks.  Tried to find eve %d, contest %d." */, i, 0, j);
                v40 = 0;
L123B20:
                v49 = i32(v40);
                return ret(v49);
            }
            ++i;
            if (i >= v24) break;
        }
    }
    if (call(f_00109D58, 0x123B48, self) != -1) {
        call(f_00331DF0, 0x123B78, 0x3EF090 /* "Eve: track %s has no eves!" */, self);
        v49 = 0;
    } else {
        call(f_00331DF0, 0x123B64, 0x3EF070 /* "Eve: track %s does not exist" */, self);
        v49 = 0;
    }
    return ret(v49);
}
DECOMP_PORT(00123A58, 0)

static void decomp_00124808(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15 = call_at(i32(i32(b) + 0xC), 0x124834, b, self, c);
    if (v15 == 0) return ret(v15);
    return tail(frame, f_00331DF0, 0x3EF528 /* "Eve: %s shouldn't have a %s field" */, c, self);
}
DECOMP_PORT(00124808, kDiffNoResult)

static void decomp_00124870(void) {
    Frame frame(0x20);
    int32_t v6 = result();
    const int32_t self = arg(0);
    if (self != 0) {
        v6 = call(f_001326F8, 0x12488C, self);
        if (v6 != 0) {
            int32_t v11 = call(f_00134DD0, 0x12489C, self);
            int32_t v18 = i32(0x3C4CF0);
            i32(v18 * 4 + 0x3C4C70) = v11;
            i32(0x3C4CF0) = v18 + 1;
            return tail(frame, f_001244A8, v11, kKeep, 0x3C4C70);
        }
    }
    return ret(v6);
}
DECOMP_PORT(00124870, kDiffNoResult)

static void decomp_001248E0(void) {
    Frame frame(0x80);
    int32_t v128;
    int32_t v3;
    int32_t v131;
    int32_t v134;
    int32_t v136;
    int32_t v137;
    int32_t v138;
    int32_t v15;
    int32_t v54;
    int32_t v55;
    int32_t v59;
    int32_t v60;
    int32_t v72;
    int32_t v74;
    int32_t v77;
    int32_t v81;
    int32_t v89;
    int32_t v92;
    int32_t v94;
    int32_t v95;
    int32_t v97;
    int32_t v101;
    int32_t v102;
    int32_t v103;
    int32_t v105;
    int32_t v107;
    int32_t v110;
    int32_t v111;
    int32_t v114;
    int32_t v115;
    int32_t v116;
    int32_t v120;
    int32_t v121;
    int32_t v123;
    int32_t v124;
    int32_t v125;
    int32_t v127;
    v3 = i32(0x3C4C04);
    if (v3 != 0x133) {
        if (v3 != 0x130) {
            call(f_003A6130, 0x124994, 0x3C4D08, i32(0x3C4CF4), 0x84, 0x124CE8);
            call(f_003A6130, 0x1249B0, 0x3C93B0, i32(0x3C93A8), 0x88, 0x124CE8);
            goto L1249B4;
        }
        v15 = 0x124D70;
    } else {
        v15 = 0x124D98;
    }
    call(f_003A6130, 0x124950, 0x3C4D08, i32(0x3C4CF4), 0x84, v15);
    call(f_003A6130, 0x12496C, 0x3C93B0, i32(0x3C93A8), 0x88, v15);
L1249B4:
    v54 = i32(0x3C4CF8);
    v55 = 0;
    if (v54 > 0) {
        v59 = i32(0x3C4CF4);
        v60 = i32(0x3C93A8);
        v72 = 0;
        for (;;) {
            if (v59 <= 0) {
                v74 = v55 + 1;
            } else {
                v74 = v55 + 1;
                v77 = v72 * 0x84;
                for (;;) {
                    v81 = v55 * 0x28;
                    if (i32(v77 + 0x3C4D08) == i32(v81 + 0x90004)) {
                        i32(v81 + 0x90004) = v72;
                        v55 = v74;
                        goto L124B18;
                    }
                    ++v72;
                    v77 = v72 * 0x84;
                    if (v72 >= v59) break;
                }
            }
            v89 = 0;
            if (v60 > 0) {
                v92 = v55 * 0x28;
                v94 = 0x3C93B0;
                v95 = v60 & 3;
                v97 = i32(v92 + 0x90004);
                if (v60 <= 0) {
L124AF8:
                    for (;;) {
                        v102 = i32(v94);
                        break;
                    }
                } else {
                    if (v95 == 0) {
                        v103 = i32(v94);
                        goto L124ACC;
                    }
                    if (v95 >= 2) {
                        if (v95 < 3) {
                            v101 = i32(v94);
                            goto L124AEC;
                        }
                        v94 = 0x3C9438;
                        if (i32(0x3C93B0) == v97) goto L124A54;
                        v89 = 1;
                        goto L124AE8;
                    }
                    v102 = i32(v94);
                }
                v105 = ~v89;
                if (v102 == v97) goto L124A58;
                ++v89;
                v94 += 0x88;
                if (v89 >= v60) goto L124B14;
                v103 = i32(v94);
L124ACC:
                v107 = v94 + 0x88;
                if (v103 == v97) goto L124A54;
                ++v89;
                if (i32(v107) == v97) goto L124A54;
                v94 = v107 + 0x88;
                ++v89;
L124AE8:
                v101 = i32(v94);
L124AEC:
                v94 += 0x88;
                if (v101 != v97) {
                    ++v89;
                    goto L124AF8;
                }
L124A54:
                v105 = ~v89;
L124A58:
                i32(v92 + 0x90004) = v105;
            }
L124B14:
            v55 = v74;
L124B18:
            if (v55 >= v54) break;
            v72 = 0;
        }
    }
    v110 = i32(0x3C4CF4);
    v111 = 0;
    if (v110 > 0) {
        v114 = v110 & 3;
        v115 = 0x3C4D08;
        if (v110 > 0) {
            v116 = v111 + 1;
            if (v114 == 0) goto L124B94;
            if (v114 < 2) {
                i32(v115) = v111;
                goto L124B80;
            }
            if (v114 < 3) {
                i32(v115) = v111;
            } else {
                i32(0x3C4D08) = 0;
                v115 += 0x84;
                v111 = 1;
                i32(v115) = 1;
            }
            v115 += 0x84;
            ++v111;
        }
        i32(v115) = v111;
L124B80:
        ++v111;
        v115 += 0x84;
        if (v111 >= v110) goto L124BBC;
L124B90:
        for (;;) {
            v116 = v111 + 1;
            break;
        }
L124B94:
        i32(v115) = v111;
        v120 = v111 + 2;
        v121 = v111 + 3;
        i32(v115 + 0x84) = v116;
        v111 += 4;
        i32(v115 + 0x108) = v120;
        i32(v115 + 0x18C) = v121;
        v115 += 0x210;
        if (v111 < v110) goto L124B90;
    }
L124BBC:
    v123 = i32(0x3C93A8);
    v124 = 0;
    if (v123 > 0) {
        v125 = v123;
        v127 = v125 & 3;
        v128 = 0x3C93B0;
        if (v125 > 0) {
            if (v127 == 0) {
                v136 = v124 + 1;
                goto L124C3C;
            }
            v131 = ~v124;
            if (v127 < 2) goto L124C20;
            v134 = ~v124;
            if (v127 >= 3) {
                v128 += 0x88;
                i32(0x3C93B0) = -1;
                v124 = 1;
                v134 = ~1;
            }
            i32(v128) = v134;
            ++v124;
            v128 += 0x88;
        }
        v131 = ~v124;
L124C20:
        i32(v128) = v131;
        ++v124;
        v123 = v124 < v125;
        v128 += 0x88;
        if (v123 == 0) return ret(v123);
L124C38:
        for (;;) {
            v136 = v124 + 1;
            break;
        }
L124C3C:
        v137 = v124 + 2;
        v138 = v124 + 3;
        i32(v128) = ~v124;
        i32(v128 + 0x88) = ~v136;
        v124 += 4;
        i32(v128 + 0x110) = ~v137;
        v123 = v124 < v125;
        i32(v128 + 0x198) = ~v138;
        v128 += 0x220;
        if (v123 != 0) goto L124C38;
    }
    return ret(v123);
}
DECOMP_PORT(001248E0, kDiffNoResult)

static void decomp_00124CA0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x124CB4, 0x439690);
    i32(0x439678) = 0;
    i32(0x43967C) = 0x7B;
    i32(0x439688) = 0;
    i32(0x439680) = 0;
    i32(0x439684) = 0;
    return ret(0x439678);
}
DECOMP_PORT(00124CA0, 0)

static void decomp_00124CE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00124CE0, 0)

static void decomp_00124CE8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    if (call(f_003A79D8, 0x124D1C, self + 0x28, 0x3EF568 /* "Make Your Own" */, 0xD) != 0) {
        if (call(f_003A79D8, 0x124D3C, b + 0x28, 0x3EF568 /* "Make Your Own" */, 0xD) != 0) {
            v19 = call(f_003A72D8, 0x124D54, self + 0x28, b + 0x28);
        } else {
            v19 = 1;
        }
    } else {
        v19 = -1;
    }
    return ret(v19);
}
DECOMP_PORT(00124CE8, 0)

static void decomp_00124D70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(self + 0x68);
    int32_t v3 = i32(b + 0x68);
    if (v1 != v3) return ret(v1 - v3);
    return ret(i32(self + 0x6C) - i32(b + 0x6C));
}
DECOMP_PORT(00124D70, 0)

static void decomp_00124D98(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v12 = i32(self + 0x80);
    int32_t v17 = call_at(i32(i32(v12) + 0x20), 0x124DD0, v12, 0x3EF550 /* "display_order" */, 0x63);
    int32_t v20 = i32(b + 0x80);
    return ret(v17 - call_at(i32(i32(v20) + 0x20), 0x124DEC, v20, 0x3EF550 /* "display_order" */, 0x63));
}
DECOMP_PORT(00124D98, 0)

static void decomp_00124E08(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v9 = 0;
    call(f_00164050, 0x124E44);
    while (v9 < 5 && i32(v9 * 0x14 + 0x3C4C08) != self) ++v9;
    if (v9 == 5) call(f_00331DF0, 0x124EC4, 0x3EEF78 /* "get_mode_info: can't find mode %d" */, self);
    int32_t v45 = v9 * 0x14;
    i32(0x3CA8F0) = 0;
    i32(0x3C93A8) = 0;
    i32(0x3C4CF8) = 0;
    i32(0x3C4CF4) = 0;
    int32_t v48 = i32(v45 + 0x3C4C10);
    i32(0x3C4C04) = i32(v45 + 0x3C4C08);
    if (v48 != 0) call(f_00124870, 0x124F00, v48);
    call(f_001248E0, 0x124F08);
    i32(0x3C4CFC) = i32(0x3C4CF4);
    i32(0x3C4D00) = i32(0x3C4CF8);
    call(f_001256D8, 0x124F1C);
    call(f_00164318, 0x124F24);
    i32(0x3C4C00) = 1;
    return ret(1);
}
DECOMP_PORT(00124E08, 0)

static void decomp_00124F60(void) {
    int32_t v1 = i32(0x3C4CF8);
    i32(0x3C4CF8) = v1 - 1;
    return ret(v1 - 1);
}
DECOMP_PORT(00124F60, 0)

static void decomp_00124F78(void) {
    int32_t v1 = i32(0x3C4CF4);
    i32(0x3C4CF4) = v1 - 1;
    return ret(v1 - 1);
}
DECOMP_PORT(00124F78, kDiffNoResult)

static void decomp_00124F90(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(0x3C4CF8);
    int32_t v9 = v2 * 0x28 + 0x90000;
    uint64_t v12 = u64(self + 8);
    uint64_t v13 = u64(self + 0x10);
    uint64_t v14 = u64(self + 0x18);
    u64(v9) = u64(self);
    u64(v9 + 8) = v12;
    u64(v9 + 0x10) = v13;
    u64(v9 + 0x18) = v14;
    uint64_t v15 = u64(self + 0x20);
    u64(v9 + 0x20) = v15;
    i32(0x3C4CF8) = v2 + 1;
    return ret(v15);
}
DECOMP_PORT(00124F90, kDiffNoResult)

static void decomp_00125008(void) {
    int32_t self = arg(0);
    int32_t v18;
    int32_t v8 = i32(0x3C4CF4) * 0x84 + 0x3C4D08;
    int32_t v13 = self + 0x80;
    if (((self | v8) & 7) == 0) {
        for (;;) {
            uint64_t v20 = u64(self + 8);
            uint64_t v21 = u64(self + 0x10);
            uint64_t v22 = u64(self + 0x18);
            u64(v8) = u64(self);
            u64(v8 + 8) = v20;
            u64(v8 + 0x10) = v21;
            u64(v8 + 0x18) = v22;
            self += 0x20;
            v8 += 0x20;
            if (self == v13) {
                v18 = i32(0x3C4CF4);
                break;
            }
        }
    } else {
        for (;;) {
            uint64_t v15 = u64(self + 8);
            uint64_t v16 = u64(self + 0x10);
            uint64_t v17 = u64(self + 0x18);
            u64(v8) = u64(self);
            u64(v8 + 8) = v15;
            u64(v8 + 0x10) = v16;
            u64(v8 + 0x18) = v17;
            self += 0x20;
            v8 += 0x20;
            if (self == v13) {
                v18 = i32(0x3C4CF4);
                break;
            }
        }
    }
    i32(v8) = i32(self);
    i32(0x3C4CF4) = v18 + 1;
    return ret(v18 + 1);
}
DECOMP_PORT(00125008, kDiffNoResult)

static void decomp_001250E0(void) {
    return ret(i32(0x3C4C04) == 0x131);
}
DECOMP_PORT(001250E0, 0)

static void decomp_001250F8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v66;
    int32_t v68;
    int32_t v75;
    int32_t v16;
    int32_t v17;
    int32_t v83;
    int32_t v22;
    int32_t v23;
    int32_t v29;
    int32_t v31;
    int32_t v33;
    int32_t v37;
    int32_t v38;
    int32_t v43;
    int32_t v49;
    int32_t v51;
    int32_t v58;
    int32_t v60;
    v16 = self * 0x28 + 0x90000;
    v17 = i32(v16 + 4);
    if (v17 < 0) {
        v22 = ~v17 * 0x88;
        v23 = 0x3C93B0;
    } else {
        v22 = v17 * 0x84;
        v23 = 0x3C4D08;
    }
    v29 = v22 + v23;
    v31 = 0;
    v33 = call(f_001095E0, 0x125178, v29 + 8);
    if (v33 > 0) {
        v37 = v33 & 3;
        if (v33 <= 0) {
L125220:
            for (;;) {
                v38 = v29 + 8;
                break;
            }
        } else {
            v38 = v29 + 8;
            if (v37 == 0) goto L1251C8;
            if (v37 >= 2) {
                if (v37 < 3) goto L125204;
                v43 = call(f_00109870, 0x1251B0, v38, 0);
                v49 = v31;
                if (i32(v43 + 0x48) == i32(v16 + 8)) return ret(v49);
                v31 = 1;
                goto L125200;
            }
        }
        v51 = call(f_00109870, 0x12522C, v38, v31);
        v49 = v31;
        if (i32(v51 + 0x48) == i32(v16 + 8)) return ret(v49);
        ++v31;
        v38 = v29 + 8;
        if (v31 >= v33) {
            v58 = i32(v16 + 8);
            goto L125250;
        }
L1251C8:
        v60 = call(f_00109870, 0x1251D0, v38, v31);
        if (i32(v60 + 0x48) == i32(v16 + 8)) {
            v49 = v31;
            return ret(v49);
        }
        v66 = v31 + 1;
        v68 = call(f_00109870, 0x1251EC, v29 + 8, v66);
        v49 = v66;
        if (i32(v68 + 0x48) == i32(v16 + 8)) return ret(v49);
        v31 = v66 + 1;
L125200:
        v38 = v29 + 8;
L125204:
        v75 = call(f_00109870, 0x12520C, v38, v31);
        v49 = v31;
        if (i32(v75 + 0x48) == i32(v16 + 8)) return ret(v49);
        ++v31;
        goto L125220;
    }
    v58 = i32(v16 + 8);
L125250:
    v83 = call(f_0010AFA0, 0x12525C, v58);
    call(f_00331E48, 0x125270, 0x3EF018 /* "Eve: Warning: Couldn't find good legacy match for contest %d" */, self, v29 + 8, v83);
    v49 = 0;
    return ret(v49);
}
DECOMP_PORT(001250F8, 0)

static void decomp_00125298(void) {
    const Num x0 = arg_f(0);
    int32_t v4 = 1;
    if (16.0f < x0) v4 = 2;
    return ret(v4);
}
DECOMP_PORT(00125298, 0)

// EveGetContestDisplayName
static void decomp_001252C0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_0010AFA0, 0x1252E4, i32(self * 0x28 + 0x90008)));
}
DECOMP_PORT_INSIDE(001252C0, 0)

static void decomp_001252F0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t d = arg(3);
    int32_t v16;
    int32_t v20;
    int32_t v22;
    int32_t i = 0;
    int32_t j = 0;
    if (i32(0x3C4CF8) > 0) {
        for (;;) {
            d = 0x90000;
            v16 = j * 0x28;
            if (i32(v16 + 0x90004) != self) {
                v20 = i32(0x3C4CF8);
            } else {
                v20 = i32(0x3C4CF8);
                if (i32(v16 + 0x90024) != 0) {
                    int32_t v21 = i != b;
                    ++i;
                    if (v21 == 0) {
                        v22 = v16 + d;
                        return ret(v22);
                    }
                }
            }
            ++j;
            if (j >= v20) break;
        }
    }
    call(f_00331DF0, 0x125374, 0x3EEFE0 /* "Eve: Chris sucks.  Tried to find eve %d, contest %d." */, self, b, d, i, self);
    v22 = 0;
    return ret(v22);
}
DECOMP_PORT(001252F0, 0)

static void decomp_00125388(void) {
    const int32_t self = arg(0);
    return ret(self * 0x28 + 0x90000);
}
DECOMP_PORT(00125388, 0)

static void decomp_001253A0(void) {
    return ret(i32(0x3C4CF8));
}
DECOMP_PORT(001253A0, 0)

static void decomp_001253B0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t d = arg(3);
    int32_t v16;
    int32_t v20;
    int32_t v22;
    int32_t i = 0;
    int32_t j = 0;
    if (i32(0x3C4CF8) > 0) {
        for (;;) {
            d = 0x90000;
            v16 = j * 0x28;
            if (i32(v16 + 0x90004) != self) {
                v20 = i32(0x3C4CF8);
            } else {
                v20 = i32(0x3C4CF8);
                if (i32(v16 + 0x90024) == 0) {
                    int32_t v21 = i != b;
                    ++i;
                    if (v21 == 0) {
                        v22 = v16 + d;
                        return ret(v22);
                    }
                }
            }
            ++j;
            if (j >= v20) break;
        }
    }
    call(f_00331DF0, 0x125434, 0x3EEFA0 /* "Eve: Victor sucks.  Tried to find eve %d, reserve contest %d" */, self, b, d, i, self);
    v22 = 0;
    return ret(v22);
}
DECOMP_PORT(001253B0, 0)

static void decomp_00125448(void) {
    const int32_t self = arg(0);
    return ret(i32(~self * 0x88 + 0x3C9434));
}
DECOMP_PORT(00125448, 0)

static void decomp_00125468(void) {
    const int32_t self = arg(0);
    int32_t v6 = 0x90000;
    int32_t v7 = self * 0x28 + 0x90000;
    if (i32(v7 + 0x24) == 0) {
        i32(v7 + 0x24) = 1;
        v6 = ~i32(v7 + 4) * 0x88 + 0x3C93B0;
        i32(v6 + 0x84) = i32(v6 + 0x84) - 1;
        i32(v6 + 0x70) = i32(v6 + 0x70) + 1;
    }
    return ret(v6);
}
DECOMP_PORT(00125468, kDiffNoResult)

static void decomp_001254C8(void) {
    const int32_t self = arg(0);
    int32_t v6 = 0x90000;
    int32_t v7 = self * 0x28 + 0x90000;
    if (i32(v7 + 0x24) != 0) {
        i32(v7 + 0x24) = 0;
        v6 = ~i32(v7 + 4) * 0x88 + 0x3C93B0;
        i32(v6 + 0x84) = i32(v6 + 0x84) + 1;
        i32(v6 + 0x70) = i32(v6 + 0x70) - 1;
    }
    return ret(v6);
}
DECOMP_PORT(001254C8, kDiffNoResult)

static void decomp_00125528(void) {
    const int32_t self = arg(0);
    return ret(self * 0x88 + 0x3C93B0);
}
DECOMP_PORT(00125528, 0)

static void decomp_00125540(void) {
    const int32_t self = arg(0);
    return ret(self < 0);
}
DECOMP_PORT(00125540, 0)

static void decomp_00125548(void) {
    return ret(i32(0x3C93A8));
}
DECOMP_PORT(00125548, 0)

static void decomp_00125558(void) {
    const int32_t self = arg(0);
    if (self < 0) return ret(~self * 0x88 + 0x3C93B0);
    return ret(self * 0x84 + 0x3C4D08);
}
DECOMP_PORT(00125558, 0)

static void decomp_00125590(void) {
    return ret(i32(0x3C4CF4));
}
DECOMP_PORT(00125590, 0)

static void decomp_001255A0(void) {
    Frame frame(0x60);
    i32(0x3C4C04) = 0x134;
    int32_t i = 0;
    if (i32(0x3C4CF0) > 0) {
        for (;;) {
            int32_t v17 = i * 4;
            ++i;
            call(f_00134D60, 0x1255FC, i32(v17 + 0x3C4C70));
            if (i >= i32(0x3C4CF0)) break;
        }
    }
    i32(0x3C4C00) = 0;
    i32(0x3C4CF0) = 0;
    return ret(0x3C4C70);
}
DECOMP_PORT(001255A0, kDiffNoResult)

static void decomp_00125648(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = 0;
    while (v8 < 5 && i32(v8 * 0x14 + 0x3C4C08) != self) ++v8;
    if (v8 == 5) call(f_00331DF0, 0x1256B0, 0x3EEF78 /* "get_mode_info: can't find mode %d" */, self);
    return ret(v8 * 0x14 + 0x3C4C08);
}
DECOMP_PORT(00125648, 0)

static void decomp_001256D8(void) {
    int32_t v38;
    int32_t v15;
    int32_t v26;
    int32_t v1 = i32(0x3C93A8);
    int32_t i = 0;
    if (v1 <= 0) {
        v15 = i32(0x3C4CF8);
    } else {
        for (;;) {
            int32_t v9 = i * 0x88;
            ++i;
            int32_t v13 = i32(v9 + 0x3C9420);
            i32(v9 + 0x3C9420) = 0;
            i32(v9 + 0x3C9434) = i32(v9 + 0x3C9434) + v13;
            if (i >= v1) {
                v15 = i32(0x3C4CF8);
                break;
            }
        }
    }
    int32_t v16 = 0;
    if (v15 > 0) {
        v15 = 0x28;
        for (;;) {
            int32_t v21 = v16 * v15;
            int32_t j = 0;
            if (i32(0x3C93A8) <= 0) {
                v26 = v16 + 1;
                v38 = i32(0x3C4CF8);
            } else {
                int32_t v25 = i32(v21 + 0x90004);
                v26 = v16 + 1;
                for (;;) {
                    if (i32(j * 0x88 + 0x3C93B0) == v25) i32(v21 + 0x90024) = 0;
                    ++j;
                    if (j >= i32(0x3C93A8)) {
                        v38 = i32(0x3C4CF8);
                        break;
                    }
                }
            }
            v16 = v26;
            v15 = 0x28;
            if (v16 >= v38) break;
        }
    }
    return ret(v15);
}
DECOMP_PORT(001256D8, kDiffNoResult)

static void decomp_001257C0(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const uint64_t e = arg_pair(4);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v257;
    Num r275;
    Num r348;
    Num r133;
    Num r41 = call_f(f_0029DD80, 0x125840, i32(self + 0x4C), 0);
    int32_t v42 = i32(self + 0x4C);
    f32(frame.sp) = r41;
    Num r46 = call_f(f_0029DD80, 0x125850, v42, 1);
    int32_t v47 = i32(self + 0x4C);
    f32(frame.sp + 4) = r46;
    Num r51 = call_f(f_0029DD80, 0x125860, v47, 2);
    int32_t v52 = i32(self + 0x4C);
    f32(frame.sp + 8) = r51;
    Num r56 = call_f(f_0029DD80, 0x125870, v52, 3);
    int32_t v57 = i32(self + 0x4C);
    f32(frame.sp + 0xC) = r56;
    Num r61 = call_f(f_0029DD80, 0x125880, v57, 4);
    int32_t v62 = i32(self + 0x4C);
    f32(frame.sp + 0x10) = r61;
    Num r66 = call_f(f_0029DD80, 0x125890, v62, 5);
    int32_t v67 = i32(self + 0x4C);
    f32(frame.sp + 0x14) = r66;
    Num r71 = call_f(f_0029DD80, 0x1258A0, v67, 6);
    int32_t v72 = i32(self + 0x4C);
    f32(frame.sp + 0x18) = r71;
    f32(frame.sp + 0x1C) = call_f(f_0029DD80, 0x1258B0, v72, 7);
    Num r77 = f32(frame.sp);
    Num r79 = f32(frame.sp + 0xC);
    Num r80 = f32(frame.sp + 0x10);
    Num r82 = f32(frame.sp + 4);
    Num r84 = f32(frame.sp + 8);
    Num r85 = f32(frame.sp + 0x14);
    Num r95 = call_f(f_0029DC50, 0x1258F8, i32(self + 0x4C), 0);
    Num r101 = call_f(f_0029DC50, 0x125908, i32(self + 0x4C), 1);
    Num r108 = call_f(f_0029DC50, 0x12591C, i32(self + 0x4C), 2);
    Num r114 = call_f(f_0011DC30, 0x12592C, i32(i32(0x3C3A6C) + 0x20));
    Num r120 = call_f(f_0011DC90, 0x12593C, i32(i32(0x3C3A6C) + 0x20));
    Num r126 = r95 + (r101 + r101) + r108 + 20.0f;
    if (!(x0 == 0.0f) && !(x0 == 1.0f)) {
        r133 = -1.0f;
        if (!(x0 < -1.0f)) {
            r133 = 1.0f;
            if (!(1.0f < x0)) {
                Num r136 = x0 * x0;
                if (!(0.0f < x0)) {
                    r133 = r136 * (x0 * -2.0f) - x0 * (x0 * 3.0f);
                } else {
                    r133 = r136 * (x0 * -2.0f) + x0 * (x0 * 3.0f);
                }
            }
        }
    } else {
        r133 = x0;
    }
    Num r155 = r114 - max(r84 + r85, max(r82 + r80, max(r77 + r79, 0.0f)));
    int32_t v166 = i32(self + 0x4C);
    int32_t v168 = 0;
    f32(frame.sp + 0x30) = r155 + 38.0f;
    f32(frame.sp + 0x34) = r155 + 130.0f;
    u64(frame.sp + 0x20) = u64(frame.sp + 0x30);
    Num r172 = r120 + (r126 + (5.0f - r126) * (1.0f - r133));
    Num r182 = r172 + 6.0f + call_f(f_0029DC50, 0x125A80, v166, 7);
    Num r187 = r172 + call_f(f_0029DC50, 0x125AA0, i32(self + 0x4C), 6);
    Num r191 = call_f(f_0029DC50, 0x125AB0, i32(self + 0x4C), 0);
    int32_t v193 = i32(i32(0x3C3A6C) + 4);
    Num r194 = r172 - r191;
    if (v193 != 0) {
        call(f_0029CA40, 0x125ADC, i32(self + 0x4C), 1, r155, r194, Num(0.0f));
        call(f_0029CA40, 0x125AF8, i32(self + 0x4C), 4, Num(r155 + f32(frame.sp + 4)), r194, Num(0.0f));
        if (c == 0) {
            call(f_0011B960, 0x125BB4, i32(0x4396B4), 9, 0x3EF620 /* "LAST LAP" */, Num(1.0f), Num(r155 + 18.0f), Num(r194 + 2.0f));
            v257 = i32(self + 0x4C);
        } else {
            Num r220 = r194 + 2.0f;
            call(f_0011B960, 0x125B38, i32(0x4396B4), 9, 0x3EF608 /* "LAPS TO GO" */, Num(1.0f), Num(r155 + 18.0f), r220);
            int32_t v236 = i32(0x3C3A6C);
            call(f_0011B960, 0x125B74, i32(0x4396B4), 0xA, 0x3EF618, i32(i32(v236 + 0x10) + 8) - i32(i32(v236 + 0x34)) + 1, Num(1.0f), Num(r114 - 18.0f), r220);
            v257 = i32(self + 0x4C);
        }
        v168 = 1;
        call(f_0029DC50, 0x125BC4, v257, 1);
        v193 = result();
        r275 = result_f();
        r194 -= r275;
    }
    if (d != 0) {
        v193 = i8(d);
        if (v193 != 0) {
            int32_t v276 = 2;
            if (e != 0) v276 = i8(e) != 0 ? 1 : v276;
            call(f_0029CA40, 0x125C0C, i32(self + 0x4C), v276, r155, r194, Num(0.0f));
            call(f_0029CA40, 0x125C30, i32(self + 0x4C), v276 + 3, Num(r155 + f32(frame.sp + v276 * 4)), r194, Num(0.0f));
            Num r307 = r194 + 2.0f;
            call(f_0011B960, 0x125C74, i32(0x4396B4), 9, 0x3EF630 /* "BEST LAP" */, Num(1.0f), Num(r155 + 18.0f), r307);
            int32_t v328 = call(f_00175AF0, 0x125C8C, 1, x1);
            call(f_0011B960, 0x125CAC, i32(0x4396B4), 0xA, 0x3EF640, v328, Num(1.0f), Num(r114 - 18.0f), r307);
            ++v168;
            call(f_0029DC50, 0x125CBC, i32(self + 0x4C), v276);
            v193 = result();
            r348 = result_f();
            r194 -= r348;
        }
    }
    if (e != 0) {
        v193 = i8(e);
        if (v193 != 0) {
            call(f_0029CA40, 0x125CEC, i32(self + 0x4C), 2, r155, r194, Num(0.0f));
            call(f_0029CA40, 0x125D08, i32(self + 0x4C), 5, Num(r155 + f32(frame.sp + 8)), r194, Num(0.0f));
            Num r375 = r194 + 2.0f;
            call(f_0011B960, 0x125D54, i32(0x4396B4), 9, 0x3EF640, e, Num(1.0f), Num(r155 + 18.0f), r375);
            int32_t v395 = call(f_00175AF0, 0x125D64, 1, x2);
            call(f_0011B960, 0x125D84, i32(0x4396B4), 0xA, 0x3EF640, v395, Num(1.0f), Num(r114 - 18.0f), r375);
            v193 = call(f_0029DC50, 0x125D90, i32(self + 0x4C), 2);
            ++v168;
        }
    }
    if (v168 != 0) {
        call(f_0029CA40, 0x125DBC, i32(self + 0x4C), 0, r155, r172, Num(0.0f));
        call(f_0029CA40, 0x125DD8, i32(self + 0x4C), 3, Num(r155 + f32(frame.sp)), r172, Num(0.0f));
        call(f_0029CA40, 0x125E04, i32(self + 0x4C), 6, Num(f32(frame.sp + 0x20) - f32(frame.sp + 0x18) * 0.5f), r187, Num(0.0f));
        call(f_0029CA40, 0x125E28, i32(self + 0x4C), 6, Num(f32(frame.sp + 0x24) - f32(frame.sp + 0x18) * 0.5f), r187, Num(0.0f));
        call(f_0029CA40, 0x125E4C, i32(self + 0x4C), 7, Num(f32(frame.sp + 0x20) - f32(frame.sp + 0x1C) * 0.5f), r182, Num(0.0f));
        v193 = call(f_0029CA40, 0x125E70, i32(self + 0x4C), 7, Num(f32(frame.sp + 0x24) - f32(frame.sp + 0x1C) * 0.5f), r182, Num(0.0f));
    }
    return ret(v193);
}
DECOMP_PORT(001257C0, kDiffNoResult)

static void decomp_00125EC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_003A7068, self, 0x3EF648 /* "preferred_dash%d" */, b);
}
DECOMP_PORT(00125EC8, 0)

static void decomp_00125ED8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r83;
    int32_t v10 = i32(0x3C3A6C);
    i32(self + 0xC) = 0;
    int32_t v13 = i32(v10 + 0xC);
    i32(self) = 0x3EFAC8;
    int32_t v15 = call(f_00125388, 0x125F14, i32(v13 + 0x40));
    int32_t v18 = i32(v15 + 0x20);
    int32_t v26 = call_at(i32(i32(v18) + 0x18), 0x125F34, v18, 0x3EF660 /* "shortcut_side" */, 0x3EF670 /* "right" */);
    i32(self + 0x28) = call(f_003A72D8, 0x125F44, v26, 0x3EF678 /* "left" */) == 0;
    i32(self + 0x38) = call(f_0029C778, 0x125F58, 0x3EF680 /* "flags-bl.art" */);
    i32(self + 0x3C) = call(f_0029C778, 0x125F68, 0x3EF690 /* "flags-ch.art" */);
    i32(self + 0x40) = call(f_0029C778, 0x125F78, 0x3EF6A0 /* "flags-wh.art" */);
    i32(self + 0x44) = call(f_0029C778, 0x125F88, 0x3EF6B0 /* "flags-gr.art" */);
    i32(self + 0x48) = call(f_0029C778, 0x125F98, 0x3EF6C0 /* "flags-yl.art" */);
    i32(self + 0x4C) = call(f_0029C778, 0x125FA8, 0x3EF6D0 /* "race_info.art" */);
    i32(self + 0x50) = call(f_0029C778, 0x125FB8, 0x3EF6E0 /* "stoplight.art" */);
    if (call(f_0012A270, 0x125FC0) < 3) {
        r83 = -9.0f;
        i32(self + 0x54) = call(f_0029C778, 0x125FF8, 0x3EF700 /* "shortcut.art" */);
    } else {
        r83 = -7.0f;
        i32(self + 0x54) = call(f_0029C778, 0x125FD8, 0x3EF6F0 /* "shortcut2.art" */);
    }
    f32(self + 0x60) = -1.0f;
    f32(self + 0x64) = r83;
    i32(self + 0x58) = call(f_0029C778, 0x126020, 0x3EF710 /* "skull.art" */);
    i32(self + 0x5C) = call(f_0029C778, 0x126030, 0x3EF720 /* "skull2.art" */);
    int32_t v101 = call(f_00119078, 0x126038);
    if (v101 == 0) {
        f32(self + 8) = f32(0x3F0FF4);
        i32(self + 4) = b;
    } else {
        f32(self + 8) = f32(v101 + 0x130);
        call(f_00118970, 0x12604C, v101);
        i32(self + 4) = b;
    }
    i32(self + 0x6C) = 0;
    call(f_00137750, 0x12607C, 5, 0x3EF730 /* "units" */, self + 0x6C);
    call(f_00128860, 0x126084, self);
    return ret(self);
}
DECOMP_PORT(00125ED8, 0)

static void decomp_001260A0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3EFAC8;
    call(f_0029C968, 0x1260CC, i32(self + 0x40));
    i32(self + 0x40) = 0;
    call(f_0029C968, 0x1260D8, i32(self + 0x38));
    i32(self + 0x38) = 0;
    call(f_0029C968, 0x1260E4, i32(self + 0x3C));
    i32(self + 0x3C) = 0;
    call(f_0029C968, 0x1260F0, i32(self + 0x44));
    i32(self + 0x44) = 0;
    call(f_0029C968, 0x1260FC, i32(self + 0x48));
    i32(self + 0x48) = 0;
    call(f_0029C968, 0x126108, i32(self + 0x58));
    i32(self + 0x58) = 0;
    call(f_0029C968, 0x126114, i32(self + 0x5C));
    i32(self + 0x5C) = 0;
    call(f_0029C968, 0x126120, i32(self + 0x4C));
    i32(self + 0x4C) = 0;
    call(f_0029C968, 0x12612C, i32(self + 0x50));
    i32(self + 0x50) = 0;
    call(f_0029C968, 0x126138, i32(self + 0x54));
    i32(self + 0x54) = 0;
    return tail(frame, f_00107D00, self, b);
}
DECOMP_PORT(001260A0, 0)

static void decomp_00126158(void) {
    const int32_t self = arg(0);
    Num r25;
    int32_t v27;
    int32_t v5;
    int32_t v7;
    if (i32(self + 0xC) == 0) {
        r25 = f32(i32(i32(0x3C3A6C) + 0x10) + 0x18);
        v27 = 0;
        if (0.25f < r25 && r25 < 10.0f) {
            v27 = 1;
        } else {
            v7 = i32(0x3C3A6C);
            if (!(99.0f < r25)) goto L126210;
            v27 = 1;
        }
        v7 = i32(0x3C3A6C);
L126210:
        if (v27 != 0 && (((i32(i32(v7 + 0x30) + 0x280) >> 5) ^ 1) & 1) != 0) return tail(f_00115AD0, 0x15, -1);
    } else {
        v5 = i32(0x3C3A6C);
        v7 = i32(v5 + 0x10);
        if (f32(v5 + 0x14) - f32(v7 + 0x10) < f32(0x3FA270) - 0.25f) return tail(f_00115AD0, 0x15, -1);
    }
    return ret(v7);
}
DECOMP_PORT(00126158, 0)

static void decomp_00126248(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    int32_t v68;
    int32_t v6;
    int32_t v70;
    int32_t v71;
    int32_t v72;
    uint64_t v73;
    int32_t v14;
    Num r15;
    int32_t v78;
    Num r17;
    int32_t v80;
    int32_t v85;
    int32_t v24;
    int32_t v88;
    int32_t v92;
    Num r93;
    int32_t v31;
    int32_t v33;
    int32_t v105;
    int32_t v107;
    int32_t v47;
    int32_t v111;
    int32_t v113;
    int32_t v50;
    int32_t v53;
    int32_t v118;
    int32_t v56;
    int32_t v62;
    int32_t v63;
    v6 = 1;
    i8(frame.sp + 0x40) = 0;
    v14 = i32(0x3C3A6C);
    i8(frame.sp + 0x80) = 0;
    r15 = 0.0f;
    r17 = 0.0f;
    if (i32(v14 + 8) != 1) {
        v24 = u16(0x3EF740);
        u64(frame.sp) = u64(0x3EF738 /* "Lap  Info" */);
        i16(frame.sp + 8) = v24;
        if (0.1f < f32(i32(v14 + 0x34) + 0xC)) {
            v31 = u16(0x3EF74C);
            i32(frame.sp + 0x40) = i32(0x3EF748 /* "Best:" */);
            i16(frame.sp + 0x44) = v31;
            r17 = f32(i32(v14 + 0x34) + 0xC);
        }
    }
    v33 = i32(0x3C3A6C);
    if (0.1f < f32(i32(v33 + 0x34) + 0x10)) {
        if (i32(v33 + 8) == 1) {
            v47 = i32(0x3C3A6C);
            if (i32(i32(v33 + 0x10) + 8) < 2) goto L126358;
        }
        v50 = u16(0x3EF754);
        i32(frame.sp + 0x80) = i32(0x3EF750 /* "LAST:" */);
        i16(frame.sp + 0x84) = v50;
        r15 = f32(i32(v33 + 0x34) + 0x10);
    }
    v47 = i32(0x3C3A6C);
L126358:
    v53 = i32(v47 + 0x34);
    v56 = i32(v47 + 8);
    if (i32(v53 + 0x50) != 3) {
        if (v56 != 1) {
            v78 = i32(v47 + 0x10);
            v80 = i32(v78 + 8);
            if (i32(v53) != v80) {
                v85 = i32(0x3C3A6C);
                if (i32(v78) < v80) goto L126440;
            }
            v6 = 0;
            v88 = u16(0x3EF798);
            u64(frame.sp) = u64(0x3EF790 /* "LAST  LAP" */);
            i16(frame.sp + 8) = v88;
        } else {
            u64(frame.sp) = u64(0x3EF788 /* "QUALIFY" */);
        }
    } else if (v56 == 1) {
        v68 = u16(0x3EF770);
        v70 = u8(0x3EF786);
        v71 = i32(0x3EF780 /* " TIME:" */);
        v72 = u16(0x3EF784);
        v73 = u64(0x3EF778 /* "QUALIFY  TIME:" */);
        u64(frame.sp) = u64(0x3EF768 /* "LAP  INFO" */);
        i16(frame.sp + 8) = v68;
        u64(frame.sp + 0x40) = v73;
        i32(frame.sp + 0x48) = v71;
        i16(frame.sp + 0x4C) = v72;
        i8(frame.sp + 0x4E) = v70;
        r17 = f32(i32(v47 + 0x34) + 0xC);
    } else {
        v62 = u8(0x3EF762);
        v63 = u16(0x3EF760);
        u64(frame.sp) = u64(0x3EF758 /* "RACE  OVER" */);
        i16(frame.sp + 8) = v63;
        i8(frame.sp + 0xA) = v62;
    }
    v85 = i32(0x3C3A6C);
L126440:
    v92 = 0;
    if (i32(i32(v85 + 0xC) + 0x24) == 4) {
        r93 = f32(self + 8);
        if (call(f_0039BD40, 0x126460, r93) == 0) v92 = call(f_0039BC30, 0x126470, r93) != 0;
        if (v92 != 0) {
            r17 = f32(self + 8);
            v105 = u8(0x3EF7A4);
            i32(frame.sp + 0x40) = i32(0x3EF7A0 /* "PRO:" */);
            i8(frame.sp + 0x44) = v105;
        }
    }
    v107 = call(f_001287A8, 0x12649C);
    v111 = i32(0x3C3A6C);
    if (v107 != 0) {
        v113 = i32(v111 + 0x34);
        if (i32(v113 + 0x50) != 3) {
            r17 = f32(v113 + 8);
        } else {
            r17 = f32(v113 + 0x10);
        }
        v118 = i32(0x3EF7B0 /* "AP:" */);
        u64(frame.sp + 0x40) = u64(0x3EF7A8 /* "TIMED  LAP:" */);
        i32(frame.sp + 0x48) = v118;
    }
    return ret(call(f_001257C0, 0x1264F8, self, kKeep, v6, frame.sp + 0x40, frame.sp + 0x80, Num(f32(self + 0x34)), r17, r15));
}
DECOMP_PORT(00126248, kDiffNoResult)

static void decomp_00126520(void) {
    const int32_t self = arg(0);
    Num r7;
    int32_t v5 = i32(i32(0x3C3A6C) + 0x34);
    if (i32(v5 + 0x50) != 3) {
        r7 = f32(v5 + 8);
    } else {
        r7 = f32(v5 + 0x10);
    }
    return tail(f_001257C0, self, kKeep, 0, 0x3EF7B8 /* "TIMED  LAP" */, 0x3EF7C8, Num(f32(self + 0x34)), r7, Num(0.0f));
}
DECOMP_PORT(00126520, kDiffNoResult)

static void decomp_00126570(void) {
    Frame frame(0x2A0);
    const int32_t self = arg(0);
    int32_t v24;
    int32_t v25;
    int32_t v27;
    int32_t v30;
    Num r287;
    int32_t v35;
    Num r291;
    Num r297;
    int32_t v45;
    Num r301;
    int32_t v49;
    Num r56;
    int32_t v57;
    int32_t v61;
    Num r320;
    Num r69;
    Num r70;
    int32_t v72;
    Num r336;
    Num r337;
    int32_t v85;
    Num r88;
    Num r345;
    Num r349;
    Num r107;
    Num r375;
    int32_t v135;
    int32_t v136;
    int32_t v148;
    int32_t v159;
    int32_t v169;
    int32_t v180;
    int32_t v200;
    int32_t v212;
    int32_t v216;
    int32_t v217;
    uint64_t v220;
    uint64_t v221;
    uint64_t v222;
    int32_t v223;
    int32_t v224;
    uint64_t v226;
    uint64_t v228;
    uint64_t v229;
    uint64_t v230;
    int32_t v231;
    uint64_t v234;
    Num r237;
    Num r245;
    int32_t v247;
    int32_t v248;
    Num r250;
    v24 = i32(0x3C3A6C);
    v25 = i32(v24 + 8);
    if (v25 == 2) {
        v27 = i32(v24 + 0x34);
        if (i32(v27 + 0x60) != 0) {
            v30 = i32(v27 + 0x64) == 0 ? 7 : 8;
        } else {
            v30 = i32(i32(v24 + 0x10) + 0x20);
        }
        v35 = i32(0x3C3A6C);
        if (i32(self + 0xC) != 0 && f32(v35 + 0x14) - f32(i32(v35 + 0x10) + 0x10) < f32(0x3FA270)) v30 = 5;
        v45 = (uint32_t)v30 < (uint32_t)9;
        if (v30 != i32(self + 0x18)) {
            i32(self + 0x18) = v30;
            f32(self + 0x30) = 1.0f;
            if (v45 != 0) {
                v49 = v30;
                if (v49 == 0) {
                    r56 = 8.0f;
                    i32(self + 0x24) = 1;
                    goto L1266CC;
                }
                if (v49 != 2 && v49 != 6) {
                    if (v49 != 4) {
                        r56 = 5000.0f;
                        v57 = i32(0x3C3A6C);
                        goto L1266D0;
                    }
                    r56 = -1.0f;
                    v61 = i32(i32(0x3C3A6C) + 8);
                    i32(self + 0x24) = 1;
                    if (v61 == 1) goto L1266CC;
                    r56 = 8.0f;
                    v57 = i32(0x3C3A6C);
                    goto L1266D0;
                }
            }
            r56 = -1.0f;
L1266CC:
            v57 = i32(0x3C3A6C);
L1266D0:
            f32(self + 0x20) = f32(v57 + 0x14) + r56;
        }
        r69 = f32(self + 0x20);
        r70 = f32(i32(0x3C3A6C) + 0x14);
        v25 = 5;
        if (r70 < r69) {
            v72 = i32(self + 0x18);
            if (v72 == v25) {
                v25 = 5;
                if (i32(self + 0x24) == 0) goto L126D08;
            }
            if (!(r69 - 0.35f < r70)) {
                v85 = frame.sp + 0x120;
                if (!(0.0f < f32(self + 0x30))) goto L1267E8;
                v85 = frame.sp + 0x120;
                if (!(0.0f < call_f(f_002114B0, 0x1267AC))) goto L1267E8;
                r107 = call_f(f_002114B0, 0x1267C4);
                f32(self + 0x30) = max(0.0f, f32(self + 0x30) - r107 * 2.857143f);
            } else {
                v85 = frame.sp + 0x120;
                if (!(0.0f < call_f(f_002114B0, 0x12673C))) goto L1267E8;
                r88 = call_f(f_002114B0, 0x12675C);
                f32(self + 0x30) = min(1.0f, f32(self + 0x30) + r88 * 2.857143f);
            }
            v85 = frame.sp + 0x120;
L1267E8:
            call(f_003A5FD0, 0x1267F8, v85, 0, 0x10);
            i32(frame.sp + 0x12C) = i32(self + 0x44);
            i32(frame.sp + 0x128) = 0x3EF7C8;
            i32(frame.sp + 0x120) = 1;
            i32(frame.sp + 0x124) = 0x3EF7D0 /* "Green Flag" */;
            call(f_003A5FD0, 0x126838, frame.sp + 0x130, 0, 0x10);
            v135 = v85;
            v136 = i32(self + 0x48);
            i32(frame.sp + 0x134) = 0x3EF7E0 /* "Yellow Flag" */;
            i32(frame.sp + 0x13C) = v136;
            i32(frame.sp + 0x138) = 0x3EF7F0 /* "Caution" */;
            i32(frame.sp + 0x130) = 3;
            call(f_003A5FD0, 0x126870, frame.sp + 0x140, 0, 0x10);
            v148 = i32(self + 0x48);
            i32(frame.sp + 0x148) = 0x3EF808 /* "All cars stop" */;
            i32(frame.sp + 0x140) = 5;
            i32(frame.sp + 0x144) = 0x3EF7F8 /* "Red Flag" */;
            i32(frame.sp + 0x14C) = v148;
            call(f_003A5FD0, 0x1268A8, frame.sp + 0x150, 0, 0x10);
            v159 = i32(self + 0x3C);
            i32(frame.sp + 0x158) = 0x3EF7C8;
            i32(frame.sp + 0x154) = 0x3EF818 /* "Checkered" */;
            i32(frame.sp + 0x15C) = v159;
            call(f_003A5FD0, 0x1268D0, frame.sp + 0x160, 0, 0x10);
            v169 = i32(self + 0x40);
            i32(frame.sp + 0x168) = 0x3EF838 /* "One lap to go!" */;
            i32(frame.sp + 0x160) = 4;
            i32(frame.sp + 0x164) = 0x3EF828 /* "White Flag" */;
            i32(frame.sp + 0x16C) = v169;
            call(f_003A5FD0, 0x126908, frame.sp + 0x170, 0, 0x10);
            v180 = i32(self + 0x48);
            i32(frame.sp + 0x174) = 0x3EF7E0 /* "Yellow Flag" */;
            i32(frame.sp + 0x170) = 3;
            i32(frame.sp + 0x178) = 0x3EF848 /* "Get ready" */;
            i32(frame.sp + 0x17C) = v180;
            call(f_003A5FD0, 0x126934, frame.sp + 0x180, 0, 0x10);
            i32(frame.sp + 0x180) = 7;
            i32(frame.sp + 0x184) = 0x3EF858 /* "this is a bug" */;
            i32(frame.sp + 0x188) = 0x3EF868 /* "You win 10 cents" */;
            call(f_003A5FD0, 0x126964, frame.sp + 0x190, 0, 0x10);
            v200 = i32(self + 0x38);
            i32(frame.sp + 0x198) = 0x3EF890 /* "Go to your pit" */;
            i32(frame.sp + 0x19C) = v200;
            i32(frame.sp + 0x190) = 2;
            i32(frame.sp + 0x194) = 0x3EF880 /* "Black Flag" */;
            call(f_003A5FD0, 0x12699C, frame.sp + 0x1A0, 0, 0x10);
            v212 = i32(self + 0x38);
            i32(frame.sp + 0x1A0) = 2;
            v216 = frame.sp + 0x90;
            i32(frame.sp + 0x1A4) = 0x3EF880 /* "Black Flag" */;
            v217 = v85;
            i32(frame.sp + 0x1A8) = 0x3EF8A0 /* "You must pit" */;
            i32(frame.sp + 0x1AC) = v212;
            for (;;) {
                v220 = u64(v217 + 8);
                v221 = u64(v217 + 0x10);
                v222 = u64(v217 + 0x18);
                u64(v216) = u64(v217);
                u64(v216 + 8) = v220;
                u64(v216 + 0x10) = v221;
                u64(v216 + 0x18) = v222;
                v217 += 0x20;
                v216 += 0x20;
                if (v217 == frame.sp + 0x1A0) {
                    v223 = frame.sp + 0x90;
                    v224 = frame.sp;
                    v226 = u64(v217 + 8);
                    u64(v216) = u64(v217);
                    u64(v216 + 8) = v226;
                    for (;;) {
                        v228 = u64(v223 + 8);
                        v229 = u64(v223 + 0x10);
                        v230 = u64(v223 + 0x18);
                        u64(v224) = u64(v223);
                        u64(v224 + 8) = v228;
                        u64(v224 + 0x10) = v229;
                        u64(v224 + 0x18) = v230;
                        v223 += 0x20;
                        v224 += 0x20;
                        if (v223 == frame.sp + 0x110) {
                            v231 = i32(self + 0x44);
                            v234 = u64(v223 + 8);
                            u64(v224) = u64(v223);
                            u64(v224 + 8) = v234;
                            r237 = call_f(f_0029DD80, 0x126A84, v231, 0);
                            r245 = call_f(f_0029DC50, 0x126A9C, i32(self + 0x44), 0);
                            v247 = i32(0x3C3A6C);
                            v248 = i32(v247 + 0x18);
                            r250 = 105.0f / r237 * r245;
                            if (v248 < 2) {
                                r336 = call_f(f_0011DC30, 0x126BD0, i32(v247 + 0x20));
                                r337 = f32(self + 0x30);
                                if (!(r337 == 0.0f) && !(r337 == 1.0f)) {
                                    r345 = -1.0f;
                                    if (!(r337 < -1.0f)) {
                                        r345 = 1.0f;
                                        if (!(1.0f < r337)) {
                                            r349 = r337 * r337;
                                            if (!(0.0f < r337)) {
                                                r345 = r349 * (r337 * -2.0f) - r337 * (r337 * 3.0f);
                                            } else {
                                                r345 = r349 * (r337 * -2.0f) + r337 * (r337 * 3.0f);
                                            }
                                        }
                                    }
                                } else {
                                    r345 = r337;
                                }
                                r375 = call_f(f_0011DBF0, 0x126CC0, i32(i32(0x3C3A6C) + 0x20));
                                call(f_0011C730, 0x126D00, i32(frame.sp + i32(self + 0x18) * 0x10 + 0xC), 0, Num(r336 - 105.0f + r345 * 105.0f), Num(r375 + r250 * 0.5f), Num(105.0f), Num(r250 - 20.0f));
                                v72 = i32(self + 0x18);
                            } else {
                                if (i32(v247 + 0x20) != v248 - 1) {
                                    v72 = i32(self + 0x18);
                                } else {
                                    call(f_00211398, 0x126AE0, 0, 1, frame.sp + 0x1B0, frame.sp + 0x1B4, frame.sp + 0x1B8, frame.sp + 0x1BC);
                                    call(f_0034FAF0, 0x126B14, v135, i32(frame.sp + 0x1B0), i32(frame.sp + 0x1B4), i32(frame.sp + 0x1B8), i32(frame.sp + 0x1BC));
                                    call(f_0034E530, 0x126B2C, Num(1.0f), Num(1000.0f), Num(1.4396001f));
                                    r287 = call_f(f_0011DBE0, 0x126B34);
                                    r291 = call_f(f_0011DBD0, 0x126B3C);
                                    r297 = call_f(f_0011DBB0, 0x126B4C);
                                    r301 = call_f(f_0011DBC0, 0x126B54);
                                    call(f_0011C730, 0x126B88, i32(frame.sp + i32(self + 0x18) * 0x10 + 0xC), 0, Num((r287 + r291 - 105.0f) * 0.5f), Num((r297 + r301 + r250) * 0.5f), Num(105.0f), r250);
                                    r320 = 0.8262564f;
                                    if (i32(i32(0x3C3A6C) + 0x1C) < 3) r320 = 1.4396001f;
                                    call(f_0034E530, 0x126BB4, Num(1.0f), Num(1000.0f), r320);
                                    call(f_0034D840, 0x126BC0, v85, 2);
                                    v72 = i32(self + 0x18);
                                }
                            }
                            v25 = 5;
                            goto L126D08;
                        }
                    }
                }
            }
L126D08:
            if (v72 == v25) {
                v25 = i32(0x3C3A6C);
                if ((i32(i32(v25 + 0x30) + 0x280) & 0x20) == 0) v25 = call(f_00116AC8, 0x126D30);
            }
        }
    }
    return ret(v25);
}
DECOMP_PORT(00126570, kDiffNoResult)

static void decomp_00126D80(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v4;
    Num r69;
    int32_t v10;
    int32_t v11;
    int32_t v13;
    int32_t v14;
    int32_t v15;
    Num r82;
    int32_t v22;
    int32_t v86;
    int32_t v24;
    int32_t v25;
    Num r93;
    int32_t v35;
    int32_t v36;
    Num r44;
    Num r115;
    v4 = 0;
    v10 = i32(0x3C3A6C);
    v11 = i32(v10 + 0x34);
    v13 = i32(v10 + 8);
    v14 = i32(v11);
    v15 = i32(i32(v10 + 0x10) + 8);
    if (v13 == 1) v4 = v14 < 1 ? 0 : v13;
    v22 = 0;
    if (!(1.0f < f32(v11 + 0x10))) {
        v24 = i32(0x3C3A6C);
        if (v14 == v15) goto L126DFC;
        if (v4 == 0) {
            v25 = i32(v24 + 0x10);
            goto L126E24;
        }
    }
    v24 = i32(0x3C3A6C);
L126DFC:
    if (f32(i32(v24 + 0x34) + 8) < 5.0f) {
        v22 = 1;
        goto L126E40;
    }
    v24 = i32(0x3C3A6C);
    v25 = i32(v24 + 0x10);
L126E24:
    if (i32(v25 + 8) >= i32(i32(v24 + 0x34))) {
        v35 = i32(self + 0x2C);
        goto L126E44;
    }
    v22 = 1;
L126E40:
    v35 = i32(self + 0x2C);
L126E44:
    v36 = 2;
    if (v35 != 0) {
        if (v35 != v36) {
            if (v22 != 0) {
                v86 = self;
                if (0.0f < f32(self + 0x34)) {
                    v86 = self;
                    if (0.0f < call_f(f_002114B0, 0x126F70)) {
                        r93 = call_f(f_002114B0, 0x126F88);
                        f32(self + 0x34) = max(0.0f, f32(self + 0x34) - r93 * 2.857143f);
                        v86 = self;
                    }
                }
                return tail(frame, f_00126248, v86);
            }
            if (0.0f < call_f(f_002114B0, 0x126FC8)) {
                r115 = call_f(f_002114B0, 0x126FE8);
                f32(self + 0x34) = min(1.0f, f32(self + 0x34) + r115 * 2.857143f);
            }
            v36 = call(f_00126248, 0x12701C, self);
            r82 = f32(self + 0x34);
        } else {
            if (0.0f < call_f(f_002114B0, 0x126EE8)) {
                r69 = call_f(f_002114B0, 0x126F08);
                f32(self + 0x34) = min(1.0f, f32(self + 0x34) + r69 * 2.857143f);
            }
            v36 = call(f_00126520, 0x126F3C, self);
            r82 = f32(self + 0x34);
        }
        if (r82 == 1.0f) i32(self + 0x2C) = 0;
    } else {
        if (v22 == 0) {
            f32(self + 0x34) = 1.0f;
        } else {
            if (0.0f < call_f(f_002114B0, 0x126E60)) {
                r44 = call_f(f_002114B0, 0x126E78);
                f32(self + 0x34) = max(0.0f, f32(self + 0x34) - r44 * 2.857143f);
            }
            call(f_00126248, 0x126EA0, self);
            v36 = 1;
            if (f32(self + 0x34) == 0.0f) i32(self + 0x2C) = v36;
        }
    }
    return ret(v36);
}
DECOMP_PORT(00126D80, kDiffNoResult)

static void decomp_00127050(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    int32_t v260;
    int32_t v262;
    int32_t v15;
    int32_t v16;
    int32_t v18;
    int32_t v276;
    int32_t v30;
    int32_t v286;
    int32_t v288;
    int32_t v299;
    int32_t v304;
    int32_t v305;
    int32_t v51;
    int32_t v57;
    int32_t v60;
    Num r61;
    Num r68;
    int32_t v325;
    Num r80;
    int32_t v342;
    int32_t v96;
    uint64_t v118;
    uint64_t v119;
    uint64_t v121;
    int32_t v384;
    int32_t v385;
    Num r390;
    int32_t v394;
    int32_t v143;
    int32_t v397;
    int32_t v145;
    int32_t v146;
    Num r402;
    Num r403;
    int32_t v149;
    int32_t v150;
    int32_t v407;
    int32_t v156;
    int32_t v157;
    int32_t v158;
    Num r412;
    int32_t v161;
    int32_t v163;
    int32_t v165;
    Num r422;
    int32_t v172;
    int32_t v433;
    int32_t v178;
    int32_t v440;
    int32_t v445;
    int32_t v207;
    int32_t v209;
    int32_t v215;
    int32_t v223;
    int32_t v242;
    Num r246;
    v15 = i32(0x3C3A6C);
    v16 = i32(v15 + 0x24);
    if (v16 != 0) {
        v18 = i32(v15 + 0x28);
        if (v18 == i32(self + 0x1C)) {
            i32(self + 0x1C) = v18;
        } else {
            call_at(i32(i32(self) + 0x14), 0x1270B4, self);
            v15 = i32(0x3C3A6C);
            i32(self + 0x1C) = i32(v15 + 0x28);
        }
        v30 = 0;
        if ((i32(v15 + 0x24) & 0x100) != 0) {
            call(f_00126570, 0x1270D8, self);
            v30 = 0;
        }
        if (call(f_002112B8, 0x1270E4, -1) == 0 || (call(f_002112B8, 0x1270F4, -1) == 9 && i32(0x3CE980) != 0) || call(f_001D4DC8, 0x127114) != 0) {
            v51 = call(f_002112E8, 0x127124, -1);
            v30 = v51 == i32(i32(0x3C3A6C) + 0x28);
        }
        v57 = i32(0x3C3A6C);
        if (v30 == 0) {
            if ((i32(v57 + 0x24) & 8) == 0) {
                v143 = i32(v57 + 0x24);
                goto L1272D8;
            }
            v60 = i32(v57 + 0x30);
            r61 = f32(self + 0x14);
            f32(self + 0x10) = f32(v60 + 0x34);
            r68 = f32(v60 + 0x4C);
            r80 = r61 + (r68 - r61) * max(0.05f, min(abs(r61 - r68) * 0.044444446f, 1.0f));
            f32(self + 0x14) = r80;
            if (i32(self + 0x6C) == 0) {
                call(f_0011DEE0, 0x12721C, 0x3EF8E0 /* "MPH" */, to_int(max(r80 * 2.25f, 0.0f)), 0, 2, Num(1.0f));
                v96 = i32(0x3C3A6C);
            } else {
                call(f_0011DEE0, 0x1271E4, 0x3EF8D8 /* "KPH" */, to_int(max(r80 * 3.6f, 0.0f)), 0, 2, Num(1.0f));
                v96 = i32(0x3C3A6C);
            }
            v57 = i32(0x3C3A6C);
            if (i32(v96 + 0x18) == 1) {
                v118 = u64(0x3EF940);
                v119 = u64(0x3EF948);
                u64(frame.sp) = u64(0x3EF938);
                u64(frame.sp + 8) = v118;
                u64(frame.sp + 0x10) = v119;
                v121 = u64(0x3EF958);
                u64(frame.sp + 0x18) = u64(0x3EF950);
                u64(frame.sp + 0x20) = v121;
                call(f_003A7068, 0x1272B4, frame.sp + 0x30, 0x3EF960 /* "%s GEAR" */, i32(frame.sp + i32(i32(v96 + 0x30) + 0x48) * 4 + 4), 0x3EF938);
                call(f_0011DEE0, 0x1272D0, frame.sp + 0x30, 0, 0, 1, Num(1.0f));
                v57 = i32(0x3C3A6C);
            }
        }
        v143 = i32(v57 + 0x24);
L1272D8:
        v145 = i32(0x3C3A6C);
        if ((v143 & 2) != 0) {
            v146 = call(f_00213260, 0x1272EC);
            v149 = i32(0x3C3A6C);
            v150 = v146;
            v156 = i32(i32(v149 + 0xC) + 0x14) == 0x82118;
            if (v156 == 0) {
                v178 = i32(0x3C3A6C);
            } else {
                v157 = i32(v149 + 0x34);
                v158 = call(f_00213260, 0x12731C);
                v161 = i32(0x3C3A6C);
                v163 = i32(v157 + 4);
                v165 = i32(i32(v161 + 0x34));
                v150 = v163 >= v158 - (1 < v165 ? v165 : 1) + 1 ? v163 : v158 - (1 < v165 ? v165 : 1) + 1;
                v172 = 0;
                if (v156 == 0) {
                    v178 = i32(0x3C3A6C);
                } else {
                    if (i32(i32(v161 + 0x10)) > 0) v172 = v150 == i32(i32(v161 + 0x34) + 4);
                    v178 = i32(0x3C3A6C);
                    if (v172 != 0) {
                        call(f_0011DF78, 0x12739C, 0x3EF968 /* "POS" */, i32(i32(v178 + 0x34) + 4), v150, 5, Num(1.0f));
                        v145 = i32(0x3C3A6C);
                        goto L1273C8;
                    }
                }
            }
            call(f_0011DF78, 0x1273C4, 0x3EF968 /* "POS" */, i32(i32(v178 + 0x34) + 4), v150, 4, Num(1.0f));
            v145 = i32(0x3C3A6C);
        }
L1273C8:
        if ((i32(v145 + 0x24) & 1) != 0) {
            v207 = i32(i32(v145 + 0x34));
            v209 = 1 < v207 ? v207 : 1;
            if (i32(v145 + 4) != 0) {
                v215 = i32(i32(v145 + 0x10) + 8);
                call(f_0011DF78, 0x127420, 0x3EF970 /* "LAP" */, v215 >= v209 ? v209 : v215, v215, 4, Num(1.0f));
                v223 = i32(0x3C3A6C);
                goto L12745C;
            }
            call(f_003A7068, 0x12743C, frame.sp, 0x3EF978 /* "LAP %d" */, v209);
            call(f_0011DF78, 0x127458, frame.sp, 0, 0, 1, Num(1.0f));
        }
        v223 = i32(0x3C3A6C);
L12745C:
        if ((i32(v223 + 0x24) & 0x10) == 0) {
            v276 = i32(0x3C3A6C);
        } else {
            v242 = i32(v223 + 0x30);
            r246 = f32(v242 + 0x254);
            v260 = to_int((1.0f - f32(v242 + 0x24C)) * 100.0f);
            v262 = to_int((1.0f - f32(v242 + 0x250)) * 100.0f);
            if (call(f_002DE250, 0x1274C8) == 0) {
                call(f_0011DF78, 0x127504, 0x3EF980 /* "DAMAGE" */, v260, v262, 6, Num(1.0f));
                v276 = i32(0x3C3A6C);
            } else {
                call(f_0011DE40, 0x1274E8, 0x3EF980 /* "DAMAGE" */, v260, v262, to_int((1.0f - r246) * 100.0f), 7, Num(1.0f));
                v276 = i32(0x3C3A6C);
            }
        }
        v286 = i32(0x3C3A6C);
        if ((i32(v276 + 0x24) & 0x20) != 0) {
            v288 = call(f_00211420, 0x127520);
            v299 = 3;
            v304 = i32(i32(0x3C3A6C) + 0x20) * 0xE4 + v288 + 0x88;
            v305 = i32(v304);
            for (;;) {
                if (v305 < 0) {
                    v325 = i32(v304 + 0x18);
                } else if ((uint32_t)(i32(v304 + 0x14) - 0xA) >= (uint32_t)3) {
                    call(f_0011DF78, 0x1275E8, 0x3EF980 /* "DAMAGE" */, to_int((1.0f - f32(v304 + 8)) * 100.0f), to_int((1.0f - f32(v304 + 0xC)) * 100.0f), 8, Num(1.0f));
                    v325 = i32(v304 + 0x18);
                } else {
                    call(f_0011DF78, 0x1275A8, 0x3EF988 /* "KILLED" */, to_int((1.0f - f32(v304 + 8)) * 100.0f), to_int((1.0f - f32(v304 + 0xC)) * 100.0f), 8, Num(1.0f));
                    v325 = i32(v304 + 0x18);
                }
                v342 = v304 + 0x18;
                if (v325 >= 0) {
                    if ((uint32_t)(i32(v342 + 0x14) - 0xA) < (uint32_t)3) {
                        call(f_0011DF78, 0x12763C, 0x3EF988 /* "KILLED" */, to_int((1.0f - f32(v342 + 8)) * 100.0f), to_int((1.0f - f32(v342 + 0xC)) * 100.0f), 8, Num(1.0f));
                        v304 += 0x30;
                        goto L127680;
                    }
                    call(f_0011DF78, 0x12767C, 0x3EF980 /* "DAMAGE" */, to_int((1.0f - f32(v342 + 8)) * 100.0f), to_int((1.0f - f32(v342 + 0xC)) * 100.0f), 8, Num(1.0f));
                }
                v304 += 0x30;
L127680:
                v299 -= 2;
                if (v299 < 0) {
                    v286 = i32(0x3C3A6C);
                    break;
                }
                v305 = i32(v304);
            }
        }
        if ((i32(v286 + 0x24) & 0x400) != 0) {
            v384 = i32(0x3C3A6C);
            if (i32(v286 + 0x1C) != 1) goto L127788;
            v385 = call(f_002E2D28, 0x1276B4);
            v384 = i32(0x3C3A6C);
            if (v385 != 0) goto L127788;
            r390 = 1.0f;
            v394 = call(f_00201728, 0x1276D8, u8(i32(i32(0x3C3A6C) + 0x2C) + 0x124) & 3);
            v397 = i32(self + 0x68);
            if (v394 >= v397) {
                r402 = f32(0x3CBED8);
                r403 = f32(i32(0x3C3A6C) + 0x14);
                if (!(r403 < r402)) {
                    v407 = i32(0x3C3A6C);
                    if (v397 >= v394) goto L127750;
                    r412 = f32(0x3CBED8);
                    if (!(0.5f < r403 - r402)) goto L127754;
                    f32(0x3CBED8) = r403;
                    call(f_0011D6D0, 0x12774C);
                    goto L12774C;
                }
            }
            f32(0x3CBED8) = -999.0f;
L12774C:
            v407 = i32(0x3C3A6C);
L127750:
            r412 = f32(0x3CBED8);
L127754:
            r422 = f32(v407 + 0x14) - r412;
            i32(self + 0x68) = v394;
            if (r422 < 0.5f) r390 = r422 + r422;
            call(f_00128090, 0x127784, self, r390);
        }
        v384 = i32(0x3C3A6C);
L127788:
        if ((i32(v384 + 0x24) & 0x40) == 0) {
            v433 = i32(0x3C3A6C);
        } else {
            v433 = i32(0x3C3A6C);
            if (i32(v384 + 0x1C) < 3) {
                call(f_00126D80, 0x1277B0, self);
                v433 = i32(0x3C3A6C);
            }
        }
        v440 = 0;
        if ((i32(v433 + 0x24) & 0x201) != 0) v440 = call(f_00127890, 0x1277CC) != 0;
        v445 = call(f_00210F98, 0x1277D8);
        if (v445 != 1) {
            v16 = call(f_00173878, 0x12785C);
        } else {
            if (v440 == 0 && (call(f_00128550, 0x1277F8) != 0 ? v445 : 0) == 0 && (call(f_001285D8, 0x12780C) != 0 ? v445 : 0) == 0) call(f_00128680, 0x127820);
            call(f_00127DE8, 0x127828, self);
            call(f_00127970, 0x127830, self);
            v16 = i32(i32(0x3C3A6C) + 0x24) & 0x80;
            if (v16 != 0) v16 = call(f_00127C00, 0x12784C);
        }
    }
    return ret(v16);
}
DECOMP_PORT_INSIDE(00127050, 0)

static void decomp_00127890(void) {
    Frame frame(0x30);
    int32_t v53;
    if (i32(i32(i32(0x3C3A6C) + 0x34) + 0x80) == 0) {
        v53 = 0;
    } else {
        call(f_0011C7B0, 0x1278C0, 0x3EF990 /* "Get back in the race!" */, 0xB);
        int32_t v15 = i32(0x3C3A6C);
        if (0.0f < f32(i32(v15 + 0x34) + 0x84)) {
            if (i32(i32(v15 + 0xC) + 0x14) != 0x4214) {
                call(f_0011C7B0, 0x1278FC, 0x3EF9A8 /* "Press the SELECT button" */, 0xB);
                v15 = i32(0x3C3A6C);
            }
            int32_t v42 = to_int(f32(i32(v15 + 0x34) + 0x84) - f32(v15 + 0x14) + 1.0f);
            call(f_003A7068, 0x127944, frame.sp, 0x3EF618, 0 >= v42 ? 1 : v42);
            call(f_0011C7B0, 0x127950, frame.sp, 0xC);
        }
        v53 = 1;
    }
    return ret(v53);
}
DECOMP_PORT(00127890, 0)

static void decomp_00127970(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    Num r135;
    int32_t v12;
    Num r142;
    int32_t v21;
    int32_t v23;
    int32_t v26;
    int32_t v154;
    int32_t v159;
    int32_t v35;
    int32_t v43;
    int32_t v46;
    int32_t v54;
    int32_t v59;
    Num r69;
    Num r75;
    Num r81;
    Num r90;
    Num r104;
    Num r117;
    v12 = i32(0x3C3A6C);
    if ((i32(i32(v12 + 0xC) + 0x14) & 0x400000 /* "rdtrdmg.sfx" */) != 0) {
        v21 = i32(0x3EF9E0);
        u64(frame.sp) = u64(0x3EF9D8);
        i32(frame.sp + 8) = v21;
        v23 = i32(i32(v12 + 0x34) + 0x88);
        v26 = 0;
        if ((uint32_t)(v23 - 1) < (uint32_t)5) {
            if (v23 == 2) {
                i32(frame.sp) = i32(frame.sp) + 3;
                goto L127AB0;
            }
            if (v23 == 3) {
                v46 = call(f_00337718, 0x127A10);
                v54 = i32(frame.sp);
                if (modulo(v46, 0x5DC) < 0x2EE) i32(frame.sp) = v54 + 3;
                v26 = 0x3EF9E8 /* "Back up!" */;
                goto L127AB0;
            }
            if (v23 == 4) {
                v35 = call(f_00337718, 0x127A44);
                v43 = i32(frame.sp);
                if (modulo(v35, 0x5DC) < 0x2EE) i32(frame.sp) = v43 + 3;
                v26 = 0x3EF9F8 /* "Get back there!" */;
                goto L127AB0;
            }
            if (v23 != 5) {
                i32(frame.sp + 4) = i32(frame.sp + 4) + 3;
                goto L127AB0;
            }
        }
        v59 = i32(0x3C3A6C);
        if (i32(i32(v59 + 0x34) + 0x50) != 0) goto L127AB4;
        i32(frame.sp + 8) = i32(frame.sp + 8) + 3;
L127AB0:
        v59 = i32(0x3C3A6C);
L127AB4:
        r69 = call_f(f_0011DC90, 0x127AC4, i32(v59 + 0x20));
        r75 = call_f(f_0011DC10, 0x127AD4, i32(i32(0x3C3A6C) + 0x20));
        r81 = call_f(f_0029DD80, 0x127AE4, i32(self + 0x50), 0);
        r90 = r75 - r81 - call_f(f_0029DD80, 0x127AF4, i32(self + 0x50), 1) * 0.5f;
        call(f_0029CA40, 0x127B18, i32(self + 0x50), i32(frame.sp), r90, r69, Num(0.0f));
        r104 = r90 + call_f(f_0029DD80, 0x127B24, i32(self + 0x50), i32(frame.sp));
        call(f_0029CA40, 0x127B40, i32(self + 0x50), i32(frame.sp + 4), r104, r69, Num(0.0f));
        r117 = call_f(f_0029DD80, 0x127B4C, i32(self + 0x50), i32(frame.sp + 4));
        call(f_0029CA40, 0x127B64, i32(self + 0x50), i32(frame.sp + 8), Num(r104 + r117), r69, Num(0.0f));
        call(f_0029DD80, 0x127B70, i32(self + 0x50), i32(frame.sp + 8));
        r135 = call_f(f_0029DD80, 0x127B7C, i32(self + 0x50), 6);
        r142 = call_f(f_0029DC50, 0x127B90, i32(self + 0x50), 6);
        call(f_0029CA40, 0x127BB4, i32(self + 0x50), 6, Num(r75 - r135 * 0.5f), Num(r69 - 9.0f + r142), Num(0.0f));
        v154 = v26;
        if (v26 != 0) {
            call(f_0011C7B0, 0x127BC4, v154, 0xC);
            v159 = 1;
            return ret(v159);
        }
    }
    v159 = 0;
    return ret(v159);
}
DECOMP_PORT(00127970, kDiffNoResult)

static void decomp_00127C00(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_0036A330, 0x127C10);
    if (v3 == 0) {
        v3 = call(f_0012A270, 0x127C20);
        if (v3 == 1) return tail(frame, f_00203B78);
    }
    return ret(v3);
}
DECOMP_PORT(00127C00, 0)

static void decomp_00127C48(void) {
    Frame frame(0x30);
    const int32_t b = arg(1);
    Num r18 = call_f(f_0011DB60, 0x127C64) - 60.0f;
    if (i32(i32(0x3C3A6C) + 0x18) >= 2) r18 += 40.0f;
    return tail(frame, f_00127CB0, kKeep, b, r18);
}
DECOMP_PORT(00127C48, 0)

static void decomp_00127CB0(void) {
    Frame frame(0x50);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v12 = call(f_00116AC8, 0x127CD8);
    if (v12 != 0) return ret(v12);
    Num r27 = call_f(f_0011E8C0, 0x127CF4, b, Num(30.0f)) + 20.0f;
    Num r36 = call_f(f_0011DC10, 0x127D0C, i32(i32(0x3C3A6C) + 0x20)) - r27 * 0.5f;
    if (call(f_003A74B8, 0x127D28, b, 0xA) == 0) {
        call(f_0011C278, 0x127D70, i32(0x4396BC), r36, x0, r27, Num(37.0f));
    } else {
        call(f_0011C278, 0x127D4C, i32(0x4396BC), r36, x0, r27, Num(80.0f));
    }
    Num r63 = call_f(f_0011E860, 0x127D78, 0x1E);
    Num r69 = call_f(f_0011DC10, 0x127D88, i32(i32(0x3C3A6C) + 0x20));
    return tail(frame, f_0011B8C8, -1, 0xC, b, r63, r69, Num(x0 + 4.0f));
}
DECOMP_PORT(00127CB0, 0)

static void decomp_00127DE8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v15 = i32(0x3C3A6C);
    int32_t v18 = i32(i32(v15 + 0xC) + 0x14) & 0x100000;
    if (v18 == 0) return ret(v18);
    int32_t v21 = i32(v15 + 0x34);
    int32_t v22 = i32(v21 + 0x78);
    int32_t v24 = 2;
    if ((v22 & 2) != 0 && i32(v21) > 0) v24 = (v22 & 1) != i32(self + 0x28);
    int32_t v30 = call(f_0012A270, 0x127E6C);
    Num r33 = 0.0f;
    int32_t v36 = i32(0x3C3A6C);
    if (v30 >= 2) r33 = 25.0f;
    Num r44 = call_f(f_0011DC10, 0x127E98, i32(v36 + 0x20));
    Num r50 = call_f(f_0011DC90, 0x127EA8, i32(i32(0x3C3A6C) + 0x20));
    Num r56 = call_f(f_0029DD80, 0x127EB8, i32(self + 0x54), 2);
    Num r61 = r44 + r33 - r56 * 0.5f;
    Num r67 = r61 - call_f(f_0029DD80, 0x127ED0, i32(self + 0x54), 3);
    Num r69 = r61 + r56;
    call(f_0029CA40, 0x127EF0, i32(self + 0x54), 0, r67, r50, Num(0.0f));
    call(f_0029CA40, 0x127F08, i32(self + 0x54), 0, r69, r50, Num(0.0f));
    Num r88 = r50 - call_f(f_0029DC50, 0x127F14, i32(self + 0x54), 0);
    call(f_0029CA40, 0x127F38, i32(self + 0x54), v24 != 0 ? 3 : 5, r67, r88, Num(0.0f));
    call(f_0029CA40, 0x127F50, i32(self + 0x54), 2, r61, r88, Num(0.0f));
    call(f_0029CA40, 0x127F74, i32(self + 0x54), v24 != 1 ? 4 : 6, r69, r88, Num(0.0f));
    Num r123 = r88 - call_f(f_0029DC50, 0x127F80, i32(self + 0x54), 3);
    call(f_0029CA40, 0x127F9C, i32(self + 0x54), 1, r67, r123, Num(0.0f));
    call(f_0029CA40, 0x127FB4, i32(self + 0x54), 1, r69, r123, Num(0.0f));
    Num r144 = call_f(f_0029DC50, 0x127FC0, i32(self + 0x54), 7);
    Num r149 = r50 + r144 + f32(self + 0x64);
    Num r152 = call_f(f_0029DD80, 0x127FD8, i32(self + 0x54), 3);
    Num r158 = call_f(f_0029DD80, 0x127FE8, i32(self + 0x54), 7);
    Num r167 = r152 * 0.5f - r158 * 0.5f + f32(self + 0x60);
    call(f_0029CA40, 0x128014, i32(self + 0x54), 7, Num(r67 + r167), r149, Num(0.0f));
    return tail(frame, f_0029CA40, i32(self + 0x54), 7, Num(r69 + r167), r149, Num(0.0f));
}
DECOMP_PORT(00127DE8, kDiffNoResult)
