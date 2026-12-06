#!/usr/bin/env python3
"""Tiers 1 and 2: swap each candidate function into the real source, rebuild, run the tests.

For each function, the candidate text replaces the original definition in its source file.
Only that file is recompiled; the library and test drivers are relinked; the project's own
tests then run against the result.

Candidate kinds:
  original   the developer's own code (every one must pass: checks the harness)
  trap       the original with a trap at entry (fails only if the tests reach the function)
  <label>    any decompiler or model output, from a JSON file {name: {"code": ...}}

Usage: swap_eval.py <opt> <funcmap.json> <label> [candidates.json] [--jobs N] [--only a,b]
Writes results/<label>-<opt>.json
"""
import argparse
import json
import os
import shutil
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "third_party", "zlib")
COMPAT = os.path.join(ROOT, "scripts", "decomp_compat.h")
TEST = os.path.join(ROOT, "scripts", "zlib_test.sh")
LIBSRC = ("adler32 compress crc32 deflate gzclose gzlib gzread gzwrite infback inffast "
          "inflate inftrees trees uncompr zutil").split()


def cflags(opt):
    return [f"-{opt}", "-g", "-fPIC", "-D_LARGEFILE64_SOURCE=1", "-DHAVE_HIDDEN", "-w",
            "-I" + SRC, "-I" + os.path.join(SRC, "compat")]


def run(cmd, cwd=None, timeout=120):
    p = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, timeout=timeout)
    return p.returncode, (p.stdout + p.stderr)[-2000:]


def evaluate_build_only(opt, rec, code):
    """Compile and link only, without running tests (used for compiler feedback)."""
    base = prepare_base(opt)
    return evaluate(opt, rec, code, base, run_tests=False)


def evaluate(opt, rec, code, base_dir, run_tests=True):
    """Build with one function replaced; return the tier 1 and tier 2 outcome."""
    out = {"name": rec["name"], "compiles": False, "links": False, "tests_pass": False,
           "error": None}
    if code is None:
        out["error"] = "no candidate code"
        return out
    with tempfile.TemporaryDirectory() as w:
        src = open(os.path.join(SRC, rec["file"]), "rb").read()
        new = src[:rec["start"]] + code.encode() + src[rec["end"]:]
        cfile = os.path.join(w, rec["file"])
        open(cfile, "wb").write(new)
        obj = os.path.join(w, rec["file"][:-2] + ".o")
        rc, log = run(["clang", *cflags(opt), "-include", COMPAT, "-c", cfile, "-o", obj])
        if rc != 0:
            out["error"] = "compile: " + log
            return out
        out["compiles"] = True
        objs = [obj if f + ".c" == rec["file"] else os.path.join(base_dir, f + ".o")
                for f in LIBSRC]
        rc, log = run(["clang", "-shared", "-Wl,-z,defs", "-Wl,-soname,libz.so.1",
                       "-Wl,--version-script," + os.path.join(SRC, "zlib.map"),
                       "-o", os.path.join(w, "libz.so"), *objs])
        if rc != 0:
            out["error"] = "link: " + log
            return out
        # The drivers ask for libz.so.1 at run time; without this file the loader would
        # silently fall back to the system's zlib and test the wrong code.
        os.symlink("libz.so", os.path.join(w, "libz.so.1"))
        for t in ("example", "minigzip"):
            rc, log = run(["clang", f"-{opt}", "-w", os.path.join(base_dir, t + ".o"),
                           "-o", os.path.join(w, t), "-L" + w, "-lz", "-Wl,-rpath," + w])
            if rc != 0:
                out["error"] = "link driver: " + log
                return out
        rc, log = run(["clang", f"-{opt}", "-w", os.path.join(base_dir, "infcover.o"),
                       "-o", os.path.join(w, "infcover"), *objs])
        if rc != 0:
            out["error"] = "link infcover: " + log
            return out
        out["links"] = True
        if not run_tests:
            return out
        rc, log = run(["ldd", os.path.join(w, "minigzip")])
        if os.path.join(w, "libz.so.1") not in log:
            out["error"] = "harness: driver does not load the rebuilt library: " + log
            return out
        try:
            rc, log = run(["bash", TEST, w], timeout=300)
        except subprocess.TimeoutExpired:
            rc, log = 1, "test suite timed out"
        out["tests_pass"] = rc == 0
        if rc != 0:
            out["error"] = "tests failed"
    return out


def prepare_base(opt):
    """Compile driver objects once per optimisation level."""
    base = os.path.join(ROOT, "work", f"base-{opt}")
    for t in ("example", "minigzip", "infcover"):
        o = os.path.join(base, t + ".o")
        if not os.path.exists(o):
            rc, log = run(["clang", f"-{opt}", "-g", "-w", "-I" + SRC, "-c",
                           os.path.join(SRC, "test", t + ".c"), "-o", o])
            assert rc == 0, log
    return base


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("opt")
    ap.add_argument("funcmap")
    ap.add_argument("label")
    ap.add_argument("candidates", nargs="?")
    ap.add_argument("--jobs", type=int, default=2)
    ap.add_argument("--only")
    a = ap.parse_args()
    base = prepare_base(a.opt)
    recs = [r for r in json.load(open(a.funcmap)) if r["in_binary"]]
    if a.only:
        keep = set(a.only.split(","))
        recs = [r for r in recs if r["name"] in keep]
    cands = json.load(open(a.candidates)) if a.candidates else {}

    def code_for(r):
        text = open(os.path.join(SRC, r["file"]), "rb").read()
        if a.label == "original":
            return text[r["start"]:r["end"]].decode()
        if a.label == "trap":
            b = r["body_start"] + 1
            return (text[r["start"]:b] + b" __builtin_trap(); " + text[b:r["end"]]).decode()
        c = cands.get(r["name"]) or {}
        return c.get("code")

    with ThreadPoolExecutor(a.jobs) as ex:
        results = list(ex.map(lambda r: evaluate(a.opt, r, code_for(r), base), recs))
    os.makedirs(os.path.join(ROOT, "results"), exist_ok=True)
    path = os.path.join(ROOT, "results", f"{a.label}-{a.opt}.json")
    json.dump(results, open(path, "w"), indent=1)
    n = len(results)
    c = sum(r["compiles"] for r in results)
    l = sum(r["links"] for r in results)
    t = sum(r["tests_pass"] for r in results)
    print(f"{a.label} {a.opt}: {n} functions | compile {c} | compile+link {l} | tests pass {t}")


if __name__ == "__main__":
    main()
