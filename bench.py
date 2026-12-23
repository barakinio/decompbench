"""Score DecompBench v1 as text.

Only `behavior` and `confirm` compile and run C.
"""
import argparse
from concurrent.futures import ProcessPoolExecutor
from functools import lru_cache
import hashlib
from itertools import permutations
import json
import os
from pathlib import Path
import shutil
import statistics
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parent
sys.path.insert(0, str(ROOT / "harness"))
from extract import extract_code
import behavior

COMPONENTS = ("ast", "cfg", "dataflow", "type", "constants")


def read(name):
    return json.loads((ROOT / name).read_bytes())


def sha(data):
    return hashlib.sha256(data).hexdigest()


def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes((json.dumps(data, indent=2, sort_keys=True, allow_nan=False) + "\n").encode())


def verify():
    for name, expected in read("checksums.json").items():
        if sha((ROOT / name).read_bytes()) != expected:
            raise SystemExit(f"Checksum mismatch for {name}")
    tasks = read("tasks.json")
    for key, expected in tasks.items():
        if sha((ROOT / "prompts" / (key + ".md")).read_bytes()) != expected:
            raise SystemExit(f"Modified prompt {key}")
    return tasks


@lru_cache(maxsize=1)
def cases(prog):
    golden = behavior.load_golden(prog)
    fuzz = behavior.load_fuzz(prog)
    extra = behavior.load_extra(prog)
    subset, _ = behavior.select_adversarial(golden, fuzz)
    if not golden or not subset or not extra:
        raise ValueError(f"Missing tests for {prog}")
    return {"L2": golden, "L3": fuzz, "L4": subset, "extra": extra}


def similarity(job):
    """(reference program, path to score, scorer version) for a process pool."""
    from structural import structural_score
    prog, path, version = job
    s = structural_score(ROOT / "programs" / prog / "src", path, version=version)
    return {"L5": s["score"], **{k: s[k] for k in COMPONENTS}}


def programs(tasks):
    return sorted({k.split("/")[0] for k in tasks})


def wrong_programs(tasks):
    """Score every reference program as an answer for each of the others."""
    pairs = list(permutations(programs(tasks), 2))
    with ProcessPoolExecutor() as pool:
        scores = list(pool.map(similarity, [(a, ROOT / "programs" / b / "src", "v1") for a, b in pairs]))
    return {a: {b: s["L5"] for (x, b), s in zip(pairs, scores) if x == a} for a in programs(tasks)}


def raw_scores(tasks):
    with ProcessPoolExecutor() as pool:
        return dict(zip(tasks, pool.map(similarity, [(k.split("/")[0], ROOT / "baselines" / (k + ".c"), "v1") for k in tasks])))


def check(tasks, rescore):
    from structural import structural_score
    raw = read("results/baselines.json")
    if len(tasks) != 100 or set(raw) != set(tasks):
        raise ValueError("Expected 100 matching tasks")
    totals = dict.fromkeys(("L2", "L3", "L4", "extra"), 0)
    for prog in sorted({k.split("/")[0] for k in tasks}):
        src = ROOT / "programs" / prog / "src"
        if structural_score(src, src)["score"] != 1:
            raise ValueError(f"Self-comparison failed for {prog}")
        for level, items in cases(prog).items():
            totals[level] += len(items)
    print(f"{len(tasks)} prompts, reference self-comparisons passed, cases {totals}")
    if rescore:
        for key, result in raw_scores(tasks).items():
            if any(result[k] != raw[key][k] for k in ("L5", *COMPONENTS)):
                raise ValueError(f"Baseline mismatch for {key}")
        if wrong_programs(tasks) != read("results/floor.json"):
            raise ValueError("Wrong-program floor mismatch")
        print("Reproduced all 100 baseline scores, their components and the wrong-program floor.")


def export(tasks, dest):
    dest.mkdir(parents=True, exist_ok=False)
    for key in tasks:
        name = Path("prompts") / (key + ".md")
        (dest / name).parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(ROOT / name, dest / name)
    write(dest / "export.json", tasks)
    for name in ("run.py", "api.py", "providers.py"):
        shutil.copyfile(ROOT / name, dest / name)
    print(f"Exported {len(tasks)} prompts to {dest}")


def evaluate(prog, path, work):
    comp = behavior.compile_and_link(path, work)
    if comp["compile_rc"] == 90:
        raise RuntimeError("MSVC environment setup failed")
    status = {"L0": comp["l0_pass"], "L1": False, "L2": None, "L3": None, "L4": None, "extra": None}
    if not status["L0"] or not comp["link_exe_exists"]:
        return status
    exe = Path(comp["exe"])
    try:
        run = subprocess.run([str(exe)], input=b"", capture_output=True, timeout=5)
    except (OSError, subprocess.TimeoutExpired):
        return status
    if behavior._is_crash(run.returncode):
        return status
    status["L1"] = True
    for name, suite in cases(prog).items():
        result = behavior.evaluate_cases(exe, suite)
        status[name] = [result["passed"], result["total"]]
    return status


