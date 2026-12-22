#include <utf8.h>

import std;
import mcpplibs.mwrap.utfcpp;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <utf8.h> and module name the same utf8 entities", tag{"header mix"}, [] {
    const std::string with_bom = "\xEF\xBB\xBF\xE4\xB8\xAD";
    expect(utf8::starts_with_bom(with_bom));
    expect(eq(static_cast<unsigned>(utf8::bom[0]), 0xEFu));
    const std::u16string u16 = utf8::utf8to16(with_bom.substr(3));
    expect(eq(u16.size(), std::size_t{1}));
    expect(eq(static_cast<std::ptrdiff_t>(utf8::unchecked::distance(with_bom.begin() + 3, with_bom.end())),
              std::ptrdiff_t{1}));

    bool caught = false;
    try {
        const std::string bad = "\xFF";
        auto it = bad.begin();
        (void)utf8::next(it, bad.end());
    } catch (const utf8::invalid_utf8&) {
        caught = true;
    }
    expect(caught);
}};
