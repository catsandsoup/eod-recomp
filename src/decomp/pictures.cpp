// Pictures made of several pieces (.art).
// Files: ugly_x.art.
// Names it looks up (settings, widgets, parts): dynotex.
// Memory it takes, bytes: "gArt" 28, "gArtSet" 140, "gArt tracker" 8.
// State: 0x3D7448, 0x413AE8, 0x413AE0, 0x413BAA, 0x413BA8, 0x4A7E50.
// Called by: race_screens, widgets_more, eves, menu_players, race_loop, widgets, menu_champion, career_counters, menu_eves.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/menus.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_001326F8(void), f_00132C18(void);
void f_00132E60(void), f_00132E88(void), f_00132E98(void), f_00294D40(void), f_00297298(void), f_00297A00(void), f_00297B60(void);
void f_0029C578(void), f_0029C968(void), f_0029E138(void), f_00331DF0(void), f_00331E48(void), f_0034DB70(void), f_0034F4A8(void);
void f_0034F888(void), f_0034F928(void), f_00351320(void), f_003539B8(void), f_00355290(void), f_0039BB28(void), f_0039BD68(void);
void f_003A30D0(void), f_003A4D58(void), f_003A72D8(void), f_003A738C(void), f_003A778C(void), f_003A7E80(void);
}

using namespace decomp_lang;

// ArtReadInfo
static void decomp_0029C578(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (call(f_001326F8, 0x29C5AC, b) == 0) return tail(frame, f_00331DF0, 0x413A90 /* "gArt: Failed to get (%s) that holds art info. Texture may be" */, b);
    int32_t i = 0;
    int32_t v21 = call(f_00132E98, 0x29C5C0, b);
    int32_t v24 = 0;
    int32_t v27 = call(f_00132E88, 0x29C5D0, v21);
    if (v27 > 0) {
        for (;;) {
            int32_t v34 = call(f_0012E870, 0x29C5EC, 0x1C, 0x413A88 /* "gArt" */);
            int32_t v41 = call(f_00132E60, 0x29C600, v21, i, 0);
            uint64_t v45 = call_wide(f_003A4D58, 0x29C608, v41);
            f32(v34) = call_f(f_003A30D0, 0x29C610, v45);
            int32_t v55 = call(f_00132E60, 0x29C624, v21, i, 1);
            uint64_t v59 = call_wide(f_003A4D58, 0x29C62C, v55);
            f32(v34 + 4) = call_f(f_003A30D0, 0x29C634, v59);
            int32_t v69 = call(f_00132E60, 0x29C648, v21, i, 2);
            uint64_t v73 = call_wide(f_003A4D58, 0x29C650, v69);
            f32(v34 + 8) = call_f(f_003A30D0, 0x29C658, v73);
            int32_t v83 = call(f_00132E60, 0x29C66C, v21, i, 3);
            uint64_t v87 = call_wide(f_003A4D58, 0x29C674, v83);
            f32(v34 + 0xC) = call_f(f_003A30D0, 0x29C67C, v87);
            int32_t v97 = call(f_00132E60, 0x29C690, v21, i, 4);
            uint64_t v101 = call_wide(f_003A4D58, 0x29C698, v97);
            f32(v34 + 0x14) = call_f(f_003A30D0, 0x29C6A0, v101);
            int32_t v111 = call(f_00132E60, 0x29C6B4, v21, i, 5);
            uint64_t v115 = call_wide(f_003A4D58, 0x29C6BC, v111);
            f32(v34 + 0x10) = call_f(f_003A30D0, 0x29C6C4, v115);
            if (v24 != 0) {
                i32(v24 + 0x18) = v34;
            } else {
                i32(self + 0x88) = v34;
            }
            ++i;
            v24 = v34;
            if (i >= v27) break;
        }
    }
    int32_t v124 = call(f_00132C18, 0x29C728, v21);
    i32(v24 + 0x18) = 0;
    return ret(v124);
}
DECOMP_PORT(0029C578, kDiffNoResult)

// ArtBegin
static void decomp_0029C758(void) {
    if (art_list::first() == 0) return ret(0x3D0000);
    return tail(f_00331DF0, 0x413AF0 /* "gArt started twice. (tracker != NULL)" */);
}
DECOMP_PORT(0029C758, kDiffNoResult)

// ArtLoad
static void decomp_0029C778(void) {
    Frame frame(0x150);
    const int32_t self = arg(0);
    int32_t v40;
    int32_t v103;
    call(f_003A778C, 0x29C7A0, frame.sp, self);
    if (call(f_001326F8, 0x29C7A8, self) == 0) {
        call(f_00331E48, 0x29C7C0, 0x413B88 /* "gArt: %s not found" */, self);
        int32_t v28 = u8(0x413BAA);
        int32_t v29 = u16(0x413BA8);
        u64(frame.sp) = u64(0x413BA0 /* "ugly_x.art" */);
        i16(frame.sp + 8) = v29;
        i8(frame.sp + 0xA) = v28;
    }
    int32_t v31 = art_list::first();
    for (;;) {
        if (v31 == 0) break;
        if (call(f_003A72D8, 0x29C804, frame.sp, i32(v31)) == 0) {
            int32_t v39 = i32(v31);
            v40 = v39;
            if (v39 == 0) break;
            i32(v39 + 0x80) = i32(v39 + 0x80) + 1;
            return ret(v40);
        }
        v31 = i32(v31 + 4);
    }
    int32_t v47 = call(f_0012E870, 0x29C838, 0x8C, 0x413BB0 /* "gArtSet" */);
    int32_t v53 = call(f_00355290, 0x29C848, frame.sp, 0);
    i32(v47 + 0x84) = v53;
    if (v53 == -1) call(f_00331DF0, 0x29C864, 0x413BB8 /* "gArt: Null texture from %s" */, frame.sp);
    i32(v47 + 0x88) = 0;
    i32(v47 + 0x80) = 1;
    call(f_003A778C, 0x29C87C, v47, frame.sp);
    call(f_003A778C, 0x29C88C, frame.sp + 0x80, frame.sp);
    int32_t v78 = call(f_003A7E80, 0x29C89C, frame.sp + 0x80, 0x413BD8 /* ".art" */);
    if (v78 == 0) {
        call(f_00331DF0, 0x29C8B8, 0x413BE0 /* "gArt: Couldn't find the '.art' part of %s" */, frame.sp + 0x80);
    } else {
        i8(v78) = 0;
    }
    call(f_003A738C, 0x29C8C8, frame.sp + 0x80, 0x413C10 /* ".tab" */);
    call(f_0029C578, 0x29C8D4, v47, frame.sp + 0x80);
    int32_t v98 = art_list::first();
    if (v47 != 0) {
        int32_t v99 = v98;
        if (v98 != 0) {
            int32_t v106 = i32(v99 + 4);
            if (v106 != 0) {
                for (;;) {
                    v99 = v106;
                    int32_t v108 = i32(v99 + 4);
                    v106 = v108;
                    if (v108 == 0) break;
                }
            }
            v103 = call(f_0012E870, 0x29C938, 8, 0x413A48 /* "gArt tracker" */);
            i32(v99 + 4) = v103;
        } else {
            v103 = call(f_0012E870, 0x29C8F4, 8, 0x413A48 /* "gArt tracker" */);
            art_list::first() = v103;
        }
        i32(v103 + 4) = 0;
        i32(v103) = v47;
    }
    v40 = v47;
    return ret(v40);
}
DECOMP_PORT(0029C778, 0)

