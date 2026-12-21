// A unit that includes <llhttp.h> and imports the module: every #include before the first import.
#include <llhttp.h>
#include <cstdint>
#include <string_view>
import mcpplibs.mwrap.llhttp;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest test_header_mix{"the header and the module name the same entities", tag{"header-mix"}, [] {
    llhttp_settings_t settings;
    llhttp_settings_init(&settings);
    llhttp_t parser;
    llhttp_init(&parser, HTTP_REQUEST, &settings);
    constexpr std::string_view request = "DELETE /x HTTP/1.0\r\n\r\n";
    expect(eq(llhttp_execute(&parser, request.data(), request.size()), HPE_OK));
    expect(eq(llhttp_get_method(&parser), static_cast<std::uint8_t>(HTTP_DELETE)));
    expect(eq(LLHTTP_VERSION_MAJOR, 9));
}};
