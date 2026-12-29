#pragma once
#include <cstdint>

// Start-grid expansion (src/grid_spawn.cpp, wraps StartPose 0x1D92A8): forget the previous world's
// start poses. Call before a new race world's cars are placed.
void grid_spawn_reset();
// Where car `slot` started: right, up, forward and position, three floats each. False without one.
bool grid_spawn_pose(uint32_t slot, float (&pose)[12]);
