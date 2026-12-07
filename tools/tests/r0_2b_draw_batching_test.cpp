// tools/tests/r0_2b_draw_batching_test.cpp
// R0.2b automated regression test for Static Mega-VBO + Merged Draw Batcher (runtime/render/draw_batcher.h).
#include "render/draw_batcher.h"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <vector>

using namespace native::batch;

namespace {

int g_checks = 0;
int g_failures = 0;

#define CHECK(expr)                                                                 \
    do {                                                                            \
        ++g_checks;                                                                 \
        if (!(expr)) {                                                              \
            std::fprintf(stderr, "FAIL line %d: %s\n", __LINE__, #expr);            \
            ++g_failures;                                                           \
        }                                                                           \
    } while (0)

BatchItemMeta make_item(uint32_t idx, uint64_t pipe, uintptr_t tex, uint32_t pc_tag,
                        bool opaque_reorderable, bool eligible = true, bool is_second = false,
                        uint32_t mega_page = 0, int32_t sc_x1 = 5120, bool static_queue = false) {
    BatchItemMeta m{};
    m.item_index = idx;
    m.pipe_id = pipe;
    m.tex_set = tex;
    m.scene_input = 0;
    m.mega_page = eligible ? mega_page : ~0u;
    m.sc[0] = 0;
    m.sc[1] = 0;
    m.sc[2] = sc_x1;
    m.sc[3] = 2880;
    m.pc_words[0] = 0x3F800000u;
    m.pc_words[1] = pc_tag;
    m.pc_words[31] = is_second ? 0x80000000u : 0u;
    m.first_instance = idx;
    m.batch_eligible = eligible;
    m.static_queue = static_queue;
    m.opaque_reorderable = eligible && opaque_reorderable && !is_second;
    m.is_second = is_second;
    m.key_hash = compute_batch_key_hash(m);
    return m;
}

void verify_bijection(const std::vector<BatchItemMeta> &items, const std::vector<BatchRun> &runs, uint32_t n) {
    CHECK(items.size() == n);
    std::vector<uint8_t> seen(n, 0);
    uint32_t covered = 0;
    for (const auto &r : runs) {
        CHECK(r.first_meta == covered);
        CHECK(r.count >= 1u);
        CHECK(r.merged == (r.count > 1u));
        for (uint32_t k = 0; k < r.count; ++k) {
            const uint32_t idx = items[r.first_meta + k].item_index;
            CHECK(idx < n);
            if (idx < n) {
                CHECK(seen[idx] == 0);
                seen[idx] = 1;
            }
            if (k > 0) {
                CHECK(items[r.first_meta].batch_eligible);
                CHECK(items[r.first_meta + k].batch_eligible);
                CHECK(same_batch_key(items[r.first_meta], items[r.first_meta + k]));
            }
        }
        covered += r.count;
    }
    CHECK(covered == n);
}

void test_empty_and_single() {
    BatchScratch scratch;
    std::vector<BatchItemMeta> items;
    std::vector<BatchRun> runs;
    build_draw_batches(items, runs, scratch);
    CHECK(runs.empty());

    items.push_back(make_item(0, 1, 100, 1, true));
    build_draw_batches(items, runs, scratch);
    CHECK(runs.size() == 1);
    CHECK(!runs[0].merged);
    verify_bijection(items, runs, 1);
}

void test_opaque_interleaved_grouping() {
    BatchScratch scratch;
    std::vector<BatchItemMeta> items = {
        make_item(0, 1, 100, 1, true),
        make_item(1, 1, 200, 1, true),
        make_item(2, 1, 100, 1, true),
        make_item(3, 1, 200, 1, true),
        make_item(4, 1, 100, 1, true),
    };
    std::vector<BatchRun> runs;
    build_draw_batches(items, runs, scratch);
    CHECK(runs.size() == 2);
    CHECK(runs[0].count == 3 && runs[0].merged);
    CHECK(runs[1].count == 2 && runs[1].merged);
    // First-seen key order preserved: tex 100 then tex 200, stable within each group.
    CHECK(items[0].item_index == 0 && items[1].item_index == 2 && items[2].item_index == 4);
    CHECK(items[3].item_index == 1 && items[4].item_index == 3);
    verify_bijection(items, runs, 5);
}

void test_blended_order_preserved_and_barrier() {
    BatchScratch scratch;
    // Blended items [A, B, A] must NOT reorder, but adjacent [B, B] merges.
    std::vector<BatchItemMeta> items = {
        make_item(0, 2, 100, 1, false),
        make_item(1, 2, 200, 1, false),
        make_item(2, 2, 200, 1, false),
        make_item(3, 2, 100, 1, false),
    };
    std::vector<BatchRun> runs;
    build_draw_batches(items, runs, scratch);
    CHECK(runs.size() == 3);
    CHECK(runs[0].count == 1 && items[0].item_index == 0);
    CHECK(runs[1].count == 2 && runs[1].merged && items[1].item_index == 1 && items[2].item_index == 2);
    CHECK(runs[2].count == 1 && items[3].item_index == 3);
    verify_bijection(items, runs, 4);

    // Opaque items MUST NOT cross a blended barrier.
    items = {
        make_item(0, 1, 100, 1, true),
        make_item(1, 1, 200, 1, true),
        make_item(2, 2, 300, 1, false), // blended barrier
        make_item(3, 1, 100, 1, true),
    };
    build_draw_batches(items, runs, scratch);
    CHECK(runs.size() == 4);
    CHECK(items[2].item_index == 2);
    CHECK(items[3].item_index == 3);
    verify_bijection(items, runs, 4);
}

void test_afail_pair_deinterleaving() {
    BatchScratch scratch;
    // 4 foliage/fence leaves with Primary + Secondary (AFAIL) interleaved: 8 draws -> 2 draws.
    std::vector<BatchItemMeta> items;
    for (uint32_t k = 0; k < 4; ++k) {
        items.push_back(make_item(k * 2,     0xC1, 500, 7, false, true, false));
        items.push_back(make_item(k * 2 + 1, 0x82, 500, 7, false, true, true));
    }
    std::vector<BatchRun> runs;
    build_draw_batches(items, runs, scratch);
    CHECK(runs.size() == 2);
    CHECK(runs[0].count == 4 && runs[0].merged);
    CHECK(runs[1].count == 4 && runs[1].merged);
    // All primaries before all secondaries
    for (uint32_t k = 0; k < 4; ++k) {
        CHECK(!items[k].is_second);
        CHECK(items[4 + k].is_second);
    }
    verify_bijection(items, runs, 8);
}

void test_key_mismatches_never_merge() {
    BatchScratch scratch;
    std::vector<BatchItemMeta> items = {
        make_item(0, 1, 100, 1, true, true, false, 0, 5120, false),
        make_item(1, 2, 100, 1, true, true, false, 0, 5120, false), // diff pipe
        make_item(2, 1, 101, 1, true, true, false, 0, 5120, false), // diff tex
        make_item(3, 1, 100, 2, true, true, false, 0, 5120, false), // diff pc
        make_item(4, 1, 100, 1, true, true, false, 1, 5120, false), // diff mega_page
        make_item(5, 1, 100, 1, true, true, false, 0, 2560, false), // diff scissor
        make_item(6, 1, 100, 1, true, true, false, 0, 5120, true),  // diff static_queue
        make_item(7, 1, 100, 1, true, false, false, 0, 5120, false), // ineligible
    };
    std::vector<BatchRun> runs;
    build_draw_batches(items, runs, scratch);
    CHECK(runs.size() == items.size());
    for (const auto &r : runs) CHECK(!r.merged);
    verify_bijection(items, runs, (uint32_t)items.size());
}

void test_realistic_16car_eagan_batching() {
    BatchScratch scratch;
    std::vector<BatchItemMeta> items;
    uint32_t id = 0;
    // 1,200 static opaque world chunks across 45 materials (interleaved across LODs/passes)
    for (uint32_t i = 0; i < 1200; ++i) {
        items.push_back(make_item(id++, 0xF000C0u, 1000 + (i % 45), 42, true));
    }
    // 120 AFAIL fence/tree chunks (60 pairs across 3 textures)
    for (uint32_t t = 0; t < 3; ++t) {
        for (uint32_t k = 0; k < 20; ++k) {
            items.push_back(make_item(id++, 0xF000C1u, 2000 + t, 42, false, true, false));
            items.push_back(make_item(id++, 0xF00082u, 2000 + t, 42, false, true, true));
        }
    }
    // 16 cars x 25 VU1 chunks (5 textures per car, unique model matrix pc_tag per car)
    for (uint32_t car = 0; car < 16; ++car) {
        for (uint32_t ch = 0; ch < 25; ++ch) {
            items.push_back(make_item(id++, 0xF000C0u, 3000 + (ch % 5), 1000 + car, true));
        }
    }
    std::vector<BatchRun> runs;
    build_draw_batches(items, runs, scratch);
    // Expected: 45 world + 6 AFAIL + 80 car = 131 draws from 1,720 items (-92.4%!)
    std::fprintf(stderr, "[r0_2b_draw_batching_test] 16-car Eagan sim: %u items -> %zu draws\n",
                 id, runs.size());
    CHECK(runs.size() == 131);
    verify_bijection(items, runs, id);

    // Run a second smaller flush reusing the exact same BatchScratch to verify zero stale state.
    items.clear();
    items.push_back(make_item(0, 1, 999, 5, true));
    items.push_back(make_item(1, 1, 999, 5, true));
    build_draw_batches(items, runs, scratch);
    CHECK(runs.size() == 1 && runs[0].count == 2 && runs[0].merged);
    verify_bijection(items, runs, 2);
}

}  // namespace

int main() {
    test_empty_and_single();
    test_opaque_interleaved_grouping();
    test_blended_order_preserved_and_barrier();
    test_afail_pair_deinterleaving();
    test_key_mismatches_never_merge();
    test_realistic_16car_eagan_batching();
    std::fprintf(stderr, "[r0_2b_draw_batching_test] %d checks, %d failures\n", g_checks, g_failures);
    return g_failures ? 1 : 0;
}