// ArtFree
static void decomp_0029C968(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v8;
    int32_t v10;
    int32_t v12;
    int32_t v20;
    int32_t v23;
    int32_t v25;
    v8 = i32(self + 0x80);
    i32(self + 0x80) = v8 - 1;
    if (v8 - 1 > 0) return ret(v8 - 1);
    v10 = i32(self + 0x88);
    if (v10 != 0) {
        v12 = v10;
        for (;;) {
            v10 = i32(v10 + 0x18);
            call(f_0012DC30, 0x29C9A8, v12);
            v12 = v10;
            if (v10 == 0) break;
        }
    }
    call(f_00351320, 0x29C9B8, i32(self + 0x84));
    v20 = art_list::first();
    if (i32(v20) == self) {
        v25 = i32(v20 + 4);
    } else {
        for (;;) {
            v23 = v20;
            v20 = i32(v20 + 4);
            if (i32(v20) == self) {
                v25 = i32(v20 + 4);
                if (v23 == 0) break;
                i32(v23 + 4) = v25;
                goto L29C9F8;
            }
        }
    }
    art_list::first() = v25;
L29C9F8:
    i32(v20 + 4) = 0;
    i32(v20) = 0;
    call(f_0012DC30, 0x29CA08, v20);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0029C968, 0)

// ArtDraw
static void decomp_0029CA40(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v16;
    int32_t v3;
    int32_t v4;
    int32_t v5;
    int32_t v7;
    int32_t v12;
    int32_t v14;
    if (b != 0) {
        v4 = i32(self + 0x88);
        v5 = 0;
        if (v4 != 0 && b >= 0) {
            v7 = (b + 1) & 3;
            if (b + 1 > 0) {
                if (v7 == 0) goto L29CAC0;
                if (v7 >= 2) {
                    if (v7 >= 3) {
                        if (b == 0) {
                            v3 = v4;
                            goto L29CB20;
                        }
                        v4 = i32(v4 + 0x18);
                        v5 = 1;
                        if (v4 == 0) goto L29CB1C;
                    }
                    v3 = v4;
                    if (v5 == b) goto L29CB20;
                    v4 = i32(v4 + 0x18);
                    ++v5;
                    if (v4 == 0) goto L29CB1C;
                }
            }
            v3 = v4;
            if (v5 == b) goto L29CB20;
            v4 = i32(v4 + 0x18);
            ++v5;
L29CB0C:
            for (;;) {
                if (v4 != 0 && b >= v5) break;
                goto L29CB1C;
            }
L29CAC0:
            v3 = v4;
            if (v5 == b) goto L29CB20;
            v4 = i32(v4 + 0x18);
            v12 = v5 + 1;
            if (v4 != 0) {
                v3 = v4;
                if (v12 == b) goto L29CB20;
                v4 = i32(v4 + 0x18);
                v14 = v5 + 2;
                if (v4 != 0) {
                    v3 = v4;
                    if (v14 == b) goto L29CB20;
                    v4 = i32(v4 + 0x18);
                    v16 = v5 + 3;
                    if (v4 != 0) {
                        v3 = v4;
                        if (v16 == b) goto L29CB20;
                        v4 = i32(v4 + 0x18);
                        v5 += 4;
                        goto L29CB0C;
                    }
                }
            }
        }
L29CB1C:
        v3 = v4;
    } else {
        v3 = i32(self + 0x88);
    }
L29CB20:
    if (v3 != 0) return tail(f_0029E138, self, b, -1, x0, x1, x2, Num(f32(v3 + 0x14)), Num(f32(v3 + 0x10)));
    return tail(f_00331E48, 0x413C18 /* "gArt: Picture #%d not found in gArtSet %s" */, b, self, self, x0, x1, x2);
}
DECOMP_PORT(0029CA40, 0)

