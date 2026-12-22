// mcpplibs.mwrap.re2 — RE2 linear-time regular expression C++ library as a C++ module. Every
// exported name is the upstream global, unchanged.
module;
#include <re2/re2.h>
#include <re2/set.h>
#include <re2/filtered_re2.h>
#include <re2/stringpiece.h>

export module mcpplibs.mwrap.re2;

export namespace re2 {
// types
using ::re2::FilteredRE2;
using ::re2::LazyRE2;
using ::re2::PrefilterTree;
using ::re2::Prog;
using ::re2::RE2;
using ::re2::Regexp;
using ::re2::StringPiece;
// functions
using ::re2::operator!=;
using ::re2::operator<;
using ::re2::operator<<;
using ::re2::operator<=;
using ::re2::operator==;
using ::re2::operator>;
using ::re2::operator>=;
}

export namespace re2::hooks {
// types
using ::re2::hooks::DFASearchFailure;
using ::re2::hooks::DFASearchFailureCallback;
using ::re2::hooks::DFAStateCacheReset;
using ::re2::hooks::DFAStateCacheResetCallback;
// functions
using ::re2::hooks::GetDFASearchFailureHook;
using ::re2::hooks::GetDFAStateCacheResetHook;
using ::re2::hooks::SetDFASearchFailureHook;
using ::re2::hooks::SetDFAStateCacheResetHook;
#ifdef RE2_HAVE_THREAD_LOCAL
// variables
using ::re2::hooks::context;
#endif
}

export namespace re2::re2_internal {
// types
using ::re2::re2_internal::Parse3ary;
using ::re2::re2_internal::Parse4ary;
// functions
using ::re2::re2_internal::Parse;
}
