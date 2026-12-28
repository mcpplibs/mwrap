-- SPDX-License-Identifier: CC0-1.0
-- Maintained in mcpplibs/mwrap (mcpp/index) and mirrored into mcpp-index at each mwrap release;
-- report problems and send changes there. No extensions.autoupdate: the version moves with mwrap's pins.
-- compat.sdl3-wayland — the protocols SDL's Wayland driver speaks, as C: what compat.sdl3's feature `wayland` compiles.
--
-- SDL brings them as XML and its own build runs wayland-scanner over each. The output is kept in mcpplibs/sdl3-m
-- (generated/wayland, written and checked by tools/gen_wayland.py), and this names a release of that repository.
--
-- The core protocol's tables are among them, so that nothing has to be linked to libwayland-client, which SDL opens where it
-- runs. They are SDL's own: a program that links `freedesktop.wayland-protocols-*` as well has the same names twice.
-- 3.4.18 and 3.4.20 bring the same XML; 3.4.2 an older wayland.xml, to which this one only adds.
package = {
    spec        = "1",
    namespace   = "compat",
    name        = "sdl3-wayland",
    description = "The Wayland protocols of SDL3's driver, as C",
    licenses    = {"MIT"},
    repo        = "https://github.com/mcpplibs/sdl3-m",
    type        = "package",

    xpm = {
        linux = {
            ["3.4.18"] = {
                url    = "https://github.com/mcpplibs/sdl3-m/archive/eb1568c7c3dfd4f4360e49255ad262305473ea18.tar.gz",
                sha256 = "03f532cfe983f724311d65ff50121655bd2b7578a4d5911d19503a0e85364ab9",
            },
        },
    },

    mcpp = {
        language     = "c++23",
        import_std   = false,
        c_standard   = "c11",
        include_dirs = { "*/generated/wayland" },
        sources      = { "*/generated/wayland/*.c" },
        targets      = { ["sdl3-wayland"] = { kind = "lib" } },
        deps         = { ["compat.wayland-headers"] = "1.24.0" },
    },
}
