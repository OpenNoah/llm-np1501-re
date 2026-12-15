#!/bin/sh
# Differential run of the libmadplayer harness: vendor vs reconstructed library.
# Usage: run-diff.sh <vendor.so> <ours.so> <workdir> <input.mp3>
# Needs the NP1501 MIPS toolchain (mipsel-linux-gcc) and qemu-mipsel (user mode).
# Playback threads are not exercised (qemu-user cannot clone); see harness.c.
# Compared per scenario: stdout, exit status, stderr (process IDs masked), and every
# file the run wrote (WAVE output, the fake /dev/dsp PCM).
set -u
VENDOR=$1; OURS=$2; W=$3; MP3=$4
HERE=$(cd "$(dirname "$0")" && pwd)
TC=${TC:-$HERE/../../../mipseltools-gcc412-lnx26}
LIBS=$TC/mipsel-linux/lib:$TC/lib
QEMU="qemu-mipsel -L $TC -E LD_LIBRARY_PATH=$LIBS"
mkdir -p "$W/harness" "$W/vendor" "$W/ours"
$TC/bin/mipsel-linux-gcc -O0 -w -o "$W/harness/harness" "$HERE/harness.c" -ldl -lpthread || exit 1
cp "$VENDOR" "$W/vendor/libmadplayer.so"
cp "$OURS" "$W/ours/libmadplayer.so"
status=0
for scn in wrapper tags decode seek buf; do
  for side in vendor ours; do
    rm -rf "$W/$side/run-$scn"; mkdir -p "$W/$side/run-$scn"
    (cd "$W/$side/run-$scn" && ulimit -c 0; timeout 300 $QEMU "$W/harness/harness" "$W/$side/libmadplayer.so" "$scn" "$W/$side/run-$scn" "$MP3" > "$W/$side/out-$scn.txt" 2> "$W/$side/err-$scn.txt")
    echo "$?" > "$W/$side/rc-$scn.txt"
    sed 's/[0-9]\{4,\}/PID/g' "$W/$side/err-$scn.txt" > "$W/$side/errn-$scn.txt"
  done
  if diff -q "$W/vendor/out-$scn.txt" "$W/ours/out-$scn.txt" >/dev/null; then
    echo "[$scn] stdout IDENTICAL ($(wc -l < "$W/vendor/out-$scn.txt") lines)"
  else
    echo "[$scn] stdout DIFFERS"; status=1
    diff "$W/vendor/out-$scn.txt" "$W/ours/out-$scn.txt" | head -20
  fi
  diff -q "$W/vendor/rc-$scn.txt" "$W/ours/rc-$scn.txt" >/dev/null || { echo "[$scn] exit status differs"; status=1; }
  diff -q "$W/vendor/errn-$scn.txt" "$W/ours/errn-$scn.txt" >/dev/null || { echo "[$scn] stderr differs (PIDs masked)"; status=1; }
  for f in "$W/vendor/run-$scn"/*; do
    [ -f "$f" ] || continue
    b=$(basename "$f")
    if cmp -s "$f" "$W/ours/run-$scn/$b"; then
      echo "[$scn] $b IDENTICAL ($(wc -c < "$f") bytes)"
    else
      echo "[$scn] $b DIFFERS"; status=1
    fi
  done
done
exit $status
