#include "gallery_http.h"
#include "../../runtime/core/host_file.h"
#include <cstdlib>
#include <iostream>
#include <charconv>
namespace fs=std::filesystem;
using namespace paint_gallery_service;
int main(int argc,char** argv){
    if(argc!=3){std::cerr<<"Usage: eod_gallery_service <storage-directory> <loopback-port>\n";return 2;}
    int port=0;std::string port_text=argv[2];auto parsed=std::from_chars(port_text.data(),port_text.data()+port_text.size(),port);
    if(parsed.ec!=std::errc()||parsed.ptr!=port_text.data()+port_text.size()||port<1024||port>65535){std::cerr<<"Invalid port\n";return 2;}
    const fs::path root=host_path(argv[1]);const char* admin=std::getenv("EOD_GALLERY_ADMIN_TOKEN");Store store(root,admin?admin:"");
    if(!store.ready()){std::cerr<<"Gallery storage is unavailable\n";return 1;}
    httplib::Server server;
    configure_routes(server,store,root);
    // TLS is terminated by the hosting reverse proxy; never expose plaintext
    // creator credentials or uploads on a public interface.
    std::cout<<"Gallery listening on 127.0.0.1:"<<port<<std::endl;
    if(!server.listen("127.0.0.1",port)){std::cerr<<"Could not open gallery listener\n";return 1;}return 0;
}
