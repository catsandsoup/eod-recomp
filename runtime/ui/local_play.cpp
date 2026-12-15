// local_play.cpp - see local_play.h.
#include "local_play.h"

#include <algorithm>
#include <cctype>

#include "../platform/platform.h"

namespace frontend {
namespace {
std::string lower(std::string s) {
    for (char &c : s) c = (char)std::tolower((unsigned char)c);
    return s;
}
std::string player(int seat) { return "Player " + std::to_string(seat + 1); }
}  // namespace

PadType pad_type_of(const std::string &device, bool xbox) {
    if (device.empty()) return PadType::None;
    const std::string d = lower(device);
    if (d == "keyboard") return PadType::Keyboard;
    if (d.find("dualsense") != std::string::npos || d.find("dualshock") != std::string::npos ||
        d.find("ps5") != std::string::npos || d.find("ps4") != std::string::npos || d.find("ps3") != std::string::npos ||
        d.find("playstation") != std::string::npos)
        return PadType::PlayStation;
    if (xbox || d.find("xbox") != std::string::npos || d.find("xinput") != std::string::npos) return PadType::Xbox;
    return PadType::Other;
}

std::string friendly_device_name(const std::string &device, bool xbox) {
    const std::string d = lower(device);
    switch (pad_type_of(device, xbox)) {
    case PadType::None: return "";
    case PadType::Keyboard: return "Keyboard";
    case PadType::PlayStation:
        if (d.find("dualsense") != std::string::npos || d.find("ps5") != std::string::npos) return "DualSense";
        if (d.find("dualshock 4") != std::string::npos || d.find("ps4") != std::string::npos) return "DualShock 4";
        return "PlayStation controller";
    case PadType::Xbox: return "Xbox controller";
    default: return device;
    }
}

// ------------------------------------------------------------------ seat screen
int SeatJoin::joined() const {
    int n = 0;
    for (const Seat &s : seats_) n += s.joined;
    return n;
}

int SeatJoin::seat_of(int device) const {
    for (int i = 0; i < kSeats; ++i)
        if (seats_[i].joined && seats_[i].device == device) return i;
    return -1;
}

std::vector<int> SeatJoin::devices_in_order() const {
    std::vector<int> out;
    for (const Seat &s : seats_)
        if (s.joined) out.push_back(s.device);
    return out;
}

void SeatJoin::open(int opener) {
    seats_ = {};
    if (opener >= 0 && opener <= kKeyboardDevice) seats_[0] = {true, opener};
}

SeatJoin::Result SeatJoin::update(const SeatFrame &f, std::string &toast) {
    // unplugged pads free their seats first (a pad that is gone presses nothing)
    for (int i = 0; i < kSeats; ++i) {
        Seat &s = seats_[i];
        if (s.joined && s.device >= 0 && s.device < 4 && !f.connected[s.device]) {
            s = {};
            toast = player(i) + " controller disconnected";
            return Result::Dropped;
        }
    }
    auto join = [&](int device) -> Result {
        if (seat_of(device) >= 0) return Result::None;
        int free = -1;
        for (int i = 0; i < kSeats && free < 0; ++i)
            if (!seats_[i].joined) free = i;
        if (free < 0) { toast = "All four seats are taken"; return Result::Refused; }
        // the keyboard drives player port 1 or 2 only (Config::keyboard_port)
        if (device == kKeyboardDevice && free >= 2) { toast = "The keyboard can only be Player 1 or Player 2"; return Result::Refused; }
        seats_[free] = {true, device};
        toast.clear();
        return Result::Joined;
    };
    auto start = [&]() -> Result {
        if (can_start()) return Result::Start;
        toast = "At least 2 players must join";
        return Result::Refused;
    };
    for (int p = 0; p < 4; ++p) {
        if (!f.connected[p] || !f.pressed[p]) continue;
        const uint16_t b = f.pressed[p];
        const int seat = seat_of(p);
        if (b & PAD_START) return start();
        if (b & f.accept) {
            if (seat < 0) return join(p);
            continue;
        }
        if (b & f.back) {
            if (seat >= 0) { seats_[seat] = {}; return Result::Left; }
            return Result::Exit;
        }
    }
    if (f.kb_accept) {
        if (seat_of(kKeyboardDevice) < 0) return join(kKeyboardDevice);
        return start();
    }
    if (f.kb_back) {
        const int seat = seat_of(kKeyboardDevice);
        if (seat >= 0) { seats_[seat] = {}; return Result::Left; }
        return Result::Exit;
    }
    return Result::None;
}

std::vector<std::pair<int, int>> port_swaps_for(const std::vector<int> &devices) {
    std::vector<std::pair<int, int>> swaps;
    int at[4] = {0, 1, 2, 3};  // at[port] = the device (original port) now on that port
    for (int seat = 0; seat < (int)devices.size() && seat < 4; ++seat) {
        const int d = devices[seat];
        if (d < 0 || d > 3) continue;
        int cur = -1;
        for (int p = 0; p < 4; ++p)
            if (at[p] == d) cur = p;
        if (cur == seat || cur < 0) continue;
        std::swap(at[cur], at[seat]);
        swaps.emplace_back(std::min(cur, seat), std::max(cur, seat));
    }
    return swaps;
}

// ------------------------------------------------------------------ mid-match watch
void SeatWatch::begin(const std::vector<int> &devices) {
    seats_.clear();
    for (int i = 0; i < (int)devices.size() && i < 4; ++i)
        seats_.push_back(devices[i] >= 0 && devices[i] < 4 ? i : -1);
    lost_ = -1;
}

SeatWatch::Out SeatWatch::update(const bool connected[4], const uint16_t pressed[4], uint16_t accept) {
    Out o;
    if (seats_.empty()) return o;
    if (lost_ < 0) {
        for (int i = 0; i < (int)seats_.size(); ++i)
            if (seats_[i] >= 0 && !connected[seats_[i]]) { lost_ = o.lost = i; return o; }
        return o;
    }
    const int port = seats_[lost_];
    if (connected[port]) { lost_ = -1; o.resumed = true; return o; }
    for (int p = 0; p < 4; ++p) {
        if (!connected[p] || !(pressed[p] & accept)) continue;
        bool drives_seat = false;
        for (int s : seats_) drives_seat |= s == p;
        if (drives_seat) continue;
        o.swap = {std::min(p, port), std::max(p, port)};
        o.resumed = true;
        lost_ = -1;
        return o;
    }
    return o;
}

}  // namespace frontend
