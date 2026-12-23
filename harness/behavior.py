"""Frozen Windows grading helpers. Only run in an isolated, disposable VM."""
import base64
import concurrent.futures
import gzip
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import time

ROOT = Path(__file__).resolve().parents[1]
VCVARS = Path(os.environ.get("DECOMPBENCH_VCVARS", ""))

CREATE_NO_WINDOW = 0x08000000 if os.name == "nt" else 0
# CREATE_NO_WINDOW roughly triples per-case process-spawn latency on Windows
# (measured ~16ms vs ~5ms per run), so use it only when explicitly requested
# (e.g. detached/background batch runs via DECOMPBENCH_NO_WINDOW=1).
SUBPROCESS_FLAGS = (CREATE_NO_WINDOW if os.environ.get("DECOMPBENCH_NO_WINDOW") == "1" else 0) \
    if os.name == "nt" else 0

# Windows NTSTATUS crash codes we treat as "crashed" for L1.
CRASH_CODES = {
    0xC0000005,  # access violation
    0xC0000409,  # stack buffer overrun / fail fast
    0xC00000FD,  # stack overflow
    0xC0000374,  # heap corruption
    0x80000003,  # breakpoint
    0xC000001D,  # illegal instruction
    0xC0000094,  # integer divide by zero
    0xC0000096,  # privileged instruction
    0xC0000135,  # DLL not found
    0xC0000139,  # entry point not found
    0xC0000142,  # DLL init failed
    0xC0000420,  # assertion
    0xC0000602,  # fail fast exception
}


def _decode(b: bytes) -> str:
    return b.decode("utf-8", "replace")


def load_golden(prog: str) -> list[dict]:
    casedir = ROOT / "programs" / prog / "tests" / "golden"
    cases = []
    if not casedir.exists():
        return cases
    for argv_file in sorted(casedir.glob("*.argv")):
        idx = argv_file.name[:-5]
        out_p = casedir / f"{idx}.out"
        exit_p = casedir / f"{idx}.exit"
        if not out_p.exists() or not exit_p.exists():
            continue
        in_p = casedir / f"{idx}.in"
        cases.append({
            "id": f"g:{idx}",
            "source": "golden",
            "idx": int(idx) if idx.isdigit() else idx,
            "argv": json.loads(argv_file.read_text(encoding="utf-8")),
            "stdin": in_p.read_bytes() if in_p.exists() else b"",
            "out": out_p.read_bytes(),
            "exit": int(exit_p.read_text().strip()),
        })
    return cases


def _raw_run(exe: Path, argv: list, stdin: bytes, timeout: float) -> tuple[bytes, int]:
    try:
        p = subprocess.run(
            [str(exe)] + [str(a) for a in argv],
            input=stdin,
            capture_output=True,
            timeout=timeout,
            creationflags=SUBPROCESS_FLAGS,
        )
        return p.stdout, p.returncode
    except subprocess.TimeoutExpired:
        return b"<TIMEOUT>", 124
    except OSError as exc:
        return f"<OSERROR {exc}>".encode(), 125


def _load_fuzz_cache(cache_path: Path, count: int) -> list[dict]:
    cases = []
    with gzip.open(cache_path, "rb") as gz:
        first = gz.readline()
        if not first:
            raise RuntimeError(f"empty fuzz cache: {cache_path}")
        header = json.loads(first.decode("utf-8"))
        if header.get("format") != "decompbench-fuzz-v1":
            raise RuntimeError(f"bad fuzz cache format: {cache_path}")
        for raw in gz:
            if not raw.strip():
                continue
            d = json.loads(raw.decode("utf-8"))
            cases.append({
                "id": f"f:{d['i']}",
                "source": "fuzz",
                "idx": d["i"],
                "argv": d["a"],
                "stdin": base64.b64decode(d["n"]),
                "out": base64.b64decode(d["o"]),
                "exit": d["e"],
            })
    if len(cases) != count:
        raise RuntimeError(f"fuzz cache {cache_path} has {len(cases)} cases, expected {count}")
    return cases


