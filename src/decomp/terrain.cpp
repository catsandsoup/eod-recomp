// The ground of a track: surfaces, heights and sections.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E870(void), f_00132548(void), f_00132638(void), f_001337F0(void), f_00133B30(void);
void f_001342A8(void), f_00134620(void), f_001346F0(void), f_00134A70(void), f_00135818(void), f_00135820(void), f_00135848(void);
void f_00135C80(void), f_001363A0(void), f_001363C0(void), f_001364D0(void), f_00136618(void), f_00136D68(void), f_00137198(void);
void f_00137568(void), f_001376A8(void), f_001377C0(void), f_001378A8(void), f_001379C0(void), f_00330268(void), f_00330390(void);
void f_00331BF0(void), f_00331DF0(void), f_00331E48(void), f_00335CD8(void), f_00335CE0(void), f_00335CE8(void), f_00335CF0(void);
void f_00338398(void), f_003A30D0(void), f_003A3CC8(void), f_003A4D58(void), f_003A4D78(void), f_003A5E1C(void), f_003A5FD0(void);
void f_003A6130(void), f_003A7068(void), f_003A70E0(void), f_003A72D8(void), f_003A738C(void), f_003A74B8(void), f_003A778C(void);
void f_003A78A0(void), f_003A79D8(void), f_003A7C70(void), f_003A7E30(void);
}

using namespace decomp_lang;

static void decomp_00134048(void) {
    Frame frame(0x170);
    int32_t i = 0;
    i32(0x43A620) = 0;
    u64(0x43A340) = u64(0x3F1C08 /* "*locale.res/usenglish_lang.lng" */);
    u64(0x43A348) = u64(0x3F1C10 /* "res/usenglish_lang.lng" */);
    u64(0x43A350) = u64(0x3F1C18 /* "glish_lang.lng" */);
    i32(0x43A358) = i32(0x3F1C20 /* "ng.lng" */);
    i16(0x43A35C) = i16(0x3F1C24);
    i8(0x43A35E) = i8(0x3F1C26);
    u64(0x43A360) = u64(0x3F1C28 /* "*locale.res/usenglish_units.val" */);
    u64(0x43A368) = u64(0x3F1C30 /* "res/usenglish_units.val" */);
    u64(0x43A370) = u64(0x3F1C38 /* "glish_units.val" */);
    u64(0x43A378) = u64(0x3F1C40 /* "its.val" */);
    u64(0x43A320) = u64(0x3F1C48 /* "English (US)" */);
    i32(0x43A328) = i32(0x3F1C50 /* "(US)" */);
    i8(0x43A32C) = i8(0x3F1C54);
    i32(0x43A624) = -1;
    i32(0x43A620) = 1;
    i32(0x3CD00C) = 1;
    i8(frame.sp) = 0;
    for (;;) {
        if (i >= i32(0x43A620)) {
            call(f_001342A8, 0x1341B8, 0);
            break;
        }
        if (call(f_003A72D8, 0x134194, frame.sp, i * 0x60 + 0x43A320) == 0) {
            call(f_001342A8, 0x1341A8, i);
            break;
        }
        ++i;
    }
    u64(0x43A2D8) = u64(0x3CD090);
    u64(0x43A2E0) = u64(0x3CD098);
    u64(0x43A2E8) = u64(0x3CD0A0);
    u64(0x43A2F0) = u64(0x3CD0A8);
    u64(0x43A2F8) = u64(0x3CD0B0);
    u64(0x43A300) = u64(0x3CD0B8);
    u64(0x43A308) = u64(0x3CD0C0);
    i32(0x43A310) = i32(0x3CD0C8);
    int32_t v70 = i32(0x43A310);
    int32_t v71 = 0x2E;
    if (v70 != 0) v71 = 0x2C;
    i8(0x43A2D0) = v71;
    return ret(v70);
}
DECOMP_PORT(00134048, kDiffNoResult)

static void decomp_00134278(void) {
    const int32_t self = arg(0);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t e = arg(4);
    if (e < 0x64) {
        if (e < 0x46) {
            e += 0x7D0;
        } else {
            e += 0x76C;
        }
    }
    return tail(f_003A7068, self, 0x3F1C68 /* "%d/%d/%d" */, d, c, e);
}
DECOMP_PORT(00134278, 0)

static void decomp_001342A8(void) {
    Frame frame(0x80);
    int32_t v16 = result();
    const int32_t self = arg(0);
    if (self >= 0) {
        v16 = 0x60;
        if (self < i32(0x43A620)) {
            int32_t v20 = self * v16;
            i32(frame.sp + 4) = 0;
            int32_t v29 = call(f_00132638, 0x134318, v20 + 0x43A340, 0x4C414E47, frame.sp, frame.sp + 4, 0, frame.sp + 8);
            int32_t v33 = i32(frame.sp + 4);
            if (v29 == 0) {
                call(f_00331E48, 0x1343D8, 0x3F1BF8 /* "Can't load %s" */, v20 + 0x43A340, v33);
            } else {
                call(f_003A5E1C, 0x134334, 0x43A62C, v29, v33);
                call(f_00132548, 0x13433C, v29);
                if (i32(frame.sp) != 0) {
                    call(f_00331E48, 0x1343B4, 0x3F1BE0 /* "Bad version on %s" */, v20 + 0x43A340);
                } else {
                    if (i32(frame.sp + 8) != 0) {
                        int32_t v47 = i32(0x43A66C);
                        int32_t i = 0;
                        if (v47 > 0) {
                            for (;;) {
                                int32_t v51 = i * 8;
                                ++i;
                                i32(v51 + 0x43A670) = i32(v51 + 0x43A670) + 0x43A62C;
                                i32(v51 + 0x43A674) = i32(v51 + 0x43A674) + 0x43A62C;
                                if (i >= v47) break;
                            }
                        }
                    }
                }
                i32(0x43A628) = 0x43A62C;
            }
            call(f_001346F0, 0x1343E4);
            v16 = call(f_00133B30, 0x1343F4, self * 0x60 + 0x43A360);
            i32(0x43A624) = self;
        }
    }
    return ret(v16);
}
DECOMP_PORT(001342A8, kDiffNoResult)

static void decomp_00134420(void) {
    Frame frame(0xA0);
    call(f_00119290, 0x134458, 0x43A2C8);
    i32(0x3CD0CC) = 0x43A2D0;
    i32(0x43A2B8) = 0x3F1C88 /* "Units:MetersAbbreviation" */;
    i32(0x43A2A8) = 0x3F1CA8 /* "Units:KilometersAbbreviation" */;
    i32(0x43A278) = 0x3F1D10 /* "Units:CubicCentimetersAbbreviation" */;
    i32(0x43A288) = 0x3F1CF0 /* "Units:LitersAbbreviation" */;
    i32(0x43A258) = 0x3F1D58 /* "Units:FeetAbbreviation" */;
    i32(0x43A268) = 0x3F1D38 /* "Units:KilogramsAbbreviation" */;
    i32(0x43A238) = 0x3F1D88 /* "Units:MilesPerHourAbbreviation" */;
    i32(0x43A248) = 0x3F1D70 /* "Units:MilesAbbreviation" */;
    int32_t v75 = ~i32(0x3CD008);
    i32(0x43A298) = 0x3F1CC8 /* "Units:KilometersPerHourAbbreviation" */;
    i32(0x43A228) = 0x3F1DA8 /* "Units:GallonsAbbreviation" */;
    i32(0x43A218) = 0x3F1DC8 /* "Units:CubicInchesAbbreviation" */;
    i32(0x43A2C0) = v75;
    i32(0x43A2BC) = 0;
    i32(0x43A2B0) = v75;
    i32(0x43A2AC) = 0;
    i32(0x43A2A0) = v75;
    i32(0x43A29C) = 0;
    i32(0x43A290) = v75;
    i32(0x43A28C) = 0;
    i32(0x43A280) = v75;
    i32(0x43A27C) = 0;
    i32(0x43A270) = v75;
    i32(0x43A26C) = 0;
    i32(0x43A260) = v75;
    i32(0x43A250) = v75;
    i32(0x43A25C) = 0;
    i32(0x43A24C) = 0;
    i32(0x43A240) = v75;
    i32(0x43A23C) = 0;
    i32(0x43A230) = v75;
    i32(0x43A22C) = 0;
    i32(0x43A21C) = 0;
    i32(0x43A208) = 0x3F1DE8 /* "Units:PoundsAbbreviation" */;
    i32(0x43A210) = v75;
    i32(0x43A220) = v75;
    i32(0x43A20C) = 0;
    return ret(0x3F1DE8 /* "Units:PoundsAbbreviation" */);
}
DECOMP_PORT(00134420, 0)

static void decomp_00134620(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v17;
    int32_t v18;
    int32_t v31;
    int32_t v12;
    int32_t v13;
    int32_t v30;
    int32_t i;
    v12 = i32(0x43A628);
    v13 = i32(self);
    if (v12 != 0) {
        i = 0;
        if (i32(v12 + 0x40) > 0) {
            v17 = i32(0x43A628);
            for (;;) {
                v18 = i * 8;
                ++i;
                if (call(f_003A72D8, 0x13467C, v13, i32(v17 + v18 + 0x44)) == 0) {
                    v30 = i32(i32(0x43A628) + v18 + 0x48);
                    goto L13469C;
                }
                if (i >= i32(i32(0x43A628) + 0x40)) break;
                v17 = i32(0x43A628);
            }
        }
    }
    v30 = 0;
L13469C:
    i32(self + 4) = v30;
    if (v30 != 0) {
        v31 = 0x3D0000;
        i32(self + 8) = i32(0x3CD008);
    } else {
        v31 = i32(self);
        i32(self + 4) = v31;
    }
    return ret(v31);
}
DECOMP_PORT(00134620, 0)

static void decomp_001346F0(void) {
    int32_t v1 = i32(0x3CD008);
    i32(0x3CD008) = v1 + 1;
    return ret(v1 + 1);
}
DECOMP_PORT(001346F0, kDiffNoResult)

