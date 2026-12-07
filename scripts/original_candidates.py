#!/usr/bin/env python3
"""Write the developer's own functions as a candidates file, for the structure control.

The original scored against itself must give similarity 1.000 on every function.

Usage: original_candidates.py <funcmap.json> <out.json> [src_dir]   (default third_party/zlib)
"""
import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    fmap, out = sys.argv[1:3]
    src = sys.argv[3] if len(sys.argv) > 3 else os.path.join(ROOT, "third_party", "zlib")
    cands = {}
    with open(fmap, encoding="utf-8") as fh:
        for r in json.load(fh):
            if r["in_binary"]:
                with open(os.path.join(src, r["file"]), "rb") as f:
                    cands[r.get("key", r["name"])] = {"code": f.read()[r["start"]:r["end"]].decode()}
    with open(out, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(cands, fh, indent=1)
    print(f"wrote {len(cands)} original functions to {out}")


if __name__ == "__main__":
    main()
