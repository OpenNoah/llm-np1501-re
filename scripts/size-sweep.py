#!/usr/bin/env python3
"""Full-binary size sweep: vendor (stripped, dynsym) vs tree (symtab).

Lists every symbol present in BOTH binaries whose .text/.data size
differs, sorted by |delta| descending. Usage:
  size-sweep.py [--min N] [--class PATTERN]

Vendor: np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/qpe (nm -D only)
Tree:   opie-vendor/bin/qpe (nm -S full symtab)
"""
import subprocess, sys, os

O = '/home/zhiyb/noah-re/mipseltools-gcc412-lnx26/bin/mipsel-linux-'
ROOT = '/home/zhiyb/noah-re'
V = os.path.join(ROOT, 'np1501/fullrootfs/mnt/ProgFS/QtPalmtop/bin/qpe')
T = os.path.join(ROOT, 'opie-vendor/bin/qpe')

def sizes(f, dyn):
    args = [O + 'nm', '-S'] + (['-D'] if dyn else []) + [f]
    out = subprocess.run(args, capture_output=True, text=True).stdout
    d = {}
    for line in out.splitlines():
        p = line.split()
        # nm -S formats: "ADDR SIZE TYPE NAME" (4 fields) or "ADDR TYPE NAME" (3)
        if len(p) == 4:
            d[p[3]] = (int(p[1], 16), p[2])
        elif len(p) == 3:
            d[p[2]] = (int(p[0], 16), p[1])
    return d

def main():
    minb = 0
    pattern = None
    args = sys.argv[1:]
    i = 0
    while i < len(args):
        if args[i] == '--min':
            minb = int(args[i + 1]); i += 2
        elif args[i] == '--class':
            pattern = args[i + 1]; i += 2
        else:
            i += 1
    v = sizes(V, True)
    t = sizes(T, False)
    rows = []
    for name in v:
        if name not in t:
            continue
        if pattern and pattern not in name:
            continue
        vs, vt = v[name][0], t[name][0]
        if vs != vt and abs(vs - vt) >= minb:
            rows.append((abs(vs - vt), name, vs, vt, v[name][1], t[name][1]))
    rows.sort(reverse=True)
    print('%-4s %-78s %10s %10s %8s' % ('#', 'symbol', 'vendor', 'tree', 'delta'))
    for i, (d, name, vs, vt, vty, tty) in enumerate(rows):
        # c++filt the name for readability
        cf = subprocess.run(['c++filt', name], capture_output=True, text=True).stdout.strip()
        print('%-4d %-78s %#10x %#10x %+8d' % (i + 1, cf[:78], vs, vt, vt - vs))
    print('total deltas:', len(rows))

if __name__ == '__main__':
    main()