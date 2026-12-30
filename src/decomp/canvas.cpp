// Canvases: pictures in memory that are drawn on, copied, blended, scaled and saved.
// The paint shop and all pictures made while the game runs use it. A canvas is: format, width, height, bytes per row, pixels.
// Limits: the zoom and blend loops know 16-bit and 32-bit pixels and 8-bit with a palette; other pairs print "unsupported" and draw nothing.
// Memory it takes, bytes: "gxPalette" 1024, "canvas" 36.
// State: 0x3DD630, 0x3DD5B0, 0x3DD5C0, 0x3DD5D0, 0x3DD5C8, 0x3DD5D8, 0x3DD5E0, 0x3DD5E8, 0x3DD5F0, 0x3DD5F8.
// Called by: paint_shop, widgets, ui_lists_more, graphics_setup, widgets_events, ui_windows, widgets_scroll, fonts, widgets_more.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/canvas.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012E7D0(void), f_0012E870(void), f_00132548(void), f_00132638(void), f_002096C0(void);
void f_0032EF80(void), f_00330268(void), f_00330790(void), f_00331DF0(void), f_00331E48(void), f_00335D00(void), f_00335D08(void);
void f_0033EDA8(void), f_0033EE80(void), f_0033F418(void), f_0033F428(void), f_0033F640(void), f_0033F878(void), f_0033F8B8(void);
void f_0033FA80(void), f_0033FB28(void), f_0033FED0(void), f_00340D80(void), f_00340EF0(void), f_00341088(void), f_00341258(void);
void f_00341458(void), f_003415F0(void), f_00341DD0(void), f_00341FB0(void), f_003422E0(void), f_00342778(void), f_00343B20(void);
void f_00343D70(void), f_00344410(void), f_00344420(void), f_00344738(void), f_00344748(void), f_00344A60(void), f_00344D88(void);
void f_00345028(void), f_003452B8(void), f_003455B0(void), f_003458E0(void), f_00345BE0(void), f_003473E8(void), f_00347608(void);
void f_00348130(void), f_003483C0(void), f_00348890(void), f_00348908(void), f_00348980(void), f_003489F8(void), f_00348A70(void);
void f_00348B20(void), f_003594E8(void), f_0035C880(void), f_003A3BC8(void), f_003A5FD0(void), f_003A78A0(void);
}

using namespace decomp_lang;

