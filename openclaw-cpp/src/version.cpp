// openclaw-cpp/src/version.cpp
// Mirrors src/version.ts

#include "version.hpp"

#include <algorithm>
#include <array>
#include <filesystem>
#include <fstream>
#include <optional>
#include <sstream>
#include <string>

// nlohmann/json is used when available; fall back to manual parsing otherwise.
#if __has_include(<nlohmann/json.hpp>)
#  include <nlohmann/json.hpp>
#  define OPENCLAW_HAVE_JSON 1
#endif

namespace openclaw {

namespace {

// Trim whitespace from both ends of a string.
std::string trim(std::string s) {
    const auto notSpace = [](unsigned char c) { return !std::isspace(c); };
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), notSpace));
    s.erase(std::find_if(s.rbegin(), s.rend(), notSpace).base(), s.end());
    return s;
}

// Return the first non-empty, non-whitespace value from the list.
template <typename... Strings>
std::optional<std::string> firstNonEmpty(Strings&&... values) {
    for (const auto& v : std::initializer_list<std::optional<std::string>>{std::forward<Strings>(values)...}) {
        if (v.has_value()) {
            auto trimmed = trim(v.value());
            if (!trimmed.empty()) {
                return trimmed;
            }
        }
    }
    return std::nullopt;
}

// Naive JSON field extractor — reads "key": "value" from JSON text.
// Only needed when nlohmann/json is not available.
#if !OPENCLAW_HAVE_JSON
std::optional<std::string> extractJsonStringField(const std::string& json,
                                                   const std::string& key) {
    const std::string needle = "\"" + key + "\"";
    auto pos = json.find(needle);
    if (pos == std::string::npos) return std::nullopt;
    pos += needle.size();
    // skip whitespace and colon
    while (pos < json.size() && (json[pos] == ' ' || json[pos] == '\t' || json[pos] == ':')) {
        ++pos;
    }
    if (pos >= json.size() || json[pos] != '"') return std::nullopt;
    ++pos; // skip opening quote
    auto end = json.find('"', pos);
    if (end == std::string::npos) return std::nullopt;
    return json.substr(pos, end - pos);
}
#endif // !OPENCLAW_HAVE_JSON

struct PackageInfo {
    std::optional<std::string> name;
    std::optional<std::string> version;
};

PackageInfo parsePackageJson(const std::filesystem::path& path) {
    std::ifstream file(path);
    if (!file.is_open()) return {};
    std::ostringstream ss;
    ss << file.rdbuf();
    const std::string contents = ss.str();

#if OPENCLAW_HAVE_JSON
    try {
        const auto j = nlohmann::json::parse(contents, nullptr, false);
        if (j.is_discarded()) return {};
        PackageInfo info;
        if (j.contains("name") && j["name"].is_string()) {
            info.name = j["name"].get<std::string>();
        }
        if (j.contains("version") && j["version"].is_string()) {
            info.version = j["version"].get<std::string>();
        }
        return info;
    } catch (...) {
        return {};
    }
#else
    PackageInfo info;
    info.name    = extractJsonStringField(contents, "name");
    info.version = extractJsonStringField(contents, "version");
    return info;
#endif
}

// Candidate relative paths for package.json (relative to the executable directory).
// (Used inline in readVersionFromPackageJson / readVersionFromBuildInfo.)

std::optional<std::string> readVersionFromJsonCandidates(
    const std::filesystem::path& base,
    const std::initializer_list<std::string_view> candidates,
    bool requirePackageName) {
    for (const auto& candidate : candidates) {
        try {
            const auto path = std::filesystem::weakly_canonical(base / candidate);
            if (!std::filesystem::exists(path)) continue;
            const auto info = parsePackageJson(path);
            if (!info.version.has_value() || info.version->empty()) continue;
            if (requirePackageName &&
                (!info.name.has_value() || trim(*info.name) != std::string(CORE_PACKAGE_NAME))) {
                continue;
            }
            return trim(*info.version);
        } catch (...) {
            // Ignore unreadable / malformed files.
        }
    }
    return std::nullopt;
}

// Cached version string (set by initVersion()).
std::string g_version;

} // anonymous namespace

// ── Public API ───────────────────────────────────────────────────────────────

std::optional<std::string> readVersionFromPackageJson(const std::string& executablePath) {
    const std::filesystem::path base = std::filesystem::path(executablePath).parent_path();
    const std::initializer_list<std::string_view> candidates = {
        "../package.json", "../../package.json", "../../../package.json", "./package.json"};
    return readVersionFromJsonCandidates(base, candidates, /*requirePackageName=*/true);
}

std::optional<std::string> readVersionFromBuildInfo(const std::string& executablePath) {
    const std::filesystem::path base = std::filesystem::path(executablePath).parent_path();
    const std::initializer_list<std::string_view> candidates = {
        "../build-info.json", "../../build-info.json", "./build-info.json"};
    return readVersionFromJsonCandidates(base, candidates, /*requirePackageName=*/false);
}

std::optional<std::string> resolveVersionFromExecutablePath(const std::string& executablePath) {
    if (auto v = readVersionFromPackageJson(executablePath)) return v;
    return readVersionFromBuildInfo(executablePath);
}

std::string resolveBinaryVersion(const ResolveBinaryVersionParams& params) {
    auto result = firstNonEmpty(
        params.injectedVersion,
        resolveVersionFromExecutablePath(params.executablePath),
        params.bundledVersion);
    if (result.has_value()) return *result;
    return params.fallback;
}

std::optional<std::string> resolveUsableRuntimeVersion(
    const std::optional<std::string>& version) {
    if (!version.has_value()) return std::nullopt;
    const auto trimmed = trim(*version);
    if (trimmed.empty() || trimmed == "0.0.0") return std::nullopt;
    return trimmed;
}

std::string resolveRuntimeServiceVersion(const std::string& fallback) {
    // Check environment variables in priority order (mirrors TS implementation).
    auto fromEnv = [](const char* name) -> std::optional<std::string> {
        const char* v = std::getenv(name);
        if (v && *v) return std::string(v);
        return std::nullopt;
    };

    const auto runtimeVersion = resolveUsableRuntimeVersion(
        g_version.empty() ? std::nullopt : std::make_optional(g_version));

    auto result = firstNonEmpty(
        fromEnv("OPENCLAW_VERSION"),
        runtimeVersion,
        fromEnv("OPENCLAW_SERVICE_VERSION"),
        fromEnv("npm_package_version"));

    return result.value_or(fallback);
}

const std::string& getVersion() {
    return g_version;
}

void initVersion(const std::string& executablePath,
                 const std::optional<std::string>& injectedVersion,
                 const std::optional<std::string>& bundledVersion) {
    // Allow OPENCLAW_BUNDLED_VERSION env var as bundled version source.
    std::optional<std::string> bundled = bundledVersion;
    if (!bundled.has_value()) {
        const char* env = std::getenv("OPENCLAW_BUNDLED_VERSION");
        if (env && *env) bundled = std::string(env);
    }

    g_version = resolveBinaryVersion({
        .executablePath  = executablePath,
        .injectedVersion = injectedVersion,
        .bundledVersion  = bundled,
    });
}

} // namespace openclaw
