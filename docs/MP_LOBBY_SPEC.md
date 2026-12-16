# MP lobby UI spec (agent-only)
Scope: online UI + connect/join/host/leave flows ON THE EXISTING TRANSPORT. Frozen (do not rewrite): GarageRelay (`src/netplay_relay.*`, `tools/garage_relay.py`), join-code rendezvous (`src/netplay_online_wire.h`), BEP15 trackers (`src/netplay_online.cpp:43`), STUN/NAT-PMP/PCP/UPnP/hole punch, LAN beacon, netplay_link. No master server. Theme: keep current amber/industrial (16.png/17.webp); Gemini mockups 18/19.webp are layout hints only.
Invariants: 1–128 cars (`battle_layout::kMaxCars`, `kMaxPlayers`), humans+AI <= 128; 1–4 local players per machine; per-track retail mode filter (`src/netplay_lobby_maps.h`); full pad navigation, no time-limited input; every exit lands in Unified UI MULTIPLAYER tab, never a legacy menu.

## 1. Audit (verified against working tree 2026-12-16, HEAD a887366 + dirty)
UI `runtime/ui/frontend.cpp` (2740 lines); `Menu::rows_online` starts :1561.
- Pre-connect: HOST GAME :1642; JOIN BY CODE (5 chars) :1643; FRIENDS HOSTING NOW `crew:<addr>` :1680; GAMES ON YOUR NETWORK `lan:<addr>` :1685; JOIN BY ADDRESS :1719; REMOTE CAR SMOOTHING :1723 (dup of Settings :1037); SCREEN NAME :1728 (dup of Settings :1033).
- Connect/fail dialog ~:1583-1607: CANCEL, RESTART AND REJOIN :1600 (`can_match_content`), RETRY/REJOIN, BACK.
- Lobby: CONNECTION :1610; YOUR GARAGE CODE :1621 (also banner `frontend_draw.cpp:1212` -> code shown 2-3x, see 17.webp); PLAYERS states NEXT EVENT/IN RACE/SYNCING MAP/READY/NOT READY :1626-1638; INTERNET LINK :1640; READY toggle (guest only) :1648, cmd :1934/:2339; 2P SPLIT-SCREEN ONLINE (PAD 2) :1661 (P2 only); BACK TO LOBBY (host) :1665; RETURN TO LOBBY/withdraw :1669; CLOSE/LEAVE LOBBY/LEAVE PARTY :1672; MAP :1691/:1694; BROWSE CARS :1701; CUSTOMIZE/VIEW HOST RULES :1703 (drawer :1410/:1429); START EVENT :1710; GAME CONTENT :1733; VOICE :1738; MANAGE PLAYERS + REMOVE w/ confirm :1755-1759, handler :2334.
- Pause quick menu: NEXT ROUND :1545, BACK TO ONLINE LOBBY :1546.
- Banner `frontend_draw.cpp:1215` "CREW: n ONLINE | LAN: n ROOMS".
Backend `src/netplay_session.cpp`:
- Peer `ping_ms` :362, measured :2731 (echo RTT, connected peers only); roster snapshot :1484.
- `LanEntry{addr,name,players,seen}` :377, map :493; beacon 1 s :3513 (payload: protocol, port, name<=16, player count).
- Capacity `host_capacity`/`lobby_capacity` = kMaxPlayers :405/:433, adjust :1397; roster slots :1861-1865.
- AI: option row :1674 uses `LobbyInvariants::kMaxExplicitAiBots` + FILL TO MAX; header comment `src/netplay_session.h:52` "0..15" is STALE (fix comment when touching).
- `local_split_p2` :483 (env `EOD_NETPLAY_SPLIT_P2`, violates zero-CLI rule), toggle :2365.
- Kick: `Command::Kind::Kick` :2427/:2430. No ban, lock, password, host transfer.
- Host leave: guest error "The host closed the game." :2877 -> session ends. No migration.
- Relay: `tools/garage_relay.py` LEASE 30 s :15, MAX_ROOMS 1024 :17, MAX_PLAYERS 128 :18; client `presence()` `src/netplay_relay.h:36` returns only a player count for a crew secret.
- Code alphabet `src/netplay_online_wire.h:81` (31 chars, no look-alikes).
- Mod transfer caps `src/netplay_map_transfer.h:14-15` (16 MB relay / 64 MB direct).
- Voice only; no text chat.

