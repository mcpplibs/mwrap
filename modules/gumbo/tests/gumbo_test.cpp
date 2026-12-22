import std;
import mcpplibs.mwrap.gumbo;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {
const GumboNode* find_tag(const GumboNode* node, GumboTag tag) {
    if (node->type != GUMBO_NODE_ELEMENT) return nullptr;
    if (node->v.element.tag == tag) return node;
    const GumboVector* children = &node->v.element.children;
    for (unsigned int i = 0; i < children->length; ++i) {
        if (const auto* found = find_tag(static_cast<const GumboNode*>(children->data[i]), tag)) {
            return found;
        }
    }
    return nullptr;
}
}  // namespace

UTest gumbo_parse_html{"gumbo parses HTML5 document, locates elements and attributes", tag{"gumbo"}, [] {
    const char* html = R"(<!doctype html><html><head><title>Hello</title></head><body><a href="https://example.com">link</a></body></html>)";
    GumboOutput* out = gumbo_parse(html);
    expect(out != nullptr);
    expect(eq(out->root->v.element.tag, GUMBO_TAG_HTML));

    const GumboNode* title = find_tag(out->root, GUMBO_TAG_TITLE);
    expect(title != nullptr);
    expect(title->v.element.children.length == 1);
    const auto* title_text = static_cast<const GumboNode*>(title->v.element.children.data[0]);
    expect(eq(std::string_view{title_text->v.text.text}, std::string_view{"Hello"}));

    const GumboNode* link = find_tag(out->root, GUMBO_TAG_A);
    expect(link != nullptr);
    GumboAttribute* href = gumbo_get_attribute(&link->v.element.attributes, "href");
    expect(href != nullptr);
    expect(eq(std::string_view{href->value}, std::string_view{"https://example.com"}));

    expect(eq(std::string_view{gumbo_normalized_tagname(GUMBO_TAG_A)}, std::string_view{"a"}));
    gumbo_destroy_output(&kGumboDefaultOptions, out);
}};
