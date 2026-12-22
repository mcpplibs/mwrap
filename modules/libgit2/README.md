# libgit2

[libgit2](https://github.com/libgit2/libgit2) 1.9.7, built in: Git as a library. A program clones and fetches (shallow, or one
commit by its name), checks out, reads and writes objects, commits, merges and diffs, with no `git` on the machine.
`compat.libgit2` builds it from the release archive over `compat.zlib`, `compat.llhttp` and, on Linux and in an ok image,
`compat.mbedtls` and `compat.pcre2`; macOS and Windows use the PCRE2 the archive carries. Upstream record:
[upstreams/libgit2](../../upstreams/libgit2/upstream.toml).

| Feature | Modules |
|---|---|
| `libgit2` | `import mcpplibs.mwrap.libgit2;`: `<git2.h>` and `<git2/sys/*.h>`, re-exporting `mcpplibs.mwrap.libgit2.macros` |

The macros are in `mcpplibs::mwrap::libgit2::macros` under their own names: the constants (`GIT_OID_SHA1_HEXSIZE`,
`LIBGIT2_VERSION`, `GIT_*_OPTIONS_VERSION`), the initializers, each a constant of the type it initializes
(`GIT_CLONE_OPTIONS_INIT`), the type names of the deprecated API (`git_otype`), and the computing ones as functions
(`GIT_INDEX_ENTRY_STAGE`, `GIT_ATTR_IS_TRUE`, `LIBGIT2_VERSION_CHECK`).

```cpp
import std;
import mcpplibs.mwrap.libgit2;

using namespace mcpplibs::mwrap::libgit2::macros;

int main() {
    git_libgit2_init();
    git_clone_options options = GIT_CLONE_OPTIONS_INIT;
    options.fetch_opts.depth = 1;
    options.fetch_opts.proxy_opts.type = GIT_PROXY_AUTO;
    git_repository* repo = nullptr;
    if (git_clone(&repo, "https://github.com/mcpplibs/mwrap", "mwrap", &options) < 0)
        std::println("{}", git_error_last()->message);
    git_repository_free(repo);
    git_libgit2_shutdown();
}
```

## What to know

- **HTTPS** is Mbed TLS on Linux and in an ok image, SecureTransport on macOS and WinHTTP on Windows. Mbed TLS reads the roots of
  `/etc/ssl/certs/ca-certificates.crt`; where a system keeps them elsewhere, state the file:
  `git_libgit2_opts(GIT_OPT_SET_SSL_CERT_LOCATIONS, file, nullptr)`.
- **A network stack of your own** takes the place of these: `git_transport_register`, `git_smart_subtransport_definition` and
  `git_stream_register` (`<git2/sys/transport.h>`, `<git2/sys/stream.h>`) are exported.
- **The proxy** of the environment and of `git config` is used when the options say `GIT_PROXY_AUTO`; the default is none.
- **The machine's git configuration applies**, `core.autocrlf` of Git for Windows among it: a checkout there writes `\r\n`. A program
  that wants the bytes that were committed leaves it out: `git_libgit2_opts(GIT_OPT_SET_SEARCH_PATH, level, "")` for each level.
- **SSH** is not built in, and credential helpers are not run: a private repository needs a `credentials` callback.
- **License.** GPL-2.0 with a linking exception: a program linked with it may be distributed under any terms; a changed libgit2
  may not. The text is retained in [upstreams/libgit2](../../upstreams/libgit2).
- **`<git2/sys/stream.h>` as a header on Windows** needs `ssize_t` declared before it (`typedef SSIZE_T ssize_t;`, `<BaseTsd.h>`):
  the header names the type and the Windows SDK does not declare it. The module needs nothing.
- **Every `#include` before the first `import`.** `<git2.h>` beside the module names the same entities
  ([the header-mix test](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py libgit2`): a history written and read, a clone taken to a commit, a transport
supplied by the program, the macros, header mix, and a compat header test. Export audit: [surface.toml](surface.toml). Template:
[templates/libgit2](../../templates/libgit2).
