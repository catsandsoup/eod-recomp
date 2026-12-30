# Decompile and release: goals and acceptance
Set 2026-12-30 by the owner's order: finish, push to `main`, release. State only what a run has shown; add date, commit and evidence. `open` until then. A failed row blocks the release unless marked "later".

## Goals
| Goal | State |
|---|---|
| Every game function outside the console's system code is C++ | both halves merged 2db2c81; recount open |
| Every one agrees with the original on random worlds | open on the merged build |
| Every one seen running in the real game, or listed with the reason why not | open: 3,782 of 11,506 in the old census |
| Every one named and described | upper half named; lower half in work |
| All on `main` | open |
| Released for Windows | open |

## Acceptance
"Must pass" is the positive test. "Must not happen" is the negative one: try to cause it.
| # | Area | Must pass | Must not happen | Result |
|---|---|---|---|---|
| 1 | Build | clean checkout of `main`: every target builds; all ctests pass | a test skipped, weakened or removed to get there | 2026-12-31, e517c85, Mac: every target builds, 159 of 159 ctests pass. Built in a worktree, not a second clean checkout |
| 2 | Parity | `eod_decomp_parity_test 200`: 0 differ | a function left out of the test without a reason in the ledger | 2026-12-31, e517c85: `DecompParity-1` to `-4` (200 rounds in four parts) 0 differ. `23AD98` and `23B360` were false alarms: `335988` never reads `$a3` (`3A0C58` masks it), its mask is now `0x1` |
| 3 | Live comparison | `EOD_DIFF`, one race of each family, up to 24 cars: 0 differ | a difference hidden by a new exemption without proof that nothing reads the value | 2026-12-31, e517c85, one race each with the race live, 24 or 25 cars (Battle 9, Capture the Flag 8, Stunt Man 1), 1,470 to 1,700 functions each: 30 action modes and 2- and 4-player split-screen, no difference left that changes the game. `22CE00` was a real fault and is fixed. The others are harmless, reason in the ledger: `359070`, `2B8280`, `1DA418`, `107028`, `111E10`, `327878`, `1B63E8`; `1DA1B0` in Soccer looks like `107028` but was not traced. Each function was compared once per 1,000 calls (derby, Survival, 2 players: first call only). Not compared: functions that wait for the disc; King of the Ring, Jump for Dough, Accuracy Jump, Egg Trailer (no such event at the track asked for); Career, dares, menus |
| 4 | Every mode | starts, plays, ends with right results at 24 or more cars, three tracks | freeze, 0 cars, no ground, wrong winner, original menu on screen | open |
| 5 | Career | new game, bet race at TJ's Diner, Eve, repair, buy, save, quit, load: all kept | the owner's own save touched; the TJ's Diner freeze | open |
| 6 | Saves | a copy of a 1.2 save loads; damaged, empty and read-only files give a message | a good save lost or overwritten | open |
| 7 | Split-screen | 2, 3 and 4 players: lap race, derby, team mode, pause, one quits, results | a view black, frozen or steering another player's car | open |
| 8 | Online | `online_qa` lap race and derby, good and bad connection, 24 to 80 cars; guest leaves, host leaves | freeze, guest left behind, different results on two games | passed on one Mac, bad lines simulated (online 30): results equal in the lap race Hastings 80 cars (bad line, 3 people), derbies Kenyon 80 (typical, wreck, late watcher) and Gilroy 32 (one guest starved: 1555 of 6043 steps doubled); guest, then host leave by menu (Mankato 48) and by kill (Hampton 64): the rest get a new host in 5 to 15 s and race on. Crashes the other driver never felt: 1 of 59 in the lap race, 0 in the derbies. Open: hops of 3 to 7 cm now and then (limit 3), a guest who leaves is told as "lost connection", two real machines |
| 9 | Movies, replays, sound | each movie plays and can be skipped; a replay ends like its race; music and announcer heard | hang when a file is missing | open; ears needed |
| 10 | Speed | race at 1080p with 24 cars: 60 fps or more and 0.98 or more of real time | slower than 1.2 on the same race | open |
| 11 | Windows | packed game starts on a real Windows machine and reaches the menu; its own checksum matches | missing DLL, crash report, console window | 2026-12-31, a219545, GitHub run 52775880860 (Windows Server 2025, packed like 1.2): checksum matches, no DLL missing, no console window, no crash report, exit 0; first start without a disc, folder and player's files with spaces and other letters, two copies at once, Alt alone: pass. Reached the first page ("Bring your game") on Direct3D 11. Open: main menu and a race (the machine has no disc and no Vulkan driver), a real player's PC. Before 8fc0651 the Windows game did not compile |
| 12 | Upgrade | saves, settings, paint and mods of 1.2 are still there | different online versions race together without a message | 2026-12-31, a219545, same run: settings and save written by 1.2's code are read and saved again, paint and mod folders untouched. Own keyboard keys go back to the new defaults (meant; in the notes), controller buttons stay. Online number 28 in 1.2, 30 now: `netplay_session.cpp` refuses with a message, read in the code, not run. `VERSION` still says 1.2 and must go up, or that message names 1.2 twice. Open: a real 1.2 Career opened in the Windows game |

## Later, by the owner's decision
Cars sideways on corners online; new minimap; wild setups and game creator; memory layout (`MEMORY_LAYOUT.md`); remaster; Creation Kit.
