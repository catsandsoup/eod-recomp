#pragma once
#include "gallery_store.h"
#include <httplib.h>
namespace paint_gallery_service {
void configure_routes(httplib::Server& server, Store& store, const std::filesystem::path& root);
}
