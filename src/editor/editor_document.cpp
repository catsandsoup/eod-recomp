// Native C++20 In-Engine World Editor document, undo ring, PIE snapshot, JSON I/O, and spatial queries.
#include "editor/editor_state.h"

#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <memory>
#include <sstream>
#include <system_error>

#include "core/engine.h"
#include "platform/file_io.h"
#include "trace.h"

namespace eod::editor {

namespace fs = std::filesystem;

namespace {

std::string utf8_path(const fs::path& p) {
    const std::u8string s = p.u8string();
    return std::string(reinterpret_cast<const char*>(s.data()), s.size());
}

std::string pretty_track_name(std::string_view stem) {
    struct MapEntry {
        std::string_view stem;
        std::string_view label;
    };
    static constexpr MapEntry kNames[] = {
        {"AFTON", "Woodly (Afton)"},
        {"ANOKA", "Anoka"},
        {"BEMIDJI", "Bemidji"},
        {"BEMIDJ_1", "Bemidji"},
        {"CARVER", "Carver"},
        {"DAKOTA", "Dakota"},
        {"DENNISON", "Dennison"},
        {"DENNIS_1", "Dennison"},
        {"DULUTH", "Duluth"},
        {"EMPTYT_1", "Blank Canvas (EMPTYT_1)"},
        {"HASTINGS", "Hastings"},
        {"HASTIN_1", "Hastings"},
        {"HOMEBASE", "Homebase"},
        {"HOMEBA_1", "Homebase"},
        {"MANKATO", "Mankato"},
        {"MANKAT_1", "Mankato"},
        {"MOORHEAD", "Moorhead"},
        {"REDWOOD", "Redwood"},
        {"SPRING_1", "Springfield"},
        {"STCLOUD", "St. Cloud"},
        {"STPAUL", "St. Paul"},
        {"WINONA", "Winona"},
    };
    for (const auto& e : kNames) {
        if (stem == e.stem) return std::string(e.label);
    }
    std::string out(stem);
    bool cap = true;
    for (char& c : out) {
        if (c == '_' || c == '-') {
            c = ' ';
            cap = true;
        } else if (cap) {
            c = char(std::toupper(static_cast<unsigned char>(c)));
            cap = false;
        } else {
            c = char(std::tolower(static_cast<unsigned char>(c)));
        }
    }
    return out;
}

std::string json_escape(std::string_view s) {
    std::string out;
    out.reserve(s.size() + 8);
    for (char c : s) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default: out.push_back(c); break;
        }
    }
    return out;
}

std::string serialize_snapshot_json(const AutosaveSnapshot& snap) {
    std::ostringstream os;
    os << "{\n";
    os << "  \"schema\": 2,\n";
    os << "  \"project_name\": \"" << json_escape(snap.project_name) << "\",\n";
    os << "  \"track\": \"" << json_escape(snap.track_stem) << "\",\n";
    os << "  \"event_template\": " << snap.event_template_idx << ",\n";
    os << "  \"vehicle\": " << snap.vehicle_idx << ",\n";
    os << "  \"ai_count\": " << snap.ai_count << ",\n";
    os << "  \"sky_preset\": " << int(snap.sky) << ",\n";
    os << "  \"camera\": [" << snap.camera.pos.x << ", " << snap.camera.pos.y << ", " << snap.camera.pos.z << ", "
       << snap.camera.yaw_deg << ", " << snap.camera.pitch_deg << ", " << snap.camera.fly_speed << "],\n";
    os << "  \"object_edits\": [\n";
    for (std::size_t i = 0; i < snap.edits.size(); ++i) {
        const auto& e = snap.edits[i];
        os << "    {\"i\":" << e.index
           << ",\"p\":[" << e.pos.x << "," << e.pos.y << "," << e.pos.z << "]"
           << ",\"r\":[" << e.rot_hpr.x << "," << e.rot_hpr.y << "," << e.rot_hpr.z << "]"
           << ",\"s\":[" << e.scale.x << "," << e.scale.y << "," << e.scale.z << "]"
           << ",\"m\":" << e.vis_mask
           << ",\"f\":" << unsigned(e.flags) << "}";
        if (i + 1 < snap.edits.size()) os << ",";
        os << "\n";
    }
    os << "  ],\n";
    os << "  \"barrier_overrides\": [\n";
    for (std::size_t i = 0; i < snap.barrier_overrides.size(); ++i) {
        const auto& b = snap.barrier_overrides[i];
        os << "    {\"i\":" << b.first << ",\"h\":" << b.second << "}";
        if (i + 1 < snap.barrier_overrides.size()) os << ",";
        os << "\n";
    }
    os << "  ]\n";
    os << "}\n";
    return os.str();
}

