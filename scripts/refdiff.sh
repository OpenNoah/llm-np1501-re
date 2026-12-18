#!/bin/bash
# refdiff.sh [-m] VENDOR OURS SYMBOL
# Diff the GOT and string references of one function, in address order
# (default) or as a sorted multiset (-m). Uses mipsdis.py (needs
# mipsel-linux-objdump on PATH, or OBJDUMP).
#   order diff:    calls/strings moved   -> block layout OR statement order
#   multiset diff: calls/strings differ  -> a real source difference
#                  (or template inlining: QMap/QValueList detach/copy)
# QString refcount noise (shared_null, deleteSelf, makeSharedNull) and the
# __FILE__ path of qvaluelist.h are dropped in -m mode; local (L) GOT
# entries are dropped in both. Exit status is diff's.
M=0; [ "$1" = -m ] && { M=1; shift; }
[ $# -eq 3 ] || { echo "usage: $0 [-m] VENDOR OURS SYMBOL" >&2; exit 2; }
D="$(dirname "$0")/mipsdis.py"
refs() {
  python3 "$D" "$1" "$2" | grep -o "; G .*\|= 0x[0-9a-f]* '.*" \
    | sed -e "s/^= 0x[0-9a-f]* /S /" -e "s/^; //" -e 's/ *$//' \
    | if [ $M = 1 ]; then grep -v "qvaluelist.h\|shared_null\|deleteSelf\|makeSharedNull" | sort; else cat; fi
}
diff <(refs "$1" "$3") <(refs "$2" "$3")
