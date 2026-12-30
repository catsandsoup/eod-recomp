// What stands on the screen during a race: overlays, countdown, messages, places and boxes.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/view.h"

extern "C" {
void f_00101510(void), f_00101618(void), f_00101C00(void), f_00101F18(void), f_001023E0(void), f_00102488(void), f_00102808(void);
void f_00103318(void), f_00103418(void), f_00103548(void), f_00103760(void), f_001039B0(void), f_00105270(void), f_00106210(void);
void f_00106868(void), f_00106928(void), f_001069C8(void), f_00106D48(void), f_00106E28(void), f_001072F0(void), f_001072F8(void);
void f_00107580(void), f_00107A68(void), f_00107B68(void), f_00107CC0(void), f_00107D00(void), f_00107D28(void), f_00107D48(void);
void f_00107E28(void), f_00115570(void), f_001155B8(void), f_00115A98(void), f_00115AD0(void), f_00115E80(void), f_00116AC8(void);
void f_00119290(void), f_00119888(void), f_00119F40(void), f_0011ACC0(void), f_0011B028(void), f_0011B068(void), f_0011B200(void);
void f_0011B2E8(void), f_0011B8C8(void), f_0011B960(void), f_0011BE38(void), f_0011C278(void), f_0011C2E8(void), f_0011C2F0(void);
void f_0011C2F8(void), f_0011C4A0(void), f_0011C730(void), f_0011C788(void), f_0011C7B0(void), f_0011CA48(void), f_0011CA78(void);
void f_0011CE30(void), f_0011D298(void), f_0011D2B8(void), f_0011D2C8(void), f_0011D6B0(void), f_0011D6C0(void), f_0011D750(void);
void f_0011D7C8(void), f_0011D800(void), f_0011D880(void), f_0011D8F8(void), f_0011D950(void), f_0011D958(void), f_0011D960(void);
void f_0011D968(void), f_0011DAB0(void), f_0011DAD0(void), f_0011DB60(void), f_0011DB88(void), f_0011DBB0(void), f_0011DBC0(void);
void f_0011DBD0(void), f_0011DBF0(void), f_0011DC10(void), f_0011DC30(void), f_0011DC50(void), f_0011DC90(void), f_0011E040(void);
void f_0011E058(void), f_0011E070(void), f_0011E3B8(void), f_0011E510(void), f_0011E668(void), f_0011E730(void), f_0011E860(void);
void f_0011E880(void), f_0011E8C0(void), f_0011E900(void), f_0011E960(void), f_0011EB40(void), f_0011EB68(void), f_0011EBA8(void);
void f_0011EDC0(void), f_0011EE10(void), f_0011EE60(void), f_0011EFE8(void), f_0011F020(void), f_0011F0A8(void), f_0011F378(void);
void f_00120AC8(void), f_00120B10(void), f_00120B40(void), f_00120C50(void), f_00120C80(void), f_00120D10(void), f_00123798(void);
void f_00123890(void), f_00125388(void), f_00125558(void), f_00125ED8(void), f_001286E0(void), f_0012A270(void), f_0012A2D8(void);
void f_0012A560(void), f_0012CB28(void), f_0012CBD0(void), f_0012D018(void), f_0012D028(void), f_0012DC30(void), f_0012E870(void);
void f_00137940(void), f_0013D3E0(void), f_0013D460(void), f_001740D0(void), f_001741C0(void), f_001741F0(void), f_00175648(void);
void f_00175890(void), f_001766F8(void), f_00176710(void), f_00176768(void), f_00176798(void), f_001767A8(void), f_001AA150(void);
void f_001D1E08(void), f_001D4DA8(void), f_001D9B60(void), f_001DA0B0(void), f_001DA0F0(void), f_001DA170(void), f_001DA1B0(void);
void f_001DA1F0(void), f_001DA230(void), f_001DA2A0(void), f_001DA2E0(void), f_001DA528(void), f_001DA5E8(void), f_001DA658(void);
void f_001DA6B0(void), f_001EA5E8(void), f_002016B8(void), f_00201728(void), f_002040C8(void), f_002040E0(void), f_002052A8(void);
void f_00205388(void), f_00210F98(void), f_00211150(void), f_00211230(void), f_002112E8(void), f_00211378(void), f_00211398(void);
void f_00211410(void), f_002114D0(void), f_002131D0(void), f_00213238(void), f_00213260(void), f_00238630(void), f_0023BD58(void);
void f_0023BDE0(void), f_0023BF38(void), f_00268590(void), f_00294D40(void), f_00297298(void), f_00297498(void), f_00297548(void);
void f_00297A00(void), f_00297A88(void), f_00297BD0(void), f_00298900(void), f_00298B00(void), f_002991B0(void), f_00299548(void);
void f_0029A2B8(void), f_0029A9D8(void), f_0029A9E8(void), f_0029AB58(void), f_0029ABA8(void), f_0029B0E8(void), f_0029B2C8(void);
void f_0029B2D0(void), f_0029C778(void), f_0029C968(void), f_0029CA40(void), f_0029CB50(void), f_0029CF30(void), f_0029DC10(void);
void f_0029DC50(void), f_0029DD80(void), f_0029DEB0(void), f_0029E138(void), f_002CE180(void), f_002DE1F8(void), f_002DE250(void);
void f_002E27E8(void), f_002E27F0(void), f_002E2850(void), f_002E2B60(void), f_002E2D28(void), f_002E6050(void), f_002E6A78(void);
void f_002E6AD0(void), f_002E6AE8(void), f_00331DF0(void), f_00331E48(void), f_00337718(void), f_0033C2C8(void), f_0033EC78(void);
void f_0033ECB0(void), f_0034B968(void), f_0034BF78(void), f_0034CE78(void), f_0034D5C0(void), f_0034D7D0(void), f_0034D840(void);
void f_0034D8A0(void), f_0034DB70(void), f_0034DEC0(void), f_0034DFE0(void), f_0034E120(void), f_0034E198(void), f_0034E530(void);
void f_0034E7E8(void), f_0034E818(void), f_0034F570(void), f_0034F5A0(void), f_0034F670(void), f_0034F710(void), f_0034F760(void);
void f_0034F888(void), f_0034F8D0(void), f_0034F928(void), f_0034FAF0(void), f_0034FC78(void), f_00350C18(void), f_00351320(void);
void f_00355290(void), f_0035E4C8(void), f_0035E648(void), f_0036A2C0(void), f_00383FC8(void), f_00384380(void), f_003844C8(void);
void f_0039BA50(void), f_0039BD68(void), f_0039C750(void), f_003A5FD0(void), f_003A6130(void), f_003A7068(void), f_003A72D8(void);
void f_003A778C(void), f_003A78A0(void), f_003A7C70(void), f_003A9130(void), f_003AB680(void);
}

using namespace decomp_lang;

static void decomp_00101510(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    i32(0x4332F8) = self;
    int32_t v10 = call(f_002112E8, 0x101538, self);
    i32(0x433300) = v10;
    int32_t v14 = call(f_00213238, 0x101544, v10);
    int32_t v17 = i32(v14 + 8);
    i32(0x43330C) = v14 + 0xC;
    i32(0x433308) = v17;
    i32(0x433304) = v14;
    i32(0x4332FC) = call(f_001DA658, 0x101560, self);
    if (i32(0x433368) != 0 && call(f_001DA528, 0x10157C, i32(0x433300)) != 0) {
        int32_t v32 = i32(i32(0x4332E4) + 0x14);
        if ((v32 & 0x80200) == 0x80200 || v32 == 0x1880221E || v32 == 0x18802220 || v32 == 0x18802221) i32(0x4332FC) = i32(0x4332FC) | 0x10;
    }
    if (call(f_002E2D28, 0x1015E4) != 0) i32(0x4332FC) = i32(0x4332FC) & -129;
    return ret(0x4332D8);
}
DECOMP_PORT(00101510, kDiffNoResult)

static void decomp_00101618(void) {
    Frame frame(0x90);
    int32_t v129;
    int32_t v138;
    int32_t v145;
    int32_t v146;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v149;
    int32_t v23;
    int32_t v24;
    int32_t v151;
    int32_t v156;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v165;
    int32_t v172;
    int32_t v45;
    int32_t v173;
    int32_t v176;
    int32_t v177;
    int32_t v179;
    int32_t v54;
    int32_t v55;
    int32_t v184;
    int32_t v56;
    int32_t v57;
    int32_t v62;
    int32_t v193;
    int32_t v71;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v200;
    int32_t v78;
    int32_t v86;
    int32_t v97;
    int32_t v98;
    int32_t v99;
    int32_t v100;
    int32_t v106;
    int32_t v107;
    int32_t v108;
    int32_t v109;
    int32_t v113;
    int32_t v114;
    int32_t v117;
    int32_t v119;
    int32_t v122;
    int32_t v124;
    if ((call(f_001767A8, 0x101644) & 0x4000) == 0) {
        if (call(f_003844C8, 0x1016E8) == 0) {
            v45 = i32(0x43331C);
            if (v45 != 0 && call_at(i32(i32(v45) + 0x30), 0x1017A4, v45) == 0) {
                v19 = i32(i32(0x3C3A6C) + 0x18);
                v54 = i32(0x43331C);
                if (v19 > 0) {
                    v55 = v19;
                    v19 = 0 - v55;
                    v56 = v19 & 3;
                    v57 = 0x433328;
                    if (v56 != 0) {
                        v19 = v56 < 2;
                        if (v56 < 3) {
                            if (v19 == 0) {
                                i32(v57) = v54;
                            } else {
                                i32(0x433328) = v54;
                                v57 = 0x433338;
                                --v55;
                                i32(0x433338) = v54;
                            }
                            --v55;
                            v57 += 0x10;
                        }
                        i32(v57) = v54;
                        --v55;
                        v57 += 0x10;
                        if (v55 == 0) return ret(v19);
                    }
                    for (;;) {
                        i32(v57) = v54;
                        v55 -= 4;
                        i32(v57 + 0x10) = v54;
                        i32(v57 + 0x20) = v54;
                        i32(v57 + 0x30) = v54;
                        v57 += 0x40;
                        if (v55 == 0) break;
                    }
                }
            } else {
                v62 = call(f_002131D0, 0x101840, 0);
                if (i32(v62 + 0x5C) != 1) {
                    v78 = i32(0x43336C);
                    if (call_at(i32(i32(v78) + 0x30), 0x1018F4, v78) == 0) {
                        v19 = i32(0x3C3A6C);
                        v113 = i32(v19 + 0x18);
                        v114 = 0;
                        if (v113 > 0) {
                            v117 = 0x433328;
                            if (v113 <= 0 || (v113 & 1) != 0) {
                                v119 = call(f_00211150, 0x101A74);
                                v122 = i32(v119 + 0x14);
                                v124 = call(f_00211230, 0x101A80, 0);
                                v129 = call(f_002131D0, 0x101A8C, v124);
                                if ((v122 & 0x100) == 0) {
                                    v138 = call(f_001DA528, 0x101AC4, v124) ^ 1;
                                } else {
                                    if (i32(v129 + 0x5C) == 3) goto L101AD0;
                                    v138 = 0;
                                    if (i32(v129 + 0x98) != 0) goto L101AD0;
                                }
                                if (v138 == 0) {
                                    v145 = i32(v117 + 0xC);
                                    goto L101AD4;
                                }
L101AD0:
                                v145 = i32(0x43336C);
L101AD4:
                                i32(v117) = v145;
                                ++v114;
                                v19 = v114 < v113;
                                v117 += 0x10;
                                if (v19 == 0) return ret(v19);
                            }
                            for (;;) {
                                v146 = call(f_00211150, 0x101AF0);
                                v149 = i32(v146 + 0x14);
                                v151 = call(f_00211230, 0x101AFC, v114);
                                v156 = call(f_002131D0, 0x101B08, v151);
                                if ((v149 & 0x100) == 0) {
                                    v165 = call(f_001DA528, 0x101B40, v151) ^ 1;
                                } else {
                                    if (i32(v156 + 0x5C) == 3) goto L101B4C;
                                    v165 = 0;
                                    if (i32(v156 + 0x98) != 0) goto L101B4C;
                                }
                                if (v165 == 0) {
                                    v172 = i32(v117 + 0xC);
                                    goto L101B50;
                                }
L101B4C:
                                v172 = i32(0x43336C);
L101B50:
                                i32(v117) = v172;
                                v173 = call(f_00211150, 0x101B58);
                                v176 = v117 + 0x10;
                                v177 = i32(v173 + 0x14);
                                v179 = call(f_00211230, 0x101B68, v114 + 1);
                                v184 = call(f_002131D0, 0x101B74, v179);
                                if ((v177 & 0x100) == 0) {
                                    v193 = call(f_001DA528, 0x101BAC, v179) ^ 1;
                                } else {
                                    if (i32(v184 + 0x5C) == 3) goto L101BB8;
                                    v193 = 0;
                                    if (i32(v184 + 0x98) != 0) goto L101BB8;
                                }
                                if (v193 == 0) {
                                    v200 = i32(v176 + 0xC);
                                    goto L101BBC;
                                }
L101BB8:
                                v200 = i32(0x43336C);
L101BBC:
                                i32(v176) = v200;
                                v114 += 2;
                                v19 = v114 < v113;
                                v117 += 0x20;
                                if (v19 == 0) break;
                            }
                        }
                    } else {
                        v86 = i32(0x433320);
                        if (v86 != 0 && call_at(i32(i32(v86) + 0x30), 0x101918, v86) == 0) {
                            v19 = i32(i32(0x3C3A6C) + 0x18);
                            v97 = i32(0x433320);
                            if (v19 > 0) {
                                v98 = v19;
                                v19 = 0 - v98;
                                v99 = v19 & 3;
                                v100 = 0x433328;
                                if (v99 != 0) {
                                    v19 = v99 < 2;
                                    if (v99 < 3) {
                                        if (v19 == 0) {
                                            i32(v100) = v97;
                                        } else {
                                            i32(0x433328) = v97;
                                            v100 = 0x433338;
                                            --v98;
                                            i32(0x433338) = v97;
                                        }
                                        --v98;
                                        v100 += 0x10;
                                    }
                                    i32(v100) = v97;
                                    --v98;
                                    v100 += 0x10;
                                    if (v98 == 0) return ret(v19);
                                }
                                for (;;) {
                                    i32(v100) = v97;
                                    v98 -= 4;
                                    i32(v100 + 0x10) = v97;
                                    i32(v100 + 0x20) = v97;
                                    i32(v100 + 0x30) = v97;
                                    v100 += 0x40;
                                    if (v98 == 0) break;
                                }
                            }
                        } else {
                            v19 = i32(i32(0x3C3A6C) + 0x18);
                            v106 = i32(0x433370);
                            if (v19 > 0) {
                                v107 = v19;
                                v19 = 0 - v107;
                                v108 = v19 & 3;
                                v109 = 0x433328;
                                if (v108 != 0) {
                                    v19 = v108 < 2;
                                    if (v108 < 3) {
                                        if (v19 == 0) {
                                            i32(v109) = v106;
                                        } else {
                                            i32(0x433328) = v106;
                                            v109 = 0x433338;
                                            --v107;
                                            i32(0x433338) = v106;
                                        }
                                        --v107;
                                        v109 += 0x10;
                                    }
                                    i32(v109) = v106;
                                    --v107;
                                    v109 += 0x10;
                                    if (v107 == 0) return ret(v19);
                                }
                                for (;;) {
                                    i32(v109) = v106;
                                    v107 -= 4;
                                    i32(v109 + 0x10) = v106;
                                    i32(v109 + 0x20) = v106;
                                    i32(v109 + 0x30) = v106;
                                    v109 += 0x40;
                                    if (v107 == 0) break;
                                }
                            }
                        }
                    }
                } else {
                    v19 = i32(i32(0x3C3A6C) + 0x18);
                    v71 = i32(0x433324);
                    if (v19 > 0) {
                        v72 = v19;
                        v19 = 0 - v72;
                        v73 = v19 & 3;
                        v74 = 0x433328;
                        if (v73 != 0) {
                            v19 = v73 < 2;
                            if (v73 < 3) {
                                if (v19 == 0) {
                                    i32(v74) = v71;
                                } else {
                                    i32(0x433328) = v71;
                                    v74 = 0x433338;
                                    --v72;
                                    i32(0x433338) = v71;
                                }
                                --v72;
                                v74 += 0x10;
                            }
                            i32(v74) = v71;
                            --v72;
                            v74 += 0x10;
                            if (v72 == 0) return ret(v19);
                        }
                        for (;;) {
                            i32(v74) = v71;
                            v72 -= 4;
                            i32(v74 + 0x10) = v71;
                            i32(v74 + 0x20) = v71;
                            i32(v74 + 0x30) = v71;
                            v74 += 0x40;
                            if (v72 == 0) break;
                        }
                    }
                }
            }
        } else {
            v19 = i32(i32(0x3C3A6C) + 0x18);
            v36 = i32(0x433374);
            if (v19 > 0) {
                v37 = v19;
                v19 = 0 - v37;
                v38 = v19 & 3;
                v39 = 0x433328;
                if (v38 != 0) {
                    v19 = v38 < 2;
                    if (v38 < 3) {
                        if (v19 == 0) {
                            i32(v39) = v36;
                        } else {
                            i32(0x433328) = v36;
                            v39 = 0x433338;
                            --v37;
                            i32(0x433338) = v36;
                        }
                        --v37;
                        v39 += 0x10;
                    }
                    i32(v39) = v36;
                    --v37;
                    v39 += 0x10;
                    if (v37 == 0) return ret(v19);
                }
                for (;;) {
                    i32(v39) = v36;
                    v37 -= 4;
                    i32(v39 + 0x10) = v36;
                    i32(v39 + 0x20) = v36;
                    i32(v39 + 0x30) = v36;
                    v39 += 0x40;
                    if (v37 == 0) break;
                }
            }
        }
    } else {
        v19 = i32(i32(0x3C3A6C) + 0x18);
        v20 = i32(0x433318);
        if (v19 > 0) {
            v21 = v19;
            v19 = 0 - v21;
            v23 = v19 & 3;
            v24 = 0x433328;
            if (v23 != 0) {
                v19 = v23 < 2;
                if (v23 < 3) {
                    if (v19 == 0) {
                        i32(v24) = v20;
                    } else {
                        i32(0x433328) = v20;
                        v24 = 0x433338;
                        --v21;
                        i32(0x433338) = v20;
                    }
                    --v21;
                    v24 += 0x10;
                }
                i32(v24) = v20;
                --v21;
                v24 += 0x10;
                if (v21 == 0) return ret(v19);
            }
            for (;;) {
                i32(v24) = v20;
                v21 -= 4;
                i32(v24 + 0x10) = v20;
                i32(v24 + 0x20) = v20;
                i32(v24 + 0x30) = v20;
                v24 += 0x40;
                if (v21 == 0) break;
            }
        }
    }
    return ret(v19);
}
DECOMP_PORT(00101618, kDiffNoResult)

static void decomp_00101C00(void) {
    Frame frame(0xC0);
    int32_t v40;
    int32_t i = 0;
    int32_t v13 = call(f_00211378, 0x101C34);
    int32_t v16 = v13;
    if (v16 > 0) {
        for (;;) {
            call(f_00101510, 0x101C58, i);
            int32_t v29 = i * 0x10;
            int32_t v32 = i32(v29 + 0x433328);
            int32_t v33 = i32(v29 + 0x43332C);
            if (v33 != v32) {
                if (v33 == 0) {
                    v40 = i32(v32);
                } else {
                    call_at(i32(i32(v33) + 0x18), 0x101C98, v33);
                    v40 = i32(v32);
                }
                call_at(i32(v40 + 0x14), 0x101CA8, v32);
                i32(v29 + 0x43332C) = v32;
            }
            call(f_0011C788, 0x101CB4);
            call(f_00211398, 0x101CD0, i, v16, frame.sp + 0x10, frame.sp + 0x14, frame.sp + 0x18, frame.sp + 0x1C);
            call(f_0034FAF0, 0x101CE8, frame.sp, i32(frame.sp + 0x10), i32(frame.sp + 0x14), i32(frame.sp + 0x18), i32(frame.sp + 0x1C));
            call_at(i32(i32(v32) + 0x20), 0x101CF8, v32);
            int32_t v74 = call(f_00210F98, 0x101D00);
            int32_t v79 = i32(0x3C3A6C);
            if (v74 != 3) {
                int32_t v80 = call(f_00116AC8, 0x101D14);
                v79 = i32(0x3C3A6C);
                if (v80 == 0) {
                    call_at(i32(i32(v32) + 0x24), 0x101D2C, v32);
                    v79 = i32(0x3C3A6C);
                }
            }
            ++i;
            call(f_0011CA48, 0x101D3C, i32(v79 + 0x20));
            call(f_0011D298, 0x101D44);
            call(f_0034D840, 0x101D50, frame.sp, 2);
            v13 = i < v16;
            if (v13 == 0) break;
        }
    }
    return ret(v13);
}
DECOMP_PORT(00101C00, kDiffNoResult)

static void decomp_00101D90(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11 = 1;
    if (!(1.0f < call_f(f_0039C750, 0x101DD0, Num(f32(i32(0x3C3A6C) + 0x14)), Num(2.0f)))) v11 = 0;
    int32_t v24 = call(f_002CE180, 0x101DF4);
    if (v11 != 0 || v24 != 0) {
        Num r36 = call_f(f_0011DBB0, 0x101E0C) + 26.0f + 20.0f;
        if (call(f_002CE180, 0x101E28) == 0) {
            call(f_003A7068, 0x101E84, frame.sp, 0x3EB428 /* "Press  %s  to  %s" */, i32(0x3C3A58), self);
        } else {
            int32_t v43 = u8(0x3EB426);
            uint64_t v44 = u64(0x3EB410 /* "ayers are still racing" */);
            uint64_t v45 = u64(0x3EB418 /* "e still racing" */);
            int32_t v46 = i32(0x3EB420 /* "racing" */);
            int32_t v47 = u16(0x3EB424);
            u64(frame.sp) = u64(0x3EB408 /* "Other players are still racing" */);
            u64(frame.sp + 8) = v44;
            u64(frame.sp + 0x10) = v45;
            i32(frame.sp + 0x18) = v46;
            i16(frame.sp + 0x1C) = v47;
            i8(frame.sp + 0x1E) = v43;
        }
        Num r64 = call_f(f_0011E8C0, 0x101E9C, frame.sp, Num(1.2f));
        call(f_0011BE38, 0x101EB0, frame.sp, 0, r64, r36);
        v24 = 0x3C0000;
        if (b != 0) {
            call(f_003A7068, 0x101ECC, frame.sp, 0x3EB440 /* "Press %s to view replay" */, i32(v24 + 0x3A5C));
            Num r86 = call_f(f_0011E8C0, 0x101EE4, frame.sp, Num(1.2f));
            v24 = call(f_0011BE38, 0x101EF8, frame.sp, 0, r86, Num(r36 + 30.0f));
        }
    }
    return ret(v24);
}
DECOMP_PORT(00101D90, 0)

static void decomp_00101F18(void) {
    Frame frame(0xA0);
    int32_t v21;
    int32_t v27;
    int32_t v174;
    int32_t v72;
    int32_t v98;
    int32_t v118;
    int32_t v247;
    int32_t v17 = (i32(i32(i32(0x3C3A6C) + 0xC) + 0x14) >> 9) & 1;
    if (v17 == 0) {
        v21 = call(f_0012E870, 0x101F94, 4, 0x3EB260 /* "IntroOverlay" */);
        i32(0x433324) = v21;
        v27 = 0x3EBA20;
    } else {
        v21 = call(f_0012E870, 0x101F70, 4, 0x3EB248 /* "ArenaIntroOverlay" */);
        i32(0x433324) = v21;
        v27 = 0x3EBA50;
    }
    i32(v21) = v27;
    int32_t v40 = call(f_0012E870, 0x101FC4, 4, 0x3EB3C0 /* "InterludeOverlay" */);
    i32(0x433318) = v40;
    i32(v40) = 0x3EB930;
    if (call(f_001DA0B0, 0x101FDC) == 0) {
        i32(0x43331C) = 0;
    } else {
        int32_t v52 = call(f_0012E870, 0x101FF0, 0xC, 0x3EB458 /* "PreRaceOverlay" */);
        i32(v52 + 4) = 0;
        i32(v52) = 0x3EB8F8;
        i32(v52 + 8) = 0;
        call(f_00175648, 0x102014, 0x1000, 0);
        i32(0x43331C) = v52;
    }
    if (v17 == 0) {
        v72 = 0;
    } else {
        int32_t v68 = call(f_0012E870, 0x10203C, 4, 0x3EB370 /* "ArenaOverlay" */);
        v72 = v68;
        i32(v68) = 0x3EB990;
    }
    i32(0x433368) = v72;
    int32_t v77 = i32(i32(0x3C3A6C) + 0x18);
    int32_t v78 = 0x433330;
    int32_t v79 = 0;
    int32_t v81 = 0;
    for (;;) {
        i32(v78 - 8) = 0;
        i32(v78 - 4) = 0;
        if (v79 >= v77) {
            i32(v78) = 0;
        } else {
            int32_t v85 = call(f_0012E870, 0x102094, 0x70, 0x3EB1C8 /* "RacingOverlay" */);
            i32(v78) = call(f_00125ED8, 0x1020A0, v85, v79);
        }
        int32_t v97 = v81 + 0x433334;
        if (v17 == 0) {
            v98 = i32(v78);
        } else {
            v98 = i32(0x433368);
        }
        i32(v97) = v98;
        int32_t v99 = v78 + 0x10;
        int32_t v100 = v79 + 1;
        int32_t v101 = v81 + 0x10;
        i32(v99 - 8) = 0;
        i32(v99 - 4) = 0;
        if (v100 >= v77) {
            i32(v78 + 0x10) = 0;
        } else {
            int32_t v105 = call(f_0012E870, 0x1020FC, 0x70, 0x3EB1C8 /* "RacingOverlay" */);
            i32(v78 + 0x10) = call(f_00125ED8, 0x102108, v105, v100);
        }
        if (v17 == 0) {
            v118 = i32(v99);
        } else {
            v118 = i32(0x433368);
        }
        v79 += 2;
        i32(v101 + 0x433334) = v118;
        v78 += 0x20;
        v81 += 0x20;
        if ((uint32_t)v79 >= (uint32_t)4) {
            int32_t v123 = call(f_0012E870, 0x102160, 0x1C, 0x3EB238 /* "ClosureOverlay" */);
            i32(v123) = 0x3EBA80;
            call(f_00107A68, 0x102180, v123);
            i32(0x43336C) = v123;
            if (call(f_001DA0F0, 0x102188) == 0) {
                i32(0x433320) = 0;
            } else {
                int32_t v141 = call(f_0012E870, 0x10219C, 8, 0x3EB468 /* "PostRaceOverlay" */);
                i32(0x433320) = v141;
                i32(v141 + 4) = 0;
                i32(v141) = 0x3EB8C0;
            }
            int32_t v147 = i32(0x4332C8);
            if (v147 == 0) {
                int32_t v163 = call(f_0012E870, 0x102204, 0x2BC, 0x3EB360 /* "ResultsOverlay" */);
                i32(v163 + 0x28C) = 0;
                i32(v163 + 0x290) = 0;
                i32(v163) = 0x3EB9C0;
                if (call(f_0012A270, 0x102220) != 1) {
                    v174 = 0x3EB290 /* "finalpos2.art" */;
                } else {
                    v174 = 0x3EB280 /* "finalpos.art" */;
                }
                i32(v163 + 0x28C) = call(f_0029C778, 0x102244, v174);
                i32(v163 + 0x290) = call(f_00298900, 0x102254, 0x3EB2A0 /* "finalfnt.gtx" */);
                i32(v163 + 0x298) = call(f_00298900, 0x102264, 0x3EB2B0 /* "impactol.gtx" */);
                i32(v163 + 0x294) = call(f_00298900, 0x102274, 0x3EB2C0 /* "humanist.gtx" */);
                i32(v163 + 0x2A8) = call(f_0029C778, 0x102284, 0x3EB2D0 /* "ceventframe.art" */);
                i32(v163 + 0x2B0) = call(f_0029C778, 0x102294, 0x3EB2E0 /* "outerframe.art" */);
                i32(v163 + 0x2AC) = call(f_0029C778, 0x1022A4, 0x3EB2F0 /* "resextra.art" */);
                i32(v163 + 0x2B4) = call(f_0029C778, 0x1022B4, 0x3EB300 /* "interlude.art" */);
                i32(v163 + 0x2B8) = call(f_0029C778, 0x1022C4, 0x3EB310 /* "replayps.art" */);
                i32(v163 + 0x29C) = call(f_00238630, 0x1022D8, 0x3EB330 /* "counter.sfx" */, 0);
                i32(v163 + 0x2A0) = call(f_00238630, 0x1022EC, 0x3EB340 /* "fcount.sfx" */, 0);
                int32_t v234 = call(f_00238630, 0x102300, 0x3EB350 /* "stamp.sfx" */, 0);
                int32_t v237 = i32(v163 + 0x29C);
                Num r239 = f32(0x3C3A68);
                int32_t v241 = r239 == f32(v237 + 4);
                i32(v163 + 0x2A4) = v234;
                if (!v241) {
                    f32(v237 + 4) = r239;
                    i32(v237 + 0x64) = 1;
                }
                int32_t v243 = i32(v163 + 0x2A0);
                if (r239 == f32(v243 + 4)) {
                    v247 = i32(v163 + 0x2A4);
                } else {
                    f32(v243 + 4) = r239;
                    i32(v243 + 0x64) = 1;
                    r239 = f32(0x3C3A68);
                    v247 = i32(v163 + 0x2A4);
                }
                if (!(r239 == f32(v247 + 4))) {
                    f32(v247 + 4) = r239;
                    i32(v247 + 0x64) = 1;
                }
                call(f_00107580, 0x10237C, v163);
                i32(0x433370) = v163;
            } else {
                call_at(i32(i32(v147) + 0xC), 0x1021D8, v147);
                i32(0x433370) = i32(0x4332C8);
            }
            i32(0x433378) = 0;
            int32_t v260 = call(f_0012E870, 0x10239C, 4, 0x3EB270 /* "InfoTextOverlay" */);
            i32(0x433374) = v260;
            i32(v260) = 0x3EB9F0;
            return ret(v260);
        }
    }
}
DECOMP_PORT(00101F18, kDiffNoResult)

