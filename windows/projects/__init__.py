"""Benchmark projects for the Windows harness.

Each module here describes one open-source C project: where its source is pinned, which
files form the library DLL, the flags, how the DLL declares its exports, the test
programs and how the tests run. Everything else (toolchain.py, build.py, funcmap_pdb.py,
strip_pe.py, swap_eval_win.py, decompile_ghidra.py) is the same for every project.

Load one with projects.load("zlib").
"""
import importlib
import os
from dataclasses import dataclass, field

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
WORK = os.path.join(ROOT, "work", "win")
RESULTS = os.path.join(ROOT, "results", "win")
NAMES = ["zlib", "lua", "libxml2"]


class HarnessError(Exception):
    """The test setup is broken (not the candidate): reported as FAIL harness."""


@dataclass
class Driver:
    """A test program built from the project's own sources."""
    name: str                 # executable name without .exe
    sources: list             # paths relative to the project's source directory
    link: str                 # "dll": import library (+ dllcheck); "objs": library objects
    defines: list = field(default_factory=list)
    link_flags: list = field(default_factory=list)  # e.g. /STACK for the test program


@dataclass
class Project:
    name: str
    repo: str
    tag: str
    commit: str
    lib_sources: list         # library .c files, relative to the source directory
    dll: str
    implib: str
    pdb: str
    drivers: list
    defines: list = field(default_factory=list)      # every compile (library, drivers, AST)
    lib_defines: list = field(default_factory=list)  # library objects only
    includes: list = field(default_factory=list)     # relative to src, or absolute
    def_file: str = None      # module-definition file for exports, relative to src
    dll_libs: list = field(default_factory=list)     # system libraries the DLL links

    @property
    def src(self):
        return os.path.join(ROOT, "third_party", self.name)

    def work(self, config):
        return os.path.join(WORK, self.name, config)

    def results(self, config):
        return os.path.join(RESULTS, self.name, config)

    def path(self, rel):
        return rel if os.path.isabs(rel) else os.path.normpath(os.path.join(self.src, rel))

    @staticmethod
    def obj(rel):
        """Object file name of a source file (sources have unique base names)."""
        return os.path.splitext(os.path.basename(rel))[0] + ".obj"

    def include_flags(self):
        return ["/I" + self.path(i) for i in (self.includes or ["."])]

    def test_cmd(self, build_dir, python):
        """Command that runs the whole test suite against build_dir (exit 0 = pass)."""
        raise NotImplementedError

    @property
    def gen(self):
        """Generated headers (config.h etc.), made once by fetch.py; config-independent."""
        return os.path.join(WORK, self.name, "gen")

    def generate(self):
        """Make the generated headers in self.gen, if the project has any (fetch.py)."""

    # Test units (run_units.py). prepare_run makes what all units of one test run share
    # (returns a path or None); prepare_unit makes one unit's working directory.
    def units(self, include_disabled=False):
        raise NotImplementedError

    def prepare_run(self, tmp):
        return None

    def check_run(self, shared):
        """After all units: an error message if the shared test setup was changed."""
        return None

    def prepare_unit(self, unit, tmp, shared=None):
        raise NotImplementedError

    def unit_argv(self, unit, build_dir, tmp):
        raise NotImplementedError


def load(name):
    if name not in NAMES:
        raise SystemExit(f"unknown project {name}; one of {NAMES}")
    return importlib.import_module(f"projects.{name}").PROJECT
