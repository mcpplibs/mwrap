import std;
import mcpplibs.mwrap.expat;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::expat::macros;

UTest expat_parse_callbacks{"parse XML elements, attributes, text and detect syntax errors", tag{"xml"}, [] {
    struct State {
        std::vector<std::string> events;
    } state;

    XML_Parser p = XML_ParserCreate(nullptr);
    expect(p != nullptr);
    XML_SetUserData(p, &state);
    XML_SetElementHandler(
        p,
        [](void* ud, const XML_Char* name, const XML_Char** attrs) {
            std::string ev = std::string("+") + name;
            for (int i = 0; attrs[i]; i += 2) {
                ev += " " + std::string(attrs[i]) + "=" + attrs[i + 1];
            }
            static_cast<State*>(ud)->events.push_back(std::move(ev));
        },
        [](void* ud, const XML_Char* name) {
            static_cast<State*>(ud)->events.push_back(std::string("-") + name);
        });
    XML_SetCharacterDataHandler(p, [](void* ud, const XML_Char* s, int len) {
        if (len > 0) {
            static_cast<State*>(ud)->events.push_back(std::string("=") + std::string(s, static_cast<std::size_t>(len)));
        }
    });

    const std::string_view xml = R"(<root id="42">hello</root>)";
    expect(eq(XML_Parse(p, xml.data(), static_cast<int>(xml.size()), XML_TRUE), XML_STATUS_OK));
    expect(eq(state.events.size(), std::size_t{3}));
    expect(eq(state.events[0], std::string{"+root id=42"}));
    expect(eq(state.events[1], std::string{"=hello"}));
    expect(eq(state.events[2], std::string{"-root"}));

    XML_ParserReset(p, nullptr);
    const std::string_view bad = "<root></other>";
    expect(eq(XML_Parse(p, bad.data(), static_cast<int>(bad.size()), XML_TRUE), XML_STATUS_ERROR));
    expect(eq(XML_GetErrorCode(p), XML_ERROR_TAG_MISMATCH));
    expect(XML_ErrorString(XML_GetErrorCode(p)) != nullptr);
    XML_ParserFree(p);
}};

UTest expat_namespaces{"XML_ParserCreateNS expands namespace URIs", tag{"ns"}, [] {
    std::string seen;
    XML_Parser p = XML_ParserCreateNS(nullptr, '|');
    expect(p != nullptr);
    XML_SetUserData(p, &seen);
    XML_SetStartElementHandler(p, [](void* ud, const XML_Char* name, const XML_Char**) {
        *static_cast<std::string*>(ud) = name;
    });
    const std::string_view xml = R"(<x:a xmlns:x="urn:test"/>)";
    expect(eq(XML_Parse(p, xml.data(), static_cast<int>(xml.size()), XML_TRUE), XML_STATUS_OK));
    expect(eq(seen, std::string{"urn:test|a"}));
    XML_ParserFree(p);
}};
