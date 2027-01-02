// The Eves, ranks and challenges a Career offers (career_eves.val, challenges.val).
// Limits: 40 Eves in a Career.
// Files: career_eves.val, ranked_list.tab, vidrank.val.
// Names it looks up (settings, widgets, parts): career_eves, purse_multiplier, eve%d, name, min_rank, max_rank, rank, video, pss, challenge,
// leader_id, bet, hometown, max_cars, speed_factor, skill_range, rep_required, laps, welch, homebase, track, event_type, normal_race, opt_terrain.
// State: 0x4AB150, 0x3D93D8, 0x4AE4D0, 0x4AE4BC, 0x4AE4C0, 0x3D93E8, 0x4AE4B8, 0x3D93DC, 0x3D93E4, 0x3D93F0.
// Called by: town, career_choice, effects_career, career_run, bets, paint_shop, tutorial, home_challenges, career_data.
// Native code around it: hle_career.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/career_save.h"
#ifndef DECOMP_PARITY_TEST
#include "../career_trace.h"
#endif

extern "C" {
void f_00109E08(void), f_00109E40(void), f_0010AF28(void), f_00119290(void), f_00124F60(void), f_00124F78(void), f_00124F90(void);
void f_00125008(void), f_001253A0(void), f_00125558(void), f_00125590(void), f_00128AF0(void), f_0012A270(void), f_0012A280(void);
void f_0012A2D8(void), f_0012A460(void), f_0012A508(void), f_0012A550(void), f_0012A608(void), f_00132C18(void), f_00132E60(void);
void f_00132E88(void), f_00132E98(void), f_00134D60(void), f_00134DD0(void), f_002E0CC0(void), f_002E0CE0(void), f_002E0E10(void);
void f_002E0E40(void), f_002E0F30(void), f_002E1710(void), f_002E1D48(void), f_002E1D60(void), f_002E2D50(void), f_002E2F38(void);
void f_002E4560(void), f_002E4800(void), f_002E4A58(void), f_002E4C00(void), f_002E4CA8(void), f_002E4DF0(void), f_002E4F60(void);
void f_002E5B08(void), f_002E6508(void), f_002E66D8(void), f_002E66F8(void), f_002E6708(void), f_00331DF0(void), f_00331E48(void);
void f_0036A2A0(void), f_003A5FD0(void), f_003A7068(void), f_003A72D8(void), f_003A778C(void);
}

using namespace decomp_lang;

// CareerEvesLoad
static void decomp_002E4560(void) {
    Frame frame(0xD0);
    int32_t v70;
    int32_t v9 = 0;
    int32_t v16 = call(f_00134DD0, 0x2E45A0, 0x41F1B8 /* "career_eves.val" */);
    i32(frame.sp + 0x20) = v16;
    int32_t v25 = call_at(i32(i32(v16) + 8), 0x2E45BC, v16, 0x41F1C8 /* "career_eves" */);
    f32(0x4AE4B8) = call_f_at(i32(i32(v25) + 0x28), 0x2E45E0, v25, 0x41F1D8 /* "purse_multiplier" */, Num(1.0f));
    career_lists::eve_count() = 0;
    for (;;) {
        call(f_003A7068, 0x2E4608, frame.sp, 0x41F1F0 /* "eve%d" */, v9);
        int32_t v54 = call_at(i32(i32(v25) + 0x54), 0x2E461C, v25, frame.sp);
        if (v54 == 0) {
            v70 = v9 + 1;
        } else {
            int32_t v61 = 0;
            if (career_lists::eve_count() >= 0x28) {
                call(f_00331DF0, 0x2E4648, 0x41F1F8 /* "cinfo: Too many eves in career (more than %d)!" */, 0x28, 0x420000 /* "Allocated:" */);
                v61 = 0;
            }
            int32_t v68 = 0;
            v70 = v9 + 1;
            for (;;) {
                if (v68 >= call(f_00125590, 0x2E46C0) || v61 != 0) {
                    int32_t v102 = i32(v54);
                    if (v61 == 0) {
                        int32_t v108 = call_at(i32(v102 + 0x14), 0x2E46F0, v54, 0x41F228 /* "name" */, 0x420000 /* "Allocated:" */);
                        call(f_00331DF0, 0x2E4700, 0x41F230 /* "career: Couldn't find matching eve in eves.txt for career ev" */, v108);
                        v102 = i32(v54);
                    }
                    int32_t v121 = call_at(i32(v102 + 0x1C), 0x2E4714, v54, 0x41F278 /* "min_rank" */);
                    int32_t v126 = career_lists::eve_count();
                    int32_t v130 = 0 >= v121 - 1 ? 0 : v121 - 1;
                    int32_t v139 = i32(i32(v54) + 0x1C);
                    i32(v126 * 0xC + 0x4AB15C) = 0x62 >= v130 ? v130 : 0x63;
                    int32_t v143 = call_at(v139, 0x2E4760, v54, 0x41F288 /* "max_rank" */, v126 * 0xC + 0x4AB158);
                    int32_t v150 = career_lists::eve_count();
                    int32_t v151 = 0 >= v143 - 1 ? 0 : v143 - 1;
                    career_lists::eve_count() = v150 + 1;
                    i32(v150 * 0xC + 0x4AB160) = 0x62 >= v151 ? v151 : 0x63;
                    break;
                }
                int32_t v82 = call_at(i32(i32(v54) + 0x14), 0x2E4674, v54, 0x41F228 /* "name" */);
                int32_t v87 = call(f_00125558, 0x2E4680, v68);
                if (call(f_003A72D8, 0x2E468C, v82, v87 + 0x28) != 0) {
                    ++v68;
                } else {
                    v61 = 1;
                    i32(career_lists::eve_count() * 0xC + 0x4AB158) = v68;
                    ++v68;
                }
            }
        }
        v9 = v70;
        if (v9 >= 0x3E8) {
            call(f_00134D60, 0x2E47C4, i32(frame.sp + 0x20));
            return ret(call(f_002E4DF0, 0x2E47CC));
        }
    }
}
DECOMP_PORT(002E4560, kDiffNoResult)

