---
name: mwrap-add-library
description: Add one or several libraries to the mwrap collection (mcpplibs/mwrap), end to end - pick the work (open add-a-library issues first), admission check, a new built-in wrapper (tools/new_lib.py), an existing wrapper brought in (tools/migrate_repo.py) or a complex standalone one listed, the compat descriptor, export audit, tests on GCC and Clang, records, draft pull request, and what to tell the developer. Use when asked to add, wrap, migrate or promote a library in mwrap, to move a library's pin, or to find libraries to add.
---

# Add a library to the mwrap collection

People follow [docs/contributing.md](../../../docs/contributing.md); the rules are in [docs/collection.md](../../../docs/collection.md).
This skill is the decisions an agent has to make and the traps already met. mwrap welcomes an agent and a person working
together; **you prepare, the person confirms and accepts.** Never claim a step that did not run, and never write the person's
confirmation for them.

## 0. Pick the work

- A named library: go to 1.
- "Add libraries" or "find some": take the open requests first (`gh issue list -R mcpplibs/mwrap -l add-library`; skip any that
  has a pull request already). For each, run the admission check of step 1 on what the issue asks for, and comment why on the
  ones that fail. Only when none is left, look for well-known libraries yourself: `catalog.toml`, open issues and pull requests
  first, so that two agents do not write the same one.
- One library, one pull request. Branch each from `origin/main` (`git fetch && git switch -c add-<lib> origin/main`), never from
  another pull request's branch. Start the next library when the previous pull request's CI is green; if an earlier one merged,
  rebase and re-run `gen_readme.py` instead of resolving the generated blocks by hand.
- A change to `tools/`, `.github/`, `docs/` or `xlings.toml` that you find necessary is its own pull request: CI tries it on the core and a few libraries, and a full run is started by hand.
  Leave `xlings.toml` (the mcpp pin) alone in a library's pull request; if a new pin is truly needed, say so in the section
  "Outside the library" of the description: the error, the version that requires it, what ran with it.
- At the end, give the person one table: library, issue, pull request link, draft or ready, CI state, and what they have to review.

## 1. Decide before writing anything

