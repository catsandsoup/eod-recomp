#pragma once
// Battle layout shared by the runtime hooks and tools/recomp.py (keep the two in
// step; tools/tests/test_battle_layout.py compares them).
//
// Native SLUS_209.10 BattleMaster (vtable 0x3F7770) was 0x5AC bytes: sixteen
// 0x44-byte respawn records at +0x10, their count at +0x450, four 0x50-byte
// participant records at +0x454, a four-word ranking at +0x594, the spawn
// rotation at +0x5A4 and the participant count at +0x5A8. Only the Battle class
// methods (0x166B00-0x168000) touch these fields. The recompiler moves the
// ranking/spawn/count words past a kCapacity-record participant array and grows
// the allocation; record offsets and every other field keep their native place.
#include <cstdint>

namespace battle_layout {
constexpr uint32_t kMasterVtable = 0x003F7770;
constexpr uint32_t kRespawnCount = 0x450;
constexpr uint32_t kParticipants = 0x454;
constexpr uint32_t kParticipantStride = 0x50;
constexpr uint32_t kCapacity = 128;  // = kMaxCars (kSetupCapacity): every grid car can be a Battle participant
constexpr uint32_t kRanking = kParticipants + kCapacity * kParticipantStride;  // 0x954
constexpr uint32_t kSpawnIndex = kRanking + kCapacity * 4;                     // 0x994
constexpr uint32_t kCount = kSpawnIndex + 4;                                   // 0x998
constexpr uint32_t kMasterSize = kCount + 4;                                   // 0x99C
static_assert(kCount + 4 == kMasterSize && kMasterSize < 0x8000);  // 16-bit immediates in recomp.py

// Race setup / world description (WD, 0x9E0 bytes native): header 0x2C, setup records of 0x78 at +0x2C
// (native 20), count at +0x98C, event setup E at +0x990..+0x9E0 (event type +0x9A4, laps +0x9B0,
// contest +0x9D0). WD lives at sp+0 of owner frames (tools/recomp.py SETUP_OWNERS, GameDoSingle C++).
// The recompiler grows the record array to kSetupCapacity: every native tail offset >= kSetupTail
// (and every owner-frame sp offset >= kSetupTail) moves up by kSetupGrowth. Native callee sites with
// an immediate in [0x960, kSetupEnd] are checked at run time against the live owner WDs (ee.h
// eod_setup_fix), so unrelated structs keep their offsets. C++ code uses setup_off().
constexpr uint32_t kSetupRecords = 0x2C;
constexpr uint32_t kSetupStride = 0x78;
constexpr uint32_t kSetupNative = 20;
constexpr uint32_t kSetupCapacity = 128;
constexpr uint32_t kSetupTail = 0x98C;
constexpr uint32_t kSetupEnd = 0x9E0;
constexpr uint32_t kSetupGrowth = (kSetupCapacity - kSetupNative) * kSetupStride;
static_assert(kSetupRecords + kSetupNative * kSetupStride == kSetupTail && kSetupGrowth % 16 == 0);
constexpr uint32_t setup_off(uint32_t native) { return native >= kSetupTail ? native + kSetupGrowth : native; }
// DAVMap struct (0x12A700 arg a0, in the setup owner frames right after the WD): n +0, driver ids +4,
// m +0x7C, chassis ids +0x80, native room for 30 each (0x12AB38 panics above). Grown to kChassisCapacity: owner-frame
// offsets at or above the struct's +0xF8 move up by kChassisGrowth as well (tools/recomp.py SETUP_OWNERS).
constexpr uint32_t kChassisNative = 30;
constexpr uint32_t kChassisCapacity = kSetupCapacity + 16;  // every grid car plus the special requests (cops, targets)
constexpr uint32_t kChassisArrayEnd = 0x80 + kChassisNative * 4;
constexpr uint32_t kDavmapShift = (kChassisCapacity - kChassisNative) * 4;  // m and chassis[] move up by this
constexpr uint32_t kChassisGrowth = (2 * kDavmapShift + 15) & ~15;
constexpr uint32_t kDavmapSize = 0xF8 + 2 * kDavmapShift;
// Offset in an owner frame whose chassis request sits at native sp+chassis (GameDoSingle: 0x9E0).
constexpr uint32_t owner_off(uint32_t native, uint32_t chassis = 0x9E0) {
    return setup_off(native) + (native >= chassis + kChassisArrayEnd ? kChassisGrowth : 0);
}

// Most cars any grid may hold (race, derby, battle).
constexpr uint32_t kMaxRaceCars = kSetupCapacity;
static_assert(kCapacity == kSetupCapacity);
constexpr uint32_t kMaxCars = kMaxRaceCars;  // Battle too (participants above)

// Runtime-owned guest memory in EE kernel RAM (0x00083000-0x000FE000 is never
// touched by the game or the HLE kernel: syscall table 0x10000, thread-exit
// trampoline 0x81000, interrupt stack below 0xFF000).
constexpr uint32_t kGuestBase = 0x00090000;
// The Eve contest table, relocated from 0x003C61A8 (320 x 0x28) by the
// recompiler. Native contests keep their index; added Battle contests follow.
constexpr uint32_t kContestTable = 0x00090000;
constexpr uint32_t kContestStride = 0x28;
constexpr uint32_t kContestCapacity = 512;
static_assert(kContestTable + kContestCapacity * kContestStride <= 0x00096000);
constexpr uint32_t kStrings = 0x00096000;      // display names and VAL key/value text
constexpr uint32_t kSections = 0x00097000;     // synthesized VAL sections
constexpr uint32_t kExternalTable = 0x00098000; // alternate c_battle.va0 for tracks without one
constexpr uint32_t kExternalTableSize = 0x2000;
constexpr uint32_t kScratch = 0x0009A000;      // native call arguments
// The world's own race setup (native 0x00495250, 0x9D8 bytes cleared, copied from the owner WD by
// world init 0x20E360, written to replays by 0x2116A8) lives here in the grown layout.
constexpr uint32_t kSetupGlobal = 0x0009B000;
constexpr uint32_t kSetupGlobalNative = 0x00495250;
constexpr uint32_t kSetupClear = 0x9D8;  // native memset size of a WD (0x210E50, 0x210D28)
// Participant car table (native g_ParticipantCarTable 0x00447458, 20 pointers): one pointer per grid
// slot. 130 words because the native clear (0x176BD0) and drain (0x1793DC) loops step ten at a time.
constexpr uint32_t kParticipantTable = 0x0009F000;
constexpr uint32_t kParticipantWords = 130;
// g_DriverTable (native 0x00485230, 20 Driver*; count 0x0048522C): tools/recomp.py DRIVER_SITES.
constexpr uint32_t kDriverTable = 0x0009F400;
// AI chase target per driver (native 0x003CD968, int[20]; 0x16C0B0 writes, 0x16CB10 walks the chain).
constexpr uint32_t kAiChaseTable = 0x0009F600;
// MotiveTG ctor 0x1699B0 rolls one float per car into element+0x1C (room for 20, overruns the subobject at
// +0x6C) only to pick the best; the rolls go here instead (0x169B3C).
constexpr uint32_t kMotiveRolls = 0x0009F800;
// The Eve's DAVMap (native 0x00439578, 0xF8 bytes), grown like the owner copies (tools/recomp.py DAVMAP_GLOBAL_SITES).
constexpr uint32_t kDavmapGlobal = 0x000A0000;
// AI skill per grid slot (native 0x003CD768, 21 x 0xC: 0x15ED10 fills, 0x15F310..0x15F7A8 read; the native
// fields from +0xFC on stay put). tools/recomp.py ABS_SITES.
constexpr uint32_t kAiSkillTable = 0x000A1000;
// AI::AICarInfo* per grid slot (native 0x003CD110, 20; filled by 0x137BB8, walked by 0x137ED8/0x137FC0 five at
// a time, so the slot count is a multiple of 5 >= kMaxCars). tools/recomp.py ABS_SITES.
constexpr uint32_t kAiCarInfoTable = 0x000A1800;
constexpr uint32_t kAiCarInfoSlots = (kMaxCars + 4) / 5 * 5;
// Contest scoring per-slot tables (native 20 words each: order 0x00485030 (init 0x1B4088 ten at a time),
// 0x004852F0 and 0x00485340 (0x1BB708 five at a time)); slot count a multiple of 10 >= kMaxCars.
constexpr uint32_t kContestSlots = (kMaxCars + 9) / 10 * 10;
constexpr uint32_t kContestOrder = 0x000A2000;
constexpr uint32_t kContestRankA = 0x000A2400;
constexpr uint32_t kContestRankB = 0x000A2800;
// Contest object per participant (native 0x004850F0, 20 ptrs + count at +0x50; 0x1B4630/0x1B47E8/0x1BB968/
// 0x1BBED0). Count moves to +kMaxCars*4.
constexpr uint32_t kContestObjs = 0x000A2C00;
// Race record manager (native 0x00483F30: WD event block copy 0x44, 20 records of 0x78 at +0x44 filled from the
// WD by 0x1B0018, count at +0x9A4). Relocated with kMaxCars records; count follows them. 0x4848D8 stays native.
constexpr uint32_t kRaceRecords = 0x000A3000;
constexpr uint32_t kRaceRecordCount = 0x44 + kMaxCars * 0x78;
// Heap CarLapTable (native 20 ptrs + capacity at +0x50) and RaceResults (20 x 0x1C) capacity; 0x1B1900 frees
// five at a time, so a multiple of 5.
constexpr uint32_t kLapTableSlots = (kMaxCars + 4) / 5 * 5;
// Live car object list (native 0x003CE4F8, 20 ptrs; count stays at native 0x003CE548). Appended by 0x185390,
// walked by 0x187BE8.
constexpr uint32_t kCarObjList = 0x000A7000;
// Race record standings order int[20] (native 0x004848E0) and per-car float[20][2] (native 0x00483E90).
constexpr uint32_t kRaceStandings = 0x000A7400;
constexpr uint32_t kRacePairs = 0x000A7800;
// Awards eve_info event records hold 20 entries / finish slots (0x200B10, 0x200C68, 0x201BB8): capped there.
constexpr uint32_t kAwardsEntries = 20;
// AI driver state int[20] (native 0x003CD528; 0x145648 set, 0x142D38 walk).
constexpr uint32_t kAiDriverState = 0x000A8000;
// Driver/AI controller object per participant (native 0x003CE718, 20 ptrs; walks 0x191F58 end ptr, 0x194E18 slti).
constexpr uint32_t kDriverObjs = 0x000A8200;
// wheelmod Wheel* [slot*4 + wheel] (native 0x003D1E10, 160 = 40 slots; 0x2210B8 checks ten at a time).
constexpr uint32_t kWheelEntries = (kMaxCars * 4 + 9) / 10 * 10;
constexpr uint32_t kWheelTable = 0x000A8400;
// Weapon/chicken scene object per car slot (native 0x003D20A8, 20 ptrs; count stays native 0x003D20F8;
// 0x227E30 clears ten at a time).
constexpr uint32_t kWeaponObjSlots = (kMaxCars + 9) / 10 * 10;
constexpr uint32_t kWeaponObjs = 0x000A8C40;
// Streaming (IOP strm) request buffers (native 0x004B8240, two of 0x140: count +0, 16 requests of 0x10 at +0x40;
// 0x33D350/0x33DB80 append and panic when full, 0x33D218 sends one per tick by RPC 3). Every car's engine/voice
// streams can land in one tick, so a big grid needs far more than 16. runtime/iop/stream.cpp reads the RPC size.
constexpr uint32_t kStreamReqCap = 1024;
constexpr uint32_t kStreamReqStride = 0x40 + kStreamReqCap * 0x10;
constexpr uint32_t kStreamReqs = 0x000A9000;
constexpr uint32_t kGuestEnd = kStreamReqs + 2 * kStreamReqStride;
// Ghost race per-slot ghost index (native int[20] at 0x00437DD4 in the ghost block 0x00437DA8, followed by
// its count +124): slots >= kGhostNative live here, indexed by grid slot (src/decomp_ghost_race.cpp).
constexpr uint32_t kGhostNative = 20;
constexpr uint32_t kGhostSlots = 0x000B2000;
// Interlude / rolling-start car array (native 0x00494F50, 20 x 0x14, followed by car_count 0x4950E0).
constexpr uint32_t kInterludeCars = 0x000B3000;
// Weapon registry (native 0x003CE3F8, 16 x 0xC; count stays native 0x003CE4B8).
constexpr uint32_t kWeaponRegistry = 0x000B4000;
// TrailerCar* table (native 0x003CF1A8, 20 ptrs; count stays native 0x003CF1F8).
constexpr uint32_t kTrailerCars = 0x000B4800;
// SPU command batch buffers (native 0x004B2780 200x0xC and 0x004B3100 200x8; count stays native 0x004B277C).
constexpr uint32_t kSpuCmdCap = 1024;
constexpr uint32_t kSpuCmdBatchA = 0x000B5000;
constexpr uint32_t kSpuCmdBatchB = 0x000B8000;
// Eve chassis handle scratch table (native 0x00439500, 30 words before old kDavmapGlobal 0x439578;
// at 128+ cars f_0011F9E8 overflowed into g_DriverCount 0x439700 and g_VehicleCount 0x439704).
constexpr uint32_t kEveChassisHandles = 0x000BA000;
// CarChunkSys car_tex slot count (0x306470 frees ten at a time, so a multiple of 10 >= kMaxCars).
constexpr uint32_t kCarChunkSlots = (kMaxCars + 9) / 10 * 10;
// KillDerbyMaster (native 0x5C4: 20 x 0x48 at +8, tail +0x5A8..+0x5C4).
constexpr uint32_t kKillDerbyNative = 20;
constexpr uint32_t kKillDerbyTail = 0x8 + kMaxCars * 0x48;
constexpr uint32_t kKillDerbySize = kKillDerbyTail + 0x1C;
// TrailerMaster (native 0x250: 20 x 0x1C at +0xC, tail +0x23C..+0x250).
constexpr uint32_t kTrailerMasterTail = 0xC + kMaxCars * 0x1C;
constexpr uint32_t kTrailerMasterSize = kTrailerMasterTail + 0x14;
static_assert(kGuestEnd <= kGhostSlots && kGhostSlots + kMaxCars * 4 <= kInterludeCars &&
              kInterludeCars + kMaxCars * 0x14 <= kWeaponRegistry &&
              kWeaponRegistry + kMaxCars * 0xC <= kTrailerCars &&
              kTrailerCars + kMaxCars * 4 <= kSpuCmdBatchA &&
              kSpuCmdBatchA + kSpuCmdCap * 0xC <= kSpuCmdBatchB &&
              kSpuCmdBatchB + kSpuCmdCap * 8 <= kEveChassisHandles &&
              kEveChassisHandles + kChassisCapacity * 4 <= 0x000FE000 &&
              kKillDerbySize < 0x8000 && kTrailerMasterSize < 0x8000);

// CarMgr::info (heap block, pointer at 0x00495D80; init 0x2134A0 in src/car_slots.cpp): native 0x1818 bytes =
// 20 car records of 0x12C, two counters at +0x1770/+0x1774, index tables A[20] at +0x1778 and B[20] at
// +0x17C8. Grown: kMaxCars records, then the counters and two kMaxCars-word tables.
constexpr uint32_t kCarMgrStride = 0x12C;
constexpr uint32_t kCarMgrCounters = kMaxCars * kCarMgrStride;   // native 0x1770
constexpr uint32_t kCarMgrTableA = kCarMgrCounters + 8;          // native 0x1778
constexpr uint32_t kCarMgrTableB = kCarMgrTableA + kMaxCars * 4; // native 0x17C8
constexpr uint32_t kCarMgrSize = kCarMgrTableB + kMaxCars * 4;   // native 0x1818
static_assert(kSetupGlobal + kSetupEnd + kSetupGrowth <= kParticipantTable);
static_assert(kParticipantTable + kParticipantWords * 4 <= kDriverTable && kDriverTable + kMaxCars * 4 <= kAiChaseTable &&
              kAiChaseTable + kMaxCars * 4 <= kMotiveRolls && kMotiveRolls + kMaxCars * 4 <= kDavmapGlobal &&
              kDavmapGlobal + kDavmapSize <= kAiSkillTable && kAiSkillTable + (kMaxCars + 1) * 0xC <= kAiCarInfoTable &&
              kAiCarInfoTable + kAiCarInfoSlots * 4 <= kContestOrder && kContestOrder + kContestSlots * 4 <= kContestRankA &&
              kContestRankA + kContestSlots * 4 <= kContestRankB && kContestRankB + kContestSlots * 4 <= kContestObjs &&
              kContestObjs + (kMaxCars + 1) * 4 <= kRaceRecords &&
              kRaceRecords + kRaceRecordCount + 4 <= kCarObjList &&
              kCarObjList + kMaxCars * 4 <= kRaceStandings &&
              kRaceStandings + kMaxCars * 4 <= kRacePairs && kRacePairs + kMaxCars * 8 <= kAiDriverState &&
              kAiDriverState + kMaxCars * 4 <= kDriverObjs && kDriverObjs + kMaxCars * 4 <= kWheelTable &&
              kWheelTable + kWheelEntries * 4 <= kWeaponObjs && kWeaponObjs + kWeaponObjSlots * 4 <= kStreamReqs && kStreamReqStride < 0x8000 &&
              kGuestEnd <= 0x000FE000 &&
              kMaxCars % 2 == 0);
static_assert(kParticipantWords % 10 == 0 && kParticipantWords >= kMaxCars && kParticipantTable + kParticipantWords * 4 <= kGuestEnd);
} // namespace battle_layout