AutosaveSnapshot build_autosave_snapshot(const EditorState& st, const core::TrackWorld* world) {
    EOD_ZONE("eod::editor::build_autosave_snapshot");
    AutosaveSnapshot snap;
    snap.track_stem = st.active_track_stem;
    snap.project_name = st.project_name;
    snap.event_template_idx = std::uint32_t(std::max(0, st.selected_event_template));
    snap.vehicle_idx = std::uint32_t(std::max(0, st.selected_vehicle));
    snap.ai_count = st.ai_opponent_count;
    snap.sky = st.sky_preset;
    snap.camera = st.camera;
    if (world && world->loaded()) {
        const std::uint32_t n = world->object_count();
        for (std::uint32_t i = 0; i < n; ++i) {
            if (world->edit_flags[i] != 0) {
                snap.edits.push_back({
                    i,
                    world->positions[i],
                    world->rot_hpr[i],
                    world->scales[i],
                    world->visibility_event_masks[i],
                    world->edit_flags[i],
                });
            }
        }
        for (std::size_t i = 0; i < st.barrier_heights.size() && i < world->barriers.size(); ++i) {
            if (std::fabs(st.barrier_heights[i] - world->barriers[i].height) > 1e-3f) {
                snap.barrier_overrides.emplace_back(std::uint32_t(i), st.barrier_heights[i]);
            }
        }
    }
    return snap;
}

bool write_atomic_file(const fs::path& target, const std::string& content, std::string& err) {
    std::error_code ec;
    fs::create_directories(target.parent_path(), ec);
    fs::path tmp = target;
    tmp += ".autosave.tmp";
    {
        std::ofstream f(tmp, std::ios::binary | std::ios::trunc);
        if (!f) {
            err = "cannot open temp file: " + utf8_path(tmp);
            return false;
        }
        f.write(content.data(), std::streamsize(content.size()));
        f.flush();
        if (!f.good()) {
            err = "write failed: " + utf8_path(tmp);
            return false;
        }
    }
    fs::rename(tmp, target, ec);
    if (ec) {
        // Fallback on Windows if destination exists
        fs::remove(target, ec);
        ec.clear();
        fs::rename(tmp, target, ec);
        if (ec) {
            err = "atomic rename failed: " + ec.message();
            return false;
        }
    }
    return true;
}

// Minimal, zero-dependency JSON field extractors for .eodworld.json
bool extract_json_string(std::string_view json, std::string_view key, std::string& out) {
    std::string needle = "\"" + std::string(key) + "\"";
    std::size_t p = json.find(needle);
    if (p == std::string_view::npos) return false;
    p = json.find(':', p + needle.size());
    if (p == std::string_view::npos) return false;
    p = json.find('"', p + 1);
    if (p == std::string_view::npos) return false;
    ++p;
    out.clear();
    while (p < json.size() && json[p] != '"') {
        if (json[p] == '\\' && p + 1 < json.size()) {
            ++p;
            out.push_back(json[p]);
        } else {
            out.push_back(json[p]);
        }
        ++p;
    }
    return true;
}

bool extract_json_int(std::string_view json, std::string_view key, int& out) {
    std::string needle = "\"" + std::string(key) + "\"";
    std::size_t p = json.find(needle);
    if (p == std::string_view::npos) return false;
    p = json.find(':', p + needle.size());
    if (p == std::string_view::npos) return false;
    ++p;
    while (p < json.size() && std::isspace(static_cast<unsigned char>(json[p]))) ++p;
    char* end = nullptr;
    long v = std::strtol(json.data() + p, &end, 10);
    if (end == json.data() + p) return false;
    out = int(v);
    return true;
}

bool parse_float_array(std::string_view src, std::size_t start_pos, float* dst, int count) {
    std::size_t p = src.find('[', start_pos);
    if (p == std::string_view::npos) return false;
    ++p;
    for (int i = 0; i < count; ++i) {
        while (p < src.size() && (std::isspace(static_cast<unsigned char>(src[p])) || src[p] == ',')) ++p;
        if (p >= src.size()) return false;
        char* end = nullptr;
        dst[i] = std::strtof(src.data() + p, &end);
        if (end == src.data() + p) return false;
        p = std::size_t(end - src.data());
    }
    return true;
}

