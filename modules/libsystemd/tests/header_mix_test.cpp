// The headers' macros beside the module: an sd-bus object described by a vtable, and called over a socket pair.
#include <mwrap/libsystemd/macros.hpp>
#include <sys/socket.h>

#include <cstdint>

import mcpplibs.mwrap.libsystemd;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

int add(sd_bus_message* call, void*, sd_bus_error*) {
    std::int32_t a = 0, b = 0;
    const int r = sd_bus_message_read(call, "ii", &a, &b);
    return r < 0 ? r : sd_bus_reply_method_return(call, "i", a + b);
}

const sd_bus_vtable calculator[] = {
    SD_BUS_VTABLE_START(0),
    SD_BUS_METHOD("Add", "ii", "i", add, SD_BUS_VTABLE_UNPRIVILEGED),
    SD_BUS_VTABLE_END,
};

int answer(sd_bus_message* reply, void* out, sd_bus_error*) {
    return sd_bus_message_read(reply, "i", static_cast<std::int32_t*>(out));
}

}  // namespace

UTest mix{"a method of a vtable is called and answers", tag{"api"}, [] {
    int ends[2];
    expect(fatal(socketpair(AF_UNIX, SOCK_STREAM, 0, ends) == 0));
    sd_bus* server = nullptr;
    sd_bus* client = nullptr;
    const sd_id128_t id = SD_ID128_MAKE(00, 11, 22, 33, 44, 55, 66, 77, 88, 99, aa, bb, cc, dd, ee, ff);
    expect(fatal(sd_bus_new(&server) >= 0 && sd_bus_set_fd(server, ends[0], ends[0]) >= 0));
    expect(fatal(sd_bus_set_server(server, 1, id) >= 0 && sd_bus_start(server) >= 0));
    expect(fatal(sd_bus_add_object_vtable(server, nullptr, "/org/mwrap", "org.mwrap.Calculator", calculator,
                                          nullptr) >= 0));
    expect(fatal(sd_bus_new(&client) >= 0 && sd_bus_set_fd(client, ends[1], ends[1]) >= 0 && sd_bus_start(client) >= 0));
    std::int32_t sum = 0;
    expect(fatal(sd_bus_call_method_async(client, nullptr, nullptr, "/org/mwrap", "org.mwrap.Calculator", "Add",
                                          answer, &sum, "ii", 19, 23) >= 0));
    for (int turn = 0; turn < 1000 && sum == 0; ++turn) {
        const int a = sd_bus_process(client, nullptr);
        const int b = sd_bus_process(server, nullptr);
        expect(fatal(a >= 0 && b >= 0));
        if (a == 0 && b == 0) sd_bus_wait(client, 1000);
    }
    expect(eq(sum, std::int32_t{42}));
    sd_bus_flush_close_unref(client);
    sd_bus_flush_close_unref(server);

    sd_json_variant* document = nullptr;
    expect(fatal(sd_json_buildo(&document, SD_JSON_BUILD_PAIR_INTEGER("answer", 42)) >= 0));
    expect(eq(sd_json_variant_integer(sd_json_variant_by_key(document, "answer")), std::int64_t{42}));
    sd_json_variant_unref(document);
}};
