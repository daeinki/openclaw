#pragma once
// openclaw-cpp/src/cli/argv.hpp
// Mirrors src/cli/argv.ts

#include <optional>
#include <string>
#include <vector>

namespace openclaw::cli {

// ── Flag tests ────────────────────────────────────────────────────────────────

bool hasHelpOrVersion(const std::vector<std::string>& argv);
bool hasFlag(const std::vector<std::string>& argv, const std::string& name);
bool hasRootVersionAlias(const std::vector<std::string>& argv);

bool isRootVersionInvocation(const std::vector<std::string>& argv);
bool isRootHelpInvocation(const std::vector<std::string>& argv);

// ── Value extraction ──────────────────────────────────────────────────────────

// Returns:
//   has_value() == true  →  flag was found and the next token is a value
//   has_value() == false →  flag was found but has no following value token
//   nullopt              →  flag was not found
std::optional<std::optional<std::string>> getFlagValue(const std::vector<std::string>& argv,
                                                       const std::string& name);

bool getVerboseFlag(const std::vector<std::string>& argv, bool includeDebug = false);

std::optional<std::optional<int>> getPositiveIntFlagValue(const std::vector<std::string>& argv,
                                                          const std::string& name);

// ── Command path extraction ───────────────────────────────────────────────────

std::vector<std::string> getCommandPath(const std::vector<std::string>& argv,
                                        int depth = 2);

std::vector<std::string> getCommandPathWithRootOptions(const std::vector<std::string>& argv,
                                                       int depth = 2);

std::optional<std::string> getPrimaryCommand(const std::vector<std::string>& argv);

// ── State migration helpers ───────────────────────────────────────────────────

bool shouldMigrateState(const std::vector<std::string>& argv);
bool shouldMigrateStateFromPath(const std::vector<std::string>& path);

// ── argv builder ──────────────────────────────────────────────────────────────

struct BuildParseArgvParams {
    std::string programName;
    std::vector<std::string> rawArgs;
    std::vector<std::string> fallbackArgv;
};

std::vector<std::string> buildParseArgv(const BuildParseArgvParams& params);

// ── Windows argv normalization ────────────────────────────────────────────────
// Mirrors normalizeWindowsArgv() from src/cli/windows-argv.ts.
std::vector<std::string> normalizeWindowsArgv(std::vector<std::string> argv);

} // namespace openclaw::cli
