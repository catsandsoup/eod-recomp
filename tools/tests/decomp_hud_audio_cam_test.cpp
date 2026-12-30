// tools/tests/decomp_hud_audio_cam_test.cpp - Bit-exact differential verification
// of all 7 Task T9 HUD/Menu/Camera/Audio/Transmission decompiled functions against
// their real recompiled originals (rec_004.c, rec_022.c, rec_032.c, rec_052.c, rec_061.c)
// via diff_run + exact register/FPR/RAM/call-trace comparison.
#include "core/cpu.h"
#include "core/diff_harness.h"
#include "core/memory.h"
#include "decomp_hud_audio_cam.h"
#include "ee.h"

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

EEState g_ee{};
VUState g_vu0{};
uint8_t *g_ram = nullptr;
uint8_t g_scratchpad[0x4000] = {};
volatile int g_ee_irq_pending = 0;
int g_ee_irq_hold = 0;

static uint8_t s_vu0_mem[0x4000] = {};
static int s_failures = 0;

uint64_t platform_time_us() { return 123456ull; }

struct CallEvent {
    uint32_t fn;
    uint32_t ra;
    uint32_t a0, a1, a2, a3, a4;
    uint32_t f12, f13, f14, f15, f16;
    bool operator==(const CallEvent &o) const {
        return fn == o.fn && ra == o.ra &&
               a0 == o.a0 && a1 == o.a1 && a2 == o.a2 && a3 == o.a3 && a4 == o.a4 &&
               f12 == o.f12 && f13 == o.f13 && f14 == o.f14 && f15 == o.f15 && f16 == o.f16;
    }
};

static std::vector<CallEvent> s_calls_orig;
static std::vector<CallEvent> s_calls_repl;

static void record_call(uint32_t fn, int n_int = 0, int n_flt = 0) {
    CallEvent ev{
        fn,
        g_ee.r[31].uw[0],
        n_int >= 1 ? g_ee.r[4].uw[0] : 0u,
        n_int >= 2 ? g_ee.r[5].uw[0] : 0u,
        n_int >= 3 ? g_ee.r[6].uw[0] : 0u,
        n_int >= 4 ? g_ee.r[7].uw[0] : 0u,
        n_int >= 5 ? g_ee.r[8].uw[0] : 0u,
        n_flt >= 1 ? g_ee.fpr[12].u : 0u,
        n_flt >= 2 ? g_ee.fpr[13].u : 0u,
        n_flt >= 3 ? g_ee.fpr[14].u : 0u,
        n_flt >= 4 ? g_ee.fpr[15].u : 0u,
        n_flt >= 5 ? g_ee.fpr[16].u : 0u,
    };
    if (diff_in_original_side()) s_calls_orig.push_back(ev);
    else s_calls_repl.push_back(ev);
}

static inline void w32(uint32_t a, uint32_t v) { MEM_SW(a, v); }
static inline void wf(uint32_t a, float f) { uint32_t u; std::memcpy(&u, &f, 4); MEM_SW(a, u); }
static inline void wstr(uint32_t a, const char *s) { std::memcpy(g_ram + a, s, std::strlen(s) + 1); }

// Configurable stub parameters (all read-only during a single diff_run pair).
static float    s_blink_time = 0.25f;
static uint32_t s_menu_heap_mark_1 = 0x1000u;
static uint32_t s_menu_heap_mark_2 = 0x1000u;
static int32_t  s_menu_result = 7;
static int32_t  s_cam_suspended = 0;
static uint32_t s_cam_car_ptr = 0x00150000u;
static int32_t  s_cam_override_flag = 0;
static int32_t  s_audio_skip_second_voice = 0;
static int32_t  s_view_count = 2;
static int32_t  s_view_car_ids[4] = {10, 20, 30, 40};
static int32_t  s_num_gears = 4;

// Stateful counters live in guest RAM so diff_run snapshots & restores them identically.
static constexpr uint32_t kStubHeapMarkIdx  = 0x001F0000u;
static constexpr uint32_t kStubVoiceAllocN  = 0x001F0004u;

