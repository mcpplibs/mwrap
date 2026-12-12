// stb_rect_pack through the module: rectangles are placed in a bin, inside it and apart.
import std;
import mcpplibs.mwrap.stb;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace {

bool apart(const stbrp_rect& a, const stbrp_rect& b) {
    return a.x + a.w <= b.x || b.x + b.w <= a.x || a.y + a.h <= b.y || b.y + b.h <= a.y;
}

}  // namespace

UTest pack_fits{"rectangles that fit are all placed, inside the bin and apart", tag{"rect pack"}, [] {
    constexpr int bin = 64;
    std::vector<stbrp_node> nodes(bin);
    stbrp_context context;
    stbrp_init_target(&context, bin, bin, nodes.data(), static_cast<int>(nodes.size()));
    std::vector<stbrp_rect> rects;
    for (int i = 0; i < 20; ++i) rects.push_back(stbrp_rect{.id = i, .w = 6 + (i * 7) % 11, .h = 5 + (i * 3) % 13});
    expect(ne(stbrp_pack_rects(&context, rects.data(), static_cast<int>(rects.size())), 0));
    for (const auto& r : rects) {
        expect(ne(r.was_packed, 0)) << "rect " << r.id;
        expect(ge(r.x, 0));
        expect(ge(r.y, 0));
        expect(le(r.x + r.w, bin));
        expect(le(r.y + r.h, bin));
    }
    for (std::size_t i = 0; i < rects.size(); ++i)
        for (std::size_t j = i + 1; j < rects.size(); ++j) expect(apart(rects[i], rects[j])) << i << " and " << j << " overlap";
}};

UTest pack_overflows{"a bin that is too small leaves some unplaced and says so", tag{"rect pack"}, [] {
    constexpr int bin = 16;
    std::vector<stbrp_node> nodes(bin);
    stbrp_context context;
    stbrp_init_target(&context, bin, bin, nodes.data(), static_cast<int>(nodes.size()));
    std::vector<stbrp_rect> rects(5, stbrp_rect{.id = 0, .w = 10, .h = 10});
    for (int i = 0; i < 5; ++i) rects[i].id = i;
    expect(eq(stbrp_pack_rects(&context, rects.data(), 5), 0));
    const auto placed = std::count_if(rects.begin(), rects.end(), [](const stbrp_rect& r) { return r.was_packed != 0; });
    expect(eq(placed, 1));
}};

UTest heuristics{"each heuristic packs a row of equal rectangles", tag{"rect pack"}, [] {
    for (const int heuristic : {STBRP_HEURISTIC_Skyline_default, STBRP_HEURISTIC_Skyline_BL_sortHeight, STBRP_HEURISTIC_Skyline_BF_sortHeight}) {
        std::vector<stbrp_node> nodes(32);
        stbrp_context context;
        stbrp_init_target(&context, 32, 8, nodes.data(), 32);
        stbrp_setup_heuristic(&context, heuristic);
        std::vector<stbrp_rect> rects(4, stbrp_rect{.id = 0, .w = 8, .h = 8});
        expect(ne(stbrp_pack_rects(&context, rects.data(), 4), 0)) << "heuristic " << heuristic;
    }
}};
