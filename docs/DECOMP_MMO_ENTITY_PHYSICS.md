# MMO Entity Physics & Collider Narrow-Phase Callees (`DynamicEntitiesPhysicsStep`)

Behaviorally exact, portable cross-platform C++ decompilation of 5 tightly coupled hot physics/collider/rigid-body callees dispatched inside `DynamicEntitiesPhysicsStep` (`0x00177CA0`) from `SLUS_209.10`, implemented in [`src/decomp_mmo_entity_physics.cpp`](../src/decomp_mmo_entity_physics.cpp) and [`src/decomp_mmo_entity_physics.h`](../src/decomp_mmo_entity_physics.h).

All 5 functions are registered as `wrap` entries in [`config/hle.txt`](../config/hle.txt) and execute via `diff_run(0xXXXXXXXXu, decomp_XXXXXXXX, f_XXXXXXXX_orig)`, verified bit-exact with `EOD_DIFF`, `EOD_HEAP_CHECK=1`, and the standalone `DecompMmoEntityPhysics` CTest unit test ([`tools/tests/decomp_mmo_entity_physics_test.cpp`](../tools/tests/decomp_mmo_entity_physics_test.cpp)) against the real recompiled originals (`rec_020.c`, `rec_025.c`, `rec_026.c`).

---

## Function Ledger & `EOD_DIFF` Verification (`EOD_HEAP_CHECK=1`, 1800 frames, `--every 4`)

| PS2 Addr | Symbol | Xbox x86 Xref | Role | `rec_*.c` Lines | Direct Callees | `afton` (calls / chk / mism) | `dundas` (calls / chk / mism) | `battle` (calls / chk / mism) | Unit `diff_run` (chk / mism) |
| --- | --- | --- | --- | ---: | ---: | --- | --- | --- | --- |
| `0x0019C110` | `SphereColliderPreStep` | `0x00080160` / `0x00080980` | `col->vt[+0x0C]` in `0x00177CA0` Phase 1: transforms local offset (`+0x24`, + optional parent `+0x28`) through 3x3 orientation + translation (`+0x04`) into `world_pt` (`+0x30`) | 99 | 0 | 2,937 / 735 / 0 | 2,913 / 729 / 0 | 2,202 / 551 / 0 | **4 / 0** |
| `0x001A12D8` | `WheelSphereColliderPreStep` | `0x00080B00` | `col->vt[+0x0C]` for wheel spheres: updates local offset from hub rest position (`wheel+0x2C`), lateral bias (`+0x54`), `radius + 0.06f`, and live suspension travel (`wheel+0x0C`), then calls `0x0019C110` | 50 | 1 (`0x0019C110`) | 0 / 0 / 0 | 0 / 0 / 0 | 0 / 0 / 0 | **2 / 0** |
| `0x0019C288` | `SphereColliderCollideWith` | `0x00080220` area | `col->vt[+0x14]` in `0x00177CA0` Phase 2A/2B/2C: FourCC narrow-phase dispatcher (`SPHR`, `FLSR`, `BOX `, `RING`, `TUBE`, `POLY`, `GRUP`, `RAGD`) | 118 | 6 | 3,287 / 822 / 0 | 2,195 / 549 / 0 | 1,044 / 261 / 0 | **10 / 0** |
| `0x0019A030` | `SphereVsSphereCollide` | `0x0007EA60` | Core sphere-vs-sphere narrow-phase test: AABB quick reject, Euclidean penetration `(rA - dist) + rB`, vertically damped (`0.2f` Y) normal via `frsqrt_ps2`, midpoint contact, calls `0x00199478` | 93 | 1 (`0x00199478`) | 1,640 / 410 / 0 | 557 / 140 / 0 | 378 / 95 / 0 | **11 / 0** |
| `0x0017B708` | `RigidBodyApplyImpulseAtOffset` | `0x00077260` | Rigid-body impulse & torque accumulator: skips `\|F\|^2 <= 2^-23`, computes lever arm `r = pt - pos` & torque `r x F`, accumulates `force_accum` (`+0x11C`) & `torque_accum` (`+0x128`) | 68 | 0 | 357 / 90 / 0 | 198 / 50 / 0 | 0 / 0 / 0 | **3 / 0** |

