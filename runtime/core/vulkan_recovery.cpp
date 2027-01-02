#include "vulkan_recovery.h"
#include "host_file.h"

#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <mutex>

namespace vulkan_recovery {
namespace {

std::mutex g_mu;
std::string g_marker_path;
std::string g_notice;
std::atomic<bool> g_first_frame_done{false};
std::atomic<bool> g_fell_back{false};

bool write_marker(const std::string &path) {
    if (path.empty()) return false;
    std::error_code ec;
    const auto p = host_path(path);
    if (p.has_parent_path()) std::filesystem::create_directories(p.parent_path(), ec);
    const std::string tmp_path = path + ".tmp";
    FILE *f = host_fopen(tmp_path.c_str(), "wb");
    if (!f) return false;
    static constexpr char kPayload[] = "vulkan_init_pending=1\n";
    const bool ok = std::fwrite(kPayload, 1, sizeof(kPayload) - 1, f) == sizeof(kPayload) - 1;
    const bool flushed = std::fflush(f) == 0;
    const bool closed = std::fclose(f) == 0;
    const auto tmp_p = host_path(tmp_path);
    if (!ok || !flushed || !closed) {
        std::filesystem::remove(tmp_p, ec);
        return false;
    }
    ec.clear();
    std::filesystem::rename(tmp_p, p, ec);
    if (ec) {
        std::filesystem::remove(tmp_p, ec);
        return false;
    }
    return true;
}

void remove_marker(const std::string &path) {
    if (path.empty()) return;
    std::error_code ec;
    std::filesystem::remove(host_path(path), ec);
}

bool marker_exists(const std::string &path) {
    if (path.empty()) return false;
    std::error_code ec;
    return std::filesystem::exists(host_path(path), ec);
}

}  // namespace

void suppress_problematic_vulkan_layers() {
#ifdef _WIN32
    // Known third-party implicit Vulkan layers that crash dxgi.dll during startup (eod.exe+0x3e91211).
    _putenv_s("DISABLE_RTSS_LAYER", "1");
    _putenv_s("DISABLE_VULKAN_OBS_CAPTURE", "1");
    _putenv_s("ENABLE_VULKAN_OBS_CAPTURE", "0");
    std::fprintf(stderr, "[vulkan] suppressed incompatible implicit Windows layers (RTSS/OBS)\n");
#endif
}

BootDecision begin_boot(const std::string &marker_path, const std::string &requested_renderer,
                        bool allow_d3d11_fallback) {
    BootDecision d;
    d.effective_renderer = requested_renderer;
    if (requested_renderer != "vulkan") {
        remove_marker(marker_path);
        return d;
    }
    if (marker_exists(marker_path)) {
        remove_marker(marker_path);
        if (allow_d3d11_fallback) {
            d.effective_renderer = "d3d11";
            d.fell_back_to_d3d11 = true;
            d.notice = "Vulkan crashed at startup, so the game switched to Direct3D 11. "
                       "You can turn Vulkan back on in Settings.";
            return d;
        }
    }
    write_marker(marker_path);
    return d;
}

void mark_first_frame_rendered(const std::string &marker_path) {
    remove_marker(marker_path);
}

void reenable_vulkan(const std::string &marker_path) {
    remove_marker(marker_path);
}

BootDecision init_for_process(const std::string &marker_dir, const std::string &requested_renderer) {
    suppress_problematic_vulkan_layers();
    std::string path;
    if (!marker_dir.empty()) {
        path = host_path_utf8(host_path(marker_dir) / "vulkan_init_pending.marker");
    }
#ifdef _WIN32
    constexpr bool kAllowD3D11Fallback = true;
#else
    constexpr bool kAllowD3D11Fallback = false;
#endif
    const BootDecision d = begin_boot(path, requested_renderer, kAllowD3D11Fallback);
    {
        std::lock_guard<std::mutex> lk(g_mu);
        g_marker_path = path;
        g_notice = d.notice;
    }
    g_first_frame_done.store(false, std::memory_order_release);
    g_fell_back.store(d.fell_back_to_d3d11, std::memory_order_release);
    if (d.fell_back_to_d3d11) {
        std::fprintf(stderr, "[vulkan] %s\n", d.notice.c_str());
    }
    return d;
}

void notify_first_frame() {
    if (g_first_frame_done.exchange(true, std::memory_order_acq_rel)) return;
    std::string path;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        path = g_marker_path;
    }
    mark_first_frame_rendered(path);
}

std::string last_notice() {
    std::lock_guard<std::mutex> lk(g_mu);
    return g_notice;
}

bool did_fallback_to_d3d11() {
    return g_fell_back.load(std::memory_order_acquire);
}

void request_reenable_vulkan() {
    std::string path;
    {
        std::lock_guard<std::mutex> lk(g_mu);
        path = g_marker_path;
        g_notice.clear();
    }
    g_fell_back.store(false, std::memory_order_release);
    reenable_vulkan(path);
}

}  // namespace vulkan_recovery
