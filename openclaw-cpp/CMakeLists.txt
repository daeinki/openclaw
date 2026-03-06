cmake_minimum_required(VERSION 3.20)
project(openclaw VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Build options
option(BUILD_TESTS "Build tests" ON)
option(BUILD_SHARED_LIBS "Build shared libraries" OFF)

# Output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ── Dependencies (vendored headers in third_party/) ─────────────────────────
add_subdirectory(third_party)

# ── Core library ────────────────────────────────────────────────────────────
add_subdirectory(src)

# ── Entry-point executable ───────────────────────────────────────────────────
add_executable(openclaw src/entry.cpp)
target_link_libraries(openclaw PRIVATE openclaw_core)
target_include_directories(openclaw PRIVATE ${CMAKE_SOURCE_DIR}/src)

# Installation
include(GNUInstallDirs)
install(TARGETS openclaw RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

# ── Tests ───────────────────────────────────────────────────────────────────
if(BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
