#pragma once
#include "disc_import.h"
#include "../platform/platform.h"
#include "../../src/battle_layout.h"
#include "../../src/match_rules.h"
#include <array>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace game_frontend {

enum class SessionKind : uint8_t { Career = 0, Solo = 1, SplitScreen = 2, Online = 3 };

// A player's own paint as it arrived. One picture keeps one address, so comparing pointers is enough.
struct WornPaint {
    uint32_t vehicle = 0, width = 0, height = 0;
    std::shared_ptr<const std::vector<uint8_t>> bytes;
    bool operator==(const WornPaint &) const = default;
};

struct Player {
    unsigned slot = 0;
    std::string name;
    bool ready = false, muted = false, deafened = false, speaking = false;
    uint64_t identity = 0;
    bool waiting = false;
    bool map_ready = true;
    std::string driver, car;          // who, and what they drive
    uint32_t vehicle_num = 0;         // the car's portrait
    unsigned ping_ms = 0;
    bool is_host = false, is_me = false;
    int download_pct = 100;           // of the track and mods the lobby needs
    WornPaint paint;                  // empty: stock paint, or not here yet
};

// How an online event comes to its end.
struct Ending {
    enum class Stage { None, LeaderFinished, IFinished, Results, Returning } stage = Stage::None;
    float seconds_left = -1;          // of this stage, < 0 = open
    int my_place = 0, my_state = 0;   // my_state: netplay::EventFinishState
    float my_time_s = -1;
    std::string leader_name;
    int still_racing = 0, total = 0;
    int watching_slot = -1;           // the car the camera follows, -1 = my own
    std::string watching_name;
    bool can_watch = false;           // Command::WatchNext
    int rear_of = -1;                 // chain race for pairs: drives the car behind this one
    int skip_votes = 0, skip_needed = 0;   // Command::SkipResults
    std::string next;                 // what follows
    bool spectator = false;           // came to watch: has no car in this race
};

// What the lobby does between races (src/netplay_eve.h). Command::Evening changes it.
struct Evening {
    enum class Stage { Lobby, Waiting, Countdown, Starting, Racing, Over } stage = Stage::Lobby;
    struct Event { std::string track, mode; int laps = 0, ai = 0; };
    struct Row { std::string name; bool person = false, me = false; int points = 0, last = 0, wins = 0; };
    struct Car { std::string name; int laps = 0; bool out = false, finished = false; };
    bool running = false, held = false, auto_start = false, vote = true;
    bool waits = false;               // host: drives until enough people are here
    int start_at = 2, next = 0;
    float seconds_left = -1;          // until the next race starts, < 0 = no countdown
    std::vector<Event> plan, choices;
    std::vector<int> votes;
    int my_vote = -1;
    std::vector<Row> table;
    std::vector<Car> live;            // for a player in the lobby during a race: the first cars
    int live_cars = 0, live_laps = 0;
};

struct Option {
    std::string id, label, value;
    bool editable = false;
    std::string help;
};

struct LanGame {
    std::string name, address;
    unsigned players = 0;
};

// A lobby anyone can join, from the public list.
struct PublicLobby {
    std::string code, host, track, mode;   // join with Command::JoinCode, text = code
    unsigned players = 0, capacity = 0, ai = 0, mods = 0, ping_ms = 0;
    bool locked = false, racing = false, late_join = true, same_version = true;
    bool password = false, waiting_race = false;   // waiting_race: the host drives until someone comes
    unsigned event = 0, events = 0;                // an Eve: event 2 of 5
    std::string name;                              // empty: the host's name is enough
    bool joinable() const { return same_version && !locked && players < capacity && (!racing || late_join || waiting_race); }
};

struct ChatLine {
    uint32_t serial = 0;
    unsigned slot = 0;
    std::string name, text;
};

struct CustomMapOption {
    std::string id, title;
    std::string base_arena;
    std::string author;
};

struct CarEntry {
    std::string model;
    std::string category; // "COMPACT", "MIDSIZE", "MUSCLE", "SPECIAL", "TRAILERS", "MODDED", "CAREER"
    uint32_t car_class = 0;
    uint32_t vehicle_num = 0; // representative vehicle number for ui_preview::car
    int paint_count = 1;
    bool is_trailer = false;
    bool is_modded = false;
    int paint = 0;  // which of the model's paints vehicle_num is
    std::string series;  // "NASCAR Cup" for a car added by a mod
    std::vector<uint32_t> numbers;  // the vehicle number of each paint; empty: they count up from vehicle_num
};

