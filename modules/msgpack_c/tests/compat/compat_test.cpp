#include <msgpack.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.msgpack-c round trips an integer through its header", tag{"compat"}, [] {
    msgpack_sbuffer sbuf;
    msgpack_sbuffer_init(&sbuf);
    msgpack_packer pk;
    msgpack_packer_init(&pk, &sbuf, msgpack_sbuffer_write);
    expect(eq(msgpack_pack_int(&pk, 2026), 0));

    msgpack_unpacked result;
    msgpack_unpacked_init(&result);
    std::size_t off = 0;
    expect(eq(msgpack_unpack_next(&result, sbuf.data, sbuf.size, &off), MSGPACK_UNPACK_SUCCESS));
    expect(eq(result.data.type, MSGPACK_OBJECT_POSITIVE_INTEGER));
    expect(eq(result.data.via.u64, std::uint64_t{2026}));
    expect(eq(std::string_view{msgpack_version()}, std::string_view{MSGPACK_VERSION}));

    msgpack_unpacked_destroy(&result);
    msgpack_sbuffer_destroy(&sbuf);
}};
