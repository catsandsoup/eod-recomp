// Windows implementation of src/platform/file_io.h.
#include "platform/file_io.h"

// PrefetchVirtualMemory needs Windows 8 headers; some toolchains default lower.
#if !defined(_WIN32_WINNT) || _WIN32_WINNT < 0x0602
#undef _WIN32_WINNT
#undef WINVER
#define _WIN32_WINNT 0x0A00
#define WINVER 0x0A00
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <atomic>
#include <cstdlib>
#include <cstring>

namespace eod::platform {

namespace {
// UTF-8 -> UTF-16 into a thread-local fixed buffer (long-path capable, no heap).
const wchar_t* widen(const char* utf8) {
    thread_local wchar_t buf[32768];
    const int n = MultiByteToWideChar(CP_UTF8, 0, utf8, -1, buf, int(sizeof buf / sizeof buf[0]));
    if (n <= 0) buf[0] = 0;
    return buf;
}

void set_error(std::string* err, const char* what, const char* path, DWORD e) {
    if (!err) return;
    char msg[256] = {};
    FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, nullptr, e, 0, msg, sizeof msg, nullptr);
    *err = what;
    *err += " '";
    *err += path;
    *err += "': ";
    *err += msg;
}
}  // namespace

// ------------------------------------------------------------------ threads / clock
bool set_current_thread_qos(Priority p) {
    const int prio = p == Priority::Foreground ? THREAD_PRIORITY_NORMAL : THREAD_PRIORITY_BELOW_NORMAL;
    return SetThreadPriority(GetCurrentThread(), prio) != 0;
}

void set_current_thread_name(const char* name) {
    // Looked up at run time: the Windows 10 1607+ export is missing from older Windows and MinGW's default headers.
    using SetDesc = HRESULT(WINAPI *)(HANDLE, PCWSTR);
    static const auto set_desc = reinterpret_cast<SetDesc>(
        reinterpret_cast<void *>(GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "SetThreadDescription")));
    if (set_desc) set_desc(GetCurrentThread(), widen(name));
}

std::uint64_t monotonic_ns() {
    static const std::uint64_t freq = [] {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return std::uint64_t(f.QuadPart);
    }();
    LARGE_INTEGER c;
    QueryPerformanceCounter(&c);
    const std::uint64_t t = std::uint64_t(c.QuadPart);
    return t / freq * 1000000000ull + t % freq * 1000000000ull / freq;
}

// ------------------------------------------------------------------ virtual memory
std::size_t vm_page_size() {
    static const std::size_t s = [] {
        SYSTEM_INFO si;
        GetSystemInfo(&si);
        return std::size_t(si.dwPageSize);
    }();
    return s;
}

void* vm_reserve(std::size_t bytes) { return VirtualAlloc(nullptr, bytes, MEM_RESERVE, PAGE_NOACCESS); }

bool vm_commit(void* addr, std::size_t bytes) {
    return VirtualAlloc(addr, bytes, MEM_COMMIT, PAGE_READWRITE) != nullptr;
}

void vm_decommit(void* addr, std::size_t bytes) { VirtualFree(addr, bytes, MEM_DECOMMIT); }

void vm_release(void* addr, std::size_t) {
    if (addr) VirtualFree(addr, 0, MEM_RELEASE);
}

// ------------------------------------------------------------------ MappedFile
bool MappedFile::open(const char* path, std::string* error) {
    close();
    HANDLE f = CreateFileW(widen(path), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        set_error(error, "CreateFileW", path, GetLastError());
        return false;
    }
    LARGE_INTEGER sz{};
    if (!GetFileSizeEx(f, &sz)) {
        set_error(error, "GetFileSizeEx", path, GetLastError());
        CloseHandle(f);
        return false;
    }
    size_ = std::size_t(sz.QuadPart);
    if (size_ == 0) {
        open_empty_ = true;
        CloseHandle(f);
        return true;
    }
    HANDLE m = CreateFileMappingW(f, nullptr, PAGE_READONLY, 0, 0, nullptr);
    CloseHandle(f);
    if (!m) {
        size_ = 0;
        set_error(error, "CreateFileMappingW", path, GetLastError());
        return false;
    }
    void* p = MapViewOfFile(m, FILE_MAP_READ, 0, 0, 0);
    if (!p) {
        size_ = 0;
        set_error(error, "MapViewOfFile", path, GetLastError());
        CloseHandle(m);
        return false;
    }
    mapping_ = m;
    data_ = p;
    prefetch(0, size_);
    return true;
}

void MappedFile::close() {
    if (data_) UnmapViewOfFile(data_);
    if (mapping_) CloseHandle(mapping_);
    data_ = nullptr;
    mapping_ = nullptr;
    size_ = 0;
    open_empty_ = false;
}

