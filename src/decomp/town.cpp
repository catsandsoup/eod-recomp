// The town: its pages and what they lead to.
// Files: arenacb.gtx, tumain.lyt, tumaindrive.lyt, tumainstats.lyt, tumaingoal.lyt, repair.lyt.
// Names it looks up (settings, widgets, parts): TrackUIDo, section_%d, home_eve, progress, status, repair, restart, exit, drive, upgrade, rank,
// tablist, save, paintkit, goal_bar, chassis, money, goal, car_bar, paint, switch, rankings, lastevent, goal_long, old_rank, done, goal_rank,
// Repair, cancel, stats_money, repair_amt, cost, perm_damage, salvage, repair_bar, left_arrow, right_arrow, Sorry, prompt, car1, durability,
// durability_bar, status2, car2, is_demo2, is_demo1, status1, car3, is_demo3, status3, car4, is_demo4, status4, speed, speed_bar, handling,
// handling_bar.
// State: 0x3E5A00, 0x4DD298, 0x4DD2A0, 0x4DD290, 0x3E5A04, 0x3E5A08, 0x42AF24, 0x42AF25, 0x3E5B2C, 0x3E5B34.
// Called by: race_loop, town_pages, tutorial, career_run, race_screens, town_places, career_counters, career_saving, career_eves.
// Native code around it: hle_career.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#ifndef DECOMP_PARITY_TEST
#include "../career_trace.h"
#endif

extern "C" {
void f_0010A2F8(void), f_001155C8(void), f_00115758(void), f_00115760(void), f_00115A78(void), f_00119290(void), f_0011F538(void);
void f_0011F9E8(void), f_0011FEE8(void), f_00120650(void), f_00120F58(void), f_00120FB8(void), f_00125298(void), f_001252F0(void);
void f_00125558(void), f_00125590(void), f_00128AF0(void), f_0012A2D8(void), f_0012A550(void), f_0012A608(void), f_0012C5D8(void);
void f_0012C828(void), f_0012C898(void), f_0012D670(void), f_0012E6C0(void), f_0012E6D0(void), f_0012E6E0(void), f_0013D448(void);
void f_00164050(void), f_00164318(void), f_0016F470(void), f_0016F480(void), f_0016F510(void), f_00175468(void), f_00175648(void);
void f_001766F8(void), f_001767A8(void), f_00177320(void), f_00179878(void), f_001D2DC8(void), f_001D2F90(void), f_001D41B0(void);
void f_001F0D68(void), f_001F0D88(void), f_0020E7B0(void), f_0020EAF8(void), f_0020EEC0(void), f_0020F168(void), f_00210E50(void);
void f_00211590(void), f_00237750(void), f_00237760(void), f_002393A8(void), f_0023CE70(void), f_0023CE80(void), f_0023CF40(void);
void f_0023CF80(void), f_0023CFF0(void), f_0023D080(void), f_0026A6B8(void), f_0026A6F0(void), f_0026A728(void), f_0026A760(void);
void f_00270C10(void), f_00271500(void), f_00271878(void), f_00271930(void), f_00271D08(void), f_00271D50(void), f_00275420(void);
void f_002754E8(void), f_0027F8D8(void), f_0027F8E8(void), f_00298900(void), f_002A3478(void), f_002C18B8(void), f_002CE150(void);
void f_002CE158(void), f_002D5CF0(void), f_002D60B0(void), f_002DD5B8(void), f_002DD708(void), f_002DD710(void), f_002DD718(void);
void f_002DE1B0(void), f_002DEC38(void), f_002E0018(void), f_002E0098(void), f_002E03C8(void), f_002E06A0(void), f_002E0F10(void);
void f_002E1638(void), f_002E1BA0(void), f_002E1BB0(void), f_002E1D18(void), f_002E1D98(void), f_002E2318(void), f_002E23A8(void);
void f_002E2420(void), f_002E25A0(void), f_002E2708(void), f_002E27F8(void), f_002E2838(void), f_002E2850(void), f_002E2A70(void);
void f_002E2B50(void), f_002E2B80(void), f_002E2EC8(void), f_002E2ED8(void), f_002E2F00(void), f_002E2F98(void), f_002E4178(void);
void f_002E41C0(void), f_002E41E0(void), f_002E4220(void), f_002E4230(void), f_002E4280(void), f_002E44D8(void), f_002E5038(void);
void f_002E5088(void), f_002E5098(void), f_002E50B0(void), f_002E50C0(void), f_002E51F8(void), f_002E52D0(void), f_002E52E0(void);
void f_002E5328(void), f_002E63E0(void), f_002E6458(void), f_002E6BC8(void), f_002E6C08(void), f_00331DF0(void), f_00331E48(void);
void f_00337718(void), f_0033C150(void), f_0033C2C8(void), f_0033EC78(void), f_0034D5C0(void), f_0034FC78(void), f_00369840(void);
void f_00369868(void), f_003698A8(void), f_003698E0(void), f_003698E8(void), f_00369B68(void), f_00369C90(void), f_00369DB8(void);
void f_0036A058(void), f_0036A0C0(void), f_0036A170(void), f_0036A1F8(void), f_0036A360(void), f_0036A368(void), f_0036A550(void);
void f_0036ACE0(void), f_0036B0A0(void), f_0036B4B8(void), f_0036BB20(void), f_0036D0B0(void), f_0036D230(void), f_0036D278(void);
void f_0036D300(void), f_0036D330(void), f_0036D3D0(void), f_0036D4E8(void), f_0036D620(void), f_0036D740(void), f_0036D7A8(void);
void f_0036D9C8(void), f_0036DA20(void), f_0036DE90(void), f_0036E118(void), f_0036E8A8(void), f_003711E8(void), f_00372528(void);
void f_00372C80(void), f_00373C78(void), f_0037ECB8(void), f_00380C98(void), f_00382380(void), f_00383770(void), f_00383A98(void);
void f_00383D30(void), f_00384510(void), f_00384A18(void), f_00384A70(void), f_00386280(void), f_003A5FD0(void), f_003A7068(void);
void f_003A778C(void);
}

using namespace decomp_lang;

// TownRun
static void decomp_003694D0(void) {
    Frame frame(0x4570);
    const SetupOwner setup(frame.sp);
    if (i32(0x3E5A04) == 0) call(f_0011F538, 0x369508, 0x42ADD8 /* "TrackUIDo" */);
    int32_t v17 = call(f_0036A170, 0x369510);
    call(f_00125558, 0x369524, v17);
    int32_t v28 = call(f_002E2EC8, 0x36952C);
    call(f_002E2318, 0x369534, v28);
    call(f_00210E50, 0x36953C, frame.sp);
    call(f_002A3478, 0x369544, frame.sp + 0x3C30);
    call(f_0036A0C0, 0x369550, frame.sp, v17);
    call(f_003698E8, 0x36955C, frame.sp + 0x3C80);
    call(f_0011F9E8, 0x369570, frame.sp, frame.sp + 0x3C80, 2, 0);
    for (;;) {
        if (call(f_00120FB8, 0x369664) == 0) {
            call(f_0011FEE8, 0x369678, frame.sp, frame.sp + 0x3C80, 0);
            call(f_002E4220, 0x369680);
            return ret(call(f_002E23A8, 0x369688));
        }
        call(f_00120650, 0x369580, frame.sp, frame.sp + 0x3C80);
        i32(frame.sp + 0x3C6C) = call(f_00369B68, 0x369588, i32(frame.sp + 0x3C44));
        if (i32(frame.sp + 0x3C44) != 0x8000226) {
            i32(0x3E5A00) = 0;
        } else {
            i32(0x3E5A00) = 1;
        }
        call(f_0023CF80, 0x3695B0);
        call(f_00237760, 0x3695B8);
        call(f_0020E7B0, 0x3695C0, frame.sp);
        call(f_002CE158, 0x3695C8);
        call(f_0026A728, 0x3695D0);
        call(f_0036A1F8, 0x3695D8, 0);
        if (call(f_00369C90, 0x3695E0) == 0) {
            call(f_00175648, 0x369608, 0x1002, 0);
        } else {
            call(f_00175648, 0x3695F4, 0x5200, 0);
        }
        call(f_00115760, 0x369610, frame.sp);
        call(f_00369868, 0x369618);
        call(f_0026A760, 0x369620);
        call(f_002CE150, 0x369628);
        call(f_0020EAF8, 0x369630, frame.sp);
        call(f_002D5CF0, 0x369638);
        call(f_00211590, 0x369640);
        call(f_00237750, 0x369648);
        i32(0x3E5A00) = 0;
        call(f_00120F58, 0x369654, frame.sp);
        call(f_002E2B50, 0x36965C);
    }
}
DECOMP_PORT(003694D0, kDiffNoResult)

// TownBegin
static void decomp_003696A8(void) {
    Frame frame(0x20);
    int32_t v4 = call(f_0036A170, 0x3696BC);
    int32_t v10 = call(f_001252F0, 0x3696C8, v4, 0);
    call(f_002C18B8, 0x3696D0, i32(v10));
    i8(0x3E5A10) = u8(0x42ADD0);
    f32(0x3E5B10) = call_f(f_0023D080, 0x3696E8);
    call(f_0023CF40, 0x3696F4, 0x3E5A10);
    call(f_0023CF80, 0x3696FC);
    call(f_0026A6F0, 0x369704);
    i32(0x3E5A04) = 1;
    call(f_002E06A0, 0x369714);
    call(f_002E52E0, 0x36971C);
    call(f_002E6458, 0x369724);
    call(f_002E2F98, 0x36972C);
    call(f_002E6C08, 0x369734);
    return tail(frame, f_002DEC38);
}
DECOMP_PORT(003696A8, kDiffNoResult)

// TownEnd
static void decomp_00369748(void) {
    Frame frame(0x20);
    call(f_002E0018, 0x36975C);
    call(f_002E6BC8, 0x369764);
    call(f_002E44D8, 0x36976C);
    call(f_002E63E0, 0x369774);
    call(f_002E52D0, 0x36977C);
    call(f_002E0098, 0x369784);
    call(f_0023CE70, 0x36978C, 0x3E5A10);
    call(f_0023CFF0, 0x369794, Num(f32(0x3E5B10)));
    call(f_0026A6B8, 0x36979C);
    return tail(frame, f_0023CE80);
}
DECOMP_PORT(00369748, kDiffNoResult)

// TownStep
static void decomp_003697B0(void) {
    Frame frame(0x10);
    const int32_t d = arg(3);
    call(f_00383D30, 0x3697C0, kKeep, kKeep, kKeep, d);
    int32_t v8 = i32(0x3E5A00);
    if (v8 != 0) {
        v8 = call(f_0016F510, 0x3697D8) ^ 9;
        if (v8 != 0) {
            v8 = call(f_001767A8, 0x3697F0) & 0x4000;
            if (v8 == 0) {
                call(f_00179878, 0x369804, 1);
                call(f_00115758, 0x36980C);
                call(f_00369DB8, 0x369814);
                call(f_001155C8, 0x36981C);
                call(f_00179878, 0x369824, 0);
                return tail(frame, f_0016F470);
            }
        }
    }
    return ret(v8);
}
DECOMP_PORT(003697B0, kDiffNoResult)

// TownStoreDamageJump
static void decomp_00369838(void) {
    return tail(f_0036A058);
}
DECOMP_PORT(00369838, kDiffNoResult)

// TownMenuHooksSet
static void decomp_00369840(void) {
    Frame frame(0x10);
    call(f_0027F8D8, 0x369854, 0x3698A8);
    return tail(frame, f_0027F8E8, 0x3698E0);
}
DECOMP_PORT(00369840, kDiffNoResult)

// TownLeave
static void decomp_00369868(void) {
    Frame frame(0x10);
    call(f_0036A058, 0x369878);
    i32(0x3E5A08) = 0;
    call(f_0027F8E8, 0x369888, 0);
    call(f_0027F8D8, 0x369890, 0);
    call(f_00384510, 0x369898);
    return tail(frame, f_00164318);
}
DECOMP_PORT(00369868, kDiffNoResult)

// TownMenuDrawBehind
static void decomp_003698A8(void) {
    Frame frame(0x10);
    call(f_0036A360, 0x3698B8);
    call(f_001D41B0, 0x3698C8, 0x1F, 0, 0);
    return tail(frame, f_0020F168, kKeep, 0);
}
DECOMP_PORT(003698A8, 0)

// TownMenuAfterFrame
static void decomp_003698E0(void) {
    return tail(f_0020EEC0);
}
DECOMP_PORT(003698E0, 0)

