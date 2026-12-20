#!/usr/bin/env python3
"""Render each template of the collection as `mcpp new` does, build it against this checkout, run it.

    test_template.py [<template> ...]      default: every directory under templates/

The rendering substitutes {{project.name}} and {{self.version}}; the manifest writes its dependency key out,
`mcpplibs.mwrap` (mcpp renders {{self.name}} bare, `mwrap`, for a package of the default namespace, while `mcpp add`
writes the prefix). The rendered manifest must name the collection by its unquoted key, at this
version; its features are kept and the version is replaced by `path = <this checkout>`. The
project is rendered under target/templates/ (the mcpp is the one CI installs with setup-mcpp, or yours), built with --strict (not on Windows, see below) and run; tools/template_tests.toml
names the templates that open a window (run under xvfb-run on Linux, built only elsewhere) or take
arguments. $MCPP, or `mcpp` on PATH.
"""

from __future__ import annotations

import json
import os
import shutil
import subprocess
import sys
import tomllib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from mwrap_repo import ROOT, load_toml  # noqa: E402


def render(source: Path, target: Path, values: dict[str, str]) -> None:
    for path in sorted(source.rglob("*")):
        if path.is_dir() or path.name == "template.toml":
            continue
        relative = path.relative_to(source)
        out = target / (relative.with_suffix("") if relative.suffix == ".in" else relative)
        out.parent.mkdir(parents=True, exist_ok=True)
        text = path.read_text(encoding="utf-8")
        for key, value in values.items():
            text = text.replace("{{" + key + "}}", value)
        out.write_text(text, encoding="utf-8")


def main() -> int:
    package = load_toml(ROOT / "mcpp.toml")["package"]
    identity, version = f"{package['namespace']}.{package['name']}", package["version"]
    names = sys.argv[1:] or sorted(p.name for p in (ROOT / "templates").iterdir() if p.is_dir())
    mcpp = os.environ.get("MCPP", "mcpp")
    special = load_toml(ROOT / "tools" / "template_tests.toml")
    for name in names:
        project = ROOT / "target" / "templates" / name / "quickstart"
        shutil.rmtree(project, ignore_errors=True)
        render(ROOT / "templates" / name, project,
               {"project.name": "quickstart", "self.name": identity, "self.version": version})
        manifest = project / "mcpp.toml"
        lines = manifest.read_text(encoding="utf-8").splitlines()
        matches = [i for i, line in enumerate(lines) if line.startswith(identity + " =")]
        if len(matches) != 1:
            print(f"{name}: the manifest must name {identity} once, unquoted", file=sys.stderr)
            return 1
        dependency = tomllib.loads("x = " + lines[matches[0]].split("=", 1)[1])["x"]
        if not isinstance(dependency, dict) or dependency.get("version") != version or not dependency.get("features"):
            print(f"{name}: the manifest must ask for {identity} {version} with its features", file=sys.stderr)
            return 1
        lines[matches[0]] = (f"{identity} = {{ path = {json.dumps(ROOT.as_posix())}, "
                             f"features = {json.dumps(dependency['features'])} }}")
        # The collection's compat packages come from this checkout, as in the library's own tests; the template itself
        # (templates/<lib>) does not carry this, a user's project resolves them from the published index.
        lines += ["", "[indices]", f"compat = {{ path = {json.dumps((ROOT / 'mcpp' / 'index').as_posix())} }}"]
        how = special.get(name, {})
        if how.get("graphics"):  # the GL run-time libraries: mcpp-community/mcpp#1081
            lines += ["", "[xlings.workspace]", '"xim:graphics" = { linux = "" }']
        manifest.write_text("\n".join(lines) + "\n", encoding="utf-8")
        run = [mcpp, "run", *(["--", *how["run-args"]] if how.get("run-args") else [])]
        if how.get("display"):
            if sys.platform.startswith("linux") and shutil.which("xvfb-run"):
                run = ["xvfb-run", "-a", *run]
            else:
                run = None  # a window and no virtual display here: built, not run
        # --strict stops a build that reports a degradation. mcpp 2026.12.20.2 on Windows reports one for every project that lies
        # below a path dependency (this checkout): "whether D:/a/x lies within D:/a/x/<project>/.mcpp/.xlings/data/xpkgs could
        # not be read: asking about /a/x/<project>/...: not found" (the path is asked about without its drive letter). The
        # answer is decided by the spelling of the paths and nothing changes; the build is not strict there until mcpp is fixed.
        build = [mcpp, "build"] if sys.platform == "win32" else [mcpp, "build", "--strict"]
        for command in (build, run):
            if command is None:
                print(f"+ ({name}) not run: it opens a window, and this machine has no virtual display", flush=True)
                continue
            print(f"+ ({name}) {' '.join(command)}", flush=True)
            if subprocess.run(command, cwd=project).returncode != 0:
                return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
