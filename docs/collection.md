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
mcpplibs.mwrap = { version = "2026.12.28.1", features = ["zlib", "lz4", "cjson"] }
```

`import mcpplibs.mwrap;` is the umbrella: the module re-exports the module of every feature that is on
(`src/mwrap.cppm` re-exports `mcpplibs.mwrap.enabled`, which the collection's `build.mcpp` writes for the
features of the build, so it names no library that is off and holds no conditional import). With several features on, import the modules you use instead, so that the names of
different libraries stay apart; `tests/all-features` turns every built-in library on at once and imports the umbrella (GCC and Clang, CI on four
legs); a library left out of it is listed there with its reason, and none is today. Two clashes it found are fixed
upstream: `xxhash` beside `lz4` or `zstd` (their own `xxhash.h` was on the include path; mcpp-index#1017) and every
executable that links glfw or the GL runtime on Linux, such as `imgui` and `slint` (the GL farm of
`compat.glx-runtime` was ahead of `$ORIGIN` in `DT_RPATH`, so the loader answered with another `libX11.so.6` than the
one the link read; mcpp 2026.12.12.1, mcpp#1073). The collection's `[package] mcpp` is therefore `>=2026.12.12.1`.

The module of a library is `mcpplibs.mwrap.<lib>`, its macro constants are in
`mcpplibs::mwrap::<lib>::macros`, its remaining macros in `<mwrap/<lib>/macros.hpp>`. Upstream
names are unchanged. No library is on by default, and a feature is never removed. A library's
templates are `templates/<lib>` and `templates/<lib>-<name>`:
`mcpp new app --template mcpplibs.mwrap@2026.12.28.1:zlib`.

## Two kinds of library

| Kind | Where the wrapper is | In the collection |
|---|---|---|
| builtin | this repository: `modules/<lib>/`, `upstreams/<lib>/`, `include/mwrap/<lib>/`, `templates/<lib>*` | a feature: compiles the units of `modules/<lib>/src` over `compat.<lib>` |
| standalone | a repository of its own, `mcpplibs/<lib>-m` (package `mcpplibs.mwrap.<lib>`) or a developer's `<owner>/<lib>-m` | the organization's: a feature that only forwards the package, pinned to one release by the collection's version, with `modules/<lib>/README.md`; a developer's: listed (README tables, the sheet) |

A library is built in unless its wrapper is complex. The decision is about the wrapper's
maintenance surface, not the presence of a file kind: a wrapper is not complex when its
implementation can be a `compat.<lib>` descriptor (the upstream release archive, source globs,
flags, generated files and at most a small install hook), the wrapper keeps only module units,
macro mappings and a small adaptation source under `modules/<lib>/src/`, and it needs no
`build.mcpp`, build-time tool or plugin, no large platform matrix and no behaviour-changing
patches in the wrapper. A small upstream compatibility patch may live under
`modules/<lib>/patches/` and be attached to the feature's dependency edge with mcpp's
`patches`/`patch_root` (mcpp 2026.11+). The collection's CI cost is part of the judgement: a
wrapper whose build or feature matrix would dominate it stays standalone. opencv-m and ffmpeg-m
are the typical standalone wrappers; `jolt`, `sdl3`, `libjpeg_turbo`, `onnxruntime` and
`nanobind` stay standalone at their tier. A standalone wrapper's package version follows
upstream (the specification's rule); a built-in library's upstream version is a pin in
`upstreams/<lib>/upstream.toml`, moved by a collection release.

A built-in library is a feature and a module name. A standalone library of the organization is a feature too, and
`import mcpplibs.mwrap.<lib>;` is the same line, but the module is its package's: the feature depends on the package
(`[feature-deps.<lib>]` pins one release), `modules/<lib>/` holds a README (what it is, the package, the repository)
and nothing else, and the package ships its own sheet (`mcpp info <package> --agent-skill-doc`). The wrapper stays where it
is maintained: the collection forwards the dependency, it does not copy, build or own the code. The feature brings
the package as its default features say; one of the package's own features is turned on by depending on the package.

## A standalone library's own features

A `-m` repository may have features of its own (opencv's modules, protobuf's `codegen`, llama.cpp's backends). The collection treats
them by the rule it has for a built-in library's sub-features (`cjson-utils`, `libwebp-demux`):

- `<lib>` is the package at the locked release with its **default** features. A default feature is already on, so it is not mirrored.
- A feature `<name>` of the package that the collection mirrors is the sub-feature `<lib>-<name>`, the package's name unchanged:
  `opencv-dnn = { implies = ["opencv"], forward = ["mcpplibs.mwrap.opencv/dnn"] }`. It implies `<lib>`, forwards to the package's feature
  and has nothing else (no sources, no `[feature-deps.<lib>-<name>]`), so the package is pinned once, in `[feature-deps.<lib>]`.
  `tools/check_repo.py` holds the form, and the library's README names each sub-feature.
- Mirrored: the capability switches a user asks for one by one (OpenCV's modules and codecs, protobuf's `gzip`, `upb` and `codegen`).
  Not mirrored, and reached by depending on the package itself at the locked version (the key `"mcpplibs.mwrap"` quoted; another version is
  refused as irreconcilable): back ends chosen by platform or hardware (llama.cpp's `backend-metal` is for macOS, and mcpp stops the
  resolve elsewhere), tuning and test-only features, a feature whose own dependencies cannot meet the collection's (opencv's
  `dnn-onnxruntime` asks for an onnxruntime other than the `onnxruntime` feature's), and a family too large to list (Boost's 120).
  The README says what is left out and why.
- `reexport = true` on `[feature-deps.<lib>]` when the package hands a build rule or tool to the `build.mcpp` of whoever depends on it
  (protobuf's `protogen`, grpc's `grpcgen`, slint's rule): without it a rule stops at the collection (measured on protobuf: a consumer's
  `import protogen;` fails with "no build dependency provides it"; with it the generated module builds and runs). Nothing else needs it:
  with the feature on, a program `import`s `mcpplibs.mwrap.<lib>` directly, or through `import mcpplibs.mwrap;`.
- `tools/test_module.py <lib>` resolves a program with the feature and all its sub-features on. mcpp answers a sub-feature that forwards
  to a feature the package lacks with a warning and exit status 0, so the tool fails on that warning.
- A release of the package that adds, renames or drops a feature is a pull request that moves the pin and the sub-features together.
- A package states a range, not an exact release, for a dependency it shares with the collection (grpc: c-ares, OpenSSL, zlib). Two
  exact releases of one dependency do not resolve together, so the two libraries could not be on at once.

## How a library joins

A developer starts with a repository of their own, `<owner>/<lib>-m`, package `<owner>.mwrap.<lib>`, with the specification's layout,
README, sheet and CI ([the skill `mwrap-new-wrapper`](../.agents/skills/mwrap-new-wrapper/SKILL.md) does it with an AI). It is
maintained independently and may be submitted to mcpp-index as it is. The collection is for the libraries below. Stars are a
reference for the reviewers, never a check.

- **Not complex** (module units, macro mappings and small adaptation sources over `compat.<lib>`, with a
  dependency-edge patch under `modules/<lib>/patches/` when one small upstream compatibility fix is needed):
  written here (`tools/new_lib.py builtin`), or an existing wrapper, the organization's or a personal
  `<owner>.mwrap.<lib>`, moved in (`tools/migrate_repo.py`: the module names become `mcpplibs.mwrap.<lib>`,
  the collection maintains it from then on, the original repository and its packages are not touched).
- **Complex** (the implementation cannot be a compat descriptor, or only one [longer than 2,000 lines](#the-compat-descriptors): `build.mcpp` generation, build-time tools or
  plugins, a behaviour-changing port or patch set, target-dependent dependencies, or a size and feature matrix
  that would dominate CI): a repository of its own, `mcpplibs/<lib>-m` by default, maintained there, never built in.
  The collection **lists** it (the README tables, the sheet) and, when the repository is the organization's, **forwards** it:
  a feature `<lib>` whose only content is `[feature-deps.<lib>]`, the pin of the release the catalog names, and the
  umbrella's re-export. Each such repository ships a sheet (`docs/skill.md`), and `mcpp info <package> --agent-skill-doc`
  prints it. A developer's own `<owner>/<lib>-m` is only listed: the collection locks a version only of a repository the
  organization maintains.

Known: the upstream has about 1000 stars, or the standing of an older infrastructure project that is not on GitHub (packaged by
Debian, vcpkg, Conan or Homebrew, a dependency of well-known projects); or the developer's own `-m` repository has about 100 stars
and the upstream ships headers only, with no module support today. An upstream that already ships C++ modules is added to
mcpp-index directly, as `fmtlib.fmt` and `nlohmann.json` are, and does not go through mwrap. It is infrastructure (compression,
hashing and cryptography, parsing and serialization, databases, networking, text and encodings, image and audio codecs, memory and
concurrency, mathematics and geometry, scripting, system, machine learning and LLM infrastructure, tokenizers and vector search, agent protocols), not an application; it is maintained, under a license compatible with
the Apache-2.0 wrapper. A widely used library whose upstream is archived
may still be admitted (gumbo, oniguruma): the collection then maintains the module wrapper only, on the last release, and
takes on no upstream development.

How it is added: an issue first (the add-a-library form), then a pull request that closes it, one library each. The author reviews
the whole content by hand at least once, whoever wrote it, runs the tests locally and leaves a comment saying so; the pull request
template lists what that comment confirms. With an agent, the agent prepares the pull request and tells the author what to review;
the review and the comment are the author's. The submitter of a built-in library is its associate maintainer; becoming a
maintainer is by [application](maintainers.md#applying).

A manifest that names the collection and a `mcpplibs.mwrap.<lib>` package of a listed library in one table quotes one of the two
keys (`"mcpplibs.mwrap" = { ... }`), as TOML cannot hold a value and a table under the same name; otherwise the keys stay
unquoted.

An upstream's own contribution policy (some refuse contributions made with an AI) binds what is sent to that upstream; it does not
bind a wrapper, which keeps the upstream's licence and notices and does not change its code, and it is no part of the admission.
mwrap welcomes an agent and a person working together on issues and pull requests, and asks that a person confirms and accepts the
result ([contributing](contributing.md#who-made-it-and-who-accepts-it)).

## The simple official repositories moved in

The organization's wrappers that are not complex were brought in at their release tags (28 of
them), and the personal pilot `Sunrisepeak/sqlite3-m` with them; the A-tier low-complexity wrappers
(`cgltf`, `meshoptimizer`, `manifold`, `basis_universal`, `md4c`, `acl`) followed under the
complexity rule above, leaving 14 wrappers standalone at the B and C tiers. Each built-in library
records `migrated-from = "<repo>@<tag>"`. After the move:

- the moved repositories are archived (read-only), and their published packages
  `mcpplibs.mwrap.<lib>` stay in mcpp-index, installable, at the versions they have;
- new work on those wrappers happens here, and reaches users through the collection;
- one program does not link the collection's `mcpplibs.mwrap.<lib>` and the old package of the same
  name together: two modules of one name are refused. A program moves from the old package to the
  collection's feature in one step.

## The compat descriptors

A built-in library runs on `compat.<lib>`, a package of the index. The descriptors of the compat packages the collection needs (its
features' `[feature-deps]`, its test projects and templates, and whatever those descriptors depend on) are written in this repository,
in [`mcpp/index/pkgs/compat/<name>.lua`](../mcpp/index/README.md), and mcpp-index serves a copy of them from `pkgs/mwrap-compat/`.

- **One identity.** A package is `compat.<name>` everywhere: no prefix, no namespace of the collection's own. Two identities of one
  library would put two implementations into one program.
- **Written here.** Problems and pull requests about these packages come to this repository; the copy in mcpp-index is not edited by
  hand (its `tools/mwrap-compat/SYNC.toml` records a hash of the directory, and a lint there holds it). Normally a change goes here first and reaches
  mcpp-index with the next mwrap version; a repository administrator may, in a special case, change the copy there directly, and the
  change is then made here too ([contributing](contributing.md#submitting-a-mwrap-version-to-mcpp-index)).
- **No binaries.** A descriptor downloads source, or it binds a package of
  [xim](https://github.com/openxlings/xim-pkgindex) that holds the binaries and downloads only the license (`compat.accesskit`,
  `compat.openblas` on Windows), as mcpp-index's [distribution policy](https://github.com/mcpplibs/mcpp-index/blob/main/docs/specs/distribution-policy.md) says.
- **No automatic updates.** A descriptor here has no `extensions.autoupdate`: its version moves with the collection's pins, by hand,
  and nothing in mcpp-index changes it. Taking a package over from mcpp-index therefore means giving up its update bot, and is
  decided package by package.
- **Closed.** The tests of this repository redirect `compat` to `mcpp/index` (`[indices]`), so that what is tested is the descriptor
  that ships. A redirect hides the whole namespace, so everything a project resolves has to be there; `tools/compat_index.py check`
  holds that.
- **Short.** A descriptor has 2,000 lines at most (`tools/compat_index.py check`): it says how a library is built. A file or two that a
  release archive lacks (a `config.h`) are written into it; what a generator writes at length (Bison, a protocol scanner, a table of
  assembler) is committed in the library's own repository, `mcpplibs/<lib>-m`, under `generated/` with the tool that writes it, and the
  descriptor names a release archive of that. The ones written before the limit are listed in the tool (`OVER_LIMIT`), and may only
  become shorter.
- **Tested.** A descriptor written here has a header test (`modules/<lib>/tests/compat/`); the ones adopted from mcpp-index
  (`mcpp/index/owned.toml`) may have one.

## For agents

The collection answers `mcpp info mcpplibs.mwrap --agent-skill-doc` with [skill.md](skill.md) (`[package]
agent_skill_doc`, mcpp 2026.12.6.1 and later). A package has one sheet, so it is the way in, not a page per
library: how to turn a feature on, what a wrapper looks like, the feature list (written by
`tools/gen_readme.py` from the catalog and the manifest), and where a library's page
(`modules/<lib>/README.md`), tests and templates are. A standalone library's own sheet is its repository's.
The sheet, the READMEs' prompts and the contribution prompt are English in both languages.

## Versions

The collection has its own version, unrelated to any upstream version. Each version locks one list:
the upstream pin of every built-in library, and the release of the package every standalone feature depends on
(`[feature-deps.<lib>]`, the catalog's `version`). `catalog.toml` at a release tag is that list. Everything admitted between two releases ships in the
next one. The version is a calendar version written as mcpp's is, `YYYY.M.D.N`: the day of the release and its
number that day, without zero padding (`2026.12.12.1`, then `2026.12.12.2` for a second release that day).
Releases keep a fixed cadence and a freeze in which every library passes on Linux, macOS and Windows. *Proposed:* a library that
fails at the freeze keeps its previous pin; a security fix may be released outside the cadence.

A standalone library keeps its repository's own versions (upstream-aligned, with a fourth number for a wrapper revision). The
collection locks the one its feature pins: a program that depends on `mcpplibs.mwrap` at one version gets the same release of
every standalone package every time, and moves to a newer release of it with a newer collection, or by depending on the package
itself. A standalone repository's new release reaches the collection in a pull request that moves the pin (`mcpp.toml`
and the catalog's `version`, which `tools/check_repo.py` holds equal) and ships with the next release of the collection.
A feature of a standalone library is resolved by CI on each platform (`tools/test_module.py <lib>`), built and run
when the library keeps a test project here (slint, llamacpp); the repository's own CI is what tests the library.

### Which upstream version a program gets

`import` names no version. The dependency graph chooses one, a program holds one copy of each library, and a version of
the collection fixes the choice with its pins. Where an upstream keeps a long-term-support line, the collection pins the
newest release of that line: OpenSSL is 3.5.x (LTS, supported until April 2030), not 4.x. A program that needs another
version overrides the package at its root, and then answers for that combination, which the collection does not test
(the collection's key is quoted so that TOML accepts both lines):

```toml
[dependencies]
"mcpplibs.mwrap"       = { version = "2026.12.28.1", features = ["openssl"] }
mcpplibs.mwrap.openssl = { version = "4.1.1", override = true }
```

Exact versions belong to `[feature-deps]` alone. A package's own dependency on something shared (`compat.zlib` under
`compat.libpng`, `compat.openssl` under gRPC) is a range: `^1.3.2`, or `~3.5.9` to stay inside an LTS line. mcpp takes
two exact versions of one package as irreconcilable, and a descriptor is read by every release of the collection, so an
exact version written there breaks the releases that pin another.

### An upstream with no tag

An upstream with no tag or release is pinned to a commit archive at the upstream's own address, and versioned by the commit's date,
`YYYY.M.D` (`YYYY.M.D.N` for a second commit that day). A descriptor's `url` is one string, the upstream's own archive: never a fork or
a personal address, and no `{ GLOBAL, CN }` table, because a maintainer adds the CN mirror (gitcode `mcpp-res`) from time to time and the
developer does not. No descriptor has `extensions.autoupdate`: a pin moves by hand, with the collection. If an upstream offers no archive
at all (rare), say so in the add-a-library issue and the repository maintainer decides.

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
| repository maintainer | the specification, the tools, CI, admission, releases; a library nobody else maintains | [maintainers.md](maintainers.md) |
| submitter | one pull request, and the author's confirmation of it | the pull request |
| associate maintainer | one built-in library, from the day it is added (the submitter by default) | `associate-maintainers` of its catalog entry |
| maintainer | one built-in library, with review of its changes; by application | `maintainers` of its catalog entry |
| standalone maintainers | one standalone repository | that repository |
| upstream | the library itself | the catalog's title, version and homepage, and the upstream record; naming it implies no endorsement |
