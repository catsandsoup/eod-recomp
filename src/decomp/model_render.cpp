// Models: loading, the queue they are drawn from, shadows, bones and dents.
// mrModelLoad reads .mod files (version 9): parts, textures, extras such as bones. Nodes of 20 bytes queue what a view draws.
// Limits: 16,384 models built at a time; one more stops the game.
// Memory it takes, bytes: "model_node" 327680, "surf_node" 61440.
// State: 0x4C96C0, 0x4CA6E0, 0x4CA6D8, 0x4C96C4, 0x4CA6D4, 0x4CA6D0, 0x4CA6DC, 0x4C96C8, 0x4C96A8, 0x4C96B0.
// Called by: race_frame, car_viewer, event_objects, driver_body, view, weapon_models, driver_model, race_screens, track_effects.
// Native code around it: bone_pose.cpp, hle_nascar_wheels.cpp, render_queue.cpp.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "layout/model.h"

extern "C" {
uint32_t eod_model_instance_table(uint32_t record, uint32_t proto, uint32_t inst, uint32_t baked);
void eod_model_instance_release(uint32_t record);  // src/render_queue.cpp
void f_0034B808(void);
void f_00119290(void), f_0012DC38(void), f_0012E7D0(void), f_00132500(void), f_00132528(void), f_00132638(void), f_00331DF0(void);
void f_00331E48(void), f_0034AF98(void), f_0034B448(void), f_0034B530(void), f_0034B720(void), f_0034BB10(void), f_0034BDA8(void);
void f_0034CA40(void), f_0034F878(void), f_00351320(void), f_003551B0(void), f_00355290(void), f_0035CBD8(void), f_0035CD28(void);
void f_0035DBD8(void), f_0035DF78(void), f_0035E018(void), f_003A5FD0(void), f_003A72D8(void), f_003A778C(void);
}

using namespace decomp_lang;

// TextureSwapName
static void decomp_0034B448(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v24;
    int32_t i = 0;
    if (texture_swap::count() > 0) {
        for (;;) {
            v24 = i * 0x2C;
            int32_t v28 = call(f_003A72D8, 0x34B4A8, b, v24 + 0xBB000);
            int32_t v32 = texture_swap::count();
            if (v28 == 0) {
                v32 = texture_swap::count();
                if (c == i32(v24 + 0xBB010)) return ret(call(f_003A778C, 0x34B508, self, v24 + 0xBB014));
            }
            ++i;
            if (i >= v32) break;
        }
    }
    return tail(frame, f_003A778C, self, b);
}
DECOMP_PORT(0034B448, kDiffNoResult)

