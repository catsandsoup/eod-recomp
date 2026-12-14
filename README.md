# Test Drive: Eve of Destruction — Native PC & Mac Remaster

**A native x64/ARM64 static recompilation and modern remaster of the 2004 demolition derby classic (*SLUS_209.10*), with online multiplayer.**

[**Download the remaster (Windows x64 & macOS)**](https://github.com/catsandsoup/eod-recomp/releases)

> For a test build, select the entry marked **Pre-release** on the Releases page and download its player archive under **Assets**.

![A yellow school bus leans into Mankato’s banked turn alongside the field](docs/img/gallery/eod-mankato-bus.jpg)

*A school bus joins the rolling start at Mankato. The new Mankato and Career screenshots were captured in a macOS development build with the Modern look at 6× internal resolution.*

<details>
<summary>Earlier remaster gameplay</summary>

![6x internal resolution native Vulkan gameplay with cow-painted school bus and live mesh deformation](docs/img/world_editor/remaster_6x_gameplay.jpg)

*Native 6× internal resolution Vulkan rendering with hardware-decoded VIF meshes, unthrottled LODs, live vertex deformation, and zero PS2 debris caps.*

</details>

---

## Highlights at a Glance

| Pillar | What It Delivers |
|---|---|
| **Native Static Recompilation** | Compiled ahead of time from PS2 MIPS R5900 (`SLUS_209.10`) + VU1 microcode into native **Windows x64 (Vulkan)** and **Apple Silicon macOS (Metal / MoltenVK)** executables — not running inside a traditional emulator. |
| **Instant Classic PS2 ↔ Modern Toggle (`F9`)** | Switch live mid-race between **1:1 Classic PS2** fidelity and the **Modern Native Plume Renderer** with **1×–8×+ internal resolution**, true widescreen (`16:9` / `21:9`) or `4:3`, unthrottled car & world LOD at any distance, and removed PS2 object/debris caps. |
| **Full Track, Collision & AI Modding** | Sculpt and scale ramps/structures (`track.grf` VIF + `SCOL` drivable terrain collision), flatten 16 m invisible walls (`SOBL`), scatter all 37 retail vehicles & wrecks, redraw `ILIN` AI racing lines, and invent custom game modes (**Free Roam**, **Tag**, **Cat & Mouse**, **Fat Kid / Juggernaut**). |
| **Online Netplay & Split-Screen** | Deterministic rollback/state-sync online lobbies with Garage Codes, up to 16-player room limits, voice chat, content-manifest verification, and hot-plug 2-player local split screen. |
| **1-Click Retail `.ISO` Onboarding & Legal `.eodmod` Sharing** | Point `eod.exe` at your North American PS2 `SLUS_209.10` `.ISO` once on first launch. All mods package as **delta-only `.eodmod` archives** containing zero copyrighted retail assets. |

---

## World Editor

The World Editor is being rebuilt in C++ inside `eod` itself, on the same renderer as the game, with Play-In-Editor running in the same process. The old Python editor has been removed.

## Native PC & Mac Remaster Features

![Two cars collide under the floodlights during a night demolition derby](docs/img/night-battle-demolition-derby.jpg)

### Play Your Way

* **Native PC and Mac applications.** Statically recompiled from the PS2 binary into native x64 / ARM64 machine code with a custom Vulkan / Metal rendering backend.
* **Instant Classic ↔ Modern Toggle (`F9`).** Press **`F9`** at any time to compare authentic PS2 software-style presentation against the high-resolution Modern Native Plume Renderer (`1×` to `8×+` internal resolution, anisotropic filtering, unthrottled draw distance & highest-LOD vehicles across the entire arena, and expanded particle/debris budgets).
* **Controller first.** Xbox, DualShock, and DualSense controllers work out of the box with analog triggers for gas and brake. Keyboard and mouse work seamlessly too.
* **Hot-plug 2-player split screen.** Plug in a second controller whenever you like and jump into 2-player split-screen action.
* **Widescreen and higher resolutions.** Play in original `4:3` framing or true `16:9` / ultrawide widescreen with edge-anchored HUD elements.
* **1-Click Standalone `.ISO` Setup.** No external extractor scripts needed — select your North American `SLUS_209.10` `.ISO` on first launch and the game extracts and verifies `DATA/` automatically.

### Battle Mode Everywhere

![Two-player split screen battle against eight AI cars on a Test Drive: Eve of Destruction dirt map](docs/img/2-player-split-screen-battle.jpg)

* **Battle on every map.** Pick 4 AI or 8 AI opponents with mixed car classes on any track.
* **Battle for two.** 2-player split screen offers 1v1, 4 AI, and 8 AI demolition battles.
* **Battle events in Career.** Fresh Battle events appear directly in the Career event list.
* **Every rival has a name.** Take out an AI driver — or get wrecked yourself — and the HUD announces exactly who did it.

![Battle message reading "You were killed by Kevin Valinski."](docs/img/battle-kill-message-named-rival.jpg)

![A school bus T-bones the Phantom under a floodlit suspension bridge in an 8-AI night battle](docs/img/school-bus-battle-floodlit-bridge.jpg)

![Battle event list showing 1v1, 4 AI and 8 AI battles on the Woodly demolition map](docs/img/battle-event-list.jpg)

### Bonus Cars & NASCAR Imports

* **The Phantom.** A mean, black-and-white custom demolition machine.
* **NASCAR Stock Cars (*Dirt to Daytona* imports).** Take Cup-style racers through the mud — they crumple, shed bumpers and panels, and cast proper dynamic shadows just like the original roster.
* **Special vehicles in Career.** The School Bus, Hearse, Ambulance, Taxi, Mail Van, and Police Car are stocked at the Career car dealer and eligible for Career events.

![The bonus #24 NASCAR stock car trading paint with a station wagon in a night battle](docs/img/nascar-stock-car-night-battle.jpg)
![The bonus Phantom car lining up at the start of a race](docs/img/phantom-bonus-car.jpg)

### Career, Wide Open

![A weathered car heads down a fenced country road in Career free roam](docs/img/gallery/eod-career-free-roam.jpg)

*Heading down a country road in Career free roam.*

* **Every shop and event open from day one.** Upgrades, Time Challenges, the Highway, Troy's Place, and all 25 Eves are open right away.
* **The dealer sells every car.** Every visit to the auto shop brings in a fresh lineup until you've seen the entire roster — including the Phantom, NASCAR stock cars, and all six special vehicles — with 100% trade-in refunds so you can experiment freely.
* **Never broke, never locked out.** Career cash stays topped up to at least $10,000 in free roam while winnings still add on top, and your rank stays at **1st** without ending the Career.
* **Killable challengers.** Highway and Malt Shop challengers in Career free roam no longer stop taking damage at 90% — you can wreck them outright. Every Career unlock can be toggled live in the **Mods** tab.

### A Modern In-Game Menu Styled Like the Original

Press **Start + Select** on a controller (or **`F1`** / **`Cmd+,`** on a keyboard) at any time to open the in-game overlay menu. Tabs for **Graphics, Mods, Settings, Inputs, and Online** let you adjust render scale, aspect ratio, active mods, and soundtrack tracks without leaving your race.

![In-game menu Graphics tab with render scale, aspect ratio and fullscreen options](docs/img/in-game-menu-graphics.jpg)

### Online Multiplayer Racing & Derbies

The host picks the track and event. Each driver chooses a car and paint, sees their friends' choices in real time, and marks Ready. End Race returns the party to the Online lobby, where the same Garage Code and roster are waiting for the next rematch.

![Trading paint under the lights at Anoka](docs/img/online-anoka-race.jpg)

* **Controller-friendly lobby.** D-pad navigation, shoulder-button tabs, Cross/A to select, and Circle/B to go back.
* **Garage Codes & LAN discovery.** Host an internet game, join by a short Garage Code, or pick a LAN session automatically.
* **Lobby & rule controls.** Room limits up to 16 players, shared host rules (turbo, Chicken Fight, invincibility, durability, manual recovery), automatic content-manifest verification for installed mods, and built-in push-to-talk / mute / deafen voice controls.

![Choose the next race together with your Garage Code and friends in view](docs/img/online-rematch-lobby.jpg)

![Moth car selection in the 1.0 online lobby](docs/img/online-car-picker-1.0.jpg)

### Your Own Custom Soundtrack

Drop your own **MP3, AAC, FLAC, or WAV** files into your custom music folder and they play alongside the original soundtrack, complete with in-game song toggles in the **Mods** tab and independent **Music Volume** control.

![Mods tab of the in-game menu showing custom music and bonus content toggles](docs/img/in-game-menu-mods-custom-music.jpg)

![Night race on a floodlit dirt oval in Test Drive: Eve of Destruction](docs/img/night-race-dirt-oval.jpg)

---

## Getting Started (Players & Modders)

### Playing the Game

1. **Download the release.** Choose the version you want and unzip its [Windows x64 or macOS player archive](https://github.com/catsandsoup/eod-recomp/releases).
2. **Launch the game.** Run **`eod.exe`** on Windows or **`Eve of Destruction.app`** on macOS.
3. **Select your retail PS2 `.ISO`.** Point the first-launch prompt at your North American *Test Drive: Eve of Destruction* (`SLUS_209.10`) `.ISO`. The game extracts and verifies `DATA/` automatically and remembers your installation.
4. **Drive!** Press **`F1`** (or **Start + Select**) for the in-game remaster menu, and **`F9`** to toggle between Classic PS2 and Modern high-resolution rendering.

**Updating an existing installation.** Close the game and unzip the new release into a fresh folder. Start that folder’s `eod.exe` (Windows) or `Eve of Destruction.app` (Mac). `eodsetup.exe` opens Windows settings. Press **F1** in the running game to check the version in the remaster menu header. If a shortcut still opens the older build, point it at the newly extracted game.

---

## Frequently Asked Questions

**Is this an emulator?**
No. The PS2 Emotion Engine MIPS R5900 executable (`SLUS_209.10`) and VU1 microcode programs have been statically translated ahead of time into native C++ / x64 / ARM64 code paired with a native Vulkan / Metal renderer and HLE runtime.

**Does this repository or release include the game's retail assets?**
No. **Zero retail game data (`DATA/`, `.TRK`, `.CAR`, `.RES`, or `.ISO`) is included or redistributed.** You must supply your own legally obtained North American PS2 copy (`SLUS_209.10`). All exported `.eodmod` packages are delta-only overlays.

**Which platforms are supported?**
The game runs natively on **Windows 10/11 x64** (Vulkan) and **Apple Silicon macOS** (Metal via MoltenVK).

---

## Legal, Credits & Licences

This is an unofficial fan restoration and research project. It is **not affiliated with or endorsed by Atari, Monster Games, or the owners of any trademarks** mentioned here. *Test Drive: Eve of Destruction* and all related names belong to their respective owners.

**No copyrighted game data is included.** You must own the retail game to use this software.

### Credits

* Builds upon the foundational static recompilation work of [eod-recomp by pareidolico](https://github.com/pareidolico/eod-recomp), inspired by N64Recomp and Zelda64Recomp.
* Expanded into a multiplatform Windows x64 & macOS remaster featuring the Native Plume Renderer, deterministic online netplay, Career & Battle expansions, *NASCAR: Dirt to Daytona* vehicle conversion tools, and the 3D World Editor & Creation Kit.
* Uses [Dear ImGui](https://github.com/ocornut/imgui) (MIT Licence), [SDL3](https://github.com/libsdl-org/SDL) (zlib Licence), [Plume](https://github.com/renderbag/plume), and [PySide6 / Qt 6](https://wiki.qt.io/Qt_for_Python) for the World Editor. Thanks to everyone who built those projects.
