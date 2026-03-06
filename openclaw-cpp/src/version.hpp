#pragma once
// openclaw-cpp/src/version.hpp
// Mirrors src/version.ts

#include <string>
#include <string_view>
#include <optional>

namespace openclaw {

// Single source of truth for the current OpenClaw version.
// Embedded builds: set via CMake define OPENCLAW_VERSION.
// Dev/local builds: read from package.json candidates.
inline constexpr std::string_view DEFAULT_VERSION_FALLBACK = "0.0.0";
inline constexpr std::string_view RUNTIME_SERVICE_VERSION_FALLBACK = "unknown";
inline constexpr std::string_view CORE_PACKAGE_NAME = "openclaw";

// Read version from package.json files relative to the executable path.
std::optional<std::string> readVersionFromPackageJson(const std::string& executablePath);

// Read version from build-info.json files relative to the executable path.
std::optional<std::string> readVersionFromBuildInfo(const std::string& executablePath);

// Combined resolver: package.json then build-info.json.
std::optional<std::string> resolveVersionFromExecutablePath(const std::string& executablePath);

struct ResolveBinaryVersionParams {
    std::string executablePath;
    std::optional<std::string> injectedVersion;   // e.g. compile-time define
    std::optional<std::string> bundledVersion;    // e.g. env var
    std::string fallback = std::string(DEFAULT_VERSION_FALLBACK);
};

// Returns the resolved version string, never empty.
std::string resolveBinaryVersion(const ResolveBinaryVersionParams& params);

// Normalise a runtime version: returns nullopt when the version is empty or "0.0.0".
std::optional<std::string> resolveUsableRuntimeVersion(const std::optional<std::string>& version);

// Returns the runtime service version from environment variables / binary version.
// Falls back to RUNTIME_SERVICE_VERSION_FALLBACK when nothing is found.
std::string resolveRuntimeServiceVersion(
    const std::string& fallback = std::string(RUNTIME_SERVICE_VERSION_FALLBACK));

// The resolved binary version — populated once at startup via initVersion().
const std::string& getVersion();

// Call once at program startup to resolve and cache the version.
void initVersion(const std::string& executablePath,
                 const std::optional<std::string>& injectedVersion = {},
                 const std::optional<std::string>& bundledVersion   = {});

} // namespace openclaw