// mrModelFixup
static void decomp_0034B530(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v11;
    int32_t v12;
    int32_t v21;
    int32_t i;
    int32_t v27;
    int32_t v31;
    int32_t v33;
    int32_t v38;
    int32_t v39;
    int32_t v45;
    int32_t v47;
    int32_t v49;
    int32_t v50;
    int32_t v52;
    int32_t j;
    int32_t v55;
    int32_t v61;
    int32_t v62;
    int32_t k;
    int32_t v65;
    int32_t v67;
    int32_t m;
    int32_t v69;
    v11 = model_file::surfaces(self);
    v12 = (uint32_t)self < (uint32_t)v11;
    if (v12 == 0) {
        if (i32(self + 0x10) != 0) {
            v21 = model_file::extras(self);
        } else {
            call(f_00331DF0, 0x34B57C, 0x428570 /* "model %s has no instances!" */, b);
            v11 = model_file::surfaces(self);
            v21 = model_file::extras(self);
        }
        i = 0;
        v12 = self + i32(self + 0x14);
        model_file::surfaces(self) = self + v11;
        model_file::extras(self) = self + v21;
        i32(self + 0x14) = v12;
        if (model_file::surface_count(self) > 0) {
            v27 = model_file::surfaces(self);
            for (;;) {
                v31 = i * 4 + v27;
                ++i;
                v33 = self + i32(v31);
                i32(v31) = v33;
                call(f_0035DF78, 0x34B5D4, v33, kKeep, b);
                v12 = i < model_file::surface_count(self);
                if (v12 == 0) break;
                v27 = model_file::surfaces(self);
            }
        }
        v38 = model_file::extra_count(self);
        v39 = 0;
        if (v38 > 0) {
            v45 = model_file::extras(self);
            for (;;) {
                v47 = v39 * 4 + v45;
                v49 = self + i32(v47);
                v50 = i32(v49);
                i32(v47) = v49;
                if (v50 == 0x4D52424E) {
                    v62 = i32(v49 + 8);
                    k = 0;
                    if (v62 > 0) {
                        v65 = v39 + 1;
                        for (;;) {
                            ++k;
                            if (k >= v62) {
                                v39 = v65;
                                goto L34B6B8;
                            }
                        }
                    }
                } else {
                    if (v50 != 0x4D524A54) {
                        call(f_00331DF0, 0x34B6A4, 0x428590 /* "mrModelFixup: unknown extra type 0x%x in %s" */, v50, b);
                        v61 = v39 + 1;
                        v38 = model_file::extra_count(self);
                        goto L34B6B4;
                    }
                    v52 = i32(v49 + 8);
                    j = 0;
                    if (v52 > 0) {
                        v55 = v39 + 1;
                        for (;;) {
                            ++j;
                            if (j >= v52) {
                                v39 = v55;
                                goto L34B6B8;
                            }
                        }
                    }
                }
                v61 = v39 + 1;
L34B6B4:
                v39 = v61;
L34B6B8:
                v12 = v39 < v38;
                if (v12 == 0) break;
                v45 = model_file::extras(self);
            }
        }
        v67 = i32(self + 0x10);
        m = 0;
        if (v67 > 0) {
            v69 = i32(self + 0x14);
            for (;;) {
                v12 = m * 4 + v69;
                ++m;
                i32(v12) = self + i32(v12);
                if (m >= v67) break;
            }
        }
    }
    return ret(v12);
}
DECOMP_PORT(0034B530, 0)

// ModelFileLoad
static void decomp_0034B720(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v49;
    int32_t v14 = call(f_00132638, 0x34B754, self, 0x4D4F444C, frame.sp, frame.sp + 4, frame.sp + 8, frame.sp + 0xC);
    int32_t v18 = i32(frame.sp + 0xC);
    if (v14 == 0) {
        call(f_00331DF0, 0x34B7EC, 0x4285F0 /* "Couldn't load ModelInfo %s" */, self);
        v49 = 0;
    } else {
        int32_t v19 = i32(frame.sp);
        if (v18 != 0) {
            if (v19 != 9) call(f_00331DF0, 0x34B784, 0x4285C0 /* "Bad MOD version: %04x; expecting %04x (%s)" */, v19, 9, self);
            call(f_0034B530, 0x34B790, v14, self);
        }
        if (i32(frame.sp + 8) != 0) {
            int32_t i = 0;
            if (i32(v14) > 0) {
                int32_t v39 = i32(v14 + 4);
                for (;;) {
                    int32_t v40 = i * 4;
                    ++i;
                    call_at(0x35DF68, 0x34B7C4, i32(v40 + v39));
                    if (i >= i32(v14)) break;
                    v39 = i32(v14 + 4);
                }
            }
        }
        v49 = v14;
    }
    return ret(v49);
}
DECOMP_PORT(0034B720, 0)

// ModelFileFree
static void decomp_0034B808(void) {
    const int32_t self = arg(0);
    return tail(f_00132528, self, 0x34D2B8, self);
}
DECOMP_PORT(0034B808, 0)

