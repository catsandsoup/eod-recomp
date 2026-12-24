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
constexpr uint32_t kChassisCapacity = 2 * kSetupCapacity + 16;  // every grid car plus the special requests (cops, targets), which split-screen makes for the whole grid too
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
// 128 modes: 130 words, the race state loops (0x1B88E0, 0x1B9650, 0x1BAD10, 0x1BB538) step five / ten at a time.
constexpr uint32_t kDriverWords = 130;
// AI chase target per driver (native 0x003CD968, int[20]; 0x16C0B0 writes, 0x16CB10 walks the chain).
constexpr uint32_t kAiChaseTable = 0x0009F610;
// MotiveTG (pool "MotiveTG::pool" 0x3CD950, native element 0xC4) keeps {int best; float score[20]} at +0x18,
// reached through the chase subobject's pointer at +0xAC (= sub +0x6C, +0x40). The ctor 0x1699B0 rolls one score
// per car and 0x16BCD0 / 0x16CB10 add to / read score[car]; past 20 cars they ran over the subobject at +0x6C,
// the slot at +0xB0 and the next pool element. The block moves to the grown element's tail (tools/recomp.py).
constexpr uint32_t kMotiveTGNative = 0xC4;
constexpr uint32_t kMotiveScores = kMotiveTGNative;  // {best, score[kMaxCars]}
constexpr uint32_t kMotiveTGSize = (kMotiveScores + 4 + kMaxCars * 4 + 15) & ~15u;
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
// 128 hud: world tick 0x1B5840 per-driver "on the lead lap" flag int[20] (native 0x00484F58; written 0x1B5B80 and src/decomp_physics_collision.cpp
// for every driver each tick, read 0x1B5A4C). Driver 87 wrote over the race master pointer 0x4850B4.
constexpr uint32_t kLeadLapFlags = 0x000A7C00;  // int[kMaxCars], ends before kAiDriverState
// Awards eve_info event records hold 20 entries / finish slots (0x200B10, 0x200C68, 0x201BB8): capped there.
constexpr uint32_t kAwardsEntries = 20;
// WrangleMaster (0x1597E8, native 0x60 bytes): per-participant chase target int[4] at +0x40 (reset 0x15A678 fills
// count entries, update 0x15A08C writes [count-1], HUD arrow 0x15B1D4 reads [participant]). Past 4 cars it overwrote
// the AI flag, time limit (0.0 -> the event ended at the green light) and ringout, then the next heap block (MemFree
// bad cookie). The array moves to the tail of the grown master (tools/recomp.py IMM_REMAP_EXTRA).
constexpr uint32_t kWrangleTargets = 0x60;
constexpr uint32_t kWrangleMasterSize = kWrangleTargets + kMaxCars * 4;
// EveTracker results tables (src/eve_tracker.cpp) in free kernel RAM below kGuestBase. Native the tracker held 20
// finishers per event record (+0x18A0 + event * 0xF8) and 30 rows per Eve standings (+0x14 + eve * 0xBC); every car
// is recorded here instead. Header word 0 = owning tracker. Events {valid, type, count, kMaxCars x {i16 driver key,
// i16 score, i16 place, i16 finished}}; standings {count, 0, kMaxCars x {i16 driver key, i16 place, i16 value, i16 points}}.
constexpr uint32_t kEveStore = 0x00083000;
constexpr uint32_t kEveEventsMax = 16;     // tracker +0x1818 event records (+0x18A0 .. +0x2820)
constexpr uint32_t kEveStandingsMax = 32;  // tracker done flags +0xCC + eve * 0xBC (init 0x1218C0 clears 32)
constexpr uint32_t kEveEntryBytes = 8;
constexpr uint32_t kEveEventStride = 12 + kMaxCars * kEveEntryBytes;
constexpr uint32_t kEveRowBytes = 8;
constexpr uint32_t kEveStandingStride = 8 + kMaxCars * kEveRowBytes;
constexpr uint32_t kEveEvents = kEveStore + 0x10;
constexpr uint32_t kEveStandings = kEveEvents + kEveEventsMax * kEveEventStride;
static_assert(kEveStandings + kEveStandingsMax * kEveStandingStride <= kGuestBase);
// Race results struct filled by the master's vtable+116 (via 0x1D9B60 / 0x1D9C78): native 0x100 bytes,
// header then 12-byte per-car records from +0x14 (20 cars). Grown to every car; callers' stack buffers
// (0x102808, 0x1039B0, 0x105270, 0x105510, 0x1141F8, 0x204620, RunRaceContest) grow by kResultsGrow.
constexpr uint32_t kResultsBytes = (0x18 + kMaxCars * 12 + 15) & ~15u;
constexpr uint32_t kResultsGrow = kResultsBytes - 0x100;
static_assert(kResultsBytes >= 0x100 && kResultsBytes < 0x8000, "results memset size is a 16-bit immediate");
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
// Weapon registry (native 0x003CE3F8, 16 x 0xC {owner, slot, iface}, count at +0xC0 = 0x003CE4B8). One row per
// armed car (ChickenWeaponInit 0x17EA10); rows and count both move, the count to just after kMaxCars rows.
constexpr uint32_t kWeaponRegistry = 0x000B4000;
constexpr uint32_t kWeaponRegistryCount = kWeaponRegistry + kMaxCars * 0xC;
// TrailerCar* table (native 0x003CF1A8, 20 ptrs; count stays native 0x003CF1F8).
constexpr uint32_t kTrailerCars = 0x000B4800;
// SPU command batch buffers (native 0x004B2780 200x0xC and 0x004B3100 200x8; count stays native 0x004B277C).
constexpr uint32_t kSpuCmdCap = 1024;
constexpr uint32_t kSpuCmdBatchA = 0x000B5000;
constexpr uint32_t kSpuCmdBatchB = 0x000B8000;
// Eve chassis handle scratch table (native 0x00439500, 30 words before old kDavmapGlobal 0x439578;
// at 128+ cars f_0011F9E8 overflowed into g_DriverCount 0x439700 and g_VehicleCount 0x439704).
constexpr uint32_t kEveChassisHandles = 0x000BA000;
// Texture remap table (native 0x004CA6E8, 256 x 0x2C {from[16], instance, to[24]}; count stays native 0x004CA6E0).
// 0x34CA70 appends without a bound (about 20 fixed + 3 per car: pit crew, helmet, livery), 0x34B448 looks up.
// Past 256 entries it ran over the renderer block 0x4CD2E8 and the texture alias count 0x4CD4A8 (83+ cars).
constexpr uint32_t kTexRemapStride = 0x2C;
constexpr uint32_t kTexRemapCap = 1024;
constexpr uint32_t kTexRemaps = 0x000BB000;
// Derby AI registry (native 0x00482698: 20 pointers, count at +0x50). Ctor 0x197890 appends one per derby AI
// driver without a bound; the 21st wrote over the count and 0x194E18 called through it.
constexpr uint32_t kDerbyAiList = 0x000C6000;   // {ptr[kMaxCars]; count}
// Driver lists for the non-racing car types (DriverMgr add 0x1B47E8, remove 0x1B4AE8 / 0x1B4BD0, update 0x1B5000,
// clears 0x1B4088 / 0x1B4630): pace car 0x54 (native 0x4850B8, 8 ptrs, count +0x20), wrecker 0x55 (0x4850E0, 2,
// count +8), trailer 0x56 (0x485148, 8, count +0x20). 0x1B47E8 appends without a bound: the 9th trailer wrote
// over the list's count and later ones over DriverMgr fields up to the driver count 0x48522C (58 trailers).
// Each moves to {ptr[kMaxCars]; count}.
constexpr uint32_t kCtrlListSize = kMaxCars * 4 + 4;
constexpr uint32_t kPaceCarList = 0x000C6400;
constexpr uint32_t kWreckerList = kPaceCarList + ((kCtrlListSize + 15) & ~15u);
constexpr uint32_t kTrailerDriverList = kWreckerList + ((kCtrlListSize + 15) & ~15u);
// Incident monitor (0x2563C0, cleared by 0x257310): one "already reported" byte per car at 0x3D7250 (native 20, inside
// the 0x30-byte block at 0x3D7238, its count +0x2C). Past 20 cars the flags ran over the block's count, the director
// state at 0x3D7270 / 0x3D7288 / 0x3D72A8 and the announcer object pointer 0x3D72C0 (MemFree bad cookie at the race end).
constexpr uint32_t kIncidentFlags = 0x000C6C00;  // uint8_t[kMaxCars]
// Announcer race order (filled by 0x2568C0, cleared by 0x257050 / 0x257310), one byte per car, native 24 each:
// car by place 0x4A0CF8, place by car now 0x4A0D10 and one update ago 0x4A0D28 (swapped through the pointers
// 0x3D22C4 / 0x3D22C8), best place by car 0x4A0D40. Past 24 cars each ran into the next and into the "said" flags at
// 0x4A0D58. The clear loop writes 5 cars a turn, so 130 bytes.
constexpr uint32_t kAnnouncerStride = 0x90;
constexpr uint32_t kAnnouncerOrder = 0x000C6C80;
constexpr uint32_t kAnnouncerPlaceA = kAnnouncerOrder + kAnnouncerStride;
constexpr uint32_t kAnnouncerPlaceB = kAnnouncerPlaceA + kAnnouncerStride;
constexpr uint32_t kAnnouncerBest = kAnnouncerPlaceB + kAnnouncerStride;
// Event list of the selected added track (src/mod_tracks.cpp): its mod_track.val, relocated in place.
constexpr uint32_t kModTrackEves = 0x000C7000;
constexpr uint32_t kModTrackEvesSize = 0x2000;
// Lap records of the selected added track (0x31C bytes {size, version 9, times}); not part of the save.
constexpr uint32_t kModTrackRecords = kModTrackEves + kModTrackEvesSize;
constexpr uint32_t kModTrackRecordsSize = 0x31C;
// List entry of the selected cut event, or the changed driver speed of a dare (src/special_events.cpp).
constexpr uint32_t kSpecialEvent = 0x000C9320;
constexpr uint32_t kSpecialEventSize = 0xCE0;
// Vehicle, driver and stats tables with the cars added by mods behind the disc's (src/mod_cars.cpp). The game reaches
// the first two only through their pointers (0x3CBEE4, 0x3CBEE0).
constexpr uint32_t kModCarVehicles = 0x000CA000;
constexpr uint32_t kModCarVehicleCapacity = 512;
constexpr uint32_t kModCarDrivers = kModCarVehicles + kModCarVehicleCapacity * 0x54;
constexpr uint32_t kModCarDriverCapacity = 384;
constexpr uint32_t kModCarStats = kModCarDrivers + kModCarDriverCapacity * 0x54;
constexpr uint32_t kModCarStatsStride = 32;
constexpr uint32_t kModCarStatsCapacity = 64;
constexpr uint32_t kModCarText = kModCarStats + kModCarStatsCapacity * kModCarStatsStride;  // one 32-byte name argument
// PhysMessage (heap block, pointer 0x447440, alloc 0x176CF4): a 0x3974-byte frame header then the per-object
// messages (0x177418 / 0x1795F4 / 0x20EFA4 address them at +0x3974). The header holds one 0xA8 record per driver
// at +0x3B0 (20, up to the fields at +0x10D0): 0x1B69D8 copies every driver's +0x40..+0xE0 there, 0x1535D8
// (P2PMaster) and 0x20EFF8 (render, into CarMgr::info) read them. Past 20 drivers the copy ran over the header
// and the first car messages (visual car +0x3C -> node 0x3431 -> 0x32BC50 called through a float). The records
// move to a grown header tail; the object messages follow it.
constexpr uint32_t kPhysMsgNative = 0x3974;
constexpr uint32_t kPhysMsgDrivers = (kPhysMsgNative + 15) & ~15u;
constexpr uint32_t kPhysMsgHeader = kPhysMsgDrivers + kMaxCars * 0xA8;
// 128 modes: P2PMaster (Point-To-Point Race, ctor 0x1523B0, native 0x6F18): 49 checkpoints of 0x220 at +0x28,
// one 0x30 car record per driver at +0x6AE8 (20), the standings order int[20] at +0x6EA8 and the tail
// +0x6EF8..+0x6F18 (car count, cars with flag +4, state, lap/flag handles, times). The ranks and the tail move
// past kMaxCars records (tools/recomp.py); the global copy at 0x446F18 is a different object.
constexpr uint32_t kP2PRecords = 0x6AE8;
constexpr uint32_t kP2PRanks = kP2PRecords + kMaxCars * 0x30;
constexpr uint32_t kP2PTail = kP2PRanks + kMaxCars * 4;
constexpr uint32_t kP2PSize = kP2PTail + 0x20;
// Model instance table (pointer 0x4C96C0, 0x14-byte records {in use, refcount, proto, inst, tex handles}; allocated
// by 0x34D1F8). Native 4096 records ("Can't build model! (Increase MAX_MODELS)" at 0x34BD60): Gilroy at 128 cars
// needs more. Scanned to the cap by ModelLoad 0x34BB10 (x2 unrolled lookup + free-slot search), relink 0x34B818 and
// teardown 0x34D088 (x8 unrolled); everything else indexes by handle * 0x14. Stays below 0x8000 (signed slti imm).
constexpr uint32_t kModelSlots = 16384;
// CarChunkSys car_tex slot count (0x306470 frees ten at a time, so a multiple of 10 >= kMaxCars).
constexpr uint32_t kCarChunkSlots = (kMaxCars + 9) / 10 * 10;
// Per-car record slots of KillDerbyMaster and DemoDerbyMaster. Their slot initialisers (0x140718 unrolled x5,
// 0x140D38 / 0x141310 / 0x141430 unrolled x10) step whole groups, so the arrays hold kMaxCars rounded up to 10.
constexpr uint32_t kRaceMasterSlots = (kMaxCars + 9) / 10 * 10;
// KillDerbyMaster (native 0x5C4: 20 x 0x48 at +8, tail +0x5A8..+0x5C4).
constexpr uint32_t kKillDerbyNative = 20;
constexpr uint32_t kKillDerbyTail = 0x8 + kRaceMasterSlots * 0x48;
constexpr uint32_t kKillDerbySize = kKillDerbyTail + 0x1C;
// FootballMaster (Red Rover, ctor 0x13F3F0, native 0x94): "in the end zone" flags int[20] at +0x40 (cleared 0x143958,
// set 0x143BA8 per participant, read 0x143D60 by car +0x1DC index), then a word at +0x90. Past 20 cars 0x143BA8 ran
// over the block footer and the next heap block (MemFree bad cookie after a 64/128-car Red Rover). The flags move to
// the tail of the grown object, one word per car.
constexpr uint32_t kFootballFlags = 0x94;
constexpr uint32_t kFootballMasterSize = kFootballFlags + kMaxCars * 4;
// TrailerMaster (native 0x250: 20 x 0x1C at +0xC, tail +0x23C..+0x250).
constexpr uint32_t kTrailerMasterTail = 0xC + kMaxCars * 0x1C;
constexpr uint32_t kTrailerMasterSize = kTrailerMasterTail + 0x14;
static_assert(kGuestEnd <= kGhostSlots && kGhostSlots + kMaxCars * 4 <= kInterludeCars &&
              kInterludeCars + kMaxCars * 0x14 <= kWeaponRegistry &&
              kWeaponRegistryCount + 4 <= kTrailerCars &&
              kTrailerCars + kMaxCars * 4 <= kSpuCmdBatchA &&
              kSpuCmdBatchA + kSpuCmdCap * 0xC <= kSpuCmdBatchB &&
              kSpuCmdBatchB + kSpuCmdCap * 8 <= kEveChassisHandles &&
              kEveChassisHandles + kChassisCapacity * 4 <= kTexRemaps &&
              kTexRemapCap >= 32 + 4 * kMaxCars && kTexRemaps + kTexRemapCap * kTexRemapStride <= kDerbyAiList &&
              kDerbyAiList + kMaxCars * 4 + 4 <= kPaceCarList && kTrailerDriverList + kCtrlListSize <= kIncidentFlags &&
              kIncidentFlags + kMaxCars <= kAnnouncerOrder && kMaxCars + 4 <= kAnnouncerStride &&
              kAnnouncerBest + kAnnouncerStride <= kModTrackEves && kModTrackRecords + kModTrackRecordsSize <= kSpecialEvent && kSpecialEvent + kSpecialEventSize <= kModCarVehicles && kModCarText + 32 <= 0x000FE000 &&
              kKillDerbySize < 0x8000 && kTrailerMasterSize < 0x8000 && kFootballMasterSize < 0x8000 &&
              kModelSlots % 8 == 0 && kModelSlots < 0x8000);

