#!/usr/bin/env python3
"""strsweep.py [--multiset] VENDOR OURS -- per exported function, compare the ordered string literals
(.rodata, any length, raw bytes) and the multiset of GOT-global calls (lw t9 ; G name).
Prints one line per function that differs. Uses mipsdis.py over the whole .text once per ELF.
Default: compare sets (order/duplicates ignored); --multiset compares call counts too.
Vendor build paths /home/<x>/qt-2.3.10/ are shown as QTDIR/."""
import subprocess, sys, re, collections, os
D3 = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mipsdis.py')

def secs(elf):
    r = {}
    for l in subprocess.run(['readelf', '-W', '-S', elf], capture_output=True, text=True).stdout.splitlines():
        m = re.match(r'\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)', l)
        if m: r[m.group(1)] = (int(m.group(3), 16), int(m.group(4), 16), int(m.group(5), 16))
    return r

def scan(elf):
    S = secs(elf); data = open(elf, 'rb').read()
    ta, to, ts = S['.text']; ra, ro, rs = S.get('.rodata', (0, 0, 0))
    funcs = []
    for l in subprocess.run(['readelf', '-W', '--dyn-syms', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) >= 8 and p[3] == 'FUNC' and p[6] != 'UND' and int(p[1], 16):
            funcs.append((int(p[1], 16), int(p[2]), p[7]))
    funcs.sort()
    out = subprocess.run(['python3', D3, elf, '%x' % ta, '%x' % (ta + ts)], capture_output=True, text=True).stdout
    starts = [f[0] for f in funcs]
    import bisect
    res = collections.defaultdict(lambda: ([], collections.Counter()))
    for l in out.splitlines():
        m = re.match(r'([0-9a-f]+): (\S+)\s+(\S*)\s*(?:; (.*))?$', l)
        if not m: continue
        a = int(m.group(1), 16); i = bisect.bisect_right(starts, a) - 1
        if i < 0: continue
        fa, fs, fn = funcs[i]
        if a >= fa + max(fs, 4): continue
        note = m.group(4) or ''
        mm = re.match(r'= (0x[0-9a-f]+)', note)
        if mm:
            v = int(mm.group(1), 16)
            if ra <= v < ra + rs:
                b = data[ro + v - ra: ro + v - ra + 200].split(b'\0')[0]
                try:
                    t = b.decode('gbk')
                    if b and all(c.isprintable() or c in '\n\t\r' for c in t):
                        b = re.sub(rb'^/home/\S*?/qt-2\.3\.10/', b'QTDIR/', b)
                        res[fn][0].append(b)
                except Exception: pass
        elif note.startswith('G ') and m.group(2) == 'lw' and m.group(3).startswith('t9,'):
            res[fn][1][note[2:]] += 1
    return res

args = [a for a in sys.argv[1:] if a != '--multiset']
MULTI = '--multiset' in sys.argv
V, O = scan(args[0]), scan(args[1])
n = 0
for fn in sorted(set(V) & set(O)):
    vs, vc = V[fn]; os_, oc = O[fn]
    msg = []
    if set(vs) != set(os_):
        msg.append('strings V=%r O=%r' % ([x for x in vs if x not in os_][:6], [x for x in os_ if x not in vs][:6]) if (set(vs) != set(os_)) else 'string order/count')
    if MULTI and vc != oc:
        msg.append('calls V-O=%s O-V=%s' % (dict(vc - oc), dict(oc - vc)))
    elif set(vc) != set(oc):
        msg.append('calls V-O=%s O-V=%s' % (sorted(set(vc) - set(oc)), sorted(set(oc) - set(vc))))
    if msg:
        n += 1
        print(fn, '|', ' ; '.join(msg))
print('differing functions:', n, 'of', len(set(V) & set(O)), file=sys.stderr)
