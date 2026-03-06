// openclaw-cpp/src/cli/argv.cpp
// Mirrors src/cli/argv.ts

#include "argv.hpp"
#include "../infra/is-main.hpp"

#include <algorithm>
#include <optional>
#include <set>
#include <string>
#include <vector>

namespace openclaw::cli {

namespace {

constexpr std::string_view FLAG_TERMINATOR = "--";

const std::set<std::string> HELP_FLAGS    = {"-h", "--help"};
const std::set<std::string> VERSION_FLAGS = {"-V", "--version"};
const std::string_view ROOT_VERSION_ALIAS_FLAG = "-v";

// Well-known root-level options that consume a value token.
// Mirrors infra/cli-root-options.ts consumeRootOptionToken().
const std::set<std::string> ROOT_VALUE_OPTIONS = {
    "--log-level", "--profile", "--log-file",
};
const std::set<std::string> ROOT_BOOL_OPTIONS = {
    "--verbose", "--debug", "--no-color", "--yes", "-y",
};

// Returns how many tokens are consumed by a root option at `index`.
// 0 = not a root option.
int consumeRootOptionToken(const std::vector<std::string>& args, int index) {
    const auto& arg = args[static_cast<size_t>(index)];
    if (arg.empty() || arg == FLAG_TERMINATOR || arg.front() != '-') return 0;

    const auto eqPos = arg.find('=');
    const std::string flag = eqPos == std::string::npos ? arg : arg.substr(0, eqPos);

    if (ROOT_BOOL_OPTIONS.count(flag)) return 1;
    if (ROOT_VALUE_OPTIONS.count(flag)) {
        if (eqPos != std::string::npos) return 1;  // --flag=value in one token
        // value is the next token
        const size_t next = static_cast<size_t>(index) + 1;
        if (next < args.size() && !args[next].empty() && args[next].front() != '-') {
            return 2;
        }
        return 1;
    }
    return 0;
}

bool isValueToken(const std::string& s) {
    return !s.empty() && s.front() != '-';
}

bool isRootInvocationForFlags(
    const std::vector<std::string>& argv,
    const std::set<std::string>& targetFlags,
    bool includeVersionAlias = false)
{
    const auto args = std::vector<std::string>(argv.begin() + std::min<int>(2, argv.size()), argv.end());
    bool hasTarget = false;

    for (int i = 0; i < static_cast<int>(args.size()); ++i) {
        const auto& arg = args[static_cast<size_t>(i)];
        if (arg.empty()) continue;
        if (arg == FLAG_TERMINATOR) break;

        if (targetFlags.count(arg) ||
            (includeVersionAlias && arg == ROOT_VERSION_ALIAS_FLAG)) {
            hasTarget = true;
            continue;
        }

        const int consumed = consumeRootOptionToken(args, i);
        if (consumed > 0) {
            i += consumed - 1;
            continue;
        }
        // Unknown flag or subcommand → not a root invocation.
        return false;
    }
    return hasTarget;
}

std::vector<std::string> getCommandPathInternal(
    const std::vector<std::string>& argv,
    int depth,
    bool skipRootOptions)
{
    const auto args = std::vector<std::string>(argv.begin() + std::min<int>(2, argv.size()), argv.end());
    std::vector<std::string> path;

    for (int i = 0; i < static_cast<int>(args.size()); ++i) {
        const auto& arg = args[static_cast<size_t>(i)];
        if (arg.empty()) continue;
        if (arg == "--") break;

        if (skipRootOptions) {
            const int consumed = consumeRootOptionToken(args, i);
            if (consumed > 0) {
                i += consumed - 1;
                continue;
            }
        }

        if (arg.front() == '-') continue;

        path.push_back(arg);
        if (static_cast<int>(path.size()) >= depth) break;
    }
    return path;
}

} // anonymous namespace

bool hasHelpOrVersion(const std::vector<std::string>& argv) {
    for (const auto& arg : argv) {
        if (HELP_FLAGS.count(arg) || VERSION_FLAGS.count(arg)) return true;
    }
    return hasRootVersionAlias(argv);
}

bool hasFlag(const std::vector<std::string>& argv, const std::string& name) {
    const auto args = std::vector<std::string>(argv.begin() + std::min<int>(2, argv.size()), argv.end());
    for (const auto& arg : args) {
        if (arg == FLAG_TERMINATOR) break;
        if (arg == name) return true;
    }
    return false;
}

bool hasRootVersionAlias(const std::vector<std::string>& argv) {
    const auto args = std::vector<std::string>(argv.begin() + std::min<int>(2, argv.size()), argv.end());
    bool hasAlias = false;
    for (int i = 0; i < static_cast<int>(args.size()); ++i) {
        const auto& arg = args[static_cast<size_t>(i)];
        if (arg.empty()) continue;
        if (arg == FLAG_TERMINATOR) break;
        if (arg == ROOT_VERSION_ALIAS_FLAG) {
            hasAlias = true;
            continue;
        }
        const int consumed = consumeRootOptionToken(args, i);
        if (consumed > 0) {
            i += consumed - 1;
            continue;
        }
        if (arg.front() == '-') continue;
        return false;
    }
    return hasAlias;
}

bool isRootVersionInvocation(const std::vector<std::string>& argv) {
    return isRootInvocationForFlags(argv, VERSION_FLAGS, /*includeVersionAlias=*/true);
}

bool isRootHelpInvocation(const std::vector<std::string>& argv) {
    return isRootInvocationForFlags(argv, HELP_FLAGS, /*includeVersionAlias=*/false);
}

std::optional<std::optional<std::string>> getFlagValue(
    const std::vector<std::string>& argv, const std::string& name) {
    const auto args = std::vector<std::string>(argv.begin() + std::min<int>(2, argv.size()), argv.end());
    for (int i = 0; i < static_cast<int>(args.size()); ++i) {
        const auto& arg = args[static_cast<size_t>(i)];
        if (arg == FLAG_TERMINATOR) break;
        if (arg == name) {
            const size_t next = static_cast<size_t>(i) + 1;
            if (next < args.size() && isValueToken(args[next])) {
                return std::make_optional(std::make_optional(args[next]));
            }
            return std::make_optional(std::optional<std::string>{});
        }
        if (arg.substr(0, name.size() + 1) == name + "=") {
            const std::string value = arg.substr(name.size() + 1);
            if (!value.empty()) return std::make_optional(std::make_optional(value));
            return std::make_optional(std::optional<std::string>{});
        }
    }
    return std::nullopt;
}

bool getVerboseFlag(const std::vector<std::string>& argv, bool includeDebug) {
    if (hasFlag(argv, "--verbose")) return true;
    if (includeDebug && hasFlag(argv, "--debug")) return true;
    return false;
}

std::optional<std::optional<int>> getPositiveIntFlagValue(
    const std::vector<std::string>& argv, const std::string& name) {
    auto raw = getFlagValue(argv, name);
    if (!raw.has_value()) return std::nullopt;
    if (!raw->has_value()) return std::make_optional(std::optional<int>{});
    try {
        const int v = std::stoi(**raw);
        if (v <= 0) return std::make_optional(std::optional<int>{});
        return std::make_optional(std::make_optional(v));
    } catch (...) {
        return std::make_optional(std::optional<int>{});
    }
}

std::vector<std::string> getCommandPath(const std::vector<std::string>& argv, int depth) {
    return getCommandPathInternal(argv, depth, /*skipRootOptions=*/false);
}

std::vector<std::string> getCommandPathWithRootOptions(const std::vector<std::string>& argv, int depth) {
    return getCommandPathInternal(argv, depth, /*skipRootOptions=*/true);
}

std::optional<std::string> getPrimaryCommand(const std::vector<std::string>& argv) {
    auto path = getCommandPathWithRootOptions(argv, 1);
    if (path.empty()) return std::nullopt;
    return path.front();
}

bool shouldMigrateStateFromPath(const std::vector<std::string>& path) {
    if (path.empty()) return true;
    const auto& primary   = path[0];
    const auto  secondary = path.size() > 1 ? path[1] : "";

    if (primary == "health" || primary == "status" || primary == "sessions") return false;
    if (primary == "config"  && (secondary == "get"    || secondary == "unset"))  return false;
    if (primary == "models"  && (secondary == "list"   || secondary == "status")) return false;
    if (primary == "memory"  &&  secondary == "status") return false;
    if (primary == "agent")  return false;
    return true;
}

bool shouldMigrateState(const std::vector<std::string>& argv) {
    return shouldMigrateStateFromPath(getCommandPath(argv, 2));
}

std::vector<std::string> buildParseArgv(const BuildParseArgvParams& params) {
    const std::vector<std::string>& base =
        !params.rawArgs.empty()      ? params.rawArgs
      : !params.fallbackArgv.empty() ? params.fallbackArgv
      : openclaw::infra::getProcessArgv();

    const auto& programName = params.programName;

    std::vector<std::string> normalised;
    if (!programName.empty() && !base.empty() && base[0] == programName) {
        normalised = std::vector<std::string>(base.begin() + 1, base.end());
    } else if (!base.empty() &&
               (base[0].ends_with("openclaw") || base[0].ends_with("openclaw.exe"))) {
        normalised = std::vector<std::string>(base.begin() + 1, base.end());
    } else {
        normalised = base;
    }

    // If it already looks like [node, script, ...] keep as-is.
    if (normalised.size() >= 2) {
        const auto& n0 = normalised[0];
        if (n0 == "node" || n0 == "bun" ||
            n0.ends_with("/node") || n0.ends_with("/bun")) {
            return normalised;
        }
    }

    std::vector<std::string> result = {"node",
                                       programName.empty() ? "openclaw" : programName};
    result.insert(result.end(), normalised.begin(), normalised.end());
    return result;
}

std::vector<std::string> normalizeWindowsArgv(std::vector<std::string> argv) {
    // On non-Windows this is a no-op.
#if defined(_WIN32)
    // Expand any paths that contain forward slashes to backslashes.
    for (auto& arg : argv) {
        if (arg.find('/') != std::string::npos && arg.find('\\') == std::string::npos) {
            std::replace(arg.begin(), arg.end(), '/', '\\');
        }
    }
#endif
    return argv;
}

} // namespace openclaw::cli