## 2. Reference behaviour (cited)
- Steam lobbies: owner-only lobby metadata, member data; filters string/numeric/near/open-slots/distance; full lobbies excluded by default; sorted by geographic DISTANCE, not ping; up to 250 members; lobby destroyed when empty. https://partner.steamgames.com/doc/features/multiplayer/matchmaking ; distance filter set per request https://partner.steamgames.com/doc/api/ISteamMatchmaking
- EOS lobbies support owner (host) transfer: https://dev.epicgames.com/documentation/unreal-engine/lobbies-interface-in-unreal-engine
- Wreckfest 2 server browser: up to 400 servers, non-full first, sort by geographic location "we don't use ping for privacy", Server Info screen on select (preview-before-join), favourites, password servers, Steam invites, ban from player list. Press: https://www.motorsport-total.com/news/wreckfest-2-erstes-umfangreiches-update-der-early-access-version-25040604 ; https://twistedvoxel.com/wreckfest-2-content-update-4-patch-1-boosts-stability-adds-new-multiplayer-tools-and-visual-fixes/ (403 on fetch; summary from search index) ; https://traxion.gg/wreckfest-2-update-adds-cars-tracks-and-multiplayer-invites/
- Wreckfest (1) added multiplayer event voting + player-hosted public servers: https://www.operationsports.com/new-wreckfest-patch-adds-2-new-tracks-multiplayer-event-voting-player-hosted-public-servers-much-more (title only; body 403).
- GT7: Lobby -> Create Room; room settings in blocks (Room Mode, Room Name, race, time, weather). https://gran-turismo.com/gb/gt7/manual/multiplayer/03 ; press says no room ID in GT7 (vs GT Sport) https://traxion.gg/a-guide-to-gran-turismo-7s-online-lobbies
- Forza Motorsport (2023): host invites up to 31 others into private lobby, then sets track/cars/settings https://forza.net/news/forza-motorsport-multiplayer ; host change of settings during practice/quali returns players to HQ https://support.forza.net/hc/en-us/articles/21463644523283 ; host leave -> random player becomes host (forum, unofficial) https://forums.forza.net/t/a-few-questions-on-private-lobby/780181
- Forza Horizon 5: convoy (party) up to 12 incl. cross-play: https://support.forza.net/hc/en-us/articles/40597413296147-How-to-Enable-Cross-Play-with-Friends-on-Forza-Horizon-5
- Rocket League private match: Create/Join Private Match, joinable by Name + Password; cross-platform; split-screen online needs one controller per local player. https://www.epicgames.com/help/c-202300000001622/a202300000016302 ; https://www.epicgames.com/help/c-37599050/c-32343914/a13381289
- ACC: public MP = community or official Kunos servers; Safety Rating gates https://support.505games.com/support/solutions/articles/150000147225 ; https://support.505games.com/support/solutions/articles/150000147226-does-assetto-corsa-competizione-have-anything-in-place-to-ensure-clean-racing-online-
- iRacing hosted: optional password; description visible to all even when passworded; Watch button to spectate. https://support.iracing.com/support/solutions/articles/31000159166-how-to-set-up-a-hosted-session ; https://support.iracing.com/support/solutions/articles/31000133497
- F1 25: host changing car category affected others' livery tab (host-driven lobby settings propagate live) https://www.ea.com/games/f1/f1-25/news/f1-25-patch-notes-v111 ; invitational lobby licence-level gate https://www.ea.com/nb/games/f1/f1-25/news/f1-25-patch-notes-v104 ; lobby voice guide (accessibility) https://www.ea.com/ko-kr/able/resources/f1-24
- Xbox XR-074: show a clear error on loss of connectivity during online MP; none in local modes; tell user if dropped from session after resume. https://learn.microsoft.com/en-us/gaming/gdk/_content/gc/policies/xr/xr074 ; XR-067 transient host loss should not tear down session https://devdocs.xbox.com/publishing/certification/xr/xr-067.md
- Accessibility: Xbox Accessibility Guidelines https://learn.microsoft.com/gaming/accessibility/guidelines ; https://gameaccessibilityguidelines.com
Derived rules: ping/region in public lists is optional across industry (WF2 uses geo not ping); preview-before-join is standard (WF2 Server Info, iRacing description); password orthogonal to visibility (RL, iRacing); settings host-owned and live-propagated (Steam, F1).