// CarMgr::info (heap block, pointer at 0x00495D80; init 0x2134A0 in src/car_slots.cpp): native 0x1818 bytes =
// 20 car records of 0x12C, two counters at +0x1770/+0x1774, index tables A[20] at +0x1778 and B[20] at
// +0x17C8. Grown: kMaxCars records, then the counters and two kMaxCars-word tables.
constexpr uint32_t kCarMgrStride = 0x12C;
constexpr uint32_t kCarMgrCounters = kMaxCars * kCarMgrStride;   // native 0x1770
constexpr uint32_t kCarMgrTableA = kCarMgrCounters + 8;          // native 0x1778
constexpr uint32_t kCarMgrTableB = kCarMgrTableA + kMaxCars * 4; // native 0x17C8
constexpr uint32_t kCarMgrSize = kCarMgrTableB + kMaxCars * 4;   // native 0x1818
static_assert(kSetupGlobal + kSetupEnd + kSetupGrowth <= kParticipantTable);
static_assert(kParticipantTable + kParticipantWords * 4 <= kDriverTable && kDriverTable + kDriverWords * 4 <= kAiChaseTable &&
              kAiChaseTable + kMaxCars * 4 <= kDavmapGlobal && kMotiveTGSize < 0x8000 &&
              kDavmapGlobal + kDavmapSize <= kAiSkillTable && kAiSkillTable + (kMaxCars + 1) * 0xC <= kAiCarInfoTable &&
              kAiCarInfoTable + kAiCarInfoSlots * 4 <= kContestOrder && kContestOrder + kContestSlots * 4 <= kContestRankA &&
              kContestRankA + kContestSlots * 4 <= kContestRankB && kContestRankB + kContestSlots * 4 <= kContestObjs &&
              kContestObjs + (kMaxCars + 1) * 4 <= kRaceRecords &&
              kRaceRecords + kRaceRecordCount + 4 <= kCarObjList &&
              kCarObjList + kMaxCars * 4 <= kRaceStandings &&
              kRaceStandings + kMaxCars * 4 <= kRacePairs && kRacePairs + kMaxCars * 8 <= kLeadLapFlags &&
              kLeadLapFlags + kMaxCars * 4 <= kAiDriverState &&
              kAiDriverState + kMaxCars * 4 <= kDriverObjs && kDriverObjs + kMaxCars * 4 <= kWheelTable &&
              kWheelTable + kWheelEntries * 4 <= kWeaponObjs && kWeaponObjs + kWeaponObjSlots * 4 <= kStreamReqs && kStreamReqStride < 0x8000 &&
              kGuestEnd <= 0x000FE000 &&
              kMaxCars % 2 == 0);
static_assert(kParticipantWords % 10 == 0 && kParticipantWords >= kMaxCars && kParticipantTable + kParticipantWords * 4 <= kGuestEnd);
} // namespace battle_layout