// ModelsFindMissingTextures
static void decomp_0034B818(void) {
    Frame frame(0x1A0);
    int32_t v8;
    int32_t entry;
    int32_t v23;
    int32_t mod;
    int32_t i;
    int32_t v27;
    int32_t v28;
    int32_t v29;
    int32_t v32;
    int32_t v43;
    int32_t v48;
    int32_t v49;
    int32_t v58;
    int32_t v62;
    v8 = 0;
    for (;;) {
        entry = v8 * 0x14 + model::table();
        v23 = v8 + 1;
        if (model::used(entry) != 0) {
            mod = model::file(entry);
            i = 0;
            if (model_file::surface_count(mod) > 0) {
                v27 = model::textures(entry);
                v28 = v8 + 1;
                v29 = i * 4;
                for (;;) {
                    v32 = i32(v27 + v29);
                    ++i;
                    if (v32 == -1) {
                        call(f_0034B448, 0x34B8BC, frame.sp, i32(v29 + model_file::surfaces(mod)) + 8, model::scene(entry));
                        v43 = call(f_00355290, 0x34B8C8, frame.sp, 0);
                        if (v43 != v32) {
                            v58 = model::textures(entry);
                        } else {
                            v48 = v8;
                            if (i8(frame.sp) != 0) {
                                v49 = call(f_0034CA40, 0x34B8E8, v48);
                                call(f_00331E48, 0x34B8F8, 0x428500 /* "Model %s refers to absent texture %s" */, v49, frame.sp);
                            }
                            v58 = model::textures(entry);
                        }
                        v27 = v58;
                        i32(v27 + v29) = v43;
                    }
                    mod = model::file(entry);
                    v29 = i * 4;
                    if (i >= model_file::surface_count(mod)) {
                        v8 = v28;
                        goto L34B928;
                    }
                }
            }
        }
        v8 = v23;
L34B928:
        v62 = v8 < model::kCount;
        if (v62 == 0) return ret(v62);
    }
}
DECOMP_PORT(0034B818, kDiffNoResult)

// ModelUnload
static void decomp_0034B968(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    int32_t entry;
    int32_t v32;
    int32_t v34;
    int32_t v36;
    int32_t v37;
    int32_t v38;
    int32_t v42;
    int32_t v47;
    int32_t v53;
    int32_t v54;
    int32_t v55;
    int32_t v57;
    int32_t v84;
    int32_t v93;
    if (self == -1) return tail(frame, f_00331E48, 0x428610 /* "mrModelUnload: unloading MODEL_INVALID!!" */);
    entry = self * 0x14 + model::table();
    v32 = model::shares(entry);
    v34 = model::file(entry);
    if (v32 < 2) {
        v36 = i32(v34);
        v37 = 0;
        if (v36 > 0) {
            v38 = v36 & 3;
            if (v36 > 0) {
                if (v38 == 0) {
                    v54 = model::textures(entry);
                    goto L34BA60;
                }
                if (v38 < 2) {
                    v53 = model::textures(entry);
                    goto L34BA4C;
                }
                v42 = model::textures(entry);
                if (v38 >= 3) {
                    v37 = 1;
                    call(f_00351320, 0x34BA30, i32(v42));
                    v42 = model::textures(entry);
                }
                v47 = v37 * 4;
                ++v37;
                call(f_00351320, 0x34BA48, i32(v42 + v47));
            }
            v53 = model::textures(entry);
L34BA4C:
            v55 = v37 * 4;
            ++v37;
            v57 = i32(v53 + v55);
L34BAB8:
            for (;;) {
                call(f_00351320, 0x34BAC0, v57);
                if (v37 >= v36) goto L34BACC;
                v54 = model::textures(entry);
                break;
            }
L34BA60:
            call(f_00351320, 0x34BA70, i32(v54 + v37 * 4));
            call(f_00351320, 0x34BA88, i32(model::textures(entry) + v37 * 4 + 4));
            call(f_00351320, 0x34BAA0, i32(model::textures(entry) + v37 * 4 + 8));
            v84 = v37 + 3;
            v37 += 4;
            v57 = i32(model::textures(entry) + v84 * 4);
            goto L34BAB8;
        }
L34BACC:
        v93 = self * 0x14 + model::table();
        eod_model_instance_release((uint32_t)v93);
        i32(v93 + 8) = 0;
        i32(v93 + 0x10) = 0;
        i32(v93) = 0;
    } else {
        model::shares(entry) = v32 - 1;
    }
    return tail(frame, f_0034B808, v34);
}
DECOMP_PORT(0034B968, kDiffNoResult)

