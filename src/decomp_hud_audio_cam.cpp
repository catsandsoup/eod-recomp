// decomp_hud_audio_cam.cpp - Bit-exact C++ decompilation of Task T9 functions from SLUS_209.10:
//   1. 0x00119888 HudDrawLeftRaceRows   (left viewport race HUD rows & header cap)
//   2. 0x00119F40 HudDrawRightSpeedRows (right viewport speed/status HUD rows & header cap)
//   3. 0x00270C10 MenuRun               (modal UI/dialog runner & heap-overlap check)
//   4. 0x001C31A0 CameraDirectorUpdate  (camera director frame update & output copy)
//   5. 0x0023C400 CarAudioLoadVal       (engine sound .val loader & envelope builder)
//   6. 0x0023C8D0 CarAudioMixFrame      (per-frame smoothstep RPM/throttle engine mixer)
//   7. 0x00186DC8 CarBuildTransmission  (gear-ratio loader & torque-crossover shift table)
//
// Preserves exact PS2 EE float semantics (fadd_ps2/fsub_ps2/fmul_ps2/fdiv_ps2/fmin_ps2/fmax_ps2),
// guest stack frames, return addresses ($ra), and $v0 exit residues so EOD_DIFF verifies 0 mismatches.
#include "decomp_hud_audio_cam.h"

#include "core/diff_harness.h"
#include "ee.h"
#ifndef DECOMP_PARITY_TEST
#include "online_career_eve.h"
#endif

#include <cstdint>
#include <cstring>

extern "C" {
// ---- Recompiled originals (config/hle.txt `wrap` entries) ----
void f_00119888_orig(void);
void f_00119F40_orig(void);
void port_00270C10(void);
void f_001C31A0_orig(void);
void f_0023C400_orig(void);
void f_0023C8D0_orig(void);
void f_00186DC8_orig(void);

// ---- Guest callees (public symbols so existing hooks/traces/diffs apply) ----
// HUD helpers (0x00119888, 0x00119F40)
void f_001194C0(void);  // HudDrawBarRow
void f_00119620(void);  // HudDrawRightBarRow
void f_00119780(void);  // HudResolveTextColor
void f_001197E0(void);  // HudResolveBarColor
void f_0011B960(void);  // HudDrawFormattedText
void f_0011C278(void);  // HudDrawSolidRect
void f_0011C730(void);  // HudDrawIconSprite
void f_0011D750(void);  // HudFormatOrdinalSuffix
void f_0011DA90(void);  // HudGetTopOffset
void f_0011DBB0(void);  // HudGetDefaultRightY
void f_0011DBC0(void);  // HudGetDefaultLeftY
void f_0011DBE0(void);  // HudGetDefaultEdgeX
void f_0011DC30(void);  // HudGetRightEdge
void f_0011DC50(void);  // HudGetLeftEdge
void f_0011DC70(void);  // HudGetViewportRightY
void f_0011DC90(void);  // HudGetViewportLeftY
void f_0011E8C0(void);  // HudMeasureTextWidth
void f_002114D0(void);  // GetRaceBlinkClock
void f_0029B2D0(void);  // FontMeasureText
void f_0029CA40(void);  // SpriteDrawAt
void f_0029DC50(void);  // SpriteGetHeight
void f_0029DD80(void);  // SpriteGetWidth
void f_0029E138(void);  // SpriteDrawStretched
void f_002E2850(void);  // CareerFormatValue
void f_0039C750(void);  // fmodf
void f_003A7068(void);  // sprintf

// MenuRun callees (0x00270C10)
void f_0012EA98(void);  // HeapGetAllocMark
void f_0026D568(void);  // MenuDescCleanup
void f_00270430(void);  // MenuCreateDialog
void f_002789B8(void);  // MenuRunModalLoop
void f_00278F98(void);  // MenuSetHandler
void f_0027B8F8(void);  // MenuDestroyDialog
void f_0027E328(void);  // MenuSetInitialFocus
void f_00331BE0(void);  // InputFlushMenuState
void f_00331E48(void);  // DebugPrintf
void f_0033C150(void);  // AudioFlushMenuState

// CameraDirectorUpdate callees (0x001C31A0)
void f_00179A08(void);  // CarGetByParticipantIndex
void f_001D0A98(void);  // CameraDirectorFinalizePose
void f_001D10C0(void);  // CameraDirectorFollowCar
void f_001D4B10(void);  // CameraDirectorGetSlot
void f_001E9E78(void);  // IsCameraDirectorSuspended
void f_00237780(void);  // AudioUpdateListenerPose

// CarAudioLoadVal / CarAudioMixFrame / CarBuildTransmission callees
void f_0012E870(void);  // MemAllocTagged
void f_00134D60(void);  // ValTreeFree
void f_00134DD0(void);  // ValTreeLoad
void f_00178DA0(void);  // GetActiveViewportCount
void f_001D3F98(void);  // GetViewportFollowedCarId
void f_00238440(void);  // SfxCreateVoice
void f_003A5FD0(void);  // memset
void f_003A72D8(void);  // strcmp (track_type)
void f_003A7648(void);  // strcmp (section name)
}

