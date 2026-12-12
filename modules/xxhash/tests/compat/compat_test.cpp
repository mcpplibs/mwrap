// compat.xxhash through <xxhash.h>: the hashes of nothing, which upstream publishes.
#include <xxhash.h>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest xxhash_of_nothing{"the hashes of an empty input", tag{"compat"}, [] {
    expect(eq(XXH32(nullptr, 0, 0), 0x02CC5D05u));
    expect(eq(XXH64(nullptr, 0, 0), 0xEF46DB3751D8E999ull));
    expect(eq(XXH3_64bits(nullptr, 0), 0x2D06800538D394C2ull));
}};