// CareerRankListLoad
static void decomp_002E4800(void) {
    Frame frame(0x370);
    int32_t v95;
    int32_t v96;
    int32_t v111;
    int32_t i = 0;
    for (;;) {
        int32_t v18 = i * 4;
        if (i < call(f_0012A550, 0x2E484C)) {
            ++i;
            i32(frame.sp + v18) = 0;
        } else {
            int32_t j = 0;
            int32_t k = 0;
            int32_t v21 = 1;
            for (;;) {
                if (k >= call(f_0012A550, 0x2E4924) || v21 == 0) {
                    int32_t v71 = call(f_00132E98, 0x2E4940, 0x41F298 /* "ranked_list.tab" */);
                    int32_t v76 = call(f_00132E88, 0x2E494C, v71);
                    call(f_002E4CA8, 0x2E4958, v71, v76);
                    if (v21 != 0) {
                        int32_t m = 0x19;
                        i32(frame.sp + 0x2D8) = j;
                        i32(frame.sp + 0x2D0) = 0;
                        Num r93 = to_float(j - 0x19) / to_float(0x63 - j);
                        i32(frame.sp + 0x2D4) = 0;
                        if (0x19 >= j) {
                            v95 = frame.sp + 0x2D4;
                            v96 = frame.sp + 0x2D8;
                            v111 = frame.sp + 0x2D0;
                        } else {
                            v95 = frame.sp + 0x2D4;
                            v96 = frame.sp + 0x2D8;
                            Num r97 = f32(frame.sp + 0x2D0);
                            for (;;) {
                                int32_t v98 = m;
                                ++m;
                                f32(frame.sp + 0x2D0) = r97 + 1.0f;
                                call(f_002E4F60, 0x2E49E0, frame.sp + 0x2D0, v95, v71, v96, v98, r93);
                                r97 = f32(frame.sp + 0x2D0);
                                if (m >= j) {
                                    v111 = frame.sp + 0x2D0;
                                    break;
                                }
                            }
                        }
                        call(f_002E4F60, 0x2E4A1C, v111, v95, v71, v96, m, r93);
                    }
                    return ret(call(f_00132C18, 0x2E4A28, v71));
                }
                int32_t v27 = -1;
                int32_t v28 = 0x186A0;
                int32_t v29 = 0;
                ++k;
                for (;;) {
                    int32_t v35 = v29 * 4;
                    if (v29 >= call(f_0012A550, 0x2E48C0)) {
                        int32_t v37 = call(f_0012A608, 0x2E48D4, v27);
                        int32_t v42 = call(f_00128AF0, 0x2E48E0, i32(v37 + 4));
                        if (i32(v42 + 0x40) != 3) {
                            int32_t v48 = j * 0x40;
                            ++j;
                            call(f_003A778C, 0x2E4908, v48 + 0x4AB338, v37 + 8);
                            v21 = j < 0x63;
                        }
                        i32(frame.sp + v27 * 4) = 1;
                        break;
                    }
                    if (i32(frame.sp + v35) != 0) {
                        ++v29;
                    } else {
                        int32_t v61 = call(f_0012A608, 0x2E4898, v29);
                        int32_t v66 = v29;
                        if (i32(v61 + 0x48) < v28) {
                            v27 = v29;
                            int32_t v67 = call(f_0012A608, 0x2E48B0, v66);
                            v28 = i32(v67 + 0x48);
                        }
                        ++v29;
                    }
                }
            }
        }
    }
}
DECOMP_PORT(002E4800, kDiffNoResult)

// CareerRankMoviesLoad
static void decomp_002E4A58(void) {
    Frame frame(0xA0);
    int32_t v6 = 0;
    int32_t v10 = 0x4ACBF8;
    int32_t v16 = i32(0x3D93D8);
    for (;;) {
        v6 += 9;
        call(f_003A778C, 0x2E4AA4, v10, v16);
        call(f_003A778C, 0x2E4AB0, v10 + 0x40, i32(0x3D93D8));
        call(f_003A778C, 0x2E4ABC, v10 + 0x80, i32(0x3D93D8));
        call(f_003A778C, 0x2E4AC8, v10 + 0xC0, i32(0x3D93D8));
        call(f_003A778C, 0x2E4AD4, v10 + 0x100, i32(0x3D93D8));
        call(f_003A778C, 0x2E4AE0, v10 + 0x140, i32(0x3D93D8));
        call(f_003A778C, 0x2E4AEC, v10 + 0x180, i32(0x3D93D8));
        call(f_003A778C, 0x2E4AF8, v10 + 0x1C0, i32(0x3D93D8));
        int32_t v57 = v10 + 0x200;
        v10 += 0x240;
        call(f_003A778C, 0x2E4B08, v57, i32(0x3D93D8));
        v16 = i32(0x3D93D8);
        if ((uint32_t)v6 >= (uint32_t)0x63) {
            int32_t v66 = call(f_00134DD0, 0x2E4B28, 0x41F328 /* "vidrank.val" */);
            int32_t i = 0;
            int32_t v79 = call_at(i32(i32(v66) + 0xC), 0x2E4B44, v66, 0);
            if (v79 != 0) {
                int32_t v83 = i32(v79);
                for (;;) {
                    ++i;
                    int32_t v88 = call_at(i32(v83 + 0x1C), 0x2E4B74, v79, 0x41F340 /* "rank" */);
                    int32_t v97 = call_at(i32(i32(v79) + 0x14), 0x2E4B8C, v79, 0x41F348 /* "video" */);
                    call(f_003A7068, 0x2E4BA8, v88 * 0x40 + 0x4ACBB8, 0x41F350 /* "%s.%s" */, v97, 0x41F338 /* "pss" */);
                    v79 = call_at(i32(i32(v66) + 0xC), 0x2E4BBC, v66, i);
                    if (v79 == 0) break;
                    v83 = i32(v79);
                }
            }
            return ret(call(f_00134D60, 0x2E4BD0, v66));
        }
    }
}
DECOMP_PORT(002E4A58, kDiffNoResult)

