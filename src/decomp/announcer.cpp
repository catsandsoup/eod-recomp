// The announcer: when to speak, about whom, accidents and the end of a race.
// A sentence is a walk through a table of nodes: conditions choose the next node, a node names speech pieces. Facts come from announcer_facts and
// announcer_lines, events from announcer_events, accidents from announcer_accidents.
// Names it looks up (settings, widgets, parts): spotter_volume, announcer.
// State: 0x3D22B0, 0x4A15C4, 0x4A0CEC, 0x3D6124, 0x4A15C0, 0x3D7220, 0x4A0CED, 0x3D22C4, 0x4A0CE8, 0x4A0CCC.
// Called by: announcer_facts, announcer_accidents, lap_rules, announcer_lines, announcer_events, arena, ai_driver.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/announcer.h"

extern "C" {
void f_00119290(void), f_00120AC8(void), f_00120B10(void), f_00120C50(void), f_00120CE0(void), f_00120D10(void), f_00125388(void);
void f_0012ED68(void), f_0012EDC0(void), f_0012F3C8(void), f_0012F4F0(void), f_00137940(void), f_0013F958(void), f_00179888(void);
void f_001BBED0(void), f_001BBEE8(void), f_001BC2B0(void), f_001BC348(void), f_001D4D88(void), f_001D4DA8(void), f_001D9F58(void);
void f_001DA4E8(void), f_00203238(void), f_002042B8(void), f_0023BD58(void), f_0023BDE0(void), f_0023BF38(void), f_0023E2C8(void);
void f_0023E2F8(void), f_0023ECC0(void), f_0023EE48(void), f_00255C60(void), f_00255CA0(void), f_00255D88(void), f_00255FD8(void);
void f_00256290(void), f_002657C8(void), f_00265990(void), f_00266568(void), f_002665A0(void), f_002667A0(void), f_002684A0(void);
void f_002DD128(void), f_002DE1F8(void), f_002DE250(void), f_002E2D28(void), f_002E6AD0(void), f_002E6AE8(void), f_00331DF0(void);
void f_00331E48(void), f_0039C428(void), f_003A5FD0(void);
}

using namespace decomp_lang;

// AnnouncerWalkNodes
static void decomp_00255A88(void) {
    Frame frame(0xA0);
    int32_t v70;
    int32_t v40;
    int32_t v44;
    announcer::last_event_time() = -999.0f;
    int32_t v8 = 0x3D0000;
    announcer::uses_copy() = 0;
    if (announcer::node() >= 0) {
        v8 = 1;
        if (announcer::is_silenced() == 0) {
            v8 = 1;
            if (announcer::event() == 0) return ret(v8);
        }
        announcer::walks_on() = v8;
        announcer::spoke() = 0;
        int32_t v28 = announcer::node();
        for (;;) {
            int32_t v29 = 0;
            int32_t v30 = 0;
            int32_t v31 = 0x21B;
            int32_t i = 1;
            int32_t v36 = 0x21B;
            for (;;) {
                v40 = ((v36 + (int32_t)((uint32_t)v36 >> 0x1F)) >> 1) + v30;
                v44 = v40 * 8 + 0x3D6138;
                int32_t v45 = i16(v44);
                int32_t v47 = v45 < v28;
                if (v28 == v45) {
                    v29 = v44;
                    break;
                }
                if (v47 == 0) {
                    v31 = v40 - 1;
                } else {
                    v30 = v40 + 1;
                }
                if (v31 < v30) break;
                ++i;
                v36 = v31 - v30;
                if (i >= 0x1A) {
                    call(f_00331DF0, 0x255B50, 0x40D458 /* "announce: binary search loop timed out (cur_state = %d)" */, announcer::node());
                    v36 = v31 - v30;
                }
            }
            if (v29 != 0) {
                int32_t v64 = i16(v29);
                call_at(i32(v29 + 4), 0x255BC8, v40);
                if (v64 != announcer::node()) {
                    v70 = i16(v29);
                } else {
                    announcer::node() = -1;
                    v70 = i16(v29);
                }
                announcer::uses_copy() = 0;
                i8(v70 * 2 + 0x4A0D59) = 1;
            } else {
                call(f_00331E48, 0x255BB0, 0x40D490 /* "Announce: Tried to advance to non-existent node %d!" */, announcer::node());
                announcer::node() = -1;
            }
            int32_t v80 = announcer::node();
            if (announcer::walks_on() != 0) {
                v28 = announcer::node();
                if (v80 >= 0) continue;
            }
            v8 = announcer::spoke();
            if (v8 != 0) break;
            v8 = -1;
            announcer::node() = -1;
            break;
        }
    }
    return ret(v8);
}
DECOMP_PORT(00255A88, kDiffNoResult)

// AnnouncerForgetEvent
static void decomp_00255C60(void) {
    Num r2 = announcer::race_time();
    i32(0x3D7288) = -1;
    i32(0x3D7290) = 0;
    f32(0x3D7294) = r2;
    f32(0x3D72A0) = r2;
    f32(0x3D7298) = r2;
    f32(0x3D729C) = r2;
    return tail(f_003A5FD0, 0x3D72A8, 0, 0x10);
}
DECOMP_PORT(00255C60, kDiffNoResult)

// AnnouncerTakeOrder
static void decomp_00255CA0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v32;
    int32_t v18;
    int32_t v22;
    int32_t v8;
    int32_t i;
    Num r31;
    v8 = u8(b + 0xC6C80);
    i32(0x3D7270) = self;
    i = 0;
    i32(0x3D7274) = v8;
    i32(0x3D7278) = b;
    if (i32(0x3D2428) > 0) {
        for (;;) {
            v18 = i * 0x78;
            if (i32(v18 + 0x3D242C) == 0xA) {
                v22 = i32(v18 + 0x3D2430);
                if (v22 != self || i32(v18 + 0x3D2460) != v8) {
                    if (v22 != v8) {
                        v32 = i32(0x3D2428);
                        goto L255D48;
                    }
                    if (i32(v18 + 0x3D2460) != self) {
                        v32 = i32(0x3D2428);
                        goto L255D48;
                    }
                }
                r31 = f32(i * 0x78 + 0x3D2494);
                goto L255D5C;
            }
            v32 = i32(0x3D2428);
L255D48:
            ++i;
            if (i >= v32) break;
        }
    }
    r31 = 0.0f;
L255D5C:
    f32(0x3D7280) = r31;
    if (i32(0x3D7284) == 0) f32(0x3D727C) = announcer::race_time();
    i32(0x3D7284) = 1;
    return ret(1);
}
DECOMP_PORT(00255CA0, kDiffNoResult)

// AnnouncerFindGaps
static void decomp_00255D88(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    int32_t v67;
    int32_t i;
    int32_t contest_car;
    int32_t v82;
    int32_t v22;
    Num r25;
    int32_t j;
    int32_t contest_car2;
    int32_t v94;
    int32_t v34;
    int32_t v99;
    int32_t driver;
    Num r43;
    int32_t contest_car3;
    int32_t driver2;
    int32_t v51;
    int32_t v56;
    int32_t contest_car4;
    contest_car = call(f_001BBED0, 0x255DB8, self);
    v22 = call_at(i32(i32(contest_car) + 0x1C), 0x255DCC, contest_car);
    r25 = f32(v22 + 0xC0);
    contest_car2 = call(f_001BBED0, 0x255DD8, b);
    v34 = call_at(i32(i32(contest_car2) + 0x1C), 0x255DEC, contest_car2);
    r43 = x0 / ((r25 + f32(v34 + 0xC0)) * 0.5f);
    contest_car3 = call(f_001BBED0, 0x255E10, self);
    v51 = call_at(i32(i32(contest_car3) + 0x1C), 0x255E24, contest_car3);
    v56 = call(f_002DD128, 0x255E30, i32(v51 + 0x1E0), 0);
    if (v56 != 0) {
        contest_car4 = call(f_001BBED0, 0x255E40, b);
        v67 = call_at(i32(i32(contest_car4) + 0x1C), 0x255E54, contest_car4);
        v56 = call(f_002DD128, 0x255E60, i32(v67 + 0x1E0), 0);
        if (v56 != 0) {
            i = 0;
            if (announcer::player_count() != 0) {
                for (;;) {
                    v82 = announcer::player_count();
                    if (u8(i + 0x4A0CE8) == self) goto L255F40;
                    ++i;
                    if (i >= v82) break;
                }
            }
            j = 0;
            if (announcer::player_count() != 0) {
                for (;;) {
                    v94 = announcer::player_count();
                    if (u8(j + 0x4A0CE8) == b) goto L255F40;
                    ++j;
                    if (j >= v94) break;
                }
            }
            v99 = 0;
            goto L255F44;
L255F40:
            v99 = 1;
L255F44:
            driver = call(f_001BBEE8, 0x255F4C, self);
            v56 = call_at(i32(i32(driver) + 0x10), 0x255F60, driver);
            if (i32(v56 + 0x50) == 3) return ret(v56);
            driver2 = call(f_001BBEE8, 0x255F74, b);
            v56 = call_at(i32(i32(driver2) + 0x10), 0x255F88, driver2);
            if (i32(v56 + 0x50) == 3 || v99 == 0) return ret(v56);
            v56 = call(f_00265990, 0x255FB4, 0x3D2428, 0xA, self, b, r43);
            return ret(v56);
        }
    }
    if (1.8299999f < r43) return tail(frame, f_002684A0);
    return ret(v56);
}
DECOMP_PORT(00255D88, 0)

// AnnouncerCarIsOut
static void decomp_00255FD8(void) {
    const int32_t self = arg(0);
    int32_t v16;
    int32_t v7 = u8(self + 0x3D7250) ^ 1;
    if (v7 != 0) {
        int32_t v11 = announcer::race_type();
        i8(self + 0x3D7250) = 1;
        int32_t v13 = 0;
        int32_t v14 = 0x3D22E0;
        for (;;) {
            v16 = v13 * 8;
            if (i32(v14) == v11) break;
            v16 = v13 * 8 + 8;
            if (i32(v14 + 8) == v11) break;
            v13 += 2;
            v14 += 0x10;
            if ((uint32_t)v13 >= (uint32_t)0x26) {
                v7 = 0;
                return ret(v7);
            }
        }
        v7 = (i32(v16 + 0x3D22E4) & 0x40) != 0;
        if (v7 != 0) return tail(f_0023E2F8, 0xC, 0, 0, self, 0, 0, 0, 0);
    }
    return ret(v7);
}
DECOMP_PORT(00255FD8, 0)

