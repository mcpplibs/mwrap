#include <yyjson.h>
#include <mwrap/yyjson/macros.hpp>

import std;
import mcpplibs.mwrap.yyjson;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <yyjson.h> and module share the same types and functions", tag{"header mix"}, [] {
    expect(eq(::yyjson_version(), static_cast<uint32_t>(YYJSON_VERSION_HEX)));
    constexpr std::string_view input = R"({"hello":"world"})";
    ::yyjson_doc *doc = ::yyjson_read(input.data(), input.size(), YYJSON_READ_NOFLAG);
    expect(fatal(doc != nullptr));
    ::yyjson_val *root = mcpplibs::mwrap::yyjson::yyjson_doc_get_root(doc);
    expect(eq(std::string_view{mcpplibs::mwrap::yyjson::yyjson_get_str(mcpplibs::mwrap::yyjson::yyjson_obj_get(root, "hello"))},
              std::string_view{"world"}));
    ::yyjson_doc_free(doc);
}};
