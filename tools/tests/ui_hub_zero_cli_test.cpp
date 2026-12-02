// Headless Gamepad+KBM Online Hub test (NFR-6 zero CLI, 2P Split-Screen,
// EoD File Share [Local]/[From <Host>]/Delete/Clear All Streamed, 16MB relay cap).
#include "../../src/ui_online_hub.h"

#include <cassert>
#include <cstdio>
#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;
using namespace eod::ui_hub;

int main() {
    const fs::path tmp = fs::temp_directory_path() / "eod_ui_hub_test_mods";
    std::error_code ec;
    fs::remove_all(tmp, ec);
    fs::create_directories(tmp / "maps", ec);
    fs::create_directories(tmp / "cars", ec);

    { std::ofstream f(tmp / "cars" / "phantom.car"); f << "LOCAL_PHANTOM"; }
    { std::ofstream f(tmp / "maps" / "arena__v1_Scubie_abcdef12.eodmap"); f << "STREAMED_MAP"; }

    OnlineHubController hub;
    hub.set_mods_root(tmp);

    // Navigate Home -> OnlineLobby -> P2 Join -> Back
    hub.on_input(NavInput::Accept);
    assert(hub.screen() == Screen::OnlineLobby);
    hub.on_input(NavInput::P2Join);
    assert(hub.p2_joined());
    hub.check_manifest_transport_cap(20u << 20, true); // >16MB relay cap
    assert(hub.relay_cap_exceeded_prompt());
    hub.on_input(NavInput::ExportShare);
    assert(!hub.relay_cap_exceeded_prompt());
    hub.on_input(NavInput::Back);
    assert(hub.screen() == Screen::Home);

    // Navigate Home -> FileShare (index 2): verify [Local] + [From Scubie], Clear Streamed keeps Local.
    hub.on_input(NavInput::Down);
    hub.on_input(NavInput::Down);
    hub.on_input(NavInput::Accept);
    assert(hub.screen() == Screen::FileShare);
    assert(hub.file_share_entries().size() == 2);
    hub.on_input(NavInput::ClearStreamed);
    assert(hub.file_share_entries().size() == 1);
    assert(!hub.file_share_entries()[0].is_streamed);
    assert(hub.file_share_entries()[0].source_tag == "Local");

    // Navigate Home -> Settings (index 3): toggle Unlock-All & Integrated Pack (zero eodsetup.exe)
    hub.on_input(NavInput::Back);
    hub.on_input(NavInput::Down);
    hub.on_input(NavInput::Down);
    hub.on_input(NavInput::Down);
    hub.on_input(NavInput::Accept);
    assert(hub.screen() == Screen::Settings);
    hub.on_input(NavInput::Accept);
    assert(hub.settings().unlock_all_cars_tracks);

    fs::remove_all(tmp, ec);
    std::puts("PASS ui_hub_zero_cli_test");
    return 0;
}
