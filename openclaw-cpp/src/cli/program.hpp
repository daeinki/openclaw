#pragma once
// openclaw-cpp/src/cli/program.hpp
// Mirrors src/cli/program.ts + src/cli/program/build-program.ts

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace openclaw::cli {

// Forward declaration of the command handler type.
using CommandHandler = std::function<int(const std::vector<std::string>&)>;

// ── Command ───────────────────────────────────────────────────────────────────
// Lightweight command descriptor (mirrors Commander.Command).
struct Command {
    std::string name;
    std::string description;
    std::vector<std::string> aliases;
    bool allowUnknownOptions = false;

    // Registered sub-commands.
    std::vector<std::shared_ptr<Command>> subcommands;

    // Action handler: receives the remaining positional arguments after options.
    CommandHandler action;

    // Option definitions for help text.
    struct Option {
        std::string flags;        // e.g. "-m, --message <text>"
        std::string description;
        std::optional<std::string> defaultValue;
    };
    std::vector<Option> options;

    // Add a subcommand.
    std::shared_ptr<Command> addCommand(const std::string& cmdName,
                                        const std::string& cmdDescription);

    // Add an option.
    void addOption(const std::string& flags, const std::string& desc,
                   std::optional<std::string> defaultValue = {});

    // Print help for this command.
    void printHelp() const;
};

// ── Program ───────────────────────────────────────────────────────────────────
// The root CLI program, built once at startup.
struct Program {
    std::string name;
    std::string version;
    std::string description;
    std::vector<std::shared_ptr<Command>> commands;

    // Register a top-level command.
    std::shared_ptr<Command> addCommand(const std::string& cmdName,
                                        const std::string& cmdDescription);

    // Parse argv and execute the matched command.
    // Returns the exit code.
    int parseAndRun(const std::vector<std::string>& argv);

    // Print top-level help.
    void printHelp() const;
};

// ── buildProgram ──────────────────────────────────────────────────────────────
// Constructs and returns the fully-configured CLI program.
// Mirrors buildProgram() in src/cli/program/build-program.ts.
std::shared_ptr<Program> buildProgram();

// ── runCli ────────────────────────────────────────────────────────────────────
// Entry point called from entry.cpp after flag normalization.
// Mirrors runCli() in src/cli/run-main.ts.
int runCli(const std::vector<std::string>& argv);

} // namespace openclaw::cli
