# Windows port: plan

Status: sections 1–4 approved 2026-12-06 and built through Ghidra (step 7). Section 6
(larger targets) is a draft for review. The Linux pilot (README.md, `scripts/`) stays the
reference implementation and is not changed except where noted below.

## 0. Machine as found (2026-12-06, Windows 11 Pro 10.0.26300)

| Tool | State | Action |
| --- | --- | --- |
| VS Build Tools 2022 17.14, MSVC 14.44.35207 | installed | none |
| Windows SDK 10.0.26100.0, DIA SDK | installed | none |
| CMake, Ninja | bundled in Build Tools, not on PATH | none: the build is driven directly, like `zlib_build.sh` |
| Git 2.x | installed (system `core.autocrlf=true`, see 1.2) | none |
| Python 3.12.10 | installed | venv in `.venv/` (ignored): angr 10.0.8, tree-sitter 0.27.0, tree-sitter-c 0.24.2, rapidfuzz 3.14.7, pyelftools 0.33, pefile 2024.8.26 |
| LLVM 23.1.7 (clang-cl, llvm-pdbutil, llvm-strip, lld-link) | installed with winget (`LLVM.LLVM`) | not on PATH; scripts use `C:\Program Files\LLVM\bin` |
| Temurin JDK 25.0.5.1 | installed with winget (`EclipseAdoptium.Temurin.25.JDK`); JDK 21 removed (Ghidra 12.2 needs Java 25) | none |
| Ghidra 12.2 | `C:\tools\ghidra_12.2_PUBLIC`, official release zip; SHA-256 `2c2cd776…a7be67` matches the release page | none |
| gh | missing | not needed: git over HTTPS with Credential Manager works |
| WSL Ubuntu | present | only to re-run the Linux pilot as a regression check, near the end |

## 1. Principles

1. **Layout.** Windows code goes in `windows/` (as `zlib_build.sh` already says). Shared,
   platform-neutral code (`srcfuncs.py`, `structure.py`, the new `zlib_test.py`) stays in
   `scripts/` and is imported, not copied. Linux scripts are not refactored in this port.
   Unifying `swap_eval.py` behind a backend can come later, once both sides have
   reproduced their controls.
2. **Line endings.** With `core.autocrlf=true`, zlib's sources would be checked out with
   CRLF, so every byte offset in the answer key would differ from Linux and from a
   checkout on another machine. Fix: clone zlib with `-c core.autocrlf=false` and add a
   `.gitattributes` (`* text=auto eol=lf`) so this repo's files (including the `.sh`
   scripts) are LF on every platform. Check: zlib's `deflate.c` has no `\r` and the same
   SHA-256 as on Linux.
3. **Build configurations.** Five, named `<toolchain>-<opt>`:
   `msvc-Od`, `msvc-O1`, `msvc-O2`, `clangcl-Od`, `clangcl-O2`. Each goes to
   `work/win/<config>/`. Results go to `results/win/<config>/<label>.json` so they never
   collide with the Linux files.
4. **Text I/O.** Every `open()` in new code passes `encoding="utf-8"` (and `newline=""` /
   binary mode where bytes matter). Python 3.12 on Windows otherwise defaults to cp1252
   and translates newlines.
5. **Function names must be unique** in each funcmap, because candidates are keyed by
   name. The funcmap step fails loudly on a duplicate (the Linux pilot happens to have
   none).

## 2. Steps

### 2.1 Build (`windows/zlib_build.py <config>`)

zlib pinned at `a28e8d5acad59823917e4e556a87584a803ac15e` (from `setup.sh`), fetched into
`third_party/zlib` exactly as `setup.sh` does.

- Environment: `vswhere` finds Build Tools; `vcvars64.bat` runs once and its environment is
  captured and cached (x64 only).
