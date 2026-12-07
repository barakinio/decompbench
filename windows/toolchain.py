"""Windows toolchain: the one place that defines how a project is compiled and linked.

build.py and swap_eval_win.py both build their commands here, so a function swapped in is
compiled with exactly the flags of the base build. What differs between projects (sources,
defines, exports) comes from windows/projects/.

Configs are <toolchain>-<opt>: msvc-Od, msvc-O1, msvc-O2, clangcl-Od, clangcl-O2.
Both toolchains link with MSVC's link.exe, so only the compiler differs between them.
"""
import json
import os
import re
import subprocess

from projects import ROOT, WORK  # noqa: F401  (re-exported for the scripts)

LLVM = r"C:\Program Files\LLVM\bin"
VSWHERE = os.path.join(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)"),
                       "Microsoft Visual Studio", "Installer", "vswhere.exe")
CONFIGS = ["msvc-Od", "msvc-O1", "msvc-O2", "clangcl-Od", "clangcl-O2"]
DLLCHECK = os.path.join(ROOT, "windows", "dllcheck.c")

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
    assert config in CONFIGS, f"unknown config {config}; one of {CONFIGS}"
    return tuple(config.split("-"))


def compiler(config):
    tc, _ = split(config)
    return which("cl.exe") if tc == "msvc" else os.path.join(LLVM, "clang-cl.exe")


def _msc_compat():
    major, minor, _ = cl_version()[1].split(".")
    return f"-fms-compatibility-version={major}.{minor}"


def cflags(config, proj, lib=True):
    """Compile flags; lib=True for library objects (adds the project's lib_defines)."""
    tc, opt = split(config)
    f = ["/nologo", "/c", f"/{opt}", "/Zi", "/MD", "/W0", "/Brepro", *proj.defines,
         *(proj.lib_defines if lib else []), *proj.include_flags()]
    if opt != "Od":
        f.append("/Gy")
    if tc == "clangcl":
        # Same _MSC_VER as cl.exe, so both compilers take the same #if branches.
        f.append(_msc_compat())
    return f


def ast_flags(config, proj):
    """Flags for clang-cl's AST dump (srcfuncs.py): the library's preprocessor view.

    The AST always comes from clang-cl, also for msvc configs; it gets cl.exe's _MSC_VER
    and the same defines, and funcmap_pdb.py checks the result against the PDB at Od.
    """
    _, opt = split(config)
    return [f"/{opt}", *proj.defines, *proj.lib_defines, *proj.include_flags(),
            _msc_compat()]


def compile_cmd(config, proj, c_file, obj, extra=(), lib=True):
    # __FILE__ without the build path: just the file name, in the base build and in a
    # swap's temp directory alike (libxml2's XP_ERROR puts __FILE__ in its code at Od).
    src_dir = os.path.dirname(os.path.abspath(c_file)) + "\\"
    trim = ("/d1trimfile:" + src_dir if split(config)[0] == "msvc"
            else "/clang:-fmacro-prefix-map=" + src_dir + "=")
    cmd = [compiler(config), *cflags(config, proj, lib), trim, *extra, c_file, "/Fo" + obj]
    if split(config)[0] == "msvc":
        # One compiler PDB per object (safe in parallel), named <obj>.pdb so it can never
        # be the linker's PDB: example.exe's linker PDB is example.pdb. When the two shared
        # a name, the linker overwrote the compiler PDB, and every later relink of
        # example.obj failed with LNK1103 in a fresh build directory.
        cmd.append("/Fd" + obj + ".pdb")
    return cmd


def dllcheck_cmd(config, proj, obj):
    """The harness-only load-check object, told which DLL to report."""
    name = os.path.splitext(proj.dll)[0]
    return compile_cmd(config, proj, DLLCHECK, obj, lib=False,
                       extra=[f"/DDLLCHECK_NAME={name}"])


# /PDBALTPATH:%_PDB% stores only the PDB's file name in the binary, not the build path, so
# the layout (and hash) of every binary is the same wherever the repo is checked out.
LINK_COMMON = ["/nologo", "/DEBUG:FULL", "/INCREMENTAL:NO", "/OPT:REF", "/OPT:NOICF",
               "/Brepro", "/PDBALTPATH:%_PDB%", "/MACHINE:X64"]


def link_dll_cmd(proj, objs, out_dir):
    return [which("link.exe"), *LINK_COMMON, "/DLL",
            *(["/DEF:" + proj.path(proj.def_file)] if proj.def_file else []),
            "/OUT:" + os.path.join(out_dir, proj.dll),
            "/IMPLIB:" + os.path.join(out_dir, proj.implib),
            "/PDB:" + os.path.join(out_dir, proj.pdb),
            # The map names static symbols exactly (e.g. clang's f.specialized.1 copies,
            # which the PDB lists as plain f); it does not change the DLL.
            "/MAP:" + os.path.join(out_dir, os.path.splitext(proj.dll)[0] + ".map"),
            *objs, *proj.dll_libs]


def link_exe_cmd(objs, exe, extra=()):
    return [which("link.exe"), *LINK_COMMON, *extra, "/OUT:" + exe,
            "/PDB:" + exe[:-4] + ".pdb", *objs]


def driver_objs(proj, drv, base, lib_objs, implib):
    """Objects to link a driver: its own, plus the DLL's import library and the load
    check, or the library objects themselves."""
    own = [os.path.join(base, proj.obj(s)) for s in drv.sources]
    if drv.link == "dll":
        return own + [os.path.join(base, "dllcheck.obj"), implib]
    return own + list(lib_objs)


def run(cmd, timeout=300, cwd=None):
    """Run a tool with the MSVC environment; return (returncode, combined output)."""
    p = subprocess.run(cmd, capture_output=True, text=True, env=msvc_env(), cwd=cwd,
                       timeout=timeout, encoding="utf-8", errors="replace")
    return p.returncode, p.stdout + p.stderr
