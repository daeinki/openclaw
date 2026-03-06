#pragma once
// openclaw-cpp/src/infra/is-main.hpp
// Mirrors src/infra/is-main.ts

#include <optional>
#include <string>
#include <vector>

namespace openclaw::infra {

struct WrapperEntryPair {
    std::string wrapperBasename;
    std::string entryBasename;
};

struct IsMainModuleOptions {
    std::string currentFile;                        // __FILE__ or argv[0] of the module
    std::vector<std::string> argv;                  // process argv (default: from main())
    std::vector<WrapperEntryPair> wrapperEntryPairs; // optional wrapper→entry mappings
};

// Returns true when `currentFile` is the entry-point being executed.
// Mirrors isMainModule() in src/infra/is-main.ts.
bool isMainModule(const IsMainModuleOptions& opts);

// Global argv store — call once from main() before using isMainModule.
void setProcessArgv(int argc, char** argv);
const std::vector<std::string>& getProcessArgv();

} // namespace openclaw::infra
