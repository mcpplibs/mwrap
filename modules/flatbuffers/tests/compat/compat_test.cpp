#include <flatbuffers/flatbuffers.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.flatbuffers builds and reads a string buffer", tag{"compat"}, [] {
    flatbuffers::FlatBufferBuilder fbb;
    auto s = fbb.CreateString("hi");
    fbb.Finish(s);
    auto* root = flatbuffers::GetRoot<flatbuffers::String>(fbb.GetBufferPointer());
    expect(eq(std::string_view{root->c_str(), root->size()}, std::string_view{"hi"}));
}};
