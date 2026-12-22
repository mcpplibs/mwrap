#include <oniguruma.h>

import std;
import mcpplibs.mwrap.oniguruma;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <oniguruma.h> and module name the same entities", tag{"header mix"}, [] {
    expect(eq(std::string_view{onig_version()}, std::string_view{"6.9.10"}));
    expect(eq(ONIG_ENCODING_UTF8, &OnigEncodingUTF8));
    expect(ONIG_IS_PATTERN_ERROR(ONIGERR_EMPTY_CHAR_CLASS));
}};
