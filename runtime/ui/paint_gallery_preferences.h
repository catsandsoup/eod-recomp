#pragma once

#include "../core/host_file.h"
#include "../mods/mod_package.h"
#include <filesystem>
#include <fstream>
#include <set>
#include <string>

namespace paint_gallery_preferences {

using Hidden = std::set<std::string>;

inline bool is_revision(const std::string& value) {
    return value.size() == 64 && value.find_first_not_of("0123456789abcdef") == std::string::npos;
}

inline Hidden load_set(const std::string& root,const char* file) {
    Hidden result;
    std::string bytes, error;
    if (!eod::mods::read_small_file(host_path(root) / "livery_share" / file, bytes, 1024*1024, error))
        return result;
    for (size_t start=0;start<bytes.size();) {
        auto end=bytes.find('\n',start);
        auto entry=bytes.substr(start,end==std::string::npos?end:end-start);
        if(is_revision(entry))result.insert(std::move(entry));
        if(end==std::string::npos)break;
        start=end+1;
    }
    return result;
}

inline bool set_entry(const std::string& root, Hidden& hidden, const std::string& revision, bool hide,
                      std::string& error,const char* file) {
    if (!is_revision(revision)) { error="Invalid revision"; return false; }
    Hidden next=hidden;
    if (hide) next.insert(revision); else next.erase(revision);
    const auto dir=host_path(root)/"livery_share";
    std::error_code ec;
    std::filesystem::create_directories(dir,ec);
    if(ec){error="Cannot save local Gallery preferences";return false;}
    std::string bytes;
    for(const auto& entry:next){bytes+=entry;bytes+='\n';}
    if(!eod::mods::write_file_atomic(dir/file,bytes,error))return false;
    hidden=std::move(next);
    return true;
}

inline Hidden load(const std::string& root){return load_set(root,"hidden.txt");}
inline Hidden load_favorites(const std::string& root){return load_set(root,"favorites.txt");}
inline bool set_hidden(const std::string& root,Hidden& hidden,const std::string& revision,bool hide,std::string& error){
    return set_entry(root,hidden,revision,hide,error,"hidden.txt");
}
inline bool set_favorite(const std::string& root,Hidden& favorites,const std::string& revision,bool favorite,std::string& error){
    return set_entry(root,favorites,revision,favorite,error,"favorites.txt");
}

} // namespace paint_gallery_preferences
