#!/usr/bin/env python3
"""Answer key for a Windows build: map a project's DLL functions to their source definitions.

Binary side: the PDB, read with llvm-pdbutil. Every S_GPROC32/S_LPROC32 record in one of
the project's library modules gives a name, section:offset and code size; section headers
turn that into an RVA. Source side: clang-cl's AST dump (scripts/srcfuncs.py) with the
config's flags gives each definition's exact byte range.

Output: the Linux funcmap format (name, file, start, end, body_start, in_binary, and for
functions in the binary: addr, size, external), where addr is an RVA in the DLL and
external means exported by the DLL, plus key: the name, or file:name when the same name
is defined in more than one file. Candidates and results are keyed by key.

Procedures whose code comes from another file (the UCRT's inline snprintf in stdio.h is
compiled into zlib's gzlib.obj) are excluded, by the PDB's line info, and listed.

Checks (any failure exits non-zero):
  0. the checksum the PDB recorded for each library .c file (SHA-256 or MD5) matches the disk
  1. every export's address is the PDB address of a procedure with that name
  2. every PDB procedure in a library module is a source function the AST found
  3. at Od only: every source function the AST found is in the PDB

Usage: funcmap_pdb.py <project> <config> [--out FILE]
       default output: work/win/<project>/<config>/funcmap.json
"""
import argparse
import hashlib
import json
import os
import re
import subprocess
import sys

import pefile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "scripts"))
import projects  # noqa: E402
import toolchain as tc  # noqa: E402
from srcfuncs import compiled_functions  # noqa: E402

PDBUTIL = os.path.join(tc.LLVM, "llvm-pdbutil.exe")
CLANG_CL = os.path.join(tc.LLVM, "clang-cl.exe")


def pdbutil(*args):
    return subprocess.run([PDBUTIL, "dump", *args], capture_output=True, text=True,
                          check=True, encoding="utf-8", errors="replace").stdout


def section_rvas(pdb):
    """{section number: virtual address} from the PDB's copy of the section headers."""
    out, num = {}, None
    for line in pdbutil("--section-headers", pdb).splitlines():
        m = re.match(r"\s*SECTION HEADER #(\d+)", line)
        if m:
            num = int(m.group(1))
        m = re.match(r"\s*([0-9A-Fa-f]+) virtual address", line)
        if m and num is not None:
            out[num] = int(m.group(1), 16)
    return out


def line_blocks(pdb, modi):
    """({(section, offset): source path} for each line block, {path: (algo, hex)}).

    MSVC records a SHA-256 of each source file, clang-cl an MD5.
    """
    blocks, hashes, cur = {}, {}, None
    for line in pdbutil("--l", f"--modi={modi}", pdb).splitlines():
        m = re.match(r"(\S.*) \((SHA-256|MD5|SHA1): ([0-9A-Fa-f]+)\)$", line)
        if m:
            cur = m.group(1)
            hashes[cur] = (m.group(2), m.group(3).lower())
            continue
        m = re.match(r"\s+([0-9A-Fa-f]{4}):([0-9A-Fa-f]{8})-[0-9A-Fa-f]{8}, line/addr", line)
        if m and cur:
            blocks[(int(m.group(1), 16), int(m.group(2), 16))] = cur
    return blocks, hashes


def map_names(map_path):
    """{rva: [symbol names]} from link.exe's /MAP file (public and static symbols).
    The map gives "Rva+Base"; the base is its "Preferred load address"."""
    out, base = {}, None
    if not os.path.exists(map_path):
        return out
    with open(map_path, encoding="utf-8", errors="replace") as fh:
        for line in fh:
            b = re.match(r"\s*Preferred load address is ([0-9a-fA-F]+)", line)
            if b:
                base = int(b.group(1), 16)
            m = re.match(r"\s*[0-9a-fA-F]{4}:[0-9a-fA-F]{8}\s+(\S+)\s+([0-9a-fA-F]{16})\s", line)
            if m:
                if base is None:
                    raise SystemExit(f"{map_path}: no preferred load address before symbols")
                out.setdefault(int(m.group(2), 16) - base, []).append(m.group(1))
    return out


