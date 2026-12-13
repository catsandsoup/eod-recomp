// decomp_ghost_race.cpp - ghost race manager (global block at 0x00437DA8) rebuilt as C++.
//
// GhostSetupSlots 0x00117CF0(wd, mode_arg), called once by GhostBegin 0x00118348:
//   for each setup record i: ghost[i] = running ghost index if the record is a replay car
//   (type 0x50, or debug hook 0x2CE138(i) when 0x2CE180 says so), else 0x7FFFFFFF;
//   +124 = ghost count (min 1), +128 = 0, +4 = 0; then by WD event mode (+0x9B4, table 0x3EE110)
//   (jump table 0x3EE110) picks the active ghost record into +12 and stamps mode_arg into it (+12 of that record).
// Native layout keeps the per-slot ghost table at block+0x2C (room for 20, followed by +124/+128 and
// other globals) and a dead {record+0x44, slot} list on the stack (room for 20, then the saved
// registers: 128 cars corrupted saved s1 and GhostBegin panicked "added more than one ghostcar").
// Grid slots >= kGhostNative go to battle_layout::kGhostSlots; the dead list is dropped (only the
// debug printf 0x119238 followed it, and it prints the count alone). Every other block field is
// touched only by 0x117438..0x119078 and stays in place.

#include "battle_layout.h"

#include "core/diff_harness.h"
#include "ee.h"

#include <cstdint>

namespace {

inline uint32_t reg(int r) { return g_ee.r[r].uw[0]; }
inline uint64_t reg64(int r) { return g_ee.r[r].ud[0]; }
inline void set(int r, int32_t v) { g_ee.r[r].sd[0] = v; }
inline void set64(int r, uint64_t v) { g_ee.r[r].ud[0] = v; }
inline int32_t lw(uint32_t a) { return static_cast<int32_t>(MEM_LW(a)); }
inline void sw(uint32_t a, uint32_t v) { MEM_SW(a, v); }

inline void call(void (*fn)(void), uint32_t ra) {
    set64(31, ra);
    fn();
}

struct Frame {
    uint32_t caller_sp;
    uint64_t ra;
    explicit Frame(uint32_t size) : caller_sp(reg(29)), ra(reg64(31)) {
        set(29, static_cast<int32_t>(caller_sp - size));
    }
    ~Frame() {
        set(29, static_cast<int32_t>(caller_sp));
        set64(31, ra);
    }
};

}  // namespace

extern "C" {
void f_00117CF0_orig(void);
void f_002CE180(void);  // debug ghost override enabled? (retail stub: 0)
void f_002CE138(void);  // debug ghost override for slot a0 (retail stub: 0)
void f_00119238(void);  // ghost debug printf (stub)
void f_00117A68(void);  // GhostLoadSaved(wd+0xC, track)
void f_00331DF0(void);  // panic
}

namespace {

// Ghost manager block fields.
constexpr uint32_t kGhost = 0x00437DA8u;
constexpr uint32_t kGhostLoaded = kGhost + 0;    // record loaded by 0x117A68
constexpr uint32_t kGhostSaved = kGhost + 4;
constexpr uint32_t kGhostActive = kGhost + 12;   // active ghost record (or 0)
constexpr uint32_t kGhostTable = kGhost + 0x2C;  // native per-slot ghost index, kGhostNative entries
constexpr uint32_t kGhostCount = kGhost + 124;
constexpr uint32_t kGhostBuffers = kGhost + 128;  // base of the 0x190-byte ghost buffers

constexpr uint32_t kPlayerSlot = 0x003C4194u;  // grid slot of the player, -1 when none (GhostBegin 0x118348)
constexpr uint32_t kStrDifferentCars = 0x003EE0C8u;  // "ghost: different cars: %d"
constexpr uint32_t kStrUnknownCase = 0x003EE0E8u;    // "ghost: unrecognized case %d"
constexpr int32_t kNoGhost = 0x7FFFFFFF;
constexpr int32_t kTypeReplay = 0x50;
constexpr uint32_t kGhostBufferSize = 0x190;

static_assert(kGhostTable + battle_layout::kGhostNative * 4 == kGhostCount);

uint32_t ghost_slot(int32_t slot) {
    uint32_t s = static_cast<uint32_t>(slot);
    return s < battle_layout::kGhostNative ? kGhostTable + s * 4 : battle_layout::kGhostSlots + s * 4;
}

// Ghost buffer of the player's slot (0 without a player).
uint32_t player_ghost() {
    int32_t p = lw(kPlayerSlot);
    if (p == -1) return 0;
    return MEM_LW(kGhostBuffers) + MEM_LW(ghost_slot(p)) * kGhostBufferSize;  // 32-bit wrap like mult/addu
}

void decomp_00117CF0() {
    Frame frame(0x150);
    const uint32_t wd = reg(4);
    const uint32_t mode_arg = reg(5);
    const uint32_t records = wd + battle_layout::kSetupRecords;

    int32_t ghosts = 0;
    for (int32_t i = 0; i < lw(eod_setup_fix(records + 2400)); ++i) {
        const uint32_t rec = records + static_cast<uint32_t>(i) * battle_layout::kSetupStride;
        call(f_002CE180, 0x117D58);
        bool is_ghost = false;
        if (reg64(2) != 0) {
            set(4, i);
            call(f_002CE138, 0x117D68);
            is_ghost = reg64(2) != 0;
        }
        if (!is_ghost) is_ghost = lw(rec) == kTypeReplay;
        // a0 going into the next 0x2CE180 call (it ignores it; kept for parity)
        set(4, is_ghost ? static_cast<int32_t>(rec + 0x44) : i << 2);
        sw(ghost_slot(i), is_ghost ? static_cast<uint32_t>(ghosts++) : static_cast<uint32_t>(kNoGhost));
    }
    if (ghosts == 0) ghosts = 1;

    set(4, static_cast<int32_t>(kStrDifferentCars));
    set(5, ghosts);
    call(f_00119238, 0x117E18);
    sw(kGhostCount, static_cast<uint32_t>(ghosts));
    sw(kGhostBuffers, 0);
    sw(kGhostSaved, 0);

    const uint32_t mode = static_cast<uint32_t>(lw(eod_setup_fix(wd + 2484)));
    if (static_cast<int32_t>(mode_arg) == -1) {
        sw(kGhostActive, 0);
    } else if (mode >= 5) {
        set(4, static_cast<int32_t>(kStrUnknownCase));
        set(5, static_cast<int32_t>(mode));
        call(f_00331DF0, 0x117F2C);
    } else {
        switch (mode) {
        case 0: sw(kGhostActive, 0); break;
        case 1: {
            uint32_t g = player_ghost();
            sw(kGhostActive, g);
            sw(static_cast<uint32_t>(lw(kGhostActive)) + 4, 0);
            break;
        }
        case 2: sw(kGhostActive, static_cast<uint32_t>(lw(kGhostSaved))); break;
        case 3: sw(kGhostActive, player_ghost()); break;
        default:
            set(4, static_cast<int32_t>(wd + 0xC));
            set(5, lw(eod_setup_fix(wd + 2468)));
            call(f_00117A68, 0x117F10);
            sw(kGhostActive, static_cast<uint32_t>(lw(kGhostLoaded)));
            break;
        }
    }
    const int32_t active = lw(kGhostActive);
    if (active != 0) sw(static_cast<uint32_t>(active) + 12, mode_arg);
    set(2, active);
}

}  // namespace

extern "C" void f_00117CF0(void) { diff_run(0x00117CF0u, decomp_00117CF0, f_00117CF0_orig); }
