# Live Offline Career Call-Graph Trace (`AC-72`)
- **Date:** 2027-01-02 | **Branch:** `v1.4` | **Platform:** Apple Silicon macOS (Plume Vulkan / MoltenVK)
- **Live Evidence:** `.eod_1_4_harness/logs/AC-72.log` (2,301 lines: verbatim `[CAREER_TRACE]` + MCP JSON-RPC transcript)
- **Screenshots:** `.eod_1_4_harness/logs/ac72_legs/` (`leg1_spawn.png` .. `leg7_out_of_town.png`)
- **Instrumentation:** `src/career_trace.h` (opt-in via `EOD_CAREER_TRACE_LOG`, 0 overhead when unset, `#ifndef DECOMP_PARITY_TEST` in `src/decomp/*.cpp`, `DecompParity-1..4` 4/4 PASS).
- **Test Profile:** Isolated `player_data: false` fresh offline slot with `[Cheats]` (`UnlockAll`, `CareerCheats`, `CareerMoney`, `CareerRank`, `OpenCareer`, `AllCars`, `FreeSwap`) explicitly set to `0` to capture authentic retail progression, plus an initial default-INI probe documenting the `[Cheats]` default-ON gotcha.

---

## Key EE Career State Pointers (Verified Live)
- `0x003D9384` (`career_info::info()`): `CareerSaveInfo` (`0xE7C` bytes, live ptr `0x01229D00`); `+0x00` `is_valid`.
- `0x003D9398` (`garage::garage()`): `CDBupgr Info` (`0xC68` bytes, live ptr `0x0126BCC0`); `+0x04` `money`, `+0x08` `money_earned`, `+0x0C` `car_count`, `+0x10` `part_count`, `+0x14` `has_first_car`, `+0x68 + slot*0x300` owned car record (`+0x00` `car_id`, `+0x54` `kDamage`).
- `0x004AAFD4` (`garage::driven_slot()`): active garage slot (`0..3`, not saved).
- `0x003D9394` (`career_results::results()`): `CDBResSaveInfo` (`0x194` bytes, live ptr `0x0126C980`); `+0x00` `rank` (0-based: `99` = 100th, `0` = 1st/Champion), `+0x174` `homes_beaten` bitmask, `+0x178/+0x17C/+0x180` reputation terms, `+0x184` `texts_shown` bitmask.
- `0x003CDA00` (`kArea`): Home Base area ID (`0=home`, `1=malt`, `2=Choose Eve/hiway`, `3=dealer/junkyard`, `4=Garage/paintshop`, `5=gate1`, `6=gate2`, `7=Troy's Place/petes`, `9=driving/roam`).
- `0x0041EFF8`: Rank unlock gate threshold table (`int32_t[]` live-peeked: `[79, 49, 0]`).

---

## Leg-by-Leg Live Call Graph & State Deltas

