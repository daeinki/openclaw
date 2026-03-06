// openclaw-cpp/src/logger.cpp
// Mirrors src/logger.ts

#include "logger.hpp"
#include "globals.hpp"
#include "runtime.hpp"

#include <cstdio>
#include <string>

namespace openclaw {

namespace {

void writeLog(const std::string& level,
              const std::string& message,
              const RuntimeEnv* runtime) {
    const auto& rt = runtime ? *runtime : defaultRuntime();
    std::string prefix;
    if (level == "warn")  prefix = warn("[warn] ");
    else if (level == "error") prefix = danger("[error] ");
    else if (level == "debug") prefix = themeMuted("[debug] ");
    else prefix = info("[info] ");

    if (level == "error" || level == "warn") {
        rt.error(prefix + message);
    } else {
        rt.log(prefix + message);
    }
}

} // anonymous namespace

void logInfo(const std::string& message, const RuntimeEnv* runtime) {
    writeLog("info", message, runtime);
}

void logWarn(const std::string& message, const RuntimeEnv* runtime) {
    writeLog("warn", message, runtime);
}

void logError(const std::string& message, const RuntimeEnv* runtime) {
    writeLog("error", message, runtime);
}

void logDebug(const std::string& message, const RuntimeEnv* runtime) {
    if (!shouldLogVerbose()) return;
    writeLog("debug", message, runtime);
}

} // namespace openclaw
