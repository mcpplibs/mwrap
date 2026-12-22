#include <spng.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.libspng reports version 0.7.4", tag{"compat"}, [] {
    expect(eq(std::string_view{spng_version_string()}, std::string_view{"0.7.4"}));
    spng_ctx* ctx = spng_ctx_new(0);
    expect(ctx != nullptr);
    spng_ctx_free(ctx);
}};
