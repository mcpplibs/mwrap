// mcpplibs.mwrap — the collection's own module: the mwrap release, and the libraries that are on.
// A library is imported by its own module, mcpplibs.mwrap.<lib>, behind the feature of the same name.
//
// `import mcpplibs.mwrap;` is every library whose feature is on: the block below re-exports the
// module of each active feature (mcpp defines MCPP_FEATURE_<NAME> for it). It is written by
// tools/gen_umbrella.py from mcpp.toml. With several features on, import the modules you use
// (`import mcpplibs.mwrap.zlib;`) to keep their names apart.
//
// The version is a calendar version as mcpp's: year.month.day.build, the day of the
// release and its number that day. The numbers repeat `version` in mcpp.toml
// (tools/check_repo.py compares them).
export module mcpplibs.mwrap;

// umbrella:begin (tools/gen_umbrella.py writes this block from the features of mcpp.toml)
#ifdef MCPP_FEATURE_CJSON
export import mcpplibs.mwrap.cjson;
#endif
#ifdef MCPP_FEATURE_CJSON_UTILS
export import mcpplibs.mwrap.cjson.utils;
#endif
#ifdef MCPP_FEATURE_LZ4
export import mcpplibs.mwrap.lz4;
#endif
#ifdef MCPP_FEATURE_UTF8PROC
export import mcpplibs.mwrap.utf8proc;
#endif
#ifdef MCPP_FEATURE_SLINT
export import mcpplibs.mwrap.slint;
#endif
#ifdef MCPP_FEATURE_LLAMACPP
export import mcpplibs.mwrap.llamacpp;
#endif
#ifdef MCPP_FEATURE_OPENSSL
export import mcpplibs.mwrap.openssl;
#endif
#ifdef MCPP_FEATURE_LIBJPEG_TURBO
export import mcpplibs.mwrap.libjpeg_turbo;
#endif
#ifdef MCPP_FEATURE_OPENCV
export import mcpplibs.mwrap.opencv;
#endif
#ifdef MCPP_FEATURE_FFMPEG
export import mcpplibs.mwrap.ffmpeg;
#endif
#ifdef MCPP_FEATURE_NANOBIND
export import mcpplibs.mwrap.nanobind;
#endif
#ifdef MCPP_FEATURE_PROTOBUF
export import mcpplibs.mwrap.protobuf;
#endif
#ifdef MCPP_FEATURE_GRPC
export import mcpplibs.mwrap.grpc;
#endif
#ifdef MCPP_FEATURE_BOOST
export import mcpplibs.mwrap.boost;
#endif
#ifdef MCPP_FEATURE_JOLT
export import mcpplibs.mwrap.jolt;
#endif
#ifdef MCPP_FEATURE_SDL3
export import mcpplibs.mwrap.sdl3;
#endif
#ifdef MCPP_FEATURE_ONNXRUNTIME
export import mcpplibs.mwrap.onnxruntime;
#endif
#ifdef MCPP_FEATURE_ZLIB
export import mcpplibs.mwrap.zlib;
#endif
#ifdef MCPP_FEATURE_ZSTD
export import mcpplibs.mwrap.zstd;
#endif
#ifdef MCPP_FEATURE_XZ
export import mcpplibs.mwrap.xz;
#endif
#ifdef MCPP_FEATURE_LIBARCHIVE
export import mcpplibs.mwrap.libarchive;
#endif
#ifdef MCPP_FEATURE_MBEDTLS
export import mcpplibs.mwrap.mbedtls;
#endif
#ifdef MCPP_FEATURE_XXHASH
export import mcpplibs.mwrap.xxhash;
#endif
#ifdef MCPP_FEATURE_FREETYPE
export import mcpplibs.mwrap.freetype;
#endif
#ifdef MCPP_FEATURE_HARFBUZZ
export import mcpplibs.mwrap.harfbuzz;
#endif
#ifdef MCPP_FEATURE_FRIBIDI
export import mcpplibs.mwrap.fribidi;
#endif
#ifdef MCPP_FEATURE_SHEENBIDI
export import mcpplibs.mwrap.sheenbidi;
#endif
#ifdef MCPP_FEATURE_LIBPNG
export import mcpplibs.mwrap.libpng;
#endif
#ifdef MCPP_FEATURE_LIBWEBP
export import mcpplibs.mwrap.libwebp;
#endif
#ifdef MCPP_FEATURE_LIBWEBP_DEMUX
export import mcpplibs.mwrap.libwebp.demux;
#endif
#ifdef MCPP_FEATURE_LIBWEBP_MUX
export import mcpplibs.mwrap.libwebp.mux;
#endif
#ifdef MCPP_FEATURE_WUFFS
export import mcpplibs.mwrap.wuffs;
#endif
#ifdef MCPP_FEATURE_LIBVPX
export import mcpplibs.mwrap.libvpx;
#endif
#ifdef MCPP_FEATURE_OPUS
export import mcpplibs.mwrap.opus;
#endif
#ifdef MCPP_FEATURE_MINIAUDIO
export import mcpplibs.mwrap.miniaudio;
#endif
#ifdef MCPP_FEATURE_DR_LIBS
export import mcpplibs.mwrap.dr_libs;
#endif
#ifdef MCPP_FEATURE_LUA
export import mcpplibs.mwrap.lua;
#endif
#ifdef MCPP_FEATURE_QUICKJS_NG
export import mcpplibs.mwrap.quickjs_ng;
#endif
#ifdef MCPP_FEATURE_POCKETPY
export import mcpplibs.mwrap.pocketpy;
#endif
#ifdef MCPP_FEATURE_MIMALLOC
export import mcpplibs.mwrap.mimalloc;
#endif
#ifdef MCPP_FEATURE_CONCURRENTQUEUE
export import mcpplibs.mwrap.concurrentqueue;
#endif
#ifdef MCPP_FEATURE_CONCURRENTQUEUE_C_API
export import mcpplibs.mwrap.concurrentqueue.c_api;
#endif
#ifdef MCPP_FEATURE_BOX2D
export import mcpplibs.mwrap.box2d;
#endif
#ifdef MCPP_FEATURE_IMGUI
export import mcpplibs.mwrap.imgui;
#endif
#ifdef MCPP_FEATURE_IMGUI_APP
export import mcpplibs.mwrap.imgui.app;
#endif
#ifdef MCPP_FEATURE_ACCESSKIT
export import mcpplibs.mwrap.accesskit;
#endif
#ifdef MCPP_FEATURE_GODOT_CPP
export import mcpplibs.mwrap.godot_cpp;
#endif
#ifdef MCPP_FEATURE_LIBC
export import mcpplibs.mwrap.libc;
#endif
#ifdef MCPP_FEATURE_ABSEIL
export import mcpplibs.mwrap.abseil;
#endif
#ifdef MCPP_FEATURE_SQLITE3
export import mcpplibs.mwrap.sqlite3;
#endif
#ifdef MCPP_FEATURE_STB
export import mcpplibs.mwrap.stb;
#endif
#ifdef MCPP_FEATURE_SPDLOG
export import mcpplibs.mwrap.spdlog;
#endif
#ifdef MCPP_FEATURE_GLAZE
export import mcpplibs.mwrap.glaze;
#endif
#ifdef MCPP_FEATURE_TINYGLTF
export import mcpplibs.mwrap.tinygltf;
#endif
#ifdef MCPP_FEATURE_MD4C
export import mcpplibs.mwrap.md4c;
#endif
#ifdef MCPP_FEATURE_CGLTF
export import mcpplibs.mwrap.cgltf;
#endif
#ifdef MCPP_FEATURE_MESHOPTIMIZER
export import mcpplibs.mwrap.meshoptimizer;
#endif
#ifdef MCPP_FEATURE_MANIFOLD
export import mcpplibs.mwrap.manifold;
#endif
#ifdef MCPP_FEATURE_BASIS_UNIVERSAL
export import mcpplibs.mwrap.basis_universal;
#endif
#ifdef MCPP_FEATURE_ACL
export import mcpplibs.mwrap.acl;
#endif
#ifdef MCPP_FEATURE_RECASTNAVIGATION
export import mcpplibs.mwrap.recastnavigation;
#endif
#ifdef MCPP_FEATURE_RECASTNAVIGATION_CROWD
export import mcpplibs.mwrap.recastnavigation.crowd;
#endif
#ifdef MCPP_FEATURE_RECASTNAVIGATION_TILECACHE
export import mcpplibs.mwrap.recastnavigation.tilecache;
#endif
#ifdef MCPP_FEATURE_RECASTNAVIGATION_DEBUG_UTILS
export import mcpplibs.mwrap.recastnavigation.debug_utils;
#endif
#ifdef MCPP_FEATURE_C_ARES
export import mcpplibs.mwrap.c_ares;
#endif
#ifdef MCPP_FEATURE_CLIPPER2
export import mcpplibs.mwrap.clipper2;
#endif
#ifdef MCPP_FEATURE_CLIPPER2_USINGZ
export import mcpplibs.mwrap.clipper2.usingz;
#endif
// umbrella:end

export namespace mcpplibs::mwrap {

inline constexpr int version_year  = 2026;
inline constexpr int version_month = 12;
inline constexpr int version_day   = 20;
inline constexpr int version_build = 2;

// "year.month.day.build"
inline constexpr char version_string[] = "2026.12.20.2";

}  // namespace mcpplibs::mwrap
