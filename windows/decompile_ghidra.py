#!/usr/bin/env python3
"""Decompile a project's stripped DLL for one config with Ghidra headless.

Imports work/win/<project>/<config>/stripped/<dll> (the only file there) into a
throw-away project, turns off the PDB analyzers (ghidra/DisablePdb.java), runs Ghidra's
default auto-analysis, and decompiles each function at the answer key's addresses
(ghidra/ExportDecomp.java). Only addresses come from the answer key.

Writes work/win/<project>/<config>/dec-ghidra.json (same format as the Linux dec-angr-*.json),
dec-ghidra.meta.json (Ghidra version, every analysis option) and dec-ghidra.log; with
--no-function-id (Function ID turned off too), dec-ghidra-nofid.* instead.

Usage: decompile_ghidra.py <project> <config> [--timeout 60] [--no-function-id]
Environment: GHIDRA_HOME (default C:\\tools\\ghidra_12.2_PUBLIC), JAVA_HOME (default: the
newest Temurin JDK 25+ under C:\\Program Files\\Eclipse Adoptium; Ghidra 12.2 needs Java 25).
"""
import argparse
import glob
import json
import os
import re
import subprocess
import sys
import tempfile
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import projects  # noqa: E402
import toolchain as tc  # noqa: E402

GHIDRA = os.environ.get("GHIDRA_HOME", r"C:\tools\ghidra_12.2_PUBLIC")


def java_home():
    """JAVA_HOME if set, else the newest Temurin JDK. Ghidra 12.2 needs Java 25+."""
    if os.environ.get("JAVA_HOME"):
        return os.environ["JAVA_HOME"].rstrip("\\/")
    found = sorted(glob.glob(r"C:\Program Files\Eclipse Adoptium\jdk-2[5-9]*"))
    if not found:
        sys.exit("JAVA_HOME not set and no Temurin JDK 25+ found")
    return found[-1]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("project", choices=projects.NAMES)
    ap.add_argument("config", choices=tc.CONFIGS)
    ap.add_argument("--timeout", type=int, default=60, help="per-function decompile limit")
    ap.add_argument("--no-function-id", action="store_true",
                    help="also turn off Function ID; writes dec-ghidra-nofid.*")
    ap.add_argument("--suffix", default="",
                    help="appended to the output names, e.g. -run2 (repeatability runs)")
    a = ap.parse_args()
    tag = ("ghidra-nofid" if a.no_function_id else "ghidra") + a.suffix
    project = projects.load(a.project)
    bdir = project.work(a.config)
    sdir = os.path.join(bdir, "stripped")
    if sorted(os.listdir(sdir)) != [project.dll]:
        sys.exit(f"{sdir} must hold only {project.dll} (run strip_pe.py)")
    out = os.path.join(bdir, f"dec-{tag}.json")
    jh = java_home()
    t0 = time.time()
    with tempfile.TemporaryDirectory(prefix="ghidra-") as tmp:
        proj = os.path.join(tmp, "project")
        os.makedirs(proj)
        # Fresh Ghidra user settings and cache for every run. Ghidra otherwise shares
        # %APPDATA%\ghidra\<version> with any other install of the same version, including
        # the JDK it remembers (java_home.save) and preferences, so a run would depend on
        # whatever else was done on the machine.
        env = dict(os.environ, JAVA_HOME=jh, APPDATA=os.path.join(tmp, "appdata"),
                   LOCALAPPDATA=os.path.join(tmp, "localappdata"))
        os.makedirs(env["APPDATA"])
        os.makedirs(env["LOCALAPPDATA"])
        cmd = [os.path.join(GHIDRA, "support", "analyzeHeadless.bat"), proj, "p",
               "-import", os.path.join(sdir, project.dll),
               "-scriptPath", os.path.join(HERE, "ghidra"),
               "-preScript", "DisablePdb.java",
               *(["-preScript", "DisableFunctionId.java"] if a.no_function_id else []),
               "-postScript", "ExportDecomp.java", os.path.join(bdir, "funcmap.json"), out,
               str(a.timeout),
               "-deleteProject"]
        if os.path.exists(out):
            os.remove(out)
        try:
            # stdin closed: on error analyzeHeadless.bat ends with "pause", which would
            # otherwise wait for a key forever.
            p = subprocess.run(cmd, env=env, capture_output=True, text=True, encoding="utf-8",
                               errors="replace", stdin=subprocess.DEVNULL, timeout=3600)
        except subprocess.TimeoutExpired as e:
            sys.exit(f"Ghidra run timed out after {e.timeout}s")
    log = p.stdout + p.stderr
    with open(os.path.join(bdir, f"dec-{tag}.log"), "w", encoding="utf-8") as fh:
        fh.write(log)
    disabled = [d.replace("(GhidraScript)", "").strip()
                for d in re.findall(r"decompbench: disabled analyzer: (.*)", log)]
    if p.returncode != 0 or not os.path.exists(out) or not disabled:
        print(log[-3000:])
        sys.exit(f"Ghidra run failed (exit {p.returncode}); log in {bdir}\\dec-{tag}.log")
    with open(out, encoding="utf-8") as fh:
        dec = json.load(fh)
    # Ghidra on Windows ends lines with CRLF; store LF so output is the same on every OS.
    for v in dec.values():
        if v["code"]:
            v["code"] = v["code"].replace("\r\n", "\n")
    with open(out, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(dec, fh, indent=1)
    with open(os.path.join(bdir, f"dec-{tag}.meta.json"), encoding="utf-8") as fh:
        meta = json.load(fh)
    # The JDK Ghidra actually ran on must be the one requested.
    want = os.path.basename(jh)
    if not want.startswith("jdk-" + meta["java_version"].split(".")[0]):
        sys.exit(f"Ghidra ran on Java {meta['java_version']}, not the requested {jh}")
    ok = sum(1 for v in dec.values() if v["code"])
    created = sum(1 for v in dec.values() if v.get("created_by_harness"))
    print(f"{tag} {project.name} {a.config}: decompiled {ok}/{len(dec)} functions | "
          f"{created} functions created by the harness at answer-key addresses | "
          f"Ghidra {meta['ghidra_version']} on Java {meta['java_version']} | "
          f"{time.time() - t0:.0f}s")
    print(f"  PDB analyzers disabled: {', '.join(disabled)}")


if __name__ == "__main__":
    main()