// AnnouncerWatchLap
static void decomp_00256088(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    int32_t i = 0;
    int32_t driver = call(f_001BBEE8, 0x2560B8, self);
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x2560CC, driver);
    int32_t v23 = announcer::player_count();
    uint64_t v25 = u64(v20 + 0x6C);
    uint64_t v26 = u64(v20 + 0x74);
    uint64_t v27 = u64(v20 + 0x7C);
    u64(frame.sp) = u64(v20 + 0x64);
    u64(frame.sp + 8) = v25;
    u64(frame.sp + 0x10) = v26;
    u64(frame.sp + 0x18) = v27;
    uint64_t v29 = u64(v20 + 0x8C);
    u64(frame.sp + 0x20) = u64(v20 + 0x84);
    u64(frame.sp + 0x28) = v29;
    int32_t v30 = 0;
    if (v23 != 0) {
        for (;;) {
            int32_t v38 = call(f_001D4DA8, 0x256158, i);
            uint64_t v42 = u64(v38 + 8);
            uint64_t v43 = u64(v38 + 0x10);
            uint64_t v44 = u64(v38 + 0x18);
            u64(frame.sp + 0x30) = u64(v38);
            u64(frame.sp + 0x38) = v42;
            u64(frame.sp + 0x40) = v43;
            u64(frame.sp + 0x48) = v44;
            uint64_t v46 = u64(v38 + 0x28);
            u64(frame.sp + 0x50) = u64(v38 + 0x20);
            u64(frame.sp + 0x58) = v46;
            Num r50 = call_f(f_001D4D88, 0x2561C0, i);
            Num r55 = f32(frame.sp + 0x24) - f32(frame.sp + 0x54);
            Num r59 = f32(frame.sp + 0x28) - f32(frame.sp + 0x58);
            Num r61 = f32(frame.sp + 0x2C) - f32(frame.sp + 0x5C);
            Num r65 = r55 * r55 + r59 * r59 + r61 * r61;
            Num r67 = rsqrt(1.0f, r65);
            Num r68 = r61 * r67;
            Num r69 = r55 * r67;
            Num r70 = r59 * r67;
            f32(frame.sp + 0x68) = r68;
            f32(frame.sp + 0x60) = r69;
            f32(frame.sp + 0x64) = r70;
            Num r76 = call_f(f_0039C428, 0x25622C, Num(f32(frame.sp + 0x48) * r69 + f32(frame.sp + 0x4C) * r70 + f32(frame.sp + 0x50) * r68));
            int32_t v79 = announcer::player_count();
            if (r76 < r50 * 0.5f) {
                v30 = 1;
                if (r65 < 3600.0f) break;
                v79 = announcer::player_count();
            }
            ++i;
            v30 = 0;
            if (i >= v79) break;
        }
    }
    return ret(v30);
}
DECOMP_PORT(00256088, 0)

// AnnouncerIsAllowed
static void decomp_00256290(void) {
    Frame frame(0x50);
    int32_t i;
    int32_t j;
    int32_t v53;
    int32_t driver;
    int32_t v10;
    int32_t v28;
    int32_t v47;
    v10 = 1;
    if (call(f_00179888, 0x2562A8) == 0) {
        if (announcer::is_on() != 0) {
            if (announcer::has_referee() == 0) {
                if (announcer::is_race() != 0) {
                    j = 0;
                    if (announcer::player_count() != 0) {
                        for (;;) {
                            driver = call(f_001BBEE8, 0x25635C, u8(j + 0x4A0CE8));
                            v47 = call_at(i32(i32(driver) + 0x10), 0x256370, driver);
                            v53 = announcer::player_count();
                            if (i32(v47 + 0x8C) == 0) {
                                v53 = announcer::player_count();
                                if (i32(v47 + 0x50) == 0) goto L256320;
                            }
                            ++j;
                            if (j >= v53) break;
                        }
                    }
                }
            } else {
                i = 0;
                if (announcer::player_count() != 0) {
                    for (;;) {
                        v28 = announcer::player_count();
                        if (u8(u8(i + 0x4A0CE8) + 0x3D7250) != 1) goto L256320;
                        ++i;
                        if (i >= v28) {
                            v10 = 0;
                            return ret(v10);
                        }
                    }
                }
            }
            v10 = 0;
            return ret(v10);
        }
L256320:
        v10 = 1;
    }
    return ret(v10);
}
DECOMP_PORT(00256290, 0)

// AnnouncerWatchPlaces
static void decomp_002563C0(void) {
    Frame frame(0x1B0);
    int32_t v130;
    int32_t v131;
    int32_t k;
    int32_t v6;
    int32_t i;
    int32_t v136;
    int32_t v142;
    int32_t v143;
    int32_t v145;
    Num r147;
    int32_t v20;
    Num r149;
    int32_t v23;
    int32_t v154;
    int32_t m;
    int32_t v156;
    int32_t v159;
    Num r165;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    Num r167;
    int32_t v43;
    int32_t v172;
    int32_t n;
    int32_t v174;
    int32_t v177;
    int32_t v68;
    int32_t v199;
    int32_t driver;
    int32_t v77;
    int32_t v78;
    int32_t v79;
    int32_t v81;
    int32_t v211;
    int32_t driver2;
    int32_t j;
    int32_t v224;
    int32_t v99;
    int32_t v228;
    Num r101;
    Num r108;
    Num r109;
    Num r113;
    int32_t v120;
    Num r121;
    v6 = 0;
    i = 0;
    if (announcer::car_count() != 0) {
        for (;;) {
            v20 = i + 0xC6C00;
            v23 = announcer::car_count();
            if (u8(v20) != 1) {
                if (call(f_001D9F58, 0x256430, i) != 0) {
                    i8(v20) = 1;
                    i32(0x3D7288) = i;
                    v6 = 1;
                    f32(0x3D728C) = announcer::race_time();
                }
                v23 = announcer::car_count();
            }
            ++i;
            if (i >= v23) break;
        }
    }
    if (v6 != 0) {
        v39 = announcer::race_type();
        v40 = 0;
        v41 = 0x3D22E0;
        for (;;) {
            v43 = v40 * 8;
            if (i32(v41) == v39) break;
            v43 = v40 * 8 + 8;
            if (i32(v41 + 8) == v39) break;
            v40 += 2;
            v41 += 0x10;
            if ((uint32_t)v40 >= (uint32_t)0x26) goto L256524;
        }
        if ((i32(v43 + 0x3D22E4) & 0x40) != 0) {
            call(f_0023E2F8, 0x25651C, 4, 1, 1, i32(0x3D7288), 0, 0, 0, 0);
            announcer::is_silenced() = 0;
        }
    }
L256524:
    v68 = i32(0x40D4F8);
    u64(frame.sp + 0x10) = u64(0x40D4F0);
    i32(frame.sp + 0x18) = v68;
    if (call(f_001DA4E8, 0x256548, kKeep, 0x40D4F0) == 0) {
        v77 = announcer::race_type();
        v78 = 0;
        v79 = 0x3D22E0;
        for (;;) {
            v81 = v78 * 8;
            if (i32(v79) == v77) break;
            v81 = v78 * 8 + 8;
            if (i32(v79 + 8) == v77) break;
            v78 += 2;
            v79 += 0x10;
            if ((uint32_t)v78 >= (uint32_t)0x26) goto L2567F4;
        }
        if ((i32(v81 + 0x3D22E4) & 8) != 0) {
            j = 0;
            if (announcer::player_count() != 0) {
L2565C0:
                for (;;) {
                    v99 = j * 4;
                    r101 = announcer::race_time();
                    if (r101 < f32(v99 + 0x3D7294)) f32(v99 + 0x3D7294) = r101;
                    r108 = call_f(f_0013F958, 0x2565EC);
                    r109 = announcer::race_time();
                    r113 = f32(frame.sp + 0x10);
                    v120 = j + 0x4A0CE8;
                    r121 = r108 - (r109 - f32(v99 + 0x3D7294));
                    if (!(r121 <= r113)) {
                        v143 = 1;
                        v145 = frame.sp + 0x14;
                    } else {
                        v130 = 0;
                        if (r113 < r121 + (r109 - announcer::time_before())) {
                            v131 = announcer::car_count();
                            k = 0;
                            if (0 < v131) {
                                for (;;) {
                                    v136 = u8(k + 0xC6C00);
                                    ++k;
                                    v130 = v136 == 1 ? v130 + 1 : v130;
                                    if (k >= v131) break;
                                }
                            }
                            if (announcer::car_count() - v130 >= 3) {
                                v142 = u8(v120);
                                goto L256798;
                            }
                        }
                        v143 = 1;
                        v145 = frame.sp + 0x14;
                    }
                    for (;;) {
                        r147 = f32(v145);
                        r149 = announcer::race_time();
                        if (r121 <= r147) {
                            if (!(r147 < r121 + (r149 - announcer::time_before()))) {
                                r165 = f32(v145 + 4);
                                goto L256728;
                            }
                            v154 = announcer::car_count();
                            m = 0;
                            v156 = 0;
                            if (v154 != 0) {
                                for (;;) {
                                    v159 = u8(m + 0xC6C00);
                                    ++m;
                                    v156 = v159 == 1 ? v156 + 1 : v156;
                                    if (m >= v154) break;
                                }
                            }
                            if (announcer::car_count() - v156 >= 3) {
                                v142 = u8(v120);
                                break;
                            }
                        }
                        r165 = f32(v145 + 4);
L256728:
                        r167 = announcer::race_time();
                        if (r121 <= r165) {
                            v172 = announcer::car_count();
                            if (r165 < r121 + (r167 - announcer::time_before())) {
                                n = 0;
                                v174 = 0;
                                if (v172 != 0) {
                                    for (;;) {
                                        v177 = u8(n + 0xC6C00);
                                        ++n;
                                        v174 = v177 == 1 ? v174 + 1 : v174;
                                        if (n >= v172) break;
                                    }
                                }
                                v143 += 2;
                                if (announcer::car_count() - v174 < 3) goto L2567CC;
                                v142 = u8(v120);
                                break;
                            }
                        }
                        v143 += 2;
L2567CC:
                        v145 += 8;
                        if ((uint32_t)v143 >= (uint32_t)3) {
                            ++j;
                            if (j < announcer::player_count()) goto L2565C0;
                            goto L2567F4;
                        }
                    }
L256798:
                    i32(0x3D7290) = j;
                    call(f_0023E2F8, 0x2567BC, 5, 0, 1, v142, 0, 0, 0, 0);
                    announcer::is_silenced() = 0;
                    break;
                }
            }
        }
    }
L2567F4:
    v199 = 0x4214;
    if (announcer::race_type() == 0x4214) {
        driver = call(f_001BBEE8, 0x256814, u8(0x4A0CE8));
        v211 = call_at(i32(i32(driver) + 0x10), 0x256828, driver);
        v199 = i32(0x3D7218);
        if (i32(v211) != v199) {
            driver2 = call(f_001BBEE8, 0x256840, u8(0x4A0CE8));
            v224 = call_at(i32(i32(driver2) + 0x10), 0x256854, driver2);
            v228 = i32(v224);
            i32(0x3D7218) = v228;
            v199 = call(f_0023E2F8, 0x256888, 0xB, 1, 1, u8(0x4A0CE8), announcer::lap_count() - v228, 0, 0, 0);
        }
    }
    return ret(v199);
}
DECOMP_PORT(002563C0, kDiffNoResult)

