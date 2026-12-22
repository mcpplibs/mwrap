#include <tiny_obj_loader.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.tinyobjloader parses a minimal triangle OBJ", tag{"compat"}, [] {
    tinyobj::ObjReader reader;
    expect(reader.ParseFromString("v 0 0 0\nv 1 0 0\nv 0 1 0\nf 1 2 3\n", ""));
    expect(eq(reader.GetAttrib().vertices.size(), std::size_t{9}));
    expect(eq(reader.GetShapes().size(), std::size_t{1}));
}};
