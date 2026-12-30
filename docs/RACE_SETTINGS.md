# Race settings: what each one does and where it was seen working
Audience: LLM agents. Audit of 2026-12-31. "Seen" = measured in the running game (`race_measure` with `per_car`, one Mac). "Code" = only read. Feel and looks: Awaiting Human Visual/Feel Sign-Off.

## Way of a setting
- Offline: `runtime/ui/play_ui.cpp` + `frontend.cpp` (`mutator_draft_`, `offline_rules_`) -> `TransitionRequest` -> `mutator_native_bridge.cpp` `host_offline_world_construct` -> `mutator::Engine::on_world_bound` -> `mutator_hooks::slots`, `Engine::sync_live_physics`.
- Online: `online_screens.cpp` -> `Session::set_option` -> `K_MUTATOR_CONFIG`, `K_MUTATOR_ROUND` -> the same engine on every computer. Lobby rules (turbo, chickens, damage) travel apart from the custom rules; both apply.
- INVARIANT: offline the engine is bound while the event is still being built. `0x48522C` then holds the car count of the event before. The bridge passes the count (`cars`); never ask the game there.
- INVARIANT: choosing a mode resets the custom rules to that mode's own. `online_race` of the test tools chooses the mode again, so set rules after it and start with `s`.

## Custom rules (page "Custom rules")
| Setting | Range | Seen offline | Seen online | Fault found and repaired |
|---|---|---|---|---|
| Top speed | 0.4 to 3 | 0.4: every car at most 12 m/s (usual 31). 3 with power and grip 3: 38 m/s, usual 34; tracks are too short for more | 0.4: host and guest, all cars under 12 m/s | alone it did nothing; offline only the first car got any physics rule |
| Engine power | 0.25 to 3 | 0.3: top 12 m/s, half the laps | code | only cars with a person in them |
| Car weight | 0.4 to 5 | 5: slow to pull away, 21 m/s. 0.4: 64 cars, nobody thrown | code | springs, dampers, tyres and brakes stayed as they were: at 0.25 cars reached 269 m/s and 22 of 64 were wrecked in 20 s, at 5 there was no grip. They now go with the weight. Below 0.4 a crash still throws a car (154 m/s), so 0.4 is the least |
| Gravity | 0.1 to 4 | 0.1 and 4, 64 cars finish laps | 0.5 set in an Infection match that ran to its end, not measured | springs now carry strong gravity |
| Tyre grip | 0.2 to 3 | 0.2: 19 m/s and wide; 3: as usual on the line | code | none |
| Damage taken | 0 to 5 | 0: none in 20 s; 5: 13 of 64 wrecked in 20 s, none at 1 | code | none |
| Turbo | on, off | switch reaches all; computer drivers do not press it in races | code | lobby Turbo was overruled by custom rules |
| One-hit wrecks | on, off | first wreck after 8 s, 10 of 64 after 14 s; your own wreck ends a race | Fiesta, 32 cars: 15 wrecked in 20 s | none |
| Unbreakable cars | on, off | no damage. With One-hit wrecks: Unbreakable wins | code | none |
| Leader loses health | on, off | one car at half damage after 20 s (no other cause proven) | code | never worked for a single player, nor by score in a Battle |
| Fuse (Tips) | 5 to 120 s | 5 s: 32 cars over in about 2 min | 5 s, 24 cars: over, same order for both | none |
| Everything at its highest | | 24 of 64 wrecked in 20 s, game speed 1.0 | | |

## Modes
| Mode | Seen offline | Fault found and repaired |
|---|---|---|
| Tips | 32 cars, and 24 online: ends with the last car, places in order of leaving | had no end; the first car always began with the tip offline |
| Infection | 32 and 64 cars, also at 0.3 gravity, and 32 online with the same places for host and guest: ends when nobody is healthy. The other end, 180 s, is code only | had no end of its own; custom rules ignored; the results page counted kills, not infections (`race_results.cpp`) |
| DestructionWare | 64 cars, ends at the kills to win | custom rules ignored in its rounds |
| Fiesta Roulette | 32 cars, ends at the kills to win | a guest lost the roll after the first round message (repair only read, not compared between two computers) |
| Own saved mode | code and unit test | online it became DestructionWare |
| Crown Run, dares | code | keep their own rules, the page says so |

## Goals and the field
| Setting | Seen offline |
|---|---|
| Kills to win | 2 in a Battle of 64: over after 25 s |
| Laps, time | 1 and 2 laps. Time only read: the Detention run set to 60 s was over earlier for another reason |
| Hunt the leader | 32 cars in No-Rules, 64 in Battle: runs and ends; that they really go for the leader was not measured |
| Model for all others | 47 trailers against one car: a full race |
| Hunted side, its number and model | Detention, 50 buses against 78: 128 cars, over in 50 s |
| All against one | Gauntlet, 127 Moths and 1 person: runs at 120 frames a second; not played to its end |
| Drivers | Battle pace by level is code only; Derby-type events not checked |
| Limit | 128 cars in all, so 50 buses against 150 cannot be |

## Open
- Tips lasts fuse x cars: 32 cars at 25 s take up to 13 minutes, 128 nearly an hour. Design below.
- DestructionWare: the points for "hold the box" count for nothing; only kills win.
- Trailers as a person's own car online are refused (`is_online_driver_choice`).
- 8 chained pairs (`pairs`), split-screen, flags, Capture the Flag with custom rules: not run in this audit.

## Designs, not built
- **Tips, large fields:** one tip per 16 cars. Each has its own fuse; when 16 cars are left one tip stays. Winner: the last car. Computer drivers: a tipped car goes for the nearest car without one, the others keep 30 m away from every tip.
- **DestructionWare score:** every round gives its winner 3, second 2, third 1; most points after the last round wins, kills break a tie. Computer drivers follow the aim of the round (reach the box, push out, survive).
- **Burn the Hay (hidden):** two sides. Burners carry fire from a barrel to the bales, defenders wreck them. Burners win when every bale is burnt, defenders when the time is over. Computer burners take the nearest bale that no other burner has chosen; half of the defenders guard a bale each, half hunt the nearest burner with fire.
