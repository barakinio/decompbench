#!/usr/bin/env bash
# Run zlib's own tests against a build directory. Exit 0 only if every test passes.
# Test data is generated with a fixed seed so every run sees the same inputs.
# Usage: zlib_test.sh <build_dir>
set -uo pipefail
B=$1
T=$(mktemp -d)
trap 'rm -rf "$T"' EXIT
cd "$T"
fail=0
timeout 10 "$B/example" >/dev/null 2>&1 || fail=1
timeout 10 "$B/infcover" >/dev/null 2>&1 || fail=1
python3 - <<'EOF'
import random
random.seed(1)
open("rnd.bin", "wb").write(bytes(random.getrandbits(8) for _ in range(200000)))
open("text.txt", "w").write("\n".join(str(i) for i in range(1, 50001)) + "\n")
words = ["deflate", "inflate", "window", "huffman", "literal", "distance", "match", "block"]
open("words.txt", "w").write(" ".join(random.choice(words) for _ in range(60000)))
EOF
for f in rnd.bin text.txt words.txt; do
  for lvl in -1 -6 -9; do
    cp "$f" in.dat
    timeout 10 "$B/minigzip" $lvl in.dat >/dev/null 2>&1 || { fail=1; rm -f in.dat*; continue; }
    timeout 10 "$B/minigzip" -d in.dat.gz >/dev/null 2>&1 || { fail=1; rm -f in.dat*; continue; }
    cmp -s in.dat "$f" || fail=1
    rm -f in.dat in.dat.gz
  done
done
exit $fail
