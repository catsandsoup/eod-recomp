// Pictures: loading, unpacking, drawing and hit tests.
// Limits: a picture for one texture is at most 512 x 512.
// Files: ~.tex.
// Names it looks up (settings, widgets, parts): jpeg, texArray.
// State: 0x3DC968, 0x4C9688, 0x4282D0, 0x4282C8, 0x4C968C.
// Called by: widgets, widgets_scroll, widgets_events, widgets_more, car_viewer, menu_save_names, credits, loading_screen, paint_shop.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/canvas.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_00132528(void), f_00132638(void), f_00294D40(void);
void f_00297A00(void), f_00297B60(void), f_00331DF0(void), f_00331E48(void), f_0033ED70(void), f_00342778(void), f_00342830(void);
void f_00348C40(void), f_003492D0(void), f_00349760(void), f_003497F8(void), f_00349A18(void), f_00349C18(void), f_00349CA8(void);
void f_0034A0C8(void), f_0034A258(void), f_0034AF70(void), f_0034CC60(void), f_0034DB70(void), f_0034F888(void), f_0034F988(void);
void f_00350210(void), f_003517F0(void), f_00351C10(void), f_00351DB0(void), f_00354EE0(void), f_00355208(void), f_003557D8(void);
void f_003A738C(void), f_003A74B8(void), f_003A778C(void), f_003A78A0(void);
}

using namespace decomp_lang;

// ImageLoad
static void decomp_00349078(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v38;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 4) = 0;
    int32_t v13 = call(f_00132638, 0x3490B4, self, 0x494D4147, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    int32_t v17 = i32(frame.sp);
    if (v13 == 0) {
        call(f_00331E48, 0x34911C, 0x428290 /* "Empty image: %s" */, self, v17);
        v38 = 0;
    } else {
        if (v17 != 3) call(f_00331DF0, 0x3490DC, 0x4282A0 /* "image: %s is wrong version (%x != %x)" */, self, v17, 3);
        if (i32(frame.sp + 0xC) != 0) call(f_00349C18, 0x3490F0, v13);
        if (i32(frame.sp + 8) != 0) call(f_00349CA8, 0x349104, v13, self);
        v38 = v13;
    }
    return ret(v38);
}
DECOMP_PORT(00349078, 0)

// ImageDrawFormat
static void decomp_00349138(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = i32(self + 8);
    int32_t v10 = 3;
    if (v9 != 0) {
        int32_t v11 = u8(self + 0x10);
        int32_t v12 = v11 != v10;
        v10 = 1;
        if (v12 != 0) {
            if (v11 != v10) {
                v10 = 2;
                if (v11 == 0 || v11 == 2) {
                    v10 = i32(self + 0x1C);
                    int32_t k = 0;
                    int32_t v45 = i32(v10);
                    if (v9 > 0) {
                        int32_t v46 = v45;
                        int32_t v47 = i32(v46);
                        for (;;) {
                            ++k;
                            v46 += 4;
                            call(f_00354EE0, 0x349234, v47);
                            v10 = k < i32(self + 8);
                            if (v10 == 0) break;
                            v47 = i32(v46);
                        }
                    }
                    if (v45 != 0) return tail(frame, f_0012DC38, v45);
                }
            } else {
                int32_t j = 0;
                if (v9 > 0) {
                    int32_t v29 = i32(self + 0x1C);
                    for (;;) {
                        int32_t v30 = j * 4;
                        ++j;
                        int32_t v32 = i32(v30 + v29);
                        call(f_00355208, 0x3491E0, i32(v32));
                        call(f_0012DC30, 0x3491E8, v32);
                        v10 = j < i32(self + 8);
                        if (v10 == 0) break;
                        v29 = i32(self + 0x1C);
                    }
                }
            }
        } else {
            int32_t i = 0;
            if (v9 > 0) {
                int32_t v14 = i32(self + 0x1C);
                for (;;) {
                    int32_t v15 = i * 4;
                    ++i;
                    int32_t v17 = i32(v15 + v14);
                    call(f_00355208, 0x349190, i32(v17));
                    call(f_0012DC30, 0x349198, v17);
                    v10 = i < i32(self + 8);
                    if (v10 == 0) break;
                    v14 = i32(self + 0x1C);
                }
            }
        }
    }
    return ret(v10);
}
DECOMP_PORT(00349138, 0)

// ImageFree
static void decomp_00349288(void) {
    const int32_t self = arg(0);
    // reads register 2 on entry: v7
    if (self == 0) return;
    return tail(f_00132528, self, 0x349138, 0);
}
DECOMP_PORT(00349288, 0)

// ImageDraw
static void decomp_003492A8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    // reads register 2 on entry: v12
    if (self == 0) return;
    return tail(f_0034A0C8, self, b, x0, x1, x2, Num(to_float(i32(self))), Num(to_float(i32(self + 4))));
}
DECOMP_PORT(003492A8, 0)

