// Smoke: engine, exhaust, radiator, tires, dust of the ground and of the air.
// Names it looks up (settings, widgets, parts): hay, radiator, count, arm, dir.
// Memory it takes, bytes: "engine smoke man" 1548, "misc smoke man" 16, "exhaust smoke man" 2568, "radiator smoke man" 8, "wheel smoke man" 2068.
// State: 0x3D9464, 0x3D9448, 0x406408, 0x3D9458, 0x3D945C, 0x3D9460, 0x3D9468, 0x3D9450, 0x3D9454, 0x3D9440.
// Called by: effects, debris, scene.
// Checked against the original by decomp_parity_test and EOD_DIFF; see port.h for the words it is written in.
#include "port.h"

extern "C" {
void f_00119290(void), f_0012DC30(void), f_0012DC38(void), f_0012E7D0(void), f_0012E870(void), f_0012F3C8(void), f_001326F8(void);
void f_00139318(void), f_0013B610(void), f_0013B8B0(void), f_001D4F48(void), f_00211200(void), f_002112B8(void), f_002112E8(void);
void f_00211378(void), f_002114B0(void), f_002114D0(void), f_002117E8(void), f_002117F0(void), f_002122D0(void), f_00212600(void);
void f_00212778(void), f_0021CAF8(void), f_0021CD90(void), f_002E7D78(void), f_002E7E08(void), f_002E8450(void), f_002E8478(void);
void f_002E8648(void), f_002E8718(void), f_002E8768(void), f_002E87B0(void), f_002E8C48(void), f_002E8CE8(void), f_002E8D20(void);
void f_002E9650(void), f_002E96D8(void), f_002E9708(void), f_002E9888(void), f_002E99E0(void), f_002E9CC0(void), f_002E9D80(void);
void f_002E9DC0(void), f_002E9F70(void), f_002EA118(void), f_002EA2A8(void), f_002EA548(void), f_002EA5C0(void), f_002EA5C8(void);
void f_002EA6B0(void), f_002EA860(void), f_002EAA68(void), f_002EACB0(void), f_002EAD80(void), f_002EAE08(void), f_002EAEA0(void);
void f_002EAEE8(void), f_002EAFE8(void), f_002EAFF8(void), f_002EB1A0(void), f_002EB368(void), f_002EB520(void), f_002EB6C8(void);
void f_002EB860(void), f_002EB9F8(void), f_002EBDC8(void), f_002EBEB8(void), f_002EC178(void), f_002EC280(void), f_002EC500(void);
void f_002ECA08(void), f_002ECBD8(void), f_002ECC80(void), f_002ECCB8(void), f_002ECCF8(void), f_002ECDF0(void), f_002ED068(void);
void f_002ED0D0(void), f_002ED120(void), f_002ED168(void), f_002ED1E0(void), f_002ED358(void), f_002ED3D8(void), f_002ED448(void);
void f_002ED518(void), f_002ED618(void), f_002ED760(void), f_002ED7B8(void), f_002ED808(void), f_002ED948(void), f_002ED9B8(void);
void f_002EDA18(void), f_002EDAF8(void), f_002F00B8(void), f_002F01B8(void), f_00303120(void), f_00303160(void), f_00303308(void);
void f_00308560(void), f_00331DF0(void), f_00331E48(void), f_00337718(void), f_0034DFE0(void), f_0034F710(void), f_0034F760(void);
void f_0034F888(void), f_0034F8D0(void), f_0035DF10(void), f_00361708(void), f_00361BC8(void), f_0039BB28(void), f_0039BD68(void);
void f_003A5FD0(void);
}

using namespace decomp_lang;

// SmokeBegin
static void decomp_002E87F8(void) {
    Frame frame(0x50);
    int32_t v13 = call(f_0012E870, 0x2E882C, 0x60C, 0x41FB38 /* "engine smoke man" */);
    i32(0x3D9458) = call(f_002EDA18, 0x2E8838, v13);
    int32_t v24 = call(f_0012E870, 0x2E884C, 0x10, 0x41FB50 /* "misc smoke man" */);
    i32(0x3D9460) = call(f_002ED448, 0x2E8858, v24);
    int32_t v35 = call(f_0012E870, 0x2E886C, 0xA08, 0x41FB60 /* "exhaust smoke man" */);
    i32(0x3D945C) = call(f_002ED808, 0x2E8874, v35);
    int32_t v45 = call(f_0012E870, 0x2E8888, 8, 0x41FB78 /* "radiator smoke man" */);
    i32(0x3D9468) = call(f_002ED1E0, 0x2E8890, v45);
    int32_t v55 = call(f_0012E870, 0x2E88A4, 0x814, 0x41FB90 /* "wheel smoke man" */);
    i32(0x3D9464) = call(f_002ED0D0, 0x2E88AC, v55);
    call(f_0021CD90, 0x2E88C0, 0x2ED488, 6);
    return tail(frame, f_0021CD90, 0x2EA400, 7);
}
DECOMP_PORT(002E87F8, kDiffNoResult)

// SmokeEnd
static void decomp_002E88E8(void) {
    Frame frame(0x40);
    call(f_0021CAF8, 0x2E890C, 0x2EA400);
    int32_t v14 = call(f_0021CAF8, 0x2E8918, 0x2ED488);
    int32_t v17 = i32(0x3D9464);
    if (v17 != 0) v14 = call(f_002EACB0, 0x2E892C, v17, 3);
    i32(0x3D9464) = 0;
    int32_t v22 = i32(0x3D9468);
    if (v22 != 0) v14 = call(f_002EA548, 0x2E8948, v22, 3);
    i32(0x3D9468) = 0;
    int32_t v27 = i32(0x3D9460);
    if (v27 != 0) v14 = call(f_002E9CC0, 0x2E8964, v27, 3);
    i32(0x3D9460) = 0;
    int32_t v32 = i32(0x3D945C);
    if (v32 != 0) v14 = call(f_002E9650, 0x2E8980, v32, 3);
    i32(0x3D945C) = 0;
    int32_t v37 = i32(0x3D9458);
    if (v37 == 0) {
        i32(0x3D9458) = 0;
    } else {
        v14 = call(f_002E8C48, 0x2E899C, v37, 3);
        i32(0x3D9458) = 0;
    }
    return ret(v14);
}
DECOMP_PORT(002E88E8, kDiffNoResult)

// SmokeReset
static void decomp_002E89B8(void) {
    Frame frame(0x10);
    call(f_002ED9B8, 0x2E89D0, i32(0x3D9458));
    call(f_002ED7B8, 0x2E89DC, i32(0x3D945C));
    call(f_002ED3D8, 0x2E89E8, i32(0x3D9460));
    call(f_002ED168, 0x2E89F4, i32(0x3D9468));
    return tail(frame, f_002EAD80, i32(0x3D9464));
}
DECOMP_PORT(002E89B8, kDiffNoResult)

// SmokeDraw
static void decomp_002E8A08(void) {
    Frame frame(0x10);
    call(f_0034F760, 0x2E8A18);
    call(f_0034DFE0, 0x2E8A20, 0x100);
    call(f_002E8CE8, 0x2E8A2C, i32(0x3D9458));
    call(f_002E96D8, 0x2E8A38, i32(0x3D945C));
    call(f_002E9D80, 0x2E8A44, i32(0x3D9460));
    call(f_002EA5C0, 0x2E8A50, i32(0x3D9468));
    call(f_002EAEA0, 0x2E8A5C, i32(0x3D9464));
    call(f_002F00B8, 0x2E8A64);
    return tail(frame, f_0034F710);
}
DECOMP_PORT(002E8A08, kDiffNoResult)

// SmokeUpdate
static void decomp_002E8A70(void) {
    Frame frame(0x280);
    int32_t v18;
    if (!(abs(call_f(f_002114B0, 0x2E8A98)) <= 1.1920929e-07f)) {
        int32_t v26 = 0;
        call(f_002ED948, 0x2E8AE0, i32(0x3D9458));
        call(f_002ED760, 0x2E8AE8, i32(0x3D945C));
        call(f_002ED358, 0x2E8AF4, i32(0x3D9460));
        call(f_002ED120, 0x2E8AFC, i32(0x3D9468));
        call(f_002EAE08, 0x2E8B04, i32(0x3D9464));
        int32_t v47 = call(f_002E87B0, 0x2E8B0C);
        call(f_003A5FD0, 0x2E8B20, frame.sp, 1, v47 * 4);
        v18 = call(f_002ECBD8, 0x2E8B28, frame.sp);
        if (v47 > 0) {
            v18 = v26 * 4;
            for (;;) {
                int32_t v63 = v26 + 1;
                if (i32(frame.sp + v18) != 0) {
                    int32_t v65 = call(f_002E8768, 0x2E8B50, v26);
                    int32_t v68 = i32(v65 + 0x58);
                    call(f_002E8D20, 0x2E8B64, i32(0x3D9458), v26, v68);
                    call(f_002ED618, 0x2E8B70, i32(0x3D945C), v26);
                    call(f_002EA5C8, 0x2E8B80, i32(0x3D9468), v26, v68);
                    v63 = v26 + 1;
                }
                call(f_002EAEE8, 0x2E8B98, i32(0x3D9464), v26, 0);
                call(f_002EAEE8, 0x2E8BA8, i32(0x3D9464), v26, 1);
                call(f_002EAEE8, 0x2E8BB8, i32(0x3D9464), v26, 2);
                call(f_002EAEE8, 0x2E8BC8, i32(0x3D9464), v26, 3);
                v26 = v63;
                v18 = v26 * 4;
                if (v26 >= v47) break;
            }
        }
    } else {
        v18 = 1;
    }
    return ret(v18);
}
DECOMP_PORT(002E8A70, kDiffNoResult)

// SmokeMakeCrashDust
static void decomp_002E8C00(void) {
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const Num x0 = arg_f(0);
    return tail(f_002F01B8, self, b, Num(4.0f), Num(x0 * 0.25f), x0, Num(0.7f), Num(0.15f));
}
DECOMP_PORT(002E8C00, kDiffNoResult)

// SmokeMakeRocketSmoke
static void decomp_002E8C38(void) {
    return tail(f_00331DF0, 0x41FBA0 /* "SmokeMakeRocketSmoke not currently supported" */);
}
DECOMP_PORT(002E8C38, 0)

// EngineSmokeDestroy
static void decomp_002E8C48(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0x608);
    if (v7 != 0) call_at(i32(i32(v7) + 8), 0x2E8C78, v7, 3);
    int32_t v17 = i32(self + 0x604);
    i32(self + 0x608) = 0;
    if (v17 != 0) call_at(i32(i32(v17) + 8), 0x2E8C94, v17, 3);
    int32_t v25 = i32(self + 0x600);
    i32(self + 0x604) = 0;
    if (v25 != 0) call_at(i32(i32(v25) + 8), 0x2E8CB0, v25, 3);
    int32_t v33 = b & 1;
    i32(self + 0x600) = 0;
    if (v33 == 0) return ret(v33);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(002E8C48, kDiffNoResult)

// EngineSmokeDraw
static void decomp_002E8CE8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00303160, 0x2E8D00, i32(self + 0x600));
    call(f_00303160, 0x2E8D08, i32(self + 0x604));
    return tail(frame, f_00303160, i32(self + 0x608));
}
DECOMP_PORT(002E8CE8, kDiffNoResult)

// EngineSmokeMakeLight
static void decomp_002E9150(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2E916C, frame.sp);
    f32(frame.sp + 0x80) = 0.9f;
    f32(frame.sp + 4) = 1.5f;
    f32(frame.sp + 8) = 0.2f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x88) = 0.9f;
    i32(frame.sp) = 0x60;
    i32(frame.sp + 0x10) = 1;
    f32(frame.sp + 0x84) = 0.9f;
    i32(frame.sp + 0xC) = 1;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    int32_t v33 = i32(0x3D9448);
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x34) = 3.0f;
    f32(frame.sp + 0x38) = -0.15f;
    f32(frame.sp + 0x40) = 0.1f;
    f32(frame.sp + 0x5C) = -0.1f;
    f32(frame.sp + 0x50) = -0.4f;
    f32(frame.sp + 0x54) = 0.4f;
    f32(frame.sp + 0x48) = 1.9f;
    f32(frame.sp + 0x4C) = 0.8f;
    f32(frame.sp + 0x60) = -0.5f;
    f32(frame.sp + 0x64) = 1.0f;
    i32(frame.sp + 0x30) = 0;
    f32(frame.sp + 0x3C) = 1.0f;
    f32(frame.sp + 0x44) = 1.0f;
    f32(frame.sp + 0x58) = 0.8f;
    int32_t v61 = call(f_00303308, 0x2E92C0, frame.sp, 0x41FBE0 /* "light engine smoke" */, v33);
    int32_t v64 = i32(v61);
    i32(self + 0x600) = v61;
    call_at(i32(v64 + 0x2C), 0x2E92D8, v61);
    return ret(call(f_00308560, 0x2E92E4));
}
DECOMP_PORT(002E9150, kDiffNoResult)

