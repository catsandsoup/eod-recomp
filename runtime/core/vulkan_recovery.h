// vulkan_recovery.h - Windows startup Vulkan layer suppression + pre-init crash marker -> D3D11 auto-fallback.
// Addresses eod.exe+0x3e91211 (RTSS/OBS implicit Vulkan layers crashing dxgi.dll before first frame).
#pragma once
#include <string>

namespace vulkan_recovery {

struct BootDecision {
    std::string effective_renderer;
    bool fell_back_to_d3d11 = false;
    std::string notice;
};

// Suppresses known broken third-party implicit Vulkan layers on Windows (RTSS, OBS).
// No-op on non-Windows platforms.
void suppress_problematic_vulkan_layers();

// Evaluates pre-init crash marker before Vulkan init.
// - If requested_renderer == "vulkan" and marker exists from a prior pre-first-frame crash:
//   - If allow_d3d11_fallback is true (Windows runtime / unit tests), returns effective_renderer = "d3d11",
//     sets fell_back_to_d3d11 = true and a plain-English notice, and clears the pending marker.
// - Otherwise if effective_renderer == "vulkan", writes the pending marker atomically so a crash
//   before the first presented frame is detected on the next boot.
BootDecision begin_boot(const std::string &marker_path, const std::string &requested_renderer,
                        bool allow_d3d11_fallback);

// Called once the first frame is presented cleanly: removes the pending marker.
void mark_first_frame_rendered(const std::string &marker_path);

// Called when the player re-enables Vulkan in Settings: clears any stale marker/fallback state.
void reenable_vulkan(const std::string &marker_path);

// Process-wide helpers wired into runtime/main.cpp, gs_vulkan.cpp, and Settings UI.
BootDecision init_for_process(const std::string &marker_dir, const std::string &requested_renderer);
void notify_first_frame();
std::string last_notice();
bool did_fallback_to_d3d11();
void request_reenable_vulkan();

}  // namespace vulkan_recovery