void apply_undo_command(const UndoCommand& cmd, bool is_redo, core::TrackWorld* world,
                        std::vector<float>& barrier_heights) {
    if (!world || !world->loaded()) return;
    switch (cmd.kind) {
        case UndoKind::Transform: {
            if (cmd.target_index < world->object_count()) {
                const TransformState& tf = is_redo ? cmd.new_tf : cmd.old_tf;
                world->set_transform(cmd.target_index, tf.pos, tf.rot_hpr, tf.scale);
            }
            break;
        }
        case UndoKind::Visibility: {
            if (cmd.target_index < world->object_count()) {
                world->set_hidden(cmd.target_index, is_redo ? cmd.new_flag : cmd.old_flag);
                world->set_visibility_mask(cmd.target_index, is_redo ? cmd.new_mask : cmd.old_mask);
            }
            break;
        }
        case UndoKind::Delete: {
            if (cmd.target_index < world->object_count()) {
                world->set_deleted(cmd.target_index, is_redo ? cmd.new_flag : cmd.old_flag);
            }
            break;
        }
        case UndoKind::BarrierHeight: {
            if (cmd.target_index < barrier_heights.size()) {
                barrier_heights[cmd.target_index] = is_redo ? cmd.new_height : cmd.old_height;
            }
            break;
        }
        case UndoKind::BulkBarrierHeight: {
            if (is_redo) {
                for (float& h : barrier_heights) {
                    if (cmd.bulk_clamp_limit <= 0.f) h = 0.f;
                    else if (h > cmd.bulk_clamp_limit) h = cmd.bulk_clamp_limit;
                }
            } else {
                for (std::size_t i = 0; i < barrier_heights.size() && i < world->barriers.size(); ++i) {
                    barrier_heights[i] = world->barriers[i].height;
                }
            }
            break;
        }
        case UndoKind::None:
            break;
    }
}

}  // namespace

// ------------------------------------------------------------------ UndoStack
void UndoStack::clear() {
    base_ = 0;
    count_ = 0;
    cursor_ = 0;
}

void UndoStack::push(const UndoCommand& cmd) {
    // Discard redo tail if we branched from mid-history.
    count_ = cursor_;
    if (count_ == kCapacity) {
        base_ = (base_ + 1) % kCapacity;
        --count_;
        --cursor_;
    }
    ring_[(base_ + count_) % kCapacity] = cmd;
    ++count_;
    cursor_ = count_;
}

bool UndoStack::undo(core::TrackWorld* world, std::vector<float>& barrier_heights, std::string& out_label) {
    if (!can_undo()) return false;
    --cursor_;
    const UndoCommand& cmd = ring_[(base_ + cursor_) % kCapacity];
    apply_undo_command(cmd, false, world, barrier_heights);
    out_label = cmd.label;
    return true;
}

bool UndoStack::redo(core::TrackWorld* world, std::vector<float>& barrier_heights, std::string& out_label) {
    if (!can_redo()) return false;
    const UndoCommand& cmd = ring_[(base_ + cursor_) % kCapacity];
    ++cursor_;
    apply_undo_command(cmd, true, world, barrier_heights);
    out_label = cmd.label;
    return true;
}

const UndoCommand& UndoStack::entry(std::size_t i) const {
    return ring_[(base_ + i) % kCapacity];
}

// ------------------------------------------------------------------ Global State
EditorState& state() {
    static EditorState s;
    if (s.boot_ns == 0) {
        s.boot_ns = platform::monotonic_ns();
        s.last_autosave_ns = s.boot_ns;
    }
    return s;
}

void log_msg(std::uint8_t level, const char* fmt, ...) {
    EditorState& st = state();
    LogEntry& e = st.logs[st.log_head];
    e.level = level;
    e.time_sec = double(platform::monotonic_ns() - st.boot_ns) / 1e9;
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(e.text, sizeof e.text, fmt, ap);
    va_end(ap);
    st.log_head = (st.log_head + 1) % EditorState::kLogCapacity;
    if (st.log_count < EditorState::kLogCapacity) ++st.log_count;
}

core::TrackWorld* sync_active_world() {
    EditorState& st = state();
    const core::TrackWorld* cw = engine::active_track();
    auto* w = const_cast<core::TrackWorld*>(cw);
    const std::uint64_t gen = engine::active_generation();
    if (w && w->loaded() && gen != st.synced_track_generation) {
        st.synced_track_generation = gen;
        st.active_track_stem = std::string(w->name());
        st.selected_object = assets::kInvalid;
        st.selected_model = assets::kInvalid;
        st.selected_barrier = assets::kInvalid;
        st.multi_selection.clear();
        st.last_overlap = {};
        st.undo.clear();
        st.barrier_heights.resize(w->barriers.size());
        for (std::size_t i = 0; i < w->barriers.size(); ++i) {
            st.barrier_heights[i] = w->barriers[i].height;
        }
        st.selected_event_template = 0;
        if (!st.preserve_camera_on_load) {
            // Auto-frame camera onto the track start / markers / object centroid.
            const auto route_nodes = w->file().get<assets::RouteNode>(assets::Section::RouteNodes);
            const auto markers = w->file().get<assets::Marker>(assets::Section::Markers);
            if (route_nodes.size() >= 2) {
                const auto& n0 = route_nodes[0];
                const auto& n1 = route_nodes[1];
                float dx = n1.pos[0] - n0.pos[0];
                float dz = n1.pos[2] - n0.pos[2];
                const float len = std::sqrt(dx * dx + dz * dz);
                if (len > 1e-3f) {
                    dx /= len;
                    dz /= len;
                } else {
                    dx = 0.f;
                    dz = 1.f;
                }
                st.camera.pos = {n0.pos[0] - dx * 48.f, n0.pos[1] + 36.f, n0.pos[2] - dz * 48.f};
                st.camera.yaw_deg = std::atan2(dx, dz) * (180.f / 3.14159265f);
                st.camera.pitch_deg = -26.f;
            } else if (!markers.empty()) {
                const auto& m0 = markers[0];
                st.camera.pos = {m0.pos[0], m0.pos[1] + 36.f, m0.pos[2] - 48.f};
                st.camera.yaw_deg = 0.f;
                st.camera.pitch_deg = -26.f;
            } else if (w->object_count() > 0) {
                double sx = 0.0, sy = 0.0, sz = 0.0;
                std::size_t cnt = 0;
                const std::uint32_t step = std::max<std::uint32_t>(1u, w->object_count() / 256u);
                for (std::uint32_t i = 0; i < w->object_count(); i += step) {
                    const core::Vec3 p = w->positions[i];
                    if (std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z)) {
                        sx += p.x;
                        sy += p.y;
                        sz += p.z;
                        ++cnt;
                    }
                }
                if (cnt > 0) {
                    st.camera.pos = {float(sx / cnt), float(sy / cnt) + 48.f, float(sz / cnt) - 64.f};
                    st.camera.yaw_deg = 0.f;
                    st.camera.pitch_deg = -30.f;
                }
            }
        }
        st.preserve_camera_on_load = false;
        log_msg(0, "Loaded track '%s' (%u objects, %zu models, %zu barriers, %zu collision tris)",
                st.active_track_stem.c_str(), w->object_count(), w->models.size(),
                w->barriers.size(), w->collision_tris.size());
    }
    return w;
}

