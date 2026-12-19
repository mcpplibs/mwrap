// The headers and the module in one translation unit: the same entities, so a channel made through one spelling is
// freed through the other. (On Windows ares_library_init() has to come first: it starts Winsock.)
#include <ares.h>
import std;
import mcpplibs.mwrap.c_ares;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest c_ares_header_mix_test{"the c-ares header mix", tag{"header mix"}, [] {
    const int initialised = ::ares_library_init(ARES_LIB_INIT_ALL);                      // the header's declaration
    ares_channel_t* channel = nullptr;
    const int made = initialised == ARES_SUCCESS ? ::ares_init_options(&channel, nullptr, 0) : initialised;
    const bool servers = made == ARES_SUCCESS && ares_set_servers_csv(channel, "192.0.2.1") == ARES_SUCCESS;  // the module's
    if (channel) ::ares_destroy(channel);
    ares_library_cleanup();
    const bool same = &::ares_destroy == &ares_destroy && &::ares_strerror == &ares_strerror;
    std::println("init {}, made {}, servers {}, same {}", initialised, made, servers, same);
    expect(eq(initialised, static_cast<int>(ARES_SUCCESS))) << ares_strerror(initialised);
    expect(eq(made, static_cast<int>(ARES_SUCCESS))) << ares_strerror(made);
    expect(servers);
    expect(same);
}};
