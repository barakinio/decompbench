#!/usr/bin/env python3
"""Fetch a project's source at its pinned commit into third_party/<name>.

Like setup.sh does for zlib: a shallow fetch of exactly one commit, checked out with LF
line endings whatever core.autocrlf says, because the answer key holds byte offsets.

Usage: fetch.py <project>
"""
import os
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import projects  # noqa: E402


def git(*args, cwd=None):
    subprocess.run(["git", "-c", "core.autocrlf=false", *args], cwd=cwd, check=True)


def main():
    proj = projects.load(sys.argv[1])
    if not os.path.isdir(os.path.join(proj.src, ".git")):
        git("init", "-q", proj.src)
        git("config", "core.autocrlf", "false", cwd=proj.src)
    head = subprocess.run(["git", "-C", proj.src, "rev-parse", "HEAD"], capture_output=True,
                          text=True).stdout.strip()
    if head != proj.commit:
        git("fetch", "-q", "--depth", "1", proj.repo, proj.commit, cwd=proj.src)
        git("checkout", "-q", "FETCH_HEAD", cwd=proj.src)
    head = subprocess.run(["git", "-C", proj.src, "rev-parse", "HEAD"], capture_output=True,
                          text=True, check=True).stdout.strip()
    if head != proj.commit:
        sys.exit(f"{proj.name}: checked out {head}, expected {proj.commit}")
    crlf = [f for f in proj.lib_sources if b"\r" in open(proj.path(f), "rb").read()]
    if crlf:
        sys.exit(f"{proj.name}: CR bytes in {crlf[:5]}")
    proj.generate()
    print(f"{proj.name}: {proj.src} at {head}" + (f" ({proj.tag})" if proj.tag else ""))


if __name__ == "__main__":
    main()
