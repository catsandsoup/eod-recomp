#include "join_link.h"

#include <chrono>
#include <cstdio>
#include <mutex>

#include "netplay_online_wire.h"
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace join_link {
namespace {
using Clock = std::chrono::steady_clock;
constexpr auto kKept = std::chrono::minutes(3);
std::mutex g_lock;
std::string g_code;
Clock::time_point g_until;
}  // namespace

std::string web(const std::string &code) { return std::string(kPage) + "#" + code; }

std::string code_in(const std::string &link) {
    std::string text;
    for (const char c : link.substr(0, 64)) text.push_back(c >= 'A' && c <= 'Z' ? char(c + 32) : c);
    size_t at = 0;
    for (const char *start : {"eod://join/", "eod:join/"}) if (text.starts_with(start)) at = std::string(start).size();
    if (!at) return {};
    while (!text.empty() && text.back() == '/') text.pop_back();   // browsers may add one
    std::string code;
    if (at >= text.size() || netplay_online::normalize_code(text.substr(at), code) != netplay_online::CodeCheck::Ok) return {};
    return code;
}

bool receive(const std::string &link) {
    const std::string code = code_in(link);
    if (code.empty()) return false;
    std::fprintf(stderr, "[invite] link to lobby %s\n", code.c_str());
    const std::scoped_lock hold(g_lock);
    g_code = code;
    g_until = Clock::now() + kKept;
    return true;
}

std::string waiting() {
    const std::scoped_lock hold(g_lock);
    if (!g_code.empty() && Clock::now() > g_until) g_code.clear();
    return g_code;
}

void done() {
    const std::scoped_lock hold(g_lock);
    g_code.clear();
}

#ifdef _WIN32
bool hand_over(int argc, char **argv) {
    if (argc != 2 || code_in(argv[1]).empty()) return false;
    const HWND game = FindWindowA("EodWindow", nullptr);
    if (!game) return false;
    const std::string link = argv[1];
    COPYDATASTRUCT data{0x454F444A, DWORD(link.size()), const_cast<char *>(link.data())};
    DWORD_PTR taken = 0;
    DWORD process = 0;
    GetWindowThreadProcessId(game, &process);
    AllowSetForegroundWindow(process);
    if (!SendMessageTimeoutA(game, WM_COPYDATA, 0, reinterpret_cast<LPARAM>(&data), SMTO_ABORTIFHUNG, 5000, &taken) || !taken) return false;
    if (IsIconic(game)) ShowWindow(game, SW_RESTORE);
    SetForegroundWindow(game);
    return true;
}

void register_program() {
    wchar_t path[MAX_PATH] = {};
    const DWORD length = GetModuleFileNameW(nullptr, path, MAX_PATH);
    if (!length || length == MAX_PATH) return;
    const std::wstring command = L"\"" + std::wstring(path) + L"\" \"%1\"";
    const auto set = [](const wchar_t *key, const wchar_t *name, const std::wstring &value) {
        RegSetKeyValueW(HKEY_CURRENT_USER, key, name, REG_SZ, value.c_str(), DWORD((value.size() + 1) * sizeof(wchar_t)));
    };
    set(L"Software\\Classes\\eod", nullptr, L"URL:Eve of Destruction invite");
    set(L"Software\\Classes\\eod", L"URL Protocol", L"");
    set(L"Software\\Classes\\eod\\shell\\open\\command", nullptr, command);
}
#else
bool hand_over(int, char **) { return false; }
void register_program() {}
#endif

}  // namespace join_link