// gxDrawImage
static void decomp_003492D0(void) {
    Frame frame(0x140);
    int32_t v41 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    const Num x5 = arg_f(5);
    const Num x6 = arg_f(6);
    const Num x7 = arg_f(7);
    Num r129;
    Num r131;
    int32_t v132;
    int32_t v42;
    int32_t v55;
    int32_t v56;
    int32_t v57;
    int32_t v59;
    int32_t v62;
    int32_t v71;
    int32_t v203;
    Num r80;
    Num r88;
    Num r93;
    Num r94;
    Num r95;
    Num r96;
    int32_t v97;
    int32_t v104;
    int32_t v108;
    int32_t v111;
    int32_t v112;
    if (self != 0 && b >= 0) {
        v41 = 3;
        if (b < i32(self + 8)) {
            v42 = u8(self + 0x10);
            if (v42 != v41 && v42 != 1) {
                if (v42 == 2) {
                    v41 = i32(self + 0x1C);
                    goto L34937C;
                }
                if (v42 != 0) {
                    v41 = call(f_00331DF0, 0x349718, 0x4282D8 /* "gxDrawImage: unknown compression type %d (0x%x)" */, u8(self + 0x10), self, x0, x1, x2, x3, x4, x5, x6, x7);
                    return ret(v41);
                }
            }
            v41 = i32(self + 0x1C);
L34937C:
            if (i32(v41) != 0) {
                v55 = i32(self);
                v41 = v55 < 0x201;
                if (v41 != 0) {
                    v56 = i32(self + 4);
                    v41 = v56 < 0x201;
                    v57 = v56 < v55;
                    if (v41 != 0) {
                        v59 = v57 == 0 ? v56 : v55;
                        v62 = v59 < 0x101;
                        if (v59 >= 0x201) {
                            call(f_00331DF0, 0x3493CC, 0x428240 /* "Image too big for largest texture. (width or height = %d)" */, v59, v55, x0, x1, x2, x3, x4, x5, x6, x7);
                            v55 = i32(self);
                            v56 = i32(self + 4);
                            v62 = v59 < 0x101;
                        }
                        if (v62 != 0) {
                            if (v59 < 0x81) {
                                if (v59 < 0x41) {
                                    if (v59 < 0x21) {
                                        v71 = v59 >= 0x11 ? 0x20 : 0x10;
                                    } else {
                                        v71 = 0x40;
                                    }
                                } else {
                                    v71 = 0x80;
                                }
                            } else {
                                v71 = 0x100;
                            }
                        } else {
                            v71 = 0x200;
                        }
                        r80 = to_float(v71);
                        r88 = 0.5f / r80;
                        r93 = x6 + r88;
                        r94 = x5 + r88;
                        r95 = (f32(frame.sp + 0x140) * to_float(v56) - 0.5f) / r80;
                        r96 = (x7 * to_float(v55) - 0.5f) / r80;
                        v97 = call(f_00294D40, 0x34947C);
                        call(f_0034CC60, 0x349484, v97);
                        v104 = u8(self + 0x10);
                        if (v104 != 3) {
                            if (v104 != 1) {
                                call(f_0034F988, 0x3494F8, i32(b * 4 + i32(i32(self + 0x1C))));
                                goto L3494F8;
                            }
                            v108 = i32(self + 0x1C);
                            v111 = b * 4;
                            if (i32(v108) == 0) {
                                v112 = i32(v111);
                                goto L3494D4;
                            }
                        } else {
                            v108 = i32(self + 0x1C);
                            v111 = b * 4;
                            if (i32(v108) == 0) {
                                v112 = i32(v111);
                                goto L3494D4;
                            }
                        }
                        v112 = i32(v111 + v108);
L3494D4:
                        call(f_0034F988, 0x3494DC, i32(v112));
L3494F8:
                        r129 = x0 + x3;
                        r131 = x1 - x4;
                        v132 = call(f_00297A00, 0x34950C, -1);
                        call(f_00297B60, 0x349538, frame.sp + 0x80, v132, (int32_t)0xFF000000u, x0, x1, x2, r94, r93);
                        u64(frame.sp) = u64(frame.sp + 0x80);
                        u64(frame.sp + 8) = u64(frame.sp + 0x88);
                        u64(frame.sp + 0x10) = u64(frame.sp + 0x90);
                        u64(frame.sp + 0x18) = u64(frame.sp + 0x98);
                        call(f_00297B60, 0x34959C, frame.sp + 0x80, v132, (int32_t)0xFF000000u, r129, x1, x2, r96, r93);
                        u64(frame.sp + 0x20) = u64(frame.sp + 0x80);
                        u64(frame.sp + 0x28) = u64(frame.sp + 0x88);
                        u64(frame.sp + 0x30) = u64(frame.sp + 0x90);
                        u64(frame.sp + 0x38) = u64(frame.sp + 0x98);
                        call(f_00297B60, 0x349600, frame.sp + 0x80, v132, (int32_t)0xFF000000u, x0, r131, x2, r94, r95);
                        u64(frame.sp + 0x40) = u64(frame.sp + 0x80);
                        u64(frame.sp + 0x48) = u64(frame.sp + 0x88);
                        u64(frame.sp + 0x50) = u64(frame.sp + 0x90);
                        u64(frame.sp + 0x58) = u64(frame.sp + 0x98);
                        call(f_00297B60, 0x349664, frame.sp + 0x80, v132, (int32_t)0xFF000000u, r129, r131, x2, r96, r95);
                        u64(frame.sp + 0x60) = u64(frame.sp + 0x80);
                        u64(frame.sp + 0x68) = u64(frame.sp + 0x88);
                        u64(frame.sp + 0x70) = u64(frame.sp + 0x90);
                        u64(frame.sp + 0x78) = u64(frame.sp + 0x98);
                        v203 = i32(0x4282D0);
                        u64(frame.sp + 0x80) = u64(0x4282C8);
                        i32(frame.sp + 0x88) = v203;
                        call(f_0034DB70, 0x3496E0, frame.sp, kKeep, frame.sp + 0x80, 6);
                        call(f_0034F888, 0x3496E8);
                        v41 = i32(self + 0x1C);
                        if (i32(v41) == 0) v41 = call(f_0012DC30, 0x349700, 0);
                    }
                }
            }
        }
    }
    return ret(v41);
}
DECOMP_PORT(003492D0, 0)

// ImageTextureName
static void decomp_00349760(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v20;
    int32_t v11 = call(f_003A74B8, 0x349784, b, 0x2F);
    if (v11 == 0) {
        call(f_003A778C, 0x3497A8, self, b);
        v20 = self;
    } else {
        call(f_003A778C, 0x349798, self, v11);
        v20 = self;
    }
    int32_t v26 = call(f_003A74B8, 0x3497B4, v20, 0x2E);
    if (v26 != 0) i8(v26) = 0;
    if ((uint32_t)(call(f_003A78A0, 0x3497C4, self) + 5) >= (uint32_t)0x10) i8(self + 0xA) = 0;
    return tail(frame, f_003A738C, self, 0x428350 /* "~.tex" */);
}
DECOMP_PORT(00349760, kDiffNoResult)

