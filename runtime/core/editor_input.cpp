#include "editor_input.h"

#if !defined(_WIN32)
#include <chrono>
#include <cstdlib>
#include <cstring>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>

namespace editor_input {
namespace {
using Clock = std::chrono::steady_clock;
constexpr size_t kPacketSize = 1 + keyboard_input::Keys{}.size() / 8;
constexpr auto kInputTimeout = std::chrono::milliseconds(500);

class InputSocket {
public:
    InputSocket() {
        const char *path = std::getenv("EOD_EDITOR_INPUT_SOCKET");
        if (!path || !*path)
            return;

        embedded_ = true;
        if (std::strlen(path) >= sizeof(address_.sun_path))
            return;
        address_.sun_family = AF_UNIX;
        std::strcpy(address_.sun_path, path);
#ifdef __APPLE__
        address_.sun_len = sizeof(address_);
#endif
        fd_ = ::socket(AF_UNIX, SOCK_DGRAM, 0);
        if (fd_ >= 0 && ::bind(fd_, reinterpret_cast<sockaddr *>(&address_), sizeof(address_)) != 0) {
            ::close(fd_);
            fd_ = -1;
        }
    }

    ~InputSocket() {
        if (fd_ >= 0) {
            ::close(fd_);
            ::unlink(address_.sun_path);
        }
    }

    bool embedded() const { return embedded_; }

    bool refresh() {
        if (fd_ < 0)
            return false;
        // Full input snapshots keep key-up and loss of focus independent of older packets.
        for (int i = 0; i < 32; ++i) {
            std::array<uint8_t, kPacketSize + 1> packet{};
            const auto count = ::recv(fd_, packet.data(), packet.size(), MSG_DONTWAIT);
            if (count < 0)
                break;
            if (count != kPacketSize || packet[0] > 1)
                continue;
            focused_ = packet[0] != 0;
            last_packet_ = Clock::now();
            for (size_t key = 0; key < keys_.size(); ++key)
                keys_[key] = (packet[1 + key / 8] & (1 << (key % 8))) != 0;
        }
        return focused_ && Clock::now() - last_packet_ <= kInputTimeout;
    }

    const keyboard_input::Keys &keys() const { return keys_; }

private:
    sockaddr_un address_{};
    int fd_ = -1;
    bool embedded_ = false;
    bool focused_ = false;
    Clock::time_point last_packet_{};
    keyboard_input::Keys keys_{};
};

InputSocket &input_socket() {
    static InputSocket socket;
    return socket;
}
} // namespace

bool read_keys(keyboard_input::Keys &keys) {
    auto &socket = input_socket();
    if (!socket.embedded())
        return false;
    keys = socket.refresh() ? socket.keys() : keyboard_input::Keys{};
    return true;
}

bool driving() {
    return input_socket().refresh();
}
} // namespace editor_input

#else
bool editor_input::read_keys(keyboard_input::Keys &) { return false; }
bool editor_input::driving() { return false; }
#endif