static void decomp_00134708(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(0x3CD008);
    i32(self) = b;
    i32(self + 4) = 0;
    i32(self + 8) = ~v1;
    return ret(self);
}
DECOMP_PORT(00134708, 0)

static void decomp_00134728(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v25;
    int32_t v9 = i32(0x43A628);
    if (v9 != 0) {
        int32_t i = 0;
        if (i32(v9 + 0x40) > 0) {
            int32_t v15 = i32(0x43A628);
            for (;;) {
                v16 = i * 8;
                if (call(f_003A72D8, 0x13477C, self, i32(v15 + v16 + 0x44)) == 0) {
                    v25 = i32(i32(0x43A628) + v16 + 0x48);
                    return ret(v25 != 0);
                }
                ++i;
                if (i >= i32(i32(0x43A628) + 0x40)) break;
                v15 = i32(0x43A628);
            }
        }
    }
    v25 = 0;
    return ret(v25 != 0);
}
DECOMP_PORT(00134728, 0)

static void decomp_001347D0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v25;
    int32_t v9 = i32(0x43A628);
    if (v9 != 0) {
        int32_t i = 0;
        if (i32(v9 + 0x40) > 0) {
            int32_t v15 = i32(0x43A628);
            for (;;) {
                v16 = i * 8;
                if (call(f_003A72D8, 0x134824, self, i32(v15 + v16 + 0x44)) == 0) {
                    v25 = i32(i32(0x43A628) + v16 + 0x48);
                    return ret(v25 == 0 ? self : v25);
                }
                ++i;
                if (i >= i32(i32(0x43A628) + 0x40)) break;
                v15 = i32(0x43A628);
            }
        }
    }
    v25 = 0;
    return ret(v25 == 0 ? self : v25);
}
DECOMP_PORT(001347D0, 0)

static void decomp_00134878(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00331E48, 0x13489C, 0x3F1C78 /* "%s - %s - %d" */, c, self, b);
    return ret(1);
}
DECOMP_PORT(00134878, 0)

static void decomp_001348B0(void) {
    int32_t self = arg(0);
    if (self == -1) self = i32(0x43A624);
    if (self >= 0 && self < i32(0x43A620)) return ret(self * 0x60 + 0x43A320);
    return ret(0);
}
DECOMP_PORT(001348B0, 0)

static void decomp_001348F0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = i32(0x3CD0CC);
    if (i8(v8) != 0x2E) {
        int32_t v12 = self;
        for (;;) {
            int32_t v14 = call(f_003A74B8, 0x13493C, v12, 0x2E);
            v8 = i32(0x3CD0CC);
            if (v14 == 0) break;
            i8(v14) = u8(v8);
            v12 = self;
        }
    }
    return ret(v8);
}
DECOMP_PORT(001348F0, kDiffNoResult)

static void decomp_00134960(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v25;
    if (c == 0) {
        call(f_003A7068, 0x1349CC, frame.sp, 0x3F1C60, b);
        v25 = self;
    } else {
        int32_t v12 = b;
        if (b < 0) v12 = 0 - v12;
        call(f_003A7068, 0x1349B0, frame.sp, 0x3F1C58 /* "%d.%d" */, quotient(b, 0x64), modulo(v12, 0x64));
        v25 = self;
    }
    int32_t v34 = call(f_003A778C, 0x1349D8, v25, frame.sp);
    if (c == 0) {
        v34 = call(f_003A7E30, 0x1349F0, self, i8(0x43A318));
        if (v34 != 0) i8(v34) = 0;
    }
    return ret(v34);
}
DECOMP_PORT(00134960, 0)

static void decomp_00134A10(void) {
    Frame frame(0x10);
    i32(0x43A628) = 0;
    int32_t v8 = call(f_003A5FD0, 0x134A34, 0x43A62C, 0, 0xC350);
    i32(0x3CD00C) = 0;
    return ret(v8);
}
DECOMP_PORT(00134A10, kDiffNoResult)

static void decomp_00134A48(void) {
    const int32_t self = arg(0);
    if (i32(self + 8) == i32(0x3CD008)) return ret(0x3D0000);
    return tail(f_00134620, self);
}
DECOMP_PORT(00134A48, 0)

// TrackRelocateSectionTable
static void decomp_00134A70(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v128;
    int32_t v132;
    int32_t v146;
    int32_t v22;
    int32_t v26;
    int32_t v32;
    int32_t v35;
    int32_t v36;
    int32_t v44;
    int32_t v46;
    int32_t v49;
    int32_t v52;
    int32_t i;
    int32_t v54;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    int32_t v67;
    int32_t v70;
    int32_t v71;
    int32_t v75;
    int32_t v76;
    int32_t v78;
    int32_t v79;
    int32_t j;
    int32_t v82;
    int32_t v87;
    int32_t v101;
    int32_t v103;
    int32_t v107;
    int32_t v120;
    v22 = call(f_00132638, 0x134AC0, self, 0x56414C54, frame.sp, 0, 0, frame.sp + 4);
    v26 = i32(frame.sp);
    if (v22 == 0) {
        v146 = v22;
        if (b != 0) return ret(v146);
        call(f_00331DF0, 0x134D28, 0x3F2130 /* "Can't get value file %s" */, self);
    } else {
        if (v26 != 0xB) {
            call(f_00331DF0, 0x134D08, 0x3F2108 /* "valtable: mismatched version on %s" */, self);
            v146 = v22;
            return ret(v146);
        }
        if (i32(frame.sp + 4) != 0) {
            v32 = i32(v22 + 4);
            v35 = v32;
            i32(v22) = 0x3F2190;
            i32(v22 + 0xC) = v22 + 0x10;
            v36 = 0;
            if (v32 > 0) {
                for (;;) {
                    v44 = v36 * 0x1C + v22 + 0x10;
                    v46 = i32(v44 + 4);
                    i32(v44) = 0x3F21B0;
                    i32(v44 + 0x14) = 0;
                    i32(v44 + 0x10) = i32(v44 + 0x10) + v22;
                    if (v46 != 0) i32(v44 + 4) = v46 + v22;
                    v49 = i32(v44 + 8);
                    if (v49 != 0) i32(v44 + 8) = v49 + v22;
                    v52 = i32(v44 + 0xC);
                    i = 0;
                    if (v52 <= 0) {
                        v55 = v36 + 1;
                    } else {
                        v54 = i32(v44 + 0x10);
                        v55 = v36 + 1;
                        v56 = i * 8;
                        for (;;) {
                            v57 = v54 + v56;
                            i32(v57) = i32(v57) + v22;
                            i32(v57 + 4) = i32(v57 + 4) + v22;
                            ++i;
                            v56 = i * 8;
                            if (i >= v52) break;
                        }
                    }
                    v67 = v36 * 0x1C;
                    v36 = v55;
                    i32(v67 + v22 + 0x28) = v22;
                    if (v36 >= v35) break;
                }
            }
            v70 = v35;
            v71 = 0;
            if (v70 > 0) {
                v75 = v71 * 0x1C;
                for (;;) {
                    v76 = i32(v22 + 0xC);
                    v78 = i32(v75 + v76 + 8);
                    v79 = v71 + 1;
                    if (v78 != 0) {
                        j = 0;
                        if (i8(v78) != 0) {
                            v82 = 0;
                            if (v70 > 0) {
                                for (;;) {
                                    v87 = j * 0x1C;
                                    if (call(f_003A72D8, 0x134C20, v78, i32(v87 + v76 + 4)) != 0) {
                                        v32 = i32(v22 + 4);
                                    } else {
                                        if (v71 == j) call(f_00331DF0, 0x134C40, 0x3F1FA8 /* "valtab: table "%s" parented to self!" */, v78);
                                        v101 = v71 * 0x1C;
                                        if (v82 != 0) {
                                            v103 = v101 + i32(v22 + 0xC);
                                            v107 = call_at(i32(i32(v103) + 8), 0x134C60, v103);
                                            call(f_00331DF0, 0x134C74, 0x3F1FD0 /* "valtab: table "%s" has ambiguous parent "%s"" */, v107, v78);
                                        }
                                        v120 = i32(v22 + 0xC);
                                        v82 = 1;
                                        i32(v71 * 0x1C + v120 + 0x14) = v87 + v120;
                                        v32 = i32(v22 + 4);
                                    }
                                    ++j;
                                    if (j >= v32) {
                                        if (v82 == 0) break;
                                        v71 = v79;
                                        goto L134CE4;
                                    }
                                    v76 = i32(v22 + 0xC);
                                }
                            }
                            v128 = v71 * 0x1C + i32(v22 + 0xC);
                            v71 = v79;
                            v132 = call_at(i32(i32(v128) + 8), 0x134CC4, v128, kKeep, kKeep, kKeep, kKeep, v32);
                            call(f_00331DF0, 0x134CD8, 0x3F2000 /* "valtab: table "%s" has missing parent "%s"" */, v132, v78);
                            v32 = i32(v22 + 4);
                            goto L134CE4;
                        }
                    }
                    v71 = v79;
L134CE4:
                    v70 = v32;
                    v75 = v71 * 0x1C;
                    if (v71 >= v70) {
                        v146 = v22;
                        return ret(v146);
                    }
                }
            }
        }
    }
    v146 = v22;
    return ret(v146);
}
DECOMP_PORT(00134A70, 0)

static void decomp_00134D60(void) {
    const int32_t self = arg(0);
    return tail(f_00132548, self);
}
DECOMP_PORT(00134D60, 0)

static void decomp_00134D68(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x134D7C, 0x446980));
}
DECOMP_PORT(00134D68, 0)

static void decomp_00134D88(void) {
    Frame frame(0x10);
    call(f_00331E48, 0x134D9C, 0x3F2148 /* "Attempt to call ValueFileLoadHumanReadable() from non-PC pla" */);
    return ret(0);
}
DECOMP_PORT(00134D88, 0)

static void decomp_00134DB0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_00134A70, 0x134DC0, self, 1));
}
DECOMP_PORT(00134DB0, 0)

static void decomp_00134DD0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_00134A70, 0x134DE0, self, 0));
}
DECOMP_PORT(00134DD0, 0)