namespace {

// ---- Guest register, FPR & memory helpers ----
inline uint32_t reg(int r) { return g_ee.r[r].uw[0]; }
inline int32_t sreg(int r) { return g_ee.r[r].sw[0]; }
inline uint64_t reg64(int r) { return g_ee.r[r].ud[0]; }
inline void set(int r, int32_t v) { g_ee.r[r].sd[0] = v; }
inline void setu(int r, uint32_t v) { g_ee.r[r].sd[0] = static_cast<int32_t>(v); }
inline void set64(int r, uint64_t v) { g_ee.r[r].ud[0] = v; }

inline float freg(int f) { return g_ee.fpr[f].f; }
inline void setf(int f, float v) { g_ee.fpr[f].f = v; }

inline int32_t lw(uint32_t a) { return static_cast<int32_t>(MEM_LW(a)); }
inline uint32_t lwu(uint32_t a) { return MEM_LW(a); }
inline void sw(uint32_t a, uint32_t v) { MEM_SW(a, v); }

inline float bf(uint32_t bits) {
    FReg f;
    f.u = bits;
    return f.f;
}
inline uint32_t fb(float v) {
    FReg f;
    f.f = v;
    return f.u;
}
inline float rf(uint32_t a) { return bf(MEM_LW(a)); }
inline void sf(uint32_t a, float v) { MEM_SW(a, fb(v)); }

inline void call(void (*fn)(void), uint32_t ra) {
    g_ee.r[31].ud[0] = ra;
    fn();
}

inline void ecall(uint32_t target, uint32_t ra) {
    g_ee.r[31].ud[0] = ra;
    ee_call(target);
}

struct Frame {
    uint32_t caller_sp;
    uint64_t saved_ra;
    explicit Frame(uint32_t size) : caller_sp(reg(29)), saved_ra(reg64(31)) {
        setu(29, caller_sp - size);
    }
    ~Frame() {
        setu(29, caller_sp);
        set64(31, saved_ra);
    }
    uint32_t sp() const { return reg(29); }
};

// ---- Verified Guest Addresses & Constants ----

// HUD globals & tables (0x00119888, 0x00119F40)
constexpr uint32_t kHudFontObj            = 0x003C41A0u;
constexpr uint32_t kHudSpritePairTable    = 0x003C41C0u;  // stride 0x0C: +4 main sprite, +8 cap sprite
constexpr uint32_t kHudIconTexture        = 0x003C4254u;
constexpr uint32_t kLeftHudPanel          = 0x003C4370u;  // +0 bank, +4 wide_flag, +8 rows[stride 0x40], +648 count
constexpr uint32_t kRightHudPanel         = 0x003C4600u;  // +0 bank, +4 wide_flag, +8 rows[stride 0x40], +648 count
constexpr uint32_t kHudScreenWidthInt     = 0x003DC978u;  // int32 screen width
constexpr uint32_t kHudBarMarkerColor     = 0x00438058u;  // uint32 RGBA bar fill/marker color

constexpr uint32_t kStrFmtStr             = 0x003EE4C0u;  // "%s"
constexpr uint32_t kStrTripleZero         = 0x003EE4E8u;  // "000"
constexpr uint32_t kStrFmtInt             = 0x003EE4F0u;  // "%d"
constexpr uint32_t kStrTripleZeroSp       = 0x003EE4F8u;  // "000 "
constexpr uint32_t kStrFmtPair            = 0x003EE500u;  // "%d/%d"

constexpr uint32_t kColorHudBgDark        = 0x66000000u;
constexpr uint32_t kColorHudWhite         = 0xFFFFFFFFu;
constexpr uint32_t kColorHudFlashYellow   = 0xFFFFD03Fu;
constexpr uint32_t kColorHudBarDefault    = 0xFF2D2DC8u;

// MenuRun globals & strings (0x00270C10)
constexpr uint32_t kGlobalActiveMenuId    = 0x004A1838u;
constexpr uint32_t kDefaultMenuHandlerFn  = 0x0026AA70u;
constexpr uint32_t kStrMenuOverlapFmt     = 0x004102E8u;  // "UIDoMappedDialog overlap %s, %d != %d"

// CameraDirectorUpdate globals & constants (0x001C31A0)
constexpr uint32_t kGlobalCamScratch      = 0x003CE980u;
constexpr uint32_t kGlobalCrashOrbitSec   = 0x0048D280u;
constexpr uint32_t kGlobalCamBlendTimer   = 0x0048D288u;
constexpr uint32_t kFltCamStepDt          = 0x3C888F86u;  // 0.01667f
constexpr uint32_t kFltDefaultCamFov      = 0x3FD9D12Eu;  // ~1.701696f
constexpr uint32_t kFltCrashOrbitMinTimer = 0x3F400000u;  // 0.75f

// CarAudioLoadVal / CarAudioMixFrame globals & strings (0x0023C400, 0x0023C8D0)
constexpr uint32_t kGlobalDefaultEngSnd   = 0x003D2298u;
constexpr uint32_t kEngSndVtable          = 0x0040A768u;
constexpr uint32_t kStrEngSndTag          = 0x0040A760u;  // "eng_snd"
constexpr uint32_t kStrEngineSound        = 0x0040A608u;  // "engine_sound"
constexpr uint32_t kStrGlobal             = 0x0040A618u;  // "global"
constexpr uint32_t kStrRpmFactor          = 0x0040A620u;  // "rpm_factor"
constexpr uint32_t kStrFocusVolume        = 0x0040A630u;  // "focus_volume"
constexpr uint32_t kStrSample             = 0x0040A640u;  // "sample"
constexpr uint32_t kStrSound              = 0x0040A648u;  // "sound"
constexpr uint32_t kStrEngSndSkipFmt      = 0x0040A650u;  // "engsnd: skipping %s"
constexpr uint32_t kStrThrottle           = 0x0040A668u;  // "throttle"
constexpr uint32_t kStrRpm                = 0x0040A678u;  // "rpm"
constexpr uint32_t kStrSampleRpm          = 0x0040A680u;  // "sample_rpm"
constexpr uint32_t kStrEnvT1              = 0x0040A5E0u;  // "t1"
constexpr uint32_t kStrEnvT2              = 0x0040A5E8u;  // "t2"
constexpr uint32_t kStrEnvT3              = 0x0040A5F0u;  // "t3"
constexpr uint32_t kStrEnvT4              = 0x0040A5F8u;  // "t4"
constexpr uint32_t kStrEnvGain            = 0x0040A600u;  // "gain"

// CarBuildTransmission strings & rodata (0x00186DC8)
constexpr uint32_t kStrTrackType          = 0x003F9DC8u;  // "track_type"
constexpr uint32_t kStrOval               = 0x003F9DD8u;  // "Oval"
constexpr uint32_t kStrRoadCourse         = 0x003F9DE0u;  // "Road Course"
constexpr uint32_t kStrNumGears           = 0x003F9DF0u;  // "num_gears"
constexpr uint32_t kDefaultGearRatiosAddr = 0x003F9E00u;  // float[6] = {3.8, 2.2, 1.65, 1.15, 0.9, 0.85}
constexpr uint32_t kStrGearKeyFmt         = 0x003F9E18u;  // "g%d"

// ---- Shared HUD call helpers ----
inline float hud_sprite_width(uint32_t bank_addr, uint32_t sprite_id, uint32_t ra) {
    setu(4, lwu(bank_addr));
    setu(5, sprite_id);
    call(f_0029DD80, ra);
    return freg(0);
}

inline float hud_sprite_height(uint32_t bank_addr, uint32_t sprite_id, uint32_t ra) {
    setu(4, lwu(bank_addr));
    setu(5, sprite_id);
    call(f_0029DC50, ra);
    return freg(0);
}

inline void hud_draw_rect(float x, float y, float w, float h, uint32_t rgba, uint32_t ra) {
    setf(12, x);
    setf(13, y);
    setf(14, w);
    setf(15, h);
    setu(4, rgba);
    call(f_0011C278, ra);
}

// 128 hud: a panel whose "%d/%d" rows (kinds 4 and 5: position, cars left, laps) hold a 3-digit value
// (grids past 99 cars) needs room for two more digits than retail's "20/20": widen it by the width of "000",
// the same way the native 56-unit wide mode (panel+4) widens rows, bars and header together. Retail
// grids never reach 100, so their layout (and EOD_DIFF parity) is unchanged.
float hud_wide_pair_extra(uint32_t panel, uint32_t ra) {
    const int32_t n = lw(panel + 648);
    bool wide = false;
    for (int32_t i = 0; i < n && i < 10 && !wide; ++i) {
        const uint32_t row = panel + 8u + static_cast<uint32_t>(i) * 0x40u;
        const int32_t kind = lw(row + 56);
        wide = (kind == 4 || kind == 5) && (lw(row + 44) >= 100 || lw(row + 48) >= 100);
    }
    if (!wide) return 0.0f;
    setf(12, bf(0x3F800000u));
    setu(4, kStrTripleZero);
    call(f_0011E8C0, ra);
    return freg(0);
}

// ============================================================================
// 1. 0x00119888: HudDrawLeftRaceRows(int32_t viewport_idx)
// ============================================================================
void decomp_00119888(void) {
    Frame frame(0x100);
    const int32_t viewport = sreg(4);
    const int32_t init_count = lw(kLeftHudPanel + 648);
    if (init_count <= 0) {
        setu(2, kLeftHudPanel);
        return;
    }

    call(f_0011DA90, 0x001198F8);
    float top_clamp = freg(0);
    const float hdr_h = hud_sprite_height(kLeftHudPanel, lwu(kHudSpritePairTable + 4), 0x0011990C);
    top_clamp = fmin_ps2(fsub_ps2(top_clamp, hdr_h), 0.0f);

    if (viewport < 0) {
        call(f_0011DBC0, 0x00119924);
    } else {
        set(4, viewport);
        call(f_0011DC90, 0x00119934);
    }
    const float base_y = fadd_ps2(freg(0), top_clamp);

    if (viewport < 0) {
        call(f_0011DBE0, 0x00119948);
    } else {
        set(4, viewport);
        call(f_0011DC50, 0x00119958);
    }
    const float left_edge = freg(0);

    const float extra_w = fadd_ps2((lw(kLeftHudPanel + 4) != 0) ? bf(0x42600000u) : 0.0f,  // 56.0f
                                   hud_wide_pair_extra(kLeftHudPanel, 0x00119970));
    const int32_t row_count_start = lw(kLeftHudPanel + 648);
    float max_slide = 0.0f;
    float cur_y = base_y;

    const float kNeg5 = bf(0xC0A00000u);  // -5.0f
    const float kPos5 = bf(0x40A00000u);  // 5.0f
    const float kOne  = bf(0x3F800000u);  // 1.0f
    const float kHalf = bf(0x3F000000u);  // 0.5f
    const float kFour = bf(0x40800000u);  // 4.0f

    if (row_count_start > 0) {
        int32_t i = 0;
        do {
            const uint32_t row = kLeftHudPanel + 8u + static_cast<uint32_t>(i) * 0x40u;
            const int32_t kind = lw(row + 56);
            const uint32_t pair = kHudSpritePairTable + static_cast<uint32_t>(kind * 12);
            const uint32_t spr_main = lwu(pair + 4);
            const uint32_t spr_cap = lwu(pair + 8);

            const float main_w = fadd_ps2(hud_sprite_width(kLeftHudPanel, spr_main, 0x001199C4), extra_w);
            const float main_h = hud_sprite_height(kLeftHudPanel, spr_main, 0x001199D4);
            const float slide_t = rf(row + 60);
            const float row_x = fsub_ps2(
                fadd_ps2(fmul_ps2(fsub_ps2(fadd_ps2(left_edge, main_w), kNeg5), slide_t), kNeg5),
                main_w);

            const float cap_w = hud_sprite_width(kLeftHudPanel, spr_cap, 0x00119A04);
            const float bg_x = fsub_ps2(row_x, cap_w);
            hud_draw_rect(bg_x, cur_y, fadd_ps2(main_w, cap_w), main_h, kColorHudBgDark, 0x00119A24);

            const float right_x = fadd_ps2(row_x, main_w);
            const float bar_x = fadd_ps2(row_x, kPos5);
            const float text_r = fsub_ps2(right_x, kPos5);
            const float text_l = fadd_ps2(bar_x, kPos5);
            const float text_y = fadd_ps2(fsub_ps2(cur_y, fmul_ps2(main_h, kHalf)), kOne);

            const int32_t draw_kind = lw(row + 56);
            switch (draw_kind) {
            case 1: {
                setu(4, lwu(row + 44));
                call(f_00119780, 0x00119A90);
                const uint32_t col = reg(2);
                setf(12, kOne);
                setf(13, text_l);
                setf(14, text_y);
                setu(4, col);
                set(5, 0x11);
                setu(6, kStrFmtStr);
                setu(7, row);
                call(f_0011B960, 0x00119B28);
                break;
            }
            case 2: {
                setf(12, kOne);
                setu(4, kStrTripleZero);
                call(f_0011E8C0, 0x00119AC8);
                const float w1 = freg(0);
                setf(12, kOne);
                setf(13, fadd_ps2(text_l, w1));
                setf(14, text_y);
                setu(4, kColorHudWhite);
                set(5, 0x12);
                setu(6, kStrFmtInt);
                setu(7, lwu(row + 44));
                call(f_0011B960, 0x00119AF0);

                setf(12, kOne);
                setu(4, kStrTripleZeroSp);
                call(f_0011E8C0, 0x00119B00);
                const float w2 = freg(0);
                setf(12, kOne);
                setf(13, fadd_ps2(text_l, w2));
                setf(14, text_y);
                setu(4, kColorHudWhite);
                set(5, 0x11);
                setu(6, kStrFmtStr);
                setu(7, row);
                call(f_0011B960, 0x00119B28);
                break;
            }
            case 3: {
                const uint32_t num_buf = frame.sp();
                setu(4, num_buf);
                setu(5, kStrFmtInt);
                setu(6, lwu(row + 44));
                call(f_003A7068, 0x00119B44);

                const int32_t fmt_kind = lw(row + 48);
                if (fmt_kind == 5) {
                    setu(4, lwu(row + 44));
                    setu(5, num_buf);
                    call(f_0011D750, 0x00119B70);
                } else if (fmt_kind == 6) {
                    setu(4, lwu(row + 44));
                    setu(5, num_buf);
                    call(f_002E2850, 0x00119B80);
                }

                setu(4, lwu(row + 48));
                call(f_00119780, 0x00119B90);
                const uint32_t col1 = reg(2);
                setf(12, kOne);
                setf(13, text_l);
                setf(14, text_y);
                setu(4, col1);
                set(5, 0x11);
                setu(6, kStrFmtStr);
                setu(7, row);
                call(f_0011B960, 0x00119BB8);

                setu(4, lwu(row + 48));
                call(f_00119780, 0x00119BC0);
                const uint32_t col2 = reg(2);
                setf(12, kOne);
                setf(13, fsub_ps2(text_r, kFour));
                setf(14, text_y);
                setu(4, col2);
                set(5, 0x12);
                setu(6, kStrFmtStr);
                setu(7, num_buf);
                call(f_0011B960, 0x00119BE8);
                break;
            }
            case 4: {
                setf(12, kOne);
                setf(13, text_l);
                setf(14, text_y);
                setu(4, kColorHudWhite);
                set(5, 0x11);
                setu(6, kStrFmtStr);
                setu(7, row);
                call(f_0011B960, 0x00119C20);

                setf(12, kOne);
                setf(13, fsub_ps2(text_r, kFour));
                setf(14, text_y);
                setu(4, kColorHudWhite);
                set(5, 0x12);
                setu(6, kStrFmtPair);
                setu(7, lwu(row + 44));
                setu(8, lwu(row + 48));
                call(f_0011B960, 0x00119CE8);
                break;
            }
            case 5: {
                setf(12, kOne);
                setf(13, text_l);
                setf(14, text_y);
                setu(4, kColorHudFlashYellow);
                set(5, 0x11);
                setu(6, kStrFmtStr);
                setu(7, row);
                call(f_0011B960, 0x00119C80);

                call(f_002114D0, 0x00119C88);
                setf(12, freg(0));
                setf(13, kHalf);
                call(f_0039C750, 0x00119C98);
                if (fcmp_lt(bf(0x3DCCCCCDu), freg(0))) {  // 0.1f < fmod(t, 0.5f)
                    setf(12, kOne);
                    setf(13, fsub_ps2(text_r, kFour));
                    setf(14, text_y);
                    setu(4, kColorHudFlashYellow);
                    set(5, 0x12);
                    setu(6, kStrFmtPair);
                    setu(7, lwu(row + 44));
                    setu(8, lwu(row + 48));
                    call(f_0011B960, 0x00119CE8);
                }
                break;
            }
            case 6:
            case 8: {
                const float bx = fadd_ps2(bar_x, extra_w);
                setu(4, lwu(row + 44));
                call(f_001197E0, 0x00119D74);
                const uint32_t col = reg(2);
                setf(12, bx);
                setf(13, text_y);
                setu(4, row);
                setu(5, col);
                call(f_001194C0, 0x00119D88);
                break;
            }
            case 7: {
                const float bx = fadd_ps2(bar_x, extra_w);
                setu(4, lwu(row + 44));
                call(f_001197E0, 0x00119CFC);
                const uint32_t col = reg(2);
                setf(12, bx);
                setf(13, text_y);
                setu(4, row);
                setu(5, col);
                call(f_001194C0, 0x00119D10);

                const float pct_f = static_cast<float>(lw(row + 52));
                const float fill_off = fmul_ps2(pct_f, bf(0x3F63D70Au));  // 0.89f
                const float x_end = fadd_ps2(bx, bf(0x42B20000u));        // 89.0f
                const float x_start = fadd_ps2(bx, fill_off);
                hud_draw_rect(
                    x_start,
                    fadd_ps2(text_y, bf(0x41080000u)),  // +8.5f
                    fsub_ps2(x_end, x_start),
                    bf(0x41880000u),                    // 17.0f
                    lwu(kHudBarMarkerColor),
                    0x00119D60);
                break;
            }
            case 9: {
                setf(12, fadd_ps2(bar_x, extra_w));
                setf(13, text_y);
                setu(4, row);
                setu(5, kColorHudBarDefault);
                call(f_001194C0, 0x00119DA8);
                break;
            }
            default:
                break;
            }

            // Draw main panel frame sprite and stretched cap sprite.
            setf(12, fadd_ps2(row_x, extra_w));
            setf(13, cur_y);
            setf(14, 0.0f);
            setu(4, lwu(kLeftHudPanel));
            setu(5, spr_main);
            call(f_0029CA40, 0x00119DCC);

            ++i;
            const float cap_h = hud_sprite_height(kLeftHudPanel, spr_cap, 0x00119DDC);
            setf(12, bg_x);
            setf(13, cur_y);
            setf(14, 0.0f);
            setf(15, fadd_ps2(cap_w, extra_w));
            setf(16, cap_h);
            setu(4, lwu(kLeftHudPanel));
            setu(5, spr_cap);
            setu(6, kColorHudWhite);
            call(f_0029E138, 0x00119E04);

            max_slide = fmax_ps2(rf(row + 60), max_slide);
            cur_y = fsub_ps2(cur_y, fsub_ps2(main_h, kOne));
        } while (i < lw(kLeftHudPanel + 648));
    }

    // Header cap above the stacked left rows.
    const uint32_t hdr_main = lwu(kHudSpritePairTable + 4);
    const uint32_t hdr_cap = lwu(kHudSpritePairTable + 8);
    const float hcap_w = hud_sprite_width(kLeftHudPanel, hdr_cap, 0x00119E44);
    const float hcap_total = fadd_ps2(hcap_w, extra_w);
    const float hmain_w = fadd_ps2(hud_sprite_width(kLeftHudPanel, hdr_main, 0x00119E58), extra_w);
    const float hmain_h = hud_sprite_height(kLeftHudPanel, hdr_main, 0x00119E68);

    const float hdr_y = fsub_ps2(fadd_ps2(base_y, hmain_h), kOne);
    const float hdr_x = fsub_ps2(
        fadd_ps2(fmul_ps2(fsub_ps2(fadd_ps2(left_edge, hmain_w), kNeg5), max_slide), kNeg5),
        hmain_w);

    setf(12, fadd_ps2(hdr_x, extra_w));
    setf(13, hdr_y);
    setf(14, 0.0f);
    setu(4, lwu(kLeftHudPanel));
    setu(5, hdr_main);
    call(f_0029CA40, 0x00119EB4);

    const float hcap_h = hud_sprite_height(kLeftHudPanel, hdr_cap, 0x00119EC0);
    setf(12, fsub_ps2(hdr_x, hcap_w));
    setf(13, hdr_y);
    setf(14, 0.0f);
    setf(15, hcap_total);
    setf(16, hcap_h);
    setu(4, lwu(kLeftHudPanel));
    setu(5, hdr_cap);
    setu(6, kColorHudWhite);
    call(f_0029E138, 0x00119EE8);
}

// ============================================================================
// 2. 0x00119F40: HudDrawRightSpeedRows(int32_t viewport_idx)
// ============================================================================
void decomp_00119F40(void) {
    Frame frame(0x110);
    const int32_t viewport = sreg(4);
    const int32_t init_count = lw(kRightHudPanel + 648);
    if (init_count <= 0) {
        setu(2, kRightHudPanel);
        return;
    }

    if (viewport < 0) {
        call(f_0011DBE0, 0x00119FBC);
    } else {
        set(4, viewport);
        call(f_0011DC30, 0x00119FCC);
    }
    const float right_edge = freg(0);

    if (viewport < 0) {
        call(f_0011DBB0, 0x00119FE0);
    } else {
        set(4, viewport);
        call(f_0011DC70, 0x00119FF0);
    }
    float cur_y = freg(0);

    const float extra_w = fadd_ps2((lw(kRightHudPanel + 4) != 0) ? bf(0x42600000u) : 0.0f,  // 56.0f
                                   hud_wide_pair_extra(kRightHudPanel, 0x0011A000));
    const int32_t row_count_start = lw(kRightHudPanel + 648);
    float max_slide = 0.0f;

    const float kPos5 = bf(0x40A00000u);  // 5.0f
    const float kOne  = bf(0x3F800000u);  // 1.0f
    const float kHalf = bf(0x3F000000u);  // 0.5f
    const float kFour = bf(0x40800000u);  // 4.0f
    const float kNine = bf(0x41100000u);  // 9.0f

    if (row_count_start > 0) {
        for (int32_t i = row_count_start - 1; i >= 0; --i) {
            const uint32_t row = kRightHudPanel + 8u + static_cast<uint32_t>(i) * 0x40u;
            const int32_t kind = lw(row + 56);
            const uint32_t pair = kHudSpritePairTable + static_cast<uint32_t>(kind * 12);
            const uint32_t spr_main = lwu(pair + 4);
            const uint32_t spr_cap = lwu(pair + 8);

            const float raw_w = hud_sprite_width(kRightHudPanel, spr_main, 0x0011A074);
            const float main_w = fadd_ps2(raw_w, extra_w);
            const float main_h = hud_sprite_height(kRightHudPanel, spr_main, 0x0011A088);

            const float offscreen_x = fadd_ps2(static_cast<float>(lw(kHudScreenWidthInt)), kPos5);
            const float slide_t = rf(row + 60);
            cur_y = fadd_ps2(cur_y, fsub_ps2(main_h, kOne));
            const float row_x = fadd_ps2(
                offscreen_x,
                fmul_ps2(fsub_ps2(fsub_ps2(right_edge, main_w), offscreen_x), slide_t));

            const float cap_w = hud_sprite_width(kRightHudPanel, spr_cap, 0x0011A0C4);
            const float bar_x = fadd_ps2(row_x, kPos5);
            hud_draw_rect(row_x, cur_y, fadd_ps2(main_w, cap_w), main_h, kColorHudBgDark, 0x0011A0E4);

            const float text_r = fadd_ps2(row_x, main_w);
            const float text_l = fadd_ps2(row_x, kNine);
            const float text_y = fadd_ps2(fsub_ps2(cur_y, fmul_ps2(main_h, kHalf)), kOne);

            const int32_t draw_kind = lw(row + 56);
            switch (draw_kind) {
            case 1: {
                setu(4, lwu(row + 44));
                call(f_00119780, 0x0011A13C);
                const uint32_t col = reg(2);
                setf(12, kOne);
                setf(13, text_l);
                setf(14, text_y);
                setu(4, col);
                set(5, 0x11);
                setu(6, kStrFmtStr);
                setu(7, row);
                call(f_0011B960, 0x0011A1D4);
                break;
            }
            case 2: {
                setf(12, kOne);
                setu(4, kStrTripleZero);
                call(f_0011E8C0, 0x0011A174);
                const float w1 = freg(0);
                setf(12, kOne);
                setf(13, fadd_ps2(text_l, w1));
                setf(14, text_y);
                setu(4, kColorHudWhite);
                set(5, 0x12);
                setu(6, kStrFmtInt);
                setu(7, lwu(row + 44));
                call(f_0011B960, 0x0011A19C);

                setf(12, kOne);
                setu(4, kStrTripleZeroSp);
                call(f_0011E8C0, 0x0011A1AC);
                const float w2 = freg(0);
                setf(12, kOne);
                setf(13, fadd_ps2(text_l, w2));
                setf(14, text_y);
                setu(4, kColorHudWhite);
                set(5, 0x11);
                setu(6, kStrFmtStr);
                setu(7, row);
                call(f_0011B960, 0x0011A1D4);
                break;
            }
            case 3: {
                const uint32_t num_buf = frame.sp();
                setu(4, num_buf);
                setu(5, kStrFmtInt);
                setu(6, lwu(row + 44));
                call(f_003A7068, 0x0011A1F0);

                const int32_t fmt_kind = lw(row + 48);
                if (fmt_kind == 5) {
                    setu(4, lwu(row + 44));
                    setu(5, num_buf);
                    call(f_0011D750, 0x0011A21C);
                } else if (fmt_kind == 6) {
                    setu(4, lwu(row + 44));
                    setu(5, num_buf);
                    call(f_002E2850, 0x0011A22C);
                }

                setu(4, lwu(row + 48));
                call(f_00119780, 0x0011A23C);
                const uint32_t col1 = reg(2);
                setf(12, kOne);
                setf(13, text_l);
                setf(14, text_y);
                setu(4, col1);
                set(5, 0x11);
                setu(6, kStrFmtStr);
                setu(7, row);
                call(f_0011B960, 0x0011A264);

                setu(4, lwu(row + 48));
                call(f_00119780, 0x0011A26C);
                const uint32_t col2 = reg(2);
                setf(12, kOne);
                setf(13, fsub_ps2(text_r, kFour));
                setf(14, text_y);
                setu(4, col2);
                set(5, 0x12);
                setu(6, kStrFmtStr);
                setu(7, num_buf);
                call(f_0011B960, 0x0011A294);
                break;
            }
            case 4: {
                setf(12, kOne);
                setf(13, text_l);
                setf(14, text_y);
                setu(4, kColorHudWhite);
                set(5, 0x11);
                setu(6, kStrFmtStr);
                setu(7, row);
                call(f_0011B960, 0x0011A2CC);

                setf(12, kOne);
                setf(13, fsub_ps2(text_r, kFour));
                setf(14, text_y);
                setu(4, kColorHudWhite);
                set(5, 0x12);
                setu(6, kStrFmtPair);
                setu(7, lwu(row + 44));
                setu(8, lwu(row + 48));
                call(f_0011B960, 0x0011A394);
                break;
            }
            case 5: {
                setf(12, kOne);
                setf(13, text_l);
                setf(14, text_y);
                setu(4, kColorHudFlashYellow);
                set(5, 0x11);
                setu(6, kStrFmtStr);
                setu(7, row);
                call(f_0011B960, 0x0011A32C);

                call(f_002114D0, 0x0011A334);
                setf(12, freg(0));
                setf(13, kHalf);
                call(f_0039C750, 0x0011A344);
                if (fcmp_lt(bf(0x3DCCCCCDu), freg(0))) {
                    setf(12, kOne);
                    setf(13, fsub_ps2(text_r, kFour));
                    setf(14, text_y);
                    setu(4, kColorHudFlashYellow);
                    set(5, 0x12);
                    setu(6, kStrFmtPair);
                    setu(7, lwu(row + 44));
                    setu(8, lwu(row + 48));
                    call(f_0011B960, 0x0011A394);
                }
                break;
            }
            case 6: {
                setu(4, lwu(row + 44));
                call(f_001197E0, 0x0011A3A4);
                const uint32_t col = reg(2);
                setf(12, bar_x);
                setf(13, text_y);
                setu(4, row);
                setu(5, col);
                call(f_001194C0, 0x0011A444);
                break;
            }
            case 7: {
                setu(4, lwu(row + 44));
                call(f_001197E0, 0x0011A3B4);
                const uint32_t col = reg(2);
                setf(12, bar_x);
                setf(13, text_y);
                setu(4, row);
                setu(5, col);
                call(f_001194C0, 0x0011A3C8);

                const float pct_f = static_cast<float>(lw(row + 52));
                const float marker_x = fsub_ps2(fadd_ps2(bar_x, fmul_ps2(pct_f, bf(0x3F63D70Au))), kOne);
                hud_draw_rect(
                    marker_x,
                    fadd_ps2(text_y, bf(0x41080000u)),  // +8.5f
                    bf(0x40000000u),                    // 2.0f
                    bf(0x41880000u),                    // 17.0f
                    lwu(kHudBarMarkerColor),
                    0x0011A41C);
                break;
            }
            case 8: {
                const float bx = fadd_ps2(bar_x, extra_w);
                setu(4, lwu(row + 44));
                call(f_001197E0, 0x0011A430);
                const uint32_t col = reg(2);
                setf(12, bx);
                setf(13, text_y);
                setu(4, row);
                setu(5, col);
                call(f_001194C0, 0x0011A444);
                break;
            }
            case 9: {
                setf(12, bar_x);
                setf(13, text_y);
                setu(4, row);
                setu(5, kColorHudBarDefault);
                call(f_00119620, 0x0011A464);
                break;
            }
            case 10: {
                setf(12, kOne);
                setu(4, lwu(kHudFontObj));
                setu(5, row);
                call(f_0029B2D0, 0x0011A488);
                const float icon_x = fadd_ps2(text_l, freg(0));
                const float icon_y = fadd_ps2(text_y, bf(0x41200000u));  // +10.0f

                setu(4, lwu(row + 44));
                call(f_00119780, 0x0011A4A0);
                const uint32_t col = reg(2);
                setf(12, kOne);
                setf(13, text_l);
                setf(14, text_y);
                setu(4, col);
                set(5, 0x11);
                setu(6, kStrFmtStr);
                setu(7, row);
                call(f_0011B960, 0x0011A4C4);

                const int32_t icon_idx = lw(row + 48);
                if (icon_idx >= 0) {
                    const float icon_sz = bf(0x41A00000u);  // 20.0f
                    setf(12, icon_x);
                    setf(13, icon_y);
                    setf(14, icon_sz);
                    setf(15, icon_sz);
                    setu(4, lwu(kHudIconTexture));
                    set(5, icon_idx);
                    call(f_0011C730, 0x0011A4EC);
                }
                break;
            }
            default:
                break;
            }

            // Draw main panel frame sprite and stretched cap extension.
            setf(12, row_x);
            setf(13, cur_y);
            setf(14, 0.0f);
            setu(4, lwu(kRightHudPanel));
            setu(5, spr_main);
            call(f_0029CA40, 0x0011A508);

            const float cap_h = hud_sprite_height(kRightHudPanel, spr_cap, 0x0011A51C);
            setf(12, fadd_ps2(row_x, raw_w));
            setf(13, cur_y);
            setf(14, 0.0f);
            setf(15, fadd_ps2(cap_w, extra_w));
            setf(16, cap_h);
            setu(4, lwu(kRightHudPanel));
            setu(5, spr_cap);
            setu(6, kColorHudWhite);
            call(f_0029E138, 0x0011A544);

            max_slide = fmax_ps2(rf(row + 60), max_slide);
        }
    }

    // Header cap above the stacked right rows.
    const uint32_t hdr_main = lwu(kHudSpritePairTable + 4);
    const uint32_t hdr_cap = lwu(kHudSpritePairTable + 8);
    const float hmain_raw_w = hud_sprite_width(kRightHudPanel, hdr_main, 0x0011A584);
    const float hmain_w = fadd_ps2(hmain_raw_w, extra_w);
    const float hcap_total = fadd_ps2(hud_sprite_width(kRightHudPanel, hdr_cap, 0x0011A598), extra_w);
    const float hmain_h = hud_sprite_height(kRightHudPanel, hdr_main, 0x0011A5AC);

    const float offscreen_x = fadd_ps2(static_cast<float>(lw(kHudScreenWidthInt)), kPos5);
    cur_y = fadd_ps2(cur_y, fsub_ps2(hmain_h, kOne));
    const float hdr_x = fadd_ps2(
        offscreen_x,
        fmul_ps2(fsub_ps2(fsub_ps2(right_edge, hmain_w), offscreen_x), max_slide));

    setf(12, hdr_x);
    setf(13, cur_y);
    setf(14, 0.0f);
    setu(4, lwu(kRightHudPanel));
    setu(5, hdr_main);
    call(f_0029CA40, 0x0011A5FC);

    const float hcap_h = hud_sprite_height(kRightHudPanel, hdr_cap, 0x0011A60C);
    setf(12, fadd_ps2(hdr_x, hmain_raw_w));
    setf(13, cur_y);
    setf(14, 0.0f);
    setf(15, hcap_total);
    setf(16, hcap_h);
    setu(4, lwu(kRightHudPanel));
    setu(5, hdr_cap);
    setu(6, kColorHudWhite);
    call(f_0029E138, 0x0011A634);
}

// ============================================================================
// 3. 0x00270C10: int32_t MenuRun(MenuDesc* desc, int32_t a1, int32_t a2, int32_t a3)
// ============================================================================
void decomp_00270C10(void) {
    Frame frame(0x50);
    const uint32_t menu_desc = reg(4);
    const uint32_t a1 = reg(5);
    const uint32_t a2 = reg(6);
    const uint32_t a3 = reg(7);
    const uint32_t ui_obj_slot = frame.sp() + 0x18u;

    call(f_0012EA98, 0x00270C38);
    const uint32_t heap_mark_before = reg(2);

    setu(4, ui_obj_slot);
    setu(5, menu_desc);
    setu(6, a1);
    setu(7, a2);
    setu(8, a3);
    set(9, 0);
    call(f_00270430, 0x00270C64);

    call(f_00331BE0, 0x00270C6C);
    call(f_0033C150, 0x00270C74);

    const uint32_t prev_active_menu = lwu(kGlobalActiveMenuId);
    const uint32_t ui_obj = lwu(ui_obj_slot);

    setu(4, ui_obj);
    set(5, 0);
    call(f_0027E328, 0x00270C90);

    sw(kGlobalActiveMenuId, lwu(menu_desc + 8));

    setu(4, ui_obj);
    setu(5, kDefaultMenuHandlerFn);
    call(f_00278F98, 0x00270CB4);

    setu(4, ui_obj);
    call(f_002789B8, 0x00270CC0);
    int32_t result = sreg(2);
#ifndef DECOMP_PARITY_TEST
    if (online_career::consume_ui_layout_abort()) {
        result = -1;
    }
#endif

    setu(4, ui_obj);
    call(f_0027B8F8, 0x00270CD0);

    sw(kGlobalActiveMenuId, prev_active_menu);
    sw(kGlobalMenuAuxState, 0u);

    setu(4, menu_desc);
    call(f_0026D568, 0x00270CF0);

    call(f_0012EA98, 0x00270CF8);
    const uint32_t heap_mark_after = reg(2);
    if (heap_mark_after != heap_mark_before) {
        setu(4, kStrMenuOverlapFmt);
        setu(5, lwu(menu_desc));
        setu(6, heap_mark_after);
        setu(7, heap_mark_before);
        call(f_00331E48, 0x00270D2C);
    }

    set(2, result);
}

// ============================================================================
// 4. 0x001C31A0: CameraDirectorUpdate(CameraOut* out_ctx, int32_t viewport_idx)
// ============================================================================
void decomp_001C31A0(void) {
    Frame frame(0x80);
    const uint32_t out_ctx = reg(4);
    const uint32_t viewport = reg(5);

    call(f_001E9E78, 0x001C31C4);
    if (reg64(2) != 0) {
        sw(kGlobalCamBlendTimer, 0u);
        set(2, 0x00490000);  // exact $v0 scratch residue
        return;
    }

    const float next_timer = fmax_ps2(fsub_ps2(rf(kGlobalCamBlendTimer), bf(kFltCamStepDt)), 0.0f);
    sf(kGlobalCamBlendTimer, next_timer);

    setu(4, viewport);
    call(f_001D4B10, 0x001C3204);
    const uint32_t dir = reg(2);

    if (lwu(dir + 16) >= 32u) {
        sw(dir + 16, 4u);
    }
    sw(out_ctx + 56, lwu(dir + 24));
    sw(kGlobalCamScratch, 0u);
    sw(dir + 132, kFltDefaultCamFov);
    sw(dir + 12, lwu(dir + 16));

    const uint32_t target_idx = lwu(dir + 32);
    sw(dir + 28, target_idx);
    setu(4, target_idx);
    call(f_00179A08, 0x001C3258);
    const uint32_t car = reg(2);
    sw(dir + 276, car);

    const uint32_t override_flag_addr = frame.sp() + 0x20u;
    sw(override_flag_addr, 0u);

    if (car != 0u) {
        setu(4, dir);
        setu(5, override_flag_addr);
        setu(6, viewport);
        call(f_001D10C0, 0x001C3290);
        const uint32_t car_now = lwu(dir + 276);
        sw(out_ctx + 68, lwu(car_now + 7072));
    } else {
        sw(out_ctx + 68, 0u);
    }

    setu(4, dir);
    call(f_001D0A98, 0x001C32AC);

    const uint32_t listener_pkt = frame.sp() + 0x10u;
    sw(listener_pkt + 0, lwu(dir + 28));
    sw(listener_pkt + 4, dir + 0x54u);
    sw(listener_pkt + 8, dir + 0xF4u);
    setu(4, listener_pkt);
    setu(5, viewport);
    call(f_00237780, 0x001C32D0);

    // Copy 48-byte (4x3) camera world transform from director + 0x54 to out_ctx + 0x00.
    std::memcpy(g_ram + out_ctx, g_ram + dir + 0x54u, 48);

    sw(out_ctx + 72, lwu(dir + 268));
    sw(out_ctx + 52, lwu(dir + 12));
    sw(dir + 268, 0u);
    sw(dir + 272, 0u);
    sw(out_ctx + 48, lwu(dir + 132));
    sw(out_ctx + 60, lwu(dir + 28));

    if (lwu(override_flag_addr) != 0u) {
        MEM_SH(out_ctx + 64, static_cast<uint16_t>(MEM_LH(dir + 436)));
    } else {
        const uint32_t car_now = lwu(dir + 276);
        MEM_SH(out_ctx + 64, static_cast<uint16_t>(MEM_LH(car_now + 148)));
    }

    if (fcmp_lt(0.0f, rf(kGlobalCrashOrbitSec))) {
        sf(kGlobalCamBlendTimer, fmax_ps2(bf(kFltCrashOrbitMinTimer), rf(kGlobalCamBlendTimer)));
    }

    set(2, 0x00490000);  // exact $v0 scratch residue
}

// ============================================================================
// 5. 0x0023C400: EngSnd* CarAudioLoadVal(Car* car)
// ============================================================================
void load_audio_envelope(uint32_t sample_sec,
                         uint32_t sub_key,
                         uint32_t env_dst,
                         uint32_t ra_get_sub,
                         uint32_t ra_t1,
                         uint32_t ra_t2,
                         uint32_t ra_t3,
                         uint32_t ra_t4,
                         uint32_t ra_gain) {
    const float kOne = bf(0x3F800000u);
    setu(4, sample_sec);
    setu(5, sub_key);
    ecall(lwu(lwu(sample_sec) + 84), ra_get_sub);
    const uint32_t sub = reg(2);

    auto get_f = [&](uint32_t key, uint32_t def_bits, uint32_t ra) -> float {
        setu(4, sub);
        setu(5, key);
        setf(12, bf(def_bits));
        ecall(lwu(lwu(sub) + 40), ra);
        return freg(0);
    };

    const float t1   = get_f(kStrEnvT1,   0xC7D6D800u, ra_t1);  // -110000.0f
    const float t2   = get_f(kStrEnvT2,   0xC7C35000u, ra_t2);  // -100000.0f
    const float t3   = get_f(kStrEnvT3,   0x47C35000u, ra_t3);  // +100000.0f
    const float t4   = get_f(kStrEnvT4,   0x47D6D800u, ra_t4);  // +110000.0f
    const float gain = get_f(kStrEnvGain, 0x3F800000u, ra_gain);

    const float inv_rise = fdiv_ps2(kOne, fsub_ps2(t2, t1));
    const float inv_fall = fdiv_ps2(kOne, fsub_ps2(t4, t3));

    sf(env_dst + 0,  t2);
    sf(env_dst + 4,  t3);
    sf(env_dst + 8,  inv_rise);
    sf(env_dst + 12, inv_fall);
    sf(env_dst + 16, gain);
}

void decomp_0023C400(void) {
    Frame frame(0x1D0);
    const uint32_t car = reg(4);
    const float kOne = bf(0x3F800000u);

    set(4, 0x150);
    setu(5, kStrEngSndTag);
    call(f_0012E870, 0x0023C458);
    const uint32_t eng_snd = reg(2);

    sw(eng_snd + 0, kEngSndVtable);
    sw(eng_snd + 320, car);
    sw(eng_snd + 316, 0u);

    const uint32_t car_data = lwu(car + 604);
    const uint32_t eng_sec = lwu(car_data + 4);
    setu(4, eng_sec);
    setu(5, kStrEngineSound);
    setu(6, lwu(kGlobalDefaultEngSnd));
    ecall(lwu(lwu(eng_sec) + 24), 0x0023C4A0);

    setu(4, reg(2));
    call(f_00134DD0, 0x0023C4A8);
    const uint32_t val_root = reg(2);

    setu(4, val_root);
    setu(5, kStrGlobal);
    ecall(lwu(lwu(val_root) + 8), 0x0023C4C4);
    const uint32_t global_sec = reg(2);

    setu(4, global_sec);
    setu(5, kStrRpmFactor);
    setf(12, kOne);
    ecall(lwu(lwu(global_sec) + 40), 0x0023C4E4);
    sf(eng_snd + 332, freg(0));

    setu(4, global_sec);
    setu(5, kStrFocusVolume);
    ecall(lwu(lwu(global_sec) + 36), 0x0023C500);
    const float focus_vol = freg(0);
    sf(eng_snd + 324, focus_vol);
    sf(eng_snd + 328, fmul_ps2(focus_vol, bf(0x3F666666u)));  // * 0.9f

    for (int32_t idx = 0;; ++idx) {
        setu(4, val_root);
        set(5, idx);
        ecall(lwu(lwu(val_root) + 12), 0x0023C818);
        const uint32_t sec = reg(2);
        if (sec == 0u) break;

        setu(4, sec);
        ecall(lwu(lwu(sec) + 8), 0x0023C52C);
        setu(4, reg(2));
        setu(5, kStrSample);
        call(f_003A7648, 0x0023C53C);
        if (reg64(2) != 0) continue;

        const uint32_t slot_idx = lwu(eng_snd + 316);
        sw(eng_snd + 316, slot_idx + 1u);
        const uint32_t slot = eng_snd + 4u + slot_idx * 0x34u;

        setu(4, slot);
        set(5, 0);
        set(6, 0x34);
        call(f_003A5FD0, 0x0023C570);

        setu(4, sec);
        setu(5, kStrSound);
        ecall(lwu(lwu(sec) + 20), 0x0023C588);
        const uint32_t sfx_name = reg(2);

        const uint32_t car_ref = lwu(eng_snd + 320);
        setu(4, sfx_name);
        set(5, 3);
        setu(6, car_ref + 0x104u);
        setu(7, car + 0x88u);
        call(f_00238440, 0x0023C5A4);
        const uint32_t voice = reg(2);

        sw(slot + 48, 0u);
        sw(slot + 0, voice);
        if (voice == 0u) {
            setu(4, kStrEngSndSkipFmt);
            setu(5, sfx_name);
            call(f_00331E48, 0x0023C5C4);
            sw(eng_snd + 316, lwu(eng_snd + 316) - 1u);
            continue;
        }

        sw(voice + 12, lwu(car + 476));

        load_audio_envelope(sec, kStrThrottle, slot + 0x1Cu,
                            0x0023C5F8, 0x0023C624, 0x0023C64C, 0x0023C674, 0x0023C69C, 0x0023C6C0);
        load_audio_envelope(sec, kStrRpm, slot + 0x08u,
                            0x0023C6FC, 0x0023C724, 0x0023C74C, 0x0023C774, 0x0023C79C, 0x0023C7BC);

        setu(4, sec);
        setu(5, kStrSampleRpm);
        ecall(lwu(lwu(sec) + 36), 0x0023C7F8);
        sf(slot + 4, fdiv_ps2(kOne, freg(0)));
    }

    setu(4, val_root);
    call(f_00134D60, 0x0023C82C);
    setu(2, eng_snd);
}

// ============================================================================
// 6. 0x0023C8D0: CarAudioMixFrame(EngSnd* eng_snd, int32_t silenced)
// ============================================================================
inline float eval_smoothstep_envelope(float x, uint32_t env_ptr) {
    const float kOne   = bf(0x3F800000u);
    const float kThree = bf(0x40400000u);
    const float t2 = rf(env_ptr + 0);
    float u = kOne;
    float two_u;
    if (fcmp_lt(x, t2)) {
        const float d = fsub_ps2(t2, x);
        const float s = fmin_ps2(fmul_ps2(rf(env_ptr + 8), d), kOne);
        u = fsub_ps2(kOne, s);
        two_u = fadd_ps2(u, u);
    } else {
        const float t3 = rf(env_ptr + 4);
        if (fcmp_lt(t3, x)) {
            const float d = fsub_ps2(x, t3);
            const float s = fmin_ps2(fmul_ps2(rf(env_ptr + 12), d), kOne);
            u = fsub_ps2(kOne, s);
            two_u = fadd_ps2(u, u);
        } else {
            two_u = fadd_ps2(u, u);
        }
    }
    const float u2 = fmul_ps2(u, u);
    const float smooth = fmul_ps2(u2, fsub_ps2(kThree, two_u));
    return fmul_ps2(smooth, rf(env_ptr + 16));
}

void decomp_0023C8D0(void) {
    Frame frame(0x70);
    const uint32_t eng_snd = reg(4);
    const uint32_t silenced = reg(5);

    const uint32_t car = lwu(eng_snd + 320);
    const float scaled_rpm = fmul_ps2(rf(car + 7008), rf(eng_snd + 332));
    const float throttle = rf(car + 7044);

    call(f_00178DA0, 0x0023C91C);
    const int32_t num_views = sreg(2);
    int32_t is_focused = 0;
    for (int32_t v = 0; v < num_views; ++v) {
        set(4, v);
        call(f_001D3F98, 0x0023C934);
        const uint32_t cur_car = lwu(eng_snd + 320);
        if (reg64(2) == static_cast<uint64_t>(static_cast<int64_t>(lw(cur_car + 476)))) {
            is_focused = 1;
            break;
        }
    }

    float master_vol = is_focused ? rf(eng_snd + 324) : rf(eng_snd + 328);
    const int32_t voice_count = lw(eng_snd + 316);
    if (silenced != 0u) {
        master_vol = 0.0f;
    }

    if (voice_count <= 0) {
        set(2, voice_count);
        return;
    }

    const float kThrotScale = bf(0x3F4CCCCDu);  //  0.8f
    const float kSlewMin    = bf(0xBE4CCCCDu);  // -0.2f
    const float kSlewMax    = bf(0x3E4CCCCDu);  // +0.2f

    uint32_t last_voice = 0;
    for (int32_t i = 0; i < voice_count; ++i) {
        const uint32_t slot = eng_snd + 4u + static_cast<uint32_t>(i) * 0x34u;
        const float rpm_gain = eval_smoothstep_envelope(scaled_rpm, slot + 8u);
        const float throt_gain = fmul_ps2(eval_smoothstep_envelope(throttle, slot + 28u), kThrotScale);
        const float target_vol = fmul_ps2(rpm_gain, throt_gain);

        const uint32_t voice = lwu(slot + 0);
        last_voice = voice;
        const float pitch = fmul_ps2(scaled_rpm, rf(slot + 4));
        const float cur_pitch = rf(voice + 0);

        sw(voice + 88, 0u);
        sw(voice + 92, 1u);
        sw(voice + 84, 1u);
        if (!fcmp_eq(pitch, cur_pitch)) {
            sf(voice + 0, pitch);
            sw(voice + 104, 1u);
        }

        const float cur_vol = rf(slot + 48);
        float delta = fsub_ps2(target_vol, cur_vol);
        delta = fmin_ps2(delta, kSlewMax);
        delta = fmax_ps2(kSlewMin, delta);
        const float new_vol = fadd_ps2(cur_vol, delta);
        sf(slot + 48, new_vol);

        const float out_vol = fmul_ps2(new_vol, master_vol);
        if (!fcmp_eq(out_vol, rf(voice + 4))) {
            sf(voice + 4, out_vol);
            sw(voice + 100, 1u);
        }
    }

    setu(2, last_voice);  // exact $v0 scratch residue
}

// ============================================================================
// 7. 0x00186DC8: CarBuildTransmission(Car* car)
// ============================================================================
inline float eval_engine_torque(uint32_t eng, float rpm) {
    float raw_torque;
    if (fcmp_lt(rf(eng + 40), rpm)) {
        const float rpm2 = fmul_ps2(rpm, rpm);
        float t = fadd_ps2(fmul_ps2(rf(eng + 0), rpm2), fmul_ps2(rf(eng + 4), rpm));
        const float over = fmax_ps2(fsub_ps2(rpm, rf(eng + 28)), 0.0f);
        const float penalty = fmul_ps2(over, rf(eng + 32));
        t = fadd_ps2(t, rf(eng + 8));
        t = fsub_ps2(t, penalty);
        raw_torque = fmax_ps2(t, rf(eng + 36));
    } else {
        const float rpm2 = fmul_ps2(rpm, rpm);
        raw_torque = fadd_ps2(
            fadd_ps2(fmul_ps2(rf(eng + 12), rpm2), fmul_ps2(rf(eng + 16), rpm)),
            rf(eng + 20));
    }
    return fsub_ps2(raw_torque, fmul_ps2(rf(eng + 24), rpm));
}

void decomp_00186DC8(void) {
    Frame frame(0xC0);
    const uint32_t car = reg(4);
    const float redline_rpm = rf(car + 1032);

    const uint32_t track_sec = lwu(lwu(car + 604) + 24);
    setu(4, track_sec);
    setu(5, kStrTrackType);
    setu(6, kStrOval);
    ecall(lwu(lwu(track_sec) + 24), 0x00186E1C);

    setu(4, reg(2));
    setu(5, kStrRoadCourse);
    call(f_003A72D8, 0x00186E2C);

    setu(4, car + 0x414u);
    set(5, 0);
    set(6, 0x70);
    call(f_003A5FD0, 0x00186E3C);

    const uint32_t trans_sec = lwu(lwu(car + 604) + 8);
    setu(4, trans_sec);
    setu(5, kStrNumGears);
    ecall(lwu(lwu(trans_sec) + 28), 0x00186E58);
    int32_t num_gears = sreg(2);
    sw(car + 1040, static_cast<uint32_t>(num_gears));

    // Copy 6 default gear ratios into guest stack [sp+0..sp+23] so lookups match even if num_gears > 6.
    const uint32_t ratios_buf = frame.sp();
    const uint32_t key_buf = frame.sp() + 0x20u;
    std::memcpy(g_ram + ratios_buf, g_ram + kDefaultGearRatiosAddr, 24);

    if (num_gears > 0) {
        int32_t g = 0;
        do {
            setu(4, key_buf);
            setu(5, kStrGearKeyFmt);
            set(6, g + 1);
            call(f_003A7068, 0x00186EC8);

            const uint32_t tsec = lwu(lwu(car + 604) + 8);
            setu(4, tsec);
            setu(5, key_buf);
            setf(12, rf(ratios_buf + static_cast<uint32_t>(g) * 4u));
            ecall(lwu(lwu(tsec) + 40), 0x00186EF0);

            sf(car + 0x414u + static_cast<uint32_t>(g) * 16u, freg(0));
            ++g;
            num_gears = lw(car + 1040);
        } while (g < num_gears);
    }

    if (num_gears <= 0) {
        set(2, 0x00400000);  // exact $v0 scratch residue
        return;
    }

    const uint32_t eng = car + 0x3D8u;
    const float kRpmStart      = bf(0x455AC000u);  // 3500.0f
    const float kRpmStep       = bf(0x42480000u);  // 50.0f
    const float kTopGearInf    = bf(0x47C35000u);  // 100000.0f
    const float kDownshiftHi   = bf(0x3F666666u);  // 0.9f
    const float kDownshiftLo   = bf(0x3F59999Au);  // 0.85f

    for (int32_t g = 0; g < num_gears; ++g) {
        const uint32_t entry = car + 0x414u + static_cast<uint32_t>(g) * 16u;
        const float ratio = rf(entry + 0);

        if (g < num_gears - 1) {
            float test_rpm = kRpmStart;
            const float next_ratio = rf(entry + 16);
            float shaft_speed = fdiv_ps2(test_rpm, ratio);
            if (fcmp_lt(test_rpm, redline_rpm)) {
                for (;;) {
                    const float next_rpm = fmul_ps2(shaft_speed, next_ratio);
                    const float wheel_tq_cur = fmul_ps2(eval_engine_torque(eng, test_rpm), ratio);
                    const float wheel_tq_next = fmul_ps2(eval_engine_torque(eng, next_rpm), next_ratio);
                    if (fcmp_lt(wheel_tq_cur, wheel_tq_next)) {
                        break;
                    }
                    test_rpm = fadd_ps2(test_rpm, kRpmStep);
                    const bool below_redline = fcmp_lt(test_rpm, redline_rpm);
                    shaft_speed = fdiv_ps2(test_rpm, ratio);
                    if (!below_redline) {
                        break;
                    }
                }
            }
            sf(entry + 4, shaft_speed);
        } else {
            sf(entry + 4, kTopGearInf);
        }

        if (g > 0) {
            const float max_speed = fdiv_ps2(redline_rpm, ratio);
            const float prev_upshift = rf(car + 0x418u + static_cast<uint32_t>(g - 1) * 16u);
            const float ref_speed = fcmp_lt(max_speed, prev_upshift) ? max_speed : prev_upshift;
            sf(entry + 12, fmul_ps2(ref_speed, kDownshiftHi));
            sf(entry + 8,  fmul_ps2(ref_speed, kDownshiftLo));
        } else {
            sw(entry + 12, 0u);
            sw(entry + 8,  0u);
        }
    }

    set(2, num_gears << 4);  // exact $v0 delay-slot residue
}

}  // namespace

extern "C" {

void eod_hud_00119888(void)   { diff_run(0x00119888, decomp_00119888, f_00119888_orig); }
void eod_hud_00119F40(void)   { diff_run(0x00119F40, decomp_00119F40, f_00119F40_orig); }
void eod_menu_00270C10(void)  { diff_run(0x00270C10, decomp_00270C10, port_00270C10); }
void eod_cam_001C31A0(void)   { diff_run(0x001C31A0, decomp_001C31A0, f_001C31A0_orig); }
void eod_audio_0023C400(void) { diff_run(0x0023C400, decomp_0023C400, f_0023C400_orig); }
void eod_audio_0023C8D0(void) { diff_run(0x0023C8D0, decomp_0023C8D0, f_0023C8D0_orig); }
void eod_audio_00186DC8(void) { diff_run(0x00186DC8, decomp_00186DC8, f_00186DC8_orig); }

}  // extern "C"
