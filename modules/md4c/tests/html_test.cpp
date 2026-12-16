// md_html, upstream's renderer, through mcpplibs.mwrap.md4c.html.
import std;
import mcpplibs.mwrap.md4c;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace macros = mcpplibs::mwrap::md4c::macros;

namespace {

std::string html(std::string_view md, unsigned parser = 0, unsigned renderer = 0) {
    std::string out;
    const int rc = md_html(
        md.data(), static_cast<MD_SIZE>(md.size()),
        [](const MD_CHAR* s, MD_SIZE n, void* user) { static_cast<std::string*>(user)->append(s, n); }, &out, parser, renderer);
    expect(fatal(eq(rc, 0)));
    return out;
}

}  // namespace

UTest commonmark{"CommonMark is rendered as HTML", tag{"api"}, [] {
    expect(eq(html("# Hi\n\n*a* & <b>\n"), "<h1>Hi</h1>\n<p><em>a</em> &amp; <b></p>\n"));
    expect(eq(html("- a\n- b\n"), "<ul>\n<li>a</li>\n<li>b</li>\n</ul>\n"));
    expect(eq(html("```py\nx = 1\n```\n"), "<pre><code class=\"language-py\">x = 1\n</code></pre>\n"));
}};

UTest entities_decoded{"entities are decoded unless verbatim", tag{"api"}, [] {
    expect(eq(html("&copy; &#x4E2D;\n"), "<p>© 中</p>\n"));
    expect(eq(html("&copy;\n", 0, macros::MD_HTML_FLAG_VERBATIM_ENTITIES), "<p>&copy;</p>\n"));
}};

UTest xhtml_and_bom{"XHTML and BOM options", tag{"api"}, [] {
    expect(eq(html("a  \nb\n\n---\n", 0, macros::MD_HTML_FLAG_XHTML), "<p>a<br />\nb</p>\n<hr />\n"));
    expect(eq(html("\xEF\xBB\xBFx\n", 0, macros::MD_HTML_FLAG_SKIP_UTF8_BOM), "<p>x</p>\n"));
}};

UTest github_extensions{"GitHub extensions", tag{"api"}, [] {
    expect(eq(html("- [ ] todo\n", macros::MD_DIALECT_GITHUB),
              "<ul>\n<li class=\"task-list-item\"><input type=\"checkbox\" class=\"task-list-item-checkbox\" disabled>todo</li>\n</ul>\n"));
    expect(eq(html("|a|\n|-|\n|1|\n", macros::MD_FLAG_TABLES),
              "<table>\n<thead>\n<tr>\n<th>a</th>\n</tr>\n</thead>\n<tbody>\n<tr>\n<td>1</td>\n</tr>\n</tbody>\n</table>\n"));
    expect(eq(html("<b>raw</b>\n", macros::MD_FLAG_NOHTML), "<p>&lt;b&gt;raw&lt;/b&gt;</p>\n"));
}};
