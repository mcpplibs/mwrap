#include <hnswlib/hnswlib.h>

import std;
import mcpplibs.mwrap.hnswlib;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <hnswlib/hnswlib.h> and module name the same entities", tag{"header mix"}, [] {
    hnswlib::L2Space space(2);
    hnswlib::HierarchicalNSW<float> index(&space, 8, 4, 20);
    float v[2] = {1.0f, 2.0f};
    index.addPoint(v, 7);
    auto r = index.searchKnn(v, 1);
    expect(fatal(eq(r.size(), std::size_t{1})));
    expect(eq(r.top().second, static_cast<hnswlib::labeltype>(7)));
}};
