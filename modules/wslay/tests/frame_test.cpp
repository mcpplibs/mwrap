// The frame API through the module: RFC 6455's own examples (section 5.7) sent and received byte for byte.
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string_view>
#include <vector>
import mcpplibs.mwrap.wslay;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

// The wire: what was sent, and what is left to receive.
struct Wire {
    std::vector<std::uint8_t> sent;
    std::vector<std::uint8_t> incoming;
    std::size_t read = 0;
};

wslay_frame_callbacks callbacks() {
    return {
        [](const std::uint8_t* data, std::size_t length, int, void* user) -> std::ptrdiff_t {
            auto& wire = *static_cast<Wire*>(user);
            wire.sent.insert(wire.sent.end(), data, data + length);
            return static_cast<std::ptrdiff_t>(length);
        },
        [](std::uint8_t* buffer, std::size_t length, int, void* user) -> std::ptrdiff_t {
            auto& wire = *static_cast<Wire*>(user);
            const std::size_t count = std::min(length, wire.incoming.size() - wire.read);
            if (count == 0) return WSLAY_ERR_WANT_READ;
            std::memcpy(buffer, wire.incoming.data() + wire.read, count);
            wire.read += count;
            return static_cast<std::ptrdiff_t>(count);
        },
        // The mask key of RFC 6455's example: 37 fa 21 3d.
        [](std::uint8_t* buffer, std::size_t length, void*) -> int {
            constexpr std::array<std::uint8_t, 4> key{0x37, 0xfa, 0x21, 0x3d};
            for (std::size_t at = 0; at < length; ++at) buffer[at] = key[at % 4];
            return 0;
        },
    };
}

}  // namespace

UTest test_frame_send{"a masked text frame is RFC 6455's example, byte for byte", tag{"frame"}, [] {
    Wire wire;
    const wslay_frame_callbacks frame_callbacks = callbacks();
    wslay_frame_context_ptr context = nullptr;
    expect(fatal(eq(wslay_frame_context_init(&context, &frame_callbacks, &wire), 0)));
    constexpr std::string_view hello = "Hello";
    wslay_frame_iocb frame{};
    frame.fin = 1;
    frame.opcode = WSLAY_TEXT_FRAME;
    frame.mask = 1;
    frame.payload_length = hello.size();
    frame.data = reinterpret_cast<const std::uint8_t*>(hello.data());
    frame.data_length = hello.size();
    expect(eq(wslay_frame_send(context, &frame), static_cast<std::ptrdiff_t>(hello.size())));
    const std::vector<std::uint8_t> expected{0x81, 0x85, 0x37, 0xfa, 0x21, 0x3d, 0x7f, 0x9f, 0x4d, 0x51, 0x58};
    expect(wire.sent == expected);
    wslay_frame_context_free(context);
}};

UTest test_frame_recv{"an unmasked text frame and a 256-byte binary frame are read back", tag{"frame"}, [] {
    Wire wire;
    wire.incoming = {0x81, 0x05, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x82, 0x7e, 0x01, 0x00};
    for (int at = 0; at < 256; ++at) wire.incoming.push_back(static_cast<std::uint8_t>(at));
    const wslay_frame_callbacks frame_callbacks = callbacks();
    wslay_frame_context_ptr context = nullptr;
    expect(fatal(eq(wslay_frame_context_init(&context, &frame_callbacks, &wire), 0)));

    wslay_frame_iocb frame{};
    expect(eq(wslay_frame_recv(context, &frame), std::ptrdiff_t{5}));
    expect(eq(frame.opcode, static_cast<std::uint8_t>(WSLAY_TEXT_FRAME)) && eq(frame.fin, std::uint8_t{1}) && eq(frame.mask, std::uint8_t{0}));
    expect(eq(std::string_view{reinterpret_cast<const char*>(frame.data), frame.data_length}, std::string_view{"Hello"}));

    std::size_t received = 0;
    for (std::ptrdiff_t got; (got = wslay_frame_recv(context, &frame)) > 0;) {
        expect(eq(frame.opcode, static_cast<std::uint8_t>(WSLAY_BINARY_FRAME)));
        expect(eq(frame.payload_length, std::uint64_t{256}));
        for (std::size_t at = 0; at < frame.data_length; ++at)
            expect(eq(frame.data[at], static_cast<std::uint8_t>(received + at)));
        received += frame.data_length;
    }
    expect(eq(received, std::size_t{256}));
    wslay_frame_context_free(context);
}};