// gxClear
static void decomp_0033F260(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v9 = canvas::flags(canvas::target()) & 4;
    if (v9 != 0) return ret(v9);
    call(f_00335D08, 0x33F2A0);
    int32_t v20 = canvas::format(canvas::target());
    if ((uint32_t)(v20 - 5) < (uint32_t)2) {
        int32_t v31 = (int8_t)v20;
        if (v31 != 5) {
            call(f_00331DF0, 0x33F2F4, 0x427E00 /* "gxClear: bad format %d" */, v31);
        } else {
            call(f_0033F878, 0x33F2E4, self);
        }
    } else {
        call(f_0033F640, 0x33F2C4, self);
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(0033F260, kDiffNoResult)

// gxClear32
static void decomp_0033F330(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00335D08, 0x33F358);
    int32_t v16 = canvas::format(canvas::target());
    if ((uint32_t)(v16 - 5) < (uint32_t)2) {
        int32_t v43 = (int8_t)v16;
        if (v43 != 5) {
            call(f_00331DF0, 0x33F3F4, 0x427E18 /* "gxClear32: bad format %d" */, v43);
        } else {
            call(f_0033F8B8, 0x33F3E4, self);
        }
    } else {
        int32_t v22 = (int32_t)((uint32_t)self >> 8) & 0xFF;
        uint64_t v23 = ((uint64_t)(int64_t)(self & 0xFF) >> 3);
        uint64_t v26 = ((uint64_t)(int64_t)self >> 0x13) & 0x1F;
        call(f_0033F640, 0x33F3C0, v26 | (uint64_t)((int64_t)v23 << 0x1B) | ((uint64_t)((int64_t)v26 << 0x10) | (uint64_t)((int64_t)v23 << 0xA)) | ((uint64_t)((int64_t)((uint64_t)(int64_t)v22 >> 3) << 5) | (uint64_t)((int64_t)((uint64_t)(int64_t)v22 >> 2) << 0x15)));
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(0033F330, 0)

// ClearNoAlpha16Missing
static void decomp_0033F418(void) {
    return tail(f_00331DF0, 0x427E38 /* "clear_noalpha_16 not implemented" */);
}
DECOMP_PORT(0033F418, 0)

// CanvasClear16
static void decomp_0033F428(void) {
    const int32_t self = arg(0);
    int32_t v64;
    int32_t v3;
    int32_t v69;
    int32_t v74;
    int32_t v14;
    uint64_t v19;
    int32_t v20;
    int32_t v22;
    int32_t v23;
    int32_t v27;
    int32_t v28;
    int32_t v29;
    int32_t v35;
    int32_t v36;
    int32_t v38;
    uint64_t v41;
    int32_t v42;
    int32_t v45;
    int32_t v48;
    int32_t v53;
    int32_t v60;
    int32_t v61;
    int32_t v62;
    v3 = canvas::target();
    v14 = i32(v3 + 0x1C);
    v19 = (((uint64_t)(int64_t)self >> 0xD) & 0xF8) | (((((uint64_t)(int64_t)self >> 0x13) & 0xFC) * 0x100) | (int32_t)(((uint64_t)(int64_t)self >> 0x18) & 0xF8) << 0x10);
    v20 = i32(v3 + 8);
    v22 = i32(v3 + 0xC);
    if (v14 > 0) {
        v23 = i32(v3 + 0x20);
        if (0 < v23) {
            v27 = i32(v3 + 0x18);
            v28 = i32(v3 + 0x14);
            v29 = v14 < v20 ? v14 : v20;
            v35 = v28 < 1 ? 0 : v28;
            v36 = 0 >= v27 ? 0 : v27;
            v38 = v23 < v22 ? v23 : v22;
            if (v35 < v29) {
                v41 = canvas::target();
                if (v36 >= v38) return ret(v41);
                v42 = v29 - v35;
                v45 = i32(v41 + 0x10);
                v48 = v38 - v36;
                v53 = v45 - v42 * 4;
                v60 = i32(v41 + 4) + (v45 * v36 + v35 * 4);
                for (;;) {
                    v61 = v42;
                    v62 = v48 - 1;
                    v64 = (0 - v61) & 3;
                    if (v61 > 0) {
                        if (v64 == 0) {
                            v74 = i32(v60);
                            goto L33F59C;
                        }
                        if (v64 < 3) {
                            v69 = i32(v60);
                            if (v64 < 2) {
                                --v61;
                                i32(v60) = (v69 & (int32_t)0xFF000000u) | v19;
                                v60 += 4;
                                v69 = i32(v60);
                            }
                            --v61;
                            i32(v60) = (v69 & (int32_t)0xFF000000u) | v19;
                            v60 += 4;
                        }
                    }
                    --v61;
                    v41 = (i32(v60) & (int32_t)0xFF000000u) | v19;
                    i32(v60) = v41;
                    v60 += 4;
                    if (v61 <= 0) goto L33F5E4;
L33F598:
                    for (;;) {
                        v74 = i32(v60);
                        break;
                    }
L33F59C:
                    v61 -= 4;
                    v41 = (i32(v60 + 0xC) & (int32_t)0xFF000000u) | v19;
                    i32(v60) = (v74 & (int32_t)0xFF000000u) | v19;
                    i32(v60 + 4) = (i32(v60 + 4) & (int32_t)0xFF000000u) | v19;
                    i32(v60 + 8) = (i32(v60 + 8) & (int32_t)0xFF000000u) | v19;
                    i32(v60 + 0xC) = v41;
                    v60 += 0x10;
                    if (v61 > 0) goto L33F598;
L33F5E4:
                    v48 = v62;
                    v60 += ((-1 < v53 ? v53 : v53 + 3) >> 2) * 4;
                    if (v48 <= 0) return ret(v41);
                }
            }
        }
    }
    v41 = canvas::target();
    return ret(v41);
}
DECOMP_PORT(0033F428, 0)

// gxClearNoAlpha
static void decomp_0033F5F8(void) {
    const int32_t self = arg(0);
    int32_t v2 = canvas::format(canvas::target());
    if ((uint32_t)(v2 - 5) >= (uint32_t)2) return tail(f_0033F418);
    int32_t v11 = (int8_t)v2;
    if (v11 != 5) return tail(f_00331DF0, 0x427E60 /* "gxClearNoAlpha: bad format %d" */, v11);
    return tail(f_0033F428, self);
}
DECOMP_PORT(0033F5F8, 0)

// CanvasClear8
static void decomp_0033F640(void) {
    const int32_t self = arg(0);
    int32_t v67;
    int32_t v68;
    int32_t v69;
    uint64_t v7;
    int32_t v8;
    uint64_t v9;
    int32_t v72;
    int32_t v74;
    int32_t v75;
    int32_t v13;
    int32_t v14;
    int32_t v15;
    int32_t v17;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v29;
    int32_t v30;
    int32_t v32;
    int32_t v35;
    int32_t v36;
    int32_t v39;
    int32_t v40;
    int32_t v46;
    int32_t v51;
    int32_t v58;
    uint64_t v59;
    int32_t v61;
    if (i8(canvas::target()) != 3) {
        v7 = ((uint64_t)(int64_t)self >> 0x10) & 0xFFFF;
    } else {
        v7 = self & 0xFFFF;
    }
    v8 = canvas::target();
    v9 = v7 & 0xFFFF;
    v13 = i32(v8 + 8);
    v14 = i32(v8 + 0x1C);
    v15 = i32(v8 + 0xC);
    if (v14 > 0) {
        v17 = i32(v8 + 0x20);
        if (0 < v17) {
            v21 = i32(v8 + 0x18);
            v22 = i32(v8 + 0x14);
            v23 = v14 < v13 ? v14 : v13;
            v29 = v22 < 1 ? 0 : v22;
            v30 = 0 >= v21 ? 0 : v21;
            v32 = v17 < v15 ? v17 : v15;
            if (v29 < v23) {
                v35 = canvas::target();
                if (v30 >= v32) return ret(v35);
                v36 = v23 - v29;
                v39 = i32(v35 + 0x10);
                v40 = v32 - v30;
                v46 = v39 - v36 * 2;
                v51 = i32(v35 + 4) + (v39 * v30 + v29 * 2);
                if ((v36 & 1) == 0 && (v51 & 3) == 0) {
                    v58 = (v36 + (int32_t)((uint32_t)v36 >> 0x1F)) >> 1;
                    v59 = (int32_t)v9 << 0x10 | v9;
                    v61 = v39 - v58 * 4;
                    for (;;) {
                        v67 = v58;
                        --v40;
                        v68 = 0 - v67;
                        v69 = v68 & 3;
                        if (v67 > 0) {
                            if (v69 == 0) {
                                i32(v51) = v59;
                                goto L33F84C;
                            }
                            v68 = v69 < 2;
                            if (v69 < 3) {
                                i32(v51) = v59;
                                if (v68 != 0) {
                                    --v67;
                                    v51 += 4;
                                    i32(v51) = v59;
                                }
                                --v67;
                                v51 += 4;
                            }
                        }
                        i32(v51) = v59;
                        --v67;
                        v51 += 4;
                        if (v67 <= 0) goto L33F868;
L33F848:
                        for (;;) {
                            i32(v51) = v59;
                            break;
                        }
L33F84C:
                        v67 -= 4;
                        i32(v51 + 4) = v59;
                        i32(v51 + 8) = v59;
                        i32(v51 + 0xC) = v59;
                        v51 += 0x10;
                        if (v67 > 0) goto L33F848;
L33F868:
                        v51 += ((-1 < v61 ? v61 : v61 + 3) >> 2) * 4;
                        if (v40 <= 0) return ret(v68);
                    }
                } else {
                    v72 = v51;
                    for (;;) {
                        v35 = 0 - v36;
                        --v40;
                        v74 = v35 & 3;
                        v75 = v36;
                        if (v36 > 0) {
                            if (v74 == 0) {
                                i16(v72) = v9;
                                goto L33F794;
                            }
                            v35 = v74 < 2;
                            if (v74 < 3) {
                                i16(v72) = v9;
                                if (v35 != 0) {
                                    v75 = v36 - 1;
                                    v72 += 2;
                                    i16(v72) = v9;
                                }
                                --v75;
                                v72 += 2;
                            }
                        }
                        i16(v72) = v9;
                        --v75;
                        v72 += 2;
                        if (v75 <= 0) goto L33F7B0;
L33F790:
                        for (;;) {
                            i16(v72) = v9;
                            break;
                        }
L33F794:
                        v75 -= 4;
                        i16(v72 + 2) = v9;
                        i16(v72 + 4) = v9;
                        i16(v72 + 6) = v9;
                        v72 += 8;
                        if (v75 > 0) goto L33F790;
L33F7B0:
                        v72 += ((v46 + (int32_t)((uint32_t)v46 >> 0x1F)) >> 1) * 2;
                        if (v40 <= 0) return ret(v35);
                    }
                }
            }
        }
    }
    v35 = canvas::target();
    return ret(v35);
}
DECOMP_PORT(0033F640, kDiffNoResult)

// CanvasClearColour
static void decomp_0033F878(void) {
    const int32_t self = arg(0);
    return tail(f_0033F8B8, (((uint64_t)(int64_t)self >> 0xD) & 0xF8) | (int32_t)0xFF000000u | (((((uint64_t)(int64_t)self >> 0x13) & 0xFC) * 0x100) | (int32_t)(((uint64_t)(int64_t)self >> 0x18) & 0xF8) << 0x10));
}
DECOMP_PORT(0033F878, kDiffNoResult)

// CanvasClear32
static void decomp_0033F8B8(void) {
    const int32_t self = arg(0);
    int32_t v3;
    int32_t v7;
    int32_t v8;
    int32_t v9;
    int32_t v11;
    int32_t v15;
    int32_t v16;
    int32_t v17;
    int32_t v23;
    int32_t v24;
    int32_t v26;
    int32_t v29;
    int32_t v30;
    int32_t v33;
    int32_t v36;
    int32_t v40;
    int32_t v47;
    int32_t v48;
    int32_t v49;
    int32_t v50;
    v3 = canvas::target();
    v7 = i32(v3 + 8);
    v8 = i32(v3 + 0x1C);
    v9 = i32(v3 + 0xC);
    if (v8 > 0) {
        v11 = i32(v3 + 0x20);
        if (0 < v11) {
            v15 = i32(v3 + 0x18);
            v16 = i32(v3 + 0x14);
            v17 = v8 < v7 ? v8 : v7;
            v23 = v16 < 1 ? 0 : v16;
            v24 = 0 >= v15 ? 0 : v15;
            v26 = v11 < v9 ? v11 : v9;
            if (v23 < v17) {
                v29 = canvas::target();
                if (v24 >= v26) return ret(v29);
                v30 = v17 - v23;
                v33 = i32(v29 + 0x10);
                v36 = v26 - v24;
                v40 = v33 - v30 * 4;
                v47 = i32(v29 + 4) + (v33 * v24 + v23 * 4);
                for (;;) {
                    v48 = v30;
                    v49 = v36 - 1;
                    v29 = 0 - v48;
                    v50 = v29 & 3;
                    if (v48 > 0) {
                        if (v50 == 0) {
                            i32(v47) = self;
                            goto L33F9DC;
                        }
                        v29 = v50 < 2;
                        if (v50 < 3) {
                            i32(v47) = self;
                            if (v29 != 0) {
                                --v48;
                                v47 += 4;
                                i32(v47) = self;
                            }
                            --v48;
                            v47 += 4;
                        }
                    }
                    i32(v47) = self;
                    --v48;
                    v47 += 4;
                    if (v48 <= 0) goto L33F9F8;
L33F9D8:
                    for (;;) {
                        i32(v47) = self;
                        break;
                    }
L33F9DC:
                    v48 -= 4;
                    i32(v47 + 4) = self;
                    i32(v47 + 8) = self;
                    i32(v47 + 0xC) = self;
                    v47 += 0x10;
                    if (v48 > 0) goto L33F9D8;
L33F9F8:
                    v36 = v49;
                    v47 += ((-1 < v40 ? v40 : v40 + 3) >> 2) * 4;
                    if (v36 <= 0) return ret(v29);
                }
            }
        }
    }
    v29 = canvas::target();
    return ret(v29);
}
DECOMP_PORT(0033F8B8, 0)

// gxPoint32
static void decomp_0033FA10(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v4 = canvas::format(canvas::target());
    if ((uint32_t)(v4 - 5) >= (uint32_t)2) return tail(f_003489F8, self, b, (int32_t)((uint32_t)(c & 0xF8) >> 3) | (((int32_t)((uint32_t)c >> 8) & 0xF800) | ((int32_t)((uint32_t)c >> 5) & 0x7E0)));
    int32_t v23 = (int8_t)v4;
    if (v23 != 5) return tail(f_00331DF0, 0x427E98 /* "gxPoint32: bad format %d" */, v23, c, c, b);
    return tail(f_00348980, self, b, c);
}
DECOMP_PORT(0033FA10, 0)

// CanvasPoint
static void decomp_0033FA80(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00335D08, 0x33FAB0);
    int32_t v19 = canvas::format(canvas::target());
    if ((uint32_t)(v19 - 5) < (uint32_t)2) {
        if ((int8_t)v19 == 5) call(f_00348890, 0x33FB00, self, b);
    } else {
        call(f_00348908, 0x33FAD8, self, b);
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(0033FA80, kDiffNoResult)

// CanvasGetPoint
static void decomp_0033FB28(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = canvas::target();
    int32_t v8 = 0;
    if (self >= canvas::clip_left(v3)) {
        if (b >= canvas::clip_top(v3) && self < canvas::clip_right(v3)) v8 = b < canvas::clip_bottom(v3);
        if (v8 != 0) {
            int32_t v15 = canvas::target();
            int32_t v23 = canvas::points(v15) + (canvas::row_bytes(v15) * b + self * 4);
            int32_t v25 = u8(v23 + 1);
            uint64_t v27 = ((uint64_t)(int64_t)u8(v23) >> 3);
            uint64_t v30 = ((uint64_t)(int64_t)u8(v23 + 2) >> 3);
            return ret(v30 | (uint64_t)((int64_t)v27 << 0x1B) | ((uint64_t)((int64_t)v30 << 0x10) | (uint64_t)((int64_t)v27 << 0xA)) | ((uint64_t)((int64_t)((uint64_t)(int64_t)v25 >> 3) << 5) | (uint64_t)((int64_t)((uint64_t)(int64_t)v25 >> 2) << 0x15)));
        }
    }
    return ret(colours::black());
}
DECOMP_PORT(0033FB28, 0)

// CanvasPointBlend
static void decomp_0033FBE8(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    uint64_t v48;
    call(f_00335D08, 0x33FC14);
    int32_t v17 = canvas::target();
    int32_t v18 = canvas::format(v17);
    if ((uint32_t)(v18 - 5) < (uint32_t)2) {
        if ((int8_t)v18 != 5) {
            v48 = colours::black();
        } else {
            v48 = call(f_0033FB28, 0x33FCD4, self, b);
        }
    } else {
        int32_t v26 = 0;
        if (self >= canvas::clip_left(v17)) {
            if (b >= canvas::clip_top(v17) && self < canvas::clip_right(v17)) v26 = b < canvas::clip_bottom(v17);
            int32_t v33 = canvas::target();
            if (v26 != 0) {
                int32_t v44 = u16(canvas::points(v33) + (canvas::row_bytes(v33) * b + self * 2));
                v48 = ((uint64_t)(int64_t)(uint64_t)((int64_t)(v44 | (v44 << 0x10)) << 0x20) >> 0x20);
                return ret(v48);
            }
        }
        v48 = colours::black();
    }
    return ret(v48);
}
DECOMP_PORT(0033FBE8, 0)

// CanvasPointAdd
static void decomp_0033FCF8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v74;
    int32_t v14;
    int32_t v81;
    int32_t v20;
    int32_t v21;
    int32_t v90;
    int32_t v29;
    int32_t v36;
    int32_t v47;
    uint64_t v51;
    v14 = (int32_t)0xFF000000u;
    call(f_00335D08, 0x33FD30);
    v20 = canvas::target();
    v21 = u8(v20);
    if ((uint32_t)(v21 - 5) < (uint32_t)2) {
        if ((int8_t)v21 == 5) {
            v74 = 0;
            if (self >= i32(v20 + 0x14)) {
                if (b >= i32(v20 + 0x18) && self < i32(v20 + 0x1C)) v74 = b < i32(v20 + 0x20);
                v81 = canvas::target();
                if (v74 != 0) {
                    v90 = i32(v81 + 4) + (i32(v81 + 0x10) * b + self * 4);
                    v14 = u8(v90) | (int32_t)0xFF000000u | ((u8(v90 + 1) * 0x100) | (u8(v90 + 2) << 0x10));
                }
            }
        }
    } else {
        v29 = 0;
        if (self >= i32(v20 + 0x14)) {
            if (b >= i32(v20 + 0x18) && self < i32(v20 + 0x1C)) v29 = b < i32(v20 + 0x20);
            v36 = canvas::target();
            if (v29 != 0) {
                v47 = u16(i32(v36 + 4) + (i32(v36 + 0x10) * b + self * 2));
                v51 = ((uint64_t)(int64_t)(uint64_t)((int64_t)(v47 | (v47 << 0x10)) << 0x20) >> 0x20);
                goto L33FDD0;
            }
        }
        v51 = colours::black();
L33FDD0:
        v14 = ((v51 & 0x1F) * 8) | (int32_t)0xFF000000u | (((((uint64_t)(int64_t)(v51 & 0x3E0) >> 2) & 0xFF) * 0x100) | (int32_t)(((uint64_t)(int64_t)(v51 & 0x7C00) >> 7) & 0xFF) << 0x10);
    }
    call(f_00335D00, 0x33FEAC);
    return ret(v14);
}
DECOMP_PORT(0033FCF8, 0)

// CanvasRect
static void decomp_0033FED0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_00335D08, 0x33FF18);
    int32_t v28 = canvas::format(canvas::target());
    int32_t v33 = v28 << 0x18;
    if ((uint32_t)(v28 - 5) < (uint32_t)2) {
        if (v33 >> 0x18 == 5) call(f_00340EF0, 0x33FFA8, self, b, c, d, e);
    } else if (v33 >> 0x18 == 1) {
        call(f_00341088, 0x33FF78, self, b, c, d, e);
    } else {
        call(f_00340D80, 0x33FF5C, self, b, c, d, e);
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(0033FED0, 0)

// CanvasTriangle
static void decomp_0033FFD8(void) {
    Frame frame(0x2090);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    int32_t v257;
    int32_t v261;
    int32_t v270;
    Num r274;
    Num r276;
    int32_t v277;
    int32_t v280;
    int32_t v282;
    int32_t v32;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t v288;
    int32_t v289;
    int32_t v292;
    int32_t v294;
    int32_t v43;
    int32_t v305;
    int32_t v308;
    Num r53;
    int32_t v54;
    int32_t v56;
    int32_t v58;
    int32_t v314;
    int32_t v61;
    int32_t v62;
    int32_t v318;
    int32_t v67;
    int32_t v325;
    int32_t v326;
    int32_t v327;
    int32_t v331;
    int32_t v80;
    Num r81;
    int32_t v337;
    Num r83;
    int32_t v84;
    int32_t v340;
    int32_t v87;
    int32_t v88;
    int32_t v343;
    int32_t v344;
    int32_t v346;
    int32_t v92;
    int32_t v95;
    int32_t v96;
    int32_t v353;
    int32_t v107;
    int32_t v110;
    int32_t v116;
    int32_t v120;
    int32_t v130;
    Num r136;
    Num r138;
    int32_t v139;
    int32_t v143;
    int32_t v144;
    int32_t v149;
    int32_t v152;
    int32_t v153;
    int32_t v164;
    int32_t v167;
    int32_t v173;
    int32_t v177;
    int32_t v183;
    int32_t v188;
    Num r195;
    int32_t v196;
    int32_t v199;
    int32_t v201;
    int32_t v208;
    int32_t v221;
    Num r222;
    Num r224;
    int32_t v225;
    int32_t v228;
    int32_t v229;
    int32_t v233;
    int32_t v236;
    int32_t v237;
    int32_t v248;
    int32_t v251;
    call(f_00335D08, 0x340030);
    v32 = c - self;
    v33 = f - b;
    v34 = e - self;
    v35 = d - b;
    if (v32 * v33 >= v34 * v35) {
        if (d == b) {
            v61 = b < f;
            v62 = f < b;
        } else {
            v188 = d < b;
            if (v188 == 0) {
                r195 = to_float(self);
                v196 = b < d;
            } else {
                r195 = to_float(c);
                v196 = b < d;
            }
            v199 = v196;
            v201 = v188 == 0 ? b : d;
            v61 = d < f;
            if (v201 >= (v199 == 0 ? b : d)) {
                v62 = f < d;
            } else {
                v62 = f < d;
                for (;;) {
                    if (v201 >= 0) {
                        v208 = v201 * 4;
                        if (v201 < canvas::height(canvas::target())) {
                            f32(v208 + (v188 != 0 ? frame.sp : frame.sp + 0x1000)) = bits(to_int(r195));
                            r195 += to_float(self - c) / to_float(b - d);
                        }
                    }
                    ++v201;
                    if (v201 >= (v199 == 0 ? b : d)) break;
                }
            }
        }
        if (f != d) {
            v221 = v62 != 0 ? frame.sp : frame.sp + 0x1000;
            r222 = to_float(c - e) / to_float(d - f);
            if (v62 == 0) {
                r224 = to_float(c);
                v225 = f;
            } else {
                r224 = to_float(e);
                v225 = f;
            }
            v228 = v62 == 0 ? d : v225;
            v229 = v61 == 0 ? d : f;
            if (v228 < v229) {
                v233 = canvas::target();
                v236 = v228 * 4 + v221;
                v237 = (v229 - v228) & 3;
                if (v237 != 0) {
                    if (v237 >= 2) {
                        if (v237 >= 3) {
                            if (v228 < 0) {
                                v236 += 4;
                            } else if (v228 >= i32(v233 + 0xC)) {
                                v236 += 4;
                            } else {
                                f32(v236) = bits(to_int(r224));
                                r224 += r222;
                                v236 += 4;
                            }
                            ++v228;
                        }
                        if (v228 < 0) {
                            v236 += 4;
                        } else if (v228 >= i32(v233 + 0xC)) {
                            v236 += 4;
                        } else {
                            f32(v236) = bits(to_int(r224));
                            r224 += r222;
                            v236 += 4;
                        }
                        ++v228;
                    }
                    if (v228 < 0) {
                        ++v228;
                    } else {
                        v248 = v228 < i32(v233 + 0xC);
                        ++v228;
                        if (v248 != 0) {
                            f32(v236) = bits(to_int(r224));
                            r224 += r222;
                        }
                    }
                    v236 += 4;
                    if (v228 >= v229) goto L340774;
                }
                for (;;) {
                    v251 = v228 + 1;
                    if (v228 >= 0 && v228 < i32(v233 + 0xC)) {
                        f32(v236) = bits(to_int(r224));
                        r224 += r222;
                    }
                    if (v251 < 0) {
                        v257 = v228 + 2;
                    } else {
                        v257 = v228 + 2;
                        if (v251 < i32(v233 + 0xC)) {
                            f32(v236 + 4) = bits(to_int(r224));
                            r224 += r222;
                        }
                    }
                    if (v257 < 0) {
                        v261 = v228 + 3;
                    } else {
                        v261 = v228 + 3;
                        if (v257 < i32(v233 + 0xC)) {
                            f32(v236 + 8) = bits(to_int(r224));
                            r224 += r222;
                        }
                    }
                    v228 += 4;
                    if (v261 >= 0 && v261 < i32(v233 + 0xC)) {
                        f32(v236 + 0xC) = bits(to_int(r224));
                        r224 += r222;
                    }
                    v236 += 0x10;
                    if (v228 >= v229) break;
                }
            }
        }
L340774:
        if (b != f) {
            v270 = b < f;
            r274 = to_float(v34) / to_float(v33);
            if (v270 == 0) {
                r276 = to_float(e);
                v277 = f < b;
            } else {
                r276 = to_float(self);
                v277 = f < b;
            }
            v280 = v277;
            v282 = v270 == 0 ? f : b;
            if (v282 < (v280 == 0 ? f : b)) {
                v288 = v280 == 0 ? f : b;
                v289 = canvas::target();
                v292 = (v288 - v282) & 3;
                v294 = v282 * 4 + (v270 != 0 ? frame.sp : frame.sp + 0x1000);
                if (v282 < v288) {
                    if (v292 == 0) goto L3408B0;
                    if (v292 >= 2) {
                        if (v292 >= 3) {
                            if (v282 < 0) {
                                v294 += 4;
                            } else if (v282 >= i32(v289 + 0xC)) {
                                v294 += 4;
                            } else {
                                f32(v294) = bits(to_int(r276));
                                r276 += r274;
                                v294 += 4;
                            }
                            ++v282;
                        }
                        if (v282 < 0) {
                            v294 += 4;
                        } else if (v282 >= i32(v289 + 0xC)) {
                            v294 += 4;
                        } else {
                            f32(v294) = bits(to_int(r276));
                            r276 += r274;
                            v294 += 4;
                        }
                        ++v282;
                    }
                }
                if (v282 < 0) {
                    ++v282;
                } else {
                    v305 = v282 < i32(v289 + 0xC);
                    ++v282;
                    if (v305 != 0) {
                        f32(v294) = bits(to_int(r276));
                        r276 += r274;
                    }
                }
                v294 += 4;
                if (v282 >= v288) goto L34094C;
L3408B0:
                for (;;) {
                    v308 = v282 + 1;
                    if (v282 >= 0 && v282 < i32(v289 + 0xC)) {
                        f32(v294) = bits(to_int(r276));
                        r276 += r274;
                    }
                    if (v308 < 0) {
                        v314 = v282 + 2;
                    } else {
                        v314 = v282 + 2;
                        if (v308 < i32(v289 + 0xC)) {
                            f32(v294 + 4) = bits(to_int(r276));
                            r276 += r274;
                        }
                    }
                    if (v314 < 0) {
                        v318 = v282 + 3;
                    } else {
                        v318 = v282 + 3;
                        if (v314 < i32(v289 + 0xC)) {
                            f32(v294 + 8) = bits(to_int(r276));
                            r276 += r274;
                        }
                    }
                    v282 += 4;
                    if (v318 >= 0 && v318 < i32(v289 + 0xC)) {
                        f32(v294 + 0xC) = bits(to_int(r276));
                        r276 += r274;
                    }
                    v294 += 0x10;
                    if (v282 >= v288) break;
                }
            }
        }
    } else {
        v43 = b < d;
        if (b == d) {
            v61 = b < f;
            v62 = f < b;
        } else {
            if (v43 == 0) {
                r53 = to_float(c);
                v54 = b;
            } else {
                r53 = to_float(self);
                v54 = b;
            }
            v56 = d < b;
            v58 = v43 == 0 ? d : v54;
            v61 = d < f;
            if (v58 >= (v56 == 0 ? d : b)) {
                v62 = f < d;
            } else {
                v62 = f < d;
                for (;;) {
                    if (v58 >= 0) {
                        v67 = v58 * 4;
                        if (v58 < canvas::height(canvas::target())) {
                            f32(v67 + (v43 != 0 ? frame.sp : frame.sp + 0x1000)) = bits(to_int(r53));
                            r53 += to_float(v32) / to_float(v35);
                        }
                    }
                    ++v58;
                    if (v58 >= (v56 == 0 ? d : b)) break;
                }
            }
        }
        if (d != f) {
            v80 = v61 != 0 ? frame.sp : frame.sp + 0x1000;
            r81 = to_float(e - c) / to_float(f - d);
            if (v61 == 0) {
                r83 = to_float(e);
                v84 = d;
            } else {
                r83 = to_float(c);
                v84 = d;
            }
            v87 = v61 == 0 ? f : v84;
            v88 = v62 == 0 ? f : d;
            if (v87 < v88) {
                v92 = canvas::target();
                v95 = v87 * 4 + v80;
                v96 = (v88 - v87) & 3;
                if (v96 != 0) {
                    if (v96 >= 2) {
                        if (v96 >= 3) {
                            if (v87 < 0) {
                                v95 += 4;
                            } else if (v87 >= i32(v92 + 0xC)) {
                                v95 += 4;
                            } else {
                                f32(v95) = bits(to_int(r83));
                                r83 += r81;
                                v95 += 4;
                            }
                            ++v87;
                        }
                        if (v87 < 0) {
                            v95 += 4;
                        } else if (v87 >= i32(v92 + 0xC)) {
                            v95 += 4;
                        } else {
                            f32(v95) = bits(to_int(r83));
                            r83 += r81;
                            v95 += 4;
                        }
                        ++v87;
                    }
                    if (v87 < 0) {
                        ++v87;
                    } else {
                        v107 = v87 < i32(v92 + 0xC);
                        ++v87;
                        if (v107 != 0) {
                            f32(v95) = bits(to_int(r83));
                            r83 += r81;
                        }
                    }
                    v95 += 4;
                    if (v87 >= v88) goto L3402F4;
                }
                for (;;) {
                    v110 = v87 + 1;
                    if (v87 >= 0 && v87 < i32(v92 + 0xC)) {
                        f32(v95) = bits(to_int(r83));
                        r83 += r81;
                    }
                    if (v110 < 0) {
                        v116 = v87 + 2;
                    } else {
                        v116 = v87 + 2;
                        if (v110 < i32(v92 + 0xC)) {
                            f32(v95 + 4) = bits(to_int(r83));
                            r83 += r81;
                        }
                    }
                    if (v116 < 0) {
                        v120 = v87 + 3;
                    } else {
                        v120 = v87 + 3;
                        if (v116 < i32(v92 + 0xC)) {
                            f32(v95 + 8) = bits(to_int(r83));
                            r83 += r81;
                        }
                    }
                    v87 += 4;
                    if (v120 >= 0 && v120 < i32(v92 + 0xC)) {
                        f32(v95 + 0xC) = bits(to_int(r83));
                        r83 += r81;
                    }
                    v95 += 0x10;
                    if (v87 >= v88) break;
                }
            }
        }
L3402F4:
        if (f != b) {
            v130 = f < b;
            r136 = to_float(self - e) / to_float(b - f);
            if (v130 == 0) {
                r138 = to_float(self);
                v139 = f;
            } else {
                r138 = to_float(e);
                v139 = f;
            }
            v143 = v130 == 0 ? b : v139;
            v144 = b >= f ? b : f;
            if (v143 < v144) {
                v149 = canvas::target();
                v152 = (v144 - v143) & 3;
                v153 = v143 * 4 + (v130 != 0 ? frame.sp : frame.sp + 0x1000);
                if (v152 != 0) {
                    if (v152 >= 2) {
                        if (v152 >= 3) {
                            if (v143 < 0) {
                                v153 += 4;
                            } else if (v143 >= i32(v149 + 0xC)) {
                                v153 += 4;
                            } else {
                                f32(v153) = bits(to_int(r138));
                                r138 += r136;
                                v153 += 4;
                            }
                            ++v143;
                        }
                        if (v143 < 0) {
                            v153 += 4;
                        } else if (v143 >= i32(v149 + 0xC)) {
                            v153 += 4;
                        } else {
                            f32(v153) = bits(to_int(r138));
                            r138 += r136;
                            v153 += 4;
                        }
                        ++v143;
                    }
                    if (v143 < 0) {
                        ++v143;
                    } else {
                        v164 = v143 < i32(v149 + 0xC);
                        ++v143;
                        if (v164 != 0) {
                            f32(v153) = bits(to_int(r138));
                            r138 += r136;
                        }
                    }
                    v153 += 4;
                    if (v143 >= v144) goto L34094C;
                }
                for (;;) {
                    v167 = v143 + 1;
                    if (v143 >= 0 && v143 < i32(v149 + 0xC)) {
                        f32(v153) = bits(to_int(r138));
                        r138 += r136;
                    }
                    if (v167 < 0) {
                        v173 = v143 + 2;
                    } else {
                        v173 = v143 + 2;
                        if (v167 < i32(v149 + 0xC)) {
                            f32(v153 + 4) = bits(to_int(r138));
                            r138 += r136;
                        }
                    }
                    if (v173 < 0) {
                        v177 = v143 + 3;
                    } else {
                        v177 = v143 + 3;
                        if (v173 < i32(v149 + 0xC)) {
                            f32(v153 + 8) = bits(to_int(r138));
                            r138 += r136;
                        }
                    }
                    v143 += 4;
                    if (v177 >= 0 && v177 < i32(v149 + 0xC)) {
                        f32(v153 + 0xC) = bits(to_int(r138));
                        r138 += r136;
                    }
                    v153 += 0x10;
                    if (v143 >= v144) {
                        v183 = d;
                        goto L340950;
                    }
                }
            }
        }
    }
L34094C:
    v183 = d;
L340950:
    v325 = v62 == 0 ? f : d;
    v326 = v61 == 0 ? f : v183;
    v327 = v325 < b;
    v331 = b >= v326 ? v326 : b;
    if (v331 < (v327 == 0 ? v325 : b)) {
        for (;;) {
            v337 = canvas::target();
            if (v331 >= 0) {
                v340 = v331 * 4;
                if (v331 < i32(v337 + 0xC)) {
                    v343 = i32(frame.sp + v340);
                    v344 = i32(frame.sp + v340 + 0x1000);
                    v346 = v331 + 1;
                    if (v343 < v344) {
                        call(f_0033FED0, 0x3409CC, v343, v331, v344, v346, g);
                        v353 = b;
                        goto L3409DC;
                    }
                }
            }
            v346 = v331 + 1;
            v353 = b;
L3409DC:
            v331 = v346;
            if (v331 >= (v327 == 0 ? v325 : v353)) break;
        }
    }
    return ret(call(f_00335D00, 0x340A00));
}
DECOMP_PORT(0033FFD8, 0)

// CanvasSprayPoint
static void decomp_00340A30(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v70;
    int32_t v3 = canvas::target();
    i32(frame.sp + 4) = self;
    i32(frame.sp + 8) = b;
    int32_t v20 = i8(v3);
    if (v20 != 5) {
        v70 = call(f_00331DF0, 0x340D3C, 0x427EB8 /* "unsupported Canvas format (%d) for gxSprayPoint" */, v20, c, d);
    } else {
        int32_t v24 = self - d;
        int32_t v27 = d * 2;
        int32_t v28 = canvas::clip_left(v3);
        int32_t v33 = v27;
        int32_t v36 = i32(frame.sp + 8) - d;
        i32(frame.sp) = v27;
        if (v24 + v27 >= v28) {
            int32_t v38 = canvas::clip_top(v3);
            int32_t v41 = v27;
            if (v36 + v27 >= v38) {
                int32_t v42 = canvas::clip_right(v3);
                if (v24 >= v42) {
                    v70 = (int32_t)((uint32_t)c >> 0x18);
                    return ret(v70);
                }
                int32_t v46 = canvas::clip_bottom(v3);
                int32_t v49 = v24 < v28;
                if (v36 < v46) {
                    int32_t v51 = v28 - v24;
                    if (v49 != 0) {
                        v27 -= v51;
                        v24 = v28;
                    }
                    int32_t v54 = v38 - v36;
                    if (v36 < v38) {
                        int32_t v55 = v33 - v54;
                        i32(frame.sp) = v55;
                        v41 = v55;
                        v46 = canvas::clip_bottom(v3);
                        v36 = canvas::clip_top(v3);
                        v42 = canvas::clip_right(v3);
                    }
                    int32_t v56 = v24 + v27;
                    int32_t v59 = v56 - v42;
                    if (v42 < v56) v27 -= v59;
                    int32_t v60 = v36 + v41;
                    int32_t v63 = v60 - v46;
                    if (v46 < v60) i32(frame.sp) = v41 - v63;
                    if (v27 <= 0) {
                        v70 = (int32_t)((uint32_t)c >> 0x18);
                        return ret(v70);
                    }
                    v70 = (int32_t)((uint32_t)c >> 0x18);
                    if (0 >= i32(frame.sp)) return ret(v70);
                    int32_t v72 = v36;
                    Num r74 = bits(v70);
                    v70 = (int32_t)((uint32_t)c >> 8);
                    i32(frame.sp + 0xC) = (int32_t)((uint32_t)c >> 0x10) & 0xFF;
                    int32_t v78 = v70 & 0xFF;
                    if (v72 >= v72 + i32(frame.sp)) return ret(v70);
                    int32_t v83 = 0xFF;
                    v70 = 0x3E0000;
                    for (;;) {
                        int32_t v85 = i32(v70 - 0x29D0);
                        int32_t v88 = v72 + 1;
                        Num r90 = to_float(i32(frame.sp + 8) - v72);
                        int32_t v93 = 0;
                        int32_t v99 = i32(frame.sp + 4) - v24;
                        int32_t v101 = i32(v85 + 4) + (i32(v85 + 0x10) * v72 + v24 * 4);
                        for (;;) {
                            Num r103 = to_float(v99);
                            Num r107 = sqrt(r103 * r103 + r90 * r90) * (1.0f / to_float(d));
                            if (!(r107 < 1.0f)) {
                                ++v93;
                            } else {
                                i32(frame.sp + 0x10) = v83;
                                int32_t v111 = call(f_003A3BC8, 0x340C54, Num(to_float(bits_of(r74)) * (1.0f - r107)));
                                v83 = i32(frame.sp + 0x10);
                                int32_t v125 = v83 - v111;
                                int32_t v126 = i32(v101);
                                int32_t v139 = v111 + (int32_t)((uint32_t)v126 >> 0x18);
                                int32_t v145 = (int32_t)((uint32_t)(u8(v101 + 2) * v125 + i32(frame.sp + 0xC) * v111) >> 8) & 0xFF;
                                int32_t v149 = (int32_t)((uint32_t)(u8(v101 + 1) * v125 + v78 * v111) >> 8) & 0xFF;
                                int32_t v151 = (int32_t)((uint32_t)((v126 & 0xFF) * v125 + (c & 0xFF) * v111) >> 8) & 0xFF;
                                i32(v101) = (((uint32_t)v139 >= (uint32_t)0x100 ? v83 : v139) << 0x18) | ((v151 + (int32_t)((uint32_t)v151 >> 7)) & 0xFF) | ((((v149 + (int32_t)((uint32_t)v149 >> 7)) & 0xFF) * 0x100) | (((v145 + (int32_t)((uint32_t)v145 >> 7)) & 0xFF) << 0x10));
                                ++v93;
                            }
                            v101 += 4;
                            --v99;
                            if (v93 >= v27) {
                                v72 = v88;
                                v70 = 0x3E0000;
                                if (v72 < v36 + i32(frame.sp)) break;
                                return ret(v70);
                            }
                        }
                    }
                }
            }
        }
        v70 = (int32_t)((uint32_t)c >> 0x18);
    }
    return ret(v70);
}
DECOMP_PORT(00340A30, kDiffNoResult)

// CanvasRect16
static void decomp_00340D80(void) {
    int32_t v12 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v8;
    int32_t v9;
    int32_t v13;
    int32_t v17;
    int32_t v18;
    int32_t v19;
    int32_t v23;
    int32_t v24;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v31;
    uint64_t v33;
    int32_t v35;
    uint64_t v36;
    int32_t v39;
    int32_t v44;
    int32_t v50;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    if (c != self && d != b) {
        v8 = canvas::target();
        v9 = i32(v8 + 0x1C);
        v12 = 0;
        if (self < v9) {
            v13 = i32(v8 + 0x20);
            if (b < v13) {
                v17 = i32(v8 + 0x14);
                v18 = i32(v8 + 0x18);
                v19 = v9 < c ? v9 : c;
                v23 = self < v17 ? v17 : self;
                v24 = b < v18 ? v18 : b;
                v26 = v13 < d ? v13 : d;
                if (v23 < v19) {
                    v12 = v24 < v26;
                    v27 = canvas::target();
                    if (v12 == 0) return ret(v12);
                    v28 = v19 - v23;
                    v31 = v26 - v24;
                    if (i8(v27) != 3) {
                        v33 = ((uint64_t)(int64_t)e >> 0x10) & 0xFFFF;
                    } else {
                        v33 = e & 0xFFFF;
                    }
                    v35 = canvas::target();
                    v36 = v33 & 0xFFFF;
                    v39 = i32(v35 + 0x10);
                    v44 = v39 - v28 * 2;
                    v50 = i32(v35 + 4) + (v39 * v24 + v23 * 2);
                    for (;;) {
                        v51 = v28;
                        v52 = v31 - 1;
                        v12 = 0 - v51;
                        v53 = v12 & 3;
                        if (v51 > 0) {
                            if (v53 == 0) {
                                i16(v50) = v36;
                                goto L340EBC;
                            }
                            v12 = v53 < 2;
                            if (v53 < 3) {
                                i16(v50) = v36;
                                if (v12 != 0) {
                                    --v51;
                                    v50 += 2;
                                    i16(v50) = v36;
                                }
                                --v51;
                                v50 += 2;
                            }
                        }
                        i16(v50) = v36;
                        --v51;
                        v50 += 2;
                        if (v51 <= 0) goto L340ED8;
L340EB8:
                        for (;;) {
                            i16(v50) = v36;
                            break;
                        }
L340EBC:
                        v51 -= 4;
                        i16(v50 + 2) = v36;
                        i16(v50 + 4) = v36;
                        i16(v50 + 6) = v36;
                        v50 += 8;
                        if (v51 > 0) goto L340EB8;
L340ED8:
                        v31 = v52;
                        v50 += ((v44 + (int32_t)((uint32_t)v44 >> 0x1F)) >> 1) * 2;
                        if (v31 <= 0) return ret(v12);
                    }
                }
            }
            v12 = 0;
        }
    }
    return ret(v12);
}
DECOMP_PORT(00340D80, kDiffNoResult)

// CanvasRect32
static void decomp_00340EF0(void) {
    int32_t v15 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v64;
    int32_t v66;
    int32_t v11;
    int32_t v12;
    int32_t v16;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v26;
    int32_t v27;
    int32_t v29;
    int32_t v30;
    int32_t v31;
    int32_t v34;
    int32_t v42;
    uint64_t v59;
    int32_t v61;
    int32_t v63;
    if (c != self && d != b) {
        v11 = canvas::target();
        v12 = i32(v11 + 0x1C);
        v15 = 0;
        if (self < v12) {
            v16 = i32(v11 + 0x20);
            if (b < v16) {
                v20 = i32(v11 + 0x14);
                v21 = i32(v11 + 0x18);
                v22 = v12 < c ? v12 : c;
                v26 = self < v20 ? v20 : self;
                v27 = b < v21 ? v21 : b;
                v29 = v16 < d ? v16 : d;
                if (v26 < v22) {
                    v15 = v27 < v29;
                    v30 = canvas::target();
                    if (v15 == 0) return ret(v15);
                    v31 = v22 - v26;
                    v34 = i32(v30 + 0x10);
                    v42 = v34 - v31 * 4;
                    v59 = (((uint64_t)(int64_t)e >> 0xD) & 0xF8) | (int32_t)0xFF000000u | (((((uint64_t)(int64_t)e >> 0x13) & 0xFC) * 0x100) | (int32_t)(((uint64_t)(int64_t)e >> 0x18) & 0xF8) << 0x10);
                    v61 = i32(v30 + 4) + (v34 * v27 + v26 * 4);
                    v15 = v29 - v27;
                    for (;;) {
                        v63 = v31;
                        v64 = v15 - 1;
                        v66 = (0 - v63) & 3;
                        if (v63 > 0) {
                            if (v66 == 0) {
                                i32(v61) = v59;
                                goto L341054;
                            }
                            if (v66 < 3) {
                                i32(v61) = v59;
                                if (v66 < 2) {
                                    --v63;
                                    v61 += 4;
                                    i32(v61) = v59;
                                }
                                --v63;
                                v61 += 4;
                            }
                        }
                        i32(v61) = v59;
                        --v63;
                        v61 += 4;
                        if (v63 <= 0) goto L341070;
L341050:
                        for (;;) {
                            i32(v61) = v59;
                            break;
                        }
L341054:
                        v63 -= 4;
                        i32(v61 + 4) = v59;
                        i32(v61 + 8) = v59;
                        i32(v61 + 0xC) = v59;
                        v61 += 0x10;
                        if (v63 > 0) goto L341050;
L341070:
                        v15 = v64;
                        v61 += ((-1 < v42 ? v42 : v42 + 3) >> 2) * 4;
                        if (v15 <= 0) return ret(v15);
                    }
                }
            }
            v15 = 0;
        }
    }
    return ret(v15);
}
DECOMP_PORT(00340EF0, kDiffNoResult)

// CanvasRect8
static void decomp_00341088(void) {
    int32_t v13 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v67;
    int32_t v72;
    int32_t v9;
    int32_t v10;
    int32_t v14;
    int32_t v18;
    int32_t v19;
    int32_t v20;
    int32_t v24;
    int32_t v25;
    int32_t v27;
    int32_t v28;
    int32_t v29;
    int32_t v33;
    int32_t v41;
    uint64_t v56;
    int32_t v58;
    int32_t v59;
    int32_t v60;
    int32_t v62;
    if (c != self && d != b) {
        v9 = canvas::target();
        v10 = i32(v9 + 0x1C);
        v13 = 0;
        if (self < v10) {
            v14 = i32(v9 + 0x20);
            if (b < v14) {
                v18 = i32(v9 + 0x14);
                v19 = i32(v9 + 0x18);
                v20 = v10 < c ? v10 : c;
                v24 = self < v18 ? v18 : self;
                v25 = b < v19 ? v19 : b;
                v27 = v14 < d ? v14 : d;
                if (v24 < v20) {
                    v13 = v25 < v27;
                    v28 = canvas::target();
                    if (v13 == 0) return ret(v13);
                    v29 = v20 - v24;
                    v33 = i32(v28 + 0x10);
                    v41 = v33 - v29 * 2;
                    v56 = (int32_t)((uint32_t)(e & 0x1F) >> 1) | ((((uint64_t)(int64_t)(e & 0x3E0) >> 2) & 0xF0) | ((int32_t)((uint32_t)(((uint64_t)(int64_t)(e & 0x7C00) >> 7) & 0xFF) >> 4) * 0x100));
                    v58 = i32(v28 + 4) + (v33 * v25 + v24 * 2);
                    v13 = v27 - v25;
                    for (;;) {
                        v59 = v29;
                        v60 = v13 - 1;
                        v62 = (0 - v59) & 3;
                        if (v59 > 0) {
                            if (v62 == 0) {
                                v72 = u16(v58);
                                goto L3411FC;
                            }
                            if (v62 < 3) {
                                v67 = u16(v58);
                                if (v62 < 2) {
                                    --v59;
                                    i16(v58) = v56 | (v67 & 0xF000);
                                    v58 += 2;
                                    v67 = u16(v58);
                                }
                                --v59;
                                i16(v58) = v56 | (v67 & 0xF000);
                                v58 += 2;
                            }
                        }
                        --v59;
                        i16(v58) = v56 | (u16(v58) & 0xF000);
                        v58 += 2;
                        if (v59 <= 0) goto L341244;
L3411F8:
                        for (;;) {
                            v72 = u16(v58);
                            break;
                        }
L3411FC:
                        v59 -= 4;
                        i16(v58) = v56 | (v72 & 0xF000);
                        i16(v58 + 2) = v56 | (u16(v58 + 2) & 0xF000);
                        i16(v58 + 4) = v56 | (u16(v58 + 4) & 0xF000);
                        i16(v58 + 6) = v56 | (u16(v58 + 6) & 0xF000);
                        v58 += 8;
                        if (v59 > 0) goto L3411F8;
L341244:
                        v13 = v60;
                        v58 += ((v41 + (int32_t)((uint32_t)v41 >> 0x1F)) >> 1) * 2;
                        if (v13 <= 0) return ret(v13);
                    }
                }
            }
            v13 = 0;
        }
    }
    return ret(v13);
}
DECOMP_PORT(00341088, kDiffNoResult)

// CanvasCopy
static void decomp_00341258(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v84;
    int32_t v114;
    call(f_00335D08, 0x3412B8);
    int32_t v35 = u8(self);
    int32_t v39 = u8(f);
    if ((uint32_t)(v35 - 5) >= (uint32_t)2 && (uint32_t)(v39 - 5) >= (uint32_t)2) {
        call(f_003415F0, 0x341304, self, b, c, d, e, f, g, h);
    } else {
        int32_t v59 = v35 - 5;
        if ((int8_t)v35 == 5) {
            v59 = v35 - 5;
            if ((int8_t)v39 == 5) {
                call(f_00341DD0, 0x341358, self, b, c, d, e, f, g, h);
                return tail(frame, f_00335D00);
            }
        }
        if ((uint32_t)(v59 & 0xFF) < (uint32_t)2) {
            v84 = v35 << 0x18;
        } else {
            v84 = v35 << 0x18;
            if ((int8_t)v39 == 5) {
                call(f_00341FB0, 0x3413A8, self, b, c, d, e, f, g, h);
                return tail(frame, f_00335D00);
            }
        }
        if (v84 >> 0x18 != 5) {
            v114 = v35 << 0x18;
        } else {
            if ((uint32_t)(v39 - 5) >= (uint32_t)2) {
                call(f_003422E0, 0x3413F8, self, b, c, d, e, f, g, h);
                return tail(frame, f_00335D00);
            }
            v114 = v35 << 0x18;
        }
        call(f_00331DF0, 0x34141C, 0x427EE8 /* "unsupported copy (%d -> %d)" */, v114 >> 0x18, (int8_t)v39);
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00341258, kDiffNoResult)

// CanvasCopyAlpha
static void decomp_00341458(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const int32_t h = arg(7);
    int32_t v89;
    call(f_00335D08, 0x3414B8);
    int32_t v35 = u8(self);
    int32_t v39 = u8(f);
    if ((uint32_t)(v35 - 5) >= (uint32_t)2 && (uint32_t)(v39 - 5) >= (uint32_t)2) {
        call(f_003452B8, 0x341504, self, b, c, d, e, f, g, h);
    } else {
        if ((int8_t)v35 != 5) {
            v89 = v35 << 0x18;
        } else {
            if ((int8_t)v39 == 5) {
                call(f_003458E0, 0x341558, self, b, c, d, e, f, g, h);
                return tail(frame, f_00335D00);
            }
            if ((uint32_t)(v39 - 5) >= (uint32_t)2) {
                call(f_003455B0, 0x341590, self, b, c, d, e, f, g, h);
                return tail(frame, f_00335D00);
            }
            v89 = v35 << 0x18;
        }
        call(f_00331DF0, 0x3415B4, 0x427F08 /* "unsupported alpha blit (%d -> %d)" */, v89 >> 0x18, (int8_t)v39);
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00341458, kDiffNoResult)

// Copy16To16
static void decomp_003415F0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t g = arg(6);
    int32_t h = arg(7);
    int32_t v3;
    int32_t v6;
    int32_t v264;
    int32_t v9;
    int32_t v266;
    int32_t v271;
    int32_t v275;
    int32_t v20;
    int32_t v23;
    int32_t v24;
    int32_t v29;
    int32_t v30;
    int32_t v288;
    int32_t v33;
    int32_t v289;
    int32_t v290;
    int32_t v36;
    int32_t v291;
    int32_t v38;
    int32_t v293;
    int32_t v41;
    int32_t v42;
    int32_t v298;
    int32_t v46;
    int32_t v50;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    int32_t v54;
    int32_t v315;
    int32_t v316;
    int32_t v61;
    int32_t v68;
    int32_t v70;
    int32_t v71;
    int32_t v75;
    int32_t v77;
    int32_t v78;
    int32_t v333;
    int32_t v80;
    int32_t v81;
    int32_t v86;
    int32_t v87;
    int32_t v342;
    int32_t v90;
    int32_t v91;
    int32_t v92;
    int32_t v93;
    int32_t v351;
    int32_t v96;
    int32_t v100;
    int32_t v105;
    int32_t v109;
    int32_t v122;
    int32_t v123;
    int32_t v124;
    int32_t v126;
    int32_t v127;
    int32_t v131;
    int32_t v140;
    int32_t v141;
    int32_t v149;
    int32_t v154;
    int32_t v159;
    int32_t v167;
    int32_t v173;
    int32_t v178;
    int32_t v182;
    int32_t v195;
    int32_t v196;
    int32_t v197;
    int32_t v199;
    int32_t v200;
    int32_t v204;
    int32_t v206;
    int32_t v213;
    int32_t v219;
    int32_t v220;
    int32_t v222;
    int32_t v228;
    int32_t v234;
    int32_t v236;
    int32_t v242;
    int32_t v244;
    int32_t v250;
    int32_t v252;
    v3 = b;
    v6 = d - v3;
    v9 = c;
    v20 = i32(f + 0x14);
    v23 = e - v9;
    if (g + v6 >= v20) {
        v24 = i32(f + 0x18);
        v29 = 0;
        if (h + v23 < v24) return ret(v29);
        v30 = i32(f + 0x1C);
        v29 = 0;
        if (g >= v30) return ret(v29);
        v33 = i32(f + 0x20);
        v36 = g < v20;
        if (h < v33) {
            v38 = v20 - g;
            if (v36 != 0) {
                v6 -= v38;
                g = v20;
                v3 += v38;
            }
            v41 = v24 - h;
            if (h < v24) {
                v23 -= v41;
                h = v24;
                v9 += v41;
            }
            v42 = g + v6;
            if (v30 < v42) v6 -= v42 - v30;
            v46 = h + v23;
            if (v33 < v46) v23 -= v46 - v33;
            v29 = 0 < v23;
            if (v6 > 0) {
                v50 = v6;
                if (v29 == 0) return ret(v29);
                v51 = i32(self + 0x10);
                v52 = i32(f + 0x10);
                v53 = v50 * 2;
                v54 = v51 - v53;
                v61 = v52 - v53;
                v68 = i32(self + 4);
                v70 = i32(f + 4);
                v71 = v51 * v9 + v3 * 2;
                v75 = v68 + v71;
                v77 = v70 + (v52 * h + g * 2);
                v78 = v23;
                for (;;) {
                    v80 = v6;
                    v81 = (0 - v6) & 3;
                    if (v6 > 0) {
                        if (v81 == 0) {
                            v87 = u16(v75);
                            goto L3417A4;
                        }
                        if (v81 < 3) {
                            v86 = u16(v75);
                            if (v81 < 2) {
                                v80 = v6 - 1;
                                v75 += 2;
                                i16(v77) = v86;
                                v77 += 2;
                                v86 = u16(v75);
                            }
                            --v80;
                            v75 += 2;
                            i16(v77) = v86;
                            v77 += 2;
                        }
                    }
                    v29 = u16(v75);
                    --v80;
                    v75 += 2;
                    i16(v77) = v29;
                    v77 += 2;
                    if (v80 <= 0) goto L3417D0;
L3417A0:
                    for (;;) {
                        v87 = u16(v75);
                        break;
                    }
L3417A4:
                    v80 -= 4;
                    i16(v77) = v87;
                    i16(v77 + 2) = u16(v75 + 2);
                    i16(v77 + 4) = u16(v75 + 4);
                    v29 = u16(v75 + 6);
                    v75 += 8;
                    i16(v77 + 6) = v29;
                    v77 += 8;
                    if (v80 > 0) goto L3417A0;
L3417D0:
                    v75 += ((v54 + (int32_t)((uint32_t)v54 >> 0x1F)) >> 1) * 2;
                    --v23;
                    v77 += ((v61 + (int32_t)((uint32_t)v61 >> 0x1F)) >> 1) * 2;
                    if (v23 <= 0) {
                        v90 = i8(self);
                        v91 = i8(f);
                        v92 = u8(self);
                        v93 = u8(f);
                        if (v90 == v91) return ret(v29);
                        v96 = v92 << 0x18;
                        if (v90 == 4) {
                            v96 = v92 << 0x18;
                            if (v91 == 3) {
                                v100 = v6 * 2;
                                v105 = i32(self + 0x10) - v100;
                                v109 = i32(f + 0x10) - v100;
                                v122 = v68 + (v51 * v9 + v3 * 2);
                                v123 = v70 + (v52 * h + g * 2);
                                v124 = v78;
                                for (;;) {
                                    v126 = v50;
                                    v127 = (0 - v50) & 3;
                                    if (v50 > 0) {
                                        if (v127 == 0) {
                                            v140 = u16(v122);
                                            goto L341904;
                                        }
                                        if (v127 < 3) {
                                            v131 = u16(v122);
                                            if (v127 < 2) {
                                                v126 = v50 - 1;
                                                v122 += 2;
                                                i16(v123) = (v131 & 0x1F) | ((int32_t)((uint32_t)v131 >> 1) & 0x7FE0);
                                                v123 += 2;
                                                v131 = u16(v122);
                                            }
                                            --v126;
                                            v122 += 2;
                                            i16(v123) = (v131 & 0x1F) | ((int32_t)((uint32_t)v131 >> 1) & 0x7FE0);
                                            v123 += 2;
                                        }
                                    }
                                    v141 = u16(v122);
                                    --v126;
                                    v122 += 2;
                                    v29 = (int32_t)((uint32_t)v141 >> 1) & 0x7FE0;
                                    i16(v123) = (v141 & 0x1F) | v29;
                                    v123 += 2;
                                    if (v126 <= 0) goto L341970;
L341900:
                                    for (;;) {
                                        v140 = u16(v122);
                                        break;
                                    }
L341904:
                                    v126 -= 4;
                                    i16(v123) = (v140 & 0x1F) | ((int32_t)((uint32_t)v140 >> 1) & 0x7FE0);
                                    v149 = u16(v122 + 2);
                                    i16(v123 + 2) = (v149 & 0x1F) | ((int32_t)((uint32_t)v149 >> 1) & 0x7FE0);
                                    v154 = u16(v122 + 4);
                                    i16(v123 + 4) = (v154 & 0x1F) | ((int32_t)((uint32_t)v154 >> 1) & 0x7FE0);
                                    v159 = u16(v122 + 6);
                                    v122 += 8;
                                    v29 = (v159 & 0x1F) | ((int32_t)((uint32_t)v159 >> 1) & 0x7FE0);
                                    i16(v123 + 6) = v29;
                                    v123 += 8;
                                    if (v126 > 0) goto L341900;
L341970:
                                    v122 += ((v105 + (int32_t)((uint32_t)v105 >> 0x1F)) >> 1) * 2;
                                    --v124;
                                    v123 += ((v109 + (int32_t)((uint32_t)v109 >> 0x1F)) >> 1) * 2;
                                    if (v124 <= 0) return ret(v29);
                                }
                            }
                        }
                        v167 = v92 << 0x18;
                        if (v96 >> 0x18 == 3) {
                            v167 = v92 << 0x18;
                            if ((int8_t)v93 == 4) {
                                v173 = v6 * 2;
                                v178 = i32(self + 0x10) - v173;
                                v182 = i32(f + 0x10) - v173;
                                v195 = v68 + (v51 * v9 + v3 * 2);
                                v196 = v70 + (v52 * h + g * 2);
                                v197 = v78;
                                for (;;) {
                                    v199 = v50;
                                    v200 = (0 - v50) & 3;
                                    if (v50 > 0) {
                                        if (v200 == 0) {
                                            v219 = u16(v195);
                                            goto L341ACC;
                                        }
                                        if (v200 < 3) {
                                            v204 = u16(v195);
                                            if (v200 < 2) {
                                                v199 = v50 - 1;
                                                v195 += 2;
                                                v206 = (v204 & 0x7FE0) * 2;
                                                i16(v196) = (v204 & 0x1F) | (v206 | (int32_t)((uint32_t)(v206 & 0x400) >> 5));
                                                v196 += 2;
                                                v204 = u16(v195);
                                            }
                                            --v199;
                                            v195 += 2;
                                            v213 = (v204 & 0x7FE0) * 2;
                                            i16(v196) = (v204 & 0x1F) | (v213 | (int32_t)((uint32_t)(v213 & 0x400) >> 5));
                                            v196 += 2;
                                        }
                                    }
                                    v220 = u16(v195);
                                    --v199;
                                    v195 += 2;
                                    v222 = (v220 & 0x7FE0) * 2;
                                    v29 = (int32_t)((uint32_t)(v222 & 0x400) >> 5);
                                    i16(v196) = (v220 & 0x1F) | (v222 | v29);
                                    v196 += 2;
                                    if (v199 <= 0) goto L341B68;
L341AC8:
                                    for (;;) {
                                        v219 = u16(v195);
                                        break;
                                    }
L341ACC:
                                    v199 -= 4;
                                    v228 = (v219 & 0x7FE0) * 2;
                                    i16(v196) = (v219 & 0x1F) | (v228 | (int32_t)((uint32_t)(v228 & 0x400) >> 5));
                                    v234 = u16(v195 + 2);
                                    v236 = (v234 & 0x7FE0) * 2;
                                    i16(v196 + 2) = (v234 & 0x1F) | (v236 | (int32_t)((uint32_t)(v236 & 0x400) >> 5));
                                    v242 = u16(v195 + 4);
                                    v244 = (v242 & 0x7FE0) * 2;
                                    i16(v196 + 4) = (v242 & 0x1F) | (v244 | (int32_t)((uint32_t)(v244 & 0x400) >> 5));
                                    v250 = u16(v195 + 6);
                                    v195 += 8;
                                    v252 = (v250 & 0x7FE0) * 2;
                                    v29 = (int32_t)((uint32_t)(v252 & 0x400) >> 5);
                                    i16(v196 + 6) = (v250 & 0x1F) | (v252 | v29);
                                    v196 += 8;
                                    if (v199 > 0) goto L341AC8;
L341B68:
                                    v195 += ((v178 + (int32_t)((uint32_t)v178 >> 0x1F)) >> 1) * 2;
                                    --v197;
                                    v196 += ((v182 + (int32_t)((uint32_t)v182 >> 0x1F)) >> 1) * 2;
                                    if (v197 <= 0) return ret(v29);
                                }
                            }
                        }
                        if (v167 >> 0x18 != 1) {
                            v264 = v93 << 0x18;
                        } else {
                            v264 = v93 << 0x18;
                            if ((int8_t)v93 == 4) {
                                v266 = v6 * 2;
                                v271 = i32(self + 0x10) - v266;
                                v275 = i32(f + 0x10) - v266;
                                v288 = v68 + (v51 * v9 + v3 * 2);
                                v289 = v70 + (v52 * h + g * 2);
                                v290 = v78;
                                for (;;) {
                                    v291 = v50;
                                    v293 = (0 - v291) & 3;
                                    if (v291 > 0) {
                                        if (v293 == 0) {
                                            v315 = u16(v288);
                                            goto L341CCC;
                                        }
                                        if (v293 < 3) {
                                            v298 = u16(v288);
                                            if (v293 < 2) {
                                                --v291;
                                                v288 += 2;
                                                i16(v289) = ((v298 & 0xF) * 2) | ((v298 & 0xF0) * 8) | ((v298 & 0xF00) * 0x10);
                                                v289 += 2;
                                                v298 = u16(v288);
                                            }
                                            --v291;
                                            v288 += 2;
                                            i16(v289) = ((v298 & 0xF) * 2) | ((v298 & 0xF0) * 8) | ((v298 & 0xF00) * 0x10);
                                            v289 += 2;
                                        }
                                    }
                                    v316 = u16(v288);
                                    --v291;
                                    v288 += 2;
                                    i16(v289) = ((v316 & 0xF) * 2) | ((v316 & 0xF0) * 8) | ((v316 & 0xF00) * 0x10);
                                    v289 += 2;
                                    if (v291 <= 0) goto L341D78;
L341CC8:
                                    for (;;) {
                                        v315 = u16(v288);
                                        break;
                                    }
L341CCC:
                                    v291 -= 4;
                                    i16(v289) = ((v315 & 0xF) * 2) | ((v315 & 0xF0) * 8) | ((v315 & 0xF00) * 0x10);
                                    v333 = u16(v288 + 2);
                                    i16(v289 + 2) = ((v333 & 0xF) * 2) | ((v333 & 0xF0) * 8) | ((v333 & 0xF00) * 0x10);
                                    v342 = u16(v288 + 4);
                                    i16(v289 + 4) = ((v342 & 0xF) * 2) | ((v342 & 0xF0) * 8) | ((v342 & 0xF00) * 0x10);
                                    v351 = u16(v288 + 6);
                                    v288 += 8;
                                    i16(v289 + 6) = ((v351 & 0xF) * 2) | ((v351 & 0xF0) * 8) | ((v351 & 0xF00) * 0x10);
                                    v289 += 8;
                                    if (v291 > 0) goto L341CC8;
L341D78:
                                    v29 = v290 - 1;
                                    v288 += ((v271 + (int32_t)((uint32_t)v271 >> 0x1F)) >> 1) * 2;
                                    v289 += ((v275 + (int32_t)((uint32_t)v275 >> 0x1F)) >> 1) * 2;
                                    v290 = v29;
                                    if (v29 <= 0) return ret(v29);
                                }
                            }
                        }
                        v29 = call(f_00331DF0, 0x341DAC, 0x427F30 /* "copy_16_to_16: can't convert from %d to %d" */, (int8_t)v92, v264 >> 0x18, v80, v71, f, g, h);
                        return ret(v29);
                    }
                }
            }
        }
    }
    v29 = 0;
    return ret(v29);
}
DECOMP_PORT(003415F0, kDiffNoResult)

// Copy32To32
static void decomp_00341DD0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t g = arg(6);
    int32_t h = arg(7);
    int32_t v1;
    int32_t v4;
    int32_t v69;
    int32_t v6;
    int32_t v70;
    int32_t v71;
    int32_t v73;
    int32_t v14;
    int32_t v15;
    int32_t v78;
    int32_t v79;
    int32_t v80;
    int32_t v20;
    int32_t v21;
    int32_t v83;
    int32_t v24;
    int32_t v27;
    int32_t v29;
    int32_t v32;
    int32_t v33;
    int32_t v37;
    int32_t v41;
    int32_t v42;
    int32_t v43;
    int32_t v48;
    int32_t v52;
    v1 = b;
    v4 = i32(f + 0x14);
    v6 = d - v1;
    v14 = e - c;
    if (g + v6 >= v4) {
        v15 = i32(f + 0x18);
        v20 = 0;
        if (h + v14 < v15) return ret(v20);
        v21 = i32(f + 0x1C);
        v20 = 0;
        if (g >= v21) return ret(v20);
        v24 = i32(f + 0x20);
        v27 = g < v4;
        if (h < v24) {
            v29 = v4 - g;
            if (v27 != 0) {
                v6 -= v29;
                g = v4;
                v1 += v29;
            }
            v32 = v15 - h;
            if (h < v15) {
                v14 -= v32;
                h = v15;
                c += v32;
            }
            v33 = g + v6;
            if (v21 < v33) v6 -= v33 - v21;
            v37 = h + v14;
            if (v24 < v37) v14 -= v37 - v24;
            v20 = 0 < v14;
            if (v6 > 0) {
                v41 = v6 * 4;
                if (v20 == 0) return ret(v20);
                v42 = i32(f + 0x10);
                v43 = i32(self + 0x10);
                v48 = v42 - v41;
                v52 = v43 - v41;
                v69 = i32(self + 4) + (v43 * c + v1 * 4);
                v70 = i32(f + 4) + (v42 * h + g * 4);
                for (;;) {
                    v71 = v6;
                    v73 = (0 - v71) & 3;
                    if (v71 > 0) {
                        if (v73 == 0) {
                            v79 = i32(v69);
                            goto L341F64;
                        }
                        if (v73 < 3) {
                            v78 = i32(v69);
                            if (v73 < 2) {
                                --v71;
                                v69 += 4;
                                i32(v70) = v78;
                                v70 += 4;
                                v78 = i32(v69);
                            }
                            --v71;
                            v69 += 4;
                            i32(v70) = v78;
                            v70 += 4;
                        }
                    }
                    v80 = i32(v69);
                    --v71;
                    v69 += 4;
                    i32(v70) = v80;
                    v70 += 4;
                    if (v71 <= 0) goto L341F90;
L341F60:
                    for (;;) {
                        v79 = i32(v69);
                        break;
                    }
L341F64:
                    v71 -= 4;
                    i32(v70) = v79;
                    i32(v70 + 4) = i32(v69 + 4);
                    i32(v70 + 8) = i32(v69 + 8);
                    v83 = i32(v69 + 0xC);
                    v69 += 0x10;
                    i32(v70 + 0xC) = v83;
                    v70 += 0x10;
                    if (v71 > 0) goto L341F60;
L341F90:
                    v20 = v14 - 1;
                    v69 += ((-1 < v52 ? v52 : v52 + 3) >> 2) * 4;
                    v70 += ((-1 < v48 ? v48 : v48 + 3) >> 2) * 4;
                    v14 = v20;
                    if (v20 <= 0) return ret(v20);
                }
            }
        }
    }
    v20 = 0;
    return ret(v20);
}
DECOMP_PORT(00341DD0, kDiffNoResult)

// Copy16To32
static void decomp_00341FB0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t g = arg(6);
    int32_t h = arg(7);
    int32_t v130;
    int32_t v3;
    int32_t v8;
    int32_t v11;
    int32_t v13;
    int32_t v18;
    int32_t v19;
    int32_t v25;
    int32_t v29;
    int32_t v32;
    int32_t v34;
    int32_t v37;
    int32_t v38;
    int32_t v42;
    int32_t v46;
    int32_t v48;
    int32_t v49;
    int32_t v50;
    int32_t v59;
    int32_t v60;
    int32_t v68;
    int32_t v69;
    int32_t v70;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v75;
    int32_t v77;
    int32_t v80;
    int32_t v83;
    int32_t v84;
    int32_t v93;
    int32_t v115;
    int32_t v118;
    int32_t v119;
    v3 = b;
    v8 = d - v3;
    v11 = i32(f + 0x14);
    v13 = c;
    v18 = e - v13;
    if (g + v8 >= v11) {
        v19 = i32(f + 0x18);
        if (h + v18 < v19) {
            v48 = v8 * 2;
            return ret(v48);
        }
        v25 = i32(f + 0x1C);
        if (g >= v25) {
            v48 = v8 * 2;
            return ret(v48);
        }
        v29 = i32(f + 0x20);
        v32 = g < v11;
        if (h < v29) {
            v34 = v11 - g;
            if (v32 != 0) {
                v8 -= v34;
                g = v11;
                v3 += v34;
            }
            v37 = v19 - h;
            if (h < v19) {
                v18 -= v37;
                h = v19;
                v13 += v37;
            }
            v38 = g + v8;
            if (v25 < v38) v8 -= v38 - v25;
            v42 = h + v18;
            if (v29 < v42) v18 -= v42 - v29;
            v46 = 0 < v18;
            if (v8 > 0) {
                v48 = v8 * 2;
                if (v46 == 0) return ret(v48);
                v49 = i32(self + 0x10);
                v50 = i32(f + 0x10);
                v59 = v49 - v48;
                v60 = v50 - v8 * 4;
                v68 = i32(f + 4);
                v69 = v49 * v13 + v3 * 2;
                v70 = v50 * h + g * 4;
                v72 = (-1 < v60 ? v60 : v60 + 3) >> 2;
                v73 = i8(self);
                v74 = (v59 + (int32_t)((uint32_t)v59 >> 0x1F)) >> 1;
                v75 = i32(self + 4) + v69;
                v77 = v68 + v70;
                if (v73 != 4) {
                    if (v73 != 3) {
                        v48 = call(f_00331DF0, 0x3422D0, 0x427F60 /* "Can't copy from %d to %d" */, v73, i8(f), v70, v69, v75, v77, v68);
                        return ret(v48);
                    }
                    for (;;) {
                        v115 = v8;
                        if (v115 > 0 && (v115 & 1) == 0) {
                            v118 = u16(v75);
L34223C:
                            for (;;) {
                                v115 -= 2;
                                v130 = u16(v75 + 2);
                                i32(v77) = ((v118 * 8) & 0xF8) | (int32_t)0xFF000000u | (((v118 * 0x40) & 0xF800) | (((int32_t)((uint32_t)v118 >> 7) & 0xF8) << 0x10));
                                v75 += 4;
                                i32(v77 + 4) = ((v130 * 8) & 0xF8) | (int32_t)0xFF000000u | (((v130 * 0x40) & 0xF800) | (((int32_t)((uint32_t)v130 >> 7) & 0xF8) << 0x10));
                                v77 += 8;
                                if (v115 > 0) goto L342238;
                                break;
                            }
                        } else {
                            v119 = u16(v75);
                            --v115;
                            v75 += 2;
                            i32(v77) = ((v119 * 8) & 0xF8) | (int32_t)0xFF000000u | (((v119 * 0x40) & 0xF800) | (((int32_t)((uint32_t)v119 >> 7) & 0xF8) << 0x10));
                            v77 += 4;
                            if (v115 > 0) goto L342238;
                        }
                        v48 = v18 - 1;
                        v75 += v74 * 2;
                        v77 += v72 * 4;
                        v18 = v48;
                        if (v48 > 0) continue;
                        return ret(v48);
L342238:
                        v118 = u16(v75);
                        goto L34223C;
                    }
                } else {
                    for (;;) {
                        v80 = v8;
                        if (v8 > 0 && (v8 & 1) == 0) {
                            v83 = u16(v75);
L34214C:
                            for (;;) {
                                v80 -= 2;
                                v93 = u16(v75 + 2);
                                v48 = ((v83 * 8) & 0xF8) | (int32_t)0xFF000000u | (((v83 * 0x20) & 0xFC00) | ((int32_t)((uint32_t)v83 >> 0xB) << 0x13));
                                i32(v77) = v48;
                                v75 += 4;
                                i32(v77 + 4) = ((v93 * 8) & 0xF8) | (int32_t)0xFF000000u | (((v93 * 0x20) & 0xFC00) | ((int32_t)((uint32_t)v93 >> 0xB) << 0x13));
                                v77 += 8;
                                if (v80 > 0) goto L342148;
                                break;
                            }
                        } else {
                            v84 = u16(v75);
                            v80 = v8 - 1;
                            v75 += 2;
                            v48 = ((v84 * 8) & 0xF8) | (int32_t)0xFF000000u | (((v84 * 0x20) & 0xFC00) | ((int32_t)((uint32_t)v84 >> 0xB) << 0x13));
                            i32(v77) = v48;
                            v77 += 4;
                            if (v80 > 0) goto L342148;
                        }
                        v75 += v74 * 2;
                        --v18;
                        v77 += v72 * 4;
                        if (v18 > 0) continue;
                        return ret(v48);
L342148:
                        v83 = u16(v75);
                        goto L34214C;
                    }
                }
            }
        }
    }
    v48 = v8 * 2;
    return ret(v48);
}
DECOMP_PORT(00341FB0, kDiffNoResult)

// Copy32To16
static void decomp_003422E0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t g = arg(6);
    int32_t h = arg(7);
    int32_t v3;
    int32_t v13;
    int32_t v142;
    int32_t v143;
    int32_t v16;
    int32_t v19;
    int32_t v22;
    int32_t v23;
    int32_t v152;
    int32_t v153;
    int32_t v155;
    int32_t v28;
    int32_t v29;
    int32_t v32;
    int32_t v35;
    int32_t v37;
    int32_t v40;
    int32_t v41;
    int32_t v45;
    int32_t v49;
    int32_t v50;
    int32_t v51;
    int32_t v60;
    int32_t v61;
    int32_t v62;
    int32_t v68;
    int32_t v70;
    int32_t v71;
    int32_t v72;
    int32_t v73;
    int32_t v74;
    int32_t v75;
    int32_t v76;
    int32_t v78;
    int32_t v81;
    int32_t v83;
    int32_t v84;
    int32_t v117;
    int32_t v120;
    int32_t v125;
    v3 = b;
    v13 = d - v3;
    v16 = c;
    v19 = i32(f + 0x14);
    v22 = e - v16;
    if (g + v13 >= v19) {
        v23 = i32(f + 0x18);
        v28 = 0;
        if (h + v22 < v23) return ret(v28);
        v29 = i32(f + 0x1C);
        v28 = 0;
        if (g >= v29) return ret(v28);
        v32 = i32(f + 0x20);
        v35 = g < v19;
        if (h < v32) {
            v37 = v19 - g;
            if (v35 != 0) {
                v13 -= v37;
                g = v19;
                v3 += v37;
            }
            v40 = v23 - h;
            if (h < v23) {
                v22 -= v40;
                h = v23;
                v16 += v40;
            }
            v41 = g + v13;
            if (v29 < v41) v13 -= v41 - v29;
            v45 = h + v22;
            if (v32 < v45) v22 -= v45 - v32;
            v28 = 0 < v22;
            if (v13 > 0) {
                v49 = v13 * 4;
                if (v28 == 0) return ret(v28);
                v50 = i32(self + 0x10);
                v51 = i32(f + 0x10);
                v60 = v50 - v49;
                v61 = v51 - v13 * 2;
                v62 = v3 * 4;
                v68 = g * 2;
                v70 = v50 * v16 + v62;
                v71 = i32(f + 4);
                v72 = v51 * h + v68;
                v73 = (v61 + (int32_t)((uint32_t)v61 >> 0x1F)) >> 1;
                v74 = i8(f);
                v75 = (-1 < v60 ? v60 : v60 + 3) >> 2;
                v76 = i32(self + 4) + v70;
                v78 = v71 + v72;
                if (v74 != 3) {
                    if (v74 != 4) {
                        v28 = call(f_00331DF0, 0x3426C8, 0x427F80 /* "Unsupported copy format: %d -> %d" */, i8(self), v74, v72, v70, v62, v68, v71);
                        return ret(v28);
                    }
                    for (;;) {
                        v117 = v13;
                        v120 = (0 - v117) & 3;
                        if (v117 > 0) {
                            if (v120 == 0) {
                                v142 = i32(v76);
                                goto L3425F4;
                            }
                            if (v120 < 3) {
                                v125 = i32(v76);
                                if (v120 < 2) {
                                    --v117;
                                    v76 += 4;
                                    i16(v78) = (int32_t)((uint32_t)(v125 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v125 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v125 & 0xF8) >> 3);
                                    v78 += 2;
                                    v125 = i32(v76);
                                }
                                --v117;
                                v76 += 4;
                                i16(v78) = (int32_t)((uint32_t)(v125 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v125 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v125 & 0xF8) >> 3);
                                v78 += 2;
                            }
                        }
                        v143 = i32(v76);
                        --v117;
                        v76 += 4;
                        i16(v78) = (int32_t)((uint32_t)(v143 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v143 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v143 & 0xF8) >> 3);
                        v78 += 2;
                        if (v117 <= 0) goto L3426A0;
L3425F0:
                        for (;;) {
                            v142 = i32(v76);
                            break;
                        }
L3425F4:
                        v117 -= 4;
                        v152 = i32(v76 + 4);
                        v153 = i32(v76 + 8);
                        v155 = i32(v76 + 0xC);
                        i16(v78) = (int32_t)((uint32_t)(v142 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v142 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v142 & 0xF8) >> 3);
                        v76 += 0x10;
                        i16(v78 + 2) = (int32_t)((uint32_t)(v152 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v152 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v152 & 0xF8) >> 3);
                        i16(v78 + 4) = (int32_t)((uint32_t)(v153 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v153 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v153 & 0xF8) >> 3);
                        i16(v78 + 6) = (int32_t)((uint32_t)(v155 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v155 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v155 & 0xF8) >> 3);
                        v78 += 8;
                        if (v117 > 0) goto L3425F0;
L3426A0:
                        v28 = v22 - 1;
                        v76 += v75 * 4;
                        v78 += v73 * 2;
                        v22 = v28;
                        if (v28 <= 0) return ret(v28);
                    }
                } else {
                    for (;;) {
                        v81 = v13;
                        if (v13 > 0 && (v13 & 1) == 0) {
                            v83 = i32(v76 + 4);
L34248C:
                            for (;;) {
                                v81 -= 2;
                                v28 = (((uint64_t)(int64_t)v83 >> 0xB) & 0x1F) * 0x20;
                                i16(v78) = (int32_t)((uint32_t)u8(v76) >> 3) | (((int32_t)((uint32_t)u8(v76 + 2) >> 3) * 0x400) | ((int32_t)((uint32_t)u8(v76 + 1) >> 3) * 0x20));
                                i16(v78 + 2) = (int32_t)((uint32_t)(v83 & 0xFF) >> 3) | (((((uint64_t)(int64_t)v83 >> 0x13) & 0x1F) * 0x400) | v28);
                                v76 += 8;
                                v78 += 4;
                                if (v81 > 0) goto L342488;
                                break;
                            }
                        } else {
                            v84 = i32(v76);
                            v81 = v13 - 1;
                            v76 += 4;
                            v28 = (int32_t)((uint32_t)(v84 & 0xFF) >> 3) | (((((uint64_t)(int64_t)v84 >> 0x13) & 0x1F) * 0x400) | ((((uint64_t)(int64_t)v84 >> 0xB) & 0x1F) * 0x20));
                            i16(v78) = v28;
                            v78 += 2;
                            if (v81 > 0) goto L342488;
                        }
                        v76 += v75 * 4;
                        --v22;
                        v78 += v73 * 2;
                        if (v22 > 0) continue;
                        return ret(v28);
L342488:
                        v83 = i32(v76 + 4);
                        goto L34248C;
                    }
                }
            }
        }
    }
    v28 = 0;
    return ret(v28);
}
DECOMP_PORT(003422E0, kDiffNoResult)

// CanvasCopyFrom
static void decomp_003426E8(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00335D08, 0x342720);
    call(f_00341258, 0x342750, canvas::target(), b, c, b + i32(self + 8), c + i32(self + 0xC), self, 0, 0);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(003426E8, 0)

// CanvasPaste
static void decomp_00342778(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00335D08, 0x3427B0);
    int32_t v21 = canvas::target();
    if ((canvas::flags(v21) & 4) != 0) return tail(frame, f_0035C880, self, b, c);
    call(f_00341258, 0x342808, self, 0, 0, i32(self + 8), i32(self + 0xC), v21, b, c);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00342778, 0)

