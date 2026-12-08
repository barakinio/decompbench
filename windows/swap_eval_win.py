#!/usr/bin/env python3
"""Tiers 1 and 2 on Windows: swap one function into the source, rebuild, run the tests.

The Windows counterpart of scripts/swap_eval.py, with the same candidate kinds and the
same result fields. Per function, in a fresh temp directory:

  1. the candidate replaces the original definition in a copy of its .c file, which is
     compiled with the config's exact flags (toolchain.py) plus /FI decomp_compat.h
  2. the project's DLL (+ import library) is relinked from the base objects and the new
     one; the test programs are relinked against it, or against the objects
  3. the DLL sits next to the executables, and the project's tests run with the run-time
     load check, so every test program must have loaded this directory's DLL

Candidate kinds:
  original   the developer's own code (every one must pass: checks the harness)
  trap       the original with __debugbreak() at entry (fails only if the tests reach it)
  <label>    any decompiler or model output, from a JSON file {key: {"code": ...}}
             (key: the function's name, or file:name if the name is not unique)

Usage: swap_eval_win.py <project> <config> <label> [candidates.json] [--funcmap F]
                        [--jobs N] [--only key,key]
Writes results/win/<project>/<config>/<label>.json
"""
import argparse
import json
import os
import re
import subprocess
import sys
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import projects  # noqa: E402
import toolchain as tc  # noqa: E402

COMPAT = os.path.join(tc.ROOT, "scripts", "decomp_compat.h")
TRAP = b" __debugbreak(); "


def scrub(text, w):
    """Remove local paths from tool output before it goes into a (published) result."""
    for path, tag in ((w, "<work>"), (tc.ROOT, "<repo>"),
                      (os.path.expanduser("~"), "<home>")):
        # as printed, lower-cased, with forward slashes, and doubled as in a Python repr
        for variant in {path, path.lower(), path.replace("\\", "/"),
                        path.replace("\\", "\\\\"), path.lower().replace("\\", "\\\\")}:
            text = text.replace(variant, tag)
    return text


def evaluate(proj, config, rec, code, run_tests=True):
    """Build with one function replaced; return the tier 1 and tier 2 outcome."""
    out = {"name": rec["key"], "compiles": False, "links": False, "tests_pass": False,
           "error": None}
    if code is None:
        out["error"] = "no candidate code"
        return out
    with tempfile.TemporaryDirectory(prefix="swap-") as w:
        _build_and_test(proj, config, rec, code, run_tests, w, out)
    return out


def _closers(text):
    """How many #endif lines in text close an #if that opened before it."""
    depth = low = 0
    for line in text.splitlines():
        s = line.strip()
        if re.match(r"#\s*if", s):
            depth += 1
        elif re.match(r"#\s*endif", s):
            depth -= 1
            low = min(low, depth)
    return -low


def splice(src, rec, code):
    """The source file with the function's span replaced by the candidate.

    A few definitions start inside a conditional, e.g. zlib's crc32_z and libxml2's
    DllMain, whose header is the #else branch of an #ifdef: the span then holds that
    conditional's #endif. A candidate (rightly) has no such line, so the missing #endif
    lines are put back in front of it; the original's own text needs none.
    """
    orig = src[rec["start"]:rec["end"]].decode("utf-8", errors="replace")
    missing = _closers(orig) - _closers(code)
    fix = "#endif\n" * missing if missing > 0 else ""
    return src[:rec["start"]] + (fix + code).encode() + src[rec["end"]:]