// ModelMakeInstance
// ModelInstance
static void decomp_0034BB10(void) {
    Frame frame(0x190);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v9;
    int32_t v17;
    int32_t v26;
    int32_t v28;
    int32_t v29;
    int32_t v30;
    int32_t v33;
    int32_t v34;
    int32_t v37;
    int32_t v40;
    int32_t v44;
    int32_t i;
    int32_t v49;
    int32_t v52;
    int32_t v70;
    int32_t j;
    int32_t v73;
    int32_t v80;
    int32_t v81;
    int32_t v86;
    int32_t v87;
    v9 = 1;
    v17 = model::table() + 0x14;
    for (;;) {
        if (model::used(v17) != 1) {
            v28 = i32(v17 + 0x14);
        } else if (model::scene(v17) != c) {
            v28 = i32(v17 + 0x14);
        } else {
            if (model::file(v17) == b) {
                v26 = v9;
                model::shares(v17) = model::shares(v17) + 1;
                break;
            }
            v28 = i32(v17 + 0x14);
        }
        v29 = v17 + 0x14;
        v30 = v9 + 1;
        if (v28 == 1) {
            if (model::scene(v29) != c) {
                v34 = i32(v17 + 0x28);
                goto L34BBB8;
            }
            if (model::file(v29) == b) {
                v33 = model::shares(v29);
                goto L34BC30;
            }
        }
        v34 = i32(v17 + 0x28);
L34BBB8:
        v29 = v17 + 0x28;
        v30 = v9 + 2;
        if (v34 == 1) {
            if (model::scene(v29) != c) {
                v37 = i32(v17 + 0x3C);
                goto L34BBE0;
            }
            if (model::file(v29) == b) {
                v33 = model::shares(v29);
                goto L34BC30;
            }
        }
        v37 = i32(v17 + 0x3C);
L34BBE0:
        v29 = v17 + 0x3C;
        v30 = v9 + 3;
        if (v37 == 1) {
            if (model::scene(v29) != c) {
                v40 = i32(v17 + 0x50);
                goto L34BC08;
            }
            if (model::file(v29) == b) {
                v33 = model::shares(v29);
                goto L34BC30;
            }
        }
        v40 = i32(v17 + 0x50);
L34BC08:
        v29 = v17 + 0x50;
        v30 = v9 + 4;
        if (v40 != 1) {
            v9 += 5;
        } else {
            v9 += 5;
            if (model::scene(v29) == c) {
                v44 = v9 < model::kCount;
                if (model::file(v29) != b) goto L34BC48;
                v33 = model::shares(v29);
                goto L34BC30;
            }
        }
        v44 = v9 < model::kCount;
L34BC48:
        v17 += 0x64;
        if (v44 != 0) continue;
        i = 1;
        v49 = 0x14;
        for (;;) {
            v52 = model::table() + v49;
            if (i32(v52) != 0) {
                ++i;
                v49 += 0x14;
                if (i >= model::kCount) {
                    call(f_00331DF0, 0x34BD68, 0x428688 /* "Can't build model! (Increase MAX_MODELS)" */, v17, v30, v9, 0x4D0000);
                    v26 = -1;
                    return ret(v26);
                }
            } else {
                call(f_003A5FD0, 0x34BC8C, v52, 0, 0x14);
                i32(v52 + 4) = 1;
                i32(v52 + 0xC) = c;
                i32(v52) = 1;
                i32(v52 + 8) = b;
                v70 = i32(b);
                j = 0;
                v73 = (int32_t)eod_model_instance_table((uint32_t)v52, (uint32_t)b, (uint32_t)c, (uint32_t)i32(c * 4 + i32(b + 0x14)));
                i32(v52 + 0x10) = v73;
                call(f_003A5FD0, 0x34BCE0, v73, 0, v70 * 4);
                v26 = i;
                if (i32(b) <= 0) return ret(v26);
                v80 = i32(b + 4);
                for (;;) {
                    v81 = j * 4;
                    v86 = i32(v52 + 0x10) + v81;
                    v87 = i32(v81 + v80);
                    ++j;
                    call(f_003A5FD0, 0x34BD18, v86, 0, 4);
                    call(f_0034B448, 0x34BD28, frame.sp, v87 + 8, i32(v52 + 0xC));
                    i32(v86) = call(f_00355290, 0x34BD34, frame.sp, 0);
                    if (j >= i32(b)) {
                        v26 = i;
                        return ret(v26);
                    }
                    v80 = i32(b + 4);
                }
            }
        }
L34BC30:
        v26 = v30;
        model::shares(v29) = v33 + 1;
        break;
    }
    return ret(v26);
}
DECOMP_PORT(0034BB10, 0)

