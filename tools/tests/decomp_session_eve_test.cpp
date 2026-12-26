// tools/tests/decomp_session_eve_test.cpp - Bit-exact differential verification
// of all 17 Wave 3 Phase 1 Session / Eve / Split-Screen / 7-Chassis-Cap /
// Heavy-Hit Slow-Mo & Pause decompiled functions against their recompiled
// originals via diff_run + register/RAM/call-trace comparison, plus tests for
// Phase 2 runtime hooks (online slow-mo bypass & lifted unique chassis limit).

#include "battle_layout.h"
#include "core/diff_harness.h"
#include "core/log.h"
#include "decomp_session_eve.h"
#include "ee.h"
#include "netplay_session.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

// Offline throughout.
namespace netplay {
Session &session() { alignas(Session) static unsigned char offline[sizeof(Session)]{}; return reinterpret_cast<Session &>(offline); }
bool Session::step_allowed() const { return true; }
}

EEState g_ee{};
VUState g_vu0{};
uint8_t *g_ram = nullptr;
uint8_t g_scratchpad[0x4000] = {};
volatile int g_ee_irq_pending = 0;
int g_ee_irq_hold = 0;

static uint8_t s_vu0_mem[0x4000] = {};
static int s_failures = 0;

uint64_t platform_time_us() { return 123456ull; }
void log_write(LogCat, const char *, ...) {}

struct CallEvent {
    uint32_t fn;
    uint32_t ra;
    uint32_t a0;
    uint32_t a1;
    uint32_t a2;
    uint32_t a3;
    uint32_t f12;
    bool operator==(const CallEvent &o) const {
        return fn == o.fn && ra == o.ra && a0 == o.a0 && a1 == o.a1 &&
               a2 == o.a2 && a3 == o.a3 && f12 == o.f12;
    }
};

static std::vector<CallEvent> s_calls_orig;
static std::vector<CallEvent> s_calls_repl;

static void record_call(uint32_t fn, int n_args = 0, bool uses_f12 = false) {
    auto &vec = diff_in_original_side() ? s_calls_orig : s_calls_repl;
    vec.push_back({
        fn,
        g_ee.r[31].uw[0],
        n_args >= 1 ? g_ee.r[4].uw[0] : 0u,
        n_args >= 2 ? g_ee.r[5].uw[0] : 0u,
        n_args >= 3 ? g_ee.r[6].uw[0] : 0u,
        n_args >= 4 ? g_ee.r[7].uw[0] : 0u,
        uses_f12 ? g_ee.fpr[12].u : 0u,
    });
}

static inline void w32(uint32_t addr, uint32_t v) { MEM_SW(addr, v); }
static inline void wf(uint32_t addr, float f) {
    uint32_t u;
    std::memcpy(&u, &f, 4);
    MEM_SW(addr, u);
}
static inline void wstr(uint32_t addr, const char *s) {
    std::memcpy(g_ram + addr, s, std::strlen(s) + 1);
}

// Guest-RAM stub cursor addresses so diff_run snapshots & restores them across sides.
constexpr uint32_t kStubTimerMs       = 0x001F0000u;
constexpr uint32_t kStubCarSelStep    = 0x001F0004u;
constexpr uint32_t kStubTrkSelStep    = 0x001F0008u;
constexpr uint32_t kStubEveHasMore    = 0x001F000Cu;
constexpr uint32_t kStubH2HJoinStep   = 0x001F0010u;
constexpr uint32_t kStubRaceDayRet    = 0x001F0014u;
constexpr uint32_t kStubCarTokenIdx   = 0x001F0018u;
constexpr uint32_t kStubSubSecIdx     = 0x001F001Cu;
constexpr uint32_t kStubTotalCars     = 0x001F0020u;
constexpr uint32_t kStubViewportCnt   = 0x001F0024u;
constexpr uint32_t kStubCamMode       = 0x001F0028u;
constexpr uint32_t kStubCareerCarId   = 0x001F002Cu;
constexpr uint32_t kStubUseCareerFlow = 0x001F0030u;
constexpr uint32_t kStubReplayMode    = 0x001F0034u;
constexpr uint32_t kStubAbortedRun    = 0x001F0038u;

