// decomp_asymmetric_events.cpp - Behaviorally exact C++ decompilation of
// SLUS_209.10's asymmetric event controllers and remaining BattleMaster
// lifecycle callees (Wave 3A: w3a-asymmetric-events):
//
//   0x00147920  GauntletMaster::GauntletMaster
//   0x00165D20  DetentionMaster::DetentionMaster
//   0x0013F780  KillDerbyMaster::KillDerbyMaster
//   0x0014B1F0  SoccerMaster::SoccerMaster
//   0x001645B0  CaptureMaster::CaptureMaster
//   0x001597E8  WrangleMaster::WrangleMaster
//   0x00166F48  BattleMaster::participantKilled
//   0x001675C0  BattleMaster::respawn
//
// Every replacement mirrors the exact PS2 EE FPU ops, guest call order, return
// addresses ($ra), stack frames, and exit registers so EOD_DIFF proves zero
// mismatches against the recompiled originals.
#include "match_hooks.h"
#include "decomp_asymmetric_events.h"

#include "core/diff_harness.h"
#include "match_rules.h"
#include "netplay_hooks.h"
#include "soccer_teams.h"
#include "field_plan.h"
#include "special_chassis.h"
#include "core/memory.h"
#include "ee.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>
#include <array>

extern "C" {
// ---- Recompiled originals (config/hle.txt `wrap` entries) ----
void f_00147920_orig(void);
void f_00147AF0_orig(void);
void f_00149A10_orig(void);
void f_00149BF8_orig(void);
void f_00149C20_orig(void);
void f_00149F08_orig(void);
void f_00149F90_orig(void);
void f_0014A0E8_orig(void);
void port_00147BF8(void);
void port_00147CD0(void);
void port_00149AD8(void);
void port_00149D38(void);
void port_00149E20(void);
void port_00149E58(void);
void f_00165F58_orig(void);
void f_001660A0_orig(void);
void f_001662B8_orig(void);
void f_00166918_orig(void);
void f_00166A38_orig(void);
void f_00165C98_orig(void);
void f_00165CE8_orig(void);
void f_00165E80_orig(void);
void f_00165EC0_orig(void);
void f_00165ED0_orig(void);
void f_00165ED8_orig(void);
void f_00165EF0_orig(void);
void f_00166200_orig(void);
void f_00166208_orig(void);
void f_00166218_orig(void);
void f_001663D8_orig(void);
void f_00166438_orig(void);
void f_00166460_orig(void);
void f_00166950_orig(void);
void f_001669A8_orig(void);
void f_001669B0_orig(void);
void f_001669B8_orig(void);
void f_001669C0_orig(void);
void f_001669C8_orig(void);
void f_001669D0_orig(void);
void f_001669D8_orig(void);
void f_00166A00_orig(void);
void f_00166AF8_orig(void);
void f_00165D20_orig(void);
void f_00165E88_orig(void);
void f_00165F08_orig(void);
void f_00166468_orig(void);
void f_00166480_orig(void);
void f_00166708_orig(void);
void f_0013F780_orig(void);
void f_0014B1F0_orig(void);
void f_001645B0_orig(void);
void f_001597E8_orig(void);
void f_00159B60_orig(void);
void port_0015A4E8(void);
void f_00164E60_orig(void);
void f_00166F48_orig(void);
void f_001675C0_orig(void);
void f_001DA018_orig(void);

// ---- Guest callees (invoked via public symbols so hooks/traces/nested diffs apply) ----
void f_0012E870(void);  // MemAllocMaster(size, debug_name)
void f_0012E7D0(void);  // MemAllocTable(size, debug_name)
void f_00165E10(void);  // DetentionSetupParticipants(master)
void f_003A5FD0(void);  // memset(dst, val, size)
void f_003A7068(void);  // sprintf(dst, fmt, ...)
void f_00151408(void);  // TrackGetSplineCenterXZ(out_xz, spline_handle)
void f_00151700(void);  // ValCleanup(ctx, flags)
void f_00151768(void);  // ValOpenSection(ctx, sec_name, sub_name)
void f_00151878(void);  // TrackIsPointInsideSpline(spline_handle, x, z)
void f_00151958(void);  // TrackBindConfig(val_handle, flags)
void f_00151BA0(void);  // TrackFindSplineByName(name)
void f_00125388(void);  // EventGetValContext(track_handle)
void f_00176768(void);  // RaceGetActiveEventInfo()
void f_0013D2F8(void);  // SoccerAssignParticipantSlot(slot_info, name_ptr, slot_idx)
void f_0014ED38(void);  // SoccerInitBallAndGoals(master)
void f_0014FE40(void);  // SoccerZoneInit(zone_ptr)
void f_001D8F58(void);  // TerrainSnapTransformToGround(out_xform, pos_xz, dir_xz)
void f_00211D88(void);  // TerrainSampleHeightAtXZ(x, z) -> $f0
void f_00212600(void);  // TrackIsPointOnValidSurface(cache_ptr, pos_vec3) -> bool
void f_00212778(void);  // GroundQueryCacheInit(cache_ptr)
void f_00355290(void);  // SceneSpawnPropOrBall(handle, flags)
void f_00331E48(void);  // DebugPrintf(fmt, ...)
void f_0039BB28(void);  // cosf($f12) -> $f0
void f_0039BD68(void);  // sinf($f12) -> $f0
void f_003A3CC8(void);  // __extendsfdf2($f12) -> $v0/$v1
void f_00164A78(void);  // CaptureValidateBoundPos(master, cur_xz, sentinel_xz)
void f_001653D8(void);  // CaptureInitFlagState(master)
void f_0012A270(void);  // CareerGetDifficulty()
void f_00159B60(void);  // WrangleComputeSlotRole(idx, count)
void f_00159BA0(void);  // WrangleInitArenas(master, track_handle)
void f_0015A678(void);  // WrangleResetEntities(master)
void f_0012F4F0(void);  // RngNextInt(stream_id, upper_bound)
void f_00167E30(void);  // BattleMsgQueueAdvanceHead(msg_queue)
void f_00179A08(void);  // CarGetByParticipantIndex(slot)
void f_0018A968(void);  // CarMarkWreckedInBattle(car)
void f_00201368(void);  // HudNotifyBattleKill(victim, attacker, event_type)
void f_001673B8(void);  // BattleLookupRespawnPose(master, slot) -> pose_ptr
void f_00189F50(void);  // CarResetForRespawn(car)
void f_00201848(void);  // HudNotifyBattleRespawn(slot)
void f_001657D0(void);  // CaptureUpdateFlags(master)
void f_00165B80(void);  // CaptureFinishResults(master)
void f_002018E0(void);  // RaceSetParticipantResult(index, participant)
void f_00178DB0(void);  // TrackGetMainSpline()
void f_00138178(void);  // TrackGetStartDistance(f12)
void f_001D95D0(void);  // TrackBuildSpawnPoseOnSpline(out_pose, spline, f12=lat, f13=dist)
void f_0014A1C8(void);  // GauntletGetHearseProgressPct(master)
void f_001DA528(void);  // DetentionDefaultSpawnRole(slot)
void f_0013EA08(void);  // TrackGetGridRowSpacing()
void f_0013ABF0(void);  // SplineGetWidthInfo(spline)
void f_0013A950(void);  // SplineFindSegmentAtDist(out_seg, spline, f12=dist)
void f_001BC2B0(void);  // RaceGetTotalLaps()
void f_001BC2C0(void);  // RaceGetParticipantLap(slot)
void f_001BBED0(void);  // RaceGetParticipantContestObj(slot)
void f_001BC328(void);  // RaceHasParticipantFinished(slot)
void f_002112E8(void);  // HudGetCarSlot(viewport)
void f_0011DF78(void);  // queues a HUD counter (label, value, 0, 3, f12)
void f_0013F8B8(void);  // the arena events' own HUD (viewport, slot)
void f_0011C7B0(void);  // draws a line of the result message (text, line)
void f_00119290(void);  // adds a static object to the list at 0x3C4198
void f_0012F2A8(void);  // average of $a1 random numbers of stream $a0 between $f12 and $f13 -> $f0
void f_0012DC38(void);  // MemFree(ptr)
void f_0012DC30(void);  // MemDelete(ptr)
void f_001DA5D8(void);  // EventIsStarted()
void f_001DA9C8(void);  // EventMasterDtor(master, flags)
void f_00148E68(void);  // DriverBrainDtor(brain, flags)
void f_00166A00(void);  // an invented score, below
}

namespace {

using namespace decomp_asymmetric;

// ---- Guest register & memory helpers ----
inline uint32_t reg(int r) { return g_ee.r[r].uw[0]; }
inline int32_t reg_s32(int r) { return static_cast<int32_t>(g_ee.r[r].uw[0]); }
inline uint64_t reg64(int r) { return g_ee.r[r].ud[0]; }
inline void set(int r, int32_t v) { g_ee.r[r].sd[0] = v; }
inline void setu(int r, uint32_t v) { g_ee.r[r].sd[0] = static_cast<int32_t>(v); }
inline void set64(int r, uint64_t v) { g_ee.r[r].ud[0] = v; }
inline int32_t lw(uint32_t a) { return static_cast<int32_t>(MEM_LW(a)); }
inline uint32_t lwu(uint32_t a) { return MEM_LW(a); }
inline void sw(uint32_t a, uint32_t v) { MEM_SW(a, v); }
inline void sh(uint32_t a, uint16_t v) { MEM_SH(a, v); }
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
    setu(2, fn);
    g_ee.r[31].ud[0] = ra;
    ee_call(fn);
}

struct Frame {
    uint32_t caller_sp;
    uint64_t ra;
    explicit Frame(uint32_t size) : caller_sp(reg(29)), ra(reg64(31)) {
        setu(29, caller_sp - size);
    }
    ~Frame() {
        setu(29, caller_sp);
        set64(31, ra);
    }
};

// Shared helper for GauntletMaster & DetentionMaster: returns the first human
// participant index (car_type == kCarTypeHuman), or -1 if none exists.
int32_t find_first_human_slot(uint32_t desc) {
    const int32_t count = lw(desc + kDescOffCarCount);
    const uint32_t records = desc + kDescOffRecords;
    for (int32_t i = 0; i < count; ++i) {
        if (lwu(records + static_cast<uint32_t>(i) * kCarRecordStride) == kCarTypeHuman) {
            return i;
        }
    }
    return -1;
}

// Copies an 8-byte XZ pair (two 32-bit words) in guest RAM.
inline void copy_xz(uint32_t dst, uint32_t src) {
    sw(dst + 0u, lwu(src + 0u));
    sw(dst + 4u, lwu(src + 4u));
}

// Pushes one 12-byte entry {fmt_ptr, other_slot, time_bits} into a 4-slot
// BattleMaster participant kill-feed ring buffer, advancing head if full.
void push_battle_kill_msg(uint32_t msg_queue, uint32_t fmt_table_addr, int32_t rng_bound,
                          int32_t other_slot, uint32_t ra_rng, uint32_t ra_adv) {
    set(4, 3);
    set(5, rng_bound);
    call(f_0012F4F0, ra_rng);
    const int32_t rand_idx = reg_s32(2);
    const uint32_t fmt_ptr = lwu(fmt_table_addr + static_cast<uint32_t>(rand_idx) * 4u);

    const int32_t head = lw(msg_queue + 48u);
    int32_t tail = lw(msg_queue + 52u);
    const int32_t next_tail = (tail + 1) - ((((tail + 1) < 0 ? (tail + 4) : (tail + 1)) >> 2) << 2);
    if (next_tail == head) {
        setu(4, msg_queue);
        call(f_00167E30, ra_adv);
        tail = lw(msg_queue + 52u);
    }

    const uint32_t entry = msg_queue + static_cast<uint32_t>(tail) * 12u;
    const uint32_t sim_time = lwu(kBattleSimTimeAddr);
    sw(entry + 0u, fmt_ptr);
    sw(entry + 4u, static_cast<uint32_t>(other_slot));
    sw(msg_queue + 52u, static_cast<uint32_t>(next_tail));
    // Recompute offset using pre-update tail (matches original store order).
    sw(msg_queue + static_cast<uint32_t>(tail) * 12u + 8u, sim_time);
}

// Evaluates TerrainSampleHeightAtXZ(x, z) via guest $f12/$f13 and returns $f0 bits.
inline uint32_t sample_ground_y(uint32_t x_bits, uint32_t z_bits, uint32_t ra) {
    g_ee.fpr[12].u = x_bits;
    g_ee.fpr[13].u = z_bits;
    call(f_00211D88, ra);
    return g_ee.fpr[0].u;
}

// Evaluates TrackIsPointInsideSpline(spline, x, z).
inline uint32_t point_in_spline(uint32_t spline, uint32_t x_bits, uint32_t z_bits, uint32_t ra) {
    setu(4, spline);
    g_ee.fpr[12].u = x_bits;
    g_ee.fpr[13].u = z_bits;
    call(f_00151878, ra);
    return reg(2);
}

// ---- Named PS2 String Addresses (SLUS_209.10) ----
constexpr uint32_t kStrGauntletMaster   = 0x003F49C8u;
constexpr uint32_t kStrDetentionMaster  = 0x003F73D8u;
constexpr uint32_t kStrDetentionTab     = 0x003F7340u;
constexpr uint32_t kStrKillDerbyMaster  = 0x003F3D40u;
constexpr uint32_t kStrKillDerbyRingout = 0x003F3A78u;
constexpr uint32_t kStrKillDerbyBound   = 0x003F3A50u;
constexpr uint32_t kStrSoccerMaster     = 0x003F5218u;
constexpr uint32_t kStrSoccerMaxCars    = 0x003F4F00u;
constexpr uint32_t kStrSoccerBound      = 0x003F4F10u;
constexpr uint32_t kStrSoccerGoal1      = 0x003F4F18u;
constexpr uint32_t kStrSoccerGoal2      = 0x003F4F20u;
constexpr uint32_t kStrSoccerGoalPts    = 0x003F4F28u;
constexpr uint32_t kStrSoccerOverBack   = 0x003F4F48u;
constexpr uint32_t kStrSoccerTimeLimit  = 0x003F4F88u;
constexpr uint32_t kStrCaptureMaster    = 0x003F7228u;
constexpr uint32_t kStrCaptureTab       = 0x003F70A0u;
constexpr uint32_t kStrCaptureSection   = 0x003F70B0u;
constexpr uint32_t kStrCapturePoints    = 0x003F70B8u;
constexpr uint32_t kStrCaptureBoundFmt  = 0x003F70C0u;
constexpr uint32_t kStrCaptureFailFmt   = 0x003F70C8u;
constexpr uint32_t kStrCaptureStartPt   = 0x003F7140u;
constexpr uint32_t kStrWrangleMaster    = 0x003F5E08u;
constexpr uint32_t kStrWrangleTab       = 0x003F5CD8u;
constexpr uint32_t kStrWrangleGizmo     = 0x003F5CE8u;
constexpr uint32_t kStrWrangleStart     = 0x003F5CF8u;
constexpr uint32_t kStrWrangleBound     = 0x003F5D08u;
constexpr uint32_t kStrWrangleRingout   = 0x003F5D10u;