def _build_and_test(proj, config, rec, code, run_tests, w, out):
    base = proj.work(config)
    with open(proj.path(rec["file"]), "rb") as fh:
        src = fh.read()
    cfile = os.path.join(w, os.path.basename(rec["file"]))
    with open(cfile, "wb") as fh:
        fh.write(splice(src, rec, code))
    obj = os.path.join(w, proj.obj(rec["file"]))
    rc, log = tc.run(tc.compile_cmd(config, proj, cfile, obj, extra=["/FI" + COMPAT]))
    if rc != 0:
        out["error"] = "compile: " + scrub(log, w)[-2000:]
        return out
    out["compiles"] = True
    objs = [obj if s == rec["file"] else os.path.join(base, proj.obj(s))
            for s in proj.lib_sources]
    rc, log = tc.run(tc.link_dll_cmd(proj, objs, w))
    if rc != 0:
        out["error"] = "link: " + scrub(log, w)[-2000:]
        return out
    for d in proj.drivers:
        rc, log = tc.run(tc.link_exe_cmd(
            tc.driver_objs(proj, d, base, objs, os.path.join(w, proj.implib)),
            os.path.join(w, d.name + ".exe"), d.link_flags))
        if rc != 0:
            what = "link driver" if d.link == "dll" else f"link {d.name}"
            out["error"] = f"{what}: " + scrub(log, w)[-2000:]
            return out
    out["links"] = True
    if not run_tests:
        return out
    rc, log = run_tree(proj.test_cmd(w, sys.executable), 300)
    out["tests_pass"] = rc == 0
    if rc != 0:
        # A wrong DLL is a harness failure, not a candidate failure: say so plainly.
        out["error"] = ("harness: " if "FAIL harness:" in log else "tests failed: ") \
            + scrub(log, w)[-1500:]
    return out


def run_tree(cmd, timeout):
    """Run the test suite; on timeout kill its whole process tree, not just the runner.

    subprocess.run kills only the direct child: a test program the runner started would
    keep running (and keep its .exe locked, so the temp directory cannot be removed).
    """
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True,
                         encoding="utf-8", errors="replace", stdin=subprocess.DEVNULL)
    try:
        out, err = p.communicate(timeout=timeout)
        return p.returncode, out + err
    except subprocess.TimeoutExpired:
        subprocess.run(["taskkill", "/F", "/T", "/PID", str(p.pid)], capture_output=True)
        p.communicate()
        return 1, "test suite timed out"


def evaluate_build_only(proj, config, rec, code):
    """Compile and link only, without running tests (for compiler feedback)."""
    return evaluate(proj, config, rec, code, run_tests=False)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("project", choices=projects.NAMES)
    ap.add_argument("config", choices=tc.CONFIGS)
    ap.add_argument("label")
    ap.add_argument("candidates", nargs="?")
    ap.add_argument("--funcmap")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--only")
    a = ap.parse_args()
    proj = projects.load(a.project)
    fmap = a.funcmap or os.path.join(proj.work(a.config), "funcmap.json")
    with open(fmap, encoding="utf-8") as fh:
        recs = [r for r in json.load(fh) if r["in_binary"]]
    if a.only:
        keep = set(a.only.split(","))
        recs = [r for r in recs if r["key"] in keep]
    cands = {}
    if a.candidates:
        with open(a.candidates, encoding="utf-8") as fh:
            cands = json.load(fh)

    def code_for(r):
        with open(proj.path(r["file"]), "rb") as fh:
            text = fh.read()
        if a.label == "original":
            return text[r["start"]:r["end"]].decode()
        if a.label == "trap":
            b = r["body_start"] + 1
            return (text[r["start"]:b] + TRAP + text[b:r["end"]]).decode()
        return (cands.get(r["key"]) or {}).get("code")

    t0 = time.time()
    with ThreadPoolExecutor(a.jobs) as ex:
        results = list(ex.map(lambda r: evaluate(proj, a.config, r, code_for(r)), recs))
    rdir = proj.results(a.config)
    os.makedirs(rdir, exist_ok=True)
    path = os.path.join(rdir, f"{a.label}.json")
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(results, fh, indent=1)
    n = len(results)
    c = sum(r["compiles"] for r in results)
    lk = sum(r["links"] for r in results)
    t = sum(r["tests_pass"] for r in results)
    h = sum(1 for r in results if (r["error"] or "").startswith("harness:"))
    print(f"{a.label} {proj.name} {a.config}: {n} functions | compile {c} | "
          f"compile+link {lk} | tests pass {t}" + (f" | HARNESS FAILURES {h}" if h else "")
          + f"   ({time.time() - t0:.0f}s)")


if __name__ == "__main__":
    main()
