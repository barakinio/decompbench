#!/usr/bin/env python3
"""Run zlib's own tests against a build directory. Exit 0 only if every test passes.

Cross-platform rewrite of zlib_test.sh: the same tests, the same seeded data, the same
10 s limit per command. On Linux, zlib_test.sh stays the runner the pilot uses.

  example, infcover, then minigzip -1/-6/-9 round trips on three seeded files.

Windows: crash dialogs are switched off for the child processes, so a crashing candidate
fails instead of hanging. With --expect-dll, every example/minigzip run must report (via
windows/dllcheck.c, linked into those drivers) that it loaded exactly that DLL file.

Usage: zlib_test.py <build_dir> [--expect-dll PATH] [--hashes] [--verbose]
"""
import argparse
import filecmp
import hashlib
import os
import random
import shutil
import subprocess
import sys
import tempfile

WIN = os.name == "nt"
EXE = ".exe" if WIN else ""
LIMIT = 10


def make_data(d):
    """Write the three inputs exactly as zlib_test.sh does (LF only, same RNG stream)."""
    random.seed(1)
    files = {
        "rnd.bin": bytes(random.getrandbits(8) for _ in range(200000)),
        "text.txt": ("\n".join(str(i) for i in range(1, 50001)) + "\n").encode(),
    }
    words = ["deflate", "inflate", "window", "huffman", "literal", "distance", "match", "block"]
    files["words.txt"] = " ".join(random.choice(words) for _ in range(60000)).encode()
    for name, data in files.items():
        with open(os.path.join(d, name), "wb") as fh:
            fh.write(data)
    return {n: hashlib.sha256(b).hexdigest() for n, b in files.items()}


def no_crash_dialogs():
    if WIN:
        import ctypes
        # SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX; inherited.
        ctypes.windll.kernel32.SetErrorMode(0x0001 | 0x0002 | 0x8000)


class Runner:
    def __init__(self, build, cwd, expect_dll, verbose):
        self.build, self.cwd, self.verbose = build, cwd, verbose
        self.expect = os.path.normcase(os.path.realpath(expect_dll)) if expect_dll else None
        self.report = os.path.join(cwd, "dll-report.txt")
        self.failures = []

    def run(self, prog, *args):
        """Run one driver; return True on exit 0 (and the right DLL, if checked)."""
        exe = os.path.join(self.build, prog + EXE)
        env = dict(os.environ)
        check = self.expect and prog in ("example", "minigzip")
        if check:
            env["DECOMPBENCH_DLL_REPORT"] = self.report
            if os.path.exists(self.report):
                os.remove(self.report)
        what = " ".join([prog, *args])
        try:
            p = subprocess.run([exe, *args], cwd=self.cwd, env=env, timeout=LIMIT,
                               stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        except subprocess.TimeoutExpired:
            self.failures.append(f"{what}: timed out after {LIMIT}s")
            return False
        except OSError as e:
            self.failures.append(f"{what}: could not start: {e}")
            return False
        if check:
            seen = []
            if os.path.exists(self.report):
                with open(self.report, encoding="utf-8") as fh:
                    seen = [os.path.normcase(x.strip()) for x in fh if x.strip()]
            if not seen or any(s != self.expect for s in seen):
                self.failures.append(f"harness: {what} loaded {seen or 'no zlib1.dll'}, "
                                     f"expected {self.expect}")
                return False
        if p.returncode != 0:
            self.failures.append(f"{what}: exit code {p.returncode:#x}" if p.returncode < 0
                                 or p.returncode > 255 else f"{what}: exit code {p.returncode}")
            return False
        if self.verbose:
            print(f"ok   {what}")
        return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("build_dir")
    ap.add_argument("--expect-dll")
    ap.add_argument("--hashes", action="store_true", help="print SHA-256 of the test data")
    ap.add_argument("--verbose", action="store_true")
    a = ap.parse_args()
    no_crash_dialogs()
    build = os.path.realpath(a.build_dir)
    with tempfile.TemporaryDirectory() as t:
        r = Runner(build, t, a.expect_dll, a.verbose)
        r.run("example")
        r.run("infcover")
        hashes = make_data(t)
        if a.hashes:
            for n, h in hashes.items():
                print(f"{h}  {n}")
        for f in ("rnd.bin", "text.txt", "words.txt"):
            for lvl in ("-1", "-6", "-9"):
                shutil.copyfile(os.path.join(t, f), os.path.join(t, "in.dat"))
                ok = (r.run("minigzip", lvl, "in.dat")
                      and r.run("minigzip", "-d", "in.dat.gz"))
                if ok and not filecmp.cmp(os.path.join(t, "in.dat"), os.path.join(t, f),
                                          shallow=False):
                    r.failures.append(f"minigzip {lvl} round trip of {f}: output differs")
                for x in ("in.dat", "in.dat.gz"):
                    if os.path.exists(os.path.join(t, x)):
                        os.remove(os.path.join(t, x))
    for f in r.failures:
        print("FAIL " + f)
    sys.exit(1 if r.failures else 0)


if __name__ == "__main__":
    main()
