// The lists of tracks and events: tracks.val and events.val, and what an entry holds.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00107E48(void), f_00107E60(void), f_00107F40(void), f_00107F60(void), f_00108060(void), f_00108100(void), f_00108258(void);
void f_0010AF28(void), f_0010B000(void), f_0010B830(void), f_00119290(void), f_00123958(void), f_00125298(void), f_00125388(void);
void f_00125558(void), f_00128920(void), f_0012E7D0(void), f_00134708(void), f_00134D60(void), f_00134DD0(void), f_001376A8(void);
void f_00137750(void), f_0013D480(void), f_0015F4B8(void), f_00274598(void), f_002DD0C0(void), f_00331DF0(void), f_00331E48(void);
void f_003A5FD0(void), f_003A6130(void), f_003A7068(void), f_003A70E0(void), f_003A72D8(void), f_003A778C(void), f_003A7C70(void);
}

using namespace decomp_lang;

static void decomp_00107E38(void) {
    return ret(0x3EB188 /* "<unknown>" */);
}
DECOMP_PORT(00107E38, 0)

static void decomp_00107E48(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_003A6130, i32(self), i32(self + 4), 0x40, b);
}
DECOMP_PORT(00107E48, kDiffNoResult)

static void decomp_00107E60(void) {
    Frame frame(0x160);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v16 = call(f_0012E7D0, 0x107E94, c * 0x40, 0x3EBAF8 /* "race.cpp:list" */);
    i32(self) = v16;
    i32(self + 8) = c;
    i32(self + 4) = 0;
    if (b != 0) {
        int32_t i = 0;
        for (;;) {
            int32_t v22 = i32(0x436CEC);
            int32_t v27 = call_at(i32(i32(v22) + 0xC), 0x107EE4, v22, i);
            int32_t v30 = i32(0x436CEC);
            if (v27 == 0) break;
            int32_t v35 = call_at(i32(i32(v30) + 0xC), 0x107EFC, v30, i);
            if (i >= 0x28) {
                call(f_00331E48, 0x107F18, 0x3EBB08 /* "race: Too many tracks!" */);
                break;
            }
            ++i;
            int32_t v48 = call_at(i32(i32(v35) + 8), 0x107EC4, v35);
            call(f_00107F40, 0x107ED0, self, v48);
        }
        v16 = call(f_00107E48, 0x107F24, self, 0x10B810);
    }
    return ret(v16);
}
DECOMP_PORT(00107E60, kDiffNoResult)

static void decomp_00107F40(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v2 = i32(self + 4);
    i32(self + 4) = v2 + 1;
    return tail(f_003A778C, i32(self) + v2 * 0x40, b);
}
DECOMP_PORT(00107F40, kDiffNoResult)

static void decomp_00107F60(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = i32(0x436CEC);
    if (call_at(i32(i32(v9) + 0x10), 0x107F90, v9, b) != 0) {
        int32_t v18 = i32(0x436CEC);
        int32_t v23 = call_at(i32(i32(v18) + 8), 0x107FAC, v18, b);
        int32_t v32 = call_at(i32(i32(v23) + 0x14), 0x107FC4, v23, 0x3EBB20 /* "name" */);
        return tail(frame, f_003A778C, self, v32);
    }
    call(f_00331E48, 0x107FF0, 0x3EBB28 /* "make_friendly_name(%s) not in file!" */, b);
    int32_t v53 = call(f_003A778C, 0x107FFC, self, b);
    if (i8(self) != 0) {
        v53 = i8(self + 1);
        int32_t v58 = self + 1;
        int32_t v59 = u8(self + 1);
        if (v53 != 0) {
            for (;;) {
                if ((int8_t)v59 != 0x5F) {
                    ++v58;
                } else {
                    i8(v58) = 0x20;
                    ++v58;
                }
                v53 = u8(v58);
                v59 = v53;
                if (v53 == 0) break;
            }
        }
    }
    return ret(v53);
}
DECOMP_PORT(00107F60, kDiffNoResult)

static void decomp_00108060(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = i32(0x436CEC);
    if (call_at(i32(i32(v9) + 0x10), 0x108090, v9, b) == 0) return tail(frame, f_00107F60, self, b);
    int32_t v19 = i32(0x436CEC);
    int32_t v24 = call_at(i32(i32(v19) + 8), 0x1080AC, v19, b);
    int32_t v33 = call_at(i32(i32(v24) + 0x14), 0x1080C4, v24, 0x3EBB50 /* "longname" */);
    return tail(frame, f_003A778C, self, v33);
}
DECOMP_PORT(00108060, kDiffNoResult)

