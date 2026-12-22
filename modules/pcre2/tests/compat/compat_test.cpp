#define PCRE2_CODE_UNIT_WIDTH 8
#include <pcre2.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.pcre2 compiles and matches a pattern", tag{"compat"}, [] {
    int err = 0;
    PCRE2_SIZE eroff = 0;
    auto* re = pcre2_compile(reinterpret_cast<PCRE2_SPTR>("hi"), PCRE2_ZERO_TERMINATED, 0, &err, &eroff, nullptr);
    expect(re != nullptr);
    auto* md = pcre2_match_data_create_from_pattern(re, nullptr);
    expect(eq(pcre2_match(re, reinterpret_cast<PCRE2_SPTR>("oh hi"), 5, 0, 0, md, nullptr), 1));
    pcre2_match_data_free(md);
    pcre2_code_free(re);
}};
