// What stands on the screen during a race: overlays, countdown, messages, places and boxes.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/view.h"

extern "C" {
void f_00101510(void), f_00101618(void), f_00101C00(void), f_00101F18(void), f_001023E0(void), f_00102488(void), f_00102808(void);
void f_00103548(void), f_001039B0(void), f_00105270(void), f_00106210(void), f_00106928(void), f_001069C8(void), f_00107580(void);
void f_00107A68(void), f_00107B68(void), f_00107CC0(void), f_00107D00(void), f_00107D28(void), f_00107D48(void), f_00107E28(void);
void f_00115AD0(void), f_00115E80(void), f_00116AC8(void), f_00119888(void), f_00119F40(void), f_0011ACC0(void), f_0011B028(void);
void f_0011B068(void), f_0011B200(void), f_0011B2E8(void), f_0011C2E8(void), f_0011C2F0(void), f_0011C2F8(void), f_0011C4A0(void);
void f_0011C788(void), f_0011C7B0(void), f_0011CA48(void), f_0011D298(void), f_0011D2B8(void), f_0011D2C8(void), f_0011D7C8(void);
void f_0011D800(void), f_0011D880(void), f_0011D950(void), f_0011D968(void), f_0011DB60(void), f_0011DB88(void), f_0011DC10(void);
void f_0011DC90(void), f_0011E040(void), f_0011E058(void), f_0011E070(void), f_0011E730(void), f_0011E960(void), f_0011EB40(void);
void f_0011EB68(void), f_0011EBA8(void), f_0011EE10(void), f_0011EE60(void), f_0011F0A8(void), f_0011F378(void), f_00125ED8(void);
void f_0012A270(void), f_0012D028(void), f_0012DC30(void), f_0012E870(void), f_00137940(void), f_0013D460(void), f_001740D0(void);
void f_001741C0(void), f_001741F0(void), f_00175648(void), f_00176798(void), f_001767A8(void), f_001AA150(void), f_001D1E08(void);
void f_001D4DA8(void), f_001DA0B0(void), f_001DA0F0(void), f_001DA1B0(void), f_001DA230(void), f_001DA528(void), f_001DA5E8(void);
void f_001DA658(void), f_001DA6B0(void), f_002016B8(void), f_00201728(void), f_002040C8(void), f_002040E0(void), f_00205388(void);
void f_00210F98(void), f_00211150(void), f_00211230(void), f_002112E8(void), f_00211378(void), f_00211398(void), f_00211410(void);
void f_002114D0(void), f_002131D0(void), f_00213238(void), f_00213260(void), f_00238630(void), f_0023BD58(void), f_0023BDE0(void);
void f_0023BF38(void), f_00297298(void), f_00297498(void), f_00297A88(void), f_00298900(void), f_00298B00(void), f_0029A2B8(void);
void f_0029A9D8(void), f_0029A9E8(void), f_0029AB58(void), f_0029ABA8(void), f_0029B2C8(void), f_0029B2D0(void), f_0029C778(void);
void f_0029C968(void), f_0029CA40(void), f_0029DC10(void), f_0029DC50(void), f_0029DD80(void), f_0029E138(void), f_002CE180(void);
void f_002DE250(void), f_002E27E8(void), f_002E27F0(void), f_002E2B60(void), f_002E2D28(void), f_002E6AD0(void), f_002E6AE8(void);
void f_00331DF0(void), f_00331E48(void), f_00337718(void), f_0033EC78(void), f_0033ECB0(void), f_0034B968(void), f_0034BF78(void);
void f_0034CE78(void), f_0034D5C0(void), f_0034D7D0(void), f_0034D840(void), f_0034D8A0(void), f_0034DB70(void), f_0034DEC0(void);
void f_0034DFE0(void), f_0034E530(void), f_0034F570(void), f_0034F5A0(void), f_0034F710(void), f_0034F760(void), f_0034F888(void);
void f_0034F8D0(void), f_0034FAF0(void), f_0034FC78(void), f_00350C18(void), f_0035E4C8(void), f_0035E648(void), f_0036A2C0(void);
void f_003844C8(void), f_0039BA50(void), f_003A5FD0(void), f_003A7068(void), f_003A7C70(void), f_003AB680(void);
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

static void decomp_001072E8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00107D00, self, b);
}
DECOMP_PORT(001072E8, 0)

static void decomp_001073A0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00107D00, self, b);
}
DECOMP_PORT(001073A0, 0)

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

static void decomp_001078D8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00107D00, self, b);
}
DECOMP_PORT(001078D8, 0)

static void decomp_001078F0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00107D00, self, b);
}
DECOMP_PORT(001078F0, 0)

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

static void decomp_00107950(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x14));
}
DECOMP_PORT(00107950, 0)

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

static void decomp_0011D6D0(void) {
    return tail(f_0011D950, i32(0x3C41BC));
}
DECOMP_PORT(0011D6D0, kDiffNoResult)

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

static void decomp_0011D950(void) {
    const int32_t self = arg(0);
    return tail(f_0011EE10, self, 2);
}
DECOMP_PORT(0011D950, kDiffNoResult)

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

static void decomp_0011DA90(void) {
    return ret_f(f32(arg(0) * 0x14 + 0x3C42C0), 0x3C42C0);
}
DECOMP_PORT(0011DA90, kDiffFloatRet | kDiffNoResult)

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

static void decomp_0011E960(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_0011C7B0, 0x11E970, self, 0xD));
}
DECOMP_PORT(0011E960, kDiffNoResult)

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

static void decomp_0011F0A8(void) {
    // reads register 2 on entry: v3
    return;
}
DECOMP_PORT(0011F0A8, 0)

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

static void decomp_0011F430(void) {
    return tail(f_0011F378, 0x3EE858 /* "ProgressUpdate" */, Num(100.0f));
}
DECOMP_PORT(0011F430, kDiffNoResult)

static void decomp_0011F4A8(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0011F4A8, kDiffNoResult)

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
