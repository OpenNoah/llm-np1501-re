#!/bin/bash
# qt-iterate-mt.sh — rebuild libqte-mt + produce vendor-diff reports (one round).
# Usage: qt-iterate-mt.sh [--build] [round-label]
# libqte-mt is built from the main qt-2.3.10 tree by its build-mt.sh (objects in
# build/qt-2.3.10-mt, the library copied to qt-2.3.10/lib); --build runs it.
set -eu
WS="$(cd "$(dirname "$0")/../.." && pwd)"
QT="$WS/qt-2.3.10"
MT="$WS/build/qt-2.3.10-mt"
V="$WS/np1501/fullrootfs/mnt/ProgFS/qt-2.3.10/lib/libqte-mt.so.2.3.10"
L="$QT/lib/libqte-mt.so.2.3.10"
RF="$WS/np1501/fullrootfs"
LE="$WS/build/qt-linkenv"
REPORTS="$WS/np1501/re/reports"
ROUND="${1:-$(date +%H%M%S)}"
mkdir -p "$REPORTS"

export QTDIR="$QT"
export PATH="$WS/mipseltools-gcc412-lnx26/bin:$PATH"

if [ "${1:-}" = "--build" ]; then
    shift
    ROUND="${1:-$(date +%H%M%S)}"
    echo "== rebuild src (MT pass) =="
    "$QT/build-mt.sh" \
        SYSCONF_LFLAGS="-B$LE -L$LE -L$RF/usr/lib -L$RF/lib" \
        -j20 > "$REPORTS/round-$ROUND-mt-build.log" 2>&1 || {
        echo "BUILD FAILED — tail:"; tail -25 "$REPORTS/round-$ROUND-mt-build.log"; exit 1; }
fi

echo "== link check =="
ls -la "$L"
readelf -d "$L" | grep NEEDED

echo "== reports =="
cd "$REPORTS"
python3 "$WS/np1501/scripts/compare-symbols.py" "$V" "$L" > "$REPORTS/round-$ROUND-mt-symbols.txt"
python3 "$WS/np1501/scripts/map-symbols.py" "$V" "$L" "$MT/src" > "$REPORTS/round-$ROUND-mt-map.txt" \
    && mv "$REPORTS/symmap-detail.txt" "$REPORTS/round-$ROUND-mt-detail.txt" 2>/dev/null || true
python3 "$WS/np1501/scripts/compare-sections.py" "$V" "$L" > "$REPORTS/round-$ROUND-mt-sections.txt" 2>/dev/null || true
echo
tail -3 "$REPORTS/round-$ROUND-mt-map.txt" 2>/dev/null || true
echo "reports in $REPORTS/round-$ROUND-mt-*"
