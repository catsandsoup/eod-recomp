// What the announcer says: the choice of a sentence and the pieces it is put together from.
// One function per piece of a sentence that depends on a car, a track or a number.
// State: 0x4A15C4, 0x3D22B0, 0x3D6124, 0x3D7220, 0x4A15C0, 0x4A0CE8, 0x3D6048, 0x3D611C, 0x4A0CEC, 0x4A0CED.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/announcer.h"

extern "C" {
void f_00120C50(void), f_00120CE0(void), f_00120D10(void), f_00120D40(void), f_00120DA8(void), f_00125388(void), f_001BBEE8(void);
void f_0023EB90(void), f_0023ECC0(void), f_00258080(void), f_002679D0(void), f_002679E0(void), f_002679F0(void), f_00267A00(void);
void f_00267A10(void), f_00267A20(void), f_00267A30(void), f_00267A50(void), f_00267A70(void), f_00268490(void), f_002DE250(void);
void f_003A5FD0(void);
}

using namespace decomp_lang;

// AnnounceNode434Say
static void decomp_00250268(void) {
    Frame frame(0xC0);
    int32_t v40;
    int32_t driver = call(f_001BBEE8, 0x25028C, announcer::event_car());
    int32_t v16 = call_at(i32(i32(driver) + 0x1C), 0x2502A0, driver);
    int32_t v19 = i32(v16 + 0x248);
    call(f_003A5FD0, 0x2502B4, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = call(f_00267A30, 0x2502BC, v19);
    i32(frame.sp + 0x24) = 0x118C;
    i32(frame.sp + 0x28) = 0x1452;
    int32_t v33 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v33 == 0) {
        v40 = 0x3D7220;
    } else {
        v40 = 0x4A15A8;
    }
    uint64_t v42 = u64(v40 + 8);
    uint64_t v43 = u64(v40 + 0x10);
    u64(frame.sp + 0x20) = u64(v40);
    u64(frame.sp + 0x28) = v42;
    u64(frame.sp + 0x30) = v43;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x2503AC, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00250268, 0)

// AnnounceNode439Say
static void decomp_002503E0(void) {
    Frame frame(0x1A0);
    int32_t v80;
    int32_t driver = call(f_001BBEE8, 0x250414, announcer::event_car());
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x250428, driver);
    int32_t v23 = frame.sp + 0xA0;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x250440, v23, 0, 0x20);
    i32(frame.sp + 0xA4) = 0x1452;
    i32(frame.sp + 0xA0) = 0x1190;
    call(f_003A5FD0, 0x25045C, frame.sp + 0xC0, 0, 0x20);
    i32(frame.sp + 0xC4) = 0x1452;
    i32(frame.sp + 0xC0) = 0x1191;
    call(f_003A5FD0, 0x250478, frame.sp + 0xE0, 0, 0x20);
    int32_t v46 = call(f_00267A50, 0x250480, v24);
    i32(frame.sp + 0xE8) = 0x1452;
    i32(frame.sp + 0xE0) = v46;
    i32(frame.sp + 0xE4) = 0x1192;
    call(f_003A5FD0, 0x2504A0, frame.sp + 0x100, 0, 0x20);
    int32_t v57 = call(f_00267A50, 0x2504A8, v24);
    i32(frame.sp + 0x108) = 0x1452;
    i32(frame.sp + 0x100) = v57;
    i32(frame.sp + 0x104) = 0x1193;
    call(f_003A5FD0, 0x2504CC, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0x118F;
    int32_t v69 = frame.sp;
    for (;;) {
        uint64_t v74 = u64(v23 + 8);
        uint64_t v75 = u64(v23 + 0x10);
        uint64_t v76 = u64(v23 + 0x18);
        u64(v69) = u64(v23);
        u64(v69 + 8) = v74;
        u64(v69 + 0x10) = v75;
        u64(v69 + 0x18) = v76;
        v23 += 0x20;
        v69 += 0x20;
        if (v23 == frame.sp + 0x140) {
            if (announcer::uses_copy() == 0) {
                v80 = 0x3D7220;
            } else {
                v80 = 0x4A15A8;
            }
            uint64_t v82 = u64(v80 + 8);
            uint64_t v83 = u64(v80 + 0x10);
            u64(frame.sp + 0xA0) = u64(v80);
            u64(frame.sp + 0xA8) = v82;
            u64(frame.sp + 0xB0) = v83;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x2505B0, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(002503E0, 0)

// AnnounceNode560Check
static void decomp_002505E8(void) {
    Frame frame(0x270);
    int32_t i;
    int32_t v4;
    int32_t v36;
    int32_t v6;
    int32_t v38;
    int32_t driver;
    int32_t v48;
    int32_t v17;
    int32_t v20;
    int32_t v54;
    v4 = 0;
    v6 = 0;
L2506AC:
    for (;;) {
        v17 = v6;
        if (v6 >= call(f_00120C50, 0x2506B4)) {
            v20 = 0x232;
            if (v4 == 3) v20 = 0x231;
            announcer::node() = v20;
            return ret(v20);
        }
        call(f_00120D40, 0x250628, v17, frame.sp);
        i = 0;
        if (i32(frame.sp + 0x1E0) <= 0) {
            v36 = v6 + 1;
        } else {
            v36 = v6 + 1;
            v38 = i * 0x10;
            for (;;) {
                driver = call(f_001BBEE8, 0x25064C, announcer_facts::car());
                v48 = call_at(i32(i32(driver) + 0x1C), 0x250660, driver);
                v54 = i32(frame.sp + 0x1E0);
                if (i32(frame.sp + v38) == i32(v48 + 0x248)) {
                    v4 = i32(frame.sp + v38 + 4) == 1 ? v4 + 1 : v4;
                    break;
                }
                ++i;
                v38 = i * 0x10;
                if (i >= v54) {
                    v6 = v36;
                    goto L2506AC;
                }
            }
        }
        v6 = v36;
    }
}
DECOMP_PORT(002505E8, 0)

// AnnounceNode562Check
static void decomp_00250700(void) {
    Frame frame(0x270);
    int32_t i;
    int32_t v4;
    int32_t v36;
    int32_t v6;
    int32_t v38;
    int32_t driver;
    int32_t v48;
    int32_t v17;
    int32_t v20;
    int32_t v54;
    v4 = 0;
    v6 = 0;
L2507C8:
    for (;;) {
        v17 = v6;
        if (v6 >= call(f_00120C50, 0x2507D0)) {
            v20 = 0x234;
            if (v4 == 3) v20 = 0x233;
            announcer::node() = v20;
            return ret(v20);
        }
        call(f_00120D40, 0x250740, v17, frame.sp);
        i = 0;
        if (i32(frame.sp + 0x1E0) <= 0) {
            v36 = v6 + 1;
        } else {
            v36 = v6 + 1;
            v38 = i * 0x10;
            for (;;) {
                driver = call(f_001BBEE8, 0x250764, announcer_facts::car());
                v48 = call_at(i32(i32(driver) + 0x1C), 0x250778, driver);
                v54 = i32(frame.sp + 0x1E0);
                if (i32(frame.sp + v38) == i32(v48 + 0x248)) {
                    v4 = 5 >= i32(frame.sp + v38 + 4) ? v4 + 1 : v4;
                    break;
                }
                ++i;
                v38 = i * 0x10;
                if (i >= v54) {
                    v6 = v36;
                    goto L2507C8;
                }
            }
        }
        v6 = v36;
    }
}
DECOMP_PORT(00250700, 0)

// AnnounceNode564Check
static void decomp_00250818(void) {
    int32_t i = 0;
    int32_t v4 = announcer_facts::car();
    int32_t v5 = 0;
    if (announcer::player_count() != 0) {
        for (;;) {
            int32_t v11 = announcer::player_count();
            if (u8(i + 0x4A0CE8) == v4) {
                int32_t v20 = -1;
                int32_t j = 0;
                if (announcer::player_count() != 0) {
                    if (u8(0x4A0CE8) != announcer_facts::car()) {
                        int32_t v26 = announcer::player_count();
                        for (;;) {
                            ++j;
                            if (j >= v26) break;
                            v26 = announcer::player_count();
                            if (u8(j + 0x4A0CE8) == announcer_facts::car()) {
                                v20 = j;
                                break;
                            }
                        }
                    } else {
                        v20 = 0;
                    }
                }
                v5 = u8(v20 + 0x4A0CE0) == 5;
                break;
            }
            ++i;
            if (i >= v11) break;
        }
    }
    if (v5 == 0) {
        announcer::node() = 0x236;
        return ret(0x236);
    }
    announcer::node() = 0x235;
    return ret(0x235);
}
DECOMP_PORT(00250818, 0)

// AnnounceNode566Check
static void decomp_00250910(void) {
    Frame frame(0x270);
    int32_t i;
    int32_t v34;
    int32_t v4;
    int32_t v36;
    int32_t driver;
    int32_t v14;
    int32_t v46;
    int32_t v20;
    int32_t v52;
    int32_t v57;
    v4 = 0;
    v14 = 0;
    if (call(f_00120C50, 0x25093C) > 0) {
L2509D4:
        for (;;) {
            v20 = v4;
            if (v4 >= call(f_00120C50, 0x2509DC)) {
                v4 = quotient(v14, call(f_00120C50, 0x2509F0)) == 3;
                break;
            }
            call(f_00120D40, 0x250958, v20, frame.sp);
            i = 0;
            if (i32(frame.sp + 0x1E0) <= 0) {
                v34 = v4 + 1;
            } else {
                v34 = v4 + 1;
                v36 = i * 0x10;
                for (;;) {
                    driver = call(f_001BBEE8, 0x25097C, announcer_facts::car());
                    v46 = call_at(i32(i32(driver) + 0x1C), 0x250990, driver);
                    v52 = i32(frame.sp + 0x1E0);
                    if (i32(frame.sp + v36) == i32(v46 + 0x248)) {
                        v14 += i32(frame.sp + v36 + 4);
                        break;
                    }
                    ++i;
                    v36 = i * 0x10;
                    if (i >= v52) {
                        v4 = v34;
                        goto L2509D4;
                    }
                }
            }
            v4 = v34;
        }
    }
    v57 = 0x237;
    if (v4 == 0) v57 = 0x238;
    announcer::node() = v57;
    return ret(v57);
}
DECOMP_PORT(00250910, 0)

// AnnounceNode568Check
static void decomp_00250A48(void) {
    Frame frame(0x270);
    int32_t i;
    int32_t v4;
    int32_t v36;
    int32_t v6;
    int32_t v38;
    int32_t driver;
    int32_t v48;
    int32_t v17;
    int32_t v20;
    int32_t v54;
    int32_t v58;
    v4 = 0x270F;
    v6 = 0;
L250B08:
    for (;;) {
        v17 = v6;
        if (v6 >= call(f_00120C50, 0x250B10)) {
            v20 = 0x23A;
            if (v4 == 3) v20 = 0x239;
            announcer::node() = v20;
            return ret(v20);
        }
        call(f_00120D40, 0x250A88, v17, frame.sp);
        i = 0;
        if (i32(frame.sp + 0x1E0) <= 0) {
            v36 = v6 + 1;
        } else {
            v36 = v6 + 1;
            v38 = i * 0x10;
            for (;;) {
                driver = call(f_001BBEE8, 0x250AAC, announcer_facts::car());
                v48 = call_at(i32(i32(driver) + 0x1C), 0x250AC0, driver);
                v54 = i32(frame.sp + 0x1E0);
                if (i32(frame.sp + v38) == i32(v48 + 0x248)) {
                    v58 = i32(frame.sp + v38 + 4);
                    v4 = v58 < v4 ? v58 : v4;
                    break;
                }
                ++i;
                v38 = i * 0x10;
                if (i >= v54) {
                    v6 = v36;
                    goto L250B08;
                }
            }
        }
        v6 = v36;
    }
}
DECOMP_PORT(00250A48, 0)

// AnnounceNode570Check
static void decomp_00250B58(void) {
    Frame frame(0x270);
    int32_t i;
    int32_t v4;
    int32_t v36;
    int32_t v6;
    int32_t v38;
    int32_t driver;
    int32_t v48;
    int32_t v17;
    int32_t v20;
    int32_t v54;
    int32_t v58;
    v4 = 0;
    v6 = 0;
L250C18:
    for (;;) {
        v17 = v6;
        if (v6 >= call(f_00120C50, 0x250C20)) {
            v20 = 0x23C;
            if (v4 == 0xC) v20 = 0x23B;
            announcer::node() = v20;
            return ret(v20);
        }
        call(f_00120D40, 0x250B98, v17, frame.sp);
        i = 0;
        if (i32(frame.sp + 0x1E0) <= 0) {
            v36 = v6 + 1;
        } else {
            v36 = v6 + 1;
            v38 = i * 0x10;
            for (;;) {
                driver = call(f_001BBEE8, 0x250BBC, announcer_facts::car());
                v48 = call_at(i32(i32(driver) + 0x1C), 0x250BD0, driver);
                v54 = i32(frame.sp + 0x1E0);
                if (i32(frame.sp + v38) == i32(v48 + 0x248)) {
                    v58 = i32(frame.sp + v38 + 4);
                    v4 = v4 < v58 ? v58 : v4;
                    break;
                }
                ++i;
                v38 = i * 0x10;
                if (i >= v54) {
                    v6 = v36;
                    goto L250C18;
                }
            }
        }
        v6 = v36;
    }
}
DECOMP_PORT(00250B58, 0)

// AnnounceNode572Check
static void decomp_00250C68(void) {
    Frame frame(0x270);
    int32_t v67;
    int32_t v4;
    int32_t v6;
    int32_t i;
    int32_t v17;
    int32_t v49;
    int32_t v51;
    Num r22;
    int32_t driver;
    Num r28;
    int32_t v61;
    int32_t v30;
    v4 = 0;
    v6 = 0;
L250D2C:
    for (;;) {
        v17 = v6;
        if (v6 >= call(f_00120C50, 0x250D34)) {
            r22 = to_float(v4);
            r28 = r22 / to_float(call(f_00120C50, 0x250D48));
            v30 = 0x23E;
            if (0.19f < r28) {
                r22 = 0.26f;
                v30 = 0x23D;
                if (!(r28 < 0.26f)) v30 = 0x23E;
            }
            announcer::node() = v30;
            return ret_f(r22, v30);
        }
        call(f_00120D40, 0x250CA8, v17, frame.sp);
        i = 0;
        if (i32(frame.sp + 0x1E0) <= 0) {
            v49 = v6 + 1;
        } else {
            v49 = v6 + 1;
            v51 = i * 0x10;
            for (;;) {
                driver = call(f_001BBEE8, 0x250CCC, announcer_facts::car());
                v61 = call_at(i32(i32(driver) + 0x1C), 0x250CE0, driver);
                v67 = i32(frame.sp + 0x1E0);
                if (i32(frame.sp + v51) == i32(v61 + 0x248)) {
                    v4 = i32(frame.sp + v51 + 4) == 1 ? v4 + 1 : v4;
                    break;
                }
                ++i;
                v51 = i * 0x10;
                if (i >= v67) {
                    v6 = v49;
                    goto L250D2C;
                }
            }
        }
        v6 = v49;
    }
}
DECOMP_PORT(00250C68, kDiffFloatRet)

// AnnounceNode574Check
static void decomp_00250DD0(void) {
    Frame frame(0x40);
    int32_t v35;
    int32_t v42;
    int32_t v9 = announcer_facts::car();
    if (announcer::has_eve_drivers() == 0) {
        call(f_00120D10, 0x250E04, 0x496750);
        announcer::has_eve_drivers() = 1;
    }
    int32_t driver = call(f_001BBEE8, 0x250E20, v9);
    int32_t v25 = call_at(i32(i32(driver) + 0x1C), 0x250E34, driver);
    int32_t v28 = i32(v25 + 0x248);
    if (announcer::has_eve_drivers() != 0) {
        v35 = announcer::eve_driver_count();
    } else {
        call(f_00120D10, 0x250E4C, 0x496750);
        announcer::has_eve_drivers() = 1;
        v35 = announcer::eve_driver_count();
    }
    int32_t i = 0;
    if (v35 <= 0) {
        v42 = 0;
    } else {
        int32_t v39 = i * 0x10;
        for (;;) {
            v42 = i;
            if (i32(v39 + 0x496750) == v28) break;
            ++i;
            v39 = i * 0x10;
            if (i >= v35) {
                v42 = 0;
                break;
            }
        }
    }
    int32_t v49 = 0x240;
    if (i32(v42 * 0x10 + 0x496758) >= 0x3E9) v49 = 0x23F;
    announcer::node() = v49;
    return ret(v49);
}
DECOMP_PORT(00250DD0, 0)

// AnnounceNode575Say
static void decomp_00250EE0(void) {
    Frame frame(0xF0);
    int32_t v49;
    int32_t driver = call(f_001BBEE8, 0x250F00, announcer_facts::car());
    int32_t v15 = call_at(i32(i32(driver) + 0x1C), 0x250F14, driver);
    int32_t v18 = i32(v15 + 0x248);
    call(f_003A5FD0, 0x250F28, frame.sp + 0x40, 0, 0x20);
    i32(frame.sp + 0x40) = call(f_00267A50, 0x250F30, v18);
    i32(frame.sp + 0x44) = 0x11F4;
    i32(frame.sp + 0x48) = 0x1452;
    call(f_003A5FD0, 0x250F50, frame.sp + 0x60, 0, 0x20);
    i32(frame.sp + 0x60) = 0x11F3;
    i32(frame.sp + 0x64) = 0x1452;
    int32_t v38 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x40);
    u64(frame.sp + 8) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
    if (v38 == 0) {
        v49 = 0x3D7220;
    } else {
        v49 = 0x4A15A8;
    }
    uint64_t v52 = u64(v49 + 8);
    uint64_t v53 = u64(v49 + 0x10);
    u64(frame.sp + 0x40) = u64(v49);
    u64(frame.sp + 0x48) = v52;
    u64(frame.sp + 0x50) = v53;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
        u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x25107C, frame.sp, 2, frame.sp + 0xA0);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x245;
    return ret(0x245);
}
DECOMP_PORT(00250EE0, 0)

// AnnounceNode576Say
static void decomp_002510B8(void) {
    Frame frame(0xB0);
    int32_t v46;
    int32_t driver = call(f_001BBEE8, 0x2510D8, announcer_facts::car());
    int32_t v14 = call_at(i32(i32(driver) + 0x1C), 0x2510EC, driver);
    int32_t v17 = i32(v14 + 0x248);
    call(f_003A5FD0, 0x251100, frame.sp + 0x20, 0, 0x20);
    int32_t v25 = call(f_00267A30, 0x251108, v17);
    int32_t v29 = announcer_facts::car();
    int32_t v30 = announcer::car_places();
    i32(frame.sp + 0x20) = v25;
    i32(frame.sp + 0x24) = 0x11F5;
    i32(frame.sp + 0x28) = call(f_002679E0, 0x25112C, u8(v30 + v29));
    i32(frame.sp + 0x2C) = 0x1452;
    int32_t v39 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v39 == 0) {
        v46 = 0x3D7220;
    } else {
        v46 = 0x4A15A8;
    }
    uint64_t v49 = u64(v46 + 8);
    uint64_t v50 = u64(v46 + 0x10);
    u64(frame.sp + 0x20) = u64(v46);
    u64(frame.sp + 0x28) = v49;
    u64(frame.sp + 0x30) = v50;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x251218, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x241;
    return ret(0x241);
}
DECOMP_PORT(002510B8, 0)

