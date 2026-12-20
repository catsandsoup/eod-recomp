// phase6_input_mapping_test.cpp - Phase 6.6 verification:
// Modern trigger-driving (RT/LT = analog gas/brake) auto-assigns chicken launch
// and turbo (PAD_L2) to RB/R1 with zero conflict with triggers or the L1+R1 chord.
#include "platform/keyboard_input.h"
#include "platform/trigger_driving_map.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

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

    // 9. Paintkit active detection: true ONLY for mode 2 (Spray Paint "Paint Your Car")
    //    and mode 3 (Decal Placement); false for modes 0, 1, 4 and when *(0x003D8198) == 0.
    {
        std::vector<uint8_t> ram(0x00400000u, 0u);
        const uint32_t ram_size = static_cast<uint32_t>(ram.size());
        auto write_u32 = [&](uint32_t addr, uint32_t val) {
            std::memcpy(ram.data() + addr, &val, sizeof(val));
        };

        // *(0x003D8198) == 0 -> false
        write_u32(0x003D8198u, 0u);
        CHECK(!keyboard_input::is_paintkit_painting_active(ram.data(), ram_size));

        const uint32_t pk_addr = 0x003E0000u;
        write_u32(0x003D8198u, pk_addr);

        write_u32(pk_addr + 0xE0u, 0u);
        CHECK(!keyboard_input::is_paintkit_painting_active(ram.data(), ram_size));
        write_u32(pk_addr + 0xE0u, 1u);
        CHECK(!keyboard_input::is_paintkit_painting_active(ram.data(), ram_size));
        write_u32(pk_addr + 0xE0u, 2u);
        CHECK(keyboard_input::is_paintkit_painting_active(ram.data(), ram_size));
        write_u32(pk_addr + 0xE0u, 3u);
        CHECK(keyboard_input::is_paintkit_painting_active(ram.data(), ram_size));
        write_u32(pk_addr + 0xE0u, 4u);
        CHECK(!keyboard_input::is_paintkit_painting_active(ram.data(), ram_size));
    }

    // 10. Paintkit keyboard mapping: paintkit_active=true decouples WASD -> Left Stick ONLY
    //     (0 D-pad bits), Arrows/Q/E -> D-pad ONLY (lx==128 && ly==128), Space/Enter -> PAD_CROSS.
    {
        constexpr uint16_t kDpadMask = PAD_UP | PAD_DOWN | PAD_LEFT | PAD_RIGHT;
        const std::vector<keyboard_input::Binding> bindings = {
            {'W', PAD_UP}, {'S', PAD_DOWN}, {'A', PAD_LEFT}, {'D', PAD_RIGHT},
            {'Q', PAD_L1}, {'E', PAD_R1}, {0x25, PAD_LEFT}, {0x27, PAD_RIGHT},
        };
        keyboard_input::Mapper mapper;

        auto read_key = [&](int vk) {
            keyboard_input::Keys keys{};
            keys[vk] = true;
            return mapper.read(keys, keyboard_input::Context::Menu, /*racing=*/true, bindings,
                               /*focused=*/true, /*paintkit_active=*/true);
        };

        // WASD -> lx/ly ONLY, zero D-pad bits
        {
            const HostPadState s = read_key('W');
            CHECK(s.lx == 128 && s.ly == 0);
            CHECK((s.buttons & kDpadMask) == 0);
        }
        {
            const HostPadState s = read_key('S');
            CHECK(s.lx == 128 && s.ly == 255);
            CHECK((s.buttons & kDpadMask) == 0);
        }
        {
            const HostPadState s = read_key('A');
            CHECK(s.lx == 0 && s.ly == 128);
            CHECK((s.buttons & kDpadMask) == 0);
        }
        {
            const HostPadState s = read_key('D');
            CHECK(s.lx == 255 && s.ly == 128);
            CHECK((s.buttons & kDpadMask) == 0);
        }

        // Arrows / Q / E -> D-pad ONLY, neutral stick (lx==128 && ly==128)
        {
            const HostPadState s = read_key(0x26);  // Up
            CHECK((s.buttons & kDpadMask) == PAD_UP);
            CHECK(s.lx == 128 && s.ly == 128);
        }
        {
            const HostPadState s = read_key(0x28);  // Down
            CHECK((s.buttons & kDpadMask) == PAD_DOWN);
            CHECK(s.lx == 128 && s.ly == 128);
        }
        {
            const HostPadState s = read_key(0x25);  // Left
            CHECK((s.buttons & kDpadMask) == PAD_LEFT);
            CHECK(s.lx == 128 && s.ly == 128);
        }
        {
            const HostPadState s = read_key(0x27);  // Right
            CHECK((s.buttons & kDpadMask) == PAD_RIGHT);
            CHECK(s.lx == 128 && s.ly == 128);
        }
        {
            const HostPadState s = read_key('Q');
            CHECK((s.buttons & kDpadMask) == PAD_LEFT);
            CHECK((s.buttons & PAD_L1) == 0);
            CHECK(s.lx == 128 && s.ly == 128);
        }
        {
            const HostPadState s = read_key('E');
            CHECK((s.buttons & kDpadMask) == PAD_RIGHT);
            CHECK((s.buttons & PAD_R1) == 0);
            CHECK(s.lx == 128 && s.ly == 128);
        }

        // Space (0x20) / Enter (0x0d) -> PAD_CROSS
        {
            const HostPadState s = read_key(0x20);
            CHECK((s.buttons & PAD_CROSS) != 0);
            CHECK(s.pressure[6] == 255);
        }
        {
            const HostPadState s = read_key(0x0d);
            CHECK((s.buttons & PAD_CROSS) != 0);
            CHECK(s.pressure[6] == 255);
        }
    }

    std::printf("%s\n", g_failures ? "FAILED" : "ok");
    return g_failures ? 1 : 0;
}
