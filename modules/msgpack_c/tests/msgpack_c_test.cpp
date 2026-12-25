#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>

import std;
import mcpplibs.mtest;
import mcpplibs.mwrap.msgpack_c;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::msgpack_c;
namespace mp = mcpplibs::mwrap::msgpack_c::macros;

static_assert(mp::MSGPACK_VERSION_MAJOR == 7);
static_assert(mp::MSGPACK_VERSION_MINOR == 0);
static_assert(mp::MSGPACK_VERSION_REVISION == 2);
static_assert(mp::MSGPACK_SBUFFER_INIT_SIZE == 8192);
static_assert(mp::MSGPACK_ZONE_CHUNK_SIZE == 8192);
static_assert(mp::MSGPACK_UNPACKER_INIT_BUFFER_SIZE == 64 * 1024);

UTest version_info{"version functions match header macros", tag{"version"}, [] {
    expect(eq(msgpack_version_major(), mp::MSGPACK_VERSION_MAJOR));
    expect(eq(msgpack_version_minor(), mp::MSGPACK_VERSION_MINOR));
    expect(eq(msgpack_version_revision(), mp::MSGPACK_VERSION_REVISION));
    expect(eq(std::string_view{msgpack_version()}, std::string_view{mp::MSGPACK_VERSION}));
}};

UTest pack_unpack_roundtrip{"sbuffer packs and unpack_next decodes nested array and map", tag{"roundtrip"}, [] {
    msgpack_sbuffer sbuf;
    msgpack_sbuffer_init(&sbuf);

    msgpack_packer pk;
    msgpack_packer_init(&pk, &sbuf, msgpack_sbuffer_write);

    expect(eq(msgpack_pack_array(&pk, 5), 0));
    expect(eq(msgpack_pack_nil(&pk), 0));
    expect(eq(msgpack_pack_true(&pk), 0));
    expect(eq(msgpack_pack_int64(&pk, -42), 0));
    expect(eq(msgpack_pack_double(&pk, 3.25), 0));
    expect(eq(msgpack_pack_map(&pk, 1), 0));
    expect(eq(msgpack_pack_str_with_body(&pk, "key", 3), 0));
    expect(eq(msgpack_pack_str_with_body(&pk, "mwrap", 5), 0));

    expect(gt(sbuf.size, 0uz));

    msgpack_unpacked result;
    msgpack_unpacked_init(&result);
    std::size_t off = 0;
    const msgpack_unpack_return ret = msgpack_unpack_next(&result, sbuf.data, sbuf.size, &off);
    expect(eq(ret, MSGPACK_UNPACK_SUCCESS));
    expect(eq(off, sbuf.size));

    const msgpack_object& root = result.data;
    expect(eq(root.type, MSGPACK_OBJECT_ARRAY));
    expect(fatal(root.via.array.size == 5u));
    expect(eq(root.via.array.ptr[0].type, MSGPACK_OBJECT_NIL));
    expect(eq(root.via.array.ptr[1].type, MSGPACK_OBJECT_BOOLEAN));
    expect(root.via.array.ptr[1].via.boolean);
    expect(eq(root.via.array.ptr[2].type, MSGPACK_OBJECT_NEGATIVE_INTEGER));
    expect(eq(root.via.array.ptr[2].via.i64, std::int64_t{-42}));
    expect(eq(root.via.array.ptr[3].type, MSGPACK_OBJECT_FLOAT64));
    expect(eq(root.via.array.ptr[3].via.f64, 3.25));

    const msgpack_object& map_obj = root.via.array.ptr[4];
    expect(eq(map_obj.type, MSGPACK_OBJECT_MAP));
    expect(fatal(map_obj.via.map.size == 1u));
    const msgpack_object_kv& kv = map_obj.via.map.ptr[0];
    expect(eq(kv.key.type, MSGPACK_OBJECT_STR));
    expect(eq(std::string_view{kv.key.via.str.ptr, kv.key.via.str.size}, std::string_view{"key"}));
    expect(eq(kv.val.type, MSGPACK_OBJECT_STR));
    expect(eq(std::string_view{kv.val.via.str.ptr, kv.val.via.str.size}, std::string_view{"mwrap"}));

    msgpack_unpacked_destroy(&result);
    msgpack_sbuffer_destroy(&sbuf);
}};