// ------------------------------------------------------------------ Catalogs & Paths
fs::path editor_projects_dir() {
    const fs::path& cooked = engine::cooked_dir();
    if (!cooked.empty()) return cooked.parent_path() / "editor" / "projects";
    const std::string app = platform::app_data_dir();
    if (!app.empty()) return fs::path(app) / "editor" / "projects";
    return fs::path("editor_projects");
}

fs::path default_autosave_path() {
    EditorState& st = state();
    if (!st.project_path.empty()) return st.project_path;
    return editor_projects_dir() / (st.project_name.empty() ? "autosave.eodworld.json"
                                                            : (st.project_name + ".eodworld.json"));
}

void scan_catalogs() {
    EOD_ZONE("eod::editor::scan_catalogs");
    EditorState& st = state();
    st.cooked_tracks.clear();
    st.recent_projects.clear();

    const fs::path tracks_dir = engine::cooked_dir() / "tracks";
    const fs::path cooked_mods_dir = engine::cooked_dir().parent_path() / "cooked_mods";
    std::error_code ec;
    auto scan_eodtrack_dir = [&](const fs::path& dir, bool is_mod_dir) {
        if (dir.empty() || !fs::is_directory(dir, ec)) return;
        for (const auto& entry : fs::directory_iterator(dir, ec)) {
            if (!entry.is_regular_file(ec)) continue;
            if (entry.path().extension() != ".eodtrack") continue;
            CookedTrackEntry te;
            te.stem = utf8_path(entry.path().stem());
            if (te.stem.rfind("OPEN_WORLD", 0) == 0) {
                te.display_name = "Redwood County Open World (.eodtrack)";
            } else if (is_mod_dir) {
                te.display_name = pretty_track_name(te.stem) + " [Mod .eodtrack]";
            } else {
                te.display_name = pretty_track_name(te.stem);
            }
            te.path = entry.path();
            te.is_blank_canvas = (te.stem == "EMPTYT_1");
            st.cooked_tracks.push_back(std::move(te));
        }
    };
    scan_eodtrack_dir(cooked_mods_dir, true);
    scan_eodtrack_dir(tracks_dir, false);
    std::sort(st.cooked_tracks.begin(), st.cooked_tracks.end(),
              [](const CookedTrackEntry& a, const CookedTrackEntry& b) {
                  const bool a_ow = a.stem.rfind("OPEN_WORLD", 0) == 0;
                  const bool b_ow = b.stem.rfind("OPEN_WORLD", 0) == 0;
                  if (a_ow != b_ow) return a_ow;
                  if (a.is_blank_canvas != b.is_blank_canvas) return !a.is_blank_canvas;
                  return a.display_name < b.display_name;
              });

    // Scan recent .eodworld.json projects & detect any .autosave.tmp recovery file.
    st.has_recovery_autosave = false;
    st.recovery_autosave_path.clear();
    const fs::path proj_dir = editor_projects_dir();
    if (fs::is_directory(proj_dir, ec)) {
        for (const auto& entry : fs::directory_iterator(proj_dir, ec)) {
            if (!entry.is_regular_file(ec)) continue;
            const std::string fname = utf8_path(entry.path().filename());
            if (fname.size() > 13 && fname.ends_with(".autosave.tmp")) {
                st.has_recovery_autosave = true;
                st.recovery_autosave_path = entry.path();
                continue;
            }
            if (fname.size() > 14 && fname.ends_with(".eodworld.json")) {
                ProjectEntry pe;
                pe.path = entry.path();
                pe.name = fname.substr(0, fname.size() - 14);
                pe.track_stem = "ANOKA";
                std::ifstream f(entry.path());
                if (f) {
                    std::string head(512, '\0');
                    f.read(head.data(), std::streamsize(head.size()));
                    head.resize(std::size_t(f.gcount()));
                    std::string tmp;
                    if (extract_json_string(head, "project_name", tmp) && !tmp.empty()) pe.name = tmp;
                    if (extract_json_string(head, "track", tmp) && !tmp.empty()) pe.track_stem = tmp;
                }
                const auto wt = fs::last_write_time(entry.path(), ec);
                pe.modified_unix = std::uint64_t(wt.time_since_epoch().count());
                st.recent_projects.push_back(std::move(pe));
            }
        }
        std::sort(st.recent_projects.begin(), st.recent_projects.end(),
                  [](const ProjectEntry& a, const ProjectEntry& b) { return a.modified_unix > b.modified_unix; });
    }
    st.catalog_scanned = true;
}