def answer_path(folder, key, rep):
    options = [folder / key / f"rep{rep}.{ext}" for ext in ("md", "c")]
    found = [p for p in options if p.is_file()]
    if len(found) != 1:
        raise SystemExit(f"Expected one answer at {options[0]} or .c, found {len(found)}")
    return found[0]


def grade(key, rep, model, answer, execute):
    from structural import structural_score
    prog = key.split("/")[0]
    text = answer.read_text(encoding="utf-8-sig")
    code, meta = extract_code(text)
    row = dict(task=key, rep=rep, model=model, extraction=meta["strategy"], behavior=None, scorer="v1",
               candidate_sha256=sha((code or "").encode()), L5=0., **dict.fromkeys(COMPONENTS, 0.))
    if not code:
        if execute:
            row["behavior"] = dict(L0=False, L1=False, L2=None, L3=None, L4=None, extra=None)
        return row
    with tempfile.TemporaryDirectory(prefix="db_") as tmp:
        path = Path(tmp) / "answer.c"
        path.write_bytes(code.encode())
        s = structural_score(ROOT / "programs" / prog / "src", path)
        row.update(L5=s["score"], **{k: s[k] for k in COMPONENTS})
        if execute:
            row["behavior"] = evaluate(prog, path, Path(tmp))
    return row


def confirm(tasks):
    """Check that the MSVC-built references produce every expected output."""
    failed = 0
    for prog in programs(tasks):
        with tempfile.TemporaryDirectory(prefix="db_") as tmp:
            comp = behavior.compile_and_link(ROOT / "programs" / prog / "src", Path(tmp))
            if not comp["link_exe_exists"]:
                raise SystemExit(f"{prog} did not build\n{comp['compile_log']}\n{comp['link_log']}")
            for level in ("L2", "extra"):
                r = behavior.evaluate_cases(Path(comp["exe"]), cases(prog)[level])
                failed += r["total"] - r["passed"]
                print(prog, level, f"{r['passed']}/{r['total']}", *r["failures_sample"][:3], flush=True)
    raise SystemExit(f"{failed} expected outputs are wrong." if failed else 0)


def perfect(status):
    return bool(status and status["L0"] and status["L1"] and all(
        status.get(k) and status[k][0] == status[k][1] > 0 for k in ("L2", "L3", "L4", "extra")))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="action", required=True)
    sub.add_parser("verify").add_argument("--baselines", action="store_true")
    for name in ("export", "score", "behavior"):
        p = sub.add_parser(name)
        p.add_argument("folder", type=Path)
        p.add_argument("--task", help="One ID from tasks.json. Default is all 100.")
        if name != "export":
            p.add_argument("--model", required=True)
            p.add_argument("--repeat", type=int, default=3, choices=(1, 2, 3))
            p.add_argument("--out", type=Path, required=True)
        if name == "behavior":
            p.add_argument("--execute-in-vm", action="store_true", required=True,
                           help="I am running inside a disposable isolated VM. This tool provides no sandbox.")
    p = sub.add_parser("confirm", help="Check expected outputs against MSVC-built references")
    p.add_argument("--execute-in-vm", action="store_true", required=True)
    args = parser.parse_args()
    tasks = verify()
    if getattr(args, "execute_in_vm", False) and (os.name != "nt" or not behavior.VCVARS.is_file()):
        parser.error("Use an isolated Windows VM and set DECOMPBENCH_VCVARS to vcvars64.bat")
    if args.action == "confirm":
        return confirm(tasks)
    if args.action == "verify":
        return check(tasks, args.baselines)
    if args.task:
        if args.task not in tasks:
            parser.error("Unknown task. See tasks.json")
        tasks = {args.task: tasks[args.task]}
    if args.action == "export":
        return export(tasks, args.folder)
    execute = args.action == "behavior"
    if args.out.exists():
        parser.error("Output already exists. Choose a fresh --out file.")
    jobs = [(key, rep, answer_path(args.folder, key, rep))
            for key in tasks for rep in range(args.repeat)]
    rows = []
    for key, rep, path in jobs:
        row = grade(key, rep, args.model, path, execute)
        rows.append(row)
        print(f"{key} rep{rep} structural similarity {row['L5']:.2%}", flush=True)
        if execute:
            write(args.out.with_suffix(".partial.json"), rows)
    write(args.out, rows)
    label = "full" if len(rows) == 300 else "partial"
    print(f"{label} | {len(rows)} attempts | mean structural similarity {statistics.mean(r['L5'] for r in rows):.2%}")
    if execute:
        print(f"Perfect behavior {sum(perfect(r['behavior']) for r in rows)}/{len(rows)}")


if __name__ == "__main__":
    main()
