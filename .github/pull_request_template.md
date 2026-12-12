Closes #<issue>

**What this adds**: <library> <upstream version>; built in / moved in from `<repo>@<tag>` / standalone wired in

**The author's confirmation** (leave a comment that says so: what you ran and with which toolchains)

- [ ] I reviewed all of this by hand at least once and know what each part does; I wrote it, or an AI did and I read it.
- [ ] I ran it locally: `python3 tools/test_module.py <lib>` (GCC and Clang), `python3 tools/gen_umbrella.py`,
      `python3 tools/gen_readme.py`, `python3 tools/check_repo.py`.
- [ ] The library fits [the rules](../docs/collection.md#how-a-library-joins): known, no C++ modules upstream, infrastructure.
- [ ] One library in this pull request.
- [ ] The tests ran on my fork too, and the link of the run is in a comment ([how](../docs/branch-protection.md#try-it-on-your-fork-first)); or I say why not.
- [ ] The catalog entry names the associate maintainer (`associate-maintainers`, you by default) or the maintainer who answers
      for the library ([maintainers.md](../docs/maintainers.md)).

**Deviations** from [the rules](../docs/contributing.md#when-a-rule-does-not-fit): `none`, or each one: the rule, the reason, what covers
its place, until when (or the issue that closes it).