extern "C" {

void f_00270C10_orig(void);
void port_00270C10(void) { f_00270C10_orig(); }

uint8_t ee_read8_slow(uint32_t a) { return a < EE_RAM_SIZE ? g_ram[a] : 0; }
void ee_write8_slow(uint32_t a, uint8_t v) { if (a < EE_RAM_SIZE) g_ram[a] = v; }
uint16_t ee_read16_slow(uint32_t a) { std::fprintf(stderr, "ee_read16_slow(%08x)\n", a); std::abort(); }
void ee_write16_slow(uint32_t a, uint16_t v) { std::fprintf(stderr, "ee_write16_slow(%08x,%04x)\n", a, v); std::abort(); }
uint32_t ee_read32_slow(uint32_t a) { std::fprintf(stderr, "ee_read32_slow(%08x)\n", a); std::abort(); }
void ee_write32_slow(uint32_t a, uint32_t v) { std::fprintf(stderr, "ee_write32_slow(%08x,%08x)\n", a, v); std::abort(); }
uint64_t ee_read64_slow(uint32_t a) { std::fprintf(stderr, "ee_read64_slow(%08x)\n", a); std::abort(); }
void ee_write64_slow(uint32_t a, uint64_t v) { std::fprintf(stderr, "ee_write64_slow(%08x,%016llx)\n", a, (unsigned long long)v); std::abort(); }
void ee_jump(uint32_t t) { std::fprintf(stderr, "unexpected ee_jump(%08x)\n", t); std::abort(); }
void ee_irq_check(void) {}
void ee_check_irq(void) {}
void ee_service_interrupts(void) {}

// ---- HUD callee stubs ----
void f_0011DA90(void) { record_call(0x0011DA90); g_ee.fpr[0].f = 18.0f; }
void f_0011DBC0(void) { record_call(0x0011DBC0); g_ee.fpr[0].f = 400.0f; }
void f_0011DC90(void) { record_call(0x0011DC90, 1); g_ee.fpr[0].f = 390.0f - (float)g_ee.r[4].sw[0] * 10.0f; }
void f_0011DBE0(void) { record_call(0x0011DBE0); g_ee.fpr[0].f = 32.0f; }
void f_0011DC50(void) { record_call(0x0011DC50, 1); g_ee.fpr[0].f = 40.0f + (float)g_ee.r[4].sw[0] * 4.0f; }
void f_0011DC30(void) { record_call(0x0011DC30, 1); g_ee.fpr[0].f = 600.0f - (float)g_ee.r[4].sw[0] * 4.0f; }
void f_0011DBB0(void) { record_call(0x0011DBB0); g_ee.fpr[0].f = 60.0f; }
void f_0011DC70(void) { record_call(0x0011DC70, 1); g_ee.fpr[0].f = 70.0f + (float)g_ee.r[4].sw[0] * 8.0f; }
void f_0029DD80(void) {
    record_call(0x0029DD80, 2);
    g_ee.fpr[0].f = 80.0f + (float)(g_ee.r[5].uw[0] & 0xF) * 6.0f;
}
void f_0029DC50(void) {
    record_call(0x0029DC50, 2);
    g_ee.fpr[0].f = 22.0f + (float)(g_ee.r[5].uw[0] & 0x7) * 2.0f;
}
void f_0011C278(void) { record_call(0x0011C278, 1, 4); }
void f_00119780(void) {
    record_call(0x00119780, 1);
    g_ee.r[2].sd[0] = (int32_t)(0xFF102030u + g_ee.r[4].uw[0] * 0x101u);
}
void f_001197E0(void) {
    record_call(0x001197E0, 1);
    g_ee.r[2].sd[0] = (int32_t)(0xFF405060u + g_ee.r[4].uw[0] * 0x101u);
}
void f_0011E8C0(void) {
    record_call(0x0011E8C0, 1, 1);
    const char *s = reinterpret_cast<const char *>(g_ram + g_ee.r[4].uw[0]);
    g_ee.fpr[0].f = (float)std::strlen(s) * 9.5f;
}
void f_0011B960(void) { record_call(0x0011B960, 5, 3); }
void f_0011D750(void) {
    record_call(0x0011D750, 2);
    std::snprintf(reinterpret_cast<char *>(g_ram + g_ee.r[5].uw[0]), 16, "%dst", g_ee.r[4].sw[0]);
}
void f_002E2850(void) {
    record_call(0x002E2850, 2);
    std::snprintf(reinterpret_cast<char *>(g_ram + g_ee.r[5].uw[0]), 16, "$%d", g_ee.r[4].sw[0]);
}
void f_002114D0(void) { record_call(0x002114D0); g_ee.fpr[0].f = s_blink_time; }
void f_0039C750(void) {
    record_call(0x0039C750, 0, 2);
    g_ee.fpr[0].f = std::fmod(g_ee.fpr[12].f, g_ee.fpr[13].f);
}
void f_001194C0(void) { record_call(0x001194C0, 2, 2); }
void f_00119620(void) { record_call(0x00119620, 2, 2); }
void f_0029B2D0(void) { record_call(0x0029B2D0, 2, 1); g_ee.fpr[0].f = 42.5f; }
void f_0011C730(void) { record_call(0x0011C730, 2, 4); }
void f_0029CA40(void) { record_call(0x0029CA40, 2, 3); }
void f_0029E138(void) { record_call(0x0029E138, 3, 5); g_ee.r[2].sd[0] = 0x1234; }
void f_003A7068(void) {
    record_call(0x003A7068, 3);
    char *dst = reinterpret_cast<char *>(g_ram + g_ee.r[4].uw[0]);
    const char *fmt = reinterpret_cast<const char *>(g_ram + g_ee.r[5].uw[0]);
    const int n = std::snprintf(dst, 32, fmt, g_ee.r[6].sw[0]);
    g_ee.r[2].sd[0] = n;
}

// ---- MenuRun callee stubs ----
void f_0012EA98(void) {
    record_call(0x0012EA98);
    uint32_t idx = MEM_LW(kStubHeapMarkIdx);
    MEM_SW(kStubHeapMarkIdx, idx + 1u);
    g_ee.r[2].sd[0] = static_cast<int32_t>(idx == 0u ? s_menu_heap_mark_1 : s_menu_heap_mark_2);
}
void f_00270430(void) {
    record_call(0x00270430, 5);
    MEM_SW(g_ee.r[4].uw[0], 0x00180000u);  // out ui_obj
}
void f_00331BE0(void) { record_call(0x00331BE0); }
void f_0033C150(void) { record_call(0x0033C150); }
void f_0027E328(void) { record_call(0x0027E328, 2); }
void f_00278F98(void) { record_call(0x00278F98, 2); }
void f_002789B8(void) { record_call(0x002789B8, 1); g_ee.r[2].sd[0] = s_menu_result; }
void f_0027B8F8(void) { record_call(0x0027B8F8, 1); }
void f_0026D568(void) { record_call(0x0026D568, 1); }
void f_00331E48(void) {
    const char *fmt = reinterpret_cast<const char *>(g_ram + g_ee.r[4].uw[0]);
    int n_args = 1;
    for (const char *p = fmt; *p; ++p) {
        if (*p == '%') ++n_args;
    }
    record_call(0x00331E48, n_args);
}

// ---- CameraDirectorUpdate callee stubs ----
void f_001E9E78(void) { record_call(0x001E9E78); g_ee.r[2].sd[0] = s_cam_suspended; }
void f_001D4B10(void) { record_call(0x001D4B10, 1); g_ee.r[2].sd[0] = 0x00140000; }
void f_00179A08(void) { record_call(0x00179A08, 1); g_ee.r[2].sd[0] = static_cast<int32_t>(s_cam_car_ptr); }
void f_001D10C0(void) {
    record_call(0x001D10C0, 3);
    MEM_SW(g_ee.r[5].uw[0], static_cast<uint32_t>(s_cam_override_flag));
}
void f_001D0A98(void) { record_call(0x001D0A98, 1); }
void f_00237780(void) { record_call(0x00237780, 2); }

// ---- Audio & Transmission callee stubs ----
void f_0012E870(void) { record_call(0x0012E870, 2); g_ee.r[2].sd[0] = 0x00160000; }
void f_00134DD0(void) { record_call(0x00134DD0, 1); g_ee.r[2].sd[0] = 0x00170000; }
void f_00134D60(void) { record_call(0x00134D60, 1); }
void f_003A5FD0(void) {
    record_call(0x003A5FD0, 3);
    std::memset(g_ram + g_ee.r[4].uw[0], g_ee.r[5].sw[0] & 0xFF, g_ee.r[6].uw[0]);
    g_ee.r[2].sd[0] = g_ee.r[4].sw[0];
}
void f_003A7648(void) {
    record_call(0x003A7648, 2);
    const char *a = reinterpret_cast<const char *>(g_ram + g_ee.r[4].uw[0]);
    const char *b = reinterpret_cast<const char *>(g_ram + g_ee.r[5].uw[0]);
    g_ee.r[2].sd[0] = std::strcmp(a, b);
}
void f_003A72D8(void) {
    record_call(0x003A72D8, 2);
    const char *a = reinterpret_cast<const char *>(g_ram + g_ee.r[4].uw[0]);
    const char *b = reinterpret_cast<const char *>(g_ram + g_ee.r[5].uw[0]);
    g_ee.r[2].sd[0] = std::strcmp(a, b);
}
void f_00238440(void) {
    record_call(0x00238440, 4);
    uint32_t n = MEM_LW(kStubVoiceAllocN);
    MEM_SW(kStubVoiceAllocN, n + 1u);
    if (s_audio_skip_second_voice && n == 1u) {
        g_ee.r[2].sd[0] = 0;
    } else {
        g_ee.r[2].sd[0] = static_cast<int32_t>(0x00168000u + n * 0x100u);
    }
}
void f_00178DA0(void) { record_call(0x00178DA0); g_ee.r[2].sd[0] = s_view_count; }
void f_001D3F98(void) {
    record_call(0x001D3F98, 1);
    const uint32_t v = g_ee.r[4].uw[0];
    g_ee.r[2].sd[0] = (v < 4u) ? s_view_car_ids[v] : -1;
}

// Virtual method dispatcher for mock ValTree & GarSection objects used by 0x0023C400 & 0x00186DC8.
void ee_call(uint32_t target) {
    switch (target) {
    case 0x00500010u:  // eng_sec::GetString("engine_sound", default)
        record_call(target, 3, 0);
        g_ee.r[2].sd[0] = 0x00175000;
        break;
    case 0x00500020u:  // val_root::GetChildByName("global")
        record_call(target, 2, 0);
        g_ee.r[2].sd[0] = 0x00171000;
        break;
    case 0x00500030u: {  // val_root::GetChildByIndex(idx)
        record_call(target, 2, 0);
        const int32_t idx = g_ee.r[5].sw[0];
        if (idx == 0) g_ee.r[2].sd[0] = 0x00172000;       // "global" (skipped by strcmp != "sample")
        else if (idx == 1) g_ee.r[2].sd[0] = 0x00172100;  // "sample" #0
        else if (idx == 2) g_ee.r[2].sd[0] = 0x00172200;  // "sample" #1
        else g_ee.r[2].sd[0] = 0;
        break;
    }
    case 0x00500040u: {  // sec::GetName()
        record_call(target, 1, 0);
        const uint32_t sec = g_ee.r[4].uw[0];
        g_ee.r[2].sd[0] = (sec == 0x00172000u) ? 0x0040A618 : 0x0040A640;  // "global" vs "sample"
        break;
    }
    case 0x00500050u:  // sec::GetString("sound")
        record_call(target, 2, 0);
        g_ee.r[2].sd[0] = 0x00175040;
        break;
    case 0x00500060u:  // sec::GetSubSection("throttle" / "rpm")
        record_call(target, 2, 0);
        g_ee.r[2].sd[0] = (g_ee.r[5].uw[0] == 0x0040A668u) ? 0x00173000 : 0x00173100;
        break;
    case 0x00500070u: {  // sec::GetFloat(key, def)
        record_call(target, 2, 1);
        const char *k = reinterpret_cast<const char *>(g_ram + g_ee.r[5].uw[0]);
        if (std::strcmp(k, "rpm_factor") == 0) g_ee.fpr[0].f = 1.15f;
        else if (std::strcmp(k, "t1") == 0) g_ee.fpr[0].f = (g_ee.r[4].uw[0] == 0x00173000u) ? 0.0f : 1000.0f;
        else if (std::strcmp(k, "t2") == 0) g_ee.fpr[0].f = (g_ee.r[4].uw[0] == 0x00173000u) ? 0.2f : 2000.0f;
        else if (std::strcmp(k, "t3") == 0) g_ee.fpr[0].f = (g_ee.r[4].uw[0] == 0x00173000u) ? 0.8f : 5000.0f;
        else if (std::strcmp(k, "t4") == 0) g_ee.fpr[0].f = (g_ee.r[4].uw[0] == 0x00173000u) ? 1.0f : 6500.0f;
        else if (std::strcmp(k, "gain") == 0) g_ee.fpr[0].f = 0.85f;
        else g_ee.fpr[0].f = g_ee.fpr[12].f;  // gear ratio default
        break;
    }
    case 0x00500080u: {  // sec::GetFloatRequired(key)
        record_call(target, 2, 0);
        const char *k = reinterpret_cast<const char *>(g_ram + g_ee.r[5].uw[0]);
        if (std::strcmp(k, "focus_volume") == 0) g_ee.fpr[0].f = 0.92f;
        else if (std::strcmp(k, "sample_rpm") == 0) g_ee.fpr[0].f = 3200.0f;
        else g_ee.fpr[0].f = 1.0f;
        break;
    }
    case 0x00500090u:  // track_sec::GetString("track_type", "Oval")
        record_call(target, 3, 0);
        g_ee.r[2].sd[0] = 0x003F9DD8;  // "Oval"
        break;
    case 0x005000A0u:  // trans_sec::GetInt("num_gears")
        record_call(target, 2, 0);
        g_ee.r[2].sd[0] = s_num_gears;
        break;
    default:
        std::fprintf(stderr, "unexpected ee_call(%08x)\n", target);
        std::abort();
    }
}

}  // extern "C"

