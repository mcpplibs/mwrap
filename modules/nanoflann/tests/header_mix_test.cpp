// A unit that includes <nanoflann.hpp> and imports the module: every #include before the first import.
#include <nanoflann.hpp>
import std;
import mcpplibs.mwrap.nanoflann;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {
struct Line {
    std::vector<double> xs{3.0, 1.0, 2.0};
    [[nodiscard]] std::size_t kdtree_get_point_count() const { return xs.size(); }
    [[nodiscard]] double kdtree_get_pt(std::size_t index, std::size_t) const { return xs[index]; }
    template <class Box>
    bool kdtree_get_bbox(Box&) const {
        return false;
    }
};
}  // namespace

UTest test_header_mix{"the header and the module name the same entities", tag{"header-mix"}, [] {
    const Line line;
    nanoflann::KDTreeSingleIndexAdaptor<nanoflann::L1_Adaptor<double, Line>, Line, 1, std::size_t> tree(1, line);
    const double query = 1.9;
    std::size_t found = 0;
    double distance = 0;
    expect(eq(tree.knnSearch(&query, 1, &found, &distance), std::size_t{1}));
    expect(eq(found, std::size_t{2}));
    expect(eq(std::string_view{NANOFLANN_VERSION_STRING}, std::string_view{"2.1.1"}));
}};