extern "C" {
void ee_service_interrupts(void) { std::abort(); }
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
void *ee_ptr(uint32_t a) { return a < EE_RAM_SIZE ? (g_ram + a) : nullptr; }

// Indirect guest vtable targets
void ee_call(uint32_t target) {
    switch (target) {
    case 0x00510010u:  // obj->vtable+12: HasKey(sec, key)
        record_call(target, 2);
        {
            uint64_t ret = 1;
            if (MEM_LW(g_ee.r[5].uw[0]) != 0) {
                const char *key = reinterpret_cast<const char *>(g_ram + g_ee.r[5].uw[0]);
                if (std::strcmp(key, "bad_key") == 0) ret = 0;
            }
            g_ee.r[5].ud[0] = 0;  // mimic real callee clobbering caller-saved $a1
            g_ee.r[2].sd[0] = static_cast<int64_t>(ret);
        }
        break;
    case 0x00510014u:  // obj->vtable+16: GetCarPair(list, idx, &str, &aux)
        record_call(target, 4);
        {
            const int32_t idx = g_ee.r[5].sw[0];
            const int32_t limit = static_cast<int32_t>(MEM_LW(kStubTotalCars));
            if (idx < limit) {
                MEM_SW(g_ee.r[6].uw[0], 0x001A1000u + static_cast<uint32_t>(idx) * 16u);
                MEM_SW(g_ee.r[7].uw[0], 1u);
                g_ee.r[2].sd[0] = 1;
            } else {
                g_ee.r[2].sd[0] = 0;
            }
        }
        break;
    case 0x00510018u:  // obj->vtable+20: GetString(sec, key) / SelectEvent(sec, ev)
        record_call(target, 2);
        g_ee.r[2].sd[0] = 0x001A2000;
        break;
    case 0x0051001Cu:  // obj->vtable+24: GetToken(sec, key, def)
        record_call(target, 3);
        g_ee.r[2].sd[0] = 0x001A2100;
        break;
    case 0x00510020u:  // obj->vtable+32: GetInt(sec, key, def)
        record_call(target, 3);
        g_ee.r[2].sd[0] = (g_ee.r[6].sw[0] == 14) ? 6 : 1;
        break;
    case 0x00510024u:  // obj->vtable+64: GetContestId()
        record_call(target, 1);
        g_ee.r[2].sd[0] = 2;
        break;
    case 0x00510028u:  // obj->vtable+76: GetHexOrFlags()
        record_call(target, 1);
        g_ee.r[2].sd[0] = 0x10;
        break;
    case 0x0051002Cu:  // obj->vtable+84: GetCarListObj()
        record_call(target, 1);
        g_ee.r[2].sd[0] = 0x00181000;
        break;
    case 0x00510030u:  // obj->vtable+88: GetSubSection(sec, idx) & vtable+96: HasSub
        record_call(target, 2);
        if (g_ee.r[5].sw[0] == 0 && g_ee.r[31].uw[0] == 0x00124450u) {
            const uint32_t c = MEM_LW(kStubSubSecIdx);
            MEM_SW(kStubSubSecIdx, c + 1u);
            g_ee.r[2].sd[0] = (c == 0u) ? 0x00182000 : 0;
        } else {
            g_ee.r[2].sd[0] = (g_ee.r[31].uw[0] == 0x00124450u) ? 0 : 1;
        }
        break;
    case 0x00510034u:  // entity_wrapper->vtable+28: GetCarObj()
        record_call(target, 1);
        g_ee.r[2].sd[0] = 0x00188000;
        break;
    case 0x00510038u:  // collision_cb->vtable+72
        record_call(target, 5);
        break;
    default:
        std::fprintf(stderr, "unexpected ee_call(%08x) at ra=%08x\n", target, g_ee.r[31].uw[0]);
        std::abort();
    }
}

#define STUB_VOID(addr, nargs) \
    void f_##addr(void) { record_call(0x##addr##u, nargs); }
#define STUB_RET(addr, nargs, val) \
    void f_##addr(void) { record_call(0x##addr##u, nargs); g_ee.r[2].sd[0] = (val); }

STUB_VOID(00109D58, 1)
STUB_RET(0010A2F8, 2, 0)
STUB_RET(0010AF28, 1, 0x101)
STUB_RET(0010AFA0, 1, 0x001A3000)
STUB_VOID(00112D10, 1)
STUB_VOID(00112D48, 2)
STUB_VOID(00114358, 3)
STUB_VOID(001147C8, 2)
STUB_VOID(00114CE8, 1)
STUB_RET(00116AC8, 0, 0)
STUB_RET(001193F8, 1, 0xFF00AA00)
STUB_RET(00119428, 1, 0x001A3100)
STUB_RET(00119488, 0, 0x001A3200)
STUB_VOID(0011D7C8, 0)
STUB_VOID(0011D800, 0)
STUB_VOID(0011F598, 0)
STUB_VOID(0011F600, 0)
STUB_VOID(0011F9B0, 0)
STUB_VOID(0011F9C0, 0)
STUB_VOID(001207D8, 0)
STUB_VOID(00120940, 3)
STUB_RET(00120A80, 0, 0)
STUB_RET(00120C50, 0, 1)
STUB_VOID(00120E08, 2)
STUB_RET(00120EB8, 1, 0)
STUB_RET(00120EE0, 1, 0)
STUB_VOID(00120F58, 1)
STUB_VOID(00120FF8, 1)
STUB_VOID(00123958, 0)
STUB_VOID(00123968, 0)
STUB_VOID(00124808, 3)
STUB_RET(00125298, 0, 7)
STUB_RET(001252F0, 2, 0x00189000)
STUB_RET(00125558, 1, 0x00189100)
STUB_VOID(001255A0, 0)
STUB_VOID(00128CB0, 2)
STUB_VOID(00129FA0, 2)
STUB_RET(0012A460, 1, 0x00189200)
STUB_RET(0012A608, 1, 0x00189300)
STUB_VOID(0012A700, 2)
STUB_VOID(0012AEE8, 3)
STUB_VOID(0012AEF0, 4)
STUB_VOID(0012D0C0, 3)
STUB_VOID(0012D670, 0)
STUB_VOID(0012D730, 0)
STUB_RET(0012EA98, 0, 111)
STUB_VOID(00132798, 1)
STUB_VOID(00132890, 1)
STUB_VOID(001377C0, 3)
STUB_VOID(00137838, 3)
STUB_VOID(0013D2B8, 1)
STUB_VOID(0013D2C0, 2)
STUB_VOID(0013D2C8, 4)
STUB_VOID(0013D2D0, 1)
STUB_VOID(0013D448, 2)
STUB_RET(0013D460, 0, 1)
STUB_RET(0013D480, 1, 0x00189400)
STUB_RET(00164180, 1, 1)
STUB_RET(00164218, 1, 2)
STUB_VOID(00175468, 0)
STUB_VOID(00175648, 2)
STUB_RET(00176798, 0, 0)
STUB_VOID(001773D8, 2)
STUB_RET(00179888, 0, 0)
STUB_VOID(00179898, 1)
STUB_RET(001BBEE8, 1, 0x00189500)
STUB_VOID(001D3FB8, 0)
STUB_RET(001DA4E8, 0, 1)
STUB_RET(001DA5D8, 0, 0)
STUB_RET(001F0D68, 0, 0)
STUB_VOID(002031F8, 1)
STUB_RET(00203248, 0, 1)
STUB_VOID(00203920, 1)
STUB_VOID(0020E7B0, 1)
STUB_VOID(0020EAF8, 1)
STUB_VOID(0020EEC0, 0)
STUB_VOID(00210E50, 1)
STUB_RET(00210F98, 0, 0)
STUB_VOID(00211590, 0)
STUB_RET(0022DA58, 0, 0)
STUB_VOID(00237750, 0)
STUB_VOID(00237760, 0)
STUB_VOID(002393A8, 0)
STUB_VOID(0023CE70, 1)
STUB_VOID(0023CF40, 1)
STUB_VOID(0023CF80, 0)
STUB_VOID(0023CFF0, 0)
STUB_VOID(0023E2F8, 4)
STUB_VOID(00255A88, 0)
STUB_RET(00256290, 1, 1)
STUB_VOID(002563C0, 0)
STUB_VOID(002568C0, 1)
STUB_VOID(00256EB0, 1)
STUB_RET(00258080, 1, 1)
STUB_VOID(002657C8, 1)
STUB_VOID(002657F0, 1)
STUB_VOID(002665C0, 1)
STUB_RET(002672E8, 1, 0)
STUB_VOID(002684A0, 0)
STUB_VOID(0026A728, 0)
STUB_VOID(0026A760, 0)
STUB_VOID(00274598, 2)
STUB_VOID(002A2BB0, 3)
STUB_VOID(002A2C28, 2)
STUB_VOID(002A30B0, 0)
STUB_VOID(002A3478, 1)
STUB_VOID(002A3910, 2)
STUB_RET(002B7610, 0, 0)
STUB_VOID(002B8260, 0)
STUB_VOID(002B9970, 0)
STUB_VOID(002C18B8, 1)
STUB_VOID(002CE150, 0)
STUB_VOID(002CE158, 0)
STUB_RET(002CE198, 0, 222)
STUB_VOID(002CE1A8, 0)
STUB_VOID(002D5B50, 1)
STUB_VOID(002D60C0, 0)
STUB_RET(002DA7C8, 1, 3)
STUB_RET(002DE1F8, 0, 0)
STUB_RET(0032EC38, 1, 0x00189600)
STUB_VOID(00331DF0, 2)
STUB_VOID(00331E48, 1)
STUB_RET(003332D0, 2, 0)
STUB_RET(0033C2B0, 1, 0)
STUB_RET(0033C2C8, 0, 4)
STUB_VOID(003A5FD0, 3)
STUB_VOID(003A7068, 3)
STUB_VOID(003A70E0, 4)
STUB_RET(003A72D8, 2, 0)
STUB_VOID(003A778C, 2)
STUB_VOID(003A7C70, 3)

// Custom stateful/float stubs
void f_0012F3C8(void) { record_call(0x0012F3C8u, 1, true); g_ee.fpr[0].f = 0.5f; }
void f_0012EDC0(void) { record_call(0x0012EDC0u, 1); g_ee.fpr[0].f = 0.05f; }
void f_0015F550(void) { record_call(0x0015F550u, 1); g_ee.fpr[0].f = 1.25f; }
void f_0023D080(void) { record_call(0x0023D080u, 0); g_ee.fpr[0].f = 0.75f; }
void f_0023BD58(void) { record_call(0x0023BD58u, 1, true); }
void f_0039BB28(void) { record_call(0x0039BB28u, 0, true); g_ee.fpr[0].f = 0.70710677f; }
void f_0039BD68(void) { record_call(0x0039BD68u, 0, true); g_ee.fpr[0].f = 0.70710677f; }
void f_00337718(void) { record_call(0x00337718u, 0); g_ee.r[2].sd[0] = static_cast<int32_t>(MEM_LW(kStubTimerMs)); }
void f_00211378(void) { record_call(0x00211378u, 0); g_ee.r[2].sd[0] = static_cast<int32_t>(MEM_LW(kStubViewportCnt)); }
void f_001D4B10(void) {
    record_call(0x001D4B10u, 1);
    MEM_SW(0x00189700u + 12u, MEM_LW(kStubCamMode));
    g_ee.r[2].sd[0] = 0x00189700;
}
void f_002DA480(void) {
    record_call(0x002DA480u, 1);
    g_ee.r[2].sd[0] = static_cast<int32_t>(MEM_LW(kStubCareerCarId));
}
void f_002CBCC8(void) {
    record_call(0x002CBCC8u, 0);
    g_ee.r[2].sd[0] = static_cast<int32_t>(MEM_LW(kStubAbortedRun));
}
void f_002E2D28(void) {
    record_call(0x002E2D28u, 0);
    g_ee.r[2].sd[0] = static_cast<int32_t>(MEM_LW(kStubUseCareerFlow));
}
void f_002E2E40(void) {
    record_call(0x002E2E40u, 0);
    g_ee.r[2].sd[0] = static_cast<int32_t>(MEM_LW(kStubReplayMode));
}
void f_0036E6F0(void) {
    record_call(0x0036E6F0u, 1);
    g_ee.r[2].sd[0] = static_cast<int32_t>(MEM_LW(kStubRaceDayRet));
}
void f_0011F640(void) { eod_eve_0011F640(); }
void f_002A75E0(void) {
    record_call(0x002A75E0u, 2);
    const uint32_t step = MEM_LW(kStubCarSelStep);
    MEM_SW(kStubCarSelStep, step + 1u);
    g_ee.r[2].sd[0] = (step == 0u) ? 1 : 0;
}
void f_002C7340(void) {
    record_call(0x002C7340u, 3);
    const uint32_t step = MEM_LW(kStubTrkSelStep);
    MEM_SW(kStubTrkSelStep, step + 1u);
    g_ee.r[2].sd[0] = (step == 0u) ? 1 : 0;
}
void f_00120FB8(void) {
    record_call(0x00120FB8u, 0);
    const uint32_t rem = MEM_LW(kStubEveHasMore);
    if (rem > 0u) MEM_SW(kStubEveHasMore, rem - 1u);
    g_ee.r[2].sd[0] = (rem > 0u) ? 1 : 0;
}
void f_00120650(void) { record_call(0x00120650u, 2); }
void f_002B7710(void) {
    record_call(0x002B7710u, 2);
    const uint32_t step = MEM_LW(kStubH2HJoinStep);
    MEM_SW(kStubH2HJoinStep, step + 1u);
    if (step == 0u) {
        MEM_SW(g_ee.r[4].uw[0], 2u);       // 2 local split-screen players (RT-13)
        MEM_SW(g_ee.r[5].uw[0] + 0u, 7u);  // P1 car = career
        MEM_SW(g_ee.r[5].uw[0] + 4u, 3u);  // P2 car = stock
        g_ee.r[2].sd[0] = 0;
    } else {
        g_ee.r[2].sd[0] = 1;
    }
}

// src/race_setup.cpp (setup-frame registry) also holds eod_awards_fix_humans, which no case reaches.
void f_0012A270(void) { std::abort(); }
void f_00179920(void) { std::abort(); }
void f_00213260(void) { std::abort(); }
}  // extern "C"

