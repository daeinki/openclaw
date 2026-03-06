// openclaw-cpp/src/entry.cpp
// Mirrors src/entry.ts
//
// Entry point for the `openclaw` binary.  Performs startup initialization
// then delegates to the CLI program.

#include "version.hpp"
#include "globals.hpp"
#include "logging.hpp"
#include "infra/env.hpp"
#include "infra/is-main.hpp"
#include "infra/errors.hpp"
#include "cli/argv.hpp"
#include "cli/program.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <vector>

#if defined(_WIN32)
#  include <windows.h>
#endif

namespace {

// Mirrors shouldForceReadOnlyAuthStore() in entry.ts.
bool shouldForceReadOnlyAuthStore(const std::vector<std::string>& argv) {
    const auto tokens = [&] {
        std::vector<std::string> result;
        for (size_t i = 2; i < argv.size(); ++i) {
            if (!argv[i].empty() && argv[i].front() != '-') {
                result.push_back(argv[i]);
            }
        }
        return result;
    }();

    for (size_t i = 0; i + 1 < tokens.size(); ++i) {
        if (tokens[i] == "secrets" && tokens[i + 1] == "audit") {
            return true;
        }
    }
    return false;
}

} // anonymous namespace

int main(int argc, char** argv) {
    // Store process argv globally (mirrors process.argv in Node.js).
    openclaw::infra::setProcessArgv(argc, argv);

    // Resolve the binary's actual path for version resolution.
    std::string executablePath;
    if (argc > 0 && argv[0]) {
        try {
            executablePath = std::filesystem::weakly_canonical(argv[0]).string();
        } catch (...) {
            executablePath = argv[0];
        }
    }

    // Resolve and cache the version (mirrors version.ts initVersion-equivalent).
    {
        const char* injected = std::getenv("OPENCLAW_INJECTED_VERSION");
        openclaw::initVersion(
            executablePath,
            injected && *injected ? std::make_optional(std::string(injected)) : std::nullopt);
    }

    // Normalize environment (mirrors normalizeEnv() at top of entry.ts).
    openclaw::infra::normalizeEnv();

    // Enable console/log capture (mirrors enableConsoleCapture() in index.ts).
    openclaw::enableConsoleCapture();

    // Build argv vector from C args, normalized to the Node.js convention:
    // argv[0] = runtime ("node"), argv[1] = script path, argv[2..] = arguments.
    // This matches how process.argv works in the TypeScript version and ensures
    // all argv slicing helpers (which skip the first 2 elements) work correctly.
    std::vector<std::string> argvVec;
    argvVec.reserve(static_cast<size_t>(argc) + 2);
    // Sentinel values that mirror Node.js process.argv[0]/[1].
    argvVec.emplace_back("node");
    argvVec.emplace_back(executablePath.empty() ? "openclaw" : executablePath);
    for (int i = 1; i < argc; ++i) {  // skip argv[0] (already in argvVec[1])
        argvVec.emplace_back(argv[i]);
    }

    // Normalize Windows paths in argv (mirrors normalizeWindowsArgv()).
    argvVec = openclaw::cli::normalizeWindowsArgv(std::move(argvVec));

    // Handle --no-color flag early (mirrors entry.ts block).
    if (openclaw::cli::hasFlag(argvVec, "--no-color")) {
#if defined(_WIN32)
        _putenv_s("NO_COLOR",    "1");
        _putenv_s("FORCE_COLOR", "0");
#else
        ::setenv("NO_COLOR",    "1", 1);
        ::setenv("FORCE_COLOR", "0", 1);
#endif
    }

    // Force read-only auth store for `secrets audit` sub-command.
    if (shouldForceReadOnlyAuthStore(argvVec)) {
#if defined(_WIN32)
        _putenv_s("OPENCLAW_AUTH_STORE_READONLY", "1");
#else
        ::setenv("OPENCLAW_AUTH_STORE_READONLY", "1", 1);
#endif
    }

    // Delegate to the CLI program.
    return openclaw::cli::runCli(argvVec);
}