// CanvasPasteAlpha
static void decomp_00342830(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    call(f_00335D08, 0x342868);
    call(f_00341458, 0x342890, self, 0, 0, i32(self + 8), i32(self + 0xC), canvas::target(), b, c);
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00342830, 0)

// CanvasPasteHalf
static void decomp_003428B8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v9 = canvas::target();
    int32_t v14 = canvas::clip_top(v9);
    int32_t v16 = b + i32(self + 8) * 2;
    int32_t v17 = i32(self + 0xC) * 2;
    int32_t v18 = canvas::clip_bottom(v9);
    int32_t v20 = canvas::clip_left(v9);
    int32_t v22 = canvas::clip_right(v9);
    int32_t v23 = c >= v14 ? c : v14;
    int32_t v26 = v17 >= v18 ? v18 : v17;
    int32_t v27 = b < v20 ? v20 : b;
    int32_t v29 = v23 < v26;
    int32_t v30 = v16 >= v22 ? v22 : v16;
    if (v29 != 0) {
        int32_t v31 = v27 - b;
        int32_t v32 = i32(self + 4);
        int32_t v33 = i32(self + 0x10);
        int32_t v34 = v27 * 2;
        int32_t v35 = canvas::target();
        for (;;) {
            int32_t v36 = v23 - c;
            int32_t v39 = i32(v35 + 0x10);
            int32_t v50 = v27;
            int32_t v54 = i32(v35 + 4);
            int32_t v60 = v54 + (v23 * v39 + v39 + v34);
            int32_t v62 = v32 + (v33 * ((v36 + (int32_t)((uint32_t)v36 >> 0x1F)) >> 1) + ((v31 + (int32_t)((uint32_t)v31 >> 0x1F)) >> 1) * 2);
            int32_t v63 = v54 + (v39 * v23 + v34);
            if (v50 >= v30) {
                v23 += 2;
            } else {
                int32_t v64 = v23 + 2;
                for (;;) {
                    int32_t v65 = u16(v62);
                    v50 += 2;
                    v62 += 2;
                    i16(v63) = v65;
                    i16(v63 + 2) = v65;
                    i16(v60) = v65;
                    v63 += 4;
                    i16(v60 + 2) = v65;
                    v60 += 4;
                    if (v50 >= v30) {
                        v23 = v64;
                        break;
                    }
                }
            }
            v29 = v23 < v26;
            v35 = canvas::target();
            if (v29 == 0) break;
        }
    }
    return ret(v29);
}
DECOMP_PORT(003428B8, 0)

