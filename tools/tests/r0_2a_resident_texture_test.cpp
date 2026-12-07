// r0_2a_resident_texture_test.cpp - Automated regression tests for R0.2a
// Resident Native GPU Texture & Shadow GS VRAM Registry (runtime/gs/resident_vram.h).
#include "gs/resident_vram.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace {

int g_failures = 0;

void check(bool cond, const char *msg, int line) {
    if (!cond) {
        std::fprintf(stderr, "[FAIL] line %d: %s\n", line, msg);
        g_failures++;
    }
}

#define CHECK(expr) check((expr), #expr, __LINE__)

void test_shadow_upload_and_ref_fast_path() {
    gs::ShadowVram sv(16ull << 20);
    std::vector<uint8_t> tex_a(8192, 0x3Au);
    for (size_t i = 0; i < tex_a.size(); ++i) tex_a[i] = uint8_t((i * 131u + 17u) & 0xFFu);

    gs::ShadowUploadMeta meta_a{0x2BC4, 1, 0x00, 64, 32, uint32_t(tex_a.size())};
    int mat_calls = 0;
    auto mat_fn = [&](const gs::ShadowUploadMeta &, const uint8_t *) { mat_calls++; };

    const uint64_t h1 = sv.record_upload(meta_a, tex_a.data(), 32, 10, mat_fn);
    CHECK(h1 != 0);
    CHECK(mat_calls == 0);
    CHECK(sv.stats().uploads_shadowed == 1);
    CHECK(sv.stats().bytes_skipped == 8192);
    CHECK(sv.page_has_shadow(0x2BC4 >> 5));

    const gs::ShadowSlot *s = sv.lookup_slot(0x2BC4);
    CHECK(s != nullptr);
    CHECK(s->active && !s->materialized);
    CHECK(s->upload_hash == h1);
    CHECK(s->linear_bytes != nullptr);

    // Re-upload identical texture via zero-copy ref fast path.
    CHECK(sv.record_upload_ref(meta_a, h1, 32, 11, mat_fn));
    CHECK(sv.stats().uploads_ref_fast == 1);
    CHECK(sv.stats().linear_store_hits == 1);
    CHECK(mat_calls == 0);

    // Materialize on demand (first-time GPU decode or legacy GS reader).
    sv.materialize_slot(0x2BC4, mat_fn);
    CHECK(mat_calls == 1);
    CHECK(sv.lookup_slot(0x2BC4)->materialized);

    // Second materialize is a no-op.
    sv.materialize_slot(0x2BC4, mat_fn);
    CHECK(mat_calls == 1);
}

void test_resident_key_sensitivity() {
    gs::ShadowVram sv(16ull << 20);
    std::vector<uint8_t> tex(8192, 0x11u);
    std::vector<uint8_t> tex_damaged = tex;
    tex_damaged[4097] ^= 0x01u;  // 1-bit car damage change

    gs::ShadowUploadMeta meta{0x2BC4, 1, 0x00, 64, 32, uint32_t(tex.size())};
    auto noop = [](const gs::ShadowUploadMeta &, const uint8_t *) {};

    sv.record_upload(meta, tex.data(), 32, 1, noop);
    const gs::ShadowSlot *s0 = sv.lookup_slot(0x2BC4);
    const uint32_t tbw1 = 1, tbw2 = 2;
    const uint64_t k_base = gs::resident_texture_key(&s0, &tbw1, 1, 0x14, 128, 128, 0xAAAABBBBCCCCDDDDull, 0);
    const uint64_t k_same = gs::resident_texture_key(&s0, &tbw1, 1, 0x14, 128, 128, 0xAAAABBBBCCCCDDDDull, 0);
    const uint64_t k_tbw  = gs::resident_texture_key(&s0, &tbw2, 1, 0x14, 128, 128, 0xAAAABBBBCCCCDDDDull, 0);
    const uint64_t k_clut = gs::resident_texture_key(&s0, &tbw1, 1, 0x14, 128, 128, 0x1111222233334444ull, 0);
    const uint64_t k_fmt  = gs::resident_texture_key(&s0, &tbw1, 1, 0x13, 128, 128, 0xAAAABBBBCCCCDDDDull, 0);
    const uint64_t k_texa = gs::resident_texture_key(&s0, &tbw1, 1, 0x14, 128, 128, 0xAAAABBBBCCCCDDDDull, 0x8000u);

    CHECK(k_base == k_same);
    CHECK(k_base != k_tbw);   // Different sampling pitch (tbw) MUST produce different key
    CHECK(k_base != k_clut);  // Different CLUT palette MUST produce different key
    CHECK(k_base != k_fmt);   // Different PSM MUST produce different key
    CHECK(k_base != k_texa);  // Different TEXA MUST produce different key

    // Dynamic single-bit texture mutation MUST produce different upload_hash and resident_key.
    sv.record_upload(meta, tex_damaged.data(), 32, 2, noop);
    const gs::ShadowSlot *s1 = sv.lookup_slot(0x2BC4);
    const uint64_t k_dmg = gs::resident_texture_key(&s1, &tbw1, 1, 0x14, 128, 128, 0xAAAABBBBCCCCDDDDull, 0);
    CHECK(k_base != k_dmg);
}

