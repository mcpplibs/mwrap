# upstreams

Where each built-in library came from: one directory per library under `modules/`, holding
its upstream record and the upstream documents kept byte for byte.

```text
upstreams/<lib>/
  upstream.toml      version, source, hash, license
  LICENSE            the upstream license, unchanged
  README             the upstream README, unchanged (when it has one)
```

```toml
# upstreams/<lib>/upstream.toml
name    = "<upstream project name>"
version = "<upstream version>"
license = "<SPDX expression>"
source  = "<URL of the release archive, or of the repository>"
sha256  = "<of the archive>"          # or: commit = "<40 hex digits>" for a repository pin
provider = "compat.<lib>@<version>"   # where the implementation is built from

[[document]]
path   = "LICENSE"
source = "<where this file is in the upstream source>"
sha256 = "<of the file here>"
```

`python3 tools/check_repo.py` requires the record for every built-in library and checks each
document against its recorded SHA-256. Git does not convert line endings here (`.gitattributes`).
A wrapper with its own repository keeps its upstream record there (`upstream/documents.json`).
