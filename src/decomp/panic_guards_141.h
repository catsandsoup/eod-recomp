// panic_guards_141.h - Shared root-cause guards for Milestone 1.4.1 decomp panics (AC-02):
// 1. GarageAskRepair (0x003761E8): choose_car() returning -1 / out-of-range cancels cleanly.
// 2. DealerGetSlotForCar (0x00370DD8): missing vehicle_id (e.g. 900/856) falls back to bay 0.
// 3. ILineDestroy (0x0013DCE0): null pointer or 0x0 alloc mode clears handle without panicking.
#pragma once
#include <cstdint>

namespace decomp_guards {

enum class ChooseCarAction : uint8_t {
    ContinueLoop = 0,
    Cancel = 1,
};

inline ChooseCarAction classify_choose_car_selection(int32_t selection) noexcept {
    if (selection < 0 || static_cast<uint32_t>(selection) >= 0xDu) {
        return ChooseCarAction::Cancel;
    }
    return ChooseCarAction::ContinueLoop;
}

inline int32_t dealer_missing_car_fallback_bay(int32_t /*vehicle_id*/) noexcept {
    return 0;  // focuses "buy1" safely on HOMEBASE.TRK
}

inline bool iline_destroy_should_noop(int32_t self_ptr, int32_t line_ptr, int32_t alloc_mode) noexcept {
    if (self_ptr == 0 || line_ptr == 0) return true;
    if (alloc_mode == 0) return true;
    return false;
}

}  // namespace decomp_guards
