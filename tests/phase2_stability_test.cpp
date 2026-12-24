// phase2_stability_test.cpp - Automated verification of Phase 2 stability fixes:
//   2.1: Native Plume Classic lock, stale R7 eod.ini migration, Look=Remaster/Modern coercion
//   2.2: VBlank catchup debt cap & post-stall resync (BUG-004)
//   2.5b: Live PS2 minimap wrapper (f_00381D40 / f_00382228) rollover-safe XZ projection
//         and strict bounding-box clamping (BUG-014)
#include "../runtime/core/host_file.h"
#include "core/config.h"
#include "core/cpu.h"
#include "core/memory.h"
#include "kernel/vblank_pacing.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <limits>
#include <string>
#include <vector>

// Symbols from src/hle_hud.cpp
void eod_hud_project_minimap_blip(const float vehicle_pos[3], const float forward[3],
                                  const float up[3], const float ref_pos[3],
                                  float map_radius, float out_dir_xz[2],
                                  float *out_heading_rad, float out_map_xz[2]);
void eod_hud_clamp_minimap_icon(float x0, float y0, float w, float h,
                                float half_size, float &cx, float &cy);
extern "C" void f_00381D40();
extern "C" void f_00382228();

// Minimal EE state & stubs so src/hle_hud.cpp links standalone and executes live wrapper paths
EEState g_ee{};
uint8_t *g_ram = nullptr;
static std::vector<uint8_t> g_test_ram;

int eod_presentation_aspect() { return 0; }
bool battle_driver_is_free_cam() { return false; }
extern "C" void eod_hud_00119888() {}
extern "C" void eod_hud_00119F40() {}
extern "C" void f_0011DC30_orig() {}
extern "C" uint32_t ee_read32_slow(uint32_t) { return 0; }
extern "C" void ee_write32_slow(uint32_t, uint32_t) {}

// Captured observations from f_00381D40_orig / f_00382228_orig during wrapper tests
static float g_seen_fwd_x = 0.0f, g_seen_fwd_z = 0.0f;
static std::vector<std::pair<float, float>> g_seen_blips;
static std::vector<std::pair<float, float>> g_inject_blips;
static float g_inject_half = 9.0f;

extern "C" void f_00382228_orig() {
    g_seen_blips.emplace_back(g_ee.fpr[12].f, g_ee.fpr[13].f);
}

extern "C" void f_00381D40_orig() {
    const uint32_t mat = g_ee.r[5].uw[0];
    uint32_t bx = ee_r32(mat + 24u), bz = ee_r32(mat + 32u);
    std::memcpy(&g_seen_fwd_x, &bx, 4);
    std::memcpy(&g_seen_fwd_z, &bz, 4);
    // Simulate f_00381D40 calling f_00382228 for each car blip
    for (auto [cx, cy] : g_inject_blips) {
        g_ee.fpr[12].f = cx;
        g_ee.fpr[13].f = cy;
        g_ee.fpr[14].f = g_inject_half;
        f_00382228();
    }
}