// ArtDrawSized
static void decomp_0029CB50(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    const Num x6 = arg_f(6);
    const Num x7 = arg_f(7);
    int32_t v27;
    int32_t v28;
    int32_t v29;
    int32_t v31;
    int32_t v160;
    int32_t v36;
    int32_t v38;
    int32_t v40;
    int32_t v49;
    Num r53;
    Num r54;
    Num r55;
    Num r56;
    Num r64;
    Num r66;
    int32_t v75;
    Num r77;
    Num r78;
    Num r79;
    Num r80;
    int32_t v81;
    int32_t v90;
    if (b != 0) {
        v28 = i32(self + 0x88);
        v29 = 0;
        if (v28 != 0 && b >= 0) {
            v31 = (b + 1) & 3;
            if (b + 1 > 0) {
                if (v31 == 0) goto L29CC18;
                if (v31 >= 2) {
                    if (v31 >= 3) {
                        if (b == 0) {
                            v27 = v28;
                            goto L29CC78;
                        }
                        v28 = i32(v28 + 0x18);
                        v29 = 1;
                        if (v28 == 0) goto L29CC74;
                    }
                    v27 = v28;
                    if (v29 == b) goto L29CC78;
                    v28 = i32(v28 + 0x18);
                    ++v29;
                    if (v28 == 0) goto L29CC74;
                }
            }
            v27 = v28;
            if (v29 == b) goto L29CC78;
            v28 = i32(v28 + 0x18);
            ++v29;
L29CC64:
            for (;;) {
                if (v28 != 0 && b >= v29) break;
                goto L29CC74;
            }
L29CC18:
            v27 = v28;
            if (v29 == b) goto L29CC78;
            v28 = i32(v28 + 0x18);
            v36 = v29 + 1;
            if (v28 != 0) {
                v27 = v28;
                if (v36 == b) goto L29CC78;
                v28 = i32(v28 + 0x18);
                v38 = v29 + 2;
                if (v28 != 0) {
                    v27 = v28;
                    if (v38 == b) goto L29CC78;
                    v28 = i32(v28 + 0x18);
                    v40 = v29 + 3;
                    if (v28 != 0) {
                        v27 = v28;
                        if (v40 == b) goto L29CC78;
                        v28 = i32(v28 + 0x18);
                        v29 += 4;
                        goto L29CC64;
                    }
                }
            }
        }
L29CC74:
        v27 = v28;
    } else {
        v27 = i32(self + 0x88);
    }
L29CC78:
    if (v27 != 0) {
        r53 = x0 + x2;
        r54 = f32(v27);
        r55 = f32(v27 + 4);
        r56 = x1 - x3;
        r64 = f32(v27 + 0xC) - r55;
        r66 = f32(v27 + 8) - r54;
        v75 = i32(self + 0x84);
        r77 = r54 + r66 * max(0.0f, min(x6, 1.0f));
        r78 = r55 + r64 * max(0.0f, min(x7, 1.0f));
        r79 = r54 + r66 * max(0.0f, min(x4, 1.0f));
        r80 = r55 + r64 * max(0.0f, min(x5, 1.0f));
        v81 = call(f_00294D40, 0x29CD0C);
        call(f_0034F928, 0x29CD18, v75, v81);
        v90 = call(f_00297A00, 0x29CD20, c);
        call(f_00297B60, 0x29CD48, frame.sp + 0x80, v90, (int32_t)0xFF000000u, x0, x1, Num(0.0f), r79, r80);
        u64(frame.sp) = u64(frame.sp + 0x80);
        u64(frame.sp + 8) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x10) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x18) = u64(frame.sp + 0x98);
        call(f_00297B60, 0x29CDAC, frame.sp + 0x80, v90, (int32_t)0xFF000000u, r53, x1, Num(0.0f), r77, r80);
        u64(frame.sp + 0x20) = u64(frame.sp + 0x80);
        u64(frame.sp + 0x28) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x30) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x38) = u64(frame.sp + 0x98);
        call(f_00297B60, 0x29CE10, frame.sp + 0x80, v90, (int32_t)0xFF000000u, x0, r56, Num(0.0f), r79, r78);
        u64(frame.sp + 0x40) = u64(frame.sp + 0x80);
        u64(frame.sp + 0x48) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x50) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x58) = u64(frame.sp + 0x98);
        call(f_00297B60, 0x29CE74, frame.sp + 0x80, v90, (int32_t)0xFF000000u, r53, r56, Num(0.0f), r77, r78);
        u64(frame.sp + 0x60) = u64(frame.sp + 0x80);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x78) = u64(frame.sp + 0x98);
        v160 = i32(0x413AE8);
        u64(frame.sp + 0x80) = u64(0x413AE0);
        i32(frame.sp + 0x88) = v160;
        call(f_0034DB70, 0x29CEF0, frame.sp, kKeep, frame.sp + 0x80, 6);
        v49 = call(f_0034F888, 0x29CEF8);
    } else {
        v49 = call(f_00331E48, 0x29CC90, 0x413C18 /* "gArt: Picture #%d not found in gArtSet %s" */, b, self, self, x0, x1, x2, x3, x4, x5, x6, x7);
    }
    return ret(v49);
}
DECOMP_PORT(0029CB50, 0)

