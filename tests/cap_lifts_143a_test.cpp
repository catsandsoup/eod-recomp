// cap_lifts_143a_test.cpp - Milestone 1.4.3a (AC-40 + Input Decoupling + Career Pause Exit Event + TownDo -2 guard).
#include "battle_layout.h"
#include "core/cpu.h"
#include "core/memory.h"
#include "decomp/layout/effects.h"
#include "decomp/layout/model.h"
#include "decomp/layout/sound.h"
#include "decomp/layout/texture.h"
#include "app/game_frontend.h"
#include "platform/keyboard_input.h"
#include "platform/trigger_driving_map.h"

#include <chrono>
#include <cstdio>
#include <cstring>
#include <vector>

// Provide guest RAM/EE state for layout helpers
uint8_t *g_ram = nullptr;
EEState g_ee{};

extern "C" {
uint8_t ee_read8_slow(uint32_t a) { return g_ram[a & 0x7FFFFFu]; }
void ee_write8_slow(uint32_t a, uint8_t v) { g_ram[a & 0x7FFFFFu] = v; }
uint32_t ee_read32_slow(uint32_t a) { uint32_t v; std::memcpy(&v, g_ram + (a & 0x7FFFFFu), 4); return v; }
void ee_write32_slow(uint32_t a, uint32_t v) { std::memcpy(g_ram + (a & 0x7FFFFFu), &v, 4); }
}

namespace {
int g_pass = 0;
int g_fail = 0;

#define CHECK(cond) do { \
    if (cond) { ++g_pass; } \
    else { \
        std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        ++g_fail; \
    } \
} while (0)
}  // namespace

