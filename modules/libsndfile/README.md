# libsndfile

[libsndfile](https://libsndfile.github.io/libsndfile/) 1.2.2, built in: `compat.libsndfile` builds the
library (LGPL-2.1-or-later; its ALAC codec is Apache-2.0) and these units make it a module. A program links it
statically here: see the license terms before distributing one. Upstream record:
[upstreams/libsndfile](../../upstreams/libsndfile/upstream.toml).

| Feature | Modules |
|---|---|
| `libsndfile` | `import mcpplibs.mwrap.libsndfile;`: the library, re-exporting `mcpplibs.mwrap.libsndfile.macros` |

Linux, macOS and Windows. WAV, AIFF, AU, CAF, FLAC, Ogg Vorbis, Ogg Opus and the other formats of the
library; FLAC, Ogg, Vorbis and Opus are the collection's. MPEG audio (MP3) is not built in. The module also
exports the C++ class `SndfileHandle` of `<sndfile.hh>`.

**Security.** 1.2.2 is upstream's latest release, and vulnerabilities published after it have fixes that no release
contains (for example [CVE-2024-50612](https://security-tracker.debian.org/tracker/CVE-2024-50612), an
out-of-bounds read while writing Ogg Vorbis). This build does not backport them: weigh that before decoding files
from an untrusted source.

```cpp
import mcpplibs.mwrap.libsndfile;

using namespace mcpplibs::mwrap::libsndfile::macros;

int main() {
    SndfileHandle out("silence.wav", SFM_WRITE, SF_FORMAT_WAV | SF_FORMAT_PCM_16, 1, 48000);
    const short samples[480]{};
    return out.write(samples, 480) == 480 ? 0 : 1;
}
```
