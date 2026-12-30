// live_models.h - every model the Creation Kit can put on a track, by asset key.
#pragma once
#include "live_edit.h"

namespace eod::live_edit {

// Reads the game's own converted files the first time a key is asked for. Null when there is none.
std::shared_ptr<const Model> model_for(const std::string &key);

std::uint64_t next_model_serial();

// model.load {"asset_key","path"}: a model the game does not have, from a file the Creation Kit wrote.
void load_model_request(const nlohmann::json &req);
// Answers model.load, and model.have {"keys":[...]} with the keys that still need a file.
nlohmann::json model_reply(const nlohmann::json &req);

} // namespace eod::live_edit
