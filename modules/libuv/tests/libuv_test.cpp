#if defined(_WIN32)
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#endif

import std;
import mcpplibs.mwrap.libuv;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::libuv::macros;

UTest version_and_errors{"version, error names, handle/req names and OS info", tag{"api"}, [] {
    expect(eq(uv_version(), static_cast<unsigned int>(UV_VERSION_HEX)));
    expect(eq(std::string_view{uv_version_string()}, std::string_view{"1.53.0"}));
    expect(eq(std::string_view{uv_err_name(UV_ENOENT)}, std::string_view{"ENOENT"}));
    char buf[64]{};
    expect(ne(std::string_view{uv_strerror_r(UV_EINVAL, buf, sizeof(buf))}.size(), std::size_t{0}));
    expect(eq(std::string_view{uv_handle_type_name(UV_TCP)}, std::string_view{"tcp"}));
    expect(eq(std::string_view{uv_req_type_name(UV_WRITE)}, std::string_view{"write"}));
    expect(ge(uv_available_parallelism(), 1u));
    expect(gt(uv_os_getpid(), static_cast<uv_pid_t>(0)));
    expect(gt(uv_hrtime(), std::uint64_t{0}));

    uv_utsname_t uname{};
    expect(eq(uv_os_uname(&uname), 0));
    expect(ne(std::string_view{uname.sysname}.size(), std::size_t{0}));

    struct in_addr addr{};
    expect(eq(uv_inet_pton(AF_INET, "127.0.0.1", &addr), 0));
    char ip[64]{};
    expect(eq(uv_inet_ntop(AF_INET, &addr, ip, sizeof(ip)), 0));
    expect(eq(std::string_view{ip}, std::string_view{"127.0.0.1"}));
}};

UTest loop_timer_idle_and_async{"event loop runs timer, idle and cross-thread async wakeup", tag{"api"}, [] {
    uv_loop_t loop{};
    expect(fatal(eq(uv_loop_init(&loop), 0)));

    struct State {
        int timer_hits = 0;
        int idle_hits = 0;
        int async_hits = 0;
        uv_timer_t timer{};
        uv_idle_t idle{};
        uv_async_t async{};
    } st;
    st.timer.data = &st;
    st.idle.data = &st;
    st.async.data = &st;

    expect(eq(uv_timer_init(&loop, &st.timer), 0));
    expect(eq(uv_idle_init(&loop, &st.idle), 0));
    expect(eq(uv_async_init(&loop, &st.async, [](uv_async_t* h) {
        auto* s = static_cast<State*>(h->data);
        ++s->async_hits;
        uv_close(reinterpret_cast<uv_handle_t*>(h), nullptr);
    }), 0));

    expect(eq(uv_idle_start(&st.idle, [](uv_idle_t* h) {
        auto* s = static_cast<State*>(h->data);
        if (++s->idle_hits >= 2) {
            uv_idle_stop(h);
            uv_close(reinterpret_cast<uv_handle_t*>(h), nullptr);
        }
    }), 0));

    expect(eq(uv_timer_start(&st.timer, [](uv_timer_t* h) {
        auto* s = static_cast<State*>(h->data);
        ++s->timer_hits;
        uv_close(reinterpret_cast<uv_handle_t*>(h), nullptr);
    }, 5, 0), 0));

    uv_thread_t thr{};
    expect(eq(uv_thread_create(&thr, [](void* arg) {
        uv_sleep(5);
        uv_async_send(static_cast<uv_async_t*>(arg));
    }, &st.async), 0));

    expect(eq(uv_run(&loop, UV_RUN_DEFAULT), 0));
    expect(eq(uv_thread_join(&thr), 0));
    expect(eq(uv_loop_close(&loop), 0));

    expect(eq(st.timer_hits, 1));
    expect(ge(st.idle_hits, 2));
    expect(eq(st.async_hits, 1));
}};

