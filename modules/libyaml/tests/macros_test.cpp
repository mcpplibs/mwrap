import std;
import mcpplibs.mwrap.libyaml;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::libyaml::macros;

UTest libyaml_tag_macros{"YAML_*_TAG string constants are exported by mcpplibs.mwrap.libyaml.macros", tag{"macros"}, [] {
    expect(eq(std::string_view{YAML_STR_TAG}, std::string_view{"tag:yaml.org,2002:str"}));
    expect(eq(std::string_view{YAML_INT_TAG}, std::string_view{"tag:yaml.org,2002:int"}));
    expect(eq(std::string_view{YAML_SEQ_TAG}, std::string_view{"tag:yaml.org,2002:seq"}));
    expect(eq(std::string_view{YAML_MAP_TAG}, std::string_view{"tag:yaml.org,2002:map"}));
    expect(eq(std::string_view{YAML_DEFAULT_SCALAR_TAG}, std::string_view{YAML_STR_TAG}));
}};