void open_eodtrack_file(const fs::path& eodtrack_path) {
    if (eodtrack_path.empty()) return;
    EditorState& st = state();
    const std::string stem = utf8_path(eodtrack_path.stem());
    st.active_track_stem = stem;
    st.project_name = stem;
    st.project_path = editor_projects_dir() / (stem + ".eodworld.json");
    st.dirty = false;
    st.mode = EditorMode::Editing;
    engine::request_track_path(stem, eodtrack_path);
    // If opening the massive Redwood County open-world .eodtrack, auto-attach its layout if available
    if (stem.rfind("OPEN_WORLD", 0) == 0 && !st.open_world.active) {
        std::string err;
        const fs::path lp = default_open_world_layout_path();
        if (load_open_world_layout(st.open_world, lp, err)) {
            st.explorer_tab = 5;
        }
    }
    log_msg(0, "Opening .eodtrack '%s' directly in World Editor...", utf8_path(eodtrack_path).c_str());
}

std::optional<fs::path> browse_eodtrack_file() {
#if defined(__APPLE__)
    const fs::path default_dir = engine::cooked_dir().parent_path() / "cooked_mods";
    std::error_code ec;
    const std::string dir_str = fs::is_directory(default_dir, ec) ? utf8_path(default_dir) : utf8_path(engine::cooked_dir());
    std::string cmd = "osascript -e 'POSIX path of (choose file with prompt \"Open Cooked EOD Track (.eodtrack)\"";
    if (!dir_str.empty()) {
        cmd += " default location POSIX file \"" + dir_str + "\"";
    }
    cmd += " of type {\"eodtrack\"})' 2>/dev/null";
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) return std::nullopt;
    char buf[2048] = {};
    std::string out;
    while (std::fgets(buf, sizeof buf, pipe)) out += buf;
    pclose(pipe);
    while (!out.empty() && (out.back() == '\n' || out.back() == '\r')) out.pop_back();
    if (out.empty()) return std::nullopt;
    return fs::path(out);
#else
    return std::nullopt;
#endif
}

void open_track_in_editor(std::string_view stem, std::string_view project_name) {
    EditorState& st = state();
    for (const auto& te : st.cooked_tracks) {
        if (te.stem == stem && !te.path.empty()) {
            open_eodtrack_file(te.path);
            if (!project_name.empty()) st.project_name = std::string(project_name);
            return;
        }
    }
    st.active_track_stem = std::string(stem);
    st.project_name = project_name.empty() ? std::string(stem) : std::string(project_name);
    st.project_path = editor_projects_dir() / (st.project_name + ".eodworld.json");
    st.dirty = false;
    st.mode = EditorMode::Editing;
    if (stem.rfind("OPEN_WORLD", 0) == 0) {
        engine::request_world_track("OPEN_WORLD");
    } else {
        engine::request_track(stem);
    }
    log_msg(0, "Opening track '%s' in World Editor...", st.active_track_stem.c_str());
}

// ------------------------------------------------------------------ Save / Load / Autosave
bool save_project_json(const fs::path& path) {
    EOD_ZONE("eod::editor::save_project_json");
    EditorState& st = state();
    core::TrackWorld* w = sync_active_world();
    const AutosaveSnapshot snap = build_autosave_snapshot(st, w);
    const std::string json = serialize_snapshot_json(snap);
    std::string err;
    if (!write_atomic_file(path, json, err)) {
        log_msg(2, "Save failed: %s", err.c_str());
        return false;
    }
    st.project_path = path;
    st.dirty = false;
    st.last_autosave_ns = platform::monotonic_ns();
    log_msg(0, "Saved '%s' (%zu object edits, %zu barrier overrides)",
            utf8_path(path).c_str(), snap.edits.size(), snap.barrier_overrides.size());
    return true;
}