// EngineSmokeMakeMedium
static void decomp_002E92F8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2E9314, frame.sp);
    f32(frame.sp + 0x80) = 0.9f;
    f32(frame.sp + 4) = 1.5f;
    f32(frame.sp + 8) = 0.2f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x88) = 0.9f;
    i32(frame.sp) = 0x60;
    i32(frame.sp + 0x10) = 1;
    f32(frame.sp + 0x84) = 0.9f;
    i32(frame.sp + 0xC) = 1;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    int32_t v33 = i32(0x3D9448);
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x34) = 3.0f;
    f32(frame.sp + 0x38) = -0.15f;
    f32(frame.sp + 0x40) = 0.1f;
    f32(frame.sp + 0x5C) = -0.1f;
    f32(frame.sp + 0x50) = -0.4f;
    f32(frame.sp + 0x54) = 0.4f;
    f32(frame.sp + 0x48) = 1.9f;
    f32(frame.sp + 0x4C) = 0.8f;
    f32(frame.sp + 0x60) = -0.5f;
    f32(frame.sp + 0x64) = 1.0f;
    i32(frame.sp + 0x30) = 0;
    f32(frame.sp + 0x3C) = 1.0f;
    f32(frame.sp + 0x44) = 1.0f;
    f32(frame.sp + 0x58) = 0.4f;
    int32_t v61 = call(f_00303308, 0x2E9468, frame.sp, 0x41FBF8 /* "heavy engine smoke" */, v33);
    int32_t v64 = i32(v61);
    i32(self + 0x604) = v61;
    call_at(i32(v64 + 0x2C), 0x2E9480, v61);
    return ret(call(f_00308560, 0x2E948C));
}
DECOMP_PORT(002E92F8, kDiffNoResult)

// EngineSmokeMakeHeavy
static void decomp_002E94A0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2E94BC, frame.sp);
    f32(frame.sp + 0x80) = 0.5f;
    f32(frame.sp + 4) = 4.0f;
    f32(frame.sp + 8) = 0.075f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x88) = 0.5f;
    i32(frame.sp + 0x10) = 1;
    i32(frame.sp) = 0x80;
    f32(frame.sp + 0x84) = 0.5f;
    i32(frame.sp + 0xC) = 1;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    int32_t v30 = i32(0x3D9448);
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x30) = 0.25f;
    f32(frame.sp + 0x34) = 2.5f;
    f32(frame.sp + 0x38) = -0.15f;
    f32(frame.sp + 0x3C) = 0.8f;
    f32(frame.sp + 0x44) = 0.4f;
    f32(frame.sp + 0x58) = 0.1f;
    f32(frame.sp + 0x5C) = 0.2f;
    f32(frame.sp + 0x50) = -0.9f;
    f32(frame.sp + 0x54) = 0.9f;
    f32(frame.sp + 0x48) = 6.0f;
    f32(frame.sp + 0x60) = -0.75f;
    f32(frame.sp + 0x64) = 1.0f;
    i32(frame.sp + 0x40) = 0;
    f32(frame.sp + 0x4C) = 1.0f;
    int32_t v62 = call(f_00303308, 0x2E9614, frame.sp, 0x41FC10 /* "engine fire smoke" */, v30);
    int32_t v65 = i32(v62);
    i32(self + 0x608) = v62;
    call_at(i32(v65 + 0x2C), 0x2E962C, v62);
    return ret(call(f_00308560, 0x2E9638));
}
DECOMP_PORT(002E94A0, kDiffNoResult)

// ExhaustSmokeDestroy
static void decomp_002E9650(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0xA04);
    if (v7 != 0) call_at(i32(i32(v7) + 8), 0x2E9680, v7, 3);
    int32_t v17 = i32(self + 0xA00);
    i32(self + 0xA04) = 0;
    if (v17 != 0) call_at(i32(i32(v17) + 8), 0x2E969C, v17, 3);
    int32_t v25 = b & 1;
    i32(self + 0xA00) = 0;
    if (v25 == 0) return ret(v25);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(002E9650, kDiffNoResult)

// ExhaustSmokeDraw
static void decomp_002E96D8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00303160, 0x2E96F0, i32(self + 0xA00));
    return tail(frame, f_00303160, i32(self + 0xA04));
}
DECOMP_PORT(002E96D8, kDiffNoResult)

// ExhaustSmokeMakeLight
static void decomp_002E9708(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2E9724, frame.sp);
    f32(frame.sp + 4) = 0.2f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x80) = 0.25f;
    i32(frame.sp) = 0x80;
    f32(frame.sp + 8) = 1.0f;
    i32(frame.sp + 0xC) = 1;
    f32(frame.sp + 0x84) = 0.25f;
    f32(frame.sp + 0x88) = 0.25f;
    i32(frame.sp + 0x10) = 0;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    int32_t v30 = i32(0x3D9448);
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x38) = -0.1f;
    f32(frame.sp + 0x40) = 0.05f;
    f32(frame.sp + 0x3C) = 1.0f;
    f32(frame.sp + 0x58) = -0.2f;
    f32(frame.sp + 0x5C) = 0.9f;
    f32(frame.sp + 0x50) = -0.25f;
    f32(frame.sp + 0x54) = 0.25f;
    f32(frame.sp + 0x48) = 0.4f;
    f32(frame.sp + 0x4C) = 0.1f;
    i32(frame.sp + 0x30) = 0;
    f32(frame.sp + 0x44) = 0.25f;
    int32_t v53 = call(f_00303308, 0x2E984C, frame.sp, 0x41FC28 /* "light exhaust" */, v30);
    int32_t v56 = i32(v53);
    i32(self + 0xA00) = v53;
    call_at(i32(v56 + 0x2C), 0x2E9864, v53);
    return ret(call(f_00308560, 0x2E9870));
}
DECOMP_PORT(002E9708, kDiffNoResult)

// ExhaustSmokeMakeDark
static void decomp_002E9888(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2E98A4, frame.sp);
    f32(frame.sp + 4) = 1.75f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x80) = 0.25f;
    f32(frame.sp + 8) = 1.0f;
    i32(frame.sp) = 0x60;
    i32(frame.sp + 0xC) = 1;
    f32(frame.sp + 0x84) = 0.25f;
    f32(frame.sp + 0x88) = 0.25f;
    i32(frame.sp + 0x10) = 0;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    int32_t v29 = i32(0x3D9448);
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x38) = -0.1f;
    f32(frame.sp + 0x40) = 0.05f;
    f32(frame.sp + 0x50) = -0.25f;
    f32(frame.sp + 0x54) = 0.25f;
    f32(frame.sp + 0x48) = 1.5f;
    f32(frame.sp + 0x4C) = 0.15f;
    f32(frame.sp + 0x3C) = 1.5f;
    f32(frame.sp + 0x44) = 0.25f;
    f32(frame.sp + 0x5C) = 0.15f;
    f32(frame.sp + 0x58) = 0.15f;
    int32_t v45 = call(f_00303308, 0x2E99A8, frame.sp, 0x41FC38 /* "dark exhaust" */, v29);
    int32_t v48 = i32(v45);
    i32(self + 0xA04) = v45;
    call_at(i32(v48 + 0x2C), 0x2E99C0, v45);
    return ret(call(f_00308560, 0x2E99CC));
}
DECOMP_PORT(002E9888, kDiffNoResult)

// ExhaustSmokeSpew
static void decomp_002E99E0(void) {
    Frame frame(0x70);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v14 = call(f_002E8768, 0x2E9A0C, c);
    int32_t v19 = call(f_002E7D78, 0x2E9A18, c);
    int32_t v24 = call(f_002E7E08, 0x2E9A24, v19, d);
    if (frame.sp != v24 + 0x24) {
        f32(frame.sp) = f32(v24 + 0x24) * f32(v14) + f32(v24 + 0x28) * f32(v14 + 0xC) + f32(v24 + 0x2C) * f32(v14 + 0x18);
        f32(frame.sp + 4) = f32(v24 + 0x24) * f32(v14 + 4) + f32(v24 + 0x28) * f32(v14 + 0x10) + f32(v24 + 0x2C) * f32(v14 + 0x1C);
        f32(frame.sp + 8) = f32(v24 + 0x24) * f32(v14 + 8) + f32(v24 + 0x28) * f32(v14 + 0x14) + f32(v24 + 0x2C) * f32(v14 + 0x20);
    } else {
        Num r32 = f32(frame.sp);
        Num r34 = f32(frame.sp + 4);
        Num r35 = f32(frame.sp + 8);
        Num r39 = f32(v14 + 4);
        Num r40 = f32(v14 + 0x1C);
        Num r41 = f32(v14 + 0x10);
        Num r45 = f32(v14 + 8);
        Num r46 = f32(v14 + 0x14);
        Num r47 = f32(v14 + 0x20);
        f32(frame.sp) = r32 * f32(v14) + r34 * f32(v14 + 0xC) + r35 * f32(v14 + 0x18);
        f32(frame.sp + 4) = r32 * r39 + r34 * r41 + r35 * r40;
        f32(frame.sp + 8) = r32 * r45 + r34 * r46 + r35 * r47;
    }
    f32(frame.sp) = f32(frame.sp) + f32(v14 + 0x24);
    f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v14 + 0x28);
    f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v14 + 0x2C);
    if (frame.sp + 0x10 != v24 + 0xC) {
        f32(frame.sp + 0x10) = f32(v24 + 0xC) * f32(v14) + f32(v24 + 0x10) * f32(v14 + 0xC) + f32(v24 + 0x14) * f32(v14 + 0x18);
        f32(frame.sp + 0x14) = f32(v24 + 0xC) * f32(v14 + 4) + f32(v24 + 0x10) * f32(v14 + 0x10) + f32(v24 + 0x14) * f32(v14 + 0x1C);
        f32(frame.sp + 0x18) = f32(v24 + 0xC) * f32(v14 + 8) + f32(v24 + 0x10) * f32(v14 + 0x14) + f32(v24 + 0x14) * f32(v14 + 0x20);
    } else {
        Num r90 = f32(v24 + 0xC);
        Num r91 = f32(frame.sp + 0x14);
        Num r92 = f32(frame.sp + 0x18);
        Num r99 = f32(v14 + 4);
        Num r100 = f32(v14 + 0x1C);
        Num r101 = f32(v14 + 0x10);
        Num r105 = f32(v14 + 8);
        Num r106 = f32(v14 + 0x14);
        Num r107 = f32(v14 + 0x20);
        f32(frame.sp + 0x10) = r90 * f32(v14) + r91 * f32(v14 + 0xC) + r92 * f32(v14 + 0x18);
        f32(frame.sp + 0x14) = r90 * r99 + r91 * r101 + r92 * r100;
        f32(frame.sp + 0x18) = r90 * r105 + r91 * r106 + r92 * r107;
    }
    int32_t v147 = i16(0x406408);
    int32_t v149 = i32(i32(b) + 0x18);
    f32(frame.sp + 0x10) = f32(v14 + 0x34) + f32(frame.sp + 0x10) * 1.75f;
    f32(frame.sp + 0x14) = f32(v14 + 0x38) + f32(frame.sp + 0x14) * 1.75f;
    f32(frame.sp + 0x18) = f32(v14 + 0x3C) + f32(frame.sp + 0x18) * 1.75f;
    return ret(call_at(v149, 0x2E9CA0, b, frame.sp, frame.sp + 0x10, v147, -1, v14 + 0x34, Num(1.0f)));
}
DECOMP_PORT(002E99E0, kDiffNoResult)

// MiscSmokeDestroy
static void decomp_002E9CC0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v7 = i32(self + 0xC);
    if (v7 != 0) call_at(i32(i32(v7) + 8), 0x2E9CF0, v7, 3);
    int32_t v17 = i32(self + 8);
    i32(self + 0xC) = 0;
    if (v17 != 0) call_at(i32(i32(v17) + 8), 0x2E9D0C, v17, 3);
    int32_t v25 = i32(self + 4);
    i32(self + 8) = 0;
    if (v25 != 0) call_at(i32(i32(v25) + 8), 0x2E9D28, v25, 3);
    int32_t v33 = i32(self);
    i32(self + 4) = 0;
    if (v33 != 0) call_at(i32(i32(v33) + 8), 0x2E9D44, v33, 3);
    int32_t v41 = b & 1;
    i32(self) = 0;
    if (v41 == 0) return ret(v41);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(002E9CC0, kDiffNoResult)

// MiscSmokeDraw
static void decomp_002E9D80(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00303160, 0x2E9D98, i32(self));
    call(f_00303160, 0x2E9DA0, i32(self + 4));
    call(f_00303160, 0x2E9DA8, i32(self + 8));
    return tail(frame, f_00303160, i32(self + 0xC));
}
DECOMP_PORT(002E9D80, kDiffNoResult)

// MiscSmokeMakeSmallFire
static void decomp_002E9DC0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2E9DDC, frame.sp);
    f32(frame.sp + 0x80) = 0.2f;
    f32(frame.sp + 4) = 0.95f;
    f32(frame.sp + 8) = 1.0f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x88) = 0.2f;
    i32(frame.sp) = 0xC0;
    i32(frame.sp + 0x10) = 1;
    f32(frame.sp + 0x84) = 0.2f;
    i32(frame.sp + 0xC) = 1;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    int32_t v31 = i32(0x3D9448);
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x30) = 0.15f;
    f32(frame.sp + 0x34) = 3.0f;
    f32(frame.sp + 0x38) = -0.15f;
    f32(frame.sp + 0x40) = 0.05f;
    f32(frame.sp + 0x3C) = 1.15f;
    f32(frame.sp + 0x44) = 0.5f;
    f32(frame.sp + 0x58) = 0.25f;
    f32(frame.sp + 0x5C) = 0.1f;
    f32(frame.sp + 0x54) = 0.75f;
    f32(frame.sp + 0x48) = 1.4f;
    f32(frame.sp + 0x4C) = 0.4f;
    f32(frame.sp + 0x60) = -0.75f;
    f32(frame.sp + 0x64) = 1.0f;
    f32(frame.sp + 0x50) = -0.75f;
    int32_t v63 = call(f_00303308, 0x2E9F38, frame.sp, 0x41FC48 /* "small fire smoke" */, v31);
    int32_t v66 = i32(v63);
    i32(self) = v63;
    call_at(i32(v66 + 0x2C), 0x2E9F50, v63);
    return ret(call(f_00308560, 0x2E9F5C));
}
DECOMP_PORT(002E9DC0, kDiffNoResult)

