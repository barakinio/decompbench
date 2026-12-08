#!/usr/bin/env python3
"""Decompile a project's stripped DLL for one config with angr (the stand-in decompiler).

The Windows counterpart of scripts/decompile_angr.py. Loads
work/win/<project>/<config>/stripped/<dll> (the only file there) without debug info,
builds angr's CFG and decompiles each function at the answer key's addresses. Only
addresses come from the answer key.

Windows has no SIGALRM, so the per-function time limit is enforced with worker
processes: each worker builds the CFG once, then decompiles one function at a time; a
worker that runs past the limit is killed and replaced (the new one rebuilds the CFG).

Writes work/win/<project>/<config>/dec-angr.json (same format as dec-ghidra.json:
{key: {"addr": rva, "code": str|null, "error": str|null, "seconds": float, ...}}) and
dec-angr.meta.json (angr version, CFG options, time limit).

Usage: decompile_angr_win.py <project> <config> [--timeout 120] [--jobs 4] [--only k,k]
"""
import argparse
import json
import logging
import multiprocessing as mp
import os
import platform
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import projects  # noqa: E402
import toolchain as tc  # noqa: E402

CFG_OPTS = {"normalize": True, "data_references": True}


def _quiet():
    for name in ("angr", "cle", "pyvex", "claripy"):
        logging.getLogger(name).setLevel(logging.CRITICAL)


def _worker(binary, conn):
    """Build the CFG, then answer (key, rva) requests until told to stop."""
    import warnings
    warnings.filterwarnings("ignore")
    _quiet()
    import angr
    proj = angr.Project(binary, auto_load_libs=False, load_debug_info=False)
    base = proj.loader.main_object.mapped_base
    cfg = proj.analyses.CFGFast(**CFG_OPTS)
    conn.send(("ready", len(cfg.kb.functions)))
    while True:
        msg = conn.recv()
        if msg is None:
            return
        key, rva = msg
        rec = {"code": None, "error": None}
        func = cfg.kb.functions.get(base + rva)
        if func is None:
            rec["error"] = "no function at this address in the decompiler's CFG"
        else:
            rec["angr_name"] = func.name
            try:
                dec = proj.analyses.Decompiler(func, cfg=cfg.model)
                if dec.codegen is None:
                    rec["error"] = "decompiler produced no code"
                else:
                    rec["code"] = dec.codegen.text
            except Exception as e:  # record the failure, keep going
                rec["error"] = f"{type(e).__name__}: {e}"[:300]
        conn.send((key, rec))


class Worker:
    def __init__(self, binary):
        self.binary = binary
        self.start()

    def start(self):
        self.conn, child = mp.Pipe()
        self.proc = mp.Process(target=_worker, args=(self.binary, child), daemon=True)
        self.proc.start()
        self.ready = False

    def wait_ready(self):
        if not self.ready:
            _, n = self.conn.recv()
            self.ready = True
            return n
        return None

    def kill(self):
        self.proc.kill()
        self.proc.join()


def run_queue(binary, recs, limit, jobs, out):
    """Hand functions to the workers; kill and replace a worker that exceeds the limit."""
    todo = list(recs)
    workers = [Worker(binary) for _ in range(min(jobs, len(todo)))]
    nfuncs = None
    busy = {}  # worker index -> (key, rva, start time)
    done = 0
    while todo or busy:
        for i, w in enumerate(workers):
            if i in busy or not todo:
                continue
            n = w.wait_ready()
            if n is not None and nfuncs is None:
                nfuncs = n
                print(f"CFG: {n} functions found", flush=True)
            r = todo.pop(0)
            w.conn.send((r["key"], r["addr"]))
            busy[i] = (r["key"], r["addr"], time.time())
        for i in list(busy):
            w = workers[i]
            key, rva, t1 = busy[i]
            if w.conn.poll(0.05):
                try:
                    k, rec = w.conn.recv()
                except EOFError:  # the worker died (e.g. out of memory)
                    k, rec = key, {"code": None, "error": "decompiler process died"}
                    w.kill()
                    w.start()
            elif not w.proc.is_alive():
                k, rec = key, {"code": None, "error": "decompiler process died"}
                w.start()
            elif time.time() - t1 > limit:
                k, rec = key, {"code": None, "error": f"timeout after {limit}s"}
                w.kill()
                w.start()
            else:
                continue
            rec = {"addr": rva, **rec, "seconds": round(time.time() - t1, 2)}
            out[k] = rec
            del busy[i]
            done += 1
            status = "ok" if rec["code"] else "FAIL"
            print(f"[{done}/{len(recs)}] {k:40s} {status:4s} {rec['seconds']:6.1f}s",
                  flush=True)
    for w in workers:
        try:
            w.conn.send(None)
        except OSError:
            pass
        w.proc.join(timeout=10)
        if w.proc.is_alive():
            w.kill()
    return nfuncs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("project", choices=projects.NAMES)
    ap.add_argument("config", choices=tc.CONFIGS)
    ap.add_argument("--timeout", type=int, default=120, help="per-function decompile limit")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--only", help="comma-separated keys (for testing; output is marked)")
    a = ap.parse_args()
    project = projects.load(a.project)
    bdir = project.work(a.config)
    sdir = os.path.join(bdir, "stripped")
    if sorted(os.listdir(sdir)) != [project.dll]:
        sys.exit(f"{sdir} must hold only {project.dll} (run strip_pe.py)")
    with open(os.path.join(bdir, "funcmap.json"), encoding="utf-8") as fh:
        recs = [r for r in json.load(fh) if r["in_binary"]]
    tag = "angr"
    if a.only:
        keep = set(a.only.split(","))
        recs = [r for r in recs if r["key"] in keep]
        tag = "angr-only"
    t0 = time.time()
    out = {}
    nfuncs = run_queue(os.path.join(sdir, project.dll), recs, a.timeout, a.jobs, out)
    # keep the answer key's order, whatever order the workers finished in
    out = {r["key"]: out[r["key"]] for r in recs}
    path = os.path.join(bdir, f"dec-{tag}.json")
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(out, fh, indent=1)
    import angr
    meta = {"angr_version": angr.__version__, "python": platform.python_version(),
            "cfg_options": CFG_OPTS, "load_debug_info": False, "timeout_s": a.timeout,
            "cfg_functions": nfuncs, "seconds": round(time.time() - t0, 1)}
    with open(os.path.join(bdir, f"dec-{tag}.meta.json"), "w", encoding="utf-8",
              newline="\n") as fh:
        json.dump(meta, fh, indent=1)
    ok = sum(1 for v in out.values() if v["code"])
    tmo = sum(1 for v in out.values() if (v["error"] or "").startswith("timeout"))
    print(f"{tag} {project.name} {a.config}: decompiled {ok}/{len(out)} functions | "
          f"{tmo} timeouts | angr {angr.__version__} | {time.time() - t0:.0f}s")


if __name__ == "__main__":
    main()