// AnnounceNode736Say
static void decomp_00251250(void) {
    Frame frame(0xC0);
    int32_t v72;
    int32_t driver = call(f_001BBEE8, 0x251274, u8(0xC6C80));
    int32_t v16 = call_at(i32(i32(driver) + 0x1C), 0x251288, driver);
    int32_t v20 = i32(v16 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x251294, u8(0xC6C81));
    int32_t v28 = call_at(i32(i32(driver2) + 0x1C), 0x2512A8, driver2);
    int32_t v32 = i32(v28 + 0x248);
    int32_t driver3 = call(f_001BBEE8, 0x2512B4, u8(0xC6C82));
    int32_t v40 = call_at(i32(i32(driver3) + 0x1C), 0x2512C8, driver3);
    int32_t v43 = i32(v40 + 0x248);
    call(f_003A5FD0, 0x2512DC, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = 0xDE4;
    i32(frame.sp + 0x24) = call(f_00267A50, 0x2512EC, v20);
    i32(frame.sp + 0x28) = call(f_00267A00, 0x2512F8, v32);
    i32(frame.sp + 0x2C) = call(f_002679F0, 0x251304, v43);
    i32(frame.sp + 0x30) = 0x1452;
    int32_t v65 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v65 == 0) {
        v72 = 0x3D7220;
    } else {
        v72 = 0x4A15A8;
    }
    uint64_t v75 = u64(v72 + 8);
    uint64_t v76 = u64(v72 + 0x10);
    u64(frame.sp + 0x20) = u64(v72);
    u64(frame.sp + 0x28) = v75;
    u64(frame.sp + 0x30) = v76;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x2513F0, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00251250, 0)

// AnnounceNode737Say
static void decomp_00251428(void) {
    Frame frame(0xA0);
    int32_t v46;
    call(f_00268490, 0x251450, 0, Num(1.0f), Num(12.0f), Num(1.0f));
    int32_t driver = call(f_001BBEE8, 0x25145C, u8(0xC6C80));
    int32_t v22 = call_at(i32(i32(driver) + 0x1C), 0x251470, driver);
    int32_t v25 = i32(v22 + 0x248);
    call(f_003A5FD0, 0x251484, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = 0x1461;
    i32(frame.sp + 0x24) = call(f_00267A10, 0x251494, v25);
    i32(frame.sp + 0x28) = 0x1452;
    int32_t v39 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v39 == 0) {
        v46 = 0x3D7220;
    } else {
        v46 = 0x4A15A8;
    }
    uint64_t v49 = u64(v46 + 8);
    uint64_t v50 = u64(v46 + 0x10);
    u64(frame.sp + 0x20) = u64(v46);
    u64(frame.sp + 0x28) = v49;
    u64(frame.sp + 0x30) = v50;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x251580, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = 0x2EC;
    return ret(0x2EC);
}
DECOMP_PORT(00251428, 0)