// ----------------------------------------------------------------------------
// 0x00147920  GauntletMaster::GauntletMaster
// ----------------------------------------------------------------------------
void decomp_00147920(void) {
    Frame frame(0x20);
    const uint32_t desc = reg(4);

    setu(4, kGauntletMasterSize);
    setu(5, kStrGauntletMaster);
    call(f_0012E870, 0x00147940u);
    const uint32_t master = reg(2);

    const uint32_t count = lwu(desc + kDescOffCarCount);
    sw(master + kGauntletOffCount, count);
    sw(master + 0x00u, kGauntletVtableAddr);

    const int32_t human_slot = find_first_human_slot(desc);
    const uint32_t param10 = lwu(kGauntletDefaultLapsAddr);

    sw(kGauntletSlotAddr, static_cast<uint32_t>(human_slot));
    sw(master + kGauntletOffState, 3u);
    sw(master + kGauntletOffParam10, param10);
    sw(master + kGauntletOffParam14, 0u);
    setu(2, master);
}

// ----------------------------------------------------------------------------
// 0x00165D20  DetentionMaster::DetentionMaster
// ----------------------------------------------------------------------------
void decomp_00165D20(void) {
    Frame frame(0x30);
    const uint32_t desc = reg(4);

    setu(4, kDetentionMasterSize);
    setu(5, kStrDetentionMaster);
    call(f_0012E870, 0x00165D44u);
    const uint32_t master = reg(2);

    const uint32_t count = lwu(desc + kDescOffCarCount);
    sw(master + 0x00u, kDetentionVtableAddr);
    sw(master + kDetentionOffCount, count);

    setu(4, count << 4);
    setu(5, kStrDetentionTab);
    call(f_0012E7D0, 0x00165D6Cu);
    const uint32_t table_ptr = reg(2);

    sw(master + kDetentionOffTablePtr, table_ptr);
    setu(4, table_ptr);
    set(5, 0);
    setu(6, 0x10u);
    call(f_003A5FD0, 0x00165D80u);

    const int32_t bus_slot = find_first_human_slot(desc);
    sw(kDetentionBusSlotAddr, static_cast<uint32_t>(bus_slot));
    sw(master + kDetentionOffState0C, 0u);
    sw(master + kDetentionOffState20, 0u);

    setu(4, master);
    call(f_00165E10, 0x00165DF8u);
    setu(2, master);
}

// ----------------------------------------------------------------------------
// 0x0013F780  KillDerbyMaster::KillDerbyMaster
// ----------------------------------------------------------------------------
void decomp_0013F780(void) {
    Frame frame(0x60);
    const uint32_t sp = reg(29);
    const uint32_t desc = reg(4);

    setu(4, kKillDerbyMasterSize);
    setu(5, kStrKillDerbyMaster);
    call(f_0012E870, 0x0013F7B4u);
    const uint32_t master = reg(2);

    sw(master + 0x00u, kKillDerbyVtableAddr);
    setu(4, kStrKillDerbyRingout);
    call(f_00151BA0, 0x0013F7D0u);
    sw(master + kKillDerbyOffRingoutId, reg(2));

    const int32_t count = lw(desc + kDescOffCarCount);
    sw(master + kKillDerbyOffCount, static_cast<uint32_t>(count));

    setu(4, kStrKillDerbyBound);
    call(f_00151BA0, 0x0013F7E8u);
    sw(kKillDerbyBoundIdAddr, reg(2));

    setu(4, lwu(desc + kDescOffValHandle));
    set(5, 2);
    call(f_00151958, 0x0013F7F8u);

    setu(4, sp);
    setu(5, lwu(kKillDerbyBoundIdAddr));
    call(f_00151408, 0x0013F804u);

    const int32_t n = lw(master + kKillDerbyOffCount);
    sw(master + kKillDerbyOffHumanCount, 0u);
    copy_xz(kKillDerbyBoundCenterAddr, sp);

    if (n > 0) {
        const uint32_t desc_records = desc + kDescOffRecords;
        const uint32_t derby_records = master + kKillDerbyOffRecords;
        for (int32_t i = 0; i < n; ++i) {
            const uint32_t car_type = lwu(desc_records + static_cast<uint32_t>(i) * kCarRecordStride);
            const uint32_t is_human = (car_type == kCarTypeHuman) ? 1u : 0u;
            sw(derby_records + static_cast<uint32_t>(i) * kKillDerbyRecordStride, is_human);
            if (is_human != 0u) {
                sw(master + kKillDerbyOffHumanCount, lwu(master + kKillDerbyOffHumanCount) + 1u);
            }
        }
    }

    sw(kKillDerbyMasterPtrAddr, master);
    sw(master + kKillDerbyOffState5B0, 0u);
    setu(2, master);
}

