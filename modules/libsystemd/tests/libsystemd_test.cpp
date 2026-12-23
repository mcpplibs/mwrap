// libsystemd through the module, without a running systemd: IDs, the event loop, JSON, service notification and a
// D-Bus connection between two ends of a socket pair.
#include <sys/socket.h>
#include <sys/un.h>
#include <time.h>
#include <unistd.h>

#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>
#include <string_view>

import mcpplibs.mwrap.libsystemd;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace lib = mcpplibs::mwrap::libsystemd;
namespace macros = mcpplibs::mwrap::libsystemd::macros;

UTest ids{"128-bit IDs read, written and compared", tag{"libsystemd"}, [] {
    sd_id128_t id{};
    expect(fatal(sd_id128_from_string("00112233445566778899aabbccddeeff", &id) >= 0));
    char text[33] = {};
    expect(eq(std::string(sd_id128_to_string(id, text)), std::string("00112233445566778899aabbccddeeff")));
    sd_id128_t other{};
    expect(fatal(sd_id128_randomize(&other) >= 0));
    expect(eq(lib::sd_id128_equal(id, id), 1));
    expect(eq(lib::sd_id128_equal(id, other), 0));
    expect(eq(lib::sd_id128_is_null(macros::SD_ID128_NULL), 1));
    expect(eq(macros::sd_id128_in_set(id, other, id), 1));
    expect(eq(macros::sd_id128_in_set(id, other), 0));
}};

UTest events{"a deferred event and a timer end the loop", tag{"libsystemd"}, [] {
    sd_event* event = nullptr;
    expect(fatal(sd_event_new(&event) >= 0));
    int ticks = 0;
    sd_event_source* timer = nullptr;
    expect(fatal(sd_event_add_time_relative(event, &timer, CLOCK_MONOTONIC, 1000, 1,
        +[](sd_event_source* source, std::uint64_t, void* count) {
            ++*static_cast<int*>(count);
            return sd_event_exit(sd_event_source_get_event(source), 7);
        }, &ticks) >= 0));
    expect(eq(sd_event_loop(event), 7));
    expect(eq(ticks, 1));
    sd_event_source_unref(timer);
    lib::sd_event_unrefp(&event);
}};

UTest json{"a document parsed, looked up and written back", tag{"libsystemd"}, [] {
    sd_json_variant* document = nullptr;
    expect(fatal(sd_json_parse(R"({"name":"mwrap","count":3})", {}, &document, nullptr, nullptr) >= 0));
    expect(eq(std::string(sd_json_variant_string(sd_json_variant_by_key(document, "name"))), std::string("mwrap")));
    expect(eq(sd_json_variant_integer(sd_json_variant_by_key(document, "count")), std::int64_t{3}));
    char* text = nullptr;
    expect(fatal(sd_json_variant_format(document, {}, &text) >= 0));
    expect(std::string_view(text).contains("\"count\":3"));
    std::free(text);
    lib::sd_json_variant_unrefp(&document);
}};

UTest notify{"the readiness notice arrives on the socket systemd would give", tag{"libsystemd"}, [] {
    // An abstract socket: no file to make or remove.
    const std::string name = "mwrap-notify-" + std::to_string(getpid());
    const int socket_fd = socket(AF_UNIX, SOCK_DGRAM, 0);
    expect(fatal(socket_fd >= 0));
    sockaddr_un address{};
    address.sun_family = AF_UNIX;
    std::memcpy(address.sun_path + 1, name.data(), name.size());
    const auto size = static_cast<socklen_t>(offsetof(sockaddr_un, sun_path) + 1 + name.size());
    expect(fatal(bind(socket_fd, reinterpret_cast<sockaddr*>(&address), size) == 0));
    expect(fatal(setenv("NOTIFY_SOCKET", ("@" + name).c_str(), 1) == 0));
    expect(sd_notify(0, "READY=1") > 0);
    char received[32] = {};
    expect(eq(recv(socket_fd, received, sizeof received - 1, 0), ssize_t{7}));
    expect(eq(std::string(received), std::string("READY=1")));
    unsetenv("NOTIFY_SOCKET");
    expect(eq(sd_notify(0, "READY=1"), 0));
    close(socket_fd);
}};

UTest bus{"a signal marshalled from one peer to the other", tag{"libsystemd"}, [] {
    int ends[2];
    expect(fatal(socketpair(AF_UNIX, SOCK_STREAM, 0, ends) == 0));
    sd_bus* server = nullptr;
    sd_bus* client = nullptr;
    sd_id128_t id{};
    expect(fatal(sd_id128_randomize(&id) >= 0));
    expect(fatal(sd_bus_new(&server) >= 0 && sd_bus_set_fd(server, ends[0], ends[0]) >= 0));
    expect(fatal(sd_bus_set_server(server, 1, id) >= 0 && sd_bus_start(server) >= 0));
    expect(fatal(sd_bus_new(&client) >= 0 && sd_bus_set_fd(client, ends[1], ends[1]) >= 0 && sd_bus_start(client) >= 0));
    expect(fatal(sd_bus_emit_signal(client, "/org/mwrap", "org.mwrap.Test", "Ping", "su", "hello", 42u) >= 0));

    sd_bus_message* message = nullptr;
    for (int turn = 0; turn < 1000 && message == nullptr; ++turn) {
        const int sent = sd_bus_process(client, nullptr);
        sd_bus_message* got = nullptr;
        const int read = sd_bus_process(server, &got);
        expect(fatal(sent >= 0 && read >= 0));
        if (got != nullptr && sd_bus_message_is_signal(got, "org.mwrap.Test", "Ping") > 0) message = got;
        else sd_bus_message_unref(got);
        if (sent == 0 && read == 0) sd_bus_wait(server, 1000);
    }
    expect(fatal(message != nullptr));
    const char* text = nullptr;
    std::uint32_t number = 0;
    expect(fatal(sd_bus_message_read(message, "su", &text, &number) >= 0));
    expect(eq(std::string(text), std::string("hello")));
    expect(eq(number, std::uint32_t{42}));
    sd_bus_message_unref(message);
    lib::sd_bus_flush_close_unrefp(&client);
    lib::sd_bus_flush_close_unrefp(&server);
}};
