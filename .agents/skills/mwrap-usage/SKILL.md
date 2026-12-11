---
name: mwrap-usage
description: Use when a program needs an established C or C++ library as a C++23 module (zlib, zstd, lz4, cJSON, SQLite, Lua, libpng, Dear ImGui, ...) through the mwrap collection, mcpplibs.mwrap - turn on its feature and import it.
---

# mwrap usage

How to use the collection is stated once, in [`docs/skill.md`](../../../docs/skill.md), which is also
what the package prints:

```
mcpp info mcpplibs.mwrap --agent-skill-doc   # after the collection is published
```

Read it first: the dependency line, the module and macro names, the feature list, where a library's
page, tests and template are. To add a library to the collection, use
[mwrap-add-library](../mwrap-add-library/SKILL.md).
