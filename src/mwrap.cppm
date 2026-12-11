// mcpplibs.mwrap — the collection's own module: which mwrap release this is.
// A library is imported by its own module, mcpplibs.mwrap.<lib>, behind the
// feature of the same name; this module exports no library.
//
// The version is a calendar version as mcpp's: year.month.day.build, the day of the
// release and its number that day. The numbers repeat `version` in mcpp.toml
// (tools/check_repo.py compares them).
export module mcpplibs.mwrap;

export namespace mcpplibs::mwrap {

inline constexpr int version_year  = 2026;
inline constexpr int version_month = 12;
inline constexpr int version_day   = 12;
inline constexpr int version_build = 1;

// "year.month.day.build"
inline constexpr char version_string[] = "2026.12.12.1";

}  // namespace mcpplibs::mwrap
