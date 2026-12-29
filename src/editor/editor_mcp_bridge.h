// Bounded main-thread MCP command bridge for the Native C++20 World Editor.
// All editor.* live-link commands marshal onto the UI/main thread with explicit timeout,
// validate-before-mutate semantics, dry-run preview, and grouped Undo transactions.
#pragma once

#include <string>

namespace eod::editor {

// Called from live_link.cpp (EE/worker thread): marshals a JSON request string onto the
// editor's main-thread queue, waits up to timeout_ms, and returns a JSON response string.
std::string submit_editor_mcp_json(const std::string& request_json, int timeout_ms = 5000);

// Called every frame on the UI/main thread (e.g. from draw_overlay / tick_autosave)
// to execute queued MCP editor commands safely with zero data races.
void drain_editor_mcp_commands();

}  // namespace eod::editor
