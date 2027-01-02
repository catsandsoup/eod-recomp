// POSIX (macOS + Linux) implementation of src/platform/file_io.h.
#include "platform/file_io.h"

#include <atomic>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fcntl.h>
#include <pthread.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <unistd.h>

#if defined(__APPLE__)
#include <dispatch/dispatch.h>
#include <pthread/qos.h>
#else
#include <condition_variable>
#include <mutex>
#include <sched.h>
#include <sys/syscall.h>
#include <thread>
#endif

namespace eod::platform {

namespace {
void set_error(std::string* err, const char* what, const char* path, int e) {
    if (!err) return;
    *err = what;
    *err += " '";
    *err += path;
    *err += "': ";
    *err += std::strerror(e);
}
}  // namespace

// ------------------------------------------------------------------ threads / clock
bool set_current_thread_qos(Priority p) {
#if defined(__APPLE__)
    const qos_class_t q = p == Priority::Foreground ? QOS_CLASS_USER_INITIATED : QOS_CLASS_BACKGROUND;
    return pthread_set_qos_class_self_np(q, 0) == 0;
#else
    const pid_t tid = static_cast<pid_t>(syscall(SYS_gettid));
    if (p == Priority::Background) {
        sched_param sp{};
        if (pthread_setschedparam(pthread_self(), SCHED_IDLE, &sp) == 0) return true;
        return setpriority(PRIO_PROCESS, static_cast<id_t>(tid), 10) == 0;
    }
    sched_param sp{};
    pthread_setschedparam(pthread_self(), SCHED_OTHER, &sp);
    return setpriority(PRIO_PROCESS, static_cast<id_t>(tid), 0) == 0;
#endif
}

void set_current_thread_name(const char* name) {
#if defined(__APPLE__)
    pthread_setname_np(name);
#else
    char buf[16];
    std::strncpy(buf, name, sizeof buf - 1);
    buf[sizeof buf - 1] = 0;
    pthread_setname_np(pthread_self(), buf);
#endif
}

std::uint64_t monotonic_ns() {
#if defined(__APPLE__)
    return clock_gettime_nsec_np(CLOCK_UPTIME_RAW);
#else
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return std::uint64_t(ts.tv_sec) * 1000000000ull + std::uint64_t(ts.tv_nsec);
#endif
}

// ------------------------------------------------------------------ virtual memory
std::size_t vm_page_size() {
    static const std::size_t s = static_cast<std::size_t>(sysconf(_SC_PAGESIZE));
    return s;
}

void* vm_reserve(std::size_t bytes) {
    void* p = mmap(nullptr, bytes, PROT_NONE, MAP_PRIVATE | MAP_ANON, -1, 0);
    return p == MAP_FAILED ? nullptr : p;
}

bool vm_commit(void* addr, std::size_t bytes) {
    return mprotect(addr, bytes, PROT_READ | PROT_WRITE) == 0;
}

void vm_decommit(void* addr, std::size_t bytes) {
    madvise(addr, bytes, MADV_DONTNEED);
    mprotect(addr, bytes, PROT_NONE);
}

void vm_release(void* addr, std::size_t bytes) {
    if (addr) munmap(addr, bytes);
}

// ------------------------------------------------------------------ MappedFile
bool MappedFile::open(const char* path, std::string* error) {
    close();
    const int fd = ::open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        set_error(error, "open", path, errno);
        return false;
    }
    struct stat st{};
    if (fstat(fd, &st) != 0) {
        set_error(error, "fstat", path, errno);
        ::close(fd);
        return false;
    }
#if defined(__APPLE__)
    fcntl(fd, F_RDAHEAD, 1);
#endif
    size_ = static_cast<std::size_t>(st.st_size);
    if (size_ == 0) {
        open_empty_ = true;
        ::close(fd);
        return true;
    }
    void* p = mmap(nullptr, size_, PROT_READ, MAP_PRIVATE, fd, 0);
    const int e = errno;
    ::close(fd);  // mapping keeps the file referenced
    if (p == MAP_FAILED) {
        size_ = 0;
        set_error(error, "mmap", path, e);
        return false;
    }
    madvise(p, size_, MADV_WILLNEED);
    data_ = p;
    return true;
}

void MappedFile::close() {
    if (data_) munmap(const_cast<void*>(data_), size_);
    data_ = nullptr;
    size_ = 0;
    open_empty_ = false;
}

void MappedFile::prefetch(std::size_t offset, std::size_t len) const {
    if (!data_ || offset >= size_) return;
    const std::size_t page = vm_page_size();
    const std::size_t start = offset / page * page;
    const std::size_t end = offset + len > size_ ? size_ : offset + len;
    madvise(const_cast<char*>(static_cast<const char*>(data_)) + start, end - start, MADV_WILLNEED);
}

void MappedFile::swap(MappedFile& o) noexcept {
    std::swap(data_, o.data_);
    std::swap(size_, o.size_);
    std::swap(open_empty_, o.open_empty_);
}

// ------------------------------------------------------------------ AsyncFile
struct ReadSlot {
    std::atomic<bool> busy{false};
    std::byte* dst = nullptr;
    std::uint64_t offset = 0;
    std::size_t len = 0;
    std::size_t copied = 0;
    ReadCallback cb = nullptr;
    void* user = nullptr;
};

#if defined(__APPLE__)
struct AsyncFile::Impl {
    dispatch_io_t channel = nullptr;
    dispatch_queue_t queue = nullptr;
    std::atomic<std::uint32_t> in_flight{0};
    ReadSlot slots[kMaxInFlight];
};
#else
// Linux: positional reads on one dedicated I/O thread (io_uring not required at this scale).
struct AsyncFile::Impl {
    int fd = -1;
    std::atomic<std::uint32_t> in_flight{0};
    ReadSlot slots[kMaxInFlight];
    std::mutex mu;
    std::condition_variable cv;
    ReadSlot* queue[kMaxInFlight];
    std::size_t head = 0, tail = 0;  // ring indices (mod kMaxInFlight), guarded by mu
    bool stop = false;
    std::thread worker;

