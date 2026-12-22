#define PCRE2_CODE_UNIT_WIDTH 8
#include <pcre2.h>

import std;
import mcpplibs.mwrap.pcre2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <pcre2.h> and module name the same 8-bit entities", tag{"mix"}, [] {
    int err = 0;
    PCRE2_SIZE eroff = 0;
    pcre2_code_8* re = pcre2_compile(reinterpret_cast<PCRE2_SPTR>("[0-9]+"),
                                     PCRE2_ZERO_TERMINATED, 0, &err, &eroff, nullptr);
    expect(re != nullptr);
    pcre2_match_data_8* md = pcre2_match_data_create_from_pattern_8(re, nullptr);
    const char* s = "abc42def";
    expect(eq(pcre2_match_8(re, reinterpret_cast<PCRE2_SPTR>(s), 8, 0, 0, md, nullptr), 1));
    PCRE2_SIZE* ov = pcre2_get_ovector_pointer_8(md);
    expect(eq(ov[0], PCRE2_SIZE{3}));
    expect(eq(ov[1], PCRE2_SIZE{5}));
    pcre2_match_data_free_8(md);
    pcre2_code_free_8(re);
}};
