import std;
import mcpplibs.mwrap.uchardet;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest uchardet_detect_api{"uchardet detects UTF-8 and ASCII and resets cleanly", tag{"uchardet"}, [] {
    uchardet_t ud = uchardet_new();
    expect(ud != nullptr);

    const std::string utf8 = "你好，世界！こんにちは世界 — café naïve résumé";
    expect(eq(uchardet_handle_data(ud, utf8.data(), utf8.size()), 0));
    uchardet_data_end(ud);
    expect(eq(std::string_view{uchardet_get_charset(ud)}, std::string_view{"UTF-8"}));

    uchardet_reset(ud);
    const std::string ascii = "Hello, plain ASCII text for encoding detection.";
    expect(eq(uchardet_handle_data(ud, ascii.data(), ascii.size()), 0));
    uchardet_data_end(ud);
    expect(eq(std::string_view{uchardet_get_charset(ud)}, std::string_view{"ASCII"}));

    uchardet_delete(ud);
}};