// ModelFixupUnnamed
static void decomp_0034BD98(void) {
    const int32_t self = arg(0);
    return tail(f_0034B530, self, 0x4286D8 /* "<anon>" */);
}
DECOMP_PORT(0034BD98, 0)

// ModelSubmitWhole
static void decomp_0034BF78(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    return tail(f_0034BDA8, self, b, -1, -1);
}
DECOMP_PORT(0034BF78, 0)

// MatrixSetTop
static void decomp_0034C1F0(void) {
    const int32_t self = arg(0);
    return tail(f_0035CBD8, self);
}
DECOMP_PORT(0034C1F0, 0)

// TextureSwapsEnd
static void decomp_0034C1F8(void) {
    texture_swap::count() = 0;
    return tail(f_003551B0);
}
DECOMP_PORT(0034C1F8, kDiffNoResult)

// ModelRenderStaticInit
static void decomp_0034C778(void) {
    Frame frame(0x10);
    return ret(call(f_00119290, 0x34C78C, 0x4C96B8));
}
DECOMP_PORT(0034C778, 0)

// ModelRenderUnusedNothing1
static void decomp_0034C820(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0034C820, 0)

// RenderQueueClearBuckets
static void decomp_0034C828(void) {
    Frame frame(0x10);
    call(f_003A5FD0, 0x34C844, 0x4C96D0, 0, 0x1000);
    i32(0x4CA6D4) = 0;
    i32(0x4CA6D0) = 0;
    return ret(0x4D0000);
}
DECOMP_PORT_INSIDE(0034C828, 0)

// RenderQueueFlushSingleLayer
static void decomp_0034C8C0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    call(f_0035E018, 0x34C8DC, 0);
    i32(0x4CA6D8) = 0;
    call(f_0034AF98, 0x34C8F0, self, 1);
    int32_t v17 = 9;
    if (self == 9) {
        v17 = -1;
        i32(0x4CA6D4) = 0;
        i32(0x4CA6DC) = -1;
        i32(0x4C96C8) = 0;
        i32(0x4CA6D8) = -1;
    }
    return ret(v17);
}
DECOMP_PORT_INSIDE(0034C8C0, 0)

// BonePaletteUpload
static void decomp_0034C9F8(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    return ret(call(f_0035DBD8, 0x34CA08, self, b, c));
}
DECOMP_PORT_INSIDE(0034C9F8, 0)

// ModelNothing
static void decomp_0034CA38(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0034CA38, kDiffNoResult)

// ModelName
static void decomp_0034CA40(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    return ret(call(f_00132500, 0x34CA64, i32(model::table() + self * 0x14 + 8)));
}
DECOMP_PORT(0034CA40, 0)

// TextureSwapsAdd
static void decomp_0034CA70(void) {
    int32_t v14 = result();
    const int32_t self = arg(0);
    int32_t b = arg(1);
    int32_t v1 = self;
    if (b > 0) {
        for (;;) {
            int32_t v5 = i32(v1 + 0x28);
            if (v5 != 0) i32(v5) = -1;
            int32_t v7 = texture_swap::count();
            --b;
#ifndef DECOMP_PARITY_TEST
            if ((uint32_t)v7 >= (uint32_t)texture_swap::kCapacity) {
                v1 += 0x2C;
                if (b <= 0) break;
                continue;
            }
#endif
            v14 = v7 * 0x2C + 0xBB000;
            uint64_t v16 = u64(v1 + 8);
            uint64_t v17 = u64(v1 + 0x10);
            uint64_t v18 = u64(v1 + 0x18);
            u64(v14) = u64(v1);
            u64(v14 + 8) = v16;
            u64(v14 + 0x10) = v17;
            u64(v14 + 0x18) = v18;
            int32_t v20 = i32(v1 + 0x28);
            u64(v14 + 0x20) = u64(v1 + 0x20);
            i32(v14 + 0x28) = v20;
            texture_swap::count() = v7 + 1;
            v1 += 0x2C;
            if (b <= 0) break;
        }
    }
    return ret(v14);
}
DECOMP_PORT(0034CA70, kDiffNoResult)