### Leg 1 — New Career → Spawn (`leg1_spawn.png`)
- **UI Flow:** Unified `home_hub` (`home_card:0` "Start Career") → `unified_menu` (`Home base`) → `loading` → `career_homebase` (`HOMEBASE.TRK`) → `HomeBaseScreen` (`tumain.lyt`: `"Goal: Achieve rank 80"`, `"Money: $75"`, `"Rank: 100th"`, `"Car: Top"`, `"Drive Around"`) → Free Roam driving out driveway (`22 MPH`, `2ND GEAR`).
- **Observed Call Chain (`AC-72.log`):**
  1. `CareerInfoNew` (`0x002E00C8`, `src/decomp/career_data.cpp:38`) — allocates `CareerSaveInfo` at `0x01229D00`, `valid=0`.
  2. `CareerStart` (`0x002DDFB8`, `src/decomp/career_run.cpp:195`) → `CareerStartNew` (`0x002E0578`, `src/decomp/career_data.cpp:278`) — initializes `valid=1 cash=75 earned=0 rank=99 garage=1 parts=0 slot=0 car_id=65` (Top/Hornet).
  3. `CareerSaveStore` (`0x002E0138`, `src/decomp/career_data.cpp:58`) — initial snapshot.
  4. `CareerGarageCar` (`0x002E4280`, `src/decomp/career_data.cpp:2879`) — `query_slot=0 vehicle_id=865` (`800 + car_id`).
  5. `CareerGetPlayerRank` (`0x002E0F10`, `src/decomp/career_data.cpp:762`) — returns `99`.
  6. `HomeMaster` (`0x0016EF58`, `src/decomp/home_town.cpp:24`) — constructs Home Base zones (`home`, `junkyard`, `paintshop`, `gate1`, `gate2`, `petes`, `hiway`/`malt_road`/`train_road`).
  7. `HomeDriver::Update:area_change` (`0x0016FE48`, `src/career_warp.cpp:42`) — `prev_area=4294967295 → new_area=0` (`zone=0 driving=0`).
  8. **Autosave #1 (+14754ms):** `career_saves::autosave_tick` (`src/career_saves.cpp:276`, `owned_hash=0xC994075FD8BD901E`) → `CareerSaveStore` (`0x002E0138`) → `CareerSaveLoaded` (`0x002E02F0`, `status=3`, `status=4`) → `career_save_now` (`src/hle_career.cpp:904`).
  9. `TownDo` (`0x0036A368`, `src/decomp/town.cpp:598`, `mode=0`) → `HomeBaseScreen` (`0x0036A550`, `src/decomp/town.cpp:712`, `arg0=1`) → `InfoTextShowOnce` (`0x00383A98`, `src/decomp/tutorial.cpp:344`, `infotext_id=0` — Grandma/intro alert; `texts: 0x0 → 0x1`).
  10. `career_warp:teleport` (`0x0016F488`, `src/career_warp.cpp:74`) → `TownDo(mode=2)` → `HomeBaseScreen(arg0=0)` → select `"Drive Around"` (`A`) → `HomeDriver::Update:area_change` (`area: 0 → 9`, `driving=1`).
- **State Delta:** `valid: 0→1`, `cash: -1→75`, `rank: -1→99`, `garage: -1→1`, `car_id: -1→65`, `texts: 0x0→0x1`, `area: 0→9`.

### Leg 2 — Drive → Sweeney's Garage + Tutorials (`leg2_sweeneys_tutorial.png`)
- **UI Flow:** Free Roam (`area=9`) → `escape` (`quick_rail`) → `"Dealer"` → Sweeney's Scrapyard (`area=3`) → Tutorial dialog (`infotext.lyt`: `"At the salvage yard you can buy or sell cars from Sweeny's latest stock..."`).
- **Observed Call Chain (`AC-72.log`):**
  1. `career_warp:teleport` (`0x0016F488`, `target_place=dealer (Sweeny's Scrapyard)`, `target_area=3`, `from_area=9`).
  2. `HomeDriver::Update:area_change` (`0x0016FE48`, `prev_area=9 → new_area=3`, `zone=3`, `driving=0`).
  3. `InfoTextShowOnce` (`0x00383A98`, `infotext_id=2` — Salvage yard intro tutorial; `texts: 0x1 → 0x5`).
  4. Dismiss (`A`) → `InfoTextShowOnce` (`0x00383A98`, `infotext_id=3` — Buy/Sell/Trade-in tutorial; `texts: 0x5 → 0xD`).
- **State Delta:** `area: 9→3`, `texts: 0x1→0x5→0xD`.

