// openclaw-cpp/src/runtime.cpp
// Mirrors src/runtime.ts

#include "runtime.hpp"

#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <string>

namespace openclaw {

namespace {

RuntimeEnv buildDefaultRuntime() {
    RuntimeEnv rt;

    rt.log = [](const std::string& msg) {
        std::fprintf(stdout, "%s\n", msg.c_str());
        std::fflush(stdout);
    };

    rt.error = [](const std::string& msg) {
        std::fprintf(stderr, "%s\n", msg.c_str());
        std::fflush(stderr);
    };

    rt.exit = [](int code) {
        std::fflush(stdout);
        std::fflush(stderr);
        std::exit(code);
    };

    return rt;
}

} // anonymous namespace

const RuntimeEnv& defaultRuntime() {
    static const RuntimeEnv rt = buildDefaultRuntime();
    return rt;
}

RuntimeEnv createNonExitingRuntime() {
    RuntimeEnv rt;

    rt.log = [](const std::string& msg) {
        std::fprintf(stdout, "%s\n", msg.c_str());
        std::fflush(stdout);
    };

    rt.error = [](const std::string& msg) {
        std::fprintf(stderr, "%s\n", msg.c_str());
        std::fflush(stderr);
    };

    rt.exit = [](int code) {
        throw std::runtime_error("exit " + std::to_string(code));
    };

    return rt;
}

} // namespace openclaw
