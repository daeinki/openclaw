// openclaw-cpp/src/globals.cpp
// Mirrors src/globals.ts

#include "globals.hpp"

#include <cstdio>
#include <string>

namespace openclaw {

namespace {
bool g_verbose = false;
bool g_yes     = false;

// Detect NO_COLOR / FORCE_COLOR environment-variable conventions.
bool isColorEnabled() noexcept {
    const char* noColor    = std::getenv("NO_COLOR");
    const char* forceColor = std::getenv("FORCE_COLOR");
    if (noColor && *noColor) return false;
    if (forceColor && (*forceColor == '1' || *forceColor == '2' || *forceColor == '3')) return true;
#if defined(_WIN32)
    return false;  // default off on Windows unless forced
#else
    const char* term = std::getenv("TERM");
    if (term && std::string(term) == "dumb") return false;
    return true;
#endif
}
} // anonymous namespace

void setVerbose(bool v) noexcept { g_verbose = v; }
bool isVerbose() noexcept        { return g_verbose; }

bool shouldLogVerbose() noexcept {
    // Mirrors: globalVerbose || isFileLogLevelEnabled("debug")
    // File log level check is handled by the logging subsystem.
    return g_verbose;
}

void logVerbose(const std::string& message) {
    if (!shouldLogVerbose()) return;
    if (g_verbose) {
        // Print with muted styling.
        std::fprintf(stdout, "%s\n", themeMuted(message).c_str());
    }
}

void logVerboseConsole(const std::string& message) {
    if (!g_verbose) return;
    std::fprintf(stdout, "%s\n", themeMuted(message).c_str());
}

void setYes(bool v) noexcept { g_yes = v; }
bool isYes() noexcept        { return g_yes; }

// ── ANSI colour helpers ───────────────────────────────────────────────────────

std::string themeSuccess(const std::string& text) {
    if (!isColorEnabled()) return text;
    return "\033[32m" + text + "\033[0m";   // green
}

std::string themeWarn(const std::string& text) {
    if (!isColorEnabled()) return text;
    return "\033[33m" + text + "\033[0m";   // yellow
}

std::string themeInfo(const std::string& text) {
    if (!isColorEnabled()) return text;
    return "\033[36m" + text + "\033[0m";   // cyan
}

std::string themeDanger(const std::string& text) {
    if (!isColorEnabled()) return text;
    return "\033[31m" + text + "\033[0m";   // red
}

std::string themeMuted(const std::string& text) {
    if (!isColorEnabled()) return text;
    return "\033[90m" + text + "\033[0m";   // dark grey
}

} // namespace openclaw