- Library sources: the same 15 files as Linux. Defines: `-D_CRT_SECURE_NO_DEPRECATE
  -D_CRT_NONSTDC_NO_DEPRECATE` (as zlib's `win32/Makefile.msc`), not the Linux-only
  `_LARGEFILE64_SOURCE`/`HAVE_HIDDEN`.
- Compile: `/c /<opt> /Zi /MD /W0 /Brepro /Fd<obj>.pdb`, with `/Gy` at O1/O2. `/Zi`, not
  `/ZI` (edit-and-continue adds padding and thunks). clang-cl gets the same flags plus
  `-fms-compatibility-version=<cl's _MSC_VER>` so both see the same `#if`s.
- Link `zlib1.dll`, upstream's name (`win32/Makefile.msc`, `win32/zlib1.rc`,
  `win32/DLL_FAQ.txt`), with `win32/zlib.def`, `/DLL /DEBUG:FULL /INCREMENTAL:NO /OPT:REF /OPT:NOICF /Brepro`.
  - `/INCREMENTAL:NO`: incremental linking puts jump thunks at function addresses.
  - `/OPT:NOICF`: identical-COMDAT folding would give two functions one address.
  - Setting `/OPT` explicitly removes the dependence on whether `/DEBUG` is on.
- Test drivers: `example.exe` and `minigzip.exe` link against `zdll.lib` (the import
  library) and load the DLL. `infcover.exe` links the objects statically, because it calls
  the internal `inflate_table`. This matches Linux.
- Record in `work/win/<config>/build.json`: compiler banner (`cl` and `clang-cl --version`),
  linker version, SDK version, every command line, and the zlib commit.

Risks: `zlib.def` lists an export the build doesn't define (link error, fixed by a matching
define, never by editing zlib). `/MD` needs the VC++ runtime DLLs (present with Build Tools).
`/GS` (security cookies) stays at its default and is recorded, because it is what real
binaries ship with.

Check: all three drivers pass the test runner on the untouched build of every config;
`dumpbin /exports` lists every name in `zlib.def`; building twice gives byte-identical
`zlib1.dll` (`/Brepro`).

### 2.2 Answer key (`windows/funcmap_pdb.py <config>`)

- Binary side: `llvm-pdbutil dump --modules --symbols --section-headers zlib.pdb`.
  `S_GPROC32` and `S_LPROC32` records give name, segment:offset and code size. Section
  headers turn that into an RVA. The module name (`deflate.obj`) gives the source file.
  Fallback if the LLVM build lacks `llvm-pdbutil`: a ~100-line DIA SDK dumper built with
  MSVC (DIA is already installed).
