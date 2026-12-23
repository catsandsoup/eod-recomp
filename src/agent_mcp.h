// agent_mcp.h - the game's own MCP server, so an agent can play and inspect a real running game.
#pragma once
#include <string>

namespace agent_mcp {
// True for "--mcp" (JSON-RPC over stdin/stdout) and "--agent TOOL [JSON]" (one call, then exit).
bool requested(int argc, char **argv);
// Serves the request and returns the process exit code. config_path: the player's eod.ini.
int run(int argc, char **argv, const std::string &config_path);
}  // namespace agent_mcp
