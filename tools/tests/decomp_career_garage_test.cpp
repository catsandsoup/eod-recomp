// tools/tests/decomp_career_garage_test.cpp - Bit-exact differential verification
// of all 10 Task T8 Career/Garage/Upgrade decompiled functions against their real
// recompiled originals (rec_079.c, rec_080.c, rec_081.c) via diff_run + exact
// register/RAM/call-trace comparison.
#include "core/cpu.h"
#include "core/diff_harness.h"
#include "core/memory.h"
#include "decomp_career_garage.h"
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

static std::vector<CallEvent> s_calls;

static void record_call(uint32_t fn, int n_args = 0, bool uses_f12 = false) {
    s_calls.push_back({
        fn,
        g_ee.r[31].uw[0],
        n_args >= 1 ? g_ee.r[4].uw[0] : 0u,
        n_args >= 2 ? g_ee.r[5].uw[0] : 0u,
        n_args >= 3 ? g_ee.r[6].uw[0] : 0u,
        n_args >= 4 ? g_ee.r[7].uw[0] : 0u,
        uses_f12 ? g_ee.fpr[12].u : 0u,
    });
}

// Configurable stub state for deterministic multi-branch testing.
// Stateful stubs (money, RNG cursor) live in guest RAM so diff_run snapshots &
// restores them identically across the original and replacement runs.
static constexpr uint32_t kGuestStubMoneyAddr  = 0x001F0000u;
static constexpr uint32_t kGuestStubRngPosAddr = 0x001F0004u;

static inline int32_t get_stub_money() { return static_cast<int32_t>(MEM_LW(kGuestStubMoneyAddr)); }
static inline void set_stub_money(int32_t v) { MEM_SW(kGuestStubMoneyAddr, static_cast<uint32_t>(v)); }
static inline uint32_t get_stub_rng_pos() { return MEM_LW(kGuestStubRngPosAddr); }
static inline void set_stub_rng_pos(uint32_t v) { MEM_SW(kGuestStubRngPosAddr, v); }

static int32_t s_stub_rank = 10;
static int32_t s_stub_eve_place = 1;
static int32_t s_stub_rng_seq[16] = {2, 7, 1, 5, 8, 0, 3, 4, 6, 2, 1, 0, 3, 4, 5, 6};
static int32_t s_stub_get_part_ret = 0;
static int32_t s_stub_get_part_out_key = -1;
static bool s_stub_get_part_write_out = false;
static uint32_t s_stub_part_rec_addr = 0x00120000u;
static int32_t s_stub_part_price = 250;
static int32_t s_stub_cur_car_slot = 0;
static int32_t s_stub_parts_resale = 100;
static float s_stub_car_damage = 0.25f;