### Leg 3 — Sweeney's Buy / Sell / Trade-In + Saves (`leg3_buy_sell_tradein.png`)
- **UI Flow:** `buy_car.lyt` (`Moth $85`, `Money: $75`) → select `Moth` → `buytrade.lyt` (`Pay Cash` / `Trade in the Top` — `Used Value $54`, `Net Cost $31`) → select `Trade in the Top` → confirm → return to Free Roam (`area=9`).
- **Observed Call Chain (`AC-72.log`):**
  1. `CareerSellCar` (`0x002E4298`, `src/decomp/career_data.cpp:2898`, `sell_slot=65` — arg0 is `vehicle_id`, not slot index!).
  2. `CareerAddMoney` (`0x002E1D60`, `src/decomp/career_data.cpp:1462`, `amount=54`, `cash: 75→129`, `earned: 0→54`, `garage: 1→0`).
  3. `CareerBuyCar` (`0x002E4370`, `src/decomp/career_data.cpp:2916`, `buy_vehicle_id=23` = Moth, `garage: 0→1`, `car_id: 65→23`).
  4. `CareerSpendMoney` (`0x002E1D48`, `src/decomp/career_data.cpp:1451`, `amount=85`, `cash: 129→44`).
  5. `CareerGarageCar` (`0x002E4280`, `query_slot=0 vehicle_id=823`).
  6. `HomeDriver::Update:area_change` (`0x0016FE48`, `prev_area=3 → new_area=9`, `driving=1`).
  7. **Autosave #2 (+129753ms, 91 frames after roam):** `career_saves::autosave_tick` (`owned_hash=0x3ADD78F64DA08CB9`) → `CareerSaveStore` (`0x002E0138`) → `CareerSaveLoaded` (`0x002E02F0`, `status=3, 4`) → `career_save_now`.
- **State Delta:** `cash: 75→129→44` (net `-31`), `earned: 0→54`, `garage: 1→0→1`, `car_id: 65→23` (`Top → Moth`).

### Leg 4 — Paint Shop / Upgrades + Save Triggers (`leg4_paint_upgrades.png`, `leg4_upgrader_check.png`)
- **UI Flow (Paint):** `quick_rail` → `"paint"` → native `paint_studio` (`Base paint` → `ps_swatch_9` "Crimson" → `ps_save` → `ps_save_as_confirm` → `ps_exit`).
- **UI Flow (Upgrades):** Exiting Paint Studio automatically warped to `Garage (Upgrades and Paint)` (`area=4`). At `rank=99`, `UpgraderEnter` showed `"Closed"` (`leg4_upgrader_check.png`). After raising rank to `45` (Leg 5) and entering `Garage`, `upgradecar.lyt` opened and purchased `Turbo Engine Mod` (`$26`) + `Sport Suspension` (`$26`) + 3rd upgrade (`$26`).
- **Observed Call Chain (`AC-72.log`):**
  1. Paint save (`ps_save_as_confirm`): `CareerSaveStore` (`0x002E0138`) → `CareerSaveLoaded` (`0x002E02F0`, `status=3, 4`) → `career_save_now` (`src/hle_career.cpp:904`).
  2. Paint exit (`ps_exit`): `PaintStudio::close(ExitPaintShop)` (`src/paint_studio.cpp:1477`, `save_changes=0 vehicle_id=23 garage_slot=0 car_stem=moth`).
  3. Auto-warp to Garage: `career_warp:teleport` (`0x0016F488`, `target_area=4`) → `HomeDriver::Update:area_change` (`9→4`) → `UpgraderEnter` (`0x0037ECB8`, `src/decomp/upgrades.cpp:31`) → `InfoTextShowOnce` (`0x00383A98`, `infotext_id=4`, `texts: 0xD→0x1D`).
  4. Upgrades purchase (once unlocked): `CareerSpendMoney` (`0x002E1D48`, `amount=26` × 3, `cash: 500→474→448→422`, `parts: 0→1→2→3`) → `career_saves::autosave_tick` → `CareerSaveStore` (`0x002E0138`) → `CareerSaveLoaded(3, 4)` → `career_save_now`.
- **State Delta:** Paint livery saved & bound to `vehicle_id=23 slot=0` (`moth`); `parts: 0→3`, `cash: 500→422`.

