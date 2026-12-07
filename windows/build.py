#!/usr/bin/env python3
"""Build a project's DLL (with its PDB) and its test programs for one Windows config.

  <dll>, <import lib>, <pdb>   the project's library sources
  test programs                linked against the DLL (plus windows/dllcheck.c, which
                               reports the DLL actually loaded) or, for programs that call
                               internal functions, against the library objects directly

All objects stay in work/win/<project>/<config>/ for swap_eval_win.py. Every command
line, the compiler and linker versions, the source commit and output hashes go to
build.json.

Usage: build.py <project> <config> [--out DIR]
"""
import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import projects  # noqa: E402
import toolchain as tc  # noqa: E402


def sha256(path):
    with open(path, "rb") as fh:
        return hashlib.sha256(fh.read()).hexdigest()


def versions(config):
    v = {"cl": tc.cl_version()[0]}
    _, out = tc.run([tc.which("link.exe")])
    v["link"] = out.splitlines()[0].strip()
    v["windows_sdk"] = tc.msvc_env().get("WindowsSDKVersion", "").strip("\\")
    if config.startswith("clangcl"):
        _, out = tc.run([tc.compiler(config), "--version"])
        v["clang-cl"] = out.splitlines()[0].strip()
    return v


def build(proj, config, out):
    """Build everything into out; return the build record. Exits on any failure."""
    commit = subprocess.run(["git", "-C", proj.src, "rev-parse", "HEAD"],
                            capture_output=True, text=True).stdout.strip()
    if commit != proj.commit:
        sys.exit(f"{proj.src} is at {commit or 'nothing'}, expected {proj.commit} "
                 f"(run fetch.py {proj.name})")
    os.makedirs(out, exist_ok=True)
    # Start from no build outputs: cl.exe adds to an existing compiler PDB, so a rebuild
    # into a used directory gives other PDBs and build IDs (code is the same either way).
    for f in os.listdir(out):
        if os.path.splitext(f)[1].lower() in (".obj", ".pdb", ".dll", ".lib", ".exp", ".exe"):
            os.remove(os.path.join(out, f))
    if os.path.isdir(os.path.join(out, "stripped")):
        shutil.rmtree(os.path.join(out, "stripped"))
    log = []

    def check(cmd, rc, text):
        log.append({"cmd": cmd, "rc": rc})
        if rc != 0:
            print(" ".join(cmd) + "\n" + text)
            sys.exit(f"build failed: {proj.name} {config}")

    lib_objs = [os.path.join(out, proj.obj(s)) for s in proj.lib_sources]
    cmds = [tc.compile_cmd(config, proj, proj.path(s), o)
            for s, o in zip(proj.lib_sources, lib_objs)]
    for d in proj.drivers:
        cmds += [tc.compile_cmd(config, proj, proj.path(s), os.path.join(out, proj.obj(s)),
                                extra=d.defines, lib=False) for s in d.sources]
    if any(d.link == "dll" for d in proj.drivers):
        cmds.append(tc.dllcheck_cmd(config, proj, os.path.join(out, "dllcheck.obj")))
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        results = list(ex.map(tc.run, cmds))
    for cmd, (rc, text) in zip(cmds, results):
        check(cmd, rc, text)

    cmd = tc.link_dll_cmd(proj, lib_objs, out)
    check(cmd, *tc.run(cmd))
    for d in proj.drivers:
        cmd = tc.link_exe_cmd(tc.driver_objs(proj, d, out, lib_objs,
                                             os.path.join(out, proj.implib)),
                              os.path.join(out, d.name + ".exe"), d.link_flags)
        check(cmd, *tc.run(cmd))

    outputs = [proj.dll, proj.pdb] + [d.name + ".exe" for d in proj.drivers]
    return {"project": proj.name, "config": config, "commit": commit,
            "versions": versions(config), "cflags": tc.cflags(config, proj),
            "link_flags": tc.LINK_COMMON, "commands": log,
            "sha256": {f: sha256(os.path.join(out, f)) for f in outputs}}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("project", choices=projects.NAMES)
    ap.add_argument("config", choices=tc.CONFIGS)
    ap.add_argument("--out")
    a = ap.parse_args()
    proj = projects.load(a.project)
    out = os.path.abspath(a.out or proj.work(a.config))
    info = build(proj, a.config, out)
    with open(os.path.join(out, "build.json"), "w", encoding="utf-8") as fh:
        json.dump(info, fh, indent=1)
    print(f"{proj.name} {a.config}: built {proj.dll} and {len(proj.drivers)} test programs "
          f"in {out}")
    print(f"  {info['versions']['cl']}" + (f" | {info['versions']['clang-cl']}"
                                         if "clang-cl" in info["versions"] else ""))
    print(f"  {proj.dll} sha256 {info['sha256'][proj.dll]}")


if __name__ == "__main__":
    main()
