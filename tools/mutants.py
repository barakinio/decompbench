"""Measure how many planted bugs each test suite catches. Linux and gcc only.

Survivors are not all test gaps. Some mutations never change behavior.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import random
import re
import tempfile

import linux_ref as lr
import behavior
from structural import _PARSER, _walk

SWAP = {"<": "<=", "<=": "<", ">": ">=", ">=": ">", "==": "!=", "!=": "==", "+": "-", "-": "+", "<<": ">>", ">>": "<<",
        "&": "|", "|": "&", "&&": "||", "||": "&&", "^": "|", "*": "+"}


def sites(text):
    for fn in _walk(_PARSER.parse(text).root_node):
        if fn.type != "function_definition":
            continue
        for n in _walk(fn):
            if n.type == "binary_expression":
                op = n.child_by_field_name("operator")
                if op.text.decode() in SWAP:
                    yield op.start_byte, op.end_byte, SWAP[op.text.decode()]
            elif n.type == "number_literal" and re.fullmatch(rb"\d+[uUlL]*", n.text):
                v = re.match(rb"\d+", n.text)[0]
                yield n.start_byte, n.end_byte, str(int(v) + 1) + n.text[len(v):].decode()


def suites(prog, fuzz):
    old = behavior.load_golden(prog)
    old += random.Random(7).sample(behavior.load_fuzz(prog), fuzz)
    return {"base": old, "extra": behavior.load_extra(prog)}


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--programs", nargs="*")
    ap.add_argument("--count", type=int, default=40)
    ap.add_argument("--fuzz", type=int, default=600)
    ap.add_argument("--seed", type=int, default=7)
    ap.add_argument("--show", action="store_true")
    args = ap.parse_args()
    progs = args.programs or sorted(p.name for p in (lr.ROOT / "programs").iterdir())
    with tempfile.TemporaryDirectory() as tmp, ThreadPoolExecutor(4) as ex:
        for prog in progs:
            src, tests = lr.sources(prog), suites(prog, args.fuzz)
            pool = [(f, s) for f in src if f.endswith(".c") and f != "plat_win.c" for s in sites(src[f].encode())]
            chosen = random.Random(args.seed).sample(pool, min(args.count, len(pool)))

            def one(job):
                i, (f, (a, b, new)) = job
                raw = src[f].encode()
                exe = lr.build(prog, Path(tmp) / f"{prog}{i}", {**src, f: (raw[:a] + new.encode() + raw[b:]).decode()})
                if exe is None:
                    return None
                caught = {k: any(lr.run(exe, prog, c["argv"], c["stdin"], 2)[:2] != (c["out"], c["exit"]) for c in cs)
                          for k, cs in tests.items()}
                line = raw[:a].count(b"\n")
                return caught, f"{f}:{line+1} {raw[a:b].decode()} -> {new} | {raw.splitlines()[line].decode().strip()}"
            res = [r for r in ex.map(one, enumerate(chosen)) if r]
            print(f"{prog} planted {len(res)}, caught by base suite {sum(r[0]['base'] for r in res)}, "
                  f"with extra cases {sum(any(r[0].values()) for r in res)}", flush=True)
            if args.show:
                for c, d in res:
                    if not any(c.values()):
                        print("   survived", d)


if __name__ == "__main__":
    main()
