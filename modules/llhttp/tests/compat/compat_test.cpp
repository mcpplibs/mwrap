// compat.llhttp through its header: the parser is linked and called.
#include <llhttp.h>

#include <string_view>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_compat_linked{"the library is linked", tag{"compat"}, [] {
    llhttp_settings_t settings;
    llhttp_settings_init(&settings);
    llhttp_t parser;
    llhttp_init(&parser, HTTP_RESPONSE, &settings);
    constexpr std::string_view response = "HTTP/1.1 204 No Content\r\n\r\n";
    expect(eq(llhttp_execute(&parser, response.data(), response.size()), HPE_OK));
    expect(eq(llhttp_get_status_code(&parser), 204));
    expect(eq(std::string_view{llhttp_errno_name(HPE_OK)}, std::string_view{"HPE_OK"}));
}};
