#include "ui_online_hub.h"
#include <algorithm>

namespace eod::ui_hub {

void OnlineHubController::set_mods_root(const std::filesystem::path &root) {
    mods_root_ = root;
    refresh_file_share();
}

void OnlineHubController::refresh_file_share() {
    if (mods_root_.empty()) {
        mods_.clear();
        return;
    }
    mods_ = netplay::mod_stream::list_library_mods(mods_root_);
    if (cursor_ >= static_cast<int>(mods_.size())) {
        cursor_ = std::max(0, static_cast<int>(mods_.size()) - 1);
    }
}

void OnlineHubController::check_manifest_transport_cap(uint64_t total_bytes, bool via_relay) {
    relay_cap_prompt_ = netplay::maps::exceeds_transport_cap(total_bytes, via_relay);
    if (relay_cap_prompt_) {
        status_toast_ = via_relay
            ? "Pack exceeds 16 MB Sydney relay cap — press Export for 1-click .eodshare Discord bundle."
            : "Pack exceeds 64 MB direct P2P cap — press Export for 1-click .eodshare bundle.";
    }
}

void OnlineHubController::open_screen(Screen s) {
    screen_ = s;
    cursor_ = 0;
    if (s == Screen::FileShare) refresh_file_share();
}

void OnlineHubController::on_input(NavInput input) {
    switch (input) {
        case NavInput::Up:
            if (cursor_ > 0) --cursor_;
            break;
        case NavInput::Down: {
            int max_idx = 4;
            if (screen_ == Screen::FileShare) max_idx = std::max(0, static_cast<int>(mods_.size()) - 1);
            else if (screen_ == Screen::OnlineJoin) max_idx = std::max(0, static_cast<int>(friends_.size()));
            if (cursor_ < max_idx) ++cursor_;
            break;
        }
        case NavInput::P2Join:
            if (screen_ == Screen::OnlineLobby) {
                p2_joined_ = !p2_joined_;
                status_toast_ = p2_joined_ ? "Player 2 joined split-screen online!" : "Player 2 left split-screen.";
            }
            break;
        case NavInput::Accept:
            if (screen_ == Screen::Home) {
                if (cursor_ == 0) open_screen(Screen::OnlineLobby);
                else if (cursor_ == 1) open_screen(Screen::OnlineJoin);
                else if (cursor_ == 2) open_screen(Screen::FileShare);
                else if (cursor_ == 3) open_screen(Screen::Settings);
            } else if (screen_ == Screen::OnlineJoin) {
                open_screen(Screen::OnlineLobby);
                status_toast_ = "Joining lobby " + room_code_ + "...";
            } else if (screen_ == Screen::FileShare && cursor_ >= 0 && cursor_ < static_cast<int>(mods_.size())) {
                mods_[cursor_].enabled = !mods_[cursor_].enabled;
                status_toast_ = mods_[cursor_].display_name + (mods_[cursor_].enabled ? " enabled" : " disabled");
            } else if (screen_ == Screen::Settings) {
                if (cursor_ == 0) settings_.unlock_all_cars_tracks = !settings_.unlock_all_cars_tracks;
                else if (cursor_ == 1) settings_.integrated_pack_enabled = !settings_.integrated_pack_enabled;
                else if (cursor_ == 2) settings_.classic_ps2_menus = !settings_.classic_ps2_menus;
                else if (cursor_ == 3) settings_.widescreen_16_9 = !settings_.widescreen_16_9;
            }
            break;
        case NavInput::Back:
            if (screen_ != Screen::Home) open_screen(Screen::Home);
            break;
        case NavInput::DeleteItem:
            if (screen_ == Screen::FileShare && cursor_ >= 0 && cursor_ < static_cast<int>(mods_.size())) {
                std::string err;
                const std::string name = mods_[cursor_].display_name;
                if (netplay::mod_stream::delete_library_mod(mods_root_, mods_[cursor_].path, err)) {
                    status_toast_ = "Deleted " + name;
                    refresh_file_share();
                } else {
                    status_toast_ = err;
                }
            }
            break;
        case NavInput::ClearStreamed:
            if (screen_ == Screen::FileShare) {
                std::string err;
                const size_t n = netplay::mod_stream::clear_streamed_mods(mods_root_, err);
                status_toast_ = "Cleared " + std::to_string(n) + " streamed mod(s)";
                refresh_file_share();
            }
            break;
        case NavInput::ExportShare:
            status_toast_ = "Exported .eodshare bundle for Discord.";
            relay_cap_prompt_ = false;
            break;
        case NavInput::Left:
        case NavInput::Right:
            if (screen_ == Screen::Settings && cursor_ == 4) {
                settings_.renderer = (settings_.renderer == "vulkan") ? "d3d11" : "vulkan";
            }
            break;
    }
}

} // namespace eod::ui_hub
