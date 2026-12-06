"""Windows toolchain: the one place that defines how zlib is compiled and linked.

zlib_build.py and swap_eval_win.py both build their commands here, so a function swapped
in is compiled with exactly the flags of the base build.

Configs are <toolchain>-<opt>: msvc-Od, msvc-O1, msvc-O2, clangcl-Od, clangcl-O2.
Both toolchains link with MSVC's link.exe, so only the compiler differs between them.
"""
import json
import os
import re
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "third_party", "zlib")
WORK = os.path.join(ROOT, "work", "win")
LLVM = r"C:\Program Files\LLVM\bin"
VSWHERE = os.path.join(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)"),
                       "Microsoft Visual Studio", "Installer", "vswhere.exe")

CONFIGS = ["msvc-Od", "msvc-O1", "msvc-O2", "clangcl-Od", "clangcl-O2"]
LIBSRC = ("adler32 compress crc32 deflate gzclose gzlib gzread gzwrite infback inffast "
          "inflate inftrees trees uncompr zutil").split()
DLL = "zlib1.dll"      # upstream's name (win32/Makefile.msc)
IMPLIB = "zdll.lib"    # upstream's name for the import library
PDB = "zlib1.pdb"
DEFINES = ["/D_CRT_SECURE_NO_DEPRECATE", "/D_CRT_NONSTDC_NO_DEPRECATE"]  # as Makefile.msc

_env_cache = None


def msvc_env():
    """Environment of vcvars64.bat (x64), captured once and cached under work/win."""
    global _env_cache
    if _env_cache:
        return _env_cache
    cache = os.path.join(WORK, "msvc_env.json")
    if os.path.exists(cache):
        with open(cache, encoding="utf-8") as fh:
            _env_cache = json.load(fh)
        return _env_cache
    vs = subprocess.run([VSWHERE, "-latest", "-products", "*", "-requires",
                         "Microsoft.VisualStudio.Component.VC.Tools.x86.x64",
                         "-property", "installationPath"],
                        capture_output=True, text=True, check=True).stdout.strip()
    bat = os.path.join(vs, "VC", "Auxiliary", "Build", "vcvars64.bat")
    out = subprocess.run(f'cmd /d /c ""{bat}" >nul && set"', capture_output=True,
                         text=True, check=True, shell=False).stdout
    env = dict(line.split("=", 1) for line in out.splitlines() if "=" in line)
    os.makedirs(WORK, exist_ok=True)
    with open(cache, "w", encoding="utf-8") as fh:
        json.dump(env, fh, indent=1)
    _env_cache = env
    return env


def which(exe):
    for d in msvc_env()["Path"].split(os.pathsep):
        p = os.path.join(d, exe)
        if os.path.isfile(p):
            return p
    raise FileNotFoundError(exe)


def cl_version():
    """(banner, '19.44.35207') from cl.exe with no arguments."""
    p = subprocess.run([which("cl.exe")], capture_output=True, text=True, env=msvc_env())
    banner = p.stderr.splitlines()[0].strip()
    return banner, re.search(r"Version (\d+\.\d+\.\d+)", banner).group(1)


def split(config):
    tc, opt = config.split("-")
    assert config in CONFIGS, f"unknown config {config}; one of {CONFIGS}"
    return tc, opt


def compiler(config):
    tc, _ = split(config)
    return which("cl.exe") if tc == "msvc" else os.path.join(LLVM, "clang-cl.exe")


def cflags(config):
    """Compile flags for library, driver and swapped objects alike."""
    tc, opt = split(config)
    f = ["/nologo", "/c", f"/{opt}", "/Zi", "/MD", "/W0", "/Brepro", *DEFINES,
         "/I" + SRC]
    if opt != "Od":
        f.append("/Gy")
    if tc == "clangcl":
        # Same _MSC_VER as cl.exe, so both compilers take the same #if branches.
        major, minor, _ = cl_version()[1].split(".")
        f.append(f"-fms-compatibility-version={major}.{minor}")
    return f


def ast_flags(config):
    """Flags for clang-cl's AST dump (srcfuncs.py): the config's preprocessor view.

    The AST always comes from clang-cl, also for msvc configs; it gets cl.exe's _MSC_VER
    and the same defines, and funcmap_pdb.py checks the result against the PDB at Od.
    """
    _, opt = split(config)
    major, minor, _ = cl_version()[1].split(".")
    return [f"/{opt}", *DEFINES, "/I" + SRC, f"-fms-compatibility-version={major}.{minor}"]


def compile_cmd(config, c_file, obj, extra=()):
    cmd = [compiler(config), *cflags(config), *extra, c_file, "/Fo" + obj]
    if split(config)[0] == "msvc":
        cmd.append("/Fd" + obj[:-4] + ".pdb")  # one PDB per object: safe in parallel
    return cmd


# /PDBALTPATH:%_PDB% stores only the PDB's file name in the binary, not the build path, so
# the layout (and hash) of every binary is the same wherever the repo is checked out.
LINK_COMMON = ["/nologo", "/DEBUG:FULL", "/INCREMENTAL:NO", "/OPT:REF", "/OPT:NOICF",
               "/Brepro", "/PDBALTPATH:%_PDB%", "/MACHINE:X64"]


def link_dll_cmd(objs, out_dir):
    return [which("link.exe"), *LINK_COMMON, "/DLL",
            "/DEF:" + os.path.join(SRC, "win32", "zlib.def"),
            "/OUT:" + os.path.join(out_dir, DLL), "/IMPLIB:" + os.path.join(out_dir, IMPLIB),
            "/PDB:" + os.path.join(out_dir, PDB), *objs]


def link_exe_cmd(objs, exe):
    return [which("link.exe"), *LINK_COMMON, "/OUT:" + exe, "/PDB:" + exe[:-4] + ".pdb",
            *objs]


def run(cmd, timeout=300, cwd=None):
    """Run a tool with the MSVC environment; return (returncode, combined output)."""
    p = subprocess.run(cmd, capture_output=True, text=True, env=msvc_env(), cwd=cwd,
                       timeout=timeout, encoding="utf-8", errors="replace")
    return p.returncode, p.stdout + p.stderr