bool load_project_json(const fs::path& path) {
    EOD_ZONE("eod::editor::load_project_json");
    std::ifstream f(path, std::ios::binary);
    if (!f) {
        log_msg(2, "Cannot open project: %s", utf8_path(path).c_str());
        return false;
    }
    std::ostringstream ss;
    ss << f.rdbuf();
    const std::string text = ss.str();

    EditorState& st = state();
    std::string track_stem, proj_name;
    if (!extract_json_string(text, "track", track_stem) || track_stem.empty()) {
        log_msg(2, "Invalid project file (missing track): %s", utf8_path(path).c_str());
        return false;
    }
    extract_json_string(text, "project_name", proj_name);
    st.active_track_stem = track_stem;
    st.project_name = proj_name.empty() ? utf8_path(path.stem()) : proj_name;
    st.project_path = path;

    int iv = 0;
    if (extract_json_int(text, "event_template", iv)) st.selected_event_template = std::max(0, iv);
    if (extract_json_int(text, "vehicle", iv)) st.selected_vehicle = std::max(0, iv);
    if (extract_json_int(text, "ai_count", iv)) st.ai_opponent_count = std::clamp(iv, 0, 12);
    if (extract_json_int(text, "sky_preset", iv))
        st.sky_preset = static_cast<SkyPreset>(std::clamp(iv, 0, int(SkyPreset::Count) - 1));

    if (std::size_t cam_pos = text.find("\"camera\""); cam_pos != std::string::npos) {
        float cam[6] = {};
        if (parse_float_array(text, cam_pos, cam, 6)) {
            st.camera.pos = {cam[0], cam[1], cam[2]};
            st.camera.yaw_deg = cam[3];
            st.camera.pitch_deg = cam[4];
            st.camera.fly_speed = std::clamp(cam[5], 5.f, 400.f);
            st.preserve_camera_on_load = true;
        }
    }

    // Apply edits if the target track is already active; otherwise request it.
    core::TrackWorld* w = sync_active_world();
    if (!w || !w->loaded() || w->name() != track_stem) {
        engine::request_track(track_stem);
    } else {
        std::size_t edits_pos = text.find("\"object_edits\"");
        std::size_t end_pos = text.find("\"barrier_overrides\"");
        if (edits_pos != std::string::npos) {
            std::size_t cur = edits_pos;
            while ((cur = text.find("{\"i\":", cur)) != std::string::npos &&
                   (end_pos == std::string::npos || cur < end_pos)) {
                std::size_t brace_end = text.find('}', cur);
                if (brace_end == std::string::npos) break;
                std::string_view rec(text.data() + cur, brace_end - cur + 1);
                int idx = -1, mask = -1, flags = 0;
                float p[3] = {}, r[3] = {}, s[3] = {1.f, 1.f, 1.f};
                if (extract_json_int(rec, "i", idx) && idx >= 0 && std::uint32_t(idx) < w->object_count()) {
                    if (auto kp = rec.find("\"p\""); kp != std::string_view::npos) parse_float_array(rec, kp, p, 3);
                    if (auto kr = rec.find("\"r\""); kr != std::string_view::npos) parse_float_array(rec, kr, r, 3);
                    if (auto ks = rec.find("\"s\""); ks != std::string_view::npos) parse_float_array(rec, ks, s, 3);
                    w->set_transform(std::uint32_t(idx), {p[0], p[1], p[2]}, {r[0], r[1], r[2]}, {s[0], s[1], s[2]});
                    if (extract_json_int(rec, "m", mask)) w->set_visibility_mask(std::uint32_t(idx), std::uint32_t(mask));
                    if (extract_json_int(rec, "f", flags)) {
                        w->set_deleted(std::uint32_t(idx), (flags & core::EDIT_DELETED) != 0);
                        w->set_hidden(std::uint32_t(idx), (flags & core::EDIT_HIDDEN) != 0);
                    }
                }
                cur = brace_end + 1;
            }
        }
    }

    st.mode = EditorMode::Editing;
    st.dirty = false;
    log_msg(0, "Loaded project '%s' (track %s)", st.project_name.c_str(), track_stem.c_str());
    return true;
}

