// Per-car native tables sized by the grid (src/battle_layout.h kMaxCars) instead of twenty.
//
// 0x2134A0 CarMgrInit as readable C++ (config/hle.txt replace): native allocates CarMgr::info with
// 0x1818 bytes (20 records of 0x12C, counters, index tables A/B of 20 words) and fills A[i] = B[i] = i.
// The grown layout is battle_layout::kCarMgr*; tools/recomp.py IMM_REMAP moves the field accesses of
// 0x212FE0..0x213450 to it.
#include "battle_layout.h"

#include "core/cpu.h"
#include "core/memory.h"

extern "C" {
void f_00335D10(void);  // ProfilerRegister(name) -> tag
void f_0012E870(void);  // MemAllocNamed(bytes, name) -> block
}

namespace {
constexpr uint32_t kCarMgrTag = 0x003D1B14;
constexpr uint32_t kCarMgrInfo = 0x00495D80;
constexpr uint32_t kNameCarMgr = 0x004065C8;      // "CarMgr"
constexpr uint32_t kNameCarMgrInfo = 0x004065D0;  // "CarMgr::info"
} // namespace

extern "C" void f_002134A0(void) {
    using namespace battle_layout;
    const uint64_t ra = g_ee.r[31].ud[0], s0 = g_ee.r[16].ud[0];
    g_ee.r[4].ud[0] = kNameCarMgr;
    f_00335D10();
    ee_w32(kCarMgrTag, g_ee.r[2].uw[0]);
    g_ee.r[4].ud[0] = kCarMgrSize;
    g_ee.r[5].ud[0] = kNameCarMgrInfo;
    f_0012E870();
    const uint32_t info = g_ee.r[2].uw[0];
    ee_w32(kCarMgrInfo, info);
    for (uint32_t i = 0; i < kMaxCars; ++i) {
        ee_w32(info + kCarMgrTableA + 4 * i, i);
        ee_w32(info + kCarMgrTableB + 4 * i, i);
    }
    g_ee.r[31].ud[0] = ra;
    g_ee.r[16].ud[0] = s0;
}
