#pragma once
// Wave 3 Phase 2 (RT-12, RT-13, RT-17, RT-18, RT-20, NFR-6, Q3=A):
// 100% Native Gamepad+KBM Online Hub state machine:
//   - Garage Code / LAN / Friends / Recent (zero CLI flags, zero INI edits)
//   - 2P Split-Screen Online ("Press A / Start to Join as P2")
//   - Post-Race Scoreboard & Eve Auto-Continue
//   - In-app Settings (replaces eodsetup.exe) + Unlock-All + opt-in Integrated Pack toggle
//   - EoD-themed Halo File Share / Mod Library ([Local] / [From <Host>], Toggle, Delete, Clear All Streamed)
//   - Host Skip/Kick & 1-click .eodshare Discord export prompt on >16MB relay cap
// Pure C++17 core (zero ImGui/SDL/OS deps; NFR-5).

#include "netplay_mod_stream.h"
#include "netplay_protocol_v3.h"
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace eod::ui_hub {

enum class Screen : uint8_t {
    Home = 0,
    OnlineJoin,
    OnlineLobby,
    FileShare,
    Settings,
    Scoreboard,
};

enum class NavInput : uint8_t {
    Up, Down, Left, Right, Accept, Back, P2Join, ExportShare, DeleteItem, ClearStreamed
};

struct FriendEntry {
    std::string name;
    std::string room_code;
    bool online = false;
};

struct HubSettings {
    bool classic_ps2_menus = false;
    bool unlock_all_cars_tracks = false;
    bool integrated_pack_enabled = false;
    bool widescreen_16_9 = true;
    std::string renderer = "vulkan"; // "vulkan" or "d3d11" (Win fallback)
};

class OnlineHubController {
public:
    void set_mods_root(const std::filesystem::path &root);
    Screen screen() const { return screen_; }
    int cursor() const { return cursor_; }
    const HubSettings &settings() const { return settings_; }
    HubSettings &settings_mut() { return settings_; }

    // 2P Split-Screen Online (RT-13 / RT-20)
    bool p2_joined() const { return p2_joined_; }
    const std::string &room_code() const { return room_code_; }
    const std::string &status_toast() const { return status_toast_; }
    bool relay_cap_exceeded_prompt() const { return relay_cap_prompt_; }

    void set_room_code(std::string code) { room_code_ = std::move(code); }
    void set_friends(std::vector<FriendEntry> friends) { friends_ = std::move(friends); }
    const std::vector<FriendEntry> &friends() const { return friends_; }

    // EoD File Share / Mod Library (Q3=A)
    void refresh_file_share();
    const std::vector<netplay::mod_stream::LibraryModEntry> &file_share_entries() const { return mods_; }
    void check_manifest_transport_cap(uint64_t total_bytes, bool via_relay);

    // Process pure Gamepad/KBM navigation input (zero CLI required).
    void on_input(NavInput input);
    void open_screen(Screen s);

    // Scoreboard snapshot (RT-18)
    void set_scoreboard(const netplay::v3::ScoreboardV3Message &sb) { scoreboard_ = sb; }
    const netplay::v3::ScoreboardV3Message &scoreboard() const { return scoreboard_; }

private:
    Screen screen_ = Screen::Home;
    int cursor_ = 0;
    bool p2_joined_ = false;
    bool relay_cap_prompt_ = false;
    std::string room_code_ = "EOD42";
    std::string status_toast_;
    std::filesystem::path mods_root_;
    HubSettings settings_{};
    std::vector<FriendEntry> friends_;
    std::vector<netplay::mod_stream::LibraryModEntry> mods_;
    netplay::v3::ScoreboardV3Message scoreboard_{};
};

} // namespace eod::ui_hub
