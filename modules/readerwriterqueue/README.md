# readerwriterqueue

[readerwriterqueue](https://github.com/cameron314/readerwriterqueue) 1.0.7, built in: header-only C++
single-producer, single-consumer lock-free queue and circular buffer (BSD-2-Clause). Upstream record:
[upstreams/readerwriterqueue](../../upstreams/readerwriterqueue/upstream.toml).

| Feature | Modules |
|---|---|
| `readerwriterqueue` | `import mcpplibs.mwrap.readerwriterqueue;`: `<readerwriterqueue.h>` and `<readerwritercircularbuffer.h>` (`namespace moodycamel`) |

No `macros.hpp` is needed.

```cpp
import std;
import mcpplibs.mwrap.readerwriterqueue;

int main() {
    moodycamel::ReaderWriterQueue<int> q(16);
    q.enqueue(42);
    int v = 0;
    if (q.try_dequeue(v)) {
        std::println("dequeued {}", v);
    }
}
```

## What to know

- **Coexists with `concurrentqueue`.** Both libraries live in `namespace moodycamel`; their public types do not
  collide in `tests/all-features`.
- **Internal macros skipped.** Compiler/platform `AE_*` macros from `atomicops.h` are skipped in
  [surface.toml](surface.toml).
- **Compat header test.** `compat.readerwriterqueue` is authored in this repository (plain upstream URL, not yet in
  `mcpp-index`) and tested directly in [tests/compat/](tests/compat).
- **Every `#include` before the first `import`.** Including `<readerwriterqueue.h>` before
  `import mcpplibs.mwrap.readerwriterqueue;` names the same entities ([header_mix_test.cpp](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py readerwriterqueue`): `ReaderWriterQueue`,
`BlockingReaderWriterQueue`, `BlockingReaderWriterCircularBuffer`, multi-threaded SPSC transfer,
`tests/compat/`, header mix, and `quickstart` template.
Export audit: [surface.toml](surface.toml). Template: [templates/readerwriterqueue](../../templates/readerwriterqueue).