// gxPasteHalf
static void decomp_00342A00(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v181;
    int32_t v19;
    int32_t v20;
    int32_t v21;
    int32_t v22;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v29;
    int32_t v156;
    int32_t v31;
    int32_t v157;
    int32_t v158;
    int32_t v34;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v164;
    int32_t v166;
    int32_t v170;
    int32_t v171;
    int32_t v172;
    int32_t v45;
    int32_t v173;
    int32_t v47;
    int32_t v174;
    int32_t v177;
    int32_t v178;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    int32_t v54;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    int32_t v179;
    int32_t v59;
    int32_t v60;
    int32_t v61;
    int32_t v62;
    int32_t v64;
    int32_t v91;
    int32_t v92;
    int32_t v94;
    int32_t v122;
    int32_t v123;
    int32_t v124;
    int32_t v126;
    v19 = canvas::target();
    v20 = i8(self);
    v21 = i32(v19 + 0x14);
    v22 = i32(v19 + 0x18);
    v24 = i32(v19 + 8);
    v25 = i32(v19 + 0x1C);
    v26 = v21 < b ? v21 : b;
    v27 = i32(v19 + 0xC);
    v28 = v22 < c;
    v29 = i32(v19 + 0x20);
    v31 = v28 != 0 ? v22 : c;
    v34 = (v25 >= v24 ? v24 : v25) - v26;
    v36 = (v29 >= v27 ? v27 : v29) - v31;
    if (v20 != 3) {
        if (v20 != 5) return tail(frame, f_00331DF0, 0x427FA8 /* "gxPasteHalf: got unexpected format %d" */, v20, v27, v28, v36, v24, 3, v19);
        v156 = i32(v19 + 0x10);
        v157 = v34 * 4;
        v158 = i32(self + 0x10);
        v164 = v156 - v157;
        v166 = i32(self + 4);
        v51 = (v164 + (int32_t)((uint32_t)v164 >> 0x1F)) >> 1;
        v170 = i32(v19 + 4) + (v156 * v31 + v26 * 4);
        v171 = v166 + v158;
        if (v34 > 0) {
            v51 *= 4;
            if (v36 > 0) {
                v172 = (v158 - v157) * 4;
                i32(frame.sp) = v51;
                for (;;) {
                    v173 = v36 - 1;
                    v174 = v34;
                    for (;;) {
                        v177 = i32(v166);
                        --v174;
                        v178 = i32(v166 + 4);
                        v179 = i32(v171);
                        v181 = i32(v171 + 4);
                        v166 += 8;
                        v171 += 8;
                        i32(v170) = ((int32_t)((uint32_t)((v177 & 0xFF) + (v181 & 0xFF) + ((v179 & 0xFF) + (v178 & 0xFF))) >> 2) << 0x18) | (int32_t)((uint32_t)((v177 & 0xFF00) + (v181 & 0xFF00) + ((v179 & 0xFF00) + (v178 & 0xFF00))) >> 0xA) | (((int32_t)((uint32_t)((v177 & 0xFF0000) + (v181 & 0xFF0000) + ((v179 & 0xFF0000) + (v178 & 0xFF0000))) >> 0x12) * 0x100) | ((int32_t)((uint32_t)((v177 & (int32_t)0xFF000000u) + (v181 & (int32_t)0xFF000000u) + ((v179 & (int32_t)0xFF000000u) + (v178 & (int32_t)0xFF000000u))) >> 0x1A) << 0x10));
                        v170 += 4;
                        if (v174 <= 0) {
                            v51 = i32(frame.sp);
                            v36 = v173;
                            v166 += v172;
                            v171 += v172;
                            v170 += v51;
                            if (v36 > 0) break;
                            return ret(v51);
                        }
                    }
                }
            }
        }
    } else {
        v37 = i32(v19 + 0x10);
        v38 = v34 * 2;
        v39 = i32(self + 0x10);
        v45 = v37 - v38;
        v47 = i32(self + 4);
        v51 = (v45 + (int32_t)((uint32_t)v45 >> 0x1F)) >> 1;
        v52 = i32(v19 + 4) + (v37 * v31 + v26 * 2);
        v53 = v47 + v39;
        if (v34 > 0) {
            v54 = (v39 - v38) * 2;
            if (v36 > 0) {
                v55 = v51 * 2;
                for (;;) {
                    v56 = v36 - 1;
                    v57 = v34;
                    if (v34 > 0 && (v34 & 1) == 0) {
                        v59 = u16(v47);
L342B8C:
                        for (;;) {
                            v57 -= 2;
                            v91 = u16(v47 + 2);
                            v92 = u16(v53);
                            v94 = u16(v53 + 2);
                            i16(v52) = (int32_t)((uint32_t)((v59 & 0x1F) + (v94 & 0x1F) + ((v92 & 0x1F) + (v91 & 0x1F))) >> 2) | (((int32_t)((uint32_t)((v59 & 0x7C00) + (v94 & 0x7C00) + ((v92 & 0x7C00) + (v91 & 0x7C00))) >> 0xC) * 0x400) | ((int32_t)((uint32_t)((v59 & 0x3E0) + (v94 & 0x3E0) + ((v92 & 0x3E0) + (v91 & 0x3E0))) >> 7) * 0x20));
                            v122 = u16(v47 + 4);
                            v123 = u16(v47 + 6);
                            v124 = u16(v53 + 4);
                            v126 = u16(v53 + 6);
                            v51 = ((int32_t)((uint32_t)((v122 & 0x7C00) + (v126 & 0x7C00) + ((v124 & 0x7C00) + (v123 & 0x7C00))) >> 0xC) * 0x400) | ((int32_t)((uint32_t)((v122 & 0x3E0) + (v126 & 0x3E0) + ((v124 & 0x3E0) + (v123 & 0x3E0))) >> 7) * 0x20);
                            v47 += 8;
                            v53 += 8;
                            i16(v52 + 2) = (int32_t)((uint32_t)((v122 & 0x1F) + (v126 & 0x1F) + ((v124 & 0x1F) + (v123 & 0x1F))) >> 2) | v51;
                            v52 += 4;
                            if (v57 > 0) goto L342B88;
                            break;
                        }
                    } else {
                        v60 = u16(v47);
                        v57 = v34 - 1;
                        v61 = u16(v47 + 2);
                        v62 = u16(v53);
                        v64 = u16(v53 + 2);
                        v51 = (v62 & 0x3E0) + (v61 & 0x3E0);
                        v47 += 4;
                        v53 += 4;
                        i16(v52) = (int32_t)((uint32_t)((v60 & 0x1F) + (v64 & 0x1F) + ((v62 & 0x1F) + (v61 & 0x1F))) >> 2) | (((int32_t)((uint32_t)((v60 & 0x7C00) + (v64 & 0x7C00) + ((v62 & 0x7C00) + (v61 & 0x7C00))) >> 0xC) * 0x400) | ((int32_t)((uint32_t)((v60 & 0x3E0) + (v64 & 0x3E0) + v51) >> 7) * 0x20));
                        v52 += 2;
                        if (v57 > 0) goto L342B88;
                    }
                    v36 = v56;
                    v47 += v54;
                    v53 += v54;
                    v52 += v55;
                    if (v36 > 0) continue;
                    break;
L342B88:
                    v59 = u16(v47);
                    goto L342B8C;
                }
            }
        }
    }
    return ret(v51);
}
DECOMP_PORT(00342A00, kDiffNoResult)

// CanvasPasteAlphaAdditive
static void decomp_00342E70(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v28;
    call(f_00335D08, 0x342EA8);
    int32_t v22 = u8(self);
    if (i8(self) != 5) {
        v28 = canvas::target();
    } else {
        int32_t v24 = canvas::target();
        v28 = canvas::target();
        if (i8(v24) == 5) {
            call(f_00345BE0, 0x342EF0, self, 0, 0, i32(self + 8), i32(self + 0xC), v24, b, c);
            return tail(frame, f_00335D00);
        }
    }
    call(f_00331DF0, 0x342F18, 0x427FD0 /* "unsupported gxPasteAlphaAdditive (%d -> %d)" */, (int8_t)v22, i8(v28));
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00342E70, kDiffNoResult)

// CanvasPasteUnswizzle
static void decomp_00342F40(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    int32_t v132;
    uint64_t v134;
    uint64_t v135;
    uint64_t v136;
    int32_t v21;
    int32_t v26;
    int32_t v32;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t v38;
    int32_t v39;
    int32_t v43;
    int32_t v50;
    int32_t v51;
    int32_t v52;
    int32_t v53;
    int32_t v56;
    int32_t v57;
    int32_t v58;
    int32_t v59;
    int32_t v60;
    int32_t v61;
    int32_t v62;
    int32_t v64;
    int32_t v66;
    int32_t v69;
    int32_t v77;
    int32_t v78;
    int32_t v79;
    int32_t v81;
    int32_t v82;
    int32_t v83;
    int32_t v86;
    uint64_t v88;
    uint64_t v89;
    uint64_t v90;
    int32_t v91;
    int32_t v100;
    int32_t v102;
    uint64_t v104;
    uint64_t v105;
    uint64_t v106;
    int32_t v108;
    int32_t v111;
    int32_t v117;
    uint64_t v119;
    uint64_t v120;
    uint64_t v121;
    int32_t v123;
    int32_t v126;
    call(f_00335D08, 0x342F84);
    v21 = u8(self);
    if ((uint32_t)(v21 - 5) >= (uint32_t)2) {
        v26 = canvas::target();
        if ((uint32_t)(u8(v26) - 5) >= (uint32_t)2) {
            v32 = i32(self + 0xC);
            v33 = i32(v26 + 0xC);
            v34 = 0;
            v35 = i32(v26 + 8);
            v38 = i32(self + 8);
            v39 = v33 >= v32 ? v32 : v33;
            v43 = v35 < v38 ? v35 : v38;
            v50 = -1 < v39 ? v39 : v39 + 0xF;
            v51 = (-1 < v43 ? v43 : v43 + 0xF) >> 4;
            v52 = v50 >> 4;
            v53 = ((-1 < v32 ? v32 : v32 + 0xF) >> 4) * 0x200;
            if (v51 > 0) {
                v56 = v53 * v34;
                for (;;) {
                    v57 = 0;
                    if (v52 <= 0) {
                        ++v34;
                    } else {
                        v58 = v34 + 1;
                        v59 = v34 * 0x20;
                        v60 = v57 * 0x200;
                        for (;;) {
                            v61 = 0;
                            v62 = v57 + 1;
                            v64 = v57 * 0x10;
                            for (;;) {
                                v66 = canvas::target();
                                v69 = v61 + 1;
                                v77 = i32(self + 4) + v60 + v56;
                                v78 = v60 + 0x20;
                                v79 = v61 + 2;
                                v81 = v60 + 0x40;
                                v82 = v61 + 3;
                                v83 = v60 + 0x60;
                                v86 = i32(v66 + 4) + (i32(v66 + 0x10) * (v64 + v61) + v59);
                                v61 += 4;
                                v88 = u64(v77 + 8);
                                v89 = u64(v77 + 0x10);
                                v90 = u64(v77 + 0x18);
                                u64(v86) = u64(v77);
                                u64(v86 + 8) = v88;
                                u64(v86 + 0x10) = v89;
                                u64(v86 + 0x18) = v90;
                                v60 += 0x80;
                                v91 = canvas::target();
                                v100 = i32(self + 4) + v78 + v56;
                                v102 = i32(v91 + 4) + (i32(v91 + 0x10) * (v64 + v69) + v59);
                                v104 = u64(v100 + 8);
                                v105 = u64(v100 + 0x10);
                                v106 = u64(v100 + 0x18);
                                u64(v102) = u64(v100);
                                u64(v102 + 8) = v104;
                                u64(v102 + 0x10) = v105;
                                u64(v102 + 0x18) = v106;
                                v108 = canvas::target();
                                v111 = i32(self + 4) + v81 + v56;
                                v117 = i32(v108 + 4) + (i32(v108 + 0x10) * (v64 + v79) + v59);
                                v119 = u64(v111 + 8);
                                v120 = u64(v111 + 0x10);
                                v121 = u64(v111 + 0x18);
                                u64(v117) = u64(v111);
                                u64(v117 + 8) = v119;
                                u64(v117 + 0x10) = v120;
                                u64(v117 + 0x18) = v121;
                                v123 = canvas::target();
                                v126 = i32(self + 4) + v83 + v56;
                                v132 = i32(v123 + 4) + (i32(v123 + 0x10) * (v64 + v82) + v59);
                                v134 = u64(v126 + 8);
                                v135 = u64(v126 + 0x10);
                                v136 = u64(v126 + 0x18);
                                u64(v132) = u64(v126);
                                u64(v132 + 8) = v134;
                                u64(v132 + 0x10) = v135;
                                u64(v132 + 0x18) = v136;
                                if (v61 >= 0x10) {
                                    v57 = v62;
                                    v60 = v57 * 0x200;
                                    if (v57 < v52) break;
                                    v34 = v58;
                                    goto L343230;
                                }
                            }
                        }
                    }
L343230:
                    v50 = v34 < v51;
                    v56 = v53 * v34;
                    if (v50 == 0) break;
                }
            }
            return ret(v50);
        }
    }
    return tail(frame, f_00331DF0, 0x428000 /* "gxps2/gfx: unsupported gxPasteUnswizzle (%d -> %d)" */, (int8_t)v21, i8(canvas::target()));
}
DECOMP_PORT(00342F40, kDiffNoResult)

// gxSetAlphaFrom
static void decomp_003432C0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v129;
    int32_t v134;
    int32_t v8;
    int32_t v15;
    int32_t v16;
    int32_t v20;
    int32_t v22;
    int32_t v26;
    int32_t v27;
    int32_t v28;
    int32_t v32;
    int32_t v37;
    int32_t v38;
    int32_t v46;
    int32_t v47;
    int32_t v49;
    int32_t v52;
    int32_t v61;
    int32_t v63;
    int32_t v64;
    int32_t v69;
    int32_t v76;
    int32_t v78;
    int32_t v80;
    int32_t v83;
    int32_t v85;
    int32_t v90;
    int32_t v97;
    int32_t v106;
    int32_t v107;
    int32_t v109;
    int32_t v114;
    int32_t v121;
    int32_t v124;
    int32_t v127;
    v8 = i8(self);
    if (v8 != 5) call(f_00331DF0, 0x3432EC, 0x428038 /* "gxSetAlphaFrom: So lame that I only do 8888 (and not %d)" */, v8);
    v15 = i32(self + 0x10);
    v16 = canvas::target();
    v20 = u8(v16);
    v22 = i32(v16 + 0x14);
    v26 = i32(v16 + 0x18);
    v27 = (uint32_t)(v20 - 5) < (uint32_t)2 ? 4 : 2;
    v28 = i32(v16 + 0x1C) - v22;
    v32 = i32(v16 + 0x10);
    v37 = v15 - v28 * 4;
    v38 = v22 * 4;
    v46 = (-1 < v37 ? v37 : v37 + 3) >> 2;
    v47 = v15 * v26 + v38;
    v49 = i32(self + 4) + v47;
    v52 = i32(v16 + 0x20) - v26;
    if ((uint32_t)(v20 - 2) >= (uint32_t)2) {
        v97 = (int8_t)v20;
        if (v97 != 5) {
            if (v97 != 4) return tail(frame, f_00331DF0, 0x4280B8 /* "gxSetAlphaFrom: Cannot handle dest format %d" */, v97, v46, v47, v52, v49, v16, v26);
            return tail(frame, f_00331DF0, 0x428078 /* "gxSetAlphaFrom: SetAlpha on format %d that has no alpha?" */, 4, v46, v47, v52, v49, v16, v26);
        }
        v106 = i32(v16 + 4) + (v32 * v26 + v38);
        for (;;) {
            v107 = v28;
            --v52;
            v109 = (0 - v107) & 3;
            if (v107 > 0) {
                if (v109 == 0) {
                    v121 = u8(v49 + 3);
                    goto L3435E4;
                }
                if (v109 < 3) {
                    v114 = i32(v49);
                    if (v109 < 2) {
                        v49 += 4;
                        if ((int32_t)((uint32_t)v114 >> 0x18) != 0) {
                            i32(v106) = i32(v106) | (int32_t)0x80000000u;
                        } else {
                            i32(v106) = 0;
                        }
                        v106 += 4;
                        --v107;
                        v114 = i32(v49);
                    }
                    v49 += 4;
                    if ((int32_t)((uint32_t)v114 >> 0x18) != 0) {
                        i32(v106) = i32(v106) | (int32_t)0x80000000u;
                    } else {
                        i32(v106) = 0;
                    }
                    v106 += 4;
                    --v107;
                }
            }
            v78 = (int32_t)((uint32_t)i32(v49) >> 0x18);
            v49 += 4;
            if (v78 != 0) {
                v78 = i32(v106) | (int32_t)0x80000000u;
                i32(v106) = v78;
            } else {
                i32(v106) = 0;
            }
            --v107;
            v106 += 4;
            if (v107 <= 0) goto L343678;
L3435E0:
            for (;;) {
                v121 = u8(v49 + 3);
                break;
            }
L3435E4:
            v124 = v49 + 4;
            if (v121 != 0) {
                i32(v106) = i32(v106) | (int32_t)0x80000000u;
            } else {
                i32(v106) = 0;
            }
            v127 = v106 + 4;
            v129 = v49 + 8;
            if (u8(v124 + 3) != 0) {
                i32(v127) = i32(v127) | (int32_t)0x80000000u;
            } else {
                i32(v127) = 0;
            }
            v134 = v49 + 0xC;
            if (u8(v129 + 3) != 0) {
                i32(v127 + 4) = i32(v127 + 4) | (int32_t)0x80000000u;
            } else {
                i32(v127 + 4) = 0;
            }
            v78 = u8(v134 + 3);
            v49 += 0x10;
            if (v78 != 0) {
                v78 = i32(v127 + 8) | (int32_t)0x80000000u;
                i32(v127 + 8) = v78;
            } else {
                i32(v127 + 8) = 0;
            }
            v107 -= 4;
            v106 = v127 + 0xC;
            if (v107 > 0) goto L3435E0;
L343678:
            v49 += v46 * 4;
            v106 += quotient(v32 - v28 * v27, v27) * 4;
            if (v52 <= 0) break;
        }
    } else {
        v61 = i32(v16 + 4) + (v32 * v26 + v22 * 2);
        for (;;) {
            --v52;
            v63 = (0 - v28) & 3;
            v64 = v28;
            if (v28 > 0) {
                if (v63 == 0) {
                    v76 = u8(v49 + 3);
                    goto L343454;
                }
                if (v63 < 3) {
                    v69 = i32(v49);
                    if (v63 < 2) {
                        v49 += 4;
                        if ((int32_t)((uint32_t)v69 >> 0x18) != 0) {
                            i16(v61) = u16(v61) | 0x8000;
                        } else {
                            i16(v61) = 0;
                        }
                        v61 += 2;
                        --v64;
                        v69 = i32(v49);
                    }
                    v49 += 4;
                    if ((int32_t)((uint32_t)v69 >> 0x18) != 0) {
                        i16(v61) = u16(v61) | 0x8000;
                    } else {
                        i16(v61) = 0;
                    }
                    v61 += 2;
                    --v64;
                }
            }
            v78 = (int32_t)((uint32_t)i32(v49) >> 0x18);
            v49 += 4;
            if (v78 != 0) {
                v78 = u16(v61) | 0x8000;
                i16(v61) = v78;
            } else {
                i16(v61) = 0;
            }
            --v64;
            v61 += 2;
            if (v64 <= 0) goto L3434E8;
L343450:
            for (;;) {
                v76 = u8(v49 + 3);
                break;
            }
L343454:
            v80 = v49 + 4;
            if (v76 != 0) {
                i16(v61) = u16(v61) | 0x8000;
            } else {
                i16(v61) = 0;
            }
            v83 = v61 + 2;
            v85 = v49 + 8;
            if (u8(v80 + 3) != 0) {
                i16(v83) = u16(v83) | 0x8000;
            } else {
                i16(v83) = 0;
            }
            v90 = v49 + 0xC;
            if (u8(v85 + 3) != 0) {
                i16(v83 + 2) = u16(v83 + 2) | 0x8000;
            } else {
                i16(v83 + 2) = 0;
            }
            v78 = u8(v90 + 3);
            v49 += 0x10;
            if (v78 != 0) {
                v78 = u16(v83 + 4) | 0x8000;
                i16(v83 + 4) = v78;
            } else {
                i16(v83 + 4) = 0;
            }
            v64 -= 4;
            v61 = v83 + 6;
            if (v64 > 0) goto L343450;
L3434E8:
            v49 += v46 * 4;
            v61 += quotient(v32 - v28 * v27, v27) * 2;
            if (v52 <= 0) break;
        }
    }
    return ret(v78);
}
DECOMP_PORT(003432C0, 0)

// Copy32To16Unswizzle
static void decomp_003436E0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v131;
    int32_t v132;
    int32_t v7;
    int32_t v9;
    int32_t v11;
    int32_t v13;
    int32_t v14;
    int32_t v15;
    int32_t v16;
    int32_t v141;
    int32_t v18;
    int32_t v19;
    int32_t v142;
    int32_t v144;
    int32_t v22;
    int32_t v23;
    int32_t v24;
    int32_t v25;
    int32_t v26;
    int32_t v29;
    int32_t v30;
    int32_t v34;
    int32_t v35;
    int32_t v36;
    int32_t v45;
    int32_t v46;
    int32_t v52;
    int32_t v53;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    int32_t v58;
    int32_t v59;
    int32_t v60;
    int32_t v61;
    int32_t v63;
    int32_t v66;
    int32_t v68;
    int32_t v69;
    int32_t v72;
    int32_t v73;
    int32_t v76;
    int32_t v78;
    int32_t v79;
    int32_t v82;
    int32_t v83;
    int32_t v86;
    int32_t v89;
    int32_t v91;
    int32_t v92;
    int32_t v95;
    int32_t v96;
    int32_t v99;
    int32_t v101;
    int32_t v106;
    int32_t v109;
    int32_t v114;
    v7 = 0;
    v9 = 0;
    v11 = 0;
    v13 = 0;
    v14 = canvas::target();
    v15 = i32(self + 8);
    v16 = i32(v14 + 0x14);
    v18 = i32(self + 0xC);
    if (v15 >= v16) {
        v19 = i32(v14 + 0x18);
        v22 = 0;
        if (v18 < v19) return ret(v22);
        v23 = i32(v14 + 0x1C);
        if (v23 > 0) {
            v24 = i32(v14 + 0x20);
            if (v24 > 0) {
                v25 = v9 < v19;
                if (v16 > 0) {
                    v11 = v16;
                    v15 -= v16;
                    v7 = v11;
                }
                if (v25 == 0) {
                    v26 = v7 + v15;
                } else {
                    v13 = v19;
                    v18 -= v19;
                    v9 = v13;
                    v26 = v7 + v15;
                }
                v29 = v26 - v23;
                if (v23 < v26) v15 -= v29;
                v30 = v9 + v18;
                if (v24 < v30) v18 -= v30 - v24;
                v22 = 0 < v18;
                if (v15 <= 0) goto L3437A8;
            }
        }
        v34 = v15 * 4;
        if (v22 == 0) return ret(v22);
        v35 = i32(self + 0x10);
        v36 = i32(v14 + 0x10);
        v45 = v35 - v34;
        v46 = v36 - v15 * 2;
        v52 = v11 * 4;
        v53 = v7 * 2;
        v55 = v35 * v13 + v52;
        v56 = i32(v14 + 4);
        v57 = v36 * v9 + v53;
        v58 = (v46 + (int32_t)((uint32_t)v46 >> 0x1F)) >> 1;
        v59 = i8(v14);
        v60 = (-1 < v45 ? v45 : v45 + 3) >> 2;
        v61 = i32(self + 4) + v55;
        v63 = v56 + v57;
        if (v59 != 3) {
            if (v59 != 4) {
                v22 = call(f_00331DF0, 0x343B00, 0x427F80 /* "Unsupported copy format: %d -> %d" */, i8(self), v59, v57, v55, v52, v53, v56);
                return ret(v22);
            }
            for (;;) {
                v106 = v15;
                v109 = (0 - v106) & 3;
                if (v106 > 0) {
                    if (v109 == 0) {
                        v131 = i32(v61);
                        goto L343A2C;
                    }
                    if (v109 < 3) {
                        v114 = i32(v61);
                        if (v109 < 2) {
                            --v106;
                            v61 += 4;
                            i16(v63) = (int32_t)((uint32_t)(v114 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v114 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v114 & 0xF8) >> 3);
                            v63 += 2;
                            v114 = i32(v61);
                        }
                        --v106;
                        v61 += 4;
                        i16(v63) = (int32_t)((uint32_t)(v114 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v114 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v114 & 0xF8) >> 3);
                        v63 += 2;
                    }
                }
                v132 = i32(v61);
                --v106;
                v61 += 4;
                i16(v63) = (int32_t)((uint32_t)(v132 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v132 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v132 & 0xF8) >> 3);
                v63 += 2;
                if (v106 <= 0) goto L343AD8;
L343A28:
                for (;;) {
                    v131 = i32(v61);
                    break;
                }
L343A2C:
                v106 -= 4;
                v141 = i32(v61 + 4);
                v142 = i32(v61 + 8);
                v144 = i32(v61 + 0xC);
                i16(v63) = (int32_t)((uint32_t)(v131 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v131 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v131 & 0xF8) >> 3);
                v61 += 0x10;
                i16(v63 + 2) = (int32_t)((uint32_t)(v141 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v141 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v141 & 0xF8) >> 3);
                i16(v63 + 4) = (int32_t)((uint32_t)(v142 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v142 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v142 & 0xF8) >> 3);
                i16(v63 + 6) = (int32_t)((uint32_t)(v144 & 0xF80000) >> 8) | (int32_t)((uint32_t)(v144 & 0xFC00) >> 5) | (int32_t)((uint32_t)(v144 & 0xF8) >> 3);
                v63 += 8;
                if (v106 > 0) goto L343A28;
L343AD8:
                v22 = v18 - 1;
                v61 += v60 * 4;
                v63 += v58 * 2;
                v18 = v22;
                if (v22 <= 0) return ret(v22);
            }
        } else {
            for (;;) {
                v66 = v15;
                if (v15 > 0 && (v15 & 1) == 0) {
                    v68 = i32(v61);
L343894:
                    for (;;) {
                        v79 = v61 + 4;
                        v82 = (int32_t)((uint32_t)v68 >> 6) & 0x3E0;
                        v83 = (int32_t)((uint32_t)(v68 & 0xFF) >> 3);
                        v86 = (int32_t)((uint32_t)v68 >> 9) & 0x7C00;
                        if ((int32_t)((uint32_t)v68 >> 0x18) == 0) {
                            v89 = v86 | v82 | v83;
                        } else {
                            v89 = v86 | v83 | (v82 | 0x8000);
                        }
                        v91 = i32(v79);
                        v61 += 8;
                        i16(v63) = v89;
                        v92 = v63 + 2;
                        v95 = (int32_t)((uint32_t)v91 >> 6) & 0x3E0;
                        v96 = (int32_t)((uint32_t)(v91 & 0xFF) >> 3);
                        v99 = (int32_t)((uint32_t)v91 >> 9) & 0x7C00;
                        if ((int32_t)((uint32_t)v91 >> 0x18) == 0) {
                            v22 = v99 | v95;
                            v101 = v22 | v96;
                        } else {
                            v22 = v95 | 0x8000;
                            v101 = v99 | v96 | v22;
                        }
                        i16(v92) = v101;
                        v66 -= 2;
                        v63 += 4;
                        if (v66 > 0) goto L343890;
                        break;
                    }
                } else {
                    v69 = i32(v61);
                    v61 += 4;
                    v72 = (int32_t)((uint32_t)v69 >> 6) & 0x3E0;
                    v73 = (int32_t)((uint32_t)(v69 & 0xFF) >> 3);
                    v76 = (int32_t)((uint32_t)v69 >> 9) & 0x7C00;
                    if ((int32_t)((uint32_t)v69 >> 0x18) == 0) {
                        v22 = v76 | v72;
                        v78 = v22 | v73;
                    } else {
                        v22 = v72 | 0x8000;
                        v78 = v76 | v73 | v22;
                    }
                    i16(v63) = v78;
                    --v66;
                    v63 += 2;
                    if (v66 > 0) goto L343890;
                }
                v61 += v60 * 4;
                --v18;
                v63 += v58 * 2;
                if (v18 > 0) continue;
                return ret(v22);
L343890:
                v68 = i32(v61);
                goto L343894;
            }
        }
    }