// AnnouncerPickAccident
static void decomp_002568C0(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v260;
    int32_t v5;
    int32_t v7;
    int32_t v135;
    int32_t v9;
    int32_t v136;
    int32_t v137;
    int32_t v12;
    int32_t v139;
    int32_t v18;
    int32_t v23;
    int32_t i;
    int32_t v30;
    int32_t v160;
    Num r161;
    int32_t v34;
    Num r162;
    Num r165;
    int32_t v169;
    int32_t v42;
    int32_t v43;
    int32_t v173;
    int32_t v47;
    int32_t v49;
    int32_t v53;
    int32_t v54;
    int32_t n;
    int32_t v186;
    int32_t v63;
    int32_t roll;
    int32_t v197;
    int32_t j;
    int32_t v198;
    int32_t v199;
    int32_t v75;
    int32_t v204;
    int32_t v81;
    int32_t v85;
    int32_t k;
    int32_t v91;
    int32_t v104;
    int32_t v109;
    int32_t v115;
    int32_t m;
    int32_t v123;
    int32_t v253;
    int32_t v255;
    v5 = 0;
    v7 = 0x14;
    v9 = 0;
    v12 = 0;
    if (i32(self + 0x28) > 0) {
        v18 = v9 * 4;
        for (;;) {
            v23 = i32(0x3D7284);
            i8(i32(i32(self + v18 + 0x2C) + 4) + 0xC6C7F) = v9;
            if (v23 == 0) {
                v30 = v9 + 1;
                v42 = self + v18 + 0x2C;
                v43 = announcer::car_places();
            } else {
                i = 0;
                if (announcer::player_count() == 0) {
                    v30 = v9 + 1;
                    goto L256ADC;
                }
                v30 = v9 + 1;
                for (;;) {
                    v34 = announcer::player_count();
                    if (u8(i + 0x4A0CE8) == v9) {
                        v42 = self + v18 + 0x2C;
                        v43 = announcer::car_places();
                        break;
                    }
                    ++i;
                    if (i >= v34) goto L256ADC;
                }
            }
            v47 = i32(v42);
            v49 = i32(v47 + 4);
            v53 = self + v18 + 0x2C;
            if (v49 >= u8(v43 + v9)) goto L256AE0;
            v54 = announcer::car_places();
            if (v12 != 0) goto L256AE4;
            v63 = u8(i32(0x3D22C8) + v9) - v49;
            if ((announcer::race_type() & 0x20000) != 0) {
                v53 = self + v18 + 0x2C;
                if (i32(v47 + 0x88) == 2) goto L256AE0;
            }
            j = 0;
            if (v12 < announcer::player_count()) {
                for (;;) {
                    v75 = announcer::player_count();
                    if (u8(j + 0x4A0CE8) == v9) {
                        v7 = v9;
                        goto L256A78;
                    }
                    ++j;
                    if (j >= v75) break;
                }
            }
            v81 = self + v18 + 0x2C;
            if (v5 >= v63) goto L256A7C;
            v85 = announcer::player_count();
            if (i32(i32(v81) + 4) != 1) goto L256A80;
            v7 = v9;
L256A78:
            v5 = v63;
L256A7C:
            v85 = announcer::player_count();
L256A80:
            k = 0;
            if (v85 != 0) {
                for (;;) {
                    v91 = announcer::player_count();
                    if (u8(k + 0x4A0CE8) == v9) {
                        v53 = self + v18 + 0x2C;
                        if (i32(i32(self + v18 + 0x2C) + 4) != 1) goto L256AE0;
                        v5 = v63;
                        v7 = v9;
                        v12 = 1;
                        break;
                    }
                    ++k;
                    if (k >= v91) break;
                }
            }
L256ADC:
            v53 = self + v18 + 0x2C;
L256AE0:
            v54 = announcer::car_places();
L256AE4:
            v104 = v9 + 0xC6E30;
            i8(v54 + v9) = u8(i32(v53) + 4);
            v109 = u8(announcer::car_places() + v9);
            if ((uint32_t)v109 < (uint32_t)u8(v104)) i8(v104) = v109;
            v9 = v30;
            v18 = v9 * 4;
            if (v9 >= i32(self + 0x28)) break;
        }
    }
    v115 = v7 < 0x14;
    if (i32(0x3D7284) != 0 && v12 == 0) {
        m = 0;
        if (announcer::player_count() == 0) goto L256C2C;
        for (;;) {
            v123 = announcer::player_count();
            if (u8(m + 0x4A0CE8) == v7) {
                v115 = v7 < 0x14;
                break;
            }
            ++m;
            if (m >= v123) goto L256C2C;
        }
    }
    if (v115 != 0) {
        v135 = announcer::race_type();
        v136 = 0;
        v137 = 0x3D22E0;
        for (;;) {
            v139 = v136 * 8;
            if (i32(v137) == v135) break;
            v139 = v136 * 8 + 8;
            if (i32(v137 + 8) == v135) break;
            v136 += 2;
            v137 += 0x10;
            if ((uint32_t)v136 >= (uint32_t)0x26) goto L256C2C;
        }
        if ((i32(v139 + 0x3D22E4) & 4) != 0) call(f_00255CA0, 0x256C2C, v7, u8(announcer::car_places() + v7));
    }
L256C2C:
    v160 = 0x4A0000;
    if (i32(0x3D7284) != 0) {
        r161 = f32(0x3D727C);
        r162 = f32(v160 + 0xCCC);
        r165 = r162 - r161;
        v160 = 0x3D0000;
        if (0.75f < r165 || r162 < r161) {
            v169 = i32(0x3D7270);
            v173 = u8(i32(v160 + 0x22C4) + v169);
            v160 = 0x3D7270;
            if (i32(0x3D7278) >= v173) {
                if (r165 < 6.0f) {
                    if (v173 == 1) {
                        n = 0;
                        if (announcer::player_count() != 0) {
                            for (;;) {
                                v186 = announcer::player_count();
                                if (u8(n + 0x4A0CE8) == v169) {
                                    roll = call(f_0012F4F0, 0x256D04, 5, 3);
                                    v197 = announcer::player_count();
                                    if (roll != 1) {
                                        v198 = 0;
                                        v199 = i32(0x3D7270);
                                        if (v197 != 0) {
                                            for (;;) {
                                                v204 = announcer::player_count();
                                                if (u8(v198 + 0x4A0CE8) == v199) goto L256D54;
                                                ++v198;
                                                if (v198 >= v204) break;
                                            }
                                        }
                                        v160 = 0x3D7270;
                                        goto L256E90;
                                    }
L256D54:
                                    if (!(call_f(f_0012EDC0, 0x256D5C, 0) < 0.1f)) {
                                        v160 = 0;
                                        return ret(v160);
                                    }
                                    v160 = 0x3D7270;
                                    if (announcer::is_silenced() == 0) return ret(v160);
                                    call(f_0023E2F8, 0x256DB8, 0, 1, 0, i32(0x3D7270), i32(v160 + 4), 0, 0, 0);
                                    announcer::is_silenced() = 0;
                                    i32(0x3D7238) = i32(0x3D7238) + 1;
                                    goto L256E8C;
                                }
                                ++n;
                                if (n >= v186) break;
                            }
                        }
                    }
                    if (call_f(f_0012EDC0, 0x256DE0, 0) < 0.1f) {
                        v253 = i32(0x3D7270);
                        v255 = 0;
                        if (announcer::player_count() != 0) {
                            for (;;) {
                                v260 = announcer::player_count();
                                if (u8(v255 + 0x4A0CE8) == v253) {
                                    v160 = 0x3D7270;
                                    if (call(f_0012F4F0, 0x256E5C, 5, 3) != 1) goto L256E90;
                                    call(f_0023E2F8, 0x256E8C, 0, 0, 0, i32(0x3D7270), i32(v160 + 4), 0, 0, 0);
                                    break;
                                }
                                ++v255;
                                if (v255 >= v260) break;
                            }
                        }
                    }
                }
L256E8C:
                v160 = 0x3D7270;
            }
L256E90:
            i32(v160 + 0x14) = 0;
        }
    }
    return ret(v160);
}
DECOMP_PORT(002568C0, kDiffNoResult)

// AnnouncerWatchLeader
static void decomp_00256EB0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v6 = u8(0xC6C80);
    int32_t v7 = i32(0x3D7248);
    if (v7 != v6) {
        i32(0x3D7248) = v6;
        v7 = v6;
        i32(0x3D7244) = 0;
    }
    int32_t v16 = announcer::leader_lap();
    int32_t v17 = i32(i32(self + v7 * 4 + 0x2C));
    int32_t v18 = 0 < v17;
    int32_t v19 = v18 != 0 ? v17 : 1;
    announcer::leader_lap() = v19;
    if (announcer::is_race() != 0) {
        v18 = v16 < v19;
        if (v18 != 0) {
            int32_t v21 = i32(self + 4);
            if (v21 < v19) {
                int32_t i = 0;
                if (announcer::player_count() != 0) {
                    for (;;) {
                        int32_t v54 = announcer::player_count();
                        if (u8(i + 0x4A0CE8) == v7) {
                            v18 = 1;
                            return ret(v18);
                        }
                        ++i;
                        if (i >= v54) break;
                    }
                }
                return tail(frame, f_0023E2F8, 0xA, 1, 1, i32(0x3D7248), 0, 0, 0, 0);
            }
            int32_t v25 = announcer::lap_count();
            if (v21 - v19 + 1 < v25 - v19) {
                announcer::laps_to_go() = v21 - v19 + 1;
                announcer::leader_lap() = v25 - (v21 - v19 + 1);
            }
            v18 = announcer::leader_lap() < 2;
            if (v18 == 0) {
                if (v21 - v19 != 4) {
                    v18 = v21 - v19 + 1 < 3;
                    if (v21 - v19 + 1 >= 6) {
                        v18 = 0xA;
                        if (v21 - v19 != 9) return ret(v18);
                    } else if (v18 == 0 || v21 - v19 + 1 <= 0) return ret(v18);
                }
                v18 = call(f_0023E2F8, 0x256FB8, 0xB, 1, 1, v7, v21 - v19 + 1, 0, 0, 0);
            }
        }
    }
    return ret(v18);
}
DECOMP_PORT(00256EB0, kDiffNoResult)

// AnnouncerStopSentenceJump
static void decomp_00257048(void) {
    return tail(f_0023E2C8);
}
DECOMP_PORT(00257048, 0)

// AnnouncerRaceBegin
static void decomp_00257050(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v30;
    int32_t v31;
    int32_t v159;
    int32_t v41;
    Num r44;
    int32_t v48;
    int32_t v58;
    int32_t v59;
    int32_t v60;
    int32_t v61;
    int32_t v65;
    int32_t v67;
    int32_t v79;
    f32(frame.sp) = 1.0f;
    call(f_00137940, 0x257090, 4, 0x40D500 /* "spotter_volume" */, frame.sp);
    call(f_0012ED68, 0x25709C, 0, Num(f32(frame.sp)));
    call(f_003A5FD0, 0x2570AC, 0x4A0CA4, 0, 4);
    v30 = i32(self + 0x14);
    v31 = 0;
    announcer::race_type() = v30;
    if ((v30 & 0x100) != 0) v31 = v30 != 0x2B02;
    i32(0x4A0CB0) = (v30 >> 0x18) & 1;
    announcer::is_race() = v31;
    announcer::has_referee() = (v30 >> 9) & 1;
    v41 = call(f_002E6AE8, 0x2570F4);
    r44 = f32(frame.sp);
    if (v41 == 0) {
        call(f_002E6AD0, 0x257104);
        r44 = f32(frame.sp);
    }
    v48 = 0;
    if (call(f_002E6AE8, 0x257110) != 0) {
        v48 = 1;
    } else if (call(f_002E6AD0, 0x257120) != 0) v48 = 1;
    v58 = announcer::race_type();
    v59 = 0x3D22E0;
    v60 = 0;
    v61 = 0;
    for (;;) {
        if (i32(v59) == v58) {
            v65 = i32(v59 + 4) & 1;
            break;
        }
        v67 = v59 + 8;
        if (i32(v59 + 8) == v58) {
            v65 = i32(v67 + 4) & 1;
            break;
        }
        v61 += 2;
        v59 += 0x10;
        if ((uint32_t)v61 >= (uint32_t)0x26) goto L2571D4;
    }
    if (v65 != 0 && call(f_002E2D28, 0x257198) == 0 && v48 == 0) {
        v79 = 0;
        if (abs(r44) <= 1.1920929e-07f) v79 = 1;
        v60 = v79 ^ 1;
    }
L2571D4:
    i32(0x3D22B8) = v60;
    f32(0x3D22C0) = call_f(f_0012F3C8, 0x2571EC, 5, Num(0.0f), Num(3.0f)) + 7.5f;
    call(f_003A5FD0, 0x257214, 0x3D7238, 0, 0x30);
    announcer::car_places() = 0xC6D10;  // the places of every car, in the larger tables
    i32(0x3D22C8) = 0xC6DA0;
    call(f_003A5FD0, 0x257228, 0xC6C80, 0, 0x80);
    call(f_003A5FD0, 0x25723C, 0xC6D10, 0, 0x80);
    call(f_003A5FD0, 0x257250, 0xC6DA0, 0, 0x80);
    call(f_003A5FD0, 0x257264, 0x4A0D58, 0, 0x850);
    call(f_003A5FD0, 0x257278, 0x3D7270, 0, 0x18);
    call(f_003A5FD0, 0x25728C, 0x3D7288, 0, 0x1C);
    call(f_00266568, 0x257298, i32(0x3D2420));
    announcer::has_eve_drivers() = 0;
    call(f_00120D10, 0x2572A8, 0x496750);
    announcer::has_eve_drivers() = 1;
    call(f_0023EE48, 0x2572B4);
    v159 = call(f_0023BF38, 0x2572C0, 0x40D510 /* "announcer" */);
    i32(0x4A0CA0) = v159;
    return ret(v159);
}
DECOMP_PORT(00257050, kDiffNoResult)

