#pragma once
// openclaw-cpp/src/logger.hpp
// Mirrors src/logger.ts

#include <string>
#include "runtime.hpp"

namespace openclaw {

// ── Log functions ─────────────────────────────────────────────────────────────
// Each function writes to both the file logger and stdout/stderr using the
// runtime's formatter (coloured output mirrors themeSuccess/themeInfo/etc.).

void logInfo(const std::string& message, const RuntimeEnv* runtime = nullptr);
void logWarn(const std::string& message, const RuntimeEnv* runtime = nullptr);
void logError(const std::string& message, const RuntimeEnv* runtime = nullptr);
void logDebug(const std::string& message, const RuntimeEnv* runtime = nullptr);

} // namespace openclaw