static void init_rodata() {
    // Jump tables from SLUS_209.10 rodata (used by f_00119888_orig & f_00119F40_orig).
    const uint32_t left_jt[9] = {
        0x00119A88u, 0x00119AB0u, 0x00119B30u, 0x00119BF0u, 0x00119C50u,
        0x00119D68u, 0x00119CF0u, 0x00119D68u, 0x00119D90u,
    };
    for (uint32_t i = 0; i < 9; ++i) w32(0x003EE510u + i * 4u, left_jt[i]);

    const uint32_t right_jt[10] = {
        0x0011A134u, 0x0011A15Cu, 0x0011A1DCu, 0x0011A29Cu, 0x0011A2FCu,
        0x0011A39Cu, 0x0011A3ACu, 0x0011A424u, 0x0011A44Cu, 0x0011A46Cu,
    };
    for (uint32_t i = 0; i < 10; ++i) w32(0x003EE540u + i * 4u, right_jt[i]);

    // Strings
    wstr(0x003EE4C0u, "%s");
    wstr(0x003EE4E8u, "000");
    wstr(0x003EE4F0u, "%d");
    wstr(0x003EE4F8u, "000 ");
    wstr(0x003EE500u, "%d/%d");
    wstr(0x004102E8u, "UIDoMappedDialog overlap %s, %d != %d");
    wstr(0x0040A760u, "eng_snd");
    wstr(0x0040A608u, "engine_sound");
    wstr(0x0040A618u, "global");
    wstr(0x0040A620u, "rpm_factor");
    wstr(0x0040A630u, "focus_volume");
    wstr(0x0040A640u, "sample");
    wstr(0x0040A648u, "sound");
    wstr(0x0040A650u, "engsnd: skipping %s");
    wstr(0x0040A668u, "throttle");
    wstr(0x0040A678u, "rpm");
    wstr(0x0040A680u, "sample_rpm");
    wstr(0x0040A5E0u, "t1");
    wstr(0x0040A5E8u, "t2");
    wstr(0x0040A5F0u, "t3");
    wstr(0x0040A5F8u, "t4");
    wstr(0x0040A600u, "gain");
    wstr(0x003F9DC8u, "track_type");
    wstr(0x003F9DD8u, "Oval");
    wstr(0x003F9DE0u, "Road Course");
    wstr(0x003F9DF0u, "num_gears");
    wstr(0x003F9E18u, "g%d");

    // Default gear ratios
    const uint32_t def_ratios[6] = {
        0x40733333u, 0x400ccccdu, 0x3fd33333u, 0x3f933333u, 0x3f666666u, 0x3f59999au,
    };
    for (uint32_t i = 0; i < 6; ++i) w32(0x003F9E00u + i * 4u, def_ratios[i]);

    // HUD sprite pair table (kinds 0..10)
    for (uint32_t k = 0; k <= 10; ++k) {
        w32(0x003C41C0u + k * 12u + 4u, 1u + k);
        w32(0x003C41C0u + k * 12u + 8u, 20u + k);
    }
    w32(0x003C41A0u, 0x001A0000u);  // font obj
    w32(0x003C4254u, 0x001A0100u);  // icon tex
    w32(0x003DC978u, 640u);         // screen width
    w32(0x00438058u, 0xFF00AAFFu);  // bar marker color
}

