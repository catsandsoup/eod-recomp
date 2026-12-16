// frontend_online.h - MULTIPLAYER tab: online browser, connect/join errors and lobby rows.
// Menu::rows_online / activate_online / update_online live in frontend_online.cpp; this header
// carries the pieces shared with frontend.cpp. Transport is untouched (src/netplay_session.cpp).
#pragma once
#include <string>
#include <vector>

#include "frontend.h"

namespace frontend {

// frontend.cpp helpers reused by the online rows.
std::string online_turbo_label(const Config &cfg, const HostInfo &host);
void online_voice_rows(std::vector<Row> &rows, const Config &cfg);

// Typed join / session errors, mapped from the session's plain-English message. Only types the
// transport reports are distinguished; anything else is Generic ("COULD NOT CONNECT").
enum class OnlineError { None, Generic, NotFound, Full, Version, Content, Removed, HostLeft, ConnectionLost, TimedOut, EventRunning };
OnlineError classify_online_error(const std::string &message, bool can_match_content);
const char *online_error_title(OnlineError e, bool was_in_lobby);

}  // namespace frontend