void tick_autosave() {
    EditorState& st = state();
    if (st.mode != EditorMode::Editing || !st.dirty) return;
    if (st.autosave_in_flight.load(std::memory_order_acquire)) return;

    const std::uint64_t now = platform::monotonic_ns();
    constexpr std::uint64_t kAutosaveIntervalNs = 60ull * 1000000000ull;  // 60 seconds
    if (now - st.last_autosave_ns < kAutosaveIntervalNs) return;

    core::JobSystem* js = engine::jobs();
    if (!js) return;

    struct AutosaveJob {
        fs::path target;
        AutosaveSnapshot snap;
        std::atomic<bool>* in_flight;
    };
    auto job = std::make_shared<AutosaveJob>();
    job->target = default_autosave_path();
    job->snap = build_autosave_snapshot(st, sync_active_world());
    job->in_flight = &st.autosave_in_flight;

    st.last_autosave_ns = now;
    st.autosave_in_flight.store(true, std::memory_order_release);

    // Captures only shared_ptr (16 bytes <= JobSystem::kInlineBytes).
    js->submit(
        [job] {
            EOD_ZONE("eod::editor::background_autosave");
            const std::string json = serialize_snapshot_json(job->snap);
            std::string err;
            if (!write_atomic_file(job->target, json, err)) {
                core::log_error("[editor] background autosave failed: %s", err.c_str());
            } else {
                core::log_info("[editor] autosaved '%s'", utf8_path(job->target).c_str());
            }
            job->in_flight->store(false, std::memory_order_release);
        },
        nullptr, core::Priority::Background);
}

void dismiss_recovery_autosave() {
    EditorState& st = state();
    if (!st.recovery_autosave_path.empty()) {
        std::error_code ec;
        fs::remove(st.recovery_autosave_path, ec);
    }
    st.has_recovery_autosave = false;
    st.recovery_autosave_path.clear();
}

// ------------------------------------------------------------------ In-Process PIE
bool enter_pie(PieLaunchMode mode) {
    EOD_ZONE("eod::editor::enter_pie");
    EditorState& st = state();
    if (st.pie.active) return true;
    core::TrackWorld* w = sync_active_world();
    const std::uint64_t t0 = platform::monotonic_ns();
    st.pie.active = true;
    st.pie.launch_mode = mode;
    st.pie.track_generation = engine::active_generation();
    st.pie.camera = st.camera;
    st.pie.barrier_heights = st.barrier_heights;
    if (w && w->loaded()) {
        st.pie.hot = w->snapshot_hot();
    } else {
        st.pie.hot = {};
    }
    st.pie.enter_ms = double(platform::monotonic_ns() - t0) / 1e6;
    st.mode = EditorMode::PlayInEditor;

    const char* mode_label = mode == PieLaunchMode::FromCamera ? "Play From Camera"
                           : mode == PieLaunchMode::Event ? "Play Event"
                                                          : "Free Roam";
    log_msg(0, "PIE started (%s) in %.2f ms (%zu objects snapshotted, in-process)",
            mode_label, st.pie.enter_ms, st.pie.hot.positions.size());
    return true;
}

void exit_pie() {
    EOD_ZONE("eod::editor::exit_pie");
    EditorState& st = state();
    if (!st.pie.active) return;
    const std::uint64_t t0 = platform::monotonic_ns();
    core::TrackWorld* w = sync_active_world();
    bool restored = false;
    if (w && w->loaded() && st.pie.hot.valid() && st.pie.track_generation == engine::active_generation()) {
        restored = w->restore_hot(st.pie.hot);
    }
    st.camera = st.pie.camera;
    st.barrier_heights = st.pie.barrier_heights;
    st.pie.active = false;
    st.pie.hot = {};
    st.mode = EditorMode::Editing;
    const double ms = double(platform::monotonic_ns() - t0) / 1e6;
    log_msg(0, "PIE exited -> Editor restored in %.2f ms (hot SoA %s)",
            ms, restored ? "restored via memcpy" : "unchanged");
}

// ------------------------------------------------------------------ Spatial Queries
bool pick_object_at_ray(core::Vec3 origin, core::Vec3 dir, float tmax, core::RayHit& out_hit) {
    EOD_ZONE("eod::editor::pick_object_at_ray");
    core::TrackWorld* w = sync_active_world();
    if (!w || !w->loaded()) return false;
    EditorState& st = state();
    std::uint32_t event_bits = ~0u;
    if (!w->event_templates.empty() && st.selected_event_template >= 0 &&
        std::size_t(st.selected_event_template) < w->event_templates.size()) {
        event_bits = 1u << w->event_templates[st.selected_event_template].bit;
    }
    return core::pick_object(*w, origin, dir, tmax, event_bits, out_hit);
}

std::optional<float> query_ground_height(float x, float z, float from_y) {
    EOD_ZONE("eod::editor::query_ground_height");
    core::TrackWorld* w = sync_active_world();
    if (!w || !w->loaded()) return std::nullopt;
    return core::ground_height(*w, x, z, from_y);
}

