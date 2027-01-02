#include "crash_handler.h"

#include <algorithm>
#include <atomic>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <exception>
#include <filesystem>
#include <vector>

#include "host_file.h"
#include "log.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <process.h>
#include <direct.h>
#include <windows.h>
#include <dbghelp.h>
#else
#include <cerrno>
#include <fcntl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <unistd.h>
#if defined(__APPLE__) || defined(__GLIBC__)
#include <execinfo.h>
#endif
#endif

namespace {

// Fixed pre-allocated buffers so crash handlers do not depend on heap allocation.
char g_crash_dir[1024];
char g_log_path[1024];
char g_app_version[128];
char g_last_report[1024];
char g_last_dump[1024];
void (*g_ee_state_callback)(FILE *out) = nullptr;

std::atomic<bool> g_installed{false};
std::atomic<bool> g_in_crash{false};

// ---- 64 KB Zero-Alloc Lock-Free Ring-Buffer Flight Recorder (512 x 128 B = 65,536 B) ----
constexpr size_t kFlightSlots = 512;
constexpr size_t kFlightMaxFlush = 500;
constexpr size_t kFlightDetailCap = 106;

struct alignas(64) FlightSlot {
    std::atomic<uint64_t> seq{0};
    uint64_t ts_us = 0;
    uint32_t code = 0;
    uint8_t kind = 0;
    uint8_t detail_len = 0;
    char detail[kFlightDetailCap]{};
};
static_assert(sizeof(FlightSlot) == 128, "FlightSlot must be exactly 128 bytes");

alignas(64) FlightSlot g_flight_ring[kFlightSlots];
static_assert(sizeof(g_flight_ring) == 65536, "Flight recorder ring buffer must be exactly 64 KB");
std::atomic<uint64_t> g_flight_write_seq{0};

uint64_t flight_now_us() noexcept {
#ifdef _WIN32
    FILETIME ft{};
    GetSystemTimeAsFileTime(&ft);
    const uint64_t t = (static_cast<uint64_t>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
    return t / 10u;
#else
    struct timespec ts{};
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<uint64_t>(ts.tv_sec) * 1000000ull + static_cast<uint64_t>(ts.tv_nsec) / 1000ull;
#endif
}

const char *flight_kind_name(uint8_t k) noexcept {
    switch (static_cast<FlightEventKind>(k)) {
    case FlightEventKind::OnlineState:  return "ONLINE";
    case FlightEventKind::ScreenId:     return "SCREEN";
    case FlightEventKind::PacketHeader: return "PKT";
    case FlightEventKind::CareerHook:   return "CAREER";
    case FlightEventKind::EveHook:      return "EVE";
    case FlightEventKind::PaintHook:    return "PAINT";
    default:                            return "GEN";
    }
}

// Pure async-signal-safe UTC timestamp (YYYYMMDD_HHMMSS) avoiding localtime_r locks.
void format_utc_timestamp_portable(char *out, size_t cap) noexcept {
    if (cap < 16) {
        if (cap > 0) out[0] = '\0';
        return;
    }
    const long long t = (long long)std::time(nullptr);
    long long days = t / 86400;
    long long rem = t % 86400;
    if (rem < 0) { rem += 86400; --days; }
    const int hh = (int)(rem / 3600);
    const int mm = (int)((rem % 3600) / 60);
    const int ss = (int)(rem % 60);
    days += 719468;
    const long long era = (days >= 0 ? days : days - 146096) / 146097;
    const unsigned doe = (unsigned)(days - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long long y = (long long)yoe + era * 400;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    const unsigned d = doy - (153 * mp + 2) / 5 + 1;
    const unsigned m = mp + (mp < 10 ? 3 : -9);
    y += (m <= 2);
    auto put2 = [](char *p, unsigned v) { p[0] = (char)('0' + (v / 10) % 10); p[1] = (char)('0' + v % 10); };
    out[0] = (char)('0' + (y / 1000) % 10);
    out[1] = (char)('0' + (y / 100) % 10);
    out[2] = (char)('0' + (y / 10) % 10);
    out[3] = (char)('0' + y % 10);
    put2(out + 4, m);
    put2(out + 6, d);
    out[8] = '_';
    put2(out + 9, (unsigned)hh);
    put2(out + 11, (unsigned)mm);
    put2(out + 13, (unsigned)ss);
    out[15] = '\0';
}

struct ZeroAllocWriter {
    char buf[4096];
    size_t pos = 0;
#ifdef _WIN32
    HANDLE fh = INVALID_HANDLE_VALUE;
#else
    int fd = -1;
#endif
    bool open_file(const char *path) noexcept {
        pos = 0;
#ifdef _WIN32
        fh = CreateFileA(path, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        return fh != INVALID_HANDLE_VALUE;
#else
        fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        return fd >= 0;
#endif
    }
    void flush() noexcept {
        if (pos == 0) return;
#ifdef _WIN32
        if (fh != INVALID_HANDLE_VALUE) {
            DWORD written = 0;
            WriteFile(fh, buf, static_cast<DWORD>(pos), &written, nullptr);
        }
#else
        if (fd >= 0) {
            size_t off = 0;
            while (off < pos) {
                const ssize_t w = write(fd, buf + off, pos - off);
                if (w <= 0) break;
                off += static_cast<size_t>(w);
            }
        }
#endif
        pos = 0;
    }
    void close_file() noexcept {
        flush();
#ifdef _WIN32
        if (fh != INVALID_HANDLE_VALUE) {
            FlushFileBuffers(fh);
            CloseHandle(fh);
            fh = INVALID_HANDLE_VALUE;
        }
#else
        if (fd >= 0) {
            fsync(fd);
            close(fd);
            fd = -1;
        }
#endif
    }
    void put_char(char c) noexcept {
        if (pos >= sizeof(buf)) flush();
        buf[pos++] = c;
    }
    void put_raw(const char *s, size_t n) noexcept {
        for (size_t i = 0; i < n; ++i) put_char(s[i]);
    }
    void put_str(const char *s) noexcept {
        if (!s) return;
        while (*s) put_char(*s++);
    }
    void put_json_escaped(const char *s) noexcept {
        if (!s) return;
        for (; *s; ++s) {
            const unsigned char c = static_cast<unsigned char>(*s);
            if (c == '"' || c == '\\') { put_char('\\'); put_char(static_cast<char>(c)); }
            else if (c == '\n') { put_raw("\\n", 2); }
            else if (c == '\r') { put_raw("\\r", 2); }
            else if (c == '\t') { put_raw("\\t", 2); }
            else if (c >= 0x20 && c < 0x7F) { put_char(static_cast<char>(c)); }
            else { put_char('?'); }
        }
    }
    void put_u64(uint64_t v) noexcept {
        char rev[24];
        int n = 0;
        do { rev[n++] = static_cast<char>('0' + (v % 10u)); v /= 10u; } while (v > 0 && n < 24);
        while (n > 0) put_char(rev[--n]);
    }
    void put_i64(int64_t v) noexcept {
        if (v < 0) { put_char('-'); put_u64(static_cast<uint64_t>(-(v + 1)) + 1u); }
        else put_u64(static_cast<uint64_t>(v));
    }
    void put_hex64(uint64_t v) noexcept {
        static constexpr char kHex[] = "0123456789abcdef";
        put_raw("0x", 2);
        for (int i = 15; i >= 0; --i) put_char(kHex[(v >> (i * 4)) & 0xFu]);
    }
};

void copy_cstr(char *dst, size_t cap, const char *src) noexcept {
    if (!cap) return;
    size_t i = 0;
    if (src) {
        while (src[i] && i + 1 < cap) { dst[i] = src[i]; ++i; }
    }
    dst[i] = '\0';
}

void append_cstr(char *dst, size_t cap, const char *src) noexcept {
    if (!cap || !src) return;
    size_t len = 0;
    while (len < cap && dst[len]) ++len;
    size_t i = 0;
    while (src[i] && len + 1 < cap) { dst[len++] = src[i++]; }
    if (len < cap) dst[len] = '\0';
}

bool make_dir_zero_alloc(const char *path) noexcept {
#ifdef _WIN32
    return _mkdir(path) == 0 || errno == EEXIST;
#else
    return mkdir(path, 0755) == 0 || errno == EEXIST;
#endif
}

void copy_str(char *dst, size_t cap, const std::string &src) {
    if (!cap) return;
    const size_t n = std::min(src.size(), cap - 1);
    std::memcpy(dst, src.data(), n);
    dst[n] = '\0';
}

void format_timestamp_buf(char *out, size_t cap, bool for_filename) {
    const std::time_t now = std::time(nullptr);
    std::tm tm_val{};
#ifdef _WIN32
    localtime_s(&tm_val, &now);
#else
    localtime_r(&now, &tm_val);
#endif
    if (for_filename) {
        std::snprintf(out, cap, "%04d%02d%02d_%02d%02d%02d",
                      tm_val.tm_year + 1900, tm_val.tm_mon + 1, tm_val.tm_mday,
                      tm_val.tm_hour, tm_val.tm_min, tm_val.tm_sec);
    } else {
        std::snprintf(out, cap, "%04d-%02d-%02d %02d:%02d:%02d",
                      tm_val.tm_year + 1900, tm_val.tm_mon + 1, tm_val.tm_mday,
                      tm_val.tm_hour, tm_val.tm_min, tm_val.tm_sec);
    }
}

void rotate_crash_files(const std::filesystem::path &dir, const char *ext, int max_files) {
    if (max_files <= 0) return;
    namespace fs = std::filesystem;
    std::error_code ec;
    const size_t ext_len = std::strlen(ext);
    std::vector<fs::path> files;
    for (const auto &entry : fs::directory_iterator(dir, ec)) {
        if (ec) break;
        if (!entry.is_regular_file(ec)) continue;
        const std::string name = host_path_utf8(entry.path().filename());
        if (name.rfind("crash_", 0) == 0 && name.size() > 6 + ext_len &&
            name.compare(name.size() - ext_len, ext_len, ext) == 0) {
            files.push_back(entry.path());
        }
    }
    const size_t keep = (size_t)max_files;
    if (files.size() <= keep) return;
    std::sort(files.begin(), files.end(), [](const fs::path &a, const fs::path &b) {
        return host_path_utf8(a.filename()) > host_path_utf8(b.filename());
    });
    for (size_t i = keep; i < files.size(); ++i) {
        fs::remove(files[i], ec);
    }
}

#ifdef _WIN32

using MiniDumpWriteDumpFn = BOOL(WINAPI *)(HANDLE, DWORD, HANDLE, MINIDUMP_TYPE,
                                           PMINIDUMP_EXCEPTION_INFORMATION,
                                           PMINIDUMP_USER_STREAM_INFORMATION,
                                           PMINIDUMP_CALLBACK_INFORMATION);
using SymInitializeFn = BOOL(WINAPI *)(HANDLE, PCSTR, BOOL);
using SymSetOptionsFn = DWORD(WINAPI *)(DWORD);
using SymFromAddrFn = BOOL(WINAPI *)(HANDLE, DWORD64, PDWORD64, PSYMBOL_INFO);
using SymGetLineFromAddr64Fn = BOOL(WINAPI *)(HANDLE, DWORD64, PDWORD, PIMAGEHLP_LINE64);

HMODULE g_dbghelp = nullptr;
MiniDumpWriteDumpFn g_pMiniDumpWriteDump = nullptr;
SymInitializeFn g_pSymInitialize = nullptr;
SymSetOptionsFn g_pSymSetOptions = nullptr;
SymFromAddrFn g_pSymFromAddr = nullptr;
SymGetLineFromAddr64Fn g_pSymGetLineFromAddr64 = nullptr;
LPTOP_LEVEL_EXCEPTION_FILTER g_prev_filter = nullptr;
std::terminate_handler g_prev_terminate = nullptr;

const char *exception_code_name(DWORD code) {
    switch (code) {
    case EXCEPTION_ACCESS_VIOLATION: return "EXCEPTION_ACCESS_VIOLATION";
    case EXCEPTION_ARRAY_BOUNDS_EXCEEDED: return "EXCEPTION_ARRAY_BOUNDS_EXCEEDED";
    case EXCEPTION_BREAKPOINT: return "EXCEPTION_BREAKPOINT";
    case EXCEPTION_DATATYPE_MISALIGNMENT: return "EXCEPTION_DATATYPE_MISALIGNMENT";
    case EXCEPTION_FLT_DENORMAL_OPERAND: return "EXCEPTION_FLT_DENORMAL_OPERAND";
    case EXCEPTION_FLT_DIVIDE_BY_ZERO: return "EXCEPTION_FLT_DIVIDE_BY_ZERO";
    case EXCEPTION_FLT_INVALID_OPERATION: return "EXCEPTION_FLT_INVALID_OPERATION";
    case EXCEPTION_FLT_OVERFLOW: return "EXCEPTION_FLT_OVERFLOW";
    case EXCEPTION_ILLEGAL_INSTRUCTION: return "EXCEPTION_ILLEGAL_INSTRUCTION";
    case EXCEPTION_IN_PAGE_ERROR: return "EXCEPTION_IN_PAGE_ERROR";
    case EXCEPTION_INT_DIVIDE_BY_ZERO: return "EXCEPTION_INT_DIVIDE_BY_ZERO";
    case EXCEPTION_INT_OVERFLOW: return "EXCEPTION_INT_OVERFLOW";
    case EXCEPTION_PRIV_INSTRUCTION: return "EXCEPTION_PRIV_INSTRUCTION";
    case EXCEPTION_STACK_OVERFLOW: return "EXCEPTION_STACK_OVERFLOW";
    default: return "UNKNOWN_EXCEPTION";
    }
}

#if defined(_M_X64) || defined(__x86_64__)
// The crashed code's own frames as module+offset, from the exception's registers: the frames of this handler are not in it.
void write_windows_crash_stack(FILE *out, const CONTEXT *at) {
    if (!at) return;
    std::fprintf(out, "\n--- Crash Stack ---\n");
    CONTEXT ctx = *at;
    for (int i = 0; i < 48 && ctx.Rip; ++i) {
        char name[MAX_PATH] = "<unknown>";
        HMODULE mod = nullptr;
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               reinterpret_cast<LPCSTR>(ctx.Rip), &mod) && mod && GetModuleFileNameA(mod, name, sizeof name) > 0)
            if (const char *slash = std::strrchr(name, '\\')) std::memmove(name, slash + 1, std::strlen(slash + 1) + 1);
        std::fprintf(out, "  #%02d %s+0x%llx\n", i, name, (unsigned long long)(ctx.Rip - (DWORD64)(uintptr_t)mod));
        std::fflush(out);  // a damaged stack may end the walk badly
        DWORD64 base = 0;
        if (PRUNTIME_FUNCTION fn = RtlLookupFunctionEntry(ctx.Rip, &base, nullptr)) {
            void *data = nullptr;
            DWORD64 frame = 0;
            RtlVirtualUnwind(UNW_FLAG_NHANDLER, base, ctx.Rip, fn, &ctx, &data, &frame, nullptr);
        } else {  // a leaf, or a jump to nowhere: the return address is on top of the stack
            MEMORY_BASIC_INFORMATION info{};
            if (!VirtualQuery(reinterpret_cast<void *>(ctx.Rsp), &info, sizeof info) || info.State != MEM_COMMIT || (info.Protect & (PAGE_NOACCESS | PAGE_GUARD))) break;
            ctx.Rip = *reinterpret_cast<DWORD64 *>(ctx.Rsp);
            ctx.Rsp += 8;
        }
    }
}
#endif

// The dump that may be sent: threads, stacks and modules. Stack memory keeps only what is needed to walk it (texts and
// other data are zeroed) and module paths lose their folders. The rich .dmp beside it stays on the player's computer.
bool write_small_dump(const char *path, EXCEPTION_POINTERS *ep) {
    if (!g_pMiniDumpWriteDump) return false;
    wchar_t wide[1024];
    if (MultiByteToWideChar(CP_UTF8, 0, path, -1, wide, 1024) <= 0) return false;
    HANDLE file = CreateFileW(wide, GENERIC_WRITE, FILE_SHARE_READ, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (file == INVALID_HANDLE_VALUE) return false;
    MINIDUMP_EXCEPTION_INFORMATION info{GetCurrentThreadId(), ep, FALSE};
    const auto type = MINIDUMP_TYPE(MiniDumpFilterMemory | MiniDumpFilterModulePaths | MiniDumpWithThreadInfo | MiniDumpWithUnloadedModules);
    const bool ok = g_pMiniDumpWriteDump(GetCurrentProcess(), GetCurrentProcessId(), file, type, ep ? &info : nullptr, nullptr, nullptr) != FALSE;
    CloseHandle(file);
    return ok;
}

void write_windows_backtrace(FILE *out) {
    std::fprintf(out, "\n--- Native Stack Backtrace ---\n");
    void *frames[64];
    const USHORT count = CaptureStackBackTrace(0, 64, frames, nullptr);
    const HANDLE proc = GetCurrentProcess();
    bool syms_ok = false;
    if (g_pSymInitialize) {
        if (g_pSymSetOptions) g_pSymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
        syms_ok = g_pSymInitialize(proc, nullptr, TRUE) != FALSE;
    }
    alignas(SYMBOL_INFO) char sym_buf[sizeof(SYMBOL_INFO) + 256];
    for (USHORT i = 0; i < count; ++i) {
        const DWORD64 addr = (DWORD64)(uintptr_t)frames[i];
        char mod_name[MAX_PATH] = "<unknown>";
        HMODULE mod = nullptr;
        uintptr_t mod_offset = 0;
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               reinterpret_cast<LPCSTR>(frames[i]), &mod) && mod) {
            if (GetModuleFileNameA(mod, mod_name, sizeof mod_name) > 0) {
                const char *slash = std::strrchr(mod_name, '\\');
                if (slash) std::memmove(mod_name, slash + 1, std::strlen(slash + 1) + 1);
            }
            mod_offset = (uintptr_t)frames[i] - (uintptr_t)mod;
        }
        bool printed_sym = false;
        if (syms_ok && g_pSymFromAddr) {
            auto *sym = reinterpret_cast<SYMBOL_INFO *>(sym_buf);
            std::memset(sym, 0, sizeof(SYMBOL_INFO));
            sym->SizeOfStruct = sizeof(SYMBOL_INFO);
            sym->MaxNameLen = 255;
            DWORD64 disp = 0;
            if (g_pSymFromAddr(proc, addr, &disp, sym)) {
                IMAGEHLP_LINE64 line{};
                line.SizeOfStruct = sizeof(line);
                DWORD line_disp = 0;
                if (g_pSymGetLineFromAddr64 && g_pSymGetLineFromAddr64(proc, addr, &line_disp, &line)) {
                    std::fprintf(out, "  #%02u 0x%016llx %s!%s+0x%llx (%s:%lu)\n",
                                 (unsigned)i, (unsigned long long)addr, mod_name, sym->Name,
                                 (unsigned long long)disp, line.FileName, (unsigned long)line.LineNumber);
                } else {
                    std::fprintf(out, "  #%02u 0x%016llx %s!%s+0x%llx\n",
                                 (unsigned)i, (unsigned long long)addr, mod_name, sym->Name,
                                 (unsigned long long)disp);
                }
                printed_sym = true;
            }
        }
        if (!printed_sym) {
            std::fprintf(out, "  #%02u 0x%016llx %s+0x%llx\n",
                         (unsigned)i, (unsigned long long)addr, mod_name, (unsigned long long)mod_offset);
        }
    }
}

void write_windows_registers(FILE *out, const CONTEXT *ctx) {
    if (!ctx) return;
    std::fprintf(out, "\n--- Host CPU Registers ---\n");
#if defined(_M_X64) || defined(__x86_64__)
    std::fprintf(out, "  RIP=0x%016llx  RSP=0x%016llx  RBP=0x%016llx  EFLAGS=0x%08lx\n",
                 (unsigned long long)ctx->Rip, (unsigned long long)ctx->Rsp,
                 (unsigned long long)ctx->Rbp, (unsigned long)ctx->EFlags);
    std::fprintf(out, "  RAX=0x%016llx  RBX=0x%016llx  RCX=0x%016llx  RDX=0x%016llx\n",
                 (unsigned long long)ctx->Rax, (unsigned long long)ctx->Rbx,
                 (unsigned long long)ctx->Rcx, (unsigned long long)ctx->Rdx);
    std::fprintf(out, "  RSI=0x%016llx  RDI=0x%016llx  R8 =0x%016llx  R9 =0x%016llx\n",
                 (unsigned long long)ctx->Rsi, (unsigned long long)ctx->Rdi,
                 (unsigned long long)ctx->R8, (unsigned long long)ctx->R9);
    std::fprintf(out, "  R10=0x%016llx  R11=0x%016llx  R12=0x%016llx  R13=0x%016llx\n",
                 (unsigned long long)ctx->R10, (unsigned long long)ctx->R11,
                 (unsigned long long)ctx->R12, (unsigned long long)ctx->R13);
    std::fprintf(out, "  R14=0x%016llx  R15=0x%016llx\n",
                 (unsigned long long)ctx->R14, (unsigned long long)ctx->R15);
#elif defined(_M_IX86) || defined(__i386__)
    std::fprintf(out, "  EIP=0x%08lx  ESP=0x%08lx  EBP=0x%08lx  EFLAGS=0x%08lx\n",
                 (unsigned long)ctx->Eip, (unsigned long)ctx->Esp,
                 (unsigned long)ctx->Ebp, (unsigned long)ctx->EFlags);
    std::fprintf(out, "  EAX=0x%08lx  EBX=0x%08lx  ECX=0x%08lx  EDX=0x%08lx\n",
                 (unsigned long)ctx->Eax, (unsigned long)ctx->Ebx,
                 (unsigned long)ctx->Ecx, (unsigned long)ctx->Edx);
#endif
}

void write_windows_crash(const char *reason, EXCEPTION_POINTERS *ep) {
    bool expected = false;
    if (!g_in_crash.compare_exchange_strong(expected, true)) return;

    char ts_file[32], ts_human[32];
    format_timestamp_buf(ts_file, sizeof ts_file, true);
    format_timestamp_buf(ts_human, sizeof ts_human, false);
    const DWORD pid = GetCurrentProcessId();
    const DWORD tid = GetCurrentThreadId();

    const char *raw_dir = g_crash_dir[0] ? g_crash_dir : ".";
    char dir[1024];
    std::snprintf(dir, sizeof dir, "%s", raw_dir);
    size_t dlen = std::strlen(dir);
    while (dlen > 1 && (dir[dlen - 1] == '/' || dir[dlen - 1] == '\\')) dir[--dlen] = '\0';
    std::snprintf(g_last_dump, sizeof g_last_dump, "%s\\crash_%s_%lu.dmp", dir, ts_file, (unsigned long)pid);
    std::snprintf(g_last_report, sizeof g_last_report, "%s\\crash_%s_%lu.txt", dir, ts_file, (unsigned long)pid);

    bool dump_ok = false;
    unsigned long long dump_bytes = 0;
    if (g_pMiniDumpWriteDump) {
        wchar_t wdump[1024];
        const int wlen = MultiByteToWideChar(CP_UTF8, 0, g_last_dump, -1, wdump, (int)(sizeof wdump / sizeof wdump[0]));
        HANDLE hf = wlen > 0 ? CreateFileW(wdump, GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                                           CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr)
                             : INVALID_HANDLE_VALUE;
        if (hf != INVALID_HANDLE_VALUE) {
            MINIDUMP_EXCEPTION_INFORMATION mei{};
            mei.ThreadId = tid;
            mei.ExceptionPointers = ep;
            mei.ClientPointers = FALSE;
            const MINIDUMP_TYPE rich = (MINIDUMP_TYPE)(MiniDumpWithIndirectlyReferencedMemory |
                                                       MiniDumpScanMemory | MiniDumpWithThreadInfo);
            dump_ok = g_pMiniDumpWriteDump(GetCurrentProcess(), pid, hf, rich,
                                           ep ? &mei : nullptr, nullptr, nullptr) != FALSE;
            if (!dump_ok) {
                SetFilePointer(hf, 0, nullptr, FILE_BEGIN);
                SetEndOfFile(hf);
                dump_ok = g_pMiniDumpWriteDump(GetCurrentProcess(), pid, hf, MiniDumpNormal,
                                               ep ? &mei : nullptr, nullptr, nullptr) != FALSE;
            }
            if (dump_ok) {
                LARGE_INTEGER sz{};
                if (GetFileSizeEx(hf, &sz)) dump_bytes = (unsigned long long)sz.QuadPart;
            }
            CloseHandle(hf);
        }
    }

    wchar_t wreport[1024];
    const int wrlen = MultiByteToWideChar(CP_UTF8, 0, g_last_report, -1, wreport,
                                          (int)(sizeof wreport / sizeof wreport[0]));
    if (FILE *out = (wrlen > 0 ? _wfopen(wreport, L"w") : nullptr)) {
        std::fprintf(out, "=== Test Drive: Eve of Destruction Recomp Crash Report ===\n");
        std::fprintf(out, "Version:       %s\n", g_app_version[0] ? g_app_version : "unknown");
        std::fprintf(out, "Platform:      Windows\n");
        std::fprintf(out, "Timestamp:     %s\n", ts_human);
        std::fprintf(out, "PID / TID:     %lu / %lu\n", (unsigned long)pid, (unsigned long)tid);
        std::fprintf(out, "Reason:        %s\n", reason ? reason : "unknown");
        if (ep && ep->ExceptionRecord) {
            const DWORD code = ep->ExceptionRecord->ExceptionCode;
            std::fprintf(out, "ExceptionCode: 0x%08lx (%s)\n", (unsigned long)code, exception_code_name(code));
            std::fprintf(out, "FaultAddress:  0x%016llx\n",
                         (unsigned long long)(uintptr_t)ep->ExceptionRecord->ExceptionAddress);
        }
        std::fprintf(out, "SessionLog:    %s\n", g_log_path[0] ? g_log_path : "(stderr)");
        std::fprintf(out, "Minidump:      %s (%s, %llu bytes)\n",
                     g_last_dump, dump_ok ? "written" : "failed", dump_bytes);

        write_windows_registers(out, ep ? ep->ContextRecord : nullptr);
        std::fflush(out);
#if defined(_M_X64) || defined(__x86_64__)
        write_windows_crash_stack(out, ep ? ep->ContextRecord : nullptr);
#endif
        write_windows_backtrace(out);

        if (g_ee_state_callback) {
            std::fprintf(out, "\n--- EE CPU State ---\n");
            g_ee_state_callback(out);
        }
        std::fflush(out);
        std::fclose(out);
    }

    char small[1024 + 8];
    std::snprintf(small, sizeof small, "%.*s.small.mdmp", int(std::strlen(g_last_dump) - 4), g_last_dump);
    write_small_dump(small, ep);
    const int exc_code = (ep && ep->ExceptionRecord) ? static_cast<int>(ep->ExceptionRecord->ExceptionCode) : 0;
    void *fault_addr = (ep && ep->ExceptionRecord) ? ep->ExceptionRecord->ExceptionAddress : nullptr;
    crash_flight_flush_bundle(dir, reason ? reason : "Windows crash", exc_code, fault_addr);
    std::fprintf(stderr, "[crash] %s\n[crash] report: %s\n[crash] dump:   %s (%s)\n",
                 reason ? reason : "fatal crash", g_last_report, g_last_dump, dump_ok ? "ok" : "failed");
    std::fflush(stderr);
}

LONG WINAPI eod_unhandled_exception_filter(EXCEPTION_POINTERS *ep) {
    write_windows_crash("Unhandled Windows SEH Exception", ep);
    return EXCEPTION_EXECUTE_HANDLER;
}

PVOID context_pc(const CONTEXT &ctx) {
#if defined(_M_X64) || defined(__x86_64__)
    return reinterpret_cast<PVOID>(ctx.Rip);
#elif defined(_M_IX86) || defined(__i386__)
    return reinterpret_cast<PVOID>(ctx.Eip);
#else
    (void)ctx;
    return nullptr;
#endif
}

void eod_on_terminate() {
    CONTEXT ctx{};
    RtlCaptureContext(&ctx);
    EXCEPTION_RECORD rec{};
    rec.ExceptionCode = 0xE06D7363u;  // MSVC C++ exception / terminate
    rec.ExceptionAddress = context_pc(ctx);
    EXCEPTION_POINTERS ep{&rec, &ctx};
    write_windows_crash("std::terminate called", &ep);
    _Exit(3);
}

void eod_on_signal(int sig) {
    CONTEXT ctx{};
    RtlCaptureContext(&ctx);
    EXCEPTION_RECORD rec{};
    rec.ExceptionCode = (DWORD)(0xE0000000u | (unsigned)(sig & 0xFF));
    rec.ExceptionAddress = context_pc(ctx);
    EXCEPTION_POINTERS ep{&rec, &ctx};
    char reason[64];
    std::snprintf(reason, sizeof reason, "Fatal signal %d", sig);
    write_windows_crash(reason, &ep);
    _Exit(128 + (sig & 0x7F));
}

#else  // macOS / POSIX

char g_alt_stack_mem[131072];
pthread_t g_watched{};
std::atomic<bool> g_watching{false};
std::atomic<int> g_freeze_fd{-1};

void on_freeze_signal(int) {
    const int keep = errno, fd = g_freeze_fd.exchange(-1);
    if (fd >= 0) {
#if defined(__APPLE__) || defined(__GLIBC__)
        void *frames[64];
        const int n = backtrace(frames, 64);
        if (n > 0) backtrace_symbols_fd(frames, n, fd);
#endif
        close(fd);
    }
    errno = keep;
}
std::terminate_handler g_prev_terminate = nullptr;

// Pure async-signal-safe UTC timestamp (YYYYMMDD_HHMMSS) avoiding localtime_r locks.
void format_utc_timestamp_safe(char *out, size_t cap) {
    if (cap < 16) {
        if (cap > 0) out[0] = '\0';
        return;
    }
    const long long t = (long long)std::time(nullptr);
    long long days = t / 86400;
    long long rem = t % 86400;
    if (rem < 0) { rem += 86400; --days; }
    const int hh = (int)(rem / 3600);
    const int mm = (int)((rem % 3600) / 60);
    const int ss = (int)(rem % 60);
    // Howard Hinnant's civil_from_days algorithm (no libc calls or locks).
    days += 719468;
    const long long era = (days >= 0 ? days : days - 146096) / 146097;
    const unsigned doe = (unsigned)(days - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    long long y = (long long)yoe + era * 400;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    const unsigned d = doy - (153 * mp + 2) / 5 + 1;
    const unsigned m = mp + (mp < 10 ? 3 : -9);
    y += (m <= 2);
    auto put2 = [](char *p, unsigned v) { p[0] = (char)('0' + (v / 10) % 10); p[1] = (char)('0' + v % 10); };
    out[0] = (char)('0' + (y / 1000) % 10);
    out[1] = (char)('0' + (y / 100) % 10);
    out[2] = (char)('0' + (y / 10) % 10);
    out[3] = (char)('0' + y % 10);
    put2(out + 4, m);
    put2(out + 6, d);
    out[8] = '_';
    put2(out + 9, (unsigned)hh);
    put2(out + 11, (unsigned)mm);
    put2(out + 13, (unsigned)ss);
    out[15] = '\0';
}

void write_str_fd(int fd, const char *s) {
    if (!s) return;
    size_t len = 0;
    while (s[len]) ++len;
    while (len > 0) {
        ssize_t w = write(fd, s, len);
        if (w <= 0) break;
        s += w;
        len -= (size_t)w;
    }
}

void write_u64_hex_fd(int fd, uint64_t v) {
    char buf[20];
    buf[0] = '0';
    buf[1] = 'x';
    static const char kHex[] = "0123456789abcdef";
    for (int i = 0; i < 16; ++i) {
        buf[2 + i] = kHex[(v >> ((15 - i) * 4)) & 0xF];
    }
    buf[18] = '\0';
    write_str_fd(fd, buf);
}

void write_i64_dec_fd(int fd, long long v) {
    char buf[32];
    int pos = 0;
    if (v < 0) {
        buf[pos++] = '-';
        v = -v;
    }
    char rev[24];
    int rlen = 0;
    do {
        rev[rlen++] = (char)('0' + (v % 10));
        v /= 10;
    } while (v > 0 && rlen < (int)sizeof rev);
    while (rlen > 0) buf[pos++] = rev[--rlen];
    buf[pos] = '\0';
    write_str_fd(fd, buf);
}

const char *posix_signal_name(int sig) {
    switch (sig) {
    case SIGSEGV: return "SIGSEGV";
    case SIGBUS: return "SIGBUS";
    case SIGILL: return "SIGILL";
    case SIGFPE: return "SIGFPE";
    case SIGABRT: return "SIGABRT";
#ifdef SIGTRAP
    case SIGTRAP: return "SIGTRAP";
#endif
    default: return "UNKNOWN_SIGNAL";
    }
}

void write_posix_crash_report(const char *reason, int sig, void *fault_addr) {
    bool expected = false;
    if (!g_in_crash.compare_exchange_strong(expected, true)) return;

    // Build path without heap allocation or libc timezone locks.
    const char *dir = g_crash_dir[0] ? g_crash_dir : ".";
    char ts_file[32];
    format_utc_timestamp_safe(ts_file, sizeof ts_file);
    const long long pid = (long long)getpid();
    std::snprintf(g_last_report, sizeof g_last_report, "%s/crash_%s_%lld.txt", dir, ts_file, pid);
    g_last_dump[0] = '\0';

    const int fd = open(g_last_report, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd >= 0) {
        write_str_fd(fd, "=== Test Drive: Eve of Destruction Recomp Crash Report ===\n");
        write_str_fd(fd, "Version:      ");
        write_str_fd(fd, g_app_version[0] ? g_app_version : "unknown");
        write_str_fd(fd, "\nPlatform:     ");
#ifdef __APPLE__
        write_str_fd(fd, "macOS (native CrashReporter .ips preserved)\n");
#else
        write_str_fd(fd, "POSIX\n");
#endif
        write_str_fd(fd, "PID:          ");
        write_i64_dec_fd(fd, pid);
        write_str_fd(fd, "\nReason:       ");
        write_str_fd(fd, reason ? reason : "Fatal signal");
        write_str_fd(fd, "\nSignal:       ");
        write_i64_dec_fd(fd, sig);
        write_str_fd(fd, " (");
        write_str_fd(fd, posix_signal_name(sig));
        write_str_fd(fd, ")\nFaultAddress: ");
        write_u64_hex_fd(fd, (uint64_t)(uintptr_t)fault_addr);
        write_str_fd(fd, "\nSessionLog:   ");
        write_str_fd(fd, g_log_path[0] ? g_log_path : "(stderr)");
        write_str_fd(fd, "\n\n--- Native Stack Backtrace ---\n");
#if defined(__APPLE__) || defined(__GLIBC__)
        void *frames[64];
        const int n = backtrace(frames, 64);
        if (n > 0) backtrace_symbols_fd(frames, n, fd);
#endif
        fsync(fd);
        if (g_ee_state_callback) {
            const int dup_fd = dup(fd);
            if (dup_fd >= 0) {
                if (FILE *f = fdopen(dup_fd, "a")) {
                    std::fprintf(f, "\n--- EE CPU State ---\n");
                    g_ee_state_callback(f);
                    std::fflush(f);
                    std::fclose(f);
                } else {
                    close(dup_fd);
                }
            }
        }
        fsync(fd);
        close(fd);
    }

    write_str_fd(STDERR_FILENO, "[crash] report written to: ");
    write_str_fd(STDERR_FILENO, g_last_report);
    write_str_fd(STDERR_FILENO, "\n");
    crash_flight_flush_bundle(dir, reason ? reason : "Fatal signal", sig, fault_addr);
}

void reraise_default_signal(int sig) {
    std::signal(sig, SIG_DFL);
    sigset_t set;
    sigemptyset(&set);
    sigaddset(&set, sig);
    sigprocmask(SIG_UNBLOCK, &set, nullptr);
    raise(sig);
    _Exit(128 + (sig & 0x7F));
}

void eod_posix_signal_handler(int sig, siginfo_t *info, void *) {
    write_posix_crash_report("Fatal signal", sig, info ? info->si_addr : nullptr);
    // Explicitly restore SIG_DFL and unblock sig before raise() so the OS terminates the
    // process via the fatal signal, preserving macOS CrashReporter (.ips) and WIFSIGNALED.
    reraise_default_signal(sig);
}

void eod_on_terminate() {
    write_posix_crash_report("std::terminate called", SIGABRT, nullptr);
    reraise_default_signal(SIGABRT);
}

#endif

}  // namespace

void crash_handler_init(const CrashHandlerConfig &cfg) {
    namespace fs = std::filesystem;
    copy_str(g_crash_dir, sizeof g_crash_dir, cfg.crash_dir);
    copy_str(g_log_path, sizeof g_log_path, cfg.log_path);
    copy_str(g_app_version, sizeof g_app_version, cfg.app_version);
    g_ee_state_callback = cfg.ee_state_callback;
    g_last_report[0] = '\0';
    g_last_dump[0] = '\0';
    g_in_crash.store(false, std::memory_order_relaxed);

    if (g_crash_dir[0]) {
        std::error_code ec;
        try {
            const fs::path dir = host_path(g_crash_dir);
            fs::create_directories(dir, ec);
            if (!ec && cfg.max_dumps > 0) {
                rotate_crash_files(dir, ".txt", cfg.max_dumps);
                rotate_crash_files(dir, ".dmp", cfg.max_dumps);
                rotate_crash_files(dir, ".mdmp", cfg.max_dumps);
            }
        } catch (...) {
        }
    }

#ifdef _WIN32
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    if (!g_dbghelp) {
        g_dbghelp = LoadLibraryW(L"dbghelp.dll");
        if (g_dbghelp) {
            g_pMiniDumpWriteDump = reinterpret_cast<MiniDumpWriteDumpFn>(
                GetProcAddress(g_dbghelp, "MiniDumpWriteDump"));
            g_pSymInitialize = reinterpret_cast<SymInitializeFn>(
                GetProcAddress(g_dbghelp, "SymInitialize"));
            g_pSymSetOptions = reinterpret_cast<SymSetOptionsFn>(
                GetProcAddress(g_dbghelp, "SymSetOptions"));
            g_pSymFromAddr = reinterpret_cast<SymFromAddrFn>(
                GetProcAddress(g_dbghelp, "SymFromAddr"));
            g_pSymGetLineFromAddr64 = reinterpret_cast<SymGetLineFromAddr64Fn>(
                GetProcAddress(g_dbghelp, "SymGetLineFromAddr64"));
        }
    }
    g_prev_filter = SetUnhandledExceptionFilter(eod_unhandled_exception_filter);
    g_prev_terminate = std::set_terminate(eod_on_terminate);
    // SIGABRT is raised by abort()/assert() without an SEH exception; hardware faults
    // (access violation, illegal instruction, divide-by-zero) flow to SetUnhandledExceptionFilter
    // with the exact crashing EXCEPTION_POINTERS and CPU context.
    std::signal(SIGABRT, eod_on_signal);
#else
    stack_t ss{};
    ss.ss_sp = g_alt_stack_mem;
    ss.ss_size = sizeof g_alt_stack_mem;
    ss.ss_flags = 0;
    sigaltstack(&ss, nullptr);

    struct sigaction sa{};
    sa.sa_sigaction = eod_posix_signal_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_SIGINFO | SA_RESETHAND | SA_ONSTACK;

    const int sigs[] = {
        SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT,
#ifdef SIGTRAP
        SIGTRAP,
#endif
    };
    for (int s : sigs) sigaction(s, &sa, nullptr);
    g_prev_terminate = std::set_terminate(eod_on_terminate);
#endif
    g_installed.store(true, std::memory_order_relaxed);
}

void crash_handler_shutdown() {
    if (!g_installed.exchange(false)) return;
#ifdef _WIN32
    SetUnhandledExceptionFilter(g_prev_filter);
    if (g_prev_terminate) std::set_terminate(g_prev_terminate);
    std::signal(SIGABRT, SIG_DFL);
#else
    const int sigs[] = {
        SIGSEGV, SIGBUS, SIGILL, SIGFPE, SIGABRT,
#ifdef SIGTRAP
        SIGTRAP,
#endif
    };
    for (int s : sigs) std::signal(s, SIG_DFL);
    if (g_prev_terminate) std::set_terminate(g_prev_terminate);
#endif
}

void crash_handler_watch_this_thread() {
#ifndef _WIN32
    if (g_watching.exchange(true)) return;
    g_watched = pthread_self();
    struct sigaction sa{};
    sa.sa_handler = on_freeze_signal;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGUSR2, &sa, nullptr);
#endif
}