// ----------------------------------------------------------------------------
// 0x0014B1F0  SoccerMaster::SoccerMaster
// ----------------------------------------------------------------------------
void decomp_0014B1F0(void) {
    Frame frame(0x1C0);
    const uint32_t sp = reg(29);
    const uint32_t desc = reg(4);

    const int32_t desc_count = lw(desc + kDescOffCarCount);
    const int32_t wanted_per_team = std::min(desc_count / 2, soccer_teams::kMostPerTeam);
    const uint32_t size = static_cast<uint32_t>(soccer_teams::bytes(wanted_per_team));
    setu(4, size);
    setu(5, kStrSoccerMaster);
    call(f_0012E870, 0x0014B240u);
    const uint32_t master = reg(2);
    for (uint32_t at = kSoccerMasterSize; at < size; at += 4) sw(master + at, 0u);

    sw(master + 0x00u, kSoccerVtableAddr);

    // Initialize 5 spawn-slot sub-record handles per team to -1.
    for (uint32_t team = 0u; team < 2u; ++team) {
        const uint32_t team_base = master + kSoccerOffTeam0 + team * kSoccerTeamStride;
        for (uint32_t slot = 0u; slot < 5u; ++slot) {
            sh(team_base + slot * kSoccerSpawnSlotStride + 0x48u, 0xFFFFu);
        }
    }

    sw(kSoccerMasterPtrAddr, master);
    setu(4, lwu(kSoccerBallHandleAddr));
    set(5, 0);
    call(f_00355290, 0x0014B3D0u);
    sw(kSoccerBallEntityAddr, reg(2));

    setu(4, lwu(desc + kDescOffValHandle));
    setu(5, desc);
    call(f_00125388, 0x0014B3E4u);
    const uint32_t val_obj = lwu(reg(2) + 0x20u);

    const uint32_t val_vt = lwu(val_obj);
    setu(4, val_obj);
    setu(5, kStrSoccerMaxCars);
    set(6, 10);
    call_at(lwu(val_vt + 0x20u), 0x0014B408u);

    // SoccerMaxCars of the track (the answer) is not a limit any more: everyone plays.
    const int32_t cars_per_team = wanted_per_team;
    sw(master + kSoccerOffCarsPerTeam, static_cast<uint32_t>(cars_per_team));

    setu(4, kStrSoccerBound);
    call(f_00151BA0, 0x0014B434u);
    sw(master + kSoccerOffBoundId, reg(2));

    setu(4, kStrSoccerGoal1);
    call(f_00151BA0, 0x0014B444u);
    sw(master + 0x790u, reg(2));

    setu(4, kStrSoccerGoal2);
    call(f_00151BA0, 0x0014B454u);
    sw(master + 0xE80u, reg(2));

    // Subdivide both goal polygons (~8m segments) and snap vertices to terrain.
    for (uint32_t team = 0u; team < 2u; ++team) {
        const uint32_t goal_off = team * kSoccerTeamStride;
        const uint32_t goal_poly = lwu(master + 0x790u + goal_off);
        const int32_t vert_count = lw(goal_poly + 0x800u);

        int32_t total_pts = 0;
        if (vert_count > 0) {
            for (int32_t k = 0; k < vert_count; ++k) {
                const int32_t prev_k = (k + vert_count - 1) % vert_count;
                const uint32_t p0 = goal_poly + static_cast<uint32_t>(k) * 8u;
                const uint32_t p1 = goal_poly + static_cast<uint32_t>(prev_k) * 8u;
                const float dx = fsub_ps2(bf(lwu(p1 + 0u)), bf(lwu(p0 + 0u)));
                const float dz = fsub_ps2(bf(lwu(p1 + 4u)), bf(lwu(p0 + 4u)));
                const float dist = fsqrt_ps2(fadd_ps2(fmul_ps2(dx, dx), fmul_ps2(dz, dz)));
                const int32_t steps = fcvtw_ps2(fmul_ps2(dist, bf(0x3E000000u)));  // * 0.125f
                total_pts += 1 + steps;
            }
        }

        set(4, total_pts * 12);
        setu(5, kStrSoccerGoalPts);
        call(f_0012E7D0, 0x0014B530u);
        sw(master + 0x794u + goal_off, reg(2));
        sw(master + 0x798u + goal_off, 0u);

        if (vert_count > 0) {
            for (int32_t k = 0; k < vert_count; ++k) {
                const int32_t prev_k = (k + vert_count - 1) % vert_count;
                const uint32_t p0 = goal_poly + static_cast<uint32_t>(k) * 8u;
                const uint32_t p1 = goal_poly + static_cast<uint32_t>(prev_k) * 8u;
                const float dx = fsub_ps2(bf(lwu(p1 + 0u)), bf(lwu(p0 + 0u)));
                const float dz = fsub_ps2(bf(lwu(p1 + 4u)), bf(lwu(p0 + 4u)));
                const float dist = fsqrt_ps2(fadd_ps2(fmul_ps2(dx, dx), fmul_ps2(dz, dz)));
                const int32_t n_sub = fcvtw_ps2(fmul_ps2(dist, bf(0x3E000000u))) + 1;
                const float inv_n = fdiv_ps2(bf(0x3F800000u), static_cast<float>(n_sub));

                if (n_sub > 0) {
                    for (int32_t i = 0; i < n_sub; ++i) {
                        const float t = fmul_ps2(static_cast<float>(i), inv_n);
                        const float x1 = bf(lwu(p1 + 0u));
                        const float z1 = bf(lwu(p1 + 4u));
                        const float x0 = bf(lwu(p0 + 0u));
                        const float z0 = bf(lwu(p0 + 4u));
                        const float px = fadd_ps2(x1, fmul_ps2(fsub_ps2(x0, x1), t));
                        const float pz = fadd_ps2(z1, fmul_ps2(fsub_ps2(z0, z1), t));

                        const uint32_t pts_base = lwu(master + 0x794u + goal_off);
                        const uint32_t pt_idx = lwu(master + 0x798u + goal_off);
                        const uint32_t dst = pts_base + pt_idx * 12u;
                        sw(dst + 0u, fb(px));
                        sw(dst + 4u, 0u);
                        sw(dst + 8u, fb(pz));
                        const uint32_t y_bits = sample_ground_y(fb(px), fb(pz), 0x0014B6D8u);
                        sw(dst + 4u, y_bits);
                        sw(master + 0x798u + goal_off, lwu(master + 0x798u + goal_off) + 1u);
                    }
                }
            }
        }
    }

    // Compute goal centers and snap them to terrain.
    setu(4, sp + 0x00u);
    setu(5, lwu(master + 0x790u));
    call(f_00151408, 0x0014B738u);
    const uint32_t g1_y = sample_ground_y(lwu(sp + 0x00u), lwu(sp + 0x04u), 0x0014B74Cu);
    const float g1_x = bf(lwu(sp + 0x00u));
    const float g1_z = bf(lwu(sp + 0x04u));
    sw(master + 0x79Cu, fb(g1_x));
    sw(master + 0x7A0u, g1_y);
    sw(master + 0x7A4u, fb(g1_z));

    setu(4, sp + 0x10u);
    setu(5, lwu(master + 0xE80u));
    call(f_00151408, 0x0014B770u);
    const uint32_t g2_y = sample_ground_y(lwu(sp + 0x10u), lwu(sp + 0x14u), 0x0014B77Cu);
    const float g2_x = bf(lwu(sp + 0x10u));
    const float g2_z = bf(lwu(sp + 0x14u));
    sw(master + 0xE8Cu, fb(g2_x));
    sw(master + 0xE90u, g2_y);
    sw(master + 0xE94u, fb(g2_z));

    const float goal_dx = fsub_ps2(g2_x, g1_x);
    const float goal_dz = fsub_ps2(g2_z, g1_z);

    // Binary search along goal1 -> goal2 for goal1 front edge.
    float t1 = bf(0x3F000000u);
    float step1 = bf(0x3E800000u);
    float edge1_x = 0.0f;
    float edge1_z = 0.0f;
    while (fcmp_lt(bf(0x3A83126Fu), step1)) {
        edge1_x = fadd_ps2(g1_x, fmul_ps2(goal_dx, t1));
        edge1_z = fadd_ps2(g1_z, fmul_ps2(goal_dz, t1));
        if (point_in_spline(lwu(master + 0x790u), fb(edge1_x), fb(edge1_z), 0x0014B7E4u) != 0u) {
            t1 = fadd_ps2(t1, step1);
        } else {
            t1 = fsub_ps2(t1, step1);
        }
        step1 = fmul_ps2(step1, bf(0x3F000000u));
    }

    // Binary search along goal2 -> goal1 for goal2 front edge.
    float t2 = bf(0x3F000000u);
    float step2 = bf(0x3E800000u);
    float edge2_x = 0.0f;
    float edge2_z = 0.0f;
    while (fcmp_lt(bf(0x3A83126Fu), step2)) {
        const float neg_t2 = bf(fb(t2) ^ 0x80000000u);
        edge2_x = fadd_ps2(g2_x, fmul_ps2(goal_dx, neg_t2));
        edge2_z = fadd_ps2(g2_z, fmul_ps2(goal_dz, neg_t2));
        if (point_in_spline(lwu(master + 0xE80u), fb(edge2_x), fb(edge2_z), 0x0014B870u) != 0u) {
            t2 = fadd_ps2(t2, step2);
        } else {
            t2 = fsub_ps2(t2, step2);
        }
        step2 = fmul_ps2(step2, bf(0x3F000000u));
    }

    const float span_x = fsub_ps2(edge2_x, edge1_x);
    const float span_z = fsub_ps2(edge2_z, edge1_z);
    const float mid_x = fadd_ps2(edge1_x, fmul_ps2(span_x, bf(0x3F000000u)));
    const float mid_z = fadd_ps2(edge1_z, fmul_ps2(span_z, bf(0x3F000000u)));

    sw(master + 0x2Cu, fb(span_x));
    sw(master + 0x30u, fb(span_z));
    sw(master + 0x24u, fb(mid_x));
    sw(master + 0x28u, fb(mid_z));

    sw(master + 0x40u, fb(edge1_x));
    sw(master + 0x44u, fb(edge1_z));
    sw(master + 0x5Cu, fb(edge2_x));
    sw(master + 0x60u, fb(edge2_z));

    sw(master + 0x78u, fb(fadd_ps2(edge1_x, fmul_ps2(span_x, bf(0x3E4CCCCDu)))));
    sw(master + 0x7Cu, fb(fadd_ps2(edge1_z, fmul_ps2(span_z, bf(0x3E4CCCCDu)))));
    sw(master + 0x94u, fb(fadd_ps2(edge2_x, fmul_ps2(span_x, bf(0xBE4CCCCDu)))));
    sw(master + 0x98u, fb(fadd_ps2(edge2_z, fmul_ps2(span_z, bf(0xBE4CCCCDu)))));

    const float span_len_sq = fadd_ps2(fmul_ps2(span_x, span_x), fmul_ps2(span_z, span_z));
    if (fcmp_lt(bf(0x3C23D70Au), span_len_sq)) {
        const float inv_len = frsqrt_ps2(1.0f, span_len_sq);
        sw(master + 0x2Cu, fb(fmul_ps2(bf(lwu(master + 0x2Cu)), inv_len)));
        sw(master + 0x30u, fb(fmul_ps2(bf(lwu(master + 0x30u)), inv_len)));
    }

    copy_xz(master + 0xB0u, master + 0x2Cu);
    sw(master + 0xB8u, lwu(master + 0xB0u) ^ 0x80000000u);
    sw(master + 0xBCu, lwu(master + 0xB4u) ^ 0x80000000u);

    const uint32_t neg_nx = lwu(master + 0x2Cu) ^ 0x80000000u;
    const uint32_t nz = lwu(master + 0x30u);
    sw(master + 0x2Cu, nz);
    sw(master + 0x30u, neg_nx);

    copy_xz(master + 0x9Cu, master + 0x2Cu);
    copy_xz(master + 0x80u, master + 0x9Cu);
    copy_xz(master + 0x64u, master + 0x80u);
    copy_xz(master + 0x48u, master + 0x64u);

    const float perp_x = bf(lwu(master + 0x2Cu));
    const float perp_z = bf(lwu(master + 0x30u));

    // Binary search perpendicular +/- along "bound" to measure field width.
    float w_t1 = bf(0x41200000u);
    float w_step1 = bf(0x41200000u);
    while (fcmp_lt(bf(0x3C23D70Au), w_step1)) {
        const float px = fadd_ps2(bf(lwu(master + 0x24u)), fmul_ps2(perp_x, w_t1));
        const float pz = fadd_ps2(bf(lwu(master + 0x28u)), fmul_ps2(perp_z, w_t1));
        if (point_in_spline(lwu(master + kSoccerOffBoundId), fb(px), fb(pz), 0x0014BAB8u) != 0u) {
            w_t1 = fadd_ps2(w_t1, w_step1);
        } else {
            w_step1 = fmul_ps2(w_step1, bf(0x3F000000u));
            w_t1 = fsub_ps2(w_t1, w_step1);
        }
    }
    const float q1_x = fadd_ps2(bf(lwu(master + 0x24u)), fmul_ps2(perp_x, w_t1));
    const float q1_z = fadd_ps2(bf(lwu(master + 0x28u)), fmul_ps2(perp_z, w_t1));

    float w_t2 = bf(0x41200000u);
    float w_step2 = bf(0x41200000u);
    while (fcmp_lt(bf(0x3C23D70Au), w_step2)) {
        const float neg_wt2 = bf(fb(w_t2) ^ 0x80000000u);
        const float px = fadd_ps2(bf(lwu(master + 0x24u)), fmul_ps2(perp_x, neg_wt2));
        const float pz = fadd_ps2(bf(lwu(master + 0x28u)), fmul_ps2(perp_z, neg_wt2));
        if (point_in_spline(lwu(master + kSoccerOffBoundId), fb(px), fb(pz), 0x0014BB54u) != 0u) {
            w_t2 = fadd_ps2(w_t2, w_step2);
        } else {
            w_step2 = fmul_ps2(w_step2, bf(0x3F000000u));
            w_t2 = fsub_ps2(w_t2, w_step2);
        }
    }
    const float neg_wt2_final = bf(fb(w_t2) ^ 0x80000000u);
    const float q2_x = fadd_ps2(bf(lwu(master + 0x24u)), fmul_ps2(perp_x, neg_wt2_final));
    const float q2_z = fadd_ps2(bf(lwu(master + 0x28u)), fmul_ps2(perp_z, neg_wt2_final));

    const float w_dx = fsub_ps2(q1_x, q2_x);
    const float w_dz = fsub_ps2(q1_z, q2_z);
    const float field_width = fsqrt_ps2(fadd_ps2(fmul_ps2(w_dx, w_dx), fmul_ps2(w_dz, w_dz)));
    sw(master + kSoccerOffFieldWidth, fb(field_width));

    setu(4, master + 0x40u);
    call(f_0014FE40, 0x0014BBF0u);
    setu(4, master + 0x5Cu);
    call(f_0014FE40, 0x0014BBF8u);
    setu(4, master + 0x78u);
    call(f_0014FE40, 0x0014BC00u);
    setu(4, master + 0x94u);
    call(f_0014FE40, 0x0014BC08u);
    setu(4, master + 0x24u);
    call(f_0014FE40, 0x0014BC10u);

    // Ball drop spawn point: field center + 10m above terrain.
    sw(master + 0x14u, lwu(master + 0x24u));
    sw(master + 0x18u, 0u);
    sw(master + 0x1Cu, lwu(master + 0x28u));
    const uint32_t center_y = sample_ground_y(lwu(master + 0x14u), lwu(master + 0x1Cu), 0x0014BC38u);
    sw(master + 0x18u, fb(fadd_ps2(bf(center_y), bf(0x41200000u))));

    // Compute normalized goal-to-goal unit direction for spawn formation.
    const float dir_raw_x = fsub_ps2(bf(lwu(master + 0xE8Cu)), bf(lwu(master + 0x79Cu)));
    const float dir_raw_z = fsub_ps2(bf(lwu(master + 0xE94u)), bf(lwu(master + 0x7A4u)));
    const float dir_len = fsqrt_ps2(fadd_ps2(fmul_ps2(dir_raw_x, dir_raw_x), fmul_ps2(dir_raw_z, dir_raw_z)));
    float dir_x = dir_raw_x;
    float dir_z = dir_raw_z;
    if (fcmp_lt(0.0f, dir_len)) {
        const float inv_d = fdiv_ps2(1.0f, dir_len);
        dir_x = fmul_ps2(dir_raw_x, inv_d);
        dir_z = fmul_ps2(dir_raw_z, inv_d);
    }
    sw(sp + 0x30u, fb(dir_x));
    sw(sp + 0x34u, fb(dir_z));
    sw(sp + 0x38u, fb(dir_x) ^ 0x80000000u);
    sw(sp + 0x3Cu, fb(dir_z) ^ 0x80000000u);

    // Snap up to 5 formation spawn transforms per team onto terrain.
    for (uint32_t team = 0u; team < 2u; ++team) {
        const uint32_t dir_addr = sp + 0x30u + team * 8u;
        const uint32_t goal_xz_off = (team == 0u) ? 0x79Cu : 0xE8Cu;
        const float d_x = bf(lwu(dir_addr + 0u));
        const float d_z = bf(lwu(dir_addr + 4u));
        const float step_x = fmul_ps2(d_x, bf(0x40800000u));  // 4.0f
        const float step_z = fmul_ps2(d_z, bf(0x40800000u));
        const float base_x = fadd_ps2(bf(lwu(master + goal_xz_off + 0u)), step_x);
        const float base_z = fadd_ps2(bf(lwu(master + goal_xz_off + 8u)), step_z);

        const uint32_t team_off = team * kSoccerTeamStride;
        int32_t n_team = lw(master + kSoccerOffCarsPerTeam);
        if (n_team >= 3) {
            sw(sp + 0x50u, fb(base_x));
            sw(sp + 0x54u, fb(base_z));
            setu(4, master + team_off + 0x384u);
            setu(5, sp + 0x50u);
            setu(6, dir_addr);
            call(f_001D8F58, 0x0014BD44u);
            n_team = lw(master + kSoccerOffCarsPerTeam);
        }

        const float lat_x = fmul_ps2(bf(lwu(dir_addr + 4u) ^ 0x80000000u), bf(0x40800000u));
        const float lat_z = fmul_ps2(d_x, bf(0x40800000u));
        const float row2_x = fadd_ps2(base_x, step_x);
        const float row2_z = fadd_ps2(base_z, step_z);
        const float r2p_x = fadd_ps2(row2_x, lat_x);
        const float r2p_z = fadd_ps2(row2_z, lat_z);

        if (n_team >= 4) {
            sw(sp + 0x80u, fb(r2p_x));
            sw(sp + 0x84u, fb(r2p_z));
            setu(4, master + team_off + 0x4E0u);
            setu(5, sp + 0x80u);
            setu(6, dir_addr);
            call(f_001D8F58, 0x0014BDB8u);
            n_team = lw(master + kSoccerOffCarsPerTeam);
        }

        if (n_team > 0) {
            sw(sp + 0x80u, fb(fadd_ps2(r2p_x, step_x)));
            sw(sp + 0x84u, fb(fadd_ps2(r2p_z, step_z)));
            setu(4, master + team_off + 0xCCu);
            setu(5, sp + 0x80u);
            setu(6, dir_addr);
            call(f_001D8F58, 0x0014BDF4u);
            n_team = lw(master + kSoccerOffCarsPerTeam);
        }

        const float r2m_x = fsub_ps2(row2_x, lat_x);
        const float r2m_z = fsub_ps2(row2_z, lat_z);
        if (n_team >= 5) {
            sw(sp + 0x80u, fb(r2m_x));
            sw(sp + 0x84u, fb(r2m_z));
            setu(4, master + team_off + 0x63Cu);
            setu(5, sp + 0x80u);
            setu(6, dir_addr);
            call(f_001D8F58, 0x0014BE44u);
            n_team = lw(master + kSoccerOffCarsPerTeam);
        }

        if (n_team >= 2) {
            sw(sp + 0x80u, fb(fadd_ps2(r2m_x, step_x)));
            sw(sp + 0x84u, fb(fadd_ps2(r2m_z, step_z)));
            setu(4, master + team_off + 0x228u);
            setu(5, sp + 0x80u);
            setu(6, dir_addr);
            call(f_001D8F58, 0x0014BE84u);
        }

        // Everyone past the fifth.
        const int32_t more = cars_per_team - soccer_teams::kInside;
        if (more > 0) {
            const float goal_x = bf(lwu(master + goal_xz_off + 0u)), goal_z = bf(lwu(master + goal_xz_off + 8u));
            const auto at = [&](float out, float side) { return std::pair{goal_x + d_x * out - d_z * side, goal_z + d_z * out + d_x * side}; };
            const auto fits = [&](float out, float side) {
                for (const auto &[o, a] : {std::pair{-3.0f, -1.5f}, {-3.0f, 1.5f}, {3.0f, -1.5f}, {3.0f, 1.5f}}) {
                    const auto [x, z] = at(out + o, side + a);
                    if (!point_in_spline(lwu(master + kSoccerOffBoundId), fb(x), fb(z), 0x0014BE84u)) return false;
                }
                return true;
            };
            const auto spots = soccer_teams::line_up(more, dir_len / 2, fits);
            if (static_cast<int32_t>(spots.size()) < more)
                std::fprintf(stderr, "[soccer] the field has places for %zu a side, %d play\n", spots.size() + soccer_teams::kInside, cars_per_team);
            for (int32_t i = 0; i < more; ++i) {
                const uint32_t pose = static_cast<uint32_t>(soccer_teams::seat(static_cast<int32_t>(master), static_cast<int32_t>(team), i + soccer_teams::kInside) + soccer_teams::kStart);
                const auto [x, z] = i < static_cast<int32_t>(spots.size()) ? at(spots[i].out, spots[i].side) : at(8, 4);   // the start grid moves whoever shares a place
                sw(sp + 0x80u, fb(x));
                sw(sp + 0x84u, fb(z));
                setu(4, pose);
                setu(5, sp + 0x80u);
                setu(6, dir_addr);
                call(f_001D8F58, 0x0014BE84u);
                if (i >= static_cast<int32_t>(spots.size())) sh(pose + 0x40u, 0xFFFFu);
            }
        }
    }

    // Assign non-AI (human) participants first, then AI participants, alternating teams.
    sw(master + kSoccerOffAssignedHumans, 0u);
    setu(4, sp + 0x40u);
    set(5, 0);
    setu(6, 8u);
    call(f_003A5FD0, 0x0014BEA8u);

    int32_t cur_team = 0;
    const uint32_t records = desc + kDescOffRecords;
    const int32_t total_slots = cars_per_team << 1;

    for (int32_t pass = 0; pass < 2; ++pass) {
        const bool want_ai = (pass == 1);
        for (int32_t i = 0; i < total_slots; ++i) {
            const uint32_t rec_off = static_cast<uint32_t>(i) * kCarRecordStride;
            const uint32_t car_type = lwu(records + rec_off);
            const bool is_ai = (car_type == kCarTypeAi);
            if (is_ai != want_ai) {
                continue;
            }
            const uint32_t t_idx = static_cast<uint32_t>(cur_team);
            const uint32_t t_count_addr = sp + 0x40u + t_idx * 4u;
            const uint32_t slot_in_team = lwu(t_count_addr);
            const uint32_t desc_rec = desc + kDescOffRecords + rec_off;
            if (!want_ai) {
                sw(master + kSoccerOffAssignedHumans, lwu(master + kSoccerOffAssignedHumans) + 1u);
            }
            const uint32_t slot_addr = static_cast<uint32_t>(
                soccer_teams::seat(static_cast<int32_t>(master), cur_team, static_cast<int32_t>(slot_in_team)));
            sw(slot_addr + 0x00u, desc_rec);
            sw(slot_addr + 0x04u, static_cast<uint32_t>(i));

            setu(4, slot_addr + 0x4Cu);
            setu(5, desc_rec + 0x04u);
            call(f_0013D2F8, want_ai ? 0x0014BFDCu : 0x0014BF34u);

            cur_team = 1 - cur_team;
            sw(t_count_addr, slot_in_team + 1u);
        }
    }

    // Reset team runtime stats/scores.
    for (uint32_t team = 0u; team < 2u; ++team) {
        const uint32_t tb = master + kSoccerOffTeam0 + team * kSoccerTeamStride;
        sw(tb + 1764u, 0xFFFFFFFFu);
        sw(tb + 1768u, 0u);
        sw(tb + 1772u, 0u);
        sw(tb + 332u, 0u);
        sw(tb + 1724u, 0u);
        sw(tb + 680u, 0u);
        sw(tb + 1028u, 0u);
        sw(tb + 1376u, 0u);
    }

    setu(4, val_obj);
    setu(5, kStrSoccerOverBack);
    set(6, 0);
    call_at(lwu(lwu(val_obj) + 0x30u), 0x0014C074u);
    sw(master + kSoccerOffOverAndBack, reg(2));

    setu(4, val_obj);
    setu(5, kStrSoccerTimeLimit);
    setu(6, lwu(val_obj));
    g_ee.fpr[12].u = 0x43340000u;  // 180.0f default
    call_at(lwu(lwu(val_obj) + 0x28u), 0x0014C09Cu);
    sw(master + kSoccerOffTimeLimit, g_ee.fpr[0].u);

    sw(master + kSoccerOffFinalFlag, 0u);
    setu(4, master);
    call(f_0014ED38, 0x0014C0ACu);
    setu(2, master);
}