// AnnounceNode738Say
static void decomp_002515B0(void) {
    Frame frame(0xA0);
    int32_t v37;
    int32_t driver = call(f_001BBEE8, 0x2515CC, u8(0x4A0CF9));
    int32_t v13 = call_at(i32(i32(driver) + 0x1C), 0x2515E0, driver);
    int32_t v16 = i32(v13 + 0x248);
    call(f_003A5FD0, 0x2515F4, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = 0x1460;
    i32(frame.sp + 0x24) = call(f_00267A20, 0x251604, v16);
    i32(frame.sp + 0x28) = 0x1452;
    int32_t v30 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v30 == 0) {
        v37 = 0x3D7220;
    } else {
        v37 = 0x4A15A8;
    }
    uint64_t v40 = u64(v37 + 8);
    uint64_t v41 = u64(v37 + 0x10);
    u64(frame.sp + 0x20) = u64(v37);
    u64(frame.sp + 0x28) = v40;
    u64(frame.sp + 0x30) = v41;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x2516F0, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(002515B0, 0)

// AnnounceNode739Say
static void decomp_00251720(void) {
    Frame frame(0xC0);
    int32_t v72;
    int32_t driver = call(f_001BBEE8, 0x251744, u8(0xC6C80));
    int32_t v16 = call_at(i32(i32(driver) + 0x1C), 0x251758, driver);
    int32_t v20 = i32(v16 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x251764, u8(0xC6C81));
    int32_t v28 = call_at(i32(i32(driver2) + 0x1C), 0x251778, driver2);
    int32_t v32 = i32(v28 + 0x248);
    int32_t driver3 = call(f_001BBEE8, 0x251784, u8(0xC6C82));
    int32_t v40 = call_at(i32(i32(driver3) + 0x1C), 0x251798, driver3);
    int32_t v43 = i32(v40 + 0x248);
    call(f_003A5FD0, 0x2517AC, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = 0xDE4;
    i32(frame.sp + 0x24) = call(f_00267A50, 0x2517BC, v20);
    i32(frame.sp + 0x28) = call(f_00267A00, 0x2517C8, v32);
    i32(frame.sp + 0x2C) = call(f_002679F0, 0x2517D4, v43);
    i32(frame.sp + 0x30) = 0x1452;
    int32_t v65 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v65 == 0) {
        v72 = 0x3D7220;
    } else {
        v72 = 0x4A15A8;
    }
    uint64_t v75 = u64(v72 + 8);
    uint64_t v76 = u64(v72 + 0x10);
    u64(frame.sp + 0x20) = u64(v72);
    u64(frame.sp + 0x28) = v75;
    u64(frame.sp + 0x30) = v76;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x2518C0, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00251720, 0)

// AnnounceNode740Say
static void decomp_002518F8(void) {
    Frame frame(0xC0);
    int32_t v72;
    int32_t driver = call(f_001BBEE8, 0x25191C, u8(0xC6C80));
    int32_t v16 = call_at(i32(i32(driver) + 0x1C), 0x251930, driver);
    int32_t v20 = i32(v16 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x25193C, u8(0xC6C81));
    int32_t v28 = call_at(i32(i32(driver2) + 0x1C), 0x251950, driver2);
    int32_t v32 = i32(v28 + 0x248);
    int32_t driver3 = call(f_001BBEE8, 0x25195C, u8(0xC6C82));
    int32_t v40 = call_at(i32(i32(driver3) + 0x1C), 0x251970, driver3);
    int32_t v43 = i32(v40 + 0x248);
    call(f_003A5FD0, 0x251984, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = 0xDE4;
    i32(frame.sp + 0x24) = call(f_00267A50, 0x251994, v20);
    i32(frame.sp + 0x28) = call(f_00267A00, 0x2519A0, v32);
    i32(frame.sp + 0x2C) = call(f_002679F0, 0x2519AC, v43);
    i32(frame.sp + 0x30) = 0x1452;
    int32_t v65 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v65 == 0) {
        v72 = 0x3D7220;
    } else {
        v72 = 0x4A15A8;
    }
    uint64_t v75 = u64(v72 + 8);
    uint64_t v76 = u64(v72 + 0x10);
    u64(frame.sp + 0x20) = u64(v72);
    u64(frame.sp + 0x28) = v75;
    u64(frame.sp + 0x30) = v76;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x251A98, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(002518F8, 0)

// AnnounceNode741Say
static void decomp_00251AD0(void) {
    Frame frame(0xA0);
    int32_t v38;
    int32_t driver = call(f_001BBEE8, 0x251AEC, announcer_facts::told_car());
    int32_t v13 = call_at(i32(i32(driver) + 0x1C), 0x251B00, driver);
    int32_t v16 = i32(v13 + 0x248);
    call(f_003A5FD0, 0x251B14, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = 0xDE0;
    i32(frame.sp + 0x24) = call(f_00267A20, 0x251B24, v16);
    i32(frame.sp + 0x28) = 0xDE1;
    i32(frame.sp + 0x2C) = 0x1452;
    int32_t v31 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v31 == 0) {
        v38 = 0x3D7220;
    } else {
        v38 = 0x4A15A8;
    }
    uint64_t v41 = u64(v38 + 8);
    uint64_t v42 = u64(v38 + 0x10);
    u64(frame.sp + 0x20) = u64(v38);
    u64(frame.sp + 0x28) = v41;
    u64(frame.sp + 0x30) = v42;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x251C18, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00251AD0, 0)

// AnnounceNode742Check
static void decomp_00251C48(void) {
    Frame frame(0x240);
    int32_t v44;
    int32_t v50;
    int32_t v9 = 1;
    int32_t driver = call(f_001BBEE8, 0x251C70, announcer_facts::told_car());
    int32_t v17 = 0;
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x251C84, driver);
    int32_t v21 = i32(v18 + 0x248);
    for (;;) {
        int32_t v27 = v17;
        if (v17 >= call(f_00120C50, 0x251D14)) {
            int32_t v30 = 0x2E8;
            if (v9 == 0xA) v30 = 0x2E7;
            announcer::node() = v30;
            return ret(v30);
        }
        call(f_00120D40, 0x251C98, v27, frame.sp);
        int32_t v41 = i32(frame.sp + 0x1E0);
        if (v41 <= 0) {
            v44 = v17 + 1;
        } else {
            v44 = v17 + 1;
            if (i32(frame.sp) != v21) {
                int32_t i = 1;
                for (;;) {
                    v50 = i * 0x10;
                    if (i >= v41) break;
                    ++i;
                    if (i32(frame.sp + v50) == v21) {
                        v9 = i32(frame.sp + v50 + 4) == 1 ? v9 + 1 : v9;
                        break;
                    }
                }
            } else {
                v9 = i32(frame.sp + 4) == 1 ? v9 + 1 : v9;
            }
        }
        v17 = v44;
    }
}
DECOMP_PORT(00251C48, 0)

// AnnounceNode744Check
static void decomp_00251D50(void) {
    Frame frame(0x240);
    int32_t v44;
    int32_t v50;
    int32_t v9 = 1;
    int32_t driver = call(f_001BBEE8, 0x251D78, announcer_facts::told_car());
    int32_t v17 = 0;
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x251D8C, driver);
    int32_t v21 = i32(v18 + 0x248);
    for (;;) {
        int32_t v27 = v17;
        if (v17 >= call(f_00120C50, 0x251E1C)) {
            int32_t v30 = 0x412;
            if (v9 == 5) v30 = 0x2E9;
            announcer::node() = v30;
            return ret(v30);
        }
        call(f_00120D40, 0x251DA0, v27, frame.sp);
        int32_t v41 = i32(frame.sp + 0x1E0);
        if (v41 <= 0) {
            v44 = v17 + 1;
        } else {
            v44 = v17 + 1;
            if (i32(frame.sp) != v21) {
                int32_t i = 1;
                for (;;) {
                    v50 = i * 0x10;
                    if (i >= v41) break;
                    ++i;
                    if (i32(frame.sp + v50) == v21) {
                        v9 = i32(frame.sp + v50 + 4) == 1 ? v9 + 1 : v9;
                        break;
                    }
                }
            } else {
                v9 = i32(frame.sp + 4) == 1 ? v9 + 1 : v9;
            }
        }
        v17 = v44;
    }
}
DECOMP_PORT(00251D50, 0)

// AnnounceNode746Check
static void decomp_00251E58(void) {
    Frame frame(0x240);
    int32_t v44;
    int32_t v50;
    int32_t v9 = 1;
    int32_t driver = call(f_001BBEE8, 0x251E80, announcer_facts::told_car());
    int32_t v17 = 0;
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x251E94, driver);
    int32_t v21 = i32(v18 + 0x248);
    for (;;) {
        int32_t v27 = v17;
        if (v17 >= call(f_00120C50, 0x251F24)) {
            int32_t v30 = 0x410;
            if (v9 == 1) v30 = 0x2EB;
            announcer::node() = v30;
            return ret(v30);
        }
        call(f_00120D40, 0x251EA8, v27, frame.sp);
        int32_t v41 = i32(frame.sp + 0x1E0);
        if (v41 <= 0) {
            v44 = v17 + 1;
        } else {
            v44 = v17 + 1;
            if (i32(frame.sp) != v21) {
                int32_t i = 1;
                for (;;) {
                    v50 = i * 0x10;
                    if (i >= v41) break;
                    ++i;
                    if (i32(frame.sp + v50) == v21) {
                        v9 = i32(frame.sp + v50 + 4) == 1 ? v9 + 1 : v9;
                        break;
                    }
                }
            } else {
                v9 = i32(frame.sp + 4) == 1 ? v9 + 1 : v9;
            }
        }
        v17 = v44;
    }
}
DECOMP_PORT(00251E58, 0)