// HexToNumber
static void decomp_0034CB18(void) {
    int32_t self = arg(0);
    int32_t v9;
    int32_t v1 = u8(self);
    int32_t v2 = v1 << 0x18;
    int32_t v3 = 0;
    if (v2 != 0) {
        int32_t v4 = v2;
        for (;;) {
            int32_t v7 = v3 * 0x10;
            if ((uint32_t)(v1 - 0x30) >= (uint32_t)0xA) {
                v9 = (v4 >> 0x18) - 0x37;
            } else {
                v9 = (v4 >> 0x18) - 0x30;
            }
            v3 = v7 | v9;
            ++self;
            v1 = u8(self);
            int32_t v11 = v1 << 0x18;
            v4 = v11;
            if (v11 == 0) break;
        }
    }
    return ret(v3);
}
DECOMP_PORT(0034CB18, 0)

// ModelRadius
static void decomp_0034CB78(void) {
    const int32_t self = arg(0);
    int32_t entry = model::table() + self * 0x14;
    return ret_f(f32(model::file(entry) + 0x18), entry);
}
DECOMP_PORT(0034CB78, kDiffFloatRet | kDiffNoResult)

// ModelBox
static void decomp_0034CB98(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t entry = model::table() + self * 0x14;
    int32_t mod = model::file(entry);
    f32(b) = model_file::low_x(mod);
    f32(b + 4) = model_file::low_y(mod);
    f32(b + 8) = model_file::low_z(mod);
    f32(b + 0xC) = model_file::high_x(mod);
    f32(b + 0x10) = model_file::high_y(mod);
    f32(b + 0x14) = model_file::high_z(mod);
    return ret(entry);
}
DECOMP_PORT(0034CB98, kDiffNoResult)

// ModelBoxNumbers
static void decomp_0034CBE8(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    const int32_t f = arg(5);
    const int32_t g = arg(6);
    int32_t entry = model::table() + self * 0x14;
    int32_t mod = model::file(entry);
    f32(b) = model_file::low_x(mod);
    f32(c) = model_file::low_y(mod);
    f32(d) = model_file::low_z(mod);
    f32(e) = model_file::high_x(mod);
    f32(f) = model_file::high_y(mod);
    f32(g) = model_file::high_z(mod);
    return ret(entry);
}
DECOMP_PORT(0034CBE8, kDiffNoResult)

// DrawLayerNone
static void decomp_0034CC38(void) {
    Frame frame(0x10);
    call(f_0035E018, 0x34CC48, 0);
    i32(0x4CA6D8) = 0;
    return ret(0x4D0000);
}
DECOMP_PORT(0034CC38, kDiffNoResult)

// DrawLayerSet
static void decomp_0034CC60(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = call(f_0035CD28, 0x34CC70, self);
    call(f_0035E018, 0x34CC78, v4);
    i32(0x4CA6D8) = -1;
    return ret(-1);
}
DECOMP_PORT(0034CC60, kDiffNoResult)

// ModelRelease
static void decomp_0034CD10(void) {
    Frame frame(0x60);
    const int32_t self = arg(0);
    int32_t v69;
    int32_t entry;
    int32_t v17;
    int32_t entry2;
    int32_t v21;
    int32_t v22;
    int32_t v23;
    int32_t v27;
    int32_t v32;
    int32_t v38;
    int32_t v39;
    int32_t v40;
    int32_t v42;
    entry = model::table() + self * 0x14;
    v17 = model::shares(entry);
    if (v17 < 2) {
        v21 = i32(model::file(entry));
        v22 = 0;
        if (v21 > 0) {
            v23 = v21 & 3;
            if (v21 > 0) {
                if (v23 == 0) {
                    v39 = model::textures(entry);
                    goto L34CDD0;
                }
                if (v23 < 2) {
                    v38 = model::textures(entry);
                    goto L34CDBC;
                }
                v27 = model::textures(entry);
                if (v23 >= 3) {
                    v22 = 1;
                    call(f_00351320, 0x34CDA0, i32(v27));
                    v27 = model::textures(entry);
                }
                v32 = v22 * 4;
                ++v22;
                call(f_00351320, 0x34CDB8, i32(v27 + v32));
            }
            v38 = model::textures(entry);
L34CDBC:
            v40 = v22 * 4;
            ++v22;
            v42 = i32(v38 + v40);
L34CE28:
            for (;;) {
                call(f_00351320, 0x34CE30, v42);
                if (v22 >= v21) goto L34CE3C;
                v39 = model::textures(entry);
                break;
            }
L34CDD0:
            call(f_00351320, 0x34CDE0, i32(v39 + v22 * 4));
            call(f_00351320, 0x34CDF8, i32(model::textures(entry) + v22 * 4 + 4));
            call(f_00351320, 0x34CE10, i32(model::textures(entry) + v22 * 4 + 8));
            v69 = v22 + 3;
            v22 += 4;
            v42 = i32(model::textures(entry) + v69 * 4);
            goto L34CE28;
        }
L34CE3C:
        entry2 = self * 0x14 + model::table();
        model::file(entry2) = 0;
        model::textures(entry2) = 0;
        model::used(entry2) = 0;
    } else {
        entry2 = v17 - 1;
        model::shares(entry) = entry2;
    }
    return ret(entry2);
}
DECOMP_PORT(0034CD10, kDiffNoResult)

