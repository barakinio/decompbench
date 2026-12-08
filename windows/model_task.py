#!/usr/bin/env python3
"""Task folders for models run outside the API harness: coding agents and chat apps.

Every runner gets the same seeded sample of functions and the same decompiler output.

  make     write a task folder under agents/win/<project>/<config>/<task>/ (not committed)
             runner agent: input/<id>.c, output/, TASK.md and check.cmd (compile + link
                           only, prints error lines; windows/agent_check_win.py)
             runner chat:  prompt-NN.md files to paste into a chat app, one reply file per
                           prompt (reply-NN.md), and ledger.csv for model name and time
           condition named: the function's real name is given (as in refine.py)
           condition blind: a neutral name (func_017) instead, for the memorisation
                           control; the id -> function map is kept outside the task folder
  collect  turn a task folder's outputs into candidates (real names restored) and a cost
           record: work/win/<project>/<config>/cand-<label>.json and
           results/win/<project>/<config>/cost-<label>.json

Usage:
  model_task.py make <project> <config> <agent|chat> <named|blind> [--sample 100]
                [--seed 1] [--decompiler ghidra] [--batch-chars 24000]
  model_task.py collect <project> <config> <task> <label> [--usage usage.json]
<task> is <runner>-<condition>-s<sample>-<seed>; for agents, usage.json holds the
subagent runs' token and time totals ({"runs": [{"ids": [...], "total_tokens": n,
"tool_uses": n, "duration_ms": n, "model": "..."}]}).
"""
import argparse
import csv
import datetime
import json
import os
import random
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "scripts"))
import projects  # noqa: E402
import toolchain as tc  # noqa: E402

LIB_DESC = {"zlib": "the zlib compression library", "lua": "the Lua 5.5 interpreter",
            "libxml2": "the libxml2 XML library"}

RULES = """Rewrite each function as the C source the original developer most likely wrote:
the same behaviour, natural types, meaningful names, and idiomatic control flow without
gotos or redundant casts where possible. Each function will be compiled inside the
library's own source file, which already includes the library's headers, so use the
library's real types and helpers where you can infer them.
{name_rule}
Do not look up, download or reconstruct the library's original source from anywhere
(disk, internet, packages, memory of the file): work only from the decompiled code{check}."""

NAME_RULE = {
    "named": "Keep each function's name exactly as given.",
    "blind": "The original function names are not given: each function has a neutral name "
             "(func_NNN). Keep that name exactly; you may name everything else freely.",
}

AGENT_TASK = """# Task: rewrite decompiled C functions

`input/` holds {n} C functions from {lib}, produced by the Ghidra decompiler from an
optimised ({config}) x86-64 Windows DLL with no debug information.

{rules}

How to work:
- For every `input/<id>.c`, write `output/<id>.c` containing only that function. The
  first line of each input file gives the function's name.
- You may check a rewrite with the check command, run from this folder: `.\\check.cmd <id>`
  in PowerShell, `./check.cmd <id>` in Git Bash. It compiles and links `output/<id>.c`
  inside the project and prints compiler errors, or OK. Use it at most 3 times per
  function. It never runs tests; do not run any tests.
- Work only inside this folder. Do not read any other file on this machine.
- Do every function. If you cannot make one compile, still write your best attempt.
- Several agents may share this folder, each with its own list of ids: touch only your
  own ids' files, and put notes (anything you could not do, check runs used) in your
  final message, not in a file.
"""

CHECK = """@echo off
rem Compile and link output\\<id>.c inside the project. Prints OK or the compiler errors.
if "%~1"=="" (echo usage: check.cmd ^<id^> & exit /b 2)
cd /d "%~dp0"
"{python}" "{script}" "{task_map}" "%~1" "output\\%~1.c"
"""

CHAT_PROMPT = """You are an expert reverse engineer. Below are {k} C functions from {lib},
produced by the Ghidra decompiler from an optimised ({config}) x86-64 Windows DLL with no
debug information.

{rules}

Reply with every function, in the order given, each under its own heading line exactly
like this, and nothing else:

### func-id
```c
<the whole function>
```

{functions}"""


