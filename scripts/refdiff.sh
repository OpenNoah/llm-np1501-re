#!/bin/bash
# refdiff.sh [-m|-i] VENDOR OURS SYMBOL
# Diff the GOT and string references of one function, in address order
# (default) or as a sorted multiset (-m). Uses mipsdis.py (needs
# mipsel-linux-objdump on PATH, or OBJDUMP).
#   order diff:    calls/strings moved   -> block layout OR statement order
#   multiset diff: calls/strings differ  -> a real source difference
#                  (or template inlining: QMap/QValueList detach/copy)
# QString refcount noise (shared_null, deleteSelf, makeSharedNull) and the
# __FILE__ path of qvaluelist.h are dropped in -m mode; local (L) GOT
# entries are dropped in both.
# -i: sorted multiset of immediate ARGUMENT loads (li/move zero/addiu zero
#     into a0-a3). Catches literal-argument differences (an enum such as
#     Config::File vs Config::User, a flag, a default) that the reference
#     multiset cannot see. Delay-slot and regalloc moves make it noisy
#     only when a constant is first built in another register.
# Exit status is diff's.
M=0; [ "$1" = -m ] && { M=1; shift; }
[ "$1" = -i ] && { M=2; shift; }
[ $# -eq 3 ] || { echo "usage: $0 [-m|-i] VENDOR OURS SYMBOL" >&2; exit 2; }
D="$(dirname "$0")/mipsdis.py"
imms() {
  python3 "$D" "$1" "$2" | awk '{print $2, $3}' \
    | sed -nE -e 's/^li (a[0-3]),(-?(0x)?[0-9a-f]+)$/\1 \2/p' \
              -e 's/^move (a[0-3]),zero$/\1 0/p' \
              -e 's/^addiu (a[0-3]),zero,(-?[0-9]+)$/\1 \2/p' | sort
}
[ $M = 2 ] && { diff <(imms "$1" "$3") <(imms "$2" "$3"); exit; }
refs() {
  python3 "$D" "$1" "$2" | grep -o "; G .*\|= 0x[0-9a-f]* '.*" \
    | sed -e "s/^= 0x[0-9a-f]* /S /" -e "s/^; //" -e 's/ *$//' \
    | if [ $M = 1 ]; then grep -v "qvaluelist.h\|shared_null\|deleteSelf\|makeSharedNull" | sort; else cat; fi
}
diff <(refs "$1" "$3") <(refs "$2" "$3")
