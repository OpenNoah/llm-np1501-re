#!/bin/bash
# gut-round1a.sh — replace dead-class .cpp files with comment-only TUs.
# Idempotent; originals recoverable from git (qt-2.3.10 @ eb19551).
set -eu
SRC="$(cd "$(dirname "$0")/../../qt-2.3.10/src" && pwd)"
FILES="
dialogs/qfiledialog.cpp dialogs/qwizard.cpp dialogs/qprogressdialog.cpp
dialogs/qfontdialog.cpp dialogs/qprintdialog.cpp dialogs/qinputdialog.cpp
workspace/qworkspace.cpp
kernel/qpsprinter.cpp kernel/qurloperator.cpp kernel/qnetworkprotocol.cpp
kernel/qurlinfo.cpp kernel/qlocalfs.cpp kernel/qsizegrip.cpp kernel/qsemimodal.cpp
kernel/qpicture.cpp kernel/qdropsite.cpp kernel/qdnd_qws.cpp
kernel/qfontfactorybdf_qws.cpp
kernel/qwswindowsdecoration_qws.cpp kernel/qwsbeosdecoration_qws.cpp
kernel/qwskdedecoration_qws.cpp kernel/qwskde2decoration_qws.cpp
network/qftp.cpp
widgets/qdial.cpp widgets/qsplitter.cpp widgets/qeffects.cpp
widgets/qsgistyle.cpp widgets/qplatinumstyle.cpp widgets/qmotifstyle.cpp
widgets/qmotifplusstyle.cpp widgets/qinterlacestyle.cpp widgets/qcdestyle.cpp
"
MARK="np1501-vendor-trim-round1a"
for f in $FILES; do
    p="$SRC/$f"
    [ -f "$p" ] || { echo "MISSING $f"; continue; }
    if head -3 "$p" | grep -q "$MARK"; then echo "skip(gutted) $f"; continue; fi
    base=$(basename "$f")
    {
      echo "/* $MARK: implementation removed to match vendor libqte.so"
      echo "   ($base — dead classes absent from vendor binary; see"
      echo "    np1501/re/libqte-trim-map.md). Original content: git history"
      echo "    of qt-2.3.10 (commit eb19551). */"
    } > "$p"
    echo "gutted $f"
done
