// What is drawn, in which order: lists of models and the passes over them.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_0012DC30(void), f_00132638(void), f_001326F8(void), f_00211150(void), f_00211368(void), f_00211420(void), f_00213588(void);
void f_00214088(void), f_002140E0(void), f_00214258(void), f_00214468(void), f_00215698(void), f_002156B0(void), f_002156C8(void);
void f_00215848(void), f_00331DF0(void), f_00331E48(void), f_0034B530(void), f_0034BB10(void), f_0034BF78(void), f_0034CA70(void);
void f_0034CE78(void), f_0034CFE8(void), f_0034DB70(void), f_0034DFE0(void), f_0034F4A8(void), f_0034F710(void), f_0034F760(void);
void f_0034F888(void), f_0034F928(void), f_0034F9D8(void), f_00354E08(void), f_00355290(void), f_00357EC8(void), f_00358F50(void);
void f_003592A0(void), f_0039BB28(void), f_0039BD68(void), f_0039C628(void), f_0039C750(void);
}

using namespace decomp_lang;

static void decomp_00214060(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00214088, self, b);
}
DECOMP_PORT(00214060, 0)

static void decomp_00214068(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00214068, 0)

static void decomp_00214070(void) {
    return ret(0);
}
DECOMP_PORT(00214070, 0)

static void decomp_00214078(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00214078, 0)

static void decomp_00214080(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(00214080, 0)

static void decomp_00214088(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    i32(self) = 0x406778;
    if ((b & 1) == 0) return ret(0x406778);
    return tail(f_0012DC30, self);
}
DECOMP_PORT(00214088, 0)

static void decomp_002140B0(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_00213588, self, b);
}
DECOMP_PORT(002140B0, 0)

static void decomp_002140B8(void) {
    Frame frame(0x10);
    return ret_f(0.0f, call(f_00331DF0, 0x2140CC, 0x4065E0 /* "Not a Z-able object!" */));
}
DECOMP_PORT(002140B8, kDiffFloatRet)

static void decomp_002140E0(void) {
    Frame frame(0xA0);
    int32_t v23 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v33;
    int32_t v8;
    int32_t i;
    int32_t v43;
    int32_t v22;
    int32_t v24;
    v8 = self;
    if (v8 != 0) {
        v22 = i32(v8);
        for (;;) {
            v23 = v22 & 0x100;
            if (v23 == 0) {
                if (v22 == 0) {
                    v23 = i32(v8 + 0x14);
                    i = 0;
                    if (v23 > 0) {
                        v43 = v8 + 0x1C;
                        v23 = i * 8;
                        for (;;) {
                            ++i;
                            call(f_002140E0, 0x2141E4, i32(v43 + v23), b);
                            v23 = i * 8;
                            if (i >= i32(v8 + 0x14)) {
                                v8 = i32(v8 + 4);
                                goto L21421C;
                            }
                        }
                    }
                } else {
                    if (v22 != 4) {
                        v8 = i32(v8 + 4);
                        goto L21421C;
                    }
                    v33 = i32(v8 + 8);
                    if (v33 != 0) v23 = call_at(i32(i32(b) + 8), 0x214218, b, v33, i32(v33 + 8), i32(v33 + 4));
                }
                v8 = i32(v8 + 4);
            } else {
                v24 = 0;
                if (v22 == 0x101) {
                    v24 = i32(v8 + 0xC);
                } else {
                    if (v22 != 0x103) {
                        v23 = i32(0x3D1B34);
                        goto L214164;
                    }
                    v24 = i32(v8 + 0x1C);
                }
                v23 = i32(0x3D1B34);
L214164:
                if (v23 == 0) {
                    if (v24 != -500 && v24 < 0) goto L3;
                } else if (v24 == -500) goto L3;
                v23 = call(f_002140E0, 0x2141A0, i32(v8 + 8), b);
                v8 = i32(v8 + 4);
                goto L21421C;
L3:
                v8 = i32(v8 + 4);
            }
L21421C:
            if (v8 == 0) break;
            v22 = i32(v8);
        }
    }
    return ret(v23);
}
DECOMP_PORT(002140E0, kDiffNoResult)

