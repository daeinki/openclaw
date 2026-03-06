#pragma once
// openclaw-cpp/src/globals.hpp
// Mirrors src/globals.ts

#include <functional>
#include <string>

namespace openclaw {

// ── Verbose / Yes flags ───────────────────────────────────────────────────────

void setVerbose(bool v) noexcept;
bool isVerbose() noexcept;
bool shouldLogVerbose() noexcept;

void logVerbose(const std::string& message);
void logVerboseConsole(const std::string& message);

void setYes(bool v) noexcept;
bool isYes() noexcept;

// ── Terminal-themed formatting helpers ────────────────────────────────────────
// These apply ANSI colour codes (or plain text in no-colour mode).
// Mirrors the theme re-exports at the bottom of src/globals.ts.

std::string themeSuccess(const std::string& text);
std::string themeWarn(const std::string& text);
std::string themeInfo(const std::string& text);
std::string themeDanger(const std::string& text);
std::string themeMuted(const std::string& text);

// Convenience aliases matching the TS export names.
inline std::string success(const std::string& t) { return themeSuccess(t); }
inline std::string warn(const std::string& t)    { return themeWarn(t);    }
inline std::string info(const std::string& t)    { return themeInfo(t);    }
inline std::string danger(const std::string& t)  { return themeDanger(t);  }

} // namespace openclaw