static void init_rodata() {
    w32(0x003C4BF8u, 0x00180000u);  // event_mgr obj
    w32(0x00180000u, 0x00180100u);  // vtable
    for (uint32_t off = 0u; off <= 120u; off += 4u) w32(0x00180100u + off, 0x00510010u);
    w32(0x00180100u + 12u, 0x00510010u);
    w32(0x00180100u + 16u, 0x00510014u);
    w32(0x00180100u + 20u, 0x00510018u);
    w32(0x00180100u + 24u, 0x0051001Cu);
    w32(0x00180100u + 32u, 0x00510020u);
    w32(0x00180100u + 64u, 0x00510024u);
    w32(0x00180100u + 76u, 0x00510028u);
    w32(0x00180100u + 84u, 0x0051002Cu);
    w32(0x00180100u + 88u, 0x00510030u);
    w32(0x00180100u + 96u, 0x00510030u);

    // Stub sections 0x00181000 & 0x00182000 share same vtable
    w32(0x00181000u, 0x00180100u);
    w32(0x00182000u, 0x00180100u);
    w32(0x00183000u, 0x00180100u);

    // Collision cb & entity wrappers
    w32(0x00189500u, 0x00189580u);
    w32(0x00189580u + 28u, 0x00510034u);
    w32(0x00188000u, 0x00188100u);
    w32(0x00188100u + 72u, 0x00510038u);
    for (int i = 0; i < 3; ++i) wf(0x00188000u + 124u + static_cast<uint32_t>(i) * 4u, i == 0 ? 1.0f : 0.0f);
    wf(0x00188000u + 7148u, 1.0f);

    // Cam orbit ctrl ptr
    w32(0x003CE9D8u, 0x0018A000u);
    wf(0x0018A000u + 4u, 0.5f);

    // Contest & car token strings
    w32(0x00189100u + 120u, 0x3F800000u);
    w32(0x00189000u + 8u, 5u);
    w32(0x00189000u, 0x001A3400u);
    w32(0x00189300u + 4u, 7u);
    wstr(0x001A2000u, "mock_val");
    wstr(0x001A2100u, "mock_tok");
    wstr(0x001A1000u, "Moth");
    wstr(0x001A1010u, "Rattler");
    wstr(0x001A1020u, "Bully");
    wstr(0x003EF0D0u, "mode_key");
    wstr(0x003EF118u, "short_key");
    wstr(0x003EF168u, "cars");
    wstr(0x003EF258u, "sub_req");
    wstr(0x003EF268u, "bad_key");
}

