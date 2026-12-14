// decomp_battle_roster.cpp - Behaviorally exact C++ decompilation of SLUS_209.10's
// battle roster, event table loader, kill feed, and scene vehicle/weapon factory:
//
//   0x001244A8  EveLoadContests               - XML/tree loader for include / eve / myo_eve entries
//   0x0012C158  RosterBuildEventParticipants  - clamps participant count by human count & contest cap
//   0x001116E0  RosterResolveCarDescriptions  - resolves driver/vehicle names, pad bits, pace/trailer/ghost cars
//   0x00119428  HudGetParticipantDisplayName  - 18-byte profile name table lookup at 0x00437F9C
//   0x00166B50  BattleDrawKillMessages        - viewport-centered battle kill message HUD draw
//   0x0020FD48  SceneCreateCarAndWeapons      - allocates CarObject / GhostCar / PaceCar & chicken weapons
//
// Every replacement mirrors exact PS2 EE FPU ops, guest call order, return addresses ($ra),
// guest stack frames, and $v0 exit values so EOD_DIFF proves 0 mismatches against the
// recompiled originals while all mod & online wrappers remain intact.
#include "decomp_battle_roster.h"

#include "core/diff_harness.h"
#include "ee.h"
#include "memory.h"

#include <cstdint>

extern "C" {
// ---- Recompiled originals (config/hle.txt `wrap` entries) ----
void f_001244A8_orig(void);
void f_0012C158_orig(void);
void f_001116E0_orig(void);
void f_00119428_orig(void);
void f_00166B50_orig(void);
void f_0020FD48_orig(void);

// ---- Guest callees (called through public symbols so hooks/traces/diffs compose) ----
// EveLoadContests (0x001244A8):
void f_00123B98(void);  // EveParseEntry(dst_slot, id, xml_node)
void f_00124870(void);  // EveLoadIncludeFile(filename)
void f_00331DF0(void);  // Panic(fmt, ...)
void f_003A72D8(void);  // strcmp(a, b)
void f_003A7E80(void);  // strstr(haystack, needle)

// RosterBuildEventParticipants (0x0012C158):
void f_0012A270(void);  // RosterGetHumanCount()

// RosterResolveCarDescriptions (0x001116E0):
void f_00112408(void);  // RosterFinalizeDescriptions(header, records)
void f_0012A220(void);  // DriverIsHumanPad(driver_id, pad_idx)
void f_0012A2F0(void);  // RosterGetTrailerEntry(kind, idx)
void f_0012A368(void);  // RosterGetTrailerCount(kind)
void f_0012A460(void);  // VehicleInfoGetById(vehicle_id)
void f_0012A560(void);  // DriverInfoGetById(driver_id)
void f_0013D460(void);  // GetHumanPlayerCount()
void f_0013D480(void);  // GetPaceCarModePtr(arg)
void f_002DE1C0(void);  // IsSlotSpecialAiFlag(slot_idx)
void f_003A5FD0(void);  // memset(dst, val, size)
void f_003A778C(void);  // strcpy(dst, src)

// BattleDrawKillMessages (0x00166B50):
void f_00119428(void);  // HudGetParticipantDisplayName(slot) [wrapped]
void f_0011B8C8(void);  // HudDrawFormattedText(color, style, fmt, arg; f12 scale, f13 x, f14 y)
void f_0011DC30(void);  // HudGetRightEdge(viewport) [wrapped]
void f_0011DC50(void);  // HudGetLeftEdge(viewport)
void f_0011DC70(void);  // HudGetTopEdge(viewport)

// SceneCreateCarAndWeapons (0x0020FD48):
void f_00119058(void);  // GhostCarGetReplayHandle()
void f_0011F378(void);  // LoadingProgressTick(label; f12 weight)
void f_0012E870(void);  // GameAlloc(size, tag)
void f_00212778(void);  // InitCarCreateSubStruct(ptr)
void f_00217DF0(void);  // VisualCarInit(obj, create_info, rec)
void f_0021C2F8(void);  // GhostCarInit(obj, create_info, rec)
void f_0021C338(void);  // PaceCarInit(obj, create_info, rec)
void f_00227EE8(void);  // ChickenWeaponCreateForCar(slot, car_type, veh_name)
void f_002CE180(void);  // IsWeaponCreationSuppressed()
void f_00331E48(void);  // DebugPrintf(fmt, ...)
void f_003A7068(void);  // sprintf(buf, fmt, ...)
}

