#pragma once
#include <cstdint>

namespace open_world_ai {

// Reset AI Director state on world/session reload.
void reset();

// Returns true if an open-world map with a unified road graph is currently active
// and this AI slot was driven by the Open-World AI Director.
bool drive_slot(uint32_t slot, uint32_t car, uint32_t master, uint32_t count);

// Optional function pointer registered by open_world_ai.cpp so standalone unit tests
// linking only battle_driver.cpp stay decoupled.
using DriveSlotFn = bool (*)(uint32_t slot, uint32_t car, uint32_t master, uint32_t count);
using ResetFn = void (*)();
inline DriveSlotFn g_drive_slot_hook = nullptr;
inline ResetFn g_reset_hook = nullptr;

}  // namespace open_world_ai
