# The mwrap collection

[简体中文](zh/collection.md)

> Draft. Points marked *proposed* await review; the rest is how the repository already works.
> The design and its reasons: [.agents/docs/2026-12-06-mwrap-design.md](../.agents/docs/2026-12-06-mwrap-design.md).

The [mwrap specification](../spec/mwrap.md) says how any C or C++ library is wrapped as C++
modules, and it stays open: anyone may publish and maintain a wrapper of their own under it, as
`<owner>.mwrap.<lib>` in mcpp-index. This document is narrower. It is about the collection that
mcpplibs maintains, `mcpplibs.mwrap`: which libraries it has, where their wrappers live, and how a
library joins.

## One package, one feature per library

A consumer depends on the collection at one version and turns on the libraries it uses:

```toml
[dependencies]
mcpplibs.mwrap = { version = "2026.12.12.1", features = ["zlib", "lz4", "cjson"] }
```

`import mcpplibs.mwrap;` is the umbrella: the module re-exports the module of every feature that is on
(`src/mwrap.cppm`, written by `tools/gen_umbrella.py` from `mcpp.toml`; mcpp defines `MCPP_FEATURE_<NAME>`
for each active feature). With several features on, import the modules you use instead, so that the names of
different libraries stay apart; `tests/all-features` turns the built-in libraries on at once and imports the
umbrella, and what it leaves out is listed there with the reason (today: `xxhash` beside `lz4` or `libarchive`,
which put their own `xxhash.h` on the include path, fixed in mcpp-index#1017; `imgui`, below).

An executable that uses `imgui` on Linux is refused by mcpp 2026.11.27.1 and later (the runtime closure check):
`libX11.so.6` (and Xext, xcb, Xau, Xdmcp) is linked from `compat.x11`, which `compat.glfw` builds and mcpp deploys
beside the program, and loaded from `xim:libX11`, because the GL farm of `compat.glx-runtime` (it closes its members'
needs from the `xim:graphics` stack) is ahead of `$ORIGIN` in `DT_RPATH`. The file the link read is not the file the
loader loads. It does not depend on the other libraries that are on. The fix is in mcpp (mcpp#1073: a package's
run-time search directories follow `$ORIGIN`, as the SubOS view already does); until a release has it, `tests/all-features`
leaves `imgui` out.

The module of a library is `mcpplibs.mwrap.<lib>`, its macro constants are in
`mcpplibs::mwrap::<lib>::macros`, its remaining macros in `<mwrap/<lib>/macros.hpp>`. Upstream
names are unchanged. No library is on by default, and a feature is never removed. A library's
templates are `templates/<lib>` and `templates/<lib>-<name>`:
`mcpp new app --template mcpplibs.mwrap@2026.12.12.1:zlib`.

## Two kinds of library

| Kind | Where the wrapper is | What the feature does |
|---|---|---|
| builtin | this repository: `modules/<lib>/`, `upstreams/<lib>/`, `include/mwrap/<lib>/`, `templates/<lib>*` | compiles the units of `modules/<lib>/src` over `compat.<lib>` |
| standalone | a repository of its own under the organization, `mcpplibs/<lib>-m`, package `mcpplibs.mwrap.<lib>` | depends on that package at one version |

A library is built in unless its wrapper is complex. Complex means any of: vendored upstream
sources, a `build.mcpp` (generation, adaptation), patches or a port layer, build-time tools or
plugins, dependencies that differ by target, or a size and feature matrix that would dominate the
collection's CI. opencv-m and ffmpeg-m are the typical standalone wrappers. A standalone wrapper's
package version follows upstream (the specification's rule); a built-in library's upstream version
is a pin in `upstreams/<lib>/upstream.toml`, moved by a collection release.

To a consumer the two are the same: a feature and a module name.

## How a library joins

- **A new wrapper** is written here, built in (`tools/new_lib.py builtin`), or, when it is complex,
  as a new repository `mcpplibs/<lib>-m` that the collection wires in as a standalone feature.
- **An existing wrapper**, the organization's own or a personal `<owner>.mwrap.<lib>`, joins by
  bringing its implementation here (`tools/migrate_repo.py`): its units, tests, templates and upstream
  documents move into the repository, its module names become `mcpplibs.mwrap.<lib>`, and the
  collection maintains it from then on. A complex one moves to a repository under mcpplibs instead.
  The collection does not depend on a personal repository.
- The original repository and its published packages are not changed by joining: a personal
  wrapper may go on as it was under the specification.

The upstream, for every library:

- is an established library: not created recently (*proposed:* at least three years since its
  first stable release, counted over the project's whole lineage), widely used (many stars, or the
  equivalent standing: packaged by Debian, vcpkg, Conan or Homebrew, a dependency of well-known
  projects);
- is infrastructure: a library other libraries and programs use as a part (compression, hashing
  and cryptography, parsing and serialization, databases, networking, text and encodings, image
  and audio codecs, memory and concurrency, mathematics and geometry, scripting, system), not an
  application;
- is maintained, under a license compatible with the Apache-2.0 wrapper, and does not ship C++
  modules of its own.

A new library does not need the collection: it ships modules in its own repository under its own
name, as `fmtlib.fmt` and `nlohmann.json` do in the index. For an existing personal wrapper, its
stars are a reference for the reviewers, not a rule.

## The simple official repositories moved in

The organization's wrappers that are not complex were brought in at their release tags (28 of
them), and the personal pilot `Sunrisepeak/sqlite3-m` with them; 20 complex ones stay standalone.
Each built-in library records `migrated-from = "<repo>@<tag>"`. After the move:

- the moved repositories are archived (read-only), and their published packages
  `mcpplibs.mwrap.<lib>` stay in mcpp-index, installable, at the versions they have;
- new work on those wrappers happens here, and reaches users through the collection;
- one program does not link the collection's `mcpplibs.mwrap.<lib>` and the old package of the same
  name together: two modules of one name are refused. A program moves from the old package to the
  collection's feature in one step.

## For agents

The collection answers `mcpp info mcpplibs.mwrap --agent-skill-doc` with [skill.md](skill.md) (`[package]
agent_skill_doc`, mcpp 2026.12.6.1 and later). A package has one sheet, so it is the way in, not a page per
library: how to turn a feature on, what a wrapper looks like, the feature list (written by
`tools/gen_readme.py` from the catalog and the manifest), and where a library's page
(`modules/<lib>/README.md`), tests and templates are. A standalone library's own sheet is its repository's.
The sheet, the READMEs' prompts and the contribution prompt are English in both languages.

## Versions

The collection has its own version, unrelated to any upstream version. Each version locks one list:
the upstream pin of every built-in library and the package version of every standalone one.
`catalog.toml` at a release tag is that list. Everything admitted between two releases ships in the
next one. The version is a calendar version written as mcpp's is, `YYYY.M.D.N`: the day of the release and its
number that day, without zero padding (`2026.12.12.1`, then `2026.12.12.2` for a second release that day).
Releases keep a fixed cadence and a freeze in which every library passes on Linux, macOS and Windows. *Proposed:* a library that
fails at the freeze keeps its previous pin; a security fix may be released outside the cadence.

A program that needs another upstream version of a standalone library depends on its package
instead of the collection.

## States

| State | Where | Meaning |
|---|---|---|
| candidate | this repository, `status = "candidate"` | tested here, not yet admitted; a release refuses it |
| certified | a release's catalog | shipped with that release |

A library added by a reviewed pull request is certified; `candidate` is for one to be tested here
before the decision.

## Roles

| Role | Answers for | Named in |
|---|---|---|
| repository maintainer | the specification, the tools, CI, admission, releases | [maintainers.md](maintainers.md) |
| wrapper maintainer | one built-in library | `maintainers` of its catalog entry |
| standalone maintainers | one standalone repository | that repository |
| upstream | the library itself | the catalog's title, version and homepage, and the upstream record; naming it implies no endorsement |