**Totals**: **17,708 live calls** (**4,432 live `diff_run` checked**) + **24/24 unit-test cases** (**30 unit `diff_run` checked**) = **4,462 / 4,462 checked calls**, **0 mismatches**, **0 heap errors**, all scenes exited `0`.

---

## Verified Collider & Rigid-Body Struct Layouts (PS2 + Xbox MSVC Cross-Ref)

### `Collider` / `SphereCollider` (`'SPHR'`, `0x53504852`)
- `+0x00` (`SphereGroupPart*`): optional parent part (`parent + 0x28` holds `Vec3` local offset added to collider's local center)
- `+0x04` (`Matrix3x4*`): owning entity transform (`ent + 0x64`: 3x3 orientation rows at `+0x00..+0x20`, world position `Vec3` at `+0x24..+0x2C`)
- `+0x10` (`uint32_t`): shape FourCC tag:
  - `'BOX '` (`0x424F5820`) — oriented bounding box (`BoxCollider`)
  - `'FLSR'` (`0x464C5352`) — flattened/ellipsoid sphere (`FlatSphereCollider`, Xbox `0x000809F0`)
  - `'GRUP'` (`0x47525550`) — compound sphere group (`SphereGroupPart`, Xbox `0x00080CD0`)
  - `'POLY'` (`0x504F4C59`) — static polygon/mesh collider (`PolyCollider`, Xbox `0x000821F0`)
  - `'RAGD'` (`0x52414744`) — ragdoll (ignored by `SphereColliderCollideWith`)
  - `'RING'` (`0x52494E47`) — ring/torus collider (`RingCollider`, Xbox `0x00081E50`)
  - `'SPHR'` (`0x53504852`) — sphere collider (`SphereCollider`, Xbox `0x00080220`)
  - `'TUBE'` (`0x54554245`) — capsule/tube collider (`TubeCollider`, embedded endcap spheres at `+0x28` and `+0x78`)
- `+0x1C` (`uint32_t`): collider vtable pointer (`+0x0C` = `PreStep`, `+0x14` = `CollideWith`, `+0x18` = `OnHit`)
- `+0x20` (`float`): `radius` (for `'FLSR'`, dynamically updated via `0x001A1CB0` before narrow-phase test)
- `+0x24` (`float[3]`): `local_offset` (entity/parent-local sphere center)
- `+0x30` (`float[3]`): `world_pt` (world-space sphere center computed by `SphereColliderPreStep`)

### `WheelSphereCollider` (subclass of `SphereCollider`, vtable `0x003FAF10`)
- `+0x50` (`Wheel*`): owning wheel (`wheel + 0x0C` = `float susp_travel`, `wheel + 0x2C` = `Vec3 hub_local_pos`)
- `+0x54` (`float`): lateral X bias added to `hub_local_pos.x - parent_offset.x`
- Vertical local offset adds `(radius + 0.06f) + susp_travel` (`0x3D75C28F` = `0.06f`).

### `RigidBody` (`Car` / `Phob`, vtable `0x004008B0`)
- `+0x88` (`float[3]`): `world_pos` (center of mass position in world space)
- `+0x11C` (`float[3]`): `force_accum` (linear impulse/force accumulator)
- `+0x128` (`float[3]`): `torque_accum` (angular torque accumulator)

---

## Next Hottest Physics Callees (STAR Handoff)

1. **`0x0019CA80` (`FlatSphereColliderCollideWith`, 139 lines, Xbox `0x000809F0`)** & **`0x001A1CB0` (`FlatSphereComputeEffectiveRadius`, 62 lines, 0 callees, Xbox `0x0007D600`)** — companion narrow-phase dispatcher and directional ellipsoid radius evaluator.
2. **`0x0019EB60` (`BoxComputeCenter`, 97 lines, 0 callees)** & **`0x0019EA18` (`BoxColliderCollideWith`, 86 lines)** — OBB center transform and box narrow-phase dispatcher.
3. **`0x0019D820` (`GroupColliderCollideWith`, 511 lines, Xbox `0x00080D80`)** — compound vehicle `SphereGroup` collision loop.
4. **`0x00199478` (`ColliderResolveContact`, 754 lines)** & **`0x001AD270` (`ContactSolverFlush`, 101 lines)** — narrow-phase contact resolution and post-physics constraint flush.