static void decomp_00214258(void) {
    Frame frame(0xA0);
    int32_t v57 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v8;
    int32_t v21;
    int32_t v26;
    int32_t v33;
    int32_t v34;
    int32_t v39;
    int32_t v42;
    int32_t v46;
    int32_t v50;
    int32_t v59;
    int32_t v64;
    int32_t i;
    int32_t v76;
    int32_t v77;
    int32_t v91;
    v8 = self;
    if (v8 != 0) {
        v21 = v8 + 4;
        for (;;) {
            call(f_002156C8, 0x2142B0, v21, b);
            v26 = i32(v8);
            if (v26 != 0x101) {
                if (v26 >= 0x102) {
                    v91 = v8 + 8;
                    if (v26 < 0x104) goto L214348;
                    v34 = i32(v8);
                } else {
                    if (v26 == 0) {
                        v57 = i32(v8 + 0x14);
                        i = 0;
                        if (v57 <= 0) goto L214428;
                        v76 = v8 + 0x1C;
                        v77 = i * 8;
                        for (;;) {
                            ++i;
                            call(f_002156C8, 0x21431C, v77 + v8 + 0x1C, b);
                            call(f_00214258, 0x21432C, i32(v76 + v77), b);
                            v57 = i < i32(v8 + 0x14);
                            v77 = i * 8;
                            if (v57 == 0) {
                                v8 = i32(v8 + 4);
                                goto L21442C;
                            }
                        }
                    } else {
                        v33 = v8 + 8;
                        if (v26 == 4) {
                            call(f_002156B0, 0x21436C, v33, b);
                            v39 = i32(v8 + 8);
                            v42 = v39 + i32(v39 + 8);
                            i32(v39 + 8) = v42;
                            call(f_0034B530, 0x214384, v42, 0x4067D0 /* "simple_model" */);
                            v46 = i32(v8 + 8);
                            if (i32(i32(v46 + 8)) <= 0) {
                                v50 = i32(v46);
                                if (v50 == 1) if ((i32(v46 + 0x10) != 3 ? 0 : v50) != 0) goto L2143C4;
                                i32(v8 + 8) = 0;
                                v57 = 1;
                                goto L214428;
                            }
L2143C4:
                            v57 = 1;
                            if (v46 == 0) goto L214428;
                            if (i32(v46) != v57) {
                                v8 = i32(v8 + 4);
                                goto L21442C;
                            }
                            v59 = i32(v46 + 0x10);
                            if ((uint32_t)v59 >= (uint32_t)0x22) {
                                call(f_00331E48, 0x214410, 0x4067E0 /* "graf: unrecognized model type %d" */, v59);
                                v57 = 0xE;
                                i32(v46 + 0x10) = 0xE;
                                goto L214428;
                            }
                            v64 = i32(v59 * 4 + 0x3D1B38);
                            v57 = call_at(i32(i32(v64) + 0xC), 0x214400, v64, v46);
                            v8 = i32(v8 + 4);
                            goto L21442C;
                        }
                        v34 = i32(v8);
                    }
                }
                v57 = call(f_00331DF0, 0x214428, 0x406808 /* "fixup_display_list: unrecognized DisplayNodeType %d" */, v34);
L214428:
                v8 = i32(v8 + 4);
                goto L21442C;
            }
            v91 = v8 + 8;
L214348:
            call(f_002156C8, 0x214350, v91, b);
            v57 = call(f_00214258, 0x21435C, i32(v8 + 8), b);
            v8 = i32(v8 + 4);
L21442C:
            if (v8 == 0) break;
            v21 = v8 + 4;
        }
    }
    return ret(v57);
}
DECOMP_PORT(00214258, kDiffNoResult)

