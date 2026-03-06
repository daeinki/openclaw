// openclaw-cpp/tests/argv.test.cpp
// Mirrors src/cli/argv.test.ts

#include <catch2/catch_test_macros.hpp>
#include "cli/argv.hpp"

using namespace openclaw::cli;

// Helper to build a standard argv vector: ["node", "openclaw", ...]
static std::vector<std::string> argv(std::initializer_list<std::string> args) {
    std::vector<std::string> v = {"node", "openclaw"};
    for (const auto& a : args) v.push_back(a);
    return v;
}

// ── hasHelpOrVersion ──────────────────────────────────────────────────────────

TEST_CASE("hasHelpOrVersion detects --help", "[argv]") {
    REQUIRE(hasHelpOrVersion(argv({"--help"})));
    REQUIRE(hasHelpOrVersion(argv({"-h"})));
}

TEST_CASE("hasHelpOrVersion detects --version", "[argv]") {
    REQUIRE(hasHelpOrVersion(argv({"--version"})));
    REQUIRE(hasHelpOrVersion(argv({"-V"})));
}

TEST_CASE("hasHelpOrVersion detects -v alias", "[argv]") {
    REQUIRE(hasHelpOrVersion(argv({"-v"})));
}

TEST_CASE("hasHelpOrVersion returns false for plain commands", "[argv]") {
    REQUIRE_FALSE(hasHelpOrVersion(argv({"status"})));
    REQUIRE_FALSE(hasHelpOrVersion(argv({"agent", "--message", "hi"})));
}

// ── hasFlag ───────────────────────────────────────────────────────────────────

TEST_CASE("hasFlag finds exact flag", "[argv]") {
    REQUIRE(hasFlag(argv({"--verbose"}), "--verbose"));
    REQUIRE_FALSE(hasFlag(argv({"--debug"}), "--verbose"));
}

TEST_CASE("hasFlag stops at -- terminator", "[argv]") {
    REQUIRE_FALSE(hasFlag(argv({"--", "--verbose"}), "--verbose"));
}

// ── getPrimaryCommand ─────────────────────────────────────────────────────────

TEST_CASE("getPrimaryCommand extracts first non-flag token", "[argv]") {
    REQUIRE(getPrimaryCommand(argv({"status"})) == "status");
    REQUIRE(getPrimaryCommand(argv({"agent", "--message", "hi"})) == "agent");
}

TEST_CASE("getPrimaryCommand returns nullopt for empty argv", "[argv]") {
    REQUIRE_FALSE(getPrimaryCommand(argv({})).has_value());
}

TEST_CASE("getPrimaryCommand skips root options", "[argv]") {
    REQUIRE(getPrimaryCommand(argv({"--verbose", "status"})) == "status");
}

// ── isRootVersionInvocation ───────────────────────────────────────────────────

TEST_CASE("isRootVersionInvocation recognizes --version alone", "[argv]") {
    REQUIRE(isRootVersionInvocation(argv({"--version"})));
    REQUIRE(isRootVersionInvocation(argv({"-V"})));
    REQUIRE(isRootVersionInvocation(argv({"-v"})));
}

TEST_CASE("isRootVersionInvocation returns false with a subcommand", "[argv]") {
    REQUIRE_FALSE(isRootVersionInvocation(argv({"status", "--version"})));
}

// ── isRootHelpInvocation ──────────────────────────────────────────────────────

TEST_CASE("isRootHelpInvocation recognizes --help alone", "[argv]") {
    REQUIRE(isRootHelpInvocation(argv({"--help"})));
    REQUIRE(isRootHelpInvocation(argv({"-h"})));
}

TEST_CASE("isRootHelpInvocation returns false with a subcommand", "[argv]") {
    REQUIRE_FALSE(isRootHelpInvocation(argv({"status", "--help"})));
}

// ── shouldMigrateStateFromPath ────────────────────────────────────────────────

TEST_CASE("shouldMigrateStateFromPath returns true for empty path", "[argv]") {
    REQUIRE(shouldMigrateStateFromPath({}));
}

TEST_CASE("shouldMigrateStateFromPath returns false for read-only commands", "[argv]") {
    REQUIRE_FALSE(shouldMigrateStateFromPath({"health"}));
    REQUIRE_FALSE(shouldMigrateStateFromPath({"status"}));
    REQUIRE_FALSE(shouldMigrateStateFromPath({"sessions"}));
    REQUIRE_FALSE(shouldMigrateStateFromPath({"agent"}));
    REQUIRE_FALSE(shouldMigrateStateFromPath({"config", "get"}));
    REQUIRE_FALSE(shouldMigrateStateFromPath({"models", "list"}));
}

TEST_CASE("shouldMigrateStateFromPath returns true for mutating commands", "[argv]") {
    REQUIRE(shouldMigrateStateFromPath({"configure"}));
    REQUIRE(shouldMigrateStateFromPath({"setup"}));
}

// ── getCommandPath ────────────────────────────────────────────────────────────

TEST_CASE("getCommandPath returns up to depth tokens", "[argv]") {
    const auto path = getCommandPath(argv({"config", "get", "key"}), 2);
    REQUIRE(path.size() == 2);
    REQUIRE(path[0] == "config");
    REQUIRE(path[1] == "get");
}
