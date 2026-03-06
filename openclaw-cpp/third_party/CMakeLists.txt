# third_party — vendored header-only dependencies

# Create interface targets so that dependent targets can simply
# target_link_libraries(... PRIVATE third_party::json)  etc.

# ── nlohmann/json ─────────────────────────────────────────────────────────
# Download if not already present
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/nlohmann/json.hpp")
  message(STATUS "Downloading nlohmann/json single-header...")
  file(DOWNLOAD
    "https://github.com/nlohmann/json/releases/download/v3.11.3/json.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/nlohmann/json.hpp"
    SHOW_PROGRESS
    STATUS _dl_status
  )
  list(GET _dl_status 0 _dl_err)
  if(NOT _dl_err EQUAL 0)
    message(WARNING "Could not download nlohmann/json — using stub fallback")
    file(WRITE "${CMAKE_CURRENT_SOURCE_DIR}/nlohmann/json.hpp"
      "// stub — run cmake with network access to download nlohmann/json\n"
      "#pragma once\n"
      "namespace nlohmann { using json = void*; }\n"
    )
  endif()
endif()

add_library(nlohmann_json INTERFACE)
target_include_directories(nlohmann_json INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
add_library(third_party::json ALIAS nlohmann_json)

# ── CLI11 ─────────────────────────────────────────────────────────────────
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/CLI11/CLI11.hpp")
  message(STATUS "Downloading CLI11 single-header...")
  file(DOWNLOAD
    "https://github.com/CLIUtils/CLI11/releases/download/v2.4.2/CLI11.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/CLI11/CLI11.hpp"
    SHOW_PROGRESS
    STATUS _dl_status2
  )
  list(GET _dl_status2 0 _dl_err2)
  if(NOT _dl_err2 EQUAL 0)
    message(WARNING "Could not download CLI11 — using stub fallback")
    file(WRITE "${CMAKE_CURRENT_SOURCE_DIR}/CLI11/CLI11.hpp"
      "// stub — run cmake with network access to download CLI11\n"
      "#pragma once\n"
    )
  endif()
endif()

add_library(cli11 INTERFACE)
target_include_directories(cli11 INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/CLI11)
add_library(third_party::cli11 ALIAS cli11)

# ── cpp-httplib ────────────────────────────────────────────────────────────
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/httplib.h")
  message(STATUS "Downloading cpp-httplib single-header...")
  file(DOWNLOAD
    "https://github.com/yhirose/cpp-httplib/releases/download/v0.18.1/httplib.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/httplib.h"
    SHOW_PROGRESS
    STATUS _dl_status3
  )
  list(GET _dl_status3 0 _dl_err3)
  if(NOT _dl_err3 EQUAL 0)
    message(WARNING "Could not download cpp-httplib — stub created")
    file(WRITE "${CMAKE_CURRENT_SOURCE_DIR}/httplib.h"
      "// stub — run cmake with network access to download cpp-httplib\n"
      "#pragma once\n"
    )
  endif()
endif()

add_library(httplib INTERFACE)
target_include_directories(httplib INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
add_library(third_party::httplib ALIAS httplib)