void snap_selected_to_ground() {
    EditorState& st = state();
    core::TrackWorld* w = sync_active_world();
    if (!w || !w->loaded() || st.selected_object >= w->object_count()) return;
    const std::uint32_t idx = st.selected_object;
    const core::Vec3 p = w->positions[idx];
    const auto gy = core::ground_height(*w, p.x, p.z, p.y + 50.f);
    if (!gy) {
        log_msg(1, "Snap to Ground: no collision surface below object #%u", idx);
        return;
    }
    UndoCommand cmd;
    cmd.kind = UndoKind::Transform;
    cmd.target_index = idx;
    cmd.old_tf = {w->positions[idx], w->rot_hpr[idx], w->scales[idx]};
    cmd.new_tf = {{p.x, *gy, p.z}, w->rot_hpr[idx], w->scales[idx]};
    std::snprintf(cmd.label, sizeof cmd.label, "Snap #%u to Ground (Y=%.2f)", idx, *gy);
    w->set_transform(idx, cmd.new_tf.pos, cmd.new_tf.rot_hpr, cmd.new_tf.scale);
    st.undo.push(cmd);
    st.dirty = true;
    refresh_selected_overlap();
    log_msg(0, "%s", cmd.label);
}

void select_similar_objects() {
    EOD_ZONE("eod::editor::select_similar_objects");
    EditorState& st = state();
    core::TrackWorld* w = sync_active_world();
    core::FrameArena* fa = engine::frame_arena();
    if (!w || !w->loaded() || !fa || st.selected_object >= w->object_count()) return;

    core::Arena& scratch = fa->current();
    const auto mark = scratch.mark();
    auto similar = core::find_similar_objects(*w, st.selected_object, ~0u, scratch);
    st.multi_selection.assign(similar.begin(), similar.end());
    st.last_overlap.similar_count = std::uint32_t(similar.size());
    scratch.rewind(mark);
    log_msg(0, "Selected %zu similar objects matching #%u", st.multi_selection.size(), st.selected_object);
}

void refresh_selected_overlap() {
    EOD_ZONE("eod::editor::refresh_selected_overlap");
    EditorState& st = state();
    core::TrackWorld* w = sync_active_world();
    core::FrameArena* fa = engine::frame_arena();
    if (!w || !w->loaded() || !fa || st.selected_object >= w->object_count()) {
        st.last_overlap = {};
        return;
    }
    core::Arena& scratch = fa->current();
    const auto mark = scratch.mark();
    const core::StaticOverlap ov = core::static_overlap_counts(*w, st.selected_object, false, scratch);
    const auto sim = core::find_similar_objects(*w, st.selected_object, ~0u, scratch);
    st.last_overlap.obj_index = st.selected_object;
    st.last_overlap.collision_tri_count = ov.collision_tri_count;
    st.last_overlap.barrier_count = std::uint32_t(ov.barrier_records.size());
    st.last_overlap.similar_count = std::uint32_t(sim.size());
    scratch.rewind(mark);
}

// ------------------------------------------------------------------ SOBL Barriers
void clamp_sky_walls(float max_height_m) {
    EditorState& st = state();
    std::size_t clamped = 0;
    for (float& h : st.barrier_heights) {
        if (h > max_height_m) {
            h = max_height_m;
            ++clamped;
        }
    }
    if (clamped > 0) {
        UndoCommand cmd;
        cmd.kind = UndoKind::BulkBarrierHeight;
        cmd.bulk_clamp_limit = max_height_m;
        std::snprintf(cmd.label, sizeof cmd.label, "Clamp %zu Sky-Walls <= %.1fm", clamped, max_height_m);
        st.undo.push(cmd);
        st.dirty = true;
        log_msg(0, "%s", cmd.label);
    } else {
        log_msg(0, "No barriers exceeded %.1fm", max_height_m);
    }
}

void flatten_all_barriers() {
    EditorState& st = state();
    if (st.barrier_heights.empty()) return;
    for (float& h : st.barrier_heights) h = 0.f;
    UndoCommand cmd;
    cmd.kind = UndoKind::BulkBarrierHeight;
    cmd.bulk_clamp_limit = 0.f;
    std::snprintf(cmd.label, sizeof cmd.label, "Flatten All %zu Barriers", st.barrier_heights.size());
    st.undo.push(cmd);
    st.dirty = true;
    log_msg(0, "%s", cmd.label);
}

void log_tallest_barriers() {
    EditorState& st = state();
    if (st.barrier_heights.empty()) {
        log_msg(0, "No SOBL barriers in active track");
        return;
    }
    std::vector<std::pair<float, std::uint32_t>> ranked;
    ranked.reserve(st.barrier_heights.size());
    for (std::uint32_t i = 0; i < std::uint32_t(st.barrier_heights.size()); ++i) {
        ranked.emplace_back(st.barrier_heights[i], i);
    }
    const std::size_t top_n = std::min<std::size_t>(10, ranked.size());
    std::partial_sort(ranked.begin(), ranked.begin() + std::ptrdiff_t(top_n), ranked.end(),
                      [](const auto& a, const auto& b) { return a.first > b.first; });
    log_msg(0, "Top %zu tallest SOBL barriers:", top_n);
    for (std::size_t i = 0; i < top_n; ++i) {
        log_msg(0, "  #%zu: Barrier %u -> %.2f m", i + 1, ranked[i].second, ranked[i].first);
    }
}

}  // namespace eod::editor
