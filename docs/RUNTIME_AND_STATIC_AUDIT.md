# Runtime + static audit: guest function census (2026-12-12)

Agent doc. Evidence: live fullscreen runs (audio on, 1080p..5K render scale) of `build/eod.exe` with `EOD_FUNC_CENSUS`. Regenerate: `python tools/func_census.py run --out <dir>` then `python tools/func_census.py report <dir> --json <f>`. Archived docs cited as `docs-archive:docs/X.md` (`git show docs-archive:docs/X.md`).

## Hook
- `runtime/include/ee.h` `EE_FUNC_ENTRY` = trace part + `EE_FUNC_CENSUS_ENTRY`: `if (g_ee_census) g_ee_census[(a-0x100000)>>2]++`. Compiled when CMake `EOD_FUNC_CENSUS=ON` (default; OFF when `EOD_R7_RELEASE`), only into `eod_gen` + `runtime/core/func_census.cpp`.
- Env: `EOD_FUNC_CENSUS=<path>`, `EOD_FUNC_CENSUS_START_VB=<n>` (zero counts at vblank n), `EOD_FUNC_CENSUS_FRAMES=<n>` (dump n vblanks later, stop counting), `EOD_FUNC_CENSUS_LABEL`. Unset: pointer null, no allocation; `func_census_vblank()` (`runtime/kernel/kernel.cpp` vblank tick) is one null test. Dump also at `app_exit` (`runtime/main.cpp`) and `atexit`.
- Blind spots: `replace` entries in `config/hle.txt` have no generated body (never counted). A `wrap` is counted only when its wrapper calls `f_<addr>_orig`, so a counted wrap = the PS2 body ran. Host C++ (native feed, Plume, netplay) is invisible.
- Cost with env unset: Hampton night Battle, Postal, 8 AI, autodrive + chickens, 3840x2160, 2400 frames, live fullscreen, 3 runs each: process CPU (user+kernel) 46.5 s mean with the hook compiled in (45.7/47.6/46.2) vs 44.6 s with -DEOD_FUNC_CENSUS=OFF (45.3/44.5/44.0), about 4 %; wall time identical (vsync-paced, 41.1-41.5 s). CPU ran 31-104 % of base clock during these runs, so the delta is within throttling noise but not proven zero. R7 release builds compile it out.

## Slices (each: 900-vblank census window after load; AI autodrive, chickens/L2, Triangle view cycle + EOD_CAMERA_KEYS)

| slice | session | render | functions | wired hooks (wrap/replace) | dnw | unhooked | gs_vu1 | packet_path | ui | eve | cap |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| main_menu |  | 1920x1080 | 274 | 13/0 | 2 | 259 | 18 | 15 | 69 | 0 | 13 |
| career_eve |  | 2560x1440 | 1008 | 27/0 | 9 | 972 | 29 | 44 | 32 | 0 | 34 |
| arcade_race | Eve 4 'Dundas' contest 112 '#0' vehicle 790 humans 1 | 3840x2160 | 1331 | 30/0 | 9 | 1292 | 31 | 47 | 70 | 1 | 39 |
| arcade_battle | Eve 6 'Gilroy' contest 325 'Battle (8 AI)' vehicle 601 human | 5120x2880 | 1248 | 29/0 | 9 | 1210 | 32 | 51 | 46 | 0 | 36 |
| arcade_derby | Eve 5 'Eagan' contest 172 'Demolition Derby' vehicle 502 hum | 2560x1440 | 1231 | 30/0 | 9 | 1192 | 33 | 51 | 40 | 0 | 38 |
| online_lobby_host |  | 1920x1080 | 280 | 13/0 | 2 | 265 | 18 | 15 | 70 | 0 | 13 |
| online_race_host | No-Rules Race on Dundas, vehicle 503 (host, direct) | 2560x1440 | 1163 | 29/0 | 9 | 1125 | 30 | 43 | 46 | 1 | 35 |
| online_race_guest1 | No-Rules Race on Dundas, vehicle 508 (guest, direct) | 2560x1440 | 1191 | 29/0 | 9 | 1153 | 30 | 43 | 57 | 1 | 37 |
| online_battle_host | Battle (4 AI) on Anoka, vehicle 504 (host, direct) | 3840x2160 | 1106 | 28/0 | 9 | 1069 | 30 | 43 | 36 | 0 | 34 |
| online_battle_guest1 | Battle (4 AI) on Anoka, vehicle 136 (guest, direct) | 3840x2160 | 1173 | 29/0 | 9 | 1135 | 31 | 44 | 48 | 0 | 36 |
| world_editor | Eve 16 'Woodly' contest 319 'Battle (0 AI)' vehicle 503 huma | 1920x1080 | 1033 | 28/0 | 9 | 996 | 32 | 47 | 34 | 0 | 28 |

Tags (tools/func_census.py `classify`): gs_vu1 = packer itself, direct caller of a packer, or GS/VIF/VU/DMA/packet symbol; packet_path = packer reachable in <= 2 direct calls; ui = 0x240000..0x2C8000 (LAYT/IMAG engine, front end, car chooser) or menu/HUD/font symbol; eve = career/Eve/garage/dealer symbol; cap = lui+imm static reference into a cap range (heuristic).

### Packet packers, calls per vblank

