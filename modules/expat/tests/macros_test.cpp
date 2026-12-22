import std;
import mcpplibs.mwrap.expat;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::expat::macros;

static_assert(XML_MAJOR_VERSION == 2);
static_assert(XML_MINOR_VERSION == 7);
static_assert(XML_MICRO_VERSION == 1);

UTest expat_macros{"XML_* constants are exported by mcpplibs.mwrap.expat.macros", tag{"macros"}, [] {
    expect(eq(XML_TRUE, 1));
    expect(eq(XML_FALSE, 0));
    expect(eq(std::string_view{XML_ExpatVersion()}, std::string_view{"expat_2.7.1"}));
}};
