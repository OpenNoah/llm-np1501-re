#!/usr/bin/env python3
"""map-symbols.py — map libqte symbols to source objects and summarize the
vendor-vs-local diff per source file.

Usage: map-symbols.py VENDOR.so LOCAL.so QT_SRC_DIR
Writes per-file buckets: vendor-only, local-only, size-diff symbols.
Symbol->object mapping uses the local build's .o files (nm --defined-only).
Vendor-only symbols are bucketed by Ghidra/naming heuristics (printed raw).
"""
import subprocess, sys, os, collections, re

TOOL = '/opt/mipsel-linux-16.2.0-cd4f2e919/bin/mipsel-linux-nm'

def syms(f):
    out = subprocess.run([TOOL, '-S', '--defined-only', f],
                         capture_output=True, text=True).stdout
    d = {}
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 4:
            try:
                d[p[3]] = int(p[1], 16)
            except ValueError:
                pass
    return d

def demangle(names):
    if not names:
        return {}
    r = subprocess.run(['c++filt'], input='\n'.join(names),
                       capture_output=True, text=True).stdout.splitlines()
    return dict(zip(names, r))

v, l = (syms(p) for p in sys.argv[1:3])
srcdir = sys.argv[3] if len(sys.argv) > 3 else 'qt-2.3.10/src'

# symbol -> object file (local build)
sym2obj = {}
objs = []
for root, dirs, files in os.walk(srcdir):
    for fn in files:
        if fn.endswith('.o'):
            objs.append(os.path.join(root, fn))
for o in objs:
    out = subprocess.run([TOOL, '--defined-only', o],
                         capture_output=True, text=True).stdout
    for line in out.splitlines():
        p = line.split()
        if len(p) >= 3:
            sym2obj.setdefault(p[2], o)

only_v = sorted(set(v) - set(l))
only_l = sorted(set(l) - set(v))
diff = {n: (v[n], l[n]) for n in set(v) & set(l) if v[n] != l[n]}

def bucket(sym, d):
    o = sym2obj.get(sym)
    if o:
        return os.path.relpath(o, srcdir)
    return '(not-in-local-build)'

bv = collections.Counter(); bl = collections.Counter(); bd = collections.Counter()
bvs = collections.Counter(); bls = collections.Counter(); bds = collections.Counter()
for n in only_v:
    b = bucket(n, v); bv[b] += 1; bvs[b] += v[n]
for n in only_l:
    b = bucket(n, l); bl[b] += 1; bls[b] += l[n]
for n in diff:
    b = bucket(n, l); bd[b] += 1; bds[b] += abs(diff[n][1] - diff[n][0])

files = sorted(set(bv) | set(bl) | set(bd),
               key=lambda f: -(bvs[f] + bls[f] + bds[f]))
print(f"{'source file':44} {'v-only':>7} {'v-bytes':>9} {'l-only':>7} {'l-bytes':>9} {'sz-diff':>8} {'delta':>10}")
for f in files:
    if bv[f] + bl[f] + bd[f] == 0:
        continue
    d = sum((diff[n][1] - diff[n][0]) for n in diff if bucket(n, l) == f)
    print(f"{f:44} {bv[f]:>7} {bvs[f]:>9} {bl[f]:>7} {bls[f]:>9} {bd[f]:>8} {d:>+10}")

# detailed dumps
with open('symmap-detail.txt', 'w') as fh:
    for n in only_v:
        fh.write(f"V-ONLY {v[n]:>8} {bucket(n, v):40} {n}\n")
    for n in only_l:
        fh.write(f"L-ONLY {l[n]:>8} {bucket(n, l):40} {n}\n")
    for n, (a, b) in sorted(diff.items(), key=lambda t: -abs(t[1][1]-t[1][0])):
        fh.write(f"SIZE-D {b-a:>+8} v={a} l={b} {bucket(n, l):40} {n}\n")
print("\nwrote symmap-detail.txt")