| slice | `0x366D30` | `0x366CD0` | `0x3620A8` | `0x35DA30` |
| --- | --- | --- | --- | --- |
| main_menu | 34.6 | 34.6 | 18.6 | 0.0 |
| career_eve | 729.2 | 677.0 | 388.0 | 1.0 |
| arcade_race | 1733.1 | 1645.4 | 729.4 | 1.0 |
| arcade_battle | 552.8 | 514.2 | 249.7 | 0.6 |
| arcade_derby | 199.5 | 182.4 | 79.2 | 0.4 |
| online_lobby_host | 30.9 | 30.9 | 18.2 | 0.0 |
| online_race_host | 357.4 | 320.9 | 112.8 | 0.4 |
| online_race_guest1 | 367.2 | 332.1 | 120.1 | 0.4 |
| online_battle_host | 83.0 | 73.5 | 35.2 | 0.1 |
| online_battle_guest1 | 110.6 | 98.1 | 46.7 | 0.2 |
| world_editor | 252.7 | 223.9 | 100.2 | 0.5 |

`0x366D30` DmaPacketReserve / `0x366CD0` DmaPacketCommit (src/decomp_graphics_env.cpp:95-96), `0x3620A8` VIF/GIF packet, `0x35DA30` shadow RT 320x512. Nonzero in every slice = the EE still builds PS2 DMA/VIF packets that Plume then parses (the double-submission tax).

### Monitors (game log + typeperf)

| run | ss_vblank_debt_max_us | ss_audio_gap_max_us | ss_gs_block_max_us | audio_debt_dropped_samples | catchups | resyncs | gpu_busy_max_pct | ss_hud_fresh_HUDLESS | ss_hud_redraw | ss_presents_min | hud_copy_fallbacks | camera_changes | dent_lines | debris_lines | limit_lines | errors | cpu_mean | perf_pct_min | gpu3d_max | gpu_mem_max_mb | eod_cpu_max_pct | views |
| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |
| arcade_battle/solo | 8748 | 21300 | 934 | 20229 | 6 | 5 | 68 | 102 | 0 | 39 | 3 | 20 | 6 | 5 | 124 |  | 62.6 | 56.4 | 84.6 | 2551.2 | 137.8 | Chase,Chassis,Cockpit,FarChase,NearChase,Overhead,Rear,RearChase,TV |
| arcade_derby/solo | 12998 | 28579 | 129 | 15057 | 5 | 4 | 35 | 28 | 9 | 31 | 3 | 18 | 8 | 14 | 114 |  | 58.1 | 41.5 | 41.6 | 2102.7 | 122.5 | Chase,Chassis,Cockpit,FarChase,NearChase,Overhead,Rear,RearChase,TV |
| arcade_race/solo | 5045 | 7810 | 151 | 15645 | 6 | 4 | 48 | 0 | 0 | 60 | 3 | 20 | 8 | 11 | 124 |  | 47.8 | 104.4 | 53.7 | 2220.0 | 136.7 | Chase,Chassis,Cockpit,FarChase,NearChase,Overhead,Rear,RearChase,TV |
| career_eve/solo | 1604 | 994200 | 110 | 42944 | 9 | 6 | 31 | 1 | 80 | 48 | 3 | 5 |  |  | 78 |  | 37.4 | 78.9 | 34.1 | 2055.8 | 121.6 | Cockpit,NearChase,Overhead |
| main_menu/solo | 3138 | 11786 | 645 | 0 | 3 | 1 | 18 | 0 | 0 | 60 | 3 | 1 |  |  | 1 |  | 44.1 | 104.8 | 29.4 | 2271.6 | 109.5 | Cockpit |
| online_battle/guest1 | 17842 | 25634 | 456 | 18342 | 6 | 4 | 32 | 7 | 66 | 12 | 3 | 18 | 5 | 3 | 82 |  | 46.3 | 42.0 | 33.4 | 2581.6 | 109.2 | Chase,Chassis,Cockpit,FarChase,NearChase,Overhead,Rear,RearChase,TV |
| online_battle/host | 25365 | 31999 | 926 | 27916 | 28 | 8 | 26 | 2 | 118 | 9 | 3 | 19 | 3 | 2 | 71 |  | 46.3 | 42.0 | 33.4 | 2581.6 | 109.2 | Chase,Chassis,Cockpit,FarChase,NearChase,Overhead,Rear,RearChase,TV |
| online_lobby/host | 20101 | 24082 | 147 | 14123 | 19 | 4 | 19 | 62 | 14 | 6 | 3 | 1 |  |  | 1 |  | 53.0 | 31.6 | 28.5 | 1966.8 | 181.9 | Cockpit |
| online_race/guest1 | 10607 | 19651 | 160 | 13035 | 5 | 3 | 28 | 50 | 72 | 29 | 3 | 20 | 3 |  | 103 |  | 52.0 | 50.0 | 25.1 | 2767.5 | 125.8 | Chase,Chassis,Cockpit,FarChase,NearChase,Overhead,Rear,RearChase,TV |
| online_race/host | 6990 | 21753 | 1051 | 24725 | 12 | 8 | 19 | 28 | 43 | 22 | 3 | 20 | 4 |  | 90 |  | 52.0 | 50.0 | 25.1 | 2767.5 | 125.8 | Chase,Chassis,Cockpit,FarChase,NearChase,Overhead,Rear,RearChase,TV |
| world_editor/solo | 9465 | 25350 | 202 | 12669 | 8 | 4 | 26 | 49 | 5 | 37 | 3 | 19 |  |  | 73 |  | 48.1 | 36.8 | 33.0 | 2082.0 | 132.0 | Chase,Chassis,Cockpit,FarChase,NearChase,Overhead,Rear,RearChase,TV |