static void decomp_00134DF0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t i = 0;
    int32_t v12 = (int32_t)0xFEEDFACEu;
    if (i32(self + 4) > 0) {
        int32_t v13 = 0;
        for (;;) {
            ++i;
            int32_t v15 = i32(self + 0xC) + v13;
            v13 += 0x1C;
            v12 = v12 + call_at(i32(i32(v15) + 0x5C), 0x134E44, v15) + 0x123B;
            if (i >= i32(self + 4)) break;
        }
    }
    return ret(v12);
}
DECOMP_PORT(00134DF0, 0)

static void decomp_00134E78(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (b >= i32(self + 8)) return ret(0);
    return ret(i32(self + 0xC) + b * 0x1C);
}
DECOMP_PORT(00134E78, 0)

static void decomp_00134EA0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v21;
    int32_t i = 0;
    if (i32(self + 4) > 0) {
        int32_t v13 = 0;
        for (;;) {
            if (call(f_003A72D8, 0x134EE4, i32(v13 + i32(self + 0xC) + 4), b) == 0) {
                v21 = 1;
                return ret(v21);
            }
            ++i;
            v13 += 0x1C;
            if (i >= i32(self + 4)) break;
        }
    }
    v21 = 0;
    return ret(v21);
}
DECOMP_PORT(00134EA0, 0)

static void decomp_00134F28(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v22;
    int32_t i = 0;
    if (i32(self + 4) > 0) {
        int32_t v13 = 0;
        for (;;) {
            if (call(f_003A72D8, 0x134F6C, i32(v13 + i32(self + 0xC) + 4), b) == 0) {
                v22 = i32(self + 0xC) + v13;
                return ret(v22);
            }
            ++i;
            v13 += 0x1C;
            if (i >= i32(self + 4)) break;
        }
    }
    call(f_00331DF0, 0x134FA4, 0x3F2030 /* "ValueTable "%s" not found in %d tables" */, b, i32(self + 4));
    v22 = 0;
    return ret(v22);
}
DECOMP_PORT(00134F28, 0)

static void decomp_00134FC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00135820, self, b);
}
DECOMP_PORT(00134FC8, 0)

static void decomp_00134FD0(void) {
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v17;
    int32_t v2 = i32(self + 0xC);
    int32_t v3 = 0xBABBA;
    int32_t v4 = 0;
    if (v2 > 0) {
        int32_t v5 = i32(self + 0x10);
        int32_t v6 = v4 * 8;
        for (;;) {
            int32_t v7 = v5 + v6;
            int32_t v8 = i32(v7);
            int32_t v10 = u8(v8);
            if (i8(v8) == 0) {
                v12 = v4 + 1;
                v17 = i32(v7 + 4);
            } else {
                int32_t v11 = i32(v7 + 4);
                v12 = v4 + 1;
                for (;;) {
                    ++v8;
                    int32_t v16 = v3 + (int8_t)v10;
                    v10 = u8(v8);
                    v3 = v16 + 0xBAF;
                    if (i8(v8) == 0) {
                        v17 = v11;
                        break;
                    }
                }
            }
            int32_t v20 = u8(v17);
            if (i8(v17) != 0) {
                for (;;) {
                    ++v17;
                    int32_t v26 = v3 + (int8_t)v20;
                    v20 = u8(v17);
                    v3 = v26 + 0xFABACAB;
                    if (i8(v17) == 0) break;
                }
            }
            v4 = v12;
            v6 = v4 * 8;
            if (v4 >= v2) break;
        }
    }
    return ret(v3);
}
DECOMP_PORT(00134FD0, 0)

static void decomp_00135090(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00135818, self, b);
}
DECOMP_PORT(00135090, 0)

static void decomp_00135098(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t b = arg(1);
    int32_t v10;
    int32_t v20;
    int32_t v5 = i32(self + 0xC);
    int32_t i = 0;
    if (v5 > 0) {
        int32_t v7 = i32(self + 0x10);
        int32_t v8 = i * 8;
        for (;;) {
            v10 = v8 + v7;
            ++i;
            if (i8(i32(v10)) == 0x40) {
                --b;
                if (b == -1) {
                    int32_t v15 = i32(self + 0x18);
                    v20 = call_at(i32(i32(v15) + 8), 0x135120, v15, i32(v10 + 4), i, v10, v7, self, v5);
                    return ret(v20);
                }
            }
            v8 = i * 8;
            if (i >= v5) break;
        }
    }
    int32_t v25 = i32(self + 0x14);
    v20 = 0;
    if (v25 != 0) v20 = call_at(i32(i32(v25) + 0x58), 0x135108, v25, b, i, kKeep, kKeep, self, v5);
    return ret(v20);
}
DECOMP_PORT(00135098, 0)

static void decomp_00135138(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v37;
    call(f_003A7068, 0x135160, frame.sp, 0x3F1EF8 /* "@%s" */, b);
    if (call_at(i32(i32(self) + 0xC), 0x135174, self, frame.sp) == 0) {
        v37 = 0;
    } else {
        int32_t v24 = i32(self);
        int32_t v29 = i32(i32(self + 0x18));
        int32_t v30 = call_at(i32(v24 + 0x14), 0x135194, self, frame.sp, v24);
        v37 = call_at(i32(v29 + 8), 0x1351A4, i32(self + 0x18), v30);
    }
    return ret(v37);
}
DECOMP_PORT(00135138, 0)

static void decomp_001351C8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v16 = call_at(i32(i32(b) + 0x14), 0x1351F8, b, c, c);
    if (call(f_001337F0, 0x135208, frame.sp, 0x30, v16) == 0) {
        call_at(i32(i32(b) + 0x34), 0x13522C, frame.sp + 0x30, b, 0x3F1ED8 /* "basis_x" */);
        int32_t v36 = i32(b);
        u64(frame.sp) = u64(frame.sp + 0x30);
        i32(frame.sp + 8) = i32(frame.sp + 0x38);
        call_at(i32(v36 + 0x34), 0x135260, frame.sp + 0x30, b, 0x3F1EE0 /* "basis_y" */);
        int32_t v48 = i32(b);
        u64(frame.sp + 0xC) = u64(frame.sp + 0x30);
        i32(frame.sp + 0x14) = i32(frame.sp + 0x38);
        call_at(i32(v48 + 0x34), 0x135294, frame.sp + 0x30, b, 0x3F1EE8 /* "basis_z" */);
        int32_t v60 = i32(b);
        u64(frame.sp + 0x18) = u64(frame.sp + 0x30);
        i32(frame.sp + 0x20) = i32(frame.sp + 0x38);
        call_at(i32(v60 + 0x34), 0x1352C8, frame.sp + 0x30, b, 0x3F1EF0 /* "origin" */);
        u64(frame.sp + 0x24) = u64(frame.sp + 0x30);
        i32(frame.sp + 0x2C) = i32(frame.sp + 0x38);
    }
    uint64_t v75 = u64(frame.sp + 8);
    uint64_t v76 = u64(frame.sp + 0x10);
    uint64_t v77 = u64(frame.sp + 0x18);
    u64(self) = u64(frame.sp);
    u64(self + 8) = v75;
    u64(self + 0x10) = v76;
    u64(self + 0x18) = v77;
    uint64_t v79 = u64(frame.sp + 0x28);
    u64(self + 0x20) = u64(frame.sp + 0x20);
    u64(self + 0x28) = v79;
    return ret(self);
}
DECOMP_PORT(001351C8, 0)

static void decomp_00135360(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v19 = call_at(i32(i32(b) + 0x14), 0x13539C, b, c, c);
    if (call(f_003A70E0, 0x1353B8, v19, 0x3F1E70 /* "%f, %f" */, frame.sp, frame.sp + 4) != 2) {
        int32_t v42 = call_at(i32(i32(b) + 8), 0x1353D8, b);
        call(f_00331DF0, 0x1353EC, 0x3F1EB0 /* "Bad vector value "%s" for "%s" in "%s"" */, v19, c, v42);
    }
    u64(self) = u64(frame.sp);
    return ret(self);
}
DECOMP_PORT(00135360, 0)

static void decomp_00135420(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v19 = call_at(i32(i32(b) + 0x14), 0x13545C, b, c, c);
    if (call(f_003A70E0, 0x13547C, v19, 0x3F1EA0 /* "%f, %f, %f" */, frame.sp, frame.sp + 4, frame.sp + 8) != 3) {
        int32_t v42 = call_at(i32(i32(b) + 8), 0x13549C, b);
        call(f_00331DF0, 0x1354B0, 0x3F1EB0 /* "Bad vector value "%s" for "%s" in "%s"" */, v19, c, v42);
    }
    int32_t v53 = i32(frame.sp + 8);
    u64(self) = u64(frame.sp);
    i32(self + 8) = v53;
    return ret(self);
}
DECOMP_PORT(00135420, 0)

static void decomp_001354F0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v17 = call_at(i32(i32(self) + 0x14), 0x135524, self, b, x0);
    int32_t v30 = call(f_003A70E0, 0x135540, v17, 0x3F1E70 /* "%f, %f" */, frame.sp, frame.sp + 4);
    if (v30 != 2) {
        int32_t v40 = call_at(i32(i32(self) + 8), 0x135560, self);
        v30 = call(f_00331DF0, 0x135574, 0x3F1E78 /* "Bad scale value "%s" for "%s" in "%s"" */, v17, b, v40);
    }
    Num r49 = f32(frame.sp);
    return ret_f(x0 * (f32(frame.sp + 4) - r49) + r49, v30);
}
DECOMP_PORT(001354F0, kDiffFloatRet)

static void decomp_001355A8(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v35;
    int32_t v29;
    int32_t v13 = c;
    int32_t i = 0;
    int32_t v18 = call_at(i32(i32(self) + 0x14), 0x1355E0, self, b, c);
    if (i8(v13) == 0) {
        v35 = i32(self);
    } else {
        int32_t v23 = v13;
        for (;;) {
            int32_t v28 = v13;
            if (call(f_003A72D8, 0x135600, v23, v18) == 0) {
                v29 = i;
                return ret(v29);
            }
            ++i;
            v13 = v13 + call(f_003A78A0, 0x135618, v28) + 1;
            v23 = v13;
            if (i8(v13) == 0) {
                v35 = i32(self);
                break;
            }
        }
    }
    int32_t v41 = call_at(i32(v35 + 8), 0x135644, self);
    call(f_00331DF0, 0x135658, 0x3F1E40 /* "Can't find enum value "%s" for "%s" in "%s"" */, v18, b, v41);
    v29 = -1;
    return ret(v29);
}
DECOMP_PORT(001355A8, 0)

