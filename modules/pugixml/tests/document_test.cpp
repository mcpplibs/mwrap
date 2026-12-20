// A document through the module: parse, walk, change, write and parse again; a parse error with its offset.
#include <sstream>
#include <string>
#include <string_view>
import mcpplibs.mwrap.pugixml;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

constexpr std::string_view drawing = R"(<?xml version="1.0"?>
<svg width="64" height="32">
  <!-- two shapes -->
  <rect id="a" x="1.5" y="2" fill="red"/>
  <circle id="b" r="7" fill="blue">dot</circle>
</svg>)";

}  // namespace

UTest pugixml_parse_walk{"a document parses and its nodes are walked", tag{"document"}, [] {
    pugi::xml_document document;
    pugi::xml_parse_result result = document.load_buffer(drawing.data(), drawing.size(),
                                                         pugi::parse_default | pugi::parse_comments);
    expect(fatal(eq(result.status, pugi::status_ok)));
    expect(static_cast<bool>(result));

    pugi::xml_node svg = document.child("svg");
    expect(fatal(static_cast<bool>(svg)));
    expect(eq(svg.attribute("width").as_int(), 64));
    expect(eq(svg.attribute("height").as_uint(), 32u));

    int elements = 0;
    int comments = 0;
    for (pugi::xml_node child : svg.children()) {
        if (child.type() == pugi::node_element) ++elements;
        if (child.type() == pugi::node_comment) ++comments;
    }
    expect(eq(elements, 2));
    expect(eq(comments, 1));

    pugi::xml_node rect = svg.find_child_by_attribute("rect", "id", "a");
    expect(eq(rect.attribute("x").as_double(), 1.5));
    expect(eq(std::string_view{svg.child("circle").child_value()}, std::string_view{"dot"}));
}};

UTest pugixml_round_trip{"a changed document is written and reads back the same", tag{"document"}, [] {
    pugi::xml_document document;
    expect(fatal(eq(document.load_string(drawing.data()).status, pugi::status_ok)));
    pugi::xml_node svg = document.child("svg");
    pugi::xml_node path = svg.append_child("path");
    path.append_attribute("d") = "M0 0 L10 10 Z";
    path.append_attribute("opacity") = 0.25;
    svg.remove_child(svg.child("circle"));

    std::ostringstream written;
    document.save(written, "  ", pugi::format_default | pugi::format_no_declaration);
    std::string text = written.str();

    pugi::xml_document again;
    expect(fatal(eq(again.load_string(text.c_str()).status, pugi::status_ok)));
    pugi::xml_node read = again.child("svg");
    expect(!read.child("circle"));
    expect(eq(std::string_view{read.child("path").attribute("d").value()}, std::string_view{"M0 0 L10 10 Z"}));
    expect(eq(read.child("path").attribute("opacity").as_double(), 0.25));

    std::ostringstream rewritten;
    again.save(rewritten, "  ", pugi::format_default | pugi::format_no_declaration);
    expect(eq(rewritten.str(), text));
}};

UTest pugixml_parse_error{"a malformed document reports its status and offset", tag{"document"}, [] {
    constexpr std::string_view broken = "<a><b></a>";
    pugi::xml_document document;
    pugi::xml_parse_result result = document.load_buffer(broken.data(), broken.size());
    expect(!result);
    expect(eq(result.status, pugi::status_end_element_mismatch));
    expect(eq(result.offset, static_cast<std::ptrdiff_t>(8)));
    expect(!std::string_view{result.description()}.empty());
}};
