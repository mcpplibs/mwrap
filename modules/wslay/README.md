# wslay

[wslay](https://github.com/tatsuhiro-t/wslay) 1.1.1, built in: WebSocket (RFC 6455) in C — a frame API, and an event API
that runs the protocol (fragmentation, control frames, the closing handshake, masking) over callbacks that do the I/O.
`compat.wslay` builds `lib/` (MIT) from the release archive, and these units make it a module. Upstream record:
[upstreams/wslay](../../upstreams/wslay/upstream.toml).

| Feature | Modules |
|---|---|
| `wslay` | `import mcpplibs.mwrap.wslay;`: `wslay/wslay.h` and `wslay/wslayver.h`, re-exporting `mcpplibs.mwrap.wslay.macros` |

The macros are in `mcpplibs::mwrap::wslay::macros`: `WSLAY_VERSION`, the RSV bits, and `wslay_is_ctrl_frame`,
`wslay_get_rsv1`, `wslay_get_rsv2`, `wslay_get_rsv3` as `constexpr` functions. No macro has to stay one, so there is no
`<mwrap/wslay/macros.hpp>`.

```cpp
import mcpplibs.mwrap.wslay;

wslay_event_callbacks callbacks{};
callbacks.recv_callback = [](wslay_event_context_ptr, std::uint8_t* buffer, std::size_t length, int, void* user) -> std::ptrdiff_t {
    /* read from the socket; on EAGAIN: wslay_event_set_error(ctx, WSLAY_ERR_WOULDBLOCK), return -1 */ };
callbacks.send_callback = /* write to the socket */;
callbacks.on_msg_recv_callback = /* a whole message: arg->opcode, arg->msg, arg->msg_length */;
wslay_event_context_ptr ctx = nullptr;
wslay_event_context_server_init(&ctx, &callbacks, &connection);
// on readable: wslay_event_recv(ctx); on writable: wslay_event_send(ctx); wslay_event_want_read/want_write
```

## What to know

- **Frames only.** The HTTP upgrade (the `Sec-WebSocket-Key` handshake) happens before wslay is given the connection, and
  sockets, TLS and the event loop are the caller's. A client must give `genmask_callback` a random source.
- **The header's includes.** Upstream's `wslay.h` includes `<stdlib.h>` inside its `extern "C"` block, which GCC's
  C++ library refuses when it is the first include of it; `compat.wslay`'s `<wslay/wslay.h>` includes the three C headers
  first, so a unit may include it anywhere before the first import.
- **`ssize_t` on Windows.** The callbacks return `ssize_t`, which the Windows C library (MSVC ABI) does not declare:
  `compat.wslay`'s `<wslay/wslay.h>` declares it there as `ptrdiff_t` and includes upstream's header unchanged. Write a
  callback's return type as `std::ptrdiff_t`, the same type as `ssize_t` on every supported target, as the tests do.
- **A stable upstream.** wslay 1.1.1 is of 2020 and upstream has not changed since 2022; RFC 6455 does not change either.

Tests: [tests/](tests) (`python3 tools/test_module.py wslay`): RFC 6455's masked "Hello" byte for byte, frames read
back, a client and a server exchanging text, a binary message past 125 bytes, a ping and its pong and the closing
handshake, a protocol error answered with 1002, the macros, a header mix, and a compat header test. They open no socket.
Export audit: [surface.toml](surface.toml). Template: [templates/wslay](../../templates/wslay).
