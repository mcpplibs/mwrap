// mcpplibs.mwrap — the collection's own module: the mwrap release, and the libraries that are on.
// A library is imported by its own module, mcpplibs.mwrap.<lib>, behind the feature of the same name.
//
// `import mcpplibs.mwrap;` is every library whose feature is on: mcpplibs.mwrap.enabled, which the
// collection's build.mcpp writes for the features of the build, re-exports the module of each. With
// several features on, import the modules you use (`import mcpplibs.mwrap.zlib;`) to keep their
// names apart.
//
// The version is a calendar version as mcpp's: year.month.day.build, the day of the
// release and its number that day. The numbers repeat `version` in mcpp.toml
// (tools/check_repo.py compares them).
export module mcpplibs.mwrap;

export import mcpplibs.mwrap.enabled;

export namespace mcpplibs::mwrap {

inline constexpr int version_year  = 2026;
inline constexpr int version_month = 12;
inline constexpr int version_day   = 26;
inline constexpr int version_build = 1;

// "year.month.day.build"
inline constexpr char version_string[] = "2026.12.26.1";

}  // namespace mcpplibs::mwrap
