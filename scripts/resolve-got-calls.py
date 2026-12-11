#!/usr/bin/env python3
"""resolve-got-calls.py — annotate MIPS PIC calls in a function of a shared lib.

For each `lw t9,OFF(gp)` + `jalr t9` call site inside the given address range,
resolves the GOT slot (gp + OFF) through .rel.dyn relocations to a symbol name.
gp is derived from the function prologue (lui/addiu/addu gp,gp,t9 with t9 = the
function's own address at entry, the standard GNU PIC idiom) or given explicitly.

Usage: resolve-got-calls.py LIB.so ADDR [STOP]
       resolve-got-calls.py LIB.so -s SYMBOLNAME [STOP]
Requires: readelf, objdump, nm from the matching toolchain (set in PATH or via
        $READELF/$OBJDUMP/$NM env vars).
"""
import re, subprocess, sys, os

lib, = sys.argv[1:2]
# Prefer the native /opt mipsel toolchain's binutils (x86_64 host, binutils 2.47);
# fall back to the patched prebuilt Ingenic i386 toolchain if absent.
_OPT = '/opt/mipsel-linux-16.2.0-cd4f2e919/bin/mipsel-linux-'
_PBR = '/home/zhiyb/noah-re/mipseltools-gcc412-lnx26/bin/mipsel-linux-'
import os as _os
TOOL = _OPT if _os.path.exists(_OPT + 'objdump') else _PBR
READELF = os.environ.get('READELF', TOOL + 'readelf')
OBJDUMP = os.environ.get('OBJDUMP', TOOL + 'objdump')
NM      = os.environ.get('NM', TOOL + 'nm')

arg = sys.argv[2]
stop = sys.argv[3] if len(sys.argv) > 3 else None

def run(cmd):
    return subprocess.run(cmd, capture_output=True, text=True).stdout

# --- sections ---
secs = []
for line in run([READELF, '-S', '-W', lib]).splitlines():
    m = re.match(r'\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', line)
    if m:
        secs.append((m.group(1), int(m.group(3), 16), int(m.group(4), 16), int(m.group(5), 16)))

def sec_of(vaddr):
    for n, a, o, s in secs:
        if s and a <= vaddr < a + s:
            return f"{n}+{vaddr - a:#x}"
    return "?"

# --- relocations: slot -> symbol ---
rels = {}
for line in run([READELF, '-rW', lib]).splitlines():
    m = re.match(r'^([0-9a-f]{6,16})\s+([0-9a-f]{8})\s+(\S+)\s*(?:([0-9a-f]{8,16})\s+(\S+))?\s*$', line)
    if m:
        off = int(m.group(1), 16)
        rels[off] = (m.group(3), m.group(5) or '')

# --- gp value ---
gp = None
if '-s' == arg:
    out = run([NM, lib])
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 3 and p[2] == stop:
            gp_from_sym = int(p[0], 16)
            arg_addr = gp_from_sym
            break
    else:
        sys.exit(f"symbol {stop} not found")
else:
    arg_addr = int(arg, 16)

# find _gp symbol if present
for line in run([NM, lib]).splitlines():
    p = line.split()
    if len(p) >= 3 and p[2] == '_gp':
        gp = int(p[0], 16)
        break

start = arg_addr
end = int(stop, 16) if stop and not stop.startswith('_') else (arg_addr + 0x400 if stop is None else int(stop, 16))
if stop and stop.startswith('_'):
    # symbol stop: find its size... simple: next symbol after start+1
    addrs = sorted(int(l.split()[0], 16) for l in run([NM, lib]).splitlines()
                   if len(l.split()) >= 3 and re.match(r'^[0-9a-f]+$', l.split()[0]))
    nxt = [a for a in addrs if a > start]
    end = nxt[0] if nxt else start + 0x400

dis = run([OBJDUMP, '-d', '--start-address=%#x' % start, '--stop-address=%#x' % end, lib]).splitlines()

# derive gp from prologue if not the ABS _gp symbol
if gp is None:
    m = re.search(r'lui\s+gp,(0x[0-9a-f]+)', '\n'.join(dis[:8]))
    m2 = re.search(r'addiu\s+gp,gp,(-?\d+)', '\n'.join(dis[:8]))
    if m and m2:
        # gp_final = hi + lo + t9(self)  =>  we need t9 = start
        gp = (int(m.group(1), 16) & 0xffff0000) + int(m2.group(1)) + start
        print(f"[gp derived from prologue: {gp:#x}]")

calls = []
for i, line in enumerate(dis):
    m = re.match(r'\s*([0-9a-f]+):\s+\S+\s+lw\s+t9,(-?\d+)\(gp\)', line)
    if m:
        addr = int(m.group(1), 16)
        slot = gp + int(m.group(2))
        typ, sym = rels.get(slot, ('?', ''))
        calls.append((addr, slot, typ, sym, sec_of(slot)))

for addr, slot, typ, sym, s in calls:
    print(f"{addr:#08x}: got[{slot:#08x}] ({s}) {typ} {sym}")
print(f"[{len(calls)} got-call sites in [{start:#x},{end:#x})]")