// MiscSmokeMakeLargeFire
static void decomp_002E9F70(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2E9F8C, frame.sp);
    f32(frame.sp + 0x80) = 0.35f;
    f32(frame.sp + 4) = 3.5f;
    f32(frame.sp + 8) = 0.15f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x88) = 0.35f;
    i32(frame.sp) = 0x60;
    i32(frame.sp + 0x10) = 1;
    f32(frame.sp + 0x84) = 0.35f;
    i32(frame.sp + 0xC) = 1;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    int32_t v33 = i32(0x3D9448);
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x34) = 3.0f;
    f32(frame.sp + 0x38) = -0.15f;
    f32(frame.sp + 0x40) = 0.05f;
    f32(frame.sp + 0x44) = 0.5f;
    f32(frame.sp + 0x58) = 0.25f;
    f32(frame.sp + 0x5C) = 0.1f;
    f32(frame.sp + 0x50) = -0.45f;
    f32(frame.sp + 0x54) = 0.45f;
    f32(frame.sp + 0x48) = 4.0f;
    f32(frame.sp + 0x4C) = 0.75f;
    f32(frame.sp + 0x60) = -0.75f;
    f32(frame.sp + 0x64) = 1.0f;
    f32(frame.sp + 0x30) = 1.0f;
    f32(frame.sp + 0x3C) = 1.0f;
    int32_t v61 = call(f_00303308, 0x2EA0E0, frame.sp, 0x41FC60 /* "large fire smoke" */, v33);
    int32_t v64 = i32(v61);
    i32(self + 4) = v61;
    call_at(i32(v64 + 0x2C), 0x2EA0F8, v61);
    return ret(call(f_00308560, 0x2EA104));
}
DECOMP_PORT(002E9F70, kDiffNoResult)

// MiscSmokeMakeEventDust
static void decomp_002EA118(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2EA134, frame.sp);
    f32(frame.sp + 4) = 4.25f;
    f32(frame.sp + 8) = 0.34f;
    f32(frame.sp + 0x80) = 1.0f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x84) = 0.35f;
    i32(frame.sp) = 0x80;
    i32(frame.sp + 0xC) = 1;
    i32(frame.sp + 0x10) = 9;
    f32(frame.sp + 0x88) = 1.0f;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 0.5f;
    f32(frame.sp + 0x88) = 0.5f;
    f32(frame.sp + 0x84) = 0.5f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x34) = 4.0f;
    f32(frame.sp + 0x38) = -0.1f;
    f32(frame.sp + 0x3C) = 2.0f;
    f32(frame.sp + 0x40) = 0.1f;
    f32(frame.sp + 0x48) = 6.5f;
    f32(frame.sp + 0x50) = -0.85f;
    f32(frame.sp + 0x54) = 0.85f;
    f32(frame.sp + 0x60) = -0.75f;
    f32(frame.sp + 0x64) = 1.0f;
    f32(frame.sp + 0x30) = 2.0f;
    f32(frame.sp + 0x4C) = 1.0f;
    f32(frame.sp + 0x5C) = 1.0f;
    int32_t v53 = call(f_002ECC80, 0x2EA260);
    int32_t v59 = call(f_00303308, 0x2EA270, frame.sp, 0x41FC78 /* "event dust" */, v53);
    int32_t v62 = i32(v59);
    i32(self + 8) = v59;
    call_at(i32(v62 + 0x2C), 0x2EA288, v59);
    return ret(call(f_00308560, 0x2EA294));
}
DECOMP_PORT(002EA118, kDiffNoResult)

// MiscSmokeMakeHay
static void decomp_002EA2A8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2EA2C4, frame.sp);
    f32(frame.sp + 0x80) = 4.0f;
    f32(frame.sp + 4) = 1.25f;
    i32(frame.sp + 0xC) = 1;
    i32(frame.sp + 0x10) = 0xB;
    f32(frame.sp + 8) = 1.0f;
    i32(frame.sp) = 0x40;
    f32(frame.sp + 0x84) = 1.0f;
    f32(frame.sp + 0x88) = 4.0f;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    int32_t v28 = i32(0x3D9454);
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x38) = 0.75f;
    f32(frame.sp + 0x3C) = 0.5f;
    f32(frame.sp + 0x40) = 0.1f;
    f32(frame.sp + 0x4C) = 0.2f;
    f32(frame.sp + 0x50) = -4.0f;
    f32(frame.sp + 0x54) = 4.0f;
    f32(frame.sp + 0x60) = -0.25f;
    f32(frame.sp + 0x64) = 1.0f;
    f32(frame.sp + 0x34) = 4.0f;
    f32(frame.sp + 0x30) = 4.0f;
    f32(frame.sp + 0x5C) = 1.0f;
    int32_t v45 = call(f_00303308, 0x2EA3C8, frame.sp, 0x41FC88 /* "hay" */, v28);
    int32_t v48 = i32(v45);
    i32(self + 0xC) = v45;
    call_at(i32(v48 + 0x2C), 0x2EA3E0, v45);
    return ret(call(f_00308560, 0x2EA3EC));
}
DECOMP_PORT(002EA2A8, kDiffNoResult)

// SmokeOnHayHit
static void decomp_002EA400(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    int32_t v13 = i32(0x3D9460);
    if (i32(self + 0x18) == 0x6F) {
        Num r33 = f32(self + 0xC);
        Num r34 = f32(self + 0x10);
        Num r36 = f32(self + 0x14);
        int32_t i = 0;
        int32_t v42 = call(f_002E8718, 0x2EA49C, 5);
        f32(frame.sp) = -f32(self + 0xC);
        int32_t v54 = to_int(sqrt(r33 * r33 + r34 * r34 + r36 * r36) * 0.5f) + v42;
        f32(frame.sp + 4) = -f32(self + 0x10);
        f32(frame.sp + 8) = -f32(self + 0x14);
        if (v54 > 0) {
            int32_t v58 = i32(v13 + 0xC);
            for (;;) {
                ++i;
                call_at(i32(i32(v58) + 0x18), 0x2EA514, v58, self, frame.sp, i16(0x406408), -1, Num(1.0f));
                if (i >= v54) break;
                v58 = i32(v13 + 0xC);
            }
        }
    } else {
        int32_t v17 = i32(v13 + 8);
        call_at(i32(i32(v17) + 0x18), 0x2EA468, v17, self, self + 0xC, i16(0x406408), -1, Num(1.0f));
    }
    return ret(0x1C);
}
DECOMP_PORT(002EA400, 0)

// RadiatorSmokeDestroy
static void decomp_002EA548(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0012DC30, 0x2EA568, i32(self));
    int32_t v13 = i32(self + 4);
    i32(self) = 0;
    if (v13 != 0) call_at(i32(i32(v13) + 8), 0x2EA584, v13, 3);
    int32_t v21 = b & 1;
    i32(self + 4) = 0;
    if (v21 == 0) return ret(v21);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(002EA548, kDiffNoResult)

// RadiatorSmokeDraw
static void decomp_002EA5C0(void) {
    const int32_t self = arg(0);
    return tail(f_00303160, i32(self + 4));
}
DECOMP_PORT(002EA5C0, kDiffNoResult)

// RadiatorSmokeSetLevel
static void decomp_002EA5C8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v19;
    int32_t v11 = b * 0x68;
    int32_t v16 = i32(self) + v11;
    if (c != 3) {
        v19 = i32(v16 + 0x64);
    } else {
        int32_t v18 = i32(v16 + 0x64);
        v19 = v18;
        if (v18 != 0) {
            v11 = 3;
        } else {
            int32_t v20 = i32(v16 + 0x60);
            v11 = 3;
            if (v20 > 0) {
                i32(v16 + 0x64) = call(f_002E8718, 0x2EA61C, v20) * 0x18 + v16;
                return tail(frame, f_002EAA68, self, b);
            }
        }
        if (c == v11) {
            if (v18 == 0) return ret(v11);
            return tail(frame, f_002EAA68, self, b);
        }
    }
    if (v19 != 0) i32(v16 + 0x64) = 0;
    return ret(v11);
}
DECOMP_PORT(002EA5C8, kDiffNoResult)

// RadiatorSmokeMake
static void decomp_002EA6B0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2EA6CC, frame.sp);
    f32(frame.sp + 0x80) = 0.8f;
    f32(frame.sp + 4) = 1.7f;
    f32(frame.sp + 8) = 0.4f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x88) = 0.8f;
    i32(frame.sp) = 0x80;
    i32(frame.sp + 0x10) = 1;
    f32(frame.sp + 0x84) = 0.6f;
    i32(frame.sp + 0xC) = 1;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    int32_t v37 = i32(0x3D9448);
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x34) = 5.0f;
    f32(frame.sp + 0x38) = -0.05f;
    f32(frame.sp + 0x40) = 0.05f;
    f32(frame.sp + 0x3C) = 1.05f;
    f32(frame.sp + 0x44) = 0.6f;
    f32(frame.sp + 0x58) = 0.15f;
    f32(frame.sp + 0x5C) = 0.85f;
    f32(frame.sp + 0x54) = 0.5f;
    f32(frame.sp + 0x48) = 2.5f;
    f32(frame.sp + 0x4C) = 0.25f;
    f32(frame.sp + 0x60) = -0.5f;
    f32(frame.sp + 0x64) = 1.0f;
    i32(frame.sp + 0x30) = 0;
    f32(frame.sp + 0x50) = -0.5f;
    int32_t v63 = call(f_00303308, 0x2EA828, frame.sp, 0x41FC90 /* "radiator smoke" */, v37);
    int32_t v66 = i32(v63);
    i32(self + 4) = v63;
    call_at(i32(v66 + 0x2C), 0x2EA840, v63);
    return ret(call(f_00308560, 0x2EA84C));
}
DECOMP_PORT(002EA6B0, kDiffNoResult)

// RadiatorSmokeReadCars
static void decomp_002EA860(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    int32_t v67;
    int32_t v73;
    int32_t i;
    int32_t v17;
    int32_t v84;
    int32_t v87;
    int32_t v26;
    int32_t v90;
    int32_t v92;
    int32_t v30;
    int32_t v94;
    int32_t v33;
    int32_t v97;
    int32_t v36;
    int32_t v41;
    int32_t v112;
    int32_t v56;
    int32_t v123;
    call(f_002E87B0, 0x2EA894);
    v17 = call(f_002E87B0, 0x2EA89C);
    v26 = call(f_0012E7D0, 0x2EA8B4, v17 * 0x68, 0x41FCA0 /* "smoke car tab" */);
    v30 = call(f_002E87B0, 0x2EA8BC);
    v33 = v30 - 1;
    if (v30 == 0) {
        i32(self) = v26;
    } else {
        for (;;) {
            --v33;
            if (v33 == -1) {
                i32(self) = v26;
                break;
            }
        }
    }
    v36 = 0;
L2EAA20:
    for (;;) {
        v41 = v36 < call(f_002E87B0, 0x2EAA28);
        if (v41 == 0) return ret(v41);
        v56 = call(f_002E7D78, 0x2EA914, v36);
        v67 = i32(self) + v36 * 0x68;
        if (call(f_002E8478, 0x2EA934, v56, 0x41FCB0 /* "radiator" */) == 0) {
            i32(v67 + 0x60) = 0;
        } else {
            v73 = call(f_002E8450, 0x2EA944, v56, 0x41FCB0 /* "radiator" */);
            i = 0;
            v84 = call_at(i32(i32(v73) + 0x1C), 0x2EA964, v73, 0x41FCC0 /* "count" */);
            i32(v67 + 0x60) = v84;
            if (v84 > 0) {
                v87 = v36 + 1;
                v90 = i * 0x18;
                for (;;) {
                    v92 = i;
                    v94 = v90 + v67;
                    ++i;
                    v97 = call_at(i32(i32(v73) + 0x58), 0x2EA994, v73, v92);
                    call_at(i32(i32(v97) + 0x34), 0x2EA9B4, frame.sp, v97, 0x41FBD8 /* "arm" */);
                    v112 = i32(frame.sp + 8);
                    u64(v94) = u64(frame.sp);
                    i32(v94 + 8) = v112;
                    call_at(i32(i32(v97) + 0x34), 0x2EA9E4, frame.sp, v97, 0x41FCC8 /* "dir" */);
                    v123 = i32(frame.sp + 8);
                    u64(v94 + 0xC) = u64(frame.sp);
                    i32(v94 + 0x14) = v123;
                    v90 = i * 0x18;
                    if (i >= i32(v67 + 0x60)) {
                        v36 = v87;
                        goto L2EAA20;
                    }
                }
            }
        }
        ++v36;
    }
}
DECOMP_PORT(002EA860, kDiffNoResult)