static void decomp_00214468(void) {
    Frame frame(0xA0);
    int32_t v25 = result();
    const int32_t self = arg(0);
    int32_t v5;
    int32_t v69;
    int32_t v79;
    int32_t v85;
    int32_t v22;
    int32_t v27;
    int32_t v28;
    int32_t i;
    int32_t v31;
    int32_t v41;
    int32_t v43;
    int32_t v54;
    v5 = self;
    if (v5 != 0) {
        v22 = i32(v5);
        for (;;) {
            v25 = v22 < 5;
            if (v22 == 4) {
                v54 = i32(v5 + 8);
                if (v54 == 0) {
                    v5 = i32(v5 + 4);
                } else {
                    i32(v54 + 4) = call(f_0034BB10, 0x2145B4, 0x406840 /* "graf" */, i32(v54 + 8), 0);
                    call(f_0034CFE8, 0x2145C0, i32(v54 + 8));
                    v25 = 1;
                    if (i32(v54) != 1) {
                        v5 = i32(v5 + 4);
                    } else {
                        v69 = i32(i32(v54 + 0x10) * 4 + 0x3D1B38);
                        call_at(i32(i32(v69) + 0x10), 0x2145F0, v69, v54);
                        v79 = i32(0x3D1C18);
                        v85 = i32(i32(v54 + 0x10) * 4 + 0x3D1B38);
                        v25 = call_at(i32(i32(v85) + 0x2C), 0x214628, v85, v54, i32(v79 + 4), i32(v54 + 0x1C), i32(v79 + 8), i32(v54 + 0x18));
                        v5 = i32(v5 + 4);
                    }
                }
            } else {
                v27 = v22 < 0x104;
                if (v25 == 0) {
                    v41 = v22 < 0x101;
                    if (v27 == 0) {
                        v28 = i32(v5);
                    } else {
                        if (v41 == 0) {
                            if (v22 != 0x103) {
                                v43 = 0;
                                if (v22 == 0x101) v43 = i32(v5 + 0xC);
                            } else {
                                v43 = i32(v5 + 0x1C);
                            }
                            v25 = i32(0x3D1B34);
                            if (v25 == 0) {
                                if (v43 != -500 && v43 < 0) goto L5;
                            } else if (v43 == -500) goto L5;
                            v25 = call(f_00214468, 0x214590, i32(v5 + 8));
                            v5 = i32(v5 + 4);
                            goto L214640;
L5:
                            v5 = i32(v5 + 4);
                            goto L214640;
                        }
                        v28 = i32(v5);
                    }
                } else {
                    if (v22 == 0) {
                        v25 = v22 < i32(v5 + 0x14);
                        i = 0;
                        if (v25 == 0) goto L21463C;
                        v31 = v5 + 0x1C;
                        v25 = i * 8;
                        for (;;) {
                            ++i;
                            call(f_00214468, 0x214530, i32(v31 + v25));
                            v25 = i * 8;
                            if (i >= i32(v5 + 0x14)) {
                                v5 = i32(v5 + 4);
                                goto L214640;
                            }
                        }
                    } else {
                        v28 = i32(v5);
                    }
                }
                v25 = call(f_00331DF0, 0x21463C, 0x406848 /* "init_display_list: unexpected display node type %d" */, v28);
L21463C:
                v5 = i32(v5 + 4);
            }
L214640:
            if (v5 == 0) break;
            v22 = i32(v5);
        }
    }
    return ret(v25);
}
DECOMP_PORT(00214468, kDiffNoResult)