void crash_handler_write_freeze(const char *path) {
#ifdef _WIN32
    write_small_dump(path, nullptr);
#else
    if (!g_watching.load()) return;
    const int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) return;
    write_str_fd(fd, "--- Native Stack Backtrace ---\n");
    if (const int old = g_freeze_fd.exchange(fd); old >= 0) close(old);  // the last one was never answered
    pthread_kill(g_watched, SIGUSR2);
#endif
}

std::string crash_handler_dir() { return g_crash_dir; }
std::string crash_handler_last_report_path() { return g_last_report; }
std::string crash_handler_last_dump_path() { return g_last_dump; }

void crash_flight_record(FlightEventKind kind, uint32_t code, const char *detail) {
    const uint64_t seq = g_flight_write_seq.fetch_add(1, std::memory_order_relaxed) + 1;
    FlightSlot &slot = g_flight_ring[seq & (kFlightSlots - 1)];
    // Mark slot in-progress (odd/0 sentinel not needed for single-consumer crash dump; seq=0 hides half-written slot).
    slot.seq.store(0, std::memory_order_relaxed);
    slot.ts_us = flight_now_us();
    slot.code = code;
    slot.kind = static_cast<uint8_t>(kind);
    size_t len = 0;
    if (detail) {
        while (detail[len] && len + 1 < kFlightDetailCap) {
            const char c = detail[len];
            slot.detail[len] = (c == '\n' || c == '\r') ? ' ' : c;
            ++len;
        }
    }
    slot.detail[len] = '\0';
    slot.detail_len = static_cast<uint8_t>(len);
    slot.seq.store(seq, std::memory_order_release);
}

