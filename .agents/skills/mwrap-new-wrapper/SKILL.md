---
name: mwrap-new-wrapper
description: Use when a developer wants a mwrap wrapper repository of their own for a C or C++ library (<owner>/<lib>-m, package <owner>.mwrap.<lib>) - layout, README, agent sheet, templates, tests, CI, topics, release, and the submission to mcpp-index.
---

# Create your own mwrap wrapper repository

The rules are [the mwrap specification](../../../spec/mwrap.md) (and [README layout](../../../spec/mwrap-readme.md),
[licensing](../../../spec/mwrap-licensing.md)); for your own repository they are guidance, under `mcpplibs` they are enforced.
This skill is the same thing as steps for an AI. The developer reviews what you write: say so, and do not publish for them.

## 1. Decide first

- The upstream already ships C++ modules: do not wrap it; add it to mcpp-index directly (skill `add-mcpp-index-package` of
  mcpplibs/mcpp-index).
- Name: the upstream's short name `<lib>` (no language suffix), repository `<owner>/<lib>-m`, package, root module and namespace
  `<owner>.mwrap.<lib>` / `<owner>::mwrap::<lib>`, owner in lower case. The API keeps the upstream's names: only `#include`
  becomes `import`.
- A simple wrapper may later be moved into the `mcpplibs.mwrap` collection (`docs/collection.md`); a complex one stays yours.

## 2. Layout (spec, "Repository layout")

```text
<lib>-m/  mcpp.toml  build.mcpp  .xlings.json
  upstream/ (source, version, SHA-256, licenses)   patches/   port/
  src/<lib>.cppm  src/macros.cppm                  generated/
  templates/<name>/   tests/   tools/   docs/skill.md   README.md  README.zh.md  .github/workflows/
```

Depend on `compat.<lib>` when it exists; vendor under `upstream/` only for a complex library. Never link a compat and a vendored
copy of the same implementation.

**Source only.** Neither the repository nor its release archive carries a library or a program: what mcpp-index serves follows its
[distribution policy](https://github.com/mcpplibs/mcpp-index/blob/main/docs/specs/distribution-policy.md). A library that can be built is built from
source. One that exists only as a binary is published by [xim](https://github.com/openxlings/xim-pkgindex) first (a new package
there carries a `namespace`, whoever produced the binary) and reached through a compat descriptor that binds `xim:<name>`.

## 3. The module

- Export the upstream's entities (`export using`), one owner each; audit against the public headers, never prune a failure silently.
- Macros: a constant becomes a `constexpr` in `<owner>::mwrap::<lib>::macros` under its own name, a computing macro a function that
  evaluates each argument once; a macro that must stay one (token pasting, stringification, loops, conditionals) is in
  `<mwrap/<lib>/macros.hpp>`, included before the import. Test the macro and its mapping separately.
- Features: lower-case kebab-case, additive, upstream's vocabulary (`dnn`, `imgcodecs-png`, `highgui-gtk3`). Under `mcpplibs` the
  collection mirrors the capability switches as `<lib>-<name>` (it forwards to your feature of that name, so a rename is a breaking change
  there), and leaves platform- or hardware-chosen back ends and tuning knobs to a direct dependency on your package. Keep a feature's own
  dependencies on the same release of a shared package as the collection pins (two releases of one dependency cannot be on together), and
  say in the sheet which features hand a build rule to the consumer's `build.mcpp` (`reexport = true` in your manifest).
- Version: the upstream's, plus at most one numeric revision from 1 (`5.0.0`, `5.0.0.1`); release tag `mwrap-<version>`.

## 4. README, sheet, templates, tests

- `README.md` (English) and `README.zh.md`: one navigation line, one sentence, modules with complete imports, quick start, within
  about 150 lines outside `<details>`; prompts and technical terms stay English in both.
- `docs/skill.md` (about 100 lines) named by `[package] agent_skill_doc`: front matter `name`, `description`; the dependency line with
  its features; one program using the real module names; the macro rules; the features. Check it with `mcpp info <package> --agent-skill-doc`
  (mcpp 2026.12.6.1 and later).
- `templates/<name>/template.toml` and a skeleton that builds and runs with no GPU, camera, desktop or download; write
  `{{self.name}} = { version = "{{self.version}}", features = [...] }` as an unquoted dotted key. (The collection's own
  templates write the prefix out, `mcpplibs.mwrap = { ... }`: mcpp renders `{{self.name}}` bare for a package of the default namespace.)
- `tests/`: a real contract of the library through the module (a round trip, a parse, a query), the macros, and an installed-package
  consumer. Keep the local test load under 80% of the machine.

## 5. CI, topics, release

- CI: build and test (`mcpp build --strict`, `mcpp test --strict`) on Linux, macOS and Windows with GCC and Clang; render and run
  each template; check the sheet. Pin mcpp in `.xlings.json`. `mcpplibs/mwrap`'s `.github/workflows/ci.yml` is a model.
- GitHub topics, so the ecosystem can find the repository: `gh repo edit <owner>/<lib>-m --add-topic mcpp --add-topic mwrap --add-topic cpp-modules --add-topic <lib>`.
- Release: tag `mwrap-<version>`; to be installed, submit it to mcpp-index (descriptor `pkgs/mwrap/<owner>.<lib>.lua`, consumer
  `tests/mwrap/<owner>.<lib>/`; the skill `add-mcpp-index-package` there). Licensing: Apache-2.0 for the wrapper, the upstream's
  licenses kept as they are under `upstream/`.

## References

[mcpplibs/mwrap](https://github.com/mcpplibs/mwrap) (a built-in wrapper's layout under `modules/<lib>/`, the collection's sheet and
CI), [mcpplibs/cmdline](https://github.com/mcpplibs/cmdline) (`docs/skill.md`), [Sunrisepeak/sqlite3-m](https://github.com/Sunrisepeak/sqlite3-m) (a personal wrapper).
