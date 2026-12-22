# trantor

[Trantor](https://github.com/an-tao/trantor) 1.5.29, built in: the non-blocking TCP library under Drogon (event loops,
TCP server and client, timers, asynchronous logging, hashes). `compat.trantor` builds the library (BSD-3-Clause; wepoll,
BSD-2-Clause, on Windows) from the release archive, and these units make it a module. Upstream record:
[upstreams/trantor](../../upstreams/trantor/upstream.toml).

| Feature | Modules |
|---|---|
| `trantor` | `import mcpplibs.mwrap.trantor;`: the public headers' `trantor` and `trantor::utils` names, re-exporting `mcpplibs.mwrap.trantor.macros` |

```cpp
import std;
#include <mwrap/trantor/macros.hpp>   // LOG_INFO and friends; before the first import of a module that uses std
import mcpplibs.mwrap.trantor;

trantor::EventLoop loop;
trantor::TcpServer server(&loop, trantor::InetAddress(8888), "echo");
server.setRecvMessageCallback([](const trantor::TcpConnectionPtr& conn, trantor::MsgBuffer* buf) {
    conn->send(buf->peek(), buf->readableBytes());
    buf->retrieveAll();
});
server.start();
LOG_INFO << "listening on " << server.ipPort();
loop.loop();
```

## What to know

- **No TLS.** The library is built with upstream's TLS provider `None` (`trantor::utils::tlsBackend()` answers
  `"None"`): asking for TLS (`startEncryption()`, `enableSSL()`, a `TLSPolicy`) throws `std::runtime_error("SSL is not
  supported")`, as upstream's own build without OpenSSL or Botan does.
  A TLS build links OpenSSL, whose package (`compat.openssl`) is maintained in mcpp-index, outside this repository.
- **Logging is macros.** `LOG_TRACE`, `LOG_DEBUG`, `LOG_INFO`, `LOG_WARN`, `LOG_ERROR`, `LOG_FATAL`, `LOG_SYSERR`, their
  `LOG_COMPACT_*`, `LOG_*_TO` and `DLOG_*` forms cannot be exported by a module: they are upstream's definitions in
  `<mwrap/trantor/macros.hpp>`. The constants are in `mcpplibs::mwrap::trantor::macros`.
- **System resolver.** `trantor::Resolver` uses `getaddrinfo()` on its own threads; upstream's c-ares and spdlog options
  are off.
- **Not part of the module:** `trantor::detail`, and the headers under `net/inner/`, which upstream does not install.
- **Link libraries** come with the package: `-pthread` on Linux, `ws2_32`, `rpcrt4` and `advapi32` on Windows.

Tests: [tests/](tests) (`python3 tools/test_module.py trantor`); they use the loopback interface only. Export audit:
[surface.toml](surface.toml). Template: [templates/trantor](../../templates/trantor).