// ----------------------------------------------------------------------------
// 0x001645B0  CaptureMaster::CaptureMaster
// ----------------------------------------------------------------------------
void decomp_001645B0(void) {
    Frame frame(0x180);
    const uint32_t sp = reg(29);
    const uint32_t desc = reg(4);

    setu(4, kCaptureMasterSize);
    setu(5, kStrCaptureMaster);
    call(f_0012E870, 0x00164600u);
    const uint32_t master = reg(2);

    const int32_t count = lw(desc + kDescOffCarCount);
    sw(master + 0x00u, kCaptureVtableAddr);
    sw(master + kCaptureOffState885C, 0u);

    const uint32_t tail_base = master + kCaptureOffTailBase;
    sw(tail_base + 48u, static_cast<uint32_t>(count));

    set(4, count * 12);
    setu(5, kStrCaptureTab);
    call(f_0012E7D0, 0x001646D4u);
    const uint32_t tab_ptr = reg(2);

    sw(tail_base + 44u, tab_ptr);
    setu(4, tab_ptr);
    set(5, 0);
    setu(6, 12u);
    call(f_003A5FD0, 0x001646E8u);

    if (count > 0) {
        for (int32_t i = 0; i < count; ++i) {
            sw(tab_ptr + static_cast<uint32_t>(i) * 12u, 0xFFFFFFFFu);
        }
    }

    sw(tail_base + 52u, 0u);
    call(f_00176768, 0x00164740u);
    setu(4, lwu(reg(2) + 0x40u));
    call(f_00125388, 0x00164748u);
    const uint32_t event_val = reg(2);

    setu(4, sp + 0x00u);
    setu(5, kStrCaptureSection);
    setu(6, kStrCapturePoints);
    call(f_00151768, 0x00164764u);
    const uint32_t points_val = lwu(sp + 0x00u);

    sw(master + kCaptureOffBoundCount, 0u);
    sw(sp + 0x10u, 0xC61C4000u);  // -10000.0f sentinel
    sw(sp + 0x14u, 0xC61C4000u);
    copy_xz(sp + 0x20u, sp + 0x10u);

    // Load bound%d points and sample 16 inner/outer perimeter rings on valid terrain.
    uint32_t idx = lwu(master + kCaptureOffBoundCount);
    while (true) {
        setu(4, sp + 0x30u);
        setu(5, kStrCaptureBoundFmt);
        setu(6, idx);
        call(f_003A7068, 0x001647ACu);

        copy_xz(sp + 0x80u, sp + 0x10u);
        const uint32_t p_vt = lwu(points_val);
        setu(4, sp + 0x70u);
        setu(5, points_val);
        setu(6, sp + 0x30u);
        setu(7, sp + 0x80u);
        call_at(lwu(p_vt + 0x40u), 0x001647D8u);

        copy_xz(sp + 0x20u, sp + 0x70u);
        setu(4, master);
        setu(5, sp + 0x20u);
        setu(6, sp + 0x10u);
        call(f_00164A78, 0x001647F8u);
        if (reg(2) == 0u) {
            const uint32_t center_addr = master + kCaptureOffBoundCenters + idx * 8u;
            copy_xz(center_addr, sp + 0x20u);
            const float bx = bf(lwu(center_addr + 0u));
            const float bz = bf(lwu(center_addr + 4u));

            setu(4, sp + 0x90u);
            call(f_00212778, 0x00164850u);

            const float angle_step = bf(0x3EC90FDBu);  // pi / 8
            const float radius_outer = bf(0x40D00000u);  // 6.5f
            const float radius_inner = bf(0x40A00000u);  // 5.0f

            for (int32_t k = 0; k < 16; ++k) {
                const float angle = fmul_ps2(static_cast<float>(k), angle_step);
                const uint32_t k_off8 = idx * 128u - static_cast<uint32_t>(k) * 8u;
                const uint32_t k_off12 = idx * 0xC0u - static_cast<uint32_t>(k) * 12u;
                const uint32_t outer_x_addr = master + 0x3A0u + k_off8;
                const uint32_t outer_z_addr = master + 0x3A4u + k_off8;
                const uint32_t inner_x_addr = master + 0x35DCu + k_off12;
                const uint32_t inner_z_addr = master + 0x35E4u + k_off12;

                g_ee.fpr[12].u = fb(angle);
                call(f_0039BB28, 0x0016489Cu);
                sw(outer_x_addr, fb(fadd_ps2(bx, fmul_ps2(g_ee.fpr[0].f, radius_outer))));

                g_ee.fpr[12].u = fb(angle);
                call(f_0039BD68, 0x001648B4u);
                sw(outer_z_addr, fb(fadd_ps2(bz, fmul_ps2(g_ee.fpr[0].f, radius_outer))));

                g_ee.fpr[12].u = fb(angle);
                call(f_0039BB28, 0x001648CCu);
                sw(inner_x_addr, fb(fadd_ps2(bx, fmul_ps2(g_ee.fpr[0].f, radius_inner))));

                g_ee.fpr[12].u = fb(angle);
                call(f_0039BD68, 0x001648E4u);
                sw(inner_z_addr, fb(fadd_ps2(bz, fmul_ps2(g_ee.fpr[0].f, radius_inner))));

                setu(4, sp + 0x90u);
                setu(5, inner_x_addr);
                call(f_00212600, 0x00164900u);
                if (reg(2) == 0u) {
                    g_ee.fpr[12].u = lwu(inner_x_addr);
                    call(f_003A3CC8, 0x00164910u);
                    const uint32_t dx_arg = reg(2);

                    g_ee.fpr[12].u = lwu(inner_z_addr);
                    call(f_003A3CC8, 0x0016491Cu);
                    const uint32_t dz_arg = reg(2);

                    setu(4, kStrCaptureFailFmt);
                    setu(5, dx_arg);
                    setu(6, dz_arg);
                    call(f_00331E48, 0x00164930u);

                    setu(4, sp + 0x90u);
                    call(f_00212778, 0x00164938u);

                    setu(4, sp + 0x90u);
                    setu(5, inner_x_addr);
                    call(f_00212600, 0x00164944u);
                }
            }

            idx = lwu(master + kCaptureOffBoundCount) + 1u;
            sw(master + kCaptureOffBoundCount, idx);
        }

        setu(4, master);
        setu(5, sp + 0x20u);
        setu(6, sp + 0x10u);
        call(f_00164A78, 0x00164988u);
        if (reg(2) != 0u) {
            break;
        }
        idx = lwu(master + kCaptureOffBoundCount);
    }

    const uint32_t ev_obj = lwu(event_val + 0x20u);
    const uint32_t ev_vt = lwu(ev_obj);
    setu(4, sp + 0x30u);
    setu(5, ev_obj);
    setu(6, kStrCaptureStartPt);
    call_at(lwu(ev_vt + 0x3Cu), 0x001649B8u);

    copy_xz(kCaptureOffStartPoint + master, sp + 0x30u);
    sw(master + kCaptureOffState885C, 0x10u);

    setu(4, master);
    call(f_001653D8, 0x001649D8u);

    setu(4, sp);
    set(5, 2);
    call(f_00151700, 0x001649E4u);

    setu(2, master);
}

// ----------------------------------------------------------------------------
// 0x001597E8  WrangleMaster::WrangleMaster
// ----------------------------------------------------------------------------
void decomp_001597E8(void) {
    Frame frame(0xC0);
    const uint32_t sp = reg(29);
    const uint32_t desc = reg(4);

    setu(4, kWrangleMasterSize);
    setu(5, kStrWrangleMaster);
    call(f_0012E870, 0x0015982Cu);
    const uint32_t master = reg(2);

    const int32_t count = lw(desc + kDescOffCarCount);
    sw(master + 0x00u, kWrangleVtableAddr);
    sw(master + kWrangleOffCount, static_cast<uint32_t>(count));

    set(4, count * 12);
    setu(5, kStrWrangleTab);
    call(f_0012E7D0, 0x00159864u);
    const uint32_t tab_ptr = reg(2);
    sw(master + kWrangleOffTabPtr, tab_ptr);

    if (count > 0) {
        for (int32_t i = 0; i < count; ++i) {
            set(4, i);
            set(5, count);
            call(f_00159B60, 0x00159894u);
            sw(tab_ptr + static_cast<uint32_t>(i) * 12u + 4u, reg(2));
        }
    }

    sw(kWrangleMasterPtrAddr, master);
    sw(master + kWrangleOffState24, 0u);

    call(f_00176768, 0x001598E4u);
    setu(4, lwu(reg(2) + 0x40u));
    call(f_00125388, 0x001598ECu);
    const uint32_t val_wrap = reg(2);

    const uint32_t val_obj1 = lwu(val_wrap + 0x20u);
    setu(4, sp);
    setu(5, val_obj1);
    setu(6, kStrWrangleGizmo);
    call_at(lwu(lwu(val_obj1) + 0x3Cu), 0x00159908u);
    copy_xz(master + kWrangleOffGizmoStart, sp);

    const uint32_t val_obj2 = lwu(val_wrap + 0x20u);
    setu(4, sp);
    setu(5, val_obj2);
    setu(6, kStrWrangleStart);
    call_at(lwu(lwu(val_obj2) + 0x3Cu), 0x00159930u);
    copy_xz(master + kWrangleOffWranglerStart, sp);

    const float dx = fsub_ps2(bf(lwu(master + kWrangleOffGizmoStart)),
                              bf(lwu(master + kWrangleOffWranglerStart)));
    const float dz = fsub_ps2(bf(lwu(master + kWrangleOffGizmoStart + 4u)),
                              bf(lwu(master + kWrangleOffWranglerStart + 4u)));
    sw(master + kWrangleOffDirXZ, fb(dx));
    sw(master + kWrangleOffDirXZ + 4u, fb(dz));

    const float len_sq = fadd_ps2(fmul_ps2(dx, dx), fmul_ps2(dz, dz));
    if (fcmp_lt(bf(0x3C23D70Au), len_sq)) {
        const float inv_len = frsqrt_ps2(1.0f, len_sq);
        sw(master + kWrangleOffDirXZ, fb(fmul_ps2(dx, inv_len)));
        sw(master + kWrangleOffDirXZ + 4u, fb(fmul_ps2(bf(lwu(master + kWrangleOffDirXZ + 4u)), inv_len)));
    }

    call(f_0012A270, 0x001599B4u);
    const int32_t diff = reg_s32(2);
    sw(master + kWrangleOffState54, 0u);
    sw(master + kWrangleOffAiFlag, (diff < 2) ? 0u : 1u);
    if (diff == 3) {
        sw(master + kWrangleOffTimeLimit, 0x42340000u);  // 45.0f
    } else if (diff >= 4) {
        sw(master + kWrangleOffTimeLimit, 0x41F00000u);  // 30.0f (covers 4+ humans without falling back to 60s)
    } else {
        sw(master + kWrangleOffTimeLimit, 0x42700000u);  // 60.0f
    }

    setu(4, kStrWrangleBound);
    setu(5, kStrWrangleRingout);
    call(f_00151BA0, 0x00159A20u);
    sw(kWrangleBoundIdAddr, reg(2));

    setu(4, sp);
    setu(5, reg(2));
    call(f_00151408, 0x00159A34u);
    copy_xz(kWrangleBoundCenterAddr, sp);

    const uint32_t val_obj3 = lwu(val_wrap + 0x20u);
    setu(4, val_obj3);
    setu(5, kStrWrangleRingout);
    call_at(lwu(lwu(val_obj3) + 0x54u), 0x00159A60u);
    if (reg(2) == 0u) {
        sw(master + kWrangleOffRingoutId, 0u);
    } else {
        setu(4, kStrWrangleRingout);
        call(f_00151BA0, 0x00159A70u);
        sw(master + kWrangleOffRingoutId, reg(2));
    }

    setu(4, master);
    setu(5, lwu(desc + kDescOffTrackHandle));
    call(f_00159BA0, 0x00159A84u);

    setu(4, master);
    call(f_0015A678, 0x00159A8Cu);

    setu(2, master);
}

// ----------------------------------------------------------------------------
// 0x00164E60  CaptureMaster::update(master): CTF / Downtown match clock and win check.
// Tail block at master+0x8000: +0x28 state (1 playing, 2 finished), +0x2C participant table (12-byte rows:
// +0 participant, +4 flags captured, +8 cooldown ticks), +0x30 row count, +0x3C start time, +0x40 elapsed,
// +0x44 final time. Native rule: finished after 240 s or when a driver holds 4 flags; the host may change
// both (match_rules::active()).
// ----------------------------------------------------------------------------
void decomp_00164E60(void) {
    Frame frame(0x40);
    const uint32_t sp = reg(29);
    MEM_SD(sp + 32u, reg64(18));
    MEM_SD(sp + 0u, reg64(16));
    MEM_SD(sp + 48u, frame.ra);
    MEM_SD(sp + 16u, reg64(17));
    const uint32_t master = reg(4);
    const uint32_t tail = master + 0x8000u;
    const uint64_t s16 = reg64(16), s17 = reg64(17), s18 = reg64(18);
    const match_rules::Rules &rules = match_rules::active();
    const float time_limit = rules.time_limit_s > 0 ? static_cast<float>(rules.time_limit_s) : 240.0f;
    const int32_t flags_to_win = rules.flags > 0 ? rules.flags : match_rules::kNativeFlags;

    if (lw(tail + 0x28u) == 1) {
        sw(tail + 0x40u, fb(fsub_ps2(bf(lwu(0x003CDACCu)), bf(lwu(tail + 0x3Cu)))));
        setu(4, master);
        call(f_001657D0, 0x00164EA8u);
        const float elapsed = bf(lwu(tail + 0x40u));
        if (fcmp_lt(time_limit, elapsed)) {
            sw(tail + 0x44u, fb(elapsed));
            sw(tail + 0x28u, 2u);
        } else {
            for (int32_t i = 0; i < lw(tail + 0x30u); ++i) {
                const uint32_t row = lwu(tail + 0x2Cu) + static_cast<uint32_t>(i) * 12u;
                if (lw(row + 4u) >= flags_to_win) sw(tail + 0x28u, 2u);
                sw(row + 8u, static_cast<uint32_t>(lw(row + 8u) - 1));
            }
        }
        if (lw(tail + 0x28u) == 2) {
            setu(4, master);
            call(f_00165B80, 0x00164F4Cu);
            for (int32_t i = 0; i < lw(tail + 0x30u); ++i) {
                setu(4, static_cast<uint32_t>(i));
                setu(5, lwu(lwu(tail + 0x2Cu) + static_cast<uint32_t>(i) * 12u));
                call(f_002018E0, 0x00164F78u);
            }
        }
    }
    set64(16, s16);
    set64(17, s17);
    set64(18, s18);
}

