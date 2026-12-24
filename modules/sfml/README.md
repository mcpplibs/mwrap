# SFML

[SFML](https://www.sfml-dev.org) 3.0.2, built in: Simple and Fast Multimedia Library (`System`, `Window`, `Network`, `Graphics`, `Audio`).
The implementation is `compat.sfml@3.0.2` (Zlib license), reusing `compat.freetype`, `compat.flac`, `compat.vorbis`, `compat.ogg`, `compat.miniaudio`, `compat.stb` and `compat.opengl` (plus `compat.glx-runtime`, `compat.x11`, `compat.xcursor`, `compat.xi`, `compat.xrandr`, `compat.xorgproto` and `compat.libudev` on Linux); these units make it a C++23 module.
Upstream record: [upstreams/sfml](../../upstreams/sfml/upstream.toml).

> Pinned to **3.0.2** rather than **3.1.0**: SFML 3.1.0 unconditionally requires Mbed TLS built with `MBEDTLS_THREADING_C` + `MBEDTLS_THREADING_ALT` (and `libssh2` for SFTP), whereas the collection's shared `compat.mbedtls@3.6.8` is built without `MBEDTLS_THREADING_C`.

| Feature | What it adds |
|---|---|
| `sfml` | the modules below |

Modules:

- [`import mcpplibs.mwrap.sfml;`](src/sfml.cppm) — exports `sf` and its public namespaces (`sf::Clipboard`, `sf::Glsl`, `sf::Joystick`, `sf::Keyboard`, `sf::Listener`, `sf::Literals`, `sf::Mouse`, `sf::PlaybackDevice`, `sf::Sensor`, `sf::Style`, `sf::Touch`, `sf::Vulkan`) and re-exports `mcpplibs.mwrap.sfml.macros`
- [`import mcpplibs.mwrap.sfml.macros;`](src/macros.cppm) — `SFML_VERSION_MAJOR`, `SFML_VERSION_MINOR`, `SFML_VERSION_PATCH`, `SFML_VERSION_IS_RELEASE`

The macro that has to stay a macro: [`<mwrap/sfml/macros.hpp>`](../../include/mwrap/sfml/macros.hpp) (`SFML_DEFINE_DISCRETE_GPU_PREFERENCE`; include before the imports).

`SFML_STATIC` is defined automatically in the module global fragments and in `compat.sfml`; when mixing raw `<SFML/...>` headers with the module, define `SFML_STATIC` before including them on Windows.

Templates: [`sfml`](../../templates/sfml) (`mcpp new app --template mcpplibs.mwrap@<version>:sfml`).

Tests: [tests/](tests) (`python3 tools/test_module.py sfml`). The tests are headless and do not open a window, GPU context or audio device.
