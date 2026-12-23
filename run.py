"""Run a user-supplied, one-shot stdin/stdout model adapter from a prompt export."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess

ROOT = Path(__file__).resolve().parent


def digest(data):
    return hashlib.sha256(data).hexdigest()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--repeat", type=int, default=3, choices=(1, 2, 3))
    parser.add_argument("--timeout", type=int, default=1800)
    parser.add_argument("command", nargs=argparse.REMAINDER)
    args = parser.parse_args()
    cmd = args.command
    if cmd[:1] == ["--"]:
        cmd = cmd[1:]
    if not cmd or not (ROOT / "export.json").exists():
        parser.error("Run from the exported folder with -- followed by your adapter command")
    tasks = json.loads((ROOT / "export.json").read_bytes())
    for key, expected in tasks.items():
        prompt = (ROOT / "prompts" / (key + ".md")).read_bytes()
        if digest(prompt) != expected:
            raise SystemExit(f"Modified prompt {key}")
        folder = ROOT / "answers" / key
        folder.mkdir(parents=True, exist_ok=True)
        for rep in range(args.repeat):
            out = folder / f"rep{rep}.md"
            if out.exists():
                continue
            print(f"{key} attempt {rep + 1}", flush=True)
            result = subprocess.run(cmd, input=prompt, stdout=subprocess.PIPE,
                                    check=True, timeout=args.timeout, cwd=ROOT)
            result.stdout.decode("utf-8")
            tmp = out.with_suffix(".tmp")
            tmp.write_bytes(result.stdout)
            tmp.replace(out)


if __name__ == "__main__":
    main()
