#!/usr/bin/env python3
"""Name normalisation for the second result column (plan section 2.8).

Decompilers name functions they could not identify after their address: Ghidra
FUN_<va>, angr and IDA sub_<va>. A candidate that calls such a function, or defines
itself under that name, refers to a function the project does not have. This renames
those identifiers to the answer key's names:

  tree-sitter finds every identifier FUN_<hex> / sub_<hex> (never inside strings or
  comments); the image base (read from the stripped DLL's PE header) is subtracted to
  give an RVA; if the answer key has a function at that RVA, the identifier becomes
  its name. Data names (DAT_..., g_...) are never renamed.

The rename happens only inside the harness, after the candidate exists: no decompiler or
model sees a real name. Writes the normalised candidates (for swap_eval_win.py under the
label <label>-norm) and a rename log per function (renamed, left).

Usage: normalise_names.py <project> <config> <label> <candidates.json>
Writes work/win/<p>/<c>/cand-<label>-norm.json and
       results/win/<p>/<c>/<label>-norm-renames.json
"""
import argparse
import json
import os
import re
import struct
import sys

import tree_sitter_c
from tree_sitter import Language, Parser

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import projects  # noqa: E402
import toolchain as tc  # noqa: E402

PARSER = Parser(Language(tree_sitter_c.language()))
ADDR_NAME = re.compile(r"^(?:FUN|sub)_([0-9a-fA-F]+)$")


def image_base(dll):
    """ImageBase from a PE32+ (or PE32) optional header."""
    with open(dll, "rb") as fh:
        data = fh.read(4096)
    off = struct.unpack_from("<I", data, 0x3C)[0]
    if data[off:off + 4] != b"PE\0\0":
        sys.exit(f"{dll}: not a PE file")
    opt = off + 24
    magic = struct.unpack_from("<H", data, opt)[0]
    if magic == 0x20B:
        return struct.unpack_from("<Q", data, opt + 24)[0]
    if magic == 0x10B:
        return struct.unpack_from("<I", data, opt + 28)[0]
    sys.exit(f"{dll}: unknown optional header magic {magic:#x}")


def identifiers(node):
    """Every identifier-like node (plain, field or type identifier) under node."""
    stack = [node]
    while stack:
        n = stack.pop()
        if n.type in ("identifier", "field_identifier", "type_identifier"):
            yield n
        stack.extend(n.children)


def normalise(code, base, by_rva):
    """(new code, {old: new}, sorted list of address names left as they were)."""
    src = code.encode("utf-8")
    tree = PARSER.parse(src)
    edits, renamed, left = [], {}, set()
    for n in identifiers(tree.root_node):
        text = src[n.start_byte:n.end_byte].decode("utf-8", errors="replace")
        m = ADDR_NAME.match(text)
        if not m:
            continue
        rva = int(m.group(1), 16) - base
        name = by_rva.get(rva)
        if name is None:
            left.add(text)
            continue
        renamed[text] = name
        edits.append((n.start_byte, n.end_byte, name.encode()))
    for s, e, new in sorted(edits, reverse=True):
        src = src[:s] + new + src[e:]
    return src.decode("utf-8", errors="replace"), renamed, sorted(left)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("project", choices=projects.NAMES)
    ap.add_argument("config", choices=tc.CONFIGS)
    ap.add_argument("label")
    ap.add_argument("candidates")
    a = ap.parse_args()
    proj = projects.load(a.project)
    bdir = proj.work(a.config)
    base = image_base(os.path.join(bdir, "stripped", proj.dll))
    with open(os.path.join(bdir, "funcmap.json"), encoding="utf-8") as fh:
        recs = [r for r in json.load(fh) if r["in_binary"]]
    by_rva = {r["addr"]: r["name"] for r in recs}
    with open(a.candidates, encoding="utf-8") as fh:
        cands = json.load(fh)
    out, log = {}, {}
    changed = 0
    for key, c in cands.items():
        code = (c or {}).get("code")
        if code is None:
            out[key] = c
            continue
        new, renamed, left = normalise(code, base, by_rva)
        out[key] = {**c, "code": new}
        log[key] = {"renamed": renamed, "left": left}
        changed += new != code
    label = a.label + "-norm"
    path = os.path.join(bdir, f"cand-{label}.json")
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(out, fh, indent=1)
    rdir = proj.results(a.config)
    os.makedirs(rdir, exist_ok=True)
    with open(os.path.join(rdir, f"{label}-renames.json"), "w", encoding="utf-8",
              newline="\n") as fh:
        json.dump({"image_base": f"{base:#x}", "functions": log}, fh, indent=1)
    nren = sum(len(v["renamed"]) for v in log.values())
    nleft = sum(len(v["left"]) for v in log.values())
    print(f"{label} {proj.name} {a.config}: {changed}/{len(log)} candidates changed | "
          f"{nren} distinct names renamed, {nleft} address names left "
          f"(image base {base:#x}) -> {path}")


if __name__ == "__main__":
    main()
