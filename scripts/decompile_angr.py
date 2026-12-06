#!/usr/bin/env python3
"""Stand-in decompiler for the Linux pilot: angr, run on the STRIPPED binary.

The real benchmark uses IDA and Ghidra on Windows (see windows/). This exists only so the
rest of the harness can be built and tested end to end in a Linux workspace.

Usage: decompile_angr.py <stripped_binary> <funcmap.json> <out.json> [per-function timeout s]
Output: {name: {"addr": int, "code": str | null, "error": str | null, "seconds": float}}
"""
import json
import logging
import signal
import sys
import time

import angr

logging.getLogger("angr").setLevel(logging.CRITICAL)
logging.getLogger("cle").setLevel(logging.CRITICAL)
logging.getLogger("pyvex").setLevel(logging.CRITICAL)


class Timeout(Exception):
    pass


def _alarm(_sig, _frm):
    raise Timeout()


def main():
    binary, fmap_path, out_path = sys.argv[1:4]
    limit = int(sys.argv[4]) if len(sys.argv) > 4 else 120
    fmap = [r for r in json.load(open(fmap_path)) if r["in_binary"]]
    proj = angr.Project(binary, auto_load_libs=False, load_debug_info=False)
    base = proj.loader.main_object.mapped_base
    t0 = time.time()
    cfg = proj.analyses.CFGFast(normalize=True, data_references=True)
    print(f"CFG built in {time.time() - t0:.0f}s, {len(cfg.kb.functions)} functions found")
    out = {}
    signal.signal(signal.SIGALRM, _alarm)
    for r in fmap:
        addr = base + r["addr"]
        rec = {"addr": r["addr"], "code": None, "error": None}
        t1 = time.time()
        func = cfg.kb.functions.get(addr)
        if func is None:
            rec["error"] = "no function at this address in the decompiler's CFG"
        else:
            signal.alarm(limit)
            try:
                dec = proj.analyses.Decompiler(func, cfg=cfg.model)
                if dec.codegen is None:
                    rec["error"] = "decompiler produced no code"
                else:
                    rec["code"] = dec.codegen.text
            except Timeout:
                rec["error"] = f"timeout after {limit}s"
            except Exception as e:  # record the failure, keep going
                rec["error"] = f"{type(e).__name__}: {e}"[:300]
            finally:
                signal.alarm(0)
        rec["seconds"] = round(time.time() - t1, 2)
        out[r["name"]] = rec
        status = "ok" if rec["code"] else "FAIL"
        print(f"{r['name']:28s} {status:4s} {rec['seconds']:6.1f}s", flush=True)
    json.dump(out, open(out_path, "w"), indent=1)
    ok = sum(1 for v in out.values() if v["code"])
    print(f"decompiled {ok}/{len(out)} functions")


if __name__ == "__main__":
    main()