static void decomp_00135680(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7 = call_at(i32(i32(self) + 0x14), 0x135698, self);
    return ret(call(f_003A72D8, 0x1356A8, v7, 0x3F1E38 /* "yes" */) == 0);
}
DECOMP_PORT(00135680, 0)

static void decomp_001356B8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    Num r17;
    int32_t v15;
    int32_t v7 = call_at(i32(i32(self) + 0x14), 0x1356D0, self);
    uint64_t v11 = call_wide(f_003A4D58, 0x1356D8, v7);
    call(f_003A30D0, 0x1356E0, v11);
    v15 = result();
    r17 = result_f();
    return ret_f(r17, v15);
}
DECOMP_PORT(001356B8, kDiffFloatRet)

static void decomp_001356F0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v7 = call_at(i32(i32(self) + 0x14), 0x135708, self);
    return ret(call(f_003A4D78, 0x135710, v7));
}
DECOMP_PORT(001356F0, 0)

static void decomp_00135720(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v30;
    int32_t v11 = call(f_00135C80, 0x135744, self, b);
    if (v11 != 0) {
        v30 = i32(v11 + 4);
    } else {
        int32_t v21 = call_at(i32(i32(self) + 8), 0x135768, self);
        call(f_00331DF0, 0x135778, 0x3F1E08 /* "ValueTable: Can't find entry "%s" in "%s"" */, b, v21);
        v30 = i32(v11 + 4);
    }
    return ret(v30);
}
DECOMP_PORT(00135720, 0)

static void decomp_00135798(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    if (b < 0 || b >= i32(self + 0xC)) return ret(0);
    int32_t v8 = b * 8 + i32(self + 0x10);
    int32_t v10 = i32(v8 + 4);
    i32(c) = i32(v8);
    i32(d) = v10;
    return ret(1);
}
DECOMP_PORT(00135798, 0)

static void decomp_001357E0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return ret(call(f_00135C80, 0x1357F0, self, b) != 0);
}
DECOMP_PORT(001357E0, 0)

static void decomp_00135800(void) {
    const int32_t self = arg(0);
    int32_t v1 = i32(self + 4);
    return ret(i8(v1) == 0x24 ? v1 + 6 : v1);
}
DECOMP_PORT(00135800, 0)

static void decomp_00135818(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00135848, self, b);
}
DECOMP_PORT(00135818, 0)

static void decomp_00135820(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F2218;
    if ((b & 1) == 0) return ret(0x3F2218);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00135820, 0)

static void decomp_00135848(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x3F2238;
    if ((b & 1) == 0) return ret(0x3F2238);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00135848, 0)

static void decomp_00135870(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v36;
    uint64_t v14 = u64(d + 8);
    uint64_t v15 = u64(d + 0x10);
    uint64_t v16 = u64(d + 0x18);
    u64(frame.sp) = u64(d);
    u64(frame.sp + 8) = v14;
    u64(frame.sp + 0x10) = v15;
    u64(frame.sp + 0x18) = v16;
    uint64_t v18 = u64(d + 0x28);
    u64(frame.sp + 0x20) = u64(d + 0x20);
    u64(frame.sp + 0x28) = v18;
    if (call_at(i32(i32(b) + 0xC), 0x135904, b, c, c, d, v16) == 0) {
        uint64_t v38 = u64(frame.sp + 8);
        uint64_t v39 = u64(frame.sp + 0x10);
        uint64_t v40 = u64(frame.sp + 0x18);
        u64(self) = u64(frame.sp);
        u64(self + 8) = v38;
        u64(self + 0x10) = v39;
        u64(self + 0x18) = v40;
        uint64_t v42 = u64(frame.sp + 0x28);
        u64(self + 0x20) = u64(frame.sp + 0x20);
        u64(self + 0x28) = v42;
        v36 = self;
    } else {
        call_at(i32(i32(b) + 0x44), 0x135920, self, b, c);
        v36 = self;
    }
    return ret(v36);
}
DECOMP_PORT(00135870, 0)

static void decomp_001359A8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v32;
    if (call_at(i32(i32(b) + 0xC), 0x1359E4, b, c, c, d) == 0) {
        u64(self) = u64(d);
        v32 = self;
    } else {
        call_at(i32(i32(b) + 0x3C), 0x135A00, self, b, c);
        v32 = self;
    }
    return ret(v32);
}
DECOMP_PORT(001359A8, 0)

static void decomp_00135A38(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v32;
    int32_t v14 = i32(d + 8);
    u64(frame.sp) = u64(d);
    i32(frame.sp + 8) = v14;
    if (call_at(i32(i32(b) + 0xC), 0x135A84, b, c, c, d) == 0) {
        int32_t v34 = i32(frame.sp + 8);
        u64(self) = u64(frame.sp);
        i32(self + 8) = v34;
        v32 = self;
    } else {
        call_at(i32(i32(b) + 0x34), 0x135AA0, self, b, c);
        v32 = self;
    }
    return ret(v32);
}
DECOMP_PORT(00135A38, 0)

static void decomp_00135AE0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v23;
    if (call_at(i32(i32(self) + 0xC), 0x135B0C, self, b, c) == 0) {
        v23 = c;
    } else {
        v23 = call_at(i32(i32(self) + 0x2C), 0x135B24, self, b);
    }
    return ret(v23);
}
DECOMP_PORT(00135AE0, 0)

static void decomp_00135B48(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    Num r24;
    int32_t v15 = call_at(i32(i32(self) + 0xC), 0x135B74, self, b, x0);
    if (v15 == 0) {
        r24 = x0;
    } else {
        call_at(i32(i32(self) + 0x24), 0x135B8C, self, b);
        v15 = result();
        r24 = result_f();
    }
    return ret_f(r24, v15);
}
DECOMP_PORT(00135B48, kDiffFloatRet)

static void decomp_00135BB0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v23;
    if (call_at(i32(i32(self) + 0xC), 0x135BDC, self, b, c) == 0) {
        v23 = c;
    } else {
        v23 = call_at(i32(i32(self) + 0x1C), 0x135BF4, self, b);
    }
    return ret(v23);
}
DECOMP_PORT(00135BB0, 0)

static void decomp_00135C18(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v23;
    if (call_at(i32(i32(self) + 0xC), 0x135C44, self, b, c) == 0) {
        v23 = c;
    } else {
        v23 = call_at(i32(i32(self) + 0x14), 0x135C5C, self, b);
    }
    return ret(v23);
}
DECOMP_PORT(00135C18, 0)

static void decomp_00135C80(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v22;
    int32_t v15 = 0;
    call(f_003A5FD0, 0x135CB8, frame.sp, 0, 8);
    int32_t i = 0;
    i32(frame.sp) = b;
    for (;;) {
        v22 = i * 8;
        if (i >= i32(self + 0xC)) break;
        if (call(f_003A72D8, 0x135CE4, b, i32(v22 + i32(self + 0x10))) == 0) {
            v15 = i32(self + 0x10) + v22;
            break;
        }
        ++i;
    }
    int32_t v31 = v15;
    if (v15 == 0) {
        int32_t v32 = i32(self + 0x14);
        if (v32 != 0) v31 = call(f_00135C80, 0x135D10, v32, b);
    }
    return ret(v31);
}
DECOMP_PORT(00135C80, 0)

static void decomp_00135D38(void) {
    return ret(0);
}
DECOMP_PORT(00135D38, 0)

static void decomp_00135D40(void) {
    return ret(0);
}
DECOMP_PORT(00135D40, 0)

static void decomp_00135D48(void) {
    Frame frame(0x180);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v16;
    int32_t v14 = b;
    for (;;) {
        v16 = i32(v14);
        if (v16 == 0) break;
        int32_t v20 = call(f_00330390, 0x135E28, i32(self + 4), frame.sp + 0x104, 4);
        v16 = i32(frame.sp + 0x104);
        if (v20 != 1) break;
        int32_t v28 = v16 ^ i32(v14 + 4);
        v16 = call(f_00330390, 0x135E50, i32(self + 4), i32(v14), v16) ^ 1;
        if (v16 != 0) break;
        int32_t v34 = i32(self + 4);
        v16 = call(f_00330390, 0x135D8C, v34, frame.sp + 0x100, 4) ^ 1;
        int32_t v40 = i32(frame.sp + 0x100);
        if (v16 != 0) break;
        if ((uint32_t)v40 >= (uint32_t)0xFF) {
            call(f_00331DF0, 0x135DF0, 0x3F2300 /* "StateLoader::Eat: Saved dataname is too long! (%d)" */, v40, v40);
        } else {
            v16 = call(f_00330390, 0x135DB0, i32(self + 4), frame.sp, v40) ^ 1;
            if (v16 != 0) break;
            if (call(f_003A72D8, 0x135DC8, frame.sp, i32(v14 + 8)) != 0) call(f_00331DF0, 0x135DE0, 0x3F22C8 /* "StateLoader::Eat: Saved data as %s, loading as %s" */, frame.sp, i32(v14 + 8));
        }
        int32_t v64 = i32(frame.sp + 0x104);
        if (v28 != 0) call(f_00331DF0, 0x135E0C, 0x3F2338 /* "StateLoader::Eat: Saved data as (%s/%d), loading as (%s/%d)" */, frame.sp, v64, i32(v14 + 8), i32(v14 + 4));
        v14 += 0xC;
    }
    return ret(v16);
}
DECOMP_PORT(00135D48, 0)

static void decomp_00135E80(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x135E94, 0x446988));
}
DECOMP_PORT(00135E80, 0)

static void decomp_00135EA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 4) = b;
    i32(self) = 0x3F2378;
    return ret(self);
}
DECOMP_PORT(00135EA0, kDiffNoResult)

