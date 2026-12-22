-- SPDX-License-Identifier: CC0-1.0
-- Maintained in mcpplibs/mwrap (mcpp/index) and mirrored into mcpp-index at each mwrap release;
-- report problems and send changes there. No extensions.autoupdate: the version moves with mwrap's pins.
-- compat.rpmalloc — Lock-free thread-caching 16-byte aligned memory allocator (MIT).
package = {
    spec        = "1",
    namespace   = "compat",
    name        = "rpmalloc",
    description = "Cross-platform lock-free thread-caching memory allocator (without global malloc override)",
    licenses    = { "MIT" },
    repo        = "https://github.com/mjansson/rpmalloc",
    type        = "package",

    xpm = {
        linux = {
            ["2.0.1"] = {
                url    = "https://github.com/mjansson/rpmalloc/archive/refs/tags/2.0.1.tar.gz",
                sha256 = "7e91cac119f34a4c49f74c9c6eef305601871f470f65c76dd31f0c5c49db7360",
            },
        },
        macosx  = { ref = "linux" },
        windows = { ref = "linux" },
    },

    mcpp = {
        language      = "c++23",
        import_std    = false,
        c_standard    = "c11",
        license_files = { "*/LICENSE" },
        include_dirs  = { "*/rpmalloc" },
        sources       = { "*/rpmalloc/rpmalloc.c" },
        targets       = { rpmalloc = { kind = "lib" } },
        deps          = {},
        linux = {
            ldflags = { "-lpthread" },
        },
        macosx = {
            ldflags = { "-lpthread" },
        },
    },
}