// HomebaseBuildMenu
static void decomp_003698E8(void) {
    Frame frame(0x130);
    const int32_t self = arg(0);
    int32_t v103;
    int32_t v112;
    int32_t i = 0;
    call(f_002E4230, 0x369924, frame.sp);
    int32_t v20 = call(f_002E41E0, 0x36992C);
    int32_t v28 = v20 + call(f_002E1BB0, 0x369934) + 5;
    i32(self + 0x444) = v28;
    i32(self) = v28;
    for (;;) {
        if (i >= call(f_002E1BB0, 0x369980)) {
            int32_t v35 = 0;
            int32_t v36 = call(f_002E1BB0, 0x369994);
            int32_t v43 = v36 + call(f_002E41E0, 0x36999C);
            call(f_002E5328, 0x3699B0, frame.sp, v43, frame.sp + 0x40);
            int32_t v50 = i32(frame.sp + 0x40);
            i32(self + 4) = v50;
            int32_t v52 = call(f_00128AF0, 0x3699C0, v50);
            int32_t v56 = i32(frame.sp + 0x44);
            i32(self + 0x448) = i32(v52 + 4);
            i32(self + 8) = v56;
            int32_t v58 = call(f_00128AF0, 0x3699D8, v56);
            int32_t v62 = i32(frame.sp + 0x48);
            i32(self + 0x44C) = i32(v58 + 4);
            i32(self + 0xC) = v62;
            int32_t v64 = call(f_00128AF0, 0x3699F0, v62);
            int32_t v68 = i32(frame.sp + 0x4C);
            i32(self + 0x450) = i32(v64 + 4);
            i32(self + 0x10) = v68;
            int32_t v70 = call(f_00128AF0, 0x369A08, v68);
            int32_t v74 = i32(frame.sp + 0x50);
            i32(self + 0x454) = i32(v70 + 4);
            i32(self + 0x14) = v74;
            int32_t v76 = call(f_00128AF0, 0x369A20, v74);
            i32(self + 0x458) = i32(v76 + 4);
            int32_t v80 = call(f_002E41E0, 0x369A2C);
            int32_t v87 = call(f_002E2EC8, 0x369A34) + 5;
            i32(frame.sp + 0x80) = v80 + v87;
            if (v43 > 0) {
                v87 = v35 * 4;
                for (;;) {
                    int32_t v90 = v35 + 5;
                    int32_t v92 = v90 * 4;
                    i32(self + v92 + 0x448) = i32(frame.sp + v87);
                    int32_t v96 = 0;
                    if (v90 == i32(frame.sp + 0x80)) {
                        ++v35;
                        int32_t v119 = call(f_002E03C8, 0x369B18);
                        int32_t v123 = call(f_0012A2D8, 0x369B20, v119);
                        i32(self + v92 + 4) = i32(v123 + 4);
                        v103 = v35 < v43;
                    } else {
                        int32_t v97 = 0;
                        ++v35;
                        for (;;) {
                            v103 = v35 < v43;
                            if (v97 >= call(f_0012A550, 0x369AF4) || v96 != 0) break;
                            int32_t v105 = call(f_0012A608, 0x369A88, v97);
                            int32_t v108 = i32(v105 + 4);
                            int32_t v109 = 0;
                            int32_t j = 0;
                            if (v96 >= v90) {
                                v112 = v97 + 1;
                            } else {
                                v112 = v97 + 1;
                                int32_t v113 = j * 4;
                                for (;;) {
                                    ++j;
                                    v109 = i32(self + v113 + 4) == v108 ? 1 : v109;
                                    if (j >= v90) break;
                                    v113 = j * 4;
                                    if (v109 != 0) break;
                                }
                            }
                            v97 = v112;
                            if (v109 == 0) {
                                v96 = 1;
                                i32(self + v92 + 4) = v108;
                            }
                        }
                    }
                    v87 = v35 * 4;
                    if (v103 == 0) break;
                }
            }
            return ret(v87);
        }
        int32_t v143 = i + call(f_002E41E0, 0x369958);
        int32_t v145 = call(f_002E4280, 0x369964, i);
        ++i;
        i32(frame.sp + v143 * 4) = i32(v145 + 4);
    }
}
DECOMP_PORT_INSIDE(003698E8, kDiffNoResult)

// TownRankLights
static void decomp_00369B68(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    call(f_003A5FD0, 0x369B88, frame.sp, 0, 0x14);
    if (call(f_002E27F8, 0x369B90, 1) == 0) {
        if (call(f_002E27F8, 0x369BAC, 0) == 0) {
            i32(frame.sp + 8) = 1;
            i32(frame.sp + 4) = 1;
        } else {
            i32(frame.sp + 8) = 1;
            i32(frame.sp) = 1;
        }
    } else {
        i32(frame.sp + 4) = 1;
        i32(frame.sp) = 1;
    }
    if (self != 0x8000226) {
        if (self != 0x8000217) {
            i32(frame.sp + 0x10) = 1;
            return ret((1 << ((i32(frame.sp) == 0) & 0x1F)) | (1 << ((i32(frame.sp + 4) != 0 ? 2 : 3) & 0x1F)) | (1 << ((i32(frame.sp + 8) != 0 ? 4 : 5) & 0x1F)) | (1 << ((i32(frame.sp + 0xC) != 0 ? 6 : 7) & 0x1F)) | (1 << ((i32(frame.sp + 0x10) != 0 ? 8 : 9) & 0x1F)));
        }
    } else if (call(f_002E27F8, 0x369BE0, 0) != 0) return ret((1 << ((i32(frame.sp) == 0) & 0x1F)) | (1 << ((i32(frame.sp + 4) != 0 ? 2 : 3) & 0x1F)) | (1 << ((i32(frame.sp + 8) != 0 ? 4 : 5) & 0x1F)) | (1 << ((i32(frame.sp + 0xC) != 0 ? 6 : 7) & 0x1F)) | (1 << ((i32(frame.sp + 0x10) != 0 ? 8 : 9) & 0x1F)));
    i32(frame.sp + 0x10) = 1;
    i32(frame.sp + 0xC) = 1;
    return ret((1 << ((i32(frame.sp) == 0) & 0x1F)) | (1 << ((i32(frame.sp + 4) != 0 ? 2 : 3) & 0x1F)) | (1 << ((i32(frame.sp + 8) != 0 ? 4 : 5) & 0x1F)) | (1 << ((i32(frame.sp + 0xC) != 0 ? 6 : 7) & 0x1F)) | (1 << ((i32(frame.sp + 0x10) != 0 ? 8 : 9) & 0x1F)));
}
DECOMP_PORT(00369B68, 0)

// TownShowSections
static void decomp_00369C90(void) {
    Frame frame(0x80);
    int32_t v15;
    int32_t v5 = 0;
    if (i32(0x3E5A04) == 0) {
        v15 = v5;
        if (call(f_002E5098, 0x369CE4) == 0) return ret(v15);
        int32_t v23 = call(f_002E5088, 0x369CF4);
        int32_t v27 = call(f_002E0F10, 0x369CFC);
        if (v27 < v23) {
            int32_t v34 = call(f_002E27F8, 0x369D14, 0);
            int32_t v40 = call(f_002E27F8, 0x369D24, 1);
            int32_t v49 = call(f_002E27F8, 0x369D30, 2) != 0 ? 2 : (v40 != 0 ? 1 : (v34 != 0 ? 0 : -1));
            v15 = v5;
            if (v49 < 0) return ret(v15);
            int32_t v51 = call(f_002E2838, 0x369D48, v49);
            if (v51 < v23) {
                v15 = v5;
                if (v51 < v27) return ret(v15);
                v15 = v5;
                if (call(f_002E5038, 0x369D68) != 0) return ret(v15);
                call(f_003A7068, 0x369D84, frame.sp, 0x42AE18 /* "section_%d" */, v49 + 1);
                v5 = 1;
                call(f_001F0D88, 0x369D90, frame.sp);
            }
        }
    } else {
        v15 = v5;
        if (call(f_002E50B0, 0x369CC4) == 0) return ret(v15);
        v5 = call(f_001F0D68, 0x369CD4) != 0;
    }
    v15 = v5;
    return ret(v15);
}
DECOMP_PORT(00369C90, 0)

// TownDrawScene
static void decomp_00369DB8(void) {
    Frame frame(0x80);
    int32_t v136;
    int32_t v15;
    int32_t v16;
    int32_t v51;
    int32_t v62;
    int32_t v79;
    int32_t v95;
    int32_t v107;
    call(f_00177320, 0x369DE8);
    v15 = 0;
    v16 = call(f_0016F510, 0x369DF0);
    call(f_001D41B0, 0x369E08, 0x1F, 0, 0);
    call(f_001D41B0, 0x369E18, 0x1F, 1, 0);
    call(f_001D41B0, 0x369E28, 0x1F, 2, 0);
    call(f_001D41B0, 0x369E38, 0x1F, 3, 0);
    if (call(f_0012E6C0, 0x369E40) == 0) {
        v15 = 1;
        call(f_0012E6D0, 0x369E50);
    }
    v51 = 0;
    if ((uint32_t)v16 < (uint32_t)8) {
        if (v16 == 0) {
            if (i32(0x3E5A04) == 0) {
                v79 = i32(0x3E5A08) != 0 ? 1 : 2;
            } else {
                v79 = 0;
            }
            v51 = 1;
            call(f_0036A368, 0x369E9C, v79);
        } else {
            if (v16 == 1) {
                v51 = call(f_00380C98, 0x369EAC) != 0;
            } else {
                if (v16 == 2) {
                    v51 = call(f_003711E8, 0x369EBC) != 0;
                } else {
                    if (v16 == 3) {
                        v62 = call(f_0036E8A8, 0x369ECC) ^ 2;
                    } else {
                        if (v16 == 4) {
                            v51 = call(f_0037ECB8, 0x369EDC) != 0;
                            goto L369F00;
                        }
                        if (v16 != 7) {
                            v51 = call(f_00384A18, 0x369EEC, v16) != 0;
                            goto L369F00;
                        }
                        v62 = call(f_00384A70, 0x369EFC);
                    }
                    v51 = v62 != 0;
                }
            }
        }
    }
L369F00:
    if (v15 != 0) call(f_0012E6E0, 0x369F10);
    if (v51 != 0) {
        i32(0x3E5A04) = 0;
    } else {
        call(f_0016F480, 0x369F20);
        i32(0x3E5A04) = 0;
    }
    i32(0x3E5A08) = 0;
    if (call(f_002E2B80, 0x369F2C) == 0) {
        v95 = call(f_00115A78, 0x369F3C, 0);
        call(f_001D2F90, 0x369F58, (uint32_t)2 < (uint32_t)v95 ? v95 : 4, Num(2.0f));
        v107 = call(f_00337718, 0x369F60);
        for (;;) {
            if (!(to_float(call(f_00337718, 0x369FA8)) < to_float(v107) + 2000.0f)) break;
            call(f_003698E0, 0x369F80);
            call(f_0034D5C0, 0x369F88);
            call(f_003698A8, 0x369F90);
            call(f_0034FC78, 0x369F98);
            call(f_0033EC78, 0x369FA0);
        }
    }
    v136 = call(f_0033C2C8, 0x369FD8);
    return tail(frame, f_0013D448, v136, 0);
}
DECOMP_PORT(00369DB8, kDiffNoResult)

// TownStaticInit
static void decomp_0036A008(void) {
    Frame frame(0x10);
    call(f_00119290, 0x36A01C, 0x4DD278);
    i32(0x4DD264) = 0x7B;
    i32(0x4DD258) = 0x7F000000;
    i32(0x4DD260) = 0;
    i32(0x4DD270) = 0;
    i32(0x4DD268) = 0;
    i32(0x4DD26C) = 0;
    return ret(0x4DD260);
}
DECOMP_PORT(0036A008, 0)

// TownStoreDamage
static void decomp_0036A058(void) {
    Frame frame(0x2D0);
    int32_t v8;
    int32_t i = 0;
    for (;;) {
        v8 = i < call(f_002E1BB0, 0x36A0A4);
        int32_t v9 = i;
        if (v8 == 0) return ret(v8);
        int32_t v13 = call(f_002E4280, 0x36A078, v9);
        int32_t v17 = call(f_002DD718, 0x36A080, i32(v13 + 4));
        call(f_002DD5B8, 0x36A08C, v17, frame.sp);
        call(f_002E1638, 0x36A098, i, frame.sp);
        ++i;
    }
}
DECOMP_PORT(0036A058, kDiffNoResult)

// TownRaceSetup
static void decomp_0036A0C0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t d = arg(3);
    int32_t v14 = call(f_001252F0, 0x36A0EC, b, 0, kKeep, d);
    int32_t v17 = setup_fix(self + 0x990);
    int32_t v20 = call(f_00125558, 0x36A0FC, b);
    call(f_003A778C, 0x36A10C, self + 0xC, v20 + 8);
    Num r30 = f32(v20 + 0x78);
    i32(v17 + 0x14) = i32(v14 + 8);
    i32(v17 + 0xC) = call(f_00125298, 0x36A11C, r30);
    i32(v17 + 0x40) = i32(v14);
    f32(v17 + 0x38) = 0.92f;
    i32(v17 + 0x20) = call(f_0010A2F8, 0x36A144, i32(v17 + 0x1C), 0);
    int32_t v44 = call(f_00369B68, 0x36A150, i32(v14 + 8));
    i32(v17 + 0x3C) = v44;
    return ret(v44);
}
DECOMP_PORT(0036A0C0, kDiffNoResult)

// TownFindEve
static void decomp_0036A170(void) {
    Frame frame(0x40);
    int32_t v26;
    int32_t i = 0;
    int32_t v7 = call(f_00125590, 0x36A18C);
    if (v7 > 0) {
        for (;;) {
            int32_t v13 = call(f_00125558, 0x36A1A0, i);
            int32_t v16 = i32(v13 + 0x80);
            v26 = i;
            if (call_at(i32(i32(v16) + 0x30), 0x36A1B8, v16, 0x42ADE8 /* "home_eve" */, 0) != 0) return ret(v26);
            ++i;
            if (i >= v7) break;
        }
    }
    call(f_00331DF0, 0x36A1DC, 0x42ADF8 /* "Game: couldn't find home eve" */);
    v26 = 0;
    return ret(v26);
}
DECOMP_PORT(0036A170, 0)

// TownPause
static void decomp_0036A1F8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00164050, 0x36A20C);
    call(f_00383770, 0x36A214);
    call(f_0012D670, 0x36A21C);
    call(f_0020EEC0, 0x36A224);
    call(f_0036A360, 0x36A22C);
    call(f_001D41B0, 0x36A23C, 0x1F, 0, 0);
    if (self == 0) call(f_001766F8, 0x36A24C);
    call(f_00175468, 0x36A254);
    call(f_002393A8, 0x36A25C);
    call(f_00369840, 0x36A264);
    if (self == 0) {
        int32_t v41 = call(f_0036D620, 0x36A274);
        call(f_001D2DC8, 0x36A280, v41, 0);
    }
    i32(0x3E5A08) = 1;
    return ret(1);
}
DECOMP_PORT(0036A1F8, kDiffNoResult)

// TownRankLightsJump
static void decomp_0036A2A0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_00369B68, 0x36A2B0, self));
}
DECOMP_PORT(0036A2A0, 0)

// TownIsDriving
static void decomp_0036A2C0(void) {
    Frame frame(0x10);
    int32_t v4 = 0;
    if (i32(0x3E5A00) != 0) v4 = call(f_0016F510, 0x36A2E0) == 9;
    return ret(v4);
}
DECOMP_PORT(0036A2C0, 0)

// TownIsInPlace
static void decomp_0036A2F8(void) {
    Frame frame(0x10);
    int32_t v4 = 0;
    if (i32(0x3E5A00) != 0) v4 = call(f_0016F510, 0x36A318) != 9;
    return ret(v4);
}
DECOMP_PORT(0036A2F8, 0)

// TownIsOn
static void decomp_0036A330(void) {
    return ret(i32(0x3E5A00));
}
DECOMP_PORT(0036A330, 0)

// TownStaticInit2
static void decomp_0036A340(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x36A354, 0x4DD280));
}
DECOMP_PORT(0036A340, 0)

// TownNothing
static void decomp_0036A360(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0036A360, kDiffNoResult)

