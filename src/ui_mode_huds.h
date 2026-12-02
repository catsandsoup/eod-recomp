#pragma once
// Wave 3 Phase 2 (RT-14, RT-15, RT-16, RT-19):
// Pure C++17 Mode HUDs (Battle Royale, Infection, Fiesta 30s countdown, CTF, Derby,
// Trailer DNF) and Halo-style Custom Game Preset Editor (Gamepad+KBM).

#include "mutator_schema.h"
#include "netplay_modes_sync.h"
#include <string>
#include <vector>

namespace eod::ui_huds {

struct ModeHudBanner {
    std::string title;
    std::string subtitle;
    std::string warning; // Non-empty for urgent alerts (BR outside storm, Trailer DNF, Infection tag)
    bool urgent = false;
};

ModeHudBanner build_mode_hud_banner(netplay::v3::ModeSyncKind kind,
                                    const netplay::modes_sync::ModeSyncEngine &sync,
                                    uint8_t local_slot,
                                    float fiesta_countdown_sec = 0.0f,
                                    const std::string &fiesta_modifier_name = {});

class PresetEditorController {
public:
    PresetEditorController();
    const mutator::GametypeConfig &config() const { return cfg_; }
    void adjust_gravity(float delta);
    void adjust_speed(float delta);
    void adjust_damage(float delta);
    void adjust_chicken_force(float delta);
    void toggle_fiesta_car_swap();
    std::string export_json() const;
    bool import_json(const std::string &json, std::string &error);

private:
    mutator::GametypeConfig cfg_{};
};

} // namespace eod::ui_huds
