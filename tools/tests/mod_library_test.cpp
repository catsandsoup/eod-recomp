// mod_library_test.cpp - ModLibrary ctest: .eodmod packages, library install/recovery/legacy conversion,
// load order/conflicts/filters, LayeredVfs mount stacks and the background job worker.
#include "mods/mod_library.h"
#include "mods/mod_package.h"
#include "mods/mod_worker.h"
#include "vfs/layered_vfs.h"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <map>
#include <mutex>
#include <thread>

namespace fs = std::filesystem;
using namespace eod::mods;
using eod::vfs::Layer;

namespace {

int g_checks = 0;
void require(bool ok, const char *what) {
    ++g_checks;
    if (!ok) {
        std::cerr << "FAIL: " << what << "\n";
        std::exit(1);
    }
}

void write_file(const fs::path &p, const std::string &s) {
    fs::create_directories(p.parent_path());
    std::ofstream(p, std::ios::binary) << s;
}

std::string read_file(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in), {});
}

Manifest base_manifest(const std::string &id, Kind kind, uint32_t version = 1) {
    Manifest m;
    m.id = id;
    m.kind = kind;
    m.version = version;
    m.title = "Test " + std::string(kind_name(kind));
    m.author = "tester";
    return m;
}

// Builds src/<files...> and packs it.
fs::path make_pkg(const fs::path &tmp, const std::string &name, const Manifest &m,
                  const std::map<std::string, std::string> &files) {
    const fs::path src = tmp / ("src-" + name);
    fs::remove_all(src);
    for (const auto &[path, body] : files) write_file(src / path, body);
    const fs::path pkg = tmp / (name + ".eodmod");
    std::string err;
    require(write_package(src, m, pkg, err), ("write_package " + name + ": " + err).c_str());
    return pkg;
}

// Minimal USTAR writer for hostile packages.
void tar_member(std::string &out, const std::string &name, const std::string &body, char type = '0') {
    char h[512] = {};
    std::memcpy(h, name.data(), std::min<size_t>(name.size(), 100));
    std::snprintf(h + 100, 8, "%07o", 0644);
    std::snprintf(h + 108, 8, "%07o", 0);
    std::snprintf(h + 116, 8, "%07o", 0);
    std::snprintf(h + 124, 12, "%011llo", static_cast<unsigned long long>(body.size()));
    std::snprintf(h + 136, 12, "%011o", 0);
    h[156] = type;
    std::memcpy(h + 257, "ustar", 6);
    h[263] = '0', h[264] = '0';
    std::memset(h + 148, ' ', 8);
    unsigned sum = 0;
    for (unsigned char c : h) sum += c;
    std::snprintf(h + 148, 8, "%06o", sum);
    h[155] = ' ';
    out.append(h, 512);
    out += body;
    out.append((512 - body.size() % 512) % 512, '\0');
}

fs::path hostile_pkg(const fs::path &tmp, const std::string &name, const std::string &member, char type = '0') {
    Manifest m = base_manifest(std::string(32, 'e'), Kind::Skin);
    m.files.push_back({"a.txt", sha256_hex("hello"), 5});
    std::string tar;
    tar_member(tar, "mod.json", serialize_manifest(m));
    tar_member(tar, member, "hello", type);
    tar.append(1024, '\0');
    const fs::path p = tmp / (name + ".eodmod");
    write_file(p, tar);
    return p;
}

size_t count_entries(const fs::path &dir) {
    std::error_code ec;
    size_t n = 0;
    for (fs::directory_iterator it(dir, ec), end; !ec && it != end; it.increment(ec)) ++n;
    return n;
}

const Library::Installed *find_mod(const std::vector<Library::Installed> &l, const std::string &id) {
    for (const auto &m : l) if (m.m.id == id) return &m;
    return nullptr;
}

}  // namespace

