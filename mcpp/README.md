# mcpp

What this repository keeps for the [mcpp](https://github.com/mcpp-community/mcpp) build tool and its package index, apart from
the collection's own package (`mcpp.toml`, `src/`, `modules/`).

| Directory | What |
|---|---|
| [`index/`](index/README.md) | the `compat.*` package descriptors the collection needs, in the layout of mcpp-index; written here, mirrored into mcpp-index |

Build plugins may be kept here later. This is not mcpp's state directory `.mcpp/` (machine state, ignored by git), and `xpkgs/`
(the installed payloads, in mcpp's terms) is not used. The rules are in
[docs/collection.md](../docs/collection.md#the-compat-descriptors).
