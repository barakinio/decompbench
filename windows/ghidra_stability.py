#!/usr/bin/env python3
"""How repeatable is Ghidra? Decompile the same stripped DLL again and compare.

Runs decompile_ghidra.py N more times per variant (with and without Function ID) and
compares each run's output with the main run (dec-ghidra*.json), ignoring timing. A
function whose code, error or Ghidra name differs in any run is "unstable".

Writes results/win/<project>/<config>/ghidra-stability.json:
  {variant: {"runs": N + 1, "functions": n, "unstable": [keys], "fields": {key: [...]}}}

Usage: ghidra_stability.py <project> <config> [--runs 3] [--timeout 60]
"""
import argparse
import json
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import projects  # noqa: E402
import toolchain as tc  # noqa: E402

IGNORED = {"seconds"}


def load(path):
    with open(path, encoding="utf-8") as fh:
        return {k: {f: v for f, v in r.items() if f not in IGNORED}
                for k, r in json.load(fh).items()}


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("project", choices=projects.NAMES)
    ap.add_argument("config", choices=tc.CONFIGS)
    ap.add_argument("--runs", type=int, default=3, help="extra runs per variant")
    ap.add_argument("--timeout", type=int, default=60)
    a = ap.parse_args()
    proj = projects.load(a.project)
    bdir = proj.work(a.config)
    out = {}
    for variant, flags in (("ghidra", []), ("ghidra-nofid", ["--no-function-id"])):
        base = load(os.path.join(bdir, f"dec-{variant}.json"))
        unstable = {}
        for i in range(2, a.runs + 2):
            subprocess.run([sys.executable, os.path.join(HERE, "decompile_ghidra.py"),
                            a.project, a.config, *flags, "--timeout", str(a.timeout),
                            f"--suffix=-run{i}"], check=True, stdout=subprocess.DEVNULL)
            run = load(os.path.join(bdir, f"dec-{variant}-run{i}.json"))
            if set(run) != set(base):
                sys.exit(f"run {i} decompiled other functions than the main run")
            for k in base:
                diff = sorted(f for f in set(base[k]) | set(run[k])
                              if base[k].get(f) != run[k].get(f))
                if diff:
                    unstable.setdefault(k, set()).update(diff)
        out[variant] = {"runs": a.runs + 1, "functions": len(base),
                        "unstable": sorted(unstable),
                        "fields": {k: sorted(v) for k, v in sorted(unstable.items())}}
        print(f"{variant} {proj.name} {a.config}: {len(unstable)} of {len(base)} functions "
              f"differ across {a.runs + 1} runs")
    rdir = proj.results(a.config)
    os.makedirs(rdir, exist_ok=True)
    with open(os.path.join(rdir, "ghidra-stability.json"), "w", encoding="utf-8",
              newline="\n") as fh:
        json.dump(out, fh, indent=1)


if __name__ == "__main__":
    main()
