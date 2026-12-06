#!/usr/bin/env python3
"""Find every function definition the compiler actually built, with exact byte ranges.

Uses clang's JSON AST dump with the project's real flags, so #if branches, macros and
attribute keywords are resolved the same way the build resolves them. On Windows the same
works with clang-cl (`clang-cl /Zs -Xclang -ast-dump=json`).

clang prints a location's "file" only when it differs from the previously printed
location, so this walks the dump in document order and tracks the current file.
"""
import json
import os
import subprocess


def _norm(path):
    """Canonical path for comparisons (case- and slash-insensitive on Windows only)."""
    return os.path.normcase(os.path.realpath(path))


class _Walker:
    def __init__(self, main_file):
        self.main = _norm(main_file)
        self.cur = None
        self.out = []

    def _loc(self, loc):
        if not isinstance(loc, dict):
            return None
        if "spellingLoc" in loc or "expansionLoc" in loc:
            self._loc(loc.get("spellingLoc"))
            return self._loc(loc.get("expansionLoc"))
        if "file" in loc:
            self.cur = _norm(loc["file"])
        if "offset" not in loc:
            return None
        return (self.cur, loc["offset"], loc.get("tokLen", 0))

    def walk(self, node):
        if not isinstance(node, dict):
            return
        self._loc(node.get("loc"))
        rng = node.get("range") or {}
        b = self._loc(rng.get("begin"))
        e = self._loc(rng.get("end"))
        is_def = node.get("kind") == "FunctionDecl" and any(
            isinstance(i, dict) and i.get("kind") == "CompoundStmt"
            for i in node.get("inner", []))
        rec = None
        if is_def and b and e and b[0] == self.main and e[0] == self.main:
            rec = {"name": node["name"], "start": b[1], "end": e[1] + e[2]}
            self.out.append(rec)
        for child in node.get("inner", []):
            if rec is not None and isinstance(child, dict) and child.get("kind") == "CompoundStmt":
                cb = self._loc((child.get("range") or {}).get("begin"))
                if cb and cb[0] == self.main:
                    rec["body_start"] = cb[1]  # offset of the body's opening brace
                for grandchild in child.get("inner", []):
                    self.walk(grandchild)
                self._loc((child.get("range") or {}).get("end"))
                continue
            self.walk(child)


def compiled_functions(c_file, cflags, cc="clang"):
    """Return [{name, start, end}] for definitions in c_file, as the compiler sees it.

    cc may be clang (GCC-style flags) or clang-cl (MSVC-style flags, e.g. on Windows).
    """
    if os.path.basename(cc).lower().startswith("clang-cl"):
        cmd = [cc, "/Zs", "/w", *cflags, "-Xclang", "-ast-dump=json", c_file]
    else:
        cmd = [cc, "-fsyntax-only", "-w", *cflags, "-Xclang", "-ast-dump=json", c_file]
    dump = subprocess.run(cmd, check=True, capture_output=True).stdout
    w = _Walker(c_file)
    w.walk(json.loads(dump))
    return w.out
