#include <hnswlib/hnswlib.h>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.hnswlib builds an L2 index and returns exact nearest neighbor", tag{"compat"}, [] {
    hnswlib::L2Space space(2);
    hnswlib::HierarchicalNSW<float> index(&space, 16, 8, 50);
    float a[2] = {0.0f, 0.0f};
    float b[2] = {10.0f, 0.0f};
    index.addPoint(a, 1);
    index.addPoint(b, 2);
    auto res = index.searchKnn(a, 1);
    expect(fatal(eq(res.size(), std::size_t{1})));
    expect(eq(res.top().second, static_cast<hnswlib::labeltype>(1)));
}};
