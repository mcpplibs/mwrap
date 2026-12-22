#include <uchardet.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.uchardet detects UTF-8 text", tag{"compat"}, [] {
    uchardet_t ud = uchardet_new();
    expect(ud != nullptr);
    const char s[] = "你好世界";
    expect(eq(uchardet_handle_data(ud, s, sizeof(s) - 1), 0));
    uchardet_data_end(ud);
    expect(eq(std::string_view{uchardet_get_charset(ud)}, std::string_view{"UTF-8"}));
    uchardet_delete(ud);
}};
