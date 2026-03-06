// openclaw-cpp/tests/version.test.cpp
// Mirrors src/version.test.ts

#include <catch2/catch_test_macros.hpp>
#include "version.hpp"

using namespace openclaw;

TEST_CASE("resolveBinaryVersion returns fallback when nothing is set", "[version]") {
    ResolveBinaryVersionParams params;
    params.executablePath  = "/nonexistent/path/openclaw";
    params.fallback        = "0.0.0";
    const auto result = resolveBinaryVersion(params);
    REQUIRE(result == "0.0.0");
}

TEST_CASE("resolveBinaryVersion prefers injectedVersion over all other sources", "[version]") {
    ResolveBinaryVersionParams params;
    params.executablePath  = "/nonexistent/path/openclaw";
    params.injectedVersion = "9.9.9";
    params.bundledVersion  = "1.2.3";
    params.fallback        = "0.0.0";
    REQUIRE(resolveBinaryVersion(params) == "9.9.9");
}

TEST_CASE("resolveBinaryVersion prefers bundledVersion when injected is absent", "[version]") {
    ResolveBinaryVersionParams params;
    params.executablePath = "/nonexistent/path/openclaw";
    params.bundledVersion = "4.5.6";
    params.fallback       = "0.0.0";
    REQUIRE(resolveBinaryVersion(params) == "4.5.6");
}

TEST_CASE("resolveUsableRuntimeVersion returns nullopt for empty string", "[version]") {
    REQUIRE_FALSE(resolveUsableRuntimeVersion(std::nullopt).has_value());
    REQUIRE_FALSE(resolveUsableRuntimeVersion(std::make_optional(std::string(""))).has_value());
    REQUIRE_FALSE(resolveUsableRuntimeVersion(std::make_optional(std::string("0.0.0"))).has_value());
}

TEST_CASE("resolveUsableRuntimeVersion returns the version when valid", "[version]") {
    const auto result = resolveUsableRuntimeVersion(std::make_optional(std::string("2025.1.2")));
    REQUIRE(result.has_value());
    REQUIRE(*result == "2025.1.2");
}

TEST_CASE("resolveUsableRuntimeVersion trims whitespace", "[version]") {
    const auto result = resolveUsableRuntimeVersion(std::make_optional(std::string("  2025.1.2  ")));
    REQUIRE(result.has_value());
    REQUIRE(*result == "2025.1.2");
}

TEST_CASE("initVersion + getVersion round-trip", "[version]") {
    initVersion("/fake/path", std::make_optional(std::string("1.2.3")));
    REQUIRE(getVersion() == "1.2.3");
}
