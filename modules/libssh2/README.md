# libssh2

[libssh2](https://github.com/libssh2/libssh2) 1.11.1, built in: client-side C library implementing the SSH2 protocol,
channels, SFTP, SCP, public-key and `known_hosts` management (BSD-3-Clause). `compat.libssh2` builds statically
in-graph using `compat.mbedtls` (3.6.8) and `compat.zlib` (1.3.2 or a later 1.x) across Linux, macOS and Windows. Upstream record:
[upstreams/libssh2](../../upstreams/libssh2/upstream.toml).

| Feature | Modules |
|---|---|
| `libssh2` | `import mcpplibs.mwrap.libssh2;`: `<libssh2.h>`, `<libssh2_sftp.h>`, `<libssh2_publickey.h>` (`libssh2_*`, `LIBSSH2_*`), re-exporting `mcpplibs.mwrap.libssh2.macros` |

All portable value macros (`LIBSSH2_VERSION_*`, `LIBSSH2_ERROR_*`, `LIBSSH2_FLAG_*`, `LIBSSH2_FX*`, `LIBSSH2_SFTP_*`,
`LIBSSH2_KNOWNHOST_*`, `LIBSSH2_METHOD_*`, `LIBSSH2_HOSTKEY_*`, `LIBSSH2_TRACE_*`) and 56 function-like convenience
macros (`LIBSSH2_SFTP_S_IS*`, `LIBSSH2_SOCKET_CLOSE`, `libssh2_session_*`, `libssh2_channel_*`, `libssh2_sftp_*`,
`libssh2_userauth_*`, `libssh2_publickey_add`/`remove`, `libssh2_scp_send`) are exported from
`mcpplibs::mwrap::libssh2::macros` as constants or `inline` functions. No `macros.hpp` is needed.

```cpp
import std;
import mcpplibs.mwrap.libssh2;

int main() {
    libssh2_init(0);
    std::println("libssh2 {} (mbedTLS engine={})", libssh2_version(0),
                 libssh2_crypto_engine() == libssh2_mbedtls);
    libssh2_exit();
}
```

## What to know

- **Skipped macros.** Include guards (`LIBSSH2_H`, `LIBSSH2_SFTP_H`, `LIBSSH2_PUBLICKEY_H`), `LIBSSH2_DEPRECATED`, the
  16 C callback-declaration macros (`LIBSSH2_*_FUNC`), and `libssh2_publickey_attribute_fast` (trailing-comma
  initializer macro) are skipped in [surface.toml](surface.toml).
- **In-graph crypto & compression.** `compat.libssh2` depends on `compat.mbedtls@3.6.8` and `compat.zlib` (1.3.2 or a later 1.x); no
  system OpenSSL or host SDK is required.
- **`libssh2_publickey_add` / `remove` parameter type.** Declared with `const unsigned char* name` to match the
  underlying `*_ex` prototypes directly (with `::strlen` cast internally).
- **Every `#include` before the first `import`.** Including the raw headers before `import mcpplibs.mwrap.libssh2;`
  names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py libssh2`): init/version/mbedTLS engine, session options, banner,
supported algorithms and compression flag, `known_hosts` add/check/writeline, `base64_decode`, SFTP/channel macros,
and header mix. Export audit: [surface.toml](surface.toml). Template: [templates/libssh2](../../templates/libssh2).