static void decomp_00135EB8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2;
    int32_t v36;
    int32_t length;
    int32_t v9;
    int32_t v10;
    int32_t v11;
    int32_t v31;
    v2 = 0;
    v9 = b;
    for (;;) {
        v10 = i32(v9);
        v11 = v9 + 4;
        if (v10 == 0) break;
        if (call(f_00330268, 0x135F0C, i32(self + 4), v11, 4) != 1 || call(f_00330268, 0x135F28, i32(self + 4), i32(v9), i32(v9 + 4)) != 1) goto L135F6C;
        length = call(f_003A78A0, 0x135F3C, i32(v9 + 8));
        v31 = i32(self + 4);
        i32(frame.sp) = length + 1;
        v10 = call(f_00330268, 0x135F54, v31, frame.sp, 4);
        v2 = v10 ^ 1;
        if (v2 != 0) break;
        v36 = i32(self + 4);
        v2 = call(f_00330268, 0x135EE4, v36, i32(v9 + 8), i32(frame.sp)) ^ 1;
        if (v2 != 0) goto L135F6C;
        v9 += 0xC;
    }
    if (v2 == 0) return ret(v10);
L135F6C:
    v10 = call(f_00331DF0, 0x135F78, 0x3F22A0 /* "StateSaver:Eat: Can't write for elem %s" */, i32(v9 + 8));
    return ret(v10);
}
DECOMP_PORT(00135EB8, 0)

static void decomp_00135F90(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self + 4) = b;
    i32(self) = 0x3F2388;
    return ret(self);
}
DECOMP_PORT(00135F90, kDiffNoResult)

static void decomp_00135FA8(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x135FBC, 0x446990));
}
DECOMP_PORT(00135FA8, 0)

static void decomp_00135FC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v17;
    int32_t v1 = b;
    int32_t v4 = self;
    if (v1 < 4) {
        v17 = i32(0x3F2798);
    } else {
        int32_t v5 = u8(v4);
        v1 -= 4;
        int32_t v7 = u8(v4 + 1);
        int32_t v10 = u8(v4 + 2);
        int32_t v14 = u8(v4 + 3);
        v4 += 4;
        v17 = ~(v14 | ((v5 << 0x18) | (v7 << 0x10) | (v10 * 0x100)));
    }
    int32_t i = 0;
    if (v1 > 0) {
        for (;;) {
            int32_t v24 = u8(v4);
            ++i;
            ++v4;
            v17 = ((v17 * 0x100) | v24) ^ i32((int32_t)((uint32_t)v17 >> 0x18) * 4 + 0x3F2598);
            if (i >= v1) break;
        }
    }
    return ret(~v17);
}
DECOMP_PORT(00135FC8, 0)

static void decomp_00136070(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = self;
    int32_t v5 = 0;
    int32_t v6 = b - 1;
    if (b > 0) {
        for (;;) {
            int32_t v8 = u8(v3);
            int32_t v13 = v6;
            ++v3;
            --v6;
            v5 = (u16((v8 ^ (int32_t)((uint32_t)v5 >> 8)) * 2 + 0x3F2398) ^ (v5 * 0x100)) & 0xFFFF;
            if (v13 <= 0) break;
        }
    }
    return ret(v5);
}
DECOMP_PORT(00136070, 0)

static void decomp_001360D0(void) {
    Frame frame(0x40);
    i32(0x3CD0D4) = call(f_00335CF0, 0x1360F8);
    int32_t v16 = call(f_00331BF0, 0x13610C);
    call(f_003A778C, 0x136118, 0x4469A0, v16);
    call(f_003A738C, 0x136128, 0x4469A0, 0x3F29C0 /* "options.cfg" */);
    int32_t v33 = call(f_0012E870, 0x136138, 0x6D68, 0x3F29D0 /* "OptionsFile" */);
    i32(v33 + 4) = 0;
    i32(0x446C68) = 0;
    i32(0x446AA0) = v33;
    i32(0x446CAC) = 0;
    i32(0x446C74) = 0;
    i32(0x446CA4) = 0;
    i32(0x446C9C) = 0;
    i32(0x446C94) = 0;
    i32(0x446C8C) = 0;
    i32(0x446C84) = 0;
    i32(0x446C7C) = 0;
    int32_t v42 = call(f_00136618, 0x136180, i32(0x3CD0D8), 0, 0x13);
    int32_t v45 = i32(0x446AA0);
    if (v42 == 0) {
        call(f_00331DF0, 0x136198, 0x3F29E0 /* "Can't load %s" */, i32(0x3CD0D8), v45);
        v45 = i32(0x446AA0);
    }
    return tail(frame, f_00338398, 0x4F505473, 5, v45, 0x6D68, 0x136F18);
}
DECOMP_PORT(001360D0, kDiffNoResult)

static void decomp_001361D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = call(f_00136618, 0x1361EC, self, 1, 0x13);
    if (v8 != 0) return ret(v8);
    return tail(frame, f_00331DF0, 0x3F29F0 /* "Couldn't load %s" */, self);
}
DECOMP_PORT(001361D0, 0)

static void decomp_00136218(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v11 = call(f_00136618, 0x136240, i32(0x3CD0D8), 0, self);
    if (v11 != 0) return ret(v11);
    int32_t v18 = call(f_00137198, 0x136258, self);
    return tail(frame, f_00331DF0, 0x3F2A08 /* "OptionsDefault: can't load %s" */, v18);
}
DECOMP_PORT(00136218, kDiffNoResult)

static void decomp_00136288(void) {
    Frame frame(0x40);
    int32_t v22;
    int32_t v28;
    int32_t v34;
    int32_t v40;
    int32_t v46;
    int32_t v52;
    int32_t v9 = i32(0x446C74);
    if (v9 != 0) call(f_00331DF0, 0x1362C0, 0x3F2A28 /* "opt: callback %s (%x) was never removed" */, i32(0x446C70), v9);
    int32_t v16 = i32(0x446C7C);
    if (v16 == 0) {
        v22 = i32(0x446C84);
    } else {
        call(f_00331DF0, 0x1362D8, 0x3F2A28 /* "opt: callback %s (%x) was never removed" */, i32(0x446C78), v16);
        v22 = i32(0x446C84);
    }
    if (v22 == 0) {
        v28 = i32(0x446C8C);
    } else {
        call(f_00331DF0, 0x1362F0, 0x3F2A28 /* "opt: callback %s (%x) was never removed" */, i32(0x446C80), v22);
        v28 = i32(0x446C8C);
    }
    if (v28 == 0) {
        v34 = i32(0x446C94);
    } else {
        call(f_00331DF0, 0x136308, 0x3F2A28 /* "opt: callback %s (%x) was never removed" */, i32(0x446C88), v28);
        v34 = i32(0x446C94);
    }
    if (v34 == 0) {
        v40 = i32(0x446C9C);
    } else {
        call(f_00331DF0, 0x136320, 0x3F2A28 /* "opt: callback %s (%x) was never removed" */, i32(0x446C90), v34);
        v40 = i32(0x446C9C);
    }
    if (v40 == 0) {
        v46 = i32(0x446CA4);
    } else {
        call(f_00331DF0, 0x136338, 0x3F2A28 /* "opt: callback %s (%x) was never removed" */, i32(0x446C98), v40);
        v46 = i32(0x446CA4);
    }
    if (v46 == 0) {
        v52 = i32(0x446CAC);
    } else {
        call(f_00331DF0, 0x136350, 0x3F2A28 /* "opt: callback %s (%x) was never removed" */, i32(0x446CA0), v46);
        v52 = i32(0x446CAC);
    }
    if (v52 != 0) call(f_00331DF0, 0x136368, 0x3F2A28 /* "opt: callback %s (%x) was never removed" */, i32(0x446CA8), v52);
    call(f_0012DC30, 0x136370, i32(0x446AA0));
    i32(0x446AA0) = 0;
    return tail(frame, f_00335CD8);
}
DECOMP_PORT(00136288, kDiffNoResult)

static void decomp_001363A0(void) {
    int32_t v2 = i32(0x446AA0);
    return tail(f_003A6130, v2 + 8, i32(v2 + 4), 0x38, 0x137270);
}
DECOMP_PORT(001363A0, 0)

static void decomp_001363C0(void) {
    Frame frame(0x10);
    int32_t self = arg(0);
    int32_t v4;
    int32_t v39;
    int32_t v10;
    int32_t v15;
    int32_t v18;
    int32_t v21;
    int32_t v24;
    int32_t v29;
    v4 = i8(self);
    if (v4 != 0) {
        if ((u8(v4 + 0x431DB1) & 8) == 0) {
            v15 = i8(self);
            goto L136418;
        }
        ++self;
        for (;;) {
            v10 = i8(self);
            if (v10 == 0) break;
            if ((u8(v10 + 0x431DB1) & 8) == 0) {
                v15 = i8(self);
                goto L136418;
            }
            ++self;
        }
    }
    v15 = i8(self);
L136418:
    v18 = u8(v15 + 0x431DB1);
    if ((v18 & 4) == 0 && v15 != 0x2D) {
        v21 = self;
        if (v15 != 0) {
            if ((v18 & 8) == 0) {
                v29 = i8(v21);
                goto L136488;
            }
            ++v21;
            for (;;) {
                v24 = i8(v21);
                if (v24 == 0 || (u8(v24 + 0x431DB1) & 8) == 0) break;
                ++v21;
            }
        }
        v29 = i8(v21);
L136488:
        if ((u8(v29 + 0x431DB1) & 4) == 0) {
            v39 = call(f_003A72D8, 0x1364BC, v21, 0x3F2A60 /* "yes" */) == 0;
        } else {
            v39 = call(f_003A4D78, 0x1364A8, v21) != 0;
        }
    } else {
        v39 = call(f_003A4D78, 0x136440, self);
    }
    return ret(v39);
}
DECOMP_PORT(001363C0, 0)

