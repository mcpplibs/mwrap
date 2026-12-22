#include <flatbuffers/flatbuffers.h>

import std;
import mcpplibs.mwrap.flatbuffers;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <flatbuffers/flatbuffers.h> and module name the same entities", tag{"mix"}, [] {
    flatbuffers::FlatBufferBuilder fbb;
    auto s = fbb.CreateString("mix");
    fbb.Finish(s);
    auto* root = flatbuffers::GetRoot<flatbuffers::String>(fbb.GetBufferPointer());
    expect(eq(flatbuffers::GetString(root), std::string{"mix"}));
}};