L3437A8:
    v22 = 0;
    return ret(v22);
}
DECOMP_PORT(003436E0, kDiffNoResult)

// CanvasBlend32
static void decomp_00343B20(void) {
    int32_t v115 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v12;
    int32_t v13;
    int32_t v15;
    int32_t v16;
    int32_t v20;
    int32_t v26;
    int32_t v28;
    int32_t i;
    int32_t v30;
    int32_t v31;
    int32_t v99;
    int32_t v100;
    int32_t v101;
    int32_t v102;
    int32_t v40;
    int32_t v41;
    int32_t v42;
    int32_t v43;
    int32_t v44;
    int32_t v106;
    int32_t v107;
    int32_t v47;
    int32_t v108;
    int32_t v54;
    v12 = i32(self + 0xC);
    v13 = 0;
    if (v12 > 0) {
        v15 = canvas::target();
        for (;;) {
            v16 = c + v13;
            v20 = 0;
            if (b >= i32(v15 + 0x14)) {
                if (v16 >= i32(v15 + 0x18) && b < i32(v15 + 0x1C)) v20 = v16 < i32(v15 + 0x20);
                v26 = canvas::target();
                if (v20 != 0) {
                    v28 = i32(self + 8);
                    i = 0;
                    v30 = i32(v26 + 0x10);
                    v31 = i32(v26 + 4);
                    v40 = v30 * v13 + v31;
                    v41 = v31 + (v30 * v16 + b * 4);
                    if (v13 < v28) {
                        v42 = v13 + 1;
                        for (;;) {
                            v43 = canvas::target();
                            v44 = b + i;
                            v47 = 0;
                            if (v44 >= i32(v43 + 0x14)) {
                                if (v16 >= i32(v43 + 0x18) && v44 < i32(v43 + 0x1C)) v47 = v16 < i32(v43 + 0x20);
                                if (v47 != 0) {
                                    v54 = i32(v40);
                                    v99 = (quotient((int32_t)((uint32_t)d >> 0x18) * (int32_t)((uint32_t)v54 >> 0x18), 0xFF) << 0x18) | (quotient((d & 0xFF) * (v54 & 0xFF), 0xFF) & 0xFF) | (((quotient(((int32_t)((uint32_t)d >> 8) & 0xFF) * ((int32_t)((uint32_t)v54 >> 8) & 0xFF), 0xFF) & 0xFF) * 0x100) | ((quotient(((int32_t)((uint32_t)d >> 0x10) & 0xFF) * ((int32_t)((uint32_t)v54 >> 0x10) & 0xFF), 0xFF) & 0xFF) << 0x10));
                                    v100 = (int32_t)((uint32_t)v99 >> 0x18);
                                    v101 = i32(v41);
                                    if (v100 != 0) {
                                        if (v100 != 0xFF) {
                                            v108 = laid_over((uint32_t)v99, v101);
                                            v99 = 0xFFFFFF;
                                            v107 = v101 & (int32_t)0xFF000000u;
                                            v106 = v108;
                                        } else {
                                            v106 = 0xFFFFFF;
                                            v107 = v101 & (int32_t)0xFF000000u;
                                        }
                                        v102 = (v106 & v99) | v107;
                                    } else {
                                        v102 = v101;
                                    }
                                    i32(v41) = v102;
                                    v28 = i32(self + 8);
                                }
                            }
                            ++i;
                            v41 += 4;
                            v40 += 4;
                            if (v13 >= v28) {
                                v12 = i32(self + 0xC);
                                goto L343D4C;
                            }
                        }
                    }
                }
            }
            v42 = v13 + 1;
L343D4C:
            v13 = v42;
            v115 = v13 < v12;
            v15 = canvas::target();
            if (v115 == 0) break;
        }
    }
    return ret(v115);
}
DECOMP_PORT(00343B20, kDiffNoResult)

// CanvasBlendZoomed32
static void decomp_00343D70(void) {
    int32_t v132 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v64;
    int32_t v71;
    int32_t v22;
    int32_t v26;
    int32_t v28;
    int32_t v29;
    int32_t v31;
    int32_t v32;
    int32_t v36;
    int32_t v42;
    int32_t v123;
    int32_t v44;
    int32_t v45;
    int32_t v46;
    int32_t v47;
    int32_t v124;
    int32_t v116;
    int32_t v117;
    int32_t v118;
    int32_t v119;
    int32_t v56;
    int32_t v57;
    int32_t v125;
    int32_t v59;
    int32_t v60;
    int32_t v61;
    v22 = i32(self + 0xC);
    v26 = to_int(1.0f / x1 + 0.5f);
    v28 = to_int(1.0f / x0 + 0.5f);
    v29 = 0;
    if (v22 > 0) {
        v31 = canvas::target();
        for (;;) {
            v32 = c + v29;
            v36 = 0;
            if (b >= i32(v31 + 0x14)) {
                if (v32 >= i32(v31 + 0x18) && b < i32(v31 + 0x1C)) v36 = v32 < i32(v31 + 0x20);
                v42 = canvas::target();
                if (v36 != 0) {
                    v44 = i32(self + 8);
                    v45 = 0;
                    v46 = i32(v42 + 0x10);
                    v47 = i32(v42 + 4);
                    v56 = v46 * v29 + v47;
                    v57 = v47 + (v46 * v32 + b * 4);
                    if (v29 < v44) {
                        v59 = v29 + v26;
                        for (;;) {
                            v60 = canvas::target();
                            v61 = b + v45;
                            v64 = 0;
                            if (v61 >= i32(v60 + 0x14)) {
                                if (v32 >= i32(v60 + 0x18) && v61 < i32(v60 + 0x1C)) v64 = v32 < i32(v60 + 0x20);
                                if (v64 != 0) {
                                    v71 = i32(v56);
                                    v116 = (quotient((int32_t)((uint32_t)d >> 0x18) * (int32_t)((uint32_t)v71 >> 0x18), 0xFF) << 0x18) | (quotient((d & 0xFF) * (v71 & 0xFF), 0xFF) & 0xFF) | (((quotient(((int32_t)((uint32_t)d >> 8) & 0xFF) * ((int32_t)((uint32_t)v71 >> 8) & 0xFF), 0xFF) & 0xFF) * 0x100) | ((quotient(((int32_t)((uint32_t)d >> 0x10) & 0xFF) * ((int32_t)((uint32_t)v71 >> 0x10) & 0xFF), 0xFF) & 0xFF) << 0x10));
                                    v117 = (int32_t)((uint32_t)v116 >> 0x18);
                                    v118 = i32(v57);
                                    if (v117 != 0) {
                                        if (v117 != 0xFF) {
                                            v125 = laid_over((uint32_t)v116, v118);
                                            v116 = 0xFFFFFF;
                                            v124 = v118 & (int32_t)0xFF000000u;
                                            v123 = v125;
                                        } else {
                                            v123 = 0xFFFFFF;
                                            v124 = v118 & (int32_t)0xFF000000u;
                                        }
                                        v119 = (v123 & v116) | v124;
                                    } else {
                                        v119 = v118;
                                    }
                                    i32(v57) = v119;
                                    v44 = i32(self + 8);
                                }
                            }
                            v45 += v28;
                            v57 += 4;
                            v56 += v28 * 4;
                            if (v29 >= v44) {
                                v22 = i32(self + 0xC);
                                goto L343FD4;
                            }
                        }
                    }
                }
            }
            v59 = v29 + v26;
L343FD4:
            v29 = v59;
            v132 = v29 < v22;
            v31 = canvas::target();
            if (v132 == 0) break;
        }
    }
    return ret(v132);
}
DECOMP_PORT(00343D70, kDiffNoResult)

