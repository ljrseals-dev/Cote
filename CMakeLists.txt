cmake_minimum_required(VERSION 3.16)
project(Cote VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(COTE_ENGINE_INCLUDE_DIR "" CACHE PATH "Pinned game-engine-files/include directory")
if(NOT EXISTS "${COTE_ENGINE_INCLUDE_DIR}/graphics/renderer3d.hpp")
  message(FATAL_ERROR "Set COTE_ENGINE_INCLUDE_DIR to game-engine-files/include; no dependency is downloaded automatically.")
endif()
find_package(SDL2 REQUIRED CONFIG)
add_executable(cote src/main.cpp)
target_include_directories(cote PRIVATE "${COTE_ENGINE_INCLUDE_DIR}")
target_link_libraries(cote PRIVATE SDL2::SDL2)
execute_process(
 COMMAND git rev-parse --short=12 HEAD
 WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
 OUTPUT_VARIABLE COTE_BUILD_REVISION
 OUTPUT_STRIP_TRAILING_WHITESPACE
 ERROR_QUIET
)
if(NOT COTE_BUILD_REVISION)
 set(COTE_BUILD_REVISION "unknown")
endif()
target_compile_definitions(cote PRIVATE
 COTE_VERSION=\"${PROJECT_VERSION}\"
 COTE_BUILD_REVISION=\"${COTE_BUILD_REVISION}\"
)
if(MSVC)
 target_compile_options(cote PRIVATE /W4 /permissive-)
else()
 target_compile_options(cote PRIVATE -Wall -Wextra -Wpedantic)
endif()
enable_testing()
add_test(NAME cote_version COMMAND cote --version)
add_test(NAME cote_application_startup COMMAND cote --smoke-test)
add_test(NAME cote_gameplay_acceptance COMMAND cote --self-test)
add_test(NAME cote_screenshot_capture COMMAND cote --screenshot "${CMAKE_CURRENT_BINARY_DIR}/cote-mission-1-1.png")
add_test(NAME cote_screenshot_gallery COMMAND cote --screenshot-gallery "${CMAKE_CURRENT_BINARY_DIR}/screenshots")
add_test(NAME cote_end_to_end_playthrough COMMAND cote --acceptance-playthrough)