def pdb_functions(pdb, proj, map_path=None):
    """Procedures in the project's library modules, split by where their code comes from.

    Returns ({(name, 'rel/file.c'): {addr, size}} for code from the module's own .c file,
             [(name, module file, source path)] for code from elsewhere (e.g. the inline
             snprintf in the SDK's stdio.h), {source path: (algo, hex)} from the PDB).
    """
    sects = section_rvas(pdb)
    by_obj = {proj.obj(s).lower(): s for s in proj.lib_sources}
    mods = {}
    for m in re.finditer(r"Mod (\d+) \| `([^`]*)`", pdbutil("--modules", pdb)):
        base = os.path.basename(m.group(2)).lower()
        if base in by_obj:
            mods[int(m.group(1))] = by_obj[base]
    out, foreign, hashes = {}, [], {}
    dups = {}
    for modi, cfile in sorted(mods.items()):
        blocks, h = line_blocks(pdb, modi)
        # cl.exe's /d1trimfile (toolchain.compile_cmd) also trims the source directory
        # from the PDB's file names: a relative name is relative to the module's own .c
        # file. The checksum check below still ties every such file to its contents.
        here = os.path.dirname(proj.path(cfile))
        absolute = lambda p: p if os.path.isabs(p) else os.path.join(here, p)  # noqa: E731
        blocks = {k: absolute(v) for k, v in blocks.items()}
        hashes.update({absolute(k): v for k, v in h.items()})
        text = pdbutil("--symbols", f"--modi={modi}", pdb)
        for m in re.finditer(r"S_[GL]PROC32(?:_ID)? \[size = \d+\] `([^`]*)`\s*\n\s*parent = "
                             r"\d+, end = \d+, addr = (\d+):(\d+), code size = (\d+)", text):
            name, seg, off, size = m.group(1), int(m.group(2)), int(m.group(3)), int(m.group(4))
            src = blocks.get((seg, off))
            if src is None:
                raise SystemExit(f"no line info at the start of {name} ({cfile})")
            if os.path.normcase(src) != os.path.normcase(proj.path(cfile)):
                foreign.append((name, cfile, src))
                continue
            key = (name, cfile)
            dups.setdefault(key, []).append({"addr": sects[seg] + off, "size": size})
    # A name more than once in one file: compiler-made copies of one function (clang's
    # function specialization, f.specialized.N), which the PDB lists under the plain
    # name. The map's exact symbol names pick the original; the copies are recorded.
    names = None
    for key, procs in dups.items():
        if len(procs) == 1:
            out[key] = procs[0]
            continue
        if names is None:
            names = map_names(map_path) if map_path else {}
            if not names:
                raise SystemExit(f"{key} appears {len(procs)} times in the PDB, and there "
                                 "is no linker map to tell the copies apart")
        orig = [p for p in procs if key[0] in names.get(p["addr"], [])]
        if len(orig) != 1:
            raise SystemExit(f"{key}: {len(procs)} copies in the PDB, {len(orig)} named "
                             "exactly in the linker map")
        out[key] = dict(orig[0], clones=sorted(p["addr"] for p in procs if p is not orig[0]))
    return out, foreign, hashes


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("project", choices=projects.NAMES)
    ap.add_argument("config", choices=tc.CONFIGS)
    ap.add_argument("--out")
    a = ap.parse_args()
    proj = projects.load(a.project)
    bdir = proj.work(a.config)
    out_path = a.out or os.path.join(bdir, "funcmap.json")
    bins, foreign, hashes = pdb_functions(
        os.path.join(bdir, proj.pdb), proj,
        os.path.join(bdir, os.path.splitext(proj.dll)[0] + ".map"))
    pe = pefile.PE(os.path.join(bdir, proj.dll), fast_load=False)
    exports = {e.name.decode(): e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols if e.name}

    srcs = {}
    for f in proj.lib_sources:
        for s in compiled_functions(proj.path(f), tc.ast_flags(a.config, proj), cc=CLANG_CL):
            srcs[(s["name"], f)] = {"file": f, "start": s["start"], "end": s["end"],
                                    "body_start": s.get("body_start")}
    problems = []
    # The PDB records a checksum of every source file it was built from.
    algos = {"SHA-256": hashlib.sha256, "MD5": hashlib.md5, "SHA1": hashlib.sha1}
    # A file that defines no functions (lua's lctype.c: one data table) has no line info
    # and so no checksum; that is expected, but only for such files.
    no_funcs = [f for f in proj.lib_sources if not any(k[1] == f for k in srcs)]
    if no_funcs:
        print(f"  sources with no functions (data only): {', '.join(no_funcs)}")
    for f in proj.lib_sources:
        path = proj.path(f)
        rec = next((v for k, v in hashes.items()
                    if os.path.normcase(k) == os.path.normcase(path)), None)
        if rec is None:
            if f not in no_funcs:
                problems.append(f"{f}: no checksum in the PDB")
            continue
        with open(path, "rb") as fh:
            disk = algos[rec[0]](fh.read()).hexdigest()
        if rec[1] != disk:
            problems.append(f"{f}: {rec[0]} in PDB {rec[1]} != on disk {disk}")

    # Candidates are keyed by name; a name defined in more than one file (static helpers)
    # is keyed as file:name instead.
    names = [k[0] for k in srcs]
    shared = {n for n in names if names.count(n) > 1}

    records = []
    for key, s in sorted(srcs.items()):
        b = bins.get(key)
        rec = {"name": key[0], "key": f"{key[1]}:{key[0]}" if key[0] in shared else key[0],
               **s, "in_binary": b is not None}
        if b:
            rec.update(b)
            rec["external"] = exports.get(key[0]) == b["addr"]
        records.append(rec)
    for name, addr in sorted(exports.items()):
        recs = [r for r in records if r["name"] == name and r["in_binary"]]
        if recs and not any(r["addr"] == addr for r in recs):
            problems.append(f"{name}: export rva {addr:#x} matches no PDB procedure of "
                            f"that name ({[hex(r['addr']) for r in recs]})")
    not_in_src = sorted(f"{n} ({f})" for n, f in set(bins) - set(srcs))
    if not_in_src:
        problems.append(f"PDB functions the AST did not find: {not_in_src}")
    wrongly_excluded = sorted({n for n, _, _ in foreign} & {k[0] for k in srcs})
    if wrongly_excluded:
        problems.append(f"excluded as foreign code but defined in {proj.name}: "
                        f"{wrongly_excluded}")
    exported_fns = sum(1 for r in records if r.get("external"))
    if a.config.endswith("-Od"):
        missing = sorted(r["key"] for r in records if not r["in_binary"])
        if missing:
            problems.append(f"at Od, source functions missing from the PDB: {missing}")

    with open(out_path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(records, fh, indent=1)
    kept = sum(r["in_binary"] for r in records)
    print(f"{proj.name} {a.config}: {len(records)} source functions, {kept} present in the "
          f"binary, {len(records) - kept} inlined away or not built")
    print(f"  exported and matched to the export table: {exported_fns} of {len(exports)} "
          f"exports")
    if shared:
        print(f"  names defined in more than one file (keyed file:name): {len(shared)}")
    if foreign:
        print(f"  excluded, code not from {proj.name}'s source: "
              + ", ".join(f"{n} ({os.path.basename(s)}, in {m})" for n, m, s in sorted(foreign)))
    for p in problems:
        print("  CHECK FAILED: " + p)
    if problems:
        sys.exit(1)
    print("  checks passed: source checksums = PDB, unique keys, PDB = export table, "
          "PDB subset of AST"
          + (", AST subset of PDB (Od)" if a.config.endswith("-Od") else ""))


if __name__ == "__main__":
    main()