// AnnouncerRaceEnd
static void decomp_002572E8(void) {
    Frame frame(0x10);
    call(f_0023E2C8, 0x2572F8);
    return tail(frame, f_0023BDE0, 0x4A0CA0);
}
DECOMP_PORT(002572E8, kDiffNoResult)

// AnnouncerRaceReset
static void decomp_00257310(void) {
    Frame frame(0x70);
    call(f_002042B8, 0x257340);
    i32(0x4A0CC0) = 0;
    Num r22 = f32(0x4A0CC0);
    i32(0x4A0CC8) = 0;
    announcer::race_time() = r22;
    i32(0x4A0CC4) = 0;
    f32(0x4A0CDC) = 999.0f;
    announcer::time_before() = r22;
    Num chance = call_f(f_0012F3C8, 0x257390, 5, r22, Num(3.0f));
    i32(0x4A0CBC) = 0;
    f32(0x3D22C0) = chance + 7.5f;
    f32(0x4A0CD4) = -999.0f;
    i8(0x4A0CEC) = 0;
    i32(0x3D22BC) = 0;
    announcer::last_event_time() = -999.0f;
    i32(0x4A0CD8) = 0;
    for (int32_t car = 0; car < 128; ++car) i8(0xC6C00 + car) = 0;  // accident flags
    call(f_003A5FD0, 0x2573F0, 0x3D7238, 0, 0x30);
    call(f_003A5FD0, 0x257404, 0x4A0CE0, 0, 4);
    i8(0x4A0CED) = call(f_001BC348, 0x25740C);
    int32_t v61 = call(f_001BC2B0, 0x257414);
    announcer::is_silenced() = 1;
    announcer::lap_count() = v61;
    call(f_002657C8, 0x257434, 0x3D2428);
    i32(0x3D6034) = 0;
    f32(0x3D602C) = announcer::race_time();
    int32_t v80 = 0;
    for (;;) {
        int32_t v84 = v80 + 1;
        i8(i32(0x3D22C8) + v80) = 0;
        int32_t v88 = v80 + 2;
        int32_t v92 = v80 + 3;
        int32_t v96 = v80 + 4;
        i8(announcer::car_places() + v80) = 0;
        i8(v80 + 0xC6C80) = 0;
        int32_t v99 = i32(0x3D22C8);
        i8(v80 + 0xC6E30) = 0x7F;
        v80 += 5;
        i8(v99 + v84) = 0;
        i8(announcer::car_places() + v84) = 0;
        i8(v84 + 0xC6C80) = 0;
        int32_t v105 = i32(0x3D22C8);
        i8(v84 + 0xC6E30) = 0x7F;
        i8(v105 + v88) = 0;
        i8(announcer::car_places() + v88) = 0;
        i8(v88 + 0xC6C80) = 0;
        int32_t v109 = i32(0x3D22C8);
        i8(v88 + 0xC6E30) = 0x7F;
        i8(v109 + v92) = 0;
        i8(announcer::car_places() + v92) = 0;
        i8(v92 + 0xC6C80) = 0;
        int32_t v113 = i32(0x3D22C8);
        i8(v92 + 0xC6E30) = 0x7F;
        i8(v113 + v96) = 0;
        i8(announcer::car_places() + v96) = 0;
        i8(v96 + 0xC6C80) = 0;
        i8(v96 + 0xC6E30) = 0x7F;
        if (v80 >= 0x80) {
            i32(0x3D7270) = 0x14;
            i32(0x3D727C) = 0;
            f32(0x3D22CC) = -0.75f;
            i32(0x3D7274) = 0x14;
            i32(0x3D7284) = 0;
            i32(0x3D7278) = 0;
            call(f_00255C60, 0x25757C);
            call(f_0023EE48, 0x257584);
            int32_t v133 = 0x1450;
            int32_t v135 = i32(0x3D2420) + 0xA2EC;
            for (;;) {
                f32(v135) = -9999.0f;
                v133 -= 7;
                f32(v135 - 4) = -9999.0f;
                f32(v135 - 8) = -9999.0f;
                f32(v135 - 0xC) = -9999.0f;
                f32(v135 - 0x10) = -9999.0f;
                f32(v135 - 0x14) = -9999.0f;
                f32(v135 - 0x18) = -9999.0f;
                v135 -= 0x1C;
                if (v133 < 0) {
                    call(f_0023BD58, 0x2575E4, i32(0x4A0CA0), Num(1.0f));
                    int32_t v145 = 0;
                    if (i32(0x3D22B8) != 0) v145 = call(f_00203238, 0x2575FC) == 0;
                    announcer::is_on() = v145;
                    return ret(0x3D0000);
                }
            }
        }
    }
}
DECOMP_PORT(00257310, kDiffNoResult)

// AnnouncerTell
static void decomp_00257BB8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t driver;
    int32_t v72;
    int32_t i;
    Num r79;
    int32_t contest_car;
    int32_t v19;
    int32_t v84;
    int32_t v23;
    int32_t v56;
    v19 = (uint32_t)self < (uint32_t)0xF;
    if (call(f_00256290, 0x257BE4) == 0) {
        v19 = (uint32_t)self < (uint32_t)0xF;
        if (self != 3) {
            if (self != 0) return ret(v19);
            v19 = (uint32_t)self < (uint32_t)0xF;
        }
    }
    v23 = v19 == 0;
    v19 = 0x410000;
    if (v23 == 0) {
        v19 -= 0x2A90;
        if (self == 0) {
            call(f_002DE1F8, 0x257C2C);
            v19 = 1;
            i32(0x4A0CBC) = 1;
        } else {
            if (self == 3) {
                v19 = 0x4A0000;
                if (announcer::is_race() != 0) v19 = call(f_0023E2F8, 0x257C6C, 0xA, 1, 1, b, 0, 0, 0, 0);
            } else {
                if (self == 0xA) {
                    v19 = call(f_00255D88, 0x257C84, b, c, x0);
                } else {
                    if (self == 0xB) {
                        contest_car = call(f_001BBED0, 0x257C9C, b);
                        v56 = call_at(i32(i32(contest_car) + 0x1C), 0x257CB0, contest_car);
                        v19 = call(f_002DD128, 0x257CBC, i32(v56 + 0x1E0), 0);
                        if (v19 != 0) {
                            driver = call(f_001BBEE8, 0x257CCC, b);
                            v72 = call_at(i32(i32(driver) + 0x1C), 0x257CE0, driver);
                            i = 0;
                            r79 = x0 / f32(v72 + 0xC0);
                            if (announcer::player_count() != 0) {
                                for (;;) {
                                    v84 = announcer::player_count();
                                    if (u8(i + 0x4A0CE8) == b) goto L257D4C;
                                    ++i;
                                    if (i >= v84) break;
                                }
                            }
                            v19 = 0;
                            if (!(1.33f < r79)) return ret(v19);
L257D4C:
                            v19 = call(f_00265990, 0x257D64, 0x3D2428, 0xB, b, -1, r79);
                        }
                    } else if (self == 0xC) {
                        v19 = call(f_00255FD8, 0x257D74, b);
                    } else if (self == 0xD) {
                        v19 = 0x3D0000;
                        i32(0x3D72A8) = b;
                        i32(0x3D72AC) = 1;
                        i32(0x3D72B0) = 0;
                    } else if (self == 0xE) {
                        i32(0x3D72B4) = b;
                        i32(0x3D72B0) = i32(0x3D72B0) + 1;
                        v19 = call(f_0023E2F8, 0x257DD4, 0xF, 0, 0, 0, 0, 0, 0, 0);
                    }
                }
            }
        }
    }
    return ret(v19);
}
DECOMP_PORT(00257BB8, 0)

// AccidentListStaticEnd
static void decomp_00257DF0(void) {
    return tail(f_002665A0, 0x496938, 2);
}
DECOMP_PORT(00257DF0, 0)

// AnnouncerStaticInit
static void decomp_00257E00(void) {
    Frame frame(0x10);
    call(f_00119290, 0x257E14, 0x4A0C98);
    Num r10 = f32(0x3F0FF4);
    f32(0x4A0C90) = r10;
    f32(0x4A0C94) = r10;
    return ret_f(r10, 0x4A0000);
}
DECOMP_PORT(00257E00, kDiffFloatRet)

// SwapWords
static void decomp_00257E38(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v1 = i32(b);
    int32_t v3 = i32(self);
    i32(self) = v1;
    i32(b) = v3;
    return ret(v1);
}
DECOMP_PORT(00257E38, kDiffNoResult)

// SwapEvents
static void decomp_00257E50(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v4 = u64(self + 8);
    uint64_t v5 = u64(self + 0x10);
    uint64_t v6 = u64(self + 0x18);
    u64(frame.sp) = u64(self);
    u64(frame.sp + 8) = v4;
    u64(frame.sp + 0x10) = v5;
    u64(frame.sp + 0x18) = v6;
    uint64_t v8 = u64(self + 0x28);
    u64(frame.sp + 0x20) = u64(self + 0x20);
    u64(frame.sp + 0x28) = v8;
    uint64_t v11 = u64(b + 8);
    uint64_t v12 = u64(b + 0x10);
    uint64_t v13 = u64(b + 0x18);
    u64(self) = u64(b);
    u64(self + 8) = v11;
    u64(self + 0x10) = v12;
    u64(self + 0x18) = v13;
    uint64_t v15 = u64(b + 0x28);
    u64(self + 0x20) = u64(b + 0x20);
    u64(self + 0x28) = v15;
    uint64_t v17 = u64(frame.sp + 8);
    uint64_t v18 = u64(frame.sp + 0x10);
    uint64_t v19 = u64(frame.sp + 0x18);
    u64(b) = u64(frame.sp);
    u64(b + 8) = v17;
    u64(b + 0x10) = v18;
    u64(b + 0x18) = v19;
    uint64_t v20 = u64(frame.sp + 0x20);
    uint64_t v21 = u64(frame.sp + 0x28);
    u64(b + 0x20) = v20;
    u64(b + 0x28) = v21;
    return ret(v20);
}
DECOMP_PORT(00257E50, kDiffNoResult)