### Leg 5 — Reputation & Rank Up/Down Unlock Gates (`leg5_rep_unlocks.png`)
- **Two Separate Unlock Gate Mechanisms Discovered Live:**
  1. **Rank Gate (`f_002E27F8`, `src/decomp/career_data.cpp:2049`):** Compares `CareerGetPlayerRank()` (`0x002E0F10`, 0-based) against `int32_t table[gate_id]` at `0x0041EFF8`:
     - `gate[0] = 79` (displayed Rank **80th**): Unlocks **Upgrades (`UpgraderEnter`)** and **Malt Shop road**.
     - `gate[1] = 49` (displayed Rank **50th**): Unlocks **Highway (`hiway`)** & Tier 2 dealer/events.
     - `gate[2] = 0` (displayed Rank **1st / Champion**): Unlocks **Champion** rewards (`c_career_win.val`).
     - **Observed Live:** At `rank=99`, `UpgraderEnter` (`0x0037ECB8`) displayed `"Closed"` (`leg4_upgrader_check.png`). Moving `rank` UP `99→45` (`CareerGetPlayerRank` returned `45`) immediately unlocked `upgradecar.lyt` (`leg5_rep_unlocks.png`). Moving `rank` DOWN `45→99` while already inside `UpgraderEnter` did NOT eject the player (gate is checked only on entry!).
  2. **Reputation Gate (`f_002E6210`, `src/decomp/effects_career.cpp:82` → `f_002E0B50`, `src/decomp/career_data.cpp:540`):**
     - **Troy's Place (`TUHomeChallengeDoMenu`, `0x00384A70`, `src/decomp/home_challenges.cpp:199`)** does NOT use `rank`; it computes Reputation `f_002E0B50 = i32(res+0x17C)*f_002E27F0() + i32(res+0x178)*f_002E27E8() + i16(res+0x180)` and checks `rep >= home_challenges[i].rep_required`.
     - **Observed Live:** Even at `rank=1` (2nd place) with `rep=0`, Troy's Place showed `"Closed: Troy only arranges races for drivers he knows..."`. Setting `res+0x180 = 50` immediately unlocked Troy's Place with 4 challengers (`Josh Black`, `William Anderson`, `Bubba Murray`, `Matthew Kato`).

### Leg 6 — Troy's Place Race + Finish (`leg6_troys_race.png`)
- **UI Flow:** Reloaded autosave (`keep_data: true`, `ai_drives: true`; verified `car_id=23, cash=422, parts=3` survived relaunch) → `quick_rail` → `"Troy's Place"` (`area=7`) → select `Josh Black` (`Bet: $125`, `No-Rules Race`) → AI drives Crimson Moth (`POS 3/4 → 1/4`, `LAP 1/1`, `55 MPH`, `120 FPS`) to finish → returns to Home Base at Troy's Place → payout & autosave.
- **Observed Call Chain (`AC-72.log`):**
  1. `career_warp:teleport` (`0x0016F488`, `target_area=7`) → `HomeDriver::Update:area_change` (`9→7`).
  2. `CareerChallengeStart` (`0x002E5C48`, `src/decomp/career_eves.cpp:1022`, `rival="Josh Black" arg2=0`).
  3. `HomeDriver::Update:area_change` (`7→9`, `driving=1`) → `CareerDoEve` (`0x002DDC08`, `src/decomp/career_run.cpp:42`, `eve_arg=26`).
  4. Race runs live (`screen="race_live"`, `mode_id=8464`, `map="HOMEBASE"`) to completion (~81s).
  5. Post-race return: `CareerAddMoney(0)` × 2 → `HomeMaster` (`0x0016EF58`) re-constructed → `HomeDriver::Update:area_change` (`9→7`, `zone=7`).
  6. `CareerChallengeResults` (`0x002E55B0`, `src/decomp/career_eves.cpp:736`) → `CareerAddMoney` (`0x002E1D60`, **`amount=125`**, `cash: 422→547`, `earned: 54→179`, **`homes: 0x0→0x1`**).
  7. **Autosave (+213063ms):** `career_saves::autosave_tick` (`owned_hash=0xE57599B13C120AF3`) → `CareerSaveStore` (`0x002E0138`) → `CareerSaveLoaded(3, 4)` → `career_save_now`.
- **State Delta:** `cash: 422→547` (`+$125`), `earned: 54→179`, `homes_beaten: 0x0→0x1`.

