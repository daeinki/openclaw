#pragma once
// openclaw-cpp/src/runtime.hpp
// Mirrors src/runtime.ts

#include <functional>
#include <string>

namespace openclaw {

// RuntimeEnv — identical contract to the TS interface:
//   log   → stdout (with terminal state handling)
//   error → stderr
//   exit  → process exit (or throw in test mode)
struct RuntimeEnv {
    std::function<void(const std::string&)> log;
    std::function<void(const std::string&)> error;
    std::function<void(int)>               exit;
};

// The default runtime — writes to stdout/stderr and calls std::exit().
// Mirrors defaultRuntime in src/runtime.ts.
const RuntimeEnv& defaultRuntime();

// Creates a runtime that throws std::runtime_error("exit N") instead of
// calling std::exit().  Used in unit tests.
// Mirrors createNonExitingRuntime().
RuntimeEnv createNonExitingRuntime();

} // namespace openclaw
