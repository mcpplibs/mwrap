import std;
import mcpplibs.mwrap.nghttp2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::nghttp2::macros;

static_assert(NGHTTP2_PROTO_VERSION_ID_LEN == 2);
static_assert(NGHTTP2_CLEARTEXT_PROTO_VERSION_ID_LEN == 3);
static_assert(NGHTTP2_CLIENT_MAGIC_LEN == 24);
static_assert(NGHTTP2_INITIAL_WINDOW_SIZE == 65535);
static_assert(NGHTTP2_DEFAULT_WEIGHT == 16);
static_assert(NGHTTP2_VERSION_AGE == 1);

UTest nghttp2_macros_values{"NGHTTP2_* constants are exported by mcpplibs.mwrap.nghttp2.macros", tag{"macros"}, [] {
    expect(eq(std::string_view{NGHTTP2_VERSION}, std::string_view{"1.71.0"}));
    expect(eq(std::string_view{NGHTTP2_CLIENT_MAGIC}, std::string_view{"PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n"}));
    expect(eq(std::string_view{NGHTTP2_PROTO_ALPN, NGHTTP2_PROTO_ALPN_LEN}, std::string_view{"\x02h2", 3}));
    expect(eq(NGHTTP2_MAX_WINDOW_SIZE, 2147483647));
}};
