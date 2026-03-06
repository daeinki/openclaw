// openclaw-cpp/tests/utils.test.cpp
// Mirrors src/utils.test.ts

#include <catch2/catch_test_macros.hpp>
#include "utils.hpp"

using namespace openclaw;

// ── clampNumber ───────────────────────────────────────────────────────────────

TEST_CASE("clampNumber clamps to min", "[utils]") {
    REQUIRE(clampNumber(1.0, 5.0, 10.0) == 5.0);
}

TEST_CASE("clampNumber clamps to max", "[utils]") {
    REQUIRE(clampNumber(15.0, 5.0, 10.0) == 10.0);
}

TEST_CASE("clampNumber passes through in-range value", "[utils]") {
    REQUIRE(clampNumber(7.5, 5.0, 10.0) == 7.5);
}

// ── clampInt ─────────────────────────────────────────────────────────────────

TEST_CASE("clampInt clamps correctly", "[utils]") {
    REQUIRE(clampInt(-1, 0, 100) == 0);
    REQUIRE(clampInt(200, 0, 100) == 100);
    REQUIRE(clampInt(50, 0, 100) == 50);
}

// ── escapeRegExp ──────────────────────────────────────────────────────────────

TEST_CASE("escapeRegExp escapes special characters", "[utils]") {
    const auto result = escapeRegExp("hello.world+?");
    REQUIRE(result == R"(hello\.world\+\?)");
}

TEST_CASE("escapeRegExp does not escape normal text", "[utils]") {
    REQUIRE(escapeRegExp("hello") == "hello");
}

// ── normalizePath ─────────────────────────────────────────────────────────────

TEST_CASE("normalizePath adds leading slash when absent", "[utils]") {
    REQUIRE(normalizePath("foo/bar") == "/foo/bar");
}

TEST_CASE("normalizePath preserves existing leading slash", "[utils]") {
    REQUIRE(normalizePath("/foo/bar") == "/foo/bar");
}

// ── assertWebChannel ─────────────────────────────────────────────────────────

TEST_CASE("assertWebChannel does not throw for 'web'", "[utils]") {
    REQUIRE_NOTHROW(assertWebChannel("web"));
}

TEST_CASE("assertWebChannel throws for non-web values", "[utils]") {
    REQUIRE_THROWS_AS(assertWebChannel("telegram"), std::invalid_argument);
}

// ── normalizeE164 ─────────────────────────────────────────────────────────────

TEST_CASE("normalizeE164 adds leading plus and strips non-digits", "[utils]") {
    REQUIRE(normalizeE164("12025551234") == "+12025551234");
    REQUIRE(normalizeE164("+1 (202) 555-1234") == "+12025551234");
}

// ── toWhatsappJid ─────────────────────────────────────────────────────────────

TEST_CASE("toWhatsappJid strips leading plus and appends domain", "[utils]") {
    REQUIRE(toWhatsappJid("+12025551234") == "12025551234@s.whatsapp.net");
}

TEST_CASE("toWhatsappJid works without leading plus", "[utils]") {
    REQUIRE(toWhatsappJid("12025551234") == "12025551234@s.whatsapp.net");
}

// ── pathExists ────────────────────────────────────────────────────────────────

TEST_CASE("pathExists returns false for nonexistent path", "[utils]") {
    REQUIRE_FALSE(pathExists("/nonexistent/path/that/should/not/exist"));
}

TEST_CASE("pathExists returns true for /tmp", "[utils]") {
#if !defined(_WIN32)
    REQUIRE(pathExists("/tmp"));
#else
    REQUIRE(pathExists("C:/Windows"));
#endif
}