void test_partial_overwrite_and_page_invalidation() {
    gs::ShadowVram sv(16ull << 20);
    std::vector<uint8_t> big(8192, 0x55u);
    std::vector<uint8_t> small(2048, 0xAAu);

    gs::ShadowUploadMeta meta_big{0x2000, 1, 0x00, 64, 32, uint32_t(big.size())};
    gs::ShadowUploadMeta meta_small{0x2008, 1, 0x00, 32, 16, uint32_t(small.size())};

    int mat_big = 0, mat_small = 0;
    auto mat_fn = [&](const gs::ShadowUploadMeta &m, const uint8_t *) {
        if (m.dbp == 0x2000) mat_big++;
        if (m.dbp == 0x2008) mat_small++;
    };

    // Upload big (32 blocks at 0x2000..0x201F).
    sv.record_upload(meta_big, big.data(), 32, 1, mat_fn);
    CHECK(mat_big == 0);

    // Partial overwrite by small (8 blocks at 0x2008..0x200F) MUST materialize big first
    // so untouched blocks [0x2000..0x2007] and [0x2010..0x201F] are preserved in gs::vram[].
    sv.record_upload(meta_small, small.data(), 8, 2, mat_fn);
    CHECK(mat_big == 1);
    CHECK(sv.lookup_slot(0x2000) == nullptr);
    CHECK(sv.lookup_slot(0x2008) != nullptr);
    CHECK(mat_small == 0);

    // Page invalidation (e.g., non-shadow write or local->local dest) materializes before drop.
    sv.invalidate_pages(0x2008 >> 5, 1, true, mat_fn);
    CHECK(mat_small == 1);
    CHECK(sv.lookup_slot(0x2008) == nullptr);
    CHECK(!sv.page_has_shadow(0x2008 >> 5));
}