def load_fuzz(prog: str) -> list[dict]:
    return _load_fuzz_cache(ROOT / "cases" / (prog + ".jsonl.gz"), 10000)


def load_extra(prog: str) -> list[dict]:
    """Boundary cases. The header states the count."""
    path = ROOT / "cases" / "extra" / (prog + ".jsonl.gz")
    with gzip.open(path, "rb") as gz:
        count = json.loads(gz.readline())["count"]
    cases = _load_fuzz_cache(path, count)
    for c in cases:
        c["id"], c["source"] = "x" + c["id"][1:], "extra"
    return cases


def _evenly(seq: list, k: int) -> list:
    if k <= 0:
        return []
    if len(seq) <= k:
        return list(seq)
    if k == 1:
        return [seq[0]]
    idxs = sorted({round(i * (len(seq) - 1) / (k - 1)) for i in range(k)})
    return [seq[i] for i in idxs]


def select_adversarial(golden: list[dict], fuzz: list[dict]) -> tuple[list[dict], dict]:
    def gsize(c):
        return len(c["stdin"]) + len(c["out"]) + sum(len(str(a)) for a in c["argv"])

    g_err = [c for c in golden if c["exit"] != 0]
    g_big_sorted = sorted(golden, key=lambda c: (-gsize(c), str(c["idx"])))
    g_big = [c for c in g_big_sorted if gsize(c) >= 256][:40] or g_big_sorted[:5]

    f_err_all = [c for c in fuzz if c["exit"] != 0]
    f_err = _evenly(f_err_all, 200)
    f_big_in = sorted(fuzz, key=lambda c: (-len(c["stdin"]), c["idx"]))[:100]
    f_big_out = sorted(fuzz, key=lambda c: (-len(c["out"]), c["idx"]))[:100]
    f_short = sorted(fuzz, key=lambda c: (len(c["stdin"]) + len(c["out"]), c["idx"]))[:50]
    f_ok_all = [c for c in fuzz if c["exit"] == 0]
    f_ok = _evenly(f_ok_all, 50)

    selected = []
    seen = set()
    categories = [
        ("golden_error", g_err), ("golden_large", g_big), ("fuzz_error", f_err),
        ("fuzz_large_input", f_big_in), ("fuzz_large_output", f_big_out),
        ("fuzz_short_boundary", f_short), ("fuzz_success", f_ok),
    ]
    comp = {}
    for name, items in categories:
        comp[name] = len(items)
        for c in items:
            if c["id"] in seen:
                continue
            seen.add(c["id"])
            selected.append(c)
    id_hash = hashlib.sha256(",".join(sorted(seen)).encode()).hexdigest()
    meta = {
        "total": len(selected),
        "composition": comp,
        "selection_sha256": id_hash,
        "sample_ids": sorted(seen)[:10],
        "fuzz_available": len(fuzz),
        "fuzz_error_available": len(f_err_all),
    }
    return selected, meta


def _copy_candidate(candidate: Path, src_dir: Path) -> list[Path]:
    """Copy candidate .c/.h files into src_dir; return relative .c paths."""
    candidate = Path(candidate)
    src_dir.mkdir(parents=True, exist_ok=True)
    if candidate.is_file():
        if candidate.suffix.lower() not in (".c", ".h"):
            raise ValueError(f"candidate file must be .c or .h: {candidate}")
        dst = src_dir / "candidate.c"
        shutil.copy2(candidate, dst)
        return [Path("candidate.c")]
    if not candidate.is_dir():
        raise FileNotFoundError(f"candidate not found: {candidate}")
    c_files = []
    for p in sorted(candidate.rglob("*")):
        if not p.is_file() or p.suffix.lower() not in (".c", ".h"):
            continue
        rel = p.relative_to(candidate)
        dst = src_dir / rel
        dst.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(p, dst)
        if p.suffix.lower() == ".c":
            c_files.append(rel)
    if not c_files:
        raise ValueError(f"no .c files found in candidate directory: {candidate}")
    return c_files


