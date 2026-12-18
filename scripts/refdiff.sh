#!/bin/bash
# refdiff.sh [-m|-i|-v] VENDOR OURS SYMBOL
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
# -v: sorted multiset of virtual-call vtable offsets (`lw t9,N(reg)` with a
#     non-gp base). Catches a call through the wrong slot (NK2Dialog::exec
#     called sysShow where the vendor calls showMaximized). Member-function
#     pointer calls and C function-pointer tables show up here too.
# Exit status is diff's.
M=0; [ "$1" = -m ] && { M=1; shift; }
[ "$1" = -i ] && { M=2; shift; }
[ "$1" = -v ] && { M=3; shift; }
[ $# -eq 3 ] || { echo "usage: $0 [-m|-i|-v] VENDOR OURS SYMBOL" >&2; exit 2; }
D="$(dirname "$0")/mipsdis.py"
imms() {
  python3 "$D" "$1" "$2" | awk '{print $2, $3}' \
    | sed -nE -e 's/^li (a[0-3]),(-?(0x)?[0-9a-f]+)$/\1 \2/p' \
              -e 's/^move (a[0-3]),zero$/\1 0/p' \
              -e 's/^addiu (a[0-3]),zero,(-?[0-9]+)$/\1 \2/p' \
              -e 's/^lui (a[0-3]),((0x)?[0-9a-f]+)$/\1 hi:\2/p' | sort
}
vcalls() {
  # lw R,N(base) where base was last written by "lw base,0(x)" (a vptr load,
  # linear scan) and R is the target of a jalr or of "move t9,R"
  python3 "$D" "$1" "$2" | python3 -c '
import sys,re
ins=[l.split()[1:3] for l in sys.stdin if len(l.split())>=3]
jr={a[1] for a in ins if a[0]=="jalr" or (a[0]=="jr" and a[1]!="ra")}
jr|={a[1].split(",")[1] for a in ins if a[0]=="move" and a[1].startswith("t9,")}
vp=set()
for op,arg in ins:
    m=re.match(r"(\w+),(\d+)\((\w+)\)$",arg)
    if op=="lw" and m and m.group(1) in jr and m.group(3) in vp:
        print(m.group(2))
    d=arg.split(",")[0]
    if op in ("sw","sh","sb","jalr","jr","b") or op.startswith("b"):
        continue
    if op=="lw" and m and m.group(2)=="0" and m.group(3) not in ("gp","sp","s8"):
        vp.add(d)
    else:
        vp.discard(d)' | sort -n
}
[ $M = 3 ] && { diff <(vcalls "$1" "$3") <(vcalls "$2" "$3"); exit; }
[ $M = 2 ] && { diff <(imms "$1" "$3") <(imms "$2" "$3"); exit; }
refs() {
  python3 "$D" "$1" "$2" | grep -o "; G .*\|= 0x[0-9a-f]* '.*" \
    | sed -e "s/^= 0x[0-9a-f]* /S /" -e "s/^; //" -e 's/ *$//' \
    | if [ $M = 1 ]; then grep -v "qvaluelist.h\|shared_null\|deleteSelf\|makeSharedNull" | sort; else cat; fi
}
diff <(refs "$1" "$3") <(refs "$2" "$3")
