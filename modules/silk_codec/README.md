# silk_codec

[foyoux/silk-codec](https://github.com/foyoux/silk-codec) (`SKP_Silk_SDK`) `2022.1.23`, built in: pure-C99 SILK audio codec library.
The implementation is `compat.silk-codec@2022.1.23`; these units expose it as C++ modules:

- `mcpplibs.mwrap.silk_codec` (re-exports `mcpplibs.mwrap.silk_codec.macros`)
- `mcpplibs.mwrap.silk_codec.macros` (`SILK_MAX_FRAMES_PER_PACKET`, `SKP_SILK_*` error codes, `SKP_TRUE`/`SKP_FALSE`, and `SKP_*` scalar aliases/limits)

Enable with `features = ["silk_codec"]` on `mcpplibs.mwrap`.
