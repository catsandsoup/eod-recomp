// crash_report_upload.h - crash reports to the project's own server. The crashed process never sends: it leaves its
// crash files (runtime/core/crash_handler.cpp) and a session note; the next start turns both into one report without
// personal data, keeps it in <crash folder>/outbox and sends it in the background.
// Server side and its limits: tools/crash_server/schema.sql. Reader: crash_reports tool in src/agent_mcp.cpp.
#pragma once
#include <string>
#include <vector>

namespace crash_reports {

// Once, after crash_handler_init. Starts one low-duty thread: previous sessions, this session's note, freeze watch, sending.
void start(const std::string &crash_dir, const std::string &log_path, const std::string &config_path,
           const std::string &version, const std::string &executable);
void closing();            // a wanted exit begins: a crash from here on is reported as one while closing
void closed(bool clean);   // it is over; clean: this session leaves no report. Safe in a signal handler.

// Home folder, computer and account name, addresses, codes, tokens, e-mail, names and chat lines out of a text.
std::string without_personal_data(const std::string &text, const std::vector<std::string> &names);

// The build's own id from the file (Mach-O UUID, PE or ELF build id), lowercase hex; "" when it has none.
std::string build_id(const std::string &executable);

// The owner's side (args and result are JSON text). Throws std::runtime_error with a plain message.
std::string reader(const std::string &args);
std::string play_reader(const std::string &args);  // play statistics (play_stats.h), with the same key

}  // namespace crash_reports