// RadiatorSmokeSpew
static void decomp_002EAA68(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v10 = call(f_002E8768, 0x2EAA88, b);
    int32_t v20 = i32(b * 0x68 + i32(self) + 0x64);
    if (frame.sp != v20) {
        f32(frame.sp) = f32(v20) * f32(v10) + f32(v20 + 4) * f32(v10 + 0xC) + f32(v20 + 8) * f32(v10 + 0x18);
        f32(frame.sp + 4) = f32(v20) * f32(v10 + 4) + f32(v20 + 4) * f32(v10 + 0x10) + f32(v20 + 8) * f32(v10 + 0x1C);
        f32(frame.sp + 8) = f32(v20) * f32(v10 + 8) + f32(v20 + 4) * f32(v10 + 0x14) + f32(v20 + 8) * f32(v10 + 0x20);
    } else {
        Num r24 = f32(frame.sp);
        Num r26 = f32(frame.sp + 4);
        Num r27 = f32(frame.sp + 8);
        Num r31 = f32(v10 + 4);
        Num r32 = f32(v10 + 0x1C);
        Num r33 = f32(v10 + 0x10);
        Num r37 = f32(v10 + 8);
        Num r38 = f32(v10 + 0x14);
        Num r39 = f32(v10 + 0x20);
        f32(frame.sp) = r24 * f32(v10) + r26 * f32(v10 + 0xC) + r27 * f32(v10 + 0x18);
        f32(frame.sp + 4) = r24 * r31 + r26 * r33 + r27 * r32;
        f32(frame.sp + 8) = r24 * r37 + r26 * r38 + r27 * r39;
    }
    int32_t v78 = i32(self + 4);
    f32(frame.sp) = f32(frame.sp) + f32(v10 + 0x24);
    int32_t v89 = i32(i32(v78) + 0x18);
    int32_t v91 = i16(0x406408);
    f32(frame.sp + 4) = f32(frame.sp + 4) + f32(v10 + 0x28);
    f32(frame.sp + 8) = f32(frame.sp + 8) + f32(v10 + 0x2C);
    Num r97 = f32(v20 + 0xC) * 0.7f;
    f32(frame.sp + 0x10) = r97;
    Num r99 = f32(v20 + 0x10) * 0.7f;
    f32(frame.sp + 0x14) = r99;
    Num r101 = f32(v20 + 0x14) * 0.7f;
    f32(frame.sp + 0x18) = r101;
    Num r107 = r97 * f32(v10) + r99 * f32(v10 + 0xC) + r101 * f32(v10 + 0x18);
    Num r113 = r97 * f32(v10 + 4) + r99 * f32(v10 + 0x10) + r101 * f32(v10 + 0x1C);
    Num r119 = r97 * f32(v10 + 8) + r99 * f32(v10 + 0x14) + r101 * f32(v10 + 0x20);
    f32(frame.sp + 0x10) = r107;
    f32(frame.sp + 0x18) = r119;
    f32(frame.sp + 0x14) = r113;
    f32(frame.sp + 0x10) = r107 + f32(v10 + 0x34);
    f32(frame.sp + 0x14) = r113 + f32(v10 + 0x38);
    f32(frame.sp + 0x18) = r119 + f32(v10 + 0x3C);
    return ret(call_at(v89, 0x2EAC98, v78, frame.sp, frame.sp + 0x10, v91, -1, v10 + 0x24, v20 + 0xC, v10 + 0x34, Num(1.0f)));
}
DECOMP_PORT(002EAA68, kDiffNoResult)

// WheelSmokeDestroy
static void decomp_002EACB0(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v25;
    int32_t v33;
    int32_t v41;
    int32_t v7 = i32(self + 0x810);
    if (v7 != 0) call_at(i32(i32(v7) + 8), 0x2EACE0, v7, 3);
    int32_t v17 = i32(self + 0x80C);
    if (v17 == 0) {
        v25 = i32(self + 0x808);
    } else {
        call_at(i32(i32(v17) + 8), 0x2EACFC, v17, 3);
        v25 = i32(self + 0x808);
    }
    if (v25 == 0) {
        v33 = i32(self + 0x800);
    } else {
        call_at(i32(i32(v25) + 8), 0x2EAD18, v25, 3);
        v33 = i32(self + 0x800);
    }
    if (v33 == 0) {
        v41 = i32(self + 0x804);
    } else {
        call_at(i32(i32(v33) + 8), 0x2EAD34, v33, 3);
        v41 = i32(self + 0x804);
    }
    int32_t v42 = b & 1;
    if (v41 != 0) {
        call_at(i32(i32(v41) + 8), 0x2EAD50, v41, 3);
        v42 = b & 1;
    }
    if (v42 == 0) return ret(v42);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(002EACB0, kDiffNoResult)

// WheelSmokeReset
static void decomp_002EAD80(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 0x800);
    call_at(i32(i32(v6) + 0xC), 0x2EADA4, v6);
    int32_t v13 = i32(self + 0x804);
    call_at(i32(i32(v13) + 0xC), 0x2EADB8, v13);
    int32_t v20 = i32(self + 0x808);
    call_at(i32(i32(v20) + 0xC), 0x2EADCC, v20);
    int32_t v27 = i32(self + 0x80C);
    call_at(i32(i32(v27) + 0xC), 0x2EADE0, v27);
    int32_t v34 = i32(self + 0x810);
    call_at(i32(i32(v34) + 0xC), 0x2EADF4, v34);
    return tail(frame, f_002EAFE8, self);
}
DECOMP_PORT(002EAD80, kDiffNoResult)

// WheelSmokeUpdate
static void decomp_002EAE08(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r9 = call_f(f_002114D0, 0x2EAE20);
    int32_t v10 = i32(self + 0x800);
    call_at(i32(i32(v10) + 0x14), 0x2EAE38, v10, r9);
    int32_t v19 = i32(self + 0x804);
    call_at(i32(i32(v19) + 0x14), 0x2EAE4C, v19, r9);
    int32_t v27 = i32(self + 0x808);
    call_at(i32(i32(v27) + 0x14), 0x2EAE60, v27, r9);
    int32_t v35 = i32(self + 0x80C);
    call_at(i32(i32(v35) + 0x14), 0x2EAE74, v35, r9);
    int32_t v43 = i32(self + 0x810);
    call_at(i32(i32(v43) + 0x14), 0x2EAE88, v43, r9);
    return tail(frame, f_002ED068, self);
}
DECOMP_PORT(002EAE08, kDiffNoResult)

// WheelSmokeDraw
static void decomp_002EAEA0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_00303160, 0x2EAEB8, i32(self + 0x800));
    call(f_00303160, 0x2EAEC0, i32(self + 0x804));
    call(f_00303160, 0x2EAEC8, i32(self + 0x808));
    call(f_00303160, 0x2EAED0, i32(self + 0x80C));
    return tail(frame, f_00303160, i32(self + 0x810));
}
DECOMP_PORT(002EAEA0, kDiffNoResult)

// WheelSmokeSpew
static void decomp_002EAEE8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v13 = call(f_002E8768, 0x2EAF10, b);
    int32_t v22 = v13 + c * 0x2C + 0x68;
    int32_t v23 = i32(v22 + 0x20);
    if ((v23 & 2) != 0) return tail(frame, f_002EB860, self, v13, v22);
    int32_t v37 = (uint32_t)c < (uint32_t)2;
    if ((v23 & 4) != 0) {
        int32_t v38 = v37 == 0;
        v37 = v13 + 0x40;
        if (v38 == 0) {
            Num r47 = f32(v13 + 0x40) * f32(v13) + f32(v37 + 4) * f32(v13 + 4) + f32(v37 + 8) * f32(v13 + 8);
            if (!(0.80999994f < r47 * r47)) return ret(v37);
        }
        return tail(frame, f_002EB9F8, self, v13, v22, self + (b * 4 + c) * 4);
    }
    return ret(v37);
}
DECOMP_PORT(002EAEE8, kDiffNoResult)

// WheelSmokeClearWheels
static void decomp_002EAFE8(void) {
    const int32_t self = arg(0);
    return tail(f_003A5FD0, self, 0, 0x800);
}
DECOMP_PORT(002EAFE8, kDiffNoResult)

// WheelSmokeMakeSmallSmoke
static void decomp_002EAFF8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2EB014, frame.sp);
    f32(frame.sp + 0x80) = 0.9f;
    f32(frame.sp + 4) = 1.0f;
    f32(frame.sp + 8) = 0.5f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x84) = 0.4f;
    i32(frame.sp) = 0x80;
    i32(frame.sp + 0x10) = 1;
    f32(frame.sp + 0x88) = 0.9f;
    i32(frame.sp + 0xC) = 1;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 0.6f;
    int32_t v34 = i32(0x3D9448);
    f32(frame.sp + 0x88) = 0.6f;
    f32(frame.sp + 0x84) = 0.6f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x30) = 0.35f;
    f32(frame.sp + 0x34) = 4.5f;
    f32(frame.sp + 0x38) = -0.05f;
    f32(frame.sp + 0x3C) = 2.0f;
    f32(frame.sp + 0x58) = 0.1f;
    f32(frame.sp + 0x5C) = 0.9f;
    f32(frame.sp + 0x50) = -0.8f;
    f32(frame.sp + 0x54) = 0.8f;
    f32(frame.sp + 0x48) = 2.5f;
    f32(frame.sp + 0x4C) = 0.5f;
    f32(frame.sp + 0x60) = -0.5f;
    f32(frame.sp + 0x64) = 1.0f;
    f32(frame.sp + 0x40) = 0.1f;
    f32(frame.sp + 0x44) = 1.0f;
    int32_t v60 = call(f_00303308, 0x2EB164, frame.sp, 0x41FCD0 /* "small tire smoke" */, v34);
    int32_t v63 = i32(v60);
    i32(self + 0x800) = v60;
    call_at(i32(v63 + 0x2C), 0x2EB17C, v60);
    return ret(call(f_00308560, 0x2EB188));
}
DECOMP_PORT(002EAFF8, kDiffNoResult)

// WheelSmokeMakeLargeSmoke
static void decomp_002EB1A0(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2EB1BC, frame.sp);
    f32(frame.sp + 4) = 4.0f;
    f32(frame.sp + 8) = 0.34f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x80) = 0.9f;
    f32(frame.sp + 0x84) = 0.4f;
    i32(frame.sp) = 0x40;
    i32(frame.sp + 0x10) = 1;
    f32(frame.sp + 0x88) = 0.9f;
    i32(frame.sp + 0xC) = 1;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 0.6f;
    int32_t v37 = i32(0x3D9448);
    f32(frame.sp + 0x88) = 0.6f;
    f32(frame.sp + 0x84) = 0.6f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x30) = 0.6f;
    f32(frame.sp + 0x34) = 1.75f;
    f32(frame.sp + 0x38) = -0.05f;
    f32(frame.sp + 0x40) = 0.15f;
    f32(frame.sp + 0x3C) = 2.0f;
    f32(frame.sp + 0x58) = 0.1f;
    f32(frame.sp + 0x5C) = 0.9f;
    f32(frame.sp + 0x50) = -0.87f;
    f32(frame.sp + 0x54) = 0.87f;
    f32(frame.sp + 0x48) = 7.0f;
    f32(frame.sp + 0x4C) = 0.65f;
    f32(frame.sp + 0x60) = -1.0f;
    f32(frame.sp + 0x64) = 1.0f;
    f32(frame.sp + 0x44) = 1.0f;
    int32_t v68 = call(f_00303308, 0x2EB32C, frame.sp, 0x41FCE8 /* "large tire smoke" */, v37);
    int32_t v71 = i32(v68);
    i32(self + 0x804) = v68;
    call_at(i32(v71 + 0x2C), 0x2EB344, v68);
    return ret(call(f_00308560, 0x2EB350));
}
DECOMP_PORT(002EB1A0, kDiffNoResult)

// WheelSmokeMakeSmallDust
static void decomp_002EB368(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    int32_t v7 = call(f_002ECC80, 0x2EB380);
    call(f_00331E48, 0x2EB394, 0x41FD00 /* "smoke: using %s for dust texture" */, v7);
    call(f_00303120, 0x2EB39C, frame.sp);
    f32(frame.sp + 4) = 0.4f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x80) = 1.0f;
    f32(frame.sp + 8) = 0.6f;
    f32(frame.sp + 0x84) = 0.25f;
    i32(frame.sp) = 0x100;
    i32(frame.sp + 0xC) = 1;
    i32(frame.sp + 0x10) = 9;
    f32(frame.sp + 0x88) = 1.0f;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 1.0f;
    f32(frame.sp + 0x88) = 1.0f;
    f32(frame.sp + 0x84) = 1.0f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x30) = 0.75f;
    f32(frame.sp + 0x34) = 3.25f;
    f32(frame.sp + 0x38) = -0.1f;
    f32(frame.sp + 0x40) = 0.1f;
    f32(frame.sp + 0x3C) = 4.0f;
    f32(frame.sp + 0x44) = 0.6f;
    f32(frame.sp + 0x50) = -1.0f;
    f32(frame.sp + 0x48) = 1.6f;
    f32(frame.sp + 0x4C) = 0.65f;
    f32(frame.sp + 0x60) = -0.75f;
    f32(frame.sp + 0x64) = 1.0f;
    i32(frame.sp + 0x58) = 0;
    f32(frame.sp + 0x5C) = 1.0f;
    f32(frame.sp + 0x54) = 1.0f;
    int32_t v68 = call(f_00303308, 0x2EB4E4, frame.sp, 0x41FD28 /* "small tire dust" */, v7);
    int32_t v71 = i32(v68);
    i32(self + 0x808) = v68;
    call_at(i32(v71 + 0x2C), 0x2EB4FC, v68);
    return ret(call(f_00308560, 0x2EB508));
}
DECOMP_PORT(002EB368, kDiffNoResult)

