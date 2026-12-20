# pugixml

[pugixml](https://github.com/zeux/pugixml) 1.16, built in: a light-weight DOM XML parser and writer with XPath 1.0.
`compat.pugixml` builds the library (`src/pugixml.cpp`, MIT) from the release archive with the default
configuration, and these units make it a module. Upstream record: [upstreams/pugixml](../../upstreams/pugixml/upstream.toml).

| Feature | Modules |
|---|---|
| `pugixml` | `import mcpplibs.mwrap.pugixml;`: `pugixml.hpp` (namespace `pugi`), re-exporting `mcpplibs.mwrap.pugixml.macros` |

The macros are in `mcpplibs::mwrap::pugixml::macros`: `PUGIXML_VERSION` (1160) and `PUGIXML_CHAR` as a type
alias. `PUGIXML_TEXT`, a token paste, stays a macro in `<mwrap/pugixml/macros.hpp>`; include it before the first
import.

```cpp
import mcpplibs.mwrap.pugixml;

pugi::xml_document document;
pugi::xml_parse_result result = document.load_string("<a><b x='1'/><b x='2'/></a>");
if (!result) { /* result.description(), result.offset */ }
for (pugi::xpath_node b : document.select_nodes("/a/b[@x > 1]"))
    b.node().append_attribute("seen") = true;
document.save(std::cout);
```

## What to know

- **The default configuration.** `compat.pugixml` defines none of the `pugiconfig.hpp` switches: `char` strings (no
  `PUGIXML_WCHAR_MODE`), XPath on, exceptions on (a query that does not compile throws `pugi::xpath_exception`), the
  regular (not compact) node layout, and `std::string_view` overloads, since the language is C++23.
- **A document owns its nodes.** `xml_node`, `xml_attribute` and `xml_text` are handles into an `xml_document`; they
  stay valid while the document lives and the node is not removed.
- **Every `#include` before the first `import`.** A unit that also includes `<pugixml.hpp>` names the same entities
  as the module ([the header-mix test](tests/header_mix_test.cpp)).

Tests: [tests/](tests) (`python3 tools/test_module.py pugixml`): parsing, walking, a write-and-read round trip, a parse
error with its offset, XPath node sets, values, variables and a query error, the macros, a header mix, and a compat
header test. Export audit: [surface.toml](surface.toml). Template: [templates/pugixml](../../templates/pugixml).