// TownDo
static void decomp_0036A368(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
#ifndef DECOMP_PARITY_TEST
    career_trace::log_ee("TownDo", 0x0036A368u, "mode=%d", self);
#endif
    int32_t v22;
    int32_t v35;
    int32_t v37;
    int32_t v39;
    int32_t v81;
    int32_t v88;
    call(f_0033C150, 0x36A380);
    if (call(f_002E50B0, 0x36A388) != 0) {
        call(f_00386280, 0x36A398);
        call(f_002E50C0, 0x36A3A0, 0);
    }
    v22 = (uint32_t)self < (uint32_t)2;
    if (self == 1) {
        v22 = (uint32_t)self < (uint32_t)2;
        if (call(f_00372528, 0x36A3B4) != 0) {
            if (call(f_002E5038, 0x36A3C4) != 0) {
                call(f_00331E48, 0x36A3D4, 0x42AF30 /* "mainmenu: career is won--aborting career mode!" */);
                goto L36A504;
            }
            v22 = 0;
        }
    }
    v35 = 0;
    v37 = 1;
    for (;;) {
        v39 = v35;
        if (v39 == 0) {
            v35 = call(f_0036A550, 0x36A444, v22);
        } else {
            if (v39 == 1) {
                if (call(f_002E1BA0, 0x36A414) == 0) {
                    call(f_0036D4E8, 0x36A434);
                    v22 = 0;
                    goto L36A4E0;
                }
                v37 = call(f_003711E8, 0x36A424) != 0 ? 0 : v37;
            } else {
                if (v39 == 2) {
                    v35 = call(f_0036B0A0, 0x36A454);
                } else {
                    if (v39 == 3) {
                        call(f_0036E8A8, 0x36A464);
                        v22 = 0;
                        goto L36A4E0;
                    }
                    if (v39 == 5) goto L36A4CC;
                    if (v39 == 6) {
                        v35 = call(f_0036D278, 0x36A4A4);
                    } else {
                        if (v39 == 8) {
                            call(f_002DE1B0, 0x36A4C4);
                        } else {
                            if (v39 == 9) {
                                v35 = call(f_0036ACE0, 0x36A474);
                                goto L36A4DC;
                            }
                            if (v39 == 0xA) {
                                v35 = call(f_0036D230, 0x36A4B4);
                                goto L36A4DC;
                            }
                            if (v39 == 0xC) {
                                v35 = call(f_0036B4B8, 0x36A484);
                                goto L36A4DC;
                            }
                            if (v39 == 0xD) {
                                v35 = call(f_0036D300, 0x36A494);
                                goto L36A4DC;
                            }
                        }
                        v37 = 0;
                    }
                }
            }
        }
L36A4DC:
        for (;;) {
            v22 = 0;
            break;
        }
L36A4E0:
        v81 = (uint32_t)v35 < (uint32_t)0xE;
        if (v37 == 0) {
            if (v35 == 7 || v35 == 0xB) break;
            v88 = 1;
            if (v35 != 8) return ret(v88);
            break;
        }
        v37 = 1;
        if (v81 != 0) continue;
L36A4CC:
#ifndef DECOMP_PARITY_TEST
        if (v35 < 0) break;  // Negative cancel/exit mode (e.g. -2): unwind cleanly to L36A504
#endif
        call(f_00331DF0, 0x36A4DC, 0x42AF60 /* "MainMenu: Wasn't expecting MainMenuID mode %d here" */, v35);
        goto L36A4DC;
    }
L36A504:
    call(f_002E2F00, 0x36A50C, 1);
    v88 = 0;
    return ret(v88);
}
DECOMP_PORT(0036A368, kDiffNoResult)

// HomeBaseCheckRepair
static void decomp_0036A528(void) {
    if (i32(0x4DD2B0) != 0x64) return ret(0x4E0000);
    return tail(f_00271500, 3);
}
DECOMP_PORT(0036A528, 0)

// HomeBaseScreen
static void decomp_0036A550(void) {
    Frame frame(0x480);
    const int32_t self = arg(0);
#ifndef DECOMP_PARITY_TEST
    career_trace::log_ee("HomeBaseScreen", 0x0036A550u, "arg0=%d", self);
#endif
    int32_t v256;
    int32_t v257;
    int32_t v258;
    int32_t v259;
    int32_t v260;
    int32_t v261;
    int32_t v263;
    int32_t v264;
    int32_t v266;
    int32_t v269;
    int32_t v14;
    int32_t v270;
    int32_t i;
    uint64_t v273;
    int32_t v274;
    Num r27;
    int32_t v32;
    int32_t v296;
    int32_t v61;
    int32_t v318;
    int32_t v323;
    int32_t v68;
    int32_t v73;
    int32_t v96;
    int32_t v127;
    int32_t v135;
    int32_t v139;
    int32_t v143;
    int32_t v153;
    Num r170;
    Num r171;
    int32_t v174;
    int32_t v192;
    int32_t v199;
    int32_t v222;
    int32_t v241;
    int32_t v245;
    int32_t v251;
    int32_t v252;
    int32_t v254;
    i32(frame.sp + 0x364) = self;
    v14 = -1;
    i = 0;
    call(f_00275420, 0x36A5B0, frame.sp, 0x3E5B20, 3, 0);
    r27 = 0.0f;
    call(f_00383A98, 0x36A5BC, 0);
    v32 = call(f_002E51F8, 0x36A5C4);
    i32(frame.sp + 0x394) = frame.sp + 0x50;
    i32(frame.sp + 0x3BC) = frame.sp + 0xB0;
    i32(frame.sp + 0x380) = frame.sp + 0xF0;
    i32(frame.sp + 0x390) = frame.sp + 0x110;
    i32(frame.sp + 0x39C) = frame.sp + 0x130;
    i32(frame.sp + 0x388) = frame.sp + 0x360;
    i32(frame.sp + 0x37C) = frame.sp + 0x1B0;
    i32(frame.sp + 0x3A8) = frame.sp + 0x214;
    i32(frame.sp + 0x3B4) = frame.sp + 0x228;
    i32(frame.sp + 0x3B8) = frame.sp + 0x23C;
    i32(frame.sp + 0x368) = frame.sp + 0x250;
    i32(frame.sp + 0x370) = frame.sp + 0x264;
    i32(frame.sp + 0x378) = frame.sp + 0x278;
    i32(frame.sp + 0x384) = frame.sp + 0x28C;
    i32(frame.sp + 0x38C) = frame.sp + 0x2A0;
    i32(frame.sp + 0x3AC) = frame.sp + 0x150;
    i32(frame.sp + 0x398) = frame.sp + 0x2B4;
    i32(frame.sp + 0x3A0) = frame.sp + 0x2C8;
    i32(frame.sp + 0x3A4) = frame.sp + 0x2DC;
    i32(frame.sp + 0x3B0) = frame.sp + 0x2F0;
    i32(frame.sp + 0x374) = frame.sp + 0x340;
    v61 = v32;
    i32(frame.sp + 0x36C) = frame.sp + 0x320;
    for (;;) {
        if (call(f_002E27F8, 0x36A69C, i) == 0) {
            v14 = i;
            v73 = call(f_002E2838, 0x36A6C0, v14);
            r27 = to_float(v61 - call(f_002E0F10, 0x36A6C8)) / to_float(v61 - v73);
            break;
        }
        v68 = call(f_002E2838, 0x36A6AC, i);
        ++i;
        v61 = v68;
        if (i >= 3) break;
    }
    if (v14 < 0) r27 = 1.0f;
    i32(frame.sp + 0x60) = 0;
    i32(frame.sp + 0x64) = 0x42B588;
    i32(i32(frame.sp + 0x394) + 0x18) = 1;
    f32(frame.sp + 0x6C) = r27;
    v96 = call(f_00298900, 0x36A730, 0x42AED8 /* "arenacb.gtx" */);
    i32(frame.sp + 0x90) = v96;
    if (v96 == 0) call(f_00331E48, 0x36A748, 0x42AEE8 /* "ProgressBar: couldn't get font %s!" */, 0x42AED8 /* "arenacb.gtx" */);
    call(f_003A7068, 0x36A788, frame.sp + 0x70, 0x42AF10 /* "%s-%d%%" */, 0x42B000 /* "progress" */, to_int(r27 * 100.0f + 0.5f));
    call(f_0036D0B0, 0x36A790, i32(frame.sp + 0x3BC));
    v127 = call(f_002E1D98, 0x36A798);
    call(f_002E2850, 0x36A7A4, v127, i32(frame.sp + 0x380));
    v135 = call(f_002E0F10, 0x36A7AC);
    v139 = call(f_002E0F10, 0x36A7B4);
    v143 = call(f_002E2A70, 0x36A7BC, v139 + 1);
    call(f_003A7068, 0x36A7D0, i32(frame.sp + 0x390), 0x42B010 /* "%d%s" */, v135 + 1, v143);
    v153 = call(f_002E41C0, 0x36A7D8);
    call(f_003A778C, 0x36A7E4, i32(frame.sp + 0x39C), i32(v153 + 0xC));
    r170 = 1.0f - call_f(f_0036D3D0, 0x36A7EC, i32(frame.sp + 0x388));
    r171 = f32(frame.sp + 0x360);
    i32(frame.sp + 0x164) = 0x42B588;
    i32(i32(frame.sp + 0x3AC) + 0x18) = 1;
    i32(frame.sp + 0x160) = 0;
    f32(frame.sp + 0x16C) = r170;
    v174 = call(f_00298900, 0x36A824, 0x42AED8 /* "arenacb.gtx" */);
    i32(frame.sp + 0x190) = v174;
    if (v174 == 0) call(f_00331E48, 0x36A83C, 0x42AEE8 /* "ProgressBar: couldn't get font %s!" */, 0x42AED8 /* "arenacb.gtx" */);
    call(f_003A7068, 0x36A874, frame.sp + 0x170, 0x42AF10 /* "%s-%d%%" */, 0x42B018 /* "status" */, to_int(r170 * 100.0f + 0.5f));
    v199 = i32(frame.sp + 0x37C);
    i32(v199 + 0x10) = 0x125;
    i32(v199 + 0xC) = 2;
    i32(v199 + 4) = 6;
    i32(frame.sp + 0x1D4) = 0x127;
    i32(frame.sp + 0x1C8) = 6;
    i32(frame.sp + 0x1D0) = 9;
    i32(v199 + 8) = 0;
    i32(frame.sp + 0x1E4) = 8;
    i32(frame.sp + 0x1E8) = 0;
    i32(frame.sp + 0x1DC) = 0;
    i32(frame.sp + 0x1CC) = 0;
    i32(frame.sp + 0x1F8) = 7;
    i32(frame.sp + 0x1FC) = 0;
    i32(frame.sp + 0x1F0) = 0;
    i32(frame.sp + 0x1E0) = 0;
    i32(frame.sp + 0x210) = 0;
    i32(frame.sp + 0x204) = 0;
    i32(frame.sp + 0x1F4) = 0;
    i32(frame.sp + 0x20C) = 4;
    v222 = i32(frame.sp + 0x3A8);
    i32(frame.sp + 0x208) = 0;
    i32(v222 + 0xC) = 0xE;
    i32(v222 + 0x10) = 0;
    i32(v222 + 4) = 0;
    i32(frame.sp + 0x214) = 0x42B038 /* "repair" */;
    i32(frame.sp + 0x164) = 0x42B528;
    i32(frame.sp + 0x1D8) = 0x42B020 /* "restart" */;
    i32(frame.sp + 0x1EC) = 0x42B028 /* "exit" */;
    i32(frame.sp + 0x200) = 0x42B030 /* "drive" */;
    f32(frame.sp + 0x1A4) = 1.0f - r171;
    i32(frame.sp + 0x1B0) = 0x42AE50;
    i32(frame.sp + 0x1C4) = 0x42AE50;
    i32(i32(frame.sp + 0x3A8) + 8) = 0;
    v241 = i32(frame.sp + 0x374);
    i32(i32(frame.sp + 0x3B4) + 4) = 0;
    i32(frame.sp + 0x228) = 0x42B040 /* "upgrade" */;
    v245 = i32(frame.sp + 0x3B4);
    i32(v245 + 0xC) = 0xF;
    i32(v245 + 0x10) = 0;
    i32(v245 + 8) = 0;
    v251 = i32(frame.sp + 0x3B8);
    i32(v251 + 0x10) = 0;
    i32(v251 + 4) = 0;
    i32(v251 + 8) = 0;
    i32(v251 + 0xC) = 0x10;
    v252 = i32(frame.sp + 0x368);
    i32(v252 + 0xC) = 0xB;
    i32(v252 + 0x10) = 0;
    i32(v252 + 4) = 0;
    i32(v252 + 8) = 0;
    v254 = i32(frame.sp + 0x370);
    i32(v254 + 0x10) = 0;
    i32(v254 + 0xC) = 0;
    i32(v254 + 4) = 5;
    i32(v254 + 8) = i32(frame.sp + 0x394);
    v256 = i32(frame.sp + 0x378);
    i32(v256 + 4) = 0xF;
    i32(v256 + 0x10) = 0;
    i32(v256 + 0xC) = 0;
    i32(v256 + 8) = frame.sp;
    v257 = i32(frame.sp + 0x384);
    i32(v257 + 4) = 8;
    i32(v257 + 0x10) = 0;
    i32(v257 + 8) = 0x36A528;
    i32(v257 + 0xC) = 0;
    i32(frame.sp + 0x2A0) = 0x42B078 /* "rank" */;
    v258 = i32(frame.sp + 0x390);
    v259 = i32(frame.sp + 0x38C);
    i32(frame.sp + 0x278) = 0x42B070 /* "tablist" */;
    i32(frame.sp + 0x23C) = 0x42B048 /* "save" */;
    i32(frame.sp + 0x250) = 0x42B050 /* "paintkit" */;
    i32(frame.sp + 0x264) = 0x42B060 /* "goal_bar" */;
    i32(frame.sp + 0x28C) = 0x42AE50;
    i32(v259 + 4) = 3;
    i32(v259 + 0xC) = 0x20;
    i32(v259 + 0x10) = 0;
    i32(v259 + 8) = v258;
    v260 = i32(frame.sp + 0x398);
    i32(v260 + 4) = 3;
    i32(v260 + 0x10) = 0;
    v261 = i32(frame.sp + 0x39C);
    i32(v260 + 0xC) = 0x20;
    i32(v260 + 8) = v261;
    v263 = i32(frame.sp + 0x3A0);
    i32(v263 + 0xC) = 0x20;
    i32(v263 + 0x10) = 0;
    v264 = i32(frame.sp + 0x380);
    i32(v263 + 4) = 3;
    i32(v263 + 8) = v264;
    v266 = i32(frame.sp + 0x3A4);
    i32(v266 + 0xC) = 0x40;
    i32(v266 + 0x10) = 0;
    i32(v266 + 4) = 3;
    i32(v266 + 8) = i32(frame.sp + 0x3BC);
    i32(frame.sp + 0x2B4) = 0x42B080 /* "chassis" */;
    v269 = i32(frame.sp + 0x3B0);
    i32(frame.sp + 0x2C8) = 0x42B088 /* "money" */;
    i32(frame.sp + 0x2DC) = 0x42B090 /* "goal" */;
    i32(v269 + 4) = 5;
    i32(frame.sp + 0x2F0) = 0x42B098 /* "car_bar" */;
    i32(v269 + 0x10) = 0;
    v270 = i32(frame.sp + 0x3AC);
    i32(v269 + 0xC) = 0;
    i32(v269 + 8) = v270;
    v273 = u64(0x4DD298);
    v274 = i32(0x4DD2A0);
    u64(frame.sp + 0x304) = u64(0x4DD290);
    u64(frame.sp + 0x30C) = v273;
    i32(frame.sp + 0x314) = v274;
    call(f_003A5FD0, 0x36AB24, v241, 0, 0x14);
    i32(frame.sp + 0x344) = i32(frame.sp + 0x37C);
    i32(frame.sp + 0x340) = 0x42B0A0 /* "tumain.lyt" */;
    u64(frame.sp + 0x320) = u64(frame.sp + 0x340);
    u64(frame.sp + 0x328) = u64(frame.sp + 0x348);
    i32(frame.sp + 0x330) = i32(frame.sp + 0x350);
    for (;;) {
        call(f_001D2DC8, 0x36AB78, i32(0x3E5B18), i32(frame.sp + 0x364) == 0);
        v296 = call(f_00270C10, 0x36AB8C, i32(frame.sp + 0x36C), -999, -999, 3);
        if ((uint32_t)(v296 - 4) >= (uint32_t)0xD) break;
        if (v296 == 4) {
            call(f_0016F480, 0x36AC64);
            break;
        }
        if (v296 == 7) {
            if (call(f_00271D50, 0x36AC4C, 0x42B140 /* "Exit Career?" */, 0x42B150 /* "Are you sure you want to leave career mode?" */, 0) != 0) {
                v192 = 7;
                goto L36AC68;
            }
            i32(frame.sp + 0x364) = 0;
        } else if (v296 == 8) {
            if (call(f_00271D50, 0x36AC24, 0x42B0F8 /* "Restart Career?" */, 0x42B108 /* "Discard your current career and begin a new one?" */, 0) != 0) {
                v192 = 8;
                goto L36AC68;
            }
            i32(frame.sp + 0x364) = 0;
        } else {
            if (v296 == 0xB) {
                v192 = v296;
                v318 = call(f_002E2EC8, 0x36ABF0);
                v323 = call(f_002E1D18, 0x36ABFC, v318);
                call(f_002D60B0, 0x36AC04, v323);
                i32(frame.sp + 0x364) = 0;
                goto L36AC78;
            }
            if (v296 == 0xE) {
                call(f_0036BB20, 0x36ABC0);
                i32(frame.sp + 0x364) = 0;
            } else if (v296 == 0xF) {
                call(f_0037ECB8, 0x36ABD0);
                i32(frame.sp + 0x364) = 0;
            } else {
                if (v296 != 0x10) break;
                call(f_00382380, 0x36ABE0);
                i32(frame.sp + 0x364) = 0;
            }
        }
    }
    v192 = v296;
L36AC68:
    i32(frame.sp + 0x364) = 0;
L36AC78:
    call(f_0036D7A8, 0x36AC84, i32(frame.sp + 0x3AC), 2);
    call(f_0036D9C8, 0x36AC90, i32(frame.sp + 0x394), 2);
    call(f_002754E8, 0x36AC9C, frame.sp, 2);
    return ret(v192);
}
DECOMP_PORT(0036A550, 0)

