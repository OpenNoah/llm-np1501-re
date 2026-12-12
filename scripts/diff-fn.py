#!/usr/bin/env python3
"""diff-fn.py — normalized instruction diff of ONE function (any sizes).

Normalizes gp-relative operands to absolute slots (resolving GOT values via
relocation-free pre-filled .got when possible), branch targets to
function-relative, drops symbol annotations. Prints first differing
instructions with context.

Usage: diff-fn.py VENDOR.so LOCAL.so '<regex on mangled name>' [--ctx N]
"""
import subprocess, re, sys, struct

O = '/opt/mipsel-linux-16.2.0-cd4f2e919/bin/mipsel-linux-'

def sections(f):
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

def syms(f):
    out = subprocess.run([O+'nm', '-S', '--defined-only', f], capture_output=True, text=True).stdout
    d = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 4:
            try:
                d[p[3]] = (int(p[0], 16), int(p[1], 16))
            except ValueError:
                pass
    if not d:  # stripped vendor lib -> dynsym
        out = subprocess.run([O+'nm', '-D', '-S', '--defined-only', f], capture_output=True, text=True).stdout
        for line in out.splitlines():
            p = line.split()
            if len(p) >= 4:
                try:
                    d[p[3]] = (int(p[0], 16), int(p[1], 16))
                except ValueError:
                    pass
    return d

def addrmap(f):
    out = subprocess.run([O+'nm', '-S', f], capture_output=True, text=True).stdout
    d = {}
    for line in out.splitlines():
        p = line.split(None, 3)
        if len(p) >= 4 and re.match(r'^[0-9a-f]+$', p[0]):
            try:
                d[int(p[0], 16)] = p[3]
            except ValueError:
                pass
    if not d:  # stripped vendor lib -> dynsym
        out = subprocess.run([O+'nm', '-D', '-S', f], capture_output=True, text=True).stdout
        for line in out.splitlines():
            p = line.split(None, 3)
            if len(p) >= 4 and re.match(r'^[0-9a-f]+$', p[0]):
                try:
                    d[int(p[0], 16)] = p[3]
                except ValueError:
                    pass
    return d

def disasm(f, addr, size):
    out = subprocess.run([O+'objdump', '-d', '--start-address=%#x' % addr,
                          '--stop-address=%#x' % (addr+size), f],
                         capture_output=True, text=True).stdout
    insns = []
    for line in out.splitlines():
        m = re.match(r'\s*([0-9a-f]+):\s+([0-9a-f ]+)\t(\S+)\s*(.*)', line)
        if m:
            insns.append((int(m.group(1), 16), m.group(3), m.group(4).strip()))
    return insns

def resolve_gp(insns, entry):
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

def normalize(f, addr, size, slotmap, secs, data):
    insns = disasm(f, addr, size)
    gp = resolve_gp(insns, addr)
    out = []
    for a, mn, ops in insns:
        if mn == 'lui' and ops.startswith('gp,'):
            continue
        if mn == 'addiu' and ops.startswith('gp,gp,'):
            continue
        if mn == 'addu' and ops.startswith('gp,gp,t9'):
            continue
        if gp is not None:
            def sub(m):
                absv = gp + int(m.group(1))
                fo = v2f(secs, absv)
                if fo is not None and 0 <= fo + 4 <= len(data):
                    val = struct.unpack('<I', data[fo:fo+4])[0]
                    nm = slotmap.get(val)
                    if nm:
                        return 'S[%s]' % nm
                    return 'gp[%#x]' % absv
                return 'gp[%#x]' % absv
            ops = re.sub(r'(-?\d+)\(gp\)', sub, ops)
        def sub2(m):
            t = int(m.group(0), 16)
            if addr <= t < addr + size:
                return 'rel%#x' % (t - addr)
            return m.group(0)
        ops = re.sub(r'\b[0-9a-f]{5,7}\b', sub2, ops)
        ops = re.sub(r'<[^>]*>', '', ops)
        out.append((a, (mn + ' ' + ops).strip()))
    # second pass: branch targets rel%#x -> target instruction index
    addr2idx = {a: i for i, (a, mn, ops) in enumerate(insns)}
    res = []
    for k, (ia, s) in enumerate(out):
        def sub3(m):
            t = int(m.group(1), 16)
            ta = addr + t
            if ta in addr2idx:
                return 'idx%d' % addr2idx[ta]
            return m.group(0)
        res.append((ia, re.sub(r'rel(0x[0-9a-f]+)', sub3, s)))
    return res

def main():
    V, L, patt = sys.argv[1], sys.argv[2], sys.argv[3]
    ctx = 4
    if '--ctx' in sys.argv:
        ctx = int(sys.argv[sys.argv.index('--ctx')+1])
    dv, dl = syms(V), syms(L)
    mv, ml = addrmap(V), addrmap(L)
    names = [n for n in dv if re.search(patt, n)]
    for n in sorted(names, key=lambda x: dv[x][0]):
        av, sv = dv[n]
        al, sl = dl.get(n, (None, None))
        dV = open(V, 'rb').read(); sV = sections(V)
        dL = open(L, 'rb').read(); sL = sections(L)
        fvT = [t for _, t in normalize(V, av, sv, mv, sV, dV)]
        flT = [t for _, t in normalize(L, al, sl, ml, sL, dL)] if al else None
        print('== %s  v@%#x(%d) l@%s(%s)' % (n, av, len(fvT), hex(al) if al else '-', len(flT) if flT else '-'))
        if flT is None:
            print('   MISSING in local')
            continue
        import os
        if '--dump' in sys.argv:
            fn = re.sub(r'[^A-Za-z0-9]', '_', n)[:40]
            with open('/tmp/opencode/dump-%s.txt' % fn, 'w') as fh:
                for ia, x in normalize(V, av, sv, mv, sV, dV):
                    fh.write('V %#x  %s\n' % (ia, x))
                fh.write('---\n')
                for ia, x in normalize(L, al, sl, ml, sL, dL):
                    fh.write('L %#x  %s\n' % (ia, x))
            print('   dumped /tmp/opencode/dump-%s.txt' % fn)
            continue
        fv, fl = fvT, flT
        shown = 0
        import difflib
        sm = difflib.SequenceMatcher(None, fv, fl, autojunk=False)
        for tag, i1, i2, j1, j2 in sm.get_opcodes():
            if tag == 'equal':
                continue
            print('   --- %s V[%d:%d] L[%d:%d]' % (tag, i1, i2, j1, j2))
            for x in fv[max(0,i1-ctx):i2+ctx] if tag != 'insert' else fv[i1:i1]:
                pass
            # print V side and L side with a bit of context
            for k in range(max(0, i1-1), min(len(fv), i2+1)):
                mark = 'V>' if i1 <= k < i2 else '  '
                print('   %s V%-4d %s' % (mark, k, fv[k]))
            for k in range(max(0, j1-1), min(len(fl), j2+1)):
                mark = 'L>' if j1 <= k < j2 else '  '
                print('   %s L%-4d %s' % (mark, k, fl[k]))
            shown += 1
            import os
            maxh = int(os.environ.get('DIFFFN_MAXHUNKS', '40'))
            if shown >= maxh:
                print('   ... (more diffs)')
                break

main()