// CanvasBlend
static void decomp_00344000(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    call(f_00335D08, 0x344040);
    if ((uint32_t)(canvas::format(canvas::target()) - 5) < (uint32_t)2 && (uint32_t)(u8(self) - 5) < (uint32_t)2) {
        call(f_00343B20, 0x344098, self, b, c, d);
    } else {
        call(f_00331DF0, 0x344080, 0x4280E8 /* "gxBlend: 16-bit canvas support not implemented" */);
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00344000, 0)

// CanvasBlendZoomed
static void decomp_003440C8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    call(f_00335D08, 0x344118);
    if ((uint32_t)(canvas::format(canvas::target()) - 5) < (uint32_t)2 && (uint32_t)(u8(self) - 5) < (uint32_t)2) {
        call(f_00343D70, 0x344178, self, b, c, d, x0, x1);
    } else {
        call(f_00331DF0, 0x344158, 0x4280E8 /* "gxBlend: 16-bit canvas support not implemented" */);
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(003440C8, 0)

// CanvasTextureCopy
static void decomp_003441B0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    call(f_00335D08, 0x344220);
    int32_t v42 = canvas::target();
    if ((uint32_t)(canvas::format(v42) - 5) < (uint32_t)2) {
        call(f_00344420, 0x344298, self, v42, b, c, d, e, f, x0, x1, x2, x3);
    } else {
        call(f_00344410, 0x344268);
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(003441B0, kDiffNoResult)

// CanvasTextureBlend
static void decomp_003442E0(void) {
    Frame frame(0xA0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    call(f_00335D08, 0x344350);
    int32_t v42 = canvas::target();
    if ((uint32_t)(canvas::format(v42) - 5) < (uint32_t)2) {
        call(f_00344748, 0x3443C8, self, v42, b, c, d, e, f, x0, x1, x2, x3);
    } else {
        call(f_00344738, 0x344398);
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(003442E0, 0)

// TextureCopy16Missing
static void decomp_00344410(void) {
    return tail(f_00331DF0, 0x428118 /* "tex_copy_16 not implemented" */);
}
DECOMP_PORT(00344410, kDiffNoResult)

// TextureCopy32
static void decomp_00344420(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t f = arg(5);
    const int32_t g = arg(6);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    Num r8;
    Num r75;
    Num r76;
    int32_t v86;
    int32_t v88;
    int32_t v90;
    int32_t v95;
    int32_t v96;
    Num r35;
    Num r38;
    int32_t v102;
    int32_t v103;
    int32_t v104;
    Num r44;
    int32_t v45;
    int32_t v46;
    Num r47;
    int32_t v109;
    int32_t v110;
    int32_t v50;
    int32_t v111;
    Num r52;
    int32_t v58;
    Num r59;
    int32_t v60;
    int32_t v63;
    r8 = x2 - x0;
    if (c == e) {
        r35 = r8;
    } else {
        r35 = r8 / to_float(e - c);
    }
    r38 = x3 - x1;
    if (d == f) {
        r44 = r38;
    } else {
        r44 = r38 / to_float(f - d);
    }
    v45 = d;
    v46 = f < v45;
    r47 = x1;
    if (v46 == 0) {
        i32(frame.sp) = c * 4;
        for (;;) {
            v50 = c;
            r52 = x0;
            v58 = i32(b + 4) + (i32(frame.sp) + i32(b + 0x10) * v45);
            if (e < v50) {
                r59 = r47 + r44;
                ++v45;
            } else {
                r59 = r47 + r44;
                v60 = v45 + 1;
                for (;;) {
                    v63 = 0;
                    if (v50 >= i32(b + 0x14)) {
                        if (v45 >= i32(b + 0x18) && v50 < i32(b + 0x1C)) v63 = v45 < i32(b + 0x20);
                        if (v63 != 0) {
                            r75 = r52 * to_float(i32(self));
                            r76 = r47 * to_float(i32(self + 4));
                            if ((u8(self + 0xC) & 0xF0) != 0) {
                                v86 = -1;
                            } else {
                                i32(frame.sp + 0x10) = f;
                                v86 = call(f_003594E8, 0x344594, self, to_int(r75), to_int(r76), 0);
                                f = i32(frame.sp + 0x10);
                            }
                            v88 = (int32_t)((uint32_t)g >> 0x18);
                            if (v88 != 0) {
                                if (v88 != 0xFF) {
                                    v95 = v86 & (int32_t)0xFF000000u;
                                    v96 = laid_over((uint32_t)g, v86) & 0xFFFFFF;
                                } else {
                                    v95 = v86 & (int32_t)0xFF000000u;
                                    v96 = g & 0xFFFFFF;
                                }
                                v90 = v96 | v95;
                            } else {
                                v90 = v86;
                            }
                            v102 = (int32_t)((uint32_t)v90 >> 0x18);
                            v103 = i32(v58);
                            if (v102 != 0) {
                                if (v102 != 0xFF) {
                                    v111 = laid_over((uint32_t)v90, v103);
                                    v90 = 0xFFFFFF;
                                    v110 = v103 & (int32_t)0xFF000000u;
                                    v109 = v111;
                                } else {
                                    v109 = 0xFFFFFF;
                                    v110 = v103 & (int32_t)0xFF000000u;
                                }
                                v104 = (v109 & v90) | v110;
                            } else {
                                v104 = v103;
                            }
                            i32(v58) = v104;
                            ++v50;
                            goto L3446C0;
                        }
                    }
                    ++v50;
L3446C0:
                    r52 += r35;
                    v58 += 4;
                    if (e < v50) {
                        v45 = v60;
                        break;
                    }
                }
            }
            v46 = f < v45;
            r47 = r59;
            if (v46 != 0) break;
        }
    }
    return ret(v46);
}
DECOMP_PORT(00344420, kDiffNoResult)

// TextureBlend16Missing
static void decomp_00344738(void) {
    return tail(f_00331DF0, 0x428138 /* "tex_blend_16 not implemented" */);
}
DECOMP_PORT(00344738, kDiffNoResult)

// TextureBlend32
static void decomp_00344748(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    int32_t v64;
    int32_t v3;
    int32_t v135;
    int32_t v136;
    int32_t v137;
    Num r10;
    int32_t v138;
    Num r76;
    Num r77;
    int32_t v87;
    Num r37;
    Num r40;
    Num r45;
    int32_t v46;
    int32_t v47;
    Num r48;
    int32_t v51;
    Num r53;
    int32_t v59;
    Num r60;
    int32_t v61;
    v3 = f;
    r10 = x2 - x0;
    if (c == e) {
        r37 = r10;
    } else {
        r37 = r10 / to_float(e - c);
    }
    r40 = x3 - x1;
    if (d == v3) {
        r45 = r40;
    } else {
        r45 = r40 / to_float(v3 - d);
    }
    v46 = d;
    v47 = v3 < v46;
    r48 = x1;
    if (v47 == 0) {
        i32(frame.sp) = c * 4;
        for (;;) {
            v51 = c;
            r53 = x0;
            v59 = i32(b + 4) + (i32(frame.sp) + i32(b + 0x10) * v46);
            if (e < v51) {
                r60 = r48 + r45;
                ++v46;
            } else {
                r60 = r48 + r45;
                v61 = v46 + 1;
                for (;;) {
                    v64 = 0;
                    if (v51 >= i32(b + 0x14)) {
                        if (v46 >= i32(b + 0x18) && v51 < i32(b + 0x1C)) v64 = v46 < i32(b + 0x20);
                        if (v64 != 0) {
                            r76 = r53 * to_float(i32(self));
                            r77 = r48 * to_float(i32(self + 4));
                            if ((u8(self + 0xC) & 0xF0) != 0) {
                                v87 = -1;
                            } else {
                                i32(frame.sp + 0x10) = v3;
                                v87 = call(f_003594E8, 0x3448BC, self, to_int(r76), to_int(r77), 0);
                                v3 = i32(frame.sp + 0x10);
                            }
                            v135 = (quotient((int32_t)((uint32_t)g >> 0x18) * (int32_t)((uint32_t)v87 >> 0x18), 0xFF) << 0x18) | (quotient((g & 0xFF) * (v87 & 0xFF), 0xFF) & 0xFF) | (((quotient(((int32_t)((uint32_t)g >> 8) & 0xFF) * ((int32_t)((uint32_t)v87 >> 8) & 0xFF), 0xFF) & 0xFF) * 0x100) | ((quotient(((int32_t)((uint32_t)g >> 0x10) & 0xFF) * ((int32_t)((uint32_t)v87 >> 0x10) & 0xFF), 0xFF) & 0xFF) << 0x10));
                            v136 = (int32_t)((uint32_t)v135 >> 0x18);
                            v137 = i32(v59);
                            if (v136 != 0) {
                                if (v136 != 0xFF) {
                                    v138 = (laid_over((uint32_t)v135, v137) & 0xFFFFFF) | (v137 & (int32_t)0xFF000000u);
                                } else {
                                    v138 = (v135 & 0xFFFFFF) | (v137 & (int32_t)0xFF000000u);
                                }
                            } else {
                                v138 = v137;
                            }
                            i32(v59) = v138;
                            ++v51;
                            goto L3449E8;
                        }
                    }
                    ++v51;
L3449E8:
                    r53 += r37;
                    v59 += 4;
                    if (e < v51) {
                        v46 = v61;
                        break;
                    }
                }
            }
            v47 = v3 < v46;
            r48 = r60;
            if (v47 != 0) break;
        }
    }
    return ret(v47);
}
DECOMP_PORT(00344748, kDiffNoResult)

// Zoom16
static void decomp_00344A60(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v130;
    int32_t v131;
    int32_t v133;
    int32_t v135;
    int32_t v136;
    int32_t v138;
    int32_t v147;
    int32_t v42;
    Num r45;
    int32_t v47;
    int32_t v48;
    int32_t v54;
    int32_t v59;
    int32_t v61;
    int32_t v62;
    int32_t v64;
    int32_t v70;
    int32_t v71;
    int32_t v73;
    int32_t v76;
    int32_t v82;
    int32_t v85;
    int32_t v86;
    int32_t v92;
    int32_t v93;
    int32_t v106;
    int32_t v114;
    int32_t i;
    int32_t v118;
    int32_t v119;
    i32(frame.sp) = c;
    i32(frame.sp + 4) = call(f_003A3BC8, 0x344AD4, Num(1.0f / x0 * 65536.0f));
    i32(frame.sp + 8) = call(f_003A3BC8, 0x344AE0, Num(1.0f / x1 * 65536.0f));
    v42 = canvas::target();
    r45 = f32(self + 0xC);
    v47 = i32(v42 + 0x14);
    v48 = i32(v42 + 0x18);
    v54 = b < v47 ? v47 - b : 0;
    v59 = i32(v42 + 0x1C);
    v61 = b + v54;
    v62 = to_int(to_float(i32(self + 8)) * x0) - v54;
    v64 = i32(frame.sp) >= v48 ? 0 : v48 - i32(frame.sp);
    i32(frame.sp + 0xC) = v64;
    i32(frame.sp + 0x10) = to_int(to_float(bits_of(r45)) * x1) - v64;
    if (v59 < v61 + v62) v62 = v59 - b - v54;
    v70 = i32(frame.sp + 0xC);
    v71 = i32(frame.sp + 0x10);
    v73 = i32(v42 + 0x20);
    v76 = i32(frame.sp);
    if (v73 < i32(frame.sp) + v70 + v71) i32(frame.sp + 0x10) = v73 - v76 - v70;
    v82 = i8(v42);
    v85 = i32(frame.sp + 0xC) * i32(frame.sp + 8);
    v86 = i8(self);
    if (v82 != 3) {
        if (v82 != 4) {
            call(f_00331DF0, 0x344C68, 0x428158 /* "Unsupported destination format: %x" */, v82, v71, v42, v59, v76);
            v92 = 0x350000;
        } else {
            if (v86 == 3) {
                v92 = 0x350000;
                v93 = 0x348FC8;
                goto L344C70;
            }
            if (v86 < 4) {
                v92 = 0x350000;
                if (v86 != 1) {
                    v93 = v92 - 0x78D8;
                    goto L344C70;
                }
                v92 = 0x350000;
                v93 = 0x348F98;
                goto L344C70;
            }
            v92 = 0x350000;
            if (v86 == v82) {
                v92 = 0x350000;
                goto L344C40;
            }
        }
        v93 = v92 - 0x78D8;
        goto L344C70;
    }
    if (v86 != v82) {
        if (v86 >= 4) {
            v92 = 0x350000;
            if (v86 != 4) {
                v93 = v92 - 0x78D8;
                goto L344C70;
            }
            v92 = 0x350000;
            v93 = 0x348FF0;
            goto L344C70;
        }
        v92 = 0x350000;
        if (v86 != 1) {
            v93 = v92 - 0x78D8;
            goto L344C70;
        }
        v92 = 0x350000;
        v93 = 0x348F70;
        goto L344C70;
    }
    v92 = 0x350000;
L344C40:
    v93 = v92 - 0x78D0;
L344C70:
    v106 = 0;
    if (i32(frame.sp + 0x10) > 0) {
        i32(frame.sp + 0x18) = v61 * 2;
        i32(frame.sp + 0x14) = v54 * i32(frame.sp + 4);
        for (;;) {
            v114 = i32(self + 0x10);
            i = 0;
            v118 = (int32_t)((uint32_t)v85 >> 0x10);
            v119 = canvas::target();
            v130 = i32(self + 4);
            v131 = i32(frame.sp + 0x14);
            v133 = i32(v119 + 4) + (i32(frame.sp + 0x18) + i32(v119 + 0x10) * (v106 + i32(frame.sp) + i32(frame.sp + 0xC)));
            if (v62 <= 0) {
                v135 = v85 + i32(frame.sp + 8);
                v136 = v106 + 1;
                v147 = i32(frame.sp + 0x10);
            } else {
                v135 = v85 + i32(frame.sp + 8);
                v136 = v106 + 1;
                for (;;) {
                    v138 = (int32_t)((uint32_t)v131 >> 0x10);
                    ++i;
                    v131 += i32(frame.sp + 4);
                    i16(v133) = call_at(v93, 0x344D10, u16(v138 * 2 + (v130 + v114 * v118)));
                    v133 += 2;
                    if (i >= v62) {
                        v147 = i32(frame.sp + 0x10);
                        break;
                    }
                }
            }
            v106 = v136;
            v92 = v106 < v147;
            v85 = v135;
            if (v92 == 0) break;
        }
    }
    return ret(v92);
}
DECOMP_PORT(00344A60, 0)

// Zoom32
static void decomp_00344D88(void) {
    Frame frame(0xE0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v138;
    int32_t v126;
    int32_t v125;
    i32(frame.sp) = c;
    i32(frame.sp + 4) = call(f_003A3BC8, 0x344E00, Num(1.0f / x0 * 65536.0f));
    i32(frame.sp + 8) = call(f_003A3BC8, 0x344E0C, Num(1.0f / x1 * 65536.0f));
    int32_t v43 = canvas::target();
    int32_t v48 = canvas::clip_left(v43);
    int32_t v49 = canvas::clip_top(v43);
    int32_t v55 = b < v48 ? v48 - b : 0;
    int32_t v60 = canvas::clip_right(v43);
    int32_t v62 = b + v55;
    int32_t v63 = to_int(to_float(i32(self + 8)) * x0) - v55;
    int32_t v65 = i32(frame.sp) < v49 ? v49 - i32(frame.sp) : 0;
    i32(frame.sp + 0xC) = to_int(to_float(i32(self + 0xC)) * x1) - v65;
    if (v60 < v62 + v63) v63 = v60 - b - v55;
    int32_t v73 = canvas::clip_bottom(v43);
    int32_t v76 = i32(frame.sp);
    if (v73 < i32(frame.sp) + v65 + i32(frame.sp + 0xC)) i32(frame.sp + 0xC) = v73 - v76 - v65;
    int32_t v79 = i32(frame.sp + 8);
    int32_t v81 = i8(v43);
    int32_t v84 = v65 * v79;
    i32(frame.sp + 0x10) = 0;
    if (v81 != 4) {
        if (v81 != 3) {
            call(f_00331DF0, 0x344F0C, 0x428180 /* "zoom32: can't convert %d to %d" */, i8(self), v81, v43, v60, v79);
        } else {
            i32(frame.sp + 0x10) = 0x349048;
        }
    } else {
        i32(frame.sp + 0x10) = 0x349020;
    }
    int32_t v96 = i32(frame.sp + 0xC);
    int32_t v97 = 0;
    if (v96 > 0) {
        i32(frame.sp + 0x18) = v62 * 2;
        i32(frame.sp + 0x14) = v55 * i32(frame.sp + 4);
        for (;;) {
            int32_t v103 = i32(self + 0x10);
            int32_t v105 = (int32_t)((uint32_t)v84 >> 0x10);
            int32_t v106 = canvas::target();
            int32_t i = 0;
            int32_t v120 = i32(self + 4);
            int32_t v121 = i32(frame.sp + 0x14);
            int32_t v123 = canvas::points(v106) + (i32(frame.sp + 0x18) + canvas::row_bytes(v106) * (v97 + i32(frame.sp) + v65));
            if (v63 <= 0) {
                v125 = v84 + i32(frame.sp + 8);
                v126 = v97 + 1;
                v138 = i32(frame.sp + 0xC);
            } else {
                v125 = v84 + i32(frame.sp + 8);
                v126 = v97 + 1;
                for (;;) {
                    int32_t v128 = (int32_t)((uint32_t)v121 >> 0x10);
                    int32_t v130 = i32(frame.sp + 0x10);
                    v121 += i32(frame.sp + 4);
                    ++i;
                    i16(v123) = call_at(v130, 0x344FAC, i32(v128 * 4 + (v120 + v103 * v105)), kKeep, v130);
                    v123 += 2;
                    if (i >= v63) {
                        v138 = i32(frame.sp + 0xC);
                        break;
                    }
                }
            }
            v97 = v126;
            v96 = v97 < v138;
            v84 = v125;
            if (v96 == 0) break;
        }
    }
    return ret(v96);
}
DECOMP_PORT(00344D88, 0)

// Zoom8
static void decomp_00345028(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v100;
    int32_t v30 = call(f_003A3BC8, 0x34508C, Num(1.0f / x0 * 65536.0f));
    int32_t v35 = call(f_003A3BC8, 0x345098, Num(1.0f / x1 * 65536.0f));
    int32_t v41 = canvas::target();
    int32_t v46 = canvas::clip_left(v41);
    int32_t v48 = canvas::clip_top(v41);
    int32_t v55 = b < v46 ? v46 - b : 0;
    int32_t v56 = canvas::clip_right(v41);
    Num r57 = bits(to_int(to_float(i32(self + 0xC)) * x1));
    int32_t v59 = b + v55;
    int32_t v61 = to_int(to_float(i32(self + 8)) * x0) - v55;
    int32_t v63 = c < v48 ? v48 - c : 0;
    int32_t v66 = bits_of(r57) - v63;
    if (v56 < v59 + v61) v61 = v56 - b - v55;
    int32_t v68 = canvas::clip_bottom(v41);
    int32_t v73 = v68 - c;
    if (v68 < c + v63 + v66) v66 = v73 - v63;
    int32_t v76 = v63 * v35;
    int32_t v77 = 0;
    if (v66 > 0) {
        int32_t v78 = i32(self + 4);
        for (;;) {
            int32_t v79 = canvas::target();
            int32_t v82 = (int32_t)((uint32_t)v76 >> 0x10);
            int32_t v88 = v55 * v30;
            int32_t v89 = i32(self + 0x10);
            int32_t i = 0;
            int32_t v98 = canvas::points(v79) + (canvas::row_bytes(v79) * (v77 + c + v63) + v59 * 4);
            if (v61 <= 0) {
                v100 = v76 + v35;
                ++v77;
            } else {
                v100 = v76 + v35;
                int32_t v101 = v77 + 1;
                for (;;) {
                    int32_t v102 = (int32_t)((uint32_t)v88 >> 0x10);
                    ++i;
                    v88 += v30;
                    i32(v98) = i32(v102 * 4 + (v89 * v82 + v78));
                    v98 += 4;
                    if (i >= v61) {
                        v77 = v101;
                        break;
                    }
                }
            }
            v73 = v77 < v66;
            v76 = v100;
            if (v73 == 0) break;
        }
    }
    return ret_f(r57, v73);
}
DECOMP_PORT(00345028, kDiffFloatRet)

// CanvasZoom
static void decomp_00345210(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    int32_t v14;
    int32_t v3 = u8(self);
    if ((uint32_t)(v3 - 5) < (uint32_t)2) {
        v14 = v3 << 0x18;
    } else {
        v14 = v3 << 0x18;
        if ((uint32_t)(canvas::format(canvas::target()) - 5) >= (uint32_t)2) return tail(f_00344A60, self, b, c, x0, x1);
    }
    int32_t v25 = canvas::target();
    if (v14 >> 0x18 == 5) {
        int32_t v27 = canvas::format(canvas::target());
        if ((uint32_t)(v27 - 5) >= (uint32_t)2) return tail(f_00344D88, self, b, c, x0, x1);
        v25 = canvas::target();
        if ((int8_t)v27 == 5) return tail(f_00345028, self, b, c, x0, x1);
    }
    return tail(f_00331DF0, 0x4281A0 /* "Can't zoom from %d -> %d" */, (int8_t)v3, i8(v25), b, 0x3E0000, x0, x1);
}
DECOMP_PORT(00345210, 0)

// AlphaCopy16To16
static void decomp_003452B8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t g = arg(6);
    int32_t h = arg(7);
    int32_t v23;
    int32_t v3 = b;
    int32_t v8 = d - v3;
    int32_t v11 = i32(f + 0x14);
    int32_t v17 = e - c;
    if (g + v8 >= v11) {
        int32_t v18 = i32(f + 0x18);
        v23 = 0;
        if (h + v17 < v18) return ret(v23);
        int32_t v24 = i32(f + 0x1C);
        v23 = 0;
        if (g >= v24) return ret(v23);
        int32_t v27 = i32(f + 0x20);
        int32_t v30 = g < v11;
        if (h < v27) {
            int32_t v32 = v11 - g;
            if (v30 != 0) {
                v8 -= v32;
                g = v11;
                v3 += v32;
            }
            int32_t v35 = v18 - h;
            if (h < v18) {
                v17 -= v35;
                h = v18;
                c += v35;
            }
            int32_t v36 = g + v8;
            if (v24 < v36) v8 -= v36 - v24;
            int32_t v40 = h + v17;
            if (v27 < v40) v17 -= v40 - v27;
            v23 = 0 < v17;
            if (v8 > 0) {
                int32_t v44 = v8 * 2;
                if (v23 == 0) return ret(v23);
                int32_t v45 = i32(self + 0x10);
                int32_t v46 = i32(f + 0x10);
                int32_t v51 = g * 2;
                int32_t v55 = v45 - v44;
                int32_t v56 = v46 - v44;
                int32_t v59 = (int32_t)((uint32_t)v56 >> 0x1F);
                int32_t v60 = v45 * c + v3 * 2;
                int32_t v65 = (v56 + v59) >> 1;
                int32_t v66 = i8(f);
                int32_t v67 = (v55 + (int32_t)((uint32_t)v55 >> 0x1F)) >> 1;
                int32_t v68 = i32(self + 4) + v60;
                int32_t v70 = i32(f + 4) + (v46 * h + v51);
                if (v66 != 3) {
                    if (v66 != 4) {
                        v23 = call(f_00331DF0, 0x3455A0, 0x4281C0 /* "unsupported alpha blit format" */, v65, v60, v59, v51, v66, v70, v68);
                        return ret(v23);
                    }
                    for (;;) {
                        int32_t v132 = v8;
                        for (;;) {
                            int32_t v134 = u16(v68);
                            --v132;
                            int32_t v135 = u16(v70);
                            v68 += 2;
                            int32_t v136 = (int32_t)((uint32_t)v134 >> 0xC);
                            int32_t v139 = 0xF - v136;
                            i16(v70) = (int32_t)((uint32_t)((int32_t)((uint32_t)(((v135 * 8) & 0xFF) * v139 + ((v134 * 0x10) & 0xFF) * v136) / (uint32_t)0xF) & 0xF8) >> 3) | ((((int32_t)((uint32_t)((int32_t)((uint32_t)v135 >> 0xB) * 8 * v139 + ((int32_t)((uint32_t)v134 >> 4) & 0xF0) * v136) / (uint32_t)0xF) & 0xF8) * 0x100) | (((int32_t)((uint32_t)(((int32_t)((uint32_t)v135 >> 3) & 0xFC) * v139 + (v134 & 0xF0) * v136) / (uint32_t)0xF) & 0xFC) * 8));
                            v70 += 2;
                            if (v132 <= 0) {
                                v23 = v17 - 1;
                                v68 += v67 * 2;
                                v70 += v65 * 2;
                                v17 = v23;
                                if (v23 > 0) break;
                                return ret(v23);
                            }
                        }
                    }
                } else {
                    for (;;) {
                        int32_t v73 = v8;
                        for (;;) {
                            int32_t v75 = u16(v68);
                            --v73;
                            int32_t v76 = u16(v70);
                            v68 += 2;
                            int32_t v77 = (int32_t)((uint32_t)v75 >> 0xC);
                            int32_t v80 = 0xF - v77;
                            v23 = (int32_t)((uint32_t)((int32_t)((uint32_t)(((v76 * 8) & 0xFF) * v80 + ((v75 * 0x10) & 0xFF) * v77) / (uint32_t)0xF) & 0xFF) >> 3) | ((((int32_t)((uint32_t)(((int32_t)((uint32_t)v76 >> 7) & 0xF8) * v80 + ((int32_t)((uint32_t)v75 >> 4) & 0xF0) * v77) / (uint32_t)0xF) * 0x80) & 0x7C00) | (((int32_t)((uint32_t)(((int32_t)((uint32_t)v76 >> 2) & 0xF8) * v80 + (v75 & 0xF0) * v77) / (uint32_t)0xF) * 4) & 0x3E0));
                            i16(v70) = v23;
                            v70 += 2;
                            if (v73 <= 0) {
                                v68 += v67 * 2;
                                --v17;
                                v70 += v65 * 2;
                                if (v17 > 0) break;
                                return ret(v23);
                            }
                        }
                    }
                }
            }
        }
    }
    v23 = 0;
    return ret(v23);
}
DECOMP_PORT(003452B8, kDiffNoResult)

// AlphaCopy32To16
static void decomp_003455B0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    int32_t h = arg(7);
    int32_t v51;
    int32_t v3 = b;
    int32_t v9 = d - v3;
    int32_t v12 = g;
    int32_t v14 = c;
    int32_t v16 = i32(f + 0x14);
    int32_t v21 = e - v14;
    if (v12 + v9 >= v16) {
        int32_t v22 = i32(f + 0x18);
        if (h + v21 < v22) {
            v51 = v9 * 4;
            return ret(v51);
        }
        int32_t v28 = i32(f + 0x1C);
        if (v12 >= v28) {
            v51 = v9 * 4;
            return ret(v51);
        }
        int32_t v32 = i32(f + 0x20);
        int32_t v35 = v12 < v16;
        if (h < v32) {
            int32_t v37 = v16 - v12;
            if (v35 != 0) {
                v9 -= v37;
                v12 = v16;
                v3 += v37;
            }
            int32_t v40 = v22 - h;
            if (h < v22) {
                v21 -= v40;
                h = v22;
                v14 += v40;
            }
            int32_t v41 = v12 + v9;
            if (v28 < v41) v9 -= v41 - v28;
            int32_t v45 = h + v21;
            if (v32 < v45) v21 -= v45 - v32;
            int32_t v49 = 0 < v21;
            if (v9 > 0) {
                v51 = v9 * 4;
                if (v49 == 0) return ret(v51);
                int32_t v52 = i32(self + 0x10);
                int32_t v53 = i32(f + 0x10);
                int32_t v62 = v52 - v51;
                int32_t v64 = v53 - v9 * 2;
                int32_t v69 = v53 * h + v12 * 2;
                int32_t v71 = i32(f + 4);
                int32_t v72 = (int32_t)((uint32_t)v64 >> 0x1F);
                int32_t v73 = v52 * v14 + v3 * 4;
                int32_t v75 = (-1 < v62 ? v62 : v62 + 3) >> 2;
                int32_t v76 = i8(f);
                int32_t v77 = (v64 + v72) >> 1;
                int32_t v78 = i32(self + 4) + v73;
                int32_t v80 = v71 + v69;
                if (v76 != 3) {
                    if (v76 != 4) {
                        v51 = call(f_00331DF0, 0x3458C8, 0x4281C0 /* "unsupported alpha blit format" */, v62, v72, v69, v73, v76, v80, v71);
                        return ret(v51);
                    }
                    for (;;) {
                        int32_t v142 = v9;
                        for (;;) {
                            int32_t v146 = u16(v80);
                            --v142;
                            int32_t v147 = i32(v78);
                            int32_t v150 = (int32_t)((uint32_t)v147 >> 0x18);
                            int32_t v156 = 0xFF - v150;
                            v78 += 4;
                            i16(v80) = (int32_t)((uint32_t)((((((v146 * 8) & -8) + 1) & 0xFF) * v156 + (v147 & 0xFF) * v150) * 0x10101) >> 0x1B) | (((int32_t)((uint32_t)(((((int32_t)((uint32_t)v146 >> 8) & 0xF8) | 1) * v156 + ((int32_t)((uint32_t)v147 >> 0x10) & 0xFF) * v150) * 0x10101) >> 0x10) & 0xF800) | ((int32_t)((uint32_t)(((((int32_t)((uint32_t)v146 >> 3) & 0xFC) | 1) * v156 + ((int32_t)((uint32_t)v147 >> 8) & 0xFF) * v150) * 0x10101) >> 0x15) & 0x7E0));
                            v80 += 2;
                            if (v142 <= 0) {
                                v51 = v21 - 1;
                                v78 += v75 * 4;
                                v80 += v77 * 2;
                                v21 = v51;
                                if (v51 > 0) break;
                                return ret(v51);
                            }
                        }
                    }
                } else {
                    for (;;) {
                        int32_t v83 = v9;
                        for (;;) {
                            int32_t v85 = u16(v80);
                            --v83;
                            int32_t v86 = i32(v78);
                            int32_t v89 = (int32_t)((uint32_t)v86 >> 0x18);
                            int32_t v91 = 0xFF - v89;
                            v78 += 4;
                            v51 = (int32_t)((uint32_t)((int32_t)((uint32_t)(((v85 * 8) & 0xFF) * v91 + (v86 & 0xFF) * v89) / (uint32_t)0xFF) & 0xFF) >> 3) | ((((int32_t)((uint32_t)(((int32_t)((uint32_t)v85 >> 7) & 0xF8) * v91 + ((int32_t)((uint32_t)v86 >> 0x10) & 0xFF) * v89) / (uint32_t)0xFF) * 0x80) & 0x7C00) | (((int32_t)((uint32_t)(((int32_t)((uint32_t)v85 >> 2) & 0xF8) * v91 + ((int32_t)((uint32_t)v86 >> 8) & 0xFF) * v89) / (uint32_t)0xFF) * 4) & 0x3E0));
                            i16(v80) = v51;
                            v80 += 2;
                            if (v83 <= 0) {
                                v78 += v75 * 4;
                                --v21;
                                v80 += v77 * 2;
                                if (v21 > 0) break;
                                return ret(v51);
                            }
                        }
                    }
                }
            }
        }
    }
    v51 = v9 * 4;
    return ret(v51);
}
DECOMP_PORT(003455B0, kDiffNoResult)

// AlphaCopy16To32
static void decomp_003458E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t g = arg(6);
    int32_t h = arg(7);
    int32_t v3;
    int32_t v8;
    int32_t v11;
    int32_t v17;
    int32_t v18;
    int32_t v23;
    int32_t v24;
    int32_t v27;
    int32_t v30;
    int32_t v32;
    int32_t v35;
    int32_t v36;
    int32_t v40;
    int32_t v45;
    int32_t v46;
    int32_t v47;
    int32_t v53;
    int32_t v57;
    int32_t v75;
    int32_t v76;
    int32_t v79;
    int32_t v81;
    int32_t v82;
    int32_t v83;
    int32_t v84;
    int32_t v85;
    int32_t v86;
    int32_t v89;
    int32_t v90;
    int32_t v91;
    int32_t v92;
    int32_t v93;
    int32_t v96;
    int32_t v97;
    int32_t v98;
    int32_t v99;
    int32_t v100;
    int32_t v101;
    v3 = b;
    v8 = d - v3;
    v11 = i32(f + 0x14);
    v17 = e - c;
    if (g + v8 >= v11) {
        v18 = i32(f + 0x18);
        v23 = 0;
        if (h + v17 < v18) return ret(v23);
        v24 = i32(f + 0x1C);
        v23 = 0;
        if (g >= v24) return ret(v23);
        v27 = i32(f + 0x20);
        v30 = g < v11;
        if (h < v27) {
            v32 = v11 - g;
            if (v30 != 0) {
                v8 -= v32;
                g = v11;
                v3 += v32;
            }
            v35 = v18 - h;
            if (h < v18) {
                v17 -= v35;
                h = v18;
                c += v35;
            }
            v36 = g + v8;
            if (v24 < v36) v8 -= v36 - v24;
            v40 = h + v17;
            if (v27 < v40) v17 -= v40 - v27;
            v23 = 0 < v17;
            if (v8 > 0) {
                if (v23 == 0) return ret(v23);
                v45 = i32(f + 0x10);
                v46 = v8 * 4;
                v47 = i32(self + 0x10);
                v53 = v45 - v46;
                v57 = v47 - v46;
                v75 = i32(self + 4) + (v47 * c + v3 * 4);
                v76 = i32(f + 4) + (v45 * h + g * 4);
                for (;;) {
                    v79 = v8;
                    if (v79 > 0 && (v79 & 1) == 0) {
                        v81 = i32(v75);
L345AC4:
                        for (;;) {
                            v89 = v75 + 4;
                            v90 = (int32_t)((uint32_t)v81 >> 0x18);
                            v91 = i32(v76);
                            if (v90 != 0) {
                                if (v90 != 0xFF) {
                                    v92 = v91 & (int32_t)0xFF000000u;
                                    v93 = laid_over((uint32_t)v81, v91) & 0xFFFFFF;
                                } else {
                                    v92 = v81 & 0xFFFFFF;
                                    v93 = v91 & (int32_t)0xFF000000u;
                                }
                                v91 = v93 | v92;
                            }
                            i32(v76) = v91;
                            v96 = v76 + 4;
                            v97 = i32(v76 + 4);
                            v98 = i32(v89);
                            v99 = (int32_t)((uint32_t)v98 >> 0x18);
                            v75 += 8;
                            if (v99 != 0) {
                                if (v99 != 0xFF) {
                                    v100 = v97 & (int32_t)0xFF000000u;
                                    v101 = laid_over((uint32_t)v98, v97) & 0xFFFFFF;
                                } else {
                                    v100 = v98 & 0xFFFFFF;
                                    v101 = v97 & (int32_t)0xFF000000u;
                                }
                                v97 = v101 | v100;
                            }
                            i32(v96) = v97;
                            v79 -= 2;
                            v76 += 8;
                            if (v79 > 0) goto L345AC0;
                            break;
                        }
                    } else {
                        v82 = i32(v75);
                        v83 = i32(v76);
                        v84 = (int32_t)((uint32_t)v82 >> 0x18);
                        v75 += 4;
                        if (v84 != 0) {
                            if (v84 != 0xFF) {
                                v85 = v83 & (int32_t)0xFF000000u;
                                v86 = laid_over((uint32_t)v82, v83) & 0xFFFFFF;
                            } else {
                                v85 = v82 & 0xFFFFFF;
                                v86 = v83 & (int32_t)0xFF000000u;
                            }
                            v83 = v86 | v85;
                        }
                        i32(v76) = v83;
                        --v79;
                        v76 += 4;
                        if (v79 > 0) goto L345AC0;
                    }
                    v23 = v17 - 1;
                    v75 += ((-1 < v57 ? v57 : v57 + 3) >> 2) * 4;
                    v76 += ((-1 < v53 ? v53 : v53 + 3) >> 2) * 4;
                    v17 = v23;
                    if (v23 > 0) continue;
                    return ret(v23);
L345AC0:
                    v81 = i32(v75);
                    goto L345AC4;
                }
            }
        }
    }
    v23 = 0;
    return ret(v23);
}
DECOMP_PORT(003458E0, kDiffNoResult)

// AlphaCopy32To32
static void decomp_00345BE0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    int32_t g = arg(6);
    int32_t h = arg(7);
    int32_t v24;
    int32_t v82;
    int32_t v85;
    int32_t v86;
    int32_t v3 = b;
    int32_t v9 = d - v3;
    int32_t v14 = i32(f + 0x14);
    int32_t v18 = e - c;
    if (g + v9 >= v14) {
        int32_t v19 = i32(f + 0x18);
        v24 = 0;
        if (h + v18 < v19) return ret(v24);
        int32_t v25 = i32(f + 0x1C);
        v24 = 0;
        if (g >= v25) return ret(v24);
        int32_t v28 = i32(f + 0x20);
        int32_t v31 = g < v14;
        if (h < v28) {
            int32_t v33 = v14 - g;
            if (v31 != 0) {
                v9 -= v33;
                g = v14;
                v3 += v33;
            }
            int32_t v36 = v19 - h;
            if (h < v19) {
                v18 -= v36;
                h = v19;
                c += v36;
            }
            int32_t v37 = g + v9;
            if (v25 < v37) v9 -= v37 - v25;
            int32_t v41 = h + v18;
            if (v28 < v41) v18 -= v41 - v28;
            v24 = 0 < v18;
            if (v9 > 0) {
                int32_t v45 = v9 * 4;
                if (v24 == 0) return ret(v24);
                int32_t v46 = i32(f + 0x10);
                int32_t v47 = i32(self + 0x10);
                int32_t v53 = v46 - v45;
                int32_t v57 = v47 - v45;
                int32_t v75 = i32(self + 4) + (v47 * c + v3 * 4);
                int32_t v76 = i32(f + 4) + (v46 * h + g * 4);
                for (;;) {
                    int32_t v78 = v9;
                    for (;;) {
                        int32_t v79 = i32(v75);
                        int32_t v80 = i32(v76);
                        int32_t v81 = (int32_t)((uint32_t)v79 >> 0x18);
                        v75 += 4;
                        if (v81 != 0) {
                            if (v81 != 0xFF) {
                                int32_t v87 = 0xFF - v81;
                                int32_t v115 = (int32_t)((uint32_t)(((int32_t)((uint32_t)v80 >> 0x10) & 0xFF) * v87 + ((int32_t)((uint32_t)v79 >> 0x10) & 0xFF) * 0xFF) >> 8) & 0xFF;
                                int32_t v120 = (int32_t)((uint32_t)(((int32_t)((uint32_t)v80 >> 8) & 0xFF) * v87 + ((int32_t)((uint32_t)v79 >> 8) & 0xFF) * 0xFF) >> 8) & 0xFF;
                                int32_t v121 = (int32_t)((uint32_t)((v80 & 0xFF) * v87 + (v79 & 0xFF) * 0xFF) >> 8) & 0xFF;
                                v86 = ((int32_t)((uint32_t)v80 >> 0x18) << 0x18) | ((v121 + (int32_t)((uint32_t)v121 >> 7)) & 0xFF);
                                v85 = (((v120 + (int32_t)((uint32_t)v120 >> 7)) & 0xFF) * 0x100) | (((v115 + (int32_t)((uint32_t)v115 >> 7)) & 0xFF) << 0x10);
                            } else {
                                v85 = v79 & 0xFFFFFF;
                                v86 = v80 & (int32_t)0xFF000000u;
                            }
                            v82 = v86 | v85;
                        } else {
                            v82 = v80;
                        }
                        i32(v76) = v82;
                        --v78;
                        v76 += 4;
                        if (v78 <= 0) {
                            v24 = v18 - 1;
                            v75 += ((-1 < v57 ? v57 : v57 + 3) >> 2) * 4;
                            v76 += ((-1 < v53 ? v53 : v53 + 3) >> 2) * 4;
                            v18 = v24;
                            if (v24 > 0) break;
                            return ret(v24);
                        }
                    }
                }
            }
        }
    }
    v24 = 0;
    return ret(v24);
}
DECOMP_PORT(00345BE0, kDiffNoResult)

// CanvasLine
static void decomp_00345E40(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    call(f_00335D08, 0x345E9C);
    int32_t v31 = c - self;
    int32_t v32 = d - b;
    if (v31 == 0) {
        if (v32 != 0) {
            int32_t v36 = b;
            int32_t v37 = b < d ? 1 : -1;
            if (v37 * v36 < v37 * d) {
                int32_t v46 = canvas::target();
                for (;;) {
                    if ((u8(v46 + 1) & 4) != 0) {
                        v36 += v37;
                    } else {
                        int32_t v49 = u8(v46);
                        if ((uint32_t)(v49 - 5) < (uint32_t)2) {
                            int32_t v60 = (int8_t)v49;
                            if (v60 != 5) {
                                call(f_00331DF0, 0x345F48, 0x427E80 /* "gxPoint: bad format %d" */, v60);
                                v36 += v37;
                            } else {
                                call(f_00348A70, 0x345F38, self, v36, e);
                                v36 += v37;
                            }
                        } else {
                            call(f_00348B20, 0x345F0C, self, v36, e);
                            v36 += v37;
                        }
                    }
                    v46 = canvas::target();
                    if (v37 * v36 >= v37 * d) break;
                }
            }
        }
        return tail(frame, f_00335D00);
    }
    if (v32 == 0) {
        int32_t v102 = self;
        int32_t v103 = self < c ? 1 : -1;
        if (v103 * v102 < v103 * c) {
            int32_t v112 = canvas::target();
            for (;;) {
                if ((u8(v112 + 1) & 4) != 0) {
                    v102 += v103;
                } else {
                    int32_t v115 = u8(v112);
                    int32_t v119 = v102;
                    if ((uint32_t)(v115 - 5) < (uint32_t)2) {
                        int32_t v126 = (int8_t)v115;
                        if (v126 != 5) {
                            call(f_00331DF0, 0x346048, 0x427E80 /* "gxPoint: bad format %d" */, v126);
                            v102 += v103;
                        } else {
                            call(f_00348A70, 0x346038, v102, b, e);
                            v102 += v103;
                        }
                    } else {
                        call(f_00348B20, 0x34600C, v119, b, e);
                        v102 += v103;
                    }
                }
                v112 = canvas::target();
                if (v103 * v102 >= v103 * c) break;
            }
        }
        return tail(frame, f_00335D00);
    }
    int32_t v165 = v31;
    if (v31 < 0) v165 = 0 - v165;
    int32_t v166 = v32;
    if (v32 < 0) v166 = 0 - v166;
    if (v165 >= v166) {
        int32_t v217 = self < c ? 1 : -1;
        int32_t v222 = self;
        Num r224 = to_float(b);
        if (v222 != c) {
            for (;;) {
                int32_t v228 = canvas::target();
                int32_t v230 = to_int(r224);
                if ((canvas::flags(v228) & 4) != 0) {
                    v222 += v217;
                } else {
                    int32_t v233 = canvas::format(v228);
                    if ((uint32_t)(v233 - 5) < (uint32_t)2) {
                        int32_t v244 = (int8_t)v233;
                        if (v244 != 5) {
                            call(f_00331DF0, 0x34627C, 0x427E80 /* "gxPoint: bad format %d" */, v244);
                            v222 += v217;
                        } else {
                            call(f_00348A70, 0x34626C, v222, v230, e);
                            v222 += v217;
                        }
                    } else {
                        call(f_00348B20, 0x346240, v222, v230, e);
                        v222 += v217;
                    }
                }
                r224 += to_float(v217) * to_float(v32) / to_float(v31);
                if (v222 == c) break;
            }
        }
    } else {
        int32_t v173 = b < d ? 1 : -1;
        int32_t v178 = b;
        Num r180 = to_float(self);
        Num r182 = to_float(v173) * to_float(v31) / to_float(v32);
        if (b != d) {
            int32_t v184 = canvas::target();
            for (;;) {
                int32_t v186 = to_int(r180);
                if ((u8(v184 + 1) & 4) != 0) {
                    r180 += r182;
                } else {
                    int32_t v189 = u8(v184);
                    int32_t v193 = v178;
                    if ((uint32_t)(v189 - 5) < (uint32_t)2) {
                        int32_t v199 = (int8_t)v189;
                        if (v199 != 5) {
                            call(f_00331DF0, 0x346190, 0x427E80 /* "gxPoint: bad format %d" */, v199);
                            r180 += r182;
                        } else {
                            call(f_00348A70, 0x346180, v186, v178, e);
                            r180 += r182;
                        }
                    } else {
                        call(f_00348B20, 0x346158, v186, v193, e);
                        r180 += r182;
                    }
                }
                v178 += v173;
                v184 = canvas::target();
                if (v178 == d) break;
            }
        }
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00345E40, 0)

// A line in a picture, dot by dot: brush, from x, y to x, y.
// CanvasLineOfStamps
static void decomp_003462D0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v29;
    int32_t v23 = i8(e);
    if (v23 != 1 && v23 != 5) {
        v29 = 0x342778;
    } else {
        v29 = 0x342830;
    }
    call(f_00335D08, 0x346354);
    int32_t v38 = c - self;
    int32_t v39 = d - b;
    if (v38 == 0) {
        if (v39 != 0) {
            int32_t v43 = b;
            int32_t v44 = b < d ? 1 : -1;
            int32_t v47 = v44 * d;
            if (v44 * v43 < v47) {
                int32_t v53 = v43;
                for (;;) {
                    v43 += v44;
                    call_at(v29, 0x3463A0, e, self, v53);
                    v53 = v43;
                    if (v44 * v43 >= v47) break;
                }
            }
        }
        return tail(frame, f_00335D00);
    }
    if (v39 == 0) {
        int32_t v86 = self;
        int32_t v87 = self < c ? 1 : -1;
        int32_t v90 = v87 * c;
        if (v87 * v86 < v90) {
            int32_t v96 = v86;
            for (;;) {
                v86 += v87;
                call_at(v29, 0x346438, e, v96, b);
                v96 = v86;
                if (v87 * v86 >= v90) break;
            }
        }
        return tail(frame, f_00335D00);
    }
    int32_t v126 = v38;
    if (v38 < 0) v126 = 0 - v126;
    int32_t v127 = v39;
    if (v39 < 0) v127 = 0 - v127;
    if (v126 >= v127) {
        int32_t v159 = self < c ? 1 : -1;
        int32_t v164 = self;
        Num r166 = to_float(b);
        if (v164 != c) {
            for (;;) {
                Num r169 = bits(to_int(r166));
                int32_t v171 = v164;
                v164 += v159;
                r166 += to_float(v159) * to_float(v39) / to_float(v38);
                call_at(v29, 0x34659C, e, v171, bits_of(r169));
                if (v164 == c) break;
            }
        }
    } else {
        int32_t v134 = b < d ? 1 : -1;
        int32_t v139 = b;
        Num r141 = to_float(self);
        if (b != d) {
            for (;;) {
                Num r144 = bits(to_int(r141));
                int32_t v146 = v139;
                r141 += to_float(v134) * to_float(v38) / to_float(v39);
                v139 += v134;
                call_at(v29, 0x34651C, e, bits_of(r144), v146);
                if (v139 == d) break;
            }
        }
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(003462D0, 0)

// CanvasLineBlend
static void decomp_003465E8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    call(f_00335D08, 0x346638);
    int32_t v27 = c - self;
    int32_t v28 = d - b;
    if (v27 == 0) {
        if (v28 != 0) {
            int32_t v32 = b;
            int32_t v33 = b < d ? 1 : -1;
            int32_t v36 = v33 * d;
            if (v33 * v32 < v36) {
                int32_t v42 = v32;
                for (;;) {
                    call(f_0033FA80, 0x346680, self, v42);
                    v32 += v33;
                    v42 = v32;
                    if (v33 * v32 >= v36) break;
                }
            }
        }
        return tail(frame, f_00335D00);
    }
    if (v28 == 0) {
        int32_t v71 = self;
        int32_t v72 = self < c ? 1 : -1;
        int32_t v75 = v72 * c;
        if (v72 * v71 < v75) {
            int32_t v81 = v71;
            for (;;) {
                call(f_0033FA80, 0x346708, v81, b);
                v71 += v72;
                v81 = v71;
                if (v72 * v71 >= v75) break;
            }
        }
        return tail(frame, f_00335D00);
    }
    int32_t v107 = v27;
    if (v27 < 0) v107 = 0 - v107;
    int32_t v108 = v28;
    if (v28 < 0) v108 = 0 - v108;
    if (v107 >= v108) {
        int32_t v138 = self < c ? 1 : -1;
        int32_t v143 = self;
        Num r145 = to_float(b);
        if (v143 != c) {
            for (;;) {
                Num r148 = bits(to_int(r145));
                int32_t v150 = v143;
                v143 += v138;
                r145 += to_float(v138) * to_float(v28) / to_float(v27);
                call(f_0033FA80, 0x346858, v150, bits_of(r148));
                if (v143 == c) break;
            }
        }
    } else {
        int32_t v115 = b < d ? 1 : -1;
        int32_t v120 = b;
        Num r122 = to_float(self);
        if (b != d) {
            for (;;) {
                Num r125 = bits(to_int(r122));
                int32_t v127 = v120;
                r122 += to_float(v115) * to_float(v27) / to_float(v28);
                v120 += v115;
                call(f_0033FA80, 0x3467E0, bits_of(r125), v127);
                if (v120 == d) break;
            }
        }
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(003465E8, kDiffNoResult)

// CanvasCircle
static void decomp_003468A0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v21 = b;
    int32_t v23 = c;
    int32_t v27 = self;
    call(f_00335D08, 0x346900);
    int32_t v31 = v23 + b;
    int32_t v32 = 0 - v23;
    i32(frame.sp + 4) = 1 - v23;
    i32(frame.sp + 0x10) = v32 + b;
    i32(frame.sp) = 0;
    i32(frame.sp + 8) = v32 + self;
    i32(frame.sp + 0xC) = v23 + self;
    i32(frame.sp + 0x14) = v21;
    i32(frame.sp + 0x18) = v27;
    for (;;) {
        int32_t v39 = canvas::target();
        if ((canvas::flags(v39) & 4) == 0) {
            int32_t v43 = canvas::format(v39);
            int32_t v47 = v27;
            if ((uint32_t)(v43 - 5) < (uint32_t)2) {
                int32_t v54 = (int8_t)v43;
                if (v54 != 5) {
                    call(f_00331DF0, 0x3469B0, 0x427E80 /* "gxPoint: bad format %d" */, v54);
                } else {
                    call(f_00348A70, 0x3469A0, v47, v31, d);
                }
            } else {
                call(f_00348B20, 0x346978, v47, v31, d);
            }
        }
        int32_t v65 = canvas::target();
        int32_t v68 = i32(frame.sp + 0x18);
        if ((canvas::flags(v65) & 4) == 0) {
            int32_t v69 = canvas::format(v65);
            if ((uint32_t)(v69 - 5) < (uint32_t)2) {
                int32_t v81 = (int8_t)v69;
                int32_t v83 = i32(frame.sp + 0x18);
                if (v81 != 5) {
                    call(f_00331DF0, 0x346A24, 0x427E80 /* "gxPoint: bad format %d" */, v81);
                } else {
                    call(f_00348A70, 0x346A14, v83, v31, d);
                }
            } else {
                call(f_00348B20, 0x3469EC, v68, v31, d);
            }
        }
        int32_t v93 = canvas::target();
        int32_t v96 = i32(frame.sp + 0x10);
        if ((canvas::flags(v93) & 4) == 0) {
            int32_t v97 = canvas::format(v93);
            int32_t v101 = v27;
            if ((uint32_t)(v97 - 5) < (uint32_t)2) {
                int32_t v109 = (int8_t)v97;
                if (v109 != 5) {
                    call(f_00331DF0, 0x346A98, 0x427E80 /* "gxPoint: bad format %d" */, v109);
                } else {
                    call(f_00348A70, 0x346A88, v101, i32(frame.sp + 0x10), d);
                }
            } else {
                call(f_00348B20, 0x346A60, v101, v96, d);
            }
        }
        int32_t v120 = canvas::target();
        if ((canvas::flags(v120) & 4) == 0) {
            int32_t v125 = canvas::format(v120);
            if ((uint32_t)(v125 - 5) < (uint32_t)2) {
                int32_t v136 = (int8_t)v125;
                if (v136 != 5) {
                    call(f_00331DF0, 0x346B0C, 0x427E80 /* "gxPoint: bad format %d" */, v136);
                } else {
                    call(f_00348A70, 0x346AFC, v68, v96, d);
                }
            } else {
                call(f_00348B20, 0x346AD4, v68, v96, d);
            }
        }
        int32_t v147 = i32(frame.sp + 0xC);
        int32_t v148 = canvas::target();
        int32_t v151 = v21;
        if ((canvas::flags(v148) & 4) == 0) {
            int32_t v152 = canvas::format(v148);
            if ((uint32_t)(v152 - 5) < (uint32_t)2) {
                int32_t v164 = (int8_t)v152;
                int32_t v166 = i32(frame.sp + 0xC);
                if (v164 != 5) {
                    call(f_00331DF0, 0x346B84, 0x427E80 /* "gxPoint: bad format %d" */, v164);
                } else {
                    call(f_00348A70, 0x346B74, v166, v21, d);
                }
            } else {
                call(f_00348B20, 0x346B4C, v147, v21, d);
            }
        }
        int32_t v176 = canvas::target();
        int32_t v179 = i32(frame.sp + 8);
        if ((canvas::flags(v176) & 4) == 0) {
            int32_t v180 = canvas::format(v176);
            if ((uint32_t)(v180 - 5) < (uint32_t)2) {
                int32_t v192 = (int8_t)v180;
                int32_t v194 = i32(frame.sp + 8);
                if (v192 != 5) {
                    call(f_00331DF0, 0x346BF8, 0x427E80 /* "gxPoint: bad format %d" */, v192);
                } else {
                    call(f_00348A70, 0x346BE8, v194, v151, d);
                }
            } else {
                call(f_00348B20, 0x346BC0, v179, v151, d);
            }
        }
        int32_t v204 = canvas::target();
        int32_t v207 = i32(frame.sp + 0x14);
        if ((canvas::flags(v204) & 4) == 0) {
            int32_t v208 = canvas::format(v204);
            if ((uint32_t)(v208 - 5) < (uint32_t)2) {
                int32_t v220 = (int8_t)v208;
                if (v220 != 5) {
                    call(f_00331DF0, 0x346C6C, 0x427E80 /* "gxPoint: bad format %d" */, v220);
                } else {
                    call(f_00348A70, 0x346C5C, v147, i32(frame.sp + 0x14), d);
                }
            } else {
                call(f_00348B20, 0x346C34, v147, v207, d);
            }
        }
        int32_t v231 = canvas::target();
        int32_t v235 = i32(frame.sp + 0x14);
        if ((canvas::flags(v231) & 4) == 0) {
            int32_t v236 = canvas::format(v231);
            if ((uint32_t)(v236 - 5) < (uint32_t)2) {
                int32_t v247 = (int8_t)v236;
                if (v247 != 5) {
                    call(f_00331DF0, 0x346CE0, 0x427E80 /* "gxPoint: bad format %d" */, v247);
                    v235 = i32(frame.sp + 0x14);
                } else {
                    call(f_00348A70, 0x346CD0, v179, v207, d);
                    v235 = i32(frame.sp + 0x14);
                }
            } else {
                call(f_00348B20, 0x346CA8, v179, v207, d);
                v235 = i32(frame.sp + 0x14);
            }
        }
        ++v21;
        ++v27;
        int32_t v260 = i32(frame.sp);
        i32(frame.sp + 0x14) = v235 - 1;
        int32_t v263 = i32(frame.sp + 4);
        i32(frame.sp + 0x18) = i32(frame.sp + 0x18) - 1;
        i32(frame.sp) = v260 + 1;
        if (v263 >= 0) {
            --v23;
            --v31;
            i32(frame.sp + 8) = i32(frame.sp + 8) + 1;
            i32(frame.sp + 4) = i32(frame.sp + 4) + (i32(frame.sp) - v23) * 2 + 1;
            i32(frame.sp + 0x10) = i32(frame.sp + 0x10) + 1;
            i32(frame.sp + 0xC) = i32(frame.sp + 0xC) - 1;
        } else {
            i32(frame.sp + 4) = v263 + v260 * 2 + 3;
        }
        if (v23 < i32(frame.sp)) return tail(frame, f_00335D00);
    }
}
DECOMP_PORT(003468A0, 0)

// CanvasFlipUpDown
static void decomp_00346DC0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00335D08, 0x346DE8);
    int32_t v14 = u8(self);
    int32_t v18 = 0;
    if ((uint32_t)(v14 - 5) < (uint32_t)2) {
        if ((int8_t)v14 == 5) {
            int32_t v49 = i32(self + 0xC);
            int32_t v50 = 0;
            if (v49 > 0) {
                int32_t v51 = i32(self + 4);
                int32_t v52 = i32(self + 0x10);
                for (;;) {
                    int32_t v53 = i32(self + 8);
                    int32_t v56 = v52 * v50;
                    int32_t v61 = (v53 + (int32_t)((uint32_t)v53 >> 0x1F)) >> 1;
                    int32_t v63 = v51 + v56;
                    int32_t v64 = v51 + (v56 + v53 * 4) - 4;
                    if (v61 <= 0) {
                        ++v50;
                    } else {
                        ++v50;
                        for (;;) {
                            int32_t v65 = v64;
                            int32_t v66 = v63;
                            v64 -= 4;
                            int32_t v68 = i32(v66);
                            v63 += 4;
                            i32(v66) = i32(v65);
                            --v61;
                            i32(v65) = v68;
                            if (v61 <= 0) {
                                v49 = i32(self + 0xC);
                                break;
                            }
                        }
                    }
                    if (v50 >= v49) break;
                    v52 = i32(self + 0x10);
                }
            }
        }
    } else {
        int32_t v19 = i32(self + 0xC);
        if (v19 > 0) {
            int32_t v21 = i32(self + 8);
            int32_t v22 = i32(self + 0x10);
            int32_t v23 = i32(self + 4);
            int32_t v26 = v22 * v18;
            for (;;) {
                int32_t v31 = (v21 + (int32_t)((uint32_t)v21 >> 0x1F)) >> 1;
                int32_t v33 = v23 + v26;
                int32_t v34 = v23 + (v26 + v21 * 2) - 2;
                if (v31 <= 0) {
                    ++v18;
                } else {
                    int32_t v35 = v18 + 1;
                    for (;;) {
                        int32_t v36 = v34;
                        int32_t v37 = v33;
                        v34 -= 2;
                        int32_t v39 = u16(v37);
                        v33 += 2;
                        i16(v37) = u16(v36);
                        --v31;
                        i16(v36) = v39;
                        if (v31 <= 0) {
                            v18 = v35;
                            break;
                        }
                    }
                }
                v26 = v22 * v18;
                if (v18 >= v19) break;
            }
        }
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00346DC0, kDiffNoResult)

// CanvasFlipSides
static void decomp_00346F50(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v74;
    int32_t v39;
    int32_t v44;
    call(f_00335D08, 0x346F78);
    int32_t v14 = u8(self);
    int32_t v18 = 0;
    if ((uint32_t)(v14 - 5) < (uint32_t)2) {
        if ((int8_t)v14 == 5) {
            int32_t v55 = i32(self + 0xC);
            int32_t v56 = v55;
            int32_t v60 = 0;
            if ((v56 + (int32_t)((uint32_t)v56 >> 0x1F)) >> 1 > 0) {
                int32_t v61 = i32(self + 4);
                int32_t v62 = v56 - v60;
                for (;;) {
                    int32_t v63 = i32(self + 8);
                    int32_t v64 = i32(self + 0x10);
                    int32_t v72 = v64 * (v62 - 1) + v61;
                    int32_t v73 = v64 * v60 + v61;
                    if (v63 <= 0) {
                        v74 = v60 + 1;
                    } else {
                        v74 = v60 + 1;
                        for (;;) {
                            int32_t v75 = v72;
                            int32_t v76 = v73;
                            v72 += 4;
                            int32_t v78 = i32(v76);
                            v73 += 4;
                            i32(v76) = i32(v75);
                            --v63;
                            i32(v75) = v78;
                            if (v63 <= 0) {
                                v55 = i32(self + 0xC);
                                break;
                            }
                        }
                    }
                    v60 = v74;
                    v62 = v55 - v60;
                    if (v60 >= (v55 + (int32_t)((uint32_t)v55 >> 0x1F)) >> 1) break;
                }
            }
        }
    } else {
        int32_t v19 = i32(self + 0xC);
        if ((v19 + (int32_t)((uint32_t)v19 >> 0x1F)) >> 1 > 0) {
            int32_t v25 = i32(self + 8);
            int32_t v26 = i32(self + 0x10);
            int32_t v27 = i32(self + 4);
            int32_t v28 = v19 - v18;
            for (;;) {
                int32_t v29 = v25;
                int32_t v34 = v26 * v18 + v27;
                int32_t v38 = v26 * (v28 - 1) + v27;
                if (v29 <= 0) {
                    v39 = v18 + 1;
                    v44 = v19;
                } else {
                    v39 = v18 + 1;
                    for (;;) {
                        int32_t v40 = v38;
                        int32_t v41 = v34;
                        v38 += 2;
                        int32_t v43 = u16(v41);
                        v34 += 2;
                        i16(v41) = u16(v40);
                        --v29;
                        i16(v40) = v43;
                        if (v29 <= 0) {
                            v44 = v19;
                            break;
                        }
                    }
                }
                v18 = v39;
                v28 = v44 - v18;
                if (v18 >= (v44 + (int32_t)((uint32_t)v44 >> 0x1F)) >> 1) break;
            }
        }
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00346F50, kDiffNoResult)

// gxMakeMonochrome
static void decomp_00347118(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_00335D08, 0x347140);
    int32_t v14 = u8(self);
    if ((uint32_t)(v14 - 5) < (uint32_t)2) {
        call(f_00331DF0, 0x347344, 0x4281E0 /* "gxMakeMonochrome: bad format %d" */, i8(canvas::target()));
    } else {
        int32_t v21 = (int8_t)v14;
        if (v21 != 4) {
            if (v21 == 1) {
                int32_t v61 = i32(self + 0xC);
                int32_t v62 = 0;
                if (v61 > 0) {
                    int32_t v63 = i32(self + 8);
                    int32_t v64 = i32(self + 0x10);
                    int32_t v65 = i32(self + 4);
                    int32_t v68 = v64 * v62;
                    for (;;) {
                        int32_t v69 = v63;
                        int32_t v70 = v68 + v65;
                        if (v69 <= 0) {
                            ++v62;
                        } else {
                            int32_t v71 = v62 + 1;
                            for (;;) {
                                int32_t v72 = u16(v70);
                                int32_t v74 = v72 & 0xF0;
                                int32_t v76 = (int32_t)((uint32_t)v72 >> 4) & 0xF0;
                                int32_t v78 = v74;
                                int32_t v79 = (v72 * 0x10) & 0xFF;
                                if ((uint32_t)v76 < (uint32_t)v78) v78 = v76;
                                int32_t v82 = v78;
                                if ((uint32_t)v79 < (uint32_t)v82) v82 = v79;
                                int32_t v84 = v76;
                                if ((uint32_t)v74 < (uint32_t)v84) v84 = v74;
                                if ((uint32_t)v84 < (uint32_t)v79) v84 = v79;
                                --v69;
                                int32_t v90 = (int32_t)((uint32_t)(v82 + v84) >> 1) & 0xF0;
                                i16(v70) = (int32_t)((uint32_t)v90 >> 4) | ((int32_t)((uint32_t)v72 >> 0xC) * 0x1000) | ((v90 * 0x10) | v90);
                                v70 += 2;
                                if (v69 <= 0) {
                                    v62 = v71;
                                    break;
                                }
                            }
                        }
                        v68 = v64 * v62;
                        if (v62 >= v61) break;
                    }
                }
            }
        } else {
            int32_t v23 = i32(self + 0xC);
            int32_t v24 = 0;
            if (v23 > 0) {
                int32_t v25 = i32(self + 8);
                int32_t v26 = i32(self + 0x10);
                int32_t v27 = i32(self + 4);
                int32_t v30 = v26 * v24;
                for (;;) {
                    int32_t v31 = v25;
                    int32_t v32 = v30 + v27;
                    if (v25 <= 0) {
                        ++v24;
                    } else {
                        int32_t v33 = v24 + 1;
                        for (;;) {
                            int32_t v34 = u16(v32);
                            int32_t v37 = (int32_t)((uint32_t)v34 >> 3) & 0xFC;
                            int32_t v38 = (int32_t)((uint32_t)v34 >> 0xB) * 8;
                            int32_t v40 = v37;
                            int32_t v42 = (v34 * 8) & 0xFF;
                            if ((uint32_t)v38 < (uint32_t)v40) v40 = v38;
                            if ((uint32_t)v42 < (uint32_t)v40) v40 = v42;
                            if ((uint32_t)v37 < (uint32_t)v38) v38 = v37;
                            if ((uint32_t)v38 < (uint32_t)v42) v38 = v42;
                            --v31;
                            int32_t v47 = (int32_t)((uint32_t)(v40 + v38) >> 1);
                            int32_t v49 = v47 & 0xF8;
                            i16(v32) = (int32_t)((uint32_t)v49 >> 3) | ((v49 * 0x100) | ((v47 & 0xFC) * 8));
                            v32 += 2;
                            if (v31 <= 0) {
                                v24 = v33;
                                break;
                            }
                        }
                    }
                    v30 = v26 * v24;
                    if (v24 >= v23) break;
                }
            }
        }
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00347118, 0)

// CanvasTurn
static void decomp_00347368(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00335D08, 0x34738C);
    int32_t v13 = u8(self);
    if ((uint32_t)(v13 - 5) >= (uint32_t)2) return tail(frame, f_003473E8, self);
    int32_t v27 = (int8_t)v13 ^ 5;
    if (v27 != 0) return ret(v27);
    return tail(frame, f_00347608, self);
}
DECOMP_PORT(00347368, kDiffNoResult)

// CanvasTurnLeft
static void decomp_003473E8(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v31;
    int32_t v32;
    int32_t v34;
    int32_t v35;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t i;
    int32_t v40;
    int32_t v41;
    int32_t v42;
    int32_t v43;
    int32_t v45;
    int32_t v51;
    int32_t v59;
    int32_t v61;
    int32_t v62;
    int32_t v65;
    int32_t v72;
    v12 = canvas::target();
    call(f_0033EDA8, 0x347424, frame.sp, i32(self + 0xC), i32(self + 8), i8(self));
    call(f_00335D08, 0x347434);
    canvas::target() = frame.sp;
    call(f_00335D00, 0x347448);
    v31 = i32(self + 0xC);
    v32 = 0;
    if (v31 <= 0) {
        v35 = i32(frame.sp + 8);
        v36 = i32(frame.sp + 0xC);
        v37 = i32(frame.sp + 0x10);
    } else {
        v34 = i32(self + 8);
        v35 = i32(frame.sp + 8);
        v36 = i32(frame.sp + 0xC);
        v37 = i32(frame.sp + 0x10);
        v38 = v31 - v32;
        for (;;) {
            i = 0;
            v40 = v38 - 1;
            if (v34 <= 0) {
                ++v32;
            } else {
                v41 = i32(self + 0x14);
                v42 = v32 + 1;
                v43 = i;
                for (;;) {
                    v45 = 0;
                    if (i >= v41) {
                        if (v32 >= i32(self + 0x18) && i < i32(self + 0x1C)) v45 = v32 < i32(self + 0x20);
                        v51 = i * 2;
                        if (v45 != 0) {
                            v59 = u16(i32(self + 4) + (i32(self + 0x10) * v32 + v51));
                            goto L3474E4;
                        }
                    }
                    v59 = 0;
L3474E4:
                    v61 = canvas::target();
                    v62 = v59 & 0xFFFF;
                    v65 = 0;
                    if (v40 >= i32(v61 + 0x14)) {
                        if (i >= i32(v61 + 0x18) && v40 < i32(v61 + 0x1C)) v65 = i < i32(v61 + 0x20);
                        v72 = canvas::target();
                        if (v65 != 0) i16(i32(v72 + 4) + (i32(v72 + 0x10) * v43 + v40 * 2)) = v62;
                    }
                    ++i;
                    v43 = i;
                    if (i >= v34) {
                        v32 = v42;
                        break;
                    }
                }
            }
            v38 = v31 - v32;
            if (v32 >= v31) break;
        }
    }
    i32(self + 8) = v35;
    i32(self + 0xC) = v36;
    i32(self + 0x10) = v37;
    call(f_00335D08, 0x3475A8);
    canvas::target() = self;
    call(f_00335D00, 0x3475BC);
    call(f_00342778, 0x3475CC, frame.sp, 0, 0);
    canvas::target() = v12;
    call(f_0033EE80, 0x3475D8, frame.sp);
    return ret(call(f_00335D00, 0x3475E8));
}
DECOMP_PORT(003473E8, kDiffNoResult)

// CanvasTurnRight
static void decomp_00347608(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v12;
    int32_t v31;
    int32_t v32;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t i;
    int32_t v37;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v42;
    int32_t v48;
    int32_t v56;
    int32_t v58;
    int32_t v61;
    int32_t v67;
    int32_t v83;
    int32_t v85;
    v12 = canvas::target();
    call(f_0033EDA8, 0x347644, frame.sp, i32(self + 0xC), i32(self + 8), i8(self));
    call(f_00335D08, 0x347654);
    canvas::target() = frame.sp;
    call(f_00335D00, 0x347668);
    v31 = i32(self + 0xC);
    v32 = v31;
    v33 = 0;
    if (v32 > 0) {
        v34 = i32(self + 8);
        v35 = v32 - v33;
        for (;;) {
            i = 0;
            v37 = v35 - 1;
            if (v34 <= 0) {
                v38 = v33 + 1;
            } else {
                v38 = v33 + 1;
                v39 = i32(self + 0x14);
                for (;;) {
                    v40 = i;
                    v42 = 0;
                    if (i >= v39) {
                        if (v33 >= i32(self + 0x18) && i < i32(self + 0x1C)) v42 = v33 < i32(self + 0x20);
                        v48 = i * 4;
                        if (v42 != 0) {
                            v56 = i32(i32(self + 4) + (i32(self + 0x10) * v33 + v48));
                            goto L3476F8;
                        }
                    }
                    v56 = 0;
L3476F8:
                    v58 = canvas::target();
                    v61 = 0;
                    if (v37 >= i32(v58 + 0x14)) {
                        if (i >= i32(v58 + 0x18) && v37 < i32(v58 + 0x1C)) v61 = i < i32(v58 + 0x20);
                        v67 = canvas::target();
                        if (v61 != 0) {
                            i32(i32(v67 + 4) + (i32(v67 + 0x10) * v40 + v37 * 4)) = v56;
                            v34 = i32(self + 8);
                        }
                    }
                    ++i;
                    if (i >= v34) {
                        v31 = i32(self + 0xC);
                        break;
                    }
                    v39 = i32(self + 0x14);
                }
            }
            v33 = v38;
            v35 = v31 - v33;
            if (v33 >= v31) break;
        }
    }
    v83 = i32(frame.sp + 0xC);
    v85 = i32(frame.sp + 0x10);
    i32(self + 8) = i32(frame.sp + 8);
    i32(self + 0xC) = v83;
    i32(self + 0x10) = v85;
    call(f_00335D08, 0x3477B4);
    canvas::target() = self;
    call(f_00335D00, 0x3477C8);
    call(f_00342778, 0x3477D8, frame.sp, 0, 0);
    canvas::target() = v12;
    call(f_0033EE80, 0x3477E4, frame.sp);
    return ret(call(f_00335D00, 0x3477F4));
}
DECOMP_PORT(00347608, kDiffNoResult)

// CanvasSavePicture
static void decomp_00347810(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_002096C0, i32(b + 4), self + 0x1C, i32(self + 8), i32(self + 0x18));
}
DECOMP_PORT(00347810, kDiffNoResult)

// StampLoad
static void decomp_00347828(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v48;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 4) = 0;
    int32_t v13 = call(f_00132638, 0x347860, self, 0x53544D50, frame.sp, frame.sp + 4, 0, frame.sp + 8);
    int32_t v17 = i32(frame.sp);
    if (v13 == 0) {
        v48 = 0;
    } else {
        if (v17 != 3) call(f_00331DF0, 0x347888, 0x428200 /* "Wrong stamp version in "%s": %x (expecting %x)" */, self, v17, 3);
        if (i32(frame.sp + 8) != 0) {
            int32_t v28 = i32(v13 + 4);
            int32_t v29 = i32(v13 + 0x10);
            int32_t i = 0;
            i32(v13 + 0x814) = v13 + 0x81C;
            int32_t v33 = v28 * v29;
            i32(v13 + 0x818) = v13 + v33 * 4 + 0x81C;
            if (v33 > 0) {
                int32_t v36 = i32(v13 + 0x814);
                for (;;) {
                    int32_t v41 = i * 4 + v36;
                    ++i;
                    i32(v41) = i32(v41) + i32(v13 + 0x818);
                    if (i >= v28 * v29) break;
                }
            }
            int32_t v47 = 0xDF;
            for (;;) {
                v47 -= 0x20;
                if (v47 < 0) break;
            }
        }
        v48 = v13;
    }
    return ret(v48);
}
DECOMP_PORT(00347828, 0)

// StampFreeIfAny
static void decomp_00347930(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v4
    if (self == 0) return;
    return tail(f_00132548, self);
}
DECOMP_PORT(00347930, kDiffNoResult)

// StampDrawFrame
static void decomp_00347948(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v49;
    int32_t v89;
    int32_t v12 = canvas::target();
    int32_t v14 = canvas::flags(v12) & 4;
    if (v14 == 0 && self != 0) {
        v14 = d < stamp::frame_count(self);
        if (v14 != 0) {
            int32_t v23 = b - stamp::origin_x(self);
            int32_t v26 = c - stamp::origin_y(self);
            int32_t v27 = canvas::clip_top(v12) - v26;
            int32_t v29 = canvas::clip_left(v12) - v23;
            int32_t v32 = stamp::width(self);
            int32_t v34 = stamp::height(self);
            int32_t v36 = canvas::clip_bottom(v12) - v26;
            int32_t v37 = canvas::clip_right(v12) - v23;
            int32_t v39 = -1 < v29 ? v29 : 0;
            int32_t v44 = v34 >= v36 ? v36 : v34;
            int32_t v45 = v32 >= v37 ? v37 : v32;
            if (e == 0) {
                v49 = i8(v12) == 3 ? self + 0x14 : self + 0x214;
            } else {
                v49 = i8(v12) == 3 ? e : e + 0x200;
            }
            int32_t v54 = -1 >= v27 ? 0 : v27;
            v14 = v54 < v44;
            if (v14 != 0) {
                int32_t v55 = i32(self + 0x814);
                int32_t v59 = v34 * d;
                for (;;) {
                    int32_t v60 = canvas::target();
                    int32_t v62 = 0;
                    int32_t v71 = i32((v59 + v54) * 4 + v55);
                    int32_t v73 = canvas::points(v60) + (canvas::row_bytes(v60) * (v54 + v26) + v23 * 2);
                    if (v45 <= 0) {
                        ++v54;
                    } else {
                        int32_t v74 = v54 + 1;
                        int32_t v75 = u8(v71);
                        for (;;) {
                            ++v71;
                            if ((v75 & 0x80) == 0) {
                                int32_t v96 = v45 - v62;
                                int32_t v98 = v96 < v75 ? v96 : v75;
                                v62 += v98;
                                v73 += v98 * 2;
                                v89 = v62 < v45;
                            } else {
                                int32_t v77 = v75 & 0x7F;
                                int32_t v79 = v45 - v62;
                                int32_t v81 = v79 < v77 ? v79 : v77;
                                int32_t v83 = v39 - v62;
                                if (v62 < v39) {
                                    int32_t v86 = v81 >= v83 ? v83 : v81;
                                    v62 += v86;
                                    v73 += v86 * 2;
                                    v81 -= v86;
                                    v71 += v86;
                                }
                                int32_t v88 = v81 & 0xFF;
                                v89 = v62 < v45;
                                if (v88 != 0) {
                                    for (;;) {
                                        int32_t v90 = u8(v71);
                                        v88 = (v88 - 1) & 0xFF;
                                        ++v71;
                                        ++v62;
                                        i16(v73) = u16(v90 * 2 + v49);
                                        v73 += 2;
                                        if (v88 == 0) {
                                            v89 = v62 < v45;
                                            break;
                                        }
                                    }
                                }
                            }
                            if (v89 == 0) {
                                v54 = v74;
                                break;
                            }
                            v75 = u8(v71);
                        }
                    }
                    v14 = v54 < v44;
                    v59 = v34 * d;
                    if (v14 == 0) break;
                }
            }
        }
    }
    return ret(v14);
}
DECOMP_PORT(00347948, 0)

// StampFrameToCanvas
static void decomp_00347B70(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v99;
    int32_t v17 = canvas::target();
    canvas::target() = self;
    int32_t v32 = call(f_0033F8B8, 0x347BE4, 0);
    canvas::target() = v17;
    if (b != 0) {
        v32 = d < i32(b + 0x10);
        if (v32 != 0) {
            int32_t v40 = 0 - i32(b + 0xC);
            int32_t v42 = 0 - i32(b + 8);
            int32_t v44 = i32(b + 4);
            int32_t v45 = i32(self + 0x18) - v40;
            int32_t v47 = i32(self + 0x20) - v40;
            int32_t v50 = i32(b);
            int32_t v51 = i32(self + 0x14) - v42;
            int32_t v54 = i32(self + 0x1C) - v42;
            int32_t v55 = v44 >= v47 ? v47 : v44;
            int32_t v57 = -1 >= v45 ? 0 : v45;
            int32_t v58 = -1 < v51 ? v51 : 0;
            v32 = v50 < v54;
            int32_t v61 = v32 == 0 ? v54 : v50;
            if (v57 < v55) {
                int32_t v63 = i32(b + 0x814);
                int32_t v64 = stamp::height(self);
                for (;;) {
                    int32_t v69 = 0;
                    int32_t v78 = i32((v44 * d + v57) * 4 + v63);
                    int32_t v79 = v64 + (stamp::frame_count(self) * (v57 + v40) + v42 * 4);
                    if (v61 <= 0) {
                        ++v57;
                    } else {
                        int32_t v80 = v57 + 1;
                        int32_t v81 = u8(v78);
                        for (;;) {
                            ++v78;
                            if ((v81 & 0x80) == 0) {
                                int32_t v101 = v61 - v69;
                                int32_t v103 = v101 < v81 ? v101 : v81;
                                v69 += v103;
                                v79 += v103 * 4;
                                v99 = v69 < v61;
                            } else {
                                int32_t v83 = v81 & 0x7F;
                                int32_t v85 = v61 - v69;
                                int32_t v87 = v85 < v83 ? v85 : v83;
                                int32_t v89 = v58 - v69;
                                if (v69 < v58) {
                                    int32_t v92 = v87 >= v89 ? v89 : v87;
                                    v69 += v92;
                                    v79 += v92 * 4;
                                    v87 -= v92;
                                    v78 += v92;
                                }
                                int32_t v94 = v87 & 0xFF;
                                if (v94 == 0) {
                                    v99 = v69 < v61;
                                } else {
                                    for (;;) {
                                        int32_t v95 = u8(v78);
                                        v94 = (v94 - 1) & 0xFF;
                                        ++v78;
                                        ++v69;
                                        i32(v79) = (((uint64_t)(int64_t)c >> 0xD) & 0xF8) | (((((uint64_t)(int64_t)c >> 0x13) & 0xFC) * 0x100) | (int32_t)(((uint64_t)(int64_t)c >> 0x18) & 0xF8) << 0x10) | (v95 << 0x18);
                                        v79 += 4;
                                        if (v94 == 0) {
                                            v99 = v69 < v61;
                                            break;
                                        }
                                    }
                                }
                            }
                            if (v99 == 0) {
                                v57 = v80;
                                break;
                            }
                            v81 = u8(v78);
                        }
                    }
                    v32 = v57 < v55;
                    if (v32 == 0) break;
                    v44 = i32(b + 4);
                }
            }
        }
    }
    return ret(v32);
}
DECOMP_PORT(00347B70, 0)

// StampFrameToCanvasAlpha
static void decomp_00347DA0(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v89;
    int32_t v10 = canvas::target();
    canvas::target() = self;
    int32_t v22 = call(f_0033F8B8, 0x347DEC, 0);
    canvas::target() = v10;
    if (b != 0) {
        v22 = d < i32(b + 0x10);
        if (v22 != 0) {
            int32_t v30 = 0 - i32(b + 0xC);
            int32_t v32 = 0 - i32(b + 8);
            int32_t v34 = i32(b + 4);
            int32_t v35 = i32(self + 0x18) - v30;
            int32_t v37 = i32(self + 0x20) - v30;
            int32_t v40 = i32(b);
            int32_t v41 = i32(self + 0x14) - v32;
            int32_t v44 = i32(self + 0x1C) - v32;
            int32_t v45 = v34 >= v37 ? v37 : v34;
            int32_t v47 = -1 >= v35 ? 0 : v35;
            int32_t v48 = -1 < v41 ? v41 : 0;
            v22 = v40 < v44;
            int32_t v51 = v22 == 0 ? v44 : v40;
            if (v47 < v45) {
                int32_t v53 = i32(b + 0x814);
                int32_t v54 = stamp::height(self);
                for (;;) {
                    int32_t v59 = 0;
                    int32_t v68 = i32((v34 * d + v47) * 4 + v53);
                    int32_t v69 = v54 + (stamp::frame_count(self) * (v47 + v30) + v32 * 4);
                    if (v51 <= 0) {
                        ++v47;
                    } else {
                        int32_t v70 = v47 + 1;
                        int32_t v71 = u8(v68);
                        for (;;) {
                            ++v68;
                            if ((v71 & 0x80) == 0) {
                                int32_t v91 = v51 - v59;
                                int32_t v93 = v91 < v71 ? v91 : v71;
                                v59 += v93;
                                v69 += v93 * 4;
                                v89 = v59 < v51;
                            } else {
                                int32_t v73 = v71 & 0x7F;
                                int32_t v75 = v51 - v59;
                                int32_t v77 = v75 < v73 ? v75 : v73;
                                int32_t v79 = v48 - v59;
                                if (v59 < v48) {
                                    int32_t v82 = v77 >= v79 ? v79 : v77;
                                    v59 += v82;
                                    v69 += v82 * 4;
                                    v77 -= v82;
                                    v68 += v82;
                                }
                                int32_t v84 = v77 & 0xFF;
                                if (v84 == 0) {
                                    v89 = v59 < v51;
                                } else {
                                    for (;;) {
                                        int32_t v85 = u8(v68);
                                        v84 = (v84 - 1) & 0xFF;
                                        ++v68;
                                        ++v59;
                                        i32(v69) = (c & 0xFFFFFF) | (v85 << 0x18);
                                        v69 += 4;
                                        if (v84 == 0) {
                                            v89 = v59 < v51;
                                            break;
                                        }
                                    }
                                }
                            }
                            if (v89 == 0) {
                                v47 = v70;
                                break;
                            }
                            v71 = u8(v68);
                        }
                    }
                    v22 = v47 < v45;
                    if (v22 == 0) break;
                    v34 = i32(b + 4);
                }
            }
        }
    }
    return ret(v22);
}
DECOMP_PORT(00347DA0, 0)

// StampDelete
static void decomp_00347FA8(void) {
    const int32_t self = arg(0);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00347FA8, 0)

// Blend1555
static void decomp_00347FB0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    uint64_t v81;
    Num r56;
    Num r21 = to_float(((uint64_t)(int64_t)(b & 0x7C00) >> 7) & 0xFF);
    Num r26 = to_float(((uint64_t)(int64_t)(b & 0x3E0) >> 2) & 0xFF);
    Num r30 = to_float((b & 0x1F) * 8);
    int32_t v32 = self;
    int32_t i = 0;
    int32_t v38 = self + 0x200;
    for (;;) {
        Num r44 = bits(i);
        ++i;
        Num r47 = to_float(bits_of(r44)) * 0.003921569f;
        r56 = r26 + (to_float(((uint64_t)(int64_t)(c & 0x3E0) >> 2) & 0xFF) - r26) * r47 + 0.5f;
        uint64_t v64 = ((uint64_t)(int64_t)(to_int(r30 + (to_float((c & 0x1F) * 8) - r30) * r47 + 0.5f) & 0xFF) >> 3);
        int32_t v66 = to_int(r56) & 0xFF;
        uint64_t v67 = ((uint64_t)(int64_t)(to_int(r21 + (to_float(((uint64_t)(int64_t)(c & 0x7C00) >> 7) & 0xFF) - r21) * r47 + 0.5f) & 0xFF) >> 3);
        uint64_t v79 = v67 | (uint64_t)((int64_t)v64 << 0x1B) | ((uint64_t)((int64_t)v67 << 0x10) | (uint64_t)((int64_t)v64 << 0xA)) | ((uint64_t)((int64_t)((uint64_t)(int64_t)v66 >> 3) << 5) | (uint64_t)((int64_t)((uint64_t)(int64_t)v66 >> 2) << 0x15));
        v81 = v79 & 0xFFFF;
        i16(v32) = v81;
        i16(v38) = ((uint64_t)(int64_t)v79 >> 0x10) & 0xFFFF;
        v32 += 2;
        v38 += 2;
        if (i >= 0x100) return ret_f(r56, v81);
    }
}
DECOMP_PORT(00347FB0, kDiffFloatRet)

// CanvasText
static void decomp_00348130(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v7 = self;
    call(f_00335D08, 0x348170);
    int32_t v23 = i8(c);
    int32_t v24 = c + 1;
    if (v23 != 0) {
        for (;;) {
            int32_t v27 = v7;
            if ((uint32_t)(v23 - 0x20) < (uint32_t)0x60) {
                call(f_003483C0, 0x3481B4, v27, b, v23, d);
                v23 = i8(v24);
            } else {
                call(f_003483C0, 0x3481A0, v27, b, 0x23, d);
                v23 = i8(v24);
            }
            v7 += 8;
            ++v24;
            if (v23 == 0) break;
        }
    }
    return tail(frame, f_00335D00);
}
DECOMP_PORT(00348130, 0)

// CanvasTextCentred
static void decomp_003481F0(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t length = call(f_003A78A0, 0x348220, c);
    return tail(frame, f_00348130, self - length * 4, b - 4, c, d);
}
DECOMP_PORT(003481F0, kDiffNoResult)

// CanvasStaticInit
static void decomp_00348250(void) {
    Frame frame(0xB0);
    call(f_00119290, 0x348288, 0x4C9680);
    u64(frame.sp) = 0x3E001E0;
    colours::dark_green() = u64(frame.sp);
    colours::dark_blue() = 0xF000F;
    colours::dark_yellow() = 0x7BE03DE0;
    colours::dark_magenta() = 0x780F3C0F;
    colours::dark_cyan() = 0x3EF01EF;
    colours::grey() = 0x7BEF3DEF;
    colours::dark_grey() = 0x42082108;
    uint64_t v49 = (uint64_t)((int64_t)0xF800 << 0x10) | 0x7C00;
    uint64_t v63 = (uint64_t)((int64_t)0xFFFF << 0x10) | 0x7FFF;
    colours::red() = v49;
    colours::green() = 0x7E003E0;
    colours::yellow() = (uint64_t)((int64_t)0xFFE0 << 0x10) | 0x7FE0;
    colours::blue() = 0x1F001F;
    colours::magenta() = (uint64_t)((int64_t)0xF81F << 0x10) | 0x7C1F;
    colours::cyan() = 0x7FF03FF;
    colours::white() = v63;
    colours::black() = 0;
    colours::dark_red() = v49;
    return ret(v63);
}
DECOMP_PORT(00348250, 0)

// CanvasLetter
static void decomp_003483C0(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v24;
    int32_t v30;
    int32_t v32;
    int32_t v33;
    int32_t v35;
    int32_t v38;
    int32_t v39;
    int32_t v42;
    int32_t v43;
    int32_t v52;
    int32_t v54;
    int32_t v65;
    int32_t v67;
    int32_t v68;
    int32_t v71;
    int32_t v72;
    int32_t v82;
    int32_t v94;
    v24 = 0;
    i32(frame.sp) = i32((int8_t)c * 4 + 0x3DD3B0);
    v30 = i32(frame.sp);
    for (;;) {
        v32 = 0;
        v33 = v24 + 1;
        v35 = i32(v24 * 4 + v30);
        for (;;) {
            if (i8(v35) != 0x78) {
                v52 = i8(v35 + 1);
            } else {
                v38 = self + v32;
                v39 = canvas::target();
                v42 = b + v24;
                if ((u8(v39 + 1) & 4) == 0) {
                    v43 = u8(v39);
                    if ((uint32_t)(v43 - 5) >= (uint32_t)2) {
                        call(f_00348B20, 0x348490, v38, v42, d);
                        v52 = i8(v35 + 1);
                        goto L3484CC;
                    }
                    v54 = (int8_t)v43;
                    if (v54 == 5) {
                        call(f_00348A70, 0x3484B8, v38, v42, d);
                        v52 = i8(v35 + 1);
                        goto L3484CC;
                    }
                    call(f_00331DF0, 0x3484C8, 0x427E80 /* "gxPoint: bad format %d" */, v54, v42);
                }
                v52 = i8(v35 + 1);
            }
L3484CC:
            v65 = v32 + 1;
            if (v52 == 0x78) {
                v67 = self + v65;
                v68 = canvas::target();
                v71 = b + v24;
                if ((u8(v68 + 1) & 4) == 0) {
                    v72 = u8(v68);
                    if ((uint32_t)(v72 - 5) >= (uint32_t)2) {
                        call(f_00348B20, 0x348510, v67, v71, d);
                        v32 += 2;
                        goto L34854C;
                    }
                    v82 = (int8_t)v72;
                    if (v82 == 5) {
                        call(f_00348A70, 0x348538, v67, v71, d);
                        v32 += 2;
                        goto L34854C;
                    }
                    call(f_00331DF0, 0x348548, 0x427E80 /* "gxPoint: bad format %d" */, v82, v71);
                }
            }
            v32 += 2;
L34854C:
            v35 += 2;
            if (v32 >= 8) {
                v24 = v33;
                v94 = v24 < 8;
                v30 = i32(frame.sp);
                if (v94 != 0) break;
                return ret(v94);
            }
        }
    }
}
DECOMP_PORT(003483C0, kDiffNoResult)

// CanvasLetterWidth
static void decomp_00348598(void) {
    return ret(8);
}
DECOMP_PORT(00348598, 0)

// CanvasTextWidth
static void decomp_003485A0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_003A78A0, 0x3485B0, self) * 8);
}
DECOMP_PORT(003485A0, 0)

