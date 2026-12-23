cmake_minimum_required(VERSION 3.20)
project(eod_native_kit LANGUAGES CXX)

get_filename_component(EOD_REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)

# Retail-format readers live in src/cooker (eod_cooker); the kit links them, never copies them.
if(NOT TARGET eod_cooker)
  add_subdirectory(${EOD_REPO_ROOT}/src/cooker ${CMAKE_CURRENT_BINARY_DIR}/eod_cooker)
endif()
# The cook fans out on the eod_core job system.
if(NOT TARGET eod_core)
  add_subdirectory(${EOD_REPO_ROOT}/src/core ${CMAKE_CURRENT_BINARY_DIR}/eod_core)
endif()

set(NK_CORE_SOURCES
  asset_library.cpp
  eodmap_compiler.cpp
  ${EOD_REPO_ROOT}/src/custom_map_collision.cpp
)

add_library(eod_native_kit_core STATIC ${NK_CORE_SOURCES})
target_compile_features(eod_native_kit_core PUBLIC cxx_std_20)
target_include_directories(eod_native_kit_core PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${EOD_REPO_ROOT}/src
  ${EOD_REPO_ROOT}/runtime
  ${EOD_REPO_ROOT}/runtime/include
)
set_target_properties(eod_native_kit_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_link_libraries(eod_native_kit_core PUBLIC eod_cooker)
if(WIN32)
  target_link_libraries(eod_native_kit_core PUBLIC bcrypt)
elseif(NOT APPLE)
  find_package(OpenSSL REQUIRED COMPONENTS Crypto)
  target_link_libraries(eod_native_kit_core PUBLIC OpenSSL::Crypto)
endif()

add_library(eod_native_kit SHARED native_kit_api.cpp asset_search.cpp navigation_checks.cpp spline_placement.cpp gizmo_geometry.cpp map_geometry.cpp scatter_brush.cpp)
target_link_libraries(eod_native_kit PRIVATE eod_native_kit_core)
set_target_properties(eod_native_kit PROPERTIES
  POSITION_INDEPENDENT_CODE ON
  RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tools/native_kit"
)
if(WIN32)
  set_target_properties(eod_native_kit PROPERTIES PREFIX "")
endif()

add_executable(eod_kit_cli eod_kit_cli.cpp mcp_server.cpp ${EOD_REPO_ROOT}/runtime/mods/mod_package.cpp)
target_link_libraries(eod_kit_cli PRIVATE eod_native_kit_core eod_core)
if(WIN32)
  target_link_libraries(eod_kit_cli PRIVATE ws2_32)
endif()

if(BUILD_TESTING)
  add_executable(native_kit_test
    native_kit_test.cpp
    ${EOD_REPO_ROOT}/runtime/vfs/custom_map.cpp
    ${EOD_REPO_ROOT}/runtime/vfs/layered_vfs.cpp
  )
  target_link_libraries(native_kit_test PRIVATE eod_native_kit eod_native_kit_core)
  add_test(NAME NativeKit COMMAND native_kit_test)
endif()
