// decomp_mmo_broadphase_scol.h - Behaviorally exact C++ decompilation of
// SLUS_209.10's spatial broadphase, SCOL static/dynamic ground sampling,
// post-physics contact flush, deferred event dispatch, and snapshot/replay
// entry points:
//
//   0x001D57A8  BroadphaseQueryCells
//   0x001ADDD0  PostPhysicsContactFlush
//   0x001BF3F8  SnapshotCaptureEntities
//   0x001BEF40  ReplayApplyEntities
//   0x001BFA30  IsReplayOrOverrideActive
//   0x00189E80  ProcessDeferredEventSlot
//   0x00227950  ScolQueryStaticGround
//   0x00227830  ScolGetSectorDynamicMask
//   0x00217240  QueryDynamicOverlayGround
//   0x00217220  GetGlobalDynamicCollisionMask
//
// Each entry point is registered as `wrap` in config/hle.txt and runs through
// diff_run() against its recompiled f_XXXXXXXX_orig() counterpart so EOD_DIFF
// proves bit-exact equivalence across all scenes.
//
// Full ledger, struct maps & STAR handoff: docs/DECOMP_MMO_BROADPHASE_SCOL.md.
#pragma once

#ifdef __cplusplus
extern "C" {
#endif

void f_001D57A8(void);  // BroadphaseQueryCells
void f_001ADDD0(void);  // PostPhysicsContactFlush
void f_001BF3F8(void);  // SnapshotCaptureEntities
void f_001BEF40(void);  // ReplayApplyEntities
void f_001BFA30(void);  // IsReplayOrOverrideActive
void f_00189E80(void);  // ProcessDeferredEventSlot
void f_00227878(void);  // ScolQueryStaticGroundFast
void f_00227950(void);  // ScolQueryStaticGround
void f_00227A18(void);  // ScolQueryHeightOnly
void f_00227830(void);  // ScolGetSectorDynamicMask
void f_00217240(void);  // QueryDynamicOverlayGround
void f_00217220(void);  // GetGlobalDynamicCollisionMask

#ifdef __cplusplus
}
#endif