static void reset_ee(uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0) {
    std::memset(&g_ee, 0, sizeof(g_ee));
    g_ee.r[29].ud[0] = EE_RAM_SIZE - 0x10000u;
    g_ee.r[31].ud[0] = 0x00123450u;
    g_ee.r[4].sd[0] = static_cast<int32_t>(a0);
    g_ee.r[5].sd[0] = static_cast<int32_t>(a1);
    g_ee.r[6].sd[0] = static_cast<int32_t>(a2);
    g_ee.r[7].sd[0] = static_cast<int32_t>(a3);
    s_calls_orig.clear();
    s_calls_repl.clear();
}

static void run_case(const char *label, void (*fn)(void)) {
    fn();
    if (s_calls_orig != s_calls_repl) {
        std::fprintf(stderr, "FAIL [%s]: call trace mismatch (orig=%zu repl=%zu)\n",
                     label, s_calls_orig.size(), s_calls_repl.size());
        const size_t n = s_calls_orig.size() < s_calls_repl.size() ? s_calls_orig.size() : s_calls_repl.size();
        for (size_t i = 0; i < n; ++i) {
            if (!(s_calls_orig[i] == s_calls_repl[i])) {
                const auto &o = s_calls_orig[i], &r = s_calls_repl[i];
                std::fprintf(stderr, "  idx=%zu orig(fn=%08x ra=%08x a=%08x,%08x,%08x,%08x f=%08x) repl(fn=%08x ra=%08x a=%08x,%08x,%08x,%08x f=%08x)\n",
                             i, o.fn, o.ra, o.a0, o.a1, o.a2, o.a3, o.f12,
                             r.fn, r.ra, r.a0, r.a1, r.a2, r.a3, r.f12);
                break;
            }
        }
        ++s_failures;
    }
}