// HomeBaseDriveScreen
static void decomp_0036ACE0(void) {
    Frame frame(0x320);
    call(f_00275420, 0x36AD24, frame.sp, 0x3E5B20, 3, 1);
    call(f_0036D0B0, 0x36AD30, frame.sp + 0x50);
    int32_t v26 = call(f_002E1D98, 0x36AD38);
    call(f_002E2850, 0x36AD48, v26, frame.sp + 0x90);
    int32_t v37 = call(f_002E0F10, 0x36AD54);
    int32_t v41 = call(f_002E0F10, 0x36AD5C);
    int32_t v45 = call(f_002E2A70, 0x36AD64, v41 + 1);
    call(f_003A7068, 0x36AD78, frame.sp + 0xB0, 0x42B010 /* "%d%s" */, v37 + 1, v45);
    int32_t v56 = call(f_002E41C0, 0x36AD80);
    call(f_003A778C, 0x36AD8C, frame.sp + 0xD0, i32(v56 + 0xC));
    Num r73 = 1.0f - call_f(f_0036D3D0, 0x36AD94, frame.sp + 0x280);
    Num r74 = f32(frame.sp + 0x280);
    i32(frame.sp + 0x104) = 0x42B588;
    i32(frame.sp + 0x108) = 1;
    i32(frame.sp + 0x100) = 0;
    f32(frame.sp + 0x10C) = r73;
    int32_t v82 = call(f_00298900, 0x36ADE0, 0x42AED8 /* "arenacb.gtx" */);
    i32(frame.sp + 0x130) = v82;
    if (v82 == 0) call(f_00331E48, 0x36ADF8, 0x42AEE8 /* "ProgressBar: couldn't get font %s!" */, 0x42AED8 /* "arenacb.gtx" */);
    call(f_003A7068, 0x36AE2C, frame.sp + 0x110, 0x42AF10 /* "%s-%d%%" */, 0x42B018 /* "status" */, to_int(r73 * 100.0f + 0.5f));
    i32(frame.sp + 0x160) = 0x125;
    i32(frame.sp + 0x154) = 6;
    i32(frame.sp + 0x15C) = 0;
    i32(frame.sp + 0x158) = 0;
    i32(frame.sp + 0x168) = 6;
    i32(frame.sp + 0x174) = 0x127;
    i32(frame.sp + 0x170) = 2;
    i32(frame.sp + 0x16C) = 0;
    i32(frame.sp + 0x184) = 0xA;
    i32(frame.sp + 0x17C) = 0;
    i32(frame.sp + 0x188) = 0;
    i32(frame.sp + 0x180) = 0;
    i32(frame.sp + 0x198) = 0xD;
    i32(frame.sp + 0x190) = 0;
    i32(frame.sp + 0x19C) = 0;
    i32(frame.sp + 0x194) = 0;
    i32(frame.sp + 0x1AC) = 6;
    i32(frame.sp + 0x1A4) = 0;
    i32(frame.sp + 0x1B0) = 0;
    i32(frame.sp + 0x1A8) = 0;
    i32(frame.sp + 0x104) = 0x42B528;
    i32(frame.sp + 0x1B8) = 0xF;
    i32(frame.sp + 0x1BC) = frame.sp;
    i32(frame.sp + 0x1C4) = 0;
    i32(frame.sp + 0x1C0) = 0;
    f32(frame.sp + 0x144) = 1.0f - r74;
    i32(frame.sp + 0x178) = 0x42B1B8 /* "paint" */;
    i32(frame.sp + 0x18C) = 0x42B1C0 /* "switch" */;
    i32(frame.sp + 0x1A0) = 0x42B038 /* "repair" */;
    i32(frame.sp + 0x1B4) = 0x42B070 /* "tablist" */;
    i32(frame.sp + 0x164) = 0x42AE50;
    i32(frame.sp + 0x1CC) = 3;
    i32(frame.sp + 0x150) = 0x42AE50;
    i32(frame.sp + 0x1C8) = 0x42B078 /* "rank" */;
    i32(frame.sp + 0x1D0) = frame.sp + 0xB0;
    i32(frame.sp + 0x1D8) = 0;
    i32(frame.sp + 0x1D4) = 0x20;
    i32(frame.sp + 0x1DC) = 0x42B080 /* "chassis" */;
    i32(frame.sp + 0x1E4) = frame.sp + 0xD0;
    i32(frame.sp + 0x1EC) = 0;
    i32(frame.sp + 0x1E0) = 3;
    i32(frame.sp + 0x1E8) = 0x20;
    i32(frame.sp + 0x1F0) = 0x42B088 /* "money" */;
    i32(frame.sp + 0x1F8) = frame.sp + 0x90;
    i32(frame.sp + 0x1FC) = 0x20;
    i32(frame.sp + 0x200) = 0;
    i32(frame.sp + 0x1F4) = 3;
    i32(frame.sp + 0x204) = 0x42B090 /* "goal" */;
    i32(frame.sp + 0x20C) = frame.sp + 0x50;
    i32(frame.sp + 0x208) = 3;
    i32(frame.sp + 0x210) = 0x40;
    i32(frame.sp + 0x214) = 0;
    i32(frame.sp + 0x218) = 0x42B098 /* "car_bar" */;
    i32(frame.sp + 0x220) = frame.sp + 0xF0;
    i32(frame.sp + 0x21C) = 5;
    i32(frame.sp + 0x228) = 0;
    i32(frame.sp + 0x224) = 0;
    uint64_t v156 = u64(0x4DD298);
    int32_t v157 = i32(0x4DD2A0);
    u64(frame.sp + 0x22C) = u64(0x4DD290);
    u64(frame.sp + 0x234) = v156;
    i32(frame.sp + 0x23C) = v157;
    call(f_003A5FD0, 0x36B004, frame.sp + 0x260, 0, 0x14);
    i32(frame.sp + 0x264) = frame.sp + 0x150;
    i32(frame.sp + 0x260) = 0x42B1C8 /* "tumaindrive.lyt" */;
    u64(frame.sp + 0x240) = u64(frame.sp + 0x260);
    u64(frame.sp + 0x248) = u64(frame.sp + 0x268);
    i32(frame.sp + 0x250) = i32(frame.sp + 0x270);
    int32_t v171 = call(f_00270C10, 0x36B050, frame.sp + 0x240, -999, -999, 3);
    call(f_0036D7A8, 0x36B060, frame.sp + 0xF0, 2);
    call(f_002754E8, 0x36B06C, frame.sp, 2);
    return ret(v171);
}
DECOMP_PORT(0036ACE0, 0)

// HomeBaseStatsScreen
static void decomp_0036B0A0(void) {
    Frame frame(0x340);
    int32_t v175;
    call(f_00275420, 0x36B0EC, frame.sp, 0x3E5B20, 3, 2);
    call(f_0036D0B0, 0x36B0F8, frame.sp + 0x50);
    int32_t v28 = call(f_002E1D98, 0x36B100);
    call(f_002E2850, 0x36B110, v28, frame.sp + 0x90);
    int32_t v39 = call(f_002E0F10, 0x36B11C);
    int32_t v43 = call(f_002E0F10, 0x36B124);
    int32_t v47 = call(f_002E2A70, 0x36B12C, v43 + 1);
    call(f_003A7068, 0x36B140, frame.sp + 0xB0, 0x42B010 /* "%d%s" */, v39 + 1, v47);
    int32_t v58 = call(f_002E41C0, 0x36B148);
    call(f_003A778C, 0x36B154, frame.sp + 0xD0, i32(v58 + 0xC));
    Num r75 = 1.0f - call_f(f_0036D3D0, 0x36B15C, frame.sp + 0x280);
    Num r76 = f32(frame.sp + 0x280);
    i32(frame.sp + 0x104) = 0x42B588;
    i32(frame.sp + 0x108) = 1;
    i32(frame.sp + 0x100) = 0;
    f32(frame.sp + 0x10C) = r75;
    int32_t v84 = call(f_00298900, 0x36B1A8, 0x42AED8 /* "arenacb.gtx" */);
    i32(frame.sp + 0x130) = v84;
    if (v84 == 0) call(f_00331E48, 0x36B1C0, 0x42AEE8 /* "ProgressBar: couldn't get font %s!" */, 0x42AED8 /* "arenacb.gtx" */);
    call(f_003A7068, 0x36B1FC, frame.sp + 0x110, 0x42AF10 /* "%s-%d%%" */, 0x42B018 /* "status" */, to_int(r75 * 100.0f + 0.5f));
    i32(frame.sp + 0x160) = 0x125;
    i32(frame.sp + 0x15C) = 9;
    i32(frame.sp + 0x154) = 6;
    i32(frame.sp + 0x158) = 0;
    i32(frame.sp + 0x168) = 6;
    i32(frame.sp + 0x174) = 0x127;
    i32(frame.sp + 0x16C) = 0;
    i32(frame.sp + 0x170) = 0;
    i32(frame.sp + 0x184) = 0xE;
    i32(frame.sp + 0x17C) = 0;
    i32(frame.sp + 0x188) = 0;
    i32(frame.sp + 0x180) = 0;
    i32(frame.sp + 0x198) = 0xC;
    i32(frame.sp + 0x190) = 0;
    i32(frame.sp + 0x19C) = 0;
    i32(frame.sp + 0x194) = 0;
    i32(frame.sp + 0x1AC) = 0x10;
    i32(frame.sp + 0x1A4) = 0;
    i32(frame.sp + 0x1B0) = 0;
    i32(frame.sp + 0x1A8) = 0;
    i32(frame.sp + 0x104) = 0x42B528;
    i32(frame.sp + 0x1B8) = 0xF;
    i32(frame.sp + 0x1BC) = frame.sp;
    i32(frame.sp + 0x1C4) = 0;
    i32(frame.sp + 0x1C0) = 0;
    i32(frame.sp + 0x164) = 0x42AE50;
    i32(frame.sp + 0x178) = 0x42B1D8 /* "rankings" */;
    i32(frame.sp + 0x1A0) = 0x42B1E8 /* "lastevent" */;
    i32(frame.sp + 0x1B4) = 0x42B070 /* "tablist" */;
    f32(frame.sp + 0x144) = 1.0f - r76;
    i32(frame.sp + 0x1CC) = 3;
    i32(frame.sp + 0x150) = 0x42AE50;
    i32(frame.sp + 0x18C) = 0x42B090 /* "goal" */;
    i32(frame.sp + 0x1C8) = 0x42B078 /* "rank" */;
    i32(frame.sp + 0x1D0) = frame.sp + 0xB0;
    i32(frame.sp + 0x1D8) = 0;
    i32(frame.sp + 0x1D4) = 0x20;
    i32(frame.sp + 0x1DC) = 0x42B080 /* "chassis" */;
    i32(frame.sp + 0x1E4) = frame.sp + 0xD0;
    i32(frame.sp + 0x1EC) = 0;
    i32(frame.sp + 0x1E0) = 3;
    i32(frame.sp + 0x1E8) = 0x20;
    i32(frame.sp + 0x1F0) = 0x42B088 /* "money" */;
    i32(frame.sp + 0x1F8) = frame.sp + 0x90;
    i32(frame.sp + 0x1FC) = 0x20;
    i32(frame.sp + 0x200) = 0;
    i32(frame.sp + 0x1F4) = 3;
    i32(frame.sp + 0x204) = 0x42B090 /* "goal" */;
    i32(frame.sp + 0x208) = 3;
    i32(frame.sp + 0x20C) = frame.sp + 0x50;
    i32(frame.sp + 0x210) = 0x40;
    i32(frame.sp + 0x214) = 0;
    i32(frame.sp + 0x218) = 0x42B098 /* "car_bar" */;
    i32(frame.sp + 0x21C) = 5;
    i32(frame.sp + 0x228) = 0;
    i32(frame.sp + 0x220) = frame.sp + 0xF0;
    i32(frame.sp + 0x224) = 0;
    uint64_t v160 = u64(0x4DD298);
    int32_t v161 = i32(0x4DD2A0);
    u64(frame.sp + 0x22C) = u64(0x4DD290);
    u64(frame.sp + 0x234) = v160;
    i32(frame.sp + 0x23C) = v161;
    call(f_003A5FD0, 0x36B3D4, frame.sp + 0x260, 0, 0x14);
    i32(frame.sp + 0x264) = frame.sp + 0x150;
    i32(frame.sp + 0x260) = 0x42B1F8 /* "tumainstats.lyt" */;
    u64(frame.sp + 0x240) = u64(frame.sp + 0x260);
    u64(frame.sp + 0x248) = u64(frame.sp + 0x268);
    i32(frame.sp + 0x250) = i32(frame.sp + 0x270);
    int32_t v171 = frame.sp + 0x240;
    for (;;) {
        v175 = call(f_00270C10, 0x36B420, v171, -999, -999, 3);
        if (v175 == 0xE) {
            call(f_00372C80, 0x36B448);
        } else {
            if (v175 != 0x10) {
                call(f_0036D7A8, 0x36B46C, frame.sp + 0xF0, 2);
                call(f_002754E8, 0x36B478, frame.sp, 2);
                return ret(v175);
            }
            call(f_00373C78, 0x36B458);
        }
        v171 = frame.sp + 0x240;
    }
}
DECOMP_PORT(0036B0A0, 0)

