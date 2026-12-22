#include <nghttp2/nghttp2.h>

import std;
import mcpplibs.mwrap.nghttp2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <nghttp2/nghttp2.h> and module name the same entities", tag{"header mix"}, [] {
    const nghttp2_info* info = nghttp2_version(0);
    expect(fatal(ne(info, static_cast<const nghttp2_info*>(nullptr))));
    expect(eq(std::string_view{info->version_str}, std::string_view{NGHTTP2_VERSION}));
    expect(nghttp2_is_fatal(NGHTTP2_ERR_NOMEM) != 0);
    expect(nghttp2_is_fatal(NGHTTP2_ERR_PROTO) == 0);
}};
