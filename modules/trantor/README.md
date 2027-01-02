# trantor

[Trantor](https://github.com/an-tao/trantor) 1.5.29, built in: the non-blocking TCP library under Drogon (event loops,
TCP server and client, timers, asynchronous logging, hashes). `compat.trantor` builds the library (BSD-3-Clause; wepoll,
BSD-2-Clause, on Windows) from the release archive, and these units make it a module. Upstream record:
[upstreams/trantor](../../upstreams/trantor/upstream.toml).

| Feature | Modules |
|---|---|
| `trantor` | `import mcpplibs.mwrap.trantor;`: the public headers' `trantor` and `trantor::utils` names, re-exporting `mcpplibs.mwrap.trantor.macros` |
| `trantor-openssl` | `trantor` with TLS: the same module and names, the library built with its OpenSSL provider over `compat.openssl` (3.5 LTS) |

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

- **TLS is the `trantor-openssl` feature.** `TcpServer::enableSSL()`, `TcpClient::enableSSL()` and
  `TcpConnection::startEncryption()` take a `TLSPolicy`; `utils::tlsBackend()` answers `"OpenSSL"`. Without the feature
  the library has no TLS provider (`tlsBackend()` answers `"None"`), asking for TLS throws `std::runtime_error("SSL is
  not supported")`, and OpenSSL is not built. A client made with `TLSPolicy::defaultClientPolicy("host")` checks the
  certificate against the system's store and the host name; `setCaPath()` chooses another store, a file or a directory.

  ```cpp
  auto policy = trantor::TLSPolicy::defaultServerPolicy("server.crt", "server.key");
  server.enableSSL(policy);  // before server.start()
  ```
- **The system store** is what a policy reads with `setUseSystemCertStore(true)`, as `defaultClientPolicy()` does:

  | Platform | Store |
  |---|---|
  | Linux, macOS | The first of these files that exists: `/etc/ssl/certs/ca-certificates.crt`, `/etc/pki/tls/certs/ca-bundle.crt`, `/etc/ssl/ca-bundle.pem`, `/etc/pki/ca-trust/extracted/pem/tls-ca-bundle.pem`, `/etc/ssl/cert.pem`. macOS's Keychain is not read. |
  | Windows | The Windows certificate store. |

  On Linux and macOS, when `SSL_CERT_FILE` or `SSL_CERT_DIR` is set, no file of the list is loaded: OpenSSL reads what
  the variables name, and its compiled-in default for the one that is not set. The compiled-in directory
  (`/usr/local/ssl`, from `compat.openssl`) is otherwise read only when none of the files exists.
- **A patched `compat.trantor`.** The list is a [patch](patches/0001-system-ca-bundle.patch) on the feature's dependency
  edge; `compat.trantor` by itself is upstream's. mcpp holds one variant of a package in a program, so a program that
  also reaches `compat.trantor` without the patch (directly, or through `compat.drogon`) is refused. Its own manifest
  then states the variant for every edge, with a copy of the patch:

  ```toml
  [dependencies]
  compat.trantor = { version = "1.5.29", override = true, patches = ["patches/0001-system-ca-bundle.patch"], patch_root = "trantor-1.5.29" }
  ```
- **Logging is macros.** `LOG_TRACE`, `LOG_DEBUG`, `LOG_INFO`, `LOG_WARN`, `LOG_ERROR`, `LOG_FATAL`, `LOG_SYSERR`, their
  `LOG_COMPACT_*`, `LOG_*_TO` and `DLOG_*` forms cannot be exported by a module: they are upstream's definitions in
  `<mwrap/trantor/macros.hpp>`. The constants are in `mcpplibs::mwrap::trantor::macros`.
- **System resolver.** `trantor::Resolver` uses `getaddrinfo()` on its own threads; upstream's c-ares and spdlog options
  are off.
- **openkal.** The library builds for `x86_64-openkal`. A socket bound to port 0 reports port 0 there, so listen on a
  port you name.
- **Not part of the module:** `trantor::detail`, and the headers under `net/inner/`, which upstream does not install.
- **Link libraries** come with the package: `-pthread` on Linux, `ws2_32`, `rpcrt4`, `advapi32`, `crypt32` and `secur32` on Windows.

Tests: [tests/](tests) (`python3 tools/test_module.py trantor`); they use the loopback interface only. Export audit:
[surface.toml](surface.toml). Template: [templates/trantor](../../templates/trantor).