// HomeBaseRankScreen
static void decomp_0036B4B8(void) {
    Frame frame(0x560);
    Num r58;
    int32_t v69;
    i32(frame.sp + 0x474) = frame.sp + 0x100;
    i32(frame.sp + 0x480) = frame.sp + 0x110;
    i32(frame.sp + 0x488) = frame.sp + 0x120;
    i32(frame.sp + 0x490) = frame.sp + 0x130;
    i32(frame.sp + 0x468) = frame.sp + 0x190;
    i32(frame.sp + 0x494) = frame.sp + 0x1E0;
    i32(frame.sp + 0x454) = frame.sp + 0x220;
    i32(frame.sp + 0x46C) = frame.sp + 0x240;
    i32(frame.sp + 0x47C) = frame.sp + 0x260;
    i32(frame.sp + 0x460) = frame.sp + 0x440;
    i32(frame.sp + 0x48C) = frame.sp + 0x280;
    i32(frame.sp + 0x45C) = frame.sp + 0x2E0;
    i32(frame.sp + 0x448) = frame.sp + 0x358;
    int32_t v38 = -1;
    i32(frame.sp + 0x44C) = frame.sp + 0x36C;
    int32_t i = 0;
    i32(frame.sp + 0x458) = frame.sp + 0x380;
    i32(frame.sp + 0x464) = frame.sp + 0x394;
    i32(frame.sp + 0x470) = frame.sp + 0x3A8;
    i32(frame.sp + 0x478) = frame.sp + 0x3BC;
    i32(frame.sp + 0x484) = frame.sp + 0x3D0;
    i32(frame.sp + 0x450) = frame.sp + 0x420;
    i32(frame.sp + 0x444) = frame.sp + 0x400;
    for (;;) {
        v38 = call(f_002E27F8, 0x36B5C8, i) == 0 ? i : v38;
        ++i;
        if (i >= 3 || v38 != -1) {
            call(f_0036D0B0, 0x36B5EC, frame.sp);
            if (v38 != -1) {
                int32_t v61 = call(f_002E2838, 0x36B618, v38);
                if (v38 != 0) {
                    v69 = call(f_002E2838, 0x36B638, v38 - 1);
                } else {
                    v69 = call(f_002E51F8, 0x36B628);
                }
                call(f_003A7068, 0x36B650, i32(frame.sp + 0x474), 0x42B218 /* "rank %d" */, v69 + 1);
                call(f_003A7068, 0x36B660, i32(frame.sp + 0x480), 0x42B218 /* "rank %d" */, v61 + 1);
                r58 = to_float(v69 - call(f_002E0F10, 0x36B668)) / to_float(v69 - v61);
            } else {
                r58 = 1.0f;
                int32_t v59 = u8(0x42AE50);
                i8(frame.sp + 0x110) = v59;
                i8(frame.sp + 0x100) = v59;
            }
            int32_t v96 = call(f_002E0F10, 0x36B694);
            call(f_003A7068, 0x36B6A4, i32(frame.sp + 0x488), 0x42B218 /* "rank %d" */, v96 + 1);
            i32(frame.sp + 0x140) = 0;
            i32(frame.sp + 0x144) = 0x42B588;
            i32(frame.sp + 0x148) = 0;
            f32(frame.sp + 0x14C) = r58;
            int32_t v112 = call(f_00298900, 0x36B6D4, 0x42AED8 /* "arenacb.gtx" */);
            i32(frame.sp + 0x170) = v112;
            if (v112 == 0) call(f_00331E48, 0x36B6EC, 0x42AEE8 /* "ProgressBar: couldn't get font %s!" */, 0x42AED8 /* "arenacb.gtx" */);
            call(f_003A7068, 0x36B72C, frame.sp + 0x150, 0x42AF10 /* "%s-%d%%" */, 0x42AF18 /* "this is a bug" */, to_int(r58 * 100.0f + 0.5f));
            i32(i32(frame.sp + 0x490) + 0x54) = i32(frame.sp + 0x488);
            i32(frame.sp + 0x144) = 0x42B4C8;
            call(f_00275420, 0x36B75C, i32(frame.sp + 0x468), 0x3E5B20, 3, 2);
            call(f_0036D0B0, 0x36B764, i32(frame.sp + 0x494));
            int32_t v155 = call(f_002E1D98, 0x36B76C);
            call(f_002E2850, 0x36B778, v155, i32(frame.sp + 0x454));
            int32_t v163 = call(f_002E0F10, 0x36B780);
            int32_t v167 = call(f_002E0F10, 0x36B788);
            int32_t v171 = call(f_002E2A70, 0x36B790, v167 + 1);
            call(f_003A7068, 0x36B7A4, i32(frame.sp + 0x46C), 0x42B010 /* "%d%s" */, v163 + 1, v171);
            int32_t v181 = call(f_002E41C0, 0x36B7AC);
            call(f_003A778C, 0x36B7B8, i32(frame.sp + 0x47C), i32(v181 + 0xC));
            Num r198 = 1.0f - call_f(f_0036D3D0, 0x36B7C0, i32(frame.sp + 0x460));
            Num r199 = f32(frame.sp + 0x440);
            i32(frame.sp + 0x294) = 0x42B588;
            i32(i32(frame.sp + 0x48C) + 0x18) = 1;
            i32(frame.sp + 0x290) = 0;
            f32(frame.sp + 0x29C) = r198;
            int32_t v203 = call(f_00298900, 0x36B7FC, 0x42AED8 /* "arenacb.gtx" */);
            i32(frame.sp + 0x2C0) = v203;
            if (v203 == 0) call(f_00331E48, 0x36B814, 0x42AEE8 /* "ProgressBar: couldn't get font %s!" */, 0x42AED8 /* "arenacb.gtx" */);
            call(f_003A7068, 0x36B840, frame.sp + 0x2A0, 0x42AF10 /* "%s-%d%%" */, 0x42B018 /* "status" */, to_int(r198 * 100.0f + 0.5f));
            int32_t v225 = i32(frame.sp + 0x45C);
            i32(v225 + 0x10) = 0x125;
            i32(v225 + 0xC) = 9;
            i32(v225 + 4) = 6;
            i32(frame.sp + 0x304) = 0x127;
            i32(frame.sp + 0x2F8) = 6;
            i32(frame.sp + 0x300) = 0;
            i32(frame.sp + 0x314) = 2;
            i32(frame.sp + 0x318) = 0;
            i32(frame.sp + 0x30C) = 0;
            i32(i32(frame.sp + 0x45C) + 8) = 0;
            i32(frame.sp + 0x328) = 0x100;
            i32(frame.sp + 0x320) = 3;
            i32(frame.sp + 0x32C) = 0;
            i32(frame.sp + 0x2FC) = 0;
            i32(frame.sp + 0x334) = 3;
            i32(frame.sp + 0x33C) = 0x10;
            i32(frame.sp + 0x340) = 0;
            i32(frame.sp + 0x310) = 0;
            i32(frame.sp + 0x324) = frame.sp;
            i32(frame.sp + 0x350) = 0x10;
            i32(frame.sp + 0x348) = 3;
            i32(frame.sp + 0x338) = i32(frame.sp + 0x474);
            i32(frame.sp + 0x354) = 0;
            i32(frame.sp + 0x294) = 0x42B528;
            f32(frame.sp + 0x2D4) = 1.0f - r199;
            i32(frame.sp + 0x2F4) = 0x42AE50;
            i32(frame.sp + 0x31C) = 0x42B228 /* "goal_long" */;
            i32(frame.sp + 0x330) = 0x42B238 /* "old_rank" */;
            i32(frame.sp + 0x308) = 0x42B220 /* "done" */;
            int32_t v265 = i32(frame.sp + 0x450);
            i32(frame.sp + 0x344) = 0x42B248 /* "goal_rank" */;
            int32_t v266 = i32(frame.sp + 0x448);
            i32(v266 + 4) = 0xF;
            i32(frame.sp + 0x34C) = i32(frame.sp + 0x480);
            i32(frame.sp + 0x2E0) = 0x42AE50;
            i32(frame.sp + 0x358) = 0x42B070 /* "tablist" */;
            i32(v266 + 0x10) = 0;
            i32(v266 + 0xC) = 0;
            i32(v266 + 8) = i32(frame.sp + 0x468);
            int32_t v269 = i32(frame.sp + 0x44C);
            i32(v269 + 4) = 5;
            i32(v269 + 0x10) = 0;
            i32(v269 + 0xC) = 0;
            i32(v269 + 8) = i32(frame.sp + 0x490);
            int32_t v271 = i32(frame.sp + 0x458);
            i32(v271 + 0x10) = 0;
            int32_t v272 = i32(frame.sp + 0x46C);
            i32(v271 + 4) = 3;
            i32(v271 + 0xC) = 0x20;
            i32(v271 + 8) = v272;
            int32_t v273 = i32(frame.sp + 0x464);
            i32(v273 + 0x10) = 0;
            int32_t v274 = i32(frame.sp + 0x47C);
            i32(v273 + 4) = 3;
            i32(v273 + 0xC) = 0x20;
            i32(v273 + 8) = v274;
            int32_t v275 = i32(frame.sp + 0x470);
            i32(v275 + 0xC) = 0x20;
            i32(v275 + 0x10) = 0;
            i32(v275 + 8) = i32(frame.sp + 0x454);
            i32(v275 + 4) = 3;
            int32_t v277 = i32(frame.sp + 0x478);
            i32(v277 + 0xC) = 0x40;
            i32(v277 + 0x10) = 0;
            i32(v277 + 4) = 3;
            i32(v277 + 8) = i32(frame.sp + 0x494);
            i32(frame.sp + 0x36C) = 0x42B060 /* "goal_bar" */;
            int32_t v280 = i32(frame.sp + 0x484);
            i32(frame.sp + 0x380) = 0x42B078 /* "rank" */;
            i32(frame.sp + 0x394) = 0x42B080 /* "chassis" */;
            i32(frame.sp + 0x3A8) = 0x42B088 /* "money" */;
            i32(frame.sp + 0x3BC) = 0x42B090 /* "goal" */;
            i32(v280 + 4) = 5;
            i32(frame.sp + 0x3D0) = 0x42B098 /* "car_bar" */;
            i32(v280 + 0x10) = 0;
            int32_t v281 = i32(frame.sp + 0x48C);
            i32(v280 + 0xC) = 0;
            i32(v280 + 8) = v281;
            uint64_t v284 = u64(0x4DD298);
            int32_t v285 = i32(0x4DD2A0);
            u64(frame.sp + 0x3E4) = u64(0x4DD290);
            u64(frame.sp + 0x3EC) = v284;
            i32(frame.sp + 0x3F4) = v285;
            call(f_003A5FD0, 0x36BA64, v265, 0, 0x14);
            i32(frame.sp + 0x424) = i32(frame.sp + 0x45C);
            i32(frame.sp + 0x420) = 0x42B258 /* "tumaingoal.lyt" */;
            u64(frame.sp + 0x400) = u64(frame.sp + 0x420);
            u64(frame.sp + 0x408) = u64(frame.sp + 0x428);
            i32(frame.sp + 0x410) = i32(frame.sp + 0x430);
            int32_t v300 = call(f_00270C10, 0x36BAB4, i32(frame.sp + 0x444), -999, -999, 3);
            call(f_0036D7A8, 0x36BAC4, i32(frame.sp + 0x48C), 2);
            call(f_002754E8, 0x36BAD0, i32(frame.sp + 0x468), 2);
            call(f_0036D740, 0x36BADC, i32(frame.sp + 0x490), 2);
            return ret(v300);
        }
    }
}
DECOMP_PORT(0036B4B8, 0)

