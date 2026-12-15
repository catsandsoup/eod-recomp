"""Game limits and base-game render env the editor must mirror (single source for the editor).

Sources (keep in step; test_live_link_and_blank.GameCapsTest checks MAX_CARS against the header):
  MAX_CARS        src/battle_layout.h kMaxCars (race, derby and Battle grids, every event).
  MAX_AI          src/session_start.cpp session_parse "ai" 0..127 (= MAX_CARS - 1 human).
  MAX_HUMANS      src/session_start.cpp session_parse "humans" 1..4.
  CAMERA_VIEWS    src/hle_camera.cpp camera_view_name; live_link.cpp "cam" and battle_driver.cpp
                  camera_view accept 0..18. Aerial/Blimp draw an empty world in a race (hle_camera.cpp).
  MAX_DRAW_DIST   runtime/core/config.cpp DrawDistance 1..8 (release default 8).
Custom .eodmap starts are still forced to Battle with ai=0 by src/session_start.cpp:574-579.
"""

from __future__ import annotations

import os
from typing import MutableMapping

MAX_CARS = 128
MAX_HUMANS = 4
MAX_AI = MAX_CARS - 1
MAX_DRAW_DIST = 8

CAMERA_VIEWS = (
    (1, "Bumper"), (0, "Cockpit"), (4, "Near Chase"), (5, "Chase"), (2, "Chassis"),
    (6, "Far Chase"), (7, "Rear Chase"), (8, "Overhead (top-down)"), (9, "TV (cinematic)"),
)  # the in-game view-button cycle, src/hle_camera.cpp kCycle

# Env vars that switch off the base game's GS/VU silencing on EOD_PLUME builds:
#   GS draws nothing (native_only level 1)  runtime/render/native_feed.cpp native_only_level()
#   VU1 programs bypassed                   native_feed.cpp vu1_bypass_enabled() diag list
#   VIF1 batch/world DMA skipped            native_feed.cpp dma_batch_ref() EOD_DMA_*_SKIP=0
# The editor inherits its own process env, so a diagnostic left set in the shell would make PIE
# run the PS2 GS/VU path. These are dropped before every launch.
SILENCING_OVERRIDES = (
    "EOD_NATIVE_ONLY", "EOD_MODERN", "EOD_DIFF", "EOD_HEADLESS",
    "EOD_GS_CENSUS", "EOD_GS_TRACE", "EOD_GS_DUMP", "EOD_GS_DUMP_COLD_START", "EOD_GS_SKIPALL",
    "EOD_GS_REPLAY_FORCE", "EOD_SCENE_CAPTURE", "EOD_SCENE_EMIT",
    "EOD_VU_INTERP", "EOD_VU_CHECK", "EOD_VU_REC", "EOD_VU_DUMP", "EOD_VU_STATS",
    "EOD_NATIVE_CHECK", "EOD_VERTEX_CHECK", "EOD_NATIVE_VTX_CHECK", "EOD_NATIVE_SKIN_CHECK",
    "EOD_NATIVE_QCHECK", "EOD_NATIVE_PASSES", "EOD_VIF_CHECK", "EOD_NATIVE_WORLD_STRIPS",
    "EOD_NATIVE_WORLD_RETIRE_CHECK", "EOD_NATIVE_WORLD_CLIPPED_CHECK", "EOD_NATIVE_QUEUE_DENT_CHECK",
    "EOD_NATIVE_WORLD_TEXTURE_CHECK", "EOD_NATIVE_WORLD_INDICES_CHECK", "EOD_NATIVE_WORLD_SURFACE_CHECK",
    "EOD_R5A2_OFF", "EOD_R7_VU1_BYPASS", "EOD_DMA_BATCH_SKIP", "EOD_DMA_WORLD_SKIP", "EOD_EE_SPIN_IDLE",
)


def clamp_ai(n: int | None, default: int = 0) -> int:
    return max(0, min(MAX_AI, int(default if n is None else n)))


def apply_base_game_render_env(env: MutableMapping[str, str]) -> MutableMapping[str, str]:
    """Native Plume Classic exactly as the shipped game runs it: GS, VU1 and VIF1 work silenced.

    EOD_EDITOR_KEEP_DIAG_ENV=1 keeps inherited diagnostics (renderer debugging only).
    """
    if os.environ.get("EOD_EDITOR_KEEP_DIAG_ENV") != "1":
        for name in SILENCING_OVERRIDES:
            env.pop(name, None)
        log = env.get("EOD_LOG", "")
        if "vu" in log.lower():  # LOG_VU disables the VU1 bypass (vu1_bypass_enabled)
            env.pop("EOD_LOG", None)
    env["EOD_PLUME"] = "1"
    env.pop("EOD_NATIVE", None)  # EOD_PLUME builds force NativeRenderer on (config.cpp); others keep theirs
    env["EOD_LOOK"] = "classic"  # owner goal: renderer stays Native Plume Classic
    return env