// AnnouncerIsGateRace
static void decomp_00257F80(void) {
    Frame frame(0x40);
    const Num x0 = arg_f(0);
    int32_t v24;
    int32_t v26;
    int32_t v29;
    int32_t v4 = 0;
    if (call(f_002E6AE8, 0x257FA0) != 0) {
        v4 = 1;
    } else if (call(f_002E6AD0, 0x257FB0) != 0) v4 = 1;
    int32_t v18 = announcer::race_type();
    int32_t v19 = 0x3D22E0;
    int32_t v21 = 0;
    for (;;) {
        if (i32(v19) == v18) {
            v24 = i32(v19 + 4) & 1;
            break;
        }
        v26 = v19 + 8;
        if (i32(v19 + 8) == v18) {
            v24 = i32(v26 + 4) & 1;
            break;
        }
        v21 += 2;
        v19 += 0x10;
        if ((uint32_t)v21 >= (uint32_t)0x26) {
            v29 = 0;
            return ret(v29);
        }
    }
    v29 = 0;
    if (v24 != 0) {
        v29 = 0;
        if (call(f_002E2D28, 0x258028) == 0 && v4 == 0) {
            int32_t v39 = 0;
            if (abs(x0) <= 1.1920929e-07f) v39 = 1;
            v29 = v39 ^ 1;
        }
    }
    return ret(v29);
}
DECOMP_PORT(00257F80, 0)

// AnnouncerCarWasOut
static void decomp_00258080(void) {
    const int32_t self = arg(0);
    return ret(u8(self + 0x3D7250) == 1);
}
DECOMP_PORT(00258080, 0)

// AnnounceNode1043Say
static void decomp_002580A0(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D3C8);
    uint64_t v10 = u64(0x40D3D0);
    u64(frame.sp) = u64(0x40D3C0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40D3E0);
    uint64_t v13 = u64(0x40D3E8);
    u64(frame.sp + 0x18) = u64(0x40D3D8);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40D3F8);
    u64(frame.sp + 0x30) = u64(0x40D3F0);
    u64(frame.sp + 0x38) = v15;
    if (v6 == 0) {
        v17 = 0x3D7220;
    } else {
        v17 = 0x4A15A8;
    }
    uint64_t v20 = u64(v17 + 8);
    uint64_t v21 = u64(v17 + 0x10);
    u64(frame.sp + 0x40) = u64(v17);
    u64(frame.sp + 0x48) = v20;
    u64(frame.sp + 0x50) = v21;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x2581D4, frame.sp, 2, frame.sp + 0x80);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(002580A0, 0)

// AnnounceNode1041Say
static void decomp_00258208(void) {
    Frame frame(0x100);
    int32_t v28;
    int32_t v3 = 0x40D360;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40D3C0) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x60) = u64(v28);
            u64(frame.sp + 0x68) = v31;
            u64(frame.sp + 0x70) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x258380, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00258208, 0)

// AnnounceNode1033Say
static void decomp_002583B8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D348);
    uint64_t v10 = u64(0x40D350);
    u64(frame.sp) = u64(0x40D340);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D358);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x2584AC, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(002583B8, 0)

// AnnounceNode1032Check
static void decomp_002584E0(void) {
    Frame frame(0x30);
    int32_t v19;
    int32_t v26;
    int32_t v11;
    int32_t v6;
    v6 = call(f_00120C50, 0x2584F8);
    v11 = call(f_00120CE0, 0x258504, v6 + 1);
    if (call(f_002DE250, 0x25850C) != 0) {
        v19 = call(f_00125388, 0x25851C, v11);
        if (i32(v19 + 8) == 0x42119) {
            v26 = 0x409;
            goto L258540;
        }
    }
    v26 = 0x2F2;
L258540:
    announcer::node() = v26;
    return ret(v26);
}
DECOMP_PORT(002584E0, 0)

// AnnounceNode1031Say
static void decomp_00258558(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D328);
    uint64_t v10 = u64(0x40D330);
    u64(frame.sp) = u64(0x40D320);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D338);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25864C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00258558, 0)

// AnnounceNode1030Check
static void decomp_00258680(void) {
    Frame frame(0x30);
    int32_t v19;
    int32_t v26;
    int32_t v11;
    int32_t v6;
    v6 = call(f_00120C50, 0x258698);
    v11 = call(f_00120CE0, 0x2586A4, v6 + 1);
    if (call(f_002DE250, 0x2586AC) != 0) {
        v19 = call(f_00125388, 0x2586BC, v11);
        if (i32(v19 + 8) == 0x8882213) {
            v26 = 0x407;
            goto L2586E0;
        }
    }
    v26 = 0x408;
L2586E0:
    announcer::node() = v26;
    return ret(v26);
}
DECOMP_PORT(00258680, 0)

// AnnounceNode1029Say
static void decomp_002586F8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D308);
    uint64_t v10 = u64(0x40D310);
    u64(frame.sp) = u64(0x40D300);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D318);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x2587EC, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(002586F8, 0)

// AnnounceNode1028Check
static void decomp_00258820(void) {
    Frame frame(0x30);
    int32_t v25;
    int32_t v10;
    int32_t v18;
    int32_t v6;
    v6 = call(f_00120C50, 0x258838);
    v10 = call(f_00120CE0, 0x258840, v6 + 1);
    if (call(f_002DE250, 0x258848) != 0) {
        v18 = call(f_00125388, 0x258858, v10);
        if (i32(v18 + 8) == 0x11F) {
            v25 = 0x405;
            goto L25887C;
        }
    }
    v25 = 0x406;
L25887C:
    announcer::node() = v25;
    return ret(v25);
}
DECOMP_PORT(00258820, 0)

// AnnounceNode1027Say
static void decomp_00258898(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D2E8);
    uint64_t v10 = u64(0x40D2F0);
    u64(frame.sp) = u64(0x40D2E0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D2F8);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25898C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00258898, 0)

// AnnounceNode1026Check
static void decomp_002589C0(void) {
    Frame frame(0x30);
    int32_t v19;
    int32_t v26;
    int32_t v11;
    int32_t v6;
    v6 = call(f_00120C50, 0x2589D8);
    v11 = call(f_00120CE0, 0x2589E4, v6 + 1);
    if (call(f_002DE250, 0x2589EC) != 0) {
        v19 = call(f_00125388, 0x2589FC, v11);
        if (i32(v19 + 8) == 0x8000217) {
            v26 = 0x403;
            goto L258A20;
        }
    }
    v26 = 0x404;
L258A20:
    announcer::node() = v26;
    return ret(v26);
}
DECOMP_PORT(002589C0, 0)

// AnnounceNode1025Say
static void decomp_00258A38(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D2C8);
    uint64_t v10 = u64(0x40D2D0);
    u64(frame.sp) = u64(0x40D2C0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D2D8);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x258B2C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00258A38, 0)

// AnnounceNode1024Check
static void decomp_00258B60(void) {
    Frame frame(0x30);
    int32_t v19;
    int32_t v26;
    int32_t v11;
    int32_t v6;
    v6 = call(f_00120C50, 0x258B78);
    v11 = call(f_00120CE0, 0x258B84, v6 + 1);
    if (call(f_002DE250, 0x258B8C) != 0) {
        v19 = call(f_00125388, 0x258B9C, v11);
        if (i32(v19 + 8) == 0x402112) {
            v26 = 0x401;
            goto L258BC0;
        }
    }
    v26 = 0x402;
L258BC0:
    announcer::node() = v26;
    return ret(v26);
}
DECOMP_PORT(00258B60, 0)

// AnnounceNode1023Say
static void decomp_00258BD8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D2A8);
    uint64_t v10 = u64(0x40D2B0);
    u64(frame.sp) = u64(0x40D2A0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D2B8);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x258CCC, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00258BD8, 0)

// AnnounceNode1022Check
static void decomp_00258D00(void) {
    Frame frame(0x30);
    int32_t v19;
    int32_t v26;
    int32_t v11;
    int32_t v6;
    v6 = call(f_00120C50, 0x258D18);
    v11 = call(f_00120CE0, 0x258D24, v6 + 1);
    if (call(f_002DE250, 0x258D2C) != 0) {
        v19 = call(f_00125388, 0x258D3C, v11);
        if (i32(v19 + 8) == 0x1210A) {
            v26 = 0x3FF;
            goto L258D60;
        }
    }
    v26 = 0x400;
L258D60:
    announcer::node() = v26;
    return ret(v26);
}
DECOMP_PORT(00258D00, 0)

// AnnounceNode1021Say
static void decomp_00258D78(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D288);
    uint64_t v10 = u64(0x40D290);
    u64(frame.sp) = u64(0x40D280);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D298);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x258E6C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00258D78, 0)

// AnnounceNode1020Check
static void decomp_00258EA0(void) {
    Frame frame(0x30);
    int32_t v19;
    int32_t v26;
    int32_t v11;
    int32_t v6;
    v6 = call(f_00120C50, 0x258EB8);
    v11 = call(f_00120CE0, 0x258EC4, v6 + 1);
    if (call(f_002DE250, 0x258ECC) != 0) {
        v19 = call(f_00125388, 0x258EDC, v11);
        if (i32(v19 + 8) == 0x2210C) {
            v26 = 0x3FD;
            goto L258F00;
        }
    }
    v26 = 0x3FE;
L258F00:
    announcer::node() = v26;
    return ret(v26);
}
DECOMP_PORT(00258EA0, 0)

// AnnounceNode1019Say
static void decomp_00258F18(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D268);
    uint64_t v10 = u64(0x40D270);
    u64(frame.sp) = u64(0x40D260);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D278);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25900C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00258F18, 0)

// AnnounceNode1018Check
static void decomp_00259040(void) {
    Frame frame(0x30);
    int32_t v25;
    int32_t v10;
    int32_t v18;
    int32_t v6;
    v6 = call(f_00120C50, 0x259058);
    v10 = call(f_00120CE0, 0x259060, v6 + 1);
    if (call(f_002DE250, 0x259068) != 0) {
        v18 = call(f_00125388, 0x259078, v10);
        if (i32(v18 + 8) == 0x2B02) {
            v25 = 0x3FB;
            goto L25909C;
        }
    }
    v25 = 0x3FC;
L25909C:
    announcer::node() = v25;
    return ret(v25);
}
DECOMP_PORT(00259040, 0)

// AnnounceNode1017Say
static void decomp_002590B8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D248);
    uint64_t v10 = u64(0x40D250);
    u64(frame.sp) = u64(0x40D240);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D258);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x2591AC, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(002590B8, 0)

// AnnounceNode1016Check
static void decomp_002591E0(void) {
    Frame frame(0x30);
    int32_t v19;
    int32_t v26;
    int32_t v11;
    int32_t v6;
    v6 = call(f_00120C50, 0x2591F8);
    v11 = call(f_00120CE0, 0x259204, v6 + 1);
    if (call(f_002DE250, 0x25920C) != 0) {
        v19 = call(f_00125388, 0x25921C, v11);
        if (i32(v19 + 8) == 0x9002223) {
            v26 = 0x3F9;
            goto L259240;
        }
    }
    v26 = 0x3FA;
L259240:
    announcer::node() = v26;
    return ret(v26);
}
DECOMP_PORT(002591E0, 0)

// AnnounceNode1015Say
static void decomp_00259258(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D228);
    uint64_t v10 = u64(0x40D230);
    u64(frame.sp) = u64(0x40D220);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D238);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25934C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00259258, 0)

// AnnounceNode1014Check
static void decomp_00259380(void) {
    Frame frame(0x30);
    int32_t v19;
    int32_t v26;
    int32_t v11;
    int32_t v6;
    v6 = call(f_00120C50, 0x259398);
    v11 = call(f_00120CE0, 0x2593A4, v6 + 1);
    if (call(f_002DE250, 0x2593AC) != 0) {
        v19 = call(f_00125388, 0x2593BC, v11);
        if (i32(v19 + 8) == 0x880421A) {
            v26 = 0x3F7;
            goto L2593E0;
        }
    }
    v26 = 0x3F8;
L2593E0:
    announcer::node() = v26;
    return ret(v26);
}
DECOMP_PORT(00259380, 0)

