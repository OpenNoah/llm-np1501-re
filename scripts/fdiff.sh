#!/bin/bash
# fdiff.sh VENDOR_ELF OUR_ELF SYMBOL — normalised instruction diff of one function.
# Exit 0 + "IDENTICAL (normalised)", 1 with the diff, 3 if either ELF lacks the symbol.
# FD_STRICT=1 (implies MIPSDIS_STRICT=1): for -O0 executables (engspirit); see
# the notes at the two uses.
[ "$FD_STRICT" = 1 ] && export MIPSDIS_STRICT=1
D="$(dirname "$0")/mipsdis.py"
command -v "${OBJDUMP:-mipsel-linux-objdump}" >/dev/null \
  || { echo "fdiff: ${OBJDUMP:-mipsel-linux-objdump} not found (set PATH or OBJDUMP)"; exit 4; }
# FD_ADDR1/FD_ADDR2 ("START STOP", hex): diff these address ranges in ELF 1/2 instead
# of looking SYMBOL up by name (for local symbols whose name occurs more than once,
# e.g. __static_initialization_and_destruction_0 in each unit); SYMBOL is then only
# a label.
[ -n "$FD_ADDR1" ] && [ -n "$FD_ADDR2" ] || for e in "$1" "$2"; do
  readelf -W -s "$e" | awk -v s="$3" '$8==s && $7!="UND"{f=1} END{exit !f}' \
    || { echo "MISSING symbol $3 in $e"; exit 3; }
done
norm() {
  export FDX_ELF="$1"
  # drop the gp set-up (lui gp / addiu gp,gp / addu gp,gp,t9; its constants differ
  # between binaries). mipsdis prints no header: a blind "sed 1,3d" here dropped
  # the first 3 instructions of every function, hiding all differences in short
  # leaf functions without a gp set-up (fixed 2026-12-20).
  # $2 unquoted: in address-range mode it is "START END", two arguments
  FDX_ELF="$1" python3 $D "$1" $2 | grep -Ev "^[0-9a-f]+: +(lui +gp,|addiu +gp,gp,|addu +gp,gp,t9)" | python3 -c '
import sys,re
lines=[l.rstrip("\n") for l in sys.stdin]
base=None
import os
dn=os.environ.get("FD_DATA")=="1"
page=set()
call=False
import subprocess
dyn=set(p.split()[-1] for p in subprocess.run(["readelf","-W","--dyn-syms",os.environ["FDX_ELF"]],capture_output=True,text=True).stdout.splitlines() if len(p.split())>=8)
_ad=[int(re.match(r"([0-9a-f]+):",l).group(1),16) for l in lines if re.match(r"[0-9a-f]+:",l)]
if not _ad:
    # no disassembly (bad range or symbol): never let an empty side compare equal
    print("EMPTY DISASSEMBLY"); sys.exit(1)
base=_ad[0]; last=_ad[-1]
for l in lines:
    # Branch and jump lines end in " <sym+0xOFF>": the operand group takes it
    # (before 2026-12-22 the pattern stopped at the space, so every branch line
    # failed to match and was dropped, hiding flipped conditions and targets).
    m=re.match(r"([0-9a-f]+): (\S+)\s+(\S*(?: <[^>]*>)?)\s*(;.*)?$",l)
    if not m:
        # never drop a line silently
        print("UNPARSED", re.sub(r"^[0-9a-f]+: ", "", l))
        continue
    a=int(m.group(1),16); base=base if base is not None else a
    op,args,note=m.group(2),m.group(3),(m.group(4) or "")
    # a target inside a function: its offset only (the address differs between
    # the binaries); a target at a symbol: the symbol only
    # a target inside the function range by its offset
    # from the range start; outside, by the symbol only if it is a dynsym name
    # (both binaries have those), else EXT (stripped vendor: no local labels)
    def tgt(x):
        t=int(x.group(1),16); lab=x.group(2)
        if base<=t<=last: return "+%x"%(t-base)
        if "+" not in lab and lab in dyn: return "<"+lab+">"
        return "EXT"
    args=re.sub(r"\b([0-9a-f]{4,}) <([^>]*)>", tgt, args)
    args=re.sub(r"-?\d+\(gp\)","GOT",args)
    # a GOT page entry: drop the address and any symbol that happens to sit
    # exactly on the page (layout-dependent label)
    note=re.sub(r"L 0x[0-9a-f]+.*$","L",note); note=re.sub(r"= 0x[0-9a-f]+ ","= ",note)
    if note.startswith("; = ") and op=="addiu":
        # FD_STRICT=1: keep the string note only when the base register holds
        # a GOT page (otherwise the "string" is a struct/vtable offset artefact)
        if os.environ.get("FD_STRICT")=="1":
            src=args.split(",")[1] if args.count(",")>=2 else ""
            if src not in page: note=""
        args=re.sub(r",-?\d+$",",IMM",args)
    if dn or os.environ.get("FD_STRICT")=="1":
        # FD_DATA=1: also normalise data offsets off a GOT page register
        # (lw/sw/lb/lbu/lh/lhu/sh/sb/lwc1/swc1 N(reg) with reg = "L 0x...")
        mm=re.match(r"([^,]+),(-?\d+)\((\w+)\)$",args)
        if mm and mm.group(3) in page: args=mm.group(1)+",DOFF("+mm.group(3)+")"
        d=args.split(",")[0]
        if op=="lw" and "; L" in (m.group(4) or "") : page.add(d)
        elif d in page and not (mm and mm.group(3)==d and op.startswith("s")): page.discard(d)
        # a call clobbers the caller-saved registers (after its delay slot)
        if call: page-={"v0","v1","a0","a1","a2","a3"}|{"t%d"%i for i in range(10)}
        call=op in ("jalr","jal","bal")
    print(op,args,note)
'
}
A=$(norm "$1" "${FD_ADDR1:-$3}"); ra=$?; B=$(norm "$2" "${FD_ADDR2:-$3}"); rb=$?
if [ $ra -ne 0 ] || [ $rb -ne 0 ] || [ -z "$A" ] || [ -z "$B" ]; then
  echo "< FDIFF ERROR: no disassembly for one side ($3 ${FD_ADDR1:-} ${FD_ADDR2:-})"; exit 4
fi
diff <(printf '%s\n' "$A") <(printf '%s\n' "$B") && echo "IDENTICAL (normalised): $3"