UTest streaming_unpacker{"streaming unpacker decodes multiple messages", tag{"streaming"}, [] {
    msgpack_sbuffer sbuf;
    msgpack_sbuffer_init(&sbuf);
    msgpack_packer pk;
    msgpack_packer_init(&pk, &sbuf, msgpack_sbuffer_write);

    expect(eq(msgpack_pack_uint32(&pk, 100u), 0));
    const unsigned char raw[3]{0x01, 0x02, 0x03};
    expect(eq(msgpack_pack_bin_with_body(&pk, raw, 3), 0));
    const msgpack_timestamp ts{1700000000, 123456789u};
    expect(eq(msgpack_pack_timestamp(&pk, &ts), 0));

    msgpack_unpacker* unp = msgpack_unpacker_new(mp::MSGPACK_UNPACKER_INIT_BUFFER_SIZE);
    expect(fatal(unp != nullptr));
    expect(msgpack_unpacker_reserve_buffer(unp, sbuf.size));
    std::memcpy(msgpack_unpacker_buffer(unp), sbuf.data, sbuf.size);
    msgpack_unpacker_buffer_consumed(unp, sbuf.size);

    msgpack_unpacked msg;
    msgpack_unpacked_init(&msg);

    expect(eq(msgpack_unpacker_next(unp, &msg), MSGPACK_UNPACK_SUCCESS));
    expect(eq(msg.data.type, MSGPACK_OBJECT_POSITIVE_INTEGER));
    expect(eq(msg.data.via.u64, std::uint64_t{100}));

    expect(eq(msgpack_unpacker_next(unp, &msg), MSGPACK_UNPACK_SUCCESS));
    expect(eq(msg.data.type, MSGPACK_OBJECT_BIN));
    expect(eq(msg.data.via.bin.size, 3u));
    expect(eq(std::memcmp(msg.data.via.bin.ptr, raw, 3), 0));

    expect(eq(msgpack_unpacker_next(unp, &msg), MSGPACK_UNPACK_SUCCESS));
    msgpack_timestamp decoded_ts{};
    expect(msgpack_object_to_timestamp(&msg.data, &decoded_ts));
    expect(eq(decoded_ts.tv_sec, ts.tv_sec));
    expect(eq(decoded_ts.tv_nsec, ts.tv_nsec));

    expect(eq(msgpack_unpacker_next(unp, &msg), MSGPACK_UNPACK_CONTINUE));

    msgpack_unpacked_destroy(&msg);
    msgpack_unpacker_free(unp);
    msgpack_sbuffer_destroy(&sbuf);
}};

UTest vrefbuffer_and_zone{"vrefbuffer gathers iovecs and zone allocates aligned memory", tag{"buffers"}, [] {
    msgpack_vrefbuffer vbuf;
    expect(msgpack_vrefbuffer_init(&vbuf, mp::MSGPACK_VREFBUFFER_REF_SIZE, mp::MSGPACK_VREFBUFFER_CHUNK_SIZE));
    msgpack_packer pk;
    msgpack_packer_init(&pk, &vbuf, msgpack_vrefbuffer_write);
    expect(eq(msgpack_pack_str_with_body(&pk, "hello-vrefbuffer", 16), 0));
    expect(gt(msgpack_vrefbuffer_veclen(&vbuf), 0uz));
    msgpack_vrefbuffer_destroy(&vbuf);

    msgpack_zone* zone = msgpack_zone_new(mp::MSGPACK_ZONE_CHUNK_SIZE);
    expect(fatal(zone != nullptr));
    expect(msgpack_zone_is_empty(zone));
    void* mem = msgpack_zone_malloc(zone, 64);
    expect(mem != nullptr);
    expect(!msgpack_zone_is_empty(zone));
    msgpack_zone_free(zone);
}};
