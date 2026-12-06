#!/usr/bin/env python3
"""The agents' check command: compile and link one rewrite; print OK or compiler errors.

Every call is appended to logs/agent-checks.jsonl so check usage can be counted per agent.
Errors are shown with file paths stripped, so the agent never learns where the source is.
Usage: agent_check.py <opt> <funcmap.json> <name> <file>
"""
import json
import os
import re
import sys
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import swap_eval  # noqa: E402


def main():
    opt, fmap, name, path = sys.argv[1:5]
    recs = {r["name"]: r for r in json.load(open(fmap)) if r["in_binary"]}
    if name not in recs:
        print(f"unknown function: {name}")
        sys.exit(2)
    if not os.path.exists(path):
        print(f"missing {path}")
        sys.exit(2)
    res = swap_eval.evaluate_build_only(opt, recs[name], open(path).read())
    os.makedirs(os.path.join(swap_eval.ROOT, "logs"), exist_ok=True)
    with open(os.path.join(swap_eval.ROOT, "logs", "agent-checks.jsonl"), "a") as log:
        log.write(json.dumps({"time": time.time(), "cwd": os.getcwd(), "name": name,
                              "ok": res["links"]}) + "\n")
    if res["links"]:
        print("OK")
        return
    # Only the error lines. Compiler notes and code snippets can quote the ORIGINAL source
    # around the function (neighbouring definitions, declarations), which would leak the
    # answer. File names and line numbers are dropped for the same reason.
    lines = []
    for line in (res["error"] or "build failed").splitlines():
        if "error:" not in line and "undefined reference" not in line:
            continue
        line = re.sub(r"^(compile|link[a-z ]*):\s*", "", line.strip())
        line = re.sub(r"\S*\.(c|h|o|so)(:\d+)*:?\s*", "", line)
        lines.append(line)
    print("\n".join(lines[:25]) if lines else "build failed (no error lines captured)")
    sys.exit(1)


if __name__ == "__main__":
    main()
