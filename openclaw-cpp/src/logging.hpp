#pragma once
// openclaw-cpp/src/logging.hpp
// Mirrors src/logging.ts

#include <functional>
#include <string>

namespace openclaw {

// Enable capturing of stdout/stderr into structured log entries while
// preserving the original stream output.
// Mirrors enableConsoleCapture() from src/logging.ts.
void enableConsoleCapture();

// Disable capturing (restores original streams).
void disableConsoleCapture();

} // namespace openclaw
