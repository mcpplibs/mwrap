// compat.acl through its headers: the patched header compiles, and ACL's header-only API is usable.
#include <acl/core/compressed_tracks_version.h>
#include <acl/compression/compress.h>
#include <rtm/quatf.h>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"the headers compile and the API is usable", tag{"compat"}, [] {
    expect(eq(static_cast<int>(acl::compressed_tracks_version16::latest), static_cast<int>(acl::compressed_tracks_version16::v02_01_00)));
    const acl::compression_settings settings = acl::get_default_compression_settings();
    expect(eq(settings.error_metric, nullptr));
    expect(near(rtm::vector_get_x(rtm::vector_set(3.0f, 4.0f, 5.0f)), 3.0f, 1e-6f));
}};
