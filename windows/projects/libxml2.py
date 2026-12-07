"""libxml2 2.15.4 (github.com/GNOME/libxml2, tag v2.15.4), built as libxml2.dll.

CMake is used once only (generate(): configure, no build) to make config.h and
libxml/xmlversion.h for the options below; build.py then compiles the library sources
CMake lists for those options, with the config's own flags, like every other project.
Each library source defines IN_LIBXML, so XMLPUBFUN is dllexport there and dllimport in
the test programs; no .def file. On Windows the DLL links bcrypt (CMakeLists.txt).

Options (as in the plan, section 6.2): shared library; iconv, ICU, HTTP, Python,
readline, docs and programs off; threads and tests on; zlib off (the default).
"""
import json
import os
import shutil
import stat

from projects import WORK, Driver, HarnessError, Project

CMAKE_OPTIONS = {
    "BUILD_SHARED_LIBS": "ON", "LIBXML2_WITH_ICONV": "OFF", "LIBXML2_WITH_ICU": "OFF",
    "LIBXML2_WITH_HTTP": "OFF", "LIBXML2_WITH_PYTHON": "OFF",
    "LIBXML2_WITH_READLINE": "OFF", "LIBXML2_WITH_DOCS": "OFF",
    "LIBXML2_WITH_PROGRAMS": "OFF", "LIBXML2_WITH_TESTS": "ON",
    "LIBXML2_WITH_THREADS": "ON", "LIBXML2_WITH_ZLIB": "OFF",
}

# LIBXML2_SRCS plus the files CMakeLists.txt adds for the options above (checked against
# CMake's compile_commands.json by generate()).
LIB = ("buf chvalid dict encoding entities error globals hash list parser parserInternals "
       "SAX2 threads tree uri valid xmlIO xmlmemory xmlstring c14n catalog debugXML "
       "HTMLparser HTMLtree xmlmodule xmlsave pattern xmlreader xmlregexp relaxng "
       "xmlschemas xmlschemastypes xmlwriter xinclude xpath xlink xpointer").split()

# Test programs CMake registers with add_test (runsuite and runxmlconf need test suites
# that are not in the repository; testModule/testlimits are not registered).
TESTS = ["runtest", "testapi", "testcatalog", "testchar", "testdict", "testparser",
         "testrecurse"]

# Each test program is one unit. runtest is not split into its 60 groups: all of it
# takes ~4 s (3886 tests), and it selects groups by substring, so group names overlap.
DISABLED = {}