// ImageUploadPart
static void decomp_003497F8(void) {
    Frame frame(0xB0);
    int32_t v22 = result();
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v23;
    int32_t v24;
    int32_t v26;
    int32_t v27;
    int32_t v36;
    int32_t v42;
    int32_t v43;
    int32_t v65;
    int32_t v67;
    int32_t v80;
    int32_t v82;
    int32_t v84;
    int32_t v86;
    int32_t v97;
    int32_t v101;
    if (self != 0 && d >= 0) {
        v22 = d < i32(self + 8);
        v23 = 0;
        if (v22 != 0) {
            v24 = i32(self + 0x1C);
            v26 = -1;
            if (i32(v24) != 0) {
                if (i32(self + 0xC) != 3) {
                    v82 = 5;
                    v84 = d * 4 + v24;
                } else {
                    v80 = i8(0x3DC968);
                    v82 = v80;
                    v84 = d * 4 + v24;
                    if (v80 != 5) {
                        v86 = i32(self) * 2;
                        goto L349974;
                    }
                }
                v86 = i32(self) * 4;
L349974:
                call(f_0033ED70, 0x349988, frame.sp, v82, i32(v84), i32(self), i32(self + 4), v86);
            } else {
                v27 = i32(self + 0xC);
                if (v27 == 3) {
                    v26 = i8(0x3DC968);
                } else {
                    if (v27 != 4) {
                        call(f_00331DF0, 0x34987C, 0x428358 /* "Illegal number of channels: %d" */, v27, v24, d, e);
                        v36 = i32(self);
                        goto L349898;
                    }
                    v26 = 5;
                }
                v36 = i32(self);
L349898:
                v42 = v36 * i32(self + 4);
                if (v26 != 5) {
                    v43 = v42 * 2;
                } else {
                    v43 = v42 * 4;
                }
                v23 = call(f_0012E7D0, 0x3498C0, v43, 0x428378 /* "jpeg" */);
                call(f_0034AF70, 0x3498F8, v23, i32(d * 4 + i32(self + 0x18)), i32(self), i32(self + 4), i32(self + 0xC), v26, kKeep, 0);
                v65 = v26;
                if (v26 != 5) {
                    v67 = i32(self) * 2;
                } else {
                    v67 = i32(self) * 4;
                }
                call(f_0033ED70, 0x34992C, frame.sp, v65, v23, i32(self), i32(self + 4), v67);
            }
            v97 = i8(frame.sp);
            if (e != 0) {
                if (v97 != 5) {
                    v101 = b;
                    if (v97 != 1) goto L3499C0;
                }
                call(f_00342830, 0x3499B4, frame.sp, b, c);
                v22 = i32(self + 0x1C);
                goto L3499D0;
            }
            v101 = b;
L3499C0:
            call(f_00342778, 0x3499CC, frame.sp, v101, c);
            v22 = i32(self + 0x1C);
L3499D0:
            if (i32(v22) == 0 && v23 != 0) v22 = call(f_0012DC38, 0x3499EC, v23);
        }
    }
    return ret(v22);
}
DECOMP_PORT(003497F8, kDiffNoResult)

// ImageMakeTextures
static void decomp_00349A18(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v28;
    int32_t v49;
    int32_t v106;
    int32_t v12 = i32(self + 4);
    int32_t v13 = i32(self);
    int32_t v15 = v12 < v13 ? v13 : v12;
    if (v15 >= 0x201) call(f_00331DF0, 0x349A6C, 0x428240 /* "Image too big for largest texture. (width or height = %d)" */, v15);
    if (v15 < 0x101) {
        if (v15 < 0x81) {
            if (v15 < 0x41) {
                if (v15 < 0x21) {
                    v28 = v15 >= 0x11 ? 0x20 : 0x10;
                    if (v28 == -1) {
                        call(f_00331E48, 0x349AE0, 0x428380 /* "image: IPU image %s too big (wid:%d, hit:%d), returning null" */, b, i32(self), i32(self + 4));
                        v49 = i32(self + 0x1C);
                        i32(self + 8) = 0;
                        int32_t v50 = i32(v49);
                        if (v50 == 0) {
                            i32(v49) = 0;
                            return ret(v49);
                        }
                        call(f_0012DC38, 0x349AFC, v50);
                        v49 = i32(self + 0x1C);
                        i32(v49) = 0;
                        return ret(v49);
                    }
                } else {
                    v28 = 0x40;
                }
            } else {
                v28 = 0x80;
            }
        } else {
            v28 = 0x100;
        }
    } else {
        v28 = 0x200;
    }
    int32_t i = 0;
    int32_t v59 = call(f_0012E7D0, 0x349B1C, i32(self + 8) * 4, 0x4283C0 /* "texArray" */);
    if (i32(self + 8) > 0) {
        int32_t v66 = frame.sp;
        for (;;) {
            call(f_00349760, 0x349B40, v66, b);
            int32_t v78 = call(f_003517F0, 0x349B60, frame.sp, i32(0x4C9688), v28, v28, i32(self + 0xC) == 4);
            int32_t v81 = i32(0x4C9688);
            i32(i * 4 + v59) = v78;
            i32(0x4C9688) = v81 + 1;
            if (call(f_00351C10, 0x349B88, v78, frame.sp + 0x40, 0) == 0) {
                v106 = i32(self + 8);
            } else {
                call(f_00348C40, 0x349B98, frame.sp + 0x40);
                call(f_003497F8, 0x349BB0, self, 0, 0, i, 0);
                call(f_00351DB0, 0x349BB8);
                v106 = i32(self + 8);
            }
            ++i;
            v66 = frame.sp;
            if (i >= v106) break;
        }
    }
    v49 = i32(self + 0x1C);
    int32_t v108 = i32(v49);
    if (v108 == 0) {
        i32(v49) = v59;
    } else {
        call(f_0012DC38, 0x349BE4, v108);
        v49 = i32(self + 0x1C);
        i32(v49) = v59;
    }
    return ret(v49);
}
DECOMP_PORT(00349A18, kDiffNoResult)

