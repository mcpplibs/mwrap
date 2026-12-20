// compat.nanoflann through its header: a tree built and searched.
#include <nanoflann.hpp>

#include <array>
#include <cstddef>
#include <vector>

import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {
struct Points {
    std::vector<std::array<float, 2>> points{{0, 0}, {10, 0}, {0, 10}, {10, 10}};
    std::size_t kdtree_get_point_count() const { return points.size(); }
    float kdtree_get_pt(std::size_t index, std::size_t dimension) const { return points[index][dimension]; }
    template <class Box>
    bool kdtree_get_bbox(Box&) const {
        return false;
    }
};
}  // namespace

UTest test_compat_linked{"the header builds and searches a tree", tag{"compat"}, [] {
    const Points points;
    nanoflann::KDTreeSingleIndexAdaptor<nanoflann::L2_Simple_Adaptor<float, Points>, Points, 2, std::size_t> tree(2, points);
    const std::array<float, 2> query{9, 8};
    std::size_t found = 0;
    float distance = 0;
    expect(eq(tree.knnSearch(query.data(), 1, &found, &distance), std::size_t{1}));
    expect(eq(found, std::size_t{3}));
    expect(eq(distance, 5.0f));
}};
