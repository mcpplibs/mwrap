import std;
import mcpplibs.mwrap.nghttp2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::nghttp2::macros;

static nghttp2_nv make_nv(std::string_view k, std::string_view v) {
    return nghttp2_nv{
        reinterpret_cast<std::uint8_t*>(const_cast<char*>(k.data())),
        reinterpret_cast<std::uint8_t*>(const_cast<char*>(v.data())),
        k.size(),
        v.size(),
        NGHTTP2_NV_FLAG_NONE,
    };
}

UTest version_errors_and_alpn{"version info, error strings, ALPN and RFC 9113 validation", tag{"api"}, [] {
    const nghttp2_info* info = nghttp2_version(0);
    expect(fatal(ne(info, static_cast<const nghttp2_info*>(nullptr))));
    expect(eq(std::string_view{info->version_str}, std::string_view{NGHTTP2_VERSION}));
    expect(eq(info->version_num, NGHTTP2_VERSION_NUM));
    expect(eq(std::string_view{info->proto_str}, std::string_view{NGHTTP2_PROTO_VERSION_ID}));

    expect(nghttp2_is_fatal(NGHTTP2_ERR_NOMEM) != 0);
    expect(nghttp2_is_fatal(NGHTTP2_ERR_DEFERRED) == 0);
    expect(ne(std::string_view{nghttp2_strerror(NGHTTP2_ERR_INVALID_ARGUMENT)}.size(), std::size_t{0}));
    expect(ne(std::string_view{nghttp2_http2_strerror(NGHTTP2_PROTOCOL_ERROR)}.size(), std::size_t{0}));

    // ALPN negotiation prefers h2
    const unsigned char offered[] = {8, 'h', 't', 't', 'p', '/', '1', '.', '1', 2, 'h', '2'};
    const unsigned char* out = nullptr;
    unsigned char outlen = 0;
    const int status = nghttp2_select_alpn(&out, &outlen, offered, sizeof(offered));
    expect(eq(status, 1));
    expect(eq(std::string_view{reinterpret_cast<const char*>(out), outlen}, std::string_view{"h2"}));

    // Validators
    auto u8 = [](const char* s) { return reinterpret_cast<const std::uint8_t*>(s); };
    expect(nghttp2_check_header_name(u8("content-type"), 12) != 0);
    expect(nghttp2_check_header_name(u8("Content-Type"), 12) == 0);
    expect(nghttp2_check_header_value(u8("text/plain"), 10) != 0);
    expect(nghttp2_check_header_value_rfc9113(u8("text/plain"), 10) != 0);
    expect(nghttp2_check_method(u8("GET"), 3) != 0);
    expect(nghttp2_check_path(u8("/hello?a=1"), 10) != 0);
    expect(nghttp2_check_authority(u8("example.com:443"), 15) != 0);

    nghttp2_extpri pri{};
    expect(eq(nghttp2_extpri_parse_priority(&pri, u8("u=1, i"), 6), 0));
    expect(eq(static_cast<int>(pri.urgency), 1));
    expect(eq(pri.inc, 1));
}};

UTest hpack_roundtrip{"HPACK deflate and inflate round-trip headers", tag{"api"}, [] {
    nghttp2_hd_deflater* def = nullptr;
    nghttp2_hd_inflater* inf = nullptr;
    expect(fatal(eq(nghttp2_hd_deflate_new(&def, 4096), 0)));
    expect(fatal(eq(nghttp2_hd_inflate_new(&inf), 0)));

    nghttp2_nv nvs[] = {
        make_nv(":method", "GET"),
        make_nv(":path", "/index.html"),
        make_nv("x-custom", "mwrap"),
    };
    const std::size_t bound = nghttp2_hd_deflate_bound(def, nvs, 3);
    std::vector<std::uint8_t> wire(bound);
    const auto written = nghttp2_hd_deflate_hd2(def, wire.data(), wire.size(), nvs, 3);
    expect(fatal(gt(written, static_cast<decltype(written)>(0))));

    std::map<std::string, std::string> got;
    const std::uint8_t* ptr = wire.data();
    std::size_t left = static_cast<std::size_t>(written);
    for (;;) {
        nghttp2_nv out_nv{};
        int flags = 0;
        const auto consumed = nghttp2_hd_inflate_hd2(inf, &out_nv, &flags, ptr, left, 1);
        expect(fatal(ge(consumed, static_cast<decltype(consumed)>(0))));
        ptr += consumed;
        left -= static_cast<std::size_t>(consumed);
        if (flags & NGHTTP2_HD_INFLATE_EMIT) {
            got.emplace(std::string(reinterpret_cast<const char*>(out_nv.name), out_nv.namelen),
                        std::string(reinterpret_cast<const char*>(out_nv.value), out_nv.valuelen));
        }
        if (flags & NGHTTP2_HD_INFLATE_FINAL) {
            nghttp2_hd_inflate_end_headers(inf);
            break;
        }
    }
    expect(eq(got.at(":method"), std::string{"GET"}));
    expect(eq(got.at(":path"), std::string{"/index.html"}));
    expect(eq(got.at("x-custom"), std::string{"mwrap"}));

    nghttp2_hd_inflate_del(inf);
    nghttp2_hd_deflate_del(def);
}};