int main() {
    const auto t0 = std::chrono::steady_clock::now();
    const fs::path tmp = fs::temp_directory_path() / ("eod-mod-library-test-" + random_hex(6));
    fs::remove_all(tmp);
    fs::create_directories(tmp);
    std::string err;

    const std::string idA(32, 'a'), idB(32, 'b'), idC(32, 'c'), idD(32, 'd');
    require(sha256_hex("abc") == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad", "sha256 known answer");

    // 1. Package round trip (+ deterministic bytes).
    {
        Manifest m = base_manifest(idA, Kind::Track);
        m.tags = {"desert"};
        m.depends = {idB};
        const std::map<std::string, std::string> files{{"DATA/TRACK/A.DAT", "track-a"},
                                                       {"DATA/TRACK/deep/nested/B.BIN", std::string(70000, 'x')},
                                                       {"preview.png", "png!"}};
        const fs::path pkg = make_pkg(tmp, "rt", m, files);
        const fs::path pkg2 = make_pkg(tmp, "rt2", m, files);
        require(sha256_file(pkg, err) == sha256_file(pkg2, err), "write_package is deterministic");
        Manifest back;
        require(read_manifest(pkg, back, err), "read_manifest");
        require(back.id == idA && back.kind == Kind::Track && back.has_preview && back.files.size() == 2 &&
                    back.tags == m.tags && back.depends == m.depends && back.files[0].path == "DATA/TRACK/A.DAT" &&
                    back.files[1].size == 70000,
                "manifest round trip");
        Manifest again;
        require(parse_manifest(serialize_manifest(back), again, err) && again.files[1].sha256 == back.files[1].sha256,
                "serialize/parse round trip");
        const fs::path out = tmp / "rt-out";
        require(extract_package(pkg, out, err), ("extract_package: " + err).c_str());
        require(read_file(out / "content/DATA/TRACK/A.DAT") == "track-a" &&
                    read_file(out / "content/DATA/TRACK/deep/nested/B.BIN") == std::string(70000, 'x') &&
                    read_file(out / "preview.png") == "png!" && fs::exists(out / "mod.json"),
                "extracted content matches");
        Manifest bad = m;
        bad.id = "XYZ";
        require(!write_package(tmp / "src-rt", bad, tmp / "bad.eodmod", err), "bad id rejected");
    }

    // 2. Tampered content byte: extraction fails, nothing installed.
    {
        const fs::path root = tmp / "lib2";
        Library lib(root);
        require(lib.open(err), "open lib2");
        const fs::path pkg = make_pkg(tmp, "tamper", base_manifest(idA, Kind::Skin), {{"x.txt", "PAYLOAD-UNIQUE-1234"}});
        std::string bytes = read_file(pkg);
        const auto at = bytes.find("PAYLOAD-UNIQUE");
        require(at != std::string::npos, "payload located");
        bytes[at] = 'Q';
        write_file(pkg, bytes);
        require(!extract_package(pkg, tmp / "tamper-out", err) && !fs::exists(tmp / "tamper-out"), "tampered extract fails");
        require(!lib.install(pkg, err), "tampered install fails");
        require(last_failure() == Failure::Permanent, "tamper is a permanent failure");
        require(lib.list().empty() && count_entries(root / "library") == 0 && count_entries(root / ".mod_staging") == 0,
                "nothing installed after tamper");
    }

    // 3. Idempotent install, upgrade side by side, lock + gc.
    const fs::path root3 = tmp / "lib3";
    {
        Library lib(root3);
        require(lib.open(err), "open lib3");
        const fs::path v1 = make_pkg(tmp, "v1", base_manifest(idA, Kind::Skin, 1), {{"x.txt", "one"}});
        std::string id;
        require(lib.install(v1, err, &id) && id == idA, "install v1");
        const auto ok_time = fs::last_write_time(root3 / "library" / idA / "1.ok");
        require(lib.install(v1, err), "install v1 again");
        require(fs::last_write_time(root3 / "library" / idA / "1.ok") == ok_time, "second install did no work");
        require(lib.list().size() == 1 && count_entries(root3 / "library" / idA) == 2, "one version installed");
        const fs::path v2 = make_pkg(tmp, "v2", base_manifest(idA, Kind::Skin, 2), {{"x.txt", "two"}});
        require(lib.install(v2, err), "install v2");
        require(lib.list()[0].m.version == 2 && !fs::exists(root3 / "library" / idA / "1"), "v2 active, v1 collected");
        require(!lib.install(v1, err), "downgrade refused");
        lib.lock(idA);
        const fs::path v3 = make_pkg(tmp, "v3", base_manifest(idA, Kind::Skin, 3), {{"x.txt", "three"}});
        require(lib.install(v3, err), "install v3 while locked");
        require(lib.list()[0].m.version == 3 && fs::exists(root3 / "library" / idA / "2"), "locked old version kept");
        require(!lib.uninstall(idA, err), "uninstall refused while locked");
        lib.unlock(idA);
        lib.gc();
        require(!fs::exists(root3 / "library" / idA / "2") && !fs::exists(root3 / "library" / idA / "2.ok"), "gc after unlock");
        require(read_file(lib.list()[0].dir / "content/x.txt") == "three", "active content is v3");
    }

    // 4. Crash recovery.
    {
        write_file(root3 / ".staging/junk/half.bin", "partial");
        fs::create_directories(root3 / "library" / idA / "9" / "content");
        fs::create_directories(root3 / "library" / idB / "1");
        Library lib(root3);
        require(lib.open(err), "reopen lib3");
        require(count_entries(root3 / ".mod_staging") == 0, "staging wiped");
        require(!fs::exists(root3 / "library" / idA / "9") && !fs::exists(root3 / "library" / idB), "unfinished versions removed");
        require(lib.list().size() == 1 && lib.list()[0].m.version == 3, "complete install survives recovery");
    }

    // 5. Legacy migration.
    {
        const fs::path root = tmp / "lib5";
        write_file(root / "OldMod/mod.json", R"({"name":"Old Mod","version":"1.2","author":"someone","kind":"livery"})");
        write_file(root / "OldMod/DATA/CAR/X.TEX", "legacy-tex");
        write_file(root / "music/mod.json", R"({"name":"not a mod"})");
        write_file(root / "NoManifest/readme.txt", "x");
        Library lib(root);
        require(lib.open(err) && err.empty(), ("open lib5: " + err).c_str());
        const auto l = lib.list();
        require(l.size() == 1 && l[0].m.title == "Old Mod" && l[0].m.kind == Kind::Skin && l[0].enabled &&
                    l[0].m.id == sha256_hex("legacy:OldMod").substr(0, 32),
                "legacy folder converted");
        require(read_file(l[0].dir / "content/DATA/CAR/X.TEX") == "legacy-tex", "legacy content installed");
        require(fs::exists(root / ".legacy_backup/OldMod/mod.json") && !fs::exists(root / "OldMod"), "legacy backup made");
        require(fs::exists(root / "music/mod.json") && fs::exists(root / "NoManifest"), "skipped folders untouched");
        require(lib.migrate_legacy(err) && lib.list().size() == 1, "migration rerun is a no-op");
        Library again(root);
        require(again.open(err) && again.list().size() == 1, "reopen after migration");
    }

    // 6 + 7. Order, enable, conflicts, filters.
    {
        const fs::path root = tmp / "lib6";
        Library lib(root);
        require(lib.open(err), "open lib6");
        require(lib.install(make_pkg(tmp, "trk", base_manifest(idA, Kind::Track), {{"DATA/X.DAT", "track"}}), err), "install track");
        require(lib.install(make_pkg(tmp, "skn", base_manifest(idB, Kind::Skin), {{"data/x.dat", "skin"}}), err), "install skin");
        require(lib.install(make_pkg(tmp, "mus", base_manifest(idC, Kind::Music), {{"song.ogg", "la"}}), err), "install music");
        auto l = lib.list();
        require(l.size() == 3 && l[0].m.id == idA && l[1].m.id == idB, "install order");
        require(find_mod(l, idA)->conflicts_with == std::vector<std::string>{idB} &&
                    find_mod(l, idB)->conflicts_with == std::vector<std::string>{idA} &&
                    find_mod(l, idC)->conflicts_with.empty(),
                "case-insensitive conflicts");
        lib.set_enabled(idB, false);
        l = lib.list();
        require(find_mod(l, idA)->conflicts_with.empty() && !find_mod(l, idB)->enabled, "disabled mod has no conflicts");
        lib.set_enabled(idB, true);
        lib.move(idB, 0);
        require(lib.list()[0].m.id == idB, "move to front");
        auto stack = lib.local_mount_stack();
        require(stack.size() == 3 && stack[0] == find_mod(lib.list(), idB)->dir / "content", "stack in load order");
        require(lib.music_packs().size() == 1 && lib.music_packs()[0].second.filename() == "content", "music packs");
        lib.set_allow_gameplay(false);
        stack = lib.local_mount_stack();
        require(stack.size() == 2 && stack[0] == find_mod(lib.list(), idB)->dir / "content", "gameplay kinds filtered");
        lib.set_use_local(false);
        require(lib.local_mount_stack().empty() && lib.music_packs().empty(), "use_local off -> nothing");
        Library reopened(root);
        require(reopened.open(err) && reopened.list()[0].m.id == idB && !reopened.use_local() &&
                    !reopened.allow_gameplay(),
                "library.json persisted");
        reopened.set_use_local(true);
        reopened.set_allow_gameplay(true);
        require(reopened.uninstall(idC, err) && reopened.list().size() == 2 && !fs::exists(root / "library" / idC), "uninstall");

        // 8b. apply_local_mounts / online suspension on the global VFS (highest priority = last in order).
        auto &vfs = eod::vfs::global_vfs();
        apply_local_mounts(reopened, "");
        std::string host;
        require(vfs.resolve_overlay_only("DATA/X.DAT", host) && read_file(host) == "track", "later mod wins at mount");
        set_online_session_active(true);
        require(!vfs.is_mounted(Layer::ActiveProfile), "online suspends local mods");
        set_online_session_active(false);
        require(vfs.resolve_overlay_only("data/x.dat", host) && read_file(host) == "track", "local mods restored");
        reopened.set_use_local(false);
        apply_local_mounts(reopened, "");
        require(!vfs.is_mounted(Layer::ActiveProfile), "empty stack unmounts");
    }

    // 8. LayeredVfs mount_stack priority + fall-through.
    {
        write_file(tmp / "hi/DATA/A.TXT", "hi-a");
        write_file(tmp / "lo/DATA/a.txt", "lo-a");
        write_file(tmp / "lo/DATA/B.TXT", "lo-b");
        eod::vfs::LayeredVfs vfs;
        require(vfs.mount_stack(Layer::ActiveProfile, {(tmp / "hi").string(), (tmp / "lo").string()}, "t"), "mount_stack");
        std::string host;
        require(vfs.resolve("DATA/A.TXT", host) && read_file(host) == "hi-a", "first root wins");
        require(vfs.resolve("data/b.txt", host) && read_file(host) == "lo-b", "falls through to second root");
        require(!vfs.resolve("DATA/C.TXT", host) && !vfs.resolve("../lo/DATA/B.TXT", host), "missing / traversal");
        require(!vfs.mount_stack(Layer::ActiveProfile, {(tmp / "hi").string(), (tmp / "nope").string()}) &&
                    vfs.resolve("data/b.txt", host),
                "bad stack leaves previous mount intact");
        require(!vfs.mount_stack(Layer::ActiveProfile, {}), "empty stack refused");
        require(vfs.layer_root(Layer::ActiveProfile) == (tmp / "hi").lexically_normal().string(), "layer_root = top root");
    }

    // 9. Worker.
    {
        const fs::path root = tmp / "lib9";
        Library lib(root);
        require(lib.open(err), "open lib9");
        const fs::path pa = make_pkg(tmp, "wa", base_manifest(idA, Kind::Skin), {{"a", "a"}});
        const fs::path pb = make_pkg(tmp, "wb", base_manifest(idB, Kind::Skin), {{"b", "b"}});
        const fs::path pc = make_pkg(tmp, "wc", base_manifest(idC, Kind::Skin), {{"c", "c"}});
        const fs::path pd = make_pkg(tmp, "wd", base_manifest(idD, Kind::Skin), {{"d", "d"}});

        std::mutex gm;
        std::condition_variable gcv;
        bool gate_open = false;
        std::atomic<Worker::Clock::rep> fake{0};
        std::vector<std::chrono::milliseconds> sleeps;
        std::map<std::string, int> calls;
        Worker::Hooks hooks;
        hooks.now = [&] { return Worker::Clock::time_point(Worker::Clock::duration(fake.load())); };
        hooks.sleep = [&](std::chrono::milliseconds d) {
            std::lock_guard lk(gm);
            sleeps.push_back(d);
            fake += std::chrono::duration_cast<Worker::Clock::duration>(d).count();
        };
        hooks.before_op = [&](const JobStatus &st, std::string &e) {
            std::unique_lock lk(gm);
            gcv.wait(lk, [&] { return gate_open; });
            const int n = ++calls[st.key];
            if (st.key.find("wb.eodmod") != std::string::npos && n <= 2) {
                e = "file is busy";
                return Failure::Transient;
            }
            return Failure::None;
        };
        auto wait_idle = [](Worker &w) {
            for (int i = 0; i < 2000 && !w.idle(); ++i) std::this_thread::sleep_for(std::chrono::milliseconds(1));
            return w.idle();
        };
        auto state_of = [](Worker &w, const std::string &needle) {
            for (const auto &s : w.snapshot()) if (s.key.find(needle) != std::string::npos) return s;
            return JobStatus{};
        };
        {
            Worker w(lib, hooks);
            require(w.install_file(pa), "enqueue a");
            require(!w.install_file(pa), "duplicate enqueue is a no-op");
            require(w.install_file(pb), "enqueue b (flaky)");
            require(w.install_file(tmp / "missing.eodmod"), "enqueue missing");
            {
                std::lock_guard lk(gm);
                gate_open = true;
            }
            gcv.notify_all();
            require(wait_idle(w), "worker drains");
            const auto a = state_of(w, "wa.eodmod"), b = state_of(w, "wb.eodmod"), m = state_of(w, "missing");
            require(a.state == JobStatus::Done && a.attempt == 1, "a done once");
            require(b.state == JobStatus::Done && b.attempt == 3, "transient failure retried then succeeds");
            require(m.state == JobStatus::Failed && m.attempt == 1 && !m.error.empty(), "permanent failure not retried");
            std::unique_lock lk(gm);
            require(sleeps.size() == 2 && sleeps[0] >= std::chrono::milliseconds(1000) &&
                        sleeps[0] <= std::chrono::milliseconds(1250) && sleeps[1] >= std::chrono::milliseconds(2000) &&
                        sleeps[1] <= std::chrono::milliseconds(2500),
                    "backoff 1s, 2s + <=25% jitter");
            require(calls[a.key] == 1, "duplicate ran once");
            lk.unlock();
            require(w.retry(m.key) && wait_idle(w) && state_of(w, "missing").state == JobStatus::Failed, "retry re-runs");
        }
        require(find_mod(lib.list(), idA) && find_mod(lib.list(), idB), "worker installed a and b");
        {
            Worker w(lib, hooks);
            w.shutdown();  // no thread: jobs stay queued on disk, as after a quit mid-download
            require(w.install_file(pc) && w.install_file(pd), "enqueue c, d");
            w.cancel("install:no-such-file");  // unknown key: harmless
        }
        require(read_file(root / "queue.json").find("wc.eodmod") != std::string::npos, "queue.json persisted");
        {
            Worker w(lib, hooks);
            require(wait_idle(w), "resumed queue drains");
            require(state_of(w, "wc.eodmod").state == JobStatus::Done && state_of(w, "wd.eodmod").state == JobStatus::Done,
                    "queue resumed after restart");
        }
        require(find_mod(lib.list(), idC) && find_mod(lib.list(), idD), "resumed installs present");
        require(read_file(root / "queue.json").find("eodmod") == std::string::npos, "queue.json empty when done");
    }

    // 10. Hostile packages.
    {
        const fs::path root = tmp / "lib10";
        Library lib(root);
        require(lib.open(err), "open lib10");
        require(!extract_package(hostile_pkg(tmp, "trav", "content/../a.txt"), tmp / "h1", err), "traversal member rejected");
        require(!extract_package(hostile_pkg(tmp, "abs", "/content/a.txt"), tmp / "h2", err), "absolute member rejected");
        require(!extract_package(hostile_pkg(tmp, "link", "content/a.txt", '2'), tmp / "h3", err), "symlink member rejected");
        require(!extract_package(hostile_pkg(tmp, "extra", "content/b.txt"), tmp / "h4", err), "unlisted member rejected");
        require(extract_package(hostile_pkg(tmp, "good", "content/a.txt"), tmp / "h5", err), "control package extracts");
        require(!lib.install(tmp / "trav.eodmod", err) && lib.list().empty() && !fs::exists(tmp / "a.txt") &&
                    !fs::exists(root / "a.txt"),
                "traversal install leaves nothing");
        Manifest m = base_manifest(idA, Kind::Skin);
        m.files.push_back({"../evil", sha256_hex("x"), 1});
        require(!validate_manifest(m, err), "manifest traversal path rejected");
        m.files = {{"a.txt", sha256_hex("x"), 1}, {"A.TXT", sha256_hex("x"), 1}};
        require(!validate_manifest(m, err), "case-insensitive duplicate rejected");
    }

    fs::remove_all(tmp);
    const auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - t0).count();
    std::cout << "mod_library_test passed (" << g_checks << " checks, " << ms << " ms)\n";
    return 0;
}