// ModelLoad
static void decomp_0034CE78(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    if (call(f_0034F878, 0x34CE8C) == 0) call(f_00331E48, 0x34CEA0, 0x4286B8 /* "mrModelLoad(%s) out of scene" */, self);
    int32_t v16 = call(f_0034B720, 0x34CEA8, self);
    int32_t v22 = call(f_0034BB10, 0x34CEB8, self, v16, 0);
    if (v22 != -1) i32(v22 * 0x14 + model::table() + 0xC) = 0;
    return ret(v22);
}
DECOMP_PORT(0034CE78, 0)

// ModelLoadFromArchive
// ModelLoadForScene
static void decomp_0034CEF0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    if (call(f_0034F878, 0x34CF0C) == 0) call(f_00331E48, 0x34CF20, 0x4286B8 /* "mrModelLoad(%s) out of scene" */, self);
    int32_t v19 = call(f_0034B720, 0x34CF28, self);
    int32_t v25 = call(f_0034BB10, 0x34CF38, self, v19, b);
    if (v25 != -1) i32(v25 * 0x14 + model::table() + 0xC) = b;
    return ret(v25);
}
DECOMP_PORT_INSIDE(0034CEF0, 0)

// ModelFileUnlink
static void decomp_0034CF78(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v2 = 0x360000;
    int32_t i = 0;
    if (model_file::surface_count(self) > 0) {
        int32_t v12 = model_file::surfaces(self);
        for (;;) {
            int32_t v13 = i * 4;
            ++i;
            call_at(0x35DF70, 0x34CFBC, i32(v13 + v12));
            v2 = i < model_file::surface_count(self);
            if (v2 == 0) break;
            v12 = model_file::surfaces(self);
        }
    }
    return ret(v2);
}
DECOMP_PORT(0034CF78, kDiffNoResult)

// ModelFileLink
static void decomp_0034CFE8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v2 = 0x360000;
    int32_t i = 0;
    if (model_file::surface_count(self) > 0) {
        int32_t v12 = model_file::surfaces(self);
        for (;;) {
            int32_t v13 = i * 4;
            ++i;
            call_at(0x35DF68, 0x34D02C, i32(v13 + v12));
            v2 = i < model_file::surface_count(self);
            if (v2 == 0) break;
            v12 = model_file::surfaces(self);
        }
    }
    return ret(v2);
}
DECOMP_PORT(0034CFE8, kDiffNoResult)

// ModelFileUnknown40
static void decomp_0034D058(void) {
    const int32_t self = arg(0);
    return ret(i32(self + 0x40));
}
DECOMP_PORT(0034D058, 0)

// ModelFileOf
static void decomp_0034D060(void) {
    const int32_t self = arg(0);
    return ret(i32(self * 0x14 + model::table() + 8));
}
DECOMP_PORT(0034D060, 0)

// ModelNothing2
static void decomp_0034D080(void) {
    // reads register 2 on entry: v0
    return;
}
DECOMP_PORT(0034D080, kDiffNoResult)