// PaletteGet
static void decomp_003485C0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v3 = self + b * 2;
    return ret(u16(v3) | (uint64_t)((int64_t)u16(v3 + 0x200) << 0x10));
}
DECOMP_PORT(003485C0, 0)

// PaletteSet
static void decomp_003485E0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v5 = self + b * 2;
    i16(v5) = c & 0xFFFF;
    uint64_t v8 = ((uint64_t)(int64_t)c >> 0x10) & 0xFFFF;
    i16(v5 + 0x200) = v8;
    return ret(v8);
}
DECOMP_PORT(003485E0, 0)

// PaletteNew
static void decomp_00348608(void) {
    Frame frame(0x10);
    return ret(call(f_0012E870, 0x348620, 0x400, 0x428230 /* "gxPalette" */));
}
DECOMP_PORT(00348608, 0)

// StampFrame
static void decomp_00348630(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (self != 0 && b < stamp::frame_count(self)) return ret(i32(self + b * 4 + 0x414));
    return ret(0);
}
DECOMP_PORT(00348630, 0)

// StampOrigin
static void decomp_00348660(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    // reads register 2 on entry: v3
    if (self == 0) {
        i32(c) = 0;
        i32(b) = 0;
        return;
    }
    int32_t v4 = stamp::origin_x(self);
    i32(b) = v4;
    i32(c) = stamp::origin_y(self);
    return ret(v4);
}
DECOMP_PORT(00348660, kDiffNoResult)

