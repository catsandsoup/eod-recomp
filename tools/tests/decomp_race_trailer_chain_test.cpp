// tools/tests/decomp_race_trailer_chain_test.cpp - Bit-exact differential verification
// of all 42 Wave-3 RaceMaster (FootballMaster / DemoDerbyMaster), TrailerMaster,
// Spring-Damper Tether, TrailerCar Chain/Hitch Detach/Reglue, and 0x002149E8
// functions against their recompiled SLUS_209.10 originals via diff_run + exact
// register, guest-RAM, and callee-trace verification.
#include "battle_layout.h"
#include "core/cpu.h"
#include "core/diff_harness.h"
#include "core/log.h"
#include "core/memory.h"
#include "decomp_race_trailer_chain.h"
#include "event_contract.h"
#include "ee.h"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
namespace netplay_towed { bool may_break(uint32_t) { return true; } }   // no online race here

EEState g_ee{};
VUState g_vu0{};
uint8_t *g_ram = nullptr;
uint8_t g_scratchpad[0x4000] = {};
volatile int g_ee_irq_pending = 0;
int g_ee_irq_hold = 0;

static uint8_t s_vu0_mem[0x4000] = {};
static int s_failures = 0;
static int s_cases = 0;

uint64_t platform_time_us() { return 123456ull; }
void log_write(LogCat, const char *, ...) {}

struct CallEvent {
    uint32_t fn;
    uint32_t ra;
    uint32_t a0;
    uint32_t a1;
    uint32_t a2;
    uint32_t a3;
    uint32_t t0;
    uint32_t f12;
    uint32_t f13;
    int argc;
    int fargc;

    bool operator==(const CallEvent &o) const {
        if (fn != o.fn || ra != o.ra || argc != o.argc || fargc != o.fargc) return false;
        if (argc >= 1 && a0 != o.a0) return false;
        if (argc >= 2 && a1 != o.a1) return false;
        if (argc >= 3 && a2 != o.a2) return false;
        if (argc >= 4 && a3 != o.a3) return false;
        if (argc >= 5 && t0 != o.t0) return false;
        if (fargc >= 1 && f12 != o.f12) return false;
        if (fargc >= 2 && f13 != o.f13) return false;
        return true;
    }
};

static std::vector<CallEvent> s_orig_calls;
static std::vector<CallEvent> s_new_calls;

// Configurable test state for deterministic stubs (reset inside verify_exact)
static uint32_t s_heap_orig = 0x00520000u;
static uint32_t s_heap_new = 0x00520000u;
static uint32_t s_car_base = 0x00500000u;
static uint32_t s_car_stride = 0x2000u;
static uint32_t s_lap_finish_mask = 0u;
static uint32_t s_is_chain_mode = 0u;
static uint32_t s_session_desc_addr = 0x00580000u;
static uint32_t s_eve_has_events = 1u;
static uint32_t s_fb_zone_ret = 0u;
static uint32_t s_fb_bound_ret = 0u;

static uint32_t stub_alloc(uint32_t sz) {
    const uint32_t aligned = (sz + 15u) & ~15u;
    const uint32_t step = aligned ? aligned : 16u;
    uint32_t &cur = diff_in_original_side() ? s_heap_orig : s_heap_new;
    const uint32_t ptr = cur;
    cur += step;
    if (diff_in_original_side() && s_heap_new < s_heap_orig) {
        // Keep top-level direct orig() call advancing cleanly too
    }
    std::memset(g_ram + ptr, 0, step);
    return ptr;
}

static void call_arity(uint32_t fn, int &argc, int &fargc) {
    argc = 1;
    fargc = 0;
    switch (fn) {
        case 0x00120C50u: case 0x00143BA8u: case 0x00176768u: case 0x00187210u:
        case 0x001DA5D8u: case 0x00600200u:
            argc = 0; break;
        case 0x0012E7D0u: case 0x0012E870u: case 0x00151958u: case 0x00151408u:
        case 0x00151700u: case 0x00238630u: case 0x00141660u: case 0x002018E0u:
        case 0x00144730u: case 0x00151930u: case 0x001448D8u: case 0x001DA9C8u:
        case 0x00141B08u: case 0x0011C7B0u: case 0x0017AD98u: case 0x0017D770u:
        case 0x0017B708u: case 0x0017D860u: case 0x00185470u: case 0x00206908u:
        case 0x00206B60u:
        case 0x0034CB98u: case 0x002140E0u: case 0x00600110u: case 0x00600300u:
        case 0x00600400u: case 0x00600500u:
            argc = 2; break;
        case 0x00151768u: case 0x00144878u: case 0x00201368u: case 0x003A5FD0u:
        case 0x00177328u: case 0x00205BD8u: case 0x00331E48u: case 0x00600100u:
            argc = 3; break;
        case 0x001511F0u:
            argc = 5; break;
        case 0x0011DF78u:
            argc = 4; fargc = 1; break;
        case 0x0018AA80u:
            argc = 1; fargc = 1; break;
        default:
            break;
    }
    if (fn == 0x0017AD98u || fn == 0x0017D770u || fn == 0x0017B708u) argc = 3;
    if (fn == 0x00331E48u) argc = 1; // printf variadic: compare fmt ptr
}

static void record_call(uint32_t fn) {
    CallEvent ev{};
    ev.fn = fn;
    ev.ra = g_ee.r[31].uw[0];
    ev.a0 = g_ee.r[4].uw[0];
    ev.a1 = g_ee.r[5].uw[0];
    ev.a2 = g_ee.r[6].uw[0];
    ev.a3 = g_ee.r[7].uw[0];
    ev.t0 = g_ee.r[8].uw[0];
    ev.f12 = g_ee.fpr[12].u;
    ev.f13 = g_ee.fpr[13].u;
    call_arity(fn, ev.argc, ev.fargc);
    if (diff_in_original_side()) {
        s_orig_calls.push_back(ev);
    } else {
        s_new_calls.push_back(ev);
    }
}

static inline uint32_t f_bits(float v) {
    uint32_t u;
    std::memcpy(&u, &v, 4);
    return u;
}
static inline float bits_f(uint32_t u) {
    float v;
    std::memcpy(&v, &u, 4);
    return v;
}
static inline void swf(uint32_t addr, float v) { MEM_SW(addr, f_bits(v)); }