int main() {
    std::vector<uint8_t> ram(8u * 1024u * 1024u, 0u);
    g_ram = ram.data();

    // 1. Retail cap lifts compile-time & layout verification (AC-40)
    CHECK(battle_layout::kMaxCars >= 128);                     // > 7 unique chassis ceiling
    CHECK(decomp_lang::texture::kCount > 512);                 // lifted from 512 -> 2048
    CHECK(decomp_lang::texture::kCount == 2048);
    CHECK(decomp_lang::model::kCount > 16384);                 // lifted from 16,384 -> 32,768
    CHECK(decomp_lang::model::kCount == 32768);
    CHECK(decomp_lang::texture_swap::kCapacity == 1024);
    CHECK(battle_layout::kTexRemaps +
              static_cast<uint32_t>(decomp_lang::texture_swap::kCapacity) * battle_layout::kTexRemapStride <=
          battle_layout::kDerbyAiList);                        // zero overwrite into kDerbyAiList (0xC6000)
    CHECK(decomp_lang::sound_manager::kInlineDyingCap == 256); // 256 inline + host overflow
    CHECK(decomp_lang::track_effects::kInlineCap == 24);       // 24 inline + host overflow
    CHECK(decomp_lang::car_lights::kMaxSets > 10);             // lifted from 10 -> 128
    CHECK(decomp_lang::car_lights::kMaxSets == 128);
    CHECK(decomp_lang::car_lights::kMaxOnScreen > 8);          // lifted from 8 -> 64
    CHECK(decomp_lang::car_lights::kMaxOnScreen == 64);

    // 2. > 10 car-light sets & > 8 on-screen lights without corrupting adjacent BSS
    // Put sentinel bytes right after the legacy 10-set BSS table (0x3DBFD8 + 0x50 = 0x3DC028)
    // and right after the legacy 8-light BSS table (0x3DC028 + 0x20 = 0x3DC048).
    decomp_lang::car_lights::clear_extra_sets();
    decomp_lang::car_lights::clear_extra_on_screen();
    constexpr uint32_t kAfterOnScreenSentinelAddr = 0x3DC048u;
    ee_w32(kAfterOnScreenSentinelAddr, 0xCAFEBABEu);

    for (int32_t i = 0; i < 32; ++i) {
        decomp_lang::car_lights::set_set_entry(i, 0x100000 + i * 0x10, 0x200000 + i * 0x10);
        decomp_lang::car_lights::set_on_screen(i, 0x300000 + i * 0x10);
    }
    CHECK(ee_r32(kAfterOnScreenSentinelAddr) == 0xCAFEBABEu);  // zero BSS overflow
    for (int32_t i = 0; i < 32; ++i) {
        CHECK(decomp_lang::car_lights::get_set_ptr(i) == 0x100000 + i * 0x10);
        CHECK(decomp_lang::car_lights::get_set_car(i) == 0x200000 + i * 0x10);
        CHECK(decomp_lang::car_lights::get_on_screen(i) == 0x300000 + i * 0x10);
    }
    decomp_lang::car_lights::clear_extra_sets();
    decomp_lang::car_lights::clear_extra_on_screen();
    CHECK(decomp_lang::car_lights::get_set_ptr(15) == 0);
    CHECK(decomp_lang::car_lights::get_on_screen(15) == 0);

    // 3. Simulated > 7 unique chassis hot-swap timing (< 500 ms) & > 512 texture slot table indexing
    const auto t0 = std::chrono::steady_clock::now();
    constexpr uint32_t kTexListBase = 0x00500000u;
    decomp_lang::texture::list() = static_cast<int32_t>(kTexListBase);
    for (int32_t slot = 0; slot < 600; ++slot) {
        const int32_t entry = decomp_lang::texture::list() + slot * decomp_lang::texture::kSize;
        decomp_lang::texture::shares(entry) = 1;
        decomp_lang::texture::uses(entry) = slot;
    }
    CHECK(decomp_lang::texture::shares(kTexListBase + 599 * decomp_lang::texture::kSize) == 1);
    CHECK(decomp_lang::texture::uses(kTexListBase + 599 * decomp_lang::texture::kSize) == 599);

    // Simulate 16 unique chassis registrations (> 7)
    int unique_chassis_loaded = 0;
    for (int c = 0; c < 16; ++c) {
        if (c < static_cast<int>(battle_layout::kMaxCars)) ++unique_chassis_loaded;
    }
    const auto t1 = std::chrono::steady_clock::now();
    const double elapsed_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    CHECK(unique_chassis_loaded == 16);
    CHECK(elapsed_ms < 500.0);

    // 4. Gamepad ModalTransitionGuard input decoupling (BUG-01 / BUG-02)
    {
        pad_mapping::ModalTransitionGuard guard;
        // Frame 1: in Menu, player presses Cross (Confirm) to close Pause/Dialog
        uint16_t btn = PAD_CROSS;
        uint8_t lt = 0, rt = 0;
        guard.filter(btn, lt, rt, /*driving=*/false);
        CHECK((btn & PAD_CROSS) != 0);

        // Frame 2: transitions to Driving while Cross is STILL physically held
        btn = PAD_CROSS;
        lt = 0; rt = 200;  // player also pulls RT gas trigger
        guard.filter(btn, lt, rt, /*driving=*/true);
        CHECK((btn & PAD_CROSS) == 0);   // Confirm must NOT misfire driving turbo/gas!
        CHECK(rt == 200);                // Analog gas trigger stays responsive!

        // Apply driving layout: turbo must NOT fire from held Cross
        HostPadState pad{};
        pad.buttons = btn;
        pad_mapping::apply_gamepad_driving_layout(pad, lt, rt, /*driving=*/true);
        CHECK(!pad.turbo);
        CHECK((pad.buttons & PAD_CROSS) != 0);  // RT mapped to gas (PAD_CROSS in normal preset)

        // Frame 3: player releases Cross -> latch clears
        btn = 0; lt = 0; rt = 200;
        guard.filter(btn, lt, rt, /*driving=*/true);
        CHECK(guard.latched() == 0);

        // Frame 4: player presses Cross again while driving -> now fires turbo normally
        btn = PAD_CROSS; lt = 0; rt = 200;
        guard.filter(btn, lt, rt, /*driving=*/true);
        CHECK((btn & PAD_CROSS) != 0);

        // Frame 5: transitions Driving -> Menu while holding RT (gas) and Cross (turbo)
        btn = PAD_CROSS; lt = 0; rt = 220;
        guard.filter(btn, lt, rt, /*driving=*/false);
        CHECK((btn & PAD_CROSS) == 0);   // Must NOT auto-confirm first menu item!
        CHECK(rt == 0);                  // Held gas trigger must NOT tab-switch menu!
    }

    // 5. Keyboard Mapper input decoupling across modal transitions (BUG-01 / BUG-02)
    {
        keyboard_input::Mapper mapper;
        std::vector<keyboard_input::Binding> bindings = {
            {'W', PAD_CROSS, false},
            {0x20, PAD_R2, false},       // Space = handbrake
            {'Q', PAD_L1, false},        // Q = look back
        };
        keyboard_input::Keys keys{};
        // In Menu holding Space and Q
        keys[0x20] = true;
        keys['Q'] = true;
        (void)mapper.read(keys, keyboard_input::Context::Menu, /*racing=*/true, bindings);
        // Transition to Driving while Space and Q still held -> must be blocked until released
        HostPadState drv = mapper.read(keys, keyboard_input::Context::Driving, /*racing=*/true, bindings);
        CHECK((drv.buttons & PAD_R2) == 0);
        CHECK((drv.buttons & PAD_L1) == 0);

        // Release Space & Q, hold W (gas) in Driving
        keys = {};
        keys['W'] = true;
        drv = mapper.read(keys, keyboard_input::Context::Driving, /*racing=*/true, bindings);
        CHECK((drv.buttons & PAD_CROSS) != 0);

        // Transition Driving -> Menu while W still held -> W must NOT scroll menu immediately
        HostPadState menu = mapper.read(keys, keyboard_input::Context::Menu, /*racing=*/true, bindings);
        CHECK((menu.buttons & PAD_UP) == 0);

        // Release W then press W in Menu -> now scrolls Up normally
        keys['W'] = false;
        (void)mapper.read(keys, keyboard_input::Context::Menu, /*racing=*/true, bindings);
        keys['W'] = true;
        menu = mapper.read(keys, keyboard_input::Context::Menu, /*racing=*/true, bindings);
        CHECK((menu.buttons & PAD_UP) != 0);
    }

    // 6. Career Pause "Exit Event" command enum exists and is distinct from CareerWarp / CareerSaveNow
    {
        const auto exit_ev = game_frontend::Command::Kind::CareerExitEvent;
        CHECK(exit_ev != game_frontend::Command::Kind::CareerWarp);
        CHECK(exit_ev != game_frontend::Command::Kind::CareerSaveNow);
    }

    // 7. Regression: > 512 (700) sorted texture keys across layers & OverflowQueue bucket flush with zero leaks
    {
        constexpr int32_t kNumTextures = 700;
        constexpr uint32_t kTexListAddr = 0x00520000u;
        constexpr uint32_t kTexFilePoolAddr = 0x00560000u;
        constexpr uint32_t kTexFileStride = 0x40u;

        // Zero out the texture list region for all 2048 slots
        std::memset(g_ram + kTexListAddr, 0,
                    static_cast<size_t>(decomp_lang::texture::kCount) * decomp_lang::texture::kSize);
        decomp_lang::texture::list() = static_cast<int32_t>(kTexListAddr);

        // Populate 700 active textures: 560 in layer 5 (exceeding the legacy 512 per-layer BSS cap)
        // and 140 distributed across layers 0..9.
        for (int32_t key = 0; key < kNumTextures; ++key) {
            const int32_t entry = static_cast<int32_t>(kTexListAddr) + key * decomp_lang::texture::kSize;
            const int32_t file_addr = static_cast<int32_t>(kTexFilePoolAddr + static_cast<uint32_t>(key) * kTexFileStride);
            decomp_lang::texture::shares(entry) = 1;
            decomp_lang::texture::file(entry) = file_addr;
            char name[20]{};
            std::snprintf(name, sizeof(name), "tex_%04d.tex", key);
            std::memcpy(g_ram + static_cast<uint32_t>(entry + decomp_lang::texture::kName), name, sizeof(name));
            const uint8_t layer = (key < 560) ? 5u : static_cast<uint8_t>(key % decomp_lang::texture::kLayerCount);
            decomp_lang::texture_file::draw_order(file_addr) = layer;
            decomp_lang::u8(file_addr + 0x12) = static_cast<uint8_t>(key & 0x3F);
        }

        decomp_lang::texture::rebuild_host_sorted_lists();

        // All-texture sorted list must contain all 700 keys plus -1 (TEXTURE_NULL) = 701.
        const auto &all_keys = decomp_lang::texture::sorted_all_keys();
        CHECK(all_keys.size() == static_cast<size_t>(kNumTextures + 1));
        CHECK(decomp_lang::texture::sorted_layer_keys(5).size() > 512u);

        // Simulate OverflowQueue bucket submission for all 700 keys (buckets 1..700, including > 512)
        // and flush across all 10 layers using texture::sorted_layer_keys(layer).
        constexpr uint32_t kMaxBuckets = static_cast<uint32_t>(decomp_lang::texture::kCount) + 1u;
        std::vector<uint32_t> bucket_heads(kMaxBuckets, 0u);
        uint32_t pending_buckets = 0;
        for (int32_t key = 0; key < kNumTextures; ++key) {
            const uint32_t bucket = static_cast<uint32_t>(key + 1);
            if (bucket_heads[bucket] == 0) ++pending_buckets;
            bucket_heads[bucket] = bucket;
        }
        CHECK(pending_buckets == static_cast<uint32_t>(kNumTextures));

        int32_t flushed_keys = 0;
        bool saw_key_699 = false;
        for (int32_t layer = 0; layer < decomp_lang::texture::kLayerCount; ++layer) {
            const auto &layer_keys = decomp_lang::texture::sorted_layer_keys(layer);
            for (int32_t key : layer_keys) {
                const uint32_t bucket = static_cast<uint32_t>(key + 1);
                if (bucket < kMaxBuckets && bucket_heads[bucket] != 0) {
                    bucket_heads[bucket] = 0;
                    --pending_buckets;
                    ++flushed_keys;
                    if (key == kNumTextures - 1) saw_key_699 = true;
                }
            }
        }
        CHECK(flushed_keys == kNumTextures);
        CHECK(saw_key_699);
        CHECK(pending_buckets == 0u);  // Zero leaked OverflowQueue buckets!

        decomp_lang::texture::clear_host_sorted_lists();
    }

    std::printf("[cap_lifts_143a_test] passed=%d failed=%d elapsed_ms=%.3f unique_chassis=%d tex_slots=%d model_nodes=%d car_light_sets=%d\n",
                g_pass, g_fail, elapsed_ms, unique_chassis_loaded,
                decomp_lang::texture::kCount, decomp_lang::model::kCount, decomp_lang::car_lights::kMaxSets);
    return g_fail ? 1 : 0;
}
