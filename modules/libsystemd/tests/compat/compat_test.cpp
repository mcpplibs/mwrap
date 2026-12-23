// compat.libsystemd through its headers.
#include <systemd/sd-daemon.h>
#include <systemd/sd-event.h>
#include <systemd/sd-id128.h>

#include <string_view>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest headers{"the library links and answers", tag{"compat"}, [] {
    sd_id128_t id{};
    expect(fatal(sd_id128_randomize(&id) >= 0));
    char text[SD_ID128_STRING_MAX];
    expect(eq(std::string_view(sd_id128_to_string(id, text)).size(), std::size_t{32}));
    expect(sd_id128_equal(id, id) != 0);
    sd_event* event = nullptr;
    expect(fatal(sd_event_new(&event) >= 0));
    expect(sd_event_get_fd(event) >= 0);
    sd_event_unref(event);
    expect(sd_booted() >= 0);
}};