static void decomp_001364D0(void) {
    Frame frame(0x10);
    int32_t self = arg(0);
    int32_t v4;
    int32_t v41;
    int32_t v10;
    int32_t v15;
    Num r49;
    int32_t v18;
    Num r51;
    uint64_t v52;
    int32_t v23;
    int32_t v26;
    int32_t v31;
    v4 = i8(self);
    if (v4 != 0) {
        if ((u8(v4 + 0x431DB1) & 8) == 0) {
            v15 = i8(self);
            goto L136528;
        }
        ++self;
        for (;;) {
            v10 = i8(self);
            if (v10 == 0) break;
            if ((u8(v10 + 0x431DB1) & 8) == 0) {
                v15 = i8(self);
                goto L136528;
            }
            ++self;
        }
    }
    v15 = i8(self);
L136528:
    v18 = u8(v15 + 0x431DB1);
    if ((v18 & 4) == 0 && v15 != 0x2E && v15 != 0x2D) {
        v23 = self;
        if (v15 != 0) {
            if ((v18 & 8) == 0) {
                v31 = i8(v23);
                goto L1365A8;
            }
            ++v23;
            for (;;) {
                v26 = i8(v23);
                if (v26 == 0 || (u8(v26 + 0x431DB1) & 8) == 0) break;
                ++v23;
            }
        }
        v31 = i8(v23);
L1365A8:
        if ((u8(v31 + 0x431DB1) & 4) == 0) {
            v41 = call(f_003A72D8, 0x1365DC, v23, 0x3F2A60 /* "yes" */) == 0;
        } else {
            v41 = call(f_003A4D78, 0x1365C8, v23) != 0;
        }
        if (v41 < 0) {
            r51 = to_float(v41);
            r49 = r51 + r51;
        } else {
            r49 = to_float(v41);
        }
    } else {
        v52 = call_wide(f_003A4D58, 0x136558, self);
        call(f_003A30D0, 0x136560, v52);
        v41 = result();
        r49 = result_f();
    }
    return ret_f(r49, v41);
}
DECOMP_PORT(001364D0, kDiffFloatRet | kDiffNoResult)

static void decomp_00136618(void) {
    Frame frame(0x220);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v260;
    int32_t v275;
    int32_t v23;
    int32_t v29;
    int32_t v31;
    int32_t v34;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v41;
    int32_t v53;
    int32_t v54;
    int32_t v59;
    int32_t v60;
    int32_t v61;
    int32_t v62;
    int32_t v63;
    int32_t v69;
    int32_t v75;
    int32_t v77;
    int32_t v78;
    int32_t v80;
    uint64_t v83;
    uint64_t v84;
    uint64_t v85;
    int32_t v92;
    int32_t v93;
    int32_t v95;
    uint64_t v103;
    uint64_t v104;
    uint64_t v105;
    int32_t v112;
    int32_t v113;
    int32_t v114;
    int32_t v116;
    int32_t v117;
    uint64_t v119;
    uint64_t v120;
    uint64_t v121;
    int32_t v122;
    uint64_t v124;
    uint64_t v125;
    uint64_t v126;
    int32_t v133;
    int32_t v157;
    int32_t v160;
    int32_t v167;
    int32_t v189;
    int32_t v192;
    Num r196;
    int32_t v197;
    int32_t v198;
    int32_t v199;
    int32_t v208;
    int32_t v223;
    int32_t v228;
    int32_t v230;
    int32_t v234;
    int32_t v236;
    uint64_t v237;
    uint64_t v238;
    uint64_t v239;
    uint64_t v242;
    uint64_t v243;
    int32_t v255;
    i32(frame.sp + 0x164) = b;
    i32(frame.sp + 0x154) = 0;
    i32(frame.sp + 0x168) = 0;
    v23 = call(f_00132638, 0x136674, self, 0x424F5054, frame.sp + 0x150, frame.sp + 0x154, 0, 0);
    if (v23 == 0) {
        call(f_00331E48, 0x136D30, 0x3F2CC0 /* "Couldn't open options file: %s" */, self);
        v275 = i32(frame.sp + 0x168);
    } else {
        i32(frame.sp + 0x158) = v23;
        v29 = 0;
        i32(frame.sp + 0x16C) = 0;
        i32(frame.sp + 0x168) = 1;
        i32(frame.sp + 0x174) = frame.sp + 0x158;
        i32(frame.sp + 0x170) = frame.sp;
        v31 = i32(frame.sp + 0x158);
        for (;;) {
            v34 = v31;
            v36 = v34 + (i32(frame.sp + 0x154) - (v31 - v23));
            v37 = (uint32_t)v34 < (uint32_t)v36;
            v38 = frame.sp;
            if (v37 != 0) {
                v41 = 0x431DB1;
                if ((u8(i8(v34) + 0x431DB1) & 8) != 0) {
                    v41 = 0x431DB1;
                    ++v34;
                    for (;;) {
                        v37 = (uint32_t)v34 < (uint32_t)v36;
                        if (v37 == 0) {
                            i8(v38) = 0;
                            goto L13677C;
                        }
                        if ((u8(i8(v34) + v41) & 8) == 0) break;
                        ++v34;
                    }
                }
                if (v37 != 0 && (uint32_t)v38 < (uint32_t)(frame.sp + 0xFF)) {
                    v53 = i8(v34);
                    v54 = u8(v34);
                    if (v53 != 0xD) {
                        if (v53 == 0xA) {
                            i8(v38) = 0;
                            goto L13677C;
                        }
                        v41 = 0xD;
                        i8(v38) = v54;
                        for (;;) {
                            ++v34;
                            ++v38;
                            if ((uint32_t)v34 >= (uint32_t)v36) break;
                            if ((uint32_t)v38 >= (uint32_t)(frame.sp + 0xFF)) {
                                i8(v38) = 0;
                                goto L13677C;
                            }
                            v59 = i8(v34);
                            v60 = u8(v34);
                            if (v59 == v41 || v59 == 0xA) break;
                            i8(v38) = v60;
                        }
                    }
                }
            }
            i8(v38) = 0;
L13677C:
            v61 = i32(frame.sp + 0x174);
            i32(v61) = v34;
            v62 = i32(frame.sp + 0x170);
            v63 = i8(frame.sp);
            if (v38 != v62) {
                if (v63 == 0x5B) {
                    v69 = call(f_003A74B8, 0x1367A8, frame.sp, 0x5D);
                    if (v69 != 0) {
                        i8(v69) = 0;
                        v75 = 0;
                        v77 = frame.sp + 0x100;
                        v78 = frame.sp + 0x100;
                        v80 = 0x3F2BF8;
L13683C:
                        for (;;) {
                            v83 = u64(v80 + 8);
                            v84 = u64(v80 + 0x10);
                            v85 = u64(v80 + 0x18);
                            u64(v78) = u64(v80);
                            u64(v78 + 8) = v83;
                            u64(v78 + 0x10) = v84;
                            u64(v78 + 0x18) = v85;
                            v80 += 0x20;
                            v78 += 0x20;
                            if (v80 == 0x3F2C38) {
                                u64(v78) = u64(v80);
                                v92 = v77 + 4;
                                if (call(f_003A72D8, 0x13688C, frame.sp + 1, i32(v77)) != 0) {
                                    ++v75;
                                    v93 = frame.sp + 0x100;
                                    v95 = 0x3F2BF8;
                                    for (;;) {
                                        v103 = u64(v95 + 8);
                                        v104 = u64(v95 + 0x10);
                                        v105 = u64(v95 + 0x18);
                                        u64(v93) = u64(v95);
                                        u64(v93 + 8) = v103;
                                        u64(v93 + 0x10) = v104;
                                        u64(v93 + 0x18) = v105;
                                        v95 += 0x20;
                                        v93 += 0x20;
                                        if (v95 == 0x3F2C38) {
                                            u64(v93) = u64(v95);
                                            v112 = 0x3F2BF8;
                                            if (call(f_003A72D8, 0x13695C, frame.sp + 1, i32(v92)) == 0) break;
                                            v113 = v77 + 8;
                                            v114 = v75 + 1;
                                            v116 = frame.sp + 0x100;
                                            if ((v112 & 7) == 0) {
                                                v122 = v112 + 0x40;
                                                for (;;) {
                                                    v124 = u64(v112 + 8);
                                                    v125 = u64(v112 + 0x10);
                                                    v126 = u64(v112 + 0x18);
                                                    u64(v116) = u64(v112);
                                                    u64(v116 + 8) = v124;
                                                    u64(v116 + 0x10) = v125;
                                                    u64(v116 + 0x18) = v126;
                                                    v112 += 0x20;
                                                    v116 += 0x20;
                                                    if (v112 == v122) break;
                                                }
                                            } else {
                                                v117 = v112 + 0x40;
                                                for (;;) {
                                                    v119 = u64(v112 + 8);
                                                    v120 = u64(v112 + 0x10);
                                                    v121 = u64(v112 + 0x18);
                                                    u64(v116) = u64(v112);
                                                    u64(v116 + 8) = v119;
                                                    u64(v116 + 0x10) = v120;
                                                    u64(v116 + 0x18) = v121;
                                                    v112 += 0x20;
                                                    v116 += 0x20;
                                                    if (v112 == v117) break;
                                                }
                                            }
                                            u64(v116) = u64(v112);
                                            v133 = v114;
                                            if (call(f_003A72D8, 0x136A2C, frame.sp + 1, i32(v113)) == 0) goto L136A58;
                                            v75 = v114 + 1;
                                            v77 += 0xC;
                                            if (v75 >= 0x12) {
                                                call(f_00331E48, 0x136A54, 0x3F2C40 /* "Can't get section for %s" */, frame.sp + 1);
                                                goto L136A74;
                                            }
                                            v78 = frame.sp + 0x100;
                                            v80 = 0x3F2BF8;
                                            goto L13683C;
                                        }
                                    }
                                }
                                v133 = v75;
L136A58:
                                if (v133 == 0x13) break;
                                v29 = v133;
                                goto L136D04;
                            }
                        }
                    }
L136A74:
                    call(f_00331E48, 0x136A80, 0x3F2C60 /* "opt: bad section on line d" */, i32(frame.sp + 0x158));
                    v157 = i32(frame.sp + 0x168);
                    goto L136D08;
                }
                v157 = i32(frame.sp + 0x168);
                if (v63 == 0x3B || v63 == 0) goto L136D08;
                v160 = i32(frame.sp + 0x16C);
                if (v63 == 0x23) goto L136D08;
                if (v160 == 0) {
                    v255 = call(f_003A70E0, 0x136CC4, frame.sp, 0x3F2C98 /* "version %d" */, frame.sp + 0x160, v36, v41, v61, v62);
                    v260 = i32(frame.sp + 0x164);
                    if (v255 == 1) {
                        v260 = i32(frame.sp + 0x164);
                        if (i32(frame.sp + 0x160) == 2) goto L136CE8;
                    }
                    if (v260 == 0) {
                        i32(frame.sp + 0x168) = 0;
                        call(f_00331E48, 0x136D04, 0x3F2CA8 /* "%s: Wrong version" */, self);
                        goto L136D04;
                    }
L136CE8:
                    i32(frame.sp + 0x16C) = 1;
                } else {
                    if (i32(i32(0x446AA0) + 4) >= 0x1F4) goto L136D08;
                    v167 = call(f_003A74B8, 0x136AC4, frame.sp, 0x20);
                    if (v167 != 0 && i8(v167) != 0) {
                        i8(v167) = 0;
                        if (c != 0x13) {
                            v157 = i32(frame.sp + 0x168);
                            if (c != v29) goto L136D08;
                        }
                        call(f_00136D68, 0x136AFC, frame.sp + 0x15C, v29, frame.sp);
                        call(f_003A778C, 0x136B0C, i32(frame.sp + 0x15C) + 0x14, v167 + 1);
                        v189 = call(f_001363C0, 0x136B18, i32(frame.sp + 0x15C) + 0x14);
                        v192 = i32(frame.sp + 0x15C);
                        i32(v192 + 0xC) = v189;
                        r196 = call_f(f_001364D0, 0x136B28, v192 + 0x14);
                        v197 = i32(frame.sp + 0x15C);
                        v198 = i8(v197 + 0x14);
                        v199 = v197 + 0x14;
                        f32(v197 + 0x10) = r196;
                        if (v198 != 0 && (u8(v198 + 0x431DB1) & 8) != 0) {
                            ++v199;
                            for (;;) {
                                v208 = i8(v199);
                                if (v208 == 0 || (u8(v208 + 0x431DB1) & 8) == 0) break;
                                ++v199;
                            }
                        }
                        if ((u8(i8(v199) + 0x431DB1) & 4) == 0) {
                            v223 = call(f_003A72D8, 0x136BB4, v199, 0x3F2A60 /* "yes" */) == 0;
                        } else {
                            v223 = call(f_003A4D78, 0x136BA4, v199) != 0;
                        }
                        v228 = i32(frame.sp + 0x15C);
                        i32(v228 + 8) = v223;
                        i32(v228) = 0;
                    } else {
                        v230 = 0x3F2BF8;
                        v234 = frame.sp + 0x100;
                        v236 = v29 * 4;
                        for (;;) {
                            v237 = u64(v230);
                            v238 = u64(v230 + 8);
                            v239 = u64(v230 + 0x10);
                            v242 = u64(v230 + 0x18);
                            u64(v234) = v237;
                            u64(v234 + 8) = v238;
                            u64(v234 + 0x10) = v239;
                            u64(v234 + 0x18) = v242;
                            v230 += 0x20;
                            v234 += 0x20;
                            if (v230 == 0x3F2C38) {
                                v243 = u64(v230);
                                u64(v234) = v243;
                                call(f_00331E48, 0x136CA8, 0x3F2C80 /* "Item %s:%s has no value" */, i32(frame.sp + v236 + 0x100), frame.sp, v243, frame.sp + 0x100, v237, v238, v239);
                                v157 = i32(frame.sp + 0x168);
                                goto L136D08;
                            }
                        }
                    }
                }
L136D04:
                v157 = i32(frame.sp + 0x168);
L136D08:
                v31 = i32(frame.sp + 0x158);
                if (v157 != 0) continue;
            }
            call(f_00132548, 0x136D18, v23);
            v275 = i32(frame.sp + 0x168);
            break;
        }
    }
    return ret(v275);
}
DECOMP_PORT(00136618, 0)

