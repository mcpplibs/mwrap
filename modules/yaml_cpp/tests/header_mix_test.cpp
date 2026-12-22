#include <yaml-cpp/yaml.h>
#include <yaml-cpp/fptostring.h>
#include <yaml-cpp/emitfromevents.h>

import std;
import mcpplibs.mwrap.yaml_cpp;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw yaml-cpp headers and module name the same YAML entities", tag{"header mix"}, [] {
    YAML::Node node = YAML::Load("pi: 3.5\n");
    expect(eq(node["pi"].as<double>(), 3.5));
    expect(eq(YAML::FpToString(1.25), std::string{"1.25"}));
    expect(eq(YAML::NullAnchor, YAML::anchor_t{0}));
    expect(ne(std::string_view{YAML::ErrorMsg::INVALID_NODE}.size(), std::size_t{0}));
}};
