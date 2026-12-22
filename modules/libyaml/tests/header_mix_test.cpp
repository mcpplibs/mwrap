#include <yaml.h>

import std;
import mcpplibs.mwrap.libyaml;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <yaml.h> and module name the same entities", tag{"header mix"}, [] {
    expect(eq(std::string_view{yaml_get_version_string()}, std::string_view{"0.2.7"}));
    expect(eq(std::string_view{YAML_BOOL_TAG}, std::string_view{"tag:yaml.org,2002:bool"}));
}};
