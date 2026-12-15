#!/bin/sh
# Differential run of the librecorder harness: vendor vs reconstructed library.
# Usage: run-diff.sh <vendor.so.1> <ours.so.1> <workdir>
# Needs the NP1501 MIPS toolchain (mipsel-linux-gcc) and qemu-mipsel (user mode).
set -u
VENDOR=$1; OURS=$2; W=$3
HERE=$(cd "$(dirname "$0")" && pwd)
# Toolchain prefix and the tree Qt lib dir (libqte + the vendor libfreetype) are taken from the
# workspace layout; override with TC and QTLIBS.
TC=${TC:-$HERE/../../../mipseltools-gcc412-lnx26}
QTLIBS=${QTLIBS:-$HERE/../../../qt-2.3.10/lib}
LIBS=$QTLIBS:$TC/mipsel-linux/lib:$TC/lib
QEMU="qemu-mipsel -strace -L $TC -E LD_LIBRARY_PATH=$LIBS -E LD_PRELOAD=$QTLIBS/libfreetype.so.6"
mkdir -p "$W/harness" "$W/vendor" "$W/ours"
$TC/bin/mipsel-linux-gcc -O0 -w -o "$W/harness/harness" "$HERE/harness.c" -ldl -lpthread || exit 1
cp "$VENDOR" "$W/vendor/librecorder.so.1"
cp "$OURS" "$W/ours/librecorder.so.1"
for scn in wavfile mixer statfs opendsp playfile playmem rec seek; do
  for side in vendor ours; do
    rm -rf "$W/$side/run-$scn"; mkdir -p "$W/$side/run-$scn"
    (cd "$W/$side/run-$scn" && timeout 60 $QEMU "$W/harness/harness" "$W/$side/librecorder.so.1" "$scn" "$W/$side/run-$scn" > "$W/$side/out-$scn.txt" 2> "$W/$side/strace-$scn.txt")
  done
  if diff -q "$W/vendor/out-$scn.txt" "$W/ours/out-$scn.txt" >/dev/null; then echo "[$scn] stdout IDENTICAL ($(wc -l < "$W/vendor/out-$scn.txt") lines)"; else echo "[$scn] stdout DIFFERS"; diff "$W/vendor/out-$scn.txt" "$W/ours/out-$scn.txt" | head -20; fi
done