void test_budget_eviction_safety() {
    // Tiny 16 KB store budget: inserting 3x 8 KB unique textures forces eviction.
    gs::ShadowVram sv(16384);
    std::vector<uint8_t> a(8192, 0x01u), b(8192, 0x02u), c(8192, 0x03u);
    int mat_count = 0;
    auto mat_fn = [&](const gs::ShadowUploadMeta &, const uint8_t *) { mat_count++; };

    const uint64_t ha = sv.record_upload({0x1000, 1, 0, 64, 32, 8192}, a.data(), 32, 1, mat_fn);
    sv.record_upload({0x1020, 1, 0, 64, 32, 8192}, b.data(), 32, 2, mat_fn);
    CHECK(mat_count == 0);

    // Third unique 8 KB upload exceeds 16 KB cap -> must materialize active unmaterialized slots (a, b)
    // before rotating store so no dangling pointers remain, while keeping prev_entries_ alive for
    // in-flight async EE->GS upload refs from the previous epoch.
    sv.record_upload({0x1040, 1, 0, 64, 32, 8192}, c.data(), 32, 3, mat_fn);
    CHECK(mat_count == 2);
    CHECK(sv.store().evictions() == 1);
    CHECK(sv.lookup_slot(0x1000)->materialized);
    CHECK(sv.lookup_slot(0x1020)->materialized);
    CHECK(!sv.lookup_slot(0x1040)->materialized);

    // Ref lookup for 'ha' from the immediately preceding epoch STILL succeeds (async race safety).
    CHECK(sv.record_upload_ref({0x1000, 1, 0, 64, 32, 8192}, ha, 32, 4, mat_fn));

    // After a second budget rotation (d, e), 'ha' is fully evicted and returns false cleanly.
    std::vector<uint8_t> d(8192, 0x04u), e(8192, 0x05u);
    sv.record_upload({0x1060, 1, 0, 64, 32, 8192}, d.data(), 32, 5, mat_fn);
    sv.record_upload({0x1080, 1, 0, 64, 32, 8192}, e.data(), 32, 6, mat_fn);
    CHECK(sv.store().evictions() == 2);
    CHECK(!sv.record_upload_ref({0x1000, 1, 0, 64, 32, 8192}, ha, 32, 7, mat_fn));

    // Full exhaustive hash_linear_upload catches 1-bit edits at any interior byte of a 32 KB texture.
    std::vector<uint8_t> big_tex(32768, 0x5Au);
    const gs::ShadowUploadMeta big_meta{0x2000, 2, 0x13, 256, 128, 32768};
    const uint64_t bh0 = gs::hash_linear_upload(big_meta, big_tex.data());
    for (size_t pos : {size_t(0), size_t(123), size_t(4099), size_t(16385), size_t(32767)}) {
        big_tex[pos] ^= 0x01u;
        CHECK(gs::hash_linear_upload(big_meta, big_tex.data()) != bh0);
        big_tex[pos] ^= 0x01u;
    }
}

void test_fast_fingerprint() {
    // <= 1024 bytes (CLUTs): 100% exhaustive — any single-byte flip anywhere is caught.
    std::vector<uint8_t> clut(1024, 0x42u);
    const uint64_t fp0 = gs::fast_upload_fingerprint(clut.data(), uint32_t(clut.size()));
    for (size_t pos : {size_t(0), size_t(17), size_t(511), size_t(1023)}) {
        clut[pos] ^= 0x80u;
        CHECK(gs::fast_upload_fingerprint(clut.data(), uint32_t(clut.size())) != fp0);
        clut[pos] ^= 0x80u;
    }

    // > 1024 bytes: head/tail/strided changes are caught.
    std::vector<uint8_t> tex(32768, 0x77u);
    const uint64_t tfp0 = gs::fast_upload_fingerprint(tex.data(), uint32_t(tex.size()));
    tex[0] ^= 1;
    CHECK(gs::fast_upload_fingerprint(tex.data(), uint32_t(tex.size())) != tfp0);
    tex[0] ^= 1;
    tex[32767] ^= 1;
    CHECK(gs::fast_upload_fingerprint(tex.data(), uint32_t(tex.size())) != tfp0);
    tex[32767] ^= 1;
    CHECK(gs::fast_upload_fingerprint(tex.data(), uint32_t(tex.size())) == tfp0);
}

}  // namespace

int main() {
    test_shadow_upload_and_ref_fast_path();
    test_resident_key_sensitivity();
    test_partial_overwrite_and_page_invalidation();
    test_budget_eviction_safety();
    test_fast_fingerprint();
    if (g_failures) {
        std::fprintf(stderr, "r0_2a_resident_texture_test: %d FAILED\n", g_failures);
        return 1;
    }
    std::printf("r0_2a_resident_texture_test: ALL PASS\n");
    return 0;
}
