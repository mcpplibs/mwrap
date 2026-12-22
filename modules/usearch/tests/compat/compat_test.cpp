#include <usearch/index_dense.hpp>

import std;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_api{"compat.usearch indexes and searches float vectors", tag{"compat"}, [] {
    using namespace unum::usearch;
    auto metric = metric_punned_t::builtin(2, metric_kind_t::l2sq_k, scalar_kind_t::f32_k);
    auto made = index_dense_t::make(metric);
    expect(static_cast<bool>(made));
    auto& index = made.index;
    expect(static_cast<bool>(index.try_reserve(4)));
    float a[2] = {0.0f, 0.0f};
    float b[2] = {5.0f, 0.0f};
    expect(static_cast<bool>(index.add(1, a)));
    expect(static_cast<bool>(index.add(2, b)));
    auto res = index.search(a, 1);
    expect(eq(res.size(), std::size_t{1}));
    expect(eq(res[0].member.key, std::uint64_t{1}));
}};