static void decomp_00108100(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v9 = i32(0x436CEC);
    int32_t v15 = call_at(i32(i32(v9) + 0x10), 0x108130, v9, b);
    if (v15 == 0) return ret(v15);
    int32_t v19 = i32(0x436CEC);
    int32_t v24 = call_at(i32(i32(v19) + 8), 0x10814C, v19, b);
    int32_t v33 = call_at(i32(i32(v24) + 0x14), 0x108164, v24, 0x3EBB60 /* "legal_string" */);
    return tail(frame, f_003A778C, self, v33);
}
DECOMP_PORT(00108100, 0)

static void decomp_00108198(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_003A778C, 0x1081CC, self, 0x3EBB70 /* "Cup" */);
    int32_t v18 = i32(0x436CEC);
    int32_t v23 = call_at(i32(i32(v18) + 0x10), 0x1081E0, v18, b);
    if (v23 == 0) return ret(v23);
    int32_t v27 = i32(0x436CEC);
    int32_t v32 = call_at(i32(i32(v27) + 8), 0x1081FC, v27, b);
    int32_t v42 = call_at(i32(i32(v32) + 0x18), 0x108218, v32, 0x3EBB78 /* "leagues" */, 0x3EBB70 /* "Cup" */);
    return tail(frame, f_003A778C, self, v42);
}
DECOMP_PORT(00108198, 0)

static void decomp_00108258(void) {
    Frame frame(0x90);
    int32_t v7 = 0;
    if (i32(0x436CE0) > 0) {
        int32_t v16 = i32(0x436CE0);
        for (;;) {
            int32_t v20 = v7 * 0x74;
            int32_t v21 = v7 + 1;
            int32_t v24 = v21;
            if (v21 < v16) {
                int32_t v31 = v21 * 0x74 + 0x434898;
                for (;;) {
                    int32_t v34 = call(f_003A72D8, 0x1082DC, i32(v20 + 0x434898), i32(v31));
                    int32_t v38 = i32(0x436CE0);
                    if (v34 == 0) {
                        call(f_00331DF0, 0x1082F8, 0x3EBB80 /* "event: event idx %d and %d share same unique id %s" */, v7, v24, i32(v20 + 0x434898));
                        v38 = i32(0x436CE0);
                    }
                    ++v24;
                    v31 += 0x74;
                    if (v24 >= v38) break;
                }
            }
            v7 = v21;
            v16 = i32(0x436CE0);
            if (v7 >= i32(0x436CE0)) break;
        }
    }
    return tail(frame, f_0015F4B8);
}
DECOMP_PORT(00108258, 0)