// AnnounceNode765Say
static void decomp_00251F60(void) {
    Frame frame(0x110);
    int32_t v60;
    int32_t driver = call(f_001BBEE8, 0x251F8C, u8(0xC6C80));
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x251FA0, driver);
    int32_t v21 = frame.sp + 0x60;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x251FB8, v21, 0, 0x20);
    int32_t v30 = call(f_00267A30, 0x251FC0, v22);
    i32(frame.sp + 0x68) = 0x1452;
    i32(frame.sp + 0x60) = v30;
    i32(frame.sp + 0x64) = 0xE22;
    call(f_003A5FD0, 0x251FE4, frame.sp + 0x80, 0, 0x20);
    i32(frame.sp + 0x84) = 0x1452;
    i32(frame.sp + 0x80) = 0xE20;
    call(f_003A5FD0, 0x252000, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA4) = 0x1452;
    i32(frame.sp + 0xA0) = 0xE21;
    int32_t v49 = frame.sp;
    for (;;) {
        uint64_t v54 = u64(v21 + 8);
        uint64_t v55 = u64(v21 + 0x10);
        uint64_t v56 = u64(v21 + 0x18);
        u64(v49) = u64(v21);
        u64(v49 + 8) = v54;
        u64(v49 + 0x10) = v55;
        u64(v49 + 0x18) = v56;
        v21 += 0x20;
        v49 += 0x20;
        if (v21 == frame.sp + 0xC0) {
            if (announcer::uses_copy() == 0) {
                v60 = 0x3D7220;
            } else {
                v60 = 0x4A15A8;
            }
            uint64_t v63 = u64(v60 + 8);
            uint64_t v64 = u64(v60 + 0x10);
            u64(frame.sp + 0x60) = u64(v60);
            u64(frame.sp + 0x68) = v63;
            u64(frame.sp + 0x70) = v64;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x2520E8, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00251F60, 0)

// AnnounceNode766Say
static void decomp_00252120(void) {
    Frame frame(0x120);
    int32_t v79;
    int32_t driver = call(f_001BBEE8, 0x252150, u8(0xC6C80));
    int32_t v20 = call_at(i32(i32(driver) + 0x1C), 0x252164, driver);
    int32_t v23 = frame.sp + 0x60;
    int32_t v24 = i32(v20 + 0x248);
    call(f_003A5FD0, 0x25217C, v23, 0, 0x20);
    i32(frame.sp + 0x60) = call(f_00267A30, 0x252184, v24);
    int32_t v37 = announcer_facts::told_number();
    i32(frame.sp + 0x64) = 0x146A;
    i32(frame.sp + 0x68) = 0xDE2;
    int32_t v38 = call(f_002679D0, 0x2521A0, v37);
    i32(frame.sp + 0x70) = 0x1452;
    i32(frame.sp + 0x6C) = v38;
    call(f_003A5FD0, 0x2521B8, frame.sp + 0x80, 0, 0x20);
    i32(frame.sp + 0x80) = 0x1469;
    int32_t v50 = call(f_00267A30, 0x2521CC, v24);
    int32_t v53 = announcer_facts::told_number();
    i32(frame.sp + 0x84) = v50;
    i32(frame.sp + 0x88) = 0xDE2;
    int32_t v54 = call(f_002679D0, 0x2521DC, v53);
    i32(frame.sp + 0x90) = 0x1452;
    i32(frame.sp + 0x8C) = v54;
    call(f_003A5FD0, 0x2521F4, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA0) = call(f_002679D0, 0x252200, announcer_facts::told_number());
    i32(frame.sp + 0xA4) = 0x1452;
    int32_t v69 = frame.sp;
    for (;;) {
        uint64_t v73 = u64(v23 + 8);
        uint64_t v74 = u64(v23 + 0x10);
        uint64_t v75 = u64(v23 + 0x18);
        u64(v69) = u64(v23);
        u64(v69 + 8) = v73;
        u64(v69 + 0x10) = v74;
        u64(v69 + 0x18) = v75;
        v23 += 0x20;
        v69 += 0x20;
        if (v23 == frame.sp + 0xC0) {
            if (announcer::uses_copy() == 0) {
                v79 = 0x3D7220;
            } else {
                v79 = 0x4A15A8;
            }
            uint64_t v82 = u64(v79 + 8);
            uint64_t v83 = u64(v79 + 0x10);
            u64(frame.sp + 0x60) = u64(v79);
            u64(frame.sp + 0x68) = v82;
            u64(frame.sp + 0x70) = v83;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x2522E4, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00252120, 0)

// AnnounceNode767Say
static void decomp_00252320(void) {
    Frame frame(0x200);
    int32_t v124;
    int32_t driver = call(f_001BBEE8, 0x252360, u8(0xC6C80));
    int32_t v24 = call_at(i32(i32(driver) + 0x1C), 0x252374, driver);
    int32_t v27 = frame.sp + 0xC0;
    int32_t v28 = i32(v24 + 0x248);
    call(f_003A5FD0, 0x25238C, v27, 0, 0x20);
    int32_t v37 = call(f_002679D0, 0x252398, announcer_facts::told_number());
    i32(frame.sp + 0xC4) = 0x1452;
    i32(frame.sp + 0xC0) = v37;
    call(f_003A5FD0, 0x2523B0, frame.sp + 0xE0, 0, 0x20);
    int32_t v47 = call(f_00267A30, 0x2523B8, v28);
    int32_t v50 = announcer_facts::told_number();
    i32(frame.sp + 0xE0) = v47;
    i32(frame.sp + 0xE4) = 0x146A;
    i32(frame.sp + 0xE8) = 0xDE2;
    int32_t v51 = call(f_002679D0, 0x2523CC, v50);
    i32(frame.sp + 0xF0) = 0x1452;
    i32(frame.sp + 0xEC) = v51;
    call(f_003A5FD0, 0x2523E4, frame.sp + 0x100, 0, 0x20);
    i32(frame.sp + 0x100) = 0x1469;
    int32_t v61 = call(f_00267A30, 0x2523F0, v28);
    int32_t v64 = announcer_facts::told_number();
    i32(frame.sp + 0x104) = v61;
    i32(frame.sp + 0x108) = 0xDE2;
    int32_t v65 = call(f_002679D0, 0x252400, v64);
    i32(frame.sp + 0x110) = 0x1452;
    i32(frame.sp + 0x10C) = v65;
    call(f_003A5FD0, 0x252418, frame.sp + 0x120, 0, 0x20);
    int32_t v74 = announcer_facts::told_number();
    i32(frame.sp + 0x120) = 0xDE2;
    i32(frame.sp + 0x124) = call(f_002679D0, 0x252424, v74);
    int32_t v79 = call(f_00267A30, 0x252430, v28);
    i32(frame.sp + 0x130) = 0x1452;
    i32(frame.sp + 0x128) = v79;
    i32(frame.sp + 0x12C) = 0x146A;
    call(f_003A5FD0, 0x25244C, frame.sp + 0x140, 0, 0x20);
    int32_t v88 = announcer_facts::told_number();
    i32(frame.sp + 0x140) = 0xDE2;
    i32(frame.sp + 0x144) = call(f_002679D0, 0x252458, v88);
    i32(frame.sp + 0x148) = 0x1469;
    int32_t v93 = call(f_00267A20, 0x252468, v28);
    i32(frame.sp + 0x150) = 0x1452;
    i32(frame.sp + 0x14C) = v93;
    call(f_003A5FD0, 0x252480, frame.sp + 0x160, 0, 0x20);
    int32_t v102 = announcer_facts::told_number();
    i32(frame.sp + 0x160) = 0xDE2;
    i32(frame.sp + 0x164) = call(f_002679D0, 0x252490, v102);
    i32(frame.sp + 0x168) = call(f_00267A50, 0x25249C, v28);
    i32(frame.sp + 0x16C) = 0x146B;
    int32_t v113 = frame.sp;
    i32(frame.sp + 0x170) = 0x1452;
    for (;;) {
        uint64_t v118 = u64(v27 + 8);
        uint64_t v119 = u64(v27 + 0x10);
        uint64_t v120 = u64(v27 + 0x18);
        u64(v113) = u64(v27);
        u64(v113 + 8) = v118;
        u64(v113 + 0x10) = v119;
        u64(v113 + 0x18) = v120;
        v27 += 0x20;
        v113 += 0x20;
        if (v27 == frame.sp + 0x180) {
            if (announcer::uses_copy() == 0) {
                v124 = 0x3D7220;
            } else {
                v124 = 0x4A15A8;
            }
            uint64_t v127 = u64(v124 + 8);
            uint64_t v128 = u64(v124 + 0x10);
            u64(frame.sp + 0xC0) = u64(v124);
            u64(frame.sp + 0xC8) = v127;
            u64(frame.sp + 0xD0) = v128;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x100) = u64(frame.sp + 0xC0);
                u64(frame.sp + 0x108) = u64(frame.sp + 0xC8);
                u64(frame.sp + 0x110) = u64(frame.sp + 0xD0);
                announcer::spoke() = call(f_0023ECC0, 0x25258C, frame.sp, 6, frame.sp + 0x100);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00252320, 0)

// AnnounceNode771Say
static void decomp_002525D0(void) {
    Frame frame(0x150);
    int32_t v75;
    int32_t driver = call(f_001BBEE8, 0x2525FC, i32(0x3D6120));
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x252610, driver);
    int32_t v21 = frame.sp + 0x80;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x252628, v21, 0, 0x20);
    int32_t v30 = call(f_00267A50, 0x252630, v22);
    i32(frame.sp + 0x88) = 0x1452;
    i32(frame.sp + 0x80) = v30;
    i32(frame.sp + 0x84) = 0x12AB;
    call(f_003A5FD0, 0x252650, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA4) = 0x1452;
    i32(frame.sp + 0xA0) = 0x12AC;
    call(f_003A5FD0, 0x25266C, frame.sp + 0xC0, 0, 0x20);
    int32_t v48 = call(f_00267A50, 0x252674, v22);
    i32(frame.sp + 0xC8) = 0x1452;
    i32(frame.sp + 0xC0) = v48;
    i32(frame.sp + 0xC4) = 0x12AD;
    call(f_003A5FD0, 0x252694, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE0) = call(f_00267A50, 0x25269C, v22);
    i32(frame.sp + 0xE4) = 0x12AE;
    int32_t v64 = frame.sp;
    i32(frame.sp + 0xE8) = 0x1452;
    for (;;) {
        uint64_t v69 = u64(v21 + 8);
        uint64_t v70 = u64(v21 + 0x10);
        uint64_t v71 = u64(v21 + 0x18);
        u64(v64) = u64(v21);
        u64(v64 + 8) = v69;
        u64(v64 + 0x10) = v70;
        u64(v64 + 0x18) = v71;
        v21 += 0x20;
        v64 += 0x20;
        if (v21 == frame.sp + 0x100) {
            if (announcer::uses_copy() == 0) {
                v75 = 0x3D7220;
            } else {
                v75 = 0x4A15A8;
            }
            uint64_t v78 = u64(v75 + 8);
            uint64_t v79 = u64(v75 + 0x10);
            u64(frame.sp + 0x80) = u64(v75);
            u64(frame.sp + 0x88) = v78;
            u64(frame.sp + 0x90) = v79;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xC0) = u64(frame.sp + 0x80);
                u64(frame.sp + 0xC8) = u64(frame.sp + 0x88);
                u64(frame.sp + 0xD0) = u64(frame.sp + 0x90);
                announcer::spoke() = call(f_0023ECC0, 0x25278C, frame.sp, 4, frame.sp + 0xC0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = 0x304;
            return ret(0x304);
        }
    }
}
DECOMP_PORT(002525D0, 0)

// AnnounceNode801Check
static void decomp_002527C0(void) {
    Frame frame(0x30);
    int32_t v26;
    if (announcer::has_referee() == 0) {
        v26 = 0x322;
    } else {
        int32_t v8 = announcer::race_type();
        if (v8 != 0x4214) {
            if (v8 != 0x8882213) {
                v26 = -1;
            } else {
                v26 = 0x353;
            }
        } else {
            int32_t driver = call(f_001BBEE8, 0x2527F8, u8(0x4A0CE8));
            int32_t v19 = call_at(i32(i32(driver) + 0x10), 0x25280C, driver);
            if (i32(v19) != 1) {
                int32_t driver2 = call(f_001BBEE8, 0x252830, u8(0x4A0CE8));
                int32_t v35 = call_at(i32(i32(driver2) + 0x10), 0x252844, driver2);
                if (i32(v35) >= 5) {
                    v26 = -1;
                } else {
                    v26 = 0x323;
                }
            } else {
                v26 = 0x3B9;
            }
        }
    }
    announcer::node() = v26;
    return ret(v26);
}
DECOMP_PORT(002527C0, 0)

// AnnounceNode809Say
static void decomp_002528A0(void) {
    Frame frame(0xA0);
    int32_t v37;
    int32_t driver = call(f_001BBEE8, 0x2528BC, u8(0xC6C80));
    int32_t v13 = call_at(i32(i32(driver) + 0x1C), 0x2528D0, driver);
    int32_t v16 = i32(v13 + 0x248);
    call(f_003A5FD0, 0x2528E4, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = call(f_00267A30, 0x2528EC, v16);
    i32(frame.sp + 0x24) = 0x146D;
    i32(frame.sp + 0x28) = 0x1452;
    int32_t v30 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v30 == 0) {
        v37 = 0x3D7220;
    } else {
        v37 = 0x4A15A8;
    }
    uint64_t v40 = u64(v37 + 8);
    uint64_t v41 = u64(v37 + 0x10);
    u64(frame.sp + 0x20) = u64(v37);
    u64(frame.sp + 0x28) = v40;
    u64(frame.sp + 0x30) = v41;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x2529E0, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(002528A0, 0)

// AnnounceNode818Say
static void decomp_00252A10(void) {
    Frame frame(0xF0);
    int32_t v77;
    int32_t v27;
    int32_t v38;
    int32_t v11 = -1;
    int32_t i = 0;
    int32_t v19 = (int32_t)((uint32_t)announcer::car_count() / (uint32_t)3) & 0xFF;
    if (announcer::player_count() == 0) {
        v27 = frame.sp + 0x20;
    } else {
        int32_t v22 = u8(0x4A0CE8);
        v27 = frame.sp + 0x20;
        if (u8(announcer::car_places() + v22) >= v19) {
            int32_t v32 = announcer::player_count();
            for (;;) {
                ++i;
                if (i >= v32) break;
                v38 = u8(i + 0x4A0CE8);
                v32 = announcer::player_count();
                if (u8(announcer::car_places() + v38) < v19) {
                    v11 = v38;
                    break;
                }
            }
        } else {
            v11 = v22;
        }
    }
    int32_t driver = call(f_001BBEE8, 0x252AFC, -1 < v11 ? v11 : 0);
    int32_t v54 = call_at(i32(i32(driver) + 0x1C), 0x252B10, driver);
    int32_t v57 = i32(v54 + 0x248);
    call(f_003A5FD0, 0x252B24, v27, 0, 0x20);
    i32(frame.sp + 0x20) = call(f_00267A50, 0x252B2C, v57);
    i32(frame.sp + 0x24) = 0x146B;
    i32(frame.sp + 0x28) = 0x1452;
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (announcer::uses_copy() == 0) {
        v77 = 0x3D7220;
    } else {
        v77 = 0x4A15A8;
    }
    uint64_t v80 = u64(v77 + 8);
    uint64_t v81 = u64(v77 + 0x10);
    u64(frame.sp + 0x20) = u64(v77);
    u64(frame.sp + 0x28) = v80;
    u64(frame.sp + 0x30) = v81;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x252C1C, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00252A10, 0)

// AnnounceNode819Say
static void decomp_00252C58(void) {
    Frame frame(0xA0);
    int32_t v37;
    int32_t driver = call(f_001BBEE8, 0x252C74, u8(0x4A0CE8));
    int32_t v13 = call_at(i32(i32(driver) + 0x1C), 0x252C88, driver);
    int32_t v16 = i32(v13 + 0x248);
    call(f_003A5FD0, 0x252C9C, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = call(f_00267A70, 0x252CA4, v16);
    i32(frame.sp + 0x24) = 0x146C;
    i32(frame.sp + 0x28) = 0x1452;
    int32_t v30 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v30 == 0) {
        v37 = 0x3D7220;
    } else {
        v37 = 0x4A15A8;
    }
    uint64_t v40 = u64(v37 + 8);
    uint64_t v41 = u64(v37 + 0x10);
    u64(frame.sp + 0x20) = u64(v37);
    u64(frame.sp + 0x28) = v40;
    u64(frame.sp + 0x30) = v41;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x252D98, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00252C58, 0)

// AnnounceNode823Say
static void decomp_00252DC8(void) {
    Frame frame(0xA0);
    int32_t v37;
    int32_t driver = call(f_001BBEE8, 0x252DE4, u8(0x4A0CE8));
    int32_t v13 = call_at(i32(i32(driver) + 0x1C), 0x252DF8, driver);
    int32_t v16 = i32(v13 + 0x248);
    call(f_003A5FD0, 0x252E0C, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = call(f_00267A30, 0x252E14, v16);
    i32(frame.sp + 0x24) = 0xE2A;
    i32(frame.sp + 0x28) = 0x1452;
    int32_t v30 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v30 == 0) {
        v37 = 0x3D7220;
    } else {
        v37 = 0x4A15A8;
    }
    uint64_t v40 = u64(v37 + 8);
    uint64_t v41 = u64(v37 + 0x10);
    u64(frame.sp + 0x20) = u64(v37);
    u64(frame.sp + 0x28) = v40;
    u64(frame.sp + 0x30) = v41;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x252F08, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00252DC8, 0)

// AnnounceNode824Check
static void decomp_00252F38(void) {
    Frame frame(0x90);
    int32_t v50;
    int32_t v7 = announcer::car_count();
    int32_t v10 = 0;
    int32_t v24 = (int32_t)((uint32_t)v7 / (uint32_t)3) & 0xFF;
    int32_t v25 = v7 - v24;
    if (v25 < u8(announcer::car_places() + u8(0x4A0CE8))) {
        int32_t v28 = v7 - 1;
        int32_t v30 = 0;
        if (v25 >= v28) {
            v50 = v30 < 3;
        } else {
            for (;;) {
                int32_t v36 = u8(v28 + 0xC6C80);
                int32_t v38 = u8(0x4A0CE8);
                if (v36 != u8(0x4A0CE8)) v30 = call(f_0023EB90, 0x252FE4, v38, v36, Num(5.0f)) != 0 ? v30 + 1 : v30;
                --v28;
                if (announcer::car_count() - v24 >= v28) {
                    v50 = v30 < 3;
                    break;
                }
            }
        }
        v10 = v50 ^ 1;
    }
    int32_t v51 = 0x32D;
    if (v10 == 0) v51 = -1;
    announcer::node() = v51;
    return ret(v51);
}
DECOMP_PORT(00252F38, 0)

// AnnounceNode835Say
static void decomp_00253060(void) {
    Frame frame(0x1E0);
    int32_t v23;
    int32_t v106;
    int32_t i = 0;
    for (;;) {
        v23 = -1;
        if (i >= announcer::car_count()) break;
        if (call(f_00258080, 0x2530C8, i) == 0) {
            v23 = i;
            break;
        }
        ++i;
    }
    int32_t driver = call(f_001BBEE8, 0x2530E0, v23);
    int32_t v37 = call_at(i32(i32(driver) + 0x1C), 0x2530F4, driver);
    int32_t v40 = i32(v37 + 0x248);
    call(f_003A5FD0, 0x253108, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA0) = 0x140A;
    i32(frame.sp + 0xA4) = call(f_00267A10, 0x253118, v40);
    i32(frame.sp + 0xA8) = 0x1452;
    call(f_003A5FD0, 0x253130, frame.sp + 0xC0, 0, 0x20);
    i32(frame.sp + 0xC0) = call(f_00267A50, 0x253138, v40);
    i32(frame.sp + 0xC4) = 0x140B;
    i32(frame.sp + 0xC8) = 0x1452;
    call(f_003A5FD0, 0x253158, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE0) = 0x140C;
    i32(frame.sp + 0xE4) = call(f_00267A10, 0x253168, v40);
    i32(frame.sp + 0xE8) = 0x1452;
    call(f_003A5FD0, 0x253180, frame.sp + 0x100, 0, 0x20);
    i32(frame.sp + 0x100) = 0x140D;
    i32(frame.sp + 0x104) = call(f_00267A10, 0x253190, v40);
    i32(frame.sp + 0x108) = 0x1452;
    call(f_003A5FD0, 0x2531A8, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x120) = call(f_00267A50, 0x2531B0, v40);
    i32(frame.sp + 0x124) = 0x140E;
    int32_t v96 = frame.sp + 0xA0;
    i32(frame.sp + 0x128) = 0x1452;
    int32_t v97 = frame.sp;
    for (;;) {
        uint64_t v99 = u64(v96 + 8);
        uint64_t v100 = u64(v96 + 0x10);
        uint64_t v101 = u64(v96 + 0x18);
        u64(v97) = u64(v96);
        u64(v97 + 8) = v99;
        u64(v97 + 0x10) = v100;
        u64(v97 + 0x18) = v101;
        v96 += 0x20;
        v97 += 0x20;
        if (v96 == frame.sp + 0x140) {
            if (announcer::uses_copy() == 0) {
                v106 = 0x3D7220;
            } else {
                v106 = 0x4A15A8;
            }
            uint64_t v109 = u64(v106 + 8);
            uint64_t v110 = u64(v106 + 0x10);
            u64(frame.sp + 0xA0) = u64(v106);
            u64(frame.sp + 0xA8) = v109;
            u64(frame.sp + 0xB0) = v110;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xE0) = u64(frame.sp + 0xA0);
                u64(frame.sp + 0xE8) = u64(frame.sp + 0xA8);
                u64(frame.sp + 0xF0) = u64(frame.sp + 0xB0);
                announcer::spoke() = call(f_0023ECC0, 0x25329C, frame.sp, 5, frame.sp + 0xE0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00253060, 0)

// AnnounceNode836Say
static void decomp_002532F0(void) {
    Frame frame(0x160);
    int32_t v74;
    int32_t v23;
    int32_t i = 0;
    for (;;) {
        v23 = -1;
        if (i >= announcer::car_count()) break;
        if (call(f_00258080, 0x253358, i) == 0) {
            v23 = i;
            break;
        }
        ++i;
    }
    int32_t driver = call(f_001BBEE8, 0x253370, v23);
    int32_t v37 = call_at(i32(i32(driver) + 0x1C), 0x253384, driver);
    int32_t v40 = i32(v37 + 0x248);
    call(f_003A5FD0, 0x253398, frame.sp + 0x40, 0, 0x20);
    i32(frame.sp + 0x40) = call(f_00267A50, 0x2533A0, v40);
    i32(frame.sp + 0x44) = 0x140F;
    i32(frame.sp + 0x48) = 0x1452;
    call(f_003A5FD0, 0x2533C0, frame.sp + 0x60, 0, 0x20);
    i32(frame.sp + 0x60) = call(f_00267A50, 0x2533C8, v40);
    i32(frame.sp + 0x64) = 0x1410;
    i32(frame.sp + 0x68) = 0x1452;
    int32_t v63 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x40);
    u64(frame.sp + 8) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
    if (v63 == 0) {
        v74 = 0x3D7220;
    } else {
        v74 = 0x4A15A8;
    }
    uint64_t v77 = u64(v74 + 8);
    uint64_t v78 = u64(v74 + 0x10);
    u64(frame.sp + 0x40) = u64(v74);
    u64(frame.sp + 0x48) = v77;
    u64(frame.sp + 0x50) = v78;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
        u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x2534F0, frame.sp, 2, frame.sp + 0xA0);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(002532F0, 0)

// AnnounceNode837Say
static void decomp_00253540(void) {
    Frame frame(0x160);
    int32_t v74;
    int32_t v23;
    int32_t i = 0;
    for (;;) {
        v23 = -1;
        if (i >= announcer::car_count()) break;
        if (call(f_00258080, 0x2535A8, i) == 0) {
            v23 = i;
            break;
        }
        ++i;
    }
    int32_t driver = call(f_001BBEE8, 0x2535C0, v23);
    int32_t v37 = call_at(i32(i32(driver) + 0x1C), 0x2535D4, driver);
    int32_t v40 = i32(v37 + 0x248);
    call(f_003A5FD0, 0x2535E8, frame.sp + 0x40, 0, 0x20);
    i32(frame.sp + 0x40) = call(f_00267A50, 0x2535F0, v40);
    i32(frame.sp + 0x44) = 0x1411;
    i32(frame.sp + 0x48) = 0x1452;
    call(f_003A5FD0, 0x253610, frame.sp + 0x60, 0, 0x20);
    i32(frame.sp + 0x60) = call(f_00267A50, 0x253618, v40);
    i32(frame.sp + 0x64) = 0x1412;
    i32(frame.sp + 0x68) = 0x1452;
    int32_t v63 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x40);
    u64(frame.sp + 8) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
    if (v63 == 0) {
        v74 = 0x3D7220;
    } else {
        v74 = 0x4A15A8;
    }
    uint64_t v77 = u64(v74 + 8);
    uint64_t v78 = u64(v74 + 0x10);
    u64(frame.sp + 0x40) = u64(v74);
    u64(frame.sp + 0x48) = v77;
    u64(frame.sp + 0x50) = v78;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
        u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x253740, frame.sp, 2, frame.sp + 0xA0);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00253540, 0)

// AnnounceNode838Say
static void decomp_00253790(void) {
    Frame frame(0x160);
    int32_t v74;
    int32_t v23;
    int32_t i = 0;
    for (;;) {
        v23 = -1;
        if (i >= announcer::car_count()) break;
        if (call(f_00258080, 0x2537F8, i) == 0) {
            v23 = i;
            break;
        }
        ++i;
    }
    int32_t driver = call(f_001BBEE8, 0x253810, v23);
    int32_t v37 = call_at(i32(i32(driver) + 0x1C), 0x253824, driver);
    int32_t v40 = i32(v37 + 0x248);
    call(f_003A5FD0, 0x253838, frame.sp + 0x40, 0, 0x20);
    i32(frame.sp + 0x40) = call(f_00267A50, 0x253840, v40);
    i32(frame.sp + 0x44) = 0x1413;
    i32(frame.sp + 0x48) = 0x1452;
    call(f_003A5FD0, 0x253860, frame.sp + 0x60, 0, 0x20);
    i32(frame.sp + 0x60) = call(f_00267A50, 0x253868, v40);
    i32(frame.sp + 0x64) = 0x1414;
    i32(frame.sp + 0x68) = 0x1452;
    int32_t v63 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x40);
    u64(frame.sp + 8) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
    if (v63 == 0) {
        v74 = 0x3D7220;
    } else {
        v74 = 0x4A15A8;
    }
    uint64_t v77 = u64(v74 + 8);
    uint64_t v78 = u64(v74 + 0x10);
    u64(frame.sp + 0x40) = u64(v74);
    u64(frame.sp + 0x48) = v77;
    u64(frame.sp + 0x50) = v78;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
        u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x253990, frame.sp, 2, frame.sp + 0xA0);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00253790, 0)

