#!/bin/bash
# qt-iterate.sh — rebuild libqte + produce vendor-diff reports (one round).
# Usage: qt-iterate.sh [round-label]
set -eu
WS="$(cd "$(dirname "$0")/../.." && pwd)"
QT="$WS/qt-2.3.10"
V="$WS/np1501/fullrootfs/opt/qt-2.3.10/lib/libqte.so.2.3.10"
L="$QT/lib/libqte.so.2.3.10"
RF="$WS/np1501/fullrootfs"
LE="$WS/build/qt-linkenv"
REPORTS="$WS/np1501/re/reports"
ROUND="${1:-$(date +%H%M%S)}"
mkdir -p "$REPORTS"

export QTDIR="$QT"
export PATH="$WS/mipseltools-gcc412-lnx26/bin:$PATH"

echo "== rebuild src =="
make -C "$QT/src" SYSCONF_LFLAGS="-B$LE -L$LE -L$RF/usr/lib -L$RF/lib" -j20 \
    > "$REPORTS/round-$ROUND-build.log" 2>&1 || {
    echo "BUILD FAILED — tail:"; tail -25 "$REPORTS/round-$ROUND-build.log"; exit 1; }

echo "== link check =="
ls -la "$L"
readelf -d "$L" | grep NEEDED

echo "== reports =="
python3 "$WS/np1501/scripts/compare-symbols.py" "$V" "$L" > "$REPORTS/round-$ROUND-symbols.txt"
python3 "$WS/np1501/scripts/map-symbols.py" "$V" "$L" "$QT/src" > "$REPORTS/round-$ROUND-map.txt" \
    && mv "$QT/src/../symmap-detail.txt" "$REPORTS/round-$ROUND-detail.txt" 2>/dev/null || true
python3 "$WS/np1501/scripts/compare-sections.py" "$V" "$L" > "$REPORTS/round-$ROUND-sections.txt"
head -3 "$REPORTS/round-$ROUND-symbols.txt"
echo "reports in $REPORTS/round-$ROUND-*"