// WheelSmokeMakeLargeDust
static void decomp_002EB520(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2EB53C, frame.sp);
    f32(frame.sp + 8) = 0.33f;
    f32(frame.sp + 0x80) = 1.0f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 4) = 2.0f;
    f32(frame.sp + 0x84) = 0.7f;
    i32(frame.sp) = 0x80;
    i32(frame.sp + 0xC) = 1;
    i32(frame.sp + 0x10) = 9;
    f32(frame.sp + 0x88) = 1.0f;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 0.5f;
    f32(frame.sp + 0x88) = 0.5f;
    f32(frame.sp + 0x84) = 0.5f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x30) = 1.75f;
    f32(frame.sp + 0x34) = 4.25f;
    f32(frame.sp + 0x40) = 0.1f;
    f32(frame.sp + 0x3C) = 2.0f;
    f32(frame.sp + 0x44) = 0.6f;
    f32(frame.sp + 0x50) = -1.0f;
    f32(frame.sp + 0x54) = 1.0f;
    f32(frame.sp + 0x48) = 3.15f;
    f32(frame.sp + 0x4C) = 0.65f;
    f32(frame.sp + 0x60) = -0.2f;
    f32(frame.sp + 0x64) = 0.2f;
    f32(frame.sp + 0x38) = 0.1f;
    i32(frame.sp + 0x58) = 0;
    f32(frame.sp + 0x5C) = 1.0f;
    int32_t v57 = call(f_002ECC80, 0x2EB680);
    int32_t v63 = call(f_00303308, 0x2EB690, frame.sp, 0x41FD38 /* "large tire dust" */, v57);
    int32_t v66 = i32(v63);
    i32(self + 0x80C) = v63;
    call_at(i32(v66 + 0x2C), 0x2EB6A8, v63);
    return ret(call(f_00308560, 0x2EB6B4));
}
DECOMP_PORT(002EB520, kDiffNoResult)

// WheelSmokeMakeLongDust
static void decomp_002EB6C8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    call(f_00303120, 0x2EB6E4, frame.sp);
    f32(frame.sp + 4) = 5.0f;
    f32(frame.sp + 8) = 0.25f;
    f32(frame.sp + 0x80) = 1.0f;
    f32(frame.sp + 0x14) = 0.5f;
    f32(frame.sp + 0x84) = 0.7f;
    i32(frame.sp) = 0x40;
    i32(frame.sp + 0xC) = 1;
    i32(frame.sp + 0x10) = 9;
    f32(frame.sp + 0x88) = 1.0f;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x80) = 0.5f;
    f32(frame.sp + 0x88) = 0.5f;
    f32(frame.sp + 0x84) = 0.5f;
    u64(frame.sp + 0x24) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x2C) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x34) = 4.25f;
    f32(frame.sp + 0x38) = 0.03f;
    f32(frame.sp + 0x3C) = 2.0f;
    f32(frame.sp + 0x44) = 0.6f;
    f32(frame.sp + 0x50) = -1.0f;
    f32(frame.sp + 0x54) = 1.0f;
    f32(frame.sp + 0x48) = 4.0f;
    f32(frame.sp + 0x4C) = 1.5f;
    f32(frame.sp + 0x60) = -0.2f;
    f32(frame.sp + 0x64) = 0.2f;
    f32(frame.sp + 0x30) = 2.0f;
    f32(frame.sp + 0x5C) = 1.0f;
    int32_t v54 = call(f_002ECC80, 0x2EB814);
    int32_t v60 = call(f_00303308, 0x2EB824, frame.sp, 0x41FD48 /* "long tire dust" */, v54);
    int32_t v63 = i32(v60);
    i32(self + 0x810) = v60;
    call_at(i32(v63 + 0x2C), 0x2EB83C, v60);
    return ret(call(f_00308560, 0x2EB848));
}
DECOMP_PORT(002EB6C8, kDiffNoResult)

// WheelSmokeSpewTire
static void decomp_002EB860(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v67;
    Num r10;
    Num r11;
    Num r12;
    Num r13;
    Num r5 = f32(c);
    int32_t v7 = 1;
    if (!(r5 < 0.0f)) v7 = 0;
    if (frame.sp != c) {
        r12 = f32(c + 4);
        r13 = f32(c + 8);
        r10 = f32(b + 0xC);
        r11 = f32(b + 0x18);
    } else {
        r10 = f32(b + 0xC);
        r11 = f32(b + 0x18);
        r12 = f32(frame.sp + 4);
        r13 = f32(frame.sp + 8);
    }
    Num r23 = r5 * f32(b + 4) + r12 * f32(b + 0x10) + r13 * f32(b + 0x1C);
    Num r29 = r5 * f32(b + 8) + r12 * f32(b + 0x14) + r13 * f32(b + 0x20);
    f32(frame.sp) = r5 * f32(b) + r12 * r10 + r13 * r11;
    f32(frame.sp + 4) = r23;
    f32(frame.sp + 8) = r29;
    Num r33 = f32(c + 0x18);
    f32(frame.sp) = f32(frame.sp) + f32(b + 0x24);
    Num r40 = r33 * 0.02f;
    f32(frame.sp + 4) = f32(frame.sp + 4) + f32(b + 0x28);
    f32(frame.sp + 8) = f32(frame.sp + 8) + f32(b + 0x2C);
    f32(frame.sp + 4) = f32(frame.sp + 4) + 0.25f;
    int32_t v50 = i32(b + 0x3C);
    u64(frame.sp + 0x10) = u64(b + 0x34);
    i32(frame.sp + 0x18) = v50;
    if (v7 == 0) r40 = -r40;
    if (!(37.5f < f32(c + 0x1C))) {
        int32_t v71 = i32(self + 0x800);
        v67 = call_at(i32(i32(v71) + 0x18), 0x2EB9EC, v71, frame.sp, frame.sp + 0x10, i16(0x406408), -1, frame.sp + 0x10, r40);
    } else {
        int32_t v58 = i32(self + 0x804);
        v67 = call_at(i32(i32(v58) + 0x18), 0x2EB9C0, v58, frame.sp, frame.sp + 0x10, i16(0x406408), -1, frame.sp + 0x10, r40);
    }
    return ret(v67);
}
DECOMP_PORT(002EB860, kDiffNoResult)

// WheelSmokeSpewDust
static void decomp_002EB9F8(void) {
    Frame frame(0xB0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v137;
    int32_t v150;
    int32_t v19 = 1;
    Num r22 = f32(c + 0x28);
    Num r25 = f32(c + 0x18);
    if (!(f32(c) < 0.0f)) v19 = 0;
    int32_t v29 = i32(c + 8);
    u64(frame.sp) = u64(c);
    i32(frame.sp + 8) = v29;
    Num r32 = -0.1f;
    Num r33 = f32(frame.sp);
    if (v19 != 0) r32 = 0.1f;
    Num r36 = r33 + r32;
    Num r38 = -(r25 * (r22 * 0.35f));
    Num r43 = f32(b + 0x18);
    Num r45 = f32(frame.sp + 4) + 0.175f;
    Num r46 = f32(b);
    Num r47 = f32(b + 0xC);
    Num r49 = f32(frame.sp + 8);
    Num r51 = f32(b + 0x24);
    Num r61 = r36 * f32(b + 4) + r45 * f32(b + 0x10) + r49 * f32(b + 0x1C);
    Num r67 = r36 * f32(b + 8) + r45 * f32(b + 0x14) + r49 * f32(b + 0x20);
    f32(frame.sp + 4) = r61;
    f32(frame.sp + 8) = r67;
    f32(frame.sp) = r36 * r46 + r45 * r47 + r49 * r43 + r51;
    Num r72 = f32(b + 0x34);
    Num r73 = r25 * 0.15f;
    f32(frame.sp + 4) = r61 + f32(b + 0x28);
    Num r76 = f32(b + 0x2C);
    f32(frame.sp + 0x10) = r72 + r43 * r38;
    f32(frame.sp + 8) = r67 + r76;
    f32(frame.sp + 0x14) = f32(b + 0x38) + f32(b + 0x1C) * r38;
    f32(frame.sp + 0x18) = f32(b + 0x3C) + f32(b + 0x20) * r38;
    if (v19 == 0) r73 = -r73;
    Num r89 = -call_f(f_002114B0, 0x2EBB94);
    f32(frame.sp + 0x20) = f32(frame.sp) + f32(b + 0x34) * r89;
    f32(frame.sp + 0x24) = f32(frame.sp + 4) + f32(b + 0x38) * r89;
    f32(frame.sp + 0x28) = f32(frame.sp + 8) + f32(b + 0x3C) * r89;
    Num chance = call_f(f_0012F3C8, 0x2EBBF4, 0, Num(0.1f), Num(0.9f));
    Num r112 = f32(frame.sp);
    Num r113 = f32(frame.sp + 4);
    Num r114 = f32(frame.sp + 8);
    Num r115 = f32(frame.sp + 0x20);
    Num r116 = f32(frame.sp + 0x24);
    Num r117 = f32(frame.sp + 0x28);
    Num r130 = max(f32(d), 0.0f) + f32(c + 0x1C);
    f32(d) = r130;
    f32(frame.sp + 0x30) = r112 + (r115 - r112) * chance;
    f32(frame.sp + 0x34) = r113 + (r116 - r113) * chance;
    f32(frame.sp + 0x38) = r114 + (r117 - r114) * chance;
    u64(frame.sp) = u64(frame.sp + 0x30);
    i32(frame.sp + 8) = i32(frame.sp + 0x38);
    if (!(r130 < 10.0f)) {
        if (!(r130 < 30.0f)) {
            int32_t v154 = i32(self + 0x810);
            v150 = call_at(i32(i32(v154) + 0x18), 0x2EBCF8, v154, frame.sp, frame.sp + 0x10, i16(b + 0x30), -1, r73);
            return ret(v150);
        }
        v137 = i32(self + 0x80C);
    } else {
        v137 = i32(self + 0x808);
    }
    v150 = call_at(i32(i32(v137) + 0x18), 0x2EBCCC, v137, frame.sp, frame.sp + 0x10, i16(b + 0x30), -1, r73);
    return ret(v150);
}
DECOMP_PORT(002EB9F8, kDiffNoResult)

// AmbientDustDestroy
static void decomp_002EBD20(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_002ECCB8, 0x2EBD3C, self);
    int32_t v13 = call(f_002ECDF0, 0x2EBD44, self);
    if ((b & 1) == 0) return ret(v13);
    return tail(frame, f_0012DC30, self);
}
DECOMP_PORT(002EBD20, 0)

// AmbientDustUpdate
static void decomp_002EBD78(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = i32(i32(self + 8));
    Num r11 = call_f(f_002114D0, 0x2EBD98);
    call_at(i32(v8 + 0x14), 0x2EBDA8, i32(self + 8), r11);
    return tail(frame, f_002EC500, self);
}
DECOMP_PORT(002EBD78, 0)

// AmbientDustDraw
static void decomp_002EBDC0(void) {
    const int32_t self = arg(0);
    return tail(f_002EDAF8, self);
}
DECOMP_PORT(002EBDC0, 0)

// AmbientDustSectionStart
static void decomp_002EBDC8(void) {
    Frame frame(0x40);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    int32_t v4;
    Num r5;
    Num r6;
    int32_t v7;
    int32_t v9;
    Num r10;
    Num r11;
    Num r14;
    Num r15;
    Num r18;
    Num r21;
    uint64_t v26;
    if (d == 0) {
        r5 = f32(c);
    } else {
        v4 = i32(c + 0x38);
        r5 = f32(c);
        if (v4 != 0) {
            r6 = f32(c + 4);
            v7 = i32(v4);
            for (;;) {
                if (v7 != 0) {
                    v4 = i32(v4 + 4);
                } else {
                    if (i32(v4 + 8) == d) {
                        v9 = i32(v4 + 0xC);
                        goto L2EBE1C;
                    }
                    v4 = i32(v4 + 4);
                }
                if (v4 == 0) {
                    v9 = i32(c + 0x14);
                    goto L2EBE1C;
                }
                v7 = i32(v4);
            }
        }
    }
    r6 = f32(c + 4);
    v9 = i32(c + 0x14);
L2EBE1C:
    f32(frame.sp) = r5;
    f32(frame.sp + 4) = r6;
    r10 = f32(v9);
    f32(frame.sp + 0x10) = r10;
    r11 = f32(v9 + 4);
    r14 = r10 - r5;
    f32(frame.sp + 0x14) = r11;
    r15 = r11 - r6;
    r18 = -r14;
    f32(frame.sp + 0x20) = r14;
    f32(frame.sp + 0x24) = r15;
    r21 = rsqrt(1.0f, r15 * r15 + r18 * r18);
    f32(frame.sp + 0x34) = r18 * r21;
    f32(frame.sp + 0x30) = r15 * r21;
    u64(b) = u64(frame.sp);
    v26 = u64(frame.sp + 0x30);
    u64(b + 8) = v26;
    f32(b + 0x10) = -f32(c + 0x28) * 0.5f;
    f32(b + 0x14) = f32(c + 0x28) * 0.5f;
    return ret(v26);
}
DECOMP_PORT(002EBDC8, kDiffNoResult)

