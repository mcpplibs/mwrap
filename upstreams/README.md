# upstreams

Where each built-in library came from: one directory per built-in library under `modules/`,
holding its upstream record and the upstream documents kept byte for byte, under their upstream
names and paths (`LICENSE`, `LICENSE.md`, `lib/LICENSE`, …).

```text
upstreams/<lib>/
  upstream.toml      version, source, hash, license, provider
  LICENSE…           the upstream license, unchanged
  README…            the upstream README, unchanged (when it has one)
```

```toml
# upstreams/<lib>/upstream.toml
name     = "<upstream project name>"
version  = "<upstream version>"            # the catalog's `upstream` of the library
license  = "<SPDX expression>"
source   = "<URL of the release archive>"
sha256   = "<of the archive>"              # or: commit = "<40 hex digits>" for a repository pin
provider = "compat.<lib>@<version>"        # where the implementation is built from
note     = "<optional: what of the upstream is used, when it matters for the license>"

[[document]]
path   = "LICENSE"
source = "<the file in the upstream repository, at the release tag>"
sha256 = "<of the file here>"
```

A library moved in from a repository of its own also records `migrated-from = "<repo>@<tag>"`
and keeps that repository's NOTICE as `NOTICE-wrapper`; one built from several upstream packages
(opus: opus, opusfile, ogg) lists the others as `[[archive]]` entries (name, version, license,
source, sha256, provider); the C library, a standard implemented by the target, has `standard =
true` and no archive.

The archive is also what the export audit reads the headers from (`tools/surface.py`, which
checks it against `sha256`).

`python3 tools/check_repo.py` requires the record for every built-in library, its `version` equal
to the catalog's `upstream`, each document present with its recorded SHA-256 and deployed beside
programs. One glob entry of the root manifest does it for every library, the records included:

```toml
[[runtime.deploy]]
from = "upstreams/*/**"
to   = "licenses/mwrap/upstreams"      # licenses/mwrap/upstreams/<lib>/<path>
```

Every built-in library's documents are deployed whether its feature is on or not: a deploy entry
cannot follow a feature. Git does not convert line endings here (`.gitattributes`).

A standalone wrapper keeps its upstream record in its own repository
(`upstream/documents.json`).
