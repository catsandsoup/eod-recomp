# eod_cooker: the only place retail formats are parsed; writes cooked/ (src/assets/cooked_format.h).
add_library(eod_cooker STATIC
  archive.cpp
  geometry.cpp
  textures.cpp
  formats.cpp
  cook.cpp
  nascar_track.cpp
  nascar_car.cpp
  retail_writer.cpp
  surface_check.cpp
)
target_include_directories(eod_cooker PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_compile_features(eod_cooker PUBLIC cxx_std_20)
set_target_properties(eod_cooker PROPERTIES POSITION_INDEPENDENT_CODE ON)
find_package(Threads REQUIRED)
target_link_libraries(eod_cooker PUBLIC Threads::Threads)
if(WIN32)
  target_link_libraries(eod_cooker PUBLIC bcrypt)
elseif(NOT APPLE)
  find_package(OpenSSL REQUIRED COMPONENTS Crypto)
  target_link_libraries(eod_cooker PUBLIC OpenSSL::Crypto)
endif()