static void reset_ee(uint32_t a0 = 0, uint32_t a1 = 0, uint32_t a2 = 0, uint32_t a3 = 0) {
    std::memset(&g_ee, 0, sizeof(g_ee));
    g_ee.r[29].ud[0] = EE_RAM_SIZE - 0x20000u;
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
                std::fprintf(stderr, "  idx=%zu orig(fn=%08x ra=%08x a=%08x,%08x,%08x,%08x f=%08x) "
                                     "repl(fn=%08x ra=%08x a=%08x,%08x,%08x,%08x f=%08x)\n",
                             i, o.fn, o.ra, o.a0, o.a1, o.a2, o.a3, o.f12,
                             r.fn, r.ra, r.a0, r.a1, r.a2, r.a3, r.f12);
                break;
            }
        }
        ++s_failures;
    }
}

static void verify_diff_suite() {
    // 1..3. Leaf pause / unpause / crash-orbit suppression setters
    reset_ee();
    run_case("176710_pause", eod_eve_00176710);
    reset_ee();
    run_case("1766F8_unpause", eod_eve_001766F8);
    reset_ee();
    run_case("1D4078_suppress_orbit", eod_eve_001D4078);

    // 4. 001D5420 CamMotionBlurRequest
    wf(0x0048D288u, 0.3f);
    reset_ee();
    g_ee.fpr[12].f = 0.8f;
    run_case("1D5420_raise", eod_eve_001D5420);
    reset_ee();
    g_ee.fpr[12].f = 0.1f;
    run_case("1D5420_keep", eod_eve_001D5420);

    // 5. 001D5438 CamMotionBlurStep
    w32(kStubViewportCnt, 2u);
    reset_ee();
    run_case("1D5438_split", eod_eve_001D5438);
    w32(kStubViewportCnt, 1u);
    w32(kStubCamMode, 9u);
    reset_ee();
    run_case("1D5438_other_cam", eod_eve_001D5438);
    w32(kStubCamMode, 2u);
    wf(0x0048D288u, 0.75f);
    reset_ee();
    run_case("1D5438_chase_active", eod_eve_001D5438);
    w32(kStubCamMode, 12u);
    wf(0x0048D288u, 0.1f);
    reset_ee();
    run_case("1D5438_cam12_floor", eod_eve_001D5438);

    // 6. 00190B00 CarCollisionHeavyHitTrigger
    const uint32_t kCarObj = 0x001B0000u;
    const uint32_t kVec = 0x001B0100u;
    w32(kCarObj + 12u, 0x00188000u);
    w32(kCarObj + 16u, 0x00188000u);
    w32(kCarObj + 52u, 42u);
    w32(0x0044B09Cu, 1u);
    w32(0x003CE698u, 0u);
    wf(kVec + 0u, 3500.0f); wf(kVec + 4u, 0.0f); wf(kVec + 8u, 0.0f);
    reset_ee(kCarObj, kVec, 0, 0x6D);
    run_case("190B00_heavy_0x6D", eod_eve_00190B00);
    wf(kVec + 0u, 100.0f);
    reset_ee(kCarObj, kVec, 0, 2);
    run_case("190B00_light", eod_eve_00190B00);

    // 7. 001C6A50 CrashOrbitCameraUpdate across elapsed brackets
    const uint32_t kCamObj = 0x001B1000u;
    std::memset(g_ram + kCamObj, 0, 256);
    for (int i = 0; i < 3; ++i) {
        wf(kCamObj + 84u + static_cast<uint32_t>(i * 16), 1.0f);
        wf(kCamObj + 136u + static_cast<uint32_t>(i * 16), 1.0f);
    }
    wf(kCamObj + 84u + 36u, 10.0f);
    wf(kCamObj + 136u + 36u, 15.0f); wf(kCamObj + 136u + 40u, 2.0f);
    w32(0x0048D284u, 9u);
    const uint32_t orbit_ms[4] = {1200u, 2500u, 3700u, 5000u};
    for (uint32_t ms : orbit_ms) {
        wf(0x0048D280u, 1.0f);
        w32(kStubTimerMs, ms);
        reset_ee(kCamObj);
        run_case("1C6A50_orbit", eod_eve_001C6A50);
    }

    // 8. 00267310 IncidentIsHumanCar
    g_ram[0x004A0CECu] = 2;
    g_ram[0x004A0CE8u] = 5;
    g_ram[0x004A0CE9u] = 11;
    reset_ee(11); run_case("267310_hit", eod_eve_00267310);
    reset_ee(99); run_case("267310_miss", eod_eve_00267310);

    // 9. 00266AD8 IncidentEvaluateAndTriggerCrashCam
    const uint32_t kIncList = 0x001B2000u;
    const uint32_t kIncItem = 0x001B2100u;
    g_ram[0x004A0CECu] = 1;
    g_ram[0x004A0CE8u] = 5;
    wf(0x004A0CCCu, 20.0f);
    wf(0x004A0CD4u, 0.0f);
    w32(kIncItem + 0u, 10u);
    w32(kIncItem + 4u, 5u);
    w32(kIncItem + 8u, 1u);
    w32(kIncItem + 12u, 1u);
    w32(kIncItem + 52u, 7u);
    w32(kIncItem + 56u, 1u);
    w32(kIncItem + 112u, 1u);
    wf(kIncItem + 104u, 2.75f);
    reset_ee(kIncList, kIncItem, 0);
    run_case("266AD8_arm_crash_cam", eod_eve_00266AD8);

    w32(kIncList, 1u);
    w32(kIncList + 4u, 10u);
    w32(kIncList + 8u, 5u);
    w32(kIncList + 56u, 9u);
    w32(kIncItem + 0u, 3u);
    reset_ee(kIncList, kIncItem, 0);
    run_case("266AD8_scan_list", eod_eve_00266AD8);

    // 10. 00257630 IncidentMonitorTick
    const uint32_t kTickInfo = 0x001B3000u;
    wf(kTickInfo + 0u, 0.2f);
    w32(kTickInfo + 4u, 3u);
    w32(kTickInfo + 8u, 1u);
    w32(kTickInfo + 12u, 1u);
    wf(kTickInfo + 16u, 2.0f);
    g_ram[kTickInfo + 20u] = 1;
    w32(kTickInfo + 24u, 5u);
    w32(0x003D22BCu, 0u);
    w32(0x004A0CD8u, 1u);
    wf(0x004A0CCCu, 20.0f);
    wf(0x004A0CD4u, 19.5f);
    wf(0x004A0CC0u, 3.0f);
    reset_ee(kTickInfo);
    run_case("257630_fire_crash_orbit", eod_eve_00257630);

    // 11..12. 00120BE8 SelectEvent & 00120650 EventSetupSelectInitial
    reset_ee(3);
    run_case("120BE8_select_event", eod_eve_00120BE8);
    w32(0x004394F0u, 1u);
    w32(0x001B4010u, 0u);
    reset_ee(0x001B4000u, 0x001B4010u);
    run_case("120650_setup_initial", eod_eve_00120650);
    w32(0x004394F0u, 3u);
    reset_ee(0x001B4000u, 0x001B4010u);
    run_case("120650_skip_mode3", eod_eve_00120650);

    // 13..14. 0011F640 RaceDayDo & 00114860 ContestRun
    w32(kStubReplayMode, 1u);
    w32(0x004394E0u, 4u);
    w32(kStubRaceDayRet, 1u);
    reset_ee(0x001B5000u);
    run_case("11F640_raceday", eod_eve_0011F640);
    w32(0x003C4118u + 4u, 10u);
    w32(0x003C4118u + 32u, 11u);
    w32(0x003C4118u + 60u, 12u);
    w32(0x003C4118u + 88u, 13u);
    // The contest is a race-setup WD in the grown layout (battle_layout::setup_off); in the game it is
    // a live owner frame, so the lifted original's eod_setup_fix moves its tail reads the same way.
    const uint32_t kContest = 0x001B6000u;
    eod_setup_enter(kContest);
    w32(kContest + battle_layout::setup_off(2468u), 0x8000u);
    w32(kContest + battle_layout::setup_off(2480u), 2u);
    w32(kContest + battle_layout::setup_off(2484u), 1u);
    w32(kStubAbortedRun, 1u);
    reset_ee(kContest, 0);
    run_case("114860_contest_run", eod_eve_00114860);

    // 15..16. 002A2C98 GameDoSingle & 002A3220 GameDoHeadToHead
    w32(kStubCarSelStep, 0u);
    w32(kStubTrkSelStep, 0u);
    w32(kStubEveHasMore, 1u);
    w32(kStubCareerCarId, 7u);
    w32(kStubUseCareerFlow, 0u);
    w32(0x003D7BB0u, 0u);
    reset_ee();
    run_case("2A2C98_single_career_event", eod_eve_002A2C98);

    w32(kStubH2HJoinStep, 0u);
    w32(kStubCareerCarId, 7u);
    reset_ee();
    run_case("2A3220_head_to_head_2p", eod_eve_002A3220);

    // 17. 00123B98 EveLoadContest (with 00123EE0 7-unique-chassis check)
    w32(kStubTotalCars, 3u);
    w32(kStubSubSecIdx, 0u);
    w32(0x003C4CF8u, 0u);
    w32(0x003C4C04u, 1u);
    const uint32_t kContestOut = 0x001B7000u;
    reset_ee(kContestOut, 5, 0x00183000u);
    run_case("123B98_eve_load_contest", eod_eve_00123B98);
}