// CareerRankListInsert
static void decomp_002E4C00(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v17;
    int32_t v29;
    int32_t v8 = c - 1;
    if (v8 < b) {
        v17 = b * 0x40;
        v29 = self;
    } else {
        v17 = b * 0x40;
        for (;;) {
            int32_t v20 = v8 * 0x40;
            --v8;
            call(f_003A778C, 0x2E4C5C, v20 + 0x4AB378, v20 + 0x4AB338);
            if (v8 < b) {
                v29 = self;
                break;
            }
        }
    }
    return tail(frame, f_003A778C, v17 + 0x4AB338, v29);
}
DECOMP_PORT(002E4C00, kDiffNoResult)

// CareerRankListCheckNames
static void decomp_002E4CA8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v64;
    int32_t v10;
    int32_t v12;
    int32_t v21;
    int32_t v24;
    int32_t v25;
    int32_t v29;
    int32_t v35;
    int32_t v50;
    v10 = 1;
    v12 = 0;
    call(f_002E6508, 0x2E4CE4);
    if (b > 0) {
        v21 = self;
L2E4CF0:
        for (;;) {
            v24 = 0;
            v25 = call(f_00132E60, 0x2E4D00, v21, v12, 0);
            v29 = v12 + 1;
            for (;;) {
                if (v24 < call(f_0012A550, 0x2E4D48)) {
                    v64 = call(f_0012A608, 0x2E4D18, v24);
                    if (call(f_003A72D8, 0x2E4D24, v64 + 8, v25) != 0) {
                        ++v24;
                    } else {
                        call(f_00331E48, 0x2E4D38, 0x41F358 /* "CInfo: Duplicate names (%s) in Driver list and fake ranked l" */, v25);
                        v10 = 0;
                        ++v24;
                    }
                } else {
                    v35 = 0;
                    for (;;) {
                        if (v35 >= call(f_002E66F8, 0x2E4D98)) {
                            v12 = v29;
                            v21 = self;
                            if (v29 < b) goto L2E4CF0;
                            if (v10 != 0) return tail(frame, f_002E6708);
                            call(f_00331DF0, 0x2E4DC4, 0x41F3E0 /* "CInfo: Failed ranked_table sanity check" */);
                            return tail(frame, f_002E6708);
                        }
                        v50 = call(f_002E66D8, 0x2E4D68, v35);
                        if (call(f_003A72D8, 0x2E4D74, v50, v25) != 0) {
                            ++v35;
                        } else {
                            call(f_00331E48, 0x2E4D88, 0x41F398 /* "CInfo: Duplicate names (%s) in Nick Name list and fake ranke" */, v25);
                            v10 = 0;
                            ++v35;
                        }
                    }
                }
            }
        }
    }
    return tail(frame, f_002E6708);
}
DECOMP_PORT(002E4CA8, kDiffNoResult)

// CareerEvesCheckOverlap
static void decomp_002E4DF0(void) {
    Frame frame(0x140);
    int32_t v23;
    int32_t v37;
    int32_t v43;
    int32_t v4 = 0x63;
    int32_t v20 = career_lists::eve_count();
    for (;;) {
        int32_t i = 0;
        int32_t j = 0;
        if (v20 <= 0) {
            v23 = v4 - 1;
            v43 = j < 5;
        } else {
            v23 = v4 - 1;
            int32_t v26 = i * 0xC;
            for (;;) {
                int32_t v28 = v26 + 0x4AB158;
                int32_t v29 = j * 4;
                ++i;
                if (i32(v28 + 4) < v4) {
                    v37 = career_lists::eve_count();
                } else {
                    v37 = career_lists::eve_count();
                    if (i32(v28 + 8) < v4) {
                        ++j;
                        i32(frame.sp + v29) = i32(v28);
                        v37 = career_lists::eve_count();
                    }
                }
                v26 = i * 0xC;
                if (i >= v37) {
                    v43 = j < 5;
                    break;
                }
            }
        }
        if (v43 != 0) {
            v4 = v23;
        } else {
            call(f_00331E48, 0x2E4ED0, 0x41F408 /* "CInfo: Too many overlapping eves in career at rank %d:" */, v4 + 1, i);
            int32_t k = 0;
            if (j > 0) {
                int32_t v50 = k;
                for (;;) {
                    ++k;
                    int32_t v51 = call(f_00125558, 0x2E4EE8, v50);
                    call(f_00331E48, 0x2E4EF8, 0x41F320, k, v51 + 0x28);
                    v50 = k;
                    if (k >= j) break;
                }
            }
            v4 = v23;
        }
        v20 = career_lists::eve_count();
        if (v4 <= 0) return ret(v20);
    }
}
DECOMP_PORT(002E4DF0, kDiffNoResult)

// CareerEvesStaticInit
static void decomp_002E4F40(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x2E4F54, 0x4AB148));
}
DECOMP_PORT(002E4F40, 0)

