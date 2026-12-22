#include <uchardet.h>

import std;
import mcpplibs.mwrap.uchardet;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <uchardet.h> and module name the same entities", tag{"mix"}, [] {
    uchardet_t ud = uchardet_new();
    expect(ud != nullptr);
    const char s[] = "hello";
    expect(eq(uchardet_handle_data(ud, s, 5), 0));
    uchardet_data_end(ud);
    expect(eq(std::string_view{uchardet_get_charset(ud)}, std::string_view{"ASCII"}));
    uchardet_delete(ud);
}};
