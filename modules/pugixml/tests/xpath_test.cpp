// XPath 1.0 through the module: node sets, values, variables, and a query that does not compile.
#include <string>
#include <string_view>
import mcpplibs.mwrap.pugixml;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

constexpr const char* library = R"(<library>
  <book year="1999"><title>A</title><price>10</price></book>
  <book year="2004"><title>B</title><price>25.5</price></book>
  <book year="2011"><title>C</title><price>4.5</price></book>
</library>)";

}  // namespace

UTest pugixml_xpath_nodes{"an XPath query selects nodes in document order", tag{"xpath"}, [] {
    pugi::xml_document document;
    expect(fatal(eq(document.load_string(library).status, pugi::status_ok)));

    pugi::xpath_node_set recent = document.select_nodes("/library/book[@year > 2000]/title");
    expect(fatal(eq(recent.size(), static_cast<std::size_t>(2))));
    expect(eq(std::string_view{recent[0].node().child_value()}, std::string_view{"B"}));
    expect(eq(std::string_view{recent[1].node().child_value()}, std::string_view{"C"}));

    pugi::xpath_node first = document.select_node("//book[1]/@year");
    expect(eq(first.attribute().as_int(), 1999));
}};

UTest pugixml_xpath_values{"an XPath expression evaluates to a number, a string and a boolean", tag{"xpath"}, [] {
    pugi::xml_document document;
    expect(fatal(eq(document.load_string(library).status, pugi::status_ok)));

    pugi::xpath_query total("sum(//price)");
    expect(eq(total.return_type(), pugi::xpath_type_number));
    expect(eq(total.evaluate_number(document), 40.0));

    pugi::xpath_query titles("concat(//book[2]/title, '-', count(//book))");
    expect(eq(titles.evaluate_string(document), pugi::string_t{"B-3"}));

    pugi::xpath_variable_set variables;
    variables.set("limit", 5.0);
    pugi::xpath_query cheap("count(//book[price < $limit]) = 1", &variables);
    expect(cheap.evaluate_boolean(document));
}};

UTest pugixml_xpath_error{"an XPath query that does not compile throws xpath_exception", tag{"xpath"}, [] {
    bool thrown = false;
    try {
        pugi::xpath_query broken("//book[");
    } catch (const pugi::xpath_exception& error) {
        thrown = true;
        expect(!std::string_view{error.what()}.empty());
        expect(!error.result());
    }
    expect(thrown);
}};