// ArtDrawTiled
static void decomp_0029CF30(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v25;
    int32_t v27;
    int32_t v155;
    int32_t v32;
    int32_t v160;
    int32_t v34;
    int32_t v36;
    Num r44;
    Num r46;
    Num r47;
    Num r52;
    Num r53;
    int32_t v54;
    int32_t v55;
    int32_t v56;
    int32_t v58;
    int32_t v63;
    int32_t v65;
    int32_t v67;
    Num r69;
    Num r70;
    Num r71;
    int32_t v72;
    Num r73;
    Num r74;
    Num r75;
    int32_t v76;
    int32_t v85;
    if (b != 0) {
        v22 = i32(self + 0x88);
        v24 = 0;
        v25 = v22;
        if (v22 != 0 && b >= 0) {
            v27 = (b + 1) & 3;
            if (b + 1 > 0) {
                if (v27 == 0) goto L29CFF8;
                if (v27 >= 2) {
                    if (v27 >= 3) {
                        if (b == 0) {
                            v23 = v25;
                            goto L29D058;
                        }
                        v25 = i32(v22 + 0x18);
                        v24 = 1;
                        if (v25 == 0) goto L29D054;
                    }
                    v23 = v25;
                    if (v24 == b) goto L29D058;
                    v25 = i32(v25 + 0x18);
                    ++v24;
                    if (v25 == 0) goto L29D054;
                }
            }
            v23 = v25;
            if (v24 == b) goto L29D058;
            v25 = i32(v25 + 0x18);
            ++v24;
L29D044:
            for (;;) {
                if (v25 != 0 && b >= v24) break;
                goto L29D054;
            }
L29CFF8:
            v23 = v25;
            if (v24 == b) goto L29D058;
            v25 = i32(v25 + 0x18);
            v32 = v24 + 1;
            if (v25 != 0) {
                v23 = v25;
                if (v32 == b) goto L29D058;
                v25 = i32(v25 + 0x18);
                v34 = v24 + 2;
                if (v25 != 0) {
                    v23 = v25;
                    if (v34 == b) goto L29D058;
                    v25 = i32(v25 + 0x18);
                    v36 = v24 + 3;
                    if (v25 != 0) {
                        v23 = v25;
                        if (v36 == b) goto L29D058;
                        v25 = i32(v25 + 0x18);
                        v24 += 4;
                        goto L29D044;
                    }
                }
            }
        }
L29D054:
        v23 = v25;
    } else {
        v22 = i32(self + 0x88);
        v23 = v22;
    }
L29D058:
    if (v23 != 0) {
        r44 = f32(v23 + 0x10);
        r46 = to_float(d) * x2;
        r47 = f32(v23 + 0x14);
        r52 = x1 - r46 * f32(v23 + 4);
        r53 = x0 + r46 * f32(v23);
        if (b != 0) {
            v55 = v22;
            v56 = 0;
            if (v55 != 0 && b >= 0) {
                v58 = (b + 1) & 3;
                if (b + 1 > 0) {
                    if (v58 == 0) goto L29D118;
                    if (v58 >= 2) {
                        if (v58 >= 3) {
                            if (b == 0) {
                                v54 = v55;
                                goto L29D178;
                            }
                            v55 = i32(v55 + 0x18);
                            v56 = 1;
                            if (v55 == 0) goto L29D174;
                        }
                        v54 = v55;
                        if (v56 == b) goto L29D178;
                        v55 = i32(v55 + 0x18);
                        ++v56;
                        if (v55 == 0) goto L29D174;
                    }
                }
                v54 = v55;
                if (v56 == b) goto L29D178;
                v55 = i32(v55 + 0x18);
                ++v56;
L29D164:
                for (;;) {
                    if (v55 != 0 && b >= v56) break;
                    goto L29D174;
                }
L29D118:
                v54 = v55;
                if (v56 == b) goto L29D178;
                v55 = i32(v55 + 0x18);
                v63 = v56 + 1;
                if (v55 != 0) {
                    v54 = v55;
                    if (v63 == b) goto L29D178;
                    v55 = i32(v55 + 0x18);
                    v65 = v56 + 2;
                    if (v55 != 0) {
                        v54 = v55;
                        if (v65 == b) goto L29D178;
                        v55 = i32(v55 + 0x18);
                        v67 = v56 + 3;
                        if (v55 != 0) {
                            v54 = v55;
                            if (v67 == b) goto L29D178;
                            v55 = i32(v55 + 0x18);
                            v56 += 4;
                            goto L29D164;
                        }
                    }
                }
            }
L29D174:
            v54 = v55;
        } else {
            v54 = v22;
        }
L29D178:
        if (v54 != 0) {
            r69 = r53 + r47 * x2;
            r70 = f32(v54 + 0xC);
            r71 = r52 - r44 * x2;
            v72 = i32(self + 0x84);
            r73 = f32(v54);
            r74 = f32(v54 + 4);
            r75 = f32(v54 + 8);
            v76 = call(f_00294D40, 0x29D1B4);
            call(f_0034F928, 0x29D1C0, v72, v76);
            v85 = call(f_00297A00, 0x29D1C8, c);
            call(f_00297B60, 0x29D1F0, frame.sp + 0x80, v85, (int32_t)0xFF000000u, r53, r52, Num(0.0f), r73, r74);
            u64(frame.sp) = u64(frame.sp + 0x80);
            u64(frame.sp + 8) = u64(frame.sp + 0x88);
            u64(frame.sp + 0x10) = u64(frame.sp + 0x90);
            u64(frame.sp + 0x18) = u64(frame.sp + 0x98);
            call(f_00297B60, 0x29D254, frame.sp + 0x80, v85, (int32_t)0xFF000000u, r69, r52, Num(0.0f), r75, r74);
            u64(frame.sp + 0x20) = u64(frame.sp + 0x80);
            u64(frame.sp + 0x28) = u64(frame.sp + 0x88);
            u64(frame.sp + 0x30) = u64(frame.sp + 0x90);
            u64(frame.sp + 0x38) = u64(frame.sp + 0x98);
            call(f_00297B60, 0x29D2B8, frame.sp + 0x80, v85, (int32_t)0xFF000000u, r53, r71, Num(0.0f), r73, r70);
            u64(frame.sp + 0x40) = u64(frame.sp + 0x80);
            u64(frame.sp + 0x48) = u64(frame.sp + 0x88);
            u64(frame.sp + 0x50) = u64(frame.sp + 0x90);
            u64(frame.sp + 0x58) = u64(frame.sp + 0x98);
            call(f_00297B60, 0x29D31C, frame.sp + 0x80, v85, (int32_t)0xFF000000u, r69, r71, Num(0.0f), r75, r70);
            u64(frame.sp + 0x60) = u64(frame.sp + 0x80);
            u64(frame.sp + 0x68) = u64(frame.sp + 0x88);
            u64(frame.sp + 0x70) = u64(frame.sp + 0x90);
            u64(frame.sp + 0x78) = u64(frame.sp + 0x98);
            v155 = i32(0x413AE8);
            u64(frame.sp + 0x80) = u64(0x413AE0);
            i32(frame.sp + 0x88) = v155;
            call(f_0034DB70, 0x29D398, frame.sp, kKeep, frame.sp + 0x80, 6);
            v160 = call(f_0034F888, 0x29D3A0);
            return ret(v160);
        }
    }
    v160 = call(f_00331E48, 0x29D190, 0x413C18 /* "gArt: Picture #%d not found in gArtSet %s" */, b, self, d, v22, self, x0, x1, x2);
    return ret(v160);
}
DECOMP_PORT(0029CF30, 0)