int main() {
    std::vector<uint8_t> ram(EE_RAM_SIZE, 0);
    g_ram = ram.data();
    g_vu0.mem = s_vu0_mem;
    g_vu0.mem_mask = sizeof(s_vu0_mem) - 1;
    init_rodata();

    // 1. 0x00119888 HudDrawLeftRaceRows: count=0 + all 9 row kinds (wide=0/1, vp=-1/0, blink on/off, case3 fmt 4/5/6)
    w32(0x003C4370u, 0x001B0000u);
    w32(0x003C45F8u, 0u);
    reset_ee(0);
    run_case("119888_empty", eod_hud_00119888);

    for (int pass = 0; pass < 3; ++pass) {
        w32(0x003C4374u, pass == 1 ? 1u : 0u);  // wide_extra_flag
        s_blink_time = (pass == 2) ? 0.05f : 0.25f;
        const int kinds[10] = {1, 2, 3, 3, 3, 4, 5, 6, 7, 9};
        w32(0x003C45F8u, 10u);
        for (int i = 0; i < 10; ++i) {
            const uint32_t row = 0x003C4378u + static_cast<uint32_t>(i) * 0x40u;
            wstr(row, "ROW");
            w32(row + 44, static_cast<uint32_t>(i + 1));
            w32(row + 48, i == 2 ? 5u : (i == 3 ? 6u : 4u));
            w32(row + 52, 65u);
            w32(row + 56, static_cast<uint32_t>(pass == 2 && i == 7 ? 8 : kinds[i]));
            wf(row + 60, 0.1f * (float)(i + 1));
        }
        reset_ee(pass == 0 ? 0xFFFFFFFFu : static_cast<uint32_t>(pass - 1));
        run_case("119888_all_cases", eod_hud_00119888);
    }

    // 2. 0x00119F40 HudDrawRightSpeedRows: count=0 + all 10 row kinds (wide=0/1, vp=-1/0, icon>=0/<0)
    w32(0x003C4600u, 0x001B1000u);
    w32(0x003C4888u, 0u);
    reset_ee(0);
    run_case("119F40_empty", eod_hud_00119F40);

    for (int pass = 0; pass < 3; ++pass) {
        w32(0x003C4604u, pass == 1 ? 1u : 0u);
        s_blink_time = (pass == 2) ? 0.05f : 0.30f;
        const int kinds[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
        w32(0x003C4888u, 10u);
        for (int i = 0; i < 10; ++i) {
            const uint32_t row = 0x003C4608u + static_cast<uint32_t>(i) * 0x40u;
            wstr(row, "SPD");
            w32(row + 44, static_cast<uint32_t>(i + 2));
            w32(row + 48, (i == 2) ? (pass == 0 ? 5u : 6u) : (i == 9 && pass == 2 ? 0xFFFFFFFFu : 3u));
            w32(row + 52, 72u);
            w32(row + 56, static_cast<uint32_t>(kinds[i]));
            wf(row + 60, 0.08f * (float)(i + 1));
        }
        reset_ee(pass == 0 ? 0xFFFFFFFFu : static_cast<uint32_t>(pass - 1));
        run_case("119F40_all_cases", eod_hud_00119F40);
    }

    // 3. 0x00270C10 MenuRun: clean heap mark + heap overlap warning path
    w32(0x00190000u, 0x00190040u);  // desc->name
    wstr(0x00190040u, "test.lyt");
    w32(0x00190008u, 0x42u);        // desc->menu_id
    w32(0x004A1838u, 0x11u);        // prev active menu
    w32(0x004A1848u, 0x99u);
    for (int overlap = 0; overlap < 2; ++overlap) {
        w32(kStubHeapMarkIdx, 0u);
        s_menu_heap_mark_1 = 0x1000u;
        s_menu_heap_mark_2 = overlap ? 0x1040u : 0x1000u;
        s_menu_result = overlap ? -2 : 4;
        reset_ee(0x00190000u, 11, 22, 33);
        run_case(overlap ? "270C10_overlap" : "270C10_clean", eod_menu_00270C10);
    }

    // 4. 0x001C31A0 CameraDirectorUpdate: suspended, car=null, car!=null + clamp mode + override + crash orbit
    for (int mode = 0; mode < 4; ++mode) {
        const uint32_t dir = 0x00140000u;
        const uint32_t car = 0x00150000u;
        const uint32_t out = 0x00158000u;
        std::memset(g_ram + dir, 0, 0x200);
        std::memset(g_ram + out, 0, 0x80);
        w32(dir + 16, mode == 2 ? 40u : 3u);  // >= 32 clamps to 4
        w32(dir + 24, 0x55u);
        w32(dir + 32, 2u);
        w32(dir + 268, 0x77u);
        w32(dir + 272, 0x88u);
        MEM_SH(dir + 436, 0x1234u);
        for (uint32_t i = 0; i < 12; ++i) wf(dir + 0x54u + i * 4u, 1.0f + (float)i * 0.25f);
        w32(car + 7072, 0xABCDu);
        MEM_SH(car + 148, 0x5678u);

        s_cam_suspended = (mode == 0) ? 1 : 0;
        s_cam_car_ptr = (mode == 1) ? 0u : car;
        s_cam_override_flag = (mode == 3) ? 1 : 0;
        wf(0x0048D288u, 0.5f);
        wf(0x0048D280u, (mode == 3) ? 1.25f : 0.0f);

        reset_ee(out, 0);
        run_case("1C31A0_case", eod_cam_001C31A0);
    }

    // 5. 0x0023C400 CarAudioLoadVal: normal 2 voices + voice-skip path
    {
        const uint32_t car = 0x00150000u;
        const uint32_t car_data = 0x00154000u;
        const uint32_t eng_sec = 0x00154100u;
        const uint32_t vtbl_eng = 0x00154200u;
        const uint32_t vtbl_root = 0x00154300u;
        const uint32_t vtbl_sec = 0x00154400u;

        w32(car + 604, car_data);
        w32(car + 476, 7u);
        w32(car_data + 4, eng_sec);
        w32(eng_sec, vtbl_eng);
        w32(vtbl_eng + 24, 0x00500010u);
        w32(0x003D2298u, 0x00175000u);

        w32(0x00170000u, vtbl_root);
        w32(vtbl_root + 8, 0x00500020u);
        w32(vtbl_root + 12, 0x00500030u);

        for (uint32_t a : {0x00171000u, 0x00172000u, 0x00172100u, 0x00172200u, 0x00173000u, 0x00173100u}) {
            w32(a, vtbl_sec);
        }
        w32(vtbl_sec + 8,  0x00500040u);
        w32(vtbl_sec + 20, 0x00500050u);
        w32(vtbl_sec + 36, 0x00500080u);
        w32(vtbl_sec + 40, 0x00500070u);
        w32(vtbl_sec + 84, 0x00500060u);
        wstr(0x00175000u, "eng.val");
        wstr(0x00175040u, "loop.sfx");

        for (int skip = 0; skip < 2; ++skip) {
            w32(kStubVoiceAllocN, 0u);
            s_audio_skip_second_voice = skip;
            reset_ee(car);
            run_case(skip ? "23C400_skip" : "23C400_full", eod_audio_0023C400);
        }
    }

    // 6. 0x0023C8D0 CarAudioMixFrame: 0 voices, focused, unfocused, silenced, slew-clamp
    {
        const uint32_t eng_snd = 0x00160000u;
        const uint32_t car = 0x00150000u;
        w32(eng_snd + 320, car);
        wf(eng_snd + 324, 1.0f);
        wf(eng_snd + 328, 0.9f);
        wf(eng_snd + 332, 1.0f);

        // 0 voices early exit
        w32(eng_snd + 316, 0u);
        w32(car + 476, 10u);
        wf(car + 7008, 3000.0f);
        wf(car + 7044, 0.5f);
        reset_ee(eng_snd, 0);
        run_case("23C8D0_zero", eod_audio_0023C8D0);

        // 2 voices across focused/unfocused/silenced + rising/plateau/falling envelopes
        w32(eng_snd + 316, 2u);
        for (uint32_t i = 0; i < 2; ++i) {
            const uint32_t slot = eng_snd + 4u + i * 0x34u;
            const uint32_t voice = 0x00168000u + i * 0x100u;
            w32(slot + 0, voice);
            wf(slot + 4, 1.0f / 3200.0f);
            wf(slot + 8, 2000.0f);   // rpm t2
            wf(slot + 12, 4500.0f);  // rpm t3
            wf(slot + 16, 1.0f / 1000.0f);
            wf(slot + 20, 1.0f / 1500.0f);
            wf(slot + 24, 1.0f);
            wf(slot + 28, 0.2f);     // throttle t2
            wf(slot + 32, 0.8f);     // throttle t3
            wf(slot + 36, 5.0f);
            wf(slot + 40, 5.0f);
            wf(slot + 44, 0.9f);
            wf(slot + 48, i == 0 ? 0.0f : 0.9f);
            wf(voice + 0, 0.5f);
            wf(voice + 4, 0.1f);
        }
        const float rpms[4] = {1500.0f, 3200.0f, 5200.0f, 3200.0f};
        const float throts[4] = {0.1f, 0.5f, 0.9f, 0.5f};
        const uint32_t ids[4] = {10u, 99u, 20u, 10u};
        const uint32_t sils[4] = {0u, 0u, 0u, 1u};
        for (int c = 0; c < 4; ++c) {
            w32(car + 476, ids[c]);
            wf(car + 7008, rpms[c]);
            wf(car + 7044, throts[c]);
            reset_ee(eng_snd, sils[c]);
            run_case("23C8D0_mix", eod_audio_0023C8D0);
        }
    }

    // 7. 0x00186DC8 CarBuildTransmission: 0 gears, low redline (<3500), 4 gears with torque crossover
    {
        const uint32_t car = 0x00150000u;
        const uint32_t car_data = 0x00154000u;
        const uint32_t track_sec = 0x00154500u;
        const uint32_t trans_sec = 0x00154600u;
        const uint32_t vtbl_trk = 0x00154700u;
        const uint32_t vtbl_trn = 0x00154800u;
        w32(car + 604, car_data);
        w32(car_data + 24, track_sec);
        w32(car_data + 8, trans_sec);
        w32(track_sec, vtbl_trk);
        w32(vtbl_trk + 24, 0x00500090u);
        w32(trans_sec, vtbl_trn);
        w32(vtbl_trn + 28, 0x005000A0u);
        w32(vtbl_trn + 40, 0x00500070u);

        // Engine torque curve at car + 0x3D8 (984)
        const uint32_t eng = car + 0x3D8u;
        wf(eng + 0,  -0.000015f);  // a_hi
        wf(eng + 4,   0.12f);      // b_hi
        wf(eng + 8,   180.0f);     // c_hi
        wf(eng + 12, -0.00001f);   // a_lo
        wf(eng + 16,  0.10f);      // b_lo
        wf(eng + 20,  150.0f);     // c_lo
        wf(eng + 24,  0.008f);     // drag_coeff
        wf(eng + 28,  5800.0f);    // rev_limit_start
        wf(eng + 32,  0.25f);      // rev_limit_slope
        wf(eng + 36,  20.0f);      // rev_limit_min
        wf(eng + 40,  4200.0f);    // split_rpm

        const int gear_counts[3] = {0, 4, 5};
        const float redlines[3] = {6200.0f, 3200.0f, 6500.0f};
        for (int c = 0; c < 3; ++c) {
            s_num_gears = gear_counts[c];
            wf(car + 1032, redlines[c]);
            reset_ee(car);
            run_case("186DC8_trans", eod_audio_00186DC8);
        }
    }

    diff_report();
    if (s_failures != 0) {
        std::fprintf(stderr, "DecompHudAudioCam FAILED (%d failures)\n", s_failures);
        return 1;
    }
    std::printf("DecompHudAudioCam PASSED (all 7 functions bit-exact)\n");
    return 0;
}
