// openclaw-cpp/tests/infra_errors.test.cpp
// Mirrors src/infra/errors.ts tests

#include <catch2/catch_test_macros.hpp>
#include "infra/errors.hpp"

#include <stdexcept>
#include <system_error>

using namespace openclaw::infra;

// ── formatUncaughtError ───────────────────────────────────────────────────────

TEST_CASE("formatUncaughtError includes exception message", "[errors]") {
    try {
        throw std::runtime_error("test error message");
    } catch (...) {
        const auto formatted = formatUncaughtError(std::current_exception());
        REQUIRE(formatted.find("test error message") != std::string::npos);
    }
}

TEST_CASE("formatUncaughtError handles null exception_ptr", "[errors]") {
    const auto formatted = formatUncaughtError(std::exception_ptr{});
    REQUIRE_FALSE(formatted.empty());
}

// ── isErrnoException ──────────────────────────────────────────────────────────

TEST_CASE("isErrnoException returns true for ErrnoException", "[errors]") {
    try {
        throw ErrnoException(ENOENT, "open");
    } catch (...) {
        REQUIRE(isErrnoException(std::current_exception()));
    }
}

TEST_CASE("isErrnoException returns true for std::system_error", "[errors]") {
    try {
        throw std::system_error(ENOENT, std::generic_category());
    } catch (...) {
        REQUIRE(isErrnoException(std::current_exception()));
    }
}

TEST_CASE("isErrnoException returns false for std::runtime_error", "[errors]") {
    try {
        throw std::runtime_error("not an errno error");
    } catch (...) {
        REQUIRE_FALSE(isErrnoException(std::current_exception()));
    }
}

// ── ErrnoException ────────────────────────────────────────────────────────────

TEST_CASE("ErrnoException carries the port value via what()", "[errors]") {
    try {
        throw ErrnoException(ENOENT, "no such file");
    } catch (const ErrnoException& e) {
        REQUIRE(std::string(e.what()).find("no such file") != std::string::npos);
    }
}

// ── collectErrorChain ─────────────────────────────────────────────────────────

TEST_CASE("collectErrorChain returns at least one element", "[errors]") {
    try {
        throw std::runtime_error("root");
    } catch (...) {
        const auto chain = collectErrorChain(std::current_exception());
        REQUIRE(chain.size() >= 1);
    }
}
