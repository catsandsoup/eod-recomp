// The passes over every car that is drawn: level of detail and light, moving parts, and what goes to the draw list.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"
#include "visual_car_list.h"

extern "C" {
void f_001795E8(void), f_002112E8(void), f_00211318(void), f_00218958(void), f_002189C8(void), f_00218C38(void), f_0021A9B0(void);
void f_0021BDF0(void), f_00220698(void), f_0034C860(void), f_0034C930(void), f_0034C9C0(void), f_0034F570(void), f_0034F5A0(void);
void f_0034F620(void), f_0034FA98(void);
}

using namespace decomp_lang;

namespace {
// What a pass goes over: the game's own table of twenty cars, or the longer list of src/visual_car_list.cpp.
VisualCarTraversal *g_cars = nullptr;
int32_t shown_car(int32_t at) { return static_cast<int32_t>(eod_visual_car_ordered_read(g_cars, static_cast<uint32_t>(at))); }
int32_t shown_cars() { return eod_visual_car_order_limit(g_cars); }
// The cars other than the one this view belongs to. They stand on the stack; those past twenty in the list.
int32_t other_car(int32_t at) { return static_cast<int32_t>(eod_visual_car_batch_read(g_cars, static_cast<uint32_t>(at))); }
void keep_other_car(int32_t at, int32_t car) { eod_visual_car_batch_write(g_cars, static_cast<uint32_t>(at), static_cast<uint32_t>(car)); }
// The first car draws for all of them; every other one has nothing to do.
int32_t leaves_drawing(int32_t car) { return static_cast<int32_t>(eod_visual_car_batch_owner_slot(static_cast<uint32_t>(car))); }
// A pass over a list, compared by EOD_DIFF like any other port: the original takes the same list.
void over(VisualCarTraversal *cars, uint32_t address, void (*pass)(), void (*original)(), unsigned flags) {
    VisualCarTraversal *const before = g_cars;
    g_cars = cars;
    diff_run(address, pass, original, flags);
    g_cars = before;
}
}  // namespace

// VisualCarFrameRender
static void decomp_0020F4A0(void) {
    Frame frame(0x30);
    int32_t i = 0;
    call(f_0034C9C0, 0x20F4B8);
    int32_t v10 = 0x3D1C90;
    for (;;) {
        if (i >= shown_cars()) break;
        int32_t v12 = shown_car(v10);
        if (v12 == 0) break;
        v10 += 4;
        call(f_0021A9B0, 0x20F4E0, v12);
        ++i;
    }
    call(f_0034C930, 0x20F4F0);
    return tail(frame, f_0034C860);
}
DECOMP_PORT_INSIDE(0020F4A0, 0)