// AnnounceNode857Say
static void decomp_002539E0(void) {
    Frame frame(0xA0);
    int32_t v37;
    int32_t driver = call(f_001BBEE8, 0x2539FC, i32(0x3D72B4));
    int32_t v13 = call_at(i32(i32(driver) + 0x1C), 0x253A10, driver);
    int32_t v16 = i32(v13 + 0x248);
    call(f_003A5FD0, 0x253A24, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = call(f_00267A50, 0x253A2C, v16);
    i32(frame.sp + 0x24) = 0x1421;
    i32(frame.sp + 0x28) = 0x1452;
    int32_t v30 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v30 == 0) {
        v37 = 0x3D7220;
    } else {
        v37 = 0x4A15A8;
    }
    uint64_t v40 = u64(v37 + 8);
    uint64_t v41 = u64(v37 + 0x10);
    u64(frame.sp + 0x20) = u64(v37);
    u64(frame.sp + 0x28) = v40;
    u64(frame.sp + 0x30) = v41;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x253B20, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(002539E0, 0)

// AnnounceNode858Say
static void decomp_00253B50(void) {
    Frame frame(0xA0);
    int32_t v37;
    int32_t driver = call(f_001BBEE8, 0x253B6C, i32(0x3D72B4));
    int32_t v13 = call_at(i32(i32(driver) + 0x1C), 0x253B80, driver);
    int32_t v16 = i32(v13 + 0x248);
    call(f_003A5FD0, 0x253B94, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = call(f_00267A50, 0x253B9C, v16);
    i32(frame.sp + 0x24) = 0x1422;
    i32(frame.sp + 0x28) = 0x1452;
    int32_t v30 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v30 == 0) {
        v37 = 0x3D7220;
    } else {
        v37 = 0x4A15A8;
    }
    uint64_t v40 = u64(v37 + 8);
    uint64_t v41 = u64(v37 + 0x10);
    u64(frame.sp + 0x20) = u64(v37);
    u64(frame.sp + 0x28) = v40;
    u64(frame.sp + 0x30) = v41;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x253C90, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00253B50, 0)

// AnnounceNode859Say
static void decomp_00253CC0(void) {
    Frame frame(0xA0);
    int32_t v37;
    int32_t driver = call(f_001BBEE8, 0x253CDC, i32(0x3D72B4));
    int32_t v13 = call_at(i32(i32(driver) + 0x1C), 0x253CF0, driver);
    int32_t v16 = i32(v13 + 0x248);
    call(f_003A5FD0, 0x253D04, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = call(f_00267A50, 0x253D0C, v16);
    i32(frame.sp + 0x24) = 0x1424;
    i32(frame.sp + 0x28) = 0x1452;
    int32_t v30 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v30 == 0) {
        v37 = 0x3D7220;
    } else {
        v37 = 0x4A15A8;
    }
    uint64_t v40 = u64(v37 + 8);
    uint64_t v41 = u64(v37 + 0x10);
    u64(frame.sp + 0x20) = u64(v37);
    u64(frame.sp + 0x28) = v40;
    u64(frame.sp + 0x30) = v41;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x253E00, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00253CC0, 0)

// AnnounceNode860Say
static void decomp_00253E30(void) {
    Frame frame(0xA0);
    int32_t v37;
    int32_t driver = call(f_001BBEE8, 0x253E4C, i32(0x3D72B4));
    int32_t v13 = call_at(i32(i32(driver) + 0x1C), 0x253E60, driver);
    int32_t v16 = i32(v13 + 0x248);
    call(f_003A5FD0, 0x253E74, frame.sp + 0x20, 0, 0x20);
    i32(frame.sp + 0x20) = call(f_00267A50, 0x253E7C, v16);
    i32(frame.sp + 0x24) = 0x1425;
    i32(frame.sp + 0x28) = 0x1452;
    int32_t v30 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x20);
    u64(frame.sp + 8) = u64(frame.sp + 0x28);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x30);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x38);
    if (v30 == 0) {
        v37 = 0x3D7220;
    } else {
        v37 = 0x4A15A8;
    }
    uint64_t v40 = u64(v37 + 8);
    uint64_t v41 = u64(v37 + 0x10);
    u64(frame.sp + 0x20) = u64(v37);
    u64(frame.sp + 0x28) = v40;
    u64(frame.sp + 0x30) = v41;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0x60) = u64(frame.sp + 0x20);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x28);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x30);
        announcer::spoke() = call(f_0023ECC0, 0x253F70, frame.sp, 1, frame.sp + 0x60);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00253E30, 0)