static void decomp_001023E0(void) {
    Frame frame(0x50);
    i32(frame.sp) = 0;
    call(f_002040E0, 0x102404, frame.sp);
    int32_t v15 = call(f_00201728, 0x102418, u8(i32(i32(0x3C3A6C) + 0x2C) + 0x124) & 3);
    int32_t v23 = call(f_002016B8, 0x102430, u8(i32(i32(0x3C3A6C) + 0x2C) + 0x124) & 3);
    int32_t v27 = call(f_002E27F0, 0x102438);
    int32_t v34 = call(f_002040C8, 0x102444);
    int32_t v38 = call(f_002E27E8, 0x10244C);
    int32_t v41 = i32(frame.sp);
    int32_t v46 = call(f_0012D028, 0x10245C);
    return ret(v46 + (v15 - v23) * v27 + (v41 - v34) * v38 + call(f_001740D0, 0x102464));
}
DECOMP_PORT(001023E0, 0)

static void decomp_00102488(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    i32(0x4332C0) = self;
    if (call(f_002E2D28, 0x10249C) == 0) {
        call(f_00115A98, 0x1024AC);
        call(f_00176710, 0x1024B4);
    }
    return tail(frame, f_00175890);
}
DECOMP_PORT(00102488, 0)

static void decomp_001024C0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v36;
    Num r27;
    int32_t v9 = i32(0x3C3A6C);
    Num r13 = f32(i32(v9 + 0x20) * 4 + self + 4);
    if (0.0f <= r13 && 0.0f < f32(v9 + 0x14) - r13) {
        int32_t v22 = i32(0x3C3A6C);
        if (i32(0x433368) != 0 && call(f_001DA230, 0x102574, i32(v22 + 0x20)) != 0) {
            r27 = f32(self + 0x18);
        } else {
            call(f_00107B68, 0x10258C, kKeep, i32(i32(0x3C3A6C) + 0x20));
            r27 = f32(self + 0x18);
        }
        v36 = i32(0x3C3A6C);
        if (0.0f < r27 && 3.0f < f32(v36 + 0x14) - r27) {
            if (i32(self + 0x14) != 0) return tail(frame, f_00331E48, 0x3EB488 /* "dash: user already requesting results???" */);
            i32(self + 0x14) = 1;
            return tail(frame, f_001DA5E8);
        }
    } else {
        v36 = 0x430000;
        if (i32(0x433368) == 0) {
            int32_t v69 = i32(i32(i32(0x3C3A6C) + 0x20) * 0x10 + 0x433334);
            v36 = call_at(i32(i32(v69) + 0x24), 0x102558, v69);
        }
    }
    return ret(v36);
}
DECOMP_PORT(001024C0, 0)

static void decomp_00102618(void) {
    Frame frame(0x20);
    int32_t v7 = call(f_001DA1B0, 0x102634, i32(i32(0x3C3A6C) + 0x20));
    if (v7 == 0) {
        int32_t v11 = i32(0x3C3A6C);
        v7 = i32(v11 + 0x18);
        if (i32(v11 + 0x1C) == v7) return tail(frame, f_0011B2E8, i32(v11 + 0x20), Num(max(0.1f, f32(i32(v11 + 0x10) + 0x18))));
    }
    return ret(v7);
}
DECOMP_PORT(00102618, 0)

static void decomp_00102688(void) {
    return tail(f_001EA5E8);
}
DECOMP_PORT(00102688, 0)

static void decomp_00102690(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v4;
    int32_t v42;
    int32_t v44;
    int32_t v16;
    int32_t v23;
    int32_t i;
    int32_t v31;
    v4 = 0;
    if (call(f_002DE250, 0x1026B4) != 0) v4 = call(f_002E2D28, 0x1026C4) != 0;
    v16 = 0;
    if (call(f_002E6AE8, 0x1026D0) != 0) {
        v16 = 1;
    } else {
        if (call(f_002E6AD0, 0x1026E0) == 0) {
            v23 = i32(self + 0x288);
            goto L1026F0;
        }
        v16 = 1;
    }
    v23 = i32(self + 0x288);
L1026F0:
    if (v23 == 0) {
        if (call(f_0036A2C0, 0x10276C) != 1) {
            if (i32(i32(0x3C3A6C) + 0x1C) >= 2) return tail(frame, f_00105270, self, Num(4.0f));
            if (v4 == 0 && v16 == 0) {
                v31 = call(f_001039B0, 0x1027E8, self);
            } else {
                v31 = call(f_00102808, 0x1027D8, self);
            }
        } else {
            v31 = call(f_00102488, 0x102780, 0);
        }
    } else {
        i = 0;
        if (i32(self + 0x7C) == 0) {
            for (;;) {
                if (((v23 >> (i & 0x1F)) & 1) != 0) {
                    call(f_001069C8, 0x102734, self, i);
                    v23 = i32(self + 0x288);
                }
                v42 = 1 << (i & 0x1F);
                ++i;
                v44 = v23 & ~v42;
                i32(self + 0x288) = v44;
                if (i >= 8) {
                    v31 = 1;
                    break;
                }
                v23 = v44;
            }
        } else {
            call(f_00103548, 0x10270C, self);
            v31 = 1;
        }
    }
    return ret(v31);
}
DECOMP_PORT(00102690, 0)

static void decomp_00102808(void) {
    Frame frame(0xA60);
    const int32_t self = arg(0);
    Num r520;
    Num r542;
    int32_t v33;
    int32_t v46;
    int32_t v47;
    int32_t v50;
    int32_t v574;
    Num r575;
    int32_t v67;
    int32_t v580;
    int32_t v70;
    Num r78;
    Num r80;
    int32_t v81;
    int32_t v84;
    int32_t v85;
    int32_t v88;
    int32_t v91;
    int32_t v92;
    int32_t v96;
    int32_t v98;
    Num r615;
    int32_t v105;
    Num r617;
    int32_t v112;
    int32_t v120;
    int32_t v128;
    int32_t v139;
    int32_t v140;
    Num r150;
    Num r166;
    int32_t v182;
    Num r188;
    Num r194;
    int32_t v197;
    Num r201;
    Num r207;
    int32_t v209;
    int32_t v213;
    int32_t v215;
    int32_t v218;
    Num r220;
    Num r224;
    Num r226;
    Num r227;
    Num r233;
    int32_t v250;
    int32_t v255;
    int32_t v261;
    int32_t v265;
    int32_t v267;
    int32_t v268;
    int32_t v274;
    int32_t v276;
    int32_t v283;
    int32_t v284;
    int32_t v301;
    int32_t v323;
    int32_t i;
    int32_t v325;
    int32_t v326;
    int32_t v327;
    Num r350;
    int32_t v368;
    int32_t v389;
    int32_t v394;
    int32_t v395;
    Num r400;
    Num r406;
    Num r410;
    Num r413;
    Num r431;
    Num r432;
    Num r434;
    Num r446;
    Num r478;
    if (i32(i32(0x3C3A6C) + 0x1C) < 2) {
        i32(frame.sp + 0x944) = 0;
        if (call(f_002DE250, 0x1028A0) != 0) i32(frame.sp + 0x944) = call(f_002E2D28, 0x1028B0) != 0;
        v46 = 1;
        if (i32(0x433368) != 0) {
            v47 = call(f_001DA170, 0x1028D0);
            v50 = i32(frame.sp + 0x944);
            if (v47 != 0) v46 = i32(i32(0x3C3A6C) + 0x1C) >= 2 ? (v50 != 0 ? v46 : 0) : v46;
        }
        call(f_002DE1F8, 0x1028F8);
        if (call(f_0036A2C0, 0x102900) != 1) {
            v67 = call(f_00337718, 0x102924);
            v70 = i32(self + 0x20);
            r78 = 0.0f;
            f32(frame.sp + 0x948) = 0.0f;
            r80 = max(to_float(v67 - v70) * 0.001f, 0.0f);
            v81 = call(f_00120B40, 0x10295C);
            v84 = i32(0x3C3A6C);
            if (v81 != 0) {
                v85 = call(f_00120AC8, 0x10296C);
                v84 = i32(0x3C3A6C);
                if (v85 == 0) goto L1031CC;
            }
            v88 = 1;
            v91 = i32(i32(v84 + 0x34) + 4);
            v92 = call(f_001D9B60, 0x102988, frame.sp);
            v96 = u8(frame.sp + 8);
            if (v92 == 0) {
                v120 = call(f_00120C80, 0x1029E8);
                v105 = call(f_00123890, 0x1029F4, v120, v91);
            } else {
                v98 = i32(0x3C3A6C);
                if (v96 != v88) {
                    v91 = i32(i32(v98 + 0x28) * 0xC + frame.sp + 0x10);
                    v112 = call(f_00120C80, 0x1029CC);
                    v105 = call(f_00123890, 0x1029D8, v112, v91);
                } else {
                    v88 = 0;
                    v105 = i32(i32(v98 + 0x28) * 0xC + frame.sp + 0x14);
                }
            }
            v128 = 3;
            if (v46 != 0) {
                v128 = 0;
                if (i32(frame.sp + 0x944) == 0) {
                    v128 = 1;
                    if (call(f_002E6AE8, 0x102A14) == 0 && call(f_002E6AD0, 0x102A24) == 0) v128 = v88 ^ 1;
                }
            }
            v139 = v128;
            v140 = i32(i32(0x3C3A6C) + 0x1C);
            i32(frame.sp + 0x94C) = 0;
            call(f_0011E860, 0x102A50, v140 < 3 ? 0x23 : 0x1E);
            r150 = call_f(f_0029DC50, 0x102A5C, i32(self + 0x28C), 0);
            call(f_0011DC50, 0x102A6C, i32(i32(0x3C3A6C) + 0x20));
            call(f_0011DC30, 0x102A78, i32(i32(0x3C3A6C) + 0x20));
            r166 = call_f(f_0011DBF0, 0x102A84, i32(i32(0x3C3A6C) + 0x20));
            v182 = i32(i32(0x3C3A6C) + 0x20);
            f32(frame.sp + 0x950) = r166 + to_float(3 - v128) * r150 * 0.5f + to_float(2 - v128) * 23.5f;
            r188 = call_f(f_0011DC50, 0x102AE0, v182);
            r194 = call_f(f_0011DAD0, 0x102AF0, i32(i32(0x3C3A6C) + 0x20));
            v197 = i32(i32(0x3C3A6C) + 0x20);
            f32(frame.sp + 0x954) = r188 - abs(r194);
            r201 = call_f(f_0011DC30, 0x102B08, v197);
            r207 = call_f(f_0011DAB0, 0x102B18, i32(i32(0x3C3A6C) + 0x20));
            v209 = i32(self + 0x24);
            v213 = v209 >= v128 ? v209 : v128;
            f32(frame.sp + 0x958) = r201 + abs(r207);
            i32(self + 0x24) = v213;
            if (v213 < v139) {
                v215 = v213;
                v574 = v215 < 4;
            } else {
                v215 = v213;
                for (;;) {
                    v218 = i32(frame.sp + 0x944);
                    if (v139 >= v215) {
                        r224 = r80 - f32(self + 0x28);
                        r226 = -1.0f;
                        r227 = r224 * 4.0f;
                        f32(frame.sp + 0x94C) = r224;
                        if (!(r227 < -1.0f)) {
                            r226 = 1.0f;
                            if (!(1.0f < r227)) {
                                r233 = r227 * r227;
                                if (!(0.0f < r227)) {
                                    r220 = r233 * (r227 * -2.0f) - r227 * (r227 * 3.0f);
                                    goto L102C24;
                                }
                                r220 = r233 * (r227 * -2.0f) + r227 * (r227 * 3.0f);
                                goto L102C24;
                            }
                        }
                        r220 = r226;
L102C24:
                        v218 = i32(frame.sp + 0x944);
                    } else {
                        r220 = 1.0f;
                    }
                    if (v218 == 0) {
                        if (call(f_002E6AE8, 0x102D14) == 0 && call(f_002E6AD0, 0x102D24) == 0) {
                            v301 = v139 < 2;
                            if (v139 == 1) {
                                call(f_003A7068, 0x102E5C, frame.sp + 0x620, 0x3EB548 /* "Points: %d" */, v105);
                                v274 = 2;
                                goto L102F28;
                            }
                            if (v301 != 0) {
                                if (v139 != 0) {
                                    v265 = i32(self + 0x24);
                                    goto L102E98;
                                }
                                call(f_0011D750, 0x102E78, v91, frame.sp + 0x720);
                                v274 = 1;
                                call(f_003A7068, 0x102E90, frame.sp + 0x620, 0x3EB558 /* "Final Position: %s" */, frame.sp + 0x720);
                                goto L102F28;
                            }
                            if (v139 != 2) {
                                v265 = i32(self + 0x24);
                                goto L102E98;
                            }
                            call(f_00120D10, 0x102E00, frame.sp + 0x750);
                            v323 = i32(frame.sp + 0x930);
                            i = 0;
                            if (v323 <= 0) {
                                v325 = 1;
                                goto L102EF0;
                            }
                            v325 = 1;
                            v274 = 3;
                            v326 = i32(0x3C3A6C);
                            for (;;) {
                                v327 = i * 0x10;
                                ++i;
                                if (i32(frame.sp + v327 + 0x750) == i32(i32(v326 + 0x2C) + 0x11C)) {
                                    call(f_003A7068, 0x102F14, frame.sp + 0x620, 0x3EB530 /* "Total Points: %d" */, v105 + i32(frame.sp + v327 + 0x238), i, v323);
                                    goto L102F20;
                                }
                                v326 = i32(0x3C3A6C);
                                if (i >= v323) goto L102F20;
                            }
                        } else {
                            v368 = call(f_002E6A78, 0x102D34, frame.sp + 0x940);
                            if (v139 == 1) {
                                if (v368 != 0) {
                                    v389 = u8(0x3EB518);
                                    v274 = 2;
                                    u64(frame.sp + 0x620) = u64(0x3EB510 /* "You Won!" */);
                                    i8(frame.sp + 0x628) = v389;
                                    goto L102F28;
                                }
                                v394 = u8(0x3EB52A);
                                v274 = 2;
                                v395 = u16(0x3EB528);
                                u64(frame.sp + 0x620) = u64(0x3EB520 /* "You Failed" */);
                                i16(frame.sp + 0x628) = v395;
                                i8(frame.sp + 0x62A) = v394;
                                goto L102F28;
                            }
                            v276 = frame.sp + 0x730;
                            if (v139 != 2) {
                                v325 = v139 < 3;
                                goto L102F1C;
                            }
                            call(f_002E2850, 0x102DB4, i32(frame.sp + 0x940), v276);
                            if (v368 == 0) {
                                v283 = v276;
                                v284 = 0x3EB500 /* "You lost %s" */;
                                goto L102CF0;
                            }
                        }
                    } else {
                        v250 = call(f_002E6050, 0x102C38);
                        v255 = call(f_0012A560, 0x102C44, i32(v250 + 4));
                        v261 = v91 == 1;
                        if (v139 == 1) {
                            call(f_003A7068, 0x102CC8, frame.sp + 0x620, 0x3EB4E8, v255 + 8);
                            v274 = 2;
                            goto L102F28;
                        }
                        if (v139 < 2) {
                            if (v139 != 0) {
                                v265 = i32(self + 0x24);
                                goto L102E98;
                            }
                            if (v261 == 0) {
                                v267 = frame.sp + 0x620;
                                v268 = 0x3EB4D8 /* "You've lost to" */;
                            } else {
                                v267 = frame.sp + 0x620;
                                v268 = 0x3EB4C8 /* "You beat" */;
                            }
                            call(f_003A7068, 0x102CAC, v267, v268, v255 + 8);
                            v274 = 1;
                            goto L102F28;
                        }
                        if (v139 != 2) {
                            v265 = i32(self + 0x24);
                            goto L102E98;
                        }
                        v276 = frame.sp + 0x720;
                        call(f_002E2850, 0x102CDC, i32(v250 + 8), v276);
                        if (v261 == 0) {
                            v283 = v276;
                            v284 = 0x3EB500 /* "You lost %s" */;
                            goto L102CF0;
                        }
                    }
                    v283 = v276;
                    v284 = 0x3EB4F0 /* "You won %s" */;
L102CF0:
                    call(f_003A7068, 0x102CF8, frame.sp + 0x620, v284, v283);
                    v325 = 1;
L102EF0:
                    v274 = 3;
                    goto L102F20;
L102E98:
                    v325 = v139 < 3;
                    if (v265 >= 4) {
                        v274 = v139 + 1;
                        call(f_00176710, 0x102EAC);
                        r350 = r80 - f32(self + 0x28);
                        r78 = max(0.0f, min(r350 + r350, 1.0f));
                        f32(frame.sp + 0x948) = max(0.0f, min(r78, 1.0f)) * 0.5f;
                        goto L102F20;
                    }
L102F1C:
                    v274 = v139 + 1;
L102F20:
                    if (v325 == 0) {
                        v215 = i32(self + 0x24);
                        goto L10317C;
                    }
L102F28:
                    r400 = call_f(f_0029DD80, 0x102F34, i32(self + 0x28C), 0);
                    r406 = call_f(f_0029DD80, 0x102F44, i32(self + 0x28C), 1);
                    r410 = r400 + r406;
                    r413 = call_f(f_0029DC50, 0x102F58, i32(self + 0x28C), 0);
                    r431 = r410 + 10.0f;
                    r432 = f32(frame.sp + 0x950) - (r150 + 47.0f) * to_float(v139 - v128);
                    r434 = r432 - r150 * 0.5f - 5.0f;
                    if ((v139 & 1) == 0) {
                        r520 = f32(frame.sp + 0x954) - r431 * (1.0f - r220);
                        call(f_0011C730, 0x1030EC, i32(self + 0x28C), 1, r520, r432, Num(0.0f), Num(0.0f));
                        call(f_0011C730, 0x103108, i32(self + 0x28C), 0, Num(r520 + r406), r432, Num(0.0f), Num(0.0f));
                        r542 = r520 + r410 - 26.0f;
                        call(f_002991B0, 0x103150, i32(self + 0x290), (int32_t)0xFF000000u, 0x12, 0x3EB4E8, frame.sp + 0x620, Num(r542 + 2.0f), Num(r434 - 2.0f), Num(0.0f));
                        call(f_002991B0, 0x103178, i32(self + 0x290), -1, 0x12, 0x3EB4E8, frame.sp + 0x620, r542, r434, Num(0.0f));
                        v215 = i32(self + 0x24);
                    } else {
                        r446 = f32(frame.sp + 0x958) + 10.0f - r431 * r220;
                        call(f_0029CB50, 0x103008, i32(self + 0x28C), 0, -1, r446, r432, r400, r413, Num(1.0f), Num(0.0f), Num(0.0f), Num(1.0f));
                        call(f_0029CB50, 0x10303C, i32(self + 0x28C), 1, -1, Num(r446 + r400), r432, r406, r413, Num(1.0f), Num(0.0f), Num(0.0f), Num(1.0f));
                        r478 = r446 + 26.0f;
                        call(f_002991B0, 0x103080, i32(self + 0x290), (int32_t)0xFF000000u, 0x11, 0x3EB4E8, frame.sp + 0x620, Num(r478 + 2.0f), Num(r434 - 2.0f), Num(0.0f));
                        call(f_002991B0, 0x1030A8, i32(self + 0x290), -1, 0x11, 0x3EB4E8, frame.sp + 0x620, r478, r434, Num(0.0f));
                        v215 = i32(self + 0x24);
                    }
L10317C:
                    v139 = v274;
                    v574 = v215 < 4;
                    if (v215 < v139) break;
                }
            }
            r575 = f32(frame.sp + 0x94C);
            if (v574 != 0) {
                v580 = v215 + 1;
                if (0.25f <= r575 - 0.25f) {
                    f32(self + 0x28) = r80;
                    i32(self + 0x24) = v580;
                }
            }
L1031CC:
            v33 = i32(0x3C3A6C);
            if (4.0f < r80) {
                call(f_00102488, 0x1031F0, 0);
                v33 = i32(0x3C3A6C);
            }
            if (i32(v33 + 0x20) == 0) {
                if (!(abs(f32(frame.sp + 0x948)) <= 1.1920929e-07f)) {
                    r615 = to_float(i32(0x3DC97C)) * 0.5f + 2.0f;
                    r617 = to_float(i32(0x3DC978)) * 0.5f + 2.0f;
                    call(f_0011C278, 0x1032A0, (to_int(f32(frame.sp + 0x948) * 255.0f) << 0x18) | 0x202020, Num(-r617), r615, Num(r617 + r617), Num(r615 + r615));
                    v33 = call(f_0023BD58, 0x1032B8, i32(0x433310), Num(1.0f - r78));
                } else {
                    v33 = 1;
                }
            }
        } else {
            v33 = call(f_00102488, 0x102914, 0);
        }
    } else {
        v33 = call(f_00105270, 0x102890, self, Num(4.0f));
    }
    return ret(v33);
}
DECOMP_PORT(00102808, 0)

static void decomp_00103318(void) {
    Frame frame(0x50);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    Num r22 = x1 + 1.5f;
    Num r25 = x3 - 1.5f;
    call(f_00297BD0, 0x103370, 0x32000000, x0, x1, x2, x3, Num(0.0f));
    call(f_00297BD0, 0x103390, (int32_t)0x96E6E6E6u, x0, r22, x2, x1, Num(0.0f));
    call(f_00297BD0, 0x1033B0, (int32_t)0x96E6E6E6u, Num(x0 - 1.5f), r22, x0, r25, Num(0.0f));
    call(f_00297BD0, 0x1033D0, (int32_t)0x96E6E6E6u, x2, r22, Num(x2 + 1.5f), r25, Num(0.0f));
    return tail(frame, f_00297BD0, (int32_t)0x96E6E6E6u, x0, x3, x2, r25, Num(0.0f));
}
DECOMP_PORT(00103318, kDiffNoResult)

static void decomp_00103418(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v35;
    int32_t v10;
    int32_t v16;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v25;
    int32_t v26;
    int32_t v31;
    if (i32(self + 0x7C) == 0) {
        if ((uint32_t)b >= (uint32_t)0xB) {
            call(f_00331DF0, 0x10351C, 0x3EB578 /* "dash.cpp: ResultsOverlay: Unhandled StateType %d to play_sou" */, b);
            v16 = b * 4;
        } else {
            v16 = b * 4;
            v20 = v16;
            if (b != 0 && b != 2) {
                if (b == 1) {
                    v22 = self + 0x50;
                    v25 = v22 + v16;
                    if (i32(v22 + v20) != 0) goto L10352C;
                    v35 = i32(self + 0x2A4);
                    i32(v35 + 0x54) = 1;
                    i32(v35 + 0x58) = 0;
                    i32(v35 + 0x5C) = 0;
                    goto L103524;
                }
                if (b == 4 || b == 6 || b == 8 || b == 0xA) {
                    v26 = i32(self + 0x29C);
                    i32(v26 + 0x60) = 0;
                    i32(v26 + 0x58) = 1;
                    v25 = self + v16 + 0x50;
                    if (i32(self + v20 + 0x50) != 0) goto L10352C;
                    v31 = i32(self + 0x2A0);
                    if (v31 == 0) goto L10352C;
                    i32(v31 + 0x54) = 1;
                    i32(v31 + 0x58) = 0;
                    i32(v31 + 0x5C) = 0;
                    goto L10352C;
                }
                v21 = i32(self + 0x29C);
                v22 = self + 0x50;
                if (v21 == 0) goto L103524;
                if (i32(v21 + 0x14) != 0) {
                    v25 = v22 + v16;
                    goto L10352C;
                }
                i32(v21 + 0x58) = 0;
                i32(v21 + 0x54) = 1;
                v22 = self + 0x50;
                i32(v21 + 0x5C) = 0;
                goto L103524;
            }
        }
        v22 = self + 0x50;
L103524:
        v25 = v22 + v16;
L10352C:
        i32(v25) = 1;
    } else {
        v10 = i32(self + 0x29C);
        i32(v10 + 0x58) = 1;
        i32(v10 + 0x60) = 0;
    }
    return ret(1);
}
DECOMP_PORT(00103418, kDiffNoResult)

static void decomp_00103548(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    Num r26 = call_f(f_0029DC50, 0x1035A4, i32(self + 0x2B4), 5);
    Num r35 = call_f(f_0029DD80, 0x1035C0, i32(self + 0x2B4), 5);
    Num r44 = call_f(f_0029DD80, 0x1035DC, i32(self + 0x2B4), 4);
    Num r51 = -(r35 + r44) * 0.5f;
    int32_t v54 = call(f_0029B2C8, 0x103604, i32(self + 0x298));
    Num r65 = call_f(f_0029DD80, 0x103624, i32(self + 0x2B8), 4);
    call(f_0011C730, 0x103650, i32(self + 0x2B4), 5, r51, Num(7.0f), r35, r26);
    call(f_0011C730, 0x10366C, i32(self + 0x2B4), 4, Num(r51 + r35 - 1.0f), Num(7.0f), r44, r26);
    call(f_0029B0E8, 0x103698, self + 0x80, i32(self + 0x298), -1, 0xC, Num(0.0f), Num(1.0f), Num(1.0f), Num(0.0f), Num(0.9f));
    call(f_0029B0E8, 0x1036C4, self + 0x180, i32(self + 0x298), -1, 0xC, Num(0.0f), Num(1.0f - to_float(v54) - 1.0f), Num(1.0f), Num(0.0f), Num(0.9f));
    call(f_0011C730, 0x1036E4, i32(self + 0x2B8), 4, Num(-65.0f), Num(-180.0f), Num(0.0f), Num(0.0f));
    return tail(frame, f_0029B0E8, 0x3EB5F0 /* "Continue" */, i32(self + 0x298), -1, 9, Num(r65 + -65.0f + 5.0f), Num(-185.0f), Num(0.95f), Num(0.0f), Num(0.9f));
}
DECOMP_PORT(00103548, kDiffNoResult)

static void decomp_00103760(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    Num r24 = call_f(f_0029DD80, 0x1037B4, i32(self + 0x2B8), 4);
    call(f_0011C730, 0x1037F4, i32(self + 0x2AC), 4, Num(-77.5f), Num(-116.0f), Num(155.0f), Num(35.0f));
    call(f_0011C730, 0x103814, i32(self + 0x2AC), 5, Num(-77.5f), Num(-151.0f), Num(155.0f), Num(35.0f));
    int32_t v53 = call(f_00337718, 0x10381C);
    int32_t v93 = (to_int((call_f(f_0039BD68, 0x10383C, Num(to_float(v53) * 0.004f)) * 0.25f + 0.75f) * 255.0f) << 0x18) | 0xFFD03F;
    call(f_0029B0E8, 0x1038B8, 0x3EB5F0 /* "Continue" */, i32(self + 0x294), i32(self + 0x284) == 0 ? v93 : -1, 0xC, Num(0.0f), Num(-123.0f), Num(1.25f), Num(0.0f), Num(1.0f));
    if (call(f_002DE250, 0x1038C0) == 0 || call(f_00120C50, 0x1038D0) > 0) call(f_0029B0E8, 0x10391C, 0x3EB600 /* "View Replay" */, i32(self + 0x294), i32(self + 0x284) == 0 ? -1 : v93, 0xC, Num(0.0f), Num(-147.0f), Num(1.25f), Num(0.0f), Num(1.0f));
    call(f_0011C730, 0x103948, i32(self + 0x2B8), 4, Num(138.0f), Num(-150.0f), Num(0.0f), Num(0.0f));
    return tail(frame, f_0029B0E8, 0x3EB610 /* "Accept" */, i32(self + 0x298), -1, 9, Num(r24 + 138.0f + 5.0f), Num(-150.0f), Num(1.2f), Num(0.0f), Num(0.9f));
}
DECOMP_PORT(00103760, kDiffNoResult)

