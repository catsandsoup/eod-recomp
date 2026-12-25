// agent_bad_line.cpp - a bad connection for online tests on one computer: stands between the games and the private relay,
// keeps every packet for a while, loses some and holds the rest back now and then. A process of its own (kLineSwitch), so
// it outlives the call that started it. The relay sees one address per game, as it would on the internet.
#include "agent_online_qa.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <queue>
#include <random>
#include <stdexcept>
#include <vector>

namespace agent_online_qa {
namespace {
#ifdef _WIN32
using Socket = SOCKET;
constexpr Socket kNone = INVALID_SOCKET;
int wait_for(std::vector<pollfd> &fds, int ms) { return WSAPoll(fds.data(), ULONG(fds.size()), ms); }
void dont_block(Socket s) { u_long on = 1; ioctlsocket(s, FIONBIO, &on); }
#else
using Socket = int;
constexpr Socket kNone = -1;
int wait_for(std::vector<pollfd> &fds, int ms) { return poll(fds.data(), nfds_t(fds.size()), ms); }
void dont_block(Socket s) { fcntl(s, F_SETFL, fcntl(s, F_GETFL, 0) | O_NONBLOCK); }
#endif

sockaddr_in local(int port) {
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    a.sin_port = htons(uint16_t(port));
    return a;
}
Socket udp(int port) {
    const Socket s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s == kNone) return kNone;
    const int size = 2 << 20;
    setsockopt(s, SOL_SOCKET, SO_RCVBUF, reinterpret_cast<const char *>(&size), sizeof size);
    setsockopt(s, SOL_SOCKET, SO_SNDBUF, reinterpret_cast<const char *>(&size), sizeof size);
    const auto at = local(port);
    if (bind(s, reinterpret_cast<const sockaddr *>(&at), sizeof at) != 0) return kNone;
    dont_block(s);
    return s;
}
}  // namespace

Line line_of(const Json &args) {
    // One pass each. An owner's two home connections through a relay are "typical"; "bad" is busy Wi-Fi or far away.
    static const Line presets[] = {{"none"}, {"good", 5, 2, 0, 0}, {"typical", 12, 4, .2, 0}, {"bad", 20, 8, 1, 0}, {"awful", 45, 20, 3, 120}};
    Line line;
    const std::string name = args.value("connection", "");
    if (!name.empty()) {
        const auto it = std::find_if(std::begin(presets), std::end(presets), [&](const Line &p) { return p.name == name; });
        if (it == std::end(presets)) throw std::runtime_error("connection is none, good, typical, bad or awful");
        line = *it;
        if (name == "none") line.name.clear();
    }
    const struct { const char *key; double *value; double most; } own[] = {
        {"delay_ms", &line.delay_ms, 1000}, {"jitter_ms", &line.jitter_ms, 1000}, {"loss_percent", &line.loss_percent, 50}, {"hiccup_ms", &line.hiccup_ms, 3000}};
    for (const auto &o : own) if (args.contains(o.key)) {
        if (!args[o.key].is_number()) throw std::runtime_error(std::string(o.key) + " is a number");
        *o.value = args[o.key].get<double>();
        if (*o.value < 0 || *o.value > o.most) throw std::runtime_error(std::string(o.key) + " is 0 to " + std::to_string(int(o.most)));
        line.name = "own values";
    }
    return line;
}

Json describe(const Line &line) {
    if (line.name.empty()) return {{"name", "none"}};
    return {{"name", line.name}, {"delay_ms", line.delay_ms}, {"jitter_ms", line.jitter_ms}, {"loss_percent", line.loss_percent}, {"hiccup_ms", line.hiccup_ms},
            {"expected_ping_ms", std::lround(line.ping_ms())}, {"note", "per pass; a packet between two players passes twice, a ping four times"}};
}

int line_main(int argc, char **argv) {
    if (argc < 8) return 2;
#ifdef _WIN32
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) return 1;
#endif
    const auto relay = local(std::atoi(argv[2]));
    const double delay = std::atof(argv[4]), jitter = std::atof(argv[5]), loss = std::atof(argv[6]) / 100, hiccup = std::atof(argv[7]);
    const Socket front = udp(std::atoi(argv[3]));
    if (front == kNone) { std::fprintf(stderr, "the port is taken\n"); return 1; }
    struct Player { sockaddr_in address; Socket up; };
    struct Packet {
        double due; uint64_t order; Socket from; sockaddr_in to; std::vector<char> data;
        bool operator<(const Packet &o) const { return due != o.due ? due > o.due : order > o.order; }
    };
    std::vector<Player> players;
    std::map<uint64_t, size_t> known;
    std::priority_queue<Packet> held;
    std::mt19937 dice(std::random_device{}());
    std::uniform_real_distribution<double> roll(0, 1);
    const auto now = [t0 = std::chrono::steady_clock::now()] { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count(); };
    uint64_t order = 0, lost = 0;
    double heard = now(), told = 0, late_sum = 0, late_worst = 0;   // sent later than it was due: this process was not awake
    uint64_t sent = 0;
    std::vector<char> buffer(65536);
    while (now() - heard < 15 * 60 * 1000) {   // nobody has used it for a quarter of an hour: forgotten
        std::vector<pollfd> fds{{front, POLLIN, 0}};
        for (const auto &p : players) fds.push_back({p.up, POLLIN, 0});
        wait_for(fds, held.empty() ? 200 : std::clamp(int(std::ceil(held.top().due - now())), 0, 200));
        for (size_t n = 0; n < fds.size(); ++n) {
            if (!fds[n].revents) continue;
            for (;;) {
                sockaddr_in from{};
                socklen_t size = sizeof from;
                const auto got = recvfrom(fds[n].fd, buffer.data(), int(buffer.size()), 0, reinterpret_cast<sockaddr *>(&from), &size);
                if (got < 0) break;
                heard = now();
                Packet p{heard, ++order, front, {}, {buffer.data(), buffer.data() + got}};
                if (n == 0) {
                    const uint64_t key = uint64_t(ntohl(from.sin_addr.s_addr)) << 16 | ntohs(from.sin_port);
                    auto it = known.find(key);
                    if (it == known.end()) {
                        const Socket up = udp(0);
                        if (up == kNone) continue;
                        it = known.emplace(key, players.size()).first;
                        players.push_back({from, up});
                    }
                    p.from = players[it->second].up;
                    p.to = relay;
                } else p.to = players[n - 1].address;
                if (roll(dice) < loss) { ++lost; continue; }
                p.due += delay + roll(dice) * jitter;
                if (hiccup > 0) if (const double into = std::fmod(p.due, 5000); into < hiccup) p.due += hiccup - into;
                held.push(std::move(p));
            }
        }
        while (!held.empty() && held.top().due <= now()) {
            const Packet &p = held.top();
            const double late = now() - p.due;
            late_sum += late; late_worst = std::max(late_worst, late); ++sent;
            sendto(p.from, p.data.data(), int(p.data.size()), 0, reinterpret_cast<const sockaddr *>(&p.to), sizeof p.to);
            held.pop();
        }
        if (now() - told > 10000) { told = now(); std::printf("packets %llu lost %llu players %zu sent late by %.1f ms on average, worst %.1f\n", static_cast<unsigned long long>(order), static_cast<unsigned long long>(lost), players.size(),
            sent ? late_sum / double(sent) : 0., late_worst); late_sum = late_worst = 0; sent = 0; std::fflush(stdout); }
    }
    return 0;
}
}  // namespace agent_online_qa