static void decomp_00108350(void) {
    Frame frame(0x1C0);
    int32_t v8;
    int32_t v269;
    int32_t v271;
    int32_t v272;
    int32_t v17;
    int32_t v274;
    int32_t v276;
    int32_t v22;
    int32_t v279;
    int32_t v26;
    int32_t v31;
    Num r287;
    int32_t v294;
    int32_t v40;
    int32_t v49;
    int32_t v306;
    int32_t v52;
    int32_t v309;
    int32_t v68;
    int32_t v69;
    int32_t v71;
    int32_t v329;
    int32_t v332;
    int32_t v333;
    int32_t v80;
    int32_t v84;
    int32_t v87;
    int32_t v108;
    int32_t v117;
    int32_t v126;
    int32_t v135;
    int32_t v159;
    int32_t v162;
    int32_t v168;
    int32_t i;
    int32_t v179;
    int32_t v181;
    int32_t v182;
    int32_t v191;
    int32_t v209;
    int32_t v212;
    int32_t v214;
    Num r239;
    int32_t v245;
    int32_t v249;
    int32_t v253;
    v8 = 0;
    i32(0x436CE4) = 1;
    v17 = call(f_00134DD0, 0x108398, 0x3EBBB8 /* "events.val" */);
    i32(frame.sp + 0x110) = 0;
    i32(0x436CF0) = v17;
    i32(0x436CE0) = 0;
    for (;;) {
        v22 = i32(0x436CE0);
        if (v22 >= 0x50) break;
        v26 = i32(0x436CF0);
        v31 = call_at(i32(i32(v26) + 0xC), 0x108814, v26, v8);
        if (v31 == 0) {
            v22 = i32(0x436CE0);
            break;
        }
        v40 = call_at(i32(i32(v31) + 8), 0x1083BC, v31);
        v49 = v8 + 1;
        if (call(f_003A72D8, 0x1083CC, v40, 0x3EBBC8 /* "event" */) != 0) {
            i32(frame.sp + 0x11C) = v49;
        } else {
            v52 = i32(0x436CE0);
            i32(frame.sp + 0x11C) = v49;
            i32(frame.sp + 0x114) = v52 * 0x74 + 0x434858;
            call(f_003A5FD0, 0x108414, v52 * 0x74 + 0x434830, 0, 0x74);
            v68 = i32(v31);
            v69 = i32(0x436CE0);
            i32(v52 * 0x74 + 0x43489C) = v31;
            i32(v52 * 0x74 + 0x434830) = v69;
            v71 = call(f_0010B000, 0x108430, 0x2110);
            v80 = call_at(i32(v68 + 0x18), 0x108448, v31, 0x3EBBD0 /* "event_type" */, v71);
            v84 = call(f_0010AF28, 0x108450, v80);
            v87 = i32(v31);
            i32(v52 * 0x74 + 0x434878) = v84;
            i32(v52 * 0x74 + 0x43487C) = call_at(i32(v87 + 0x20), 0x108470, v31, 0x3EBBE0 /* "max_cars" */, 0x14);
            i8(frame.sp) = u8(0x3EBBF0);
            call(f_003A5FD0, 0x108490, frame.sp + 1, 0, 0xFF);
            i32(frame.sp + 0x118) = frame.sp + 0x10C;
            v108 = call(f_0013D480, 0x1084A4, 0);
            call(f_00274598, 0x1084B0, frame.sp, v108 + 0x18);
            v117 = call(f_0013D480, 0x1084B8, 1);
            call(f_00274598, 0x1084C4, frame.sp, v117 + 0x18);
            v126 = call(f_0013D480, 0x1084CC, 2);
            call(f_00274598, 0x1084D8, frame.sp, v126 + 0x18);
            v135 = call(f_0013D480, 0x1084E0, 3);
            call(f_00274598, 0x1084EC, frame.sp, v135 + 0x18);
            if (call_at(i32(i32(v31) + 0xC), 0x108508, v31, 0x3EBBF8 /* "league" */) == 0) {
                v159 = 3;
                v162 = i32(v31);
            } else {
                v159 = call_at(i32(i32(v31) + 0x4C), 0x108524, v31, 0x3EBBF8 /* "league" */, frame.sp);
                v162 = i32(v31);
            }
            i32(v52 * 0x74 + 0x434834) = v159;
            v168 = call_at(i32(v162 + 0x14), 0x108550, v31, 0x3EBC00 /* "track" */);
            call(f_003A778C, 0x10855C, v52 * 0x74 + 0x434838, v168);
            i32(v52 * 0x74 + 0x4348A0) = 0;
            for (;;) {
                i = 0;
                v179 = i32(v52 * 0x74 + 0x4348A0);
                if (i32(0x436CE0) <= 0) break;
                v181 = 0x434830;
                v182 = 0x434838;
                for (;;) {
                    if (call(f_003A72D8, 0x10859C, v52 * 0x74 + 0x434838, v182) == 0) {
                        v191 = v181;
                        if (i32(v182 + 0x68) == v179) {
                            if (v191 == 0) goto L1085D4;
                            i32(v52 * 0x74 + 0x4348A0) = i32(v52 * 0x74 + 0x4348A0) + 1;
                            break;
                        }
                    }
                    ++i;
                    v182 += 0x74;
                    v181 += 0x74;
                    if (i >= i32(0x436CE0)) goto L1085D4;
                }
            }
L1085D4:
            if (call_at(i32(i32(v31) + 0xC), 0x1085F0, v31, 0x3EBC08 /* "time" */) == 0) {
                i32(v52 * 0x74 + 0x434890) = 1;
                f32(v52 * 0x74 + 0x434894) = 12.0f;
            } else {
                v209 = i32(v31);
                i32(frame.sp + 0x100) = 0;
                v212 = i32(v209 + 0x14);
                i32(frame.sp + 0x104) = 0;
                v214 = call_at(v212, 0x108614, v31, 0x3EBC08 /* "time" */);
                call(f_003A70E0, 0x10862C, v214, 0x3EBC10 /* "%d:%d" */, frame.sp + 0x100, frame.sp + 0x104);
                r239 = to_float(i32(frame.sp + 0x100)) + to_float(i32(frame.sp + 0x104)) * 0.016666668f;
                f32(v52 * 0x74 + 0x434894) = r239;
                if (!(16.0f < r239)) {
                    i32(v52 * 0x74 + 0x434890) = 1;
                } else {
                    i32(v52 * 0x74 + 0x434890) = 2;
                }
            }
            v245 = i32(v31);
            i32(frame.sp + 0x108) = 0;
            v249 = i32(v245 + 0x14);
            i32(frame.sp + 0x10C) = 0;
            v253 = call_at(v249, 0x1086BC, v31, 0x3EBC18 /* "date" */);
            call(f_003A70E0, 0x1086D4, v253, 0x3EBC20 /* "%d/%d" */, frame.sp + 0x108, i32(frame.sp + 0x118));
            v269 = i32(v31);
            v271 = i32(frame.sp + 0x10C);
            v272 = i32(frame.sp + 0x108);
            v274 = i32(v269 + 0x1C);
            i32(v52 * 0x74 + 0x434884) = v271;
            i32(v52 * 0x74 + 0x434880) = v272;
            v276 = call_at(v274, 0x1086FC, v31, 0x3EBC28 /* "miles" */, v271, v269);
            v279 = i32(v31);
            i32(v52 * 0x74 + 0x434888) = v276;
            r287 = call_f_at(i32(v279 + 0x24), 0x108718, v31, 0x3EBC30 /* "laps" */);
            v294 = i32(i32(v31) + 0xC);
            f32(v52 * 0x74 + 0x43488C) = bits(to_int(r287 + 0.1f));
            if (call_at(v294, 0x108744, v31, 0x3EBC38 /* "name2" */) == 0) {
                v306 = call_at(i32(i32(v31) + 0x14), 0x10877C, v31, 0x3EBB20 /* "name" */);
                v309 = i32(frame.sp + 0x114);
            } else {
                v306 = call_at(i32(i32(v31) + 0x14), 0x10875C, v31, 0x3EBC38 /* "name2" */);
                v309 = i32(frame.sp + 0x114);
            }
            call(f_003A7C70, 0x10878C, v309, v306, 0x20);
            i8(v52 * 0x74 + 0x434877) = 0;
            v329 = call_at(i32(i32(v31) + 0x14), 0x1087A8, v31, 0x3EBC40 /* "event_id" */);
            v332 = i32(frame.sp + 0x108);
            i32(v52 * 0x74 + 0x434898) = v329;
            if (v332 > 0) {
                v333 = i32(frame.sp + 0x110);
                if (v332 >= v333 && v333 < v332) i32(frame.sp + 0x110) = v332;
            }
            i32(0x436CE0) = i32(0x436CE0) + 1;
        }
        v8 = i32(frame.sp + 0x11C);
    }
    if (v22 == 0x50) call(f_00331DF0, 0x108840, 0x3EBCA8 /* "Too many events (more than %d) increase MAX_EVENTS" */, 0x50);
    return ret(call(f_00108258, 0x108848));
}
DECOMP_PORT(00108350, 0)