// CareerRankListMerge
static void decomp_002E4F60(void) {
    Frame frame(0x70);
    int32_t v44 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const Num x0 = arg_f(0);
    Num r10 = x0 - 0.01f;
    if (r10 < f32(self)) {
        for (;;) {
            int32_t v32 = call(f_00132E60, 0x2E4FD0, c, i32(b), 0);
            call(f_002E4C00, 0x2E4FE4, v32, e + i32(b), i32(d));
            v44 = i32(d) + 1;
            Num r45 = f32(self) - x0;
            i32(d) = v44;
            int32_t v46 = i32(b);
            f32(self) = r45;
            i32(b) = v46 + 1;
            if (!(r10 < r45)) break;
        }
    }
    return ret(v44);
}
DECOMP_PORT(002E4F60, kDiffNoResult)

// CareerWasWon
static void decomp_002E5038(void) {
    return ret(i32(0x3D93E0));
}
DECOMP_PORT(002E5038, 0)

// CareerTakeNews
static void decomp_002E5048(void) {
    int32_t v1 = i32(0x4AE4C0);
    i32(0x4AE4C0) = 0;
    return ret(v1);
}
DECOMP_PORT(002E5048, 0)

// CareerSetNews
static void decomp_002E5058(void) {
    const int32_t self = arg(0);
    i32(0x4AE4C0) = self;
    return ret(0x4B0000);
}
DECOMP_PORT(002E5058, 0)

// CareerForgetOldRank
static void decomp_002E5068(void) {
    i32(0x4AE4BC) = -1;
    return ret(-1);
}
DECOMP_PORT(002E5068, kDiffNoResult)

// CareerSetOldRank
static void decomp_002E5078(void) {
    const int32_t self = arg(0);
    i32(0x4AE4BC) = self;
    return ret(0x4B0000);
}
DECOMP_PORT(002E5078, kDiffNoResult)

// CareerOldRank
static void decomp_002E5088(void) {
    return ret(i32(0x4AE4BC));
}
DECOMP_PORT(002E5088, 0)

// CareerHasOldRank
static void decomp_002E5098(void) {
    return ret(~i32(0x4AE4BC) != 0);
}
DECOMP_PORT(002E5098, 0)

// CareerAsksName
static void decomp_002E50B0(void) {
    return ret(i32(0x3D93DC));
}
DECOMP_PORT(002E50B0, 0)

// CareerSetAsksName
static void decomp_002E50C0(void) {
    const int32_t self = arg(0);
    i32(0x3D93DC) = self;
    return ret(0x3E0000);
}
DECOMP_PORT(002E50C0, kDiffNoResult)

// CareerMovieOfRank
static void decomp_002E50D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v8 = self * 0x40 + 0x4ACBF8;
    return ret(call(f_003A72D8, 0x2E50FC, v8, i32(0x3D93D8)) == 0 ? 0 : v8);
}
DECOMP_PORT(002E50D0, 0)

// CareerPurseMultiplier
static void decomp_002E5118(void) {
    return ret_f(f32(0x4AE4B8), 0x4B0000);
}
DECOMP_PORT(002E5118, kDiffFloatRet | kDiffNoResult)

// CareerRankOfName
static void decomp_002E5128(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v20;
    int32_t v21;
    int32_t v11 = 0x4AB338;
    int32_t v13 = 0;
    for (;;) {
        v20 = v13 + 1;
        if (call(f_003A72D8, 0x2E5164, v11, self) == 0) {
            i32(b) = v13;
            v21 = 1;
            break;
        }
        int32_t v27 = v11 + 0x80;
        if (call(f_003A72D8, 0x2E5184, v11 + 0x40, self) != 0) {
            v20 = v13 + 2;
            v13 += 3;
            if (call(f_003A72D8, 0x2E5198, v27, self) != 0) {
                v11 += 0xC0;
                if (v13 < 0x63) continue;
                v21 = 0;
                break;
            }
        }
        i32(b) = v20;
        v21 = 1;
        break;
    }
    return ret(v21);
}
DECOMP_PORT(002E5128, 0)

// CareerNameOfRank
static void decomp_002E51E0(void) {
    const int32_t self = arg(0);
    return ret(self * 0x40 + 0x4AB338);
}
DECOMP_PORT(002E51E0, 0)

// CareerLastRank
static void decomp_002E51F8(void) {
    return ret(0x63);
}
DECOMP_PORT(002E51F8, 0)

// CareerEveCount
static void decomp_002E5238(void) {
    return ret(career_lists::eve_count());
}
DECOMP_PORT(002E5238, 0)

// CareerEveInfo
static void decomp_002E5248(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v14;
    int32_t i = 0;
    if (career_lists::eve_count() > 0) {
        for (;;) {
            v14 = i * 0xC + 0x4AB158;
            ++i;
            if (i32(v14) == self) return ret(v14);
            if (i >= career_lists::eve_count()) break;
        }
    }
    call(f_00331DF0, 0x2E52A4, 0x41F188 /* "cinfo: Couldn't find eve %d in my list (of %d)" */, self, career_lists::eve_count());
    v14 = 0;
    return ret(v14);
}
DECOMP_PORT(002E5248, 0)

// CareerEveAt
static void decomp_002E52B8(void) {
    const int32_t self = arg(0);
    return ret(self * 0xC + 0x4AB158);
}
DECOMP_PORT(002E52B8, 0)