// ArtDrawTurned
static void decomp_0029D3D8(void) {
    Frame frame(0x180);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    Num r28;
    Num r33;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v41;
    int32_t v43;
    int32_t v44;
    int32_t i;
    Num r54;
    Num r56;
    Num r59;
    Num r62;
    int32_t v100;
    int32_t v103;
    f32(frame.sp + 0x24) = x0;
    f32(frame.sp + 0x28) = x1;
    f32(frame.sp + 0x2C) = x2;
    r28 = call_f(f_0039BB28, 0x29D434, x3);
    r33 = call_f(f_0039BD68, 0x29D440, x3);
    f32(frame.sp + 0x10) = r28;
    f32(frame.sp + 0x20) = 1.0f;
    f32(frame.sp) = r28;
    f32(frame.sp + 0xC) = -r33;
    f32(frame.sp + 4) = r33;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0x14) = 0;
    i32(frame.sp + 0x18) = 0;
    i32(frame.sp + 0x1C) = 0;
    if (b != 0) {
        v44 = i32(self + 0x88);
        i = 0;
        if (v44 != 0) {
            v38 = frame.sp + 0x30;
            if (b >= 0) {
                v39 = frame.sp + 0x50;
                v40 = frame.sp + 0x70;
                v41 = frame.sp + 0x90;
                v43 = frame.sp + 0xB0;
                for (;;) {
                    if (i == b) {
                        v37 = v44;
                        goto L29D504;
                    }
                    v44 = i32(v44 + 0x18);
                    ++i;
                    if (v44 == 0) goto L29D500;
                    if (b < i) {
                        v37 = v44;
                        goto L29D504;
                    }
                }
            }
        }
        v38 = frame.sp + 0x30;
        v39 = frame.sp + 0x50;
        v40 = frame.sp + 0x70;
        v41 = frame.sp + 0x90;
        v43 = frame.sp + 0xB0;
L29D500:
        v37 = v44;
    } else {
        v37 = i32(self + 0x88);
        v38 = frame.sp + 0x30;
        v39 = frame.sp + 0x50;
        v40 = frame.sp + 0x70;
        v41 = frame.sp + 0x90;
        v43 = frame.sp + 0xB0;
    }
L29D504:
    r54 = f32(v37 + 0x14) * 0.5f;
    r56 = f32(v37 + 0x10) * 0.5f;
    r59 = -r54;
    r62 = -r56;
    call(f_00297298, 0x29D54C, v38, -1, r59, r56, Num(0.0f), Num(f32(v37)), Num(f32(v37 + 4)));
    call(f_00297298, 0x29D570, v39, -1, r54, r56, Num(0.0f), Num(f32(v37 + 8)), Num(f32(v37 + 4)));
    call(f_00297298, 0x29D594, v40, -1, r59, r62, Num(0.0f), Num(f32(v37)), Num(f32(v37 + 0xC)));
    call(f_00297298, 0x29D5B8, v41, -1, r54, r62, Num(0.0f), Num(f32(v37 + 8)), Num(f32(v37 + 0xC)));
    v100 = i32(self + 0x84);
    v103 = i32(0x413AE8);
    u64(frame.sp + 0xB0) = u64(0x413AE0);
    i32(frame.sp + 0xB8) = v103;
    call(f_0034F928, 0x29D5E8, v100, frame.sp);
    call(f_0034DB70, 0x29D5FC, v38, kKeep, v43, 6);
    return ret(call(f_0034F888, 0x29D604));
}
DECOMP_PORT(0029D3D8, 0)

// ArtPrintStats
static void decomp_0029D648(void) {
    return tail(f_00331E48, 0x413CD8 /* "gArt: Stats unavailable on non-windows platform" */);
}
DECOMP_PORT(0029D648, 0)

// ArtSequenceDestroy
static void decomp_0029D658(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13;
    int32_t v23;
    int32_t v27;
    i32(self + 0x14) = 0x413D80;
    int32_t i = 0;
    if (i32(self + 8) <= 0) {
        v13 = b & 1;
        v23 = i32(self);
    } else {
        v13 = b & 1;
        int32_t v14 = i32(self);
        for (;;) {
            int32_t v15 = i * 8;
            ++i;
            call(f_00351320, 0x29D6A4, i32(v15 + v14));
            if (i >= i32(self + 8)) {
                v23 = i32(self);
                break;
            }
            v14 = i32(self);
        }
    }
    if (v23 == 0) {
        v27 = i32(self + 0x10);
    } else {
        call(f_0012DC38, 0x29D6D4, v23);
        v27 = i32(self + 0x10);
    }
    int32_t v28 = -2;
    i32(self + 4) = 0;
    i32(self + 8) = 0;
    if (v27 != -2) v28 = call(f_00351320, 0x29D6F0, v27);
    if (v13 == 0) return ret(v28);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(0029D658, 0)

// ArtSequenceTextureOf
static void decomp_0029D728(void) {
    Frame frame(0x140);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t v30;
    int32_t i = 0;
    int32_t v25 = i32(self + 0x10);
    int32_t v26 = i32(self + 8);
    for (;;) {
        int32_t v28 = i * 8;
        if (i >= v26) break;
        v30 = i32(self) + v28;
        ++i;
        if (i32(v30 + 4) == b) {
            call(f_003539B8, 0x29D7A8, i32(v30));
            v25 = i32(v30);
            break;
        }
    }
    int32_t v37 = -2;
    if (v25 != -2) {
        Num r42 = to_float(c);
        Num r44 = to_float(d);
        Num r47 = call_f(f_0034F4A8, 0x29D7E0, Num(-10.0f));
        int32_t v53 = call(f_00294D40, 0x29D800);
        call(f_0034F928, 0x29D80C, v25, v53);
        Num r61 = r42 + to_float(e);
        Num r63 = r44 - to_float(f);
        int32_t v65 = call(f_00297A00, 0x29D820, -1);
        call(f_00297B60, 0x29D848, frame.sp + 0x80, v65, (int32_t)0xFF000000u, r42, r44, Num(0.0f), Num(0.0f), Num(0.0f));
        u64(frame.sp) = u64(frame.sp + 0x80);
        u64(frame.sp + 8) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x10) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x18) = u64(frame.sp + 0x98);
        call(f_00297B60, 0x29D8B0, frame.sp + 0x80, v65, (int32_t)0xFF000000u, r61, r44, Num(0.0f), Num(1.0f), Num(0.0f));
        u64(frame.sp + 0x20) = u64(frame.sp + 0x80);
        u64(frame.sp + 0x28) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x30) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x38) = u64(frame.sp + 0x98);
        call(f_00297B60, 0x29D918, frame.sp + 0x80, v65, (int32_t)0xFF000000u, r42, r63, Num(0.0f), Num(0.0f), Num(1.0f));
        u64(frame.sp + 0x40) = u64(frame.sp + 0x80);
        u64(frame.sp + 0x48) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x50) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x58) = u64(frame.sp + 0x98);
        call(f_00297B60, 0x29D980, frame.sp + 0x80, v65, (int32_t)0xFF000000u, r61, r63, Num(0.0f), Num(1.0f), Num(1.0f));
        u64(frame.sp + 0x60) = u64(frame.sp + 0x80);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x78) = u64(frame.sp + 0x98);
        int32_t v138 = i32(0x413AE8);
        u64(frame.sp + 0x80) = u64(0x413AE0);
        i32(frame.sp + 0x88) = v138;
        call(f_0034DB70, 0x29D9FC, frame.sp, kKeep, frame.sp + 0x80, 6);
        call(f_0034F888, 0x29DA04);
        v37 = call(f_0034F4A8, 0x29DA0C, r47);
    }
    return ret(v37);
}
DECOMP_PORT(0029D728, 0)