// StampFrameCount
static void decomp_00348688(void) {
    const int32_t self = arg(0);
    int32_t v0 = 0;
    if (self != 0) v0 = stamp::frame_count(self);
    return ret(v0);
}
DECOMP_PORT(00348688, 0)

// StampHeight
static void decomp_003486A0(void) {
    const int32_t self = arg(0);
    if (self == 0) return ret(0);
    return ret(stamp::height(self));
}
DECOMP_PORT(003486A0, 0)

// StampWidth
static void decomp_003486B8(void) {
    const int32_t self = arg(0);
    if (self == 0) return ret(0);
    return ret(stamp::width(self));
}
DECOMP_PORT(003486B8, 0)

// StampContains
static void decomp_003486D0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    if (self == 0) return ret(0);
    int32_t v4 = 0;
    int32_t v7 = b - stamp::origin_x(self);
    int32_t v9 = c - stamp::origin_y(self);
    if (v7 >= 0 && v9 >= 0 && v7 < stamp::width(self)) v4 = v9 < stamp::height(self);
    return ret(v4);
}
DECOMP_PORT(003486D0, 0)

// CanvasUnusedNothing1
static void decomp_00348720(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00348720, 0)

// CanvasUnusedZero1
static void decomp_00348728(void) {
    return ret(0);
}
DECOMP_PORT(00348728, 0)

// Low16
static void decomp_00348730(void) {
    const int32_t self = arg(0);
    return ret(self & 0xFFFF);
}
DECOMP_PORT(00348730, 0)

// CanvasFlipRows
static void decomp_00348738(void) {
    const int32_t self = arg(0);
    int32_t v1;
    int32_t v4;
    int32_t v5;
    int32_t v6;
    int32_t v8;
    int32_t v11;
    int32_t v12;
    int32_t v13;
    int32_t v15;
    int32_t v19;
    int32_t v28;
    int32_t v29;
    int32_t v32;
    int32_t v38;
    int32_t v43;
    int32_t v48;
    v1 = i32(self + 8);
    v4 = i32(self + 4);
    v5 = i32(self + 0x10) - v1 * 2;
    v6 = i32(self + 0xC);
    v8 = v4;
    v11 = ((v5 + (int32_t)((uint32_t)v5 >> 0x1F)) >> 1) * 2;
    v12 = v11;
    for (;;) {
        v13 = v1;
        --v6;
        v15 = (0 - v13) & 3;
        if (v13 > 0) {
            if (v15 == 0) {
                v28 = u16(v4);
                goto L34880C;
            }
            if (v15 < 3) {
                v19 = u16(v4);
                if (v15 < 2) {
                    --v13;
                    v4 += 2;
                    i16(v8) = (v19 & 0x1F) | ((int32_t)((uint32_t)v19 >> 1) & 0x7FE0);
                    v8 += 2;
                    v19 = u16(v4);
                }
                --v13;
                v4 += 2;
                i16(v8) = (v19 & 0x1F) | ((int32_t)((uint32_t)v19 >> 1) & 0x7FE0);
                v8 += 2;
            }
        }
        v29 = u16(v4);
        --v13;
        v4 += 2;
        v32 = (int32_t)((uint32_t)v29 >> 1) & 0x7FE0;
        i16(v8) = (v29 & 0x1F) | v32;
        v8 += 2;
        if (v13 <= 0) goto L348878;
L348808:
        for (;;) {
            v28 = u16(v4);
            break;
        }
L34880C:
        v13 -= 4;
        i16(v8) = (v28 & 0x1F) | ((int32_t)((uint32_t)v28 >> 1) & 0x7FE0);
        v38 = u16(v4 + 2);
        i16(v8 + 2) = (v38 & 0x1F) | ((int32_t)((uint32_t)v38 >> 1) & 0x7FE0);
        v43 = u16(v4 + 4);
        i16(v8 + 4) = (v43 & 0x1F) | ((int32_t)((uint32_t)v43 >> 1) & 0x7FE0);
        v48 = u16(v4 + 6);
        v4 += 8;
        v32 = (v48 & 0x1F) | ((int32_t)((uint32_t)v48 >> 1) & 0x7FE0);
        i16(v8 + 6) = v32;
        v8 += 8;
        if (v13 > 0) goto L348808;
L348878:
        v4 += v12;
        v8 += v11;
        v12 = v11;
        if (v6 <= 0) return ret(v32);
    }
}
DECOMP_PORT(00348738, 0)

// CanvasPutPoint32
static void decomp_00348890(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13;
    int32_t v3 = canvas::target();
    int32_t v7 = 0;
    if (self < canvas::clip_left(v3)) {
        v13 = canvas::target();
    } else {
        if (b >= canvas::clip_top(v3) && self < canvas::clip_right(v3)) v7 = b < canvas::clip_bottom(v3);
        v13 = canvas::target();
        if (v7 != 0) {
            int32_t v21 = i32(v13 + 4) + (i32(v13 + 0x10) * b + self * 4);
            v13 = ~i32(v21);
            i32(v21) = v13;
        }
    }
    return ret(v13);
}
DECOMP_PORT(00348890, kDiffNoResult)

// CanvasPutPointAlpha
static void decomp_00348908(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v13;
    int32_t v3 = canvas::target();
    int32_t v7 = 0;
    if (self < canvas::clip_left(v3)) {
        v13 = canvas::target();
    } else {
        if (b >= canvas::clip_top(v3) && self < canvas::clip_right(v3)) v7 = b < canvas::clip_bottom(v3);
        v13 = canvas::target();
        if (v7 != 0) {
            int32_t v21 = i32(v13 + 4) + (i32(v13 + 0x10) * b + self * 2);
            v13 = ~u16(v21);
            i16(v21) = v13;
        }
    }
    return ret(v13);
}
DECOMP_PORT(00348908, kDiffNoResult)

// CanvasPutPoint16
static void decomp_00348980(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v3 = canvas::target();
    int32_t v7 = self < canvas::clip_left(v3);
    int32_t v8 = 0;
    if (v7 == 0) {
        v7 = b < canvas::clip_top(v3);
        if (v7 == 0) {
            v7 = self < canvas::clip_right(v3);
            if (v7 != 0) {
                v7 = canvas::clip_bottom(v3);
                v8 = b < v7;
            }
        }
        int32_t v12 = canvas::target();
        if (v8 != 0) {
            v7 = canvas::row_bytes(v12) * b + self * 4;
            i32(canvas::points(v12) + v7) = c;
        }
    }
    return ret(v7);
}
DECOMP_PORT(00348980, 0)

// CanvasPutPointBlend16
static void decomp_003489F8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v3 = canvas::target();
    int32_t v9 = self < canvas::clip_left(v3);
    int32_t v10 = 0;
    if (v9 == 0) {
        v9 = b < canvas::clip_top(v3);
        if (v9 == 0) {
            v9 = self < canvas::clip_right(v3);
            if (v9 != 0) {
                v9 = canvas::clip_bottom(v3);
                v10 = b < v9;
            }
        }
        int32_t v14 = canvas::target();
        if (v10 != 0) {
            v9 = canvas::row_bytes(v14) * b + self * 2;
            i16(canvas::points(v14) + v9) = c & 0xFFFF;
        }
    }
    return ret(v9);
}
DECOMP_PORT(003489F8, 0)

// CanvasPutPointAdd32
static void decomp_00348A70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v3 = canvas::target();
    uint64_t v5 = self < canvas::clip_left(v3);
    int32_t v6 = 0;
    if (v5 == 0) {
        v5 = b < canvas::clip_top(v3);
        if (v5 == 0) {
            v5 = self < canvas::clip_right(v3);
            if (v5 != 0) {
                v5 = canvas::clip_bottom(v3);
                v6 = (int64_t)b < (int64_t)v5;
            }
        }
        int32_t v10 = canvas::target();
        if (v6 != 0) {
            v5 = (((uint64_t)(int64_t)c >> 0xD) & 0xF8) | (int32_t)0xFF000000u | (((((uint64_t)(int64_t)c >> 0x13) & 0xFC) * 0x100) | (int32_t)(((uint64_t)(int64_t)c >> 0x18) & 0xF8) << 0x10);
            i32(canvas::points(v10) + (canvas::row_bytes(v10) * b + self * 4)) = v5;
        }
    }
    return ret(v5);
}
DECOMP_PORT(00348A70, 0)

// CanvasPutPointBlend32
static void decomp_00348B20(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    uint64_t v19;
    int32_t v14;
    int32_t v3 = canvas::target();
    int32_t v8 = 0;
    if (self < canvas::clip_left(v3)) {
        v14 = canvas::target();
    } else {
        if (b >= canvas::clip_top(v3) && self < canvas::clip_right(v3)) v8 = b < canvas::clip_bottom(v3);
        v14 = canvas::target();
        if (v8 != 0) {
            if (i8(v14) != 3) {
                v19 = ((uint64_t)(int64_t)c >> 0x10) & 0xFFFF;
            } else {
                v19 = c & 0xFFFF;
            }
            int32_t v20 = canvas::target();
            v14 = canvas::row_bytes(v20) * b + self * 2;
            i16(canvas::points(v20) + v14) = v19;
        }
    }
    return ret(v14);
}
DECOMP_PORT(00348B20, 0)

// CanvasPutPointAny
static void decomp_00348BB8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v4 = canvas::target();
    int32_t v6 = canvas::flags(v4) & 4;
    if (v6 == 0) {
        int32_t v9 = canvas::format(v4);
        if ((uint32_t)(v9 - 5) < (uint32_t)2) {
            int32_t v20 = (int8_t)v9;
            if (v20 != 5) {
                v6 = call(f_00331DF0, 0x348C28, 0x427E80 /* "gxPoint: bad format %d" */, v20, c, b);
            } else {
                v6 = call(f_00348A70, 0x348C18, self, b, c);
            }
        } else {
            v6 = call(f_00348B20, 0x348BF8, self, b, c);
        }
    }
    return ret(v6);
}
DECOMP_PORT(00348BB8, 0)

// CanvasUnusedNothing2
static void decomp_00348C38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00348C38, 0)

// CanvasSetTarget
static void decomp_00348C40(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    call(f_00335D08, 0x348C6C);
    int32_t v17 = canvas::target();
    canvas::target() = self;
    call(f_00335D00, 0x348C88);
    return ret(v17);
}
DECOMP_PORT(00348C40, 0)

// CanvasClipReset
static void decomp_00348CA8(void) {
    const int32_t self = arg(0);
    int32_t v1 = canvas::width(self);
    canvas::clip_right(self) = v1;
    canvas::clip_bottom(self) = canvas::height(self);
    canvas::clip_left(self) = 0;
    canvas::clip_top(self) = 0;
    return ret(v1);
}
DECOMP_PORT(00348CA8, 0)

// CanvasClipSet
static void decomp_00348CC8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v1 = canvas::width(self);
    int32_t v3 = canvas::height(self);
    int32_t v7 = -1 < b;
    canvas::clip_left(self) = v7 == 0 ? 0 : b;
    canvas::clip_bottom(self) = e < v3 ? e : v3;
    canvas::clip_top(self) = -1 >= c ? 0 : c;
    canvas::clip_right(self) = d < v1 ? d : v1;
    return ret(v7);
}
DECOMP_PORT(00348CC8, kDiffNoResult)

// gxCanvasGet
static void decomp_00348D08(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v29;
    int32_t v13 = call(f_00132638, 0x348D38, self, 0x43414E56, frame.sp, frame.sp + 4, 0, frame.sp + 8);
    int32_t v17 = i32(frame.sp);
    if (v13 == 0) {
        call(f_00331DF0, 0x348D8C, 0x427DE8 /* "gxCanvasGet(%s) fails" */, self, v17);
    } else {
        if (v17 != 1) {
            call(f_00331DF0, 0x348D74, 0x427DC0 /* "gxCanvasGet(%s): wrong ver (%x != %x)" */, self, v17, 1);
            v29 = v13;
            return ret(v29);
        }
        if (i32(frame.sp + 8) != 0) i32(v13 + 4) = v13 + 0x24;
    }
    v29 = v13;
    return ret(v29);
}
DECOMP_PORT(00348D08, 0)

// CanvasWrite
static void decomp_00348DA8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v55;
    int32_t v11 = call(f_0032EF80, 0x348DCC, b);
    i32(frame.sp + 0x20) = v11;
    if (v11 == -1) {
        call(f_00331E48, 0x348E78, 0x427D98 /* "CanvasWrite: can't create file %s" */, b);
        v55 = 0;
    } else {
        i32(frame.sp + 8) = 1;
        i32(frame.sp) = 0x52455330;
        i32(frame.sp + 4) = 0x43414E56;
        i32(frame.sp + 0x14) = 0x4D474921;
        i32(frame.sp + 0x10) = 0;
        call(f_00330268, 0x348E1C, v11, frame.sp, 0xC);
        call(f_00330268, 0x348E2C, i32(frame.sp + 0x20), frame.sp + 0x10, 8);
        call(f_00330268, 0x348E3C, i32(frame.sp + 0x20), self, 0x24);
        call(f_00330268, 0x348E58, i32(frame.sp + 0x20), i32(self + 4), i32(self + 0x10) * i32(self + 0xC));
        call(f_00330790, 0x348E60, frame.sp + 0x20);
        v55 = 1;
    }
    return ret(v55);
}
DECOMP_PORT(00348DA8, 0)

// CanvasClone
static void decomp_00348E98(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v11 = call(f_0012E870, 0x348EC0, 0x24, 0x427CC8 /* "canvas" */);
    int32_t v14 = i32(self + 0xC);
    int32_t v16 = i32(self + 0x10);
    uint64_t v19 = u64(self + 8);
    uint64_t v20 = u64(self + 0x10);
    uint64_t v21 = u64(self + 0x18);
    u64(v11) = u64(self);
    u64(v11 + 8) = v19;
    u64(v11 + 0x10) = v20;
    u64(v11 + 0x18) = v21;
    int32_t v26 = v16 * v14;
    i32(v11 + 0x20) = i32(self + 0x20);
    int32_t v28 = call(f_0012E7D0, 0x348F28, v26, 0x427CD0 /* "tex:clone" */);
    i32(v11 + 4) = v28;
    call(f_003A5FD0, 0x348F3C, v28, 0, v26);
    i8(v11 + 1) = 0x80;
    return ret(v11);
}
DECOMP_PORT(00348E98, 0)

// CanvasNoTarget
static void decomp_00348F60(void) {
    canvas::target() = 0;
    return ret(0x3E0000);
}
DECOMP_PORT(00348F60, 0)

// Colour4444From1555
static void decomp_00348F70(void) {
    const int32_t self = arg(0);
    int32_t v1 = self & 0xFFFF;
    return ret(((v1 * 8) & 0x7800) | ((v1 & 0xF0) * 4) | ((v1 * 2) & 0x1E));
}
DECOMP_PORT(00348F70, 0)

// Colour4444From565
static void decomp_00348F98(void) {
    const int32_t self = arg(0);
    int32_t v1 = self & 0xFFFF;
    return ret((((v1 * 2) & 0x1E) | (((v1 * 0x10) & 0xF000) | ((v1 & 0xF0) * 8))) & 0xFFFF);
}
DECOMP_PORT(00348F98, 0)

// Colour565From1555
static void decomp_00348FC8(void) {
    const int32_t self = arg(0);
    int32_t v1 = self & 0xFFFF;
    int32_t v2 = v1 * 2;
    return ret((v2 & 0xF800) | (v2 & 0x7C0) | (v1 & 0x1F));
}
DECOMP_PORT(00348FC8, 0)

// Colour1555From565
static void decomp_00348FF0(void) {
    const int32_t self = arg(0);
    int32_t v1 = self & 0xFFFF;
    return ret(((v1 & 0x1F) | (((int32_t)((uint32_t)v1 >> 0xB) * 0x400) | ((((uint64_t)(int64_t)v1 >> 6) & 0x1F) * 0x20))) & 0xFFFF);
}
DECOMP_PORT(00348FF0, 0)

// Colour565From32
static void decomp_00349020(void) {
    const int32_t self = arg(0);
    return ret((int32_t)((uint32_t)(self & 0xF8) >> 3) | (((int32_t)((uint32_t)self >> 8) & 0xF800) | ((int32_t)((uint32_t)self >> 5) & 0x7E0)));
}
DECOMP_PORT(00349020, 0)

// Colour1555From32
static void decomp_00349048(void) {
    const int32_t self = arg(0);
    return ret(((int32_t)((uint32_t)(self & 0xFF) >> 3) | (((((uint64_t)(int64_t)self >> 0x13) & 0x1F) * 0x400) | ((((uint64_t)(int64_t)self >> 0xB) & 0x1F) * 0x20))) & 0xFFFF);
}
DECOMP_PORT(00349048, 0)
