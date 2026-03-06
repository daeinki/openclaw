// openclaw-cpp/src/cli/program.cpp
// Mirrors src/cli/program.ts + src/cli/program/build-program.ts
//         + src/cli/program/command-registry.ts

#include "program.hpp"
#include "argv.hpp"
#include "../version.hpp"
#include "../globals.hpp"
#include "../logger.hpp"

#include <algorithm>
#include <cstdio>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace openclaw::cli {

// ── Command ───────────────────────────────────────────────────────────────────

std::shared_ptr<Command> Command::addCommand(const std::string& cmdName,
                                              const std::string& cmdDescription) {
    auto cmd = std::make_shared<Command>();
    cmd->name        = cmdName;
    cmd->description = cmdDescription;
    subcommands.push_back(cmd);
    return cmd;
}

void Command::addOption(const std::string& flags, const std::string& desc,
                        std::optional<std::string> defaultValue) {
    options.push_back({flags, desc, std::move(defaultValue)});
}

void Command::printHelp() const {
    std::cout << "Usage: openclaw " << name << " [options]\n\n"
              << description << "\n\n";
    if (!options.empty()) {
        std::cout << "Options:\n";
        for (const auto& opt : options) {
            std::cout << "  " << opt.flags;
            if (opt.defaultValue.has_value()) {
                std::cout << " (default: " << *opt.defaultValue << ")";
            }
            std::cout << "\n    " << opt.description << "\n";
        }
        std::cout << "\n";
    }
    if (!subcommands.empty()) {
        std::cout << "Commands:\n";
        for (const auto& sub : subcommands) {
            std::cout << "  " << sub->name << "  " << sub->description << "\n";
        }
        std::cout << "\n";
    }
}

// ── Program ───────────────────────────────────────────────────────────────────

std::shared_ptr<Command> Program::addCommand(const std::string& cmdName,
                                              const std::string& cmdDescription) {
    auto cmd = std::make_shared<Command>();
    cmd->name        = cmdName;
    cmd->description = cmdDescription;
    commands.push_back(cmd);
    return cmd;
}

void Program::printHelp() const {
    std::cout << "Usage: openclaw [command] [options]\n\n"
              << description << "\n\n"
              << "Version: " << version << "\n\n"
              << "Commands:\n";
    for (const auto& cmd : commands) {
        std::cout << "  " << cmd->name;
        // Pad to 20 characters.
        const int pad = std::max(0, 20 - static_cast<int>(cmd->name.size()));
        std::cout << std::string(static_cast<size_t>(pad), ' ')
                  << cmd->description << "\n";
    }
    std::cout << "\nOptions:\n"
              << "  -h, --help     Display help\n"
              << "  -V, --version  Output version number\n"
              << "  -v             Alias for --version\n"
              << "  --verbose      Enable verbose output\n"
              << "  --no-color     Disable colour output\n"
              << "\nRun `openclaw <command> --help` for command-specific help.\n";
}

int Program::parseAndRun(const std::vector<std::string>& argv) {
    // Determine primary command (argv[0] = executable, argv[1] may be "openclaw").
    const auto primary = getPrimaryCommand(argv);

    if (!primary.has_value()) {
        printHelp();
        return 0;
    }

    for (const auto& cmd : commands) {
        if (cmd->name == *primary ||
            std::find(cmd->aliases.begin(), cmd->aliases.end(), *primary) != cmd->aliases.end()) {
            if (cmd->action) {
                // Find the position of the command name in argv and pass everything after it.
                // argv is in Node.js form: ["node", "openclaw", ...flags..., commandName, ...rest]
                // We must skip the command token itself and any root-level flags that precede it.
                auto it = std::find(argv.begin(), argv.end(), *primary);
                const std::vector<std::string> rest =
                    (it != argv.end())
                        ? std::vector<std::string>(it + 1, argv.end())
                        : std::vector<std::string>{};
                return cmd->action(rest);
            }
            cmd->printHelp();
            return 0;
        }
    }

    std::fprintf(stderr, "[openclaw] Unknown command: %s\n", primary->c_str());
    std::fprintf(stderr, "Run `openclaw --help` for a list of commands.\n");
    return 1;
}

// ── buildProgram ──────────────────────────────────────────────────────────────

