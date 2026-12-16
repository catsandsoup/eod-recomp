# Retail per-track event availability (EOD, SLUS_209.10 + COMMON.RES)

## 0. Where retail data lives (evidence)
- Contest table 0x003C61A8 (320 x 0x28) is all zero in the ELF (checked bytes at file off 0x3C61A8-0xFF000): filled at runtime by EveLoadContests 0x1244A8 (decomp `src/decomp_session_eve.cpp:1315-1482`, wrapper `src/battle_events.cpp:518`) from VALT files in `DATA/RES/COMMON.RES`.
- Mode table 0x003C4C08 (5 x 20 B; `src/decomp_battle_roster.h:23`), decoded from the ELF:
  | id | name (+4) | catalog file (+8) | default-enabled (+16) |
  |---|---|---|---|
  | 0x12F | arcade (Action / Quick Race, 1 human) | eves.val | 1 |
  | 0x130 | career | career_eves.val | 0 |
  | 0x131 | multi (split-screen 2-4P) | eves.val | 0 |
  | 0x132 | demo | eves.val | 0 |
  | 0x133 | challenge | eves.val | 0 |
- Filter rule (`src/decomp_battle_roster.cpp` `eve_node_matches_current_mode`): an `[eve]` is loaded if it has no `mode` key and the mode's default-enabled=1 (only arcade), or if `strstr(eve.mode, mode_name)` hits. So: no `mode` = Quick Race only; `mode = multi` = split-screen only; `mode = career`/`challenge`/`demo` likewise. Retail never puts two modes in one `mode` value.
- `eves.val` includes 14 `<track>_eves.val` (anoka, hastings, bemidji, afton, springfield, dundas, gilroy, eagan, kenyon, baxter, dennison, mankato, homebase, welch) + its own hidden `test: Empty Track`. `career_eves.val` includes the same files minus welch.
- `hidden` key (string 0x0041A660; checked by list builder 0x2C71B0, mirrored in `src/session_start.cpp:223-238`): `yes` = never listed (`test:` Eves); `until_career_done` = listed only after Career is finished (Home, arcade + multi). Tracks are additionally gated by profile unlock 0x12CC40 (`session_start.cpp:245`).
- Contest record (0x28): +0 index, +4 eve, +8 event-type code (0x10AF28 of `event_type` string; battle = 0x18000224), +0xC laps, +0x10 max_cars, +0x14 terrain, +0x18 rounds, +0x1C purse, +0x20 VAL section, +0x24 enabled (=1 at 0x1240A4).
- 0x003F0910 = {99,10,4,4}: max cars by human count (1..4) for RosterBuildEventParticipants 0x12C158. It caps grid size only; it does not filter events. No other retail per-event multiplayer flag exists: the split-screen event list is exactly the `mode = multi` Eve.
- Retail display names come from the ELF string pairs at 0x3EBED8-0x3EC300 (VA = file off + 0xFF000): normal_race "No-Rules Race", jump_race "Jump Race", pointtopoint "Point-To-Point Race", shortcut_race, stop_and_go_race "Stop-and-Go Race", suicide_race, last_man_race, whip_around_race "Whip Around Race", flagpole_race, fwd_bwd_race "Forward-Backward Race", figure8_race "Figure-8", figure8_jump_race, school_bus "School Bus Race", trailer_race, chain_race, gauntlet, detention, red_rover, **save_ring "Survival"** (repo maps it to "Suicide Race" in `session_start.cpp:291` and `cooker/cook.cpp:870`, which is wrong), kill_derby "Demolition Derby", kill_knock "Knock-Out", kill_push "Push-Off", wrangle "Wrangling", soccer "Soccer Match", capture "Capture the Flag", battle "Battle". Defined but unused by any retail Eve: egg_trailer_race, figure8_trailer_race, bwd_race, reverse_race, king_of_ring.