// ImageFixUp
static void decomp_00349C18(void) {
    const int32_t self = arg(0);
    int32_t v2 = picture_file::part_count(self);
    i32(self + 0x18) = self + 0x20;
    i32(self + 0x1C) = self + v2 * 4 + 0x20;
    int32_t i = 0;
    if (v2 > 0) {
        for (;;) {
            int32_t v10 = i * 4 + self + 0x20;
            ++i;
            i32(v10) = self + i32(v10);
            if (i >= v2) break;
        }
    }
    int32_t v14 = picture_file::packing(self);
    int32_t v17 = 1;
    if (v14 != 3 && v14 != 1) {
        v17 = 2;
        if (v14 != 0 && v14 != 2) return tail(f_00331DF0, 0x4283D0 /* "image_fixup: %s has unknown compression type %d" */);
    }
    return ret(v17);
}
DECOMP_PORT(00349C18, kDiffNoResult)

// ImageUnpack
static void decomp_00349CA8(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v128;
    int32_t v16;
    int32_t v17;
    int32_t v146;
    int32_t v24;
    int32_t v45;
    int32_t v49;
    int32_t v52;
    int32_t v75;
    int32_t v76;
    int32_t v78;
    int32_t v97;
    int32_t v101;
    int32_t v103;
    int32_t v104;
    int32_t v105;
    int32_t v106;
    int32_t v107;
    int32_t v110;
    int32_t v111;
    int32_t v113;
    int32_t v114;
    int32_t v126;
    int32_t v127;
    v16 = i32(self + 0xC);
    v17 = -1;
    if (v16 == 3) {
        v17 = i8(0x3DC968);
    } else {
        if (v16 != 4) {
            call(f_00331DF0, 0x349CFC, 0x428358 /* "Illegal number of channels: %d" */, v16);
            v24 = picture_file::packing(self);
            goto L349D18;
        }
        v17 = 5;
    }
    v24 = picture_file::packing(self);
L349D18:
    if (v24 != 3) {
        if (v24 != 1) {
            v75 = picture_file::width(self) * picture_file::height(self) * picture_file::part_count(self);
            if (v17 != 5) {
                v76 = v75 * 2;
            } else {
                v76 = v75 * 4;
            }
            v78 = i32(self + 0x1C);
            i32(v78) = call(f_0012E7D0, 0x349DF4, v76, 0x428458 /* "jpeg-decompr" */);
            call(f_0034AF70, 0x349E28, i32(i32(self + 0x1C)), i32(i32(self + 0x18)), picture_file::width(self), picture_file::height(self), i32(self + 0xC), v17, kKeep, 0);
            v45 = picture_file::part_count(self);
        } else {
            v49 = picture_file::width(self);
            if (v49 < 0x201) {
                v52 = picture_file::height(self);
                if (v52 < 0x201) {
                    call(f_00350210, 0x349DB8, i32(self + 0x1C), i32(i32(self + 0x18)), v49, v52);
                    v45 = picture_file::part_count(self);
                    goto L349E2C;
                }
            }
            call(f_00331DF0, 0x349DA0, 0x428420 /* "This %d x %d image is too big for the largest texture" */, v49, picture_file::height(self));
            v45 = picture_file::part_count(self);
        }
    } else {
        call(f_00331E48, 0x349D30, 0x428400 /* "image: IPU image encountered" */);
        call(f_003557D8, 0x349D50, i32(self + 0x1C), i32(i32(self + 0x18)), picture_file::width(self), picture_file::height(self), i32(self + 0x14), picture_file::part_count(self));
        v45 = picture_file::part_count(self);
        picture_file::height(self) = quotient(picture_file::height(self), v45);
    }
L349E2C:
    v97 = 1;
    if (1 >= v45) {
        v146 = picture_file::packing(self);
    } else {
        v101 = 4;
        for (;;) {
            v103 = i32(self + 0x1C);
            v104 = picture_file::width(self);
            v105 = picture_file::height(self);
            v106 = v101 + v103;
            v107 = i32(v106 - 4);
            v110 = v104 * v105;
            if (v17 != 5) {
                v111 = v110 * 2;
            } else {
                v111 = v110 * 4;
            }
            i32(v106) = v107 + v111;
            v113 = picture_file::packing(self);
            if (v113 == 3) {
                ++v97;
            } else {
                v114 = v101 + v103;
                if (v113 != 1) {
                    v126 = v104 * v105;
                    v127 = i32(v114 - 4);
                    if (v17 != 5) {
                        v128 = v126 * 2;
                    } else {
                        v128 = v126 * 4;
                    }
                    i32(v114) = v127 + v128;
                    call(f_0034AF70, 0x349F0C, i32(v101 + v103), i32(v101 + i32(self + 0x18)), picture_file::width(self), picture_file::height(self), i32(self + 0xC), v17, kKeep, 0);
                    v45 = picture_file::part_count(self);
                } else {
                    call(f_00350210, 0x349EB0, v103 + v101, i32(v101 + i32(self + 0x18)), picture_file::width(self), picture_file::height(self));
                    v45 = picture_file::part_count(self);
                }
                ++v97;
            }
            v101 += 4;
            if (v97 >= v45) {
                v146 = picture_file::packing(self);
                break;
            }
        }
    }
    if (v146 != 0 && v146 != 2) return ret(2);
    return tail(frame, f_00349A18, self, b);
}
DECOMP_PORT(00349CA8, kDiffNoResult)

// ImagesStaticInit
static void decomp_00349F90(void) {
    Frame frame(0x10);
    call(f_00119290, 0x349FA4, 0x4C9690);
    i32(0x4C968C) = 0x7F000000;
    return ret(0x7F000000);
}
DECOMP_PORT(00349F90, 0)