// VisualCarBatchSelectAndSubmit
static void decomp_00218E68(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v11;
    int32_t v14;
    int32_t v17;
    int32_t v20;
    Num r27;
    Num r31;
    int32_t v32;
    Num r36;
    int32_t i;
    int32_t v40;
    int32_t v43;
    int32_t v44;
    int32_t v45;
    int32_t v48;
    int32_t v53;
    int32_t v55;
    int32_t v58;
    int32_t j;
    int32_t v68;
    int32_t v74;
    int32_t k;
    int32_t v77;
    int32_t v78;
    int32_t v81;
    int32_t v82;
    int32_t v86;
    int32_t v88;
    Num r94;
    int32_t v97;
    int32_t v103;
    int32_t v104;
    int32_t v107;
    int32_t v109;
    int32_t v111;
    int32_t v112;
    Num r113;
    int32_t v125;
    int32_t v127;
    int32_t v129;
    int32_t v144;
    Num r145;
    int32_t v157;
    int32_t v159;
    int32_t v161;
    int32_t v176;
    Num r177;
    int32_t v189;
    int32_t v191;
    int32_t v193;
    Num r208;
    int32_t v232;
    int32_t v234;
    int32_t v236;
    int32_t v251;
    int32_t v252;
    int32_t v253;
    int32_t v254;
    int32_t v258;
    int32_t v262;
    int32_t v266;
    int32_t v270;
    int32_t v274;
    int32_t v278;
    int32_t v282;
    int32_t v286;
    int32_t v287;
    int32_t v288;
    int32_t v289;
    int32_t v293;
    int32_t v297;
    int32_t v301;
    int32_t v305;
    int32_t v309;
    int32_t v313;
    int32_t v317;
    int32_t m;
    int32_t v322;
    int32_t v324;
    v11 = leaves_drawing(self);
    if (v11 == 0) {
        v14 = 0;
        if (shown_car(0x3D1C90) != 0) {
            v17 = 0;
            for (;;) {
                v20 = shown_car(v17 + 0x3D1C90);
                f32(v20 + 0x548) = call_f(f_0034FA98, 0x218EC8, v20 + 0x28);
                r27 = call_f(f_0034F620, 0x218ED0);
                r31 = call_f(f_00211318, 0x218ED8);
                v32 = i32(v20 + 0x224);
                r36 = f32(v20 + 0x548) * (r27 * r31);
                i32(v20 + 0x54C) = i32(v32) - 1;
                f32(v20 + 0x548) = r36;
                i = 0;
                if (i32(v32) <= 0) {
                    v44 = i32(v20 + 0x550);
                    v43 = v14 + 1;
                } else {
                    v40 = i32(v20 + 0x220);
                    if (!(r36 < f32(v40))) {
                        v44 = i32(v20 + 0x550);
                        v43 = v14 + 1;
                        v45 = i32(v32);
                        for (;;) {
                            ++i;
                            v48 = i * 0x10;
                            if (i >= v45) break;
                            if (f32(v20 + 0x548) < f32(v48 + v40)) {
                                i32(v20 + 0x54C) = i;
                                break;
                            }
                            v45 = i32(v32);
                        }
                    } else {
                        v43 = v14 + 1;
                        i32(v20 + 0x54C) = 0;
                        v44 = i32(v20 + 0x550);
                    }
                }
                v53 = i32(v20 + 0x54C);
                if (v53 >= v44) {
                    v55 = i32(v32);
                } else {
                    i32(v20 + 0x54C) = v44;
                    v53 = v44;
                    v55 = i32(v32);
                }
                v58 = v43 * 4;
                if (v53 >= v55) {
                    i32(v20 + 0x54C) = v55 - 1;
                    v58 = v43 * 4;
                }
                v17 = v58;
                v14 = v43;
                if (shown_car(v17 + 0x3D1C90) == 0 || v43 >= shown_cars()) break;
            }
        }
        j = 0;
        v68 = call(f_002112E8, 0x218FDC, -1);
        v74 = shown_car(0x3D1C90);
        k = 0;
        v77 = visual_car(v68 * 4 + 0x3D1C90);
        if (v74 != 0) {
            v78 = 0;
            for (;;) {
                v81 = shown_car(v78 + 0x3D1C90);
                v82 = j * 4;
                if (v81 != v77) {
                    ++j;
                    keep_other_car(frame.sp + v82, v81);
                }
                ++k;
                v78 = k * 4;
                v86 = shown_car(v78 + 0x3D1C90);
                v88 = k < shown_cars();
                if (v86 == 0 || v88 == 0) break;
            }
        }
        r94 = call_f(f_0034F570, 0x219058, Num(1.0f));
        v97 = call(f_0034F5A0, 0x219064, 0);
        if (j > 0) {
            v103 = (int32_t)((uint32_t)v97 >> 0x10) & 0xFF;
            v104 = (int32_t)((uint32_t)(v97 & 0xFF00) >> 8);
            v107 = v97 & 0xFF;
            v109 = frame.sp;
            v111 = j;
            if ((j & 1) != 0) {
                v112 = other_car(frame.sp);
                r113 = f32(v112 + 0x554);
                if (!(1.0f < r113)) {
                    f32(v112 + 0x558) = r113;
                    i32(v112 + 0x55C) = v97;
                } else {
                    f32(v112 + 0x558) = 1.0f;
                    v125 = to_int(to_float(v103) * r113);
                    v127 = to_int(to_float(v104) * r113);
                    v129 = to_int(to_float(v107) * r113);
                    i32(v112 + 0x55C) = ((0xFF < v129 ? 0xFF : v129) & 0xFF) | (int32_t)0xFF000000u | ((((0xFF < v127 ? 0xFF : v127) & 0xFF) * 0x100) | (((0xFF < v125 ? 0xFF : v125) & 0xFF) << 0x10));
                }
                --v111;
                v109 += 4;
                if (v111 == 0) goto L2192AC;
            }
            for (;;) {
                v144 = other_car(v109);
                r145 = f32(v144 + 0x554);
                if (!(1.0f < r145)) {
                    f32(v144 + 0x558) = r145;
                    i32(v144 + 0x55C) = v97;
                } else {
                    f32(v144 + 0x558) = 1.0f;
                    v157 = to_int(to_float(v103) * r145);
                    v159 = to_int(to_float(v104) * r145);
                    v161 = to_int(to_float(v107) * r145);
                    i32(v144 + 0x55C) = ((0xFF < v161 ? 0xFF : v161) & 0xFF) | (int32_t)0xFF000000u | ((((0xFF < v159 ? 0xFF : v159) & 0xFF) * 0x100) | (((0xFF < v157 ? 0xFF : v157) & 0xFF) << 0x10));
                }
                v176 = other_car(v109 + 4);
                r177 = f32(v176 + 0x554);
                if (!(1.0f < r177)) {
                    f32(v176 + 0x558) = r177;
                    i32(v176 + 0x55C) = v97;
                } else {
                    f32(v176 + 0x558) = 1.0f;
                    v189 = to_int(to_float(v103) * r177);
                    v191 = to_int(to_float(v104) * r177);
                    v193 = to_int(to_float(v107) * r177);
                    i32(v176 + 0x55C) = ((0xFF < v193 ? 0xFF : v193) & 0xFF) | (int32_t)0xFF000000u | ((((0xFF < v191 ? 0xFF : v191) & 0xFF) * 0x100) | (((0xFF < v189 ? 0xFF : v189) & 0xFF) << 0x10));
                }
                v111 -= 2;
                v109 += 8;
                if (v111 == 0) break;
            }
        }
L2192AC:
        r208 = f32(v77 + 0x554);
        if (!(1.0f < r208)) {
            f32(v77 + 0x558) = r208;
            i32(v77 + 0x55C) = v97;
        } else {
            v232 = to_int(to_float((int32_t)((uint32_t)v97 >> 0x10) & 0xFF) * r208);
            f32(v77 + 0x558) = 1.0f;
            v234 = to_int(to_float((int32_t)((uint32_t)v97 >> 8) & 0xFF) * r208);
            v236 = to_int(to_float(v97 & 0xFF) * r208);
            i32(v77 + 0x55C) = ((0xFF >= v236 ? v236 : 0xFF) & 0xFF) | (int32_t)0xFF000000u | ((((0xFF >= v234 ? v234 : 0xFF) & 0xFF) * 0x100) | (((0xFF >= v232 ? v232 : 0xFF) & 0xFF) << 0x10));
        }
        v251 = 0 - j;
        if (j > 0) {
            v252 = frame.sp;
            v253 = v251 & 3;
            v254 = j;
            if (v253 != 0) {
                if (v253 < 3) {
                    v258 = other_car(frame.sp);
                    if (v253 < 2) {
                        v254 = j - 1;
                        call(f_00218958, 0x2193B8, v258);
                        v252 = frame.sp + 4;
                    }
                    v262 = other_car(v252);
                    --v254;
                    v252 += 4;
                    call(f_00218958, 0x2193CC, v262);
                }
                v266 = other_car(v252);
                --v254;
                v252 += 4;
                call(f_00218958, 0x2193DC, v266);
                if (v254 == 0) goto L219418;
            }
            v270 = other_car(v252);
            for (;;) {
                v254 -= 4;
                call(f_00218958, 0x2193F4, v270);
                v274 = other_car(v252 + 4);
                call(f_00218958, 0x2193FC, v274);
                v278 = other_car(v252 + 8);
                call(f_00218958, 0x219404, v278);
                v282 = other_car(v252 + 0xC);
                v252 += 0x10;
                call(f_00218958, 0x219410, v282);
                if (v254 == 0) break;
                v270 = other_car(v252);
            }
        }
L219418:
        v286 = 0 - j;
        if (j > 0) {
            v287 = frame.sp;
            v288 = v286 & 3;
            v289 = j;
            if (v288 != 0) {
                if (v288 < 3) {
                    v293 = other_car(frame.sp);
                    if (v288 < 2) {
                        v289 = j - 1;
                        call(f_002189C8, 0x21944C, v293);
                        v287 = frame.sp + 4;
                    }
                    v297 = other_car(v287);
                    --v289;
                    v287 += 4;
                    call(f_002189C8, 0x219460, v297);
                }
                v301 = other_car(v287);
                --v289;
                v287 += 4;
                call(f_002189C8, 0x219470, v301);
                if (v289 == 0) goto L2194A8;
            }
            v305 = other_car(v287);
            for (;;) {
                v289 -= 4;
                call(f_002189C8, 0x219484, v305);
                v309 = other_car(v287 + 4);
                call(f_002189C8, 0x21948C, v309);
                v313 = other_car(v287 + 8);
                call(f_002189C8, 0x219494, v313);
                v317 = other_car(v287 + 0xC);
                v287 += 0x10;
                call(f_002189C8, 0x2194A0, v317);
                if (v289 == 0) break;
                v305 = other_car(v287);
            }
        }
L2194A8:
        m = 0;
        if (j > 0) {
            v322 = m * 4;
            for (;;) {
                ++m;
                v324 = other_car(frame.sp + v322);
                call(f_0034F570, 0x2194CC, Num(f32(v324 + 0x558)));
                call(f_0034F5A0, 0x2194D4, i32(v324 + 0x55C));
                call(f_00220698, 0x2194E4, i32(v324 + 0x5E8), Num(f32(i32(v324 + 0x3C) + 0xA4)));
                call(f_00220698, 0x2194F4, i32(v324 + 0x5EC), Num(f32(i32(v324 + 0x3C) + 0x100)));
                call(f_00220698, 0x219504, i32(v324 + 0x5F0), Num(f32(i32(v324 + 0x3C) + 0x15C)));
                call(f_00220698, 0x219514, i32(v324 + 0x5F4), Num(f32(i32(v324 + 0x3C) + 0x1B8)));
                v322 = m * 4;
                if (m >= j) break;
            }
        }
        if (g_cars == nullptr || v77 != 0) call(f_00218C38, 0x219528, v77);  // in the list the car of this view may be gone
        call(f_0034F5A0, 0x219530, v97);
        v11 = call(f_0034F570, 0x219538, r94);
    }
    return ret(v11);
}
DECOMP_PORT_INSIDE(00218E68, kDiffNoResult)

