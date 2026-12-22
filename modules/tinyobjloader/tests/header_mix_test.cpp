#include <tiny_obj_loader.h>

import std;
import mcpplibs.mwrap.tinyobjloader;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <tiny_obj_loader.h> and module name the same entities", tag{"mix"}, [] {
    tinyobj::ObjReader reader;
    expect(reader.ParseFromString("v 0 0 0\nv 1 0 0\nv 0 1 0\nf 1 2 3\n", ""));
    expect(eq(reader.GetShapes().size(), std::size_t{1}));
    expect(eq(reader.GetAttrib().vertices.size(), std::size_t{9}));
}};