void crash_flight_reset() {
    g_flight_write_seq.store(0, std::memory_order_relaxed);
    for (size_t i = 0; i < kFlightSlots; ++i) {
        g_flight_ring[i].seq.store(0, std::memory_order_relaxed);
        g_flight_ring[i].detail[0] = '\0';
        g_flight_ring[i].detail_len = 0;
    }
}

size_t crash_flight_count() {
    const uint64_t total = g_flight_write_seq.load(std::memory_order_acquire);
    return static_cast<size_t>(total < kFlightMaxFlush ? total : kFlightMaxFlush);
}

bool crash_flight_flush_bundle(const char *base_dir, const char *reason, int sig, void *fault_addr,
                               char *out_dir, size_t out_dir_cap) {
    const char *root = (base_dir && base_dir[0]) ? base_dir : (g_crash_dir[0] ? g_crash_dir : ".");
    char ts[32];
    format_utc_timestamp_portable(ts, sizeof(ts));

    char bundle_dir[1024];
    copy_cstr(bundle_dir, sizeof(bundle_dir), root);
    append_cstr(bundle_dir, sizeof(bundle_dir), "/crash_");
    append_cstr(bundle_dir, sizeof(bundle_dir), ts);
    if (!make_dir_zero_alloc(root)) {
        // Best-effort: parent may already exist or be nested; proceed to bundle dir creation.
    }
    if (!make_dir_zero_alloc(bundle_dir)) return false;

    if (out_dir && out_dir_cap > 0) copy_cstr(out_dir, out_dir_cap, bundle_dir);

    // 1. flight_recorder.log (last <= 500 events in chronological order, zero heap allocs)
    char path_buf[1200];
    copy_cstr(path_buf, sizeof(path_buf), bundle_dir);
    append_cstr(path_buf, sizeof(path_buf), "/flight_recorder.log");
    size_t written_events = 0;
    {
        ZeroAllocWriter w;
        if (!w.open_file(path_buf)) return false;
        const uint64_t latest = g_flight_write_seq.load(std::memory_order_acquire);
        const uint64_t count = latest < kFlightMaxFlush ? latest : kFlightMaxFlush;
        const uint64_t start = latest > count ? (latest - count + 1) : 1;
        for (uint64_t seq = start; seq <= latest; ++seq) {
            const FlightSlot &slot = g_flight_ring[seq & (kFlightSlots - 1)];
            if (slot.seq.load(std::memory_order_acquire) != seq) continue;
            w.put_char('#');
            w.put_u64(seq);
            w.put_str(" t=");
            w.put_u64(slot.ts_us);
            w.put_str(" [");
            w.put_str(flight_kind_name(slot.kind));
            w.put_str("] code=");
            w.put_u64(slot.code);
            if (slot.detail_len > 0) {
                w.put_char(' ');
                w.put_raw(slot.detail, slot.detail_len < kFlightDetailCap ? slot.detail_len : (kFlightDetailCap - 1));
            }
            w.put_char('\n');
            ++written_events;
        }
        w.close_file();
    }

    // 2. crash_summary.json (zero heap allocs)
    copy_cstr(path_buf, sizeof(path_buf), bundle_dir);
    append_cstr(path_buf, sizeof(path_buf), "/crash_summary.json");
    {
        ZeroAllocWriter w;
        if (!w.open_file(path_buf)) return false;
#ifdef _WIN32
        const long long pid = static_cast<long long>(GetCurrentProcessId());
        const char *platform_str = "windows";
        const char *sig_name = "SEH";
#else
        const long long pid = static_cast<long long>(getpid());
#ifdef __APPLE__
        const char *platform_str = "macos";
#else
        const char *platform_str = "posix";
#endif
        const char *sig_name = posix_signal_name(sig);
#endif
        w.put_str("{\n  \"version\": \"");
        w.put_json_escaped(g_app_version[0] ? g_app_version : "unknown");
        w.put_str("\",\n  \"platform\": \"");
        w.put_json_escaped(platform_str);
        w.put_str("\",\n  \"timestamp_utc\": \"");
        w.put_json_escaped(ts);
        w.put_str("\",\n  \"pid\": ");
        w.put_i64(pid);
        w.put_str(",\n  \"reason\": \"");
        w.put_json_escaped(reason ? reason : "unknown");
        w.put_str("\",\n  \"signal\": ");
        w.put_i64(sig);
        w.put_str(",\n  \"signal_name\": \"");
        w.put_json_escaped(sig_name);
        w.put_str("\",\n  \"fault_address\": \"");
        w.put_hex64(static_cast<uint64_t>(reinterpret_cast<uintptr_t>(fault_addr)));
        w.put_str("\",\n  \"flight_events\": ");
        w.put_u64(written_events);
        w.put_str(",\n  \"session_log\": \"");
        w.put_json_escaped(g_log_path[0] ? g_log_path : "");
        w.put_str("\"\n}\n");
        w.close_file();
    }

    // 3. crash_stacktrace.txt (zero heap allocs)
    copy_cstr(path_buf, sizeof(path_buf), bundle_dir);
    append_cstr(path_buf, sizeof(path_buf), "/crash_stacktrace.txt");
    {
#ifdef _WIN32
        ZeroAllocWriter w;
        if (w.open_file(path_buf)) {
            w.put_str("Reason: ");
            w.put_str(reason ? reason : "unknown");
            w.put_str("\nFaultAddress: ");
            w.put_hex64(static_cast<uint64_t>(reinterpret_cast<uintptr_t>(fault_addr)));
            w.put_char('\n');
            w.close_file();
        }
#else
        const int fd = open(path_buf, O_WRONLY | O_CREAT | O_TRUNC, 0644);
        if (fd >= 0) {
            write_str_fd(fd, "Reason: ");
            write_str_fd(fd, reason ? reason : "unknown");
            write_str_fd(fd, "\nSignal: ");
            write_i64_dec_fd(fd, sig);
            write_str_fd(fd, " (");
            write_str_fd(fd, posix_signal_name(sig));
            write_str_fd(fd, ")\nFaultAddress: ");
            write_u64_hex_fd(fd, static_cast<uint64_t>(reinterpret_cast<uintptr_t>(fault_addr)));
            write_str_fd(fd, "\n--- Native Stack Backtrace ---\n");
#if defined(__APPLE__) || defined(__GLIBC__)
            void *frames[64];
            const int n = backtrace(frames, 64);
            if (n > 0) backtrace_symbols_fd(frames, n, fd);
#endif
            fsync(fd);
            close(fd);
        }
#endif
    }
    return true;
}
