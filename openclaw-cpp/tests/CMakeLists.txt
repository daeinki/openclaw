# openclaw-cpp/tests/CMakeLists.txt
# Unit tests — mirrors the *.test.ts pattern in the TypeScript codebase.

include(FetchContent)

# ── Catch2 test framework ─────────────────────────────────────────────────────
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.5.4
  GIT_SHALLOW    ON
)
FetchContent_MakeAvailable(Catch2)

# ── Test executables ──────────────────────────────────────────────────────────

function(add_openclaw_test name sources)
  add_executable(${name} ${sources})
  target_link_libraries(${name} PRIVATE openclaw_core Catch2::Catch2WithMain)
  target_include_directories(${name} PRIVATE ${CMAKE_SOURCE_DIR}/src)
  add_test(NAME ${name} COMMAND ${name})
endfunction()

# version.test.cpp  ← mirrors src/version.test.ts
add_openclaw_test(test_version version.test.cpp)

# argv.test.cpp  ← mirrors src/cli/argv.test.ts
add_openclaw_test(test_argv argv.test.cpp)

# utils.test.cpp  ← mirrors src/utils.test.ts
add_openclaw_test(test_utils utils.test.cpp)

# infra_env.test.cpp  ← mirrors src/infra/env.test.ts (if any)
add_openclaw_test(test_infra_env infra_env.test.cpp)

# infra_errors.test.cpp  ← mirrors src/infra/errors.test.ts
add_openclaw_test(test_infra_errors infra_errors.test.cpp)

# infra_ports.test.cpp  ← mirrors src/infra/ports.test.ts
add_openclaw_test(test_infra_ports infra_ports.test.cpp)
