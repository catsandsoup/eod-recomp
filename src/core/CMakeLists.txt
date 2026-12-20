# eod_core: engine services, arenas, SoA TrackWorld, work-stealing pool, XZ grid/BVH, cooked-asset reader.
# All OS calls live in src/platform/ (one implementation file per OS family).
find_package(Threads REQUIRED)

set(EOD_CORE_SOURCES
  arena.cpp
  engine.cpp
  jobs.cpp
  track_world.cpp
  spatial.cpp)
if(WIN32)
  list(APPEND EOD_CORE_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/../platform/file_io_win32.cpp)
else()
  list(APPEND EOD_CORE_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/../platform/file_io_posix.cpp)
endif()

add_library(eod_core STATIC ${EOD_CORE_SOURCES})
target_include_directories(eod_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/..)
target_include_directories(eod_core PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../runtime/core)
target_compile_features(eod_core PUBLIC cxx_std_20)
# engine.cpp runs the first-launch cook (eod_cooker is the only retail-format parser).
target_link_libraries(eod_core PUBLIC Threads::Threads eod_cooker)
if(EOD_TRACY AND DEFINED eod_tracy_SOURCE_DIR)
  target_include_directories(eod_core PRIVATE ${eod_tracy_SOURCE_DIR}/public)
  target_compile_definitions(eod_core PRIVATE TRACY_ENABLE EOD_TRACY)
  if(TARGET eod_tracy_client)
    target_link_libraries(eod_core PUBLIC eod_tracy_client)
  endif()
endif()
if(WIN32)
  target_compile_definitions(eod_core PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
endif()
# Deterministic float math (transform/AABB results identical across compilers and CPUs).
if(MSVC)
  target_compile_options(eod_core PRIVATE /fp:precise)
else()
  target_compile_options(eod_core PRIVATE -ffp-contract=off -Wall -Wextra)
endif()
