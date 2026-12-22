import std;
import mcpplibs.mwrap.hnswlib;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

UTest l2_and_persistence{"L2Space HierarchicalNSW insert, filter, delete, save/load and searchKnnCloserFirst", tag{"api"}, [] {
    constexpr std::size_t dim = 4;
    hnswlib::L2Space space(dim);
    hnswlib::HierarchicalNSW<float> index(&space, 64, 8, 64);
    index.setEf(32);

    const float pts[4][dim] = {
        {0.0f, 0.0f, 0.0f, 0.0f},
        {1.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 2.0f, 0.0f, 0.0f},
        {5.0f, 5.0f, 5.0f, 5.0f},
    };
    for (hnswlib::labeltype i = 0; i < 4; ++i) {
        index.addPoint(pts[i], i + 10);
    }

    auto res = index.searchKnnCloserFirst(pts[1], 2);
    expect(fatal(eq(res.size(), std::size_t{2})));
    expect(eq(res[0].second, static_cast<hnswlib::labeltype>(11)));
    expect(near(res[0].first, 0.0f, 1e-5f));
    expect(eq(res[1].second, static_cast<hnswlib::labeltype>(10)));

    struct OnlyEven : hnswlib::BaseFilterFunctor {
        bool operator()(hnswlib::labeltype id) override { return (id % 2) == 0; }
    } filter;
    auto fres = index.searchKnn(pts[1], 1, &filter);
    expect(fatal(eq(fres.size(), std::size_t{1})));
    expect(eq(fres.top().second, static_cast<hnswlib::labeltype>(10)));

    index.markDelete(10);
    auto dres = index.searchKnn(pts[0], 1);
    expect(fatal(eq(dres.size(), std::size_t{1})));
    expect(eq(dres.top().second, static_cast<hnswlib::labeltype>(11)));

    const std::string path = (std::filesystem::temp_directory_path() / "mwrap_hnswlib_test.bin").string();
    index.saveIndex(path);
    hnswlib::HierarchicalNSW<float> loaded(&space, path);
    std::filesystem::remove(path);
    auto lres = loaded.searchKnn(pts[3], 1);
    expect(fatal(eq(lres.size(), std::size_t{1})));
    expect(eq(lres.top().second, static_cast<hnswlib::labeltype>(13)));
}};

UTest inner_product_and_bruteforce{"InnerProductSpace and BruteforceSearch match expected nearest neighbor", tag{"api"}, [] {
    constexpr std::size_t dim = 3;
    hnswlib::InnerProductSpace space(dim);
    hnswlib::BruteforceSearch<float> bf(&space, 16);
    const float a[dim] = {1.0f, 0.0f, 0.0f};
    const float b[dim] = {0.0f, 1.0f, 0.0f};
    const float q[dim] = {0.9f, 0.1f, 0.0f};
    bf.addPoint(a, 100);
    bf.addPoint(b, 200);
    auto res = bf.searchKnn(q, 1);
    expect(fatal(eq(res.size(), std::size_t{1})));
    expect(eq(res.top().second, static_cast<hnswlib::labeltype>(100)));
}};

// The distance functions pick a SIMD path by the dimension: 16 and above by blocks of 16, a residual for what is left.
UTest distances_by_dimension{"L2 and inner-product distances match the scalar sums at dimensions 4, 7, 16, 17, 32 and 35", tag{"api"}, [] {
    for (std::size_t dim : {4uz, 7uz, 16uz, 17uz, 32uz, 35uz}) {
        // One float past the start of the vectors: no SIMD path may assume aligned input.
        std::vector<float> a_store(dim + 1), b_store(dim + 1);
        const std::span<float> a(a_store.data() + 1, dim), b(b_store.data() + 1, dim);
        float l2 = 0.0f, dot = 0.0f;
        for (std::size_t i = 0; i < dim; ++i) {
            a[i] = static_cast<float>(i % 5) * 0.25f;
            b[i] = static_cast<float>(i % 3) * 0.5f;
            l2 += (a[i] - b[i]) * (a[i] - b[i]);
            dot += a[i] * b[i];
        }
        hnswlib::L2Space l2_space(dim);
        hnswlib::InnerProductSpace ip_space(dim);
        expect(near(l2_space.get_dist_func()(a.data(), b.data(), l2_space.get_dist_func_param()), l2, 1e-3f));
        expect(near(ip_space.get_dist_func()(a.data(), b.data(), ip_space.get_dist_func_param()), 1.0f - dot, 1e-3f));
    }
}};