ss_* = inside the census window only (steady state); other columns = whole run incl. loads. hud = runtime/render/hud_trace.cpp per-second counters: HUDLESS presents and redraws are UI flicker candidates. perf_pct_min < 100 = CPU below base clock (thermal/power throttling).
- Display is 5120x2880 borderless; the Width/Height column sets the render scale (3 at 1080p, 5 at 2160p). Two fullscreen instances share one monitor in online slices: the occluded instance presents 5-12/s (ss_presents_min), so online present rates are an occlusion artefact first, a bug second.
- audio_debt_dropped_samples (cumulative, runtime/core/timing_trace.h): 12k-43k in every gameplay slice, 0 at main_menu. career_eve ss_audio_gap_max_us = 994 ms inside the garage window: an EE stall of ~1 s that starves the mixer.
- ss_hud_fresh_HUDLESS (fresh present without HUD, runtime/render/hud_trace.cpp): arcade_battle (Gilroy night, Ambulance) 102, online_lobby 62, online_race guest 50, world_editor 49. Owner saw HUD flicker live on Hampton night Battle with the Postal van (A/B timing run). Same signature: reproduce with EOD_HUD_TRACE=1 EOD_HUD_TRACE_SHOTS=1.
- perf_pct_min (typeperf % Processor Performance): 31.6-56 % in most slices = heavy power/thermal throttling under two fullscreen instances or 5K; arcade_race and main_menu stayed >= 104 %. Thermal Zone counter reads 0 K on this PC (unavailable).
- First online_race attempt (Dundas, Postal host / Taxi guest): guest EE blocked after `[SESSION] online: track screen answered, Eve 4`; for the whole window only the vblank display handler 0x35A938 (writes GS PMODE/DISPFB 0x12000000/0x70/0x90) and 0x35A508 ran (900 calls each); host then logged `GravelOwl14 timed out` and aborted. Not reproduced in the rerun. Host-side wait: needs an EOD_TIMING_TRACE + stack sample on recurrence.
- EOD_NETPLAY_TEST_EVENT is ignored unless EOD_HEADLESS=1 or EOD_NETPLAY_TEST_RENDERED=1 (src/netplay_impact_fixture.h:14, src/netplay_session.cpp:1334); the runner sets TEST_RENDERED.

## Legacy leaks in online slices + double submission

182 legacy GS/VU1/packet/UI/Eve functions (unhooked, wrap-with-_orig-running, or decompiled-not-wired) ran in online_lobby_host, online_race_host, online_race_guest1, online_battle_host, online_battle_guest1. Sorted by max calls/vblank; top 70 listed.