- Source side: `scripts/srcfuncs.py` with clang-cl (`/Zs /w -Xclang -ast-dump=json` plus the
  config's defines). Two small changes, both platform-neutral: a `cc`/flag-style parameter,
  and `os.path.normcase` in the file comparison (clang-cl prints paths in different case and
  slash styles).
- Output: the Linux funcmap format (`name, file, start, end, body_start, in_binary, addr,
  size, external`), with `addr` as an RVA (Linux used offsets from load address 0, so the
  meaning is the same). `external` = exported from the DLL.

Risks: a function split into pieces would get a wrong size. Neither compiler should split
one at these flags (MSVC only with PGO, clang only with `-fsplit-machine-functions`), and
check 1 below would catch a size or address mismatch on exports. cl and clang-cl may disagree on `#if` branches (`_MSC_VER` tests in `gzguts.h`
and `zutil.h`).

Check:
1. Every exported function's PDB RVA equals its RVA in the DLL export table.
2. At `msvc-Od` and `clangcl-Od`, every AST function is in the PDB and every zlib-module
   PDB function is in the AST (the Linux O0 result was 163 of 163). Any mismatch is listed
   by name.
3. Per config, print `N source functions, K present in the binary` like `funcmap.py`.
   The counts will differ from Linux (Windows-only `gzopen_w`, different large-file paths).

### 2.3 Stripped binary (`windows/strip_pe.py`)

Copy `zlib1.dll` and remove the debug directory: zero the `IMAGE_DIRECTORY_ENTRY_DEBUG`
data-directory entry and the CodeView (`RSDS`) record it pointed to (GUID, age, PDB path),
then recompute the PE checksum. This uses `pefile`. Nothing else moves, so the answer
key's addresses stay valid. Relinking without `/DEBUG` would be riskier: it changes the
linker's defaults and can move code.

Risks: Ghidra (and IDA) find PDBs by the path in that record, by looking next to the binary,
and through a symbol server. All three are closed off: no record, the stripped DLL is
copied alone to `work/win/<config>/stripped/`, and no symbol server is configured.

Check: the stripped file has no `RSDS` or `.pdb` bytes; its sections are byte-identical to
the original except for the zeroed record; `llvm-pdbutil`/`dumpbin /headers` show no debug
directory. Exported names remain, just as `.dynsym` names remained on Linux.

### 2.4 Tests (`scripts/zlib_test.py <build_dir>`)

A direct rewrite of `zlib_test.sh`: `example`, `infcover`, then minigzip `-1/-6/-9`
round trips on the same three files, each command with a 10 s timeout, exit 0 only if
everything passes.

- Same data: `random.seed(1)` gives the same bytes on every platform. The text files are
  written in binary mode (`\n` only), so they don't pick up CRLF on Windows. Check: the
  SHA-256 of all three files is printed and must match between Windows and Linux.
- Windows only: `SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX)` before
  starting children (they inherit it), so a crashing candidate can't open a Windows Error
  Reporting dialog and hang the run. The timeout still kills anything that does hang.
- `.exe` suffix resolved by platform.

Linux: `zlib_test.sh` stays in place and in use. Near the end, both runners are run on the
Linux O0 build in WSL to show they agree; switching Linux to the Python runner is then your
call.

### 2.5 Swap and test (`windows/swap_eval_win.py <config> <funcmap> <label> [candidates]`)

Same command line, candidate kinds (`original`, `trap`, any label), and output fields as
`swap_eval.py`. Per function, in a fresh temp directory:

1. Splice the candidate into a copy of the .c file and recompile it with the config's exact
   flags, with `/FI scripts/decomp_compat.h` (forced include, the `-include` equivalent).
2. Relink `zlib1.dll` (+ `zdll.lib`) from the base objects plus the new one, relink
   `example.exe` and `minigzip.exe` against it, and `infcover.exe` from the objects.
3. All of these in one directory: the DLL next to the executables.
4. Run `zlib_test.py` on that directory.

Trap: `__debugbreak();` at entry (both compilers; MSVC has no `__builtin_trap`). An
unhandled breakpoint ends the process with `0x80000003`, which counts as a failure.

**Run-time load check.** A harness-only object, `windows/dllcheck.c`, is linked into
`example.exe` and `minigzip.exe` (not into zlib). A CRT initializer (`.CRT$XCU`) calls
`GetModuleHandleW(L"zlib1.dll")` + `GetModuleFileNameW` and appends the full path to the
file named by `DECOMPBENCH_DLL_REPORT`. The runner sets that variable, and after every
driver run it checks that each recorded path is the candidate directory's `zlib1.dll`. A
missing or different path fails the function with `harness: driver did not load the
rebuilt DLL`, like the Linux `ldd` check, but it checks at run time on every run.

Negative controls for the load check:
- (a) Run with the DLL deleted from the temp directory. Git for Windows already puts an
  unrelated `C:\Program Files\Git\mingw64\bin\zlib1.dll` on PATH, so this is the realistic
  case: the check must report that path (or a load failure) and fail.
- (b) Run with a deliberately broken DLL (trap in `adler32`) whose tests must fail.

Also checked once: `zlib1.dll` is not in `KnownDLLs`, which is the only way Windows could
load a system copy ahead of the application directory.

Risks: link time per function (about 160 functions × 5 configs). Use `--jobs` as on Linux.
Temp directories are on the same drive, and Defender may slow down newly written
executables; if it does, I'll report the timings and ask before excluding `work\`.

### 2.6 Decompilers

All of them run on `work/win/<config>/stripped/zlib1.dll` only, and write
`work/win/<config>/dec-<tool>.json` in the format of `work/dec-angr-*.json`:
`{name: {addr, code, error, seconds}}`, with `addr` an RVA.

- **Ghidra headless**: `analyzeHeadless <tmp_project> p -import zlib1.dll -postScript
  ExportDecomp.java <funcmap> <out.json> <timeout> -deleteProject`. The Java GhidraScript
  needs no Jython or PyGhidra. For each funcmap RVA it takes `imageBase + rva`, uses the
  function there (or creates one and records `created_by_harness`), and decompiles it with
  `DecompInterface` under a per-function timeout. A `-preScript` turns off the PDB
  analyzers, so nothing can be loaded even by accident. All other analysis options stay at
  their defaults, including Function ID, as an end user would run them. The Ghidra
  version and the option list are written into the output. As built: every run gets fresh
  Ghidra settings and cache directories (`APPDATA`, `LOCALAPPDATA`), because Ghidra
  otherwise reuses the JDK and preferences of any other install of the same version; the
  JDK actually used is checked. `--no-function-id` gives the variant without Function ID,
  which accounts for all correctly named internal functions (4, all at msvc-O2).
- **angr stand-in**: `decompile_angr.py` uses `signal.SIGALRM`, which Windows lacks. Port the
  timeout to a worker process killed on expiry, in a Windows copy or behind a platform
  check that leaves Linux behaviour unchanged. PE loading in angr should otherwise work.
- **IDA Free via MCP**: plan only, waiting for permission from Hex-Rays. Same output file.
  Per function: jump to the RVA, `decompile`, record the error if it fails. No IDA code
  until you have the permission.

Risks: Ghidra names unidentified functions `FUN_<addr>` (IDA and angr: `sub_<addr>`), so
calls in a candidate refer to functions that don't exist in the project. See 2.8.

Check: the number of RVAs where the tool found or created a function; a few functions per
config compared by eye with the PDB name; a run on the unstripped DLL is never used.

### 2.7 Structure (`scripts/structure.py`)

No changes needed beyond path/encoding options (`SRC`, `results/win/...`, UTF-8 reads). Run
on the original against itself per config.

### 2.8 Name normalisation (second result column)

Tiers 1 and 2 are reported twice, never mixed:

- **raw** (the main number, as in the Linux pilot): the candidate is spliced in as the
  tool wrote it.
- **names normalised**: before splicing, `swap_eval` renames address names to the answer
  key's names. tree-sitter finds identifiers matching `FUN_<hex>` / `sub_<hex>`; the image
  base is subtracted to give an RVA; if the answer key has a function at that RVA, the
  identifier becomes its name. This covers the candidate's own definition and its callees.
  Data names (`DAT_…`, `g_…`) are never renamed, because the answer key covers functions only.

The rename happens only inside the harness, after the candidate exists. No decompiler or
model ever sees a real name, so the model-rewrite track is unaffected. Tier 3 already
ignores identifiers.

Why both: in the pilot's angr O0 run, 88 failure messages mention a `sub_<addr>` name and
50 failures are "call to undeclared function"; 87 are conflicting types, which renaming
does not fix. On Windows the effect depends on the compiler: MSVC accepts an undeclared
call (warning C4013) and fails at link time, while clang-cl rejects it at compile time.
The normalised column separates decompiler quality from that.

Check: a rename log (per function: identifiers renamed, identifiers left) is written next
to the result, and normalising the `original` candidate changes nothing.

## 3. Controls (must pass before any result counts)

Per config, each printed by the script that computes it:

| Control | Pass condition |
| --- | --- |
| Untouched build passes the tests | `zlib_test.py` exit 0 |
| Answer-key cross-checks | 2.2 checks 1 and 2 pass |
| Stripped DLL | 2.3 checks pass |
| DLL load check | positive on every run; negative controls (a) and (b) fail as intended |
| Every original function swapped back passes | `original`: tests pass = N of N |
| Trap shows which functions the tests reach | `trap`: reported as "reached K of N" (no fixed target; the reached set is listed) |
| Original against itself | structure: median and mean exactly 1.000 |

If one fails, I stop and find the cause before changing anything else.

## 4. Order of work (one commit each, nothing pushed until you've seen the diff)

1. `.claude/settings.json`, `.gitattributes`, `.gitignore` additions (`.venv/`), this plan.
2. `scripts/zlib_test.py` (+ Linux comparison, if WSL is allowed).
3. `windows/msvc_env.py`, `windows/zlib_build.py`; build all five configs; untouched tests.
4. `srcfuncs.py` changes, `windows/funcmap_pdb.py`; answer-key checks.
5. `windows/strip_pe.py`; stripped checks.
6. `windows/dllcheck.c`, `windows/swap_eval_win.py`; load-check controls, then `original`,
   `trap`, and structure self-similarity for all five configs. Then name normalisation
   (2.8).
7. Ghidra export; then the angr port.
8. README: Windows section with the commands and the numbers exactly as printed.

## 5. Decisions (2026-12-06)

1. Installs approved and done (section 0).
2. WSL only for the Linux regression check; the focus is Windows.
3. DLL name `zlib1.dll`, as upstream.
4. Tiers 1 and 2 reported raw and names-normalised (2.8).
5. (2026-12-07) JDK 25 instead of 21; benchmark Ghidra runs use isolated settings and
   leave every other Ghidra install and its data alone.
6. (2026-12-07) Larger targets are next: section 6.

## 6. Larger targets: Lua 5.5.1 and libxml2 2.15.4 (draft for review)

zlib has 164 functions. Measured on 2026-12-07 (tree-sitter on unpreprocessed library
sources, so approximate): Lua 5.5.1 about 1,160 functions, libxml2 2.15.4 about 2,690.
mbedTLS 3.6.8 (about 2,530) is the candidate after these. SQLite is left out for now: its
tests need Tcl and its single-file build makes every swap recompile about 170k lines.

Why these two: both are plain C, MIT-licensed, have no required third-party
dependencies on Windows, build as DLLs, and have test suites that can be split into small
units. They also differ in style: Lua is an interpreter (a large bytecode-dispatch switch,
the case Ghidra already fails on in zlib's `inflate`), libxml2 a large API library.

Pins (exact commits recorded at fetch time, like zlib's):

| Project | Tag | Commit | Source |
| --- | --- | --- | --- |
| Lua | v5.5.1 | 7579fc9 | github.com/lua/lua (includes `testes/`) |
| libxml2 | v2.15.4 | 9649899 | github.com/GNOME/libxml2 |

### 6.1 Generalise the harness to projects

The zlib scripts hard-code zlib (source list, `zlib.def`, DLL name, drivers, tests).
They become project-driven:

- `windows/projects/<name>.py` describes one project: source pin; library sources;
  defines and include directories; DLL, import library and how exports are declared
  (zlib: `win32/zlib.def`; Lua: `LUA_BUILD_AS_DLL`; libxml2: its `XMLPUBFUN`
  dllexport macros); test programs and whether each links to the DLL or to the
  objects; and the list of test units (6.2).
- `toolchain.py`, `zlib_build.py` (renamed `build.py`), `funcmap_pdb.py`, `strip_pe.py`,
  `swap_eval_win.py` and `decompile_ghidra.py` take `<project> <config>`. Outputs move
  to `work/win/<project>/<config>/` and `results/win/<project>/<config>/`.
- `dllcheck.c` takes the DLL name as a define.
- Function keys: candidates are keyed by name, which is unique in zlib but probably not
  in Lua or libxml2 (static helpers with the same name in two files). The funcmap gains a
  `key` field: the name if unique, otherwise `file.c:name`. Candidates, results and the
  Ghidra export use `key`. Linux is unchanged (its names are unique).

Check: after the change, zlib's five configs rebuild to the same DLL hashes, and the
zlib controls and Ghidra results reproduce byte-identically (the committed result files
show no diff).

### 6.2 Builds

- **Lua**: `lua55.dll` = core + auxiliary + standard library sources with
  `LUA_BUILD_AS_DLL`; `lua.exe` = `lua.c` against the import library. `luac` is not
  needed. No generated files.
- **libxml2**: CMake (bundled with Build Tools) with Ninja runs once per config only to
  generate `config.h` and `xmlversion.h` and to export `compile_commands.json`. The
  build itself then goes through `toolchain.py` with our flags, as for zlib, so a swap
  can recompile one object. Options: shared library, tests on; ICONV off (Windows has no
  iconv; ISO-8859-x support stays on), ICU, HTTP, Python, readline, docs and
  programs off; threads on. Every option value is recorded.

Check: our build passes the project's full test suite in every config, and its export
table equals that of CMake's own build of the same sources.

### 6.3 Answer key

`funcmap_pdb.py` as for zlib, with the project's modules and flags (for libxml2 the
defines and includes come from `compile_commands.json`). The same checks: source
checksums, PDB = export table, PDB subset of AST, AST subset of PDB at Od, and now the
`key` uniqueness rule. Exclusions by line info (code from headers) are listed as before.

### 6.4 Test units and selection by coverage

Running the whole suite after every swap does not scale: at about a minute per run,
2,700 functions would take about 45 hours per config per candidate set.

Measured (Windows, O2, 8 jobs): the whole suite takes ~4 s for Lua and ~6.5 s for
libxml2, not a minute, and a full swap run cost ~1.1 s per function for Lua. So both
projects run the full suite after every swap, and the coverage map and selection below
are not built for now. They come back if a project's suite is slow.

- **Units.** Lua: each file that `testes/all.lua` runs (28; not `heavy.lua`, which is
  outside the suite), run alone with `_port` set (the suite's switch for portable runs)
  and a fixed random seed. As built: `_soft` is left off, because the long tests add only
  ~3 s to the whole suite (about 4 s at O2). Two Windows adjustments, both in
  `windows/projects/lua.py`: `files.lua`'s "testing flush" block, which needs
  `/dev/full` even with `_port`, is cut from the unit's copy of the test file; and
  `lua.exe` is linked with an 8 MB stack (Linux's default), without which `cstack.lua`
  overflows Windows' 1 MB stack at Od before Lua's own C-call limit. `api`, `code` and
  `memerr` need Lua's internal test library and only check start-up; `main` is
  skipped by `_port`. libxml2: each of `runtest`'s 63
  groups (it takes a group name as an argument), plus `testchar`, `testdict`,
  `testparser`, `testrecurse`, `testcatalog` and `testapi` as whole units. `runsuite`
  and `runxmlconf` are used only if their data is in the repository; nothing is
  downloaded at test time. As built: the 7 programs are the units, `runtest` whole
  (60 groups, 3,886 tests, ~4 s; it selects groups by substring, so group names
  overlap). Their data (`test/`, `result/`) is copied once per test run into a temp
  directory, never used in place.
- **Stability.** Every unit runs 3 times on each base build. A unit that fails, times
  out or varies is dropped and listed, with the reason.
- **Coverage map.** Once per project, an instrumented clang-cl build at Od
  (`-fprofile-instr-generate -fcoverage-mapping`) runs each unit and records which
  source functions executed. Coverage is by source function, so it doesn't depend on
  optimisation or inlining; the preprocessor view is the same in all configs (checked in
  6.3).
- **Selection.** A swap runs only the units that execute the swapped function. This
  is sound for a candidate that only replaces that function's body. A candidate that adds
  anything else (preprocessor lines, extra functions, globals) can affect other code, so
  it gets the full suite; this is detected by parsing the candidate and is logged.
  Functions no unit executes are "not reached": tier 2 can't judge them, which is how
  the trap control reports them today.

Checks:
1. Selection soundness: on one config per project, the trap control runs with the full
   suite and with selected units. The two "reached" sets must be identical.
2. The original control passes with selected units on all functions, and with the full
   suite on a random sample of 100 (seeded).
3. Every unit the coverage map lists as reaching a function fails when that function is
   trapped (sampled: 100 functions).

### 6.5 Decompilers and controls

Stripped DLL, Ghidra (both Function ID variants) and structure work as for zlib, per
project and config. Ghidra's analysis timeout is raised for the larger DLLs, and its
runtime is recorded. The controls of section 3, plus the checks of 6.4, must pass
before any result counts.

Repeatability (measured, `windows/ghidra_stability.py`, 4 runs per variant): Ghidra
12.2 is not fully deterministic. Functions whose code differed between runs, with and
without Function ID: zlib 0 at every config; Lua 13/12 (msvc-Od), 11/9 (O1), 7/7 (O2),
13/11 (clangcl-Od), 2/2 (clangcl-O2); libxml2 5/5 at msvc-O1, 0 elsewhere. Only the code
varies, never names; the differences are parameter types and register arguments, mostly
floating point (e.g. `lua_arith((longlong)param_1, ...)` in one run only), which
suggests analysis order. Scores use the main run; the unstable functions are listed in
`results/win/<project>/<config>/ghidra-stability.json` and reported with the results.

### 6.6 Cost (to be measured before the full runs)

Per project and config: base build time, a swap's recompile+relink time (libxml2's
`parser.c` is large), each unit's runtime and the mean selected-units time per function.
These numbers come back to you with an estimate for all configs and candidate sets
before any multi-hour run.

### 6.7 Order of work

1. Generalise to projects; zlib reproduces exactly (6.1).
2. Lua end to end: build, tests and units, answer key, coverage and selection,
   controls, cost numbers, Ghidra.
3. libxml2 the same way.
4. Then the rest of section 4 (angr port, name normalisation, Linux check in WSL,
   README).