static void decomp_00136D68(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v49;
    int32_t i = 0;
    call(f_00335CE8, 0x136DC0);
    int32_t v30 = 8;
    if (i32(i32(0x446AA0) + 4) > 0) {
        int32_t v31 = 0;
        for (;;) {
            int32_t v32 = i32(0x446AA0);
            if (b == i32(v32 + v31 + 0xC) && call(f_003A79D8, 0x136E00, c, v32 + v30 + 0x24, 0x13) == 0) {
                call(f_00335CE0, 0x136EB8);
                v49 = 1;
                i32(self) = i32(0x446AA0) + v30;
                return ret(v49);
            }
            ++i;
            v30 += 0x38;
            v31 += 0x38;
            if (i >= i32(i32(0x446AA0) + 4)) break;
        }
    }
    int32_t v54 = i32(0x446AA0);
    int32_t v55 = i32(v54 + 4);
    if (v55 >= 0x1F4) {
        i32(self) = v54 + 8;
    } else {
        i32(v54 + 4) = v55 + 1;
        int32_t v66 = v54 + v55 * 0x38 + 8;
        i32(v66 + 4) = b;
        call(f_003A7C70, 0x136E68, v66 + 0x24, c, 0x14);
        i8(v66 + 0x37) = 0;
        if ((uint32_t)call(f_003A78A0, 0x136E74, c) < (uint32_t)0x14) {
            i8(v66 + 0x14) = 0;
        } else {
            call(f_00331E48, 0x136E94, 0x3F2CE0 /* "OPTIONS WARNING: truncating option name "%s" to "%s"" */, c, v66 + 0x24);
            i8(v66 + 0x14) = 0;
        }
        i32(self) = v66;
        i32(v66 + 8) = 0;
        i32(v66 + 0xC) = 0;
        i32(v66 + 0x10) = 0;
    }
    call(f_00335CE0, 0x136EE4);
    v49 = 0;
    return ret(v49);
}
DECOMP_PORT(00136D68, 0)

static void decomp_00136F18(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v29;
    int32_t v55;
    int32_t v64;
    int32_t v69;
    int32_t v74;
    int32_t v79;
    int32_t v84;
    int32_t v89;
    int32_t v94;
    if (self == 1) {
        int32_t v16 = 0;
        if (i32(0x446C68) > 0) {
            for (;;) {
                int32_t v23 = v16 * 0x38;
                int32_t i = 0;
                if (i32(i32(0x446AA0) + 4) <= 0) {
                    v29 = v16 + 1;
                    v55 = i32(0x446C68);
                } else {
                    v29 = v16 + 1;
                    for (;;) {
                        int32_t v37 = i32(0x446AA0) + i * 0x38 + 8;
                        if (i32(v23 + 0x446AAC) == i32(v37 + 4) && call(f_003A72D8, 0x136FBC, v23 + 0x446ACC, v37 + 0x24) == 0) {
                            uint64_t v45 = u64(v23 + 0x446AB0);
                            uint64_t v46 = u64(v23 + 0x446AB8);
                            uint64_t v47 = u64(v23 + 0x446AC0);
                            u64(v37) = u64(v23 + 0x446AA8);
                            u64(v37 + 8) = v45;
                            u64(v37 + 0x10) = v46;
                            u64(v37 + 0x18) = v47;
                            uint64_t v49 = u64(v23 + 0x446AD0);
                            uint64_t v50 = u64(v23 + 0x446AD8);
                            u64(v37 + 0x20) = u64(v23 + 0x446AC8);
                            u64(v37 + 0x28) = v49;
                            u64(v37 + 0x30) = v50;
                        }
                        ++i;
                        if (i >= i32(i32(0x446AA0) + 4)) {
                            v55 = i32(0x446C68);
                            break;
                        }
                    }
                }
                v16 = v29;
                if (v16 >= v55) break;
            }
        }
        int32_t v59 = i32(0x446C74);
        if (v59 == 0) {
            v64 = i32(0x446C7C);
        } else {
            call_at(v59, 0x137088, kKeep, kKeep, v16);
            v64 = i32(0x446C7C);
        }
        if (v64 == 0) {
            v69 = i32(0x446C84);
        } else {
            call_at(v64, 0x1370A0);
            v69 = i32(0x446C84);
        }
        if (v69 == 0) {
            v74 = i32(0x446C8C);
        } else {
            call_at(v69, 0x1370B4);
            v74 = i32(0x446C8C);
        }
        if (v74 == 0) {
            v79 = i32(0x446C94);
        } else {
            call_at(v74, 0x1370C8);
            v79 = i32(0x446C94);
        }
        if (v79 == 0) {
            v84 = i32(0x446C9C);
        } else {
            call_at(v79, 0x1370DC);
            v84 = i32(0x446C9C);
        }
        if (v84 == 0) {
            v89 = i32(0x446CA4);
        } else {
            call_at(v84, 0x1370F0);
            v89 = i32(0x446CA4);
        }
        if (v89 == 0) {
            v94 = i32(0x446CAC);
        } else {
            call_at(v89, 0x137104);
            v94 = i32(0x446CAC);
        }
        if (v94 != 0) call_at(v94, 0x137118);
    }
    if (self != 3) return ret(3);
    return tail(frame, f_001363A0);
}
DECOMP_PORT(00136F18, 0)

static void decomp_00137178(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x13718C, 0x446998));
}
DECOMP_PORT(00137178, 0)

static void decomp_00137198(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v3 = 0x3F2BF8;
    int32_t v5 = frame.sp;
    for (;;) {
        uint64_t v15 = u64(v3 + 8);
        uint64_t v16 = u64(v3 + 0x10);
        uint64_t v17 = u64(v3 + 0x18);
        u64(v5) = u64(v3);
        u64(v5 + 8) = v15;
        u64(v5 + 0x10) = v16;
        u64(v5 + 0x18) = v17;
        v3 += 0x20;
        v5 += 0x20;
        if (v3 == 0x3F2C38) {
            u64(v5) = u64(v3);
            return ret(i32(frame.sp + self * 4));
        }
    }
}
DECOMP_PORT(00137198, 0)

