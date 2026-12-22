#include <uv.h>

import std;
import mcpplibs.mwrap.libuv;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <uv.h> and module name the same entities", tag{"header mix"}, [] {
    expect(eq(uv_version(), static_cast<unsigned int>(UV_VERSION_HEX)));
    expect(eq(std::string_view{uv_version_string()}, std::string_view{"1.53.0"}));
    expect(eq(std::string_view{uv_handle_type_name(UV_TIMER)}, std::string_view{"timer"}));
}};