static void decomp_00108878(void) {
    Frame frame(0xC0);
    int32_t v64;
    int32_t v73;
    int32_t v15;
    int32_t v81;
    int32_t v19;
    int32_t v23;
    int32_t v24;
    int32_t v25;
    int32_t v89;
    int32_t v27;
    int32_t i;
    int32_t v36;
    int32_t v108;
    int32_t v55;
    i32(frame.sp + 0x10) = 0;
    v15 = 0;
    if (i32(0x4347F4) > 0) {
        for (;;) {
            v19 = 0;
            call(f_003A5FD0, 0x1088D4, frame.sp, 0, 0x10);
            v23 = v15 * 0x40;
            v24 = v15 + 1;
            for (;;) {
                v25 = i32(0x4347F0);
                v27 = v19;
                v19 = v27 + 1;
                i = 0;
                if (i32(0x436CE0) <= 0) break;
                for (;;) {
                    v36 = i * 0x74;
                    if (call(f_003A72D8, 0x108930, v23 + v25, v36 + 0x434838) == 0 && i32(v36 + 0x4348A0) == v27) {
                        if (v36 == (int32_t)0xFFBCB7D0u) goto L108964;
                        i32(frame.sp + i32(v36 + 0x434834) * 4) = 1;
                        break;
                    }
                    ++i;
                    if (i >= i32(0x436CE0)) goto L108964;
                }
            }
L108964:
            v55 = i32(0x4347F0);
            if (i32(frame.sp) == 0) {
                v64 = 0x3EBD00;
            } else {
                v64 = call(f_0013D480, 0x108984, 0) + 0x18;
            }
            if (i32(frame.sp + 4) == 0) {
                v73 = 0x3EBD00;
            } else {
                v73 = call(f_0013D480, 0x1089A8, 1) + 0x18;
            }
            if (i32(frame.sp + 8) == 0) {
                v81 = 0x3EBD00;
            } else {
                v81 = call(f_0013D480, 0x1089C8, 2) + 0x18;
            }
            if (i32(frame.sp + 0xC) == 0) {
                v89 = 0x3EBD00;
            } else {
                v89 = call(f_0013D480, 0x1089E8, 3) + 0x18;
            }
            v15 = v24;
            call(f_00331E48, 0x108A10, 0x3EBCE0 /* "%20s     %8s  %8s  %8s  %8s" */, v55 + v23, v64, v73, v81, v89);
            v108 = v15 < i32(0x4347F4);
            i32(frame.sp + 0x10) = i32(frame.sp + 0x10) + i32(frame.sp) + (i32(frame.sp + 8) + i32(frame.sp + 4)) + i32(frame.sp + 0xC);
            if (v108 == 0) break;
        }
    }
    call(f_00331E48, 0x108A64, 0x3EBD08 /* "%d tracks, %d events" */, i32(0x4347F4), i32(0x436CE0));
    return ret(call(f_00331E48, 0x108A74, 0x3EBD20 /* "%d different league/track pairs" */, i32(frame.sp + 0x10)));
}
DECOMP_PORT(00108878, 0)

