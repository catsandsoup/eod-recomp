# eod_editor: Native C++20 In-Engine World Editor (Dear ImGui overlay on eod_core).
# Spec: docs/CPP20_ARCHITECTURE_SPEC.md "Editor parity checklist" & Wreckfest 2 UI/UX spec.
# Zero Python, zero subprocesses, zero legacy console references.

add_library(eod_editor STATIC
  editor_document.cpp
  editor_mcp_bridge.cpp
  editor_open_world.cpp
  editor_ui.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/../../tools/native_kit/open_world.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/../../tools/native_kit/eodmap_compiler.cpp)

target_include_directories(eod_editor PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/..)

target_include_directories(eod_editor PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/../../third_party/imgui
  ${CMAKE_CURRENT_SOURCE_DIR}/../../runtime/core
  ${CMAKE_CURRENT_SOURCE_DIR}/../../runtime
  ${CMAKE_CURRENT_SOURCE_DIR}/../../runtime/include
  ${CMAKE_CURRENT_SOURCE_DIR}/../../tools/native_kit)

target_compile_features(eod_editor PUBLIC cxx_std_20)
target_link_libraries(eod_editor PUBLIC eod_core eod_cooker)

if(EOD_TRACY AND DEFINED eod_tracy_SOURCE_DIR)
  target_include_directories(eod_editor PRIVATE ${eod_tracy_SOURCE_DIR}/public)
  target_compile_definitions(eod_editor PRIVATE TRACY_ENABLE EOD_TRACY)
endif()

if(WIN32)
  target_compile_definitions(eod_editor PRIVATE WIN32_LEAN_AND_MEAN NOMINMAX)
endif()

if(MSVC)
  target_compile_options(eod_editor PRIVATE /fp:precise /W4)
else()
  target_compile_options(eod_editor PRIVATE -ffp-contract=off -Wall -Wextra)
endif()