// AnnounceNode1013Say
static void decomp_002593F8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D208);
    uint64_t v10 = u64(0x40D210);
    u64(frame.sp) = u64(0x40D200);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D218);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x2594EC, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(002593F8, 0)

// AnnounceNode1012Check
static void decomp_00259520(void) {
    Frame frame(0x30);
    int32_t v25;
    int32_t v10;
    int32_t v18;
    int32_t v6;
    v6 = call(f_00120C50, 0x259538);
    v10 = call(f_00120CE0, 0x259540, v6 + 1);
    if (call(f_002DE250, 0x259548) != 0) {
        v18 = call(f_00125388, 0x259558, v10);
        if (i32(v18 + 8) == 0x4214) {
            v25 = 0x3F5;
            goto L25957C;
        }
    }
    v25 = 0x3F6;
L25957C:
    announcer::node() = v25;
    return ret(v25);
}
DECOMP_PORT(00259520, 0)

// AnnounceNode1011Say
static void decomp_00259598(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D1E8);
    uint64_t v10 = u64(0x40D1F0);
    u64(frame.sp) = u64(0x40D1E0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D1F8);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25968C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00259598, 0)

// AnnounceNode1009Say
static void decomp_002596C0(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D1C8);
    uint64_t v10 = u64(0x40D1D0);
    u64(frame.sp) = u64(0x40D1C0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D1D8);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x2597B4, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(002596C0, 0)

// AnnounceNode1008Check
static void decomp_002597E8(void) {
    Frame frame(0x30);
    int32_t v49;
    int32_t v19;
    int32_t v35;
    int32_t v6;
    int32_t v43;
    int32_t v11;
    int32_t v30;
    v6 = call(f_00120C50, 0x259800);
    v11 = call(f_00120CE0, 0x25980C, v6 + 1);
    if (call(f_002DE250, 0x259814) != 0) {
        v19 = call(f_00125388, 0x259824, v11);
        if (i32(v19 + 8) == 0x18882201) goto L259880;
    }
    v30 = call(f_00120C50, 0x259844);
    v35 = call(f_00120CE0, 0x259850, v30 + 1);
    if (call(f_002DE250, 0x259858) != 0) {
        v43 = call(f_00125388, 0x259868, v35);
        if (i32(v43 + 8) == 0x1880221E) goto L259880;
    }
    v49 = 0x3F2;
    goto L25988C;
L259880:
    v49 = 0x3F1;
L25988C:
    announcer::node() = v49;
    return ret(v49);
}
DECOMP_PORT(002597E8, 0)

// AnnounceNode1007Say
static void decomp_002598A8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D1A8);
    uint64_t v10 = u64(0x40D1B0);
    u64(frame.sp) = u64(0x40D1A0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D1B8);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25999C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(002598A8, 0)

// AnnounceNode1006Check
static void decomp_002599D0(void) {
    Frame frame(0x30);
    int32_t v25;
    int32_t v10;
    int32_t v18;
    int32_t v6;
    v6 = call(f_00120C50, 0x2599E8);
    v10 = call(f_00120CE0, 0x2599F0, v6 + 1);
    if (call(f_002DE250, 0x2599F8) != 0) {
        v18 = call(f_00125388, 0x259A08, v10);
        if (i32(v18 + 8) == 0x210E) {
            v25 = 0x3EF;
            goto L259A2C;
        }
    }
    v25 = 0x3F0;
L259A2C:
    announcer::node() = v25;
    return ret(v25);
}
DECOMP_PORT(002599D0, 0)

// AnnounceNode1005Say
static void decomp_00259A48(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D188);
    uint64_t v10 = u64(0x40D190);
    u64(frame.sp) = u64(0x40D180);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D198);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x259B3C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00259A48, 0)

// AnnounceNode1004Check
static void decomp_00259B70(void) {
    Frame frame(0x30);
    int32_t v19;
    int32_t v26;
    int32_t v11;
    int32_t v6;
    v6 = call(f_00120C50, 0x259B88);
    v11 = call(f_00120CE0, 0x259B94, v6 + 1);
    if (call(f_002DE250, 0x259B9C) != 0) {
        v19 = call(f_00125388, 0x259BAC, v11);
        if (i32(v19 + 8) == 0x82118) {
            v26 = 0x3ED;
            goto L259BD0;
        }
    }
    v26 = 0x3EE;
L259BD0:
    announcer::node() = v26;
    return ret(v26);
}
DECOMP_PORT(00259B70, 0)

// AnnounceNode1003Say
static void decomp_00259BE8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D168);
    uint64_t v10 = u64(0x40D170);
    u64(frame.sp) = u64(0x40D160);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D178);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x259CDC, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00259BE8, 0)

// AnnounceNode1002Check
static void decomp_00259D10(void) {
    Frame frame(0x30);
    int32_t v19;
    int32_t v26;
    int32_t v11;
    int32_t v6;
    v6 = call(f_00120C50, 0x259D28);
    v11 = call(f_00120CE0, 0x259D34, v6 + 1);
    if (call(f_002DE250, 0x259D3C) != 0) {
        v19 = call(f_00125388, 0x259D4C, v11);
        if (i32(v19 + 8) == 0x100210F) {
            v26 = 0x3EB;
            goto L259D70;
        }
    }
    v26 = 0x3EC;
L259D70:
    announcer::node() = v26;
    return ret(v26);
}
DECOMP_PORT(00259D10, 0)

// AnnounceNode1001Say
static void decomp_00259D88(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D148);
    uint64_t v10 = u64(0x40D150);
    u64(frame.sp) = u64(0x40D140);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D158);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x259E7C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00259D88, 0)

// AnnounceNode1000Check
static void decomp_00259EB0(void) {
    Frame frame(0x30);
    int32_t v19;
    int32_t v26;
    int32_t v11;
    int32_t v6;
    v6 = call(f_00120C50, 0x259EC8);
    v11 = call(f_00120CE0, 0x259ED4, v6 + 1);
    if (call(f_002DE250, 0x259EDC) != 0) {
        v19 = call(f_00125388, 0x259EEC, v11);
        if (i32(v19 + 8) == 0x1002105) {
            v26 = 0x3E9;
            goto L259F10;
        }
    }
    v26 = 0x3EA;
L259F10:
    announcer::node() = v26;
    return ret(v26);
}
DECOMP_PORT(00259EB0, 0)

// AnnounceNode978Check
static void decomp_00259F28(void) {
    Num r2 = announcer::race_time();
    Num r3 = f32(0x3D6134);
    Num r6 = r2 - r3;
    if (!(r6 < 10.0f) || !(r3 < r2)) {
        announcer::node() = 0x3D3;
        return ret_f(r6, 0x3D3);
    }
    f32(0x3D6134) = r2;
    announcer::node() = -1;
    return ret_f(r6, -1);
}
DECOMP_PORT(00259F28, kDiffFloatRet)

// AnnounceNode977Check
static void decomp_00259F88(void) {
    Num r4 = announcer_facts::accident_force();
    if (!(1.8299999f <= r4)) {
        announcer::node() = -1;
        return ret_f(r4, -1);
    }
    announcer::node() = 0x3D2;
    return ret_f(r4, 0x3D2);
}
DECOMP_PORT(00259F88, kDiffFloatRet)

// AnnounceNode976Check
static void decomp_00259FC8(void) {
    Frame frame(0x20);
    int32_t v19;
    int32_t driver = call(f_001BBEE8, 0x259FDC, u8(0x4A0CE8));
    int32_t v12 = call_at(i32(i32(driver) + 0x10), 0x259FF0, driver);
    if (i32(v12) < 2) {
        v19 = -1;
    } else {
        v19 = 0x3D1;
    }
    announcer::node() = v19;
    return ret(v19);
}
DECOMP_PORT(00259FC8, 0)

// AnnounceNode975Go
static void decomp_0025A020(void) {
    announcer::node() = 0x3D0;
    return ret(0x3D0);
}
DECOMP_PORT(0025A020, 0)

// AnnounceNode972Check
static void decomp_0025A030(void) {
    Frame frame(0x20);
    int32_t v19;
    int32_t driver = call(f_001BBEE8, 0x25A044, u8(0x4A0CE8));
    int32_t v12 = call_at(i32(i32(driver) + 0x10), 0x25A058, driver);
    if (i32(v12) != 1) {
        v19 = 0x3CE;
    } else {
        v19 = 0x3CD;
    }
    announcer::node() = v19;
    return ret(v19);
}
DECOMP_PORT(0025A030, 0)

// AnnounceNode970Check
static void decomp_0025A088(void) {
    Frame frame(0x20);
    int32_t v19;
    int32_t driver = call(f_001BBEE8, 0x25A09C, u8(0x4A0CE8));
    int32_t v12 = call_at(i32(i32(driver) + 0x10), 0x25A0B0, driver);
    if (i32(v12) != 4) {
        v19 = 0x3CC;
    } else {
        v19 = 0x3CB;
    }
    announcer::node() = v19;
    return ret(v19);
}
DECOMP_PORT(0025A088, 0)

// AnnounceNode968Check
static void decomp_0025A0E0(void) {
    Frame frame(0x20);
    int32_t v19;
    int32_t driver = call(f_001BBEE8, 0x25A0F4, u8(0x4A0CE8));
    int32_t v12 = call_at(i32(i32(driver) + 0x10), 0x25A108, driver);
    if (i32(v12) != 5) {
        v19 = 0x3CA;
    } else {
        v19 = 0x3C9;
    }
    announcer::node() = v19;
    return ret(v19);
}
DECOMP_PORT(0025A0E0, 0)

// AnnounceNode967Go
static void decomp_0025A138(void) {
    announcer::node() = 0x3C8;
    return ret(0x3C8);
}
DECOMP_PORT(0025A138, 0)

// AnnounceNode965Check
static void decomp_0025A148(void) {
    Frame frame(0x20);
    int32_t v19;
    int32_t driver = call(f_001BBEE8, 0x25A15C, u8(0x4A0CE8));
    int32_t v12 = call_at(i32(i32(driver) + 0x10), 0x25A170, driver);
    if (i32(v12) < 6) {
        v19 = -1;
    } else {
        v19 = 0x3C6;
    }
    announcer::node() = v19;
    return ret(v19);
}
DECOMP_PORT(0025A148, 0)

// AnnounceNode963Check
static void decomp_0025A1A0(void) {
    Frame frame(0x20);
    int32_t v19;
    int32_t driver = call(f_001BBEE8, 0x25A1B4, u8(0x4A0CE8));
    int32_t v12 = call_at(i32(i32(driver) + 0x10), 0x25A1C8, driver);
    if (i32(v12) != 5) {
        v19 = 0x3C5;
    } else {
        v19 = 0x3C4;
    }
    announcer::node() = v19;
    return ret(v19);
}
DECOMP_PORT(0025A1A0, 0)

// AnnounceNode962Say
static void decomp_0025A1F8(void) {
    Frame frame(0x100);
    int32_t v28;
    int32_t v3 = 0x40D0E0;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40D140) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x60) = u64(v28);
            u64(frame.sp + 0x68) = v31;
            u64(frame.sp + 0x70) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x25A370, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0025A1F8, 0)

// AnnounceNode961Check
static void decomp_0025A3A8(void) {
    Frame frame(0x20);
    int32_t v19;
    int32_t driver = call(f_001BBEE8, 0x25A3BC, u8(0x4A0CE8));
    int32_t v12 = call_at(i32(i32(driver) + 0x10), 0x25A3D0, driver);
    if (i32(v12) != 4) {
        v19 = 0x3C3;
    } else {
        v19 = 0x3C2;
    }
    announcer::node() = v19;
    return ret(v19);
}
DECOMP_PORT(0025A3A8, 0)

