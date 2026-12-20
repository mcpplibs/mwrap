// The parser through the module: a request and a response with their callbacks, a chunked body fed a byte at a time,
// keep-alive and upgrade, an error with its position, pause and resume.
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>
import mcpplibs.mwrap.llhttp;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

// What the callbacks saw: the URL, the header fields and values, the body, and how many messages ended.
struct Seen {
    std::string url, status, body;
    std::vector<std::string> fields, values;
    int complete = 0, headers = 0;
};

Seen& seen(llhttp_t* parser) { return *static_cast<Seen*>(parser->data); }

llhttp_settings_t settings() {
    llhttp_settings_t settings;
    llhttp_settings_init(&settings);
    settings.on_url = [](llhttp_t* parser, const char* at, std::size_t length) {
        seen(parser).url.append(at, length);
        return 0;
    };
    settings.on_status = [](llhttp_t* parser, const char* at, std::size_t length) {
        seen(parser).status.append(at, length);
        return 0;
    };
    settings.on_header_field = [](llhttp_t* parser, const char* at, std::size_t length) {
        seen(parser).fields.emplace_back(at, length);
        return 0;
    };
    settings.on_header_value = [](llhttp_t* parser, const char* at, std::size_t length) {
        seen(parser).values.emplace_back(at, length);
        return 0;
    };
    settings.on_headers_complete = [](llhttp_t* parser) {
        ++seen(parser).headers;
        return 0;
    };
    settings.on_body = [](llhttp_t* parser, const char* at, std::size_t length) {
        seen(parser).body.append(at, length);
        return 0;
    };
    settings.on_message_complete = [](llhttp_t* parser) {
        ++seen(parser).complete;
        return 0;
    };
    return settings;
}

}  // namespace

UTest test_request{"a request: method, URL, headers, body, keep-alive", tag{"parser"}, [] {
    const llhttp_settings_t callbacks = settings();
    llhttp_t parser;
    llhttp_init(&parser, HTTP_REQUEST, &callbacks);
    Seen what;
    parser.data = &what;
    constexpr std::string_view request = "POST /items?id=7 HTTP/1.1\r\nHost: example.com\r\nContent-Length: 5\r\n\r\nhello";
    expect(fatal(eq(llhttp_execute(&parser, request.data(), request.size()), HPE_OK)));
    expect(eq(llhttp_get_method(&parser), static_cast<std::uint8_t>(HTTP_POST)));
    expect(eq(std::string_view{llhttp_method_name(static_cast<llhttp_method_t>(llhttp_get_method(&parser)))}, std::string_view{"POST"}));
    expect(eq(what.url, std::string{"/items?id=7"}));
    expect(eq(what.fields.size(), std::size_t{2}));
    expect(eq(what.fields[0], std::string{"Host"}) && eq(what.values[0], std::string{"example.com"}));
    expect(eq(what.body, std::string{"hello"}));
    expect(eq(what.complete, 1));
    expect(eq(llhttp_get_http_major(&parser), 1) && eq(llhttp_get_http_minor(&parser), 1));
    expect(llhttp_should_keep_alive(&parser) != 0);
}};

UTest test_chunked_response{"a chunked response fed a byte at a time", tag{"parser"}, [] {
    const llhttp_settings_t callbacks = settings();
    llhttp_t parser;
    llhttp_init(&parser, HTTP_RESPONSE, &callbacks);
    Seen what;
    parser.data = &what;
    constexpr std::string_view response =
        "HTTP/1.1 404 Not Found\r\nTransfer-Encoding: chunked\r\nConnection: close\r\n\r\n4\r\nWiki\r\n6\r\npedia \r\n0\r\n\r\n";
    for (const char byte : response) expect(fatal(eq(llhttp_execute(&parser, &byte, 1), HPE_OK)));
    expect(eq(llhttp_get_status_code(&parser), 404));
    expect(eq(what.status, std::string{"Not Found"}));
    expect(eq(what.body, std::string{"Wikipedia "}));
    expect(eq(what.complete, 1));
    expect(eq(llhttp_should_keep_alive(&parser), 0));
    expect(eq(llhttp_finish(&parser), HPE_OK));
    expect(eq(std::string_view{llhttp_status_name(HTTP_STATUS_NOT_FOUND)}, std::string_view{"NOT_FOUND"}));
}};

UTest test_errors{"a malformed message: the error, its reason and its position", tag{"parser"}, [] {
    const llhttp_settings_t callbacks = settings();
    llhttp_t parser;
    llhttp_init(&parser, HTTP_REQUEST, &callbacks);
    Seen what;
    parser.data = &what;
    constexpr std::string_view broken = "GET / HTTP/1.1\r\nContent-Length: x\r\n\r\n";
    const llhttp_errno_t error = llhttp_execute(&parser, broken.data(), broken.size());
    expect(eq(error, HPE_INVALID_CONTENT_LENGTH));
    expect(eq(llhttp_get_errno(&parser), HPE_INVALID_CONTENT_LENGTH));
    expect(eq(std::string_view{llhttp_errno_name(error)}, std::string_view{"HPE_INVALID_CONTENT_LENGTH"}));
    expect(std::strlen(llhttp_get_error_reason(&parser)) > 0);
    expect(eq(llhttp_get_error_pos(&parser) - broken.data(), static_cast<std::ptrdiff_t>(broken.find('x'))));
    llhttp_reset(&parser);
    constexpr std::string_view good = "GET / HTTP/1.1\r\n\r\n";
    expect(eq(llhttp_execute(&parser, good.data(), good.size()), HPE_OK));
}};

UTest test_pause{"a callback pauses between two pipelined requests; resume goes on", tag{"parser"}, [] {
    llhttp_settings_t callbacks = settings();
    callbacks.on_message_complete = [](llhttp_t* parser) {
        ++seen(parser).complete;
        return static_cast<int>(HPE_PAUSED);
    };
    llhttp_t parser;
    llhttp_init(&parser, HTTP_REQUEST, &callbacks);
    Seen what;
    parser.data = &what;
    constexpr std::string_view requests = "GET /a HTTP/1.1\r\n\r\nGET /b HTTP/1.1\r\n\r\n";
    expect(fatal(eq(llhttp_execute(&parser, requests.data(), requests.size()), HPE_PAUSED)));
    expect(eq(what.complete, 1));
    expect(eq(what.url, std::string{"/a"}));
    const char* rest = llhttp_get_error_pos(&parser);
    llhttp_resume(&parser);
    expect(eq(llhttp_execute(&parser, rest, static_cast<std::size_t>(requests.data() + requests.size() - rest)), HPE_PAUSED));
    expect(eq(what.complete, 2));
    expect(eq(what.url, std::string{"/a/b"}));
}};

UTest test_upgrade{"an upgrade stops where the new protocol begins", tag{"parser"}, [] {
    const llhttp_settings_t callbacks = settings();
    llhttp_t parser;
    llhttp_init(&parser, HTTP_REQUEST, &callbacks);
    Seen what;
    parser.data = &what;
    constexpr std::string_view request = "GET /chat HTTP/1.1\r\nUpgrade: websocket\r\nConnection: Upgrade\r\n\r\nFRAME";
    expect(eq(llhttp_execute(&parser, request.data(), request.size()), HPE_PAUSED_UPGRADE));
    expect(eq(llhttp_get_upgrade(&parser), 1));
    expect(eq(std::string_view{llhttp_get_error_pos(&parser)}, std::string_view{"FRAME"}));
}};