// AnnounceNode901Say
static void decomp_00253FA0(void) {
    Frame frame(0x190);
    int32_t v112;
    int32_t driver = call(f_001BBEE8, 0x253FEC, announcer_facts::car());
    int32_t v26 = call_at(i32(i32(driver) + 0x1C), 0x254000, driver);
    int32_t v30 = i32(v26 + 0x248);
    int32_t driver2 = call(f_001BBEE8, 0x25400C, announcer_facts::other_car());
    int32_t v38 = call_at(i32(i32(driver2) + 0x1C), 0x254020, driver2);
    int32_t v48 = i32(v38 + 0x248);
    call(f_00268490, 0x254044, 1, Num(1.0f), Num(5.0f), Num(0.75f));
    int32_t v52 = frame.sp + 0x80;
    call(f_003A5FD0, 0x254058, v52, 0, 0x20);
    int32_t v60 = call(f_00267A50, 0x254060, v30);
    i32(frame.sp + 0x88) = 0x1452;
    i32(frame.sp + 0x80) = v60;
    i32(frame.sp + 0x84) = 0x1463;
    call(f_003A5FD0, 0x25407C, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA0) = 0x1468;
    i32(frame.sp + 0xA4) = call(f_00267A30, 0x254088, v30);
    i32(frame.sp + 0xA8) = 0x1465;
    int32_t v76 = call(f_00267A30, 0x2540A0, v48);
    i32(frame.sp + 0xB4) = 0x1452;
    i32(frame.sp + 0xAC) = v76;
    i32(frame.sp + 0xB0) = 0x1464;
    call(f_003A5FD0, 0x2540C0, frame.sp + 0xC0, 0, 0x20);
    int32_t v87 = call(f_00267A30, 0x2540C8, v30);
    i32(frame.sp + 0xD0) = 0x1452;
    i32(frame.sp + 0xC0) = v87;
    i32(frame.sp + 0xC4) = 0x1467;
    i32(frame.sp + 0xC8) = 0xDE3;
    i32(frame.sp + 0xCC) = 0x1463;
    call(f_003A5FD0, 0x2540EC, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE0) = 0x1468;
    i32(frame.sp + 0xE4) = call(f_00267A30, 0x2540F8, v30);
    i32(frame.sp + 0xF4) = 0x1452;
    int32_t v102 = frame.sp;
    i32(frame.sp + 0xE8) = 0x1467;
    i32(frame.sp + 0xEC) = 0xDE3;
    i32(frame.sp + 0xF0) = 0x1463;
    for (;;) {
        uint64_t v106 = u64(v52 + 8);
        uint64_t v107 = u64(v52 + 0x10);
        uint64_t v108 = u64(v52 + 0x18);
        u64(v102) = u64(v52);
        u64(v102 + 8) = v106;
        u64(v102 + 0x10) = v107;
        u64(v102 + 0x18) = v108;
        v52 += 0x20;
        v102 += 0x20;
        if (v52 == frame.sp + 0x100) {
            if (announcer::uses_copy() == 0) {
                v112 = 0x3D7220;
            } else {
                v112 = 0x4A15A8;
            }
            uint64_t v115 = u64(v112 + 8);
            uint64_t v116 = u64(v112 + 0x10);
            u64(frame.sp + 0x80) = u64(v112);
            u64(frame.sp + 0x88) = v115;
            u64(frame.sp + 0x90) = v116;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xC0) = u64(frame.sp + 0x80);
                u64(frame.sp + 0xC8) = u64(frame.sp + 0x88);
                u64(frame.sp + 0xD0) = u64(frame.sp + 0x90);
                announcer::spoke() = call(f_0023ECC0, 0x2541EC, frame.sp, 4, frame.sp + 0xC0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00253FA0, 0)

// AnnounceNode958Say
static void decomp_00254230(void) {
    Frame frame(0xF0);
    int32_t v53;
    int32_t driver = call(f_001BBEE8, 0x254250, u8(0x4A0CE8));
    int32_t v15 = call_at(i32(i32(driver) + 0x1C), 0x254264, driver);
    int32_t v18 = i32(v15 + 0x248);
    call(f_003A5FD0, 0x254278, frame.sp + 0x40, 0, 0x20);
    i32(frame.sp + 0x40) = call(f_00267A50, 0x254280, v18);
    i32(frame.sp + 0x44) = 0x137E;
    i32(frame.sp + 0x48) = 0x1452;
    call(f_003A5FD0, 0x2542A0, frame.sp + 0x60, 0, 0x20);
    i32(frame.sp + 0x60) = call(f_00267A50, 0x2542A8, v18);
    i32(frame.sp + 0x64) = 0x137F;
    i32(frame.sp + 0x68) = 0x1452;
    int32_t v42 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x40);
    u64(frame.sp + 8) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
    if (v42 == 0) {
        v53 = 0x3D7220;
    } else {
        v53 = 0x4A15A8;
    }
    uint64_t v56 = u64(v53 + 8);
    uint64_t v57 = u64(v53 + 0x10);
    u64(frame.sp + 0x40) = u64(v53);
    u64(frame.sp + 0x48) = v56;
    u64(frame.sp + 0x50) = v57;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
        u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x2543D8, frame.sp, 2, frame.sp + 0xA0);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00254230, 0)