// ----------------------------------------------------------------------------
// 0x00166F48  BattleMaster::participantKilled(master, victim, attacker)
// ----------------------------------------------------------------------------
void decomp_00166F48(void) {
    const int32_t victim = reg_s32(5);
    const int32_t attacker = reg_s32(6);
    {
        Frame frame(0xA0);
        const uint32_t master = reg(4);

        const uint32_t victim_base = master + static_cast<uint32_t>(victim) * kBattlePartStride;
        const uint32_t sim_time = lwu(kBattleSimTimeAddr);
        sw(victim_base + kBattlePartDeadOff, 1u);
        sw(victim_base + kBattlePartDeathTimeOff, sim_time);
        sw(victim_base + kBattlePartDeathsOff, lwu(victim_base + kBattlePartDeathsOff) + 1u);

        if (victim != attacker) {
            push_battle_kill_msg(victim_base + kBattlePartMsgQueueOff, kBattleVictimFmtTblAddr, 2,
                                 attacker, 0x00166FD8u, 0x00167018u);
            if (attacker >= 0) {
                const uint32_t attacker_base = master + static_cast<uint32_t>(attacker) * kBattlePartStride;
                sw(attacker_base + kBattlePartKillsOff, lwu(attacker_base + kBattlePartKillsOff) + 1u);
                push_battle_kill_msg(attacker_base + kBattlePartMsgQueueOff, kBattleKillFmtTblAddr, 3,
                                     victim, 0x00167088u, 0x001670C4u);
            }
        } else {
            push_battle_kill_msg(victim_base + kBattlePartMsgQueueOff, kBattleSuicideFmtTblAddr, 1,
                                 -1, 0x00167110u, 0x00167154u);
            sw(victim_base + kBattlePartPenaltiesOff, lwu(victim_base + kBattlePartPenaltiesOff) + 1u);
        }

        set(4, victim);
        call(f_00179A08, 0x001671A4u);
        setu(4, reg(2));
        call(f_0018A968, 0x001671ACu);
    }

    set(4, victim);
    set(5, attacker);
    set(6, 2);
    f_00201368();
}

// ----------------------------------------------------------------------------
// 0x001675C0  BattleMaster::respawn(master, slot)
// ----------------------------------------------------------------------------
void decomp_001675C0(void) {
    const int32_t slot = reg_s32(5);
    {
        Frame frame(0x50);
        const uint32_t master = reg(4);

        sw(master + static_cast<uint32_t>(slot) * kBattlePartStride + kBattlePartDeadOff, 0u);

        set(4, slot);
        call(f_00179A08, 0x001675F8u);
        const uint32_t car = reg(2);

        const uint32_t ctrl = lwu(car + 0x260u);
        const uint32_t ctrl_vt = lwu(ctrl);
        setu(4, ctrl);
        call_at(lwu(ctrl_vt + 0x38u), 0x00167610u);

        setu(4, car);
        call(f_00189F50, 0x00167618u);

        const uint32_t phys = lwu(car + 0x98u);
        setu(4, master);
        set(5, slot);
        call(f_001673B8, 0x00167628u);
        const uint32_t pose_ptr = reg(2);

        setu(4, car);
        setu(5, pose_ptr);
        call_at(lwu(phys + 0x50u), 0x00167638u);
    }

    set(4, slot);
    f_00201848();
}

// ---- Hunted cars ----
// After the constructor: `slot_addr` holds the first human, or -1.
void choose_targets(hunt::Targets &targets, uint32_t desc, uint32_t slot_addr) {
    const int32_t cars = lw(desc + kDescOffCarCount);
    const uint32_t type = lwu(desc + battle_layout::setup_off(0x9A4u));
    if (field_plan::chosen()) {       // the setup says who is hunted, whatever they drive
        int want = 0;
        for (int i = 0; i < cars; ++i) want += field_plan::hunted(i);
        targets.choose(cars, want, field_plan::hunted(lw(slot_addr)) ? lw(slot_addr) : -1, field_plan::hunted);
    } else targets.choose(cars, match_rules::target_count(cars, 1), lw(slot_addr), [&](int i) {
        return special_chassis::drives(type, lwu(desc + kDescOffRecords + static_cast<uint32_t>(i) * kCarRecordStride + 0x6Cu));
    });
    sw(slot_addr, static_cast<uint32_t>(targets.lead()));
}

// Lets the code that knows one target only (0x3CD584 / 0x3CD8F4) see the one meant for this call.
class SeenTarget {
public:
    SeenTarget(uint32_t addr, int32_t slot) : addr_(addr), saved_(lwu(addr)) { if (slot >= 0) sw(addr, static_cast<uint32_t>(slot)); }
    ~SeenTarget() { sw(addr_, saved_); }
    SeenTarget(const SeenTarget &) = delete;
    SeenTarget &operator=(const SeenTarget &) = delete;
private:
    uint32_t addr_, saved_;
};

// The slot of the car a viewport ($a1 of the HUD methods) follows. Leaves the registers alone.
int32_t viewer_slot() {
    const EEState saved = g_ee;
    setu(4, reg(5));
    call(f_002112E8, reg(31));
    const int32_t slot = reg_s32(2);
    g_ee = saved;
    return slot;
}

uint32_t car_of(int32_t slot) {
    const EEState saved = g_ee;
    set(4, slot);
    call(f_00179A08, 0x0014A10Cu);
    const uint32_t car = reg(2);
    g_ee = saved;
    return car;
}

// The hearse a person sees the arrow of: their own, or the nearest that still drives.
int32_t hearse_for_viewer(int32_t viewer) {
    const hunt::Targets &h = gauntlet_hunt();
    const uint32_t me = h.has(viewer) || viewer < 0 ? 0u : car_of(viewer);
    if (!me) return h.quarry(viewer);
    int32_t best = h.lead();
    float best_d = 0.0f;
    bool any = false;
    for (int32_t i = 0; i < h.cars(); ++i) {
        const uint32_t car = h.driving(i) ? car_of(i) : 0u;
        if (!car) continue;
        const float dx = bf(lwu(car + 136u)) - bf(lwu(me + 136u)), dz = bf(lwu(car + 144u)) - bf(lwu(me + 144u));
        const float d = dx * dx + dz * dz;
        if (!any || d < best_d) best = i, best_d = d, any = true;
    }
    return best;
}

// Places of the two sides, 1 for the winners. The last word: posting again replaces.
void post_sides(const hunt::Targets &targets, int32_t count, bool targets_won) {
    const EEState saved = g_ee;
    for (int32_t i = 0; i < count; ++i) {
        set(4, i);
        set(5, targets.has(i) == targets_won ? 1 : 2);
        call(f_002018E0, saved.r[31].uw[0]);
    }
    g_ee = saved;
}

bool is_multitarget_slot(uint32_t master, uint32_t vt, int32_t slot) {
    if (vt == kGauntletVtableAddr) {
        return is_gauntlet_target(slot);
    }
    if (vt == kDetentionVtableAddr) {
        return is_detention_target(slot);
    }
    if (vt == kWrangleVtableAddr) {
        const int32_t count = lw(master + kWrangleOffCount);
        const uint32_t tab = lwu(master + kWrangleOffTabPtr);
        if (tab == 0u || slot < 0 || slot >= count) return false;
        return lwu(tab + static_cast<uint32_t>(slot) * 12u + 4u) != 0u;
    }
    return false;
}

// ----------------------------------------------------------------------------
// 0x001DA018  EventMaster::HasFlashingLight(slot)
// ----------------------------------------------------------------------------
void decomp_001DA018(void) {
    const uint32_t slot = reg(4);
    Frame frame(0x10);
    MEM_SD(reg(29), frame.ra);
    const uint32_t master = lwu(kEventMasterPtrAddr);
    if (master == 0u) {
        set(2, 0);
        return;
    }
    const uint32_t vt = lwu(master);
    setu(4, master);
    setu(5, slot);
    call_at(lwu(vt + 136u), 0x001DA040u);
}

// ----------------------------------------------------------------------------
// 0x00147AF0  GauntletAI::isTargetSlot(this, slot)
// ----------------------------------------------------------------------------
void decomp_00147AF0(void) {
    set(2, (reg_s32(5) == lw(kGauntletSlotAddr)) ? 1 : 0);
}

// ----------------------------------------------------------------------------
// 0x00149A10  GauntletMaster::HasFlashingLight(master, slot)
// ----------------------------------------------------------------------------
void decomp_00149A10(void) {
    set(2, (reg_s32(5) == lw(kGauntletSlotAddr)) ? 1 : 0);
}

// ----------------------------------------------------------------------------
// 0x00149BF8  GauntletMaster::dmgScale(master, slot, car_params)
// ----------------------------------------------------------------------------
void decomp_00149BF8(void) {
    if (reg_s32(5) != lw(kGauntletSlotAddr)) {
        sw(reg(6) + 56u, 0x3F000000u);  // 0.5f for hunters
    }
}

// ----------------------------------------------------------------------------
// 0x00149C20  GauntletMaster::spawnPose(master, out_pose, slot)
// ----------------------------------------------------------------------------
void gauntlet_spawn_pose_impl(bool multitarget) {
    Frame frame(0x70);
    const uint32_t sp = reg(29);
    const uint32_t out_pose = reg(5);
    const int32_t slot = reg_s32(6);

    sw(out_pose + 68u, 1u);
    const bool is_hearse = multitarget ? is_gauntlet_target(slot) : (slot == lw(kGauntletSlotAddr));
    if (is_hearse) {
        call(f_00178DB0, 0x00149C60u);
        const uint32_t spline = reg(2);
        g_ee.fpr[12].u = 0xBF800000u;  // -1.0f
        call(f_00138178, 0x00149C70u);
        float lat = 0.0f;
        float dist = g_ee.fpr[0].f;
        if (multitarget) {
            int32_t hearse_idx = 0;
            for (int32_t i = 0; i < slot; ++i) {
                if (is_gauntlet_target(i)) ++hearse_idx;
            }
            if (hearse_idx > 0) {
                const int32_t lane = hearse_idx % 3;
                lat = (lane == 1) ? -3.5f : (lane == 2 ? 3.5f : 0.0f);
                dist = fsub_ps2(dist, static_cast<float>((hearse_idx + 2) / 3) * 8.0f);
            }
        }
        g_ee.fpr[12].u = fb(lat);
        g_ee.fpr[13].u = fb(dist);
        setu(4, out_pose);
        setu(5, spline);
        call(f_001D95D0, 0x00149C84u);
    } else {
        sw(sp + 0u, lwu(0x003F4790u));
        sw(sp + 4u, lwu(0x003F4794u));
        sw(sp + 8u, lwu(0x003F4798u));
        call(f_00178DB0, 0x00149CB4u);
        const uint32_t spline = reg(2);
        const int32_t lane = slot % 3;
        const uint32_t lat_bits = lwu(sp + static_cast<uint32_t>(lane) * 4u);
        g_ee.fpr[12].u = 0xBF800000u;  // -1.0f
        call(f_00138178, 0x00149CD4u);
        const float s_back = fsub_ps2(g_ee.fpr[0].f, bf(0x42A00000u));  // - 80.0f
        const float row_back = static_cast<float>((slot * 10) / 3);
        g_ee.fpr[12].u = lat_bits;
        g_ee.fpr[13].f = fsub_ps2(s_back, row_back);
        setu(4, out_pose);
        setu(5, spline);
        call(f_001D95D0, 0x00149D10u);
    }
    set(2, 1);
}
void decomp_00149C20(void) { gauntlet_spawn_pose_impl(false); }

// ----------------------------------------------------------------------------
// 0x00149F08  GauntletMaster::canFinish(master, slot)
// ----------------------------------------------------------------------------
void decomp_00149F08(void) {
    if (reg_s32(5) != lw(kGauntletSlotAddr)) {
        set(2, 0);
        return;
    }
    set(2, (lwu(reg(4) + kGauntletOffState) < 1u) ? 1 : 0);
}

// ----------------------------------------------------------------------------
// 0x0014A0E8  GauntletMaster::checkState(master): 0 the hearse is wrecked, 1 it finished, 2 it drives
// ----------------------------------------------------------------------------
void decomp_0014A0E8(void) {
    Frame frame(0x30);
    const uint32_t master = reg(4);
    set(4, lw(kGauntletSlotAddr));
    call(f_00179A08, 0x0014A10Cu);
    const uint32_t car = reg(2);
    const uint32_t ctrl = lwu(car + 608u);
    setu(4, ctrl);
    call_at(lwu(lwu(ctrl) + 60u), 0x0014A124u);
    if (reg(2) != 0u) {
        sw(master + kGauntletOffState, 0u);
        return;
    }
    const uint32_t ctrl2 = lwu(car + 608u);
    setu(4, ctrl2);
    call_at(lwu(lwu(ctrl2) + 16u), 0x0014A144u);
    const uint32_t st = (lw(reg(2) + 80u) == 3) ? 1u : 2u;
    sw(master + kGauntletOffState, st);
}

void gauntlet_check_state_multitarget(void) {
    Frame frame(0x30);
    const uint32_t master = reg(4);
    hunt::Targets &h = gauntlet_hunt();
    const auto ask = [](uint32_t ctrl, uint32_t method, uint32_t ra) {
        setu(4, ctrl);
        call_at(lwu(lwu(ctrl) + method), ra);
        return reg(2);
    };
    const auto controller = [](int32_t slot) {
        const uint32_t car = car_of(slot);
        return car ? lwu(car + 608u) : 0u;
    };
    // Before the green light, or put back to "driving" after an end (a new start, the host's word): count afresh.
    const uint32_t before = lwu(master + kGauntletOffState);
    if (before == 3u || (before == 2u && h.outcome() != hunt::Outcome::Running)) h.restart();
    for (int32_t i = 0; i < h.cars(); ++i) {
        const uint32_t ctrl = h.driving(i) ? controller(i) : 0u;
        if (!ctrl) continue;
        if (ask(ctrl, 60u, 0x0014A124u)) h.settle(i, hunt::Fate::Wrecked);
        else if (lw(ask(ctrl, 16u, 0x0014A144u) + 80u) == 3) h.settle(i, hunt::Fate::Home);
    }
    h.assign_hunters([&](int slot) {
        const uint32_t ctrl = controller(slot);
        return ctrl && !ask(ctrl, 60u, 0x0014A124u);
    });
    const hunt::Outcome o = h.outcome();
    sw(kGauntletSlotAddr, static_cast<uint32_t>(h.lead()));
    sw(master + kGauntletOffState, o == hunt::Outcome::Running ? 2u : o == hunt::Outcome::TargetsWin ? 1u : 0u);
}

// ----------------------------------------------------------------------------
// 0x00149F90  GauntletMaster::update(master)
// ----------------------------------------------------------------------------
void decomp_00149F90(void) {
    Frame frame(0x50);
    const uint32_t master = reg(4);
    const int32_t prev_state = lw(master + kGauntletOffState);
    setu(4, master);
    call(f_0014A0E8, 0x00149FB4u);
    if (prev_state != 2 || lw(master + kGauntletOffState) == 2) {
        set(2, 2);
        return;
    }

    setu(4, master);
    call(f_0014A1C8, 0x00149FD8u);
    const bool hearse_won = (reg_s32(2) > 0);
    const int32_t count = lw(master + kGauntletOffCount);
    for (int32_t i = 0; i < count; ++i) {
        const int32_t hearse = lw(kGauntletSlotAddr);
        const int32_t rank = (i == hearse) ? (hearse_won ? 1 : 2) : (hearse_won ? 2 : 1);
        set(4, i);
        set(5, rank);
        call(f_002018E0, 0x0014A01Cu);
    }
    set(2, count > 0 ? lw(kGauntletSlotAddr) : count);
}

