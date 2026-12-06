#!/usr/bin/env bash
# Build zlib as a shared library plus its test drivers, from a given source tree.
# Usage: zlib_build.sh <src_dir> <out_dir> <opt: O0|O2> [extra cflags]
# Linux pilot only. The Windows build (MSVC, clang-cl, PDB) lives in windows/.
set -euo pipefail
SRC=$(realpath "$1"); mkdir -p "$2"; OUT=$(realpath "$2"); OPT=$3; EXTRA=${4:-}
CC=${CC:-clang}
mkdir -p "$OUT"
LIBSRC="adler32 compress crc32 deflate gzclose gzlib gzread gzwrite infback inffast inflate inftrees trees uncompr zutil"
CFLAGS="-$OPT -g -fPIC -D_LARGEFILE64_SOURCE=1 -DHAVE_HIDDEN -w $EXTRA"
objs=()
for f in $LIBSRC; do
  $CC $CFLAGS -I"$SRC" -I"$SRC/compat" -c "$SRC/$f.c" -o "$OUT/$f.o"
  objs+=("$OUT/$f.o")
done
$CC -shared -Wl,-soname,libz.so.1 -Wl,--version-script,"$SRC/zlib.map" -o "$OUT/libz.so" "${objs[@]}" $EXTRA
# Drivers load libz.so.1 at run time; without it they silently use the system zlib.
ln -sf libz.so "$OUT/libz.so.1"
# Test drivers link against the shared library so a swapped function is exercised.
for t in example minigzip; do
  $CC -$OPT -g -w -I"$SRC" "$SRC/test/$t.c" -o "$OUT/$t" -L"$OUT" -lz -Wl,-rpath,"$OUT" $EXTRA
done
# infcover calls the internal inflate_table, so it links the objects directly.
$CC -$OPT -g -w -I"$SRC" "$SRC/test/infcover.c" -o "$OUT/infcover" "${objs[@]}" $EXTRA
