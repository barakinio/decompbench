"""Lua 5.5.1 (github.com/lua/lua, tag v5.5.1), built as lua55.dll + lua.exe.

Library = the makefile's CORE_O + AUX_O + LIB_O without ltests.c, Lua's internal test
library: the release tarball doesn't ship it and the makefile only enables it with the
commented-out TESTS line. LUA_BUILD_AS_DLL makes LUA_API dllexport inside the library
(the sources define LUA_CORE / LUA_LIB) and dllimport in lua.c.
"""
import os
import re
import shutil

from projects import Driver, Project

CORE = ("lapi lcode lctype ldebug ldo ldump lfunc lgc llex lmem lobject lopcodes lparser "
        "lstate lstring ltable ltm lundump lvm lzio").split()
AUX = ["lauxlib"]
LIB = ("lbaselib ldblib liolib lmathlib loslib ltablib lstrlib lutf8lib loadlib lcorolib "
       "linit").split()


# Units dropped because they fail or vary on an untouched build (see run_units.py --all
# and windows/stability.py); each with the reason.
DISABLED = {}

# Test-file edits for Windows, applied to the unit's own copy of testes/ (never to the
# library sources). Each cuts the text from start up to (not including) end and must
# match exactly once, so a changed test file stops the run instead of being misread.
# files.lua: "testing flush" writes to /dev/null and /dev/full even with _port set;
# /dev/full (writes always fail) has no Windows counterpart. The rest of files.lua runs.
PATCHES = {
    "files": [('do print("testing flush")', "-- test for multiple arguments in 'lines'",
               'print("testing flush: skipped on Windows (needs /dev/full)")\n\n')],
}

# The globals all.lua would set, plus a fixed random seed (all.lua seeds from the clock,
# which would change the tests' inputs on every run). _port: skip non-portable tests.
# _soft stays false: the long tests add only ~3 s to the whole suite and reach more code.
PRELUDE = "_soft = false; _port = true; _nomsg = true; math.randomseed(1)"


class Lua(Project):
    def test_cmd(self, build_dir, python):
        return [python, os.path.join(os.path.dirname(os.path.dirname(__file__)),
                                     "run_units.py"), self.name, build_dir]

    def units(self, include_disabled=False):
        """One unit per file that all.lua runs, in all.lua's order. Other testes/*.lua
        files are helpers (bwcoercion, tracegc) or not part of the suite (heavy: 3 GB,
        minutes)."""
        with open(os.path.join(self.src, "testes", "all.lua"), encoding="utf-8") as fh:
            files = re.findall(r"dofile\('([a-z0-9]+)\.lua'", fh.read())
        return [u for u in files if include_disabled or u not in DISABLED]

    def prepare_unit(self, unit, tmp, shared=None):
        """Fresh copy of testes/ (the tests write files next to themselves)."""
        dst = os.path.join(tmp, "testes")
        shutil.copytree(os.path.join(self.src, "testes"), dst)
        for start, end, repl in PATCHES.get(unit, []):
            f = os.path.join(dst, unit + ".lua")
            with open(f, encoding="utf-8", newline="") as fh:
                text = fh.read()
            if text.count(start) != 1 or text.count(end) != 1 or \
                    text.index(start) > text.index(end):
                raise SystemExit(f"lua: patch for {unit}.lua no longer matches")
            a, b = text.index(start), text.index(end)
            with open(f, "w", encoding="utf-8", newline="") as fh:
                fh.write(text[:a] + repl + text[b:])
        return dst

    def unit_argv(self, unit, build_dir, tmp):
        return [os.path.join(build_dir, "lua.exe"), "-e", PRELUDE, unit + ".lua"]


PROJECT = Lua(
    name="lua",
    repo="https://github.com/lua/lua",
    tag="v5.5.1",
    commit="7579fc9d7ed90240487251dfb69168f8e64e9294",
    lib_sources=[f + ".c" for f in CORE + AUX + LIB],
    defines=["/DLUA_BUILD_AS_DLL"],
    dll="lua55.dll",
    implib="lua55.lib",
    pdb="lua55.pdb",
    # 8 MB stack, Linux's default: at Od, cstack.lua's deepest C recursion (LUAI_MAXCCALLS
    # nested gsub/pattern calls) overflows Windows' default 1 MB before Lua's own limit.
    drivers=[Driver("lua", ["lua.c"], link="dll", link_flags=["/STACK:8388608"])],
)
