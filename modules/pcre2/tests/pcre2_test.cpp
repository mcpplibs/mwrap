import std;
import mcpplibs.mwrap.pcre2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest pcre2_match_and_substitute{"pcre2 compiles, matches UTF-8 Unicode, captures groups, and substitutes", tag{"pcre2"}, [] {
    using namespace mcpplibs::mwrap::pcre2::macros;

    std::uint32_t jit = 99;
    expect(eq(pcre2_config(PCRE2_CONFIG_JIT, &jit), 0));
    expect(eq(jit, std::uint32_t{0}));

    int err = 0;
    PCRE2_SIZE eroff = 0;
    const char* pattern = R"((?<key>[a-z]+)=(\d+))";
    pcre2_code* re = pcre2_compile(reinterpret_cast<PCRE2_SPTR>(pattern),
                                   PCRE2_ZERO_TERMINATED, PCRE2_UTF, &err, &eroff, nullptr);
    expect(re != nullptr);

    const std::string subject = "host=localhost port=8080";
    pcre2_match_data* md = pcre2_match_data_create_from_pattern(re, nullptr);
    int rc = pcre2_match(re, reinterpret_cast<PCRE2_SPTR>(subject.c_str()),
                         subject.size(), 0, 0, md, nullptr);
    expect(eq(rc, 3));

    PCRE2_SIZE* ov = pcre2_get_ovector_pointer(md);
    expect(eq(subject.substr(ov[2], ov[3] - ov[2]), std::string{"port"}));
    expect(eq(subject.substr(ov[4], ov[5] - ov[4]), std::string{"8080"}));

    PCRE2_UCHAR out[64]{};
    PCRE2_SIZE outlen = sizeof(out);
    int sub_rc = pcre2_substitute(re, reinterpret_cast<PCRE2_SPTR>(subject.c_str()),
                                  subject.size(), 0, 0, md, nullptr,
                                  reinterpret_cast<PCRE2_SPTR>("$1:9090"),
                                  PCRE2_ZERO_TERMINATED, out, &outlen);
    expect(eq(sub_rc, 1));
    expect(eq(std::string{reinterpret_cast<const char*>(out), outlen}, std::string{"host=localhost port:9090"}));

    pcre2_match_data_free(md);
    pcre2_code_free(re);

    // Unicode property check (\p{L}+ with PCRE2_UTF | PCRE2_UCP)
    const char* uni_pat = R"(\p{L}+)";
    pcre2_code* ure = pcre2_compile(reinterpret_cast<PCRE2_SPTR>(uni_pat),
                                    PCRE2_ZERO_TERMINATED, PCRE2_UTF | PCRE2_UCP, &err, &eroff, nullptr);
    expect(ure != nullptr);
    pcre2_match_data* umd = pcre2_match_data_create_from_pattern(ure, nullptr);
    const std::string uni_sub = "123 café 456";
    expect(eq(pcre2_match(ure, reinterpret_cast<PCRE2_SPTR>(uni_sub.c_str()), uni_sub.size(), 0, 0, umd, nullptr), 1));
    PCRE2_SIZE* uov = pcre2_get_ovector_pointer(umd);
    expect(eq(uni_sub.substr(uov[0], uov[1] - uov[0]), std::string{"café"}));
    pcre2_match_data_free(umd);
    pcre2_code_free(ure);
}};