namespace {
int g_failures = 0;

void check(bool cond, const char *expr, int line) {
    if (!cond) {
        std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
        ++g_failures;
    }
}
#define CHECK(x) check((x), #x, __LINE__)

void write_f32(uint32_t addr, float v) {
    uint32_t b = 0;
    std::memcpy(&b, &v, 4);
    ee_w32(addr, b);
}
float read_f32(uint32_t addr) {
    uint32_t b = ee_r32(addr);
    float v = 0.0f;
    std::memcpy(&v, &b, 4);
    return v;
}

void test_config_classic_lock_and_migration() {
    // 1. Fresh default Config must be Native Plume Classic (never Remaster/Modern)
    Config def;
    CHECK(!def.remaster_engine);
    CHECK(!def.plume_modern);
    CHECK(def.frame_skip);
#ifdef EOD_PLUME
    CHECK(def.native_renderer);
#endif
    CHECK(def.render_scale == 0);  // Phase 4A: auto-derived from active OS resolution height on all platforms

    // 2. Poisoned R7 eod.ini (Look=Remaster, RenderScale=6, FrameSkip=0, Renderer=d3d11, NativeRenderer=0)
    const auto tmp = std::filesystem::temp_directory_path() / "eod_phase2_poisoned.ini";
    {
        std::ofstream f(tmp);
        f << "[Video]\n"
          << "Renderer=d3d11\n"
          << "Look=Remaster\n"
          << "RenderScale=6\n"
          << "FrameSkip=0\n"
          << "NativeRenderer=0\n"
          << "ModernRenderer=1\n";
    }
    Config loaded;
    CHECK(config_load(host_path_utf8(tmp), loaded));
    CHECK(!loaded.remaster_engine);
    CHECK(!loaded.plume_modern);
    CHECK(!loaded.modern_renderer);
    CHECK(loaded.frame_skip);
    CHECK(loaded.render_scale == 0);  // Phase 4A: auto-derived from active resolution (never stuck at 6x)
#ifdef EOD_PLUME
    CHECK(loaded.native_renderer);
    CHECK(loaded.renderer == "vulkan");
#endif

    // 3. Look=Modern also coerces to Classic
    {
        std::ofstream f(tmp);
        f << "[Video]\nLook=Modern\n";
    }
    Config mod;
    CHECK(config_load(host_path_utf8(tmp), mod));
    CHECK(!mod.remaster_engine);
    CHECK(!mod.plume_modern);

    // 4. Legacy Look=Classic with NativeRenderer=0, RenderScale=8, AspectRatio=auto, Renderer=d3d11
    // must STILL migrate to Plume Classic + auto render scale + display aspect + vulkan.
    {
        std::ofstream f(tmp);
        f << "[Video]\n"
          << "Renderer=d3d11\n"
          << "Look=Classic\n"
          << "NativeRenderer=0\n"
          << "RenderScale=8\n"
          << "AspectRatio=auto\n"
          << "ModernRenderer=1\n";
    }
    Config legacy_classic;
    CHECK(config_load(host_path_utf8(tmp), legacy_classic));
    CHECK(!legacy_classic.remaster_engine);
    CHECK(!legacy_classic.plume_modern);
#ifdef EOD_PLUME
    CHECK(!legacy_classic.modern_renderer);
    CHECK(legacy_classic.native_renderer);
    CHECK(legacy_classic.render_scale == 0);
    CHECK(legacy_classic.aspect == "display");
    CHECK(legacy_classic.renderer == "vulkan");
#endif

    // 5. The settings file is the only source: these variables stopped overriding it on 2026-12-13
    {
#ifdef _WIN32
        _putenv_s("EOD_NATIVE", "0");
        _putenv_s("EOD_RENDER_SCALE", "2");
        _putenv_s("EOD_ASPECT", "4:3");
#else
        setenv("EOD_NATIVE", "0", 1);
        setenv("EOD_RENDER_SCALE", "2", 1);
        setenv("EOD_ASPECT", "4:3", 1);
#endif
        Config env_over;
        CHECK(config_load(host_path_utf8(tmp), env_over));
        CHECK(env_over.native_renderer == legacy_classic.native_renderer);
        CHECK(env_over.render_scale == legacy_classic.render_scale);
        CHECK(env_over.aspect == legacy_classic.aspect);
#ifdef _WIN32
        _putenv_s("EOD_NATIVE", "");
        _putenv_s("EOD_RENDER_SCALE", "");
        _putenv_s("EOD_ASPECT", "");
#else
        unsetenv("EOD_NATIVE");
        unsetenv("EOD_RENDER_SCALE");
        unsetenv("EOD_ASPECT");
#endif
    }

    std::error_code ec;
    std::filesystem::remove(tmp, ec);
}

void test_vblank_pacing_debt_cap_and_stall_resync() {
    constexpr uint64_t P = 16683;  // 59.94 Hz NTSC

    // Case 1: Normal steady 60Hz (with ±500us jitter) -> 0 resyncs, 0 bursts, 1.000x speed
    {
        uint64_t next = 1000000;
        uint64_t now = 1000000;
        int resyncs = 0, catchups = 0;
        for (int i = 0; i < 600; ++i) {
            bool r = false;
            bool behind = vblank_schedule_advance(now, P, next, &r);
            if (r) ++resyncs;
            if (behind) ++catchups;
            CHECK(!vblank_resync_after_stall(now + 2000, P, next));
            now = next + (uint64_t)((i % 3) * 150);
        }
        CHECK(resyncs == 0);
        CHECK(catchups == 0);
    }

    // Case 2: Mild 1.5-frame hitch (25ms) -> at most 1 catchup frame (<= 2 back-to-back)
    {
        uint64_t next = 1000000;
        uint64_t now = 1000000 + 25000;
        bool r1 = false, r2 = false;
        bool behind1 = vblank_schedule_advance(now, P, next, &r1);
        CHECK(!r1);
        CHECK(behind1);  // 1 catchup frame allowed
        bool behind2 = vblank_schedule_advance(now, P, next, &r2);
        CHECK(!r2);
        CHECK(!behind2);  // Must sleep now! Never > 2 back-to-back frames.
    }

    // Case 3: Severe 250ms stall BEFORE service_events -> immediate resync, 0 catchup bursts
    {
        uint64_t next = 1000000;
        uint64_t now = 1000000 + 250000;
        bool r = false;
        bool behind = vblank_schedule_advance(now, P, next, &r);
        CHECK(r);
        CHECK(!behind);
        CHECK(next == now + P);
    }

    // Case 4: Severe 300ms stall INSIDE gs_vblank() -> post-GS resync, 0 catchup bursts
    {
        uint64_t next = 1000000;
        uint64_t now = 1000100;
        bool r = false;
        bool behind = vblank_schedule_advance(now, P, next, &r);
        CHECK(!r);
        CHECK(!behind);
        const uint64_t after_gs = now + 300000;
        CHECK(vblank_resync_after_stall(after_gs, P, next));
        CHECK(next == after_gs + P);
    }

    // Case 5: 60-second soak with periodic 150ms stalls -> max consecutive zero-sleep burst <= 2
    {
        uint64_t next = 1000000;
        uint64_t now = 1000000;
        int cur_burst = 0, max_burst = 0;
        for (int frame = 0; frame < 3600; ++frame) {
            bool r = false;
            bool behind = vblank_schedule_advance(now, P, next, &r);
            uint64_t gs_cost = (frame % 300 == 150) ? 150000 : 1500;
            now += gs_cost;
            vblank_resync_after_stall(now, P, next);
            if (next <= now) {
                ++cur_burst;
                if (cur_burst > max_burst) max_burst = cur_burst;
            } else {
                cur_burst = 0;
                now = next;
            }
            (void)behind;
        }
        CHECK(max_burst <= 1);  // At most 1 catchup frame (= <= 2 consecutive frames)
    }
}

void test_live_minimap_wrapper_rollover_and_clamping() {
    g_test_ram.assign(0x20000, 0);
    g_ram = g_test_ram.data();

    const uint32_t mat = 0x10000;
    // Test 1: Pure vertical pitch / rollover (forward = (0, 1, 0), up = (-0.6, 0, -0.8))
    // Native f_00381D40 would compute fx*fx + fz*fz = 0 -> frsqrt(1, 0) = NaN -> BLACK MINIMAP!
    write_f32(mat + 12, -0.6f); write_f32(mat + 16, 0.0f); write_f32(mat + 20, -0.8f);  // up
    write_f32(mat + 24,  0.0f); write_f32(mat + 28, 1.0f); write_f32(mat + 32,  0.0f);  // forward (straight up)
    write_f32(mat + 36, 10.0f); write_f32(mat + 40, 2.0f); write_f32(mat + 44, 20.0f);  // pos

    g_ee.r[5].uw[0] = mat;
    const float x0 = 500.0f, y0 = 380.0f, w = 100.0f, h = 100.0f;
    g_ee.fpr[12].f = x0;
    g_ee.fpr[13].f = y0;
    g_ee.fpr[14].f = w;
    g_ee.fpr[15].f = h;

    g_seen_blips.clear();
    g_inject_half = 9.0f;
    g_inject_blips = {
        {550.0f, 330.0f},  // center (inside)
        {650.0f, 330.0f},  // far right (outside)
        {400.0f, 330.0f},  // far left (outside)
        {550.0f, 450.0f},  // far above top (outside)
        {550.0f, 200.0f},  // far below bottom (outside)
        {std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity()},  // NaN/Inf
    };

    f_00381D40();

    // Verify rollover-safe unit XZ forward was passed to f_00381D40_orig
    CHECK(std::isfinite(g_seen_fwd_x) && std::isfinite(g_seen_fwd_z));
    const float flen = std::sqrt(g_seen_fwd_x * g_seen_fwd_x + g_seen_fwd_z * g_seen_fwd_z);
    CHECK(std::fabs(flen - 1.0f) < 1e-4f);
    // Verify original forward in EE RAM was restored untouched
    CHECK(read_f32(mat + 24) == 0.0f && read_f32(mat + 28) == 1.0f && read_f32(mat + 32) == 0.0f);

    // Verify 100% of car blips were strictly clamped inside [x0 + half, x0 + w - half] x [y0 - h + half, y0 - half]
    CHECK(g_seen_blips.size() == g_inject_blips.size());
    for (auto [cx, cy] : g_seen_blips) {
        CHECK(std::isfinite(cx) && std::isfinite(cy));
        CHECK(cx >= x0 + g_inject_half - 1e-4f && cx <= x0 + w - g_inject_half + 1e-4f);
        CHECK(cy >= (y0 - h) + g_inject_half - 1e-4f && cy <= y0 - g_inject_half + 1e-4f);
    }

    // Test 2: Non-square minimap box (w=120, h=80) -> verifies Y-scaling fix
    float cx = 560.0f, cy = 340.0f + 60.0f;  // native used half_w=60 instead of half_h=40
    eod_hud_clamp_minimap_icon(500.0f, 380.0f, 120.0f, 80.0f, 9.0f, cx, cy);
    CHECK(cx >= 509.0f && cx <= 611.0f);
    CHECK(cy >= 309.0f && cy <= 371.0f);

    g_ram = nullptr;
}
}  // namespace

int main() {
    test_config_classic_lock_and_migration();
    test_vblank_pacing_debt_cap_and_stall_resync();
    test_live_minimap_wrapper_rollover_and_clamping();
    if (g_failures == 0) {
        std::printf("phase2_stability_test: ALL PASS\n");
        return 0;
    }
    std::fprintf(stderr, "phase2_stability_test: %d FAILURES\n", g_failures);
    return 1;
}
