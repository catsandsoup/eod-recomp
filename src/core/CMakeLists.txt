# eod_core: arenas, SoA TrackWorld, work-stealing pool, XZ grid/BVH, cooked-asset reader.
# All OS calls live in src/platform/ (one implementation file per OS family).
find_package(Threads REQUIRED)

set(EOD_CORE_SOURCES
  memory.cpp
  jobs.cpp
  track_world.cpp
  spatial.cpp)
if(WIN32)
  list(APPEND EOD_CORE_SOURCES ${CMAKE_SOURCE_DIR}/src/platform/file_io_win32.cpp)
else()
  list(APPEND EOD_CORE_SOURCES ${CMAKE_SOURCE_DIR}/src/platform/file_io_posix.cpp)
endif()

add_library(eod_core STATIC ${EOD_CORE_SOURCES})
target_include_directories(eod_core PUBLIC ${CMAKE_SOURCE_DIR}/src)
target_compile_features(eod_core PUBLIC cxx_std_20)
target_link_libraries(eod_core PUBLIC Threads::Threads)
if(WIN32)
  target_compile_definitions(eod_core PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
endif()
# Deterministic float math (transform/AABB results identical across compilers and CPUs).
if(MSVC)
  target_compile_options(eod_core PRIVATE /fp:precise)
else()
  target_compile_options(eod_core PRIVATE -ffp-contract=off -Wall -Wextra)
endif()