void MappedFile::prefetch(std::size_t offset, std::size_t len) const {
    if (!data_ || offset >= size_) return;
    WIN32_MEMORY_RANGE_ENTRY r;
    r.VirtualAddress = const_cast<char*>(static_cast<const char*>(data_)) + offset;
    r.NumberOfBytes = offset + len > size_ ? size_ - offset : len;
    PrefetchVirtualMemory(GetCurrentProcess(), 1, &r, 0);
}

void MappedFile::swap(MappedFile& o) noexcept {
    std::swap(data_, o.data_);
    std::swap(size_, o.size_);
    std::swap(open_empty_, o.open_empty_);
    std::swap(mapping_, o.mapping_);
}

// ------------------------------------------------------------------ AsyncFile (overlapped + thread-pool I/O)
struct ReadSlot {
    OVERLAPPED ov{};  // first member: completion hands back &ov
    std::atomic<bool> busy{false};
    ReadCallback cb = nullptr;
    void* user = nullptr;
    AsyncFile::Impl* owner = nullptr;
};

struct AsyncFile::Impl {
    HANDLE file = INVALID_HANDLE_VALUE;
    PTP_IO io = nullptr;
    std::atomic<std::uint32_t> in_flight{0};
    ReadSlot slots[kMaxInFlight];
};

namespace {
void CALLBACK on_io_complete(PTP_CALLBACK_INSTANCE, void*, void* overlapped, ULONG result, ULONG_PTR bytes, PTP_IO) {
    auto* s = reinterpret_cast<ReadSlot*>(overlapped);
    AsyncFile::Impl* impl = s->owner;
    ReadCallback cb = s->cb;
    void* user = s->user;
    s->busy.store(false, std::memory_order_release);
    cb(user, result == ERROR_HANDLE_EOF ? 0 : int(result), std::size_t(bytes));
    if (impl->in_flight.fetch_sub(1, std::memory_order_acq_rel) == 1) impl->in_flight.notify_all();
}
}  // namespace

AsyncFile::AsyncFile() = default;
AsyncFile::~AsyncFile() { close(); }

bool AsyncFile::open(const char* path, std::string* error) {
    close();
    HANDLE f = CreateFileW(widen(path), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                           FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, nullptr);
    if (f == INVALID_HANDLE_VALUE) {
        set_error(error, "CreateFileW", path, GetLastError());
        return false;
    }
    LARGE_INTEGER sz{};
    GetFileSizeEx(f, &sz);
    size_ = std::uint64_t(sz.QuadPart);
    impl_ = new Impl();  // cold path: once per open
    impl_->file = f;
    for (auto& s : impl_->slots) s.owner = impl_;
    impl_->io = CreateThreadpoolIo(f, on_io_complete, nullptr, nullptr);
    if (!impl_->io) {
        set_error(error, "CreateThreadpoolIo", path, GetLastError());
        CloseHandle(f);
        delete impl_;
        impl_ = nullptr;
        return false;
    }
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
    WaitForThreadpoolIoCallbacks(impl_->io, FALSE);
    CloseThreadpoolIo(impl_->io);
    CloseHandle(impl_->file);
    delete impl_;
    impl_ = nullptr;
    size_ = 0;
}

bool AsyncFile::read(std::uint64_t offset, std::span<std::byte> dst, ReadCallback cb, void* user) {
    if (!impl_ || !cb || dst.size() > 0xFFFFFFFFull) return false;
    ReadSlot* s = nullptr;
    for (auto& slot : impl_->slots) {
        bool expected = false;
        if (slot.busy.compare_exchange_strong(expected, true, std::memory_order_acquire)) {
            s = &slot;
            break;
        }
    }
    if (!s) return false;
    std::memset(&s->ov, 0, sizeof s->ov);
    s->ov.Offset = DWORD(offset);
    s->ov.OffsetHigh = DWORD(offset >> 32);
    s->cb = cb;
    s->user = user;
    impl_->in_flight.fetch_add(1, std::memory_order_acq_rel);
    StartThreadpoolIo(impl_->io);
    if (!ReadFile(impl_->file, dst.data(), DWORD(dst.size()), nullptr, &s->ov)) {
        const DWORD e = GetLastError();
        if (e != ERROR_IO_PENDING) {
            CancelThreadpoolIo(impl_->io);
            s->busy.store(false, std::memory_order_release);
            if (impl_->in_flight.fetch_sub(1, std::memory_order_acq_rel) == 1) impl_->in_flight.notify_all();
            return false;
        }
    }
    return true;
}

std::string app_data_dir() {
    auto utf8 = [](const wchar_t* w) {
        const int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
        std::string s(n > 0 ? std::size_t(n - 1) : 0, '\0');
        if (n > 1) WideCharToMultiByte(CP_UTF8, 0, w, -1, s.data(), n, nullptr, nullptr);
        return s;
    };
    if (const wchar_t* o = _wgetenv(L"EOD_APP_SUPPORT"); o && *o) return utf8(o);
    if (const wchar_t* l = _wgetenv(L"LOCALAPPDATA"); l && *l) return utf8(l) + "\\EveOfDestruction";
    return {};
}

}  // namespace eod::platform