// RaceOverPanel
static void decomp_001039B0(void) {
    Frame frame(0xA20);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    int32_t v1050;
    Num r30;
    int32_t v1055;
    int32_t v34;
    int32_t v1063;
    int32_t v41;
    int32_t v44;
    int32_t v48;
    int32_t v51;
    int32_t v52;
    int32_t v54;
    int32_t v60;
    int32_t v1087;
    int32_t v67;
    Num r1096;
    int32_t v78;
    Num r1108;
    int32_t v107;
    int32_t v117;
    int32_t v130;
    int32_t v136;
    int32_t v137;
    int32_t v139;
    Num r142;
    int32_t v143;
    int32_t v1165;
    Num r145;
    int32_t v1169;
    Num r148;
    int32_t v150;
    int32_t v1174;
    int32_t v159;
    int32_t v170;
    int32_t v173;
    int32_t v174;
    int32_t v178;
    int32_t v189;
    int32_t v191;
    int32_t v1220;
    Num r197;
    Num r1229;
    int32_t v212;
    int32_t v220;
    Num r221;
    int32_t v229;
    int32_t v235;
    Num r241;
    int32_t v245;
    Num r247;
    Num r251;
    int32_t v1280;
    int32_t v1283;
    Num r262;
    int32_t v266;
    int32_t v271;
    int32_t v275;
    int32_t v278;
    int32_t v281;
    int32_t v1310;
    uint64_t v304;
    uint64_t v305;
    int32_t v307;
    uint64_t v317;
    uint64_t v318;
    int32_t v320;
    int32_t v321;
    int32_t v331;
    int32_t v334;
    int32_t v335;
    int32_t v1356;
    int32_t v338;
    int32_t v340;
    int32_t v343;
    uint64_t v366;
    uint64_t v367;
    int32_t v369;
    uint64_t v379;
    uint64_t v380;
    int32_t v382;
    int32_t v383;
    int32_t v392;
    int32_t v397;
    int32_t i;
    int32_t v407;
    int32_t v408;
    Num r426;
    int32_t v1450;
    int32_t v431;
    int32_t v1456;
    int32_t v1466;
    int32_t v1468;
    Num r1485;
    int32_t v510;
    Num r545;
    int32_t v573;
    int32_t v576;
    int32_t v615;
    int32_t v636;
    int32_t v658;
    int32_t v698;
    int32_t v723;
    Num r780;
    Num r793;
    Num r795;
    Num r802;
    Num r819;
    int32_t v824;
    Num r827;
    int32_t v828;
    Num r830;
    int32_t v868;
    int32_t v922;
    int32_t v926;
    Num r928;
    Num r936;
    int32_t v952;
    int32_t v954;
    int32_t v991;
    i32(frame.sp + 0x918) = 1;
    r30 = call_f(f_00297548, 0x103A1C, 1, kKeep, kKeep, d);
    v34 = i32(0x3C3A6C);
    v41 = i32(i32(v34 + 0x34) + 4);
    i32(frame.sp + 0x914) = (to_int(r30 * 255.0f) << 0x18) | 0xFFFFFF;
    v44 = call(f_001D9B60, 0x103A58, frame.sp, kKeep, v34);
    v48 = u8(frame.sp + 8);
    if (v44 == 0) {
        v60 = 0;
        if (i32(i32(i32(0x3C3A6C) + 0x34) + 0x8C) == 0) {
            v78 = call(f_00120C80, 0x103AE8);
            v60 = call(f_00123890, 0x103AF4, v78, v41);
        } else {
            v41 = -1;
            i32(frame.sp + 0x918) = 0;
        }
        v54 = frame.sp + 0x10;
    } else {
        v51 = i32(0x3C3A6C);
        if (v48 != i32(frame.sp + 0x918)) {
            v54 = frame.sp + 0x10;
            v41 = i32(v54 + i32(v51 + 0x28) * 0xC);
            v67 = call(f_00120C80, 0x103AAC);
            v60 = call(f_00123890, 0x103AB8, v67, v41);
        } else {
            v52 = i32(0x3C3A6C);
            i32(frame.sp + 0x918) = 0;
            v54 = frame.sp + 0x10;
            v60 = i32(i32(v52 + 0x28) * 0xC + frame.sp + 0x14);
        }
    }
    i32(frame.sp + 0x910) = 0;
    call(f_002040E0, 0x103B08, frame.sp + 0x910);
    call(f_00201728, 0x103B1C, u8(i32(i32(0x3C3A6C) + 0x2C) + 0x124) & 3);
    call(f_002E27F0, 0x103B24);
    call(f_002E27E8, 0x103B2C);
    v107 = call(f_002016B8, 0x103B40, u8(i32(i32(0x3C3A6C) + 0x2C) + 0x124) & 3);
    i32(frame.sp + 0x91C) = v107 * call(f_002E27F0, 0x103B48);
    v117 = call(f_002040C8, 0x103B54);
    i32(frame.sp + 0x920) = v117 * call(f_002E27E8, 0x103B5C);
    i32(frame.sp + 0x924) = call(f_001023E0, 0x103B68);
    v130 = call(f_0012D018, 0x103B70);
    v136 = i32(0x3C3A6C);
    v137 = i32(frame.sp + 0x920) + i32(frame.sp + 0x91C);
    i32(frame.sp + 0x928) = v137;
    v139 = i32(frame.sp + 0x924) + v137;
    r142 = f32(v136 + 0x14);
    v143 = v130 >= v139 ? v139 : v130;
    r145 = r142 - f32(self + 0x30);
    r148 = r145 / f32(self + 0x34);
    v150 = call(f_002016B8, 0x103BBC, u8(i32(v136 + 0x2C) + 0x124) & 3);
    if (v150 + call(f_002040C8, 0x103BC4) != 0) {
        v159 = call(f_002DE250, 0x103BE0);
        i32(frame.sp + 0x92C) = 0xA;
        i32(frame.sp + 0x92C) = v159 != 0 ? 8 : 0xA;
    } else {
        i32(frame.sp + 0x92C) = 1;
    }
    if (1.0f <= r148) {
        v173 = i32(self + 0x2C);
    } else if (r148 < 0.0f) {
        v173 = i32(self + 0x2C);
    } else {
        v170 = i32(self + 0x40);
        if (v170 < 0) {
            v174 = i32(self + 0x2C);
            goto L103C94;
        }
        if (i32(self + 0x38) < v170) {
            v174 = i32(self + 0x2C);
            goto L103C94;
        }
        v173 = i32(self + 0x2C);
    }
    v178 = v173 + 1;
    if (v173 >= i32(frame.sp + 0x92C)) {
        if (i32(self + 0x280) == 0) {
            i32(self + 0x280) = 1;
            i32(self + 0x4C) = call(f_00337718, 0x103C84);
        }
        call(f_00176710, 0x103C90);
    } else {
        r148 = 0.0f;
        i32(self + 0x2C) = v178;
        f32(self + 0x30) = r142;
        r145 = 0.0f;
        i32(self + 0x38) = 0;
    }
    v174 = i32(self + 0x2C);
L103C94:
    v189 = v174;
    if ((uint32_t)v174 < (uint32_t)0xB) {
        v191 = v174;
        if (v191 != 1) {
            if (v191 == 3) {
                r197 = 9999.0f;
                i32(self + 0x40) = i32(frame.sp + 0x920);
            } else if (v191 == 5) {
                r197 = 9999.0f;
                i32(self + 0x40) = i32(frame.sp + 0x91C);
            } else if (v191 == 7) {
                r197 = 9999.0f;
                i32(self + 0x40) = i32(frame.sp + 0x928);
            } else if (v191 == 9) {
                r197 = 9999.0f;
                i32(self + 0x40) = v143;
            } else {
                r197 = 0.75f;
                i32(self + 0x40) = -1;
            }
            f32(self + 0x34) = r197;
        }
    }
    v212 = v174 < 6;
    if (v189 != 5) {
        if (v212 != 0) {
            i32(self + 0x3C) = 0;
            goto L103D64;
        }
        if (v174 != 7) {
            if (v174 != 9) {
                i32(self + 0x3C) = 0;
                goto L103D64;
            }
            i32(self + 0x3C) = i32(frame.sp + 0x924);
            goto L103D64;
        }
    }
    i32(self + 0x3C) = 0;
L103D64:
    v220 = i32(self + 0x3C);
    r221 = r145 * 500.0f;
    i32(self + 0x38) = to_int(r221) + v220;
    v229 = call(f_0012CBD0, 0x103DA0, v54, i32(self + 0x48));
    v235 = call(f_0012CB28, 0x103DB0, frame.sp, i32(self + 0x48));
    r241 = to_float(i32(self + 0x48));
    if (i32(self + 0x2C) == 9) r241 = min(to_float(i32(self + 0x40)), r221 + to_float(v220));
    v245 = i32(frame.sp + 8);
    if (v235 == 0) {
        r247 = 0.0f;
    } else {
        r247 = to_float(v245);
    }
    if (v229 == 0) {
        r251 = 0.0f - r247;
    } else {
        r251 = to_float(i32(frame.sp + 0x18)) - r247;
    }
    r262 = min(112.0f, max(0.0f, min((r241 - r247) / r251, 1.0f)) * 112.0f);
    if (v229 == 0) r262 = 112.0f;
    v266 = frame.sp + 0x20;
    if (call(f_002DE250, 0x103E50) != 0) {
        if (i32(self + 0x280) == 0) {
            v331 = i32(self + 0x2C);
            goto L103FC4;
        }
        if (i32(self + 0x7C) != 0) {
            v331 = i32(self + 0x2C);
            goto L103FC4;
        }
        v266 = frame.sp + 0x20;
        v271 = call(f_0012CBD0, 0x103E80, v266, i32(self + 0x44));
        v275 = i32(frame.sp + 0x28);
        if (v271 != 0) {
            if (v143 < v275) {
                v331 = i32(self + 0x2C);
                goto L103FC4;
            }
            i32(self + 0x7C) = 1;
            v278 = call(f_00337718, 0x103EA0);
            v281 = i32(frame.sp + 0x24);
            i32(self + 0x4C) = v278;
            call(f_003A778C, 0x103EB0, frame.sp + 0x30, v281);
            i8(frame.sp + 0x30) = call(f_003A9130, 0x103EB8, i8(frame.sp + 0x30));
            if (call(f_003A72D8, 0x103ECC, i32(frame.sp + 0x20), 0x3EB618 /* "car" */) != 0) {
                v317 = u64(0x3EB650 /* " unlocked a new track:" */);
                v318 = u64(0x3EB658 /* "d a new track:" */);
                u64(self + 0x80) = u64(0x3EB648 /* "You have unlocked a new track:" */);
                u64(self + 0x88) = v317;
                u64(self + 0x90) = v318;
                v320 = i8(0x3EB664);
                v321 = i8(0x3EB665);
                i32(self + 0x98) = i32(0x3EB660 /* "track:" */);
                i8(self + 0x9C) = v320;
                i8(self + 0x9D) = v321;
                i8(self + 0x9E) = i8(0x3EB666);
                call(f_003A7068, 0x103FB0, self + 0x180, 0x3EB668 /* "%s!" */, frame.sp + 0x30, v320, v321, 0x3EB648 /* "You have unlocked a new track:" */);
            } else {
                v304 = u64(0x3EB628 /* " unlocked a new car:" */);
                v305 = u64(0x3EB630 /* "d a new car:" */);
                u64(self + 0x80) = u64(0x3EB620 /* "You have unlocked a new car:" */);
                u64(self + 0x88) = v304;
                u64(self + 0x90) = v305;
                v307 = i8(0x3EB63C);
                i32(self + 0x98) = i32(0x3EB638 /* "car:" */);
                i8(self + 0x9C) = v307;
                call(f_003A7068, 0x103F38, self + 0x180, 0x3EB640 /* "The %s!" */, frame.sp + 0x30, v307, v305, 0x3EB620 /* "You have unlocked a new car:" */);
            }
            call(f_00176710, 0x103FB8);
            i32(self + 0x44) = i32(frame.sp + 0x28);
        }
    }
    v331 = i32(self + 0x2C);
L103FC4:
    v334 = v331 < 0xA;
    if (v331 != 9) {
        if (v334 == 0) i32(self + 0x48) = v143;
    } else {
        v335 = i32(self + 0x38);
        i32(self + 0x48) = v335;
        if (v229 != 0) {
            v338 = frame.sp + 0x620;
            if (v335 < i32(frame.sp + 0x18)) goto L104124;
            i32(self + 0x7C) = 1;
            v340 = call(f_00337718, 0x103FF8);
            v343 = i32(frame.sp + 0x14);
            i32(self + 0x4C) = v340;
            call(f_003A778C, 0x104008, frame.sp + 0x20, v343);
            i8(frame.sp + 0x20) = call(f_003A9130, 0x104010, i8(frame.sp + 0x20));
            if (call(f_003A72D8, 0x104024, i32(frame.sp + 0x10), 0x3EB618 /* "car" */) != 0) {
                v379 = u64(0x3EB650 /* " unlocked a new track:" */);
                v380 = u64(0x3EB658 /* "d a new track:" */);
                u64(self + 0x80) = u64(0x3EB648 /* "You have unlocked a new track:" */);
                u64(self + 0x88) = v379;
                u64(self + 0x90) = v380;
                v382 = i8(0x3EB664);
                v383 = i8(0x3EB665);
                i32(self + 0x98) = i32(0x3EB660 /* "track:" */);
                i8(self + 0x9C) = v382;
                i8(self + 0x9D) = v383;
                i8(self + 0x9E) = i8(0x3EB666);
                call(f_003A7068, 0x104108, self + 0x180, 0x3EB668 /* "%s!" */, frame.sp + 0x20, v382, v383, 0x3EB648 /* "You have unlocked a new track:" */);
            } else {
                v366 = u64(0x3EB628 /* " unlocked a new car:" */);
                v367 = u64(0x3EB630 /* "d a new car:" */);
                u64(self + 0x80) = u64(0x3EB620 /* "You have unlocked a new car:" */);
                u64(self + 0x88) = v366;
                u64(self + 0x90) = v367;
                v369 = i8(0x3EB63C);
                i32(self + 0x98) = i32(0x3EB638 /* "car:" */);
                i8(self + 0x9C) = v369;
                call(f_003A7068, 0x104090, self + 0x180, 0x3EB640 /* "The %s!" */, frame.sp + 0x20, v369, v367, 0x3EB620 /* "You have unlocked a new car:" */);
            }
            call(f_00176710, 0x104110);
            v338 = frame.sp + 0x620;
            goto L104124;
        }
    }
    v338 = frame.sp + 0x620;
L104124:
    v392 = v60;
    call(f_00120D10, 0x104130, v338);
    v397 = i32(frame.sp + 0x800);
    if (v397 > 0) {
        i = 1;
        if (i32(frame.sp + 0x620) != i32(i32(i32(0x3C3A6C) + 0x2C) + 0x11C)) {
            for (;;) {
                v407 = i32(0x3C3A6C);
                if (i >= v397) break;
                v408 = i * 0x10;
                ++i;
                if (i32(v338 + v408) == i32(i32(v407 + 0x2C) + 0x11C)) {
                    v392 = v60 + i32(frame.sp + v408 + 0x108);
                    break;
                }
            }
        } else {
            v392 += i32(frame.sp + 0x628);
        }
    }
    r426 = 0.0f;
    call(f_0011C730, 0x1041CC, i32(self + 0x2B0), 0, Num(-234.5f), Num(215.0f), Num(469.0f), Num(195.0f));
    v431 = i32(self + 0x2C);
    if (v431 == 1) {
        f32(self + 0x34) = 0.6f;
        r426 = (1.0f - max(r426, min(r148, 1.0f))) * 70.0f;
    }
    if (v431 > 0) {
        call(f_00299548, 0x104274, i32(self + 0x294), -1, 0xA, 0x3EB690, v60, Num(-17.0f - r426), Num(186.0f), Num(2.0f), Num(1.05f), Num(1.0f));
        call(f_00299548, 0x1042AC, i32(self + 0x294), -1, 0xA, 0x3EB690, v392, Num(181.0f - r426), Num(186.0f), Num(2.0f), Num(1.05f), Num(1.0f));
    }
    call(f_0011C730, 0x1042D8, i32(self + 0x2A8), 0, Num(-204.0f), Num(189.0f), Num(408.0f), Num(30.0f));
    if (i32(frame.sp + 0x918) == 0) {
        call(f_003A7068, 0x10431C, v266, 0x3EB6B8 /* "Event Completed" */);
    } else {
        v510 = call(f_0011D750, 0x1042F4, v41, frame.sp + 0x810);
        call(f_003A7068, 0x104304, v266, 0x3EB698 /* "You Finished %s In The Event" */, v510);
    }
    r545 = 159.0f;
    call(f_00299548, 0x10437C, i32(self + 0x298), -1, 0xA, 0x3EB6C8 /* "Event Pts." */, Num(-83.0f), Num(185.0f), Num(0.0f), Num(1.0f), Num(0.9f));
    call(f_00299548, 0x1043B0, i32(self + 0x298), -1, 0xA, 0x3EB6D8 /* "Total Pts." */, Num(137.0f), Num(185.0f), Num(0.0f), Num(1.0f), Num(0.9f));
    v573 = i32(self + 0x2C);
    v576 = v573 < 4;
    if (v573 >= 2) {
        call(f_0011C730, 0x1043F8, i32(self + 0x2A8), 1, Num(-204.0f), r545, Num(408.0f), Num(27.0f));
        r545 = 132.0f;
        call(f_00299548, 0x104434, i32(self + 0x294), -1, 9, 0x3EB6E8 /* "Hits" */, Num(-189.0f), Num(155.0f), Num(0.0f), Num(1.0f), Num(1.0f));
        v615 = call(f_002E27E8, 0x104440);
        call(f_00299548, 0x104474, i32(self + 0x294), -1, 9, 0x3EB6F0 /* "x %d" */, v615, Num(77.0f), Num(155.0f), Num(0.0f), Num(1.0f), Num(1.0f));
        v636 = call(f_002040C8, 0x10447C);
        call(f_00299548, 0x1044B0, i32(self + 0x294), -1, 0xA, 0x3EB690, v636, Num(69.0f), Num(155.0f), Num(0.0f), Num(1.0f), Num(1.0f));
        v573 = i32(self + 0x2C);
        v576 = v573 < 4;
    }
    v658 = v573 < 6;
    if (v576 == 0) {
        call(f_0011C730, 0x1044FC, i32(self + 0x2A8), 2, Num(-204.0f), Num(132.0f), Num(408.0f), Num(27.0f));
        r545 = 105.0f;
        call(f_00299548, 0x104538, i32(self + 0x294), -1, 9, 0x3EB6F8 /* "Kills" */, Num(-189.0f), Num(128.0f), Num(0.0f), Num(1.0f), Num(1.0f));
        v698 = call(f_002E27F0, 0x104544);
        call(f_00299548, 0x104578, i32(self + 0x294), -1, 9, 0x3EB6F0 /* "x %d" */, v698, Num(77.0f), Num(128.0f), Num(0.0f), Num(1.0f), Num(1.0f));
        v723 = call(f_002016B8, 0x10458C, u8(i32(i32(0x3C3A6C) + 0x2C) + 0x124) & 3);
        call(f_00299548, 0x1045C0, i32(self + 0x294), -1, 0xA, 0x3EB690, v723, Num(69.0f), Num(128.0f), Num(0.0f), Num(1.0f), Num(1.0f));
        v573 = i32(self + 0x2C);
        v658 = v573 < 6;
    }
    if (v658 == 0) {
        r545 = 78.0f;
        call(f_0011C730, 0x104604, i32(self + 0x2A8), 3, Num(-204.0f), Num(105.0f), Num(408.0f), Num(27.0f));
        call(f_00299548, 0x10463C, i32(self + 0x294), -1, 9, 0x3EB700 /* "Reputation Points" */, Num(-189.0f), Num(101.0f), Num(0.0f), Num(1.0f), Num(1.0f));
        v573 = i32(self + 0x2C);
    }
    r780 = r545;
    if (v573 == 4) {
        r780 = 132.0f;
    } else if (v573 >= 5) {
        if (v573 == 6) {
            r780 = 105.0f;
        } else if (v573 == 8) r780 = 78.0f;
    } else if (v573 == 2) r780 = 159.0f;
    r793 = r545;
    if (0.0f <= r148) {
        r795 = 1.0f;
        if (r148 <= 1.0f) {
            if (!(r148 < -1.0f)) {
                if (r795 < r148) {
                    r819 = r545 - r780;
                    goto L10478C;
                }
                r802 = r148 * r148;
                if (!(0.0f < r148)) {
                    r795 = r802 * (r148 * -2.0f) - r148 * (r148 * 3.0f);
                } else {
                    r795 = r802 * (r148 * -2.0f) + r148 * (r148 * 3.0f);
                }
            } else {
                r795 = -1.0f;
            }
            r819 = r545 - r780;
L10478C:
            r793 = r780 + r819 * r795;
        }
    }
    v824 = -1;
    r827 = 1.0f;
    v828 = -1;
    if (0.0f <= r148) {
        r830 = r827;
        if (r148 <= r827) {
            r827 = r145 * 1.5f + r827;
            v824 = (to_int((call_f(f_0039BD68, 0x1047D8, Num(r145 * 4.0f)) * 0.25f + 0.75f) * 255.0f) << 0x18) | 0x3F | 0xFFD000;
            v828 = v824;
            if (i32(self + 0x40) < 0) v828 = (to_int(max(0.0f, min(r830 - r145 * 1.3333334f, r830)) * 255.0f) << 0x18) | 0x3F | 0xFFD000;
            v868 = i32(self + 0x2C);
            if ((uint32_t)v868 < (uint32_t)9) {
                if (v868 == 0) {
                    call(f_00299548, 0x104918, i32(self + 0x298), (to_int(to_float((int32_t)((uint32_t)i32(frame.sp + 0x914) >> 0x18)) * r148) << 0x18) | 0xFFFFFF, 0xC, 0x3EB4E8, v266, Num(0.0f), Num(212.0f), Num(0.0f), Num(r148 * -1.725f + 2.875f), Num(1.0f));
                    v991 = i32(self + 0x2A8);
                    goto L104B30;
                }
                if (v868 != 3) {
                    if (v868 == 4) {
                        r936 = 155.0f;
                        call(f_00299548, 0x1049A0, i32(self + 0x294), -12225, 0xA, 0x3EB690, i32(frame.sp + 0x920), Num(180.0f), Num(155.0f), Num(0.0f), Num(1.0f), Num(1.0f));
                        v952 = i32(self + 0x294);
                        v954 = i32(frame.sp + 0x920);
                    } else {
                        if (v868 == 5) {
                            v922 = i32(self + 0x294);
                            r928 = 128.0f;
                            v926 = v824;
                            goto L104A8C;
                        }
                        if (v868 != 6) {
                            if (v868 == 7) {
                                v922 = i32(self + 0x294);
                                v926 = v824;
                                r928 = 101.0f;
                                goto L104A8C;
                            }
                            if (v868 != 8) goto L104B2C;
                            call(f_00299548, 0x104B00, i32(self + 0x294), -12225, 0xA, 0x3EB690, i32(frame.sp + 0x928), Num(180.0f), Num(101.0f), Num(0.0f), Num(1.0f), Num(1.0f));
                            call(f_00299548, 0x104B2C, i32(self + 0x294), v828, 0xA, 0x3EB690, i32(frame.sp + 0x928), Num(180.0f), Num(101.0f), Num(0.0f), r827, Num(1.0f));
                            goto L104B2C;
                        }
                        r936 = 128.0f;
                        call(f_00299548, 0x104A30, i32(self + 0x294), -12225, 0xA, 0x3EB690, i32(frame.sp + 0x91C), Num(180.0f), Num(128.0f), Num(0.0f), Num(1.0f), Num(1.0f));
                        v952 = i32(self + 0x294);
                        v954 = i32(frame.sp + 0x91C);
                    }
                    call(f_00299548, 0x104A5C, v952, v828, 0xA, 0x3EB690, v954, Num(180.0f), r936, Num(0.0f), r827, Num(1.0f));
                    v991 = i32(self + 0x2A8);
                    goto L104B30;
                }
                v922 = i32(self + 0x294);
                r928 = 155.0f;
                v926 = v824;
L104A8C:
                call(f_00299548, 0x104AA4, v922, v926, 0xA, 0x3EB690, i32(self + 0x38), Num(180.0f), r928, Num(0.0f), Num(1.0f), Num(1.0f));
                v991 = i32(self + 0x2A8);
                goto L104B30;
            }
        }
    }
L104B2C:
    v991 = i32(self + 0x2A8);
L104B30:
    call(f_0011C730, 0x104B54, v991, 4, Num(-204.0f), r793, Num(408.0f), Num(30.0f));
    if (call(f_002DE250, 0x104B5C) == 0) {
        v1087 = i32(self + 0x2AC);
        r1096 = call_f(f_0029DD80, 0x104BE8, v1087, 0) + -22.5f;
        r1108 = call_f(f_0029DD80, 0x104C1C, i32(self + 0x2AC), 0);
        call(f_0011C730, 0x104C38, i32(self + 0x2AC), 0, Num(-22.5f), r793, r1108, Num(29.0f));
        call(f_0011C730, 0x104C54, i32(self + 0x2AC), 1, r1096, r793, Num(204.0f - r1096), Num(29.0f));
        call(f_0011C730, 0x104C80, i32(self + 0x2AC), 2, Num(-15.0f), Num(r793 + -12.0f), r262, Num(6.0f));
        call(f_00299548, 0x104CC4, i32(self + 0x298), -1, 9, 0x3EB718 /* "Total Rep. Pts." */, Num(-189.0f), Num(r793 + -2.0f), Num(0.0f), Num(1.05f), Num(0.9f));
        if (i32(self + 0x2C) >= 0xA) {
            v1165 = i32(frame.sp + 0x18);
            if (v229 == 0) {
                call(f_00299548, 0x104D84, i32(self + 0x294), (int32_t)0xFFF5B233u, 0xC, 0x3EB758 /* "You have unlocked everything!!!" */, Num(0.0f), Num(45.0f), Num(0.0f), Num(1.05f), Num(1.0f));
            } else {
                v1169 = v1165 - i32(self + 0x48);
                if (v1169 < 2) {
                    v1174 = 0x3EB750;
                } else {
                    v1174 = 0x3EB748;
                }
                call(f_00299548, 0x104D44, i32(self + 0x294), (int32_t)0xFFF5B233u, 0xC, 0x3EB728 /* "%d Point%s to next unlockable" */, v1169, v1174, Num(0.0f), Num(45.0f), Num(0.0f), Num(1.05f), Num(1.0f));
            }
        }
    } else {
        v1050 = call(f_00176768, 0x104B6C);
        v1055 = call(f_00125388, 0x104B78, i32(v1050 + 0x40));
        v1063 = call(f_00125558, 0x104B90, i32(v1055 + 4));
        call(f_00299548, 0x104BD0, i32(self + 0x298), -1, 0xC, 0x3EB4E8, v1063 + 0x28, Num(0.0f), Num(r793 + -2.0f), Num(0.0f), Num(1.05f), Num(0.9f));
    }
    if (call(f_002DE250, 0x104D8C) == 0 && 0.0f <= r148 && r148 <= 1.0f) {
        v1220 = i32(self + 0x2C);
        if (v1220 == 9) {
            call(f_00299548, 0x104E20, i32(self + 0x294), v824, 0xA, 0x3EB690, i32(self + 0x38), Num(180.0f), Num(r793 + -5.0f), Num(0.0f), Num(1.0f), Num(1.0f));
        } else if (v1220 == 0xA) {
            r1229 = r793 + -5.0f;
            call(f_00299548, 0x104E70, i32(self + 0x294), -12225, 0xA, 0x3EB690, v143, Num(180.0f), r1229, Num(0.0f), Num(1.0f), Num(1.0f));
            call(f_00299548, 0x104E9C, i32(self + 0x294), v828, 0xA, 0x3EB690, v143, Num(180.0f), r1229, Num(0.0f), r827, Num(1.0f));
        }
    }
    v1280 = call(f_002DE250, 0x104EA4);
    v1283 = i32(self + 0x2C);
    if (v1280 == 0 && v1283 < 9) {
        call(f_00299548, 0x104EF8, i32(self + 0x294), -1, 0xA, 0x3EB778 /* "%6d" */, i32(frame.sp + 0x924), Num(180.0f), Num(r793 + -5.0f), Num(0.0f), Num(1.0f), Num(1.0f));
        v1283 = i32(self + 0x2C);
    }
    if ((uint32_t)v1283 < (uint32_t)0xB) {
        v1310 = v1283;
        if (v1310 != 0) {
            if (v1310 != 5 && v1310 != 6) {
                if (v1310 != 7) {
                    if (v1310 != 8) {
                        if (v1310 != 9) {
                            if (v1310 != 0xA) goto L1050B8;
                            if (v1283 == i32(frame.sp + 0x92C) && 1.0f < r148) call(f_00299548, 0x104F7C, i32(self + 0x294), -1, 0xA, 0x3EB690, v143, Num(180.0f), Num(r793 + -5.0f), Num(0.0f), Num(1.0f), Num(1.0f));
                        }
                        call(f_00299548, 0x104FC4, i32(self + 0x294), -1, 0xA, 0x3EB690, i32(frame.sp + 0x928), Num(180.0f), Num(101.0f), Num(0.0f), Num(1.0f), Num(1.0f));
                        v1283 = i32(self + 0x2C);
                    }
                    if (v1283 == i32(frame.sp + 0x92C)) {
                        v1356 = i32(frame.sp + 0x928);
                        if (1.0f < r148) call(f_00299548, 0x105028, i32(self + 0x294), -1, 0xA, 0x3EB690, v1356, Num(180.0f), Num(101.0f), Num(0.0f), Num(1.0f), Num(1.0f));
                    }
                }
                call(f_00299548, 0x105070, i32(self + 0x294), -1, 0xA, 0x3EB690, i32(frame.sp + 0x91C), Num(180.0f), Num(128.0f), Num(0.0f), Num(1.0f), Num(1.0f));
            }
            call(f_00299548, 0x1050B8, i32(self + 0x294), -1, 0xA, 0x3EB690, i32(frame.sp + 0x920), Num(180.0f), Num(155.0f), Num(0.0f), Num(1.0f), Num(1.0f));
L1050B8:
            call(f_00299548, 0x105100, i32(self + 0x298), i32(frame.sp + 0x914), 0xC, 0x3EB4E8, v266, Num(0.0f), Num(212.0f), Num(0.0f), Num(1.15f), Num(0.9f));
        }
        if (call(f_002DE250, 0x105108) != 0) {
            v1450 = i32(self + 0x280);
            goto L105164;
        }
        if (i32(self + 0x2C) < 9) call(f_00299548, 0x105160, i32(self + 0x294), -1, 0xA, 0x3EB778 /* "%6d" */, i32(frame.sp + 0x924), Num(180.0f), Num(r793 + -5.0f), Num(0.0f), Num(1.0f), Num(1.0f));
    }
    v1450 = i32(self + 0x280);
L105164:
    if (v1450 != 0) {
        v1456 = i32(self + 0x7C);
    } else {
        call(f_00103418, 0x105178, self, i32(self + 0x2C));
        v1456 = i32(self + 0x7C);
    }
    if (v1456 == 0) {
        if (i32(self + 0x280) != 0) {
            call(f_00103760, 0x1051A4, self);
            v1456 = i32(self + 0x7C);
        }
    } else {
        call(f_00103548, 0x10518C, self);
        v1456 = i32(self + 0x7C);
    }
    if (v1456 == 0) {
        v1466 = i32(self + 0x280);
        if (v1466 == 0) return ret(v1466);
    }
    v1468 = call(f_00337718, 0x1051C4);
    r1485 = max(0.0f, 2.0f - to_float(v1468 - i32(self + 0x4C)) * 0.001f);
    call(f_0023BD58, 0x10520C, i32(0x433310), r1485);
    v1466 = call(f_00268590, 0x105214, r1485);
    return ret(v1466);
}
DECOMP_PORT_INSIDE(001039B0, 0)