static void decomp_00108AA8(void) {
    Frame frame(0x3A0);
    int32_t i = 0;
    i32(0x436CEC) = call(f_00134DD0, 0x108AEC, 0x3EBD40 /* "tracks.val" */);
    call(f_00107E60, 0x108B08, 0x4347F0, 0x3EBD50 /* "*.trk" */, 0x28);
    call(f_00107E48, 0x108B18, 0x4347F0, 0x10B7C0);
    call(f_00107E60, 0x108B2C, 0x434800, 0, 0x28);
    call(f_00107E60, 0x108B40, 0x434810, 0, 0x28);
    call(f_00107E60, 0x108B54, 0x434820, 0, 0x28);
    if (i32(0x4347F4) > 0) {
        for (;;) {
            int32_t v63 = u8(0x3EBBF0);
            int32_t v66 = i * 0x40;
            i8(frame.sp) = v63;
            ++i;
            call(f_003A5FD0, 0x108B98, frame.sp + 1, 0, 0xFF);
            call(f_00107F60, 0x108BA8, frame.sp, i32(0x4347F0) + v66);
            call(f_00107F40, 0x108BB8, 0x434800, frame.sp);
            i8(frame.sp + 0x100) = v63;
            call(f_003A5FD0, 0x108BCC, frame.sp + 0x101, 0, 0xFF);
            call(f_00108060, 0x108BDC, frame.sp + 0x100, i32(0x4347F0) + v66);
            call(f_00107F40, 0x108BEC, 0x434810, frame.sp + 0x100);
            i8(frame.sp + 0x200) = v63;
            call(f_003A5FD0, 0x108C00, frame.sp + 0x201, 0, 0xFF);
            call(f_00108100, 0x108C10, frame.sp + 0x200, i32(0x4347F0) + v66);
            call(f_00107F40, 0x108C20, 0x434820, frame.sp + 0x200);
            if (i >= i32(0x4347F4)) break;
        }
    }
    call(f_00134D60, 0x108C44, i32(0x436CEC));
    i32(0x436CEC) = 0;
    call(f_00128920, 0x108C50);
    call(f_002DD0C0, 0x108C58);
    u64(0x436C98) = u64(0x3EBD58 /* "Default Event" */);
    i32(0x436CA0) = i32(0x3EBD60 /* "Event" */);
    i16(0x436CA4) = i16(0x3EBD64);
    i32(0x436CC8) = 0x1F4;
    i32(0x436C74) = -1;
    i32(0x436CCC) = 0xFA;
    i32(0x436CC4) = 1;
    i32(0x436CD0) = 1;
    i32(0x436CE8) = 0;
    call(f_00137750, 0x108CD0, 0, 0x3EBD68 /* "hardcore_enabled" */, 0x436CE8);
    return ret(call(f_00123958, 0x108CD8));
}
DECOMP_PORT(00108AA8, kDiffNoResult)

