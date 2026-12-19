// The library as a program meets it, with no network: initialisation, a channel and its server list, the text
// forms of addresses, the error strings and the version.
#include <cstring>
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

// The library is initialised once for the whole test run: ares_library_init counts, ares_library_cleanup undoes one.
struct Library {
    Library() { status = ares_library_init(macros::ARES_LIB_INIT_ALL); }
    ~Library() { ares_library_cleanup(); }
    int status;
};

// A channel that never needs the network: the servers are set by hand, and nothing is sent to them.
struct Channel {
    explicit Channel() {
        ares_options options{};
        options.tries = 1;
        status = ares_init_options(&channel, &options, macros::ARES_OPT_TRIES);
    }
    ~Channel() { if (channel) ares_destroy(channel); }
    ares_channel_t* channel = nullptr;
    int status = 0;
};

}  // namespace

UTest c_ares_version_test{"the version", tag{"api"}, [] {
    int number = 0;
    const char* text = ares_version(&number);
    expect(eq(std::string_view{text}, std::string_view{macros::ARES_VERSION_STR}));
    expect(eq(number, macros::ARES_VERSION));
    expect(eq(std::string_view{macros::ARES_VERSION_STR}, "1.34.9"));
}};

UTest c_ares_init_test{"initialisation and a channel", tag{"api"}, [] {
    Library library;
    expect(fatal(eq(library.status, static_cast<int>(ARES_SUCCESS)))) << "ares_library_init";
    expect(eq(ares_library_initialized(), static_cast<int>(ARES_SUCCESS)));

    Channel channel;
    expect(fatal(eq(channel.status, static_cast<int>(ARES_SUCCESS)))) << "ares_init_options";
    expect(fatal(ne(channel.channel, nullptr)));
    expect(eq(static_cast<int>(ares_queue_active_queries(channel.channel)), 0));
}};

UTest c_ares_servers_test{"the server list: set, read back, refuse junk", tag{"api"}, [] {
    Library library;
    Channel channel;
    expect(fatal(eq(channel.status, static_cast<int>(ARES_SUCCESS))));

    // A round trip through the parser and the printer, an IPv4 and an IPv6 server, one with a port.
    expect(eq(ares_set_servers_csv(channel.channel, "192.0.2.1,[2001:db8::1]:5353"), static_cast<int>(ARES_SUCCESS)));
    char* servers = ares_get_servers_csv(channel.channel);
    expect(fatal(ne(servers, nullptr)));
    const std::string_view text{servers};
    expect(contains(text, "192.0.2.1")) << text;
    expect(contains(text, "2001:db8::1")) << text;
    expect(contains(text, "5353")) << text;
    ares_free_string(servers);

    // Malformed input is refused, and the list stays what it was.
    expect(ne(ares_set_servers_csv(channel.channel, "999.1.1.1"), static_cast<int>(ARES_SUCCESS)));
    char* again = ares_get_servers_csv(channel.channel);
    expect(fatal(ne(again, nullptr)));
    expect(contains(std::string_view{again}, "192.0.2.1"));
    ares_free_string(again);
}};

UTest c_ares_addresses_test{"the text forms of addresses", tag{"api"}, [] {
    unsigned char v4[4] = {};
    expect(eq(ares_inet_pton(AF_INET, "192.0.2.33", v4), 1));
    expect(eq(static_cast<int>(v4[0]), 192));
    expect(eq(static_cast<int>(v4[3]), 33));
    char text[64] = {};
    expect(fatal(ne(ares_inet_ntop(AF_INET, v4, text, sizeof text), nullptr)));
    expect(eq(std::string_view{text}, "192.0.2.33"));

    unsigned char v6[16] = {};
    expect(eq(ares_inet_pton(AF_INET6, "2001:db8::1", v6), 1));
    expect(eq(static_cast<int>(v6[0]), 0x20));
    expect(eq(static_cast<int>(v6[15]), 1));
    expect(fatal(ne(ares_inet_ntop(AF_INET6, v6, text, sizeof text), nullptr)));
    expect(eq(std::string_view{text}, "2001:db8::1"));

    // Junk is refused (0), not read as something near it.
    expect(eq(ares_inet_pton(AF_INET, "999.1.1.1", v4), 0));
    expect(eq(ares_inet_pton(AF_INET6, "not an address", v6), 0));
}};

UTest c_ares_strerror_test{"the error strings", tag{"api"}, [] {
    expect(eq(std::string_view{ares_strerror(ARES_SUCCESS)}, "Successful completion"));
    expect(ne(std::string_view{ares_strerror(ARES_ENOTFOUND)}, std::string_view{ares_strerror(ARES_ENOMEM)}));
    expect(ne(std::string_view{ares_strerror(ARES_EBADSTR)}, std::string_view{}));
}};
