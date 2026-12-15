#pragma once

// Start-grid expansion (src/grid_spawn.cpp, wraps StartPose 0x1D92A8): forget the previous world's
// start poses. Call before a new race world's cars are placed.
void grid_spawn_reset();
