// The macro constants through mcpplibs.mwrap.md4c.macros.
import mcpplibs.mwrap.md4c.macros;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
namespace macros = mcpplibs::mwrap::md4c::macros;

static_assert(macros::MD_DIALECT_COMMONMARK == 0);
static_assert(macros::MD_FLAG_PERMISSIVEAUTOLINKS ==
              (macros::MD_FLAG_PERMISSIVEEMAILAUTOLINKS | macros::MD_FLAG_PERMISSIVEURLAUTOLINKS | macros::MD_FLAG_PERMISSIVEWWWAUTOLINKS));
static_assert(macros::MD_DIALECT_GITHUB ==
              (macros::MD_FLAG_PERMISSIVEAUTOLINKS | macros::MD_FLAG_TABLES | macros::MD_FLAG_STRIKETHROUGH | macros::MD_FLAG_TASKLISTS));
static_assert(macros::MD_FLAG_NOHTML == (macros::MD_FLAG_NOHTMLBLOCKS | macros::MD_FLAG_NOHTMLSPANS));

UTest flag_values{"the dialect and flag constants have their values", tag{"macros"}, [] {
    expect(eq(macros::MD_FLAG_TABLES, 0x0100u));
    expect(eq(macros::MD_HTML_FLAG_XHTML, 0x0008u));
}};
