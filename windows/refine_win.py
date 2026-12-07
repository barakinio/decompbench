#!/usr/bin/env python3
"""Model rewrite track on Windows: the API runs of scripts/refine.py, per project and config.

Same prompts, providers and conditions as the Linux pilot (scripts/refine.py: oneshot, or
feedback with up to N rounds of the project compiler's errors, never test results). The
model never sees the original source or the tests. Compiler feedback comes from
swap_eval_win.evaluate_build_only, so it is the exact build a swap uses.

Cost is part of the result. Per function: model calls, input/output tokens (plus cache
and reasoning tokens where the provider reports them), seconds waiting on the model,
seconds compiling for feedback, and wall-clock seconds; and totals per run.

Writes
  work/win/<project>/<config>/cand-<tag>.json      candidates, for swap_eval_win/structure
  results/win/<project>/<config>/cost-<tag>.json   cost per function and totals (no code)
  logs/win/<project>/<config>/refine-<tag>.jsonl   every request and reply (not committed)
where <tag> = <model>-<condition>[-<decompiler>].

Usage: refine_win.py <project> <config> <provider:model> <condition>
                     [--decompiler ghidra|ghidra-nofid] [--rounds 3]
                     [--sample N --seed S | --only k,k | --limit N] [--jobs 4]
API keys only from ANTHROPIC_API_KEY, OPENAI_API_KEY, GEMINI_API_KEY (see refine.py).
"""
import argparse
import datetime
import json
import os
import random
import re
import sys
import threading
import time
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "scripts"))
import projects  # noqa: E402
import refine  # noqa: E402  (prompts, providers, code extraction: shared with Linux)
import swap_eval_win  # noqa: E402
import toolchain as tc  # noqa: E402

TOKENS = ("input", "output", "cache_read", "cache_write", "reasoning")