extern "C" {
void f_002E35F0_orig(void);
void f_002E5200_orig(void);
void f_002E6C78_orig(void);
void f_002E3BC8_orig(void);
void f_002E3E70_orig(void);
void f_002DFDF8_orig(void);
void f_002DED18_orig(void);
void f_002E1BB0_orig(void);
void f_002E1BC0_orig(void);
void f_002E1380_orig(void);

void ee_service_interrupts(void) { std::abort(); }
void ee_call(uint32_t) { std::abort(); }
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

// ---- Callee stubs (deterministic, identical on both orig and decomp sides) ----
void f_0012F4F0(void) {
    record_call(0x0012F4F0u, 2);
    const int32_t max_v = g_ee.r[5].sw[0];
    const uint32_t pos = get_stub_rng_pos();
    set_stub_rng_pos(pos + 1u);
    const int32_t v = s_stub_rng_seq[pos & 15u] % (max_v > 0 ? max_v : 1);
    g_ee.r[2].sd[0] = v;
}

void f_002DD1C8(void) {
    record_call(0x002DD1C8u, 1);
    const uint32_t dst = g_ee.r[4].uw[0];
    std::memset(g_ram + dst, 0, 0x4Cu);
    MEM_SW(dst + 0x00u, 1u);
    for (uint32_t off = 4u; off < 0x4Cu; off += 4u) MEM_SW(dst + off, 0x3F800000u);
    g_ee.r[2].sd[0] = 1;
}

void f_002DD448(void) {
    record_call(0x002DD448u, 1);
    const uint32_t dst = g_ee.r[4].uw[0];
    std::memset(g_ram + dst, 0x80, 0x290u);
    std::memset(g_ram + dst + 0x290u, 0, 0x1Cu);
    g_ee.r[2].sd[0] = 0;
}

void f_002DD4E0(void) {
    record_call(0x002DD4E0u, 1);
    g_ee.fpr[0].u = MEM_LW(g_ee.r[4].uw[0] + 656u);
}

void f_002DE288(void) {
    record_call(0x002DE288u, 3);
    g_ee.r[2].sd[0] = 0;
}

void f_002DFC68(void) {
    record_call(0x002DFC68u, 2);
    g_ee.r[2].sd[0] = s_stub_part_price;
}

void f_002DFE38(void) {
    record_call(0x002DFE38u, 1);
    g_ee.r[2].sd[0] = static_cast<int32_t>(s_stub_part_rec_addr);
}

void f_002DFF98(void) {
    record_call(0x002DFF98u, 2);
    g_ee.r[2].sd[0] = 0;
}

void f_002E0F10(void) {
    record_call(0x002E0F10u, 0);
    g_ee.r[2].sd[0] = s_stub_rank;
}

void f_002E1560(void) {
    record_call(0x002E1560u, 2);
    const uint32_t dst = g_ee.r[5].uw[0];
    std::memset(g_ram + dst, 0x80, 0x2ACu);
    FReg f;
    f.f = s_stub_car_damage;
    MEM_SW(dst + 656u, f.u);
}

void f_002E1870(void) {
    record_call(0x002E1870u, 3);
    if (s_stub_get_part_write_out) {
        MEM_SW(g_ee.r[6].uw[0], static_cast<uint32_t>(s_stub_get_part_out_key));
    }
    g_ee.r[2].sd[0] = s_stub_get_part_ret;
}

void f_002E1960(void) {
    record_call(0x002E1960u, 3);
    g_ee.r[2].sd[0] = 1;
}

void f_002E1D48(void) {
    record_call(0x002E1D48u, 1);
    set_stub_money(get_stub_money() - g_ee.r[4].sw[0]);
}

void f_002E1D98(void) {
    record_call(0x002E1D98u, 0);
    g_ee.r[2].sd[0] = get_stub_money();
}

void f_002E34B0(void) {
    record_call(0x002E34B0u, 1);
    MEM_SW(g_ee.r[4].uw[0], static_cast<uint32_t>(s_stub_cur_car_slot));
    g_ee.r[2].sd[0] = static_cast<int32_t>(0x004AB0E0u + static_cast<uint32_t>(s_stub_cur_car_slot) * 0x14u);
}

void f_002E3A90(void) {
    record_call(0x002E3A90u, 1);
    // Map chassis name pointer -> matching ASCarList index deterministically.
    const uint32_t name_ptr = g_ee.r[4].uw[0];
    const uint32_t cars = MEM_LW(0x003D93C0u);
    for (int32_t i = 0; i < 32; ++i) {
        if (MEM_LW(cars + static_cast<uint32_t>(i) * 0x14u + 0x0Cu) == name_ptr) {
            g_ee.r[2].sd[0] = i;
            return;
        }
    }
    g_ee.r[2].sd[0] = 0;
}

void f_002E3D20(void) {
    record_call(0x002E3D20u, 1);
    g_ee.r[2].sd[0] = s_stub_parts_resale;
}

void f_002E3E70(void) {
    // Nested wrapped call from 0x002E3BC8 routes through decomp_career_get_used_value
    decomp_career_get_used_value();
}

void f_002E3EB0(void) {
    record_call(0x002E3EB0u, 1);
    const int32_t budget = g_ee.r[4].sw[0];
    const uint32_t chassis = MEM_LW(0x003D93B8u);
    int32_t best = 0;
    int32_t best_price = static_cast<int32_t>(MEM_LW(chassis + 4u));
    for (int32_t i = 1; i < 12; ++i) {
        const int32_t p = static_cast<int32_t>(MEM_LW(chassis + static_cast<uint32_t>(i) * 8u + 4u));
        if (p > best_price && p <= budget) {
            best = i;
            best_price = p;
        }
    }
    g_ee.r[2].sd[0] = best;
}

void f_002E3F20(void) {
    record_call(0x002E3F20u, 1, true);
    const int32_t slot = g_ee.r[4].sw[0];
    const int32_t price = static_cast<int32_t>(MEM_LW(0x004AB0E0u + static_cast<uint32_t>(slot) * 0x14u + 8u));
    g_ee.r[2].sd[0] = static_cast<int32_t>(static_cast<float>(price) * (1.0f - g_ee.fpr[12].f));
}

void f_002E6EF0(void) {
    record_call(0x002E6EF0u, 1);
    g_ee.r[2].sd[0] = s_stub_eve_place;
}

void f_00331DF0(void) {
    record_call(0x00331DF0u, 2);
    g_ee.r[2].sd[0] = -999;
}

void f_00331E48(void) {
    record_call(0x00331E48u, 1);
    g_ee.r[2].sd[0] = 0;
}

void f_0039BA50(void) {
    record_call(0x0039BA50u, 0, true);
    g_ee.fpr[0].f = std::ceil(g_ee.fpr[12].f);
}
}  // extern "C"