// PicturesStaticInit
static void decomp_0029DA48(void) {
    Frame frame(0x10);
    call(f_00119290, 0x29DA5C, 0x4A7E58);
    i32(0x4A7E50) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(0029DA48, 0)

// ArtSequenceNeedAll
static void decomp_0029DA78(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v35;
    int32_t v22;
    int32_t v24;
    int32_t v10;
    int32_t v31;
    int32_t v13;
    int32_t v15;
    v10 = i32(self + 8);
    if (v10 > 0) {
        v13 = v10;
        v15 = (0 - v13) & 3;
        if (v15 == 0) {
            v22 = v13 - 4;
L29DAE4:
            for (;;) {
                if (v22 != 0) break;
                goto L29DAFC;
            }
        } else {
            if (v15 < 3) v13 = (1 >= v15 ? v13 - 1 : v13) - 1;
            v22 = v13 - 1;
            if (v22 == 0) goto L29DAFC;
        }
        v22 -= 4;
        goto L29DAE4;
    }
L29DAFC:
    v24 = call(f_001326F8, 0x29DB04, c);
    if (v24 != 0) {
        v24 = call(f_00355290, 0x29DB14, c, 0);
        v31 = i32(self + 8);
        v35 = i32(self) + v31 * 8;
        i32(self + 8) = v31 + 1;
        i32(v35) = v24;
        i32(v35 + 4) = b;
    }
    return ret(v24);
}
DECOMP_PORT(0029DA78, kDiffNoResult)

// DynoTexSetEmpty
static void decomp_0029DB50(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_001326F8, 0x29DB70, b);
    if (v10 != 0) {
        v10 = call(f_00355290, 0x29DB80, b, 0);
        i32(self + 0x10) = v10;
    }
    return ret(v10);
}
DECOMP_PORT(0029DB50, 0)

// DynoTexInit
static void decomp_0029DB98(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    i32(self + 0x14) = 0x413D80;
    i32(self + 0xC) = c;
    i32(self + 4) = b;
    i32(self) = call(f_0012E7D0, 0x29DBD0, b * 8, 0x413D08 /* "dynotex" */);
    i32(self + 8) = 0;
    i32(self + 0x10) = -2;
    return ret(self);
}
DECOMP_PORT(0029DB98, 0)

// ArtTexture
static void decomp_0029DBF8(void) {
    const int32_t self = arg(0);
    if (self == 0) return ret(-1);
    return ret(i32(self + 0x84));
}
DECOMP_PORT(0029DBF8, 0)

// ArtPictureCount
static void decomp_0029DC10(void) {
    const int32_t self = arg(0);
    if (self == 0) return ret(0);
    int32_t v2 = i32(self + 0x88);
    int32_t i = 0;
    if (v2 != 0) {
        for (;;) {
            v2 = i32(v2 + 0x18);
            ++i;
            if (v2 == 0) break;
        }
    }
    return ret(i);
}
DECOMP_PORT(0029DC10, 0)

// ArtPictureHeight
static void decomp_0029DC50(void) {
    Frame frame(0x10);
    int32_t v9 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r7;
    int32_t v10;
    int32_t v11;
    int32_t v13;
    int32_t v18;
    int32_t v20;
    int32_t v22;
    if (self != 0) {
        if (b != 0) {
            v10 = i32(self + 0x88);
            v11 = 0;
            if (v10 != 0 && b >= 0) {
                v13 = (b + 1) & 3;
                if (b + 1 > 0) {
                    if (v13 == 0) goto L29DCF0;
                    if (v13 >= 2) {
                        if (v13 >= 3) {
                            if (b == 0) {
                                v9 = v10;
                                goto L29DD50;
                            }
                            v10 = i32(v10 + 0x18);
                            v11 = 1;
                            if (v10 == 0) goto L29DD4C;
                        }
                        v9 = v10;
                        if (v11 == b) goto L29DD50;
                        v10 = i32(v10 + 0x18);
                        ++v11;
                        if (v10 == 0) goto L29DD4C;
                    }
                }
                v9 = v10;
                if (v11 == b) goto L29DD50;
                v10 = i32(v10 + 0x18);
                ++v11;
L29DD3C:
                for (;;) {
                    if (v10 != 0 && b >= v11) break;
                    goto L29DD4C;
                }
L29DCF0:
                v9 = v10;
                if (v11 == b) goto L29DD50;
                v10 = i32(v10 + 0x18);
                v18 = v11 + 1;
                if (v10 != 0) {
                    v9 = v10;
                    if (v18 == b) goto L29DD50;
                    v10 = i32(v10 + 0x18);
                    v20 = v11 + 2;
                    if (v10 != 0) {
                        v9 = v10;
                        if (v20 == b) goto L29DD50;
                        v10 = i32(v10 + 0x18);
                        v22 = v11 + 3;
                        if (v10 != 0) {
                            v9 = v10;
                            if (v22 == b) goto L29DD50;
                            v10 = i32(v10 + 0x18);
                            v11 += 4;
                            goto L29DD3C;
                        }
                    }
                }
            }
L29DD4C:
            v9 = v10;
        } else {
            v9 = i32(self + 0x88);
        }
L29DD50:
        if (v9 != 0) {
            r7 = f32(v9 + 0x10);
        } else {
            v9 = call(f_00331E48, 0x29DD68, 0x413C90 /* "gArt: height requested on art that's not part of this set(%s" */, self, b, self);
            r7 = 0.0f;
        }
    } else {
        r7 = 0.0f;
    }
    return ret_f(r7, v9);
}
DECOMP_PORT(0029DC50, kDiffFloatRet | kDiffNoResult)

