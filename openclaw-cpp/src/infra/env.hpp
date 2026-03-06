#pragma once
// openclaw-cpp/src/infra/env.hpp
// Mirrors src/infra/env.ts

#include <functional>
#include <optional>
#include <string>

namespace openclaw::infra {

// ── isTruthyEnvValue ─────────────────────────────────────────────────────────
// Returns true when the environment-variable value is truthy
// ("1", "true", "yes", "on" — case-insensitive).
bool isTruthyEnvValue(const char* value) noexcept;
bool isTruthyEnvValue(const std::optional<std::string>& value) noexcept;

// Convenience: reads the env var by name and tests its value.
bool isTruthyEnv(const char* name) noexcept;

// ── normalizeEnv ─────────────────────────────────────────────────────────────
// Performs one-time environment normalization at startup.
// - Copies Z_AI_API_KEY → ZAI_API_KEY when the latter is absent.
void normalizeEnv() noexcept;

// Mirrors normalizeZaiEnv() from env.ts.
void normalizeZaiEnv() noexcept;

// ── logAcceptedEnvOption ─────────────────────────────────────────────────────
struct AcceptedEnvOption {
    std::string key;
    std::string description;
    std::optional<std::string> value;  // override; uses getenv(key) when absent
    bool redact = false;
};

void logAcceptedEnvOption(const AcceptedEnvOption& option);

} // namespace openclaw::infra