static void check(bool ok, const char *msg) {
    if (!ok) {
        std::fprintf(stderr, "FAIL: %s\n", msg);
        ++s_failures;
    }
}

struct StubSnapshot {
    int32_t money;
    uint32_t rng_pos;
};

static void verify_exact(const char *label, void (*decomp_fn)(void), void (*orig_fn)(void), uint32_t ram_check_lo, uint32_t ram_check_hi) {
    const uint32_t sp = 0x00700000u;
    g_ee.r[29].sd[0] = static_cast<int32_t>(sp);
    g_ee.r[31].ud[0] = 0x00CAFE00ull;
    for (int r = 16; r <= 23; ++r) g_ee.r[r].ud[0] = 0x11110000ull + static_cast<uint64_t>(r);
    g_ee.r[28].ud[0] = 0x003E0000ull;
    g_ee.r[30].ud[0] = 0x22220030ull;
    for (int f = 20; f <= 31; ++f) g_ee.fpr[f].u = 0x3F800000u + static_cast<uint32_t>(f);

    const EEState entry_ee = g_ee;
    const StubSnapshot entry_stub{get_stub_money(), get_stub_rng_pos()};
    std::vector<uint8_t> entry_ram(g_ram + ram_check_lo, g_ram + ram_check_hi);

    // 1. Run recompiled original
    s_calls.clear();
    orig_fn();
    const EEState orig_ee = g_ee;
    const std::vector<CallEvent> orig_calls = s_calls;
    std::vector<uint8_t> orig_ram(g_ram + ram_check_lo, g_ram + ram_check_hi);

    // 2. Restore entry state and run decomp (which also invokes diff_run when EOD_DIFF is set)
    g_ee = entry_ee;
    set_stub_money(entry_stub.money);
    set_stub_rng_pos(entry_stub.rng_pos);
    std::memcpy(g_ram + ram_check_lo, entry_ram.data(), entry_ram.size());

    s_calls.clear();
    decomp_fn();
    const EEState new_ee = g_ee;
    const std::vector<CallEvent> new_calls = s_calls;
    std::vector<uint8_t> new_ram(g_ram + ram_check_lo, g_ram + ram_check_hi);

    const int kCheckedGpr[] = {2, 16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30, 31};
    for (int r : kCheckedGpr) {
        if (std::memcmp(&new_ee.r[r], &orig_ee.r[r], 16) != 0) {
            std::fprintf(stderr, "FAIL [%s]: r%d new=%016llx orig=%016llx\n", label, r,
                         (unsigned long long)new_ee.r[r].ud[0], (unsigned long long)orig_ee.r[r].ud[0]);
            ++s_failures;
        }
    }
    for (int f = 20; f <= 31; ++f) {
        if (new_ee.fpr[f].u != orig_ee.fpr[f].u) {
            std::fprintf(stderr, "FAIL [%s]: f%d new=%08x orig=%08x\n", label, f, new_ee.fpr[f].u, orig_ee.fpr[f].u);
            ++s_failures;
        }
    }
    if (new_ram != orig_ram) {
        for (size_t i = 0; i < new_ram.size(); ++i) {
            if (new_ram[i] != orig_ram[i]) {
                std::fprintf(stderr, "FAIL [%s]: RAM mismatch at 0x%08x new=%02x orig=%02x\n", label,
                             ram_check_lo + static_cast<uint32_t>(i), new_ram[i], orig_ram[i]);
                ++s_failures;
                break;
            }
        }
    }
    if (new_calls != orig_calls) {
        // When EOD_DIFF is active, diff_run executes BOTH sides, so s_calls contains orig + new concatenated.
        if (new_calls.size() == orig_calls.size() * 2) {
            bool ok_pair = true;
            for (size_t i = 0; i < orig_calls.size(); ++i) {
                if (!(new_calls[i] == orig_calls[i]) || !(new_calls[orig_calls.size() + i] == orig_calls[i])) {
                    ok_pair = false;
                    break;
                }
            }
            if (!ok_pair) {
                std::fprintf(stderr, "FAIL [%s]: call trace mismatch under EOD_DIFF\n", label);
                ++s_failures;
            }
        } else {
            std::fprintf(stderr, "FAIL [%s]: call trace count new=%zu orig=%zu\n", label, new_calls.size(), orig_calls.size());
            ++s_failures;
        }
    }
}