// gxImageHitTest
static void decomp_00349FC0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v6;
    int32_t v27;
    if (self == 0) {
        v6 = 0;
    } else {
        v6 = 0;
        if (d >= 0) {
            v6 = 0;
            if (d < i32(self + 8) && b >= 0 && c >= 0) {
                v6 = 0;
                if (b < i32(self)) {
                    v6 = 0;
                    if (c < i32(self + 4)) {
                        if (i32(i32(self + 0x1C)) != 0) {
                            v27 = i32(self + 0xC);
                        } else {
                            call(f_00331DF0, 0x34A038, 0x428308 /* "gxImageHitTest--not decompressed???" */, b, c, d);
                            v27 = i32(self + 0xC);
                        }
                        if (v27 != 3 && v27 != 4) {
                            call(f_00331DF0, 0x34A060, 0x428330 /* "gxImageHitTest: bad channels %d" */, v27);
                            v6 = 1;
                        } else {
                            v6 = 1;
                        }
                    }
                }
            }
        }
    }
    return ret(v6);
}
DECOMP_PORT(00349FC0, 0)

// ImageHeight
static void decomp_0034A080(void) {
    const int32_t self = arg(0);
    if (self == 0) return ret(0);
    return ret(picture_file::height(self));
}
DECOMP_PORT(0034A080, 0)

// ImageWidth
static void decomp_0034A098(void) {
    const int32_t self = arg(0);
    if (self == 0) return ret(0);
    return ret(picture_file::width(self));
}
DECOMP_PORT(0034A098, 0)

// ImageStillCount
static void decomp_0034A0B0(void) {
    const int32_t self = arg(0);
    if (self == 0) return ret(0);
    return ret(i32(self + 8));
}
DECOMP_PORT(0034A0B0, 0)

// ImageDrawSized
static void decomp_0034A0C8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    const Num x1 = arg_f(1);
    const Num x2 = arg_f(2);
    const Num x3 = arg_f(3);
    const Num x4 = arg_f(4);
    f32(frame.sp) = 1.0f;
    return ret(call(f_003492D0, 0x34A0EC, self, b, x0, x1, x2, x3, x4, Num(0.0f), Num(0.0f), Num(1.0f)));
}
DECOMP_PORT(0034A0C8, 0)

// ImageLoad2
static void decomp_0034A0F8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v25;
    i32(frame.sp + 8) = 0;
    i32(frame.sp + 0xC) = 0;
    i32(frame.sp + 4) = 0;
    int32_t v13 = call(f_00132638, 0x34A134, self, 0x494D4147, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    int32_t v17 = i32(frame.sp + 0xC);
    if (v13 == 0) {
        call(f_00331E48, 0x34A17C, 0x428290 /* "Empty image: %s" */, self);
        v25 = 0;
    } else {
        if (v17 != 0) call(f_00349C18, 0x34A150, v13);
        if (i32(frame.sp + 8) == 0) {
            v25 = v13;
        } else {
            i32(i32(v13 + 0x1C)) = 0;
            v25 = v13;
        }
    }
    return ret(v25);
}
DECOMP_PORT(0034A0F8, 0)

// ImageFromMemory
static void decomp_0034A198(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00349C18, 0x34A1B4, self);
    i32(i32(self + 0x1C)) = 0;
    return ret(self);
}
DECOMP_PORT(0034A198, 0)

// TextureSizeFor
static void decomp_0034A1D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v16;
    if (self >= 0x201) call(f_00331DF0, 0x34A1F8, 0x428240 /* "Image too big for largest texture. (width or height = %d)" */, self);
    if (self < 0x101) {
        if (self < 0x81) {
            if (self < 0x41) {
                if (self < 0x21) {
                    v16 = self < 0x11 ? 0x10 : 0x20;
                } else {
                    v16 = 0x40;
                }
            } else {
                v16 = 0x80;
            }
        } else {
            v16 = 0x100;
        }
    } else {
        v16 = 0x200;
    }
    return ret(v16);
}
DECOMP_PORT(0034A1D0, 0)