namespace {

using namespace decomp_battle;

// ---- Guest register & typed memory helpers ----
inline uint32_t reg(int r) { return g_ee.r[r].uw[0]; }
inline uint64_t reg64(int r) { return g_ee.r[r].ud[0]; }
inline void set(int r, int32_t v) { g_ee.r[r].sd[0] = v; }
inline void setu(int r, uint32_t v) { g_ee.r[r].sd[0] = static_cast<int32_t>(v); }
inline void set64(int r, uint64_t v) { g_ee.r[r].ud[0] = v; }

inline int8_t lb(uint32_t a) { return static_cast<int8_t>(MEM_LB(a)); }
inline int32_t lw(uint32_t a) { return static_cast<int32_t>(MEM_LW(a)); }
inline uint32_t lwu(uint32_t a) { return MEM_LW(a); }
inline void sb(uint32_t a, uint8_t v) { MEM_SB(a, v); }
inline void sw(uint32_t a, uint32_t v) { MEM_SW(a, v); }

inline void call(void (*fn)(void), uint32_t ra) {
    set64(31, ra);
    fn();
}

inline void call_at(uint32_t fn, uint32_t ra) {
    set64(31, ra);
    ee_call(fn);
}

inline void copy_bytes(uint32_t dst, uint32_t src, uint32_t count) {
    for (uint32_t i = 0; i < count; ++i) {
        MEM_SB(dst + i, static_cast<uint8_t>(MEM_LB(src + i)));
    }
}

struct Frame {
    uint32_t caller_sp;
    uint32_t sp;
    uint64_t saved_ra;
    explicit Frame(uint32_t size)
        : caller_sp(reg(29)), sp(caller_sp - size), saved_ra(reg64(31)) {
        setu(29, sp);
    }
    ~Frame() {
        setu(29, caller_sp);
        set64(31, saved_ra);
    }
};

// ---- Verified ELF string literal addresses (SLUS_209.10) ----
constexpr uint32_t kStrInclude        = 0x003EF4A0u; // "include"
constexpr uint32_t kStrName           = 0x003EF120u; // "name"
constexpr uint32_t kStrEve            = 0x003EF4A8u; // "eve"
constexpr uint32_t kStrTooManyEves    = 0x003EF4B0u; // "Too many eves (more than %d) increase MAX_EVES"
constexpr uint32_t kStrCantFindMode   = 0x003EEF78u; // "get_mode_info: can't find mode %d"
constexpr uint32_t kStrMode           = 0x003EF0C0u; // "mode"
constexpr uint32_t kStrMyoEve         = 0x003EF4E0u; // "myo_eve"
constexpr uint32_t kStrTooManyMyoEves = 0x003EF4E8u; // "Too many make-your-own eves (more than %d) - increase MAX_EVES"

constexpr uint32_t kStrPaceCarDriver  = 0x003ED570u; // "Pace Car" (9 bytes incl. NUL)
constexpr uint32_t kStrPaceCarVeh     = 0x003ED580u; // "PaceCar" (8 bytes incl. NUL)
constexpr uint32_t kStrWreckerDriver  = 0x003ED588u; // "Wrecker" (8 bytes incl. NUL)
constexpr uint32_t kStrWreckerVeh     = 0x003ED590u; // "wrecker" (8 bytes incl. NUL)
constexpr uint32_t kStrTrailerDriver  = 0x003ED598u; // "Trailer" (8 bytes incl. NUL)
constexpr uint32_t kStrEmptyTrailer   = 0x003ED558u; // ""
constexpr uint32_t kStrEmptyKillName  = 0x003F7520u; // ""

constexpr uint32_t kStrCreateCarsFmt  = 0x00406358u; // "+create_cars: num_cars = %d"
constexpr uint32_t kStrCreateCarFmt   = 0x00406378u; // "Create car %i"
constexpr uint32_t kStrCantMapCarType = 0x00406338u; // "world: Can't map CarType %d"
constexpr uint32_t kStrCarObject      = 0x004063A8u; // "CarObject"
constexpr uint32_t kStrGhostCarObject = 0x00406388u; // "GhostCarObject"
constexpr uint32_t kStrPaceCarObject  = 0x00406398u; // "PaceCarObject"

// Helper shared by "eve" and "myo_eve" branches in EveLoadContests (0x001244A8).
// Resolves the current game mode entry in kGameModeTableAddr and checks the
// optional "mode" attribute on `child` via vtable[6] + strstr.
bool eve_node_matches_current_mode(uint32_t child, uint32_t panic_ra,
                                   uint32_t attr_ra, uint32_t strstr_ra) {
    const int32_t cur_mode = lw(kCurrentGameModeAddr);
    uint32_t mode_idx = 0;
    bool found = false;
    for (; mode_idx < kGameModeTableCount; ++mode_idx) {
        if (lw(kGameModeTableAddr + mode_idx * kGameModeRowStride) == cur_mode) {
            found = true;
            break;
        }
    }
    if (!found) {
        setu(4, kStrCantFindMode);
        set(5, cur_mode);
        call(f_00331DF0, panic_ra);
    }

    const uint32_t entry = kGameModeTableAddr + mode_idx * kGameModeRowStride;
    const uint32_t mode_name = lwu(entry + 4u);
    int32_t enabled = lw(entry + 16u);

    const uint32_t vtbl = lwu(child);
    setu(4, child);
    setu(5, kStrMode);
    set(6, 0);
    call_at(lwu(vtbl + 24u), attr_ra);

    const uint32_t mode_attr = reg(2);
    if (mode_attr != 0u) {
        setu(4, mode_attr);
        setu(5, mode_name);
        call(f_003A7E80, strstr_ra);
        enabled = (reg(2) != 0u) ? 1 : 0;
    }
    return enabled != 0;
}

// ============================================================================
// 0x001244A8  EveLoadContests
// ============================================================================
void eve_load_contests_impl() {
    Frame frame(0xA0u);
    const uint32_t root = reg(4);
    if (root == 0u) {
        return;
    }

    int32_t child_idx = 0;
    for (;;) {
        const uint32_t root_vtbl = lwu(root);
        setu(4, root);
        set(5, child_idx);
        call_at(lwu(root_vtbl + 12u), 0x001247C8u);
        const uint32_t child = reg(2);
        if (child == 0u) {
            break;
        }

        // Check tag == "include"
        uint32_t child_vtbl = lwu(child);
        setu(4, child);
        call_at(lwu(child_vtbl + 8u), 0x00124504u);
        setu(4, reg(2));
        setu(5, kStrInclude);
        call(f_003A72D8, 0x00124514u);
        if (reg(2) == 0u) {
            child_vtbl = lwu(child);
            setu(4, child);
            setu(5, kStrName);
            set(6, 0);
            call_at(lwu(child_vtbl + 24u), 0x00124538u);
            setu(4, reg(2));
            call(f_00124870, 0x00124540u);
            ++child_idx;
            continue;
        }

        // Check tag == "eve"
        child_vtbl = lwu(child);
        setu(4, child);
        call_at(lwu(child_vtbl + 8u), 0x00124554u);
        setu(4, reg(2));
        setu(5, kStrEve);
        call(f_003A72D8, 0x00124564u);
        if (reg(2) == 0u) {
            const int32_t eve_count = lw(kEveTableCountAddr);
            if (eve_count >= kMaxEves) {
                setu(4, kStrTooManyEves);
                set(5, eve_count - 1);
                call(f_00331DF0, 0x00124590u);
            }
            if (eve_node_matches_current_mode(child, 0x001245FCu, 0x00124624u, 0x00124634u)) {
                const int32_t idx = lw(kEveTableCountAddr);
                const uint32_t dst = kEveTableAddr + static_cast<uint32_t>(idx) * kEveEntryStride;
                setu(4, dst);
                set(5, idx);
                setu(6, child);
                call(f_00123B98, 0x00124660u);
                sw(kEveTableCountAddr, static_cast<uint32_t>(lw(kEveTableCountAddr) + 1));
            }
            ++child_idx;
            continue;
        }

        // Check tag == "myo_eve"
        child_vtbl = lwu(child);
        setu(4, child);
        call_at(lwu(child_vtbl + 8u), 0x0012467Cu);
        setu(4, reg(2));
        setu(5, kStrMyoEve);
        call(f_003A72D8, 0x0012468Cu);
        if (reg(2) == 0u) {
            const int32_t myo_count = lw(kMyoEveTableCountAddr);
            if (myo_count >= kMaxEves) {
                setu(4, kStrTooManyMyoEves);
                set(5, myo_count - 1);
                call(f_00331DF0, 0x001246B8u);
            }
            if (eve_node_matches_current_mode(child, 0x00124724u, 0x0012474Cu, 0x0012475Cu)) {
                const int32_t idx = lw(kMyoEveTableCountAddr);
                const uint32_t dst = kMyoEveTableAddr + static_cast<uint32_t>(idx) * kMyoEveEntryStride;
                setu(4, dst);
                set(5, ~idx);
                setu(6, child);
                call(f_00123B98, 0x0012478Cu);
                const int32_t cur = lw(kMyoEveTableCountAddr);
                sw(kMyoEveTableCountAddr, static_cast<uint32_t>(cur + 1));
                sw(kMyoEveTableAddr + static_cast<uint32_t>(cur) * kMyoEveEntryStride + kMyoEveTailFlagOffset, 0u);
            }
        }
        ++child_idx;
    }
    // Loop exits when vtable[3](root, child_idx) returns 0 in $v0.
    set(2, 0);
}

// ============================================================================
// 0x0012C158  RosterBuildEventParticipants
// ============================================================================
void roster_build_event_participants_impl() {
    Frame frame(0x20u);
    const uint32_t contest = reg(4);
    const int32_t contest_cap = lw(contest + 0x10u);

    call(f_0012A270, 0x0012C16Cu);
    const int32_t humans = static_cast<int32_t>(reg(2));
    const uint32_t cap_addr = kRosterHumanCapTable + static_cast<uint32_t>(humans - 1) * 4u;
    const int32_t max_cars = lw(cap_addr);

    int32_t result = max_cars;
    if (humans < max_cars) {
        result = (humans < contest_cap) ? contest_cap : humans;
        if (result >= max_cars) {
            result = max_cars;
        }
    }
    set(2, result);
}

// Helper: append an empty GhostCar record (type 0x53, driver_id -20) to `records`.
void append_ghost_car_record(uint32_t desc, uint32_t records) {
    const int32_t idx = lw(desc + kDescOffCarCount);
    if (idx < 0 || idx >= static_cast<int32_t>(battle_layout::kSetupCapacity)) {
        return;
    }
    sw(desc + kDescOffCarCount, static_cast<uint32_t>(idx + 1));
    const uint32_t rec = records + static_cast<uint32_t>(idx) * kCarRecordStride;
    sw(rec + kCarOffType, kCarTypeGhost);
    sw(rec + kCarOffDriverId, static_cast<uint32_t>(-20));
    sb(rec + kCarOffVehicleName, 0u);
    sb(rec + kCarOffPadFlags, 0u);
    sw(rec + kCarOffVehicleParam, 0u);
    sb(rec + kCarOffDriverName, 0u);
}

// ============================================================================
// 0x001116E0  RosterResolveCarDescriptions
// ============================================================================
void roster_resolve_car_descriptions_impl() {
    Frame frame(0x260u);
    const uint32_t desc = reg(4);
    const uint32_t records = desc + kDescOffRecords;
    const int32_t initial_count = lw(desc + kDescOffCarCount);

    // 1. Resolve each base participant's vehicle info, Human/AI type, pad bits, and driver name.
    for (int32_t i = 0; i < initial_count; ++i) {
        const uint32_t rec = records + static_cast<uint32_t>(i) * kCarRecordStride;

        set(4, lw(rec + kCarOffDriverId));
        call(f_0012A560, 0x00111764u);
        const uint32_t driver_info = reg(2);

        set(4, lw(rec + kCarOffVehicleId));
        call(f_0012A460, 0x00111770u);
        const uint32_t veh_info = reg(2);

        sb(rec + kCarOffPadFlags, 0u);
        sw(rec + kCarOffVehicleParam, lwu(veh_info + 0x48u));
        sb(rec + kCarOffFlags72, 0u);
        sb(rec + kCarOffFlags73, 0u);
        sw(rec + kCarOffReserved64, 0u);
        sb(rec + kCarOffVehicleClass, static_cast<uint8_t>(lb(veh_info + 0x38u)));

        setu(4, rec + kCarOffVehicleName);
        setu(5, veh_info + 0x08u);
        call(f_003A778C, 0x0011179Cu);

        sw(rec + kCarOffType, kCarTypeAi);

        int32_t pad = 0;
        for (;;) {
            call(f_0013D460, 0x001117ECu);
            if (pad >= static_cast<int32_t>(reg(2))) {
                break;
            }
            set(4, lw(rec + kCarOffDriverId));
            set(5, pad);
            call(f_0012A220, 0x001117C0u);
            if (reg(2) != 0u) {
                const uint8_t flags = static_cast<uint8_t>((static_cast<uint8_t>(lb(rec + kCarOffPadFlags)) & 0xFCu) |
                                                           static_cast<uint8_t>(pad & 3));
                sw(rec + kCarOffType, kCarTypeHuman);
                sb(rec + kCarOffPadFlags, flags);
            }
            ++pad;
        }

        if (lwu(rec + kCarOffType) != kCarTypeHuman) {
            set(4, i);
            call(f_002DE1C0, 0x00111810u);
            if (reg(2) != 0u) {
                sb(rec + kCarOffPadFlags, static_cast<uint8_t>(static_cast<uint8_t>(lb(rec + kCarOffPadFlags)) | 0x04u));
            }
        }

        if (lw(desc + kDescOffEventType) == 0x127 && lwu(rec + kCarOffType) == kCarTypeHuman) {
            sb(rec + kCarOffPadFlags, static_cast<uint8_t>(static_cast<uint8_t>(lb(rec + kCarOffPadFlags)) | 0x04u));
        }

        setu(4, rec + kCarOffDriverName);
        setu(5, driver_info + 0x08u);
        call(f_003A778C, 0x00111858u);
    }

    // 2. Optional pre-trailer GhostCar entry.
    if (lw(desc + kDescOffHasGhost) != 0 && lw(desc + kDescOffGhostOrder) == 0) {
        append_ghost_car_record(desc, records);
    }

    // 3. Build stack templates at the exact original offsets (preserving untouched stack bytes).
    const uint32_t pace_tpl = frame.sp + 0x000u;
    sw(pace_tpl + kCarOffType, kCarTypePaceCar);
    copy_bytes(pace_tpl + kCarOffDriverName, kStrPaceCarDriver, 9u);
    copy_bytes(pace_tpl + kCarOffVehicleName, kStrPaceCarVeh, 8u);
    sw(pace_tpl + kCarOffDriverId, static_cast<uint32_t>(-10));
    sw(pace_tpl + kCarOffVehicleId, static_cast<uint32_t>(-10));
    sb(pace_tpl + kCarOffPadFlags, 0u);
    sw(pace_tpl + kCarOffVehicleParam, 0u);

    const uint32_t wrecker_tpl = frame.sp + 0x080u;
    sw(wrecker_tpl + kCarOffType, kCarTypeWrecker);
    copy_bytes(wrecker_tpl + kCarOffDriverName, kStrWreckerDriver, 8u);
    copy_bytes(wrecker_tpl + kCarOffVehicleName, kStrWreckerVeh, 8u);
    sw(wrecker_tpl + kCarOffDriverId, static_cast<uint32_t>(-30));
    sw(wrecker_tpl + kCarOffVehicleId, static_cast<uint32_t>(-30));
    sb(wrecker_tpl + kCarOffPadFlags, 0u);
    sw(wrecker_tpl + kCarOffVehicleParam, 0u);

    const uint32_t trailer_tpl = frame.sp + 0x100u;
    sw(trailer_tpl + kCarOffType, kCarTypeTrailer);
    copy_bytes(trailer_tpl + kCarOffDriverName, kStrTrailerDriver, 8u);
    sb(trailer_tpl + kCarOffVehicleName, static_cast<uint8_t>(lb(kStrEmptyTrailer)));
    sw(trailer_tpl + kCarOffDriverId, static_cast<uint32_t>(-31));
    sw(trailer_tpl + kCarOffVehicleId, static_cast<uint32_t>(-31));
    sb(trailer_tpl + kCarOffPadFlags, 0u);
    sw(trailer_tpl + kCarOffVehicleParam, 0u);

    // Check whether a Pace Car should be appended.
    set(4, -1);
    call(f_0013D480, 0x001119D4u);
    const int32_t pace_count = (lwu(reg(2)) != 0u) ? 1 : 0;

    setu(4, frame.sp + 0x190u);
    set(5, 0);
    set(6, 8);
    call(f_003A5FD0, 0x001119ECu);

    setu(4, frame.sp + 0x198u);
    set(5, 0);
    set(6, 8);
    call(f_003A5FD0, 0x00111A04u);

    if (pace_count > 0) {
        const int32_t idx = lw(desc + kDescOffCarCount);
        if (idx >= 0 && idx < static_cast<int32_t>(battle_layout::kSetupCapacity)) {
            const uint32_t dst = records + static_cast<uint32_t>(idx) * kCarRecordStride;
            copy_bytes(dst, pace_tpl, kCarRecordStride);
            sw(desc + kDescOffCarCount, static_cast<uint32_t>(idx + 1));
        }
    }

    // 4. Event type 0x8000 flag: mark the second half of the roster as Trailer type (0x56).
    // For odd total, start at ceil(total/2) so floor(total/2) pairs are chained and the odd car runs solo.
    const uint32_t event_type = lwu(desc + kDescOffEventType);
    if ((event_type & 0x8000u) != 0u) {
        const int32_t total = lw(desc + kDescOffCarCount);
        const int32_t half = (total + 1) / 2;
        for (int32_t k = half; k < total; ++k) {
            sw(records + static_cast<uint32_t>(k) * kCarRecordStride + kCarOffType, kCarTypeTrailer);
        }
    }

    // 5. Event type 0x800 flag (Trailer Race): append one trailer record per initial participant.
    if ((event_type & 0x800u) != 0u) {
        set(4, 1);
        call(f_0012A368, 0x00111C70u);
        const int32_t trailer_pool = static_cast<int32_t>(reg(2)) > 0 ? static_cast<int32_t>(reg(2)) : 1;
        for (int32_t t = 0; t < initial_count; ++t) {
            const int32_t idx = lw(desc + kDescOffCarCount);
            if (idx < 0 || idx >= static_cast<int32_t>(battle_layout::kSetupCapacity)) {
                break;
            }
            sw(desc + kDescOffCarCount, static_cast<uint32_t>(idx + 1));
            const uint32_t rec = records + static_cast<uint32_t>(idx) * kCarRecordStride;

            set(4, 1);
            set(5, t % trailer_pool);
            call(f_0012A2F0, 0x00111C78u);
            const int32_t trailer_veh_id = lw(reg(2) + 4u);

            copy_bytes(rec, trailer_tpl, kCarRecordStride);
            sw(rec + kCarOffVehicleId, static_cast<uint32_t>(trailer_veh_id));

            set(4, trailer_veh_id);
            call(f_0012A460, 0x00111D68u);
            const uint32_t veh_info = reg(2);

            setu(4, rec + kCarOffVehicleName);
            setu(5, veh_info + 0x08u);
            call(f_003A778C, 0x00111D74u);
        }
    }

    // 6. Optional post-trailer GhostCar entry.
    if (lw(desc + kDescOffHasGhost) != 0 && lw(desc + kDescOffGhostOrder) != 0) {
        append_ghost_car_record(desc, records);
    }

    // 7. Finalize participant descriptions; exit $v0 comes from f_00112408.
    setu(4, desc + kDescOffHeader);
    setu(5, records);
    call(f_00112408, 0x00111DDCu);
}

// ============================================================================
// 0x00119428  HudGetParticipantDisplayName
// ============================================================================
void hud_get_participant_display_name_impl() {
    const uint32_t slot = reg(4);
    const uint32_t addr = kProfileNameTableAddr + slot * kProfileNameStride;
    setu(2, addr);
}

// ============================================================================
// 0x00166B50  BattleDrawKillMessages
// ============================================================================
void battle_draw_kill_messages_impl() {
    const uint32_t caller_sp = reg(29);
    const uint64_t saved_ra = reg64(31);
    const uint32_t sp = caller_sp - 0x50u;
    setu(29, sp);

    const uint32_t queue = reg(4);
    const uint32_t viewport = reg(5);

    call(f_0013D460, 0x00166B78u);
    const int32_t humans = static_cast<int32_t>(reg(2));
    const uint32_t scale_bits = (humans < 3) ? 0x3F800000u : 0x3F400000u;  // 1.0f : 0.75f

    setu(4, viewport);
    call(f_0011DC50, 0x00166B9Cu);
    const float left_x = g_ee.fpr[0].f;

    setu(4, viewport);
    call(f_0011DC30, 0x00166BA8u);
    const float right_x = g_ee.fpr[0].f;

    FReg half;
    half.u = 0x3F000000u;  // 0.5f
    FReg center_x;
    center_x.f = fmul_ps2(fadd_ps2(left_x, right_x), half.f);

    setu(4, viewport);
    call(f_0011DC70, 0x00166BC0u);
    const uint32_t top_y_bits = g_ee.fpr[0].u;

    int32_t head = lw(queue + kKillQueueOffHead);
    const int32_t tail = lw(queue + kKillQueueOffTail);
    if (head == tail) {
        set(2, tail);
        setu(29, caller_sp);
        set64(31, saved_ra);
        return;
    }

    const uint32_t entry = queue + static_cast<uint32_t>(head) * kKillQueueEntryStride;
    const int32_t other_slot = lw(entry + 4u);
    uint32_t name_ptr = kStrEmptyKillName;
    if (other_slot >= 0) {
        set(4, other_slot);
        call(f_00119428, 0x00166BF4u);
        head = lw(queue + kKillQueueOffHead);
        name_ptr = reg(2);
    }

    const uint32_t msg_fmt = lwu(queue + static_cast<uint32_t>(head) * kKillQueueEntryStride);

    // Tail-call f_0011B8C8 after restoring caller's $sp and $ra.
    set(4, -1);
    set(5, 0x44);
    setu(6, msg_fmt);
    setu(7, name_ptr);
    g_ee.fpr[12].u = scale_bits;
    g_ee.fpr[13].u = center_x.u;
    g_ee.fpr[14].u = top_y_bits;
    setu(29, caller_sp);
    set64(31, saved_ra);
    f_0011B8C8();
}

// ============================================================================
// 0x0020FD48  SceneCreateCarAndWeapons
// ============================================================================
void scene_create_car_and_weapons_impl() {
    Frame frame(0x190u);
    const uint32_t desc = reg(4);
    const uint32_t records = desc + kDescOffRecords;
    const uint32_t count_addr = desc + kDescOffCarCount;

    setu(4, kStrCreateCarsFmt);
    set(5, lw(count_addr));
    call(f_00331E48, 0x0020FD8Cu);

    const int32_t initial_count = lw(count_addr);
    if (initial_count <= 0) {
        set(2, initial_count);
        return;
    }

    int32_t i = 0;
    do {
        setu(4, kSceneCarScratchBuf);
        setu(5, kStrCreateCarFmt);
        set(6, i);
        call(f_003A7068, 0x0020FDC4u);

        g_ee.fpr[12].u = 0x43FA0000u;  // 500.0f
        setu(4, kSceneCarScratchBuf);
        call(f_0011F378, 0x0020FDD4u);

        const uint32_t rec = records + static_cast<uint32_t>(i) * kCarRecordStride;
        uint32_t car_type = lwu(rec + kCarOffType);
        copy_bytes(frame.sp + 0x68u, rec, kCarRecordStride);
        sw(frame.sp + 0xE0u, static_cast<uint32_t>(i));

        // Map CarType -> (factory_a, factory_b) via table at 0x003D1A98.
        uint32_t entry = kCarTypeFactoryTable;
        while (lwu(entry) != 0u && lwu(entry + 4u) != car_type) {
            entry += kCarTypeFactoryStride;
        }
        uint32_t factory_a = lwu(entry);
        uint32_t factory_b = lwu(entry + 8u);
        if (factory_a == 0u) {
            setu(4, kStrCantMapCarType);
            setu(5, car_type);
            call(f_00331DF0, 0x0020FF1Cu);
            car_type = lwu(rec + kCarOffType);
            factory_a = lwu(entry);
            factory_b = lwu(entry + 8u);
        }

        sw(frame.sp + 0x00u, factory_a);
        sw(frame.sp + 0x04u, factory_b);

        // Jump table 0x004063C0: only GhostCar (0x53) populates sp + 0xE8.
        if (car_type == kCarTypeGhost) {
            call(f_00119058, 0x0020FF60u);
            sw(frame.sp + 0xE8u, reg(2));
        }

        setu(4, frame.sp + 0x18u);
        set(5, 0);
        set(6, 0x50);
        call(f_003A5FD0, 0x0020FF74u);

        setu(4, frame.sp + 0x58u);
        call(f_00212778, 0x0020FF7Cu);

        car_type = lwu(rec + kCarOffType);
        uint32_t car_obj = 0u;
        if (car_type == kCarTypeGhost) {
            set(4, 0x654);
            setu(5, kStrGhostCarObject);
            call(f_0012E870, 0x0020FFC8u);
            setu(4, reg(2));
            setu(5, frame.sp);
            setu(6, rec);
            call(f_0021C2F8, 0x0020FFD8u);
            car_obj = reg(2);
        } else if (car_type == kCarTypePaceCar) {
            set(4, 0x654);
            setu(5, kStrPaceCarObject);
            call(f_0012E870, 0x0020FFECu);
            setu(4, reg(2));
            setu(5, frame.sp);
            setu(6, rec);
            call(f_0021C338, 0x0020FFFCu);
            car_obj = reg(2);
        } else {
            set(4, 0x654);
            setu(5, kStrCarObject);
            call(f_0012E870, 0x0020FFA0u);
            setu(4, reg(2));
            setu(5, frame.sp);
            setu(6, rec);
            call(f_00217DF0, 0x0020FFB0u);
            car_obj = reg(2);
        }

        // Native weapon creation for Human cars when not suppressed.
        if (lwu(rec + kCarOffType) == kCarTypeHuman) {
            call(f_002CE180, 0x00210018u);
            if (reg(2) == 0u) {
                set(4, i);
                setu(5, lwu(rec + kCarOffType));
                setu(6, rec + kCarOffVehicleName);
                call(f_00227EE8, 0x00210030u);
            }
        }

        // Register visual car in both scene pointer arrays.
        const int32_t n1 = lw(kSceneCarList1Count);
        const uint32_t arr1 = lwu(kSceneCarList1Ptr);
        const int32_t n2 = lw(kSceneCarList2Count);
        const uint32_t arr2 = lwu(kSceneCarList2Ptr);
        sw(arr1 + static_cast<uint32_t>(n1) * 4u, car_obj);
        sw(kSceneCarList1Count, static_cast<uint32_t>(n1 + 1));
        sw(arr2 + static_cast<uint32_t>(n2) * 4u, car_obj);
        sw(kSceneCarList2Count, static_cast<uint32_t>(n2 + 1));

        ++i;
    } while (i < lw(count_addr));

    set(2, 0);
}

}  // namespace

// ============================================================================
// Public diff_run entry points (called by wrappers in battle_events.cpp & battle_bots.cpp)
// ============================================================================
extern "C" {

void eod_battle_001244A8(void) {
    diff_run(0x001244A8u, eve_load_contests_impl, f_001244A8_orig);
}

void eod_battle_0012C158(void) {
    diff_run(0x0012C158u, roster_build_event_participants_impl, f_0012C158_orig);
}

void eod_battle_001116E0(void) {
    diff_run(0x001116E0u, roster_resolve_car_descriptions_impl, f_001116E0_orig);
}

void eod_battle_00119428(void) {
    diff_run(0x00119428u, hud_get_participant_display_name_impl, f_00119428_orig);
}

void eod_battle_00166B50(void) {
    diff_run(0x00166B50u, battle_draw_kill_messages_impl, f_00166B50_orig);
}

void eod_battle_0020FD48(void) {
    diff_run(0x0020FD48u, scene_create_car_and_weapons_impl, f_0020FD48_orig);
}

}  // extern "C"