// HomeBaseRepairScreen
static void decomp_0036BB20(void) {
    Frame frame(0x4B0);
#ifndef DECOMP_PARITY_TEST
    career_trace::log_ee("HomeBaseRepairScreen", 0x0036BB20u);
#endif
    int32_t v44;
    i32(frame.sp + 0x3E0) = 0x42B268 /* "Repair" */;
    call(f_00275420, 0x36BB7C, frame.sp, frame.sp + 0x3E0, 1, 0);
    Num r28 = call_f(f_0036D3D0, 0x36BB84, frame.sp + 0x3E4);
    if (!(r28 <= 0.005f)) {
        i32(frame.sp + 0x64) = 0x42B5E8;
        i32(frame.sp + 0x60) = 0;
        call(f_0036DA20, 0x36BC04, frame.sp + 0x50, 1, Num(1.0f - r28), Num(1.0f - f32(frame.sp + 0x3E4)));
        call(f_003A7068, 0x36BC34, frame.sp + 0x100, 0x42B290 /* "%d%% irreparably damaged" */, to_int(f32(frame.sp + 0x3E4) * 100.0f + 0.5f));
        int32_t v76 = call(f_002E4178, 0x36BC3C);
        call(f_002E2850, 0x36BC4C, v76, frame.sp + 0x120);
        i32(frame.sp + 0x3EC) = frame.sp + 0x140;
        call(f_0036D0B0, 0x36BC5C, frame.sp + 0x140);
        int32_t v91 = call(f_002E1D98, 0x36BC64);
        call(f_002E2850, 0x36BC74, v91, frame.sp + 0x180);
        int32_t v101 = call(f_002E0F10, 0x36BC7C);
        int32_t v105 = call(f_002E0F10, 0x36BC84);
        int32_t v109 = call(f_002E2A70, 0x36BC8C, v105 + 1);
        call(f_003A7068, 0x36BCA0, frame.sp + 0x1A0, 0x42B010 /* "%d%s" */, v101 + 1, v109);
        int32_t v120 = call(f_002E41C0, 0x36BCA8);
        call(f_003A778C, 0x36BCB4, frame.sp + 0x1C0, i32(v120 + 0xC));
        Num r134 = 1.0f - call_f(f_0036D3D0, 0x36BCBC, frame.sp + 0x3E8);
        Num r137 = f32(frame.sp + 0x3E8);
        i32(frame.sp + 0x1F4) = 0x42B588;
        i32(frame.sp + 0x1F8) = 1;
        i32(frame.sp + 0x1F0) = 0;
        f32(frame.sp + 0x1FC) = r134;
        int32_t v144 = call(f_00298900, 0x36BD00, 0x42AED8 /* "arenacb.gtx" */);
        i32(frame.sp + 0x220) = v144;
        if (v144 == 0) call(f_00331E48, 0x36BD18, 0x42AEE8 /* "ProgressBar: couldn't get font %s!" */, 0x42AED8 /* "arenacb.gtx" */);
        call(f_003A7068, 0x36BD3C, frame.sp + 0x200, 0x42AF10 /* "%s-%d%%" */, 0x42B018 /* "status" */, to_int(r134 * 100.0f + 0.5f));
        i32(frame.sp + 0x24C) = -2;
        i32(frame.sp + 0x244) = 0;
        i32(frame.sp + 0x250) = 0;
        i32(frame.sp + 0x248) = 0;
        i32(frame.sp + 0x260) = -1;
        i32(frame.sp + 0x258) = 0;
        i32(frame.sp + 0x264) = 0;
        i32(frame.sp + 0x25C) = 0;
        i32(frame.sp + 0x26C) = 3;
        i32(frame.sp + 0x278) = 0;
        i32(frame.sp + 0x270) = frame.sp + 0x180;
        i32(frame.sp + 0x274) = 0x20;
        i32(frame.sp + 0x284) = frame.sp + 0x68;
        i32(frame.sp + 0x280) = 3;
        i32(frame.sp + 0x288) = 0x40;
        i32(frame.sp + 0x28C) = 0;
        i32(frame.sp + 0x294) = 3;
        i32(frame.sp + 0x298) = frame.sp + 0xA8;
        i32(frame.sp + 0x2A0) = 0;
        i32(frame.sp + 0x29C) = 0x20;
        i32(frame.sp + 0x1F4) = 0x42B528;
        i32(frame.sp + 0x2A8) = 3;
        i32(frame.sp + 0x2AC) = frame.sp + 0x100;
        i32(frame.sp + 0x2B4) = 0;
        i32(frame.sp + 0x2B0) = 0x20;
        i32(frame.sp + 0x240) = 0x42B038 /* "repair" */;
        i32(frame.sp + 0x254) = 0x42B2B0 /* "cancel" */;
        i32(frame.sp + 0x268) = 0x42B2B8 /* "stats_money" */;
        i32(frame.sp + 0x27C) = 0x42B2C8 /* "repair_amt" */;
        i32(frame.sp + 0x290) = 0x42B2D8 /* "cost" */;
        i32(frame.sp + 0x2A4) = 0x42B2E0 /* "perm_damage" */;
        f32(frame.sp + 0x234) = 1.0f - r137;
        i32(frame.sp + 0x2BC) = 3;
        i32(frame.sp + 0x2B8) = 0x42B2F0 /* "salvage" */;
        i32(frame.sp + 0x2C0) = frame.sp + 0x120;
        i32(frame.sp + 0x2C8) = 0;
        i32(frame.sp + 0x2C4) = 0x20;
        i32(frame.sp + 0x2D4) = frame.sp + 0x50;
        i32(frame.sp + 0x2DC) = 0;
        i32(frame.sp + 0x2D0) = 5;
        i32(frame.sp + 0x2D8) = 0;
        i32(frame.sp + 0x2CC) = 0x42B2F8 /* "repair_bar" */;
        i32(frame.sp + 0x2E8) = frame.sp + 0xF8;
        i32(frame.sp + 0x2F0) = 0;
        i32(frame.sp + 0x2E4) = 2;
        i32(frame.sp + 0x2EC) = 0;
        i32(frame.sp + 0x2E0) = 0x42B308 /* "left_arrow" */;
        i32(frame.sp + 0x2F8) = 2;
        i32(frame.sp + 0x2FC) = frame.sp + 0xFC;
        i32(frame.sp + 0x304) = 0;
        i32(frame.sp + 0x300) = 0;
        i32(frame.sp + 0x2F4) = 0x42B318 /* "right_arrow" */;
        i32(frame.sp + 0x30C) = 0xF;
        i32(frame.sp + 0x318) = 0;
        i32(frame.sp + 0x310) = frame.sp;
        i32(frame.sp + 0x314) = 0;
        i32(frame.sp + 0x308) = 0x42B070 /* "tablist" */;
        i32(frame.sp + 0x320) = 3;
        i32(frame.sp + 0x324) = frame.sp + 0x1A0;
        i32(frame.sp + 0x32C) = 0;
        i32(frame.sp + 0x328) = 0x20;
        i32(frame.sp + 0x31C) = 0x42B078 /* "rank" */;
        i32(frame.sp + 0x334) = 3;
        i32(frame.sp + 0x338) = frame.sp + 0x1C0;
        i32(frame.sp + 0x340) = 0;
        i32(frame.sp + 0x33C) = 0x20;
        i32(frame.sp + 0x330) = 0x42B080 /* "chassis" */;
        i32(frame.sp + 0x348) = 3;
        i32(frame.sp + 0x34C) = frame.sp + 0x180;
        i32(frame.sp + 0x350) = 0x20;
        i32(frame.sp + 0x354) = 0;
        i32(frame.sp + 0x344) = 0x42B088 /* "money" */;
        i32(frame.sp + 0x35C) = 3;
        i32(frame.sp + 0x364) = 0x40;
        i32(frame.sp + 0x360) = i32(frame.sp + 0x3EC);
        i32(frame.sp + 0x368) = 0;
        i32(frame.sp + 0x358) = 0x42B090 /* "goal" */;
        i32(frame.sp + 0x370) = 5;
        i32(frame.sp + 0x36C) = 0x42B098 /* "car_bar" */;
        i32(frame.sp + 0x37C) = 0;
        i32(frame.sp + 0x374) = frame.sp + 0x1E0;
        i32(frame.sp + 0x378) = 0;
        uint64_t v234 = u64(0x4DD298);
        int32_t v235 = i32(0x4DD2A0);
        u64(frame.sp + 0x380) = u64(0x4DD290);
        u64(frame.sp + 0x388) = v234;
        i32(frame.sp + 0x390) = v235;
        call(f_003A5FD0, 0x36BFC8, frame.sp + 0x3C0, 0, 0x14);
        i32(frame.sp + 0x3C0) = 0x42B328 /* "repair.lyt" */;
        i32(frame.sp + 0x3C4) = frame.sp + 0x240;
        i32(frame.sp + 0x3C8) = 0x36D428;
        u64(frame.sp + 0x3A0) = u64(frame.sp + 0x3C0);
        u64(frame.sp + 0x3A8) = u64(frame.sp + 0x3C8);
        i32(frame.sp + 0x3B0) = i32(frame.sp + 0x3D0);
        int32_t v255 = frame.sp + 0x1E0;
        if (call(f_00270C10, 0x36C020, frame.sp + 0x3A0, -999, -999, 3) == -2) {
            Num r260 = f32(frame.sp + 0xD0) - f32(frame.sp + 0xCC);
            if (!(abs(r260) <= 1.1920929e-07f)) {
                call(f_00271930, 0x36C06C, 4);
                call(f_002E25A0, 0x36C078, 0, r260);
                call(f_0036D330, 0x36C080);
                v255 = frame.sp + 0x1E0;
            } else {
                v255 = frame.sp + 0x1E0;
            }
        }
        call(f_0036D7A8, 0x36C08C, v255, 2);
        call(f_0036DE90, 0x36C098, frame.sp + 0x50, 2);
        v44 = call(f_002754E8, 0x36C0A4, frame.sp, 2);
    } else {
        call(f_00271D08, 0x36BBBC, 0x42B270 /* "Sorry" */, 0x42B278 /* "This car has no damage." */);
        v44 = call(f_002754E8, 0x36BBC8, frame.sp, 2);
    }
    return ret(v44);
}
DECOMP_PORT(0036BB20, kDiffNoResult)