// PixelsConvert
static void decomp_0034A258(void) {
    Frame frame(0x50);
    int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    int32_t v24;
    int32_t v5 = self;
    int32_t v14 = c * d;
    int32_t v17 = b;
    if (g == 0) {
        if (f != 3) {
            if (f >= 4) {
                if (f == 4) {
                    v24 = 0 - v14;
                    if (v14 <= 0) return ret(v24);
                    int32_t v650 = v24 & 3;
                    int32_t v651 = v14;
                    if (v650 != 0) {
                        if (v650 < 3) {
                            int32_t v656 = u8(v17 + 2);
                            if (v650 < 2) {
                                v651 = v14 - 1;
                                int32_t v657 = u8(v17 + 1);
                                int32_t v658 = u8(v17);
                                v17 += e;
                                i16(v5) = (int32_t)((uint32_t)v658 >> 3) | (((v656 * 0x100) & -2048) | ((v657 * 8) & 0x7E0));
                                v5 += 2;
                                v656 = u8(v17 + 2);
                            }
                            --v651;
                            int32_t v666 = u8(v17 + 1);
                            int32_t v667 = u8(v17);
                            v17 += e;
                            i16(v5) = (int32_t)((uint32_t)v667 >> 3) | (((v656 * 0x100) & -2048) | ((v666 * 8) & 0x7E0));
                            v5 += 2;
                        }
                        --v651;
                        int32_t v677 = u8(v17);
                        v24 = ((u8(v17 + 2) * 0x100) & -2048) | ((u8(v17 + 1) * 8) & 0x7E0);
                        v17 += e;
                        i16(v5) = (int32_t)((uint32_t)v677 >> 3) | v24;
                        v5 += 2;
                        if (v651 == 0) return ret(v24);
                    }
                    for (;;) {
                        v651 -= 4;
                        int32_t v693 = v17 + e;
                        i16(v5) = (int32_t)((uint32_t)u8(v17) >> 3) | (((u8(v17 + 2) * 0x100) & -2048) | ((u8(v17 + 1) * 8) & 0x7E0));
                        int32_t v704 = v693 + e;
                        i16(v5 + 2) = (int32_t)((uint32_t)u8(v693) >> 3) | (((u8(v693 + 2) * 0x100) & -2048) | ((u8(v693 + 1) * 8) & 0x7E0));
                        int32_t v715 = v704 + e;
                        i16(v5 + 4) = (int32_t)((uint32_t)u8(v704) >> 3) | (((u8(v704 + 2) * 0x100) & -2048) | ((u8(v704 + 1) * 8) & 0x7E0));
                        v24 = ((u8(v715 + 2) * 0x100) & -2048) | ((u8(v715 + 1) * 8) & 0x7E0);
                        v17 = v715 + e;
                        i16(v5 + 6) = (int32_t)((uint32_t)u8(v715) >> 3) | v24;
                        v5 += 8;
                        if (v651 == 0) return ret(v24);
                    }
                } else {
                    int32_t v626 = v14 * 4;
                    if (f == 5) {
                        v24 = 0 - v626;
                        if (v626 <= 0) return ret(v24);
                        int32_t v638 = v24 & 3;
                        int32_t v639 = v626;
                        if (v638 != 0) {
                            if (v638 < 3) {
                                int32_t v644 = u8(v17);
                                if (v638 < 2) {
                                    self = v5 + 1;
                                    v639 = v626 - 1;
                                    ++v17;
                                    i8(v5) = v644;
                                    v644 = u8(v17);
                                }
                                --v639;
                                ++v17;
                                i8(self) = v644;
                                ++self;
                            }
                            v24 = u8(v17);
                            --v639;
                            ++v17;
                            i8(self) = v24;
                            ++self;
                            if (v639 == 0) return ret(v24);
                        }
                        for (;;) {
                            v639 -= 4;
                            i8(self) = u8(v17);
                            i8(self + 1) = u8(v17 + 1);
                            i8(self + 2) = u8(v17 + 2);
                            v24 = u8(v17 + 3);
                            v17 += 4;
                            i8(self + 3) = v24;
                            self += 4;
                            if (v639 == 0) return ret(v24);
                        }
                    }
                }
            } else {
                if (f == 1) {
                    v24 = 0 - v14;
                    if (v14 <= 0) return ret(v24);
                    int32_t v526 = v24 & 3;
                    int32_t v527 = v14;
                    if (v526 != 0) {
                        if (v526 < 3) {
                            int32_t v531 = u8(v17 + 3);
                            if (v526 < 2) {
                                v527 = v14 - 1;
                                int32_t v532 = u8(v17 + 2);
                                int32_t v533 = u8(v17);
                                int32_t v535 = u8(v17 + 1);
                                v17 += 4;
                                i16(v5) = (int32_t)((uint32_t)v533 >> 4) | ((v531 * 0x100) & -4096) | ((v535 & 0xF0) | ((v532 * 0x10) & 0xF00));
                                v5 += 2;
                                v531 = u8(v17 + 3);
                            }
                            --v527;
                            int32_t v544 = u8(v17 + 2);
                            int32_t v545 = u8(v17);
                            int32_t v547 = u8(v17 + 1);
                            v17 += 4;
                            i16(v5) = (int32_t)((uint32_t)v545 >> 4) | ((v531 * 0x100) & -4096) | ((v547 & 0xF0) | ((v544 * 0x10) & 0xF00));
                            v5 += 2;
                        }
                        --v527;
                        v24 = (int32_t)((uint32_t)u8(v17) >> 4) | ((u8(v17 + 3) * 0x100) & -4096) | ((u8(v17 + 1) & 0xF0) | ((u8(v17 + 2) * 0x10) & 0xF00));
                        v17 += 4;
                        i16(v5) = v24;
                        v5 += 2;
                        if (v527 == 0) return ret(v24);
                    }
                    for (;;) {
                        i16(v5) = (int32_t)((uint32_t)u8(v17) >> 4) | ((u8(v17 + 3) * 0x100) & -4096) | ((u8(v17 + 1) & 0xF0) | ((u8(v17 + 2) * 0x10) & 0xF00));
                        v527 -= 4;
                        i16(v5 + 2) = (int32_t)((uint32_t)u8(v17 + 4) >> 4) | ((u8(v17 + 7) * 0x100) & -4096) | ((u8(v17 + 5) & 0xF0) | ((u8(v17 + 6) * 0x10) & 0xF00));
                        i16(v5 + 4) = (int32_t)((uint32_t)u8(v17 + 8) >> 4) | ((u8(v17 + 0xB) * 0x100) & -4096) | ((u8(v17 + 9) & 0xF0) | ((u8(v17 + 0xA) * 0x10) & 0xF00));
                        v24 = (int32_t)((uint32_t)u8(v17 + 0xC) >> 4) | ((u8(v17 + 0xF) * 0x100) & -4096) | ((u8(v17 + 0xD) & 0xF0) | ((u8(v17 + 0xE) * 0x10) & 0xF00));
                        v17 += 0x10;
                        i16(v5 + 6) = v24;
                        v5 += 8;
                        if (v527 == 0) return ret(v24);
                    }
                }
            }
            return tail(frame, f_00331DF0, 0x428488 /* "format %d not supported" */, f, c, d, e, f, g);
        }
        call(f_00331E48, 0x34AAF0, 0x4284A0 /* "BAZ:::: GX_555" */, b, c, d, e, f, g);
        v24 = 0 - v14;
        if (v14 > 0) {
            int32_t v732 = v24 & 3;
            int32_t v733 = v14;
            if (v732 != 0) {
                if (v732 < 3) {
                    int32_t v738 = u8(v17);
                    if (v732 < 2) {
                        v733 = v14 - 1;
                        int32_t v739 = u8(v17 + 1);
                        int32_t v740 = u8(v17 + 2);
                        v17 += e;
                        i16(v5) = (int32_t)((uint32_t)v740 >> 3) | (((v738 * 0x80) & 0x7C00) | ((v739 * 4) & 0x3E0));
                        v5 += 2;
                        v738 = u8(v17);
                    }
                    --v733;
                    int32_t v748 = u8(v17 + 1);
                    int32_t v749 = u8(v17 + 2);
                    v17 += e;
                    i16(v5) = (int32_t)((uint32_t)v749 >> 3) | (((v738 * 0x80) & 0x7C00) | ((v748 * 4) & 0x3E0));
                    v5 += 2;
                }
                --v733;
                int32_t v759 = u8(v17 + 2);
                v24 = ((u8(v17) * 0x80) & 0x7C00) | ((u8(v17 + 1) * 4) & 0x3E0);
                v17 += e;
                i16(v5) = (int32_t)((uint32_t)v759 >> 3) | v24;
                v5 += 2;
                if (v733 == 0) return ret(v24);
            }
            for (;;) {
                v733 -= 4;
                int32_t v775 = v17 + e;
                i16(v5) = (int32_t)((uint32_t)u8(v17 + 2) >> 3) | (((u8(v17) * 0x80) & 0x7C00) | ((u8(v17 + 1) * 4) & 0x3E0));
                int32_t v786 = v775 + e;
                i16(v5 + 2) = (int32_t)((uint32_t)u8(v775 + 2) >> 3) | (((u8(v775) * 0x80) & 0x7C00) | ((u8(v775 + 1) * 4) & 0x3E0));
                int32_t v797 = v786 + e;
                i16(v5 + 4) = (int32_t)((uint32_t)u8(v786 + 2) >> 3) | (((u8(v786) * 0x80) & 0x7C00) | ((u8(v786 + 1) * 4) & 0x3E0));
                v24 = ((u8(v797) * 0x80) & 0x7C00) | ((u8(v797 + 1) * 4) & 0x3E0);
                v17 = v797 + e;
                i16(v5 + 6) = (int32_t)((uint32_t)u8(v797 + 2) >> 3) | v24;
                v5 += 8;
                if (v733 == 0) break;
            }
        }
    } else {
        if (f != 3) {
            v24 = 1;
            if (f >= 4) {
                if (f == 4) {
                    v24 = call(f_00331E48, 0x34A4CC, 0x428468 /* "jpg:565!!!" */, b, c, d, e, f, g);
                    if (v14 <= 0) return ret(v24);
                    int32_t v204 = v14;
                    if ((v14 & 1) != 0) {
                        int32_t v205 = u16(v5);
                        v204 = v14 - 1;
                        int32_t v206 = u8(v17 + 3);
                        int32_t v209 = u8(v17 + 2);
                        int32_t v211 = 0xFF - v206;
                        int32_t v228 = u8(v17 + 1);
                        int32_t v230 = u8(v17);
                        v17 += 4;
                        v24 = (int32_t)((uint32_t)((int32_t)((uint32_t)(((v205 * 8) & 0xF8) * v211 + v230 * v206) / (uint32_t)0xFF) & 0xFF) >> 3) | ((((int32_t)((uint32_t)(((int32_t)((uint32_t)v205 >> 8) & 0xF8) * v211 + v209 * v206) / (uint32_t)0xFF) & 0xF8) * 0x100) | (((int32_t)((uint32_t)(((int32_t)((uint32_t)v205 >> 3) & 0xFC) * v211 + v228 * v206) / (uint32_t)0xFF) & 0xFC) * 8));
                        i16(v5) = v24;
                        v5 += 2;
                        if (v204 == 0) return ret(v24);
                    }
                    for (;;) {
                        int32_t v255 = u16(v5);
                        int32_t v257 = u8(v17 + 3);
                        v204 -= 2;
                        int32_t v262 = 0xFF - v257;
                        int32_t v287 = u16(v5 + 2);
                        i16(v5) = (int32_t)((uint32_t)((int32_t)((uint32_t)(((v255 * 8) & 0xF8) * v262 + u8(v17) * v257) / (uint32_t)0xFF) & 0xFF) >> 3) | ((((int32_t)((uint32_t)(((int32_t)((uint32_t)v255 >> 8) & 0xF8) * v262 + u8(v17 + 2) * v257) / (uint32_t)0xFF) & 0xF8) * 0x100) | (((int32_t)((uint32_t)(((int32_t)((uint32_t)v255 >> 3) & 0xFC) * v262 + u8(v17 + 1) * v257) / (uint32_t)0xFF) & 0xFC) * 8));
                        int32_t v315 = u8(v17 + 7);
                        int32_t v316 = u8(v17 + 6);
                        v24 = 0xFF - v315;
                        int32_t v317 = u8(v17 + 5);
                        int32_t v324 = u8(v17 + 4);
                        v17 += 8;
                        i16(v5 + 2) = (int32_t)((uint32_t)((int32_t)((uint32_t)(((v287 * 8) & 0xF8) * v24 + v324 * v315) / (uint32_t)0xFF) & 0xFF) >> 3) | ((((int32_t)((uint32_t)(((int32_t)((uint32_t)v287 >> 8) & 0xF8) * v24 + v316 * v315) / (uint32_t)0xFF) & 0xF8) * 0x100) | (((int32_t)((uint32_t)(((int32_t)((uint32_t)v287 >> 3) & 0xFC) * v24 + v317 * v315) / (uint32_t)0xFF) & 0xFC) * 8));
                        v5 += 4;
                        if (v204 == 0) return ret(v24);
                    }
                }
            } else {
                if (f == v24) {
                    if (v14 <= 0) return ret(v24);
                    int32_t v29 = v14;
                    if ((v14 & 1) != 0) {
                        int32_t v30 = u16(v5);
                        v29 = v14 - 1;
                        int32_t v31 = u8(v17 + 3);
                        int32_t v32 = u8(v17 + 2);
                        int32_t v34 = 0xFF - v31;
                        int32_t v43 = u8(v17);
                        int32_t v56 = u8(v17 + 1);
                        v17 += 4;
                        v24 = (int32_t)((uint32_t)((int32_t)((uint32_t)((((v30 & 0xFFFF) * 0x10) & 0xF0) * v34 + v43 * v31) / (uint32_t)0xFF) & 0xFF) >> 4) | ((v31 & 0xF0) * 0x100) | (((int32_t)((uint32_t)((v30 & 0xF0) * v34 + v56 * v31) / (uint32_t)0xFF) & 0xF0) | (((int32_t)((uint32_t)(((int32_t)((uint32_t)v30 >> 4) & 0xF0) * v34 + v32 * v31) / (uint32_t)0xFF) & 0xF0) * 0x10));
                        i16(v5) = v24;
                        v5 += 2;
                        if (v29 == 0) return ret(v24);
                    }
                    for (;;) {
                        int32_t v81 = u16(v5);
                        int32_t v83 = u8(v17 + 3);
                        v29 -= 2;
                        int32_t v86 = 0xFF - v83;
                        int32_t v114 = u16(v5 + 2);
                        i16(v5) = (int32_t)((uint32_t)((int32_t)((uint32_t)((((v81 & 0xFFFF) * 0x10) & 0xF0) * v86 + u8(v17) * v83) / (uint32_t)0xFF) & 0xFF) >> 4) | ((v83 & 0xF0) * 0x100) | (((int32_t)((uint32_t)((v81 & 0xF0) * v86 + u8(v17 + 1) * v83) / (uint32_t)0xFF) & 0xF0) | (((int32_t)((uint32_t)(((int32_t)((uint32_t)v81 >> 4) & 0xF0) * v86 + u8(v17 + 2) * v83) / (uint32_t)0xFF) & 0xF0) * 0x10));
                        int32_t v141 = u8(v17 + 7);
                        int32_t v142 = u8(v17 + 6);
                        v24 = 0xFF - v141;
                        int32_t v143 = u8(v17 + 4);
                        int32_t v150 = u8(v17 + 5);
                        v17 += 8;
                        i16(v5 + 2) = (int32_t)((uint32_t)((int32_t)((uint32_t)((((v114 & 0xFFFF) * 0x10) & 0xF0) * v24 + v143 * v141) / (uint32_t)0xFF) & 0xFF) >> 4) | ((v141 & 0xF0) * 0x100) | (((int32_t)((uint32_t)((v114 & 0xF0) * v24 + v150 * v141) / (uint32_t)0xFF) & 0xF0) | (((int32_t)((uint32_t)(((int32_t)((uint32_t)v114 >> 4) & 0xF0) * v24 + v142 * v141) / (uint32_t)0xFF) & 0xF0) * 0x10));
                        v5 += 4;
                        if (v29 == 0) return ret(v24);
                    }
                }
            }
            return tail(frame, f_00331DF0, 0x428488 /* "format %d not supported" */, f, c, d, e, f, g);
        }
        v24 = call(f_00331E48, 0x34A6D8, 0x428478 /* "jpg:555!!!" */, b, c, d, e, f, g);
        if (v14 > 0) {
            int32_t v364 = v14;
            if ((v14 & 1) != 0) {
                int32_t v365 = u16(v5);
                v364 = v14 - 1;
                int32_t v366 = u8(v17 + 3);
                int32_t v368 = u8(v17 + 2);
                int32_t v370 = 0xFF - v366;
                int32_t v388 = u8(v17 + 1);
                int32_t v390 = u8(v17);
                v17 += 4;
                v24 = (((int32_t)((uint32_t)(((v365 * 8) & 0xF8) * v370 + v368 * v366) / (uint32_t)0xFF) & 0xF8) * 0x80) | (((int32_t)((uint32_t)(((int32_t)((uint32_t)v365 >> 2) & 0xF8) * v370 + v388 * v366) / (uint32_t)0xFF) & 0xF8) * 4);
                i16(v5) = (int32_t)((uint32_t)((int32_t)((uint32_t)(((int32_t)((uint32_t)v365 >> 7) & 0xF8) * v370 + v390 * v366) / (uint32_t)0xFF) & 0xFF) >> 3) | v24;
                v5 += 2;
                if (v364 == 0) return ret(v24);
            }
            for (;;) {
                int32_t v415 = u16(v5);
                int32_t v417 = u8(v17 + 3);
                v364 -= 2;
                int32_t v421 = 0xFF - v417;
                int32_t v447 = u16(v5 + 2);
                i16(v5) = (int32_t)((uint32_t)((int32_t)((uint32_t)(((int32_t)((uint32_t)v415 >> 7) & 0xF8) * v421 + u8(v17) * v417) / (uint32_t)0xFF) & 0xFF) >> 3) | ((((int32_t)((uint32_t)(((v415 * 8) & 0xF8) * v421 + u8(v17 + 2) * v417) / (uint32_t)0xFF) & 0xF8) * 0x80) | (((int32_t)((uint32_t)(((int32_t)((uint32_t)v415 >> 2) & 0xF8) * v421 + u8(v17 + 1) * v417) / (uint32_t)0xFF) & 0xF8) * 4));
                int32_t v475 = u8(v17 + 7);
                int32_t v476 = u8(v17 + 6);
                v24 = 0xFF - v475;
                int32_t v477 = u8(v17 + 5);
                int32_t v484 = u8(v17 + 4);
                v17 += 8;
                i16(v5 + 2) = (int32_t)((uint32_t)((int32_t)((uint32_t)(((int32_t)((uint32_t)v447 >> 7) & 0xF8) * v24 + v484 * v475) / (uint32_t)0xFF) & 0xFF) >> 3) | ((((int32_t)((uint32_t)(((v447 * 8) & 0xF8) * v24 + v476 * v475) / (uint32_t)0xFF) & 0xF8) * 0x80) | (((int32_t)((uint32_t)(((int32_t)((uint32_t)v447 >> 2) & 0xF8) * v24 + v477 * v475) / (uint32_t)0xFF) & 0xF8) * 4));
                v5 += 4;
                if (v364 == 0) break;
            }
        }
    }
    return ret(v24);
}
DECOMP_PORT(0034A258, kDiffNoResult)

// PixelsConvertJump
static void decomp_0034AF70(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t h = arg(7);
    return tail(f_0034A258, self, b, c, d, e, f, h);
}
DECOMP_PORT(0034AF70, kDiffNoResult)

// ImagesStaticInit2
static void decomp_0034AF78(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x34AF8C, 0x4C9698));
}
DECOMP_PORT(0034AF78, 0)
