import std;
import mcpplibs.mwrap.yyjson;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::yyjson;
using namespace mcpplibs::mwrap::yyjson::macros;

UTest parse_and_query{"immutable read, query and error reporting", tag{"api"}, [] {
    constexpr std::string_view input = R"({"name":"yyjson","nums":[1,2,3],"ok":true,"pi":3.14})";
    yyjson_read_err err{};
    yyjson_doc *doc = yyjson_read_opts(const_cast<char *>(input.data()), input.size(), YYJSON_READ_NOFLAG, nullptr, &err);
    expect(fatal(doc != nullptr)) << "parse failed";
    expect(eq(err.code, YYJSON_READ_SUCCESS));

    yyjson_val *root = yyjson_doc_get_root(doc);
    expect(fatal(yyjson_is_obj(root)));
    expect(eq(std::string_view{yyjson_get_str(yyjson_obj_get(root, "name"))}, std::string_view{"yyjson"}));
    expect(yyjson_get_bool(yyjson_obj_get(root, "ok")));

    yyjson_val *nums = yyjson_obj_get(root, "nums");
    expect(fatal(yyjson_is_arr(nums)));
    expect(eq(yyjson_arr_size(nums), std::size_t{3}));
    expect(eq(yyjson_get_int(yyjson_arr_get(nums, 2)), 3LL));

    // JSON Pointer lookup.
    yyjson_val *ptr_val = yyjson_doc_get_pointer(doc, "/nums/1");
    expect(fatal(ptr_val != nullptr));
    expect(eq(yyjson_get_int(ptr_val), 2LL));

    yyjson_doc_free(doc);

    // Invalid JSON populates error code and position.
    constexpr std::string_view bad = R"({"broken": [1, 2,})";
    yyjson_read_err bad_err{};
    yyjson_doc *bad_doc = yyjson_read_opts(const_cast<char *>(bad.data()), bad.size(), YYJSON_READ_NOFLAG, nullptr, &bad_err);
    expect(bad_doc == nullptr);
    expect(ne(bad_err.code, YYJSON_READ_SUCCESS));
    expect(gt(bad_err.pos, std::size_t{0}));
}};

UTest json5_and_round_trip{"JSON5 parsing, mutable build, merge patch and write", tag{"api"}, [] {
    constexpr std::string_view json5 = "{name: 'mcpp', count: 2, /* comment */ }";
    yyjson_doc *base = yyjson_read(json5.data(), json5.size(), YYJSON_READ_JSON5);
    expect(fatal(base != nullptr));

    yyjson_mut_doc *mdoc = yyjson_doc_mut_copy(base, nullptr);
    expect(fatal(mdoc != nullptr));
    yyjson_mut_val *mroot = yyjson_mut_doc_get_root(mdoc);
    expect(yyjson_mut_obj_add_real(mdoc, mroot, "ratio", 1.25));

    std::size_t out_len = 0;
    char *written = yyjson_mut_write(mdoc, YYJSON_WRITE_PRETTY_TWO_SPACES | YYJSON_WRITE_FP_TO_FIXED(2), &out_len);
    expect(fatal(written != nullptr));
    expect(gt(out_len, std::size_t{0}));
    std::string_view out_sv{written, out_len};
    expect(contains(out_sv, "1.25"));

    yyjson_doc *reparsed = yyjson_read(written, out_len, YYJSON_READ_NOFLAG);
    expect(fatal(reparsed != nullptr));
    expect(eq(yyjson_get_int(yyjson_obj_get(yyjson_doc_get_root(reparsed), "count")), 2LL));
    expect(eq(std::string_view{yyjson_get_str(yyjson_obj_get(yyjson_doc_get_root(reparsed), "name"))}, std::string_view{"mcpp"}));

    // Merge patch updates a field.
    constexpr std::string_view patch_s = R"({"count":42})";
    yyjson_doc *patch_doc = yyjson_read(patch_s.data(), patch_s.size(), YYJSON_READ_NOFLAG);
    expect(fatal(patch_doc != nullptr));
    yyjson_mut_val *patched = yyjson_merge_patch(mdoc, yyjson_doc_get_root(base), yyjson_doc_get_root(patch_doc));
    expect(fatal(patched != nullptr));
    expect(eq(yyjson_get_int(yyjson_obj_get(yyjson_doc_get_root(base), "count")), 2LL));
    expect(eq(yyjson_mut_get_int(yyjson_mut_obj_get(patched, "count")), 42LL));

    std::free(written);
    yyjson_doc_free(patch_doc);
    yyjson_doc_free(reparsed);
    yyjson_mut_doc_free(mdoc);
    yyjson_doc_free(base);
}};

UTest pool_allocator{"fixed-buffer pool allocator", tag{"api"}, [] {
    alignas(16) std::array<char, 4096> buf{};
    yyjson_alc alc{};
    expect(fatal(yyjson_alc_pool_init(&alc, buf.data(), buf.size())));

    constexpr std::string_view src = R"({"a":1,"b":[true,false,null]})";
    yyjson_doc *doc = yyjson_read_opts(const_cast<char *>(src.data()), src.size(), YYJSON_READ_NOFLAG, &alc, nullptr);
    expect(fatal(doc != nullptr));
    expect(eq(yyjson_get_int(yyjson_obj_get(yyjson_doc_get_root(doc), "a")), 1LL));
    yyjson_doc_free(doc);
}};
