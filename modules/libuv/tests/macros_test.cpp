#include <mwrap/libuv/macros.hpp>

import std;
import mcpplibs.mwrap.libuv;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::libuv::macros;

static_assert(UV_VERSION_MAJOR == 1);
static_assert(UV_VERSION_MINOR == 53);
static_assert(UV_VERSION_PATCH == 0);
static_assert(UV_VERSION_IS_RELEASE == 1);
static_assert(UV_FS_COPYFILE_EXCL == 1);
static_assert(UV_MAXHOSTNAMESIZE > 0);
static_assert(UV_IF_NAMESIZE > 0);

UTest libuv_macros_and_xmacros{"value constants and X-macros work without <uv.h>", tag{"macros"}, [] {
    expect(eq(std::string_view{UV_VERSION_SUFFIX}, std::string_view{""}));
    expect(std::isinf(UV_FS_UTIME_NOW));
    expect(std::isnan(UV_FS_UTIME_OMIT));

    int errno_count = 0;
#define COUNT_ERRNO(code, msg) expect(eq(std::string_view{uv_err_name(UV_##code)}, std::string_view{#code})); ++errno_count;
    UV_ERRNO_MAP(COUNT_ERRNO)
#undef COUNT_ERRNO
    expect(gt(errno_count, 50));

    int handle_count = 0;
#define COUNT_HANDLE(uc, lc) ++handle_count;
    UV_HANDLE_TYPE_MAP(COUNT_HANDLE)
#undef COUNT_HANDLE
    expect(eq(handle_count, 16));

    int req_count = 0;
#define COUNT_REQ(uc, lc) ++req_count;
    UV_REQ_TYPE_MAP(COUNT_REQ)
#undef COUNT_REQ
    expect(eq(req_count, 10));
}};