// GrafTrackLoad
static void decomp_00214678(void) {
    Frame frame(0xD0);
    const int32_t self = arg(0);
    int32_t v19;
    int32_t v22;
    int32_t v29;
    int32_t v32;
    int32_t v38;
    int32_t v42;
    int32_t v43;
    int32_t v49;
    int32_t v50;
    int32_t v51;
    int32_t v57;
    int32_t v62;
    int32_t v67;
    int32_t v73;
    int32_t v80;
    int32_t v86;
    int32_t v92;
    int32_t v98;
    int32_t v99;
    int32_t v106;
    int32_t v136;
    uint64_t v151;
    uint64_t v152;
    uint64_t v154;
    int32_t v155;
    int32_t v168;
    int32_t v186;
    int32_t v187;
    v19 = call(f_00132638, 0x2146C0, self, 0x47524146, frame.sp + 0x30, frame.sp + 0x34, frame.sp + 0x38, frame.sp + 0x3C);
    i32(0x3D1C18) = v19;
    if (v19 != 0) {
        v22 = i32(frame.sp + 0x30);
        if (v22 != 0x12) {
            call(f_00331DF0, 0x214964, 0x406900 /* "bad graf version %d" */, v22, 0x12);
        } else {
            v29 = 0;
            f32(0x3D1B2C) = 1.0f;
            f32(0x3D1B28) = 1.0f;
            i32(0x3D1B30) = 0;
            v32 = call(f_00211150, 0x214704);
            v38 = 0x3D1B38;
            v42 = 0x406B48;
            i32(0x3D1B34) = i32(v32 + 0xC) == 2;
            v43 = i32(0x406B44);
            for (;;) {
                v29 += 2;
                call(f_00215848, 0x214740, v38, v43, i32(v42));
                v49 = i32(v42 + 8);
                v50 = v38 + 4;
                v51 = i32(v42 + 0xC);
                v38 += 8;
                v42 += 0x18;
                call(f_00215848, 0x214758, v50, v49, v51);
                if ((uint32_t)v29 < (uint32_t)0x22) {
                    v43 = i32(v42 - 4);
                } else {
                    v57 = i32(0x3D1C18);
                    if (i32(frame.sp + 0x3C) != 0) {
                        call(f_002156C8, 0x214778, v57, v57);
                        v62 = i32(0x3D1C18);
                        call(f_00214258, 0x214784, i32(v62), v62);
                        v67 = i32(0x3D1C18);
                        call(f_00215698, 0x214794, v67 + 4, v67);
                        v73 = i32(0x3D1C18);
                        call(f_00215698, 0x2147A4, v73 + 8, v73);
                        v80 = i32(i32(0x3D1C18) + 4);
                        call(f_00358F50, 0x2147B4, v80, v80);
                        v86 = i32(i32(0x3D1C18) + 8);
                        call(f_00358F50, 0x2147C4, v86, v86);
                    }
                    v92 = 0;
                    call(f_00214468, 0x2147D4, i32(i32(0x3D1C18)));
                    v98 = 0x3D1B38;
                    v99 = i32(0x3D1B38);
                    for (;;) {
                        v92 += 2;
                        call_at(i32(i32(v99) + 0x18), 0x2147F0, v99);
                        v106 = i32(v98 + 4);
                        v98 += 8;
                        call_at(i32(i32(v106) + 0x18), 0x214804, v106);
                        if ((uint32_t)v92 >= (uint32_t)0x22) {
                            if (call(f_001326F8, 0x214824, 0x406880 /* "cenvmap.tex" */) == 0) {
                                i32(0x3D1BC0) = -2;
                            } else {
                                i32(0x3D1BC0) = call(f_00354E08, 0x214838, 0x406880 /* "cenvmap.tex" */, 0);
                            }
                            if (call(f_001326F8, 0x214854, 0x406880 /* "cenvmap.tex" */) == 0) {
                                v136 = -2;
                            } else {
                                v136 = call(f_00354E08, 0x214868, 0x406880 /* "cenvmap.tex" */, 0);
                            }
                            i32(0x3D1BC4) = v136;
                            if (i32(0x3D1B34) != 0) {
                                if (call(f_001326F8, 0x214890, 0x406890 /* "envskyn.tex" */) != 0) {
                                    v151 = u64(0x4068A8);
                                    v152 = u64(0x4068B0);
                                    u64(frame.sp) = u64(0x4068A0 /* "envsky.tex" */);
                                    u64(frame.sp + 8) = v151;
                                    u64(frame.sp + 0x10) = v152;
                                    v154 = u64(0x4068C0);
                                    v155 = i32(0x4068C8);
                                    u64(frame.sp + 0x18) = u64(0x4068B8 /* "kyn.tex" */);
                                    u64(frame.sp + 0x20) = v154;
                                    i32(frame.sp + 0x28) = v155;
                                    call(f_0034CA70, 0x214900, frame.sp, 1);
                                }
                                if (i32(0x3D1B34) != 0) {
                                    v168 = 0x4068D0 /* "envroadn.tex" */;
                                    if (call(f_001326F8, 0x214918, 0x4068D0 /* "envroadn.tex" */) != 0) goto L214934;
                                }
                            }
                            v168 = 0x4068E0 /* "envroad.tex" */;
L214934:
                            i32(0x3D1B1C) = call(f_00355290, 0x21493C, v168, 0);
                            i32(0x3D1B18) = call(f_0034CE78, 0x21494C, 0x4068F0 /* "envsky.mod" */);
                            goto L214964;
                        }
                        v99 = i32(v98);
                    }
                }
            }
        }
    }
L214964:
    v186 = 0;
    v187 = 0x3D1BC8;
    for (;;) {
        i32(v187) = -1;
        v186 += 0xA;
        i32(v187 + 4) = -1;
        i32(v187 + 8) = -1;
        i32(v187 + 0xC) = -1;
        i32(v187 + 0x10) = -1;
        i32(v187 + 0x14) = -1;
        i32(v187 + 0x18) = -1;
        i32(v187 + 0x1C) = -1;
        i32(v187 + 0x20) = -1;
        i32(v187 + 0x24) = -1;
        v187 += 0x28;
        if ((uint32_t)v186 >= (uint32_t)0x14) return ret(i32(0x3D1C18) != 0);
    }
}
DECOMP_PORT_INSIDE(00214678, kDiffNoResult)

static void decomp_00214AE0(void) {
    Frame frame(0x20);
    if (i32(0x3C39D4) != 0) return ret(0x3C0000);
    call(f_00357EC8, 0x214B08, i32(i32(0x3D1C18) + 4));
    return tail(frame, f_00357EC8, i32(i32(0x3D1C18) + 8));
}
DECOMP_PORT(00214AE0, 0)

