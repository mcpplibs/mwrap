// ares_getaddrinfo() on a numeric host: the address is read from the text, so nothing leaves the machine, and the
// callback has run by the time the channel has no query left. The result list is upstream's own `struct ares_addrinfo`.
#include <string>
#include <string_view>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#endif

import mcpplibs.mwrap.c_ares;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::c_ares::macros;

namespace {

struct Result {
    bool called = false;
    int status = -1;
    std::string address;
    int family = 0;
    int port = 0;
};

void on_done(void* arg, int status, int /*timeouts*/, ares_addrinfo* info) {
    auto* result = static_cast<Result*>(arg);
    result->called = true;
    result->status = status;
    if (status == ARES_SUCCESS && info && info->nodes) {
        const ares_addrinfo_node* node = info->nodes;
        result->family = node->ai_family;
        char text[INET6_ADDRSTRLEN] = {};
        if (node->ai_family == AF_INET) {
            const auto* in = reinterpret_cast<const sockaddr_in*>(node->ai_addr);
            ares_inet_ntop(AF_INET, &in->sin_addr, text, sizeof text);
            result->port = ntohs(in->sin_port);
        } else if (node->ai_family == AF_INET6) {
            const auto* in = reinterpret_cast<const sockaddr_in6*>(node->ai_addr);
            ares_inet_ntop(AF_INET6, &in->sin6_addr, text, sizeof text);
            result->port = ntohs(in->sin6_port);
        }
        result->address = text;
    }
    if (info) ares_freeaddrinfo(info);
}

// Resolves a numeric host and drives the channel until its queries are done (a bounded number of rounds).
Result resolve(const char* host, const char* service, int family) {
    Result result;
    ares_channel_t* channel = nullptr;
    ares_options options{};
    options.tries = 1;
    if (ares_init_options(&channel, &options, macros::ARES_OPT_TRIES) != ARES_SUCCESS) return result;

    ares_addrinfo_hints hints{};
    hints.ai_family = family;
    hints.ai_flags = macros::ARES_AI_NUMERICHOST | macros::ARES_AI_NUMERICSERV;
    ares_getaddrinfo(channel, host, service, &hints, on_done, &result);
    for (int round = 0; round < 100 && ares_queue_active_queries(channel) > 0; ++round)
        ares_process_fd(channel, macros::ARES_SOCKET_BAD, macros::ARES_SOCKET_BAD);
    ares_destroy(channel);
    return result;
}

}  // namespace

UTest c_ares_getaddrinfo_v4_test{"getaddrinfo on a numeric IPv4 host", tag{"resolve"}, [] {
    ares_library_init(macros::ARES_LIB_INIT_ALL);
    const Result result = resolve("192.0.2.7", "8080", AF_INET);
    expect(fatal(result.called)) << "the callback ran";
    expect(eq(result.status, static_cast<int>(ARES_SUCCESS))) << ares_strerror(result.status);
    expect(eq(result.family, static_cast<int>(AF_INET)));
    expect(eq(result.address, std::string{"192.0.2.7"}));
    expect(eq(result.port, 8080));
    ares_library_cleanup();
}};

UTest c_ares_getaddrinfo_v6_test{"getaddrinfo on a numeric IPv6 host", tag{"resolve"}, [] {
    ares_library_init(macros::ARES_LIB_INIT_ALL);
    const Result result = resolve("2001:db8::7", "443", AF_INET6);
    expect(fatal(result.called)) << "the callback ran";
    expect(eq(result.status, static_cast<int>(ARES_SUCCESS))) << ares_strerror(result.status);
    expect(eq(result.family, static_cast<int>(AF_INET6)));
    expect(eq(result.address, std::string{"2001:db8::7"}));
    expect(eq(result.port, 443));
    ares_library_cleanup();
}};
