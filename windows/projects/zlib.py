"""zlib at the commit the Linux pilot uses (setup.sh)."""
import os

from projects import ROOT, Driver, Project


class Zlib(Project):
    def test_cmd(self, build_dir, python):
        # The pilot's tests (scripts/zlib_test.py), with the run-time DLL check.
        return [python, os.path.join(ROOT, "scripts", "zlib_test.py"), build_dir,
                "--expect-dll", os.path.join(build_dir, self.dll)]


PROJECT = Zlib(
    name="zlib",
    repo="https://github.com/madler/zlib",
    tag=None,
    commit="a28e8d5acad59823917e4e556a87584a803ac15e",
    lib_sources=[f + ".c" for f in (
        "adler32 compress crc32 deflate gzclose gzlib gzread gzwrite infback inffast "
        "inflate inftrees trees uncompr zutil").split()],
    defines=["/D_CRT_SECURE_NO_DEPRECATE", "/D_CRT_NONSTDC_NO_DEPRECATE"],  # Makefile.msc
    dll="zlib1.dll",        # upstream's names (win32/Makefile.msc)
    implib="zdll.lib",
    pdb="zlib1.pdb",
    def_file="win32/zlib.def",
    drivers=[
        Driver("example", ["test/example.c"], link="dll"),
        Driver("minigzip", ["test/minigzip.c"], link="dll"),
        # infcover calls the internal inflate_table, so it links the objects directly.
        Driver("infcover", ["test/infcover.c"], link="objs"),
    ],
)
