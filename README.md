# mwrap

C++ module wrappers for established C and C++ infrastructure libraries, and the
home of the mwrap specification.

[简体中文](README.zh.md)

> Status: design stage. Nothing here is installable yet. The design is in
> [.agents/docs/2026-12-06-mwrap-design.md](.agents/docs/2026-12-06-mwrap-design.md) (Chinese).

## What this repository is for

- **Specification**: the rules a module wrapper follows (names, versions, macros, features, licensing).
- **Certified collection**: the package `mcpplibs.mwrap`, one feature per library, each release with a
  locked list of module versions and upstream versions.
- **Shared tooling**: export audits, template tests, release checks, reusable CI, and the procedure for
  adding a library.

Libraries come from three sources: wrappers built into this repository, official standalone
repositories (`mcpplibs/<lib>-m`), and certified third-party wrappers (`<owner>.mwrap.<lib>`).

## Layout

| Path | Purpose |
|---|---|
| `spec/` | Specification documents |
| `libs/` | Built-in wrappers, one directory per library |
| `tools/` | Shared tools |
| `tests/` | Cross-library tests |
| `docs/` | Contributor and maintainer guides |
| `.github/workflows/` | CI and reusable workflows |
| `.agents/` | Design records and skills |

These directories are placeholders for now.

## License

Wrapper contributions are under [Apache-2.0](LICENSE). Upstream libraries keep their own licenses.