static void verify_phase2_hooks() {
    // Runs with EOD_DIFF= (bypass hooks alter behavior relative to PS2 orig).
    eod_eve_set_online_slowmo_bypass(1);
    wf(0x0048D288u, 0.25f);
    reset_ee();
    g_ee.fpr[12].f = 0.8f;
    eod_eve_001D5420();
    if (MEM_LW(0x0048D288u) != 0x3E800000u) {
        std::fprintf(stderr, "FAIL [hook_slowmo_blur]: expected 0048D288 unchanged, got %08x\n",
                     MEM_LW(0x0048D288u));
        ++s_failures;
    }

    w32(0x004A0CD8u, 0u);
    reset_ee(0x001B2000u, 0x001B2100u, 0);
    eod_eve_00266AD8();
    if (MEM_LW(0x004A0CD8u) != 0u) {
        std::fprintf(stderr, "FAIL [hook_crash_cam_arm]: expected 004A0CD8=0\n");
        ++s_failures;
    }
    eod_eve_set_online_slowmo_bypass(0);

    // Unique chassis limit override (> 7 chassis without calling Panic 0x00331DF0)
    eod_eve_set_unique_chassis_limit(14);
    w32(kStubTotalCars, 10u);
    w32(kStubSubSecIdx, 0u);
    w32(0x003C4CF8u, 0u);
    reset_ee(0x001B7000u, 5, 0x00183000u);
    s_calls_repl.clear();
    eod_eve_00123B98();
    for (const auto &c : s_calls_repl) {
        if (c.fn == 0x00331DF0u && c.ra == 0x00123F00u) {
            std::fprintf(stderr, "FAIL [hook_chassis_cap]: hit 0x00123EE0 Panic at 10 chassis with limit=14\n");
            ++s_failures;
        }
    }
    eod_eve_set_unique_chassis_limit(7);
}

int main(int argc, char **argv) {
    std::vector<uint8_t> ram(EE_RAM_SIZE, 0);
    g_ram = ram.data();
    g_vu0.mem = s_vu0_mem;
    g_vu0.mem_mask = sizeof(s_vu0_mem) - 1;
    init_rodata();

    const bool hooks_mode = (argc > 1 && std::strcmp(argv[1], "hooks") == 0);
    if (hooks_mode) {
        verify_phase2_hooks();
    } else {
        verify_diff_suite();
    }

    if (s_failures != 0) {
        std::fprintf(stderr, "decomp_session_eve_test (%s): %d FAILURE(S)\n",
                     hooks_mode ? "hooks" : "diff", s_failures);
        return 1;
    }
    std::printf("decomp_session_eve_test (%s): ALL PASSED\n", hooks_mode ? "hooks" : "diff");
    return 0;
}