// AnnounceNode959Check
static void decomp_0025A400(void) {
    Frame frame(0x20);
    int32_t v19;
    int32_t driver = call(f_001BBEE8, 0x25A414, u8(0x4A0CE8));
    int32_t v12 = call_at(i32(i32(driver) + 0x10), 0x25A428, driver);
    if (i32(v12) != 3) {
        v19 = 0x3C1;
    } else {
        v19 = 0x3C0;
    }
    announcer::node() = v19;
    return ret(v19);
}
DECOMP_PORT(0025A400, 0)

// AnnounceNode957Check
static void decomp_0025A458(void) {
    Frame frame(0x20);
    int32_t v19;
    int32_t driver = call(f_001BBEE8, 0x25A46C, u8(0x4A0CE8));
    int32_t v12 = call_at(i32(i32(driver) + 0x10), 0x25A480, driver);
    if (i32(v12) != 2) {
        v19 = 0x3BF;
    } else {
        v19 = 0x3BE;
    }
    announcer::node() = v19;
    return ret(v19);
}
DECOMP_PORT(0025A458, 0)

// AnnounceNode956Go
static void decomp_0025A4B0(void) {
    announcer::node() = 0x3BD;
    return ret(0x3BD);
}
DECOMP_PORT(0025A4B0, 0)

// AnnounceNode955Say
static void decomp_0025A4C0(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D0A8);
    uint64_t v10 = u64(0x40D0B0);
    u64(frame.sp) = u64(0x40D0A0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40D0C0);
    uint64_t v13 = u64(0x40D0C8);
    u64(frame.sp + 0x18) = u64(0x40D0B8);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40D0D8);
    u64(frame.sp + 0x30) = u64(0x40D0D0);
    u64(frame.sp + 0x38) = v15;
    if (v6 == 0) {
        v17 = 0x3D7220;
    } else {
        v17 = 0x4A15A8;
    }
    uint64_t v20 = u64(v17 + 8);
    uint64_t v21 = u64(v17 + 0x10);
    u64(frame.sp + 0x40) = u64(v17);
    u64(frame.sp + 0x48) = v20;
    u64(frame.sp + 0x50) = v21;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x25A5F4, frame.sp, 2, frame.sp + 0x80);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025A4C0, 0)

// AnnounceNode954Check
static void decomp_0025A628(void) {
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        announcer::node() = 0x3BB;
        return ret(0x3BB);
    }
    announcer::node() = 0x323;
    return ret(0x323);
}
DECOMP_PORT(0025A628, 0)

// AnnounceNode953Go
static void decomp_0025A668(void) {
    announcer::node() = 0x3BA;
    return ret(0x3BA);
}
DECOMP_PORT(0025A668, 0)

// AnnounceNode952Say
static void decomp_0025A678(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40D088);
    uint64_t v10 = u64(0x40D090);
    u64(frame.sp) = u64(0x40D080);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40D098);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25A76C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025A678, 0)

// AnnounceNode951Go
static void decomp_0025A7A0(void) {
    announcer::node() = 0x3B8;
    return ret(0x3B8);
}
DECOMP_PORT(0025A7A0, 0)

// AnnounceNode902Check
static void decomp_0025A7B0(void) {
    Num r2 = announcer::race_time();
    Num r3 = f32(0x3D6130);
    if (!(r2 < r3)) {
        Num r6 = r2 - r3;
        r3 = 20.0f;
        if (!(20.0f < r6)) {
            announcer::node() = -1;
            return ret_f(r3, -1);
        }
    }
    f32(0x3D6130) = r2;
    announcer::node() = 0x385;
    return ret_f(r3, 0x385);
}
DECOMP_PORT(0025A7B0, kDiffFloatRet)

// AnnounceNode900Go
static void decomp_0025A808(void) {
    announcer::node() = 0x386;
    return ret(0x386);
}
DECOMP_PORT(0025A808, 0)

// AnnounceNode856Check
static void decomp_0025A818(void) {
    if (i32(0x3D72A8) != 1) {
        announcer::node() = 0x35C;
        return ret(0x35C);
    }
    announcer::node() = 0x35B;
    return ret(0x35B);
}
DECOMP_PORT(0025A818, 0)

// AnnounceNode855Check
static void decomp_0025A848(void) {
    if (i32(0x3D72A8) != 0) {
        announcer::node() = 0x359;
        return ret(0x359);
    }
    announcer::node() = 0x35A;
    return ret(0x35A);
}
DECOMP_PORT(0025A848, 0)

// AnnounceNode854Check
static void decomp_0025A870(void) {
    Frame frame(0x10);
    int32_t v13;
    int32_t v3 = call(f_002667A0, 0x25A880);
    if (announcer::car_count() - v3 != i32(0x3D72B0)) {
        v13 = -1;
    } else {
        v13 = 0x358;
    }
    announcer::node() = v13;
    return ret(v13);
}
DECOMP_PORT(0025A870, 0)

// AnnounceNode853Check
static void decomp_0025A8B8(void) {
    if (i32(0x3D72B0) != 1) {
        announcer::node() = 0x356;
        return ret(0x356);
    }
    announcer::node() = 0x357;
    return ret(0x357);
}
DECOMP_PORT(0025A8B8, 0)

// AnnounceNode852Go
static void decomp_0025A8E8(void) {
    announcer::node() = 0x355;
    return ret(0x355);
}
DECOMP_PORT(0025A8E8, 0)

// AnnounceNode851Say
static void decomp_0025A8F8(void) {
    Frame frame(0x160);
    int32_t v28;
    int32_t v3 = 0x40CFC0;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40D080) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0xC0) = u64(v28);
            u64(frame.sp + 0xC8) = v31;
            u64(frame.sp + 0xD0) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                announcer::spoke() = call(f_0023ECC0, 0x25AA70, frame.sp, 6, frame.sp + 0x100);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0025A8F8, 0)

// AnnounceNode850Say
static void decomp_0025AAA8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40CFA8);
    uint64_t v10 = u64(0x40CFB0);
    u64(frame.sp) = u64(0x40CFA0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CFB8);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25AB9C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025AAA8, 0)

// AnnounceNode849Say
static void decomp_0025ABD0(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40CF88);
    uint64_t v10 = u64(0x40CF90);
    u64(frame.sp) = u64(0x40CF80);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CF98);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25ACC4, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025ABD0, 0)

// AnnounceNode848Say
static void decomp_0025ACF8(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40CF68);
    uint64_t v10 = u64(0x40CF70);
    u64(frame.sp) = u64(0x40CF60);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CF78);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25ADEC, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025ACF8, 0)

// AnnounceNode847Say
static void decomp_0025AE20(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40CF48);
    uint64_t v10 = u64(0x40CF50);
    u64(frame.sp) = u64(0x40CF40);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CF58);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25AF14, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025AE20, 0)

// AnnounceNode846Say
static void decomp_0025AF48(void) {
    Frame frame(0xC0);
    int32_t v17;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40CF08);
    uint64_t v10 = u64(0x40CF10);
    u64(frame.sp) = u64(0x40CF00);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    uint64_t v12 = u64(0x40CF20);
    uint64_t v13 = u64(0x40CF28);
    u64(frame.sp + 0x18) = u64(0x40CF18);
    u64(frame.sp + 0x20) = v12;
    u64(frame.sp + 0x28) = v13;
    uint64_t v15 = u64(0x40CF38);
    u64(frame.sp + 0x30) = u64(0x40CF30);
    u64(frame.sp + 0x38) = v15;
    if (v6 == 0) {
        v17 = 0x3D7220;
    } else {
        v17 = 0x4A15A8;
    }
    uint64_t v20 = u64(v17 + 8);
    uint64_t v21 = u64(v17 + 0x10);
    u64(frame.sp + 0x40) = u64(v17);
    u64(frame.sp + 0x48) = v20;
    u64(frame.sp + 0x50) = v21;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x80) = u64(frame.sp + 0x40);
        u64(frame.sp + 0x88) = u64(frame.sp + 0x48);
        u64(frame.sp + 0x90) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x25B07C, frame.sp, 2, frame.sp + 0x80);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025AF48, 0)

// AnnounceNode845Check
static void decomp_0025B0B0(void) {
    if (i32(0x3D72AC) != 0 && i32(0x3D72A8) == 1) {
        announcer::node() = 0x352;
        return ret(0x352);
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025B0B0, 0)

// AnnounceNode844Check
static void decomp_0025B0F0(void) {
    if (i32(0x3D72AC) != 0 && i32(0x3D72A8) == 0) {
        announcer::node() = 0x351;
        return ret(0x351);
    }
    announcer::node() = 0x34D;
    return ret(0x34D);
}
DECOMP_PORT(0025B0F0, 0)

// AnnounceNode843Check
static void decomp_0025B128(void) {
    Frame frame(0x10);
    int32_t v11;
    int32_t v3 = call(f_002667A0, 0x25B138);
    if (v3 != announcer::car_count() - 1) {
        v11 = 0x34C;
    } else {
        v11 = 0x33E;
    }
    announcer::node() = v11;
    return ret(v11);
}
DECOMP_PORT(0025B128, 0)

// AnnounceNode842Check
static void decomp_0025B168(void) {
    Frame frame(0x10);
    int32_t v11;
    int32_t v3 = call(f_002667A0, 0x25B178);
    if (v3 != announcer::car_count() - 2) {
        v11 = 0x34B;
    } else {
        v11 = 0x350;
    }
    announcer::node() = v11;
    return ret(v11);
}
DECOMP_PORT(0025B168, 0)

// AnnounceNode841Check
static void decomp_0025B1A8(void) {
    Frame frame(0x10);
    int32_t v11;
    int32_t v3 = call(f_002667A0, 0x25B1B8);
    if (v3 != announcer::car_count() - 3) {
        v11 = 0x34A;
    } else {
        v11 = 0x34F;
    }
    announcer::node() = v11;
    return ret(v11);
}
DECOMP_PORT(0025B1A8, 0)

// AnnounceNode840Check
static void decomp_0025B1E8(void) {
    Frame frame(0x10);
    int32_t v11;
    int32_t v3 = call(f_002667A0, 0x25B1F8);
    if (v3 != announcer::car_count() - 5) {
        v11 = 0x349;
    } else {
        v11 = 0x34E;
    }
    announcer::node() = v11;
    return ret(v11);
}
DECOMP_PORT(0025B1E8, 0)

// AnnounceNode839Go
static void decomp_0025B228(void) {
    announcer::node() = 0x348;
    return ret(0x348);
}
DECOMP_PORT(0025B228, 0)

// AnnounceNode834Check
static void decomp_0025B238(void) {
    Frame frame(0x110);
    int32_t v11;
    call(f_00120B10, 0x25B248, frame.sp);
    if (i32(frame.sp + 0xF4) != 2) {
        v11 = -1;
    } else {
        v11 = 0x346;
    }
    announcer::node() = v11;
    return ret(v11);
}
DECOMP_PORT(0025B238, 0)

// AnnounceNode833Check
static void decomp_0025B278(void) {
    Frame frame(0x110);
    int32_t v11;
    call(f_00120B10, 0x25B288, frame.sp);
    if (i32(frame.sp + 0xF4) != 1) {
        v11 = 0x342;
    } else {
        v11 = 0x345;
    }
    announcer::node() = v11;
    return ret(v11);
}
DECOMP_PORT(0025B278, 0)

// AnnounceNode832Check
static void decomp_0025B2B8(void) {
    Frame frame(0x110);
    int32_t v9;
    call(f_00120B10, 0x25B2C8, frame.sp);
    if (i32(frame.sp + 0xF4) != 0) {
        v9 = 0x341;
    } else {
        v9 = 0x344;
    }
    announcer::node() = v9;
    return ret(v9);
}
DECOMP_PORT(0025B2B8, 0)

// AnnounceNode831Check
static void decomp_0025B2F0(void) {
    Frame frame(0x10);
    int32_t v7;
    if (call(f_00120AC8, 0x25B300) != 0) {
        v7 = 0x343;
    } else {
        v7 = 0x340;
    }
    announcer::node() = v7;
    return ret(v7);
}
DECOMP_PORT(0025B2F0, 0)

// AnnounceNode830Go
static void decomp_0025B328(void) {
    announcer::node() = 0x33F;
    return ret(0x33F);
}
DECOMP_PORT(0025B328, 0)

// AnnounceNode825Check
static void decomp_0025B338(void) {
    if (i32(0x3D723C) >= 2) {
        announcer::node() = -1;
        return ret(-1);
    }
    announcer::node() = 0x330;
    return ret(0x330);
}
DECOMP_PORT(0025B338, 0)

// AnnounceNode822Check
static void decomp_0025B368(void) {
    if (u8(announcer::car_places() + u8(0x4A0CE8)) != announcer::car_count()) {
        announcer::node() = 0x333;
        return ret(0x333);
    }
    announcer::node() = 0x337;
    return ret(0x337);
}
DECOMP_PORT(0025B368, 0)

// AnnounceNode821Check
static void decomp_0025B3A8(void) {
    int32_t v2;
    int32_t v10;
    int32_t i;
    int32_t v22;
    v2 = announcer::car_count();
    i = 0;
    v10 = (int32_t)((uint32_t)v2 / (uint32_t)3) & 0xFF;
    if (announcer::player_count() != 0) {
        if (v2 - v10 >= u8(announcer::car_places() + u8(0x4A0CE8))) {
            v22 = announcer::player_count();
            for (;;) {
                ++i;
                if (i >= v22) goto L25B464;
                v22 = announcer::player_count();
                if (announcer::car_count() - v10 < u8(announcer::car_places() + u8(i + 0x4A0CE8))) break;
            }
        }
        announcer::node() = 0x336;
        return ret(0x336);
    }
L25B464:
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025B3A8, 0)

// AnnounceNode820Check
static void decomp_0025B470(void) {
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        announcer::node() = 0x326;
        return ret(0x326);
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025B470, 0)

// AnnounceNode817Check
static void decomp_0025B4B0(void) {
    int32_t v10;
    int32_t v21;
    int32_t i;
    i = 0;
    v10 = (int32_t)((uint32_t)announcer::car_count() / (uint32_t)3) & 0xFF;
    if (announcer::player_count() != 0) {
        if (u8(announcer::car_places() + u8(0x4A0CE8)) >= v10) {
            v21 = announcer::player_count();
            for (;;) {
                ++i;
                if (i >= v21) goto L25B55C;
                v21 = announcer::player_count();
                if (u8(announcer::car_places() + u8(i + 0x4A0CE8)) < v10) break;
            }
        }
        announcer::node() = 0x332;
        return ret(0x332);
    }
L25B55C:
    announcer::node() = 0x335;
    return ret(0x335);
}
DECOMP_PORT(0025B4B0, 0)

// AnnounceNode816Say
static void decomp_0025B568(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40CEE8);
    uint64_t v10 = u64(0x40CEF0);
    u64(frame.sp) = u64(0x40CEE0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CEF8);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25B65C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025B568, 0)

