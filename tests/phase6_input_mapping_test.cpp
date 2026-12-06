// phase6_input_mapping_test.cpp - Phase 6.6 verification:
// Modern trigger-driving (RT/LT = analog gas/brake) auto-assigns chicken launch
// and turbo (PAD_L2) to RB/R1 with zero conflict with triggers or the L1+R1 chord.
#include "platform/trigger_driving_map.h"

#include <cstdio>

namespace {
int g_failures = 0;
#define CHECK(expr)                                                                 \
    do {                                                                            \
        if (!(expr)) {                                                              \
            std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #expr);    \
            ++g_failures;                                                           \
        }                                                                           \
    } while (0)
}  // namespace

int main() {
    // 1. Trigger-driving: RT = analog gas (PAD_CROSS), LT = analog brake (PAD_SQUARE),
    //    and neither trigger fires PAD_L2 (chicken/turbo) or PAD_R2.
    {
        HostPadState s{};
        pad_mapping::apply_gamepad_driving_layout(s, /*lt=*/0, /*rt=*/220, /*modern=*/true, /*graphics=*/false);
        CHECK((s.buttons & PAD_CROSS) != 0);
        CHECK(s.pressure[6] == 220);
        CHECK((s.buttons & PAD_SQUARE) == 0);
        CHECK((s.buttons & (PAD_L2 | PAD_R2)) == 0);
        CHECK(s.pressure[10] == 0);
    }
    {
        HostPadState s{};
        pad_mapping::apply_gamepad_driving_layout(s, /*lt=*/190, /*rt=*/0, /*modern=*/true, /*graphics=*/false);
        CHECK((s.buttons & PAD_SQUARE) != 0);
        CHECK(s.pressure[7] == 190);
        CHECK((s.buttons & PAD_CROSS) == 0);
        CHECK((s.buttons & (PAD_L2 | PAD_R2)) == 0);
        CHECK(s.pressure[10] == 0);
    }

    // 2. Trigger-driving + RB/R1 pressed while holding RT (full throttle):
    //    Gas stays active on PAD_CROSS AND chicken launch / turbo fires cleanly on PAD_L2
    //    with zero conflict (PAD_R1 cleared, PAD_SQUARE unaffected).
    {
        HostPadState s{};
        s.buttons = PAD_R1;
        pad_mapping::apply_gamepad_driving_layout(s, /*lt=*/0, /*rt=*/255, /*modern=*/true, /*graphics=*/false);
        CHECK((s.buttons & PAD_CROSS) != 0 && s.pressure[6] == 255);
        CHECK((s.buttons & PAD_L2) != 0 && s.pressure[10] == 255);
        CHECK((s.buttons & PAD_R1) == 0);
        CHECK((s.buttons & PAD_SQUARE) == 0);
    }

    // 3. Trigger-driving + RB/R1 pressed while braking (LT):
    //    Brake stays active on PAD_SQUARE AND chicken launch fires cleanly on PAD_L2.
    {
        HostPadState s{};
        s.buttons = PAD_R1;
        pad_mapping::apply_gamepad_driving_layout(s, /*lt=*/180, /*rt=*/0, /*modern=*/true, /*graphics=*/false);
        CHECK((s.buttons & PAD_SQUARE) != 0 && s.pressure[7] == 180);
        CHECK((s.buttons & PAD_L2) != 0 && s.pressure[10] == 255);
        CHECK((s.buttons & PAD_R1) == 0);
        CHECK((s.buttons & PAD_CROSS) == 0);
    }

    // 4. L1 + R1 mod-combo chord is preserved and does NOT accidentally fire PAD_L2.
    {
        HostPadState s{};
        s.buttons = PAD_L1 | PAD_R1 | PAD_SELECT;
        pad_mapping::apply_gamepad_driving_layout(s, /*lt=*/0, /*rt=*/0, /*modern=*/true, /*graphics=*/false);
        CHECK((s.buttons & (PAD_L1 | PAD_R1 | PAD_SELECT)) == (PAD_L1 | PAD_R1 | PAD_SELECT));
        CHECK((s.buttons & PAD_L2) == 0);
        CHECK(s.pressure[10] == 0);
    }

    // 5. L1 + R1 + R3 graphics chord preserved when graphics_chord == true;
    //    R3 alone still acts as a secondary PAD_L2 alias; L3 maps to PAD_R2.
    {
        HostPadState s{};
        s.buttons = PAD_L1 | PAD_R1 | PAD_R3;
        pad_mapping::apply_gamepad_driving_layout(s, 0, 0, true, true);
        CHECK((s.buttons & (PAD_L1 | PAD_R1 | PAD_R3)) == (PAD_L1 | PAD_R1 | PAD_R3));
        CHECK((s.buttons & PAD_L2) == 0);
    }
    {
        HostPadState s{};
        s.buttons = PAD_R3;
        pad_mapping::apply_gamepad_driving_layout(s, 0, 200, true, true);
        CHECK((s.buttons & PAD_CROSS) != 0 && s.pressure[6] == 200);
        CHECK((s.buttons & PAD_L2) != 0 && s.pressure[10] == 255);
        CHECK((s.buttons & PAD_R3) == 0);
    }
    {
        HostPadState s{};
        s.buttons = PAD_L3;
        pad_mapping::apply_gamepad_driving_layout(s, 0, 0, true, false);
        CHECK((s.buttons & PAD_R2) != 0 && s.pressure[11] == 255);
        CHECK((s.buttons & PAD_L3) == 0);
    }

    // 6. Classic PS2 layout (modern == false): LT -> PAD_L2, RT -> PAD_R2, RB/R1 stays PAD_R1.
    {
        HostPadState s{};
        s.buttons = PAD_R1;
        pad_mapping::apply_gamepad_driving_layout(s, /*lt=*/210, /*rt=*/170, /*modern=*/false, /*graphics=*/false);
        CHECK((s.buttons & PAD_L2) != 0 && s.pressure[10] == 210);
        CHECK((s.buttons & PAD_R2) != 0 && s.pressure[11] == 170);
        CHECK((s.buttons & PAD_R1) != 0);
        CHECK((s.buttons & (PAD_CROSS | PAD_SQUARE)) == 0);
    }

    // 7. Boundary: trigger below digital threshold (30) does not assert digital button,
    //    while analog pressure is still forwarded proportionally.
    {
        HostPadState s{};
        pad_mapping::apply_gamepad_driving_layout(s, /*lt=*/15, /*rt=*/25, /*modern=*/true, /*graphics=*/false);
        CHECK((s.buttons & (PAD_CROSS | PAD_SQUARE | PAD_L2 | PAD_R2)) == 0);
        CHECK(s.pressure[6] == 25 && s.pressure[7] == 15);
    }

    // 8. Mid-race overlay menu gating: when driving==true && menu_open==true,
    //    modern trigger-driving MUST be disabled so RB/R1 stays PAD_R1 (NextTab)
    //    and triggers stay PAD_L2/PAD_R2 rather than activating menu rows.
    {
        CHECK(pad_mapping::should_use_modern_triggers(/*driving=*/true, /*menu_open=*/false) == true);
        CHECK(pad_mapping::should_use_modern_triggers(/*driving=*/true, /*menu_open=*/true) == false);
        CHECK(pad_mapping::should_use_modern_triggers(/*driving=*/false, /*menu_open=*/false) == false);
        CHECK(pad_mapping::should_use_modern_triggers(/*driving=*/false, /*menu_open=*/true) == false);

        HostPadState s{};
        s.buttons = PAD_R1;
        const bool modern = pad_mapping::should_use_modern_triggers(/*driving=*/true, /*menu_open=*/true);
        pad_mapping::apply_gamepad_driving_layout(s, /*lt=*/0, /*rt=*/200, modern, /*graphics=*/false);
        CHECK((s.buttons & PAD_R1) != 0);
        CHECK((s.buttons & PAD_L2) == 0);
        CHECK((s.buttons & PAD_CROSS) == 0);
        CHECK((s.buttons & PAD_R2) != 0);
    }

    std::printf("%s\n", g_failures ? "FAILED" : "ok");
    return g_failures ? 1 : 0;
}
