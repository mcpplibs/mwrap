# c_ares

[c-ares](https://github.com/c-ares/c-ares) 1.34.9, built in: the asynchronous DNS resolver. `compat.c-ares` builds the
library (`src/lib/`, MIT) from the release archive with a frozen `ares_config.h` for each operating system, and these units
make it a module. Upstream record: [upstreams/c_ares](../../upstreams/c_ares/upstream.toml).

| Feature | Modules |
|---|---|
| `c_ares` | `import mcpplibs.mwrap.c_ares;`: `ares.h` with `ares_dns_record.h` and `ares_version.h`, re-exporting `mcpplibs.mwrap.c_ares.macros` |

The package is `compat.c-ares` and the feature is `c_ares` (a feature is `[a-z][a-z0-9_]*`). The macros are in
`mcpplibs::mwrap::c_ares::macros`: the version, the option, flag and address-info constants, and `ARES_GETSOCK_READABLE`
and `ARES_GETSOCK_WRITABLE` as `constexpr` functions. No macro has to stay one, so there is no `<mwrap/c_ares/macros.hpp>`.

```cpp
import mcpplibs.mwrap.c_ares;
namespace macros = mcpplibs::mwrap::c_ares::macros;

ares_library_init(macros::ARES_LIB_INIT_ALL);
ares_channel_t* channel = nullptr;
ares_init_options(&channel, nullptr, 0);
ares_set_servers_csv(channel, "192.0.2.1,[2001:db8::1]:5353");
// ... ares_getaddrinfo(), ares_query_dnsrec(), then ares_destroy(channel); ares_library_cleanup();
```

## What to know

- **System types are not re-exported.** The interface names `struct sockaddr`, `struct hostent`, `struct timeval`,
  `fd_set` and `ares_socket_t`'s underlying type, which belong to the platform's headers. To read `ai_addr` of an
  `ares_addrinfo_node` or to call `select()`, put the platform's own `#include` before the first `import`
  (`<sys/socket.h>`, `<netinet/in.h>`, `<arpa/inet.h>`; `<winsock2.h>`, `<ws2tcpip.h>` on Windows), as
  [the getaddrinfo test](tests/getaddrinfo_test.cpp) does.
- **No event thread.** The descriptor's `ares_config.h` leaves `CARES_THREADS` off, so `ARES_OPT_EVENT_THREAD`
  answers `ARES_ENOTIMP`. Drive a channel yourself: `ares_fds()` or `ares_getsock()`, `ares_timeout()`, then
  `ares_process_fd()` (this is how gRPC uses the library).
- **A portable configuration.** The snapshots are those gRPC builds with (96 `HAVE_*` of the 143 the upstream template
  knows), so the library takes its portable paths, `poll` for one, where upstream's own build would pick `epoll`.
- **Two headers are not part of the module.** `ares_dns.h` (upstream: "do not use the macros within this header", it
  may be removed) and `ares_nameser.h` (it defines the `ns_*`, `T_*` and `C_*` names only where the platform has no
  `<arpa/nameser.h>`, so its surface differs from one system to the next). `ares_dns_record.h` covers the same ground
  (`ARES_REC_TYPE_MX`, `ARES_CLASS_IN`, ...).
- **Link libraries** come with the package: `-lpthread` on Linux, `-lresolv` on macOS, `ws2_32` and `iphlpapi` on Windows.

Tests: [tests/](tests) (`python3 tools/test_module.py c_ares`); they use no network. Export audit:
[surface.toml](surface.toml). Template: [templates/c_ares](../../templates/c_ares).