struct CareerSummary {
    bool loaded = false;
    int rank = 100;
    int money = 0;
    int rep = 0;
    int events_done = 0;
    int events_total = 40;
    int garage_count = 0;
    int garage_cap = 4;
    uint32_t active_car_num = 0;
    std::string active_car_name;
};

struct SplitSeatConfig {
    bool active = false;
    int pad_port = -1;
    std::string car_model;
    int paint = 0;
    uint32_t vehicle_num = 0;
    std::string device_label;
};

struct LobbySlot {
    uint8_t slot = 0;
    bool occupied = false;
    bool is_ai = false;
    bool is_host = false;
    bool ready = false;
    bool speaking = false;
    bool muted = false;
    bool waiting = false;
    bool map_ready = true;
    std::string name;
    std::string car_name;
    uint32_t vehicle_num = 0;
    uint64_t identity = 0;
};

struct GameModeEntry {
    std::string id;
    std::string name;
    std::string category;     // "RETAIL", "PARTY & ARENA", "MY CUSTOM MODES"
    std::string description;
    std::string default_track;
    uint8_t preset_id = 0;
    bool is_custom_json = false;
    bool uses_weapons = true;
    bool featured = false;
};

struct MutatorDraft {
    uint8_t preset_id = 0;
    std::string id;
    std::string name;
    uint32_t rule_flags = 0;
    uint32_t feat_bits = 0;
    float tips_fuse_sec = 25.0f;
    float storm_radius_m = 95.0f;
    float storm_shrink_mps = 1.15f;
    float storm_dps = 0.14f;
    float fiesta_interval_sec = 20.0f;
    bool shuffle_rounds = false;
    uint8_t rounds_to_win = 5;
    float gravity_scale = 1.0f;
    float mass_scale = 1.0f;
    float grip_scale = 1.0f;
    float torque_scale = 1.0f;
    float top_speed_scale = 1.0f;
    float damage_taken_scale = 1.0f;
    float chicken_force_scale = 1.0f;
    float chicken_radius_scale = 1.0f;
    float chicken_reload_sec = 3.0f;
    bool uses_weapons = true;
    std::string custom_json;
    std::vector<std::string> summary_lines;
};

struct ScoreboardRow {
    uint8_t slot = 0;
    std::string name;
    std::string role;
    int32_t score = 0;
    bool alive = true;
    bool is_tagger = false;
    float fuse_sec = 0.0f;
};

struct TransitionRequest {
    int target = 0; // Mirrors TransitionTarget enum
    std::string track;
    std::string event;
    std::string custom_map_id;
    uint8_t gametype_preset = 0;
    std::string mutator_json;
    int humans = 1;
    int ai_bots = -1;
    int laps = -1;
    int drivers = 0;  // dares: -1 easier, 1 harder computer drivers
    match_rules::Rules rules{};  // host-chosen kills / time limit / flags (0 = game default)
    std::array<uint32_t, 4> seat_vehicles{};
    std::array<int, 4> seat_paints{};
    std::array<std::string, 4> seat_cars{};
    int career_place = -1;
    int career_eve = -1;
    bool new_career = false;
    std::string online_arg;
};

struct Snapshot {
    enum class Phase {
        Offline, Hosting, Connecting, CheckingCompatibility, Lobby, Loading,
        WaitingForStart, Racing, Results, Disconnected, Error
    };
    Phase phase = Phase::Offline;
    bool direct_connect = false, internet_invites = false, native_race_sync = false, voice = false, microphone_capture = false;
    bool can_match_content = false, checking_installed_content = false;
    bool retryable_error = false;
    uint64_t generation = 0;
    enum class Microphone { Unavailable, NotRequested, Requesting, Granted, Denied, DeviceLost };
    Microphone microphone = Microphone::Unavailable;
    bool can_cancel = false, can_start = false, can_rematch = false, can_rejoin_lobby = false;
    bool can_watch = false, watch_asked = false;   // in the lobby during a race: Command::Watch
    int dare = 0;  // the dare this lobby plays (dares::Dare::id), 0 = none
    bool is_host = false, ready = false, muted = false, deafened = false, microphone_enabled = false;
    bool local_split_p2 = false; // RT-13/RT-20: 2P couch split-screen online (Pad 1 + Pad 2)
    bool room_locked = false, late_join = true;  // host admission gates (LOCK ROOM, LATE JOIN)
    bool can_force_start = false;                // host: START is blocked only by players not marked Ready
    std::string status, error, content_problem, invite, address;
    std::string career_save_message;  // result of the last Career save (CareerSaveNow / Save & Switch)
    bool career_save_ok = false;
    std::vector<Player> players;
    std::vector<Option> options;
    std::vector<CustomMapOption> custom_maps;     // installed host/local choices
    std::string custom_map_id, custom_map_title;  // empty selection uses the retail track
    bool map_downloading = false;
    int map_download_pct = 0;
    bool map_verified = true;
    int lobby_ai_count = 0;
    int lobby_capacity = static_cast<int>(battle_layout::kMaxCars);
    std::vector<LanGame> lan;
    std::string strip;          // short text shown over the game while players choose
    std::string track_pic;      // lobby: the track whose picture to show (display name)
    uint32_t car_pic = 0;       // lobby: the vehicle number whose portrait to show
    std::string code;           // host: the Garage Code to share (Cmd+C copies it)
    std::string route;          // plain-words state of the internet link
    std::vector<LanGame> crew;  // remembered friends who are hosting right now
    enum class LobbyList { Loading, Ready, Unavailable };
    LobbyList lobby_list = LobbyList::Loading;
    std::vector<PublicLobby> public_lobbies;    // refreshed every few seconds while viewing_online() is called
    bool public_lobby = false;                  // this lobby is in the public list (option "public_lobby")
    int next_host = -1;                         // slot that takes over if the host leaves, -1 = nobody
    std::vector<ChatLine> chat;                 // oldest first

