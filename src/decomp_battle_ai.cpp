// decomp_battle_ai.cpp - Behaviorally exact C++ decompilation of SLUS_209.10's
// Battle Mode spawn/respawn/update pipeline and AICar per-frame update:
//
//   0x001671E8  BattleCheckSelectRespawn (19 lines)
//               Validates the 2.0s post-death cooldown and dead flag for a
//               Battle participant, tail-calling 0x001675C0 to execute respawn.
//               (wrapped in src/netplay_session.cpp)
//   0x001673B8  BattleLookupRespawnPose (133 lines)
//               Scores every Battle respawn point by mean 3D distance to all
//               other living cars, sorts ascending via qsort (0x003A6130 /
//               comparator 0x00167B98), and picks randomly from the farthest half.
//               (wrapped in src/battle_bots.cpp)
//   0x00167A88  BattleBuildSpawnTable (68 lines)
//               Reads up to 16 ("pt", "dir") entries from the track's Battle
//               VAL respawn table, snaps each onto terrain via 0x001D8F58,
//               enforces >= 4 points, and picks a random initial rotation index.
//               (wrapped in src/battle_bots.cpp)
//   0x00167C70  BattlePlaceInitialCars (59 lines)
//               Copies the 0x44-byte initial spawn transform for car_index at
//               (spawn_rotation + car_index) % respawn_count and sets mode = 2.
//               (wrapped in src/battle_bots.cpp)
//   0x00167D58  BattleUpdate (54 lines)
//               Advances BattleMaster per-frame state: checks for a 5-point net
//               lead (kills - penalties >= 5 -> finished), ticks participant
//               HUD messages (0x00166B00), updates rankings (0x00167658), and
//               publishes final standings (0x00201938) on completion.
//               (wrapped in src/hle_dev_career.cpp)
//   0x001A2D20  AICarUpdate (59 lines)
//               Runs base Car::Update (0x001877C8), throttled off-track probe
//               and 11-tick auto-recovery (0x00212600 / 0x001B63E8), virtual
//               AI controller tick (vtable +0x34), control injection (0x001A2948),
//               and optional spline/rubber-band helper (0x001A2528).
//               (wrapped in src/battle_driver.cpp)
//
// BattleMaster layout note:
//   Native SLUS_209.10 BattleMaster was 0x5AC bytes (4 participants at +0x454,
//   ranking at +0x594, spawn rotation at +0x5A4, count at +0x5A8). The
//   recompiler enlarges the participant array to 16 slots (battle_layout.h),
//   moving ranking -> +0x954, spawn rotation -> +0x994, count -> +0x998
//   (total 0x99C). Using battle_layout::* matches both the recompiled
//   originals under EOD_DIFF and the 16-player Battle/online runtime.
//
// Full ledger, struct maps & MMO dedicated-server notes:
// docs/DECOMP_BATTLE_AI.md.
#include "decomp_battle_ai.h"

#include "battle_layout.h"
#include "match_rules.h"
#include "core/diff_harness.h"
#include "core/memory.h"
#include "ee.h"
#include <cstdio>

#include <cstdint>

extern "C" {
// ---- Recompiled originals (config/hle.txt `wrap` entries) ----
void f_001671E8_orig(void);
void f_001673B8_orig(void);
void f_00167A88_orig(void);
void f_00167C70_orig(void);
void f_00167D58_orig(void);
void f_001A2D20_orig(void);

// ---- Guest callees (invoked via public symbols so hooks/traces/nested diffs apply) ----
// BattleCheckSelectRespawn (0x001671E8) callee:
void f_001675C0(void);  // BattleExecuteRespawn(master, slot)

// BattleLookupRespawnPose (0x001673B8) callees:
void f_00179A08(void);  // CarGetByParticipantIndex(slot) -> Car*
void f_0012F4F0(void);  // RngNextInt(stream_id, upper_bound) -> int32_t
void f_003A6130(void);  // qsort(base, nmemb, size, compar)

// BattleBuildSpawnTable (0x00167A88) callees:
void f_001D8F58(void);  // TerrainSnapTransformToGround(out_pose, pt_xz, dir_xz)
void f_00331DF0(void);  // Panic(fmt, arg)

// BattleUpdate (0x00167D58) callees:
void f_00166B00(void);  // BattleParticipantTickMessage(msg_state)
void f_00167658(void);  // BattleUpdateRankingsAndHud(master)
void f_00201938(void);  // BattlePublishFinalStandings(ranking_arr, count, flags)

// AICarUpdate (0x001A2D20) callees:
void f_001877C8(void);  // Car::Update(car)
void f_00212600(void);  // TrackIsPointOnValidSurface(cache_ptr, pos_vec3) -> bool
void f_001B63E8(void);  // CarTriggerAutoRecovery(slot_id, car)
void f_001A2948(void);  // AICarApplyControls(car)
void f_001A2528(void);  // AICarUpdateTelemetryOrAssist(assist_state, car, param_f12)
}