static void decomp_00105270(void) {
    Frame frame(0x6C0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v43;
    int32_t v110;
    if (i32(0x433368) == 0 || call(f_001DA170, 0x1052C0) == 0) {
        int32_t v24 = 1;
        int32_t v26 = 1;
        int32_t v29 = i32(i32(i32(0x3C3A6C) + 0x34) + 4);
        int32_t v30 = call(f_001D9B60, 0x1052E8, frame.sp);
        int32_t v34 = u8(frame.sp + 8);
        if (v30 == 0) {
            int32_t v66 = call(f_00120C80, 0x105364);
            v43 = call(f_00123890, 0x105370, v66, v29);
        } else {
            int32_t v36 = i32(0x3C3A6C);
            if (v34 != v24) {
                v29 = i32(i32(v36 + 0x28) * 0xC + frame.sp + 0x10);
                int32_t v50 = call(f_00120C80, 0x10532C);
                v43 = call(f_00123890, 0x105338, v50, v29);
            } else {
                v24 = 0;
                v43 = i32(i32(v36 + 0x28) * 0xC + frame.sp + 0x14);
            }
            v26 = i32(i32(i32(0x3C3A6C) + 0x28) * 0xC + frame.sp + 0x18) != 0 ? 0 : v26;
        }
        int32_t v74 = i32(0x3C3A6C);
        if (v26 != 0) {
            Num r78 = call_f(f_0011DC10, 0x105384, i32(v74 + 0x20));
            Num r89 = call_f(f_0011DC90, 0x105394, i32(i32(0x3C3A6C) + 0x20)) - 5.0f;
            Num r92 = call_f(f_0029DD80, 0x1053AC, i32(self + 0x28C), 0);
            call(f_0011C730, 0x1053D4, i32(self + 0x28C), 0, Num(r78 - r92 * 0.5f), r89, Num(0.0f), Num(0.0f));
            int32_t v105 = v29;
            if (v24 == 0) {
                call(f_003A7068, 0x105400, frame.sp, 0x3EB690, v43);
                v110 = i32(self + 0x28C);
            } else {
                call(f_0011D750, 0x1053E4, v105, frame.sp);
                v110 = i32(self + 0x28C);
            }
            Num r140 = r89 - call_f(f_0029DC50, 0x105410, v110, 0) * 0.5f - 6.0f;
            call(f_002991B0, 0x105460, i32(self + 0x290), (int32_t)0xFF000000u, 0x14, 0x3EB4E8, frame.sp, Num(r78 + 2.0f), Num(r140 - 2.0f), Num(0.0f));
            call(f_002991B0, 0x105488, i32(self + 0x290), -1, 0x14, 0x3EB4E8, frame.sp, r78, r140, Num(0.0f));
        }
    }
    int32_t v163 = call(f_00337718, 0x105490);
    int32_t v170 = v163 - i32(self + 0x20);
    if (x0 < max(to_float(v170) * 0.001f, 0.0f)) v170 = call(f_00102488, 0x1054D4, 0);
    return ret(v170);
}
DECOMP_PORT(00105270, 0)

static void decomp_00105510(void) {
    Frame frame(0xD30);
    const int32_t self = arg(0);
    Num r260;
    Num r264;
    int32_t v268;
    int32_t m;
    int32_t v278;
    Num r25;
    Num r28;
    Num r31;
    int32_t v33;
    Num r36;
    int32_t v290;
    int32_t v295;
    int32_t v301;
    int32_t v49;
    int32_t v304;
    Num r64;
    int32_t v331;
    int32_t v82;
    int32_t v86;
    int32_t v90;
    int32_t v358;
    int32_t v360;
    int32_t v363;
    Num r375;
    Num r379;
    Num r384;
    int32_t v393;
    int32_t v395;
    int32_t v143;
    int32_t v144;
    int32_t v145;
    int32_t i;
    int32_t v396;
    int32_t v400;
    int32_t n;
    int32_t v403;
    int32_t v151;
    int32_t v405;
    int32_t v409;
    int32_t v158;
    int32_t v162;
    int32_t v421;
    int32_t v424;
    int32_t v169;
    int32_t v170;
    int32_t j;
    int32_t v172;
    int32_t v174;
    int32_t v430;
    int32_t v435;
    int32_t v181;
    int32_t v437;
    int32_t v184;
    int32_t v189;
    int32_t v191;
    int32_t v195;
    int32_t k;
    int32_t v463;
    int32_t v210;
    int32_t v217;
    int32_t v225;
    int32_t v226;
    int32_t v227;
    int32_t v231;
    int32_t v233;
    int32_t v241;
    int32_t v245;
    int32_t v249;
    int32_t v253;
    r25 = call_f(f_0011DBD0, 0x105564) - 280.0f;
    i32(frame.sp + 0xC50) = 0;
    r28 = r25 + 85.0f;
    r31 = call_f(f_0011DBC0, 0x10557C);
    v33 = call(f_00120B40, 0x105584);
    r36 = r31;
    i32(frame.sp + 0xC54) = call(f_001D9B60, 0x105594, frame.sp);
    call(f_003A5FD0, 0x1055AC, frame.sp + 0x620, 0, 0xF8);
    v49 = i32(frame.sp + 0xC54);
    if (v33 != 0) {
        call(f_00120B10, 0x1055C8, frame.sp + 0x620);
        r64 = r25 - 5.0f;
        i32(frame.sp + 0xC50) = 1;
        call(f_0011E668, 0x105600, 0x46000000, r64, r36, Num(285.0f), Num(22.0f));
        call(f_00103318, 0x105620, r64, r36, Num(r25 + 280.0f), Num(r36 - 260.0f));
        v82 = i32(frame.sp + 0xC24);
        v86 = call(f_00120C80, 0x105634);
        v90 = call(f_00125388, 0x10563C, v86);
        call(f_0011B8C8, 0x105668, -1, 9, 0x3EB810 /* "Standings after %d of %d rounds" */, v82 + 1, i32(v90 + 0x18), Num(1.0f), r25, r36);
        r36 -= 30.0f;
        call(f_0011B8C8, 0x105698, -1, 9, 0x3EB830 /* "Place" */, Num(1.1f), r25, r36);
        call(f_0011B8C8, 0x1056BC, -1, 9, 0x3EB838 /* "Name" */, Num(1.1f), r28, r36);
        v49 = i32(frame.sp + 0xC54);
    }
    v143 = i32(frame.sp + 0xC20);
    if (v49 == 0) {
        if (v143 != 0) {
            v225 = 0;
            if (v143 <= 0) goto L10590C;
            v226 = 0;
            for (;;) {
                v227 = v225 + 1;
                for (;;) {
                    v231 = v226 < call(f_00213260, 0x10589C);
                    v143 = i32(frame.sp + 0xC20);
                    if (v231 == 0) break;
                    v233 = call(f_00213238, 0x1058B0, v226);
                    v241 = v225 * 0xC;
                    if (i32(v233 + 0x11C) == i32(frame.sp + v241 + 0x620)) {
                        v245 = call(f_00123798, 0x1058D8, i32(v233 + 0x10));
                        v249 = frame.sp + v241 + 0x628;
                        i32(v249) = i32(v249) + v245;
                        v143 = i32(frame.sp + 0xC20);
                        break;
                    }
                    ++v226;
                }
                v225 = v227;
                v226 = 0;
                if (v225 >= v143) goto L10590C;
            }
        } else {
            k = 0;
            v145 = call(f_00213260, 0x10581C);
            i32(frame.sp + 0xC20) = v145;
            if (i32(frame.sp + 0xC54) < v145) {
                for (;;) {
                    v210 = call(f_00213238, 0x105840, k);
                    v217 = k * 0xC;
                    ++k;
                    i32(frame.sp + v217 + 0x620) = i32(v210 + 0x11C);
                    i32(frame.sp + v217 + 0x628) = call(f_00123798, 0x105860, i32(v210 + 0x10));
                    v143 = i32(frame.sp + 0xC20);
                    if (k >= v143) goto L10590C;
                }
            }
        }
    } else {
        v144 = 1;
        if (v143 != 0) {
            v169 = 0;
            if (v143 <= 0) goto L10590C;
            v170 = i32(frame.sp);
            for (;;) {
                j = 0;
                if (v170 <= 0) {
                    ++v169;
                } else {
                    v172 = v169 + 1;
                    for (;;) {
                        v174 = call(f_00213238, 0x105778, j);
                        v181 = v169 * 0xC;
                        v184 = i32(frame.sp);
                        if (i32(v174 + 0x11C) == i32(frame.sp + v181 + 0x620)) {
                            v189 = i32(j * 0xC + frame.sp + 0x10);
                            if (v189 == -1) {
                                v189 = v144;
                                v144 = v189 + 1;
                            }
                            v169 = v172;
                            v191 = call(f_00123798, 0x1057BC, v189);
                            v195 = frame.sp + v181 + 0x628;
                            i32(v195) = i32(v195) + v191;
                            v143 = i32(frame.sp + 0xC20);
                            break;
                        }
                        ++j;
                        v143 = i32(frame.sp + 0xC20);
                        if (j >= v184) {
                            v169 = v172;
                            break;
                        }
                    }
                }
                v170 = i32(frame.sp);
                if (v169 >= v143) goto L10590C;
            }
        } else {
            v145 = i32(frame.sp);
            i = 0;
            i32(frame.sp + 0xC20) = v145;
            if (v143 < v145) {
                for (;;) {
                    v151 = call(f_00213238, 0x1056F8, i);
                    v158 = i * 0xC;
                    i32(frame.sp + v158 + 0x620) = i32(v151 + 0x11C);
                    v162 = i32(frame.sp + v158 + 0x10);
                    if (v162 == -1) {
                        v162 = v144;
                        ++v144;
                    }
                    ++i;
                    i32(frame.sp + v158 + 0x628) = call(f_00123798, 0x105730, v162);
                    v143 = i32(frame.sp + 0xC20);
                    if (i >= i32(frame.sp)) goto L10590C;
                }
            }
        }
    }
    v143 = v145;
L10590C:
    v253 = v143 + 9;
    if (v143 <= 0) {
        i32(self + 0xC) = 1;
    } else {
        i32(self + 0xC) = quotient(v253, 0xA);
    }
    r260 = f32(self + 0x10);
    r264 = f32(i32(0x3C3A6C) + 0x14);
    if (5.0f < r264 - r260) {
        v268 = i32(self + 8);
    } else {
        if (!(r264 < r260)) goto L10598C;
        v268 = i32(self + 8);
    }
    f32(self + 0x10) = r264;
    i32(self + 8) = v268 + 1;
    if (v268 + 1 >= i32(self + 0xC)) i32(self + 8) = 0;
L10598C:
    m = 0;
    if (v143 > 0) {
        for (;;) {
            v278 = m * 0xC;
            ++m;
            i32(v278 + frame.sp + 0x624) = -1;
            if (m >= i32(frame.sp + 0xC20)) break;
        }
    }
    call(f_003A6130, 0x1059D8, frame.sp + 0x620, i32(frame.sp + 0xC20), 0xC, 0x106EE8);
    v290 = i32(self + 8);
    v295 = v290 * 0xA;
    if (v295 < i32(frame.sp + 0xC20)) {
        for (;;) {
            v301 = v295 + 1;
            v304 = v295 * 0xC;
            i32(frame.sp + v304 + 0x624) = v301;
            r36 -= 20.0f;
            if (i32(frame.sp + 0xC50) != 0) {
                call(f_0011B8C8, 0x105A5C, -1, 9, 0x3EB690, v301, Num(1.0f), r25, r36);
                v331 = call(f_0012A560, 0x105A70, i32(frame.sp + v304 + 0x620));
                call(f_0011B8C8, 0x105A94, -1, 9, 0x3EB4E8, v331 + 8, Num(1.0f), r28, r36);
                v290 = i32(self + 8);
            }
            v295 = v301;
            if (v301 >= v290 * 0xA + 0xA || v301 >= i32(frame.sp + 0xC20)) break;
        }
    }
    v358 = i32(0x3C3A6C);
    v360 = i32(v358 + 0x18);
    if (v360 == 1 || v33 == 0) {
        v363 = 0;
        if (v360 > 0) {
            for (;;) {
                r375 = call_f(f_0011DC50, 0x105B08, v363) + 20.0f;
                r379 = call_f(f_0011DC90, 0x105B1C, v363) - 5.0f;
                r384 = 40.0f;
                if (v33 != 0) r384 = 60.0f;
                call(f_00103318, 0x105B5C, r375, Num(r379 + 5.0f), Num(r375 + 210.0f), Num(r379 - r384));
                v393 = -4;
                v395 = -5;
                v396 = call(f_0012A2D8, 0x105B6C, v363);
                v400 = i32(v396 + 4);
                if (i32(frame.sp + 0xC54) == 0) {
                    v424 = 0;
                    v403 = v363 + 1;
                    for (;;) {
                        if (v424 >= call(f_00213260, 0x105C00)) break;
                        v430 = call(f_00213238, 0x105C14, v424);
                        ++v424;
                        if (i32(v430 + 0x11C) == v400) {
                            v393 = i32(v430 + 0x10);
                            break;
                        }
                    }
                } else {
                    n = 0;
                    if (i32(frame.sp) <= 0) {
                        v403 = v363 + 1;
                    } else {
                        v403 = v363 + 1;
                        for (;;) {
                            v405 = call(f_00213238, 0x105B90, n);
                            v409 = i32(frame.sp);
                            if (i32(v405 + 0x11C) == v400) {
                                if (u8(frame.sp + 8) != 0) {
                                    v395 = i32(n * 0xC + frame.sp + 0x14);
                                    break;
                                }
                                v421 = i32(n * 0xC + frame.sp + 0x10);
                                v393 = ~v421 == 0 ? 1 : v421;
                                break;
                            }
                            ++n;
                            if (n >= v409) break;
                        }
                    }
                }
                v435 = v393;
                if (v393 <= 0) {
                    if (v395 >= 0) {
                        if (v395 != 1) {
                            v463 = 0x3EB860 /* "Points" */;
                        } else {
                            v463 = 0x3EB858 /* "Point" */;
                        }
                        call(f_0011B8C8, 0x105CC4, -1, 9, 0x3EB850 /* "%d %s" */, v395, v463, Num(2.0f), Num(r375 + 10.0f), r379);
                    }
                } else {
                    v437 = call(f_0011D750, 0x105C40, v435, frame.sp + 0xC30);
                    call(f_0011B8C8, 0x105C70, -1, 9, 0x3EB840 /* "%s Place" */, v437, Num(2.0f), Num(r375 + 10.0f), r379);
                }
                if (v33 != 0) call(f_0011B8C8, 0x105CF8, -1, 9, 0x3EB868 /* "in the round" */, Num(1.0f), Num(r375 + 10.0f), Num(r379 - 32.0f));
                v363 = v403;
                v358 = v363 < v360;
                if (v358 == 0) break;
            }
        }
    }
    return ret(v358);
}
DECOMP_PORT(00105510, 0)

static void decomp_00105D50(void) {
    Frame frame(0x70);
    if ((i32(i32(i32(0x3C3A6C) + 0x30) + 0x280) & 0x10) != 0) {
        call(f_003A7068, 0x105D98, frame.sp, 0x3EB878 /* "Press %s to RACE" */, i32(0x433090));
        call(f_0011CA78, 0x105DC4, 1, 0x14, Num(0.0f), Num(125.0f), Num(380.0f), Num(24.0f));
        call(f_0011B960, 0x105DF4, -1, 0x14, 0x3EB4E8, frame.sp, Num(1.2f), Num(0.0f), Num(125.0f));
    }
    int32_t v51 = i32(0x3C3A6C);
    int32_t v54 = i32(v51 + 0x10);
    int32_t v59 = 0;
    if (f32(v54 + 0x10) + 8.0f < f32(v51 + 0x14)) {
        if (f32(v54 + 0x18) <= 0.0f) {
            v59 = 1;
        } else {
            v51 = i32(0x3C3A6C);
        }
    }
    int32_t v64 = i32(i32(v51 + 0x30) + 0x280);
    int32_t v66 = (v64 & 0x30) ^ 0x10;
    if (v66 == 0) {
        v66 = v64 & 0x10;
        if (v66 == 0 && v59 != 0) v66 = call(f_00115570, 0x105E74);
    }
    return ret(v66);
}
DECOMP_PORT(00105D50, 0)

static void decomp_00105E90(void) {
    Frame frame(0x40);
    call(f_001AA150, 0x105EAC);
    int32_t v11 = 0;
    int32_t v12 = 0x4330B0;
    for (;;) {
        i32(v12) = 0;
        v11 += 0x10;
        i32(v12 + 4) = 0;
        i32(v12 + 8) = 0;
        i32(v12 + 0xC) = 0;
        i32(v12 + 0x10) = 0;
        i32(v12 + 0x14) = 0;
        i32(v12 + 0x18) = 0;
        i32(v12 + 0x1C) = 0;
        i32(v12 + 0x20) = 0;
        i32(v12 + 0x24) = 0;
        i32(v12 + 0x28) = 0;
        i32(v12 + 0x2C) = 0;
        i32(v12 + 0x30) = 0;
        i32(v12 + 0x34) = 0;
        i32(v12 + 0x38) = 0;
        i32(v12 + 0x3C) = 0;
        v12 += 0x40;
        if ((uint32_t)v11 >= (uint32_t)0x80) {
            i32(0x4332B0) = 0;
            i32(0x4332B4) = call(f_00337718, 0x105F18);
            i32(0x4332B8) = 0;
            call(f_0011EB68, 0x105F2C, 0x3EB890 /* "overlay.gtx" */);
            call(f_0011B068, 0x105F34);
            call(f_0011D800, 0x105F3C);
            i32(0x4332E4) = call(f_00211150, 0x105F44);
            i32(0x4332F0) = call(f_0013D460, 0x105F4C);
            i32(0x433310) = call(f_0023BF38, 0x105F5C, 0x3EB8A0 /* "dashboard" */);
            call(f_00137940, 0x105F7C, 4, 0x3EB8B0 /* "effects_volume" */, 0x3C3A68);
            int32_t mode_state = call(f_00176798, 0x105F84);
            i32(0x4332D8) = 0;
            i32(0x4332E0) = mode_state;
            if (mode_state == 2 && call(f_00213260, 0x105F9C) >= 2) i32(0x4332D8) = 1;
            i32(0x4332DC) = 1;
            if (i32(0x4332E0) == 0) i32(0x4332DC) = 0;
            call(f_00101F18, 0x105FD0);
            call(f_0011D2C8, 0x105FE0, i32(i32(0x3C3A6C) + 0x18));
            return tail(frame, f_00106210);
        }
    }
}
DECOMP_PORT(00105E90, kDiffNoResult)

static void decomp_00105FF8(void) {
    Frame frame(0x60);
    int32_t v39;
    int32_t v47;
    int32_t v55;
    int32_t v63;
    int32_t v79;
    int32_t v87;
    int32_t v95;
    int32_t v103;
    int32_t i = 0;
    if (i32(i32(0x3C3A6C) + 0x18) > 0) {
        for (;;) {
            int32_t v18 = i32(i * 0x10 + 0x433330);
            int32_t v19 = i32(0x3C3A6C);
            if (v18 != 0) {
                call_at(i32(i32(v18) + 8), 0x10605C, v18, 3);
                v19 = i32(0x3C3A6C);
            }
            ++i;
            if (i >= i32(v19 + 0x18)) break;
        }
    }
    int32_t v31 = i32(0x433324);
    if (v31 == 0) {
        v39 = i32(0x433318);
    } else {
        call_at(i32(i32(v31) + 8), 0x1060A8, v31, 3);
        v39 = i32(0x433318);
    }
    if (v39 == 0) {
        v47 = i32(0x43331C);
    } else {
        call_at(i32(i32(v39) + 8), 0x1060C4, v39, 3);
        i32(0x433318) = 0;
        v47 = i32(0x43331C);
    }
    if (v47 == 0) {
        v55 = i32(0x4332C8);
    } else {
        call_at(i32(i32(v47) + 8), 0x1060E4, v47, 3);
        i32(0x43331C) = 0;
        v55 = i32(0x4332C8);
    }
    if (v55 == 0) {
        int32_t v64 = i32(0x433370);
        if (v64 != 0) call_at(i32(i32(v64) + 8), 0x106124, v64, 3);
        v63 = i32(0x433368);
    } else {
        call_at(i32(i32(v55) + 0x10), 0x106104, v55);
        v63 = i32(0x433368);
    }
    if (v63 == 0) {
        v79 = i32(0x43336C);
    } else {
        call_at(i32(i32(v63) + 8), 0x106144, v63, 3);
        v79 = i32(0x43336C);
    }
    if (v79 == 0) {
        v87 = i32(0x433320);
    } else {
        call_at(i32(i32(v79) + 8), 0x106160, v79, 3);
        v87 = i32(0x433320);
    }
    if (v87 == 0) {
        v95 = i32(0x433378);
    } else {
        call_at(i32(i32(v87) + 8), 0x10617C, v87, 3);
        i32(0x433320) = 0;
        v95 = i32(0x433378);
    }
    if (v95 == 0) {
        v103 = i32(0x433374);
    } else {
        call_at(i32(i32(v95) + 8), 0x10619C, v95, 3);
        v103 = i32(0x433374);
    }
    if (v103 != 0) {
        call_at(i32(i32(v103) + 8), 0x1061B8, v103, 3);
        i32(0x433374) = 0;
    }
    call(f_003A5FD0, 0x1061CC, 0x433318, 0, 0x64);
    call(f_0023BDE0, 0x1061D4, 0x433310);
    call(f_0011B200, 0x1061DC);
    call(f_0011D7C8, 0x1061E4);
    call(f_0011EB40, 0x1061EC);
    return tail(frame, f_001AA150);
}
DECOMP_PORT(00105FF8, kDiffNoResult)

static void decomp_00106210(void) {
    Frame frame(0x40);
    int32_t v43;
    int32_t v50;
    call(f_0023BD58, 0x106238, i32(0x433310), Num(1.0f));
    int32_t v15 = i32(0x433324);
    call_at(i32(i32(v15) + 0x1C), 0x106254, v15);
    int32_t v22 = i32(0x433370);
    call_at(i32(i32(v22) + 0x1C), 0x106268, v22);
    int32_t v29 = i32(0x43336C);
    call_at(i32(i32(v29) + 0x1C), 0x10627C, v29);
    int32_t v36 = i32(0x433368);
    if (v36 == 0) {
        v43 = i32(0x433320);
    } else {
        call_at(i32(i32(v36) + 0x1C), 0x106298, v36);
        v43 = i32(0x433320);
    }
    if (v43 == 0) {
        v50 = i32(0x43331C);
    } else {
        call_at(i32(i32(v43) + 0x1C), 0x1062B4, v43);
        v50 = i32(0x43331C);
    }
    if (v50 != 0) call_at(i32(i32(v50) + 0x1C), 0x1062D0, v50);
    int32_t i = 0;
    if (i32(i32(0x3C3A6C) + 0x18) > 0) {
        int32_t v61 = 0x433328;
        for (;;) {
            int32_t v62 = i32(v61 + 8);
            ++i;
            call_at(i32(i32(v62) + 0x1C), 0x1062FC, v62);
            int32_t v69 = i32(0x3C3A6C);
            i32(v61) = 0;
            v61 += 0x10;
            if (i >= i32(v69 + 0x18)) break;
        }
    }
    call(f_0011D2B8, 0x10631C);
    return tail(frame, f_00106928);
}
DECOMP_PORT(00106210, kDiffNoResult)

// RaceDrawGameplayViewports
static void decomp_00106338(void) {
    Frame frame(0x50);
    int32_t v64;
    i32(0x4332E8) = call(f_00211410, 0x10634C);
    f32(0x4332EC) = call_f(f_002114D0, 0x10635C);
    i32(0x4332F4) = call(f_00211378, 0x106364);
    call(f_00297A88, 0x106370, frame.sp);
    call(f_0034D7D0, 0x106378, frame.sp);
    call(f_0034F760, 0x106380);
    call(f_0034DFE0, 0x106388, 8);
    call(f_0034DFE0, 0x106390, 4);
    call(f_0034DEC0, 0x106398, 0x80);
    if (call(f_00116AC8, 0x1063A0) == 0) {
        v64 = i32(0x4332F4);
    } else {
        call(f_0034E530, 0x1063CC, Num(1.0f), Num(1000.0f), Num(1.4396001f));
        call(f_0011C788, 0x1063D4);
        call(f_00115E80, 0x1063DC);
        call(f_0011CA48, 0x1063E4, -1);
        call(f_0011D298, 0x1063EC);
        v64 = i32(0x4332F4);
    }
    Num r67 = 0.8262564f;
    if (v64 < 3) r67 = 1.4396001f;
    call(f_0034E530, 0x10642C, Num(1.0f), Num(1000.0f), r67);
    call(f_00101618, 0x106434);
    call(f_00101C00, 0x10643C);
    call(f_0011D298, 0x106444);
    return ret(call(f_0034F710, 0x10644C));
}
DECOMP_PORT_INSIDE(00106338, 0)

static void decomp_00106460(void) {
    Frame frame(0x70);
    int32_t v9 = call(f_00337718, 0x106480);
    int32_t v16 = i32(0x4332D0);
    i32(0x4332D0) = v9;
    f32(0x4332D4) = max(to_float(v9 - v16) * 0.001f, 0.0f);
    call(f_00297A88, 0x1064C4, frame.sp);
    call(f_0034D7D0, 0x1064CC, frame.sp);
    call(f_0034E530, 0x1064F0, Num(1.0f), Num(1000.0f), Num(1.4398968f));
    call(f_0034DFE0, 0x1064F8, 8);
    call(f_0034DFE0, 0x106500, 4);
    call(f_0034E818, 0x106508);
    i32(0x4332F8) = 0;
    i32(0x433300) = call(f_002112E8, 0x106514, 0);
    i32(0x433304) = call(f_00213238, 0x106524, i32(i32(0x3C3A6C) + 0x28));
    int32_t v65 = i32(i32(0x3C3A6C) + 0x2C);
    int32_t v66 = i32(v65 + 8);
    i32(0x43330C) = v65 + 0xC;
    i32(0x433308) = v66;
    f32(0x4332EC) = call_f(f_002114D0, 0x106544);
    call(f_001286E0, 0x106558);
    call(f_0011D298, 0x106560);
    call(f_0034E7E8, 0x106568);
    call(f_0034DEC0, 0x106570, 4);
    return ret(call(f_0034DEC0, 0x106578, 8));
}
DECOMP_PORT(00106460, 0)

static void decomp_00106590(void) {
    return tail(f_0011D2B8);
}
DECOMP_PORT(00106590, 0)

static void decomp_00106598(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1065AC, 0x4330A8);
    Num r10 = f32(0x3F0FF4);
    i32(0x4330A0) = (int32_t)0xFFFF0000u;
    i32(0x43309C) = 0x7F000000;
    f32(0x433094) = r10;
    i32(0x433090) = i32(0x3C3A58);
    i32(0x3C3A6C) = 0x4332D8;
    f32(0x433098) = r10;
    return ret_f(r10, 0x430000);
}
DECOMP_PORT(00106598, kDiffFloatRet)

static void decomp_00106608(void) {
    return ret_f(f32(0x4332D4), 0x430000);
}
DECOMP_PORT(00106608, kDiffFloatRet)

static void decomp_00106618(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v68;
    int32_t v70;
    int32_t v73;
    int32_t v12;
    int32_t v15;
    int32_t v16;
    int32_t v79;
    int32_t v18;
    int32_t v19;
    int32_t v81;
    int32_t v84;
    int32_t v22;
    int32_t v23;
    int32_t v90;
    int32_t v28;
    int32_t v92;
    int32_t v31;
    int32_t v95;
    int32_t v38;
    int32_t v41;
    int32_t v48;
    int32_t v51;
    int32_t v59;
    int32_t v62;
    v12 = call(f_00213260, 0x106640);
    v15 = v12;
    if (b > 0) {
        v16 = b;
        v12 = 0 - v16;
        v18 = v12 & 3;
        v19 = self;
        if (v18 != 0) {
            v12 = v18 < 2;
            if (v18 < 3) {
                if (v12 == 0) {
                    i32(v19) = -1;
                } else {
                    i32(self) = -1;
                    v19 = self + 4;
                    --v16;
                    i32(v19) = -1;
                }
                --v16;
                v19 += 4;
            }
            i32(v19) = -1;
            --v16;
            v19 += 4;
            if (v16 == 0) goto L1066C0;
        }
        for (;;) {
            i32(v19) = -1;
            v16 -= 4;
            i32(v19 + 4) = -1;
            i32(v19 + 8) = -1;
            i32(v19 + 0xC) = -1;
            v19 += 0x10;
            if (v16 == 0) break;
        }
    }
L1066C0:
    v22 = 0;
    if (v15 > 0) {
        v23 = v15 & 3;
        if (v15 > 0) {
            if (v23 == 0) goto L106778;
            if (v23 >= 2) {
                if (v23 >= 3) {
                    v28 = call(f_00213238, 0x1066F0, 0);
                    v31 = i32(v28 + 0x10);
                    if (v31 - 1 >= 0 && v31 - 1 < b) i32(v31 * 4 + self - 4) = 0;
                    ++v22;
                }
                v38 = call(f_00213238, 0x10671C, v22);
                v41 = i32(v38 + 0x10);
                if (v41 - 1 >= 0 && v41 - 1 < b) i32(v41 * 4 + self - 4) = v22;
                ++v22;
            }
        }
        v48 = call(f_00213238, 0x106748, v22);
        v51 = i32(v48 + 0x10);
        if (v51 - 1 >= 0 && v51 - 1 < b) i32(v51 * 4 + self - 4) = v22;
        ++v22;
        v12 = v22 < v15;
        if (v12 == 0) return ret(v12);
L106778:
        for (;;) {
            v59 = call(f_00213238, 0x106780, v22);
            v62 = i32(v59 + 0x10);
            if (v62 - 1 >= 0 && v62 - 1 < b) i32(v62 * 4 + self - 4) = v22;
            v68 = v22 + 1;
            v70 = call(f_00213238, 0x1067AC, v68);
            v73 = i32(v70 + 0x10);
            if (v73 - 1 >= 0 && v73 - 1 < b) i32(v73 * 4 + self - 4) = v68;
            v79 = v22 + 2;
            v81 = call(f_00213238, 0x1067D8, v79);
            v84 = i32(v81 + 0x10);
            if (v84 - 1 >= 0 && v84 - 1 < b) i32(v84 * 4 + self - 4) = v79;
            v90 = v22 + 3;
            v92 = call(f_00213238, 0x106804, v90);
            v95 = i32(v92 + 0x10);
            if (v95 - 1 >= 0 && v95 - 1 < b) i32(v95 * 4 + self - 4) = v90;
            v22 += 4;
            v12 = v22 < v15;
            if (v12 == 0) break;
        }
    }
    return ret(v12);
}
DECOMP_PORT(00106618, 0)

static void decomp_00106858(void) {
    const int32_t self = arg(0);
    i32(0x4332C8) = self;
    return ret(0x430000);
}
DECOMP_PORT(00106858, 0)