def select_sample(proj, config, n, seed, decompiler="ghidra"):
    """The seeded sample every runner uses: functions in the binary that the decompiler
    produced code for, sampled by key, returned sorted by key."""
    bdir = proj.work(config)
    with open(os.path.join(bdir, f"dec-{decompiler}.json"), encoding="utf-8") as fh:
        dec = json.load(fh)
    with open(os.path.join(bdir, "funcmap.json"), encoding="utf-8") as fh:
        recs = sorted((r for r in json.load(fh)
                       if r["in_binary"] and (dec.get(r["key"]) or {}).get("code")),
                      key=lambda r: r["key"])
    pick = random.Random(seed).sample(recs, min(n, len(recs))) if n else recs
    return sorted(pick, key=lambda r: r["key"]), dec


def task_paths(proj, config, task):
    return (os.path.join(tc.ROOT, "agents", "win", proj.name, config, task),
            os.path.join(proj.work(config), "tasks", task + ".json"))


def rename(code, old, new):
    return re.sub(r"\b" + re.escape(old) + r"\b", new, code)


def make(a):
    proj = projects.load(a.project)
    task = f"{a.runner}-{a.condition}-s{a.sample}-{a.seed}"
    tdir, map_path = task_paths(proj, a.config, task)
    if os.path.exists(tdir):
        sys.exit(f"{tdir} exists; remove it first")
    recs, dec = select_sample(proj, a.config, a.sample, a.seed, a.decompiler)
    if a.condition == "blind":
        order = list(range(len(recs)))
        random.Random(a.seed + 1000).shuffle(order)  # ids say nothing about the names
        ids = {f"func_{order[i] + 1:03d}": r for i, r in enumerate(recs)}
    else:
        ids = {r["key"].replace(".c:", "_c__").replace(":", "__"): r for r in recs}
    inputs = {}
    for ident, r in sorted(ids.items()):
        d = dec[r["key"]]
        code = d["code"].strip() + "\n"
        if a.condition == "blind":
            for old in {d.get("ghidra_name"), r["name"]} - {None}:
                code = rename(code, old, ident)
            # Ghidra's export comment "/* 0x6400  43  name */": the ordinal (from the
            # project's published .def file) would identify the function.
            code = re.sub(r"[ \t]*/\*\s*0x[0-9a-fA-F]+\s+\d+\s+\S+\s*\*/[ \t]*\n", "", code)
            head = f"/* Function name: {ident} (the original name is not given) */\n"
        else:
            head = f"/* Function name: {r['name']} */\n"
        inputs[ident] = head + code
    rules = RULES.format(name_rule=NAME_RULE[a.condition],
                         check=" and the check command's output" if a.runner == "agent"
                         else "")
    lib = LIB_DESC[proj.name]
    os.makedirs(tdir)
    if a.runner == "agent":
        os.makedirs(os.path.join(tdir, "input"))
        os.makedirs(os.path.join(tdir, "output"))
        for ident, code in inputs.items():
            with open(os.path.join(tdir, "input", ident + ".c"), "w", encoding="utf-8",
                      newline="\n") as fh:
                fh.write(code)
        with open(os.path.join(tdir, "TASK.md"), "w", encoding="utf-8", newline="\n") as fh:
            fh.write(AGENT_TASK.format(n=len(inputs), lib=lib, config=a.config, rules=rules))
        with open(os.path.join(tdir, "check.cmd"), "w", encoding="utf-8", newline="\r\n") as fh:
            fh.write(CHECK.format(python=sys.executable,
                                  script=os.path.join(HERE, "agent_check_win.py"),
                                  task_map=map_path))
        batches = [sorted(inputs)]
    else:
        batches, cur, size = [], [], 0
        for ident in sorted(inputs):
            if cur and size + len(inputs[ident]) > a.batch_chars:
                batches.append(cur)
                cur, size = [], 0
            cur.append(ident)
            size += len(inputs[ident])
        if cur:
            batches.append(cur)
        for i, b in enumerate(batches, 1):
            funcs = "\n".join(f"### {ident}\n```c\n{inputs[ident]}```\n" for ident in b)
            with open(os.path.join(tdir, f"prompt-{i:02d}.md"), "w", encoding="utf-8",
                      newline="\n") as fh:
                fh.write(CHAT_PROMPT.format(k=len(b), lib=lib, config=a.config,
                                            rules=rules, functions=funcs))
        with open(os.path.join(tdir, "ledger.csv"), "w", encoding="utf-8", newline="") as fh:
            w = csv.writer(fh)
            w.writerow(["prompt", "model", "date", "seconds", "notes"])
            for i in range(1, len(batches) + 1):
                w.writerow([f"prompt-{i:02d}.md", "", "", "", ""])
    os.makedirs(os.path.dirname(map_path), exist_ok=True)
    with open(map_path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump({"project": proj.name, "config": a.config, "task": task,
                   "runner": a.runner, "condition": a.condition, "sample": a.sample,
                   "seed": a.seed, "decompiler": a.decompiler,
                   "prompt_rules": rules, "batches": batches,
                   "ids": {i: r["key"] for i, r in sorted(ids.items())}}, fh, indent=1)
    print(f"{task}: {len(inputs)} functions in {len(batches)} "
          f"{'folder' if a.runner == 'agent' else 'prompts'} -> {tdir}")


def parse_reply(text):
    """{id: code} from a chat reply: '### id' headings, each followed by a C code block.

    Markdown copied out of a chat app may bold the heading (### **id**), escape
    underscores in it (\\_tr_align) and drop the fence's language tag: all accepted.
    Only the heading is unescaped; the code block is taken as it is.
    """
    out = {}
    for m in re.finditer(r"^###[ \t]*(.+?)[ \t]*\n+```[a-zA-Z]*[ \t]*\n(.*?)^```", text,
                         re.M | re.S):
        ident = re.sub(r"^(\*\*|__)(.*)\1$", r"\2", m.group(1).strip()).strip()
        ident = re.sub(r"\\([\\`*_{}\[\]()#+\-.!<>])", r"\1", ident)
        out[ident] = m.group(2).strip() + "\n"
    return out


def collect(a):
    proj = projects.load(a.project)
    tdir, map_path = task_paths(proj, a.config, a.task)
    with open(map_path, encoding="utf-8") as fh:
        tm = json.load(fh)
    with open(os.path.join(proj.work(a.config), "funcmap.json"), encoding="utf-8") as fh:
        recs = {r["key"]: r for r in json.load(fh)}
    codes, cost = {}, {"label": a.label, "task": a.task, "runner": tm["runner"],
                       "condition": tm["condition"], "project": proj.name,
                       "config": a.config, "sample": tm["sample"], "seed": tm["seed"],
                       "decompiler": tm["decompiler"],
                       "date": datetime.date.today().isoformat()}
    if tm["runner"] == "agent":
        for ident in tm["ids"]:
            p = os.path.join(tdir, "output", ident + ".c")
            if os.path.exists(p):
                with open(p, encoding="utf-8", errors="replace") as fh:
                    codes[ident] = fh.read()
        checks = []
        lp = os.path.join(tc.ROOT, "logs", "win", "agent-checks.jsonl")
        if os.path.exists(lp):
            with open(lp, encoding="utf-8") as fh:
                checks = [c for c in map(json.loads, fh) if c["task"] == tm["task"]]
        # Early log lines carry only the task name, which repeats across projects and
        # configs: those calls cannot be attributed, so the counts are left out.
        legacy = [c for c in checks if "project" not in c]
        checks = [c for c in checks
                  if c.get("project") == proj.name and c.get("config") == a.config]
        usage = {"runs": []}
        if a.usage:
            with open(a.usage, encoding="utf-8") as fh:
                usage = json.load(fh)
        cost["agent"] = {
            "runs": usage["runs"],
            "total_tokens": sum(r.get("total_tokens") or 0 for r in usage["runs"]),
            "tool_uses": sum(r.get("tool_uses") or 0 for r in usage["runs"]),
            "seconds": round(sum(r.get("duration_ms") or 0 for r in usage["runs"]) / 1000, 1),
            "check_calls": None if legacy else len(checks),
            "check_ok": None if legacy else sum(c["ok"] for c in checks),
            "check_calls_per_id": None if legacy else
            {i: sum(1 for c in checks if c["id"] == i) for i in tm["ids"]}}
        if legacy:
            cost["agent"]["check_note"] = ("not attributable: the check log named only the "
                                           "task, which repeats across projects and configs")
    else:
        ledger = {}
        lp = os.path.join(tdir, "ledger.csv")
        if os.path.exists(lp):
            with open(lp, encoding="utf-8", newline="") as fh:
                ledger = {r["prompt"]: r for r in csv.DictReader(fh)}
        batches = []
        for i, b in enumerate(tm["batches"], 1):
            rp = os.path.join(tdir, f"reply-{i:02d}.md")
            with open(os.path.join(tdir, f"prompt-{i:02d}.md"), encoding="utf-8") as fh:
                prompt = fh.read()
            reply = ""
            if os.path.exists(rp):
                with open(rp, encoding="utf-8", errors="replace") as fh:
                    reply = fh.read()
            got = parse_reply(reply)
            codes.update({k: v for k, v in got.items() if k in b})
            row = ledger.get(f"prompt-{i:02d}.md", {})
            sec = row.get("seconds") or ""
            batches.append({"prompt": f"prompt-{i:02d}.md", "ids": len(b),
                            "returned": sum(1 for k in b if k in got),
                            "model": row.get("model") or None,
                            "seconds": float(sec) if sec.strip() else None,
                            # chat apps report no token counts: ~4 characters per token
                            "input_tokens_est": len(prompt) // 4,
                            "output_tokens_est": len(reply) // 4})
        cost["chat"] = {"batches": batches,
                        "models": sorted({b["model"] for b in batches if b["model"]}),
                        "seconds": sum(b["seconds"] or 0 for b in batches),
                        "input_tokens_est": sum(b["input_tokens_est"] for b in batches),
                        "output_tokens_est": sum(b["output_tokens_est"] for b in batches),
                        "token_counts": "estimated as characters / 4"}
    cands = {}
    for ident, key in tm["ids"].items():
        code = codes.get(ident)
        if code is not None and tm["condition"] == "blind":
            # every neutral id: the function's own and calls to other sampled functions
            code = re.sub(r"\bfunc_\d{3}\b",
                          lambda m: recs[tm["ids"][m.group(0)]]["name"]
                          if m.group(0) in tm["ids"] else m.group(0), code)
        cands[key] = {"code": code}
    cost["functions"] = len(cands)
    cost["returned_code"] = sum(1 for c in cands.values() if c["code"])
    cand_path = os.path.join(proj.work(a.config), f"cand-{a.label}.json")
    with open(cand_path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(cands, fh, indent=1)
    rdir = proj.results(a.config)
    os.makedirs(rdir, exist_ok=True)
    with open(os.path.join(rdir, f"cost-{a.label}.json"), "w", encoding="utf-8",
              newline="\n") as fh:
        json.dump(cost, fh, indent=1)
    print(f"{a.label} {proj.name} {a.config}: {cost['returned_code']}/{len(cands)} "
          f"functions returned code -> {cand_path}")


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    m = sub.add_parser("make")
    m.add_argument("project", choices=projects.NAMES)
    m.add_argument("config", choices=tc.CONFIGS)
    m.add_argument("runner", choices=["agent", "chat"])
    m.add_argument("condition", choices=["named", "blind"])
    m.add_argument("--sample", type=int, default=100)
    m.add_argument("--seed", type=int, default=1)
    m.add_argument("--decompiler", default="ghidra", choices=["ghidra", "ghidra-nofid"])
    m.add_argument("--batch-chars", type=int, default=24000)
    c = sub.add_parser("collect")
    c.add_argument("project", choices=projects.NAMES)
    c.add_argument("config", choices=tc.CONFIGS)
    c.add_argument("task")
    c.add_argument("label")
    c.add_argument("--usage")
    a = ap.parse_args()
    make(a) if a.cmd == "make" else collect(a)


if __name__ == "__main__":
    main()
