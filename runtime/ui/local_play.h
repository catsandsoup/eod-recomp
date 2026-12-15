// local_play.h - local split-screen seats: "Press A to join" seat screen and the mid-match controller watch.
// Pure model (no OS, no ImGui): fed per-device button edges each frame; unit-tested by tests/frontend_menu_test.cpp.
// Devices: 0..3 = controller player ports (platform port index), kKeyboard = the keyboard.
// Invariants: a device holds at most one seat; seats fill lowest-free first; the match uses the joined seats in
// seat order, compacted (Player 1..N, N = joined count, 2..4); seat i of the match is driven by platform port i
// after the host applies port_swaps_for() (sdl_input restores a reconnected pad to its port by identity).
#pragma once
#include <array>
#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace frontend {

constexpr int kKeyboardDevice = 4;
constexpr int kSeats = 4;

enum class PadType { None, Xbox, PlayStation, Keyboard, Other };
// "DualSense Wireless Controller" -> PlayStation; xbox flag from the platform (SDL gamepad type).
PadType pad_type_of(const std::string &device, bool xbox);
// Plain-English device label: "Xbox controller", "DualSense", "DualShock 4", "Keyboard", else the raw name.
std::string friendly_device_name(const std::string &device, bool xbox);

// One frame of per-device edges (buttons are PadButton bits, platform/platform.h).
struct SeatFrame {
    bool connected[4] = {};
    uint16_t pressed[4] = {};
    bool kb_accept = false, kb_back = false;  // Enter (join, then start once seated) / Esc
    uint16_t accept = 0x4000, back = 0x2000;  // the player's menu Accept / Back buttons (Config::menu_pad)
};

class SeatJoin {
public:
    struct Seat {
        bool joined = false;
        int device = -1;  // 0..3 port, kKeyboardDevice
    };
    enum class Result { None, Joined, Left, Start, Exit, Dropped, Refused };

    // Opens the screen: every seat empty, then the opener (the device whose A opened it; -1 none) is Player 1.
    void open(int opener_device);
    // A on an unseated device joins the lowest free seat; B on a seated device leaves; B/Esc from an unseated
    // device (or with no one seated) exits; Start (or Enter from the seated keyboard) with >= 2 seated starts; a seated pad that
    // disconnects frees its seat (Dropped, toast names the player). toast is set for player-facing notices.
    Result update(const SeatFrame &f, std::string &toast);

    const std::array<Seat, kSeats> &seats() const { return seats_; }
    int joined() const;
    bool can_start() const { return joined() >= 2; }
    int seat_of(int device) const;
    // Joined devices in seat order, compacted (index = match player).
    std::vector<int> devices_in_order() const;

private:
    std::array<Seat, kSeats> seats_{};
};

// Swaps (a, b) of platform ports, applied in order, that put devices_in_seat_order[i] on port i (keyboard
// entries are skipped: the keyboard follows Config::keyboard_port).
std::vector<std::pair<int, int>> port_swaps_for(const std::vector<int> &devices_in_seat_order);

// Mid-match watch: seat i of a running split-screen match reads port i (after port_swaps_for).
class SeatWatch {
public:
    void begin(const std::vector<int> &devices_in_seat_order);  // keyboard seats are never "lost"
    void end() { seats_.clear(); lost_ = -1; }
    bool active() const { return !seats_.empty(); }
    int lost_seat() const { return lost_; }
    struct Out {
        int lost = -1;              // a seat just lost its controller (pause + overlay)
        bool resumed = false;       // the lost seat has a controller again (same pad back, or a takeover)
        std::pair<int, int> swap{-1, -1};  // takeover: exchange these ports so the new pad drives the seat
    };
    // pressed: A on a connected controller that drives no other seat takes the lost seat over.
    Out update(const bool connected[4], const uint16_t pressed[4], uint16_t accept = 0x4000);

private:
    std::vector<int> seats_;  // port per seat, -1 = keyboard
    int lost_ = -1;
};

}  // namespace frontend
