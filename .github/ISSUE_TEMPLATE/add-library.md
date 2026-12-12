---
name: Add a library
about: Propose a library for the mwrap collection (one issue, then one pull request that closes it)
title: "add: <library>"
labels: add-library
---

- **Library and upstream**: <name>, <upstream URL>, version
- **Known**: upstream stars (1000+), or the standing of an older infrastructure project not on GitHub; or your own `-m` repository
  (link, stars; 100+) over an upstream that ships headers only
- **Modules upstream**: none today (an upstream that already ships C++ modules goes to mcpp-index directly)
- **Kind**: not complex (built in), or complex (vendored sources, `build.mcpp`, patches, build-time tools, target-dependent
  dependencies: a repository of its own, `mcpplibs/<lib>-m`, and a re-export module in the collection)
- **Your own wrapper**, if any: `<owner>/<lib>-m`, package `<owner>.mwrap.<lib>`, in mcpp-index or not
- **Submitter and associate maintainer**: your GitHub login. The submitter is the library's associate maintainer after it is added:
  you answer its issues and move its upstream pin; becoming a maintainer is a later application
  ([maintainers.md](https://github.com/mcpplibs/mwrap/blob/main/docs/maintainers.md)). Say so here if someone else should be the associate maintainer, or nobody
