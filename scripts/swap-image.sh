#!/bin/sh
# Build a rootfs image in which some vendor files are replaced by tree builds.
#
#   swap-image.sh <base.img> <out.img> <host-file>:<image-path> [...]
#
# The base image is copied (reflink where possible), each host file is written over the
# image path with debugfs (no mount, no root), the mode is set to 0755 (every file replaced
# here is an executable or a library), and e2fsck -fn checks the result. The base is never written.
#
# Example (qpe + libqpe from the tree):
#   swap-image.sh np1501-rootfs-custom.img np1501-rootfs-treelib.img \
#       opie-vendor/lib/libqpe.so.1.5.0:/opt/QtPalmtop/lib/libqpe.so.1.5.0
set -eu
DEBUGFS=${DEBUGFS:-/sbin/debugfs}
E2FSCK=${E2FSCK:-/sbin/e2fsck}
base=$1; out=$2; shift 2
[ -f "$base" ] || { echo "no base image: $base" >&2; exit 1; }
cp --reflink=auto "$base" "$out"
for pair in "$@"; do
    src=${pair%%:*}; dst=${pair#*:}
    [ -f "$src" ] || { echo "no host file: $src" >&2; exit 1; }
    "$DEBUGFS" -w -R "rm $dst" "$out" >/dev/null 2>&1 || true
    "$DEBUGFS" -w -R "write $src $dst" "$out" >/dev/null
    "$DEBUGFS" -w -R "sif $dst mode 0100755" "$out" >/dev/null
    echo "replaced $dst  ($(stat -c %s "$src") bytes)"
done
"$E2FSCK" -fn "$out" 2>&1 | tail -n 1
