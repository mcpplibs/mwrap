import mcpplibs.mwrap;

namespace mwrap = mcpplibs::mwrap;

static_assert(mwrap::version_major >= 0 && mwrap::version_minor >= 0 && mwrap::version_patch >= 0);

// version_string is "major.minor.patch", written from the same three numbers.
constexpr bool same(const char* text, int major, int minor, int patch) {
    int parts[3] = {0, 0, 0};
    int index = 0;
    bool digit = false;
    for (; *text; ++text) {
        if (*text == '.') {
            if (!digit || ++index > 2) return false;
            digit = false;
        } else if (*text >= '0' && *text <= '9') {
            parts[index] = parts[index] * 10 + (*text - '0');
            digit = true;
        } else {
            return false;
        }
    }
    return digit && index == 2 && parts[0] == major && parts[1] == minor && parts[2] == patch;
}

static_assert(same(mwrap::version_string, mwrap::version_major, mwrap::version_minor, mwrap::version_patch));

int main() { return 0; }