namespace {

// ---- Guest register & memory helpers ----
inline uint32_t reg(int r) { return g_ee.r[r].uw[0]; }
inline int32_t reg_s32(int r) { return static_cast<int32_t>(g_ee.r[r].uw[0]); }
inline uint64_t reg64(int r) { return g_ee.r[r].ud[0]; }
inline void set(int r, int32_t v) { g_ee.r[r].sd[0] = v; }
inline void set64(int r, uint64_t v) { g_ee.r[r].ud[0] = v; }
inline int32_t lw(uint32_t a) { return static_cast<int32_t>(MEM_LW(a)); }
inline uint32_t lwu(uint32_t a) { return MEM_LW(a); }
inline void sw(uint32_t a, uint32_t v) { MEM_SW(a, v); }
inline float bf(uint32_t u) {
    FReg f;
    f.u = u;
    return f.f;
}
inline uint32_t fb(float v) {
    FReg f;
    f.f = v;
    return f.u;
}
inline void call(void (*fn)(void), uint32_t ra) {
    g_ee.r[31].ud[0] = ra;
    fn();
}
inline void call_at(uint32_t fn, uint32_t ra) {
    set(2, static_cast<int32_t>(fn));
    g_ee.r[31].ud[0] = ra;
    ee_call(fn);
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

// ---- Verified Guest Globals, Constants & Struct Offsets ----
constexpr uint32_t kSimTimeAddr            = 0x003CDACCu;  // 0x3D0000 - 9524 (float seconds)
constexpr uint32_t kSimFrameCounterAddr    = 0x003CDA8Cu;  // 0x3D0000 - 9588 (uint32_t frame tick)
constexpr uint32_t kAIAssistGlobalGateAddr = 0x003CE7B8u;  // 0x3D0000 - 6216 (uint32_t enable flag)

// BattleMaster field offsets (combined with battle_layout.h)
constexpr uint32_t kMasterStateOff          = 0x04u;   // 0=countdown, 1=active, 2=finished
constexpr uint32_t kRespawnArrayOff         = 0x10u;   // 16 x 0x44-byte spawn transforms
constexpr uint32_t kRespawnStride           = 0x44u;
constexpr uint32_t kRespawnPosOff           = 0x24u;   // Vec3 world position inside respawn record
constexpr uint32_t kRespawnMaxEntries       = 16u;
constexpr uint32_t kRespawnMinEntries       = 4u;

// Participant record offsets relative to (master + slot * 0x50):
// (participant record starts at master + 0x454 + slot * 0x50)
constexpr uint32_t kPartDeadOff             = 0x458u;  // record + 0x04: nonzero while awaiting respawn
constexpr uint32_t kPartDeathTimeOff        = 0x45Cu;  // record + 0x08: float sim time of death
constexpr uint32_t kPartKillsOff            = 0x460u;  // record + 0x0C: int32_t kills
constexpr uint32_t kPartPenaltiesOff        = 0x468u;  // record + 0x14: int32_t self-destruct/penalties
constexpr uint32_t kPartMsgStateOff         = 0x46Cu;  // record + 0x18: kill/death banner state

// Battle respawn scoring & VAL string constants
constexpr uint32_t kRespawnDelayBits        = 0x40000000u;  // 2.0f seconds
constexpr uint32_t kInv200mBits             = 0x3BA3D70Au;  // 0.005f (1 / 200m)
constexpr uint32_t kRespawnScoreComparAddr  = 0x00167B98u;  // qsort comparator for {float score, int idx}
constexpr uint32_t kValKeyPtAddr            = 0x003F7690u;  // "pt"
constexpr uint32_t kValKeyDirAddr           = 0x003F7698u;  // "dir"
constexpr uint32_t kPanicTooFewSpawnsAddr   = 0x003F76C0u;  // panic format string (< 4 spawns)
// Native win rule: kills - penalties >= 5 (match_rules::kNativeKills); the host may change it.

// Car / AICar offsets
constexpr uint32_t kCarPosForSpawnDistOff   = 0x58u;    // Vec3 position read by BattleLookupRespawnPose
constexpr uint32_t kCarWorldPosOff          = 0x88u;    // Vec3 position copied for off-track probe
constexpr uint32_t kCarGroundCacheOff       = 0x94u;    // ground query cache passed to 0x00212600
constexpr uint32_t kCarSlotIdOff            = 0x1DCu;   // int32_t participant slot index
constexpr uint32_t kAICarParamPtrOff        = 0x1C08u;  // pointer to AI profile/param handle
constexpr uint32_t kAICarOffTrackTicksOff   = 0x1C0Cu;  // consecutive off-track probe failures
constexpr uint32_t kAICarControllerPtrOff   = 0x1C1Cu;  // AI driver controller object (vtable +0x34 update)
constexpr uint32_t kAICarAssistFlagOff      = 0x1C20u;  // enables 0x001A2528 call
constexpr uint32_t kAICarAssistStateOff     = 0x1C24u;  // state struct passed to 0x001A2528
constexpr int32_t  kAICarOffTrackResetTicks = 11;

// ============================================================================
// 1. BattleCheckSelectRespawn (0x001671E8)
// ============================================================================
// Validates that participant `slot` is dead and at least 2.0 seconds have
// elapsed since `death_time`. If both hold, tail-calls BattleExecuteRespawn
// (0x001675C0) to pick a respawn pose and restore the car.
void decomp_001671E8(void) {
    const uint32_t master = reg(4);
    const uint32_t slot = reg(5);
    const uint32_t rec_base = master + slot * battle_layout::kParticipantStride;

    const float now = bf(lwu(kSimTimeAddr));
    const float death_time = bf(lwu(rec_base + kPartDeathTimeOff));
    const float ready_time = fadd_ps2(death_time, bf(kRespawnDelayBits));

    // Preserve exact $v0 (rec_base) set in the branch delay slot on early return.
    if (!fcmp_lt(ready_time, now)) {
        set(2, static_cast<int32_t>(rec_base));
        return;
    }

    if (lwu(rec_base + kPartDeadOff) == 0u) {
        set(2, static_cast<int32_t>(rec_base));
        return;
    }

    // Tail call: a0=master, a1=slot, $sp and $ra are untouched.
    f_001675C0();
}

// ============================================================================
// 2. BattleLookupRespawnPose (0x001673B8)
// ============================================================================
// Evaluates every spawn transform in BattleMaster's respawn table by averaging
// its 3D Euclidean distance to all other currently living participants,
// normalizes by 1/200m clamped to [0, 1], sorts ascending via qsort, and
// returns a pointer to a randomly chosen spawn in the farthest half.
void decomp_001673B8(void) {
    const uint32_t master = reg(4);
    const int32_t excluded_slot = reg_s32(5);
    Frame frame(0x140);
    const uint32_t scores_base = reg(29);  // sp + 0x00: 16 x { float score; int32_t idx; }

    int32_t respawn_count = lw(master + battle_layout::kRespawnCount);
    if (respawn_count > 0) {
        int32_t participant_count = lw(master + battle_layout::kCount);
        for (int32_t spawn_idx = 0; spawn_idx < respawn_count; ++spawn_idx) {
            float total_dist = 0.0f;
            int32_t alive_others = 0;
            const uint32_t spawn_rec =
                master + kRespawnArrayOff + static_cast<uint32_t>(spawn_idx) * kRespawnStride;

            if (participant_count > 0) {
                for (int32_t slot = 0; slot < participant_count; ++slot) {
                    if (slot == excluded_slot) continue;
                    const uint32_t part_base =
                        master + static_cast<uint32_t>(slot) * battle_layout::kParticipantStride;
                    if (lwu(part_base + kPartDeadOff) != 0u) continue;

                    ++alive_others;
                    set(4, slot);
                    call(f_00179A08, 0x00167458u);
                    const uint32_t car = reg(2);

                    participant_count = lw(master + battle_layout::kCount);

                    const float dx = fsub_ps2(bf(lwu(spawn_rec + kRespawnPosOff + 0u)),
                                              bf(lwu(car + kCarPosForSpawnDistOff + 0u)));
                    const float dy = fsub_ps2(bf(lwu(spawn_rec + kRespawnPosOff + 4u)),
                                              bf(lwu(car + kCarPosForSpawnDistOff + 4u)));
                    const float dz = fsub_ps2(bf(lwu(spawn_rec + kRespawnPosOff + 8u)),
                                              bf(lwu(car + kCarPosForSpawnDistOff + 8u)));

                    float acc = fmul_ps2(dx, dx);
                    acc = fadd_ps2(acc, fmul_ps2(dy, dy));
                    const float dist_sq = fadd_ps2(acc, fmul_ps2(dz, dz));
                    const float dist = fsqrt_ps2(dist_sq);
                    total_dist = fadd_ps2(total_dist, dist);
                }
                respawn_count = lw(master + battle_layout::kRespawnCount);
            }

            float score = 1.0f;
            if (alive_others > 0) {
                const float avg_dist = fdiv_ps2(total_dist, static_cast<float>(alive_others));
                score = fmul_ps2(avg_dist, bf(kInv200mBits));
                score = fmin_ps2(score, 1.0f);
                score = fmax_ps2(0.0f, score);
            }

            const uint32_t entry_addr = scores_base + static_cast<uint32_t>(spawn_idx) * 8u;
            sw(entry_addr + 0u, fb(score));
            sw(entry_addr + 4u, static_cast<uint32_t>(spawn_idx));
        }
    }

    const int32_t half = respawn_count / 2;
    set(4, 3);
    set(5, respawn_count - half);
    call(f_0012F4F0, 0x00167550u);
    const int32_t pick_rank = half + reg_s32(2);

    const int32_t sort_count = lw(master + battle_layout::kRespawnCount);
    set(4, static_cast<int32_t>(scores_base));
    set(5, sort_count);
    set(6, 8);
    set(7, static_cast<int32_t>(kRespawnScoreComparAddr));
    call(f_003A6130, 0x0016756Cu);

    const int32_t chosen_idx = lw(scores_base + static_cast<uint32_t>(pick_rank) * 8u + 4u);
    const uint32_t chosen_rec =
        master + kRespawnArrayOff + static_cast<uint32_t>(chosen_idx) * kRespawnStride;
    set(2, static_cast<int32_t>(chosen_rec));
}

// ============================================================================
// 3. BattleBuildSpawnTable (0x00167A88)
// ============================================================================
// Populates up to 16 ground-snapped respawn records from the track's Battle
// VAL table (`respawn_table`), panics if fewer than 4 points exist, and picks
// a random starting rotation index for BattlePlaceInitialCars.
void decomp_00167A88(void) {
    const uint32_t master = reg(4);
    const uint32_t respawn_table = reg(5);
    Frame frame(0xA0);
    const uint32_t pt_buf = reg(29);          // sp + 0x00
    const uint32_t dir_buf = reg(29) + 0x10u; // sp + 0x10

    sw(master + battle_layout::kRespawnCount, 0u);

    for (;;) {
        const uint32_t table_vtbl = lwu(respawn_table);
        const uint32_t get_entry_fn = lwu(table_vtbl + 0x58u);
        set(4, static_cast<int32_t>(respawn_table));
        set(5, lw(master + battle_layout::kRespawnCount));
        call_at(get_entry_fn, 0x00167ADCu);

        const uint32_t entry = reg(2);
        if (entry == 0u) break;

        // Read "pt" (XZ position)
        const uint32_t entry_vtbl_pt = lwu(entry);
        const uint32_t get_pt_fn = lwu(entry_vtbl_pt + 0x3Cu);
        set(4, static_cast<int32_t>(pt_buf));
        set(5, static_cast<int32_t>(entry));
        set(6, static_cast<int32_t>(kValKeyPtAddr));
        call_at(get_pt_fn, 0x00167AFCu);

        // Read "dir" (XZ heading vector)
        const uint32_t entry_vtbl_dir = lwu(entry);
        const uint32_t get_dir_fn = lwu(entry_vtbl_dir + 0x3Cu);
        set(4, static_cast<int32_t>(dir_buf));
        set(5, static_cast<int32_t>(entry));
        set(6, static_cast<int32_t>(kValKeyDirAddr));
        call_at(get_dir_fn, 0x00167B14u);

        // Snap (pt, dir) onto terrain to build a full 0x44-byte spawn record
        const uint32_t idx = lwu(master + battle_layout::kRespawnCount);
        const uint32_t out_rec = master + kRespawnArrayOff + idx * kRespawnStride;
        set(4, static_cast<int32_t>(out_rec));
        set(5, static_cast<int32_t>(pt_buf));
        set(6, static_cast<int32_t>(dir_buf));
        call(f_001D8F58, 0x00167B30u);

        const int32_t next_count = lw(master + battle_layout::kRespawnCount) + 1;
        sw(master + battle_layout::kRespawnCount, static_cast<uint32_t>(next_count));
        if (next_count >= static_cast<int32_t>(kRespawnMaxEntries)) break;
    }

    if (lw(master + battle_layout::kRespawnCount) < static_cast<int32_t>(kRespawnMinEntries)) {
        set(4, static_cast<int32_t>(kPanicTooFewSpawnsAddr));
        set(5, static_cast<int32_t>(kRespawnMinEntries));
        call(f_00331DF0, 0x00167B60u);
    }

    set(4, 3);
    set(5, lw(master + battle_layout::kRespawnCount));
    call(f_0012F4F0, 0x00167B6Cu);
    sw(master + battle_layout::kSpawnIndex, reg(2));
    // $v0 (r2) already holds the RNG result returned by 0x0012F4F0.
}

// ============================================================================
// 4. BattlePlaceInitialCars (0x00167C70)
// ============================================================================
// Copies the 0x44-byte spawn transform at (spawn_rotation + car_index) % count
// into `out_pose`, writes mode = 2 at `out_pose + 0x44`, and returns 1.
void decomp_00167C70(void) {
    const uint32_t master = reg(4);
    const uint32_t out_pose = reg(5);
    const int32_t car_index = reg_s32(6);

    const int32_t spawn_rot = lw(master + battle_layout::kSpawnIndex);
    const int32_t respawn_count = lw(master + battle_layout::kRespawnCount);
    const int32_t slot_idx = (respawn_count != 0) ? ((spawn_rot + car_index) % respawn_count) : 0;

    const uint32_t src =
        master + kRespawnArrayOff + static_cast<uint32_t>(slot_idx) * kRespawnStride;
    uint8_t buf[kRespawnStride];
    ee_read_block(src, buf, kRespawnStride);
    ee_write_block(out_pose, buf, kRespawnStride);

    sw(out_pose + kRespawnStride, 2u);
    set(2, 1);
}

// ============================================================================
// 5. BattleUpdate (0x00167D58)
// ============================================================================
// Per-frame BattleMaster progression: checks win condition (kills - penalties
// >= 5) across all participants, ticks each participant's kill/death HUD
// message, updates live rankings/HUD, and publishes final standings when the
// match transitions to state 2 (finished).
void decomp_00167D58(void) {
    const uint32_t master = reg(4);
    Frame frame(0x50);

    const int32_t state = lw(master + kMasterStateOff);
    if (state != 1) {
        set(2, state);
        return;
    }

    int32_t count = lw(master + battle_layout::kCount);
    for (int32_t i = 0; i < count; ++i) {
        const uint32_t rec_base =
            master + static_cast<uint32_t>(i) * battle_layout::kParticipantStride;
        const int32_t kills = lw(rec_base + kPartKillsOff);
        const int32_t penalties = lw(rec_base + kPartPenaltiesOff);
        const int32_t net_score =
            static_cast<int32_t>(static_cast<uint32_t>(kills) - static_cast<uint32_t>(penalties));
        if (net_score >= match_rules::kill_target()) {
            if (lw(master + kMasterStateOff) != 2)
                std::fprintf(stderr, "[battle] participant %d reached %d net kills (target %d): match finished\n", i, net_score,
                    match_rules::kill_target());
            sw(master + kMasterStateOff, 2u);
        }

        set(4, static_cast<int32_t>(rec_base + kPartMsgStateOff));
        call(f_00166B00, 0x00167DD8u);
        count = lw(master + battle_layout::kCount);
    }

    set(4, static_cast<int32_t>(master));
    call(f_00167658, 0x00167DF0u);

    if (lw(master + kMasterStateOff) != 2) {
        set(2, 2);
        return;
    }

    set(4, static_cast<int32_t>(master + battle_layout::kRanking));
    set(5, lw(master + battle_layout::kCount));
    set(6, 0);
    call(f_00201938, 0x00167E10u);
}

// ============================================================================
// 6. AICarUpdate (0x001A2D20)
// ============================================================================
// Per-frame AI vehicle update: runs base Car::Update, probes track bounds
// (1-in-32 frames normally, every frame while off-track, auto-recovering at 11
// consecutive misses), ticks the virtual AI driver controller (vtable +0x34),
// injects steering/throttle/brake/clutch/gear controls (0x001A2948), and
// optionally runs the AI assist/telemetry helper (0x001A2528).
void decomp_001A2D20(void) {
    const uint32_t car = reg(4);
    Frame frame(0x30);
    const uint32_t pos_buf = reg(29);  // sp + 0x00: Vec3 world position

    // 1. Base Car::Update(car)
    set(4, static_cast<int32_t>(car));
    call(f_001877C8, 0x001A2D34u);

    // 2. Throttled off-track probe & 11-tick auto-recovery
    const int32_t off_track = lw(car + kAICarOffTrackTicksOff);
    bool should_probe = (off_track != 0);
    if (!should_probe) {
        const uint32_t frame_counter = lwu(kSimFrameCounterAddr);
        const uint32_t slot_id = lwu(car + kCarSlotIdOff);
        should_probe = (((frame_counter + slot_id) & 0x1Fu) == 0u);
    }

    if (should_probe) {
        uint8_t pos_bytes[12];
        ee_read_block(car + kCarWorldPosOff, pos_bytes, sizeof(pos_bytes));
        ee_write_block(pos_buf, pos_bytes, sizeof(pos_bytes));

        set(4, static_cast<int32_t>(car + kCarGroundCacheOff));
        set(5, static_cast<int32_t>(pos_buf));
        call(f_00212600, 0x001A2D80u);

        if (reg(2) != 0u) {
            sw(car + kAICarOffTrackTicksOff, 0u);
        } else {
            sw(car + kAICarOffTrackTicksOff,
               static_cast<uint32_t>(lw(car + kAICarOffTrackTicksOff) + 1));
        }

        if (lw(car + kAICarOffTrackTicksOff) >= kAICarOffTrackResetTicks) {
            set(4, lw(car + kCarSlotIdOff));
            set(5, static_cast<int32_t>(car));
            call(f_001B63E8, 0x001A2DB0u);
            sw(car + kAICarOffTrackTicksOff, 0u);
        }
    }

    // 3. Virtual AI driver controller update: controller->vtable[0x34/4](controller)
    const uint32_t controller = lwu(car + kAICarControllerPtrOff);
    const uint32_t ctrl_vtbl = lwu(controller);
    const uint32_t ctrl_update_fn = lwu(ctrl_vtbl + 0x34u);
    set(4, static_cast<int32_t>(controller));
    call_at(ctrl_update_fn, 0x001A2DC8u);

    // 4. Inject AI steering / throttle / brake / clutch / gear inputs into Car
    set(4, static_cast<int32_t>(car));
    call(f_001A2948, 0x001A2DD0u);

    // 5. Optional AI assist / telemetry helper
    if (lwu(car + kAICarAssistFlagOff) == 0u || lwu(kAIAssistGlobalGateAddr) == 0u) {
        // Exact $v0 left by lui $v0, 0x3D before the gate branch.
        set(2, 0x003D0000);
        return;
    }

    const uint32_t param_ptr = lwu(car + kAICarParamPtrOff);
    const uint32_t param_inner = lwu(param_ptr);
    g_ee.fpr[12].u = lwu(param_inner + 0x20u);
    set(4, static_cast<int32_t>(car + kAICarAssistStateOff));
    set(5, static_cast<int32_t>(car));
    call(f_001A2528, 0x001A2DFCu);
}

}  // namespace

extern "C" {

void eod_battle_001671E8(void) { diff_run(0x001671E8u, decomp_001671E8, f_001671E8_orig); }
void eod_battle_001673B8(void) { diff_run(0x001673B8u, decomp_001673B8, f_001673B8_orig); }
void eod_battle_00167A88(void) { diff_run(0x00167A88u, decomp_00167A88, f_00167A88_orig); }
void eod_battle_00167C70(void) { diff_run(0x00167C70u, decomp_00167C70, f_00167C70_orig); }
void eod_battle_00167D58(void) { diff_run(0x00167D58u, decomp_00167D58, f_00167D58_orig); }
void eod_battle_001A2D20(void) { diff_run(0x001A2D20u, decomp_001A2D20, f_001A2D20_orig); }

}  // extern "C"