static void decomp_00108D08(void) {
    i32(0x436CE8) = 1;
    return tail(f_001376A8, 0, 0x3EBD68 /* "hardcore_enabled" */, 1);
}
DECOMP_PORT(00108D08, 0)

static void decomp_00108D28(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    int32_t v118;
    call(f_0010B830, 0x108D50, 0x4347C0);
    i32(frame.sp + 0x50) = i32(0x4347C4);
    call(f_0010B830, 0x108D68, 0x4347B0);
    i32(frame.sp + 0x54) = i32(0x4347B4);
    call(f_0010B830, 0x108D80, 0x4347A0);
    i32(frame.sp + 0x58) = i32(0x4347A4);
    call(f_0010B830, 0x108D98, 0x434790);
    i32(frame.sp + 0x5C) = i32(0x434794);
    call(f_0010B830, 0x108DB0, 0x434780);
    i32(frame.sp + 0x60) = i32(0x434784);
    call(f_0010B830, 0x108DC8, 0x434770);
    i32(frame.sp + 0x64) = i32(0x434774);
    call(f_0010B830, 0x108DE0, 0x434760);
    i32(frame.sp + 0x68) = i32(0x434764);
    call(f_0010B830, 0x108DF8, 0x434750);
    i32(frame.sp + 0x6C) = i32(0x434754);
    call(f_0010B830, 0x108E10, 0x434740);
    i32(frame.sp + 0x70) = i32(0x434744);
    call(f_0010B830, 0x108E28, 0x434710);
    i32(frame.sp + 0x74) = i32(0x434714);
    call(f_0010B830, 0x108E40, 0x434730);
    i32(frame.sp + 0x78) = i32(0x434734);
    call(f_0010B830, 0x108E58, 0x434720);
    i32(frame.sp + 0x7C) = i32(0x434724);
    i32(frame.sp + 0x80) = 0x3EC4B0 /* "Custom" */;
    int32_t v106 = frame.sp;
    i32(frame.sp + 0x84) = 0x3EC4B8 /* "Finish" */;
    int32_t v107 = frame.sp + 0x50;
    i32(frame.sp + 0x88) = 0x3EC4C0 /* "Pitfork" */;
    i32(frame.sp + 0x8C) = 0x3EC4C8 /* "Pit Box" */;
    i32(frame.sp + 0x90) = 0x3EC4D0 /* "Pit Stop" */;
    i32(frame.sp + 0x94) = 0x3EC4E0 /* "Swoop" */;
    i32(frame.sp + 0x98) = 0x3EC4E8 /* "Twirl" */;
    for (;;) {
        uint64_t v111 = u64(v107 + 8);
        uint64_t v112 = u64(v107 + 0x10);
        uint64_t v113 = u64(v107 + 0x18);
        u64(v106) = u64(v107);
        u64(v106 + 8) = v111;
        u64(v106 + 0x10) = v112;
        u64(v106 + 0x18) = v113;
        v107 += 0x20;
        v106 += 0x20;
        if (v107 == frame.sp + 0x90) {
            int32_t v115 = i32(v107 + 8);
            u64(v106) = u64(v107);
            i32(v106 + 8) = v115;
            if ((uint32_t)self >= (uint32_t)0x13) {
                v118 = 0x3EBDC0 /* "invalid" */;
            } else {
                v118 = i32(frame.sp + self * 4);
            }
            return ret(v118);
        }
    }
}
DECOMP_PORT(00108D28, 0)