// ArtPictureWidth
static void decomp_0029DD80(void) {
    Frame frame(0x10);
    int32_t v9 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r7;
    int32_t v10;
    int32_t v11;
    int32_t v13;
    int32_t v18;
    int32_t v20;
    int32_t v22;
    if (self != 0) {
        if (b != 0) {
            v10 = i32(self + 0x88);
            v11 = 0;
            if (v10 != 0 && b >= 0) {
                v13 = (b + 1) & 3;
                if (b + 1 > 0) {
                    if (v13 == 0) goto L29DE20;
                    if (v13 >= 2) {
                        if (v13 >= 3) {
                            if (b == 0) {
                                v9 = v10;
                                goto L29DE80;
                            }
                            v10 = i32(v10 + 0x18);
                            v11 = 1;
                            if (v10 == 0) goto L29DE7C;
                        }
                        v9 = v10;
                        if (v11 == b) goto L29DE80;
                        v10 = i32(v10 + 0x18);
                        ++v11;
                        if (v10 == 0) goto L29DE7C;
                    }
                }
                v9 = v10;
                if (v11 == b) goto L29DE80;
                v10 = i32(v10 + 0x18);
                ++v11;
L29DE6C:
                for (;;) {
                    if (v10 != 0 && b >= v11) break;
                    goto L29DE7C;
                }
L29DE20:
                v9 = v10;
                if (v11 == b) goto L29DE80;
                v10 = i32(v10 + 0x18);
                v18 = v11 + 1;
                if (v10 != 0) {
                    v9 = v10;
                    if (v18 == b) goto L29DE80;
                    v10 = i32(v10 + 0x18);
                    v20 = v11 + 2;
                    if (v10 != 0) {
                        v9 = v10;
                        if (v20 == b) goto L29DE80;
                        v10 = i32(v10 + 0x18);
                        v22 = v11 + 3;
                        if (v10 != 0) {
                            v9 = v10;
                            if (v22 == b) goto L29DE80;
                            v10 = i32(v10 + 0x18);
                            v11 += 4;
                            goto L29DE6C;
                        }
                    }
                }
            }
L29DE7C:
            v9 = v10;
        } else {
            v9 = i32(self + 0x88);
        }
L29DE80:
        if (v9 != 0) {
            r7 = f32(v9 + 0x14);
        } else {
            v9 = call(f_00331E48, 0x29DE98, 0x413C48 /* "gArt: width requested on art that's not part of this set(%s," */, self, b, self);
            r7 = 0.0f;
        }
    } else {
        r7 = 0.0f;
    }
    return ret_f(r7, v9);
}
DECOMP_PORT(0029DD80, kDiffFloatRet | kDiffNoResult)

// ArtDrawPart
static void decomp_0029DEB0(void) {
    Frame frame(0x110);
    const int32_t self = arg(0);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    const Num x6 = arg_f(6);
    const Num x7 = arg_f(7);
    Num r29 = x0 + x3;
    Num r30 = f32(frame.sp + 0x110);
    Num r31 = x1 - x4;
    int32_t v33 = i32(self + 0x84);
    int32_t v34 = call(f_00294D40, 0x29DF14);
    call(f_0034F928, 0x29DF20, v33, v34);
    int32_t v44 = call(f_00297A00, 0x29DF2C, -1);
    call(f_00297B60, 0x29DF54, frame.sp + 0x80, v44, (int32_t)0xFF000000u, x0, x1, x2, x5, x6);
    u64(frame.sp) = u64(frame.sp + 0x80);
    u64(frame.sp + 8) = u64(frame.sp + 0x88);
    u64(frame.sp + 0x10) = u64(frame.sp + 0x90);
    u64(frame.sp + 0x18) = u64(frame.sp + 0x98);
    call(f_00297B60, 0x29DFB8, frame.sp + 0x80, v44, (int32_t)0xFF000000u, r29, x1, x2, x7, x6);
    u64(frame.sp + 0x20) = u64(frame.sp + 0x80);
    u64(frame.sp + 0x28) = u64(frame.sp + 0x88);
    u64(frame.sp + 0x30) = u64(frame.sp + 0x90);
    u64(frame.sp + 0x38) = u64(frame.sp + 0x98);
    call(f_00297B60, 0x29E01C, frame.sp + 0x80, v44, (int32_t)0xFF000000u, x0, r31, x2, x5, r30);
    u64(frame.sp + 0x40) = u64(frame.sp + 0x80);
    u64(frame.sp + 0x48) = u64(frame.sp + 0x88);
    u64(frame.sp + 0x50) = u64(frame.sp + 0x90);
    u64(frame.sp + 0x58) = u64(frame.sp + 0x98);
    call(f_00297B60, 0x29E080, frame.sp + 0x80, v44, (int32_t)0xFF000000u, r29, r31, x2, x7, r30);
    u64(frame.sp + 0x60) = u64(frame.sp + 0x80);
    u64(frame.sp + 0x68) = u64(frame.sp + 0x88);
    u64(frame.sp + 0x70) = u64(frame.sp + 0x90);
    u64(frame.sp + 0x78) = u64(frame.sp + 0x98);
    int32_t v114 = i32(0x413AE8);
    u64(frame.sp + 0x80) = u64(0x413AE0);
    i32(frame.sp + 0x88) = v114;
    call(f_0034DB70, 0x29E0FC, frame.sp, kKeep, frame.sp + 0x80, 6);
    return ret(call(f_0034F888, 0x29E104));
}
DECOMP_PORT(0029DEB0, 0)

