#!/usr/bin/env python3
"""Build zlib1.dll (with its PDB) and the test drivers for one Windows config.

  zlib1.dll / zdll.lib / zlib1.pdb   the 15 library sources, exports from win32/zlib.def
  example.exe, minigzip.exe          load zlib1.dll; also linked with windows/dllcheck.c
  infcover.exe                       links the library objects directly (calls the internal
                                     inflate_table), as on Linux

All objects stay in the output directory for swap_eval_win.py. Every command line, the
compiler and linker versions, the zlib commit and output hashes go to build.json.

Usage: zlib_build.py <config> [--out DIR]     config: msvc-Od|msvc-O1|msvc-O2|clangcl-Od|clangcl-O2
"""
import argparse
import hashlib
import json
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import toolchain as tc  # noqa: E402

DLLCHECK = os.path.join(tc.ROOT, "windows", "dllcheck.c")


def sha256(path):
    with open(path, "rb") as fh:
        return hashlib.sha256(fh.read()).hexdigest()


def versions(config):
    v = {"cl": tc.cl_version()[0]}
    rc, out = tc.run([tc.which("link.exe")])
    v["link"] = out.splitlines()[0].strip()
    v["windows_sdk"] = tc.msvc_env().get("WindowsSDKVersion", "").strip("\\")
    if config.startswith("clangcl"):
        rc, out = tc.run([tc.compiler(config), "--version"])
        v["clang-cl"] = out.splitlines()[0].strip()
    return v


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("config", choices=tc.CONFIGS)
    ap.add_argument("--out")
    a = ap.parse_args()
    out = os.path.abspath(a.out or os.path.join(tc.WORK, a.config))
    os.makedirs(out, exist_ok=True)
    log = []

    def step(cmd):
        rc, text = tc.run(cmd)
        log.append({"cmd": cmd, "rc": rc})
        if rc != 0:
            print(" ".join(cmd) + "\n" + text)
            sys.exit(f"build failed: {a.config}")

    jobs = [(os.path.join(tc.SRC, f + ".c"), os.path.join(out, f + ".obj")) for f in tc.LIBSRC]
    jobs += [(os.path.join(tc.SRC, "test", t + ".c"), os.path.join(out, t + ".obj"))
             for t in ("example", "minigzip", "infcover")]
    jobs.append((DLLCHECK, os.path.join(out, "dllcheck.obj")))
    cmds = [tc.compile_cmd(a.config, c, o) for c, o in jobs]
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        results = list(ex.map(tc.run, cmds))
    for cmd, (rc, text) in zip(cmds, results):
        log.append({"cmd": cmd, "rc": rc})
        if rc != 0:
            print(" ".join(cmd) + "\n" + text)
            sys.exit(f"build failed: {a.config}")

    lib_objs = [os.path.join(out, f + ".obj") for f in tc.LIBSRC]
    step(tc.link_dll_cmd(lib_objs, out))
    for t in ("example", "minigzip"):
        step(tc.link_exe_cmd([os.path.join(out, t + ".obj"), os.path.join(out, "dllcheck.obj"),
                              os.path.join(out, tc.IMPLIB)], os.path.join(out, t + ".exe")))
    step(tc.link_exe_cmd([os.path.join(out, "infcover.obj"), *lib_objs],
                         os.path.join(out, "infcover.exe")))

    commit = subprocess.run(["git", "-C", tc.SRC, "rev-parse", "HEAD"], capture_output=True,
                            text=True).stdout.strip()
    info = {"config": a.config, "zlib_commit": commit, "versions": versions(a.config),
            "cflags": tc.cflags(a.config), "link_flags": tc.LINK_COMMON,
            "commands": log,
            "sha256": {f: sha256(os.path.join(out, f)) for f in
                       (tc.DLL, tc.PDB, "example.exe", "minigzip.exe", "infcover.exe")}}
    with open(os.path.join(out, "build.json"), "w", encoding="utf-8") as fh:
        json.dump(info, fh, indent=1)
    print(f"{a.config}: built {tc.DLL} and 3 drivers in {out}")
    print(f"  {info['versions']['cl']}" + (f" | {info['versions']['clang-cl']}"
                                         if "clang-cl" in info["versions"] else ""))
    print(f"  {tc.DLL} sha256 {info['sha256'][tc.DLL]}")


if __name__ == "__main__":
    main()
