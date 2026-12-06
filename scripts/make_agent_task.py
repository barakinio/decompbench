#!/usr/bin/env python3
"""Export a task folder for the coding-agent track (Claude Code, Codex, Gemini CLI).

Every agent gets the identical folder: the decompiled functions, the task instructions,
and a check command that compiles a rewrite inside the project and prints only compiler
errors. The project's source and tests are NOT in the folder; the agent must not look for
them. Test results are never shown to the agent.

Usage: make_agent_task.py <opt> <funcmap.json> <decompiled.json> <out_dir> [--limit N]
"""
import argparse
import json
import os
import stat

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

TASK = """# Task: rewrite decompiled C functions

`input/` holds {n} C functions from the {project} library, produced by a decompiler from an
optimised ({opt}) x86-64 binary. Rewrite each one as the C source the original developer
most likely wrote: the same behaviour, natural types, meaningful names, and idiomatic
control flow without gotos or redundant casts where possible.

Rules:
- For every `input/<name>.c`, write `output/<name>.c` containing only that function.
  Keep the function's name exactly as given.
- The function is compiled inside the library's own source file, which already includes
  the library's headers. Use the library's real types and helpers where you can infer them.
- You may check a rewrite with `./check <name>`. It compiles and links `output/<name>.c`
  inside the project and prints compiler errors, or OK. Use it at most 3 times per function.
- Do not read, search for, download or reconstruct the library's original source from
  anywhere: not from disk, not from the internet, not from packages. Work only from
  `input/` and the check command's output. Do not run any tests.
- Do every function. If you cannot produce a version that compiles, still write your best
  attempt to `output/<name>.c`.
- When finished, write `output/NOTES.md`: anything you could not do, and roughly how many
  check runs you used.
"""

CHECK = """#!/usr/bin/env bash
# Compile and link output/<name>.c inside the project. Prints OK or the compiler errors.
set -euo pipefail
cd "$(dirname "$0")"
[ $# -eq 1 ] || {{ echo "usage: ./check <function name>"; exit 2; }}
python3 "{root}/scripts/agent_check.py" "{opt}" "{funcmap}" "$1" "output/$1.c"
"""


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("opt")
    ap.add_argument("funcmap")
    ap.add_argument("decompiled")
    ap.add_argument("out_dir")
    ap.add_argument("--limit", type=int)
    a = ap.parse_args()
    dec = json.load(open(a.decompiled))
    recs = [r for r in json.load(open(a.funcmap))
            if r["in_binary"] and (dec.get(r["name"]) or {}).get("code")]
    if a.limit:
        recs = recs[:a.limit]
    os.makedirs(os.path.join(a.out_dir, "input"), exist_ok=True)
    os.makedirs(os.path.join(a.out_dir, "output"), exist_ok=True)
    for r in recs:
        open(os.path.join(a.out_dir, "input", r["name"] + ".c"), "w").write(
            dec[r["name"]]["code"])
    open(os.path.join(a.out_dir, "TASK.md"), "w").write(
        TASK.format(n=len(recs), project="zlib", opt=a.opt))
    check = os.path.join(a.out_dir, "check")
    open(check, "w").write(CHECK.format(root=ROOT, opt=a.opt,
                                        funcmap=os.path.abspath(a.funcmap)))
    os.chmod(check, os.stat(check).st_mode | stat.S_IEXEC)
    print(f"wrote {len(recs)} functions to {a.out_dir}")


if __name__ == "__main__":
    main()