## 3. State machine (UI layer; transport states unchanged)
```
HUB_MP_BROWSE --host--> HOSTING_OPEN --(open ok)--> LOBBY(host)
HUB_MP_BROWSE --code|crew|lan|addr--> CONNECTING --ok--> PREVIEW? --join--> LOBBY(guest)
CONNECTING --err{NotFound,Full,Version,Content,Timeout,Kicked}--> JOIN_ERROR --retry|back--> CONNECTING|HUB_MP_BROWSE
JOIN_ERROR(Content) --RESTART AND REJOIN--> (relaunch eod.exe w/ matched profile) -> CONNECTING
LOBBY --host START (all ready or host override)--> LOADING --> RACING
LOADING --host CANCEL START--> LOBBY
RACING --finish|host END RACE--> RESULTS --(timer or confirm)--> LOBBY
RACING --guest withdraw--> LOBBY(spectating-wait, NEXT EVENT)
LOBBY/LOADING/RACING --guest leave--> HUB_MP_BROWSE
any --host leave|host lost--> HOST_LOST toast "The host closed the game." --> HUB_MP_BROWSE (no migration: transport frozen)
any --local net loss--> NET_LOST toast (XR-074) --> HUB_MP_BROWSE
any --hard reset (UI resilience)--> HUB_MP_BROWSE
LATE JOIN: guest connecting while RACING -> LOBBY with state NEXT EVENT (existing :1626)
```
Invariants: no state reaches a legacy retail menu; RESULTS is the unified results screen (a887366), not retail post-race; local players P2–P4 leave with P1.

## 4. Screens
### 4a Browse (replaces pre-connect rows :1642-1728)
Layout: left list panel, right preview panel (reuse map card + RULES SUMMARY from 17.webp). Top: HOST GAME, JOIN BY CODE (both pinned). Tabs (bumpers LB/RB): FRIENDS | LOCAL NETWORK.
- KEEP: HOST :1642, JOIN BY CODE :1643, crew rows :1680, lan rows :1685, JOIN BY ADDRESS :1719 (move into tab footer "DIRECT ADDRESS").
- DELETE from online: SCREEN NAME :1728, REMOTE CAR SMOOTHING :1723 (live in Settings :1033/:1037).
- CHANGE: crew/lan row shows name + players count (only fields available: `LanEntry` :377, relay `presence()` count). Preview panel for crew/lan shows only name+count; full rules shown after CONNECTING (no pre-join metadata in beacon).
- ADD: empty-state text per tab; on-screen keyboard for code entry (pad); banner `frontend_draw.cpp:1215` counts move into tab labels.
### 4b Connecting / Join error (:1583-1607)
- KEEP CANCEL, RETRY, RESTART AND REJOIN, BACK.
- ADD typed messages: NOT FOUND (code expired/typo), FULL (`lobby_capacity`), VERSION MISMATCH, CONTENT MISMATCH (lists missing packs; offers download if < cap :14-15), REMOVED BY HOST, TIMED OUT. Only add a type if transport already reports it; else map to generic "COULD NOT CONNECT" (audit each in session error paths first).
### 4c Lobby (17.webp layout kept: left settings, centre map card/rules, right roster)
Left column, two tabs LOBBY | RACE RULES (rules = existing drawer :1410).
- DELETE: YOUR GARAGE CODE row :1621 (keep banner :1212 only, add COPY + HIDE for streamers); CONNECTION row :1610 and INTERNET LINK :1640 merge into banner status chip.
- CHANGE: 2P SPLIT-SCREEN toggle :1661 -> per-slot "P2/P3/P4 PRESS START TO JOIN" in roster; remove `EOD_NETPLAY_SPLIT_P2` env :483. Host START :1710 pinned bottom; guest READY :1648 pinned bottom. AI BOTS :1674 shows "AI n  | TOTAL humans+AI / 128" and clamps sum.
- KEEP: MAP :1691 (retail per-track filter), MAX PLAYERS, LAPS, BROWSE CARS :1701, GAME CONTENT :1733, VOICE :1738, MANAGE PLAYERS/REMOVE+confirm :1755.
- ADD (host, UI + session flags only, no transport change): LOCK ROOM (reject new joins at admission; reuse Full error path), LATE JOIN ON/OFF (admission gate during RACING). Both need a host-side admission check in netplay_session; no new packets unless audit proves needed.
Right roster: humans with slot, name, car, ping (`ping_ms`, real), READY/NOT READY/NEXT EVENT/SYNCING MAP; then one summary row "AI DRIVERS n" (not 100 bot lines; current 17.webp lists 26 + "+102 MORE"). Selecting a human (host) -> REMOVE / MUTE.
### 4d In-race pause (:1545-1546)
KEEP NEXT ROUND, BACK TO ONLINE LOBBY (host); guest: RETURN TO LOBBY (withdraw), LEAVE.
### 4e Results -> Lobby
After results return everyone to LOBBY with previous settings; host gets REMATCH (same settings, 1 press) and CHANGE MAP. No voting (owner question).