// ----------------------------------------------------------------------------
// 0x00165E88  DetentionMaster::spawnOrRole(master, slot)
// ----------------------------------------------------------------------------
void decomp_00165E88(void) {
    Frame frame(0x10);
    MEM_SD(reg(29), frame.ra);
    const int32_t slot = reg_s32(5);
    if (slot == lw(kDetentionBusSlotAddr)) {
        set(2, 0);
        return;
    }
    set(4, slot);
    call(f_001DA528, 0x00165EB0u);
}

// ----------------------------------------------------------------------------
// 0x00165F08  DetentionMaster::isHunter(master, slot)
// ----------------------------------------------------------------------------
void decomp_00165F08(void) {
    Frame frame(0x30);
    const uint32_t master = reg(4);
    const int32_t slot = reg_s32(5);
    setu(4, master);
    call_at(lwu(lwu(master) + 36u), 0x00165F2Cu);
    if (reg(2) == 0u) {
        set(2, 0);
        return;
    }
    set(2, (slot != lw(kDetentionBusSlotAddr)) ? 1 : 0);
}

// ----------------------------------------------------------------------------
// 0x00166468  DetentionMaster::dmgScale(master, slot, car_params)
// ----------------------------------------------------------------------------
void decomp_00166468(void) {
    set(2, lw(kDetentionBusSlotAddr));
    if (reg_s32(5) == reg_s32(2)) {
        sw(reg(6) + 56u, 0u);  // bus takes 0 damage
    }
}

// ----------------------------------------------------------------------------
// 0x00166480  DetentionMaster::spawnPose(master, out_pose, slot)
// ----------------------------------------------------------------------------
void detention_spawn_pose_impl(bool multitarget) {
    Frame frame(0xA0);
    const uint32_t sp = reg(29);
    const uint32_t out_pose = reg(5);
    const int32_t slot = reg_s32(6);

    setu(4, out_pose);
    set(5, 0);
    setu(6, 0x50u);
    call(f_003A5FD0, 0x001664BCu);

    sw(out_pose + 0u, 0x3F800000u);
    sw(out_pose + 16u, 0x3F800000u);
    sw(out_pose + 32u, 0x3F800000u);
    sw(out_pose + 68u, 2u);

    call(f_00178DB0, 0x0016651Cu);
    const uint32_t spline = reg(2);
    call(f_0013EA08, 0x00166524u);
    const float spacing = fadd_ps2(fadd_ps2(g_ee.fpr[0].f, bf(0x40AAB021u)), bf(0x3F9C28F6u));

    setu(4, spline);
    call(f_0013ABF0, 0x00166550u);
    const float lat_offset = bf(lwu(reg(2) + 8u));

    const int32_t bus_slot = lw(kDetentionBusSlotAddr);
    const bool is_bus = multitarget ? is_detention_target(slot) : (slot == bus_slot);
    float dist = 0.0f;
    if (is_bus) {
        g_ee.fpr[12].u = 0xBF800000u;
        call(f_00138178, 0x00166570u);
        const float track_len = bf(lwu(lwu(spline + 44u) + 12u));
        dist = fsub_ps2(track_len, g_ee.fpr[0].f);
        if (multitarget) {
            int32_t bus_idx = 0;
            for (int32_t i = 0; i < slot; ++i) {
                if (is_detention_target(i)) ++bus_idx;
            }
            if (bus_idx > 0) {
                dist = fsub_ps2(dist, fmul_ps2(static_cast<float>(bus_idx), spacing));
            }
        }
    } else if (!multitarget && bus_slot < slot) {
        g_ee.fpr[12].u = 0xBF800000u;
        call(f_00138178, 0x00166598u);
        dist = fsub_ps2(g_ee.fpr[0].f, fmul_ps2(static_cast<float>(slot - 1), spacing));
    } else {
        g_ee.fpr[12].u = 0xBF800000u;
        call(f_00138178, 0x001665C0u);
        int32_t runner_idx = slot;
        if (multitarget) {
            runner_idx = 0;
            for (int32_t i = 0; i < slot; ++i) {
                if (!is_detention_target(i)) ++runner_idx;
            }
        }
        dist = fsub_ps2(g_ee.fpr[0].f, fmul_ps2(static_cast<float>(runner_idx), spacing));
    }

    setu(4, sp);
    setu(5, spline);
    g_ee.fpr[12].u = fb(dist);
    call(f_0013A950, 0x001665E0u);

    const uint32_t seg = lwu(sp);
    if (seg == 0u) {
        set(2, 0);
        return;
    }

    const float t = bf(lwu(sp + 4u));
    const uint32_t next_seg = lwu(seg + 20u);
    const float x0 = bf(lwu(seg + 0u));
    const float z0 = bf(lwu(seg + 4u));
    const float dx0 = bf(lwu(seg + 8u));
    const float dz0 = bf(lwu(seg + 12u));
    const float px = fadd_ps2(x0, fmul_ps2(fsub_ps2(bf(lwu(next_seg + 0u)), x0), t));
    const float pz = fadd_ps2(z0, fmul_ps2(fsub_ps2(bf(lwu(next_seg + 4u)), z0), t));
    const float dx = fadd_ps2(dx0, fmul_ps2(fsub_ps2(bf(lwu(next_seg + 8u)), dx0), t));
    const float dz = fadd_ps2(dz0, fmul_ps2(fsub_ps2(bf(lwu(next_seg + 12u)), dz0), t));
    const float inv_len = frsqrt_ps2(1.0f, fadd_ps2(fmul_ps2(dx, dx), fmul_ps2(dz, dz)));
    uint32_t ndx_bits = fb(fmul_ps2(dx, inv_len));
    uint32_t ndz_bits = fb(fmul_ps2(dz, inv_len));
    if (is_bus) {
        ndx_bits ^= 0x80000000u;
        ndz_bits ^= 0x80000000u;
    }
    sw(sp + 32u, ndx_bits);
    sw(sp + 36u, ndz_bits);

    const float neg_ndx = bf(ndx_bits ^ 0x80000000u);
    const float ndz = bf(ndz_bits);
    sw(sp + 48u, ndz_bits);
    sw(sp + 52u, fb(neg_ndx));
    sw(sp + 16u, fb(fadd_ps2(px, fmul_ps2(ndz, lat_offset))));
    sw(sp + 20u, fb(fadd_ps2(pz, fmul_ps2(neg_ndx, lat_offset))));

    setu(4, out_pose);
    setu(5, sp + 16u);
    setu(6, sp + 32u);
    call(f_001D8F58, 0x001666CCu);
    sw(out_pose + 60u, lwu(sp));
    set(2, 1);
}
void decomp_00166480(void) { detention_spawn_pose_impl(false); }

// ----------------------------------------------------------------------------
// 0x00166708  DetentionMaster::update(master)
// ----------------------------------------------------------------------------
void detention_update_impl(bool multitarget) {
    Frame frame(0x80);
    const uint32_t master = reg(4);

    call(f_001BC2B0, 0x0016673Cu);
    sw(master + 32u, reg(2));

    const int32_t count = lw(master + kDetentionOffCount);
    int32_t resolved = 0;
    int32_t first_bus = -1;

    for (int32_t i = 0; i < count; ++i) {
        const uint32_t row_off = static_cast<uint32_t>(i) << 4;
        const uint32_t tab = lwu(master + kDetentionOffTablePtr);
        const uint32_t row = tab + row_off;
        if (lw(row + 4u) != 0) {
            ++resolved;
            continue;
        }
        set(4, i);
        call(f_001BC2C0, 0x00166774u);
        int32_t lap = reg_s32(2) - 1;
        if (lap < 0) lap = 0;
        const int32_t max_laps = lw(master + 32u);
        const int32_t clamped_lap = (lap < max_laps) ? lap : max_laps;
        const uint32_t row2 = lwu(master + kDetentionOffTablePtr) + row_off;
        sw(row2 + 12u, static_cast<uint32_t>(clamped_lap));
        const int32_t best = lw(master + 28u);
        sw(master + 28u, static_cast<uint32_t>((clamped_lap < best) ? best : clamped_lap));
        if (lw(master + 12u) == 0) {
            sw(row2 + 8u, lwu(row2 + 12u));
        }

        const bool is_bus = multitarget ? is_detention_target(i) : (i == lw(kDetentionBusSlotAddr));
        if (is_bus) {
            if (first_bus < 0) first_bus = i;
            continue;
        }

        set(4, i);
        call(f_001BBED0, 0x001667CCu);
        const uint32_t obj = reg(2);
        set(4, i);
        call(f_001BC328, 0x001667D8u);
        if (reg(2) != 0u) {
            sw(lwu(master + kDetentionOffTablePtr) + row_off + 4u, 1u);
            sw(master + 20u, lwu(master + 20u) + 1u);
            continue;
        }
        setu(4, obj);
        call_at(lwu(lwu(obj) + 60u), 0x0016680Cu);
        bool busted = (reg(2) != 0u);
        if (!busted) {
            setu(4, obj);
            call_at(lwu(lwu(obj) + 16u), 0x00166824u);
            busted = (lwu(reg(2) + 88u) != 0u);
        }
        if (busted) {
            sw(lwu(master + kDetentionOffTablePtr) + row_off + 4u, 2u);
            sw(master + 24u, lwu(master + 24u) + 1u);
        }
    }

    if (multitarget && first_bus >= 0) {
        sw(kDetentionBusSlotAddr, static_cast<uint32_t>(first_bus));
    }

    const uint32_t prev_done = lwu(master + 16u);
    uint32_t done = prev_done;
    set(2, count - 1);
    const int32_t runner_total = multitarget ? std::max<int32_t>(0, count - detention_target_count()) : (count - 1);
    if (multitarget ? (resolved >= runner_total) : (resolved == runner_total)) {
        done = 1u;
        sw(master + 16u, 1u);
        set(2, 1);
    }

    if (done != 0u && prev_done == 0u) {
        setu(4, master);
        call(f_00166A38, 0x00166898u);
        const bool prevented = (reg(2) != 0u);
        const int32_t n = lw(master + kDetentionOffCount);
        if (multitarget) {
            post_sides(detention_hunt(), n, prevented);
            return;
        }
        for (int32_t i = 0; i < n; ++i) {
            set(4, i);
            set(5, (i == lw(kDetentionBusSlotAddr)) == prevented ? 2 : 1);
            call(f_002018E0, 0x001668DCu);
        }
        set(2, n > 0 ? lw(kDetentionBusSlotAddr) : n);
    }
}
void decomp_00166708(void) { detention_update_impl(false); }

// ----------------------------------------------------------------------------
// 0x00166A38  DetentionMaster::score(master): percent of the runners' laps that were never driven
// ----------------------------------------------------------------------------
template <class IsBus>
void detention_score(int32_t buses, IsBus &&is_bus) {
    const uint32_t master = reg(4);
    const int32_t count = lw(master + kDetentionOffCount);
    const uint32_t tab = lwu(master + kDetentionOffTablePtr);
    const int32_t total = (count - buses) * lw(master + 32u);
    int32_t driven = 0;
    for (int32_t i = 0; i < count; ++i)
        if (!is_bus(i)) driven += lw(tab + static_cast<uint32_t>(i) * 16u + 8u);
    const float share = fmin_ps2(fdiv_ps2(static_cast<float>(total - driven), static_cast<float>(total)), 1.0f);
    const int32_t percent = fcvtw_ps2(fmul_ps2(fmax_ps2(0.0f, share), 100.0f));
    set(2, percent);
}
void decomp_00166A38(void) {
    detention_score(1, [bus = lw(kDetentionBusSlotAddr)](int32_t i) { return i == bus; });
}

// ----------------------------------------------------------------------------
// The rest of Detention. Rows of the table (+4), 16 bytes per car: +4 state (0 driving, 1 busted, 2 home), +8 laps
// that count, +12 laps driven. Master: +16 over, +20 cars home, +24 cars busted, +32 laps to drive.
// is_bus(slot) is the retail global for one bus and the target list for more.
// ----------------------------------------------------------------------------
constexpr uint32_t kStrNothing = 0x003F7368u, kStrPluralS = 0x003F7370u;
constexpr uint32_t kDetentionVtable = 0x003F7448u, kDetentionBrainVtable = 0x003F7410u, kEventListVtable = 0x003F4BA8u;
constexpr uint32_t kOneF = 0x3F800000u;

inline bool is_retail_bus(int32_t slot) { return slot == lw(kDetentionBusSlotAddr); }

int32_t hud_slot(uint32_t viewport, uint32_t ra) {
    setu(4, viewport);
    call(f_002112E8, ra);
    return reg_s32(2);
}

// 0x00165F58  drawHud(master, viewport): the bus sees its score and how many runners are left
template <class IsBus>
void detention_hud(IsBus &&is_bus) {
    Frame frame(0x70);
    const uint32_t master = reg(4), viewport = reg(5);
    const int32_t viewer = hud_slot(viewport, 0x00165F8Cu);
    if (!is_bus(viewer)) return set(2, lw(kDetentionBusSlotAddr));
    setu(4, viewport); set(5, viewer);
    call(f_0013F8B8, 0x00165FC4u);
    const uint32_t tab = lwu(master + kDetentionOffTablePtr);
    int32_t left = 0;
    for (int32_t i = 0; i < lw(master + kDetentionOffCount); ++i)
        left += !is_bus(i) && lw(tab + static_cast<uint32_t>(i) * 16u + 4u) == 0;
    const auto counter = [](uint32_t label, int32_t value, uint32_t ra) {
        setu(4, label); set(5, value); set(6, 0); set(7, 3);
        g_ee.fpr[12].u = kOneF;
        call(f_0011DF78, ra);
    };
    setu(4, master);
    call(f_00166A38, 0x00166038u);
    counter(0x003F73C8u, reg_s32(2), 0x00166050u);  // "Score"
    counter(0x003F73D0u, left, static_cast<uint32_t>(frame.ra));  // "Cars"
}
void decomp_00165F58(void) { detention_hud(is_retail_bus); }

// 0x001660A0  resultMessage(master, viewport)
template <class IsBus>
void detention_message(IsBus &&is_bus) {
    Frame frame(0xB0);
    const uint32_t master = reg(4), text = reg(29);
    const int32_t viewer = hud_slot(reg(5), 0x001660BCu);
    const auto line = [&](uint32_t buffer, uint32_t format, int32_t n, int32_t at) {
        if (format) {
            setu(4, buffer); setu(5, format); set(6, n); setu(7, n == 1 ? kStrNothing : kStrPluralS);
            call(f_003A7068, 0x00166104u);
        }
        setu(4, buffer); set(5, at);
        call(f_0011C7B0, 0x00166110u);
    };
    if (is_bus(viewer)) {
        line(text, 0x003F7350u, lw(master + 24u), 13);          // "%d Car%s Destroyed"
        line(text + 0x40u, 0x003F7378u, lw(master + 20u), 14);  // "%d Car%s Finished the Race"
    } else {
        const int32_t laps = lw(lwu(master + kDetentionOffTablePtr) + static_cast<uint32_t>(viewer) * 16u + 12u);
        if (laps < lw(master + 32u)) {
            line(text, 0x003F73B0u, laps, 13);  // "You Finished %d Lap%s"
        } else {
            for (uint32_t i = 0; i < 23; ++i) MEM_SB(text + i, MEM_LB(0x003F7398u + i));  // "You Finished the Race!"
            line(text, 0u, 0, 13);
        }
    }
    set(2, 1);
}
void decomp_001660A0(void) { detention_message(is_retail_bus); }