extern "C" {
// Recompiled originals
// Ported in src/decomp/: the original stands in here, that file has its own check (decomp_parity_test).
#define ORIGINAL(address) void f_##address##_orig(void); void f_##address(void) { f_##address##_orig(); }
ORIGINAL(00140CD8) ORIGINAL(00140CE0) ORIGINAL(00141680) ORIGINAL(00141868) ORIGINAL(00141870)
ORIGINAL(00144858) ORIGINAL(00149EF8) ORIGINAL(00149F38) ORIGINAL(0014ECF0) ORIGINAL(0014ED10)
ORIGINAL(00153768) ORIGINAL(00153770) ORIGINAL(001582C0) ORIGINAL(001582C8)
ORIGINAL(00159DD8) ORIGINAL(00159DE8) ORIGINAL(00161C78) ORIGINAL(00161C80) ORIGINAL(00164D18) ORIGINAL(00164D30) ORIGINAL(00167FB8) ORIGINAL(00167FC8) ORIGINAL(00174BA0) ORIGINAL(00174BA8)
#undef ORIGINAL
void f_0013F3F0_orig(void);
void f_0013FB08_orig(void);
void f_001402D0_orig(void);
void f_00140358_orig(void);
void f_00140608_orig(void);
void f_00140718_orig(void);
void f_00140860_orig(void);
void f_00140D38_orig(void);
void f_00140E18_orig(void);
void f_00141310_orig(void);
void f_00141430_orig(void);
void f_001415E8_orig(void);
void f_001418C0_orig(void);
void f_00141930_orig(void);
void f_00141AA8_orig(void);
void f_00141B08_orig(void);
void f_00174710_orig(void);
void f_001747D8_orig(void);
void f_00174860_orig(void);
void f_00174A98_orig(void);
void f_00174B20_orig(void);
void f_00174BC0_orig(void);
void f_00174C40_orig(void);
void f_00174D28_orig(void);
void f_00174DB8_orig(void);
void f_00174FC0_orig(void);
void f_00174FD8_orig(void);
void f_00175150_orig(void);
void f_00175190_orig(void);
void f_001AD7F8_orig(void);
void f_001AE188_orig(void);
void f_001AE2C8_orig(void);
void f_001DAE68_orig(void);
void f_001DB2B0_orig(void);
void f_001DB2D8_orig(void);
void f_001DB300_orig(void);
void f_001DB360_orig(void);
void f_001DB438_orig(void);
void f_001DB9B0_orig(void);
void f_001DB9E0_orig(void);
void f_001DBCD8_orig(void);
void f_002149E8_orig(void);
void f_001D97B0_orig(void);  // builds the referee for an event type
void f_001DA4E8_orig(void);
void f_001DA528_orig(void);
void f_001DA4E8(void);
void f_001DA528(void);

void ee_service_interrupts(void) { std::abort(); }
void ee_syscall(uint32_t) { std::abort(); }
void ee_trap(uint32_t) { std::abort(); }
void ee_jump(uint32_t) { std::abort(); }
void ee_trace_push(uint32_t) {}

// Referees as 0x1D97B0 builds them, with the methods "still in" (+0x24) and "over" (+0x28) of their tables.
static events::Referee s_built = events::Referee::None;
extern "C" {
void f_00166438_orig(void);
void f_00166460_orig(void);
void f_0016FD88_orig(void);
void f_0016FDB0_orig(void);
void f_00166438(void) { f_00166438_orig(); }
void f_00166460(void) { f_00166460_orig(); }
void f_0016FD88(void) { f_0016FD88_orig(); }
void f_0016FDB0(void) { f_0016FDB0_orig(); }
}
#define REFEREES(X) \
    X(RedRover, , 00141870, 00141868) X(Soccer, 0014B1F0, 0014ED10, 0014ECF0) \
    X(Gauntlet, 00147920, 00149F38, 00149EF8) X(King, 00157AA8, 001582C8, 001582C0) \
    X(PointToPoint, 001523B0, 00153770, 00153768) X(Wrangling, 001597E8, 00159DE8, 00159DD8) \
    X(Survival, 001608F8, 00161C80, 00161C78) X(Derby, 0013F780, 00140CE0, 00140CD8) \
    X(Capture, 001645B0, 00164D30, 00164D18) X(Detention, 00165D20, 00166438, 00166460) \
    X(Battle, 00167F30, 00167FC8, 00167FB8) X(FreeRoam, 0016EF58, 0016FDB0, 0016FD88) \
    X(Trailer, , 00174BA8, 00174BA0)
#define DECLARE(kind, ctor, in, over) void f_##in(void); void f_##over(void);
REFEREES(DECLARE)
#undef DECLARE
struct RefereeMethods { events::Referee kind; uint32_t vtable; void (*in)(void); void (*over)(void); };
#define ROW(kind, ctor, in, over) {events::Referee::kind, 0x005F0000u + 0x40u * static_cast<uint32_t>(events::Referee::kind), f_##in, f_##over},
static const RefereeMethods kReferees[] = {REFEREES(ROW)};
#undef ROW
// The builders that are not part of this test say which one was called; Red Rover's and the trailers' are the real ones.
#define BUILDER(address, kind) void f_##address(void) { s_built = events::Referee::kind; g_ee.r[2].sd[0] = 0; }
BUILDER(0014B1F0, Soccer) BUILDER(00147920, Gauntlet) BUILDER(00157AA8, King) BUILDER(001523B0, PointToPoint)
BUILDER(001597E8, Wrangling) BUILDER(001608F8, Survival) BUILDER(0013F780, Derby) BUILDER(001645B0, Capture)
BUILDER(00165D20, Detention) BUILDER(00167F30, Battle) BUILDER(0016EF58, FreeRoam) BUILDER(00145EE8, Jump) BUILDER(00145B78, Jump)
void f_00331DF0(void) { std::abort(); }   // the panic for a type without a referee
void f_002E2B80(void) { g_ee.r[2].sd[0] = 0; }
void f_0015C708(void) { std::abort(); }   // Stunt Man never gets this far

void ee_call(uint32_t target) {
    for (const auto &m : kReferees) {
        if (target == m.vtable + 0x1000u) return m.in();
        if (target == m.vtable + 0x1004u) return m.over();
    }
    record_call(target);
    if (target == 0x00600100u) {
        // Football/DemoDerby slot check vtable+156(master, car, slot)
        const uint32_t slot = g_ee.r[6].uw[0];
        g_ee.r[2].sd[0] = static_cast<int32_t>(MEM_LW(slot + 12));
    } else if (target == 0x00600110u) {
        // FootballMasterOnContact vtable+36(master, idx)
        g_ee.r[2].sd[0] = (g_ee.r[5].sw[0] >= 0 && g_ee.r[5].sw[0] < 4) ? 1 : 0;
    } else if (target == 0x00600200u) {
        // comp vtable+60
        g_ee.r[2].sd[0] = 0;
    } else if (target == 0x00600210u) {
        g_ee.r[2].sd[0] = 1;   // the same, wrecked
    } else if (target == 0x00600300u) {
        // TrailerMasterIsPlayerActiveOrRanked vtable+36(master, slot)
        g_ee.r[2].sd[0] = 0;
    } else {
        g_ee.r[2].sd[0] = 1;
    }
}

uint8_t ee_read8_slow(uint32_t a) { return a < EE_RAM_SIZE ? g_ram[a] : 0; }
uint16_t ee_read16_slow(uint32_t a) {
    uint16_t v = 0;
    if (a + 2 <= EE_RAM_SIZE) std::memcpy(&v, g_ram + a, 2);
    return v;
}
uint32_t ee_read32_slow(uint32_t a) {
    uint32_t v = 0;
    if (a + 4 <= EE_RAM_SIZE) std::memcpy(&v, g_ram + a, 4);
    return v;
}
uint64_t ee_read64_slow(uint32_t a) {
    uint64_t v = 0;
    if (a + 8 <= EE_RAM_SIZE) std::memcpy(&v, g_ram + a, 8);
    return v;
}
void ee_write8_slow(uint32_t a, uint8_t v) { if (a < EE_RAM_SIZE) g_ram[a] = v; }
void ee_write16_slow(uint32_t a, uint16_t v) { if (a + 2 <= EE_RAM_SIZE) std::memcpy(g_ram + a, &v, 2); }
void ee_write32_slow(uint32_t a, uint32_t v) { if (a + 4 <= EE_RAM_SIZE) std::memcpy(g_ram + a, &v, 4); }
void ee_write64_slow(uint32_t a, uint64_t v) { if (a + 8 <= EE_RAM_SIZE) std::memcpy(g_ram + a, &v, 8); }
void ee_write128_slow(uint32_t a, const R128 *p) { if (a + 16 <= EE_RAM_SIZE) std::memcpy(g_ram + a, p, 16); }
void ee_read128_slow(uint32_t a, R128 *p) {
    if (a + 16 <= EE_RAM_SIZE) std::memcpy(p, g_ram + a, 16);
    else std::memset(p, 0, 16);
}

// Stateful external stubs matching game signatures
void f_0012E7D0(void) {
    record_call(0x0012E7D0u);
    g_ee.r[2].sd[0] = static_cast<int32_t>(stub_alloc(g_ee.r[4].uw[0]));
}
void f_0012E870(void) {
    record_call(0x0012E870u);
    g_ee.r[2].sd[0] = static_cast<int32_t>(stub_alloc(g_ee.r[4].uw[0]));
}
void f_00151BA0(void) {
    record_call(0x00151BA0u);
    const uint32_t poly = stub_alloc(2064u);
    swf(poly + 0u, -10.0f); swf(poly + 4u, -10.0f);
    swf(poly + 8u, 10.0f);  swf(poly + 12u, -10.0f);
    swf(poly + 16u, 10.0f); swf(poly + 20u, 10.0f);
    swf(poly + 24u, -10.0f); swf(poly + 28u, 10.0f);
    MEM_SW(poly + 2048u, 4u);
    g_ee.r[2].sd[0] = static_cast<int32_t>(poly);
}
void f_00151408(void) {
    record_call(0x00151408u);
    const uint32_t out = g_ee.r[4].uw[0];
    const uint32_t bound = g_ee.r[5].uw[0];
    swf(out, bound ? 1.5f : 0.0f);
    swf(out + 4u, bound ? -2.5f : 0.0f);
    g_ee.r[2].sd[0] = static_cast<int32_t>(out);
}
void f_00151768(void) {
    record_call(0x00151768u);
    MEM_SW(g_ee.r[4].uw[0], 1u);
    g_ee.r[2].sd[0] = 1;
}
void f_00238630(void) {
    record_call(0x00238630u);
    const uint32_t h = stub_alloc(256u);
    MEM_SW(h + 128u, 0x00600000u); // dummy vtable at +128 -> +8 = 0
    g_ee.r[2].sd[0] = static_cast<int32_t>(h);
}
void f_00211CB8(void) {
    record_call(0x00211CB8u);
    swf(g_ee.r[4].uw[0] + 4u, 3.25f);
    g_ee.r[2].sd[0] = 1;
}
void f_00179A08(void) {
    record_call(0x00179A08u);
    const uint32_t idx = g_ee.r[4].uw[0];
    g_ee.r[2].sd[0] = static_cast<int32_t>(s_car_base + idx * s_car_stride);
}
void f_00144730(void) {
    record_call(0x00144730u);
    g_ee.r[2].sd[0] = static_cast<int32_t>(s_fb_zone_ret);
}
void f_00151930(void) {
    record_call(0x00151930u);
    g_ee.r[2].sd[0] = static_cast<int32_t>(s_fb_bound_ret);
}
void f_001BBED0(void) {
    record_call(0x001BBED0u);
    g_ee.r[2].sd[0] = static_cast<int32_t>(0x00590000u + g_ee.r[4].uw[0] * 0x100u);
}
void f_001BC2C0(void) {
    record_call(0x001BC2C0u);
    g_ee.r[2].sd[0] = static_cast<int32_t>((g_ee.r[4].uw[0] + 1u) * 100u);
}
void f_001BC328(void) {
    record_call(0x001BC328u);
    g_ee.r[2].sd[0] = (s_lap_finish_mask >> (g_ee.r[4].uw[0] & 31u)) & 1u;
}
void f_001BC348(void) {
    record_call(0x001BC348u);
    g_ee.r[2].sd[0] = static_cast<int32_t>(MEM_LW(0x0048522Cu));
}
void f_00120C50(void) {
    record_call(0x00120C50u);
    g_ee.r[2].sd[0] = static_cast<int32_t>(s_eve_has_events);
}
void f_00120D10(void) {
    record_call(0x00120D10u);
    const uint32_t out = g_ee.r[4].uw[0];
    MEM_SW(out + 0u, 77u);
    MEM_SW(out + 4u, 1u);
    MEM_SW(out + 480u, 1u);
    g_ee.r[2].sd[0] = 1;
}
void f_003A5FD0(void) {
    record_call(0x003A5FD0u);
    const uint32_t dst = g_ee.r[4].uw[0];
    const uint8_t val = static_cast<uint8_t>(g_ee.r[5].uw[0]);
    const uint32_t len = g_ee.r[6].uw[0];
    std::memset(g_ram + dst, val, len);
    g_ee.r[2].sd[0] = static_cast<int32_t>(dst);
}
void f_0017AD98(void) {
    record_call(0x0017AD98u);
    const uint32_t body = g_ee.r[4].uw[0];
    const uint32_t out = g_ee.r[5].uw[0];
    const uint32_t loc = g_ee.r[6].uw[0];
    swf(out + 0u, bits_f(MEM_LW(body + 0x58u)) + bits_f(MEM_LW(loc + 0u)));
    swf(out + 4u, bits_f(MEM_LW(body + 0x5Cu)) + bits_f(MEM_LW(loc + 4u)));
    swf(out + 8u, bits_f(MEM_LW(body + 0x60u)) + bits_f(MEM_LW(loc + 8u)));
    g_ee.r[2].sd[0] = static_cast<int32_t>(out);
}
void f_0017D770(void) {
    record_call(0x0017D770u);
    const uint32_t body = g_ee.r[4].uw[0];
    const uint32_t out = g_ee.r[5].uw[0];
    swf(out + 0u, bits_f(MEM_LW(body + 0x104u)));
    swf(out + 4u, bits_f(MEM_LW(body + 0x108u)));
    swf(out + 8u, bits_f(MEM_LW(body + 0x10Cu)));
    g_ee.r[2].sd[0] = static_cast<int32_t>(out);
}
void f_0017B708(void) {
    record_call(0x0017B708u);
    const uint32_t body = g_ee.r[4].uw[0];
    const uint32_t imp = g_ee.r[5].uw[0];
    swf(body + 0x11Cu, bits_f(MEM_LW(body + 0x11Cu)) + bits_f(MEM_LW(imp + 0u)));
    swf(body + 0x120u, bits_f(MEM_LW(body + 0x120u)) + bits_f(MEM_LW(imp + 4u)));
    swf(body + 0x124u, bits_f(MEM_LW(body + 0x124u)) + bits_f(MEM_LW(imp + 8u)));
    g_ee.r[2].sd[0] = static_cast<int32_t>(body + 0x11Cu);
}
void f_0018AA80(void) {
    record_call(0x0018AA80u);
    MEM_SW(g_ee.r[4].uw[0] + 7020u, g_ee.fpr[12].u);
    g_ee.r[2].sd[0] = static_cast<int32_t>(g_ee.r[4].uw[0]);
}
void f_00176768(void) {
    record_call(0x00176768u);
    MEM_SW(s_session_desc_addr + 20u, s_is_chain_mode ? (1u << 15) : 0u);
    g_ee.r[2].sd[0] = static_cast<int32_t>(s_session_desc_addr);
}
void f_0034CB98(void) {
    record_call(0x0034CB98u);
    const uint32_t out = g_ee.r[5].uw[0];
    swf(out + 0u, 0.0f);
    swf(out + 4u, 1.25f);
    swf(out + 8u, -2.5f);
    g_ee.r[2].sd[0] = static_cast<int32_t>(out);
}
void f_00206B60(void) { record_call(0x00206B60u); g_ee.r[2].sd[0] = 1; }
void f_00205BD8(void) { record_call(0x00205BD8u); g_ee.r[2].sd[0] = 0x005A0000; }
void f_00206908(void) {
    record_call(0x00206908u);
    const uint32_t out = g_ee.r[4].uw[0];
    swf(out + 0u, 0.2f);
    swf(out + 4u, 0.5f);
    swf(out + 8u, -1.8f);
    g_ee.r[2].sd[0] = static_cast<int32_t>(out);
}
void f_002112E8(void) { record_call(0x002112E8u); g_ee.r[2].sd[0] = g_ee.r[4].sd[0]; }
void f_00213238(void) {
    record_call(0x00213238u);
    g_ee.r[2].sd[0] = static_cast<int32_t>(s_car_base + g_ee.r[4].uw[0] * s_car_stride);
}
void f_001DA5D8(void) { record_call(0x001DA5D8u); g_ee.r[2].sd[0] = 1; }

#define SIMPLE_STUB(addr_hex, ret_val) \
    void f_##addr_hex(void) { record_call(0x##addr_hex##u); g_ee.r[2].sd[0] = (ret_val); }

SIMPLE_STUB(0011C7B0, 1)
SIMPLE_STUB(0011DF78, 1)
SIMPLE_STUB(0012A270, 99)
SIMPLE_STUB(0012DC30, 0)
SIMPLE_STUB(0012DC38, 0)
SIMPLE_STUB(00132548, 0)
SIMPLE_STUB(00141638, 0)
SIMPLE_STUB(00141660, 0)
SIMPLE_STUB(00143958, 0)
SIMPLE_STUB(00143BA8, 0)
SIMPLE_STUB(001440B8, 0)
SIMPLE_STUB(001443E8, 0)
SIMPLE_STUB(00144418, 0)
SIMPLE_STUB(00144640, 0)
SIMPLE_STUB(00144868, 0)
SIMPLE_STUB(00144878, 0)
SIMPLE_STUB(001448D8, 0)
SIMPLE_STUB(00144AB0, 0)
SIMPLE_STUB(001511F0, 1)
SIMPLE_STUB(00151700, 0)
SIMPLE_STUB(00151958, 1)
SIMPLE_STUB(00177328, 1)
SIMPLE_STUB(0017D860, 0)
SIMPLE_STUB(00185470, 0)
SIMPLE_STUB(00187210, 0)
SIMPLE_STUB(00187BC8, 0)
SIMPLE_STUB(0018AA88, 0)
SIMPLE_STUB(0018AA90, 0)
SIMPLE_STUB(001DA9C8, 0)
SIMPLE_STUB(00201368, 0)
SIMPLE_STUB(002018E0, 0)
SIMPLE_STUB(00205EA0, 0)
SIMPLE_STUB(002140E0, 0)
SIMPLE_STUB(00215808, 0)
SIMPLE_STUB(00331E48, 0)
SIMPLE_STUB(0034B968, 0)
SIMPLE_STUB(0034CA40, 0x00400860)
SIMPLE_STUB(00351320, 0)
SIMPLE_STUB(00354D08, 0)

#undef SIMPLE_STUB
// src/race_setup.cpp (setup-frame registry) also holds eod_awards_fix_humans, which no case reaches.
void f_00179920(void) { g_ee.r[2].sd[0] = 0; }
void f_00213260(void) { std::abort(); }
} // extern "C"

