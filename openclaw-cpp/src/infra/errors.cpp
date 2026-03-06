// openclaw-cpp/src/infra/errors.cpp
// Mirrors src/infra/errors.ts

#include "errors.hpp"

#include <cerrno>
#include <cstring>
#include <sstream>
#include <system_error>
#include <typeinfo>

namespace openclaw::infra {

std::optional<std::string> extractErrorCode(const std::exception_ptr& ep) {
    if (!ep) return std::nullopt;
    try {
        std::rethrow_exception(ep);
    } catch (const std::system_error& e) {
        return std::to_string(e.code().value());
    } catch (...) {}
    return std::nullopt;
}

std::string readErrorName(const std::exception_ptr& ep) {
    if (!ep) return "";
    try {
        std::rethrow_exception(ep);
    } catch (const std::exception& e) {
        return typeid(e).name();
    } catch (...) {}
    return "";
}

std::string formatUncaughtError(const std::exception_ptr& ep) {
    if (!ep) return "(null exception)";
    try {
        std::rethrow_exception(ep);
    } catch (const std::exception& e) {
        return formatUncaughtError(e);
    } catch (...) {
        return "(unknown exception)";
    }
}

std::string formatUncaughtError(const std::exception& e) {
    std::ostringstream oss;
    oss << typeid(e).name() << ": " << e.what();
    return oss.str();
}

ErrnoException ErrnoException::fromCurrentErrno(const std::string& context) {
    return ErrnoException(errno, context);
}

bool isErrnoException(const std::exception_ptr& ep) noexcept {
    if (!ep) return false;
    try {
        std::rethrow_exception(ep);
    } catch (const ErrnoException&) {
        return true;
    } catch (const std::system_error&) {
        return true;
    } catch (...) {}
    return false;
}

bool isErrnoException(const std::exception& e) noexcept {
    return dynamic_cast<const ErrnoException*>(&e) != nullptr ||
           dynamic_cast<const std::system_error*>(&e) != nullptr;
}

std::vector<std::exception_ptr> collectErrorChain(const std::exception_ptr& ep) {
    std::vector<std::exception_ptr> chain;
    if (!ep) return chain;
    chain.push_back(ep);
    // Walk nested_exception chain.
    try {
        std::rethrow_exception(ep);
    } catch (const std::nested_exception& nested) {
        const auto inner = nested.nested_ptr();
        if (inner) {
            auto rest = collectErrorChain(inner);
            chain.insert(chain.end(), rest.begin(), rest.end());
        }
    } catch (...) {}
    return chain;
}

} // namespace openclaw::infra
