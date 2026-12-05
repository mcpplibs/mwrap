# The mwrap collection

[简体中文](zh/collection.md)

> Draft. Points marked *proposed* await review; the rest is how the repository already works.
> The design and its reasons: [.agents/docs/2026-12-06-mwrap-design.md](../.agents/docs/2026-12-06-mwrap-design.md).

The [mwrap specification](../spec/mwrap.md) says how any C or C++ library is wrapped as C++
modules, and anyone may publish a wrapper under it (`<owner>.mwrap.<lib>`). This document is about
something narrower: which wrappers the collection `mcpplibs.mwrap` admits, and how.

## One package, one feature per library

A consumer depends on the collection at one version and turns on the libraries it uses:

```toml
[dependencies]
mcpplibs.mwrap = { version = "0.1.0", features = ["zlib", "cjson", "sqlite3"] }
```

The module of a library is `mcpplibs.mwrap.<lib>`, its macro constants are in
`mcpplibs::mwrap::<lib>::macros`, its remaining macros in `<mwrap/<lib>/macros.hpp>`. Upstream
names are unchanged. No library is on by default, and a feature is never removed.

## Three kinds of library

| Kind | Where the wrapper is | What the feature does | Its versions |
|---|---|---|---|
| builtin | this repository, `modules/<lib>/`, over `compat.<lib>` | compiles the units of `modules/<lib>/src` | an upstream pin in `upstreams/<lib>/`, moved by a collection release |
| official | its own repository `mcpplibs/<lib>-m`, package `mcpplibs.mwrap.<lib>` | depends on that package at one version | the package follows upstream (the specification's rule) |
| third-party | its author's repository, package `<owner>.mwrap.<lib>` | compiles a naming layer that imports the package at one release tag and exports its names as `mcpplibs.mwrap.<lib>` | the author's; the collection pins one |

To a consumer the three are the same: a feature and a module name. Which kind a library is shows
only in the catalog.

A library is built in when its wrapper is plain module units and macro mappings over an existing
`compat.<lib>`: no vendored upstream sources, no `build.mcpp`, one active major line. A library
that needs more (vendored sources, code generation, a large feature matrix, its own release
cadence) has its own repository. A built-in library that grows moves to its own repository and
keeps its feature and module name; so does a third-party library the organization takes over.

## Versions

The collection has its own version, unrelated to any upstream version. Each version of the
collection locks one list: for every library, the package version (official, third party) or
upstream pin (builtin) it ships. `catalog.toml` at a release tag is that list. Everything admitted
between two releases ships in the next one.

*Proposed:* calendar versions `YYYY.M.N`; a fixed cadence with a freeze in which every library
passes on Linux, macOS and Windows; a library that fails at the freeze keeps its previous pin;
a security fix may be released outside the cadence.

A program that needs another upstream version of an official library depends on that library's
own package instead of the collection.

## What is admitted

The upstream, for every kind:

- is an established library: not created recently (*proposed:* at least three years since its
  first stable release, counted over the project's whole lineage), widely used (many stars, or the
  equivalent standing: packaged by Debian, vcpkg, Conan or Homebrew, a dependency of well-known
  projects);
- is infrastructure: a library other libraries and programs use as a part (compression, hashing
  and cryptography, parsing and serialization, databases, networking, text and encodings, image
  and audio codecs, memory and concurrency, mathematics and geometry, scripting, system), not an
  application or a large framework;
- is maintained, under a license compatible with the Apache-2.0 wrapper, and does not ship C++
  modules of its own.

A new library does not need the collection: it ships modules in its own repository under its own
name, as `fmtlib.fmt` and `nlohmann.json` do in the index.

A third-party wrapper in addition:

- is a wrapper people use: more than 100 stars on its own repository is the reference, not a
  rule; the repository maintainers decide, and a library they have admitted is not held to it;
- is published with immutable `mwrap-<version>` tags (registered in mcpp-index as
  `<owner>.mwrap.<lib>`; until it is, the collection pins its release tag by `git`);
- passes the collection's gates: the export audit, its tests and template, CI on the three
  platforms, a bilingual README;
- *proposed:* has no `build.mcpp`, or one that is reviewed on its own; its pinned archive is
  mirrored where the organization controls it; every new pin is reviewed again.

## States

| State | Where | Meaning |
|---|---|---|
| registered | mcpp-index | installable; anyone may register a wrapper |
| candidate | this repository, `status = "candidate"` | tested here, not yet admitted; a release refuses it |
| certified | a release's catalog | shipped with that release |

A library added by a reviewed pull request is admitted (certified); `candidate` is for one that
is to be tested here before the decision. The third-party pilot, `sqlite3`
(`sunrisepeak.mwrap.sqlite3`), is admitted: its repository is new and below 100 stars, which the
review accepted, and it is pinned by its release tag until it is registered in the index.

## Roles

| Role | Answers for | Named in |
|---|---|---|
| repository maintainer | the specification, the tools, CI, admission, releases | [maintainers.md](maintainers.md) |
| wrapper maintainer | one built-in library, or the certification of one third-party library | `maintainers` of the library's catalog entry |
| upstream | the library itself | the catalog's title, version and the upstream record; naming it implies no endorsement |
