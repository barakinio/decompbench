#!/usr/bin/env python3
"""Run a project's test units against a build directory. Exit 0 only if every unit passes.

A unit is one independently runnable part of the project's own test suite (for Lua, one
testes/*.lua file). Each project lists its units (projects/<name>.py: units()). Every
unit runs in a fresh copy of the project's test data, with a time limit, crash dialogs
off, and the run-time DLL check: every test-program process must report (windows/
dllcheck.c) that it loaded exactly <build_dir>/<dll>.

Usage: run_units.py <project> <build_dir> [--units a,b] [--timeout S] [--report FILE]
       run_units.py <project> --list
"""
import argparse
import json
import os
import subprocess
import sys
import tempfile
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import projects  # noqa: E402


def no_crash_dialogs():
    import ctypes
    # SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX; inherited.
    ctypes.windll.kernel32.SetErrorMode(0x0001 | 0x0002 | 0x8000)


def run_unit(proj, unit, build_dir, timeout, shared=None):
    """Run one unit; return {name, ok, seconds, detail}."""
    expect = os.path.normcase(os.path.realpath(os.path.join(build_dir, proj.dll)))
    with tempfile.TemporaryDirectory(prefix="unit-") as t:
        cwd = proj.prepare_unit(unit, t, shared)
        report = os.path.join(t, "dll-report.txt")
        env = dict(os.environ, DECOMPBENCH_DLL_REPORT=report)
        t0 = time.time()
        try:
            p = subprocess.run(proj.unit_argv(unit, build_dir, t), cwd=cwd, env=env,
                               timeout=timeout, capture_output=True, text=True,
                               encoding="utf-8", errors="replace", stdin=subprocess.DEVNULL)
            rc, out = p.returncode, p.stdout + p.stderr
        except subprocess.TimeoutExpired:
            return {"name": unit, "ok": False, "seconds": round(time.time() - t0, 2),
                    "detail": f"timed out after {timeout}s"}
        secs = round(time.time() - t0, 2)
        seen = []
        if os.path.exists(report):
            with open(report, encoding="utf-8") as fh:
                seen = sorted({os.path.normcase(x.strip()) for x in fh if x.strip()})
        if seen != [expect]:
            return {"name": unit, "ok": False, "seconds": secs,
                    "detail": f"harness: loaded {seen or 'no DLL'}, expected {expect}"}
        if rc != 0:
            code = f"{rc:#x}" if rc < 0 or rc > 255 else str(rc)
            last = [x for x in out.strip().splitlines() if x.strip()][-3:]
            return {"name": unit, "ok": False, "seconds": secs,
                    "detail": f"exit code {code}: " + " | ".join(last)[:400]}
        return {"name": unit, "ok": True, "seconds": secs, "detail": None}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("project", choices=projects.NAMES)
    ap.add_argument("build_dir", nargs="?")
    ap.add_argument("--units", help="comma-separated subset (default: all enabled units)")
    ap.add_argument("--all", action="store_true", help="include units disabled as unstable")
    ap.add_argument("--timeout", type=int, default=120)
    ap.add_argument("--report", help="write per-unit results as JSON")
    ap.add_argument("--list", action="store_true")
    a = ap.parse_args()
    proj = projects.load(a.project)
    units = proj.units(include_disabled=a.all)
    if a.list:
        print("\n".join(units))
        return
    if a.units:
        want = a.units.split(",")
        unknown = [u for u in want if u not in proj.units(include_disabled=True)]
        if unknown:
            sys.exit(f"unknown units: {unknown}")
        units = want
    no_crash_dialogs()
    build = os.path.realpath(a.build_dir)
    with tempfile.TemporaryDirectory(prefix="run-") as rt:
        try:
            shared = proj.prepare_run(rt)
        except projects.HarnessError as e:
            print(f"FAIL harness: {e}")
            sys.exit(1)
        results = [run_unit(proj, u, build, a.timeout, shared) for u in units]
        err = proj.check_run(shared)
    if err:
        print(f"FAIL harness: {err}")
        sys.exit(1)
    if a.report:
        with open(a.report, "w", encoding="utf-8", newline="\n") as fh:
            json.dump(results, fh, indent=1)
    for r in results:
        if not r["ok"]:
            tag = "FAIL harness:" if r["detail"].startswith("harness:") else "FAIL"
            print(f"{tag} {r['name']}: {r['detail']}")
    sys.exit(0 if all(r["ok"] for r in results) else 1)


if __name__ == "__main__":
    main()
