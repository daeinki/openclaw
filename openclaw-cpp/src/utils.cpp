// openclaw-cpp/src/utils.cpp
// Mirrors src/utils.ts

#include "utils.hpp"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <regex>
#include <stdexcept>
#include <string>

namespace openclaw {

void ensureDir(const std::filesystem::path& dir) {
    std::filesystem::create_directories(dir);
}

bool pathExists(const std::filesystem::path& path) noexcept {
    try {
        return std::filesystem::exists(path);
    } catch (...) {
        return false;
    }
}

double clampNumber(double value, double min, double max) noexcept {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

int clampInt(int value, int min, int max) noexcept {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

std::string escapeRegExp(std::string_view value) {
    // Characters that have special meaning in ECMAScript regexes.
    static const std::regex specialChars(R"([.*+?^${}()|[\]\\])");
    return std::regex_replace(std::string(value), specialChars, R"(\$&)");
}

std::optional<std::string> safeParseJsonRaw(const std::string& raw) {
    // Minimal validity check: must start with a JSON value character.
    const auto& s = raw;
    size_t i = 0;
    while (i < s.size() && std::isspace(static_cast<unsigned char>(s[i]))) ++i;
    if (i >= s.size()) return std::nullopt;
    const char first = s[i];
    if (first != '{' && first != '[' && first != '"' &&
        first != 't' && first != 'f' && first != 'n' &&
        !std::isdigit(static_cast<unsigned char>(first)) && first != '-') {
        return std::nullopt;
    }
    // If nlohmann/json is available the caller should use it directly.
    // This function simply echoes back the string when it looks like JSON.
    return raw;
}

std::string normalizePath(std::string_view p) {
    if (p.empty() || p.front() != '/') {
        return "/" + std::string(p);
    }
    return std::string(p);
}

bool isRecord(const void* /*value*/) noexcept {
    // Placeholder — actual typed version lives in a JSON-aware context.
    return false;
}

void assertWebChannel(const std::string& input) {
    if (input != "web") {
        throw std::invalid_argument("Web channel must be 'web'");
    }
}

std::string normalizeE164(const std::string& number) {
    // Remove all non-digit characters then prepend '+'.
    std::string digits;
    digits.reserve(number.size());
    for (char c : number) {
        if (std::isdigit(static_cast<unsigned char>(c))) {
            digits += c;
        } else if (c == '+' && digits.empty()) {
            // leading '+' is fine, will be re-added
        }
    }
    if (digits.empty()) return number;
    return "+" + digits;
}

std::string toWhatsappJid(const std::string& e164) {
    // Strip leading '+'.
    const std::string digits = (e164.size() > 1 && e164.front() == '+')
                                   ? e164.substr(1)
                                   : e164;
    return digits + "@s.whatsapp.net";
}

} // namespace openclaw
