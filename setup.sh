#!/usr/bin/env bash
# One-time setup for the Linux pilot (Linux or WSL). Pins zlib, installs Python packages,
# builds O0 and O2, maps functions, strips the binaries, and runs the stand-in decompiler.
# Usage: ./setup.sh
set -euo pipefail
cd "$(dirname "$0")"
ZLIB_COMMIT=a28e8d5acad59823917e4e556a87584a803ac15e

need() { command -v "$1" >/dev/null || { echo "missing: $1 ($2)"; exit 1; }; }
need clang "apt install clang lld llvm"
need llvm-strip "apt install llvm"
need python3 "apt install python3 python3-pip"

python3 -m pip install --quiet tree-sitter tree-sitter-c pyelftools rapidfuzz angr

if [ ! -d third_party/zlib ]; then
  mkdir -p third_party
  git init -q third_party/zlib
  git -C third_party/zlib fetch -q --depth 1 https://github.com/madler/zlib "$ZLIB_COMMIT"
  git -C third_party/zlib checkout -q FETCH_HEAD
fi

for o in O0 O2; do
  bash scripts/zlib_build.sh third_party/zlib "work/base-$o" "$o"
  python3 scripts/funcmap.py "work/base-$o/libz.so" third_party/zlib "work/funcmap-$o.json"
  llvm-strip --strip-all -o "work/base-$o/libz.stripped.so" "work/base-$o/libz.so"
  python3 scripts/decompile_angr.py "work/base-$o/libz.stripped.so" \
      "work/funcmap-$o.json" "work/dec-angr-$o.json" 90 > "work/dec-$o.log"
  python3 scripts/swap_eval.py "$o" "work/funcmap-$o.json" original
  python3 scripts/swap_eval.py "$o" "work/funcmap-$o.json" trap
done
echo "Setup done. Originals must pass on every function; see the lines above."
