import std;
import mcpplibs.mwrap.oniguruma;
import mcpplibs.mtest;

using namespace mcpplibs::mtest;
using namespace mcpplibs::mwrap::oniguruma::macros;

static_assert(ONIGURUMA_VERSION_MAJOR == 6);
static_assert(ONIGURUMA_VERSION_MINOR == 9);
static_assert(ONIGURUMA_VERSION_TEENY == 10);
static_assert(ONIG_IS_PATTERN_ERROR(ONIGERR_EMPTY_CHAR_CLASS));
static_assert(!ONIG_IS_PATTERN_ERROR(ONIG_NORMAL));

UTest oniguruma_macros{"ONIG* constants, default references and inline helper functions", tag{"macros"}, [] {
    OnigOptionType opt = ONIG_OPTION_NONE;
    ONIG_OPTION_ON(opt, ONIG_OPTION_IGNORECASE);
    expect(ONIG_IS_OPTION_ON(opt, ONIG_OPTION_IGNORECASE) != 0);
    ONIG_OPTION_OFF(opt, ONIG_OPTION_IGNORECASE);
    expect(ONIG_IS_OPTION_ON(opt, ONIG_OPTION_IGNORECASE) == 0);

    expect(!ONIGENC_IS_UNDEF(ONIG_ENCODING_UTF8));
    expect(ONIGENC_IS_UNDEF(ONIG_ENCODING_UNDEF));
    expect(ONIGENC_IS_SINGLEBYTE(ONIG_ENCODING_ASCII));
    expect(!ONIGENC_IS_SINGLEBYTE(ONIG_ENCODING_UTF8));
    expect(eq(std::string_view{ONIGENC_NAME(ONIG_ENCODING_UTF8)}, std::string_view{"UTF-8"}));
    expect(ONIGENC_IS_CODE_ASCII('A'));
    expect(!ONIGENC_IS_CODE_ASCII(0x4E2D));
    expect(ONIGENC_IS_CODE_DIGIT(ONIG_ENCODING_UTF8, '7') != 0);
    expect(ONIGENC_IS_CODE_ALPHA(ONIG_ENCODING_UTF8, 'z') != 0);
    expect(ne(ONIG_SYNTAX_DEFAULT, static_cast<OnigSyntaxType*>(nullptr)));
    expect(eq(ONIGENC_CASE_FOLD_DEFAULT, OnigDefaultCaseFoldFlag));
}};
