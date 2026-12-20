// compat.wslay through its header: the library is linked and called (ssize_t is declared by the header on every
// target, by the descriptor's shim on Windows).
#include <wslay/wslay.h>

#include <cstdint>
#include <vector>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_compat_linked{"the library is linked", tag{"compat"}, [] {
    std::vector<std::uint8_t> sent;
    wslay_event_callbacks callbacks{};
    callbacks.send_callback = [](wslay_event_context_ptr, const std::uint8_t* data, std::size_t length, int, void* user) -> ssize_t {
        auto& out = *static_cast<std::vector<std::uint8_t>*>(user);
        out.insert(out.end(), data, data + length);
        return static_cast<ssize_t>(length);
    };
    wslay_event_context_ptr context = nullptr;
    expect(eq(wslay_event_context_server_init(&context, &callbacks, &sent), 0));
    wslay_event_msg message{WSLAY_TEXT_FRAME, reinterpret_cast<const std::uint8_t*>("ok"), 2};
    expect(eq(wslay_event_queue_msg(context, &message), 0));
    expect(eq(wslay_event_send(context), 0));
    expect(sent == std::vector<std::uint8_t>{0x81, 0x02, 'o', 'k'});
    wslay_event_context_free(context);
}};