UTest tcp_loopback_echo{"TCP loopback server and client exchange ping", tag{"api"}, [] {
    uv_loop_t loop{};
    expect(fatal(eq(uv_loop_init(&loop), 0)));

    struct Ctx {
        uv_tcp_t server{};
        uv_tcp_t peer{};
        uv_tcp_t client{};
        uv_connect_t conn{};
        uv_write_t req{};
        std::string received;
        bool done = false;
    } ctx;
    ctx.server.data = &ctx;
    ctx.peer.data = &ctx;
    ctx.client.data = &ctx;

    expect(eq(uv_tcp_init(&loop, &ctx.server), 0));
    expect(eq(uv_tcp_init(&loop, &ctx.peer), 0));
    expect(eq(uv_tcp_init(&loop, &ctx.client), 0));

    struct sockaddr_in bind_addr{};
    expect(eq(uv_ip4_addr("127.0.0.1", 0, &bind_addr), 0));
    expect(eq(uv_tcp_bind(&ctx.server, reinterpret_cast<const struct sockaddr*>(&bind_addr), 0), 0));

    expect(eq(uv_listen(reinterpret_cast<uv_stream_t*>(&ctx.server), 4, [](uv_stream_t* srv, int status) {
        if (status < 0) return;
        auto* c = static_cast<Ctx*>(srv->data);
        if (uv_accept(srv, reinterpret_cast<uv_stream_t*>(&c->peer)) == 0) {
            using read_size_t = decltype([](auto fn) {
                return [&]<typename A, typename B, typename C>(void (*)(A, B, C)) -> B { return {}; }(fn);
            }(uv_read_cb{}));
            uv_read_start(
                reinterpret_cast<uv_stream_t*>(&c->peer),
                [](uv_handle_t*, std::size_t suggested, uv_buf_t* buf) {
                    static char storage[64];
                    buf->base = storage;
                    buf->len = suggested < sizeof(storage) ? suggested : sizeof(storage);
                },
                [](uv_stream_t* stream, read_size_t nread, const uv_buf_t* buf) {
                    auto* c = static_cast<Ctx*>(stream->data);
                    if (nread > 0) {
                        c->received.append(buf->base, static_cast<std::size_t>(nread));
                        if (c->received == "ping") {
                            c->done = true;
                            uv_read_stop(stream);
                            uv_close(reinterpret_cast<uv_handle_t*>(&c->peer), nullptr);
                            uv_close(reinterpret_cast<uv_handle_t*>(&c->client), nullptr);
                            uv_close(reinterpret_cast<uv_handle_t*>(&c->server), nullptr);
                        }
                    }
                });
        }
    }), 0));

    struct sockaddr_storage ss{};
    int namelen = static_cast<int>(sizeof(ss));
    expect(eq(uv_tcp_getsockname(&ctx.server, reinterpret_cast<struct sockaddr*>(&ss), &namelen), 0));

    expect(eq(uv_tcp_connect(&ctx.conn, &ctx.client, reinterpret_cast<const struct sockaddr*>(&ss),
                             [](uv_connect_t* req, int status) {
                                 if (status < 0) return;
                                 auto* c = static_cast<Ctx*>(req->handle->data);
                                 static char msg[] = "ping";
                                 uv_buf_t b = uv_buf_init(msg, 4);
                                 uv_write(&c->req, req->handle, &b, 1, nullptr);
                             }), 0));

    expect(eq(uv_run(&loop, UV_RUN_DEFAULT), 0));
    expect(eq(uv_loop_close(&loop), 0));
    expect(ctx.done);
    expect(eq(ctx.received, std::string{"ping"}));
}};

UTest fs_roundtrip{"synchronous filesystem write, stat, read and unlink round-trip", tag{"api"}, [] {
    uv_loop_t loop{};
    expect(fatal(eq(uv_loop_init(&loop), 0)));

    char tmp[256]{};
    std::size_t tlen = sizeof(tmp);
    expect(fatal(eq(uv_os_tmpdir(tmp, &tlen), 0)));
    const std::string path = std::string{tmp, tlen} + "/mwrap_libuv_test_" + std::to_string(uv_os_getpid()) + ".tmp";

    uv_fs_t req{};
    const uv_file fd = static_cast<uv_file>(
        uv_fs_open(&loop, &req, path.c_str(), UV_FS_O_CREAT | UV_FS_O_RDWR | UV_FS_O_TRUNC, 0600, nullptr));
    uv_fs_req_cleanup(&req);
    expect(fatal(ge(fd, static_cast<uv_file>(0))));

    static char payload[] = "hello libuv";
    uv_buf_t wbuf = uv_buf_init(payload, 11);
    expect(eq(uv_fs_write(&loop, &req, fd, &wbuf, 1, 0, nullptr), 11));
    uv_fs_req_cleanup(&req);

    expect(eq(uv_fs_fstat(&loop, &req, fd, nullptr), 0));
    expect(eq(req.statbuf.st_size, static_cast<std::uint64_t>(11)));
    uv_fs_req_cleanup(&req);

    char rdata[32]{};
    uv_buf_t rbuf = uv_buf_init(rdata, sizeof(rdata));
    expect(eq(uv_fs_read(&loop, &req, fd, &rbuf, 1, 0, nullptr), 11));
    uv_fs_req_cleanup(&req);
    expect(eq(std::string_view{rdata, 11}, std::string_view{"hello libuv"}));

    expect(eq(uv_fs_close(&loop, &req, fd, nullptr), 0));
    uv_fs_req_cleanup(&req);
    expect(eq(uv_fs_unlink(&loop, &req, path.c_str(), nullptr), 0));
    uv_fs_req_cleanup(&req);
    expect(eq(uv_loop_close(&loop), 0));
}};
