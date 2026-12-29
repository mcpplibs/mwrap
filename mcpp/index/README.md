# mcpp/index

The `compat.*` package descriptors that the collection needs, in the layout of mcpp-index (`pkgs/compat/<name>.lua`). **They are
written here.** mcpp-index serves a copy of them from `pkgs/mwrap-compat/`, made by `python3 tools/compat_index.py sync` when a mwrap
version is submitted; it is not edited there by hand.

- **Problems and pull requests about a compat package of this directory are sent to
  [mcpplibs/mwrap](https://github.com/mcpplibs/mwrap), not to mcpp-index.**
- A package is `compat.<name>` in `<name>.lua`: no prefix, no other namespace. The file starts with the licence line (CC0, as the
  descriptors of mcpp-index) and has no `extensions.autoupdate`: the version moves with the collection's pins.
- The tests of the repository redirect `compat` to this directory (`[indices] compat = { path = ... }` in each test project), so a
  redirect hides the published `compat.*`: everything a project of this repository resolves has to be here, with what the
  descriptors depend on. `python3 tools/compat_index.py check` holds it.
- A descriptor carries the generated C a release archive lacks (`generated_files`) without its comments and layout, licences
  excepted: `python3 tools/compact_descriptor.py <name>` writes it so and refuses a file that would mean something else;
  `--check`, among the tools' tests, holds every descriptor over 2,000 lines to it.
- Generated text of several lines is a long string, `[==[` … `]==]`, one line of the file to a line of the descriptor, and not one
  line with `\n` in it.
- A descriptor has 2,000 lines at most; what is generated at length goes to `mcpplibs/<lib>-m`. The seven that were longer before are
  listed in `tools/compat_index.py` and may only become shorter.
- `owned.toml` lists the descriptors adopted from mcpp-index as they were; any other descriptor has a header test,
  `modules/<lib>/tests/compat/`.
- `index.toml` is the index version contract (`[index] min_mcpp`), as in mcpp-index.
- This directory is not mcpp's state directory `.mcpp/`, and `xpkgs/` (installed payloads in mcpp's terms) is not used.
  Later it may also hold build plugins.

The rules: [docs/collection.md](../../docs/collection.md#the-compat-descriptors); how to add a descriptor and how a version reaches
mcpp-index: [docs/contributing.md](../../docs/contributing.md#the-compat-descriptor); the design:
[.agents/docs/2026-12-12-mwrap-mcpp-index-compat-design.md](../../.agents/docs/2026-12-12-mwrap-mcpp-index-compat-design.md).
Until mcpp-index has moved these packages to its mirror directory, `sync` refuses to run: a package has one owner.