class Libxml2(Project):
    def test_cmd(self, build_dir, python):
        return [python, os.path.join(os.path.dirname(os.path.dirname(__file__)),
                                     "run_units.py"), self.name, build_dir]

    def include_flags(self):
        return ["/I" + self.gen, "/I" + self.path("include"), "/I" + self.src]

    def generate(self):
        import toolchain as tc
        b = os.path.join(WORK, self.name, "cmake")
        if os.path.isdir(b):
            shutil.rmtree(b)
        cmd = [tc.which("cmake.exe"), "-S", self.src, "-B", b, "-G", "Ninja",
               "-DCMAKE_C_COMPILER=cl", "-DCMAKE_MAKE_PROGRAM=" + tc.which("ninja.exe"),
               "-DCMAKE_EXPORT_COMPILE_COMMANDS=ON",
               *[f"-D{k}={v}" for k, v in CMAKE_OPTIONS.items()]]
        rc, log = tc.run(cmd, timeout=600)
        if rc != 0:
            raise SystemExit("libxml2: cmake configure failed:\n" + log[-3000:])
        with open(os.path.join(b, "compile_commands.json"), encoding="utf-8") as fh:
            cc = json.load(fh)
        lib = sorted(os.path.basename(c["file"]) for c in cc
                     if "LibXml2.dir" in c["command"] and c["file"].endswith(".c"))
        if lib != sorted(self.lib_sources):
            raise SystemExit(f"libxml2: CMake's library sources differ: {lib}")
        os.makedirs(os.path.join(self.gen, "libxml"), exist_ok=True)
        for f in ("config.h", os.path.join("libxml", "xmlversion.h")):
            shutil.copyfile(os.path.join(b, f), os.path.join(self.gen, f))
        with open(os.path.join(self.gen, "generate.json"), "w", encoding="utf-8",
                  newline="\n") as fh:
            json.dump({"cmake_options": CMAKE_OPTIONS, "library_sources": lib}, fh,
                      indent=1)
        shutil.rmtree(b)
        self.make_testdata()

    # Test data: one persistent, read-only copy of test/ and result/, never the source
    # tree (a wrong candidate can write anywhere relative to its working directory).
    # Not a fresh copy per run: Windows scans new files on first use, which made every
    # run ~7 s slower. Every run checks the copy is unchanged before and after.
    @property
    def testdata(self):
        return os.path.join(WORK, self.name, "testdata")

    def _snapshot(self):
        snap = {}
        for root, dirs, files in os.walk(self.testdata):
            dirs.sort()
            for f in sorted(files):
                p = os.path.join(root, f)
                st = os.stat(p)
                snap[os.path.relpath(p, self.testdata)] = (st.st_size, st.st_mtime_ns,
                                                           bool(st.st_mode & stat.S_IWRITE))
        return snap

    def make_testdata(self):
        if os.path.isdir(self.testdata):
            for root, _, files in os.walk(self.testdata):
                for f in files:
                    os.chmod(os.path.join(root, f), stat.S_IWRITE | stat.S_IREAD)
            shutil.rmtree(self.testdata)
        for sub in ("test", "result"):
            shutil.copytree(os.path.join(self.src, sub), os.path.join(self.testdata, sub))
        for root, _, files in os.walk(self.testdata):
            for f in files:
                os.chmod(os.path.join(root, f), stat.S_IREAD)
        with open(self.testdata + ".json", "w", encoding="utf-8", newline="\n") as fh:
            json.dump(self._snapshot(), fh)

    def _check_testdata(self):
        with open(self.testdata + ".json", encoding="utf-8") as fh:
            want = {k: tuple(v) for k, v in json.load(fh).items()}
        have = self._snapshot()
        if have != want:
            diff = sorted(set(have.items()) ^ set(want.items()))[:3]
            return f"libxml2 test data changed (run fetch.py libxml2 to restore): {diff}"
        return None

    def units(self, include_disabled=False):
        return [t for t in TESTS if include_disabled or t not in DISABLED]

    def prepare_run(self, tmp):
        """A working directory of the run's own, with junctions to the shared test data:
        runtest writes some .res files into its working directory (not --out), so
        parallel runs must not share one."""
        import _winapi
        err = self._check_testdata()
        if err:
            raise HarnessError(err)
        d = os.path.join(tmp, "data")
        os.makedirs(d)
        for sub in ("test", "result"):
            _winapi.CreateJunction(os.path.join(self.testdata, sub), os.path.join(d, sub))
        return d

    def check_run(self, shared):
        return self._check_testdata()

    def prepare_unit(self, unit, tmp, shared=None):
        return shared

    def unit_argv(self, unit, build_dir, tmp):
        if unit == "runtest":
            return [os.path.join(build_dir, "runtest.exe"), "--out", tmp, "-quiet"]
        return [os.path.join(build_dir, unit + ".exe")]


PROJECT = Libxml2(
    name="libxml2",
    repo="https://github.com/GNOME/libxml2",
    tag="v2.15.4",
    commit="96498992efa48d52b0e8b83058bd88dbdaf153c1",
    lib_sources=[f + ".c" for f in LIB],
    defines=["/DWIN32", "/D_WINDOWS", "/std:c11"],
    lib_defines=["/DLibXml2_EXPORTS"],
    dll="libxml2.dll",
    implib="libxml2.lib",
    pdb="libxml2.pdb",
    dll_libs=["bcrypt.lib"],
    drivers=[Driver(t, [t + ".c"], link="dll") for t in TESTS],
)