def compile_and_link(candidate: Path, workdir: Path, timeout: float = 180.0) -> dict:
    t0 = time.time()
    src_dir = workdir / "src"
    c_files = _copy_candidate(candidate, src_dir)
    rel_args = " ".join(f'"{str(p).replace(os.sep, "/")}"' for p in c_files)
    bat = workdir / "build.bat"
    bat.write_text(
        "@echo off\r\n"
        f'call "{VCVARS}" >nul 2>nul\r\n'
        "if errorlevel 1 exit /b 90\r\n"
        f'cd /d "{src_dir}"\r\n'
        "cl /nologo /c /std:c11 /MD /W3 /utf-8 "
        "/D_CRT_SECURE_NO_WARNINGS /D_CRT_NONSTDC_NO_DEPRECATE /I. "
        f"{rel_args} > \"..\\compile.log\" 2>&1\r\n"
        "if errorlevel 1 exit /b 10\r\n"
        "cl /nologo /MD /Fe:candidate.exe *.obj > \"..\\link.log\" 2>&1\r\n"
        "if errorlevel 1 exit /b 20\r\n"
        "exit /b 0\r\n",
        encoding="ascii", newline="",
    )
    try:
        p = subprocess.run(["cmd", "/c", str(bat)], cwd=str(workdir),
                           capture_output=True, timeout=timeout)
        rc = p.returncode
    except subprocess.TimeoutExpired:
        rc = 124
    compile_log = (workdir / "compile.log").read_bytes() if (workdir / "compile.log").exists() else b""
    link_log = (workdir / "link.log").read_bytes() if (workdir / "link.log").exists() else b""
    exe = src_dir / "candidate.exe"
    objs = list(src_dir.glob("*.obj"))
    # bat exit codes: 90 vcvars failure, 10 compile failure, 20 link failure, 0 ok
    compile_rc = 0 if rc in (0, 20) else (10 if rc == 10 else rc)
    link_rc = 0 if (rc == 0 and exe.exists()) else (20 if rc == 0 else rc)
    l0_pass = (rc in (0, 20)) and len(objs) > 0
    return {
        "workdir": str(workdir),
        "src_dir": str(src_dir),
        "exe": str(exe) if exe.exists() else None,
        "objs": len(objs),
        "l0_pass": l0_pass,
        "compile_rc": compile_rc,
        "link_rc": link_rc,
        "stage_rc": rc,
        "compile_log": _decode(compile_log)[-6000:],
        "link_log": _decode(link_log)[-6000:],
        "link_exe_exists": exe.exists(),
        "time": round(time.time() - t0, 3),
    }


def _is_crash(rc: int) -> bool:
    if rc == 124:
        return True
    u = rc & 0xFFFFFFFF
    if u in CRASH_CODES:
        return True
    # treat any other NTSTATUS-looking failure (0xC000....) as crash
    if 0xC0000000 <= u <= 0xCFFFFFFF:
        return True
    return False


def evaluate_cases(exe: Path, cases: list[dict], timeout: float = 10.0,
                   workers: int = 8) -> dict:
    def one(c):
        out, rc = _raw_run(exe, c["argv"], c["stdin"], timeout)
        ok = (out == c["out"]) and (rc == c["exit"])
        return c, out, rc, ok

    passed = 0
    failures = []
    with concurrent.futures.ThreadPoolExecutor(max_workers=workers) as ex:
        for c, out, rc, ok in ex.map(one, cases):
            if ok:
                passed += 1
            elif len(failures) < 25:
                failures.append({
                    "id": c["id"],
                    "argv": c["argv"],
                    "expected_exit": c["exit"],
                    "actual_exit": rc,
                    "expected_out_preview": repr(c["out"][:160]),
                    "actual_out_preview": repr(out[:160]),
                })
    total = len(cases)
    return {
        "passed": passed,
        "total": total,
        "score": (passed / total) if total else 0.0,
        "failures_sample": failures,
    }