// ArtDrawInBox
static void decomp_0029E138(void) {
    Frame frame(0x120);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    int32_t v137;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v33;
    int32_t v38;
    int32_t v40;
    int32_t v42;
    int32_t v47;
    Num r51;
    Num r52;
    Num r53;
    int32_t v54;
    Num r55;
    Num r56;
    Num r57;
    int32_t v58;
    int32_t v67;
    if (b != 0) {
        v30 = i32(self + 0x88);
        v31 = 0;
        if (v30 != 0 && b >= 0) {
            v33 = (b + 1) & 3;
            if (b + 1 > 0) {
                if (v33 == 0) goto L29E208;
                if (v33 >= 2) {
                    if (v33 >= 3) {
                        if (b == 0) {
                            v29 = v30;
                            goto L29E268;
                        }
                        v30 = i32(v30 + 0x18);
                        v31 = 1;
                        if (v30 == 0) goto L29E264;
                    }
                    v29 = v30;
                    if (v31 == b) goto L29E268;
                    v30 = i32(v30 + 0x18);
                    ++v31;
                    if (v30 == 0) goto L29E264;
                }
            }
            v29 = v30;
            if (v31 == b) goto L29E268;
            v30 = i32(v30 + 0x18);
            ++v31;
L29E254:
            for (;;) {
                if (v30 != 0 && b >= v31) break;
                goto L29E264;
            }
L29E208:
            v29 = v30;
            if (v31 == b) goto L29E268;
            v30 = i32(v30 + 0x18);
            v38 = v31 + 1;
            if (v30 != 0) {
                v29 = v30;
                if (v38 == b) goto L29E268;
                v30 = i32(v30 + 0x18);
                v40 = v31 + 2;
                if (v30 != 0) {
                    v29 = v30;
                    if (v40 == b) goto L29E268;
                    v30 = i32(v30 + 0x18);
                    v42 = v31 + 3;
                    if (v30 != 0) {
                        v29 = v30;
                        if (v42 == b) goto L29E268;
                        v30 = i32(v30 + 0x18);
                        v31 += 4;
                        goto L29E254;
                    }
                }
            }
        }
L29E264:
        v29 = v30;
    } else {
        v29 = i32(self + 0x88);
    }
L29E268:
    if (v29 != 0) {
        r51 = x0 + x3;
        r52 = f32(v29 + 0xC);
        r53 = x1 - x4;
        v54 = i32(self + 0x84);
        r55 = f32(v29);
        r56 = f32(v29 + 4);
        r57 = f32(v29 + 8);
        v58 = call(f_00294D40, 0x29E2A4);
        call(f_0034F928, 0x29E2B0, v54, v58);
        v67 = call(f_00297A00, 0x29E2B8, c);
        call(f_00297B60, 0x29E2E0, frame.sp + 0x80, v67, (int32_t)0xFF000000u, x0, x1, x2, r55, r56);
        u64(frame.sp) = u64(frame.sp + 0x80);
        u64(frame.sp + 8) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x10) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x18) = u64(frame.sp + 0x98);
        call(f_00297B60, 0x29E344, frame.sp + 0x80, v67, (int32_t)0xFF000000u, r51, x1, x2, r57, r56);
        u64(frame.sp + 0x20) = u64(frame.sp + 0x80);
        u64(frame.sp + 0x28) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x30) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x38) = u64(frame.sp + 0x98);
        call(f_00297B60, 0x29E3A8, frame.sp + 0x80, v67, (int32_t)0xFF000000u, x0, r53, x2, r55, r52);
        u64(frame.sp + 0x40) = u64(frame.sp + 0x80);
        u64(frame.sp + 0x48) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x50) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x58) = u64(frame.sp + 0x98);
        call(f_00297B60, 0x29E40C, frame.sp + 0x80, v67, (int32_t)0xFF000000u, r51, r53, x2, r57, r52);
        u64(frame.sp + 0x60) = u64(frame.sp + 0x80);
        u64(frame.sp + 0x68) = u64(frame.sp + 0x88);
        u64(frame.sp + 0x70) = u64(frame.sp + 0x90);
        u64(frame.sp + 0x78) = u64(frame.sp + 0x98);
        v137 = i32(0x413AE8);
        u64(frame.sp + 0x80) = u64(0x413AE0);
        i32(frame.sp + 0x88) = v137;
        call(f_0034DB70, 0x29E488, frame.sp, kKeep, frame.sp + 0x80, 6);
        v47 = call(f_0034F888, 0x29E490);
    } else {
        v47 = call(f_00331E48, 0x29E280, 0x413C18 /* "gArt: Picture #%d not found in gArtSet %s" */, b, self, self, x0, x1, x2, x3, x4);
    }
    return ret(v47);
}
DECOMP_PORT(0029E138, 0)

// ArtEnd
static void decomp_0029E4C8(void) {
    Frame frame(0x30);
    int32_t v5 = art_list::first();
    if (v5 != 0) {
        call(f_00331E48, 0x29E4F0, 0x413B18 /* "gArt: Doing some cleanup that you should've done yourself:" */);
        v5 = art_list::first();
        if (v5 != 0) {
            v5 = art_list::first();
            for (;;) {
                call(f_00331E48, 0x29E510, 0x413B58, i32(v5));
                call(f_0029C968, 0x29E51C, i32(art_list::first()));
                v5 = art_list::first();
                if (v5 == 0) break;
            }
        }
    }
    return ret(v5);
}
DECOMP_PORT(0029E4C8, kDiffNoResult)

// ArtSequenceFirst
static void decomp_0029E540(void) {
    const int32_t self = arg(0);
    if (i32(self + 8) == 0) return ret(-1);
    return ret(i32(i32(self) + 4));
}
DECOMP_PORT(0029E540, 0)