    // Unified Front-End persistent catalog & live state (Phases 2-5)
    bool catalog_ready = false;
    int ee_state = 0; // Mirrors EEStateKind
    std::vector<std::string> retail_tracks;
    std::vector<std::string> retail_track_notes;                 // parallel; set for tracks added by mods
    std::vector<std::vector<std::string>> retail_track_events;  // parallel to retail_tracks
    std::vector<std::vector<uint32_t>> retail_track_event_types; // parallel to retail_track_events
    std::vector<std::string> retail_cars;
    std::vector<CarEntry> car_catalog;
    std::vector<CarEntry> career_cars;  // painted in the Career garage, wearing that design
    std::vector<GameModeEntry> modes;
    CareerSummary career;
    MutatorDraft mutator_draft;
    std::vector<LobbySlot> roster_slots;  // one per grid slot (battle_layout::kMaxCars)
    std::vector<ScoreboardRow> scoreboard;
    Ending ending;
    Evening evening;
    std::string lobby_name, password;           // password: host only
    bool password_kept = false;                 // the lobby came with a password from its old host
    bool friends_only = false, wants_password = false;   // wants_password: the lobby that refused needs one
};

struct Command {
    enum class Kind {
        Host, JoinAddress, JoinCode, Ready, Start, EndEvent, Cancel, Disconnect, Rematch, RejoinLobby,
        MicrophoneEnabled, Muted, Deafened, VoiceVolume, Option, JoinCrew, Nickname, Kick, MatchContent,
        SelectCustomMap,
        // Unified Front-End commands (Phases 2-5)
        LaunchTransition, UpdateMutatorDraft, SaveCustomGametype,
        CareerWarp, CareerSaveNow, CareerExitEvent, NextRound, InstantRematch, ToggleSplitP2,
        MakeHost,           // host: text = "slot:identity", as Kick; the lobby moves to that player
        Chat,               // text to everyone in the lobby
        MutePlayer,         // text = "slot:identity", enabled = silence them on this computer
        SkipResults, WatchNext,  // while Snapshot::ending says so
        LockRoom, LateJoin, // host admission gates (enabled = on); Start with enabled = start with unready players
        // text: "vote:1" from anyone; from the host "wait", "hold", "skip", "start", "stop", "again", "add", "clear", "mix:5",
        // "remove:2", "up:2", "laps:2:5", "ai:2:31", "start_at:3", "auto", "votes"
        Evening,
        Password,           // text: sent with the next join
        Watch               // from the lobby into the race that is running, while Snapshot::can_watch. WatchNext: value < 0 = the car before
    };
    Kind kind{};
    std::string text;
    uint16_t port = 0;
    bool enabled = false;
    float value = 0;
    TransitionRequest transition{};
    MutatorDraft draft{};
};

class Network {
public:
    virtual ~Network() = default;
    virtual Snapshot snapshot() const = 0; // Thread-safe copy, no blocking UI/network waits.
    virtual void viewing_online() {}
    virtual void submit(Command command) = 0;
};

void set_network(std::shared_ptr<Network> network);
void set_settings_applied(std::function<void()> callback);
bool prepare(std::string &data, const std::string &config, bool headless, const DiscId &id, PlatformConfig &display);
void show_menu();
void tick();
bool captures_input();
bool paused();
bool controller_first();

}  // namespace game_frontend
