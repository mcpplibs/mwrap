#include <yaml.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.libyaml parses version and a YAML mapping", tag{"compat"}, [] {
    expect(eq(std::string_view{yaml_get_version_string()}, std::string_view{"0.2.7"}));
    yaml_parser_t parser{};
    expect(fatal(ne(yaml_parser_initialize(&parser), 0)));
    const char doc[] = "k: v\n";
    yaml_parser_set_input_string(&parser, reinterpret_cast<const unsigned char*>(doc), sizeof(doc) - 1);
    yaml_document_t document{};
    expect(fatal(ne(yaml_parser_load(&parser, &document), 0)));
    expect(ne(yaml_document_get_root_node(&document), static_cast<yaml_node_t*>(nullptr)));
    yaml_document_delete(&document);
    yaml_parser_delete(&parser);
}};
