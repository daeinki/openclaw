#pragma once
// openclaw-cpp/src/infra/errors.hpp
// Mirrors src/infra/errors.ts

#include <functional>
#include <optional>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

namespace openclaw::infra {

// ── Error helpers ─────────────────────────────────────────────────────────────

// Extract the "code" field from exception-like objects.
// Mirrors extractErrorCode().
std::optional<std::string> extractErrorCode(const std::exception_ptr& ep);

// Extract the "name" / type name from an exception.
// Mirrors readErrorName().
std::string readErrorName(const std::exception_ptr& ep);

// Format an uncaught error for display.
// Mirrors formatUncaughtError() used in src/index.ts.
std::string formatUncaughtError(const std::exception_ptr& ep);
std::string formatUncaughtError(const std::exception& e);

// ── ErrnoException ────────────────────────────────────────────────────────────
// C++ equivalent of NodeJS.ErrnoException.
class ErrnoException : public std::system_error {
public:
    explicit ErrnoException(int errnoValue, const std::string& context = "")
        : std::system_error(errnoValue, std::generic_category(), context) {}

    // Convenience: construct from errno set by a syscall.
    static ErrnoException fromCurrentErrno(const std::string& context = "");
};

// Type-safe errno check — mirrors isErrno().
bool isErrnoException(const std::exception_ptr& ep) noexcept;
bool isErrnoException(const std::exception& e) noexcept;

// ── collectErrorGraphCandidates ───────────────────────────────────────────────
// Walk a chain of nested exceptions and collect all of them.
// Mirrors collectErrorGraphCandidates().
std::vector<std::exception_ptr> collectErrorChain(const std::exception_ptr& ep);

} // namespace openclaw::infra
