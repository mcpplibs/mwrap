#include <mwrap/yyjson/macros.hpp>

import std;
import mcpplibs.mwrap.yyjson;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::yyjson;
using namespace mcpplibs::mwrap::yyjson::macros;

static_assert(YYJSON_VERSION_MAJOR == 0);
static_assert(YYJSON_VERSION_MINOR == 13);
static_assert(YYJSON_VERSION_PATCH == 0);
static_assert(YYJSON_VERSION_HEX == 0x000d00);
static_assert(YYJSON_WRITE_FP_TO_FIXED(3) == (std::uint32_t{3} << 28));

UTest foreach_macros{"foreach loop macros from <mwrap/yyjson/macros.hpp>", tag{"macros"}, [] {
    constexpr std::string_view src = R"({"arr":[10,20,30],"obj":{"x":1,"y":2}})";
    yyjson_doc *doc = yyjson_read(src.data(), src.size(), YYJSON_READ_NOFLAG);
    expect(fatal(doc != nullptr));
    yyjson_val *root = yyjson_doc_get_root(doc);

    std::size_t idx = 0, max = 0;
    yyjson_val *val = nullptr;
    std::int64_t sum = 0;
    yyjson_arr_foreach(yyjson_obj_get(root, "arr"), idx, max, val) {
        sum += yyjson_get_int(val);
    }
    expect(eq(sum, 60LL));

    yyjson_val *key = nullptr;
    std::int64_t obj_sum = 0;
    yyjson_obj_foreach(yyjson_obj_get(root, "obj"), idx, max, key, val) {
        obj_sum += yyjson_get_int(val);
    }
    expect(eq(obj_sum, 3LL));

    yyjson_mut_doc *mdoc = yyjson_doc_mut_copy(doc, nullptr);
    expect(fatal(mdoc != nullptr));
    yyjson_mut_val *mroot = yyjson_mut_doc_get_root(mdoc);
    yyjson_mut_val *mval = nullptr;
    std::int64_t msum = 0;
    yyjson_mut_arr_foreach(yyjson_mut_obj_get(mroot, "arr"), idx, max, mval) {
        msum += yyjson_mut_get_int(mval);
    }
    expect(eq(msum, 60LL));

    yyjson_mut_val *mkey = nullptr;
    std::int64_t mobj_sum = 0;
    yyjson_mut_obj_foreach(yyjson_mut_obj_get(mroot, "obj"), idx, max, mkey, mval) {
        mobj_sum += yyjson_mut_get_int(mval);
    }
    expect(eq(mobj_sum, 3LL));

    yyjson_mut_doc_free(mdoc);
    yyjson_doc_free(doc);
}};