static void decomp_00137270(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 4) - i32(b + 4);
    if (v7 == 0) v7 = call(f_003A79D8, 0x13729C, self + 0x24, b + 0x24, 0x13);
    return ret(v7);
}
DECOMP_PORT(00137270, 0)

static void decomp_001372A8(void) {
    i32(0x446C68) = 0;
    return ret(0x440000);
}
DECOMP_PORT(001372A8, 0)

static void decomp_001372B8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v31;
    i32(frame.sp) = 0;
    if (call(f_00136D68, 0x1372E8, frame.sp, self, b) == 0) {
        int32_t v37 = call(f_00137198, 0x137398, self);
        v31 = call(f_00331DF0, 0x1373A8, 0x3F2B18 /* "OptionsAddPatchup: can't find %s : %s" */, v37, b);
    } else {
        int32_t v18 = i32(0x446C68);
        int32_t v21 = i32(frame.sp);
        int32_t v26 = v18 * 0x38 + 0x446AA8;
        uint64_t v28 = u64(v21 + 8);
        uint64_t v29 = u64(v21 + 0x10);
        uint64_t v30 = u64(v21 + 0x18);
        u64(v26) = u64(v21);
        u64(v26 + 8) = v28;
        u64(v26 + 0x10) = v29;
        u64(v26 + 0x18) = v30;
        v31 = u64(v21 + 0x20);
        uint64_t v32 = u64(v21 + 0x28);
        uint64_t v33 = u64(v21 + 0x30);
        u64(v26 + 0x20) = v31;
        u64(v26 + 0x28) = v32;
        u64(v26 + 0x30) = v33;
        i32(0x446C68) = v18 + 1;
    }
    return ret(v31);
}
DECOMP_PORT(001372B8, 0)

static void decomp_001373C0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = self * 8;
    int32_t v14 = i32(v9 + 0x446C74);
    if (v14 == 0) {
        call(f_00331DF0, 0x13740C, 0x3F2AB8 /* "opt: removing non-existent callback %d" */, self, v14);
        v14 = i32(v9 + 0x446C74);
    }
    int32_t v23 = v9 + 0x446C70;
    if (v14 != b) v23 = call(f_00331DF0, 0x13742C, 0x3F2AE0 /* "opt: removing callback that doesn't match %s (%p != %p)" */, i32(v23), v14, b);
    i32(v9 + 0x446C74) = 0;
    return ret(v23);
}
DECOMP_PORT(001373C0, kDiffNoResult)

static void decomp_00137450(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    if (i32(0x446C74) != 0) {
        if (i32(0x446C7C) != 0) {
            if (i32(0x446C84) != 0) {
                if (i32(0x446C8C) != 0) {
                    if (i32(0x446C94) != 0) {
                        if (i32(0x446C9C) != 0) {
                            if (i32(0x446CA4) != 0) {
                                if (i32(0x446CAC) != 0) {
                                    call(f_00331DF0, 0x137554, 0x3F2A98 /* "opt: too many callbacks (%s)" */, self, self);
                                    v10 = -1;
                                } else {
                                    i32(0x446CAC) = b;
                                    v10 = 7;
                                    i32(0x446CA8) = self;
                                }
                            } else {
                                i32(0x446CA4) = b;
                                v10 = 6;
                                i32(0x446CA0) = self;
                            }
                        } else {
                            i32(0x446C9C) = b;
                            v10 = 5;
                            i32(0x446C98) = self;
                        }
                    } else {
                        i32(0x446C94) = b;
                        v10 = 4;
                        i32(0x446C90) = self;
                    }
                } else {
                    i32(0x446C8C) = b;
                    v10 = 3;
                    i32(0x446C88) = self;
                }
            } else {
                i32(0x446C84) = b;
                v10 = 2;
                i32(0x446C80) = self;
            }
        } else {
            i32(0x446C7C) = b;
            v10 = 1;
            i32(0x446C78) = self;
        }
    } else {
        i32(0x446C74) = b;
        v10 = 0;
        i32(0x446C70) = self;
    }
    return ret(v10);
}
DECOMP_PORT(00137450, 0)

static void decomp_00137568(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00136D68, 0x13758C, frame.sp, self, b);
    call(f_003A7C70, 0x1375A0, i32(frame.sp) + 0x14, c, 0x10);
    i8(i32(frame.sp) + 0x23) = 0;
    int32_t v25 = call(f_001363C0, 0x1375B4, i32(frame.sp) + 0x14);
    int32_t v28 = i32(frame.sp);
    i32(v28 + 0xC) = v25;
    Num r32 = call_f(f_001364D0, 0x1375C4, v28 + 0x14);
    int32_t v33 = i32(frame.sp);
    f32(v33 + 0x10) = r32;
    int32_t v35 = call(f_001379C0, 0x1375D4, v33 + 0x14);
    int32_t v38 = i32(frame.sp);
    i32(v38) = 3;
    i32(v38 + 8) = v35;
    int32_t v44 = (uint32_t)call(f_003A78A0, 0x1375EC, c) < (uint32_t)0x10;
    if (v44 == 0) v44 = call(f_00331E48, 0x137610, 0x3F2A70 /* "OPTIONS WARNING: truncating "%s" ->"%s"" */, c, i32(frame.sp) + 0x14);
    return ret(v44);
}
DECOMP_PORT(00137568, 0)

static void decomp_00137620(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v25;
    int32_t v18 = call(f_00136D68, 0x137658, frame.sp, self, b);
    int32_t v21 = i32(frame.sp);
    if (v18 == 0) {
        v25 = call(f_00137568, 0x13768C, self, b, c);
    } else {
        v25 = call(f_003A7C70, 0x137670, c, v21 + 0x14, d);
        i8(d + c - 1) = 0;
    }
    return ret(v25);
}
DECOMP_PORT(00137620, kDiffNoResult)

static void decomp_001376A8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v26;
    call(f_00136D68, 0x1376CC, frame.sp, self, b);
    int32_t v15 = i32(frame.sp);
    i32(v15 + 8) = c;
    i32(v15 + 0xC) = c;
    if (c < 0) {
        Num r22 = to_float((c & 1) | (int32_t)((uint32_t)c >> 1));
        f32(v15 + 0x10) = r22 + r22;
    } else {
        f32(v15 + 0x10) = to_float(c);
    }
    if (c == 0) {
        v26 = 0x3F2A68;
    } else {
        v26 = 0x3F2A60 /* "yes" */;
    }
    call(f_003A778C, 0x137734, v15 + 0x14, v26);
    i32(i32(frame.sp)) = 1;
    return ret(1);
}
DECOMP_PORT(001376A8, 0)

static void decomp_00137750(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15 = call(f_00136D68, 0x137780, frame.sp, self, b);
    int32_t v19 = i32(frame.sp);
    if (v15 == 0) {
        v19 = call(f_001376A8, 0x1377A4, self, b, i32(c));
    } else {
        i32(c) = i32(v19 + 8);
    }
    return ret(v19);
}
DECOMP_PORT(00137750, kDiffNoResult)

static void decomp_001377C0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00136D68, 0x1377E4, frame.sp, self, b);
    int32_t v17 = i32(frame.sp);
    i32(v17 + 0xC) = c;
    i32(v17 + 8) = c != 0;
    f32(v17 + 0x10) = to_float(c);
    call(f_003A7068, 0x137818, v17 + 0x14, 0x3F2A58, c);
    i32(i32(frame.sp)) = 2;
    return ret(2);
}
DECOMP_PORT(001377C0, 0)

static void decomp_00137838(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15 = call(f_00136D68, 0x137868, frame.sp, self, b);
    int32_t v19 = i32(frame.sp);
    if (v15 == 0) {
        v19 = call(f_001377C0, 0x13788C, self, b, i32(c));
    } else {
        i32(c) = i32(v19 + 0xC);
    }
    return ret(v19);
}
DECOMP_PORT(00137838, kDiffNoResult)

static void decomp_001378A8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    call(f_00136D68, 0x1378D0, frame.sp, self, b);
    int32_t v17 = i32(frame.sp);
    f32(v17 + 0x10) = x0;
    f32(v17 + 0xC) = bits(to_int(x0));
    int32_t v20 = 1;
    if (x0 == 0.0f) v20 = 0;
    i32(v17 + 8) = v20;
    uint64_t v25 = call_wide(f_003A3CC8, 0x13790C, x0);
    call(f_003A7068, 0x13791C, v17 + 0x14, 0x3F2A50, v25);
    i32(i32(frame.sp)) = 4;
    return ret(4);
}
DECOMP_PORT(001378A8, 0)

static void decomp_00137940(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v15 = call(f_00136D68, 0x137970, frame.sp, self, b);
    int32_t v19 = i32(frame.sp);
    if (v15 == 0) {
        v19 = call(f_001378A8, 0x137994, self, b, Num(f32(c)));
    } else {
        f32(c) = f32(v19 + 0x10);
    }
    return ret(v19);
}
DECOMP_PORT(00137940, 0)

static void decomp_001379B0(void) {
    return ret(i32(0x446AA0) != 0);
}
DECOMP_PORT(001379B0, 0)

static void decomp_001379C0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v3;
    int32_t v5;
    int32_t v26;
    int32_t v11;
    v3 = self;
    v5 = i8(v3);
    if (v5 != 0) {
        if ((u8(v5 + 0x431DB1) & 8) == 0) {
            v16 = i8(v3);
            goto L137A20;
        }
        ++v3;
        for (;;) {
            v11 = i8(v3);
            if (v11 == 0) break;
            if ((u8(v11 + 0x431DB1) & 8) == 0) {
                v16 = i8(v3);
                goto L137A20;
            }
            ++v3;
        }
    }
    v16 = i8(v3);
L137A20:
    if ((u8(v16 + 0x431DB1) & 4) == 0) {
        v26 = call(f_003A72D8, 0x137A54, v3, 0x3F2A60 /* "yes" */) == 0;
    } else {
        v26 = call(f_003A4D78, 0x137A40, v3) != 0;
    }
    return ret(v26);
}
DECOMP_PORT(001379C0, 0)