def refine_one(a, proj, rec, decompiled, log, lock):
    provider, model = a.model.split(":", 1)
    messages = [{"role": "user", "content": refine.user_prompt(rec["name"], decompiled)}]
    out = {"code": None, "rounds": 0, **{f"{k}_tokens": 0 for k in TOKENS},
           "api_seconds": 0.0, "compile_seconds": 0.0, "wall_seconds": 0.0,
           "error": None, "compiles": None, "stop": None}
    t_start = time.time()
    rounds = 1 + (a.rounds if a.condition == "feedback" else 0)
    for i in range(rounds):
        t0 = time.time()
        try:
            text, u, stop = refine.call_usage(provider, model, messages)
        except Exception as e:  # the failure is part of the result
            out["error"] = f"{type(e).__name__}: {e}"[:500]
            break
        dt = time.time() - t0
        out["rounds"] = i + 1
        out["stop"] = stop
        out["api_seconds"] = round(out["api_seconds"] + dt, 2)
        for k in TOKENS:
            out[f"{k}_tokens"] += u.get(k) or 0
        code = refine.extract_code(text)
        with lock:
            log.write(json.dumps({"key": rec["key"], "round": i + 1, "model": a.model,
                                  "prompt_version": refine.PROMPT_VERSION, "stop": stop,
                                  "messages": messages, "reply": text,
                                  "seconds": round(dt, 2), "usage": u}) + "\n")
            log.flush()
        if code is None:
            out["error"] = f"no code block in reply (stop reason: {stop})"
            break
        out["code"] = code
        if a.condition != "feedback":
            break
        t1 = time.time()
        res = swap_eval_win.evaluate_build_only(proj, a.config, rec, code)
        out["compile_seconds"] = round(out["compile_seconds"] + time.time() - t1, 2)
        out["compiles"] = res["links"]
        if res["links"]:
            break
        messages += [{"role": "assistant", "content": text},
                     {"role": "user",
                      "content": refine.feedback_prompt(res["error"] or "unknown build error")}]
    out["wall_seconds"] = round(time.time() - t_start, 2)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("project", choices=projects.NAMES)
    ap.add_argument("config", choices=tc.CONFIGS)
    ap.add_argument("model", help="provider:model, e.g. anthropic:claude-opus-5-5")
    ap.add_argument("condition", choices=["oneshot", "feedback"])
    ap.add_argument("--decompiler", default="ghidra", choices=["ghidra", "ghidra-nofid"])
    ap.add_argument("--rounds", type=int, default=3)
    ap.add_argument("--sample", type=int, help="a seeded random sample of N functions")
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--only")
    ap.add_argument("--limit", type=int)
    ap.add_argument("--jobs", type=int, default=4)
    a = ap.parse_args()
    proj = projects.load(a.project)
    bdir = proj.work(a.config)
    with open(os.path.join(bdir, f"dec-{a.decompiler}.json"), encoding="utf-8") as fh:
        dec = json.load(fh)
    with open(os.path.join(bdir, "funcmap.json"), encoding="utf-8") as fh:
        recs = [r for r in json.load(fh)
                if r["in_binary"] and (dec.get(r["key"]) or {}).get("code")]
    if a.only:
        keep = set(a.only.split(","))
        recs = [r for r in recs if r["key"] in keep]
    if a.sample:
        recs = sorted(random.Random(a.seed).sample(recs, min(a.sample, len(recs))),
                      key=lambda r: r["key"])
    if a.limit:
        recs = recs[:a.limit]

    tag = re.sub(r"[^A-Za-z0-9._-]+", "_", f"{a.model}-{a.condition}")
    if a.decompiler != "ghidra":
        tag += f"-{a.decompiler}"
    ldir = os.path.join(tc.ROOT, "logs", "win", proj.name, a.config)
    os.makedirs(ldir, exist_ok=True)
    lock = threading.Lock()
    t0 = time.time()
    with open(os.path.join(ldir, f"refine-{tag}.jsonl"), "w", encoding="utf-8") as log:
        with ThreadPoolExecutor(a.jobs) as ex:
            res = list(ex.map(lambda r: refine_one(a, proj, r, dec[r["key"]]["code"], log,
                                                   lock), recs))
    wall = round(time.time() - t0, 1)

    cands = {r["key"]: {"code": x["code"]} for r, x in zip(recs, res)}
    cand_path = os.path.join(bdir, f"cand-{tag}.json")
    with open(cand_path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(cands, fh, indent=1)

    per = {r["key"]: {k: v for k, v in x.items() if k != "code"} for r, x in zip(recs, res)}
    totals = {f"{k}_tokens": sum(x[f"{k}_tokens"] for x in per.values()) for k in TOKENS}
    totals.update(
        functions=len(per), returned_code=sum(1 for x in res if x["code"]),
        model_calls=sum(x["rounds"] for x in per.values()),
        errors=sum(1 for x in per.values() if x["error"]),
        api_seconds=round(sum(x["api_seconds"] for x in per.values()), 1),
        compile_seconds=round(sum(x["compile_seconds"] for x in per.values()), 1),
        run_wall_seconds=wall)
    cost = {"model": a.model, "condition": a.condition, "rounds": a.rounds,
            "decompiler": a.decompiler, "prompt_version": refine.PROMPT_VERSION,
            "project": proj.name, "config": a.config, "jobs": a.jobs,
            "selection": ({"sample": a.sample, "seed": a.seed} if a.sample else
                          {"only": a.only, "limit": a.limit}),
            "date": datetime.date.today().isoformat(), "totals": totals, "functions": per}
    rdir = proj.results(a.config)
    os.makedirs(rdir, exist_ok=True)
    with open(os.path.join(rdir, f"cost-{tag}.json"), "w", encoding="utf-8",
              newline="\n") as fh:
        json.dump(cost, fh, indent=1)
    print(f"{tag} {proj.name} {a.config}: {totals['returned_code']}/{len(per)} returned code"
          f" | {totals['model_calls']} calls | {totals['input_tokens']} in / "
          f"{totals['output_tokens']} out tokens | model {totals['api_seconds']}s, compile "
          f"{totals['compile_seconds']}s, wall {wall}s")
    print(f"next: swap_eval_win.py {proj.name} {a.config} {tag} {cand_path}")


if __name__ == "__main__":
    main()