// CareerEvesEnd
static void decomp_002E52D0(void) {
    i32(0x3D93E4) = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(002E52D0, kDiffNoResult)

// CareerEvesBegin
static void decomp_002E52E0(void) {
    Frame frame(0x10);
    i32(0x3D93E4) = 1;
    call(f_002E4560, 0x2E52F8);
    call(f_002E4800, 0x2E5300);
    call(f_002E4A58, 0x2E5308);
    i32(0x4AE4BC) = -1;
    i32(0x4AE4C0) = 0;
    return ret(-1);
}
DECOMP_PORT(002E52E0, kDiffNoResult)

// MaltshopPickRivals
static void decomp_002E5328(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v11;
    int32_t i;
    int32_t v24;
    int32_t v25;
    int32_t v35;
    int32_t v36;
    int32_t v38;
    int32_t v39;
    int32_t v41;
    int32_t v49;
    int32_t v52;
    int32_t v54;
    int32_t v57;
    int32_t j;
    int32_t v59;
    int32_t v60;
    int32_t v61;
    int32_t v66;
    int32_t v67;
    int32_t v75;
    int32_t v76;
    int32_t v79;
    int32_t v82;
    int32_t v83;
    int32_t v85;
    int32_t v86;
    int32_t v87;
    int32_t v90;
    int32_t v91;
    int32_t v101;
    v11 = b;
    i = 0;
    if (v11 <= 0) {
        i32(frame.sp + 0x6C) = frame.sp + 0x50;
        i32(frame.sp + 0x60) = frame.sp + 0x54;
        i32(frame.sp + 0x64) = frame.sp + 0x58;
        v24 = v11 + 1;
        i32(frame.sp + 0x5C) = v11 * 4;
    } else {
        i32(frame.sp + 0x6C) = frame.sp + 0x50;
        i32(frame.sp + 0x60) = frame.sp + 0x54;
        i32(frame.sp + 0x64) = frame.sp + 0x58;
        v24 = v11 + 1;
        i32(frame.sp + 0x5C) = v11 * 4;
        for (;;) {
            v25 = i * 4;
            ++i;
            i32(frame.sp + v25) = i32(v25 + self);
            if (i >= b) break;
        }
    }
    i32(frame.sp + 0x68) = 0;
    i32(frame.sp + 0x70) = 1;
    v35 = 0;
    v36 = 0;
    for (;;) {
        v38 = v36;
        v39 = i32(0x4AE4D8);
        v41 = 1;
        if (v36 >= v39) {
            v41 = 0;
            v38 = v39 * 2 - 1 - v36;
        }
        v49 = 1;
        v52 = i32(v38 * 0x44 + career_lists::away_challenges() + 4);
        i32(frame.sp + 0x80) = v41;
        i32(frame.sp + 0x90) = v35;
        v54 = call(f_00128AF0, 0x2E5444, v52);
        v57 = i32(v54 + 4);
        j = 0;
        v59 = i32(frame.sp + 0x80);
        v35 = i32(frame.sp + 0x90);
        if (v11 <= 0) {
            v60 = v36 + 1;
        } else {
            v60 = v36 + 1;
            v61 = j * 4;
            for (;;) {
                ++j;
                v49 = i32(frame.sp + v61) == v57 ? 0 : v49;
                if (j >= v11) break;
                v61 = j * 4;
                if (v49 == 0) break;
            }
        }
        v66 = v35 < 5;
        if (v49 != 0) {
            v67 = i32(frame.sp + 0x6C);
            if (v59 != 0) {
                i32(frame.sp + 0x90) = v35;
                call(f_002E0CE0, 0x2E54B4, v38, v67, i32(frame.sp + 0x60), i32(frame.sp + 0x64));
                v35 = i32(frame.sp + 0x90);
                v49 = i32(frame.sp + 0x54) != 0 ? 0 : v49;
            }
            v75 = i32(frame.sp + 0x5C);
            if (v49 != 0) {
                v11 = v24;
                v76 = i32(frame.sp + 0x68);
                i32(frame.sp + v75) = v57;
                v79 = v24 * 4;
                v35 = i32(frame.sp + 0x70);
                ++v24;
                i32(v76 + c) = v52;
                i32(frame.sp + 0x5C) = v79;
                i32(frame.sp + 0x68) = v35 * 4;
                i32(frame.sp + 0x70) = v35 + 1;
            }
            v66 = v35 < 5;
        }
        v36 = v60;
        if (v66 == 0) {
            v82 = 0;
            v83 = 1;
            v85 = 1;
L2E5524:
            for (;;) {
                v86 = v82 * 4;
                v87 = v85 * 4;
                for (;;) {
                    v90 = i32(v86 + c);
                    v91 = i32(v87 + c);
                    ++v85;
                    if (v90 == v91) call(f_00331DF0, 0x2E5560, 0x41F488 /* "maltshop: chose duplicate challengers %d and %d, please tell" */, v90, v90, v90, v91);
                    v87 = v85 * 4;
                    if (v85 >= 5) {
                        for (;;) {
                            v82 = v83;
                            v101 = v82 < 5;
                            v83 = v82 + 1;
                            if (v101 == 0) return ret(v101);
                            v85 = v83;
                            if (v83 < 5) goto L2E5524;
                        }
                    }
                }
            }
        }
    }
}
DECOMP_PORT(002E5328, kDiffNoResult)

// CareerChallengeResults
static void decomp_002E55B0(void) {
    Frame frame(0xD60);
#ifndef DECOMP_PARITY_TEST
    career_trace::log_ee("CareerChallengeResults", 0x002E55B0u);
#endif
    int32_t v18;
    int32_t v22;
    int32_t v23;
    int32_t i;
    int32_t v26;
    int32_t v31;
    int32_t v40;
    int32_t v44;
    int32_t v54;
    int32_t v55;
    int32_t v72;
    call(f_00124F60, 0x2E55D8);
    call(f_00124F78, 0x2E55E0);
    v18 = call(f_002E0F30, 0x2E55EC, frame.sp + 0xCD0, frame.sp);
    v22 = i32(frame.sp + 4);
    if (v18 != 0) {
        v23 = -1;
        i = 0;
        if (v22 <= 0) {
            v26 = frame.sp + 0x1C;
        } else {
            v26 = frame.sp + 0x1C;
            for (;;) {
                v31 = call(f_002E1710, 0x2E561C);
                v23 = i32(frame.sp + i * 0x10 + 0x18) == v31 ? i : v23;
                ++i;
                if (i >= i32(frame.sp + 4)) break;
                v40 = v23 * 0x10;
                if (v23 != -1) goto L2E5660;
            }
        }
        v40 = v23 * 0x10;
L2E5660:
        v44 = career_lists::challenge_is_home();
        if (i32(v26 + v40) != 1) {
            v72 = career_lists::challenge();
            if (v44 == 0) {
                call(f_002E0E10, 0x2E56FC, career_lists::challenge());
                call(f_002E1D48, 0x2E571C, i32(career_lists::challenge() * 0x44 + career_lists::away_challenges() + 8));
            } else {
                call(f_002E1D48, 0x2E56EC, i32(v72 * 0x44 + career_lists::home_challenges() + 8));
            }
        } else {
            if (v44 == 0) {
                call(f_002E0E40, 0x2E56A0, career_lists::challenge());
                v54 = career_lists::challenge() * 0x44;
                v55 = career_lists::away_challenges();
            } else {
                call(f_002E0CC0, 0x2E5680, career_lists::challenge());
                v54 = career_lists::challenge() * 0x44;
                v55 = career_lists::home_challenges();
            }
            call(f_002E1D60, 0x2E56C0, i32(v54 + v55 + 8));
        }
    }
    career_lists::challenge() = -1;
    return ret(-1);
}
DECOMP_PORT(002E55B0, kDiffNoResult)

// CareerLoadChallengesVal
static void decomp_002E5758(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v146;
    int32_t v19;
    int32_t v152;
    int32_t v155;
    int32_t v34;
    int32_t v35;
    int32_t v162;
    int32_t v39;
    int32_t v169;
    int32_t v45;
    int32_t v48;
    int32_t v49;
    int32_t v51;
    int32_t v181;
    int32_t i;
    int32_t v184;
    int32_t v190;
    int32_t v63;
    int32_t v65;
    int32_t v68;
    int32_t v196;
    int32_t v71;
    int32_t v77;
    int32_t v80;
    int32_t v213;
    int32_t v86;
    int32_t v220;
    int32_t v100;
    int32_t v229;
    int32_t v230;
    int32_t v103;
    int32_t v231;
    int32_t v240;
    int32_t v118;
    int32_t v122;
    int32_t v123;
    i32(frame.sp + 4) = d;
    i32(self) = 0;
    i32(frame.sp) = c;
    i32(frame.sp + 8) = e;
    v19 = call(f_00134DD0, 0x2E57A0, b);
    i32(frame.sp + 0xC) = v19;
    i32(frame.sp + 0x10) = 1;
    v34 = call_at(i32(i32(v19) + 0xC), 0x2E57C0, v19, 0);
    if (i32(self) < i32(frame.sp + 4)) {
        if (v34 == 0) {
            v240 = i32(self);
            goto L2E5ACC;
        }
        v35 = i32(v34);
        for (;;) {
            v39 = call_at(i32(v35 + 8), 0x2E57EC, v34);
            v45 = call(f_003A72D8, 0x2E57FC, v39, 0x41F578 /* "challenge" */);
            v48 = i32(frame.sp + 0x10);
            if (v45 != 0) {
                v190 = v48 + 1;
            } else {
                v49 = i32(frame.sp);
                v51 = i32(self);
                call(f_003A5FD0, 0x2E5828, v49 + v51 * 0x44, 0, 0x44);
                v63 = i32(self);
                v65 = i32(i32(v34) + 0x1C);
                i32(v49 + v51 * 0x44) = v63;
                v68 = call_at(v65, 0x2E5848, v34, 0x41F588 /* "leader_id" */, v63);
                v71 = i32(v34);
                i32(v49 + v51 * 0x44 + 4) = v68;
                v77 = call_at(i32(v71 + 0x1C), 0x2E5864, v34, 0x41F598 /* "bet" */);
                v80 = i32(v34);
                i32(v49 + v51 * 0x44 + 8) = v77;
                v86 = call_at(i32(v80 + 0x14), 0x2E5880, v34, 0x41F5A0 /* "hometown" */);
                call(f_003A778C, 0x2E588C, v49 + v51 * 0x44 + 0xC, v86);
                v100 = call_at(i32(i32(v34) + 0x1C), 0x2E58A4, v34, 0x41F5B0 /* "max_cars" */);
                v103 = i32(v34);
                i32(v49 + v51 * 0x44 + 0x30) = v100;
                if (call_at(i32(v103 + 0xC), 0x2E58C0, v34, 0x41F5C0 /* "speed_factor" */) == 0) {
                    v123 = i32(self);
                } else {
                    v118 = call_at(i32(i32(v34) + 0xC), 0x2E58E0, v34, 0x41F5D0 /* "skill_range" */);
                    v122 = i32(frame.sp + 8);
                    if (v118 != 0) goto L2E5900;
                    v123 = i32(self);
                }
                call(f_00331DF0, 0x2E58FC, 0x41F5E0 /* "MaltShop: Challenge %d doesn't have both speed_factor and sk" */, v123 + 1);
                v122 = i32(frame.sp + 8);
L2E5900:
                if (v122 == 0) {
                    v146 = i32(v34);
                } else if (call_at(i32(i32(v34) + 0xC), 0x2E591C, v34, 0x41F628 /* "rep_required" */) != 0) {
                    v146 = i32(v34);
                } else {
                    call(f_00331DF0, 0x2E5938, 0x41F638 /* "MaltShop: Homebase challenge %d doesn't have a rep_required" */, i32(self) + 1);
                    v146 = i32(v34);
                }
                v152 = call_at(i32(v146 + 0x20), 0x2E5958, v34, 0x41F628 /* "rep_required" */, 0);
                v155 = i32(v34);
                i32(v49 + v51 * 0x44 + 0x2C) = v152;
                v162 = call_at(i32(v155 + 0x20), 0x2E5978, v34, 0x41F678 /* "laps" */, 1);
                i32(v49 + v51 * 0x44 + 0x34) = v162;
                if (i32(frame.sp + 8) == 0) {
                    if (v162 != 1) {
                        i32(v49 + v51 * 0x44 + 0x34) = 1;
                        call(f_00331E48, 0x2E59A8, 0x41F680 /* "special message for Owen.... programmers rule!" */);
                    }
                    v169 = 0x41F6C0 /* "welch" */;
                } else {
                    v169 = 0x41F6B0 /* "homebase" */;
                }
                v181 = 0;
                i = 0;
                v184 = call_at(i32(i32(v34) + 0x18), 0x2E59D0, v34, 0x41F6C8 /* "track" */, v169);
                v190 = i32(frame.sp + 0x10) + 1;
                for (;;) {
                    if (i >= call(f_00109E40, 0x2E5A18) || v181 != 0) {
                        if (v181 != 0) {
                            v213 = i32(v34);
                        } else {
                            call(f_00331DF0, 0x2E5A4C, 0x41F6D0 /* "maltshop: Couldn't find track %s for challenge %d" */, v184, i32(self) + 1);
                            v213 = i32(v34);
                        }
                        v220 = call_at(i32(v213 + 0x18), 0x2E5A68, v34, 0x41F708 /* "event_type" */, 0x41F718 /* "normal_race" */);
                        i32(v49 + v51 * 0x44 + 0x3C) = call(f_0010AF28, 0x2E5A70, v220);
                        i32(v49 + v51 * 0x44 + 0x40) = v34;
                        i32(self) = i32(self) + 1;
                        break;
                    }
                    v196 = call(f_00109E08, 0x2E59F0, i);
                    ++i;
                    if (call(f_003A72D8, 0x2E5A00, v196, v184) == 0) {
                        i32(v49 + v51 * 0x44 + 0x38) = v196;
                        v181 = 1;
                    }
                }
            }
            v229 = i32(frame.sp + 0xC);
            v230 = i32(frame.sp + 0x10);
            v231 = i32(v229);
            i32(frame.sp + 0x10) = v190;
            v34 = call_at(i32(v231 + 0xC), 0x2E5AA8, v229, v230);
            if (i32(self) >= i32(frame.sp + 4)) {
                v240 = i32(self);
                goto L2E5ACC;
            }
            if (v34 == 0) break;
            v35 = i32(v34);
        }
    }
    v240 = i32(self);
L2E5ACC:
    call(f_002E5B08, 0x2E5AD4, i32(frame.sp), v240);
    return ret(i32(frame.sp + 0xC));
}
DECOMP_PORT_INSIDE(002E5758, 0)

// MaltshopCheckRivals
static void decomp_002E5B08(void) {
    Frame frame(0xA0);
    int32_t v60 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10;
    int32_t v12;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v27;
    int32_t v34;
    int32_t v35;
    int32_t v38;
    int32_t v41;
    v10 = -1;
    v12 = 0;
    if (b > 0) {
        v19 = 0;
        for (;;) {
            v20 = 0;
            v21 = v12 + 1;
            for (;;) {
                if (v20 >= call(f_0012A550, 0x2E5BCC) || v19 != 0) {
                    if (v19 != 0) {
                        v12 = v21;
                    } else {
                        call(f_00331DF0, 0x2E5C04, 0x41F798 /* "maltshop: couldn't find driver with id %d (challenge %d)" */, i32(v12 * 0x44 + self + 4), v12);
                        v12 = v21;
                    }
                    v60 = v12 < b;
                    v19 = 0;
                    if (v60 != 0) break;
                    return ret(v60);
                }
                v27 = call(f_0012A608, 0x2E5B68, v20);
                v34 = i32(v27 + 4);
                v35 = v12 * 0x44 + self;
                if (v34 != i32(v35 + 4)) {
                    ++v20;
                } else {
                    v19 = 1;
                    if (v10 != -1) {
                        v38 = i32(v27 + 0x48);
                        v41 = v10;
                        if (v10 + 3 >= v38) goto L2E5BBC;
                        call(f_00331DF0, 0x2E5BB8, 0x41F728 /* "maltshop: Driver for challenge %d (id %d) has a much worse r" */, v12, v34, v38, i32(v35 - 0x40), v41);
                    }
                    v38 = i32(v27 + 0x48);
L2E5BBC:
                    v10 = v38;
                    ++v20;
                }
            }
        }
    }
    return ret(v60);
}
DECOMP_PORT(002E5B08, kDiffNoResult)

// CareerChallengeStart
static void decomp_002E5C48(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
#ifndef DECOMP_PARITY_TEST
    if (career_trace::enabled()) {
        char chall[64];
        career_trace::safe_cstr(static_cast<uint32_t>(b + 8), chall, sizeof(chall));
        career_trace::log_ee("CareerChallengeStart", 0x002E5C48u, "rival=\"%s\" arg2=%d", chall, c);
    }
#endif
    int32_t v52;
    int32_t v62;
    int32_t i = 0;
    call(f_003A5FD0, 0x2E5C8C, frame.sp, 0, 0x84);
    int32_t v24 = call(f_00125590, 0x2E5C94);
    int32_t v27 = i32(self + 0x38);
    i32(frame.sp) = v24;
    i32(frame.sp + 4) = 0;
    call(f_003A778C, 0x2E5CAC, frame.sp + 8, v27);
    call(f_003A7068, 0x2E5CC0, frame.sp + 0x28, 0x41F818 /* "%s's Challenge" */, b + 8);
    int32_t v40 = i32(b + 0x4C);
    i32(frame.sp + 0x70) = 1;
    i32(frame.sp + 0x6C) = 1;
    i32(frame.sp + 0x68) = 1;
    int32_t v42 = call(f_0012A508, 0x2E5CD8, v40);
    i32(frame.sp + 0x74) = i32(v42 + 0x40);
    f32(frame.sp + 0x78) = 13.5f;
    for (;;) {
        if (i >= i32(frame.sp)) {
            v62 = i32(self + 0x40);
            break;
        }
        v52 = call(f_00125558, 0x2E5D08, i);
        if (call(f_003A72D8, 0x2E5D18, v52 + 8, i32(self + 0x38)) == 0) {
            f32(frame.sp + 0x78) = f32(v52 + 0x78);
            v62 = i32(self + 0x40);
            break;
        }
        ++i;
    }
    i32(frame.sp + 0x80) = v62;
    call(f_00125008, 0x2E5D38, frame.sp);
    call(f_003A5FD0, 0x2E5D48, frame.sp + 0x90, 0, 0x28);
    int32_t v73 = call(f_001253A0, 0x2E5D50);
    int32_t v76 = i32(self + 0x34);
    int32_t v78 = i32(self + 0x3C);
    i32(frame.sp + 0x90) = v73;
    int32_t v84 = 2;
    i32(frame.sp + 0x94) = i32(frame.sp);
    i32(frame.sp + 0x98) = v78;
    i32(frame.sp + 0x9C) = v76 * 0xA;
    if (c != 1) v84 = i32(self + 0x30);
    i32(frame.sp + 0xA0) = v84;
    if (call(f_003A72D8, 0x2E5D94, frame.sp + 8, 0x41F6B0 /* "homebase" */) != 0) {
        int32_t v94 = i32(self + 0x40);
        i32(frame.sp + 0xA4) = call_at(i32(i32(v94) + 0x20), 0x2E5DC4, v94, 0x41F828 /* "opt_terrain" */, 0);
    } else {
        i32(frame.sp + 0xA4) = call(f_0036A2A0, 0x2E5DA4, i32(frame.sp + 0x98));
    }
    int32_t v104 = i32(self + 0x40);
    i32(frame.sp + 0xB4) = 1;
    i32(frame.sp + 0xB0) = v104;
    i32(frame.sp + 0xA8) = 1;
    i32(frame.sp + 0xAC) = 0;
    call(f_00124F90, 0x2E5DE8, frame.sp + 0x90);
    return ret(call(f_002E2F38, 0x2E5DF0, i32(frame.sp)));
}
DECOMP_PORT(002E5C48, kDiffNoResult)

// CareerChallengeGrid
static void decomp_002E5E18(void) {
    Frame frame(0x1B0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v4 = 2;
    i32(frame.sp + 0x100) = b;
    if (c != 1) v4 = i32(self + 0x30);
    int32_t i = 1;
    int32_t v19 = i32(self + 4);
    int32_t v20 = i32(i32(frame.sp + 0x100) + 0x4C);
    i32(frame.sp) = v4;
    i32(frame.sp + 0x104) = 1;
    i32(frame.sp + 4) = v19;
    i32(frame.sp + 0x7C) = v4;
    int32_t v22 = call(f_0012A508, 0x2E5E80, v20);
    int32_t v26 = frame.sp + 0x84;
    int32_t v28 = i32(i32(frame.sp + 0x100) + 0x48);
    i32(frame.sp + 0x80) = i32(v22 + 4);
    for (;;) {
        int32_t v29 = call(f_0012A270, 0x2E5F90);
        int32_t v36 = i32(frame.sp + 0x104);
        if (i < i32(frame.sp) - v29) {
            v28 += v36;
            int32_t v71 = 0;
            if (v28 >= 0x3E8) {
                int32_t v74 = i32(i32(frame.sp + 0x100) + 0x48);
                i32(frame.sp + 0x104) = -1;
                v28 = v74 - 1;
            }
            int32_t k = 0;
            for (;;) {
                if (k >= call(f_0012A550, 0x2E5EEC) || v71 != 0) {
                    if (v71 == 0) break;
                    int32_t m = 0;
                    int32_t v89 = 0;
                    int32_t v90 = call(f_0012A508, 0x2E5F18, i32(v71 + 0x4C));
                    if (i > 0) {
                        int32_t v96 = m * 4;
                        for (;;) {
                            ++m;
                            int32_t v99 = call(f_0012A460, 0x2E5F40, i32(frame.sp + v96 + 0x80));
                            v89 = call(f_003A72D8, 0x2E5F4C, v99 + 8, v90 + 8) == 0 ? 1 : v89;
                            if (m >= i) break;
                            v96 = m * 4;
                            if (v89 != 0) break;
                        }
                        if (v89 != 0) break;
                    }
                    ++i;
                    i32(v26 - 0x7C) = i32(v71 + 4);
                    i32(v26) = i32(v90 + 4);
                    v26 += 4;
                    break;
                }
                int32_t v81 = call(f_0012A608, 0x2E5ED0, k);
                ++k;
                v71 = i32(v81 + 0x48) != v28 ? 0 : v81;
            }
        } else {
            int32_t v39 = i * 4 + frame.sp + 0x80;
            int32_t j = 0;
            for (;;) {
                if (j >= call(f_0012A270, 0x2E5FE8)) return ret(call(f_002E2D50, 0x2E5FFC, frame.sp));
                int32_t v61 = call(f_0012A2D8, 0x2E5FC0, j);
                int32_t v65 = j;
                ++j;
                i32(v39 - 0x7C) = i32(v61 + 4);
                int32_t v66 = call(f_0012A280, 0x2E5FD4, v65);
                i32(v39) = i32(v66 + 4);
                v39 += 4;
            }
        }
    }
}
DECOMP_PORT(002E5E18, kDiffNoResult)
