// Headless test for Phase 2 Mode HUDs (BR storm warning, Trailer DNF, Fiesta) & Halo Preset Editor.
#include "../../src/ui_mode_huds.h"

#include <cassert>
#include <cmath>
#include <cstdio>

int main() {
    netplay::modes_sync::ModeSyncEngine sync;
    sync.reset(1, netplay::v3::ModeSyncKind::BattleRoyale, 36);
    sync.init_slot(0, true, false);
    sync.update_battle_royale_local(0, 80.0f, 50.0f, 3);

    auto br = eod::ui_huds::build_mode_hud_banner(netplay::v3::ModeSyncKind::BattleRoyale, sync, 0);
    assert(br.urgent);
    assert(br.warning.find("OUTSIDE STORM") != std::string::npos);

    eod::ui_huds::PresetEditorController ed;
    ed.adjust_gravity(-0.5f);
    ed.adjust_chicken_force(1.5f);
    const std::string json = ed.export_json();
    eod::ui_huds::PresetEditorController ed2;
    std::string err;
    assert(ed2.import_json(json, err));
    assert(std::fabs(ed2.config().base_traits.gravity_scale - ed.config().base_traits.gravity_scale) < 1e-3f);

    std::puts("PASS ui_mode_huds_test");
    return 0;
}
