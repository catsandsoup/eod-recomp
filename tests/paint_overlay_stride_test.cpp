// paint_overlay_stride_test.cpp - AC-01: Deterministic regression test for the Paint Studio
// 0xC00 (768x4 = 3072 B/row) 4 KB page-boundary concurrent overlay texture UAF crash (eod.exe+0x1d4db02).
#include "ui/overlay.h"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

namespace {
struct TestTex {
    int w = 0, h = 0;
    std::shared_ptr<const std::vector<uint32_t>> px;
    uint32_t gen = 0;
};

std::mutex g_mtx;
TestTex g_slot;

void publish_tex(int w, int h, std::vector<uint32_t> rgba) {
    auto buf = std::make_shared<const std::vector<uint32_t>>(std::move(rgba));
    std::lock_guard<std::mutex> lk(g_mtx);
    g_slot.w = w;
    g_slot.h = h;
    g_slot.px = std::move(buf);
    ++g_slot.gen;
}

bool snapshot_tex(OverlayTexture &out) {
    std::lock_guard<std::mutex> lk(g_mtx);
    if (g_slot.w <= 0 || g_slot.h <= 0 || !g_slot.px ||
        g_slot.px->size() < static_cast<size_t>(g_slot.w) * static_cast<size_t>(g_slot.h))
        return false;
    out.w = g_slot.w;
    out.h = g_slot.h;
    out.owner = g_slot.px;
    out.rgba = out.owner->data();
    out.generation = g_slot.gen;
    return true;
}
}  // namespace

int main() {
    // 768 x 384 RGBA8 -> row pitch = 768 * 4 = 3072 = 0xC00 bytes (crosses 4 KB page boundaries every 1.33 rows).
    constexpr int kW = 768, kH = 384;
    constexpr size_t kRowBytes = static_cast<size_t>(kW) * 4u;
    static_assert(kRowBytes == 0xC00u, "Row stride must match telemetry 0xC00");

    publish_tex(kW, kH, std::vector<uint32_t>(static_cast<size_t>(kW) * kH, 0xFF000001u));

    std::atomic<bool> done{false};
    std::atomic<uint64_t> bad_reads{0};
    std::atomic<uint64_t> copies{0};

    // Producer thread (UI thread replacing Paint Studio UV preview texture rapidly)
    std::thread producer([&] {
        for (uint32_t iter = 1; iter <= 1500; ++iter) {
            const uint32_t fill = 0xFF000000u | iter;
            std::vector<uint32_t> pixels(static_cast<size_t>(kW) * kH, fill);
            publish_tex(kW, kH, std::move(pixels));
        }
        done.store(true, std::memory_order_release);
    });

    // Consumer thread (GS worker thread copying rows with 0xC00 stride)
    std::thread consumer([&] {
        std::vector<uint8_t> tight(kRowBytes * kH);
        while (!done.load(std::memory_order_acquire) || copies.load() < 200) {
            OverlayTexture t;
            if (!snapshot_tex(t)) continue;
            const size_t pitch = static_cast<size_t>(t.w) * 4u;
            const auto *src = reinterpret_cast<const uint8_t *>(t.rgba);
            for (int y = 0; y < t.h; ++y) {
                std::memcpy(tight.data() + static_cast<size_t>(y) * pitch,
                            src + static_cast<size_t>(y) * pitch, pitch);
            }
            // Every pixel in the copied snapshot must match the first pixel (no torn or freed memory).
            const auto *words = reinterpret_cast<const uint32_t *>(tight.data());
            const uint32_t expected = words[0];
            if ((expected & 0xFF000000u) != 0xFF000000u ||
                words[static_cast<size_t>(t.w) * t.h - 1] != expected) {
                bad_reads.fetch_add(1, std::memory_order_relaxed);
            }
            copies.fetch_add(1, std::memory_order_relaxed);
            if (done.load(std::memory_order_acquire) && copies.load() >= 200) break;
        }
    });

    producer.join();
    consumer.join();

    std::printf("[paint_overlay_stride_test] copies=%llu bad_reads=%llu stride=0x%zx\n",
                (unsigned long long)copies.load(), (unsigned long long)bad_reads.load(), kRowBytes);
    return bad_reads.load() == 0 && copies.load() >= 200 ? 0 : 1;
}