static void check(bool ok, const char *msg) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        ++s_failures;
    }
}

static void reset_regs() {
    std::memset(&g_ee, 0, sizeof g_ee);
    g_ee.r[29].sd[0] = 0x007F0000;
    g_ee.r[31].sd[0] = 0x00112230;
    for (int r = 16; r <= 23; ++r) g_ee.r[r].ud[0] = 0x1111000000000000ull + static_cast<uint64_t>(r);
    g_ee.r[28].ud[0] = 0x00456780ull;
    g_ee.r[30].ud[0] = 0x007F0100ull;
    for (int f = 20; f <= 31; ++f) g_ee.fpr[f].u = 0x41200000u + static_cast<uint32_t>(f);
}

static void verify_exact(const char *label, void (*wrapped)(), void (*orig)(),
                         uint32_t check_lo, uint32_t check_hi) {
    ++s_cases;
    const EEState init_ee = g_ee;
    const uint32_t init_heap = s_heap_new;
    std::vector<uint8_t> init_ram(g_ram + check_lo, g_ram + check_hi);

    // 1. Reference original run (not inside diff_in_original_side(), so uses s_heap_new)
    s_orig_calls.clear();
    s_new_calls.clear();
    s_heap_orig = init_heap;
    s_heap_new = init_heap;
    orig();
    const EEState orig_ee = g_ee;
    std::vector<uint8_t> orig_ram(g_ram + check_lo, g_ram + check_hi);

    // 2. Restore and run diff_run()-wrapped version under EOD_DIFF=all
    g_ee = init_ee;
    s_heap_orig = init_heap;
    s_heap_new = init_heap;
    std::memcpy(g_ram + check_lo, init_ram.data(), init_ram.size());
    s_orig_calls.clear();
    s_new_calls.clear();
    wrapped();
    const EEState new_ee = g_ee;
    s_heap_orig = s_heap_new;

    if (!s_orig_calls.empty()) {
        if (!(s_new_calls == s_orig_calls)) {
            std::fprintf(stderr, "FAIL [%s]: call trace mismatch (new=%zu orig=%zu)\n", label,
                         s_new_calls.size(), s_orig_calls.size());
            const size_t n = std::min(s_new_calls.size(), s_orig_calls.size());
            for (size_t i = 0; i < n; ++i) {
                if (!(s_new_calls[i] == s_orig_calls[i])) {
                    std::fprintf(stderr, "  idx=%zu new(fn=%08x ra=%08x a0=%08x a1=%08x a2=%08x) orig(fn=%08x ra=%08x a0=%08x a1=%08x a2=%08x)\n",
                                 i, s_new_calls[i].fn, s_new_calls[i].ra, s_new_calls[i].a0, s_new_calls[i].a1, s_new_calls[i].a2,
                                 s_orig_calls[i].fn, s_orig_calls[i].ra, s_orig_calls[i].a0, s_orig_calls[i].a1, s_orig_calls[i].a2);
                    break;
                }
            }
            ++s_failures;
        }
    }

    static const int kCheckGprs[] = {2, 16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30, 31};
    for (int r : kCheckGprs) {
        if (std::memcmp(&new_ee.r[r], &orig_ee.r[r], 16) != 0) {
            std::fprintf(stderr, "FAIL [%s]: GPR r%d new=%016llx orig=%016llx\n", label, r,
                         (unsigned long long)new_ee.r[r].ud[0],
                         (unsigned long long)orig_ee.r[r].ud[0]);
            ++s_failures;
        }
    }
    for (int f = 20; f <= 31; ++f) {
        if (new_ee.fpr[f].u != orig_ee.fpr[f].u) {
            std::fprintf(stderr, "FAIL [%s]: FPR f%d new=%08x orig=%08x\n", label, f,
                         new_ee.fpr[f].u, orig_ee.fpr[f].u);
            ++s_failures;
        }
    }
    if (std::memcmp(g_ram + check_lo, orig_ram.data(), orig_ram.size()) != 0) {
        for (uint32_t a = check_lo; a < check_hi; a += 4u) {
            uint32_t nv = 0, ov = 0;
            std::memcpy(&nv, g_ram + a, 4);
            std::memcpy(&ov, orig_ram.data() + (a - check_lo), 4);
            if (nv != ov) {
                std::fprintf(stderr, "FAIL [%s]: RAM[%08x] new=%08x orig=%08x\n", label, a, nv, ov);
                break;
            }
        }
        ++s_failures;
    }
}