## 5. Mockup critique (18/19.webp vs current transport)
FAKE (no data source; do not build): PUBLIC tab + counts (no master list; trackers/relay are keyed by a known code/secret, cannot enumerate); PING column in browser (ping exists only for connected peers :2731; no pre-join probe); REGION ("AU-SYD") (relay has fixed endpoint, no geo); QUEUE; SPECTATE / SPECTATORS 0/8 (no spectator mode); FAVORITES (no persistent server id; codes are per-session); "LAP 3/5", "QUALIFYING 04:12", "+14 AI" sub-lines in list (LAN beacon carries only name+count :3513); MODS: filter / MOD badge in list (content hash only known after connect); HIDE LOCKED (no lock flag in beacon); VISIBILITY PUBLIC (nothing to publish to); PASSWORD (garage code already is the secret; a password would need a new admission packet -> owner question); PRESETS LOAD/SAVE (new storage; low value); CHAT/TAB (no text chat yet; CLAUDE.md wants it -> separate slice, needs a message type).
REAL (data exists): crew + LAN lists, player counts, host name, roster ping, ready states, garage code + COPY, map card + rules summary, change car, kick, P1–P4 badges (local), AI count, mode/map.
Mockup errors: MAX HUMANS 32 + AI 96 must show the 128 sum clamp; "ENTER EDIT/C/TAB/ESC" hints are keyboard-only -> hint bar must swap to pad glyphs on pad input; LOBBY NAME absent from current data (use host screen name); MODE filter must follow retail per-track eligibility; Detention/Wrangling/Red Rover/Dare must be listable.

## 6. Vertical slices (each: rebuild build/eod.exe, real keyboard/pad input only, no start/quit shortcuts)
1. Browse screen (4a): tabs, pinned HOST/CODE, delete dup rows. Test: pad-only reach every row; join LAN host and crew host; code entry via pad keyboard.
2. Typed join errors (4b). Test: wrong code -> NOT FOUND; join full 32-cap lobby -> FULL; mismatched content -> RESTART AND REJOIN path ends in lobby.
3. Lobby restructure (4c) + single code + roster AI summary + 128 sum clamp. Test: host 32, 64, 128 cars on 3 rotating non-Anoka tracks with rotating modes (e.g. race / derby / Battle Royale / Detention), never Anoka twice in a row.
4. Local P2–P4 online (replace :1661/:483). Test: 2, 3, 4 local pads on guest machine + host; seats freed on leave; total stays <=128.
5. Lock room + late-join toggle (host admission). Test: locked -> joiner gets FULL/LOCKED; late join off -> joiner waits/rejected per setting.
6. Host leave / net loss routing (section 3). Test: host quits mid-race at 64 cars -> every guest lands in MULTIPLAYER browse with toast within 5 s, no legacy screen; guest pulls cable -> NET_LOST toast; Unified UI hard reset during LOADING returns to hub.
7. Results -> lobby + REMATCH. Test: finish race at 128 cars, all clients back in LOBBY with settings kept; REMATCH starts next event.
8. Text chat (only if owner approves new message type over existing session channel).
Every slice: verify every transition (launch, start, pause/quit, finish, leave, settings) shows zero legacy menus; `git status --short` clean.

## 7. Owner questions (defaults)
- Password on top of garage code? [No; code is the secret, add LOCK ROOM instead.]
- Public browser needs a listing service = new backend, out of scope by "keep connection layer". [Skip; FRIENDS + LAN + CODE only.]
- Host migration? [No; host leave ends session, return to hub.]
- Next-race voting? [No; host REMATCH/CHANGE MAP.]
- Spectate? [No; late joiners wait as NEXT EVENT.]
- Text chat in this pass? [Yes, lobby only, slice 8, if it fits the existing session channel.]
- Ready-up enforced? [Host may start with unready players after confirm prompt.]
- Kick = session ban for that identity until lobby closes? [Yes.]
- Show garage code by default or hidden (streamers)? [Shown, HIDE toggle.]
