cmake_minimum_required(VERSION 3.20)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  project(eod_editor_preview LANGUAGES CXX)
endif()

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets Concurrent)

if(NOT TARGET eod_native_kit_core)
  add_subdirectory(../../native_kit native_kit)
endif()

add_library(eod_editor_preview SHARED
  asset_preview.cpp
  navigation_panel.cpp
  object_transform_editor.cpp
  package_dialog.cpp
  playtest_controls.cpp
  playtest_surface.cpp
  spline_placement_dialog.cpp
  track_mode_bar.cpp
)
target_compile_features(eod_editor_preview PRIVATE cxx_std_17)
target_link_libraries(eod_editor_preview PRIVATE Qt6::Widgets Qt6::Concurrent eod_native_kit_core)
if(WIN32)
  set_target_properties(eod_editor_preview PROPERTIES PREFIX "")
elseif(APPLE)
  set_target_properties(eod_editor_preview PROPERTIES
    BUILD_WITH_INSTALL_RPATH ON
    INSTALL_RPATH "@loader_path/PySide6/Qt/lib"
  )
endif()