static void decomp_00106868(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v19;
    int32_t v11 = i32(self * 0x10 + 0x433328);
    if (v11 == 0) {
        v19 = 0;
    } else {
        v19 = call_at(i32(i32(v11) + 0x28), 0x1068A8, v11, self, b, c, self, b);
    }
    return ret(v19);
}
DECOMP_PORT(00106868, 0)

static void decomp_001068C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_0033C2C8, 0x1068D4);
    int32_t v10 = call(f_0013D3E0, 0x1068DC, v6);
    return ret(call(f_00106868, 0x1068EC, v10, 0x3E8, self & 0xFFFF));
}
DECOMP_PORT(001068C0, 0)

static void decomp_00106900(void) {
    int32_t v3 = 0;
    if (i32(0x4332C4) != 0) v3 = i32(0x4332C0) != 0;
    return ret(v3);
}
DECOMP_PORT(00106900, 0)

static void decomp_00106928(void) {
    Frame frame(0x20);
    int32_t mode_state = call(f_00176798, 0x10693C);
    i32(0x4332E0) = mode_state;
    i32(0x4332D8) = 0;
    if (mode_state == 2 && call(f_00213260, 0x106958) >= 2) i32(0x4332D8) = 1;
    i32(0x4332DC) = 1;
    if (i32(0x4332E0) == 0) i32(0x4332DC) = 0;
    return ret(1);
}
DECOMP_PORT(00106928, kDiffNoResult)

static void decomp_00106998(void) {
    Frame frame(0x10);
    call(f_00106210, 0x1069A8);
    int32_t v6 = call(f_00337718, 0x1069B0);
    i32(0x4332D0) = v6;
    return ret(v6);
}
DECOMP_PORT(00106998, kDiffNoResult)

static void decomp_001069C8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x7C) = 1;
    i32(self + 0x4C) = call(f_00337718, 0x1069EC);
    int32_t v14 = call(f_002052A8, 0x1069F8, b);
    call(f_003A778C, 0x106A04, frame.sp, v14);
    i8(frame.sp) = call(f_003A9130, 0x106A0C, i8(frame.sp));
    uint64_t v31 = u64(0x3EB678 /* " unlocked a feat:" */);
    uint64_t v32 = u64(0x3EB680 /* "d a feat:" */);
    u64(self + 0x80) = u64(0x3EB670 /* "You have unlocked a feat:" */);
    u64(self + 0x88) = v31;
    u64(self + 0x90) = v32;
    int32_t v34 = i8(0x3EB689);
    i8(self + 0x98) = i8(0x3EB688);
    i8(self + 0x99) = v34;
    call(f_003A7068, 0x106A6C, self + 0x180, 0x3EB668 /* "%s!" */, frame.sp, v34, v32, 0x3EB670 /* "You have unlocked a feat:" */);
    return ret(call(f_00176710, 0x106A74));
}
DECOMP_PORT(001069C8, kDiffNoResult)

static void decomp_00106A88(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 0x7C) = 1;
    int32_t v10 = call(f_00337718, 0x106AAC);
    int32_t v13 = i32(b + 4);
    i32(self + 0x4C) = v10;
    call(f_003A778C, 0x106ABC, frame.sp, v13);
    int32_t v19 = call(f_003A9130, 0x106AC4, i8(frame.sp));
    int32_t v22 = i32(b);
    i8(frame.sp) = v19;
    if (call(f_003A72D8, 0x106AD8, v22, 0x3EB618 /* "car" */) != 0) {
        uint64_t v49 = u64(0x3EB650 /* " unlocked a new track:" */);
        uint64_t v50 = u64(0x3EB658 /* "d a new track:" */);
        u64(self + 0x80) = u64(0x3EB648 /* "You have unlocked a new track:" */);
        u64(self + 0x88) = v49;
        u64(self + 0x90) = v50;
        int32_t v52 = i8(0x3EB664);
        int32_t v53 = i8(0x3EB665);
        i32(self + 0x98) = i32(0x3EB660 /* "track:" */);
        i8(self + 0x9C) = v52;
        i8(self + 0x9D) = v53;
        i8(self + 0x9E) = i8(0x3EB666);
        call(f_003A7068, 0x106BBC, self + 0x180, 0x3EB668 /* "%s!" */, frame.sp, v52, v53, 0x3EB648 /* "You have unlocked a new track:" */);
    } else {
        uint64_t v36 = u64(0x3EB628 /* " unlocked a new car:" */);
        uint64_t v37 = u64(0x3EB630 /* "d a new car:" */);
        u64(self + 0x80) = u64(0x3EB620 /* "You have unlocked a new car:" */);
        u64(self + 0x88) = v36;
        u64(self + 0x90) = v37;
        int32_t v39 = i8(0x3EB63C);
        i32(self + 0x98) = i32(0x3EB638 /* "car:" */);
        i8(self + 0x9C) = v39;
        call(f_003A7068, 0x106B44, self + 0x180, 0x3EB640 /* "The %s!" */, frame.sp, v39, v37, 0x3EB620 /* "You have unlocked a new car:" */);
    }
    return ret(call(f_00176710, 0x106BC4));
}
DECOMP_PORT(00106A88, 0)

static void decomp_00106BD8(void) {
    Frame frame(0x170);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v33;
    int32_t v19 = i32(0x3C3A6C);
    i32(d) = 1;
    i32(b) = i32(i32(v19 + 0x34) + 4);
    i32(c) = -1;
    int32_t v22 = call(f_001D9B60, 0x106C30, frame.sp);
    int32_t v26 = u8(frame.sp + 8);
    if (v22 == 0) {
        v33 = i32(0x3C3A6C);
        if (i32(i32(v33 + 0x34) + 0x8C) != 0) {
            i32(b) = -1;
            i32(d) = 0;
            i32(c) = 0;
            return ret(v33);
        }
    } else {
        int32_t v27 = i32(0x3C3A6C);
        if (v26 == 1) {
            i32(d) = 0;
            v33 = i32(v27 + 0x28) * 0xC + frame.sp;
            i32(c) = i32(v33 + 0x14);
            return ret(v33);
        }
        i32(b) = i32(i32(v27 + 0x28) * 0xC + frame.sp + 0x10);
    }
    int32_t v44 = call(f_00120C80, 0x106CA8);
    v33 = call(f_00123890, 0x106CB4, v44, i32(b));
    i32(c) = v33;
    return ret(v33);
}
DECOMP_PORT(00106BD8, 0)

static void decomp_00106CE0(void) {
    const int32_t self = arg(0);
    int32_t v10;
    int32_t v0 = 0x3C0000;
    Num r2 = f32(self + 0x10);
    Num r6 = f32(i32(0x3C3A6C) + 0x14);
    Num r7 = r6 - r2;
    if (5.0f < r7) {
        v10 = i32(self + 8);
    } else {
        if (!(r6 < r2)) return ret_f(r7, v0);
        v10 = i32(self + 8);
    }
    v0 = v10 + 1;
    f32(self + 0x10) = r6;
    i32(self + 8) = v0;
    if (v0 >= i32(self + 0xC)) i32(self + 8) = 0;
    return ret_f(r7, v0);
}
DECOMP_PORT(00106CE0, kDiffFloatRet)

static void decomp_00106D48(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v30;
    if (call(f_002DE250, 0x106D70) == 0) {
        v30 = 9;
    } else {
        int32_t v22 = call(f_002016B8, 0x106D8C, u8(i32(i32(0x3C3A6C) + 0x2C) + 0x124) & 3);
        if (v22 + call(f_002040C8, 0x106D94) != 0) {
            v30 = call(f_002DE250, 0x106DB0) != 0 ? 8 : 0xA;
        } else {
            v30 = 1;
        }
    }
    int32_t v37 = 0;
    if (c == 0x3E8) {
        v37 = 1;
        if ((d & 0xFFFF) == 0x58 && i32(self + 0x2C) < v30) {
            i32(self + 0x2C) = v30;
            f32(self + 0x30) = f32(i32(0x3C3A6C) + 0x14);
            v37 = 1;
        }
    }
    return ret(v37);
}
DECOMP_PORT(00106D48, 0)

static void decomp_00106E28(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v23;
    if (c == 0x3E8) {
        int32_t v13 = d & 0xFFFF;
        if (v13 == 0x58) {
            call(f_00102488, 0x106E6C, i32(self + 0x284));
            call(f_0011D6C0, 0x106E74);
            v23 = 1;
            return ret(v23);
        }
        if (call(f_002DE250, 0x106E84) == 0 || call(f_00120C50, 0x106E94) > 0) {
            if (v13 != 0x126) {
                v23 = 0;
                if (v13 != 0x128) return ret(v23);
            }
            i32(self + 0x284) = i32(self + 0x284) ^ 1;
            call(f_0011D6B0, 0x106EC4);
        }
    }
    v23 = 0;
    return ret(v23);
}
DECOMP_PORT(00106E28, 0)

static void decomp_00106EE8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(b + 8) - i32(self + 8));
}
DECOMP_PORT(00106EE8, 0)

static void decomp_00106EF8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t d = arg(3);
    int32_t v7 = i32(self + 0x288);
    int32_t v8 = 0;
    if (v7 != 0) {
        int32_t i = 0;
        if (i32(self + 0x7C) == 0) {
            for (;;) {
                if (((v7 >> (i & 0x1F)) & 1) != 0) {
                    call(f_001069C8, 0x106F54, self, i, kKeep, d);
                    v7 = i32(self + 0x288);
                }
                int32_t v23 = 1 << (i & 0x1F);
                ++i;
                int32_t v25 = v7 & ~v23;
                i32(self + 0x288) = v25;
                if (i >= 8) {
                    v8 = 1;
                    break;
                }
                v7 = v25;
            }
        } else {
            call(f_00103548, 0x106F2C, self);
            v8 = 1;
        }
    }
    return ret(v8);
}
DECOMP_PORT(00106EF8, 0)

static void decomp_00106F90(void) {
    Frame frame(0x40);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v28;
    if ((i32(i32(0x3C3A6C) + 0x24) & 4) != 0) {
        int32_t v20 = i32(b * 0x10 + 0x433330);
        v28 = 1;
        if (call_at(i32(i32(v20) + 0x28), 0x106FE8, v20, b, c, d) != 0) return ret(v28);
    }
    v28 = 0;
    if (c == 0x3E8) v28 = call(f_001DA2E0, 0x107008, b, d & 0xFFFF);
    return ret(v28);
}
DECOMP_PORT(00106F90, 0)

static void decomp_00107028(void) {
    Frame frame(0x20);
    int32_t v3 = i32(0x3C3A6C);
    int32_t v6 = i32(v3 + 0x20);
    call(f_0011D2C8, 0x107048, i32(v3 + 0x18));
    call(f_001DA6B0, 0x107050, v6);
    int32_t v19 = i32(v6 * 0x10 + 0x433330);
    return ret(call_at(i32(i32(v19) + 0x24), 0x107074, v19));
}
DECOMP_PORT(00107028, 0)

static void decomp_00107088(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    int32_t v8 = i32(b * 0x10 + 0x433334);
    return ret(call_at(i32(i32(v8) + 0x28), 0x1070B4, v8, b));
}
DECOMP_PORT(00107088, 0)

static void decomp_001070C0(void) {
    Frame frame(0x20);
    int32_t v18;
    int32_t v28;
    int32_t v29;
    i32(0x4332FC) = i32(0x4332FC) & -136;
    if (call(f_001741C0, 0x1070EC) == 0) {
        v18 = i32(0x4332FC);
    } else {
        if (call(f_001741F0, 0x1070FC) == 0) goto L10711C;
        v18 = i32(0x4332FC);
    }
    i32(0x4332FC) = v18 & -513;
L10711C:
    v28 = i32(i32(i32(0x3C3A6C) + 0x20) * 0x10 + 0x433334);
    v29 = i32(v28);
    return ret(call_at(i32(v29 + 0x24), 0x107148, v28, v29));
}
DECOMP_PORT(001070C0, 0)

static void decomp_00107158(void) {
    return ret(0x3EB3F0 /* "ArenaPostRaceOverlay" */);
}
DECOMP_PORT(00107158, 0)

static void decomp_00107168(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v9;
    if (c != 0x3E8) {
        v9 = 0;
    } else {
        v9 = call(f_001DA2E0, 0x107184, b, d & 0xFFFF);
    }
    return ret(v9);
}
DECOMP_PORT(00107168, 0)

static void decomp_001071A0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_001DA2A0, 0x1071B4);
    if (v6 == 0) {
        v6 = 1;
        i32(self + 4) = 1;
    }
    return ret(v6);
}
DECOMP_PORT(001071A0, 0)

static void decomp_001071D0(void) {
    return tail(f_00115AD0, 9, -1);
}
DECOMP_PORT(001071D0, 0)

static void decomp_001071E0(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(001071E0, 0)

static void decomp_001071E8(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v1
    i32(self + 4) = 0;
    return;
}
DECOMP_PORT(001071E8, 0)

static void decomp_001071F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001072F0, self, b);
}
DECOMP_PORT(001071F0, 0)

static void decomp_001071F8(void) {
    return ret(0x3EB3D8 /* "ArenaPreRaceOverlay" */);
}
DECOMP_PORT(001071F8, 0)

static void decomp_00107208(void) {
    Frame frame(0x10);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v9;
    if (c != 0x3E8) {
        v9 = 0;
    } else {
        v9 = call(f_001DA2E0, 0x107224, b, d & 0xFFFF);
    }
    return ret(v9);
}
DECOMP_PORT(00107208, 0)

static void decomp_00107240(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = call(f_001DA1F0, 0x107254);
    if (v6 == 0) {
        v6 = i32(self + 8);
        if (v6 == 0) {
            call(f_001155B8, 0x107270);
            v6 = 1;
            i32(self + 8) = 1;
        }
    }
    return ret(v6);
}
DECOMP_PORT(00107240, 0)

static void decomp_00107288(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 4));
}
DECOMP_PORT(00107288, 0)

static void decomp_00107290(void) {
    return tail(f_00115AD0, 9, -1);
}
DECOMP_PORT(00107290, 0)

static void decomp_001072A0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v9 = call(f_00176798, 0x1072B4) != 0;
    i32(self + 8) = 0;
    i32(self + 4) = v9;
    return ret(v9);
}
DECOMP_PORT(001072A0, 0)

static void decomp_001072D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_001072F0, self, b);
}
DECOMP_PORT(001072D0, 0)

static void decomp_001072D8(void) {
    return ret(0x3EB3C0 /* "InterludeOverlay" */);
}
DECOMP_PORT(001072D8, 0)

static void decomp_001072E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00107D00, self, b);
}
DECOMP_PORT(001072E8, 0)

static void decomp_001072F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00107D00, self, b);
}
DECOMP_PORT(001072F0, 0)

static void decomp_001072F8(void) {
    return ret((i32(i32(i32(0x3C3A6C) + 0x30) + 0x280) & 0x30) == 0x10);
}
DECOMP_PORT(001072F8, 0)

static void decomp_00107318(void) {
    return ret(0x3EB3A8 /* "KioskDeadDriverOverlay" */);
}
DECOMP_PORT(00107318, 0)

static void decomp_00107328(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_001072F8, 0x107338);
    if (v3 != 0) {
        v3 = i32(0x3C3A6C);
        if (i32(i32(v3 + 0x34) + 0x50) != 1) {
            v3 = call(f_00210F98, 0x107360);
            if (v3 != 0) return tail(frame, f_00115AD0, 9, -1);
        }
    }
    return ret(v3);
}
DECOMP_PORT(00107328, 0)

static void decomp_00107388(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00107D00, self, b);
}
DECOMP_PORT(00107388, 0)

static void decomp_00107390(void) {
    return ret(0x3EB370 /* "ArenaOverlay" */);
}
DECOMP_PORT(00107390, 0)

static void decomp_001073A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00107D00, self, b);
}
DECOMP_PORT(001073A0, 0)

static void decomp_001073A8(void) {
    Frame frame(0x20);
    int32_t v9 = call(f_002016B8, 0x1073CC, u8(i32(i32(0x3C3A6C) + 0x2C) + 0x124) & 3);
    int32_t v17 = 1;
    if (v9 + call(f_002040C8, 0x1073D4) != 0) v17 = call(f_002DE250, 0x1073E8) == 0 ? 0xA : 8;
    return ret(v17);
}
DECOMP_PORT(001073A8, 0)

static void decomp_00107408(void) {
    return ret(0x3EB360 /* "ResultsOverlay" */);
}
DECOMP_PORT(00107408, 0)

static void decomp_00107418(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v9;
    if (i32(self + 0x7C) == 0) {
        if (i32(self + 0x280) == 0) {
            v9 = call(f_00106D48, 0x107480, self, kKeep, c, d);
        } else {
            v9 = call(f_00106E28, 0x107470, self, kKeep, c, d);
        }
    } else {
        v9 = 0;
        if (c == 0x3E8) {
            v9 = 0;
            if ((d & 0xFFFF) == 0x58) {
                i8(self + 0x80) = 0;
                i32(self + 0x7C) = 0;
                i8(self + 0x180) = 0;
                call(f_001766F8, 0x107454);
                v9 = 1;
            }
        }
    }
    return ret(v9);
}
DECOMP_PORT(00107418, 0)

static void decomp_00107490(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_00107D28, 0x1074A0);
    if (v3 == 0) return ret(v3);
    return tail(frame, f_00115AD0, 0x1E, -1);
}
DECOMP_PORT(00107490, 0)

static void decomp_001074C0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call_at(i32(i32(self) + 0x1C), 0x1074E4, self);
    int32_t v14 = i32(0x3C3A6C);
    f32(self + 0x10) = f32(v14 + 0x14);
    f32(self + 0x1C) = f32(v14 + 0x14);
    int32_t v18 = call(f_00337718, 0x1074FC);
    int32_t v21 = i32(0x3C3A6C);
    i32(self + 0x28) = 0;
    Num r24 = f32(v21 + 0x14);
    i32(self + 0x2C) = 0;
    i32(self + 0x3C) = 0;
    i32(self + 0x38) = 0;
    i32(self + 0x20) = v18;
    f32(self + 0x30) = r24;
    f32(self + 0x34) = 0.75f;
    int32_t v25 = call(f_001023E0, 0x10752C);
    i32(self + 0x7C) = 0;
    i8(self + 0x180) = 0;
    i8(self + 0x80) = 0;
    i32(self + 0x280) = 0;
    i32(self + 0x284) = 0;
    i32(self + 0x4C) = 0;
    i32(self + 0x40) = -999;
    i32(self + 0x44) = v25;
    i32(self + 0x48) = v25;
    i32(0x4332C4) = 1;
    int32_t v31 = call(f_00205388, 0x107564, kKeep, -999);
    i32(self + 0x288) = v31;
    return ret(v31);
}
DECOMP_PORT(001074C0, 0)

static void decomp_00107580(void) {
    const int32_t self = arg(0);
    i32(self + 4) = 1;
    f32(self + 0x1C) = -1.0f;
    i32(0x4332C4) = 0;
    i32(self + 8) = 0;
    i32(self + 0xC) = 1;
    i32(self + 0x10) = 0;
    f32(self + 0x18) = -1.0f;
    f32(self + 0x14) = -1.0f;
    i32(self + 0x24) = 0;
    i32(self + 0x78) = 0;
    i32(self + 0x50) = 0;
    i32(self + 0x74) = 0;
    i32(self + 0x70) = 0;
    i32(self + 0x6C) = 0;
    i32(self + 0x68) = 0;
    i32(self + 0x64) = 0;
    i32(self + 0x60) = 0;
    i32(self + 0x5C) = 0;
    i32(self + 0x58) = 0;
    i32(self + 0x54) = 0;
    return ret(0x430000);
}
DECOMP_PORT(00107580, 0)

static void decomp_001075E8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v63;
    int32_t v71;
    i32(self) = 0x3EB9C0;
    call(f_0029C968, 0x107614, i32(self + 0x28C));
    call(f_00298B00, 0x10761C, i32(self + 0x290));
    i32(self + 0x28C) = 0;
    i32(self + 0x290) = 0;
    call(f_00298B00, 0x10762C, i32(self + 0x298));
    i32(self + 0x298) = 0;
    call(f_00298B00, 0x107638, i32(self + 0x294));
    i32(self + 0x294) = 0;
    call(f_0029C968, 0x107644, i32(self + 0x2A8));
    i32(self + 0x2A8) = 0;
    call(f_0029C968, 0x107650, i32(self + 0x2B0));
    i32(self + 0x2B0) = 0;
    call(f_0029C968, 0x10765C, i32(self + 0x2AC));
    i32(self + 0x2AC) = 0;
    call(f_0029C968, 0x107668, i32(self + 0x2B4));
    i32(self + 0x2B4) = 0;
    call(f_0029C968, 0x107674, i32(self + 0x2B8));
    int32_t v47 = i32(self + 0x29C);
    i32(self + 0x2B8) = 0;
    if (v47 != 0) {
        call_at(i32(i32(v47 + 0x80) + 8), 0x107690, v47, 3);
        i32(self + 0x29C) = 0;
    }
    int32_t v55 = i32(self + 0x2A0);
    if (v55 == 0) {
        v63 = i32(self + 0x2A4);
    } else {
        call_at(i32(i32(v55 + 0x80) + 8), 0x1076B0, v55, 3);
        i32(self + 0x2A0) = 0;
        v63 = i32(self + 0x2A4);
    }
    if (v63 == 0) {
        v71 = self;
    } else {
        call_at(i32(i32(v63 + 0x80) + 8), 0x1076D0, v63, 3);
        i32(self + 0x2A4) = 0;
        v71 = self;
    }
    return tail(frame, f_00107D00, v71, b);
}
DECOMP_PORT(001075E8, 0)

static void decomp_001076F0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t v86;
    i32(self + 0x28C) = 0;
    i32(self + 0x290) = 0;
    i32(self) = 0x3EB9C0;
    if (call(f_0012A270, 0x107718) != 1) {
        v13 = 0x3EB290 /* "finalpos2.art" */;
    } else {
        v13 = 0x3EB280 /* "finalpos.art" */;
    }
    i32(self + 0x28C) = call(f_0029C778, 0x10773C, v13);
    i32(self + 0x290) = call(f_00298900, 0x10774C, 0x3EB2A0 /* "finalfnt.gtx" */);
    i32(self + 0x298) = call(f_00298900, 0x10775C, 0x3EB2B0 /* "impactol.gtx" */);
    i32(self + 0x294) = call(f_00298900, 0x10776C, 0x3EB2C0 /* "humanist.gtx" */);
    i32(self + 0x2A8) = call(f_0029C778, 0x10777C, 0x3EB2D0 /* "ceventframe.art" */);
    i32(self + 0x2B0) = call(f_0029C778, 0x10778C, 0x3EB2E0 /* "outerframe.art" */);
    i32(self + 0x2AC) = call(f_0029C778, 0x10779C, 0x3EB2F0 /* "resextra.art" */);
    i32(self + 0x2B4) = call(f_0029C778, 0x1077AC, 0x3EB300 /* "interlude.art" */);
    i32(self + 0x2B8) = call(f_0029C778, 0x1077BC, 0x3EB310 /* "replayps.art" */);
    i32(self + 0x29C) = call(f_00238630, 0x1077D0, 0x3EB330 /* "counter.sfx" */, 0);
    i32(self + 0x2A0) = call(f_00238630, 0x1077E4, 0x3EB340 /* "fcount.sfx" */, 0);
    int32_t v73 = call(f_00238630, 0x1077F8, 0x3EB350 /* "stamp.sfx" */, 0);
    int32_t v76 = i32(self + 0x29C);
    Num r78 = f32(0x3C3A68);
    int32_t v80 = r78 == f32(v76 + 4);
    i32(self + 0x2A4) = v73;
    if (!v80) {
        f32(v76 + 4) = r78;
        i32(v76 + 0x64) = 1;
    }
    int32_t v82 = i32(self + 0x2A0);
    if (r78 == f32(v82 + 4)) {
        v86 = i32(self + 0x2A4);
    } else {
        f32(v82 + 4) = r78;
        i32(v82 + 0x64) = 1;
        r78 = f32(0x3C3A68);
        v86 = i32(self + 0x2A4);
    }
    if (!(r78 == f32(v86 + 4))) {
        f32(v86 + 4) = r78;
        i32(v86 + 0x64) = 1;
    }
    call(f_00107580, 0x107874, self);
    return ret(self);
}
DECOMP_PORT(001076F0, 0)

static void decomp_00107888(void) {
    return ret(0x3EB270 /* "InfoTextOverlay" */);
}
DECOMP_PORT(00107888, 0)

static void decomp_00107898(void) {
    Frame frame(0x10);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    if (c == 0x3E8 && d == 0x58) call(f_00384380, 0x1078BC, kKeep, kKeep, kKeep, d);
    return ret(1);
}
DECOMP_PORT(00107898, 0)

static void decomp_001078D0(void) {
    return tail(f_00383FC8);
}
DECOMP_PORT(001078D0, 0)

static void decomp_001078D8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00107D00, self, b);
}
DECOMP_PORT(001078D8, 0)

static void decomp_001078E0(void) {
    return ret(0x3EB260 /* "IntroOverlay" */);
}
DECOMP_PORT(001078E0, 0)

static void decomp_001078F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00107D00, self, b);
}
DECOMP_PORT(001078F0, 0)

static void decomp_001078F8(void) {
    return ret(0x3EB248 /* "ArenaIntroOverlay" */);
}
DECOMP_PORT(001078F8, 0)

static void decomp_00107908(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00107908, 0)

static void decomp_00107910(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3EBA50;
    return tail(f_00107D00, self, b);
}
DECOMP_PORT(00107910, 0)

static void decomp_00107928(void) {
    const int32_t self = arg(0);
    i32(self) = 0x3EBA50;
    return ret(self);
}
DECOMP_PORT(00107928, 0)

static void decomp_00107940(void) {
    return ret(0x3EB238 /* "ClosureOverlay" */);
}
DECOMP_PORT(00107940, 0)

static void decomp_00107950(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x14));
}
DECOMP_PORT(00107950, 0)

static void decomp_00107958(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v25;
    int32_t v4 = 0;
    Num r8 = f32(self + 0x18);
    if (0.0f < r8 && 3.0f < f32(i32(0x3C3A6C) + 0x14) - r8 && c == 0x3E8) {
        v25 = v4;
        if (d != 0x58) return ret(v25);
        call(f_001DA5E8, 0x1079D0, kKeep, v4);
        v4 = 1;
        i32(self + 0x14) = 1;
    }
    v25 = v4;
    return ret(v25);
}
DECOMP_PORT(00107958, 0)

static void decomp_001079F0(void) {
    const int32_t self = arg(0);
    int32_t v2 = i32(0x3C3A6C);
    int32_t v6 = i32(v2 + 0x20) * 4 + self;
    Num r7 = f32(v6 + 4);
    if (0.0f <= r7 && 0.0f < f32(v2 + 0x14) - r7) {
        int32_t v13 = i32(0x3C3A6C);
        v6 = i32(i32(v13 + 0x30) + 0x280) & 0x20;
        if (v6 == 0) return tail(f_00115AD0, 0x1E, i32(v13 + 0x20));
    }
    return ret(v6);
}
DECOMP_PORT(001079F0, 0)

static void decomp_00107A68(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v3
    f32(self + 4) = -1.0f;
    f32(self + 8) = -1.0f;
    f32(self + 0xC) = -1.0f;
    f32(self + 0x10) = -1.0f;
    f32(self + 0x18) = -1.0f;
    i32(self + 0x14) = 0;
    return;
}
DECOMP_PORT(00107A68, 0)

static void decomp_00107A90(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = i32(0x3C3A6C);
    f32(self + i32(v8 + 0x20) * 4 + 4) = f32(v8 + 0x14);
    int32_t v13 = call(f_00107D48, 0x107AC4);
    int32_t v17 = i32(0x3C3A6C);
    if (v13 != 0) {
        f32(self + 0x18) = f32(v17 + 0x14);
        if (call(f_00107D28, 0x107AD8) == 0 && i32(self + 0x14) == 0) {
            i32(self + 0x14) = 1;
            call(f_001DA5E8, 0x107AF4);
        }
    }
    int32_t v28 = call(f_002E2B60, 0x107AFC);
    if (v28 != 0) return ret(v28);
    return tail(frame, f_001D1E08, i32(i32(0x3C3A6C) + 0x20));
}
DECOMP_PORT(00107A90, 0)

static void decomp_00107B30(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    i32(self) = 0x3EBA80;
    call(f_00107A68, 0x107B50, self);
    return ret(self);
}
DECOMP_PORT(00107B30, 0)

static void decomp_00107B68(void) {
    Frame frame(0x30);
    int32_t v11 = 0;
    if (i32(i32(i32(0x3C3A6C) + 0x34) + 0x8C) == 0) {
        if (call(f_00107E28, 0x107BA8) != 0) v11 = 0x3EB220 /* "arena closure message" */;
        if (v11 == 0) return ret(0x3F0000 /* "driver: Everything is okay.  Verify completed in %2.1f secon" */);
    } else {
        v11 = 0x3EB208 /* "Your car is impaired" */;
    }
    return tail(frame, f_0011E960, v11);
}
DECOMP_PORT(00107B68, kDiffNoResult)

static void decomp_00107BE8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8 = 0;
    Num r9 = f32(b * 4 + self + 4);
    if (!(0.0f <= r9) || !(0.0f < f32(i32(0x3C3A6C) + 0x14) - r9)) v8 = call(f_00107E28, 0x107C44) == 0;
    return ret(v8);
}
DECOMP_PORT(00107BE8, 0)

static void decomp_00107C58(void) {
    // reads register 2 on entry: v1
    return ret_f(0.0f);
}
DECOMP_PORT(00107C58, kDiffFloatRet)

static void decomp_00107C68(void) {
    const int32_t self = arg(0);
    Num r1 = f32(self + 0x18);
    Num r2 = 0.0f;
    int32_t v4 = 0;
    if (0.0f < r1) {
        r2 = f32(i32(0x3C3A6C) + 0x14) - r1;
        if (3.0f < r2) v4 = 1;
    }
    return ret_f(r2, v4);
}
DECOMP_PORT(00107C68, kDiffFloatRet)

static void decomp_00107CB8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00107CC0, self, b);
}
DECOMP_PORT(00107CB8, 0)