// AmbientDustSectionMake
static void decomp_002EBEB8(void) {
    Frame frame(0x160);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v30;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t v36;
    int32_t v38;
    int32_t v47;
    int32_t v53;
    int32_t v61;
    int32_t v63;
    int32_t i;
    Num r68;
    int32_t v71;
    int32_t v72;
    Num r73;
    Num r83;
    Num r103;
    int32_t v105;
    int32_t v113;
    int32_t v117;
    i32(frame.sp + 0x80) = b;
    i32(frame.sp + 0x84) = e;
    call(f_002EBDC8, 0x2EBF14, kKeep, frame.sp, c, d);
    if (d != 0) {
        v30 = i32(c + 0x38);
        if (v30 != 0) {
            v33 = frame.sp + 8;
            v34 = frame.sp + 0x28;
            v35 = frame.sp + 0x70;
            v36 = i32(v30);
            for (;;) {
                if (v36 != 0) {
                    v30 = i32(v30 + 4);
                } else {
                    if (i32(v30 + 8) == d) {
                        v38 = i32(v30 + 0xC);
                        goto L2EBF80;
                    }
                    v30 = i32(v30 + 4);
                }
                if (v30 == 0) {
                    v38 = i32(c + 0x14);
                    goto L2EBF80;
                }
                v36 = i32(v30);
            }
        }
    }
    v33 = frame.sp + 8;
    v34 = frame.sp + 0x28;
    v35 = frame.sp + 0x70;
    v38 = i32(c + 0x14);
L2EBF80:
    call(f_002EBDC8, 0x2EBF98, kKeep, frame.sp + 0x20, v38, d);
    v47 = 0;
    call(f_002117E8, 0x2EBFA8, i32(0x3D9440), i32(0x3D9444));
    v53 = 0;
    for (;;) {
        u64(frame.sp + 0x40) = u64(v53 == 0 ? frame.sp : frame.sp + 0x20);
        u64(frame.sp + 0x50) = u64(v53 == 0 ? v33 : v34);
        v61 = (v47 & 1) * 4;
        if (v53 == 0) {
            v63 = frame.sp + v61 + 0x10;
        } else {
            v63 = frame.sp + v61 + 0x30;
        }
        i = 0;
        r68 = f32(v63) * 0.5f;
        v71 = 0;
        i32(frame.sp + 0x60) = 0;
        v72 = v47 + 1;
        i32(frame.sp + 0x64) = 0;
        r73 = r68;
        i32(frame.sp + 0x68) = 0;
        call(f_002122D0, 0x2EC040, i32(frame.sp + 0x84), Num(f32(frame.sp + 0x40)), Num(f32(frame.sp + 0x44)));
        r83 = f32(frame.sp + 0x50);
        for (;;) {
            r68 *= 0.5f;
            i32(frame.sp + 0x74) = 0;
            f32(frame.sp + 0x70) = f32(frame.sp + 0x40) + r83 * r73;
            f32(frame.sp + 0x78) = f32(frame.sp + 0x44) + f32(frame.sp + 0x54) * r73;
            if (call(f_00212600, 0x2EC088, i32(frame.sp + 0x84), v35) == 0) {
                r73 -= r68;
            } else {
                v71 = 1;
                u64(frame.sp + 0x60) = u64(frame.sp + 0x70);
                i32(frame.sp + 0x68) = i32(frame.sp + 0x78);
                r73 += r68;
            }
            ++i;
            if (i < 0x32) {
                r103 = abs(r68);
            } else {
                call(f_00331DF0, 0x2EC0C8, 0x41FD80 /* "smoke: what an odd ILSeg..." */);
                r103 = abs(r68);
            }
            r83 = f32(frame.sp + 0x50);
            if (!(0.1f < r103)) {
                v105 = i32(frame.sp + 0x80);
                if (v71 == 0) {
                    call(f_00331DF0, 0x2EC0F0, 0x41FDA0 /* "smoke: failed to find a valid point on ideal line!" */, 0x420000 /* "Allocated:" */);
                    v105 = i32(frame.sp + 0x80);
                }
                v113 = v105 + v47 * 0xC;
                v47 = v72;
                v117 = i32(frame.sp + 0x68);
                u64(v113) = u64(frame.sp + 0x60);
                i32(v113 + 8) = v117;
                v53 = v47 & 2;
                if (v47 < 4) break;
                return ret(call(f_002117F0, 0x2EC130));
            }
        }
    }
}
DECOMP_PORT(002EBEB8, kDiffNoResult)

// AmbientDustSectionEnd
static void decomp_002EC178(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const int32_t d = arg(3);
    const int32_t e = arg(4);
    int32_t v16;
    int32_t v24;
    int32_t v10;
    int32_t v11;
    Num r12;
    Num r13;
    int32_t v14;
    if (d != 0) {
        v10 = i32(c + 0x38);
        v11 = b + 0x10;
        if (v10 != 0) {
            r12 = f32(c);
            r13 = f32(c + 4);
            v14 = i32(v10);
            for (;;) {
                if (v14 != 0) {
                    v10 = i32(v10 + 4);
                } else {
                    if (i32(v10 + 8) == d) {
                        v16 = i32(v10 + 0xC);
                        goto L2EC1E8;
                    }
                    v10 = i32(v10 + 4);
                }
                if (v10 == 0) {
                    v16 = i32(c + 0x14);
                    goto L2EC1E8;
                }
                v14 = i32(v10);
            }
        }
    }
    r12 = f32(c);
    v11 = b + 0x10;
    r13 = f32(c + 4);
    v16 = i32(c + 0x14);
L2EC1E8:
    f32(frame.sp) = r12;
    f32(frame.sp + 4) = r13;
    f32(frame.sp + 0x10) = f32(v16);
    f32(frame.sp + 0x14) = f32(v16 + 4);
    u64(b) = u64(frame.sp);
    u64(b + 8) = u64(frame.sp + 0x10);
    v24 = call(f_002EBEB8, 0x2EC228, self, v11, c, d, e);
    i32(b + 0x40) = 0;
    f32(b + 0x44) = min(f32(c + 0x18) * 0.01f, 0.1f) + 0.025f;
    return ret(v24);
}
DECOMP_PORT(002EC178, kDiffNoResult)

// AmbientDustReadLine
static void decomp_002EC280(void) {
    Frame frame(0xF0);
    const int32_t self = arg(0);
    int32_t v20;
    int32_t v24;
    int32_t v30;
    int32_t v31;
    int32_t v33;
    int32_t v34;
    int32_t v35;
    int32_t v36;
    int32_t v39;
    int32_t v40;
    int32_t v49;
    int32_t v53;
    int32_t v57;
    int32_t v59;
    int32_t v60;
    int32_t i;
    int32_t v70;
    int32_t v73;
    int32_t v79;
    int32_t v83;
    int32_t v84;
    int32_t v85;
    int32_t v86;
    int32_t v87;
    int32_t v97;
    int32_t v98;
    int32_t v103;
    call(f_0013B8B0, 0x2EC2B8, frame.sp);
    v20 = call(f_0013B610, 0x2EC2C4, frame.sp, 0x104);
    v24 = i32(frame.sp + 0x2C);
    if (v20 == 0) {
        call(f_00331DF0, 0x2EC2D8, 0x41FDF8 /* "smoke: couldn't create ideal line" */);
        v24 = i32(frame.sp + 0x2C);
    }
    v30 = 0;
    v31 = 0;
    v33 = i32(v24 + 0x20);
    v34 = v33;
    for (;;) {
        v35 = v31 + 1;
        v36 = u8(v34 + 0x34);
        for (;;) {
            v30 = v36 == v31 ? v30 + 1 : v30;
            if (v31 != 0) {
                v39 = i32(v34 + 0x38);
                if (v39 == 0) {
                    v34 = i32(v34 + 0x14);
                    goto L2EC340;
                }
                v40 = i32(v39);
                for (;;) {
                    if (v40 != 0) {
                        v39 = i32(v39 + 4);
                    } else {
                        if (i32(v39 + 8) == v31) {
                            v34 = i32(v39 + 0xC);
                            goto L2EC340;
                        }
                        v39 = i32(v39 + 4);
                    }
                    if (v39 == 0) break;
                    v40 = i32(v39);
                }
            }
            v34 = i32(v34 + 0x14);
L2EC340:
            if (v34 != v33) {
                v36 = u8(v34 + 0x34);
            } else {
                v31 = v35;
                v34 = v33;
                if (v31 < 3) break;
                i32(self + 4) = v30;
                v49 = call(f_0012E7D0, 0x2EC374, v30 * 0x48, 0x41FE20 /* "section tab" */);
                v53 = i32(self + 4);
                if (v53 != 0) {
                    v57 = v53 - 2;
                    v59 = 3;
                    for (;;) {
                        v59 -= 4;
                        if (v59 == -1) {
                            v60 = v57;
                            if (v60 == -1) break;
                            v57 = v60 - 1;
                            v59 = 3;
                        }
                    }
                }
                i32(self) = v49;
                i = 0;
                v70 = call(f_00337718, 0x2EC3FC);
                v73 = 0;
                call(f_00212778, 0x2EC40C, frame.sp + 0x40);
                v79 = i32(frame.sp + 0x2C);
                for (;;) {
                    v83 = i * 0x48;
                    v84 = v73 + 1;
                    v85 = i32(v79 + 0x20);
                    v86 = v85;
                    v87 = u8(v86 + 0x34);
                    for (;;) {
                        if (v87 == v73) {
                            call(f_002EC178, 0x2EC448, self, i32(self) + v83, v86, v73, frame.sp + 0x40);
                            v83 += 0x48;
                            ++i;
                        }
                        if (v73 == 0) {
                            v86 = i32(v86 + 0x14);
                        } else {
                            v97 = i32(v86 + 0x38);
                            if (v97 == 0) {
                                v86 = i32(v86 + 0x14);
                            } else {
                                v98 = i32(v97);
                                for (;;) {
                                    if (v98 != 0) {
                                        v97 = i32(v97 + 4);
                                    } else {
                                        if (i32(v97 + 8) == v73) {
                                            v86 = i32(v97 + 0xC);
                                            break;
                                        }
                                        v97 = i32(v97 + 4);
                                    }
                                    if (v97 == 0) {
                                        v86 = i32(v86 + 0x14);
                                        break;
                                    }
                                    v98 = i32(v97);
                                }
                            }
                        }
                        if (v86 == v85) {
                            v73 = v84;
                            v79 = i32(frame.sp + 0x2C);
                            if (v73 < 3) break;
                            v103 = call(f_00337718, 0x2EC4B0);
                            call(f_00331E48, 0x2EC4C0, 0x41FE30 /* "ELAPSED = %0.2f" */, v103 - v70);
                            return ret(call(f_00139318, 0x2EC4CC, frame.sp, 2));
                        }
                        v87 = u8(v86 + 0x34);
                    }
                }
            }
        }
    }
}
DECOMP_PORT(002EC280, kDiffNoResult)

