#!/usr/bin/env python3
"""Tier 3: how close is a candidate's structure to the developer's function?

Both versions are parsed with tree-sitter. Identifiers, literals and comments are reduced
to their node type, so only shape is compared, not naming. Similarity is the normalised
edit similarity of the two preorder node-type sequences (1.0 = same shape). Counts of
loops, branches, gotos, casts and lines are reported against the source.

Usage: structure.py <opt> <funcmap.json> <label> <candidates.json> [out.json]
                    [--src DIR] [--project NAME]   (defaults: third_party/zlib, zlib)
Candidates and results are keyed by the funcmap's key (its name if it has none).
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
    args, src_dir, project = sys.argv[1:], SRC, "zlib"
    for flag in ("--src", "--project"):
        if flag in args:
            i = args.index(flag)
            if flag == "--src":
                src_dir = args[i + 1]
            else:
                project = args[i + 1]
            del args[i:i + 2]
    opt, fmap_path, label, cand_path = args[0:4]
    macros = ATTR_MACROS.get(project, [])
    cands = json.load(open(cand_path, encoding="utf-8"))
    out = []
    for r in json.load(open(fmap_path, encoding="utf-8")):
        if not r["in_binary"]:
            continue
        key = r.get("key", r["name"])
        raw = open(os.path.join(src_dir, r["file"]), "rb").read()
        src = blank_macros(raw, macros)[r["start"]:r["end"]].decode()
        code = (cands.get(key) or {}).get("code")
        if not code:
            continue
        # Same macro blanking on both sides, so a candidate is never penalised for them.
        code = blank_macros(code.encode(), macros).decode()
        s_seq, s_cnt, s_err = shape(src)
        c_seq, c_cnt, c_err = shape(code)
        out.append({
            "name": key,
            "similarity": round(Levenshtein.normalized_similarity(s_seq, c_seq), 4),
            "source": s_cnt, "candidate": c_cnt,
            "parse_errors": {"source": s_err, "candidate": c_err},
        })
    path = (args[4] if len(args) > 4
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