static void decomp_00108F48(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t m;
    int32_t v67;
    int32_t v68;
    int32_t v69;
    int32_t v72;
    int32_t v76;
    int32_t v79;
    int32_t v80;
    int32_t v86;
    int32_t i;
    int32_t v35;
    int32_t j;
    int32_t v40;
    int32_t v41;
    int32_t v44;
    int32_t v48;
    int32_t k;
    call(f_00331DF0, 0x108F88, 0x3EC5B0 /* "Don't Call GetEventInfo (%d), use EveGetInfo or EveGetContes" */, self);
    call(f_00331DF0, 0x108FAC, 0x3EC630 /* "Don't call GetTrackEventCount, use eves or contests" */);
    i = 0;
    if (self * 0x74 != (int32_t)0xFFBCB7C8u) {
        for (;;) {
            j = 0;
            if (i32(0x436CE0) <= 0) break;
            v40 = 0x434830;
            v41 = 0x434838;
            for (;;) {
                v44 = call(f_003A72D8, 0x108FFC, self * 0x74 + 0x434838, v41);
                v48 = i32(0x436CE0);
                if (v44 == 0) {
                    v48 = i32(0x436CE0);
                    if (i32(v41 + 0x68) == i) {
                        if (v40 == 0) goto L109030;
                        ++i;
                        break;
                    }
                }
                ++j;
                v41 += 0x74;
                v40 += 0x74;
                if (j >= v48) goto L109030;
            }
        }
L109030:
        v35 = i != 0 ? i : 1;
    } else {
        v35 = i32(0x436CE0);
    }
    k = 0;
    if (v35 > 0) {
        for (;;) {
            call(f_00331DF0, 0x109058, 0x3EC5F8 /* "Don't call GetTrackEventInfo(%s, %d): use EveGetInfo" */, self * 0x74 + 0x434838, k);
            m = 0;
            if (i32(0x436CE0) > 0) {
                v67 = 0x434830;
                v68 = 0x434838;
                for (;;) {
                    v69 = v67;
                    v72 = call(f_003A72D8, 0x109088, self * 0x74 + 0x434838, v68);
                    v76 = i32(0x436CE0);
                    if (v72 == 0) {
                        v76 = i32(0x436CE0);
                        if (i32(v68 + 0x68) == k) {
                            v79 = v67;
                            if (v79 == 0) break;
                            v80 = i32(v79);
                            goto L1090D4;
                        }
                    }
                    ++m;
                    v67 = v69 + 0x74;
                    v68 += 0x74;
                    if (m >= v76) break;
                }
            }
            v80 = i32(0x436C70);
L1090D4:
            v86 = k;
            if (v80 == self) return ret(v86);
            ++k;
            if (k >= v35) break;
        }
    }
    v86 = 0;
    return ret(v86);
}
DECOMP_PORT(00108F48, 0)

static void decomp_00109120(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v42;
    call(f_00331DF0, 0x109158, 0x3EC5B0 /* "Don't Call GetEventInfo (%d), use EveGetInfo or EveGetContes" */, b, c);
    int32_t v28 = b * 0x74 + 0x434830;
    int32_t v29 = i32(v28 + 0x60);
    call(f_00331DF0, 0x109184, 0x3EC5B0 /* "Don't Call GetEventInfo (%d), use EveGetInfo or EveGetContes" */, b);
    if (v29 != 2) {
        v42 = 0x3EBAF0;
    } else {
        v42 = 0x3EC6C0;
    }
    return tail(frame, f_003A7068, self, 0x3EC6B0 /* "c-%s%d%s.img" */, v28 + 8, c == 0 ? 1 : 2, v42);
}
DECOMP_PORT(00109120, 0)

static void decomp_001091D8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v26;
    int32_t v9 = call(f_00125388, 0x1091F4, b);
    int32_t v13 = call(f_00125558, 0x1091FC, i32(v9 + 4));
    if (call(f_00125298, 0x109208, Num(f32(v13 + 0x78))) != 2) {
        v26 = 0x3EBAF0;
    } else {
        v26 = 0x3EC6C0;
    }
    return tail(frame, f_003A7068, self, 0x3EC6B0 /* "c-%s%d%s.img" */, v13 + 8, 1, v26);
}
DECOMP_PORT(001091D8, kDiffNoResult)