// AmbientDustSpewNearCamera
static void decomp_002EC500(void) {
    Frame frame(0x100);
    const int32_t self = arg(0);
    Num r128;
    Num r129;
    Num r130;
    int32_t v12;
    int32_t v13;
    Num r141;
    Num r142;
    Num r143;
    Num r17;
    Num r22;
    Num r28;
    Num r31;
    Num r36;
    Num r37;
    Num r45;
    Num r49;
    Num r52;
    Num r57;
    Num r58;
    Num r62;
    Num r68;
    Num r73;
    uint64_t v92;
    int32_t v100;
    int32_t v101;
    int32_t v105;
    Num r108;
    Num r111;
    Num r112;
    Num r115;
    Num r116;
    Num r117;
    v12 = 0;
    v13 = call(f_00211200, 0x2EC530, 0);
    r17 = f32(self + 0x10);
    f32(frame.sp) = f32(v13);
    r22 = r17 + 3.1415927f;
    f32(frame.sp + 4) = f32(v13 + 8);
    f32(frame.sp + 0x10) = f32(v13 + 0x18);
    f32(frame.sp + 0x14) = f32(v13 + 0x20);
    u64(frame.sp + 0x20) = u64(frame.sp);
    r28 = f32(frame.sp + 0x20);
    r31 = call_f(f_0039BB28, 0x2EC588, r22);
    r36 = call_f(f_0039BD68, 0x2EC594, r22);
    r37 = f32(frame.sp + 0x24);
    r45 = -f32(self + 0x10);
    f32(frame.sp + 0x24) = r28 * r36 + r37 * r31;
    f32(frame.sp + 0x20) = f32(frame.sp + 0x20) * r31 - r37 * r36;
    u64(frame.sp + 0x30) = u64(frame.sp);
    r49 = f32(frame.sp + 0x30);
    r52 = call_f(f_0039BB28, 0x2EC5E0, r45);
    r57 = call_f(f_0039BD68, 0x2EC5EC, r45);
    r58 = f32(frame.sp + 0x34);
    r62 = f32(self + 0xC);
    f32(frame.sp + 0x34) = r49 * r57 + r58 * r52;
    f32(frame.sp + 0x30) = f32(frame.sp + 0x30) * r52 - r58 * r57;
    u64(frame.sp + 0x40) = u64(frame.sp + 0x10);
    r68 = f32(v13 + 0x24);
    f32(frame.sp + 0x50) = r68;
    r73 = f32(v13 + 0x2C);
    f32(frame.sp + 0x54) = r73;
    f32(frame.sp + 0x60) = r68 + f32(frame.sp + 0x40) * r62;
    f32(frame.sp + 0x64) = r73 + f32(frame.sp + 0x44) * r62;
    u64(frame.sp + 0x70) = u64(frame.sp + 0x20);
    f32(frame.sp + 0x78) = -(f32(frame.sp + 0x50) * f32(frame.sp + 0x20) + f32(frame.sp + 0x54) * f32(frame.sp + 0x24));
    u64(frame.sp + 0x80) = u64(frame.sp + 0x30);
    f32(frame.sp + 0x88) = -(f32(frame.sp + 0x50) * f32(frame.sp + 0x30) + f32(frame.sp + 0x54) * f32(frame.sp + 0x34));
    v92 = u64(frame.sp + 0x40);
    u64(frame.sp + 0x90) = v92;
    f32(frame.sp + 0x98) = -(f32(frame.sp + 0x60) * f32(frame.sp + 0x40) + f32(frame.sp + 0x64) * f32(frame.sp + 0x44));
    v100 = i32(self + 4);
    v101 = 0;
    if (v100 > 0) {
        for (;;) {
            v105 = i32(self) + v101;
            r108 = f32(v105 + 0x40) + f32(v105 + 0x44);
            f32(v105 + 0x40) = r108;
            if (1.0f < r108) {
                r111 = f32(v105);
                r112 = f32(v105 + 4);
                f32(v105 + 0x40) = r108 - 1.0f;
                r115 = f32(frame.sp + 0x80);
                r116 = f32(frame.sp + 0x84);
                r117 = f32(frame.sp + 0x88);
                if (r111 * r115 + r112 * r116 + r117 < 0.0f) {
                    r128 = f32(frame.sp + 0x70);
                } else {
                    r128 = f32(frame.sp + 0x70);
                    if (!(f32(v105 + 8) * r115 + f32(v105 + 0xC) * r116 + r117 < 0.0f)) goto L2EC824;
                }
                r129 = f32(frame.sp + 0x74);
                r130 = f32(frame.sp + 0x78);
                if (r111 * r128 + r112 * r129 + r130 < 0.0f) {
                    r141 = f32(frame.sp + 0x90);
                } else {
                    r141 = f32(frame.sp + 0x90);
                    if (!(f32(v105 + 8) * r128 + f32(v105 + 0xC) * r129 + r130 < 0.0f)) goto L2EC824;
                }
                r142 = f32(frame.sp + 0x94);
                r143 = f32(frame.sp + 0x98);
                if (!(r111 * r141 + r112 * r142 + r143 < 0.0f) && !(f32(v105 + 8) * r141 + f32(v105 + 0xC) * r142 + r143 < 0.0f)) {
                    ++v12;
                    goto L2EC828;
                }
                call(f_002ECA08, 0x2EC820, self, v105 + 0x10);
                v100 = i32(self + 4);
            }
L2EC824:
            ++v12;
L2EC828:
            v92 = v12 < v100;
            v101 += 0x48;
            if (v92 == 0) break;
        }
    }
    return ret(v92);
}
DECOMP_PORT(002EC500, 0)

// AmbientDustDrawSections
static void decomp_002EC858(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    int32_t v34;
    int32_t i;
    int32_t v37;
    int32_t v41;
    int32_t v44;
    int32_t v45;
    Num r47;
    int32_t v49;
    Num r50;
    int32_t v51;
    int32_t v63;
    Num r65;
    int32_t v66;
    Num r69;
    call(f_0034F760, 0x2EC880);
    call(f_0034DFE0, 0x2EC888, 8);
    call(f_0034DFE0, 0x2EC890, 4);
    call(f_0034F8D0, 0x2EC898, -1);
    if (call(f_0035DF10, 0x2EC8A4, i32(self + 4) * 4) != 0) {
        i32(frame.sp + 0x10) = (int32_t)0x80000000u;
        i32(frame.sp + 0x14) = (int32_t)0x80FFFFFFu;
        v34 = i32(self + 4);
        u64(frame.sp) = u64(frame.sp + 0x10);
        i = 0;
        if (v34 > 0) {
            v37 = 0;
            for (;;) {
                v41 = 0;
                v44 = i32(frame.sp + (i & 1) * 4);
                v45 = v37 + i32(self) + 0x10;
                r47 = 0.0f;
                v49 = 0;
                for (;;) {
                    r50 = 0.0f;
                    v51 = v41 < 2;
                    if (v49 != 0) r50 = 1.0f;
                    if (call(f_00361708, 0x2EC944, v44, v51 ^ 1, Num(f32(v45)), Num(f32(v45 + 4)), Num(f32(v45 + 8)), r47, r50) != 0) goto L2EC9CC;
                    v63 = v41 + 1;
                    r65 = 0.0f;
                    v66 = v45 + 0xC;
                    if ((v63 & 1) != 0) r65 = 1.0f;
                    r69 = 0.0f;
                    if ((v63 & 2) != 0) r69 = 1.0f;
                    if (call(f_00361708, 0x2EC998, v44, v63 >= 2, Num(f32(v45 + 0xC)), Num(f32(v66 + 4)), Num(f32(v66 + 8)), r65, r69) != 0) goto L2EC9CC;
                    v41 += 2;
                    v45 += 0x18;
                    if (v41 >= 4) {
                        ++i;
                        v37 += 0x48;
                        if (i < i32(self + 4)) break;
                        goto L2EC9CC;
                    }
                    r47 = 0.0f;
                    v49 = v41 & 2;
                    if ((v41 & 1) != 0) r47 = 1.0f;
                }
            }
        }
L2EC9CC:
        call(f_00361BC8, 0x2EC9D4);
    }
    call(f_0034F888, 0x2EC9DC);
    return ret(call(f_0034F710, 0x2EC9E4));
}
DECOMP_PORT(002EC858, 0)

// AmbientDustSpewInSection
static void decomp_002ECA08(void) {
    Frame frame(0x90);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r19 = call_f(f_002E8648, 0x2ECA44, Num(0.0f), Num(1.0f));
    Num r25 = call_f(f_002E8648, 0x2ECA54, Num(0.0f), Num(1.0f));
    Num r27 = f32(b);
    Num r28 = f32(b + 4);
    Num r30 = f32(b + 8);
    Num r33 = 1.0f - r19;
    int32_t v39 = i32(self + 8);
    Num r41 = f32(b + 0x18);
    Num r45 = f32(b + 0x24);
    Num r47 = f32(self + 0x14);
    Num r48 = r30 + (f32(b + 0x14) - r30) * r19;
    int32_t v49 = i32(i32(v39) + 0x18);
    Num r50 = r28 + (f32(b + 0x10) - r28) * r19;
    Num r52 = r27 + (f32(b + 0xC) - r27) * r19;
    int32_t v53 = i16(0x406408);
    f32(frame.sp + 8) = r48;
    f32(frame.sp + 4) = r50;
    f32(frame.sp) = r52;
    Num r59 = f32(b + 0x1C);
    Num r61 = f32(b + 0x28);
    Num r62 = f32(b + 0x20);
    Num r63 = r41 + (r45 - r41) * r33;
    Num r65 = f32(b + 0x2C);
    f32(frame.sp + 0x38) = 0.0f;
    f32(frame.sp + 0x10) = r63;
    f32(frame.sp + 0x30) = 0.0f;
    f32(frame.sp + 0x34) = 0.0f;
    Num r70 = r59 + (r61 - r59) * r33;
    Num r72 = r62 + (r65 - r62) * r33;
    f32(frame.sp + 0x14) = r70;
    f32(frame.sp + 0x18) = r72;
    f32(frame.sp + 0x20) = r52 + (r63 - r52) * r25;
    f32(frame.sp + 0x28) = r48 + (r72 - r48) * r25;
    f32(frame.sp + 0x24) = r50 + (r70 - r50) * r25 + r47;
    return ret(call_at(v49, 0x2ECB64, v39, frame.sp + 0x20, frame.sp + 0x30, v53, -1, b + 0x18, b + 0x24, v49, Num(1.0f)));
}
DECOMP_PORT(002ECA08, kDiffNoResult)

// SmokeStaticInit
static void decomp_002ECB88(void) {
    Frame frame(0x10);
    call(f_00119290, 0x2ECB9C, 0x4AE538);
    f32(0x4AE528) = 0.0f;
    f32(0x4AE520) = 0.0f;
    f32(0x4AE530) = 0.0f;
    f32(0x4AE518) = 0.0f;
    f32(0x4AE52C) = 0.0f;
    f32(0x4AE51C) = 0.0f;
    return ret_f(0.0f, 0x4B0000);
}
DECOMP_PORT(002ECB88, kDiffFloatRet)

// AnyViewFollowsCar
static void decomp_002ECBD8(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v13;
    int32_t i = 0;
    for (;;) {
        v13 = i < call(f_00211378, 0x2ECC58);
        int32_t v14 = i;
        if (v13 == 0) return ret(v13);
        int32_t v20 = call(f_002112B8, 0x2ECC00, v14);
        if ((uint32_t)(v20 - 1) < (uint32_t)3 || ((uint32_t)(v20 - 0xA) < (uint32_t)4 && call(f_001D4F48, 0x2ECC24) != 0)) i32(call(f_002112E8, 0x2ECC40, i) * 4 + self) = 0;
        ++i;
    }
}
DECOMP_PORT(002ECBD8, kDiffNoResult)

// DustTextureName
static void decomp_002ECC80(void) {
    Frame frame(0x20);
    int32_t v6 = call(f_001326F8, 0x2ECC98, i32(0x3D9450));
    int32_t v10 = i32(0x3D9450);
    if (v6 == 0) v10 = i32(0x3D944C);
    return ret(v10);
}
DECOMP_PORT(002ECC80, 0)

// AmbientDustFreeSystem
static void decomp_002ECCB8(void) {
    Frame frame(0x20);
    int32_t v11 = result();
    const int32_t self = arg(0);
    int32_t v6 = i32(self + 8);
    if (v6 == 0) {
        i32(self + 8) = 0;
    } else {
        v11 = call_at(i32(i32(v6) + 8), 0x2ECCE4, v6, 3);
        i32(self + 8) = 0;
    }
    return ret(v11);
}
DECOMP_PORT(002ECCB8, kDiffNoResult)

// AmbientDustMakeSystem
static void decomp_002ECCF8(void) {
    Frame frame(0xC0);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_00303120, 0x2ECD18, frame.sp);
    i32(frame.sp + 0x10) = 0xA;
    i32(frame.sp) = 0x80;
    i32(frame.sp + 0xC) = 1;
    f32(frame.sp + 4) = 1.75f;
    f32(frame.sp + 8) = 1.0f;
    f32(frame.sp + 0x80) = 0.5f;
    i32(frame.sp + 0x84) = 0;
    f32(frame.sp + 0x88) = 0.5f;
    u64(frame.sp + 0x18) = u64(frame.sp + 0x80);
    i32(frame.sp + 0x20) = i32(frame.sp + 0x88);
    f32(frame.sp + 0x40) = 0.05f;
    f32(frame.sp + 0x44) = 0.35f;
    f32(frame.sp + 0x48) = 0.5f;
    f32(frame.sp + 0x4C) = 1.75f;
    f32(frame.sp + 0x5C) = 1.0f;
    f32(frame.sp + 0x50) = -1.2f;
    f32(frame.sp + 0x54) = 0.3f;
    f32(frame.sp + 0x3C) = 1.0f;
    int32_t v40 = call(f_00303308, 0x2ECDD8, frame.sp, 0x41FE40 /* "ambient dust" */, b);
    i32(self + 8) = v40;
    return ret(v40);
}
DECOMP_PORT(002ECCF8, kDiffNoResult)

// AmbientDustFreeSections
static void decomp_002ECDF0(void) {
    Frame frame(0x20);
    int32_t v7 = result();
    const int32_t self = arg(0);
    int32_t v6 = i32(self);
    if (v6 == 0) {
        i32(self) = 0;
    } else {
        v7 = call(f_0012DC38, 0x2ECE14, v6);
        i32(self) = 0;
    }
    return ret(v7);
}
DECOMP_PORT(002ECDF0, 0)

// AmbientDustDrawEdge
static void decomp_002ECE28(void) {
    Frame frame(0x40);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    int32_t v27;
    int32_t v7 = 0;
    int32_t v10 = b;
    Num r12 = 0.0f;
    int32_t v14 = 0;
    for (;;) {
        Num r15 = 0.0f;
        int32_t v16 = v7 < 2;
        if (v14 != 0) r15 = 1.0f;
        v27 = 0;
        if (call(f_00361708, 0x2ECE8C, c, v16 ^ 1, Num(f32(v10)), Num(f32(v10 + 4)), Num(f32(v10 + 8)), r12, r15) == 0) {
            int32_t v28 = v7 + 1;
            Num r30 = 0.0f;
            int32_t v31 = v10 + 0xC;
            if ((v28 & 1) != 0) r30 = 1.0f;
            Num r34 = 0.0f;
            if ((v28 & 2) != 0) r34 = 1.0f;
            v27 = 0;
            if (call(f_00361708, 0x2ECEE0, c, v28 >= 2, Num(f32(v10 + 0xC)), Num(f32(v31 + 4)), Num(f32(v31 + 8)), r30, r34) == 0) {
                v7 += 2;
                v10 += 0x18;
                if (v7 < 4) {
                    r12 = 0.0f;
                    v14 = v7 & 2;
                    if ((v7 & 1) == 0) continue;
                    r12 = 1.0f;
                    continue;
                }
                v27 = 1;
            }
        }
        return ret(v27);
    }
}
DECOMP_PORT(002ECE28, 0)

