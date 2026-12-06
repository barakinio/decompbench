#!/usr/bin/env python3
"""Turn an agent's output/ folder into a candidates file for swap_eval.py and structure.py.

Usage: collect_agent.py <task_dir> <out.json>
"""
import json
import os
import sys


def main():
    task, out = sys.argv[1:3]
    names = [f[:-2] for f in os.listdir(os.path.join(task, "input")) if f.endswith(".c")]
    cands = {}
    for n in sorted(names):
        p = os.path.join(task, "output", n + ".c")
        cands[n] = {"code": open(p).read() if os.path.exists(p) else None}
    json.dump(cands, open(out, "w"), indent=1)
    got = sum(1 for c in cands.values() if c["code"])
    print(f"{got}/{len(cands)} functions have an output")


if __name__ == "__main__":
    main()