- Admission ([docs/collection.md](../../../docs/collection.md#how-a-library-joins)): known (upstream about 1000+ stars, or an older
  infrastructure project, or the developer's own `-m` repository at 100+ over a headers-only upstream), infrastructure and not an
  application, maintained, no C++ modules upstream (those go to mcpp-index), a licence compatible with Apache-2.0. If it fails,
  stop and say so; suggest `<owner>/<lib>-m` first.
- The upstream's own contribution policy (for example one that refuses AI-made contributions) binds what is sent to that
  upstream, not this wrapper: a wrapper keeps the upstream's licence and notices and does not change its code. Do not carry such a
  policy into this repository; just send nothing to the upstream on the person's behalf.
- Kind: **builtin** (the default: module units, macro mappings and at most a small adaptation source over `compat.<lib>`; a
  small upstream compatibility patch goes under `modules/<lib>/patches/` and is attached to the feature's dependency edge with
  `patches`/`patch_root`), **standalone** (complex: implementation cannot be a compat descriptor — `build.mcpp` generation,
  build-time tools or plugins, behaviour-changing port or patch set, target-dependent dependencies, or a CI-dominating matrix; a
  repository of its own, maintained there and never built in: `mcpplibs/<lib>-m` is forwarded as a feature by
  `python3 tools/new_lib.py standalone <lib> ... [--sub-feature <name> ...]` (`modules/<lib>/README.md`, the feature, the pin of the
  release the collection locks; the package's own features that users ask for one by one become `<lib>-<name> = { implies, forward }`
  and nothing else, a package that hands a build rule to a consumer's `build.mcpp` takes `reexport = true` on the pin: the rule is in
  docs/collection.md, "A standalone library's own features"; resolve with `python3 tools/test_module.py <lib>`),
  a developer's own `<owner>/<lib>-m` is only listed by a `catalog.toml` entry + `python3 tools/gen_readme.py`), or an existing wrapper brought in
  with `tools/migrate_repo.py <lib> --clone <checkout at mwrap-<version>> --index <mcpp-index>` (`--rename
  <owner>.mwrap=mcpplibs.mwrap` for a personal one; then `migrated-from`, maintainers, templates asking for `features = ["<lib>"]`).
- The name is the upstream's short name, `[a-z][a-z0-9_]*`, never reused. An issue first (the add-a-library form), then one pull
  request that closes it. The associate maintainer is the human who submits, never you.

## 2. Scaffold

`python3 tools/new_lib.py builtin <lib> ... --associate-maintainer <login>` (options: `--help`, docs/contributing.md), from the
repository root. `--category` is an `id` of the `[[category]]` list of `catalog.toml`, chosen by what most of the library is
(stb is `image`, not `media`); one that fits none gets a new `[[category]]` in the same pull request (the README shows a category once it
has a library). Our xlings `cc` has no sysroot: set `CC=/usr/bin/gcc` for a C library; the audit's tool is Clang (`CC=clang
CXX=clang++` in CI). Then read every draft; the scaffold is a start.

## 3. The compat descriptor

It is in `mcpp/index/pkgs/compat/<lib>.lua`, or in mcpp-index (`gh api repos/mcpplibs/mcpp-index/contents/pkgs/c/compat.<lib>.lua`:
then `python3 tools/compat_index.py adopt <lib> --index <checkout>` after the package moved to the mirror directory there, and list it
in `owned.toml`; taking it over ends its update bot, so say so in the pull request), or you write it. Read, do not copy from memory:
[repository-and-schema](https://github.com/mcpplibs/mcpp-index/blob/main/docs/repository-and-schema.md),
[descriptor-examples](https://github.com/mcpplibs/mcpp-index/blob/main/docs/descriptor-examples.md),
[cn-mirror](https://github.com/mcpplibs/mcpp-index/blob/main/docs/cn-mirror.md),
[package-identity](https://github.com/mcpp-community/mcpp/blob/main/docs/specs/package-identity.md). Then:

- `namespace = "compat"`, `-- SPDX-License-Identifier: CC0-1.0`, the archive of the upstream's own release with its SHA-256,
  `mcpp xpkg parse` passes, a header test in `modules/<lib>/tests/compat/`.
- **No binaries in a compat package** ([mcpp-index's distribution policy](https://github.com/mcpplibs/mcpp-index/blob/main/docs/specs/distribution-policy.md)).
  A library that exists only as a binary (a Rust release, a vendor SDK) is published by xim first, and the descriptor binds it:
  `deps = { "xim:<name>@<version>" }` on each platform, the license as the download, and an `install()` that places the
  payload (`compat.accesskit`; `compat.openblas` on Windows), with the reason for the hook in the pull request. A `build.mcpp`
  that downloads a binary itself breaks the same rule.
- **`url` is one string, the upstream's own archive.** No `{GLOBAL, CN}` table and no fork or personal address: a maintainer adds the CN
  mirror (gitcode `mcpp-res`) later, and a CN address that does not exist fails mcpp-index's reachability check.
- **2,000 lines at most** (`compat_index.py check`). What a generator writes at length is committed in the library's own repository,
  `mcpplibs/<lib>-m`, under `generated/` with the tool that writes it; the descriptor's `url` is then a release archive of that repository.
  Ask the repository maintainer before you create one, and do not add to `OVER_LIMIT`.
- **No `extensions.autoupdate`**, in any descriptor of this repository: the version moves with the collection's pins, by hand.
- **Version.** The upstream's release. An upstream with no tag or release (stb) is pinned to its commit archive
  (`.../archive/<sha>.tar.gz`) and versioned by the commit's date, `YYYY.M.D` (`.N` for a second commit that day); say the commit in a
  comment. An upstream that offers no archive at all: say so in the add-a-library issue; the repository maintainer decides.
- **Consumers see the public headers alone.** A directory of `include_dirs` is searched before the toolchain's own by every
  consumer, so only the headers upstream installs may lie on it: name every directory of the build itself in
  `private_include_dirs` as well. Where the public headers lie among internal ones (the source root, `src/`), make that
  directory private and write one forwarding header each in `mcpp_generated/public` (`compat.libpcap`:
  `#include "../../libpcap-1.11.1/pcap.h"`, a relative path). `"*"` matches every directory of the package, `mcpp_generated`
  included. `tools/check_headers.py` refuses a public header that has a standard or system header's name, or another
  package's.
- **A symbol of its own.** In a static program no two packages may define one global symbol (`tools/check_symbols.py`,
  and the link of tests/all-features). Where upstream's public name is another package's too, keep the source name and give
  this package's copy its own symbol (`#pragma redefine_extname`, compat.libattr).
- A single-header library (`*_IMPLEMENTATION`) has one generated implementation TU per header in the descriptor; consumers must not
  define the macro again (a late link error). A header whose implementation half is in the same file (`stb_vorbis.c`) needs its
  header-only switch in the global fragment of both `.cppm` files and in `defines` of `surface.toml`.
- A header that turns its API into `dllimport` or function pointers without a define rules the library out on Windows until the
  descriptor handles it. Too complex for a descriptor (`build.mcpp` generation, build-time tools or plugins, a behaviour-changing
  port or patch set, target-dependent dependencies): not built in, stop and say so. A small upstream compatibility patch is not
  that: put it under `modules/<lib>/patches/` and attach it to `[feature-deps.<lib>]` with `patches`/`patch_root` (mcpp 2026.11+).
- CN mirrors are maintainer resource maintenance, not a gate of an add-a-library pull request: keep the descriptor's `url` one
  upstream string and do not write a `{ GLOBAL, CN }` table. The maintainer adds the mirror later (docs/maintainers.md).

## 4. Finish the surface

Loop on `python3 tools/surface.py check <lib>` until it passes. Never edit an export to make a test pass.

- Object-like macro: captured as `inline constexpr auto value_X = (X);` in the global fragment, `#undef`ed, exported in
  `mcpplibs::mwrap::<lib>::macros`. Give struct initializers their type, strings `const char*`, an integer cast to a pointer
  `inline const`; a macro that names a type becomes a `using`.
- Function-like macro: a computation becomes a function there (`#undef` it in the fragment; each argument evaluated once;
  `constexpr` when the macro was constant). A loop, `#`/`##` or conditional compilation stays a macro in
  `include/mwrap/<lib>/macros.hpp`, upstream's definition unchanged.
- `[skip]` only with a reason: declaration and visibility macros, deprecation attributes, build switches, internals.
- A C++ library: `lang = "c++"`, `--namespace`; names are qualified and exported by `using ::ns::name`.
- A rule that cannot be met yet is a **Deviation** in the pull request (reason and end). The licence, the SHA-256, passing tests and
  the person's review are not.

## 5. Tests

- `modules/<lib>/tests/*.cpp` are mtest's ([guide](https://github.com/mcpp-community/mtest/blob/main/lib/docs/writing-tests.md)):
  `import mcpplibs.mtest;`, one `UTest` for each behaviour, no `main`, no macros, never GoogleTest; `[dev-dependencies]
  mcpplibs.mtest = "0.11.6"`, `[test] discover = ["*.cpp"]`. A real contract (a round trip, a parse), `static_assert` on the
  constants, every `#include` before the first `import`. No third-party fixture: build the input in the test or generate a small
  one and record how in `tests/data/README.md`.
- A template per library, `templates/<lib>/` (`features = ["<lib>"]`, the key `mcpplibs.mwrap` written out).
- Run before opening: `python3 tools/test_module.py <lib>` and `... <lib> -- --toolchain llvm@23.1.3`; the template with
  `python3 tools/test_template.py <lib>`; `python3 tools/test_all_features.py` (and `--toolchain`), a quarter of an hour cold.
  macOS and Windows are CI's: say what ran where.

## 6. Records and the pull request

- `python3 tools/check_repo.py`, `python3 tools/gen_readme.py`,
  `python3 -m unittest discover -s tools/tests`, `python3 tools/compat_index.py check`. Never edit the blocks `gen_readme.py`
  writes. Add `summary` and `summary_zh` to the catalog entry, `modules/<lib>/README.md`, the `source` URLs of
  `upstreams/<lib>/upstream.toml`, and the library in `tests/all-features/mcpp.toml` (or its reason in `ALL_FEATURES_EXCLUDED`).
- Open a **draft** pull request (`gh pr create --draft`) with the template, keeping its layout: `Closes #<issue>`, one section per topic,
  one fact per bullet, what ran as ticked checkboxes (tick only what ran), long output under `<details>`, the optional tables
  "Outside the library" and "Deviations" only when there is something to say; no paragraphs of prose. `Agent:` and `Model:` are two lines (the bot labels it `ai`; a commit trailer of an agent does the same).
  Do not tick, and do not write, the person's confirmation.
- CI tests the library and builds the umbrella with it on (tools/select_modules.py); wait until the check `CI` is green on the head
  commit, fix what is yours, say what is not (a failure that is already on `main` is its own pull request). The jobs on macOS
  (ci-macos.yml) and the library's on Windows on ARM64 are not required: a macOS job that got no runner is ignored, one that ran
  and failed is yours to fix or to list in tools/mwrap_repo.py with its reason.
- Tell the person: the pull request is a draft; read all of it and look at CI; taking it out of draft ("Ready for review") or
  commenting `/reviewed` is their confirmation (the bot records the commit and the CI state, and `ai` becomes `ai-and-human`).

## Traps already met

| Trap | What to do |
|---|---|
| `mcpp run` after `mcpp build --toolchain X` rebuilds with the default toolchain | `tools/test_all_features.py --toolchain X`, or pass it to both |
| two compat packages whose archive URLs end in the same name (`v1.17.0.tar.gz`) in one project unpack each other's files, by timing (openxlings/xlings#769; a `?query` does not help) | leave the library out of `tests/all-features` with the reason in `ALL_FEATURES_EXCLUDED`; its own tests are not affected |
| a push cancels the running CI and dismisses an approval | gather the changes first, push once |
| a mapped macro that the header does not define under `defines` | the audit says nothing, the compiler does: take it out of the module |
| a function that does not validate its input (`stbtt_InitFont`) crashes on junk | test with well-formed data only; say so in the library's README |