// AnnounceNode960Say
static void decomp_00254410(void) {
    Frame frame(0x150);
    int32_t v71;
    int32_t driver = call(f_001BBEE8, 0x25443C, u8(0x4A0CE8));
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x254450, driver);
    int32_t v21 = frame.sp + 0x80;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x254468, v21, 0, 0x20);
    i32(frame.sp + 0x84) = 0x1452;
    i32(frame.sp + 0x80) = 0x1398;
    call(f_003A5FD0, 0x254484, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA4) = 0x1452;
    i32(frame.sp + 0xA0) = 0x1399;
    call(f_003A5FD0, 0x2544A0, frame.sp + 0xC0, 0, 0x20);
    int32_t v44 = call(f_00267A30, 0x2544A8, v22);
    i32(frame.sp + 0xC8) = 0x1452;
    i32(frame.sp + 0xC0) = v44;
    i32(frame.sp + 0xC4) = 0x139A;
    call(f_003A5FD0, 0x2544C8, frame.sp + 0xE0, 0, 0x20);
    i32(frame.sp + 0xE0) = call(f_00267A30, 0x2544D0, v22);
    i32(frame.sp + 0xE4) = 0x139B;
    int32_t v60 = frame.sp;
    i32(frame.sp + 0xE8) = 0x1452;
    for (;;) {
        uint64_t v65 = u64(v21 + 8);
        uint64_t v66 = u64(v21 + 0x10);
        uint64_t v67 = u64(v21 + 0x18);
        u64(v60) = u64(v21);
        u64(v60 + 8) = v65;
        u64(v60 + 0x10) = v66;
        u64(v60 + 0x18) = v67;
        v21 += 0x20;
        v60 += 0x20;
        if (v21 == frame.sp + 0x100) {
            if (announcer::uses_copy() == 0) {
                v71 = 0x3D7220;
            } else {
                v71 = 0x4A15A8;
            }
            uint64_t v74 = u64(v71 + 8);
            uint64_t v75 = u64(v71 + 0x10);
            u64(frame.sp + 0x80) = u64(v71);
            u64(frame.sp + 0x88) = v74;
            u64(frame.sp + 0x90) = v75;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xC0) = u64(frame.sp + 0x80);
                u64(frame.sp + 0xC8) = u64(frame.sp + 0x88);
                u64(frame.sp + 0xD0) = u64(frame.sp + 0x90);
                announcer::spoke() = call(f_0023ECC0, 0x2545C0, frame.sp, 4, frame.sp + 0xC0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00254410, 0)

// AnnounceNode964Say
static void decomp_002545F8(void) {
    Frame frame(0x310);
    int32_t v132;
    int32_t driver = call(f_001BBEE8, 0x254624, u8(0x4A0CE8));
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x254638, driver);
    int32_t v21 = frame.sp + 0x160;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x254650, v21, 0, 0x20);
    i32(frame.sp + 0x164) = 0x1452;
    i32(frame.sp + 0x160) = 0x13A3;
    call(f_003A5FD0, 0x25466C, frame.sp + 0x180, 0, 0x20);
    int32_t v37 = call(f_00267A50, 0x254674, v22);
    i32(frame.sp + 0x188) = 0x1452;
    i32(frame.sp + 0x180) = v37;
    i32(frame.sp + 0x184) = 0x13A4;
    call(f_003A5FD0, 0x254694, frame.sp + 0x1A0, 0, 0x20);
    i32(frame.sp + 0x1A4) = 0x1452;
    i32(frame.sp + 0x1A0) = 0x13A5;
    call(f_003A5FD0, 0x2546B0, frame.sp + 0x1C0, 0, 0x20);
    i32(frame.sp + 0x1C4) = 0x1452;
    i32(frame.sp + 0x1C0) = 0x13A6;
    call(f_003A5FD0, 0x2546CC, frame.sp + 0x1E0, 0, 0x20);
    int32_t v62 = call(f_00267A30, 0x2546D4, v22);
    i32(frame.sp + 0x1E8) = 0x1452;
    i32(frame.sp + 0x1E0) = v62;
    i32(frame.sp + 0x1E4) = 0x13A7;
    call(f_003A5FD0, 0x2546F4, frame.sp + 0x200, 0, 0x20);
    int32_t v73 = call(f_00267A30, 0x2546FC, v22);
    i32(frame.sp + 0x208) = 0x1452;
    i32(frame.sp + 0x200) = v73;
    i32(frame.sp + 0x204) = 0x13A8;
    call(f_003A5FD0, 0x25471C, frame.sp + 0x220, 0, 0x20);
    int32_t v84 = call(f_00267A50, 0x254724, v22);
    i32(frame.sp + 0x228) = 0x1452;
    i32(frame.sp + 0x220) = v84;
    i32(frame.sp + 0x224) = 0x13A9;
    call(f_003A5FD0, 0x254744, frame.sp + 0x240, 0, 0x20);
    i32(frame.sp + 0x244) = 0x1452;
    i32(frame.sp + 0x240) = 0x13AA;
    call(f_003A5FD0, 0x254760, frame.sp + 0x260, 0, 0x20);
    int32_t v102 = call(f_00267A50, 0x254768, v22);
    i32(frame.sp + 0x268) = 0x1452;
    i32(frame.sp + 0x260) = v102;
    i32(frame.sp + 0x264) = 0x13AB;
    call(f_003A5FD0, 0x25478C, frame.sp + 0x280, 0, 0x20);
    i32(frame.sp + 0x284) = 0x1452;
    i32(frame.sp + 0x280) = 0x13A1;
    call(f_003A5FD0, 0x2547A8, frame.sp + 0x2A0, 0, 0x20);
    i32(frame.sp + 0x2A4) = 0x1452;
    i32(frame.sp + 0x2A0) = 0x13A2;
    int32_t v121 = frame.sp;
    for (;;) {
        uint64_t v126 = u64(v21 + 8);
        uint64_t v127 = u64(v21 + 0x10);
        uint64_t v128 = u64(v21 + 0x18);
        u64(v121) = u64(v21);
        u64(v121 + 8) = v126;
        u64(v121 + 0x10) = v127;
        u64(v121 + 0x18) = v128;
        v21 += 0x20;
        v121 += 0x20;
        if (v21 == frame.sp + 0x2C0) {
            if (announcer::uses_copy() == 0) {
                v132 = 0x3D7220;
            } else {
                v132 = 0x4A15A8;
            }
            uint64_t v135 = u64(v132 + 8);
            uint64_t v136 = u64(v132 + 0x10);
            u64(frame.sp + 0x160) = u64(v132);
            u64(frame.sp + 0x168) = v135;
            u64(frame.sp + 0x170) = v136;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x1A0) = u64(frame.sp + 0x160);
                u64(frame.sp + 0x1A8) = u64(frame.sp + 0x168);
                u64(frame.sp + 0x1B0) = u64(frame.sp + 0x170);
                announcer::spoke() = call(f_0023ECC0, 0x254890, frame.sp, 0xB, frame.sp + 0x1A0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(002545F8, 0)

// AnnounceNode966Say
static void decomp_002548C8(void) {
    Frame frame(0x210);
    int32_t v114;
    int32_t driver = call(f_001BBEE8, 0x2548F4, u8(0x4A0CE8));
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x254908, driver);
    int32_t v21 = frame.sp + 0xE0;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x254920, v21, 0, 0x20);
    int32_t v30 = call(f_00267A50, 0x254928, v22);
    i32(frame.sp + 0xE8) = 0x1452;
    i32(frame.sp + 0xE0) = v30;
    i32(frame.sp + 0xE4) = 0x13AC;
    call(f_003A5FD0, 0x254948, frame.sp + 0x100, 0, 0x20);
    int32_t v41 = call(f_00267A50, 0x254950, v22);
    i32(frame.sp + 0x108) = 0x1452;
    i32(frame.sp + 0x100) = v41;
    i32(frame.sp + 0x104) = 0x13AD;
    call(f_003A5FD0, 0x254970, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x120) = 0x13AE;
    int32_t v53 = call(f_00267A50, 0x254980, v22);
    i32(frame.sp + 0x12C) = 0x1452;
    i32(frame.sp + 0x124) = v53;
    i32(frame.sp + 0x128) = 0x13AF;
    call(f_003A5FD0, 0x2549A0, frame.sp + 0x140, 0, 0x20);
    int32_t v64 = call(f_00267A50, 0x2549A8, v22);
    i32(frame.sp + 0x148) = 0x1452;
    i32(frame.sp + 0x140) = v64;
    i32(frame.sp + 0x144) = 0x13B0;
    call(f_003A5FD0, 0x2549C8, frame.sp + 0x160, 0, 0x20);
    int32_t v75 = call(f_00267A50, 0x2549D0, v22);
    i32(frame.sp + 0x168) = 0x1452;
    i32(frame.sp + 0x160) = v75;
    i32(frame.sp + 0x164) = 0x13B1;
    call(f_003A5FD0, 0x2549F0, frame.sp + 0x180, 0, 0x20);
    i32(frame.sp + 0x180) = 0x13B2;
    int32_t v87 = call(f_00267A50, 0x254A00, v22);
    i32(frame.sp + 0x18C) = 0x1452;
    i32(frame.sp + 0x184) = v87;
    i32(frame.sp + 0x188) = 0x13B3;
    call(f_003A5FD0, 0x254A20, frame.sp + 0x1A0, 0, 0x20);
    i32(frame.sp + 0x1A0) = call(f_00267A50, 0x254A28, v22);
    i32(frame.sp + 0x1A4) = 0x13B4;
    int32_t v103 = frame.sp;
    i32(frame.sp + 0x1A8) = 0x1452;
    for (;;) {
        uint64_t v108 = u64(v21 + 8);
        uint64_t v109 = u64(v21 + 0x10);
        uint64_t v110 = u64(v21 + 0x18);
        u64(v103) = u64(v21);
        u64(v103 + 8) = v108;
        u64(v103 + 0x10) = v109;
        u64(v103 + 0x18) = v110;
        v21 += 0x20;
        v103 += 0x20;
        if (v21 == frame.sp + 0x1C0) {
            if (announcer::uses_copy() == 0) {
                v114 = 0x3D7220;
            } else {
                v114 = 0x4A15A8;
            }
            uint64_t v117 = u64(v114 + 8);
            uint64_t v118 = u64(v114 + 0x10);
            u64(frame.sp + 0xE0) = u64(v114);
            u64(frame.sp + 0xE8) = v117;
            u64(frame.sp + 0xF0) = v118;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x120) = u64(frame.sp + 0xE0);
                u64(frame.sp + 0x128) = u64(frame.sp + 0xE8);
                u64(frame.sp + 0x130) = u64(frame.sp + 0xF0);
                announcer::spoke() = call(f_0023ECC0, 0x254B18, frame.sp, 7, frame.sp + 0x120);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(002548C8, 0)

// AnnounceNode969Say
static void decomp_00254B50(void) {
    Frame frame(0x250);
    int32_t v108;
    int32_t driver = call(f_001BBEE8, 0x254B7C, u8(0x4A0CE8));
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x254B90, driver);
    int32_t v21 = frame.sp + 0x100;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x254BA8, v21, 0, 0x20);
    i32(frame.sp + 0x104) = 0x1452;
    i32(frame.sp + 0x100) = 0x13B6;
    call(f_003A5FD0, 0x254BC4, frame.sp + 0x120, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0x13B7;
    call(f_003A5FD0, 0x254BE0, frame.sp + 0x140, 0, 0x20);
    i32(frame.sp + 0x144) = 0x1452;
    i32(frame.sp + 0x140) = 0x13B8;
    call(f_003A5FD0, 0x254BFC, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x160) = 0x144D;
    int32_t v52 = call(f_00267A50, 0x254C0C, v22);
    i32(frame.sp + 0x16C) = 0x1452;
    i32(frame.sp + 0x164) = v52;
    i32(frame.sp + 0x168) = 0x144E;
    call(f_003A5FD0, 0x254C2C, frame.sp + 0x180, 0, 0x20);
    i32(frame.sp + 0x184) = 0x1452;
    i32(frame.sp + 0x180) = 0x13B9;
    call(f_003A5FD0, 0x254C48, frame.sp + 0x1A0, 0, 0x20);
    int32_t v70 = call(f_00267A50, 0x254C50, v22);
    i32(frame.sp + 0x1A8) = 0x1452;
    i32(frame.sp + 0x1A0) = v70;
    i32(frame.sp + 0x1A4) = 0x13BA;
    call(f_003A5FD0, 0x254C70, frame.sp + 0x1C0, 0, 0x20);
    int32_t v81 = call(f_00267A50, 0x254C78, v22);
    i32(frame.sp + 0x1C8) = 0x1452;
    i32(frame.sp + 0x1C0) = v81;
    i32(frame.sp + 0x1C4) = 0x13BB;
    call(f_003A5FD0, 0x254C98, frame.sp + 0x1E0, 0, 0x20);
    i32(frame.sp + 0x1E0) = call(f_00267A50, 0x254CA0, v22);
    i32(frame.sp + 0x1E4) = 0x13B5;
    int32_t v97 = frame.sp;
    i32(frame.sp + 0x1E8) = 0x1452;
    for (;;) {
        uint64_t v102 = u64(v21 + 8);
        uint64_t v103 = u64(v21 + 0x10);
        uint64_t v104 = u64(v21 + 0x18);
        u64(v97) = u64(v21);
        u64(v97 + 8) = v102;
        u64(v97 + 0x10) = v103;
        u64(v97 + 0x18) = v104;
        v21 += 0x20;
        v97 += 0x20;
        if (v21 == frame.sp + 0x200) {
            if (announcer::uses_copy() == 0) {
                v108 = 0x3D7220;
            } else {
                v108 = 0x4A15A8;
            }
            uint64_t v111 = u64(v108 + 8);
            uint64_t v112 = u64(v108 + 0x10);
            u64(frame.sp + 0x100) = u64(v108);
            u64(frame.sp + 0x108) = v111;
            u64(frame.sp + 0x110) = v112;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x140) = u64(frame.sp + 0x100);
                u64(frame.sp + 0x148) = u64(frame.sp + 0x108);
                u64(frame.sp + 0x150) = u64(frame.sp + 0x110);
                announcer::spoke() = call(f_0023ECC0, 0x254D90, frame.sp, 8, frame.sp + 0x140);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00254B50, 0)

// AnnounceNode971Say
static void decomp_00254DC8(void) {
    Frame frame(0xF0);
    int32_t v53;
    int32_t driver = call(f_001BBEE8, 0x254DE8, u8(0x4A0CE8));
    int32_t v15 = call_at(i32(i32(driver) + 0x1C), 0x254DFC, driver);
    int32_t v18 = i32(v15 + 0x248);
    call(f_003A5FD0, 0x254E10, frame.sp + 0x40, 0, 0x20);
    i32(frame.sp + 0x40) = call(f_00267A50, 0x254E18, v18);
    i32(frame.sp + 0x44) = 0x13C9;
    i32(frame.sp + 0x48) = 0x1452;
    call(f_003A5FD0, 0x254E38, frame.sp + 0x60, 0, 0x20);
    i32(frame.sp + 0x60) = call(f_00267A50, 0x254E40, v18);
    i32(frame.sp + 0x64) = 0x144F;
    i32(frame.sp + 0x68) = 0x1452;
    int32_t v42 = announcer::uses_copy();
    u64(frame.sp) = u64(frame.sp + 0x40);
    u64(frame.sp + 8) = u64(frame.sp + 0x48);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x50);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x58);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x60);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x68);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x70);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x78);
    if (v42 == 0) {
        v53 = 0x3D7220;
    } else {
        v53 = 0x4A15A8;
    }
    uint64_t v56 = u64(v53 + 8);
    uint64_t v57 = u64(v53 + 0x10);
    u64(frame.sp + 0x40) = u64(v53);
    u64(frame.sp + 0x48) = v56;
    u64(frame.sp + 0x50) = v57;
    if (announcer::spoke() == 0) {
        u64(frame.sp + 0xA0) = u64(frame.sp + 0x40);
        u64(frame.sp + 0xA8) = u64(frame.sp + 0x48);
        u64(frame.sp + 0xB0) = u64(frame.sp + 0x50);
        announcer::spoke() = call(f_0023ECC0, 0x254F70, frame.sp, 2, frame.sp + 0xA0);
        announcer::event() = 0;
        announcer::walks_on() = 0;
    }
    announcer::node() = -1;
    return ret(-1);
}
DECOMP_PORT(00254DC8, 0)

// AnnounceNode973Say
static void decomp_00254FA8(void) {
    Frame frame(0x110);
    int32_t v69;
    int32_t driver = call(f_001BBEE8, 0x254FD4, u8(0x4A0CE8));
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x254FE8, driver);
    int32_t v21 = frame.sp + 0x60;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x255000, v21, 0, 0x20);
    i32(frame.sp + 0x60) = 0x13CA;
    int32_t v31 = call(f_00267A30, 0x255010, v22);
    i32(frame.sp + 0x6C) = 0x1452;
    i32(frame.sp + 0x64) = v31;
    i32(frame.sp + 0x68) = 0x13CB;
    call(f_003A5FD0, 0x255030, frame.sp + 0x80, 0, 0x20);
    int32_t v42 = call(f_00267A50, 0x255038, v22);
    i32(frame.sp + 0x88) = 0x1452;
    i32(frame.sp + 0x80) = v42;
    i32(frame.sp + 0x84) = 0x13CC;
    call(f_003A5FD0, 0x255058, frame.sp + 0xA0, 0, 0x20);
    i32(frame.sp + 0xA0) = call(f_00267A50, 0x255060, v22);
    i32(frame.sp + 0xA4) = 0x1450;
    int32_t v58 = frame.sp;
    i32(frame.sp + 0xA8) = 0x1452;
    for (;;) {
        uint64_t v63 = u64(v21 + 8);
        uint64_t v64 = u64(v21 + 0x10);
        uint64_t v65 = u64(v21 + 0x18);
        u64(v58) = u64(v21);
        u64(v58 + 8) = v63;
        u64(v58 + 0x10) = v64;
        u64(v58 + 0x18) = v65;
        v21 += 0x20;
        v58 += 0x20;
        if (v21 == frame.sp + 0xC0) {
            if (announcer::uses_copy() == 0) {
                v69 = 0x3D7220;
            } else {
                v69 = 0x4A15A8;
            }
            uint64_t v72 = u64(v69 + 8);
            uint64_t v73 = u64(v69 + 0x10);
            u64(frame.sp + 0x60) = u64(v69);
            u64(frame.sp + 0x68) = v72;
            u64(frame.sp + 0x70) = v73;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0xA0) = u64(frame.sp + 0x60);
                u64(frame.sp + 0xA8) = u64(frame.sp + 0x68);
                u64(frame.sp + 0xB0) = u64(frame.sp + 0x70);
                announcer::spoke() = call(f_0023ECC0, 0x255150, frame.sp, 3, frame.sp + 0xA0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00254FA8, 0)

// AnnounceNode974Say
static void decomp_00255188(void) {
    Frame frame(0x350);
    int32_t v145;
    int32_t driver = call(f_001BBEE8, 0x2551B4, u8(0x4A0CE8));
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x2551C8, driver);
    int32_t v21 = frame.sp + 0x180;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x2551E0, v21, 0, 0x20);
    int32_t v30 = call(f_00267A30, 0x2551E8, v22);
    i32(frame.sp + 0x188) = 0x1452;
    i32(frame.sp + 0x180) = v30;
    i32(frame.sp + 0x184) = 0x13D7;
    call(f_003A5FD0, 0x255208, frame.sp + 0x1A0, 0, 0x20);
    int32_t v41 = call(f_00267A50, 0x255210, v22);
    i32(frame.sp + 0x1A8) = 0x1452;
    i32(frame.sp + 0x1A0) = v41;
    i32(frame.sp + 0x1A4) = 0x13D8;
    call(f_003A5FD0, 0x255230, frame.sp + 0x1C0, 0, 0x20);
    i32(frame.sp + 0x1C4) = 0x1452;
    i32(frame.sp + 0x1C0) = 0x13D9;
    call(f_003A5FD0, 0x25524C, frame.sp + 0x1E0, 0, 0x20);
    i32(frame.sp + 0x1E4) = 0x1452;
    i32(frame.sp + 0x1E0) = 0x13DA;
    call(f_003A5FD0, 0x255268, frame.sp + 0x200, 0, 0x20);
    i32(frame.sp + 0x204) = 0x1452;
    i32(frame.sp + 0x200) = 0x13CD;
    call(f_003A5FD0, 0x255284, frame.sp + 0x220, 0, 0x20);
    i32(frame.sp + 0x220) = 0x13CE;
    int32_t v74 = call(f_00267A50, 0x255294, v22);
    i32(frame.sp + 0x22C) = 0x1452;
    i32(frame.sp + 0x224) = v74;
    i32(frame.sp + 0x228) = 0x13CF;
    call(f_003A5FD0, 0x2552B4, frame.sp + 0x240, 0, 0x20);
    i32(frame.sp + 0x240) = 0x13D0;
    int32_t v86 = call(f_00267A50, 0x2552C4, v22);
    i32(frame.sp + 0x24C) = 0x1452;
    i32(frame.sp + 0x244) = v86;
    i32(frame.sp + 0x248) = 0x13D1;
    call(f_003A5FD0, 0x2552E4, frame.sp + 0x260, 0, 0x20);
    int32_t v97 = call(f_00267A30, 0x2552EC, v22);
    i32(frame.sp + 0x268) = 0x1452;
    i32(frame.sp + 0x260) = v97;
    i32(frame.sp + 0x264) = 0x13D2;
    call(f_003A5FD0, 0x25530C, frame.sp + 0x280, 0, 0x20);
    int32_t v108 = call(f_00267A30, 0x255314, v22);
    i32(frame.sp + 0x288) = 0x1452;
    i32(frame.sp + 0x280) = v108;
    i32(frame.sp + 0x284) = 0x13D3;
    call(f_003A5FD0, 0x255338, frame.sp + 0x2A0, 0, 0x20);
    i32(frame.sp + 0x2A4) = 0x1452;
    i32(frame.sp + 0x2A0) = 0x13D4;
    call(f_003A5FD0, 0x255354, frame.sp + 0x2C0, 0, 0x20);
    i32(frame.sp + 0x2C4) = 0x1452;
    i32(frame.sp + 0x2C0) = 0x13D5;
    call(f_003A5FD0, 0x255370, frame.sp + 0x2E0, 0, 0x20);
    i32(frame.sp + 0x2E4) = 0x1452;
    i32(frame.sp + 0x2E0) = 0x13D6;
    int32_t v134 = frame.sp;
    for (;;) {
        uint64_t v139 = u64(v21 + 8);
        uint64_t v140 = u64(v21 + 0x10);
        uint64_t v141 = u64(v21 + 0x18);
        u64(v134) = u64(v21);
        u64(v134 + 8) = v139;
        u64(v134 + 0x10) = v140;
        u64(v134 + 0x18) = v141;
        v21 += 0x20;
        v134 += 0x20;
        if (v21 == frame.sp + 0x300) {
            if (announcer::uses_copy() == 0) {
                v145 = 0x3D7220;
            } else {
                v145 = 0x4A15A8;
            }
            uint64_t v148 = u64(v145 + 8);
            uint64_t v149 = u64(v145 + 0x10);
            u64(frame.sp + 0x180) = u64(v145);
            u64(frame.sp + 0x188) = v148;
            u64(frame.sp + 0x190) = v149;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x1C0) = u64(frame.sp + 0x180);
                u64(frame.sp + 0x1C8) = u64(frame.sp + 0x188);
                u64(frame.sp + 0x1D0) = u64(frame.sp + 0x190);
                announcer::spoke() = call(f_0023ECC0, 0x255458, frame.sp, 0xC, frame.sp + 0x1C0);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00255188, 0)