    void run() {
        set_current_thread_name("eod-io");
        for (;;) {
            ReadSlot* s;
            {
                std::unique_lock lk(mu);
                cv.wait(lk, [&] { return stop || head != tail; });
                if (head == tail) return;  // stop and drained
                s = queue[head % kMaxInFlight];
                ++head;
            }
            int err = 0;
            while (s->copied < s->len) {
                const ssize_t n = pread(fd, s->dst + s->copied, s->len - s->copied, off_t(s->offset + s->copied));
                if (n < 0) {
                    if (errno == EINTR) continue;
                    err = errno;
                    break;
                }
                if (n == 0) break;  // EOF
                s->copied += std::size_t(n);
            }
            ReadCallback cb = s->cb;
            void* user = s->user;
            const std::size_t got = s->copied;
            s->busy.store(false, std::memory_order_release);
            cb(user, err, got);
            if (in_flight.fetch_sub(1, std::memory_order_acq_rel) == 1) in_flight.notify_all();
        }
    }
};
#endif

AsyncFile::AsyncFile() = default;
AsyncFile::~AsyncFile() { close(); }

bool AsyncFile::open(const char* path, std::string* error) {
    close();
    const int fd = ::open(path, O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        set_error(error, "open", path, errno);
        return false;
    }
    struct stat st{};
    if (fstat(fd, &st) != 0) {
        set_error(error, "fstat", path, errno);
        ::close(fd);
        return false;
    }
    size_ = std::uint64_t(st.st_size);
    impl_ = new Impl();  // cold path: once per open
#if defined(__APPLE__)
    impl_->queue = dispatch_get_global_queue(QOS_CLASS_USER_INITIATED, 0);
    impl_->channel = dispatch_io_create(DISPATCH_IO_RANDOM, fd, impl_->queue, ^(int) { ::close(fd); });
    if (!impl_->channel) {
        ::close(fd);
        delete impl_;
        impl_ = nullptr;
        set_error(error, "dispatch_io_create", path, EIO);
        return false;
    }
#else
    impl_->fd = fd;
    impl_->worker = std::thread([p = impl_] { p->run(); });
#endif
    return true;
}

void AsyncFile::wait_idle() {
    if (!impl_) return;
    for (std::uint32_t n = impl_->in_flight.load(std::memory_order_acquire); n != 0;
         n = impl_->in_flight.load(std::memory_order_acquire))
        impl_->in_flight.wait(n, std::memory_order_acquire);
}

void AsyncFile::close() {
    if (!impl_) return;
    wait_idle();
#if defined(__APPLE__)
    dispatch_io_close(impl_->channel, 0);
    dispatch_release(impl_->channel);
#else
    {
        std::lock_guard lk(impl_->mu);
        impl_->stop = true;
    }
    impl_->cv.notify_all();
    impl_->worker.join();
    ::close(impl_->fd);
#endif
    delete impl_;
    impl_ = nullptr;
    size_ = 0;
}

bool AsyncFile::read(std::uint64_t offset, std::span<std::byte> dst, ReadCallback cb, void* user) {
    if (!impl_ || !cb) return false;
    ReadSlot* s = nullptr;
    for (auto& slot : impl_->slots) {
        bool expected = false;
        if (slot.busy.compare_exchange_strong(expected, true, std::memory_order_acquire)) {
            s = &slot;
            break;
        }
    }
    if (!s) return false;
    s->dst = dst.data();
    s->offset = offset;
    s->len = dst.size();
    s->copied = 0;
    s->cb = cb;
    s->user = user;
    impl_->in_flight.fetch_add(1, std::memory_order_acq_rel);
#if defined(__APPLE__)
    Impl* impl = impl_;
    dispatch_io_read(impl_->channel, off_t(offset), dst.size(), impl_->queue,
                     ^(bool done, dispatch_data_t data, int error) {
                         if (data) {
                             dispatch_data_apply(data, ^bool(dispatch_data_t, size_t, const void* buf, size_t n) {
                                 const std::size_t room = s->len - s->copied;
                                 const std::size_t take = n < room ? n : room;
                                 std::memcpy(s->dst + s->copied, buf, take);
                                 s->copied += take;
                                 return true;
                             });
                         }
                         if (!done) return;
                         ReadCallback c = s->cb;
                         void* u = s->user;
                         const std::size_t got = s->copied;
                         s->busy.store(false, std::memory_order_release);
                         c(u, error, got);
                         if (impl->in_flight.fetch_sub(1, std::memory_order_acq_rel) == 1) impl->in_flight.notify_all();
                     });
#else
    {
        std::lock_guard lk(impl_->mu);
        impl_->queue[impl_->tail % kMaxInFlight] = s;
        ++impl_->tail;
    }
    impl_->cv.notify_one();
#endif
    return true;
}

std::string app_data_dir() {
    if (const char* o = std::getenv("EOD_APP_SUPPORT"); o && *o) return o;
#if defined(__APPLE__)
    if (const char* h = std::getenv("HOME"); h && *h) return std::string(h) + "/Library/Application Support/EveOfDestruction";
#else
    if (const char* x = std::getenv("XDG_DATA_HOME"); x && *x) return std::string(x) + "/EveOfDestruction";
    if (const char* h = std::getenv("HOME"); h && *h) return std::string(h) + "/.local/share/EveOfDestruction";
#endif
    return {};
}

}  // namespace eod::platform
