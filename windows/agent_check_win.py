#!/usr/bin/env python3
"""The agents' check command on Windows: compile and link one rewrite, print OK or errors.

Builds exactly as a swap does (swap_eval_win.evaluate_build_only), never runs tests.
Only error lines are printed, without file names, paths or line numbers: compiler notes
and code excerpts can quote the original source around the function, which would leak
the answer. Every call is appended to logs/win/agent-checks.jsonl, so check use can be
counted per task.

Usage: agent_check_win.py <task_map.json> <id> <file>
(task_map.json is written by model_task.py, outside the task folder)
"""
import json
import os
import re
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import projects  # noqa: E402
import swap_eval_win  # noqa: E402
import toolchain as tc  # noqa: E402

ERROR = re.compile(r"\berror\b|unresolved external", re.I)


def error_lines(log):
    out = []
    for line in log.splitlines():
        if not ERROR.search(line):
            continue
        line = re.sub(r"^(compile|link[a-z0-9_ ]*):\s*", "", line.strip())
        # MSVC "x.c(12): error C2065: ...", clang "x.c:12:3: error: ...", "<work>\x.obj : ..."
        line = re.sub(r"^\S*?(\(\d+(,\d+)?\)|(:\d+)+)?\s*:\s*(?=(fatal )?error)", "", line)
        line = re.sub(r"[A-Za-z]:\\\S*|<work>\S*|<repo>\S*|<home>\S*|\S+\.(c|h|obj|lib|dll|exe)\b",
                      "", line)
        # "... referenced in function boolF": the caller is another function of the
        # original source, whose name the model was not given.
        line = re.sub(r"\s*referenced in function \S+", "", line)
        out.append(line.strip())
    return out


def main():
    task_map, ident, path = sys.argv[1:4]
    with open(task_map, encoding="utf-8") as fh:
        tm = json.load(fh)
    if ident not in tm["ids"]:
        print(f"unknown function: {ident}")
        sys.exit(2)
    if not os.path.exists(path):
        print(f"missing {path}")
        sys.exit(2)
    proj = projects.load(tm["project"])
    with open(os.path.join(proj.work(tm["config"]), "funcmap.json"), encoding="utf-8") as fh:
        recs = {r["key"]: r for r in json.load(fh)}
    rec = recs[tm["ids"][ident]]
    # blind: every neutral id in the code (the function's own, and calls to other
    # sampled functions) becomes the real name for the build, and back in errors
    names = {i: recs[k]["name"] for i, k in tm["ids"].items()}
    with open(path, encoding="utf-8", errors="replace") as fh:
        code = fh.read()
    if tm["condition"] == "blind":
        code = re.sub(r"\bfunc_\d{3}\b", lambda m: names.get(m.group(0), m.group(0)), code)
    res = swap_eval_win.evaluate_build_only(proj, tm["config"], rec, code)
    ldir = os.path.join(tc.ROOT, "logs", "win")
    os.makedirs(ldir, exist_ok=True)
    with open(os.path.join(ldir, "agent-checks.jsonl"), "a", encoding="utf-8") as log:
        log.write(json.dumps({"time": time.time(), "project": tm["project"], "config": tm["config"], "task": tm["task"], "id": ident,
                              "ok": res["links"]}) + "\n")
    if res["links"]:
        print("OK")
        return
    lines = error_lines(res["error"] or "")
    if tm["condition"] == "blind":  # never reveal the real name in an error message
        back = {v: i for i, v in names.items()}
        pat = re.compile(r"\b(" + "|".join(map(re.escape, sorted(back, key=len, reverse=True)))
                         + r")\b")
        lines = [pat.sub(lambda m: back[m.group(0)], x) for x in lines]
    print("\n".join(lines[:25]) if lines else "build failed (no error lines captured)")
    sys.exit(1)


if __name__ == "__main__":
    main()