// RenderQueueFreePool
// ModelTableEnd
static void decomp_0034D088(void) {
    Frame frame(0x60);
    int32_t v77;
    int32_t v81;
    int32_t v10 = 0;
    int32_t v12 = 0;
    for (;;) {
        if (i32(v10 + model::table()) != 0) call(f_00331E48, 0x34D0D4, 0x428548 /* "mrModelEnd: model %d not destroyed" */, v12);
        int32_t v24 = v12 + 1;
        if (i32(v10 + model::table() + 0x14) != 0) call(f_00331E48, 0x34D0F0, 0x428548 /* "mrModelEnd: model %d not destroyed" */, v24);
        int32_t v32 = v12 + 2;
        if (i32(v10 + model::table() + 0x28) != 0) call(f_00331E48, 0x34D10C, 0x428548 /* "mrModelEnd: model %d not destroyed" */, v32);
        int32_t v40 = v12 + 3;
        if (i32(v10 + model::table() + 0x3C) != 0) call(f_00331E48, 0x34D128, 0x428548 /* "mrModelEnd: model %d not destroyed" */, v40);
        int32_t v48 = v12 + 4;
        if (i32(v10 + model::table() + 0x50) != 0) call(f_00331E48, 0x34D144, 0x428548 /* "mrModelEnd: model %d not destroyed" */, v48);
        int32_t v56 = v12 + 5;
        if (i32(v10 + model::table() + 0x64) != 0) call(f_00331E48, 0x34D160, 0x428548 /* "mrModelEnd: model %d not destroyed" */, v56);
        int32_t v64 = v12 + 6;
        if (i32(v10 + model::table() + 0x78) != 0) call(f_00331E48, 0x34D17C, 0x428548 /* "mrModelEnd: model %d not destroyed" */, v64);
        int32_t v72 = v12 + 7;
        if (i32(v10 + model::table() + 0x8C) != 0) call(f_00331E48, 0x34D198, 0x428548 /* "mrModelEnd: model %d not destroyed" */, v72);
        v12 += 8;
        v77 = v12 < model::kCount;
        v10 += 0xA0;
        if (v77 == 0) {
            int32_t v78 = model::surface_nodes();
            if (v78 == 0) {
                v81 = model::table();
            } else {
                v77 = call(f_0012DC38, 0x34D1BC, v78);
                v81 = model::table();
            }
            model::surface_nodes() = 0;
            if (v81 != 0) v77 = call(f_0012DC38, 0x34D1D0, v81);
            model::table() = 0;
            return ret(v77);
        }
    }
}
DECOMP_PORT_INSIDE(0034D088, kDiffNoResult)

// RenderQueueAllocatePool
// ModelTableBegin
static void decomp_0034D1F8(void) {
    Frame frame(0x30);
    model::table() = call(f_0012E7D0, 0x34D21C, model::kCount * model::kSize, 0x428528 /* "model_node" */);
    model::surface_nodes() = call(f_0012E7D0, 0x34D230, 0xF000, 0x428538 /* "surf_node" */);
    call(f_003A5FD0, 0x34D24C, model::table(), 0, model::kCount * model::kSize);
    call(f_003A5FD0, 0x34D260, 0x4C96D0, 0, 0x1000);
    i32(frame.sp) = 0;
    f32(frame.sp + 4) = -1.0f;
    i32(frame.sp + 8) = 0;
    texture_swap::count() = 0;
    uint64_t v39 = u64(frame.sp);
    int32_t v40 = i32(frame.sp + 8);
    u64(0x4C96A8) = v39;
    i32(0x4C96B0) = v40;
    i32(0x4C96B4) = 0;
    return ret(v39);
}
DECOMP_PORT_INSIDE(0034D1F8, kDiffNoResult)

// ModelFileUnload
static void decomp_0034D2B8(void) {
    Frame frame(0x40);
    const int32_t b = arg(1);
    int32_t v2 = 0x360000;
    int32_t i = 0;
    if (model_file::surface_count(b) > 0) {
        int32_t v12 = model_file::surfaces(b);
        for (;;) {
            int32_t v13 = i * 4;
            ++i;
            call_at(0x35DF70, 0x34D2FC, i32(v13 + v12));
            v2 = i < model_file::surface_count(b);
            if (v2 == 0) break;
            v12 = model_file::surfaces(b);
        }
    }
    return ret(v2);
}
DECOMP_PORT(0034D2B8, 0)
