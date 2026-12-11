#!/usr/bin/env python3
"""diff-so-funcs.py — layout-normalized function comparison between two
shared libraries (e.g. vendor libqte.so vs our rebuild).

Normalizes:
  - branch/jump targets (absolute -> function-relative)
  - gp-relative operands OFF(gp) -> absolute slot (gp_eff resolved from the
    function's lui/addiu/addu-gp,gp,t9 prologue; t9 = function entry)
  - symbol annotations <...>

Usage: diff-so-funcs.py V.so L.so [--sample N] [--seed S] [--sym PATTERN]
Reports per-function SAME/DIFF(normalized) and first differing instruction.
"""
import subprocess, re, random, sys

O = '/opt/mipsel-linux-16.2.0-cd4f2e919/bin/mipsel-linux-'

def syms(f):
    out = subprocess.run([O+'nm', '-S', '--defined-only', f],
                         capture_output=True, text=True).stdout
    d = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 4:
            try:
                d[p[3]] = (int(p[0], 16), int(p[1], 16))
            except ValueError:
                pass
    return d

def disasm(f, addr, size):
    out = subprocess.run([O+'objdump', '-d',
                          '--start-address=%#x' % addr,
                          '--stop-address=%#x' % (addr+size), f],
                         capture_output=True, text=True).stdout
    insns = []
    for line in out.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\s+([0-9a-f ]+)\t(\S+)\s*(.*)', line)
        if m:
            insns.append((int(m.group(1), 16), m.group(3), m.group(4).strip()))
    return insns

def resolve_gp(insns, entry):
    """find gp_eff: lui gp,HI ; addiu gp,gp,LO ; addu gp,gp,t9 (t9=entry)."""
    hi = lo = None
    for a, mn, ops in insns:
        if mn == 'lui' and ops.startswith('gp,'):
            hi = int(ops.split(',')[1], 16) << 16
        elif mn == 'addiu' and ops.startswith('gp,gp,'):
            lo = int(ops.split(',')[2])
            if lo >= (1 << 16):
                lo -= (1 << 16)
        elif mn == 'addu' and ops.startswith('gp,gp,t9'):
            return (hi or 0) + (lo or 0) + entry
    return None

def section_offsets(f):
    """list of (vaddr, fileoff, size) for mapping vaddr->file offset."""
    out = subprocess.run([O+'readelf', '-S', '-W', f], capture_output=True, text=True).stdout
    secs = []
    for line in out.splitlines():
        m = re.match(r'\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', line)
        if m and m.group(2) != 'NOBITS':
            secs.append((int(m.group(3), 16), int(m.group(4), 16), int(m.group(5), 16)))
    return secs

def v2f(secs, vaddr):
    for a, o, s in secs:
        if a <= vaddr < a + s:
            return o + (vaddr - a)
    return None

def normalize(f, addr, size, slotmap=None):
    insns = disasm(f, addr, size)
    gp = resolve_gp(insns, addr)
    data = open(f, 'rb').read() if slotmap is not None else None
    secs = section_offsets(f) if slotmap is not None else None
    out = []
    for a, mn, ops in insns:
        if mn in ('lui',) and ops.startswith('gp,'):
            continue
        if mn in ('addiu',) and ops.startswith('gp,gp,'):
            continue
        if mn in ('addu',) and ops.startswith('gp,gp,t9'):
            continue
        # gp-relative operands -> absolute
        if gp is not None:
            def sub(m):
                off = int(m.group(1))
                absv = gp + off
                if slotmap is not None:
                    fo = v2f(secs, absv)
                    if fo is not None and 0 <= fo + 4 <= len(data):
                        import struct
                        val = struct.unpack('<I', data[fo:fo+4])[0]
                        name = slotmap.get(val)
                        if name:
                            return 'S[%s]' % name
                        return 'S[sec?%#x]' % val
                return 'gp[%#x]' % absv
            ops = re.sub(r'(-?\d+)\(gp\)', sub, ops)
        # branch targets -> function-relative
        def sub2(m):
            t = int(m.group(0), 16)
            if addr <= t < addr + size:
                return 'rel%#x' % (t - addr)
            return m.group(0)
        ops = re.sub(r'\b[0-9a-f]{5,7}\b', sub2, ops)
        ops = re.sub(r'<[^>]*>', '', ops)
        out.append((mn + ' ' + ops).strip())
    return out

def addr_map(f):
    """vaddr -> symbol name map (symtab), for GOT slot resolution."""
    out = subprocess.run([O+'nm', '-S', f], capture_output=True, text=True).stdout
    d = {}
    for line in out.splitlines():
        p = line.split(None, 3)
        if len(p) >= 4 and re.match(r'^[0-9a-f]+$', p[0]):
            try:
                d[int(p[0], 16)] = p[3]
            except ValueError:
                pass
    return d

def main():
    V, L = sys.argv[1], sys.argv[2]
    sample_n, seed, patt = 12, 1, None
    args = sys.argv[3:]
    i = 0
    while i < len(args):
        if args[i] == '--sample': sample_n = int(args[i+1]); i += 2
        elif args[i] == '--seed': seed = int(args[i+1]); i += 2
        elif args[i] == '--sym': patt = args[i+1]; i += 2
        else: i += 1
    mv, ml = addr_map(V), addr_map(L)
    v, l = syms(V), syms(L)
    common = [n for n in set(v) & set(l)
              if v[n][1] == l[n][1] and v[n][1] > 16
              and not n.startswith('$') and not n.startswith('_ZTV')
              and 'metaObj' not in n
              and (patt is None or re.search(patt, n))]
    random.seed(seed)
    sample = random.sample(common, min(sample_n, len(common)))
    same = diff = 0
    for n in sample:
        dv = normalize(V, v[n][0], v[n][1], mv)
        dl = normalize(L, l[n][0], l[n][1], ml)
        if dv == dl:
            same += 1
            print(f"SAME {n[:70]}")
        else:
            diff += 1
            print(f"DIFF {n[:70]} ({len(dv)} vs {len(dl)} insns)")
            for i2, (x, y) in enumerate(zip(dv, dl)):
                if x != y:
                    print(f"   @{i2}: V: {x}\n       L: {y}")
                    break
            else:
                print(f"   length differs: {len(dv)} vs {len(dl)}")
    print(f"normalized: same={same} diff={diff} (of {len(sample)} sampled, {len(common)} candidates)")

main()