static void init_car(uint32_t car, uint32_t slot, float x, float y, float z, uint32_t is_chain, uint32_t partner) {
    std::memset(g_ram + car, 0, s_car_stride);
    MEM_SW(car + 152u, car + 0x1F00u); // dummy obj vt ptr
    MEM_SW(car + 0x1F00u + 80u, 0x00600400u);
    // Identity 3x3 at +0x34 and +0x64
    swf(car + 0x34u + 0u, 1.0f); swf(car + 0x34u + 16u, 1.0f); swf(car + 0x34u + 32u, 1.0f);
    swf(car + 0x64u + 0u, 1.0f); swf(car + 0x64u + 16u, 1.0f); swf(car + 0x64u + 32u, 1.0f);
    swf(car + 0x58u, x); swf(car + 0x5Cu, y); swf(car + 0x60u, z);
    swf(car + 0x88u, x); swf(car + 0x8Cu, y); swf(car + 0x90u, z);
    swf(car + 0x7Cu, 0.0f); swf(car + 0x80u, 0.0f); swf(car + 0x84u, 1.0f);
    swf(car + 0x104u, 0.0f); swf(car + 0x108u, 1.0f); swf(car + 0x10Cu, 0.0f);
    swf(car + 260u, 1.5f); swf(car + 264u, 0.0f); swf(car + 268u, 12.0f);
    swf(car + 272u, x); swf(car + 276u, y); swf(car + 280u, z);
    MEM_SW(car + 284u, 77u);
    MEM_SW(car + 476u, slot);
    MEM_SW(car + 608u, car + 0x1F80u);
    MEM_SW(car + 0x1F80u + 0u, car + 0x1FA0u);
    MEM_SW(car + 0x1FA0u + 52u, 0x00600500u);
    MEM_SW(car + 0x1FA0u + 60u, 0x00600200u);
    MEM_SW(car + 976u, 0x005B0000u);
    MEM_SH(car + 148u, 0);
    swf(car + 7012u, 15.0f);
    MEM_SW(car + 7176u, slot);
    swf(car + 7236u, 0.0f); swf(car + 7240u, 0.5f); swf(car + 7244u, -2.0f);
    swf(car + 7248u, 0.0f); swf(car + 7252u, 0.5f); swf(car + 7256u, 2.0f);
    MEM_SW(car + 7260u, partner);
    swf(car + 7264u, 0.0f);
    MEM_SW(car + 7268u, 0u);
    MEM_SW(car + 7272u, is_chain);
}