static void decomp_00107CC0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00107D00, self, b);
}
DECOMP_PORT(00107CC0, 0)

static void decomp_00107CC8(void) {
    return ret(0);
}
DECOMP_PORT(00107CC8, 0)

static void decomp_00107CD0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00107CD0, 0)

static void decomp_00107CD8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00107CD8, 0)

static void decomp_00107CE0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00107CE0, 0)

static void decomp_00107CE8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00107CE8, 0)

static void decomp_00107CF0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00107CF0, 0)

static void decomp_00107CF8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00107CF8, 0)

static void decomp_00107D00(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3EBAB8;
    if ((b & 1) == 0) return ret(0x3EBAB8);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00107D00, 0)

static void decomp_00107D28(void) {
    Frame frame(0x10);
    return ret(call(f_0036A2C0, 0x107D38) ^ 1);
}
DECOMP_PORT(00107D28, 0)

static void decomp_00107D48(void) {
    Frame frame(0x60);
    int32_t v32;
    int32_t v35;
    int32_t v40;
    int32_t i;
    int32_t v13;
    int32_t v16;
    int32_t v18;
    int32_t v23;
    i = 0;
    if (i32(i32(0x3C3A6C) + 0x18) > 0) {
        for (;;) {
            v13 = call(f_00211150, 0x107D88);
            v16 = i32(v13 + 0x14);
            v18 = call(f_00211230, 0x107D94, i);
            v23 = call(f_002131D0, 0x107DA0, v18);
            if ((v16 & 0x100) != 0) {
                if (i32(v23 + 0x5C) != 3) {
                    v32 = 0;
                    if (i32(v23 + 0x98) == 0) goto L107DDC;
                }
                v35 = i32(0x3C3A6C);
                goto L107DEC;
            }
            v32 = call(f_001DA528, 0x107DD8, v18) ^ 1;
L107DDC:
            v35 = i32(0x3C3A6C);
            if (v32 == 0) {
                v40 = 0;
                return ret(v40);
            }
L107DEC:
            ++i;
            if (i >= i32(v35 + 0x18)) break;
        }
    }
    v40 = 1;
    return ret(v40);
}
DECOMP_PORT(00107D48, 0)

static void decomp_00107E28(void) {
    return ret(i32(0x433368) != 0);
}
DECOMP_PORT(00107E28, 0)

static void decomp_0011B028(void) {
    Frame frame(0x10);
    int32_t v3 = i32(0x3C4370);
    if (v3 != 0) call(f_0029C968, 0x11B044, v3);
    int32_t v9 = i32(0x3C4600);
    if (v9 == 0) return ret(0x3C0000);
    return tail(frame, f_0029C968, v9);
}
DECOMP_PORT(0011B028, kDiffNoResult)

static void decomp_0011B068(void) {
    Frame frame(0x50);
    int32_t v76;
    i32(0x3C41B4) = call(f_0034CE78, 0x11B084, 0x3EE628 /* "hlparrow.mod" */);
    i32(0x3C4370) = call(f_0029C778, 0x11B0A0, 0x3EE638 /* "left_rows.art" */);
    i32(0x3C4600) = call(f_0029C778, 0x11B0B0, 0x3EE648 /* "right_rows.art" */);
    i32(0x3C4244) = call(f_0029C778, 0x11B0C4, 0x3EE658 /* "321.art" */);
    i32(0x3C4248) = call(f_0029C778, 0x11B0E8, 0x3EE660 /* "interlude.art" */);
    i32(0x3C424C) = call(f_00298900, 0x11B0F8, 0x3EE670 /* "intrtitle.gtx" */);
    i32(0x3C4250) = call(f_00298900, 0x11B108, 0x3EE680 /* "intrtext.gtx" */);
    i32(0x3C4254) = call(f_0029C778, 0x11B11C, 0x3EE690 /* "replayps.art" */);
    int32_t v56 = call(f_0012A270, 0x11B128);
    if (v56 < 2) {
        call(f_0011EBA8, 0x11B194, 0x438000, i32(0x3C4258), 0x66000000, Num(23.0f), Num(23.0f), Num(23.0f), Num(23.0f));
        v76 = v56 < 3;
    } else {
        call(f_0011EBA8, 0x11B164, 0x438000, i32(0x3C425C), 0x66000000, Num(13.0f), Num(13.0f), Num(13.0f), Num(13.0f));
        v76 = v56 < 3;
    }
    Num r90 = 240.0f;
    if (v76 == 0) r90 = 128.0f;
    f32(0x3C4260) = r90;
    if (v56 != 1) {
        i32(0x3C41C8) = 7;
        i32(0x3C41C4) = 3;
    } else {
        i32(0x3C41C8) = 4;
        i32(0x3C41C4) = 0;
    }
    return ret(0x3C41C0);
}
DECOMP_PORT(0011B068, kDiffNoResult)

static void decomp_0011B200(void) {
    Frame frame(0x30);
    int32_t v7 = i32(0x438050);
    if (v7 != 0) call(f_0029C968, 0x11B22C, v7);
    i32(0x438050) = 0;
    int32_t v12 = i32(0x3C4254);
    if (v12 != 0) {
        call(f_0029C968, 0x11B244, v12);
        i32(0x3C4254) = 0;
    }
    int32_t v17 = i32(0x3C4248);
    if (v17 != 0) {
        call(f_0029C968, 0x11B260, v17);
        i32(0x3C4248) = 0;
    }
    int32_t v22 = i32(0x3C424C);
    if (v22 != 0) {
        call(f_00298B00, 0x11B27C, v22);
        i32(0x3C424C) = 0;
    }
    int32_t v27 = i32(0x3C4250);
    if (v27 != 0) {
        call(f_00298B00, 0x11B298, v27);
        i32(0x3C4250) = 0;
    }
    call(f_0034B968, 0x11B2AC, i32(0x3C41B4));
    i32(0x3C41B4) = -1;
    int32_t v38 = call(f_0011B028, 0x11B2B8);
    int32_t v41 = i32(0x3C4244);
    if (v41 == 0) {
        i32(0x3C4244) = 0;
    } else {
        v38 = call(f_0029C968, 0x11B2CC, v41);
        i32(0x3C4244) = 0;
    }
    return ret(v38);
}
DECOMP_PORT(0011B200, kDiffNoResult)

static void decomp_0011B2E8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r98;
    Num r90;
    if (3.0f < x0 && i32(0x437FF8) == 0) {
        i32(0x437FF8) = 1;
        call(f_00331E48, 0x11B34C, 0x3EE4C0, 0x3EE6A0 /* "DashDraw321: count is greater than 3!" */, x0);
    }
    int32_t v29 = 3;
    Num r32 = max(0.0f, min(x0, 3.0f));
    int32_t v38 = to_int(call_f(f_0039BA50, 0x11B374, r32));
    if (0.0f <= r32) v29 = v38;
    if (v29 >= call(f_0029DC10, 0x11B3A4, i32(0x3C4244))) {
        int32_t v52 = 1;
        if (i32(0x437FFC) == 0) {
            i32(0x437FFC) = v52;
            v52 = call(f_00331E48, 0x11B3D8, 0x3EE4C0, 0x3EE6C8 /* "ArenaIntroOverlay::Draw3D: not drawing out-of-bounds (not 1-" */);
        }
        return ret(v52);
    }
    Num r73 = call_f(f_0029DD80, 0x11B3E8, i32(0x3C4244), v29);
    Num r79 = call_f(f_0029DC50, 0x11B3F8, i32(0x3C4244), v29);
    Num r86 = (to_float(v38) - r32) * -0.5f + 1.0f;
    if (self >= 0) {
        r90 = call_f(f_0011DC10, 0x11B434, self);
    } else {
        r90 = call_f(f_0011DB88, 0x11B424);
    }
    if (self >= 0) {
        r98 = call_f(f_0011DC90, 0x11B458, self);
    } else {
        r98 = call_f(f_0011DB60, 0x11B448);
    }
    Num r105 = r73 * r86;
    return tail(frame, f_0029E138, i32(0x3C4244), v29, (to_int(max(0.0f, min((r86 - 0.5f) / 0.5f, 1.0f)) * 255.0f) << 0x18) | 0xFFFFFF, Num(r90 - r105 * 0.5f), Num(r98 - r79 * (1.0f - r86) * 0.5f), Num(0.0f), r105, Num(r79 * r86));
}
DECOMP_PORT(0011B2E8, 0)

static void decomp_0011B520(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    Num r26 = 35.0f / to_float(call(f_0029B2C8, 0x11B568, i32(0x3C424C)));
    Num r29 = call_f(f_0011DB88, 0x11B584);
    Num r33 = call_f(f_0011DBC0, 0x11B58C);
    int32_t v34 = i32(0x3C4248);
    if (v34 != 0) {
        Num r41 = call_f(f_0029DD80, 0x11B5A8, v34, 0);
        Num r53 = r29 - (r41 + call_f(f_0029DD80, 0x11B5BC, i32(0x3C4248), 1)) * 0.5f;
        Num r66 = r33 - 17.5f + call_f(f_0029DC50, 0x11B5D4, i32(0x3C4248), 0) * 0.5f;
        call(f_0011C730, 0x11B604, i32(0x3C4248), 0, r53, r66, Num(0.0f), Num(0.0f));
        call(f_0011C730, 0x11B620, i32(0x3C4248), 1, Num(r53 + r41), r66, Num(0.0f), Num(0.0f));
    }
    call(f_00299548, 0x11B668, i32(0x3C424C), (int32_t)0xFF000000u, 0xC, 0x3EE4C0, self, Num(r29 + 2.0f), Num(r33 - 2.0f), Num(0.0f), r26, Num(1.0f));
    return tail(frame, f_00299548, i32(0x3C424C), -1, 0xC, 0x3EE4C0, self, r29, r33, Num(0.0f), r26, Num(1.0f));
}
DECOMP_PORT(0011B520, kDiffNoResult)

static void decomp_0011B6D0(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    Num r36 = 27.0f / to_float(call(f_0029B2C8, 0x11B720, i32(0x3C4250)));
    Num r39 = call_f(f_0011DB88, 0x11B75C);
    Num r45 = call_f(f_0011DBB0, 0x11B764) + 13.0f;
    Num r51 = call_f(f_0029B2D0, 0x11B778, i32(0x3C4250), self, Num(1.0f)) * r36;
    Num r60 = r39 - r51 * 0.5f;
    call(f_0011C278, 0x11B7A8, 0x66000000, Num(r60 - 7.0f), Num(r45 + 13.0f), Num(r51 + 14.0f), Num(26.0f));
    int32_t v65 = i32(0x3C4248);
    if (v65 != 0) {
        Num r74 = r45 + call_f(f_0029DC50, 0x11B7C0, v65, 2) * 0.5f;
        Num r77 = call_f(f_0029DD80, 0x11B7D4, i32(0x3C4248), 2);
        call(f_0011C730, 0x11B7F4, i32(0x3C4248), 2, Num(r60 - r77 - 7.0f), r74, Num(0.0f), Num(0.0f));
        call(f_0011C730, 0x11B814, i32(0x3C4248), 2, Num(r60 + r51 + 7.0f), r74, Num(0.0f), Num(0.0f));
    }
    Num r103 = r45 + 2.0f;
    call(f_00299548, 0x11B858, i32(0x3C4250), (int32_t)0xFF000000u, 0x14, 0x3EE4C0, self, Num(r39 + 1.0f), Num(r103 - 1.0f), Num(0.0f), r36, Num(1.0f));
    return tail(frame, f_00299548, i32(0x3C4250), -1, 0x14, 0x3EE4C0, self, r39, r103, Num(0.0f), r36, Num(1.0f));
}
DECOMP_PORT(0011B6D0, 0)

