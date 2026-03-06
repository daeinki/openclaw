// openclaw-cpp/src/infra/ports.cpp
// Mirrors src/infra/ports.ts

#include "ports.hpp"

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <system_error>

#if defined(_WIN32)
#  include <winsock2.h>
#  include <ws2tcpip.h>
#  pragma comment(lib, "Ws2_32.lib")
#else
#  include <arpa/inet.h>
#  include <netinet/in.h>
#  include <sys/socket.h>
#  include <unistd.h>
#endif

namespace openclaw::infra {

namespace {

// Attempt to bind a TCP socket on 127.0.0.1:port.
// Returns true when the port is free, false when EADDRINUSE/WSAEADDRINUSE.
// Throws std::system_error for other errors.
bool tryBindPort(int port) {
#if defined(_WIN32)
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        throw std::system_error(WSAGetLastError(), std::system_category(), "socket");
    }
    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_port        = htons(static_cast<u_short>(port));
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    const int rc = ::bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    const int err = (rc == 0) ? 0 : WSAGetLastError();
    closesocket(sock);
    WSACleanup();
    if (rc == 0) return true;
    if (err == WSAEADDRINUSE) return false;
    throw std::system_error(err, std::system_category(), "bind");
#else
    const int sock = ::socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        throw std::system_error(errno, std::generic_category(), "socket");
    }
    // Allow immediate reuse so the check itself doesn't leave a lingering binding.
    const int optval = 1;
    ::setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_port        = htons(static_cast<uint16_t>(port));
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    const int rc  = ::bind(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr));
    const int err = errno;
    ::close(sock);

    if (rc == 0) return true;
    if (err == EADDRINUSE) return false;
    throw std::system_error(err, std::generic_category(), "bind");
#endif
    // Unreachable, but silences the -Wreturn-type warning on some compilers.
    return false;
}

// Run a shell command and capture stdout (up to 4 KiB).
std::string runShellCapture(const std::string& cmd) {
    std::string output;
#if !defined(_WIN32)
    FILE* pipe = ::popen(cmd.c_str(), "r");
    if (!pipe) return output;
    std::array<char, 256> buf{};
    while (std::fgets(buf.data(), static_cast<int>(buf.size()), pipe)) {
        output += buf.data();
        if (output.size() > 4096) break;
    }
    ::pclose(pipe);
#endif
    return output;
}

} // anonymous namespace

std::string describePortOwner(int port) {
#if defined(__linux__) || defined(__APPLE__)
    // Use lsof / ss to find the listening process.
    const std::string cmd = "lsof -nP -iTCP:" + std::to_string(port) +
                            " -sTCP:LISTEN 2>/dev/null | head -5";
    const auto result = runShellCapture(cmd);
    if (!result.empty()) return result;
#elif defined(_WIN32)
    const std::string cmd = "netstat -ano -p TCP 2>NUL | findstr /I \":" +
                            std::to_string(port) + " \"";
    const auto result = runShellCapture(cmd);
    if (!result.empty()) return result;
#endif
    return {};
}

void ensurePortAvailable(int port) {
    if (!tryBindPort(port)) {
        throw PortInUseError(port);
    }
}

[[noreturn]] void handlePortError(int port, const std::string& context, int exitCode) {
    std::fprintf(stderr,
                 "[openclaw] %s failed: port %d is already in use.\n",
                 context.c_str(), port);
    const auto owner = describePortOwner(port);
    if (!owner.empty()) {
        std::fprintf(stderr, "[openclaw] Port listener details:\n%s\n", owner.c_str());
    }
    std::exit(exitCode);
}

void forceFreePort(int port) noexcept {
    // Best-effort kill of the listening process.
    try {
#if !defined(_WIN32)
        const std::string cmd = "lsof -t -iTCP:" + std::to_string(port) +
                                " -sTCP:LISTEN 2>/dev/null | xargs -r kill -9 2>/dev/null || true";
        std::system(cmd.c_str()); // NOLINT(cert-env33-c)
#endif
    } catch (...) {}
}

} // namespace openclaw::infra
