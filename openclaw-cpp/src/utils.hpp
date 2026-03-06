#pragma once
// openclaw-cpp/src/utils.hpp
// Mirrors src/utils.ts

#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>
#include <variant>

namespace openclaw {

// ── Path / filesystem utilities ───────────────────────────────────────────────

// Ensure the directory exists, creating it (and parents) if necessary.
// Mirrors ensureDir().
void ensureDir(const std::filesystem::path& dir);

// Returns true when a file or directory exists at the given path.
// Mirrors pathExists().
bool pathExists(const std::filesystem::path& path) noexcept;

// ── Numeric utilities ─────────────────────────────────────────────────────────

// Clamp `value` to [min, max].  Mirrors clampNumber() / clamp.
double clampNumber(double value, double min, double max) noexcept;
int    clampInt(int value, int min, int max) noexcept;

// ── String utilities ──────────────────────────────────────────────────────────

// Escape special regex characters in `value`.
// Mirrors escapeRegExp().
std::string escapeRegExp(std::string_view value);

// Safely parse JSON, returning std::nullopt on error.
// Mirrors safeParseJson<T>() — returns a raw JSON string of the parsed value
// (use nlohmann/json at the call site for typed deserialization).
std::optional<std::string> safeParseJsonRaw(const std::string& raw);

// Normalize a URL path to always start with '/'.
// Mirrors normalizePath().
std::string normalizePath(std::string_view p);

// ── Type guards ───────────────────────────────────────────────────────────────

// Returns true when `value` is a non-null, non-array object.
// Mirrors isRecord() / isPlainObject().
bool isRecord(const void* value) noexcept;  // placeholder overload
// JSON-object variant:
// bool isRecord(const nlohmann::json& j) noexcept;  // defined in utils.cpp

// ── Channel helpers ───────────────────────────────────────────────────────────

using WebChannel = std::string;  // always "web"

// Throws std::invalid_argument when `input` != "web".
// Mirrors assertWebChannel().
void assertWebChannel(const std::string& input);

// ── Phone number utilities ────────────────────────────────────────────────────

// Normalize a phone number to E.164 format.
// Mirrors normalizeE164().
std::string normalizeE164(const std::string& number);

// Convert an E.164 number to a WhatsApp JID.
// Mirrors toWhatsappJid().
std::string toWhatsappJid(const std::string& e164);

} // namespace openclaw
