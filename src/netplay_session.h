#pragma once
// Online play: lobby, event flow and car-state sync (state sync, host star topology).
// Everything runs on the EE thread: poll() is called every vblank and from the blocking
// waits inside the game hooks, so there are no locks and no network threads.
// Design and references: docs/NETPLAY_STATE_SYNC.md.
#include "../runtime/app/game_frontend.h"
#include "netplay_car.h"
#include "netplay_names.h"
#include "netplay_hooks.h"
#include "netplay_wire.h"
#include "netplay_design_offer.h"
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace netplay {

using StartInfo = netplay_hooks::StartInfo;

struct DesignFriend { std::string name, channel; };

struct RosterSlot { uint32_t driver = 0, vehicle = 0; uint8_t owner = 0xFF, rear = 0xFF; };   // owner 0xFF = AI; rear: who drives the car chained behind

class Session : public game_frontend::Network {
public:
    Session();
    ~Session() override;
    // game_frontend::Network
    game_frontend::Snapshot snapshot() const override;
    void viewing_online() override;
    void submit(game_frontend::Command c) override;

    // ---- pump (EE thread)
    void poll();
    // blocks (pumping window events, the overlay and the network) until done() or timeout_ms
    bool wait_until(const std::function<bool()> &done, int timeout_ms, const char *what);

    // ---- game hooks
    bool take_start(StartInfo &out);              // an event was started by the lobby
    void menu_enter();                            // the native main menu loop starts / ends
    void menu_leave();
    void menu_held();
    uint16_t menu_buttons();                      // pad buttons injected into the main menu to open ACTION
    void car_chosen(uint32_t vehicle_number, const std::string &name);
    void track_chosen(const std::string &track);  // host: after the native track screen
    bool wait_track(std::string &track);          // guest: blocks for the host's pick
    void event_ended();                           // GameDoSingle returned
    bool event_active() const { return in_event_; }
    bool event_starting() const;                 // a start is agreed and the menus are on their way to it
    int online_rules() const;
    const uint8_t *online_tuning() const;   // lobby cheat tuning during an online event, else null
    bool active() const;                          // true whenever hosting, connecting, in lobby, or racing
    bool is_host() const;
    std::vector<design_offer::Target> design_share_targets() const;
    std::vector<DesignFriend> design_friends();
    bool offer_design(const design_offer::Target& target,const std::string& revision,const std::string& title);
    bool offer_local_design(const design_offer::Target& target,const std::string& revision,const std::string& package,std::string& error);
    bool begin_design_download(const std::string& key);
    design_offer::TransferStatus design_transfer_status() const;
    std::vector<design_offer::Offer> design_offers() const;
    void ignore_design_offer(const std::string& key);
    uint32_t remote_humans() const;               // extra cars the roster needs (Battle size)
    int online_ai_override() const;               // host AI bot count override (-1 = event default, else LobbyInvariants AI byte)
    void roster_pre(uint32_t description);        // before 0x1116E0 resolves names
    void roster_post(uint32_t description);
    void step_begin();                            // world-step hooks
    void step_end();
    bool remote_driver_car(uint32_t car) const;
    SlotMask eligible_battle_slots() const;
    bool battle_respawn(uint32_t master, uint32_t slot);
    int chicken_authority() const;
    bool chicken_player_slot(uint32_t slot) const;
    void chicken_launch(uint32_t slot, const float position[3], const float velocity[3]);
    void chicken_blast(uint32_t slot, const float position[3]);
    void chicken_prop_contact(uint32_t shooter, uint32_t body, uint32_t point, uint32_t impulse);
    void chicken_victim(uint32_t slot);
    bool car_contact(uint32_t car, int32_t other_index, uint32_t other_car = 0);
    void feel_hit(uint32_t car, uint32_t other_car, const float impulse[3], const float point[3]);   // guest: his own crash, told to the host
    uint32_t host_settles() const;   // guest: the car driven here while the host is working out its crash, or 0
    void record_damage_feedback(uint32_t car, float flash, float shake);
    bool step_allowed() const;                    // false while online grid is blocked/aborting
    void race_frame();                            // after native frame publication, before the exit gate
    const std::vector<EventResultRow> *event_results() const;
    int own_slot() const;                         // the grid seat of the driver here, -1 outside an event
    float results_seconds_left() const;
    int host_seat() const;
    bool rear_drives(uint32_t car);                             // the host's own car, -1 when it has none
    bool player_seat(uint32_t slot) const;             // a person drives this car, on whichever computer
    int last_man_out(uint32_t slot) const;             // netplay_hooks::last_man_out
    bool race_order(uint32_t *order, uint32_t cars);   // puts the host's running order over the one worked out here
    void official_results(unified_results::RaceResults &out) const;
    const std::string &last_error() const { return error_; }
    std::string strip() const;
    std::vector<names::Tag> driver_tags();
    void mix_voice(int16_t *stereo, int frames);
    std::vector<std::string> speakers() const;

private:
    void battle_frame(uint64_t now);
    void auto_drive(uint64_t t);
    void poll_move(uint64_t t);
    struct Impl;
    std::unique_ptr<Impl> d_;
    bool in_event_ = false;
    std::string error_;
};

Session &session();
bool parse_endpoint(const std::string &text, uint32_t &ip_host_order, uint16_t &port, uint16_t default_port);

}  // namespace netplay