### Leg 7 — Out of Town Gate / Eve Access per Rep Tier (`leg7_out_of_town.png`)
- **UI Flow:** Exit Troy's Place (`area=7→9`) → `quick_rail` → `"Choose an Eve"` (`area=2`, `The Highway`) → `Choose Eve` menu (`Current Rank: 2`, `Ranks Allowed: Worst: 2, Best: 1`, `Destruction Championship`, `Max Prize: $9,720`) → select `Destruction Championship` → `CareerDoEve` → `GarageAskRepair` → clean stop.
- **Observed Call Chain (`AC-72.log`):**
  1. `career_warp:teleport` (`0x0016F488`, `target_place=Choose Eve`, `target_area=2`, `from_area=9`) → `HomeDriver::Update:area_change` (`9→2`, `driving=0`).
  2. Select `Destruction Championship` → `HomeDriver::Update:area_change` (`2→9`, `zone=2`, `pending=2`, `driving=1`).
  3. `CareerDoEve` (`0x002DDC08`, `eve_arg=1`) → `screen="race_live"` (`mode_id=8462`).
  4. `GarageAskRepair` (`0x003761E8`, `src/decomp/career_pages.cpp:1319`, `self=0x00000000`) fires inside Eve flow before heat grid.
- **State Delta:** `area: 9→2→9`, entered `CareerDoEve(eve_arg=1)` cleanly and exited cleanly (`game_stop`).

---

## Surprises & Gotchas for Online Co-op Career (`1.4.3a / 1.4.3b / 1.4.3c`)

1. **`[Cheats]` Default-ON Overrides Retail Career State Every VBlank (`src/hle_career.cpp:1-4`, `runtime/core/config.cpp:582-590`):**
   - By default (`CareerMoney=1`, `CareerRank=1`, `OpenCareer=1`, `AllCars=1`, `FreeSwap=1`), `career_vblank()` silently overwrites a brand-new Career from `$75 / rank 99` to `$10,000 / rank 1` on the very first Home Base frame!
   - **Action for `1.4.3b`:** Online Co-op Career MUST bypass/suppress all `[Cheats]` Career overrides so progression, economy, and unlock gates are authoritative and cheat-free.
2. **Rank (`career_results+0x0`) and Reputation (`f_002E0B50`) Are Separate Unlock Systems:**
   - `f_002E27F8` (`0x41EFF8` table `[79, 49, 0]`) checks `rank` (Upgrades, Highway, Champion), while Troy's Place (`TUHomeChallengeDoMenu` → `f_002E6210`) checks Reputation (`f_002E0B50` using `res+0x178/+0x17C/+0x180`).
   - **Action for `1.4.3b/c`:** `NativeCareerProfile` and `CoopCampaignState` must sync/persist BOTH `rank` AND `rep_points` (and `homes_beaten`), or Troy's Place will stay locked even at high rank.
3. **`Choose Eve` Uses a Rank WINDOW (`min_rank <= rank <= max_rank`), Not Monotonic Unlock:**
   - At `Rank 2`, `Choose Eve` hid all lower-tier Eves and showed ONLY `Destruction Championship` (`Ranks Allowed: Worst 2, Best 1`).
   - **Action for `1.4.3c`:** In Co-op Career, the host's `host_unlock_rank` must govern Eve eligibility (or widen `max_rank` for co-op replay) so mixed-rank friends are never locked out of joining the host's proposed Eve.
4. **`CareerGarageCar` (`0x002E4280`) Stores `800 + vehicle_id` (`865` for Top `65`, `823` for Moth `23`):**
   - Also `CareerSellCar(0x002E4298)` takes `vehicle_id` (`65`), NOT a `0..3` slot index!
   - **Action for `1.4.3a/b`:** Native garage serialization (`NativeOwnedCar.vehicle_id`) must normalize/strip the `+800` Career prefix cleanly and never confuse `vehicle_id` with slot index.
5. **Exiting Paint Studio Auto-Warps to `area=4` (`UpgraderEnter`):**
   - Closing `paint_studio` triggered `career_warp:teleport(target_area=4)` and immediately entered `UpgraderEnter` (`0x0037ECB8`), which popped `Closed` when `rank=99`.
   - **Action for `1.4.3c`:** Online Career Paint Shop exit should broadcast `VehicleAppearancePacket` and return cleanly to Home Base roam (or respect `BUSY_IN_SHOP` until exit completes) without unexpectedly dropping the peer into a blocking modal `UpgraderEnter`.