static void decomp_00214B30(void) {
    Frame frame(0x20);
    call(f_003592A0, 0x214B4C, i32(i32(0x3D1C18) + 4));
    return tail(frame, f_003592A0, i32(i32(0x3D1C18) + 8));
}
DECOMP_PORT(00214B30, kDiffNoResult)

static void decomp_00214C98(void) {
    Frame frame(0x20);
    if (i32(0x3C39D4) != 0) return ret(0x3C0000);
    call(f_0034F760, 0x214CB8);
    call(f_0034DFE0, 0x214CC0, 2);
    call(f_0034DFE0, 0x214CC8, 4);
    call(f_0034DFE0, 0x214CD0, 8);
    int32_t v23 = i32(0x3D1B48);
    call_at(i32(i32(v23) + 0x20), 0x214CE8, v23, 0);
    int32_t v31 = i32(0x3D1B5C);
    call_at(i32(i32(v31) + 0x20), 0x214CFC, v31, 0);
    return tail(frame, f_0034F710);
}
DECOMP_PORT(00214C98, kDiffNoResult)

static void decomp_00214D20(void) {
    Frame frame(0x2F0);
    int32_t v0 = 0x3C0000;
    if (i32(0x3C39D4) == 0) {
        call(f_0034F760, 0x214D5C);
        call(f_0034DFE0, 0x214D6C, 8);
        call(f_0034DFE0, 0x214D74, 4);
        call(f_0034F9D8, 0x214D7C, frame.sp);
        f32(frame.sp + 0x30) = 1.0f;
        i32(frame.sp + 0x34) = 0;
        i32(frame.sp + 0x38) = 0;
        i32(frame.sp + 0x3C) = 0;
        f32(frame.sp + 0x40) = 1.0f;
        i32(frame.sp + 0x44) = 0;
        i32(frame.sp + 0x48) = 0;
        i32(frame.sp + 0x4C) = 0;
        f32(frame.sp + 0x50) = 1.0f;
        int32_t v33 = i32(0x3D1B18);
        i32(frame.sp + 0x54) = 0;
        i32(frame.sp + 0x58) = 0;
        i32(frame.sp + 0x5C) = 0;
        u64(frame.sp + 0x54) = u64(frame.sp + 0x24);
        i32(frame.sp + 0x5C) = i32(frame.sp + 0x2C);
        call(f_0034BF78, 0x214DDC, v33, frame.sp + 0x30);
        int32_t v39 = call(f_00211368, 0x214DE4);
        int32_t v59 = call(f_00211420, 0x214DEC) + v39 * 0xE4 + 4;
        u64(frame.sp + 0x60) = u64(v59 + 0x60);
        int32_t v62 = i32(v59 + 0x80);
        u64(frame.sp + 0x70) = u64(v59 + 0x78);
        i32(frame.sp + 0x78) = v62;
        Num r65 = f32(v59 + 0x5C) * 0.5f;
        Num r66 = f32(frame.sp + 0x60);
        Num r67 = -f32(frame.sp + 0x64);
        Num r68 = f32(v59 + 0x58);
        i32(frame.sp + 0x84) = 0;
        Num r69 = r65 - 1.0f;
        f32(frame.sp + 0x88) = r66;
        f32(frame.sp + 0x80) = r67;
        Num r71 = f32(frame.sp + 0x74);
        Num r72 = f32(v59 + 0x54);
        Num r74 = f32(frame.sp + 0x84);
        Num r81 = f32(frame.sp + 0x70) * r67 + r71 * r74 + f32(frame.sp + 0x78) * r66;
        int32_t v85 = i32(v59 + 0x74);
        u64(frame.sp + 0x80) = u64(v59 + 0x6C);
        i32(frame.sp + 0x88) = v85;
        i32(frame.sp + 0xA0) = -1;
        f32(frame.sp + 0xA8) = r74;
        Num r87 = r65 * r81;
        f32(frame.sp + 0xAC) = r74;
        f32(frame.sp + 0x98) = r74;
        f32(frame.sp + 0x94) = -(r71 + r71);
        f32(frame.sp + 0x90) = r81 + r81 - max(-r69, min(r72, r69)) * r71;
        Num r92 = call_f(f_0039C750, 0x214EE8, Num(r68 * 0.04f), Num(1.0f));
        u64(frame.sp + 0xF0) = u64(frame.sp + 0x90);
        u64(frame.sp + 0xF8) = u64(frame.sp + 0x98);
        u64(frame.sp + 0x100) = u64(frame.sp + 0xA0);
        u64(frame.sp + 0x108) = u64(frame.sp + 0xA8);
        Num r97 = r65 + r65;
        f32(frame.sp + 0xF0) = f32(frame.sp + 0xF0) - r65;
        f32(frame.sp + 0xF4) = f32(frame.sp + 0xF4) - r87;
        f32(frame.sp + 0x108) = 0.125f;
        f32(frame.sp + 0xF8) = f32(frame.sp + 0xF8) - 120.0f;
        f32(frame.sp + 0x10C) = r92 - 4.0f;
        u64(frame.sp + 0x130) = u64(frame.sp + 0xF0);
        u64(frame.sp + 0x138) = u64(frame.sp + 0xF8);
        u64(frame.sp + 0x140) = u64(frame.sp + 0x100);
        u64(frame.sp + 0x148) = u64(frame.sp + 0x108);
        f32(frame.sp + 0x148) = 0.75f;
        f32(frame.sp + 0x130) = f32(frame.sp + 0x130) + r97;
        f32(frame.sp + 0x134) = f32(frame.sp + 0x134) + (r87 + r87);
        u64(frame.sp + 0x110) = u64(frame.sp + 0xF0);
        u64(frame.sp + 0x118) = u64(frame.sp + 0xF8);
        u64(frame.sp + 0x120) = u64(frame.sp + 0x100);
        u64(frame.sp + 0x128) = u64(frame.sp + 0x108);
        f32(frame.sp + 0x12C) = r92 + 4.0f;
        Num r137 = r81 * 12.0f;
        f32(frame.sp + 0x118) = f32(frame.sp + 0x118) + 240.0f;
        u64(frame.sp + 0x150) = u64(frame.sp + 0x110);
        u64(frame.sp + 0x158) = u64(frame.sp + 0x118);
        u64(frame.sp + 0x160) = u64(frame.sp + 0x120);
        u64(frame.sp + 0x168) = u64(frame.sp + 0x128);
        f32(frame.sp + 0x168) = 0.75f;
        f32(frame.sp + 0x150) = f32(frame.sp + 0x150) + r97;
        u64(frame.sp + 0xB0) = u64(frame.sp + 0xF0);
        u64(frame.sp + 0xB8) = u64(frame.sp + 0xF8);
        u64(frame.sp + 0xC0) = u64(frame.sp + 0x100);
        u64(frame.sp + 0xC8) = u64(frame.sp + 0x108);
        f32(frame.sp + 0xC8) = r74;
        f32(frame.sp + 0xB0) = f32(frame.sp + 0xB0) - 20.0f;
        u64(frame.sp + 0xD0) = u64(frame.sp + 0x110);
        u64(frame.sp + 0xD8) = u64(frame.sp + 0x118);
        u64(frame.sp + 0xE0) = u64(frame.sp + 0x120);
        u64(frame.sp + 0xE8) = u64(frame.sp + 0x128);
        f32(frame.sp + 0xD0) = f32(frame.sp + 0xD0) - 20.0f;
        f32(frame.sp + 0xE8) = r74;
        u64(frame.sp + 0x170) = u64(frame.sp + 0x130);
        u64(frame.sp + 0x178) = u64(frame.sp + 0x138);
        u64(frame.sp + 0x180) = u64(frame.sp + 0x140);
        u64(frame.sp + 0x188) = u64(frame.sp + 0x148);
        f32(frame.sp + 0x188) = 1.0f;
        f32(frame.sp + 0x170) = f32(frame.sp + 0x170) - r137;
        f32(frame.sp + 0x174) = f32(frame.sp + 0x174) + 12.0f;
        u64(frame.sp + 0x190) = u64(frame.sp + 0x150);
        u64(frame.sp + 0x198) = u64(frame.sp + 0x158);
        u64(frame.sp + 0x1A0) = u64(frame.sp + 0x160);
        u64(frame.sp + 0x1A8) = u64(frame.sp + 0x168);
        f32(frame.sp + 0x1A8) = 1.0f;
        f32(frame.sp + 0x190) = f32(frame.sp + 0x190) - r137;
        f32(frame.sp + 0x194) = f32(frame.sp + 0x194) + 12.0f;
        uint64_t v174 = u64(0x406940);
        uint64_t v175 = u64(0x406948);
        u64(frame.sp + 0x1B0) = u64(0x406938);
        u64(frame.sp + 0x1B8) = v174;
        u64(frame.sp + 0x1C0) = v175;
        int32_t v177 = i32(0x406958);
        u64(frame.sp + 0x1C8) = u64(0x406950);
        i32(frame.sp + 0x1D0) = v177;
        f32(frame.sp + 0x1E0) = 1.0f;
        f32(frame.sp + 0x1E4) = r74;
        f32(frame.sp + 0x1E8) = r74;
        f32(frame.sp + 0x1EC) = r74;
        f32(frame.sp + 0x1F0) = 1.0f;
        f32(frame.sp + 0x1F4) = r74;
        f32(frame.sp + 0x1F8) = r74;
        f32(frame.sp + 0x1FC) = r74;
        f32(frame.sp + 0x200) = 1.0f;
        f32(frame.sp + 0x204) = r74;
        f32(frame.sp + 0x208) = r74;
        f32(frame.sp + 0x20C) = r74;
        Num r182 = call_f(f_0039C628, 0x215290, Num(f32(frame.sp + 0x60)), Num(f32(frame.sp + 0x64)));
        f32(frame.sp + 0x214) = r182;
        f32(frame.sp + 0x210) = r74;
        f32(frame.sp + 0x218) = r74;
        Num r189 = call_f(f_0039BB28, 0x2152B0, r182);
        Num r194 = call_f(f_0039BD68, 0x2152BC, r182);
        f32(frame.sp + 0x220) = r189;
        f32(frame.sp + 0x224) = r74;
        f32(frame.sp + 0x22C) = r74;
        f32(frame.sp + 0x228) = -r194;
        f32(frame.sp + 0x230) = 1.0f;
        f32(frame.sp + 0x238) = r194;
        f32(frame.sp + 0x240) = r189;
        f32(frame.sp + 0x234) = r74;
        f32(frame.sp + 0x23C) = r74;
        Num r199 = call_f(f_0039BB28, 0x2152EC, r74);
        Num r204 = call_f(f_0039BD68, 0x2152F8, r74);
        f32(frame.sp + 0x270) = r199;
        f32(frame.sp + 0x260) = r199;
        f32(frame.sp + 0x250) = 1.0f;
        f32(frame.sp + 0x254) = r74;
        f32(frame.sp + 0x258) = r74;
        f32(frame.sp + 0x26C) = -r204;
        f32(frame.sp + 0x25C) = r74;
        f32(frame.sp + 0x264) = r204;
        f32(frame.sp + 0x268) = r74;
        Num r207 = f32(frame.sp + 0x220);
        Num r208 = f32(frame.sp + 0x258);
        Num r209 = f32(frame.sp + 0x260);
        Num r210 = f32(frame.sp + 0x264);
        Num r211 = f32(frame.sp + 0x254);
        Num r212 = f32(frame.sp + 0x25C);
        Num r213 = f32(frame.sp + 0x22C);
        Num r214 = f32(frame.sp + 0x238);
        Num r215 = f32(frame.sp + 0x268);
        Num r219 = f32(frame.sp + 0x26C);
        Num r223 = f32(frame.sp + 0x270);
        Num r227 = f32(frame.sp + 0x230);
        Num r228 = f32(frame.sp + 0x23C);
        Num r229 = f32(frame.sp + 0x224);
        Num r230 = f32(frame.sp + 0x228);
        Num r234 = f32(frame.sp + 0x234);
        Num r238 = f32(frame.sp + 0x240);
        f32(frame.sp + 0x220) = r207 * 1.0f + r213 * r211 + r214 * r208;
        f32(frame.sp + 0x22C) = r207 * r212 + r213 * r209 + r214 * r210;
        f32(frame.sp + 0x238) = r207 * r215 + r213 * r219 + r214 * r223;
        f32(frame.sp + 0x224) = r229 * 1.0f + r227 * r211 + r228 * r208;
        f32(frame.sp + 0x230) = r229 * r212 + r227 * r209 + r228 * r210;
        f32(frame.sp + 0x23C) = r229 * r215 + r227 * r219 + r228 * r223;
        f32(frame.sp + 0x228) = r230 * 1.0f + r234 * r211 + r238 * r208;
        f32(frame.sp + 0x234) = r230 * r212 + r234 * r209 + r238 * r210;
        f32(frame.sp + 0x240) = r230 * r215 + r234 * r219 + r238 * r223;
        Num r253 = call_f(f_0039BB28, 0x2153FC, r74);
        Num r258 = call_f(f_0039BD68, 0x215408, r74);
        f32(frame.sp + 0x250) = r253;
        f32(frame.sp + 0x260) = r253;
        f32(frame.sp + 0x26C) = r74;
        f32(frame.sp + 0x254) = r258;
        f32(frame.sp + 0x25C) = -r258;
        f32(frame.sp + 0x258) = r74;
        f32(frame.sp + 0x264) = r74;
        f32(frame.sp + 0x268) = r74;
        f32(frame.sp + 0x270) = 1.0f;
        Num r262 = f32(frame.sp + 0x254);
        Num r263 = f32(frame.sp + 0x220);
        Num r264 = f32(frame.sp + 0x258);
        Num r265 = f32(frame.sp + 0x260);
        Num r266 = f32(frame.sp + 0x264);
        Num r267 = f32(frame.sp + 0x250);
        Num r268 = f32(frame.sp + 0x25C);
        Num r269 = f32(frame.sp + 0x22C);
        Num r270 = f32(frame.sp + 0x238);
        Num r271 = f32(frame.sp + 0x26C);
        Num r274 = r263 * r268 + r269 * r265 + r270 * r266;
        Num r275 = f32(frame.sp + 0x268);
        Num r281 = r263 * r275 + r269 * r271 + r270 * 1.0f;
        Num r282 = f32(frame.sp + 0x230);
        Num r283 = f32(frame.sp + 0x23C);
        Num r284 = f32(frame.sp + 0x224);
        Num r287 = r284 * r267 + r282 * r262 + r283 * r264;
        Num r290 = r284 * r275 + r282 * r271 + r283 * 1.0f;
        Num r291 = f32(frame.sp + 0x228);
        Num r294 = r284 * r268 + r282 * r265 + r283 * r266;
        Num r295 = f32(frame.sp + 0x234);
        Num r296 = f32(frame.sp + 0x240);
        Num r299 = r291 * r267 + r295 * r262 + r296 * r264;
        f32(frame.sp + 0x220) = r263 * r267 + r269 * r262 + r270 * r264;
        Num r302 = r291 * r268 + r295 * r265 + r296 * r266;
        f32(frame.sp + 0x238) = r281;
        f32(frame.sp + 0x22C) = r274;
        Num r305 = r291 * r275 + r295 * r271 + r296 * 1.0f;
        f32(frame.sp + 0x224) = r287;
        f32(frame.sp + 0x230) = r294;
        f32(frame.sp + 0x23C) = r290;
        f32(frame.sp + 0x228) = r299;
        f32(frame.sp + 0x234) = r302;
        f32(frame.sp + 0x240) = r305;
        int32_t v306 = i32(0x3D1B1C);
        Num r307 = f32(frame.sp + 0x1E0);
        Num r308 = f32(frame.sp + 0x220);
        Num r309 = f32(frame.sp + 0x1EC);
        Num r310 = f32(frame.sp + 0x1F8);
        Num r317 = f32(frame.sp + 0x1E4);
        Num r321 = f32(frame.sp + 0x1F0);
        Num r322 = f32(frame.sp + 0x1FC);
        Num r323 = f32(frame.sp + 0x1E8);
        Num r327 = f32(frame.sp + 0x1F4);
        Num r331 = f32(frame.sp + 0x200);
        f32(frame.sp + 0x1E0) = r307 * r308 + r309 * r287 + r310 * r299;
        f32(frame.sp + 0x1EC) = r307 * r274 + r309 * r294 + r310 * r302;
        f32(frame.sp + 0x1F8) = r307 * r281 + r309 * r290 + r310 * r305;
        f32(frame.sp + 0x1E4) = r317 * r308 + r321 * r287 + r322 * r299;
        f32(frame.sp + 0x1F0) = r317 * r274 + r321 * r294 + r322 * r302;
        f32(frame.sp + 0x1FC) = r317 * r281 + r321 * r290 + r322 * r305;
        f32(frame.sp + 0x1E8) = r323 * r308 + r327 * r287 + r331 * r299;
        f32(frame.sp + 0x1F4) = r323 * r274 + r327 * r294 + r331 * r302;
        f32(frame.sp + 0x200) = r323 * r281 + r327 * r290 + r331 * r305;
        u64(frame.sp + 0x204) = u64(frame.sp + 0x24);
        i32(frame.sp + 0x20C) = i32(frame.sp + 0x2C);
        call(f_0034F928, 0x2155E8, v306, frame.sp + 0x1E0);
        Num r353 = call_f(f_0034F4A8, 0x2155F8, Num(-8.0f));
        call(f_0034DB70, 0x215610, frame.sp + 0xB0, kKeep, frame.sp + 0x1B0, 0x12);
        call(f_0034F888, 0x215618);
        call(f_0034F4A8, 0x215620, r353);
        v0 = call(f_0034F710, 0x215628);
    }
    return ret(v0);
}
DECOMP_PORT(00214D20, kDiffNoResult)
