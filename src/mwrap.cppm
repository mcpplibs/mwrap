// mcpplibs.mwrap — the collection's own module: which mwrap release this is.
// A library is imported by its own module, mcpplibs.mwrap.<lib>, behind the
// feature of the same name; this module exports no library.
//
// The numbers repeat `version` in mcpp.toml (tools/check_repo.py compares them).
export module mcpplibs.mwrap;

export namespace mcpplibs::mwrap {

inline constexpr int version_major = 0;
inline constexpr int version_minor = 1;
inline constexpr int version_patch = 0;

// "major.minor.patch"
inline constexpr char version_string[] = "0.1.0";

}  // namespace mcpplibs::mwrap
