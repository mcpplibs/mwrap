#include <usearch/index_dense.hpp>

import std;
import mcpplibs.mwrap.usearch;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest header_mix{"raw <usearch/index_dense.hpp> and module name the same entities", tag{"mix"}, [] {
    using namespace unum::usearch;
    auto metric = metric_punned_t::builtin(2, metric_kind_t::l2sq_k, scalar_kind_t::f32_k);
    auto made = index_dense_t::make(metric);
    expect(static_cast<bool>(made));
    auto& index = made.index;
    expect(static_cast<bool>(index.try_reserve(2)));
    float v[2] = {1.0f, 2.0f};
    expect(static_cast<bool>(index.add(7, v)));
    expect(eq(index.search(v, 1)[0].member.key, std::uint64_t{7}));
}};
