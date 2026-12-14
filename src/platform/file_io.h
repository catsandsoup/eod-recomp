// OS services for eod_core: memory-mapped files, async reads, virtual memory, thread QoS, clock.
// Every OS call in the engine core lives behind this header (file_io_posix.cpp / file_io_win32.cpp).
// Spec: docs/CPP20_ARCHITECTURE_SPEC.md "Platform".
#pragma once
#include <cstddef>
#include <cstdint>
#include <span>
#include <string>

namespace eod::platform {

// Thread scheduling class. Foreground = load/cook/frame jobs (macOS QOS_CLASS_USER_INITIATED,
// Windows normal, Linux nice 0). Background = prefault/autosave (QOS_CLASS_BACKGROUND,
// THREAD_PRIORITY_BELOW_NORMAL, Linux SCHED_IDLE falling back to nice 10).
enum class Priority : std::uint8_t { Foreground = 0, Background = 1 };

bool set_current_thread_qos(Priority p);
void set_current_thread_name(const char* name);  // <= 15 chars kept on Linux
std::uint64_t monotonic_ns();

// Per-user app data dir, UTF-8 ("" if unknown). EOD_APP_SUPPORT overrides. macOS
// ~/Library/Application Support/TDEODRecomp, Windows %LOCALAPPDATA%\TDEODRecomp,
// Linux $XDG_DATA_HOME/TDEODRecomp (else ~/.local/share/TDEODRecomp).
std::string app_data_dir();

// Virtual memory. reserve = address space only; commit = backed pages (zero-filled on first touch).
std::size_t vm_page_size();
void* vm_reserve(std::size_t bytes);                    // nullptr on failure
bool vm_commit(void* addr, std::size_t bytes);          // addr/bytes page-aligned
void vm_decommit(void* addr, std::size_t bytes);        // returns pages to the OS, keeps reservation
void vm_release(void* addr, std::size_t bytes);         // whole reservation

// Read-only file mapping. Kernel read-ahead hints are applied on open.
class MappedFile {
public:
    MappedFile() = default;
    ~MappedFile() { close(); }
    MappedFile(const MappedFile&) = delete;
    MappedFile& operator=(const MappedFile&) = delete;
    MappedFile(MappedFile&& o) noexcept { swap(o); }
    MappedFile& operator=(MappedFile&& o) noexcept { close(); swap(o); return *this; }

    // utf8_path; on failure returns false and fills *error (if non-null).
    bool open(const char* utf8_path, std::string* error = nullptr);
    void close();
    bool is_open() const { return data_ != nullptr || open_empty_; }
    std::span<const std::byte> bytes() const { return {static_cast<const std::byte*>(data_), size_}; }
    std::size_t size() const { return size_; }
    // Ask the kernel to start paging in [offset, offset+len) (madvise WILLNEED / PrefetchVirtualMemory).
    void prefetch(std::size_t offset, std::size_t len) const;

private:
    void swap(MappedFile& o) noexcept;
    const void* data_ = nullptr;
    std::size_t size_ = 0;
    bool open_empty_ = false;
#if defined(_WIN32)
    void* mapping_ = nullptr;  // HANDLE
#endif
};

// Asynchronous positional reads into caller-owned memory. The callback runs on an OS/I/O thread;
// it must be cheap (typically: set a flag or submit a job). Fixed request capacity, no heap per read.
using ReadCallback = void (*)(void* user, int error, std::size_t bytes_read);

class AsyncFile {
public:
    static constexpr std::size_t kMaxInFlight = 64;

    AsyncFile();
    ~AsyncFile();
    AsyncFile(const AsyncFile&) = delete;
    AsyncFile& operator=(const AsyncFile&) = delete;

    bool open(const char* utf8_path, std::string* error = nullptr);
    void close();  // waits for in-flight reads to complete
    std::uint64_t size() const { return size_; }
    // Returns false if the request could not be queued (closed, too many in flight, OS error);
    // in that case the callback is NOT called.
    bool read(std::uint64_t offset, std::span<std::byte> dst, ReadCallback cb, void* user);
    void wait_idle();  // blocks until no reads are in flight

    struct Impl;

private:
    Impl* impl_ = nullptr;  // fixed-size per-file state, allocated once on open (cold path)
    std::uint64_t size_ = 0;
};

}  // namespace eod::platform
