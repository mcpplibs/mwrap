import std;
import mcpplibs.mwrap.libyaml;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::libyaml::macros;

UTest version_parse_and_emit{"version, event parsing, document DOM load, emitter round-trip and error path", tag{"api"}, [] {
    expect(eq(std::string_view{yaml_get_version_string()}, std::string_view{"0.2.7"}));
    int maj = -1, min = -1, pat = -1;
    yaml_get_version(&maj, &min, &pat);
    expect(eq(maj, 0));
    expect(eq(min, 2));
    expect(eq(pat, 7));

    const std::string_view input = "name: mwrap\nitems:\n  - one\n  - two\n";
    yaml_parser_t parser{};
    expect(fatal(ne(yaml_parser_initialize(&parser), 0)));
    yaml_parser_set_input_string(&parser, reinterpret_cast<const unsigned char*>(input.data()), input.size());

    yaml_document_t doc{};
    expect(fatal(ne(yaml_parser_load(&parser, &doc), 0)));
    yaml_node_t* root = yaml_document_get_root_node(&doc);
    expect(fatal(ne(root, static_cast<yaml_node_t*>(nullptr))));
    expect(eq(root->type, YAML_MAPPING_NODE));

    // Verify key/value pairs in root mapping
    bool found_name = false;
    std::size_t items_count = 0;
    for (yaml_node_pair_t* p = root->data.mapping.pairs.start; p < root->data.mapping.pairs.top; ++p) {
        yaml_node_t* k = yaml_document_get_node(&doc, p->key);
        yaml_node_t* v = yaml_document_get_node(&doc, p->value);
        const std::string_view ks{reinterpret_cast<const char*>(k->data.scalar.value), k->data.scalar.length};
        if (ks == "name") {
            const std::string_view vs{reinterpret_cast<const char*>(v->data.scalar.value), v->data.scalar.length};
            expect(eq(vs, std::string_view{"mwrap"}));
            found_name = true;
        } else if (ks == "items") {
            expect(eq(v->type, YAML_SEQUENCE_NODE));
            items_count = static_cast<std::size_t>(v->data.sequence.items.top - v->data.sequence.items.start);
        }
    }
    expect(found_name);
    expect(eq(items_count, std::size_t{2}));
    yaml_parser_delete(&parser);

    // Emit document back to string
    yaml_emitter_t emitter{};
    expect(fatal(ne(yaml_emitter_initialize(&emitter), 0)));
    std::string emitted;
    yaml_emitter_set_output(
        &emitter,
        [](void* data, unsigned char* buffer, std::size_t size) -> int {
            static_cast<std::string*>(data)->append(reinterpret_cast<const char*>(buffer), size);
            return 1;
        },
        &emitted);
    expect(fatal(ne(yaml_emitter_dump(&emitter, &doc), 0)));
    yaml_emitter_delete(&emitter);
    // yaml_emitter_dump destroys doc automatically
    expect(ne(emitted.find("mwrap"), std::string::npos));
    expect(ne(emitted.find("two"), std::string::npos));

    // Invalid YAML error path
    const std::string_view bad = "a: [unterminated\n";
    expect(fatal(ne(yaml_parser_initialize(&parser), 0)));
    yaml_parser_set_input_string(&parser, reinterpret_cast<const unsigned char*>(bad.data()), bad.size());
    yaml_document_t bad_doc{};
    expect(eq(yaml_parser_load(&parser, &bad_doc), 0));
    expect(ne(parser.error, YAML_NO_ERROR));
    yaml_parser_delete(&parser);
}};

UTest event_stream_and_tags{"event-stream parser observes YAML scalar and sequence events", tag{"api"}, [] {
    const std::string_view input = "[a, b]\n";
    yaml_parser_t parser{};
    expect(fatal(ne(yaml_parser_initialize(&parser), 0)));
    yaml_parser_set_input_string(&parser, reinterpret_cast<const unsigned char*>(input.data()), input.size());
    int scalars = 0;
    yaml_event_t ev{};
    for (;;) {
        expect(fatal(ne(yaml_parser_parse(&parser, &ev), 0)));
        const bool done = (ev.type == YAML_STREAM_END_EVENT);
        if (ev.type == YAML_SCALAR_EVENT) ++scalars;
        yaml_event_delete(&ev);
        if (done) break;
    }
    expect(eq(scalars, 2));
    yaml_parser_delete(&parser);
}};