// HomeBasePickCarScreen
static void decomp_0036C0E8(void) {
    Frame frame(0x8F0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v672;
    i32(frame.sp + 0x740) = self;
    i32(frame.sp + 0x744) = b;
    i32(frame.sp + 0x748) = c;
    i32(frame.sp + 0x74C) = d;
    call(f_0012C5D8, 0x36C140);
    int32_t v25 = call(f_002E1BB0, 0x36C148);
    i32(frame.sp + 0x810) = frame.sp + 0x188;
    i32(frame.sp + 0x7F0) = frame.sp + 0x150;
    i32(frame.sp + 0x824) = frame.sp + 0x1A8;
    i32(frame.sp + 0x764) = frame.sp + 0x1E0;
    i32(frame.sp + 0x77C) = frame.sp + 0x200;
    i32(frame.sp + 0x79C) = frame.sp + 0x238;
    i32(frame.sp + 0x7B0) = frame.sp + 0x258;
    i32(frame.sp + 0x7DC) = frame.sp + 0x290;
    i32(frame.sp + 0x7F8) = frame.sp + 0x2D0;
    i32(frame.sp + 0x81C) = frame.sp + 0x310;
    i32(frame.sp + 0x760) = frame.sp + 0x350;
    i32(frame.sp + 0x788) = frame.sp + 0x390;
    i32(frame.sp + 0x7A4) = frame.sp + 0x3B0;
    i32(frame.sp + 0x7B8) = frame.sp + 0x3D0;
    i32(frame.sp + 0x7D0) = frame.sp + 0x3F0;
    i32(frame.sp + 0x800) = frame.sp + 0x450;
    i32(frame.sp + 0x808) = frame.sp + 0x464;
    i32(frame.sp + 0x814) = frame.sp + 0x478;
    i32(frame.sp + 0x820) = frame.sp + 0x48C;
    i32(frame.sp + 0x750) = frame.sp + 0x4A0;
    i32(frame.sp + 0x758) = frame.sp + 0x4B4;
    i32(frame.sp + 0x768) = frame.sp + 0x4C8;
    i32(frame.sp + 0x774) = frame.sp + 0x4DC;
    i32(frame.sp + 0x780) = frame.sp + 0x4F0;
    i32(frame.sp + 0x78C) = frame.sp + 0x504;
    i32(frame.sp + 0x82C) = frame.sp + 0x40;
    i32(frame.sp + 0x794) = frame.sp + 0x518;
    i32(frame.sp + 0x7A8) = frame.sp + 0x52C;
    i32(frame.sp + 0x7C4) = frame.sp + 0x104;
    i32(frame.sp + 0x7B4) = frame.sp + 0x540;
    i32(frame.sp + 0x7C0) = frame.sp + 0x554;
    i32(frame.sp + 0x770) = frame.sp + 0x80;
    i32(frame.sp + 0x7D8) = frame.sp + 0x568;
    i32(frame.sp + 0x7E0) = frame.sp + 0x57C;
    i32(frame.sp + 0x7CC) = frame.sp + 0x108;
    i32(frame.sp + 0x7E8) = frame.sp + 0x590;
    i32(frame.sp + 0x7EC) = frame.sp + 0x5A4;
    i32(frame.sp + 0x798) = frame.sp + 0xC0;
    i32(frame.sp + 0x7FC) = frame.sp + 0x5B8;
    i32(frame.sp + 0x804) = frame.sp + 0x5CC;
    i32(frame.sp + 0x7D4) = frame.sp + 0x10C;
    i32(frame.sp + 0x80C) = frame.sp + 0x5E0;
    i32(frame.sp + 0x818) = frame.sp + 0x5F4;
    i32(frame.sp + 0x828) = frame.sp + 0x608;
    i32(frame.sp + 0x754) = frame.sp + 0x61C;
    i32(frame.sp + 0x75C) = frame.sp + 0x630;
    i32(frame.sp + 0x76C) = frame.sp + 0x644;
    i32(frame.sp + 0x778) = frame.sp + 0x658;
    i32(frame.sp + 0x784) = frame.sp + 0x66C;
    i32(frame.sp + 0x790) = frame.sp + 0x680;
    i32(frame.sp + 0x7A0) = frame.sp + 0x694;
    i32(frame.sp + 0x7AC) = frame.sp + 0x6A8;
    i32(frame.sp + 0x7BC) = frame.sp + 0x6BC;
    i32(frame.sp + 0x7C8) = frame.sp + 0x6D0;
    i32(frame.sp + 0x7F4) = frame.sp + 0x720;
    i32(frame.sp + 0x7E4) = frame.sp + 0x700;
    if (v25 <= 0) {
        int32_t v108 = i32(0x42AF20 /* "a bug" */);
        int32_t v109 = i8(0x42AF24);
        u64(frame.sp) = u64(0x42AF18 /* "this is a bug" */);
        i32(frame.sp + 8) = v108;
        i8(frame.sp + 0xC) = v109;
        i8(frame.sp + 0xD) = i8(0x42AF25);
        i32(frame.sp + 0x100) = 0;
    } else {
        int32_t v91 = call(f_002E4280, 0x36C32C, 0);
        call(f_003A778C, 0x36C338, frame.sp, i32(v91 + 0xC));
        int32_t v100 = call(f_0012C898, 0x36C340, frame.sp);
        i32(frame.sp + 0x100) = i32(v100 + 0x10) != 0;
    }
    if (1 >= v25) {
        int32_t v132 = i32(0x42AF20 /* "a bug" */);
        int32_t v133 = i8(0x42AF24);
        u64(frame.sp + 0x40) = u64(0x42AF18 /* "this is a bug" */);
        i32(frame.sp + 0x48) = v132;
        i8(frame.sp + 0x4C) = v133;
        i8(frame.sp + 0x4D) = i8(0x42AF25);
        i32(frame.sp + 0x104) = 0;
    } else {
        int32_t v115 = call(f_002E4280, 0x36C3A8, 1);
        call(f_003A778C, 0x36C3B4, frame.sp + 0x40, i32(v115 + 0xC));
        int32_t v124 = call(f_0012C898, 0x36C3BC, frame.sp + 0x40);
        i32(frame.sp + 0x104) = i32(v124 + 0x10) != 0;
    }
    if (2 >= v25) {
        int32_t v156 = i32(0x42AF20 /* "a bug" */);
        int32_t v157 = i8(0x42AF24);
        u64(frame.sp + 0x80) = u64(0x42AF18 /* "this is a bug" */);
        i32(frame.sp + 0x88) = v156;
        i8(frame.sp + 0x8C) = v157;
        i8(frame.sp + 0x8D) = i8(0x42AF25);
        i32(frame.sp + 0x108) = 0;
    } else {
        int32_t v139 = call(f_002E4280, 0x36C420, 2);
        call(f_003A778C, 0x36C42C, frame.sp + 0x80, i32(v139 + 0xC));
        int32_t v148 = call(f_0012C898, 0x36C434, frame.sp + 0x80);
        i32(frame.sp + 0x108) = i32(v148 + 0x10) != 0;
    }
    if (3 >= v25) {
        int32_t v180 = i32(0x42AF20 /* "a bug" */);
        int32_t v181 = i8(0x42AF24);
        u64(frame.sp + 0xC0) = u64(0x42AF18 /* "this is a bug" */);
        i32(frame.sp + 0xC8) = v180;
        i8(frame.sp + 0xCC) = v181;
        i8(frame.sp + 0xCD) = i8(0x42AF25);
        i32(frame.sp + 0x10C) = 0;
    } else {
        int32_t v163 = call(f_002E4280, 0x36C498, 3);
        call(f_003A778C, 0x36C4A4, frame.sp + 0xC0, i32(v163 + 0xC));
        int32_t v172 = call(f_0012C898, 0x36C4AC, frame.sp + 0xC0);
        i32(frame.sp + 0x10C) = i32(v172 + 0x10) != 0;
    }
    int32_t v185 = frame.sp + 0x120;
    int32_t v186 = frame.sp + 0x110;
    int32_t v187 = 0;
    for (;;) {
        if (v187 >= v25) {
            i32(v186) = 0;
            f32(v185) = 1.0f;
        } else {
            int32_t v190 = call(f_002E4280, 0x36C524, v187);
            int32_t v194 = call(f_002DD718, 0x36C52C, i32(v190 + 4));
            f32(v186) = 1.0f - call_f(f_002DD710, 0x36C538, v194);
            f32(v185) = 1.0f - call_f(f_002DD708, 0x36C548, v194);
        }
        int32_t v208 = v187 + 1;
        if (v208 >= v25) {
            i32(v186 + 4) = 0;
            f32(v185 + 4) = 1.0f;
            v187 += 2;
        } else {
            v187 += 2;
            int32_t v210 = call(f_002E4280, 0x36C570, v208);
            int32_t v214 = call(f_002DD718, 0x36C578, i32(v210 + 4));
            f32(v186 + 4) = 1.0f - call_f(f_002DD710, 0x36C584, v214);
            f32(v185 + 4) = 1.0f - call_f(f_002DD708, 0x36C594, v214);
        }
        v185 += 8;
        v186 += 8;
        if (v187 >= 4) {
            Num r229 = f32(frame.sp + 0x110);
            Num r232 = f32(frame.sp + 0x120);
            i32(frame.sp + 0x140) = 0;
            i32(frame.sp + 0x144) = 0x42B588;
            i32(frame.sp + 0x148) = 1;
            f32(frame.sp + 0x14C) = r229;
            int32_t v237 = call(f_00298900, 0x36C5EC, 0x42AED8 /* "arenacb.gtx" */);
            i32(frame.sp + 0x170) = v237;
            if (v237 == 0) call(f_00331E48, 0x36C604, 0x42AEE8 /* "ProgressBar: couldn't get font %s!" */, 0x42AED8 /* "arenacb.gtx" */);
            int32_t v254 = i32(frame.sp + 0x810);
            call(f_003A7068, 0x36C644, i32(frame.sp + 0x7F0), 0x42AF10 /* "%s-%d%%" */, 0x42B018 /* "status" */, to_int(r229 * 100.0f + 0.5f));
            f32(frame.sp + 0x184) = r232;
            i32(frame.sp + 0x144) = 0x42B528;
            Num r267 = f32(frame.sp + 0x114);
            Num r268 = f32(frame.sp + 0x124);
            i32(v254 + 0x10) = 0;
            i32(v254 + 0x14) = 0x42B588;
            i32(v254 + 0x18) = 1;
            f32(v254 + 0x1C) = r267;
            int32_t v269 = call(f_00298900, 0x36C674, 0x42AED8 /* "arenacb.gtx" */);
            i32(v254 + 0x40) = v269;
            if (v269 == 0) call(f_00331E48, 0x36C68C, 0x42AEE8 /* "ProgressBar: couldn't get font %s!" */, 0x42AED8 /* "arenacb.gtx" */);
            int32_t v280 = i32(frame.sp + 0x764);
            call(f_003A7068, 0x36C6B4, i32(frame.sp + 0x824), 0x42AF10 /* "%s-%d%%" */, 0x42B018 /* "status" */, to_int(r267 * 100.0f + 0.5f));
            f32(v254 + 0x54) = r268;
            i32(v254 + 0x14) = 0x42B528;
            Num r293 = f32(frame.sp + 0x118);
            Num r294 = f32(frame.sp + 0x128);
            i32(v280 + 0x10) = 0;
            i32(v280 + 0x14) = 0x42B588;
            i32(v280 + 0x18) = 1;
            f32(v280 + 0x1C) = r293;
            int32_t v295 = call(f_00298900, 0x36C6E4, 0x42AED8 /* "arenacb.gtx" */);
            i32(v280 + 0x40) = v295;
            if (v295 == 0) call(f_00331E48, 0x36C6FC, 0x42AEE8 /* "ProgressBar: couldn't get font %s!" */, 0x42AED8 /* "arenacb.gtx" */);
            int32_t v306 = i32(frame.sp + 0x79C);
            call(f_003A7068, 0x36C724, i32(frame.sp + 0x77C), 0x42AF10 /* "%s-%d%%" */, 0x42B018 /* "status" */, to_int(r293 * 100.0f + 0.5f));
            f32(v280 + 0x54) = r294;
            i32(v280 + 0x14) = 0x42B528;
            Num r319 = f32(frame.sp + 0x11C);
            Num r320 = f32(frame.sp + 0x12C);
            i32(v306 + 0x10) = 0;
            i32(v306 + 0x14) = 0x42B588;
            i32(v306 + 0x18) = 1;
            f32(v306 + 0x1C) = r319;
            int32_t v321 = call(f_00298900, 0x36C754, 0x42AED8 /* "arenacb.gtx" */);
            i32(v306 + 0x40) = v321;
            if (v321 == 0) call(f_00331E48, 0x36C76C, 0x42AEE8 /* "ProgressBar: couldn't get font %s!" */, 0x42AED8 /* "arenacb.gtx" */);
            call(f_003A7068, 0x36C7A0, i32(frame.sp + 0x7B0), 0x42AF10 /* "%s-%d%%" */, 0x42B018 /* "status" */, to_int(r319 * 100.0f + 0.5f));
            f32(v306 + 0x54) = r320;
            i32(v306 + 0x14) = 0x42B528;
            i32(frame.sp + 0x2A4) = 0x42B648;
            i32(frame.sp + 0x2A0) = 0;
            i32(frame.sp + 0x2B8) = 0;
            i32(frame.sp + 0x2BC) = 0;
            call(f_003A5FD0, 0x36C7D0, frame.sp + 0x2C0, 0, 3);
            i32(frame.sp + 0x2E4) = 0x42B648;
            i32(0x3E5B2C) = i32(frame.sp + 0x7DC);
            i32(frame.sp + 0x2E0) = 0;
            i32(frame.sp + 0x2F8) = 0;
            i32(frame.sp + 0x2FC) = 0;
            call(f_003A5FD0, 0x36C7FC, frame.sp + 0x300, 0, 3);
            i32(frame.sp + 0x324) = 0x42B648;
            i32(0x3E5B34) = i32(frame.sp + 0x7F8);
            i32(frame.sp + 0x320) = 0;
            i32(frame.sp + 0x338) = 0;
            i32(frame.sp + 0x33C) = 0;
            call(f_003A5FD0, 0x36C828, frame.sp + 0x340, 0, 3);
            int32_t v371 = i32(frame.sp + 0x760);
            i32(0x3E5B30) = i32(frame.sp + 0x81C);
            call(f_0036D0B0, 0x36C83C, v371);
            int32_t v375 = call(f_002E1D98, 0x36C844);
            call(f_002E2850, 0x36C850, v375, i32(frame.sp + 0x788));
            int32_t v383 = call(f_002E0F10, 0x36C858);
            int32_t v387 = call(f_002E0F10, 0x36C860);
            int32_t v391 = call(f_002E2A70, 0x36C868, v387 + 1);
            call(f_003A7068, 0x36C87C, i32(frame.sp + 0x7A4), 0x42B010 /* "%d%s" */, v383 + 1, v391);
            int32_t v401 = call(f_002E41C0, 0x36C884);
            call(f_003A778C, 0x36C890, i32(frame.sp + 0x7B8), i32(v401 + 0xC));
            int32_t v409 = call(f_002E2EC8, 0x36C898);
            int32_t v413 = call(f_002E4280, 0x36C8A0, v409);
            int32_t v417 = call(f_002DD718, 0x36C8A8, i32(v413 + 4));
            Num r424 = call_f(f_002DD708, 0x36C8B4, v417);
            Num r429 = call_f(f_002DD710, 0x36C8C0, v417);
            i32(frame.sp + 0x404) = 0x42B588;
            Num r435 = 1.0f - r429;
            i32(i32(frame.sp + 0x7D0) + 0x18) = 1;
            i32(frame.sp + 0x400) = 0;
            f32(frame.sp + 0x40C) = r435;
            int32_t v436 = call(f_00298900, 0x36C8EC, 0x42AED8 /* "arenacb.gtx" */);
            i32(frame.sp + 0x430) = v436;
            if (v436 == 0) call(f_00331E48, 0x36C904, 0x42AEE8 /* "ProgressBar: couldn't get font %s!" */, 0x42AED8 /* "arenacb.gtx" */);
            call(f_003A7068, 0x36C940, frame.sp + 0x410, 0x42AF10 /* "%s-%d%%" */, 0x42B018 /* "status" */, to_int(r435 * 100.0f + 0.5f));
            i32(i32(frame.sp + 0x800) + 4) = 8;
            int32_t v469 = i32(frame.sp + 0x800);
            i32(v469 + 0xC) = 0;
            i32(v469 + 0x10) = 0;
            i32(i32(frame.sp + 0x808) + 0x10) = 0x125;
            i32(i32(frame.sp + 0x800) + 8) = 0x36D468;
            int32_t v491 = i32(frame.sp + 0x808);
            i32(v491 + 4) = 6;
            i32(v491 + 0xC) = 0;
            int32_t v499 = i32(frame.sp + 0x814);
            i32(v499 + 4) = 6;
            i32(v499 + 0xC) = 2;
            i32(v499 + 0x10) = 0x127;
            i32(i32(frame.sp + 0x808) + 8) = 0;
            int32_t v503 = i32(frame.sp + 0x820);
            i32(v503 + 0x10) = 0x1B;
            i32(v503 + 0xC) = 9;
            i32(v503 + 4) = 6;
            i32(i32(frame.sp + 0x814) + 8) = 0;
            i32(i32(frame.sp + 0x750) + 0xC) = 4;
            int32_t v509 = i32(frame.sp + 0x750);
            i32(v503 + 8) = 0;
            i32(v509 + 4) = 3;
            i32(v509 + 0x10) = 0;
            i32(v509 + 8) = i32(frame.sp + 0x740);
            int32_t v515 = i32(frame.sp + 0x758);
            i32(v515 + 0x10) = 0;
            i32(v515 + 0xC) = 0x40;
            i32(v515 + 4) = 3;
            i32(frame.sp + 0x4A0) = 0x42B398 /* "prompt" */;
            i32(frame.sp + 0x48C) = 0x42AE50;
            i32(frame.sp + 0x450) = 0x42AE50;
            i32(frame.sp + 0x464) = 0x42AE50;
            i32(frame.sp + 0x478) = 0x42AE50;
            i32(frame.sp + 0x404) = 0x42B528;
            i32(frame.sp + 0x4B4) = 0x42B3A0 /* "car1" */;
            f32(frame.sp + 0x444) = 1.0f - r424;
            i32(frame.sp + 0x5F4) = 0x42B070 /* "tablist" */;
            i32(i32(frame.sp + 0x758) + 8) = frame.sp;
            int32_t v525 = i32(frame.sp + 0x768);
            i32(v525 + 4) = 0;
            i32(frame.sp + 0x4C8) = 0x42B3A0 /* "car1" */;
            i32(v525 + 0xC) = 0xE;
            i32(frame.sp + 0x658) = 0x42B458 /* "durability" */;
            i32(v525 + 0x10) = 0;
            i32(frame.sp + 0x66C) = 0x42B468 /* "durability_bar" */;
            i32(v525 + 8) = 0;
            i32(frame.sp + 0x680) = 0x42B078 /* "rank" */;
            int32_t v534 = i32(frame.sp + 0x774);
            i32(v534 + 0x10) = 0;
            i32(frame.sp + 0x694) = 0x42B080 /* "chassis" */;
            i32(v534 + 8) = frame.sp + 0x100;
            i32(frame.sp + 0x6A8) = 0x42B088 /* "money" */;
            i32(v534 + 4) = 2;
            i32(frame.sp + 0x6BC) = 0x42B090 /* "goal" */;
            i32(v534 + 0xC) = 0;
            int32_t v541 = i32(frame.sp + 0x780);
            i32(v541 + 0x10) = 0;
            int32_t v542 = i32(frame.sp + 0x7F4);
            i32(v541 + 4) = 5;
            i32(v541 + 0xC) = 0;
            i32(v541 + 8) = frame.sp + 0x130;
            int32_t v543 = i32(frame.sp + 0x78C);
            i32(v543 + 0x10) = 0;
            int32_t v544 = i32(frame.sp + 0x82C);
            i32(v543 + 4) = 3;
            i32(v543 + 8) = v544;
            i32(v543 + 0xC) = 0x40;
            int32_t v546 = i32(frame.sp + 0x794);
            i32(v546 + 0xC) = 0xF;
            i32(v546 + 0x10) = 0;
            i32(v546 + 4) = 0;
            i32(v546 + 8) = 0;
            int32_t v548 = i32(frame.sp + 0x7A8);
            i32(v548 + 0x10) = 0;
            int32_t v549 = i32(frame.sp + 0x7C4);
            i32(v548 + 4) = 2;
            i32(v548 + 0xC) = 0;
            i32(v548 + 8) = v549;
            i32(frame.sp + 0x540) = 0x42B3D8 /* "status2" */;
            int32_t v551 = i32(frame.sp + 0x7B4);
            i32(frame.sp + 0x518) = 0x42B3C0 /* "car2" */;
            i32(frame.sp + 0x52C) = 0x42B3C8 /* "is_demo2" */;
            i32(frame.sp + 0x4DC) = 0x42B3A8 /* "is_demo1" */;
            i32(frame.sp + 0x4F0) = 0x42B3B8 /* "status1" */;
            i32(v551 + 8) = i32(frame.sp + 0x810);
            i32(v551 + 0x10) = 0;
            i32(frame.sp + 0x504) = 0x42B3C0 /* "car2" */;
            i32(v551 + 4) = 5;
            i32(v551 + 0xC) = 0;
            int32_t v554 = i32(frame.sp + 0x7C0);
            i32(v554 + 4) = 3;
            i32(v554 + 0x10) = 0;
            int32_t v555 = i32(frame.sp + 0x770);
            i32(v554 + 0xC) = 0x40;
            i32(v554 + 8) = v555;
            int32_t v556 = i32(frame.sp + 0x7D8);
            i32(v556 + 0xC) = 0x10;
            i32(v556 + 0x10) = 0;
            i32(v556 + 4) = 0;
            i32(v556 + 8) = 0;
            int32_t v557 = i32(frame.sp + 0x7E0);
            i32(v557 + 0x10) = 0;
            int32_t v558 = i32(frame.sp + 0x7CC);
            i32(v557 + 4) = 2;
            i32(v557 + 0xC) = 0;
            i32(v557 + 8) = v558;
            int32_t v560 = i32(frame.sp + 0x7E8);
            i32(v560 + 0x10) = 0;
            int32_t v561 = i32(frame.sp + 0x764);
            i32(v560 + 4) = 5;
            i32(v560 + 0xC) = 0;
            i32(v560 + 8) = v561;
            int32_t v563 = i32(frame.sp + 0x7EC);
            i32(v563 + 0x10) = 0;
            int32_t v564 = i32(frame.sp + 0x798);
            i32(v563 + 4) = 3;
            i32(v563 + 0xC) = 0x40;
            i32(v563 + 8) = v564;
            int32_t v565 = i32(frame.sp + 0x7FC);
            i32(v565 + 0xC) = 0x11;
            i32(v565 + 0x10) = 0;
            i32(v565 + 4) = 0;
            i32(v565 + 8) = 0;
            i32(frame.sp + 0x568) = 0x42B3E0 /* "car3" */;
            i32(frame.sp + 0x57C) = 0x42B3E8 /* "is_demo3" */;
            i32(frame.sp + 0x590) = 0x42B3F8 /* "status3" */;
            int32_t v566 = i32(frame.sp + 0x804);
            i32(frame.sp + 0x5B8) = 0x42B400 /* "car4" */;
            i32(v566 + 4) = 2;
            i32(frame.sp + 0x5CC) = 0x42B408 /* "is_demo4" */;
            i32(v566 + 8) = i32(frame.sp + 0x7D4);
            i32(frame.sp + 0x5A4) = 0x42B400 /* "car4" */;
            i32(frame.sp + 0x554) = 0x42B3E0 /* "car3" */;
            i32(v566 + 0xC) = 0;
            i32(v566 + 0x10) = 0;
            int32_t v569 = i32(0x3E5B2C);
            int32_t v570 = i32(frame.sp + 0x80C);
            i32(v570 + 0x10) = 0;
            int32_t v573 = i32(frame.sp + 0x79C);
            i32(v570 + 4) = 5;
            i32(v570 + 0xC) = 0;
            i32(v570 + 8) = v573;
            int32_t v575 = i32(frame.sp + 0x818);
            i32(v575 + 4) = 0xF;
            i32(v575 + 0x10) = 0;
            int32_t v576 = i32(frame.sp + 0x748);
            i32(v575 + 0xC) = 0;
            i32(v575 + 8) = v576;
            int32_t v577 = i32(0x3E5B34);
            int32_t v578 = i32(frame.sp + 0x828);
            i32(v578 + 4) = 3;
            i32(v578 + 0xC) = 3;
            i32(v578 + 0x10) = 0;
            i32(v578 + 8) = v569 + 0x30;
            int32_t v580 = i32(frame.sp + 0x754);
            i32(v580 + 4) = 5;
            i32(v580 + 0x10) = 0;
            i32(v580 + 8) = v569;
            i32(v580 + 0xC) = 0;
            int32_t v582 = i32(frame.sp + 0x75C);
            i32(v582 + 4) = 3;
            i32(v582 + 0xC) = 3;
            i32(v582 + 0x10) = 0;
            i32(v582 + 8) = v577 + 0x30;
            int32_t v583 = i32(0x3E5B30);
            int32_t v584 = i32(frame.sp + 0x76C);
            i32(frame.sp + 0x5E0) = 0x42B418 /* "status4" */;
            i32(frame.sp + 0x608) = 0x42B420 /* "speed" */;
            i32(frame.sp + 0x61C) = 0x42B428 /* "speed_bar" */;
            i32(frame.sp + 0x630) = 0x42B438 /* "handling" */;
            i32(frame.sp + 0x644) = 0x42B448 /* "handling_bar" */;
            i32(v584 + 4) = 5;
            i32(v584 + 0x10) = 0;
            i32(v584 + 0xC) = 0;
            i32(v584 + 8) = v577;
            int32_t v587 = i32(frame.sp + 0x778);
            i32(v587 + 4) = 3;
            i32(v587 + 0xC) = 3;
            i32(v587 + 0x10) = 0;
            i32(v587 + 8) = v583 + 0x30;
            int32_t v588 = i32(frame.sp + 0x784);
            i32(v588 + 4) = 5;
            i32(v588 + 0x10) = 0;
            i32(v588 + 0xC) = 0;
            i32(v588 + 8) = v583;
            int32_t v589 = i32(frame.sp + 0x790);
            i32(v589 + 0x10) = 0;
            int32_t v590 = i32(frame.sp + 0x7A4);
            i32(v589 + 4) = 3;
            i32(v589 + 0xC) = 0x20;
            i32(v589 + 8) = v590;
            int32_t v591 = i32(frame.sp + 0x7A0);
            i32(v591 + 0x10) = 0;
            int32_t v592 = i32(frame.sp + 0x7B8);
            i32(v591 + 0xC) = 0x20;
            i32(v591 + 4) = 3;
            i32(v591 + 8) = v592;
            int32_t v593 = i32(frame.sp + 0x7AC);
            i32(v593 + 0xC) = 0x20;
            i32(v593 + 0x10) = 0;
            int32_t v595 = i32(frame.sp + 0x788);
            i32(v593 + 4) = 3;
            i32(v593 + 8) = v595;
            int32_t v596 = i32(frame.sp + 0x7BC);
            i32(v596 + 4) = 3;
            i32(v596 + 0xC) = 0x40;
            i32(v596 + 0x10) = 0;
            i32(v596 + 8) = i32(frame.sp + 0x760);
            int32_t v598 = i32(frame.sp + 0x7C8);
            i32(v598 + 4) = 5;
            i32(frame.sp + 0x6D0) = 0x42B098 /* "car_bar" */;
            int32_t v599 = i32(frame.sp + 0x7D0);
            i32(v598 + 0xC) = 0;
            i32(v598 + 8) = v599;
            i32(v598 + 0x10) = 0;
            uint64_t v603 = u64(0x4DD298);
            int32_t v604 = i32(0x4DD2A0);
            u64(frame.sp + 0x6E4) = u64(0x4DD290);
            u64(frame.sp + 0x6EC) = v603;
            i32(frame.sp + 0x6F4) = v604;
            call(f_003A5FD0, 0x36CE3C, v542, 0, 0x14);
            i32(frame.sp + 0x724) = i32(frame.sp + 0x800);
            i32(frame.sp + 0x720) = i32(frame.sp + 0x744);
            i32(frame.sp + 0x728) = 0x36D050;
            u64(frame.sp + 0x700) = u64(frame.sp + 0x720);
            u64(frame.sp + 0x708) = u64(frame.sp + 0x728);
            i32(frame.sp + 0x710) = i32(frame.sp + 0x730);
            int32_t v621 = call(f_00270C10, 0x36CE98, i32(frame.sp + 0x7E4), -999, -999, 3);
            i32(0x3E5B2C) = 0;
            i32(0x3E5B34) = 0;
            i32(0x3E5B30) = 0;
            call(f_0012C828, 0x36CEB4);
            int32_t v631 = i32(frame.sp + 0x74C);
            if (v621 < 0xE) {
                i32(v631) = v621;
                int32_t v684 = i32(frame.sp + 0x7DC);
                call(f_0036D7A8, 0x36CF70, i32(frame.sp + 0x7D0), 2);
                call(f_0036E118, 0x36CF7C, i32(frame.sp + 0x81C), 2);
                call(f_0036E118, 0x36CF88, i32(frame.sp + 0x7F8), 2);
                call(f_0036E118, 0x36CF94, i32(frame.sp + 0x7DC), 2);
                v672 = 0;
                if (frame.sp + 0x130 != v684) {
                    int32_t v704 = v684 - 0x58;
                    for (;;) {
                        call_at(i32(i32(v704 + 0x14) + 8), 0x36CFB4, v704, 0);
                        int32_t v713 = frame.sp + 0x130 != v704;
                        v704 -= 0x58;
                        if (v713 == 0) {
                            v672 = 0;
                            break;
                        }
                    }
                }
            } else {
                int32_t v633 = call(f_002E2EC8, 0x36CEC8);
                int32_t v636 = i32(frame.sp + 0x7D0);
                if (v621 - 0xE != v633) {
                    int32_t v638 = call(f_002E4280, 0x36CED8, v621 - 0xE);
                    int32_t v641 = i32(v638 + 4);
                    call(f_002E2ED8, 0x36CEE4, v621 - 0xE);
                    call(f_002E2420, 0x36CEF4, v641, 1, 0);
                    v636 = i32(frame.sp + 0x7D0);
                }
                call(f_0036D7A8, 0x36CF00, v636, 2);
                int32_t v658 = i32(frame.sp + 0x7DC);
                call(f_0036E118, 0x36CF10, i32(frame.sp + 0x81C), 2);
                call(f_0036E118, 0x36CF1C, i32(frame.sp + 0x7F8), 2);
                call(f_0036E118, 0x36CF28, i32(frame.sp + 0x7DC), 2);
                v672 = 1;
                if (frame.sp + 0x130 != v658) {
                    int32_t v673 = v658 - 0x58;
                    for (;;) {
                        call_at(i32(i32(v673 + 0x14) + 8), 0x36CF4C, v673, 0);
                        int32_t v682 = frame.sp + 0x130 != v673;
                        v673 -= 0x58;
                        if (v682 == 0) {
                            v672 = 1;
                            break;
                        }
                    }
                }
            }
            return ret(v672);
        }
    }
}
DECOMP_PORT(0036C0E8, 0)

// TownStaticInit3
static void decomp_0036D000(void) {
    Frame frame(0x10);
    call(f_00119290, 0x36D014, 0x4DD2A8);
    i32(0x4DD294) = 0x7B;
    i32(0x4DD288) = 0x7F000000;
    i32(0x4DD290) = 0;
    i32(0x4DD2A0) = 0;
    i32(0x4DD298) = 0;
    i32(0x4DD29C) = 0;
    return ret(0x4DD290);
}
DECOMP_PORT(0036D000, 0)

// HomeBasePickCarStep
static void decomp_0036D050(void) {
    Frame frame(0x30);
    int32_t v3 = call(f_00271878, 0x36D060);
    call(f_002E2708, 0x36D06C, v3, frame.sp);
    int32_t v15 = i32(0x3E5B34);
    i32(i32(0x3E5B2C) + 0x28) = i32(frame.sp + 4);
    int32_t v18 = i32(0x3E5B30);
    i32(v15 + 0x28) = i32(frame.sp + 8);
    i32(v18 + 0x28) = i32(frame.sp + 0xC);
    return ret(0);
}
DECOMP_PORT(0036D050, 0)