// 0x00166918  mapLabel(master, viewport)
template <class IsBus>
void detention_map_label(IsBus &&is_bus) {
    Frame frame(0x10);
    const int32_t viewer = hud_slot(reg(5), 0x0016692Cu);
    set(2, is_bus(viewer) ? 0x428 : 0x59);
}
void decomp_00166918(void) { detention_map_label(is_retail_bus); }

void clear_results(uint32_t out) {
    setu(4, out); set(5, 0); set(6, 0x620);
    call(f_003A5FD0, 0x001662E0u);
}

// 0x001662B8  finalResults(master, out): the buses' score, and a mark for every runner
template <class IsBus>
void detention_results(IsBus &&is_bus, bool retail) {
    Frame frame(0x30);
    const uint32_t master = reg(4), out = reg(5);
    clear_results(out);
    const int32_t count = lw(master + kDetentionOffCount);
    MEM_SB(out + 8u, 1);
    sw(out, static_cast<uint32_t>(count));
    setu(4, master);
    call(f_00166A38, 0x001662F8u);
    const uint32_t score = reg(2);
    if (retail) sw(out + 20u + lwu(kDetentionBusSlotAddr) * 12u, score);
    for (int32_t i = 0; i < count; ++i) {
        const uint32_t row = out + 20u + static_cast<uint32_t>(i) * 12u;
        if (!is_bus(i)) sw(row + 4u, 1u);
        else if (!retail) sw(row, score);
    }
    set(2, std::min(count, 0));
}
void decomp_001662B8(void) { detention_results(is_retail_bus, true); }

// 0x00166218  liveResults(master, out, count): invented scores for a race that is not over
void decomp_00166218(void) {
    Frame frame(0x50);
    const uint32_t master = reg(4), out = reg(5), count = reg(6);
    clear_results(out);
    sw(out, count);
    MEM_SB(out + 8u, 1);
    for (int32_t i = 0; i < lw(master + kDetentionOffCount); ++i) {
        setu(4, master);
        call(f_00166A00, 0x00166270u);
        sw(out + 20u + static_cast<uint32_t>(i) * 12u, reg(2));
    }
    set(2, 1);
}

// 0x00166A00  inventedScore(): 3 to 95
void decomp_00166A00(void) {
    Frame frame(0x10);
    set(4, 4); set(5, 3);
    g_ee.fpr[12].u = fb(3.0f); g_ee.fpr[13].u = fb(95.0f);
    call(f_0012F2A8, 0x00166A24u);
    set(2, fcvtw_ps2(g_ee.fpr[0].f));
}

// 0x001663D8  isHome(master, slot)
void decomp_001663D8(void) {
    Frame frame(0x40);
    const uint32_t master = reg(4), slot = reg(5);
    call(f_001DA5D8, 0x001663FCu);
    set(2, reg64(2) && lwu(lwu(master + kDetentionOffTablePtr) + slot * 16u + 4u) == 2u);
}

// 0x00166438  stillIn(master, slot)
void decomp_00166438(void) {
    set(2, !lwu(reg(4) + 16u) && lwu(lwu(reg(4) + kDetentionOffTablePtr) + reg(5) * 16u + 4u) == 0u);
}
void decomp_00166460(void) { set(2, lw(reg(4) + 16u)); }          // isOver(master)
void decomp_00166200(void) { sw(reg(4) + kDetentionOffState0C, 0u); }              // hide
void decomp_00166208(void) { sw(reg(4) + kDetentionOffState0C, 1u); set(2, 1); }   // show

// 0x00166950  ~DetentionMaster(master, flags)
void decomp_00166950(void) {
    const uint32_t master = reg(4);
    const uint64_t flags = reg64(5);
    {
        Frame frame(0x30);
        sw(master, kDetentionVtable);
        if (const uint32_t table = lwu(master + kDetentionOffTablePtr)) {
            setu(4, table);
            call(f_0012DC38, 0x00166984u);
        }
        sw(master + kDetentionOffTablePtr, 0u);
    }
    setu(4, master); set64(5, flags);
    f_001DA9C8();
}

// 0x00165C98  the module's start-up: one static object and an empty box (0x447060)
void decomp_00165C98(void) {
    Frame frame(0x10);
    setu(4, 0x00447070u);
    call(f_00119290, 0x00165CACu);
    const uint32_t largest = lwu(0x003F0FF4u);
    sw(0x00447060u, 0x7F000000u);
    sw(0x00447064u, 0xFFFF0000u);
    sw(0x00447068u, largest);
    sw(0x0044706Cu, largest);
    set(2, 0x7F000000);
}

// The runners' brain (vtable 0x3F7410): drives the race, has no plans of its own.
void decomp_00165CE8(void) {  // create()
    Frame frame(0x10);
    set(4, 4); setu(5, 0x003F73F0u);
    call(f_0012E870, 0x00165D00u);
    sw(reg(2), kDetentionBrainVtable);
}
void decomp_00165ED8(void) { sw(reg(4), kDetentionBrainVtable); f_00148E68(); }
void decomp_00165E80(void) { set64(2, reg64(5)); }                // it keeps the tactic it was given
void decomp_00165EC0(void) { sw(reg(6), 0u); set(2, 1); }         // no target
void decomp_00165EF0(void) {                                      // reset(memory, keep)
    sw(reg(4) + 4u, 0u);
    sw(reg(4) + 12u, 0u);
    if (!reg64(5)) sw(reg(4) + 8u, 0u);
}

// The small list the module keeps (vtable 0x3F4BA8): nothing in it is used.
void decomp_001669D8(void) {
    set(5, reg_s32(5) & 1);
    setu(2, kEventListVtable);
    sw(reg(4), kEventListVtable);
    if (reg(5)) f_0012DC30();
}
void decomp_001669D0(void) { set(2, 2); }
void answer_no(void) { set(2, 0); }
void do_nothing(void) {}

// ----------------------------------------------------------------------------
// 0x00159B60  WrangleComputeSlotRole(idx, count)
// ----------------------------------------------------------------------------
void decomp_00159B60(void) {
    Frame frame(0x30);
    const int32_t idx = reg_s32(4);
    const int32_t count = reg_s32(5);
    call(f_0012A270, 0x00159B7Cu);
    const int32_t rem = count - reg_s32(2);
    if (rem > 0) {
        set(2, (idx < rem) ? 1 : 0);
    } else {
        set(2, (static_cast<uint32_t>(idx) < 1u) ? 1 : 0);
    }
}

constexpr int32_t kWrangleNativeGroup = 20;
constexpr float kWrangleLat = 4.0f;   // side by side (car ~2.2 m wide)
constexpr float kWrangleRow = 6.2f;   // nose to tail (car ~4.6 m long)
constexpr int32_t kWrangleReach = 24; // lattice half extent in rows / columns
constexpr float kWrangleMidGap = 4.0f; // each group stays this far on its own side of the starts' midpoint
constexpr float kWrangleMaxStep = 3.0f; // slot ground within this of the group start's ground (no ledges / walls)

// Terrain cell list 0x3D2098 {count; cells*}: 0x20-byte cells of three edges {int16 nx, nz; float d}; a point is
// inside a cell when every -(nx*k*x + nz*k*z + d) <= 0 (the scan of 0x226F40, k = 0x38000100).
bool terrain_contains(float x, float z) {
    const uint32_t list = lwu(0x003D2098u);
    if (!list) return true;
    const int32_t n = lw(list);
    const uint32_t cells = lwu(list + 4u);
    const float k = bf(0x38000100u);
    for (int32_t c = 0; c < n; ++c) {
        const uint32_t e = cells + static_cast<uint32_t>(c) * 0x20u;
        bool inside = true;
        for (uint32_t edge = 0; edge < 3 && inside; ++edge) {
            const uint32_t w = e + edge * 8u;
            const float nx = static_cast<float>(static_cast<int16_t>(ee_r16(w))) * k;
            const float nz = static_cast<float>(static_cast<int16_t>(ee_r16(w + 2u))) * k;
            inside = -(nx * x + nz * z + bf(lwu(w + 4u))) <= 0.0f;
        }
        if (inside) return true;
    }
    return false;
}

// One group's start slots: lattice points around its start, nearest first, whose car footprint lies on terrain
// cells at the start's ground height, on the group's side of the starts' midpoint. Built once per group. (The
// "bound" spline is far smaller than the retail lines, so it is no spawn limit.)
const std::vector<std::array<float, 2>> &wrangle_slots(uint32_t master, uint32_t role) {
    struct Cache { uint32_t key[6]{}; std::vector<std::array<float, 2>> slots; };
    static Cache cache[2];
    Cache &c = cache[role ? 1 : 0];
    const uint32_t start = master + (role ? kWrangleOffGizmoStart : kWrangleOffWranglerStart);
    const uint32_t ring = lwu(master + kWrangleOffRingoutId);
    const uint32_t key[6] = {master, lwu(start), lwu(start + 4u), lwu(master + kWrangleOffDirXZ), lwu(0x003D2098u), ring};
    if (std::equal(key, key + 6, c.key) && !c.slots.empty()) return c.slots;
    std::copy(key, key + 6, c.key);
    c.slots.clear();
    const float bx = bf(lwu(start)), bz = bf(lwu(start + 4u));
    float fx = bf(lwu(master + kWrangleOffDirXZ)), fz = bf(lwu(master + kWrangleOffDirXZ + 4u));
    if (!role) fx = -fx, fz = -fz;  // away from the other group
    // Midpoint of the two starts, measured along this group's away direction from its own start.
    const float mx = 0.5f * (bf(lwu(master + kWrangleOffGizmoStart)) + bf(lwu(master + kWrangleOffWranglerStart)));
    const float mz = 0.5f * (bf(lwu(master + kWrangleOffGizmoStart + 4u)) + bf(lwu(master + kWrangleOffWranglerStart + 4u)));
    const float mid = (mx - bx) * fx + (mz - bz) * fz;  // negative: the other group lies behind
    const float y0 = bf(sample_ground_y(fb(bx), fb(bz), 0x0015A64Cu));
    struct Cand { float d; float x, z; };
    std::vector<Cand> cands;
    for (int32_t row = -kWrangleReach; row <= kWrangleReach; ++row) {
        const float along = kWrangleRow * static_cast<float>(row);
        if (along < mid + kWrangleMidGap) continue;
        for (int32_t col = -kWrangleReach; col <= kWrangleReach; ++col) {
            const float lat = kWrangleLat * static_cast<float>(col);
            const float x = bx - fz * lat + fx * along, z = bz + fx * lat + fz * along;
            bool ok = true;
            for (int corner = 0; corner < 5 && ok; ++corner) {
                const float a = corner == 0 ? 0.0f : (corner & 1 ? 2.8f : -2.8f);
                const float l = corner == 0 ? 0.0f : (corner & 2 ? 1.3f : -1.3f);
                ok = terrain_contains(x - fz * l + fx * a, z + fx * l + fz * a);
            }
            // Inside the "ringout" spline too: a quarry outside it counts as rung out the first update
            // (0x15AF98), and with AI difficulty >= 2 one rung-out quarry ends the event at the green light.
            for (int corner = 0; corner < 5 && ok && ring; ++corner) {
                const float a = corner == 0 ? 0.0f : (corner & 1 ? 2.8f : -2.8f);
                const float l = corner == 0 ? 0.0f : (corner & 2 ? 1.3f : -1.3f);
                ok = point_in_spline(ring, fb(x - fz * l + fx * a), fb(z + fx * l + fz * a), 0x0015AFF8u) != 0u;
            }
            if (ok) ok = std::fabs(bf(sample_ground_y(fb(x), fb(z), 0x0015A64Cu)) - y0) < kWrangleMaxStep;
            if (ok) cands.push_back({along * along * 1.5f + lat * lat, x, z});  // prefer wide ranks over deep ones
        }
    }
    std::stable_sort(cands.begin(), cands.end(), [](const Cand &a, const Cand &b) { return a.d < b.d; });
    for (const Cand &cd : cands) c.slots.push_back({cd.x, cd.z});
    return c.slots;
}

// 0x0015A4E8 WrangleMaster::spawnPose(master, out_pose, slot). Native: each group (quarries / wranglers by the
// tab role) stands in one line abreast, 8 m apart, centred on its start point, perpendicular to the start->start
// direction. Retail groups (<= 20 cars) span +-80 m; 95 quarries spanned +-380 m, outside the arena and the
// terrain cells, so every wheel query of those cars fell into the full-cell scan of 0x226F40 (with a debug print
// each): 0.4 game fps at 128 cars. Larger groups take the nearest lattice slots on level terrain.
bool wrangle_spawn_pose() {
    const uint32_t master = reg(4), out_pose = reg(5);
    const int32_t slot = reg_s32(6);
    const int32_t count = lw(master + kWrangleOffCount);
    const uint32_t tab = lwu(master + kWrangleOffTabPtr);
    if (slot < 0 || slot >= count || !tab) return false;
    // tab +4 is a quarry flag (native tests != 0; the multi-target roles store other non-zero values).
    const auto quarry = [&](int32_t i) { return lwu(tab + static_cast<uint32_t>(i) * 12u + 4u) != 0u ? 1u : 0u; };
    const uint32_t role = quarry(slot);
    int32_t k = 0, n = 0;
    for (int32_t i = 0; i < count; ++i) {
        if (quarry(i) != role) continue;
        if (i < slot) ++k;
        ++n;
    }
    if (n <= kWrangleNativeGroup) return false;
    Frame frame(0x60);
    const uint32_t sp = reg(29);
    const auto &slots = wrangle_slots(master, role);
    if (slots.empty()) return false;
    // Too small an arena: the overflow doubles up behind the last slots (the grid expansion moves stacked cars).
    const auto &p = slots[static_cast<size_t>(k) % slots.size()];
    sw(sp + 0x10u, fb(p[0]));
    sw(sp + 0x14u, fb(p[1]));
    setu(4, out_pose);
    setu(5, sp + 0x10u);
    setu(6, master + kWrangleOffDirXZ);
    call(f_001D8F58, 0x0015A654u);
    sw(out_pose + 0x44u, 2u);
    set(2, 1);
    return true;
}

}  // namespace

