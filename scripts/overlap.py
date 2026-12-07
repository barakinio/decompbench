#!/usr/bin/env python3
"""Memorisation control: how much of a candidate repeats the original source verbatim?

The projects are public, so a model may recall a function instead of reconstructing it.
For each candidate, against the developer's function (comments and layout ignored):

  ngram6   share of the original's 6-token sequences that occur in the candidate
  longest  longest run of tokens the candidate shares with the original, in tokens
  lines    share of the original's lines (3+ tokens, whitespace-normalised) that occur
           in the candidate as a whole line

The decompiler's own output gives the floor (it has no names, so it rarely matches long
runs); the original scores 1.0. A rewrite well above the decompiler on these, especially
on long runs of identifiers, points to recall. The name-blind condition (model_task.py)
is the other half of the control.

Usage: overlap.py <funcmap.json> <label> <candidates.json> <out.json> [--src DIR]
"""
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[A-Za-z_]\w*|0[xX][0-9a-fA-F]+'
                   r'[uUlL]*|\d+[uUlL]*|->|\+\+|--|<<=?|>>=?|[<>=!]=|&&|\|\||\S')
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)


def tokens(code):
    return TOKEN.findall(COMMENT.sub(" ", code))


def norm_lines(code):
    out = []
    for line in COMMENT.sub(" ", code).splitlines():
        t = tokens(line)
        if len(t) >= 3:
            out.append(" ".join(t))
    return out


def longest_common_run(a, b):
    """Longest common contiguous token run (dynamic programming, O(len a * len b))."""
    best, prev = 0, [0] * (len(b) + 1)
    for x in a:
        cur = [0] * (len(b) + 1)
        for j, y in enumerate(b, 1):
            if x == y:
                cur[j] = prev[j - 1] + 1
                if cur[j] > best:
                    best = cur[j]
        prev = cur
    return best


def overlap(src, cand, n=6):
    s, c = tokens(src), tokens(cand)
    grams = {tuple(s[i:i + n]) for i in range(len(s) - n + 1)}
    cgrams = {tuple(c[i:i + n]) for i in range(len(c) - n + 1)}
    sl, cl = norm_lines(src), set(norm_lines(cand))
    return {"ngram6": round(len(grams & cgrams) / len(grams), 4) if grams else None,
            "longest": longest_common_run(s, c),
            "lines": round(sum(1 for x in sl if x in cl) / len(sl), 4) if sl else None,
            "source_tokens": len(s)}


def main():
    args = sys.argv[1:]
    src_dir = os.path.join(ROOT, "third_party", "zlib")
    if "--src" in args:
        i = args.index("--src")
        src_dir = args[i + 1]
        del args[i:i + 2]
    fmap_path, label, cand_path, out_path = args[:4]
    with open(cand_path, encoding="utf-8") as fh:
        cands = json.load(fh)
    out = []
    with open(fmap_path, encoding="utf-8") as fh:
        recs = json.load(fh)
    for r in recs:
        key = r.get("key", r["name"])
        code = (cands.get(key) or {}).get("code")
        if not r["in_binary"] or not code:
            continue
        with open(os.path.join(src_dir, r["file"]), "rb") as fh:
            src = fh.read()[r["start"]:r["end"]].decode(errors="replace")
        out.append({"name": key, **overlap(src, code)})
    with open(out_path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(out, fh, indent=1)

    def med(k):
        v = sorted(x[k] for x in out if x[k] is not None)
        return v[len(v) // 2] if v else None
    print(f"{label}: {len(out)} functions | median ngram6 {med('ngram6')} | median longest "
          f"run {med('longest')} tokens | median lines {med('lines')}")


if __name__ == "__main__":
    main()
