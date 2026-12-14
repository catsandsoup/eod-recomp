// First launch uses the same verified, transactional disc importer as macOS.
#include "../core/host_file.h"
#include "windows_disc.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include "windows_settings.h"
#include <commdlg.h>
#include <shlobj.h>
#include <shellapi.h>
#include <filesystem>
#include <cstdio>
#include <cstdlib>
#include <vector>

namespace fs = std::filesystem;

void windows_utf8_arguments(int &argc, char **&argv) {
    int wide_argc = 0;
    wchar_t **wide_argv = CommandLineToArgvW(GetCommandLineW(), &wide_argc);
    if (!wide_argv) return;
    static std::vector<std::string> strings;
    static std::vector<char *> pointers;
    strings.clear(); pointers.clear();
    strings.reserve(wide_argc);
    for (int i = 0; i < wide_argc; ++i) strings.push_back(host_path_utf8(fs::path(wide_argv[i])));
    LocalFree(wide_argv);
    for (auto &s : strings) pointers.push_back(s.data());
    pointers.push_back(nullptr);
    argc = wide_argc; argv = pointers.data();
}

bool windows_prepare_disc(std::string &root, const std::string &exe_dir, bool headless, const DiscId &id) {
    const auto support = windows_support_folder();
    if (support.empty()) return false;
    const auto install = support / L"disc";
    std::error_code ec;
    const auto recovery = disc_recover_install(host_path_utf8(install));
    if (!recovery.ok()) std::fprintf(stderr, "%s\n", recovery.message.c_str());

    // Explicit sources (including a folder holding a single ISO) must be tried,
    // rather than silently ignored in favor of an older installed copy.
    const bool explicit_source = !root.empty();
    if (!explicit_source) {
        for (const auto &dir : {host_path_utf8(install), exe_dir, std::string(".")}) {
            if (disc_check_folder(dir, id).ok()) {
                root = host_path_utf8(fs::absolute(host_path(dir), ec).lexically_normal());
                return !ec;
            }
        }
    }
    std::string image = explicit_source ? root : "";
    for (;;) {
        if (image.empty()) {
            if (headless) { std::fprintf(stderr, "Choose a game ISO or pass --data <image>.\n"); return false; }
            wchar_t path[32768] = {};
            OPENFILENAMEW chooser{};
            chooser.lStructSize = sizeof chooser;
            chooser.lpstrTitle = L"Choose your disc image, or SLUS_209.10 in your extracted game folder";
            chooser.lpstrFilter = L"Disc image or extracted game (SLUS_209.10)\0*.iso;*.cue;*.bin;SLUS_209.10\0All files\0*.*\0";
            chooser.lpstrFile = path; chooser.nMaxFile = 32768;
            chooser.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR | OFN_EXPLORER;
            if (!GetOpenFileNameW(&chooser)) {
                if (CommDlgExtendedError()) MessageBoxW(nullptr, L"The disc picker could not open. Try launching the game again.", L"Eve of Destruction", MB_OK | MB_ICONERROR);
                return false;
            }
            image = host_path_utf8(fs::path(path));
        }
        auto source = host_path(image);
        if (_wcsicmp(source.filename().c_str(), L"SLUS_209.10") == 0 && fs::is_regular_file(source, ec))
            source = source.parent_path();
        if (disc_check_folder(host_path_utf8(source), id).ok()) {
            root = host_path_utf8(fs::absolute(source, ec).lexically_normal());
            return !ec;
        }
        HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        IProgressDialog *progress = nullptr;
        if (!headless && SUCCEEDED(CoCreateInstance(CLSID_ProgressDialog,nullptr,CLSCTX_INPROC_SERVER,IID_IProgressDialog, reinterpret_cast<void **>(&progress)))) {
            progress->SetTitle(L"Installing Eve of Destruction");
            progress->SetLine(1,L"Copying game files from your disc image…",FALSE,nullptr);
            progress->StartProgressDialog(nullptr,nullptr,PROGDLG_AUTOTIME,nullptr);
        }
        const auto result = disc_import(host_path_utf8(source), host_path_utf8(install), id, [&](uint64_t done,uint64_t total,const std::string &) {
            if (!progress) return true;
            progress->SetProgress64(done,total);
            return !progress->HasUserCancelled();
        });
        if (progress) { progress->StopProgressDialog(); progress->Release(); }
        if (SUCCEEDED(init)) CoUninitialize();
        if (result.ok()) { root = host_path_utf8(install); return true; }
        std::fprintf(stderr,"Disc install: %s\n",result.message.c_str());
        if (headless || result.status == DiscStatus::Cancelled) return false;
        auto msg = host_path(result.message + "\n\nChoose another disc image or extracted game?").wstring();
        if (MessageBoxW(nullptr,msg.c_str(),L"Eve of Destruction",MB_RETRYCANCEL|MB_ICONWARNING) != IDRETRY) return false;
        image.clear();
    }
}
