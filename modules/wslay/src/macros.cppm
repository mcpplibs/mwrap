// mcpplibs.mwrap.wslay.macros — the macros of <wslay/wslay.h> and <wslay/wslayver.h>, under their original names in
// mcpplibs::mwrap::wslay::macros (a named module cannot export a macro): the version and the RSV bits as constants,
// the four bit tests as constexpr functions (each argument evaluated once, as the macros evaluate it).
module;
#include <wslay/wslay.h>
#include <wslay/wslayver.h>

namespace mwrap_wslay_capture {
inline constexpr auto value_WSLAY_RSV1_BIT = (WSLAY_RSV1_BIT);
inline constexpr auto value_WSLAY_RSV2_BIT = (WSLAY_RSV2_BIT);
inline constexpr auto value_WSLAY_RSV3_BIT = (WSLAY_RSV3_BIT);
inline constexpr auto value_WSLAY_RSV_NONE = (WSLAY_RSV_NONE);
inline constexpr auto value_WSLAY_VERSION = (WSLAY_VERSION);
}  // namespace mwrap_wslay_capture

#undef WSLAY_RSV1_BIT
#undef WSLAY_RSV2_BIT
#undef WSLAY_RSV3_BIT
#undef WSLAY_RSV_NONE
#undef WSLAY_VERSION
#undef wslay_is_ctrl_frame
#undef wslay_get_rsv1
#undef wslay_get_rsv2
#undef wslay_get_rsv3

export module mcpplibs.mwrap.wslay.macros;

export namespace mcpplibs::mwrap::wslay::macros {
inline constexpr auto WSLAY_RSV1_BIT = mwrap_wslay_capture::value_WSLAY_RSV1_BIT;
inline constexpr auto WSLAY_RSV2_BIT = mwrap_wslay_capture::value_WSLAY_RSV2_BIT;
inline constexpr auto WSLAY_RSV3_BIT = mwrap_wslay_capture::value_WSLAY_RSV3_BIT;
inline constexpr auto WSLAY_RSV_NONE = mwrap_wslay_capture::value_WSLAY_RSV_NONE;
inline constexpr auto WSLAY_VERSION = mwrap_wslay_capture::value_WSLAY_VERSION;


// wslay_is_ctrl_frame(opcode): whether an opcode is a control frame's (close, ping, pong).
constexpr int wslay_is_ctrl_frame(uint8_t opcode) noexcept { return (opcode >> 3) & 1; }
// wslay_get_rsv1/2/3(rsv): one bit of a frame's RSV bits as wslay packs them (WSLAY_RSV1_BIT, ...).
constexpr int wslay_get_rsv1(uint8_t rsv) noexcept { return (rsv >> 2) & 1; }
constexpr int wslay_get_rsv2(uint8_t rsv) noexcept { return (rsv >> 1) & 1; }
constexpr int wslay_get_rsv3(uint8_t rsv) noexcept { return rsv & 1; }
}  // namespace mcpplibs::mwrap::wslay::macros
