// openclaw-cpp/src/logging.cpp
// Mirrors src/logging.ts

#include "logging.hpp"

#include <cstdio>

namespace openclaw {

// In the TypeScript version, enableConsoleCapture() installs hooks that
// intercept console.log/error and forward messages to the structured logger.
// The C++ equivalent is a no-op placeholder because the structured logger
// (spdlog / file sink) is configured separately in logging/logger.cpp.
// A full implementation would use freopen()/dup2() or custom streambuf.

void enableConsoleCapture() {
    // No-op stub: structured logging is configured via the logging subsystem.
}

void disableConsoleCapture() {
    // No-op stub.
}

} // namespace openclaw
