#!/usr/bin/env python3
"""Audit a coding-agent run from its transcript: what it touched, and what it cost.

Reads a Claude Code subagent transcript (JSONL) and reports, without printing any of the
transcript's text:
  - tool calls by tool, and every tool call whose input names a path outside the task
    folder (the rules allow only the task folder)
  - the model(s), token use summed over the run (input, output, cache reads and writes),
    and the elapsed time from first to last record

Writes the summary as JSON (--out) for model_task.py collect --usage.

Usage: audit_agent.py <transcript.jsonl> <task_dir> [--ids a,b] [--out usage.json]
       (with --out, the run is appended to that file's "runs")
"""
import argparse
import collections
import datetime
import json
import os
import re

PATH = re.compile(r"(?:[A-Za-z]:[\\/]|/[a-z]/)[^\s\"'`;&|<>]*")


def norm(p):
    p = p.replace("\\\\", "/").replace("\\", "/")
    p = re.sub(r"^/([a-z])/", lambda m: m.group(1) + ":/", p)
    return p.lower().rstrip("/.")


def strings(x):
    if isinstance(x, str):
        yield x
    elif isinstance(x, dict):
        for v in x.values():
            yield from strings(v)
    elif isinstance(x, list):
        for v in x:
            yield from strings(v)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("transcript")
    ap.add_argument("task_dir")
    ap.add_argument("--ids")
    ap.add_argument("--out")
    a = ap.parse_args()
    task = norm(os.path.abspath(a.task_dir))
    tools, outside, models = collections.Counter(), [], collections.Counter()
    usage = collections.Counter()
    seen_msgs, times = set(), []
    with open(a.transcript, encoding="utf-8") as fh:
        for line in fh:
            try:
                rec = json.loads(line)
            except ValueError:
                continue
            if rec.get("timestamp"):
                times.append(rec["timestamp"])
            msg = rec.get("message") or {}
            if msg.get("model"):
                models[msg["model"]] += 1
            mid = msg.get("id")
            if msg.get("usage") and mid not in seen_msgs:  # one usage per API message
                seen_msgs.add(mid)
                for k in ("input_tokens", "output_tokens", "cache_read_input_tokens",
                          "cache_creation_input_tokens"):
                    usage[k] += msg["usage"].get(k) or 0
            content = msg.get("content")
            if rec.get("type") != "assistant" or not isinstance(content, list):
                continue
            for b in content:
                if b.get("type") != "tool_use":
                    continue
                tools[b.get("name")] += 1
                # scan the decoded strings (an escaped "\n" after a letter is no path);
                # a subagent may read its own large tool result back from the harness
                bad = sorted({p for t in strings(b.get("input")) for p in PATH.findall(t)
                              if len(norm(p)) > 4 and not norm(p).startswith(task)
                              and "/tool-results/" not in norm(p)})
                if bad:
                    outside.append({"tool": b.get("name"), "paths": bad})
    t = [datetime.datetime.fromisoformat(x.replace("Z", "+00:00")) for x in times]
    run = {"transcript": os.path.basename(a.transcript),
           "ids": a.ids.split(",") if a.ids else None,
           "models": dict(models), "tool_uses": sum(tools.values()), "tools": dict(tools),
           "input_tokens": usage["input_tokens"], "output_tokens": usage["output_tokens"],
           "cache_read_tokens": usage["cache_read_input_tokens"],
           "cache_write_tokens": usage["cache_creation_input_tokens"],
           "total_tokens": sum(usage.values()),
           "duration_ms": int((max(t) - min(t)).total_seconds() * 1000) if t else None,
           "outside_task_folder": outside}
    print(json.dumps({k: v for k, v in run.items() if k != "outside_task_folder"}))
    print(f"tool calls naming paths outside the task folder: {len(outside)}")
    for o in outside:
        print("  ", o["tool"], o["paths"])
    if a.out:
        data = {"runs": []}
        if os.path.exists(a.out):
            with open(a.out, encoding="utf-8") as fh:
                data = json.load(fh)
        data["runs"] = [r for r in data["runs"] if r["transcript"] != run["transcript"]]
        data["runs"].append(run)
        with open(a.out, "w", encoding="utf-8", newline="\n") as fh:
            json.dump(data, fh, indent=1)


if __name__ == "__main__":
    main()
