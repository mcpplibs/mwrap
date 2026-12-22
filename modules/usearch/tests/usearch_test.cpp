import std;
import mcpplibs.mwrap.usearch;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace unum::usearch;

UTest usearch_l2_and_cos{"index_dense_t L2 and cosine search, get, remove, and dimensions", tag{"vector"}, [] {
    auto metric = metric_punned_t::builtin(4, metric_kind_t::l2sq_k, scalar_kind_t::f32_k);
    auto made = index_dense_t::make(metric);
    expect(static_cast<bool>(made));
    auto& index = made.index;
    expect(static_cast<bool>(index.try_reserve(8)));

    const float v0[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    const float v1[4] = {1.0f, 0.0f, 0.0f, 0.0f};
    const float v2[4] = {0.0f, 3.0f, 0.0f, 0.0f};
    const float v3[4] = {5.0f, 5.0f, 5.0f, 5.0f};
    expect(static_cast<bool>(index.add(10, v0)));
    expect(static_cast<bool>(index.add(11, v1)));
    expect(static_cast<bool>(index.add(12, v2)));
    expect(static_cast<bool>(index.add(13, v3)));
    expect(eq(index.size(), std::size_t{4}));
    expect(eq(index.dimensions(), std::size_t{4}));

    auto res = index.search(v1, 2);
    expect(eq(res.size(), std::size_t{2}));
    expect(eq(res[0].member.key, std::uint64_t{11}));
    expect(near(res[0].distance, 0.0f, 1e-5f));
    expect(eq(res[1].member.key, std::uint64_t{10}));

    expect(index.contains(10));
    expect(static_cast<bool>(index.remove(10)));
    auto res2 = index.search(v0, 1);
    expect(eq(res2.size(), std::size_t{1}));
    expect(eq(res2[0].member.key, std::uint64_t{11}));

    auto cos_metric = metric_punned_t::builtin(3, metric_kind_t::cos_k, scalar_kind_t::f32_k);
    auto cmade = index_dense_t::make(cos_metric);
    expect(static_cast<bool>(cmade));
    auto& cidx = cmade.index;
    expect(static_cast<bool>(cidx.try_reserve(4)));
    const float a[3] = {1.0f, 0.0f, 0.0f};
    const float b[3] = {0.0f, 1.0f, 0.0f};
    const float q[3] = {0.9f, 0.1f, 0.0f};
    expect(static_cast<bool>(cidx.add(100, a)));
    expect(static_cast<bool>(cidx.add(200, b)));
    auto cres = cidx.search(q, 1);
    expect(eq(cres[0].member.key, std::uint64_t{100}));
}};
