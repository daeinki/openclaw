// openclaw-cpp/tests/infra_ports.test.cpp
// Mirrors src/infra/ports.test.ts (src/cli/ports.test.ts)

#include <catch2/catch_test_macros.hpp>
#include "infra/ports.hpp"

using namespace openclaw::infra;

// ── PortInUseError ────────────────────────────────────────────────────────────

TEST_CASE("PortInUseError carries port number in message", "[ports]") {
    const PortInUseError err(12345);
    const std::string msg = err.what();
    REQUIRE(msg.find("12345") != std::string::npos);
}

TEST_CASE("PortInUseError carries optional details", "[ports]") {
    const PortInUseError err(8080, "some-process (pid 1234)");
    REQUIRE(err.details.has_value());
    REQUIRE(*err.details == "some-process (pid 1234)");
}

TEST_CASE("PortInUseError without details has empty details", "[ports]") {
    const PortInUseError err(8080);
    REQUIRE_FALSE(err.details.has_value());
}

// ── ensurePortAvailable ───────────────────────────────────────────────────────

TEST_CASE("ensurePortAvailable does not throw for a free high port", "[ports]") {
    // Use a high ephemeral port unlikely to be in use.
    // If the system happens to use this port, the test may be flaky — acceptable.
    REQUIRE_NOTHROW(ensurePortAvailable(59234));
}

// Note: testing the EADDRINUSE case would require a server to be listening,
// which is complex in a unit test.  Integration / e2e tests handle this.
