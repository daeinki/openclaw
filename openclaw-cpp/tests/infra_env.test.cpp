// openclaw-cpp/tests/infra_env.test.cpp
// Mirrors src/infra/env.ts tests

#include <catch2/catch_test_macros.hpp>
#include "infra/env.hpp"

using namespace openclaw::infra;

// ── isTruthyEnvValue (const char*) ───────────────────────────────────────────

TEST_CASE("isTruthyEnvValue returns true for '1'", "[env]") {
    REQUIRE(isTruthyEnvValue("1"));
}

TEST_CASE("isTruthyEnvValue returns true for 'true' (case-insensitive)", "[env]") {
    REQUIRE(isTruthyEnvValue("true"));
    REQUIRE(isTruthyEnvValue("TRUE"));
    REQUIRE(isTruthyEnvValue("True"));
}

TEST_CASE("isTruthyEnvValue returns true for 'yes'", "[env]") {
    REQUIRE(isTruthyEnvValue("yes"));
    REQUIRE(isTruthyEnvValue("YES"));
}

TEST_CASE("isTruthyEnvValue returns true for 'on'", "[env]") {
    REQUIRE(isTruthyEnvValue("on"));
}

TEST_CASE("isTruthyEnvValue returns false for '0'", "[env]") {
    REQUIRE_FALSE(isTruthyEnvValue("0"));
}

TEST_CASE("isTruthyEnvValue returns false for empty string", "[env]") {
    REQUIRE_FALSE(isTruthyEnvValue(""));
    REQUIRE_FALSE(isTruthyEnvValue(nullptr));
}

TEST_CASE("isTruthyEnvValue returns false for 'false'", "[env]") {
    REQUIRE_FALSE(isTruthyEnvValue("false"));
    REQUIRE_FALSE(isTruthyEnvValue("no"));
    REQUIRE_FALSE(isTruthyEnvValue("off"));
}

// ── isTruthyEnvValue (optional<string>) ──────────────────────────────────────

TEST_CASE("isTruthyEnvValue(optional) returns true for '1'", "[env]") {
    REQUIRE(isTruthyEnvValue(std::make_optional<std::string>("1")));
}

TEST_CASE("isTruthyEnvValue(optional) returns false for nullopt", "[env]") {
    REQUIRE_FALSE(isTruthyEnvValue(std::nullopt));
}
