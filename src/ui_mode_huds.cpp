#include "ui_mode_huds.h"
#include <algorithm>
#include <cstdio>

namespace eod::ui_huds {

ModeHudBanner build_mode_hud_banner(netplay::v3::ModeSyncKind kind,
                                    const netplay::modes_sync::ModeSyncEngine &sync,
                                    uint8_t local_slot,
                                    float fiesta_countdown_sec,
                                    const std::string &fiesta_modifier_name) {
    ModeHudBanner out{};
    const auto &st = sync.slot_state(local_slot);
    switch (kind) {
        case netplay::v3::ModeSyncKind::BattleRoyale: {
            const auto &br = sync.br_hud();
            char buf[96];
            std::snprintf(buf, sizeof(buf), "BATTLE ROYALE — %u ALIVE", static_cast<unsigned>(br.players_alive));
            out.title = buf;
            std::snprintf(buf, sizeof(buf), "STORM RADIUS: %.0fm", br.storm_radius_m);
            out.subtitle = buf;
            out.warning = br.warning_banner;
            out.urgent = br.local_outside_storm || br.local_eliminated;
            break;
        }
        case netplay::v3::ModeSyncKind::Trailer: {
            out.title = "TRAILER RACE";
            const auto &trl = sync.trailer(local_slot);
            if (!trl.hitch_intact || st.is_dnf) {
                out.warning = "TRAILER LOST — DNF (LAP FROZEN)";
                out.urgent = true;
            } else {
                out.subtitle = "HITCH INTACT";
            }
            break;
        }
        case netplay::v3::ModeSyncKind::Fiesta: {
            out.title = "FIESTA ROULETTE";
            char buf[96];
            std::snprintf(buf, sizeof(buf), "NEXT MODIFIER: %.0fs | %s",
                          std::max(0.0f, fiesta_countdown_sec),
                          fiesta_modifier_name.empty() ? "RANDOM" : fiesta_modifier_name.c_str());
            out.subtitle = buf;
            out.urgent = fiesta_countdown_sec > 0.0f && fiesta_countdown_sec <= 5.0f;
            break;
        }
        case netplay::v3::ModeSyncKind::Infection:
            out.title = "INFECTION";
            out.subtitle = st.is_dnf ? "CONVERTED — HUNT SURVIVORS" : "SURVIVE THE HORDE";
            break;
        case netplay::v3::ModeSyncKind::ChainRace:
            out.title = "CHAIN RACE";
            if (st.is_dnf) {
                out.warning = "CHAIN PARTNER WRECKED — PAIR ELIMINATED";
                out.urgent = true;
            }
            break;
        default:
            out.title = "ONLINE EVENT";
            break;
    }
    return out;
}

PresetEditorController::PresetEditorController() {
    cfg_.name = "Custom Halo Preset";
}

void PresetEditorController::adjust_gravity(float delta) {
    cfg_.base_traits.gravity_scale = std::clamp(cfg_.base_traits.gravity_scale + delta, 0.10f, 4.00f);
}

void PresetEditorController::adjust_speed(float delta) {
    cfg_.base_traits.top_speed_scale = std::clamp(cfg_.base_traits.top_speed_scale + delta, 0.40f, 3.00f);
}

void PresetEditorController::adjust_damage(float delta) {
    cfg_.base_traits.damage_taken_scale = std::clamp(cfg_.base_traits.damage_taken_scale + delta, 0.00f, 5.00f);
}

void PresetEditorController::adjust_chicken_force(float delta) {
    cfg_.base_traits.chicken_force_scale = std::clamp(cfg_.base_traits.chicken_force_scale + delta, 0.25f, 8.00f);
}

void PresetEditorController::toggle_fiesta_car_swap() {
    cfg_.base_rule_flags ^= mutator::RF_FIESTA_ROULETTE;
}

std::string PresetEditorController::export_json() const {
    return mutator::serialize_gametype_json(cfg_);
}

bool PresetEditorController::import_json(const std::string &json, std::string &error) {
    mutator::GametypeConfig parsed{};
    if (!mutator::parse_gametype_json(json, parsed, error)) return false;
    cfg_ = std::move(parsed);
    return true;
}

} // namespace eod::ui_huds
