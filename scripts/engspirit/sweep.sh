#!/bin/bash
# sweep.sh OUT [OURS]: fdiff (FD_STRICT=1 FD_DATA=1) every strong (T) symbol
# defined in both our engspirit and the vendor's; writes "<difflines> <sym>"
# sorted to OUT and prints the identical count.
# Needs the MIPS toolchain on PATH. OURS defaults to the engspirit build dir.
# P=<n> sets the fdiff parallelism (default 8).
H="$(cd "$(dirname "$0")/../../.." && pwd)"
OURS=${2:-$H/opie-vendor/noah-apps/engspirit/engspirit}
V=$H/np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/engspirit
FD=$H/np1501/scripts/fdiff.sh
T=$(mktemp -d)
nm --defined-only "$OURS" | awk '$2=="T"{print $3}' | sort -u > $T/ours
nm -D --defined-only "$V" | awk '$2=="T"{print $3}' | sort -u > $T/vend
comm -12 $T/ours $T/vend | grep -v '^_init$\|^_fini$\|^_ftext$\|^__libc_csu' > $T/both
xargs -P${P:-8} -I{} sh -c 'n=$(FD_STRICT=1 FD_DATA=1 bash '"$FD"' '"$V"' '"$OURS"' {} 2>&1 | grep -c "^[<>]"); echo "$n {}"' < $T/both | sort -n > "$1"
echo "identical: $(grep -c '^0 ' "$1") / $(wc -l < "$1")"
rm -rf $T