// AnnounceNode815Say
static void decomp_0025B690(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40CEC8);
    uint64_t v10 = u64(0x40CED0);
    u64(frame.sp) = u64(0x40CEC0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CED8);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25B784, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025B690, 0)

// AnnounceNode814Check
static void decomp_0025B7B8(void) {
    Num r12 = to_float(i32(0x3D723C)) / to_float(announcer::lap_count() - announcer::laps_to_go());
    if (!(2.0f < r12)) {
        announcer::node() = 0x339;
        return ret_f(r12, 0x339);
    }
    announcer::node() = 0x32F;
    return ret_f(r12, 0x32F);
}
DECOMP_PORT(0025B7B8, kDiffFloatRet)

// AnnounceNode813Say
static void decomp_0025B820(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40CEA8);
    uint64_t v10 = u64(0x40CEB0);
    u64(frame.sp) = u64(0x40CEA0);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CEB8);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25B914, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025B820, 0)

// AnnounceNode812Check
static void decomp_0025B948(void) {
    if (u8(announcer::node() * 2 + 0x4A0D59) != 1) {
        announcer::node() = 0x32E;
        return ret(0x32E);
    }
    announcer::node() = 0x338;
    return ret(0x338);
}
DECOMP_PORT(0025B948, 0)

// AnnounceNode811Check
static void decomp_0025B988(void) {
    int32_t v2 = announcer::lap_count();
    if (announcer::laps_to_go() >= (v2 + (int32_t)((uint32_t)v2 >> 0x1F)) >> 1) {
        announcer::node() = 0x338;
        return ret(0x338);
    }
    announcer::node() = 0x32C;
    return ret(0x32C);
}
DECOMP_PORT(0025B988, 0)

// AnnounceNode810Go
static void decomp_0025B9C8(void) {
    announcer::node() = 0x32B;
    return ret(0x32B);
}
DECOMP_PORT(0025B9C8, 0)

// AnnounceNode808Go
static void decomp_0025B9D8(void) {
    announcer::node() = 0x331;
    return ret(0x331);
}
DECOMP_PORT(0025B9D8, 0)

// AnnounceNode807Pick
static void decomp_0025B9E8(void) {
    Frame frame(0x10);
    int32_t roll = call(f_0012F4F0, 0x25B9FC, 5, 0x64);
    int32_t v11 = 0x329;
    if (roll + 1 >= 0x19) {
        v11 = 0x328;
        if (roll + 1 >= 0x37) {
            if (roll + 1 >= 0x50) {
                v11 = 0x32A;
            } else {
                v11 = 0x2F6;
            }
        }
    }
    announcer::node() = v11;
    return ret(v11);
}
DECOMP_PORT(0025B9E8, 0)

// AnnounceNode806Say
static void decomp_0025BA50(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40CE88);
    uint64_t v10 = u64(0x40CE90);
    u64(frame.sp) = u64(0x40CE80);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CE98);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25BB44, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025BA50, 0)

// AnnounceNode805Check
static void decomp_0025BB78(void) {
    if (announcer::leader_lap() >= 2) {
        announcer::node() = 0x327;
        return ret(0x327);
    }
    announcer::node() = 0x324;
    return ret(0x324);
}
DECOMP_PORT(0025BB78, 0)

// AnnounceNode804Check
static void decomp_0025BBA8(void) {
    Frame frame(0x10);
    int32_t v7;
    if (call(f_00120C50, 0x25BBB8) != 0) {
        v7 = -1;
    } else {
        v7 = 0x334;
    }
    announcer::node() = v7;
    return ret(v7);
}
DECOMP_PORT(0025BBA8, 0)

// AnnounceNode803Say
static void decomp_0025BBE0(void) {
    Frame frame(0xA0);
    int32_t v13;
    int32_t v6 = announcer::uses_copy();
    uint64_t v9 = u64(0x40CE68);
    uint64_t v10 = u64(0x40CE70);
    u64(frame.sp) = u64(0x40CE60);
    u64(frame.sp + 8) = v9;
    u64(frame.sp + 0x10) = v10;
    u64(frame.sp + 0x18) = u64(0x40CE78);
    if (v6 == 0) {
        v13 = 0x3D7220;
    } else {
        v13 = 0x4A15A8;
    }
    uint64_t v16 = u64(v13 + 8);
    uint64_t v17 = u64(v13 + 0x10);
    u64(frame.sp + 0x20) = u64(v13);
    u64(frame.sp + 0x28) = v16;
    u64(frame.sp + 0x30) = v17;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x25BCD4, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(0025BBE0, 0)

// AnnounceNode802Check
static void decomp_0025BD08(void) {
    if (announcer::is_race() == 0) {
        announcer::node() = 0x323;
        return ret(0x323);
    }
    announcer::node() = 0x325;
    return ret(0x325);
}
DECOMP_PORT(0025BD08, 0)

// AnnounceNode800Go
static void decomp_0025BD30(void) {
    announcer::node() = 0x321;
    return ret(0x321);
}
DECOMP_PORT(0025BD30, 0)

// AnnounceNode799Pick
static void decomp_0025BD40(void) {
    Frame frame(0x10);
    int32_t v11;
    if (call(f_0012F4F0, 0x25BD54, 5, 0x64) + 1 >= 0x32) {
        v11 = -1;
    } else {
        v11 = 0x31A;
    }
    announcer::node() = v11;
    return ret(v11);
}
DECOMP_PORT(0025BD40, 0)

// AnnounceNode798Pick
static void decomp_0025BD80(void) {
    Frame frame(0x10);
    int32_t v11;
    if (call(f_0012F4F0, 0x25BD94, 5, 0x64) + 1 >= 0x19) {
        v11 = -1;
    } else {
        v11 = 0x319;
    }
    announcer::node() = v11;
    return ret(v11);
}
DECOMP_PORT(0025BD80, 0)

// AnnounceNode797Pick
static void decomp_0025BDC0(void) {
    Frame frame(0x10);
    int32_t v11;
    if (call(f_0012F4F0, 0x25BDD4, 5, 0x64) + 1 >= 0x19) {
        v11 = -1;
    } else {
        v11 = 0x318;
    }
    announcer::node() = v11;
    return ret(v11);
}
DECOMP_PORT(0025BDC0, 0)

// AnnounceNode796Pick
static void decomp_0025BE00(void) {
    Frame frame(0x10);
    int32_t v11;
    if (call(f_0012F4F0, 0x25BE14, 5, 0x64) + 1 >= 0x19) {
        v11 = -1;
    } else {
        v11 = 0x317;
    }
    announcer::node() = v11;
    return ret(v11);
}
DECOMP_PORT(0025BE00, 0)

// AnnounceNode795Say
static void decomp_0025BE40(void) {
    Frame frame(0x180);
    int32_t v28;
    int32_t v3 = 0x40CD80;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40CE60) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0xE0) = u64(v28);
            u64(frame.sp + 0xE8) = v31;
            u64(frame.sp + 0xF0) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x120) = u64(frame.sp + 0xE0);
                u64(frame.sp + 0x128) = u64(frame.sp + 0xE8);
                u64(frame.sp + 0x130) = u64(frame.sp + 0xF0);
                announcer::spoke() = call(f_0023ECC0, 0x25BFB8, frame.sp, 7, frame.sp + 0x120);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0025BE40, 0)

// AnnounceNode794Say
static void decomp_0025BFF0(void) {
    Frame frame(0x100);
    int32_t v28;
    int32_t v3 = 0x40CD20;
    int32_t v6 = frame.sp;
    for (;;) {
        uint64_t v23 = u64(v3 + 8);
        uint64_t v24 = u64(v3 + 0x10);
        uint64_t v25 = u64(v3 + 0x18);
        u64(v6) = u64(v3);
        u64(v6 + 8) = v23;
        u64(v6 + 0x10) = v24;
        u64(v6 + 0x18) = v25;
        v3 += 0x20;
        v6 += 0x20;
        if (v3 == 0x40CD80) {
            if (announcer::uses_copy() == 0) {
                v28 = 0x3D7220;
            } else {
                v28 = 0x4A15A8;
            }
            uint64_t v31 = u64(v28 + 8);
            uint64_t v32 = u64(v28 + 0x10);
            u64(frame.sp + 0x60) = u64(v28);
            u64(frame.sp + 0x68) = v31;
            u64(frame.sp + 0x70) = v32;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x25C168, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(0025BFF0, 0)
