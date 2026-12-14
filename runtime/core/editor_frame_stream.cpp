#include "editor_frame_stream.h"

#ifdef __APPLE__
#include <cerrno>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <sys/file.h>
#include <sys/mman.h>
#include <unistd.h>

namespace {
// The Qt reader holds a shared flock while it copies an image. Drop a frame
// when it is busy so that the reader cannot stall game rendering.
struct FrameHeader {
    char magic[4] = {'E', 'O', 'D', 'F'};
    uint32_t version = 1;
    uint32_t header_size = 32;
    uint32_t width;
    uint32_t height;
    uint32_t stride;
    uint64_t sequence;
};
static_assert(sizeof(FrameHeader) == 32);
constexpr size_t kFileSize = sizeof(FrameHeader) +
    editor_frame_stream::kWidth * editor_frame_stream::kHeight * sizeof(uint32_t);

class Stream {
public:
    Stream() {
        const char *path = std::getenv("EOD_EDITOR_FRAME_STREAM");
        if (!path || path[0] != '/') return;
        fd_ = open(path, O_RDWR | O_CREAT | O_EXCL | O_NOFOLLOW | O_CLOEXEC, 0600);
        if (fd_ >= 0) {
            if (ftruncate(fd_, kFileSize) == 0) {
                void *memory = mmap(nullptr, kFileSize, PROT_READ | PROT_WRITE, MAP_SHARED, fd_, 0);
                if (memory != MAP_FAILED) {
                    memory_ = memory;
                    return;
                }
            }
            const int error = errno;
            close(fd_);
            fd_ = -1;
            unlink(path);
            errno = error;
        }
        std::fprintf(stderr, "[editor] frame stream unavailable: %s\n", std::strerror(errno));
    }

    ~Stream() {
        if (memory_) munmap(memory_, kFileSize);
        if (fd_ >= 0) close(fd_);
    }

    bool enabled() const { return memory_ != nullptr; }
    bool publish(const uint32_t *rgba, int width, int height) {
        if (!enabled() || !rgba || width <= 0 || width > editor_frame_stream::kWidth ||
            height <= 0 || height > editor_frame_stream::kHeight || flock(fd_, LOCK_EX | LOCK_NB) != 0)
            return false;
        auto *pixels = reinterpret_cast<uint32_t *>(static_cast<char *>(memory_) + sizeof(FrameHeader));
        const size_t count = size_t(width) * height;
        for (size_t i = 0; i < count; ++i)
            pixels[i] = rgba[i] | 0xff000000u;
        FrameHeader header;
        header.width = uint32_t(width);
        header.height = uint32_t(height);
        header.stride = uint32_t(width * sizeof(uint32_t));
        header.sequence = ++sequence_;
        std::memcpy(memory_, &header, sizeof(header));
        flock(fd_, LOCK_UN);
        return true;
    }

private:
    int fd_ = -1;
    void *memory_ = nullptr;
    uint64_t sequence_ = 0;
};

Stream &stream() {
    static Stream active;
    return active;
}
}

bool editor_frame_stream::enabled() { return stream().enabled(); }
bool editor_frame_stream::publish(const uint32_t *rgba, int width, int height) {
    return stream().publish(rgba, width, height);
}
#else
bool editor_frame_stream::enabled() { return false; }
bool editor_frame_stream::publish(const uint32_t *, int, int) { return false; }
#endif