static void decomp_0011B8C8(void) {
    Frame frame(0x2A0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    u64(frame.sp + 0x278) = d;
    u64(frame.sp + 0x280) = e;
    u64(frame.sp + 0x288) = f;
    u64(frame.sp + 0x290) = g;
    u64(frame.sp + 0x298) = h;
    call(f_003AB680, 0x11B91C, frame.sp, c, frame.sp + 0x278);
    return ret(call(f_0029A9E8, 0x11B93C, frame.sp, self, b, 0, x1, x2, x0));
}
DECOMP_PORT(0011B8C8, 0)

static void decomp_0011B960(void) {
    Frame frame(0x2A0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    u64(frame.sp + 0x278) = d;
    u64(frame.sp + 0x280) = e;
    u64(frame.sp + 0x288) = f;
    u64(frame.sp + 0x290) = g;
    u64(frame.sp + 0x298) = h;
    call(f_003AB680, 0x11B9B4, frame.sp, c, frame.sp + 0x278);
    call(f_0029A9E8, 0x11B9E0, frame.sp, (int32_t)((uint32_t)self >> 0x18) << 0x18, b, 0, Num(x1 + 2.0f), Num(x2 - 2.0f), x0);
    return ret(call(f_0029A9E8, 0x11BA00, frame.sp, self, b, 0, x1, x2, x0));
}
DECOMP_PORT(0011B960, 0)

static void decomp_0011BA20(void) {
    Frame frame(0x2B0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    u64(frame.sp + 0x290) = e;
    u64(frame.sp + 0x298) = f;
    u64(frame.sp + 0x2A0) = g;
    u64(frame.sp + 0x2A8) = h;
    call(f_003AB680, 0x11BA78, frame.sp, d, frame.sp + 0x290);
    if (c != 0) call(f_0029A9E8, 0x11BAA8, frame.sp, (int32_t)((uint32_t)self >> 0x18) << 0x18, b, 1, Num(x1 + 2.0f), Num(x2 - 2.0f), x0);
    return ret(call(f_0029A9E8, 0x11BAC8, frame.sp, self, b, 1, x1, x2, x0));
}
DECOMP_PORT(0011BA20, 0)

static void decomp_0011BAF0(void) {
    Frame frame(0x2A0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    u64(frame.sp + 0x278) = d;
    u64(frame.sp + 0x280) = e;
    u64(frame.sp + 0x288) = f;
    u64(frame.sp + 0x290) = g;
    u64(frame.sp + 0x298) = h;
    call(f_003AB680, 0x11BB44, frame.sp, c, frame.sp + 0x278);
    return ret(call(f_0029B0E8, 0x11BB74, frame.sp, i32(0x3C41A0), self, b, x1, x2, x0, Num(0.0f), Num(1.0f)));
}
DECOMP_PORT(0011BAF0, 0)

static void decomp_0011BB98(void) {
    Frame frame(0x2F0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const uint64_t d = arg_pair(3);
    const uint64_t e = arg_pair(4);
    const uint64_t f = arg_pair(5);
    const uint64_t g = arg_pair(6);
    const uint64_t h = arg_pair(7);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    Num r69;
    Num r111;
    Num r17 = x1;
    int32_t v26 = 0;
    u64(frame.sp + 0x2C8) = d;
    u64(frame.sp + 0x2D0) = e;
    u64(frame.sp + 0x2D8) = f;
    u64(frame.sp + 0x2E0) = g;
    u64(frame.sp + 0x2E8) = h;
    call(f_003AB680, 0x11BC00, frame.sp, c, frame.sp + 0x2C8);
    int32_t v36 = i8(frame.sp);
    if ((b & 1) == 0) {
        if ((b & 4) == 0) {
            int32_t length2 = call(f_003A78A0, 0x11BD54, frame.sp);
            if (length2 - 1 < 0) {
                Num r116 = to_float(((length2 - 1) & 1) | (int32_t)((uint32_t)(length2 - 1) >> 1));
                r111 = r116 + r116;
                v36 = i8(frame.sp);
            } else {
                r111 = to_float(length2 - 1);
                v36 = i8(frame.sp);
            }
            int32_t v118 = frame.sp;
            Num r121 = r17 - r111 * f32(0x3C41A8) * x0;
            if (v36 != 0) {
                for (;;) {
                    ++v26;
                    call(f_003A7068, 0x11BDCC, frame.sp + 0x200, 0x3EE710, i8(v118));
                    call(f_0029A9E8, 0x11BDEC, frame.sp + 0x200, self, b, 0, r121, x2, x0);
                    v118 = frame.sp + v26;
                    v36 = i8(v118);
                    r121 += f32(0x3C41A8) * x0;
                    if (v36 == 0) break;
                }
            }
        } else {
            int32_t length = call(f_003A78A0, 0x11BC8C, frame.sp);
            if (length - 1 < 0) {
                Num r74 = to_float(((length - 1) & 1) | (int32_t)((uint32_t)(length - 1) >> 1));
                r69 = r74 + r74;
            } else {
                r69 = to_float(length - 1);
            }
            int32_t v78 = frame.sp;
            v36 = i8(frame.sp);
            Num r82 = r17 - r69 * 0.5f * (x0 * f32(0x3C41A8));
            if (v36 != 0) {
                for (;;) {
                    ++v26;
                    call(f_003A7068, 0x11BD0C, frame.sp + 0x200, 0x3EE710, i8(v78));
                    call(f_0029A9E8, 0x11BD2C, frame.sp + 0x200, self, b, 0, r82, x2, x0);
                    v78 = frame.sp + v26;
                    v36 = i8(v78);
                    r82 += f32(0x3C41A8) * x0;
                    if (v36 == 0) break;
                }
            }
        }
    } else {
        if (v36 != 0) {
            int32_t v39 = frame.sp;
            for (;;) {
                ++v26;
                call(f_003A7068, 0x11BC34, frame.sp + 0x200, 0x3EE710, i8(v39));
                call(f_0029A9E8, 0x11BC54, frame.sp + 0x200, self, b, 0, r17, x2, x0);
                v39 = frame.sp + v26;
                v36 = i8(v39);
                r17 += f32(0x3C41A8) * x0;
                if (v36 == 0) break;
            }
        }
    }
    return ret(v36);
}
DECOMP_PORT(0011BB98, kDiffNoResult)

static void decomp_0011BE38(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    Num r20 = 26.0f;
    if (b != 0) r20 = 52.0f;
    Num r30 = -x0 * 0.5f;
    call(f_0011E668, 0x11BEC0, (int32_t)0x90000000u, r30, x1, x0, r20);
    Num r42 = x0 + 1.0f;
    call(f_0011E510, 0x11BEDC, r30, Num(x1 + 1.0f), r42);
    call(f_0011E3B8, 0x11BEEC, Num(r30 + x0), x1, r20);
    call(f_0011E510, 0x11BEFC, r30, Num(x1 - r20), r42);
    call(f_0011E3B8, 0x11BF0C, r30, x1, r20);
    int32_t v78 = call(f_0011B8C8, 0x11BF2C, -1, 0xC, self, Num(1.2f), Num(0.0f), x1);
    if (b == 0) return ret(v78);
    return tail(frame, f_0011B8C8, -1, 0xC, b, Num(1.2f), Num(0.0f), Num(x1 - 26.0f));
}
DECOMP_PORT(0011BE38, 0)

static void decomp_0011BFB0(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r56;
    Num r22 = 1.2f;
    int32_t v24 = call(f_0013D460, 0x11BFEC) >= 3;
    Num r25 = 1.2f;
    if (v24 != 0) {
        r22 = 1.0f;
        r25 = 1.0f;
    }
    Num r32 = 26.0f;
    Num r35 = call_f(f_0011E8C0, 0x11C020, self, r25) + 10.0f;
    if (v24 != 0) r32 = 23.0f;
    Num r46 = call_f(f_0011DC10, 0x11C048, b) + -r35 * 0.5f;
    Num r49 = call_f(f_0011DC10, 0x11C064, b);
    Num r54 = call_f(f_0011DBF0, 0x11C070, b);
    if (v24 == 0) {
        r56 = r54 + -40.0f;
    } else {
        r56 = r54;
    }
    call(f_0011E668, 0x11C0A8, (int32_t)0x90000000u, r46, r56, r35, r32);
    Num r70 = r35 + 1.0f;
    call(f_0011E510, 0x11C0C4, r46, Num(r56 + 1.0f), r70);
    call(f_0011E3B8, 0x11C0D4, Num(r46 + r35), r56, r32);
    call(f_0011E510, 0x11C0E4, r46, Num(r56 - r32), r70);
    call(f_0011E3B8, 0x11C0F4, r46, r56, r32);
    return tail(frame, f_0011B8C8, -1, 0xC, self, r22, r49, r56);
}
DECOMP_PORT(0011BFB0, 0)

static void decomp_0011C148(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const uint64_t c = arg_pair(2);
    Num r25 = to_float(call(f_0011E900, 0x11C180, 0x10, c)) + 14.0f;
    Num r41 = to_float(call(f_0011E880, 0x11C1A0, 0x10)) + 6.0f;
    Num r51 = to_float(self) - 320.0f - r25 * 0.5f;
    Num r52 = 240.0f - to_float(b) + r41 * 0.5f;
    call(f_0011E668, 0x11C220, (int32_t)0x80000000u, r51, r52, r25, r41);
    Num r62 = call_f(f_0011E860, 0x11C22C, i32(0x3C41A4));
    return tail(frame, f_0011B8C8, -1, 0x14, 0x3EE4C0, c, r62, r51, r52);
}
DECOMP_PORT(0011C148, kDiffNoResult)

static void decomp_0011C278(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    call(f_0011C2E8, 0x11C2AC);
    call(f_0011E730, 0x11C2C4, self, x0, x1, x2, x3);
    return tail(frame, f_0011C2F0);
}
DECOMP_PORT(0011C278, 0)

static void decomp_0011C2E8(void) {
    return tail(f_0034F8D0, -1);
}
DECOMP_PORT(0011C2E8, kDiffNoResult)

static void decomp_0011C2F0(void) {
    return tail(f_0034F888);
}
DECOMP_PORT(0011C2F0, 0)

static void decomp_0011C2F8(void) {
    Frame frame(0x110);
    int32_t v5 = i32(0x3C41B8);
    if (v5 > 0) {
        int32_t i = 0;
        call(f_0011C2E8, 0x11C338);
        if (i32(0x3C41B8) > 0) {
            for (;;) {
                int32_t v25 = i * 0x14;
                ++i;
                int32_t v32 = i32(v25 + 0x438080);
                Num r33 = f32(v25 + 0x438070);
                Num r34 = f32(v25 + 0x438074);
                Num r36 = f32(v25 + 0x438078);
                Num r38 = f32(v25 + 0x43807C);
                call(f_00297298, 0x11C398, frame.sp, v32, r33, r34, Num(1.0f), Num(0.0f), Num(0.0f));
                Num r43 = r33 + r36;
                Num r52 = r34 - r38;
                call(f_00297298, 0x11C3C4, frame.sp + 0x20, v32, r43, r34, Num(1.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x11C3E8, frame.sp + 0x40, v32, r33, r52, Num(1.0f), Num(0.0f), Num(0.0f));
                call(f_00297298, 0x11C40C, frame.sp + 0x60, v32, r43, r52, Num(1.0f), Num(0.0f), Num(0.0f));
                int32_t v83 = i32(0x3EE720);
                u64(frame.sp + 0x80) = u64(0x3EE718);
                i32(frame.sp + 0x88) = v83;
                call(f_0034DB70, 0x11C444, frame.sp, kKeep, frame.sp + 0x80, 6);
                if (i >= i32(0x3C41B8)) break;
            }
        }
        v5 = call(f_0011C2F0, 0x11C45C);
        i32(0x3C41B8) = 0;
    }
    return ret(v5);
}
DECOMP_PORT(0011C2F8, kDiffNoResult)

static void decomp_0011C490(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0011C4A0, self, b, (int32_t)0xFFAAAAFFu);
}
DECOMP_PORT(0011C490, 0)

static void decomp_0011C4A0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v14 = call(f_00211378, 0x11C4CC);
    call(f_00211398, 0x11C4E8, b, v14, frame.sp + 0x50, frame.sp + 0x54, frame.sp + 0x58, frame.sp + 0x5C);
    call(f_0034FAF0, 0x11C500, frame.sp, i32(frame.sp + 0x50), i32(frame.sp + 0x54), i32(frame.sp + 0x58), i32(frame.sp + 0x5C));
    int32_t v35 = call(f_001D4DA8, 0x11C508, b);
    Num r38 = f32(self + 4);
    Num r40 = f32(self);
    i32(frame.sp + 0x14) = 0;
    f32(frame.sp + 0x10) = r40;
    f32(frame.sp + 0x18) = r38;
    Num r45 = f32(v35 + 0x28);
    f32(frame.sp + 0x14) = r45;
    Num r47 = r40 - f32(v35 + 0x24);
    f32(frame.sp + 0x38) = r47;
    Num r49 = r45 - f32(v35 + 0x28);
    f32(frame.sp + 0x3C) = r49;
    Num r51 = r38 - f32(v35 + 0x2C);
    Num r54 = r47 * r47 + r49 * r49 + r51 * r51;
    f32(frame.sp + 0x40) = r51;
    if (0.01f < r54) {
        Num r58 = rsqrt(1.0f, r54);
        f32(frame.sp + 0x40) = r51 * r58;
        f32(frame.sp + 0x38) = r47 * r58;
        f32(frame.sp + 0x3C) = r49 * r58;
    }
    Num r68 = f32(frame.sp + 0x3C);
    Num r69 = f32(frame.sp + 0x40);
    Num r70 = f32(frame.sp + 0x38);
    Num r71 = f32(v35 + 0xC);
    Num r74 = r70 * f32(v35 + 0x18) + r68 * f32(v35 + 0x1C) + r69 * f32(v35 + 0x20);
    Num r75 = f32(v35 + 0x10);
    Num r78 = r70 * f32(v35) + r68 * f32(v35 + 4) + r69 * f32(v35 + 8);
    Num r79 = f32(v35 + 0x14);
    f32(frame.sp + 0x40) = r74;
    f32(frame.sp + 0x38) = r78;
    f32(frame.sp + 0x3C) = r70 * r71 + r68 * r75 + r69 * r79;
    f32(frame.sp + 0x30) = 1.0f;
    i32(frame.sp + 0x34) = 0;
    i32(frame.sp + 0x2C) = 0;
    Num r88 = f32(frame.sp + 0x34);
    Num r89 = f32(frame.sp + 0x3C);
    Num r91 = 1.0f * r74 - r88 * r89;
    Num r92 = f32(frame.sp + 0x2C);
    Num r94 = r92 * r89 - 1.0f * r78;
    f32(frame.sp + 0x20) = r91;
    Num r96 = r88 * r78 - r92 * r74;
    f32(frame.sp + 0x28) = r94;
    f32(frame.sp + 0x24) = r96;
    f32(frame.sp + 0x3C) = r94 * r92 - r91 * r88;
    f32(frame.sp + 0x38) = r96 * r88 - r94 * 1.0f;
    f32(frame.sp + 0x40) = r91 * 1.0f - r96 * r92;
    int32_t v103 = call(f_00211378, 0x11C674);
    Num r108 = 90.0f;
    f32(frame.sp + 0x44) = r88;
    if (v103 == 1) r108 = 150.0f;
    f32(frame.sp + 0x4C) = r88;
    f32(frame.sp + 0x48) = r108;
    call(f_0034F760, 0x11C6A0);
    call(f_0034DEC0, 0x11C6A8, 8);
    call(f_0034DFE0, 0x11C6B0, 4);
    call(f_0034BF78, 0x11C6C0, i32(0x3C41B4), frame.sp + 0x20);
    call(f_0034DEC0, 0x11C6C8, 4);
    int32_t v133 = call(f_0034F5A0, 0x11C6D0, c);
    Num r140 = call_f(f_0034F570, 0x11C6DC, r88);
    call(f_0034BF78, 0x11C6EC, i32(0x3C41B4), frame.sp + 0x20);
    call(f_0034F570, 0x11C6F4, r140);
    call(f_0034F5A0, 0x11C6FC, v133);
    call(f_0034F710, 0x11C704);
    return ret(call(f_0034D840, 0x11C710, frame.sp, 2));
}
DECOMP_PORT(0011C4A0, 0)

static void decomp_0011C730(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    if (x2 == 0.0f && x3 == 0.0f) return tail(f_0029CA40, self, b, x0, x1, Num(1.0f));
    return tail(f_0029E138, self, b, -1, x0, x1, Num(1.0f), x2, x3);
}
DECOMP_PORT(0011C730, 0)

static void decomp_0011C780(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    return tail(f_0029CF30, self, b, c, 0x80, x0, x1, x2);
}
DECOMP_PORT(0011C780, 0)

static void decomp_0011C788(void) {
    Frame frame(0x10);
    call(f_0011E070, 0x11C798);
    call(f_0011E058, 0x11C7A0);
    return tail(frame, f_0011E040);
}
DECOMP_PORT(0011C788, kDiffNoResult)

static void decomp_0011C7B0(void) {
    Frame frame(0x2A0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v65;
    int32_t v66;
    int32_t v67;
    int32_t v76;
    int32_t v78;
    Num r18;
    int32_t v82;
    int32_t v84;
    int32_t v89;
    int32_t v93;
    int32_t v30;
    Num r40;
    int32_t v106;
    int32_t v53;
    int32_t v54;
    int32_t v56;
    int32_t i;
    int32_t v63;
    r18 = f32(0x3C4260);
    if (call(f_00211378, 0x11C7F4) < 3) {
        if (b == 0xC) {
            r40 = 1.5f;
            goto L11C874;
        }
        if (b >= 0xD) {
            if (b == 0xD) {
                r40 = 1.8f;
                goto L11C874;
            }
            if (b == 0xE) goto L11C868;
            v30 = b;
        } else {
            if (b == 0xB) goto L11C868;
            v30 = b;
        }
        call(f_00331DF0, 0x11C868, 0x3EE568 /* "get_center_item_scale(%d) - not a center (DCIT_) item!" */, v30);
    }
L11C868:
    r40 = 1.0f;
L11C874:
    v53 = self;
    if (!(r18 < call_f(f_0029B2D0, 0x11C888, i32(0x3C41A0), self, Num(1.0f)) * r40)) {
        v106 = i32(0x3C4B18);
        i32(0x3C4B18) = v106 + 1;
        v54 = call(f_003A7C70, 0x11C9FC, v106 * 0x40 + 0x3C4898, self, 0x28);
        f32(v106 * 0x40 + 0x3C48D4) = 1.0f;
        i32(v106 * 0x40 + 0x3C48D0) = b;
        i8(v106 * 0x40 + 0x3C48C0) = 0;
        i32(v106 * 0x40 + 0x3C48C4) = 0;
        i32(v106 * 0x40 + 0x3C48C8) = 0;
        i32(v106 * 0x40 + 0x3C48CC) = 0;
    } else {
        v54 = i8(v53);
        if (v54 != 0) {
            v56 = frame.sp;
            for (;;) {
                i = 0;
                call(f_003A5FD0, 0x11C8C0, v56, 0, 0x200);
                v63 = -1;
                for (;;) {
                    v65 = i8(v53);
                    v66 = u8(v53);
                    if (v65 == 0) break;
                    v67 = i32(0x3C41A0);
                    if (v65 == 0xA) goto L11C93C;
                    if (!(call_f(f_0029B2D0, 0x11C910, v67, frame.sp, Num(1.0f)) * r40 < r18)) {
                        v66 = u8(v53);
                        break;
                    }
                    v76 = i8(v53);
                    v78 = u8(v53);
                    ++v53;
                    v63 = v76 == 0x20 ? i : v63;
                    i8(frame.sp + i) = v78;
                    ++i;
                }
                v82 = (int8_t)v66;
                if (v82 != 0xA) {
                    if (v82 == 0) goto L11C968;
                    v84 = i - v63;
                    if (v63 < 0) goto L11C968;
                    i8(frame.sp + v63) = 0;
                    v53 -= v84 - 1;
                    goto L11C968;
                }
L11C93C:
                ++v53;
L11C968:
                v89 = i32(0x3C4B18);
                v93 = v89 * 0x40 + 0x3C4890;
                i32(0x3C4B18) = v89 + 1;
                call(f_003A7C70, 0x11C998, v93 + 8, frame.sp, 0x28);
                f32(v93 + 0x44) = 1.0f;
                i8(v93 + 0x30) = 0;
                i32(v93 + 0x34) = 0;
                i32(v93 + 0x38) = 0;
                i32(v93 + 0x3C) = 0;
                i32(v93 + 0x40) = b;
                v54 = i8(v53);
                if (v54 == 0) break;
                v56 = frame.sp;
            }
        }
    }
    return ret(v54);
}
DECOMP_PORT(0011C7B0, 0)

static void decomp_0011CA48(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00119888, 0x11CA5C, self);
    call(f_00119F40, 0x11CA64, self);
    return tail(frame, f_0011ACC0, self);
}
DECOMP_PORT(0011CA48, kDiffNoResult)

static void decomp_0011CA78(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    Num r60;
    int32_t v69;
    Num r8 = x3;
    Num r11 = x2;
    Num r14 = x1;
    int32_t v18 = i32(0x438050);
    Num r20 = x0;
    if (v18 != 0) {
        if ((b & 4) == 0) {
            if ((b & 2) != 0) r20 -= r11;
        } else {
            r20 -= r11 * 0.5f;
        }
        if ((b & 0x10) == 0) {
            if ((b & 0x40) != 0) r14 = x1 + x3;
        } else {
            r14 = x1 + x3 * 0.5f;
        }
        if (self != 0) {
            Num r35 = f32(0x438000);
            Num r36 = f32(0x43800C);
            r20 -= r35;
            r14 += r36;
            r11 = x2 + (r35 + f32(0x438004));
            r8 = x3 + (r36 + f32(0x438008));
        }
        if (call(f_0029DC10, 0x11CB4C, i32(0x438050)) < 8) {
            v69 = i32(0x438054);
        } else {
            Num r55 = max(f32(0x438040) + f32(0x438048), f32(0x438030) + f32(0x438038)) - r11;
            if (!(0.0f < r55)) {
                r60 = f32(0x438034);
            } else {
                r11 += r55;
                r20 -= r55 * 0.5f;
                r60 = f32(0x438034);
            }
            Num r67 = max(f32(0x43803C) + f32(0x43804C), r60 + f32(0x438044)) - r8;
            v69 = i32(0x438054);
            if (0.0f < r67) {
                r8 += r67;
                r14 += r67 * 0.5f;
            }
        }
        call(f_0011C278, 0x11CC04, v69, r20, r14, r11, r8);
        int32_t v81 = call(f_0029DC10, 0x11CC0C, i32(0x438050));
        int32_t v85 = i32(0x438050);
        if (v81 < 8) {
            call(f_0029CA40, 0x11CD78, v85, 3, r20, r14, Num(0.0f));
            call(f_0029CA40, 0x11CD98, i32(0x438050), 2, r20, Num(r14 - r8 + f32(0x438024)), Num(0.0f));
            Num r200 = f32(0x43802C);
            Num r210 = r8 - r200 - f32(0x438024);
            call(f_0029E138, 0x11CDD0, i32(0x438050), 0, -1, r20, Num(r14 - r200), Num(0.0f), Num(f32(0x438010)), r210);
            Num r216 = f32(0x438018);
            v18 = call(f_0029E138, 0x11CE04, i32(0x438050), 1, -1, Num(r20 + r11 - r216), Num(r14 - f32(0x43802C)), Num(0.0f), r216, r210);
        } else {
            Num r86 = f32(0x438030);
            Num r97 = r14 - r8;
            Num r98 = r20 + r11;
            call(f_0029E138, 0x11CC50, v85, 3, -1, Num(r20 + r86), r14, Num(0.0f), Num(r11 - r86 - f32(0x438038)), Num(f32(0x43802C)));
            Num r102 = f32(0x438040);
            Num r104 = f32(0x438024);
            call(f_0029E138, 0x11CC84, i32(0x438050), 2, -1, Num(r20 + r102), Num(r97 + r104), Num(0.0f), Num(r11 - r102 - f32(0x438048)), r104);
            Num r117 = f32(0x438034);
            call(f_0029E138, 0x11CCB8, i32(0x438050), 0, -1, r20, Num(r14 - r117), Num(0.0f), Num(f32(0x438010)), Num(r8 - r117 - f32(0x438044)));
            Num r132 = f32(0x43803C);
            Num r134 = f32(0x438018);
            call(f_0029E138, 0x11CCEC, i32(0x438050), 1, -1, Num(r98 - r134), Num(r14 - r132), Num(0.0f), r134, Num(r8 - r132 - f32(0x43804C)));
            call(f_0029CA40, 0x11CD04, i32(0x438050), 4, r20, r14, Num(0.0f));
            call(f_0029CA40, 0x11CD20, i32(0x438050), 6, r20, Num(r97 + f32(0x438044)), Num(0.0f));
            call(f_0029CA40, 0x11CD3C, i32(0x438050), 5, Num(r98 - f32(0x438038)), r14, Num(0.0f));
            v18 = call(f_0029CA40, 0x11CD5C, i32(0x438050), 7, Num(r98 - f32(0x438048)), Num(r97 + f32(0x43804C)), Num(0.0f));
        }
    }
    return ret(v18);
}
DECOMP_PORT(0011CA78, kDiffNoResult)

static void decomp_0011CE30(void) {
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v4;
    if (self == 1) {
        v4 = 7;
    } else {
        if (self >= 2) {
            v4 = 0;
            if (self == 2) {
                v4 = 6;
                return tail(f_0011C730, i32(0x3C4254), v4, x0, x1, Num(0.0f), Num(0.0f));
            }
        } else {
            v4 = 0;
            if (self == 0) {
                v4 = 4;
                return tail(f_0011C730, i32(0x3C4254), v4, x0, x1, Num(0.0f), Num(0.0f));
            }
        }
        if (v4 < 0) return ret(0x3C0000);
    }
    return tail(f_0011C730, i32(0x3C4254), v4, x0, x1, Num(0.0f), Num(0.0f));
}
DECOMP_PORT(0011CE30, kDiffNoResult)

static void decomp_0011CE98(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    Num r128;
    int32_t v129;
    Num r148;
    int32_t j;
    Num r151;
    Num r24;
    int32_t v154;
    int32_t v156;
    int32_t v162;
    Num r35;
    Num r36;
    int32_t v166;
    Num r168;
    Num r43;
    int32_t v45;
    Num r46;
    int32_t v47;
    int32_t v175;
    Num r57;
    Num r186;
    int32_t v61;
    Num r62;
    int32_t i;
    Num r64;
    int32_t v66;
    int32_t v69;
    int32_t v71;
    int32_t v74;
    Num r75;
    int32_t v76;
    Num r91;
    Num r98;
    Num r104;
    Num r107;
    Num r112;
    int32_t v113;
    int32_t v126;
    r24 = to_float(i32(0x3C41A4)) * 1.3f;
    r35 = call_f(f_0029DC50, 0x11CF10, i32(0x3C4254), 4);
    r36 = 0.0f;
    r43 = (r35 - to_float(i32(0x3C41A4)) * 1.3f) * 0.5f;
    if (c > 0) r36 = 2.0f;
    v45 = self;
    r46 = 0.0f;
    v47 = i32(v45);
    if (v47 != 0) {
        for (;;) {
            v45 += 4;
            r57 = call_f(f_0029B2D0, 0x11CF78, i32(0x3C41A0), v47, Num(1.0f));
            v61 = i32(v45);
            r36 += 1.0f;
            r46 = max(r57 * 1.3f, r46);
            v47 = v61;
            if (v61 == 0) break;
        }
    }
    r62 = 0.0f;
    i = 0;
    if (c <= 0) {
        r64 = r36 * r24;
    } else {
        r64 = r36 * r24;
        for (;;) {
            v66 = i * 8;
            v69 = i32(v66 + b);
            if (v69 == 1) {
                v71 = 7;
            } else {
                if (v69 >= 2) {
                    v71 = 0;
                    if (v69 == 2) {
                        v71 = 6;
                        goto L11D018;
                    }
                } else {
                    v71 = 0;
                    if (v69 == 0) {
                        v71 = 4;
                        goto L11D018;
                    }
                }
                v74 = v66 + b;
                if (v71 < 0) {
                    r75 = 0.0f;
                    v76 = i32(0x3C41A0);
                    goto L11D02C;
                }
            }
L11D018:
            r75 = call_f(f_0029DD80, 0x11D020, i32(0x3C4254), v71);
            v74 = v66 + b;
            v76 = i32(0x3C41A0);
L11D02C:
            r91 = call_f(f_0029B2D0, 0x11D048, v76, i32(v74 + 4), Num(1.0f));
            if (i <= 0) {
                r98 = r75 + 5.0f;
            } else {
                r98 = r75 + 25.0f + 5.0f;
            }
            ++i;
            r62 += r98 + r91 * 1.3f;
            if (i >= c) break;
        }
    }
    r104 = r64 + r43;
    r107 = call_f(f_0011DB88, 0x11D0AC);
    r112 = call_f(f_0011DB60, 0x11D0B8);
    v113 = self;
    call(f_0011CA78, 0x11D0DC, 1, 0x14, r107, r112, Num(max(r62, r46)), r104);
    v126 = i32(v113);
    r128 = r112 + r104 * 0.5f;
    if (v126 != 0) {
        for (;;) {
            v129 = i32(v113);
            v113 += 4;
            call(f_0011B960, 0x11D124, -1, 0xC, v129, Num(1.3f), r107, r128);
            v126 = i32(v113);
            r128 -= r24;
            if (v126 == 0) break;
        }
    }
    r148 = r128 - r24;
    j = 0;
    r151 = r107 - r62 * 0.5f;
    if (c > 0) {
        for (;;) {
            v154 = j * 8;
            v156 = v154 + b;
            call(f_0011CE30, 0x11D170, i32(v156), r151, Num(r148 + r43));
            v162 = i32(v156);
            if (v162 == 1) {
                v166 = 7;
            } else {
                if (v162 >= 2) {
                    v166 = 0;
                    if (v162 == 2) {
                        v166 = 6;
                        goto L11D1D0;
                    }
                } else {
                    v166 = 0;
                    if (v162 == 0) {
                        v166 = 4;
                        goto L11D1D0;
                    }
                }
                if (v166 < 0) {
                    r168 = 0.0f;
                    goto L11D1DC;
                }
            }
L11D1D0:
            r168 = call_f(f_0029DD80, 0x11D1D8, i32(0x3C4254), v166);
L11D1DC:
            v175 = v154 + b;
            r186 = r151 + (r168 + 5.0f);
            ++j;
            call(f_0011B960, 0x11D220, -1, 9, i32(v175 + 4), Num(1.3f), r186, r148);
            v126 = j < c;
            r151 = r186 + (call_f(f_0029B2D0, 0x11D234, i32(0x3C41A0), i32(v175 + 4), Num(1.0f)) * 1.3f + 25.0f);
            if (v126 == 0) break;
        }
    }
    return ret(v126);
}
DECOMP_PORT(0011CE98, 0)

static void decomp_0011D298(void) {
    Frame frame(0x10);
    call(f_0011C2F8, 0x11D2A8);
    return tail(frame, f_0029A2B8);
}
DECOMP_PORT(0011D298, kDiffNoResult)

static void decomp_0011D2B8(void) {
    i32(0x3C41B8) = 0;
    return tail(f_0029A9D8);
}
DECOMP_PORT(0011D2B8, 0)

static void decomp_0011D2C8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v65;
    int32_t v32;
    i32(0x3C41AC) = self;
    call(f_00297498, 0x11D304, frame.sp + 0x50, frame.sp + 0x54, frame.sp + 0x58, frame.sp + 0x5C);
    Num r19 = to_float(i32(frame.sp + 0x58));
    Num r22 = to_float(i32(frame.sp + 0x5C));
    Num r24 = to_float(i32(frame.sp + 0x50));
    Num r26 = to_float(i32(frame.sp + 0x54));
    if (self != 1) {
        v32 = self < 3;
        if (self != 2) {
            f32(frame.sp) = r24;
            f32(frame.sp + 0xC) = 5.0f;
            f32(frame.sp + 4) = r19;
            f32(frame.sp + 8) = 5.0f;
            f32(frame.sp + 0x14) = r24;
            f32(frame.sp + 0x20) = 5.0f;
            f32(frame.sp + 0x18) = 5.0f;
            f32(frame.sp + 0x1C) = r22;
            i32(frame.sp + 0x28) = 0;
            f32(frame.sp + 0x34) = r26;
            f32(frame.sp + 0x2C) = r19;
            f32(frame.sp + 0x30) = 5.0f;
            i32(frame.sp + 0x3C) = 0;
            f32(frame.sp + 0x48) = r26;
            f32(frame.sp + 0x40) = 5.0f;
            f32(frame.sp + 0x44) = r22;
            Num r45 = (5.0f - r19) * 0.5f;
            Num r46 = (r22 - 5.0f) * 0.5f;
            f32(frame.sp + 0x38) = r45;
            f32(frame.sp + 0x10) = r45;
            f32(frame.sp + 0x4C) = r46;
            f32(frame.sp + 0x24) = r46;
        } else {
            v32 = 1;
            f32(frame.sp + 0x24) = 320.0f;
            f32(frame.sp + 0xC) = 5.0f;
            f32(frame.sp) = r24;
            f32(frame.sp + 4) = r19;
            f32(frame.sp + 8) = r22;
            i32(frame.sp + 0x14) = 0;
            f32(frame.sp + 0x20) = r26;
            f32(frame.sp + 0x18) = r19;
            f32(frame.sp + 0x1C) = r22;
            f32(frame.sp + 0x10) = 320.0f;
        }
    } else {
        f32(frame.sp) = r24;
        v32 = 1;
        f32(frame.sp + 0x10) = 320.0f;
        f32(frame.sp + 0xC) = r26;
        f32(frame.sp + 4) = r19;
        f32(frame.sp + 8) = r22;
    }
    f32(0x3C42A8) = 240.0f - r24;
    f32(0x3C42B4) = r26 + -240.0f;
    f32(0x3C42AC) = r19 + -320.0f;
    f32(0x3C42B0) = 320.0f - r22;
    if (v32 == 0) {
        f32(0x3C4290) = 120.0f - r24;
        f32(0x3C429C) = r26 + -120.0f;
        f32(0x3C4294) = r19 + -160.0f;
        f32(0x3C4298) = 160.0f - r22;
        v65 = i32(0x3C41AC);
    } else {
        u64(0x3C4290) = u64(0x3C42A8);
        u64(0x3C4298) = u64(0x3C42B0);
        i32(0x3C42A0) = i32(0x3C42B8);
        v65 = i32(0x3C41AC);
    }
    int32_t v82 = v65 < 2;
    int32_t v84 = v65 < 3;
    int32_t i = 0;
    if (v65 > 0) {
        for (;;) {
            Num r96 = to_float((v82 != 0 ? 1 : 2) * 2);
            Num r101 = to_float((v84 != 0 ? 1 : 2) * 2);
            int32_t v104 = i * 0x14;
            int32_t v115 = frame.sp + v104;
            int32_t v120 = i * 0x18;
            Num r123 = f32(frame.sp + v104 + 0xC);
            Num r125 = f32(frame.sp + v104 + 4);
            Num r127 = f32(frame.sp + v104 + 8);
            f32(v120 + 0x3C4310) = 480.0f / r96 - f32(v115);
            Num r134 = 640.0f / r101 - r127;
            f32(v120 + 0x3C431C) = -480.0f / r96 + r123;
            f32(v120 + 0x3C4314) = -640.0f / r101 + r125;
            f32(v120 + 0x3C4318) = r134;
            Num r142 = f32(v120 + 0x3C4314);
            uint64_t v145 = u64(v115 + 8);
            int32_t v146 = i32(v115 + 0x10);
            u64(v104 + 0x3C42C0) = u64(v115);
            u64(v104 + 0x3C42C8) = v145;
            i32(v104 + 0x3C42D0) = v146;
            ++i;
            f32(v120 + 0x3C4320) = (r142 + r134) * 0.5f;
            f32(v120 + 0x3C4324) = (f32(v120 + 0x3C4310) + f32(v120 + 0x3C431C)) * 0.5f;
            if (i >= v65) break;
        }
    }
    i32(0x3C41B0) = 1;
    return ret(1);
}
DECOMP_PORT(0011D2C8, kDiffNoResult)

static void decomp_0011D6A0(void) {
    const int32_t self = arg(0);
    return tail(f_0011D8F8, i32(0x3C41BC), self & 0xFFFF);
}
DECOMP_PORT(0011D6A0, kDiffNoResult)

static void decomp_0011D6B0(void) {
    return tail(f_0011D960, i32(0x3C41BC));
}
DECOMP_PORT(0011D6B0, kDiffNoResult)

static void decomp_0011D6C0(void) {
    return tail(f_0011D958, i32(0x3C41BC));
}
DECOMP_PORT(0011D6C0, kDiffNoResult)

static void decomp_0011D6D0(void) {
    return tail(f_0011D950, i32(0x3C41BC));
}
DECOMP_PORT(0011D6D0, kDiffNoResult)

static void decomp_0011D6E0(void) {
    return tail(f_0011EDC0, 0x438000, 2);
}
DECOMP_PORT(0011D6E0, 0)

static void decomp_0011D6F0(void) {
    Frame frame(0x10);
    call(f_00119290, 0x11D704, 0x438068);
    i32(0x438064) = 0x7F000000;
    i32(0x438060) = 0x64FFFFFF;
    i32(0x43805C) = 0x64000000;
    i32(0x438058) = (int32_t)0xFFA6B3B3u;
    i32(0x438050) = 0;
    return ret(0x64FFFFFF);
}
DECOMP_PORT(0011D6F0, 0)

static void decomp_0011D750(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v19;
    if (quotient(self, 0xA) == 1) {
        v19 = 0x3EE800;
    } else {
        v19 = i32(modulo(self, 0xA) * 4 + 0x3C4268);
    }
    call(f_003A7068, 0x11D7B0, b, 0x3EE820 /* "%d%s" */, self, v19, 0x3EE820 /* "%d%s" */);
    return ret(b);
}
DECOMP_PORT(0011D750, 0)

static void decomp_0011D7C8(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    int32_t v5 = i32(0x3C41BC);
    if (v5 == 0) {
        i32(0x3C41BC) = 0;
    } else {
        v7 = call(f_0011D968, 0x11D7EC, v5, 3);
        i32(0x3C41BC) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(0011D7C8, kDiffNoResult)

static void decomp_0011D800(void) {
    Frame frame(0x30);
    int32_t v9 = call(f_0012E870, 0x11D824, 0x28, 0x3EE7F0 /* "DashSoundPlayer" */);
    i32(v9) = 0;
    call(f_0011D880, 0x11D840, v9, 0, 0x3EE7C0 /* "rd_press.sfx" */);
    call(f_0011D880, 0x11D854, v9, 1, 0x3EE7D0 /* "rd_accept.sfx" */);
    int32_t v31 = call(f_0011D880, 0x11D868, v9, 2, 0x3EE7E0 /* "kill1.sfx" */);
    i32(0x3C41BC) = v9;
    return ret(v31);
}
DECOMP_PORT(0011D800, kDiffNoResult)

static void decomp_0011D880(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15 = b * 0xC + self + 4;
    i32(v15) = call(f_00238630, 0x11D8B8, c, 0);
    i32(v15 + 4) = call(f_00238630, 0x11D8CC, c, 0);
    int32_t v30 = call(f_00238630, 0x11D8DC, c, 0);
    i32(v15 + 8) = v30;
    return ret(v30);
}
DECOMP_PORT(0011D880, kDiffNoResult)

static void decomp_0011D8F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = b & 0xFFFF;
    if (v1 != 0x1B) {
        int32_t v6 = 0xD;
        if (v1 >= 0x1C) {
            v6 = v1 < 0x125;
            if (v1 < 0x129) {
                if (v6 != 0) return ret(v6);
                return tail(f_0011D960, self);
            }
        } else if (v1 == v6) return tail(f_0011D958, self);
        return ret(v6);
    }
    return tail(f_0011D958, self);
}
DECOMP_PORT(0011D8F8, kDiffNoResult)

static void decomp_0011D950(void) {
    const int32_t self = arg(0);
    return tail(f_0011EE10, self, 2);
}
DECOMP_PORT(0011D950, kDiffNoResult)

static void decomp_0011D958(void) {
    const int32_t self = arg(0);
    return tail(f_0011EE10, self, 1);
}
DECOMP_PORT(0011D958, kDiffNoResult)

static void decomp_0011D960(void) {
    const int32_t self = arg(0);
    return tail(f_0011EE10, self, 0);
}
DECOMP_PORT(0011D960, kDiffNoResult)

static void decomp_0011D968(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v39;
    int32_t v2 = 0;
    int32_t v19 = 0;
    for (;;) {
        int32_t v20 = v2 + 1;
        int32_t v21 = v19 + self + 4;
        int32_t v22 = i32(v21);
        if (v22 != 0) call_at(i32(i32(v22 + 0x80) + 8), 0x11D9CC, v22, 3);
        int32_t v31 = i32(v21 + 4);
        if (v31 == 0) {
            v39 = i32(v21 + 8);
        } else {
            call_at(i32(i32(v31 + 0x80) + 8), 0x11D9EC, v31, 3);
            v39 = i32(v21 + 8);
        }
        v2 = v20;
        if (v39 != 0) {
            call_at(i32(i32(v39 + 0x80) + 8), 0x11DA08, v39, 3);
            v2 = v20;
        }
        v19 = v2 * 0xC;
        if (v2 >= 3) {
            if ((b & 1) == 0) return ret(v19);
            return tail(frame, f_0012DC30, self);
        }
    }
}
DECOMP_PORT(0011D968, kDiffNoResult)

static void decomp_0011DA70(void) {
    const int32_t self = arg(0);
    int32_t v7 = self * 0x14 + 0x3C42C0;
    return ret_f(f32(v7 + 0xC), v7);
}
DECOMP_PORT(0011DA70, kDiffFloatRet)

static void decomp_0011DA90(void) {
    return ret_f(f32(arg(0) * 0x14 + 0x3C42C0), 0x3C42C0);
}
DECOMP_PORT(0011DA90, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DAB0(void) {
    const int32_t self = arg(0);
    int32_t v7 = self * 0x14 + 0x3C42C0;
    return ret_f(f32(v7 + 8), v7);
}
DECOMP_PORT(0011DAB0, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DAD0(void) {
    const int32_t self = arg(0);
    int32_t v7 = self * 0x14 + 0x3C42C0;
    return ret_f(f32(v7 + 4), v7);
}
DECOMP_PORT(0011DAD0, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DAF0(void) {
    int32_t v8 = i32(0x3C41AC) * 0x14 - 0x14;
    return ret_f(f32(v8 + 0x3C42CC), v8);
}
DECOMP_PORT(0011DAF0, kDiffFloatRet)

static void decomp_0011DB18(void) {
    return ret_f(f32(0x3C42C0), 0x3C0000);
}
DECOMP_PORT(0011DB18, kDiffFloatRet)

static void decomp_0011DB28(void) {
    if (i32(0x3C41AC) < 2) return ret_f(f32(0x3C42C8), 0x3C0000);
    return ret_f(f32(0x3C42DC), 0x3C0000);
}
DECOMP_PORT(0011DB28, kDiffFloatRet)

static void decomp_0011DB50(void) {
    return ret_f(f32(0x3C42C4), 0x3C0000);
}
DECOMP_PORT(0011DB50, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DB60(void) {
    return ret_f((f32(0x3C42A8) + f32(0x3C42B4)) * 0.5f, 0x3C0000);
}
DECOMP_PORT(0011DB60, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DB88(void) {
    return ret_f((f32(0x3C42AC) + f32(0x3C42B0)) * 0.5f, 0x3C42A8);
}
DECOMP_PORT(0011DB88, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DBB0(void) {
    return ret_f(f32(0x3C42B4), 0x3C0000);
}
DECOMP_PORT(0011DBB0, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DBC0(void) {
    return ret_f(f32(0x3C42A8), 0x3C0000);
}
DECOMP_PORT(0011DBC0, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DBD0(void) {
    return ret_f(f32(0x3C42B0), 0x3C0000);
}
DECOMP_PORT(0011DBD0, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DBE0(void) {
    return ret_f(f32(0x3C42AC), 0x3C0000);
}
DECOMP_PORT(0011DBE0, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DBF0(void) {
    const int32_t self = arg(0);
    int32_t v7 = self * 0x18 + 0x3C4310;
    return ret_f(f32(v7 + 0x14), v7);
}
DECOMP_PORT(0011DBF0, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DC10(void) {
    const int32_t self = arg(0);
    int32_t v7 = self * 0x18 + 0x3C4310;
    return ret_f(f32(v7 + 0x10), v7);
}
DECOMP_PORT(0011DC10, kDiffFloatRet | kDiffNoResult)

// HudGetRightEdge
static void decomp_0011DC30(void) {
    const int32_t self = arg(0);
    int32_t v7 = self * 0x18 + 0x3C4310;
    return ret_f(f32(v7 + 8), v7);
}
DECOMP_PORT_INSIDE(0011DC30, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DC50(void) {
    const int32_t self = arg(0);
    int32_t v7 = self * 0x18 + 0x3C4310;
    return ret_f(f32(v7 + 4), v7);
}
DECOMP_PORT(0011DC50, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DC70(void) {
    const int32_t self = arg(0);
    int32_t v7 = self * 0x18 + 0x3C4310;
    return ret_f(f32(v7 + 0xC), v7);
}
DECOMP_PORT(0011DC70, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DC90(void) {
    const int32_t self = arg(0);
    return ret_f(f32(self * 0x18 + 0x3C4310), 0x3C4310);
}
DECOMP_PORT(0011DC90, kDiffFloatRet | kDiffNoResult)

static void decomp_0011DCB0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v20;
    int32_t v15;
    if ((f & 4) == 0) {
        v15 = f & 0x10;
        if ((f & 2) == 0) goto L11DD00;
        f32(self) = f32(self) - f32(c);
    } else {
        f32(self) = f32(self) - f32(c) * 0.5f;
    }
    v15 = f & 0x10;
L11DD00:
    v20 = f & 0x40;
    if (v15 == 0) {
        if (v20 != 0) f32(b) = f32(b) + f32(d);
    } else {
        f32(b) = f32(b) + f32(d) * 0.5f;
    }
    if (e == 0) {
        f32(self) = f32(self) + f32(0x438000);
        f32(c) = f32(c) - (f32(0x438000) + f32(0x438004));
        f32(b) = f32(b) - f32(0x43800C);
        f32(d) = f32(d) - (f32(0x43800C) + f32(0x438008));
    }
    return ret(v20);
}
DECOMP_PORT(0011DCB0, 0)

static void decomp_0011DDA0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    int32_t v24 = i32(0x3C4888);
    i32(0x3C4888) = v24 + 1;
    int32_t v30 = call(f_003A7C70, 0x11DE04, v24 * 0x40 + 0x3C4608, self, 0x28);
    i32(v24 * 0x40 + 0x3C463C) = d;
    i32(v24 * 0x40 + 0x3C4634) = b;
    i32(v24 * 0x40 + 0x3C4638) = c;
    i32(v24 * 0x40 + 0x3C4640) = e;
    f32(v24 * 0x40 + 0x3C4644) = x0;
    i8(v24 * 0x40 + 0x3C4630) = 0;
    return ret(v30);
}
DECOMP_PORT(0011DDA0, 0)

static void decomp_0011DE40(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    int32_t v24 = i32(0x3C45F8);
    i32(0x3C45F8) = v24 + 1;
    int32_t v30 = call(f_003A7C70, 0x11DEA4, v24 * 0x40 + 0x3C4378, self, 0x28);
    i32(v24 * 0x40 + 0x3C43AC) = d;
    i32(v24 * 0x40 + 0x3C43A4) = b;
    i32(v24 * 0x40 + 0x3C43A8) = c;
    i32(v24 * 0x40 + 0x3C43B0) = e;
    f32(v24 * 0x40 + 0x3C43B4) = x0;
    i8(v24 * 0x40 + 0x3C43A0) = 0;
    return ret(v30);
}
DECOMP_PORT(0011DE40, kDiffNoResult)

static void decomp_0011DEE0(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    int32_t v21 = i32(0x3C4888);
    i32(0x3C4888) = v21 + 1;
    int32_t v27 = call(f_003A7C70, 0x11DF3C, v21 * 0x40 + 0x3C4608, self, 0x28);
    f32(v21 * 0x40 + 0x3C4644) = x0;
    i32(v21 * 0x40 + 0x3C4634) = b;
    i32(v21 * 0x40 + 0x3C4638) = c;
    i32(v21 * 0x40 + 0x3C4640) = d;
    i8(v21 * 0x40 + 0x3C4630) = 0;
    i32(v21 * 0x40 + 0x3C463C) = 0;
    return ret(v27);
}
DECOMP_PORT(0011DEE0, 0)

static void decomp_0011DF78(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    int32_t v21 = i32(0x3C45F8);
    i32(0x3C45F8) = v21 + 1;
    int32_t v27 = call(f_003A7C70, 0x11DFD4, v21 * 0x40 + 0x3C4378, self, 0x28);
    f32(v21 * 0x40 + 0x3C43B4) = x0;
    i32(v21 * 0x40 + 0x3C43A4) = b;
    i32(v21 * 0x40 + 0x3C43A8) = c;
    i32(v21 * 0x40 + 0x3C43B0) = d;
    i8(v21 * 0x40 + 0x3C43A0) = 0;
    i32(v21 * 0x40 + 0x3C43AC) = 0;
    return ret(v27);
}
DECOMP_PORT(0011DF78, 0)

static void decomp_0011E010(void) {
    return ret(i32(0x3C4604));
}
DECOMP_PORT(0011E010, 0)

static void decomp_0011E020(void) {
    const int32_t self = arg(0);
    i32(0x3C4604) = self;
    return ret(0x3C0000);
}
DECOMP_PORT(0011E020, kDiffNoResult)

static void decomp_0011E030(void) {
    const int32_t self = arg(0);
    i32(0x3C4374) = self;
    return ret(0x3C0000);
}
DECOMP_PORT(0011E030, 0)

static void decomp_0011E040(void) {
    i32(0x3C4894) = 0;
    i32(0x3C4B18) = 0;
    return ret(0x3C4890);
}
DECOMP_PORT(0011E040, kDiffNoResult)

static void decomp_0011E058(void) {
    i32(0x3C4604) = 0;
    i32(0x3C4888) = 0;
    return ret(0x3C4600);
}
DECOMP_PORT(0011E058, kDiffNoResult)

static void decomp_0011E070(void) {
    i32(0x3C4374) = 0;
    i32(0x3C45F8) = 0;
    return ret(0x3C4370);
}
DECOMP_PORT(0011E070, kDiffNoResult)

static void decomp_0011E088(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    const Num x6 = arg_f(6);
    const Num x7 = arg_f(7);
    f32(frame.sp) = x7;
    return ret(call(f_0029DEB0, 0x11E0C4, self, x0, x1, Num(0.0f), x2, x3, x4, x5, x6));
}
DECOMP_PORT(0011E088, 0)

static void decomp_0011E0D0(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    const Num x6 = arg_f(6);
    const Num x7 = arg_f(7);
    Num r31 = x0 + x2;
    int32_t v32 = call(f_00294D40, 0x11E12C);
    call(f_0034F928, 0x11E13C, self, v32);
    Num r41 = x1 - x3;
    int32_t v44 = call(f_00297A00, 0x11E14C, -1);
    call(f_00297298, 0x11E170, frame.sp, v44, x0, x1, Num(0.0f), x4, x6);
    call(f_00297298, 0x11E190, frame.sp + 0x20, v44, r31, x1, Num(0.0f), x5, x6);
    call(f_00297298, 0x11E1B0, frame.sp + 0x40, v44, x0, r41, Num(0.0f), x4, x7);
    call(f_00297298, 0x11E1D0, frame.sp + 0x60, v44, r31, r41, Num(0.0f), x5, x7);
    int32_t v94 = i32(0x3EE720);
    u64(frame.sp + 0x80) = u64(0x3EE718);
    i32(frame.sp + 0x88) = v94;
    call(f_0034DB70, 0x11E20C, frame.sp, kKeep, frame.sp + 0x80, 6);
    return ret(call(f_0034F888, 0x11E214));
}
DECOMP_PORT(0011E0D0, 0)

static void decomp_0011E248(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    Num r25 = x0 + x2;
    Num r27 = x1 - x3;
    int32_t v28 = call(f_00294D40, 0x11E29C);
    call(f_0034F928, 0x11E2AC, self, v28);
    int32_t v41 = call(f_00297A00, 0x11E2C0, -1);
    call(f_00297298, 0x11E2E4, frame.sp, v41, x0, x1, Num(0.0f), x4, Num(0.0f));
    call(f_00297298, 0x11E304, frame.sp + 0x20, v41, r25, x1, Num(0.0f), x5, Num(0.0f));
    call(f_00297298, 0x11E324, frame.sp + 0x40, v41, x0, r27, Num(0.0f), x4, Num(1.0f));
    call(f_00297298, 0x11E344, frame.sp + 0x60, v41, r25, r27, Num(0.0f), x5, Num(1.0f));
    int32_t v91 = i32(0x3EE720);
    u64(frame.sp + 0x80) = u64(0x3EE718);
    i32(frame.sp + 0x88) = v91;
    call(f_0034DB70, 0x11E380, frame.sp, kKeep, frame.sp + 0x80, 6);
    return ret(call(f_0034F888, 0x11E388));
}
DECOMP_PORT(0011E248, 0)

static void decomp_0011E3B8(void) {
    Frame frame(0xA0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v16 = i32(0x3C41B8) < 0xFF;
    if (v16 != 0) {
        call(f_003A5FD0, 0x11E40C, frame.sp, 0, 0x14);
        int32_t v28 = i32(0x3C41B8);
        i32(frame.sp + 0x10) = i32(0x438060);
        f32(frame.sp) = x0;
        f32(frame.sp + 4) = x1;
        f32(frame.sp + 8) = 1.0f;
        int32_t v39 = v28 * 0x14 + 0x438070;
        f32(frame.sp + 0xC) = x2;
        i32(0x3C41B8) = v28 + 1;
        uint64_t v42 = u64(frame.sp + 8);
        int32_t v43 = i32(frame.sp + 0x10);
        u64(v39) = u64(frame.sp);
        u64(v39 + 8) = v42;
        i32(v39 + 0x10) = v43;
        call(f_003A5FD0, 0x11E484, frame.sp + 0x20, 0, 0x14);
        int32_t v47 = i32(0x3C41B8);
        int32_t v49 = i32(0x43805C);
        v16 = v47 * 0x14;
        f32(frame.sp + 0x28) = 1.0f;
        f32(frame.sp + 0x20) = x0 + 1.0f;
        f32(frame.sp + 0x24) = x1 - 1.0f;
        f32(frame.sp + 0x2C) = x2;
        i32(frame.sp + 0x30) = v49;
        i32(0x3C41B8) = v47 + 1;
        uint64_t v57 = u64(frame.sp + 0x28);
        int32_t v58 = i32(frame.sp + 0x30);
        u64(v16 + 0x438070) = u64(frame.sp + 0x20);
        u64(v16 + 0x438078) = v57;
        i32(v16 + 0x438080) = v58;
    }
    return ret(v16);
}
DECOMP_PORT(0011E3B8, kDiffNoResult)

static void decomp_0011E510(void) {
    Frame frame(0xA0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v16 = i32(0x3C41B8) < 0xFF;
    if (v16 != 0) {
        call(f_003A5FD0, 0x11E564, frame.sp, 0, 0x14);
        int32_t v28 = i32(0x3C41B8);
        i32(frame.sp + 0x10) = i32(0x438060);
        f32(frame.sp) = x0;
        f32(frame.sp + 4) = x1;
        f32(frame.sp + 8) = x2;
        int32_t v39 = v28 * 0x14 + 0x438070;
        f32(frame.sp + 0xC) = 1.0f;
        i32(0x3C41B8) = v28 + 1;
        uint64_t v42 = u64(frame.sp + 8);
        int32_t v43 = i32(frame.sp + 0x10);
        u64(v39) = u64(frame.sp);
        u64(v39 + 8) = v42;
        i32(v39 + 0x10) = v43;
        call(f_003A5FD0, 0x11E5DC, frame.sp + 0x20, 0, 0x14);
        int32_t v47 = i32(0x3C41B8);
        int32_t v49 = i32(0x43805C);
        v16 = v47 * 0x14;
        f32(frame.sp + 0x28) = x2;
        f32(frame.sp + 0x20) = x0 + 1.0f;
        f32(frame.sp + 0x24) = x1 - 1.0f;
        f32(frame.sp + 0x2C) = 1.0f;
        i32(frame.sp + 0x30) = v49;
        i32(0x3C41B8) = v47 + 1;
        uint64_t v57 = u64(frame.sp + 0x28);
        int32_t v58 = i32(frame.sp + 0x30);
        u64(v16 + 0x438070) = u64(frame.sp + 0x20);
        u64(v16 + 0x438078) = v57;
        i32(v16 + 0x438080) = v58;
    }
    return ret(v16);
}
DECOMP_PORT(0011E510, kDiffNoResult)

static void decomp_0011E668(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    call(f_003A5FD0, 0x11E6A8, frame.sp, 0, 0x14);
    f32(frame.sp) = x0;
    int32_t v25 = i32(0x3C41B8);
    f32(frame.sp + 4) = x1;
    f32(frame.sp + 8) = x2;
    uint64_t v26 = v25 < 0x100;
    f32(frame.sp + 0xC) = x3;
    i32(frame.sp + 0x10) = self;
    if (v26 != 0) {
        i32(0x3C41B8) = v25 + 1;
        int32_t v34 = v25 * 0x14 + 0x438070;
        v26 = u64(frame.sp);
        uint64_t v35 = u64(frame.sp + 8);
        int32_t v36 = i32(frame.sp + 0x10);
        u64(v34) = v26;
        u64(v34 + 8) = v35;
        i32(v34 + 0x10) = v36;
    }
    return ret(v26);
}
DECOMP_PORT(0011E668, 0)

static void decomp_0011E730(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    Num r13 = x0 + x2;
    Num r29 = x1 - x3;
    call(f_00297298, 0x11E798, frame.sp, self, x0, x1, Num(1.0f), Num(0.0f), Num(0.0f));
    call(f_00297298, 0x11E7B8, frame.sp + 0x20, self, r13, x1, Num(1.0f), Num(0.0f), Num(0.0f));
    call(f_00297298, 0x11E7D8, frame.sp + 0x40, self, x0, r29, Num(1.0f), Num(0.0f), Num(0.0f));
    call(f_00297298, 0x11E7F8, frame.sp + 0x60, self, r13, r29, Num(1.0f), Num(0.0f), Num(0.0f));
    int32_t v69 = i32(0x3EE720);
    u64(frame.sp + 0x80) = u64(0x3EE718);
    i32(frame.sp + 0x88) = v69;
    return ret(call(f_0034DB70, 0x11E834, frame.sp, kKeep, frame.sp + 0x80, 6));
}
DECOMP_PORT(0011E730, kDiffNoResult)

static void decomp_0011E860(void) {
    const int32_t self = arg(0);
    return ret_f(to_float(self) / to_float(i32(0x3C41A4)), 0x3C0000);
}
DECOMP_PORT(0011E860, kDiffFloatRet | kDiffNoResult)

static void decomp_0011E880(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = call(f_0029B2C8, 0x11E89C, i32(0x3C41A0));
    return ret(quotient(self * v8, i32(0x3C41A4)));
}
DECOMP_PORT(0011E880, 0)

static void decomp_0011E8C0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    int32_t v12;
    Num r14;
    call(f_0029B2D0, 0x11E8EC, i32(0x3C41A0), self, Num(1.0f));
    v12 = result();
    r14 = result_f();
    return ret_f(r14 * x0, v12);
}
DECOMP_PORT(0011E8C0, kDiffFloatRet | kDiffNoResult)

static void decomp_0011E900(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r13 = call_f(f_0029B2D0, 0x11E928, i32(0x3C41A0), b, Num(1.0f));
    return ret(to_int(to_float(self) * r13 / to_float(i32(0x3C41A4))));
}
DECOMP_PORT(0011E900, 0)

static void decomp_0011E960(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_0011C7B0, 0x11E970, self, 0xD));
}
DECOMP_PORT(0011E960, kDiffNoResult)

static void decomp_0011E980(void) {
    Frame frame(0x20);
    int32_t v6 = result();
    int32_t v5 = i32(0x3C4248);
    if (v5 != 0) {
        v6 = call(f_0029C968, 0x11E9A4, v5);
        i32(0x3C4248) = 0;
    }
    int32_t v10 = i32(0x3C424C);
    if (v10 != 0) {
        v6 = call(f_00298B00, 0x11E9C0, v10);
        i32(0x3C424C) = 0;
    }
    int32_t v14 = i32(0x3C4250);
    if (v14 != 0) {
        v6 = call(f_00298B00, 0x11E9DC, v14);
        i32(0x3C4250) = 0;
    }
    return ret(v6);
}
DECOMP_PORT(0011E980, 0)

static void decomp_0011E9F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(0x3C4248) = call(f_0029C778, 0x11EA0C, self);
    i32(0x3C424C) = call(f_00298900, 0x11EA1C, b);
    int32_t v20 = call(f_00298900, 0x11EA2C, c);
    i32(0x3C4250) = v20;
    return ret(v20);
}
DECOMP_PORT(0011E9F0, 0)

static void decomp_0011EA48(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(0x3C4370) = call(f_0029C778, 0x11EA5C, self);
    int32_t v12 = call(f_0029C778, 0x11EA6C, b);
    i32(0x3C4600) = v12;
    return ret(v12);
}
DECOMP_PORT(0011EA48, 0)

static void decomp_0011EA88(void) {
    Frame frame(0x20);
    int32_t v6 = result();
    int32_t v5 = i32(0x3C4244);
    if (v5 == 0) {
        i32(0x3C4244) = 0;
    } else {
        v6 = call(f_0029C968, 0x11EAAC, v5);
        i32(0x3C4244) = 0;
    }
    return ret(v6);
}
DECOMP_PORT(0011EA88, 0)

static void decomp_0011EAC0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = call(f_0029C778, 0x11EAD0, self);
    i32(0x3C4244) = v4;
    return ret(v4);
}
DECOMP_PORT(0011EAC0, 0)

static void decomp_0011EAE8(void) {
    Frame frame(0x20);
    call(f_0034B968, 0x11EB00, i32(0x3C41B4));
    i32(0x3C41B4) = -1;
    return ret(-1);
}
DECOMP_PORT(0011EAE8, 0)

static void decomp_0011EB18(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v4 = call(f_0034CE78, 0x11EB28, self);
    i32(0x3C41B4) = v4;
    return ret(v4);
}
DECOMP_PORT(0011EB18, 0)

static void decomp_0011EB40(void) {
    Frame frame(0x10);
    call(f_0029AB58, 0x11EB50);
    i32(0x3C41A0) = 0;
    return ret(0x3C0000);
}
DECOMP_PORT(0011EB40, kDiffNoResult)

static void decomp_0011EB68(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = call(f_0029ABA8, 0x11EB78, self);
    i32(0x3C41A0) = v4;
    i32(0x3C41A4) = call(f_0029B2C8, 0x11EB88, v4);
    f32(0x3C41A8) = call_f(f_0011EE60, 0x11EB94);
    return ret(0x3C0000);
}
DECOMP_PORT(0011EB68, kDiffNoResult)

static void decomp_0011EBA8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    Num r99;
    int32_t v28 = call(f_0029C778, 0x11EBFC, b);
    i32(self + 0x50) = v28;
    if (v28 == 0) return tail(frame, f_00331E48, 0x3EE430 /* "init_box_info: art resource %s was not found!" */, b);
    if (call(f_0029DC10, 0x11EC4C, v28) < 4) {
        call(f_00331E48, 0x11EC68, 0x3EE460 /* "init_box_info: art resource %s doesn't have enough parts!" */, b);
        return tail(frame, f_0029C968, i32(self + 0x50));
    }
    i32(self + 0x54) = c;
    int32_t v78 = call(f_0029DC10, 0x11ECAC, i32(self + 0x50));
    int32_t v83 = 7 >= v78 ? v78 : 8;
    int32_t v84 = v83;
    int32_t v85 = v83 - 1;
    if (v84 > 0) {
        for (;;) {
            int32_t v90 = v85 * 8;
            int32_t v91 = v85;
            Num r94 = call_f(f_0029DD80, 0x11ECE4, i32(self + 0x50), v85);
            int32_t v96 = i32(self + 0x50);
            f32(self + v90 + 0x10) = r94;
            call(f_0029DC50, 0x11ECF8, v96, v85);
            v84 = result();
            r99 = result_f();
            --v85;
            f32(self + v90 + 0x14) = r99;
            if (v91 <= 0) break;
        }
    }
    if (!(x0 <= 0.0f)) {
        f32(self) = x0;
    } else {
        f32(self) = f32(self + 0x10);
    }
    if (!(x1 <= 0.0f)) {
        f32(self + 4) = x1;
    } else {
        f32(self + 4) = f32(self + 0x18);
    }
    if (!(x2 <= 0.0f)) {
        f32(self + 0xC) = x2;
    } else {
        f32(self + 0xC) = f32(self + 0x2C);
    }
    if (!(x3 <= 0.0f)) {
        f32(self + 8) = x3;
    } else {
        f32(self + 8) = f32(self + 0x24);
    }
    return ret(v84);
}
DECOMP_PORT(0011EBA8, kDiffNoResult)

static void decomp_0011EDC0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = call(f_0011EFE8, 0x11EDDC, self);
    if ((b & 1) == 0) return ret(v9);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0011EDC0, 0)

static void decomp_0011EE10(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self);
    int32_t v11 = i32(self + (v7 * 4 + b * 0xC) + 4);
    if (v11 != 0) {
        i32(v11 + 0x58) = 0;
        i32(v11 + 0x54) = 1;
        i32(v11 + 0x5C) = 0;
        i32(self) = v7 + 1;
        if (v7 + 1 >= 3) i32(self) = 0;
    }
    return ret(v7 + 1);
}
DECOMP_PORT(0011EE10, kDiffNoResult)

static void decomp_0011EE60(void) {
    Frame frame(0x80);
    int32_t v89;
    int32_t v5 = 0;
    int32_t v13 = 0x30000000;
    Num r14 = 0.0f;
    for (;;) {
        call(f_003A7068, 0x11EEA8, frame.sp, 0x3EE710, v13 >> 0x18);
        Num r27 = call_f(f_0029B2D0, 0x11EEBC, i32(0x3C41A0), frame.sp, Num(1.0f));
        if (r14 < r27) r14 = r27;
        int32_t v29 = v13 + 0x1000000;
        call(f_003A7068, 0x11EEE0, frame.sp, 0x3EE710, v29 >> 0x18);
        Num r42 = call_f(f_0029B2D0, 0x11EEF4, i32(0x3C41A0), frame.sp, Num(1.0f));
        if (r14 < r42) r14 = r42;
        call(f_003A7068, 0x11EF18, frame.sp, 0x3EE710, (v29 + 0x1000000) >> 0x18);
        Num r57 = call_f(f_0029B2D0, 0x11EF2C, i32(0x3C41A0), frame.sp, Num(1.0f));
        if (r14 < r57) r14 = r57;
        call(f_003A7068, 0x11EF50, frame.sp, 0x3EE710, (v29 + 0x2000000) >> 0x18);
        Num r72 = call_f(f_0029B2D0, 0x11EF64, i32(0x3C41A0), frame.sp, Num(1.0f));
        if (r14 < r72) r14 = r72;
        call(f_003A7068, 0x11EF88, frame.sp, 0x3EE710, (v29 + 0x3000000) >> 0x18);
        Num r87 = call_f(f_0029B2D0, 0x11EF9C, i32(0x3C41A0), frame.sp, Num(1.0f));
        if (r14 < r87) r14 = r87;
        v5 += 5;
        v89 = v5 < 0xA;
        v13 = v29 + 0x4000000;
        if (v89 == 0) return ret_f(r14, v89);
    }
}
DECOMP_PORT(0011EE60, kDiffFloatRet | kDiffNoResult)

static void decomp_0011EFE8(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x50);
    if (v6 == 0) {
        i32(self + 0x50) = 0;
    } else {
        v7 = call(f_0029C968, 0x11F00C, v6);
        i32(self + 0x50) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(0011EFE8, 0)

static void decomp_0011F020(void) {
    Frame frame(0x20);
    const Num x0 = arg_f(0);
    call(f_0034E120, 0x11F034);
    int32_t v21 = to_int(x0 * 255.0f);
    int32_t v25 = 0 >= v21 ? 0 : v21;
    call(f_0034E198, 0x11F088, -20, -20, i32(0x3DC980) + 0x14, i32(0x3DC984) + 0x14, (0xFE >= v25 ? v25 : 0xFF) << 0x18);
    return tail(frame, f_0034F670);
}
DECOMP_PORT(0011F020, kDiffNoResult)

static void decomp_0011F098(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(0011F098, 0)

static void decomp_0011F0A8(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(0011F0A8, 0)

static void decomp_0011F0B8(void) {
    Frame frame(0x60);
    i32(0x3C4B48) = 0;
    call(f_003A5FD0, 0x11F100, 0x3C4B4C, 0, 0x80);
    i32(0x3C4BD4) = 0;
    i32(0x3C4BD0) = 0;
    i32(0x3C4BCC) = 0;
    i32(0x3C4B44) = call(f_0029C778, 0x11F120, 0x3EE838 /* "loading.art" */);
    i32(0x3C4B40) = call(f_00355290, 0x11F13C, 0x3EE848 /* "loadspin.tex" */, 0);
    Num r41 = call_f(f_0029DD80, 0x11F154, i32(0x3C4B44), 1);
    f32(0x3C4B28) = -170.0f;
    f32(0x3C4B24) = r41 * 0.5f + 200.0f;
    f32(0x3C4B2C) = 196.0f - call_f(f_0029DD80, 0x11F17C, i32(0x3C4B44), 0);
    f32(0x3C4B30) = call_f(f_0029DC50, 0x11F198, i32(0x3C4B44), 0) * 0.5f + -170.0f;
    i32(0x3C4B34) = 1;
    i32(0x3C4B20) = 1;
    i32(0x3C4B38) = 0;
    return ret(0x3C0000);
}
DECOMP_PORT(0011F0B8, kDiffNoResult)

static void decomp_0011F1E8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    i32(0x3C4B34) = b;
    i32(0x3C4B38) = c;
    i32(0x3C4B3C) = 1;
    call(f_003A7C70, 0x11F23C, 0x3C4B4C, self, 0x7F);
    f32(0x3C4BD0) = x0;
    i8(0x3C4BCB) = 0;
    i32(0x3C4BCC) = 0;
    i32(0x3C4BD4) = call(f_00337718, 0x11F24C);
    i32(0x3C4B48) = 1;
    if (i32(0x3C4B38) != 0) {
        call(f_0034D5C0, 0x11F264);
        call(f_0033ECB0, 0x11F26C, 0);
        call(f_0034D8A0, 0x11F288, 0, 0, view::screen_width(), view::screen_height());
        call(f_0034E530, 0x11F2AC, Num(1.0f), Num(1000.0f), Num(1.4398968f));
        call(f_00297A88, 0x11F2B4, frame.sp);
        call(f_0034D7D0, 0x11F2BC, frame.sp);
        call(f_0034DFE0, 0x11F2C4, 4);
        call(f_0034DFE0, 0x11F2CC, 8);
        call(f_0029CA40, 0x11F2F0, i32(0x3C4B44), 0, Num(f32(0x3C4B2C)), Num(f32(0x3C4B30)), Num(0.0f));
        call(f_00350C18, 0x11F2FC, i32(0x3C4B40));
        call(f_0034FC78, 0x11F304);
        call(f_0033EC78, 0x11F30C);
        call(f_0035E648, 0x11F350, to_int(f32(0x3C4B24)) + 0x140, 0xD6 - to_int(f32(0x3C4B28)), 0x15, 1, 1, 0x1F, 0x1F);
    }
    return ret(call(f_0011F0A8, 0x11F358));
}
DECOMP_PORT(0011F1E8, kDiffNoResult)

static void decomp_0011F378(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    Num r10 = f32(0x3C4BCC);
    call(f_003A7C70, 0x11F3A8, 0x3C4B4C, self, 0x7F);
    i8(0x3C4BCB) = 0;
    f32(0x3C4BCC) = r10 + x0;
    int32_t v18 = call(f_00337718, 0x11F3B4);
    i32(0x3C4BD8) = v18 - i32(0x3C4BD4);
    return tail(frame, f_0011F0A8);
}
DECOMP_PORT(0011F378, kDiffNoResult)

static void decomp_0011F3D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    call(f_003A7C70, 0x11F404, 0x3C4B4C, self, 0x7F);
    f32(0x3C4BCC) = x0;
    i8(0x3C4BCB) = 0;
    int32_t v16 = call(f_00337718, 0x11F410);
    i32(0x3C4BD8) = v16 - i32(0x3C4BD4);
    return tail(frame, f_0011F0A8);
}
DECOMP_PORT(0011F3D8, 0)

static void decomp_0011F430(void) {
    return tail(f_0011F378, 0x3EE858 /* "ProgressUpdate" */, Num(100.0f));
}
DECOMP_PORT(0011F430, kDiffNoResult)

static void decomp_0011F448(void) {
    const Num x0 = arg_f(0);
    return tail(f_0011F020, x0);
}
DECOMP_PORT(0011F448, kDiffNoResult)

static void decomp_0011F450(void) {
    if (i32(0x3C4B38) == 0) return ret(0x3C0000);
    return tail(f_0035E4C8);
}
DECOMP_PORT(0011F450, kDiffNoResult)

static void decomp_0011F470(void) {
    Frame frame(0x10);
    call(f_00119290, 0x11F484, 0x439478);
    i32(0x439470) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(0011F470, 0)

static void decomp_0011F4A0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0011F4A0, kDiffNoResult)

static void decomp_0011F4A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0011F4A8, kDiffNoResult)

static void decomp_0011F4B0(void) {
    Frame frame(0x30);
    i32(0x3C4B48) = 0;
    call(f_003A5FD0, 0x11F4DC, 0x3C4B4C, 0, 0x80);
    i32(0x3C4BD4) = 0;
    int32_t v14 = i32(0x3C4B44);
    i32(0x3C4BD0) = 0;
    i32(0x3C4BCC) = 0;
    if (v14 != 0) call(f_0029C968, 0x11F4FC, v14);
    int32_t v20 = i32(0x3C4B40);
    if (v20 != -2) {
        call(f_00351320, 0x11F518, v20);
        i32(0x3C4B40) = -2;
    }
    i32(0x3C4B20) = 0;
    return ret(0x3C0000);
}
DECOMP_PORT(0011F4B0, kDiffNoResult)

static void decomp_0011F538(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    if (i32(0x3C4B38) != 0) call(f_0035E4C8, 0x11F560);
    int32_t v17 = call(f_003A7C70, 0x11F578, 0x3C4B4C, self, 0x7F);
    i8(0x3C4BCB) = 0;
    i32(0x3C4B48) = 0;
    return ret(v17);
}
DECOMP_PORT(0011F538, kDiffNoResult)

static void decomp_0011F598(void) {
    Frame frame(0x10);
    if (call(f_002CE180, 0x11F5A8) == 0) return tail(frame, f_00175648, 0x200, 0);
    int32_t v16 = call(f_00176798, 0x11F5C8) ^ 2;
    if (v16 != 0) return ret(v16);
    call(f_00331E48, 0x11F5E0, 0x3EE870 /* "raceday: multi just leaving race, so I'll go sleepy" */);
    return tail(frame, f_00175648, 0x200, 0);
}
DECOMP_PORT(0011F598, kDiffNoResult)

static void decomp_0011F600(void) {
    Frame frame(0x10);
    int32_t v3 = call(f_002CE180, 0x11F610);
    if (v3 == 0) {
        v3 = u8(0x4394E0) ^ 2;
        if (v3 != 0) return tail(frame, f_00175648, 0x1000, 0);
    }
    return ret(v3);
}
DECOMP_PORT(0011F600, kDiffNoResult)

static void decomp_0011F860(void) {
    Frame frame(0x10);
    call(f_00119290, 0x11F874, 0x4394D0);
    i32(0x4394BC) = 0x7B;
    i32(0x4394B0) = 0x7F000000;
    i32(0x4394B8) = 0;
    i32(0x4394C8) = 0;
    i32(0x4394C0) = 0;
    i32(0x4394C4) = 0;
    return ret(0x4394B8);
}
DECOMP_PORT(0011F860, 0)

static void decomp_0011F8B0(void) {
    return ret(i32(0x4394E0));
}
DECOMP_PORT(0011F8B0, 0)

static void decomp_0011F8C0(void) {
    const int32_t self = arg(0);
    i32(0x4394E0) = self;
    return ret(0x440000);
}
DECOMP_PORT(0011F8C0, kDiffNoResult)

static void decomp_0011F8D0(void) {
    Frame frame(0x20);
    int32_t v0 = 0x3C0000;
    if (i32(0x3C4BDC) == 0) {
        int32_t mode_state = call(f_00176798, 0x11F8F0);
        v0 = call(f_002CE180, 0x11F8F8);
        if (v0 != 0) {
            v0 = i32(0x4394E0);
            if (mode_state != v0 && v0 == 0) {
                v0 = 1;
                if ((mode_state & 0xFF) == 2 || mode_state == 1) i32(0x4394E0) = mode_state;
            }
        }
    }
    return ret(v0);
}
DECOMP_PORT(0011F8D0, kDiffNoResult)

static void decomp_0011F940(void) {
    if (i32(0x3C4BE0) == 0) i32(0x3C4BE0) = 1;
    f32(0x439480) = 1.0f;
    f32(0x4394A0) = 1.0f;
    i32(0x4394AC) = 0;
    i32(0x439484) = 0;
    i32(0x439488) = 0;
    i32(0x43948C) = 0;
    f32(0x439490) = 1.0f;
    i32(0x439494) = 0;
    i32(0x439498) = 0;
    i32(0x43949C) = 0;
    i32(0x4394A4) = 0;
    i32(0x4394A8) = 0;
    return ret_f(1.0f, 0x439480);
}
DECOMP_PORT(0011F940, kDiffFloatRet)

static void decomp_0011F9A0(void) {
    return ret(i32(0x3C4BDC));
}
DECOMP_PORT(0011F9A0, 0)

static void decomp_0011F9B0(void) {
    i32(0x4394D8) = 0;
    return ret(0x440000);
}
DECOMP_PORT(0011F9B0, kDiffNoResult)

static void decomp_0011F9C0(void) {
    i32(0x4394D8) = 1;
    i32(0x4394E0) = 4;
    i32(0x4394DC) = 0;
    return ret(4);
}
DECOMP_PORT(0011F9C0, kDiffNoResult)