int main() {
    std::vector<uint8_t> ram(EE_RAM_SIZE, 0);
    g_ram = ram.data();
    g_vu0.mem = s_vu0_mem;
    g_vu0.mem_mask = sizeof(s_vu0_mem) - 1;

    // -------------------------------------------------------------------------
    // 1. 0x002E35F0 — AutoShopSetAvailable
    // -------------------------------------------------------------------------
    {
        const uint32_t chassis = 0x00100000u;
        const uint32_t cars = 0x00101000u;
        const uint32_t names = 0x00102000u;
        const uint32_t out = 0x00103000u;
        MEM_SW(0x003D93B8u, chassis);
        MEM_SW(0x003D93BCu, 12u);
        MEM_SW(0x003D93C0u, cars);
        MEM_SW(0x003D93C4u, 12u);
        for (uint32_t i = 0; i < 12u; ++i) {
            MEM_SW(chassis + i * 8u, names + i * 16u);
            MEM_SW(chassis + i * 8u + 4u, 60u + i * 150u);
            MEM_SW(cars + i * 0x14u + 0u, i);
            MEM_SW(cars + i * 0x14u + 4u, 800u + i);
            MEM_SW(cars + i * 0x14u + 8u, 60u + i * 150u);
            MEM_SW(cars + i * 0x14u + 0xCu, names + i * 16u);
        }
        MEM_SW(0x004AB0E0u + 8u, 400u);
        MEM_SW(0x004AB0E0u + 0x14u + 8u, 700u);

        // Case A: 2 owned cars, normal min_cap = 10
        MEM_SW(0x003D93C8u, 2u);
        set_stub_money(600);
        set_stub_rng_pos(0);
        g_ee.r[4].sd[0] = static_cast<int32_t>(out);
        g_ee.r[5].sd[0] = 10;
        verify_exact("AutoShopSetAvailable_owned2_cap10", decomp_auto_shop_set_available, f_002E35F0_orig, 0x00103000u, 0x004AB200u);
        check(MEM_LW(0x003D93D0u) == 5u, "AutoShopSetAvailable sets shop count = 5");

        // Case B: 0 owned cars, low min_cap = 1 (forces RNG fill for slots 2..4)
        MEM_SW(0x003D93C8u, 0u);
        set_stub_money(100);
        set_stub_rng_pos(0);
        g_ee.r[4].sd[0] = static_cast<int32_t>(out);
        g_ee.r[5].sd[0] = 1;
        verify_exact("AutoShopSetAvailable_owned0_cap1_rngfill", decomp_auto_shop_set_available, f_002E35F0_orig, 0x00103000u, 0x004AB200u);

        // Case C: min_cap = -1 (skips both wealth and cash loops, fills all 5 via RNG)
        set_stub_rng_pos(0);
        g_ee.r[4].sd[0] = static_cast<int32_t>(out);
        g_ee.r[5].sd[0] = -1;
        verify_exact("AutoShopSetAvailable_negcap", decomp_auto_shop_set_available, f_002E35F0_orig, 0x00103000u, 0x004AB200u);

        // Test all 4 mod-4 remainders for start_wealth in the unrolled loop
        for (int32_t cap = 4; cap <= 7; ++cap) {
            MEM_SW(0x003D93C8u, 0u);
            set_stub_money(3000);
            set_stub_rng_pos(0);
            g_ee.r[4].sd[0] = static_cast<int32_t>(out);
            g_ee.r[5].sd[0] = cap;
            verify_exact("AutoShopSetAvailable_mod4", decomp_auto_shop_set_available, f_002E35F0_orig, 0x00103000u, 0x004AB200u);
        }
    }

    // -------------------------------------------------------------------------
    // 2. 0x002E5200 — CareerCheckEveRankGate
    // -------------------------------------------------------------------------
    {
        MEM_SW(0x004AB158u + 0u, 3u);
        MEM_SW(0x004AB158u + 4u, 80u);  // min_rank
        MEM_SW(0x004AB158u + 8u, 40u);  // max_rank
        const int32_t test_ranks[] = {0, 39, 40, 41, 60, 80, 81, 99};
        for (int32_t r : test_ranks) {
            g_ee.r[4].sd[0] = r;
            g_ee.r[5].sd[0] = 0;
            verify_exact("CareerCheckEveRankGate", decomp_career_check_eve_rank_gate, f_002E5200_orig, 0x004AB150u, 0x004AB180u);
        }
    }

    // -------------------------------------------------------------------------
    // 3. 0x002E6C78 — CareerUpdateRankAfterEve
    // -------------------------------------------------------------------------
    {
        const struct { int32_t rank; int32_t place; } cases[] = {
            {99, 1}, {99, 5}, {99, 6}, {99, 8},
            {5, 1}, {5, 2}, {4, 1}, {2, 1},
            {1, 1}, {1, 2}, {1, 6},
            {0, 1}, {0, 3}, {0, 6},
            {-2, 6},
        };
        for (const auto &c : cases) {
            s_stub_rank = c.rank;
            s_stub_eve_place = c.place;
            g_ee.r[4].sd[0] = 0;
            g_ee.r[5].sd[0] = 0x00110000;
            verify_exact("CareerUpdateRankAfterEve", decomp_career_update_rank_after_eve, f_002E6C78_orig, 0x00110000u, 0x00110100u);
        }
    }

    // -------------------------------------------------------------------------
    // 4. 0x002E3BC8 — CareerCalcDepreciation & 5. 0x002E3E70 — CareerGetUsedValue
    // -------------------------------------------------------------------------
    {
        MEM_SW(0x004AB0E0u + 0x14u * 0u + 8u, 1000u);
        MEM_SW(0x004AB0E0u + 0x14u * 1u + 8u, 25u);   // small price to exercise min_keep=5
        MEM_SW(0x004AB0E0u + 0x14u * 2u + 8u, 9999u);

        for (int32_t slot = 0; slot < 3; ++slot) {
            g_ee.r[4].sd[0] = slot;
            verify_exact("CareerGetUsedValue", decomp_career_get_used_value, f_002E3E70_orig, 0x004AB0E0u, 0x004AB130u);
        }

        // Normal depreciation (no floor clamp)
        s_stub_cur_car_slot = 0;
        s_stub_parts_resale = 300;
        g_ee.r[4].sd[0] = 0;
        g_ee.fpr[12].f = 0.25f;
        verify_exact("CareerCalcDepreciation_normal", decomp_career_calc_depreciation, f_002E3BC8_orig, 0x004AB0E0u, 0x004AB130u);

        // Severe damage triggering floor clamp (cur_total - dep_f < min_keep)
        s_stub_cur_car_slot = 1;
        s_stub_parts_resale = 0;
        g_ee.r[4].sd[0] = 1;
        g_ee.fpr[12].f = 10.0f;
        verify_exact("CareerCalcDepreciation_floor_clamp", decomp_career_calc_depreciation, f_002E3BC8_orig, 0x004AB0E0u, 0x004AB130u);

        // Zero damage
        s_stub_cur_car_slot = 2;
        s_stub_parts_resale = 500;
        g_ee.r[4].sd[0] = 2;
        g_ee.fpr[12].f = 0.0f;
        verify_exact("CareerCalcDepreciation_zero", decomp_career_calc_depreciation, f_002E3BC8_orig, 0x004AB0E0u, 0x004AB130u);
    }

    // -------------------------------------------------------------------------
    // 6. 0x002DFDF8 — CareerPartCompatMask
    // -------------------------------------------------------------------------
    {
        MEM_SW(0x004AAF88u + 0u, 0x00000007u);
        MEM_SW(0x004AAF88u + 4u, 0x0000001Fu);
        MEM_SW(0x004AAF88u + 8u, 0x000000FFu);
        MEM_SW(0x004AAF88u + 12u, 0x80000001u);
        for (int32_t cls = 0; cls < 4; ++cls) {
            g_ee.r[4].sd[0] = cls;
            verify_exact("CareerPartCompatMask", decomp_career_part_compat_mask, f_002DFDF8_orig, 0x004AAF80u, 0x004AAFA0u);
        }
    }

    // -------------------------------------------------------------------------
    // 7. 0x002DED18 — CareerValidatePartPurchase
    // -------------------------------------------------------------------------
    {
        MEM_SW(s_stub_part_rec_addr + 20u, 42u);  // part key
        MEM_SW(s_stub_part_rec_addr + 28u, 1u);   // category = suspension

        // Case A: Already has part in category (f_002E1870 returns 1 -> return 2)
        set_stub_money(1000);
        s_stub_part_price = 200;
        s_stub_get_part_ret = 1;
        s_stub_get_part_write_out = true;
        s_stub_get_part_out_key = 9;
        g_ee.r[4].sd[0] = 42;
        g_ee.r[5].sd[0] = 0;
        verify_exact("CareerValidatePartPurchase_dup_cat", decomp_career_validate_part_purchase, f_002DED18_orig, 0x00120000u, 0x00120100u);

        // Case B: Insufficient funds (cash < price -> return 0)
        set_stub_money(100);
        s_stub_part_price = 250;
        s_stub_get_part_ret = 0;
        s_stub_get_part_write_out = false;
        g_ee.r[4].sd[0] = 42;
        g_ee.r[5].sd[0] = 0;
        verify_exact("CareerValidatePartPurchase_no_funds", decomp_career_validate_part_purchase, f_002DED18_orig, 0x00120000u, 0x00120100u);

        // Case C: Existing key == part_key (edge branch -> DebugPrintf + return 2)
        set_stub_money(1000);
        s_stub_part_price = 250;
        s_stub_get_part_ret = 0;
        s_stub_get_part_write_out = true;
        s_stub_get_part_out_key = 42;
        g_ee.r[4].sd[0] = 42;
        g_ee.r[5].sd[0] = 0;
        verify_exact("CareerValidatePartPurchase_same_key", decomp_career_validate_part_purchase, f_002DED18_orig, 0x00120000u, 0x00120100u);

        // Case D: Existing key != -1 && != part_key (calls f_002DFF98 then installs -> return 4)
        set_stub_money(1000);
        s_stub_part_price = 250;
        s_stub_get_part_ret = 0;
        s_stub_get_part_write_out = true;
        s_stub_get_part_out_key = 17;
        g_ee.r[4].sd[0] = 42;
        g_ee.r[5].sd[0] = 0;
        verify_exact("CareerValidatePartPurchase_replace_old", decomp_career_validate_part_purchase, f_002DED18_orig, 0x00120000u, 0x00120100u);

        // Case E: Clean fresh install (existing == -1 -> installs, deducts cash, applies tuning -> return 4)
        set_stub_money(1000);
        s_stub_part_price = 250;
        s_stub_get_part_ret = 0;
        s_stub_get_part_write_out = false;
        g_ee.r[4].sd[0] = 42;
        g_ee.r[5].sd[0] = 1;
        verify_exact("CareerValidatePartPurchase_fresh", decomp_career_validate_part_purchase, f_002DED18_orig, 0x00120000u, 0x00120100u);
    }

    // -------------------------------------------------------------------------
    // 8. 0x002E1BB0 — CareerGarageGetCount
    // 9. 0x002E1BC0 — CareerGarageAddCar
    // 10. 0x002E1380 — CareerGarageGetTuning
    // -------------------------------------------------------------------------
    {
        const uint32_t cdb = 0x00130000u;
        MEM_SW(0x003D9398u, cdb);
        MEM_SW(cdb + 0x0Cu, 0u);

        // GetCount when 0
        verify_exact("CareerGarageGetCount_0", decomp_career_garage_get_count, f_002E1BB0_orig, cdb, cdb + 0xD00u);

        // AddCar #0 (vehicle 65) and #1 (vehicle 812)
        g_ee.r[4].sd[0] = 65;
        verify_exact("CareerGarageAddCar_0", decomp_career_garage_add_car, f_002E1BC0_orig, cdb, cdb + 0xD00u);
        check(MEM_LW(cdb + 0x0Cu) == 1u, "car_count incremented to 1");

        g_ee.r[4].sd[0] = 812;
        verify_exact("CareerGarageAddCar_1", decomp_career_garage_add_car, f_002E1BC0_orig, cdb, cdb + 0xD00u);
        check(MEM_LW(cdb + 0x0Cu) == 2u, "car_count incremented to 2");

        verify_exact("CareerGarageGetCount_2", decomp_career_garage_get_count, f_002E1BB0_orig, cdb, cdb + 0xD00u);

        // Fill distinctive bytes into slot 1's CarTuningBlock (+0x68 + 0x300 + 0x08)
        const uint32_t slot1_tuning = cdb + 0x68u + 0x300u + 0x08u;
        for (uint32_t i = 0; i < 0x4Cu; ++i) g_ram[slot1_tuning + i] = static_cast<uint8_t>(0xA0u + i);

        // GetTuning: 8-byte aligned destination (takes aligned LD/SD fast path in orig)
        g_ee.r[4].sd[0] = 812;
        g_ee.r[5].sd[0] = 0x00140000;
        verify_exact("CareerGarageGetTuning_aligned", decomp_career_garage_get_tuning, f_002E1380_orig, 0x00140000u, 0x00140100u);

        // GetTuning: unaligned destination (takes LDL/LDR/SDL/SDR path in orig)
        g_ee.r[4].sd[0] = 812;
        g_ee.r[5].sd[0] = 0x00140004;
        verify_exact("CareerGarageGetTuning_unaligned", decomp_career_garage_get_tuning, f_002E1380_orig, 0x00140000u, 0x00140100u);

        // GetTuning: vehicle not found (tail-calls Panic f_00331DF0)
        g_ee.r[4].sd[0] = 9999;
        g_ee.r[5].sd[0] = 0x00140000;
        verify_exact("CareerGarageGetTuning_notfound_panic", decomp_career_garage_get_tuning, f_002E1380_orig, 0x00140000u, 0x00140100u);
    }

    diff_report();
    if (s_failures) {
        std::fprintf(stderr, "decomp_career_garage_test: %d failure(s)\n", s_failures);
        return 1;
    }
    std::puts("decomp_career_garage_test: ALL 10 FUNCTIONS PASS (0 mismatches)");
    return 0;
}
