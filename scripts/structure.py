#!/usr/bin/env python3
"""Tier 3: how close is a candidate's structure to the developer's function?

Both versions are parsed with tree-sitter. Identifiers, literals and comments are reduced
to their node type, so only shape is compared, not naming. Similarity is the normalised
edit similarity of the two preorder node-type sequences (1.0 = same shape). Counts of
loops, branches, gotos, casts and lines are reported against the source.

Usage: structure.py <opt> <funcmap.json> <label> <candidates.json> [out.json]
Writes results/structure-<label>-<opt>.json, or out.json if given (Windows configs use
results/win/<config>/structure-<label>.json)
"""
import json
import os
import sys

import tree_sitter_c
from rapidfuzz.distance import Levenshtein
from tree_sitter import Language, Parser

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from funcmap import ATTR_MACROS, blank_macros  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "third_party", "zlib")
PARSER = Parser(Language(tree_sitter_c.language()))
SKIP = {"comment"}
COUNT = {
    "loops": {"for_statement", "while_statement", "do_statement"},
    "branches": {"if_statement", "switch_statement", "conditional_expression"},
    "gotos": {"goto_statement"},
    "casts": {"cast_expression"},
}


def shape(code):
    tree = PARSER.parse(code.encode())
    seq, counts, errors = [], {k: 0 for k in COUNT}, 0
    stack = [tree.root_node]
    while stack:
        n = stack.pop()
        if n.type in SKIP:
            continue
        if n.type == "ERROR":
            errors += 1
        if n.is_named:
            seq.append(n.type)
        for k, types in COUNT.items():
            if n.type in types:
                counts[k] += 1
        stack.extend(reversed(n.children))
    counts["lines"] = sum(1 for line in code.splitlines() if line.strip())
    return seq, counts, errors


def main():
    opt, fmap_path, label, cand_path = sys.argv[1:5]
    cands = json.load(open(cand_path, encoding="utf-8"))
    out = []
    for r in json.load(open(fmap_path, encoding="utf-8")):
        if not r["in_binary"]:
            continue
        raw = open(os.path.join(SRC, r["file"]), "rb").read()
        src = blank_macros(raw, ATTR_MACROS["zlib"])[r["start"]:r["end"]].decode()
        code = (cands.get(r["name"]) or {}).get("code")
        if not code:
            continue
        # Same macro blanking on both sides, so a candidate is never penalised for them.
        code = blank_macros(code.encode(), ATTR_MACROS["zlib"]).decode()
        s_seq, s_cnt, s_err = shape(src)
        c_seq, c_cnt, c_err = shape(code)
        out.append({
            "name": r["name"],
            "similarity": round(Levenshtein.normalized_similarity(s_seq, c_seq), 4),
            "source": s_cnt, "candidate": c_cnt,
            "parse_errors": {"source": s_err, "candidate": c_err},
        })
    path = (sys.argv[5] if len(sys.argv) > 5
            else os.path.join(ROOT, "results", f"structure-{label}-{opt}.json"))
    json.dump(out, open(path, "w", encoding="utf-8", newline="\n"), indent=1)
    sims = sorted(x["similarity"] for x in out)
    med = sims[len(sims) // 2]
    tot = lambda side, k: sum(x[side][k] for x in out)  # noqa: E731
    print(f"{label} {opt}: {len(out)} functions | median similarity {med:.3f} | "
          f"mean {sum(sims) / len(sims):.3f}")
    for k in ("loops", "branches", "gotos", "casts", "lines"):
        print(f"   {k:8s} source {tot('source', k):6d}   candidate {tot('candidate', k):6d}")


if __name__ == "__main__":
    main()
