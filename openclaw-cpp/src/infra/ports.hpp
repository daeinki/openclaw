#pragma once
// openclaw-cpp/src/infra/ports.hpp
// Mirrors src/infra/ports.ts

#include <stdexcept>
#include <string>
#include <optional>

namespace openclaw::infra {

// ── PortInUseError ────────────────────────────────────────────────────────────
class PortInUseError : public std::runtime_error {
public:
    int port;
    std::optional<std::string> details;

    explicit PortInUseError(int port, std::optional<std::string> details = {})
        : std::runtime_error("Port " + std::to_string(port) + " is already in use."),
          port(port),
          details(std::move(details)) {}
};

// Returns a human-readable description of the process listening on `port`,
// or an empty string if nothing is listening.
// Mirrors describePortOwner().
std::string describePortOwner(int port);

// Tries to bind a TCP socket on `port`. Throws PortInUseError if the port is
// already in use, or a std::system_error for other failures.
// Mirrors ensurePortAvailable().
void ensurePortAvailable(int port);

// Handles a port error (logs a friendly message and terminates).
// Mirrors handlePortError().
[[noreturn]] void handlePortError(int port, const std::string& context, int exitCode = 1);

// Force-free a port by killing the listening process (best-effort).
// Mirrors forceFreePort().
void forceFreePort(int port) noexcept;

} // namespace openclaw::infra
