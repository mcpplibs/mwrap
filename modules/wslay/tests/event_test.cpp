// The event API through the module: a client and a server joined by two byte queues in memory — messages both ways
// (text, a binary one past 125 bytes, a ping answered by a pong) and the closing handshake with its status code.
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <deque>
#include <string>
#include <vector>
import mcpplibs.mwrap.wslay;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

// One side of the connection: the queue it reads from, the one it writes to, what it received.
struct Side {
    std::deque<std::uint8_t>* in = nullptr;
    std::deque<std::uint8_t>* out = nullptr;
    std::vector<std::string> texts;
    std::vector<std::vector<std::uint8_t>> binaries;
    int pongs = 0;
    std::uint16_t close_code = 0;
};

wslay_event_callbacks callbacks() {
    wslay_event_callbacks callbacks{};
    callbacks.recv_callback = [](wslay_event_context_ptr context, std::uint8_t* buffer, std::size_t length, int, void* user) -> std::ptrdiff_t {
        auto& side = *static_cast<Side*>(user);
        if (side.in->empty()) {
            wslay_event_set_error(context, WSLAY_ERR_WOULDBLOCK);
            return -1;
        }
        const std::size_t count = std::min(length, side.in->size());
        std::copy_n(side.in->begin(), count, buffer);
        side.in->erase(side.in->begin(), side.in->begin() + static_cast<std::ptrdiff_t>(count));
        return static_cast<std::ptrdiff_t>(count);
    };
    callbacks.send_callback = [](wslay_event_context_ptr, const std::uint8_t* data, std::size_t length, int, void* user) -> std::ptrdiff_t {
        auto& side = *static_cast<Side*>(user);
        side.out->insert(side.out->end(), data, data + length);
        return static_cast<std::ptrdiff_t>(length);
    };
    callbacks.genmask_callback = [](wslay_event_context_ptr, std::uint8_t* buffer, std::size_t length, void*) -> int {
        for (std::size_t at = 0; at < length; ++at) buffer[at] = static_cast<std::uint8_t>(0x5a + at);
        return 0;
    };
    callbacks.on_msg_recv_callback = [](wslay_event_context_ptr, const wslay_event_on_msg_recv_arg* message, void* user) {
        auto& side = *static_cast<Side*>(user);
        if (message->opcode == WSLAY_TEXT_FRAME) side.texts.emplace_back(reinterpret_cast<const char*>(message->msg), message->msg_length);
        else if (message->opcode == WSLAY_BINARY_FRAME) side.binaries.emplace_back(message->msg, message->msg + message->msg_length);
        else if (message->opcode == WSLAY_PONG) ++side.pongs;
        else if (message->opcode == WSLAY_CONNECTION_CLOSE) side.close_code = message->status_code;
    };
    return callbacks;
}

int queue(wslay_event_context_ptr context, std::uint8_t opcode, const void* data, std::size_t length) {
    wslay_event_msg message{opcode, static_cast<const std::uint8_t*>(data), length};
    return wslay_event_queue_msg(context, &message);
}

}  // namespace

UTest test_event_pair{"a client and a server exchange messages and close", tag{"event"}, [] {
    std::deque<std::uint8_t> to_server, to_client;
    Side client_side{&to_client, &to_server}, server_side{&to_server, &to_client};
    const wslay_event_callbacks event_callbacks = callbacks();
    wslay_event_context_ptr client = nullptr, server = nullptr;
    expect(fatal(eq(wslay_event_context_client_init(&client, &event_callbacks, &client_side), 0)));
    expect(fatal(eq(wslay_event_context_server_init(&server, &event_callbacks, &server_side), 0)));

    const std::string text = "hello, server";
    std::vector<std::uint8_t> blob(300);
    for (std::size_t at = 0; at < blob.size(); ++at) blob[at] = static_cast<std::uint8_t>(at * 7);
    expect(eq(queue(client, WSLAY_TEXT_FRAME, text.data(), text.size()), 0));
    expect(eq(queue(client, WSLAY_BINARY_FRAME, blob.data(), blob.size()), 0));
    expect(eq(queue(client, WSLAY_PING, "?", 1), 0));
    expect(eq(wslay_event_get_queued_msg_count(client), std::size_t{3}));
    expect(eq(wslay_event_send(client), 0));
    expect(to_server.size() > text.size() + blob.size());

    expect(eq(wslay_event_recv(server), 0));
    expect(fatal(eq(server_side.texts.size(), std::size_t{1})));
    expect(eq(server_side.texts[0], text));
    expect(fatal(eq(server_side.binaries.size(), std::size_t{1})));
    expect(server_side.binaries[0] == blob);
    // The ping is answered with a pong, queued by the library.
    expect(wslay_event_want_write(server) != 0);
    expect(eq(wslay_event_send(server), 0));
    expect(eq(wslay_event_recv(client), 0));
    expect(eq(client_side.pongs, 1));

    // The closing handshake: the client's close, the server's answer with the same code.
    expect(eq(wslay_event_queue_close(client, WSLAY_CODE_NORMAL_CLOSURE, reinterpret_cast<const std::uint8_t*>("bye"), 3), 0));
    expect(eq(wslay_event_send(client), 0));
    expect(wslay_event_get_close_sent(client) != 0);
    expect(eq(wslay_event_recv(server), 0));
    expect(wslay_event_get_close_received(server) != 0);
    expect(eq(server_side.close_code, static_cast<std::uint16_t>(WSLAY_CODE_NORMAL_CLOSURE)));
    expect(eq(wslay_event_send(server), 0));
    expect(eq(wslay_event_recv(client), 0));
    expect(wslay_event_get_close_received(client) != 0);
    expect(eq(wslay_event_get_status_code_received(client), static_cast<std::uint16_t>(WSLAY_CODE_NORMAL_CLOSURE)));
    expect(!wslay_event_want_read(client) && !wslay_event_want_write(client));

    wslay_event_context_free(client);
    wslay_event_context_free(server);
}};

UTest test_event_protocol_error{"a frame a server must refuse (unmasked from a client) fails the connection", tag{"event"}, [] {
    std::deque<std::uint8_t> to_server{0x81, 0x02, 'h', 'i'}, to_client;
    Side server_side{&to_server, &to_client};
    const wslay_event_callbacks event_callbacks = callbacks();
    wslay_event_context_ptr server = nullptr;
    expect(fatal(eq(wslay_event_context_server_init(&server, &event_callbacks, &server_side), 0)));
    expect(eq(wslay_event_recv(server), 0));
    expect(server_side.texts.empty());
    // It answers with a close of code 1002, protocol error.
    expect(eq(wslay_event_send(server), 0));
    expect(fatal(to_client.size() >= 4));
    expect(eq(to_client[0], std::uint8_t{0x88}));
    expect(eq((static_cast<int>(to_client[2]) << 8) | to_client[3], static_cast<int>(WSLAY_CODE_PROTOCOL_ERROR)));
    wslay_event_context_free(server);
}};
