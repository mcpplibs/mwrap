// The constants upstream declares with internal linkage, re-declared in mcpplibs::mwrap::clipper2, and the version;
// a range error raised through DoError, which patches/0001 makes inline so that an importing unit links to it.
import std;
import mcpplibs.mwrap.clipper2;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace clipper2 = mcpplibs::mwrap::clipper2;

static_assert(clipper2::precision_error_i == 1 && clipper2::scale_error_i == 2 && clipper2::non_pair_error_i == 4);
static_assert(clipper2::undefined_error_i == 32 && clipper2::range_error_i == 64);
static_assert(clipper2::CLIPPER2_MAX_DEC_PRECISION == 8);

UTest test_constants{"the re-declared constants, the version, and a range error", tag{"constants"}, [] {
    expect(eq(std::string_view{clipper2::CLIPPER2_VERSION}, std::string_view{"2.0.1"}));
    expect(Clipper2Lib::max_coord > 1e18 && Clipper2Lib::min_coord == -Clipper2Lib::max_coord);
    using Clipper2Lib::PointD;
    const Clipper2Lib::PathsD huge{Clipper2Lib::PathD{PointD(0.0, 0.0), PointD(1e300, 0.0), PointD(0.0, 1e300)}};
    int error = 0;
    bool thrown = false;
    try {
        (void)Clipper2Lib::ScalePaths<std::int64_t, double>(huge, 1.0, error);
    } catch (const Clipper2Lib::Clipper2Exception& exception) {
        thrown = true;
        expect(eq(std::string_view{exception.what()}, std::string_view{"Values exceed permitted range"}));
    }
    expect(thrown);
    expect(eq(error & clipper2::range_error_i, clipper2::range_error_i));
}};
