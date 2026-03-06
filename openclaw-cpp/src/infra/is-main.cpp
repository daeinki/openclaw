// openclaw-cpp/src/infra/is-main.cpp
// Mirrors src/infra/is-main.ts

#include "is-main.hpp"

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

namespace openclaw::infra {

namespace {

// Global process argv (set from main()).
std::vector<std::string> g_argv;

std::string normalizePath(const std::string& raw) {
    if (raw.empty()) return raw;
    try {
        return std::filesystem::weakly_canonical(raw).string();
    } catch (...) {
        return raw;
    }
}

std::string basename(const std::string& path) {
    return std::filesystem::path(path).filename().string();
}

} // anonymous namespace

void setProcessArgv(int argc, char** argv) {
    g_argv.clear();
    for (int i = 0; i < argc; ++i) {
        g_argv.emplace_back(argv[i]);
    }
}

const std::vector<std::string>& getProcessArgv() {
    return g_argv;
}

bool isMainModule(const IsMainModuleOptions& opts) {
    const auto& argv = opts.argv.empty() ? g_argv : opts.argv;

    const std::string normalizedCurrent = normalizePath(opts.currentFile);

    // argv[0] is the executable path.
    const std::string argv0 = argv.empty() ? "" : normalizePath(argv[0]);

    // Direct match: current file == argv[0].
    if (!normalizedCurrent.empty() && !argv0.empty() && normalizedCurrent == argv0) {
        return true;
    }

    // PM2 exposes pm_exec_path via environment.
    {
        const char* pmExecPath = std::getenv("pm_exec_path");
        if (pmExecPath && *pmExecPath) {
            const auto normalized = normalizePath(pmExecPath);
            if (!normalizedCurrent.empty() && normalizedCurrent == normalized) {
                return true;
            }
        }
    }

    // Wrapper→entry pair matching.
    if (!normalizedCurrent.empty() && !argv0.empty() && !opts.wrapperEntryPairs.empty()) {
        const auto curBase  = basename(normalizedCurrent);
        const auto argvBase = basename(argv0);
        for (const auto& pair : opts.wrapperEntryPairs) {
            if (curBase == pair.entryBasename && argvBase == pair.wrapperBasename) {
                return true;
            }
        }
    }

    // Fallback: basename match (relative paths, symlinked bins).
    if (!normalizedCurrent.empty() && !argv0.empty()) {
        if (basename(normalizedCurrent) == basename(argv0)) {
            return true;
        }
    }

    return false;
}

} // namespace openclaw::infra
