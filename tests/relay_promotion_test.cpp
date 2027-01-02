// relay_promotion_test.cpp - AC-04 & AC-05:
// Simulates symmetric-NAT peers (all direct packets dropped) against a real local loopback
// garage_relay::Relay instance over UDP sockets, verifying auto-promotion to relay in <= 1.5 s
// with >= 95% join success rate across 25 trials, plus dead-host timeout / plain-English reasons.
#include "../tools/relay/relay_core.h"
#include "netplay_relay.h"
#include "play_stats.h"

#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <thread>
#include <vector>

namespace {
uint64_t now_us() {
    return static_cast<uint64_t>(
        std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count());
}

int make_udp_socket(uint16_t &out_port) {
    const int fd = ::socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) return -1;
    const int flags = ::fcntl(fd, F_GETFL, 0);
    ::fcntl(fd, F_SETFL, flags | O_NONBLOCK);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    addr.sin_port = htons(0);
    if (::bind(fd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) != 0) {
        ::close(fd);
        return -1;
    }
    socklen_t len = sizeof(addr);
    ::getsockname(fd, reinterpret_cast<sockaddr *>(&addr), &len);
    out_port = ntohs(addr.sin_port);
    return fd;
}
}  // namespace

int main() {
    using namespace garage_relay;

    // Spin up a real local loopback UDP relay server thread using relay_core.h.
    uint16_t relay_port = 0;
    const int relay_fd = make_udp_socket(relay_port);
    if (relay_fd < 0) {
        std::fprintf(stderr, "FAIL: could not bind loopback relay socket\n");
        return 1;
    }

    std::atomic<bool> stop_relay{false};
    std::thread relay_thread([&] {
        Relay server([&](const Address &to, const uint8_t *data, size_t n) {
            sockaddr_in dst{};
            dst.sin_family = AF_INET;
            dst.sin_addr.s_addr = htonl(to.ip);
            dst.sin_port = htons(to.port);
            ::sendto(relay_fd, data, n, 0, reinterpret_cast<const sockaddr *>(&dst), sizeof(dst));
        }, Key{42}, /*direct=*/true);

        uint8_t buf[2048];
        const auto t0 = std::chrono::steady_clock::now();
        while (!stop_relay.load(std::memory_order_relaxed)) {
            sockaddr_in src{};
            socklen_t srclen = sizeof(src);
            const ssize_t n = ::recvfrom(relay_fd, buf, sizeof(buf), 0, reinterpret_cast<sockaddr *>(&src), &srclen);
            const double now_s = 70.0 + std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
            if (n > 0) {
                const Address from{ntohl(src.sin_addr.s_addr), ntohs(src.sin_port)};
                server.handle(buf, static_cast<size_t>(n), from, now_s);
            } else {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
        }
    });

    // Point GarageRelay at our local loopback relay via env var.
    const std::string relay_env = "127.0.0.1:" + std::to_string(relay_port);
    ::setenv("EOD_NETPLAY_RELAY", relay_env.c_str(), 1);

    constexpr int kTrials = 25;
    int successes = 0;
    double max_promote_ms = 0.0;

    for (int trial = 0; trial < kTrials; ++trial) {
        uint16_t hp = 0, gp = 0;
        const int host_fd = make_udp_socket(hp);
        const int guest_fd = make_udp_socket(gp);
        if (host_fd < 0 || guest_fd < 0) {
            if (host_fd >= 0) ::close(host_fd);
            if (guest_fd >= 0) ::close(guest_fd);
            continue;
        }

        const std::string secret = "AC04TRIAL" + std::to_string(trial);
        netplay::GarageRelay host_relay, guest_relay;
        host_relay.start(secret, true);
        // Wait for host to register room on the local loopback relay (~2 ms).
        const uint64_t host_t0 = now_us();
        while (!host_relay.ready() && now_us() - host_t0 < 1000000ull) {
            const uint64_t t = now_us();
            host_relay.poll(host_fd, t);
            uint8_t pkt[1500];
            sockaddr_in src{};
            socklen_t slen = sizeof(src);
            const ssize_t n = ::recvfrom(host_fd, pkt, sizeof(pkt), 0, reinterpret_cast<sockaddr *>(&src), &slen);
            if (n > 0) {
                int sz = static_cast<int>(n);
                sockaddr_in peer{};
                host_relay.receive(src, pkt, sz, peer, t);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
        guest_relay.start(secret, false);

        // Simulate symmetric NAT: guest has a direct candidate target that drops 100% of packets,
        // so it must auto-promote to the relay via choose_relay(t) within <= 1.5 s.
        bool promoted = false;
        bool joined = false;
        const uint64_t t_start = now_us();
        uint64_t ready_at = 0;
        uint64_t promoted_at = 0;
        uint64_t last_send = 0;

        // Pre-populate a bogus non-relayed target (symmetric NAT blackhole) to prove the removed
        // d.targets.empty() gate no longer blocks relay promotion.
        sockaddr_in blackhole{};
        blackhole.sin_family = AF_INET;
        blackhole.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
        blackhole.sin_port = htons(1);
        std::vector<sockaddr_in> targets{blackhole};

        while (now_us() - t_start < 3000000ull && !joined) {
            const uint64_t t = now_us();
            host_relay.poll(host_fd, t);
            guest_relay.poll(guest_fd, t);

            // Drain host socket
            {
                uint8_t pkt[1500];
                sockaddr_in src{};
                socklen_t slen = sizeof(src);
                const ssize_t n = ::recvfrom(host_fd, pkt, sizeof(pkt), 0, reinterpret_cast<sockaddr *>(&src), &slen);
                if (n > 0) {
                    int sz = static_cast<int>(n);
                    sockaddr_in peer{};
                    if (host_relay.receive(src, pkt, sz, peer, t) && netplay::GarageRelay::relayed(peer) &&
                        sz >= 4 && pkt[0] == 0x7D && pkt[1] == 0x3E && pkt[2] == 1) {
                        const std::vector<uint8_t> welcome{0x7D, 0x3E, 2, 0};
                        host_relay.send(host_fd, peer, welcome);
                    }
                }
            }

            // Drain guest socket
            {
                uint8_t pkt[1500];
                sockaddr_in src{};
                socklen_t slen = sizeof(src);
                const ssize_t n = ::recvfrom(guest_fd, pkt, sizeof(pkt), 0, reinterpret_cast<sockaddr *>(&src), &slen);
                if (n > 0) {
                    int sz = static_cast<int>(n);
                    sockaddr_in peer{};
                    if (guest_relay.receive(src, pkt, sz, peer, t) && netplay::GarageRelay::relayed(peer) &&
                        sz >= 4 && pkt[0] == 0x7D && pkt[1] == 0x3E && pkt[2] == 2) {
                        joined = true;
                        break;
                    }
                }
            }

            if (guest_relay.ready() && !ready_at) ready_at = t;

            // Mirror netplay_session.cpp:5239 (removed d.targets.empty() gate!)
            if (!promoted && guest_relay.choose_relay(t)) {
                if (targets.empty() || !netplay::GarageRelay::relayed(targets.front())) {
                    targets.assign(1, guest_relay.peer(1));
                    promoted = true;
                    promoted_at = t;
                }
            }

            if (promoted && t - last_send >= 50000ull) {
                last_send = t;
                const std::vector<uint8_t> join_pkt{0x7D, 0x3E, 1, 0};
                guest_relay.send(guest_fd, targets.front(), join_pkt);
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }

        if (joined && promoted && ready_at > 0) {
            const double promote_ms = static_cast<double>(promoted_at - ready_at) / 1000.0;
            if (promote_ms > max_promote_ms) max_promote_ms = promote_ms;
            if (promote_ms <= 1500.0) ++successes;
        }

        host_relay.stop(host_fd);
        guest_relay.stop(guest_fd);
        ::close(host_fd);
        ::close(guest_fd);
    }

    // AC-05: Unreachable/dead host (room does not exist on relay) -> error == 'N' ("not found") well within <= 10 s
    bool ac05_not_found = false;
    double ac05_ms = 0.0;
    {
        uint16_t gp = 0;
        const int guest_fd = make_udp_socket(gp);
        netplay::GarageRelay guest_relay;
        guest_relay.start("NONEXISTENT_DEAD_HOST_ROOM", false);
        const uint64_t t0 = now_us();
        while (now_us() - t0 < 5000000ull) {
            const uint64_t t = now_us();
            guest_relay.poll(guest_fd, t);
            uint8_t pkt[1500];
            sockaddr_in src{};
            socklen_t slen = sizeof(src);
            const ssize_t n = ::recvfrom(guest_fd, pkt, sizeof(pkt), 0, reinterpret_cast<sockaddr *>(&src), &slen);
            if (n > 0) {
                int sz = static_cast<int>(n);
                sockaddr_in peer{};
                guest_relay.receive(src, pkt, sz, peer, t);
            }
            if (guest_relay.error() == 'N') {
                ac05_not_found = true;
                ac05_ms = static_cast<double>(now_us() - t0) / 1000.0;
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        guest_relay.stop(guest_fd);
        ::close(guest_fd);
    }

    stop_relay.store(true, std::memory_order_relaxed);
    relay_thread.join();
    ::close(relay_fd);

    const double rate = 100.0 * static_cast<double>(successes) / static_cast<double>(kTrials);
    const std::string reason_not_found = play_stats::join_reason("Room not found. Check the code or ask your friend to host.");
    const std::string reason_no_answer = play_stats::join_reason("The room did not respond. Check your connection and try again.");

    std::printf("[relay_promotion_test] trials=%d successes=%d rate=%.1f%% max_promote_ms=%.1f ac05_not_found=%d ac05_ms=%.1f reasons=(%s,%s)\n",
                kTrials, successes, rate, max_promote_ms, ac05_not_found ? 1 : 0, ac05_ms,
                reason_not_found.c_str(), reason_no_answer.c_str());

    const bool ac04_ok = (successes * 100 >= kTrials * 95) && (max_promote_ms <= 1500.0);
    const bool ac05_ok = ac05_not_found && ac05_ms <= 10000.0 &&
                         reason_not_found == "not found" && reason_no_answer == "no answer";
    return (ac04_ok && ac05_ok) ? 0 : 1;
}
