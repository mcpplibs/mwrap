import mcpplibs.mwrap;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;

namespace mwrap = mcpplibs::mwrap;

static_assert(mwrap::version_year >= 2026 && mwrap::version_month >= 1 && mwrap::version_month <= 12 &&
              mwrap::version_day >= 1 && mwrap::version_day <= 31 && mwrap::version_build >= 1);

// version_string is "year.month.day.build", written from the same four numbers.
constexpr bool same(const char* text, int year, int month, int day, int build) {
    int parts[4] = {0, 0, 0, 0};
    int index = 0;
    bool digit = false;
    for (; *text; ++text) {
        if (*text == '.') {
            if (!digit || ++index > 3) return false;
            digit = false;
        } else if (*text >= '0' && *text <= '9') {
            parts[index] = parts[index] * 10 + (*text - '0');
            digit = true;
        } else {
            return false;
        }
    }
    return digit && index == 3 && parts[0] == year && parts[1] == month && parts[2] == day && parts[3] == build;
}

static_assert(same(mwrap::version_string, mwrap::version_year, mwrap::version_month, mwrap::version_day,
                   mwrap::version_build));

UTest version{"the version is year.month.day.build", tag{"version"}, [] {
    expect(same(mwrap::version_string, mwrap::version_year, mwrap::version_month, mwrap::version_day, mwrap::version_build));
    expect(ge(mwrap::version_year, 2026));
    expect(ge(mwrap::version_build, 1));
}};
