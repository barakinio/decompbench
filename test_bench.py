"""Offline smoke and integrity tests. No submitted C is compiled or executed."""
from pathlib import Path
import json
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

import bench
import report
import api
import providers

TASK = "p00_calib/B0/ida"


class BenchmarkTests(unittest.TestCase):
    def test_export_adapter_and_score(self):
        with tempfile.TemporaryDirectory() as tmp:
            dest = Path(tmp) / "solver"
            bench.export({TASK: bench.verify()[TASK]}, dest)
            files = {p.relative_to(dest).as_posix() for p in dest.rglob("*") if p.is_file()}
            self.assertEqual(files, {"export.json", "run.py", "api.py", "providers.py", "prompts/"+TASK+".md"})
            # Exercise the same stdin/stdout contract as a real adapter.
            source = "int main(void) { return 0; }"
            fake = ("import sys; assert sys.stdin.buffer.read().startswith(b'You are'); "
                    f"print({source!r})")
            cmd = [sys.executable, "-B", str(dest/"run.py"), "--repeat", "1", "--", sys.executable, "-c"]
            subprocess.run(cmd+[fake], check=True)
            subprocess.run(cmd+["raise RuntimeError('already answered')"], check=True)
            folder = dest/"answers"
            answer = bench.answer_path(folder, TASK, 0)
            with patch.object(bench, "evaluate", side_effect=AssertionError("must not run C")):
                row = bench.grade(TASK, 0, "test", answer, False)
                self.assertIsNone(row["behavior"])
                self.assertGreater(row["L5"], 0)
                answer.write_text("No solution")
                self.assertEqual(bench.grade(TASK, 0, "test", answer, False)["L5"], 0)
            with self.assertRaises(SystemExit):
                bench.answer_path(folder, TASK, 1)
            answer.with_suffix(".c").write_text(source)
            with self.assertRaises(SystemExit):
                bench.answer_path(folder, TASK, 0)
            (dest / "prompts" / (TASK + ".md")).write_text("edited")
            self.assertNotEqual(subprocess.run(cmd+[fake], capture_output=True).returncode, 0)

    def test_fences(self):
        code = "int main(void) { return 0; }\n"
        self.assertEqual(bench.extract_code(chr(96)*3+"c\n"+code+chr(96)*3)[0], code)

    def test_offline_api_adapters(self):
        prompt = (bench.ROOT / "prompts" / (TASK + ".md")).read_bytes().decode()
        for provider in ("gemini", "anthropic", "openai"):
            _, body = api.payload(provider, "https://example.invalid/v1", "trial", prompt)
            self.assertFalse({"system", "systemInstruction", "tools"} & body.keys())
            if provider == "gemini":
                self.assertEqual(body["contents"], [{"role":"user","parts":[{"text":prompt}]}])
            else:
                self.assertEqual(body["messages"], [{"role":"user","content":prompt}])
        fixtures = {
            "gemini": {"candidates":[{"content":{"parts":[{"thought":True,"text":"ignore"},{"text":"C"}]}}]},
            "anthropic": {"content":[{"type":"thinking"},{"type":"text","text":"C"}]},
            "openai": {"choices":[{"message":{"content":"C"}}]},
        }
        for provider, response in fixtures.items():
            self.assertEqual(providers.parse(provider, response).text, "C")

    def test_no_missing_or_duplicate_grades(self):
        tasks = bench.verify()
        rows = bench.read("results/attempts.json")
        data = report.groups(rows, tasks)
        self.assertEqual(len(data[report.GEMINI]), 100)
        gemini, opus = (report.by_task(data[m]) for m in (report.GEMINI, report.OPUS))
        self.assertAlmostEqual(sum(gemini.values()) / 100, .7642, places=4)
        self.assertEqual(sum(gemini[k] > opus[k] for k in tasks), 46)
        for model, expected in [(report.SOL, 298), (report.GEMINI, 300), (report.OPUS, 298)]:
            self.assertEqual(sum(bench.perfect(r["behavior"]) for group in data[model].values()
                                 for r in group), expected)
        for invalid in (rows[:-1], rows + [rows[0]]):
            with self.assertRaises(ValueError):
                report.groups(invalid, tasks)

    def test_behavior_gates_and_counts(self):
        self.assertFalse(bench.perfect(None))
        self.assertFalse(bench.perfect(dict(L0=False, L1=False)))
        counts = bench.cases("p00_calib")
        self.assertEqual([len(counts[k]) for k in ("L2","L3","L4","extra")], [34, 10000, 483, 30])
        full = dict(L0=True, L1=True, L2=[1,1], L3=[1,1], L4=[1,1], extra=[2,2])
        self.assertTrue(bench.perfect(full))
        for key, bad in (("L2", [0,0]), ("extra", None), ("extra", [1,2])):
            self.assertFalse(bench.perfect({**full, key: bad}))

    def test_scorer_ignores_loop_declarations_and_prototypes(self):
        from structural import structural_score
        old = "int f(int n);\nint f(int n)\n{\n int i;\n for (i = 0; i < n; ++i) n--;\n return n;\n}\n"
        new = "static int f(int n)\n{\n for (int i = 0; i < n; ++i) n--;\n return n;\n}\n"
        with tempfile.TemporaryDirectory() as tmp:
            a, b = Path(tmp) / "a.c", Path(tmp) / "b.c"
            a.write_text(old)
            b.write_text(new)
            self.assertGreater(structural_score(a, b)["dataflow"], .999)
            self.assertGreater(structural_score(a, b)["type"], .999)
            self.assertGreater(structural_score(a, b)["score"], structural_score(a, b, version="raw")["score"] + .03)

    def test_normalize_keeps_function_pointers_and_bodies(self):
        from normalize import normalize
        for text in (b"int (*cb)(int);", b"struct s { int (*step)(int); };", b"typedef int (*fn)(int);",
                     b"void f(void) { int a[2] = {0}; for (a[0] = 1; a[0]; ) {} }"):
            self.assertEqual(normalize(text), text)
        self.assertEqual(normalize(b"int f(int);\nchar *g(void);\n").strip(), b"")

    def test_floor_sits_between_zero_and_scores(self):
        floor = bench.read("results/floor.json")
        self.assertEqual({len(v) for v in floor.values()}, {9})
        self.assertAlmostEqual(report.above_floor("p00_calib/B0/ida", 1.0, report.floors()), 1)

if __name__ == "__main__":
    unittest.main()
