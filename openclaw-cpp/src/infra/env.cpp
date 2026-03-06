// openclaw-cpp/src/infra/env.cpp
// Mirrors src/infra/env.ts

#include "env.hpp"

#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <string>

namespace openclaw::infra {

namespace {

std::string toLower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return s;
}

// Returns true for "1", "true", "yes", "on" (case-insensitive).
bool parseBooleanValue(const char* raw) noexcept {
    if (!raw || !*raw) return false;
    const std::string lower = toLower(raw);
    return lower == "1" || lower == "true" || lower == "yes" || lower == "on";
}

} // anonymous namespace

bool isTruthyEnvValue(const char* value) noexcept {
    return parseBooleanValue(value);
}

bool isTruthyEnvValue(const std::optional<std::string>& value) noexcept {
    if (!value.has_value()) return false;
    return parseBooleanValue(value->c_str());
}

bool isTruthyEnv(const char* name) noexcept {
    return parseBooleanValue(std::getenv(name));
}

void normalizeZaiEnv() noexcept {
    // If ZAI_API_KEY is absent but Z_AI_API_KEY is present, copy it.
    const char* zai   = std::getenv("ZAI_API_KEY");
    const char* z_ai  = std::getenv("Z_AI_API_KEY");
    if ((!zai || !*zai) && z_ai && *z_ai) {
#if defined(_WIN32)
        _putenv_s("ZAI_API_KEY", z_ai);
#else
        ::setenv("ZAI_API_KEY", z_ai, /*overwrite=*/1);
#endif
    }
}

void normalizeEnv() noexcept {
    normalizeZaiEnv();
}

void logAcceptedEnvOption(const AcceptedEnvOption& option) {
    // Skip logging in test environments (mirrors TS: process.env.VITEST).
    if (isTruthyEnv("VITEST") ||
        [] { const char* v = std::getenv("NODE_ENV"); return v && std::strcmp(v, "test") == 0; }()) {
        return;
    }

    const char* rawEnv = std::getenv(option.key.c_str());
    const std::string rawValue = option.value.value_or(rawEnv ? rawEnv : "");
    if (rawValue.empty()) return;

    std::string displayValue = rawValue;
    if (option.redact) {
        displayValue = "<redacted>";
    } else {
        // Collapse whitespace and cap at 160 chars.
        std::string singleLine;
        singleLine.reserve(displayValue.size());
        bool prevSpace = false;
        for (char c : displayValue) {
            if (std::isspace(static_cast<unsigned char>(c))) {
                if (!prevSpace) singleLine += ' ';
                prevSpace = true;
            } else {
                singleLine += c;
                prevSpace = false;
            }
        }
        // trim leading/trailing space
        while (!singleLine.empty() && singleLine.front() == ' ') singleLine.erase(singleLine.begin());
        while (!singleLine.empty() && singleLine.back()  == ' ') singleLine.pop_back();

        if (singleLine.size() > 160) {
            singleLine = singleLine.substr(0, 160) + "\xe2\x80\xa6"; // UTF-8 ellipsis
        }
        displayValue = singleLine;
    }

    // Log via subsystem logger (subsystem = "env").
    // Avoid circular dependency on logger here — use fprintf to stderr.
    std::fprintf(stderr, "[env] %s=%s (%s)\n",
                 option.key.c_str(),
                 displayValue.c_str(),
                 option.description.c_str());
}

} // namespace openclaw::infra