6. **`autosave_tick` Fires 90 Frames After Roam Stabilization (`src/career_saves.cpp:276`) & Triggers `CareerSaveLoaded(3, 4)`:**
   - `native_save::save_from_ee()` invokes the `CareerSaveLoaded` (`0x002E02F0`) callback with `status=3` and `status=4` during saves (not only loads!).
   - **Action for `1.4.3b`:** Online Career saves must never hook `CareerSaveLoaded` blindly as a "load" event, and must isolate online save writes into `online_save_queue/` without touching offline `saves/profile.json`.
7. **`game_state.career.in_eve` Is `true` Even During Home Base Free Roam:**
   - In `HOMEBASE.TRK` (`mode_id=134218278`), `career.in_eve` reports `true` while roaming.
   - **Action for `1.4.3b/c`:** Never use the legacy `in_eve` flag to gate Home Base ghosting, voice proximity culling (80 m vs Global), or Eve Barrier state — use `CoopCampaignState.phase` + `world_epoch` exclusively.
8. **`UiRunLayout` (`0x00270C10`) Is `DECOMP_PORT_INSIDE`:**
   - Native wrapper `f_00270C10` in `src/decomp_hud_audio_cam.cpp` intercepts retail layouts before `port_00270C10` runs; intercepting layout transitions for Online Career UI must hook `f_00270C10` (or `TownDo` / `HomeBaseScreen`), not only `decomp_00270C10`.


---

## Addendum — Owner 16-Minute Real Multi-Heat Eve Live Trace (`AC-72_owner_run.log`)

Recorded live during a 16m12s cheat-free human Career playthrough (`57,387` frames, 0 crashes, clean exit 0; verbatim trace in `.eod_1_4_harness/logs/AC-72_owner_run.log`):

- **Trade-In & Purchase:** `CareerSellCar(65)` (`+$60`, `cash: 75 -> 135`) -> `CareerBuyCar(5)` (`-$120`, `cash: 135 -> 15`, `vehicle_id=805`) -> `autosave_tick` -> `CareerSaveStore`.
- **Full Multi-Heat Eve (`CareerDoEve(16)` `0x002DDC08`):**
  - Between heats 1, 2, 3: `GarageAskRepair(0x003761E8)` called with `self=1`, `self=2` (`CareerSpendMoney(15)` -> `cash=0`), `self=3` (`CareerSpendMoney(27)` -> **`cash=-27`**).
  - **Surprise #7 (Signed Negative Cash):** Mid-Eve repairs can push `cash` negative (`-27`) before Eve winnings pay out! Online Co-op `NativeCareerProfile.cash` and server save validation MUST preserve signed negative `int64_t` cash (never clamp or reject `< 0`).
  - **Eve Completion & Return Sequence:**
    1. `CareerAddMoney(0x002E1D60, +124)` (`cash: -27 -> 97`, `earned: 60 -> 184`)
    2. `CareerAddMoney(0x002E1D60, +32)` (`cash: 97 -> 129`, `earned: 184 -> 216`)
    3. `CareerSetRank(0x002E0F20, prev_rank=99 -> new_rank=94)` -> `CareerGetPlayerRank(0x002E0F10)`
    4. `HomeMaster(0x0016EF58)` -> `HomeDriver::Update:area_change(9 -> 0)` -> `TownDo(0x0036A368, mode=1)`
    5. `autosave_tick` -> `CareerSaveStore(0x002E0138)` -> `CareerSaveRun(0x00382380)` -> `HomeBaseScreen(0x0036A550)` -> `HomeBaseRepairScreen(0x0036BB20)`
    6. Clean Exit: `DialogYesNo(0x00271D50, "Exit Career?")` -> `CareerEnd(0x002DE108)` -> `CareerSaveStore(0x002E0138, a3=14)`.
