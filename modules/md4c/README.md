# md4c

[MD4C](https://github.com/mity/md4c) 0.5.3, built in: the CommonMark / GFM Markdown parser and its md4c-html renderer.
The implementation is `compat.md4c@0.5.3` with its `html` feature (the parser `md4c.c`, the renderer
`md4c-html.c` and `entity.c` from the same release); these units make them modules, the upstream names unchanged.
Upstream record: [upstreams/md4c](../../upstreams/md4c/upstream.toml).

| Feature | What it adds |
|---|---|
| `md4c` | the modules below |

Modules:

- [`import mcpplibs.mwrap.md4c;`](src/md4c.cppm): the parser API, re-exporting the renderer and the macro constants
- [`import mcpplibs.mwrap.md4c.html;`](src/html.cppm): `md_html`, upstream's HTML renderer
- [`import mcpplibs.mwrap.md4c.macros;`](src/macros.cppm): the dialect and flag constants in `mcpplibs::mwrap::md4c::macros`

```cpp
import std;
import mcpplibs.mwrap.md4c;

int main() {
    std::string html;
    const std::string_view md = "# Hello\n";
    md_html(md.data(), md.size(),
            [](const MD_CHAR* s, MD_SIZE n, void* out) { static_cast<std::string*>(out)->append(s, n); },
            &html, mcpplibs::mwrap::md4c::macros::MD_DIALECT_GITHUB, 0);
    std::print("{}", html);
}
```

Templates: [`md4c`](../../templates/md4c) (`mcpp new app --template mcpplibs.mwrap@<version>:md4c`).

Tests: [tests/](tests) (`python3 tools/test_module.py md4c`); [tests/compat](tests/compat) is the descriptor's own header test.
Migrated from [mcpplibs/md4c-m](https://github.com/mcpplibs/md4c-m) at `mwrap-0.5.3.1`, module names and API unchanged.