int main() {
    g_ram = static_cast<uint8_t *>(std::calloc(1, EE_RAM_SIZE));
    if (!g_ram) {
        std::fprintf(stderr, "Failed to allocate guest RAM\n");
        return 1;
    }
    g_vu0.mem = s_vu0_mem;
    g_vu0.mem_mask = sizeof(s_vu0_mem) - 1;

    constexpr uint32_t kMemLo = 0x003C0000u;
    constexpr uint32_t kMemHi = 0x00620000u;

    // Seed string constants and MIPS jump tables referenced in SLUS_209.10 .rodata
    std::memcpy(g_ram + 0x003F3C90u, "RED\0", 5);
    std::memcpy(g_ram + 0x003F3C98u, "BLU\0", 5);
    MEM_SW(0x003F3FD0u + 0u, 0x00140ABCu);
    MEM_SW(0x003F3FD0u + 4u, 0x00140AC4u);
    MEM_SW(0x003F3FD0u + 8u, 0x00140ACCu);
    MEM_SW(0x003F3FD0u + 12u, 0x00140AD4u);
    MEM_SW(0x003F3FD0u + 16u, 0x00140AD4u);
    std::memcpy(g_ram + 0x003F89F8u, "WIN_12345678", 13);
    std::memcpy(g_ram + 0x003F8A08u, "SUB_123456", 11);
    std::memcpy(g_ram + 0x003F8A18u, "OUT_1234567890", 15);
    std::memcpy(g_ram + 0x003F8A28u, "END_12345", 10);

    // Pre-initialize participant cars 0..3 so all Group A/B/C tests have valid Car structs
    init_car(s_car_base + 0u * s_car_stride, 0u, 0.0f, 0.0f, 0.0f, 0u, s_car_base + s_car_stride);
    init_car(s_car_base + 1u * s_car_stride, 1u, 0.0f, 0.0f, 4.5f, 1u, s_car_base);
    init_car(s_car_base + 2u * s_car_stride, 2u, 0.0f, 0.0f, -4.5f, 0u, s_car_base);
    init_car(s_car_base + 3u * s_car_stride, 3u, 5.0f, 0.0f, 0.0f, 0u, s_car_base);

    // 1. Group A: RaceMaster / FootballMaster (Red Rover) / DemoDerbyMaster
    {
        // The session is a race-setup WD in the grown layout (battle_layout::setup_off); in the game it
        // is a live owner frame, so the lifted originals' eod_setup_fix moves their tail reads the same way.
        const uint32_t session = 0x004A0000u;
        std::memset(g_ram + session, 0, battle_layout::kSetupTail);
        std::memset(g_ram + session + battle_layout::setup_off(battle_layout::kSetupTail), 0,
                    battle_layout::kSetupEnd - battle_layout::kSetupTail);
        eod_setup_enter(session);
        MEM_SW(session + battle_layout::setup_off(2444u), 4u);
        MEM_SW(session + battle_layout::setup_off(2468u), eod::race_trailer_chain::kFlagRedRoverEventType);
        MEM_SW(session + battle_layout::setup_off(2512u), 0x50u);
        MEM_SW(session + 0x2Cu + 0u * 0x78u, 0x50u);
        MEM_SW(session + 0x2Cu + 1u * 0x78u, 0x50u);
        MEM_SW(session + 0x2Cu + 2u * 0x78u, 0x51u);
        MEM_SW(session + 0x2Cu + 3u * 0x78u, 0x50u);

        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(session);
        verify_exact("RaceMasterCtor_RedRover", f_0013F3F0, f_0013F3F0_orig, kMemLo, kMemHi);

        const uint32_t fb_master = MEM_LW(0x003CD578u);
        MEM_SW(fb_master + 1448u, 4u);
        MEM_SW(fb_master + 1456u, 2u);
        MEM_SW(fb_master + 1464u, 4u);
        MEM_SW(0x003CDA8Cu, 500u);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(fb_master);
        verify_exact("FootballMasterInitBounds", f_0013FB08, f_0013FB08_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(fb_master);
        verify_exact("FootballMasterInitSlots", f_00140718, f_00140718_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(fb_master);
        verify_exact("FootballMasterResetCounters", f_001402D0, f_001402D0_orig, kMemLo, kMemHi);

        // FootballMasterUpdate + FootballMasterStep (with vtable dispatch)
        MEM_SW(0x003F3D50u + 156u, 0x00600100u);
        MEM_SW(0x003F3D50u + 36u, 0x00600110u);
        const uint32_t slots = MEM_LW(fb_master + 8u);
        MEM_SW(slots + 4u, 1u);
        MEM_SW(slots + 12u, 1u);
        MEM_SW(fb_master + 24u, 3u);
        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(fb_master);
        verify_exact("FootballMasterUpdate", f_00140358, f_00140358_orig, kMemLo, kMemHi);

        s_fb_zone_ret = 1u; s_fb_bound_ret = 0u;
        MEM_SW(fb_master + 1452u, 0u);
        MEM_SW(fb_master + 0x0Cu, 1u);
        MEM_SW(fb_master + 8u + 8u, 400u);
        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(fb_master);
        verify_exact("FootballMasterStep_ZoneElim", f_00140860, f_00140860_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(fb_master);
        verify_exact("FootballMasterWaveReset", f_00140D38, f_00140D38_orig, kMemLo, kMemHi);

        const uint32_t car0 = s_car_base;
        const uint32_t car1 = s_car_base + s_car_stride;
        init_car(car0, 0u, 0.0f, 0.0f, 0.0f, 0u, car1);
        init_car(car1, 1u, 0.0f, 0.0f, 5.0f, 0u, car0);
        swf(0x005C0000u, 100.0f); swf(0x005C0004u, 0.0f); swf(0x005C0008u, 100.0f);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(fb_master);
        g_ee.r[5].sd[0] = static_cast<int32_t>(car0);
        g_ee.r[6].sd[0] = static_cast<int32_t>(car1);
        g_ee.r[8].sd[0] = 0x005C0000;
        verify_exact("FootballMasterOnContact", f_00140E18, f_00140E18_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(fb_master); g_ee.r[5].sd[0] = 1;
        verify_exact("FootballMasterDtor", f_00140608, f_00140608_orig, kMemLo, kMemHi);

        // DemoDerbyMaster variant
        MEM_SW(session + battle_layout::setup_off(2468u), 0x01234567u);
        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(session);
        verify_exact("RaceMasterCtor_DemoDerby", f_0013F3F0, f_0013F3F0_orig, kMemLo, kMemHi);

        const uint32_t dd_master = g_ee.r[2].uw[0];
        MEM_SW(0x003F3E90u + 156u, 0x00600100u);
        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(dd_master);
        verify_exact("DemoDerbyMasterInitSlots", f_00141310, f_00141310_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(dd_master);
        verify_exact("DemoDerbyMasterReset", f_00141430, f_00141430_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(dd_master);
        verify_exact("DemoDerbyMasterReset2", f_001418C0, f_001418C0_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(dd_master);
        verify_exact("DemoDerbyMasterUpdate", f_00141930, f_00141930_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(dd_master); g_ee.r[5].sd[0] = 1; g_ee.r[6].sd[0] = 0;
        verify_exact("DemoDerbyMasterOnHit", f_00141AA8, f_00141AA8_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(dd_master); g_ee.r[5].sd[0] = 1;
        verify_exact("DemoDerbyMasterDtor", f_001415E8, f_001415E8_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(dd_master); g_ee.r[5].sd[0] = 1;
        verify_exact("RaceMasterBaseDtor", f_00141B08, f_00141B08_orig, kMemLo, kMemHi);
    }

    // 2. Group B: TrailerMaster
    {
        const uint32_t session = 0x004A0000u;
        MEM_SW(session + battle_layout::setup_off(2444u), 4u);
        s_eve_has_events = 1u;
        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(session);
        verify_exact("TrailerMasterCtor", f_00174710, f_00174710_orig, kMemLo, kMemHi);

        const uint32_t tm = g_ee.r[2].uw[0];
        MEM_SW(tm + 4u, 2u);
        MEM_SW(tm + 580u, 1u);
        MEM_SW(tm + 584u, 0u);
        MEM_SW(0x0048522Cu, 2u);
        MEM_SW(0x003F8A60u + 36u, 0x00600300u);
        MEM_SW(0x003CDA8Cu, 500u);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(tm);
        verify_exact("TrailerMasterReset", f_001747D8, f_001747D8_orig, kMemLo, kMemHi);

        MEM_SW(tm + 580u, 1u);
        MEM_SW(tm + 0x0Cu + 0u * 0x1Cu + 4u, 5u);
        MEM_SW(tm + 0x0Cu + 0u * 0x1Cu + 20u, 1u);
        MEM_SW(tm + 0x0Cu + 1u * 0x1Cu + 4u, 3u);
        MEM_SW(tm + 0x0Cu + 1u * 0x1Cu + 20u, 0u);

        const uint32_t results_buf = 0x005D0000u;
        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(tm); g_ee.r[5].sd[0] = static_cast<int32_t>(results_buf);
        verify_exact("TrailerMasterBuildResults", f_00174860, f_00174860_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(tm); g_ee.r[5].sd[0] = 0;
        verify_exact("TrailerMasterIsPlayerActiveOrRanked", f_00174A98, f_00174A98_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(tm); g_ee.r[5].sd[0] = 0;
        verify_exact("TrailerMasterIsPlayerVariant", f_00174B20, f_00174B20_orig, kMemLo, kMemHi);

        const uint32_t car0 = s_car_base;
        const uint32_t car1 = s_car_base + s_car_stride;
        init_car(car0, 0u, 0.0f, 0.0f, 0.0f, 0u, car1);
        init_car(car1, 1u, 0.0f, 0.0f, 4.0f, 0u, car0);
        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(tm);
        g_ee.r[5].sd[0] = static_cast<int32_t>(car0);
        g_ee.r[6].sd[0] = static_cast<int32_t>(car1);
        verify_exact("TrailerMasterOnCollision", f_00174BC0, f_00174BC0_orig, kMemLo, kMemHi);

        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(tm);
        g_ee.r[5].sd[0] = 0;
        g_ee.r[6].sd[0] = 1;
        verify_exact("TrailerMasterOnHit", f_00175190, f_00175190_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(tm); g_ee.r[5].sd[0] = 0;
        verify_exact("TrailerMasterOnLap", f_00175150, f_00175150_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(tm); g_ee.r[5].sd[0] = 0;
        verify_exact("TrailerMasterUpdateHudToast", f_00174C40, f_00174C40_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(tm); g_ee.r[5].sd[0] = 0;
        verify_exact("TrailerMasterDrawEggHud", f_00174D28, f_00174D28_orig, kMemLo, kMemHi);

        s_lap_finish_mask = 0x1u;
        MEM_SW(s_car_base + 2u * s_car_stride + 7268u, 0u);
        MEM_SW(s_car_base + 3u * s_car_stride + 7268u, 1u);
        MEM_SW(tm + 584u, 0u);
        MEM_SW(tm + 0x0Cu + 0u * 0x1Cu, 1u);
        MEM_SW(tm + 0x0Cu + 1u * 0x1Cu, 1u);
        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(tm);
        verify_exact("TrailerMasterUpdate_Finish", f_00174DB8, f_00174DB8_orig, kMemLo, kMemHi);

        MEM_SW(tm + 0x0Cu + 0u * 0x1Cu + 8u, static_cast<uint32_t>(-1));
        MEM_SW(tm + 0x0Cu + 1u * 0x1Cu + 8u, static_cast<uint32_t>(-1));
        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(tm);
        verify_exact("TrailerMasterSortStandings", f_00174FD8, f_00174FD8_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(tm); g_ee.r[5].sd[0] = 1;
        verify_exact("TrailerMasterDtor", f_00174FC0, f_00174FC0_orig, kMemLo, kMemHi);
    }

    // 3. Group C: Spring-Damper Tether & TrailerCar Chain/Hitch Detach/Reglue
    {
        const uint32_t car0 = s_car_base;
        const uint32_t car1 = s_car_base + s_car_stride;
        const uint32_t car2 = s_car_base + 2u * s_car_stride;
        init_car(car0, 0u, 0.0f, 0.0f, 0.0f, 0u, car1);
        init_car(car1, 1u, 0.0f, 0.0f, 4.5f, 1u, car0);
        init_car(car2, 2u, 0.0f, 0.0f, -4.5f, 0u, car0);
        // TrailerCar* table moved to battle_layout::kTrailerCars; its count stays at native 0x003CF1F8.
        MEM_SW(battle_layout::kTrailerCars + 4u, car1);
        MEM_SW(battle_layout::kTrailerCars + 8u, car2);
        MEM_SW(0x003CF1F8u, 3u);
        MEM_SW(0x0048522Cu, 1u);

        s_is_chain_mode = 1u;
        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(car1); g_ee.r[5].sd[0] = 0;
        verify_exact("TrailerCarInitAnchors_Chain", f_001DB9E0, f_001DB9E0_orig, kMemLo, kMemHi);

        s_is_chain_mode = 0u;
        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(car2); g_ee.r[5].sd[0] = 0;
        verify_exact("TrailerCarInitAnchors_Trailer", f_001DB9E0, f_001DB9E0_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = 1;
        verify_exact("TrailerCarSetupTether_Chain", f_001DAE68, f_001DAE68_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = 2;
        verify_exact("TrailerCarSetupTether_Trailer", f_001DAE68, f_001DAE68_orig, kMemLo, kMemHi);

        // SpringDamperTetherStep (stretched & active vs slack)
        swf(car1 + 0x58u + 8u, 8.0f);
        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(car1 + 0x1C0Cu);
        verify_exact("SpringDamperTetherStep_TwoBody", f_001AD7F8, f_001AD7F8_orig, kMemLo, kMemHi);

        // Explicit direct TetherConstraintInitTwoBody + Single
        const uint32_t tbuf = 0x005D8000u;
        const uint32_t aa = 0x005D8100u, ab = 0x005D8120u;
        swf(aa, 0.0f); swf(aa + 4u, 0.5f); swf(aa + 8u, -2.0f);
        swf(ab, 0.0f); swf(ab + 4u, 0.5f); swf(ab + 8u, 2.0f);
        MEM_SW(tbuf + 52u, car1);

        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(tbuf);
        g_ee.r[5].sd[0] = static_cast<int32_t>(aa);
        g_ee.r[6].sd[0] = static_cast<int32_t>(car0);
        g_ee.r[7].sd[0] = static_cast<int32_t>(ab);
        g_ee.fpr[12].u = eod::race_trailer_chain::kTetherStiffnessBits;
        g_ee.fpr[13].u = eod::race_trailer_chain::kChainBreakMarginBits;
        verify_exact("TetherConstraintInitTwoBody", f_001AE188, f_001AE188_orig, kMemLo, kMemHi);

        reset_regs();
        g_ee.r[4].sd[0] = static_cast<int32_t>(tbuf);
        g_ee.r[5].sd[0] = static_cast<int32_t>(aa);
        g_ee.r[6].sd[0] = static_cast<int32_t>(car0);
        g_ee.fpr[12].u = eod::race_trailer_chain::kTetherStiffnessBits;
        g_ee.fpr[13].u = eod::race_trailer_chain::kTrailerBreakMarginBits;
        verify_exact("TetherConstraintInitSingle", f_001AE2C8, f_001AE2C8_orig, kMemLo, kMemHi);

        // TrailerCarStep (Chain Race + Trailer Race + Stretch Reglue trigger)
        swf(car1 + 7264u, 5.1f);
        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(car1);
        verify_exact("TrailerCarStep_ChainReglue", f_001DB438, f_001DB438_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(car2);
        verify_exact("TrailerCarStep_Trailer", f_001DB438, f_001DB438_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(car2);
        verify_exact("TrailerCarBreakHitch", f_001DB360, f_001DB360_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = 1;
        verify_exact("TrailerCarIsHitchBroken", f_001DB300, f_001DB300_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = 1;
        verify_exact("TrailerCarToGlobalSlot", f_001DB2D8, f_001DB2D8_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = 1;
        verify_exact("TrailerCarGetPartnerSlot", f_001DB2B0, f_001DB2B0_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(car2);
        verify_exact("TrailerCarReglueReset", f_001DB9B0, f_001DB9B0_orig, kMemLo, kMemHi);

        reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(car1);
        verify_exact("TrailerCarReglueToPartner", f_001DBCD8, f_001DBCD8_orig, kMemLo, kMemHi);
    }

    // 4. Group D: 0x002149E8 (TrackRenderTeardown / legacy DetachTrailer hook symbol)
    {
        MEM_SW(0x003D1B18u, 11u);
        MEM_SW(0x003D1B1Cu, 12u);
        MEM_SW(0x003D1BC4u, 5u);
        MEM_SW(0x003D1BC0u, static_cast<uint32_t>(-2));
        MEM_SW(0x003D1C18u, 0x005E0000u);
        MEM_SW(0x005E0000u, 0x12345678u);
        reset_regs();
        verify_exact("TrackRenderTeardown_002149E8", f_002149E8, f_002149E8_orig, kMemLo, kMemHi);
    }

    // 5. Every event's contract (src/event_contract.h) against the original game: which referee it builds, whether a
    //    car is still in and whether the event is over, for random states of every referee and without one.
    {
        const uint32_t session = 0x004A0000u;
        MEM_SW(session + battle_layout::setup_off(2444u), 4u);
        for (const events::Contract &c : events::kContracts) {
            auto built = events::Referee::None;
            if (c.type & 0x600u) {   // 0x1D99A8: the others race for laps
                MEM_SW(session + battle_layout::setup_off(2468u), c.type);
                s_built = events::Referee::None;
                reset_regs();
                g_ee.r[4].sd[0] = static_cast<int32_t>(session);
                f_001D97B0_orig();
                built = s_built;
                if (const uint32_t object = g_ee.r[2].uw[0]) {
                    const uint32_t methods = MEM_LW(object);
                    built = methods == 0x003F3D50u ? events::Referee::RedRover : methods == 0x003F3E90u ? events::Referee::OldDerby
                          : methods == 0x003F8A60u ? events::Referee::Trailer : events::Referee::None;
                }
            }
            if (built != c.referee) { std::fprintf(stderr, "FAIL [contract]: %s has another referee\n", c.name); ++s_failures; }
        }

        constexpr uint32_t kMaster = 0x00530000u, kTable = 0x0053C000u, kSize = 0x9000u;
        uint32_t seed = 1;
        const auto next = [&] { seed = seed * 1664525u + 1013904223u; return seed >> 16; };
        const uint32_t values[] = {0u, 0u, 1u, 1u, 2u, 3u, 7u, 0xFFFFFFFFu};
        int asked = 0, yes = 0, ended = 0;
        const auto compare = [&](const char *what, void (*orig)(void), void (*now)(void), uint32_t slot, bool answer) {
            reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(slot);
            orig();
            const uint64_t want = g_ee.r[2].ud[0];
            bool same = (want != 0) == answer;
            if (now) {
                reset_regs(); g_ee.r[4].sd[0] = static_cast<int32_t>(slot);
                now();
                same = same && g_ee.r[2].ud[0] == want;
            }
            ++asked;
            if (!same) { std::fprintf(stderr, "FAIL [contract]: %s, %s, slot %u\n", events::running().name, what, slot); ++s_failures; }
            return want != 0;
        };
        for (const RefereeMethods &m : kReferees) {
            MEM_SW(m.vtable + 0x24u, m.vtable + 0x1000u);
            MEM_SW(m.vtable + 0x28u, m.vtable + 0x1004u);
        }
        for (uint32_t s = 0; s < 128; ++s) MEM_SW(0x00590000u + s * 0x100u, 0x005F8000u + (s & 1u) * 0x40u);
        MEM_SW(0x005F8000u + 60u, 0x00600200u);
        MEM_SW(0x005F8040u + 60u, 0x00600210u);
        for (const RefereeMethods &m : kReferees) {
            yes = ended = 0;
            for (const events::Contract &c : events::kContracts) if (c.referee == m.kind) MEM_SW(0x003CF19Cu, c.type);
            for (int round = 0; round < 400; ++round) {
                for (uint32_t a = 0; a < kSize; a += 4) MEM_SW(kMaster + a, values[next() % 8]);
                for (uint32_t a = 0; a < 0x1000u; a += 4) MEM_SW(kTable + a, values[next() % 8]);
                MEM_SW(kMaster, m.vtable);
                if (m.kind == events::Referee::RedRover) MEM_SW(kMaster + 8u, kTable);
                if (m.kind == events::Referee::Detention) MEM_SW(kMaster + 4u, kTable);
                if (m.kind == events::Referee::Wrangling) MEM_SW(kMaster + 28u, kTable);
                MEM_SW(0x003CDA00u, round % 3 ? 9u : 0u);   // free roam looks at the game screen
                MEM_SW(0x003CF194u, kMaster);
                MEM_SW(0x003CF198u, round % 8 != 0);
                const bool checked = round < 6;   // through the game's own entry points, all memory compared
                for (const uint32_t slot : {0u, 1u, 19u, 64u, 127u})
                    yes += compare("still in", f_001DA528_orig, checked ? f_001DA528 : nullptr, slot, events::still_in(slot));
                ended += compare("over", f_001DA4E8_orig, checked ? f_001DA4E8 : nullptr, 0, events::over());
            }
            if (!yes || yes == 2000 || !ended || ended == 400) { std::fprintf(stderr, "FAIL [contract]: %s never changes\n", events::running().name); ++s_failures; }
        }
        MEM_SW(0x003CF194u, 0u);
        for (const events::Contract &c : events::kContracts) {
            if (c.referee != events::Referee::None) continue;
            MEM_SW(0x003CF19Cu, c.type);
            if (!compare("still in", f_001DA528_orig, f_001DA528, 5, events::still_in(5)) || compare("over", f_001DA4E8_orig, f_001DA4E8, 0, events::over())) {
                std::fprintf(stderr, "FAIL [contract]: %s, a lap race keeps every car in\n", c.name); ++s_failures;
            }
        }
        std::printf("event contracts: %zu events, %d questions answered as the original\n", std::size(events::kContracts), asked);
    }

    diff_report();
    std::free(g_ram);
    if (s_failures) {
        std::fprintf(stderr, "decomp_race_trailer_chain_test: %d failure(s)\n", s_failures);
        return 1;
    }
    std::printf("decomp_race_trailer_chain_test: ALL 44 FUNCTIONS PASS (%d cases, 0 mismatches)\n", s_cases);
    return 0;
}
