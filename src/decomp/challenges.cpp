// Challenges on the road in Career.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0011B2E8(void), f_0011B8C8(void), f_0011CE98(void), f_0011DBF0(void), f_0011DC10(void), f_0012CBD0(void);
void f_0012D028(void), f_001333D8(void), f_00133440(void), f_00133480(void), f_0013CD00(void), f_0013CEC8(void), f_0013E7B8(void);
void f_0013EA08(void), f_00172BE0(void), f_00172C60(void), f_00175648(void), f_00176698(void), f_001766E8(void), f_00176840(void);
void f_00179920(void), f_00179A08(void), f_0017B708(void), f_00184098(void), f_001AF278(void), f_001BBEE8(void), f_001D5D30(void);
void f_00298B00(void), f_0029C968(void), f_002DE250(void), f_00335D10(void), f_003A7068(void), f_003A72D8(void), f_003A778C(void);
}

using namespace decomp_lang;

static void decomp_00173118(void) {
    return tail(f_00172BE0);
}
DECOMP_PORT(00173118, kDiffNoResult)

static void decomp_00173120(void) {
    Frame frame(0xA0);
    int32_t v131;
    int32_t v132;
    Num r259;
    int32_t v136;
    int32_t v137;
    int32_t v12;
    Num r269;
    int32_t v143;
    int32_t v22;
    int32_t v23;
    int32_t v152;
    Num r279;
    int32_t v155;
    int32_t v31;
    int32_t slot;
    int32_t v37;
    int32_t v41;
    int32_t v297;
    int32_t v43;
    int32_t v172;
    int32_t v173;
    int32_t v298;
    int32_t v176;
    Num r49;
    int32_t v177;
    int32_t v305;
    Num r54;
    int32_t v55;
    int32_t v182;
    int32_t v183;
    Num r58;
    int32_t v185;
    Num r316;
    int32_t v189;
    int32_t v190;
    int32_t car;
    Num r68;
    Num r69;
    Num r70;
    int32_t v199;
    Num r77;
    Num r91;
    int32_t car2;
    int32_t v102;
    int32_t v103;
    int32_t v106;
    int32_t v107;
    int32_t v108;
    int32_t v109;
    int32_t v114;
    int32_t v126;
    int32_t v127;
    v12 = call(f_001766E8, 0x173150);
    if (v12 == 0) {
        if (i32(0x3CDA24) < 6) {
            v22 = i32(0x3CDA80);
            v23 = 0;
            if (v22 > 0) {
                for (;;) {
                    v31 = v23 * 0xC;
                    if (i32(v31 + 0x3CDA48) != 0) {
                        ++v23;
                    } else {
                        v37 = call(f_0013CEC8, 0x1731B4, i32(0x3CD170), i32(v31 + 0x3CDA50));
                        v41 = i32(0x3CD170);
                        if (u8(v37 + 0x1C) != 0) {
                            v43 = call(f_0013CEC8, 0x1731C8, v41, i32(v31 + 0x3CDA50));
                            r49 = f32(v43 + 4) - f32(0x3CDA38);
                            if (0.0f <= r49) {
                                r54 = f32(kRaceClock);
                                v55 = call(f_0013CEC8, 0x1731F8, i32(0x3CD170), i32(v31 + 0x3CDA50));
                                r58 = f32(v55 + 0xC);
                                i32(v31 + 0x3CDA48) = 1;
                                f32(v31 + 0x3CDA4C) = r54 - r49 / max(0.1f, r58);
                                car = call(f_00179A08, 0x17321C, i32(v31 + 0x3CDA50));
                                r68 = f32(car + 0x104);
                                r69 = f32(car + 0x108);
                                r70 = f32(car + 0x10C);
                                r77 = sqrt(r68 * r68 + r69 * r69 + r70 * r70);
                                if (13.333333f < r77) {
                                    r91 = (13.333333f / r77 - 1.0f) * (f32(car + 0xC0) * 59.94f);
                                    f32(frame.sp) = r68 * r91;
                                    f32(frame.sp + 4) = f32(car + 0x108) * r91;
                                    f32(frame.sp + 8) = f32(car + 0x10C) * r91;
                                    call(f_0017B708, 0x1732AC, car, frame.sp, car + 0x88);
                                }
                            }
                        }
                        v22 = i32(0x3CDA80);
                        ++v23;
                    }
                    if (v23 >= v22) break;
                }
            }
            v102 = i32(0x3CDA7C);
            v103 = i32(0x3CDA24);
            if (v102 != 0) goto L1734A0;
            v106 = 0 - v22;
            if (v102 < v22) {
                v107 = v22;
                v108 = v106 & 3;
                v109 = 0x3CDA48;
                if (v108 != 0) {
                    if (v108 < 3) {
                        if (v108 >= 2) {
                            v114 = i32(v109);
                        } else {
                            v109 += 0xC;
                            if (i32(0x3CDA48) != 0) {
                                i32(0x3CDA7C) = 0x3CDA48;
                                v102 = 0x3CDA48;
                            }
                            --v107;
                            v114 = i32(v109);
                        }
                        if (v114 == 0) {
                            v109 += 0xC;
                        } else {
                            if (v102 == 0) {
                                i32(0x3CDA7C) = v109;
                            } else {
                                if (!(f32(v109 + 4) < f32(v102 + 4))) {
                                    v109 += 0xC;
                                    goto L17334C;
                                }
                                i32(0x3CDA7C) = v109;
                            }
                            v102 = v109;
                            v109 += 0xC;
                        }
L17334C:
                        --v107;
                    }
                    if (i32(v109) == 0) {
                        --v107;
                    } else {
                        if (v102 == 0) {
                            i32(0x3CDA7C) = v109;
                        } else {
                            if (!(f32(v109 + 4) < f32(v102 + 4))) {
                                --v107;
                                goto L173388;
                            }
                            i32(0x3CDA7C) = v109;
                        }
                        v102 = v109;
                        --v107;
                    }
L173388:
                    v109 += 0xC;
                    if (v107 == 0) goto L17346C;
                }
                for (;;) {
                    if (i32(v109) == 0) {
                        v126 = i32(v109 + 0xC);
                    } else {
                        if (v102 == 0) {
                            i32(0x3CDA7C) = v109;
                        } else {
                            if (!(f32(v109 + 4) < f32(v102 + 4))) {
                                v126 = i32(v109 + 0xC);
                                goto L1733C8;
                            }
                            i32(0x3CDA7C) = v109;
                        }
                        v102 = v109;
                        v126 = i32(v109 + 0xC);
                    }
L1733C8:
                    v127 = v109 + 0xC;
                    if (v126 != 0) {
                        if (v102 == 0) {
                            i32(0x3CDA7C) = v127;
                        } else {
                            if (!(f32(v127 + 4) < f32(v102 + 4))) {
                                v131 = i32(v109 + 0x18);
                                goto L1733FC;
                            }
                            i32(0x3CDA7C) = v127;
                        }
                        v102 = v127;
                    }
                    v131 = i32(v109 + 0x18);
L1733FC:
                    v132 = v109 + 0x18;
                    if (v131 != 0) {
                        if (v102 == 0) {
                            i32(0x3CDA7C) = v132;
                        } else {
                            if (!(f32(v132 + 4) < f32(v102 + 4))) {
                                v136 = i32(v109 + 0x24);
                                goto L173430;
                            }
                            i32(0x3CDA7C) = v132;
                        }
                        v102 = v132;
                    }
                    v136 = i32(v109 + 0x24);
L173430:
                    v137 = v109 + 0x24;
                    if (v136 != 0) {
                        if (v102 == 0) {
                            i32(0x3CDA7C) = v137;
                        } else {
                            if (!(f32(v137 + 4) < f32(v102 + 4))) {
                                v107 -= 4;
                                goto L173464;
                            }
                            i32(0x3CDA7C) = v137;
                        }
                        v102 = v137;
                    }
                    v107 -= 4;
L173464:
                    v109 += 0x30;
                    if (v107 == 0) break;
                }
            }
L17346C:
            v103 = i32(0x3CDA24);
            if (v102 == 0) goto L1734A0;
            v143 = (uint32_t)v103 < (uint32_t)7;
            if (v102 == i32(0x3CDA78)) goto L1734A4;
            if (call(f_002DE250, 0x173488) != 0) i32(0x3CDA34) = i32(0x3CDA30);
        }
        v103 = i32(0x3CDA24);
L1734A0:
        v143 = (uint32_t)v103 < (uint32_t)7;
L1734A4:
        v12 = 0x400000 /* "rdtrdmg.sfx" */;
        if (v143 != 0) {
            v152 = v103;
            v12 -= 0x77A0;
            v155 = i32(v103 * 4 + v12);
            if (v152 == 0) {
                slot = call(f_00179920, 0x1734CC, 0);
                v297 = i32(i32(0x3CDA78) + 8);
                v298 = call(f_0013CEC8, 0x1734E8, i32(0x3CD170), slot);
                v305 = i32(v298 + v297 * 4 + 0x20);
                if (i32(kRaceTick) < 0x3D) {
                    v12 = 0x3D0000;
                } else {
                    if (i32(v305) != 0) {
                        v12 = 0x3D0000;
                    } else {
                        if (!(f32(v305 + 4) < 2.5f)) {
                            v12 = 0x3D0000;
                            return ret(v12);
                        }
                        v12 = 0x3D0000;
                    }
                    r316 = f32(v12 - 0x2534);
                    i32(0x3CDA24) = 1;
                    f32(0x3CDA28) = r316;
                }
            } else {
                if (v152 == 2) {
                    r279 = f32(kRaceClock);
                    if (3.0f <= r279 - f32(0x3CDA28)) {
                        f32(0x3CDA28) = r279;
                        i32(0x3CDA24) = 4;
                    }
                    v12 = 0x3D0000;
                    f32(0x3CDA44) = r279;
                    i32(0x3CDA2C) = 1;
                } else {
                    if (v152 == 3) {
                        car2 = call(f_00179A08, 0x173564, i32(i32(0x3CDA78) + 8));
                        if (f32(car2 + 0x1B74) < 0.1f && i32(car2 + 0x1BB8) == 4) {
                            r259 = max(0.4f - abs(f32(car2 + 0x1B80)), 0.0f) * 49.050003f * f32(car2 + 0xC0);
                            f32(frame.sp) = f32(car2 + 0x7C) * r259;
                            f32(frame.sp + 4) = f32(car2 + 0x80) * r259;
                            f32(frame.sp + 8) = f32(car2 + 0x84) * r259;
                            call(f_0017B708, 0x173604, car2, frame.sp, car2 + 0x88);
                        }
                        r269 = f32(kRaceClock);
                        if (3.0f <= r269 - f32(0x3CDA28)) {
                            f32(0x3CDA28) = r269;
                            i32(0x3CDA24) = 4;
                        }
                        v12 = 0x3D0000;
                        f32(0x3CDA44) = r269;
                        i32(0x3CDA2C) = 0;
                    } else {
                        if (v152 == 4) {
                            v172 = i32(0x3CDA80);
                            v173 = 0;
                            if (v172 > 0) {
                                v176 = v172 & 3;
                                v177 = 0x3CDA48;
                                if (v172 > 0) {
                                    if (v176 == 0) {
                                        v190 = i32(v177);
                                        goto L173754;
                                    }
                                    if (v176 < 2) {
                                        v189 = i32(v177);
                                        goto L17372C;
                                    }
                                    if (v176 < 3) {
                                        v183 = i32(v177);
                                    } else {
                                        if (i32(0x3CDA48) == 0) {
                                            v177 += 0xC;
                                        } else {
                                            v182 = i32(v177 + 0x30) != v177;
                                            v177 += 0xC;
                                            if (v182 != 0) goto L1737CC;
                                        }
                                        v173 = 1;
                                        v183 = i32(v177);
                                    }
                                    if (v183 == 0) {
                                        v177 += 0xC;
                                    } else {
                                        v185 = v177 != i32(0x3CDA78);
                                        v177 += 0xC;
                                        if (v185 != 0) goto L1737CC;
                                    }
                                    ++v173;
                                }
                                v189 = i32(v177);
L17372C:
                                ++v173;
                                if (v189 != 0 && v177 != i32(0x3CDA78)) goto L1737CC;
                                v177 += 0xC;
                                if (v173 >= v172) goto L3EF;
L173750:
                                for (;;) {
                                    v190 = i32(v177);
                                    break;
                                }
L173754:
                                if (v190 == 0) {
                                    v199 = i32(v177 + 0xC);
                                } else {
                                    if (v177 != i32(0x3CDA78)) goto L1737CC;
                                    v199 = i32(v177 + 0xC);
                                }
                                if (v199 == 0 || v177 + 0xC == i32(0x3CDA78)) {
                                    if (i32(v177 + 0x18) == 0 || v177 + 0x18 == i32(0x3CDA78)) {
                                        if (i32(v177 + 0x24) == 0 || v177 + 0x24 == i32(0x3CDA78)) {
                                            v173 += 4;
                                            v177 += 0x30;
                                            if (v173 < v172) goto L173750;
                                            goto L3EF;
                                        }
                                    }
                                }
L1737CC:
                                v12 = 1;
                                f32(0x3CDA28) = f32(kRaceClock);
                                i32(0x3CDA24) = 5;
                                i32(0x3CDA40) = 1;
                                return ret(v12);
                            }
L3EF:
                            v12 = 0x3D0000;
                        } else if (v152 == 5) {
                            v12 = 0x172A70;
                            if (4.0f <= f32(kRaceClock) - f32(0x3CDA28)) {
                                call_at(v12, 0x173834, v155);
                                v12 = 6;
                                f32(0x3CDA28) = f32(kRaceClock);
                                i32(0x3CDA24) = 6;
                            }
                        }
                    }
                }
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(00173120, kDiffNoResult)

static void decomp_00173878(void) {
    Frame frame(0x3C0);
    int32_t v144;
    int32_t v91;
    int32_t v127;
    int32_t v3 = i32(0x3CDA24);
    int32_t v8 = (uint32_t)(v3 - 1) < (uint32_t)5;
    if (v8 != 0) {
        if (v3 == 2) {
            v8 = call(f_0011B2E8, 0x1739E4, -1, Num(max(0.1f, 3.0f - (f32(kRaceClock) - f32(0x3CDA28)))));
        } else {
            if (v3 == 3) {
                Num r184 = call_f(f_0011DBF0, 0x173968, 0);
                Num r189 = call_f(f_0011DC10, 0x173974, 0);
                v8 = call(f_0011B8C8, 0x1739A0, -1, 0xC, 0x3F88C8 /* "See Ya!" */, Num(1.3f), r184, r189);
            } else {
                if (v3 == 4) {
                    v8 = 0x3D0000;
                    if (i32(0x3CDA2C) != 0 && f32(kRaceClock) - f32(0x3CDA28) < 3.0f) v8 = call(f_0011B2E8, 0x173A34, -1, Num(-1.0f));
                } else {
                    if (v3 == 5) {
                        v8 = 0x3D0000;
                        if (i32(0x3CDA7C) != 0 && f32(kRaceClock) - f32(0x3CDA28) < 4.0f) {
                            int32_t car2 = call(f_00179A08, 0x173A88, i32(i32(0x3CDA78) + 8));
                            call(f_003A7068, 0x173A98, frame.sp, 0x3F88D0, car2 + 0x1E4);
                            if (i32(0x3CDA7C) != i32(0x3CDA78)) {
                                if (i32(0x3CDA30) < 2) {
                                    v91 = 0x3F8918;
                                } else {
                                    v91 = 0x3F8910;
                                }
                                int32_t v95 = 0;
                                call(f_003A7068, 0x173B2C, frame.sp + 0x130, 0x3F88F0 /* "and won %d Reputation Point%s!" */, i32(0x3CDA30), v91);
                                int32_t v100 = call(f_0012D028, 0x173B34);
                                if (call(f_0012CBD0, 0x173B40, frame.sp + 0x100, v100) != 0) {
                                    int32_t v108 = call(f_0012D028, 0x173B50);
                                    v95 = v108 + i32(0x3CDA30) >= i32(frame.sp + 0x108);
                                    if (v95 != 0) {
                                        if (call(f_003A72D8, 0x173B88, i32(frame.sp + 0x100), 0x3F8938 /* "car" */) != 0) {
                                            v127 = 0x3F8940 /* "track" */;
                                        } else {
                                            v127 = 0x3F8938 /* "car" */;
                                        }
                                        call(f_003A7068, 0x173BA8, frame.sp + 0x230, 0x3F8920 /* "You unlocked a %s:" */, v127);
                                        if (call(f_003A72D8, 0x173BC0, i32(frame.sp + 0x100), 0x3F8938 /* "car" */) != 0) {
                                            v144 = 0x3F8918;
                                        } else {
                                            v144 = 0x3F8950 /* "The " */;
                                        }
                                        call(f_003A7068, 0x173BE8, frame.sp + 0x2B0, 0x3F8948 /* "%s%s" */, v144, i32(frame.sp + 0x104));
                                    }
                                }
                                i32(frame.sp + 0x338) = frame.sp + 0x130;
                                i32(frame.sp + 0x334) = frame.sp;
                                i32(frame.sp + 0x330) = 0x3F8958 /* "You beat" */;
                                i32(frame.sp + 0x33C) = 0;
                                u64(frame.sp + 0x110) = u64(frame.sp + 0x330);
                                u64(frame.sp + 0x118) = u64(frame.sp + 0x338);
                                v8 = call(f_0011CE98, 0x173C30, frame.sp + 0x110, 0, 0);
                                if (v95 != 0) v8 = call(f_00172C60, 0x173C40, frame.sp + 0x230, frame.sp + 0x2B0);
                            } else {
                                i32(frame.sp + 0x110) = frame.sp;
                                i32(frame.sp + 0x118) = 0;
                                i32(frame.sp + 0x114) = 0x3F88D8 /* "has defeated you!" */;
                                u64(frame.sp + 0x100) = u64(frame.sp + 0x110);
                                i32(frame.sp + 0x108) = i32(frame.sp + 0x118);
                                v8 = call(f_0011CE98, 0x173AE4, frame.sp + 0x100, 0, 0);
                            }
                        }
                    } else {
                        int32_t car = call(f_00179A08, 0x1738E4, i32(i32(0x3CDA78) + 8));
                        call(f_003A7068, 0x1738F4, frame.sp, 0x3F8880 /* "%s?" */, car + 0x1E4);
                        i32(frame.sp + 0x114) = frame.sp;
                        i32(frame.sp + 0x118) = 0;
                        i32(frame.sp + 0x110) = 0x3F8888 /* "Race to the track against" */;
                        u64(frame.sp + 0x100) = u64(frame.sp + 0x110);
                        i32(frame.sp + 0x108) = i32(frame.sp + 0x118);
                        uint64_t v43 = u64(0x3F88C0);
                        u64(frame.sp + 0x120) = u64(0x3F88B8);
                        u64(frame.sp + 0x128) = v43;
                        v8 = call(f_0011CE98, 0x173958, frame.sp + 0x100, frame.sp + 0x120, 2);
                    }
                }
            }
        }
    }
    return ret(v8);
}
DECOMP_PORT(00173878, 0)

static void decomp_00173C68(void) {
    const int32_t b = arg(1);
    int32_t v2 = 1;
    int32_t v4 = b & 0xFFFF;
    if (i32(0x3CDA24) == 1) {
        Num r7 = f32(kRaceClock);
        v2 = 0x58;
        if (0.25f < r7 - f32(0x3CDA28)) {
            int32_t v13 = v4 != v2;
            v2 = 0x43;
            if (v13 == 0) {
                f32(0x3CDA28) = r7;
                i32(0x3CDA24) = 2;
                return ret(2);
            }
            if (v4 == v2) return tail(f_00175648, 0x102, 0);
        }
    }
    return ret(v2);
}
DECOMP_PORT(00173C68, kDiffNoResult)

static void decomp_00173CE0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v4;
    int32_t v8;
    Num r139;
    Num r142;
    int32_t v79;
    int32_t v80;
    int32_t v83;
    int32_t v84;
    int32_t v85;
    int32_t v24;
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v92;
    int32_t v26;
    int32_t car2;
    int32_t car;
    int32_t driver;
    int32_t v45;
    int32_t v113;
    int32_t v116;
    Num r52;
    int32_t v53;
    Num r119;
    int32_t v54;
    Num r127;
    v4 = i32(0x3CDA24);
    v8 = 2;
    if ((uint32_t)v4 < (uint32_t)7) {
        if (v4 != 0) {
            if (v4 == 3) {
                if (self != i32(i32(0x3CDA78) + 8)) {
                    i32(b) = 0;
                    goto L173E7C;
                }
                car2 = call(f_00179A08, 0x173E40, self);
                v8 = 0;
                if (!(f32(car2 + 0x1B5C) < 13.333333f)) {
                    v8 = 1;
                    return ret(v8);
                }
                f32(b) = 22.222223f;
                return ret(v8);
            }
            if (v4 == 4 || v4 == 5) {
                v79 = i32(0x3CDA80);
                v80 = 0;
                if (v79 > 0) {
                    v83 = v79 & 3;
                    v84 = 0x3CDA50;
                    v85 = 0;
                    if (v79 > 0) {
                        if (v83 == 0) {
                            v92 = i32(v84);
                            goto L173F34;
                        }
                        if (v83 < 2) {
                            v91 = i32(v84);
                            goto L173F10;
                        }
                        if (v83 < 3) {
                            v90 = i32(v84);
                        } else {
                            v89 = v80;
                            if (i32(0x3CDA50) == self) goto L173E84;
                            v84 = 0x3CDA5C;
                            v85 = 0xC;
                            v80 = 1;
                            v90 = i32(0x3CDA5C);
                        }
                        v89 = v85;
                        if (v90 == self) goto L173E84;
                        v84 += 0xC;
                        v85 += 0xC;
                        ++v80;
                    }
                    v91 = i32(v84);
L173F10:
                    v89 = v85;
                    if (v91 == self) goto L173E84;
                    ++v80;
                    v84 += 0xC;
                    v85 += 0xC;
                    if (v80 >= v79) goto L3E9;
L173F30:
                    for (;;) {
                        v92 = i32(v84);
                        break;
                    }
L173F34:
                    v89 = v85;
                    if (v92 != self) {
                        v89 = v85 + 0xC;
                        if (i32(v84 + 0xC) != self) {
                            v89 = v85 + 0x18;
                            if (i32(v84 + 0x18) != self) {
                                v89 = v85 + 0x24;
                                if (i32(v84 + 0x24) != self) {
                                    v80 += 4;
                                    v84 += 0x30;
                                    v85 += 0x30;
                                    if (v80 < v79) goto L173F30;
                                    goto L3E9;
                                }
                            }
                        }
                    }
L173E84:
                    v8 = 1;
                    if (i32(v89 + 0x3CDA48) == 0) return ret(v8);
                    car = call(f_00179A08, 0x173F88, self);
                    driver = call(f_001BBEE8, 0x173F94, self);
                    v113 = call_at(i32(i32(driver) + 0x10), 0x173FA8, driver);
                    v116 = i32(v113 + 0x94);
                    r119 = call_f(f_0013EA08, 0x173FB0);
                    v8 = 0;
                    r127 = f32(car + 0x88) - f32(v116 + 0x88);
                    f32(frame.sp) = r127;
                    r139 = f32(car + 0x8C) - f32(v116 + 0x8C);
                    f32(frame.sp + 4) = r139;
                    r142 = f32(car + 0x90) - f32(v116 + 0x90);
                    f32(frame.sp + 8) = r142;
                    f32(b) = max((sqrt(r127 * r127 + r139 * r139 + r142 * r142) - (r119 + 5.334f + 0.61f)) * 0.8f, 0.0f);
                    return ret(v8);
                }
L3E9:
                v8 = 1;
                return ret(v8);
            }
            if (v4 == 6) return ret(v8);
            v24 = i32(0x3CDA78);
            if (v24 == 0) {
                i32(b) = 0;
                goto L173E7C;
            }
            v26 = i32(0x3CDA24);
            if (self != i32(v24 + 8)) {
                if (v26 == 2 && 3.0f - (f32(kRaceClock) - f32(0x3CDA28)) < 0.3f) {
                    i32(b) = 0;
                    goto L173E7C;
                }
                v45 = call(f_0013CEC8, 0x173DB8, i32(0x3CD170), self);
                r52 = f32(v45 + 0xC);
                v53 = i32(i32(0x3CDA78) + 8);
                v54 = call(f_0013CEC8, 0x173DD4, i32(0x3CD170), self);
                call(f_0013CD00, 0x173DEC, i32(v54 + v53 * 4 + 0x20), self, frame.sp);
                if (call(f_0013E7B8, 0x173E08, Num(f32(frame.sp + 4)), r52, r52, Num(7.8480005f)) != 0) {
                    i32(b) = 0;
                    goto L173E7C;
                }
                f32(b) = 17.777779f;
                goto L173E7C;
            }
        }
        i32(b) = 0;
L173E7C:
        v8 = 0;
    }
    return ret(v8);
}
DECOMP_PORT(00173CE0, 0)

static void decomp_00174070(void) {
    Frame frame(0x10);
    call(f_00119290, 0x174084, 0x447138);
    Num r10 = f32(0x3F0FF4);
    f32(0x44712C) = r10;
    i32(0x447128) = 0x7F000000;
    f32(0x447130) = r10;
    i32(0x3CDA10) = 0;
    i32(0x3CDA18) = 0x2710;
    i32(0x3CDA14) = 0;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(00174070, kDiffFloatRet)

static void decomp_001740D0(void) {
    return ret(i32(0x3CDA34));
}
DECOMP_PORT(001740D0, 0)

static void decomp_001740E0(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(001740E0, kDiffNoResult)

static void decomp_001740E8(void) {
    i32(0x3CDA34) = 0;
    return ret(0x3D0000);
}
DECOMP_PORT(001740E8, kDiffNoResult)

static void decomp_001740F8(void) {
    const int32_t self = arg(0);
    int32_t v2;
    int32_t v3;
    int32_t v5;
    int32_t v6;
    int32_t v11;
    int32_t v12;
    int32_t v13;
    v2 = i32(0x3CDA80);
    v3 = 0;
    if (v2 > 0) {
        v5 = 0x3CDA50;
        v6 = v2 & 3;
        if (v2 > 0) {
            if (v6 == 0) {
                v13 = i32(v5);
                goto L17417C;
            }
            if (v6 < 2) {
                v12 = i32(v5);
                goto L174160;
            }
            if (v6 < 3) {
                v11 = i32(v5);
            } else {
                v5 = 0x3CDA5C;
                if (i32(0x3CDA50) == self) return ret(1);
                v3 = 1;
                v11 = i32(v5);
            }
            v5 += 0xC;
            if (v11 == self) return ret(1);
            ++v3;
        }
        v12 = i32(v5);
L174160:
        ++v3;
        if (v12 == self) return ret(1);
        v5 += 0xC;
        if (v3 >= v2) return ret(0);
L174178:
        for (;;) {
            v13 = i32(v5);
            break;
        }
L17417C:
        if (v13 != self && i32(v5 + 0xC) != self && i32(v5 + 0x18) != self) {
            v3 += 4;
            if (i32(v5 + 0x24) != self) {
                v5 += 0x30;
                if (v3 < v2) goto L174178;
                return ret(0);
            }
        }
        return ret(1);
    }
    return ret(0);
}
DECOMP_PORT(001740F8, 0)

// CareerIsFreeRoamActive
static void decomp_001741C0(void) {
    return ret(i32(0x3CDA24) != 6);
}
DECOMP_PORT_INSIDE(001741C0, 0)

static void decomp_001741D8(void) {
    return ret(i32(0x3CDA24) == 6);
}
DECOMP_PORT(001741D8, 0)

static void decomp_001741F0(void) {
    int32_t v1 = i32(0x3CDA24);
    if (v1 > 0 && (v1 < 4 || (v1 < 7 && v1 >= 5))) return ret(1);
    return ret(0);
}
DECOMP_PORT(001741F0, 0)

static void decomp_00174228(void) {
    // reads register 2 on entry: v2
    return ret_f(61.0f);
}
DECOMP_PORT(00174228, kDiffFloatRet | kDiffNoResult)

static void decomp_00174238(void) {
    int32_t v1 = i32(0x3CDA78);
    int32_t v2 = -1;
    if (v1 != 0) v2 = i32(v1 + 8);
    return ret(v2);
}
DECOMP_PORT(00174238, 0)

static void decomp_00174258(void) {
    Frame frame(0x20);
    int32_t v6 = result();
    int32_t v5 = i32(0x3CDA20);
    if (v5 != 0) {
        v6 = call(f_00298B00, 0x17427C, v5);
        i32(0x3CDA20) = 0;
    }
    int32_t v10 = i32(0x3CDA1C);
    if (v10 != 0) {
        v6 = call(f_0029C968, 0x174298, v10);
        i32(0x3CDA1C) = 0;
    }
    return ret(v6);
}
DECOMP_PORT(00174258, kDiffNoResult)

static void decomp_001742B0(void) {
    f32(0x3CDA28) = f32(kRaceClock);
    i32(0x3CDA24) = 7;
    return ret(0x3D0000);
}
DECOMP_PORT(001742B0, kDiffNoResult)

static void decomp_001742D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = 1;
    Num r14 = f32(self) * f32(b) + f32(self + 4) * f32(b + 4) + f32(self + 8) * f32(b + 8);
    if (!(0.8f < r14)) v2 = 0;
    return ret_f(r14, v2);
}
DECOMP_PORT(001742D0, kDiffFloatRet)

static void decomp_00174320(void) {
    const int32_t self = arg(0);
    int32_t v2;
    int32_t v3;
    int32_t v5;
    int32_t v6;
    int32_t v10;
    int32_t v13;
    int32_t v14;
    v2 = i32(0x3CDA80);
    v3 = 0;
    if (v2 > 0) {
        v5 = 0x3CDA48;
        v6 = v2 & 3;
        if (v2 > 0) {
            if (v6 == 0) {
                v14 = i32(v5 + 8);
                goto L1743AC;
            }
            if (v6 < 2) {
                v13 = i32(v5 + 8);
                goto L174394;
            }
            v10 = i32(v5 + 8);
            if (v6 >= 3) {
                v5 += 0xC;
                if (v10 == self) return ret(i32(0x3CDA48));
                v3 = 1;
                v10 = i32(v5 + 8);
            }
            if (v10 == self) return ret(i32(v5));
            v5 += 0xC;
            ++v3;
        }
        v13 = i32(v5 + 8);
L174394:
        ++v3;
        if (v13 == self) return ret(i32(v5));
        v5 += 0xC;
        if (v3 >= v2) return ret(0);
L1743A8:
        for (;;) {
            v14 = i32(v5 + 8);
            break;
        }
L1743AC:
        if (v14 != self) {
            if (i32(v5 + 0x14) == self) return ret(i32(v5 + 0xC));
            if (i32(v5 + 0x20) == self) return ret(i32(v5 + 0x18));
            v3 += 4;
            if (i32(v5 + 0x2C) == self) return ret(i32(v5 + 0x24));
            v5 += 0x30;
            if (v3 < v2) goto L1743A8;
            return ret(0);
        }
        return ret(i32(v5));
    }
    return ret(0);
}
DECOMP_PORT(00174320, 0)

static void decomp_00174400(void) {
    int32_t v2;
    int32_t v3;
    int32_t v6;
    int32_t v7;
    int32_t v12;
    int32_t v13;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v21;
    int32_t v25;
    int32_t v27;
    v2 = i32(0x3CDA80);
    v3 = 0;
    if (v2 > 0) {
        v6 = v2 & 3;
        v7 = 0x3CDA48;
        if (v2 > 0) {
            if (v6 == 0) {
                v17 = i32(v7);
                goto L1744AC;
            }
            if (v6 < 2) {
                v16 = i32(v7);
                goto L174484;
            }
            if (v6 < 3) {
                v13 = i32(v7);
            } else {
                if (i32(0x3CDA48) == 0) {
                    v7 += 0xC;
                } else {
                    v12 = i32(v7 + 0x30) != v7;
                    v7 += 0xC;
                    if (v12 != 0) return ret(1);
                }
                ++v3;
                v13 = i32(v7);
            }
            if (v13 == 0) {
                v7 += 0xC;
            } else {
                v15 = v7 != i32(0x3CDA78);
                v7 += 0xC;
                if (v15 != 0) return ret(1);
            }
            ++v3;
        }
        v16 = i32(v7);
L174484:
        ++v3;
        if (v16 != 0 && v7 != i32(0x3CDA78)) return ret(1);
        v7 += 0xC;
        if (v3 >= v2) return ret(0);
L1744A8:
        for (;;) {
            v17 = i32(v7);
            break;
        }
L1744AC:
        if (v17 == 0) {
            v21 = i32(v7 + 0xC);
        } else {
            if (v7 != i32(0x3CDA78)) return ret(1);
            v21 = i32(v7 + 0xC);
        }
        if (v21 == 0 || v7 + 0xC == i32(0x3CDA78)) {
            v25 = v7 + 0x18;
            if (i32(v7 + 0x18) == 0) {
                v27 = i32(v7 + 0x24);
            } else {
                if (v25 != i32(0x3CDA78)) return ret(1);
                v27 = i32(v7 + 0x24);
            }
            if (v27 == 0 || v7 + 0x24 == i32(0x3CDA78)) {
                v3 += 4;
                v7 += 0x30;
                if (v3 < v2) goto L1744A8;
                return ret(0);
            }
        }
        return ret(1);
    }
    return ret(0);
}
DECOMP_PORT(00174400, 0)

static void decomp_00174528(void) {
    Frame frame(0x20);
    int32_t slot = call(f_00179920, 0x17453C, 0);
    int32_t v13 = i32(i32(0x3CDA78) + 8);
    int32_t v14 = call(f_0013CEC8, 0x174558, i32(0x3CD170), slot);
    int32_t v21 = i32(v14 + v13 * 4 + 0x20);
    int32_t v23 = 0;
    if (i32(kRaceTick) >= 0x3D) {
        if (i32(v21) != 0) {
            v23 = 1;
        } else if (f32(v21 + 4) < 2.5f) v23 = 1;
    }
    return ret(v23);
}
DECOMP_PORT(00174528, 0)

static void decomp_001745C0(void) {
    Frame frame(0x40);
    int32_t v15 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r7 = f32(kRaceClock);
    if (x0 <= r7 - f32(0x3CDA28)) {
        v15 = 0x3D0000;
        if (b != 0) {
            call_at(b, 0x174608, self, b, x0);
            r7 = f32(kRaceClock);
            v15 = 0x3D0000;
        }
        f32(0x3CDA28) = r7;
        i32(v15 - 0x25DC) = self;
    }
    return ret(v15);
}
DECOMP_PORT(001745C0, 0)

static void decomp_00174630(void) {
    return ret_f(f32(kRaceClock) - f32(0x3CDA28), 0x3D0000);
}
DECOMP_PORT(00174630, kDiffFloatRet)

static void decomp_00174648(void) {
    const int32_t self = arg(0);
    Num r2 = f32(kRaceClock);
    i32(0x3CDA24) = self;
    f32(0x3CDA28) = r2;
    return ret_f(r2, 0x3D0000);
}
DECOMP_PORT(00174648, kDiffFloatRet)

static void decomp_00174668(void) {
    return ret(i32(0x3CDA24) != 7);
}
DECOMP_PORT(00174668, 0)

static void decomp_00174680(void) {
    return ret_f(f32(kRaceClock), 0x3D0000);
}
DECOMP_PORT(00174680, kDiffFloatRet)

static void decomp_00174690(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(i32(self + 0x10) + b * i32(self + 0xC));
}
DECOMP_PORT(00174690, 0)

static void decomp_001746A8(void) {
    Frame frame(0x10);
    call(f_00119290, 0x1746BC, 0x447168);
    Num r10 = f32(0x3F0FF4);
    f32(0x44715C) = r10;
    i32(0x447140) = 0x7F000000;
    f32(0x447160) = r10;
    i32(0x44714C) = 0x7B;
    i32(0x447148) = 0;
    i32(0x447158) = 0;
    i32(0x447150) = 0;
    i32(0x447154) = 0;
    return ret_f(r10, 0x7F000000);
}
DECOMP_PORT(001746A8, kDiffFloatRet)

static void decomp_00175220(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = 0x4472F0;
    i32(0x3CDA88) = 1;
    int32_t v12 = self;
    if (((self | 0x4472F0) & 7) == 0) {
        for (;;) {
            uint64_t v35 = u64(v12 + 8);
            uint64_t v36 = u64(v12 + 0x10);
            uint64_t v37 = u64(v12 + 0x18);
            u64(v7) = u64(v12);
            u64(v7 + 8) = v35;
            u64(v7 + 0x10) = v36;
            u64(v7 + 0x18) = v37;
            v12 += 0x20;
            v7 += 0x20;
            if (v12 == self + 0x40) break;
        }
    } else {
        for (;;) {
            uint64_t v30 = u64(v12 + 8);
            uint64_t v31 = u64(v12 + 0x10);
            uint64_t v32 = u64(v12 + 0x18);
            u64(v7) = u64(v12);
            u64(v7 + 8) = v30;
            u64(v7 + 0x10) = v31;
            u64(v7 + 0x18) = v32;
            v12 += 0x20;
            v7 += 0x20;
            if (v12 == self + 0x40) break;
        }
    }
    i32(v7) = i32(v12);
    call(f_003A778C, 0x175358, 0x447338, b);
    int32_t v48 = call(f_00335D10, 0x175368);
    i32(0x3CDA9C) = 0;
    i32(0x3CDAC4) = 1;
    i32(0x3CDAC8) = 0;
    i32(0x4472DC) = 0;
    i32(0x447358) = 0;
    i32(0x3CDA98) = 0;
    i32(0x3CDA94) = v48;
    i32(0x3CDA90) = 1;
    call(f_00176698, 0x1753A4, 0);
    call(f_00176840, 0x1753AC, kRaceModeState);
    call(f_00176840, 0x1753B4, 0x4472D0);
    i32(kRaceModeState) = 0;
    i32(kEventBits) = 0x2800;
    if (i32(self + 0x18) != 0) i32(kEventBits) = 0x2C00;
    Num r71 = f32(self + 0x30);
    i32(0x4472E8) = 1;
    i32(0x3CDAC0) = 0;
    f32(0x3CE4E0) = max(r71, 1.0f);
    int32_t v80 = call(f_00133480, 0x175404, 0x1D800);
    i32(0x4472E0) = v80;
    int32_t v85 = call(f_00133440, 0x175414, v80);
    i32(0x4472E4) = v85;
    call(f_001333D8, 0x175424, v85);
    call(f_00184098, 0x17542C);
    call(f_001AF278, 0x175434);
    return tail(frame, f_001D5D30);
}
DECOMP_PORT(00175220, kDiffNoResult)