namespace {

// Register all core CLI commands on the program.
// Mirrors command-registry.ts coreEntries[].
void registerCoreCommands(Program& prog) {
    // setup
    {
        auto cmd = prog.addCommand("setup",
            "Initialize local config and agent workspace");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] setup command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // onboard
    {
        auto cmd = prog.addCommand("onboard",
            "Interactive onboarding wizard for gateway, workspace, and skills");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] onboard command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // configure
    {
        auto cmd = prog.addCommand("configure",
            "Interactive setup wizard for credentials, channels, gateway, and agent defaults");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] configure command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // config
    {
        auto cmd = prog.addCommand("config",
            "Non-interactive config helpers (get/set/unset/file/validate)");
        cmd->addCommand("get",    "Get a config value");
        cmd->addCommand("set",    "Set a config value");
        cmd->addCommand("unset",  "Unset a config value");
        cmd->addCommand("file",   "Print the config file path");
        cmd->addCommand("validate", "Validate the config file");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] config command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // doctor
    {
        auto cmd = prog.addCommand("doctor",
            "Health checks + quick fixes for the gateway and channels");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] doctor command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // dashboard
    {
        auto cmd = prog.addCommand("dashboard",
            "Open the Control UI with your current token");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] dashboard command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // reset
    {
        auto cmd = prog.addCommand("reset",
            "Reset local config/state (keeps the CLI installed)");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] reset command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // message
    {
        auto cmd = prog.addCommand("message", "Send, read, and manage messages");
        cmd->addCommand("send",  "Send a message");
        cmd->addCommand("read",  "Read messages");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] message command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // memory
    {
        auto cmd = prog.addCommand("memory", "Search and reindex memory files");
        cmd->addCommand("search",  "Search memory");
        cmd->addCommand("reindex", "Reindex memory");
        cmd->addCommand("status",  "Memory status");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] memory command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // agent
    {
        auto cmd = prog.addCommand("agent",
            "Run one agent turn via the Gateway");
        cmd->addOption("--message <text>", "Message to send");
        cmd->addOption("--thinking <level>", "Thinking level (low/medium/high)", "medium");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] agent command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // agents
    {
        auto cmd = prog.addCommand("agents",
            "Manage isolated agents (workspaces, auth, routing)");
        cmd->addCommand("list",   "List agents");
        cmd->addCommand("add",    "Add an agent");
        cmd->addCommand("delete", "Delete an agent");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] agents command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // status
    {
        auto cmd = prog.addCommand("status",
            "Show channel health and recent session recipients");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] status command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // health
    {
        auto cmd = prog.addCommand("health",
            "Fetch health from the running gateway");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] health command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // sessions
    {
        auto cmd = prog.addCommand("sessions",
            "List stored conversation sessions");
        cmd->addCommand("list",    "List sessions");
        cmd->addCommand("cleanup", "Clean up old sessions");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] sessions command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // gateway
    {
        auto cmd = prog.addCommand("gateway",
            "Start / manage the OpenClaw gateway service");
        cmd->addCommand("run",     "Start the gateway");
        cmd->addCommand("stop",    "Stop the gateway");
        cmd->addCommand("status",  "Gateway status");
        cmd->addCommand("install", "Install gateway as a system service");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] gateway command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // models
    {
        auto cmd = prog.addCommand("models",
            "List and manage AI model configurations");
        cmd->addCommand("list",   "List available models");
        cmd->addCommand("set",    "Set the default model");
        cmd->addCommand("status", "Model auth status");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] models command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // channels
    {
        auto cmd = prog.addCommand("channels",
            "Manage messaging channels (WhatsApp, Telegram, Discord, etc.)");
        cmd->addCommand("status", "Channel status");
        cmd->addCommand("add",    "Add a channel");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] channels command — not yet implemented in C++ port\n";
            return 0;
        };
    }
    // browser
    {
        auto cmd = prog.addCommand("browser",
            "Manage OpenClaw's dedicated browser (Chrome/Chromium)");
        cmd->addCommand("launch",    "Launch browser");
        cmd->addCommand("close",     "Close browser");
        cmd->addCommand("install",   "Install browser");
        cmd->action = [](const std::vector<std::string>&) -> int {
            std::cout << "[openclaw] browser command — not yet implemented in C++ port\n";
            return 0;
        };
    }
}

} // anonymous namespace

std::shared_ptr<Program> buildProgram() {
    auto prog = std::make_shared<Program>();
    prog->name        = "openclaw";
    prog->version     = getVersion();
    prog->description = "AI gateway and CLI — connects AI models to messaging channels";
    registerCoreCommands(*prog);
    return prog;
}

int runCli(const std::vector<std::string>& argv) {
    try {
        const auto prog = buildProgram();

        // Fast paths matching entry.ts.
        if (isRootVersionInvocation(argv)) {
            std::cout << getVersion() << "\n";
            return 0;
        }
        if (isRootHelpInvocation(argv)) {
            prog->printHelp();
            return 0;
        }

        return prog->parseAndRun(argv);
    } catch (const std::exception& e) {
        std::fprintf(stderr, "[openclaw] CLI error: %s\n", e.what());
        return 1;
    } catch (...) {
        std::fprintf(stderr, "[openclaw] CLI error: unknown exception\n");
        return 1;
    }
}

} // namespace openclaw::cli
