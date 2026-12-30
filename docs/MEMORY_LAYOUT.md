# Memory layout: from the original's to a native one
Audience: LLM agents. Owner-set 2026-12-30. Line numbers are at 4bc7636. Goal: game data in native C++ types, no guest memory. Nothing is moved yet; until "Order" step 4, record only. Engine arenas and the cooked asset layout are in `CPP20_ARCHITECTURE_SPEC.md`; this file covers the original game's live data.

## Today
- One block `g_ram`, `EE_RAM_SIZE` = 128 MB (console 32 MB), power of two and below `0x10000000` (`runtime/include/ee.h:68-74`, allocated in `runtime/core/memory.cpp:16`). Game addresses are 32-bit offsets into it, not C++ pointers.
- Ports read it through typed cells `i32(self + 0xA8)`, `f32()`, ... (`src/decomp/lang.h`). About 100 more files in `src/` and `runtime/` outside `src/decomp/` read guest memory directly.
- Numbers use the console's rules (`fadd_ps2` and friends: no infinities, division by zero saturates; `Num` in `lang.h`).
- Raised limits are patches on the old layout: 128 cars, race setup (native 20 records), Battle records, chassis requests (`src/battle_layout.h`); `eod_setup_fix` moves setup addresses at run time; tables sit in unused kernel memory `0x83000-0xFE000`; collision pools are host-backed (`src/mmo_entity_pools.cpp`) and switch off under `EOD_DIFF`, so live comparison is limited to 24 cars.
- Online already sends its own packets and `netplay_car::State`, not raw memory (`src/netplay_car.h:15`), but reads and writes cars by raw offset (`kPose = 0x64`, `kDamage = 0x1BEC`, ...).
- Save files and disc files do have a fixed layout that must stay readable (`src/career_upgrades.h` asserts sizes).

## Record while naming (every decompilation chat, from now on)
Put it in code, once per object type, in `src/decomp/layout/<thing>.h` (`car.h`, `car_body.h`, `race_setup.h`, `referee.h`, ...). One accessor per field; ports, hooks and online code call it instead of writing the offset:
```cpp
namespace car {  // game object, 0x???? bytes, made by <function>, freed by <function>, one per grid slot
// 0..1, 1 = wrecked. Written by: damage, repair. Read by: AI, HUD, referee, online. [rule, online, save]
inline F32 damage(int32_t self) { return f32(self + 0x1BEC); }
}
```
The example's comment text is a pattern, not verified facts. The accessor is the seam: a later move changes its body, not its callers. Accessors must compile to the same reads and writes, so parity and `EOD_DIFF` stay valid.
Per object: size; who creates and frees it, and when (boot, track load, race start, each frame); how many there are and what sets that number; what points to it and what it points to; whether it is embedded in another object.
Per field: name, type, unit and range; who writes and who reads; and tags:
| Tag | Meaning |
|---|---|
| `rule` | changes who wins, points, laps, sides |
| `physics` | changes how cars move or crash |
| `online` | must agree between players |
| `show` | only looks or sound; may differ between players |
| `save` / `disc` | part of a save or original file; the byte layout is fixed there |
| `limit` | a count or array size; write the number and what happens past it |
| `pointer` | holds a game address: becomes a reference or an ID |
| `packed` | flags or several values in one word; list each |
Unknown stays unknown: name it `unknown_A8` with what is seen. Never guess a meaning. A field reached by two types, by `memcpy`, by block clear or by copying a whole object is noted at the object: these break when data moves.

## Questions to answer before moving anything
Audit (answers go under "Findings", with `file:line` or address):
1. Which code still uses guest memory once all ports are live: remaining originals, hooks, renderer, sound, online, MCP tools, editor bridge?
2. Every fixed limit: value, what overflows, whether it is a real need (time, network) or only old room.
3. Whole-object copies, clears, unions, pointers into the middle of arrays, pointers kept across a race or track change.
4. Data used by more than one thread: rendering, sound, loading, online.
5. Hidden order: results that depend on the order of cars, on addresses, on stale or uninitialised memory.
6. Random numbers and time: which streams exist and who draws from them.
Research (measure, do not assume):
7. Cost today: Tracy on 24, 80 and 128 cars. Is memory access a bottleneck, or collision, AI and drawing? Pick the hot fields from that.
8. Does replacing the console's number rules with normal floats change lap times, jumps and crashes? Same result on Windows x64 and Apple Silicon?
9. What limits 200 cars: tables, collision time, or bytes per second online?
Decide with the owner:
10. How far handling may drift from the original. Default until answered: not at all.
11. Largest car count to design for.
12. Whether scripts and mods get field names as a stable public interface.

## Target rules
- Objects are native C++ types. IDs (index plus generation) replace stored addresses. Lists grow; sizes come from the race setup.
- Split by use: fields the per-frame loops touch together sit together; rarely used data apart. Decide from measurement 7, not taste.
- `online` data is written to a versioned, fixed-width, little-endian packet field by field. Never a copy of a struct. The host decides rules and results.
- Save and disc formats are read and written by explicit converters; live types never have to match them. Old saves keep loading.
- One owner and one writer per object; other threads get a snapshot per frame.
- Load once and keep: whole track, every car and texture (see `CLAUDE.md`). Discrete GPUs need an upload; Apple Silicon shares memory. The renderer hides that; game types do not know it.

## Order
1. All ports match and are on main.
2. Name fields and add accessors, as above. Mode rules and AI first, then drawing, cars and track objects, menus and sound.
3. Answer the questions above.
4. Move one object type at a time: every user behind accessors, then change the store, then delete its address patches. Start with something small with few users to prove the method, then cars.
5. When nothing uses `g_ram`, delete it with the 32-bit addresses.

Check for each move: `EOD_DIFF` compares guest memory and cannot see moved data. Before moving a type, record reference runs through the accessors (same inputs, same random seed; positions, damage, points, results) and compare after. Then races on three tracks at 24, 80 and 128 cars, split-screen, one online race, and an old save.

## Findings
None yet. One line each: question number, answer, evidence.
