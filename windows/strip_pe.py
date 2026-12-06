#!/usr/bin/env python3
"""Make the decompilers' input: zlib1.dll with its debug directory removed.

The debug directory points to the PDB (CodeView RSDS record: GUID, age, file name) and holds
the linker's other debug records (VC feature counts, POGO section names, the /Brepro hash).
Every record and the directory table are zeroed and the data-directory entry is cleared.
Nothing moves, so the answer key's RVAs stay valid. Relinking without /DEBUG would change
the linker's defaults and could move code.

Exported names stay visible, as .dynsym names did on Linux.

Checks (any failure exits non-zero):
  1. no debug directory left (pefile and llvm-readobj agree)
  2. no "RSDS" record, ".pdb" name or build-path string anywhere in the file
  3. every byte that differs from the original is inside the zeroed ranges or the header
     fields changed here (data-directory entry, checksum)
  4. the stripped DLL still passes zlib_test.py in place of the original

Usage: strip_pe.py <config>     writes work/win/<config>/stripped/zlib1.dll (alone)
"""
import os
import re
import shutil
import subprocess
import sys
import tempfile

import pefile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import toolchain as tc  # noqa: E402

DEBUG = pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_DEBUG"]


def strip(src, dst):
    pe = pefile.PE(src)
    dd = pe.OPTIONAL_HEADER.DATA_DIRECTORY[DEBUG]
    zero = [(pe.get_offset_from_rva(dd.VirtualAddress), dd.Size)]
    for e in getattr(pe, "DIRECTORY_ENTRY_DEBUG", []):
        if e.struct.SizeOfData:
            zero.append((e.struct.PointerToRawData, e.struct.SizeOfData))
    data = bytearray(pe.__data__)
    for off, size in zero:
        data[off:off + size] = bytes(size)
    header_fields = []
    dd_off = dd.get_file_offset()
    header_fields.append((dd_off, 8))  # VirtualAddress + Size of the debug data directory
    data[dd_off:dd_off + 8] = bytes(8)
    out = pefile.PE(data=bytes(data))
    if pe.OPTIONAL_HEADER.CheckSum:
        out.OPTIONAL_HEADER.CheckSum = out.generate_checksum()
    header_fields.append((out.OPTIONAL_HEADER.get_field_absolute_offset("CheckSum"), 4))
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    out.write(dst)
    return zero + header_fields


def main():
    config = sys.argv[1]
    bdir = os.path.join(tc.WORK, config)
    src = os.path.join(bdir, tc.DLL)
    sdir = os.path.join(bdir, "stripped")
    if os.path.isdir(sdir):
        shutil.rmtree(sdir)
    dst = os.path.join(sdir, tc.DLL)
    allowed = strip(src, dst)
    problems = []

    pe = pefile.PE(dst)
    if hasattr(pe, "DIRECTORY_ENTRY_DEBUG") or pe.OPTIONAL_HEADER.DATA_DIRECTORY[DEBUG].Size:
        problems.append("pefile still sees a debug directory")
    ro = subprocess.run([os.path.join(tc.LLVM, "llvm-readobj.exe"), "--coff-debug-directory",
                         dst], capture_output=True, text=True).stdout
    if "DebugEntry" in ro:
        problems.append("llvm-readobj still lists debug entries")

    with open(dst, "rb") as fh:
        new = fh.read()
    with open(src, "rb") as fh:
        old = fh.read()
    leaks = [p for p in (rb"RSDS", rb"\.pdb", re.escape(tc.ROOT.encode()),
                         rb"third_party", rb"decompbench") if re.search(p, new, re.I)]
    if leaks:
        problems.append(f"found in the stripped file: {[p.decode() for p in leaks]}")

    if len(new) != len(old):
        problems.append("file size changed")
    else:
        outside = [i for i in range(len(new)) if new[i] != old[i]
                   and not any(o <= i < o + n for o, n in allowed)]
        if outside:
            problems.append(f"{len(outside)} changed bytes outside the debug data, first at "
                            f"file offset {outside[0]:#x}")
    changed = sum(1 for i in range(min(len(new), len(old))) if new[i] != old[i])

    with tempfile.TemporaryDirectory() as t:
        for f in ("example.exe", "minigzip.exe", "infcover.exe"):
            shutil.copy(os.path.join(bdir, f), t)
        shutil.copy(dst, t)
        p = subprocess.run([sys.executable, os.path.join(tc.ROOT, "scripts", "zlib_test.py"),
                            t, "--expect-dll", os.path.join(t, tc.DLL)],
                           capture_output=True, text=True)
        if p.returncode != 0:
            problems.append("tests fail with the stripped DLL: " + p.stdout[-500:])

    print(f"{config}: wrote {dst} ({changed} bytes zeroed, all inside the debug data)"
          if not problems else f"{config}: wrote {dst}")
    for x in problems:
        print("  CHECK FAILED: " + x)
    if problems:
        sys.exit(1)
    print("  checks passed: no debug directory, no PDB or path strings, "
          "only debug bytes changed, tests pass with it")


if __name__ == "__main__":
    main()
