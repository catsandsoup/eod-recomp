// vulkan_recovery_test.cpp - AC-01: Tests Windows startup Vulkan pre-init crash marker -> D3D11 auto-fallback
// state machine (clean boot, single pre-frame crash -> D3D11 fallback with notice, Settings re-enable Vulkan).
#include "core/vulkan_recovery.h"

#include <cstdio>
#include <filesystem>
#include <string>

static int g_pass = 0, g_fail = 0;
#define CHECK(cond) do { \
    if (cond) { ++g_pass; } \
    else { \
        std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        ++g_fail; \
    } \
} while (0)

int main() {
    namespace fs = std::filesystem;
    const fs::path tmp = fs::temp_directory_path() / "eod_vulkan_recovery_test";
    std::error_code ec;
    fs::remove_all(tmp, ec);
    fs::create_directories(tmp, ec);
    const std::string marker = (tmp / "vulkan_init_pending.marker").string();

    // 1. Clean boot: requests vulkan -> writes marker, uses vulkan, no fallback notice
    {
        const auto d = vulkan_recovery::begin_boot(marker, "vulkan", true);
        CHECK(d.effective_renderer == "vulkan");
        CHECK(!d.fell_back_to_d3d11);
        CHECK(d.notice.empty());
        CHECK(fs::exists(marker));
        CHECK(!fs::exists(marker + ".tmp"));
        // First frame rendered -> marker cleared
        vulkan_recovery::mark_first_frame_rendered(marker);
        CHECK(!fs::exists(marker));
        CHECK(!fs::exists(marker + ".tmp"));
    }

    // 2. Subsequent clean boot after first-frame clear -> stays on vulkan
    {
        const auto d = vulkan_recovery::begin_boot(marker, "vulkan", true);
        CHECK(d.effective_renderer == "vulkan");
        CHECK(!d.fell_back_to_d3d11);
        CHECK(fs::exists(marker));
        // Simulate crash BEFORE first frame (do NOT call mark_first_frame_rendered)
    }

    // 3. Next boot detects leftover marker -> auto-fallback to D3D11 with plain-English notice
    {
        const auto d = vulkan_recovery::begin_boot(marker, "vulkan", true);
        CHECK(d.effective_renderer == "d3d11");
        CHECK(d.fell_back_to_d3d11);
        CHECK(d.notice.find("Direct3D 11") != std::string::npos);
        CHECK(!fs::exists(marker));
    }

    // 4. Player re-enables Vulkan in Settings -> next boot tries Vulkan again cleanly
    {
        vulkan_recovery::reenable_vulkan(marker);
        CHECK(!fs::exists(marker));
        const auto d = vulkan_recovery::begin_boot(marker, "vulkan", true);
        CHECK(d.effective_renderer == "vulkan");
        CHECK(!d.fell_back_to_d3d11);
        vulkan_recovery::mark_first_frame_rendered(marker);
        CHECK(!fs::exists(marker));
    }

    // 5. Non-Windows (allow_d3d11_fallback == false) clears stale marker and stays on vulkan
    {
        vulkan_recovery::begin_boot(marker, "vulkan", false);
        CHECK(fs::exists(marker));
        const auto d = vulkan_recovery::begin_boot(marker, "vulkan", false);
        CHECK(d.effective_renderer == "vulkan");
        CHECK(!d.fell_back_to_d3d11);
        vulkan_recovery::mark_first_frame_rendered(marker);
    }

    fs::remove_all(tmp, ec);
    std::printf("[vulkan_recovery_test] passed=%d failed=%d\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
