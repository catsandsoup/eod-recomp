// decomp_panics_141_test.cpp - AC-02: Tests Milestone 1.4.1 decomp panic root-cause guards:
// 1. GarageAskRepair choose_car() (-1 / out-of-range) cancels gracefully instead of panicking.
// 2. DealerGetSlotForCar missing vehicle_id (900 / 856) focuses bay 0 instead of panicking.
// 3. ILineDestroy null / 0x0 alloc mode no-ops safely instead of panicking.
#include "decomp/panic_guards_141.h"

#include <cstdio>

static int g_pass = 0, g_fail = 0;
#define CHECK(cond) do { \
    if (cond) { ++g_pass; } \
    else { \
        std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        ++g_fail; \
    } \
} while (0)

int main() {
    // 1. choose_car() selection handling (0x003761E8)
    CHECK(decomp_guards::classify_choose_car_selection(-1) == decomp_guards::ChooseCarAction::Cancel);
    CHECK(decomp_guards::classify_choose_car_selection(-99) == decomp_guards::ChooseCarAction::Cancel);
    CHECK(decomp_guards::classify_choose_car_selection(0xD) == decomp_guards::ChooseCarAction::Cancel);
    CHECK(decomp_guards::classify_choose_car_selection(0xFF) == decomp_guards::ChooseCarAction::Cancel);
    CHECK(decomp_guards::classify_choose_car_selection(0) == decomp_guards::ChooseCarAction::ContinueLoop);
    CHECK(decomp_guards::classify_choose_car_selection(5) == decomp_guards::ChooseCarAction::ContinueLoop);
    CHECK(decomp_guards::classify_choose_car_selection(0xA) == decomp_guards::ChooseCarAction::ContinueLoop);
    CHECK(decomp_guards::classify_choose_car_selection(0xB) == decomp_guards::ChooseCarAction::ContinueLoop);
    CHECK(decomp_guards::classify_choose_car_selection(0xC) == decomp_guards::ChooseCarAction::ContinueLoop);

    // 2. dealer: get_slot_for_car missing vehicle_id 900 / 856 (0x00370DD8)
    CHECK(decomp_guards::dealer_missing_car_fallback_bay(900) == 0);
    CHECK(decomp_guards::dealer_missing_car_fallback_bay(856) == 0);
    CHECK(decomp_guards::dealer_missing_car_fallback_bay(-1) == 0);

    // 3. ILineDestroy null / 0x0 alloc mode (0x0013DCE0)
    CHECK(decomp_guards::iline_destroy_should_noop(0, 0x1000, 0x104F128A) == true);
    CHECK(decomp_guards::iline_destroy_should_noop(0x1000, 0, 0x104F128A) == true);
    CHECK(decomp_guards::iline_destroy_should_noop(0x1000, 0x2000, 0) == true);
    CHECK(decomp_guards::iline_destroy_should_noop(0x1000, 0x2000, 0x104F1289) == false);
    CHECK(decomp_guards::iline_destroy_should_noop(0x1000, 0x2000, 0x104F128A) == false);
    CHECK(decomp_guards::iline_destroy_should_noop(0x1000, 0x2000, 0x104F128B) == false);
    CHECK(decomp_guards::iline_destroy_should_noop(0x1000, 0x2000, 0x104F128C) == false);

    std::printf("[decomp_panics_141_test] passed=%d failed=%d\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
