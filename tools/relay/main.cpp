// Garage Code server for the Always Free Oracle VM (Linux; also runs on macOS for tests).
// Build: g++ -std=c++20 -O2 -o garage_relay tools/relay/main.cpp
#include <cmath>
#include "relay_core.h"
#include <arpa/inet.h>
#include <cerrno>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <poll.h>
#include <queue>
#include <random>
#include <string_view>
#include <sys/socket.h>
#include <unistd.h>

using namespace garage_relay;

// A bad connection between every pair of players, for testing the game (never set on the live server).
struct Trouble { double delay_ms = 0, jitter_ms = 0, loss = 0; bool wifi = false, airdrop = false; bool on() const { return delay_ms > 0 || jitter_ms > 0 || loss > 0 || wifi || airdrop; } };
// A laptop's Wi-Fi goes quiet for 30-110 ms every second or so, then delivers everything it held back at once.
struct Radio { double quiet_until = 0, next_quiet = 0, last_due = 0; };
struct Late { double due; Address to; std::vector<uint8_t> data; bool operator<(const Late &o) const { return due > o.due; } };

static int month() { const std::time_t t = std::time(nullptr); std::tm u{}; gmtime_r(&t, &u); return u.tm_year * 12 + u.tm_mon; }

int main(int argc, char **argv) {
    std::string bind_to = "0.0.0.0", state; int port = 27016; bool direct = true, lost_welcome = false; Trouble trouble;
    for (int i = 1; i < argc; ++i) {
        const std::string_view a = argv[i]; const char *next = i + 1 < argc ? argv[i + 1] : "";
        if (a == "--relay-only") direct = false;            // keep player addresses private
        else if (a == "--bind") { bind_to = next; ++i; }
        else if (a == "--port") { port = std::atoi(next); ++i; }
        else if (a == "--state") { state = next; ++i; }     // remembers this month's traffic across restarts
        else if (a == "--delay") { trouble.delay_ms = std::atof(next); ++i; }       // one way, milliseconds
        else if (a == "--jitter") { trouble.jitter_ms = std::atof(next); ++i; }     // up to this much more
        else if (a == "--loss") { trouble.loss = std::atof(next) / 100; ++i; }      // percent
        else if (a == "--airdrop") trouble.airdrop = true;                         // every player is a Mac whose radio leaves the network twice a second
        else if (a == "--wifi") trouble.wifi = true;                               // every player is on Wi-Fi
        else if (a == "--lost-welcome") lost_welcome = true;                       // direct route: the host's WELCOME never arrives
        else { std::fprintf(stderr, "usage: garage_relay [--bind IP] [--port N] [--state FILE] [--relay-only]\n"
                                    "testing: [--delay MS] [--jitter MS] [--loss PERCENT] [--wifi] [--airdrop] [--lost-welcome]\n"); return 2; }
    }
    const int fd = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in me{}; me.sin_family = AF_INET; me.sin_port = htons(uint16_t(port));
    if (fd < 0 || inet_pton(AF_INET, bind_to.c_str(), &me.sin_addr) != 1 || bind(fd, reinterpret_cast<sockaddr *>(&me), sizeof me)) {
        std::perror("garage_relay"); return 1;
    }
    for (const int option : {SO_RCVBUF, SO_SNDBUF})
        for (int bytes = 8 << 20; bytes >= 128 << 10 && setsockopt(fd, SOL_SOCKET, option, &bytes, sizeof bytes);) bytes /= 2;
    socklen_t length = sizeof me; getsockname(fd, reinterpret_cast<sockaddr *>(&me), &length);
    std::printf("Garage relay listening on %s:%u\n", bind_to.c_str(), ntohs(me.sin_port)); std::fflush(stdout);

    Key secret; std::random_device random; for (auto &b : secret) b = uint8_t(random());
    const auto clock = [] { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); };
    std::priority_queue<Late> late; std::mt19937 dice(1);
    const auto transmit = [fd](const Address &to, const uint8_t *data, size_t n) {
        sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(to.ip); a.sin_port = htons(to.port);
        sendto(fd, data, n, MSG_DONTWAIT, reinterpret_cast<sockaddr *>(&a), sizeof a);
    };
    struct Gateway { int fd = -1; Address guest, host; uint16_t port = 0; };
    std::map<uint16_t, Gateway> gateways;
    std::map<uint64_t, Radio> radios;
    const Relay *relay_ptr = nullptr;
    Relay relay([&](const Address &to, const uint8_t *data, size_t n) {
        if (lost_welcome && data[4] == 'P' && !relay_ptr->hosting(to)) {
            // Send the guest to a gateway that passes everything on except the host's WELCOME.
            Gateway &gate = gateways[to.port];
            if (gate.fd < 0) {
                gate.fd = socket(AF_INET, SOCK_DGRAM, 0); gate.guest = to;
                gate.host = {uint32_t(data[kHeader]) << 24 | uint32_t(data[kHeader + 1]) << 16 | uint32_t(data[kHeader + 2]) << 8 | data[kHeader + 3], uint16_t(data[kHeader + 4] << 8 | data[kHeader + 5])};
                sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
                if (bind(gate.fd, reinterpret_cast<sockaddr *>(&a), sizeof a)) std::perror("gateway");
                socklen_t size = sizeof a; getsockname(gate.fd, reinterpret_cast<sockaddr *>(&a), &size); gate.port = ntohs(a.sin_port);
            }
            std::vector<uint8_t> moved(data, data + n);
            const uint8_t address[6] = {127, 0, 0, 1, uint8_t(gate.port >> 8), uint8_t(gate.port)};
            std::copy(address, address + 6, moved.begin() + kHeader);
            transmit(to, moved.data(), n);
            return;
        }
        if (!trouble.on() || data[4] != 'D') { transmit(to, data, n); return; }
        std::uniform_real_distribution<double> roll(0, 1);
        if (roll(dice) < trouble.loss) return;
        double due = clock() + (trouble.delay_ms + roll(dice) * trouble.jitter_ms) / 1000;
        if (trouble.wifi) {
            Radio &radio = radios[uint64_t(to.ip) << 16 | to.port];
            if (due >= radio.next_quiet) {
                if (radio.next_quiet > 0) radio.quiet_until = due + .03 + .08 * roll(dice);
                radio.next_quiet = due + .3 + 1.8 * roll(dice);
            }
            due = radio.last_due = std::max({due, radio.quiet_until, radio.last_due + 1e-5});   // in order
        }
        if (trouble.airdrop) {
            // Measured on a MacBook with AirDrop on: up to 95 ms of silence every 0.524 s (512 Wi-Fi time units).
            // The sender's radio is away first, then the receiver's.
            Radio &radio = radios[uint64_t(to.ip) << 16 | to.port];
            const unsigned sender = unsigned(data[kHeader + 4]) << 8 | data[kHeader + 5];
            for (const unsigned radio_id : {sender, unsigned(to.port)})
                if (const double at = std::fmod(due + (radio_id % 7) * .075, .524288); at < .095) due += .095 - at;
            due = radio.last_due = std::max(due, radio.last_due + 1e-5);
        }
        late.push({due, to, {data, data + n}});
    }, secret, direct && !trouble.on());
    relay_ptr = &relay;
    int current = month();
    if (std::ifstream in(state); in) { int m = 0; uint64_t bytes = 0; if (in >> m >> bytes && m == current) relay.month_bytes = bytes; }

    double sweep = clock() + 1, report = clock() + 60;
    std::array<uint8_t, 2048> packet;
    for (;;) {
        pollfd wait{fd, POLLIN, 0}; poll(&wait, 1, late.empty() && gateways.empty() ? 500 : 1);
        for (const double due = clock(); !late.empty() && late.top().due <= due; late.pop()) transmit(late.top().to, late.top().data.data(), late.top().data.size());
        for (auto &[port_key, gate] : gateways) {
            sockaddr_in from{}; socklen_t size = sizeof from;
            for (ssize_t n; (n = recvfrom(gate.fd, packet.data(), packet.size(), MSG_DONTWAIT, reinterpret_cast<sockaddr *>(&from), &size)) > 0; size = sizeof from) {
                const Address source{ntohl(from.sin_addr.s_addr), ntohs(from.sin_port)};
                const Address *to = source == gate.guest ? &gate.host : source == gate.host && n >= 4 && packet[2] != 2 ? &gate.guest : nullptr;
                if (!to) continue;
                sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(to->ip); a.sin_port = htons(to->port);
                sendto(gate.fd, packet.data(), size_t(n), MSG_DONTWAIT, reinterpret_cast<sockaddr *>(&a), sizeof a);
            }
        }
        // Drain in bounded runs so expiry still happens under load.
        double now = clock();
        for (int i = 0; i < 512; ++i) {
            sockaddr_in from{}; socklen_t size = sizeof from;
            const ssize_t n = recvfrom(fd, packet.data(), packet.size(), MSG_DONTWAIT, reinterpret_cast<sockaddr *>(&from), &size);
            if (n < 0) { if (errno == ECONNREFUSED || errno == EINTR) continue; break; }
            relay.handle(packet.data(), size_t(n), {ntohl(from.sin_addr.s_addr), ntohs(from.sin_port)}, now);
        }
        now = clock();
        if (now >= sweep) { sweep = now + 1; relay.expire(now); }
        if (now >= report) {
            report = now + 60;
            if (const int m = month(); m != current) { current = m; relay.month_bytes = 0; }
            if (!state.empty()) {
                const std::string fresh = state + ".new";
                { std::ofstream out(fresh); out << current << ' ' << relay.month_bytes << '\n'; }
                std::rename(fresh.c_str(), state.c_str());
            }
            if (relay.rooms()) {
                std::printf("rooms=%zu players=%zu forwarded=%llu dropped=%llu month_gb=%.2f\n", relay.rooms(), relay.members(),
                            (unsigned long long)relay.stats.forwarded, (unsigned long long)relay.stats.dropped, double(relay.month_bytes) / 1e9);
                std::fflush(stdout);
            }
        }
    }
}
