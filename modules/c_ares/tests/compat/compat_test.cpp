// compat.c-ares through its headers: the resolver library is linked and called, with no network.
#include <ares.h>

#include <cstring>
#include <string_view>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest c_ares_compat_linked{"the library is linked", tag{"compat"}, [] {
    expect(eq(ares_library_init(ARES_LIB_INIT_ALL), static_cast<int>(ARES_SUCCESS)));

    int version = 0;
    expect(eq(std::string_view{ares_version(&version)}, std::string_view{ARES_VERSION_STR}));
    expect(eq(version, static_cast<int>(ARES_VERSION)));

    ares_channel_t* channel = nullptr;
    expect(fatal(eq(ares_init_options(&channel, nullptr, 0), static_cast<int>(ARES_SUCCESS))));
    expect(eq(ares_set_servers_csv(channel, "192.0.2.1"), static_cast<int>(ARES_SUCCESS)));
    char* servers = ares_get_servers_csv(channel);
    expect(fatal(ne(servers, nullptr)));
    expect(contains(std::string_view{servers}, "192.0.2.1"));
    ares_free_string(servers);
    ares_destroy(channel);
    ares_library_cleanup();
}};