// SegmentCountOfKind
static void decomp_002ECF18(void) {
    const int32_t b = arg(1);
    int32_t v2;
    int32_t v3;
    int32_t v4;
    int32_t v5;
    int32_t v6;
    int32_t v7;
    int32_t v10;
    int32_t v11;
    v2 = 0;
    v3 = 0;
    v4 = i32(i32(b + 0x2C) + 0x20);
    v5 = v4;
    for (;;) {
        v6 = v3 + 1;
        v7 = u8(v5 + 0x34);
        for (;;) {
            v2 = v7 == v3 ? v2 + 1 : v2;
            if (v3 != 0) {
                v10 = i32(v5 + 0x38);
                if (v10 == 0) {
                    v5 = i32(v5 + 0x14);
                    goto L2ECF80;
                }
                v11 = i32(v10);
                for (;;) {
                    if (v11 != 0) {
                        v10 = i32(v10 + 4);
                    } else {
                        if (i32(v10 + 8) == v3) {
                            v5 = i32(v10 + 0xC);
                            goto L2ECF80;
                        }
                        v10 = i32(v10 + 4);
                    }
                    if (v10 == 0) break;
                    v11 = i32(v10);
                }
            }
            v5 = i32(v5 + 0x14);
L2ECF80:
            if (v5 == v4) {
                v3 = v6;
                v5 = v4;
                if (v3 < 3) break;
                return ret(v2);
            }
            v7 = u8(v5 + 0x34);
        }
    }
}
DECOMP_PORT(002ECF18, 0)

// AmbientDustReset
static void decomp_002ECFA0(void) {
    Frame frame(0x10);
    const int32_t self = arg(0);
    int32_t v4 = i32(self + 8);
    return ret(call_at(i32(i32(v4) + 0xC), 0x2ECFBC, v4));
}
DECOMP_PORT(002ECFA0, 0)

// AmbientDustInit
static void decomp_002ECFC8(void) {
    Frame frame(0x70);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    call(f_0013B8B0, 0x2ECFE8, frame.sp);
    if (call(f_0013B610, 0x2ECFF4, frame.sp, 0x104) == 0) call(f_00331DF0, 0x2ED004, 0x41FD58 /* "smoke: couldn't create wear line" */);
    call(f_002EC280, 0x2ED00C, self);
    call(f_002ECCF8, 0x2ED018, self, b);
    f32(self + 0xC) = 100.0f;
    f32(self + 0x10) = 0.7853982f;
    f32(self + 0x14) = 0.5f;
    call(f_00139318, 0x2ED04C, frame.sp, 2);
    return ret(self);
}
DECOMP_PORT(002ECFC8, 0)

// WheelSmokeHalve
static void decomp_002ED068(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v15;
    int32_t i = 0;
    int32_t v9 = self;
    for (;;) {
        v15 = i < call(f_002E87B0, 0x2ED0A8) * 4;
        ++i;
        if (v15 == 0) return ret(v15);
        f32(v9) = f32(v9) * 0.5f;
        v9 += 4;
    }
}
DECOMP_PORT(002ED068, kDiffNoResult)

// WheelSmokeInit
static void decomp_002ED0D0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002EAFF8, 0x2ED0E4, self);
    call(f_002EB1A0, 0x2ED0EC, self);
    call(f_002EB368, 0x2ED0F4, self);
    call(f_002EB520, 0x2ED0FC, self);
    call(f_002EB6C8, 0x2ED104, self);
    call(f_002EAFE8, 0x2ED10C, self);
    return ret(self);
}
DECOMP_PORT(002ED0D0, 0)

// RadiatorSmokeUpdate
static void decomp_002ED120(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v8 = i32(i32(self + 4));
    Num r11 = call_f(f_002114D0, 0x2ED140);
    return ret(call_at(i32(v8 + 0x14), 0x2ED150, i32(self + 4), r11));
}
DECOMP_PORT(002ED120, kDiffNoResult)

// RadiatorSmokeReset
static void decomp_002ED168(void) {
    Frame frame(0x40);
    const int32_t self = arg(0);
    int32_t v20;
    int32_t i = 0;
    int32_t v9 = i32(self + 4);
    int32_t v13 = 0;
    call_at(i32(i32(v9) + 0xC), 0x2ED198, v9);
    for (;;) {
        v20 = i < call(f_002E87B0, 0x2ED1B8);
        ++i;
        if (v20 == 0) return ret(v20);
        i32(v13 + i32(self) + 0x64) = 0;
        v13 += 0x68;
    }
}
DECOMP_PORT(002ED168, kDiffNoResult)

// RadiatorSmokeInit
static void decomp_002ED1E0(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002EA6B0, 0x2ED1F4, self);
    call(f_002EA860, 0x2ED1FC, self);
    call(f_002ED168, 0x2ED204, self);
    return ret(self);
}
DECOMP_PORT(002ED1E0, 0)

// SmokeOnCarHit
static void decomp_002ED218(void) {
    Frame frame(0x80);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    int32_t v26;
    if (i32(b + 0x18) == 0x6F) {
        Num r31 = f32(b + 0xC);
        Num r32 = f32(b + 0x10);
        Num r34 = f32(b + 0x14);
        int32_t i = 0;
        v26 = call(f_002E8718, 0x2ED2AC, 5);
        f32(frame.sp) = -f32(b + 0xC);
        int32_t v51 = to_int(sqrt(r31 * r31 + r32 * r32 + r34 * r34) * 0.5f) + v26;
        f32(frame.sp + 4) = -f32(b + 0x10);
        f32(frame.sp + 8) = -f32(b + 0x14);
        if (v51 > 0) {
            int32_t v55 = i32(self + 0xC);
            for (;;) {
                ++i;
                call_at(i32(i32(v55) + 0x18), 0x2ED324, v55, b, frame.sp, i16(0x406408), -1, Num(1.0f));
                v26 = i < v51;
                if (v26 == 0) break;
                v55 = i32(self + 0xC);
            }
        }
    } else {
        int32_t v15 = i32(self + 8);
        v26 = call_at(i32(i32(v15) + 0x18), 0x2ED278, v15, b, b + 0xC, i16(0x406408), -1, Num(1.0f));
    }
    return ret(v26);
}
DECOMP_PORT(002ED218, 0)

// MiscSmokeUpdate
static void decomp_002ED358(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r9 = call_f(f_002114D0, 0x2ED370);
    int32_t v10 = i32(self);
    call_at(i32(i32(v10) + 0x14), 0x2ED388, v10, r9);
    int32_t v19 = i32(self + 4);
    call_at(i32(i32(v19) + 0x14), 0x2ED39C, v19, r9);
    int32_t v27 = i32(self + 8);
    call_at(i32(i32(v27) + 0x14), 0x2ED3B0, v27, r9);
    int32_t v35 = i32(self + 0xC);
    return ret(call_at(i32(i32(v35) + 0x14), 0x2ED3C4, v35, r9));
}
DECOMP_PORT(002ED358, kDiffNoResult)

// MiscSmokeReset
static void decomp_002ED3D8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    int32_t v6 = i32(self);
    call_at(i32(i32(v6) + 0xC), 0x2ED3FC, v6);
    int32_t v13 = i32(self + 4);
    call_at(i32(i32(v13) + 0xC), 0x2ED410, v13);
    int32_t v20 = i32(self + 8);
    call_at(i32(i32(v20) + 0xC), 0x2ED424, v20);
    int32_t v27 = i32(self + 0xC);
    return ret(call_at(i32(i32(v27) + 0xC), 0x2ED438, v27));
}
DECOMP_PORT(002ED3D8, kDiffNoResult)

// MiscSmokeInit
static void decomp_002ED448(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002E9DC0, 0x2ED45C, self);
    call(f_002E9F70, 0x2ED464, self);
    call(f_002EA118, 0x2ED46C, self);
    call(f_002EA2A8, 0x2ED474, self);
    return ret(self);
}
DECOMP_PORT(002ED448, 0)

// SmokeOnExhaust
static void decomp_002ED488(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    int32_t v9 = i32(self);
    int32_t v10 = i32(self + 8);
    Num r11 = f32(self + 4);
    int32_t v12 = i32(0x3D945C);
    int32_t v14 = call(f_002E7D78, 0x2ED4BC, v9);
    int32_t v17 = i32(v14 + 0x24);
    int32_t v22 = v12 + v9 * 0x14;
    if (v17 > 0) {
        f32(v22 + 0xC) = r11;
        if (v10 >= 0) {
            i32(v22 + 0x10) = modulo(v10, v17);
        } else {
            i32(v22 + 0x10) = call(f_002E8718, 0x2ED4E0, v17);
        }
    }
    return ret(0xC);
}
DECOMP_PORT(002ED488, 0)

// ExhaustSmokeClearCars
static void decomp_002ED518(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    int32_t v17;
    call(f_003A5FD0, 0x2ED538, self, 0, 0xA00);
    int32_t i = 0;
    for (;;) {
        v17 = i < call(f_002E87B0, 0x2ED570);
        int32_t v18 = i;
        if (v17 == 0) return ret(v17);
        int32_t v23 = call(f_002E7D78, 0x2ED550, v18);
        int32_t v30 = i * 0x14;
        ++i;
        i32(v30 + self + 8) = i32(v23 + 0x24);
    }
}
DECOMP_PORT(002ED518, kDiffNoResult)

// ExhaustSmokeStartPuff
static void decomp_002ED590(void) {
    Frame frame(0x50);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    const int32_t c = arg(2);
    const Num x0 = arg_f(0);
    int32_t v16 = call(f_002E7D78, 0x2ED5C0, b);
    int32_t v19 = i32(v16 + 0x24);
    int32_t v20 = 0x14;
    int32_t v24 = self + b * 0x14;
    if (v19 > 0) {
        f32(v24 + 0xC) = x0;
        if (c >= 0) {
            v20 = modulo(c, v19);
            i32(v24 + 0x10) = v20;
        } else {
            v20 = call(f_002E8718, 0x2ED5E4, v19);
            i32(v24 + 0x10) = v20;
        }
    }
    return ret(v20);
}
DECOMP_PORT(002ED590, 0)

// ExhaustSmokeStepPuff
static void decomp_002ED618(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    const int32_t b = arg(1);
    Num r36;
    int32_t v12 = self + b * 0x14;
    int32_t v14 = v12;
    if (i32(v12 + 8) > 0) {
        Num r18 = f32(v14 + 0xC);
        Num r20 = f32(v14);
        if (!(0.05f < r18)) {
            if (1.0f <= r20) {
                int32_t v40 = i32(v14 + 4);
                i32(v14 + 4) = v40 + 1;
                if ((uint32_t)(v40 + 1) >= (uint32_t)8) i32(v14 + 4) = 0;
                v12 = call(f_002E99E0, 0x2ED728, kKeep, i32(self + 0xA00), b, modulo(i32(i32(v14 + 4) * 4 + 0x41FE50), i32(v14 + 8)));
                Num r57 = f32(v14) - 1.0f;
                f32(v14) = r57;
                r20 = r57;
            }
            r36 = r20 + 0.5f;
        } else {
            if (1.0f <= r20) {
                v12 = call(f_002E99E0, 0x2ED68C, kKeep, i32(self + 0xA04), b, i32(v14 + 0x10));
                r18 = f32(v14 + 0xC);
                Num r29 = f32(v14) - 1.0f;
                f32(v14) = r29;
                r20 = r29;
            }
            r36 = r20 + r18 * 0.25f;
            f32(v14 + 0xC) = r18 * 0.75f;
        }
        f32(v14) = r36;
    }
    return ret(v12);
}
DECOMP_PORT(002ED618, kDiffNoResult)

// ExhaustSmokeUpdate
static void decomp_002ED760(void) {
    Frame frame(0x30);
    const int32_t self = arg(0);
    Num r9 = call_f(f_002114D0, 0x2ED778);
    int32_t v10 = i32(self + 0xA00);
    call_at(i32(i32(v10) + 0x14), 0x2ED790, v10, r9);
    int32_t v19 = i32(self + 0xA04);
    return ret(call_at(i32(i32(v19) + 0x14), 0x2ED7A4, v19, r9));
}
DECOMP_PORT(002ED760, kDiffNoResult)

// ExhaustSmokeReset
static void decomp_002ED7B8(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002ED518, 0x2ED7CC, self);
    int32_t v9 = i32(self + 0xA00);
    call_at(i32(i32(v9) + 0xC), 0x2ED7E0, v9);
    int32_t v16 = i32(self + 0xA04);
    return ret(call_at(i32(i32(v16) + 0xC), 0x2ED7F4, v16));
}
DECOMP_PORT(002ED7B8, kDiffNoResult)

// ExhaustSmokeInit
static void decomp_002ED808(void) {
    Frame frame(0x20);
    const int32_t self = arg(0);
    call(f_002E9708, 0x2ED81C, self);
    call(f_002E9888, 0x2ED824, self);
    call(f_002ED7B8, 0x2ED82C, self);
    return ret(self);
}
DECOMP_PORT(002ED808, 0)