UTest session_client_server_exchange{"in-memory HTTP/2 client and server exchange request/response", tag{"api"}, [] {
    struct State {
        std::map<std::string, std::string> headers;
        bool saw_end_stream = false;
    } srv_state, cli_state;

    nghttp2_session_callbacks* cbs = nullptr;
    expect(fatal(eq(nghttp2_session_callbacks_new(&cbs), 0)));
    nghttp2_session_callbacks_set_on_header_callback(
        cbs, [](nghttp2_session*, const nghttp2_frame*, const std::uint8_t* name, std::size_t namelen,
                const std::uint8_t* value, std::size_t valuelen, std::uint8_t, void* ud) -> int {
            auto* st = static_cast<State*>(ud);
            st->headers.emplace(std::string(reinterpret_cast<const char*>(name), namelen),
                                std::string(reinterpret_cast<const char*>(value), valuelen));
            return 0;
        });
    nghttp2_session_callbacks_set_on_frame_recv_callback(
        cbs, [](nghttp2_session*, const nghttp2_frame* frame, void* ud) -> int {
            if (frame->hd.type == NGHTTP2_HEADERS && (frame->hd.flags & NGHTTP2_FLAG_END_STREAM)) {
                static_cast<State*>(ud)->saw_end_stream = true;
            }
            return 0;
        });

    nghttp2_option* opt = nullptr;
    expect(fatal(eq(nghttp2_option_new(&opt), 0)));
    nghttp2_option_set_max_deflate_dynamic_table_size(opt, 4096);

    nghttp2_session* client = nullptr;
    nghttp2_session* server = nullptr;
    expect(fatal(eq(nghttp2_session_client_new2(&client, cbs, &cli_state, opt), 0)));
    expect(fatal(eq(nghttp2_session_server_new2(&server, cbs, &srv_state, opt), 0)));

    nghttp2_settings_entry iv[] = {{NGHTTP2_SETTINGS_MAX_CONCURRENT_STREAMS, 16}};
    expect(eq(nghttp2_submit_settings(client, NGHTTP2_FLAG_NONE, iv, 1), 0));
    expect(eq(nghttp2_submit_settings(server, NGHTTP2_FLAG_NONE, iv, 1), 0));

    nghttp2_nv req[] = {
        make_nv(":method", "GET"),
        make_nv(":scheme", "https"),
        make_nv(":authority", "localhost"),
        make_nv(":path", "/ping"),
    };
    const std::int32_t sid = nghttp2_submit_request2(client, nullptr, req, 4, nullptr, nullptr);
    expect(fatal(gt(sid, 0)));

    auto pump = [](nghttp2_session* from, nghttp2_session* to) {
        const std::uint8_t* data = nullptr;
        for (;;) {
            const auto n = nghttp2_session_mem_send2(from, &data);
            expect(fatal(ge(n, static_cast<decltype(n)>(0))));
            if (n == 0) break;
            const auto r = nghttp2_session_mem_recv2(to, data, static_cast<std::size_t>(n));
            expect(fatal(eq(static_cast<std::size_t>(r), static_cast<std::size_t>(n))));
        }
    };

    pump(client, server);
    expect(srv_state.saw_end_stream);
    expect(eq(srv_state.headers.at(":path"), std::string{"/ping"}));

    nghttp2_nv resp[] = {make_nv(":status", "200"), make_nv("x-reply", "pong")};
    expect(eq(nghttp2_submit_response2(server, sid, resp, 2, nullptr), 0));
    pump(server, client);
    expect(cli_state.saw_end_stream);
    expect(eq(cli_state.headers.at(":status"), std::string{"200"}));
    expect(eq(cli_state.headers.at("x-reply"), std::string{"pong"}));

    // Settings packing sanity
    std::uint8_t sbuf[16];
    expect(eq(nghttp2_pack_settings_payload2(sbuf, sizeof(sbuf), iv, 1), static_cast<nghttp2_ssize>(6)));

    nghttp2_session_del(server);
    nghttp2_session_del(client);
    nghttp2_option_del(opt);
    nghttp2_session_callbacks_del(cbs);
}};