| Address | Symbol | Modes seen | Calls/vblank (max online) | Hook | Tags | File:Line | Fix / bypass |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `0x366D30` | DmaPacketReserve | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 367.21 | wrap | cap,gs_vu1,packet_path | gen/rec_102.c:3203 ; src/decomp_graphics_env.cpp:96 | Native feed owns packet space: skip reserve/commit when Plume consumes the record (keep for EOD_DIFF). |
| `0x366CD0` | - | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 332.08 | unhooked | cap,gs_vu1,packet_path | gen/rec_102.c:3176 ; src/decomp_graphics_env.cpp:95 | Native feed owns packet space: skip reserve/commit when Plume consumes the record (keep for EOD_DIFF). |
| `0x3620A8` | - | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 120.15 | unhooked | gs_vu1,packet_path | gen/rec_101.c:4456 ; src/native_effects_imm.cpp:77 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x35BA10` | - | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 117.86 | unhooked | gs_vu1,packet_path | gen/rec_100.c:3860 ; src/native_effects_imm.cpp:84 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x35CB88` | Vu1EmitQueuedBatch | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 68.21 | wrap | gs_vu1,packet_path | gen/rec_100.c:5010 ; src/render_trace.cpp:335 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x3613C0` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 68.21 | unhooked | gs_vu1,packet_path | gen/rec_101.c:3576 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x360680` | - | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 61.55 | unhooked | packet_path | gen/rec_101.c:2621 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x35F278` | - | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 61.55 | unhooked | gs_vu1,packet_path | gen/rec_101.c:1286 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x366D78` | DmaSecondManagerPacketReserve | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 61.55 | wrap | gs_vu1 | gen/rec_102.c:3226 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x366DD8` | DmaSecondManagerPacketReserveAlternate | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 61.55 | wrap | gs_vu1 | gen/rec_102.c:3253 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x297298` | - | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 60.96 | unhooked | ui | gen/rec_067.c:5806 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x366C88` | DmaPacketReserveTop | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 50.86 | wrap | cap,gs_vu1 | gen/rec_102.c:3153 ; src/bone_pose.cpp:37 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x35CD28` | Vu1WriteMatrixPacket | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 46.74 | wrap | gs_vu1 | gen/rec_100.c:5129 ; src/render_trace.cpp:358 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x361F80` | RenderStateCommit | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 40.73 | wrap | gs_vu1 | gen/rec_101.c:4376 ; src/native_material_state.cpp:169 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x297B60` | - | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 28.95 | unhooked | ui | gen/rec_067.c:6393 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x35D148` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 27.52 | unhooked | packet_path | gen/rec_100.c:5418 ; src/native_shadows_flares.cpp:44 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x363708` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 27.52 | unhooked | gs_vu1,packet_path | gen/rec_101.c:5888 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x3651D8` | - | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 17.35 | unhooked | gs_vu1,packet_path | gen/rec_102.c:1197 ; src/native_effects_imm.cpp:85 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x29ABF8` | - | main_menu,career_eve,o.lobby_host | 14.82 | unhooked | ui | gen/rec_068.c:2904 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x294D40` | - | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 14.47 | unhooked | ui | gen/rec_067.c:3254 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x2B6F20` | - | o.lobby_host | 13.97 | unhooked | ui | gen/rec_073.c:1141 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x29DC50` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 8.56 | unhooked | ui | gen/rec_068.c:6017 ; src/decomp_hud_audio_cam.cpp:52 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x29A118` | - | a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 8.43 | unhooked | ui | gen/rec_068.c:2178 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x29A9E8` | - | a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 8.43 | unhooked | ui | gen/rec_068.c:2750 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x29DD80` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 7.68 | unhooked | ui | gen/rec_068.c:6084 ; src/decomp_hud_audio_cam.cpp:53 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x297A00` | - | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 7.24 | unhooked | ui | gen/rec_067.c:6293 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x29E138` | - | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 7.24 | unhooked | ui | gen/rec_069.c:7 ; src/decomp_hud_audio_cam.cpp:54 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x35A118` | - | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 6.48 | unhooked | gs_vu1,packet_path | gen/rec_100.c:2113 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x35A250` | - | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 6.48 | unhooked | packet_path | gen/rec_100.c:2196 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x29A020` | - | a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 4.28 | unhooked | ui | gen/rec_068.c:2114 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x29B2C8` | - | main_menu,career_eve,o.lobby_host | 4.23 | unhooked | ui | gen/rec_068.c:3348 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x35B3D0` | Vu1WriteCameraPacket | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 4.04 | wrap | gs_vu1,packet_path | gen/rec_100.c:3452 ; src/render_trace.cpp:347 ; docs-archive:docs/DECOMP_GRAPHICS_LEDGER.md:96 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x2F0FD0` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 3.97 | unhooked | packet_path | gen/rec_082.c:5248 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x27FD30` | - | main_menu,o.lobby_host | 3.81 | unhooked | ui | gen/rec_063.c:6430 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x2F24B0` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 3.53 | unhooked | packet_path | gen/rec_083.c:283 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x29CA40` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 3.4 | unhooked | ui | gen/rec_068.c:4881 ; src/decomp_hud_audio_cam.cpp:51 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x2979A8` | - | main_menu,o.lobby_host | 3.39 | unhooked | ui | gen/rec_067.c:6269 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x298848` | - | main_menu,career_eve,o.lobby_host | 2.54 | unhooked | ui | gen/rec_068.c:561 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x2999C0` | - | main_menu,career_eve,o.lobby_host | 2.54 | unhooked | ui | gen/rec_068.c:1689 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x299C60` | - | main_menu,career_eve,o.lobby_host | 2.54 | unhooked | ui | gen/rec_068.c:1856 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x299D00` | - | main_menu,career_eve,o.lobby_host | 2.54 | unhooked | ui | gen/rec_068.c:1904 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x29B0E8` | - | main_menu,o.lobby_host | 2.54 | unhooked | ui | gen/rec_068.c:3223 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x35CA98` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 2.2 | unhooked | packet_path | gen/rec_100.c:4941 ; src/native_effects_imm.cpp:76 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x292210` | - | main_menu,o.lobby_host | 2.12 | unhooked | ui | gen/rec_067.c:218 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x2934F0` | - | main_menu,o.lobby_host | 2.12 | unhooked | cap,ui | gen/rec_067.c:1631 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x2F1890` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 1.76 | unhooked | packet_path | gen/rec_082.c:5798 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x2F2020` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 1.76 | unhooked | packet_path | gen/rec_083.c:7 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x29B2D0` | - | main_menu,career_eve,a.race,a.battle,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 1.69 | unhooked | ui | gen/rec_068.c:3355 ; src/decomp_hud_audio_cam.cpp:50 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x27B258` | - | o.lobby_host | 1.69 | unhooked | ui | gen/rec_063.c:1318 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x27B330` | - | o.lobby_host | 1.69 | unhooked | ui | gen/rec_063.c:1379 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x28BD98` | - | o.lobby_host | 1.69 | unhooked | ui | gen/rec_065.c:6045 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x291DC0` | - | o.lobby_host | 1.69 | unhooked | ui | gen/rec_066.c:6876 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x291F78` | - | o.lobby_host | 1.69 | unhooked | ui | gen/rec_066.c:7023 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x229B30` | - | career_eve,a.battle,a.derby,o.battle_host,o.battle_guest1,world_editor | 1.66 | unhooked | packet_path | gen/rec_049.c:3986 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x2B7610` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 1.33 | unhooked | ui | gen/rec_073.c:1613 ; src/decomp_race_lifecycle.cpp:77 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x2F8008` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 1.32 | unhooked | packet_path | gen/rec_084.c:7 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x2946B0` | - | main_menu,o.lobby_host | 1.27 | unhooked | ui | gen/rec_067.c:2802 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x294798` | - | main_menu,o.lobby_host | 1.27 | unhooked | ui | gen/rec_067.c:2863 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x294D68` | - | main_menu,o.lobby_host | 1.27 | unhooked | ui | gen/rec_067.c:3268 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x303CB8` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 1.2 | unhooked | packet_path | gen/rec_085.c:6529 ; src/native_shadows_flares.cpp:62 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x364068` | - | a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 1.12 | unhooked | gs_vu1,packet_path | gen/rec_102.c:7 ; src/native_effects_imm.cpp:80 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |
| `0x256290` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 1.02 | unhooked | ui | gen/rec_057.c:137 ; src/decomp_session_eve.cpp:215 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x256EB0` | - | a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 0.93 | unhooked | ui | gen/rec_057.c:878 ; src/decomp_session_eve.cpp:218 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x2657F0` | - | a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 0.93 | unhooked | ui | gen/rec_059.c:4063 ; src/decomp_session_eve.cpp:221 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x2665C0` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 0.93 | unhooked | ui | gen/rec_059.c:4912 ; src/decomp_session_eve.cpp:222 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x266A18` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 0.93 | unhooked | ui | gen/rec_059.c:5196 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x267E00` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 0.93 | unhooked | ui | gen/rec_059.c:6527 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x268A40` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 0.93 | unhooked | ui | gen/rec_060.c:421 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x268CD0` | - | career_eve,a.race,a.battle,a.derby,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 0.93 | unhooked | ui | gen/rec_060.c:589 ; src/decomp_online_sim.cpp:55 | Native UI widget replaces LAYT/IMAG draw; keep input/state logic as C++. |
| `0x38FF40` | scePadRead | main_menu,career_eve,a.race,a.battle,a.derby,o.lobby_host,o.race_host,o.race_guest1,o.battle_host,o.battle_guest1,world_editor | 0.93 | wrap | gs_vu1 | gen/rec_109.c:2113 ; src/netplay_trace.cpp:303 | Decomp; emit native record (native_feed) instead of VIF/GIF packet; caller-side skip of packet build. |

### Online-only vs offline (set differences)
- `online_race_host \ arcade_race`: 3. `0x18AA00` `0x32BBA8` `0x354808`
- `online_battle_host \ arcade_battle`: 2. `0x2EA400` `0x354808`
- `online_lobby_host \ main_menu`: 20. `0x27B258` `0x27B330` `0x2814D0` `0x289FA0` `0x28BD98` `0x28BE88` `0x291AC8` `0x291DC0` `0x291F78` `0x297548` `0x297BD0` `0x29B458` `0x2A17F0` `0x2B6F20` `0x2B6F50` `0x33C2E8` `0x39BD40` `0x39C750` `0x39E7F8` `0x3A5D88`
- `arcade_race \ main_menu`: 1129. `0x101510` `0x101618` `0x101C00` `0x106338` `0x106868` `0x1068C0` `0x106928` `0x107950` `0x1136C0` `0x113918` `0x113B28` `0x113D10` `0x113D90` `0x113EE8` `0x113FF8` `0x1151B0` `0x115AA8` `0x115D40` `0x116A18` `0x116AC8` `0x1194C0` `0x119620` `0x119780` `0x1197E0` `0x11ACC0` `0x11B960` `0x11C278` `0x11C2E8` `0x11C2F0` `0x11C2F8` `0x11C788` `0x11CA48` `0x11D298` `0x11D2B8` `0x11DA90` `0x11DC30` `0x11DC50` `0x11DC70` `0x11DC90` `0x11DEE0` ...
- `world_editor \ arcade_race`: 70. `0x106F90` `0x107028` `0x107CD0` `0x11C730` `0x11D2C8` `0x11E668` `0x13EDA0` `0x13EEF0` `0x13F8B8` `0x166B00` `0x166E00` `0x167658` `0x167848` `0x167BD0` `0x167FB0` `0x167FB8` `0x167FC8` `0x18AA00` `0x1D9F58` `0x1DA058` `0x1DA2E0` `0x1DA4E8` `0x1DA528` `0x1DA5D8` `0x1DA6B0` `0x1DA7F8` `0x1DA928` `0x1DA958` `0x1DA988` `0x1DA9C0` `0x223E00` `0x229A08` `0x229B30` `0x229D80` `0x22AEF0` `0x22BAF8` `0x230E78` `0x232AE0` `0x233400` `0x233458` ...
- `online ∩ legacy(gs/vu1/eve/ui)`: 182. `0x106338` `0x11DC30` `0x1741C0` `0x219608` `0x229B30` `0x24AAF0` `0x24D958` `0x2527C0` `0x255A88` `0x255D88` `0x256290` `0x2563C0` `0x2568C0` `0x256EB0` `0x257BB8` `0x257E50` `0x258080` `0x25B470` `0x25BB78` `0x25BBA8` `0x25BD08` `0x25BD30` `0x261878` `0x261DD8` `0x261E98` `0x261ED8` `0x261F18` `0x2657C8` `0x2657F0` `0x265878` `0x265990` `0x2665C0` `0x2667E8` `0x266860` `0x266A18` `0x266A78` `0x266FA8` `0x2672E8` `0x2676B0` `0x2679C0` ...

### Double submission (wrapper feeds a native/Plume tap AND its `_orig` PS2 body ran)

| Address | Symbol | Slices | max calls/vblank | File:Line |
| --- | --- | --- | --- | --- |
| `0x35BBD0` | DisplayCopyBuildPacket | arcade_battle,arcade_derby,arcade_race,career_eve,main_menu,online_battle_guest1,online_battle_host,online_lobby_host,online_race_guest1,online_race_host,world_editor | 1.0 | gen/rec_100.c:3981 ; src/render_trace.cpp:470 |

## Fixed caps: live readers/writers vs static-only (cold) paths

Static = generated functions whose lui+imm constants land in the range (heuristic; may miss pointer-chased access). Live = in any census. Cold = static only (error/rollover/multi-client paths not reached in these runs).

| Cap / sink | static fns | live | live functions (calls/vblank max) | cold (first 12) |
| --- | --- | --- | --- | --- |
| 512 texture slots *(0x4D2D30) | 50 | 12 | `0x351410` 192.13; `0x3514F0` 192.13; `0x3529F8` 21.0; `0x353470` 1346.19; `0x3534D8` 1.0; `0x353568` 1.0; `0x353A78` 1.0; `0x354498` 0.67; `0x354568` 0.67; `0x3545B8`/TextureLoadHiResTm0 0.67; `0x3546A8` 0.68; `0x355068` 190.13 | `0x3507F8` `0x350A78` `0x350BD0` `0x350C18` `0x350C38` `0x350F58` `0x351320` `0x351638` `0x3517F0` `0x351A38` `0x351C10` `0x351DB0` |
| pad/player event words 0x4473D8 | 29 | 9 | `0x177400` 1.0; `0x178378` 0.0; `0x178DA0` 13.0; `0x178DC0` 5.0; `0x179608` 0.02; `0x179868` 4.0; `0x179888` 16.62; `0x179AC0` 0.06; `0x179AD0` 0.0 | `0x1769A8` `0x176DA8` `0x176FA8` `0x1783E0` `0x178548` `0x178930` `0x178E08` `0x179290` `0x179518` `0x1795E8` `0x1795F8` `0x179878` |
| cheat / weapon flags 0x3C4190 | 25 | 8 | `0x178670`/WorldStepCount 1.0; `0x187BE8` 1.02; `0x193718` 6.0; `0x1985A0` 0.55; `0x237840` 106.95; `0x23E228` 0.0; `0x2688F8` 0.02; `0x360060` 0.67 | `0x111F10` `0x116D28` `0x166C60` `0x166D80` `0x17EC58` `0x18EED0` `0x1AF948` `0x1B0CD8` `0x1B0D90` `0x1B0FD8` `0x2049E8` `0x2C0BB8` |
| 20-car visual list 0x3D1C90 | 19 | 3 | `0x2934F0` 2.12; `0x2E7748` 1.0; `0x32DB68` 0.36 | `0x134420` `0x1A34B8` `0x1EBE78` `0x20F508` `0x217DF0` `0x218038` `0x21C130` `0x21CA20` `0x227B18` `0x227CA0` `0x227FA0` `0x2A1CA8` |
| SCOL terrain 0x3D2098 | 11 | 6 | `0x2268D8` 308.31; `0x226C18` 2.01; `0x226F40` 0.01; `0x2277E8` 26.0; `0x227878` 2.01; `0x227A18` 9.57 | `0x1A4CB8` `0x1A59D0` `0x226768` `0x2271D0` `0x227A90` |
| DMA packet manager *(0x3E5978) | 9 | 3 | `0x3659E8` 1.0; `0x365A00` 1.0; `0x366CD0` 1645.4 | `0x3656E0` `0x365948` `0x3659D8` `0x366BF0` `0x366E20` `0x366E58` |
| Eve table 0x3C4D08 (0x84 stride) | 7 | 0 |  | `0x1005C0` `0x123A58` `0x1248E0` `0x125008` `0x1250F8` `0x125558` `0x1DF7A8` |
| camera view table 0x48CB90 | 5 | 0 |  | `0x1C2D10` `0x1D2F90` `0x1D4088` `0x1D40C0` `0x1D4FC0` |
| 20-slot participant table 0x447458 | 4 | 1 | `0x177400` 1.0 | `0x1769A8` `0x1789A0` `0x178BE0` |
| world entity table 20 0x3CE4F8 / count 0x3CE548 | 4 | 1 | `0x187BE8` 1.02 | `0x185300` `0x185390` `0x187168` |
| contact pool 0x3CE3E8 | 2 | 0 |  | `0x17D340` `0x17D3A8` |
| draw distance far 0x495D58 | 2 | 0 |  | `0x212DB0` `0x212DC0` |
| active entities 512 0x3CDBE8 | 1 | 0 |  | `0x179518` |

### Host-side (our C++) caps on the 64+ / custom-content path

| Cap | File:Line | Effect |
| --- | --- | --- |
| `kMaxPlayers = 16` | src/netplay_wire.h:13 | wire slot ids, `valid_slot` src/netplay_protocol_v3.h:635, chicken slots src/netplay_chicken.h:41 |
| `kMaxLobbyCapacity = 16`, `kMaxExplicitAiBots = 15` | src/netplay_invariants.h:19-20 | lobby size |
| 16-bit player masks | src/netplay_session.cpp:424 `event_guest_mask`; src/netplay_protocol_v3.h:338-340 `alive/infected/eliminated_mask`, :560 `primary_role_mask`; `seen`/`eligible` src/netplay_session.cpp:231-233,4057 | widen to bitset<N> / dynamic before >16 |
| `battle_layout::kMaxCars = 16` | src/battle_layout.h:27 | grid / bots (src/battle_bots.cpp:99,113) |
| `kMaxCars = 20` | src/custom_map_physics.cpp:19 | custom map chassis bodies vs world entity table 0x3CE4F8/count 0x3CE548 |
| `kMaxVehiclePhysicsBodies = 32` | runtime/include/vehicle_dynamics.h:5 | native physics bodies |
| `kMaxSlots = 16` | src/decomp_vehicle_interactions.h:53, src/mutator_schema.h:28 | interaction / mutator slots |
| `kMaxDistinctChassis = 6`, `kMaxLoadedChassis = 6` | src/battle_bots.cpp:341, src/mutator_schema.h:27 | distinct car models per event (custom cars online) |
| `kMaxBones = 160`, `kMaxBoneDentDeltas = 64` | src/netplay_damage_detail.h:9, src/netplay_protocol_v3.h:32 | dent replication per car |
| `kMaxSessionAssets = 16`, `kMaxManifestItems = 32`, `kMaxModChunkBytes = 1024` | src/netplay_mod_stream.h:39, src/netplay_protocol_v3.h:30-31 | mod replication |
| 100x100 x 20 m broadphase grid ([-1000,+1000) m) | src/decomp_mmo_broadphase_scol.cpp:129-134 | map size bound; outside clamps to edge cells |
| phob list 512 (MemAlloc 0x800 at 0x1769A8) | src/debris_pool.cpp:95 | debris bound |
| SPU2 2 cores x 24 voices | runtime/iop/spu2.h:1 | engine/SFX voices for >24 audible cars |
| texture slots 512 x 0x44 `*(0x4D2D30)` | src/decomp_graphics_env.cpp:203, src/hle_lod.cpp:124-130 | custom car paints/textures |
| draw distance `0x495D58` | src/native_lod.cpp:47 | draw range |
| out-of-bounds recovery 0x1B8370 | src/decomp_physics_collision.cpp:246 | map bound resets |

## Waves (owner-specified grouping; calls/vblank = max over slices)

### Wave 1: zero GS/VU1 packet work + wire `src/decomp_graphics_env.cpp`

`src/decomp_graphics_env.cpp` is excluded from the build (`CMakeLists.txt` `list(REMOVE_ITEM ... decomp_graphics_env.cpp)`) and 38 of its 39 `diff_run` addresses are not in `config/hle.txt` (`0x35B3D0` is already wrapped elsewhere for the camera packet). Wire = add `<addr> wrap` rows, drop the REMOVE_ITEM, verify `EOD_DIFF=1`.

| Address | Symbol | File:Line | Calls/vblank | Fixed cap / hardware sink | Decoupling strategy |
| --- | --- | --- | --- | --- | --- |
| `0x366D30` | DmaPacketReserve (wrap, `_orig` runs) | gen/rec_102.c:3203; src/decomp_graphics_env.cpp:96 | 1733 | DMA packet buffers `*(0x3E5978)` | When Plume consumes the record, return a host scratch pointer / skip reserve; keep guest path for EOD_DIFF + Classic reference |
| `0x366CD0` | DmaPacketCommit | gen/rec_102.c:3176; src/decomp_graphics_env.cpp:95 | 1645 | same | Pair with 0x366D30: no commit when reserve was elided |
| `0x3620A8` | VIF/GIF packet build | gen/rec_101.c:4456; src/native_effects_imm.cpp:77 | 729 | VIF1/GIF | Native feed already decodes it: emit native record directly, skip packet |
| `0x35BA10` | (packet builder) | gen/rec_100.c:3860; src/native_effects_imm.cpp:84 | 716 | VIF1 | same |
| `0x35CB88` | Vu1EmitQueuedBatch (wrap) | gen/rec_100.c:5010; src/render_trace.cpp:335 | 580 | VU1 microprogram batch | Replace batch emit with native_feed submit; `_orig` only under EOD_DIFF |
| `0x3613C0` | (batch packet) | gen/rec_101.c:3576 | 580 | VU1 | decomp with 0x35CB88 |
| `0x366C88` | DmaPacketReserveTop (wrap) | gen/rec_102.c:3153; src/bone_pose.cpp:37 | 284 | DMA top buffer; bone palette | bone palette already tapped (src/bone_pose.cpp): elide packet |
| `0x35CD28` | Vu1WriteMatrixPacket (wrap) | gen/rec_100.c:5129; src/render_trace.cpp:358 | 237 | VU1 matrices | native matrix stream |
| `0x366D78` / `0x366DD8` | DmaSecondManagerPacketReserve* (wrap) | gen/rec_102.c:3226 / :3253 | 170 | second DMA manager | as 0x366D30 |
| `0x360680`, `0x35F278` | (packet path) | gen/rec_101.c:2621, gen/rec_101.c:1286 | 170 | VIF | decomp |
| `0x35D148`, `0x363708` | shadow packet path | gen/rec_100.c:5418 (src/native_shadows_flares.cpp:44), gen/rec_101.c:5888 | 103 | shadow RT | native shadows already drawn: skip guest packet |
| `0x35DA30` | shadow RT 320x512 | gen/rec_100.c:6007; src/native_shadows_flares.cpp:37 | 1 | GS render target 320x512 | drop with native shadow map |
| `0x361F80` | RenderStateCommit (wrap) | gen/rec_101.c:4376; src/native_material_state.cpp:169 | 95 | GS state regs | state goes to native material state only |
| `0x3651D8` | (immediate packet) | gen/rec_102.c:1197; src/native_effects_imm.cpp:85 | 66 | GIF | native immediate |
| `0x35BBD0` | DisplayCopyBuildPacket (wrap; native tap + `_orig` ran every slice = double submission) | gen/rec_100.c:3981; src/render_trace.cpp:470 | 1 | GS display copy | native present only |
| `0x353470` | TextureSlotNoteDistance (decompiled-not-wired) | gen/rec_099.c:1242; src/decomp_graphics_env.cpp:985 | 1346 | 512 texture slots `*(0x4D2D30)` | wire; then host slot table |
| `0x34F5A0` / `0x35E420` | SetAmbientColor / Vu1SetAmbientColor (dnw) | gen/rec_098.c:3687 / gen/rec_101.c:312; src/decomp_graphics_env.cpp:955-956 | 223 | VU1 light regs | wire; native light state |
| `0x34E868` / `0x34F570` / `0x35E3F0` | CommitSunDirectionAndIntensity / SetLightIntensity / Vu1SetLightDirection (dnw) | gen/rec_098.c:2714 / :3670 / gen/rec_101.c:296; src/decomp_graphics_env.cpp:944,967,945 | 162 | VU1 light regs | wire |
| `0x35E200`, `0x34D8A0`, `0x2236A8` | Vu1SetViewport / ViewportSet / SunDraw (dnw) | src/decomp_graphics_env.cpp:983,982,942 | 7 / 4 / 1 | VU1 viewport | wire |
| other graphics_env addresses (29) | Sun/Ambient/Shadow/Fog/Sky/Flare alloc/init/apply | src/decomp_graphics_env.cpp:939-979 | 0 (load-time or cold) | GRAF env objects | wire with the rest; covered by track loads, not the census windows |

### Wave 2: 64+ online, unbounded maps, custom cars online

Guest-side caps: see the cap table above (live readers = what to decompile before moving the storage to host vectors, using the `src/mmo_entity_pools.cpp` guest-window + host-spill pattern). Host-side caps: table above (`kMaxPlayers = 16` and the 16-bit masks are the first hard stop for 64+, before any guest table). Order inside the wave:

1. Netplay host caps (src/netplay_wire.h:13, src/netplay_invariants.h:19-20, masks in src/netplay_session.cpp / src/netplay_protocol_v3.h): pure C++, no guest dependency.
2. Car tables: 20-car visual list `0x3D1C90` (registration `0x217DF0`/`0x218038`, render `0x20F4A0`/`0x218E68` wrapped), participant table `0x447458` (already host-spilled), world entity table `0x3CE4F8`/count `0x3CE548` (src/decomp_vehicle_interactions.cpp:138-139, src/custom_map_physics.cpp:19), `battle_layout::kMaxCars` (src/battle_layout.h:27).
3. Broadphase grid 100x100 x 20 m (src/decomp_mmo_broadphase_scol.cpp:129-134) and SCOL `0x3D2098` readers: bound map size to 2 km; replace grid with hashed cells; out-of-bounds reset 0x1B8370 (src/decomp_physics_collision.cpp:246) must follow the new bounds.
4. Custom cars: texture slots `*(0x4D2D30)` (512 x 0x44; live 0x353470 at 1346/vblank), chassis caps 6 (src/battle_bots.cpp:341, src/mutator_schema.h:27), dent replication 160 bones / 64 deltas (src/netplay_damage_detail.h:9, src/netplay_protocol_v3.h:32), mod stream 16 assets / 32 manifest items (src/netplay_mod_stream.h:39, src/netplay_protocol_v3.h:31).
5. Audio: SPU2 48 voices (runtime/iop/spu2.h:1): >24 audible engines need host mixing, not more guest voices.

### Wave 3: native UI replacing classic menus + Eve/career management

- UI engine `0x240000..0x2C8000` (LAYT/IMAG, front end, car chooser): 69-70 functions per menu/lobby slice, all unhooked. Hottest: `0x297298` (gen/rec_067.c:5806; 61/vblank menu, 237/vblank in races: the HUD also goes through this engine), `0x297B60` (gen/rec_067.c:6393; 71 in races), `0x29ABF8` (gen/rec_068.c:2904; 66, menus/career/lobby), `0x294D40` (gen/rec_067.c:3254), `0x27FD30` (gen/rec_063.c:6430; menu + lobby).
- Lobby-only vs main menu (20): `0x27B258 0x27B330 0x2814D0 0x289FA0 0x28BD98 0x28BE88 0x291AC8 0x291DC0 0x291F78 0x297548 0x297BD0 0x29B458 0x2A17F0 0x2B6F20 0x2B6F50 0x33C2E8 0x39BD40 0x39C750 0x39E7F8 0x3A5D88` = the classic online lobby screens a native lobby replaces.
- Career-only (in career_eve, not in main_menu or arcade_race): 123 functions, hottest first: `0x359198 0x223D28 0x132110 0x20B8D0 0x20D8B8 0x20DE68 0x22EA10 0x22EB08 0x22EB60 0x20E1D8 0x233400 0x230E78 0x233458 0x139150 0x131E88 0x1392D0 0x11C730 0x299548 0x229A08 0x211430`. Most are the garage 3D scene (mlist 0x359198, GRAF env 0x223D28); the Eve state mutators are in the cold tail (`0x2E7208..0x32E0D8`). Only 355 of 13,791 functions are named in config/symbols.txt, so the eve tag under-reports: name the career-only set before splitting mutators from LAYT draws.
- Decoupling: keep each career mutator as C++ callable from the native UI; replace LAYT/IMAG draws with native widgets; feed the HUD (`0x297298`/`0x297B60` in races) from native HUD rows (src/hle_hud.cpp) to stop the HUD-less presents above.

### Static-only cold paths

Cap rows above list `cold` functions: static references into a cap with no call in any slice (error, rollover, multi-client and teardown paths). They need deterministic replays (EOD_DIFF) before their storage moves. Wraps in `config/hle.txt` that no slice counted either never ran or ran fully in C++ (census cannot tell; see Hook).

