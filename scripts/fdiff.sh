#!/bin/bash
# fdiff.sh VENDOR_ELF OUR_ELF SYMBOL — normalised instruction diff of one function.
# Exit 0 + "IDENTICAL (normalised)", 1 with the diff, 3 if either ELF lacks the symbol.
D="$(dirname "$0")/mipsdis.py"
command -v "${OBJDUMP:-mipsel-linux-objdump}" >/dev/null \
  || { echo "fdiff: ${OBJDUMP:-mipsel-linux-objdump} not found (set PATH or OBJDUMP)"; exit 4; }
for e in "$1" "$2"; do
  readelf -W --dyn-syms "$e" | awk -v s="$3" '$8==s && $7!="UND"{f=1} END{exit !f}' \
    || { echo "MISSING symbol $3 in $e"; exit 3; }
done
norm() {
  python3 $D "$1" "$2" | sed 1,3d | python3 -c '
import sys,re
lines=[l.rstrip("\n") for l in sys.stdin]
base=None
for l in lines:
    m=re.match(r"([0-9a-f]+): (\S+)\s+(\S*)\s*(;.*)?$",l)
    if not m: continue
    a=int(m.group(1),16); base=base if base is not None else a
    op,args,note=m.group(2),m.group(3),(m.group(4) or "")
    args=re.sub(r"\b([0-9a-f]{4,}) <[^>]*\+0x([0-9a-f]+)>", lambda x:"+"+x.group(2), args)
    args=re.sub(r"-?\d+\(gp\)","GOT",args)
    note=re.sub(r"L 0x[0-9a-f]+( \.\w+)?","L",note); note=re.sub(r"= 0x[0-9a-f]+ ","= ",note)
    if note.startswith("; = ") and op=="addiu": args=re.sub(r",-?\d+$",",IMM",args)
    print(op,args,note)
'
}
diff <(norm "$1" "$3") <(norm "$2" "$3") && echo "IDENTICAL (normalised): $3"