static void decomp_00109250(void) {
    Frame frame(0x10);
    call(f_00119290, 0x109264, 0x4347E8);
    i32(0x4347D4) = 0x7B;
    i32(0x4347D0) = 0;
    i32(0x4347E0) = 0;
    i32(0x4347D8) = 0;
    i32(0x4347DC) = 0;
    call(f_00134708, 0x109298, 0x4347C0, 0x3EC6C8 /* "CameraNames:Cockpit" */);
    call(f_00134708, 0x1092AC, 0x4347B0, 0x3EC6E0 /* "CameraNames:Bumper" */);
    call(f_00134708, 0x1092C0, 0x4347A0, 0x3EC6F8 /* "CameraNames:Chassis" */);
    call(f_00134708, 0x1092D4, 0x434790, 0x3EC710 /* "CameraNames:Rear" */);
    call(f_00134708, 0x1092E8, 0x434780, 0x3EC728 /* "CameraNames:NearChase" */);
    call(f_00134708, 0x1092FC, 0x434770, 0x3EC740 /* "CameraNames:Chase" */);
    call(f_00134708, 0x109310, 0x434760, 0x3EC758 /* "CameraNames:FarChase" */);
    call(f_00134708, 0x109324, 0x434750, 0x3EC770 /* "CameraNames:RearChase" */);
    call(f_00134708, 0x109338, 0x434740, 0x3EC788 /* "CameraNames:Overhead" */);
    call(f_00134708, 0x10934C, 0x434730, 0x3EC7A0 /* "CameraNames:Aerial" */);
    call(f_00134708, 0x109360, 0x434720, 0x3EC7B8 /* "CameraNames:Blimp" */);
    call(f_00134708, 0x109374, 0x434710, 0x3EC7D0 /* "CameraNames:TV" */);
    call(f_00134708, 0x109388, 0x434700, 0x3EC7E0 /* "GameOptions:RaceType:Sprint" */);
    call(f_00134708, 0x10939C, 0x4346F0, 0x3EC800 /* "GameOptions:RaceType:Short" */);
    call(f_00134708, 0x1093B0, 0x4346E0, 0x3EC820 /* "GameOptions:RaceType:__int32_t" */);
    call(f_00134708, 0x1093C4, 0x4346D0, 0x3EC840 /* "GameOptions:RaceType:Enduro" */);
    call(f_00134708, 0x1093D8, 0x4346C0, 0x3EC860 /* "GameOptions:RaceType:Amateur" */);
    call(f_00134708, 0x1093EC, 0x4346B0, 0x3EC880 /* "GameOptions:RaceType:Club" */);
    call(f_00134708, 0x109400, 0x4346A0, 0x3EC8A0 /* "GameOptions:RaceType:Pro" */);
    call(f_00134708, 0x109414, 0x434690, 0x3EC8C0 /* "GameOptions:RaceType:GT" */);
    call(f_00134708, 0x109428, 0x434680, 0x3EC8D8 /* "GameOptions:GameTime:Morning" */);
    call(f_00134708, 0x10943C, 0x434670, 0x3EC8F8 /* "GameOptions:GameTime:Noon" */);
    call(f_00134708, 0x109450, 0x434660, 0x3EC918 /* "GameOptions:GameTime:Night" */);
    call(f_00134708, 0x109464, 0x434650, 0x3EC938 /* "GameOptions:AIStrength:Easy" */);
    call(f_00134708, 0x109478, 0x434640, 0x3EC958 /* "GameOptions:AIStrength:Medium" */);
    call(f_00134708, 0x10948C, 0x434630, 0x3EC978 /* "GameOptions:AIStrength:Hard" */);
    call(f_00134708, 0x1094A0, 0x434620, 0x3EC998 /* "GameOptions:Weather:Sunny" */);
    call(f_00134708, 0x1094B4, 0x434610, 0x3EC9B8 /* "GameOptions:Weather:Rainy" */);
    call(f_00134708, 0x1094C8, 0x434600, 0x3EC9D8 /* "GameOptions:Weather:Snowy" */);
    call(f_00134708, 0x1094DC, 0x4345F0, 0x3EC9F8 /* "GameOptions:OpponentType:TheClock" */);
    call(f_00134708, 0x1094F0, 0x4345E0, 0x3ECA20 /* "GameOptions:OpponentType:ThePack" */);
    call(f_00134708, 0x109504, 0x4345D0, 0x3ECA48 /* "GameOptions:OpponentType:IROC" */);
    call(f_00134708, 0x109518, 0x4345C0, 0x3ECA68 /* "GameOptions:GhostType:None" */);
    call(f_00134708, 0x10952C, 0x4345B0, 0x3ECA88 /* "GameOptions:GhostType:Normal" */);
    call(f_00134708, 0x109540, 0x4345A0, 0x3ECAA8 /* "GameOptions:GhostType:BestEver" */);
    call(f_00134708, 0x109554, 0x434590, 0x3ECAC8 /* "GameOptions:GhostType:BestInCar" */);
    return tail(frame, f_00134708, 0x434580, 0x3ECAE8 /* "GameOptions:GhostType:Custom" */);
}
DECOMP_PORT(00109250, 0)

static void decomp_00109570(void) {
    const Num x0 = arg_f(0);
    Num r8 = bits(to_int((x0 - 0.7999f) * 500.0f));
    return ret_f(r8, bits_of(r8));
}
DECOMP_PORT(00109570, kDiffFloatRet)