// VisualCarUpdateTransforms
static void decomp_0021C370(void) {
    Frame frame(0x30);
    int32_t v5 = call(f_001795E8, 0x21C384);
    int32_t v9 = 0x3D0000;
    int32_t v10 = shown_car(0x3D1C90);
    int32_t v11 = 0x3D1C90;
    if (v10 != 0) {
        int32_t v12 = v5;
        for (;;) {
            v11 += 4;
            v9 = call(f_0021BDF0, 0x21C3A8, v10, v12);
            v10 = shown_car(v11);
            v12 = v5;
            if (v10 == 0) break;
        }
    }
    return ret(v9);
}
DECOMP_PORT_INSIDE(0021C370, kDiffNoResult)

extern "C" void port_0020F4A0_cars(VisualCarTraversal *cars) { over(cars, 0x0020F4A0, decomp_0020F4A0, [] { f_0020F4A0_cars(g_cars); }, 0); }
extern "C" void port_00218E68_cars(VisualCarTraversal *cars) { over(cars, 0x00218E68, decomp_00218E68, [] { f_00218E68_cars(g_cars); }, kDiffNoResult); }
extern "C" void port_0021C370_cars(VisualCarTraversal *cars) { over(cars, 0x0021C370, decomp_0021C370, [] { f_0021C370_cars(g_cars); }, kDiffNoResult); }
