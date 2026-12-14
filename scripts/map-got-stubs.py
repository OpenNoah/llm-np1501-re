#!/usr/bin/env python3
"""map-got-stubs.py — decode a MIPS binary's GOT stub scheme without Ghidra.

The np1501 vendor qpe (and the tree builds) link imported functions through
.MIPS.stubs: each 16-byte stub is

    lw  t9,-32752(gp)      # resolver entry (GOT[0]-ish, filled at runtime)
    move t7,ra
    jalr t9
    li  t8,N               # N = index into .dynsym  <-- the decode key

Callers do `lw t9,off(gp); ...; jalr t9` with the GOT slot holding the stub
VMA. This script:
  1. scans .MIPS.stubs for the pattern and maps stub VMA -> dynsym[N],
  2. scans .got for slots whose value is such a stub -> slot VMA -> name,
  3. (optional) scans .text ranges for call sites (last-`lw t9,off(gp)`
     before each `jalr t9`, gp from the function prologue: gp = _gp symbol)
     and attributes them via the symbol table (full nm symtab when present,
     dynsym otherwise).

Usage:
  map-got-stubs.py BIN [BIN2 ...]            # dump slot->name JSON maps
  map-got-stubs.py BIN --calls FUNCADDR SIZE # call sites in [FUNCADDR,+SIZE)
  map-got-stubs.py BIN --xref SYMBOL         # all call sites of SYMBOL

Note: some imported slots are instead filled at runtime via .rel.dyn
R_MIPS_REL32 (zero in the file) — those show as val:00000000 and are NOT
stub-scheme; check `readelf -r` for them.

Toolchain: set $NM/$OBJDUMP/$READELF or it falls back to
/home/zhiyb/noah-re/mipseltools-gcc412-lnx26/bin/mipsel-linux-*.
"""
import json, os, re, struct, subprocess, sys, bisect

TOOL = os.environ.get('MIPSEL_TOOL',
    '/home/zhiyb/noah-re/mipseltools-gcc412-lnx26/bin/mipsel-linux-')
READELF = os.environ.get('READELF', TOOL + 'readelf')
NM      = os.environ.get('NM', TOOL + 'nm')

STUB_PAT = struct.pack('<III', 0x8f998010, 0x03e07821, 0x0320f809)
JALR_T9  = 0x0320f809

def run(cmd):
    return subprocess.run(cmd, capture_output=True, text=True).stdout

def sections(f):
    secs = {}
    for line in run([READELF, '-S', '-W', f]).splitlines():
        m = re.search(r'\]\s+(\.\S+)\s+\S+\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', line)
        if m:
            secs[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16), int(m.group(4), 16))
    return secs

def build(f):
    d = open(f, 'rb').read()
    secs = sections(f)
    sn, so, ss = secs['.dynsym']; st, to, ts = secs['.dynstr']
    n = ss // 16
    def sname(i):
        off = struct.unpack_from('<I', d, so + i * 16)[0]
        e = d.index(b'\x00', to + off)
        return d[to + off:e].decode()
    sv, sfo, sss = secs['.MIPS.stubs']
    stub2name = {}
    i = sfo
    while i < sfo + sss - 16:
        if d[i:i + 12] == STUB_PAT:
            w = struct.unpack_from('<I', d, i + 12)[0]
            if (w & 0xffff0000) == 0x24180000:
                N = w & 0xffff
                if N < n:
                    stub2name[sv + (i - sfo)] = sname(N)
            i += 16; continue
        i += 4
    gv, gfo, ggs = secs['.got']
    slot2name = {}
    for off in range(gfo, gfo + ggs, 4):
        v = struct.unpack_from('<I', d, off)[0]
        if v in stub2name:
            slot2name[gv + (off - gfo)] = stub2name[v]
    gp = None
    for line in run([READELF, '-s', f]).splitlines():
        if re.search(r'\s_gp\s*$', line) and 'ABS' in line:
            gp = int(line.split()[1], 16); break
    return dict(data=d, secs=secs, n=n, sname=sname, stub2name=stub2name,
                slot2name=slot2name, gp=gp)

def funcs(m):
    """(addr, size, name) sorted — full symtab preferred, dynsym fallback."""
    out = run([NM, '-S', '-C', os.environ.get('MAPGOT_BIN', '')])
    res = []
    for line in out.splitlines():
        p = line.split()
        if len(p) == 4 and p[2] in 'TtWw' and p[1] != '00000000':
            res.append((int(p[0], 16), int(p[1], 16), p[3]))
    res.sort()
    return res

def calls(m, fa, fsz):
    """call sites (addr, slot, name) in [fa, fa+fsz)."""
    d = m['data']; secs = m['secs']; gp = m['gp']
    tv, tfo, tts = secs['.text']
    gv, gfo, ggs = secs['.got']
    inv = {}
    for slot, nm in m['slot2name'].items():
        inv.setdefault(nm, []).append(slot)
    last = None
    res = []
    for off in range(tfo + (fa - tv), tfo + (fa - tv) + fsz, 4):
        w = struct.unpack_from('<I', d, off)[0]
        if (w >> 26) == 0x23 and ((w >> 21) & 0x1f) == 28 and ((w >> 16) & 0x1f) == 25:
            imm = w & 0xffff
            if imm >= 0x8000: imm -= 0x10000
            last = gp + imm
        elif w == JALR_T9:
            if last is not None:
                v = struct.unpack_from('<I', d, gfo + (last - gv))[0] if gv <= last < gv + ggs else None
                res.append((tv + (off - tfo), last, m['stub2name'].get(v, 'val:%08x' % (v or 0))))
                last = None
    return res

def main():
    args = sys.argv[1:]
    if not args:
        print(__doc__); return
    f = args[0]
    m = build(f)
    print('%s: %d stubs mapped, %d GOT slots mapped, gp=%s'
          % (f, len(m['stub2name']), len(m['slot2name']), hex(m['gp'] or 0)))
    if '--calls' in args:
        i = args.index('--calls')
        fa, fsz = int(args[i + 1], 16), int(args[i + 2], 16)
        for a, s, nm in calls(m, fa, fsz):
            print('  %08x slot %08x %s' % (a, s, nm))
    if '--xref' in args:
        i = args.index('--xref')
        sym = args[i + 1]
        slots = [s for s, nm in m['slot2name'].items() if nm == sym]
        if not slots:
            print('  no stub-slot for', sym); return
        os.environ['MAPGOT_BIN'] = f
        fl = funcs(m)
        addrs = [a for a, _, _ in fl]
        tv, tfo, tts = m['secs']['.text']
        for a, s, nm in calls(m, tv, tts):
            if s in slots:
                j = bisect.bisect_right(addrs, a) - 1
                owner = fl[j][2] if j >= 0 and (fl[j][1] == 0 or fl[j][0] <= a < fl[j][0] + fl[j][1]) else '?'
                print('  %08x in %s' % (a, owner))
    out = args[1] if len(args) > 1 and not args[1].startswith('--') else None
    if out:
        json.dump({'%x' % k: v for k, v in m['slot2name'].items()}, open(out, 'w'))
        print('wrote', out)

if __name__ == '__main__':
    main()
