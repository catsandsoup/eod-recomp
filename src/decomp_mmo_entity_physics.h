// decomp_mmo_entity_physics.h - Behaviorally exact, portable C++ decompilation
// of 5 hot physics/collider/rigid-body callees of DynamicEntitiesPhysicsStep
// (0x00177CA0) from SLUS_209.10:
//
//   0x0019C110  SphereColliderPreStep          (col->vt[+0x0C], 0 callees)
//   0x001A12D8  WheelSphereColliderPreStep     (col->vt[+0x0C], 1 callee: 0x0019C110)
//   0x0019C288  SphereColliderCollideWith      (col->vt[+0x14], 6 callees)
//   0x0019A030  SphereVsSphereCollide          (narrow-phase sphere-sphere, 1 callee: 0x00199478)
//   0x0017B708  RigidBodyApplyImpulseAtOffset  (rigid-body force & torque accumulator, 0 callees)
//
// Each entry point is registered as `wrap` in config/hle.txt and runs through
// diff_run() against its recompiled f_XXXXXXXX_orig() counterpart so EOD_DIFF
// proves bit-exact equivalence across all scenes and platforms.
//
// Full ledger, struct maps & Xbox MSVC cross-references:
//   docs/DECOMP_MMO_ENTITY_PHYSICS.md.
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

void f_0019C110(void);  // SphereColliderPreStep
void f_001A12D8(void);  // WheelSphereColliderPreStep
void f_0019C288(void);  // SphereColliderCollideWith
void f_0019A030(void);  // SphereVsSphereCollide
void f_0017B708(void);  // RigidBodyApplyImpulseAtOffset

#ifdef __cplusplus
}
#endif
