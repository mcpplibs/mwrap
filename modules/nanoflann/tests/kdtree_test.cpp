// k-d trees through the module, held to brute force: k nearest and radius searches in 3 and 6 dimensions over a
// cloud from a fixed seed, the same answers from a tree built twice, a dynamic index with points added and removed.
import std;
import mcpplibs.mwrap.nanoflann;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

// A cloud of `Dim`-dimensional points, the dataset adaptor nanoflann reads.
template <std::size_t Dim>
struct Cloud {
    std::vector<std::array<double, Dim>> points;
    [[nodiscard]] std::size_t kdtree_get_point_count() const { return points.size(); }
    [[nodiscard]] double kdtree_get_pt(std::size_t index, std::size_t dimension) const { return points[index][dimension]; }
    template <class Box>
    bool kdtree_get_bbox(Box&) const {
        return false;
    }
};

template <std::size_t Dim>
Cloud<Dim> cloud_of(std::size_t count, std::uint32_t seed) {
    std::mt19937 engine(seed);
    std::uniform_real_distribution<double> unit(0.0, 1.0);
    Cloud<Dim> cloud;
    cloud.points.resize(count);
    for (auto& point : cloud.points)
        for (double& coordinate : point) coordinate = unit(engine);
    return cloud;
}

template <std::size_t Dim>
double squared(const std::array<double, Dim>& a, const std::array<double, Dim>& b) {
    double sum = 0;
    for (std::size_t d = 0; d < Dim; ++d) sum += (a[d] - b[d]) * (a[d] - b[d]);
    return sum;
}

template <std::size_t Dim>
using Tree = nanoflann::KDTreeSingleIndexAdaptor<nanoflann::L2_Simple_Adaptor<double, Cloud<Dim>>, Cloud<Dim>, Dim, std::size_t>;

template <std::size_t Dim>
void against_brute_force(std::uint32_t seed) {
    const Cloud<Dim> cloud = cloud_of<Dim>(2000, seed);
    Tree<Dim> tree(Dim, cloud, nanoflann::KDTreeSingleIndexAdaptorParams(10));
    const Cloud<Dim> queries = cloud_of<Dim>(50, seed + 1);
    for (const auto& query : queries.points) {
        // The 8 nearest, in order, are brute force's 8 nearest.
        std::array<std::size_t, 8> found{};
        std::array<double, 8> distances{};
        expect(fatal(eq(tree.knnSearch(query.data(), 8, found.data(), distances.data()), std::size_t{8})));
        std::vector<std::pair<double, std::size_t>> all;
        for (std::size_t index = 0; index < cloud.points.size(); ++index) all.emplace_back(squared(query, cloud.points[index]), index);
        std::ranges::sort(all);
        for (std::size_t at = 0; at < 8; ++at) {
            expect(eq(found[at], all[at].second));
            expect(eq(distances[at], all[at].first));
        }
        // Within a radius (squared, for L2; a point exactly on it is outside): brute force's 20 nearest.
        const double radius = (all[19].first + all[20].first) / 2;
        std::vector<nanoflann::ResultItem<std::size_t, double>> within;
        const std::size_t count = tree.radiusSearch(query.data(), radius, within);
        std::set<std::size_t> expected_set, found_set;
        for (const auto& [distance, index] : all)
            if (distance < radius) expected_set.insert(index);
        for (const auto& item : within) found_set.insert(item.first);
        expect(eq(count, expected_set.size()));
        expect(found_set == expected_set);
        expect(eq(count, std::size_t{20}));
    }
}

}  // namespace

UTest test_knn_3d{"k nearest and radius searches in 3 dimensions are brute force's", tag{"kdtree"}, [] { against_brute_force<3>(7); }};
UTest test_knn_6d{"and in 6 dimensions", tag{"kdtree"}, [] { against_brute_force<6>(11); }};

UTest test_deterministic{"a tree built twice from the same cloud answers the same", tag{"kdtree"}, [] {
    const Cloud<3> cloud = cloud_of<3>(5000, 3);
    Tree<3> first(3, cloud, nanoflann::KDTreeSingleIndexAdaptorParams(16));
    Tree<3> second(3, cloud, nanoflann::KDTreeSingleIndexAdaptorParams(16));
    const Cloud<3> queries = cloud_of<3>(100, 4);
    for (const auto& query : queries.points) {
        std::array<std::size_t, 5> a{}, b{};
        std::array<double, 5> da{}, db{};
        (void)first.knnSearch(query.data(), 5, a.data(), da.data());
        (void)second.knnSearch(query.data(), 5, b.data(), db.data());
        expect(a == b && da == db);
    }
}};

UTest test_dynamic{"a dynamic index: points added later are found, a removed one is not", tag{"dynamic"}, [] {
    Cloud<2> cloud;
    cloud.points = {{0.0, 0.0}, {1.0, 0.0}, {0.0, 1.0}};
    using Dynamic = nanoflann::KDTreeSingleIndexDynamicAdaptor<nanoflann::L2_Simple_Adaptor<double, Cloud<2>>, Cloud<2>, 2, std::size_t>;
    Dynamic index(2, cloud, nanoflann::KDTreeSingleIndexAdaptorParams(4));
    cloud.points.push_back({5.0, 5.0});
    index.addPoints(3, 3);
    const std::array<double, 2> near_new{4.9, 5.1};
    std::size_t found = 99;
    double distance = 0;
    nanoflann::KNNResultSet<double, std::size_t> one(1);
    one.init(&found, &distance);
    index.findNeighbors(one, near_new.data());
    expect(eq(found, std::size_t{3}));
    index.removePoint(3);
    nanoflann::KNNResultSet<double, std::size_t> again(1);
    again.init(&found, &distance);
    index.findNeighbors(again, near_new.data());
    expect(found != std::size_t{3});
}};