## (a) Track x event matrix
Legend: A = Quick Race/Action (arcade), M = split-screen multiplayer (multi), C = in a Career Eve, D = a retail Challenge Eve (mode=challenge; possibly the owner's "Dare Mode", unconfirmed). `-` = not offered on that track anywhere in retail.
Eve display names: Hampton = bemidji_eves.val (TRK BEMIDJI), Woodly = afton_eves.val (AFTON.TRK), Ashland = springfield_eves.val (SPRING_1.TRK), Home = homebase_eves.val (HOMEBASE.TRK).

| Track (file) | No-Rules Race | Jump Race | Point-To-Point Race | Shortcut Race | Stop-and-Go Race | Suicide Race | Last Man Race | Whip Around Race | Flagpole Race | Forward-Backward Race | Figure-8 | Figure-8 Jump Race | School Bus Race | Trailer Race | Chain Race | Gauntlet | Detention | Red Rover | Survival | Demolition Derby | Knock-Out | Push-Off | Wrangling | Soccer Match | Capture the Flag | Battle |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Anoka (anoka_eves.val) | AM | AMC | AMC | AMC | AMC | AM | AMC | AMCD | AMC | AMC | AM | AM | AM | AM | AM | AM | AM | AM | AM | AM | AMCD | - | AMC | M | M | M |
| Hastings (hastings_eves.val) | AM | AMC | AMC | AMC | AM | AM | AM | AMC | AM | AM | AM | AMC | AM | AM | AM | AM | AM | AMC | AM | AMC | - | AMC | AMC | - | M | M |
| Hampton (Bemidji) (bemidji_eves.val) | AM | AMC | AMC | AM | AM | AMCD | AM | AMC | AMC | AM | AMC | AMC | AM | AM | AM | AM | AM | AMC | AM | AMC | M | AC | AMD | AMD | M | M |
| Woodly (Afton) (afton_eves.val) | AM | AMCD | AMC | AMC | AM | AM | AM | AM | AM | AM | AM | AMC | AM | AM | AMD | AMC | AM | AMD | AM | AMD | AMC | AMC | AMC | - | M | M |
| Ashland (Springfield) (springfield_eves.val) | AM | AMCD | AMC | AMC | AM | AMC | AM | AMC | AM | AM | AM | AMC | AM | AM | AM | AM | AM | AMCD | AM | AM | - | AMC | AM | - | M | M |
| Dundas (dundas_eves.val) | AM | AMC | AMC | AMC | AM | AMD | AM | AMC | AMC | AM | AMCD | AMCD | AM | AM | AM | AMC | AM | AMC | AM | AMC | - | AMC | AM | - | M | M |
| Gilroy (gilroy_eves.val) | AM | AMC | AM | AMC | AM | AMC | AM | AM | AMCD | AM | AM | AMCD | AM | AMD | AM | AMCD | AM | AMC | AMC | AMC | - | AMC | AMC | - | M | M |
| Eagan (eagan_eves.val) | AM | AMC | AM | AMCD | AM | AMC | AM | AMC | AM | AM | AMC | AMC | AM | AM | AM | AMC | AM | AM | AM | AMCD | - | AMC | AM | AM | M | M |
| Kenyon (kenyon_eves.val) | AM | AMC | AMC | AMC | AM | AM | AM | AMC | AMC | AM | AM | AM | AMD | AM | AM | AM | AM | AMC | AM | AMC | - | AMC | AMC | AM | M | M |
| Baxter (baxter_eves.val) | AM | AMC | AMC | AMC | AM | AMC | AM | AMC | AMC | AM | AM | AMCD | AM | AM | AM | AMC | AMD | AMC | AM | AMC | - | AMCD | AMC | AM | M | M |
| Dennison (dennison_eves.val) | AM | AMC | AMCD | AMC | AM | AMC | AM | AM | AMD | AM | AM | AMC | AM | AM | AM | AMC | AM | AMC | AM | AMC | - | AMC | AMC | - | M | M |
| Mankato (mankato_eves.val) | AM | AMC | AMC | AMD | AM | AMC | AMC | AMC | AMC | AM | AM | AMC | AM | AMD | AM | AMC | AM | AM | AM | AMC | - | AMC | AM | - | M | M |
| Home (HomeBase) (homebase_eves.val) | C | AMC | AMC | - | - | AMC | - | AMC | - | - | - | - | AMC | AM | - | AMC | - | AM | AMC | AMC | - | - | - | - | - | M |
| Welch (welch_eves.val) | A | - | - | - | A | A | - | - | - | - | - | - | A | A | A | A | - | - | - | - | - | - | - | - | - | - |

### Anoka — `COMMON.RES/anoka_eves.val`
- Quick Race / Action (arcade, 0x12F): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Knock-Out, Wrangling
- Split-screen multiplayer (multi, 0x131): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Knock-Out, Wrangling, Soccer Match, Capture the Flag, Battle
- Career Eves (career, 0x130): Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Knock-Out, Wrangling
- Challenges (challenge, 0x133): Whip Around Race, Knock-Out
- Eve sections: `Anoka` mode=(none→arcade) contests $0006$contest..$0027$contest; `Whip Around Race` mode=challenge contests $0028$contest..$0028$contest; `Push Off` mode=challenge contests $0029$contest..$0029$contest; `Anoka` mode=multi contests $0046$contest..$0070$contest; `Anoka Anarchy` mode=career contests $0031$contest..$0035$contest; `Anoka T-Bone Royale` mode=career contests $0037$contest..$0045$contest

### Hastings — `COMMON.RES/hastings_eves.val`
- Quick Race / Action (arcade, 0x12F): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling
- Split-screen multiplayer (multi, 0x131): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling, Capture the Flag, Battle
- Career Eves (career, 0x130): Jump Race, Point-To-Point Race, Shortcut Race, Whip Around Race, Figure-8 Jump Race, Red Rover, Demolition Derby, Push-Off, Wrangling
- Challenges (challenge, 0x133): none
- Eve sections: `Hastings` mode=(none→arcade) contests $0004$contest..$0025$contest; `Hastings` mode=multi contests $0039$contest..$0062$contest; `Hastings Hell on Wheels` mode=career contests $0027$contest..$0030$contest; `Havoc at Hastings` mode=career contests $0032$contest..$0038$contest

### Hampton (Bemidji) — `COMMON.RES/bemidji_eves.val`
- Quick Race / Action (arcade, 0x12F): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling, Soccer Match
- Split-screen multiplayer (multi, 0x131): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Knock-Out, Wrangling, Soccer Match, Capture the Flag, Battle
- Career Eves (career, 0x130): Jump Race, Point-To-Point Race, Suicide Race, Whip Around Race, Flagpole Race, Figure-8, Figure-8 Jump Race, Red Rover, Demolition Derby, Push-Off
- Challenges (challenge, 0x133): Suicide Race, Wrangling, Soccer Match
- Eve sections: `Hampton` mode=(none→arcade) contests $0005$contest..$0027$contest; `Suicide Race` mode=challenge contests $0032$contest..$0032$contest; `Soccer` mode=challenge contests $0033$contest..$0033$contest; `Wrangling` mode=challenge contests $0034$contest..$0034$contest; `Hampton` mode=multi contests $0048$contest..$0072$contest; `Crunch Time at Hampton` mode=career contests $0036$contest..$0039$contest; `Hampton Battles` mode=career contests $0041$contest..$0047$contest

### Woodly (Afton) — `COMMON.RES/afton_eves.val`
- Quick Race / Action (arcade, 0x12F): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Knock-Out, Push-Off, Wrangling
- Split-screen multiplayer (multi, 0x131): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Knock-Out, Push-Off, Wrangling, Capture the Flag, Battle
- Career Eves (career, 0x130): Jump Race, Point-To-Point Race, Shortcut Race, Figure-8 Jump Race, Gauntlet, Knock-Out, Push-Off, Wrangling
- Challenges (challenge, 0x133): Jump Race, Chain Race, Red Rover, Demolition Derby
- Eve sections: `Woodly` mode=(none→arcade) contests $0003$contest..$0025$contest; `No Rules Race` mode=challenge contests $0026$contest..$0026$contest; `Chain Race` mode=challenge contests $0027$contest..$0027$contest; `Demolition Derby` mode=challenge contests $0028$contest..$0028$contest; `Red Rover` mode=challenge contests $0029$contest..$0029$contest; `Woodly` mode=multi contests $0041$contest..$0065$contest; `Woodly Crash Test` mode=career contests $0031$contest..$0033$contest; `Woodly Apocalypse` mode=career contests $0035$contest..$0040$contest

### Ashland (Springfield) — `COMMON.RES/springfield_eves.val`
- Quick Race / Action (arcade, 0x12F): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling
- Split-screen multiplayer (multi, 0x131): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling, Capture the Flag, Battle
- Career Eves (career, 0x130): Jump Race, Point-To-Point Race, Shortcut Race, Suicide Race, Whip Around Race, Figure-8 Jump Race, Red Rover, Push-Off
- Challenges (challenge, 0x133): Jump Race, Red Rover
- Eve sections: `Ashland` mode=(none→arcade) contests $0003$contest..$0024$contest; `No Rules Race` mode=challenge contests $0025$contest..$0025$contest; `Red Rover` mode=challenge contests $0026$contest..$0026$contest; `Ashland` mode=multi contests $0045$contest..$0068$contest; `Ashland Smackfest` mode=career contests $0035$contest..$0037$contest; `Ashland Speedfest` mode=career contests $0039$contest..$0044$contest

### Dundas — `COMMON.RES/dundas_eves.val`
- Quick Race / Action (arcade, 0x12F): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling
- Split-screen multiplayer (multi, 0x131): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling, Capture the Flag, Battle
- Career Eves (career, 0x130): Jump Race, Point-To-Point Race, Shortcut Race, Whip Around Race, Flagpole Race, Figure-8, Figure-8 Jump Race, Gauntlet, Red Rover, Demolition Derby, Push-Off
- Challenges (challenge, 0x133): Suicide Race, Figure-8, Figure-8 Jump Race
- Eve sections: `Dundas` mode=(none→arcade) contests $0004$contest..$0025$contest; `Suicide Surprise` mode=challenge contests $0026$contest..$0026$contest; `Figure 8 Jump Race` mode=challenge contests $0027$contest..$0027$contest; `Figure 8 Bus Race` mode=challenge contests $0028$contest..$0028$contest; `Dundas` mode=multi contests $0044$contest..$0067$contest; `Destruction at Dundas` mode=career contests $0030$contest..$0034$contest; `Dundas Rust and Bust` mode=career contests $0036$contest..$0043$contest

### Gilroy — `COMMON.RES/gilroy_eves.val`
- Quick Race / Action (arcade, 0x12F): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling
- Split-screen multiplayer (multi, 0x131): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling, Capture the Flag, Battle
- Career Eves (career, 0x130): Jump Race, Shortcut Race, Suicide Race, Flagpole Race, Figure-8 Jump Race, Gauntlet, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling
- Challenges (challenge, 0x133): Flagpole Race, Figure-8 Jump Race, Trailer Race, Gauntlet
- Eve sections: `Gilroy` mode=(none→arcade) contests $0003$contest..$0024$contest; `Flagpole Race` mode=challenge contests $0025$contest..$0025$contest; `Figure 8 Jump Race` mode=challenge contests $0026$contest..$0026$contest; `Trailer Derby` mode=challenge contests $0027$contest..$0027$contest; `Flagpole Race` mode=challenge contests $0028$contest..$0028$contest; `The Gauntlet` mode=challenge contests $0029$contest..$0029$contest; `The Gauntlet` mode=challenge contests $0030$contest..$0030$contest; `Gilroy` mode=multi contests $0048$contest..$0071$contest; `Gilroy Blood and Guts` mode=career contests $0032$contest..$0037$contest; `Gilroy Smash and Pass` mode=career contests $0039$contest..$0047$contest

### Eagan — `COMMON.RES/eagan_eves.val`
- Quick Race / Action (arcade, 0x12F): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling, Soccer Match
- Split-screen multiplayer (multi, 0x131): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling, Soccer Match, Capture the Flag, Battle
- Career Eves (career, 0x130): Jump Race, Shortcut Race, Suicide Race, Whip Around Race, Figure-8, Figure-8 Jump Race, Gauntlet, Demolition Derby, Push-Off
- Challenges (challenge, 0x133): Shortcut Race, Demolition Derby
- Eve sections: `Eagan` mode=(none→arcade) contests $0004$contest..$0027$contest; `Demolition Derby` mode=challenge contests $0033$contest..$0033$contest; `Shortcut Race` mode=challenge contests $0034$contest..$0034$contest; `Eagan` mode=multi contests $0048$contest..$0072$contest; `Eagan County Derby` mode=career contests $0036$contest..$0039$contest; `Eagan Tri County Derby` mode=career contests $0041$contest..$0047$contest

### Kenyon — `COMMON.RES/kenyon_eves.val`
- Quick Race / Action (arcade, 0x12F): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling, Soccer Match
- Split-screen multiplayer (multi, 0x131): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling, Soccer Match, Capture the Flag, Battle
- Career Eves (career, 0x130): Jump Race, Point-To-Point Race, Shortcut Race, Whip Around Race, Flagpole Race, Red Rover, Demolition Derby, Push-Off, Wrangling
- Challenges (challenge, 0x133): School Bus Race
- Eve sections: `Kenyon` mode=(none→arcade) contests $0004$contest..$0026$contest; `School Bus Race` mode=challenge contests $0027$contest..$0027$contest; `Kenyon` mode=multi contests $0042$contest..$0066$contest; `Kenyon Crash Up` mode=career contests $0029$contest..$0033$contest; `Kenyon Hard Knocks` mode=career contests $0035$contest..$0041$contest

### Baxter — `COMMON.RES/baxter_eves.val`
- Quick Race / Action (arcade, 0x12F): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling, Soccer Match
- Split-screen multiplayer (multi, 0x131): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling, Soccer Match, Capture the Flag, Battle
- Career Eves (career, 0x130): Jump Race, Point-To-Point Race, Shortcut Race, Suicide Race, Whip Around Race, Flagpole Race, Figure-8 Jump Race, Gauntlet, Red Rover, Demolition Derby, Push-Off, Wrangling
- Challenges (challenge, 0x133): Figure-8 Jump Race, Detention, Push-Off
- Eve sections: `Baxter` mode=(none→arcade) contests $0003$contest..$0025$contest; `Figure 8 Jump Race` mode=challenge contests $0026$contest..$0026$contest; `Push Off` mode=challenge contests $0027$contest..$0027$contest; `Detention` mode=challenge contests $0028$contest..$0028$contest; `Baxter` mode=multi contests $0046$contest..$0070$contest; `Baxter Bust Up` mode=career contests $0030$contest..$0035$contest; `Baxter Big One` mode=career contests $0037$contest..$0045$contest

### Dennison — `COMMON.RES/dennison_eves.val`
- Quick Race / Action (arcade, 0x12F): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling
- Split-screen multiplayer (multi, 0x131): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling, Capture the Flag, Battle
- Career Eves (career, 0x130): Jump Race, Point-To-Point Race, Shortcut Race, Suicide Race, Figure-8 Jump Race, Gauntlet, Red Rover, Demolition Derby, Push-Off, Wrangling
- Challenges (challenge, 0x133): Point-To-Point Race, Flagpole Race
- Eve sections: `Dennison` mode=(none→arcade) contests $0003$contest..$0024$contest; `Point to Point` mode=challenge contests $0025$contest..$0025$contest; `Flagpole Race` mode=challenge contests $0026$contest..$0026$contest; `Dennison` mode=multi contests $0040$contest..$0063$contest; `Dennison Derby` mode=career contests $0028$contest..$0031$contest; `Dennison Daredevils` mode=career contests $0033$contest..$0039$contest

### Mankato — `COMMON.RES/mankato_eves.val`
- Quick Race / Action (arcade, 0x12F): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling
- Split-screen multiplayer (multi, 0x131): No-Rules Race, Jump Race, Point-To-Point Race, Shortcut Race, Stop-and-Go Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Forward-Backward Race, Figure-8, Figure-8 Jump Race, School Bus Race, Trailer Race, Chain Race, Gauntlet, Detention, Red Rover, Survival, Demolition Derby, Push-Off, Wrangling, Capture the Flag, Battle
- Career Eves (career, 0x130): Jump Race, Point-To-Point Race, Suicide Race, Last Man Race, Whip Around Race, Flagpole Race, Figure-8 Jump Race, Gauntlet, Demolition Derby, Push-Off
- Challenges (challenge, 0x133): Shortcut Race, Trailer Race
- Eve sections: `Mankato` mode=(none→arcade) contests $0003$contest..$0024$contest; `Trailer Derby` mode=challenge contests $0025$contest..$0025$contest; `Shortcut Race` mode=challenge contests $0026$contest..$0026$contest; `Mankato` mode=multi contests $0042$contest..$0065$contest; `Mankato Mayhem` mode=career contests $0028$contest..$0032$contest; `Mankato Madness` mode=career contests $0034$contest..$0041$contest

### Home (HomeBase) — `COMMON.RES/homebase_eves.val`
- Quick Race / Action (arcade, 0x12F): Jump Race, Point-To-Point Race, Suicide Race, Whip Around Race, School Bus Race, Trailer Race, Gauntlet, Red Rover, Survival, Demolition Derby
- Split-screen multiplayer (multi, 0x131): Jump Race, Point-To-Point Race, Suicide Race, Whip Around Race, School Bus Race, Trailer Race, Gauntlet, Red Rover, Survival, Demolition Derby, Battle
- Career Eves (career, 0x130): No-Rules Race, Jump Race, Point-To-Point Race, Suicide Race, Whip Around Race, School Bus Race, Gauntlet, Survival, Demolition Derby
- Challenges (challenge, 0x133): none
- Eve sections: `Home` mode=(none→arcade) hidden=until_career_done contests $0026$contest..$0041$contest; `Home` mode=multi hidden=until_career_done contests $0054$contest..$0069$contest; `Destruction Championship` mode=career contests $0042$contest..$0050$contest; `Homebase` mode=career contests $0051$contest..$0053$contest

### Welch — `COMMON.RES/welch_eves.val`
- Quick Race / Action (arcade, 0x12F): No-Rules Race, Stop-and-Go Race, Suicide Race, School Bus Race, Trailer Race, Chain Race, Gauntlet
- Split-screen multiplayer (multi, 0x131): none
- Career Eves (career, 0x130): none
- Challenges (challenge, 0x133): none
- Eve sections: `Welch` mode=(none→arcade) contests $0001$contest..$0007$contest


### Key facts from the matrix
- **Battle** and **Capture the Flag** (both `max_cars = 2`) exist in retail only in the split-screen (`multi`) Eve, on all 13 tracks except Welch (and Home has Battle but no CTF). No retail Quick Race or Career Eve has Battle or CTF.
- **Soccer Match**: Quick Race on Hampton, Eagan, Kenyon, Baxter; split-screen on those plus Anoka.
- **Knock-Out**: Quick Race on Anoka, Woodly; split-screen on Anoka, Hampton, Woodly. **Push-Off**: every normal track except Anoka; on Hampton it is Quick Race + Career only (its multi Eve swaps it for Knock-Out).
- **Welch**: Quick Race only (no `multi` Eve, not in career_eves.val): No-Rules Race, School Bus Race, Stop-and-Go Race, Suicide Race, Trailer Race, Chain Race, Gauntlet. No Battle, Wrangling, Soccer, Derby, CTF.
- **Home**: Quick Race and split-screen Eves are `hidden = until_career_done`; neither has No-Rules Race (only the Career "Destruction Championship" does). No Battle in Quick Race; Battle in split-screen.
- Hidden test Eves never listed: `test: Empty Track` (eves.val), `test: Welch Dirt` (welch_eves.val), `TEST: Home` (homebase_eves.val). Eves with `mode = none` (never loaded): Hampton Easy, Hampton Make-Your_Own (bemidji), Ashland easy (springfield).
- Contest counts per track Eve can repeat an event (Home's Quick Race has 6 Jump Race and 4 Suicide Race contests). The matrix is by event type; the UI lists contest names, which are event-type names for retail contests (0x1252C0).
- 2026-12-15 `EOD_CATALOG_DUMP` = the **arcade** catalog (refresh at main menu forces Action mode via 0x123958, `src/session_start.cpp:491`) + injected entries in (b). Its Welch row (No-Rules, School Bus, Stop-and-Go, Suicide, Trailer, Chain, Gauntlet) matches the A column exactly, apart from the injected Battle entries.

## (b) Injected / non-retail events
| What | Where | Modes | Notes |
|---|---|---|---|
| "Battle (4 AI)", "Battle (8 AI)" contests | `src/battle_events.cpp:374-452` `append_battles()`, called after 0x1244A8 at `:518-525` | arcade (0x12F) on every visible, non-hidden Eve | Gate: `g_config.sp_battle_mode` (default true, `runtime/core/config.h:154`, ini key `SinglePlayerBattle`). Marked in `variant_ai[]`; `battle_events_ai_for_contest()` (`:465`) != 0 identifies them. Names `:251-254`. |
| "Battle (1v1)", "Battle (4 AI)", "Battle (8 AI)" | same | multi (0x131) | Added on top of the retail multi Battle. |
| Career Battle (4/6/8 AI), one per selected Career Eve | same, `battle_events_career_ai()` (`:353`, windows `:340-349`, hash-picked; ~1 in 5 Eves stays native) | career (0x130) | Non-retail Career contests. |
| Welch Battle | `synthesized_battle_section()` + alternate `battle-alternates/TRACKS/WELCH/c_battle.va0` (header comment `:12-20`) | arcade | Welch has no `c_battle.va0`; first Eve lacking a native Battle section gets a synthesized one. |
| Welch multiplayer Eve | `add_multiplayer_eve("Welch")` `:309-335`, called `:386` | multi | Whole Eve is non-retail; holds only the Battle variants. |
| EmptyTrack Battle (creator maps) | `battle_events_begin_blank_map()` `:479-500` | arcade, transient | Creator-map only; removed by `battle_events_end_blank_map()`. |
| "Battle (1v1, humans only)" catalog alias | `src/session_start.cpp:499-519` (`kHumanBattle`, `session_start.h:158`) | catalog-only, no contest | Pushed onto every track with any Battle-type contest; it reuses the Battle (4 AI) contest in arcade. The blank-creator Track `:480-484` also offers it. |
| "Battle (Free Roam)" template for every track | `src/cooker/cook.cpp:~933-936` | editor/cooker | Also enumerates all non-`$` template sections of `<track>_eves.val` (`:940-960`), e.g. Anoka's `soccer_contest`/`capture_contest` templates, so it lists events that no Quick Race Eve offers. |
| Gameplay mod catalog rewrite (tool) | `tools/build_gameplay_mod.py:150-190` (`--battle-catalog`) | mod pack | Rewrites `<track>_eves.val` in a mod COMMON.RES. This is a mod, not runtime injection. |
| Online default events | `src/netplay_session.cpp:123` `kDefaultEvents` = No-Rules Race, Battle (4 AI), Battle (8 AI) | online | Defaults to injected names. |

Identify retail vs injected at runtime: contest index < the native count before `append_battles` and `battle_events_ai_for_contest(cp)==0` means retail. Simpler: injected ones are exactly the contests whose `variant_ai[index] != 0`.

## (c) UI integration points (per-track filter) and mod override
Data flow: `session_catalog::refresh()` (`src/session_start.cpp:489-528`) → `Track{name, events, event_types, human_battle_contest}` → snapshot `retail_track_events/_types` (`src/netplay_session.cpp:1742-1746`, `runtime/app/game_frontend.h:199-200`) → UI.
- **Catalog source**: refresh reads only the arcade (0x12F) table. There is no captured `multi` list, so the UI cannot currently tell split-screen-only events (Battle, CTF, Anoka Soccer, Hampton Knock-Out) from Quick Race ones. A correct filter needs both lists: either load the multi catalog once (0x124E08 with mode 0x131) during refresh, or have the native catalog builder parse `<track>_eves.val` directly (Eve sections: no `mode` key, or `mode` containing `multi`). It should also apply `hidden` (`until_career_done`) and the 0x12CC40 unlock, which refresh skips (it filters only `test:` names, `:498`). It also must drop injected contests (`battle_events_ai_for_contest`) and the `kHumanBattle` alias (`:507-519`).
- `runtime/ui/frontend.cpp:227-237` `Menu::retail_track_offers(track, event)`: the single per-track predicate. It treats any `Battle*` as satisfying "Battle" and returns true when the catalog is missing. This is where the session kind goes in (SessionKind Solo → A list, SplitScreen/Online → M list).
- `runtime/ui/frontend.cpp:362-392` Mode Browser "RETAIL" list: union over all tracks; `norm()` collapses `Battle (` variants to "Battle" (`:368`) and skips `Battle (1v1, humans only)` (`:374`). Filter per selected track here, or keep the union but grey out events the track does not offer.
- `runtime/ui/frontend.cpp:477` map pick: falls back to `"Battle"` when the event is not offered. Wrong for Welch and for all Quick Race tracks in retail. Fall back to the track's first retail event instead.
- `runtime/ui/frontend.cpp:486-489` party preset pick forces `offline_event_ = "Battle"` (mod-game-type path).
- `runtime/ui/frontend.cpp:493-494` retail mode pick: moves the track to the first track offering it.
- `runtime/ui/frontend.cpp:1986-1995` `play_track` Left/Right cycle: changes track **without** re-validating `offline_event_`. Add the filter here too.
- `runtime/ui/frontend.cpp:1372-1381`: event-type lookup for the rules rows (laps/kills/...).
- Online/custom games: `src/netplay_session.cpp:1307-1317` `battle_event_for_track`, `:1337-1362` `ensure_defaults` (validates against `t->events`), `:1425-1460` host "mode" cycle (lists `t->events` for retail, Battle only on custom maps, presets appended on Battle). This uses the same arcade-derived list, so online currently offers Quick Race events plus injected Battle, not the retail `multi` list.
- `src/ui_online_hub.cpp` (110 lines): settings/unlock toggles only, no event list. `src/netplay_lobby_maps.h`: custom-map mount/transfer; carries `base_arena` only, no event metadata.
- Dares/Challenges: no Unified UI event list found for `mode = challenge` Eves. Ask the owner whether "Dare Mode" maps to retail Challenges.

**Mod-override flags (existing):**
- Custom map: `BrowserItem::is_custom_map` / `Menu::offline_custom_map_` non-empty (`frontend.cpp:317,468-470`); online `LobbyMaps::id` non-empty (`netplay_lobby_maps.h:12`); runtime `eod::vfs::active_map()` (`runtime/vfs/custom_map.h:32`, `CustomMap{base_arena, replace_retail_spawns}`). There is no per-map event list in `CustomMap`/`catalog_cache::CustomMapEntry` (`src/catalog_cache.h:18-23`). Today custom maps are offered Battle only (`netplay_session.cpp:1346-1348,1436-1438`). To let a map declare its modes, add a field such as `std::vector<std::string> events` to `CustomMap`.
- Custom gametype: `BrowserItem::is_custom_mode`, `offline_preset_ == mutator::PRESET_CUSTOM_JSON`; `mutator::GametypeConfig{base_event_type, default_track}` (`src/mutator_schema.h:158-162`); scanned by `catalog_cache::Cache::refresh` (`catalog_cache.h:60-80`). It has no allowed-track list. Built-in party presets: `offline_preset_ != PRESET_STANDARD` (whether these count as "mod game types" is an owner decision).
- Mod pack replacing `<track>_eves.val`: flows through the native loader unchanged, so its Eves are the catalog. Detected by `Profile::track()` in `src/arcade_mod_badges.cpp:108-113` (compares the EOD_MOD_DIR COMMON.RES member with retail). This is the existing "modded track" flag and the natural override signal: if the eves.val changed, trust the loaded table.

## Reproduce
Scratch decoder: `/private/tmp/claude-501/s/683683148570/scratchpad/eves.py` (uses tools/mod_package.retail_member + tools/valt.parse_binary_valt, resolves `[x] : parent` inheritance incl. `@contest`), raw per-Eve output `eves.txt`, JSON `eves.json`, matrix generator `matrix.py`.
