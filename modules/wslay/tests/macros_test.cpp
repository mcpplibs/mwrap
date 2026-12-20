// The mapped macros under mcpplibs::mwrap::wslay::macros: the version, the RSV bits and the bit tests as functions.
#include <cstdint>
#include <string_view>
import mcpplibs.mwrap.wslay;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace macros = mcpplibs::mwrap::wslay::macros;

static_assert(std::string_view{macros::WSLAY_VERSION} == "1.1.1");
static_assert(macros::WSLAY_RSV_NONE == 0 && macros::WSLAY_RSV1_BIT == 4 && macros::WSLAY_RSV2_BIT == 2 && macros::WSLAY_RSV3_BIT == 1);
static_assert(macros::wslay_is_ctrl_frame(WSLAY_PING) == 1 && macros::wslay_is_ctrl_frame(WSLAY_CONNECTION_CLOSE) == 1);
static_assert(macros::wslay_is_ctrl_frame(WSLAY_TEXT_FRAME) == 0 && macros::wslay_is_ctrl_frame(WSLAY_CONTINUATION_FRAME) == 0);

UTest test_macros{"the wslay macros", tag{"macros"}, [] {
    const std::uint8_t rsv = macros::WSLAY_RSV1_BIT | macros::WSLAY_RSV3_BIT;
    expect(eq(macros::wslay_get_rsv1(rsv), 1));
    expect(eq(macros::wslay_get_rsv2(rsv), 0));
    expect(eq(macros::wslay_get_rsv3(rsv), 1));
    std::uint8_t opcode = WSLAY_PONG;
    expect(eq(macros::wslay_is_ctrl_frame(opcode++), 1));  // the argument is read once
    expect(eq(opcode, static_cast<std::uint8_t>(WSLAY_PONG + 1)));
}};
