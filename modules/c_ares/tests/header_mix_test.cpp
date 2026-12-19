// The headers and the module in one translation unit: the same entities, so a channel made through one spelling is
// freed through the other.
#include <ares.h>
import std;
import mcpplibs.mwrap.c_ares;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest c_ares_header_mix_test{"the c-ares header mix", tag{"header mix"}, [] {
    ares_channel_t* channel = nullptr;
    const int made = ::ares_init_options(&channel, nullptr, 0);                      // the header's declaration
    const bool servers = ares_set_servers_csv(channel, "192.0.2.1") == ARES_SUCCESS;  // the module's
    ::ares_destroy(channel);
    const bool same = &::ares_destroy == &ares_destroy && &::ares_strerror == &ares_strerror;
    std::println("{}", made == ARES_SUCCESS && servers && same ? "header and module agree" : "FAIL");
    expect(made == ARES_SUCCESS && servers && same);
}};