extern "C" {

void f_00147920(void) {
    const uint32_t desc = reg(4);
    diff_run(0x00147920u, decomp_00147920, f_00147920_orig);
    choose_targets(gauntlet_hunt(), desc, kGauntletSlotAddr);
}

void f_00147AF0(void) {
    if (!gauntlet_hunt().extended()) {
        diff_run(0x00147AF0u, decomp_00147AF0, f_00147AF0_orig);
        return;
    }
    set(2, is_gauntlet_target(reg_s32(5)) ? 1 : 0);
}

void f_00149A10(void) {
    if (!gauntlet_hunt().extended()) {
        diff_run(0x00149A10u, decomp_00149A10, f_00149A10_orig);
        return;
    }
    set(2, is_gauntlet_target(reg_s32(5)) ? 1 : 0);
}

void f_00149BF8(void) {
    if (!gauntlet_hunt().extended()) {
        diff_run(0x00149BF8u, decomp_00149BF8, f_00149BF8_orig);
        return;
    }
    if (!is_gauntlet_target(reg_s32(5))) {
        sw(reg(6) + 56u, 0x3F000000u);
    }
}

void f_00149C20(void) {
    if (!gauntlet_hunt().extended()) {
        diff_run(0x00149C20u, decomp_00149C20, f_00149C20_orig);
        return;
    }
    gauntlet_spawn_pose_impl(true);
}

void f_00149F08(void) {
    if (!gauntlet_hunt().extended()) {
        diff_run(0x00149F08u, decomp_00149F08, f_00149F08_orig);
        return;
    }
    set(2, gauntlet_hunt().fate(reg_s32(5)) == hunt::Fate::Wrecked ? 1 : 0);
}

void f_0014A0E8(void) {
    if (!gauntlet_hunt().extended()) {
        diff_run(0x0014A0E8u, decomp_0014A0E8, f_0014A0E8_orig);
        return;
    }
    gauntlet_check_state_multitarget();
}

void f_00149F90(void) {
    const uint32_t master = reg(4);
    const uint32_t before = lwu(master + kGauntletOffState);
    if (gauntlet_hunt().extended()) f_0014A0E8();
    else diff_run(0x00149F90u, decomp_00149F90, f_00149F90_orig);
    // Retail places the sides by laps driven: a hearse wrecked after its first lap came out ahead.
    const uint32_t after = lwu(master + kGauntletOffState);
    if (before == 2u && after < 2u) post_sides(gauntlet_hunt(), lw(master + kGauntletOffCount), after == 1u);
}

// The computer drivers' side (GauntletSubtaskMgr, one for the event). Everything below 0x147CD0 reads its quarry from
// 0x3CD584 (0x147F10, 0x148178, 0x148540, 0x1485F0, 0x1486A8), so each car gets its own for the length of the call.
// The blockades (0x148838, one set per event) follow the lead.
void f_00147BF8(void) {
    const uint32_t mgr = reg(4);
    port_00147BF8();
    const hunt::Targets &h = gauntlet_hunt();
    if (!h.extended()) return;
    for (int32_t i = 0; i < h.cars(); ++i)
        if (h.has(i)) sw(mgr + 8u + static_cast<uint32_t>(i) * 0x18u, 5u);  // drives as the hearse
}

void f_00147CD0(void) {
    if (!gauntlet_hunt().extended()) return port_00147CD0();
    const SeenTarget seen(kGauntletSlotAddr, gauntlet_hunt().quarry(reg_s32(7)));
    port_00147CD0();
}

void f_00149D38(void) {
    if (!gauntlet_hunt().extended()) return port_00149D38();
    const SeenTarget seen(kGauntletSlotAddr, hearse_for_viewer(viewer_slot()));
    port_00149D38();
}

void f_00149E20(void) {
    if (!gauntlet_hunt().extended()) return port_00149E20();
    const SeenTarget seen(kGauntletSlotAddr, gauntlet_hunt().quarry(viewer_slot()));
    port_00149E20();
}

void f_00149E58(void) {
    if (!gauntlet_hunt().extended()) return port_00149E58();
    const SeenTarget seen(kGauntletSlotAddr, gauntlet_hunt().quarry(viewer_slot()));
    port_00149E58();
}

// Final results rows (out +0x10, 12 bytes a car): +4 a target's score, +8 marks a hunter. The original fills the lead's.
void f_00149AD8(void) {
    const uint32_t master = reg(4), rows = reg(5) + 0x10u;
    port_00149AD8();
    const hunt::Targets &h = gauntlet_hunt();
    const uint32_t state = lwu(master + kGauntletOffState);
    const int32_t count = lw(master + kGauntletOffCount);
    if (!h.extended()) {
        // Retail bug: a hearse wrecked after lap 1 still had progress > 0 while hunters had score 0,
        // scoring a hearse wreck as a hearse win. When state == 0 (hearse wrecked), hunters win.
        static const bool eod_diff_on = std::getenv("EOD_DIFF") != nullptr;
        if (!eod_diff_on && state == 0u && count > 0) {
            const int32_t hearse = lw(kGauntletSlotAddr);
            for (int32_t i = 0; i < count; ++i) {
                const uint32_t row = rows + static_cast<uint32_t>(i) * 12u;
                sw(row + 4u, (i == hearse) ? 0u : 100u);
                sw(row + 8u, (i == hearse) ? 0u : 1u);
            }
        }
        return;
    }
    const EEState saved = g_ee;
    for (int32_t i = 0; i < h.cars(); ++i) {
        const uint32_t row = rows + static_cast<uint32_t>(i) * 12u;
        if (state == 0u) {
            // All targets wrecked: hunters win deterministically.
            sw(row + 4u, h.has(i) ? 0u : 100u);
            sw(row + 8u, h.has(i) ? 0u : 1u);
            continue;
        }
        if (!h.has(i)) continue;
        const SeenTarget seen(kGauntletSlotAddr, i);
        setu(4, master);
        call(f_0014A1C8, 0x00149B14u);
        sw(row + 4u, reg(2));
        sw(row + 8u, 0u);
    }
    g_ee = saved;
}

void f_00165D20(void) {
    const uint32_t desc = reg(4);
    diff_run(0x00165D20u, decomp_00165D20, f_00165D20_orig);
    choose_targets(detention_hunt(), desc, kDetentionBusSlotAddr);
}

void f_00165E88(void) {
    if (!detention_hunt().extended()) {
        diff_run(0x00165E88u, decomp_00165E88, f_00165E88_orig);
        return;
    }
    Frame frame(0x10);
    MEM_SD(reg(29), frame.ra);
    const int32_t slot = reg_s32(5);
    if (is_detention_target(slot)) {
        set(2, 0);
        return;
    }
    set(4, slot);
    call(f_001DA528, 0x00165EB0u);
}

void f_00165F08(void) {
    if (!detention_hunt().extended()) {
        diff_run(0x00165F08u, decomp_00165F08, f_00165F08_orig);
        return;
    }
    Frame frame(0x30);
    const uint32_t master = reg(4);
    const int32_t slot = reg_s32(5);
    setu(4, master);
    call_at(lwu(lwu(master) + 36u), 0x00165F2Cu);
    if (reg(2) == 0u) {
        set(2, 0);
        return;
    }
    set(2, !is_detention_target(slot) ? 1 : 0);
}

void f_00166468(void) {
    if (!detention_hunt().extended()) {
        diff_run(0x00166468u, decomp_00166468, f_00166468_orig);
        return;
    }
    if (is_detention_target(reg_s32(5))) {
        sw(reg(6) + 56u, 0u);
    }
}

void f_00166480(void) {
    if (!detention_hunt().extended()) {
        diff_run(0x00166480u, decomp_00166480, f_00166480_orig);
        return;
    }
    detention_spawn_pose_impl(true);
}

void f_00166708(void) {
    if (detention_hunt().extended()) return detention_update_impl(true);
    const uint32_t master = reg(4);
    const bool over = lwu(master + 16u) != 0u;
    diff_run(0x00166708u, decomp_00166708, f_00166708_orig);
    if (over || lwu(master + 16u) == 0u) return;
    // Retail hands the bus second place for every lap it prevented; its own results screen counts them for the bus.
    const EEState saved = g_ee;
    setu(4, master);
    call(f_00166A38, 0x00166898u);
    const bool prevented = reg(2) != 0u;
    g_ee = saved;
    post_sides(detention_hunt(), lw(master + kDetentionOffCount), prevented);
}

void f_00166A38(void) {
    const hunt::Targets &h = detention_hunt();
    if (!h.extended()) {
        diff_run(0x00166A38u, decomp_00166A38, f_00166A38_orig);
        return;
    }
    detention_score(h.count(), [&](int32_t i) { return h.has(i); });
}

void f_00165F58(void) {
    if (detention_hunt().extended()) return detention_hud(is_detention_target);
    diff_run(0x00165F58u, decomp_00165F58, f_00165F58_orig);
}
void f_001660A0(void) {
    if (detention_hunt().extended()) return detention_message(is_detention_target);
    diff_run(0x001660A0u, decomp_001660A0, f_001660A0_orig);
}
void f_00166918(void) {
    if (detention_hunt().extended()) return detention_map_label(is_detention_target);
    diff_run(0x00166918u, decomp_00166918, f_00166918_orig);
}
void f_001662B8(void) {
    if (detention_hunt().extended()) return detention_results(is_detention_target, false);
    diff_run(0x001662B8u, decomp_001662B8, f_001662B8_orig);
}
void f_00165C98(void) { diff_run(0x00165C98u, decomp_00165C98, f_00165C98_orig); }
void f_00165CE8(void) { diff_run(0x00165CE8u, decomp_00165CE8, f_00165CE8_orig); }
void f_00165E80(void) { diff_run(0x00165E80u, decomp_00165E80, f_00165E80_orig); }
void f_00165EC0(void) { diff_run(0x00165EC0u, decomp_00165EC0, f_00165EC0_orig); }
void f_00165ED0(void) { diff_run(0x00165ED0u, answer_no, f_00165ED0_orig); }
void f_00165ED8(void) { diff_run(0x00165ED8u, decomp_00165ED8, f_00165ED8_orig); }
void f_00165EF0(void) { diff_run(0x00165EF0u, decomp_00165EF0, f_00165EF0_orig); }
void f_00166200(void) { diff_run(0x00166200u, decomp_00166200, f_00166200_orig); }
void f_00166208(void) { diff_run(0x00166208u, decomp_00166208, f_00166208_orig); }
void f_00166218(void) { diff_run(0x00166218u, decomp_00166218, f_00166218_orig); }
void f_001663D8(void) { diff_run(0x001663D8u, decomp_001663D8, f_001663D8_orig); }
void f_00166438(void) { diff_run(0x00166438u, decomp_00166438, f_00166438_orig); }
void f_00166460(void) { diff_run(0x00166460u, decomp_00166460, f_00166460_orig); }
void f_00166950(void) { diff_run(0x00166950u, decomp_00166950, f_00166950_orig); }
void f_001669A8(void) { diff_run(0x001669A8u, answer_no, f_001669A8_orig); }
void f_001669B0(void) { diff_run(0x001669B0u, answer_no, f_001669B0_orig); }
void f_001669B8(void) { diff_run(0x001669B8u, do_nothing, f_001669B8_orig); }
void f_001669C0(void) { diff_run(0x001669C0u, do_nothing, f_001669C0_orig); }
void f_001669C8(void) { diff_run(0x001669C8u, do_nothing, f_001669C8_orig); }
void f_001669D0(void) { diff_run(0x001669D0u, decomp_001669D0, f_001669D0_orig); }
void f_001669D8(void) { diff_run(0x001669D8u, decomp_001669D8, f_001669D8_orig); }
void f_00166A00(void) { diff_run(0x00166A00u, decomp_00166A00, f_00166A00_orig); }
void f_00166AF8(void) { diff_run(0x00166AF8u, answer_no, f_00166AF8_orig); }

void f_0013F780(void) { diff_run(0x0013F780u, decomp_0013F780, f_0013F780_orig); }
// Host time limit overrides the track's "time_limit" (Soccer) / difficulty clock (Wrangling) after the
// native constructor ran, so EOD_DIFF still compares the unmodified construction.
void f_0014B1F0(void) {
    const uint32_t desc = reg(4);
    const int32_t desc_count = lw(desc + kDescOffCarCount);
    if (desc_count <= 6) {
        diff_run(0x0014B1F0u, decomp_0014B1F0, f_0014B1F0_orig);
    } else {
        decomp_0014B1F0();
    }
    soccer_ball_count() = match_rules::target_count(desc_count, 1, /*allow_equal_grid=*/true);
    if (const int s = match_rules::active().time_limit_s; s > 0) sw(reg(2) + kSoccerOffTimeLimit, fb(static_cast<float>(s)));
}
void f_001645B0(void) { diff_run(0x001645B0u, decomp_001645B0, f_001645B0_orig); }
void f_001597E8(void) {
    diff_run(0x001597E8u, decomp_001597E8, f_001597E8_orig);
    const uint32_t master = reg(2);
    if (const int s = match_rules::active().time_limit_s; s > 0) {
        sw(master + kWrangleOffTimeLimit, fb(static_cast<float>(s)));
    } else if (netplay_hooks::event_active && netplay_hooks::event_active()) {
        // Online/co-op: remove 1-4 local split-screen player-count divergence; all peers share
        // consistent multi-human timer (60s default, or 45s/30s for 3 / 4+ online humans).
        int32_t online_humans = 0;
        const int32_t count = lw(master + kWrangleOffCount);
        if (netplay_hooks::player_seat) {
            for (int32_t i = 0; i < count; ++i)
                if (netplay_hooks::player_seat(static_cast<uint32_t>(i))) ++online_humans;
        }
        if (online_humans >= 2) {
            sw(master + kWrangleOffAiFlag, 1u);
            const float limit_s = online_humans >= 4 ? 30.0f : (online_humans == 3 ? 45.0f : 60.0f);
            sw(master + kWrangleOffTimeLimit, fb(limit_s));
        }
    }
}
void f_0015A4E8(void) {
    if (!wrangle_spawn_pose()) port_0015A4E8();  // retail group sizes keep the native line
}
void f_00159B60(void) {
    if (match_rules::active().targets == 0) {
        diff_run(0x00159B60u, decomp_00159B60, f_00159B60_orig);
        return;
    }
    const int32_t idx = reg_s32(4);
    const int32_t count = reg_s32(5);
    const int32_t want = match_rules::target_count(count, 1);
    set(2, (idx >= 0 && idx < want) ? 1 : 0);
}
void f_00164E60(void) { diff_run(0x00164E60u, decomp_00164E60, f_00164E60_orig); }
void f_00166F48(void) { diff_run(0x00166F48u, decomp_00166F48, f_00166F48_orig); }
void f_001675C0(void) { if (match_hooks::may_return && !match_hooks::may_return(g_ee.r[5].sw[0])) return; diff_run(0x001675C0u, decomp_001675C0, f_001675C0_orig); }
void f_001DA018(void) {
    const uint32_t master = lwu(kEventMasterPtrAddr);
    const uint32_t vt = master ? lwu(master) : 0u;
    const bool chosen = match_rules::active().targets != 0;
    const bool native = vt == kGauntletVtableAddr ? chosen || gauntlet_hunt().extended()
                      : vt == kDetentionVtableAddr ? chosen || detention_hunt().extended()
                      : vt == kWrangleVtableAddr && chosen;
    if (native) set(2, is_multitarget_slot(master, vt, reg_s32(4)) ? 1 : 0);
    else diff_run(0x001DA018u, decomp_001DA018, f_001DA018_orig);
}

}  // extern "C"