// AnnounceNode979Say
static void decomp_00255490(void) {
    Frame frame(0x290);
    int32_t v118;
    int32_t driver = call(f_001BBEE8, 0x2554BC, u8(0x4A0CE8));
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x2554D0, driver);
    int32_t v21 = frame.sp + 0x120;
    int32_t v22 = i32(v18 + 0x248);
    call(f_003A5FD0, 0x2554E8, v21, 0, 0x20);
    i32(frame.sp + 0x124) = 0x1452;
    i32(frame.sp + 0x120) = 0x13DF;
    call(f_003A5FD0, 0x255504, frame.sp + 0x140, 0, 0x20);
    int32_t v37 = call(f_00267A30, 0x25550C, v22);
    i32(frame.sp + 0x148) = 0x1452;
    i32(frame.sp + 0x140) = v37;
    i32(frame.sp + 0x144) = 0x13E0;
    call(f_003A5FD0, 0x25552C, frame.sp + 0x160, 0, 0x20);
    i32(frame.sp + 0x164) = 0x1452;
    i32(frame.sp + 0x160) = 0x13E1;
    call(f_003A5FD0, 0x255548, frame.sp + 0x180, 0, 0x20);
    int32_t v55 = call(f_00267A50, 0x255550, v22);
    i32(frame.sp + 0x188) = 0x1452;
    i32(frame.sp + 0x180) = v55;
    i32(frame.sp + 0x184) = 0x13E2;
    call(f_003A5FD0, 0x255570, frame.sp + 0x1A0, 0, 0x20);
    i32(frame.sp + 0x1A4) = 0x1452;
    i32(frame.sp + 0x1A0) = 0x13E3;
    call(f_003A5FD0, 0x25558C, frame.sp + 0x1C0, 0, 0x20);
    int32_t v73 = call(f_00267A50, 0x255594, v22);
    i32(frame.sp + 0x1C8) = 0x1452;
    i32(frame.sp + 0x1C0) = v73;
    i32(frame.sp + 0x1C4) = 0x13E4;
    call(f_003A5FD0, 0x2555B4, frame.sp + 0x1E0, 0, 0x20);
    int32_t v84 = call(f_00267A30, 0x2555BC, v22);
    i32(frame.sp + 0x1E8) = 0x1452;
    i32(frame.sp + 0x1E0) = v84;
    i32(frame.sp + 0x1E4) = 0x13E5;
    call(f_003A5FD0, 0x2555DC, frame.sp + 0x200, 0, 0x20);
    i32(frame.sp + 0x204) = 0x1452;
    i32(frame.sp + 0x200) = 0x13E6;
    call(f_003A5FD0, 0x2555F8, frame.sp + 0x220, 0, 0x20);
    i32(frame.sp + 0x220) = call(f_00267A50, 0x255600, v22);
    i32(frame.sp + 0x224) = 0x13E7;
    int32_t v107 = frame.sp;
    i32(frame.sp + 0x228) = 0x1452;
    for (;;) {
        uint64_t v112 = u64(v21 + 8);
        uint64_t v113 = u64(v21 + 0x10);
        uint64_t v114 = u64(v21 + 0x18);
        u64(v107) = u64(v21);
        u64(v107 + 8) = v112;
        u64(v107 + 0x10) = v113;
        u64(v107 + 0x18) = v114;
        v21 += 0x20;
        v107 += 0x20;
        if (v21 == frame.sp + 0x240) {
            if (announcer::uses_copy() == 0) {
                v118 = 0x3D7220;
            } else {
                v118 = 0x4A15A8;
            }
            uint64_t v121 = u64(v118 + 8);
            uint64_t v122 = u64(v118 + 0x10);
            u64(frame.sp + 0x120) = u64(v118);
            u64(frame.sp + 0x128) = v121;
            u64(frame.sp + 0x130) = v122;
            if (announcer::spoke() == 0) {
                u64(frame.sp + 0x160) = u64(frame.sp + 0x120);
                u64(frame.sp + 0x168) = u64(frame.sp + 0x128);
                u64(frame.sp + 0x170) = u64(frame.sp + 0x130);
                announcer::spoke() = call(f_0023ECC0, 0x2556F0, frame.sp, 9, frame.sp + 0x160);
                announcer::event() = 0;
                announcer::walks_on() = 0;
            }
            announcer::node() = -1;
            return ret(-1);
        }
    }
}
DECOMP_PORT(00255490, 0)

// AnnounceNode1010Check
static void decomp_00255728(void) {
    Frame frame(0x30);
    int32_t v66;
    int32_t v35;
    int32_t v6;
    int32_t v11;
    int32_t v43;
    int32_t v76;
    int32_t v81;
    int32_t v19;
    int32_t v53;
    int32_t v89;
    int32_t v58;
    int32_t v30;
    int32_t v95;
    v6 = call(f_00120C50, 0x255740);
    v11 = call(f_00120CE0, 0x25574C, v6 + 1);
    if (call(f_002DE250, 0x255754) != 0) {
        v19 = call(f_00125388, 0x255764, v11);
        if (i32(v19 + 8) == 0x18882207) goto L255848;
    }
    v30 = call(f_00120C50, 0x255784);
    v35 = call(f_00120CE0, 0x255790, v30 + 1);
    if (call(f_002DE250, 0x255798) != 0) {
        v43 = call(f_00125388, 0x2557A8, v35);
        if (i32(v43 + 8) == 0x18802220) goto L255848;
    }
    v53 = call(f_00120C50, 0x2557C8);
    v58 = call(f_00120CE0, 0x2557D4, v53 + 1);
    if (call(f_002DE250, 0x2557DC) != 0) {
        v66 = call(f_00125388, 0x2557EC, v58);
        if (i32(v66 + 8) == 0x18882211) goto L255848;
    }
    v76 = call(f_00120C50, 0x25580C);
    v81 = call(f_00120CE0, 0x255818, v76 + 1);
    if (call(f_002DE250, 0x255820) != 0) {
        v89 = call(f_00125388, 0x255830, v81);
        if (i32(v89 + 8) == 0x18802221) goto L255848;
    }
    v95 = 0x3F4;
    goto L255854;
L255848:
    v95 = 0x3F3;
L255854:
    announcer::node() = v95;
    return ret(v95);
}
DECOMP_PORT(00255728, 0)

// AnnounceNode1040Check
static void decomp_00255870(void) {
    Frame frame(0x240);
    int32_t v46;
    int32_t v52;
    int32_t v9 = 1;
    int32_t driver = call(f_001BBEE8, 0x255898, announcer_facts::told_car());
    int32_t v17 = 0;
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x2558AC, driver);
    int32_t v21 = i32(v18 + 0x248);
    for (;;) {
        int32_t v27 = v17;
        if (v17 >= call(f_00120C50, 0x25593C)) {
            int32_t v32 = -1;
            if (v9 == call(f_00120DA8, 0x255950)) v32 = 0x411;
            announcer::node() = v32;
            return ret(v32);
        }
        call(f_00120D40, 0x2558C0, v27, frame.sp);
        int32_t v43 = i32(frame.sp + 0x1E0);
        if (v43 <= 0) {
            v46 = v17 + 1;
        } else {
            v46 = v17 + 1;
            if (i32(frame.sp) != v21) {
                int32_t i = 1;
                for (;;) {
                    v52 = i * 0x10;
                    if (i >= v43) break;
                    ++i;
                    if (i32(frame.sp + v52) == v21) {
                        v9 = i32(frame.sp + v52 + 4) == 1 ? v9 + 1 : v9;
                        break;
                    }
                }
            } else {
                v9 = i32(frame.sp + 4) == 1 ? v9 + 1 : v9;
            }
        }
        v17 = v46;
    }
}
DECOMP_PORT(00255870, 0)

// AnnounceNode1042Check
static void decomp_00255980(void) {
    Frame frame(0x240);
    int32_t v44;
    int32_t v50;
    int32_t v9 = 1;
    int32_t driver = call(f_001BBEE8, 0x2559A8, announcer_facts::told_car());
    int32_t v17 = 0;
    int32_t v18 = call_at(i32(i32(driver) + 0x1C), 0x2559BC, driver);
    int32_t v21 = i32(v18 + 0x248);
    for (;;) {
        int32_t v27 = v17;
        if (v17 >= call(f_00120C50, 0x255A4C)) {
            int32_t v30 = 0x2EA;
            if (v9 == 3) v30 = 0x413;
            announcer::node() = v30;
            return ret(v30);
        }
        call(f_00120D40, 0x2559D0, v27, frame.sp);
        int32_t v41 = i32(frame.sp + 0x1E0);
        if (v41 <= 0) {
            v44 = v17 + 1;
        } else {
            v44 = v17 + 1;
            if (i32(frame.sp) != v21) {
                int32_t i = 1;
                for (;;) {
                    v50 = i * 0x10;
                    if (i >= v41) break;
                    ++i;
                    if (i32(frame.sp + v50) == v21) {
                        v9 = i32(frame.sp + v50 + 4) == 1 ? v9 + 1 : v9;
                        break;
                    }
                }
            } else {
                v9 = i32(frame.sp + 4) == 1 ? v9 + 1 : v9;
            }
        }
        v17 = v44;
    }
}
DECOMP_PORT(00255980, 0)
